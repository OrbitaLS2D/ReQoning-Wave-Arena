// Copyright (C) 1999-2000 Id Software, Inc.
//
/*
=======================================================================

MAIN MENU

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


// RWA: ID_SINGLEPLAYER (10) removed with the Single Player menu entry
#define ID_MULTIPLAYER			11
#define ID_SETUP				12
#define ID_DEMOS				13
// RWA: id 14 (Cinematics) removed from the main menu
// RWA: ids 15/16 (Team Arena / Mods) removed from the main menu
#define ID_EXIT					17
#define ID_SKIRMISH             18
#define ID_PLAYERNAME			19
#define ID_CREDITS				21	// RWA: scrolling credits

#define MAIN_BANNER_MODEL				"models/mapobjects/banner/banner5.md3"
#define MAIN_MENU_VERTICAL_SPACING		34

#define MAIN_MENU_CENTER 200


vec4_t color_translucent	= {1.0f, 1.0f, 1.0f, 0.2f};



typedef struct {
	menuframework_s	menu;

	menutext_s      skirmish;
	menutext_s		multiplayer;
	menutext_s		setup;
	menutext_s		demos;
	menutext_s		credits;	// RWA
	menutext_s		exit;
	menutext_s		name;

	modelAnim_t 	model;
	char 			playername[MAX_NAME_LENGTH];

	qhandle_t		bannerModel;
} mainmenu_t;


static mainmenu_t s_main;

typedef struct {
	menuframework_s menu;	
	char errorMessage[4096];
} errorMessage_t;

static errorMessage_t s_errorMessage;




/*
=================
MainMenu_ExitAction
=================
*/
static void MainMenu_ExitAction( qboolean result ) {
	if( !result ) {
		return;
	}
	UI_PopMenu();
	UI_CreditMenu();
}



/*
=================
Main_MenuEvent
=================
*/
void Main_MenuEvent (void* ptr, int event) {
	if( event != QM_ACTIVATED ) {
		return;
	}

	switch( ((menucommon_s*)ptr)->id ) {
    case ID_SKIRMISH:
        UI_PracticeMenu();	// RWA: was UI_StartServerMenu(qfalse) (old Skirmish pages)
        break;

	case ID_MULTIPLAYER:
		UI_ArenaServersMenu();
		break;

	case ID_SETUP:
		UI_SetupMenu();
		break;

	case ID_DEMOS:
		UI_DemosMenu();
		break;

	case ID_CREDITS:	// RWA
		UI_CreditsMenu();
		break;

	case ID_PLAYERNAME:
		UI_PlayerSettingsMenu();
		break;	

	case ID_EXIT:
		UI_ConfirmMenu( "EXIT GAME?", NULL, MainMenu_ExitAction );
		break;
	}
}


/*
=================
MainMenu_CleanNameKeepColors

RWA: like Q_CleanStr, but keeps Quake color codes so the main menu
player name can be drawn with its colors
=================
*/
static void MainMenu_CleanNameKeepColors( char *string ) {
	char	*d;
	char	*s;
	int		c;

	s = string;
	d = string;
	while ( ( c = *s ) != 0 ) {
		if ( Q_IsColorString( s ) ) {
			*d++ = *s++;
			*d++ = *s++;
			continue;
		}
		if ( c >= ' ' && c <= '~' ) {
			*d++ = c;
		}
		s++;
	}
	*d = '\0';
}


/*
===============
MainMenu_Cache
===============
*/
void MainMenu_Cache( void ) {
	s_main.bannerModel = trap_R_RegisterModel( MAIN_BANNER_MODEL );
}





/*
RWA: main menu shows com_errorMessage in a box
=================
ErrorMessage_Key
=================
*/
sfxHandle_t ErrorMessage_Key(int key)
{
	trap_Cvar_Set( "com_errorMessage", "" );
	UI_MainMenu();
	return (menu_null_sound);
}


/*
===============
Main_MenuDraw
TTimo: this function is common to the main menu and errorMessage menu
===============
*/
static void Main_MenuDraw( void ) {
	refdef_t		refdef;
	refEntity_t		ent;
	vec3_t			origin;
	vec3_t			angles;
	float			adjust;
	float			x, y, w, h;
	vec4_t			color = {0.55f, 0.72f, 0.86f, 1};	// RWA: credit line in steel blue (was dark red)
	char 			buffer[MAX_NAME_LENGTH];

	// RWA: the rwa_menuback art has the title painted in, skip the 3D id banner over it
	if ( uis.rwaMenuBackShader )
		goto skipBanner;

	// setup the refdef

	memset( &refdef, 0, sizeof( refdef ) );

	refdef.rdflags = RDF_NOWORLDMODEL;

	AxisClear( refdef.viewaxis );

	x = 0;
	y = 0;
	w = 640;
	h = 120;
	UI_AdjustFrom640( &x, &y, &w, &h );
	refdef.x = x;
	refdef.y = y;
	refdef.width = w;
	refdef.height = h;

	adjust = 0; // JDC: Kenneth asked me to stop this 1.0 * sin( (float)uis.realtime / 1000 );
	refdef.fov_x = 60 + adjust;
	refdef.fov_y = 19.6875 + adjust;

	refdef.time = uis.realtime;

	origin[0] = 300;
	origin[1] = 0;
	origin[2] = -32;

	trap_R_ClearScene();

	// add the model

	memset( &ent, 0, sizeof(ent) );

	adjust = 5.0 * sin( (float)uis.realtime / 5000 );
	VectorSet( angles, 0, 180 + adjust, 0 );
	AnglesToAxis( angles, ent.axis );
	ent.hModel = s_main.bannerModel;
	VectorCopy( origin, ent.origin );
	VectorCopy( origin, ent.lightingOrigin );
	ent.renderfx = RF_LIGHTING_ORIGIN | RF_NOSHADOW;
	VectorCopy( ent.origin, ent.oldorigin );

	trap_R_AddRefEntityToScene( &ent );

	trap_R_RenderScene( &refdef );

// RWA: main menu shows com_errorMessage in a box
skipBanner:
	if (strlen(s_errorMessage.errorMessage))
	{
		// RWA: framed multi-line disconnect / kick / ban screen
		vec4_t boxBg = { 0.05f, 0.08f, 0.12f, 0.90f };
		vec4_t boxBorder = { 0.55f, 0.72f, 0.86f, 0.95f };
		vec4_t hintColor = { 0.75f, 0.82f, 0.90f, 1.0f };
		char lineBuf[256];
		const char *p = s_errorMessage.errorMessage;
		int drawY = 176;
		int boxX = 48, boxY = 148, boxW = 544, boxH = 184;

		UI_FillRect( boxX, boxY, boxW, boxH, boxBg );
		UI_DrawRect( boxX, boxY, boxW, boxH, boxBorder );

		while ( *p && drawY < boxY + boxH - 36 ) {
			int len = 0;
			while ( *p && *p != '\n' && len < (int)sizeof( lineBuf ) - 1 ) {
				lineBuf[len++] = *p++;
			}
			lineBuf[len] = '\0';
			if ( *p == '\n' ) p++;
			if ( lineBuf[0] ) {
				UI_DrawProportionalString_AutoWrapped( 320, drawY, boxW - 36, 20, lineBuf, UI_CENTER|UI_SMALLFONT|UI_DROPSHADOW, menu_text_color );
				drawY += 28 + ( ( len > 48 ) ? 20 : 0 );
			} else {
				drawY += 12;
			}
		}
		UI_DrawString( 320, boxY + boxH - 22, "Press any key or click to continue", UI_CENTER|UI_SMALLFONT, hintColor );
	}
	else
	{
		// change the players name if different to control

		trap_Cvar_VariableStringBuffer( "name", buffer, MAX_NAME_LENGTH);
		MainMenu_CleanNameKeepColors(buffer);	// RWA: keep color codes so the name is drawn colorized
		if (strcmp(s_main.playername, buffer)) {
			strcpy(s_main.playername, buffer);
			PText_Init(&s_main.name);
		}

		// standard menu drawing
		Menu_Draw( &s_main.menu );
	}

	if (uis.demoversion) {
		UI_DrawProportionalString( 320, 420 - SMALLCHAR_HEIGHT - 4, "DEMO      FOR MATURE AUDIENCES      DEMO", UI_CENTER|UI_SMALLFONT, color );
		UI_DrawString( 320, 420, "Quake III Arena(c) 1999-2000, Id Software, Inc.  All Rights Reserved", UI_CENTER|UI_SMALLFONT, color );
	} else {
		UI_DrawString( 320, 450, "Quake III Arena(c) 1999-2000, Id Software, Inc.  All Rights Reserved", UI_CENTER|UI_SMALLFONT, color );
	}
}


/*
=================
Main_DrawPlayer
=================
*/
static void Main_DrawPlayer( void *self )
{
	UIE_PlayerInfo_AnimateModel(&s_main.model);
}




/*
===============
UI_MainMenu

The main menu only comes up when not in a game,
so make sure that the attract loop server is down
and that local cinematics are killed
===============
*/
void UI_MainMenu( void ) {
	int		y;
	int		style;

	trap_Cvar_Set( "sv_killserver", "1" );

	memset( &s_main, 0 ,sizeof(mainmenu_t) );
	memset( &s_errorMessage, 0 ,sizeof(errorMessage_t) );

	style = UI_CENTER | UI_DROPSHADOW;

	MainMenu_Cache();
	
	trap_Cvar_VariableStringBuffer( "com_errorMessage", s_errorMessage.errorMessage, sizeof(s_errorMessage.errorMessage) );
	if ( s_errorMessage.errorMessage[0] )
	{	
		s_errorMessage.menu.draw = Main_MenuDraw;
		s_errorMessage.menu.key = ErrorMessage_Key;
		s_errorMessage.menu.fullscreen = qtrue;
		s_errorMessage.menu.wrapAround = qtrue;
		s_errorMessage.menu.showlogo = qtrue;		

		trap_Key_SetCatcher( KEYCATCH_UI );
		uis.menusp = 0;
		UI_PushMenu ( &s_errorMessage.menu );
		
		return;
	}

	s_main.menu.draw = Main_MenuDraw;
	s_main.menu.fullscreen = qtrue;
	s_main.menu.wrapAround = qtrue;
	s_main.menu.showlogo = qtrue;

	// RWA: Single Player removed from the main menu
	y = 134;
	s_main.skirmish.generic.type			= MTYPE_PTEXT;
	s_main.skirmish.generic.flags	    	= QMF_CENTER_JUSTIFY|QMF_PULSEIFFOCUS;
	s_main.skirmish.generic.x			    = MAIN_MENU_CENTER;
	s_main.skirmish.generic.y   			= y;
	s_main.skirmish.generic.id	    		= ID_SKIRMISH;
	s_main.skirmish.generic.callback		= Main_MenuEvent;
	s_main.skirmish.string			    	= "PRACTICE";	// RWA: was SKIRMISH
	s_main.skirmish.color				    = color_menu;
	s_main.skirmish.style		    		= style;

	y += MAIN_MENU_VERTICAL_SPACING;
	s_main.multiplayer.generic.type			= MTYPE_PTEXT;
	s_main.multiplayer.generic.flags		= QMF_CENTER_JUSTIFY|QMF_PULSEIFFOCUS;
	s_main.multiplayer.generic.x			= MAIN_MENU_CENTER;
	s_main.multiplayer.generic.y			= y;
	s_main.multiplayer.generic.id			= ID_MULTIPLAYER;
	s_main.multiplayer.generic.callback		= Main_MenuEvent;
	s_main.multiplayer.string				= "MULTIPLAYER";
	// RWA: RWA menu theme color
	s_main.multiplayer.color				= color_menu;
	s_main.multiplayer.style				= style;

	y += MAIN_MENU_VERTICAL_SPACING;
	s_main.setup.generic.type				= MTYPE_PTEXT;
	s_main.setup.generic.flags				= QMF_CENTER_JUSTIFY|QMF_PULSEIFFOCUS;
	s_main.setup.generic.x					= MAIN_MENU_CENTER;
	s_main.setup.generic.y					= y;
	s_main.setup.generic.id					= ID_SETUP;
	s_main.setup.generic.callback			= Main_MenuEvent;
	s_main.setup.string						= "SETUP";
	s_main.setup.color						= color_menu;
	s_main.setup.style						= style;	// RWA: one font size for every entry

	y += MAIN_MENU_VERTICAL_SPACING;	// RWA
	s_main.demos.generic.type				= MTYPE_PTEXT;
	s_main.demos.generic.flags				= QMF_CENTER_JUSTIFY|QMF_PULSEIFFOCUS;
	s_main.demos.generic.x					= MAIN_MENU_CENTER;
	s_main.demos.generic.y					= y;
	s_main.demos.generic.id					= ID_DEMOS;
	s_main.demos.generic.callback			= Main_MenuEvent;
	s_main.demos.string						= "DEMOS";
	s_main.demos.color						= color_menu;
	s_main.demos.style						= style;	// RWA

	// RWA: Credits (scrolling credits page)
	y += MAIN_MENU_VERTICAL_SPACING;
	s_main.credits.generic.type				= MTYPE_PTEXT;
	s_main.credits.generic.flags			= QMF_CENTER_JUSTIFY|QMF_PULSEIFFOCUS;
	s_main.credits.generic.x				= MAIN_MENU_CENTER;
	s_main.credits.generic.y				= y;
	s_main.credits.generic.id				= ID_CREDITS;
	s_main.credits.generic.callback			= Main_MenuEvent;
	s_main.credits.string					= "CREDITS";
	s_main.credits.color					= color_menu;
	s_main.credits.style					= style;

	y += MAIN_MENU_VERTICAL_SPACING;
	s_main.exit.generic.type				= MTYPE_PTEXT;
	s_main.exit.generic.flags				= QMF_CENTER_JUSTIFY|QMF_PULSEIFFOCUS;
	s_main.exit.generic.x					= MAIN_MENU_CENTER;
	s_main.exit.generic.y					= y;
	s_main.exit.generic.id					= ID_EXIT;
	s_main.exit.generic.callback			= Main_MenuEvent;
	s_main.exit.string						= "EXIT";
	// RWA: RWA menu theme color
	s_main.exit.color						= color_menu;
	s_main.exit.style						= style;


	s_main.name.generic.type			= MTYPE_PTEXT;
	s_main.name.generic.flags			= QMF_CENTER_JUSTIFY|QMF_PULSEIFFOCUS;
	s_main.name.generic.x				= 480;
	s_main.name.generic.y				= PLAYERMODEL_TEXTHEIGHT;
	s_main.name.generic.id				= ID_PLAYERNAME;
	s_main.name.generic.callback		= Main_MenuEvent;
	s_main.name.string					= s_main.playername;
	s_main.name.color					= text_color_normal;
	s_main.name.style					= style|UI_SMALLFONT;

	s_main.model.bitmap.generic.type      = MTYPE_BITMAP;
	s_main.model.bitmap.generic.flags     = QMF_INACTIVE;
	s_main.model.bitmap.generic.ownerdraw = Main_DrawPlayer;
	s_main.model.bitmap.generic.x	        = PLAYERMODEL_X;
	s_main.model.bitmap.generic.y	        = PLAYERMODEL_Y;
	s_main.model.bitmap.width	            = PLAYERMODEL_WIDTH;
	s_main.model.bitmap.height            = PLAYERMODEL_HEIGHT;

	Menu_AddItem( &s_main.menu,	&s_main.skirmish );
	Menu_AddItem( &s_main.menu,	&s_main.multiplayer );
	Menu_AddItem( &s_main.menu,	&s_main.setup );
	Menu_AddItem( &s_main.menu,	&s_main.demos );
	Menu_AddItem( &s_main.menu,	&s_main.credits );	// RWA
	Menu_AddItem( &s_main.menu,	&s_main.exit );
	Menu_AddItem( &s_main.menu,	&s_main.name );
	Menu_AddItem( &s_main.menu,	&s_main.model.bitmap);
	// prepare the player model
	UIE_PlayerInfo_InitModel(&s_main.model);

	trap_Key_SetCatcher( KEYCATCH_UI );
	uis.menusp = 0;
	UI_PushMenu ( &s_main.menu );
}





