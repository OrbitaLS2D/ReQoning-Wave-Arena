/*
===========================================================================
RWA: RWA copyright and project name
Copyright (C) 2026 OrbitaLS2D / Pew Pew Productions
Copyright (C) 1999-2005 Id Software, Inc.

This file is part of ReQoning Wave Arena source code.

ReQoning Wave Arena source code is free software; you can redistribute it
and/or modify it under the terms of the GNU General Public License as
published by the Free Software Foundation; either version 2 of the License,
or (at your option) any later version.

RWA: RWA project name
ReQoning Wave Arena source code is distributed in the hope that it will be
useful, but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
RWA: RWA project name
along with ReQoning Wave Arena source code; if not, write to the Free Software
Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
===========================================================================
*/

/*
=======================================================================

CREDITS

RWA: own scrolling credits page (the stock page was a static id list).
It scrolls by itself and can be scrolled by hand (mouse wheel, arrow
keys, page keys), CPMA-style. Order: RWA, then the code bases and
assets, then id Software. Two ways in:
  UI_CreditsMenu: from the main menu, Esc / Back returns.
  UI_CreditMenu:  on exit, Esc / Enter / click quits the game.
The full per-file list is docs/CREDITS.txt in rwapak1-scripts.pk3.

=======================================================================
*/

#include "ui_local.h"

// RWA: line kinds
#define CR_HEAD			0	// section header (small, cyan)
#define CR_NAME			1	// name (normal menu font, white)
#define CR_STAR			2	// the RWA author line (normal font, cyan)
#define CR_SUB			3	// detail line (small font, grey)
#define CR_GAP			4	// empty space

typedef struct {
	int			kind;
	const char	*text;
} creditLine_t;

// RWA: in-game credits name each project's team; per-asset authors are in docs/CREDITS.txt
static const creditLine_t rwa_credits[] = {
	{ CR_HEAD, "REQONING WAVE ARENA" },
	{ CR_STAR, "OrbitaLS2D" },
	{ CR_SUB,  "Design, original menu art and sounds  (c) Pew Pew Productions" },
	{ CR_GAP,  NULL },

	{ CR_HEAD, "ENGINE AND CODE" },
	{ CR_NAME, "Quake3e" },
	{ CR_SUB,  "Eugene \"ec-\" and contributors, on ioquake3" },
	{ CR_NAME, "missionpackplus" },
	{ CR_SUB,  "Kr3m" },
	{ CR_NAME, "Unlagged" },
	{ CR_SUB,  "Neil \"haste\" Toronto" },
	{ CR_NAME, "UI Enhanced" },
	{ CR_SUB,  "Ian Jefferies, HypoThermia, uie@planetquake.com" },
	{ CR_NAME, "Ratmod" },
	{ CR_SUB,  "Rodent Control and contributors" },
	{ CR_GAP,  NULL },

	{ CR_HEAD, "ASSETS" },
	{ CR_NAME, "OpenArena" },	// RWA: was "OpenArena team and contributors" (582 wide, past the panel)
	{ CR_SUB,  "Team and contributors: player models, textures and sounds" },	// RWA: split to fit the panel
	{ CR_SUB,  "Full list of authors in the credits file" },	// RWA
	{ CR_NAME, "Ratmod" },
	{ CR_SUB,  "Award medals:" },	// RWA: split to fit the panel
	{ CR_SUB,  "Rodent Control, treb, SeiZurE, an_origamian" },	// RWA
	{ CR_NAME, "missionpackplus" },
	{ CR_SUB,  "Icons, skins and shaders: Kr3m" },
	{ CR_NAME, "Freesound (CC0)" },
	{ CR_SUB,  "Intro: Qvantor, mono832  -  kill beep: Vein_Adams" },
	{ CR_NAME, "Michroma typeface" },	// RWA: one entry per typeface (the shared line was 695 wide)
	{ CR_SUB,  "Vernon Adams (SIL Open Font License)" },	// RWA
	{ CR_NAME, "JetBrains Mono typeface" },	// RWA
	{ CR_SUB,  "The JetBrains Mono Project Authors (SIL Open Font License)" },	// RWA
	{ CR_NAME, "Q3/Q3TA compatibility pack" },	// RWA: clean-room Q3/Q3TA map assets (rwapak5-q3compat.pk3)
	{ CR_SUB,  "Pew Pew Productions: clean-room textures and models" },	// RWA
	{ CR_SUB,  "Texture bases: ambientCG (CC0), Poly Haven (CC0)" },	// RWA
	{ CR_SUB,  "Xonotic PhillipK (GPL v2+), Warfork (CC0)" },	// RWA
	{ CR_GAP,  NULL },

	{ CR_HEAD, "LIBRARIES" },
	{ CR_SUB,  "SDL2, libcurl, libogg, libvorbis, libjpeg, zlib" },
	{ CR_GAP,  NULL },

	{ CR_HEAD, "INSPIRATION" },	// RWA: design inspiration only, no code used
	{ CR_NAME, "BrainWorks" },	// RWA: Ted Vessenes' Quake 3 bot AI mod
	{ CR_SUB,  "Ted Vessenes: bot AI design inspiration only" },	// RWA
	{ CR_SUB,  "RWA bots are a clean-room design, no BrainWorks code" },	// RWA
	{ CR_GAP,  NULL },	// RWA

	{ CR_HEAD, "ORIGINAL GAME" },
	{ CR_NAME, "id Software" },
	{ CR_SUB,  "Quake III Arena" },
	{ CR_SUB,  "Quake III Arena (c) 1999-2000, Id Software, Inc." },	// RWA: split, was 544 of 552 wide
	{ CR_SUB,  "All Rights Reserved" },	// RWA
	{ CR_GAP,  NULL },
	{ CR_SUB,  "RWA is an independent homage built from GPL source." },
};
#define NUM_CREDIT_LINES	( sizeof( rwa_credits ) / sizeof( rwa_credits[0] ) )

#define CR_PANEL_Y		64		// RWA: 15 units under the banner underline (y 47-49)
#define CR_PANEL_H		368
#define CR_PANEL_W		600		// RWA: was 560; 20 units of screen either side at 4:3
#define CR_PAD			24		// RWA: clear space inside the panel on each side
#define CR_INNER_W		( CR_PANEL_W - 2 * CR_PAD )	// RWA: 552, widest a drawn line may be
#define CR_BAR_INSET	12		// RWA: scroll bar x = panel right - 12, 3 wide (12 clear of the text)
#define CR_MAX_WRAP		4		// RWA: most screen lines one credit line may wrap to
#define CR_WRAP_LEN		128		// RWA
#define CR_SPEED		24.0f	// RWA: units per second of auto scroll
#define CR_HOLD			3000	// RWA: ms auto scroll waits after a manual scroll
#define CR_STEP			24.0f	// RWA: units per wheel / arrow step

typedef struct {
	menuframework_s	menu;
	qboolean		exitMode;		// RWA: opened by Exit: leaving quits
	float			offset;			// RWA: scroll position (units above the panel top)
	int				lastTime;
	int				holdUntil;
} creditsmenu_t;

static creditsmenu_t	s_credits;


/*
RWA: scrolling credits line heights
=================
Credits_LineHeight
=================
*/
static float Credits_LineHeight( int kind ) {
	switch ( kind ) {
	case CR_HEAD:	return 32;	// RWA: more room (was 22); 20.25 tall text
	case CR_NAME:	return 40;	// RWA: was 26; 10 above, 27 tall text + shadow
	case CR_STAR:	return 40;	// RWA: was 26
	case CR_SUB:	return 22;	// RWA: was 18; 16 tall text
	default:		return 40;	// RWA: section gap, was 22
	}
}

/*
=================
Credits_TextOffset

RWA: where the text sits inside its line slot (space above it)
=================
*/
static float Credits_TextOffset( int kind ) {
	switch ( kind ) {
	case CR_HEAD:	return 6;
	case CR_NAME:
	case CR_STAR:	return 10;
	case CR_SUB:	return 3;
	default:		return 0;
	}
}

/*
=================
Credits_TextWidth

RWA: drawn width of a line, same metrics as the draw calls below
=================
*/
static float Credits_TextWidth( int kind, const char *s ) {
	if ( kind == CR_SUB ) {
		return (float)strlen( s ) * SMALLCHAR_WIDTH;
	}
	if ( kind == CR_HEAD ) {
		return UI_ProportionalStringWidth( s ) * PROP_SMALL_SIZE_SCALE;
	}
	return (float)UI_ProportionalStringWidth( s );
}

/*
=================
Credits_Wrap

RWA: splits a credit line at spaces into screen lines no wider than
CR_INNER_W; a word that still does not fit is cut short, so nothing
reaches the panel edge or the scroll bar. Returns the line count.
=================
*/
static int Credits_Wrap( const creditLine_t *l, char out[CR_MAX_WRAP][CR_WRAP_LEN] ) {
	char		word[CR_WRAP_LEN];
	char		test[CR_WRAP_LEN];
	const char	*s;
	int			n, len, i;

	out[0][0] = '\0';
	if ( !l->text ) {
		return 1;
	}
	n = 0;
	s = l->text;
	while ( *s ) {
		len = 0;
		while ( *s == ' ' && len < CR_WRAP_LEN - 1 ) {	// RWA: keep the source spacing
			word[len++] = *s++;
		}
		while ( *s && *s != ' ' && len < CR_WRAP_LEN - 1 ) {
			word[len++] = *s++;
		}
		word[len] = '\0';
		Q_strncpyz( test, out[n], sizeof( test ) );
		Q_strcat( test, sizeof( test ), word );
		if ( out[n][0] && Credits_TextWidth( l->kind, test ) > CR_INNER_W && n < CR_MAX_WRAP - 1 ) {
			n++;
			for ( i = 0; word[i] == ' '; i++ ) {
			}
			Q_strncpyz( out[n], word + i, CR_WRAP_LEN );
		} else {
			Q_strncpyz( out[n], test, CR_WRAP_LEN );
		}
	}
	for ( i = 0; i <= n; i++ ) {
		len = strlen( out[i] );
		while ( len > 0 && Credits_TextWidth( l->kind, out[i] ) > CR_INNER_W ) {
			out[i][--len] = '\0';	// RWA: last resort, never overflow
		}
	}
	return n + 1;
}

// RWA: height of one credit line after wrapping
static float Credits_EntryHeight( const creditLine_t *l ) {
	char	lines[CR_MAX_WRAP][CR_WRAP_LEN];

	return Credits_Wrap( l, lines ) * Credits_LineHeight( l->kind );
}

// RWA: scrolling credits total height
static float Credits_TotalHeight( void ) {
	float	h;
	int		i;

	h = 0;
	for ( i = 0; i < NUM_CREDIT_LINES; i++ ) {
		h += Credits_EntryHeight( &rwa_credits[i] );	// RWA: wrapped height
	}
	return h;
}

/*
=================
Credits_Scroll

RWA: manual scroll; auto scroll pauses for a moment.
=================
*/
static void Credits_Scroll( float delta ) {
	float	maxOffset;

	maxOffset = Credits_TotalHeight();
	s_credits.offset += delta;
	if ( s_credits.offset < -CR_PANEL_H ) {
		s_credits.offset = -CR_PANEL_H;
	}
	if ( s_credits.offset > maxOffset ) {
		s_credits.offset = maxOffset;
	}
	s_credits.holdUntil = uis.realtime + CR_HOLD;
}

/*
=================
UI_CreditMenu_Key
=================
*/
static sfxHandle_t UI_CreditMenu_Key( int key ) {
	if ( key & K_CHAR_FLAG ) {	// RWA: typed characters do nothing
		return 0;
	}

	switch ( key ) {
	case K_MWHEELUP:
	case K_UPARROW:
	case K_KP_UPARROW:
		Credits_Scroll( -CR_STEP );
		return 0;
	case K_MWHEELDOWN:
	case K_DOWNARROW:
	case K_KP_DOWNARROW:
		Credits_Scroll( CR_STEP );
		return 0;
	case K_PGUP:
	case K_KP_PGUP:
		Credits_Scroll( -CR_PANEL_H * 0.5f );
		return 0;
	case K_PGDN:
	case K_KP_PGDN:
		Credits_Scroll( CR_PANEL_H * 0.5f );
		return 0;
	default:
		break;
	}

	if ( s_credits.exitMode ) {
		// RWA: leaving the exit credits quits (like the stock page)
		if ( key == K_ESCAPE || key == K_ENTER || key == K_KP_ENTER || key == K_MOUSE1 || key == K_MOUSE2 ) {
			trap_Cmd_ExecuteText( EXEC_APPEND, "quit\n" );
		}
		return 0;
	}
	if ( key == K_ESCAPE || key == K_MOUSE2 ) {
		UI_PopMenu();
		return menu_out_sound;
	}
	return 0;
}

/*
===============
UI_CreditMenu_Draw
===============
*/
static void UI_CreditMenu_Draw( void ) {
	float	x, w, y, h, top, bottom, total, bar, barY;
	int		i, j, n, dt;	// RWA: j, n for wrapped lines
	char	lines[CR_MAX_WRAP][CR_WRAP_LEN];	// RWA
	const creditLine_t *l;
	float	*color;
	int		style;

	// RWA: auto scroll; loops back to the start after the last line
	dt = uis.realtime - s_credits.lastTime;
	if ( dt < 0 || dt > 200 ) {
		dt = 0;
	}
	s_credits.lastTime = uis.realtime;
	total = Credits_TotalHeight();
	if ( uis.realtime >= s_credits.holdUntil ) {
		s_credits.offset += CR_SPEED * dt * 0.001f;
		if ( s_credits.offset > total ) {
			s_credits.offset = -CR_PANEL_H;
		}
	}

	UI_RWA_DrawBanner( "CREDITS" );

	w = CR_PANEL_W;	// RWA: was 560
	x = ( SCREEN_WIDTH - w ) * 0.5f;
	top = CR_PANEL_Y;
	bottom = CR_PANEL_Y + CR_PANEL_H;
	UI_RWA_DrawPanel( x, top, w, CR_PANEL_H );

	// RWA: lines; only those fully inside the panel are drawn
	y = top + 8 - s_credits.offset;
	for ( i = 0; i < NUM_CREDIT_LINES; i++ ) {
		l = &rwa_credits[i];
		h = Credits_LineHeight( l->kind );
		n = Credits_Wrap( l, lines );	// RWA: wrapped to CR_INNER_W
		for ( j = 0; j < n; j++, y += h ) {	// RWA: one slot per screen line
			if ( l->text && y >= top + 4 && y + h <= bottom - 4 ) {
				switch ( l->kind ) {
				case CR_HEAD:
					color = rwa_headerColor;
					style = UI_CENTER | UI_SMALLFONT;
					break;
				case CR_STAR:
					color = text_color_highlight;
					style = UI_CENTER | UI_DROPSHADOW;
					break;
				case CR_NAME:
					color = color_white;
					style = UI_CENTER | UI_DROPSHADOW;
					break;
				default:
					color = rwa_hintColor;
					style = UI_CENTER;
					break;
				}
				if ( l->kind == CR_SUB ) {
					UI_DrawString( SCREEN_WIDTH / 2, y + Credits_TextOffset( l->kind ), lines[j], style | UI_SMALLFONT, color );	// RWA: wrapped line, padded slot
				} else {
					UI_DrawProportionalString( SCREEN_WIDTH / 2, y + Credits_TextOffset( l->kind ), lines[j], style, color );	// RWA: wrapped line, padded slot
				}
			}
		}
	}

	// RWA: scroll bar on the right edge of the panel
	bar = CR_PANEL_H - 16;
	barY = top + 8 + bar * ( ( s_credits.offset + CR_PANEL_H ) / ( total + CR_PANEL_H ) ) * 0.8f;
	UI_FillRect( x + w - CR_BAR_INSET, top + 8, 3, bar, rwa_panelFill );	// RWA: was x + w - 10
	UI_FillRect( x + w - CR_BAR_INSET, barY, 3, bar * 0.2f, rwa_panelEdge );	// RWA

	// RWA: hint under the panel
	UI_DrawString( SCREEN_WIDTH / 2, bottom + 10,
		s_credits.exitMode ? "Auto-scrolls  -  mouse wheel or arrow keys scroll  -  Esc quits"
			: "Auto-scrolls  -  mouse wheel or arrow keys scroll  -  Esc to go back",
		UI_CENTER | UI_SMALLFONT, rwa_hintColor );
}


/*
===============
Credits_Open

RWA: shared start of both ways in (exitMode = quit on close)
===============
*/
static void Credits_Open( qboolean exitMode ) {
	memset( &s_credits, 0, sizeof( s_credits ) );

	s_credits.exitMode = exitMode;
	s_credits.offset = 0;
	s_credits.lastTime = uis.realtime;
	s_credits.menu.draw = UI_CreditMenu_Draw;
	s_credits.menu.key = UI_CreditMenu_Key;
	s_credits.menu.fullscreen = qtrue;
	UI_PushMenu( &s_credits.menu );
}

/*
===============
UI_CreditMenu

RWA: the credits shown on exit; leaving them quits.
===============
*/
void UI_CreditMenu( void ) {
	Credits_Open( qtrue );
}

/*
===============
UI_CreditsMenu

RWA: the Credits entry on the main menu; Esc goes back.
===============
*/
void UI_CreditsMenu( void ) {
	Credits_Open( qfalse );
}
