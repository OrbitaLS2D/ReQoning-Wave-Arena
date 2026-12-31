// Copyright (C) 1999-2000 Id Software, Inc.
//
/*
=======================================================================

CONTROLS MENU

RWA: one page, laid out like Preferences: three panels with section
headers (MOVEMENT | LOOKING & INPUT + MISC | WEAPONS), no tab buttons
and no player model. Narrower than about 16:10 it is two panels and a
second page for WEAPONS, as in Preferences. Bindings, key capture,
clearing and defaults work as before; Screenshot (F11) added to MISC.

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

#define ART_BACK0			"menu/art/back_0"
#define ART_BACK1			"menu/art/back_1"
#define ART_RESET0			"menu/art/reset_0"	// RWA: RESET button
#define ART_RESET1			"menu/art/reset_1"	// RWA: RESET button

// RWA: one-page layout (same look as Preferences)
#define CTRL_TOP			56		// first row of the panels (RWA: 56, was 62, so MOVEMENT + LOOKING fit the left column)
#define CTRL_ROW			14		// row height
#define CTRL_HEAD			20		// section header height
#define CTRL_LABELW			128		// label area (right-aligned) before the control, 16 chars
#define CTRL_PANEL_BOTTOM	418		// RWA: was 410; room below the Stick Deadzone knob
#define CTRL_STATUS_Y		( CTRL_PANEL_BOTTOM + 8 )	// hint lines under the panels
#define CTRL_COLUMNS		3
#define CTRL_COLW_MIN		252		// RWA: narrowest column that fits label + slider inside the panel
#define ID_RESET			109	// RWA: RESET button
#define ID_PAGE				108		// RWA: PAGE 1 / PAGE 2 button (two-page mode)

typedef struct {
	char	*command;
	char	*label;
	int		id;
	int		defaultbind1;
	int		defaultbind2;
	int		bind1;
	int		bind2;
} bind_t;

typedef struct
{
	char*	name;
	float	defaultvalue;
	float	value;	
} configcvar_t;

#define SAVE_NOOP		0
#define SAVE_YES		1
#define SAVE_NO			2
#define SAVE_CANCEL		3

// RWA: the MOVE / LOOK / SHOOT / MISC tab ids are gone (one page)
#define ID_DEFAULTS		104
#define ID_BACK			105
#define ID_SAVEANDEXIT	106
#define ID_EXIT			107

// bindings (control id = g_bindings index)
#define ID_SHOWSCORES	0
#define ID_USEITEM		1	
#define ID_SPEED		2	
#define ID_FORWARD		3	
#define ID_BACKPEDAL	4
#define ID_MOVELEFT		5
#define ID_MOVERIGHT	6
#define ID_MOVEUP		7	
#define ID_MOVEDOWN		8
#define ID_LEFT			9	
#define ID_RIGHT		10	
#define ID_STRAFE		11	
#define ID_LOOKUP		12	
#define ID_LOOKDOWN		13
#define ID_MOUSELOOK	14
#define ID_CENTERVIEW	15
#define ID_ZOOMVIEW		16
#define ID_WEAPON1		17
#define ID_WEAPON2		18
#define ID_WEAPON3		19
#define ID_WEAPON4		20
#define ID_WEAPON5		21
#define ID_WEAPON6		22
#define ID_WEAPON7		23
#define ID_WEAPON8		24
#define ID_WEAPON9		25
#define ID_ATTACK		26
#define ID_WEAPPREV		27
#define ID_WEAPNEXT		28
#define ID_GESTURE		29
#define ID_CHAT			30
#define ID_CHAT2		31
#define ID_CHAT3		32
#define ID_CHAT4		33
#define ID_BOTMENU		34
#define ID_READY		35	// RWA: ready command (default F3)
#define ID_SCREENSHOT	36	// RWA: screenshot command (default F11)
#define ID_WEAPON11		37	// RWA: Nailgun (missionpack weapon 11)
#define ID_WEAPON12		38	// RWA: Prox Launcher (missionpack weapon 12)
#define ID_WEAPON13		39	// RWA: Chaingun (missionpack weapon 13)
#define ID_SHOWSTATS	40	// RWA: +wstats stats panel
#define ID_OFFHANDGRAPPLE	41	// RWA: +button5 off-hand grapple (BUTTON_AFFIRMATIVE)
#define ID_VOTEYES		42	// RWA: vote yes (default F1)
#define ID_VOTENO		43	// RWA: vote no (default F2)

// all others (RWA: moved up one for ID_SCREENSHOT, then three for ID_WEAPON11-13, then four for the stats/grapple/vote binds)
#define ID_FREELOOK		44	// RWA: was 40
#define ID_INVERTMOUSE	45	// RWA: was 41
#define ID_ALWAYSRUN	46	// RWA: was 42
#define ID_AUTOSWITCH	47	// RWA: was 43
#define ID_MOUSESPEED	48	// RWA: was 44
#define ID_JOYENABLE	49	// RWA: was 45
#define ID_JOYTHRESHOLD	50	// RWA: was 46
#define ID_SMOOTHMOUSE	51	// RWA: was 47


typedef struct
{
	menuframework_s		menu;

	menuaction_s		walkforward;
	menuaction_s		backpedal;
	menuaction_s		stepleft;
	menuaction_s		stepright;
	menuaction_s		moveup;
	menuaction_s		movedown;
	menuaction_s		turnleft;
	menuaction_s		turnright;
	menuaction_s		sidestep;
	menuaction_s		run;
	menuaction_s		machinegun;
	menuaction_s		chainsaw;
	menuaction_s		shotgun;
	menuaction_s		grenadelauncher;
	menuaction_s		rocketlauncher;
	menuaction_s		lightning;
	menuaction_s		railgun;
	menuaction_s		plasma;
	menuaction_s		bfg;
	menuaction_s		nailgun;	// RWA: weapon 11
	menuaction_s		proxlauncher;	// RWA: weapon 12
	menuaction_s		chaingun;	// RWA: weapon 13
	menuaction_s		attack;
	menuaction_s		prevweapon;
	menuaction_s		nextweapon;
	menuaction_s		lookup;
	menuaction_s		lookdown;
	menuaction_s		mouselook;
	menuradiobutton_s	freelook;
	menuaction_s		centerview;
	menuaction_s		zoomview;
	menuaction_s		gesture;
	menuradiobutton_s	invertmouse;
	menuslider_s		sensitivity;
	menuradiobutton_s	smoothmouse;
	menuradiobutton_s	alwaysrun;
	menuaction_s		showscores;
	menuradiobutton_s	autoswitch;
	menuaction_s		useitem;
	qboolean			changesmade;
	menuaction_s		chat;
	menuaction_s		chat2;
	menuaction_s		chat3;
	menuaction_s		chat4;
	menuaction_s		botmenu;
	menuaction_s		ready;	// RWA
	menuaction_s		screenshot;	// RWA
	menuaction_s		showstats;	// RWA
	menuaction_s		offhandgrapple;	// RWA
	menuaction_s		voteyes;	// RWA
	menuaction_s		voteno;		// RWA
	menuradiobutton_s	joyenable;
	menuslider_s		joythreshold;
	qboolean			waitingforkey;

	menubitmap_s		back;
	menubitmap_s		reset;	// RWA: RESET button

	// RWA: one-page layout
	float				colX[CTRL_COLUMNS];
	float				colW;
	int					columns;	// RWA: 3, or 2 with a second page
	int					page;		// RWA: shown page in two-page mode
	menutext_s			pageButton;	// RWA: PAGE 1 / PAGE 2
} controls_t; 	

static controls_t s_controls;

static void Controls_KeyName( int key, char *buf, int size );

static vec4_t controls_binding_color  = {0.86f, 0.93f, 1.00f, 1.00f};	// RWA: was orange

// RWA: labels in Title Case to match the other RWA menus; no anim column (player model removed)
static bind_t g_bindings[] = 
{
	{"+scores",			"Show Scores",		ID_SHOWSCORES,		K_TAB,			K_PAD0_BACK,		-1, -1},
	{"+button2",		"Use Item",			ID_USEITEM,		K_ENTER,		K_PAD0_X,		-1, -1},
	{"+speed", 			"Run / Walk",		ID_SPEED,		K_SHIFT,		-1,		-1,	-1},
	{"+forward", 		"Walk Forward",		ID_FORWARD,		'w',			K_PAD0_LEFTSTICK_UP,		-1, -1},
	{"+back", 			"Backpedal",		ID_BACKPEDAL,		's',			K_PAD0_LEFTSTICK_DOWN,		-1, -1},
	{"+moveleft", 		"Step Left",		ID_MOVELEFT,	'a',			K_PAD0_LEFTSTICK_LEFT,		-1, -1},
	{"+moveright", 		"Step Right",		ID_MOVERIGHT,	'd',			K_PAD0_LEFTSTICK_RIGHT,		-1, -1},
	{"+moveup",			"Jump",		ID_MOVEUP,		K_SPACE,		K_PAD0_A,		-1, -1},
	{"+movedown",		"Crouch",	ID_MOVEDOWN,	'c',			K_PAD0_B,		-1, -1},
	{"+left", 			"Turn Left",		ID_LEFT,	-1,				K_PAD0_RIGHTSTICK_LEFT,		-1, -1},
	{"+right", 			"Turn Right",		ID_RIGHT,	-1,				K_PAD0_RIGHTSTICK_RIGHT,		-1, -1},
	{"+strafe", 		"Sidestep / Turn",	ID_STRAFE,		K_ALT,			-1,		-1, -1},
	{"+lookup", 		"Look Up",			ID_LOOKUP,	K_PGDN,			K_PAD0_RIGHTSTICK_UP,		-1, -1},
	{"+lookdown", 		"Look Down",		ID_LOOKDOWN,	K_DEL,			K_PAD0_RIGHTSTICK_DOWN,		-1, -1},
	{"+mlook", 			"Mouse Look",		ID_MOUSELOOK,		'\\',			-1,		-1, -1},	// RWA: matches default.cfg (was '/')
	{"centerview", 		"Center View",		ID_CENTERVIEW,		K_END,			-1,		-1, -1},
	{"+zoom", 			"Zoom View",		ID_ZOOMVIEW,		K_MOUSE3,		K_PAD0_LEFTTRIGGER,		-1, -1},	// RWA: MOUSE3 as in default.cfg
	{"weapon 1",		"Gauntlet",			ID_WEAPON1,	'1',			-1,		-1, -1},
	{"weapon 2",		"Machinegun",		ID_WEAPON2,	'2',			-1,		-1, -1},
	{"weapon 3",		"Shotgun",			ID_WEAPON3,	'3',			-1,		-1, -1},
	{"weapon 4",		"Grenade Launcher",	ID_WEAPON4,	'4',			-1,		-1, -1},
	{"weapon 5",		"Rocket Launcher",	ID_WEAPON5,	'5',			-1,		-1, -1},
	{"weapon 6",		"Lightning",		ID_WEAPON6,	'6',			-1,		-1, -1},
	{"weapon 7",		"Railgun",			ID_WEAPON7,	'7',			-1,		-1, -1},
	{"weapon 8",		"Plasma Gun",		ID_WEAPON8,	'8',			-1,		-1, -1},
	{"weapon 9",		"BFG",				ID_WEAPON9,	'9',			-1,		-1, -1},
	{"+attack", 		"Attack",			ID_ATTACK,	K_CTRL,			K_PAD0_RIGHTTRIGGER,		-1, -1},
	{"weapprev",		"Prev Weapon",		ID_WEAPPREV,		'[',			K_PAD0_LEFTSHOULDER,		-1, -1},
	{"weapnext", 		"Next Weapon",		ID_WEAPNEXT,		']',			K_PAD0_RIGHTSHOULDER,		-1, -1},
	{"+button3", 		"Gesture",			ID_GESTURE,	-1,				K_PAD0_Y,		-1, -1},	// RWA: MOUSE3 is zoom in default.cfg
	{"messagemode", 	"Chat",				ID_CHAT,		't',			-1,		-1, -1},
	{"messagemode2", 	"Chat - Team",		ID_CHAT2,		'y',			-1,		-1, -1},	// RWA: y as in default.cfg
	{"messagemode3", 	"Chat - Target",	ID_CHAT3,		-1,				-1,		-1, -1},
	{"messagemode4", 	"Chat - Attacker",	ID_CHAT4,		-1,				-1,		-1, -1},
	{"ui_teamorders", 	"Team Orders",		ID_BOTMENU,		-1,				-1,		-1, -1},
	{"ready",			"Ready",			ID_READY,		K_F3,			-1,		-1, -1},	// RWA: matches default.cfg
	{"screenshot",		"Screenshot",		ID_SCREENSHOT,		K_F11,			-1,		-1, -1},	// RWA: format from r_screenshotFormat, F11 as in default.cfg
	{"weapon 11",		"Nailgun",			ID_WEAPON11,	-1,				-1,		-1, -1},	// RWA: missionpack weapons; unbound in default.cfg; index must equal the id
	{"weapon 12",		"Prox Launcher",	ID_WEAPON12,	-1,				-1,		-1, -1},	// RWA: short label fits the 16-char label column
	{"weapon 13",		"Chaingun",			ID_WEAPON13,	-1,				-1,		-1, -1},	// RWA
	{"+wstats",			"Show Stats",		ID_SHOWSTATS,	-1,				-1,		-1, -1},	// RWA: stats panel, unbound in default.cfg; index must equal the id
	{"+button5",		"Offhand Grapple",	ID_OFFHANDGRAPPLE,	-1,			-1,		-1, -1},	// RWA: off-hand grapple, unbound in default.cfg
	{"vote yes",		"Vote Yes",			ID_VOTEYES,		K_F1,			-1,		-1, -1},	// RWA: F1 as in default.cfg
	{"vote no",			"Vote No",			ID_VOTENO,		K_F2,			-1,		-1, -1},	// RWA: F2 as in default.cfg
	{(char*)NULL,		(char*)NULL,		0,								-1,				-1,		-1,	-1},
};

static configcvar_t g_configcvars[] =
{
	{"cl_run",			0,					0},
	{"m_pitch",			0,					0},
	{"cg_autoswitch",	0,					0},
	{"sensitivity",		0,					0},
	{"in_joystick",		0,					0},
	{"joy_threshold",	0,					0},
	{"m_filter",		0,					0},
	{"cl_freelook",		0,					0},
	{NULL,				0,					0}
};

/*
RWA: the one page. Rows run down each column in this order (which is also
the keyboard order); a NULL item is a section header. MISC sits under
LOOKING & INPUT in the middle column.
*/
typedef struct {
	const char		*title;		// section header text, or NULL for a control
	int				column;
	menucommon_s	*item;
	float			y;			// filled in by Controls_Layout (headers)
} ctrlRow_t;

static ctrlRow_t g_ctrlRows[] = {
	{ "MOVEMENT",			0, NULL, 0 },
	{ NULL, 0, (menucommon_s *)&s_controls.alwaysrun, 0 },
	{ NULL, 0, (menucommon_s *)&s_controls.run, 0 },
	{ NULL, 0, (menucommon_s *)&s_controls.walkforward, 0 },
	{ NULL, 0, (menucommon_s *)&s_controls.backpedal, 0 },
	{ NULL, 0, (menucommon_s *)&s_controls.stepleft, 0 },
	{ NULL, 0, (menucommon_s *)&s_controls.stepright, 0 },
	{ NULL, 0, (menucommon_s *)&s_controls.moveup, 0 },
	{ NULL, 0, (menucommon_s *)&s_controls.movedown, 0 },
	{ NULL, 0, (menucommon_s *)&s_controls.turnleft, 0 },
	{ NULL, 0, (menucommon_s *)&s_controls.turnright, 0 },
	{ NULL, 0, (menucommon_s *)&s_controls.sidestep, 0 },

	{ "LOOKING & INPUT",	0, NULL, 0 },
	{ NULL, 0, (menucommon_s *)&s_controls.sensitivity, 0 },
	{ NULL, 0, (menucommon_s *)&s_controls.smoothmouse, 0 },
	{ NULL, 0, (menucommon_s *)&s_controls.invertmouse, 0 },
	{ NULL, 0, (menucommon_s *)&s_controls.lookup, 0 },
	{ NULL, 0, (menucommon_s *)&s_controls.lookdown, 0 },
	{ NULL, 0, (menucommon_s *)&s_controls.mouselook, 0 },
	{ NULL, 0, (menucommon_s *)&s_controls.freelook, 0 },
	{ NULL, 0, (menucommon_s *)&s_controls.centerview, 0 },
	{ NULL, 0, (menucommon_s *)&s_controls.zoomview, 0 },
	{ NULL, 0, (menucommon_s *)&s_controls.joyenable, 0 },
	{ NULL, 0, (menucommon_s *)&s_controls.joythreshold, 0 },

	{ "MISC",				1, NULL, 0 },	// RWA: under LOOKING & INPUT now the model is gone
	{ NULL, 1, (menucommon_s *)&s_controls.showscores, 0 },
	{ NULL, 1, (menucommon_s *)&s_controls.useitem, 0 },
	{ NULL, 1, (menucommon_s *)&s_controls.gesture, 0 },
	{ NULL, 1, (menucommon_s *)&s_controls.chat, 0 },
	{ NULL, 1, (menucommon_s *)&s_controls.chat2, 0 },
	{ NULL, 1, (menucommon_s *)&s_controls.chat3, 0 },
	{ NULL, 1, (menucommon_s *)&s_controls.chat4, 0 },
	{ NULL, 1, (menucommon_s *)&s_controls.botmenu, 0 },
	{ NULL, 1, (menucommon_s *)&s_controls.ready, 0 },
	{ NULL, 1, (menucommon_s *)&s_controls.showstats, 0 },	// RWA
	{ NULL, 1, (menucommon_s *)&s_controls.offhandgrapple, 0 },	// RWA
	{ NULL, 1, (menucommon_s *)&s_controls.voteyes, 0 },	// RWA
	{ NULL, 1, (menucommon_s *)&s_controls.voteno, 0 },	// RWA
	{ NULL, 1, (menucommon_s *)&s_controls.screenshot, 0 },

	{ "WEAPONS",			2, NULL, 0 },
	{ NULL, 2, (menucommon_s *)&s_controls.attack, 0 },
	{ NULL, 2, (menucommon_s *)&s_controls.nextweapon, 0 },
	{ NULL, 2, (menucommon_s *)&s_controls.prevweapon, 0 },
	{ NULL, 2, (menucommon_s *)&s_controls.autoswitch, 0 },
	{ NULL, 2, (menucommon_s *)&s_controls.chainsaw, 0 },
	{ NULL, 2, (menucommon_s *)&s_controls.machinegun, 0 },
	{ NULL, 2, (menucommon_s *)&s_controls.shotgun, 0 },
	{ NULL, 2, (menucommon_s *)&s_controls.grenadelauncher, 0 },
	{ NULL, 2, (menucommon_s *)&s_controls.rocketlauncher, 0 },
	{ NULL, 2, (menucommon_s *)&s_controls.lightning, 0 },
	{ NULL, 2, (menucommon_s *)&s_controls.railgun, 0 },
	{ NULL, 2, (menucommon_s *)&s_controls.plasma, 0 },
	{ NULL, 2, (menucommon_s *)&s_controls.bfg, 0 },
	{ NULL, 2, (menucommon_s *)&s_controls.nailgun, 0 },	// RWA: weapon 11
	{ NULL, 2, (menucommon_s *)&s_controls.proxlauncher, 0 },	// RWA: weapon 12
	{ NULL, 2, (menucommon_s *)&s_controls.chaingun, 0 },	// RWA: weapon 13
};
#define NUM_CTRL_ROWS	( sizeof( g_ctrlRows ) / sizeof( g_ctrlRows[0] ) )

/*
=================
Controls_InitCvars
=================
*/
static void Controls_InitCvars( void )
{
	int				i;
	configcvar_t*	cvarptr;

	cvarptr = g_configcvars;
	for (i=0; ;i++,cvarptr++)
	{
		if (!cvarptr->name)
			break;

		// get current value
		cvarptr->value = trap_Cvar_VariableValue( cvarptr->name );

		// get default value
		trap_Cvar_Reset( cvarptr->name );
		cvarptr->defaultvalue = trap_Cvar_VariableValue( cvarptr->name );

		// restore current value
		trap_Cvar_SetValue( cvarptr->name, cvarptr->value );
	}
}

/*
=================
Controls_GetCvarDefault
=================
*/
static float Controls_GetCvarDefault( char* name )
{
	configcvar_t*	cvarptr;
	int				i;

	cvarptr = g_configcvars;
	for (i=0; ;i++,cvarptr++)
	{
		if (!cvarptr->name)
			return (0);

		if (!strcmp(cvarptr->name,name))
			break;
	}

	return (cvarptr->defaultvalue);
}

/*
=================
Controls_GetCvarValue
=================
*/
static float Controls_GetCvarValue( char* name )
{
	configcvar_t*	cvarptr;
	int				i;

	cvarptr = g_configcvars;
	for (i=0; ;i++,cvarptr++)
	{
		if (!cvarptr->name)
			return (0);

		if (!strcmp(cvarptr->name,name))
			break;
	}

	return (cvarptr->value);
}


/*
=================
Controls_Layout

RWA: places every row of the one page. Call before
Menu_AddItem (positions) and again after it (Menu_AddItem resets the hit
boxes from the label width).
=================
*/
static void Controls_Layout( void ) {
	ctrlRow_t		*r;
	menucommon_s	*c;
	float			left, width, x, cx, y[CTRL_COLUMNS];
	int				i, col;

	left = UI_RWA_Left() + 4;
	width = UI_RWA_Width() - 8;
	// RWA: three panels when they fit, otherwise two and a second page (as in Preferences)
	s_controls.columns = CTRL_COLUMNS;	// RWA: always one page with three panels
	s_controls.colW = width / s_controls.columns;	// RWA
	for ( col = 0; col < CTRL_COLUMNS; col++ ) {
		s_controls.colX[col] = left + s_controls.colW * ( col % s_controls.columns );	// RWA: column 2 goes to page 2 slot 0
		y[col] = CTRL_TOP;
	}

	for ( i = 0; i < NUM_CTRL_ROWS; i++ ) {
		r = &g_ctrlRows[i];
		col = r->column;
		cx = s_controls.colX[col];	// RWA
		x = cx + 4 + CTRL_LABELW + 6;	// RWA
		if ( !r->item ) {
			if ( y[col] > CTRL_TOP ) {
				y[col] += 4;	// RWA: was 6, to fit the extra MISC rows
			}
			r->y = y[col];
			y[col] += CTRL_HEAD;
			continue;
		}
		c = r->item;
		r->y      = y[col];
		c->x      = x;
		c->y      = y[col];
		c->left   = cx + 4;	// RWA
		c->right  = cx + s_controls.colW - 9;	// RWA
		c->top    = y[col];
		c->bottom = y[col] + CTRL_ROW - 1;
		// RWA: System page look: label left in line with the section header,
		// control right-justified with a gap before the panel edge
		c->flags |= QMF_RWA_COLALIGN | QMF_RWA_COMPACT;
		c->rwaLabelX = cx + 8;
		c->rwaRight = cx + s_controls.colW - 16;
		if ( c->type == MTYPE_SLIDER ) {	// RWA: short slider ending at the column's right edge
			int sw = 72;
			if ( sw > c->rwaRight - c->rwaLabelX - 110 ) {
				sw = c->rwaRight - c->rwaLabelX - 110;
			}
			( (menuslider_s *)c )->width = sw;
			c->x = c->rwaRight - sw - SMALLCHAR_WIDTH;
		}
		y[col] += CTRL_ROW;
	}
}


/*
=================
Controls_RowPage

RWA: 0, or 1 for the WEAPONS column in two-page mode
=================
*/
static int Controls_RowPage( const ctrlRow_t *r ) {
	return ( r->column >= s_controls.columns ) ? 1 : 0;
}

/*
=================
Controls_ShowPage

RWA: two-page mode hides the rows of the other page
=================
*/
static void Controls_ShowPage( int page ) {
	ctrlRow_t	*r;
	int			i;

	s_controls.page = page;
	for ( i = 0; i < NUM_CTRL_ROWS; i++ ) {
		r = &g_ctrlRows[i];
		if ( !r->item ) {
			continue;
		}
		if ( Controls_RowPage( r ) == page ) {
			r->item->flags &= ~( QMF_HIDDEN | QMF_INACTIVE );
		} else {
			r->item->flags |= ( QMF_HIDDEN | QMF_INACTIVE );
		}
	}
	s_controls.pageButton.string = page ? "< PAGE 1" : "PAGE 2 >";
}


/*
=================
Controls_Update

RWA: one page, so only the graying while waiting for a key is left
=================
*/
static void Controls_Update( void ) {
	int		i;

	if( s_controls.waitingforkey ) {
		// disable everybody
		for( i = 0; i < s_controls.menu.nitems; i++ ) {
			((menucommon_s*)(s_controls.menu.items[i]))->flags |= QMF_GRAYED;
		}

		// enable action item
		((menucommon_s*)(s_controls.menu.items[s_controls.menu.cursor]))->flags &= ~QMF_GRAYED;
		return;
	}

	// enable everybody
	for( i = 0; i < s_controls.menu.nitems; i++ ) {
		((menucommon_s*)(s_controls.menu.items[i]))->flags &= ~QMF_GRAYED;
	}
}


/*
=================
Controls_DrawKeyBinding
=================
*/
static void Controls_DrawKeyBinding( void *self )
{
	menuaction_s*	a;
	int				x;
	int				y;
	int				b1;
	int				b2;
	int				maxChars;
	qboolean		c;
	char			name[48];	// RWA: room for "UPARROW or Left Stick Up"
	char			name2[32];
	char			shown[48];	// RWA: what fits in the row

	a = (menuaction_s*) self;

	x =	a->generic.x;
	y = a->generic.y;

	c = (Menu_ItemAtCursor( a->generic.parent ) == a);

	b1 = g_bindings[a->generic.id].bind1;
	b2 = -1;
	if (b1 == -1)
		strcpy(name,"???");
	else
	{
		// RWA: controller-aware key names
		Controls_KeyName( b1, name, sizeof( name ) );

		b2 = g_bindings[a->generic.id].bind2;
		if (b2 != -1)
		{
			// RWA: controller-aware key names
			Controls_KeyName( b2, name2, sizeof( name2 ) );

			strcat( name, " or " );
			strcat( name, name2 );
		}
	}

	// RWA: narrow columns show the first key only (then cut it short);
	// the full binding is on the hint line while the row is selected
	maxChars = ( a->generic.right - ( x + SMALLCHAR_WIDTH ) ) / SMALLCHAR_WIDTH;
	if ( a->generic.flags & QMF_RWA_COLALIGN ) {	// RWA: binding right-justified, room up to the label
		maxChars = ( a->generic.rwaRight - a->generic.rwaLabelX - UI_StringWidthN( g_bindings[a->generic.id].label, -1, UI_MenuFont( a->generic.flags ) ) - 12 ) / SMALLCHAR_WIDTH;
	}
	if ( maxChars < 1 ) {
		maxChars = 1;
	}
	Q_strncpyz( shown, name, sizeof( shown ) );
	if ( (int)strlen( shown ) > maxChars && b2 != -1 ) {
		Controls_KeyName( b1, shown, sizeof( shown ) );
	}
	if ( (int)strlen( shown ) > maxChars ) {
		shown[maxChars] = '\0';
	}

	if (c)
	{
		UI_FillRect( a->generic.left, a->generic.top, a->generic.right-a->generic.left+1, a->generic.bottom-a->generic.top+1, listbar_color ); 

		if ( a->generic.flags & QMF_RWA_COLALIGN ) {	// RWA: label left, binding right
			UI_DrawString( a->generic.rwaLabelX, y, g_bindings[a->generic.id].label, UI_LEFT|UI_MenuFont( a->generic.flags ), text_color_highlight );
			UI_DrawString( a->generic.rwaRight, y, shown, UI_RIGHT|UI_MenuFont( a->generic.flags )|UI_PULSE, text_color_highlight );
		} else {
		UI_DrawString( x - SMALLCHAR_WIDTH, y, g_bindings[a->generic.id].label, UI_RIGHT|UI_MenuFont( a->generic.flags ), text_color_highlight );
		UI_DrawString( x + SMALLCHAR_WIDTH, y, shown, UI_LEFT|UI_MenuFont( a->generic.flags )|UI_PULSE, text_color_highlight );
		}

		// RWA: hints on the status lines under the panels (was mid screen)
		if (s_controls.waitingforkey)
		{
			UI_DrawChar( ( a->generic.flags & QMF_RWA_COLALIGN ) ? a->generic.rwaRight - UI_StringWidthN( shown, -1, UI_MenuFont( a->generic.flags ) ) - SMALLCHAR_WIDTH : x, y, '=', UI_CENTER|UI_BLINK|UI_MenuFont( a->generic.flags ), text_color_highlight);	// RWA
			UI_DrawString( 320, CTRL_STATUS_Y, va( "%s: waiting for new key", g_bindings[a->generic.id].label ), UI_MenuFont( a->generic.flags )|UI_CENTER|UI_PULSE, colorWhite );
			UI_DrawString( 320, CTRL_STATUS_Y + SMALLCHAR_HEIGHT, "ESCAPE to cancel", UI_MenuFont( a->generic.flags )|UI_CENTER, rwa_hintColor );
		}
		else
		{
			UI_DrawChar( ( a->generic.flags & QMF_RWA_COLALIGN ) ? a->generic.rwaRight - UI_StringWidthN( shown, -1, UI_MenuFont( a->generic.flags ) ) - SMALLCHAR_WIDTH : x, y, 13, UI_CENTER|UI_BLINK|UI_MenuFont( a->generic.flags ), text_color_highlight);	// RWA
			UI_DrawString( 320, CTRL_STATUS_Y, va( "%s: %s", g_bindings[a->generic.id].label, name ), UI_MenuFont( a->generic.flags )|UI_CENTER, text_color_highlight );
			UI_DrawString( 320, CTRL_STATUS_Y + SMALLCHAR_HEIGHT, "ENTER or CLICK to change, BACKSPACE to clear", UI_MenuFont( a->generic.flags )|UI_CENTER, rwa_hintColor );
		}
	}
	else
	{
		if (a->generic.flags & QMF_GRAYED)
		{
			if ( a->generic.flags & QMF_RWA_COLALIGN ) {	// RWA: label left, binding right
				UI_DrawString( a->generic.rwaLabelX, y, g_bindings[a->generic.id].label, UI_LEFT|UI_MenuFont( a->generic.flags ), text_color_disabled );
				UI_DrawString( a->generic.rwaRight, y, shown, UI_RIGHT|UI_MenuFont( a->generic.flags ), text_color_disabled );
			} else {
			UI_DrawString( x - SMALLCHAR_WIDTH, y, g_bindings[a->generic.id].label, UI_RIGHT|UI_MenuFont( a->generic.flags ), text_color_disabled );
			UI_DrawString( x + SMALLCHAR_WIDTH, y, shown, UI_LEFT|UI_MenuFont( a->generic.flags ), text_color_disabled );
			}
		}
		else
		{
			if ( a->generic.flags & QMF_RWA_COLALIGN ) {	// RWA: label left, binding right
				UI_DrawString( a->generic.rwaLabelX, y, g_bindings[a->generic.id].label, UI_LEFT|UI_MenuFont( a->generic.flags ), controls_binding_color );
				UI_DrawString( a->generic.rwaRight, y, shown, UI_RIGHT|UI_MenuFont( a->generic.flags ), controls_binding_color );
			} else {
			UI_DrawString( x - SMALLCHAR_WIDTH, y, g_bindings[a->generic.id].label, UI_RIGHT|UI_MenuFont( a->generic.flags ), controls_binding_color );
			UI_DrawString( x + SMALLCHAR_WIDTH, y, shown, UI_LEFT|UI_MenuFont( a->generic.flags ), controls_binding_color );
			}
		}
	}
}

/*
=================
Controls_KeyName

RWA: friendly controller names. The stored bind tokens stay PAD0_*.
=================
*/
static void Controls_KeyName( int key, char *buf, int size )
{
	static const struct { int key; const char *name; } padNames[] = {
		{ K_PAD0_A, "A" }, { K_PAD0_B, "B" }, { K_PAD0_X, "X" }, { K_PAD0_Y, "Y" },
		{ K_PAD0_BACK, "View" }, { K_PAD0_GUIDE, "Guide" }, { K_PAD0_START, "Menu" },
		{ K_PAD0_LEFTSTICK_CLICK, "LS Click" }, { K_PAD0_RIGHTSTICK_CLICK, "RS Click" },
		{ K_PAD0_LEFTSHOULDER, "LB" }, { K_PAD0_RIGHTSHOULDER, "RB" },
		{ K_PAD0_DPAD_UP, "D-Pad Up" }, { K_PAD0_DPAD_DOWN, "D-Pad Down" },
		{ K_PAD0_DPAD_LEFT, "D-Pad Left" }, { K_PAD0_DPAD_RIGHT, "D-Pad Right" },
		{ K_PAD0_LEFTSTICK_LEFT, "Left Stick Left" }, { K_PAD0_LEFTSTICK_RIGHT, "Left Stick Right" },
		{ K_PAD0_LEFTSTICK_UP, "Left Stick Up" }, { K_PAD0_LEFTSTICK_DOWN, "Left Stick Down" },
		{ K_PAD0_RIGHTSTICK_LEFT, "Right Stick Left" }, { K_PAD0_RIGHTSTICK_RIGHT, "Right Stick Right" },
		{ K_PAD0_RIGHTSTICK_UP, "Right Stick Up" }, { K_PAD0_RIGHTSTICK_DOWN, "Right Stick Down" },
		{ K_PAD0_LEFTTRIGGER, "LT" }, { K_PAD0_RIGHTTRIGGER, "RT" },
		{ K_PAD0_MISC1, "Share" }, { K_PAD0_PADDLE1, "Paddle 1" }, { K_PAD0_PADDLE2, "Paddle 2" },
		{ K_PAD0_PADDLE3, "Paddle 3" }, { K_PAD0_PADDLE4, "Paddle 4" }, { K_PAD0_TOUCHPAD, "Touchpad" },
	};
	int i;

	for ( i = 0; i < (int)( sizeof( padNames ) / sizeof( padNames[0] ) ); i++ ) {
		if ( padNames[i].key == key ) {
			Q_strncpyz( buf, padNames[i].name, size );
			return;
		}
	}

	trap_Key_KeynumToStringBuf( key, buf, size );
	Q_strupr( buf );
}

/*
=================
Controls_StatusBar
=================
*/
static void Controls_StatusBar( void *self )
{
	// RWA: under the panels (was mid screen)
	UI_DrawString( 320, CTRL_STATUS_Y + SMALLCHAR_HEIGHT / 2, "Use Arrow Keys or CLICK to change", UI_SMALLFONT|UI_CENTER, rwa_hintColor );
}


/*
=================
Controls_JoyStatusBar

RWA: show which controller is in use (in_controllerName is set by the
SDL input code; empty when off or none found).
=================
*/
static void Controls_JoyStatusBar( void *self )
{
	char devname[64];

	trap_Cvar_VariableStringBuffer( "in_controllerName", devname, sizeof( devname ) );
	if ( !devname[0] )
		Q_strncpyz( devname, trap_Cvar_VariableValue( "in_joystick" ) ? "no controller found" : "off", sizeof( devname ) );

	// RWA: two status lines under the panels
	UI_DrawString( 320, CTRL_STATUS_Y, va( "Controller: %s", devname ), UI_SMALLFONT|UI_CENTER, text_color_highlight );
	UI_DrawString( 320, CTRL_STATUS_Y + SMALLCHAR_HEIGHT, "Use Arrow Keys or CLICK to change", UI_SMALLFONT|UI_CENTER, rwa_hintColor );
}

/*
=================
Controls_GetKeyAssignment
=================
*/
static void Controls_GetKeyAssignment (char *command, int *twokeys)
{
	int		count;
	int		j;
	char	b[256];

	twokeys[0] = twokeys[1] = -1;
	count = 0;

	for ( j = 0; j < K_LAST_KEY; j++ )	// RWA: controller keys are > 255
	{
		trap_Key_GetBindingBuf( j, b, 256 );
		if ( *b == 0 ) {
			continue;
		}
		if ( !Q_stricmp( b, command ) ) {
			twokeys[count] = j;
			count++;
			if (count == 2)
				break;
		}
	}
}

/*
=================
Controls_GetConfig
=================
*/
static void Controls_GetConfig( void )
{
	int		i;
	int		twokeys[2];
	bind_t*	bindptr;

	// put the bindings into a local store
	bindptr = g_bindings;

	// iterate each command, get its numeric binding
	for (i=0; ;i++,bindptr++)
	{
		if (!bindptr->label)
			break;

		Controls_GetKeyAssignment(bindptr->command, twokeys);

		bindptr->bind1 = twokeys[0];
		bindptr->bind2 = twokeys[1];
	}

	s_controls.invertmouse.curvalue  = Controls_GetCvarValue( "m_pitch" ) < 0;
	s_controls.smoothmouse.curvalue  = UI_ClampCvar( 0, 1, Controls_GetCvarValue( "m_filter" ) );
	s_controls.alwaysrun.curvalue    = UI_ClampCvar( 0, 1, Controls_GetCvarValue( "cl_run" ) );
	s_controls.autoswitch.curvalue   = UI_ClampCvar( 0, 1, Controls_GetCvarValue( "cg_autoswitch" ) );
	s_controls.sensitivity.curvalue  = UI_ClampCvar( 2, 30, Controls_GetCvarValue( "sensitivity" ) );
	s_controls.joyenable.curvalue    = UI_ClampCvar( 0, 1, Controls_GetCvarValue( "in_joystick" ) );
	s_controls.joythreshold.curvalue = UI_ClampCvar( 0.05f, 0.75f, Controls_GetCvarValue( "joy_threshold" ) );
	s_controls.freelook.curvalue     = UI_ClampCvar( 0, 1, Controls_GetCvarValue( "cl_freelook" ) );
}

/*
=================
Controls_SetConfig
=================
*/
static void Controls_SetConfig( void )
{
	int		i;
	bind_t*	bindptr;

	// set the bindings from the local store
	bindptr = g_bindings;

	// iterate each command, get its numeric binding
	for (i=0; ;i++,bindptr++)
	{
		if (!bindptr->label)
			break;

		if (bindptr->bind1 != -1)
		{	
			trap_Key_SetBinding( bindptr->bind1, bindptr->command );

			if (bindptr->bind2 != -1)
				trap_Key_SetBinding( bindptr->bind2, bindptr->command );
		}
	}

	if ( s_controls.invertmouse.curvalue )
		trap_Cvar_SetValue( "m_pitch", -fabs( trap_Cvar_VariableValue( "m_pitch" ) ) );
	else
		trap_Cvar_SetValue( "m_pitch", fabs( trap_Cvar_VariableValue( "m_pitch" ) ) );

	trap_Cvar_SetValue( "m_filter", s_controls.smoothmouse.curvalue );
	trap_Cvar_SetValue( "cl_run", s_controls.alwaysrun.curvalue );
	trap_Cvar_SetValue( "cg_autoswitch", s_controls.autoswitch.curvalue );
	trap_Cvar_SetValue( "sensitivity", s_controls.sensitivity.curvalue );
	trap_Cvar_SetValue( "in_joystick", s_controls.joyenable.curvalue );
	trap_Cvar_SetValue( "joy_threshold", s_controls.joythreshold.curvalue );
	trap_Cvar_SetValue( "cl_freelook", s_controls.freelook.curvalue );
	trap_Cmd_ExecuteText( EXEC_APPEND, "in_restart\n" );
}

/*
=================
Controls_SetDefaults
=================
*/
static void Controls_SetDefaults( void )
{
	int	i;
	bind_t*	bindptr;

	// set the bindings from the local store
	bindptr = g_bindings;

	// iterate each command, set its default binding
	for (i=0; ;i++,bindptr++)
	{
		if (!bindptr->label)
			break;

		bindptr->bind1 = bindptr->defaultbind1;
		bindptr->bind2 = bindptr->defaultbind2;
		if ( bindptr->bind1 == -1 ) {	// RWA: pad-only default (zoom)
			bindptr->bind1 = bindptr->bind2;
			bindptr->bind2 = -1;
		}
	}

	s_controls.invertmouse.curvalue  = Controls_GetCvarDefault( "m_pitch" ) < 0;
	s_controls.smoothmouse.curvalue  = Controls_GetCvarDefault( "m_filter" );
	s_controls.alwaysrun.curvalue    = Controls_GetCvarDefault( "cl_run" );
	s_controls.autoswitch.curvalue   = Controls_GetCvarDefault( "cg_autoswitch" );
	s_controls.sensitivity.curvalue  = Controls_GetCvarDefault( "sensitivity" );
	s_controls.joyenable.curvalue    = Controls_GetCvarDefault( "in_joystick" );
	s_controls.joythreshold.curvalue = Controls_GetCvarDefault( "joy_threshold" );
	s_controls.freelook.curvalue     = Controls_GetCvarDefault( "cl_freelook" );
}

/*
=================
Controls_MenuKey
=================
*/
static sfxHandle_t Controls_MenuKey( int key )
{
	int			id;
	int			i;
	qboolean	found;
	bind_t*		bindptr;
	found = qfalse;

	if (!s_controls.waitingforkey)
	{
		switch (key)
		{
			case K_BACKSPACE:
			case K_DEL:
			case K_KP_DEL:
				key = -1;
				break;
		
			case K_MOUSE2:
			case K_ESCAPE:
				if (s_controls.changesmade)
					Controls_SetConfig();
				goto ignorekey;	

			default:
				goto ignorekey;
		}
	}
	else
	{
		if (key & K_CHAR_FLAG)
			goto ignorekey;

		switch (key)
		{
			case K_ESCAPE:
				s_controls.waitingforkey = qfalse;
				Controls_Update();
				return (menu_out_sound);
	
			case '`':
				goto ignorekey;
		}
	}

	s_controls.changesmade = qtrue;
	
	if (key != -1)
	{
		// remove from any other bind
		bindptr = g_bindings;
		for (i=0; ;i++,bindptr++)
		{
			if (!bindptr->label)	
				break;

			if (bindptr->bind2 == key)
				bindptr->bind2 = -1;

			if (bindptr->bind1 == key)
			{
				bindptr->bind1 = bindptr->bind2;	
				bindptr->bind2 = -1;
			}
		}
	}

	// assign key to local store
	id      = ((menucommon_s*)(s_controls.menu.items[s_controls.menu.cursor]))->id;
	bindptr = g_bindings;
	for (i=0; ;i++,bindptr++)
	{
		if (!bindptr->label)	
			break;
		
		if (bindptr->id == id)
		{
			found = qtrue;
			if (key == -1)
			{
				if( bindptr->bind1 != -1 ) {
					trap_Key_SetBinding( bindptr->bind1, "" );
					bindptr->bind1 = -1;
				}
				if( bindptr->bind2 != -1 ) {
					trap_Key_SetBinding( bindptr->bind2, "" );
					bindptr->bind2 = -1;
				}
			}
			else if (bindptr->bind1 == -1) {
				bindptr->bind1 = key;
			}
			else if (bindptr->bind1 != key && bindptr->bind2 == -1) {
				bindptr->bind2 = key;
			}
			else
			{
				trap_Key_SetBinding( bindptr->bind1, "" );
				trap_Key_SetBinding( bindptr->bind2, "" );
				bindptr->bind1 = key;
				bindptr->bind2 = -1;
			}						
			break;
		}
	}				
		
	s_controls.waitingforkey = qfalse;

	if (found)
	{	
		Controls_Update();
		return (menu_out_sound);
	}

ignorekey:
	return Menu_DefaultKey( &s_controls.menu, key );
}

/*
=================
Controls_ResetDefaults_Action
=================
*/
static void Controls_ResetDefaults_Action( qboolean result ) {
	if( !result ) {
		return;
	}

	s_controls.changesmade = qtrue;
	Controls_SetDefaults();
	Controls_Update();
}

/*
=================
Controls_ResetDefaults_Draw
=================
*/
static void Controls_ResetDefaults_Draw( void ) {
	UI_DrawProportionalString( SCREEN_WIDTH/2, 356 + PROP_HEIGHT * 0, "WARNING: This will reset all", UI_CENTER|UI_SMALLFONT, color_yellow );
	UI_DrawProportionalString( SCREEN_WIDTH/2, 356 + PROP_HEIGHT * 1, "controls to their default values.", UI_CENTER|UI_SMALLFONT, color_yellow );
}

/*
=================
Controls_MenuEvent
=================
*/
static void Controls_MenuEvent( void* ptr, int event )
{
	switch (((menucommon_s*)ptr)->id)
	{
		case ID_DEFAULTS:
			if (event == QM_ACTIVATED)
			{
				UI_ConfirmMenu( "SET TO DEFAULTS?", Controls_ResetDefaults_Draw, Controls_ResetDefaults_Action );
			}
			break;

		case ID_BACK:
			if (event == QM_ACTIVATED)
			{
				if (s_controls.changesmade)
					Controls_SetConfig();
				UI_PopMenu();
			}
			break;

		// RWA: RESET restores only the Controls settings (bindings and the
		// controls cvars), same as the old controls defaults, without a prompt
		case ID_RESET:
			if (event == QM_ACTIVATED)
			{
				s_controls.changesmade = qtrue;
				Controls_SetDefaults();
				Controls_Update();
			}
			break;

		case ID_SAVEANDEXIT:
			if (event == QM_ACTIVATED)
			{
				Controls_SetConfig();
				UI_PopMenu();
			}
			break;

		case ID_PAGE:	// RWA: two-page mode
			if (event == QM_ACTIVATED)
			{
				Controls_ShowPage( !s_controls.page );
			}
			break;

		case ID_EXIT:
			if (event == QM_ACTIVATED)
			{
				UI_PopMenu();
			}
			break;

		case ID_FREELOOK:
		case ID_MOUSESPEED:
		case ID_INVERTMOUSE:
		case ID_SMOOTHMOUSE:
		case ID_ALWAYSRUN:
		case ID_AUTOSWITCH:
		case ID_JOYENABLE:
		case ID_JOYTHRESHOLD:
			if (event == QM_ACTIVATED)
			{
				s_controls.changesmade = qtrue;
			}
			break;		
	}
}

/*
=================
Controls_ActionEvent
=================
*/
void UI_ControlsPublishCapture( void )
{
	static int last = -1;
	int waiting = ( uis.activemenu == &s_controls.menu && s_controls.waitingforkey
		&& ( trap_Key_GetCatcher() & KEYCATCH_UI ) ) ? 1 : 0;

	if ( waiting != last ) {
		last = waiting;
		trap_Cvar_Set( "ui_controlsWaitingForKey", waiting ? "1" : "0" );
	}
}

static void Controls_ActionEvent( void* ptr, int event )
{
	if ((event == QM_ACTIVATED) && !s_controls.waitingforkey)	// RWA: no model to animate on focus
	{
		s_controls.waitingforkey = 1;
		Controls_Update();
	}
}


/*
=================
Controls_InitAction

RWA: one key binding row (id = g_bindings index)
=================
*/
static void Controls_InitAction( menuaction_s *a, int id )
{
	a->generic.type      = MTYPE_ACTION;
	a->generic.flags     = QMF_LEFT_JUSTIFY|QMF_PULSEIFFOCUS;
	a->generic.callback  = Controls_ActionEvent;
	a->generic.ownerdraw = Controls_DrawKeyBinding;
	a->generic.id        = id;
}

/*
=================
Controls_Draw

RWA: banner, panels and section headers, then the items
=================
*/
static void Controls_Draw( void )
{
	ctrlRow_t	*r;
	int			i;

	UI_RWA_DrawBanner( "CONTROLS" );

	for ( i = 0; i < s_controls.columns; i++ ) {	// RWA: two panels in two-page mode
		if ( s_controls.columns < CTRL_COLUMNS && s_controls.page && i > 0 ) {
			break;	// RWA: page 2 is the WEAPONS panel only
		}
		UI_RWA_DrawPanel( s_controls.colX[i], CTRL_TOP - 6, s_controls.colW - 3, CTRL_PANEL_BOTTOM - CTRL_TOP + 6 );
	}

	for ( i = 0; i < NUM_CTRL_ROWS; i++ ) {
		r = &g_ctrlRows[i];
		if ( !r->item && Controls_RowPage( r ) == s_controls.page ) {	// RWA: headers of the shown page
			UI_RWA_DrawSettingsSection( s_controls.colX[r->column] + 4, r->y, s_controls.colW - 22, r->title );
		}
	}

	// RWA: alternating scoreboard-style row shading, under the highlight
	{
		int	stripe[CTRL_COLUMNS] = { 0 };
		for ( i = 0; i < NUM_CTRL_ROWS; i++ ) {
			r = &g_ctrlRows[i];
			if ( !r->item ) {
				continue;
			}
			if ( Controls_RowPage( r ) != s_controls.page ) {
				stripe[r->column]++;
				continue;
			}
			if ( stripe[r->column] & 1 ) {
				UI_RWA_DrawRowShade( s_controls.colX[r->column] + 2, r->item->y - 1, s_controls.colW - 7, CTRL_ROW );
			}
			stripe[r->column]++;
		}
	}

	Menu_Draw( &s_controls.menu );
}

/*
=================
Controls_MenuInit
=================
*/
static void Controls_MenuInit( void )
{
	int		i;

	// zero set all our globals
	memset( &s_controls, 0 ,sizeof(controls_t) );

	Controls_Cache();

	s_controls.menu.key        = Controls_MenuKey;
	s_controls.menu.draw       = Controls_Draw;	// RWA
	s_controls.menu.wrapAround = qtrue;
	s_controls.menu.fullscreen = qtrue;

	s_controls.back.generic.type	 = MTYPE_BITMAP;
	s_controls.back.generic.name     = ART_BACK0;
	s_controls.back.generic.flags    = QMF_LEFT_JUSTIFY|QMF_PULSEIFFOCUS;
	s_controls.back.generic.x		 = UI_RWA_Left() - 4;	// RWA: left edge of the layout, as in Preferences
	s_controls.back.generic.y		 = 480-64;
	s_controls.back.generic.id	     = ID_BACK;
	s_controls.back.generic.callback = Controls_MenuEvent;
	s_controls.back.width  		     = 128;
	s_controls.back.height  		 = 64;
	s_controls.back.focuspic         = ART_BACK1;

	// RWA: RESET button, bottom right, mirroring BACK
	s_controls.reset.generic.type	 = MTYPE_BITMAP;
	s_controls.reset.generic.name    = ART_RESET0;
	s_controls.reset.generic.flags   = QMF_RIGHT_JUSTIFY|QMF_PULSEIFFOCUS;
	s_controls.reset.generic.x		 = UI_RWA_Left() + UI_RWA_Width() + 4;
	s_controls.reset.generic.y		 = 480-64;
	s_controls.reset.generic.id	     = ID_RESET;
	s_controls.reset.generic.callback = Controls_MenuEvent;
	s_controls.reset.width  		 = 128;
	s_controls.reset.height  		 = 64;
	s_controls.reset.focuspic        = ART_RESET1;

	// RWA: key binding rows
	Controls_InitAction( &s_controls.walkforward, ID_FORWARD );
	Controls_InitAction( &s_controls.backpedal, ID_BACKPEDAL );
	Controls_InitAction( &s_controls.stepleft, ID_MOVELEFT );
	Controls_InitAction( &s_controls.stepright, ID_MOVERIGHT );
	Controls_InitAction( &s_controls.moveup, ID_MOVEUP );
	Controls_InitAction( &s_controls.movedown, ID_MOVEDOWN );
	Controls_InitAction( &s_controls.turnleft, ID_LEFT );
	Controls_InitAction( &s_controls.turnright, ID_RIGHT );
	Controls_InitAction( &s_controls.sidestep, ID_STRAFE );
	Controls_InitAction( &s_controls.run, ID_SPEED );
	Controls_InitAction( &s_controls.chainsaw, ID_WEAPON1 );
	Controls_InitAction( &s_controls.machinegun, ID_WEAPON2 );
	Controls_InitAction( &s_controls.shotgun, ID_WEAPON3 );
	Controls_InitAction( &s_controls.grenadelauncher, ID_WEAPON4 );
	Controls_InitAction( &s_controls.rocketlauncher, ID_WEAPON5 );
	Controls_InitAction( &s_controls.lightning, ID_WEAPON6 );
	Controls_InitAction( &s_controls.railgun, ID_WEAPON7 );
	Controls_InitAction( &s_controls.plasma, ID_WEAPON8 );
	Controls_InitAction( &s_controls.bfg, ID_WEAPON9 );
	Controls_InitAction( &s_controls.nailgun, ID_WEAPON11 );	// RWA
	Controls_InitAction( &s_controls.proxlauncher, ID_WEAPON12 );	// RWA
	Controls_InitAction( &s_controls.chaingun, ID_WEAPON13 );	// RWA
	Controls_InitAction( &s_controls.attack, ID_ATTACK );
	Controls_InitAction( &s_controls.prevweapon, ID_WEAPPREV );
	Controls_InitAction( &s_controls.nextweapon, ID_WEAPNEXT );
	Controls_InitAction( &s_controls.lookup, ID_LOOKUP );
	Controls_InitAction( &s_controls.lookdown, ID_LOOKDOWN );
	Controls_InitAction( &s_controls.mouselook, ID_MOUSELOOK );
	Controls_InitAction( &s_controls.centerview, ID_CENTERVIEW );
	Controls_InitAction( &s_controls.zoomview, ID_ZOOMVIEW );
	Controls_InitAction( &s_controls.useitem, ID_USEITEM );
	Controls_InitAction( &s_controls.showscores, ID_SHOWSCORES );
	Controls_InitAction( &s_controls.gesture, ID_GESTURE );
	Controls_InitAction( &s_controls.chat, ID_CHAT );
	Controls_InitAction( &s_controls.chat2, ID_CHAT2 );
	Controls_InitAction( &s_controls.chat3, ID_CHAT3 );
	Controls_InitAction( &s_controls.chat4, ID_CHAT4 );
	Controls_InitAction( &s_controls.botmenu, ID_BOTMENU );
	Controls_InitAction( &s_controls.ready, ID_READY );	// RWA: ready-up during warmup (default F3)
	Controls_InitAction( &s_controls.screenshot, ID_SCREENSHOT );	// RWA: screenshot (default F11)
	Controls_InitAction( &s_controls.showstats, ID_SHOWSTATS );	// RWA: stats panel (+wstats)
	Controls_InitAction( &s_controls.offhandgrapple, ID_OFFHANDGRAPPLE );	// RWA: off-hand grapple (+button5)
	Controls_InitAction( &s_controls.voteyes, ID_VOTEYES );	// RWA: vote yes (default F1)
	Controls_InitAction( &s_controls.voteno, ID_VOTENO );	// RWA: vote no (default F2)

	// cvar controls
	s_controls.alwaysrun.generic.type      = MTYPE_RADIOBUTTON;
	s_controls.alwaysrun.generic.flags	   = QMF_SMALLFONT;
	s_controls.alwaysrun.generic.name	   = "Always Run";
	s_controls.alwaysrun.generic.id        = ID_ALWAYSRUN;
	s_controls.alwaysrun.generic.callback  = Controls_MenuEvent;
	s_controls.alwaysrun.generic.statusbar = Controls_StatusBar;

	s_controls.sensitivity.generic.type	     = MTYPE_SLIDER;
	s_controls.sensitivity.generic.flags	 = QMF_SMALLFONT;
	s_controls.sensitivity.generic.name	     = "Mouse Speed";
	s_controls.sensitivity.generic.id 	     = ID_MOUSESPEED;
	s_controls.sensitivity.generic.callback  = Controls_MenuEvent;
	s_controls.sensitivity.minvalue		     = 2;
	s_controls.sensitivity.maxvalue		     = 30;
	s_controls.sensitivity.generic.statusbar = Controls_StatusBar;

	s_controls.smoothmouse.generic.type      = MTYPE_RADIOBUTTON;
	s_controls.smoothmouse.generic.flags	 = QMF_SMALLFONT;
	s_controls.smoothmouse.generic.name	     = "Smooth Mouse";
	s_controls.smoothmouse.generic.id        = ID_SMOOTHMOUSE;
	s_controls.smoothmouse.generic.callback  = Controls_MenuEvent;
	s_controls.smoothmouse.generic.statusbar = Controls_StatusBar;

	s_controls.invertmouse.generic.type      = MTYPE_RADIOBUTTON;
	s_controls.invertmouse.generic.flags	 = QMF_SMALLFONT;
	s_controls.invertmouse.generic.name	     = "Invert Mouse";
	s_controls.invertmouse.generic.id        = ID_INVERTMOUSE;
	s_controls.invertmouse.generic.callback  = Controls_MenuEvent;
	s_controls.invertmouse.generic.statusbar = Controls_StatusBar;

	s_controls.freelook.generic.type		= MTYPE_RADIOBUTTON;
	s_controls.freelook.generic.flags		= QMF_SMALLFONT;
	s_controls.freelook.generic.name		= "Free Look";
	s_controls.freelook.generic.id			= ID_FREELOOK;
	s_controls.freelook.generic.callback	= Controls_MenuEvent;
	s_controls.freelook.generic.statusbar	= Controls_StatusBar;

	s_controls.joyenable.generic.type      = MTYPE_RADIOBUTTON;
	s_controls.joyenable.generic.flags	   = QMF_SMALLFONT;
	s_controls.joyenable.generic.name	   = "Controller";
	s_controls.joyenable.generic.id        = ID_JOYENABLE;
	s_controls.joyenable.generic.callback  = Controls_MenuEvent;
	s_controls.joyenable.generic.statusbar = Controls_JoyStatusBar;

	s_controls.joythreshold.generic.type	  = MTYPE_SLIDER;
	s_controls.joythreshold.generic.flags	  = QMF_SMALLFONT;
	s_controls.joythreshold.generic.name	  = "Stick Deadzone";
	s_controls.joythreshold.generic.id 	      = ID_JOYTHRESHOLD;
	s_controls.joythreshold.generic.callback  = Controls_MenuEvent;
	s_controls.joythreshold.minvalue		  = 0.05f;
	s_controls.joythreshold.maxvalue		  = 0.75f;
	s_controls.joythreshold.generic.statusbar = Controls_JoyStatusBar;

	s_controls.autoswitch.generic.type      = MTYPE_RADIOBUTTON;
	s_controls.autoswitch.generic.flags	    = QMF_SMALLFONT;
	s_controls.autoswitch.generic.name	    = "Autoswitch";	// RWA: shorter, fits the label column
	s_controls.autoswitch.generic.id        = ID_AUTOSWITCH;
	s_controls.autoswitch.generic.callback  = Controls_MenuEvent;
	s_controls.autoswitch.generic.statusbar = Controls_StatusBar;

	// RWA: positions first
	Controls_Layout();

	for ( i = 0; i < NUM_CTRL_ROWS; i++ ) {	// RWA: column by column
		if ( g_ctrlRows[i].item ) {
			Menu_AddItem( &s_controls.menu, g_ctrlRows[i].item );
		}
	}
	Menu_AddItem( &s_controls.menu, &s_controls.back );
	Menu_AddItem( &s_controls.menu, &s_controls.reset );	// RWA: RESET button

	// RWA: page button (two-page mode only)
	s_controls.pageButton.generic.type     = MTYPE_PTEXT;
	s_controls.pageButton.generic.flags    = QMF_RIGHT_JUSTIFY|QMF_PULSEIFFOCUS;
	s_controls.pageButton.generic.id       = ID_PAGE;
	s_controls.pageButton.generic.callback = Controls_MenuEvent;
	s_controls.pageButton.generic.x        = UI_RWA_Left() + UI_RWA_Width() - 8;
	s_controls.pageButton.generic.y        = 480 - 44;
	s_controls.pageButton.string           = "PAGE 2 >";
	s_controls.pageButton.style            = UI_RIGHT|UI_SMALLFONT;
	s_controls.pageButton.color            = color_menu;
	if ( s_controls.columns < CTRL_COLUMNS ) {
		Menu_AddItem( &s_controls.menu, &s_controls.pageButton );
	}

	// RWA: Menu_AddItem resets the hit boxes, so lay the rows out again
	Controls_Layout();
	Controls_ShowPage( 0 );

	// initialize the configurable cvars
	Controls_InitCvars();

	// initialize the current config
	Controls_GetConfig();

	// update the ui
	Controls_Update();
}


/*
=================
Controls_Cache
=================
*/
void Controls_Cache( void ) {
	trap_R_RegisterShaderNoMip( ART_BACK0 );
	trap_R_RegisterShaderNoMip( ART_BACK1 );
	trap_R_RegisterShaderNoMip( ART_RESET0 );	// RWA: RESET button
	trap_R_RegisterShaderNoMip( ART_RESET1 );	// RWA: RESET button
}


/*
=================
UI_ControlsMenu
=================
*/
void UI_ControlsMenu( void ) {
	Controls_MenuInit();
	UI_PushMenu( &s_controls.menu );
}
