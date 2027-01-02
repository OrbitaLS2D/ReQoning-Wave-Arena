// RWA: server-side admin backend (owner, permcheck.txt, banlist.txt, aliases.txt)
#include "server.h"
#include "sv_admin.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define RWA_PERM_FILE       "permcheck.txt"
#define RWA_BAN_FILE        "banlist.txt"
#define RWA_ALIAS_FILE      "aliases.txt"

#define RWA_MAX_PERMS       1024
#define RWA_MAX_BANS        1024
#define RWA_MAX_ALIAS_IDS   1024
#define RWA_MAX_ALIASES_PER 32

typedef struct {
	char id[RWA_ID_HEX_SIZE];
	int level;
	char date[16];
	char addedBy[64];
} permEntry_t;

typedef struct {
	qboolean isKick;
	char ids[256];      // comma-separated verified IDs, or "-"
	char ip[64];        // IP or mask, or "-"
	int64_t expires;    // unix timestamp, 0 = permanent, -1 = until this map ends
	char date[16];      // YYYY-MM-DD
	char by[64];
	char reason[256];
} banEntry_t;

typedef struct {
	char firstDate[16];
	char lastDate[16];
	char name[64];      // with ^colors
} aliasName_t;

typedef struct {
	char id[RWA_ID_HEX_SIZE];
	int numNames;
	aliasName_t names[RWA_MAX_ALIASES_PER];
} aliasRecord_t;

cvar_t *sv_reqserverowner = NULL;
static qboolean sv_legacyFilterImported = qfalse;

static void SV_Admin_Today( char out[16] ) {
	time_t now = time( NULL );
	struct tm *tm = localtime( &now );
	if ( tm ) {
		Com_sprintf( out, 16, "%04d-%02d-%02d", tm->tm_year + 1900, tm->tm_mon + 1, tm->tm_mday );
	} else {
		Q_strncpyz( out, "1970-01-01", 16 );
	}
}

static qboolean SV_Admin_IsValidHexId( const char *s ) {
	int i;
	if ( !s ) {
		return qfalse;
	}
	for ( i = 0; i < RWA_ID_HEX_LEN; i++ ) {
		char c = s[i];
		if ( !( ( c >= '0' && c <= '9' ) || ( c >= 'a' && c <= 'f' ) || ( c >= 'A' && c <= 'F' ) ) ) {
			return qfalse;
		}
	}
	return s[RWA_ID_HEX_LEN] == '\0';
}

static void SV_Admin_BuildHomePath( const char *filename, char *out, int outSize ) {
	const char *home = Cvar_VariableString( "fs_homepath" );
	if ( !home || !home[0] ) {
		home = Cvar_VariableString( "fs_basepath" );
	}
	if ( !home || !home[0] ) {
		home = ".";
	}
	Com_sprintf( out, outSize, "%s%c%s", home, PATH_SEP, filename );
}

static qboolean SV_Admin_AtomicWrite( const char *filename, const char *data, int len ) {
	char finalPath[MAX_OSPATH];
	char tmpPath[MAX_OSPATH];
	const char *home = Cvar_VariableString( "fs_homepath" );
	FILE *f;

	if ( home && home[0] ) {
		Sys_Mkdir( home );
	}
	SV_Admin_BuildHomePath( filename, finalPath, sizeof( finalPath ) );
	Com_sprintf( tmpPath, sizeof( tmpPath ), "%s.tmp", finalPath );

	f = fopen( tmpPath, "wb" );
	if ( !f ) {
		Com_Printf( S_COLOR_YELLOW "SV_Admin: failed to open %s for writing\n", tmpPath );
		return qfalse;
	}
	if ( len > 0 && (int)fwrite( data, 1, (size_t)len, f ) != len ) {
		fclose( f );
		remove( tmpPath );
		Com_Printf( S_COLOR_YELLOW "SV_Admin: short write to %s\n", tmpPath );
		return qfalse;
	}
	fflush( f );
	fclose( f );

#ifdef _WIN32
	remove( finalPath );
#endif
	if ( rename( tmpPath, finalPath ) != 0 ) {
		remove( tmpPath );
		Com_Printf( S_COLOR_YELLOW "SV_Admin: failed to rename %s to %s\n", tmpPath, finalPath );
		return qfalse;
	}
	return qtrue;
}

static char *SV_Admin_ReadFileText( const char *osPath ) {
	FILE *f;
	long sz;
	char *buf;
	size_t nread;

	f = fopen( osPath, "rb" );
	if ( !f ) {
		return NULL;
	}
	if ( fseek( f, 0, SEEK_END ) != 0 ) {
		fclose( f );
		return NULL;
	}
	sz = ftell( f );
	if ( sz < 0 || sz > 4 * 1024 * 1024 ) {
		fclose( f );
		return NULL;
	}
	rewind( f );
	buf = (char *)Z_Malloc( (int)sz + 1 );
	nread = fread( buf, 1, (size_t)sz, f );
	buf[nread] = '\0';
	fclose( f );
	return buf;
}

static void SV_Admin_SanitizeQuoted( const char *in, char *out, int outSize ) {
	int i = 0, j = 0;
	if ( !in ) {
		out[0] = '\0';
		return;
	}
	while ( in[i] && j < outSize - 1 ) {
		char c = in[i++];
		if ( c == '"' ) {
			c = '\'';
		} else if ( c == '\r' || c == '\n' || c == '\t' ) {
			c = ' ';
		}
		out[j++] = c;
	}
	out[j] = '\0';
}

// ---------------- Permissions (permcheck.txt) ----------------

static int SV_Admin_LoadPerms( permEntry_t *entries, int maxEntries ) {
	char path[MAX_OSPATH];
	char *text, *p;
	int count = 0;

	SV_Admin_BuildHomePath( RWA_PERM_FILE, path, sizeof( path ) );
	text = SV_Admin_ReadFileText( path );
	if ( !text ) {
		return 0;
	}

	p = text;
	while ( *p && count < maxEntries ) {
		char line[512];
		char *nl = strchr( p, '\n' );
		int len;
		const char *lp;
		const char *tok;
		permEntry_t e;

		if ( nl ) {
			len = (int)( nl - p );
			p = nl + 1;
		} else {
			len = (int)strlen( p );
			p += len;
		}
		if ( len <= 0 ) {
			continue;
		}
		if ( len >= (int)sizeof( line ) ) {
			len = (int)sizeof( line ) - 1;
		}
		Com_Memcpy( line, nl ? ( p - 1 - len ) : ( p - len ), len );
		line[len] = '\0';

		lp = line;
		tok = COM_ParseExt( &lp, qfalse );
		if ( !tok[0] || tok[0] == '#' || ( tok[0] == '/' && tok[1] == '/' ) ) {
			continue;
		}
		if ( !SV_Admin_IsValidHexId( tok ) ) {
			continue;
		}
		Com_Memset( &e, 0, sizeof( e ) );
		Q_strncpyz( e.id, tok, sizeof( e.id ) );
		Q_strlwr( e.id );

		tok = COM_ParseExt( &lp, qfalse );
		if ( !tok[0] ) {
			continue;
		}
		e.level = atoi( tok );
		if ( e.level < 1 || e.level > 5 ) {
			continue;
		}

		tok = COM_ParseExt( &lp, qfalse );
		Q_strncpyz( e.date, tok[0] ? tok : "1970-01-01", sizeof( e.date ) );

		tok = COM_ParseExt( &lp, qfalse );
		Q_strncpyz( e.addedBy, tok[0] ? tok : "server", sizeof( e.addedBy ) );

		entries[count++] = e;
	}

	Z_Free( text );
	return count;
}

static qboolean SV_Admin_SavePerms( const permEntry_t *entries, int count ) {
	int cap = 256 + count * 160;
	char *buf = (char *)Z_Malloc( cap );
	int pos = 0;
	int i;
	qboolean ok;

	pos += Com_sprintf( buf + pos, cap - pos, "# RWA permcheck.txt: id level date addedby\n" );
	for ( i = 0; i < count; i++ ) {
		char bySafe[64];
		SV_Admin_SanitizeQuoted( entries[i].addedBy, bySafe, sizeof( bySafe ) );
		pos += Com_sprintf( buf + pos, cap - pos, "%s %d %s \"%s\"\n",
			entries[i].id, entries[i].level, entries[i].date, bySafe );
	}
	ok = SV_Admin_AtomicWrite( RWA_PERM_FILE, buf, pos );
	Z_Free( buf );
	return ok;
}

qboolean SV_Admin_IsIdOwner( const char *id ) {
	if ( !id || !id[0] ) {
		return qfalse;
	}
	if ( sv_reqserverowner && sv_reqserverowner->string[0] &&
		!Q_stricmp( id, sv_reqserverowner->string ) ) {
		return qtrue;
	}
	return qfalse;
}

qboolean SV_Admin_IsClientOwner( int clientNum ) {
	client_t *cl;
	if ( clientNum < 0 || clientNum >= sv.maxclients || !svs.clients ) {
		return qfalse;
	}
	cl = &svs.clients[clientNum];
	if ( cl->state == CS_FREE ) {
		return qfalse;
	}
	if ( cl->netchan.remoteAddress.type == NA_BOT ) {
		return qfalse;
	}
	// RWA: in-process local host (Practice / Create Server, loopback only — never 127.0.0.1 UDP)
	if ( cl->netchan.remoteAddress.type == NA_LOOPBACK ) {
		return qtrue;
	}
	if ( cl->idVerified && SV_Admin_IsIdOwner( cl->verifiedId ) ) {
		return qtrue;
	}
	return qfalse;
}

int SV_Admin_GetIdLevel( const char *id ) {
	permEntry_t *entries;
	int count, i, level = RWA_PERM_NONE;

	if ( !id || !id[0] ) {
		return RWA_PERM_NONE;
	}
	if ( SV_Admin_IsIdOwner( id ) ) {
		return RWA_PERM_OWNER;
	}
	entries = (permEntry_t *)Z_Malloc( sizeof( permEntry_t ) * RWA_MAX_PERMS );
	count = SV_Admin_LoadPerms( entries, RWA_MAX_PERMS );
	for ( i = 0; i < count; i++ ) {
		if ( !Q_stricmp( entries[i].id, id ) ) {
			level = entries[i].level;
			break;
		}
	}
	Z_Free( entries );
	return level;
}

int SV_Admin_GetClientLevel( int clientNum ) {
	client_t *cl;
	if ( clientNum < 0 || clientNum >= sv.maxclients || !svs.clients ) {
		return RWA_PERM_NONE;
	}
	cl = &svs.clients[clientNum];
	if ( cl->state == CS_FREE || cl->netchan.remoteAddress.type == NA_BOT ) {
		return RWA_PERM_NONE;
	}
	if ( SV_Admin_IsClientOwner( clientNum ) ) {
		return RWA_PERM_OWNER;
	}
	if ( !cl->idVerified || !cl->verifiedId[0] ) {
		return RWA_PERM_NONE;
	}
	return SV_Admin_GetIdLevel( cl->verifiedId );
}

static qboolean SV_Admin_SetIdLevel( const char *id, int newLevel, const char *addedBy ) {
	permEntry_t *entries;
	int count, i, found = -1;
	char idLower[RWA_ID_HEX_SIZE];
	char today[16];
	qboolean ok;

	if ( !SV_Admin_IsValidHexId( id ) || SV_Admin_IsIdOwner( id ) ) {
		return qfalse;
	}
	if ( newLevel < 0 || newLevel > 5 ) {
		return qfalse;
	}

	Q_strncpyz( idLower, id, sizeof( idLower ) );
	Q_strlwr( idLower );
	SV_Admin_Today( today );

	entries = (permEntry_t *)Z_Malloc( sizeof( permEntry_t ) * RWA_MAX_PERMS );
	count = SV_Admin_LoadPerms( entries, RWA_MAX_PERMS );

	for ( i = 0; i < count; i++ ) {
		if ( !Q_stricmp( entries[i].id, idLower ) ) {
			found = i;
			break;
		}
	}

	if ( newLevel == 0 ) {
		if ( found >= 0 ) {
			for ( i = found; i < count - 1; i++ ) {
				entries[i] = entries[i + 1];
			}
			count--;
		}
	} else {
		if ( found < 0 ) {
			if ( count >= RWA_MAX_PERMS ) {
				Z_Free( entries );
				return qfalse;
			}
			found = count++;
			Com_Memset( &entries[found], 0, sizeof( permEntry_t ) );
			Q_strncpyz( entries[found].id, idLower, sizeof( entries[found].id ) );
		}
		entries[found].level = newLevel;
		Q_strncpyz( entries[found].date, today, sizeof( entries[found].date ) );
		Q_strncpyz( entries[found].addedBy, ( addedBy && addedBy[0] ) ? addedBy : "server", sizeof( entries[found].addedBy ) );
	}

	ok = SV_Admin_SavePerms( entries, count );
	Z_Free( entries );
	return ok;
}

// ---------------- Bans & Kicks (banlist.txt) ----------------

static qboolean SV_Admin_BanHasId( const char *ids, const char *targetId ) {
	const char *p;
	char tok[RWA_ID_HEX_SIZE];
	int len;

	if ( !ids || !ids[0] || !strcmp( ids, "-" ) || !targetId || !targetId[0] ) {
		return qfalse;
	}
	p = ids;
	while ( *p ) {
		const char *comma = strchr( p, ',' );
		len = comma ? (int)( comma - p ) : (int)strlen( p );
		if ( len > 0 && len < (int)sizeof( tok ) ) {
			Com_Memcpy( tok, p, len );
			tok[len] = '\0';
			if ( !Q_stricmp( tok, targetId ) ) {
				return qtrue;
			}
		}
		if ( !comma ) {
			break;
		}
		p = comma + 1;
	}
	return qfalse;
}

static void SV_Admin_BanAddId( char *ids, int maxLen, const char *newId ) {
	char idLower[RWA_ID_HEX_SIZE];
	if ( !newId || !newId[0] ) {
		return;
	}
	Q_strncpyz( idLower, newId, sizeof( idLower ) );
	Q_strlwr( idLower );
	if ( SV_Admin_BanHasId( ids, idLower ) ) {
		return;
	}
	if ( !ids[0] || !strcmp( ids, "-" ) ) {
		Q_strncpyz( ids, idLower, maxLen );
	} else {
		Q_strcat( ids, maxLen, "," );
		Q_strcat( ids, maxLen, idLower );
	}
}

static qboolean SV_Admin_IpMatches( const char *pattern, const char *ip ) {
	if ( !pattern || !pattern[0] || !strcmp( pattern, "-" ) || !ip || !ip[0] ) {
		return qfalse;
	}
	if ( !Q_stricmp( ip, "localhost" ) ) {
		return qfalse;
	}
	if ( strchr( pattern, '*' ) || strchr( pattern, '?' ) ) {
		return Com_Filter( pattern, ip );
	}
	return !Q_stricmp( pattern, ip );
}

static qboolean SV_Admin_BanExpired( const banEntry_t *e, int64_t now ) {
	if ( e->expires == 0 || e->expires == -1 ) {
		return qfalse;
	}
	return e->expires <= now;
}

static int SV_Admin_LoadBans( banEntry_t *entries, int maxEntries ) {
	char path[MAX_OSPATH];
	char *text, *p;
	int count = 0;

	SV_Admin_BuildHomePath( RWA_BAN_FILE, path, sizeof( path ) );
	text = SV_Admin_ReadFileText( path );
	if ( !text ) {
		return 0;
	}

	p = text;
	while ( *p && count < maxEntries ) {
		char line[1024];
		char *nl = strchr( p, '\n' );
		int len;
		const char *lp;
		const char *tok;
		banEntry_t e;

		if ( nl ) {
			len = (int)( nl - p );
			p = nl + 1;
		} else {
			len = (int)strlen( p );
			p += len;
		}
		if ( len <= 0 ) {
			continue;
		}
		if ( len >= (int)sizeof( line ) ) {
			len = (int)sizeof( line ) - 1;
		}
		Com_Memcpy( line, nl ? ( p - 1 - len ) : ( p - len ), len );
		line[len] = '\0';

		lp = line;
		tok = COM_ParseExt( &lp, qfalse );
		if ( !tok[0] || tok[0] == '#' || ( tok[0] == '/' && tok[1] == '/' ) ) {
			continue;
		}

		Com_Memset( &e, 0, sizeof( e ) );
		if ( !Q_stricmp( tok, "kick" ) ) {
			e.isKick = qtrue;
		} else if ( !Q_stricmp( tok, "ban" ) ) {
			e.isKick = qfalse;
		} else {
			continue;
		}

		tok = COM_ParseExt( &lp, qfalse );
		if ( !tok[0] ) continue;
		Q_strncpyz( e.ids, tok, sizeof( e.ids ) );

		tok = COM_ParseExt( &lp, qfalse );
		if ( !tok[0] ) continue;
		Q_strncpyz( e.ip, tok, sizeof( e.ip ) );

		tok = COM_ParseExt( &lp, qfalse );
		if ( !tok[0] ) continue;
		e.expires = (int64_t)strtoll( tok, NULL, 10 );

		tok = COM_ParseExt( &lp, qfalse );
		Q_strncpyz( e.date, tok[0] ? tok : "1970-01-01", sizeof( e.date ) );

		tok = COM_ParseExt( &lp, qfalse );
		Q_strncpyz( e.by, tok[0] ? tok : "server", sizeof( e.by ) );

		tok = COM_ParseExt( &lp, qfalse );
		Q_strncpyz( e.reason, tok[0] ? tok : "no reason given", sizeof( e.reason ) );

		entries[count++] = e;
	}

	Z_Free( text );
	return count;
}

static qboolean SV_Admin_SaveBans( const banEntry_t *entries, int count ) {
	int cap = 256 + count * 512;
	char *buf = (char *)Z_Malloc( cap );
	int pos = 0;
	int i;
	qboolean ok;

	pos += Com_sprintf( buf + pos, cap - pos, "# RWA banlist.txt: type ids ip expires date by reason\n" );
	for ( i = 0; i < count; i++ ) {
		char bySafe[64], reasonSafe[256];
		SV_Admin_SanitizeQuoted( entries[i].by, bySafe, sizeof( bySafe ) );
		SV_Admin_SanitizeQuoted( entries[i].reason, reasonSafe, sizeof( reasonSafe ) );
		pos += Com_sprintf( buf + pos, cap - pos, "%s %s %s %lld %s \"%s\" \"%s\"\n",
			entries[i].isKick ? "kick" : "ban",
			entries[i].ids[0] ? entries[i].ids : "-",
			entries[i].ip[0] ? entries[i].ip : "-",
			(long long)entries[i].expires,
			entries[i].date,
			bySafe,
			reasonSafe );
	}
	ok = SV_Admin_AtomicWrite( RWA_BAN_FILE, buf, pos );
	Z_Free( buf );
	return ok;
}

void SV_Admin_FormatRemaining( int64_t expires, char *out, int outSize ) {
	int64_t now, rem;
	int64_t years, months, days, hours, mins, secs;
	char part[64];

	if ( expires == -1 ) {
		Q_strncpyz( out, "until this map ends", outSize );
		return;
	}
	if ( expires == 0 ) {
		Q_strncpyz( out, "permanent", outSize );
		return;
	}

	now = (int64_t)time( NULL );
	rem = expires - now;
	if ( rem <= 0 ) {
		Q_strncpyz( out, "expired", outSize );
		return;
	}

	years = rem / ( 365 * 86400 );
	rem %= ( 365 * 86400 );
	months = rem / ( 30 * 86400 );
	rem %= ( 30 * 86400 );
	days = rem / 86400;
	rem %= 86400;
	hours = rem / 3600;
	rem %= 3600;
	mins = rem / 60;
	secs = rem % 60;

	out[0] = '\0';
	if ( years > 0 ) {
		Com_sprintf( part, sizeof( part ), "%lld %s", (long long)years, years == 1 ? "year" : "years" );
		Q_strcat( out, outSize, part );
	}
	if ( months > 0 ) {
		if ( out[0] ) Q_strcat( out, outSize, " " );
		Com_sprintf( part, sizeof( part ), "%lld %s", (long long)months, months == 1 ? "month" : "months" );
		Q_strcat( out, outSize, part );
	}
	if ( days > 0 ) {
		if ( out[0] ) Q_strcat( out, outSize, " " );
		Com_sprintf( part, sizeof( part ), "%lld %s", (long long)days, days == 1 ? "day" : "days" );
		Q_strcat( out, outSize, part );
	}
	if ( hours > 0 ) {
		if ( out[0] ) Q_strcat( out, outSize, " " );
		Com_sprintf( part, sizeof( part ), "%lld %s", (long long)hours, hours == 1 ? "hour" : "hours" );
		Q_strcat( out, outSize, part );
	}
	if ( mins > 0 ) {
		if ( out[0] ) Q_strcat( out, outSize, " " );
		Com_sprintf( part, sizeof( part ), "%lld %s", (long long)mins, mins == 1 ? "minute" : "minutes" );
		Q_strcat( out, outSize, part );
	}
	if ( !out[0] ) {
		Com_sprintf( out, outSize, "%lld %s", (long long)secs, secs == 1 ? "second" : "seconds" );
	}
}

void SV_Admin_FormatBanMessage( qboolean isKick, const char *reason, int64_t expires, char *out, int outSize ) {
	char remStr[128];
	const char *r = ( reason && reason[0] ) ? reason : "no reason given";
	SV_Admin_FormatRemaining( expires, remStr, sizeof( remStr ) );
	if ( expires == 0 ) {
		Com_sprintf( out, outSize, "You were %s for %s.\nDuration: permanent",
			isKick ? "kicked" : "banned", r );
	} else {
		Com_sprintf( out, outSize, "You were %s for %s.\nTime remaining: %s",
			isKick ? "kicked" : "banned", r, remStr );
	}
}

qboolean SV_Admin_CheckConnectBan( const char *verifiedId, const netadr_t *from, char *outReason, int outSize ) {
	banEntry_t *entries;
	int count, i;
	int64_t now;
	const char *ipStr;
	qboolean matched = qfalse;
	qboolean pruned = qfalse;

	// Owner (local loopback or reqserverowner) is never blocked
	if ( from && from->type == NA_LOOPBACK ) {
		return qfalse;
	}
	if ( verifiedId && SV_Admin_IsIdOwner( verifiedId ) ) {
		return qfalse;
	}

	// RWA: only in-process NA_LOOPBACK is localhost; 127.0.0.1 UDP is a real IP
	ipStr = ( from && from->type != NA_LOOPBACK ) ? NET_AdrToString( from ) : "localhost";
	now = (int64_t)time( NULL );

	entries = (banEntry_t *)Z_Malloc( sizeof( banEntry_t ) * RWA_MAX_BANS );
	count = SV_Admin_LoadBans( entries, RWA_MAX_BANS );

	for ( i = 0; i < count; ) {
		if ( SV_Admin_BanExpired( &entries[i], now ) ) {
			int j;
			for ( j = i; j < count - 1; j++ ) {
				entries[j] = entries[j + 1];
			}
			count--;
			pruned = qtrue;
			continue;
		}
		if ( !matched ) {
			if ( ( verifiedId && verifiedId[0] && SV_Admin_BanHasId( entries[i].ids, verifiedId ) ) ||
				SV_Admin_IpMatches( entries[i].ip, ipStr ) ) {
				SV_Admin_FormatBanMessage( entries[i].isKick, entries[i].reason, entries[i].expires, outReason, outSize );
				matched = qtrue;
			}
		}
		i++;
	}

	if ( pruned ) {
		SV_Admin_SaveBans( entries, count );
	}
	Z_Free( entries );
	return matched;
}

void SV_Admin_OnMapChange( void ) {
	banEntry_t *entries;
	int count, i;
	int64_t now = (int64_t)time( NULL );
	qboolean changed = qfalse;

	entries = (banEntry_t *)Z_Malloc( sizeof( banEntry_t ) * RWA_MAX_BANS );
	count = SV_Admin_LoadBans( entries, RWA_MAX_BANS );
	for ( i = 0; i < count; ) {
		if ( entries[i].expires == -1 || SV_Admin_BanExpired( &entries[i], now ) ) {
			int j;
			for ( j = i; j < count - 1; j++ ) {
				entries[j] = entries[j + 1];
			}
			count--;
			changed = qtrue;
		} else {
			i++;
		}
	}
	if ( changed ) {
		SV_Admin_SaveBans( entries, count );
	}
	Z_Free( entries );
}

// Parse duration token (e.g. "30m", "2h", "7d", "2w", "1mo", "1y", "perm", "0", or plain minutes)
// Returns qtrue on success; *outSeconds = 0 for permanent, >0 for duration in seconds.
static qboolean SV_Admin_ParseDuration( const char *str, int64_t *outSeconds ) {
	char *end;
	long long val;

	if ( !str || !str[0] ) {
		return qfalse;
	}
	if ( !Q_stricmp( str, "perm" ) || !Q_stricmp( str, "permanent" ) || !Q_stricmp( str, "forever" ) || !strcmp( str, "0" ) ) {
		*outSeconds = 0;
		return qtrue;
	}
	if ( str[0] < '0' || str[0] > '9' ) {
		return qfalse;
	}
	val = strtoll( str, &end, 10 );
	if ( val <= 0 ) {
		return qfalse;
	}
	if ( !end[0] || !Q_stricmp( end, "m" ) || !Q_stricmp( end, "min" ) || !Q_stricmp( end, "mins" ) || !Q_stricmp( end, "minute" ) || !Q_stricmp( end, "minutes" ) ) {
		*outSeconds = val * 60;
		return qtrue;
	}
	if ( !Q_stricmp( end, "s" ) || !Q_stricmp( end, "sec" ) || !Q_stricmp( end, "secs" ) || !Q_stricmp( end, "second" ) || !Q_stricmp( end, "seconds" ) ) {
		*outSeconds = val;
		return qtrue;
	}
	if ( !Q_stricmp( end, "h" ) || !Q_stricmp( end, "hr" ) || !Q_stricmp( end, "hrs" ) || !Q_stricmp( end, "hour" ) || !Q_stricmp( end, "hours" ) ) {
		*outSeconds = val * 3600;
		return qtrue;
	}
	if ( !Q_stricmp( end, "d" ) || !Q_stricmp( end, "day" ) || !Q_stricmp( end, "days" ) ) {
		*outSeconds = val * 86400;
		return qtrue;
	}
	if ( !Q_stricmp( end, "w" ) || !Q_stricmp( end, "wk" ) || !Q_stricmp( end, "wks" ) || !Q_stricmp( end, "week" ) || !Q_stricmp( end, "weeks" ) ) {
		*outSeconds = val * 7 * 86400;
		return qtrue;
	}
	if ( !Q_stricmp( end, "mo" ) || !Q_stricmp( end, "mon" ) || !Q_stricmp( end, "month" ) || !Q_stricmp( end, "months" ) ) {
		*outSeconds = val * 30 * 86400;
		return qtrue;
	}
	if ( !Q_stricmp( end, "y" ) || !Q_stricmp( end, "yr" ) || !Q_stricmp( end, "yrs" ) || !Q_stricmp( end, "year" ) || !Q_stricmp( end, "years" ) ) {
		*outSeconds = val * 365 * 86400;
		return qtrue;
	}
	return qfalse;
}

// ---------------- Legacy filter.txt / g_banIPs one-time import ----------------

void SV_Admin_ImportLegacyBans( void ) {
	banEntry_t *entries;
	int count;
	qboolean changed = qfalse;
	char today[16];
	const char *banIPs;
	const char *filterBan;

	SV_Admin_Today( today );
	entries = (banEntry_t *)Z_Malloc( sizeof( banEntry_t ) * RWA_MAX_BANS );
	count = SV_Admin_LoadBans( entries, RWA_MAX_BANS );

	// 1. One-time import of legacy <fs_homepath>/<fs_game>/filter.txt
	if ( !sv_legacyFilterImported ) {
		char filterPath[MAX_OSPATH];
		const char *home = Cvar_VariableString( "fs_homepath" );
		const char *game = Cvar_VariableString( "fs_game" );
		char *text;

		sv_legacyFilterImported = qtrue;
		if ( !game || !game[0] ) {
			game = BASEGAME;
		}
		if ( home && home[0] ) {
			Com_sprintf( filterPath, sizeof( filterPath ), "%s%c%s%cfilter.txt", home, PATH_SEP, game, PATH_SEP );
			text = SV_Admin_ReadFileText( filterPath );
			if ( text ) {
				char *p = text;
				int imported = 0;
				while ( *p && count < RWA_MAX_BANS ) {
					char line[512];
					char *nl = strchr( p, '\n' );
					int len = nl ? (int)( nl - p ) : (int)strlen( p );
					const char *lp;
					const char *tok;
					char ipBuf[64] = "";
					char reasonBuf[256] = "imported from filter.txt";
					qboolean hasDrop = qfalse;
					int i;
					qboolean exists = qfalse;

					if ( len >= (int)sizeof( line ) ) len = (int)sizeof( line ) - 1;
					Com_Memcpy( line, p, len );
					line[len] = '\0';
					p = nl ? ( nl + 1 ) : ( p + len );

					lp = line;
					while ( ( tok = COM_ParseExt( &lp, qfalse ) )[0] ) {
						if ( !Q_stricmp( tok, "ip" ) ) {
							tok = COM_ParseExt( &lp, qfalse );
							if ( !strcmp( tok, "==" ) || !strcmp( tok, "*" ) ) {
								tok = COM_ParseExt( &lp, qfalse );
							}
							if ( tok[0] ) {
								Q_strncpyz( ipBuf, tok, sizeof( ipBuf ) );
							}
						} else if ( !Q_stricmp( tok, "drop" ) ) {
							hasDrop = qtrue;
							tok = COM_ParseExt( &lp, qfalse );
							if ( tok[0] && tok[0] != '}' ) {
								Q_strncpyz( reasonBuf, tok, sizeof( reasonBuf ) );
							}
						}
					}
					if ( !ipBuf[0] || !hasDrop ) {
						continue;
					}
					for ( i = 0; i < count; i++ ) {
						if ( !Q_stricmp( entries[i].ip, ipBuf ) ) {
							exists = qtrue;
							break;
						}
					}
					if ( !exists ) {
						banEntry_t e;
						Com_Memset( &e, 0, sizeof( e ) );
						e.isKick = qfalse;
						Q_strncpyz( e.ids, "-", sizeof( e.ids ) );
						Q_strncpyz( e.ip, ipBuf, sizeof( e.ip ) );
						e.expires = 0;
						Q_strncpyz( e.date, today, sizeof( e.date ) );
						Q_strncpyz( e.by, "filter.txt", sizeof( e.by ) );
						Q_strncpyz( e.reason, reasonBuf, sizeof( e.reason ) );
						entries[count++] = e;
						changed = qtrue;
						imported++;
					}
				}
				Z_Free( text );
				if ( imported > 0 ) {
					Com_Printf( "SV_Admin: imported %d IP ban(s) from legacy filter.txt into banlist.txt\n", imported );
				}
			}
		}
	}

	// 2. One-time import of legacy g_banIPs cvar (if still set in an old server cfg)
	banIPs = Cvar_VariableString( "g_banIPs" );
	filterBan = Cvar_VariableString( "g_filterBan" );
	if ( banIPs && banIPs[0] && ( !filterBan[0] || atoi( filterBan ) != 0 ) ) {
		const char *lp = banIPs;
		const char *tok;
		int imported = 0;
		while ( ( tok = COM_ParseExt( &lp, qfalse ) )[0] && count < RWA_MAX_BANS ) {
			int i;
			qboolean exists = qfalse;
			for ( i = 0; i < count; i++ ) {
				if ( !Q_stricmp( entries[i].ip, tok ) ) {
					exists = qtrue;
					break;
				}
			}
			if ( !exists ) {
				banEntry_t e;
				Com_Memset( &e, 0, sizeof( e ) );
				e.isKick = qfalse;
				Q_strncpyz( e.ids, "-", sizeof( e.ids ) );
				Q_strncpyz( e.ip, tok, sizeof( e.ip ) );
				e.expires = 0;
				Q_strncpyz( e.date, today, sizeof( e.date ) );
				Q_strncpyz( e.by, "g_banIPs", sizeof( e.by ) );
				Q_strncpyz( e.reason, "imported from g_banIPs", sizeof( e.reason ) );
				entries[count++] = e;
				changed = qtrue;
				imported++;
			}
		}
		// Clear in memory only (never rewrite user's saved cfg)
		Cvar_Set2( "g_banIPs", "", qtrue );
		if ( imported > 0 ) {
			Com_Printf( "SV_Admin: imported %d IP ban(s) from legacy g_banIPs into banlist.txt\n", imported );
		}
	}

	if ( changed ) {
		SV_Admin_SaveBans( entries, count );
	}
	Z_Free( entries );
}

// ---------------- Aliases (aliases.txt) ----------------

static int SV_Admin_LoadAliases( aliasRecord_t *recs, int maxRecs ) {
	char path[MAX_OSPATH];
	char *text, *p;
	int count = 0;
	aliasRecord_t *cur = NULL;

	SV_Admin_BuildHomePath( RWA_ALIAS_FILE, path, sizeof( path ) );
	text = SV_Admin_ReadFileText( path );
	if ( !text ) {
		return 0;
	}

	p = text;
	while ( *p ) {
		char line[512];
		char *nl = strchr( p, '\n' );
		int len = nl ? (int)( nl - p ) : (int)strlen( p );
		const char *lp;
		const char *tok;

		if ( len >= (int)sizeof( line ) ) len = (int)sizeof( line ) - 1;
		Com_Memcpy( line, p, len );
		line[len] = '\0';
		p = nl ? ( nl + 1 ) : ( p + len );

		lp = line;
		tok = COM_ParseExt( &lp, qfalse );
		if ( !tok[0] || tok[0] == '#' ) {
			continue;
		}
		if ( !Q_stricmp( tok, "id" ) ) {
			tok = COM_ParseExt( &lp, qfalse );
			if ( SV_Admin_IsValidHexId( tok ) && count < maxRecs ) {
				cur = &recs[count++];
				Com_Memset( cur, 0, sizeof( *cur ) );
				Q_strncpyz( cur->id, tok, sizeof( cur->id ) );
				Q_strlwr( cur->id );
			} else {
				cur = NULL;
			}
		} else if ( cur && cur->numNames < RWA_MAX_ALIASES_PER ) {
			aliasName_t an;
			Com_Memset( &an, 0, sizeof( an ) );
			Q_strncpyz( an.firstDate, tok, sizeof( an.firstDate ) );
			tok = COM_ParseExt( &lp, qfalse );
			if ( !tok[0] ) continue;
			Q_strncpyz( an.lastDate, tok, sizeof( an.lastDate ) );
			tok = COM_ParseExt( &lp, qfalse );
			if ( !tok[0] ) continue;
			Q_strncpyz( an.name, tok, sizeof( an.name ) );
			cur->names[cur->numNames++] = an;
		}
	}

	Z_Free( text );
	return count;
}

static qboolean SV_Admin_SaveAliases( const aliasRecord_t *recs, int count ) {
	int cap = 256 + count * ( 64 + RWA_MAX_ALIASES_PER * 112 );
	char *buf = (char *)Z_Malloc( cap );
	int pos = 0;
	int i, j;
	qboolean ok;

	pos += Com_sprintf( buf + pos, cap - pos, "# RWA aliases.txt: id <id> followed by firstDate lastDate \"name\"\n" );
	for ( i = 0; i < count; i++ ) {
		pos += Com_sprintf( buf + pos, cap - pos, "id %s\n", recs[i].id );
		for ( j = 0; j < recs[i].numNames; j++ ) {
			char nameSafe[64];
			SV_Admin_SanitizeQuoted( recs[i].names[j].name, nameSafe, sizeof( nameSafe ) );
			pos += Com_sprintf( buf + pos, cap - pos, "  %s %s \"%s\"\n",
				recs[i].names[j].firstDate, recs[i].names[j].lastDate, nameSafe );
		}
	}
	ok = SV_Admin_AtomicWrite( RWA_ALIAS_FILE, buf, pos );
	Z_Free( buf );
	return ok;
}

void SV_Admin_RecordAlias( const char *verifiedId, const char *name ) {
	aliasRecord_t *recs;
	int count, i, j, recIdx = -1;
	char idLower[RWA_ID_HEX_SIZE];
	char cleanNew[64];
	char today[16];

	if ( !SV_Admin_IsValidHexId( verifiedId ) || !name || !name[0] ) {
		return;
	}
	Q_strncpyz( idLower, verifiedId, sizeof( idLower ) );
	Q_strlwr( idLower );
	Q_strncpyz( cleanNew, name, sizeof( cleanNew ) );
	Q_CleanStr( cleanNew );
	if ( !cleanNew[0] ) {
		return;
	}
	SV_Admin_Today( today );

	recs = (aliasRecord_t *)Z_Malloc( sizeof( aliasRecord_t ) * RWA_MAX_ALIAS_IDS );
	count = SV_Admin_LoadAliases( recs, RWA_MAX_ALIAS_IDS );

	for ( i = 0; i < count; i++ ) {
		if ( !Q_stricmp( recs[i].id, idLower ) ) {
			recIdx = i;
			break;
		}
	}
	if ( recIdx < 0 ) {
		if ( count >= RWA_MAX_ALIAS_IDS ) {
			Z_Free( recs );
			return;
		}
		recIdx = count++;
		Com_Memset( &recs[recIdx], 0, sizeof( aliasRecord_t ) );
		Q_strncpyz( recs[recIdx].id, idLower, sizeof( recs[recIdx].id ) );
	}

	// Compare without colors; keep latest coloring and update lastDate
	for ( j = 0; j < recs[recIdx].numNames; j++ ) {
		char cleanOld[64];
		Q_strncpyz( cleanOld, recs[recIdx].names[j].name, sizeof( cleanOld ) );
		Q_CleanStr( cleanOld );
		if ( !Q_stricmp( cleanOld, cleanNew ) ) {
			Q_strncpyz( recs[recIdx].names[j].name, name, sizeof( recs[recIdx].names[j].name ) );
			Q_strncpyz( recs[recIdx].names[j].lastDate, today, sizeof( recs[recIdx].names[j].lastDate ) );
			SV_Admin_SaveAliases( recs, count );
			Z_Free( recs );
			return;
		}
	}

	if ( recs[recIdx].numNames >= RWA_MAX_ALIASES_PER ) {
		// Shift out oldest
		for ( j = 0; j < RWA_MAX_ALIASES_PER - 1; j++ ) {
			recs[recIdx].names[j] = recs[recIdx].names[j + 1];
		}
		recs[recIdx].numNames = RWA_MAX_ALIASES_PER - 1;
	}
	j = recs[recIdx].numNames++;
	Q_strncpyz( recs[recIdx].names[j].firstDate, today, sizeof( recs[recIdx].names[j].firstDate ) );
	Q_strncpyz( recs[recIdx].names[j].lastDate, today, sizeof( recs[recIdx].names[j].lastDate ) );
	Q_strncpyz( recs[recIdx].names[j].name, name, sizeof( recs[recIdx].names[j].name ) );

	SV_Admin_SaveAliases( recs, count );
	Z_Free( recs );
}

// ---------------- Console commands (cp, ban, unban, banlist) ----------------

void SV_Admin_Cp_f( void ) {
	const char *arg1;
	int cnum;
	qboolean isNum = qtrue;
	int i;

	if ( !com_sv_running->integer ) {
		Com_Printf( "Server is not running.\n" );
		return;
	}
	if ( Cmd_Argc() < 2 ) {
		Com_Printf( "Usage: cp [clientnum] <text>\n" );
		return;
	}

	arg1 = Cmd_Argv( 1 );
	if ( Cmd_Argc() >= 3 && arg1[0] >= '0' && arg1[0] <= '9' ) {
		for ( i = 0; arg1[i]; i++ ) {
			if ( arg1[i] < '0' || arg1[i] > '9' ) {
				isNum = qfalse;
				break;
			}
		}
		if ( isNum ) {
			cnum = atoi( arg1 );
			if ( cnum >= 0 && cnum < sv.maxclients && svs.clients[cnum].state >= CS_CONNECTED ) {
				SV_SendServerCommand( &svs.clients[cnum], "cp \"%s\"", Cmd_ArgsFrom( 2 ) );
				return;
			}
		}
	}

	SV_SendServerCommand( NULL, "cp \"%s\"", Cmd_ArgsFrom( 1 ) );
}

void SV_Admin_Ban_f( void ) {
	const char *target, *durStr, *reason;
	int64_t durSec = 0, expires = 0;
	qboolean noIp = qfalse;
	int argIdx = 2;
	char out[256];
	char payload[512];

	if ( !com_sv_running->integer ) {
		Com_Printf( "Server is not running.\n" );
		return;
	}
	if ( Cmd_Argc() < 3 ) {
		Com_Printf( "Usage: ban <clientnum|id|ip> <duration|perm> [-noip] [reason]\n" );
		return;
	}
	target = Cmd_Argv( 1 );
	durStr = Cmd_Argv( 2 );
	if ( !SV_Admin_ParseDuration( durStr, &durSec ) ) {
		Com_Printf( "Invalid duration '%s'. Examples: 30m, 2h, 7d, 1y, perm\n", durStr );
		return;
	}
	expires = ( durSec == 0 ) ? 0 : ( (int64_t)time( NULL ) + durSec );
	argIdx = 3;
	if ( Cmd_Argc() > argIdx && !Q_stricmp( Cmd_Argv( argIdx ), "-noip" ) ) {
		noIp = qtrue;
		argIdx++;
	}
	reason = ( Cmd_Argc() > argIdx ) ? Cmd_ArgsFrom( argIdx ) : "banned by console";
	Com_sprintf( payload, sizeof( payload ), "%lld|console|%s", (long long)expires, reason );
	SV_Admin_Syscall( RWA_ADMIN_ADD_BAN, 0, noIp ? 1 : 0, target, payload, out, sizeof( out ) );
	Com_Printf( "%s\n", out );
}

void SV_Admin_Unban_f( void ) {
	char out[256];
	if ( Cmd_Argc() < 2 ) {
		Com_Printf( "Usage: unban <id|ip|#index>\n" );
		return;
	}
	SV_Admin_Syscall( RWA_ADMIN_UNBAN, 0, 0, Cmd_Argv( 1 ), NULL, out, sizeof( out ) );
	Com_Printf( "%s\n", out );
}

void SV_Admin_Banlist_f( void ) {
	char out[4096];
	SV_Admin_Syscall( RWA_ADMIN_BANLIST, 0, 0, NULL, NULL, out, sizeof( out ) );
	Com_Printf( "%s", out );
}

// ---------------- Init ----------------

void SV_Admin_Init( void ) {
	// RWA: owner ID cvar — hidden from rcon, cvarlist, serverinfo, VMs, and all output
	sv_reqserverowner = Cvar_Get( "reqserverowner", "", CVAR_PRIVATE | CVAR_SECRET | CVAR_NOTABCOMPLETE );
	Cmd_AddCommand( "cp", SV_Admin_Cp_f );
	Cmd_AddCommand( "ban", SV_Admin_Ban_f );
	Cmd_AddCommand( "unban", SV_Admin_Unban_f );
	Cmd_AddCommand( "banlist", SV_Admin_Banlist_f );
}

// ---------------- Game VM Syscall Bridge ----------------

// Simple edit distance for map name suggestions
static int SV_Admin_EditDist( const char *a, const char *b ) {
	int la = (int)strlen( a );
	int lb = (int)strlen( b );
	int dp[65][65];
	int i, j;
	if ( la > 64 ) la = 64;
	if ( lb > 64 ) lb = 64;
	for ( i = 0; i <= la; i++ ) dp[i][0] = i;
	for ( j = 0; j <= lb; j++ ) dp[0][j] = j;
	for ( i = 1; i <= la; i++ ) {
		for ( j = 1; j <= lb; j++ ) {
			int ca = ( a[i - 1] >= 'A' && a[i - 1] <= 'Z' ) ? ( a[i - 1] + 32 ) : a[i - 1];
			int cb = ( b[j - 1] >= 'A' && b[j - 1] <= 'Z' ) ? ( b[j - 1] + 32 ) : b[j - 1];
			int cost = ( ca == cb ) ? 0 : 1;
			int d1 = dp[i - 1][j] + 1;
			int d2 = dp[i][j - 1] + 1;
			int d3 = dp[i - 1][j - 1] + cost;
			int m = d1 < d2 ? d1 : d2;
			dp[i][j] = m < d3 ? m : d3;
		}
	}
	return dp[la][lb];
}

static int SV_Admin_HandleAddBan( qboolean isKick, qboolean noIp, const char *target, const char *payload, char *out, int outSize ) {
	banEntry_t *entries;
	int count, i;
	int64_t expires = 0;
	char by[64] = "admin";
	char reason[256] = "no reason given";
	char idBuf[RWA_ID_HEX_SIZE] = "";
	char ipBuf[64] = "-";
	char today[16];
	char dropMsg[512];
	const char *p1, *p2;
	qboolean isClientNum = qtrue;
	int cnum = -1;

	if ( !target || !target[0] || !payload ) {
		Q_strncpyz( out, "Invalid ban parameters.", outSize );
		return 0;
	}

	// Parse payload: "<expires>|<by>|<reason>"
	p1 = strchr( payload, '|' );
	if ( !p1 ) {
		Q_strncpyz( out, "Invalid ban payload.", outSize );
		return 0;
	}
	// RWA: leading '+' means relative duration in seconds from now (used by QVM)
	if ( payload[0] == '+' ) {
		expires = (int64_t)time( NULL ) + (int64_t)strtoll( payload + 1, NULL, 10 );
	} else {
		expires = (int64_t)strtoll( payload, NULL, 10 );
	}
	p2 = strchr( p1 + 1, '|' );
	if ( p2 ) {
		int byLen = (int)( p2 - ( p1 + 1 ) );
		if ( byLen >= (int)sizeof( by ) ) byLen = (int)sizeof( by ) - 1;
		Com_Memcpy( by, p1 + 1, byLen );
		by[byLen] = '\0';
		Q_strncpyz( reason, p2 + 1, sizeof( reason ) );
	}

	// Resolve target: clientNum, 32-hex ID, or IP address
	for ( i = 0; target[i]; i++ ) {
		if ( target[i] < '0' || target[i] > '9' ) {
			isClientNum = qfalse;
			break;
		}
	}
	if ( isClientNum ) {
		cnum = atoi( target );
		if ( cnum < 0 || cnum >= sv.maxclients || !svs.clients || svs.clients[cnum].state == CS_FREE ) {
			Com_sprintf( out, outSize, "Client %d is not connected.", cnum );
			return 0;
		}
		if ( svs.clients[cnum].netchan.remoteAddress.type == NA_BOT ) {
			Q_strncpyz( out, "Bots cannot be added to banlist.txt (use !removebot).", outSize );
			return 0;
		}
		if ( SV_Admin_IsClientOwner( cnum ) ) {
			Q_strncpyz( out, "Cannot kick or ban the server owner.", outSize );
			return 0;
		}
		if ( svs.clients[cnum].idVerified ) {
			Q_strncpyz( idBuf, svs.clients[cnum].verifiedId, sizeof( idBuf ) );
			Q_strlwr( idBuf );
		}
		if ( !noIp && svs.clients[cnum].netchan.remoteAddress.type != NA_LOOPBACK ) {
			Q_strncpyz( ipBuf, NET_AdrToString( &svs.clients[cnum].netchan.remoteAddress ), sizeof( ipBuf ) );
		}
	} else if ( SV_Admin_IsValidHexId( target ) ) {
		if ( SV_Admin_IsIdOwner( target ) ) {
			Q_strncpyz( out, "Cannot kick or ban the server owner.", outSize );
			return 0;
		}
		Q_strncpyz( idBuf, target, sizeof( idBuf ) );
		Q_strlwr( idBuf );
		// Check if that ID is currently connected so we can capture IP if !noIp
		for ( i = 0; i < sv.maxclients && svs.clients; i++ ) {
			if ( svs.clients[i].state >= CS_CONNECTED && svs.clients[i].idVerified &&
				!Q_stricmp( svs.clients[i].verifiedId, idBuf ) ) {
				cnum = i;
				if ( !noIp && svs.clients[i].netchan.remoteAddress.type != NA_LOOPBACK ) {
					Q_strncpyz( ipBuf, NET_AdrToString( &svs.clients[i].netchan.remoteAddress ), sizeof( ipBuf ) );
				}
				break;
			}
		}
	} else {
		// Treat as IP address / mask
		Q_strncpyz( ipBuf, target, sizeof( ipBuf ) );
	}

	if ( !idBuf[0] && ( !ipBuf[0] || !strcmp( ipBuf, "-" ) ) ) {
		Q_strncpyz( out, "No valid player ID or IP to ban.", outSize );
		return 0;
	}

	SV_Admin_Today( today );
	entries = (banEntry_t *)Z_Malloc( sizeof( banEntry_t ) * RWA_MAX_BANS );
	count = SV_Admin_LoadBans( entries, RWA_MAX_BANS );
	if ( count >= RWA_MAX_BANS ) {
		Z_Free( entries );
		Q_strncpyz( out, "Ban list is full.", outSize );
		return 0;
	}

	Com_Memset( &entries[count], 0, sizeof( banEntry_t ) );
	entries[count].isKick = isKick;
	Q_strncpyz( entries[count].ids, idBuf[0] ? idBuf : "-", sizeof( entries[count].ids ) );
	Q_strncpyz( entries[count].ip, ipBuf[0] ? ipBuf : "-", sizeof( entries[count].ip ) );
	entries[count].expires = expires;
	Q_strncpyz( entries[count].date, today, sizeof( entries[count].date ) );
	Q_strncpyz( entries[count].by, by, sizeof( entries[count].by ) );
	Q_strncpyz( entries[count].reason, reason, sizeof( entries[count].reason ) );
	count++;

	SV_Admin_SaveBans( entries, count );
	Z_Free( entries );

	SV_Admin_FormatBanMessage( isKick, reason, expires, dropMsg, sizeof( dropMsg ) );

	// Kick any connected non-owner client matching this ban/kick
	for ( i = 0; i < sv.maxclients && svs.clients; i++ ) {
		client_t *cl = &svs.clients[i];
		if ( cl->state < CS_CONNECTED || cl->netchan.remoteAddress.type == NA_BOT ) {
			continue;
		}
		if ( SV_Admin_IsClientOwner( i ) ) {
			continue;
		}
		if ( i == cnum ||
			( idBuf[0] && cl->idVerified && !Q_stricmp( cl->verifiedId, idBuf ) ) ||
			( strcmp( ipBuf, "-" ) != 0 && SV_Admin_IpMatches( ipBuf, NET_AdrToString( &cl->netchan.remoteAddress ) ) ) ) {
			SV_DropClient( cl, dropMsg );
		}
	}

	{
		char remStr[128];
		SV_Admin_FormatRemaining( expires, remStr, sizeof( remStr ) );
		Com_sprintf( out, outSize, "%s %s (%s): %s",
			isKick ? "Kicked" : "Banned",
			idBuf[0] ? idBuf : ipBuf,
			remStr, reason );
	}
	return 1;
}

static int SV_Admin_HandleMoveId( int targetClientNum, const char *oldId, char *out, int outSize ) {
	client_t *cl;
	char oldLower[RWA_ID_HEX_SIZE];
	char newLower[RWA_ID_HEX_SIZE];
	int oldLevel;
	qboolean hadBan = qfalse;
	char dropMsg[512] = "";

	if ( !SV_Admin_IsValidHexId( oldId ) ) {
		Q_strncpyz( out, "Invalid old ID (must be 32 hex characters).", outSize );
		return 0;
	}
	if ( targetClientNum < 0 || targetClientNum >= sv.maxclients || !svs.clients ) {
		Q_strncpyz( out, "Invalid client number.", outSize );
		return 0;
	}
	cl = &svs.clients[targetClientNum];
	if ( cl->state < CS_CONNECTED || cl->netchan.remoteAddress.type == NA_BOT || !cl->idVerified ) {
		Q_strncpyz( out, "Target client is not a connected verified player.", outSize );
		return 0;
	}
	if ( SV_Admin_IsClientOwner( targetClientNum ) || SV_Admin_IsIdOwner( oldId ) ) {
		Q_strncpyz( out, "Cannot use !moveid on the server owner.", outSize );
		return 0;
	}

	Q_strncpyz( oldLower, oldId, sizeof( oldLower ) );
	Q_strlwr( oldLower );
	Q_strncpyz( newLower, cl->verifiedId, sizeof( newLower ) );
	Q_strlwr( newLower );

	if ( !Q_stricmp( oldLower, newLower ) ) {
		Q_strncpyz( out, "Old ID and target player ID are identical.", outSize );
		return 0;
	}

	// 1. Move permission level (if oldId had one)
	oldLevel = SV_Admin_GetIdLevel( oldLower );
	if ( oldLevel >= 1 && oldLevel <= 5 ) {
		SV_Admin_SetIdLevel( newLower, oldLevel, "moveid" );
		SV_Admin_SetIdLevel( oldLower, 0, "moveid" );
	}

	// 2. Merge aliases from oldLower into newLower
	{
		aliasRecord_t *recs = (aliasRecord_t *)Z_Malloc( sizeof( aliasRecord_t ) * RWA_MAX_ALIAS_IDS );
		int count = SV_Admin_LoadAliases( recs, RWA_MAX_ALIAS_IDS );
		int oldIdx = -1, newIdx = -1, i, j;

		for ( i = 0; i < count; i++ ) {
			if ( !Q_stricmp( recs[i].id, oldLower ) ) oldIdx = i;
			if ( !Q_stricmp( recs[i].id, newLower ) ) newIdx = i;
		}
		if ( oldIdx >= 0 ) {
			if ( newIdx < 0 ) {
				Q_strncpyz( recs[oldIdx].id, newLower, sizeof( recs[oldIdx].id ) );
			} else {
				for ( i = 0; i < recs[oldIdx].numNames; i++ ) {
					char cleanSrc[64];
					qboolean merged = qfalse;
					Q_strncpyz( cleanSrc, recs[oldIdx].names[i].name, sizeof( cleanSrc ) );
					Q_CleanStr( cleanSrc );
					for ( j = 0; j < recs[newIdx].numNames; j++ ) {
						char cleanDst[64];
						Q_strncpyz( cleanDst, recs[newIdx].names[j].name, sizeof( cleanDst ) );
						Q_CleanStr( cleanDst );
						if ( !Q_stricmp( cleanSrc, cleanDst ) ) {
							if ( strcmp( recs[oldIdx].names[i].firstDate, recs[newIdx].names[j].firstDate ) < 0 ) {
								Q_strncpyz( recs[newIdx].names[j].firstDate, recs[oldIdx].names[i].firstDate, 16 );
							}
							merged = qtrue;
							break;
						}
					}
					if ( !merged && recs[newIdx].numNames < RWA_MAX_ALIASES_PER ) {
						recs[newIdx].names[recs[newIdx].numNames++] = recs[oldIdx].names[i];
					}
				}
				for ( i = oldIdx; i < count - 1; i++ ) {
					recs[i] = recs[i + 1];
				}
				count--;
			}
			SV_Admin_SaveAliases( recs, count );
		}
		Z_Free( recs );
	}

	// 3. Move active ban/kick entries: add newLower to the SAME entry (keeping oldLower banned too)
	{
		banEntry_t *bans = (banEntry_t *)Z_Malloc( sizeof( banEntry_t ) * RWA_MAX_BANS );
		int count = SV_Admin_LoadBans( bans, RWA_MAX_BANS );
		int64_t now = (int64_t)time( NULL );
		int i;

		for ( i = 0; i < count; i++ ) {
			if ( SV_Admin_BanExpired( &bans[i], now ) ) {
				continue;
			}
			if ( SV_Admin_BanHasId( bans[i].ids, oldLower ) ) {
				SV_Admin_BanAddId( bans[i].ids, sizeof( bans[i].ids ), newLower );
				if ( !hadBan ) {
					SV_Admin_FormatBanMessage( bans[i].isKick, bans[i].reason, bans[i].expires, dropMsg, sizeof( dropMsg ) );
					hadBan = qtrue;
				}
			}
		}
		if ( hadBan ) {
			SV_Admin_SaveBans( bans, count );
		}
		Z_Free( bans );
	}

	if ( hadBan ) {
		SV_DropClient( cl, dropMsg );
		Com_sprintf( out, outSize, "Moved ID %s -> %s (including active ban; both IDs are now banned and player was removed).",
			oldLower, newLower );
	} else {
		Com_sprintf( out, outSize, "Moved ID %s -> %s (level %d and aliases transferred).",
			oldLower, newLower, oldLevel );
	}
	return 1;
}

int SV_Admin_Syscall( int op, int a1, int a2, const char *s1, const char *s2, char *out, int outSize ) {
	if ( out && outSize > 0 ) {
		out[0] = '\0';
	}

	switch ( (rwaAdminOp_t)op ) {
	case RWA_ADMIN_GET_CLIENT_LEVEL:
		return SV_Admin_GetClientLevel( a1 );

	case RWA_ADMIN_GET_CLIENT_ID:
		if ( a1 < 0 || a1 >= sv.maxclients || !svs.clients ) {
			return 0;
		}
		if ( svs.clients[a1].state == CS_FREE || svs.clients[a1].netchan.remoteAddress.type == NA_BOT ) {
			return 0;
		}
		// RWA: never expose the owner's ID to gamecode or admins
		if ( SV_Admin_IsClientOwner( a1 ) ) {
			return 0;
		}
		if ( !svs.clients[a1].idVerified || !svs.clients[a1].verifiedId[0] ) {
			return 0;
		}
		if ( out && outSize > 0 ) {
			Q_strncpyz( out, svs.clients[a1].verifiedId, outSize );
		}
		return 1;

	case RWA_ADMIN_GET_ID_LEVEL:
		return SV_Admin_GetIdLevel( s1 );

	case RWA_ADMIN_SET_PERM:
		return SV_Admin_SetIdLevel( s1, a1, s2 ) ? 1 : 0;

	case RWA_ADMIN_IS_BOT:
		if ( a1 < 0 || a1 >= sv.maxclients || !svs.clients || svs.clients[a1].state == CS_FREE ) {
			return 0;
		}
		return ( svs.clients[a1].netchan.remoteAddress.type == NA_BOT ) ? 1 : 0;

	case RWA_ADMIN_CHECK_BAN: {
		banEntry_t *entries = (banEntry_t *)Z_Malloc( sizeof( banEntry_t ) * RWA_MAX_BANS );
		int count = SV_Admin_LoadBans( entries, RWA_MAX_BANS );
		int64_t now = (int64_t)time( NULL );
		int i;
		const char *queryId = NULL;
		const char *queryIp = NULL;
		int found = 0;

		if ( a1 >= 0 && a1 < sv.maxclients && svs.clients && svs.clients[a1].state >= CS_CONNECTED ) {
			if ( svs.clients[a1].idVerified ) {
				queryId = svs.clients[a1].verifiedId;
			}
			if ( svs.clients[a1].netchan.remoteAddress.type != NA_LOOPBACK ) {
				queryIp = NET_AdrToString( &svs.clients[a1].netchan.remoteAddress );
			}
		} else if ( s1 && s1[0] ) {
			if ( SV_Admin_IsValidHexId( s1 ) ) {
				queryId = s1;
			} else {
				queryIp = s1;
			}
		}

		for ( i = 0; i < count; i++ ) {
			if ( SV_Admin_BanExpired( &entries[i], now ) ) {
				continue;
			}
			if ( ( queryId && SV_Admin_BanHasId( entries[i].ids, queryId ) ) ||
				( queryIp && SV_Admin_IpMatches( entries[i].ip, queryIp ) ) ) {
				if ( out && outSize > 0 ) {
					SV_Admin_FormatBanMessage( entries[i].isKick, entries[i].reason, entries[i].expires, out, outSize );
				}
				found = 1;
				break;
			}
		}
		Z_Free( entries );
		return found;
	}

	case RWA_ADMIN_ADD_BAN:
		return SV_Admin_HandleAddBan( a1 != 0, ( a2 & 1 ) != 0, s1, s2, out, outSize );

	case RWA_ADMIN_UNBAN: {
		banEntry_t *entries;
		int count, i, removed = 0;
		int targetIdx = -1;

		if ( !s1 || !s1[0] ) {
			Q_strncpyz( out, "Usage: !unban <id|ip|#index>", outSize );
			return 0;
		}
		if ( s1[0] == '#' && s1[1] >= '0' && s1[1] <= '9' ) {
			targetIdx = atoi( s1 + 1 ) - 1;
		}
		entries = (banEntry_t *)Z_Malloc( sizeof( banEntry_t ) * RWA_MAX_BANS );
		count = SV_Admin_LoadBans( entries, RWA_MAX_BANS );
		for ( i = 0; i < count; ) {
			qboolean match = qfalse;
			if ( targetIdx >= 0 ) {
				if ( i == targetIdx ) {
					match = qtrue;
					targetIdx = -2;
				}
			} else if ( SV_Admin_BanHasId( entries[i].ids, s1 ) || !Q_stricmp( entries[i].ip, s1 ) ) {
				match = qtrue;
			}
			if ( match ) {
				int j;
				for ( j = i; j < count - 1; j++ ) {
					entries[j] = entries[j + 1];
				}
				count--;
				removed++;
			} else {
				i++;
			}
		}
		if ( removed > 0 ) {
			SV_Admin_SaveBans( entries, count );
			Com_sprintf( out, outSize, "Removed %d ban/kick entry%s matching '%s'.",
				removed, removed == 1 ? "" : "s", s1 );
		} else {
			Com_sprintf( out, outSize, "No ban/kick entry matched '%s'.", s1 );
		}
		Z_Free( entries );
		return removed > 0 ? 1 : 0;
	}

	case RWA_ADMIN_BANLIST: {
		banEntry_t *entries = (banEntry_t *)Z_Malloc( sizeof( banEntry_t ) * RWA_MAX_BANS );
		int count = SV_Admin_LoadBans( entries, RWA_MAX_BANS );
		int64_t now = (int64_t)time( NULL );
		int i, active = 0;
		int pos = 0;

		for ( i = 0; i < count; i++ ) {
			char remStr[96];
			if ( SV_Admin_BanExpired( &entries[i], now ) ) {
				continue;
			}
			active++;
			SV_Admin_FormatRemaining( entries[i].expires, remStr, sizeof( remStr ) );
			pos += Com_sprintf( out + pos, outSize - pos, "#%d [%s] id=%s ip=%s (%s) by %s: %s\n",
				i + 1, entries[i].isKick ? "kick" : "ban",
				entries[i].ids, entries[i].ip, remStr, entries[i].by, entries[i].reason );
			if ( pos >= outSize - 128 ) {
				break;
			}
		}
		if ( active == 0 ) {
			Q_strncpyz( out, "Ban list is empty.\n", outSize );
		}
		Z_Free( entries );
		return active;
	}

	case RWA_ADMIN_GET_ALIASES: {
		aliasRecord_t *recs = (aliasRecord_t *)Z_Malloc( sizeof( aliasRecord_t ) * RWA_MAX_ALIAS_IDS );
		int count = SV_Admin_LoadAliases( recs, RWA_MAX_ALIAS_IDS );
		int i, j;
		int found = 0;

		if ( s1 && SV_Admin_IsValidHexId( s1 ) ) {
			for ( i = 0; i < count; i++ ) {
				if ( !Q_stricmp( recs[i].id, s1 ) ) {
					int pos = 0;
					for ( j = 0; j < recs[i].numNames; j++ ) {
						if ( j > 0 ) {
							pos += Com_sprintf( out + pos, outSize - pos, "^7, " );
						}
						pos += Com_sprintf( out + pos, outSize - pos, "%s", recs[i].names[j].name );
						if ( pos >= outSize - 64 ) break;
					}
					found = recs[i].numNames;
					break;
				}
			}
		}
		Z_Free( recs );
		return found;
	}

	case RWA_ADMIN_MOVE_ID:
		return SV_Admin_HandleMoveId( a1, s1, out, outSize );

	case RWA_ADMIN_EXEC_RCON:
		if ( s1 && s1[0] ) {
			qboolean prevRcon = com_inRcon;
			com_inRcon = qtrue;
			Cmd_ExecuteString( s1 );
			com_inRcon = prevRcon;
			return 1;
		}
		return 0;

	case RWA_ADMIN_DROP_CLIENT:
		if ( a1 >= 0 && a1 < sv.maxclients && svs.clients && svs.clients[a1].state >= CS_CONNECTED ) {
			if ( SV_Admin_IsClientOwner( a1 ) ) {
				return 0;
			}
			SV_DropClient( &svs.clients[a1], ( s1 && s1[0] ) ? s1 : "was kicked" );
			return 1;
		}
		return 0;

	case RWA_ADMIN_LIST_MAPS: {
		int numFiles = 0;
		char **files = FS_ListFiles( "maps", ".bsp", &numFiles );
		char bestNames[3][64];
		int bestScores[3] = { 9999, 9999, 9999 };
		int i, k;
		qboolean exact = qfalse;

		Com_Memset( bestNames, 0, sizeof( bestNames ) );
		if ( files && s1 && s1[0] ) {
			for ( i = 0; i < numFiles; i++ ) {
				char mapName[64];
				int d;
				COM_StripExtension( files[i], mapName, sizeof( mapName ) );
				if ( !Q_stricmp( mapName, s1 ) ) {
					exact = qtrue;
					break;
				}
				d = SV_Admin_EditDist( s1, mapName );
				if ( Q_stristr( mapName, s1 ) ) {
					d = d > 1 ? d - 2 : 0;
				}
				for ( k = 0; k < 3; k++ ) {
					if ( d < bestScores[k] ) {
						int m;
						for ( m = 2; m > k; m-- ) {
							bestScores[m] = bestScores[m - 1];
							Q_strncpyz( bestNames[m], bestNames[m - 1], 64 );
						}
						bestScores[k] = d;
						Q_strncpyz( bestNames[k], mapName, 64 );
						break;
					}
				}
			}
			FS_FreeFileList( files );
		}
		if ( exact ) {
			return 1;
		}
		if ( out && outSize > 0 ) {
			int pos = 0;
			for ( k = 0; k < 3; k++ ) {
				if ( bestNames[k][0] && bestScores[k] <= 6 ) {
					if ( pos > 0 ) pos += Com_sprintf( out + pos, outSize - pos, ", " );
					pos += Com_sprintf( out + pos, outSize - pos, "%s", bestNames[k] );
				}
			}
		}
		return 0;
	}

	default:
		return 0;
	}
}
