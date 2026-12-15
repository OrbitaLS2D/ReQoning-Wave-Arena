// Copyright (C) 1999-2000 Id Software, Inc.
//
/*
=======================================================================

GAME OPTIONS MENU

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


#define ART_FRAMEL				"menu/art/frame2_l"
#define ART_FRAMER				"menu/art/frame1_r"
#define ART_BACK0				"menu/art/back_0"
#define ART_BACK1				"menu/art/back_1"

#define PREFERENCES_X_POS		360
#define PREFERENCES_X_LEFT		(160 + 5*SMALLCHAR_WIDTH)
#define PREFERENCES_X_RIGHT		(480 + 5*SMALLCHAR_WIDTH)

#define LINE_GAP		(BIGCHAR_HEIGHT + 2)


#define ID_CROSSHAIR			127
#define ID_SIMPLEITEMS			128
#define ID_HIGHQUALITYSKY		129
#define ID_EJECTINGBRASS		130
#define ID_WALLMARKS			131
#define ID_DYNAMICLIGHTS		132
#define ID_IDENTIFYTARGET		133
#define ID_SYNCEVERYFRAME		134
#define ID_FORCEMODEL			135
#define ID_DRAWTEAMOVERLAY		136
#define ID_ALLOWDOWNLOAD			137
#define ID_BACK					138
#define ID_BOTMENU				139

#define ID_GIBS				140
#define ID_BLOOD			141
#define ID_DEFERPLAYER		142
#define ID_DRAWFPS			143
#define ID_DRAWTIMER		144
#define ID_LAGOMETER		145
#define ID_PREDICTITEMS		146
#define ID_SMOOTHCLIENTS	147
#define ID_SHADOWS			148
#define ID_TEAMCHATHEIGHT	149
#define ID_TEAMCHATTIME		150
#define ID_NEWESCAPEMENU	151
#define ID_FOV				152
#define ID_ZOOMFOV			153
#define ID_AMMOWARNING		154
#define ID_OVERBRIGHT		155
#define ID_DRAWGUN			156	
#define ID_TRUESHOTGUN		157	// RWA
#define ID_WEAPONBAR		158	// RWA: cg_drawWeaponSelect
#define ID_DRAWSPEED		159	// RWA: cg_drawSpeed
#define ID_AUTOHOP			160	// RWA: cg_autoHop

#define	NUM_CROSSHAIRS			10


typedef struct {
	menuframework_s		menu;

	menutext_s			banner;
	menubitmap_s		framel;
	menubitmap_s		framer;

	menulist_s			crosshair;
	menuradiobutton_s	simpleitems;
	menuradiobutton_s	brass;
	menuradiobutton_s	wallmarks;
	menuradiobutton_s	dynamiclights;
	menuradiobutton_s	identifytarget;
	menuradiobutton_s	highqualitysky;
	menuradiobutton_s	synceveryframe;
	menuradiobutton_s	forcemodel;
	menulist_s			drawteamoverlay;
	menulist_s			weaponbar;		// RWA: cg_drawWeaponSelect
	menulist_s			drawspeed;		// RWA: cg_drawSpeed
	menuradiobutton_s	allowdownload;
	menuradiobutton_s	botmenu;

	menuradiobutton_s	gibs;
	menuradiobutton_s	blood;
	menuradiobutton_s	deferplayer;
	menuradiobutton_s	drawfps;
	menuradiobutton_s	drawtimer;
	menuradiobutton_s	drawlagometer;
	menuradiobutton_s	drawgun;
	menuradiobutton_s	trueshotgun;	// RWA: cg_trueShotgun
	menuradiobutton_s	autohop;	// RWA: cg_autoHop
	menuradiobutton_s	predictitems;
	menuradiobutton_s	smoothclient;
	menulist_s			shadows;
	menuradiobutton_s	newESCmenu;

	menufield_s			teamchatheight;
	menufield_s			teamchattime;
	menufield_s			fov;
	menufield_s			zoomfov;

	menuradiobutton_s	drawAmmoWarning;
	menulist_s			mapOverBright;	


	menubitmap_s		back;

	qhandle_t			crosshairShader[NUM_CROSSHAIRS];
} preferences_t;

static preferences_t s_preferences;


static const char *overbright_values[] = {
	"0", "1", "2", "3", "4", "5", "6", "7", 0
};

static const char *teamoverlay_names[] =
{
	"off",
	"top right",	// RWA: 0 off, 1 top right, 2 bottom right (TODO 7)
	"bottom right",
	NULL
};

// RWA: cg_drawWeaponSelect 0-3 (TODO 6)
static const char *weaponbar_names[] =
{
	"off",
	"Q3 (name)",
	"bottom + ammo",
	"left + ammo",
	NULL
};

// RWA: cg_drawSpeed 0-2
static const char *drawspeed_names[] =
{
	"off",
	"crosshair",
	"bottom left",
	NULL
};




static const char *shadow_types[] =
{
	"off",
	"disc",
	"stencil",
	"simple stencil",
	0
};



static void Preferences_SetMenuItems( void ) {
	s_preferences.crosshair.curvalue		= (int)trap_Cvar_VariableValue( "cg_drawCrosshair" ) % NUM_CROSSHAIRS;
	s_preferences.simpleitems.curvalue		= trap_Cvar_VariableValue( "cg_simpleItems" ) != 0;
	s_preferences.brass.curvalue			= trap_Cvar_VariableValue( "cg_brassTime" ) != 0;
	s_preferences.wallmarks.curvalue		= trap_Cvar_VariableValue( "cg_marks" ) != 0;
	s_preferences.identifytarget.curvalue	= trap_Cvar_VariableValue( "cg_drawCrosshairNames" ) != 0;
	s_preferences.dynamiclights.curvalue	= trap_Cvar_VariableValue( "r_dynamiclight" ) != 0;
	s_preferences.highqualitysky.curvalue	= trap_Cvar_VariableValue ( "r_fastsky" ) == 0;
	s_preferences.synceveryframe.curvalue	= trap_Cvar_VariableValue( "r_swapinterval" ) != 0;
	s_preferences.forcemodel.curvalue		= trap_Cvar_VariableValue( "cg_forcemodel" ) != 0;
	s_preferences.drawteamoverlay.curvalue	= Com_Clamp( 0, 2, trap_Cvar_VariableValue( "cg_drawTeamOverlay" ) );	// RWA: 0-2
	s_preferences.weaponbar.curvalue		= Com_Clamp( 0, 3, abs( (int)trap_Cvar_VariableValue( "cg_drawWeaponSelect" ) ) );	// RWA
	s_preferences.drawspeed.curvalue		= Com_Clamp( 0, 2, trap_Cvar_VariableValue( "cg_drawSpeed" ) );	// RWA
	s_preferences.allowdownload.curvalue	= trap_Cvar_VariableValue( "cl_allowDownload" ) != 0;
	s_preferences.botmenu.curvalue			= trap_Cvar_VariableValue( "uie_autoclosebotmenu" ) != 0;

	s_preferences.gibs.curvalue				= trap_Cvar_VariableValue( "cg_gibs" ) != 0;
	s_preferences.blood.curvalue			= trap_Cvar_VariableValue( "com_blood" ) != 0;
	s_preferences.deferplayer.curvalue		= trap_Cvar_VariableValue( "cg_deferPlayers" ) != 0;
	s_preferences.drawfps.curvalue			= trap_Cvar_VariableValue( "cg_drawFPS" ) != 0;
	s_preferences.drawtimer.curvalue		= trap_Cvar_VariableValue( "cg_drawTimer" ) != 0;
	s_preferences.drawlagometer.curvalue	= trap_Cvar_VariableValue( "cg_lagometer" ) != 0;
	s_preferences.drawgun.curvalue			= trap_Cvar_VariableValue( "cg_drawgun" ) != 0;
	s_preferences.trueshotgun.curvalue		= trap_Cvar_VariableValue( "cg_trueShotgun" ) != 0;	// RWA
	s_preferences.autohop.curvalue			= trap_Cvar_VariableValue( "cg_autoHop" ) != 0;	// RWA
	s_preferences.predictitems.curvalue		= trap_Cvar_VariableValue( "cg_predictItems" ) != 0;
	s_preferences.smoothclient.curvalue		= trap_Cvar_VariableValue( "cg_smoothClients" ) != 0;
	s_preferences.shadows.curvalue			= Com_Clamp( 0, 3, trap_Cvar_VariableValue( "cg_shadows" ) );
	s_preferences.newESCmenu.curvalue		= trap_Cvar_VariableValue( "uie_ingame_dynamicmenu" ) != 0;
	s_preferences.drawAmmoWarning.curvalue		= trap_Cvar_VariableValue( "cg_drawAmmoWarning" ) != 0;

	s_preferences.mapOverBright.curvalue		= Com_Clamp( 0, 7, trap_Cvar_VariableValue( "r_mapOverBrightBits" ));

	trap_Cvar_VariableStringBuffer("cg_teamChatTime", s_preferences.teamchattime.field.buffer, 6);
	trap_Cvar_VariableStringBuffer("cg_teamChatHeight", s_preferences.teamchatheight.field.buffer, 3);
	trap_Cvar_VariableStringBuffer("cg_fov", s_preferences.fov.field.buffer, 4);
	trap_Cvar_VariableStringBuffer("cg_zoomfov", s_preferences.zoomfov.field.buffer, 4);
}



static void Preferences_InputEvent( void* ptr, int notification ) {
	if( notification != QM_LOSTFOCUS ) {
		return;
	}

	switch( ((menucommon_s*)ptr)->id ) {
	case ID_TEAMCHATTIME:
		if (atoi(s_preferences.teamchattime.field.buffer) <= 0) {
			Q_strncpyz(s_preferences.teamchattime.field.buffer, "5000", 5);
		}
		trap_Cvar_Set( "cg_teamChatTime", s_preferences.teamchattime.field.buffer);
		break;

	case ID_TEAMCHATHEIGHT:
		if (atoi(s_preferences.teamchattime.field.buffer) <= 2) {
			Q_strncpyz(s_preferences.teamchattime.field.buffer, "2", 2);
		}
		trap_Cvar_Set( "cg_teamChatHeight", s_preferences.teamchatheight.field.buffer);
		break;

	case ID_FOV:
		if (atoi(s_preferences.fov.field.buffer) <= 0) {
			Q_strncpyz(s_preferences.fov.field.buffer, "90", 3);
		}
		trap_Cvar_Set( "cg_fov", s_preferences.fov.field.buffer);
		break;

	case ID_ZOOMFOV:
		if (atoi(s_preferences.zoomfov.field.buffer) <= 0) {
			Q_strncpyz(s_preferences.zoomfov.field.buffer, "22", 3);
		}
		trap_Cvar_Set( "cg_zoomfov", s_preferences.zoomfov.field.buffer);
		break;
	}

}




static void Preferences_Event( void* ptr, int notification ) {
	if( notification != QM_ACTIVATED ) {
		return;
	}

	switch( ((menucommon_s*)ptr)->id ) {
	case ID_CROSSHAIR:
		s_preferences.crosshair.curvalue++;
		if( s_preferences.crosshair.curvalue == NUM_CROSSHAIRS ) {
			s_preferences.crosshair.curvalue = 0;
		}
		trap_Cvar_SetValue( "cg_drawCrosshair", s_preferences.crosshair.curvalue );
		break;

	case ID_SIMPLEITEMS:
		trap_Cvar_SetValue( "cg_simpleItems", s_preferences.simpleitems.curvalue );
		break;

	case ID_HIGHQUALITYSKY:
		trap_Cvar_SetValue( "r_fastsky", !s_preferences.highqualitysky.curvalue );
		break;

	case ID_EJECTINGBRASS:
		if ( s_preferences.brass.curvalue )
			trap_Cvar_Reset( "cg_brassTime" );
		else
			trap_Cvar_SetValue( "cg_brassTime", 0 );
		break;

	case ID_WALLMARKS:
		trap_Cvar_SetValue( "cg_marks", s_preferences.wallmarks.curvalue );
		break;

	case ID_DYNAMICLIGHTS:
		trap_Cvar_SetValue( "r_dynamiclight", s_preferences.dynamiclights.curvalue );
		break;		

	case ID_IDENTIFYTARGET:
		trap_Cvar_SetValue( "cg_drawCrosshairNames", s_preferences.identifytarget.curvalue );
		break;

	case ID_SYNCEVERYFRAME:
		trap_Cvar_SetValue( "r_swapinterval", s_preferences.synceveryframe.curvalue );
		break;

	case ID_FORCEMODEL:
		trap_Cvar_SetValue( "cg_forcemodel", s_preferences.forcemodel.curvalue );
		break;

	case ID_DRAWTEAMOVERLAY:
		trap_Cvar_SetValue( "cg_drawTeamOverlay", s_preferences.drawteamoverlay.curvalue );
		break;

	case ID_WEAPONBAR:	// RWA: keeps "always on" (negative) as it was
		if ( trap_Cvar_VariableValue( "cg_drawWeaponSelect" ) < 0 ) {
			trap_Cvar_SetValue( "cg_drawWeaponSelect", -s_preferences.weaponbar.curvalue );
		} else {
			trap_Cvar_SetValue( "cg_drawWeaponSelect", s_preferences.weaponbar.curvalue );
		}
		break;

	case ID_DRAWSPEED:	// RWA
		trap_Cvar_SetValue( "cg_drawSpeed", s_preferences.drawspeed.curvalue );
		break;

	case ID_ALLOWDOWNLOAD:
		trap_Cvar_SetValue( "cl_allowDownload", s_preferences.allowdownload.curvalue );
		break;

	case ID_BOTMENU:
		trap_Cvar_SetValue( "uie_autoclosebotmenu", s_preferences.botmenu.curvalue );
		break;

	case ID_GIBS:
		trap_Cvar_SetValue( "cg_gibs", s_preferences.gibs.curvalue );
		break;

	case ID_BLOOD:
		trap_Cvar_SetValue( "com_blood", s_preferences.blood.curvalue );
		break;

	case ID_DEFERPLAYER:
		trap_Cvar_SetValue( "cg_deferPlayers", s_preferences.deferplayer.curvalue );
		break;

	case ID_DRAWFPS:
		trap_Cvar_SetValue( "cg_drawFPS", s_preferences.drawfps.curvalue );
		break;

	case ID_DRAWTIMER:
		trap_Cvar_SetValue( "cg_drawTimer", s_preferences.drawtimer.curvalue );
		break;

	case ID_AMMOWARNING:
		trap_Cvar_SetValue( "cg_drawAmmoWarning", s_preferences.drawAmmoWarning.curvalue );
		break;

	case ID_LAGOMETER:
		trap_Cvar_SetValue( "cg_lagometer", s_preferences.drawlagometer.curvalue );
		break;

	case ID_TRUESHOTGUN:	// RWA
		trap_Cvar_SetValue( "cg_trueShotgun", s_preferences.trueshotgun.curvalue );
		break;

	case ID_AUTOHOP:	// RWA
		trap_Cvar_SetValue( "cg_autoHop", s_preferences.autohop.curvalue );
		break;

	case ID_DRAWGUN:
		trap_Cvar_SetValue( "cg_drawgun", s_preferences.drawgun.curvalue );
		break;

	case ID_PREDICTITEMS:
		trap_Cvar_SetValue( "cg_predictItems", s_preferences.predictitems.curvalue );
		break;

	case ID_SMOOTHCLIENTS:
		trap_Cvar_SetValue( "cg_smoothClients", s_preferences.smoothclient.curvalue );
		break;

	case ID_SHADOWS:
		trap_Cvar_SetValue( "cg_shadows", s_preferences.shadows.curvalue );
		break;

	case ID_NEWESCAPEMENU:
		trap_Cvar_SetValue( "uie_ingame_dynamicmenu", s_preferences.newESCmenu.curvalue );
		break;

	case ID_OVERBRIGHT:
		trap_Cvar_SetValue( "r_mapOverBrightBits", s_preferences.mapOverBright.curvalue );
		break;

	case ID_BACK:
		UI_PopMenu();
		break;
	}
}


/*
=================
Crosshair_Draw
=================
*/
static void Crosshair_Draw( void *self ) {
	menulist_s	*s;
	float		*color;
	int			x, y;
	int			style;
	qboolean	focus;

	s = (menulist_s *)self;
	x = s->generic.x;
	y =	s->generic.y;

	style = UI_SMALLFONT;
	focus = (s->generic.parent->cursor == s->generic.menuPosition);

	if ( s->generic.flags & QMF_GRAYED )
		color = text_color_disabled;
	else if ( focus )
	{
		color = text_color_highlight;
		style |= UI_PULSE;
	}
	else if ( s->generic.flags & QMF_BLINK )
	{
		color = text_color_highlight;
		style |= UI_BLINK;
	}
	else
		color = text_color_normal;

	if ( focus )
	{
		// draw cursor
		UI_FillRect( s->generic.left, s->generic.top, s->generic.right-s->generic.left+1, s->generic.bottom-s->generic.top+1, listbar_color ); 
		UI_DrawChar( x, y, 13, UI_CENTER|UI_BLINK|UI_SMALLFONT, color);
	}

	UI_DrawString( x - SMALLCHAR_WIDTH, y, s->generic.name, style|UI_RIGHT, color );
	if( !s->curvalue ) {
		return;
	}
	UI_DrawHandlePic( x + SMALLCHAR_WIDTH, y - 4, 24, 24, s_preferences.crosshairShader[s->curvalue] );
}




/*
=================
Preferences_Statusbar
=================
*/
static void Preferences_Statusbar(void* self)
{
	char* s;

	switch( ((menucommon_s*)self)->id ) {
		case ID_SYNCEVERYFRAME:
			s = "on = game waits for OpenGL calls to finish";
			break;
		case ID_OVERBRIGHT:
			s = "Map light saturation (default = 2)";
			break;
		case ID_FOV:
			s = "Field of view angle (default = 90)";
			break;
		case ID_ZOOMFOV:
			s = "Zoomed view angle";
			break;
		case ID_SIMPLEITEMS:
			s = "Picture instead of 3d object";
			break;
		case ID_HIGHQUALITYSKY:
			s = "off = no portal view of destination as well";
			break;
		case ID_DRAWTEAMOVERLAY:
			s = "Teammates' health, armor, weapon and place";	// RWA
			break;
		case ID_WEAPONBAR:	// RWA
			s = "Weapon bar when switching weapons";
			break;
		case ID_DRAWSPEED:	// RWA
			s = "Your speed in units per second";
			break;
		case ID_TEAMCHATHEIGHT:
			s = "Lines of team chat text visible";
			break;
		case ID_TEAMCHATTIME:
			s = "Max time in view (milli-seconds)";
			break;
		case ID_SMOOTHCLIENTS:
			s = "Other players movement predicted";
			break;
		case ID_PREDICTITEMS:
			s = "Item pickup predicted";
			break;
		case ID_TRUESHOTGUN:	// RWA
			s = "on = draw the real shotgun pellet pattern";
			break;
	}

	if (s)
		UI_DrawString(320, 480 - 64, s, UI_CENTER|UI_SMALLFONT, color_white);
}




static void Preferences_MenuInit( void ) {
	int		y, ytop;

	memset( &s_preferences, 0 ,sizeof(preferences_t) );

	Preferences_Cache();

	s_preferences.menu.wrapAround = qtrue;
	s_preferences.menu.fullscreen = qtrue;

	s_preferences.banner.generic.type  = MTYPE_BTEXT;
	s_preferences.banner.generic.x	   = 320;
	s_preferences.banner.generic.y	   = 16;
	s_preferences.banner.string		   = "GAME OPTIONS";
	s_preferences.banner.color         = color_white;
	s_preferences.banner.style         = UI_CENTER;

	s_preferences.framel.generic.type  = MTYPE_BITMAP;
	s_preferences.framel.generic.name  = ART_FRAMEL;
	s_preferences.framel.generic.flags = QMF_INACTIVE;
	s_preferences.framel.generic.x	   = 0;
	s_preferences.framel.generic.y	   = 78;
	s_preferences.framel.width  	   = 256;
	s_preferences.framel.height  	   = 329;

	s_preferences.framer.generic.type  = MTYPE_BITMAP;
	s_preferences.framer.generic.name  = ART_FRAMER;
	s_preferences.framer.generic.flags = QMF_INACTIVE;
	s_preferences.framer.generic.x	   = 376;
	s_preferences.framer.generic.y	   = 76;
	s_preferences.framer.width  	   = 256;
	s_preferences.framer.height  	   = 334;

	y = 64;
	ytop = y;
	s_preferences.crosshair.generic.type		= MTYPE_TEXT;
	s_preferences.crosshair.generic.flags		= QMF_PULSEIFFOCUS|QMF_SMALLFONT|QMF_NODEFAULTINIT|QMF_OWNERDRAW;
	s_preferences.crosshair.generic.x			= PREFERENCES_X_LEFT;
	s_preferences.crosshair.generic.y			= y;
	s_preferences.crosshair.generic.name		= "Crosshair:";
	s_preferences.crosshair.generic.callback	= Preferences_Event;
	s_preferences.crosshair.generic.ownerdraw	= Crosshair_Draw;
	s_preferences.crosshair.generic.id			= ID_CROSSHAIR;
	s_preferences.crosshair.generic.top			= y - 4;
	s_preferences.crosshair.generic.bottom		= y + 20;
	s_preferences.crosshair.generic.left		= PREFERENCES_X_LEFT - ( ( strlen(s_preferences.crosshair.generic.name) + 1 ) * SMALLCHAR_WIDTH );
	s_preferences.crosshair.generic.right		= PREFERENCES_X_LEFT + 48;

	// left column controls

	y += 4 + 2*LINE_GAP;
	s_preferences.simpleitems.generic.type        = MTYPE_RADIOBUTTON;
	s_preferences.simpleitems.generic.name	      = "Simple Items:";
	s_preferences.simpleitems.generic.flags	      = QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_preferences.simpleitems.generic.callback    = Preferences_Event;
	s_preferences.simpleitems.generic.statusbar= Preferences_Statusbar;
	s_preferences.simpleitems.generic.id          = ID_SIMPLEITEMS;
	s_preferences.simpleitems.generic.x	          = PREFERENCES_X_LEFT;
	s_preferences.simpleitems.generic.y	          = y;

	y += LINE_GAP;
	s_preferences.wallmarks.generic.type          = MTYPE_RADIOBUTTON;
	s_preferences.wallmarks.generic.name	      = "Marks on Walls:";
	s_preferences.wallmarks.generic.flags	      = QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_preferences.wallmarks.generic.callback      = Preferences_Event;
	s_preferences.wallmarks.generic.id            = ID_WALLMARKS;
	s_preferences.wallmarks.generic.x	          = PREFERENCES_X_LEFT;
	s_preferences.wallmarks.generic.y	          = y;

	y += LINE_GAP;
	s_preferences.brass.generic.type              = MTYPE_RADIOBUTTON;
	s_preferences.brass.generic.name	          = "Ejecting Brass:";
	s_preferences.brass.generic.flags	          = QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_preferences.brass.generic.callback          = Preferences_Event;
	s_preferences.brass.generic.id                = ID_EJECTINGBRASS;
	s_preferences.brass.generic.x	              = PREFERENCES_X_LEFT;
	s_preferences.brass.generic.y	              = y;

	y += LINE_GAP;
	s_preferences.dynamiclights.generic.type      = MTYPE_RADIOBUTTON;
	s_preferences.dynamiclights.generic.name	  = "Dynamic Lights:";
	s_preferences.dynamiclights.generic.flags     = QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_preferences.dynamiclights.generic.callback  = Preferences_Event;
	s_preferences.dynamiclights.generic.id        = ID_DYNAMICLIGHTS;
	s_preferences.dynamiclights.generic.x	      = PREFERENCES_X_LEFT;
	s_preferences.dynamiclights.generic.y	      = y;

	y += LINE_GAP;
	s_preferences.highqualitysky.generic.type     = MTYPE_RADIOBUTTON;
	s_preferences.highqualitysky.generic.name	  = "High Quality Sky:";
	s_preferences.highqualitysky.generic.flags	  = QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_preferences.highqualitysky.generic.callback = Preferences_Event;
	s_preferences.highqualitysky.generic.statusbar= Preferences_Statusbar;
	s_preferences.highqualitysky.generic.id       = ID_HIGHQUALITYSKY;
	s_preferences.highqualitysky.generic.x	      = PREFERENCES_X_LEFT;
	s_preferences.highqualitysky.generic.y	      = y;

	y += LINE_GAP;
	s_preferences.shadows.generic.type     = MTYPE_SPINCONTROL;
	s_preferences.shadows.generic.name	   = "Shadow type:";
	s_preferences.shadows.generic.flags	   = QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_preferences.shadows.generic.callback = Preferences_Event;
	s_preferences.shadows.generic.id       = ID_SHADOWS;
	s_preferences.shadows.generic.x	       = PREFERENCES_X_LEFT;
	s_preferences.shadows.generic.y	       = y;
	s_preferences.shadows.itemnames			= shadow_types;

	y += LINE_GAP;
	s_preferences.mapOverBright.generic.type     = MTYPE_SPINCONTROL;
	s_preferences.mapOverBright.generic.name	   = "Over Bright Bits:";
	s_preferences.mapOverBright.generic.flags	   = QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_preferences.mapOverBright.generic.callback = Preferences_Event;
	s_preferences.mapOverBright.generic.statusbar= Preferences_Statusbar;
	s_preferences.mapOverBright.generic.id       = ID_OVERBRIGHT;
	s_preferences.mapOverBright.generic.x	       = PREFERENCES_X_LEFT;
	s_preferences.mapOverBright.generic.y	       = y;
	s_preferences.mapOverBright.itemnames			= overbright_values;

	y += LINE_GAP;
	s_preferences.gibs.generic.type     = MTYPE_RADIOBUTTON;
	s_preferences.gibs.generic.name	   = "Body Gibs:";
	s_preferences.gibs.generic.flags	   = QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_preferences.gibs.generic.callback = Preferences_Event;
	s_preferences.gibs.generic.id       = ID_GIBS;
	s_preferences.gibs.generic.x	       = PREFERENCES_X_LEFT;
	s_preferences.gibs.generic.y	       = y;

	y += LINE_GAP;
	s_preferences.blood.generic.type     = MTYPE_RADIOBUTTON;
	s_preferences.blood.generic.name	   = "Blood:";
	s_preferences.blood.generic.flags	   = QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_preferences.blood.generic.callback = Preferences_Event;
	s_preferences.blood.generic.id       = ID_BLOOD;
	s_preferences.blood.generic.x	       = PREFERENCES_X_LEFT;
	s_preferences.blood.generic.y	       = y;


	y += 2*LINE_GAP;
	s_preferences.identifytarget.generic.type     = MTYPE_RADIOBUTTON;
	s_preferences.identifytarget.generic.name	  = "Identify Target:";
	s_preferences.identifytarget.generic.flags    = QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_preferences.identifytarget.generic.callback = Preferences_Event;
	s_preferences.identifytarget.generic.id       = ID_IDENTIFYTARGET;
	s_preferences.identifytarget.generic.x	      = PREFERENCES_X_LEFT;
	s_preferences.identifytarget.generic.y	      = y;

	y += LINE_GAP;
	s_preferences.drawfps.generic.type     = MTYPE_RADIOBUTTON;
	s_preferences.drawfps.generic.name	   = "Draw FPS:";
	s_preferences.drawfps.generic.flags	   = QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_preferences.drawfps.generic.callback = Preferences_Event;
	s_preferences.drawfps.generic.id       = ID_DRAWFPS;
	s_preferences.drawfps.generic.x	       = PREFERENCES_X_LEFT;
	s_preferences.drawfps.generic.y	       = y;

	y += LINE_GAP;
	s_preferences.drawtimer.generic.type     = MTYPE_RADIOBUTTON;
	s_preferences.drawtimer.generic.name	   = "Draw Timer:";
	s_preferences.drawtimer.generic.flags	   = QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_preferences.drawtimer.generic.callback = Preferences_Event;
	s_preferences.drawtimer.generic.id       = ID_DRAWTIMER;
	s_preferences.drawtimer.generic.x	       = PREFERENCES_X_LEFT;
	s_preferences.drawtimer.generic.y	       = y;

	y += LINE_GAP;
	s_preferences.drawlagometer.generic.type     = MTYPE_RADIOBUTTON;
	s_preferences.drawlagometer.generic.name	   = "Draw Lagometer:";
	s_preferences.drawlagometer.generic.flags	   = QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_preferences.drawlagometer.generic.callback = Preferences_Event;
	s_preferences.drawlagometer.generic.id       = ID_LAGOMETER;
	s_preferences.drawlagometer.generic.x	       = PREFERENCES_X_LEFT;
	s_preferences.drawlagometer.generic.y	       = y;

	y += LINE_GAP;
	s_preferences.drawAmmoWarning.generic.type     = MTYPE_RADIOBUTTON;
	s_preferences.drawAmmoWarning.generic.name	   = "Draw Ammo Warning:";
	s_preferences.drawAmmoWarning.generic.flags	   = QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_preferences.drawAmmoWarning.generic.callback = Preferences_Event;
	s_preferences.drawAmmoWarning.generic.id       = ID_AMMOWARNING;
	s_preferences.drawAmmoWarning.generic.x	       = PREFERENCES_X_LEFT;
	s_preferences.drawAmmoWarning.generic.y	       = y;

	y += LINE_GAP;
	s_preferences.drawgun.generic.type     = MTYPE_RADIOBUTTON;
	s_preferences.drawgun.generic.name	   = "Draw Gun:";
	s_preferences.drawgun.generic.flags	   = QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_preferences.drawgun.generic.callback = Preferences_Event;
	s_preferences.drawgun.generic.id       = ID_DRAWGUN;
	s_preferences.drawgun.generic.x	       = PREFERENCES_X_LEFT;
	s_preferences.drawgun.generic.y	       = y;

	// RWA: cg_trueShotgun on/off, next row of the left column
	y += LINE_GAP;
	s_preferences.trueshotgun.generic.type     = MTYPE_RADIOBUTTON;
	s_preferences.trueshotgun.generic.name	   = "True Shotgun:";
	s_preferences.trueshotgun.generic.flags	   = QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_preferences.trueshotgun.generic.callback = Preferences_Event;
	s_preferences.trueshotgun.generic.statusbar = Preferences_Statusbar;
	s_preferences.trueshotgun.generic.id       = ID_TRUESHOTGUN;
	s_preferences.trueshotgun.generic.x	       = PREFERENCES_X_LEFT;
	s_preferences.trueshotgun.generic.y	       = y;


	// right column controls
	y = ytop;

	s_preferences.drawteamoverlay.generic.type     = MTYPE_SPINCONTROL;
	s_preferences.drawteamoverlay.generic.name	   = "Draw Team Overlay:";
	s_preferences.drawteamoverlay.generic.flags	   = QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_preferences.drawteamoverlay.generic.callback = Preferences_Event;
	s_preferences.drawteamoverlay.generic.statusbar= Preferences_Statusbar;
	s_preferences.drawteamoverlay.generic.id       = ID_DRAWTEAMOVERLAY;
	s_preferences.drawteamoverlay.generic.x	       = PREFERENCES_X_RIGHT;
	s_preferences.drawteamoverlay.generic.y	       = y;
	s_preferences.drawteamoverlay.itemnames			= teamoverlay_names;

	y += LINE_GAP;
	s_preferences.teamchatheight.generic.type       = MTYPE_FIELD;
	s_preferences.teamchatheight.generic.name       = "Team Chat Height:";
	s_preferences.teamchatheight.generic.id		= ID_TEAMCHATHEIGHT;
	s_preferences.teamchatheight.generic.callback	= Preferences_InputEvent;
	s_preferences.teamchatheight.generic.statusbar= Preferences_Statusbar;
	s_preferences.teamchatheight.generic.flags      = QMF_SMALLFONT|QMF_PULSEIFFOCUS|QMF_NUMBERSONLY;
	s_preferences.teamchatheight.generic.x          = PREFERENCES_X_RIGHT;
	s_preferences.teamchatheight.generic.y	        = y;
	s_preferences.teamchatheight.field.widthInChars = 2;
	s_preferences.teamchatheight.field.maxchars     = 2;

	y += LINE_GAP;
	s_preferences.teamchattime.generic.type       = MTYPE_FIELD;
	s_preferences.teamchattime.generic.name       = "Team Chat Time:";
	s_preferences.teamchattime.generic.id		= ID_TEAMCHATTIME;
	s_preferences.teamchattime.generic.callback	= Preferences_InputEvent;
	s_preferences.teamchattime.generic.statusbar= Preferences_Statusbar;
	s_preferences.teamchattime.generic.flags      = QMF_SMALLFONT|QMF_PULSEIFFOCUS|QMF_NUMBERSONLY;
	s_preferences.teamchattime.generic.x          = PREFERENCES_X_RIGHT;
	s_preferences.teamchattime.generic.y	        = y;
	s_preferences.teamchattime.field.widthInChars = 5;
	s_preferences.teamchattime.field.maxchars     = 5;

	// RWA: weapon bar and speed choice lists (TODO 6)
	y += 2*LINE_GAP;
	s_preferences.weaponbar.generic.type     = MTYPE_SPINCONTROL;
	s_preferences.weaponbar.generic.name	 = "Weapon Bar:";
	s_preferences.weaponbar.generic.flags	 = QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_preferences.weaponbar.generic.callback = Preferences_Event;
	s_preferences.weaponbar.generic.statusbar= Preferences_Statusbar;
	s_preferences.weaponbar.generic.id       = ID_WEAPONBAR;
	s_preferences.weaponbar.generic.x	     = PREFERENCES_X_RIGHT;
	s_preferences.weaponbar.generic.y	     = y;
	s_preferences.weaponbar.itemnames		 = weaponbar_names;

	y += LINE_GAP;
	s_preferences.drawspeed.generic.type     = MTYPE_SPINCONTROL;
	s_preferences.drawspeed.generic.name	 = "Draw Speed:";
	s_preferences.drawspeed.generic.flags	 = QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_preferences.drawspeed.generic.callback = Preferences_Event;
	s_preferences.drawspeed.generic.statusbar= Preferences_Statusbar;
	s_preferences.drawspeed.generic.id       = ID_DRAWSPEED;
	s_preferences.drawspeed.generic.x	     = PREFERENCES_X_RIGHT;
	s_preferences.drawspeed.generic.y	     = y;
	s_preferences.drawspeed.itemnames		 = drawspeed_names;


	y += 2*LINE_GAP;
	s_preferences.fov.generic.type       = MTYPE_FIELD;
	s_preferences.fov.generic.name       = "FOV:";
	s_preferences.fov.generic.id		= ID_FOV;
	s_preferences.fov.generic.callback	= Preferences_InputEvent;
	s_preferences.fov.generic.statusbar= Preferences_Statusbar;
	s_preferences.fov.generic.flags      = QMF_SMALLFONT|QMF_PULSEIFFOCUS|QMF_NUMBERSONLY;
	s_preferences.fov.generic.x          = PREFERENCES_X_RIGHT;
	s_preferences.fov.generic.y	        = y;
	s_preferences.fov.field.widthInChars = 3;
	s_preferences.fov.field.maxchars     = 3;

	y += LINE_GAP;
	s_preferences.zoomfov.generic.type       = MTYPE_FIELD;
	s_preferences.zoomfov.generic.name       = "Zoom FOV:";
	s_preferences.zoomfov.generic.id		= ID_ZOOMFOV;
	s_preferences.zoomfov.generic.callback	= Preferences_InputEvent;
	s_preferences.zoomfov.generic.statusbar= Preferences_Statusbar;
	s_preferences.zoomfov.generic.flags      = QMF_SMALLFONT|QMF_PULSEIFFOCUS|QMF_NUMBERSONLY;
	s_preferences.zoomfov.generic.x          = PREFERENCES_X_RIGHT;
	s_preferences.zoomfov.generic.y	        = y;
	s_preferences.zoomfov.field.widthInChars = 3;
	s_preferences.zoomfov.field.maxchars     = 3;


	y += 2*LINE_GAP;
	s_preferences.predictitems.generic.type     = MTYPE_RADIOBUTTON;
	s_preferences.predictitems.generic.name	   = "Predict Items:";
	s_preferences.predictitems.generic.flags	   = QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_preferences.predictitems.generic.callback = Preferences_Event;
	s_preferences.predictitems.generic.statusbar= Preferences_Statusbar;
	s_preferences.predictitems.generic.id       = ID_PREDICTITEMS;
	s_preferences.predictitems.generic.x	       = PREFERENCES_X_RIGHT;
	s_preferences.predictitems.generic.y	       = y;

	y += LINE_GAP;
	s_preferences.smoothclient.generic.type     = MTYPE_RADIOBUTTON;
	s_preferences.smoothclient.generic.name	   = "Smooth Clients:";
	s_preferences.smoothclient.generic.flags	   = QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_preferences.smoothclient.generic.callback = Preferences_Event;
	s_preferences.smoothclient.generic.statusbar= Preferences_Statusbar;
	s_preferences.smoothclient.generic.id       = ID_SMOOTHCLIENTS;
	s_preferences.smoothclient.generic.x	       = PREFERENCES_X_RIGHT;
	s_preferences.smoothclient.generic.y	       = y;

	y += LINE_GAP;
	s_preferences.forcemodel.generic.type     = MTYPE_RADIOBUTTON;
	s_preferences.forcemodel.generic.name	  = "Force Player Models:";
	s_preferences.forcemodel.generic.flags	  = QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_preferences.forcemodel.generic.callback = Preferences_Event;
	s_preferences.forcemodel.generic.id       = ID_FORCEMODEL;
	s_preferences.forcemodel.generic.x	      = PREFERENCES_X_RIGHT;
	s_preferences.forcemodel.generic.y	      = y;

	y += LINE_GAP;
	s_preferences.deferplayer.generic.type     = MTYPE_RADIOBUTTON;
	s_preferences.deferplayer.generic.name	   = "Defer model loading:";
	s_preferences.deferplayer.generic.flags	   = QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_preferences.deferplayer.generic.callback = Preferences_Event;
	s_preferences.deferplayer.generic.id       = ID_DEFERPLAYER;
	s_preferences.deferplayer.generic.x	       = PREFERENCES_X_RIGHT;
	s_preferences.deferplayer.generic.y	       = y;



	y += 2*LINE_GAP;
	s_preferences.synceveryframe.generic.type     = MTYPE_RADIOBUTTON;
	s_preferences.synceveryframe.generic.name	  = "Sync Every Frame:";
	s_preferences.synceveryframe.generic.flags	  = QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_preferences.synceveryframe.generic.callback = Preferences_Event;
	s_preferences.synceveryframe.generic.id       = ID_SYNCEVERYFRAME;
	s_preferences.synceveryframe.generic.x	      = PREFERENCES_X_RIGHT;
	s_preferences.synceveryframe.generic.y	      = y;

	y += LINE_GAP;
	s_preferences.allowdownload.generic.type     = MTYPE_RADIOBUTTON;
	s_preferences.allowdownload.generic.name	   = "Automatic Downloading:";
	s_preferences.allowdownload.generic.flags	   = QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_preferences.allowdownload.generic.callback = Preferences_Event;
	s_preferences.allowdownload.generic.id       = ID_ALLOWDOWNLOAD;
	s_preferences.allowdownload.generic.x	       = PREFERENCES_X_RIGHT;
	s_preferences.allowdownload.generic.y	       = y;



	y += 2*LINE_GAP;
	s_preferences.botmenu.generic.type     = MTYPE_RADIOBUTTON;
	s_preferences.botmenu.generic.name	  = "AutoClose Bot Menu:";
	s_preferences.botmenu.generic.flags	  = QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_preferences.botmenu.generic.callback = Preferences_Event;
	s_preferences.botmenu.generic.id       = ID_BOTMENU;
	s_preferences.botmenu.generic.x	      = PREFERENCES_X_RIGHT;
	s_preferences.botmenu.generic.y	      = y;


	y += LINE_GAP;
	s_preferences.newESCmenu.generic.type     = MTYPE_RADIOBUTTON;
	s_preferences.newESCmenu.generic.name	   = "Dynamic Escape Menu:";
	s_preferences.newESCmenu.generic.flags	   = QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_preferences.newESCmenu.generic.callback = Preferences_Event;
	s_preferences.newESCmenu.generic.id       = ID_NEWESCAPEMENU;
	s_preferences.newESCmenu.generic.x	       = PREFERENCES_X_RIGHT;
	s_preferences.newESCmenu.generic.y	       = y;

	// RWA: cg_autoHop on/off, next row of the right column (the left column ends above the BACK button)
	y += LINE_GAP;
	s_preferences.autohop.generic.type     = MTYPE_RADIOBUTTON;
	s_preferences.autohop.generic.name	   = "Auto Hop:";
	s_preferences.autohop.generic.flags	   = QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_preferences.autohop.generic.callback = Preferences_Event;
	s_preferences.autohop.generic.id       = ID_AUTOHOP;
	s_preferences.autohop.generic.x	       = PREFERENCES_X_RIGHT;
	s_preferences.autohop.generic.y	       = y;


	s_preferences.back.generic.type	    = MTYPE_BITMAP;
	s_preferences.back.generic.name     = ART_BACK0;
	s_preferences.back.generic.flags    = QMF_LEFT_JUSTIFY|QMF_PULSEIFFOCUS;
	s_preferences.back.generic.callback = Preferences_Event;
	s_preferences.back.generic.id	    = ID_BACK;
	s_preferences.back.generic.x		= 0;
	s_preferences.back.generic.y		= 480-64;
	s_preferences.back.width  		    = 128;
	s_preferences.back.height  		    = 64;
	s_preferences.back.focuspic         = ART_BACK1;


	
	Menu_AddItem( &s_preferences.menu, &s_preferences.banner );
	Menu_AddItem( &s_preferences.menu, &s_preferences.framel );
	Menu_AddItem( &s_preferences.menu, &s_preferences.framer );

	Menu_AddItem( &s_preferences.menu, &s_preferences.crosshair );

	Menu_AddItem( &s_preferences.menu, &s_preferences.simpleitems );
	Menu_AddItem( &s_preferences.menu, &s_preferences.wallmarks );
	Menu_AddItem( &s_preferences.menu, &s_preferences.brass );
	Menu_AddItem( &s_preferences.menu, &s_preferences.dynamiclights );
	Menu_AddItem( &s_preferences.menu, &s_preferences.identifytarget );
	Menu_AddItem( &s_preferences.menu, &s_preferences.highqualitysky );
	Menu_AddItem( &s_preferences.menu, &s_preferences.synceveryframe );
	Menu_AddItem( &s_preferences.menu, &s_preferences.forcemodel );
	Menu_AddItem( &s_preferences.menu, &s_preferences.drawteamoverlay );
	Menu_AddItem( &s_preferences.menu, &s_preferences.weaponbar );	// RWA
	Menu_AddItem( &s_preferences.menu, &s_preferences.drawspeed );	// RWA
	Menu_AddItem( &s_preferences.menu, &s_preferences.allowdownload );
	Menu_AddItem( &s_preferences.menu, &s_preferences.botmenu);

	Menu_AddItem( &s_preferences.menu, &s_preferences.gibs);
	Menu_AddItem( &s_preferences.menu, &s_preferences.blood);
	Menu_AddItem( &s_preferences.menu, &s_preferences.deferplayer);
	Menu_AddItem( &s_preferences.menu, &s_preferences.drawfps);
	Menu_AddItem( &s_preferences.menu, &s_preferences.drawtimer);
	Menu_AddItem( &s_preferences.menu, &s_preferences.drawlagometer);
	Menu_AddItem( &s_preferences.menu, &s_preferences.predictitems);
	Menu_AddItem( &s_preferences.menu, &s_preferences.smoothclient);
	Menu_AddItem( &s_preferences.menu, &s_preferences.shadows);
	Menu_AddItem( &s_preferences.menu, &s_preferences.newESCmenu);
	Menu_AddItem( &s_preferences.menu, &s_preferences.drawAmmoWarning);
	Menu_AddItem( &s_preferences.menu, &s_preferences.drawgun);
	Menu_AddItem( &s_preferences.menu, &s_preferences.trueshotgun );	// RWA
	Menu_AddItem( &s_preferences.menu, &s_preferences.autohop );	// RWA
	Menu_AddItem( &s_preferences.menu, &s_preferences.teamchattime);
	Menu_AddItem( &s_preferences.menu, &s_preferences.teamchatheight);
	Menu_AddItem( &s_preferences.menu, &s_preferences.fov);
	Menu_AddItem( &s_preferences.menu, &s_preferences.zoomfov);
	Menu_AddItem( &s_preferences.menu, &s_preferences.mapOverBright);

	Menu_AddItem( &s_preferences.menu, &s_preferences.back );

	Preferences_SetMenuItems();
}


/*
===============
Preferences_Cache
===============
*/
void Preferences_Cache( void ) {
	int		n;

	trap_R_RegisterShaderNoMip( ART_FRAMEL );
	trap_R_RegisterShaderNoMip( ART_FRAMER );
	trap_R_RegisterShaderNoMip( ART_BACK0 );
	trap_R_RegisterShaderNoMip( ART_BACK1 );
	for( n = 0; n < NUM_CROSSHAIRS; n++ ) {
		s_preferences.crosshairShader[n] = trap_R_RegisterShaderNoMip( va("gfx/2d/crosshair%c", 'a' + n ) );
	}
}


/*
===============
UI_PreferencesMenu
===============
*/
void UI_PreferencesMenu( void ) {
	Preferences_MenuInit();
	UI_PushMenu( &s_preferences.menu );
}
