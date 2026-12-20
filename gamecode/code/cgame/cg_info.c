// Copyright (C) 1999-2000 Id Software, Inc.
//
// cg_info.c -- display information while data is being loading

#include "cg_local.h"

#define MAX_LOADING_PLAYER_ICONS	16
#define MAX_LOADING_ITEM_ICONS		26

static int			loadingPlayerIconCount;
static int			loadingItemIconCount;
static qhandle_t	loadingPlayerIcons[MAX_LOADING_PLAYER_ICONS];
static qhandle_t	loadingItemIcons[MAX_LOADING_ITEM_ICONS];


/*
===============================================================================

RWA loading screen: same QL-style layout as q3_ui/ui_connect.c
UI_DrawConnectScreen, in the RWA menu theme. Virtual 640x480 coordinates,
spread into the widescreen side areas via cgs.screenXmin/screenXmax.

===============================================================================
*/

#define RWACS_TOP		92
#define RWACS_PH		240
#define RWACS_PW		320
#define RWACS_GAP		24
#define RWACS_COLMIN	248
#define RWACS_COLMAX	340
#define RWACS_BAR		392

typedef struct {
	float	L, R;
	float	sx, total;
	float	px, py, pw, ph;
	float	cx, cw;
} rwaConnLayout_t;

static vec4_t rwacs_menu	= { 0.97f, 0.99f, 1.00f, 1.00f };	// = q3_ui color_menu
static vec4_t rwacs_focus	= { 0.35f, 0.90f, 1.00f, 1.00f };	// = q3_ui color_menu_focus
static vec4_t rwacs_dim		= { 0.62f, 0.72f, 0.82f, 1.00f };
static vec4_t rwacs_panel	= { 0.02f, 0.05f, 0.09f, 0.72f };
static vec4_t rwacs_steel	= { 0.45f, 0.58f, 0.72f, 0.90f };
static vec4_t rwacs_cyan	= { 0.00f, 0.69f, 0.86f, 1.00f };
static vec4_t rwacs_shade	= { 0.00f, 0.00f, 0.00f, 0.55f };

int UI_ProportionalStringWidth( const char* str );
float UI_ProportionalSizeScale( int style );

static void CG_RWAConnLayout( rwaConnLayout_t *l ) {
	float W;

	l->L = cgs.screenXmin;
	l->R = cgs.screenXmax;
	W = l->R - l->L;

	l->pw = RWACS_PW;
	l->ph = RWACS_PH;
	l->cw = W - 2 * RWACS_GAP - l->pw - RWACS_GAP;
	if ( l->cw > RWACS_COLMAX ) l->cw = RWACS_COLMAX;
	if ( l->cw < RWACS_COLMIN ) l->cw = RWACS_COLMIN;
	l->total = l->pw + RWACS_GAP + l->cw;
	l->sx = l->L + ( W - l->total ) * 0.5f;
	if ( l->sx < l->L + RWACS_GAP ) l->sx = l->L + RWACS_GAP;

	l->px = l->sx;
	l->py = RWACS_TOP;
	l->cx = l->px + l->pw + RWACS_GAP;
}

static void CG_RWAFit( char *buf, float maxw, int style ) {
	float scale = UI_ProportionalSizeScale( style );
	int len = strlen( buf );

	while ( len > 4 && UI_ProportionalStringWidth( buf ) * scale > maxw ) {
		buf[len - 4] = '.'; buf[len - 3] = '.'; buf[len - 2] = '.'; buf[len - 1] = '\0';
		len = strlen( buf );
	}
}

static void CG_RWABox( float x, float y, float w, float h, float t, const float *color ) {
	CG_FillRect( x, y, w, t, color );
	CG_FillRect( x, y + h - t, w, t, color );
	CG_FillRect( x, y + t, t, h - 2 * t, color );
	CG_FillRect( x + w - t, y + t, t, h - 2 * t, color );
}

/*
===================
CG_DrawLoadingIcons

RWA: player icons and item icons in the bottom bar
===================
*/
static void CG_DrawLoadingIcons( const rwaConnLayout_t *l ) {
	int		n;
	float	x, step, size;

	step = l->total / MAX_LOADING_PLAYER_ICONS;
	if ( step > 40 ) step = 40;
	size = step - 6;
	if ( size > 32 ) size = 32;
	for( n = 0; n < loadingPlayerIconCount; n++ ) {
		x = l->sx + n * step;
		CG_DrawPic( x, RWACS_BAR + 8, size, size, loadingPlayerIcons[n] );
	}

	step = l->total / MAX_LOADING_ITEM_ICONS;
	if ( step > 30 ) step = 30;
	size = step - 2;
	if ( size > 26 ) size = 26;
	for( n = 0; n < loadingItemIconCount; n++ ) {
		x = l->sx + n * step;
		CG_DrawPic( x, RWACS_BAR + 48, size, size, loadingItemIcons[n] );
	}
}


/*
======================
CG_LoadingString

======================
*/
void CG_LoadingString( const char *s ) {
	int i;
	Q_strncpyz( cg.infoScreenText, DecodedString( (char *)s ), sizeof( cg.infoScreenText ) );

	for ( i=0; i < sizeof( cg.infoScreenText ); i++ ) {
		if ( !cg.infoScreenText[i] ) 
			break;
		// convert to normal unless UI font will support extended characters 
		cg.infoScreenText[i]&=127;
	}
	trap_UpdateScreen();
}

/*
===================
CG_LoadingItem
===================
*/
void CG_LoadingItem( int itemNum ) {
	gitem_t		*item;

	item = &bg_itemlist[itemNum];
	
	if ( item->icon && loadingItemIconCount < MAX_LOADING_ITEM_ICONS ) {
		loadingItemIcons[loadingItemIconCount] = trap_R_RegisterShaderNoMip( item->icon );
		loadingItemIconCount++;
	}

	CG_LoadingString( item->pickup_name );
}

/*
===================
CG_LoadingClient
===================
*/
void CG_LoadingClient( int clientNum ) {
	const char		*info;
	char			*skin;
	char			personality[MAX_QPATH];
	char			model[MAX_QPATH];
	char			iconName[MAX_QPATH];

	info = CG_ConfigString( CS_PLAYERS + clientNum );

	if ( loadingPlayerIconCount < MAX_LOADING_PLAYER_ICONS ) {
		Q_strncpyz( model, Info_ValueForKey( info, "model" ), sizeof( model ) );
		skin = Q_strrchr( model, '/' );
		if ( skin ) {
			*skin++ = '\0';
		} else {
			skin = "default";
		}

		Com_sprintf( iconName, MAX_QPATH, "models/players/%s/icon_%s.tga", model, skin );
		
		loadingPlayerIcons[loadingPlayerIconCount] = trap_R_RegisterShaderNoMip( iconName );
		if ( !loadingPlayerIcons[loadingPlayerIconCount] ) {
			Com_sprintf( iconName, MAX_QPATH, "models/players/characters/%s/icon_%s.tga", model, skin );
			loadingPlayerIcons[loadingPlayerIconCount] = trap_R_RegisterShaderNoMip( iconName );
		}
		if ( !loadingPlayerIcons[loadingPlayerIconCount] ) {
			Com_sprintf( iconName, MAX_QPATH, "models/players/%s/icon_%s.tga", DEFAULT_MODEL, "default" );
			loadingPlayerIcons[loadingPlayerIconCount] = trap_R_RegisterShaderNoMip( iconName );
		}
		if ( loadingPlayerIcons[loadingPlayerIconCount] ) {
			loadingPlayerIconCount++;
		}
	}

	BG_CleanName( Info_ValueForKey( info, "n" ), personality, sizeof( personality ), "unknown client" );
	BG_StripColor( personality );

	if ( cgs.gametype == GT_SINGLE_PLAYER ) {
		trap_S_RegisterSound( va( "sound/player/announce/%s.wav", personality ), qtrue );
	}

	CG_LoadingString( personality );
}


/*
====================
CG_DrawLevelshotTitle

RWA: map title on the levelshot used to be SMALLFONT + ellipsis at
(levelshot width - 16). Long worldspawn messages were cut off. Shrink
from SMALLFONT (0.75) down to 0.50 so the name fits on one line; if it
is still too wide, wrap to two lines at 0.50 and only then ellipsize
the second line. The dark caption bar grows when a second line is used.
====================
*/
#define RWACS_MAPTITLE_MINSCALE  0.50f

// RWA: same end-ellipsis as CG_RWAFit, but at an explicit scale.
static void CG_RWAEllipsisAtScale( char *buf, float maxw, float scale ) {
	int len = (int)strlen( buf );

	while ( len > 4 && (float)UI_ProportionalStringWidth( buf ) * scale > maxw ) {
		buf[len - 4] = '.';
		buf[len - 3] = '.';
		buf[len - 2] = '.';
		buf[len - 1] = '\0';
		len = (int)strlen( buf );
	}
}

static void CG_DrawLevelshotTitle( const rwaConnLayout_t *l, const char *title ) {
	char	buf[1024];
	char	line1[1024];
	char	line2[1024];
	char	tmp[1024];
	float	maxw = l->pw - 16;
	float	scale;
	float	w;
	float	lineh;
	int		barh;
	int		i, best, len;

	Q_strncpyz( buf, title, sizeof( buf ) );
	w = (float)UI_ProportionalStringWidth( buf );
	scale = PROP_SMALL_SIZE_SCALE;
	if ( w * scale > maxw ) {
		scale = maxw / w;
		if ( scale < RWACS_MAPTITLE_MINSCALE )
			scale = RWACS_MAPTITLE_MINSCALE;
	}

	if ( w * scale <= maxw ) {
		CG_FillRect( l->px, l->py, l->pw, 28, rwacs_shade );
		UI_DrawProportionalStringScale( l->px + 8, l->py + 4, buf, UI_LEFT|UI_DROPSHADOW, rwacs_menu, scale );
		return;
	}

	// still too wide at the minimum scale: wrap at a space if possible
	scale = RWACS_MAPTITLE_MINSCALE;
	best = -1;
	len = (int)strlen( buf );
	for ( i = 0; i < len; i++ ) {
		if ( buf[i] != ' ' )
			continue;
		if ( i >= (int)sizeof( tmp ) )
			break;
		Q_strncpyz( tmp, buf, i + 1 );	// first i characters (the word before this space)
		if ( (float)UI_ProportionalStringWidth( tmp ) * scale <= maxw )
			best = i;
	}

	line1[0] = line2[0] = '\0';
	if ( best > 0 ) {
		Q_strncpyz( line1, buf, best + 1 );
		i = best + 1;
		while ( buf[i] == ' ' )
			i++;
		Q_strncpyz( line2, buf + i, sizeof( line2 ) );
	} else {
		// no space that fits: hard-split at the last character that fits
		Q_strncpyz( tmp, buf, sizeof( tmp ) );
		while ( (int)strlen( tmp ) > 1 && (float)UI_ProportionalStringWidth( tmp ) * scale > maxw )
			tmp[strlen( tmp ) - 1] = '\0';
		Q_strncpyz( line1, tmp, sizeof( line1 ) );
		Q_strncpyz( line2, buf + strlen( tmp ), sizeof( line2 ) );
	}
	CG_RWAEllipsisAtScale( line2, maxw, scale );

	lineh = (float)PROP_HEIGHT * scale;
	barh = (int)( 4.0f + lineh + 2.0f + lineh + 4.0f + 0.5f );
	CG_FillRect( l->px, l->py, l->pw, barh, rwacs_shade );
	UI_DrawProportionalStringScale( l->px + 8, l->py + 4, line1, UI_LEFT|UI_DROPSHADOW, rwacs_menu, scale );
	UI_DrawProportionalStringScale( l->px + 8, l->py + 4 + lineh + 2, line2, UI_LEFT|UI_DROPSHADOW, rwacs_menu, scale );
}

/*
====================
CG_DrawInformation

Draw all the status / pacifier stuff during level loading
RWA: QL-style themed layout (see ui_connect.c)
====================
*/
void CG_DrawInformation( void ) {
	const char	*s;
	const char	*info;
	// RWA: RWA connect / loading screen layout
	float		y;
	int			value;
	qhandle_t	levelshot;
	qhandle_t	back;
	char		buf[1024];
	rwaConnLayout_t l;
	float		aspect, f, s0 = 0, s1 = 1, t0 = 0, t1 = 1;

	info = CG_ConfigString( CS_SERVERINFO );

	CG_RWAConnLayout( &l );

	// dark untitled RWA backdrop, cropped to the window aspect (not stretched)
	trap_R_SetColor( NULL );
	back = trap_R_RegisterShaderNoMip( "menu/art/rwa_loadback" );
	if ( back ) {
		aspect = (float)cgs.glconfig.vidWidth / (float)cgs.glconfig.vidHeight;
		if ( aspect < 16.0f / 9.0f ) {
			f = aspect / ( 16.0f / 9.0f );
			s0 = 0.5f - f * 0.5f; s1 = 0.5f + f * 0.5f;
		} else {
			f = ( 16.0f / 9.0f ) / aspect;
			t0 = 0.5f - f * 0.5f; t1 = 0.5f + f * 0.5f;
		}
		trap_R_DrawStretchPic( 0, 0, cgs.glconfig.vidWidth, cgs.glconfig.vidHeight, s0, t0, s1, t1, back );
	} else {
		CG_FillScreen( rwacs_panel );
	}

	// header: SERVER HOST <sv_hostname>, address as secondary text
	Q_strncpyz( buf, Info_ValueForKey( info, "sv_hostname" ), sizeof( buf ) );	// RWA: keep ^ colors
	UI_DrawProportionalString( l.sx, 24, "SERVER HOST", UI_LEFT|UI_SMALLFONT, rwacs_focus );
	{
		char addr[256];
		trap_Cvar_VariableStringBuffer( "cl_currentServerAddress", addr, sizeof( addr ) );
		if ( addr[0] ) {
			CG_RWAFit( addr, l.total - 180, UI_SMALLFONT );
			UI_DrawProportionalString( l.sx + l.total, 24, addr, UI_RIGHT|UI_SMALLFONT, rwacs_dim );
		}
	}
	// RWA: one line, colors kept, 1.0 shrinking to 0.75, then "..." (same as ui_connect.c)
	UI_DrawRWAHostname( l.sx, 46, buf, l.total, rwacs_menu );
	CG_FillRect( l.sx, 80, l.total, 1, rwacs_cyan );
	CG_FillRect( l.sx, 81, l.total, 1, rwacs_steel );

	// framed map preview
	CG_FillRect( l.px - 5, l.py - 5, l.pw + 10, l.ph + 10, rwacs_panel );
	CG_RWABox( l.px - 5, l.py - 5, l.pw + 10, l.ph + 10, 1.5f, rwacs_steel );
	CG_RWABox( l.px - 2, l.py - 2, l.pw + 4, l.ph + 4, 1.0f, rwacs_cyan );

	s = Info_ValueForKey( info, "mapname" );
	levelshot = trap_R_RegisterShaderNoMip( va( "levelshots/%s", s ) );
	if ( !levelshot ) {
		levelshot = trap_R_RegisterShaderNoMip( "menu/art/unknownmap" );
	}
	trap_R_SetColor( NULL );
	CG_DrawPic( l.px, l.py, l.pw, l.ph, levelshot );

	// pretty map name: worldspawn message (long name), else the map name
	Q_strncpyz( buf, CG_ConfigString( CS_MESSAGE ), sizeof( buf ) );
	Q_CleanStr( buf );
	if ( !buf[0] )
		Q_strncpyz( buf, s, sizeof( buf ) );
	// RWA: shrink or wrap to fit the shot; see CG_DrawLevelshotTitle
	CG_DrawLevelshotTitle( &l, buf );

	// status under the preview
	if ( cg.infoScreenText[0] ) {
		Q_strncpyz( buf, va( "Loading... %s", cg.infoScreenText ), sizeof( buf ) );
	} else {
		Q_strncpyz( buf, "Awaiting snapshot...", sizeof( buf ) );
	}
	CG_RWAFit( buf, l.total, UI_SMALLFONT );
	UI_DrawProportionalString( l.px, l.py + l.ph + 10, buf, UI_LEFT|UI_SMALLFONT|UI_DROPSHADOW, rwacs_menu );

	// server-specific message of the day
	s = CG_ConfigString( CS_MOTD );
	if ( s[0] ) {
		// RWA: RWA connect / loading screen layout
		Q_strncpyz( buf, s, sizeof( buf ) );
		Q_CleanStr( buf );
		CG_RWAFit( buf, l.total, UI_SMALLFONT );
		UI_DrawProportionalString( l.px, l.py + l.ph + 32, buf, UI_LEFT|UI_SMALLFONT, rwacs_dim );
	}

	// right column: GAME DETAILS
	UI_DrawProportionalString( l.cx, l.py, "GAME DETAILS", UI_LEFT|UI_SMALLFONT, rwacs_focus );
	CG_FillRect( l.cx, l.py + 22, l.cw, 1, rwacs_cyan );
	y = l.py + 32;

	// RWA: show the mode title when the server is running a mode; otherwise
	// the stock gametype name (g_mode empty or unknown)
	s = CG_ModeDisplayName();
	UI_DrawProportionalString( l.cx, y, "GAMETYPE", UI_LEFT|UI_SMALLFONT, rwacs_dim );
	UI_DrawProportionalString( l.cx, y + 20, s, UI_LEFT|UI_SMALLFONT, rwacs_menu );
	y += 46;

	value = atoi( Info_ValueForKey( info, "timelimit" ) );
	if ( value > 0 ) {
		UI_DrawProportionalString( l.cx, y, "TIME LIMIT", UI_LEFT|UI_SMALLFONT, rwacs_dim );
		UI_DrawProportionalString( l.cx, y + 20, va( "%i", value ), UI_LEFT|UI_SMALLFONT, rwacs_menu );
		y += 46;
	}

	if ( cgs.gametype < GT_CTF ) {
		value = atoi( Info_ValueForKey( info, "fraglimit" ) );
		// RWA: RWA connect / loading screen layout
		if ( value > 0 ) {
			UI_DrawProportionalString( l.cx, y, "FRAG LIMIT", UI_LEFT|UI_SMALLFONT, rwacs_dim );
			UI_DrawProportionalString( l.cx, y + 20, va( "%i", value ), UI_LEFT|UI_SMALLFONT, rwacs_menu );
			y += 46;
		}
	} else {
		value = atoi( Info_ValueForKey( info, "capturelimit" ) );
		if ( value > 0 ) {
			UI_DrawProportionalString( l.cx, y, "CAPTURE LIMIT", UI_LEFT|UI_SMALLFONT, rwacs_dim );
			UI_DrawProportionalString( l.cx, y + 20, va( "%i", value ), UI_LEFT|UI_SMALLFONT, rwacs_menu );
			y += 46;
		}
	}

	// bottom bar with the loading icons
	// RWA: RWA connect / loading screen layout
	CG_FillRect( l.L, RWACS_BAR, l.R - l.L, cgs.screenYmax - RWACS_BAR, rwacs_panel );
	CG_FillRect( l.L, RWACS_BAR, l.R - l.L, 1, rwacs_cyan );
	CG_FillRect( l.L, RWACS_BAR + 1, l.R - l.L, 1, rwacs_steel );
	CG_DrawLoadingIcons( &l );
}
