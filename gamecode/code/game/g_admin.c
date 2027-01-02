// RWA: gamecode ! admin commands (Stage 1 + Stage 2)
#include "g_local.h"
#include "g_admin.h"

#define RWA_MAX_ADMIN_ARGS 32

typedef struct {
	const char *name;       // without leading '!'
	int minLevel;           // 0..5, or RWA_PERM_OWNER (6)
	const char *shortDesc;  // one-line description for !help list
	const char *usage;      // full usage for !help <cmd>
	void (*handler)( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], const char *rawArgs );
} rwaAdminCmd_t;

static void G_Admin_Print( gentity_t *ent, const char *msg ) {
	if ( !ent ) {
		G_Printf( "%s", msg );
		return;
	}
	trap_SendServerCommand( (int)( ent - g_entities ), va( "print \"%s\"", msg ) );
}

static qboolean G_Admin_IsHexId( const char *s ) {
	int i;
	if ( !s ) return qfalse;
	for ( i = 0; i < 32; i++ ) {
		char c = s[i];
		if ( !( ( c >= '0' && c <= '9' ) || ( c >= 'a' && c <= 'f' ) || ( c >= 'A' && c <= 'F' ) ) ) {
			return qfalse;
		}
	}
	return s[32] == '\0';
}

static qboolean G_Admin_IsDigits( const char *s ) {
	int i;
	if ( !s || !s[0] ) return qfalse;
	for ( i = 0; s[i]; i++ ) {
		if ( s[i] < '0' || s[i] > '9' ) return qfalse;
	}
	return qtrue;
}

int G_Admin_ClientLevel( int clientNum ) {
	if ( !trap_RWA_Admin ) return RWA_PERM_NONE;
	return trap_RWA_Admin( RWA_ADMIN_GET_CLIENT_LEVEL, clientNum, 0, NULL, NULL, NULL, 0 );
}

qboolean G_Admin_IsOwner( int clientNum ) {
	return G_Admin_ClientLevel( clientNum ) >= RWA_PERM_OWNER;
}

qboolean G_Admin_IsBot( int clientNum ) {
	if ( clientNum < 0 || clientNum >= level.maxclients ) return qfalse;
	if ( g_entities[clientNum].r.svFlags & SVF_BOT ) return qtrue;
	if ( trap_RWA_Admin && trap_RWA_Admin( RWA_ADMIN_IS_BOT, clientNum, 0, NULL, NULL, NULL, 0 ) ) return qtrue;
	return qfalse;
}

qboolean G_Admin_CanActOn( int issuerNum, int targetNum ) {
	int issuerLvl = G_Admin_ClientLevel( issuerNum );
	int targetLvl = G_Admin_ClientLevel( targetNum );
	if ( targetLvl >= RWA_PERM_OWNER ) return qfalse;
	if ( issuerLvl >= RWA_PERM_OWNER ) return qtrue;
	return issuerLvl > targetLvl;
}

qboolean G_Admin_CanActOnId( int issuerNum, const char *targetId ) {
	int issuerLvl = G_Admin_ClientLevel( issuerNum );
	int targetLvl = trap_RWA_Admin ? trap_RWA_Admin( RWA_ADMIN_GET_ID_LEVEL, 0, 0, targetId, NULL, NULL, 0 ) : 0;
	if ( targetLvl >= RWA_PERM_OWNER ) return qfalse;
	if ( issuerLvl >= RWA_PERM_OWNER ) return qtrue;
	return issuerLvl > targetLvl;
}

static int G_Admin_FindClient( gentity_t *issuer, const char *arg ) {
	int i, match = -1, matches = 0;
	char cleanArg[64];

	if ( !arg || !arg[0] ) {
		return -1;
	}
	if ( G_Admin_IsDigits( arg ) ) {
		int num = atoi( arg );
		if ( num >= 0 && num < level.maxclients && level.clients[num].pers.connected != CON_DISCONNECTED ) {
			return num;
		}
		G_Admin_Print( issuer, va( "^1Client %d is not connected.\n", num ) );
		return -1;
	}

	Q_strncpyz( cleanArg, arg, sizeof( cleanArg ) );
	Q_CleanStr( cleanArg );

	for ( i = 0; i < level.maxclients; i++ ) {
		char cleanName[64];
		if ( level.clients[i].pers.connected == CON_DISCONNECTED ) continue;
		Q_strncpyz( cleanName, level.clients[i].pers.netname, sizeof( cleanName ) );
		Q_CleanStr( cleanName );
		if ( !Q_stricmp( cleanName, cleanArg ) ) {
			return i;
		}
		if ( Q_stristr( cleanName, cleanArg ) ) {
			match = i;
			matches++;
		}
	}

	if ( matches == 1 ) {
		return match;
	}
	if ( matches > 1 ) {
		G_Admin_Print( issuer, va( "^1Multiple players matched '%s'. Use client number.\n", arg ) );
		return -1;
	}
	G_Admin_Print( issuer, va( "^1No player matched '%s'.\n", arg ) );
	return -1;
}

// Forward declaration for !help
static void Admin_Help_f( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], const char *rawArgs );

// ---------------- L0 Commands ----------------

static void Admin_MyPerm_f( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], const char *rawArgs ) {
	int lvl = G_Admin_ClientLevel( (int)( ent - g_entities ) );
	(void)argc; (void)argv; (void)rawArgs;

	if ( lvl >= RWA_PERM_OWNER ) {
		G_Admin_Print( ent, "You are the server owner\n" );
	} else if ( lvl >= 1 ) {
		G_Admin_Print( ent, va( "You have permission level %d\n", lvl ) );
	} else {
		G_Admin_Print( ent, "You have no permissions\n" );
	}
}

static void Admin_Players_f( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], const char *rawArgs ) {
	int issuerNum = (int)( ent - g_entities );
	int issuerLvl = G_Admin_ClientLevel( issuerNum );
	int i, count = 0;
	(void)argc; (void)argv; (void)rawArgs;

	for ( i = 0; i < level.maxclients; i++ ) {
		gclient_t *cl = &level.clients[i];
		if ( cl->pers.connected == CON_DISCONNECTED ) continue;
		count++;

		if ( issuerLvl >= RWA_PERM_SENIOR ) {
			int targetLvl = G_Admin_ClientLevel( i );
			if ( G_Admin_IsBot( i ) ) {
				G_Admin_Print( ent, va( "%2d  %-24s ^7[BOT]\n", i, cl->pers.netname ) );
			} else if ( targetLvl >= RWA_PERM_OWNER ) {
				// RWA: admins see OWNER tag, never the owner's ID
				G_Admin_Print( ent, va( "%2d  %-24s ^3[OWNER]\n", i, cl->pers.netname ) );
			} else {
				char idBuf[40];
				idBuf[0] = '\0';
				if ( trap_RWA_Admin ) {
					trap_RWA_Admin( RWA_ADMIN_GET_CLIENT_ID, i, 0, NULL, NULL, idBuf, sizeof( idBuf ) );
				}
				G_Admin_Print( ent, va( "%2d  %-24s ^7[L%d] %s\n", i, cl->pers.netname, targetLvl, idBuf[0] ? idBuf : "-" ) );
			}
		} else {
			G_Admin_Print( ent, va( "%s^7\n", cl->pers.netname ) );
		}
	}
	if ( count == 0 ) {
		G_Admin_Print( ent, "No players connected.\n" );
	}
}

static void Admin_Mappool_f( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], const char *rawArgs ) {
	(void)argc; (void)argv; (void)rawArgs;
	G_MappoolPrintToClient( (int)( ent - g_entities ) );
}

static void Admin_CheckBan_f( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], const char *rawArgs ) {
	static char out[512];
	int issuerNum = (int)( ent - g_entities );
	int found = 0;
	(void)rawArgs;

	out[0] = '\0';
	if ( argc >= 2 ) {
		found = trap_RWA_Admin ? trap_RWA_Admin( RWA_ADMIN_CHECK_BAN, -1, 0, argv[1], NULL, out, sizeof( out ) ) : 0;
	} else {
		found = trap_RWA_Admin ? trap_RWA_Admin( RWA_ADMIN_CHECK_BAN, issuerNum, 0, NULL, NULL, out, sizeof( out ) ) : 0;
	}
	if ( found ) {
		G_Admin_Print( ent, va( "^3Active ban/kick found:\n^7%s\n", out ) );
	} else {
		G_Admin_Print( ent, "^2No active ban or kick found.\n" );
	}
}

// ---------------- L2 Commands ----------------

static void Admin_LockCommon( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], qboolean lock ) {
	const char *target = ( argc >= 2 ) ? argv[1] : "all";

	if ( g_gametype.integer < GT_TEAM ) {
		G_Admin_Print( ent, "^1Team lock/unlock is for team games only.\n" );
		return;
	}
	if ( !Q_stricmp( target, "red" ) || !Q_stricmp( target, "r" ) ) {
		level.teamLocked[TEAM_RED] = lock;
		G_BroadcastServerCommand( -1, va( "print \"Admin %s the Red team.\n\"", lock ? "locked" : "unlocked" ) );
		G_Admin_Print( ent, va( "^2Red team %s.\n", lock ? "locked" : "unlocked" ) );
	} else if ( !Q_stricmp( target, "blue" ) || !Q_stricmp( target, "b" ) ) {
		level.teamLocked[TEAM_BLUE] = lock;
		G_BroadcastServerCommand( -1, va( "print \"Admin %s the Blue team.\n\"", lock ? "locked" : "unlocked" ) );
		G_Admin_Print( ent, va( "^2Blue team %s.\n", lock ? "locked" : "unlocked" ) );
	} else if ( !Q_stricmp( target, "all" ) || !Q_stricmp( target, "both" ) ) {
		level.teamLocked[TEAM_RED] = lock;
		level.teamLocked[TEAM_BLUE] = lock;
		G_BroadcastServerCommand( -1, va( "print \"Admin %s both teams.\n\"", lock ? "locked" : "unlocked" ) );
		G_Admin_Print( ent, va( "^2Both teams %s.\n", lock ? "locked" : "unlocked" ) );
	} else {
		G_Admin_Print( ent, va( "Usage: !%s <red|blue|all>\n", lock ? "lock" : "unlock" ) );
	}
}

static void Admin_Lock_f( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], const char *rawArgs ) {
	(void)rawArgs;
	Admin_LockCommon( ent, argc, argv, qtrue );
}

static void Admin_Unlock_f( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], const char *rawArgs ) {
	(void)rawArgs;
	Admin_LockCommon( ent, argc, argv, qfalse );
}

static void Admin_MuteCommon( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], qboolean mute ) {
	int issuerNum = (int)( ent - g_entities );
	int targetNum;

	if ( argc < 2 ) {
		G_Admin_Print( ent, va( "Usage: !%s <player|clientnum>\n", mute ? "mute" : "unmute" ) );
		return;
	}
	targetNum = G_Admin_FindClient( ent, argv[1] );
	if ( targetNum < 0 ) return;
	if ( !G_Admin_CanActOn( issuerNum, targetNum ) ) {
		G_Admin_Print( ent, "^1Cannot mute/unmute an equal/higher level player or the owner.\n" );
		return;
	}
	level.clients[targetNum].pers.muted = mute;
	G_Admin_Print( ent, va( "^2%s %s^7.\n", mute ? "Muted" : "Unmuted", level.clients[targetNum].pers.netname ) );
	trap_SendServerCommand( targetNum, va( "print \"^3You have been %s by an admin.\n\"", mute ? "muted" : "unmuted" ) );
}

static void Admin_Mute_f( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], const char *rawArgs ) {
	(void)rawArgs;
	Admin_MuteCommon( ent, argc, argv, qtrue );
}

static void Admin_Unmute_f( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], const char *rawArgs ) {
	(void)rawArgs;
	Admin_MuteCommon( ent, argc, argv, qfalse );
}

static void Admin_MoveTeam( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], const char *teamStr ) {
	int issuerNum = (int)( ent - g_entities );
	int targetNum;

	if ( argc < 2 ) {
		G_Admin_Print( ent, va( "Usage: !%s <player|clientnum>\n", teamStr ) );
		return;
	}
	targetNum = G_Admin_FindClient( ent, argv[1] );
	if ( targetNum < 0 ) return;
	if ( !G_Admin_CanActOn( issuerNum, targetNum ) ) {
		G_Admin_Print( ent, "^1Cannot move an equal/higher level player or the owner.\n" );
		return;
	}
	SetTeam( &g_entities[targetNum], (char *)teamStr );
	G_Admin_Print( ent, va( "^2Moved %s^7 to %s.\n", level.clients[targetNum].pers.netname, teamStr ) );
}

static void Admin_Red_f( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], const char *rawArgs ) {
	(void)rawArgs;
	Admin_MoveTeam( ent, argc, argv, "red" );
}

static void Admin_Blue_f( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], const char *rawArgs ) {
	(void)rawArgs;
	Admin_MoveTeam( ent, argc, argv, "blue" );
}

static void Admin_Spectate_f( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], const char *rawArgs ) {
	(void)rawArgs;
	Admin_MoveTeam( ent, argc, argv, "spectator" );
}

static void Admin_Free_f( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], const char *rawArgs ) {
	(void)rawArgs;
	Admin_MoveTeam( ent, argc, argv, "free" );
}

static void Admin_Switch_f( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], const char *rawArgs ) {
	int issuerNum = (int)( ent - g_entities );
	int a, b;
	team_t teamA, teamB;
	(void)rawArgs;

	if ( argc < 3 ) {
		G_Admin_Print( ent, "Usage: !switch <playerA> <playerB>\n" );
		return;
	}
	if ( g_gametype.integer < GT_TEAM ) {
		G_Admin_Print( ent, "^1!switch is for team games only.\n" );
		return;
	}
	a = G_Admin_FindClient( ent, argv[1] );
	if ( a < 0 ) return;
	b = G_Admin_FindClient( ent, argv[2] );
	if ( b < 0 ) return;
	if ( a == b ) {
		G_Admin_Print( ent, "^1Choose two different players.\n" );
		return;
	}
	if ( !G_Admin_CanActOn( issuerNum, a ) || !G_Admin_CanActOn( issuerNum, b ) ) {
		G_Admin_Print( ent, "^1Cannot switch an equal/higher level player or the owner.\n" );
		return;
	}
	teamA = level.clients[a].sess.sessionTeam;
	teamB = level.clients[b].sess.sessionTeam;
	if ( teamA == teamB ) {
		G_Admin_Print( ent, "^1Both players are already on the same team.\n" );
		return;
	}
	SetTeam( &g_entities[a], teamB == TEAM_RED ? "red" : ( teamB == TEAM_BLUE ? "blue" : "spectator" ) );
	SetTeam( &g_entities[b], teamA == TEAM_RED ? "red" : ( teamA == TEAM_BLUE ? "blue" : "spectator" ) );
	G_Admin_Print( ent, va( "^2Switched %s^7 and %s^7.\n", level.clients[a].pers.netname, level.clients[b].pers.netname ) );
}

static void Admin_Shuffle_f( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], const char *rawArgs ) {
	int players[MAX_CLIENTS];
	int count = 0, i;
	(void)argc; (void)argv; (void)rawArgs;

	if ( g_gametype.integer < GT_TEAM ) {
		G_Admin_Print( ent, "^1!shuffle is for team games only.\n" );
		return;
	}
	if ( level.warmupTime == 0 ) {
		G_Admin_Print( ent, "^1!shuffle can only be used during warmup.\n" );
		return;
	}
	for ( i = 0; i < level.maxclients; i++ ) {
		if ( level.clients[i].pers.connected != CON_CONNECTED ) continue;
		if ( level.clients[i].sess.sessionTeam != TEAM_RED && level.clients[i].sess.sessionTeam != TEAM_BLUE ) continue;
		players[count++] = i;
	}
	if ( count < 2 ) {
		G_Admin_Print( ent, "^1Not enough players on teams to shuffle.\n" );
		return;
	}
	// Fisher-Yates shuffle
	for ( i = count - 1; i > 0; i-- ) {
		int j = rand() % ( i + 1 );
		int tmp = players[i];
		players[i] = players[j];
		players[j] = tmp;
	}
	for ( i = 0; i < count; i++ ) {
		SetTeam( &g_entities[players[i]], ( i % 2 == 0 ) ? "red" : "blue" );
	}
	G_BroadcastServerCommand( -1, "print \"Admin shuffled teams.\n\"" );
	G_Admin_Print( ent, "^2Teams shuffled.\n" );
}

// ---------------- L3 Commands ----------------

static void Admin_Yes_f( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], const char *rawArgs ) {
	(void)argc; (void)argv; (void)rawArgs;
	if ( !level.voteTime ) {
		G_Admin_Print( ent, "^1No vote in progress.\n" );
		return;
	}
	level.voteYes = level.numVotingClients > 0 ? level.numVotingClients : 1;
	level.voteNo = 0;
	level.voteExecuteTime = level.time + 500;
	trap_SetConfigstring( CS_VOTE_YES, va( "%i", level.voteYes ) );
	trap_SetConfigstring( CS_VOTE_NO, "0" );
	G_BroadcastServerCommand( -1, "print \"Admin passed the vote.\n\"" );
	G_Admin_Print( ent, "^2Vote passed.\n" );
}

static void Admin_No_f( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], const char *rawArgs ) {
	(void)argc; (void)argv; (void)rawArgs;
	if ( !level.voteTime ) {
		G_Admin_Print( ent, "^1No vote in progress.\n" );
		return;
	}
	level.voteTime = 0;
	level.voteExecuteTime = 0;
	trap_SetConfigstring( CS_VOTE_TIME, "" );
	G_BroadcastServerCommand( -1, "print \"Admin cancelled the vote.\n\"" );
	G_Admin_Print( ent, "^2Vote cancelled.\n" );
}

static void Admin_AllReady_f( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], const char *rawArgs ) {
	(void)argc; (void)argv; (void)rawArgs;
	Svcmd_ReadyAll_f();
	G_Admin_Print( ent, "^2Issued readyall.\n" );
}

static void Admin_Abort_f( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], const char *rawArgs ) {
	(void)argc; (void)argv; (void)rawArgs;
	if ( level.warmupTime != 0 ) {
		G_Admin_Print( ent, "^1Already in warmup.\n" );
		return;
	}
	Svcmd_Abort_f();
	G_Admin_Print( ent, "^2Match aborted.\n" );
}

static void Admin_Map_f( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], const char *rawArgs ) {
	static char suggestions[256];
	const bg_mode_t *m = NULL;
	(void)rawArgs;

	if ( argc < 2 ) {
		G_Admin_Print( ent, "Usage: !map <mapname> [mode]\n" );
		return;
	}
	if ( argc >= 3 ) {
		m = BG_ModeForName( argv[2] );
		if ( !m || !m->available ) {
			G_Admin_Print( ent, va( "^1Unknown or unavailable mode '%s'.\n", argv[2] ) );
			return;
		}
	}

	suggestions[0] = '\0';
	if ( !trap_RWA_Admin || !trap_RWA_Admin( RWA_ADMIN_LIST_MAPS, 0, 0, argv[1], NULL, suggestions, sizeof( suggestions ) ) ) {
		if ( suggestions[0] ) {
			G_Admin_Print( ent, va( "^1Can't find map '%s'. Did you mean: ^3%s^1?\n", argv[1], suggestions ) );
		} else {
			G_Admin_Print( ent, va( "^1Can't find map '%s'.\n", argv[1] ) );
		}
		return;
	}

	if ( m ) {
		trap_Cvar_Set( "g_modePending", m->name );
		trap_SendConsoleCommand( EXEC_APPEND, va( "g_gametype %i; map \"%s\"\n", m->gametype, argv[1] ) );
		G_Admin_Print( ent, va( "^2Changing map to %s (mode %s).\n", argv[1], m->name ) );
	} else {
		trap_SendConsoleCommand( EXEC_APPEND, va( "map \"%s\"\n", argv[1] ) );
		G_Admin_Print( ent, va( "^2Changing map to %s.\n", argv[1] ) );
	}
}

static void Admin_TeamSize_f( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], const char *rawArgs ) {
	int sz;
	(void)rawArgs;

	if ( argc < 2 || !G_Admin_IsDigits( argv[1] ) ) {
		G_Admin_Print( ent, "Usage: !teamsize <0-16> (0 = unlimited)\n" );
		return;
	}
	sz = atoi( argv[1] );
	if ( sz < 0 || sz > 16 ) {
		G_Admin_Print( ent, "^1Team size must be between 0 and 16.\n" );
		return;
	}
	trap_Cvar_Set( "g_maxTeamPlayers", va( "%d", sz ) );
	G_BroadcastServerCommand( -1, va( "print \"Admin set team size to %s.\n\"", sz == 0 ? "unlimited" : va( "%d", sz ) ) );
	G_Admin_Print( ent, va( "^2Team size set to %d.\n", sz ) );
}

static void Admin_Slap_f( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], const char *rawArgs ) {
	int issuerNum = (int)( ent - g_entities );
	int targetNum, dmg = 10;
	gentity_t *target;
	vec3_t dir;
	(void)rawArgs;

	if ( argc < 2 ) {
		G_Admin_Print( ent, "Usage: !slap <player|clientnum> [damage]\n" );
		return;
	}
	targetNum = G_Admin_FindClient( ent, argv[1] );
	if ( targetNum < 0 ) return;
	if ( !G_Admin_CanActOn( issuerNum, targetNum ) ) {
		G_Admin_Print( ent, "^1Cannot slap an equal/higher level player or the owner.\n" );
		return;
	}
	if ( argc >= 3 && G_Admin_IsDigits( argv[2] ) ) {
		dmg = atoi( argv[2] );
		if ( dmg < 1 ) dmg = 1;
		if ( dmg > 999 ) dmg = 999;
	}
	target = &g_entities[targetNum];
	if ( target->client->sess.sessionTeam == TEAM_SPECTATOR || target->health <= 0 ) {
		G_Admin_Print( ent, "^1Target player is not alive.\n" );
		return;
	}
	dir[0] = ( ( rand() % 2 ) ? 1.0f : -1.0f ) * 0.5f;
	dir[1] = ( ( rand() % 2 ) ? 1.0f : -1.0f ) * 0.5f;
	dir[2] = 1.0f;
	VectorNormalize( dir );
	target->client->ps.velocity[0] += dir[0] * 250.0f;
	target->client->ps.velocity[1] += dir[1] * 250.0f;
	target->client->ps.velocity[2] += 300.0f;
	G_Damage( target, NULL, NULL, dir, target->r.currentOrigin, dmg, DAMAGE_NO_ARMOR, MOD_TRIGGER_HURT );
	G_BroadcastServerCommand( -1, va( "print \"%s^7 was slapped by an admin for %d damage!\n\"", target->client->pers.netname, dmg ) );
	G_Admin_Print( ent, va( "^2Slapped %s^7 for %d damage.\n", target->client->pers.netname, dmg ) );
}

static void Admin_Slay_f( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], const char *rawArgs ) {
	int issuerNum = (int)( ent - g_entities );
	int targetNum;
	gentity_t *target;
	(void)rawArgs;

	if ( argc < 2 ) {
		G_Admin_Print( ent, "Usage: !slay <player|clientnum>\n" );
		return;
	}
	targetNum = G_Admin_FindClient( ent, argv[1] );
	if ( targetNum < 0 ) return;
	if ( !G_Admin_CanActOn( issuerNum, targetNum ) ) {
		G_Admin_Print( ent, "^1Cannot slay an equal/higher level player or the owner.\n" );
		return;
	}
	target = &g_entities[targetNum];
	if ( target->client->sess.sessionTeam == TEAM_SPECTATOR || target->health <= 0 ) {
		G_Admin_Print( ent, "^1Target player is not alive.\n" );
		return;
	}
	G_Damage( target, NULL, NULL, NULL, NULL, 100000, DAMAGE_NO_PROTECTION, MOD_TELEFRAG );
	G_BroadcastServerCommand( -1, va( "print \"%s^7 was slain by an admin.\n\"", target->client->pers.netname ) );
	G_Admin_Print( ent, va( "^2Slain %s^7.\n", target->client->pers.netname ) );
}

// ---------------- L4 Commands ----------------

static void Admin_SetPerm_f( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], const char *rawArgs ) {
	int issuerNum = (int)( ent - g_entities );
	int issuerLvl = G_Admin_ClientLevel( issuerNum );
	int newLvl;
	char targetId[40];
	char cleanIssuer[64];
	int targetNum = -1;
	(void)rawArgs;

	if ( argc < 3 ) {
		G_Admin_Print( ent, "Usage: !setperm <clientnum|id> <0-5>\n" );
		return;
	}
	if ( !G_Admin_IsDigits( argv[2] ) ) {
		G_Admin_Print( ent, "^1Permission level must be a number from 0 to 5.\n" );
		return;
	}
	newLvl = atoi( argv[2] );
	if ( newLvl < 0 || newLvl > 5 ) {
		G_Admin_Print( ent, "^1Permission level must be between 0 and 5.\n" );
		return;
	}
	if ( issuerLvl < RWA_PERM_OWNER && newLvl >= issuerLvl ) {
		G_Admin_Print( ent, va( "^1You cannot grant level %d (your level is %d).\n", newLvl, issuerLvl ) );
		return;
	}

	targetId[0] = '\0';
	if ( G_Admin_IsHexId( argv[1] ) ) {
		if ( !G_Admin_CanActOnId( issuerNum, argv[1] ) ) {
			G_Admin_Print( ent, "^1Cannot change permissions of an equal/higher level player or the owner.\n" );
			return;
		}
		Q_strncpyz( targetId, argv[1], sizeof( targetId ) );
	} else {
		targetNum = G_Admin_FindClient( ent, argv[1] );
		if ( targetNum < 0 ) return;
		if ( G_Admin_IsBot( targetNum ) ) {
			G_Admin_Print( ent, "^1Bots cannot be given permissions.\n" );
			return;
		}
		if ( G_Admin_IsOwner( targetNum ) ) {
			G_Admin_Print( ent, "^1Cannot change permissions of the server owner.\n" );
			return;
		}
		if ( !G_Admin_CanActOn( issuerNum, targetNum ) ) {
			G_Admin_Print( ent, "^1Cannot change permissions of an equal or higher level player.\n" );
			return;
		}
		if ( !trap_RWA_Admin || !trap_RWA_Admin( RWA_ADMIN_GET_CLIENT_ID, targetNum, 0, NULL, NULL, targetId, sizeof( targetId ) ) ) {
			G_Admin_Print( ent, "^1Target player does not have a verified ID.\n" );
			return;
		}
	}

	Q_strncpyz( cleanIssuer, ent->client->pers.netname, sizeof( cleanIssuer ) );
	Q_CleanStr( cleanIssuer );
	if ( !cleanIssuer[0] ) {
		Q_strncpyz( cleanIssuer, "admin", sizeof( cleanIssuer ) );
	}

	if ( trap_RWA_Admin && trap_RWA_Admin( RWA_ADMIN_SET_PERM, newLvl, 0, targetId, cleanIssuer, NULL, 0 ) ) {
		G_Admin_Print( ent, va( "^2Set permission level for %s to %d.\n",
			targetNum >= 0 ? level.clients[targetNum].pers.netname : targetId, newLvl ) );
	} else {
		G_Admin_Print( ent, "^1Failed to update permcheck.txt.\n" );
	}
}

static void Admin_GetPerm_f( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], const char *rawArgs ) {
	int targetLvl;
	(void)rawArgs;

	if ( argc < 2 ) {
		G_Admin_Print( ent, "Usage: !getperm <clientnum|id>\n" );
		return;
	}
	if ( G_Admin_IsHexId( argv[1] ) ) {
		targetLvl = trap_RWA_Admin ? trap_RWA_Admin( RWA_ADMIN_GET_ID_LEVEL, 0, 0, argv[1], NULL, NULL, 0 ) : 0;
		if ( targetLvl >= RWA_PERM_OWNER ) {
			G_Admin_Print( ent, "That player is the server owner.\n" );
		} else {
			G_Admin_Print( ent, va( "ID %s has permission level %d.\n", argv[1], targetLvl ) );
		}
		return;
	}

	{
		int targetNum = G_Admin_FindClient( ent, argv[1] );
		if ( targetNum < 0 ) return;
		if ( G_Admin_IsBot( targetNum ) ) {
			G_Admin_Print( ent, va( "%s^7 is a bot (no permissions).\n", level.clients[targetNum].pers.netname ) );
			return;
		}
		targetLvl = G_Admin_ClientLevel( targetNum );
		if ( targetLvl >= RWA_PERM_OWNER ) {
			G_Admin_Print( ent, va( "%s^7 is the server owner.\n", level.clients[targetNum].pers.netname ) );
		} else {
			G_Admin_Print( ent, va( "%s^7 has permission level %d.\n", level.clients[targetNum].pers.netname, targetLvl ) );
		}
	}
}

// ---------------- L5 Commands ----------------

static void Admin_Rcon_f( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], const char *rawArgs ) {
	(void)argv;
	if ( argc < 2 || !rawArgs || !rawArgs[0] ) {
		G_Admin_Print( ent, "Usage: !rcon <server command>\n" );
		return;
	}
	if ( trap_RWA_Admin ) {
		trap_RWA_Admin( RWA_ADMIN_EXEC_RCON, 0, 0, rawArgs, NULL, NULL, 0 );
		G_Admin_Print( ent, va( "^2Executed: %s\n", rawArgs ) );
	}
}

static void Admin_AddBot_f( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], const char *rawArgs ) {
	(void)argv;
	if ( argc < 2 || !rawArgs || !rawArgs[0] ) {
		G_Admin_Print( ent, "Usage: !addbot <botname> [skill] [team]\n" );
		return;
	}
	trap_SendConsoleCommand( EXEC_APPEND, va( "addbot %s\n", rawArgs ) );
	G_Admin_Print( ent, va( "^2Adding bot: %s\n", rawArgs ) );
}

static void Admin_RemoveBot_f( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], const char *rawArgs ) {
	int targetNum;
	(void)rawArgs;

	if ( argc < 2 ) {
		G_Admin_Print( ent, "Usage: !removebot <botname|clientnum|all>\n" );
		return;
	}
	if ( !Q_stricmp( argv[1], "all" ) ) {
		trap_SendConsoleCommand( EXEC_APPEND, "kickbots\n" );
		G_Admin_Print( ent, "^2Removed all bots.\n" );
		return;
	}
	targetNum = G_Admin_FindClient( ent, argv[1] );
	if ( targetNum < 0 ) return;
	if ( !G_Admin_IsBot( targetNum ) ) {
		G_Admin_Print( ent, "^1That player is not a bot (use !kick for humans).\n" );
		return;
	}
	if ( trap_RWA_Admin ) {
		trap_RWA_Admin( RWA_ADMIN_DROP_CLIENT, targetNum, 0, "removed by admin", NULL, NULL, 0 );
		G_Admin_Print( ent, va( "^2Removed bot %s^7.\n", level.clients[targetNum].pers.netname ) );
	}
}


// ---------------- Stage 3: Duration parser + Kick/Ban/Alias/MoveID + Vote-kick ----------------

// Parse duration shorthand: 30s, 30m/30min, 2h, 7d, 2w, 3mo, 1y, perm/0, or plain minutes
// Returns qtrue on valid duration; *outSeconds = 0 for permanent, >0 for seconds.
static qboolean G_Admin_ParseDuration( const char *str, int *outSeconds ) {
	int val = 0, i = 0;
	const char *unit;

	if ( !str || !str[0] ) return qfalse;
	if ( !Q_stricmp( str, "perm" ) || !Q_stricmp( str, "permanent" ) || !Q_stricmp( str, "forever" ) || !strcmp( str, "0" ) ) {
		*outSeconds = 0;
		return qtrue;
	}
	if ( str[0] < '0' || str[0] > '9' ) return qfalse;
	while ( str[i] >= '0' && str[i] <= '9' ) {
		if ( val > 10000000 ) return qfalse;
		val = val * 10 + ( str[i] - '0' );
		i++;
	}
	if ( val <= 0 ) return qfalse;
	unit = str + i;
	if ( !unit[0] || !Q_stricmp( unit, "m" ) || !Q_stricmp( unit, "min" ) || !Q_stricmp( unit, "mins" ) || !Q_stricmp( unit, "minute" ) || !Q_stricmp( unit, "minutes" ) ) {
		*outSeconds = val * 60;
		return qtrue;
	}
	if ( !Q_stricmp( unit, "s" ) || !Q_stricmp( unit, "sec" ) || !Q_stricmp( unit, "secs" ) || !Q_stricmp( unit, "second" ) || !Q_stricmp( unit, "seconds" ) ) {
		*outSeconds = val;
		return qtrue;
	}
	if ( !Q_stricmp( unit, "h" ) || !Q_stricmp( unit, "hr" ) || !Q_stricmp( unit, "hrs" ) || !Q_stricmp( unit, "hour" ) || !Q_stricmp( unit, "hours" ) ) {
		*outSeconds = val * 3600;
		return qtrue;
	}
	if ( !Q_stricmp( unit, "d" ) || !Q_stricmp( unit, "day" ) || !Q_stricmp( unit, "days" ) ) {
		*outSeconds = val * 86400;
		return qtrue;
	}
	if ( !Q_stricmp( unit, "w" ) || !Q_stricmp( unit, "wk" ) || !Q_stricmp( unit, "wks" ) || !Q_stricmp( unit, "week" ) || !Q_stricmp( unit, "weeks" ) ) {
		*outSeconds = val * 7 * 86400;
		return qtrue;
	}
	if ( !Q_stricmp( unit, "mo" ) || !Q_stricmp( unit, "mon" ) || !Q_stricmp( unit, "month" ) || !Q_stricmp( unit, "months" ) ) {
		*outSeconds = val * 30 * 86400;
		return qtrue;
	}
	if ( !Q_stricmp( unit, "y" ) || !Q_stricmp( unit, "yr" ) || !Q_stricmp( unit, "yrs" ) || !Q_stricmp( unit, "year" ) || !Q_stricmp( unit, "years" ) ) {
		*outSeconds = val * 365 * 86400;
		return qtrue;
	}
	return qfalse;
}

static void Admin_Kick_f( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], const char *rawArgs ) {
	int issuerNum = (int)( ent - g_entities );
	int targetNum;
	int durSec = -1; // -1 = until this map ends
	int reasonIdx = 2;
	char cleanIssuer[64];
	char reason[256];
	char payload[512];
	static char out[512];
	int i;
	(void)rawArgs;

	if ( argc < 2 ) {
		G_Admin_Print( ent, "Usage: !kick <player|clientnum> [time (max 1h)] [reason]\n" );
		return;
	}
	targetNum = G_Admin_FindClient( ent, argv[1] );
	if ( targetNum < 0 ) return;
	if ( G_Admin_IsBot( targetNum ) ) {
		G_Admin_Print( ent, "^1Bots cannot be kicked with !kick (use !removebot).\n" );
		return;
	}
	if ( G_Admin_IsOwner( targetNum ) ) {
		G_Admin_Print( ent, "^1Cannot kick the server owner.\n" );
		return;
	}
	if ( !G_Admin_CanActOn( issuerNum, targetNum ) ) {
		G_Admin_Print( ent, "^1Cannot kick an equal or higher level player.\n" );
		return;
	}

	if ( argc >= 3 ) {
		int parsedSec = 0;
		if ( G_Admin_ParseDuration( argv[2], &parsedSec ) ) {
			if ( parsedSec == 0 || parsedSec > 3600 ) {
				G_Admin_Print( ent, "^1Kick duration cannot exceed 1 hour (use !ban for longer).\n" );
				return;
			}
			durSec = parsedSec;
			reasonIdx = 3;
		}
	}

	reason[0] = '\0';
	for ( i = reasonIdx; i < argc; i++ ) {
		if ( reason[0] ) Q_strcat( reason, sizeof( reason ), " " );
		Q_strcat( reason, sizeof( reason ), argv[i] );
	}
	if ( !reason[0] ) {
		Q_strncpyz( reason, "kicked by admin", sizeof( reason ) );
	}

	Q_strncpyz( cleanIssuer, ent->client->pers.netname, sizeof( cleanIssuer ) );
	Q_CleanStr( cleanIssuer );
	if ( !cleanIssuer[0] ) Q_strncpyz( cleanIssuer, "admin", sizeof( cleanIssuer ) );

	if ( durSec < 0 ) {
		Com_sprintf( payload, sizeof( payload ), "-1|%s|%s", cleanIssuer, reason );
	} else {
		Com_sprintf( payload, sizeof( payload ), "+%d|%s|%s", durSec, cleanIssuer, reason );
	}

	out[0] = '\0';
	if ( trap_RWA_Admin && trap_RWA_Admin( RWA_ADMIN_ADD_BAN, 1, 0, va( "%d", targetNum ), payload, out, sizeof( out ) ) ) {
		G_Admin_Print( ent, va( "^2%s\n", out ) );
	} else {
		G_Admin_Print( ent, va( "^1%s\n", out[0] ? out : "Kick failed." ) );
	}
}

static void Admin_Ban_f( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], const char *rawArgs ) {
	int issuerNum = (int)( ent - g_entities );
	int durSec = 0;
	qboolean noIp = qfalse;
	int reasonIdx = 3;
	char targetArg[64];
	char cleanIssuer[64];
	char reason[256];
	char payload[512];
	static char out[512];
	int i;
	(void)rawArgs;

	if ( argc < 3 ) {
		G_Admin_Print( ent, "Usage: !ban <player|clientnum|id|ip> <time|perm> [-noip] [reason]\n" );
		return;
	}
	if ( !G_Admin_ParseDuration( argv[2], &durSec ) ) {
		G_Admin_Print( ent, va( "^1Invalid ban duration '%s'. Examples: 30m, 2h, 7d, 1y, perm\n", argv[2] ) );
		return;
	}

	if ( G_Admin_IsHexId( argv[1] ) ) {
		if ( !G_Admin_CanActOnId( issuerNum, argv[1] ) ) {
			G_Admin_Print( ent, "^1Cannot ban an equal/higher level player or the owner.\n" );
			return;
		}
		Q_strncpyz( targetArg, argv[1], sizeof( targetArg ) );
	} else if ( strchr( argv[1], '.' ) || strchr( argv[1], ':' ) ) {
		// Direct IP / mask ban
		Q_strncpyz( targetArg, argv[1], sizeof( targetArg ) );
	} else {
		int targetNum = G_Admin_FindClient( ent, argv[1] );
		if ( targetNum < 0 ) return;
		if ( G_Admin_IsBot( targetNum ) ) {
			G_Admin_Print( ent, "^1Bots cannot be banned (use !removebot).\n" );
			return;
		}
		if ( G_Admin_IsOwner( targetNum ) ) {
			G_Admin_Print( ent, "^1Cannot ban the server owner.\n" );
			return;
		}
		if ( !G_Admin_CanActOn( issuerNum, targetNum ) ) {
			G_Admin_Print( ent, "^1Cannot ban an equal or higher level player.\n" );
			return;
		}
		Com_sprintf( targetArg, sizeof( targetArg ), "%d", targetNum );
	}

	if ( argc > reasonIdx && !Q_stricmp( argv[reasonIdx], "-noip" ) ) {
		noIp = qtrue;
		reasonIdx++;
	}

	reason[0] = '\0';
	for ( i = reasonIdx; i < argc; i++ ) {
		if ( reason[0] ) Q_strcat( reason, sizeof( reason ), " " );
		Q_strcat( reason, sizeof( reason ), argv[i] );
	}
	if ( !reason[0] ) {
		Q_strncpyz( reason, "banned by admin", sizeof( reason ) );
	}

	Q_strncpyz( cleanIssuer, ent->client->pers.netname, sizeof( cleanIssuer ) );
	Q_CleanStr( cleanIssuer );
	if ( !cleanIssuer[0] ) Q_strncpyz( cleanIssuer, "admin", sizeof( cleanIssuer ) );

	if ( durSec == 0 ) {
		Com_sprintf( payload, sizeof( payload ), "0|%s|%s", cleanIssuer, reason );
	} else {
		Com_sprintf( payload, sizeof( payload ), "+%d|%s|%s", durSec, cleanIssuer, reason );
	}

	out[0] = '\0';
	if ( trap_RWA_Admin && trap_RWA_Admin( RWA_ADMIN_ADD_BAN, 0, noIp ? 1 : 0, targetArg, payload, out, sizeof( out ) ) ) {
		G_Admin_Print( ent, va( "^2%s\n", out ) );
	} else {
		G_Admin_Print( ent, va( "^1%s\n", out[0] ? out : "Ban failed." ) );
	}
}

static void Admin_Unban_f( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], const char *rawArgs ) {
	static char out[512];
	(void)rawArgs;

	if ( argc < 2 ) {
		G_Admin_Print( ent, "Usage: !unban <id|ip|#index>\n" );
		return;
	}
	out[0] = '\0';
	if ( trap_RWA_Admin && trap_RWA_Admin( RWA_ADMIN_UNBAN, 0, 0, argv[1], NULL, out, sizeof( out ) ) ) {
		G_Admin_Print( ent, va( "^2%s\n", out ) );
	} else {
		G_Admin_Print( ent, va( "^1%s\n", out[0] ? out : "Unban failed." ) );
	}
}

static void Admin_Banlist_f( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], const char *rawArgs ) {
	static char out[2048];
	(void)argc; (void)argv; (void)rawArgs;

	out[0] = '\0';
	if ( trap_RWA_Admin ) {
		trap_RWA_Admin( RWA_ADMIN_BANLIST, 0, 0, NULL, NULL, out, sizeof( out ) );
		G_Admin_Print( ent, out );
	}
}

static void Admin_Alias_f( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], const char *rawArgs ) {
	char targetId[40];
	char currentName[64];
	static char out[1024];
	(void)rawArgs;

	if ( argc < 2 ) {
		G_Admin_Print( ent, "Usage: !alias <player|clientnum|id>\n" );
		return;
	}

	targetId[0] = '\0';
	currentName[0] = '\0';
	if ( G_Admin_IsHexId( argv[1] ) ) {
		if ( trap_RWA_Admin && trap_RWA_Admin( RWA_ADMIN_GET_ID_LEVEL, 0, 0, argv[1], NULL, NULL, 0 ) >= RWA_PERM_OWNER ) {
			G_Admin_Print( ent, "^1Cannot query aliases for the server owner.\n" );
			return;
		}
		Q_strncpyz( targetId, argv[1], sizeof( targetId ) );
		Q_strncpyz( currentName, argv[1], sizeof( currentName ) );
	} else {
		int targetNum = G_Admin_FindClient( ent, argv[1] );
		if ( targetNum < 0 ) return;
		if ( G_Admin_IsBot( targetNum ) ) {
			G_Admin_Print( ent, "^1Bots have no alias history.\n" );
			return;
		}
		if ( G_Admin_IsOwner( targetNum ) ) {
			G_Admin_Print( ent, va( "%s^7 [OWNER]\n", level.clients[targetNum].pers.netname ) );
			return;
		}
		Q_strncpyz( currentName, level.clients[targetNum].pers.netname, sizeof( currentName ) );
		if ( !trap_RWA_Admin || !trap_RWA_Admin( RWA_ADMIN_GET_CLIENT_ID, targetNum, 0, NULL, NULL, targetId, sizeof( targetId ) ) ) {
			G_Admin_Print( ent, "^1Target player does not have a verified ID.\n" );
			return;
		}
	}

	out[0] = '\0';
	if ( trap_RWA_Admin && trap_RWA_Admin( RWA_ADMIN_GET_ALIASES, 0, 0, targetId, NULL, out, sizeof( out ) ) > 0 ) {
		G_Admin_Print( ent, va( "%s^7\nAliases: %s^7\n", currentName, out ) );
	} else {
		G_Admin_Print( ent, va( "%s^7\nAliases: (none)\n", currentName ) );
	}
}

static void Admin_MoveId_f( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], const char *rawArgs ) {
	int targetNum;
	static char out[512];
	(void)rawArgs;

	if ( argc < 3 ) {
		G_Admin_Print( ent, "Usage: !moveid <old_id> <clientnum>\n" );
		return;
	}
	if ( !G_Admin_IsHexId( argv[1] ) ) {
		G_Admin_Print( ent, "^1Old ID must be 32 hex characters.\n" );
		return;
	}
	if ( !G_Admin_IsDigits( argv[2] ) ) {
		G_Admin_Print( ent, "^1Second argument must be a connected client number.\n" );
		return;
	}
	targetNum = atoi( argv[2] );
	out[0] = '\0';
	if ( trap_RWA_Admin && trap_RWA_Admin( RWA_ADMIN_MOVE_ID, targetNum, 0, argv[1], NULL, out, sizeof( out ) ) ) {
		G_Admin_Print( ent, va( "^2%s\n", out ) );
	} else {
		G_Admin_Print( ent, va( "^1%s\n", out[0] ? out : "!moveid failed." ) );
	}
}

qboolean G_Admin_CheckVoteKick( int callerNum, const char *voteType, const char *targetArg ) {
	int callerLvl = G_Admin_ClientLevel( callerNum );
	int targetNum = -1;
	int targetLvl;
	char arg[MAX_TOKEN_CHARS];
	int i = 0;

	while ( targetArg[i] && targetArg[i] != ' ' && targetArg[i] != '\t' && i < (int)sizeof( arg ) - 1 ) {
		arg[i] = targetArg[i];
		i++;
	}
	arg[i] = '\0';

	if ( !arg[0] || !Q_stricmp( arg, "all" ) || !Q_stricmp( arg, "allbots" ) ) {
		trap_SendServerCommand( callerNum, "print \"^1Invalid vote-kick target.\n\"" );
		return qfalse;
	}

	if ( !Q_stricmp( voteType, "clientkick" ) ) {
		if ( !G_Admin_IsDigits( arg ) ) {
			trap_SendServerCommand( callerNum, "print \"^1clientkick requires a client number.\n\"" );
			return qfalse;
		}
		targetNum = atoi( arg );
		if ( targetNum < 0 || targetNum >= level.maxclients || level.clients[targetNum].pers.connected == CON_DISCONNECTED ) {
			trap_SendServerCommand( callerNum, va( "print \"^1Client %d is not connected.\n\"", targetNum ) );
			return qfalse;
		}
	} else {
		targetNum = G_Admin_FindClient( &g_entities[callerNum], arg );
		if ( targetNum < 0 ) {
			return qfalse;
		}
	}

	targetLvl = G_Admin_ClientLevel( targetNum );

	// Nobody can vote-kick the owner
	if ( targetLvl >= RWA_PERM_OWNER ) {
		trap_SendServerCommand( callerNum, "print \"^1Cannot vote-kick the server owner.\n\"" );
		return qfalse;
	}

	// Protected players (level 1+):
	// - L0..L3 cannot vote-kick level 1+
	// - L4 can vote-kick protected players below L4 (L1..L3), never equal/higher
	// - L5 can vote-kick everyone including other L5s (except owner, already checked)
	// - Owner can vote-kick anyone (except owner, already checked)
	if ( targetLvl >= RWA_PERM_PROTECTED ) {
		if ( callerLvl < RWA_PERM_SENIOR ) {
			trap_SendServerCommand( callerNum, "print \"^1Cannot vote-kick a protected player.\n\"" );
			return qfalse;
		}
		if ( callerLvl == RWA_PERM_SENIOR && targetLvl >= RWA_PERM_SENIOR ) {
			trap_SendServerCommand( callerNum, "print \"^1Cannot vote-kick an equal or higher level admin.\n\"" );
			return qfalse;
		}
	}

	level.voteKickTarget = targetNum;
	level.voteKickByAdmin = ( callerLvl >= RWA_PERM_SENIOR && targetLvl >= RWA_PERM_PROTECTED ) ? qtrue : qfalse;
	return qtrue;
}

// ---------------- Command Table ----------------

static const rwaAdminCmd_t rwaAdminCmds[] = {
	// L0
	{ "help",      RWA_PERM_NONE,   "list available ! commands or show command usage", "Usage: !help [command]", Admin_Help_f },
	{ "myperm",    RWA_PERM_NONE,   "show your permission level", "Usage: !myperm", Admin_MyPerm_f },
	{ "players",   RWA_PERM_NONE,   "list connected players (admins see client# and IDs)", "Usage: !players", Admin_Players_f },
	{ "checkban",  RWA_PERM_NONE,   "check ban/kick status for yourself or an ID/IP", "Usage: !checkban [id|ip]", Admin_CheckBan_f },
	{ "mappool",   RWA_PERM_NONE,   "list maps in the server map pool", "Usage: !mappool", Admin_Mappool_f },
	// L2
	{ "lock",      RWA_PERM_MOD,    "lock a team (red, blue, or all)", "Usage: !lock <red|blue|all>", Admin_Lock_f },
	{ "unlock",    RWA_PERM_MOD,    "unlock a team (red, blue, or all)", "Usage: !unlock <red|blue|all>", Admin_Unlock_f },
	{ "mute",      RWA_PERM_MOD,    "mute a player's chat", "Usage: !mute <player|clientnum>", Admin_Mute_f },
	{ "unmute",    RWA_PERM_MOD,    "unmute a player's chat", "Usage: !unmute <player|clientnum>", Admin_Unmute_f },
	{ "red",       RWA_PERM_MOD,    "move a player to the red team", "Usage: !red <player|clientnum>", Admin_Red_f },
	{ "blue",      RWA_PERM_MOD,    "move a player to the blue team", "Usage: !blue <player|clientnum>", Admin_Blue_f },
	{ "spectate",  RWA_PERM_MOD,    "move a player to spectators", "Usage: !spectate <player|clientnum>", Admin_Spectate_f },
	{ "free",      RWA_PERM_MOD,    "move a player to free/playing", "Usage: !free <player|clientnum>", Admin_Free_f },
	{ "switch",    RWA_PERM_MOD,    "swap teams of two players", "Usage: !switch <playerA> <playerB>", Admin_Switch_f },
	{ "shuffle",   RWA_PERM_MOD,    "shuffle teams (warmup only)", "Usage: !shuffle", Admin_Shuffle_f },
	// L3
	{ "kick",      RWA_PERM_ADMIN,  "kick a player until map end or up to 1h", "Usage: !kick <player|clientnum> [time] [reason]", Admin_Kick_f },
	{ "yes",       RWA_PERM_ADMIN,  "force-pass the active vote", "Usage: !yes", Admin_Yes_f },
	{ "no",        RWA_PERM_ADMIN,  "cancel the active vote", "Usage: !no", Admin_No_f },
	{ "allready",  RWA_PERM_ADMIN,  "ready up all playing humans in warmup", "Usage: !allready", Admin_AllReady_f },
	{ "abort",     RWA_PERM_ADMIN,  "abort the current match back to warmup", "Usage: !abort", Admin_Abort_f },
	{ "map",       RWA_PERM_ADMIN,  "change map (and optional mode)", "Usage: !map <mapname> [mode]", Admin_Map_f },
	{ "teamsize",  RWA_PERM_ADMIN,  "set max players per team (0 = unlimited)", "Usage: !teamsize <0-16>", Admin_TeamSize_f },
	{ "slap",      RWA_PERM_ADMIN,  "slap a player with knockback and damage", "Usage: !slap <player|clientnum> [damage]", Admin_Slap_f },
	{ "slay",      RWA_PERM_ADMIN,  "slay a player immediately", "Usage: !slay <player|clientnum>", Admin_Slay_f },
	// L4
	{ "ban",       RWA_PERM_SENIOR, "ban a player by ID and optional IP", "Usage: !ban <player|clientnum|id|ip> <time|perm> [-noip] [reason]", Admin_Ban_f },
	{ "unban",     RWA_PERM_SENIOR, "remove a ban or kick entry from banlist.txt", "Usage: !unban <id|ip|#index>", Admin_Unban_f },
	{ "banlist",   RWA_PERM_SENIOR, "list active bans and kicks", "Usage: !banlist", Admin_Banlist_f },
	{ "alias",     RWA_PERM_SENIOR, "show a player's known aliases", "Usage: !alias <player|clientnum|id>", Admin_Alias_f },
	{ "setperm",   RWA_PERM_SENIOR, "set a player's permission level (0-5)", "Usage: !setperm <clientnum|id> <0-5>", Admin_SetPerm_f },
	{ "getperm",   RWA_PERM_SENIOR, "show a player's permission level", "Usage: !getperm <clientnum|id>", Admin_GetPerm_f },
	// L5
	{ "rcon",      RWA_PERM_SUPER,  "execute a server console command", "Usage: !rcon <command>", Admin_Rcon_f },
	{ "addbot",    RWA_PERM_SUPER,  "add a bot to the server", "Usage: !addbot <botname> [skill] [team]", Admin_AddBot_f },
	{ "removebot", RWA_PERM_SUPER,  "remove a bot (or all bots)", "Usage: !removebot <botname|clientnum|all>", Admin_RemoveBot_f },
	// Owner
	{ "moveid",    RWA_PERM_OWNER,  "transfer level, aliases, and bans from an old ID to a client", "Usage: !moveid <old_id> <clientnum>", Admin_MoveId_f },
};
static const int rwaNumAdminCmds = (int)( sizeof( rwaAdminCmds ) / sizeof( rwaAdminCmds[0] ) );

static void Admin_Help_f( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], const char *rawArgs ) {
	int issuerLvl = G_Admin_ClientLevel( (int)( ent - g_entities ) );
	int i;
	(void)rawArgs;

	if ( argc >= 2 ) {
		const char *query = argv[1];
		if ( query[0] == '!' ) query++;
		for ( i = 0; i < rwaNumAdminCmds; i++ ) {
			if ( !Q_stricmp( rwaAdminCmds[i].name, query ) ) {
				const char *lvlStr = ( rwaAdminCmds[i].minLevel >= RWA_PERM_OWNER )
					? "Owner" : va( "Level %d", rwaAdminCmds[i].minLevel );
				G_Admin_Print( ent, va( S_COLOR_CMD "!%s ^7(%s) - " S_COLOR_HELP "%s\n%s\n",
					rwaAdminCmds[i].name, lvlStr, rwaAdminCmds[i].shortDesc, rwaAdminCmds[i].usage ) );
				return;
			}
		}
		G_Admin_Print( ent, va( "^1Unknown admin command '!%s'.\n", query ) );
		return;
	}

	G_Admin_Print( ent, "^5Available ! commands (use !help <cmd> for usage):\n" );
	for ( i = 0; i < rwaNumAdminCmds; i++ ) {
		if ( rwaAdminCmds[i].minLevel > issuerLvl ) continue;
		G_Admin_Print( ent, va( "  " S_COLOR_CMD "!%-12s ^7- " S_COLOR_HELP "%s\n",
			rwaAdminCmds[i].name, rwaAdminCmds[i].shortDesc ) );
	}
}

static const rwaAdminCmd_t *G_Admin_Lookup( const char *name ) {
	int i;
	for ( i = 0; i < rwaNumAdminCmds; i++ ) {
		if ( !Q_stricmp( rwaAdminCmds[i].name, name ) ) {
			return &rwaAdminCmds[i];
		}
	}
	return NULL;
}

static int G_Admin_Tokenize( const char *text, char argv[][MAX_TOKEN_CHARS], int maxArgs, const char **outRawArgs ) {
	const char *p = text;
	int argc = 0;

	*outRawArgs = "";
	while ( *p == ' ' || *p == '\t' ) p++;
	while ( *p && argc < maxArgs ) {
		int len = 0;
		if ( *p == '"' ) {
			p++;
			while ( *p && *p != '"' ) {
				if ( len < MAX_TOKEN_CHARS - 1 ) argv[argc][len++] = *p;
				p++;
			}
			if ( *p == '"' ) p++;
		} else {
			while ( *p && *p != ' ' && *p != '\t' ) {
				if ( len < MAX_TOKEN_CHARS - 1 ) argv[argc][len++] = *p;
				p++;
			}
		}
		argv[argc][len] = '\0';
		argc++;
		while ( *p == ' ' || *p == '\t' ) p++;
		if ( argc == 1 ) {
			*outRawArgs = p;
		}
	}
	return argc;
}

static qboolean G_Admin_Dispatch( gentity_t *ent, int argc, char argv[][MAX_TOKEN_CHARS], const char *rawArgs ) {
	const rwaAdminCmd_t *cmd;
	int issuerLvl;

	if ( argc < 1 || argv[0][0] != '!' || !argv[0][1] ) {
		return qfalse;
	}
	cmd = G_Admin_Lookup( argv[0] + 1 );
	if ( !cmd ) {
		return qfalse;
	}

	issuerLvl = G_Admin_ClientLevel( (int)( ent - g_entities ) );
	if ( issuerLvl < cmd->minLevel ) {
		if ( cmd->minLevel >= RWA_PERM_OWNER ) {
			G_Admin_Print( ent, va( "^1Permission denied: !%s is owner-only.\n", cmd->name ) );
		} else {
			G_Admin_Print( ent, va( "^1Permission denied: !%s requires level %d (you have level %d).\n",
				cmd->name, cmd->minLevel, issuerLvl ) );
		}
		return qtrue;
	}

	cmd->handler( ent, argc, argv, rawArgs );
	return qtrue;
}

qboolean G_Admin_TryCommand( gentity_t *ent, const char *text ) {
	static char argv[RWA_MAX_ADMIN_ARGS][MAX_TOKEN_CHARS];
	const char *rawArgs;
	int argc;

	if ( !ent || !ent->client || !text ) {
		return qfalse;
	}
	while ( *text == ' ' || *text == '\t' ) text++;
	if ( text[0] != '!' || !text[1] ) {
		return qfalse;
	}
	argc = G_Admin_Tokenize( text, argv, RWA_MAX_ADMIN_ARGS, &rawArgs );
	return G_Admin_Dispatch( ent, argc, argv, rawArgs );
}

qboolean G_Admin_TryConsoleCommand( gentity_t *ent, const char *cmd0 ) {
	static char argv[RWA_MAX_ADMIN_ARGS][MAX_TOKEN_CHARS];
	static char rawBuf[MAX_STRING_CHARS];
	int argc, i;

	if ( !ent || !ent->client || !cmd0 || cmd0[0] != '!' || !cmd0[1] ) {
		return qfalse;
	}
	argc = trap_Argc();
	if ( argc > RWA_MAX_ADMIN_ARGS ) argc = RWA_MAX_ADMIN_ARGS;
	for ( i = 0; i < argc; i++ ) {
		trap_Argv( i, argv[i], MAX_TOKEN_CHARS );
	}
	rawBuf[0] = '\0';
	for ( i = 1; i < argc; i++ ) {
		if ( i > 1 ) Q_strcat( rawBuf, sizeof( rawBuf ), " " );
		Q_strcat( rawBuf, sizeof( rawBuf ), argv[i] );
	}
	return G_Admin_Dispatch( ent, argc, argv, rawBuf );
}
