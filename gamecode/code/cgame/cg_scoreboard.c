// Copyright (C) 1999-2000 Id Software, Inc.
//
// cg_scoreboard -- draw the scoreboard on top of the game screen
#include "cg_local.h"

static const char *CG_SB_Name( int client );	// RWA: name with the clan tag, below
static void CG_SB_DrawName( float x, float y, int client, const vec4_t color, float fontW, float fontH, float maxW, int flags );	// RWA: clan tag drawn at size 8

// RWA: scoreboard redesign (rwa-notes/scoreboard-design.md). Written from
// scratch on the id Q3 source; layout ideas only (side-by-side teams from
// Quake Live / CPMA / Xonotic, auto row height from wolfcamQL). No code from
// those projects is copied and no QL or CPMA art is used.
//
// RWA: everything is drawn in the 640x480 virtual screen with the normal
// cgame helpers (CG_AdjustFrom640 does the scaling).

#define SB_MARGIN			8		// RWA: left/right margin
#define SB_GUTTER			16		// RWA: gap between the two panels
#define SB_PANEL_W			( ( SCREEN_WIDTH - 2 * SB_MARGIN - SB_GUTTER ) / 2 )	// RWA: 304
#define SB_FULL_W			( SCREEN_WIDTH - 2 * SB_MARGIN )						// RWA: 624

#define SB_TITLE_Y			8		// RWA: header line 1 (mode title, scores, time)
#define SB_INFO_Y			28		// RWA: header line 2 (map, limits)
#define SB_KILLER_Y			44		// RWA: "Fragged by" line
#define SB_BAND_Y			60		// RWA: team name band
#define SB_BAND_H			18		// RWA: team band height
#define SB_COLHDR_TEAM_Y	( SB_BAND_Y + SB_BAND_H + 2 )	// RWA: column header in team modes
#define SB_COLHDR_FFA_Y		60		// RWA: column header in FFA modes
#define SB_COLHDR_H			10		// RWA: column header height (8x8 text)
#define SB_BOTTOM			472		// RWA: nothing is drawn below this
#define RWA_MV_BAND			96		// RWA: full height of the UI vote panel (EOM_BAND_Y 384 to 480)
#define SB_STRIP_LINE_H		10		// RWA: spectator strip line height
#define SB_STRIP_LINES		2		// RWA: spectator strip lines at most
#define SB_STRIP_GAP		4		// RWA: gap above the spectator strip
#define SB_AWARD_H			24		// RWA: end-of-match award row (TODO 20)

#define SB_FFA_SPLIT		16		// RWA: FFA uses two columns above this many players
#define SB_NAME_MIN_W		80		// RWA: last resort: columns are dropped when the name would get less than this
#define SB_NAME_PREF_W		96		// RWA: narrower number glyphs are tried until the name gets this much room
#define SB_MARKER_W			16		// RWA: flag / bot / state marker slot
#define SB_RANK_W			18		// RWA: rank number slot (FFA modes)
#define SB_MARKER_W_TINY	10		// RWA: marker slot on the packed (11 and 12 px) rows
#define SB_RANK_W_TINY		16		// RWA: rank slot on the packed rows
#define SB_MAX_COLUMNS		8		// RWA: most columns a panel can have
#define SB_CELL_PAD			2		// RWA: right padding inside a number cell
#define SB_LABEL_W			6		// RWA: column label character width

// RWA: fill an RGBA color
#define SB_SetColor( v, r, g, b, a )	( (v)[0] = (r), (v)[1] = (g), (v)[2] = (b), (v)[3] = (a) )

// RWA: row heights tried from tallest to shortest; the tallest that fits wins
static const int sbRowHeights[] = { 16, 14, 12, 11 };	// RWA: QL crowded scoreboard uses 16; shrink further if needed

// RWA: column ids
typedef enum {
	SBC_SCORE,
	SBC_KD,
	SBC_DAMAGE,
	SBC_ACCURACY,
	SBC_PING,
	SBC_CAPS,
	SBC_ASSISTS,
	SBC_DEFENDS,
	SBC_THAWS,
	SBC_NUM
} sbColumnId_t;

// RWA: column label and cell width in tenths of a number glyph, so the cell
// shrinks with the glyph width (8 px normally: Score 40, K 24, Dmg 40, ...;
// narrower on packed boards, see CG_SB_ColWidth)
typedef struct {
	const char	*label;
	int			chars10;
} sbColumnDef_t;

static const sbColumnDef_t sbColumnDefs[ SBC_NUM ] = {
	{ "Score",	50 },	// RWA: SBC_SCORE
	{ "K/D",	70 },	// RWA: SBC_KD (kills/deaths; freeze modes: freezes/deaths)
	{ "Dmg",	50 },	// RWA: SBC_DAMAGE (5 digits fill the cell; 100000+ shows as 123k)
	{ "Acc%",	35 },	// RWA: SBC_ACCURACY (no "%" in the cell so "100" fits)
	{ "Ping",	40 },	// RWA: SBC_PING
	{ "Cap",	40 },	// RWA: SBC_CAPS
	{ "Ast",	30 },	// RWA: SBC_ASSISTS
	{ "Def",	30 },	// RWA: SBC_DEFENDS
	{ "Thw",	40 },	// RWA: SBC_THAWS
};

// RWA: column family of the running mode
typedef enum {
	SBF_FRAG,		// RWA: FFA / iFFA, TDM, 1v1, 2v2: Score K D Dmg Acc Ping
	SBF_CTF,		// RWA: CTF family (and Overload / Harvester): Score Caps Ast Def K D Ping
	SBF_ROUND,		// RWA: CA / RA3 / RWA: Score Dmg K D Ping
	SBF_FREEZE		// RWA: FT / FA / iFT: Score Thaws Dmg Freezes Deaths Ping
} sbFamily_t;

// RWA: the columns one panel draws
typedef struct {
	int		ids[ SB_MAX_COLUMNS ];
	int		num;
	int		width;		// RWA: sum of the column widths
	int		glyphW;		// RWA: width of one number glyph in the cells (8, or narrower on packed boards)
	int		cellW[ SB_MAX_COLUMNS ];	// RWA: cell width of each column, wide enough for its widest value
	float	fontH;		// RWA: height the numbers are drawn at (sets their TrueType size)
} sbColumns_t;

// RWA: geometry of one row size
typedef struct {
	int		h;			// RWA: row height
	float		fontW;		// RWA: character width for numbers
	float		fontH;		// RWA: character height
	qboolean	head;	// RWA: draw the player head
	qboolean	compact;// RWA: compact row (8x8 text); objective modes drop K/D
	int		markerW;	// RWA: width of the marker slot
	int		rankW;		// RWA: width of the rank slot (FFA modes)
} sbRowStyle_t;

/*
=================
CG_SB_Family

RWA: column family of the running mode, from the mode table group.
=================
*/
static sbFamily_t CG_SB_Family( void ) {
	const bg_mode_t *m = cgs.modeRules;

	if ( m && m->group ) {
		if ( !Q_stricmp( m->group, "Freeze" ) ) {
			return SBF_FREEZE;
		}
		if ( !Q_stricmp( m->group, "Clan Arena" ) ) {
			return SBF_ROUND;
		}
	}
	if ( cgs.gametype >= GT_CTF ) {
		return SBF_CTF;
	}
	return SBF_FRAG;
}


/*
=================
CG_SB_Instagib

RWA: instagib modes drop the damage column (every hit is a kill).
=================
*/
static qboolean CG_SB_Instagib( void ) {
	return ( cgs.modeRules && cgs.modeRules->instagib ) ? qtrue : qfalse;
}


/*
=================
CG_SB_Intermission

RWA: qtrue on the end screen (objective modes add accuracy there).
=================
*/
static qboolean CG_SB_Intermission( void ) {
	return ( cg.snap && cg.snap->ps.pm_type == PM_INTERMISSION ) ? qtrue : qfalse;
}


/*
=================
CG_SB_AddColumn / CG_SB_HasColumn / CG_SB_DropColumn

RWA: small helpers for the column list.
=================
*/
/*
=================
CG_SB_ColWidth

RWA: width of a column's cell for a number glyph width: the digits it has to
hold, but never less than its 6 px label (plus padding) needs.
=================
*/
static int CG_SB_ColWidth( int id, int glyphW ) {
	int w, minW;

	w = ( sbColumnDefs[ id ].chars10 * glyphW + 5 ) / 10;
	minW = (int)strlen( sbColumnDefs[ id ].label ) * SB_LABEL_W + SB_CELL_PAD;
	return w > minW ? w : minW;
}

/*
=================
CG_SB_CellWidth

RWA: stored cell width of column position i.
=================
*/
static int CG_SB_CellWidth( const sbColumns_t *cols, int i ) {
	return cols->cellW[ i ];
}

/*
=================
CG_SB_WidestValue

RWA: the widest text a column has to hold (Michroma digits are wider than
the nominal glyph, so large values used to spill into the next column).
=================
*/
static const char *CG_SB_WidestValue( int id ) {
	switch ( id ) {
	case SBC_SCORE:		return "88888";	// RWA: up to 5 digits
	case SBC_DAMAGE:	return "88888";		// RWA: 100000+ is shown as 123k
	case SBC_KD:		return "333/333";	// RWA: three-digit counts; 3 is the widest Michroma digit
	case SBC_PING:		return "CNCT";
	case SBC_ACCURACY:	return "100";
	default:			return "888";
	}
}

static void CG_SB_AddColumn( sbColumns_t *cols, int id ) {
	int w;
	float need;

	if ( cols->num >= SB_MAX_COLUMNS ) {
		return;
	}
	w = CG_SB_ColWidth( id, cols->glyphW );
	// RWA: never narrower than the widest value drawn in this cell, plus padding
	need = CG_DrawStringWidth( CG_SB_WidestValue( id ), cols->glyphW, cols->fontH, 0 ) + 2 * SB_CELL_PAD + 1;
	if ( need > w ) {
		w = (int)( need + 0.999f );
	}
	cols->ids[ cols->num ] = id;
	cols->cellW[ cols->num ] = w;
	cols->num++;
	cols->width += w;
}

static qboolean CG_SB_DropColumn( sbColumns_t *cols, int id ) {
	int i, j;

	for ( i = 0; i < cols->num; i++ ) {
		if ( cols->ids[ i ] == id ) {
			cols->width -= cols->cellW[ i ];
			for ( j = i; j < cols->num - 1; j++ ) {
				cols->ids[ j ] = cols->ids[ j + 1 ];
				cols->cellW[ j ] = cols->cellW[ j + 1 ];
			}
			cols->num--;
			return qtrue;
		}
	}
	return qfalse;
}


/*
=================
CG_SB_BuildColumns

RWA: the column set for the running mode, fitted to a panel.
Objective first. Compact rows in objective modes drop accuracy first. With fit,
columns are dropped (same order) until the name has SB_NAME_MIN_W; the
caller tries narrower number glyphs before it asks for that.
fixedW is the room taken by the rank and marker slots.
=================
*/
static void CG_SB_BuildColumns( sbColumns_t *cols, int panelW, int fixedW, qboolean compact, int glyphW, float fontH, qboolean fit ) {
	sbFamily_t	family;
	qboolean	insta, inter;
	const int	*drop;
	int			i;
	// RWA: drop order per family (-1 ends the list)
	static const int dropFrag[] = { SBC_ACCURACY, SBC_DAMAGE, SBC_KD, -1 };
	static const int dropCtf[] = { SBC_ACCURACY, SBC_KD, SBC_DEFENDS, SBC_ASSISTS, -1 };
	static const int dropRound[] = { SBC_ACCURACY, SBC_KD, -1 };
	static const int dropFreeze[] = { SBC_ACCURACY, SBC_KD, SBC_DAMAGE, -1 };

	memset( cols, 0, sizeof( *cols ) );
	cols->glyphW = glyphW;
	cols->fontH = fontH;
	family = CG_SB_Family();
	insta = CG_SB_Instagib();
	inter = CG_SB_Intermission();

	switch ( family ) {
	case SBF_CTF:
		CG_SB_AddColumn( cols, SBC_SCORE );
		CG_SB_AddColumn( cols, SBC_CAPS );
		CG_SB_AddColumn( cols, SBC_ASSISTS );
		CG_SB_AddColumn( cols, SBC_DEFENDS );
		CG_SB_AddColumn( cols, SBC_KD );
		if ( inter ) {
			CG_SB_AddColumn( cols, SBC_ACCURACY );
		}
		CG_SB_AddColumn( cols, SBC_PING );
		drop = dropCtf;
		break;
	case SBF_ROUND:
		CG_SB_AddColumn( cols, SBC_SCORE );
		if ( !insta ) {
			CG_SB_AddColumn( cols, SBC_DAMAGE );
		}
		CG_SB_AddColumn( cols, SBC_KD );
		if ( inter ) {
			CG_SB_AddColumn( cols, SBC_ACCURACY );
		}
		CG_SB_AddColumn( cols, SBC_PING );
		drop = dropRound;
		break;
	case SBF_FREEZE:
		CG_SB_AddColumn( cols, SBC_SCORE );
		CG_SB_AddColumn( cols, SBC_THAWS );
		if ( !insta ) {
			CG_SB_AddColumn( cols, SBC_DAMAGE );
		}
		CG_SB_AddColumn( cols, SBC_KD );
		if ( inter ) {
			CG_SB_AddColumn( cols, SBC_ACCURACY );
		}
		CG_SB_AddColumn( cols, SBC_PING );
		drop = dropFreeze;
		break;
	default:
		CG_SB_AddColumn( cols, SBC_SCORE );
		CG_SB_AddColumn( cols, SBC_KD );
		if ( !insta ) {
			CG_SB_AddColumn( cols, SBC_DAMAGE );
		}
		CG_SB_AddColumn( cols, SBC_ACCURACY );
		CG_SB_AddColumn( cols, SBC_PING );
		drop = dropFrag;
		break;
	}

	// RWA: compact rows in objective modes drop accuracy first; K/D stays
	// as one column unless the name needs more room
	if ( compact && family != SBF_FRAG ) {
		CG_SB_DropColumn( cols, SBC_ACCURACY );
	}

	// RWA: last resort: make room for the name by dropping columns
	for ( i = 0; fit && drop[ i ] >= 0 && panelW - fixedW - cols->width < SB_NAME_MIN_W; i++ ) {
		CG_SB_DropColumn( cols, drop[ i ] );
	}
}


/*
=================
CG_SB_RowStyle

RWA: text size and decorations for a row height.
=================
*/
#define SB_QL_FONT_H		7.68f	// RWA: 7.68 * 1.25 = 9.6, QL text scale 0.16 * 60

static void CG_SB_RowStyle( sbRowStyle_t *st, int h ) {
	st->h = h;
	// RWA: compact rows and small text for every player count, matching the
	// QL reference (16-unit rows for crowded boards; 0.16 text in detailed tables)
	st->fontW = 6;
	st->fontH = SB_QL_FONT_H;
	st->head = ( h >= 16 ) ? qtrue : qfalse;
	st->compact = ( h < 14 ) ? qtrue : qfalse;
	// RWA: slots next to the name; smaller on the packed rows
	st->markerW = st->compact ? SB_MARKER_W_TINY : SB_MARKER_W;
	st->rankW = st->compact ? SB_RANK_W_TINY : SB_RANK_W;
}

/*
=================
CG_SB_PickRowHeight

RWA: tallest row height for which "rows" rows fit in "avail" pixels.
Returns the smallest height if nothing fits (then rows are cut and the
local player is pinned).
=================
*/
static int CG_SB_PickRowHeight( int rows, int avail ) {
	int i;

	for ( i = 0; i < ARRAY_LEN( sbRowHeights ); i++ ) {
		if ( rows * sbRowHeights[ i ] <= avail ) {
			return sbRowHeights[ i ];
		}
	}
	return sbRowHeights[ ARRAY_LEN( sbRowHeights ) - 1 ];
}


/*
=================
CG_SB_PingColor

RWA: green / yellow / orange / red by ping.
=================
*/
static void CG_SB_PingColor( int ping, float fade, vec4_t c ) {
	if ( ping < 50 ) {
		SB_SetColor( c, 0.4f, 1.0f, 0.4f, fade );
	} else if ( ping < 100 ) {
		SB_SetColor( c, 1.0f, 1.0f, 0.4f, fade );
	} else if ( ping < 200 ) {
		SB_SetColor( c, 1.0f, 0.6f, 0.2f, fade );
	} else {
		SB_SetColor( c, 1.0f, 0.3f, 0.3f, fade );
	}
}


/*
=================
CG_SB_ColumnText

RWA: the text of one cell. Stats only the new score command carries show
"-" while the server is still sending the old command (demos, old servers).
=================
*/
static const char *CG_SB_ColumnText( const score_t *score, int id ) {
	switch ( id ) {
	case SBC_SCORE:
		return va( "%i", score->score );
	case SBC_KD:
		if ( !cg.scoresExtended ) {
			return "-";
		}
		return va( "%i/%i", CG_SB_Family() == SBF_FREEZE ? score->freezes : score->kills, score->deaths );
	case SBC_DAMAGE:
		if ( !cg.scoresExtended ) {
			return "-";
		}
		return score->damage > 99999 ? va( "%ik", score->damage / 1000 ) : va( "%i", score->damage );	// RWA: 5 characters at most
	case SBC_ACCURACY:
		return va( "%i", score->accuracy );	// RWA: the label carries the "%"
	case SBC_PING:
		return va( "%i", score->ping );
	case SBC_CAPS:
		return va( "%i", score->captures );
	case SBC_ASSISTS:
		return va( "%i", score->assistCount );
	case SBC_DEFENDS:
		return va( "%i", score->defendCount );
	case SBC_THAWS:
		return cg.scoresExtended ? va( "%i", score->thaws ) : "-";		// RWA: phase C fills this
	default:
		return "";
	}
}


/*
=================
CG_SB_FlagTeam

RWA: which flag a player carries, TEAM_NUM_TEAMS if none. Uses the new
score flags when present, else the powerups the old command sends.
=================
*/
static int CG_SB_FlagTeam( const score_t *score, const clientInfo_t *ci ) {
	if ( cg.scoresExtended ) {
		if ( score->sbFlags & RWA_SBF_NEUTRALFLAG ) return TEAM_FREE;
		if ( score->sbFlags & RWA_SBF_REDFLAG ) return TEAM_RED;
		if ( score->sbFlags & RWA_SBF_BLUEFLAG ) return TEAM_BLUE;
		return TEAM_NUM_TEAMS;
	}
	if ( ci->powerups & ( 1 << PW_NEUTRALFLAG ) ) return TEAM_FREE;
	if ( ci->powerups & ( 1 << PW_REDFLAG ) ) return TEAM_RED;
	if ( ci->powerups & ( 1 << PW_BLUEFLAG ) ) return TEAM_BLUE;
	return TEAM_NUM_TEAMS;
}


/*
=================
CG_SB_PlayerState

RWA: phase C hook. Returns RWA_SBF_DEAD or RWA_SBF_FROZEN when the round or
freeze logic (step 4) reports it; until then the server never sets them.
=================
*/
static int CG_SB_PlayerState( const score_t *score ) {
	if ( !cg.scoresExtended ) {
		return 0;
	}
	return score->sbFlags & ( RWA_SBF_DEAD | RWA_SBF_FROZEN );
}


/*
=================
CG_SB_DrawColumnHeader

RWA: grey 6x8 labels over a panel's columns.
=================
*/
static void CG_SB_DrawColumnHeader( int x, int y, int w, int nameX, const sbColumns_t *cols, int rankW, float fade ) {
	vec4_t	c;
	int		i, cx;

	SB_SetColor( c, 0.7f, 0.7f, 0.7f, fade );
	if ( rankW > 0 ) {
		CG_DrawString( x + rankW - 2, y + 1, "#", c, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 0, DS_RIGHT | DS_MONO );	// RWA: JetBrains Mono ExtraBold
	}
	CG_DrawString( nameX, y + 1, "Name", c, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 0, DS_MONO );	// RWA: JetBrains Mono ExtraBold
	cx = x + w;
	for ( i = cols->num - 1; i >= 0; i-- ) {
		// RWA: JetBrains Mono ExtraBold labels so neighbouring labels ("Acc" "Ping") stay sharp with a gap
		CG_DrawString( cx - SB_CELL_PAD, y + 1, sbColumnDefs[ cols->ids[ i ] ].label, c, SB_LABEL_W, TINYCHAR_HEIGHT, 0, DS_RIGHT | DS_MONO );
		cx -= CG_SB_CellWidth( cols, i );
	}
}


/*
=================
CG_SB_DrawRow

RWA: one player row. rank > 0 draws the rank slot (FFA modes).
=================
*/
static void CG_SB_DrawRow( int x, int y, int w, const sbRowStyle_t *st, score_t *score,
	const sbColumns_t *cols, int rank, int stripe, float fade ) {
	clientInfo_t	*ci;
	vec4_t			c, bg;
	vec3_t			headAngles;
	int				i, cx, ty, mx, nameX, nameW, icon, flagTeam, state;
	qboolean		ready;
	vec4_t			g;
	const char		*s;

	if ( score->client < 0 || score->client >= cgs.maxclients ) {
		Com_Printf( "Bad score->client: %i\n", score->client );
		return;
	}
	ci = &cgs.clientinfo[ score->client ];
	if ( !ci->infoValid ) {
		return;
	}

	state = CG_SB_PlayerState( score );

	// RWA: row background: stripe, local player highlight, phase C state tint
	if ( score->client == cg.snap->ps.clientNum ) {
		SB_SetColor( bg, 1.0f, 1.0f, 1.0f, 0.22f * fade );
		CG_FillRect( x, y, w, st->h, bg );
	} else if ( state & RWA_SBF_FROZEN ) {
		SB_SetColor( bg, 0.6f, 0.85f, 1.0f, 0.25f * fade );
		CG_FillRect( x, y, w, st->h, bg );
	} else if ( stripe ) {
		SB_SetColor( bg, 1.0f, 1.0f, 1.0f, 0.06f * fade );
		CG_FillRect( x, y, w, st->h, bg );
	}

	// RWA: dead (out for the round) rows are drawn at half strength
	SB_SetColor( c, 1.0f, 1.0f, 1.0f, ( state & RWA_SBF_DEAD ) ? 0.5f * fade : fade );
	ty = y + ( st->h - st->fontH ) / 2;

	// RWA: rank
	mx = x;
	if ( rank > 0 ) {
		CG_DrawString( x + st->rankW - 2, ty, va( "%i", rank ), c, st->fontW, st->fontH, 0, DS_RIGHT );
		mx += st->rankW;
	}

	// RWA: ready marker on the end screen and during warmup ready-up: a small
	// translucent green check over the left badge slot (was "Rdy" at the end of the name,
	// where it overlapped long names)
	ready = ( ( cg.scoresExtended && ( score->sbFlags & RWA_SBF_READY ) )
		|| ( !cg.scoresExtended && score->client < 16
			&& ( cg.snap->ps.stats[ STAT_CLIENTS_READY ] & ( 1 << score->client ) ) ) ) ? qtrue : qfalse;

	// RWA: marker slot: flag, else bot skill, else handicap; ready check overlays it
	icon = st->h - 4;
	if ( icon > st->markerW ) {
		icon = st->markerW;
	}
	flagTeam = CG_SB_FlagTeam( score, ci );
	if ( flagTeam != TEAM_NUM_TEAMS ) {
		CG_DrawFlagModel( mx, y + ( st->h - icon ) / 2, icon, icon, flagTeam, qfalse );
	} else if ( ci->botSkill > 0 && ci->botSkill <= 5 && cg_drawIcons.integer ) {
		CG_DrawPic( mx, y + ( st->h - icon ) / 2, icon, icon, cgs.media.botSkillShaders[ ci->botSkill - 1 ] );
	} else if ( ci->handicap < 100 ) {
		CG_DrawString( mx, y + ( st->h - TINYCHAR_HEIGHT ) / 2, va( "%i", ci->handicap ), c, 5, TINYCHAR_HEIGHT, 0, 0 );
	}
	// RWA: translucent green check over the badge, whatever is underneath
	if ( ready && cgs.media.readyCheckShader ) {
		SB_SetColor( g, 1.0f, 1.0f, 1.0f, c[3] );
		trap_R_SetColor( g );
		CG_DrawPic( mx + ( st->markerW - icon ) / 2, y + ( st->h - icon ) / 2, icon, icon, cgs.media.readyCheckShader );
		trap_R_SetColor( NULL );
	}
	nameX = mx + st->markerW + 2;

	// RWA: head on tall rows
	if ( st->head ) {
		VectorClear( headAngles );
		headAngles[YAW] = 180;
		CG_DrawHead( nameX, y + 2, st->h - 4, st->h - 4, score->client, headAngles );
		nameX += st->h - 2;
	}

	// RWA: name, clipped to the room left of the columns
	nameW = ( x + w - cols->width ) - nameX - 4;
	if ( nameW > 0 ) {
		int nameFlags = DS_PROPORTIONAL;

		if ( st->h >= 20 ) {
			nameFlags |= DS_SHADOW;
		}
		CG_SB_DrawName( nameX, ty, score->client, c, st->fontW, st->fontH, nameW, nameFlags );	// RWA: + clan tag, one step smaller
	}

	// RWA: columns, right-aligned in their cells
	cx = x + w;
	for ( i = cols->num - 1; i >= 0; i-- ) {
		int id = cols->ids[ i ];
		vec4_t cc;

		Vector4Copy( c, cc );
		if ( id == SBC_PING ) {
			if ( score->ping < 0 || ( cg.scoresExtended && ( score->sbFlags & RWA_SBF_CONNECTING ) ) ) {
				s = "CNCT";
			} else {
				s = CG_SB_ColumnText( score, id );
				CG_SB_PingColor( score->ping, c[3], cc );
			}
		} else if ( score->ping < 0 ) {
			s = "";
		} else {
			s = CG_SB_ColumnText( score, id );
		}
		if ( id == SBC_SCORE ) {
			SB_SetColor( cc, 1.0f, 0.85f, 0.3f, c[3] );	// RWA: score stands out
		}
		// RWA: numbers use the board's glyph width (narrower than the name font on packed boards)
		CG_DrawString( cx - SB_CELL_PAD, ty, s, cc, cols->glyphW, st->fontH, 0, DS_RIGHT );
		cx -= CG_SB_CellWidth( cols, i );
	}

	// RWA: click bounds for "follow"
	score->minx = x;
	score->maxx = x + w;
	score->miny = y;
	score->maxy = y + st->h;
}


/*
=================
CG_ScoreboardClick
=================
*/
void CG_ScoreboardClick( void )
{
	score_t	*score;
	int i;

	if ( cg.intermissionStarted )
		return;

	if ( !cg.snap || cg.snap->ps.pm_type == PM_INTERMISSION )
		return;

	score = cg.scores;
	for ( i = 0; i < cg.numScores; i++, score++ ) {
		if ( score->team >= TEAM_SPECTATOR ) {
			continue;
		}
		if ( score->maxy <= score->miny ) {	// RWA: not drawn this frame
			continue;
		}
		if ( cgs.cursorX < score->minx || cgs.cursorX > score->maxx )
			continue;
		if ( cgs.cursorY < score->miny || cgs.cursorY > score->maxy )
			continue;
		if ( !cgs.clientinfo[ score->client ].infoValid ) {
			continue;
		}

		if ( !cg.demoPlayback ) {
			trap_SendClientCommand( va( "follow %i", score->client ) );
		}
	}
}


/*
=================
CG_SB_Collect

RWA: the score entries of one team, in server (score) order.
=================
*/
static int CG_SB_Collect( team_t team, score_t **list ) {
	int i, n;

	n = 0;
	for ( i = 0; i < cg.numScores; i++ ) {
		score_t *score = &cg.scores[ i ];
		clientInfo_t *ci;

		if ( score->client < 0 || score->client >= MAX_CLIENTS ) {
			continue;
		}
		ci = &cgs.clientinfo[ score->client ];
		if ( !ci->infoValid || ci->team != team ) {
			continue;
		}
		list[ n++ ] = score;
	}
	return n;
}


/*
=================
CG_SB_Spectators

RWA: spectator client numbers, queue order first. The server sorts
spectators in line order (TODO 37); anyone the score command did not
carry is added after them from the client infos. flags gets each one's
SBF_* bits (0 when unknown).
=================
*/
static int CG_SB_Spectators( int *clients, int *flags ) {
	qboolean	seen[ MAX_CLIENTS ];
	int			i, n;

	memset( seen, 0, sizeof( seen ) );
	n = 0;
	for ( i = 0; i < cg.numScores; i++ ) {
		int cl = cg.scores[ i ].client;

		if ( cl < 0 || cl >= MAX_CLIENTS || seen[ cl ] ) {
			continue;
		}
		if ( !cgs.clientinfo[ cl ].infoValid || cgs.clientinfo[ cl ].team != TEAM_SPECTATOR ) {
			continue;
		}
		seen[ cl ] = qtrue;
		flags[ n ] = cg.scoresExtended ? cg.scores[ i ].sbFlags : 0;
		clients[ n++ ] = cl;
	}
	for ( i = 0; i < MAX_CLIENTS; i++ ) {
		if ( seen[ i ] || !cgs.clientinfo[ i ].infoValid || cgs.clientinfo[ i ].team != TEAM_SPECTATOR ) {
			continue;
		}
		flags[ n ] = 0;
		clients[ n++ ] = i;
	}
	return n;
}


/*
=================
CG_SB_Name

RWA: a name with its clan tag (/clan) in front; the clan shows on the
scoreboard only (not chat, kill lines or the team overlay).
=================
*/
static const char *CG_SB_Name( int client ) {	// RWA
	const clientInfo_t *ci = &cgs.clientinfo[ client ];

	if ( ci->clan[0] ) {
		return va( "%s" S_COLOR_WHITE " %s", ci->clan, ci->name );
	}
	return ci->name;
}


/*
=================
CG_SB_DrawName

RWA: draw the clan tag (/clan) and then the name, the clan drawn at
size 8 (cell 8x6.4) when the name is 14, and centered on the name's
height. maxW is the room in 640x480 units. Compact rows draw the name
at about size 10, so size 8 is still smaller there. The spectator strip
draws the clan and name as one string, so it keeps CG_SB_Name at its
own size.
=================
*/
static void CG_SB_DrawName( float x, float y, int client, const vec4_t color, float fontW, float fontH, float maxW, int flags ) {	// RWA
	const clientInfo_t *ci = &cgs.clientinfo[ client ];
	float clanW, clanH, used;
	int maxChars;

	if ( maxW <= 0 ) {
		return;
	}
	if ( !ci->clan[0] ) {
		CG_DrawString( x, y, ci->name, color, fontW, fontH, (int)( maxW / fontW ), flags );
		return;
	}

	// RWA: proportional TrueType height is the cell height * 1.25 (capped by
	// the cell width), so an 8x6.4 cell draws the clan at size 8 next to a
	// 14 size name. Compact rows (8x8, about size 10) use it too.
	clanW = TINYCHAR_WIDTH;
	clanH = 6.4f;
	if ( clanH >= fontH ) {	// RWA: never as tall as the name's cell
		clanW = fontW;
		clanH = fontH;
	}

	CG_DrawString( x, y + ( fontH - clanH ) * 0.5f, ci->clan, color, clanW, clanH,
		(int)( maxW / clanW ), flags );
	used = CG_DrawStringWidth( ci->clan, clanW, clanH, flags );
	used += CG_DrawStringWidth( " ", fontW, fontH, flags );
	if ( used >= maxW ) {
		return;
	}
	maxChars = (int)( ( maxW - used ) / fontW );
	if ( maxChars > 0 ) {
		CG_DrawString( x + used, y, ci->name, color, fontW, fontH, maxChars, flags );
	}
}


/*
=================
CG_SB_SpectatorName

RWA: a spectator with its queue tag (TODO 37): "[n]" in line to play,
"[AFK]" skipped, "[S]" only watching. Old servers send no queue flags:
in duel everyone listed is then numbered in order (*qnum counts).
=================
*/
static void CG_SB_SpectatorName( char *out, int size, int client, int flags, int *qnum ) {
	const char *name = CG_SB_Name( client );	// RWA: + clan tag

	if ( flags & RWA_SBF_AFK ) {
		Com_sprintf( out, size, "[AFK] %s", name );
	} else if ( flags & RWA_SBF_QUEUED ) {
		int pos = ( flags >> RWA_SBF_QPOS_SHIFT ) & 255;

		++*qnum;
		Com_sprintf( out, size, "[%i] %s", pos > 0 ? pos : *qnum, name );
	} else if ( cgs.gametype == GT_TOURNAMENT && !cg.scoresExtended ) {
		Com_sprintf( out, size, "[%i] %s", ++*qnum, name );
	} else {
		Com_sprintf( out, size, "[S] %s", name );
	}
}


/*
=================
CG_SB_StripLines

RWA: how many strip lines the spectator list needs (0 to SB_STRIP_LINES).
Names are drawn 8x8 monospaced so widths can be counted exactly.
=================
*/
static int CG_SB_StripLength( const int *clients, const int *flags, int count ) {
	int i, len, qnum;
	char name[ MAX_NAME_LENGTH + 16 ];

	len = CG_DrawStrlen( "SPECTATORS  " );
	qnum = 0;
	for ( i = 0; i < count; i++ ) {
		CG_SB_SpectatorName( name, sizeof( name ), clients[ i ], flags[ i ], &qnum );
		len += CG_DrawStrlen( name ) + 2;
	}
	return len;
}

static int CG_SB_StripLines( int count ) {
	int clients[ MAX_CLIENTS ];
	int flags[ MAX_CLIENTS ];
	int n, perLine, len;

	if ( !count ) {
		return 0;
	}
	n = CG_SB_Spectators( clients, flags );
	perLine = SB_FULL_W / TINYCHAR_WIDTH;
	len = CG_SB_StripLength( clients, flags, n );
	return len > perLine ? SB_STRIP_LINES : 1;
}


/*
=================
CG_SB_DrawSpectatorStrip

RWA: thin spectator strip under the panels, every gametype: the players in
line come first with their place, then the rest (TODO 37 tags). Names are
cut at the end of the last line with a "(+N)" count.
=================
*/
static void CG_SB_DrawSpectatorStrip( int y, float fade ) {
	int			clients[ MAX_CLIENTS ];
	int			flags[ MAX_CLIENTS ];
	int			n, i, line, col, perLine, len, qnum;
	vec4_t		label, c;
	const char	*s;
	char		name[ MAX_NAME_LENGTH + 16 ];

	n = CG_SB_Spectators( clients, flags );
	if ( !n ) {
		return;
	}
	perLine = SB_FULL_W / TINYCHAR_WIDTH;

	SB_SetColor( label, 0.7f, 0.7f, 0.7f, fade );
	SB_SetColor( c, 1.0f, 1.0f, 1.0f, fade );
	s = "SPECTATORS  ";
	CG_DrawString( SB_MARGIN, y, s, label, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 0, 0 );
	col = CG_DrawStrlen( s );
	line = 0;
	qnum = 0;

	for ( i = 0; i < n; i++ ) {
		CG_SB_SpectatorName( name, sizeof( name ), clients[ i ], flags[ i ], &qnum );
		len = CG_DrawStrlen( name ) + ( i < n - 1 ? 2 : 0 );

		if ( col + len > perLine ) {
			if ( line + 1 >= SB_STRIP_LINES ) {
				CG_DrawString( SB_MARGIN + col * TINYCHAR_WIDTH, y + line * SB_STRIP_LINE_H,
					va( "(+%i)", n - i ), label, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 0, 0 );
				break;
			}
			line++;
			col = 0;
		}
		CG_DrawString( SB_MARGIN + col * TINYCHAR_WIDTH, y + line * SB_STRIP_LINE_H,
			i < n - 1 ? va( "%s^7, ", name ) : name, c, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 0, 0 );
		col += len;
	}
}


/*
=================
CG_SB_AwardShader

RWA: medal art for an award id (EAWARD_* then RWA_AWARD_* stock medals).
=================
*/
static qhandle_t CG_SB_AwardShader( int id ) {
	if ( id >= 0 && id < EAWARD_NUM_AWARDS ) {
		return cgs.media.eawardMedals[ id ];
	}
	switch ( id ) {
	case RWA_AWARD_IMPRESSIVE:	return cgs.media.medalImpressive;
	case RWA_AWARD_EXCELLENT:	return cgs.media.medalExcellent;
	case RWA_AWARD_GAUNTLET:	return cgs.media.medalGauntlet;
	case RWA_AWARD_CAPTURE:		return cgs.media.medalCapture;
	case RWA_AWARD_ASSIST:		return cgs.media.medalAssist;
	case RWA_AWARD_DEFEND:		return cgs.media.medalDefend;
	default:					return 0;
	}
}


/*
=================
CG_SB_AwardRowHeight / CG_SB_DrawAwardRow

RWA: award counts on the end-of-match scoreboard (TODO 20): your awards (or
the followed player's) as a row of medals with counts, under the spectators.
=================
*/
static int CG_SB_AwardRowHeight( void ) {
	int i;

	if ( !CG_SB_Intermission() || cg.awardClient < 0 || cg.awardClient >= MAX_CLIENTS ) {
		return 0;
	}
	for ( i = 0; i < RWA_AWARD_NUM; i++ ) {
		if ( cg.awardCounts[ i ] > 0 && CG_SB_AwardShader( i ) ) {
			return SB_AWARD_H;
		}
	}
	return 0;
}

static void CG_SB_DrawAwardRow( int y, float fade ) {
	vec4_t		label, c, badge, edge;
	int			i, x;
	float		numW, numH, bw, bh, bx, by;
	qhandle_t	shader;
	const char	*s;

	if ( !CG_SB_AwardRowHeight() ) {
		return;
	}
	SB_SetColor( label, 0.7f, 0.7f, 0.7f, fade );
	SB_SetColor( c, 1.0f, 1.0f, 1.0f, fade );
	s = va( "AWARDS ^7%s", cgs.clientinfo[ cg.awardClient ].name );
	CG_DrawString( SB_MARGIN, y + 2, s, label, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 0, 0 );
	// RWA: start after the label's actual drawn width
	x = SB_MARGIN + (int)( CG_DrawStringWidth( s, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 0 ) + 0.999f ) + 6;
	for ( i = 0; i < RWA_AWARD_NUM; i++ ) {
		shader = CG_SB_AwardShader( i );
		if ( cg.awardCounts[ i ] <= 0 || !shader ) {
			continue;
		}
		if ( x + 20 > SB_MARGIN + SB_FULL_W ) {
			break;
		}
		trap_R_SetColor( c );
		CG_DrawPic( x, y, 20, 20, shader );
		trap_R_SetColor( NULL );
		// RWA: count on a translucent bevelled badge in the medal's lower-right corner
		s = va( "%i", cg.awardCounts[ i ] );
		numW = 5;
		numH = 7;
		while ( CG_DrawStringWidth( s, numW, numH, 0 ) > 17 && numW > 1 ) {
			numW -= 0.5f;
			numH -= 0.7f;
		}
		bw = CG_DrawStringWidth( s, numW, numH, 0 ) + 3;
		if ( bw < 8 ) {
			bw = 8;
		}
		bh = 9;
		bx = x + 20 - bw;
		by = y + 20 - bh;
		SB_SetColor( badge, 0.12f, 0.12f, 0.13f, 0.60f * fade );
		SB_SetColor( edge, 0.75f, 0.75f, 0.75f, 0.40f * fade );
		CG_FillRect( bx + 1, by, bw - 2, 0.5f, edge );
		CG_FillRect( bx + 1, by + bh - 0.5f, bw - 2, 0.5f, edge );
		CG_FillRect( bx + 0.5f, by + 0.5f, 0.5f, 0.5f, edge );
		CG_FillRect( bx + bw - 1, by + 0.5f, 0.5f, 0.5f, edge );
		CG_FillRect( bx + 0.5f, by + bh - 1, 0.5f, 0.5f, edge );
		CG_FillRect( bx + bw - 1, by + bh - 1, 0.5f, 0.5f, edge );
		CG_FillRect( bx, by + 1, 0.5f, bh - 2, edge );
		CG_FillRect( bx + bw - 0.5f, by + 1, 0.5f, bh - 2, edge );
		CG_FillRect( bx + 1, by + 0.5f, bw - 2, 0.5f, badge );
		CG_FillRect( bx + 0.5f, by + 1, bw - 1, bh - 2, badge );
		CG_FillRect( bx + 1, by + bh - 1, bw - 2, 0.5f, badge );
		CG_DrawString( bx + bw * 0.5f, by + ( bh - numH ) * 0.5f, s, c, numW, numH, 0, DS_CENTER | DS_FORCE_COLOR );
		x += 22;
	}
}


/*
=================
CG_SB_DrawPanel

RWA: one column of rows (a team, or half of an FFA list). If not all rows
fit, the local player is pinned in the last row. "ranks" (FFA modes) holds
each row's rank, worked out over the whole list so ties carry across the
two columns; NULL draws no ranks.
=================
*/
static int CG_SB_DrawPanel( int x, int y, int w, score_t **list, int count, int maxRows,
	const sbRowStyle_t *st, const sbColumns_t *cols, const int *ranks, float fade ) {
	int		i, drawn, localIdx;
	vec4_t	line;

	localIdx = -1;
	for ( i = 0; i < count; i++ ) {
		if ( list[ i ]->client == cg.snap->ps.clientNum ) {
			localIdx = i;
		}
	}

	drawn = 0;
	for ( i = 0; i < count && drawn < maxRows; i++ ) {
		// RWA: last free row goes to the local player if they would be cut
		if ( drawn == maxRows - 1 && count > maxRows && localIdx > i ) {
			SB_SetColor( line, 1.0f, 1.0f, 1.0f, 0.5f * fade );
			CG_FillRect( x, y + drawn * st->h, w, 1, line );
			CG_SB_DrawRow( x, y + drawn * st->h, w, st, list[ localIdx ], cols,
				ranks ? ranks[ localIdx ] : 0, drawn & 1, fade );
			drawn++;
			break;
		}
		CG_SB_DrawRow( x, y + drawn * st->h, w, st, list[ i ], cols, ranks ? ranks[ i ] : 0, drawn & 1, fade );
		drawn++;
	}
	return drawn;
}


/*
=================
CG_SB_TimeString

RWA: time left when there is a time limit, else time played; "WARMUP"
during warmup.
=================
*/
static const char *CG_SB_TimeString( void ) {
	int msec, sec;

	if ( cg.warmup ) {
		// RWA: the stock "Starts in" banner is not drawn while the board is
		// up (it overlapped the header); its countdown lives here instead
		if ( cg.warmup < 0 ) {
			return "WAITING";
		}
		if ( cg.warmupCount > 0 ) {
			return va( "Starts in %i", cg.warmupCount );
		}
		return "WARMUP";
	}
	msec = cg.time - cgs.levelStartTime;
	if ( cgs.timelimit > 0 ) {
		msec = cgs.timelimit * 60000 - msec;
		if ( msec < 0 ) {
			msec = 0;
		}
	}
	if ( msec < 0 ) {
		msec = 0;
	}
	sec = msec / 1000;
	return va( "%i:%02i", sec / 60, sec % 60 );
}


/*
=================
CG_SB_RoundText

RWA: phase C hook: "Round N of M" for round and freeze modes once step 4
adds rounds. NULL until then.
=================
*/
static const char *CG_SB_RoundText( void ) {
	return NULL;
}


/*
=================
CG_SB_DuelPlayers

RWA: the (up to) two duel players, left and right. The player you are
playing as (or following) goes left; otherwise the lower client number goes
left, so the sides do not swap when the lead changes. Returns the count.
=================
*/
static int CG_SB_DuelPlayers( score_t **left, score_t **right ) {
	score_t	*list[ MAX_CLIENTS ], *t;
	int		n;

	*left = *right = NULL;
	n = CG_SB_Collect( TEAM_FREE, list );
	if ( n <= 0 ) {
		return 0;
	}
	if ( n > 2 ) {
		n = 2;	// RWA: a duel has two players; extra entries (very briefly) are left out
	}
	if ( n == 2 ) {
		if ( list[ 1 ]->client == cg.snap->ps.clientNum
			|| ( list[ 0 ]->client != cg.snap->ps.clientNum && list[ 1 ]->client < list[ 0 ]->client ) ) {
			t = list[ 0 ];
			list[ 0 ] = list[ 1 ];
			list[ 1 ] = t;
		}
		*right = list[ 1 ];
	}
	*left = list[ 0 ];
	return n;
}


/*
=================
CG_SB_DrawHeader

RWA: mode title and map (left), scores (centre), time and limits (right).
=================
*/
static void CG_SB_DrawHeader( float *fadeColor, float fade ) {
	vec4_t		grey, red, blue;
	const char	*s;
	char		limits[ 64 ];

	SB_SetColor( grey, 0.75f, 0.75f, 0.75f, fade );

	// RWA: left: mode title, map name under it
	CG_DrawString( SB_MARGIN, SB_TITLE_Y, CG_ModeDisplayName(), fadeColor, BIGCHAR_WIDTH, BIGCHAR_HEIGHT, 0, DS_SHADOW | DS_PROPORTIONAL );
	CG_DrawString( SB_MARGIN, SB_INFO_Y, Info_ValueForKey( CG_ConfigString( CS_SERVERINFO ), "mapname" ),
		grey, 8, 12, 0, DS_PROPORTIONAL );

	// RWA: centre: team scores (CS_SCORES1/2, same source as the HUD, so they
	// never lag the HUD by a scores update), or your place in FFA modes
	if ( cgs.gametype >= GT_TEAM ) {
		SB_SetColor( red, 1.0f, 0.3f, 0.3f, fade );
		SB_SetColor( blue, 0.35f, 0.5f, 1.0f, fade );
		CG_DrawString( 312, SB_TITLE_Y - 2, va( "%i", cgs.scores1 ), red, 20, 24, 0, DS_SHADOW | DS_RIGHT );
		CG_DrawString( 320, SB_TITLE_Y - 2, "-", fadeColor, 8, 24, 0, DS_SHADOW | DS_CENTER );
		CG_DrawString( 328, SB_TITLE_Y - 2, va( "%i", cgs.scores2 ), blue, 20, 24, 0, DS_SHADOW );
	} else if ( cgs.gametype == GT_TOURNAMENT ) {
		score_t *left, *right;

		// RWA: duel: both scores, in the same order as the cards
		if ( CG_SB_DuelPlayers( &left, &right ) == 2 ) {
			CG_DrawString( 312, SB_TITLE_Y - 2, va( "%i", left->score ), fadeColor, 20, 24, 0, DS_SHADOW | DS_RIGHT );
			CG_DrawString( 320, SB_TITLE_Y - 2, "-", fadeColor, 8, 24, 0, DS_SHADOW | DS_CENTER );
			CG_DrawString( 328, SB_TITLE_Y - 2, va( "%i", right->score ), fadeColor, 20, 24, 0, DS_SHADOW );
		}
	} else if ( cg.snap->ps.persistant[PERS_TEAM] != TEAM_SPECTATOR ) {
		s = va( "%s place with %i", CG_PlaceString( cg.snap->ps.persistant[PERS_RANK] + 1 ),
			cg.snap->ps.persistant[PERS_SCORE] );
		CG_DrawString( 320, SB_TITLE_Y, s, fadeColor, BIGCHAR_WIDTH, BIGCHAR_HEIGHT, 0, DS_SHADOW | DS_CENTER | DS_PROPORTIONAL );
	}

	// RWA: right: time, limits under it
	s = CG_SB_TimeString();
	{
		// RWA: the clock is monospaced; the warmup texts are longer and use the proportional font
		int timeFlags = DS_SHADOW | DS_RIGHT;

		if ( cg.warmup ) {
			timeFlags |= DS_PROPORTIONAL;
		}
		CG_DrawString( SCREEN_WIDTH - SB_MARGIN, SB_TITLE_Y, s, fadeColor, BIGCHAR_WIDTH, BIGCHAR_HEIGHT, 0, timeFlags );
	}
	limits[0] = '\0';
	s = CG_SB_RoundText();
	if ( s ) {
		Q_strcat( limits, sizeof( limits ), va( "%s   ", s ) );
	} else if ( cgs.gametype >= GT_CTF && cgs.capturelimit > 0 ) {
		Q_strcat( limits, sizeof( limits ), va( "Cap limit %i   ", cgs.capturelimit ) );
	} else if ( cgs.gametype < GT_CTF && cgs.fraglimit > 0 ) {
		Q_strcat( limits, sizeof( limits ), va( "Frag limit %i   ", cgs.fraglimit ) );
	}
	if ( cgs.timelimit > 0 ) {
		Q_strcat( limits, sizeof( limits ), va( "Time limit %i", cgs.timelimit ) );
	}
	CG_DrawString( SCREEN_WIDTH - SB_MARGIN, SB_INFO_Y, limits, grey, 8, 12, 0, DS_RIGHT | DS_PROPORTIONAL );

	// RWA: "Fragged by" (stock line, moved under the header)
	if ( cg.killerName[0] ) {
		s = va( "Fragged by %s", cg.killerName );
		CG_DrawString( 320, SB_KILLER_Y, s, fadeColor, 8, 12, 0, DS_SHADOW | DS_CENTER | DS_PROPORTIONAL );
	}
}


/*
=================
CG_SB_DrawTeamBand

RWA: team name, player count and (CTF) flag state over a panel.
=================
*/
static void CG_SB_DrawTeamBand( int x, team_t team, int count, float fade ) {
	vec4_t		c;
	const char	*s, *flag;
	int			status;

	CG_DrawTeamBackground( x, SB_BAND_Y, SB_PANEL_W, SB_BAND_H, 0.5f * fade, team );
	SB_SetColor( c, 1.0f, 1.0f, 1.0f, fade );
	// RWA: team name from g_redteam / g_blueteam ("" = Red / Blue), clipped to fit the band
	CG_DrawString( x + 4, SB_BAND_Y + 1, team == TEAM_RED ? cgs.redTeam : cgs.blueTeam, c, BIGCHAR_WIDTH, BIGCHAR_HEIGHT, 12, DS_SHADOW | DS_PROPORTIONAL );

	s = va( "%i player%s", count, count == 1 ? "" : "s" );
	flag = NULL;
	if ( cgs.gametype == GT_CTF ) {
		status = ( team == TEAM_RED ) ? cgs.redflag : cgs.blueflag;
		flag = ( status == 1 ) ? "flag TAKEN" : ( status == 2 ) ? "flag DROPPED" : "flag HOME";
	}
	if ( flag ) {
		s = va( "%s   %s", s, flag );
	}
	CG_DrawString( x + SB_PANEL_W - 4, SB_BAND_Y + 5, s, c, 8, 8, 0, DS_RIGHT );
}


/*
=================
CG_SB_DuelCard

RWA: one duel player's card: head, name, wins / losses, ping, big score,
then the stat lines. "score" NULL draws an empty "waiting" card.
=================
*/
#define SB_DUEL_CARD_Y		60		// RWA: top of the player cards
#define SB_DUEL_CARD_H		48		// RWA: card height (head, name, score)
#define SB_DUEL_STAT_Y		112		// RWA: first stat line
#define SB_DUEL_STAT_H		14		// RWA: stat line height
#define SB_DUEL_STATS		4		// RWA: stat lines
#define SB_DUEL_GRID_Y		( SB_DUEL_STAT_Y + SB_DUEL_STATS * SB_DUEL_STAT_H + 8 )	// RWA: weapon grid labels
#define SB_DUEL_GRID_H		16		// RWA: weapon grid row height

static void CG_SB_DuelCard( int x, score_t *score, float fade ) {
	static const char *labels[ SB_DUEL_STATS ] = { "K/D", "Damage given", "Damage taken", "Accuracy" };
	clientInfo_t	*ci;
	vec4_t			c, grey, bg, cc;
	vec3_t			headAngles;
	int				i, w;
	const char		*s;

	w = SB_PANEL_W;
	SB_SetColor( c, 1.0f, 1.0f, 1.0f, fade );
	SB_SetColor( grey, 0.7f, 0.7f, 0.7f, fade );

	if ( !score || score->client < 0 || score->client >= cgs.maxclients
		|| !cgs.clientinfo[ score->client ].infoValid ) {
		SB_SetColor( bg, 1.0f, 1.0f, 1.0f, 0.06f * fade );
		CG_FillRect( x, SB_DUEL_CARD_Y, w, SB_DUEL_CARD_H, bg );
		CG_DrawString( x + w / 2, SB_DUEL_CARD_Y + ( SB_DUEL_CARD_H - 12 ) / 2, "Waiting for an opponent",
			grey, 8, 12, 0, DS_CENTER | DS_PROPORTIONAL );
		return;
	}
	ci = &cgs.clientinfo[ score->client ];

	// RWA: card background, brighter for you
	SB_SetColor( bg, 1.0f, 1.0f, 1.0f, ( score->client == cg.snap->ps.clientNum ? 0.22f : 0.10f ) * fade );
	CG_FillRect( x, SB_DUEL_CARD_Y, w, SB_DUEL_CARD_H, bg );

	VectorClear( headAngles );
	headAngles[YAW] = 180;
	CG_DrawHead( x + 4, SB_DUEL_CARD_Y + 4, SB_DUEL_CARD_H - 8, SB_DUEL_CARD_H - 8, score->client, headAngles );

	// RWA: duel card has no separate badge, so overlay the translucent ready
	// check on the lower right of the head, leaving the name in its usual place
	if ( cg.scoresExtended && ( score->sbFlags & RWA_SBF_READY ) && cgs.media.readyCheckShader ) {
		SB_SetColor( cc, 1.0f, 1.0f, 1.0f, fade );
		trap_R_SetColor( cc );
		CG_DrawPic( x + SB_DUEL_CARD_H - 20, SB_DUEL_CARD_Y + SB_DUEL_CARD_H - 20, 16, 16, cgs.media.readyCheckShader );
		trap_R_SetColor( NULL );
	}
	CG_SB_DrawName( x + SB_DUEL_CARD_H + 2, SB_DUEL_CARD_Y + 8, score->client, c, 6, SB_QL_FONT_H,
		w - SB_DUEL_CARD_H - 2 - 80, DS_SHADOW | DS_PROPORTIONAL );

	// RWA: wins / losses (tourney session counts), ready on the end screen
	s = va( "W %i  L %i", ci->wins, ci->losses );
	CG_DrawString( x + SB_DUEL_CARD_H + 2, SB_DUEL_CARD_Y + 29, s, grey, 6, SB_QL_FONT_H, 0, 0 );

	// RWA: big score and ping on the right
	SB_SetColor( cc, 1.0f, 0.85f, 0.3f, fade );
	CG_DrawString( x + w - 6, SB_DUEL_CARD_Y + 2, va( "%i", score->score ), cc, 20, 28, 0, DS_SHADOW | DS_RIGHT );
	if ( score->ping < 0 || ( cg.scoresExtended && ( score->sbFlags & RWA_SBF_CONNECTING ) ) ) {
		CG_DrawString( x + w - 6, SB_DUEL_CARD_Y + 34, "CNCT", grey, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 0, DS_RIGHT );
	} else {
		CG_SB_PingColor( score->ping, fade, cc );
		CG_DrawString( x + w - 6, SB_DUEL_CARD_Y + 34, va( "%i ms", score->ping ), cc, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 0, DS_RIGHT );
	}

	// RWA: stat lines; "-" while the server sends the old score command
	for ( i = 0; i < SB_DUEL_STATS; i++ ) {
		int y = SB_DUEL_STAT_Y + i * SB_DUEL_STAT_H;

		if ( i & 1 ) {
			SB_SetColor( bg, 1.0f, 1.0f, 1.0f, 0.06f * fade );
			CG_FillRect( x, y, w, SB_DUEL_STAT_H, bg );
		}
		switch ( i ) {
		case 0: s = CG_SB_ColumnText( score, SBC_KD ); break;
		case 1: s = cg.scoresExtended ? va( "%i", score->damage ) : "-"; break;
		case 2: s = cg.scoresExtended ? va( "%i", score->damageTaken ) : "-"; break;
		default: s = va( "%i%%", score->accuracy ); break;
		}
		CG_DrawString( x + 8, y + 1, labels[ i ], grey, 6, SB_QL_FONT_H, 0, DS_PROPORTIONAL );
		CG_DrawString( x + w - 8, y + 1, s, c, 6, SB_QL_FONT_H, 0, DS_RIGHT );
	}
}


/*
=================
CG_SB_WeaponAbbrev

RWA: short weapon names for the duel grid (the icon goes next to it when
the weapon is registered).
=================
*/
static const char *CG_SB_WeaponAbbrev( int weapon ) {
	switch ( weapon ) {
	case WP_GAUNTLET:			return "GT";
	case WP_MACHINEGUN:			return "MG";
	case WP_SHOTGUN:			return "SG";
	case WP_GRENADE_LAUNCHER:	return "GL";
	case WP_ROCKET_LAUNCHER:	return "RL";
	case WP_LIGHTNING:			return "LG";
	case WP_RAILGUN:			return "RG";
	case WP_PLASMAGUN:			return "PG";
	case WP_BFG:				return "BFG";
#ifdef MISSIONPACK
	case WP_NAILGUN:			return "NG";
	case WP_PROX_LAUNCHER:		return "PL";
	case WP_CHAINGUN:			return "CG";
#endif
	default:					return "?";
	}
}


/*
=================
CG_SB_DuelGrid

RWA: per-weapon accuracy grid under one card: weapon, accuracy,
hits / shots, kills. "rows" lists the weapons to draw (the same rows on
both sides so they line up).
=================
*/
static void CG_SB_DuelGrid( int x, score_t *score, const int *rows, int numRows, float fade ) {
	rwaWeaponStats_t	*ws;
	vec4_t				c, grey, bg;
	int					i, i2, w, y, wp;
	qboolean			valid;

	w = SB_PANEL_W;
	SB_SetColor( c, 1.0f, 1.0f, 1.0f, fade );
	SB_SetColor( grey, 0.7f, 0.7f, 0.7f, fade );

	if ( !score || score->client < 0 || score->client >= MAX_CLIENTS ) {
		return;
	}
	ws = &cg.weaponStats[ score->client ];
	valid = ( cg.scoresExtended && cg.scoresSerial > 0 && ws->serial == cg.scoresSerial ) ? qtrue : qfalse;

	CG_DrawString( x + 4, SB_DUEL_GRID_Y, "Weapon", grey, SB_LABEL_W, TINYCHAR_HEIGHT, 0, 0 );
	CG_DrawString( x + 120, SB_DUEL_GRID_Y, "Acc", grey, SB_LABEL_W, TINYCHAR_HEIGHT, 0, DS_RIGHT );
	CG_DrawString( x + 230, SB_DUEL_GRID_Y, "Hits/Shots", grey, SB_LABEL_W, TINYCHAR_HEIGHT, 0, DS_RIGHT );
	CG_DrawString( x + w - 6, SB_DUEL_GRID_Y, "Kills", grey, SB_LABEL_W, TINYCHAR_HEIGHT, 0, DS_RIGHT );

	if ( !valid ) {
		CG_DrawString( x + 4, SB_DUEL_GRID_Y + SB_COLHDR_H + 2, "No weapon stats from the server yet",
			grey, 8, 12, 0, DS_PROPORTIONAL );
		return;
	}

	for ( i = 0; i < numRows; i++ ) {
		wp = rows[ i ];
		y = SB_DUEL_GRID_Y + SB_COLHDR_H + i * SB_DUEL_GRID_H;
		if ( i & 1 ) {
			SB_SetColor( bg, 1.0f, 1.0f, 1.0f, 0.06f * fade );
			CG_FillRect( x, y, w, SB_DUEL_GRID_H, bg );
		}
		if ( cg_weapons[ wp ].registered && cg_weapons[ wp ].weaponIcon ) {
			trap_R_SetColor( c );
			CG_DrawPic( x + 4, y + 2, 12, 12, cg_weapons[ wp ].weaponIcon );
			trap_R_SetColor( NULL );
		}
		CG_DrawString( x + 20, y + 2, CG_SB_WeaponAbbrev( wp ), c, 6, SB_QL_FONT_H, 0, 0 );
		// RWA: gauntlet shots are not counted (as in the stock accuracy), so only kills
		if ( ws->shots[ wp ] > 0 ) {
			// RWA: a missile fired before a stats reset can land after it, so cap at 100%
			i2 = ws->hits[ wp ] < ws->shots[ wp ] ? ws->hits[ wp ] : ws->shots[ wp ];
			CG_DrawString( x + 120, y + 2, va( "%i%%", i2 * 100 / ws->shots[ wp ] ), c, 6, SB_QL_FONT_H, 0, DS_RIGHT );
			CG_DrawString( x + 230, y + 2, va( "%i/%i", ws->hits[ wp ], ws->shots[ wp ] ), c, 6, SB_QL_FONT_H, 0, DS_RIGHT );
		} else {
			CG_DrawString( x + 120, y + 2, "-", grey, 6, SB_QL_FONT_H, 0, DS_RIGHT );
			CG_DrawString( x + 230, y + 2, "-", grey, 6, SB_QL_FONT_H, 0, DS_RIGHT );
		}
		CG_DrawString( x + w - 6, y + 2, va( "%i", ws->kills[ wp ] ), c, 6, SB_QL_FONT_H, 0, DS_RIGHT );
	}
}


/*
=================
CG_SB_DrawDuel

RWA: duel board (QL / CPMA style): two player cards side by side, stat
lines, a per-weapon accuracy grid under each, the queue in the strip.
=================
*/
static void CG_SB_DrawDuel( float *fadeColor, float fade ) {
	score_t		*left, *right;
	int			rows[ WP_NUM_WEAPONS ];
	int			i, n, wp, specs, stripLines, stripH, maxRows, bottom;
	vec4_t		bg;
	rwaWeaponStats_t	*wl, *wr;

	CG_SB_DuelPlayers( &left, &right );

	// RWA: room for the spectator (queue) strip at the bottom
	specs = 0;
	for ( i = 0; i < MAX_CLIENTS; i++ ) {
		if ( cgs.clientinfo[ i ].infoValid && cgs.clientinfo[ i ].team == TEAM_SPECTATOR ) {
			specs++;
		}
	}
	stripLines = CG_SB_StripLines( specs );
	stripH = stripLines ? SB_STRIP_GAP + stripLines * SB_STRIP_LINE_H : 0;
	stripH += CG_SB_AwardRowHeight();	// RWA: award row (TODO 20)
	maxRows = ( SB_BOTTOM - stripH - ( SB_DUEL_GRID_Y + SB_COLHDR_H ) ) / SB_DUEL_GRID_H;

	// RWA: weapons either player fired or killed with (grapple left out)
	wl = ( left && left->client >= 0 && left->client < MAX_CLIENTS
		&& cg.weaponStats[ left->client ].serial == cg.scoresSerial ) ? &cg.weaponStats[ left->client ] : NULL;
	wr = ( right && right->client >= 0 && right->client < MAX_CLIENTS
		&& cg.weaponStats[ right->client ].serial == cg.scoresSerial ) ? &cg.weaponStats[ right->client ] : NULL;
	n = 0;
	for ( wp = WP_NONE + 1; wp < WP_NUM_WEAPONS && n < maxRows; wp++ ) {
		if ( wp == WP_GRAPPLING_HOOK ) {
			continue;
		}
		if ( ( wl && ( wl->shots[ wp ] > 0 || wl->kills[ wp ] > 0 ) )
			|| ( wr && ( wr->shots[ wp ] > 0 || wr->kills[ wp ] > 0 ) ) ) {
			rows[ n++ ] = wp;
		}
	}

	// RWA: dark backing, header, cards, grids
	SB_SetColor( bg, 0.0f, 0.0f, 0.0f, 0.45f * fade );
	CG_FillRect( cgs.screenXmin, 0, cgs.screenXmax - cgs.screenXmin, SB_BOTTOM, bg );
	CG_SB_DrawHeader( fadeColor, fade );

	CG_SB_DuelCard( SB_MARGIN, left, fade );
	CG_SB_DuelCard( SB_MARGIN + SB_PANEL_W + SB_GUTTER, right, fade );
	CG_SB_DuelGrid( SB_MARGIN, left, rows, n, fade );
	CG_SB_DuelGrid( SB_MARGIN + SB_PANEL_W + SB_GUTTER, right, rows, n, fade );

	// RWA: the queue right under the grid, then the award row
	bottom = SB_DUEL_GRID_Y + SB_COLHDR_H + ( n > 0 ? n : 1 ) * SB_DUEL_GRID_H;
	if ( stripLines ) {
		CG_SB_DrawSpectatorStrip( bottom + SB_STRIP_GAP, fade );
		bottom += SB_STRIP_GAP + stripLines * SB_STRIP_LINE_H;
	}
	CG_SB_DrawAwardRow( bottom + SB_STRIP_GAP, fade );
}


/*
=================
CG_SB_MapVoteActive

RWA: true while an end-of-match pool vote configstring is set.
=================
*/
static qboolean CG_SB_MapVoteActive( void ) {
	const char	*mapsCS;

	mapsCS = CG_ConfigString( CS_MAPVOTE );
	return ( mapsCS && mapsCS[0] ) ? qtrue : qfalse;
}

/*
=================
CG_SB_DrawMapVote

RWA: the clickable vote itself is a q3_ui menu (ui_eom_mapvote.c).
This opens that menu at intermission, keeps it open, and publishes the
countdown for the UI. SB_* layout constants are unchanged.
=================
*/
static void CG_SB_DrawMapVote( float fade ) {
	const char		*mapsCS;
	const char		*endStr;
	int				end, left, y;
	vec4_t			bg, c;
	static qboolean	openedThisVote;

	if ( !CG_SB_Intermission() || !CG_SB_MapVoteActive() ) {
		openedThisVote = qfalse;
		return;
	}
	mapsCS = CG_ConfigString( CS_MAPVOTE );
	endStr = Info_ValueForKey( mapsCS, "end" );
	end = endStr && endStr[0] ? atoi( endStr ) : 0;
	left = 0;
	if ( end > cg.time ) {
		left = ( end - cg.time + 999 ) / 1000;
	}
	trap_Cvar_Set( "ui_mapVoteLeft", va( "%i", left ) );

	// RWA: open the UI menu and restore it if anything removed it
	{
		static int lastOpen;
		if ( !openedThisVote || ( !( trap_Key_GetCatcher() & KEYCATCH_UI )
			&& ( cg.time - lastOpen > 500 || cg.time < lastOpen ) ) ) {
			openedThisVote = qtrue;
			lastOpen = cg.time;
			trap_SendConsoleCommand( "mapvotemenu\n" );
		}
	}

	// RWA: hint only when the UI menu is not already up
	if ( ( trap_Key_GetCatcher() & KEYCATCH_UI ) || fade <= 0.0f ) {
		return;
	}
	y = SB_BOTTOM - 28;
	SB_SetColor( bg, 0.0f, 0.0f, 0.0f, 0.80f * fade );
	CG_FillRect( cgs.screenXmin, y, cgs.screenXmax - cgs.screenXmin, 28, bg );
	SB_SetColor( c, 1.0f, 1.0f, 1.0f, fade );
	{
		// RWA: 1-N matches the cards actually offered (not always 3)
		int n, i;
		const char *mv;
		n = 0;
		for ( i = 0; i < 3; i++ ) {
			mv = Info_ValueForKey( mapsCS, va( "map_%i", i ) );
			if ( mv && mv[0] ) {
				n++;
			}
		}
		if ( n < 1 ) {
			n = 1;
		}
		CG_DrawString( 320, y + 8,
			va( "MAP VOTE OPEN  —  type /mapvotemenu to reopen, or /vote 1-%i    (%i s left)", n, left ),
			c, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 0, DS_CENTER );
	}
}


/*
=================
CG_SB_DrawBoard

RWA: the whole scoreboard. Teams side by side (red left, blue right); FFA
modes in one list, two lists once there are more than SB_FFA_SPLIT players.
Rows are as tall as fit; spectators go in a strip under the rows.
=================
*/
static void CG_SB_DrawBoard( float *fadeColor, float fade ) {
	score_t			*listA[ MAX_CLIENTS ], *listB[ MAX_CLIENTS ];
	int				ranks[ MAX_CLIENTS ];	// RWA: FFA ranks over the whole list (ties share a rank)
	int				nA, nB, specs, stripLines, stripH, rowsTop, avail, rows, h, maxRows;
	int				drawnA, drawnB, xA, xB, w, fixedW, i;
	sbRowStyle_t	st;
	sbColumns_t		cols;
	qboolean		team, rank;
	vec4_t			bg;

	// RWA: duel has its own layout (cards and weapon grid)
	if ( cgs.gametype == GT_TOURNAMENT ) {
		CG_SB_DrawDuel( fadeColor, fade );
		return;
	}

	team = ( cgs.gametype >= GT_TEAM ) ? qtrue : qfalse;

	// RWA: who goes where
	if ( team ) {
		nA = CG_SB_Collect( TEAM_RED, listA );
		nB = CG_SB_Collect( TEAM_BLUE, listB );
		rows = nA > nB ? nA : nB;
		rowsTop = SB_COLHDR_TEAM_Y + SB_COLHDR_H;
	} else {
		nA = CG_SB_Collect( TEAM_FREE, listA );
		nB = 0;
		for ( i = 0; i < nA; i++ ) {
			ranks[ i ] = ( i > 0 && listA[ i ]->score == listA[ i - 1 ]->score ) ? ranks[ i - 1 ] : i + 1;
		}
		if ( nA > SB_FFA_SPLIT ) {
			nB = nA / 2;
			nA -= nB;
			for ( i = 0; i < nB; i++ ) {
				listB[ i ] = listA[ nA + i ];
			}
		}
		rows = nA;
		rowsTop = SB_COLHDR_FFA_Y + SB_COLHDR_H;
	}
	if ( rows < 1 ) {
		rows = 1;
	}

	// RWA: room for the spectator strip, then the tallest rows that fit
	specs = 0;
	for ( i = 0; i < MAX_CLIENTS; i++ ) {
		if ( cgs.clientinfo[ i ].infoValid && cgs.clientinfo[ i ].team == TEAM_SPECTATOR ) {
			specs++;
		}
	}
	stripLines = CG_SB_StripLines( specs );
	stripH = stripLines ? SB_STRIP_GAP + stripLines * SB_STRIP_LINE_H : 0;
	stripH += CG_SB_AwardRowHeight();	// RWA: award row (TODO 20)
	// RWA: leave a band for the UI map-vote menu; do not change SB_BOTTOM
	avail = SB_BOTTOM - stripH - rowsTop;
	if ( CG_SB_MapVoteActive() ) {
		avail = SCREEN_HEIGHT - RWA_MV_BAND - stripH - rowsTop;	// RWA: end exactly at the top of the vote panel
	}
	h = CG_SB_PickRowHeight( rows, avail );
	maxRows = avail / h;
	CG_SB_RowStyle( &st, h );
	if ( team || nB > 0 ) {
		st.head = qfalse;	// RWA: heads only in the single full-width list
	}

	// RWA: panel geometry
	if ( team || nB > 0 ) {
		w = SB_PANEL_W;
		xA = SB_MARGIN;
		xB = SB_MARGIN + SB_PANEL_W + SB_GUTTER;
	} else {
		w = SB_FULL_W;
		xA = SB_MARGIN;
		xB = 0;
	}
	rank = team ? qfalse : qtrue;
	fixedW = st.markerW + 2 + ( rank ? st.rankW : 0 ) + ( st.head ? st.h - 2 : 0 );

	// RWA: keep every column: try the normal glyph width first, then narrower
	// number glyphs until the name has SB_NAME_PREF_W; only when even the
	// narrowest do not leave SB_NAME_MIN_W are columns dropped (last resort,
	// Acc first). This is what makes 50+ player FFA boards fit.
	{
		static const int glyphs[] = { 6, 5 };	// RWA: narrower numbers only when needed to keep names readable
		int g;

		for ( g = 0; g < ARRAY_LEN( glyphs ); g++ ) {
			int gw = glyphs[ g ] < st.fontW ? glyphs[ g ] : st.fontW;
			qboolean last = ( g == ARRAY_LEN( glyphs ) - 1 ) ? qtrue : qfalse;

			CG_SB_BuildColumns( &cols, w, fixedW, st.compact, gw, st.fontH, last );
			if ( w - fixedW - cols.width >= SB_NAME_PREF_W ) {
				break;
			}
		}
	}

	// RWA: dark backing behind the board, full screen width
	SB_SetColor( bg, 0.0f, 0.0f, 0.0f, 0.45f * fade );
	CG_FillRect( cgs.screenXmin, 0, cgs.screenXmax - cgs.screenXmin, SB_BOTTOM, bg );

	CG_SB_DrawHeader( fadeColor, fade );

	if ( team ) {
		CG_SB_DrawTeamBand( xA, TEAM_RED, nA, fade );
		CG_SB_DrawTeamBand( xB, TEAM_BLUE, nB, fade );
	}

	// RWA: column headers
	CG_SB_DrawColumnHeader( xA, rowsTop - SB_COLHDR_H, w, xA + ( rank ? st.rankW : 0 ) + st.markerW + 2, &cols, rank ? st.rankW : 0, fade );
	if ( team || nB > 0 ) {
		CG_SB_DrawColumnHeader( xB, rowsTop - SB_COLHDR_H, w, xB + ( rank ? st.rankW : 0 ) + st.markerW + 2, &cols, rank ? st.rankW : 0, fade );
	}

	// RWA: team tint behind each team's rows
	if ( team ) {
		CG_DrawTeamBackground( xA, rowsTop, w, ( nA < maxRows ? nA : maxRows ) * h, 0.2f * fade, TEAM_RED );
		CG_DrawTeamBackground( xB, rowsTop, w, ( nB < maxRows ? nB : maxRows ) * h, 0.2f * fade, TEAM_BLUE );
	}

	drawnA = CG_SB_DrawPanel( xA, rowsTop, w, listA, nA, maxRows, &st, &cols, rank ? ranks : NULL, fade );
	drawnB = 0;
	if ( team || nB > 0 ) {
		drawnB = CG_SB_DrawPanel( xB, rowsTop, w, listB, nB, maxRows, &st, &cols, rank ? ranks + nA : NULL, fade );
	}

	// RWA: spectator strip right under the rows, then the award row
	i = rowsTop + ( drawnA > drawnB ? drawnA : drawnB ) * h;
	if ( stripLines ) {
		CG_SB_DrawSpectatorStrip( i + SB_STRIP_GAP, fade );
		i += SB_STRIP_GAP + stripLines * SB_STRIP_LINE_H;
	}
	CG_SB_DrawAwardRow( i + SB_STRIP_GAP, fade );

}

// RWA: independent of the scoreboard layout, so duel and every other mode
// open the end-of-match vote
void CG_UpdateIntermissionMapVote( void ) {
	CG_SB_DrawMapVote( 1.0f );
}


/*
=================
CG_SB_NotifyHidden

RWA: the engine draws its notify lines (chat, kills, votes, server prints) at
the top left, over everything the cgame draws, so they printed over the
board's header. While the in-match board is up the cgame asks the engine to
hide them (con_hideNotify); they come back, if still young enough, when the
board goes. Intermission leaves them visible so end-of-match chat can be read.
Only written when the state changes.
=================
*/
void CG_SB_NotifyHidden( qboolean hide ) {
	if ( hide == cg.sbNotifyHidden ) {
		return;
	}
	cg.sbNotifyHidden = hide;
	trap_Cvar_Set( "con_hideNotify", hide ? "1" : "0" );
}


/*
=================
CG_DrawOldScoreboard

Draw the normal in-game scoreboard
RWA: now the redesigned board (CG_SB_DrawBoard)
=================
*/
static qboolean CG_DrawOldScoreboardBody( void );

qboolean CG_DrawOldScoreboard( void ) {
	qboolean up = CG_DrawOldScoreboardBody();

	// RWA: hide notify only on the in-match board, not at intermission
	CG_SB_NotifyHidden( up && !CG_SB_Intermission() );
	return up;
}

static qboolean CG_DrawOldScoreboardBody( void ) {
	float	fade;
	float	*fadeColor;
	int		i;

	// don't draw anything if the menu or console is up
	// RWA: except during intermission, when the scoreboard always stays visible
	if ( cg_paused.integer && !CG_SB_Intermission() ) {
		cg.deferredPlayerLoading = 0;
		return qfalse;
	}

	if ( cgs.gametype == GT_SINGLE_PLAYER && cg.predictedPlayerState.pm_type == PM_INTERMISSION ) {
		cg.deferredPlayerLoading = 0;
		return qfalse;
	}

	// don't draw scoreboard during death while warmup up
	if ( cg.warmup && !cg.showScores && !CG_SB_Intermission() ) {
		return qfalse;
	}

	if ( cg.showScores || cg.predictedPlayerState.pm_type == PM_DEAD ||
		 cg.predictedPlayerState.pm_type == PM_INTERMISSION || CG_SB_Intermission() ) {
		fade = 1.0;
		fadeColor = colorWhite;
	} else {
		fadeColor = CG_FadeColor( cg.scoreFadeTime, FADE_TIME );
		
		if ( !fadeColor ) {
			// next time scoreboard comes up, don't print killer
			cg.deferredPlayerLoading = 0;
			cg.killerName[0] = 0;
			return qfalse;
		}
		fade = fadeColor[3];
	}

	// RWA: clear click bounds; only rows drawn this frame get new ones
	for ( i = 0; i < cg.numScores; i++ ) {
		cg.scores[ i ].minx = cg.scores[ i ].maxx = 0;
		cg.scores[ i ].miny = cg.scores[ i ].maxy = 0;
	}

	CG_SB_DrawBoard( fadeColor, fade );

	// load any models that have been deferred
	if ( ++cg.deferredPlayerLoading > 10 ) {
		CG_LoadDeferredPlayers();
	}

	return qtrue;
}

//================================================================================


/*
=================
CG_DrawTourneyScoreboard

Draw the oversize scoreboard for tournements
RWA: dedicated scoreboard spectators (PMF_SCOREBOARD) now get the normal
board on a solid background; the old 64 px rows broke past five players.
=================
*/
void CG_DrawOldTourneyScoreboard( void ) {
	vec4_t			color;
	int				i;

	// request more scores regularly
	if ( cg.scoresRequestTime + 2000 < cg.time ) {
		cg.scoresRequestTime = cg.time;
		trap_SendClientCommand( "score" );
	}

	// draw the dialog background
	color[0] = color[1] = color[2] = 0.2f;
	color[3] = 1;
	CG_FillScreen( color );

	// RWA: same board as Tab, always fully visible
	for ( i = 0; i < cg.numScores; i++ ) {
		cg.scores[ i ].minx = cg.scores[ i ].maxx = 0;
		cg.scores[ i ].miny = cg.scores[ i ].maxy = 0;
	}
	CG_SB_NotifyHidden( qtrue );	// RWA: this board is always up
	CG_SB_DrawBoard( colorWhite, 1.0f );
}


/*
===============================================================================

RWA: STATS PANEL (TODO 12, TODO 43)

CPMA style: slides in from the left at the bottom left in 0.15 s. While
+wstats is held it shows live stats (asked from the server every 2 s); at
the end of the match it comes up by itself and goes away on Tab or after
cg_wstatsTime seconds (0 = until Tab). At the end of the match each press
of +wstats toggles it off or on. Stats the server already sends:
score, kills, deaths, efficiency, CTF caps/assists/defends, accuracy and
per-weapon hits/attacks/kills, damage given/taken. In duel both players
are shown side by side (the OSP-style duel panel).

===============================================================================
*/

#define WSTATS_SLIDE_TIME	150		// RWA: slide in/out (ms)
#define WSTATS_W			204		// RWA: one player's panel width (fits Kills and Eff 100% cleanly)
#define WSTATS_LINE			10		// RWA: line height
#define WSTATS_REQUEST		2000	// RWA: live refresh while held (ms)

static void CG_WStatsRequest( void ) {
	if ( cg.demoPlayback ) {
		return;
	}
	cg.wstatsRequestTime = cg.time;
	trap_SendClientCommand( "wstats" );
	if ( !CG_SB_Intermission() ) {
		cg.scoresRequestTime = cg.time;
		trap_SendClientCommand( "score" );
	}
}

static void CG_WStatsStartIntermission( void ) {
	cg.wstatsAutoTime = cg.time ? cg.time : 1;
	cg.wstatsAutoDone = qfalse;
	cg.wstatsLastShowScores = cg.showScores;
	CG_WStatsRequest();
}

void CG_WStatsDown_f( void ) {
	if ( CG_SB_Intermission() ) {
		char dismiss[8];

		// RWA: apply a dismissal or timeout that happened before this press
		trap_Cvar_VariableStringBuffer( "ui_wstatsDismiss", dismiss, sizeof( dismiss ) );
		if ( atoi( dismiss ) ) {
			trap_Cvar_Set( "ui_wstatsDismiss", "0" );
			if ( cg.wstatsAutoTime ) {
				cg.wstatsAutoDone = qtrue;
			}
		}
		if ( cg.wstatsAutoTime && !cg.wstatsAutoDone && cg_wstatsTime.integer > 0
			&& cg.time - cg.wstatsAutoTime > cg_wstatsTime.integer * 1000 ) {
			cg.wstatsAutoDone = qtrue;
		}
		// RWA: each press toggles the end-of-match panel; release does nothing here
		if ( !cg.wstatsAutoTime && !cg.wstatsAutoDone ) {
			CG_WStatsStartIntermission();
		}
		cg.wstatsAutoDone = !cg.wstatsAutoDone;
		cg.wstatsHeld = qfalse;
		if ( cg.wstatsAutoDone ) {
			trap_Cvar_Set( "ui_wstatsOverlay", "0" );
		} else {
			// give a reopened panel its normal display time and refresh its data
			cg.wstatsAutoTime = cg.time ? cg.time : 1;
			if ( cg.wstatsRequestTime + 1000 < cg.time || cg.wstatsRequestTime > cg.time ) {
				CG_WStatsRequest();
			}
		}
		return;
	}
	cg.wstatsHeld = qtrue;
	if ( cg.wstatsRequestTime + 1000 < cg.time || cg.wstatsRequestTime > cg.time ) {
		CG_WStatsRequest();
	}
}

void CG_WStatsUp_f( void ) {
	cg.wstatsHeld = qfalse;
}

static const score_t *CG_WStatsScore( int client ) {
	int i;

	for ( i = 0; i < cg.numScores; i++ ) {
		if ( cg.scores[ i ].client == client ) {
			return &cg.scores[ i ];
		}
	}
	return NULL;
}

/*
=================
CG_WStatsLines

RWA: how many lines one player's panel needs.
=================
*/
static int CG_WStatsWeaponRows( int client, int *rows ) {
	const rwaWeaponStats_t *ws;
	int wp, n = 0;

	if ( client < 0 || client >= MAX_CLIENTS || !cg.weaponStats[ client ].time ) {
		return 0;
	}
	ws = &cg.weaponStats[ client ];
	for ( wp = WP_NONE + 1; wp < WP_NUM_WEAPONS; wp++ ) {
		if ( wp == WP_GRAPPLING_HOOK ) {
			continue;
		}
		if ( ws->shots[ wp ] > 0 || ws->kills[ wp ] > 0 ) {
			rows[ n++ ] = wp;
		}
	}
	return n;
}

static int CG_WStatsLines( int client ) {
	int rows[ WP_NUM_WEAPONS ];
	int n = CG_WStatsWeaponRows( client, rows );

	// name, totals, (CTF line), weapon header + rows, damage
	return 2 + ( cgs.gametype >= GT_CTF ? 1 : 0 ) + ( n ? 1 + n : 0 ) + ( CG_SB_Instagib() ? 0 : 1 );
}

/*
=================
CG_WStatsDrawPlayer

RWA: one player's panel at x, from y down, h high.
=================
*/
static void CG_WStatsDrawPlayer( float x, float y, float h, int client ) {
	const score_t			*sc;
	const rwaWeaponStats_t	*ws;
	clientInfo_t			*ci;
	int						rows[ WP_NUM_WEAPONS ];
	int						n, i, wp, eff, acc;
	vec4_t					bg, label;
	float					yy;

	ci = &cgs.clientinfo[ client ];
	sc = CG_WStatsScore( client );

	if ( cgs.gametype >= GT_TEAM && ( ci->team == TEAM_RED || ci->team == TEAM_BLUE ) ) {
		CG_DrawTeamBackground( x, y, WSTATS_W, h, 0.45f, ci->team );
	} else {
		SB_SetColor( bg, 0.0f, 0.0f, 0.0f, 0.45f );
		CG_FillRect( x, y, WSTATS_W, h, bg );
	}
	SB_SetColor( label, 0.75f, 0.75f, 0.75f, 1.0f );

	yy = y + 3;
	CG_DrawString( x + 4, yy, ci->name, colorWhite, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 22, DS_SHADOW );
	yy += WSTATS_LINE;

	if ( sc ) {
		eff = ( sc->kills + sc->deaths ) > 0 ? sc->kills * 100 / ( sc->kills + sc->deaths ) : 0;
		CG_DrawString( x + 4, yy, va( "^3Score^7 %i ^3K^7 %i ^3D^7 %i ^3Eff^7 %i%%", sc->score, sc->kills, sc->deaths, eff ),
			colorWhite, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 0, DS_SHADOW );
	} else {
		CG_DrawString( x + 4, yy, "no stats yet", label, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 0, DS_SHADOW );
	}
	yy += WSTATS_LINE;

	if ( cgs.gametype >= GT_CTF ) {
		if ( sc ) {
			CG_DrawString( x + 4, yy, va( "^3Caps^7 %i ^3Ast^7 %i ^3Def^7 %i", sc->captures, sc->assistCount, sc->defendCount ),
				colorWhite, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 0, DS_SHADOW );
		}
		yy += WSTATS_LINE;
	}

	n = CG_WStatsWeaponRows( client, rows );
	if ( n ) {
		ws = &cg.weaponStats[ client ];
		// RWA: aligned columns inside WSTATS_W using JetBrains Mono ExtraBold headers
		CG_DrawString( x + 4, yy, "Weapon", label, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 0, DS_SHADOW | DS_MONO );
		CG_DrawString( x + 92, yy, "Acc", label, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 0, DS_SHADOW | DS_RIGHT | DS_MONO );
		CG_DrawString( x + 158, yy, "Hits/Atts", label, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 0, DS_SHADOW | DS_RIGHT | DS_MONO );
		CG_DrawString( x + WSTATS_W - 6, yy, "Kills", label, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 0, DS_SHADOW | DS_RIGHT | DS_MONO );
		yy += WSTATS_LINE;
		for ( i = 0; i < n; i++ ) {
			wp = rows[ i ];
			acc = ws->shots[ wp ] > 0 ? ws->hits[ wp ] * 100 / ws->shots[ wp ] : 0;
			if ( cg_weapons[ wp ].weaponIcon ) {
				CG_DrawPic( x + 4, yy, 8, 8, cg_weapons[ wp ].weaponIcon );
			}
			CG_DrawString( x + 14, yy, CG_SB_WeaponAbbrev( wp ), colorWhite, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 0, DS_SHADOW );
			CG_DrawString( x + 92, yy, va( "%i%%", acc ), colorWhite, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 0, DS_SHADOW | DS_RIGHT );
			CG_DrawString( x + 158, yy, va( "%i/%i", ws->hits[ wp ], ws->shots[ wp ] ), colorWhite, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 0, DS_SHADOW | DS_RIGHT );
			CG_DrawString( x + WSTATS_W - 6, yy, va( "%i", ws->kills[ wp ] ), colorWhite, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 0, DS_SHADOW | DS_RIGHT );
			yy += WSTATS_LINE;
		}
	}

	if ( !CG_SB_Instagib() && sc ) {
		CG_DrawString( x + 4, yy, va( "^3Dmg given^7 %i ^3taken^7 %i", sc->damage, sc->damageTaken ),
			colorWhite, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 0, DS_SHADOW );
	}
}

/*
=================
CG_DrawStatsPanel
=================
*/
void CG_DrawStatsPanel( void ) {
	qboolean	intermission, want;
	score_t		*left, *right;
	int			clients[ 2 ], num, i, lines, maxLines;
	float		frac, x, y, h, w, bottom;
	char		dismiss[ 8 ];	// RWA

	if ( !cg.snap ) {
		return;
	}
	intermission = CG_SB_Intermission();

	// RWA: a click or Escape in the end-of-match map vote menu dismisses the
	// end-of-match stats panel (the menu sets ui_wstatsDismiss)
	trap_Cvar_VariableStringBuffer( "ui_wstatsDismiss", dismiss, sizeof( dismiss ) );	// RWA
	if ( intermission && atoi( dismiss ) ) {
		trap_Cvar_Set( "ui_wstatsDismiss", "0" );
		if ( cg.wstatsAutoTime && !cg.wstatsAutoDone ) {
			cg.wstatsAutoDone = qtrue;
		}
	}

	// end of match: up by itself until Tab or cg_wstatsTime (or a click or
	// Escape in the map vote menu, above)
	if ( intermission ) {
		if ( !cg.wstatsAutoTime && !cg.wstatsAutoDone ) {
			CG_WStatsStartIntermission();
		}
		if ( cg.wstatsAutoTime && !cg.wstatsAutoDone ) {
			if ( cg.showScores && !cg.wstatsLastShowScores ) {
				cg.wstatsAutoDone = qtrue;	// Tab
			} else if ( cg_wstatsTime.integer > 0 && cg.time - cg.wstatsAutoTime > cg_wstatsTime.integer * 1000 ) {
				cg.wstatsAutoDone = qtrue;
			}
		}
	} else {
		cg.wstatsAutoTime = 0;
		cg.wstatsAutoDone = qfalse;
		trap_Cvar_Set( "ui_wstatsOverlay", "0" );	// RWA
	}
	cg.wstatsLastShowScores = cg.showScores;

	want = intermission ? ( cg.wstatsAutoTime && !cg.wstatsAutoDone ) : cg.wstatsHeld;
	if ( want != cg.wstatsShown ) {
		// turn around mid-slide without a jump
		frac = ( cg.time - cg.wstatsSlideTime ) / (float)WSTATS_SLIDE_TIME;
		if ( frac > 1.0f || frac < 0.0f ) {
			frac = 1.0f;
		}
		cg.wstatsSlideTime = cg.time - (int)( ( 1.0f - frac ) * WSTATS_SLIDE_TIME );
		cg.wstatsShown = want;
	}
	frac = ( cg.time - cg.wstatsSlideTime ) / (float)WSTATS_SLIDE_TIME;
	if ( frac > 1.0f || frac < 0.0f ) {
		frac = 1.0f;
	}
	if ( !cg.wstatsShown ) {
		frac = 1.0f - frac;
	}
	if ( frac <= 0.0f ) {
		if ( intermission ) {	// RWA: panel not drawn, so it cannot take a click or Escape
			trap_Cvar_Set( "ui_wstatsOverlay", "0" );
		}
		return;
	}

	// live refresh while held
	if ( cg.wstatsHeld && !intermission && cg.time - cg.wstatsRequestTime > WSTATS_REQUEST ) {
		CG_WStatsRequest();
	}

	// whose stats: both duel players, else you or who you follow
	num = 0;
	if ( cgs.gametype == GT_TOURNAMENT ) {
		CG_SB_DuelPlayers( &left, &right );
		if ( left ) {
			clients[ num++ ] = left->client;
		}
		if ( right ) {
			clients[ num++ ] = right->client;
		}
	}
	if ( !num ) {
		// RWA: at the end of the match, show this player's own stats even if
		// they are a free spectator, which is how a dead Clan Arena player
		// can be viewing the intermission.
		if ( intermission ) {
			clients[ num++ ] = cg.clientNum;
		} else if ( cg.snap->ps.persistant[ PERS_TEAM ] == TEAM_SPECTATOR && !( cg.snap->ps.pm_flags & PMF_FOLLOW ) ) {
			return;	// free-flying spectator: nobody to show
		} else {
			clients[ num++ ] = cg.snap->ps.clientNum;
		}
	}

	lines = 0;
	for ( i = 0; i < num; i++ ) {
		if ( clients[ i ] < 0 || clients[ i ] >= MAX_CLIENTS ) {
			return;
		}
		if ( CG_WStatsLines( clients[ i ] ) > lines ) {
			lines = CG_WStatsLines( clients[ i ] );
		}
	}
	maxLines = 30;
	if ( lines > maxLines ) {
		lines = maxLines;
	}
	h = lines * WSTATS_LINE + 4;
	w = num * WSTATS_W + ( num - 1 ) * 4;
	bottom = intermission ? SB_BOTTOM - 4 : cgs.screenYmax + 1 - 60 - 4;	// above the status bar
	if ( intermission && CG_SB_MapVoteActive() ) {
		bottom = SCREEN_HEIGHT - RWA_MV_BAND - 4;	// above the map vote
	}
	if ( !intermission && cg_drawSpeed.integer == 2 ) {
		bottom -= BIGCHAR_HEIGHT + 4;	// and the speed
	}
	y = bottom - h;
	x = cgs.screenXmin + 4 - ( 1.0f - frac ) * ( w + 8 );

	for ( i = 0; i < num; i++ ) {
		CG_WStatsDrawPlayer( x + i * ( WSTATS_W + 4 ), y, h, clients[ i ] );
	}

	// RWA: tell the map vote menu whether the end-of-match panel is up, so a
	// click or Escape dismisses the panel instead of using the vote
	if ( intermission ) {
		trap_Cvar_Set( "ui_wstatsOverlay", ( cg.wstatsAutoTime && !cg.wstatsAutoDone ) ? "1" : "0" );
	}
}

/*
=================
CG_DrawStatsPanelOverlay

RWA: the end-of-match map vote is a q3_ui menu, drawn after cgame, so it
covers the bottom of the stats panel. The vote menu runs this cgame command
at the end of its own draw, which draws the panel again on top of the vote
(and under the menu cursor). The panel state only depends on cg.time, so
drawing it twice in one frame changes nothing.
=================
*/
void CG_DrawStatsPanelOverlay( void ) {
	if ( !cg.snap || cg.levelShot || !cg_draw2D.integer ) {
		return;
	}
	if ( cg.snap->ps.pm_type != PM_INTERMISSION ) {
		return;
	}
	CG_DrawStatsPanel();
}
