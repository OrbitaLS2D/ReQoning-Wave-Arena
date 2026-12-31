// Copyright (C) 1999-2000 Id Software, Inc.
//
/*
=======================================================================

PREFERENCES MENU

RWA: rewritten as a table-driven, three-column page (HUD and Game |
View & Weapon and Chat & Sound | Effects and Crosshair), laid out like
the System page. Multi-choice settings show their value as plain text.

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
#define PREF_TOP				59      // first row of the panels
#define PREF_ROW				14		// row height; 14 fits the screen-effect and plum rows
#define PREF_SLIDER_BOX_GAP		3		// RWA: extra space between a slider and a boxed value below it
#define PREF_SLIDER_SLIDER_GAP	6		// RWA: extra space between two sliders in a row
#define PREF_FIELD_SLIDER_GAP	5		// RWA: extra space between a boxed value and a slider below it
#define PREF_SLIDER_SECTION_GAP	4		// RWA: extra space between a slider and the next section header
#define PREF_SLIDER_NEXT_GAP	3		// RWA: extra space between a slider and a plain value below it
#define PREF_PREV_SLIDER_GAP	3		// RWA: extra space between a plain value and a slider below it
#define PREF_HEAD				15      // section header height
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
static const char *pref_gunNames[] = { "Off", "Swaying", "Stable", "See-through", NULL };
static const char *pref_gunPosNames[] = { "Left", "Center", "Default", "Right", NULL };
static const int pref_gunPosValues[] = { 18, 3, 0, -10 };
static const char *pref_plumNames[] = { "All Weapons", "AoE Weapons", "Off", NULL };
static const char *pref_plumStyleNames[] = { "1-Color Fade", "Damage Colors", "Weap Colors", NULL };
static const int pref_plumStyleValues[] = { 1, 2, 3 };
static const char *pref_hitStyleNames[] = { "No", "Damage Color", "Color Flash", "Pulse", "Damage Pulse", "Color Pulse", NULL };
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
// 2 = Effects / Crosshair. Rows follow the approved mockup order; settings not
// on the mockup follow their section. CROSSHAIR stays in column 2: with the
// extra settings, column 0 has no room for it at a readable row height.
// Defaults live in the cgame (cg_cvar.h) and are
// registered for the UI in ui_cvar.h.
static const rwaOption_t pref_items[] = {

	{ PT_SECTION,	0, "HUD" },
	{ PT_RADIO,		0, "Draw FPS",			"cg_drawFPS",			NULL, NULL, 0, 0, 0, 0, "Frames per second, top right" },
	{ PT_RADIO,		0, "Lagometer",			"cg_lagometer",			NULL, NULL, 0, 0, 0, 0, "Network graph, bottom right" },
	{ PT_RADIO,		0, "Mini Scoreboard",	"cg_drawHudscore",		NULL, NULL, 0, 0, 0, 0, "Small live scoreboard, bottom right" },
	{ PT_RADIO,		0, "Timer",				"cg_drawTimer",			NULL, NULL, 0, 0, 0, 0, "Match clock, top right" },
	{ PT_RADIO,		0, "Ammo Warning",		"cg_drawAmmoWarning",	NULL, NULL, 0, 0, 0, 0, "LOW AMMO / OUT OF AMMO text" },
	{ PT_RADIO,		0, "Simple Items",		"cg_simpleItems",		NULL, NULL, 0, 0, 0, 0, "Picture instead of 3d object" },
	{ PT_LIST,		0, "Speedometer",		"cg_drawSpeed",			pref_speedNames, NULL, 0, 0, 0, 0, "Your speed in units per second" },
	{ PT_LIST,		0, "Weapon Bar",		"cg_drawWeaponSelect",	pref_weaponBarNames, NULL, 0, 0, 0, PF_KEEPSIGN, "Weapon bar when switching weapons" },
	{ PT_LIST,		0, "Team Overlay",		"cg_drawTeamOverlay",	pref_overlayNames, NULL, 0, 0, 0, 0, "Teammates' health, armor, weapon and place" },
	{ PT_RADIO,		0, "Medals",			"cg_drawRewards",		NULL, NULL, 0, 0, 0, 0, "Award medals and their announcer voice" },
	{ PT_RADIO,		0, "Center Prints",		"cg_drawCenterPrint",	NULL, NULL, 0, 0, 0, 0, "Messages in the middle of the screen" },
	{ PT_LIST,		0, "Damage Numbers",	"cg_damagePlum",		pref_plumNames, NULL, 0, 0, 0, PF_STRING, "Floating damage numbers: all weapons, area weapons, or off" },
	{ PT_LIST,		0, "Damage Num Style",	"cg_damagePlumColorStyle", pref_plumStyleNames, pref_plumStyleValues, 0, 0, 0, 0, "Damage number colors: fade, by damage, or by weapon" },
	{ PT_RADIO,		0, "Score Numbers",		"cg_scorePlums",		NULL, NULL, 0, 0, 0, 0, "Floating score numbers when you score" },

	{ PT_SECTION,	0, "GAME" },
	{ PT_RADIO,		0, "Predict Items",		"cg_predictItems",		NULL, NULL, 0, 0, 0, 0, "Item pickup predicted" },
	{ PT_RADIO,		0, "Follow Killer",		"cg_followKiller",		NULL, NULL, 0, 0, 0, 0, "Spectating: follow whoever fragged the player" },
	{ PT_LIST,		0, "Demo Message",		"cl_drawRecording",		pref_demoMsgNames, NULL, 0, 0, 0, 0, "RECORDING text while a demo records" },
	{ PT_LIST,		0, "Auto Action",		"cg_autoAction",		pref_autoActionNames, NULL, 0, 0, 0, 0, "Record each match / screenshot the scores" },
	{ PT_RADIO,		0, "Auto Hop",			"cg_autoHop",			NULL, NULL, 0, 0, 0, 0, "Hold jump to keep jumping (if the server allows it)" },
	{ PT_RADIO,		0, "Smooth Clients",	"cg_smoothClients",		NULL, NULL, 0, 0, 0, 0, "Other players movement predicted" },
	{ PT_RADIO,		0, "Defer Players",		"cg_deferPlayers",		NULL, NULL, 0, 0, 0, 0, "Load new player models at a quiet moment" },
	{ PT_LIST,		0, "Screenshot Type",	"r_screenshotFormat",	pref_shotFormatNames, NULL, 0, 0, 0, 0, "Format for screenshots and Auto Action shots" },	// RWA

	{ PT_SECTION,	1, "VIEW & WEAPON" },
	{ PT_RADIO,		1, "Widescreen FOV",	"cg_fovAdjust",			NULL, NULL, 0, 0, 0, 0, "Treat the FOV as 4:3 and widen it on wide screens" },
	{ PT_SLIDER,	1, "View Bobbing",		"cg_bob",				NULL, NULL, 0, 20, 0.05f, 0, "View bob while running (0 = none, 1 = stock)" },
	{ PT_LIST,		1, "Gun",				"cg_drawGun",			pref_gunNames, NULL, 0, 0, 0, 0, "Your gun: hidden, swaying, held still, or see-through" },
	{ PT_LIST,		1, "Gun Position",		"cg_gunY",				pref_gunPosNames, pref_gunPosValues, 0, 0, 0, 0, "Gun on the left, center, default, or right" },
	{ PT_LIST,		1, "LG Beam",			"cg_lightningStyle",	pref_lgNames, NULL, 0, 0, 0, 0, "Lightning gun beam" },
	{ PT_LIST,		1, "Rail Style",		"cg_oldRail",			pref_railNames, pref_railValues, 0, 0, 0, 0, "Railgun trail: core only, or core and rings" },
	{ PT_SLIDER,	1, "Field of View",		"cg_fov",				NULL, NULL, 60, 140, 1, 0, "Field of view angle (default 100)" },
	{ PT_FIELD,		1, "Zoom FOV",			"cg_zoomfov",			NULL, NULL, 1, 160, 5, PF_FLOAT, "Zoomed view angle (default 22.5)" },

	{ PT_SECTION,	1, "CHAT & SOUND" },
	{ PT_RADIO,		1, "Team Chats Only",	"cg_teamChatsOnly",		NULL, NULL, 0, 0, 0, 0, "Ignore chat that is not team chat" },
	{ PT_LIST,		1, "Chat Position",		"cg_chatPosition",		pref_chatPosNames, NULL, 0, 0, 0, 0, "Where everyone's chat is drawn" },
	{ PT_FIELD,		1, "Team Chat Lines",	"cg_teamChatHeight",	NULL, NULL, 0, 8, 2, 0, "Lines of team chat shown (0-8)" },
	{ PT_FIELD,		1, "Team Chat Time",	"cg_teamChatTime",		NULL, NULL, 0, 60000, 5, PF_SECONDS, "How long team chat stays, in seconds" },
	{ PT_FIELD,		1, "Chat Lines",		"cg_chatHeight",		NULL, NULL, 0, 8, 2, 0, "Lines of chat shown (0-8)" },
	{ PT_FIELD,		1, "Chat Time",			"cg_chatTime",			NULL, NULL, 0, 60000, 5, PF_SECONDS, "How long chat stays, in seconds" },
	{ PT_LIST,		1, "Hit Beep",			"cg_hitBeep",			pref_hitBeepNames, NULL, 0, 0, 0, 0, "Sound when your shots hit" },
	{ PT_LIST,		1, "Kill Beep",			"cg_killBeep",			pref_killBeepNames, NULL, 0, 0, 0, 0, "Sound when you frag someone" },
	{ PT_RADIO,		1, "Ambient Sounds",	"s_ambient",			NULL, NULL, 0, 0, 0, 0, "Map background sounds (wind, machines)" },

	{ PT_SECTION,	2, "EFFECTS" },
	{ PT_RADIO,		2, "Blood",				"com_blood",			NULL, NULL, 0, 0, 0, 0, "Blood when players are hit" },
	{ PT_SLIDER,	2, "Screen Shake On Hit",	"cg_kickScale",		NULL, NULL, 0, 20, 0.05f, 0, "Screen shake when hit (0 = off)" },
	{ PT_SLIDER,	2, "Damage Flash",		"cg_screenDamageAlpha",	NULL, NULL, 0, 255, 1, 0, "Red flash when hit (200 = stock, 0 = none)" },
	{ PT_RADIO,		2, "Water Warp",		"cg_waterWarp",			NULL, NULL, 0, 0, 0, 0, "View warp while underwater" },
	{ PT_RADIO,		2, "Vignette",			"cg_vignette",			NULL, NULL, 0, 0, 0, 0, "Darken the edges of the screen" },
	{ PT_RADIO,		2, "Grey Dead Bodies",	"cg_deadBodyDarken",	NULL, NULL, 0, 0, 0, 0, "Dead bodies turn grey (with an enemy model)" },
	{ PT_RADIO,		2, "Marks On Walls",	"cg_marks",				NULL, NULL, 0, 0, 0, 0, "Bullet holes and scorch marks" },
	{ PT_RADIO,		2, "Ejecting Brass",	"cg_brassTime",			NULL, NULL, 0, 0, 0, PF_RESET, "Shell casings from MG and SG" },
	{ PT_RADIO,		2, "Bubble Trails",		"cg_bubbleTrail",		NULL, NULL, 0, 0, 0, 0, "Bubbles behind shots under water" },
	{ PT_RADIO,		2, "Muzzle Flash",		"cg_muzzleFlash",		NULL, NULL, 0, 0, 0, 0, "Flash at your own gun when firing" },
	{ PT_RADIO,		2, "Shotgun Smoke",		"cg_smoke_SG",			NULL, NULL, 0, 0, 0, 0, "Smoke puff when a shotgun fires" },
	{ PT_RADIO,		2, "True Shotgun",		"cg_trueShotgun",		NULL, NULL, 0, 0, 0, 0, "Draw the real shotgun pellet pattern" },
	{ PT_LIST,		2, "Gibs",				"cg_gibs",				pref_gibNames, NULL, 0, 0, 0, 0, "Gibs: off, on, or a spray of sparks" },
	{ PT_LIST,		2, "Shadows",			"cg_shadows",			pref_shadowNames, NULL, 0, 0, 0, 0, "Player shadows" },
	{ PT_SLIDER,	2, "RL Smoke",			"cg_smokeRadius_RL",	NULL, NULL, 0, 16, 4, 0, "Rocket smoke trail size (0 = no trail)" },
	{ PT_SLIDER,	2, "GL Smoke",			"cg_smokeRadius_GL",	NULL, NULL, 0, 16, 8, 0, "Grenade smoke trail size (0 = no trail)" },

	{ PT_SECTION,	2, "CROSSHAIR" },
	{ PT_CROSSHAIR,	2, "Crosshair",			"cg_drawCrosshair",		NULL, NULL, 0, NUM_CROSSHAIRS, 0, 0, "Click or use the arrows to change" },
	{ PT_LIST,		2, "Identify Target",	"cg_drawCrosshairNames", pref_identifyNames, NULL, 0, 0, 0, 0, "Name of the player under the crosshair" },
	{ PT_LIST,		2, "Hit Style",			"cg_crosshairHitStyle",	pref_hitStyleNames, NULL, 0, 0, 0, 0, "Crosshair reaction when your shots hit" },
	{ PT_RADIO,		2, "Health Color",		"cg_crosshairHealth",	NULL, NULL, 0, 0, 0, 0, "Crosshair color follows your health" },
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

	style = UI_MenuFont( s->generic.flags );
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
		int	cx = x;

		// draw cursor
		UI_FillRect( s->generic.left, s->generic.top, s->generic.right-s->generic.left+1, s->generic.bottom-s->generic.top+1, listbar_color ); 
		if ( s->generic.flags & QMF_RWA_COLALIGN ) {	// RWA: arrow just left of the crosshair or "Off"
			if ( !s->curvalue ) {
				cx = s->generic.rwaRight - UI_StringWidthN( "Off", -1, UI_MenuFont( s->generic.flags ) ) - SMALLCHAR_WIDTH;
			} else {
				cx = s->generic.rwaRight - 24 - SMALLCHAR_WIDTH;
			}
		}
		UI_DrawChar( cx, y, 13, UI_CENTER|UI_BLINK|UI_SMALLFONT, color);
	}

	if ( s->generic.flags & QMF_RWA_COLALIGN ) {	// RWA: Preferences: label left with the header, crosshair on the right
		UI_DrawString( s->generic.rwaLabelX, y, s->generic.name, style|UI_LEFT, color );
		// RWA: crosshair (or "Off") plain on the right, no box or arrows
		if( !s->curvalue ) {
			UI_DrawString( s->generic.rwaRight, y, "Off", style|UI_RIGHT, color );
		} else {
			UI_DrawHandlePic( s->generic.rwaRight - 24, y - 4, 24, 24, s_preferences.crosshairShader[s->curvalue] );
		}
		return;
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
static int Preferences_Slot( int i );

static void Preferences_Draw( void ) {
	const rwaOption_t	*p;
	rwaOptionWidget_t	*w;
	int					i, slot;
	float				x;

	UI_RWA_DrawBanner( "PREFERENCES" );

	// RWA: one outer frame around the columns, as on the System page
	UI_RWA_DrawPanel( s_preferences.colX[0], PREF_TOP - 6,
		s_preferences.colX[s_preferences.columns - 1] + s_preferences.colW - 3 - s_preferences.colX[0],
		PREF_PANEL_BOTTOM - PREF_TOP + 6 );

	for ( i = 0; i < NUM_PREF_ITEMS; i++ ) {
		p = &pref_items[i];
		w = &s_preferences.w[i];
		if ( w->page != s_preferences.page ) {
			continue;
		}
		if ( p->type == PT_SECTION ) {
			x = w->x - PREF_LABELW - 6;
			UI_RWA_DrawSettingsSection( x, w->y, s_preferences.colW - 22, p->label );
		}
	}

	// RWA: alternating scoreboard-style row shading, drawn under the highlight
	{
		int		stripe[3] = { 0, 0, 0 };
		int		slot2;
		float	rh;
		for ( i = 0; i < NUM_PREF_ITEMS; i++ ) {
			p = &pref_items[i];
			w = &s_preferences.w[i];
			if ( w->page != s_preferences.page || p->type == PT_SECTION ) {
				continue;
			}
			slot2 = Preferences_Slot( i );
			rh = ( p->type == PT_CROSSHAIR ) ? PREF_ROW + 8 : PREF_ROW;
			if ( stripe[slot2] & 1 ) {
				UI_RWA_DrawRowShade( s_preferences.colX[slot2] + 2, w->y - 1, s_preferences.colW - 7, rh );
			}
			stripe[slot2]++;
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
Preferences_AlignColumns

RWA: same treatment as the System page. Each label starts at the left edge
of its column header (colX + 4). Options end at the column's right inner
edge, with a gap before the next column or the outer frame. Sliders are
short and start after the longest label of their column. Called after
Menu_AddItem, which sets the default bounds.
=================
*/
#define PREF_RIGHT_MARGIN	6	// RWA: gap between an option and the column edge
#define PREF_VALUE_GAP		4	// RWA: gap between a slider bar and its value
#define PREF_LABEL_GAP		12	// RWA: gap between the longest label and a slider bar
#define PREF_SLIDER_MAX		64	// RWA: short sliders, grouped on the right
#define PREF_SLIDER_MIN		32	// RWA: shortest usable bar

static int Preferences_Slot( int i ) {
	return pref_items[i].column;	// RWA: one page, slot is the column
}

// RWA: longest label shown in a slot (both pages share slot 0 in two-column mode,
// so use the longest of either page for a steady slider position)
static int Preferences_MaxLabelWidth( int slot ) {
	int	i, w, maxw = 0;

	for ( i = 0; i < NUM_PREF_ITEMS; i++ ) {
		if ( pref_items[i].type == PT_SECTION || Preferences_Slot( i ) != slot ) {
			continue;
		}
		w = UI_StringWidthN( pref_items[i].label, -1, UI_SMALLFONT );
		if ( w > maxw ) {
			maxw = w;
		}
	}
	return maxw;
}

/*
=================
Preferences_CyclerWidth

RWA: width of a cycler box: the widest choice of this list plus both arrow
zones, but no wider than the room left beside this row's label, and no
wider than PREF_CYCLER_MAX.
=================
*/
#define PREF_CYCLER_ARROW	12	// RWA: width of each arrow zone inside the box
#define PREF_CYCLER_MAX		96	// RWA: widest cycler box (mockup about 93)
#define PREF_CYCLER_MIN		56	// RWA: narrowest cycler box
#define PREF_CYCLER_GAP		6	// RWA: gap between a label and its cycler

static int Preferences_CyclerWidth( int i, int slot ) {
	int		k, w, maxw = 0, room;

	if ( pref_items[i].type == PT_CROSSHAIR ) {
		maxw = 24;
	} else {
		for ( k = 0; pref_items[i].names[k]; k++ ) {
			w = UI_StringWidthN( pref_items[i].names[k], -1, UI_SMALLFONT );
			if ( w > maxw ) {
				maxw = w;
			}
		}
	}
	maxw += 2 * PREF_CYCLER_ARROW + 4;
	if ( maxw < PREF_CYCLER_MIN ) {
		maxw = PREF_CYCLER_MIN;
	}
	if ( maxw > PREF_CYCLER_MAX ) {
		maxw = PREF_CYCLER_MAX;
	}
	room = (int)( s_preferences.colX[slot] + s_preferences.colW - 3 - PREF_RIGHT_MARGIN )
		- (int)( s_preferences.colX[slot] + 4 )
		- UI_StringWidthN( pref_items[i].label, -1, UI_SMALLFONT ) - PREF_CYCLER_GAP;
	if ( maxw > room ) {
		maxw = room;
	}
	return maxw;
}

static void Preferences_AlignColumns( void ) {
	menucommon_s	*c;
	rwaOptionWidget_t	*w;
	int				i, slot, barw, numw, barEnd, avail;

	for ( i = 0; i < NUM_PREF_ITEMS; i++ ) {
		c = Pref_Common( i );
		if ( !c ) {
			continue;
		}
		w = &s_preferences.w[i];
		slot = Preferences_Slot( i );
		c->flags |= QMF_RWA_COLALIGN | QMF_RWA_COMPACT;
		c->rwaLabelX = (int)( s_preferences.colX[slot] + 4 );
		c->rwaRight = (int)( s_preferences.colX[slot] + s_preferences.colW - 3 - PREF_RIGHT_MARGIN );
		c->left = c->rwaLabelX - 2;
		c->right = c->rwaRight + 2;

		if ( pref_items[i].type == PT_SLIDER ) {
			// RWA: every slider reserves the same space for its value
			numw = UI_StringWidthN( "0.00", -1, UI_SMALLFONT );
			if ( UI_StringWidthN( "255", -1, UI_SMALLFONT ) > numw ) {
				numw = UI_StringWidthN( "255", -1, UI_SMALLFONT );
			}
			barEnd = c->rwaRight - PREF_VALUE_GAP - numw;
			avail = barEnd - ( c->rwaLabelX + Preferences_MaxLabelWidth( slot ) + PREF_LABEL_GAP );
			barw = avail < PREF_SLIDER_MAX ? avail : PREF_SLIDER_MAX;
			if ( barw < PREF_SLIDER_MIN ) {
				barw = PREF_SLIDER_MIN;
			}
			w->slider.width = barw;
			c->x = barEnd - barw - SMALLCHAR_WIDTH;
			w->x = c->x;
		}

		if ( pref_items[i].type == PT_LIST || pref_items[i].type == PT_CROSSHAIR ) {	// RWA: boxed arrow cycler
			c->flags |= QMF_RWA_CYCLER;
			c->rwaBoxW = Preferences_CyclerWidth( i, slot );
		}
	}

	// RWA: all columns use the same slider width and distance from the right edge
	barw = PREF_SLIDER_MAX;
	for ( i = 0; i < NUM_PREF_ITEMS; i++ ) {
		if ( pref_items[i].type == PT_SLIDER && s_preferences.w[i].slider.width < barw ) {
			barw = s_preferences.w[i].slider.width;
		}
	}
	for ( i = 0; i < NUM_PREF_ITEMS; i++ ) {
		if ( pref_items[i].type == PT_SLIDER ) {
			w = &s_preferences.w[i];
			w->slider.generic.x += w->slider.width - barw;
			w->x = w->slider.generic.x;
			w->slider.width = barw;
		}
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

	// RWA: always three columns on one page, as in the approved mockup
	left = UI_RWA_Left() + 4;
	width = UI_RWA_Width() - 8;
	s_preferences.columns = 3;
	s_preferences.colW = width / s_preferences.columns;
	for ( slot = 0; slot < 3; slot++ ) {
		s_preferences.colX[slot] = left + s_preferences.colW * slot;
		y[slot] = PREF_TOP;
	}

	for ( i = 0; i < NUM_PREF_ITEMS; i++ ) {
		p = &pref_items[i];
		w = &s_preferences.w[i];
		col = p->column;
		slot = col;	// RWA: one page, slot is the column
		w->page = 0;
		w->x = s_preferences.colX[slot] + 4 + PREF_LABELW + 6;
		if ( p->type == PT_SECTION ) {
			if ( y[col] > PREF_TOP ) {
				y[col] += 4;
			}
			w->y = y[col];
			y[col] += PREF_HEAD;
			continue;
		}
		// RWA: a slider after a boxed number field: keep its knob off the box
		if ( p->type == PT_SLIDER && i > 0 && pref_items[i - 1].type == PT_FIELD ) {
			y[col] += PREF_FIELD_SLIDER_GAP;
		}
		// RWA: a slider after a plain value row: keep its knob off that value
		if ( p->type == PT_SLIDER && i > 0 &&
			( pref_items[i - 1].type == PT_LIST || pref_items[i - 1].type == PT_RADIO || pref_items[i - 1].type == PT_CROSSHAIR ) ) {
			y[col] += PREF_PREV_SLIDER_GAP;
		}
		w->y = y[col];
		y[col] += ( p->type == PT_CROSSHAIR ) ? PREF_ROW + 8 : PREF_ROW;
		// RWA: and below a slider, before a plain value on the next row
		if ( p->type == PT_SLIDER && i + 1 < NUM_PREF_ITEMS &&
			( pref_items[i + 1].type == PT_LIST || pref_items[i + 1].type == PT_RADIO || pref_items[i + 1].type == PT_CROSSHAIR ) ) {
			y[col] += PREF_SLIDER_NEXT_GAP;
		}
		// RWA: a slider knob is taller than a row; leave room before a boxed value
		if ( p->type == PT_SLIDER && i + 1 < NUM_PREF_ITEMS && pref_items[i + 1].type == PT_FIELD ) {
			y[col] += PREF_SLIDER_BOX_GAP;
		}
		// RWA: and before the next slider, so the two knobs do not touch
		if ( p->type == PT_SLIDER && i + 1 < NUM_PREF_ITEMS && pref_items[i + 1].type == PT_SLIDER ) {
			y[col] += PREF_SLIDER_SLIDER_GAP;
		}
		// RWA: and above the next section header
		if ( p->type == PT_SLIDER && i + 1 < NUM_PREF_ITEMS && pref_items[i + 1].type == PT_SECTION ) {
			y[col] += PREF_SLIDER_SECTION_GAP;
		}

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
	Preferences_AlignColumns();	// RWA: labels left, options right, inside each column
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
