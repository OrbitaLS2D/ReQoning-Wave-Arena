// Copyright (C) 1999-2000 Id Software, Inc.
//
#include "ui_local.h"

void GraphicsOptions_MenuInit( void );

/*
=======================================================================

DRIVER INFORMATION MENU

=======================================================================
*/


#define DRIVERINFO_BACK0	"menu/art/back_0"
#define DRIVERINFO_BACK1	"menu/art/back_1"

static char* driverinfo_artlist[] = 
{
	DRIVERINFO_BACK0,
	DRIVERINFO_BACK1,
	NULL,
};

#define ID_DRIVERINFOBACK	100

typedef struct
{
	menuframework_s	menu;
	menutext_s		banner;
	menubitmap_s	back;
	char			stringbuff[1024];
	char*			strings[64];
	int				numstrings;
} driverinfo_t;

static driverinfo_t	s_driverinfo;

/*
=================
DriverInfo_Event
=================
*/
static void DriverInfo_Event( void* ptr, int event )
{
	if (event != QM_ACTIVATED)
		return;

	switch (((menucommon_s*)ptr)->id)
	{
		case ID_DRIVERINFOBACK:
			UI_PopMenu();
			break;
	}
}

/*
=================
DriverInfo_MenuDraw
=================
*/
static void DriverInfo_MenuDraw( void )
{
	int	i;
	int	y;

	Menu_Draw( &s_driverinfo.menu );

	// RWA: RWA menu theme color
	UI_DrawString( 320, 80, "VENDOR", UI_CENTER|UI_SMALLFONT, color_menu );
	UI_DrawString( 320, 152, "PIXELFORMAT", UI_CENTER|UI_SMALLFONT, color_menu );
	UI_DrawString( 320, 192, "EXTENSIONS", UI_CENTER|UI_SMALLFONT, color_menu );

	UI_DrawString( 320, 80+16, uis.glconfig.vendor_string, UI_CENTER|UI_SMALLFONT, text_color_normal );
	UI_DrawString( 320, 96+16, uis.glconfig.version_string, UI_CENTER|UI_SMALLFONT, text_color_normal );
	UI_DrawString( 320, 112+16, uis.glconfig.renderer_string, UI_CENTER|UI_SMALLFONT, text_color_normal );
	UI_DrawString( 320, 152+16, va ("color(%d-bits) Z(%d-bits) stencil(%d-bits)", uis.glconfig.colorBits, uis.glconfig.depthBits, uis.glconfig.stencilBits), UI_CENTER|UI_SMALLFONT, text_color_normal );

	// double column
	y = 192+16;
	for (i=0; i<s_driverinfo.numstrings/2; i++) {
		UI_DrawString( 320-4, y, s_driverinfo.strings[i*2], UI_RIGHT|UI_SMALLFONT, text_color_normal );
		UI_DrawString( 320+4, y, s_driverinfo.strings[i*2+1], UI_LEFT|UI_SMALLFONT, text_color_normal );
		y += SMALLCHAR_HEIGHT;
	}

	if (s_driverinfo.numstrings & 1)
		UI_DrawString( 320, y, s_driverinfo.strings[s_driverinfo.numstrings-1], UI_CENTER|UI_SMALLFONT, text_color_normal );
}

/*
=================
DriverInfo_Cache
=================
*/
void DriverInfo_Cache( void )
{
	int	i;

	// touch all our pics
	for (i=0; ;i++)
	{
		if (!driverinfo_artlist[i])
			break;
		trap_R_RegisterShaderNoMip(driverinfo_artlist[i]);
	}
}

/*
=================
UI_DriverInfo_Menu
=================
*/
static void UI_DriverInfo_Menu( void )
{
	char*	eptr;
	int		i;
	int		len;

	// zero set all our globals
	memset( &s_driverinfo, 0 ,sizeof(driverinfo_t) );

	DriverInfo_Cache();

	s_driverinfo.menu.fullscreen = qtrue;
	s_driverinfo.menu.draw       = DriverInfo_MenuDraw;

	s_driverinfo.banner.generic.type  = MTYPE_BTEXT;
	s_driverinfo.banner.generic.x	  = 320;
	s_driverinfo.banner.generic.y	  = 16;
	s_driverinfo.banner.string		  = "DRIVER INFO";
	s_driverinfo.banner.color	      = color_white;
	s_driverinfo.banner.style	      = UI_CENTER;

	s_driverinfo.back.generic.type	   = MTYPE_BITMAP;
	s_driverinfo.back.generic.name     = DRIVERINFO_BACK0;
	s_driverinfo.back.generic.flags    = QMF_LEFT_JUSTIFY|QMF_PULSEIFFOCUS;
	s_driverinfo.back.generic.callback = DriverInfo_Event;
	s_driverinfo.back.generic.id	   = ID_DRIVERINFOBACK;
	s_driverinfo.back.generic.x		   = 0;
	s_driverinfo.back.generic.y		   = 480-64;
	s_driverinfo.back.width  		   = 128;
	s_driverinfo.back.height  		   = 64;
	s_driverinfo.back.focuspic         = DRIVERINFO_BACK1;

  // TTimo: overflow with particularly long GL extensions (such as the gf3)
  // https://zerowing.idsoftware.com/bugzilla/show_bug.cgi?id=399
  // NOTE: could have pushed the size of stringbuff, but the list is already out of the screen
  // (no matter what your resolution)
  Q_strncpyz(s_driverinfo.stringbuff, uis.glconfig.extensions_string, 1024);

	// build null terminated extension strings
	eptr = s_driverinfo.stringbuff;
	while ( s_driverinfo.numstrings<40 && *eptr )
	{
		while ( *eptr == ' ' )
			*eptr++ = '\0';

		// track start of valid string
		if (*eptr && *eptr != ' ')
			s_driverinfo.strings[s_driverinfo.numstrings++] = eptr;

		while ( *eptr && *eptr != ' ' )
			eptr++;
	}

	// safety length strings for display
	for (i=0; i<s_driverinfo.numstrings; i++) {
		len = strlen(s_driverinfo.strings[i]);
		if (len > 32) {
			s_driverinfo.strings[i][len-1] = '>';
			s_driverinfo.strings[i][len]   = '\0';
		}
	}

	Menu_AddItem( &s_driverinfo.menu, &s_driverinfo.banner );
	Menu_AddItem( &s_driverinfo.menu, &s_driverinfo.back );

	UI_PushMenu( &s_driverinfo.menu );
}

/*
=======================================================================

GRAPHICS OPTIONS MENU

=======================================================================
*/

#define GRAPHICSOPTIONS_BACK0	"menu/art/back_0"
#define GRAPHICSOPTIONS_BACK1	"menu/art/back_1"
#define GRAPHICSOPTIONS_ACCEPT0	"menu/art/accept_0"
#define GRAPHICSOPTIONS_ACCEPT1	"menu/art/accept_1"
#define GRAPHICSOPTIONS_RESET0	"menu/art/reset_0"	// RWA: RESET button
#define GRAPHICSOPTIONS_RESET1	"menu/art/reset_1"	// RWA: RESET button

#define ID_BACK2		101
#define ID_FULLSCREEN	102
#define ID_LIST			103
#define ID_MODE			104
#define ID_DRIVERINFO	105
#define ID_SYS_RESET	110	// RWA: RESET button
#define ID_GRAPHICS		106
#define ID_DISPLAY		107
#define ID_SOUND		108
#define ID_NETWORK		109

// RWA: System page layout (one page: Video | Advanced | Sound over Network, driver info under them)
#define SYS_TOP			62
#define SYS_ROW			15
#define SYS_HEAD		20
#define SYS_LABELW		136
#define SYS_SIDE_LABELW	100	// RWA: Sound and Network labels are shorter, so their values can sit further left
#define SYS_PANEL_BOTTOM	355
#define SYS_INFO_TOP	360
#define SYS_INFO_LINES	3
#define ID_SYS_BASE		300

// RWA: System page options besides the stock graphics controls
static const char *sys_overbrightNames[] = { "0", "1", "2", "3", "4", NULL };
static const char *sys_khzNames[] = { "22 kHz", "44 kHz", "48 kHz", NULL };
// RWA: Rate is shown in KB/s (rate / 1000). A rate that is not one of these
// choices is shown as its own "N KB/s" entry until the user picks a choice.
static const char *sys_rateChoices[] = { "10 KB/s", "25 KB/s", "50 KB/s", "90 KB/s", "100 KB/s", NULL };
static const int sys_rateChoiceValues[] = { 10000, 25000, 50000, 90000, 100000 };
static const char *sys_rateNames[7];
static int sys_rateValues[6];
static char sys_rateCustom[24];
static const int sys_khzValues[] = { 22, 44, 48 };
// RWA: advanced video options (column 1)
static const char *sys_msaaNames[] = { "Off", "2x", "4x", "8x", NULL };
static const int sys_msaaValues[] = { 0, 2, 4, 8 };
static const char *sys_anisoNames[] = { "Off", "2x", "4x", "8x", "16x", NULL };
static const int sys_anisoValues[] = { 0, 2, 4, 8, 16 };

#define PF_VIDRESTART			64		// RWA: latched video cvar: written by Accept, which then runs vid_restart
enum {
	SC_LIST, SC_RENDERER, SC_MODE, SC_FULLSCREEN, SC_COLORDEPTH, SC_EXTENSIONS,
	SC_LIGHTING, SC_GEOMETRY, SC_TQ, SC_TEXTUREBITS, SC_FILTER
};

#define SYS_ANISO_CVAR			"r_ext_max_anisotropy"	// RWA: Anisotropy also sets r_ext_texture_filter_anisotropic

static const char *sys_scaleNames[] = { "Off", "Nearest", "Nearest Fit", "Linear", "Linear Fit", NULL };

// RWA: approved System layout. Stock video controls are placed by the same
// table: column, then the stock control (sys = -1) or the sys_items entry.
static const rwaOption_t sys_items[] = {
	// column 0: VIDEO extras
	{ PT_RADIO,		0, "VSync",				"r_swapInterval",		NULL, NULL, 0, 0, 0, PF_APPLY, "Wait for the monitor refresh (no tearing, adds latency)" },
	{ PT_FIELD,		0, "Max FPS",			"com_maxfps",			NULL, NULL, 0, 1000, 4, 0, "Frame rate cap (0 = none)" },
	{ PT_SLIDER,	0, "Brightness",		"r_gamma",				NULL, NULL, 5, 20, 0.1f, 0, "Display gamma" },
	{ PT_LIST,		0, "Map Overbright",	"r_mapOverBrightBits",	sys_overbrightNames, NULL, 0, 0, 0, PF_APPLY, "Map light saturation (default 2)" },
	{ PT_SLIDER,	0, "Screen Size",		"cg_viewsize",			NULL, NULL, 3, 10, 10, 0, "Size of the 3D view" },

	// column 1: QUALITY extras
	{ PT_SECTION,	1, "QUALITY" },
	{ PT_LIST,		1, "Anisotropy",		SYS_ANISO_CVAR,			sys_anisoNames, sys_anisoValues, 0, 0, 0, PF_VIDRESTART, "Keeps textures sharp at an angle" },
	{ PT_RADIO,		1, "Framebuffer",		"r_fbo",				NULL, NULL, 0, 0, 0, PF_VIDRESTART, "Framebuffer effects. Anti-Aliasing, Supersampling, Bloom, HDR and Render Scale need it" },
	{ PT_LIST,		1, "Anti-Aliasing",		"r_ext_multisample",	sys_msaaNames, sys_msaaValues, 0, 0, 0, PF_VIDRESTART, "Smooths jagged edges (MSAA). Needs Framebuffer On" },
	{ PT_RADIO,		1, "Supersampling",		"r_ext_supersample",	NULL, NULL, 0, 0, 0, PF_VIDRESTART, "Renders at double size and scales down. Needs Framebuffer On" },
	{ PT_RADIO,		1, "Bloom",				"r_bloom",				NULL, NULL, 0, 0, 0, PF_VIDRESTART, "Glow around bright areas. Needs Framebuffer On" },
	{ PT_RADIO,		1, "HDR",				"r_hdr",				NULL, NULL, 0, 0, 0, PF_VIDRESTART, "Higher precision color, less banding. Needs Framebuffer On" },
	{ PT_LIST,		1, "Render Scale",		"r_renderScale",		sys_scaleNames, NULL, 0, 0, 0, PF_VIDRESTART, "Scales the r_renderWidth x r_renderHeight image to the window. Needs Framebuffer On" },
	{ PT_RADIO,		1, "Dynamic Lights",	"r_dynamiclight",		NULL, NULL, 0, 0, 0, 0, "Lights from shots and explosions" },
	{ PT_RADIO,		1, "High Quality Sky",	"r_fastsky",			NULL, NULL, 0, 0, 0, PF_INVERT, "Off = flat sky and no portal views" },

	// column 2: SOUND, then NETWORK
	{ PT_SECTION,	2, "SOUND" },
	{ PT_SLIDER,	2, "Effects Volume",	"s_volume",				NULL, NULL, 0, 10, 0.1f, 0, "Sound effects volume" },
	{ PT_SLIDER,	2, "Music Volume",		"s_musicvolume",		NULL, NULL, 0, 10, 0.1f, 0, "Music volume" },
	{ PT_LIST,		2, "Sound Quality",		"s_khz",				sys_khzNames, sys_khzValues, 0, 0, 0, PF_SNDRESTART, "Mixing rate (restarts the sound)" },
	{ PT_RADIO,		2, "Doppler",			"s_doppler",			NULL, NULL, 0, 0, 0, 0, "Pitch shift of passing rockets" },
	{ PT_RADIO,		2, "Mute Unfocused",	"s_muteWhenUnfocused",	NULL, NULL, 0, 0, 0, 0, "Mute when the game window loses focus" },
	{ PT_RADIO,		2, "Mute Minimized",	"s_muteWhenMinimized",	NULL, NULL, 0, 0, 0, 0, "Mute when the game is minimized" },

	{ PT_SECTION,	2, "NETWORK" },
	{ PT_LIST,		2, "Rate",				"rate",					sys_rateNames, sys_rateValues, 0, 0, 0, 0, "Network rate in KB/s" },
	{ PT_FIELD,		2, "Snaps",				"snaps",				NULL, NULL, 1, 1000, 4, 0, "Snapshots per second you ask the server for" },
	{ PT_FIELD,		2, "Max Packets",		"cl_maxpackets",		NULL, NULL, 1, 1000, 4, 0, "Packets per second you send" },
	{ PT_RADIO,		2, "Allow Download",	"cl_allowDownload",		NULL, NULL, 0, 0, 0, 0, "Download missing maps and files from servers" },
};
#define SYS_NUM_ITEMS	( ARRAY_LEN( sys_items ) )

typedef struct {
	int		column;
	int		stock;		// SC_* or -1 for a sys_items entry
	int		sys;		// sys_items index when stock is -1
} sysRow_t;

static const sysRow_t sys_layout[] = {
	{ 0, SC_LIST, -1 },
	{ 0, SC_RENDERER, -1 },
	{ 0, SC_MODE, -1 },
	{ 0, SC_FULLSCREEN, -1 },
	{ 0, -1, 0 },		// VSync
	{ 0, -1, 1 },		// Max FPS
	{ 0, -1, 2 },		// Brightness
	{ 0, -1, 3 },		// Map Overbright
	{ 0, -1, 4 },		// Screen Size
	{ 0, SC_COLORDEPTH, -1 },
	{ 0, SC_EXTENSIONS, -1 },

	{ 1, -1, 5 },		// QUALITY
	{ 1, SC_LIGHTING, -1 },
	{ 1, SC_GEOMETRY, -1 },
	{ 1, SC_TQ, -1 },
	{ 1, SC_TEXTUREBITS, -1 },
	{ 1, SC_FILTER, -1 },
	{ 1, -1, 6 },		// Anisotropy
	{ 1, -1, 7 },		// Framebuffer
	{ 1, -1, 8 },		// Anti-Aliasing
	{ 1, -1, 9 },		// Supersampling
	{ 1, -1, 10 },		// Bloom
	{ 1, -1, 11 },		// HDR
	{ 1, -1, 12 },		// Render Scale
	{ 1, -1, 13 },		// Dynamic Lights
	{ 1, -1, 14 },		// High Quality Sky

	{ 2, -1, 15 },		// SOUND
	{ 2, -1, 16 },
	{ 2, -1, 17 },
	{ 2, -1, 18 },
	{ 2, -1, 19 },
	{ 2, -1, 20 },		// Mute Unfocused
	{ 2, -1, 21 },		// Mute Minimized
	{ 2, -1, 22 },		// NETWORK
	{ 2, -1, 23 },
	{ 2, -1, 24 },
	{ 2, -1, 25 },
	{ 2, -1, 26 },
};
#define SYS_NUM_ROWS	( ARRAY_LEN( sys_layout ) )


typedef struct {
	menuframework_s	menu;

	menutext_s		banner;

	menutext_s		graphics;
	menutext_s		display;
	menutext_s		sound;
	menutext_s		network;

	menulist_s		list;
	menulist_s		renderer;	// RWA: cl_renderer, OpenGL or Vulkan
	menulist_s		mode;		// RWA: one-item row, click opens the resolution menu
	menuslider_s	tq;
	menulist_s  	fs;
	menulist_s  	lighting;
	menulist_s  	allow_extensions;
	menulist_s  	texturebits;
	menulist_s  	colordepth;
	menulist_s  	geometry;
	menulist_s  	filter;
	menutext_s		driverinfo;

	menubitmap_s	apply;
	menubitmap_s	back;
	menubitmap_s	reset;	// RWA: RESET button

	// RWA: pending resolution (applied by Accept): -2 desktop, -1 custom, else engine r_mode
	int				vidmode;
	int				customw;
	int				customh;
	char			modelabel[32];
	const char		*modeitems[2];
	int				currenty;	// y of the "Current:" line
	int				currentx;	// RWA: x of the "Current:" value

	// RWA: System page
	rwaOptionWidget_t	extra[SYS_NUM_ITEMS];
	float			colX[3];
	float			colW[3];
	int				infoScroll;			// first driver info line shown
	int				sndKhz;				// RWA: s_khz the sound is running at (Accept)
	char			saved[SYS_NUM_ITEMS][16];	// RWA: sys_items cvar strings when the page opened (fields)
	char			savedAnisoOn[16];	// RWA: r_ext_texture_filter_anisotropic when the page opened
	int				numInfo;
	char			infoBuf[4096];
	char			*info[160];
} graphicsoptions_t;

typedef struct
{
	int mode;
	qboolean fullscreen;
	int tq;
	int lighting;
	int colordepth;
	int texturebits;
	int geometry;
	int filter;
	qboolean extensions;
	int renderer;	// RWA: 0 = opengl, 1 = vulkan; not part of the templates
	int customw;	// RWA: r_customWidth/Height, only compared when mode is -1
	int customh;
} InitialVideoOptions_s;

static InitialVideoOptions_s	s_ivo;
static graphicsoptions_t		s_graphicsoptions;	

static menucommon_s *GraphicsOptions_StockControl( int stock ) {
	switch ( stock ) {
	case SC_LIST:			return &s_graphicsoptions.list.generic;
	case SC_RENDERER:		return &s_graphicsoptions.renderer.generic;
	case SC_MODE:			return &s_graphicsoptions.mode.generic;
	case SC_FULLSCREEN:		return &s_graphicsoptions.fs.generic;
	case SC_COLORDEPTH:		return &s_graphicsoptions.colordepth.generic;
	case SC_EXTENSIONS:		return &s_graphicsoptions.allow_extensions.generic;
	case SC_LIGHTING:		return &s_graphicsoptions.lighting.generic;
	case SC_GEOMETRY:		return &s_graphicsoptions.geometry.generic;
	case SC_TQ:				return &s_graphicsoptions.tq.generic;
	case SC_TEXTUREBITS:	return &s_graphicsoptions.texturebits.generic;
	case SC_FILTER:			return &s_graphicsoptions.filter.generic;
	}
	return NULL;
}

static int GraphicsOptions_StockColumn( int stock ) {
	int i;

	for ( i = 0; i < SYS_NUM_ROWS; i++ ) {
		if ( sys_layout[i].stock == stock ) {
			return sys_layout[i].column;
		}
	}
	return 0;
}

static InitialVideoOptions_s s_ivo_templates[] =
{
	{
		4, qtrue, 2, 0, 2, 2, 1, 1, qtrue	// JDC: this was tq 3
	},
	{
		3, qtrue, 2, 0, 0, 0, 1, 0, qtrue
	},
	{
		2, qtrue, 1, 0, 1, 0, 0, 0, qtrue
	},
	{
		2, qtrue, 1, 1, 1, 0, 0, 0, qtrue
	},
	{
		3, qtrue, 1, 0, 0, 0, 1, 0, qtrue
	}
};

#define NUM_IVO_TEMPLATES ( ARRAY_LEN( s_ivo_templates ) )

/*
RWA: copy of the engine cl_vidModes[] sizes (cl_main.c), index = r_mode.
Keep in sync if the engine list grows; modes are only ever appended there.
*/
static const int rwa_modeSizes[][2] =
{
	{  320,  240 }, {  400,  300 }, {  512,  384 }, {  640,  480 },	//  0- 3
	{  800,  600 }, {  960,  720 }, { 1024,  768 }, { 1152,  864 },	//  4- 7
	{ 1280, 1024 }, { 1600, 1200 }, { 2048, 1536 }, {  856,  480 },	//  8-11
	{ 1280,  960 }, { 1280,  720 }, { 1280,  800 }, { 1366,  768 },	// 12-15
	{ 1440,  900 }, { 1600,  900 }, { 1680, 1050 }, { 1920, 1080 },	// 16-19
	{ 1920, 1200 }, { 2560, 1080 }, { 3440, 1440 }, { 3840, 2160 },	// 20-23
	{ 4096, 2160 }, { 2560, 1440 }									// 24-25
};
#define RWA_NUM_MODES	( ARRAY_LEN( rwa_modeSizes ) )

// RWA: the only modes offered in the resolution menu columns
static const int rwa_modes43[] = { 3, 4, 5, 6, 7, 12, 9, 10 };
static const int rwa_modes169[] = { 13, 15, 17, 19, 25, 23 };
#define RWA_NUM_43	( ARRAY_LEN( rwa_modes43 ) )
#define RWA_NUM_169	( ARRAY_LEN( rwa_modes169 ) )

/*
=================
GraphicsOptions_ModeString

RWA: "Desktop", "Custom WxH" or "WxH" for a pending/effective mode
=================
*/
static const char *GraphicsOptions_ModeString( int mode, int customw, int customh )
{
	if ( mode == -2 )
		return "Desktop";
	if ( mode == -1 )
		return va( "Custom %ix%i", customw, customh );
	if ( mode >= 0 && mode < RWA_NUM_MODES )
		return va( "%ix%i", rwa_modeSizes[mode][0], rwa_modeSizes[mode][1] );
	return "Unknown";
}

/*
=================
GraphicsOptions_CurrentString

RWA: live size from the renderer's glconfig, display only
=================
*/
static const char *GraphicsOptions_CurrentString( void )
{
	trap_GetGlconfig( &uis.glconfig );
	if ( uis.glconfig.vidWidth <= 0 || uis.glconfig.vidHeight <= 0 )
		return "Current: unknown";
	return va( "Current: %ix%i", uis.glconfig.vidWidth, uis.glconfig.vidHeight );
}


/*
=================
RWA: System page option helpers

Every option on the System page is pending until Accept. Nothing is written
to a cvar while the user edits; Back, Escape and leaving throw the edits away.
=================
*/
static qboolean Sys_IsAniso( const rwaOption_t *o ) {
	return o->cvar && !strcmp( o->cvar, SYS_ANISO_CVAR );
}

static void Sys_PrepareRateList( void ) {
	int		rate, i, n, kb, frac;

	rate = (int)trap_Cvar_VariableValue( "rate" );
	n = 0;
	for ( i = 0; sys_rateChoices[i]; i++ ) {
		sys_rateNames[n] = sys_rateChoices[i];
		sys_rateValues[n] = sys_rateChoiceValues[i];
		n++;
	}
	for ( i = 0; i < n; i++ ) {
		if ( sys_rateValues[i] == rate ) {
			sys_rateNames[n] = NULL;
			return;
		}
	}
	kb = rate / 1000;
	frac = rate % 1000;
	if ( frac < 0 ) {
		frac = -frac;
	}
	if ( frac == 0 ) {
		Com_sprintf( sys_rateCustom, sizeof( sys_rateCustom ), "%i KB/s", kb );
	} else {
		Com_sprintf( sys_rateCustom, sizeof( sys_rateCustom ), "%i.%i KB/s", kb, frac / 100 );
	}
	sys_rateNames[n] = sys_rateCustom;
	sys_rateValues[n] = rate;
	n++;
	sys_rateNames[n] = NULL;
}

static void Sys_LoadOption( int i ) {
	const rwaOption_t	*o = &sys_items[i];
	rwaOptionWidget_t	*w = &s_graphicsoptions.extra[i];
	int		a, k, best = 1, bestd = 9999;

	if ( o->cvar && !strcmp( o->cvar, "rate" ) ) {
		int	n;

		Sys_PrepareRateList();
		// Menu_AddItem counts the choices before this list is filled in,
		// and the custom entry can appear or go away on a later reload.
		n = 0;
		while ( sys_rateNames[n] ) {
			n++;
		}
		w->list.numitems = n;
	}
	UI_RWA_OptionLoad( o, w );
	if ( Sys_IsAniso( o ) ) {
		// Off when anisotropic filtering is disabled, else the nearest level
		if ( !trap_Cvar_VariableValue( "r_ext_texture_filter_anisotropic" ) ) {
			w->list.curvalue = 0;
		} else {
			a = (int)trap_Cvar_VariableValue( o->cvar );
			for ( k = 1; sys_anisoValues[k] || k < 5; k++ ) {
				int d = abs( sys_anisoValues[k] - a );
				if ( d < bestd ) {
					bestd = d;
					best = k;
				}
				if ( k == 4 ) {
					break;
				}
			}
			w->list.curvalue = best;
		}
		w->loaded = w->list.curvalue;
	}
	trap_Cvar_VariableStringBuffer( o->cvar, s_graphicsoptions.saved[i], sizeof( s_graphicsoptions.saved[i] ) );
}

static void Sys_StoreOption( int i ) {
	const rwaOption_t	*o = &sys_items[i];
	rwaOptionWidget_t	*w = &s_graphicsoptions.extra[i];

	if ( o->type == PT_SECTION || !o->cvar ) {
		return;
	}
	if ( Sys_IsAniso( o ) ) {
		if ( w->list.curvalue <= 0 ) {
			trap_Cvar_Set( "r_ext_texture_filter_anisotropic", "0" );
		} else {
			trap_Cvar_Set( "r_ext_texture_filter_anisotropic", "1" );
			trap_Cvar_SetValue( o->cvar, sys_anisoValues[w->list.curvalue] );
		}
		return;
	}
	UI_RWA_OptionStore( o, w );
}

// the option differs from what it was when the page opened
static qboolean Sys_OptionChanged( int i ) {
	const rwaOption_t	*o = &sys_items[i];
	rwaOptionWidget_t	*w = &s_graphicsoptions.extra[i];

	if ( o->type == PT_SECTION || !o->cvar ) {
		return qfalse;
	}
	if ( o->type == PT_FIELD ) {
		return strcmp( w->field.field.buffer, s_graphicsoptions.saved[i] ) != 0;
	}
	return UI_RWA_OptionValue( o, w ) != w->loaded;
}

static qboolean Sys_AnyChanged( void ) {
	int i;

	for ( i = 0; i < SYS_NUM_ITEMS; i++ ) {
		if ( Sys_OptionChanged( i ) ) {
			return qtrue;
		}
	}
	return qfalse;
}

// a changed option needs vid_restart (latched video cvars)
static qboolean Sys_VideoRestartNeeded( void ) {
	int i;

	for ( i = 0; i < SYS_NUM_ITEMS; i++ ) {
		if ( ( sys_items[i].flags & ( PF_APPLY | PF_VIDRESTART ) ) && Sys_OptionChanged( i ) ) {
			return qtrue;
		}
	}
	return qfalse;
}

static qboolean Sys_SoundRestartNeeded( void ) {
	int i;

	for ( i = 0; i < SYS_NUM_ITEMS; i++ ) {
		if ( ( sys_items[i].flags & PF_SNDRESTART ) && Sys_OptionChanged( i ) ) {
			return qtrue;
		}
	}
	return qfalse;
}


/*
=================
GraphicsOptions_GetInitialVideo
=================
*/
static void GraphicsOptions_GetInitialVideo( void )
{
	s_ivo.colordepth  = s_graphicsoptions.colordepth.curvalue;
	// RWA: video settings: custom size and renderer choice
	s_ivo.mode        = s_graphicsoptions.vidmode;
	s_ivo.customw     = s_graphicsoptions.customw;
	s_ivo.customh     = s_graphicsoptions.customh;
	s_ivo.fullscreen  = s_graphicsoptions.fs.curvalue;
	s_ivo.extensions  = s_graphicsoptions.allow_extensions.curvalue;
	s_ivo.tq          = s_graphicsoptions.tq.curvalue;
	s_ivo.lighting    = s_graphicsoptions.lighting.curvalue;
	s_ivo.geometry    = s_graphicsoptions.geometry.curvalue;
	s_ivo.filter      = s_graphicsoptions.filter.curvalue;
	s_ivo.texturebits = s_graphicsoptions.texturebits.curvalue;
	// RWA: video settings: custom size and renderer choice
	s_ivo.renderer    = s_graphicsoptions.renderer.curvalue;
}

/*
=================
GraphicsOptions_CheckConfig
=================
*/
static void GraphicsOptions_CheckConfig( void )
{
	int i;

	for ( i = 0; i < NUM_IVO_TEMPLATES; i++ )
	{
		if ( s_ivo_templates[i].colordepth != s_graphicsoptions.colordepth.curvalue )
			continue;
		// RWA: video settings: custom size and renderer choice
		if ( s_ivo_templates[i].mode != s_graphicsoptions.vidmode )
			continue;
		if ( s_ivo_templates[i].fullscreen != s_graphicsoptions.fs.curvalue )
			continue;
		if ( s_ivo_templates[i].tq != s_graphicsoptions.tq.curvalue )
			continue;
		if ( s_ivo_templates[i].lighting != s_graphicsoptions.lighting.curvalue )
			continue;
		if ( s_ivo_templates[i].geometry != s_graphicsoptions.geometry.curvalue )
			continue;
		if ( s_ivo_templates[i].filter != s_graphicsoptions.filter.curvalue )
			continue;
//		if ( s_ivo_templates[i].texturebits != s_graphicsoptions.texturebits.curvalue )
//			continue;
		s_graphicsoptions.list.curvalue = i;
		return;
	}
	s_graphicsoptions.list.curvalue = 4;
}

/*
=================
GraphicsOptions_UpdateMenuItems
=================
*/
/*
=================
Sys_UpdateFboDependents

RWA: Anti-Aliasing, Supersampling, Bloom, HDR and Render Scale need r_fbo.
They are greyed out and not selectable unless the pending Framebuffer row is On.
Their values are kept while greyed.
=================
*/
static void Sys_UpdateFboDependents( void ) {
	int			i, fbo = -1;
	qboolean	on = qfalse;

	for ( i = 0; i < SYS_NUM_ITEMS; i++ ) {
		if ( sys_items[i].cvar && !strcmp( sys_items[i].cvar, "r_fbo" ) ) {
			fbo = i;
			on = s_graphicsoptions.extra[i].radio.curvalue ? qtrue : qfalse;
		}
	}
	if ( fbo < 0 ) {
		return;
	}
	for ( i = 0; i < SYS_NUM_ITEMS; i++ ) {
		const char		*cvar = sys_items[i].cvar;
		menucommon_s	*c;

		if ( !cvar || i == fbo ) {
			continue;
		}
		if ( strcmp( cvar, "r_ext_multisample" ) && strcmp( cvar, "r_ext_supersample" ) &&
			strcmp( cvar, "r_bloom" ) && strcmp( cvar, "r_hdr" ) && strcmp( cvar, "r_renderScale" ) ) {
			continue;
		}
		c = UI_RWA_OptionCommon( &sys_items[i], &s_graphicsoptions.extra[i] );
		if ( !c ) {
			continue;
		}
		if ( on ) {
			c->flags &= ~( QMF_GRAYED | QMF_INACTIVE );
		} else {
			c->flags |= QMF_GRAYED | QMF_INACTIVE;
		}
	}
}

static void GraphicsOptions_UpdateMenuItems( void )
{
	Sys_UpdateFboDependents();	// RWA

	if ( s_graphicsoptions.fs.curvalue == 0 )
	{
		s_graphicsoptions.colordepth.curvalue = 0;
		s_graphicsoptions.colordepth.generic.flags |= QMF_GRAYED;
	}
	else
	{
		s_graphicsoptions.colordepth.generic.flags &= ~QMF_GRAYED;
	}

	if ( s_graphicsoptions.allow_extensions.curvalue == 0 )
	{
		if ( s_graphicsoptions.texturebits.curvalue == 0 )
		{
			s_graphicsoptions.texturebits.curvalue = 1;
		}
	}

	s_graphicsoptions.apply.generic.flags |= QMF_HIDDEN|QMF_INACTIVE;

	// RWA: refresh the Video Mode row text and its click area
	// RWA: the System row shows the custom size itself. "Custom 1024x768" does not fit the VIDEO column.
	if ( s_graphicsoptions.vidmode == -1 ) {
		Com_sprintf( s_graphicsoptions.modelabel, sizeof( s_graphicsoptions.modelabel ),
			"%ix%i", s_graphicsoptions.customw, s_graphicsoptions.customh );
	} else {
		Q_strncpyz( s_graphicsoptions.modelabel,
			GraphicsOptions_ModeString( s_graphicsoptions.vidmode, s_graphicsoptions.customw, s_graphicsoptions.customh ),
			sizeof( s_graphicsoptions.modelabel ) );
	}
	if ( s_graphicsoptions.mode.generic.flags & QMF_RWA_COLALIGN ) {	// RWA: keep the column-wide click area
		s_graphicsoptions.mode.generic.right = s_graphicsoptions.mode.generic.rwaRight + 2;
	} else
	s_graphicsoptions.mode.generic.right = s_graphicsoptions.mode.generic.x +
		SMALLCHAR_WIDTH + UI_StringWidthN( s_graphicsoptions.modelabel, -1, UI_SMALLFONT );

	if ( s_ivo.mode != s_graphicsoptions.vidmode )
	{
		s_graphicsoptions.apply.generic.flags &= ~(QMF_HIDDEN|QMF_INACTIVE);
	}
	if ( s_graphicsoptions.vidmode == -1 && ( s_ivo.customw != s_graphicsoptions.customw || s_ivo.customh != s_graphicsoptions.customh ) )
	{
		s_graphicsoptions.apply.generic.flags &= ~(QMF_HIDDEN|QMF_INACTIVE);
	}
	if ( s_ivo.fullscreen != s_graphicsoptions.fs.curvalue )
	{
		s_graphicsoptions.apply.generic.flags &= ~(QMF_HIDDEN|QMF_INACTIVE);
	}
	if ( s_ivo.extensions != s_graphicsoptions.allow_extensions.curvalue )
	{
		s_graphicsoptions.apply.generic.flags &= ~(QMF_HIDDEN|QMF_INACTIVE);
	}
	if ( s_ivo.tq != s_graphicsoptions.tq.curvalue )
	{
		s_graphicsoptions.apply.generic.flags &= ~(QMF_HIDDEN|QMF_INACTIVE);
	}
	if ( s_ivo.lighting != s_graphicsoptions.lighting.curvalue )
	{
		s_graphicsoptions.apply.generic.flags &= ~(QMF_HIDDEN|QMF_INACTIVE);
	}
	if ( s_ivo.colordepth != s_graphicsoptions.colordepth.curvalue )
	{
		s_graphicsoptions.apply.generic.flags &= ~(QMF_HIDDEN|QMF_INACTIVE);
	}
	if ( s_ivo.texturebits != s_graphicsoptions.texturebits.curvalue )
	{
		s_graphicsoptions.apply.generic.flags &= ~(QMF_HIDDEN|QMF_INACTIVE);
	}
	if ( s_ivo.geometry != s_graphicsoptions.geometry.curvalue )
	{
		s_graphicsoptions.apply.generic.flags &= ~(QMF_HIDDEN|QMF_INACTIVE);
	}
	if ( s_ivo.filter != s_graphicsoptions.filter.curvalue )
	{
		s_graphicsoptions.apply.generic.flags &= ~(QMF_HIDDEN|QMF_INACTIVE);
	}
	if ( s_ivo.renderer != s_graphicsoptions.renderer.curvalue )
	{
		s_graphicsoptions.apply.generic.flags &= ~(QMF_HIDDEN|QMF_INACTIVE);
	}

	// RWA: every System page option waits for Accept, so Accept shows for any change
	if ( Sys_AnyChanged() ) {
		s_graphicsoptions.apply.generic.flags &= ~(QMF_HIDDEN|QMF_INACTIVE);
	}

	GraphicsOptions_CheckConfig();
}	

/*
=================
GraphicsOptions_ApplyChanges
=================
*/
static qboolean GraphicsOptions_VideoPending( void );	// RWA
static void GraphicsOptions_ApplyChanges( void *unused, int notification )
{
	if (notification != QM_ACTIVATED)
		return;

	// RWA: Accept: options that do not need a video restart are written here.
	// A sound-only change then just restarts the sound; other changes that need
	// no restart are done once written. Never more than one restart.
	if ( !GraphicsOptions_VideoPending() ) {
		qboolean	snd = Sys_SoundRestartNeeded();
		int			i;

		for ( i = 0; i < SYS_NUM_ITEMS; i++ ) {
			if ( Sys_OptionChanged( i ) ) {
				Sys_StoreOption( i );
			}
		}
		if ( snd ) {
			trap_Cmd_ExecuteText( EXEC_APPEND, "snd_restart\n" );
		}
		for ( i = 0; i < SYS_NUM_ITEMS; i++ ) {
			Sys_LoadOption( i );
		}
		s_graphicsoptions.sndKhz = (int)trap_Cvar_VariableValue( "s_khz" );
		return;
	}

	switch ( s_graphicsoptions.texturebits.curvalue  )
	{
	case 0:
		trap_Cvar_Reset( "r_texturebits" );
		break;
	case 1:
		trap_Cvar_SetValue( "r_texturebits", 16 );
		break;
	case 2:
		trap_Cvar_SetValue( "r_texturebits", 32 );
		break;
	}
	trap_Cvar_SetValue( "r_picmip", 3 - s_graphicsoptions.tq.curvalue );
	trap_Cvar_SetValue( "r_allowExtensions", s_graphicsoptions.allow_extensions.curvalue );
	// RWA: windowed and fullscreen use the same mode; -1 also writes the custom size
	if ( s_graphicsoptions.vidmode == -1 )
	{
		trap_Cvar_SetValue( "r_customWidth", s_graphicsoptions.customw );
		trap_Cvar_SetValue( "r_customHeight", s_graphicsoptions.customh );
	}
	trap_Cvar_SetValue( "r_mode", s_graphicsoptions.vidmode );
	trap_Cvar_SetValue( "r_modeFullscreen", s_graphicsoptions.vidmode );
	trap_Cvar_SetValue( "r_fullscreen", s_graphicsoptions.fs.curvalue );

	switch ( s_graphicsoptions.colordepth.curvalue )
	{
	case 0:
		trap_Cvar_Reset( "r_colorbits" );
		trap_Cvar_Reset( "r_depthbits" );
		trap_Cvar_Reset( "r_stencilbits" );
		break;
	case 1:
		trap_Cvar_SetValue( "r_colorbits", 16 );
		trap_Cvar_SetValue( "r_depthbits", 16 );
		trap_Cvar_SetValue( "r_stencilbits", 0 );
		break;
	case 2:
		trap_Cvar_SetValue( "r_colorbits", 32 );
		trap_Cvar_SetValue( "r_depthbits", 24 );
		break;
	}
	trap_Cvar_SetValue( "r_vertexLight", s_graphicsoptions.lighting.curvalue );

	if ( s_graphicsoptions.geometry.curvalue == 2 )
	{
		trap_Cvar_SetValue( "r_lodBias", 0 );
		trap_Cvar_SetValue( "r_subdivisions", 4 );
	}
	else if ( s_graphicsoptions.geometry.curvalue == 1 )
	{
		trap_Cvar_SetValue( "r_lodBias", 1 );
		trap_Cvar_SetValue( "r_subdivisions", 12 );
	}
	else
	{
		trap_Cvar_SetValue( "r_lodBias", 1 );
		trap_Cvar_SetValue( "r_subdivisions", 20 );
	}

	if ( s_graphicsoptions.filter.curvalue )
	{
		trap_Cvar_Set( "r_textureMode", "GL_LINEAR_MIPMAP_LINEAR" );
	}
	else
	{
		trap_Cvar_Set( "r_textureMode", "GL_LINEAR_MIPMAP_NEAREST" );
	}

	// RWA: renderer choice; cl_renderer is latched, so vid_restart swaps the
	// renderer library. The engine falls back to OpenGL if Vulkan fails to start.
	trap_Cvar_Set( "cl_renderer", s_graphicsoptions.renderer.curvalue ? "vulkan" : "opengl" );

	// RWA: every System page option is written by Accept
	{
		int i;

		for ( i = 0; i < SYS_NUM_ITEMS; i++ ) {
			if ( Sys_OptionChanged( i ) ) {
				Sys_StoreOption( i );
			}
		}
	}

	trap_Cmd_ExecuteText( EXEC_APPEND, "vid_restart\n" );
}

/*
=======================================================================

RWA: RESOLUTION MENU

Opened from the Video Mode row. Picks the pending resolution only;
Accept on the graphics page applies it (r_mode + r_modeFullscreen).

=======================================================================
*/

#define ID_VM_BACK		120
#define ID_VM_DESKTOP	121
#define ID_VM_CUSTOM	122
#define ID_VM_WIDTH		123
#define ID_VM_HEIGHT	124
#define ID_VM_43		130	// + index
#define ID_VM_169		150	// + index

#define VM_COL43_X		224
#define VM_COL169_X		416
#define VM_ROW_Y		144
#define VM_ROW_STEP		20

typedef struct
{
	menuframework_s	menu;
	menutext_s		banner;

	menutext_s		desktop;
	menutext_s		col43[ RWA_NUM_43 ];
	menutext_s		col169[ RWA_NUM_169 ];
	menutext_s		custom;
	menufield_s		width;
	menufield_s		height;

	menubitmap_s	back;

	char			names43[ RWA_NUM_43 ][ 16 ];
	char			names169[ RWA_NUM_169 ][ 16 ];
	char			lastw[ 8 ];
	char			lasth[ 8 ];
} vidmodes_t;

static vidmodes_t s_vidmodes;

/*
=================
VidModes_SetFields

Show a size in the custom fields without selecting Custom
=================
*/
static void VidModes_SetFields( int w, int h )
{
	Com_sprintf( s_vidmodes.width.field.buffer, sizeof( s_vidmodes.width.field.buffer ), "%i", w );
	Com_sprintf( s_vidmodes.height.field.buffer, sizeof( s_vidmodes.height.field.buffer ), "%i", h );
	s_vidmodes.width.field.cursor = strlen( s_vidmodes.width.field.buffer );
	s_vidmodes.height.field.cursor = strlen( s_vidmodes.height.field.buffer );
	Q_strncpyz( s_vidmodes.lastw, s_vidmodes.width.field.buffer, sizeof( s_vidmodes.lastw ) );
	Q_strncpyz( s_vidmodes.lasth, s_vidmodes.height.field.buffer, sizeof( s_vidmodes.lasth ) );
}

/*
=================
VidModes_ReadCustom

Custom fields -> pending custom size; values under the engine minimum (4) are ignored
=================
*/
static void VidModes_ReadCustom( void )
{
	int w = atoi( s_vidmodes.width.field.buffer );
	int h = atoi( s_vidmodes.height.field.buffer );

	if ( w >= 4 )
		s_graphicsoptions.customw = w;
	if ( h >= 4 )
		s_graphicsoptions.customh = h;
}

/*
=================
VidModes_SelectMode
=================
*/
static void VidModes_SelectMode( int mode )
{
	s_graphicsoptions.vidmode = mode;
	if ( mode >= 0 && mode < RWA_NUM_MODES )
		VidModes_SetFields( rwa_modeSizes[mode][0], rwa_modeSizes[mode][1] );
}

/*
=================
VidModes_Event
=================
*/
static void VidModes_Event( void *ptr, int event )
{
	int id;

	if ( event != QM_ACTIVATED )
		return;

	id = ((menucommon_s*)ptr)->id;

	if ( id >= ID_VM_43 && id < ID_VM_43 + RWA_NUM_43 ) {
		VidModes_SelectMode( rwa_modes43[ id - ID_VM_43 ] );
		return;
	}
	if ( id >= ID_VM_169 && id < ID_VM_169 + RWA_NUM_169 ) {
		VidModes_SelectMode( rwa_modes169[ id - ID_VM_169 ] );
		return;
	}

	switch ( id ) {
	case ID_VM_DESKTOP:
		s_graphicsoptions.vidmode = -2;
		break;

	case ID_VM_CUSTOM:
	case ID_VM_WIDTH:
	case ID_VM_HEIGHT:
		if ( id == ID_VM_CUSTOM || s_graphicsoptions.vidmode == -1 ) {
			VidModes_ReadCustom();
			s_graphicsoptions.vidmode = -1;
		}
		break;

	case ID_VM_BACK:
		UI_PopMenu();
		break;
	}
}

/*
=================
VidModes_Key

Typing in a custom field selects Custom
=================
*/
static sfxHandle_t VidModes_Key( int key )
{
	sfxHandle_t sound = Menu_DefaultKey( &s_vidmodes.menu, key );

	if ( strcmp( s_vidmodes.width.field.buffer, s_vidmodes.lastw ) || strcmp( s_vidmodes.height.field.buffer, s_vidmodes.lasth ) ) {
		Q_strncpyz( s_vidmodes.lastw, s_vidmodes.width.field.buffer, sizeof( s_vidmodes.lastw ) );
		Q_strncpyz( s_vidmodes.lasth, s_vidmodes.height.field.buffer, sizeof( s_vidmodes.lasth ) );
		VidModes_ReadCustom();
		s_graphicsoptions.vidmode = -1;
	}

	return sound;
}

/*
=================
VidModes_MenuDraw
=================
*/
static void VidModes_MenuDraw( void )
{
	char selected[ 48 ];
	int i;
	int mode = s_graphicsoptions.vidmode;

	// highlight the pending choice
	s_vidmodes.desktop.color = ( mode == -2 ) ? text_color_highlight : color_menu;
	s_vidmodes.custom.color = ( mode == -1 ) ? text_color_highlight : color_menu;
	for ( i = 0; i < RWA_NUM_43; i++ )
		s_vidmodes.col43[i].color = ( mode == rwa_modes43[i] ) ? text_color_highlight : color_menu;
	for ( i = 0; i < RWA_NUM_169; i++ )
		s_vidmodes.col169[i].color = ( mode == rwa_modes169[i] ) ? text_color_highlight : color_menu;

	Menu_Draw( &s_vidmodes.menu );

	UI_DrawString( 320, 76, GraphicsOptions_CurrentString(), UI_CENTER|UI_SMALLFONT, color_white );
	UI_DrawString( VM_COL43_X, VM_ROW_Y - 22, "4:3", UI_CENTER|UI_SMALLFONT, color_white );
	UI_DrawString( VM_COL169_X, VM_ROW_Y - 22, "16:9", UI_CENTER|UI_SMALLFONT, color_white );
	Com_sprintf( selected, sizeof( selected ), "Selected: %s",
		GraphicsOptions_ModeString( mode, s_graphicsoptions.customw, s_graphicsoptions.customh ) );
	UI_DrawString( 320, 392, selected, UI_CENTER|UI_SMALLFONT, text_color_normal );
}

/*
=================
VidModes_InitText
=================
*/
static void VidModes_InitText( menutext_s *t, int id, int x, int y, const char *str )
{
	t->generic.type     = MTYPE_PTEXT;
	t->generic.flags    = QMF_CENTER_JUSTIFY|QMF_PULSEIFFOCUS;
	t->generic.callback = VidModes_Event;
	t->generic.id       = id;
	t->generic.x        = x;
	t->generic.y        = y;
	t->string           = (char *)str;
	t->style            = UI_CENTER|UI_SMALLFONT;
	t->color            = color_menu;
}

/*
=================
UI_VidModes_Menu
=================
*/
static void UI_VidModes_Menu( void )
{
	int i, m;

	memset( &s_vidmodes, 0, sizeof( s_vidmodes ) );

	s_vidmodes.menu.wrapAround = qtrue;
	s_vidmodes.menu.fullscreen = qtrue;
	s_vidmodes.menu.draw       = VidModes_MenuDraw;
	s_vidmodes.menu.key        = VidModes_Key;

	s_vidmodes.banner.generic.type  = MTYPE_BTEXT;
	s_vidmodes.banner.generic.x     = 320;
	s_vidmodes.banner.generic.y     = 16;
	s_vidmodes.banner.string        = "VIDEO MODE";
	s_vidmodes.banner.color         = color_white;
	s_vidmodes.banner.style         = UI_CENTER;

	// same frame art as the graphics page

	VidModes_InitText( &s_vidmodes.desktop, ID_VM_DESKTOP, 320, 96, "Desktop" );

	for ( i = 0; i < RWA_NUM_43; i++ ) {
		m = rwa_modes43[i];
		Com_sprintf( s_vidmodes.names43[i], sizeof( s_vidmodes.names43[i] ), "%ix%i", rwa_modeSizes[m][0], rwa_modeSizes[m][1] );
		VidModes_InitText( &s_vidmodes.col43[i], ID_VM_43 + i, VM_COL43_X, VM_ROW_Y + i * VM_ROW_STEP, s_vidmodes.names43[i] );
	}
	for ( i = 0; i < RWA_NUM_169; i++ ) {
		m = rwa_modes169[i];
		Com_sprintf( s_vidmodes.names169[i], sizeof( s_vidmodes.names169[i] ), "%ix%i", rwa_modeSizes[m][0], rwa_modeSizes[m][1] );
		VidModes_InitText( &s_vidmodes.col169[i], ID_VM_169 + i, VM_COL169_X, VM_ROW_Y + i * VM_ROW_STEP, s_vidmodes.names169[i] );
	}

	VidModes_InitText( &s_vidmodes.custom, ID_VM_CUSTOM, 320, 308, "Custom" );

	s_vidmodes.width.generic.type       = MTYPE_FIELD;
	s_vidmodes.width.generic.name       = "Width:";
	s_vidmodes.width.generic.id         = ID_VM_WIDTH;
	s_vidmodes.width.generic.callback   = VidModes_Event;
	s_vidmodes.width.generic.flags      = QMF_SMALLFONT|QMF_PULSEIFFOCUS|QMF_NUMBERSONLY;
	s_vidmodes.width.generic.x          = 320;
	s_vidmodes.width.generic.y          = 334;
	s_vidmodes.width.field.widthInChars = 5;
	s_vidmodes.width.field.maxchars     = 5;

	s_vidmodes.height.generic.type       = MTYPE_FIELD;
	s_vidmodes.height.generic.name       = "Height:";
	s_vidmodes.height.generic.id         = ID_VM_HEIGHT;
	s_vidmodes.height.generic.callback   = VidModes_Event;
	s_vidmodes.height.generic.flags      = QMF_SMALLFONT|QMF_PULSEIFFOCUS|QMF_NUMBERSONLY;
	s_vidmodes.height.generic.x          = 320;
	s_vidmodes.height.generic.y          = 334 + BIGCHAR_HEIGHT + 2;
	s_vidmodes.height.field.widthInChars = 5;
	s_vidmodes.height.field.maxchars     = 5;

	s_vidmodes.back.generic.type     = MTYPE_BITMAP;
	s_vidmodes.back.generic.name     = GRAPHICSOPTIONS_BACK0;
	s_vidmodes.back.generic.flags    = QMF_LEFT_JUSTIFY|QMF_PULSEIFFOCUS;
	s_vidmodes.back.generic.callback = VidModes_Event;
	s_vidmodes.back.generic.id       = ID_VM_BACK;
	s_vidmodes.back.generic.x        = 0;
	s_vidmodes.back.generic.y        = 480-64;
	s_vidmodes.back.width            = 128;
	s_vidmodes.back.height           = 64;
	s_vidmodes.back.focuspic         = GRAPHICSOPTIONS_BACK1;

	Menu_AddItem( &s_vidmodes.menu, &s_vidmodes.banner );
	Menu_AddItem( &s_vidmodes.menu, &s_vidmodes.desktop );
	for ( i = 0; i < RWA_NUM_43; i++ )
		Menu_AddItem( &s_vidmodes.menu, &s_vidmodes.col43[i] );
	for ( i = 0; i < RWA_NUM_169; i++ )
		Menu_AddItem( &s_vidmodes.menu, &s_vidmodes.col169[i] );
	Menu_AddItem( &s_vidmodes.menu, &s_vidmodes.custom );
	Menu_AddItem( &s_vidmodes.menu, &s_vidmodes.width );
	Menu_AddItem( &s_vidmodes.menu, &s_vidmodes.height );
	Menu_AddItem( &s_vidmodes.menu, &s_vidmodes.back );

	// fields after Menu_AddItem (MenuField_Init clears them)
	VidModes_SetFields( s_graphicsoptions.customw, s_graphicsoptions.customh );

	UI_PushMenu( &s_vidmodes.menu );
}


/*
=================
GraphicsOptions_Event
=================
*/
static void GraphicsOptions_SetMenuItems( void );	// RWA: RESET button
static void GraphicsOptions_CheckConfig( void );	// RWA: RESET button
static void GraphicsOptions_UpdateMenuItems( void );	// RWA: RESET button

/*
=================
GraphicsOptions_ResetDefaults

RWA: RESET restores only the System page's own settings to their defaults:
the video cvars the page edits and every sys_items cvar. Video changes that
need a vid_restart stay pending, as when changed by hand, so Apply appears.
=================
*/
static void GraphicsOptions_DiscardPending( void );	// RWA

static void GraphicsOptions_ResetDefaults( void )
{
	static const char *videoCvars[] = {
		"r_mode", "r_modeFullscreen", "r_customWidth", "r_customHeight",
		"r_fullscreen", "r_allowExtensions", "r_picmip", "r_texturebits",
		"r_colorbits", "r_depthbits", "r_stencilbits", "r_vertexLight",
		"r_lodBias", "r_subdivisions", "r_textureMode", "cl_renderer"
	};
	int			i;
	qboolean	snd = qfalse;
	char		before[MAX_CVAR_VALUE_STRING];

	for ( i = 0; i < (int)ARRAY_LEN( videoCvars ); i++ ) {
		trap_Cvar_Reset( videoCvars[i] );
	}

	for ( i = 0; i < SYS_NUM_ITEMS; i++ ) {
		if ( sys_items[i].type == PT_SECTION || !sys_items[i].cvar ) {
			continue;
		}
		if ( sys_items[i].flags & PF_SNDRESTART ) {
			trap_Cvar_VariableStringBuffer( sys_items[i].cvar, before, sizeof( before ) );
		}
		trap_Cvar_Reset( sys_items[i].cvar );
		if ( Sys_IsAniso( &sys_items[i] ) ) {
			trap_Cvar_Reset( "r_ext_texture_filter_anisotropic" );
		}
		if ( sys_items[i].flags & PF_SNDRESTART ) {
			if ( strcmp( before, UI_Cvar_VariableString( sys_items[i].cvar ) ) ) {
				snd = qtrue;
			}
		}
	}

	// video widgets read the cvars back; the change stays pending until Apply
	GraphicsOptions_SetMenuItems();

	// Latched video cvars keep their current value until vid_restart, so the
	// widgets would still show the old values. Show the defaults as pending.
	s_graphicsoptions.vidmode = -2;			// r_mode / r_modeFullscreen default
	s_graphicsoptions.customw = 1920;
	s_graphicsoptions.customh = 1080;
	s_graphicsoptions.fs.curvalue = 1;
	s_graphicsoptions.allow_extensions.curvalue = 1;
	s_graphicsoptions.tq.curvalue = 3;		// r_picmip 0
	s_graphicsoptions.texturebits.curvalue = 2;	// 32 bit
	s_graphicsoptions.colordepth.curvalue = 2;	// 32 bit
	s_graphicsoptions.lighting.curvalue = 0;
	s_graphicsoptions.geometry.curvalue = 2;	// High (r_lodBias -2)
	s_graphicsoptions.filter.curvalue = 1;
	s_graphicsoptions.renderer.curvalue = 0;
	for ( i = 0; i < SYS_NUM_ITEMS; i++ ) {
		if ( !( sys_items[i].flags & PF_APPLY ) || !sys_items[i].cvar ) {
			continue;
		}
		if ( !Q_stricmp( sys_items[i].cvar, "r_swapInterval" ) ) {
			s_graphicsoptions.extra[i].radio.curvalue = 0;
		} else if ( !Q_stricmp( sys_items[i].cvar, "r_mapOverBrightBits" ) ) {
			s_graphicsoptions.extra[i].list.curvalue = 2;
		}
	}
	GraphicsOptions_CheckConfig();
	GraphicsOptions_UpdateMenuItems();
	for ( i = 0; i < SYS_NUM_ITEMS; i++ ) {
		int	loaded = s_graphicsoptions.extra[i].loaded;
		char	saved[sizeof( s_graphicsoptions.saved[i] )];

		Q_strncpyz( saved, s_graphicsoptions.saved[i], sizeof( saved ) );
		Sys_LoadOption( i );
		// keep the values from when the page opened, so Accept shows if it changed
		s_graphicsoptions.extra[i].loaded = loaded;
		Q_strncpyz( s_graphicsoptions.saved[i], saved, sizeof( s_graphicsoptions.saved[i] ) );
	}
	// RWA: RESET only changes the widgets. Put the cvars back as they were when
	// the page opened; Accept writes the defaults, Back discards them.
	GraphicsOptions_DiscardPending();
	(void)snd;
}

/*
=================
GraphicsOptions_VideoPending

RWA: a video setting differs from what the game is running (needs vid_restart)
=================
*/
static qboolean GraphicsOptions_VideoPending( void ) {
	int	i;

	if ( s_ivo.mode != s_graphicsoptions.vidmode ) return qtrue;
	if ( s_graphicsoptions.vidmode == -1 && ( s_ivo.customw != s_graphicsoptions.customw || s_ivo.customh != s_graphicsoptions.customh ) ) return qtrue;
	if ( s_ivo.fullscreen != s_graphicsoptions.fs.curvalue ) return qtrue;
	if ( s_ivo.extensions != s_graphicsoptions.allow_extensions.curvalue ) return qtrue;
	if ( s_ivo.tq != s_graphicsoptions.tq.curvalue ) return qtrue;
	if ( s_ivo.lighting != s_graphicsoptions.lighting.curvalue ) return qtrue;
	if ( s_ivo.colordepth != s_graphicsoptions.colordepth.curvalue ) return qtrue;
	if ( s_ivo.texturebits != s_graphicsoptions.texturebits.curvalue ) return qtrue;
	if ( s_ivo.geometry != s_graphicsoptions.geometry.curvalue ) return qtrue;
	if ( s_ivo.filter != s_graphicsoptions.filter.curvalue ) return qtrue;
	if ( s_ivo.renderer != s_graphicsoptions.renderer.curvalue ) return qtrue;
	return Sys_VideoRestartNeeded();
}

/*
=================
GraphicsOptions_DiscardPending

RWA: Back, Escape, right mouse or controller B leave the System page without
applying anything. Edits are only kept in the widgets, but RESET resets the
cvars, so put back every cvar the page can change as it was when the page opened.
=================
*/
static const char *sys_videoCvars[] = {
	"r_mode", "r_modeFullscreen", "r_customWidth", "r_customHeight",
	"r_fullscreen", "r_allowExtensions", "r_picmip", "r_texturebits",
	"r_colorbits", "r_depthbits", "r_stencilbits", "r_vertexLight",
	"r_lodBias", "r_subdivisions", "r_textureMode", "cl_renderer"
};
static char sys_savedVideo[ARRAY_LEN( sys_videoCvars )][MAX_CVAR_VALUE_STRING];

static void GraphicsOptions_SaveCvars( void ) {
	int i;

	for ( i = 0; i < (int)ARRAY_LEN( sys_videoCvars ); i++ ) {
		trap_Cvar_VariableStringBuffer( sys_videoCvars[i], sys_savedVideo[i], sizeof( sys_savedVideo[i] ) );
	}
	trap_Cvar_VariableStringBuffer( "r_ext_texture_filter_anisotropic", s_graphicsoptions.savedAnisoOn, sizeof( s_graphicsoptions.savedAnisoOn ) );
}

static void GraphicsOptions_DiscardPending( void ) {
	int i;

	for ( i = 0; i < (int)ARRAY_LEN( sys_videoCvars ); i++ ) {
		trap_Cvar_Set( sys_videoCvars[i], sys_savedVideo[i] );
	}
	trap_Cvar_Set( "r_ext_texture_filter_anisotropic", s_graphicsoptions.savedAnisoOn );
	for ( i = 0; i < SYS_NUM_ITEMS; i++ ) {
		if ( sys_items[i].type != PT_SECTION && sys_items[i].cvar ) {
			trap_Cvar_Set( sys_items[i].cvar, s_graphicsoptions.saved[i] );
		}
	}
}

static void GraphicsOptions_Event( void* ptr, int event ) {
	InitialVideoOptions_s *ivo;
	int		i;	// RWA

	// RWA: System page options only change their widgets; Accept writes them
	i = ((menucommon_s*)ptr)->id - ID_SYS_BASE;
	if ( i >= 0 && i < SYS_NUM_ITEMS ) {
		return;
	}

	if( event != QM_ACTIVATED ) {
	 	return;
	}

	switch( ((menucommon_s*)ptr)->id ) {
	case ID_MODE:
		UI_VidModes_Menu();	// RWA
		break;

	case ID_LIST:
		ivo = &s_ivo_templates[s_graphicsoptions.list.curvalue];

		s_graphicsoptions.vidmode              = ivo->mode;	// RWA: templates keep their r_mode numbers
		s_graphicsoptions.tq.curvalue          = ivo->tq;
		s_graphicsoptions.lighting.curvalue    = ivo->lighting;
		s_graphicsoptions.colordepth.curvalue  = ivo->colordepth;
		s_graphicsoptions.texturebits.curvalue = ivo->texturebits;
		s_graphicsoptions.geometry.curvalue    = ivo->geometry;
		s_graphicsoptions.filter.curvalue      = ivo->filter;
		s_graphicsoptions.fs.curvalue          = ivo->fullscreen;
		break;

	case ID_DRIVERINFO:
		UI_DriverInfo_Menu();
		break;

	case ID_BACK2:
		GraphicsOptions_DiscardPending();	// RWA: Back leaves without applying anything
		UI_PopMenu();
		break;

	// RWA: RESET button
	case ID_SYS_RESET:
		GraphicsOptions_ResetDefaults();
		break;

	case ID_GRAPHICS:
		break;

	case ID_DISPLAY:
		UI_PopMenu();
		UI_DisplayOptionsMenu();
		break;

	case ID_SOUND:
		UI_PopMenu();
		UI_SoundOptionsMenu();
		break;

	case ID_NETWORK:
		UI_PopMenu();
		UI_NetworkOptionsMenu();
		break;
	}
}


/*
================
GraphicsOptions_TQEvent
================
*/
static void GraphicsOptions_TQEvent( void *ptr, int event ) {
	if( event != QM_ACTIVATED ) {
	 	return;
	}
	s_graphicsoptions.tq.curvalue = (int)(s_graphicsoptions.tq.curvalue + 0.5);
}


/*
================
GraphicsOptions_AlignColumns

RWA: System page columns. Each label starts at the left edge of its column
header (colX + 4). Each option ends at the column's right inner edge, a few
units inside the panel border. Called after Menu_AddItem, which sets the
default bounds.
=================
*/
#define SYS_RIGHT_MARGIN	10	// RWA: gap between an option and the column border
#define SYS_LABEL_GAP		12	// RWA: gap between the longest label and a slider bar
#define SYS_SLIDER_MAX		64	// RWA: short sliders, grouped on the right like the mockup
#define SYS_SLIDER_MIN		32	// RWA: shortest usable bar (thumb travel)
#define SYS_VALUE_GAP		4	// RWA: gap between a slider bar and its value

static void GraphicsOptions_ColAlign( menucommon_s *c, int slot ) {
	c->flags |= QMF_RWA_COLALIGN | QMF_RWA_COMPACT;
	c->rwaLabelX = (int)( s_graphicsoptions.colX[slot] + 4 );
	c->rwaRight = (int)( s_graphicsoptions.colX[slot] + s_graphicsoptions.colW[slot] - 3 - SYS_RIGHT_MARGIN );
	c->left = c->rwaLabelX - 2;
	c->right = c->rwaRight + 2;
}

static int GraphicsOptions_SliderBarWidth( const menuslider_s *sl ) {
	return sl->width > 0 ? sl->width : 96;
}

// RWA: longest label in each column, so every slider starts after it with a gap
static int GraphicsOptions_MaxLabelWidth( int slot ) {
	int			i, w, maxw = 0;
	for ( i = 0; i < SYS_NUM_ROWS; i++ ) {
		menucommon_s *c;

		if ( sys_layout[i].stock < 0 || sys_layout[i].column != slot ) {
			continue;
		}
		c = GraphicsOptions_StockControl( sys_layout[i].stock );
		if ( c && c->name ) {
			w = UI_StringWidthN( c->name, -1, UI_SMALLFONT );
			if ( w > maxw ) {
				maxw = w;
			}
		}
	}
	for ( i = 0; i < SYS_NUM_ITEMS; i++ ) {
		if ( sys_items[i].column != slot || sys_items[i].type == PT_SECTION ) {
			continue;
		}
		w = UI_StringWidthN( sys_items[i].label, -1, UI_SMALLFONT );
		if ( w > maxw ) {
			maxw = w;
		}
	}
	return maxw;
}

// RWA: short bar that ends before the value area and starts after the longest label
static int GraphicsOptions_FitSlider( menucommon_s *c, int slot, int numw ) {
	int	barEnd, avail, barw;

	barEnd = c->rwaRight - SYS_VALUE_GAP - numw;
	avail = barEnd - ( c->rwaLabelX + GraphicsOptions_MaxLabelWidth( slot ) + SYS_LABEL_GAP );
	barw = avail < SYS_SLIDER_MAX ? avail : SYS_SLIDER_MAX;
	if ( barw < SYS_SLIDER_MIN ) {
		barw = SYS_SLIDER_MIN;
	}
	return barw;
}

static void GraphicsOptions_AlignColumns( void ) {
	menucommon_s	*c;
	rwaOptionWidget_t	*w;
	int				i, slot, barw, numw;

	for ( i = 0; i < 11; i++ ) {
		GraphicsOptions_ColAlign( GraphicsOptions_StockControl( i ), GraphicsOptions_StockColumn( i ) );
	}
	// RWA: Texture Detail has no number, so its bar ends where the numbered bars end
	numw = UI_StringWidthN( "0.00", -1, UI_SMALLFONT );
	barw = GraphicsOptions_FitSlider( &s_graphicsoptions.tq.generic, GraphicsOptions_StockColumn( SC_TQ ), numw );
	s_graphicsoptions.tq.width = barw;
	s_graphicsoptions.tq.generic.x = s_graphicsoptions.tq.generic.rwaRight - SYS_VALUE_GAP - numw
		- barw - SMALLCHAR_WIDTH;

	for ( i = 0; i < SYS_NUM_ITEMS; i++ ) {
		c = UI_RWA_OptionCommon( &sys_items[i], &s_graphicsoptions.extra[i] );
		if ( !c ) {
			continue;
		}
		slot = sys_items[i].column;
		GraphicsOptions_ColAlign( c, slot );
		w = &s_graphicsoptions.extra[i];
		switch ( sys_items[i].type ) {
		case PT_RADIO:
			// RWA: the "off" text ends at the right edge; "on" keeps the same box position
			c->x = c->rwaRight - SMALLCHAR_WIDTH - 16 - UI_StringWidthN( "off", -1, UI_SMALLFONT );
			break;
		case PT_SLIDER:
			numw = UI_StringWidthN( "0.00", -1, UI_SMALLFONT );
			if ( UI_StringWidthN( "100", -1, UI_SMALLFONT ) > numw ) {
				numw = UI_StringWidthN( "100", -1, UI_SMALLFONT );
			}
			barw = GraphicsOptions_FitSlider( c, slot, numw );
			w->slider.width = barw;
			c->x = c->rwaRight - SYS_VALUE_GAP - numw - barw - SMALLCHAR_WIDTH;
			w->x = c->x;
			break;
		default:
			break;
		}
	}

	// RWA: all columns use the same slider width and distance from the right edge
	barw = s_graphicsoptions.tq.width;
	for ( i = 0; i < SYS_NUM_ITEMS; i++ ) {
		if ( sys_items[i].type == PT_SLIDER && s_graphicsoptions.extra[i].slider.width < barw ) {
			barw = s_graphicsoptions.extra[i].slider.width;
		}
	}
	s_graphicsoptions.tq.generic.x += s_graphicsoptions.tq.width - barw;
	s_graphicsoptions.tq.width = barw;
	for ( i = 0; i < SYS_NUM_ITEMS; i++ ) {
		if ( sys_items[i].type == PT_SLIDER ) {
			w = &s_graphicsoptions.extra[i];
			w->slider.generic.x += w->slider.width - barw;
			w->x = w->slider.generic.x;
			w->slider.width = barw;
		}
	}
}

/*
================
GraphicsOptions_MenuDraw
================
*/
void GraphicsOptions_MenuDraw (void)
{
//APSFIX - rework this
	int		i, slot, y;	// RWA
	float	x, w;			// RWA

	GraphicsOptions_UpdateMenuItems();

	// RWA: banner, column panels and section headers
	UI_RWA_DrawBanner( "SYSTEM" );
	// RWA: one outer frame around the three columns, as in the approved mockup
	UI_RWA_DrawPanel( s_graphicsoptions.colX[0], SYS_TOP - 6,
		s_graphicsoptions.colX[2] + s_graphicsoptions.colW[2] - 3 - s_graphicsoptions.colX[0], SYS_PANEL_BOTTOM - SYS_TOP + 6 );
	UI_RWA_DrawSettingsSection( s_graphicsoptions.colX[0] + 4, SYS_TOP, s_graphicsoptions.colW[0] - 12, "VIDEO" );
	for ( i = 0; i < SYS_NUM_ITEMS; i++ ) {
		if ( sys_items[i].type == PT_SECTION ) {
			UI_RWA_DrawSettingsSection( s_graphicsoptions.colX[sys_items[i].column] + 4, s_graphicsoptions.extra[i].y,
				s_graphicsoptions.colW[sys_items[i].column] - 12, sys_items[i].label );
		}
	}

	// RWA: driver info box (scrolls with the mouse wheel over it, or PgUp / PgDn)
	x = s_graphicsoptions.colX[0];
	w = s_graphicsoptions.colX[2] + s_graphicsoptions.colW[2] - 3 - x;
	UI_RWA_DrawPanel( x, SYS_INFO_TOP, w, SYS_INFO_LINES * SMALLCHAR_HEIGHT + 8 );
	UI_DrawString( x + 6, SYS_INFO_TOP + 4, "DRIVER INFO", UI_LEFT|UI_SMALLFONT, rwa_headerColor );
	for ( i = 0; i < SYS_INFO_LINES; i++ ) {
		if ( s_graphicsoptions.infoScroll + i >= s_graphicsoptions.numInfo ) {
			break;
		}
		y = SYS_INFO_TOP + 4 + i * SMALLCHAR_HEIGHT;
		UI_DrawString( x + 6 + 13 * SMALLCHAR_WIDTH, y, s_graphicsoptions.info[s_graphicsoptions.infoScroll + i], UI_LEFT|UI_SMALLFONT, text_color_normal );
	}
	if ( s_graphicsoptions.numInfo > SYS_INFO_LINES ) {
		float	bar, frac;

		bar = SYS_INFO_LINES * SMALLCHAR_HEIGHT;
		frac = (float)s_graphicsoptions.infoScroll / ( s_graphicsoptions.numInfo - SYS_INFO_LINES );
		UI_FillRect( x + w - 8, SYS_INFO_TOP + 4, 3, bar, rwa_panelFill );
		UI_FillRect( x + w - 8, SYS_INFO_TOP + 4 + frac * bar * 0.75f, 3, bar * 0.25f, rwa_panelEdge );
	}

	// RWA: alternating scoreboard-style row shading, under the highlight
	{
		int	stripe[3] = { 0, 0, 0 };
		int	j;
		for ( j = 0; j < SYS_NUM_ROWS; j++ ) {
			const sysRow_t	*row = &sys_layout[j];
			menucommon_s	*c;
			int				col = row->column;

			if ( row->stock >= 0 ) {
				c = GraphicsOptions_StockControl( row->stock );
			} else if ( sys_items[row->sys].type == PT_SECTION ) {
				continue;
			} else {
				c = UI_RWA_OptionCommon( &sys_items[row->sys], &s_graphicsoptions.extra[row->sys] );
			}
			if ( c && ( stripe[col] & 1 ) ) {
				UI_RWA_DrawRowShade( s_graphicsoptions.colX[col] + 2, c->y - 1, s_graphicsoptions.colW[col] - 7, SYS_ROW );
			}
			stripe[col]++;
		}
	}

	Menu_Draw( &s_graphicsoptions.menu );


	// RWA: slider values
	for ( i = 0; i < SYS_NUM_ITEMS; i++ ) {
		UI_RWA_OptionDrawValue( &sys_items[i], &s_graphicsoptions.extra[i] );
	}
}

/*
=================
GraphicsOptions_InfoScroll

RWA: scroll the driver info box
=================
*/
static void GraphicsOptions_InfoScroll( int delta ) {
	int		maxScroll;

	maxScroll = s_graphicsoptions.numInfo - SYS_INFO_LINES;
	if ( maxScroll < 0 ) {
		maxScroll = 0;
	}
	s_graphicsoptions.infoScroll += delta;
	if ( s_graphicsoptions.infoScroll > maxScroll ) {
		s_graphicsoptions.infoScroll = maxScroll;
	}
	if ( s_graphicsoptions.infoScroll < 0 ) {
		s_graphicsoptions.infoScroll = 0;
	}
}

/*
=================
GraphicsOptions_Key

RWA: wheel over the driver info box, or PgUp / PgDn, scrolls it
=================
*/
static sfxHandle_t GraphicsOptions_Key( int key ) {
	qboolean	overInfo;

	overInfo = ( uis.cursory >= SYS_INFO_TOP && uis.cursory <= SYS_INFO_TOP + SYS_INFO_LINES * SMALLCHAR_HEIGHT + 8 );
	if ( ( key == K_MWHEELUP && overInfo ) || key == K_PGUP || key == K_KP_PGUP ) {
		GraphicsOptions_InfoScroll( key == K_MWHEELUP ? -1 : -SYS_INFO_LINES );
		return 0;
	}
	if ( ( key == K_MWHEELDOWN && overInfo ) || key == K_PGDN || key == K_KP_PGDN ) {
		GraphicsOptions_InfoScroll( key == K_MWHEELDOWN ? 1 : SYS_INFO_LINES );
		return 0;
	}
	// RWA: Escape, right mouse or controller B leaves the page and discards pending changes
	if ( key == K_ESCAPE || key == K_MOUSE2 || key == K_PAD0_B || key == K_PAD0_START ) {
		GraphicsOptions_DiscardPending();
	}
	return Menu_DefaultKey( &s_graphicsoptions.menu, key );
}

/*
=================
GraphicsOptions_BuildInfo

RWA: driver info lines for the box: vendor, renderer, version, pixel format,
then the extensions wrapped to the box width
=================
*/
static void GraphicsOptions_BuildInfo( int cols ) {
	char	*out, *end, *line;
	const char	*s;
	char	word[256];
	int		len, n;

	out = s_graphicsoptions.infoBuf;
	end = out + sizeof( s_graphicsoptions.infoBuf ) - 1;
	s_graphicsoptions.numInfo = 0;
	if ( cols < 20 ) {
		cols = 20;
	}

	s = va( "VENDOR: %s", uis.glconfig.vendor_string );
	Q_strncpyz( out, s, end - out );
	s_graphicsoptions.info[s_graphicsoptions.numInfo++] = out;
	out += strlen( out ) + 1;
	s = va( "RENDERER: %s", uis.glconfig.renderer_string );
	Q_strncpyz( out, s, end - out );
	s_graphicsoptions.info[s_graphicsoptions.numInfo++] = out;
	out += strlen( out ) + 1;
	s = va( "VERSION: %s", uis.glconfig.version_string );
	Q_strncpyz( out, s, end - out );
	s_graphicsoptions.info[s_graphicsoptions.numInfo++] = out;
	out += strlen( out ) + 1;
	s = va( "PIXELFORMAT: color(%d-bits) Z(%d-bit) stencil(%d-bits)", uis.glconfig.colorBits, uis.glconfig.depthBits, uis.glconfig.stencilBits );
	Q_strncpyz( out, s, end - out );
	s_graphicsoptions.info[s_graphicsoptions.numInfo++] = out;
	out += strlen( out ) + 1;
	// clip the fixed lines to the box width
	for ( n = 0; n < s_graphicsoptions.numInfo; n++ ) {
		if ( strlen( s_graphicsoptions.info[n] ) > cols ) {
			s_graphicsoptions.info[n][cols] = 0;
		}
	}

	// extensions, as many per line as fit
	s = uis.glconfig.extensions_string;
	line = NULL;
	while ( *s && out < end - 64 && s_graphicsoptions.numInfo < ARRAY_LEN( s_graphicsoptions.info ) ) {
		while ( *s == ' ' ) {
			s++;
		}
		n = 0;
		while ( *s && *s != ' ' && n < sizeof( word ) - 1 ) {
			word[n++] = *s++;
		}
		word[n] = 0;
		if ( !n ) {
			break;
		}
		if ( line && strlen( line ) + 1 + n <= cols ) {
			len = strlen( line );
			line[len] = ' ';
			Q_strncpyz( line + len + 1, word, end - ( line + len + 1 ) );
			out = line + strlen( line ) + 1;
		} else {
			line = out;
			Q_strncpyz( line, word, end - line );
			s_graphicsoptions.info[s_graphicsoptions.numInfo++] = line;
			out = line + strlen( line ) + 1;
		}
	}
}

/*
=================
GraphicsOptions_SetMenuItems
=================
*/
static void GraphicsOptions_SetMenuItems( void )
{
	// RWA: video settings: mode names
	char modeFS[ 16 ];

	s_graphicsoptions.fs.curvalue = trap_Cvar_VariableValue("r_fullscreen");

	// RWA: the mode the engine will actually use: r_modeFullscreen when
	// fullscreen and set, otherwise r_mode (no more forcing desktop/custom to 640x480)
	trap_Cvar_VariableStringBuffer( "r_modeFullscreen", modeFS, sizeof( modeFS ) );
	if ( s_graphicsoptions.fs.curvalue && modeFS[0] )
		s_graphicsoptions.vidmode = atoi( modeFS );
	else
		s_graphicsoptions.vidmode = (int)trap_Cvar_VariableValue( "r_mode" );
	// RWA: cast the mode count to int. ARRAY_LEN is unsigned, so -1 and -2
	// compared as unsigned and were treated as invalid, showing 640x480.
	if ( s_graphicsoptions.vidmode < -2 || s_graphicsoptions.vidmode >= (int)RWA_NUM_MODES )
		s_graphicsoptions.vidmode = 3;	// the engine falls back to mode 3 for invalid values

	s_graphicsoptions.customw = (int)trap_Cvar_VariableValue( "r_customWidth" );
	s_graphicsoptions.customh = (int)trap_Cvar_VariableValue( "r_customHeight" );
	if ( s_graphicsoptions.customw < 4 )
		s_graphicsoptions.customw = 4;
	if ( s_graphicsoptions.customh < 4 )
		s_graphicsoptions.customh = 4;
	s_graphicsoptions.allow_extensions.curvalue = trap_Cvar_VariableValue("r_allowExtensions");
	s_graphicsoptions.tq.curvalue = 3-trap_Cvar_VariableValue( "r_picmip");
	if ( s_graphicsoptions.tq.curvalue < 0 )
	{
		s_graphicsoptions.tq.curvalue = 0;
	}
	else if ( s_graphicsoptions.tq.curvalue > 3 )
	{
		s_graphicsoptions.tq.curvalue = 3;
	}

	s_graphicsoptions.lighting.curvalue = trap_Cvar_VariableValue( "r_vertexLight" ) != 0;
	switch ( ( int ) trap_Cvar_VariableValue( "r_texturebits" ) )
	{
	default:
	case 0:
		s_graphicsoptions.texturebits.curvalue = 0;
		break;
	case 16:
		s_graphicsoptions.texturebits.curvalue = 1;
		break;
	case 32:
		s_graphicsoptions.texturebits.curvalue = 2;
		break;
	}

	if ( !Q_stricmp( UI_Cvar_VariableString( "r_textureMode" ), "GL_LINEAR_MIPMAP_NEAREST" ) )
	{
		s_graphicsoptions.filter.curvalue = 0;
	}
	else
	{
		s_graphicsoptions.filter.curvalue = 1;
	}

	if ( trap_Cvar_VariableValue( "r_lodBias" ) > 0 )
	{
		if ( trap_Cvar_VariableValue( "r_subdivisions" ) >= 20 )
		{
			s_graphicsoptions.geometry.curvalue = 0;
		}
		else
		{
			s_graphicsoptions.geometry.curvalue = 1;
		}
	}
	else
	{
		s_graphicsoptions.geometry.curvalue = 2;
	}

	switch ( ( int ) trap_Cvar_VariableValue( "r_colorbits" ) )
	{
	default:
	case 0:
		s_graphicsoptions.colordepth.curvalue = 0;
		break;
	case 16:
		s_graphicsoptions.colordepth.curvalue = 1;
		break;
	case 32:
		s_graphicsoptions.colordepth.curvalue = 2;
		break;
	}

	if ( s_graphicsoptions.fs.curvalue == 0 )
	{
		s_graphicsoptions.colordepth.curvalue = 0;
	}

	// RWA: anything other than "vulkan" is shown as OpenGL
	if ( !Q_stricmp( UI_Cvar_VariableString( "cl_renderer" ), "vulkan" ) )
	{
		s_graphicsoptions.renderer.curvalue = 1;
	}
	else
	{
		s_graphicsoptions.renderer.curvalue = 0;
	}
}

/*
================
GraphicsOptions_MenuInit
================
*/
void GraphicsOptions_MenuInit( void )
{

	static const char *tq_names[] =
	{
		"Default",
		"16 bit",
		"32 bit",
		NULL
	};

	static const char *s_graphics_options_names[] =
	{
		"High Quality",
		"Normal",
		"Fast",
		"Fastest",
		"Custom",
		0
	};

	static const char *lighting_names[] =
	{
		"Lightmap",
		"Vertex",
		0
	};

	static const char *colordepth_names[] =
	{
		"Default",
		"16 bit",
		"32 bit",
		0
	};

	static const char *filter_names[] =
	{
		"Bilinear",
		"Trilinear",
		NULL
	};
	static const char *quality_names[] =
	{
		"Low",
		"Medium",
		"High",
		NULL
	};
	static const char *enabled_names[] =
	{
		"Off",
		"On",
		NULL
	};
	// RWA: renderer libraries (OpenGL 1.1 and Vulkan; OpenGL2 was removed)
	static const char *renderer_names[] =
	{
		"OpenGL",
		"Vulkan",
		NULL
	};

	int y;

	// zero set all our globals
	memset( &s_graphicsoptions, 0 ,sizeof(graphicsoptions_t) );

	GraphicsOptions_Cache();

	s_graphicsoptions.menu.wrapAround = qtrue;
	s_graphicsoptions.menu.fullscreen = qtrue;
	s_graphicsoptions.menu.draw       = GraphicsOptions_MenuDraw;
	s_graphicsoptions.menu.key        = GraphicsOptions_Key;	// RWA: driver info scrolling

	s_graphicsoptions.banner.generic.type  = MTYPE_BTEXT;
	s_graphicsoptions.banner.generic.x	   = 320;
	s_graphicsoptions.banner.generic.y	   = 16;
	s_graphicsoptions.banner.string  	   = "SYSTEM SETUP";
	s_graphicsoptions.banner.color         = color_white;
	s_graphicsoptions.banner.style         = UI_CENTER;

	s_graphicsoptions.graphics.generic.type		= MTYPE_PTEXT;
	s_graphicsoptions.graphics.generic.flags	= QMF_RIGHT_JUSTIFY;
	s_graphicsoptions.graphics.generic.id		= ID_GRAPHICS;
	s_graphicsoptions.graphics.generic.callback	= GraphicsOptions_Event;
	s_graphicsoptions.graphics.generic.x		= 216;
	s_graphicsoptions.graphics.generic.y		= 240 - 2 * PROP_HEIGHT;
	s_graphicsoptions.graphics.string			= "GRAPHICS";
	s_graphicsoptions.graphics.style			= UI_RIGHT;
	// RWA: RWA menu theme color
	s_graphicsoptions.graphics.color			= color_menu;

	s_graphicsoptions.display.generic.type		= MTYPE_PTEXT;
	s_graphicsoptions.display.generic.flags		= QMF_RIGHT_JUSTIFY|QMF_PULSEIFFOCUS;
	s_graphicsoptions.display.generic.id		= ID_DISPLAY;
	s_graphicsoptions.display.generic.callback	= GraphicsOptions_Event;
	s_graphicsoptions.display.generic.x			= 216;
	s_graphicsoptions.display.generic.y			= 240 - PROP_HEIGHT;
	s_graphicsoptions.display.string			= "DISPLAY";
	s_graphicsoptions.display.style				= UI_RIGHT;
	// RWA: RWA menu theme color
	s_graphicsoptions.display.color				= color_menu;

	s_graphicsoptions.sound.generic.type		= MTYPE_PTEXT;
	s_graphicsoptions.sound.generic.flags		= QMF_RIGHT_JUSTIFY|QMF_PULSEIFFOCUS;
	s_graphicsoptions.sound.generic.id			= ID_SOUND;
	s_graphicsoptions.sound.generic.callback	= GraphicsOptions_Event;
	s_graphicsoptions.sound.generic.x			= 216;
	s_graphicsoptions.sound.generic.y			= 240;
	s_graphicsoptions.sound.string				= "SOUND";
	s_graphicsoptions.sound.style				= UI_RIGHT;
	// RWA: RWA menu theme color
	s_graphicsoptions.sound.color				= color_menu;

	s_graphicsoptions.network.generic.type		= MTYPE_PTEXT;
	s_graphicsoptions.network.generic.flags		= QMF_RIGHT_JUSTIFY|QMF_PULSEIFFOCUS;
	s_graphicsoptions.network.generic.id		= ID_NETWORK;
	s_graphicsoptions.network.generic.callback	= GraphicsOptions_Event;
	s_graphicsoptions.network.generic.x			= 216;
	s_graphicsoptions.network.generic.y			= 240 + PROP_HEIGHT;
	s_graphicsoptions.network.string			= "NETWORK";
	s_graphicsoptions.network.style				= UI_RIGHT;
	s_graphicsoptions.network.color				= color_menu;

	y = 240 - 8 * (BIGCHAR_HEIGHT + 2);	// RWA: two rows higher for Renderer and Current
	s_graphicsoptions.list.generic.type     = MTYPE_SPINCONTROL;
	s_graphicsoptions.list.generic.name     = "Graphics Settings";	// RWA: no colon (System page style)
	s_graphicsoptions.list.generic.flags    = QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_graphicsoptions.list.generic.x        = 400;
	s_graphicsoptions.list.generic.y        = y;
	s_graphicsoptions.list.generic.callback = GraphicsOptions_Event;
	s_graphicsoptions.list.generic.id       = ID_LIST;
	s_graphicsoptions.list.itemnames        = s_graphics_options_names;
	y += 2 * ( BIGCHAR_HEIGHT + 2 );

	// RWA: references/modifies "cl_renderer"
	s_graphicsoptions.renderer.generic.type  = MTYPE_SPINCONTROL;
	s_graphicsoptions.renderer.generic.name  = "Renderer";	// RWA: no colon (System page style)
	s_graphicsoptions.renderer.generic.flags = QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_graphicsoptions.renderer.generic.x     = 400;
	s_graphicsoptions.renderer.generic.y     = y;
	s_graphicsoptions.renderer.itemnames     = renderer_names;
	y += BIGCHAR_HEIGHT+2;

	// references/modifies "r_allowExtensions"
	s_graphicsoptions.allow_extensions.generic.type     = MTYPE_SPINCONTROL;
	s_graphicsoptions.allow_extensions.generic.name	    = "GL Extensions";	// RWA: no colon (System page style)
	s_graphicsoptions.allow_extensions.generic.flags	= QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_graphicsoptions.allow_extensions.generic.x	    = 400;
	s_graphicsoptions.allow_extensions.generic.y	    = y;
	s_graphicsoptions.allow_extensions.itemnames        = enabled_names;
	y += BIGCHAR_HEIGHT+2;

	// references/modifies "r_mode"
	// RWA: shows the pending resolution, clicking opens the resolution menu
	s_graphicsoptions.modelabel[0]          = '\0';
	s_graphicsoptions.modeitems[0]          = s_graphicsoptions.modelabel;
	s_graphicsoptions.modeitems[1]          = NULL;
	s_graphicsoptions.mode.generic.type     = MTYPE_SPINCONTROL;
	s_graphicsoptions.mode.generic.name     = "Video Mode";	// RWA: no colon (System page style)
	s_graphicsoptions.mode.generic.flags    = QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_graphicsoptions.mode.generic.x        = 400;
	s_graphicsoptions.mode.generic.y        = y;
	// RWA: video settings: mode names
	s_graphicsoptions.mode.itemnames        = s_graphicsoptions.modeitems;
	s_graphicsoptions.mode.generic.callback = GraphicsOptions_Event;
	s_graphicsoptions.mode.generic.id       = ID_MODE;
	y += BIGCHAR_HEIGHT+2;

	// RWA: display-only "Current: WxH" line, drawn in GraphicsOptions_MenuDraw
	s_graphicsoptions.currenty = y;
	y += BIGCHAR_HEIGHT+2;

	// references "r_colorbits"
	s_graphicsoptions.colordepth.generic.type     = MTYPE_SPINCONTROL;
	s_graphicsoptions.colordepth.generic.name     = "Color Depth";	// RWA: no colon (System page style)
	s_graphicsoptions.colordepth.generic.flags    = QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_graphicsoptions.colordepth.generic.x        = 400;
	s_graphicsoptions.colordepth.generic.y        = y;
	s_graphicsoptions.colordepth.itemnames        = colordepth_names;
	y += BIGCHAR_HEIGHT+2;

	// references/modifies "r_fullscreen"
	s_graphicsoptions.fs.generic.type     = MTYPE_SPINCONTROL;
	s_graphicsoptions.fs.generic.name	  = "Fullscreen";	// RWA: no colon (System page style)
	s_graphicsoptions.fs.generic.flags	  = QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_graphicsoptions.fs.generic.x	      = 400;
	s_graphicsoptions.fs.generic.y	      = y;
	s_graphicsoptions.fs.itemnames	      = enabled_names;
	y += BIGCHAR_HEIGHT+2;

	// references/modifies "r_vertexLight"
	s_graphicsoptions.lighting.generic.type  = MTYPE_SPINCONTROL;
	s_graphicsoptions.lighting.generic.name	 = "Lighting";	// RWA: no colon (System page style)
	s_graphicsoptions.lighting.generic.flags = QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_graphicsoptions.lighting.generic.x	 = 400;
	s_graphicsoptions.lighting.generic.y	 = y;
	s_graphicsoptions.lighting.itemnames     = lighting_names;
	y += BIGCHAR_HEIGHT+2;

	// references/modifies "r_lodBias" & "subdivisions"
	s_graphicsoptions.geometry.generic.type  = MTYPE_SPINCONTROL;
	s_graphicsoptions.geometry.generic.name	 = "Geometric Detail";	// RWA: no colon (System page style)
	s_graphicsoptions.geometry.generic.flags = QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_graphicsoptions.geometry.generic.x	 = 400;
	s_graphicsoptions.geometry.generic.y	 = y;
	s_graphicsoptions.geometry.itemnames     = quality_names;
	y += BIGCHAR_HEIGHT+2;

	// references/modifies "r_picmip"
	s_graphicsoptions.tq.generic.type	= MTYPE_SLIDER;
	s_graphicsoptions.tq.generic.name	= "Texture Detail";	// RWA: no colon (System page style)
	s_graphicsoptions.tq.generic.flags	= QMF_PULSEIFFOCUS|QMF_SMALLFONT|QMF_RWA_DRAGSLIDER;	// RWA: original look, mouse drag follows
	s_graphicsoptions.tq.generic.x		= 400;
	s_graphicsoptions.tq.generic.y		= y;
	s_graphicsoptions.tq.minvalue       = 0;
	s_graphicsoptions.tq.maxvalue       = 3;
	s_graphicsoptions.tq.generic.callback = GraphicsOptions_TQEvent;
	y += BIGCHAR_HEIGHT+2;

	// references/modifies "r_textureBits"
	s_graphicsoptions.texturebits.generic.type  = MTYPE_SPINCONTROL;
	s_graphicsoptions.texturebits.generic.name	= "Texture Quality";	// RWA: no colon (System page style)
	s_graphicsoptions.texturebits.generic.flags	= QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_graphicsoptions.texturebits.generic.x	    = 400;
	s_graphicsoptions.texturebits.generic.y	    = y;
	s_graphicsoptions.texturebits.itemnames     = tq_names;
	y += BIGCHAR_HEIGHT+2;

	// references/modifies "r_textureMode"
	s_graphicsoptions.filter.generic.type   = MTYPE_SPINCONTROL;
	s_graphicsoptions.filter.generic.name	= "Texture Filter";	// RWA: no colon (System page style)
	s_graphicsoptions.filter.generic.flags	= QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_graphicsoptions.filter.generic.x	    = 400;
	s_graphicsoptions.filter.generic.y	    = y;
	s_graphicsoptions.filter.itemnames      = filter_names;
	y += 2*BIGCHAR_HEIGHT;

	s_graphicsoptions.driverinfo.generic.type     = MTYPE_PTEXT;
	s_graphicsoptions.driverinfo.generic.flags    = QMF_CENTER_JUSTIFY|QMF_PULSEIFFOCUS;
	s_graphicsoptions.driverinfo.generic.callback = GraphicsOptions_Event;
	s_graphicsoptions.driverinfo.generic.id       = ID_DRIVERINFO;
	s_graphicsoptions.driverinfo.generic.x        = 320;
	s_graphicsoptions.driverinfo.generic.y        = y;
	s_graphicsoptions.driverinfo.string           = "Driver Info";
	s_graphicsoptions.driverinfo.style            = UI_CENTER|UI_SMALLFONT;
	// RWA: RWA menu theme color
	s_graphicsoptions.driverinfo.color            = color_menu;
	y += BIGCHAR_HEIGHT+2;

	s_graphicsoptions.back.generic.type	    = MTYPE_BITMAP;
	s_graphicsoptions.back.generic.name     = GRAPHICSOPTIONS_BACK0;
	s_graphicsoptions.back.generic.flags    = QMF_LEFT_JUSTIFY|QMF_PULSEIFFOCUS;
	s_graphicsoptions.back.generic.callback = GraphicsOptions_Event;
	s_graphicsoptions.back.generic.id	    = ID_BACK2;
	s_graphicsoptions.back.generic.x		= 0;
	s_graphicsoptions.back.generic.y		= 480-64;
	s_graphicsoptions.back.width  		    = 128;
	s_graphicsoptions.back.height  		    = 64;
	s_graphicsoptions.back.focuspic         = GRAPHICSOPTIONS_BACK1;

	s_graphicsoptions.apply.generic.type     = MTYPE_BITMAP;
	s_graphicsoptions.apply.generic.name     = GRAPHICSOPTIONS_ACCEPT0;
	s_graphicsoptions.apply.generic.flags    = QMF_RIGHT_JUSTIFY|QMF_PULSEIFFOCUS|QMF_HIDDEN|QMF_INACTIVE;
	s_graphicsoptions.apply.generic.callback = GraphicsOptions_ApplyChanges;
	s_graphicsoptions.apply.generic.x        = 640;
	s_graphicsoptions.apply.generic.y        = 480-64;
	s_graphicsoptions.apply.width  		     = 128;
	s_graphicsoptions.apply.height  		 = 64;
	s_graphicsoptions.apply.focuspic         = GRAPHICSOPTIONS_ACCEPT1;

	// RWA: one System page: Video | Sound | Network columns over the whole
	// (up to 16:9) window, no Graphics / Display / Sound / Network tabs
	{
		rwaOptionWidget_t	*w;
		float			left, width;
		int				i, vx, yy[3];

		left = UI_RWA_Left() + 4;
		width = UI_RWA_Width() - 8;
		// RWA: VIDEO | QUALITY | SOUND over NETWORK, three equal columns
		s_graphicsoptions.colW[0] = width / 3.0f;
		s_graphicsoptions.colW[1] = width / 3.0f;
		s_graphicsoptions.colW[2] = width - s_graphicsoptions.colW[0] - s_graphicsoptions.colW[1];
		s_graphicsoptions.colX[0] = left;
		s_graphicsoptions.colX[1] = left + s_graphicsoptions.colW[0];
		s_graphicsoptions.colX[2] = s_graphicsoptions.colX[1] + s_graphicsoptions.colW[1];
		for ( i = 0; i < 3; i++ ) {
			yy[i] = SYS_TOP;
		}

		// RWA: place every row from sys_layout (approved VIDEO | QUALITY | SOUND+NETWORK order)
		yy[0] = SYS_TOP + SYS_HEAD;	// VIDEO header is drawn at SYS_TOP
		yy[1] = yy[2] = SYS_TOP;	// QUALITY / SOUND sections are rows of their own
		Sys_PrepareRateList();	// RWA: fill Rate choices before Menu_AddItem counts them
		for ( i = 0; i < SYS_NUM_ITEMS; i++ ) {
			UI_RWA_OptionSetup( &sys_items[i], &s_graphicsoptions.extra[i], ID_SYS_BASE + i, GraphicsOptions_Event, NULL );
			if ( sys_items[i].type == PT_SLIDER ) {	// RWA: original look, mouse drag follows
				s_graphicsoptions.extra[i].slider.generic.flags |= QMF_RWA_DRAGSLIDER;
			}
		}
		for ( i = 0; i < SYS_NUM_ROWS; i++ ) {
			const sysRow_t	*row = &sys_layout[i];
			int				col = row->column;
			menucommon_s	*c;

			if ( row->stock >= 0 ) {
				c = GraphicsOptions_StockControl( row->stock );
				c->x = s_graphicsoptions.colX[col] + 4 + SYS_LABELW + 6;
				c->y = yy[col];
				yy[col] += SYS_ROW;
				continue;
			}
			w = &s_graphicsoptions.extra[row->sys];
			w->x = s_graphicsoptions.colX[col] + 4 + 6 + ( col == 2 ? SYS_SIDE_LABELW : SYS_LABELW );
			w->y = yy[col];
			c = UI_RWA_OptionCommon( &sys_items[row->sys], w );
			if ( c ) {
				c->x = w->x;
				c->y = w->y;
			}
			if ( sys_items[row->sys].type == PT_SECTION ) {
				yy[col] += SYS_HEAD;
			} else {
				yy[col] += SYS_ROW;
			}
		}

		// RWA: BACK/RESET at the wide layout edges, as in Controls/Preferences
		s_graphicsoptions.back.generic.x = left - 8;
		s_graphicsoptions.apply.generic.x = left + width + 8;
	}


	Menu_AddItem( &s_graphicsoptions.menu, ( void * ) &s_graphicsoptions.list );
	// RWA: renderer choice (OpenGL / Vulkan)
	Menu_AddItem( &s_graphicsoptions.menu, ( void * ) &s_graphicsoptions.renderer );
	Menu_AddItem( &s_graphicsoptions.menu, ( void * ) &s_graphicsoptions.allow_extensions );
	Menu_AddItem( &s_graphicsoptions.menu, ( void * ) &s_graphicsoptions.mode );
	Menu_AddItem( &s_graphicsoptions.menu, ( void * ) &s_graphicsoptions.colordepth );
	Menu_AddItem( &s_graphicsoptions.menu, ( void * ) &s_graphicsoptions.fs );
	Menu_AddItem( &s_graphicsoptions.menu, ( void * ) &s_graphicsoptions.lighting );
	Menu_AddItem( &s_graphicsoptions.menu, ( void * ) &s_graphicsoptions.geometry );
	Menu_AddItem( &s_graphicsoptions.menu, ( void * ) &s_graphicsoptions.tq );
	Menu_AddItem( &s_graphicsoptions.menu, ( void * ) &s_graphicsoptions.texturebits );
	Menu_AddItem( &s_graphicsoptions.menu, ( void * ) &s_graphicsoptions.filter );
	// RWA: the rest of the System page, after the video controls
	{
		menucommon_s	*c;
		int				i;

		for ( i = 0; i < SYS_NUM_ITEMS; i++ ) {
			c = UI_RWA_OptionCommon( &sys_items[i], &s_graphicsoptions.extra[i] );
			if ( c ) {
				Menu_AddItem( &s_graphicsoptions.menu, c );
			}
		}
	}

	// RWA: RESET button, bottom right, mirroring BACK. Apply (when shown) moves
	// left of RESET so the two do not overlap.
	s_graphicsoptions.reset.generic.type     = MTYPE_BITMAP;
	s_graphicsoptions.reset.generic.name     = GRAPHICSOPTIONS_RESET0;
	s_graphicsoptions.reset.generic.flags    = QMF_RIGHT_JUSTIFY|QMF_PULSEIFFOCUS;
	s_graphicsoptions.reset.generic.callback = GraphicsOptions_Event;
	s_graphicsoptions.reset.generic.id       = ID_SYS_RESET;
	s_graphicsoptions.reset.generic.x        = s_graphicsoptions.apply.generic.x;
	s_graphicsoptions.reset.generic.y        = 480-64;
	s_graphicsoptions.reset.width            = 128;
	s_graphicsoptions.reset.height           = 64;
	s_graphicsoptions.reset.focuspic         = GRAPHICSOPTIONS_RESET1;
	s_graphicsoptions.apply.generic.x       -= 128;

	Menu_AddItem( &s_graphicsoptions.menu, ( void * ) &s_graphicsoptions.back );
	Menu_AddItem( &s_graphicsoptions.menu, ( void * ) &s_graphicsoptions.reset );
	Menu_AddItem( &s_graphicsoptions.menu, ( void * ) &s_graphicsoptions.apply );

	GraphicsOptions_AlignColumns();	// RWA: labels left, options right, inside each column

	GraphicsOptions_SetMenuItems();
	GraphicsOptions_GetInitialVideo();
	s_graphicsoptions.sndKhz = (int)trap_Cvar_VariableValue( "s_khz" );	// RWA
	GraphicsOptions_SaveCvars();	// RWA: Back puts these back

	// RWA: System page options and the driver info lines
	{
		int i;

		for ( i = 0; i < SYS_NUM_ITEMS; i++ ) {
			Sys_LoadOption( i );
		}
		trap_GetGlconfig( &uis.glconfig );
		GraphicsOptions_BuildInfo( ( s_graphicsoptions.colX[2] + s_graphicsoptions.colW[2] - s_graphicsoptions.colX[0] ) / SMALLCHAR_WIDTH - 17 );
	}

}


/*
=================
GraphicsOptions_Cache
=================
*/
void GraphicsOptions_Cache( void ) {
	trap_R_RegisterShaderNoMip( GRAPHICSOPTIONS_BACK0 );
	trap_R_RegisterShaderNoMip( GRAPHICSOPTIONS_BACK1 );
	trap_R_RegisterShaderNoMip( GRAPHICSOPTIONS_ACCEPT0 );
	trap_R_RegisterShaderNoMip( GRAPHICSOPTIONS_ACCEPT1 );
	trap_R_RegisterShaderNoMip( GRAPHICSOPTIONS_RESET0 );	// RWA: RESET button
	trap_R_RegisterShaderNoMip( GRAPHICSOPTIONS_RESET1 );	// RWA: RESET button
}


/*
=================
UI_GraphicsOptionsMenu
=================
*/
void UI_GraphicsOptionsMenu( void ) {
	GraphicsOptions_MenuInit();
	UI_PushMenu( &s_graphicsoptions.menu );
	Menu_SetCursorToItem( &s_graphicsoptions.menu, &s_graphicsoptions.list );	// RWA: no Graphics tab any more
}

