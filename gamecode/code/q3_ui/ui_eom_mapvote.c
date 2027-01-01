/*
===========================================================================
Copyright (C) 2026 OrbitaLS2D / Pew Pew Productions
Copyright (C) 1999-2005 Id Software, Inc.

This file is part of ReQoning Wave Arena source code.

ReQoning Wave Arena source code is free software; you can redistribute it
and/or modify it under the terms of the GNU General Public License as
published by the Free Software Foundation; either version 2 of the License,
or (at your option) any later version.

ReQoning Wave Arena source code is distributed in the hope that it will be
useful, but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with ReQoning Wave Arena source code; if not, write to the Free Software
Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
===========================================================================
*/

// RWA: end-of-match pool map vote as a q3_ui menu. The levelshot is the
// button (QL-style). No QL or CPMA art is used; shots come from
// levelshots/<map> in whatever paks are installed, with menu/art/unknownmap
// as the fallback.
#include "ui_local.h"

#define ART_UNKNOWNMAP		"menu/art/unknownmap"

#define EOM_COUNT			3
// RWA: compact bottom strip so 16 players per side fit above it.
// RWA: levelshots are true 4:3 (64x48). Keep the band height in sync with
// RWA_MV_BAND in cg_scoreboard.c. Do not change uis.scale.
#define EOM_BAND_Y			384	// RWA
#define EOM_BAND_H			( SCREEN_HEIGHT - EOM_BAND_Y )	// RWA: 96
#define EOM_SHOT_W			64	// RWA: 4:3
#define EOM_SHOT_H			48	// RWA: 4:3
#define EOM_SHOT_Y			( EOM_BAND_Y + 14 )	// RWA: clear of the countdown line
#define EOM_GUTTER			44	// RWA: leaves room for the longest mode titles
#define EOM_TEXT_H			10	// RWA: height of each text line
#define EOM_TEXT_FONT		11.0f	// RWA
#define EOM_HEADER_FONT		10.0f	// RWA
#define EOM_TEXT_STEP		10	// RWA

#define ID_SHOT0			10
#define ID_SHOT1			11
#define ID_SHOT2			12

typedef struct {
	menuframework_s	menu;
	menubitmap_s	shot[EOM_COUNT];

	int				nmaps;
	char			maps[EOM_COUNT][MAX_QPATH];
	char			titles[EOM_COUNT][MAX_QPATH];
	char			shotName[EOM_COUNT][MAX_QPATH];
	char			modes[EOM_COUNT][MAX_QPATH];	// RWA: mode the slot plays in ("mode_%i")
	int				tally[EOM_COUNT];
	int				pick;		// 1-based, 0 = none
	int				left;
	qboolean		locked;		// RWA: voting closed, result shown before the map changes
} eomMapVote_t;

static eomMapVote_t	s_eom;
static qboolean	eomOpen;			// RWA: the end-of-match vote menu is up
static qboolean	eomLeaveConfirm;	// RWA: Leave Server was clicked once; a second click leaves

#define EOM_LEAVE_X 496
#define EOM_LEAVE_W 136
#define EOM_LEAVE_Y 402
#define EOM_LEAVE_H 20

// RWA: true while the end-of-match vote is running and its menu is up; the menu
// then cannot be closed, and other menus cannot replace it
qboolean UI_EomMapVoteLocked( void ) {
	uiClientState_t	cs;
	char			maps[MAX_STRING_CHARS];

	if ( !eomOpen ) {
		return qfalse;
	}
	trap_GetClientState( &cs );
	if ( cs.connState != CA_ACTIVE ) {
		return qfalse;
	}
	trap_GetConfigString( CS_MAPVOTE, maps, sizeof( maps ) );
	return maps[0] ? qtrue : qfalse;
}

qboolean UI_EomMapVoteIs( menuframework_s *menu ) {
	return menu == &s_eom.menu ? qtrue : qfalse;
}

// RWA: put the end-of-match vote menu back after something tried to close it
void UI_EomMapVoteRestore( void ) {
	int catcher;

	uis.menusp = 1;
	uis.stack[0] = &s_eom.menu;
	uis.activemenu = &s_eom.menu;
	trap_Cvar_Set( "cl_paused", "0" );
	catcher = trap_Key_GetCatcher();
	if ( !( catcher & KEYCATCH_UI ) ) {
		trap_Key_SetCatcher( catcher | KEYCATCH_UI );
	}
}

void UI_EomMapVoteReset( void ) {
	eomOpen = qfalse;
	eomLeaveConfirm = qfalse;
}

static qboolean EOM_InRect( int x, int y, int w, int h ) {
	return ( uis.cursorx >= x && uis.cursorx < x + w &&
		uis.cursory >= y && uis.cursory < y + h ) ? qtrue : qfalse;
}

// RWA: leaving is possible without closing the vote (Leave Server, twice)
static void EOM_LeaveServer( void ) {
	if ( trap_Cvar_VariableValue( "ui_practice" ) && trap_Cvar_VariableValue( "sv_running" ) ) {
		trap_Cvar_Set( "ui_practice", "0" );
		UI_PracticeRestorePool();
	}
	trap_Cmd_ExecuteText( EXEC_APPEND, "disconnect\n" );
}

static vec4_t	eom_back     = { 0.00f, 0.00f, 0.00f, 0.88f };
static vec4_t	eom_border   = { 0.85f, 0.85f, 0.85f, 1.00f };
static vec4_t	eom_focus    = { 0.35f, 0.90f, 1.00f, 1.00f };	// RWA: same cyan as text_color_highlight
static vec4_t	eom_picked   = { 1.00f, 0.85f, 0.20f, 1.00f };
static vec4_t	eom_text     = { 1.00f, 1.00f, 1.00f, 1.00f };
static vec4_t	eom_dim      = { 0.70f, 0.70f, 0.70f, 1.00f };

static int EOM_ShotX( int i ) {
	int	total;
	int	left;

	total = EOM_COUNT * EOM_SHOT_W + ( EOM_COUNT - 1 ) * EOM_GUTTER;
	left = ( SCREEN_WIDTH - total ) / 2;
	return left + i * ( EOM_SHOT_W + EOM_GUTTER );
}

// RWA: pull options, titles, tallies, and the local pick from configstrings / cvars
static qboolean EOM_ReadState( void ) {
	char	maps[MAX_STRING_CHARS];
	char	tally[MAX_STRING_CHARS];
	const char *v;
	int		i;
	int		n;

	trap_GetConfigString( CS_MAPVOTE, maps, sizeof( maps ) );
	if ( !maps[0] ) {
		s_eom.nmaps = 0;
		return qfalse;
	}
	trap_GetConfigString( CS_MAPVOTE_TALLY, tally, sizeof( tally ) );

	n = 0;
	for ( i = 0; i < EOM_COUNT; i++ ) {
		v = Info_ValueForKey( maps, va( "map_%i", i ) );
		if ( !v || !v[0] ) {
			s_eom.maps[i][0] = 0;
			s_eom.titles[i][0] = 0;
			s_eom.modes[i][0] = 0;
			s_eom.tally[i] = 0;
			continue;
		}
		Q_strncpyz( s_eom.maps[i], v, MAX_QPATH );
		v = Info_ValueForKey( maps, va( "title_%i", i ) );
		if ( v && v[0] ) {
			Q_strncpyz( s_eom.titles[i], v, MAX_QPATH );
		} else {
			Q_strncpyz( s_eom.titles[i], s_eom.maps[i], MAX_QPATH );
		}
		// RWA: the server adds " (mode)" to the title when the slot switches
		// mode; show the mode on its own line instead, so it is not clipped
		// away with the end of a long map name
		v = Info_ValueForKey( maps, va( "mode_%i", i ) );
		if ( v && v[0] ) {
			const bg_mode_t *m;
			int len = strlen( s_eom.titles[i] );
			int slen = strlen( v );
			Q_strncpyz( s_eom.modes[i], v, MAX_QPATH );
			if ( len > slen + 3 && s_eom.titles[i][len - 1] == ')'
				&& !Q_stricmp( s_eom.titles[i] + len - slen - 1, va( "%s)", v ) )
				&& !Q_strncmp( s_eom.titles[i] + len - slen - 2, " (", 2 ) ) {
				s_eom.titles[i][len - slen - 2] = 0;
			}
			for ( m = bg_modeTable; m < bg_modeTable + bg_numModes; m++ ) {
				if ( !Q_stricmp( m->name, v ) ) {
					Q_strncpyz( s_eom.modes[i], m->title, MAX_QPATH );
					break;
				}
			}
		} else {
			s_eom.modes[i][0] = 0;
		}
		v = Info_ValueForKey( tally, va( "%i", i ) );
		s_eom.tally[i] = v && v[0] ? atoi( v ) : 0;
		n++;
	}
	s_eom.nmaps = n;
	v = Info_ValueForKey( maps, "lock" );	// RWA
	s_eom.locked = ( v && atoi( v ) ) ? qtrue : qfalse;
	v = Info_ValueForKey( tally, "left" );
	if ( v && v[0] ) {
		s_eom.left = atoi( v );
	} else {
		s_eom.left = (int)trap_Cvar_VariableValue( "ui_mapVoteLeft" );
	}
	s_eom.pick = (int)trap_Cvar_VariableValue( "ui_mapVotePick" );
	if ( s_eom.pick < 0 || s_eom.pick > n ) {
		s_eom.pick = 0;
	}
	return n > 0;
}

static void EOM_ApplyShots( void ) {
	int		i;
	qboolean	clickable;

	clickable = (qboolean)( !s_eom.locked );	// RWA: spectators may vote at the end of the match too
	for ( i = 0; i < EOM_COUNT; i++ ) {
		if ( i >= s_eom.nmaps || !s_eom.maps[i][0] ) {
			s_eom.shot[i].generic.flags = QMF_LEFT_JUSTIFY | QMF_HIDDEN | QMF_INACTIVE;
			continue;
		}
		// RWA: assign flags rather than complement, to avoid a q3lcc int-to-unsigned warning.
		// Keep QMF_HASMOUSEFOCUS: wiping it every draw made Menu_DefaultKey
		// ignore MOUSE1 after the cursor had already been drawn on the shot.
		{
			int keep;
			keep = s_eom.shot[i].generic.flags & QMF_HASMOUSEFOCUS;
			s_eom.shot[i].generic.flags = QMF_LEFT_JUSTIFY | keep;
			if ( !clickable ) {
				s_eom.shot[i].generic.flags = s_eom.shot[i].generic.flags | QMF_GRAYED | QMF_INACTIVE;
			}
		}
		Com_sprintf( s_eom.shotName[i], sizeof( s_eom.shotName[i] ),
			"levelshots/%s", s_eom.maps[i] );
		if ( !s_eom.shot[i].generic.name || Q_stricmp( s_eom.shot[i].generic.name, s_eom.shotName[i] ) ) {
			s_eom.shot[i].generic.name = s_eom.shotName[i];
			s_eom.shot[i].shader = 0;	// RWA: reload when the offered map changes
		}
		s_eom.shot[i].errorpic = ART_UNKNOWNMAP;
	}
}

static void EOM_CastVote( int choice ) {
	if ( s_eom.locked ) {
		return;	// RWA: voting closed
	}
	if ( choice < 1 || choice > s_eom.nmaps ) {
		return;
	}
	s_eom.pick = choice;
	trap_Cvar_Set( "ui_mapVotePick", va( "%i", choice ) );
	// RWA: prefix with cmd so the engine forwards this as a client
	// command. A bare "vote N" was executed as chat (say "vote N")
	// instead of reaching Cmd_Vote_f, so the tally never moved.
	trap_Cmd_ExecuteText( EXEC_APPEND, va( "cmd vote %i\n", choice ) );
}

static void EOM_ShotEvent( void *ptr, int event ) {
	int	id;

	if ( event != QM_ACTIVATED ) {
		return;
	}
	id = ( (menucommon_s *)ptr )->id;
	if ( id >= ID_SHOT0 && id <= ID_SHOT2 ) {
		EOM_CastVote( id - ID_SHOT0 + 1 );
	}
}

static void EOM_DrawBorder( int x, int y, int w, int h, vec4_t color ) {
	UI_FillRect( x - 2, y - 2, w + 4, 2, color );
	UI_FillRect( x - 2, y + h, w + 4, 2, color );
	UI_FillRect( x - 2, y - 2, 2, h + 4, color );
	UI_FillRect( x + w, y - 2, 2, h + 4, color );
}

static void EOM_MenuDraw( void ) {
	int		i, x, y, sec;
	const char	*s;
	void		*cur;
	vec4_t		*border;

	if ( !EOM_ReadState() ) {
		// RWA: vote ended or the map changed
		if ( uis.activemenu == &s_eom.menu ) {
			eomOpen = qfalse;
			UI_PopMenu();
		}
		return;
	}
	EOM_ApplyShots();

	// RWA: solid dark backing so titles and counts stay readable on any map
	UI_FillRect( 0, EOM_BAND_Y, SCREEN_WIDTH, EOM_BAND_H, eom_back );

	sec = s_eom.left;
	if ( sec < 0 ) {
		sec = 0;
	}
	// RWA: always show the countdown while the vote is up, including 0.
	// Spectators can vote at the end of the match (like QL).
	if ( s_eom.locked ) {
		s = va( "Voting closed.  Next map in %is.", sec );
	} else {
		// RWA: 1-N matches the number of cards actually on the ballot
		s = va( "Vote: %is left.  Click or press 1-%i.", sec, s_eom.nmaps );
	}
	UI_DrawCenteredSizedString( SCREEN_WIDTH / 2, EOM_BAND_Y + 1, EOM_TEXT_H, EOM_HEADER_FONT, s,
		s_eom.locked ? eom_dim : eom_text );

	Menu_Draw( &s_eom.menu );

	cur = Menu_ItemAtCursor( &s_eom.menu );
	for ( i = 0; i < s_eom.nmaps; i++ ) {
		x = EOM_ShotX( i );
		y = EOM_SHOT_Y;
		border = &eom_border;
		if ( s_eom.pick == i + 1 ) {
			border = &eom_picked;
		} else if ( cur == (void *)&s_eom.shot[i] ) {
			border = &eom_focus;
		}
		EOM_DrawBorder( x, y, EOM_SHOT_W, EOM_SHOT_H, *border );

		s = s_eom.titles[i][0] ? s_eom.titles[i] : s_eom.maps[i];
		// RWA: clip long titles to the card width so names never overlap
		{
			static char	clip[EOM_COUNT][MAX_QPATH];
			int			maxW = EOM_SHOT_W + EOM_GUTTER - 4;
			Q_strncpyz( clip[i], s, sizeof( clip[i] ) );
			Q_CleanStr( clip[i] );
			while ( clip[i][0] && UI_SizedStringWidth( clip[i], EOM_TEXT_FONT ) > maxW ) {
				clip[i][strlen( clip[i] ) - 1] = 0;
			}
			s = clip[i];
		}
		UI_DrawCenteredSizedString( x + EOM_SHOT_W / 2, y + EOM_SHOT_H + 3, EOM_TEXT_H, EOM_TEXT_FONT, s,
			s_eom.locked ? eom_dim : eom_text );
		UI_DrawCenteredSizedString( x + EOM_SHOT_W / 2, y + EOM_SHOT_H + 3 + EOM_TEXT_STEP, EOM_TEXT_H, EOM_TEXT_FONT,
			va( "Votes: %i", s_eom.tally[i] ),
			s_eom.pick == i + 1 ? eom_picked : eom_text );
		// RWA: mode on its own line under the votes, clipped to the card width
		if ( s_eom.modes[i][0] ) {
			static char	mclip[EOM_COUNT][MAX_QPATH];
			int			maxW = EOM_SHOT_W + EOM_GUTTER - 4;
			Q_strncpyz( mclip[i], s_eom.modes[i], sizeof( mclip[i] ) );
			while ( mclip[i][0] && UI_SizedStringWidth( mclip[i], EOM_TEXT_FONT ) > maxW ) {
				mclip[i][strlen( mclip[i] ) - 1] = 0;
			}
			UI_DrawCenteredSizedString( x + EOM_SHOT_W / 2, y + EOM_SHOT_H + 3 + 2 * EOM_TEXT_STEP,
				EOM_TEXT_H, EOM_TEXT_FONT, mclip[i], eom_focus );
		}
	}

	// RWA: leaving is possible without closing the vote
	EOM_DrawBorder( EOM_LEAVE_X, EOM_LEAVE_Y, EOM_LEAVE_W, EOM_LEAVE_H,
		EOM_InRect( EOM_LEAVE_X, EOM_LEAVE_Y, EOM_LEAVE_W, EOM_LEAVE_H ) ? eom_focus : eom_border );
	UI_DrawCenteredSizedString( EOM_LEAVE_X + EOM_LEAVE_W / 2, EOM_LEAVE_Y + 5, EOM_TEXT_H, EOM_TEXT_FONT,
		eomLeaveConfirm ? "Click again to leave" : "Leave Server", eom_text );
	// RWA: draw the end-of-match stats panel again, on top of this vote.
	// cgame draws it before the UI, so otherwise the vote covers its bottom.
	trap_Cmd_ExecuteText( EXEC_NOW, "rwa_drawstatsoverlay\n" );
}

/*
=================
EOM_StatsOverlayUp

RWA: true while the end-of-match stats panel is up (cgame publishes
ui_wstatsOverlay). While it is up, a click or Esc dismisses the panel
and leaves the vote open.
=================
*/
static qboolean EOM_StatsOverlayUp( void ) {
	return trap_Cvar_VariableValue( "ui_wstatsOverlay" ) != 0 ? qtrue : qfalse;
}

static void EOM_DismissStatsOverlay( void ) {
	trap_Cvar_Set( "ui_wstatsDismiss", "1" );
	trap_Cvar_Set( "ui_wstatsOverlay", "0" );	// RWA: a second click or Esc reaches the vote right away
}

static sfxHandle_t EOM_MenuKey( int key ) {
	int	i, x, y;

	// RWA: while the stats panel is on top, a click (any mouse button) or Esc
	// only dismisses the panel; it does not vote or close the menu
	if ( EOM_StatsOverlayUp() ) {
		if ( key == K_MOUSE1 || key == K_MOUSE2 || key == K_MOUSE3 || key == K_MOUSE4 || key == K_MOUSE5
			|| key == K_ESCAPE ) {
			EOM_DismissStatsOverlay();
			return menu_out_sound;
		}
	}

	// RWA: Esc opens the normal in-game menu (the Practice one in Practice)
	// over the vote; closing that menu brings the vote back (UI_PopMenu).
	// The vote itself still cannot be closed while it is running.
	if ( key == K_ESCAPE ) {
		eomLeaveConfirm = qfalse;
		uiEomAllowInGameMenu = qtrue;
		UI_InGameMenu();
		uiEomAllowInGameMenu = qfalse;
		return menu_out_sound;
	}

	// RWA: controller back/start and right click only dismiss the stats panel
	// above; the vote stays until the map changes
	if ( key == K_MOUSE2 || key == K_PAD0_B || key == K_PAD0_START ) {
		eomLeaveConfirm = qfalse;
		return menu_null_sound;
	}

	if ( key == K_MOUSE1 || key == K_MOUSE3 ) {
		if ( EOM_InRect( EOM_LEAVE_X, EOM_LEAVE_Y, EOM_LEAVE_W, EOM_LEAVE_H ) ) {
			if ( eomLeaveConfirm ) {
				EOM_LeaveServer();
			} else {
				eomLeaveConfirm = qtrue;
			}
			return menu_move_sound;
		}
		eomLeaveConfirm = qfalse;
	}

	// RWA: hit-test the levelshot rects ourselves so a click still
	// votes if QMF_HASMOUSEFOCUS was cleared or bitmap bounds are stale
	if ( ( key == K_MOUSE1 || key == K_MOUSE3 ) && !s_eom.locked ) {	// RWA: spectators may vote too
		for ( i = 0; i < s_eom.nmaps; i++ ) {
			x = EOM_ShotX( i );
			y = EOM_SHOT_Y;
			// RWA: 4px slop, matching the drawn border (x-2,y-2).
			if ( uis.cursorx >= x - 4 && uis.cursorx < x + EOM_SHOT_W + 4
				&& uis.cursory >= y - 4 && uis.cursory < y + EOM_SHOT_H + 4 ) {
				EOM_CastVote( i + 1 );
				return menu_move_sound;
			}
		}
	}
	if ( !s_eom.locked ) {	// RWA: spectators may vote too
		if ( key == '1' ) {
			EOM_CastVote( 1 );
			return menu_move_sound;
		}
		if ( key == '2' ) {
			EOM_CastVote( 2 );
			return menu_move_sound;
		}
		if ( key == '3' ) {
			EOM_CastVote( 3 );
			return menu_move_sound;
		}
	}
	return Menu_DefaultKey( &s_eom.menu, key );
}

static void EOM_MenuInit( void ) {
	int	i, x;

	memset( &s_eom, 0, sizeof( s_eom ) );
	eomLeaveConfirm = qfalse;
	s_eom.menu.fullscreen = qfalse;	// RWA: keep the intermission scoreboard visible
	s_eom.menu.wrapAround = qtrue;
	s_eom.menu.draw = EOM_MenuDraw;
	s_eom.menu.key = EOM_MenuKey;

	for ( i = 0; i < EOM_COUNT; i++ ) {
		x = EOM_ShotX( i );
		s_eom.shot[i].generic.type			= MTYPE_BITMAP;
		// RWA: no QMF_HIGHLIGHT_IF_FOCUS — that draws focusshader (0) over the shot
		s_eom.shot[i].generic.flags			= QMF_LEFT_JUSTIFY;
		s_eom.shot[i].generic.id			= ID_SHOT0 + i;
		s_eom.shot[i].generic.x				= x;
		s_eom.shot[i].generic.y				= EOM_SHOT_Y;
		s_eom.shot[i].generic.callback		= EOM_ShotEvent;
		s_eom.shot[i].generic.name			= ART_UNKNOWNMAP;
		s_eom.shot[i].errorpic				= ART_UNKNOWNMAP;
		s_eom.shot[i].width					= EOM_SHOT_W;
		s_eom.shot[i].height				= EOM_SHOT_H;
		Menu_AddItem( &s_eom.menu, &s_eom.shot[i] );
	}
}

/*
=================
UI_EomMapVote_f

RWA: open (or re-open) the end-of-match map vote menu. It stays open
until the vote ends. Named mapvotemenu so /mapvote N still
reaches the game as a vote alias.
=================
*/
void UI_EomMapVote_f( void ) {
	if ( !EOM_ReadState() ) {
		return;
	}
	if ( uis.activemenu == &s_eom.menu ) {
		return;
	}
	// RWA: always re-init so a later vote reloads levelshot shaders
	EOM_MenuInit();
	EOM_ApplyShots();
	eomOpen = qfalse;
	UI_PushMenu( &s_eom.menu );
	eomOpen = qtrue;
}
