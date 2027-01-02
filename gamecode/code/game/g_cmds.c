// Copyright (C) 1999-2000 Id Software, Inc.
//
#include "g_local.h"
#include "g_admin.h"


/*
==================
RWA_ScoreFlags

RWA: RWA_SBF_* bits for one player (see bg_public.h).
==================
*/
static int RWA_ScoreFlags( gclient_t *cl ) {
	int flags = 0;

	if ( cl->pers.connected == CON_CONNECTING ) {
		flags |= RWA_SBF_CONNECTING;
	}
	if ( level.intermissiontime && cl->readyToExit ) {
		flags |= RWA_SBF_READY;
	}
	// RWA: warmup ready-up marker (/ready)
	if ( RWA_ReadyPhase() && cl->sess.sessionTeam != TEAM_SPECTATOR && RWA_ClientReady( cl ) ) {
		flags |= RWA_SBF_READY;
	}
	// RWA: away (/afk) spectator
	if ( cl->sess.afk && cl->sess.sessionTeam == TEAM_SPECTATOR ) {
		flags |= RWA_SBF_AFK;
	}
	// RWA: in line to play, every gametype (TODO 37), with the place in line
	if ( G_QueueEligible( cl ) ) {
		int pos = G_QueuePosition( cl );

		flags |= RWA_SBF_QUEUED | ( ( pos < 255 ? pos : 255 ) << RWA_SBF_QPOS_SHIFT );
	}
	if ( cl->ps.powerups[ PW_REDFLAG ] ) {
		flags |= RWA_SBF_REDFLAG;
	}
	if ( cl->ps.powerups[ PW_BLUEFLAG ] ) {
		flags |= RWA_SBF_BLUEFLAG;
	}
	if ( cl->ps.powerups[ PW_NEUTRALFLAG ] ) {
		flags |= RWA_SBF_NEUTRALFLAG;
	}
	// RWA: mark eliminated or dead players in round-based modes
	if ( cl->rwaEliminated || ( G_Mode()->roundBased && !level.warmupTime
		&& cl->sess.sessionTeam != TEAM_SPECTATOR
		&& g_entities[ cl - level.clients ].health <= 0 ) ) {
		flags |= RWA_SBF_DEAD;
	}
	return flags;
}


/*
==================
RWA_Accuracy

RWA: overall accuracy from the per-weapon counters, so it shares the
scoreboard stats' lifetime (the old accuracy_* totals survive team changes).
==================
*/
static int RWA_Accuracy( const rwaStats_t *st ) {
	int w, shots, hits;

	shots = hits = 0;
	for ( w = WP_NONE + 1; w < WP_NUM_WEAPONS; w++ ) {
		shots += st->shots[ w ];
		hits += st->hits[ w ];
	}
	if ( shots <= 0 ) {
		return 0;
	}
	if ( hits > shots ) {	// RWA: splash can count a hit per shot at most, but be safe
		hits = shots;
	}
	return hits * 100 / shots;
}


/*
==================
DeathmatchScoreboardMessage

RWA: sends the scoreboard as one or more "rwscores" commands (chunks), so
the 1022-character server command limit no longer cuts players off:

  rwscores <first> <total> <redScore> <blueScore> <entry> <entry> ...

  first   index of the first entry in this chunk (0 starts a new list)
  total   entries in the whole list (all connected clients, score order,
          spectators last in queue order)
  entry   RWA_SCORE_FIELDS ints:
          client score ping minutes flags kills deaths damageGiven
          damageTaken accuracy captures assists defends thaws freezes

Each command is kept under RWA_SCORE_CHUNK characters. The client keeps
the previous list until the last chunk arrives. The old "scores" command
is no longer sent; cgame still parses it for old demos.
==================
*/
#define RWA_SCORE_CHUNK		1000	// RWA: max characters per command (engine drops > 1022)
#define RWA_SCORE_FIELDS	15		// RWA: ints per entry (cg_servercmds.c must match)

static void RWA_WeaponStatsMessage( gentity_t *ent );	// RWA: below
static void RWA_AwardsMessage( gentity_t *ent, int clientNum );	// RWA: below

void DeathmatchScoreboardMessage( gentity_t *ent ) {
	char		entry[ 256 ];
	char		string[ RWA_SCORE_CHUNK + 1 ];
	char		prefix[ 64 ];
	int			stringlength, prefixlength;
	int			i, j, ping, first, total;
	gclient_t	*cl;

	total = level.numConnectedClients;
	first = 0;
	string[0] = '\0';
	stringlength = 0;

	// RWA: rwscores: scoreboard sent in chunks
	for ( i = 0 ; i < total ; i++ ) {
		cl = &level.clients[ level.sortedClients[i] ];

		if ( cl->pers.connected == CON_CONNECTING ) {
			ping = -1;
		} else {
			ping = cl->ps.ping < 999 ? cl->ps.ping : 999;
		}

		// RWA: rwscores: scoreboard sent in chunks
		j = BG_sprintf( entry, " %i %i %i %i %i %i %i %i %i %i %i %i %i %i %i",
			level.sortedClients[i],
			cl->ps.persistant[PERS_SCORE],
			ping,
			(level.time - cl->pers.enterTime)/60000,
			RWA_ScoreFlags( cl ),
			cl->rwaStats.kills,
			cl->ps.persistant[PERS_KILLED],
			cl->rwaStats.damageGiven,
			cl->rwaStats.damageTaken,
			RWA_Accuracy( &cl->rwaStats ),
			cl->ps.persistant[PERS_CAPTURES],
			cl->ps.persistant[PERS_ASSIST_COUNT],
			cl->ps.persistant[PERS_DEFEND_COUNT],
			cl->rwaStats.thaws,
			cl->rwaStats.freezes );

		prefixlength = BG_sprintf( prefix, "rwscores %i %i %i %i", first, total,
			level.teamScores[TEAM_RED], level.teamScores[TEAM_BLUE] );

		// RWA: chunk full: send it and start the next one at this entry
		if ( stringlength > 0 && prefixlength + stringlength + j > RWA_SCORE_CHUNK ) {
			trap_SendServerCommand( ent-g_entities, va( "%s%s", prefix, string ) );
			first = i;
			string[0] = '\0';
			stringlength = 0;
		}

		strcpy( string + stringlength, entry );
		stringlength += j;
	}

	// RWA: last (or only) chunk; an empty list is still sent so the client clears it
	trap_SendServerCommand( ent-g_entities, va( "rwscores %i %i %i %i%s", first, total,
		level.teamScores[TEAM_RED], level.teamScores[TEAM_BLUE], string ) );

	// RWA: duel: per-weapon stats of the players, right after the list
	if ( g_gametype.integer == GT_TOURNAMENT ) {
		RWA_WeaponStatsMessage( ent );
	}

	// RWA: end of match: award counts of the player and of whoever they follow (TODO 20)
	if ( level.intermissiontime ) {
		gclient_t *self = ent->client;

		if ( self->sess.sessionTeam != TEAM_SPECTATOR ) {
			RWA_AwardsMessage( ent, ent - g_entities );
		} else if ( self->sess.spectatorState == SPECTATOR_FOLLOW && self->sess.spectatorClient >= 0
			&& self->sess.spectatorClient < level.maxclients ) {
			RWA_AwardsMessage( ent, self->sess.spectatorClient );
		}
	}
}


/*
==================
RWA_AwardsMessage

RWA: "rwawards <client> <id> <count> ..." with the awards the client got
this match (TODO 20): the Ratmod awards (extAward_t ids) and the stock
medals (RWA_AWARD_* ids). Pairs with a zero count are left out.
==================
*/
static void RWA_AwardsMessage( gentity_t *ent, int clientNum ) {
	char		string[ RWA_SCORE_CHUNK + 1 ];
	int			i, len;
	gclient_t	*cl = &level.clients[ clientNum ];
	int			stock[ RWA_AWARD_NUM - EAWARD_NUM_AWARDS ];

	if ( cl->pers.connected != CON_CONNECTED ) {
		return;
	}
	stock[ RWA_AWARD_IMPRESSIVE - EAWARD_NUM_AWARDS ] = cl->ps.persistant[ PERS_IMPRESSIVE_COUNT ];
	stock[ RWA_AWARD_EXCELLENT - EAWARD_NUM_AWARDS ] = cl->ps.persistant[ PERS_EXCELLENT_COUNT ];
	stock[ RWA_AWARD_GAUNTLET - EAWARD_NUM_AWARDS ] = cl->ps.persistant[ PERS_GAUNTLET_FRAG_COUNT ];
	stock[ RWA_AWARD_CAPTURE - EAWARD_NUM_AWARDS ] = cl->ps.persistant[ PERS_CAPTURES ];
	stock[ RWA_AWARD_ASSIST - EAWARD_NUM_AWARDS ] = cl->ps.persistant[ PERS_ASSIST_COUNT ];
	stock[ RWA_AWARD_DEFEND - EAWARD_NUM_AWARDS ] = cl->ps.persistant[ PERS_DEFEND_COUNT ];

	len = BG_sprintf( string, "rwawards %i", clientNum );
	for ( i = 0; i < RWA_AWARD_NUM && len < RWA_SCORE_CHUNK - 24; i++ ) {
		int count = ( i < EAWARD_NUM_AWARDS ) ? cl->awardTrack.counts[ i ] : stock[ i - EAWARD_NUM_AWARDS ];

		if ( count > 0 ) {
			len += BG_sprintf( string + len, " %i %i", i, count );
		}
	}
	trap_SendServerCommand( ent - g_entities, string );
}


/*
==================
RWA_WeaponStatsMessage

RWA: duel scoreboard weapon grid. One command per playing (non-spectator)
client, sent after the "rwscores" list:

  rwwstats <client> <numWeapons> then <shots> <hits> <kills> for each
  weapon from 1 (gauntlet) to numWeapons - 1

Same counters as the accuracy totals (g_weapon.c, g_missile.c) and the
kill counts (player_die), so they share the score's lifetime. With 13
weapons and 10-digit numbers a command is at most about 460 characters,
well under the 1022-character limit, and only the (normally two) duel
players get one.
==================
*/
static void RWA_WeaponStatsFor( gentity_t *ent, int clientNum ) {	// RWA: one client's line (also /wstats)
	char		string[ RWA_SCORE_CHUNK + 1 ];
	int			w, len;
	gclient_t	*cl = &level.clients[ clientNum ];

	len = BG_sprintf( string, "rwwstats %i %i", clientNum, WP_NUM_WEAPONS );
	for ( w = WP_NONE + 1; w < WP_NUM_WEAPONS; w++ ) {
		len += BG_sprintf( string + len, " %i %i %i", cl->rwaStats.shots[ w ],
			cl->rwaStats.hits[ w ], cl->rwaStats.weaponKills[ w ] );
	}
	trap_SendServerCommand( ent-g_entities, string );
}

static void RWA_WeaponStatsMessage( gentity_t *ent ) {
	int			i;
	gclient_t	*cl;

	for ( i = 0; i < level.numConnectedClients; i++ ) {
		cl = &level.clients[ level.sortedClients[i] ];
		if ( cl->pers.connected != CON_CONNECTED || cl->sess.sessionTeam == TEAM_SPECTATOR ) {
			continue;
		}
		RWA_WeaponStatsFor( ent, level.sortedClients[i] );	// RWA
	}
}


/*
==================
Cmd_WStats_f

RWA: "wstats": the per-weapon stats ("rwwstats") for the stats panel
(TODO 12, +wstats and the end of the match): your own, or those of the
player you follow; in duel both players'. At most one answer a second.
==================
*/
static void Cmd_WStats_f( gentity_t *ent ) {
	gclient_t	*cl = ent->client;
	int			target;

	if ( cl->pers.wstatsRequestTime && level.time >= cl->pers.wstatsRequestTime
		&& level.time - cl->pers.wstatsRequestTime < 1000 ) {
		return;
	}
	cl->pers.wstatsRequestTime = level.time;

	if ( g_gametype.integer == GT_TOURNAMENT ) {
		RWA_WeaponStatsMessage( ent );
		return;
	}
	target = ent - g_entities;
	if ( cl->sess.sessionTeam == TEAM_SPECTATOR ) {
		if ( cl->sess.spectatorState != SPECTATOR_FOLLOW || cl->sess.spectatorClient < 0
			|| cl->sess.spectatorClient >= level.maxclients ) {
			return;
		}
		target = cl->sess.spectatorClient;
	}
	if ( level.clients[ target ].pers.connected == CON_CONNECTED ) {
		RWA_WeaponStatsFor( ent, target );
	}
}


/*
==================
Cmd_Score_f

Request current scoreboard information
==================
*/
void Cmd_Score_f( gentity_t *ent ) {
	gclient_t *cl = ent->client;

	// RWA: answer a client at most once a second; one answer can be several
	// commands now (cgame asks every 2 s while the scoreboard is up)
	if ( cl->pers.scoreRequestTime && level.time >= cl->pers.scoreRequestTime
		&& level.time - cl->pers.scoreRequestTime < 1000 ) {
		return;
	}
	cl->pers.scoreRequestTime = level.time;
	DeathmatchScoreboardMessage( ent );
}


/*
==================
CheatsOk
==================
*/
qboolean	CheatsOk( gentity_t *ent ) {
	if ( !g_cheats.integer ) {
		trap_SendServerCommand( ent-g_entities, "print \"Cheats are not enabled on this server.\n\"");
		return qfalse;
	}
	if ( ent->health <= 0 ) {
		trap_SendServerCommand( ent-g_entities, "print \"You must be alive to use this command.\n\"");
		return qfalse;
	}
	return qtrue;
}


/*
==================
ConcatArgs
==================
*/
char *ConcatArgs( int start ) {
	static char line[MAX_STRING_CHARS];
	char	arg[MAX_STRING_CHARS];
	int		i, c, tlen;
	int		len;

	len = 0;
	c = trap_Argc();
	for ( i = start ; i < c ; i++ ) {
		trap_Argv( i, arg, sizeof( arg ) );
		tlen = (int)strlen( arg );
		if ( len + tlen >= sizeof( line )-1 ) {
			break;
		}
		memcpy( line + len, arg, tlen );
		len += tlen;
		if ( i != c - 1 ) {
			line[len] = ' ';
			len++;
		}
	}

	line[len] = '\0';

	return line;
}


/*
==================
SanitizeString

Remove case and control characters
==================
*/
void SanitizeString( const char *in, char *out ) {
	while ( *in ) {
		if ( *in == 27 ) {
			in += 2;		// skip color code
			continue;
		}
		if ( *in < ' ' ) {
			in++;
			continue;
		}
		*out = tolower( *in );
		out++;
		in++;
	}

	*out = '\0';
}


/*
==================
ClientNumberFromString

Returns a player number for either a number or name string
Returns -1 if invalid
==================
*/
int ClientNumberFromString( gentity_t *to, char *s ) {
	gclient_t	*cl;
	int			idnum;
	char		s2[MAX_STRING_CHARS];
	char		n2[MAX_STRING_CHARS];

	// numeric values are just slot numbers
	if (s[0] >= '0' && s[0] <= '9') {
		idnum = atoi( s );
		if ( (unsigned) idnum >= (unsigned)level.maxclients ) {
			trap_SendServerCommand( to-g_entities, va("print \"Bad client slot: %i\n\"", idnum));
			return -1;
		}

		cl = &level.clients[idnum];
		if ( cl->pers.connected != CON_CONNECTED ) {
			trap_SendServerCommand( to-g_entities, va("print \"Client %i is not active\n\"", idnum));
			return -1;
		}
		return idnum;
	}

	// check for a name match
	SanitizeString( s, s2 );
	for ( idnum=0,cl=level.clients ; idnum < level.maxclients ; idnum++,cl++ ) {
		if ( cl->pers.connected != CON_CONNECTED ) {
			continue;
		}
		SanitizeString( cl->pers.netname, n2 );
		if ( !strcmp( n2, s2 ) ) {
			return idnum;
		}
	}

	trap_SendServerCommand( to-g_entities, va("print \"User %s is not on the server\n\"", s));
	return -1;
}


/*
==================
Cmd_Give_f

Give items to a client
==================
*/
void Cmd_Give_f( gentity_t *ent )
{
	char		*name;
	gitem_t		*it;
	int			i;
	qboolean	give_all;
	gentity_t	*it_ent;
	trace_t		trace;

	if ( !CheatsOk( ent ) ) {
		return;
	}

	name = ConcatArgs( 1 );

	if (Q_stricmp(name, "all") == 0)
		give_all = qtrue;
	else
		give_all = qfalse;

	if (give_all || Q_stricmp( name, "health") == 0)
	{
		ent->health = ent->client->ps.stats[STAT_MAX_HEALTH];
		if (!give_all)
			return;
	}

	if (give_all || Q_stricmp(name, "weapons") == 0)
	{
		ent->client->ps.stats[STAT_WEAPONS] = (1 << WP_NUM_WEAPONS) - 1 - 
			( 1 << WP_GRAPPLING_HOOK ) - ( 1 << WP_NONE );
		if (!give_all)
			return;
	}

	if (give_all || Q_stricmp(name, "ammo") == 0)
	{
		for ( i = WP_MACHINEGUN ; i < MAX_WEAPONS ; i++ ) {
			if (i == WP_GRAPPLING_HOOK)
				continue;
			ent->client->ps.ammo[i] = 999;
		}
		if (!give_all)
			return;
	}

	if (give_all || Q_stricmp(name, "armor") == 0)
	{
		ent->client->ps.stats[STAT_ARMOR] = 200;

		if (!give_all)
			return;
	}

	if (Q_stricmp(name, "quad") == 0) {
		ent->client->ps.powerups[PW_QUAD] = level.time + 100*1000;
		return;
	}

	if (Q_stricmp(name, "haste") == 0) {
		ent->client->ps.powerups[PW_HASTE] = level.time + 100*1000;
		return;
	}

	if (Q_stricmp(name, "invis") == 0) {
		ent->client->ps.powerups[PW_INVIS] = level.time + 100*1000;
		return;
	}

	if (Q_stricmp(name, "fly") == 0) {
		ent->client->ps.powerups[PW_FLIGHT] = level.time + 100*1000;
		return;
	}

	if (Q_stricmp(name, "regen") == 0) {
		ent->client->ps.powerups[PW_REGEN] = level.time + 100*1000;
		return;
	}

	if (Q_stricmp(name, "suit") == 0) {
		ent->client->ps.powerups[PW_BATTLESUIT] = level.time + 100*1000;
		return;
	}

	if (Q_stricmp(name, "excellent") == 0) {
		ent->client->ps.persistant[PERS_EXCELLENT_COUNT]++;
		return;
	}
	if (Q_stricmp(name, "impressive") == 0) {
		ent->client->ps.persistant[PERS_IMPRESSIVE_COUNT]++;
		return;
	}
	if (Q_stricmp(name, "gauntletaward") == 0) {
		ent->client->ps.persistant[PERS_GAUNTLET_FRAG_COUNT]++;
		return;
	}
	if (Q_stricmp(name, "defend") == 0) {
		ent->client->ps.persistant[PERS_DEFEND_COUNT]++;
		return;
	}
	if (Q_stricmp(name, "assist") == 0) {
		ent->client->ps.persistant[PERS_ASSIST_COUNT]++;
		return;
	}

	// spawn a specific item right on the player
	if ( !give_all ) {
		it = BG_FindItem (name);
		if (!it) {
			return;
		}

		it_ent = G_Spawn();
		VectorCopy( ent->r.currentOrigin, it_ent->s.origin );
		it_ent->classname = it->classname;
		G_SpawnItem (it_ent, it);
		if (!it_ent || !it_ent->inuse) {
			return;
		}
		FinishSpawningItem (it_ent);
		if (!it_ent || !it_ent->inuse) {
			return;
		}
		memset( &trace, 0, sizeof( trace ) );
		Touch_Item (it_ent, ent, &trace);
		if (it_ent->inuse) {
			G_FreeEntity( it_ent );
		}
	}
}


void Cmd_Loaded_f( gentity_t *ent ) {
	int i;
	if ( !CheatsOk( ent ) ) {
		return;
	}

	if ( ent->health < ent->client->ps.stats[STAT_MAX_HEALTH] )
		ent->health = ent->client->ps.stats[STAT_HEALTH] = ent->client->ps.stats[STAT_MAX_HEALTH];

	if ( !ent->client->ps.powerups[PW_SCOUT] )
		ent->client->ps.stats[STAT_ARMOR] = 200;

	ent->client->ps.stats[STAT_WEAPONS] = (1 << WP_NUM_WEAPONS) - 1 - ( 1 << WP_NONE );

	for ( i = WP_MACHINEGUN ; i < MAX_WEAPONS ; i++ ) {
		if (i == WP_GRAPPLING_HOOK)
			continue;
		ent->client->ps.ammo[i] = 999;
	}
}


/*
==================
Cmd_God_f

Sets client to godmode

argv(0) god
==================
*/
void Cmd_God_f( gentity_t *ent )
{
	const char *msg;

	if ( !CheatsOk( ent ) ) {
		return;
	}

	ent->flags ^= FL_GODMODE;
	if (!(ent->flags & FL_GODMODE) )
		msg = "godmode OFF\n";
	else
		msg = "godmode ON\n";

	trap_SendServerCommand( ent-g_entities, va( "print \"%s\"", msg ) );
}


/*
==================
Cmd_Notarget_f

Sets client to notarget

argv(0) notarget
==================
*/
void Cmd_Notarget_f( gentity_t *ent ) {
	const char *msg;

	if ( !CheatsOk( ent ) ) {
		return;
	}

	ent->flags ^= FL_NOTARGET;
	if (!(ent->flags & FL_NOTARGET) )
		msg = "notarget OFF\n";
	else
		msg = "notarget ON\n";

	trap_SendServerCommand( ent-g_entities, va( "print \"%s\"", msg ) );
}


/*
==================
Cmd_Noclip_f

argv(0) noclip
==================
*/
void Cmd_Noclip_f( gentity_t *ent ) {
	const char *msg;

	if ( !CheatsOk( ent ) ) {
		return;
	}

	if ( ent->client->noclip ) {
		msg = "noclip OFF\n";
	} else {
		msg = "noclip ON\n";
	}
	ent->client->noclip = !ent->client->noclip;

	trap_SendServerCommand( ent-g_entities, va("print \"%s\"", msg));
}


/*
==================
Cmd_LevelShot_f

This is just to help generate the level pictures
for the menus.  It goes to the intermission immediately
and sends over a command to the client to resize the view,
hide the scoreboard, and take a special screenshot
==================
*/
void Cmd_LevelShot_f( gentity_t *ent ) {
	if ( !CheatsOk( ent ) ) {
		return;
	}

	// doesn't work in single player
	if ( g_gametype.integer == GT_SINGLE_PLAYER ) {
		trap_SendServerCommand( ent-g_entities, 
			"print \"Must be in g_gametype 0 for levelshot\n\"" );
		return;
	}

	if ( !ent->client->pers.localClient )
	{
		trap_SendServerCommand( ent - g_entities,
			"print \"The levelshot command must be executed by a local client\n\"" );
		return;
	}

	BeginIntermission();
	trap_SendServerCommand( ent-g_entities, "clientLevelShot" );
}


/*
==================
Cmd_TeamTask_f
==================
*/
void Cmd_TeamTask_f( gentity_t *ent ) {
	char userinfo[MAX_INFO_STRING];
	char arg[MAX_TOKEN_CHARS];
	int task;
	int client = ent->client - level.clients;

	if ( trap_Argc() != 2 ) {
		return;
	}
	trap_Argv( 1, arg, sizeof( arg ) );
	task = atoi( arg );

	trap_GetUserinfo( client, userinfo, sizeof( userinfo ) );
	Info_SetValueForKey( userinfo, "teamtask", va( "%d", task ) );
	trap_SetUserinfo( client, userinfo );
	ClientUserinfoChanged( client );
}


/*
=================
Cmd_Kill_f
=================
*/
void Cmd_Kill_f( gentity_t *ent ) {
	if ( ent->client->sess.sessionTeam == TEAM_SPECTATOR ) {
		return;
	}
	if (ent->health <= 0) {
		return;
	}
	// RWA: block /kill during countdown/active rounds when the mode forbids it
	if ( G_Mode()->noKill && !level.warmupTime
		&& ( level.roundState == ROUND_COUNTDOWN || level.roundState == ROUND_ACTIVE ) ) {
		trap_SendServerCommand( ent - g_entities, "print \"Kill is not allowed during a round.\n\"" );
		return;
	}
	// RWA: /kill only when g_allowKill is 1 (default 0). Same in every mode.
	if ( !g_allowKill.integer ) {
		trap_SendServerCommand( ent - g_entities, "print \"Kill is not allowed on this server.\n\"" );
		return;
	}
	ent->flags &= ~FL_GODMODE;
	ent->client->ps.stats[STAT_HEALTH] = ent->health = -999;
	player_die (ent, ent, ent, 100000, MOD_SUICIDE);
}


/*
=================
BroadcastTeamChange

Let everyone know about a team change
=================
*/
/*
=================
G_TeamDisplayName

RWA: a team's on-screen name in its color: g_redteam / g_blueteam when set,
else "Red" / "Blue".
=================
*/
const char *G_TeamDisplayName( team_t team ) {	// RWA
	static char	names[2][64];
	const char	*custom;
	int			i;

	if ( team != TEAM_RED && team != TEAM_BLUE ) {
		return "";
	}
	i = ( team == TEAM_RED ) ? 0 : 1;
	custom = ( team == TEAM_RED ) ? g_redteam.string : g_blueteam.string;
	Com_sprintf( names[i], sizeof( names[i] ), "%s%s" S_COLOR_WHITE,
		( team == TEAM_RED ) ? S_COLOR_RED : S_COLOR_BLUE,
		custom[0] ? custom : ( ( team == TEAM_RED ) ? "Red" : "Blue" ) );
	return names[i];
}

void BroadcastTeamChange( gclient_t *client, team_t oldTeam )
{
	int clientNum = client - level.clients;

	// RWA: team joins use the team names (g_redteam / g_blueteam, "" = Red / Blue)
	if ( client->sess.sessionTeam == TEAM_RED || client->sess.sessionTeam == TEAM_BLUE ) {
		G_BroadcastServerCommand( clientNum, va("cp \"%s" S_COLOR_WHITE " joined the %s team.\n\"",	// RWA
			client->pers.netname, G_TeamDisplayName( client->sess.sessionTeam ) ) );	// RWA
	} else if ( client->sess.sessionTeam == TEAM_SPECTATOR && oldTeam != TEAM_SPECTATOR ) {
		G_BroadcastServerCommand( clientNum, va("cp \"%s" S_COLOR_WHITE " spectates.\n\"",	// RWA: was "joined the spectators"
		client->pers.netname));
	} else if ( client->sess.sessionTeam == TEAM_FREE ) {
		G_BroadcastServerCommand( clientNum, va("cp \"%s" S_COLOR_WHITE " joined the battle.\n\"",
		client->pers.netname));
	}
}


/*
=================
G_TeamLocked

RWA: is the red or blue team locked (/lock)? Never during the intermission.
An empty team unlocks itself, as in OSP.
=================
*/
qboolean G_TeamLocked( team_t team ) {	// RWA
	if ( team != TEAM_RED && team != TEAM_BLUE ) {
		return qfalse;
	}
	if ( !level.teamLocked[team] ) {
		return qfalse;
	}
	if ( TeamCount( -1, team ) == 0 ) {
		level.teamLocked[team] = qfalse;	// RWA: nobody left to unlock it
		return qfalse;
	}
	return level.intermissiontime ? qfalse : qtrue;
}


/*
=================
Cmd_Lock_f

RWA: "lock" / "unlock" (TODO 10, OSP behavior): any player on a team locks or
unlocks his own team; spectators cannot. A locked team cannot be joined.
Team games only. Locks last until the map changes or restarts.
=================
*/
static void Cmd_Lock_f( gentity_t *ent, qboolean lock ) {	// RWA
	team_t team;
	const char *name;

	if ( g_gametype.integer < GT_TEAM ) {
		trap_SendServerCommand( ent - g_entities, "print \"lock / unlock is for team games only.\n\"" );
		return;
	}
	team = ent->client->sess.sessionTeam;
	if ( team != TEAM_RED && team != TEAM_BLUE ) {
		trap_SendServerCommand( ent - g_entities, "print \"Spectators can't lock a team.\n\"" );
		return;
	}
	name = G_TeamDisplayName( team );	// RWA: team names
	if ( lock == level.teamLocked[team] ) {
		trap_SendServerCommand( ent - g_entities, va( "print \"Your team is already %s.\n\"", lock ? "locked" : "unlocked" ) );
		return;
	}
	level.teamLocked[team] = lock;
	G_BroadcastServerCommand( -1, va( "print \"%s" S_COLOR_WHITE " %s the %s team.\n\"",
		ent->client->pers.netname, lock ? "locked" : "unlocked", name ) );
	G_LogPrintf( "TeamLock: %i %i %i\n", (int)( ent - g_entities ), team, lock ? 1 : 0 );
}


/*
=================
Cmd_Afk_f

RWA: "afk" / "here" (queue, TODO 20; slash commands only, no auto AFK).
/afk: a player goes to the spectators and a spectator leaves the line;
the scoreboard tags him [AFK]. /here: back, and in line to play (or
straight in when there is room). One console line goes to everyone.
=================
*/
static void Cmd_Afk_f( gentity_t *ent, qboolean away ) {	// RWA
	gclient_t	*client = ent->client;

	if ( away ) {
		if ( client->sess.afk ) {
			trap_SendServerCommand( ent - g_entities, "print \"You are already away. /here when you're back.\n\"" );
			return;
		}
		client->sess.afk = qtrue;
		client->sess.queued = qfalse;
		G_BroadcastServerCommand( -1, va( "print \"%s" S_COLOR_WHITE " is away (AFK).\n\"", client->pers.netname ) );
		if ( client->sess.sessionTeam != TEAM_SPECTATOR ) {
			SetTeam( ent, "spectator" );
		}
		G_WriteClientSessionData( client );
		CalculateRanks();
		return;
	}

	if ( !client->sess.afk ) {
		trap_SendServerCommand( ent - g_entities, "print \"You are not away.\n\"" );
		return;
	}
	// RWA: asking to play; SetTeam clears afk ("is back") when it puts him in line
	SetTeam( ent, "free" );
	if ( client->sess.afk ) {
		client->sess.afk = qfalse;
		G_BroadcastServerCommand( -1, va( "print \"%s" S_COLOR_WHITE " is back.\n\"", client->pers.netname ) );
	}
	G_WriteClientSessionData( client );
	CalculateRanks();
}


static qboolean AllowTeamSwitch( int clientNum, team_t newTeam ) {

	// RWA: a human is always let in: bots are removed to make room
	// (RWA_MakeRoomForHuman when the change is made), so a human only counts humans below
	qboolean	humanJoin = ( g_entities[clientNum].r.svFlags & SVF_BOT ) ? qfalse : qtrue;

	// RWA: a locked team (/lock, TODO 10) cannot be joined
	if ( ( newTeam == TEAM_RED || newTeam == TEAM_BLUE )
		&& level.clients[clientNum].sess.sessionTeam != newTeam && G_TeamLocked( newTeam ) ) {
		trap_SendServerCommand( clientNum, va( "print \"The %s team is locked.\n\"",	// RWA
			G_TeamDisplayName( newTeam ) ) );	// RWA: team names
		return qfalse;	// RWA
	}

	// RWA: g_maxTeamPlayers (was g_teamSizeMaximum; QL teamsize); full teams keep you where you are,
	// unless a bot on that team can make room for a human
	if ( G_MaxTeamPlayers() > 0 && ( newTeam == TEAM_RED || newTeam == TEAM_BLUE )	// RWA: + mode teamSize
		&& level.clients[clientNum].sess.sessionTeam != newTeam
		&& TeamCount( clientNum, newTeam ) >= G_MaxTeamPlayers()
		&& !( humanJoin && RWA_TeamHasBot( newTeam ) ) ) {
		trap_SendServerCommand( clientNum, va( "cp \"%s team is full.\n\"",
			G_TeamDisplayName( newTeam ) ) );	// RWA: team names
		return qfalse;
	}

	if ( g_teamForceBalance.integer && !G_Mode()->infected ) {	// RWA: Infected is asymmetric (1 vs N), no team balance
		int		counts[TEAM_NUM_TEAMS];

		// RWA: a human is balanced against humans only (bots are rebalanced by bot_minplayers); bots use stock counts
		if ( humanJoin ) {
			counts[TEAM_BLUE] = RWA_TeamHumanCount( clientNum, TEAM_BLUE );
			counts[TEAM_RED] = RWA_TeamHumanCount( clientNum, TEAM_RED );
		} else {
			counts[TEAM_BLUE] = TeamCount( clientNum, TEAM_BLUE );
			counts[TEAM_RED] = TeamCount( clientNum, TEAM_RED );
		}

		// We allow a spread of two
		if ( newTeam == TEAM_RED && counts[TEAM_RED] - counts[TEAM_BLUE] > 1 ) {
			trap_SendServerCommand( clientNum, "cp \"Red team has too many players.\n\"" );
			return qfalse; // ignore the request
		}

		if ( newTeam == TEAM_BLUE && counts[TEAM_BLUE] - counts[TEAM_RED] > 1 ) {
			trap_SendServerCommand( clientNum, "cp \"Blue team has too many players.\n\"" );
			return qfalse; // ignore the request
		}

		// It's ok, the team we are switching to has less or same number of players

		// RWA: QL: a player on a team cannot switch to the other team while the
		// teams are even (it would leave them two apart)
		{
			team_t oldTeam = level.clients[clientNum].sess.sessionTeam;
			if ( ( oldTeam == TEAM_RED || oldTeam == TEAM_BLUE )
				&& ( newTeam == TEAM_RED || newTeam == TEAM_BLUE ) && newTeam != oldTeam
				&& counts[TEAM_RED] == counts[TEAM_BLUE] ) {
				trap_SendServerCommand( clientNum, va( "cp \"%s team has too many players.\n\"",
					newTeam == TEAM_RED ? "Red" : "Blue" ) );
				return qfalse;
			}
		}
	}

	return qtrue;
}


/*
=================
SetTeam
=================
*/
qboolean SetTeam( gentity_t *ent, const char *s ) {
	team_t				team, oldTeam;
	gclient_t			*client;
	int					clientNum;
	spectatorState_t	specState;
	int					specClient;
	int					teamLeader;
	qboolean			checkTeamLeader;
	qboolean			wantsToPlay;	// RWA: queue (TODO 37): asked for a playing team

	// fix: this prevents rare creation of invalid players
	if ( !ent->inuse ) {
		return qfalse;
	}

	//
	// see what change is requested
	//

	clientNum = ent - g_entities;
	client = level.clients + clientNum;

	// early team override
	if ( client->pers.connected == CON_CONNECTING && g_gametype.integer >= GT_TEAM ) {
		if ( !Q_stricmp( s, "red" ) || !Q_stricmp( s, "r" ) ) {
			team = TEAM_RED;
		} else if ( !Q_stricmp( s, "blue" ) || !Q_stricmp( s, "b" ) ) {
			team = TEAM_BLUE; 
		} else {
			team = -1;
		}
		if ( team != -1 && AllowTeamSwitch( clientNum, team ) ) {
			if ( !( ent->r.svFlags & SVF_BOT ) ) {
				RWA_MakeRoomForHuman( clientNum, team );	// RWA: a bot makes room for a human
			}
			client->sess.sessionTeam = team;
			client->pers.teamState.state = TEAM_BEGIN;
			G_WriteClientSessionData( client );
			// count current clients and rank for scoreboard
			CalculateRanks();
		}
		return qfalse; // bypass flood protection
	}

	specClient = clientNum;
	specState = SPECTATOR_NOT;
	if ( !Q_stricmp( s, "scoreboard" ) || !Q_stricmp( s, "score" )  ) {
		team = TEAM_SPECTATOR;
		specState = SPECTATOR_SCOREBOARD;
	} else if ( !Q_stricmp( s, "follow1" ) ) {
		team = TEAM_SPECTATOR;
		specState = SPECTATOR_FOLLOW;
		specClient = -1;
	} else if ( !Q_stricmp( s, "follow2" ) ) {
		team = TEAM_SPECTATOR;
		specState = SPECTATOR_FOLLOW;
		specClient = -2;
	} else if ( !Q_stricmp( s, "q" ) || !Q_stricmp( s, "queue" ) ) {	// RWA: join queue alias (Ratmod /team q)
		team = TEAM_SPECTATOR;
		specState = SPECTATOR_NOT;
	} else if ( !Q_stricmp( s, "spectator" ) || !Q_stricmp( s, "s" ) ) {
		team = TEAM_SPECTATOR;
		specState = SPECTATOR_FREE;
	} else if ( g_gametype.integer >= GT_TEAM ) {
		// if running a team game, assign player to one of the teams
		specState = SPECTATOR_NOT;
		if ( !Q_stricmp( s, "red" ) || !Q_stricmp( s, "r" ) ) {
			team = TEAM_RED;
		} else if ( !Q_stricmp( s, "blue" ) || !Q_stricmp( s, "b" ) ) {
			team = TEAM_BLUE;
		} else {
			// pick the team with the least number of players
			team = RWA_PickTeam( clientNum, ( ent->r.svFlags & SVF_BOT ) ? qtrue : qfalse );	// RWA: was PickTeam( clientNum )
		}
		// RWA: QL: a colour can be chosen only while the match waits for players;
		// once the countdown or the match is under way, a joining spectator goes
		// to the smaller team
		if ( client->sess.sessionTeam == TEAM_SPECTATOR && level.warmupTime >= 0 ) {
			team = RWA_PickTeam( clientNum, ( ent->r.svFlags & SVF_BOT ) ? qtrue : qfalse );
		}

		// RWA: queue (TODO 37): a spectator who finds no room on either team gets in line
		if ( client->sess.sessionTeam == TEAM_SPECTATOR
			&& !G_TeamHasRoom( TEAM_RED, ( ent->r.svFlags & SVF_BOT ) ? qfalse : qtrue )
			&& !G_TeamHasRoom( TEAM_BLUE, ( ent->r.svFlags & SVF_BOT ) ? qfalse : qtrue ) ) {
			team = TEAM_SPECTATOR;
		} else if ( !AllowTeamSwitch( clientNum, team ) ) {
			return qtrue;
		}

	} else {
		// force them to spectators if there aren't any spots free
		team = TEAM_FREE;
	}

	// RWA: Infected: mid-round joiners start as Infected (TEAM_RED) and zombies cannot switch to Survivors mid-round
	if ( G_Mode()->infected && !level.warmupTime && level.roundState == ROUND_ACTIVE
		&& ( team == TEAM_RED || team == TEAM_BLUE ) ) {
		team = TEAM_RED;
	}

	// RWA: queue (TODO 37): anything but spectator, follow1/2 or scoreboard asks to play
	wantsToPlay = ( specState == SPECTATOR_NOT ) ? qtrue : qfalse;

	// RWA: g_maxPlayers (FFA-type only). A full game keeps you where you are, unless a bot can make room
	// for a human (ready-up on). Tourney keeps its own 2-player cap and spectator queue, below.
	if ( g_maxPlayers.integer > 0 && team == TEAM_FREE && g_gametype.integer == GT_FFA
		&& client->sess.sessionTeam != TEAM_FREE
		&& TeamCount( clientNum, TEAM_FREE ) >= g_maxPlayers.integer
		&& !( !( ent->r.svFlags & SVF_BOT ) && RWA_TeamHasBot( TEAM_FREE ) ) ) {
		team = TEAM_SPECTATOR;	// RWA: was "The game is full."; now the player gets in line (TODO 37)
	}

	// override decision if limiting the players
	if ( (g_gametype.integer == GT_TOURNAMENT)
		&& level.numNonSpectatorClients >= ( G_Mode()->multitourney ? G_MT_MaxPlayingClients() : 2 ) ) {	// RWA
		team = TEAM_SPECTATOR;
	} else if ( g_maxGameClients.integer > 0 && 
		level.numNonSpectatorClients >= g_maxGameClients.integer ) {
		team = TEAM_SPECTATOR;
	}

	// RWA: queue (TODO 37): asking to play with no room puts a spectator in
	// line (a new request keeps the place); asking to spectate leaves the line
	if ( team == TEAM_SPECTATOR ) {
		qboolean wasQueued = ( client->sess.sessionTeam == TEAM_SPECTATOR ) ? client->sess.queued : qfalse;

		client->sess.queued = wantsToPlay;
		if ( wantsToPlay && client->sess.afk ) {
			// RWA: asking to play ends /afk
			client->sess.afk = qfalse;
			G_BroadcastServerCommand( -1, va( "print \"%s" S_COLOR_WHITE " is back.\n\"", client->pers.netname ) );
		}
		if ( wantsToPlay && !wasQueued ) {
			client->sess.spectatorTime = 0;
			// RWA: join line (TODO 23)
			G_BroadcastServerCommand( clientNum, va( "cp \"%s" S_COLOR_WHITE " joined the queue.\n\"", client->pers.netname ) );
		} else if ( !wantsToPlay && wasQueued && !client->sess.afk ) {
			// RWA: left the line to watch (TODO 23)
			G_BroadcastServerCommand( clientNum, va( "cp \"%s" S_COLOR_WHITE " spectates.\n\"", client->pers.netname ) );
		}
		if ( client->sess.sessionTeam == TEAM_SPECTATOR ) {
			if ( wantsToPlay ) {
				trap_SendServerCommand( clientNum, va( "cp \"The game is full.\nIn line to play: %i\n\"", G_QueuePosition( client ) ) );
			} else if ( wasQueued ) {
				trap_SendServerCommand( clientNum, "print \"You left the line to play.\n\"" );
			}
			if ( wasQueued != client->sess.queued ) {
				G_WriteClientSessionData( client );
				CalculateRanks();
			}
			if ( wantsToPlay ) {
				return qfalse;	// RWA: stay as you are (no follow release)
			}
		}
	} else {
		client->sess.queued = qfalse;
		// RWA: joining a team straight away also ends /afk
		if ( client->sess.afk ) {
			client->sess.afk = qfalse;
			G_BroadcastServerCommand( -1, va( "print \"%s" S_COLOR_WHITE " is back.\n\"", client->pers.netname ) );
		}
	}

	//
	// decide if we will allow the change
	//
	oldTeam = client->sess.sessionTeam;
	if ( team == oldTeam ) {
		if ( team != TEAM_SPECTATOR )
			return qfalse;

		// do soft release if possible
		if ( ( client->ps.pm_flags & PMF_FOLLOW ) && client->sess.spectatorState == SPECTATOR_FOLLOW ) {
			StopFollowing( ent, qtrue );
			return qfalse;
		}

		// second spectator team request will move player to intermission point
		if ( client->ps.persistant[ PERS_TEAM ] == TEAM_SPECTATOR && !( client->ps.pm_flags & PMF_FOLLOW )
			&& client->sess.spectatorState == SPECTATOR_FREE ) {
			VectorCopy( level.intermission_origin, ent->s.origin );
			VectorCopy( level.intermission_origin, client->ps.origin );
			SetClientViewAngle( ent, level.intermission_angle );
			return qfalse;
		}
	}

	//
	// execute the team change
	//

	// if the player was dead leave the body
	if ( ent->health <= 0 ) {
		CopyToBodyQue( ent );
	}

	// he starts at 'base'
	client->pers.teamState.state = TEAM_BEGIN;

	if ( oldTeam != TEAM_SPECTATOR ) {
		
		// revert any casted votes
		if ( oldTeam != team )
			G_RevertVote( ent->client );

		// Kill him (makes sure he loses flags, etc)
		ent->flags &= ~FL_GODMODE;
		ent->client->ps.stats[STAT_HEALTH] = ent->health = 0;
		{
			// RWA: the kill that makes him lose his flag is not a death on
			// the scoreboard: deaths now carry over a team change
			int deaths = client->ps.persistant[PERS_KILLED];

			player_die (ent, ent, ent, 100000, MOD_SUICIDE);
			client->ps.persistant[PERS_KILLED] = deaths;
		}
	}

	// they go to the end of the line for tournements
	if ( team == TEAM_SPECTATOR ) {
		client->sess.spectatorTime = 0;
	}

	// RWA: a joining human over g_maxTeamPlayers / g_maxPlayers: kick a bot to make room
	if ( team != oldTeam && !( ent->r.svFlags & SVF_BOT ) ) {
		RWA_MakeRoomForHuman( clientNum, team );
	}

	client->sess.sessionTeam = team;
	client->pers.ready = qfalse;	// RWA: a team change clears ready-up
	client->sess.spectatorState = specState;
	client->sess.spectatorClient = specClient;

	checkTeamLeader = client->sess.teamLeader;
	client->sess.teamLeader = qfalse;

	if ( team == TEAM_RED || team == TEAM_BLUE ) {
		teamLeader = TeamLeader( team );
		// if there is no team leader or the team leader is a bot and this client is not a bot
		if ( teamLeader == -1 || ( !(g_entities[clientNum].r.svFlags & SVF_BOT) && (g_entities[teamLeader].r.svFlags & SVF_BOT) ) ) {
			SetLeader( team, clientNum );
		}
	}

	// make sure there is a team leader on the team the player came from
	if ( oldTeam == TEAM_RED || oldTeam == TEAM_BLUE ) {
		if ( checkTeamLeader ) {
			CheckTeamLeader( oldTeam );
		}
	}

	G_WriteClientSessionData( client );

	BroadcastTeamChange( client, oldTeam );

	// get and distribute relevent paramters
	ClientUserinfoChanged( clientNum );

	ClientBegin( clientNum );

	return qtrue;
}


/*
=================
StopFollowing

If the client being followed leaves the game, or you just want to drop
to free floating spectator mode
=================
*/
void StopFollowing( gentity_t *ent, qboolean release ) {
	gclient_t *client;

	if ( ent->r.svFlags & SVF_BOT || !ent->inuse )
		return;

	client = ent->client;

	if ( client->rwaEliminated ) {	// RWA: stay on team as free-roaming round spectator
		// RWA: QL rule: only free-float once the whole team is out
		if ( G_RoundLockedToFollow( ent ) ) {
			if ( client->sess.spectatorState != SPECTATOR_FOLLOW
				|| !G_RoundIsAlive( client->sess.spectatorClient ) ) {
				G_RoundPickFollowTarget( ent );
			}
			return;
		}
		client->sess.spectatorState = SPECTATOR_FREE;
		client->sess.spectatorClient = -1;
		return;
	}

	client->ps.persistant[ PERS_TEAM ] = TEAM_SPECTATOR;	
	client->sess.sessionTeam = TEAM_SPECTATOR;	
	if ( release ) {
		client->ps.stats[STAT_HEALTH] = ent->health = 1;
		memset( client->ps.powerups, 0, sizeof ( client->ps.powerups ) );
	}
	SetClientViewAngle( ent, client->ps.viewangles );

	client->sess.spectatorState = SPECTATOR_FREE;
	client->ps.pm_flags &= ~PMF_FOLLOW;
	//ent->r.svFlags &= ~SVF_BOT;

	client->ps.clientNum = ent - g_entities;
}


/*
=================
Cmd_DropFlag_f

RWA: QL "dropflag" (bind a key to it). 1-Flag CTF only: the carried neutral
flag is placed 64 units ahead (QL g_throwFlagVelocity 0), if the path is
clear, and returns after 10 seconds unless picked up.
=================
*/
static void Cmd_DropFlag_f( gentity_t *ent ) {
	playerState_t	*ps;
	vec3_t	angles = { 0, 0, 0 }, forward, origin, mins, maxs;
	trace_t	trace;
	gentity_t	*drop;
	gitem_t	*item;
	int		i;

	if ( !ent->client || ent->client->pers.connected != CON_CONNECTED ) {
		return;
	}
	if ( g_gametype.integer != GT_1FCTF ) {
		trap_SendServerCommand( ent - g_entities, "print \"DropFlag is not available in non-flag gametypes.\n\"" );
		return;
	}
	ps = &ent->client->ps;
	if ( ps->pm_type == PM_SPECTATOR || ent->health <= 0 || !ps->powerups[PW_NEUTRALFLAG] ) {
		return;
	}
	item = BG_FindItemForPowerup( PW_NEUTRALFLAG );
	if ( !item ) {
		return;
	}
	VectorSet( mins, -ITEM_RADIUS, -ITEM_RADIUS, -ITEM_RADIUS );
	VectorSet( maxs, ITEM_RADIUS, ITEM_RADIUS, 35 );
	angles[YAW] = ps->viewangles[YAW];
	AngleVectors( angles, forward, NULL, NULL );
	for ( i = 0; i < 3; i++ ) {
		origin[i] = ps->origin[i] + forward[i] * 64.0f;
	}
	trap_Trace( &trace, ps->origin, mins, maxs, origin, ENTITYNUM_NONE, CONTENTS_SOLID );
	if ( trace.fraction != 1.0f ) {
		return;
	}
	drop = LaunchItem( item, origin, vec3_origin );
	drop->nextthink = level.time + 10000;
	drop->s.clientNum = ent->s.clientNum;
	drop->s.time = level.time;
	drop->physicsObject = qtrue;
	drop->physicsBounce = 0.25f;
	drop->target_ent = ent;
	ps->powerups[PW_NEUTRALFLAG] = 0;
}

/*
=================
Cmd_Team_f
=================
*/
static void Cmd_Team_f( gentity_t *ent ) {
	char		s[MAX_TOKEN_CHARS];

	if ( trap_Argc() != 2 ) {
		switch ( ent->client->sess.sessionTeam ) {
		case TEAM_BLUE:
			trap_SendServerCommand( ent-g_entities, "print \"Blue team\n\"" );
			break;
		case TEAM_RED:
			trap_SendServerCommand( ent-g_entities, "print \"Red team\n\"" );
			break;
		case TEAM_FREE:
			trap_SendServerCommand( ent-g_entities, "print \"Free team\n\"" );
			break;
		case TEAM_SPECTATOR:
			trap_SendServerCommand( ent-g_entities, "print \"Spectator team\n\"" );
			break;
		default:
			break;
		}
		return;
	}

	if ( ent->client->switchTeamTime > level.time ) {
		trap_SendServerCommand( ent-g_entities, "print \"May not switch teams more than once per 5 seconds.\n\"" );
		return;
	}

	// if they are playing a tournement game, count as a loss
	if ( (g_gametype.integer == GT_TOURNAMENT )
		&& ent->client->sess.sessionTeam == TEAM_FREE ) {
		ent->client->sess.losses++;
	}

	trap_Argv( 1, s, sizeof( s ) );

	if ( SetTeam( ent, s ) ) {
		ent->client->switchTeamTime = level.time + 5000;
	}
}


/*
=================
Cmd_Follow_f
=================
*/
static void Cmd_Follow_f( gentity_t *ent ) {
	int		i;
	char	arg[MAX_TOKEN_CHARS];

	if ( trap_Argc() != 2 ) {
		// RWA: eliminated round players never free-float while a teammate lives
		if ( ent->client->rwaEliminated && G_RoundLockedToFollow( ent ) ) {
			if ( ent->client->sess.spectatorState != SPECTATOR_FOLLOW ) {
				G_RoundPickFollowTarget( ent );
			}
			return;
		}
		if ( ent->client->sess.spectatorState == SPECTATOR_FOLLOW ) {
			StopFollowing( ent, qtrue );
		}
		return;
	}

	trap_Argv( 1, arg, sizeof( arg ) );
	i = ClientNumberFromString( ent, arg );
	if ( i == -1 ) {
		return;
	}

	// can't follow self
	if ( &level.clients[ i ] == ent->client ) {
		return;
	}

	// can't follow another spectator
	if ( level.clients[ i ].sess.sessionTeam == TEAM_SPECTATOR ) {
		return;
	}

	// if they are playing a tournement game, count as a loss
	if ( (g_gametype.integer == GT_TOURNAMENT )
		&& ent->client->sess.sessionTeam == TEAM_FREE ) {
		ent->client->sess.losses++;
	}

	// RWA: an eliminated round player stays on their team and may only
	// follow a living teammate
	if ( ent->client->rwaEliminated && ent->client->sess.sessionTeam != TEAM_SPECTATOR ) {
		if ( G_RoundLockedToFollow( ent ) ) {
			if ( !G_RoundIsAlive( i ) ) {
				return;
			}
			if ( g_gametype.integer >= GT_TEAM &&
				level.clients[ i ].sess.sessionTeam != ent->client->sess.sessionTeam ) {
				return;
			}
		}
	} else
	// first set them to spectator
	if ( ent->client->sess.sessionTeam != TEAM_SPECTATOR ) {
		SetTeam( ent, "spectator" );
	}

	ent->client->sess.spectatorState = SPECTATOR_FOLLOW;
	ent->client->sess.spectatorClient = i;
	if ( G_Mode()->multitourney ) {	// RWA: switch to followed player's arena
		ent->client->sess.rwaGameId = level.clients[i].sess.rwaGameId;
		G_MT_UpdateGames();
	}
}


/*
=================
Cmd_FollowCycle_f
=================
*/
void Cmd_FollowCycle_f( gentity_t *ent, int dir ) {
	int		clientnum;
	int		original;
	gclient_t	*client;

	// if they are playing a tournement game, count as a loss
	if ( (g_gametype.integer == GT_TOURNAMENT )
		&& ent->client->sess.sessionTeam == TEAM_FREE ) {
		ent->client->sess.losses++;
	}

	client = ent->client;

	// first set them to spectator
	if ( client->sess.spectatorState == SPECTATOR_NOT ) {
		SetTeam( ent, "spectator" );
	}

	if ( dir != 1 && dir != -1 ) {
		G_Error( "Cmd_FollowCycle_f: bad dir %i", dir );
	}

	clientnum = client->sess.spectatorClient;
	original = clientnum;
	// RWA: spectatorClient is -1 for a free spectator (including an eliminated
	// round player with no living teammate). The scan only visits 0..maxclients-1,
	// so if nobody can be followed the loop never reaches -1 and never ends.
	if ( original < 0 || original >= level.maxclients ) {
		original = 0;
		clientnum = 0;
	}
	do {
		clientnum += dir;
		if ( clientnum >= level.maxclients ) {
			clientnum = 0;
		}
		if ( clientnum < 0 ) {
			clientnum = level.maxclients - 1;
		}

		// can only follow connected clients
		if ( level.clients[ clientnum ].pers.connected != CON_CONNECTED ) {
			continue;
		}

		// can't follow another spectator
		if ( level.clients[ clientnum ].sess.sessionTeam == TEAM_SPECTATOR ) {
			continue;
		}
		// RWA: eliminated round players only follow living teammates (or living duelist)
		if ( ent->client->rwaEliminated ) {
			if ( !G_RoundIsAlive( clientnum ) ) {
				continue;
			}
			if ( g_gametype.integer >= GT_TEAM &&
				level.clients[ clientnum ].sess.sessionTeam != ent->client->sess.sessionTeam ) {
				continue;
			}
		}

		// this is good, we can use it
		ent->client->sess.spectatorClient = clientnum;
		ent->client->sess.spectatorState = SPECTATOR_FOLLOW;
		if ( G_Mode()->multitourney ) {	// RWA: switch to followed player's arena
			ent->client->sess.rwaGameId = level.clients[clientnum].sess.rwaGameId;
			G_MT_UpdateGames();
		}
		return;
	} while ( clientnum != original );

	// leave it where it was
}


/*
==================
G_Say
==================
*/
static void G_SayTo( gentity_t *ent, gentity_t *other, int mode, int color, const char *name, const char *message ) {
	if (!other) {
		return;
	}
	if (!other->inuse) {
		return;
	}
	if (!other->client) {
		return;
	}
	if ( other->client->pers.connected != CON_CONNECTED ) {
		return;
	}
	if ( mode == SAY_TEAM  && !OnSameTeam(ent, other) ) {
		return;
	}
	// no chatting to players in tournements
	if ( (g_gametype.integer == GT_TOURNAMENT )
		&& other->client->sess.sessionTeam == TEAM_FREE
		&& ent->client->sess.sessionTeam != TEAM_FREE ) {
		return;
	}

	trap_SendServerCommand( other-g_entities, va( "%s \"%s%c%c%s\" %i", mode == SAY_TEAM ? "tchat" : "chat", 
		name, Q_COLOR_ESCAPE, color, message, ent - g_entities ) );
}

#define EC		"\x19"

static void G_Say( gentity_t *ent, gentity_t *target, int mode, const char *chatText ) {
	int			j;
	gentity_t	*other;
	int			color;
	char		name[64 + 64 + 12]; // name + location + formatting
	// don't let text be too long for malicious reasons
	char		text[MAX_SAY_TEXT];
	char		location[64];

	// RWA: block chat from muted players (!mute)
	if ( ent && ent->client && ent->client->pers.muted ) {
		trap_SendServerCommand( (int)( ent - g_entities ), "print \"^1You are muted.\n\"" );
		return;
	}

	if ( g_gametype.integer < GT_TEAM && mode == SAY_TEAM ) {
		mode = SAY_ALL;
	}

	switch ( mode ) {
	default:
	case SAY_ALL:
		G_LogPrintf( "say: %s" S_COLOR_WHITE ": " S_COLOR_GREEN "%s\n", ent->client->pers.netname, chatText );
		Com_sprintf (name, sizeof(name), "%s%c%c"EC": ", ent->client->pers.netname, Q_COLOR_ESCAPE, COLOR_WHITE );
		color = COLOR_GREEN;
		break;
	case SAY_TEAM:
		G_LogPrintf( "sayteam: %s" S_COLOR_WHITE ": " S_COLOR_CYAN "%s\n", ent->client->pers.netname, chatText );
		if (Team_GetLocationMsg(ent, location, sizeof(location)))
			Com_sprintf (name, sizeof(name), EC"(%s%c%c"EC") (%s)"EC": ", 
				ent->client->pers.netname, Q_COLOR_ESCAPE, COLOR_WHITE, location);
		else
			Com_sprintf (name, sizeof(name), EC"(%s%c%c"EC")"EC": ", 
				ent->client->pers.netname, Q_COLOR_ESCAPE, COLOR_WHITE );
		color = COLOR_CYAN;
		break;
	case SAY_TELL:
		if (target && target->inuse && target->client && g_gametype.integer >= GT_TEAM &&
			target->client->sess.sessionTeam == ent->client->sess.sessionTeam &&
			Team_GetLocationMsg(ent, location, sizeof(location)))
			Com_sprintf (name, sizeof(name), EC"[%s%c%c"EC"] (%s)"EC": ", ent->client->pers.netname, Q_COLOR_ESCAPE, COLOR_WHITE, location );
		else
			Com_sprintf (name, sizeof(name), EC"[%s%c%c"EC"]"EC": ", ent->client->pers.netname, Q_COLOR_ESCAPE, COLOR_WHITE );
		color = COLOR_MAGENTA;
		break;
	}

	Q_strncpyz( text, chatText, sizeof(text) );

	if ( target ) {
		G_SayTo( ent, target, mode, color, name, text );
		return;
	}

	// echo the text to the console
	if ( g_dedicated.integer ) {
		G_Printf( "%s%c%c%s\n", name, Q_COLOR_ESCAPE, color, text);
	}

	// send it to all the apropriate clients
	for (j = 0; j < level.maxclients; j++) {
		other = &g_entities[j];
		G_SayTo( ent, other, mode, color, name, text );
	}
}


/*
==================
Cmd_Say_f
==================
*/
static void Cmd_Say_f( gentity_t *ent, int mode, qboolean arg0 ) {
	char		*p;

	if ( trap_Argc () < 2 && !arg0 ) {
		return;
	}

	if (arg0)
	{
		p = ConcatArgs( 0 );
	}
	else
	{
		p = ConcatArgs( 1 );
	}

	// RWA: hidden ! admin commands in chat (only if first word after ! is a real command)
	if ( G_Admin_TryCommand( ent, p ) ) {
		return;
	}

	G_Say( ent, NULL, mode, p );
}


/*
==================
Cmd_Tell_f
==================
*/
static void Cmd_Tell_f( gentity_t *ent ) {
	int			targetNum;
	gentity_t	*target;
	char		*p;
	char		arg[MAX_TOKEN_CHARS];

	if ( trap_Argc () < 2 ) {
		return;
	}

	trap_Argv( 1, arg, sizeof( arg ) );
	targetNum = atoi( arg );
	if ( (unsigned)targetNum >= (unsigned)level.maxclients ) {
		return;
	}

	target = &g_entities[targetNum];
	if ( !target->inuse || !target->client ) {
		return;
	}

	p = ConcatArgs( 2 );

	G_LogPrintf( "tell: %s" S_COLOR_WHITE " to %s" S_COLOR_WHITE ": " S_COLOR_MAGENTA "%s\n", ent->client->pers.netname, target->client->pers.netname, p );
	G_Say( ent, target, SAY_TELL, p );
	// don't tell to the player self if it was already directed to this player
	// also don't send the chat back to a bot
	if ( ent != target && !(ent->r.svFlags & SVF_BOT)) {
		G_Say( ent, ent, SAY_TELL, p );
	}
}



static char	*gc_orders[] = {
	"hold your position",
	"hold this position",
	"come here",
	"cover me",
	"guard location",
	"search and destroy",
	"report"
};

void Cmd_GameCommand_f( gentity_t *ent ) {
	int		player;
	int		order;
	char	str[MAX_TOKEN_CHARS];

	trap_Argv( 1, str, sizeof( str ) );
	player = atoi( str );
	trap_Argv( 2, str, sizeof( str ) );
	order = atoi( str );

	if ( (unsigned)player >= MAX_CLIENTS ) {
		return;
	}
	if ( (unsigned) order > ARRAY_LEN( gc_orders ) ) {
		return;
	}
	G_Say( ent, &g_entities[player], SAY_TELL, gc_orders[order] );
	G_Say( ent, ent, SAY_TELL, gc_orders[order] );
}



/*
==================
Cmd_Players_f

RWA: list client number, team letter and name. No addresses.
Team letters: f free, r red, b blue, s spectator.
==================
*/
static void Cmd_Players_f( gentity_t *ent ) {
	int i, j, len, maxName;
	gclient_t *cl;
	char team;
	const char *teamColor;
	char name[MAX_NETNAME];
	char line[MAX_STRING_CHARS];
	char pad[MAX_NETNAME];

	maxName = 4;	// strlen( "name" )
	for ( i = 0; i < level.maxclients; i++ ) {
		cl = &level.clients[i];
		if ( cl->pers.connected != CON_CONNECTED ) {
			continue;
		}
		len = Q_PrintStrlen( cl->pers.netname );
		if ( len > maxName ) {
			maxName = len;
		}
	}

	trap_SendServerCommand( ent - g_entities, "print \"cl team name\n\"" );
	Q_strncpyz( line, "-- ---- ", sizeof( line ) );
	for ( j = 0; j < maxName; j++ ) {
		Q_strcat( line, sizeof( line ), "-" );
	}
	Q_strcat( line, sizeof( line ), "\n" );
	trap_SendServerCommand( ent - g_entities, va( "print \"%s\"", line ) );

	for ( i = 0; i < level.maxclients; i++ ) {
		cl = &level.clients[i];
		if ( cl->pers.connected != CON_CONNECTED ) {
			continue;
		}
		switch ( cl->sess.sessionTeam ) {
		case TEAM_RED:
			team = 'r';
			teamColor = S_COLOR_RED;	// RWA
			break;
		case TEAM_BLUE:
			team = 'b';
			teamColor = S_COLOR_BLUE;	// RWA
			break;
		case TEAM_SPECTATOR:
			team = 's';
			teamColor = S_COLOR_YELLOW;	// RWA
			break;
		default:
			team = 'f';
			teamColor = S_COLOR_GREEN;	// RWA
			break;
		}
		Q_strncpyz( name, cl->pers.netname, sizeof( name ) );
		for ( j = 0; name[j]; j++ ) {
			if ( name[j] == '"' || name[j] == '%' || name[j] == '\\' ) {
				name[j] = '.';
			}
		}
		len = maxName - Q_PrintStrlen( name );
		if ( len < 0 ) {
			len = 0;
		}
		if ( len >= (int)sizeof( pad ) ) {
			len = (int)sizeof( pad ) - 1;
		}
		for ( j = 0; j < len; j++ ) {
			pad[j] = ' ';
		}
		pad[len] = '\0';
		// RWA: white client number, team letter in team color, name keeps the player's colors
		Com_sprintf( line, sizeof( line ), S_COLOR_WHITE "%2i %s%c    " S_COLOR_WHITE "%s%s\n", i, teamColor, team, name, pad );
		trap_SendServerCommand( ent - g_entities, va( "print \"%s\"", line ) );
	}
}

/*
==================
Cmd_Where_f
==================
*/
void Cmd_Where_f( gentity_t *ent ) {
	trap_SendServerCommand( ent-g_entities, va("print \"%s\n\"", vtos( ent->s.origin ) ) );
}

static const char *voteCommands[] = {
	"map_restart",
	"map",
	"nextmap",	// RWA: callvote nextmap (no line); "rotate [line]" is admin/rcon only
	"kick",
	"clientkick",
	"mode", // RWA: replaces the g_gametype vote
	/* RWA: g_unlagged is not votable (MP+ includes it here) */
	"timelimit",
	"fraglimit",
	"capturelimit",
	"roundlimit",	// RWA: round-based modes
	"abort",	// RWA: back to warmup, match only, only if server_availableVotes lists it
	"spectate",	// RWA: move a player to spectator
	"spec"		// RWA: alias of spectate
};


// RWA: is this /callvote type in server_availableVotes? "*" means every type.
static qboolean G_VoteTypeAllowed( const char *type ) {
	trap_Cvar_Update( &g_serverAvailableVotes );
	return BG_ModeListHas( g_serverAvailableVotes.string, type );
}

// RWA: fraglimit, roundlimit and capturelimit only belong in the list when
// the running mode scores with that limit. Round modes use roundlimit,
// CTF modes use capturelimit, and the other modes (FFA, TDM, duel) use fraglimit.
static qboolean G_VoteLimitFitsMode( const char *type ) {
	const bg_mode_t *m = G_Mode();

	if ( !Q_stricmp( type, "roundlimit" ) ) {
		return m->roundBased ? qtrue : qfalse;
	}
	if ( !Q_stricmp( type, "capturelimit" ) ) {
		return ( !m->roundBased && m->gametype >= GT_CTF ) ? qtrue : qfalse;
	}
	if ( !Q_stricmp( type, "fraglimit" ) ) {
		return ( !m->roundBased && m->gametype < GT_CTF ) ? qtrue : qfalse;
	}
	return qtrue;
}

// RWA: print allowed vote types in CPMA-style columns.
// Heading: Available ^3callvote^7 commands are:
// Underline: yellow dashes the same length as that heading.
// Names: cyan, 17 characters per column, four columns, alphabetical.
static void G_SendVoteCommandList( int clientNum, const char *heading ) {
	static const char *listed[] = {
		"abort",
		"capturelimit",
		"clientkick",
		"fraglimit",
		"kick",
		"map",
		"map_restart",
		"mode",
		"nextmap",
		"roundlimit",
		"spectate",
		"timelimit"
	};
	char		body[MAX_STRING_CHARS];
	char		cell[32];
	char		prefix[MAX_STRING_CHARS];
	char		*cut;
	int			i, col, count;

	Q_strncpyz( prefix, heading, sizeof( prefix ) );
	cut = strstr( prefix, "Vote commands are:" );
	if ( cut ) {
		*cut = '\0';
	}

	body[0] = '\0';
	col = 0;
	count = 0;
	for ( i = 0; i < (int)ARRAY_LEN( listed ); i++ ) {
		if ( !G_VoteTypeAllowed( listed[i] ) || !G_VoteLimitFitsMode( listed[i] ) ) {
			continue;
		}
		Com_sprintf( cell, sizeof( cell ), "%-17s", listed[i] );
		Q_strcat( body, sizeof( body ), cell );
		count++;
		col++;
		if ( col == 4 ) {
			Q_strcat( body, sizeof( body ), "\n" );
			col = 0;
		}
	}
	if ( col != 0 ) {
		Q_strcat( body, sizeof( body ), "\n" );
	}

	if ( !count ) {
		trap_SendServerCommand( clientNum, va( "print \"%sAvailable " S_COLOR_YELLOW "callvote" S_COLOR_WHITE " commands are:\n" S_COLOR_YELLOW "--------------------------------\n" S_COLOR_WHITE "none.\n\"", prefix ) );
		return;
	}
	trap_SendServerCommand( clientNum, va( "print \"%sAvailable " S_COLOR_YELLOW "callvote" S_COLOR_WHITE " commands are:\n" S_COLOR_YELLOW "--------------------------------\n" S_COLOR_CYAN "%s" S_COLOR_WHITE "\"", prefix, body ) );
}

/*
==================
G_CheckAvailableVotes

RWA: one-time (until the cvar string changes) warning for names in
server_availableVotes that are not a real /callvote type. "*" is allowed.
Unknown names are ignored.
==================
*/
void G_CheckAvailableVotes( void ) {
	static char	warned[MAX_CVAR_VALUE_STRING];
	const char	*list;
	char		tok[32];
	int			n, i;
	qboolean	known;

	trap_Cvar_Update( &g_serverAvailableVotes );
	list = g_serverAvailableVotes.string;
	if ( !Q_stricmp( warned, list ) ) {
		return;
	}
	Q_strncpyz( warned, list, sizeof( warned ) );

	while ( *list ) {
		while ( *list == ' ' || *list == ',' || *list == '\t' ) {
			list++;
		}
		n = 0;
		while ( *list && *list != ' ' && *list != ',' && *list != '\t' ) {
			if ( n < (int)sizeof( tok ) - 1 ) {
				tok[n++] = *list;
			}
			list++;
		}
		tok[n] = '\0';
		// RWA: old configs list the retired ruleset vote; ignore it silently
		if ( !n || !Q_stricmp( tok, "*" ) || !Q_stricmp( tok, "ruleset" ) ) {
			continue;
		}
		known = qfalse;
		for ( i = 0; i < (int)ARRAY_LEN( voteCommands ); i++ ) {
			if ( !Q_stricmp( tok, voteCommands[i] ) ) {
				known = qtrue;
				break;
			}
		}
		if ( !known ) {
			G_Printf( S_COLOR_YELLOW "server_availableVotes: unknown vote type \"%s\" ignored.\n", tok );
		}
	}
}



/*
==================
ValidVoteCommand

Input string can be modified by overwriting gametype number instead of text value, for example
==================
*/
static qboolean ValidVoteCommand( int clientNum, char *command ) 
{
	char buf[ MAX_CVAR_VALUE_STRING ];
	char *base;
	char *s;
	int	i;
	qboolean tooLong; // RWA: first word did not fit buf

	if ( strchr( command, ';' ) || strchr( command, '\n' ) || strchr( command, '\r' ) )
	{
		trap_SendServerCommand( clientNum, "print \"Invalid vote command.\n\"" );
		return qfalse;
	}

	base = command;
	
	s = buf; // extract command name
	tooLong = qfalse;
	while ( *command != '\0' && *command != ' ' ) {
		// RWA: bounded copy (was unbounded: a long first word overflowed buf on the QVM stack);
		// RWA: a word that does not fit cannot be a vote command, so it takes the normal invalid path
		if ( s - buf >= (int)sizeof( buf ) - 1 ) {
			tooLong = qtrue;
			break;
		}
		*s = *command; s++; command++;
	}
	*s = '\0';
	// point cmd on first argument
	while ( *command == ' ' || *command == '\t' )
		command++;

	// RWA: map entities are fixed per mode
	if ( !Q_stricmp( buf, "ruleset" ) ) {
		trap_SendServerCommand( clientNum, "print \"Ruleset voting is removed. Map entities are fixed per mode.\n\"" );
		return qfalse;
	}

	for ( i = 0; i < ARRAY_LEN( voteCommands ); i++ ) {
		if ( !tooLong && !Q_stricmp( buf, voteCommands[i] ) ) { // RWA: tooLong never matches
			break;
		}
	}

	if ( i == ARRAY_LEN( voteCommands ) ) {
		// RWA: help lists only types allowed by server_availableVotes
		G_SendVoteCommandList( clientNum, "Invalid vote command.\nVote commands are: \n" );
		return qfalse;
	}

	// RWA: spec is an alias of spectate
	if ( !Q_stricmp( buf, "spec" ) ) {
		Q_strncpyz( buf, "spectate", sizeof( buf ) );
	}

	// RWA: a known type can still be turned off by server_availableVotes
	if ( !G_VoteTypeAllowed( buf ) ) {
		G_SendVoteCommandList( clientNum,
			va( "Vote %s is not allowed on this server.\nVote commands are: \n", buf ) );
		return qfalse;
	}

	// RWA: a score limit vote only applies when this mode scores with it
	if ( !G_VoteLimitFitsMode( buf ) ) {
		G_SendVoteCommandList( clientNum,
			va( "Vote %s is not used by this mode.\nVote commands are: \n", buf ) );
		return qfalse;
	}

	// RWA: vote-kick permission rules (TODO 21)
	if ( Q_stricmp( buf, "kick" ) == 0 || Q_stricmp( buf, "clientkick" ) == 0 ) {
		if ( !G_Admin_CheckVoteKick( clientNum, buf, command ) ) {
			return qfalse;
		}
	}

	// RWA: callvote mode <name> [map]; passed votes apply immediately (applymode)
	if ( Q_stricmp( buf, "mode" ) == 0 ) {
		const bg_mode_t *m;
		char list[MAX_STRING_CHARS];
		char modeName[32];
		char mapName[MAX_QPATH];
		const char *p;
		int n;

		p = command;
		n = 0;
		while ( *p && *p != ' ' && *p != '\t' && n < (int)sizeof( modeName ) - 1 ) {
			modeName[n++] = *p++;
		}
		modeName[n] = 0;
		while ( *p == ' ' || *p == '\t' ) {
			p++;
		}
		n = 0;
		while ( *p && *p != ' ' && *p != '\t' && n < (int)sizeof( mapName ) - 1 ) {
			mapName[n++] = *p++;
		}
		mapName[n] = 0;
		while ( *p == ' ' || *p == '\t' ) {
			p++;
		}
		if ( *p ) {
			trap_SendServerCommand( clientNum, "print \"Usage: callvote mode <name> [map]\n\"" );
			return qfalse;
		}

		m = BG_ModeForName( modeName );
		if ( m && !m->available ) {
			trap_SendServerCommand( clientNum, va( "print \"Mode %s is not available yet.\n\"", m->name ) );
			return qfalse;
		}
		if ( m && !BG_ModeListHas( g_serverAvailModes.string, m->name ) ) {
			trap_SendServerCommand( clientNum, va( "print \"Mode %s is not allowed on this server.\n\"", m->name ) );
			return qfalse;
		}
		if ( !m ) {
			G_ModeList( list, sizeof( list ), qtrue );
			if ( modeName[0] ) {
				trap_SendServerCommand( clientNum, va( "print \"Unknown mode: %s\n\"", modeName ) );
			}
			trap_SendServerCommand( clientNum, va( "print \"Usage: callvote mode <name> [map]\nModes: %s\n\"",
				list[0] ? list : "none" ) );
			return qfalse;
		}
		if ( mapName[0] ) {
			if ( !RWA_ValidMapName( mapName ) ) {
				// RWA: reject ; / spaces / path chars before looking up the bsp
				trap_SendServerCommand( clientNum, "print \"Invalid map name.\n\"" );
				return qfalse;
			}
			if ( !G_MapExist( mapName ) ) {
				trap_SendServerCommand( clientNum, va( "print \"No such map on server: %s.\n\"", mapName ) );
				return qfalse;
			}
			if ( !G_MapFitsMode( mapName, m ) ) {
				trap_SendServerCommand( clientNum, va( "print \"Map %s is not valid for mode %s.\n\"",
					mapName, m->name ) );
				return qfalse;
			}
			BG_sprintf( base, "applymode %s %s", m->name, mapName );
		} else {
			BG_sprintf( base, "applymode %s", m->name );
		}
		return qtrue;
	}

	// RWA: callvote spectate <player> (alias spec). Moves that player to spectator.
	if ( Q_stricmp( buf, "spectate" ) == 0 ) {
		char	who[MAX_STRING_CHARS];
		int		id;
		int		n;

		Q_strncpyz( who, command, sizeof( who ) );
		n = strlen( who );
		while ( n > 0 && ( who[n - 1] == ' ' || who[n - 1] == '\t' ) ) {
			who[--n] = '\0';
		}
		if ( !who[0] ) {
			trap_SendServerCommand( clientNum, "print \"Usage: callvote spectate <player>\n\"" );
			return qfalse;
		}
		id = ClientNumberFromString( &g_entities[clientNum], who );
		if ( id < 0 ) {
			return qfalse;
		}
		if ( level.clients[id].sess.sessionTeam == TEAM_SPECTATOR ) {
			trap_SendServerCommand( clientNum, "print \"That player is already a spectator.\n\"" );
			return qfalse;
		}
		BG_sprintf( base, "spectate %i", id );
		return qtrue;
	}

	// RWA: callvote abort. Only during a match (abort returns to warmup) and
	// only when server_availableVotes lists abort (checked above). A passed
	// vote runs the admin "abort" command.
	if ( Q_stricmp( buf, "abort" ) == 0 ) {
		if ( *command ) {
			trap_SendServerCommand( clientNum, "print \"Usage: callvote abort\n\"" );
			return qfalse;
		}
		if ( level.warmupTime || level.intermissiontime ) {
			trap_SendServerCommand( clientNum, "print \"Abort can only be voted during a match.\n\"" );
			return qfalse;
		}
		return qtrue;
	}

	// RWA: callvote map <name> [mode]
	if ( Q_stricmp( buf, "map" ) == 0 ) {
		const bg_mode_t *m;
		char mapName[MAX_QPATH];
		char modeName[32];
		const char *p;
		int n;

		p = command;
		n = 0;
		while ( *p && *p != ' ' && *p != '\t' && n < (int)sizeof( mapName ) - 1 ) {
			mapName[n++] = *p++;
		}
		mapName[n] = 0;
		while ( *p == ' ' || *p == '\t' ) {
			p++;
		}
		n = 0;
		while ( *p && *p != ' ' && *p != '\t' && n < (int)sizeof( modeName ) - 1 ) {
			modeName[n++] = *p++;
		}
		modeName[n] = 0;
		while ( *p == ' ' || *p == '\t' ) {
			p++;
		}
		if ( *p || !mapName[0] ) {
			trap_SendServerCommand( clientNum, "print \"Usage: callvote map <mapname> [mode]\n\"" );
			return qfalse;
		}
		if ( !RWA_ValidMapName( mapName ) ) {
			// RWA: reject ; / spaces / path chars before looking up the bsp
			trap_SendServerCommand( clientNum, "print \"Invalid map name.\n\"" );
			return qfalse;
		}
		if ( !G_MapExist( mapName ) ) {
			trap_SendServerCommand( clientNum, va( "print \"No such map on server: %s.\n\"", mapName ) );
			return qfalse;
		}
		if ( modeName[0] ) {
			m = BG_ModeForName( modeName );
			if ( !m || !m->available ) {
				trap_SendServerCommand( clientNum, va( "print \"Unknown or unavailable mode: %s.\n\"", modeName ) );
				return qfalse;
			}
			if ( !BG_ModeListHas( g_serverAvailModes.string, m->name ) ) {
				trap_SendServerCommand( clientNum, va( "print \"Mode %s is not allowed on this server.\n\"", m->name ) );
				return qfalse;
			}
			if ( !G_MapFitsMode( mapName, m ) ) {
				trap_SendServerCommand( clientNum, va( "print \"Map %s is not valid for mode %s.\n\"",
					mapName, m->name ) );
				return qfalse;
			}
			BG_sprintf( base, "map %s %s", mapName, m->name );
			return qtrue;
		}
		BG_sprintf( base, "map %s", mapName );
		return qtrue;
	}

	// RWA: callvote nextmap replaces the stock vstr-nextmap vote (and the
	// old callvote rotate). No line argument: it always advances to the next
	// pool map. Allowed only when server_rotation is 1 and the pool has a
	// usable line. Extra arguments are ignored (stock callvote nextmap only
	// read the type). The passed vote runs the admin "rotate" command
	// (nextmap is a cvar). rotate [line] stays admin/rcon only.
	if ( Q_stricmp( buf, "nextmap" ) == 0 ) {
		// RWA: callvote nextmap needs a map pool
		if ( !G_RotationPoolActive() ) {
			trap_SendServerCommand( clientNum, "print \"Next map is not available: no map pool on this server.\n\"" );
			return qfalse;
		}
		BG_sprintf( base, "rotate" );
		return qtrue;
	}

	return qtrue;
}



// RWA: a passed spectate vote is stored as "spectate <clientnum>".
// Run it as forceteam, which moves that client to spectator.
void G_MakeSpectateVotesExecute( void ) {
	char src[MAX_CVAR_VALUE_STRING];
	char out[MAX_CVAR_VALUE_STRING];
	char *part;
	char *next;
	char *word;

	Q_strncpyz( src, level.voteString, sizeof( src ) );
	out[0] = '\0';
	part = src;
	while ( part ) {
		next = strchr( part, ';' );
		if ( next ) {
			*next++ = '\0';
		}
		if ( out[0] ) {
			Q_strcat( out, sizeof( out ), ";" );
		}
		word = part;
		while ( *word == ' ' ) {
			word++;
		}
		if ( !Q_stricmpn( word, "spectate ", 9 ) ) {
			Q_strcat( out, sizeof( out ), "forceteam " );
			Q_strcat( out, sizeof( out ), word + 9 );
			Q_strcat( out, sizeof( out ), " spectator" );
		} else {
			Q_strcat( out, sizeof( out ), part );
		}
		part = next;
	}
	if ( strlen( out ) < sizeof( level.voteString ) ) {
		Q_strncpyz( level.voteString, out, sizeof( level.voteString ) );
	}
}

/*
==================
Cmd_CallVote_f
==================
*/
void Cmd_CallVote_f( gentity_t *ent ) {
	int		i, n;
	char	arg[MAX_STRING_TOKENS], *argn[4];
	char	cmd[MAX_STRING_TOKENS], *s;

	if ( !g_allowVote.integer ) {
		trap_SendServerCommand( ent-g_entities, "print \"Voting not allowed here.\n\"" );
		return;
	}

	if ( level.voteTime ) {
		trap_SendServerCommand( ent-g_entities, "print \"A vote is already in progress.\n\"" );
		return;
	}

	// RWA: don't start a callvote over an end-of-match map vote
	if ( level.mapVoteActive ) {
		trap_SendServerCommand( ent-g_entities, "print \"A next-map vote is already in progress.\n\"" );
		return;
	}

	// if there is still a vote to be executed
	if ( level.voteExecuteTime || level.restarted ) {
		trap_SendServerCommand( ent-g_entities, "print \"Previous vote command is waiting execution^1.^7\n\"" );
		return;
	}

	if ( ent->client->pers.voteCount >= MAX_VOTE_COUNT ) {
		trap_SendServerCommand( ent-g_entities, "print \"You have called the maximum number of votes.\n\"" );
		return;
	}
	// RWA: bots never vote
	if ( ent->r.svFlags & SVF_BOT ) {
		return;
	}
	// RWA: spectators may call mid-game votes only with g_allowSpecVote 1 (QL default 0)
	if ( ent->client->sess.sessionTeam == TEAM_SPECTATOR && !g_allowSpecVote.integer ) {
		trap_SendServerCommand( ent-g_entities, "print \"Not allowed to call a vote as spectator.\n\"" );
		return;
	}

	// build command buffer
	arg[ 0 ] = '\0'; s = arg;
	for ( i = 1; i < trap_Argc(); i++ ) {
		if ( arg[ 0 ] )
			s = Q_stradd( s, " " );
		trap_Argv( i, cmd, sizeof( cmd ) );
		s = Q_stradd( s, cmd );
	}

	// split by ';' seperators
	n = Com_Split( arg, argn, ARRAY_LEN( argn ), ';' );
	if ( n == 0 || *argn[0] == '\0' ) {
		// RWA: bare /callvote or /cv lists the votes this server allows, like Q3 and CPMA
		G_SendVoteCommandList( ent - g_entities, "Vote commands are: \n" );
		return;
	}

	// RWA: reset vote-kick tracking before validating
	level.voteKickTarget = -1;
	level.voteKickByAdmin = qfalse;

	// validate all split commands
	for ( i = 0; i < n; i++ ) {
		// make sure it is a valid command to vote on
		if ( !ValidVoteCommand( ent - g_entities, argn[i] ) )
			return;
	}

	// rebuild command buffer
	cmd[0] = '\0';
	for ( s = cmd, i = 0; i < n; i++ ) {
		if ( cmd[0] )
			s = Q_stradd( s, ";" );
		s = Q_stradd( s, argn[ i ] );
	}

	// RWA: cmd is client text, never a format string (%s%n in a kick argument crashed Com_sprintf)
	Com_sprintf( level.voteString, sizeof( level.voteString ), "%s", cmd );
	Com_sprintf( level.voteDisplayString, sizeof( level.voteDisplayString ), "%s", level.voteString );
	G_MakeScoreLimitVotesTemporary();	// RWA: fraglimit/capturelimit/roundlimit/timelimit votes last for this map only
	G_MakeSpectateVotesExecute();	// RWA: passed spectate vote moves the player with forceteam
	// RWA: show the mode's display name on the vote bar (like Q3 1.32 did for g_gametype)
	if ( !strchr( level.voteString, ';' ) &&
		( !Q_strncmp( level.voteString, "mode ", 5 ) || !Q_strncmp( level.voteString, "applymode ", 10 ) ) ) {
		const char *rest;
		char modeName[32];
		char mapName[MAX_QPATH];
		const bg_mode_t *m;
		int n;

		rest = level.voteString;
		if ( !Q_strncmp( rest, "applymode ", 10 ) ) {
			rest += 10;
		} else {
			rest += 5;
		}
		n = 0;
		while ( *rest && *rest != ' ' && n < (int)sizeof( modeName ) - 1 ) {
			modeName[n++] = *rest++;
		}
		modeName[n] = 0;
		while ( *rest == ' ' ) {
			rest++;
		}
		Q_strncpyz( mapName, rest, sizeof( mapName ) );
		m = BG_ModeForName( modeName );
		if ( m ) {
			if ( mapName[0] ) {
				Com_sprintf( level.voteDisplayString, sizeof( level.voteDisplayString ),
					"mode %s (%s)", m->title, mapName );
			} else {
				Com_sprintf( level.voteDisplayString, sizeof( level.voteDisplayString ),
					"mode %s", m->title );
			}
		}
	}
	// RWA: passed nextmap votes execute "rotate", but the vote bar shows nextmap
	if ( !strchr( level.voteString, ';' ) && !Q_strncmp( level.voteString, "rotate", 6 ) &&
		( level.voteString[6] == '\0' || level.voteString[6] == ' ' ) ) {
		Com_sprintf( level.voteDisplayString, sizeof( level.voteDisplayString ),
			"nextmap" );
	}
	trap_SendServerCommand( -1, va( "print \"%s called a vote(%s).\n\"", ent->client->pers.netname, level.voteDisplayString ) );	// RWA: show mode title, not applymode

	// start the voting, the caller automatically votes yes
	level.voteTime = level.time;
	level.voteYes = 1;
	level.voteNo = 0;

	for ( i = 0 ; i < level.maxclients ; i++ ) {
		level.clients[i].ps.eFlags &= ~EF_VOTED;
		level.clients[i].pers.voted = 0;
	}

	ent->client->ps.eFlags |= EF_VOTED;
	ent->client->pers.voted = 1;

	ent->client->pers.voteCount++;

	trap_SetConfigstring( CS_VOTE_TIME, va("%i", level.voteTime ) );
	trap_SetConfigstring( CS_VOTE_STRING, level.voteDisplayString );	
	trap_SetConfigstring( CS_VOTE_YES, va("%i", level.voteYes ) );
	trap_SetConfigstring( CS_VOTE_NO, va("%i", level.voteNo ) );	
}


/*
==================
Cmd_Vote_f
==================
*/
// RWA: mapvote command for the end-of-match vote
static void Cmd_MapVote_f( gentity_t *ent ) {
	char	msg[64];
	int		choice;

	if ( !level.mapVoteActive ) {
		trap_SendServerCommand( ent-g_entities, "print \"No next-map vote in progress.\n\"" );
		return;
	}
	trap_Argv( 1, msg, sizeof( msg ) );
	choice = atoi( msg );
	if ( !G_CastMapVote( ent, choice ) ) {
		trap_SendServerCommand( ent-g_entities,
			va( "print \"Usage: vote 1-%i  (or mapvote 1-%i)\n\"",
				level.mapVoteCount, level.mapVoteCount ) );
	}
}

static void Cmd_Vote_f( gentity_t *ent ) {
	char		msg[64];

	// RWA: during intermission, /vote 1-N picks a ballot map
	if ( !level.voteTime && level.mapVoteActive ) {
		Cmd_MapVote_f( ent );
		return;
	}

	if ( !level.voteTime ) {
		trap_SendServerCommand( ent-g_entities, "print \"No vote in progress.\n\"" );
		return;
	}

	// RWA: bots never vote
	if ( ent->r.svFlags & SVF_BOT ) {
		return;
	}

	if ( ent->client->pers.voted != 0 ) {
		trap_SendServerCommand( ent-g_entities, "print \"Vote already cast.\n\"" );
		return;
	}

	// RWA: spectators may cast mid-game votes only with g_allowSpecVote 1 (QL default 0)
	if ( ent->client->sess.sessionTeam == TEAM_SPECTATOR && !g_allowSpecVote.integer ) {
		trap_SendServerCommand( ent-g_entities, "print \"Not allowed to vote as spectator.\n\"" );
		return;
	}

	trap_SendServerCommand( ent-g_entities, "print \"Vote cast.\n\"" );

	ent->client->ps.eFlags |= EF_VOTED;

	trap_Argv( 1, msg, sizeof( msg ) );

	if ( msg[0] == 'y' || msg[0] == 'Y' || msg[0] == '1' ) {
		level.voteYes++;
		ent->client->pers.voted = 1;
		trap_SetConfigstring( CS_VOTE_YES, va( "%i", level.voteYes ) );
	} else {
		level.voteNo++;
		ent->client->pers.voted = -1;
		trap_SetConfigstring( CS_VOTE_NO, va( "%i", level.voteNo ) );	
	}

	// a majority will be determined in CheckVote, which will also account
	// for players entering or leaving
}


void G_RevertVote( gclient_t *client ) {
	if ( level.voteTime ) {
		if ( client->pers.voted == 1 ) {
			level.voteYes--;
			client->pers.voted = 0;
			client->ps.eFlags &= ~EF_VOTED;
			trap_SetConfigstring( CS_VOTE_YES, va( "%i", level.voteYes ) );
		} else if ( client->pers.voted == -1 ) {
			level.voteNo--;
			client->pers.voted = 0;
			client->ps.eFlags &= ~EF_VOTED;
			trap_SetConfigstring( CS_VOTE_NO, va( "%i", level.voteNo ) );
		}
	}
	if ( client->sess.sessionTeam == TEAM_RED || client->sess.sessionTeam == TEAM_BLUE ) {
		int cs_offset;
		if ( client->sess.sessionTeam == TEAM_RED )
			cs_offset = 0;
		else
			cs_offset = 1;
		if ( client->pers.teamVoted == 1 ) {
			level.teamVoteYes[cs_offset]--;
			client->pers.teamVoted = 0;
			client->ps.eFlags &= ~EF_TEAMVOTED;
			trap_SetConfigstring( CS_TEAMVOTE_YES + cs_offset, va("%i", level.teamVoteYes[cs_offset] ) );
		} else if ( client->pers.teamVoted == -1 ) {
			level.teamVoteNo[cs_offset]--;
			client->pers.teamVoted = 0;
			client->ps.eFlags &= ~EF_TEAMVOTED;
			trap_SetConfigstring( CS_TEAMVOTE_NO + cs_offset, va("%i", level.teamVoteNo[cs_offset] ) );
		}
	}
	// RWA: drop a departing player's end-of-match map vote
	if ( level.mapVoteActive && client ) {
		int num, choice;
		num = client - level.clients;
		if ( num >= 0 && num < MAX_CLIENTS ) {
			choice = level.mapVoteChoice[num];
			if ( choice >= 1 && choice <= level.mapVoteCount ) {
				if ( level.mapVoteTally[choice - 1] > 0 ) {
					level.mapVoteTally[choice - 1]--;
				}
				level.mapVoteChoice[num] = 0;
				G_MapVoteSetCS();
			}
		}
	}
}


/*
==================
Cmd_CallTeamVote_f
==================
*/
static void Cmd_CallTeamVote_f( gentity_t *ent ) {
	int		i, team, cs_offset;
	char	arg1[MAX_STRING_TOKENS];
	char	arg2[MAX_STRING_TOKENS];

	// RWA: bots never vote
	if ( ent->r.svFlags & SVF_BOT ) {
		return;
	}

	team = ent->client->sess.sessionTeam;
	if ( team == TEAM_RED )
		cs_offset = 0;
	else if ( team == TEAM_BLUE )
		cs_offset = 1;
	else
		return;

	if ( !g_allowVote.integer ) {
		trap_SendServerCommand( ent-g_entities, "print \"Voting not allowed here.\n\"" );
		return;
	}

	if ( level.teamVoteTime[cs_offset] ) {
		trap_SendServerCommand( ent-g_entities, "print \"A team vote is already in progress.\n\"" );
		return;
	}
	if ( ent->client->pers.teamVoteCount >= MAX_VOTE_COUNT ) {
		trap_SendServerCommand( ent-g_entities, "print \"You have called the maximum number of team votes.\n\"" );
		return;
	}

	if ( level.voteExecuteTime || level.restarted ) {
		return;
	}

	if ( ent->client->sess.sessionTeam == TEAM_SPECTATOR ) {
		trap_SendServerCommand( ent-g_entities, "print \"Not allowed to call a vote as spectator.\n\"" );
		return;
	}

	// make sure it is a valid command to vote on
	trap_Argv( 1, arg1, sizeof( arg1 ) );
	arg2[0] = '\0';
	for ( i = 2; i < trap_Argc(); i++ ) {
		if (i > 2)
			strcat(arg2, " ");
		trap_Argv( i, &arg2[strlen(arg2)], sizeof( arg2 ) - (int)strlen(arg2) );
	}

	if( strchr( arg1, ';' ) || strchr( arg2, ';' ) || strchr( arg2, '\n' ) || strchr( arg2, '\r' ) ) {
		trap_SendServerCommand( ent-g_entities, "print \"Invalid vote string.\n\"" );
		return;
	}

	if ( !Q_stricmp( arg1, "leader" ) ) {
		char netname[MAX_NETNAME], leader[MAX_NETNAME];

		if ( !arg2[0] ) {
			i = ent->client->ps.clientNum;
		}
		else {
			// numeric values are just slot numbers
			for (i = 0; i < 3; i++) {
				if ( !arg2[i] || arg2[i] < '0' || arg2[i] > '9' )
					break;
			}
			if ( i >= 3 || !arg2[i]) {
				i = atoi( arg2 );
				if ( i < 0 || i >= level.maxclients ) {
					trap_SendServerCommand( ent-g_entities, va("print \"Bad client slot: %i\n\"", i) );
					return;
				}

				if ( !g_entities[i].inuse ) {
					trap_SendServerCommand( ent-g_entities, va("print \"Client %i is not active\n\"", i) );
					return;
				}
			}
			else {
				Q_strncpyz(leader, arg2, sizeof(leader));
				Q_CleanStr(leader);
				for ( i = 0 ; i < level.maxclients ; i++ ) {
					if ( level.clients[i].pers.connected == CON_DISCONNECTED )
						continue;
					if (level.clients[i].sess.sessionTeam != team)
						continue;
					Q_strncpyz(netname, level.clients[i].pers.netname, sizeof(netname));
					Q_CleanStr(netname);
					if ( !Q_stricmp(netname, leader) ) {
						break;
					}
				}
				if ( i >= level.maxclients ) {
					trap_SendServerCommand( ent-g_entities, va("print \"%s is not a valid player on your team.\n\"", arg2) );
					return;
				}
			}
		}
		Com_sprintf(arg2, sizeof(arg2), "%d", i);
	} else {
		trap_SendServerCommand( ent-g_entities, "print \"Invalid vote string.\n\"" );
		trap_SendServerCommand( ent-g_entities, "print \"Team vote commands are: leader <player>.\n\"" );
		return;
	}

	Com_sprintf( level.teamVoteString[cs_offset], sizeof( level.teamVoteString[cs_offset] ), "%s %s", arg1, arg2 );

	for ( i = 0 ; i < level.maxclients ; i++ ) {
		if ( level.clients[i].pers.connected == CON_DISCONNECTED )
			continue;
		if (level.clients[i].sess.sessionTeam == team)
			trap_SendServerCommand( i, va("print \"%s called a team vote.\n\"", ent->client->pers.netname ) );
	}

	// start the voting, the caller automatically votes yes
	level.teamVoteTime[cs_offset] = level.time;
	level.teamVoteYes[cs_offset] = 1;
	level.teamVoteNo[cs_offset] = 0;

	for ( i = 0 ; i < level.maxclients ; i++ ) {
		if ( level.clients[i].sess.sessionTeam == team ) {
			level.clients[i].ps.eFlags &= ~EF_TEAMVOTED;
			level.clients[i].pers.teamVoted = 0;
		}
	}
	ent->client->ps.eFlags |= EF_TEAMVOTED;
	ent->client->pers.teamVoted = 1;

	ent->client->pers.teamVoteCount++;

	trap_SetConfigstring( CS_TEAMVOTE_TIME + cs_offset, va("%i", level.teamVoteTime[cs_offset] ) );
	trap_SetConfigstring( CS_TEAMVOTE_STRING + cs_offset, level.teamVoteString[cs_offset] );
	trap_SetConfigstring( CS_TEAMVOTE_YES + cs_offset, va("%i", level.teamVoteYes[cs_offset] ) );
	trap_SetConfigstring( CS_TEAMVOTE_NO + cs_offset, va("%i", level.teamVoteNo[cs_offset] ) );
}


/*
==================
Cmd_TeamVote_f
==================
*/
static void Cmd_TeamVote_f( gentity_t *ent ) {
	int			team, cs_offset;
	char		msg[64];

	// RWA: bots never vote
	if ( ent->r.svFlags & SVF_BOT ) {
		return;
	}

	team = ent->client->sess.sessionTeam;
	if ( team == TEAM_RED )
		cs_offset = 0;
	else if ( team == TEAM_BLUE )
		cs_offset = 1;
	else
		return;

	if ( !level.teamVoteTime[cs_offset] ) {
		trap_SendServerCommand( ent-g_entities, "print \"No team vote in progress.\n\"" );
		return;
	}
	if ( ent->client->pers.teamVoted != 0 ) {
		trap_SendServerCommand( ent-g_entities, "print \"Team vote already cast.\n\"" );
		return;
	}
	if ( ent->client->sess.sessionTeam == TEAM_SPECTATOR ) {
		trap_SendServerCommand( ent-g_entities, "print \"Not allowed to vote as spectator.\n\"" );
		return;
	}

	trap_SendServerCommand( ent-g_entities, "print \"Team vote cast.\n\"" );

	ent->client->ps.eFlags |= EF_TEAMVOTED;
	ent->client->pers.teamVoteCount++;

	trap_Argv( 1, msg, sizeof( msg ) );

	if ( msg[0] == 'y' || msg[0] == 'Y' || msg[0] == '1' ) {
		level.teamVoteYes[cs_offset]++;
		trap_SetConfigstring( CS_TEAMVOTE_YES + cs_offset, va("%i", level.teamVoteYes[cs_offset] ) );
	} else {
		level.teamVoteNo[cs_offset]++;
		trap_SetConfigstring( CS_TEAMVOTE_NO + cs_offset, va("%i", level.teamVoteNo[cs_offset] ) );	
	}

	// a majority will be determined in TeamCheckVote, which will also account
	// for players entering or leaving
}


/*
=================
Cmd_SetViewpos_f
=================
*/
static void Cmd_SetViewpos_f( gentity_t *ent ) {
	vec3_t		origin, angles;
	char		buffer[MAX_TOKEN_CHARS];
	int			i;

	if ( !g_cheats.integer ) {
		trap_SendServerCommand( ent-g_entities, "print \"Cheats are not enabled on this server.\n\"");
		return;
	}
	if ( trap_Argc() != 5 ) {
		trap_SendServerCommand( ent-g_entities, "print \"usage: setviewpos x y z yaw\n\"");
		return;
	}

	VectorClear( angles );
	for ( i = 0 ; i < 3 ; i++ ) {
		trap_Argv( i + 1, buffer, sizeof( buffer ) );
		origin[i] = atof( buffer );
	}

	trap_Argv( 4, buffer, sizeof( buffer ) );
	angles[YAW] = atof( buffer );

	TeleportPlayer( ent, origin, angles );
}



/*
=================
Cmd_Ready_f

RWA: Quake Live ready-up. /ready and /readyup toggle, /notready clears.
Only during a warmup, and only for players in the game.
=================
*/
static void Cmd_Ready_f( gentity_t *ent, qboolean toggle ) {	// RWA
	gclient_t	*client = ent->client;
	qboolean	ready;

	if ( !G_Mode()->readyUp ) {	// RWA: mode rule (single player has no ready-up)
		trap_SendServerCommand( ent - g_entities, "print \"This game does not use ready-up.\n\"" );
		return;
	}
	if ( !RWA_ReadyPhase() ) {
		trap_SendServerCommand( ent - g_entities, "print \"Ready-up is only used during warmup.\n\"" );
		return;
	}
	if ( client->sess.sessionTeam == TEAM_SPECTATOR ) {
		trap_SendServerCommand( ent - g_entities, "print \"Join the game to ready up.\n\"" );
		return;
	}

	ready = toggle ? !client->pers.ready : qfalse;
	if ( ready == client->pers.ready ) {
		trap_SendServerCommand( ent - g_entities, "print \"You are not ready.\n\"" );
		return;
	}
	client->pers.ready = ready;
	trap_SendServerCommand( ent - g_entities, va( "cp \"You are %s.\n\"", ready ? "ready" : "not ready" ) );
	trap_SendServerCommand( -1, va( "print \"%s" S_COLOR_WHITE " is %s.\n\"",
		client->pers.netname, ready ? "ready" : "not ready" ) );
	G_LogPrintf( "Ready: %i %i: %s\n", (int)( ent - g_entities ), ready, client->pers.netname );
}


/*
=================
Cmd_Stats_f
=================
*/
static void Cmd_Stats_f( gentity_t *ent ) {
/*
	int max, n, i;

	max = trap_AAS_PointReachabilityAreaIndex( NULL );

	n = 0;
	for ( i = 0; i < max; i++ ) {
		if ( ent->client->areabits[i >> 3] & (1 << (i & 7)) )
			n++;
	}

	//trap_SendServerCommand( ent-g_entities, va("print \"visited %d of %d areas\n\"", n, max));
	trap_SendServerCommand( ent-g_entities, va("print \"%d%% level coverage\n\"", n * 100 / max));
*/
}


/*
=================
ClientCommand
=================
*/
void ClientCommand( int clientNum ) {
	gentity_t *ent;
	char	cmd[MAX_TOKEN_CHARS];

	ent = g_entities + clientNum;
	if ( !ent->client )
		return;

	trap_Argv( 0, cmd, sizeof( cmd ) );

	if ( ent->client->pers.connected != CON_CONNECTED ) {
		if ( ent->client->pers.connected == CON_CONNECTING && g_gametype.integer >= GT_TEAM ) {
			if ( Q_stricmp( cmd, "team" ) == 0 && !level.restarted ) {
				Cmd_Team_f( ent ); // early team override
			}
		}
		return;	// not fully in game yet
	}

	// RWA: ! admin commands from console (e.g. /!myperm, /!players)
	if ( cmd[0] == '!' && G_Admin_TryConsoleCommand( ent, cmd ) ) {
		return;
	}

	if (Q_stricmp (cmd, "say") == 0) {
		Cmd_Say_f (ent, SAY_ALL, qfalse);
		return;
	}
	if (Q_stricmp (cmd, "say_team") == 0) {
		Cmd_Say_f (ent, SAY_TEAM, qfalse);
		return;
	}
	if (Q_stricmp (cmd, "tell") == 0) {
		Cmd_Tell_f ( ent );
		return;
	}
	if (Q_stricmp (cmd, "score") == 0) {
		Cmd_Score_f (ent);
		return;
	}
	if (Q_stricmp (cmd, "wstats") == 0) {	// RWA: stats panel (TODO 12), also at intermission
		Cmd_WStats_f (ent);
		return;
	}

	// RWA: end-of-match map votes are cast during intermission.
	// Stock Q3 turns every later command into say while intermissiontime
	// is set, which is why a click that sent "vote 1" appeared as chat
	// and never reached Cmd_Vote_f.
	if (Q_stricmp (cmd, "vote") == 0) {
		Cmd_Vote_f (ent);
		return;
	}
	if (Q_stricmp (cmd, "mapvote") == 0) {
		Cmd_MapVote_f (ent);
		return;
	}
	if (Q_stricmp (cmd, "players") == 0) {	// RWA: everyone, including intermission
		Cmd_Players_f (ent);
		return;
	}

	// ignore all other commands when at intermission
	if (level.intermissiontime) {
		Cmd_Say_f (ent, qfalse, qtrue);
		return;
	}

	if (Q_stricmp (cmd, "dropflag") == 0)	// RWA: QL 1-Flag flag throw
		Cmd_DropFlag_f (ent);
	if (Q_stricmp (cmd, "give") == 0)
		Cmd_Give_f (ent);
	else if (Q_stricmp (cmd, "loaded") == 0)
		Cmd_Loaded_f (ent);
	else if (Q_stricmp (cmd, "god") == 0)
		Cmd_God_f (ent);
	else if (Q_stricmp (cmd, "notarget") == 0)
		Cmd_Notarget_f (ent);
	else if (Q_stricmp (cmd, "noclip") == 0)
		Cmd_Noclip_f (ent);
	else if (Q_stricmp (cmd, "kill") == 0)
		Cmd_Kill_f (ent);
	else if (Q_stricmp (cmd, "teamtask") == 0)
		Cmd_TeamTask_f (ent);
	else if (Q_stricmp (cmd, "levelshot") == 0)
		Cmd_LevelShot_f (ent);
	else if (Q_stricmp (cmd, "follow") == 0)
		Cmd_Follow_f (ent);
	else if (Q_stricmp (cmd, "follownext") == 0)
		Cmd_FollowCycle_f (ent, 1);
	else if (Q_stricmp (cmd, "followprev") == 0)
		Cmd_FollowCycle_f (ent, -1);
	else if (Q_stricmp (cmd, "team") == 0)
		Cmd_Team_f (ent);
	else if (Q_stricmp (cmd, "game") == 0 || Q_stricmp (cmd, "arena") == 0)	// RWA: Multitourney arena switch/list
		G_MT_Cmd_Game_f (ent);
	else if (Q_stricmp (cmd, "where") == 0)
		Cmd_Where_f (ent);
	else if (Q_stricmp (cmd, "players") == 0)	// RWA: client number, team, name
		Cmd_Players_f (ent);
	else if (Q_stricmp (cmd, "callvote") == 0 || Q_stricmp (cmd, "cv") == 0) /* RWA: cv is an alias for callvote */
		Cmd_CallVote_f (ent);
	else if (Q_stricmp (cmd, "vote") == 0)
		Cmd_Vote_f (ent);
	else if (Q_stricmp (cmd, "mapvote") == 0)	// RWA: alias for /vote 1-N at intermission
		Cmd_MapVote_f (ent);
	else if (Q_stricmp (cmd, "callteamvote") == 0)
		Cmd_CallTeamVote_f (ent);
	else if (Q_stricmp (cmd, "teamvote") == 0)
		Cmd_TeamVote_f (ent);
	else if (Q_stricmp (cmd, "gc") == 0)
		Cmd_GameCommand_f( ent );
	else if (Q_stricmp (cmd, "setviewpos") == 0)
		Cmd_SetViewpos_f( ent );
	else if (Q_stricmp (cmd, "stats") == 0)
		Cmd_Stats_f( ent );
	else if (Q_stricmp (cmd, "ready") == 0 || Q_stricmp (cmd, "readyup") == 0)	// RWA: QL readyup, /ready alias
		Cmd_Ready_f( ent, qtrue );
	else if (Q_stricmp (cmd, "notready") == 0)	// RWA
		Cmd_Ready_f( ent, qfalse );
	else if (Q_stricmp (cmd, "lock") == 0)	// RWA: OSP team lock (TODO 10)
		Cmd_Lock_f( ent, qtrue );
	else if (Q_stricmp (cmd, "unlock") == 0)	// RWA
		Cmd_Lock_f( ent, qfalse );
	else if (Q_stricmp (cmd, "afk") == 0)	// RWA: away (TODO 20)
		Cmd_Afk_f( ent, qtrue );
	else if (Q_stricmp (cmd, "here") == 0)	// RWA: back from /afk
		Cmd_Afk_f( ent, qfalse );
	else
		trap_SendServerCommand( clientNum, va( "print \"unknown cmd %s\n\"", cmd ) );
}
