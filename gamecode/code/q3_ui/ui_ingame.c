// Copyright (C) 1999-2000 Id Software, Inc.
//
/*
=======================================================================

INGAME MENU

=======================================================================
*/



/*
The work contained within this file is software written by various
copyright holders.  The initial contributor, Id Software holds all
copyright over their software.  However, software used and written by
and for UI Enhanced has copyrights held by the initial author of the
software.

The changes written by and for UI Enhanced are contained alongside the
original work from Id Software for convenience and ease of interoperability.

For the code contained herein that was written by Id Software, see
the license agreement on their original archive for restrictions and
limitations.

The UI Enhanced copyright owner permit free reuse of his code contained
herein, as long as the following terms are met:

----------------------------------------------------------------------
1) Credit is given in a place where users of the mod may read
   it. (Title screen, credit screen or README will do).  The
   recommended format is: "First, Last, alias, email"

2) There are no attempts to misrepresent the public as to who made the
   alterations.  The UI Enhanced copyright owner does not give permission
   for others to release software under the UI Enhanced name.
----------------------------------------------------------------------

Ian Jefferies   - HypoThermia ( uie@planetquake.com )
http://www.planetquake.com/uie
*/


#include "ui_local.h"
#include "ui_dynamicmenu.h"


#define INGAME_FRAME		"menu/art/addbotframe"
#define INGAME_SCROLL		"menu/uie_art/separator"
//#define INGAME_FRAME					"menu/art/cut_frame"
#define INGAME_MENU_VERTICAL_SPACING	26

#define MAX_INGAME_SCROLLS 		6
#define SCROLL_HEIGHT			16

#define ID_TEAM					10
#define ID_ADDBOTS				11
#define ID_REMOVEBOTS			12
#define ID_SETUP				13
#define ID_SERVERINFO			14
#define ID_LEAVEARENA			15
#define ID_RESTART				16
#define ID_QUIT					17
#define ID_RESUME				18
#define ID_TEAMORDERS			19
#define ID_NEXTMAP				20
#define ID_ENABLEDITEMS			21


typedef struct {
	menuframework_s	menu;

	menubitmap_s	frame;
	menutext_s		team;
	menutext_s		setup;
	menutext_s		server;
	menutext_s		leave;
	menutext_s		restart;
	menutext_s		addbots;
	menutext_s		removebots;
	menutext_s		teamorders;
	menutext_s		quit;
	menutext_s		resume;
	menutext_s		nextmap;
	menutext_s		enableditems;

	int num_scrolls;
	int scroll_y[MAX_INGAME_SCROLLS];
} ingamemenu_t;

static ingamemenu_t	s_ingame;




/*
=================
UI_CurrentPlayerTeam
=================
*/
int UI_CurrentPlayerTeam( void )
{
	static uiClientState_t	cs;
	static char	info[MAX_INFO_STRING];

	trap_GetClientState( &cs );
	trap_GetConfigString( CS_PLAYERS + cs.clientNum, info, MAX_INFO_STRING );
	return atoi(Info_ValueForKey(info, "t"));
}



/*
=================
InGame_RestartAction
=================
*/
static void InGame_RestartAction( qboolean result ) {
	if( !result ) {
		return;
	}

	UI_ForceMenuOff();
	trap_Cmd_ExecuteText( EXEC_APPEND, "map_restart 0\n" );
}


/*
=================
InGame_QuitAction
=================
*/
static void InGame_QuitAction( qboolean result ) {
	if( !result ) {
		return;
	}
	UI_ForceMenuOff();
	UI_CreditMenu();
}


/*
=================
InGame_NextMap
=================
*/
static void InGame_NextMap( qboolean result )
{
	int gametype;
	char	info[MAX_INFO_STRING];
	int i;
	int numPlayers;

	if( !result ) {
		return;
	}
	UI_ForceMenuOff();

	gametype = (int)trap_Cvar_VariableValue("g_gametype");
	if (gametype == GT_TOURNAMENT)
	{
		trap_Cmd_ExecuteText( EXEC_INSERT, "set activeAction \"");

		trap_GetConfigString( CS_SERVERINFO, info, sizeof(info) );
		numPlayers = atoi( Info_ValueForKey( info, "sv_maxclients" ) );

		// try and move all bots to spectator mode
		for( i = 0; i < numPlayers; i++ ) {
			trap_GetConfigString( CS_PLAYERS + i, info, MAX_INFO_STRING );

			if (!atoi( Info_ValueForKey( info, "skill" ) ))
				continue;

			trap_Cmd_ExecuteText( EXEC_INSERT, va("forceteam %i spectator;", i));
		}
		trap_Cmd_ExecuteText( EXEC_INSERT, "\"\n");
	}
	trap_Cmd_ExecuteText( EXEC_APPEND, "vstr nextmap\n");
}



/*
=================
InGame_EventHandler

May be used by dynamic menu system also
=================
*/
static void InGame_EventHandler(int id)
{
	switch( id ) {
	case ID_TEAM:
		UI_TeamMainMenu();
		break;

	case ID_SETUP:
		UI_SetupMenu();
		break;

	case ID_LEAVEARENA:
		trap_Cmd_ExecuteText( EXEC_APPEND, "disconnect\n" );
		break;

	case ID_RESTART:
		UI_ConfirmMenu( "RESTART ARENA?", (voidfunc_f)0, InGame_RestartAction );
		break;

	case ID_QUIT:
		UI_ConfirmMenu( "EXIT GAME?",  (voidfunc_f)0, InGame_QuitAction );
		break;

	case ID_SERVERINFO:
		UI_ServerInfoMenu();
		break;

	case ID_ADDBOTS:
		UI_AddBotsMenu();
		break;

	case ID_REMOVEBOTS:
		UI_RemoveBotsMenu(RBM_KICKBOT);
		break;

	case ID_TEAMORDERS:
		UI_BotCommandMenu_f();
		break;

	case ID_RESUME:
		UI_ForceMenuOff();
		break;

	case ID_NEXTMAP:
		UI_ConfirmMenu( "NEXT MAP?", NULL, InGame_NextMap);
		break;

	case ID_ENABLEDITEMS:
		UIE_InGame_EnabledItems();
		break;
	}
}




/*
=================
InGame_Event
=================
*/
static void InGame_Event( void *ptr, int notification ) {
	if( notification != QM_ACTIVATED ) {
		return;
	}

	InGame_EventHandler(((menucommon_s*)ptr)->id );
}



/*
=================
InGame_MenuDraw
=================
*/
static void InGame_MenuDraw(void)
{
	int i;

	for (i = 0; i < s_ingame.num_scrolls; i++) {
		UI_DrawNamedPic(320 - 64, s_ingame.scroll_y[i],  128, SCROLL_HEIGHT, INGAME_SCROLL);
	}

	// draw the controls
	Menu_Draw(&s_ingame.menu);
}



/*
=================
InGame_MenuInit
=================
*/
void InGame_MenuInit( void ) {
	int		y;

	memset( &s_ingame, 0 ,sizeof(ingamemenu_t) );

	InGame_Cache();

	s_ingame.menu.wrapAround = qtrue;
	s_ingame.menu.fullscreen = qfalse;
	s_ingame.menu.draw = InGame_MenuDraw;

	s_ingame.frame.generic.type			= MTYPE_BITMAP;
	s_ingame.frame.generic.flags		= QMF_INACTIVE;
	s_ingame.frame.generic.name			= INGAME_FRAME;
	s_ingame.frame.generic.x			= 320-233;
	s_ingame.frame.generic.y			= 232-196;
	s_ingame.frame.width				= 466;
	s_ingame.frame.height				= 396;

	//y = 96;
	y = 50;
	s_ingame.team.generic.type			= MTYPE_PTEXT;
	s_ingame.team.generic.flags			= QMF_CENTER_JUSTIFY|QMF_PULSEIFFOCUS;
	s_ingame.team.generic.x				= 320;
	s_ingame.team.generic.y				= y;
	s_ingame.team.generic.id			= ID_TEAM;
	s_ingame.team.generic.callback		= InGame_Event;
	s_ingame.team.string				= "START";
	// RWA: RWA menu theme color
	s_ingame.team.color					= color_menu;
	s_ingame.team.style					= UI_CENTER|UI_SMALLFONT;

	y += INGAME_MENU_VERTICAL_SPACING;
	s_ingame.addbots.generic.type		= MTYPE_PTEXT;
	s_ingame.addbots.generic.flags		= QMF_CENTER_JUSTIFY|QMF_PULSEIFFOCUS;
	s_ingame.addbots.generic.x			= 320;
	s_ingame.addbots.generic.y			= y;
	s_ingame.addbots.generic.id			= ID_ADDBOTS;
	s_ingame.addbots.generic.callback	= InGame_Event;
	s_ingame.addbots.string				= "ADD BOTS";
	// RWA: RWA menu theme color
	s_ingame.addbots.color				= color_menu;
	s_ingame.addbots.style				= UI_CENTER|UI_SMALLFONT;

	if ( !trap_Cvar_VariableValue( "sv_running" ) || !trap_Cvar_VariableValue( "bot_enable" ) 
		|| trap_Cvar_VariableValue( "ui_gametype" ) == GT_SINGLE_PLAYER ) {
		s_ingame.addbots.generic.flags |= QMF_GRAYED;
	}

	y += INGAME_MENU_VERTICAL_SPACING;
	s_ingame.removebots.generic.type		= MTYPE_PTEXT;
	s_ingame.removebots.generic.flags		= QMF_CENTER_JUSTIFY|QMF_PULSEIFFOCUS;
	s_ingame.removebots.generic.x			= 320;
	s_ingame.removebots.generic.y			= y;
	s_ingame.removebots.generic.id			= ID_REMOVEBOTS;
	s_ingame.removebots.generic.callback	= InGame_Event; 
	s_ingame.removebots.string				= "REMOVE BOTS";
	// RWA: RWA menu theme color
	s_ingame.removebots.color				= color_menu;
	s_ingame.removebots.style				= UI_CENTER|UI_SMALLFONT;

	if ( !trap_Cvar_VariableValue( "sv_running" ) || !trap_Cvar_VariableValue( "bot_enable" )
		|| trap_Cvar_VariableValue( "ui_gametype" ) == GT_SINGLE_PLAYER ) {
		s_ingame.removebots.generic.flags |= QMF_GRAYED;
	}

	y += INGAME_MENU_VERTICAL_SPACING;
	s_ingame.teamorders.generic.type		= MTYPE_PTEXT;
	s_ingame.teamorders.generic.flags		= QMF_CENTER_JUSTIFY|QMF_PULSEIFFOCUS;
	s_ingame.teamorders.generic.x			= 320;
	s_ingame.teamorders.generic.y			= y;
	s_ingame.teamorders.generic.id			= ID_TEAMORDERS;
	s_ingame.teamorders.generic.callback	= InGame_Event; 
	s_ingame.teamorders.string				= "TEAM ORDERS";
	// RWA: RWA menu theme color
	s_ingame.teamorders.color				= color_menu;
	s_ingame.teamorders.style				= UI_CENTER|UI_SMALLFONT;

	if( trap_Cvar_VariableValue( "ui_gametype" ) < GT_TEAM )
	{
		s_ingame.teamorders.generic.flags |= QMF_GRAYED;
	}
	else if( UI_CurrentPlayerTeam() == TEAM_SPECTATOR ) {
		s_ingame.teamorders.generic.flags |= QMF_GRAYED;
	}

	y += INGAME_MENU_VERTICAL_SPACING;
    s_ingame.scroll_y[ s_ingame.num_scrolls++ ] = y;

    y += SCROLL_HEIGHT + 2;
	s_ingame.setup.generic.type			= MTYPE_PTEXT;
	s_ingame.setup.generic.flags		= QMF_CENTER_JUSTIFY|QMF_PULSEIFFOCUS;
	s_ingame.setup.generic.x			= 320;
	s_ingame.setup.generic.y			= y;
	s_ingame.setup.generic.id			= ID_SETUP;
	s_ingame.setup.generic.callback		= InGame_Event;
	s_ingame.setup.string				= "SETUP";
	// RWA: RWA menu theme color
	s_ingame.setup.color				= color_menu;
	s_ingame.setup.style				= UI_CENTER|UI_SMALLFONT;

	y += INGAME_MENU_VERTICAL_SPACING;
	s_ingame.server.generic.type		= MTYPE_PTEXT;
	s_ingame.server.generic.flags		= QMF_CENTER_JUSTIFY|QMF_PULSEIFFOCUS;
	s_ingame.server.generic.x			= 320;
	s_ingame.server.generic.y			= y;
	s_ingame.server.generic.id			= ID_SERVERINFO;
	s_ingame.server.generic.callback	= InGame_Event;
	s_ingame.server.string				= "SERVER INFO";
	// RWA: RWA menu theme color
	s_ingame.server.color				= color_menu;
	s_ingame.server.style				= UI_CENTER|UI_SMALLFONT;

	y += INGAME_MENU_VERTICAL_SPACING;
    s_ingame.scroll_y[ s_ingame.num_scrolls++ ] = y;

    y += SCROLL_HEIGHT + 2;
	s_ingame.enableditems.generic.type			= MTYPE_PTEXT;
	s_ingame.enableditems.generic.flags		= QMF_CENTER_JUSTIFY|QMF_PULSEIFFOCUS;
	s_ingame.enableditems.generic.x			= 320;
	s_ingame.enableditems.generic.y			= y;
	s_ingame.enableditems.generic.id			= ID_ENABLEDITEMS;
	s_ingame.enableditems.generic.callback		= InGame_Event;
	s_ingame.enableditems.string				= "DISABLE ITEMS";
	// RWA: RWA menu theme color
	s_ingame.enableditems.color				= color_menu;
	s_ingame.enableditems.style				= UI_CENTER|UI_SMALLFONT;
	if( !trap_Cvar_VariableValue( "sv_running" ) ||
		trap_Cvar_VariableValue("g_gametype") == GT_SINGLE_PLAYER)
	{
		s_ingame.enableditems.generic.flags |= QMF_GRAYED;
	}

	y += INGAME_MENU_VERTICAL_SPACING;
	s_ingame.restart.generic.type		= MTYPE_PTEXT;
	s_ingame.restart.generic.flags		= QMF_CENTER_JUSTIFY|QMF_PULSEIFFOCUS;
	s_ingame.restart.generic.x			= 320;
	s_ingame.restart.generic.y			= y;
	s_ingame.restart.generic.id			= ID_RESTART;
	s_ingame.restart.generic.callback	= InGame_Event;
	s_ingame.restart.string				= "RESTART ARENA";
	// RWA: RWA menu theme color
	s_ingame.restart.color				= color_menu;
	s_ingame.restart.style				= UI_CENTER|UI_SMALLFONT;
	if( !trap_Cvar_VariableValue( "sv_running" ) ) {
		s_ingame.restart.generic.flags |= QMF_GRAYED;
	}

	y += INGAME_MENU_VERTICAL_SPACING;
	s_ingame.nextmap.generic.type		= MTYPE_PTEXT;
	s_ingame.nextmap.generic.flags		= QMF_CENTER_JUSTIFY|QMF_PULSEIFFOCUS;
	s_ingame.nextmap.generic.x			= 320;
	s_ingame.nextmap.generic.y			= y;
	s_ingame.nextmap.generic.id			= ID_NEXTMAP;
	s_ingame.nextmap.generic.callback	= InGame_Event;
	s_ingame.nextmap.string				= "NEXT MAP";
	// RWA: RWA menu theme color
	s_ingame.nextmap.color				= color_menu;
	s_ingame.nextmap.style				= UI_CENTER|UI_SMALLFONT;
	if( !trap_Cvar_VariableValue( "sv_running" ) ) {
		s_ingame.nextmap.generic.flags |= QMF_GRAYED;
	}
	y += INGAME_MENU_VERTICAL_SPACING;
	s_ingame.resume.generic.type			= MTYPE_PTEXT;
	s_ingame.resume.generic.flags			= QMF_CENTER_JUSTIFY|QMF_PULSEIFFOCUS;
	s_ingame.resume.generic.x				= 320;
	s_ingame.resume.generic.y				= y;
	s_ingame.resume.generic.id				= ID_RESUME;
	s_ingame.resume.generic.callback		= InGame_Event;
	s_ingame.resume.string					= "RESUME GAME";
	// RWA: RWA menu theme color
	s_ingame.resume.color					= color_menu;
	s_ingame.resume.style					= UI_CENTER|UI_SMALLFONT;

	y += INGAME_MENU_VERTICAL_SPACING;
    s_ingame.scroll_y[ s_ingame.num_scrolls++ ] = y;

    y += SCROLL_HEIGHT + 2;
	s_ingame.leave.generic.type			= MTYPE_PTEXT;
	s_ingame.leave.generic.flags		= QMF_CENTER_JUSTIFY|QMF_PULSEIFFOCUS;
	s_ingame.leave.generic.x			= 320;
	s_ingame.leave.generic.y			= y;
	s_ingame.leave.generic.id			= ID_LEAVEARENA;
	s_ingame.leave.generic.callback		= InGame_Event;
	s_ingame.leave.string				= "LEAVE ARENA";
	// RWA: RWA menu theme color
	s_ingame.leave.color				= color_menu;
	s_ingame.leave.style				= UI_CENTER|UI_SMALLFONT;

	y += INGAME_MENU_VERTICAL_SPACING;
	s_ingame.quit.generic.type			= MTYPE_PTEXT;
	s_ingame.quit.generic.flags			= QMF_CENTER_JUSTIFY|QMF_PULSEIFFOCUS;
	s_ingame.quit.generic.x				= 320;
	s_ingame.quit.generic.y				= y;
	s_ingame.quit.generic.id			= ID_QUIT;
	s_ingame.quit.generic.callback		= InGame_Event;
	s_ingame.quit.string				= "EXIT GAME";
	// RWA: RWA menu theme color
	s_ingame.quit.color					= color_menu;
	s_ingame.quit.style					= UI_CENTER|UI_SMALLFONT;

	Menu_AddItem( &s_ingame.menu, &s_ingame.frame );
	Menu_AddItem( &s_ingame.menu, &s_ingame.team );
	Menu_AddItem( &s_ingame.menu, &s_ingame.addbots );
	Menu_AddItem( &s_ingame.menu, &s_ingame.removebots );
	Menu_AddItem( &s_ingame.menu, &s_ingame.teamorders );
	Menu_AddItem( &s_ingame.menu, &s_ingame.setup );
	Menu_AddItem( &s_ingame.menu, &s_ingame.server );
	Menu_AddItem( &s_ingame.menu, &s_ingame.enableditems );
	Menu_AddItem( &s_ingame.menu, &s_ingame.restart );
	Menu_AddItem( &s_ingame.menu, &s_ingame.nextmap );
	Menu_AddItem( &s_ingame.menu, &s_ingame.resume );
	Menu_AddItem( &s_ingame.menu, &s_ingame.leave );
	Menu_AddItem( &s_ingame.menu, &s_ingame.quit );
}


/*
=================
InGame_Cache
=================
*/
void InGame_Cache( void ) {
	trap_R_RegisterShaderNoMip( INGAME_FRAME );
}



/*
=======================================================================

INGAME ESCAPE MENU, USING DYNAMIC MENU SYSTEM

=======================================================================
*/






// main dynamic in game menu
enum {
	IGM_CLOSE,
	IGM_START,
	IGM_BOTS,
	IGM_TEAMORDERS,
	IGM_SETUP,
	IGM_MAP,
	IGM_VOTE,
	IGM_CALLVOTE,
	IGM_EXIT
};



// callvote misc options
enum {
	CVM_NEXTMAP,
	CVM_MAPRESTART
};


// callvote options
enum {
	IGCV_KICK,
	IGCV_MAP,
	IGCV_LEADER,
	IGCV_GAMETYPE,
	IGCV_RULESET,	// RWA: ruleset vote (vq3/ta)
	IGCV_ABORT,	// RWA: abort vote (back to warmup)
	IGCV_MISC
};


// vote options
enum {
	IGV_YES,
	IGV_NO,
	IGV_TEAMYES,
	IGV_TEAMNO
};


// setup options
enum {
	IGS_PLAYER,
	IGS_MODEL,
	IGS_CONTROLS,
	IGS_OPTIONS,
	IGS_GRAPHICS,
	IGS_DISPLAY,
	IGS_SOUND,
	IGS_NETWORK
};


// join team options
enum {
	DM_START_SPECTATOR,
	DM_START_GAME,
	DM_START_RED,
	DM_START_BLUE,
	DM_START_AUTO,
	DM_START_FOLLOW1,
	DM_START_FOLLOW2,

	DM_START_MAX
};

static char* jointeam_cmd[DM_START_MAX] = {
	"spectator",	// DM_START_SPECTATOR
	"free",	// DM_START_GAME
	"red",	// DM_START_RED
	"blue",	// DM_START_BLUE
	"auto",	// DM_START_AUTO
	"follow1"	// DM_START_FOLLOW1
	"follow2"	// DM_START_FOLLOW2
};





/*
=================
InGameDynamic_Close
=================
*/
static void InGameDynamic_Close( void )
{
//	UI_PopMenu();
}





/*
=================
IG_FragLimit_Event
=================
*/
static void IG_FragLimit_Event( int index )
{
	int id;

	id = DynamicMenu_IdAtIndex(index);
	UI_ForceMenuOff();

	trap_Cmd_ExecuteText( EXEC_APPEND, va("callvote fraglimit %i\n",id));
}

// RWA: roundlimit vote for round-based modes
static void IG_RoundLimit_Event( int index )
{
	int id;

	id = DynamicMenu_IdAtIndex(index);
	UI_ForceMenuOff();

	trap_Cmd_ExecuteText( EXEC_APPEND, va("callvote roundlimit %i\n", id));
}

static void IG_RoundLimit_SubMenu( void )
{
	DynamicMenu_SubMenuInit();
	DynamicMenu_AddItem("5", 5, NULL, IG_RoundLimit_Event);
	DynamicMenu_AddItem("8", 8, NULL, IG_RoundLimit_Event);
	DynamicMenu_AddItem("10", 10, NULL, IG_RoundLimit_Event);
	DynamicMenu_AddItem("15", 15, NULL, IG_RoundLimit_Event);
	DynamicMenu_AddItem("20", 20, NULL, IG_RoundLimit_Event);
	DynamicMenu_FinishSubMenuInit();
}


/*
=================
IG_TimeLimit_Event
=================
*/
static void IG_TimeLimit_Event( int index )
{
	int id;

	id = DynamicMenu_IdAtIndex(index);
	UI_ForceMenuOff();

	trap_Cmd_ExecuteText( EXEC_APPEND, va("callvote timelimit %i\n",id));
}



/*
=================
IG_UseOldInGame_Event
=================
*/
static void IG_UseOldInGame_Event( int index )
{
	int id;
	char* s;

	id = DynamicMenu_IdAtIndex(index);
	InGameDynamic_Close();

	switch (id) {
	case ID_ADDBOTS:
	case ID_REMOVEBOTS:
	case ID_RESTART:
	case ID_LEAVEARENA:
	case ID_QUIT:
	case ID_ENABLEDITEMS:
	case ID_NEXTMAP:
		break;
	default:
		Com_Printf("IG_UseOldInGame_Event: unknown id (%i)", id);
		return;
	}

	InGame_EventHandler(id);
}




/*
=================
IG_Setup_Event
=================
*/
static void IG_Setup_Event( int index )
{
	int id;
	char* s;

	id = DynamicMenu_IdAtIndex(index);
	InGameDynamic_Close();

	switch (id) {
	case IGS_PLAYER:
		UI_PlayerSettingsMenu();
		break;
	case IGS_MODEL:
		UI_PlayerModelMenu();
		break;
	case IGS_CONTROLS:
		UI_ControlsMenu();
		break;
	case IGS_OPTIONS:
		UI_PreferencesMenu();
		break;
	case IGS_GRAPHICS:
		UI_GraphicsOptionsMenu();
		break;
	case IGS_DISPLAY:
		UI_DisplayOptionsMenu();
		break;
	case IGS_SOUND:
		UI_SoundOptionsMenu();
		break;
	case IGS_NETWORK:
		UI_NetworkOptionsMenu();
		break;
	default:
		Com_Printf("IG_Setup_Event: unknown id (%i)", id);
		return;
	}
}




/*
=================
IG_CallVoteMode_Event

RWA: id is an index into bg_modeTable[]
=================
*/
static void IG_CallVoteMode_Event( int index )
{
	int id;

	id = DynamicMenu_IdAtIndex(index);
	UI_ForceMenuOff();

	// RWA: callvote mode from the in-game menu
	if (id < 0 || id >= bg_numModes) {
		Com_Printf("IG_CallVoteMode_Event: unknown mode-id (%i)", id);
		return;
	}

	// RWA: callvote mode from the in-game menu
	trap_Cmd_ExecuteText( EXEC_APPEND, va("callvote mode %s\n", bg_modeTable[id].name));
}



// RWA: ruleset vote for the pickup modes (1v1, 2v2, mt, ffa, tdm, ft), warmup only
static void IG_CallVoteRuleset_Event( int index )
{
	int id;

	id = DynamicMenu_IdAtIndex(index);
	UI_ForceMenuOff();

	trap_Cmd_ExecuteText( EXEC_APPEND, va("callvote ruleset %s\n", id ? "ta" : "vq3"));
}

static void IG_CallVoteRuleset_SubMenu( void )
{
	char info[MAX_INFO_STRING];
	int depth;

	trap_GetConfigString( CS_SERVERINFO, info, sizeof(info) );

	DynamicMenu_SubMenuInit();
	DynamicMenu_AddItem("VQ3", 0, NULL, IG_CallVoteRuleset_Event);
	DynamicMenu_AddItem("Team Arena", 1, NULL, IG_CallVoteRuleset_Event);

	// RWA: grey the ruleset already in use
	depth = DynamicMenu_Depth();
	if (!Q_stricmp(Info_ValueForKey(info, "g_ruleset"), "ta"))
		DynamicMenu_SetFlags(depth, 1, QMF_GRAYED);
	else
		DynamicMenu_SetFlags(depth, 0, QMF_GRAYED);

	DynamicMenu_FinishSubMenuInit();
}

// RWA: qtrue in the pickup modes that follow g_ruleset
static qboolean IG_ModeFollowsRuleset( void )
{
	char info[MAX_INFO_STRING];
	const char *mode;

	trap_GetConfigString( CS_SERVERINFO, info, sizeof(info) );
	mode = Info_ValueForKey( info, "g_mode" );
	return (qboolean)( !Q_stricmp(mode, "1v1") || !Q_stricmp(mode, "2v2") ||
		!Q_stricmp(mode, "mt") || !Q_stricmp(mode, "ffa") ||
		!Q_stricmp(mode, "tdm") || !Q_stricmp(mode, "ft") );
}

/*
=================
IG_CallVoteMisc_Event
=================
*/
static void IG_CallVoteMisc_Event( int index )
{
	int id;
	char* s;

	id = DynamicMenu_IdAtIndex(index);
	UI_ForceMenuOff();

	switch (id) {
	case CVM_NEXTMAP:
		s = "nextmap";
		break;
	case CVM_MAPRESTART:
		s = "map_restart";
		break;
	default:
		Com_Printf("IG_CallVote_Event: unknown id (%i)", id);
		return;
	}

	trap_Cmd_ExecuteText( EXEC_APPEND, va("callvote %s\n",s));
}




/*
=================
IG_CallVote_Event
=================
*/
static void IG_CallVote_Event( int index )
{
	int id;
	char* s;

	id = DynamicMenu_IdAtIndex(index);
	InGameDynamic_Close();

	switch (id) {
	case IGCV_KICK:
		UI_RemoveBotsMenu(RBM_CALLVOTEKICK);
		break;
	case IGCV_MAP:
		UI_MapCallVote();
		break;
	case IGCV_LEADER:
		UI_RemoveBotsMenu(RBM_CALLVOTELEADER);
		break;
	case IGCV_ABORT:	// RWA
		UI_ForceMenuOff();
		trap_Cmd_ExecuteText( EXEC_APPEND, "callvote abort\n");
		break;
	default:
		Com_Printf("IG_CallVote_Event: unknown id (%i)", id);
		return;
	}
}




/*
=================
IG_Vote_Event
=================
*/
static void IG_Vote_Event( int index )
{
	int id;
	char* s;

	id = DynamicMenu_IdAtIndex(index);
	InGameDynamic_Close();

	switch (id) {
	case IGV_YES:
		s = "vote yes\n";
		break;
	case IGV_NO:
		s = "vote no\n";
		break;
	case IGV_TEAMYES:
		s = "teamvote yes\n";
		break;
	case IGV_TEAMNO:
		s = "teamvote yes\n";
		break;
	default:
		Com_Printf("IG_Vote_Event: unknown id (%i)", id);
		return;
	}

	trap_Cmd_ExecuteText( EXEC_APPEND, s);
}



/*
=================
IG_TeamOrders_Event
=================
*/
static void IG_TeamOrders_Event( int index )
{
	UI_PopMenu();
	UI_BotCommandMenu_f();
}


/*
=================
IG_Start_Event
=================
*/
static void IG_Start_Event( int index )
{
	int id;
	char* s;

	id = DynamicMenu_IdAtIndex(index);
	UI_ForceMenuOff();

	if (id < 0 || id >= DM_START_MAX) {
		Com_Printf("IG_Start_Event: unknown id (%i)", id);
		return;
	}

	trap_Cmd_ExecuteText( EXEC_APPEND, va("team %s\n", jointeam_cmd[id]));
}





/*
=================
IG_TimeLimit_SubMenu
=================
*/
static void IG_TimeLimit_SubMenu( void )
{
	int depth;

	DynamicMenu_SubMenuInit();

	DynamicMenu_AddItem("Unlimited", 0, NULL, IG_TimeLimit_Event);
	DynamicMenu_AddItem("5", 5, NULL, IG_TimeLimit_Event);
	DynamicMenu_AddItem("10", 10, NULL, IG_TimeLimit_Event);
	DynamicMenu_AddItem("15", 15, NULL, IG_TimeLimit_Event);
	DynamicMenu_AddItem("20", 20, NULL, IG_TimeLimit_Event);
	DynamicMenu_AddItem("25", 25, NULL, IG_TimeLimit_Event);
	DynamicMenu_AddItem("30", 30, NULL, IG_TimeLimit_Event);
	DynamicMenu_AddItem("45", 45, NULL, IG_TimeLimit_Event);
	DynamicMenu_AddItem("60", 60, NULL, IG_TimeLimit_Event);

	DynamicMenu_FinishSubMenuInit();
}



/*
=================
IG_FragLimit_SubMenu
=================
*/
static void IG_FragLimit_SubMenu( void )
{
	int depth;

	DynamicMenu_SubMenuInit();

	DynamicMenu_AddItem("Unlimited", 0, NULL, IG_FragLimit_Event);
	DynamicMenu_AddItem("10", 10, NULL, IG_FragLimit_Event);
	DynamicMenu_AddItem("15", 15, NULL, IG_FragLimit_Event);
	DynamicMenu_AddItem("20", 20, NULL, IG_FragLimit_Event);
	DynamicMenu_AddItem("30", 30, NULL, IG_FragLimit_Event);
	DynamicMenu_AddItem("40", 40, NULL, IG_FragLimit_Event);
	DynamicMenu_AddItem("50", 50, NULL, IG_FragLimit_Event);
	DynamicMenu_AddItem("75", 75, NULL, IG_FragLimit_Event);
	DynamicMenu_AddItem("100", 100, NULL, IG_FragLimit_Event);

	DynamicMenu_FinishSubMenuInit();
}


/*
=================
IG_Map_SubMenu
=================
*/
static void IG_Map_SubMenu( void )
{
	int depth;

	DynamicMenu_SubMenuInit();

	DynamicMenu_AddItem("Restart map", ID_RESTART, NULL, IG_UseOldInGame_Event);
	DynamicMenu_AddItem("Disable Items", ID_ENABLEDITEMS, NULL, IG_UseOldInGame_Event);
	DynamicMenu_AddItem("Next map", ID_NEXTMAP, NULL, IG_UseOldInGame_Event);

	depth = DynamicMenu_Depth();
	if (trap_Cvar_VariableValue("g_gametype") == GT_SINGLE_PLAYER) {
		DynamicMenu_SetFlags(depth, ID_NEXTMAP, QMF_GRAYED);
		DynamicMenu_SetFlags(depth, ID_ENABLEDITEMS, QMF_GRAYED);
	}

	DynamicMenu_FinishSubMenuInit();
}



/*
=================
IG_VoteTypeAllowed

RWA: is this /callvote type in CS_AVAILVOTES? An empty string (an older
server that does not set the configstring) means every type.
=================
*/
static qboolean IG_VoteTypeAllowed( const char *type )
{
	char avail[MAX_INFO_STRING];

	trap_GetConfigString( CS_AVAILVOTES, avail, sizeof(avail) );
	if ( !avail[0] ) {
		return qtrue;
	}
	return BG_ModeListHas( avail, type );
}


/*
=================
IG_CallVoteMisc_SubMenu
=================
*/
static void IG_CallVoteMisc_SubMenu( void )
{
	DynamicMenu_SubMenuInit();

	if (IG_VoteTypeAllowed("nextmap"))	// RWA
		DynamicMenu_AddItem("Next map", CVM_NEXTMAP, NULL, IG_CallVoteMisc_Event);
	if (IG_VoteTypeAllowed("map_restart"))	// RWA
		DynamicMenu_AddItem("Map restart", CVM_MAPRESTART, NULL, IG_CallVoteMisc_Event);
	if (IG_VoteTypeAllowed("timelimit"))	// RWA
		DynamicMenu_AddItem("Timelimit", 0, IG_TimeLimit_SubMenu, NULL);

	{
		char info[MAX_INFO_STRING];
		const bg_mode_t *cm;

		trap_GetConfigString( CS_SERVERINFO, info, sizeof(info) );
		cm = BG_RulesForMode( Info_ValueForKey( info, "g_mode" ), atoi( Info_ValueForKey( info, "g_gametype" ) ) );
		if ( cm->roundBased ) {
			if ( IG_VoteTypeAllowed("roundlimit") ) {	// RWA
				DynamicMenu_AddItem("RoundLimit", 0, IG_RoundLimit_SubMenu, NULL);
			}
		} else if (RWA_GT_CAPTURELIMITED((int)trap_Cvar_VariableValue("g_gametype"))) {
			// No CTF caplimit, callvote doesn't support it
		} else if (IG_VoteTypeAllowed("fraglimit")) {	// RWA
			DynamicMenu_AddItem("FragLimit", 0, IG_FragLimit_SubMenu, NULL);
		}
	}

	DynamicMenu_FinishSubMenuInit();
}



/*
=================
IG_CallVoteMode_SubMenu

RWA: one item per mode the server lets players vote for (available and in
server_availableModes / CS_AVAILMODES). The running mode is greyed.
=================
*/
static void IG_CallVoteMode_SubMenu( void )
{
	char info[MAX_INFO_STRING];
	char avail[MAX_INFO_STRING];
	char current[32];
	int i;
	int depth;
	const char* icon;

	// RWA: server_availableModes is no longer in serverinfo
	trap_GetConfigString( CS_AVAILMODES, avail, sizeof(avail) );
	trap_GetConfigString( CS_SERVERINFO, info, sizeof(info) );
	Q_strncpyz( current, Info_ValueForKey( info, "g_mode" ), sizeof(current) );

	DynamicMenu_SubMenuInit();

	depth = DynamicMenu_Depth();
	// RWA: list only modes in server_availableModes
	for (i = 0; i < bg_numModes; i++) {
		if (!bg_modeTable[i].available || !BG_ModeListHas(avail, bg_modeTable[i].name))
			continue;

		icon = UIE_DefaultIconFromGameType(bg_modeTable[i].gametype);

		DynamicMenu_AddIconItem(bg_modeTable[i].title, i,
			icon, NULL, IG_CallVoteMode_Event);

		if (!Q_stricmp(bg_modeTable[i].name, current))
			DynamicMenu_SetFlags(depth, i, QMF_GRAYED);
	}

	DynamicMenu_FinishSubMenuInit();
}



/*
=================
IG_CallVote_SubMenu
=================
*/
static void IG_CallVote_SubMenu( void )
{
	int team;
	int depth;

	team = UI_CurrentPlayerTeam();

	DynamicMenu_SubMenuInit();

	depth = DynamicMenu_Depth();
	if (IG_VoteTypeAllowed("kick"))	// RWA
		DynamicMenu_AddItem("Kick", IGCV_KICK, NULL, IG_CallVote_Event);
	if (IG_VoteTypeAllowed("map"))	// RWA
		DynamicMenu_AddItem("Map", IGCV_MAP, NULL, IG_CallVote_Event);
	DynamicMenu_AddItem("Leader", IGCV_LEADER, NULL, IG_CallVote_Event);	// RWA: callteamvote, not this list
	if (IG_VoteTypeAllowed("mode"))	// RWA
		DynamicMenu_AddItem("Mode", IGCV_GAMETYPE, IG_CallVoteMode_SubMenu, NULL);	// RWA: mode vote replaces gametype vote
	// RWA: ruleset vote, only in modes that follow g_ruleset; greyed outside warmup
	if (IG_VoteTypeAllowed("ruleset") && IG_ModeFollowsRuleset()) {
		char warm[16];

		DynamicMenu_AddItem("Ruleset", IGCV_RULESET, IG_CallVoteRuleset_SubMenu, NULL);
		trap_GetConfigString( CS_WARMUP, warm, sizeof(warm) );
		if (!atoi(warm))
			DynamicMenu_SetFlags(depth, IGCV_RULESET, QMF_GRAYED);
	}
	// RWA: abort vote, only when server_availableVotes lists abort; greyed in warmup
	if (IG_VoteTypeAllowed("abort")) {
		char warm[16];

		DynamicMenu_AddItem("Abort", IGCV_ABORT, NULL, IG_CallVote_Event);
		trap_GetConfigString( CS_WARMUP, warm, sizeof(warm) );
		if (atoi(warm))
			DynamicMenu_SetFlags(depth, IGCV_ABORT, QMF_GRAYED);
	}
	if (IG_VoteTypeAllowed("nextmap") || IG_VoteTypeAllowed("map_restart")
		|| IG_VoteTypeAllowed("timelimit")
		|| (!RWA_GT_CAPTURELIMITED((int)trap_Cvar_VariableValue("g_gametype"))
			&& IG_VoteTypeAllowed("fraglimit"))) {	// RWA: skip Misc if it would be empty
		DynamicMenu_AddItem("Misc", 0, IG_CallVoteMisc_SubMenu, NULL);
	}

	if (team == TEAM_SPECTATOR || team == TEAM_FREE) {
		DynamicMenu_SetFlags(depth, IGCV_LEADER, QMF_GRAYED);
	}

	DynamicMenu_FinishSubMenuInit();
}



/*
=================
IG_Vote_SubMenu
=================
*/
static void IG_Vote_SubMenu( void )
{
	DynamicMenu_SubMenuInit();

	DynamicMenu_AddItem("Yes", IGV_YES, NULL, IG_Vote_Event);
	DynamicMenu_AddItem("No", IGV_NO, NULL, IG_Vote_Event);
	DynamicMenu_AddItem("Team Yes", IGV_TEAMYES, NULL, IG_Vote_Event);
	DynamicMenu_AddItem("Team No", IGV_TEAMNO, NULL, IG_Vote_Event);

	DynamicMenu_FinishSubMenuInit();
}



/*
=================
IG_Setup_SubMenu
=================
*/
static void IG_Setup_SubMenu( void )
{
	DynamicMenu_SubMenuInit();

	DynamicMenu_AddItem("Player", IGS_PLAYER, NULL, IG_Setup_Event);
	DynamicMenu_AddItem("Model", IGS_MODEL, NULL, IG_Setup_Event);
	DynamicMenu_AddItem("Controls", IGS_CONTROLS, NULL, IG_Setup_Event);
	DynamicMenu_AddItem("Preferences", IGS_OPTIONS, NULL, IG_Setup_Event);
	DynamicMenu_AddItem("System", IGS_GRAPHICS, NULL, IG_Setup_Event);	// RWA: one System page (video, sound, network)

	DynamicMenu_FinishSubMenuInit();
}



/*
=================
IG_AddBot_SubMenu
=================
*/
static void IG_AddBot_SubMenu( void )
{
	DynamicMenu_SubMenuInit();

	DynamicMenu_AddItem("Add bot", ID_ADDBOTS, NULL, IG_UseOldInGame_Event);
	DynamicMenu_AddItem("Remove bot", ID_REMOVEBOTS, NULL, IG_UseOldInGame_Event);

	DynamicMenu_FinishSubMenuInit();
}





/*
=================
IG_Exit_SubMenu
=================
*/
static void IG_Exit_SubMenu( void )
{
	DynamicMenu_SubMenuInit();

	DynamicMenu_AddItem("Quit", ID_QUIT, NULL, IG_UseOldInGame_Event);
	DynamicMenu_AddItem("Main Menu", ID_LEAVEARENA, NULL, IG_UseOldInGame_Event);

	DynamicMenu_FinishSubMenuInit();
}




/*
=================
IG_Start_SubMenu
=================
*/
static void IG_Start_SubMenu( void )
{
	int depth;
	int gametype;

	gametype = trap_Cvar_VariableValue("g_gametype");

	DynamicMenu_SubMenuInit();

	DynamicMenu_AddItem("Spectate", DM_START_SPECTATOR, NULL, IG_Start_Event);
	DynamicMenu_AddIconItem("Join Game", DM_START_GAME, "menu/medals/medal_gauntlet", NULL, IG_Start_Event);
	DynamicMenu_AddIconItem("Join Red", DM_START_RED, "uie_icons/iconf_red", NULL, IG_Start_Event);
	DynamicMenu_AddIconItem("Join Blue", DM_START_BLUE, "uie_icons/iconf_blu", NULL, IG_Start_Event);
	DynamicMenu_AddIconItem("Auto Join", DM_START_AUTO, "menu/medals/medal_capture", NULL, IG_Start_Event);
	DynamicMenu_AddItem("Follow #1", DM_START_FOLLOW1, NULL, IG_Start_Event);
	DynamicMenu_AddItem("Follow #2", DM_START_FOLLOW2, NULL, IG_Start_Event);

	depth = DynamicMenu_Depth();
	if (gametype < GT_TEAM) {
		DynamicMenu_SetFlags(depth, DM_START_RED, QMF_GRAYED);
		DynamicMenu_SetFlags(depth, DM_START_BLUE, QMF_GRAYED);
		DynamicMenu_SetFlags(depth, DM_START_AUTO, QMF_GRAYED);
	}
	else {
		DynamicMenu_SetFlags(depth, DM_START_GAME, QMF_GRAYED);
	}

	if (UI_CurrentPlayerTeam() == TEAM_SPECTATOR) {
		DynamicMenu_SetFlags(depth, DM_START_SPECTATOR, QMF_GRAYED);
	}

	DynamicMenu_FinishSubMenuInit();
}




/*
=================
IG_Close_Event
=================
*/
static void IG_Close_Event( int index )
{
	UI_ForceMenuOff();
}



/*
=================
InGameDynamic_InitPrimaryMenu
=================
*/
static void InGameDynamic_InitPrimaryMenu( void )
{
	int depth;
	int gametype;
	int team;
	qboolean localserver;

	team = UI_CurrentPlayerTeam();
	gametype = trap_Cvar_VariableValue("g_gametype");

	DynamicMenu_SubMenuInit();

	DynamicMenu_AddItem("Close!", IGM_CLOSE, NULL, IG_Close_Event);
	DynamicMenu_AddItem("Start", IGM_START, IG_Start_SubMenu, NULL);
	DynamicMenu_AddItem("Bots", IGM_BOTS, IG_AddBot_SubMenu, NULL);
	DynamicMenu_AddItem("Team Orders", IGM_TEAMORDERS, NULL, IG_TeamOrders_Event);
	DynamicMenu_AddItem("Setup", IGM_SETUP, IG_Setup_SubMenu, NULL);
	DynamicMenu_AddItem("Map", IGM_MAP, IG_Map_SubMenu, NULL);
	DynamicMenu_AddItem("Vote", IGM_VOTE, IG_Vote_SubMenu, NULL);
	DynamicMenu_AddItem("Call Vote", IGM_CALLVOTE, IG_CallVote_SubMenu, NULL);
	DynamicMenu_AddItem("Exit!", IGM_EXIT, IG_Exit_SubMenu, NULL);

	depth = DynamicMenu_Depth();
	gametype = trap_Cvar_VariableValue("g_gametype");
	if (gametype < GT_TEAM || team == TEAM_SPECTATOR) {
		DynamicMenu_SetFlags(depth, IGM_TEAMORDERS, QMF_GRAYED);
	}

	localserver = trap_Cvar_VariableValue( "sv_running" );
	if( !localserver) {
		DynamicMenu_SetFlags(depth, IGM_MAP, QMF_GRAYED);
	}

	if (gametype == GT_SINGLE_PLAYER || team == TEAM_SPECTATOR) {
		DynamicMenu_SetFlags(depth, IGM_CALLVOTE, QMF_GRAYED);
		DynamicMenu_SetFlags(depth, IGM_VOTE, QMF_GRAYED);
	}

	if (!localserver || !trap_Cvar_VariableValue( "bot_enable" ) || (gametype == GT_SINGLE_PLAYER)) {
		DynamicMenu_SetFlags(depth, IGM_BOTS, QMF_GRAYED);
	}

	DynamicMenu_AddBackground(INGAME_FRAME);

	DynamicMenu_FinishSubMenuInit();
}




/*
=================
UI_InGameDynamic
=================
*/
void UI_InGameDynamic( void )
{
	DynamicMenu_MenuInit(qfalse, qtrue);
	InGameDynamic_InitPrimaryMenu();
}




/*
=================
UI_InGameMenu
=================
*/
void UI_InGameMenu( void )
{
	// RWA: a game started from Practice gets the Practice Esc menu
	if ( trap_Cvar_VariableValue( "ui_practice" ) && trap_Cvar_VariableValue( "sv_running" ) ) {
		UI_PracticeInGameMenu();
		return;
	}

	if (uie_ingame_dynamicmenu.integer) {
		UI_InGameDynamic();
	}
	else {
		// force as top level menu
		uis.menusp = 0;

		// set menu cursor to a nice location
		uis.cursorx = 319;
		uis.cursory = 80;

		InGame_MenuInit();
		UI_PushMenu( &s_ingame.menu );
	}
}






/*
=======================================================================

RWA: PRACTICE ESC MENU

A game started from the Practice menu gets this shorter Esc menu: Resume
Game, Change Gametype (back to the Practice grid), Restart Arena, Next Map,
Team Orders (team modes), Setup, Leave Arena and Exit Game. Start, the bot
menus, Server Info, Disable Items and voting are only hidden here; every
other game keeps the full Esc menu.

=======================================================================
*/

#define ID_PRACTICE_CHANGEMODE	40	// RWA
#define PRACTICE_IG_MAXITEMS	8	// RWA
#define PRACTICE_IG_W			280	// RWA: panel width
#define PRACTICE_IG_SPACING		28	// RWA

typedef struct {	// RWA
	menuframework_s	menu;
	menutext_s		items[PRACTICE_IG_MAXITEMS];
	int				numItems;
	int				panelTop;
	int				panelBottom;
} practiceInGame_t;

static practiceInGame_t s_practiceInGame;	// RWA

/*
=================
PracticeInGame_Event

RWA
=================
*/
static void PracticeInGame_Event( void *ptr, int event ) {
	int id;

	if ( event != QM_ACTIVATED ) {
		return;
	}

	id = ( (menucommon_s *)ptr )->id;
	switch ( id ) {
	case ID_PRACTICE_CHANGEMODE:
		UI_PracticeMenu();
		break;

	case ID_LEAVEARENA:
		trap_Cvar_Set( "ui_practice", "0" );
		UI_PracticeRestorePool();	// RWA: put the server's pool settings back
		InGame_EventHandler( id );
		break;

	default:
		InGame_EventHandler( id );
		break;
	}
}

/*
=================
PracticeInGame_Draw

RWA
=================
*/
static void PracticeInGame_Draw( void ) {
	float x;

	x = ( SCREEN_WIDTH - PRACTICE_IG_W ) / 2;
	UI_RWA_DrawPanel( x, s_practiceInGame.panelTop, PRACTICE_IG_W, s_practiceInGame.panelBottom - s_practiceInGame.panelTop );
	UI_DrawProportionalString( SCREEN_WIDTH / 2, s_practiceInGame.panelTop + 12, "PRACTICE", UI_CENTER, rwa_headerColor );
	UI_FillRect( x + 30, s_practiceInGame.panelTop + 42, PRACTICE_IG_W - 60, 1, rwa_headerColor );

	Menu_Draw( &s_practiceInGame.menu );
}

/*
=================
PracticeInGame_AddItem

RWA
=================
*/
static void PracticeInGame_AddItem( const char *text, int id, int flags ) {
	menutext_s	*t;
	int			y;

	if ( s_practiceInGame.numItems >= PRACTICE_IG_MAXITEMS ) {
		return;
	}

	y = s_practiceInGame.panelTop + 56 + s_practiceInGame.numItems * PRACTICE_IG_SPACING;
	t = &s_practiceInGame.items[ s_practiceInGame.numItems++ ];
	t->generic.type = MTYPE_PTEXT;
	t->generic.flags = QMF_CENTER_JUSTIFY | QMF_PULSEIFFOCUS | flags;
	t->generic.x = SCREEN_WIDTH / 2;
	t->generic.y = y;
	t->generic.id = id;
	t->generic.callback = PracticeInGame_Event;
	t->string = (char *)text;
	t->color = color_white;
	t->style = UI_CENTER | UI_SMALLFONT;
	Menu_AddItem( &s_practiceInGame.menu, t );
}

/*
=================
UI_PracticeInGameMenu

RWA
=================
*/
void UI_PracticeInGameMenu( void ) {
	qboolean	team;
	int			rows;

	memset( &s_practiceInGame, 0, sizeof( s_practiceInGame ) );
	InGame_Cache();

	s_practiceInGame.menu.wrapAround = qtrue;
	s_practiceInGame.menu.fullscreen = qfalse;
	s_practiceInGame.menu.draw = PracticeInGame_Draw;

	team = ( trap_Cvar_VariableValue( "g_gametype" ) >= GT_TEAM );
	rows = team ? 8 : 7;
	s_practiceInGame.panelTop = ( SCREEN_HEIGHT - ( 56 + rows * PRACTICE_IG_SPACING + 12 ) ) / 2;
	s_practiceInGame.panelBottom = s_practiceInGame.panelTop + 56 + rows * PRACTICE_IG_SPACING + 12;

	PracticeInGame_AddItem( "RESUME GAME", ID_RESUME, 0 );
	PracticeInGame_AddItem( "CHANGE GAMETYPE", ID_PRACTICE_CHANGEMODE, 0 );
	PracticeInGame_AddItem( "RESTART ARENA", ID_RESTART, 0 );
	PracticeInGame_AddItem( "NEXT MAP", ID_NEXTMAP, 0 );
	if ( team ) {
		PracticeInGame_AddItem( "TEAM ORDERS", ID_TEAMORDERS,
			( UI_CurrentPlayerTeam() == TEAM_SPECTATOR ) ? QMF_GRAYED : 0 );
	}
	PracticeInGame_AddItem( "SETUP", ID_SETUP, 0 );
	PracticeInGame_AddItem( "LEAVE ARENA", ID_LEAVEARENA, 0 );
	PracticeInGame_AddItem( "EXIT GAME", ID_QUIT, 0 );

	// force as top level menu
	uis.menusp = 0;
	uis.cursorx = 319;
	uis.cursory = s_practiceInGame.panelTop + 60;

	UI_PushMenu( &s_practiceInGame.menu );
}


/*
=======================================================================

INGAME DYNAMIC BOT COMMAND MENU

=======================================================================
*/


// stores current gametype for fast access by menus
static int botcommandmenu_gametype = 0;



enum {
	COM_WHOLEADER,
	COM_IAMLEADER,
	COM_QUITLEADER,
	COM_MYTASK
} commandId;


static char* commandString[] = {
	"Who is the leader", // COM_WHOLEADER
	"I am the leader",	// COM_IAMLEADER
	"I quit being the leader",	// COM_QUITLEADER
	"What is my job",	// COM_MYTASK
	0
};


enum {
	BC_NULL,
	BC_FOLLOW,
	BC_HELP,
	BC_GET,
	BC_PATROL,
	BC_CAMP,
	BC_HUNT,
	BC_DISMISS,
	BC_REPORT,
	BC_POINT,
	BC_GETFLAG,
	// RWA: bot orders: Escort the Carrier added
	BC_DEFENDBASE,
	BC_ATTACKENEMYBASE,
	BC_HARVEST,
	BC_ESCORT,
	BC_RETURNFLAG
} botCommandId;


static char* botCommandStrings[] = {
	"", // BC_NULL
	"%s follow %s", // BC_FOLLOW
	"%s help %s", // BC_HELP
	"%s get %s", // BC_GET
	"%s patrol from %s to %s", // BC_PATROL
	"%s camp %s", // BC_CAMP
	"%s kill %s", // BC_HUNT
	"%s dismissed", // BC_DISMISS
	"%s report", // BC_REPORT
	"%s lead the way", // BC_POINT
	"%s get the flag",	// BC_GETFLAG
	"%s defend the base",	// BC_DEFENDBASE
	// RWA: bot orders: Escort the Carrier added
	"%s attack the enemy base",	// BC_ATTACKENEMYBASE
	"%s harvest",	// BC_HARVEST
	"%s escort the flag carrier",	// BC_ESCORT (team chat, bots escort the carrier)	// RWA: was a voice chat order
	"%s return the flag",	// BC_RETURNFLAG
	0
};







/*
=================
BotCommand_MenuClose
=================
*/
void BotCommand_MenuClose( void )
{
	if (uie_autoclosebotmenu.integer)
		UI_PopMenu();
}





/*
=================
DM_BotPlayerTarget_Event

Issues a command to a bot that needs a target
Assumes index is the object, parent is the command,
and parent of parent is the bot
=================
*/
static void DM_BotPlayerTarget_Event( int index)
{
	int depth;
	int bot, cmd;
	const char* s;

	depth = DynamicMenu_DepthOfIndex(index);

	if (depth != DynamicMenu_Depth() || depth < 3)
	{
		Com_Printf("BotPlayerTarget_Event: index %i at wrong depth (%i)\n", index, depth);
		BotCommand_MenuClose();
		return;
	}

	// validate command
	cmd = DynamicMenu_ActiveIdAtDepth(depth - 1);
	switch (cmd) {
	case BC_FOLLOW:
	case BC_HELP:
	case BC_HUNT:
		break;
	default:
		Com_Printf("BotPlayerTarget_Event: unknown command id %i\n", cmd);
		BotCommand_MenuClose();
		return;
	};

	// get the parent bot, insert it and item into command string
	bot = DynamicMenu_ActiveIndexAtDepth(depth - 2);
	s = va(botCommandStrings[cmd], DynamicMenu_StringAtIndex(bot),
		DynamicMenu_StringAtIndex(index));

	// issue the command
	BotCommand_MenuClose();
	trap_Cmd_ExecuteText( EXEC_APPEND, va("say_team \"%s\"\n", s));
}





/*
=================
DM_BotItemItemTarget_Event

Issues a command to a bot that needs two targets
Assumes index and parent are the objects, grandparent
is the command, and great-grandparent is the bot
=================
*/
static void DM_BotItemItemTarget_Event( int index)
{
	int depth;
	int bot, cmd, item, item2;
	const char* s;

	depth = DynamicMenu_DepthOfIndex(index);

	if (depth != DynamicMenu_Depth() || depth < 4)
	{
		Com_Printf("BotItemItemTarget_Event: index %i at wrong depth (%i)\n", index, depth);
		BotCommand_MenuClose();
		return;
	}

	// validate command
	cmd = DynamicMenu_ActiveIdAtDepth(depth - 2);
	switch (cmd) {
	case BC_PATROL:
		break;
	default:
		Com_Printf("BotItemItemTarget_Event: unknown command id %i\n", cmd);
		BotCommand_MenuClose();
		return;
	};

	// get the parent bot, insert it and item into command string
	bot = DynamicMenu_ActiveIndexAtDepth( depth - 3 );
	item = DynamicMenu_ActiveIdAtDepth(depth - 1);
	item2 = DynamicMenu_IdAtIndex(index);

	s = va(botCommandStrings[cmd], DynamicMenu_StringAtIndex(bot),
		DynamicMenu_ItemShortname(item), DynamicMenu_ItemShortname(item2));

	// issue the command
	BotCommand_MenuClose();
	trap_Cmd_ExecuteText( EXEC_APPEND, va("say_team \"%s\"\n", s));
}




/*
=================
DM_BotItemTarget_Event

Issues a command to a bot that needs a target
Assumes index is the object, parent is the command,
and parent of parent is the bot
=================
*/
static void DM_BotItemTarget_Event( int index)
{
	int depth;
	int bot, cmd, item;
	const char* s;
	const char* item_str;

	depth = DynamicMenu_DepthOfIndex(index);

	if (depth != DynamicMenu_Depth() || depth < 3)
	{
		Com_Printf("BotItemTarget_Event: index %i at wrong depth (%i)\n", index, depth);
		BotCommand_MenuClose();
		return;
	}

	// validate command
	cmd = DynamicMenu_ActiveIdAtDepth(depth - 1);
	switch (cmd) {
	case BC_GET:
	case BC_CAMP:
		break;
	default:
		Com_Printf("BotItemTarget_Event: unknown command id %i\n", cmd);
		BotCommand_MenuClose();
		return;
	};

	// get the parent bot, insert it and item into command string
	bot = DynamicMenu_ActiveIndexAtDepth(depth - 2);
	item = DynamicMenu_IdAtIndex(index);
	if (item < 0)
		item_str = DynamicMenu_StringAtIndex(index);
	else
		item_str = DynamicMenu_ItemShortname(item);

	s = va(botCommandStrings[cmd], DynamicMenu_StringAtIndex(bot), item_str);

	// issue the command
	BotCommand_MenuClose();
	trap_Cmd_ExecuteText( EXEC_APPEND, va("say_team \"%s\"\n", s));
}




/*
=================
DM_BotCommand_Event

Issues a command to a bot
=================
*/
static void DM_BotCommand_Event( int index )
{
	int depth;
	int bot, cmd;
	const char* s;

	depth = DynamicMenu_DepthOfIndex(index);

	if (depth != DynamicMenu_Depth() || depth < 2)
	{
		Com_Printf("BotCommand_Event: index %i at wrong depth (%i)\n", index, depth);
		BotCommand_MenuClose();
		return;
	}

	// validate command
	cmd = DynamicMenu_IdAtIndex(index);
	switch (cmd) {
	case BC_DISMISS:
	case BC_REPORT:
	case BC_POINT:
	case BC_GETFLAG:
	case BC_DEFENDBASE:
	// RWA: bot orders: Escort the Carrier added
	case BC_ATTACKENEMYBASE:
	case BC_HARVEST:
	case BC_RETURNFLAG:
	case BC_ESCORT:	// RWA: team chat "%s escort the flag carrier" (was a voice chat order)
		break;
	default:
		Com_Printf("BotCommand_Event: unknown command (%i)\n", cmd);
		BotCommand_MenuClose();
		return;
	};

	// get the parent bot name, insert into command string
	bot = DynamicMenu_ActiveIndexAtDepth(depth - 1);
	s = va(botCommandStrings[cmd], DynamicMenu_StringAtIndex(bot));

	// issue the command
	BotCommand_MenuClose();
	trap_Cmd_ExecuteText( EXEC_APPEND, va("say_team \"%s\"\n", s));
}





/*
=================
DM_Command_Event

Issues a command without target
=================
*/
static void DM_Command_Event( int index )
{
	int depth;
	int cmd;
	const char* s;

	depth = DynamicMenu_DepthOfIndex(index);

	if (depth != DynamicMenu_Depth())
	{
		Com_Printf("Command_Event: index %i at wrong depth (%i)\n", index, depth);
		BotCommand_MenuClose();
		return;
	}

	// validate command
	cmd = DynamicMenu_IdAtIndex(index);
	switch (cmd) {
	case COM_WHOLEADER:
	case COM_IAMLEADER:
	case COM_QUITLEADER:
	case COM_MYTASK:
		break;
	default:
		Com_Printf("Command_Event: unknown command (%i)\n", cmd);
		BotCommand_MenuClose();
		return;
	};

	// issue the command
	BotCommand_MenuClose();
	trap_Cmd_ExecuteText( EXEC_APPEND, va("say_team \"%s\"\n", commandString[cmd]));
}



/*
=================
DM_Close_Event
=================
*/
static void DM_Close_Event( int index )
{
	UI_PopMenu();
}





/*
=================
DM_TeamList_SubMenu
=================
*/
static void DM_TeamList_SubMenu( void )
{
	DynamicMenu_SubMenuInit();

	DynamicMenu_AddItem("me", 0, NULL, DM_BotPlayerTarget_Event);
	DynamicMenu_AddListOfPlayers(PT_FRIENDLY|PT_EXCLUDEGRANDPARENT, NULL, DM_BotPlayerTarget_Event);

	DynamicMenu_FinishSubMenuInit();
}




/*
=================
DM_ItemList2_SubMenu
=================
*/
static void DM_ItemPatrol2_SubMenu( void )
{
	int exclude;
	int index;
	int depth;

	DynamicMenu_SubMenuInit();

	depth = DynamicMenu_Depth() - 1;
	exclude = DynamicMenu_ActiveIdAtDepth(depth);
//	index = s_dynamic.active[depth - 1];	// previous menu level
//	exclude = s_dynamic.data[index].id;
	DynamicMenu_AddListOfItems(exclude, NULL, DM_BotItemItemTarget_Event);

	DynamicMenu_FinishSubMenuInit();
}





/*
=================
DM_ItemPatrol_SubMenu
=================
*/
static void DM_ItemPatrol_SubMenu( void )
{
	DynamicMenu_SubMenuInit();
	DynamicMenu_AddListOfItems(-1, DM_ItemPatrol2_SubMenu, NULL);
	DynamicMenu_FinishSubMenuInit();
}





/*
=================
DM_CampItemList_SubMenu
=================
*/
static void DM_CampItemList_SubMenu( void )
{
	DynamicMenu_SubMenuInit();
	DynamicMenu_AddItem("here", -1, NULL, DM_BotItemTarget_Event);
	DynamicMenu_AddItem("there", -1, NULL, DM_BotItemTarget_Event);
	DynamicMenu_AddListOfItems(-1, NULL, DM_BotItemTarget_Event);
	DynamicMenu_FinishSubMenuInit();
}







/*
=================
DM_ItemList_SubMenu
=================
*/
static void DM_ItemList_SubMenu( void )
{
	DynamicMenu_SubMenuInit();
	DynamicMenu_AddListOfItems(-1, NULL, DM_BotItemTarget_Event);
	DynamicMenu_FinishSubMenuInit();
}





/*
=================
DM_EnemyList_SubMenu
=================
*/
static void DM_EnemyList_SubMenu( void )
{
	DynamicMenu_SubMenuInit();
	DynamicMenu_AddListOfPlayers(PT_ENEMY, NULL, DM_BotPlayerTarget_Event);
	DynamicMenu_FinishSubMenuInit();
}



/*
=================
DM_CommandList_SubMenu
=================
*/
static void DM_CommandList_SubMenu( void )
{
	DynamicMenu_SubMenuInit();

	DynamicMenu_AddItem("Report", BC_REPORT, NULL, DM_BotCommand_Event);
	DynamicMenu_AddItem("Help", BC_HELP, DM_TeamList_SubMenu, NULL);

	// team orders for the game type (TDM has only the general orders below)
	// RWA: team orders by gametype
	switch (botcommandmenu_gametype) {
	case GT_CTF:
		DynamicMenu_AddItem("Capture Flag", BC_GETFLAG, NULL, DM_BotCommand_Event);
		DynamicMenu_AddItem("Defend Base", BC_DEFENDBASE, NULL, DM_BotCommand_Event);
		DynamicMenu_AddItem("Escort the Carrier", BC_ESCORT, NULL, DM_BotCommand_Event);
		DynamicMenu_AddItem("Retrieve Our Flag", BC_RETURNFLAG, NULL, DM_BotCommand_Event);
		break;
	case GT_1FCTF:
		DynamicMenu_AddItem("Capture Flag", BC_GETFLAG, NULL, DM_BotCommand_Event);
		DynamicMenu_AddItem("Defend Base", BC_DEFENDBASE, NULL, DM_BotCommand_Event);
		DynamicMenu_AddItem("Escort the Carrier", BC_ESCORT, NULL, DM_BotCommand_Event);
		break;
	case GT_OBELISK:
		DynamicMenu_AddItem("Attack Enemy Base", BC_ATTACKENEMYBASE, NULL, DM_BotCommand_Event);
		DynamicMenu_AddItem("Defend Base", BC_DEFENDBASE, NULL, DM_BotCommand_Event);
		break;
	case GT_HARVESTER:
		DynamicMenu_AddItem("Harvest", BC_HARVEST, NULL, DM_BotCommand_Event);
		DynamicMenu_AddItem("Defend Base", BC_DEFENDBASE, NULL, DM_BotCommand_Event);
		break;
	default:
		break;
	}

	DynamicMenu_AddItem("Follow", BC_FOLLOW, DM_TeamList_SubMenu, NULL);
	DynamicMenu_AddItem("Get", BC_GET, DM_ItemList_SubMenu, NULL);
	DynamicMenu_AddItem("Patrol", BC_PATROL, DM_ItemPatrol_SubMenu, NULL);
	DynamicMenu_AddItem("Camp", BC_CAMP, DM_CampItemList_SubMenu, NULL);
	DynamicMenu_AddItem("Hunt", BC_HUNT, DM_EnemyList_SubMenu, NULL);
	DynamicMenu_AddItem("Point+", BC_POINT, NULL, DM_BotCommand_Event);
	DynamicMenu_AddItem("Dismiss", BC_DISMISS, NULL, DM_BotCommand_Event);

	DynamicMenu_FinishSubMenuInit();
}



/*
=================
BotCommand_InitPrimaryMenu
=================
*/
static void BotCommand_InitPrimaryMenu( void )
{
	DynamicMenu_SubMenuInit();

	DynamicMenu_AddItem("Close!", 0, NULL, DM_Close_Event);
	DynamicMenu_AddItem("Everyone", 0, DM_CommandList_SubMenu, NULL);
	DynamicMenu_AddListOfPlayers(PT_FRIENDLY|PT_BOTONLY, DM_CommandList_SubMenu, NULL);
	DynamicMenu_AddItem("Leader?", COM_WHOLEADER, NULL, DM_Command_Event);

	// RWA: team orders by gametype
	if (botcommandmenu_gametype >= GT_CTF)
	{
		DynamicMenu_AddItem("My task?", COM_MYTASK, NULL, DM_Command_Event);
	}

	DynamicMenu_AddItem("Lead", COM_IAMLEADER, NULL, DM_Command_Event);
	DynamicMenu_AddItem("Resign", COM_QUITLEADER, NULL, DM_Command_Event);

	DynamicMenu_FinishSubMenuInit();
}







/*
=================
UI_BotCommand_Cache
=================
*/
void UI_BotCommand_Cache( void )
{
}




/*
=================
UI_BotCommandMenu
=================
*/
void UI_BotCommandMenu( void )
{
	if (UI_CurrentPlayerTeam() == TEAM_SPECTATOR)
		return;

	botcommandmenu_gametype = trap_Cvar_VariableValue("g_gametype");
	if ( botcommandmenu_gametype< GT_TEAM)
		return;

	DynamicMenu_MenuInit(qfalse, qtrue);
	BotCommand_InitPrimaryMenu();
}



/*
=================
UI_BotCommandMenu_f
=================
*/
void UI_BotCommandMenu_f( void )
{
	UI_BotCommandMenu();
}






