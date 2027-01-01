// Copyright (C) 1999-2000 Id Software, Inc.
//
// cg_consolecmds.c -- text commands typed in at the local console, or
// executed by a key binding

#include "cg_local.h"
#include "cg_help.h"	// RWA: cnq3-style cgame command help
#include "../game/bg_help.h"	// RWA: game help, shared so dedicated-server clients see it

/*
=================
CG_TargetCommand_f
=================
*/
static void CG_TargetCommand_f( void ) {
	int		targetNum;
	char	cmd[4];

	targetNum = CG_CrosshairPlayer();
	if ( targetNum == -1 ) {
		return;
	}

	trap_Argv( 1, cmd, sizeof( cmd ) );
	trap_SendConsoleCommand( va( "gc %i %i", targetNum, atoi( cmd ) ) );
}



/*
=================
CG_SizeUp_f

Keybinding command
=================
*/
static void CG_SizeUp_f (void) {
	trap_Cvar_Set("cg_viewsize", va("%i",(int)(cg_viewsize.integer+10)));
}


/*
=================
CG_SizeDown_f

Keybinding command
=================
*/
static void CG_SizeDown_f (void) {
	trap_Cvar_Set("cg_viewsize", va("%i",(int)(cg_viewsize.integer-10)));
}


/*
=============
CG_Viewpos_f

Debugging command to print the current position
=============
*/

static void CG_GT_f( void ) { /* RWA-GT: client can always see mode */
	static const char *n[] = { "ffa","duel","sp","tdm","ctf","1fctf","overload","harvester" };
	static const char *d[] = {
		"Free-for-All deathmatch",
		"1-on-1 tournament",
		"Single-player vs bots",
		"Team deathmatch",
		"Capture the flag",
		"One flag, cap at your base",
		"Destroy the enemy obelisk",
		"Collect skulls"
	};
	int gt = cgs.gametype;
	if ( gt < 0 || gt > 7 ) {
		CG_Printf( "gametype is: \"^5%d^7\" (?)\n", gt );	// RWA: stored number cyan, quotes white
		return;
	}
	CG_Printf( "gametype is: \"^5%d^7\" (%s) - %s\n", gt, n[gt], d[gt] );	// RWA: stored number cyan, quotes and acronym white
	// RWA: and the mode the server runs on top of it
	{
		const char *mode = Info_ValueForKey( CG_ConfigString( CS_SERVERINFO ), "g_mode" );
		const bg_mode_t *m = BG_ModeForName( mode );
		if ( m ) {
			CG_Printf( "mode is: %s - %s\n", m->name, m->title );	// RWA: mode name white
		} else {
			CG_Printf( "mode is: none\n" );
		}
	}
}

static void CG_Viewpos_f (void) {
	CG_Printf ("(%i %i %i) : %i\n", (int)cg.refdef.vieworg[0],
		(int)cg.refdef.vieworg[1], (int)cg.refdef.vieworg[2], 
		(int)cg.refdefViewAngles[YAW]);
}


static void CG_ScoresDown_f( void ) {

#ifdef MISSIONPACK
	CG_BuildSpectatorString();
#endif
	if ( cg.scoresRequestTime + 2000 < cg.time && !cg.demoPlayback ) {
		// the scores are more than two seconds out of data,
		// so request new ones
		cg.scoresRequestTime = cg.time;
		trap_SendClientCommand( "score" );

		// leave the current scores up if they were already
		// displayed, but if this is the first hit, clear them out
		if ( !cg.showScores ) {
			cg.showScores = qtrue;
			cg.numScores = 0;
		}
	} else {
		// show the cached contents even if they just pressed if it
		// is within two seconds
		cg.showScores = qtrue;
	}

	CG_SetScoreCatcher( cg.showScores );
}


static void CG_ScoresUp_f( void ) {

	if ( cgs.filterKeyUpEvent ) {
		cgs.filterKeyUpEvent = qfalse;
		return;
	}

	if ( cg.showScores ) {
		cg.showScores = qfalse;
		cg.scoreFadeTime = cg.time;
	}

	CG_SetScoreCatcher( cg.showScores );
}




/*
==================
CG_TellTarget_f
==================
*/
static void CG_TellTarget_f( void ) {
	int		clientNum;
	char	command[128];
	char	message[128];

	clientNum = CG_CrosshairPlayer();
	if ( clientNum == -1 ) {
		return;
	}

	trap_Args( message, sizeof( message ) );
	Com_sprintf( command, sizeof( command ), "tell %i %s", clientNum, message );
	trap_SendClientCommand( command );
}


/*
==================
CG_TellAttacker_f
==================
*/
static void CG_TellAttacker_f( void ) {
	int		clientNum;
	char	command[128];
	char	message[128];

	clientNum = CG_LastAttacker();
	if ( clientNum == -1 ) {
		return;
	}

	trap_Args( message, sizeof( message ) );
	Com_sprintf( command, sizeof( command ), "tell %i %s", clientNum, message );
	trap_SendClientCommand( command );
}


#ifdef MISSIONPACK

// RWA: bot orders match QL (TODO 20). The task commands set the player's team
// task and announce it in team chat (QL used voice chat, which RWA removed),
// so teammates see it and the bots react and reply.

static qboolean CG_InTeamPlay( void ) {
	int team = cg.snap ? cg.snap->ps.persistant[PERS_TEAM] : TEAM_SPECTATOR;
	return ( cgs.gametype >= GT_TEAM && team != TEAM_SPECTATOR ) ? qtrue : qfalse;
}

static void CG_TaskSay( const char *text ) {
	if ( CG_InTeamPlay() ) {
		trap_SendClientCommand( va( "say_team %s\n", text ) );
	}
}

static void CG_SetTask( int task, const char *text ) {
	trap_SendClientCommand( va( "teamtask %d\n", task ) );
	CG_TaskSay( text );
}

static void CG_TaskOffense_f (void ) {
	if ( cgs.gametype == GT_CTF || cgs.gametype == GT_1FCTF ) {
		CG_SetTask( TEAMTASK_OFFENSE, "Getting the flag" );
	} else {
		CG_SetTask( TEAMTASK_OFFENSE, "I'm taking offense" );
	}
}

static void CG_TaskDefense_f (void ) {
	CG_SetTask( TEAMTASK_DEFENSE, "I'm on defense" );
}

static void CG_TaskPatrol_f (void ) {
	CG_SetTask( TEAMTASK_PATROL, "I'm on patrol" );
}

static void CG_TaskCamp_f (void ) {
	CG_SetTask( TEAMTASK_CAMP, "I'm camping here" );
}

static void CG_TaskFollow_f (void ) {
	CG_SetTask( TEAMTASK_FOLLOW, "I'm following" );
}

static void CG_TaskRetrieve_f (void ) {
	CG_SetTask( TEAMTASK_RETRIEVE, "Getting our flag back" );
}

static void CG_TaskEscort_f (void ) {
	CG_SetTask( TEAMTASK_ESCORT, "I'm escorting the flag carrier" );
}

// RWA: QL's taskOwnFlag only announces; it does not change the team task
static void CG_TaskOwnFlag_f (void ) {
	CG_TaskSay( "I've got the flag!" );
}

/*
==================
nextOrder / confirmOrder / denyOrder

RWA: like QL, nextOrder cycles a pending order (offense, defense, patrol,
follow, retrieve, escort, camp) and shows it; after 3 seconds without
another press the order is given. QL picked the receiver on its team HUD
(yourself, one teammate or everyone). RWA has no team HUD, so the order is
for yourself when you are not the team leader, and for the whole team when
you are the leader. confirmOrder gives a pending order right away;
denyOrder cancels it.
==================
*/
#define CG_ORDER_PENDING_MS		3000

static const char *CG_OrderName( int task ) {
	switch ( task ) {
	case TEAMTASK_OFFENSE:	return ( cgs.gametype == GT_CTF || cgs.gametype == GT_1FCTF ) ? "Get the flag" : "Offense";
	case TEAMTASK_DEFENSE:	return "Defense";
	case TEAMTASK_PATROL:	return "Patrol";
	case TEAMTASK_FOLLOW:	return "Follow me";
	case TEAMTASK_RETRIEVE:	return "Return our flag";
	case TEAMTASK_ESCORT:	return "Escort the flag carrier";
	case TEAMTASK_CAMP:		return "Camp";
	}
	return "None";
}

// team chat order for the whole team (the bots answer to "everyone <order>")
static const char *CG_OrderTeamText( int task ) {
	switch ( task ) {
	case TEAMTASK_OFFENSE:	return ( cgs.gametype == GT_CTF || cgs.gametype == GT_1FCTF ) ? "everyone get the flag" : "everyone attack";
	case TEAMTASK_DEFENSE:	return "everyone defend the base";
	case TEAMTASK_PATROL:	return "everyone patrol";
	case TEAMTASK_FOLLOW:	return "everyone follow me";
	case TEAMTASK_RETRIEVE:	return "everyone return the flag";
	case TEAMTASK_ESCORT:	return "everyone escort the flag carrier";
	case TEAMTASK_CAMP:		return "everyone camp";
	}
	return NULL;
}

// RWA: is flagTeam's flag carried by the other team? (One Flag: the neutral flag)
static qboolean CG_FlagTaken( int flagTeam ) {
	const char *s = CG_ConfigString( CS_FLAGSTATUS );
	if ( cgs.gametype == GT_1FCTF ) {
		// '2' red has it, '3' blue has it
		return ( s[0] - '0' == ( flagTeam == TEAM_RED ? FLAG_TAKEN_BLUE : FLAG_TAKEN_RED ) ) ? qtrue : qfalse;
	}
	return ( s[flagTeam == TEAM_RED ? 0 : 1] == '1' ) ? qtrue : qfalse;
}

static void CG_ApplyOrder( int task ) {
	clientInfo_t	*ci = cgs.clientinfo + cg.snap->ps.clientNum;
	const char		*text;

	if ( ci->teamLeader ) {
		text = CG_OrderTeamText( task );
		if ( text ) {
			trap_SendClientCommand( va( "say_team %s\n", text ) );
		}
		return;
	}
	switch ( task ) {
	case TEAMTASK_OFFENSE:	CG_TaskOffense_f(); break;
	case TEAMTASK_DEFENSE:	CG_TaskDefense_f(); break;
	case TEAMTASK_PATROL:	CG_TaskPatrol_f(); break;
	case TEAMTASK_FOLLOW:	CG_TaskFollow_f(); break;
	case TEAMTASK_RETRIEVE:	CG_TaskRetrieve_f(); break;
	case TEAMTASK_ESCORT:	CG_TaskEscort_f(); break;
	case TEAMTASK_CAMP:		CG_TaskCamp_f(); break;
	}
}

static void CG_NextOrder_f( void ) {
	int		team;

	if ( !cg.snap || cgs.gametype < GT_CTF ) {
		return;
	}
	team = cg.snap->ps.persistant[PERS_TEAM];
	if ( team != TEAM_RED && team != TEAM_BLUE ) {
		return;
	}
	if ( !cgs.orderPending ) {
		cgs.currentOrder = cgs.clientinfo[cg.snap->ps.clientNum].teamTask;
	}
	if ( cgs.currentOrder < TEAMTASK_OFFENSE || cgs.currentOrder >= TEAMTASK_CAMP ) {
		cgs.currentOrder = TEAMTASK_OFFENSE;
	} else {
		cgs.currentOrder++;
	}
	if ( cgs.currentOrder == TEAMTASK_RETRIEVE && !CG_FlagTaken( team ) ) {
		cgs.currentOrder++;		// our flag is not taken
	}
	if ( cgs.currentOrder == TEAMTASK_ESCORT && !CG_FlagTaken( team == TEAM_RED ? TEAM_BLUE : TEAM_RED ) ) {
		cgs.currentOrder++;		// we do not have their flag
	}
	cgs.orderPending = qtrue;
	cgs.orderTime = cg.time + CG_ORDER_PENDING_MS;
	CG_CenterPrint( va( "Order: %s\nconfirmOrder gives it, denyOrder cancels", CG_OrderName( cgs.currentOrder ) ), SCREEN_HEIGHT * 0.30, SMALLCHAR_WIDTH );
}

// called every frame from CG_DrawActive
void CG_CheckOrderPending( void ) {
	if ( !cgs.orderPending || !cg.snap ) {
		return;
	}
	if ( cg.time > cgs.orderTime ) {
		cgs.orderPending = qfalse;
		if ( cgs.gametype >= GT_CTF ) {
			CG_ApplyOrder( cgs.currentOrder );
		}
	}
}

static void CG_ConfirmOrder_f( void ) {
	if ( cgs.orderPending ) {
		cgs.orderPending = qfalse;
		CG_ApplyOrder( cgs.currentOrder );
	}
}

static void CG_DenyOrder_f( void ) {
	cgs.orderPending = qfalse;
}

static void CG_TaskSuicide_f (void ) {
	int		clientNum;
	char	command[128];

	clientNum = CG_CrosshairPlayer();
	if ( clientNum == -1 ) {
		return;
	}

	Com_sprintf( command, 128, "tell %i suicide", clientNum );
	trap_SendClientCommand( command );
}

#endif

/*
==================
CG_TeamMenu_f
==================
*/
/*
static void CG_TeamMenu_f( void ) {
  if (trap_Key_GetCatcher() & KEYCATCH_CGAME) {
    CG_EventHandling(CGAME_EVENT_NONE);
    trap_Key_SetCatcher(0);
  } else {
    CG_EventHandling(CGAME_EVENT_TEAMMENU);
    //trap_Key_SetCatcher(KEYCATCH_CGAME);
  }
}
*/

/*
==================
CG_EditHud_f
==================
*/
/*
static void CG_EditHud_f( void ) {
  //cls.keyCatchers ^= KEYCATCH_CGAME;
  //VM_Call (cgvm, CG_EVENT_HANDLING, (cls.keyCatchers & KEYCATCH_CGAME) ? CGAME_EVENT_EDITHUD : CGAME_EVENT_NONE);
}
*/


/*
==================
CG_StartOrbit_f
==================
*/

static void CG_StartOrbit_f( void ) {
	char var[MAX_TOKEN_CHARS];

	trap_Cvar_VariableStringBuffer( "developer", var, sizeof( var ) );
	if ( !atoi(var) ) {
		return;
	}
	if (cg_cameraOrbit.value != 0) {
		trap_Cvar_Set ("cg_cameraOrbit", "0");
		trap_Cvar_Set("cg_thirdPerson", "0");
	} else {
		trap_Cvar_Set("cg_cameraOrbit", "5");
		trap_Cvar_Set("cg_thirdPerson", "1");
		trap_Cvar_Set("cg_thirdPersonAngle", "0");
		trap_Cvar_Set("cg_thirdPersonRange", "100");
	}
}

/*
static void CG_Camera_f( void ) {
	char name[1024];
	trap_Argv( 1, name, sizeof(name));
	if (trap_loadCamera(name)) {
		cg.cameraMode = qtrue;
		trap_startCamera(cg.time);
	} else {
		CG_Printf ("Unable to load camera %s\n",name);
	}
}
*/


typedef struct {
	const char *cmd;
	void	(*function)(void);
} consoleCommand_t;

static consoleCommand_t	commands[] = {
	{ "testgun", CG_TestGun_f },
	{ "testmodel", CG_TestModel_f },
	{ "nextframe", CG_TestModelNextFrame_f },
	{ "prevframe", CG_TestModelPrevFrame_f },
	{ "nextskin", CG_TestModelNextSkin_f },
	{ "prevskin", CG_TestModelPrevSkin_f },
	// RWA: gt command (current gametype)
	{ "gt", CG_GT_f },
	{ "viewpos", CG_Viewpos_f },
	{ "+scores", CG_ScoresDown_f },
	{ "-scores", CG_ScoresUp_f },
	{ "+wstats", CG_WStatsDown_f },	// RWA: stats panel (TODO 12)
	{ "-wstats", CG_WStatsUp_f },
	{ "+zoom", CG_ZoomDown_f },
	{ "-zoom", CG_ZoomUp_f },
	{ "sizeup", CG_SizeUp_f },
	{ "sizedown", CG_SizeDown_f },
	{ "weapnext", CG_NextWeapon_f },
	{ "weapprev", CG_PrevWeapon_f },
	{ "weapon", CG_Weapon_f },
	{ "lastweapon", CG_LastWeapon_f },
	{ "tcmd", CG_TargetCommand_f },
	{ "tell_target", CG_TellTarget_f },
	{ "tell_attacker", CG_TellAttacker_f },
#ifdef MISSIONPACK
	{ "nextOrder", CG_NextOrder_f },
	{ "confirmOrder", CG_ConfirmOrder_f },
	{ "denyOrder", CG_DenyOrder_f },
	{ "taskOffense", CG_TaskOffense_f },
	{ "taskDefense", CG_TaskDefense_f },
	{ "taskPatrol", CG_TaskPatrol_f },
	{ "taskCamp", CG_TaskCamp_f },
	{ "taskFollow", CG_TaskFollow_f },
	{ "taskRetrieve", CG_TaskRetrieve_f },
	{ "taskEscort", CG_TaskEscort_f },
	{ "taskSuicide", CG_TaskSuicide_f },
	{ "taskOwnFlag", CG_TaskOwnFlag_f },
#endif
	{ "startOrbit", CG_StartOrbit_f },
	//{ "camera", CG_Camera_f },
	{ "loaddeferred", CG_LoadDeferredPlayers }	
};


/*
=================
CG_ConsoleCommand

The string has been tokenized and can be retrieved with
Cmd_Argc() / Cmd_Argv()
=================
*/
qboolean CG_ConsoleCommand( void ) {
	const char	*cmd;
	int		i;

	cmd = CG_Argv(0);

	// RWA: run by the end-of-match map vote menu at the end of its draw, so
	// the stats panel is drawn on top of the vote. Not in the command table,
	// so it is not listed or completed.
	if ( !Q_stricmp( cmd, "rwa_drawstatsoverlay" ) ) {
		CG_DrawStatsPanelOverlay();
		return qtrue;
	}

	for ( i = 0 ; i < ARRAY_LEN( commands ) ; i++ ) {
		if ( !Q_stricmp( cmd, commands[i].cmd ) ) {
			commands[i].function();
			return qtrue;
		}
	}

	return qfalse;
}


/*
=================
CG_InitConsoleCommands

Let the client system know about all of our commands
so it can perform tab completion
=================
*/
void CG_InitConsoleCommands( void ) {
	int		i;

	for ( i = 0 ; i < ARRAY_LEN( commands ) ; i++ ) {
		trap_AddCommand( commands[i].cmd );
	}

	//
	// the game server will interpret these commands, which will be automatically
	// forwarded to the server after they are not recognized locally
	//
	trap_AddCommand ("kill");
	trap_AddCommand ("say");
	trap_AddCommand ("say_team");
	trap_AddCommand ("tell");
	trap_AddCommand ("give");
	trap_AddCommand ("loaded");
	trap_AddCommand ("god");
	trap_AddCommand ("notarget");
	trap_AddCommand ("noclip");
	trap_AddCommand ("team");
	trap_AddCommand ("follow");
	trap_AddCommand ("levelshot");
	trap_AddCommand ("addbot");
	trap_AddCommand ("setviewpos");
	trap_AddCommand ("callvote");
	trap_AddCommand ("cv"); /* RWA-CV */
	trap_AddCommand ("vote");
	trap_AddCommand ("callteamvote");
	trap_AddCommand ("teamvote");
	trap_AddCommand ("stats");
	trap_AddCommand ("teamtask");
	trap_AddCommand ("loaddefered");	// spelled wrong, but not changing for demo
	trap_AddCommand ("lock");	// RWA: team lock (TODO 10)
	trap_AddCommand ("unlock");	// RWA
	trap_AddCommand ("ready");	// RWA: warmup ready-up
	trap_AddCommand ("readyup");	// RWA
	trap_AddCommand ("notready");	// RWA
	trap_AddCommand ("wstats");	// RWA
	trap_AddCommand ("mapvote");	// RWA
	trap_AddCommand ("arena");	// RWA: Multitourney arena switch

	// RWA: register cgame command help via engine hook
	if ( trap_Cmd_SetHelp ) {
		static const struct { const char *name; const char *help; } cgCmdHelp[] = {
			{ "gt", help_gt },
			{ "+scores", help_scores },
			{ "-scores", help_scores },
			{ "+wstats", help_wstats },
			{ "-wstats", help_wstats },
			{ "+zoom", help_zoom },
			{ "-zoom", help_zoom },
			{ "weapnext", help_weapnext },
			{ "weapprev", help_weapprev },
			{ "weapon", help_weapon },
			{ "lastweapon", help_lastweapon },
			{ "viewpos", help_viewpos },
			{ "sizeup", help_sizeup },
			{ "sizedown", help_sizedown },
			{ "tell_target", help_tell_target },
			{ "tell_attacker", help_tell_attacker },
			{ "loaddefered", help_loaddefered }
		};
		for ( i = 0; i < (int)ARRAY_LEN( cgCmdHelp ); i++ ) {
			trap_Cmd_SetHelp( cgCmdHelp[i].name, cgCmdHelp[i].help );
		}
	}

	// RWA: game command help (callvote, cv, and the rest) is registered by the
	// game module, which a client on a dedicated server does not run. Register
	// the same table here. The engine adds a command that is not registered yet.
	if ( trap_Cmd_SetHelp ) {
		for ( i = 0; i < (int)ARRAY_LEN( rwaGameCmdHelp ); i++ ) {
			trap_Cmd_SetHelp( rwaGameCmdHelp[i].name, rwaGameCmdHelp[i].help );
		}
	}
}
