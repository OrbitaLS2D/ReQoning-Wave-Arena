// Copyright (C) 1999-2000 Id Software, Inc.
//
/*
=======================================================================

PREFERENCES MENU

RWA: rewritten as a table-driven, three-column page (HUD and Game |
View & Weapon and Chat & Sound | Effects and Crosshair). On windows
narrower than about 16:10 the third column moves to a second page.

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

// RWA: art
#define ART_BACK0				"menu/art/back_0"
#define ART_BACK1				"menu/art/back_1"
#define ART_RESET0				"menu/art/reset_0"	// RWA: RESET button
#define ART_RESET1				"menu/art/reset_1"	// RWA: RESET button

#define	NUM_CROSSHAIRS			10

// RWA: layout
#define PREF_TOP				62		// first row of the panels
#define PREF_ROW				15		// row height
#define PREF_HEAD				20		// section header height
#define PREF_COLW_MIN			276		// narrowest column that fits label + control + slider value
#define PREF_LABELW				128		// label area (right-aligned) before the control, 16 chars
#define PREF_PANEL_BOTTOM		410

#define ID_PREF_BASE			100		// RWA: item ids are ID_PREF_BASE + table index
#define ID_PREF_BACK			10
#define ID_PREF_PAGE			11
#define ID_PREF_RESET			12	// RWA: RESET button

// RWA: choice lists
static const char *pref_offOn[] = { "Off", "On", NULL };
static const char *pref_speedNames[] = { "Off", "Crosshair", "Bottom Left", NULL };
static const char *pref_weaponBarNames[] = { "Off", "Q3 (name)", "Bottom + Ammo", "Left + Ammo", NULL };
static const char *pref_overlayNames[] = { "Off", "Top Right", "Bottom Right", NULL };
static const char *pref_autoActionNames[] = { "Off", "Record Demo", "Screenshot", "Both", NULL };
static const char *pref_demoMsgNames[] = { "Off", "Full", "Short", NULL };
static const char *pref_shotFormatNames[] = { "TGA", "JPEG", "PNG", NULL };	// RWA: r_screenshotFormat
static const char *pref_gunNames[] = { "Off", "Swaying", "Stable", NULL };
static const char *pref_chatPosNames[] = { "Bottom Left", "Top Left", NULL };
static const char *pref_hitBeepNames[] = { "Off", "Single Tone", "By Damage", NULL };
static const char *pref_killBeepNames[] = { "Off", "Ding", "Cha-Ching", "Gong", "Rimshot", NULL };
static const char *pref_gibNames[] = { "Off", "On", "Sparks", NULL };
static const char *pref_shadowNames[] = { "Off", "Blob", "Stencil", "Projected", NULL };
static const char *pref_railNames[] = { "Core", "Core + Rings", NULL };
static const int pref_railValues[] = { 1, 0 };
static const char *pref_lgNames[] = { "Original", "Thin", "Really Thin", NULL };
static const char *pref_identifyNames[] = { "Off", "All", "Teammates", NULL };

// RWA: the page. Columns: 0 = HUD / Game, 1 = View & Weapon / Chat & Sound,
// 2 = Effects / Crosshair. Defaults live in the cgame (cg_cvar.h) and are
// registered for the UI in ui_cvar.h.
static const rwaOption_t pref_items[] = {
	{ PT_SECTION,	0, "HUD" },
	{ PT_RADIO,		0, "Draw FPS",			"cg_drawFPS",			NULL, NULL, 0, 0, 0, 0, "Frames per second, top right" },
	{ PT_RADIO,		0, "Timer",				"cg_drawTimer",			NULL, NULL, 0, 0, 0, 0, "Match clock, top right" },
	{ PT_RADIO,		0, "Lagometer",			"cg_lagometer",			NULL, NULL, 0, 0, 0, 0, "Network graph, bottom right" },
	{ PT_RADIO,		0, "Ammo Warning",		"cg_drawAmmoWarning",	NULL, NULL, 0, 0, 0, 0, "LOW AMMO / OUT OF AMMO text" },
	{ PT_LIST,		0, "Speedometer",		"cg_drawSpeed",			pref_speedNames, NULL, 0, 0, 0, 0, "Your speed in units per second" },
	{ PT_LIST,		0, "Weapon Bar",		"cg_drawWeaponSelect",	pref_weaponBarNames, NULL, 0, 0, 0, PF_KEEPSIGN, "Weapon bar when switching weapons" },
	{ PT_LIST,		0, "Team Overlay",		"cg_drawTeamOverlay",	pref_overlayNames, NULL, 0, 0, 0, 0, "Teammates' health, armor, weapon and place" },
	{ PT_RADIO,		0, "Mini Scoreboard",	"cg_drawHudscore",		NULL, NULL, 0, 0, 0, 0, "Small live scoreboard, bottom right" },
	{ PT_RADIO,		0, "Medals",			"cg_drawRewards",		NULL, NULL, 0, 0, 0, 0, "Award medals and their announcer voice" },
	{ PT_RADIO,		0, "Center Prints",		"cg_drawCenterPrint",	NULL, NULL, 0, 0, 0, 0, "Messages in the middle of the screen" },
	{ PT_RADIO,		0, "Simple Items",		"cg_simpleItems",		NULL, NULL, 0, 0, 0, 0, "Picture instead of 3d object" },

	{ PT_SECTION,	0, "GAME" },
	{ PT_RADIO,		0, "Predict Items",		"cg_predictItems",		NULL, NULL, 0, 0, 0, 0, "Item pickup predicted" },
	{ PT_RADIO,		0, "Auto Hop",			"cg_autoHop",			NULL, NULL, 0, 0, 0, 0, "Hold jump to keep jumping (if the server allows it)" },
	{ PT_RADIO,		0, "Follow Killer",		"cg_followKiller",		NULL, NULL, 0, 0, 0, 0, "Spectating: follow whoever fragged the player" },
	{ PT_RADIO,		0, "Smooth Clients",	"cg_smoothClients",		NULL, NULL, 0, 0, 0, 0, "Other players movement predicted" },
	{ PT_RADIO,		0, "Defer Players",		"cg_deferPlayers",		NULL, NULL, 0, 0, 0, 0, "Load new player models at a quiet moment" },
	{ PT_LIST,		0, "Auto Action",		"cg_autoAction",		pref_autoActionNames, NULL, 0, 0, 0, 0, "Record each match / screenshot the scores" },
	{ PT_LIST,		0, "Demo Message",		"cl_drawRecording",		pref_demoMsgNames, NULL, 0, 0, 0, 0, "RECORDING text while a demo records" },
	{ PT_LIST,		0, "Screenshot Type",	"r_screenshotFormat",	pref_shotFormatNames, NULL, 0, 0, 0, 0, "Format for screenshots and Auto Action shots" },	// RWA

	{ PT_SECTION,	1, "VIEW & WEAPON" },
	{ PT_SLIDER,	1, "Field of View",		"cg_fov",				NULL, NULL, 60, 140, 1, 0, "Field of view angle (default 100)" },
	{ PT_FIELD,		1, "Zoom FOV",			"cg_zoomfov",			NULL, NULL, 1, 160, 5, PF_FLOAT, "Zoomed view angle (default 22.5)" },
	{ PT_RADIO,		1, "Widescreen FOV",	"cg_fovAdjust",			NULL, NULL, 0, 0, 0, 0, "Treat the FOV as 4:3 and widen it on wide screens" },
	{ PT_LIST,		1, "Gun",				"cg_drawGun",			pref_gunNames, NULL, 0, 0, 0, 0, "Your gun: hidden, swaying or held still" },
	{ PT_SLIDER,	1, "View Bobbing",		"cg_bob",				NULL, NULL, 0, 20, 0.05f, 0, "View bob while running (0 = none, 1 = stock)" },
	{ PT_SLIDER,	1, "Weapon Kick",		"cg_kickScale",			NULL, NULL, 0, 20, 0.05f, 0, "View kick when hit (0 = none, 1 = stock)" },
	{ PT_SLIDER,	1, "Damage Flash",		"cg_screenDamageAlpha",	NULL, NULL, 0, 51, 5, 0, "Red flash when hit (200 = stock, 0 = none)" },

	{ PT_SECTION,	1, "CHAT & SOUND" },
	{ PT_LIST,		1, "Chat Position",		"cg_chatPosition",		pref_chatPosNames, NULL, 0, 0, 0, 0, "Where everyone's chat is drawn" },
	{ PT_FIELD,		1, "Chat Lines",		"cg_chatHeight",		NULL, NULL, 0, 8, 2, 0, "Lines of chat shown (0-8)" },
	{ PT_FIELD,		1, "Chat Time",			"cg_chatTime",			NULL, NULL, 0, 60000, 5, 0, "How long chat stays (milliseconds)" },
	{ PT_FIELD,		1, "Team Chat Lines",	"cg_teamChatHeight",	NULL, NULL, 0, 8, 2, 0, "Lines of team chat shown (0-8)" },
	{ PT_FIELD,		1, "Team Chat Time",	"cg_teamChatTime",		NULL, NULL, 0, 60000, 5, 0, "How long team chat stays (milliseconds)" },
	{ PT_RADIO,		1, "Team Chats Only",	"cg_teamChatsOnly",		NULL, NULL, 0, 0, 0, 0, "Ignore chat that is not team chat" },
	{ PT_LIST,		1, "Hit Beep",			"cg_hitBeep",			pref_hitBeepNames, NULL, 0, 0, 0, 0, "Sound when your shots hit" },
	{ PT_LIST,		1, "Kill Beep",			"cg_killBeep",			pref_killBeepNames, NULL, 0, 0, 0, 0, "Sound when you frag someone" },
	{ PT_RADIO,		1, "Ambient Sounds",	"s_ambient",			NULL, NULL, 0, 0, 0, 0, "Map background sounds (wind, machines)" },

	{ PT_SECTION,	2, "EFFECTS" },
	{ PT_RADIO,		2, "Blood",				"com_blood",			NULL, NULL, 0, 0, 0, 0, "Blood when players are hit" },
	{ PT_LIST,		2, "Gibs",				"cg_gibs",				pref_gibNames, NULL, 0, 0, 0, 0, "Gibs: off, on, or a spray of sparks" },
	{ PT_RADIO,		2, "Grey Dead Bodies",	"cg_deadBodyDarken",	NULL, NULL, 0, 0, 0, 0, "Dead bodies turn grey (with an enemy model)" },
	{ PT_RADIO,		2, "Marks On Walls",	"cg_marks",				NULL, NULL, 0, 0, 0, 0, "Bullet holes and scorch marks" },
	{ PT_LIST,		2, "Shadows",			"cg_shadows",			pref_shadowNames, NULL, 0, 0, 0, 0, "Player shadows" },
	{ PT_RADIO,		2, "Ejecting Brass",	"cg_brassTime",			NULL, NULL, 0, 0, 0, PF_RESET, "Shell casings from MG and SG" },
	{ PT_RADIO,		2, "Muzzle Flash",		"cg_muzzleFlash",		NULL, NULL, 0, 0, 0, 0, "Flash at your own gun when firing" },
	{ PT_LIST,		2, "Rail Style",		"cg_oldRail",			pref_railNames, pref_railValues, 0, 0, 0, 0, "Railgun trail: core only, or core and rings" },
	{ PT_LIST,		2, "LG Beam",			"cg_lightningStyle",	pref_lgNames, NULL, 0, 0, 0, 0, "Lightning gun beam" },
	{ PT_RADIO,		2, "Bubble Trails",		"cg_bubbleTrail",		NULL, NULL, 0, 0, 0, 0, "Bubbles behind shots under water" },
	{ PT_RADIO,		2, "Shotgun Smoke",		"cg_smoke_SG",			NULL, NULL, 0, 0, 0, 0, "Smoke puff when a shotgun fires" },
	{ PT_SLIDER,	2, "RL Smoke",			"cg_smokeRadius_RL",	NULL, NULL, 0, 16, 4, 0, "Rocket smoke trail size (0 = no trail)" },
	{ PT_SLIDER,	2, "GL Smoke",			"cg_smokeRadius_GL",	NULL, NULL, 0, 16, 8, 0, "Grenade smoke trail size (0 = no trail)" },
	{ PT_RADIO,		2, "True Shotgun",		"cg_trueShotgun",		NULL, NULL, 0, 0, 0, 0, "Draw the real shotgun pellet pattern" },

	{ PT_SECTION,	2, "CROSSHAIR" },
	{ PT_CROSSHAIR,	2, "Crosshair",			"cg_drawCrosshair",		NULL, NULL, 0, NUM_CROSSHAIRS, 0, 0, "Click or use the arrows to change" },
	{ PT_LIST,		2, "Identify Target",	"cg_drawCrosshairNames", pref_identifyNames, NULL, 0, 0, 0, 0, "Name of the player under the crosshair" },
};
#define NUM_PREF_ITEMS	( sizeof( pref_items ) / sizeof( pref_items[0] ) )

typedef struct {
	menuframework_s		menu;

	rwaOptionWidget_t	w[NUM_PREF_ITEMS];	// RWA: one widget per pref_items row
	menutext_s			pageButton;	// RWA: PAGE 1 / PAGE 2
	menubitmap_s		back;
	menubitmap_s		reset;	// RWA: RESET button

	int					columns;	// RWA: 3, or 2 with a second page
	int					page;
	float				colX[3];
	float				colW;
	float				colBottom[3];

	qhandle_t			crosshairShader[NUM_CROSSHAIRS];
} preferences_t;

static preferences_t s_preferences;


/*
=================
Pref_Common / Pref_Load / Pref_Store

RWA: shorthands for the option helpers in ui_rwa.c
=================
*/
static menucommon_s *Pref_Common( int i ) {
	return UI_RWA_OptionCommon( &pref_items[i], &s_preferences.w[i] );
}

static void Pref_Load( int i ) {
	UI_RWA_OptionLoad( &pref_items[i], &s_preferences.w[i] );
}

static void Pref_Store( int i ) {
	UI_RWA_OptionStore( &pref_items[i], &s_preferences.w[i] );
}

/*
=================
Pref_ShowPage

RWA: two-page mode hides the controls of the other page
=================
*/
static void Pref_ShowPage( int page ) {
	menucommon_s	*c;
	int				i;

	s_preferences.page = page;
	for ( i = 0; i < NUM_PREF_ITEMS; i++ ) {
		c = Pref_Common( i );
		if ( !c ) {
			continue;
		}
		if ( s_preferences.w[i].page == page ) {	// RWA: show only the picked page
			c->flags &= ~( QMF_HIDDEN | QMF_INACTIVE );
		} else {
			c->flags |= ( QMF_HIDDEN | QMF_INACTIVE );
		}
	}
	s_preferences.pageButton.string = page ? "< PAGE 1" : "PAGE 2 >";	// RWA
}

/*
=================
Preferences_Event

RWA: Back, the page button, then the pref_items rows
=================
*/
static void Preferences_Event( void *ptr, int notification ) {
	int		id, i;

	id = ((menucommon_s*)ptr)->id;	// RWA

	if ( id == ID_PREF_BACK ) {	// RWA
		if ( notification == QM_ACTIVATED ) {
			UI_PopMenu();
		}
		return;
	}
	// RWA: RESET restores only the Preferences cvars to their defaults
	if ( id == ID_PREF_RESET ) {
		if ( notification == QM_ACTIVATED ) {
			for ( i = 0; i < NUM_PREF_ITEMS; i++ ) {
				if ( pref_items[i].type != PT_SECTION && pref_items[i].cvar ) {
					trap_Cvar_Reset( pref_items[i].cvar );
				}
			}
			for ( i = 0; i < NUM_PREF_ITEMS; i++ ) {
				if ( pref_items[i].type != PT_SECTION ) {
					Pref_Load( i );
				}
			}
		}
		return;
	}
	if ( id == ID_PREF_PAGE ) {	// RWA
		if ( notification == QM_ACTIVATED ) {
			Pref_ShowPage( !s_preferences.page );
		}
		return;
	}

	i = id - ID_PREF_BASE;	// RWA: pref_items row
	if ( i < 0 || i >= NUM_PREF_ITEMS ) {
		return;
	}

	if ( pref_items[i].type == PT_FIELD ) {	// RWA: fields store when they lose focus
		if ( notification == QM_LOSTFOCUS ) {
			Pref_Store( i );
		}
		return;
	}
	if ( notification != QM_ACTIVATED ) {
		return;
	}
	// RWA: crosshair list wraps around
	if ( pref_items[i].type == PT_CROSSHAIR ) {
		s_preferences.w[i].list.curvalue = ( s_preferences.w[i].list.curvalue + 1 ) % NUM_CROSSHAIRS;
	}
	Pref_Store( i );
}

/*
=================
Crosshair_Key

RWA: arrows step the crosshair both ways (click / Enter step forward)
=================
*/
static sfxHandle_t Crosshair_Key( menulist_s *s, int key ) {
	if ( key == K_LEFTARROW || key == K_KP_LEFTARROW ) {
		s->curvalue = ( s->curvalue + NUM_CROSSHAIRS - 1 ) % NUM_CROSSHAIRS;
	} else if ( key == K_RIGHTARROW || key == K_KP_RIGHTARROW ) {
		s->curvalue = ( s->curvalue + 1 ) % NUM_CROSSHAIRS;
	} else {
		return 0;
	}
	trap_Cvar_SetValue( "cg_drawCrosshair", s->curvalue );
	return menu_move_sound;
}

/*
=================
Preferences_Key

RWA: left / right on the crosshair item step through the crosshairs
=================
*/
static sfxHandle_t Preferences_Key( int key ) {
	menucommon_s	*item;
	int				i;

	item = Menu_ItemAtCursor( &s_preferences.menu );
	if ( item ) {
		i = item->id - ID_PREF_BASE;
		if ( i >= 0 && i < NUM_PREF_ITEMS && pref_items[i].type == PT_CROSSHAIR ) {
			sfxHandle_t	sound;

			sound = Crosshair_Key( &s_preferences.w[i].list, key );
			if ( sound ) {
				return sound;
			}
		}
	}
	return Menu_DefaultKey( &s_preferences.menu, key );	// RWA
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
		UI_DrawString( x + SMALLCHAR_WIDTH, y, "Off", style|UI_LEFT, color );	// RWA
		return;
	}
	UI_DrawHandlePic( x + SMALLCHAR_WIDTH, y - 4, 24, 24, s_preferences.crosshairShader[s->curvalue] );
}

/*
=================
Preferences_Statusbar
=================
*/
static void Preferences_Statusbar( void *self ) {
	int		i;

	i = ((menucommon_s*)self)->id - ID_PREF_BASE;	// RWA: status line of a pref_items row
	if ( i < 0 || i >= NUM_PREF_ITEMS || !pref_items[i].status ) {
		return;
	}
	UI_DrawString( 320, PREF_PANEL_BOTTOM + 8, pref_items[i].status, UI_CENTER|UI_SMALLFONT, rwa_hintColor );
}

/*
=================
Preferences_Draw

RWA: background panels, section headers and slider values, then the items
=================
*/
static void Preferences_Draw( void ) {
	const rwaOption_t	*p;
	rwaOptionWidget_t	*w;
	int					i, slot;
	float				x;

	UI_RWA_DrawBanner( "PREFERENCES" );

	for ( slot = 0; slot < s_preferences.columns; slot++ ) {
		UI_RWA_DrawPanel( s_preferences.colX[slot], PREF_TOP - 6, s_preferences.colW - 3, PREF_PANEL_BOTTOM - PREF_TOP + 6 );
	}

	for ( i = 0; i < NUM_PREF_ITEMS; i++ ) {
		p = &pref_items[i];
		w = &s_preferences.w[i];
		if ( w->page != s_preferences.page ) {
			continue;
		}
		if ( p->type == PT_SECTION ) {
			x = w->x - PREF_LABELW - 6;
			UI_RWA_DrawSection( x, w->y, s_preferences.colW - 22, p->label );
		}
	}

	Menu_Draw( &s_preferences.menu );

	// RWA: slider values, right of the slider bar
	for ( i = 0; i < NUM_PREF_ITEMS; i++ ) {
		UI_RWA_OptionDrawValue( &pref_items[i], &s_preferences.w[i] );
	}
}

/*
=================
Preferences_MenuInit

RWA: builds the page from pref_items
=================
*/
static void Preferences_MenuInit( void ) {
	const rwaOption_t	*p;
	rwaOptionWidget_t		*w;
	menucommon_s		*c;
	int					i, slot, col, y[3];
	float				left, width;

	memset( &s_preferences, 0 ,sizeof(preferences_t) );

	Preferences_Cache();

	s_preferences.menu.wrapAround = qtrue;
	s_preferences.menu.fullscreen = qtrue;
	s_preferences.menu.draw = Preferences_Draw;
	s_preferences.menu.key = Preferences_Key;

	// RWA: three columns when they fit, otherwise two columns and a second page
	left = UI_RWA_Left() + 4;
	width = UI_RWA_Width() - 8;
	s_preferences.columns = 3;
	if ( width / 3 < PREF_COLW_MIN ) {
		s_preferences.columns = 2;
	}
	s_preferences.colW = width / s_preferences.columns;
	for ( slot = 0; slot < 3; slot++ ) {
		s_preferences.colX[slot] = left + s_preferences.colW * slot;
		y[slot] = PREF_TOP;
	}

	for ( i = 0; i < NUM_PREF_ITEMS; i++ ) {
		p = &pref_items[i];
		w = &s_preferences.w[i];
		col = p->column;
		slot = col;
		w->page = 0;
		if ( s_preferences.columns == 2 && col == 2 ) {
			slot = 0;
			w->page = 1;
		}
		w->x = s_preferences.colX[slot] + 4 + PREF_LABELW + 6;
		if ( p->type == PT_SECTION ) {
			if ( y[col] > PREF_TOP ) {
				y[col] += 6;
			}
			w->y = y[col];
			y[col] += PREF_HEAD;
			continue;
		}
		w->y = y[col];
		y[col] += ( p->type == PT_CROSSHAIR ) ? PREF_ROW + 8 : PREF_ROW;

		UI_RWA_OptionSetup( p, w, ID_PREF_BASE + i, Preferences_Event, Preferences_Statusbar );
		c = Pref_Common( i );
		if ( p->type == PT_CROSSHAIR ) {
			c->type = MTYPE_TEXT;
			c->name = p->label;
			c->flags = QMF_PULSEIFFOCUS|QMF_SMALLFONT|QMF_NODEFAULTINIT|QMF_OWNERDRAW;
			c->callback = Preferences_Event;
			c->statusbar = Preferences_Statusbar;
			c->id = ID_PREF_BASE + i;
			c->x = w->x;
			c->y = w->y;
			c->ownerdraw = Crosshair_Draw;
			c->top = w->y - 4;
			c->bottom = w->y + 20;
			c->left = w->x - ( strlen( p->label ) + 1 ) * SMALLCHAR_WIDTH;
			c->right = w->x + 48;
		}
		Menu_AddItem( &s_preferences.menu, c );
		Pref_Load( i );
	}

	// RWA: page button (two-page mode only)
	s_preferences.pageButton.generic.type = MTYPE_PTEXT;
	s_preferences.pageButton.generic.flags = QMF_RIGHT_JUSTIFY|QMF_PULSEIFFOCUS;
	s_preferences.pageButton.generic.id = ID_PREF_PAGE;
	s_preferences.pageButton.generic.callback = Preferences_Event;
	s_preferences.pageButton.generic.x = left + width - 4;
	s_preferences.pageButton.generic.y = 480 - 44;
	s_preferences.pageButton.string = "PAGE 2 >";
	s_preferences.pageButton.style = UI_RIGHT|UI_SMALLFONT;
	s_preferences.pageButton.color = color_menu;
	if ( s_preferences.columns == 2 ) {
		Menu_AddItem( &s_preferences.menu, &s_preferences.pageButton );
	}

	s_preferences.back.generic.type	    = MTYPE_BITMAP;
	s_preferences.back.generic.name     = ART_BACK0;
	s_preferences.back.generic.flags    = QMF_LEFT_JUSTIFY|QMF_PULSEIFFOCUS;
	s_preferences.back.generic.callback = Preferences_Event;
	s_preferences.back.generic.id	    = ID_PREF_BACK;	// RWA
	s_preferences.back.generic.x		= left - 8;	// RWA: left edge of the layout
	s_preferences.back.generic.y		= 480-64;
	s_preferences.back.width  		    = 128;
	s_preferences.back.height  		    = 64;
	s_preferences.back.focuspic         = ART_BACK1;
	Menu_AddItem( &s_preferences.menu, &s_preferences.back );

	// RWA: RESET button, bottom right, mirroring BACK
	s_preferences.reset.generic.type     = MTYPE_BITMAP;
	s_preferences.reset.generic.name     = ART_RESET0;
	s_preferences.reset.generic.flags    = QMF_RIGHT_JUSTIFY|QMF_PULSEIFFOCUS;
	s_preferences.reset.generic.callback = Preferences_Event;
	s_preferences.reset.generic.id       = ID_PREF_RESET;
	s_preferences.reset.generic.x        = left + width + 8;
	s_preferences.reset.generic.y        = 480-64;
	s_preferences.reset.width            = 128;
	s_preferences.reset.height           = 64;
	s_preferences.reset.focuspic         = ART_RESET1;
	Menu_AddItem( &s_preferences.menu, &s_preferences.reset );

	// RWA: fields are cleared by Menu_AddItem, so load every value again
	for ( i = 0; i < NUM_PREF_ITEMS; i++ ) {
		if ( pref_items[i].type != PT_SECTION ) {
			Pref_Load( i );
		}
	}
	Pref_ShowPage( 0 );
}


/*
===============
Preferences_Cache
===============
*/
void Preferences_Cache( void ) {
	int		n;

	trap_R_RegisterShaderNoMip( ART_BACK0 );
	trap_R_RegisterShaderNoMip( ART_BACK1 );
	trap_R_RegisterShaderNoMip( ART_RESET0 );	// RWA: RESET button
	trap_R_RegisterShaderNoMip( ART_RESET1 );	// RWA: RESET button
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
