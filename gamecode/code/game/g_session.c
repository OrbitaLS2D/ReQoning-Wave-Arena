// Copyright (C) 1999-2000 Id Software, Inc.
//
#include "g_local.h"


/*
=======================================================================

  SESSION DATA

Session data is the only data that stays persistant across level loads
and tournament restarts.
=======================================================================
*/

/*
================
G_WriteClientSessionData

Called on game shutdown
================
*/
void G_WriteClientSessionData( gclient_t *client ) {
	const char	*s;
	const char	*var;

	s = va("%i %i %i %i %i %i %i %i %i %i", 	// RWA: + queued, afk, rwaGameId
		client->sess.sessionTeam,
		client->sess.spectatorTime,
		client->sess.spectatorState,
		client->sess.spectatorClient,
		client->sess.wins,
		client->sess.losses,
		client->sess.teamLeader,
		client->sess.queued,		// RWA: TODO 37
		client->sess.afk,			// RWA: /afk
		client->sess.rwaGameId		// RWA: Multitourney arena
		);

	var = va( "session%i", client - level.clients );

	trap_Cvar_Set( var, s );
}


/*
================
G_ReadSessionData

Called on a reconnect
================
*/
void G_ReadClientSessionData( gclient_t *client ) {
	char	s[MAX_STRING_CHARS];
	const char	*var;
	int teamLeader;
	int spectatorState;
	int sessionTeam;
	int queued = 0;	// RWA: TODO 37; older session strings have no such field
	int afk = 0;	// RWA: /afk; older session strings have no such field
	int rwaGameId = 0;	// RWA: Multitourney arena

	var = va( "session%i", client - level.clients );
	trap_Cvar_VariableStringBuffer( var, s, sizeof(s) );

	Q_sscanf( s, "%i %i %i %i %i %i %i %i %i %i",	// RWA: + queued, afk, rwaGameId
		&sessionTeam,
		&client->sess.spectatorTime,
		&spectatorState,
		&client->sess.spectatorClient,
		&client->sess.wins,
		&client->sess.losses,
		&teamLeader,
		&queued,
		&afk,	// RWA
		&rwaGameId	// RWA
		);

	client->sess.queued = queued ? qtrue : qfalse;	// RWA
	client->sess.afk = afk ? qtrue : qfalse;	// RWA: /afk
	client->sess.rwaGameId = rwaGameId;	// RWA

	client->sess.sessionTeam = (team_t)sessionTeam;
	client->sess.spectatorState = (spectatorState_t)spectatorState;
	client->sess.teamLeader = (qboolean)teamLeader;

	if ( (unsigned)client->sess.sessionTeam >= TEAM_NUM_TEAMS ) {
		client->sess.sessionTeam = TEAM_SPECTATOR;
	}

	/* RWA-GT: FFA leftover TEAM_FREE cannot play CTF/TDM — pick a team.
	   SPECTATOR stays spectator. */
	if ( g_gametype.integer >= GT_TEAM
		&& client->sess.sessionTeam == TEAM_FREE ) {
		client->sess.sessionTeam = PickTeam( (int)(client - level.clients) );
	}
	/* RWA-GT: red/blue leftover cannot play FFA/duel */
	if ( g_gametype.integer < GT_TEAM
		&& ( client->sess.sessionTeam == TEAM_RED
		  || client->sess.sessionTeam == TEAM_BLUE ) ) {
		client->sess.sessionTeam = TEAM_FREE;
	}
}


/*
================
G_ClearClientSessionData
================
*/
void G_ClearClientSessionData( gclient_t *client )
{
	const char	*var;

	var = va( "session%i", client - level.clients );
	trap_Cvar_Set( var, "" );
}


/*
================
G_InitSessionData

Called on a first-time connect
================
*/
void G_InitSessionData( gclient_t *client, const char *team, qboolean isBot ) {
	clientSession_t	*sess;
	
	sess = &client->sess;

	// initial team determination
	if ( g_gametype.integer >= GT_TEAM ) {
		if ( team[0] == 's' || team[0] == 'S' ) {
			// a willing spectator, not a waiting-in-line
			sess->sessionTeam = TEAM_SPECTATOR;
		} else {
			// RWA: g_teamAutoJoin 1 puts humans on the smaller team.
			if ( g_teamAutoJoin.integer ) {
				sess->sessionTeam = RWA_PickTeam( -1, isBot );	// RWA: was PickTeam( -1 )
			} else {
				// always spawn as spectator in team games
				if ( isBot == qfalse ) {
					sess->sessionTeam = TEAM_SPECTATOR;	
				} else  {
					// bind player to specified team
					if ( team[0] == 'r' || team[0] == 'R' ) {
						sess->sessionTeam = TEAM_RED;
					} else if ( team[0] == 'b' || team[0] == 'B' ) {
						sess->sessionTeam = TEAM_BLUE;
					} else {
						// or choose new
						sess->sessionTeam = PickTeam( -1 );
					}
				}
			}
		}
		// RWA: a locked team (/lock) sends the newcomer to spectators
		if ( G_TeamLocked( sess->sessionTeam ) ) {
			sess->sessionTeam = TEAM_SPECTATOR;	// RWA
			sess->queued = qtrue;	// RWA: in line to play (TODO 37)
		}
		// RWA: g_maxTeamPlayers (was g_teamSizeMaximum; QL teamsize): a full team sends the newcomer to spectators,
		// except a human with ready-up on: a bot on that team is kicked to make room
		if ( G_MaxTeamPlayers() > 0 && ( sess->sessionTeam == TEAM_RED || sess->sessionTeam == TEAM_BLUE )	// RWA: + mode teamSize
			&& TeamCount( client - level.clients, sess->sessionTeam ) >= G_MaxTeamPlayers() ) {
			if ( !isBot && RWA_TeamHasBot( sess->sessionTeam ) ) {
				RWA_MakeRoomForHuman( client - level.clients, sess->sessionTeam );
			} else {
				sess->sessionTeam = TEAM_SPECTATOR;
				sess->queued = qtrue;	// RWA: in line to play (TODO 37)
			}
		}
	} else {
		if ( team[0] == 's' || team[0] == 'S' ) {
			// a willing spectator, not a waiting-in-line
			sess->sessionTeam = TEAM_SPECTATOR;
		} else {
			switch ( g_gametype.integer ) {
			default:
			case GT_FFA:
			case GT_SINGLE_PLAYER:
				if ( g_maxGameClients.integer > 0 && level.numNonSpectatorClients >= g_maxGameClients.integer ) {
					sess->sessionTeam = TEAM_SPECTATOR;
					// RWA: in line if they would have played (TODO 37)
					sess->queued = ( g_autoJoin.integer || isBot || g_gametype.integer == GT_SINGLE_PLAYER ) ? qtrue : qfalse;
				} else if ( g_gametype.integer == GT_FFA && g_maxPlayers.integer > 0
					&& ( g_autoJoin.integer || isBot )	// RWA: only someone who would play
					&& TeamCount( client - level.clients, TEAM_FREE ) >= g_maxPlayers.integer ) {
					if ( !isBot && RWA_TeamHasBot( TEAM_FREE ) ) {
						// RWA: a joining human always gets a slot: a bot is kicked
						RWA_MakeRoomForHuman( client - level.clients, TEAM_FREE );
						sess->sessionTeam = TEAM_FREE;
					} else {
						// RWA: g_maxPlayers; the newcomer stays a spectator, people already in are not moved
						sess->sessionTeam = TEAM_SPECTATOR;
						sess->queued = qtrue;	// RWA: in line to play (TODO 37)
						if ( !isBot ) {
							trap_SendServerCommand( client - level.clients, "cp \"The game is full.\n\"" );
						}
					}
				} else {
					// RWA: g_autoJoin is 0/1 for FFA and tourney only.
					// Single player always auto-joins a human.
					if ( g_autoJoin.integer || isBot || g_gametype.integer == GT_SINGLE_PLAYER )
						sess->sessionTeam = TEAM_FREE;
					else
						sess->sessionTeam = TEAM_SPECTATOR;
				}
				break;
			case GT_TOURNAMENT:
				// if the game is full, go into a waiting mode
				if ( level.numNonSpectatorClients >= ( G_Mode()->multitourney ? G_MT_MaxPlayingClients() : 2 ) ) {	// RWA
					sess->sessionTeam = TEAM_SPECTATOR;
					// RWA: in line if they would have played (TODO 37); others watch
					sess->queued = ( g_autoJoin.integer || isBot ) ? qtrue : qfalse;
				} else {
					// RWA: g_autoJoin is 0/1 for FFA and tourney only.
					if ( g_autoJoin.integer || isBot )
						sess->sessionTeam = TEAM_FREE;
					else
						sess->sessionTeam = TEAM_SPECTATOR;
				}
				break;
			}
		}
	}

	sess->spectatorState = SPECTATOR_FREE;
	sess->spectatorTime = 0;
}


/*
==================
G_InitWorldSession

==================
*/
void G_InitWorldSession( void ) {
	char	s[MAX_STRING_CHARS];
	int			gt;

	trap_Cvar_VariableStringBuffer( "session", s, sizeof(s) );
	gt = atoi( s );
	
	// if the gametype changed since the last session, don't use any
	// client sessions
	/* if ( !*s || g_gametype.integer != gt ) {
		level.newSession = qtrue;
		G_Printf( "Gametype changed, clearing session data.\n" );
	} */
}


/*
==================
G_WriteSessionData

==================
*/
void G_WriteSessionData( void ) {
	int		i;

	trap_Cvar_Set( "session", va("%i", g_gametype.integer) );

	for ( i = 0 ; i < level.maxclients ; i++ ) {
		if ( level.clients[i].pers.connected != CON_DISCONNECTED ) {
			G_WriteClientSessionData( &level.clients[i] );
		}
	}
}
