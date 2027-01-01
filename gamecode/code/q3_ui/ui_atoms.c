// Copyright (C) 1999-2000 Id Software, Inc.
//
/**********************************************************************
	UI_ATOMS.C

	User interface building blocks and support functions.
**********************************************************************/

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

uiStatic_t		uis;
qboolean		m_entersound;		// after a frame, so caching won't disrupt the sound

// these are here so the functions in q_shared.c can link
#ifndef UI_HARD_LINKED

void QDECL Com_Error( int level, const char *fmt, ... ) {
	va_list		argptr;
	char		text[2048];

	va_start( argptr, fmt );
	ED_vsprintf( text, fmt, argptr );
	va_end (argptr);

	trap_Error( text );
}

void QDECL Com_Printf( const char *fmt, ... ) {
	va_list		argptr;
	char		text[2048];

	va_start( argptr, fmt );
	ED_vsprintf( text, fmt, argptr );
	va_end (argptr);

	trap_Print( text );
}

#endif

/*
=================
UI_ClampCvar
=================
*/
float UI_ClampCvar( float min, float max, float value )
{
	if ( value < min ) return min;
	if ( value > max ) return max;
	return value;
}

/*
=================
UI_StartDemoLoop
=================
*/
void UI_StartDemoLoop( void ) {
	trap_Cmd_ExecuteText( EXEC_APPEND, "d1\n" );
}

/*
=================
UI_PushMenu
=================
*/
static qboolean uiLeavingEomVote;
qboolean uiEomAllowInGameMenu;	// RWA: Esc at the end-of-match vote opens the in-game menu

void UI_PushMenu( menuframework_s *menu )
{
	int				i;
	menucommon_s*	item;

	// RWA: other menus cannot replace an end-of-match vote while it is running
	if ( !uiLeavingEomVote && !uiEomAllowInGameMenu && UI_EomMapVoteLocked() && !UI_EomMapVoteIs( menu )
		&& UI_EomMapVoteIs( uis.activemenu ) ) {
		// RWA: while the in-game menu (opened with Esc) is up, its own submenus still open
		UI_EomMapVoteRestore();
		return;
	}

	// avoid stacking menus invoked by hotkeys
	for (i=0 ; i<uis.menusp ; i++)
	{
		if (uis.stack[i] == menu)
		{
			uis.menusp = i;
			break;
		}
	}

	if (i == uis.menusp)
	{
		if (uis.menusp >= MAX_MENUDEPTH)
			trap_Error("UI_PushMenu: menu stack overflow");

		uis.stack[uis.menusp++] = menu;
	}

	uis.activemenu = menu;

	// default cursor position
	menu->cursor      = 0;
	menu->cursor_prev = 0;

	m_entersound = qtrue;

	trap_Key_SetCatcher( KEYCATCH_UI );

	// force first available item to have focus
	for (i=0; i<menu->nitems; i++)
	{
		item = (menucommon_s *)menu->items[i];
		if (!(item->flags & (QMF_GRAYED|QMF_MOUSEONLY|QMF_INACTIVE)))
		{
			menu->cursor_prev = -1;
			Menu_SetCursor( menu, i );
			break;
		}
	}

	uis.firstdraw = qtrue;
}

/*
=================
UI_PopMenu
=================
*/
void UI_PopMenu (void)
{
	// RWA: the end-of-match vote menu cannot be closed while the vote is running
	if ( UI_EomMapVoteLocked() && ( UI_EomMapVoteIs( uis.activemenu ) || uis.menusp <= 1 ) ) {
		// RWA: closing the in-game menu (or its last level) brings the vote back
		UI_EomMapVoteRestore();
		return;
	}
	if ( UI_EomMapVoteIs( uis.activemenu ) ) {
		UI_EomMapVoteReset();
	}
	trap_S_StartLocalSound( menu_out_sound, CHAN_LOCAL_SOUND );

	uis.menusp--;

	if (uis.menusp < 0)
		trap_Error ("UI_PopMenu: menu stack underflow");

	if (uis.menusp) {
		uis.activemenu = uis.stack[uis.menusp-1];
		uis.firstdraw = qtrue;
	}
	else {
		UI_ForceMenuOff ();
	}
}

void UI_ForceMenuOff (void)
{
	// RWA: the end-of-match vote menu cannot be closed while the vote is running
	if ( UI_EomMapVoteLocked() ) {
		UI_EomMapVoteRestore();
		return;
	}
	UI_EomMapVoteReset();
	uis.menusp     = 0;
	uis.activemenu = NULL;

	trap_Key_SetCatcher( trap_Key_GetCatcher() & ~KEYCATCH_UI );
	trap_Key_ClearStates();
	trap_Cvar_Set( "cl_paused", "0" );
}

/*
=================
UI_LerpColor
=================
*/
void UI_LerpColor(vec4_t a, vec4_t b, vec4_t c, float t)
{
	int i;

	// lerp and clamp each component
	for (i=0; i<4; i++)
	{
		c[i] = a[i] + t*(b[i]-a[i]);
		if (c[i] < 0)
			c[i] = 0;
		else if (c[i] > 1.0)
			c[i] = 1.0;
	}
}

/*
=================
UI_DrawProportionalString2
=================
*/
static int	propMap[128][3] = {
{0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1},
{0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1},

{0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1},
{0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1},

{0, 0, PROP_SPACE_WIDTH},		// SPACE
{11, 122, 7},	// !
{154, 181, 14},	// "
{55, 122, 17},	// #
{79, 122, 18},	// $
{101, 122, 23},	// %
{153, 122, 18},	// &
{9, 93, 7},		// '
{207, 122, 8},	// (
{230, 122, 9},	// )
{177, 122, 18},	// *
{30, 152, 18},	// +
{85, 181, 7},	// ,
{34, 93, 11},	// -
{110, 181, 6},	// .
{130, 152, 14},	// /

{22, 64, 17},	// 0
{41, 64, 12},	// 1
{58, 64, 17},	// 2
{78, 64, 18},	// 3
{98, 64, 19},	// 4
{120, 64, 18},	// 5
{141, 64, 18},	// 6
{204, 64, 16},	// 7
{162, 64, 17},	// 8
{182, 64, 18},	// 9
{59, 181, 7},	// :
{35,181, 7},	// ;
{203, 152, 14},	// <
{56, 93, 14},	// =
{228, 152, 14},	// >
{177, 181, 18},	// ?

{28, 122, 22},	// @
{5, 4, 18},		// A
{27, 4, 18},	// B
{48, 4, 18},	// C
{69, 4, 17},	// D
{90, 4, 13},	// E
{106, 4, 13},	// F
{121, 4, 18},	// G
{143, 4, 17},	// H
{164, 4, 8},	// I
{175, 4, 16},	// J
{195, 4, 18},	// K
{216, 4, 12},	// L
{230, 4, 23},	// M
{6, 34, 18},	// N
{27, 34, 18},	// O

{48, 34, 18},	// P
{68, 34, 18},	// Q
{90, 34, 17},	// R
{110, 34, 18},	// S
{130, 34, 14},	// T
{146, 34, 18},	// U
{166, 34, 19},	// V
{185, 34, 29},	// W
{215, 34, 18},	// X
{234, 34, 18},	// Y
{5, 64, 14},	// Z
{60, 152, 7},	// [
{106, 151, 13},	// '\'
{83, 152, 7},	// ]
{128, 122, 17},	// ^
{4, 152, 21},	// _

{134, 181, 5},	// '
{5, 4, 18},		// A
{27, 4, 18},	// B
{48, 4, 18},	// C
{69, 4, 17},	// D
{90, 4, 13},	// E
{106, 4, 13},	// F
{121, 4, 18},	// G
{143, 4, 17},	// H
{164, 4, 8},	// I
{175, 4, 16},	// J
{195, 4, 18},	// K
{216, 4, 12},	// L
{230, 4, 23},	// M
{6, 34, 18},	// N
{27, 34, 18},	// O

{48, 34, 18},	// P
{68, 34, 18},	// Q
{90, 34, 17},	// R
{110, 34, 18},	// S
{130, 34, 14},	// T
{146, 34, 18},	// U
{166, 34, 19},	// V
{185, 34, 29},	// W
{215, 34, 18},	// X
{234, 34, 18},	// Y
{5, 64, 14},	// Z
{153, 152, 13},	// {
{11, 181, 5},	// |
{180, 152, 13},	// }
{79, 93, 17},	// ~
{0, 0, -1}		// DEL
};

static int propMapB[26][3] = {
{11, 12, 33},
{49, 12, 31},
{85, 12, 31},
{120, 12, 30},
{156, 12, 21},
{183, 12, 21},
{207, 12, 32},

{13, 55, 30},
{49, 55, 13},
{66, 55, 29},
{101, 55, 31},
{135, 55, 21},
{158, 55, 40},
{204, 55, 32},

{12, 97, 31},
{48, 97, 31},
{82, 97, 30},
{118, 97, 30},
{153, 97, 30},
{185, 97, 25},
{213, 97, 30},

{11, 139, 32},
{42, 139, 51},
{93, 139, 32},
{126, 139, 31},
{158, 139, 25},
};

#define PROPB_GAP_WIDTH		4
#define PROPB_SPACE_WIDTH	12
#define PROPB_HEIGHT		36


/*
=================
RWA: TrueType (Michroma) UI text helpers
=================
*/
static qboolean UI_TTFReady( void ) {
	return ( uis.ttfFont.glyphs[0].glyph != 0 && uis.ttfFont.glyphs[0].xSkip > 0 ) ? qtrue : qfalse;
}

static float UI_TTFStringWidth( const char *str, float pixelHeight, qboolean uppercase, qboolean skipColor ) {
	const char *s = str;
	float sc, width = 0.0f;

	if ( !str || !UI_TTFReady() ) {
		return 0.0f;
	}
	sc = pixelHeight / (float)uis.ttfFont.glyphs[0].xSkip;
	while ( *s ) {
		unsigned char ch;
		if ( skipColor && Q_IsColorString( s ) ) {
			s += 2;
			continue;
		}
		ch = (unsigned char)*s;
		if ( uppercase && ch >= 'a' && ch <= 'z' ) {
			ch = ch - 'a' + 'A';
		}
		if ( ch >= 32 && ch <= 126 ) {
			width += uis.ttfFont.glyphs[ch].xSkip * sc;
		}
		s++;
	}
	return width;
}

static void UI_DrawTTFString2( float x, float y, float boxH, const char *str, vec4_t color, float pixelHeight, qboolean uppercase, qboolean forceColor ) {
	const char *s = str;
	float pt, sc, ax, baselineY, capH;
	vec4_t tempcolor;

	if ( !str || !UI_TTFReady() ) {
		return;
	}
	pt = (float)uis.ttfFont.glyphs[0].xSkip;
	sc = ( pixelHeight / pt ) * uis.scale;
	capH = uis.ttfFont.glyphs['H'].top * sc;
	ax = x * uis.scale + uis.biasX;
	baselineY = ( y * uis.scale + uis.biasY ) + ( boxH * uis.scale + capH ) * 0.5f;

	trap_R_SetColor( color );
	while ( *s ) {
		unsigned char ch;
		if ( Q_IsColorString( s ) ) {
			if ( !forceColor ) {
				memcpy( tempcolor, g_color_table[ColorIndex(s[1])], sizeof( tempcolor ) );
				tempcolor[3] = color[3];
				trap_R_SetColor( tempcolor );
			}
			s += 2;
			continue;
		}
		ch = (unsigned char)*s;
		if ( uppercase && ch >= 'a' && ch <= 'z' ) {
			ch = ch - 'a' + 'A';
		}
		if ( ch >= 32 && ch <= 126 ) {
			const glyphInfo_t *g = &uis.ttfFont.glyphs[ch];
			if ( ch != ' ' && g->imageWidth > 0 && g->imageHeight > 0 ) {
				float gx = ax + g->pitch * sc;
				float gy = baselineY - g->top * sc;
				trap_R_DrawStretchPic( gx, gy, g->imageWidth * sc, g->imageHeight * sc,
					g->s, g->t, g->s2, g->t2, g->glyph );
			}
			ax += g->xSkip * sc;
		}
		s++;
	}
	trap_R_SetColor( NULL );
}

#define UI_BANNER_TTF_H		44.0f	// RWA: Michroma pixelHeight for UI_DrawBannerString
#define UI_PROP_TTF_H		28.0f	// RWA: Michroma pixelHeight for UI_DrawProportionalString
#define UI_SMALL_TTF_H		14.0f	// RWA: Michroma pixelHeight for UI_SMALLFONT
#define UI_BIG_TTF_H		18.0f	// RWA: Michroma pixelHeight for BIGCHAR
#define UI_GIANT_TTF_H		48.0f	// RWA: Michroma pixelHeight for UI_GIANTFONT

/*
=================
UI_DrawBannerString
=================
*/
static void UI_DrawBannerString2( int x, int y, const char* str, vec4_t color )
{
	const char* s;
	unsigned char	ch; // bk001204 - unsigned
	float	ax;
	float	ay;
	float	aw;
	float	ah;
	float	frow;
	float	fcol;
	float	fwidth;
	float	fheight;

	// RWA: draw banner string with TrueType Michroma (uppercase)
	if ( UI_TTFReady() ) {
		UI_DrawTTFString2( (float)x, (float)y, (float)PROPB_HEIGHT, str, color, UI_BANNER_TTF_H, qtrue, qtrue );
		return;
	}

	// draw the colored text
	trap_R_SetColor( color );
	
	ax = x * uis.scale + uis.biasX;
	ay = y * uis.scale + uis.biasY;

	s = str;
	while ( *s )
	{
		ch = *s & 127;
		if ( ch == ' ' ) {
			ax += ((float)PROPB_SPACE_WIDTH + (float)PROPB_GAP_WIDTH)* uis.scale;
		}
		else if ( ch >= 'A' && ch <= 'Z' ) {
			ch -= 'A';
			fcol = (float)propMapB[ch][0] / 256.0f;	// RWA: normalized UV; atlas is any whole multiple of the id 256 layout (now 2048)
			frow = (float)propMapB[ch][1] / 256.0f;	// RWA: normalized UV; atlas is any whole multiple of the id 256 layout (now 2048)
			fwidth = (float)propMapB[ch][2] / 256.0f;	// RWA: normalized UV; atlas is any whole multiple of the id 256 layout (now 2048)
			fheight = (float)PROPB_HEIGHT / 256.0f;	// RWA: normalized UV; atlas is any whole multiple of the id 256 layout (now 2048)
			aw = (float)propMapB[ch][2] * uis.scale;
			ah = (float)PROPB_HEIGHT * uis.scale;
			trap_R_DrawStretchPic( ax, ay, aw, ah, fcol, frow, fcol+fwidth, frow+fheight, uis.charsetPropB );
			ax += (aw + (float)PROPB_GAP_WIDTH * uis.scale);
		}
		s++;
	}

	trap_R_SetColor( NULL );
}

void UI_DrawBannerString( int x, int y, const char* str, int style, vec4_t color ) {
	const char *	s;
	int				ch;
	int				width;
	vec4_t			drawcolor;

	// find the width of the drawn text
	if ( UI_TTFReady() ) {
		width = (int)( UI_TTFStringWidth( str, UI_BANNER_TTF_H, qtrue, qfalse ) + 0.5f );	// RWA: TrueType width
	} else {
		s = str;
		width = 0;
		while ( *s ) {
			ch = *s;
			if ( ch == ' ' ) {
				width += PROPB_SPACE_WIDTH;
			}
			else if ( ch >= 'A' && ch <= 'Z' ) {
				width += propMapB[ch - 'A'][2] + PROPB_GAP_WIDTH;
			}
			s++;
		}
		width -= PROPB_GAP_WIDTH;
	}

	switch( style & UI_FORMATMASK ) {
		case UI_CENTER:
			x -= width / 2;
			break;

		case UI_RIGHT:
			x -= width;
			break;

		case UI_LEFT:
		default:
			break;
	}

	if ( ( style & UI_DROPSHADOW ) || UI_TTFReady() ) {	// RWA: all menu TrueType text gets the main-menu drop shadow
		drawcolor[0] = drawcolor[1] = drawcolor[2] = 0;
		drawcolor[3] = color[3];
		UI_DrawBannerString2( x+2, y+2, str, drawcolor );
	}

	UI_DrawBannerString2( x, y, str, color );
}


int UI_ProportionalStringWidth( const char* str ) {
	const char *	s;
	int				ch;
	int				charWidth;
	int				width;

	// RWA: measure TrueType Michroma width
	if ( UI_TTFReady() ) {
		return (int)( UI_TTFStringWidth( str, UI_PROP_TTF_H, qtrue, qtrue ) + 0.5f );	// RWA: skip color codes so colored text stays centered
	}

	s = str;
	width = 0;
	while ( *s ) {
		if ( Q_IsColorString( s ) ) {	// RWA: color codes take no width
			s += 2;
			continue;
		}
		ch = *s & 127;
		charWidth = propMap[ch][2];
		if ( charWidth != -1 ) {
			width += charWidth;
			width += PROP_GAP_WIDTH;
		}
		s++;
	}

	width -= PROP_GAP_WIDTH;
	return width;
}

// RWA: forceColor added so color codes can be honored (shadow pass still forces its color)
static void UI_DrawProportionalString2( int x, int y, const char* str, vec4_t color, float sizeScale, qhandle_t charset, qboolean forceColor )
{
	const char* s;
	unsigned char	ch; // bk001204 - unsigned
	float	ax;
	float	ay;
	float	aw = 0; // bk001204 - init
	float	ah;
	float	frow;
	float	fcol;
	float	fwidth;
	float	fheight;
	vec4_t	tempcolor;	// RWA: color from a color code

	// RWA: draw proportional menu text with TrueType Michroma (uppercase)
	if ( UI_TTFReady() ) {
		UI_DrawTTFString2( (float)x, (float)y, (float)PROP_HEIGHT * sizeScale, str, color, UI_PROP_TTF_H * sizeScale, qtrue, forceColor );	// RWA: was qtrue, honor color codes unless forced
		return;
	}

	// draw the colored text
	trap_R_SetColor( color );
	
	ax = x * uis.scale + uis.biasX;
	ay = y * uis.scale + uis.biasY;

	s = str;
	while ( *s )
	{
		// RWA: honor color codes (skip them, switch color unless forced)
		if ( Q_IsColorString( s ) ) {
			if ( !forceColor ) {
				memcpy( tempcolor, g_color_table[ColorIndex(s[1])], sizeof( tempcolor ) );
				tempcolor[3] = color[3];
				trap_R_SetColor( tempcolor );
			}
			s += 2;
			continue;
		}
		ch = *s & 127;
		if ( ch == ' ' ) {
			aw = (float)PROP_SPACE_WIDTH * uis.scale * sizeScale;
		}
		else if ( propMap[ch][2] != -1 ) {
			fcol = (float)propMap[ch][0] / 256.0f;	// RWA: normalized UV; atlas is any whole multiple of the id 256 layout (now 2048)
			frow = (float)propMap[ch][1] / 256.0f;	// RWA: normalized UV; atlas is any whole multiple of the id 256 layout (now 2048)
			fwidth = (float)propMap[ch][2] / 256.0f;	// RWA: normalized UV; atlas is any whole multiple of the id 256 layout (now 2048)
			fheight = (float)PROP_HEIGHT / 256.0f;	// RWA: normalized UV; atlas is any whole multiple of the id 256 layout (now 2048)
			aw = (float)propMap[ch][2] * uis.scale * sizeScale;
			ah = (float)PROP_HEIGHT * uis.scale * sizeScale;
			trap_R_DrawStretchPic( ax, ay, aw, ah, fcol, frow, fcol+fwidth, frow+fheight, charset );
		}

		ax += (aw + (float)PROP_GAP_WIDTH * uis.scale * sizeScale);
		s++;
	}

	trap_R_SetColor( NULL );
}

/*
=================
UI_ProportionalSizeScale
=================
*/
float UI_ProportionalSizeScale( int style ) {
	if(  style & UI_SMALLFONT ) {
		return PROP_SMALL_SIZE_SCALE;
	}

	return 1.00;
}


/*
=================
UI_DrawProportionalString_Wrapped
=================
*/
void UI_DrawProportionalString_AutoWrapped( int x, int y, int xmax, int ystep, const char* str, int style, vec4_t color ) {
	int width;
	char *s1,*s2,*s3;
	char c_bcp;
	char buf[1024];
	float   sizeScale;

	if (!str || str[0]=='\0')
		return;
	
	sizeScale = UI_ProportionalSizeScale( style );
	
	Q_strncpyz(buf, str, sizeof(buf));
	s1 = s2 = s3 = buf;

	while (1) {
		do {
			s3++;
		} while (*s3!=' ' && *s3!='\0');
		c_bcp = *s3;
		*s3 = '\0';
		width = UI_ProportionalStringWidth(s1) * sizeScale;
		*s3 = c_bcp;
		if (width > xmax) {
			if (s1==s2)
			{
				// fuck, don't have a clean cut, we'll overflow
				s2 = s3;
			}
			*s2 = '\0';
			UI_DrawProportionalString(x, y, s1, style, color);
			y += ystep;
			if (c_bcp == '\0')
      {
        // that was the last word
        // we could start a new loop, but that wouldn't be much use
        // even if the word is too long, we would overflow it (see above)
        // so just print it now if needed
        s2++;
        if (*s2 != '\0') // if we are printing an overflowing line we have s2 == s3
          UI_DrawProportionalString(x, y, s2, style, color);
				break; 
      }
			s2++;
			s1 = s2;
			s3 = s2;
		}
		else
		{
			s2 = s3;
			if (c_bcp == '\0') // we reached the end
			{
				UI_DrawProportionalString(x, y, s1, style, color);
				break;
			}
		}
	}
}

/*
=================
UI_DrawProportionalString
=================
*/
void UI_DrawProportionalString( int x, int y, const char* str, int style, vec4_t color ) {
	vec4_t	drawcolor;
	int		width;
	float	sizeScale;

	sizeScale = UI_ProportionalSizeScale( style );

	switch( style & UI_FORMATMASK ) {
		case UI_CENTER:
			width = UI_ProportionalStringWidth( str ) * sizeScale;
			x -= width / 2;
			break;

		case UI_RIGHT:
			width = UI_ProportionalStringWidth( str ) * sizeScale;
			x -= width;
			break;

		case UI_LEFT:
		default:
			break;
	}

	if ( ( style & UI_DROPSHADOW ) || UI_TTFReady() ) {	// RWA: all menu TrueType text gets the main-menu drop shadow
		drawcolor[0] = drawcolor[1] = drawcolor[2] = 0;
		drawcolor[3] = color[3];
		UI_DrawProportionalString2( x+2, y+2, str, drawcolor, sizeScale, uis.charsetProp, qtrue );	// RWA: shadow stays dark
	}

	if ( style & UI_INVERSE ) {
		// RWA: 0.88 (was 0.7) so resting white menu words stay white; focus still glows cyan
		drawcolor[0] = color[0] * 0.88;
		drawcolor[1] = color[1] * 0.88;
		drawcolor[2] = color[2] * 0.88;
		drawcolor[3] = color[3];
		UI_DrawProportionalString2( x, y, str, drawcolor, sizeScale, uis.charsetProp, qfalse );	// RWA: honor color codes
		return;
	}

	if ( style & UI_PULSE ) {
		drawcolor[0] = color[0] * 0.7;
		drawcolor[1] = color[1] * 0.7;
		drawcolor[2] = color[2] * 0.7;
		drawcolor[3] = color[3];
		UI_DrawProportionalString2( x, y, str, color, sizeScale, uis.charsetProp, qfalse );	// RWA: honor color codes

		drawcolor[0] = 0.7f + 0.3f * color[0];
		drawcolor[1] = 0.85f + 0.15f * color[1];
		drawcolor[2] = 1.0f;
		// RWA: menu pulse uses a wrapped timer (float precision); subtle glow pulse for TrueType
		drawcolor[3] = 0.35f + 0.35f * sin( ( uis.realtime % TMOD_075 ) / PULSE_DIVISOR );
		UI_DrawProportionalString2( x, y, str, drawcolor, sizeScale, uis.charsetPropGlow, qfalse );	// RWA: honor color codes
		return;
	}

	UI_DrawProportionalString2( x, y, str, color, sizeScale, uis.charsetProp, qfalse );	// RWA: honor color codes
}

/*
=================
UI_DrawString2
=================
*/
static void UI_DrawString2( int x, int y, const char* str, vec4_t color, int charw, int charh )
{
	const char* s;
	char	ch;
	int forceColor = qfalse; //APSFIXME;
	vec4_t	tempcolor;
	float	ax;
	float	ay;
	float	aw;
	float	ah;
	float	frow;
	float	fcol;

	if (y < -charh)
		// offscreen
		return;

	// draw the colored text
	trap_R_SetColor( color );
	
	ax = x * uis.scale + uis.biasX;
	ay = y * uis.scale + uis.biasY;
	aw = charw * uis.scale;
	ah = charh * uis.scale;

	s = str;
	while ( *s )
	{
		if ( Q_IsColorString( s ) )
		{
			if ( !forceColor )
			{
				memcpy( tempcolor, g_color_table[ColorIndex(s[1])], sizeof( tempcolor ) );
				tempcolor[3] = color[3];
				trap_R_SetColor( tempcolor );
			}
			s += 2;
			continue;
		}

		ch = *s & 255;
		if (ch != ' ')
		{
			frow = (ch>>4)*0.0625;
			fcol = (ch&15)*0.0625;
			trap_R_DrawStretchPic( ax, ay, aw, ah, fcol, frow, fcol + 0.0625, frow + 0.0625, uis.charset );
		}

		ax += aw;
		s++;
	}

	trap_R_SetColor( NULL );
}


/*
=================
UI_DrawString
=================
*/
void UI_DrawString( int x, int y, const char* str, int style, vec4_t color )
{
	int		len;
	int		charw;
	int		charh;
	float	ttfH;
	qboolean useTTF;
	vec4_t	newcolor;
	vec4_t	lowlight;
	float	*drawcolor;
	vec4_t	dropcolor;

	if( !str ) {
		return;
	}

	if ((style & UI_BLINK) && ((uis.realtime/BLINK_DIVISOR) & 1))
		return;

	if (style & UI_TINYFONT)
	{
		charw =	SMALLCHAR_WIDTH;
		charh =	SMALLCHAR_HEIGHT;
		ttfH  = 11.0f;	// RWA: smaller than UI_SMALLFONT (14)
	}
	else if (style & UI_SMALLFONT)
	{
		charw =	SMALLCHAR_WIDTH;
		charh =	SMALLCHAR_HEIGHT;
		ttfH  = UI_SMALL_TTF_H;
	}
	else if (style & UI_GIANTFONT)
	{
		charw =	GIANTCHAR_WIDTH;
		charh =	GIANTCHAR_HEIGHT;
		ttfH  = UI_GIANT_TTF_H;
	}
	else
	{
		charw =	BIGCHAR_WIDTH;
		charh =	BIGCHAR_HEIGHT;
		ttfH  = UI_BIG_TTF_H;
	}

	// RWA: use TrueType Michroma for printable ASCII strings; fall back to bigchars for special glyph chars
	useTTF = UI_TTFReady();
	if ( useTTF && str[0] && !str[1] && ( (unsigned char)str[0] < 32 || (unsigned char)str[0] > 126 ) ) {
		useTTF = qfalse;
	}

	if (style & UI_PULSE)
	{
		lowlight[0] = 0.8*color[0]; 
		lowlight[1] = 0.8*color[1];
		lowlight[2] = 0.8*color[2];
		lowlight[3] = color[3];
		UI_LerpColor(color,lowlight,newcolor,0.5+0.5*sin(uis.realtime/PULSE_DIVISOR));
		drawcolor = newcolor;
	}	
	else
		drawcolor = color;

	switch (style & UI_FORMATMASK)
	{
		case UI_CENTER:
			// center justify at x
			if ( useTTF ) {
				x = x - (int)( UI_TTFStringWidth( str, ttfH, qfalse, qtrue ) * 0.5f + 0.5f );
			} else {
				len = strlen(str);
				x   = x - len*charw/2;
			}
			break;

		case UI_RIGHT:
			// right justify at x
			if ( useTTF ) {
				x = x - (int)( UI_TTFStringWidth( str, ttfH, qfalse, qtrue ) + 0.5f );
			} else {
				len = strlen(str);
				x   = x - len*charw;
			}
			break;

		default:
			// left justify at x
			break;
	}

	if ( useTTF ) {
		// RWA: every menu TrueType string gets a drop shadow, like the main menu
		dropcolor[0] = dropcolor[1] = dropcolor[2] = 0;
		dropcolor[3] = drawcolor[3];
		UI_DrawTTFString2( (float)(x+1), (float)(y+1), (float)charh, str, dropcolor, ttfH, qfalse, qtrue );
		UI_DrawTTFString2( (float)x, (float)y, (float)charh, str, drawcolor, ttfH, qfalse, qfalse );
		return;
	}

	if ( style & UI_DROPSHADOW )
	{
		dropcolor[0] = dropcolor[1] = dropcolor[2] = 0;
		dropcolor[3] = drawcolor[3];
		UI_DrawString2(x+2,y+2,str,dropcolor,charw,charh);
	}

	UI_DrawString2(x,y,str,drawcolor,charw,charh);
}


/*
=================
UI_DrawChar
=================
*/
/*
=================
UI_StringWidthN

RWA: measure up to maxChars characters of str (or full string if maxChars < 0)
in virtual 640x480 pixels, matching UI_DrawString sizing for edit fields.
=================
*/
// RWA: centered, shadowed text at a custom size, used by the compact map vote
int UI_SizedStringWidth( const char *str, float fontH ) {
	if ( !str ) {
		return 0;
	}
	if ( !UI_TTFReady() ) {
		return UI_StringWidthN( str, -1, UI_SMALLFONT );
	}
	return (int)( UI_TTFStringWidth( str, fontH, qfalse, qtrue ) + 0.5f );
}

void UI_DrawCenteredSizedString( int x, int y, int boxH, float fontH, const char *str, vec4_t color ) {
	vec4_t	dropcolor;
	float	left;

	if ( !str ) {
		return;
	}
	if ( !UI_TTFReady() ) {
		UI_DrawString( x, y, str, UI_CENTER | UI_SMALLFONT | UI_DROPSHADOW, color );
		return;
	}
	left = (float)( x - (int)( UI_TTFStringWidth( str, fontH, qfalse, qtrue ) * 0.5f + 0.5f ) );
	dropcolor[0] = dropcolor[1] = dropcolor[2] = 0;
	dropcolor[3] = color[3];
	UI_DrawTTFString2( left + 1, (float)( y + 1 ), (float)boxH, str, dropcolor, fontH, qfalse, qtrue );
	UI_DrawTTFString2( left, (float)y, (float)boxH, str, color, fontH, qfalse, qfalse );
}

// RWA: ON/OFF text centered in the compact switch
void UI_DrawSwitchString( int px, float py, int pw, int ph, const char *str, qboolean on, vec4_t color ) {
	float	x;
	int		w;

	w = UI_SizedStringWidth( str, 8.0f );
	x = on ? px + 3 : px + pw - 3 - w;
	if ( UI_TTFReady() ) {
		vec4_t	dropcolor;
		dropcolor[0] = dropcolor[1] = dropcolor[2] = 0;
		dropcolor[3] = color[3];
		UI_DrawTTFString2( x + 1, py + 1, (float)ph, str, dropcolor, 8.0f, qfalse, qtrue );	// RWA: drop shadow
		UI_DrawTTFString2( x, py, (float)ph, str, color, 8.0f, qfalse, qfalse );
	} else {
		UI_DrawString( (int)x, (int)( py + ( ph - SMALLCHAR_HEIGHT ) / 2.0f ), str, UI_LEFT|UI_TINYFONT, color );
	}
}

int UI_StringWidthN( const char *str, int maxChars, int style ) {
	float ttfH, sc, w = 0.0f;
	int charw, count = 0;

	if ( !str ) {
		return 0;
	}
	if ( style & UI_TINYFONT ) {
		charw = SMALLCHAR_WIDTH;
		ttfH  = 11.0f;
	} else if ( style & UI_SMALLFONT ) {
		charw = SMALLCHAR_WIDTH;
		ttfH  = UI_SMALL_TTF_H;
	} else if ( style & UI_GIANTFONT ) {
		charw = GIANTCHAR_WIDTH;
		ttfH  = UI_GIANT_TTF_H;
	} else {
		charw = BIGCHAR_WIDTH;
		ttfH  = UI_BIG_TTF_H;
	}

	if ( !UI_TTFReady() ) {
		while ( str[count] && ( maxChars < 0 || count < maxChars ) ) {
			count++;
		}
		return count * charw;
	}

	sc = ttfH / (float)uis.ttfFont.glyphs[0].xSkip;
	while ( str[count] && ( maxChars < 0 || count < maxChars ) ) {
		unsigned char ch = (unsigned char)str[count];
		if ( ch >= 32 && ch <= 126 ) {
			w += uis.ttfFont.glyphs[ch].xSkip * sc;
		} else {
			w += charw;
		}
		count++;
	}
	return (int)( w + 0.5f );
}

void UI_DrawChar( int x, int y, int ch, int style, vec4_t color )
{
	char	buff[2];

	buff[0] = ch;
	buff[1] = '\0';

	UI_DrawString( x, y, buff, style, color );
}


static qboolean UI_InIntermission( void ) {
	uiClientState_t cs;

	trap_GetClientState( &cs );
	return ( cs.connState == CA_ACTIVE && trap_Cvar_VariableValue( "ui_intermission" ) ) ? qtrue : qfalse;
}

qboolean UI_IsFullscreen( void ) {
	if ( uis.activemenu && ( trap_Key_GetCatcher() & KEYCATCH_UI ) ) {
		// RWA: keep rendering the intermission scoreboard under every menu
		if ( UI_InIntermission() ) {
			return qfalse;
		}
		return uis.activemenu->fullscreen;
	}

	return qfalse;
}


void UI_SetActiveMenu( uiMenuCommand_t menu ) {
	// this should be the ONLY way the menu system is brought up
	// enusure minumum menu data is cached
	Menu_Cache();

	switch ( menu ) {
	case UIMENU_NONE:
		UI_ForceMenuOff();
		return;
	case UIMENU_MAIN:
	case UIMENU_NEED_CD:		// RWA: no CD key / CD check; enum values kept for the engine ABI
	case UIMENU_BAD_CD_KEY:
		uiLeavingEomVote = qtrue;
		UI_EomMapVoteReset();
		UI_MainMenu();
		uiLeavingEomVote = qfalse;
		return;
	case UIMENU_INGAME:
		trap_Cvar_Set( "cl_paused", "1" );
		UI_InGameMenu();
		return;

	// bk001204
	case UIMENU_TEAM:
	case UIMENU_POSTGAME:
	default:
#ifndef NDEBUG
	  Com_Printf("UI_SetActiveMenu: bad enum %d\n", menu );
#endif
	  break;
	}
}


/*
=================
UI_KeyEvent
=================
*/
void UI_KeyEvent( int key, int down ) {
	sfxHandle_t		s;

	UI_VideoCheck( trap_Milliseconds() );
	if (!uis.activemenu) {
		return;
	}
	if ( down ) {
		UI_RWA_TooltipKey();	// RWA: a key press hides the hover help; key-up does not
	}

	if (!down) {
		if ( key == K_MOUSE1 ) {
			UI_RWA_SliderRelease();	// RWA
		}
		return;
	}

	if ( key == K_MOUSE1 ) {	// RWA: remember a color bar so a drag can follow the mouse
		UI_RWA_ColorBarPress();
	}

	if (uis.activemenu->key)
		s = uis.activemenu->key( key );
	else
		s = Menu_DefaultKey( uis.activemenu, key );

	UI_ControlsPublishCapture();	// RWA

	if ((s > 0) && (s != menu_null_sound))
		trap_S_StartLocalSound( s, CHAN_LOCAL_SOUND );
}


/*
=================
UI_MouseEvent
=================
*/
void UI_MouseEvent( int dx, int dy )
{
	int				i;
	menucommon_s*	m;

	if ( !uis.activemenu )
		return;

	// update virtual mouse cursor coordinates
	uis.cursorx += dx * uis.cursorScaleR;
	uis.cursory += dy * uis.cursorScaleR;
	if ( dx || dy ) {
		UI_RWA_TooltipMoved();	// RWA: moving the mouse hides the hover help
	}
	
	// clamp virtual coordinates
	if ( uis.cursorx < uis.screenXmin )
		uis.cursorx = uis.screenXmin;
	else if ( uis.cursorx > uis.screenXmax )
		uis.cursorx = uis.screenXmax;

	if ( uis.cursory < uis.screenYmin )
		uis.cursory = uis.screenYmin;
	else if ( uis.cursory > uis.screenYmax )
		uis.cursory = uis.screenYmax;

	// region test the active menu items
	for ( i = 0; i < uis.activemenu->nitems; i++ )
	{
		m = (menucommon_s*)uis.activemenu->items[i];

		if (m->flags & (QMF_GRAYED|QMF_INACTIVE))
			continue;

		if ((uis.cursorx < m->left) ||
			(uis.cursorx > m->right) ||
			(uis.cursory < m->top) ||
			(uis.cursory > m->bottom))
		{
			// cursor out of item bounds
			continue;
		}

		// set focus to item at cursor
		if (uis.activemenu->cursor != i)
		{
			Menu_SetCursor( uis.activemenu, i );
			((menucommon_s*)(uis.activemenu->items[uis.activemenu->cursor_prev]))->flags &= ~QMF_HASMOUSEFOCUS;

			if ( !(((menucommon_s*)(uis.activemenu->items[uis.activemenu->cursor]))->flags & QMF_SILENT ) ) {
				trap_S_StartLocalSound( menu_move_sound, CHAN_LOCAL_SOUND );
			}
		}

		((menucommon_s*)(uis.activemenu->items[uis.activemenu->cursor]))->flags |= QMF_HASMOUSEFOCUS;
		UI_RWA_ColorBarDrag();	// RWA: color bars follow a held mouse
		return;
	}  

	if (uis.activemenu->nitems > 0) {
		// out of any region
		((menucommon_s*)(uis.activemenu->items[uis.activemenu->cursor]))->flags &= ~QMF_HASMOUSEFOCUS;
	}
	UI_RWA_ColorBarDrag();	// RWA: keep dragging a color bar outside its box
}


char *UI_Argv( int arg ) {
	static char	buffer[MAX_STRING_CHARS];

	trap_Argv( arg, buffer, sizeof( buffer ) );

	return buffer;
}


char *UI_Cvar_VariableString( const char *var_name ) {
	static char	buffer[MAX_STRING_CHARS];

	trap_Cvar_VariableStringBuffer( var_name, buffer, sizeof( buffer ) );

	return buffer;
}


/*
=================
UI_Cache
=================
*/
void UI_Cache_f( void ) {
	MainMenu_Cache();
	InGame_Cache();
	ConfirmMenu_Cache();
	PlayerModel_Cache();
	PlayerSettings_Cache();
	Controls_Cache();
	Demos_Cache();
	UI_CinematicsMenu_Cache();
	Preferences_Cache();
	ServerInfo_Cache();
	SpecifyServer_Cache();
	ArenaServers_Cache();
	StartServer_Cache();
	ServerOptions_Cache();
	DriverInfo_Cache();
	GraphicsOptions_Cache();
	UI_DisplayOptionsMenu_Cache();
	UI_SoundOptionsMenu_Cache();
	UI_NetworkOptionsMenu_Cache();
	// RWA: Single Player menus removed
	TeamMain_Cache();
	UI_AddBots_Cache();
	UI_RemoveBots_Cache();
	UI_SetupMenu_Cache();
	UI_TeamEnemyModels_Cache();	// RWA
//	UI_LoadConfig_Cache();
//	UI_SaveConfigMenu_Cache();
	UI_BotSelect_Cache();
	// RWA: Mods menu removed (ui_mods.c not built)
}


/*
=================
UI_ConsoleCommand
=================
*/
qboolean UI_ConsoleCommand( int realTime ) {
	char	*cmd;

	uis.frametime = realTime - uis.realtime;
	uis.realtime = realTime;

	cmd = UI_Argv( 0 );

	// ensure minimum menu data is available
	Menu_Cache();

	// RWA: "levelselect" and "postgame" removed with the Single Player menus

	if ( Q_stricmp (cmd, "ui_cache") == 0 ) {
		UI_Cache_f();
		return qtrue;
	}

	if ( Q_stricmp (cmd, "ui_cinematics") == 0 ) {
		UI_CinematicsMenu_f();
		return qtrue;
	}

	if ( Q_stricmp (cmd, "ui_teamOrders") == 0 ) {
		UI_BotCommandMenu_f();
		return qtrue;
	}

	// RWA: Single Player unlock cheats (iamacheater, iamamonkey) and uie_kickdupe removed

	// RWA: open the end-of-match levelshot vote menu. Bare "mapvote"
	// opens the menu; "mapvote N" is left for the game vote alias.
	if ( Q_stricmp( cmd, "mapvotemenu" ) == 0 ) {
		UI_EomMapVote_f();
		return qtrue;
	}
	if ( Q_stricmp( cmd, "mapvote" ) == 0 ) {
		if ( trap_Argc() >= 2 ) {
			return qfalse;
		}
		UI_EomMapVote_f();
		return qtrue;
	}

	return qfalse;
}


/*
=================
UI_Shutdown
=================
*/
void UI_Shutdown( void ) {
}


/*
=================
UI_Init
=================
*/
void UI_Init( void ) {
	UI_RegisterCvars();

	UI_InitGameinfo();

	// cache redundant calulations
	UI_VideoCheck( -99999 );

	// initialize the menu system
	Menu_Cache();

	uis.activemenu = NULL;
	uis.menusp     = 0;
	UI_EomMapVoteReset();
}


/*
================
UI_AdjustFrom640

Adjusted for resolution and screen aspect ratio
================
*/
void UI_AdjustFrom640( float *x, float *y, float *w, float *h ) {
	// expect valid pointers
	*x = *x * uis.scale + uis.biasX;
	*y = *y * uis.scale + uis.biasY;
	*w *= uis.scale;
	*h *= uis.scale;
}


void UI_DrawNamedPic( float x, float y, float width, float height, const char *picname ) {
	qhandle_t	hShader;

	hShader = trap_R_RegisterShaderNoMip( picname );
	UI_AdjustFrom640( &x, &y, &width, &height );
	trap_R_DrawStretchPic( x, y, width, height, 0, 0, 1, 1, hShader );
}


void UI_DrawHandlePic( float x, float y, float w, float h, qhandle_t hShader ) {
	float	s0;
	float	s1;
	float	t0;
	float	t1;

	if( w < 0 ) {	// flip about vertical
		w  = -w;
		s0 = 1;
		s1 = 0;
	}
	else {
		s0 = 0;
		s1 = 1;
	}

	if( h < 0 ) {	// flip about horizontal
		h  = -h;
		t0 = 1;
		t1 = 0;
	}
	else {
		t0 = 0;
		t1 = 1;
	}
	
	UI_AdjustFrom640( &x, &y, &w, &h );
	trap_R_DrawStretchPic( x, y, w, h, s0, t0, s1, t1, hShader );
}


static void UI_DrawCursor( float x, float y, float w, float h ) {

	UI_AdjustFrom640( &x, &y, &w, &h );
	trap_R_DrawStretchPic( x, y, w, h, 0, 0, 1, 1, uis.cursor );
}


/*
================
UI_FillRect

Coordinates are 640*480 virtual values
=================
*/
void UI_FillRect( float x, float y, float width, float height, const float *color ) {
	trap_R_SetColor( color );

	UI_AdjustFrom640( &x, &y, &width, &height );
	trap_R_DrawStretchPic( x, y, width, height, 0, 0, 0, 0, uis.whiteShader );

	trap_R_SetColor( NULL );
}

/*
================
UI_DrawRect

Coordinates are 640*480 virtual values
=================
*/
void UI_DrawRect( float x, float y, float width, float height, const float *color ) {
	trap_R_SetColor( color );

	UI_AdjustFrom640( &x, &y, &width, &height );

	trap_R_DrawStretchPic( x, y, width, 1, 0, 0, 0, 0, uis.whiteShader );
	trap_R_DrawStretchPic( x, y, 1, height, 0, 0, 0, 0, uis.whiteShader );
	trap_R_DrawStretchPic( x, y + height - 1, width, 1, 0, 0, 0, 0, uis.whiteShader );
	trap_R_DrawStretchPic( x + width - 1, y, 1, height, 0, 0, 0, 0, uis.whiteShader );

	trap_R_SetColor( NULL );
}

void UI_SetColor( const float *rgba ) {
	trap_R_SetColor( rgba );
}

void UI_UpdateScreen( void ) {
	trap_UpdateScreen();
}

/*
=================
UI_Refresh
=================
*/
void UI_Refresh( int realtime )
{
	UI_ControlsPublishCapture();	// RWA
	uis.frametime = realtime - uis.realtime;
	uis.realtime  = realtime;

	if ( !( trap_Key_GetCatcher() & KEYCATCH_UI ) ) {
		return;
	}

	UI_UpdateCvars();

	UI_VideoCheck( realtime );
	
	if ( uis.activemenu )
	{
		// RWA: during intermission the scoreboard stays visible under the menu
		if (uis.activemenu->fullscreen && !UI_InIntermission())
		{
			// draw the background
			trap_R_DrawStretchPic( 0, 0, uis.glconfig.vidWidth, uis.glconfig.vidHeight, 0, 0, 1, 1, uis.menuBackNoLogoShader );
			if ( uis.activemenu->showlogo ) {
				if ( uis.rwaMenuBackShader ) {
					// RWA: 16:9 art stretched to the whole window, not the 4:3 letterbox
					trap_R_DrawStretchPic( 0, 0, uis.glconfig.vidWidth, uis.glconfig.vidHeight, 0, 0, 1, 1, uis.rwaMenuBackShader );
				} else {
					UI_DrawHandlePic( 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, uis.menuBackShader );
				}
			} else if ( uis.rwaMenuBackWordlessShader ) {
				// RWA: every other full-screen menu gets the wordless arena art, full window
				trap_R_DrawStretchPic( 0, 0, uis.glconfig.vidWidth, uis.glconfig.vidHeight, 0, 0, 1, 1, uis.rwaMenuBackWordlessShader );
			}
		}

		if (uis.activemenu->draw)
			uis.activemenu->draw();
		else
			Menu_Draw( uis.activemenu );

		UI_RWA_DrawTooltip();	// RWA: hover help, above the page

		if( uis.firstdraw ) {
			UI_MouseEvent( 0, 0 );
			uis.firstdraw = qfalse;
		}
	}

	// draw cursor
	UI_SetColor( NULL );
	UI_DrawCursor( uis.cursorx-16, uis.cursory-16, 32, 32 );

#ifndef NDEBUG
	if ( uis.debug )
	{
		// cursor coordinates
		UI_DrawString( 0, 0, va( "(%1.1f,%1.1f)", uis.cursorx, uis.cursory ), UI_LEFT|UI_SMALLFONT, colorRed );
	}
#endif

	// delay playing the enter sound until after the
	// menu has been drawn, to avoid delay while
	// caching images
	if (m_entersound)
	{
		trap_S_StartLocalSound( menu_in_sound, CHAN_LOCAL_SOUND );
		m_entersound = qfalse;
	}
}

void UI_DrawTextBox (int x, int y, int width, int lines)
{
	UI_FillRect( x + BIGCHAR_WIDTH/2, y + BIGCHAR_HEIGHT/2, ( width + 1 ) * BIGCHAR_WIDTH, ( lines + 1 ) * BIGCHAR_HEIGHT, colorBlack );
	UI_DrawRect( x + BIGCHAR_WIDTH/2, y + BIGCHAR_HEIGHT/2, ( width + 1 ) * BIGCHAR_WIDTH, ( lines + 1 ) * BIGCHAR_HEIGHT, colorWhite );
}

qboolean UI_CursorInRect (int x, int y, int width, int height)
{
	if (uis.cursorx < x ||
		uis.cursory < y ||
		uis.cursorx > x+width ||
		uis.cursory > y+height)
		return qfalse;

	return qtrue;
}
