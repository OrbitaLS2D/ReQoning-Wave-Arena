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

// RWA: Practice. One screen: a grid of the modes that can be played offline
// against bots, a bot skill pick (1-5 or Random) and Fight. Fight builds a
// Start Server script (ui_startserver_script.c) for that mode: random maps
// from the mode's map pool, no map repeats until the pool is used up, the
// mode's preset limits, and the mode's normal number of bots. The human
// joins straight away. Custom games go through Multiplayer > Create.

#include "ui_local.h"
#include "ui_startserver_q3.h"

#define ART_BACK0			"menu/art/back_0"
#define ART_BACK1			"menu/art/back_1"
#define ART_FIGHT0			"menu/art/fight_0"
#define ART_FIGHT1			"menu/art/fight_1"

#define PRACTICE_MAXMODES	RWA_MODE_TABLE_ROWS
// RWA: categorized grid: one row per category (FFA, DUEL, TEAM, CTF, FREEZE),
// up to 4 icon tiles per row, a left-aligned category label before the tiles.
// Sized so all 5 rows (17 Practice modes) fit between the header line and the
// summary line; rows whose modes are all not available yet are left out and
// the rows that are shown are centered in that space.
#define PRACTICE_COLS		4
#define PRACTICE_MAXROWS	5
#define PRACTICE_TILE_W		134
#define PRACTICE_TILE_H		34		// picture part of a tile
#define PRACTICE_LABEL_H	18		// name strip under the picture
#define PRACTICE_GAP_X		8
#define PRACTICE_GAP_Y		6
#define PRACTICE_AREA_TOP	54		// first pixel under the header line (y 47..48)
#define PRACTICE_AREA_BOTTOM	352	// last pixel above the summary line (y 356)
#define PRACTICE_CAT_X		10		// category labels
#define PRACTICE_TILES_X	66		// first tile column
#define PRACTICE_ICON		30		// mode icon inside a tile
#define PRACTICE_SKILL_Y	378
#define PRACTICE_SKILL_SIZE	32
#define PRACTICE_RANDOM_W	84
#define PRACTICE_RANDOM		0		// ui_practiceSkill value for Random

#define ID_PRACTICE_BACK	10
#define ID_PRACTICE_FIGHT	11
#define ID_PRACTICE_SKILL	20		// 20 = Random, 21..25 = skill 1..5
#define ID_PRACTICE_TILE	40		// + tile index
#define ID_PRACTICE_RULESET	60		// RWA: ruleset spin control
#define PRACTICE_RULESET_Y	414	// RWA: under the bot skill row

// RWA: tile name and bot count for each practice mode. The bot count gives
// the mode's normal size with the human: 1v1, 2v2, 8-player FFA, 4v4 teams.
// mt (ReQ1v1) has no Practice tile: offline it is the same as 1v1.
typedef struct {
	const char	*mode;		// bg_modeTable name
	const char	*label;		// tile name
	int			bots;
	int			row;		// RWA: category row (practice_categories)
} practiceMode_t;

static const char *practice_categories[PRACTICE_MAXROWS] = {
	"FFA", "DUEL", "TEAM", "CTF", "FREEZE"
};

static const practiceMode_t practice_modes[] = {
	// RWA: FFA
	{ "ffa",		"Free For All",			7, 0 },
	{ "iffa",		"Instagib FFA",			7, 0 },
	// RWA: Infected hidden for now (dropped; to be rethought). Uncomment to bring the tile back.
	// { "infected",	"Infected",				7, 0 },
	// RWA: DUEL
	{ "1v1",		"Duel",					1, 1 },
	{ "2v2",		"2v2 Duel",				3, 1 },
	{ "ta",			"Tourney Arena",		1, 1 },
	// RWA: TEAM
	{ "tdm",		"Team Deathmatch",		7, 2 },
	{ "itdm",		"Instagib TDM",			7, 2 },
	{ "ca",			"Clan Arena",			7, 2 },
	{ "rwa",		"ReQoning Arena",		5, 2 },
	// RWA: CTF
	{ "ctf",		"Capture the Flag",		7, 3 },
	{ "rctf",		"ReQoning CTF",			7, 3 },
	{ "1fctf",		"One Flag CTF",			7, 3 },
	{ "ictf",		"Instagib CTF",			7, 3 },
	// RWA: FREEZE
	{ "ft",			"Freeze Tag",			7, 4 },
	{ "ift",		"Insta Freeze Tag",		7, 4 },	// RWA: "Instagib Freeze Tag" is too wide for a tile
	{ "rft",		"ReQoning Freeze",		7, 4 },
	{ "rfa",		"Freeze Arena",			7, 4 }	// RWA: Freeze Arena brought back
};
static const int practice_numModes = sizeof( practice_modes ) / sizeof( practice_modes[0] );

static const char *practice_skillNames[] = {
	"Random skill (never Nightmare)",	// RWA: shorter so the summary line fits the screen
	"I Can Win",
	"Bring It On",
	"Hurt Me Plenty",
	"Hardcore",
	"Nightmare!"
};

typedef struct {
	menuframework_s	menu;

	menubitmap_s	tiles[PRACTICE_MAXMODES];
	const practiceMode_t	*tileMode[PRACTICE_MAXMODES];
	int				tileTable[PRACTICE_MAXMODES];	// index into bg_modeTable
	int				numTiles;
	int				rowY[PRACTICE_MAXROWS];		// RWA: top of each shown category row, -1 = not shown

	menubitmap_s	skills[MAX_SKILL + 1];	// [0] = Random

	menubitmap_s	back;
	menubitmap_s	fight;

	menulist_s		ruleset;	// RWA: VQ3 / Team Arena, only for modes that follow g_ruleset

	int				selected;		// tile
	int				skill;			// 0 = Random, 1..5
	char			error[64];
} practiceMenu_t;

static practiceMenu_t s_practice;

// RWA: ruleset choices, same wording as the in-game Ruleset vote
static const char *practice_rulesetItems[] = {
	"VQ3",
	"Team Arena",
	NULL
};


/*
=================
Practice_Fight

Fills the Start Server script data for the picked mode and runs it.
=================
*/
static void Practice_Fight( void ) {
	const bg_mode_t			*m;
	const practiceMode_t	*p;
	int						idx;

	if ( s_practice.selected < 0 || s_practice.selected >= s_practice.numTiles ) {
		return;
	}

	idx = s_practice.tileTable[ s_practice.selected ];
	m = &bg_modeTable[ idx ];
	p = s_practice.tileMode[ s_practice.selected ];

	trap_Cvar_Set( "ui_practiceMode", m->name );
	trap_Cvar_SetValue( "ui_practiceSkill", s_practice.skill );

	// RWA: remember the server's pool settings once, so leaving Practice can put them back
	if ( !trap_Cvar_VariableValue( "ui_practicePoolSaved" ) ) {
		char	saved[MAX_CVAR_VALUE_STRING];

		trap_Cvar_VariableStringBuffer( "server_mapPoolFile", saved, sizeof( saved ) );
		trap_Cvar_Set( "ui_practiceSavedPool", saved );
		trap_Cvar_VariableStringBuffer( "server_rotation", saved, sizeof( saved ) );
		trap_Cvar_Set( "ui_practiceSavedRotation", saved );
		trap_Cvar_Set( "ui_practicePoolSaved", "1" );
	}

	// offline game: start from the saved Start Server data, then set
	// everything Practice decides
	StartServer_InitScriptData( qfalse );
	StartServer_LoadScriptDataFromType( m->gametype );
	s_scriptdata.mode = idx;
	s_scriptdata.practice = qtrue;
	s_scriptdata.practiceRandomSkill = ( s_practice.skill == PRACTICE_RANDOM );

	// RWA: maps: the chosen mode's map pool (mappool_<mode>.txt), installed
	// maps with bot support only, in random order
	s_scriptdata.map.num_maps = 0;
	s_scriptdata.map.listSource = MAP_MS_RANDOM;
	s_scriptdata.map.SourceCount = MAX_NUMMAPS;
	s_scriptdata.map.SourceType = MAP_RND_ANY;
	s_scriptdata.map.Repeat = qtrue;
	s_scriptdata.map.fragLimitType = MAP_LT_DEFAULT;
	s_scriptdata.map.timeLimitType = MAP_LT_DEFAULT;
	s_scriptdata.map.timeLimit = m->timelimit;
	if ( m->roundBased ) {
		s_scriptdata.map.fragLimit = m->roundLimit;
	} else if ( RWA_GT_CAPTURELIMITED( m->gametype ) ) {
		s_scriptdata.map.fragLimit = m->capturelimit;
	} else {
		s_scriptdata.map.fragLimit = m->fraglimit;
	}

	// bots: random bots, one skill (or a random one per pair, see
	// StartServer_WriteBotList), never changed between maps
	s_scriptdata.bot.typeSelect = BOTTYPE_RANDOM;
	s_scriptdata.bot.numberBots = p->bots;
	s_scriptdata.bot.numberOpen = 0;
	s_scriptdata.bot.joinAs = 0;
	s_scriptdata.bot.changeBots = BOTCHANGE_NEVER;
	s_scriptdata.bot.skillType = BOTSKILL_SAME;
	s_scriptdata.bot.skillBias = SKILLBIAS_NONE;
	s_scriptdata.bot.teamSwapped = qfalse;
	s_scriptdata.bot.globalSkill.range = qfalse;
	// RWA: Start Server stores skill 0-based (0..4) and StartServer_GetBotSkill
	// adds 1, so pass the chosen skill minus one (Practice skill 3 used to add bots at 4)
	s_scriptdata.bot.globalSkill.value = ( ( s_practice.skill == PRACTICE_RANDOM ) ? 3 : s_practice.skill ) - 1;
	s_scriptdata.bot.globalSkill.low = s_scriptdata.bot.globalSkill.value;
	s_scriptdata.bot.globalSkill.high = s_scriptdata.bot.globalSkill.value;

	s_scriptdata.server.dedicatedServer = SRVDED_OFF;

	// RWA: ruleset picked on this screen (modes that follow g_ruleset only)
	UI_RWA_ApplyRuleset( m->name );

	if ( !StartServer_CreateServer( NULL ) ) {
		Q_strncpyz( s_practice.error, "No maps with bot support for this mode", sizeof( s_practice.error ) );
		return;
	}
	s_practice.error[0] = '\0';
}

/*
=================
Practice_RulesetEvent

RWA: remember the picked ruleset
=================
*/
static void Practice_RulesetEvent( void *ptr, int event ) {
	if ( event != QM_ACTIVATED ) {
		return;
	}
	UI_RWA_SetRulesetChoice( s_practice.ruleset.curvalue );
}

/*
=================
Practice_UpdateRuleset

RWA: show the ruleset choice only for the modes that follow g_ruleset
=================
*/
static void Practice_UpdateRuleset( void ) {
	const char	*mode = NULL;

	if ( s_practice.selected >= 0 && s_practice.selected < s_practice.numTiles ) {
		mode = bg_modeTable[ s_practice.tileTable[ s_practice.selected ] ].name;
	}
	if ( UI_RWA_ModeFollowsRuleset( mode ) ) {
		s_practice.ruleset.generic.flags &= ~( QMF_HIDDEN | QMF_INACTIVE );
	} else {
		s_practice.ruleset.generic.flags |= QMF_HIDDEN | QMF_INACTIVE;
	}
}

/*
=================
Practice_Event
=================
*/
static void Practice_Event( void *ptr, int event ) {
	int id;

	if ( event != QM_ACTIVATED ) {
		return;
	}

	id = ( (menucommon_s *)ptr )->id;
	if ( id >= ID_PRACTICE_TILE && id < ID_PRACTICE_TILE + s_practice.numTiles ) {
		// RWA: clicking (or Enter on) a mode tile only picks that mode; the
		// match starts from the Fight button, never from the tile itself
		s_practice.selected = id - ID_PRACTICE_TILE;
		s_practice.error[0] = '\0';
		Practice_UpdateRuleset();	// RWA
		return;
	}
	if ( id >= ID_PRACTICE_SKILL && id <= ID_PRACTICE_SKILL + MAX_SKILL ) {
		s_practice.skill = id - ID_PRACTICE_SKILL;
		return;
	}

	switch ( id ) {
	case ID_PRACTICE_BACK:
		UI_PopMenu();
		break;

	case ID_PRACTICE_FIGHT:
		Practice_Fight();
		break;
	}
}

/*
=================
Practice_DrawTile
=================
*/
static void Practice_DrawTile( void *self ) {
	menubitmap_s	*b;
	int				tile;
	float			x, y;
	qboolean		focus, picked;
	const char		*icon;
	const char		*label;
	int				style;
	float			*edge;

	b = (menubitmap_s *)self;
	tile = b->generic.id - ID_PRACTICE_TILE;
	x = b->generic.x;
	y = b->generic.y;
	focus = ( Menu_ItemAtCursor( &s_practice.menu ) == self );
	picked = ( tile == s_practice.selected );

	// picture area: dark panel, the gametype icon, a rail mark for instagib
	UI_FillRect( x, y, PRACTICE_TILE_W, PRACTICE_TILE_H, rwa_panelFill );
	icon = StartServer_MapIconFromType( bg_modeTable[ s_practice.tileTable[tile] ].gametype, qfalse );
	if ( icon ) {
		UI_DrawNamedPic( x + ( PRACTICE_TILE_W - PRACTICE_ICON ) / 2, y + ( PRACTICE_TILE_H - PRACTICE_ICON ) / 2,
			PRACTICE_ICON, PRACTICE_ICON, icon );
	}
	// RWA: no badges on the tiles (the "RQ" mark on ReQoning CTF and the
	// instagib rail marks were removed)

	edge = rwa_panelEdge;
	if ( picked || focus ) {
		edge = rwa_headerColor;
	}
	UI_DrawRect( x, y, PRACTICE_TILE_W, PRACTICE_TILE_H, edge );
	if ( picked ) {
		UI_DrawRect( x + 1, y + 1, PRACTICE_TILE_W - 2, PRACTICE_TILE_H - 2, edge );
	}

	// RWA: name under the picture in the plain small font (8 px per char), so
	// every name fits the 134 px tile; the widest is "Capture the Flag" (128 px)
	label = s_practice.tileMode[tile]->label;
	style = UI_CENTER | UI_SMALLFONT;
	if ( focus ) {
		style |= UI_PULSE;
	}
	UI_DrawString( x + PRACTICE_TILE_W / 2, y + PRACTICE_TILE_H + 1, label, style,
		( picked || focus ) ? rwa_headerColor : color_white );
}

/*
=================
Practice_DrawSkill
=================
*/
static void Practice_DrawSkill( void *self ) {
	menubitmap_s	*b;
	int				skill;
	int				style;
	qboolean		focus, picked;
	float			*edge;

	b = (menubitmap_s *)self;
	skill = b->generic.id - ID_PRACTICE_SKILL;
	focus = ( Menu_ItemAtCursor( &s_practice.menu ) == self );
	picked = ( skill == s_practice.skill );

	UI_FillRect( b->generic.x, b->generic.y, b->width, b->height, rwa_panelFill );
	if ( skill == PRACTICE_RANDOM ) {
		style = UI_CENTER | UI_SMALLFONT;
		if ( focus ) {
			style |= UI_PULSE;
		}
		UI_DrawString( b->generic.x + b->width / 2, b->generic.y + ( b->height - SMALLCHAR_HEIGHT ) / 2,
			"RANDOM", style,
			( picked || focus ) ? rwa_headerColor : color_white );
	} else {
		UI_DrawNamedPic( b->generic.x + 2, b->generic.y + 2, b->width - 4, b->height - 4, va( "menu/art/skill%i", skill ) );
	}

	edge = ( picked || focus ) ? rwa_headerColor : rwa_panelEdge;
	UI_DrawRect( b->generic.x, b->generic.y, b->width, b->height, edge );
	if ( picked ) {
		UI_DrawRect( b->generic.x + 1, b->generic.y + 1, b->width - 2, b->height - 2, edge );
	}
}

/*
=================
Practice_MenuDraw
=================
*/
static void Practice_MenuDraw( void ) {
	const bg_mode_t			*m;
	const practiceMode_t	*p;
	char					limits[64];
	int						skill;

	int						r;

	UI_RWA_DrawBanner( "PRACTICE" );

	// RWA: category label at the left of each shown row, centered on the tile picture
	for ( r = 0; r < PRACTICE_MAXROWS; r++ ) {
		if ( s_practice.rowY[r] >= 0 ) {
			UI_DrawString( PRACTICE_CAT_X, s_practice.rowY[r] + ( PRACTICE_TILE_H - SMALLCHAR_HEIGHT ) / 2,
				practice_categories[r], UI_LEFT | UI_SMALLFONT, rwa_headerColor );
		}
	}

	UI_DrawProportionalString( s_practice.skills[1].generic.x - 12, PRACTICE_SKILL_Y + 8, "BOT SKILL",
		UI_RIGHT | UI_SMALLFONT, color_white );

	Menu_Draw( &s_practice.menu );

	// the picked mode and skill, or why Fight did not start
	if ( s_practice.error[0] ) {
		UI_DrawString( SCREEN_WIDTH / 2, PRACTICE_SKILL_Y - 22, s_practice.error, UI_CENTER | UI_SMALLFONT, color_red );
	} else if ( s_practice.selected >= 0 && s_practice.selected < s_practice.numTiles ) {
		m = &bg_modeTable[ s_practice.tileTable[ s_practice.selected ] ];
		p = s_practice.tileMode[ s_practice.selected ];
		if ( m->roundBased ) {
			if ( m->timelimit ) {
				Com_sprintf( limits, sizeof( limits ), "%i min, %i rounds", m->timelimit, m->roundLimit );
			} else {
				Com_sprintf( limits, sizeof( limits ), "%i rounds", m->roundLimit );
			}
		} else if ( RWA_GT_CAPTURELIMITED( m->gametype ) ) {
			Com_sprintf( limits, sizeof( limits ), "%i min, %i caps", m->timelimit, m->capturelimit );
		} else if ( m->fraglimit ) {
			Com_sprintf( limits, sizeof( limits ), "%i min, %i frags", m->timelimit, m->fraglimit );
		} else {
			Com_sprintf( limits, sizeof( limits ), "%i min", m->timelimit );
		}
		skill = s_practice.skill;
		if ( skill < 0 || skill > MAX_SKILL ) {
			skill = 3;
		}
		UI_DrawString( SCREEN_WIDTH / 2, PRACTICE_SKILL_Y - 22,
			va( "%s - %i bot%s - %s - %s", m->title, p->bots, p->bots == 1 ? "" : "s", limits, practice_skillNames[skill] ),
			UI_CENTER | UI_SMALLFONT, rwa_hintColor );
	}
}

/*
=================
Practice_MenuKey
=================
*/
static sfxHandle_t Practice_MenuKey( int key ) {
	if ( key == K_MOUSE2 || key == K_ESCAPE ) {
		UI_PopMenu();
		return menu_out_sound;
	}
	return Menu_DefaultKey( &s_practice.menu, key );
}

/*
=================
UI_PracticeMenu_Cache
=================
*/
void UI_PracticeMenu_Cache( void ) {
	int i;

	trap_R_RegisterShaderNoMip( ART_BACK0 );
	trap_R_RegisterShaderNoMip( ART_BACK1 );
	trap_R_RegisterShaderNoMip( ART_FIGHT0 );
	trap_R_RegisterShaderNoMip( ART_FIGHT1 );
	for ( i = 1; i <= MAX_SKILL; i++ ) {
		trap_R_RegisterShaderNoMip( va( "menu/art/skill%i", i ) );
	}
}

/*
=================
Practice_InitButton

A tile or skill button: owner drawn, hit box set here.
=================
*/
static void Practice_InitButton( menubitmap_s *b, int id, float x, float y, int w, int h, void (*draw)( void *self ) ) {
	b->generic.type = MTYPE_BITMAP;
	b->generic.flags = QMF_LEFT_JUSTIFY | QMF_NODEFAULTINIT;
	b->generic.id = id;
	b->generic.callback = Practice_Event;
	b->generic.ownerdraw = draw;
	b->generic.x = x;
	b->generic.y = y;
	b->width = w;
	b->height = h;
	b->generic.left = x;
	b->generic.top = y;
	b->generic.right = x + w;
	b->generic.bottom = y + h;
	Menu_AddItem( &s_practice.menu, b );
}

/*
=================
UI_PracticeMenu
=================
*/
void UI_PracticeMenu( void ) {
	int				i, n, skill, r, rows, pitch, y0;
	float			x;
	const bg_mode_t	*m;
	char			saved[MAX_QPATH];

	memset( &s_practice, 0, sizeof( s_practice ) );
	UI_PracticeMenu_Cache();

	s_practice.menu.wrapAround = qtrue;
	s_practice.menu.fullscreen = qtrue;
	s_practice.menu.draw = Practice_MenuDraw;
	s_practice.menu.key = Practice_MenuKey;

	trap_Cvar_VariableStringBuffer( "ui_practiceMode", saved, sizeof( saved ) );
	s_practice.skill = (int)Com_Clamp( 0, MAX_SKILL, trap_Cvar_VariableValue( "ui_practiceSkill" ) );

	// tiles: practice modes that are built (available) in this version,
	// in category order (practice_modes is grouped by row)
	n = 0;
	for ( i = 0; i < practice_numModes && n < PRACTICE_MAXMODES; i++ ) {
		m = BG_ModeForName( practice_modes[i].mode );
		if ( !m || !m->available ) {
			continue;
		}
		s_practice.tileMode[n] = &practice_modes[i];
		s_practice.tileTable[n] = m - bg_modeTable;
		if ( !Q_stricmp( saved, m->name ) ) {
			s_practice.selected = n;
		}
		n++;
	}
	s_practice.numTiles = n;

	// RWA: rows that have at least one available mode, centered in the grid area
	rows = 0;
	for ( r = 0; r < PRACTICE_MAXROWS; r++ ) {
		s_practice.rowY[r] = -1;
		for ( i = 0; i < n; i++ ) {
			if ( s_practice.tileMode[i]->row == r ) {
				rows++;
				break;
			}
		}
	}
	pitch = PRACTICE_TILE_H + PRACTICE_LABEL_H + PRACTICE_GAP_Y;
	y0 = PRACTICE_AREA_TOP + ( PRACTICE_AREA_BOTTOM - PRACTICE_AREA_TOP
		- ( rows * pitch - PRACTICE_GAP_Y ) ) / 2;
	rows = 0;
	for ( r = 0; r < PRACTICE_MAXROWS; r++ ) {
		int col = 0;

		for ( i = 0; i < n; i++ ) {
			if ( s_practice.tileMode[i]->row != r ) {
				continue;
			}
			if ( s_practice.rowY[r] < 0 ) {
				s_practice.rowY[r] = y0 + rows * pitch;
				rows++;
			}
			Practice_InitButton( &s_practice.tiles[i], ID_PRACTICE_TILE + i,
				PRACTICE_TILES_X + col * ( PRACTICE_TILE_W + PRACTICE_GAP_X ), s_practice.rowY[r],
				PRACTICE_TILE_W, PRACTICE_TILE_H + PRACTICE_LABEL_H, Practice_DrawTile );
			col++;
		}
	}

	// skill: 1..5 then Random, under the grid (room for the label on the left)
	x = SCREEN_WIDTH / 2 - ( MAX_SKILL * ( PRACTICE_SKILL_SIZE + 6 ) + PRACTICE_RANDOM_W ) / 2 + 40;
	for ( i = 1; i <= MAX_SKILL + 1; i++ ) {
		skill = ( i <= MAX_SKILL ) ? i : PRACTICE_RANDOM;
		Practice_InitButton( &s_practice.skills[skill], ID_PRACTICE_SKILL + skill, x, PRACTICE_SKILL_Y,
			( skill == PRACTICE_RANDOM ) ? PRACTICE_RANDOM_W : PRACTICE_SKILL_SIZE, PRACTICE_SKILL_SIZE, Practice_DrawSkill );
		x += s_practice.skills[skill].width + 6;
	}

	s_practice.back.generic.type = MTYPE_BITMAP;
	s_practice.back.generic.name = ART_BACK0;
	s_practice.back.generic.flags = QMF_LEFT_JUSTIFY | QMF_PULSEIFFOCUS;
	s_practice.back.generic.callback = Practice_Event;
	s_practice.back.generic.id = ID_PRACTICE_BACK;
	s_practice.back.generic.x = 0;
	s_practice.back.generic.y = 480 - 64;
	s_practice.back.width = 128;
	s_practice.back.height = 64;
	s_practice.back.focuspic = ART_BACK1;
	Menu_AddItem( &s_practice.menu, &s_practice.back );

	s_practice.fight.generic.type = MTYPE_BITMAP;
	s_practice.fight.generic.name = ART_FIGHT0;
	s_practice.fight.generic.flags = QMF_RIGHT_JUSTIFY | QMF_PULSEIFFOCUS;
	s_practice.fight.generic.callback = Practice_Event;
	s_practice.fight.generic.id = ID_PRACTICE_FIGHT;
	s_practice.fight.generic.x = 640;
	s_practice.fight.generic.y = 480 - 64;
	s_practice.fight.width = 128;
	s_practice.fight.height = 64;
	s_practice.fight.focuspic = ART_FIGHT1;
	Menu_AddItem( &s_practice.menu, &s_practice.fight );

	// RWA: ruleset choice under the bot skill row, between Back and Fight,
	// shown only for modes that follow g_ruleset
	s_practice.ruleset.generic.type		= MTYPE_SPINCONTROL;
	s_practice.ruleset.generic.name		= "Ruleset:";
	s_practice.ruleset.generic.flags	= QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	s_practice.ruleset.generic.callback	= Practice_RulesetEvent;
	s_practice.ruleset.generic.id		= ID_PRACTICE_RULESET;
	s_practice.ruleset.generic.x		= 320 - 24;
	s_practice.ruleset.generic.y		= PRACTICE_RULESET_Y;
	s_practice.ruleset.itemnames		= practice_rulesetItems;
	s_practice.ruleset.curvalue			= UI_RWA_RulesetChoice();
	Menu_AddItem( &s_practice.menu, &s_practice.ruleset );
	Practice_UpdateRuleset();

	UI_PushMenu( &s_practice.menu );
	Menu_SetCursorToItem( &s_practice.menu, &s_practice.tiles[ s_practice.selected ] );
}

/*
=================
UI_PracticeRestorePool

RWA: leaving a Practice game puts server_mapPoolFile and server_rotation back
to what they were before Practice changed them.
=================
*/
void UI_PracticeRestorePool( void ) {
	char	savedPool[MAX_CVAR_VALUE_STRING];
	char	savedRot[MAX_CVAR_VALUE_STRING];

	if ( !trap_Cvar_VariableValue( "ui_practicePoolSaved" ) ) {
		return;
	}
	trap_Cvar_VariableStringBuffer( "ui_practiceSavedPool", savedPool, sizeof( savedPool ) );
	trap_Cvar_VariableStringBuffer( "ui_practiceSavedRotation", savedRot, sizeof( savedRot ) );
	trap_Cvar_Set( "server_mapPoolFile", savedPool[0] ? savedPool : "mappool.txt" );
	trap_Cvar_Set( "server_rotation", savedRot[0] ? savedRot : "0" );
	trap_Cvar_Set( "ui_practicePoolSaved", "0" );
}
