// Copyright (C) 1999-2000 Id Software, Inc.
//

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

#define ART_MODEL0			"menu/art/model_0"
#define ART_MODEL1			"menu/art/model_1"
#define ART_BACK0			"menu/art/back_0"
#define ART_BACK1			"menu/art/back_1"
#define ART_FX_BASE			"menu/art/fx_base"
#define ART_FX_BLUE			"menu/art/fx_blue"
#define ART_FX_CYAN			"menu/art/fx_cyan"
#define ART_FX_GREEN		"menu/art/fx_grn"
#define ART_FX_RED			"menu/art/fx_red"
#define ART_FX_TEAL			"menu/art/fx_teal"
#define ART_SLIDER_BUTTON0	"menu/art/sliderbutt_0"	// RWA: normal slider knob (fx_white is not shipped)
#define ART_SLIDER_BUTTON1	"menu/art/sliderbutt_1"	// RWA: focused slider knob
#define ART_FX_YELLOW		"menu/art/fx_yel"

#define ID_NAME			10
#define ID_EFFECTS		12
#define ID_EFFECTS2		16	// RWA: color2 slider
#define ID_BACK			13
#define ID_MODEL		14
#define ID_MODELTYPE	15

#define MAX_NAMELENGTH	20

#define MENUTEXT_COLUMN 144

typedef struct {
	menuframework_s		menu;

	menutext_s			banner;

	menufield_s			name;
	menufield_s			shortName;	// RWA: shortName userinfo (scoreboard / HUD), empty = first 5 of the name
	menufield_s			clan;		// RWA: clan userinfo (scoreboard tag)
	char				autoShort[BG_SHORTNAME_SIZE];	// RWA: what an empty shortName shows
	menulist_s			effects;	// RWA: Effects 1 (color1)
	menulist_s			effects2;	// RWA: Effects 2 (color2)

	menubitmap_s		back;
	menubitmap_s		model;
	menubitmap_s		item_null;
	menutext_s			modeltype;

	qhandle_t			fxBasePic;
	qhandle_t			fxButton[2];	// RWA: normal slider knob, [1] = focused
	int					current_fx;
	modelAnim_t			player;
} playersettings_t;


static playersettings_t	s_playersettings;



/*
=================
PlayerSettings_SetPlayerModelType
=================
*/
static void PlayerSettings_SetPlayerModelType( void )
{
	if (UIE_PlayerInfo_IsTeamModel())
	{
		s_playersettings.modeltype.string = "Team Model";
	}
	else
	{
		s_playersettings.modeltype.string = "DM Model";
	}

	PText_Init(&s_playersettings.modeltype);
}



/*
=================
PlayerSettings_ToggleModelType
=================
*/
static void PlayerSettings_ToggleModelType( void )
{
	qboolean type;

	if (UIE_PlayerInfo_IsTeamModel()) {
		type = qfalse;
	}
	else {
		type = qtrue;
	}

	UIE_PlayerInfo_DrawTeamModel(&s_playersettings.player, type);
	PlayerSettings_SetPlayerModelType();
}




/*
=================
PlayerSettings_DrawValue

RWA: draw a Name / Short Name / Clan value with the normal field text spacing
(proportional TrueType, like MField_Draw) instead of fixed 8-pixel cells.
Unfocused: ^ color codes are hidden and color the following text (^0 = white,
as before). Focused: color codes are shown. The cursor uses the same widths.
=================
*/
static void PlayerSettings_DrawValue( menufield_s *f, qboolean focus, int x, int y, int style ) {
	char		*txt;
	char		seg[MAX_EDIT_LINE];
	char		c;
	float		*color;
	int			n;
	int			len;

	txt = f->field.buffer;
	color = g_color_table[ColorIndex(COLOR_WHITE)];

	if ( focus ) {
		// show color codes as typed: draw one character at a time so '^' is not
		// taken as a color code, placed with proportional widths
		for ( len = 0; txt[len]; len++ ) {
			UI_DrawChar( x + UI_StringWidthN( txt, len, style ), y, txt[len], style, color );
		}
	} else {
		len = 0;
		while ( (c = *txt) != 0 ) {
			if ( Q_IsColorString( txt ) ) {
				if ( len ) {
					seg[len] = 0;
					UI_DrawString( x, y, seg, style, color );
					x += UI_StringWidthN( seg, -1, style );
					len = 0;
				}
				n = ColorIndex( *(txt+1) );
				if( n == 0 ) {
					n = 7;
				}
				color = g_color_table[n];
				txt += 2;
				continue;
			}
			if ( len < MAX_EDIT_LINE - 1 ) {
				seg[len++] = c;
			}
			txt++;
		}
		if ( len ) {
			seg[len] = 0;
			UI_DrawString( x, y, seg, style, color );
		}
	}

	// draw cursor if we have focus
	if( focus ) {
		c = trap_Key_GetOverstrikeMode() ? 11 : 10;
		style &= ~UI_PULSE;
		style |= UI_BLINK;
		UI_DrawChar( x + UI_StringWidthN( f->field.buffer, f->field.cursor, style ), y, c, style, color_white );
	}
}

/*
=================
PlayerSettings_DrawName
=================
*/

/*
=================
PlayerSettings_DrawBox

RWA: framed value box like the approved Player mockup, around a name field
=================
*/
static void PlayerSettings_DrawBox( int x, int y ) {
	int		bw = 200, bh = SMALLCHAR_HEIGHT + 6;

	y -= 3;
	UI_FillRect( x, y, bw, bh, rwa_panelFill );
	UI_FillRect( x, y, bw, 1, rwa_panelEdge );
	UI_FillRect( x, y + bh - 1, bw, 1, rwa_panelEdge );
	UI_FillRect( x, y, 1, bh, rwa_panelEdge );
	UI_FillRect( x + bw - 1, y, 1, bh, rwa_panelEdge );
}

static void PlayerSettings_DrawName( void *self ) {
	menufield_s		*f;
	qboolean		focus;
	int				style;
	float			*color;
	int				basex, y;
	char			name[32];

	f = (menufield_s*)self;
	basex = f->generic.x;
	y = f->generic.y;
	focus = (f->generic.parent->cursor == f->generic.menuPosition);

	style = UI_LEFT|UI_SMALLFONT;
	color = text_color_normal;
	if( focus ) {
		style |= UI_PULSE;
		color = text_color_highlight;
	}

	UI_DrawProportionalString( basex, y, "Name", style, color );

	// draw the actual name
	basex += 64;
	y += PROP_HEIGHT;
	PlayerSettings_DrawBox( basex - 6, y );	// RWA: boxed value
	PlayerSettings_DrawValue( f, focus, basex, y, style );	// RWA: proportional spacing

	// draw at bottom also using proportional font
	Q_strncpyz( name, f->field.buffer, sizeof(name) );
	Q_CleanStr( name );
	UI_DrawProportionalString( 320, 440, name, UI_CENTER|UI_BIGFONT, text_color_normal );
}


/*
=================
PlayerSettings_DrawField

RWA: Short Name and Clan fields, drawn like the Name field
=================
*/
static void PlayerSettings_DrawField( void *self ) {
	menufield_s		*f;
	qboolean		focus;
	int				style;
	float			*color;
	int				basex, y;

	f = (menufield_s*)self;
	basex = f->generic.x;
	y = f->generic.y;
	focus = (f->generic.parent->cursor == f->generic.menuPosition);

	style = UI_LEFT|UI_SMALLFONT;
	color = text_color_normal;
	if( focus ) {
		style |= UI_PULSE;
		color = text_color_highlight;
	}

	UI_DrawProportionalString( basex, y, f->generic.name, style, color );

	basex += 64;
	y += PROP_HEIGHT;
	PlayerSettings_DrawBox( basex - 6, y );	// RWA: boxed value
	PlayerSettings_DrawValue( f, focus, basex, y, style );	// RWA: proportional spacing

	if( !focus && f == &s_playersettings.clan && !f->field.buffer[0] ) {	// RWA: cursor drawn by PlayerSettings_DrawValue
		UI_DrawString( basex, y, "none", UI_LEFT|UI_SMALLFONT, text_color_disabled );
	}
}


/*
=================
PlayerSettings_DrawEffects

RWA: shared drawer for Effects 1 (color1) and Effects 2 (color2)
=================
*/

/*
=================
PlayerSettings_EffectCodeFromStop
PlayerSettings_EffectStopFromCvar

RWA: Effects stops run left to right by hue:
red, orange, yellow, green, cyan, blue, indigo, violet, magenta, white.
Stored codes stay the original ones: 1 red, 2 green, 3 yellow, 4 blue,
5 magenta, 6 cyan, 7 white. Added colors are 8 orange, 9 indigo, 0 violet.
0 is unused.
=================
*/
static const char ps_effectCodes[10] = { '1', '8', '3', '2', '6', '4', '9', '0', '5', '7' };

static void PlayerSettings_SetEffectCvar( const char *name, int stop ) {
	char	buf[2];

	if ( stop < 0 || stop > 9 ) {
		stop = 9;
	}
	buf[0] = ps_effectCodes[stop];
	buf[1] = '\0';
	trap_Cvar_Set( name, buf );
}

static int PlayerSettings_EffectStopFromCvar( const char *name ) {
	const char	*v;
	int			i;

	v = UI_Cvar_VariableString( name );
	if ( !v[0] ) {
		return 9;
	}
	for ( i = 0; i < 10; i++ ) {
		if ( ps_effectCodes[i] == v[0] ) {
			return i;
		}
	}
	return 9;
}

static void PlayerSettings_DrawEffects( void *self ) {
	menulist_s		*item;
	qboolean		focus;
	int				style;
	float			*color;

	item = (menulist_s *)self;
	focus = (item->generic.parent->cursor == item->generic.menuPosition);

	style = UI_LEFT|UI_SMALLFONT;
	color = text_color_normal;
	if( focus ) {
		style |= UI_PULSE;
		color = text_color_highlight;
	}

	// RWA: use item label ("Effects 1" / "Effects 2")
	UI_DrawProportionalString( item->generic.x, item->generic.y, item->generic.name, style, color );

	UI_DrawHandlePic( item->generic.x + 64, item->generic.y + PROP_HEIGHT + 8, 128, 8, s_playersettings.fxBasePic );
	// RWA: normal slider knob (12x20), centered on the selected color stop
	// RWA: 10 hue stops across the 128-wide bar, centers at 10 + stop * 12
	UI_DrawHandlePic( item->generic.x + 64 + 4 + item->curvalue * 12, item->generic.y + PROP_HEIGHT + 2, 12, 20, s_playersettings.fxButton[focus ? 1 : 0] );
}


/*
=================
PlayerSettings_DrawPlayer
=================
*/
static void PlayerSettings_DrawPlayer( void *self ) {
	UIE_PlayerInfo_AnimateModel(&s_playersettings.player);
}


/*
=================
PlayerSettings_DrawMenu
=================
*/
static void PlayerSettings_MenuDraw(void)
{
	// RWA: awards removed from Player Settings
	if (uis.firstdraw)
		PlayerSettings_SetPlayerModelType();

	// RWA: while the short name is still the automatic one (or emptied), it
	// follows the player name as it is typed. A short name the player typed
	// is left alone. autoShort is kept current so saving compares against the
	// name as it is now.
	{
		char nextAuto[BG_SHORTNAME_SIZE];
		BG_ShortName( "", s_playersettings.name.field.buffer, nextAuto, sizeof( nextAuto ) );
		if ( strcmp( nextAuto, s_playersettings.autoShort ) ) {
			if ( !s_playersettings.shortName.field.buffer[0]
				|| !Q_stricmp( s_playersettings.shortName.field.buffer, s_playersettings.autoShort ) ) {
				Q_strncpyz( s_playersettings.shortName.field.buffer, nextAuto, sizeof( s_playersettings.shortName.field.buffer ) );
				s_playersettings.shortName.field.cursor = strlen( s_playersettings.shortName.field.buffer );
			}
			Q_strncpyz( s_playersettings.autoShort, nextAuto, sizeof( s_playersettings.autoShort ) );
		}
	}

	// standard menu drawing
	Menu_Draw( &s_playersettings.menu );
}


/*
=================
PlayerSettings_SaveChanges
=================
*/
static void PlayerSettings_SaveChanges( void ) {
	// name
	trap_Cvar_Set( "name", s_playersettings.name.field.buffer );

	// RWA: short name: left as the automatic first 5 of the name (or emptied) = ""
	if ( !Q_stricmp( s_playersettings.shortName.field.buffer, s_playersettings.autoShort ) ) {
		trap_Cvar_Set( "shortName", "" );
	} else {
		trap_Cvar_Set( "shortName", s_playersettings.shortName.field.buffer );
	}

	// RWA: clan tag
	trap_Cvar_Set( "clan", s_playersettings.clan.field.buffer );

	// effects color 1 and 2
	PlayerSettings_SetEffectCvar( "color1", s_playersettings.effects.curvalue );	// RWA: hue stop to color code
	PlayerSettings_SetEffectCvar( "color2", s_playersettings.effects2.curvalue );	// RWA
}


/*
=================
PlayerSettings_MenuKey
=================
*/
static sfxHandle_t PlayerSettings_MenuKey( int key ) {
	if( key == K_MOUSE2 || key == K_ESCAPE ) {
		PlayerSettings_SaveChanges();
	}
	// RWA: a click on an Effects bar selects the color under the cursor
	if ( key == K_MOUSE1 && UI_RWA_EffectsBarClick() ) {
		return menu_move_sound;
	}
	return Menu_DefaultKey( &s_playersettings.menu, key );
}


/*
=================
PlayerSettings_SetMenuItems
=================
*/
static void PlayerSettings_SetMenuItems( void ) {
	int		c;

	// name
	Q_strncpyz( s_playersettings.name.field.buffer, UI_Cvar_VariableString("name"), sizeof(s_playersettings.name.field.buffer) );

	// RWA: short name; empty shows (and keeps) the first 5 letters/digits of the name
	BG_ShortName( "", s_playersettings.name.field.buffer, s_playersettings.autoShort, sizeof( s_playersettings.autoShort ) );
	Q_strncpyz( s_playersettings.shortName.field.buffer, UI_Cvar_VariableString( "shortName" ), sizeof( s_playersettings.shortName.field.buffer ) );
	if ( !s_playersettings.shortName.field.buffer[0] ) {
		Q_strncpyz( s_playersettings.shortName.field.buffer, s_playersettings.autoShort, sizeof( s_playersettings.shortName.field.buffer ) );
	}
	s_playersettings.shortName.field.cursor = strlen( s_playersettings.shortName.field.buffer );

	// RWA: clan tag
	Q_strncpyz( s_playersettings.clan.field.buffer, UI_Cvar_VariableString( "clan" ), sizeof( s_playersettings.clan.field.buffer ) );
	s_playersettings.clan.field.cursor = strlen( s_playersettings.clan.field.buffer );

	// effects color 1
	c = PlayerSettings_EffectStopFromCvar( "color1" );	// RWA: color code to hue stop
	s_playersettings.effects.curvalue = c;

	// RWA: effects color 2
	c = PlayerSettings_EffectStopFromCvar( "color2" );	// RWA: color code to hue stop
	s_playersettings.effects2.curvalue = c;

	// model/skin
	UIE_PlayerInfo_InitModel(&s_playersettings.player);
}


/*
=================
PlayerSettings_MenuEvent
=================
*/
static void PlayerSettings_MenuEvent( void* ptr, int event ) {
	if( event != QM_ACTIVATED ) {
		return;
	}

	switch( ((menucommon_s*)ptr)->id ) {
	// RWA: apply color1 / color2 immediately on change
	case ID_EFFECTS:
		PlayerSettings_SetEffectCvar( "color1", s_playersettings.effects.curvalue );	// RWA
		break;

	case ID_EFFECTS2:
		PlayerSettings_SetEffectCvar( "color2", s_playersettings.effects2.curvalue );	// RWA
		break;

	case ID_MODEL:
		PlayerSettings_SaveChanges();
		UI_PlayerModelMenu();
		break;

	case ID_MODELTYPE:
		PlayerSettings_ToggleModelType();
		break;

	case ID_BACK:
		PlayerSettings_SaveChanges();
		UI_PopMenu();
		break;
	}
}


/*
=================
PlayerSettings_MenuInit
=================
*/
static void PlayerSettings_MenuInit( void ) {
	int		y;

	memset(&s_playersettings,0,sizeof(playersettings_t));

	s_playersettings.menu.fullscreen = qtrue;
	s_playersettings.menu.wrapAround = qtrue;
	s_playersettings.menu.draw = PlayerSettings_MenuDraw;

	PlayerSettings_Cache();

	s_playersettings.menu.key        = PlayerSettings_MenuKey;
	s_playersettings.menu.wrapAround = qtrue;
	s_playersettings.menu.fullscreen = qtrue;

	s_playersettings.banner.generic.type  = MTYPE_BTEXT;
	s_playersettings.banner.generic.x     = 320;
	s_playersettings.banner.generic.y     = 16;
	s_playersettings.banner.string        = "PLAYER SETTINGS";
	s_playersettings.banner.color         = color_white;
	s_playersettings.banner.style         = UI_CENTER;

	y = 112;
	s_playersettings.name.generic.type			= MTYPE_FIELD;
	s_playersettings.name.generic.flags			= QMF_NODEFAULTINIT;
	s_playersettings.name.generic.ownerdraw		= PlayerSettings_DrawName;
	s_playersettings.name.field.widthInChars	= MAX_NAMELENGTH;
	s_playersettings.name.field.maxchars		= MAX_NAMELENGTH;
	s_playersettings.name.generic.x				= MENUTEXT_COLUMN;
	s_playersettings.name.generic.y				= y;
	s_playersettings.name.generic.left			= MENUTEXT_COLUMN - 8;
	s_playersettings.name.generic.top			= y - 8;
	s_playersettings.name.generic.right			= MENUTEXT_COLUMN + 200;
	s_playersettings.name.generic.bottom		= y + 2 * PROP_HEIGHT;

	// RWA: Short Name and Clan fields (16 chars so color codes fit around 5 letters)
	y += 2 * PROP_HEIGHT;
	s_playersettings.shortName.generic.type			= MTYPE_FIELD;
	s_playersettings.shortName.generic.name			= "Short Name";
	s_playersettings.shortName.generic.flags		= QMF_NODEFAULTINIT;
	s_playersettings.shortName.generic.ownerdraw	= PlayerSettings_DrawField;
	s_playersettings.shortName.field.widthInChars	= 16;
	s_playersettings.shortName.field.maxchars		= 16;
	s_playersettings.shortName.generic.x			= MENUTEXT_COLUMN;
	s_playersettings.shortName.generic.y			= y;
	s_playersettings.shortName.generic.left			= MENUTEXT_COLUMN - 8;
	s_playersettings.shortName.generic.top			= y - 8;
	s_playersettings.shortName.generic.right		= MENUTEXT_COLUMN + 200;
	s_playersettings.shortName.generic.bottom		= y + 2 * PROP_HEIGHT;

	y += 2 * PROP_HEIGHT;
	s_playersettings.clan.generic.type			= MTYPE_FIELD;
	s_playersettings.clan.generic.name			= "Clan";
	s_playersettings.clan.generic.flags			= QMF_NODEFAULTINIT;
	s_playersettings.clan.generic.ownerdraw		= PlayerSettings_DrawField;
	s_playersettings.clan.field.widthInChars	= 16;
	s_playersettings.clan.field.maxchars		= 16;
	s_playersettings.clan.generic.x				= MENUTEXT_COLUMN;
	s_playersettings.clan.generic.y				= y;
	s_playersettings.clan.generic.left			= MENUTEXT_COLUMN - 8;
	s_playersettings.clan.generic.top			= y - 8;
	s_playersettings.clan.generic.right			= MENUTEXT_COLUMN + 200;
	s_playersettings.clan.generic.bottom		= y + 2 * PROP_HEIGHT;

	// RWA: Effects 1 (color1) and Effects 2 (color2); Handicap and Awards dropped
	y += 2 * PROP_HEIGHT;
	s_playersettings.effects.generic.type		= MTYPE_SPINCONTROL;
	s_playersettings.effects.generic.name		= "Effects 1";
	s_playersettings.effects.generic.flags		= QMF_NODEFAULTINIT | QMF_RWA_COLORBAR;	// RWA: click jumps, drag follows
	s_playersettings.effects.generic.id			= ID_EFFECTS;
	s_playersettings.effects.generic.callback	= PlayerSettings_MenuEvent;
	s_playersettings.effects.generic.ownerdraw	= PlayerSettings_DrawEffects;
	s_playersettings.effects.generic.x			= MENUTEXT_COLUMN;
	s_playersettings.effects.generic.y			= y;
	s_playersettings.effects.generic.left		= MENUTEXT_COLUMN - 8;
	s_playersettings.effects.generic.top		= y - 8;
	s_playersettings.effects.generic.right		= MENUTEXT_COLUMN + 200;
	s_playersettings.effects.generic.bottom		= y + 2 * PROP_HEIGHT;
	s_playersettings.effects.numitems			= 10;	// RWA: hue stops including orange, indigo, violet

	y += 2 * PROP_HEIGHT;
	s_playersettings.effects2.generic.type		= MTYPE_SPINCONTROL;
	s_playersettings.effects2.generic.name		= "Effects 2";
	s_playersettings.effects2.generic.flags		= QMF_NODEFAULTINIT | QMF_RWA_COLORBAR;	// RWA: click jumps, drag follows
	s_playersettings.effects2.generic.id		= ID_EFFECTS2;
	s_playersettings.effects2.generic.callback	= PlayerSettings_MenuEvent;
	s_playersettings.effects2.generic.ownerdraw	= PlayerSettings_DrawEffects;
	s_playersettings.effects2.generic.x			= MENUTEXT_COLUMN;
	s_playersettings.effects2.generic.y			= y;
	s_playersettings.effects2.generic.left		= MENUTEXT_COLUMN - 8;
	s_playersettings.effects2.generic.top		= y - 8;
	s_playersettings.effects2.generic.right		= MENUTEXT_COLUMN + 200;
	s_playersettings.effects2.generic.bottom	= y + 2 * PROP_HEIGHT;
	s_playersettings.effects2.numitems			= 10;	// RWA: hue stops including orange, indigo, violet

	s_playersettings.model.generic.type			= MTYPE_BITMAP;
	s_playersettings.model.generic.name			= ART_MODEL0;
	s_playersettings.model.generic.flags		= QMF_RIGHT_JUSTIFY|QMF_PULSEIFFOCUS;
	s_playersettings.model.generic.id			= ID_MODEL;
	s_playersettings.model.generic.callback		= PlayerSettings_MenuEvent;
	s_playersettings.model.generic.x			= 640;
	s_playersettings.model.generic.y			= 480-64;
	s_playersettings.model.width				= 128;
	s_playersettings.model.height				= 64;
	s_playersettings.model.focuspic				= ART_MODEL1;

	s_playersettings.player.bitmap.generic.type		= MTYPE_BITMAP;
	s_playersettings.player.bitmap.generic.flags		= QMF_INACTIVE;
	s_playersettings.player.bitmap.generic.ownerdraw	= PlayerSettings_DrawPlayer;
	s_playersettings.player.bitmap.generic.x			= PLAYERMODEL_X;
	s_playersettings.player.bitmap.generic.y			= PLAYERMODEL_Y;
	s_playersettings.player.bitmap.width				= PLAYERMODEL_WIDTH;
	s_playersettings.player.bitmap.height				= PLAYERMODEL_HEIGHT;

	s_playersettings.back.generic.type			= MTYPE_BITMAP;
	s_playersettings.back.generic.name			= ART_BACK0;
	s_playersettings.back.generic.flags			= QMF_LEFT_JUSTIFY|QMF_PULSEIFFOCUS;
	s_playersettings.back.generic.id			= ID_BACK;
	s_playersettings.back.generic.callback		= PlayerSettings_MenuEvent;
	s_playersettings.back.generic.x				= 0;
	s_playersettings.back.generic.y				= 480-64;
	s_playersettings.back.width					= 128;
	s_playersettings.back.height				= 64;
	s_playersettings.back.focuspic				= ART_BACK1;

	s_playersettings.item_null.generic.type		= MTYPE_BITMAP;
	s_playersettings.item_null.generic.flags	= QMF_LEFT_JUSTIFY|QMF_MOUSEONLY|QMF_SILENT;
	s_playersettings.item_null.generic.x		= 0;
	s_playersettings.item_null.generic.y		= 0;
	s_playersettings.item_null.width			= 640;
	s_playersettings.item_null.height			= 480;

	s_playersettings.modeltype.generic.type			= MTYPE_PTEXT;
	s_playersettings.modeltype.generic.flags		= QMF_CENTER_JUSTIFY|QMF_PULSEIFFOCUS;
	s_playersettings.modeltype.generic.x			= 480;
	s_playersettings.modeltype.generic.y			= 405;
	s_playersettings.modeltype.generic.id			= ID_MODELTYPE;
	s_playersettings.modeltype.generic.callback		= PlayerSettings_MenuEvent;
	s_playersettings.modeltype.string				= "";
	s_playersettings.modeltype.color				= text_color_normal;
	s_playersettings.modeltype.style				= UI_CENTER|UI_DROPSHADOW|UI_SMALLFONT;

	Menu_AddItem( &s_playersettings.menu, &s_playersettings.banner );

	Menu_AddItem( &s_playersettings.menu, &s_playersettings.name );
	Menu_AddItem( &s_playersettings.menu, &s_playersettings.shortName );	// RWA
	Menu_AddItem( &s_playersettings.menu, &s_playersettings.clan );	// RWA
	Menu_AddItem( &s_playersettings.menu, &s_playersettings.effects );
	Menu_AddItem( &s_playersettings.menu, &s_playersettings.effects2 );	// RWA
	Menu_AddItem( &s_playersettings.menu, &s_playersettings.model );
	Menu_AddItem( &s_playersettings.menu, &s_playersettings.back );
	Menu_AddItem( &s_playersettings.menu, &s_playersettings.modeltype );

	Menu_AddItem( &s_playersettings.menu, &s_playersettings.player.bitmap );

	// kills selected item when cursor moves off it, no item
	// registered after this will activate
	Menu_AddItem( &s_playersettings.menu, &s_playersettings.item_null );

	PlayerSettings_SetMenuItems();
}


/*
=================
PlayerSettings_Cache
=================
*/
void PlayerSettings_Cache( void ) {
	trap_R_RegisterShaderNoMip( ART_MODEL0 );
	trap_R_RegisterShaderNoMip( ART_MODEL1 );
	trap_R_RegisterShaderNoMip( ART_BACK0 );
	trap_R_RegisterShaderNoMip( ART_BACK1 );

	s_playersettings.fxBasePic = trap_R_RegisterShaderNoMip( ART_FX_BASE );
	s_playersettings.fxButton[0] = trap_R_RegisterShaderNoMip( ART_SLIDER_BUTTON0 );	// RWA
	s_playersettings.fxButton[1] = trap_R_RegisterShaderNoMip( ART_SLIDER_BUTTON1 );	// RWA
}


/*
=================
UI_PlayerSettingsMenu
=================
*/
void UI_PlayerSettingsMenu( void ) {
	PlayerSettings_MenuInit();
	UI_PushMenu( &s_playersettings.menu );
}
