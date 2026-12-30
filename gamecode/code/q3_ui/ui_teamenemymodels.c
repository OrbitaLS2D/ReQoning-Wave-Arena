/*
===========================================================================
Copyright (C) 2026 OrbitaLS2D / Pew Pew Productions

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

/*
=======================================================================

TEAM / ENEMY MODELS MENU

Mirrored model selection screen for cg_teamModel / cg_teamColors (left)
and cg_enemyModel / cg_enemyColors (right).

=======================================================================
*/

#include "ui_local.h"

#define TEM_BACK0			"menu/art/back_0"
#define TEM_BACK1			"menu/art/back_1"
#define TEM_RESET0			"menu/art/reset_0"
#define TEM_RESET1			"menu/art/reset_1"
#define TEM_SELECT			"menu/art/opponents_select"
#define TEM_SELECTED		"menu/art/opponents_selected"
#define TEM_ARROWSLR		"menu/art/gs_arrows_0"
#define TEM_ARROWSL			"menu/art/gs_arrows_l"
#define TEM_ARROWSR			"menu/art/gs_arrows_r"
#define TEM_FX_BASE			"menu/art/fx_base"
#define TEM_SLIDER_BUTTON0	"menu/art/sliderbutt_0"	// normal slider knob (fx_white is not shipped)
#define TEM_SLIDER_BUTTON1	"menu/art/sliderbutt_1"	// focused slider knob

#define TEM_MODELDIR		"models/players"

#define TEM_GRID_COLS		4
#define TEM_GRID_ROWS		3
#define TEM_MAX_MODELSPAGE	( TEM_GRID_COLS * TEM_GRID_ROWS )
#define TEM_MAX_SKINSPAGE	TEM_GRID_COLS
#define TEM_MAX_MODELS		256
#define TEM_MAX_SKINS		64

#define TEM_ICON_SIZE		34
#define TEM_ICON_GAP		5
#define TEM_GRID_W			( TEM_GRID_COLS * TEM_ICON_SIZE + ( TEM_GRID_COLS - 1 ) * TEM_ICON_GAP )
#define TEM_GRID_H			( TEM_GRID_ROWS * TEM_ICON_SIZE + ( TEM_GRID_ROWS - 1 ) * TEM_ICON_GAP )
#define TEM_SEL_SIZE		( TEM_ICON_SIZE * 2 )
#define TEM_SEL_OFFSET		( TEM_ICON_SIZE / 4 )

// Mirrored 4-panel layout inside 8..632 (symmetric around x = 320)
#define TEM_TOP				54
#define TEM_BOTTOM			350
#define TEM_PANEL_H			( TEM_BOTTOM - TEM_TOP )

#define TEM_PREV_W			136
#define TEM_SEL_W			167
#define TEM_TEAM_PREV_X		8
#define TEM_TEAM_SEL_X		150
#define TEM_ENEMY_SEL_X		323
#define TEM_ENEMY_PREV_X	496

#define TEM_HEAD_Y			( TEM_TOP + 6 )
#define TEM_GRID_Y			( TEM_HEAD_Y + RWA_SECTION_H + 4 )
#define TEM_SKINS_HEAD_Y	( TEM_GRID_Y + TEM_GRID_H + 10 )
#define TEM_SKINS_Y			( TEM_SKINS_HEAD_Y + RWA_SECTION_H + 4 )
#define TEM_SKINARROWS_Y	( TEM_SKINS_Y + TEM_ICON_SIZE + 4 )
#define TEM_SELECTED_TXT_Y	( TEM_BOTTOM - 22 )

// Bottom color slider panels (one per side, aligned with preview + selection)
#define TEM_COLOR_Y			356
#define TEM_COLOR_H			56
#define TEM_COLOR_W			309
#define TEM_TEAM_COLOR_X	8
#define TEM_ENEMY_COLOR_X	323
#define TEM_SLIDER_W		289

#define SIDE_TEAM			0
#define SIDE_ENEMY			1
#define NUM_SIDES			2

// Control IDs
#define ID_BACK				10
#define ID_DEFAULT			11
#define ID_TEAM_COLOR		20
#define ID_ENEMY_COLOR		21
#define ID_TEAM_PREVMODEL	30
#define ID_TEAM_NEXTMODEL	31
#define ID_TEAM_PREVSKIN	32
#define ID_TEAM_NEXTSKIN	33
#define ID_ENEMY_PREVMODEL	34
#define ID_ENEMY_NEXTMODEL	35
#define ID_ENEMY_PREVSKIN	36
#define ID_ENEMY_NEXTSKIN	37

#define ID_TEAM_MODEL0		100
#define ID_ENEMY_MODEL0		132
#define ID_TEAM_SKIN0		200
#define ID_ENEMY_SKIN0		232

/*
=================
TEM_SkinRank

RWA: same skin order as the player model menu: default first, then
alternate skins (alphabetical), then the team colors red and blue, then
the bright (pm) and fullbright (fb) skins last.
=================
*/
static int TEM_SkinRank( const char *icon )
{
	const char *skin = icon;

	if ( !Q_stricmpn( skin, "icon_", 5 ) ) {
		skin += 5;
	}
	if ( !Q_stricmp( skin, "default" ) ) {
		return 0;
	}
	if ( !Q_stricmp( skin, "red" ) ) {
		return 2;
	}
	if ( !Q_stricmp( skin, "blue" ) ) {
		return 3;
	}
	if ( !Q_stricmp( skin, "pm" ) ) {
		return 4;
	}
	if ( !Q_stricmp( skin, "fb" ) ) {
		return 5;
	}
	return 1;
}

/*
=================
TEM_SkinBefore

RWA: qtrue if skin icon a sorts before skin icon b.
=================
*/
static qboolean TEM_SkinBefore( const char *a, const char *b )
{
	const char	*ia = Q_strrchr( a, '/' );
	const char	*ib = Q_strrchr( b, '/' );
	int			ra, rb;

	ia = ia ? ia + 1 : a;
	ib = ib ? ib + 1 : b;
	ra = TEM_SkinRank( ia );
	rb = TEM_SkinRank( ib );
	if ( ra != rb ) {
		return ra < rb;
	}
	return Q_stricmp( ia, ib ) < 0;
}

// RWA: slider positions, left to right. 0 is Auto, then colors by hue.
static const char *tem_colorNames[11] = {
	"Auto",
	"Red",
	"Orange",
	"Yellow",
	"Green",
	"Cyan",
	"Blue",
	"Indigo",
	"Violet",
	"Magenta",
	"White"
};

static const vec4_t tem_colorRGBA[11] = {
	{ 0.65f, 0.85f, 0.95f, 1.0f },	// Auto
	{ 1.00f, 0.20f, 0.20f, 1.0f },	// Red
	{ 1.00f, 0.50f, 0.00f, 1.0f },	// Orange
	{ 1.00f, 1.00f, 0.20f, 1.0f },	// Yellow
	{ 0.20f, 1.00f, 0.20f, 1.0f },	// Green
	{ 0.20f, 1.00f, 1.00f, 1.0f },	// Cyan
	{ 0.25f, 0.45f, 1.00f, 1.0f },	// Blue
	{ 0.35f, 0.00f, 0.70f, 1.0f },	// Indigo
	{ 0.62f, 0.00f, 0.86f, 1.0f },	// Violet
	{ 1.00f, 0.25f, 1.00f, 1.0f },	// Magenta
	{ 1.00f, 1.00f, 1.00f, 1.0f }	// White
};

// RWA: stored codes. 1-7 are the original colors. 8 orange, 9 indigo, 0 violet. - is unused.
static const char tem_colorCodes[11] = { '?', '1', '8', '3', '2', '6', '4', '9', '0', '5', '7' };

typedef struct {
	int				sideIndex;
	const char		*modelCvar;
	const char		*colorCvar;
	const char		*title;
	const char		*modelsHeader;
	const char		*colorHeader;
	int				prevX;
	int				selX;
	int				colorX;

	menubitmap_s	models[TEM_MAX_MODELSPAGE];
	menubitmap_s	skins[TEM_MAX_SKINSPAGE];
	menutext_s		modelPrev;
	menutext_s		modelNext;
	menubitmap_s	skinArrows;
	menubitmap_s	skinLeft;
	menubitmap_s	skinRight;
	menuslider_s	colorSlider;
	modelAnim_t		preview;

	qboolean		hasModel;
	char			modelName[MAX_QPATH];
	char			skinName[MAX_QPATH];
	int				modelPage;
	int				selectedModel;
	int				numSkins;
	int				numSkinPages;
	int				skinPage;
	int				selectedSkin;
	char			modelSkins[TEM_MAX_SKINS][MAX_QPATH];
} temSide_t;

typedef struct {
	menuframework_s	menu;

	temSide_t		sides[NUM_SIDES];

	menubitmap_s	back;
	menubitmap_s	reset;

	qhandle_t		fxBasePic;
	qhandle_t		fxButton[2];	// normal slider knob, [1] = focused
	qhandle_t		selectPic;
	qhandle_t		selectedPic;

	int				numModels;
	int				numModelPages;
	char			modelNames[TEM_MAX_MODELS][MAX_QPATH];
} teamEnemyModels_t;

static teamEnemyModels_t s_tem;


/*
=================
TEM_ColorIndexToBytes
=================
*/
static void TEM_ColorIndexToBytes( int idx, byte rgba[4] ) {
	// RWA: idx is the slider position, not the stored color code
	if ( idx < 1 || idx > 10 ) {
		rgba[0] = 255;
		rgba[1] = 255;
		rgba[2] = 255;
		rgba[3] = 255;
		return;
	}
	rgba[0] = (byte)( tem_colorRGBA[idx][0] * 255.0f );
	rgba[1] = (byte)( tem_colorRGBA[idx][1] * 255.0f );
	rgba[2] = (byte)( tem_colorRGBA[idx][2] * 255.0f );
	rgba[3] = 255;
}


/*
=================
TEM_ColorIndexFromCvar
=================
*/
static int TEM_ColorIndexFromCvar( const char *cvarName ) {
	char	buf[32];
	int		v;

	Q_strncpyz( buf, UI_Cvar_VariableString( cvarName ), sizeof( buf ) );
	if ( !buf[0] || buf[0] == '?' ) {
		return 0;
	}
	// RWA: return the hue-ordered slider position for this stored code
	for ( v = 1; v <= 10; v++ ) {
		if ( tem_colorCodes[v] == buf[0] ) {
			return v;
		}
	}
	return 0;
}


/*
=================
TEM_ApplyColorToPreview
=================
*/
static void TEM_ApplyColorToPreview( temSide_t *side ) {
	int idx;

	idx = (int)( side->colorSlider.curvalue + 0.5f );
	if ( idx < 0 ) {
		idx = 0;
	} else if ( idx > 10 ) {
		idx = 10;
	}

	if ( idx == 0 ) {
		side->preview.useCustomColor = qfalse;
	} else {
		side->preview.useCustomColor = qtrue;
		TEM_ColorIndexToBytes( idx, side->preview.customRGBA );
	}
}


/*
=================
TEM_WriteColorCvar
=================
*/
static void TEM_WriteColorCvar( temSide_t *side ) {
	int		idx;
	char	val[8];

	idx = (int)( side->colorSlider.curvalue + 0.5f );
	if ( idx < 0 ) {
		idx = 0;
	} else if ( idx > 10 ) {
		idx = 10;
	}
	side->colorSlider.curvalue = (float)idx;

	if ( idx == 0 ) {
		trap_Cvar_Set( side->colorCvar, "" );
	} else {
		Com_sprintf( val, sizeof( val ), "%c%c%c", tem_colorCodes[idx], tem_colorCodes[idx], tem_colorCodes[idx] );	// RWA: store the color code for this hue stop
		trap_Cvar_Set( side->colorCvar, val );
	}

	TEM_ApplyColorToPreview( side );
}


/*
=================
TEM_ApplyPreviewModel
=================
*/
static void TEM_ApplyPreviewModel( temSide_t *side ) {
	char combo[MAX_QPATH];

	if ( !side->hasModel || !side->modelName[0] ) {
		side->preview.modelskin[0] = '\0';
		side->preview.headskin[0] = '\0';
		side->preview.team_modelskin[0] = '\0';
		side->preview.team_headskin[0] = '\0';
		return;
	}

	if ( side->skinName[0] ) {
		Com_sprintf( combo, sizeof( combo ), "%s/%s", side->modelName, side->skinName );
	} else {
		Q_strncpyz( combo, side->modelName, sizeof( combo ) );
	}

	Q_strncpyz( side->preview.modelskin, combo, sizeof( side->preview.modelskin ) );
	Q_strncpyz( side->preview.headskin, combo, sizeof( side->preview.headskin ) );
	Q_strncpyz( side->preview.team_modelskin, combo, sizeof( side->preview.team_modelskin ) );
	Q_strncpyz( side->preview.team_headskin, combo, sizeof( side->preview.team_headskin ) );
	side->preview.bForceUpdate = qtrue;
	TEM_ApplyColorToPreview( side );
}


/*
=================
TEM_ListIcons

RWA: list icon images as PNG, TGA and JPG so converted player icons
still show. Names that share a base name are listed once (PNG first).
=================
*/
static int TEM_ListIcons( const char *dir, char *filelist, int bufsize )
{
	static const char *exts[] = { "png", "tga", "jpg" };
	char	tmp[2048];
	char	base[MAX_QPATH];
	char	seen[MAX_QPATH];
	char	*src, *dst, *q;
	int		ext, i, k, n, len, qlen, used, count, dup;

	filelist[0] = '\0';
	dst = filelist;
	used = 0;
	count = 0;

	for ( ext = 0; ext < 3; ext++ ) {
		n = trap_FS_GetFileList( dir, exts[ext], tmp, sizeof( tmp ) );
		src = tmp;
		for ( i = 0; i < n; i++, src += len + 1 ) {
			len = strlen( src );
			COM_StripExtension( src, base, sizeof( base ) );
			dup = 0;
			q = filelist;
			for ( k = 0; k < count; k++, q += qlen + 1 ) {
				qlen = strlen( q );
				COM_StripExtension( q, seen, sizeof( seen ) );
				if ( !Q_stricmp( base, seen ) ) {
					dup = 1;
					break;
				}
			}
			if ( dup ) {
				continue;
			}
			if ( used + len + 2 > bufsize ) {
				return count;
			}
			strcpy( dst, src );
			dst += len + 1;
			used += len + 1;
			count++;
		}
	}
	*dst = '\0';
	return count;
}

/*
=================
TEM_BuildModelList
=================
*/
static void TEM_BuildModelList( void ) {
	int		numdirs;
	int		numfiles;
	char	dirlist[2048];
	char	filelist[2048];
	char	skinname[MAX_QPATH];
	char	*dirptr;
	char	*fileptr;
	char	*defaultskin;
	int		i, j;
	int		dirlen, filelen;

	s_tem.numModels = 0;

	numdirs = trap_FS_GetFileList( TEM_MODELDIR, "/", dirlist, sizeof( dirlist ) );
	dirptr = dirlist;
	for ( i = 0; i < numdirs && s_tem.numModels < TEM_MAX_MODELS; i++, dirptr += dirlen + 1 ) {
		dirlen = strlen( dirptr );
		if ( dirlen && dirptr[dirlen - 1] == '/' ) {
			dirptr[dirlen - 1] = '\0';
		}
		if ( !strcmp( dirptr, "." ) || !strcmp( dirptr, ".." ) ) {
			continue;
		}

		defaultskin = NULL;
		numfiles = TEM_ListIcons( va( TEM_MODELDIR "/%s", dirptr ), filelist, sizeof( filelist ) );
		fileptr = filelist;
		for ( j = 0; j < numfiles; j++, fileptr += filelen + 1 ) {
			filelen = strlen( fileptr );
			COM_StripExtension( fileptr, skinname, sizeof( skinname ) );
			if ( !Q_stricmpn( skinname, "icon_", 5 ) ) {
				if ( !defaultskin ) {
					defaultskin = fileptr;
				}
				if ( !Q_stricmp( skinname, "icon_default" ) ) {
					defaultskin = fileptr;
				}
			}
		}

		if ( defaultskin ) {
			COM_StripExtension( defaultskin, skinname, sizeof( skinname ) );
			Com_sprintf( s_tem.modelNames[s_tem.numModels], sizeof( s_tem.modelNames[0] ),
				TEM_MODELDIR "/%s/%s", dirptr, skinname );
			s_tem.numModels++;
		}
	}

	s_tem.numModelPages = s_tem.numModels / TEM_MAX_MODELSPAGE;
	if ( s_tem.numModels % TEM_MAX_MODELSPAGE ) {
		s_tem.numModelPages++;
	}
	if ( s_tem.numModelPages < 1 ) {
		s_tem.numModelPages = 1;
	}
}


/*
=================
TEM_LoadSkinsForSide
=================
*/
static void TEM_LoadSkinsForSide( temSide_t *side, int modelIdx ) {
	int			numfiles;
	char		filelist[2048];
	const char	*fullModel;
	char		modelDir[MAX_QPATH];
	char		skinname[MAX_QPATH];
	char		*fileptr;
	int			i, k, filelen;

	side->numSkins = 0;
	side->skinPage = 0;
	side->numSkinPages = 0;

	if ( modelIdx < 0 || modelIdx >= s_tem.numModels ) {
		return;
	}

	fullModel = s_tem.modelNames[modelIdx] + strlen( TEM_MODELDIR ) + 1;
	Q_strncpyz( modelDir, UIE_ModelName( fullModel ), sizeof( modelDir ) );

	numfiles = TEM_ListIcons( va( TEM_MODELDIR "/%s", modelDir ), filelist, sizeof( filelist ) );
	fileptr = filelist;
	for ( i = 0; i < numfiles && side->numSkins < TEM_MAX_SKINS; i++, fileptr += filelen + 1 ) {
		filelen = strlen( fileptr );
		COM_StripExtension( fileptr, skinname, sizeof( skinname ) );
		if ( !Q_stricmpn( skinname, "icon_", 5 ) ) {
			Com_sprintf( side->modelSkins[side->numSkins], sizeof( side->modelSkins[0] ),
				TEM_MODELDIR "/%s/%s", modelDir, skinname );
			side->numSkins++;
		}
	}

	// RWA: order the skins: default, alternates, red, blue, bright, fullbright
	for ( i = 1; i < side->numSkins; i++ ) {
		Q_strncpyz( skinname, side->modelSkins[i], sizeof( skinname ) );
		k = i - 1;
		while ( k >= 0 && TEM_SkinBefore( skinname, side->modelSkins[k] ) ) {
			Q_strncpyz( side->modelSkins[k + 1], side->modelSkins[k], sizeof( side->modelSkins[0] ) );
			k--;
		}
		Q_strncpyz( side->modelSkins[k + 1], skinname, sizeof( side->modelSkins[0] ) );
	}

	side->numSkinPages = side->numSkins / TEM_MAX_SKINSPAGE;
	if ( side->numSkins % TEM_MAX_SKINSPAGE ) {
		side->numSkinPages++;
	}
}


/*
=================
TEM_UpdateModelGrid
=================
*/
static void TEM_UpdateModelGrid( temSide_t *side ) {
	int i, j;

	j = side->modelPage * TEM_MAX_MODELSPAGE;
	for ( i = 0; i < TEM_MAX_MODELSPAGE; i++, j++ ) {
		if ( j < s_tem.numModels ) {
			side->models[i].generic.name = s_tem.modelNames[j];
			side->models[i].generic.flags &= ~QMF_INACTIVE;
		} else {
			side->models[i].generic.name = NULL;
			side->models[i].generic.flags |= QMF_INACTIVE;
		}
		side->models[i].generic.flags &= ~QMF_HIGHLIGHT;
		side->models[i].generic.flags |= QMF_PULSEIFFOCUS;
		side->models[i].shader = 0;
	}

	if ( side->selectedModel >= 0 && side->selectedModel / TEM_MAX_MODELSPAGE == side->modelPage ) {
		i = side->selectedModel % TEM_MAX_MODELSPAGE;
		side->models[i].generic.flags |= QMF_HIGHLIGHT;
		side->models[i].generic.flags &= ~QMF_PULSEIFFOCUS;
	}

	if ( s_tem.numModelPages > 1 ) {
		side->modelPrev.generic.flags &= ~( QMF_HIDDEN | QMF_INACTIVE );
		side->modelNext.generic.flags &= ~( QMF_HIDDEN | QMF_INACTIVE );
		if ( side->modelPage <= 0 ) {
			side->modelPrev.generic.flags |= QMF_GRAYED;
		} else {
			side->modelPrev.generic.flags &= ~QMF_GRAYED;
		}
		if ( side->modelPage >= s_tem.numModelPages - 1 ) {
			side->modelNext.generic.flags |= QMF_GRAYED;
		} else {
			side->modelNext.generic.flags &= ~QMF_GRAYED;
		}
	} else {
		side->modelPrev.generic.flags |= ( QMF_HIDDEN | QMF_INACTIVE );
		side->modelNext.generic.flags |= ( QMF_HIDDEN | QMF_INACTIVE );
	}
}


/*
=================
TEM_UpdateSkinGrid
=================
*/
static void TEM_UpdateSkinGrid( temSide_t *side ) {
	int i, j;

	j = side->skinPage * TEM_MAX_SKINSPAGE;
	for ( i = 0; i < TEM_MAX_SKINSPAGE; i++, j++ ) {
		if ( side->hasModel && j < side->numSkins ) {
			side->skins[i].generic.name = side->modelSkins[j];
			side->skins[i].generic.flags &= ~QMF_INACTIVE;
		} else {
			side->skins[i].generic.name = NULL;
			side->skins[i].generic.flags |= QMF_INACTIVE;
		}
		side->skins[i].generic.flags &= ~QMF_HIGHLIGHT;
		side->skins[i].generic.flags |= QMF_PULSEIFFOCUS;
		side->skins[i].shader = 0;
	}

	if ( side->hasModel && side->selectedSkin >= 0 && side->selectedSkin / TEM_MAX_SKINSPAGE == side->skinPage ) {
		i = side->selectedSkin % TEM_MAX_SKINSPAGE;
		side->skins[i].generic.flags |= QMF_HIGHLIGHT;
		side->skins[i].generic.flags &= ~QMF_PULSEIFFOCUS;
	}

	if ( side->hasModel && side->numSkinPages > 1 ) {
		side->skinArrows.generic.flags &= ~QMF_HIDDEN;
		side->skinLeft.generic.flags &= ~( QMF_HIDDEN | QMF_INACTIVE );
		side->skinRight.generic.flags &= ~( QMF_HIDDEN | QMF_INACTIVE );
		if ( side->skinPage <= 0 ) {
			side->skinLeft.generic.flags |= QMF_INACTIVE;
		}
		if ( side->skinPage >= side->numSkinPages - 1 ) {
			side->skinRight.generic.flags |= QMF_INACTIVE;
		}
	} else {
		side->skinArrows.generic.flags |= QMF_HIDDEN;
		side->skinLeft.generic.flags |= ( QMF_HIDDEN | QMF_INACTIVE );
		side->skinRight.generic.flags |= ( QMF_HIDDEN | QMF_INACTIVE );
	}
}


/*
=================
TEM_SyncSideFromCvars
=================
*/
static void TEM_SyncSideFromCvars( temSide_t *side ) {
	char		cvarVal[MAX_QPATH];
	char		search[MAX_QPATH];
	char		*slash;
	const char	*iconPtr;
	int			i, len;

	side->hasModel = qfalse;
	side->modelName[0] = '\0';
	side->skinName[0] = '\0';
	side->selectedModel = -1;
	side->selectedSkin = -1;
	side->modelPage = 0;
	side->skinPage = 0;
	side->numSkins = 0;
	side->numSkinPages = 0;

	side->colorSlider.curvalue = (float)TEM_ColorIndexFromCvar( side->colorCvar );

	Q_strncpyz( cvarVal, UI_Cvar_VariableString( side->modelCvar ), sizeof( cvarVal ) );
	if ( cvarVal[0] ) {
		slash = strchr( cvarVal, '/' );
		if ( slash ) {
			Q_strncpyz( side->modelName, cvarVal, (int)( slash - cvarVal ) + 1 );
			Q_strncpyz( side->skinName, slash + 1, sizeof( side->skinName ) );
		} else {
			Q_strncpyz( side->modelName, cvarVal, sizeof( side->modelName ) );
			Q_strncpyz( side->skinName, "pm", sizeof( side->skinName ) );
		}

		Com_sprintf( search, sizeof( search ), TEM_MODELDIR "/%s/", side->modelName );
		len = strlen( search );
		for ( i = 0; i < s_tem.numModels; i++ ) {
			if ( !Q_stricmpn( s_tem.modelNames[i], search, len ) ) {
				side->hasModel = qtrue;
				side->selectedModel = i;
				side->modelPage = i / TEM_MAX_MODELSPAGE;
				TEM_LoadSkinsForSide( side, i );
				break;
			}
		}

		if ( side->hasModel ) {
			for ( i = 0; i < side->numSkins; i++ ) {
				iconPtr = strstr( side->modelSkins[i], "icon_" );
				if ( iconPtr && !Q_stricmp( iconPtr + 5, side->skinName ) ) {
					side->selectedSkin = i;
					side->skinPage = i / TEM_MAX_SKINSPAGE;
					break;
				}
			}
			if ( side->selectedSkin < 0 && side->numSkins > 0 ) {
				side->selectedSkin = 0;
				side->skinPage = 0;
				iconPtr = strstr( side->modelSkins[0], "icon_" );
				if ( iconPtr ) {
					Q_strncpyz( side->skinName, iconPtr + 5, sizeof( side->skinName ) );
				}
			}
		}
	}

	TEM_ApplyPreviewModel( side );
	TEM_UpdateModelGrid( side );
	TEM_UpdateSkinGrid( side );
}


/*
=================
TEM_SelectModel
=================
*/
static void TEM_SelectModel( temSide_t *side, int modelIdx ) {
	const char	*full;
	const char	*iconPtr;
	char		combo[MAX_QPATH];

	if ( modelIdx < 0 || modelIdx >= s_tem.numModels ) {
		return;
	}

	full = s_tem.modelNames[modelIdx] + strlen( TEM_MODELDIR ) + 1;
	Q_strncpyz( side->modelName, UIE_ModelName( full ), sizeof( side->modelName ) );
	side->hasModel = qtrue;
	side->selectedModel = modelIdx;

	TEM_LoadSkinsForSide( side, modelIdx );
	side->selectedSkin = ( side->numSkins > 0 ) ? 0 : -1;
	side->skinPage = 0;

	if ( side->selectedSkin >= 0 ) {
		iconPtr = strstr( side->modelSkins[side->selectedSkin], "icon_" );
		if ( iconPtr ) {
			Q_strncpyz( side->skinName, iconPtr + 5, sizeof( side->skinName ) );
		} else {
			Q_strncpyz( side->skinName, "default", sizeof( side->skinName ) );
		}
	} else {
		Q_strncpyz( side->skinName, "default", sizeof( side->skinName ) );
	}

	Com_sprintf( combo, sizeof( combo ), "%s/%s", side->modelName, side->skinName );
	trap_Cvar_Set( side->modelCvar, combo );

	TEM_ApplyPreviewModel( side );
	TEM_UpdateModelGrid( side );
	TEM_UpdateSkinGrid( side );
}


/*
=================
TEM_SelectSkin
=================
*/
static void TEM_SelectSkin( temSide_t *side, int skinIdx ) {
	const char	*iconPtr;
	char		combo[MAX_QPATH];

	if ( !side->hasModel || skinIdx < 0 || skinIdx >= side->numSkins ) {
		return;
	}

	side->selectedSkin = skinIdx;
	iconPtr = strstr( side->modelSkins[skinIdx], "icon_" );
	if ( iconPtr ) {
		Q_strncpyz( side->skinName, iconPtr + 5, sizeof( side->skinName ) );
	} else {
		Q_strncpyz( side->skinName, "default", sizeof( side->skinName ) );
	}

	Com_sprintf( combo, sizeof( combo ), "%s/%s", side->modelName, side->skinName );
	trap_Cvar_Set( side->modelCvar, combo );

	TEM_ApplyPreviewModel( side );
	TEM_UpdateSkinGrid( side );
}


/*
=================
TEM_PicInit
=================
*/
static void TEM_PicInit( menubitmap_s *b ) {
	int x, y, w, h;

	x = b->generic.x;
	y = b->generic.y;
	w = b->width;
	h = b->height;

	b->generic.left = x;
	b->generic.right = x + w;
	b->generic.top = y;
	b->generic.bottom = y + h;
	b->shader = 0;
	b->focusshader = 0;
}


/*
=================
TEM_PicDraw
=================
*/
static void TEM_PicDraw( void *self ) {
	menubitmap_s	*b;
	int				x, y, w, h;
	qboolean		focus;

	b = (menubitmap_s *)self;
	x = b->generic.x;
	y = b->generic.y;
	w = b->width;
	h = b->height;

	if ( b->generic.name && !b->shader ) {
		b->shader = trap_R_RegisterShaderNoMip( b->generic.name );
	}
	if ( b->shader ) {
		UI_DrawHandlePic( x, y, w, h, b->shader );
	} else {
		static vec4_t emptySlot = { 0.03f, 0.08f, 0.13f, 0.45f };
		UI_FillRect( x, y, w, h, emptySlot );
	}

	focus = ( b->generic.parent->cursor == b->generic.menuPosition );
	if ( b->generic.flags & QMF_HIGHLIGHT ) {
		UI_DrawHandlePic( x - TEM_SEL_OFFSET, y - TEM_SEL_OFFSET, TEM_SEL_SIZE, TEM_SEL_SIZE, s_tem.selectedPic );
	} else if ( focus && !( b->generic.flags & QMF_INACTIVE ) ) {
		UI_DrawHandlePic( x - TEM_SEL_OFFSET, y - TEM_SEL_OFFSET, TEM_SEL_SIZE, TEM_SEL_SIZE, s_tem.selectPic );
	}
}


/*
=================
TEM_DrawPreview
=================
*/
static void TEM_DrawPreview( void *self ) {
	menubitmap_s	*b;
	temSide_t		*side;
	int				cx;

	b = (menubitmap_s *)self;
	side = ( b == &s_tem.sides[SIDE_TEAM].preview.bitmap )
		? &s_tem.sides[SIDE_TEAM] : &s_tem.sides[SIDE_ENEMY];
	cx = side->prevX + TEM_PREV_W / 2;

	if ( !side->hasModel ) {
		UI_DrawProportionalString( cx, 178, "DEFAULT", UI_CENTER | UI_SMALLFONT, text_color_normal );
		UI_DrawString( cx, 206, "No override", UI_CENTER | UI_SMALLFONT, rwa_hintColor );
		return;
	}

	UIE_PlayerInfo_AnimateModel( &side->preview );

	UI_DrawString( cx, 312, side->modelName, UI_CENTER | UI_SMALLFONT, text_color_normal );
	UI_DrawString( cx, 328, side->skinName, UI_CENTER | UI_SMALLFONT, rwa_hintColor );
}


/*
=================
TEM_DrawColorSlider
=================
*/
static void TEM_DrawColorSlider( void *self ) {
	menuslider_s	*s;
	temSide_t		*side;
	qboolean		focus;
	int				style;
	float			*labelColor;
	int				barX, barY, barW;
	int				val, tickX, thumbX;

	s = (menuslider_s *)self;
	side = ( s->generic.id == ID_TEAM_COLOR )
		? &s_tem.sides[SIDE_TEAM] : &s_tem.sides[SIDE_ENEMY];
	focus = ( s->generic.parent->cursor == s->generic.menuPosition );

	val = (int)( s->curvalue + 0.5f );
	if ( val < 0 ) {
		val = 0;
	} else if ( val > 10 ) {
		val = 10;
	}

	style = UI_LEFT | UI_SMALLFONT;
	labelColor = focus ? text_color_highlight : rwa_headerColor;
	if ( focus ) {
		style |= UI_PULSE;
	}

	UI_DrawProportionalString( side->colorX + 10, TEM_COLOR_Y + 5, side->colorHeader, style, labelColor );
	UI_DrawString( side->colorX + TEM_COLOR_W - 10, TEM_COLOR_Y + 8, tem_colorNames[val],
		UI_RIGHT | UI_SMALLFONT, (float *)tem_colorRGBA[val] );

	// Align bar with Slider_Key's click region; stop 0 is Auto on the left,
	// RWA: stop 0 is Auto on the left; stops 1..10 sit over the hue colors of fx_base
	barX = s->generic.x + 2 * SMALLCHAR_WIDTH;
	barW = s->width - 3 * SMALLCHAR_WIDTH;
	barY = TEM_COLOR_Y + 34;

	tickX = barX + ( barW - 18 ) / 10;	// RWA: 10 color stops
	UI_FillRect( barX, barY + 1, tickX - barX - 4, 8, rwa_panelEdge );
	UI_DrawHandlePic( tickX, barY, barW - ( tickX - barX ), 10, s_tem.fxBasePic );

	thumbX = barX + (int)( ( val / 10.0f ) * ( barW - 18 ) );	// RWA: 10 color stops
	// normal slider knob (12x20), centered on the selected stop
	UI_DrawHandlePic( thumbX + 3, barY - 5, 12, 20, s_tem.fxButton[focus ? 1 : 0] );
}


/*
=================
TEM_MenuEvent
=================
*/
static void TEM_MenuEvent( void *ptr, int event ) {
	int			id;
	temSide_t	*side;

	if ( event != QM_ACTIVATED ) {
		return;
	}

	id = ( (menucommon_s *)ptr )->id;

	if ( id == ID_BACK ) {
		UI_PopMenu();
		return;
	}

	if ( id == ID_DEFAULT ) {
		trap_Cvar_Set( "cg_teamModel", "" );
		trap_Cvar_Set( "cg_enemyModel", "" );
		trap_Cvar_Set( "cg_teamColors", "" );
		trap_Cvar_Set( "cg_enemyColors", "" );
		TEM_SyncSideFromCvars( &s_tem.sides[SIDE_TEAM] );
		TEM_SyncSideFromCvars( &s_tem.sides[SIDE_ENEMY] );
		return;
	}

	if ( id == ID_TEAM_COLOR ) {
		TEM_WriteColorCvar( &s_tem.sides[SIDE_TEAM] );
		return;
	}

	if ( id == ID_ENEMY_COLOR ) {
		TEM_WriteColorCvar( &s_tem.sides[SIDE_ENEMY] );
		return;
	}

	if ( id >= ID_TEAM_MODEL0 && id < ID_TEAM_MODEL0 + TEM_MAX_MODELSPAGE ) {
		side = &s_tem.sides[SIDE_TEAM];
		TEM_SelectModel( side, side->modelPage * TEM_MAX_MODELSPAGE + ( id - ID_TEAM_MODEL0 ) );
		return;
	}

	if ( id >= ID_ENEMY_MODEL0 && id < ID_ENEMY_MODEL0 + TEM_MAX_MODELSPAGE ) {
		side = &s_tem.sides[SIDE_ENEMY];
		TEM_SelectModel( side, side->modelPage * TEM_MAX_MODELSPAGE + ( id - ID_ENEMY_MODEL0 ) );
		return;
	}

	if ( id >= ID_TEAM_SKIN0 && id < ID_TEAM_SKIN0 + TEM_MAX_SKINSPAGE ) {
		side = &s_tem.sides[SIDE_TEAM];
		TEM_SelectSkin( side, side->skinPage * TEM_MAX_SKINSPAGE + ( id - ID_TEAM_SKIN0 ) );
		return;
	}

	if ( id >= ID_ENEMY_SKIN0 && id < ID_ENEMY_SKIN0 + TEM_MAX_SKINSPAGE ) {
		side = &s_tem.sides[SIDE_ENEMY];
		TEM_SelectSkin( side, side->skinPage * TEM_MAX_SKINSPAGE + ( id - ID_ENEMY_SKIN0 ) );
		return;
	}

	switch ( id ) {
	case ID_TEAM_PREVMODEL:
		if ( s_tem.sides[SIDE_TEAM].modelPage > 0 ) {
			s_tem.sides[SIDE_TEAM].modelPage--;
			TEM_UpdateModelGrid( &s_tem.sides[SIDE_TEAM] );
		}
		break;
	case ID_TEAM_NEXTMODEL:
		if ( s_tem.sides[SIDE_TEAM].modelPage < s_tem.numModelPages - 1 ) {
			s_tem.sides[SIDE_TEAM].modelPage++;
			TEM_UpdateModelGrid( &s_tem.sides[SIDE_TEAM] );
		}
		break;
	case ID_TEAM_PREVSKIN:
		if ( s_tem.sides[SIDE_TEAM].skinPage > 0 ) {
			s_tem.sides[SIDE_TEAM].skinPage--;
			TEM_UpdateSkinGrid( &s_tem.sides[SIDE_TEAM] );
		}
		break;
	case ID_TEAM_NEXTSKIN:
		if ( s_tem.sides[SIDE_TEAM].skinPage < s_tem.sides[SIDE_TEAM].numSkinPages - 1 ) {
			s_tem.sides[SIDE_TEAM].skinPage++;
			TEM_UpdateSkinGrid( &s_tem.sides[SIDE_TEAM] );
		}
		break;
	case ID_ENEMY_PREVMODEL:
		if ( s_tem.sides[SIDE_ENEMY].modelPage > 0 ) {
			s_tem.sides[SIDE_ENEMY].modelPage--;
			TEM_UpdateModelGrid( &s_tem.sides[SIDE_ENEMY] );
		}
		break;
	case ID_ENEMY_NEXTMODEL:
		if ( s_tem.sides[SIDE_ENEMY].modelPage < s_tem.numModelPages - 1 ) {
			s_tem.sides[SIDE_ENEMY].modelPage++;
			TEM_UpdateModelGrid( &s_tem.sides[SIDE_ENEMY] );
		}
		break;
	case ID_ENEMY_PREVSKIN:
		if ( s_tem.sides[SIDE_ENEMY].skinPage > 0 ) {
			s_tem.sides[SIDE_ENEMY].skinPage--;
			TEM_UpdateSkinGrid( &s_tem.sides[SIDE_ENEMY] );
		}
		break;
	case ID_ENEMY_NEXTSKIN:
		if ( s_tem.sides[SIDE_ENEMY].skinPage < s_tem.sides[SIDE_ENEMY].numSkinPages - 1 ) {
			s_tem.sides[SIDE_ENEMY].skinPage++;
			TEM_UpdateSkinGrid( &s_tem.sides[SIDE_ENEMY] );
		}
		break;
	}
}


/*
=================
TEM_MenuDraw
=================
*/
static void TEM_MenuDraw( void ) {
	int			s;
	temSide_t	*side;

	UI_RWA_DrawBanner( "TEAM ENEMY MODELS" );

	for ( s = 0; s < NUM_SIDES; s++ ) {
		side = &s_tem.sides[s];

		// Preview panel
		UI_RWA_DrawPanel( side->prevX, TEM_TOP, TEM_PREV_W, TEM_PANEL_H );
		UI_RWA_DrawSection( side->prevX + 8, TEM_HEAD_Y, TEM_PREV_W - 16, side->title );

		// Model + Skin selection panel
		UI_RWA_DrawPanel( side->selX, TEM_TOP, TEM_SEL_W, TEM_PANEL_H );
		UI_RWA_DrawSection( side->selX + 8, TEM_HEAD_Y, TEM_SEL_W - 16, side->modelsHeader );
		UI_RWA_DrawSection( side->selX + 8, TEM_SKINS_HEAD_Y, TEM_SEL_W - 16, "SKINS" );

		if ( s_tem.numModelPages > 1 ) {
			UI_DrawString( side->selX + TEM_SEL_W - 36, TEM_HEAD_Y + 2,
				va( "%i/%i", side->modelPage + 1, s_tem.numModelPages ),
				UI_RIGHT | UI_SMALLFONT, rwa_hintColor );
		}
		if ( side->hasModel && side->numSkinPages > 1 ) {
			UI_DrawString( side->selX + TEM_SEL_W - 8, TEM_SKINS_HEAD_Y + 2,
				va( "%i/%i", side->skinPage + 1, side->numSkinPages ),
				UI_RIGHT | UI_SMALLFONT, rwa_hintColor );
		}

		if ( side->hasModel ) {
			UI_DrawString( side->selX + TEM_SEL_W / 2, TEM_SELECTED_TXT_Y,
				va( "%s / %s", side->modelName, side->skinName ),
				UI_CENTER | UI_SMALLFONT, text_color_normal );
		} else {
			UI_DrawString( side->selX + TEM_SEL_W / 2, TEM_SELECTED_TXT_Y,
				"Default (none)", UI_CENTER | UI_SMALLFONT, rwa_hintColor );
		}

		// Color slider panel
		UI_RWA_DrawPanel( side->colorX, TEM_COLOR_Y, TEM_COLOR_W, TEM_COLOR_H );
	}

	Menu_Draw( &s_tem.menu );
}


/*
=================
TEM_InitSide
=================
*/
static void TEM_InitSide( temSide_t *side, int sideIndex ) {
	int	i, j, k;
	int	gridX, x, y, arrowX;
	int	modelIdBase, skinIdBase;
	int	prevModelId, nextModelId, prevSkinId, nextSkinId, colorId;

	side->sideIndex = sideIndex;
	if ( sideIndex == SIDE_TEAM ) {
		side->modelCvar = "cg_teamModel";
		side->colorCvar = "cg_teamColors";
		side->title = "TEAM";
		side->modelsHeader = "MODELS";
		side->colorHeader = "TEAM COLOR";
		side->prevX = TEM_TEAM_PREV_X;
		side->selX = TEM_TEAM_SEL_X;
		side->colorX = TEM_TEAM_COLOR_X;
		modelIdBase = ID_TEAM_MODEL0;
		skinIdBase = ID_TEAM_SKIN0;
		prevModelId = ID_TEAM_PREVMODEL;
		nextModelId = ID_TEAM_NEXTMODEL;
		prevSkinId = ID_TEAM_PREVSKIN;
		nextSkinId = ID_TEAM_NEXTSKIN;
		colorId = ID_TEAM_COLOR;
	} else {
		side->modelCvar = "cg_enemyModel";
		side->colorCvar = "cg_enemyColors";
		side->title = "ENEMY";
		side->modelsHeader = "MODELS";
		side->colorHeader = "ENEMY COLOR";
		side->prevX = TEM_ENEMY_PREV_X;
		side->selX = TEM_ENEMY_SEL_X;
		side->colorX = TEM_ENEMY_COLOR_X;
		modelIdBase = ID_ENEMY_MODEL0;
		skinIdBase = ID_ENEMY_SKIN0;
		prevModelId = ID_ENEMY_PREVMODEL;
		nextModelId = ID_ENEMY_NEXTMODEL;
		prevSkinId = ID_ENEMY_PREVSKIN;
		nextSkinId = ID_ENEMY_NEXTSKIN;
		colorId = ID_ENEMY_COLOR;
	}

	gridX = side->selX + ( TEM_SEL_W - TEM_GRID_W ) / 2;

	// 4x3 model grid
	y = TEM_GRID_Y;
	for ( i = 0, k = 0; i < TEM_GRID_ROWS; i++ ) {
		x = gridX;
		for ( j = 0; j < TEM_GRID_COLS; j++, k++ ) {
			side->models[k].generic.type = MTYPE_BITMAP;
			side->models[k].generic.flags = QMF_LEFT_JUSTIFY | QMF_NODEFAULTINIT | QMF_PULSEIFFOCUS;
			side->models[k].generic.id = modelIdBase + k;
			side->models[k].generic.ownerdraw = TEM_PicDraw;
			side->models[k].generic.callback = TEM_MenuEvent;
			side->models[k].generic.x = x;
			side->models[k].generic.y = y;
			side->models[k].width = TEM_ICON_SIZE;
			side->models[k].height = TEM_ICON_SIZE;
			TEM_PicInit( &side->models[k] );
			Menu_AddItem( &s_tem.menu, &side->models[k] );
			x += TEM_ICON_SIZE + TEM_ICON_GAP;
		}
		y += TEM_ICON_SIZE + TEM_ICON_GAP;
	}

	// Optional model page arrows in header
	side->modelPrev.generic.type = MTYPE_PTEXT;
	side->modelPrev.generic.flags = QMF_CENTER_JUSTIFY | QMF_PULSEIFFOCUS;
	side->modelPrev.generic.x = side->selX + TEM_SEL_W - 26;
	side->modelPrev.generic.y = TEM_HEAD_Y;
	side->modelPrev.generic.id = prevModelId;
	side->modelPrev.generic.callback = TEM_MenuEvent;
	side->modelPrev.string = "<";
	side->modelPrev.color = color_menu;
	side->modelPrev.style = UI_CENTER | UI_SMALLFONT;
	Menu_AddItem( &s_tem.menu, &side->modelPrev );

	side->modelNext.generic.type = MTYPE_PTEXT;
	side->modelNext.generic.flags = QMF_CENTER_JUSTIFY | QMF_PULSEIFFOCUS;
	side->modelNext.generic.x = side->selX + TEM_SEL_W - 12;
	side->modelNext.generic.y = TEM_HEAD_Y;
	side->modelNext.generic.id = nextModelId;
	side->modelNext.generic.callback = TEM_MenuEvent;
	side->modelNext.string = ">";
	side->modelNext.color = color_menu;
	side->modelNext.style = UI_CENTER | UI_SMALLFONT;
	Menu_AddItem( &s_tem.menu, &side->modelNext );

	// 4x1 skin row
	x = gridX;
	for ( i = 0; i < TEM_MAX_SKINSPAGE; i++ ) {
		side->skins[i].generic.type = MTYPE_BITMAP;
		side->skins[i].generic.flags = QMF_LEFT_JUSTIFY | QMF_NODEFAULTINIT | QMF_PULSEIFFOCUS;
		side->skins[i].generic.id = skinIdBase + i;
		side->skins[i].generic.ownerdraw = TEM_PicDraw;
		side->skins[i].generic.callback = TEM_MenuEvent;
		side->skins[i].generic.x = x;
		side->skins[i].generic.y = TEM_SKINS_Y;
		side->skins[i].width = TEM_ICON_SIZE;
		side->skins[i].height = TEM_ICON_SIZE;
		TEM_PicInit( &side->skins[i] );
		Menu_AddItem( &s_tem.menu, &side->skins[i] );
		x += TEM_ICON_SIZE + TEM_ICON_GAP;
	}

	// Skin page arrows centered under skins row
	arrowX = side->selX + ( TEM_SEL_W - 128 ) / 2;
	side->skinArrows.generic.type = MTYPE_BITMAP;
	side->skinArrows.generic.name = TEM_ARROWSLR;
	side->skinArrows.generic.flags = QMF_INACTIVE | QMF_HIDDEN;
	side->skinArrows.generic.x = arrowX;
	side->skinArrows.generic.y = TEM_SKINARROWS_Y;
	side->skinArrows.width = 128;
	side->skinArrows.height = 32;
	Menu_AddItem( &s_tem.menu, &side->skinArrows );

	side->skinLeft.generic.type = MTYPE_BITMAP;
	side->skinLeft.generic.flags = QMF_LEFT_JUSTIFY | QMF_PULSEIFFOCUS | QMF_HIDDEN;
	side->skinLeft.generic.callback = TEM_MenuEvent;
	side->skinLeft.generic.id = prevSkinId;
	side->skinLeft.generic.x = arrowX;
	side->skinLeft.generic.y = TEM_SKINARROWS_Y;
	side->skinLeft.width = 64;
	side->skinLeft.height = 32;
	side->skinLeft.focuspic = TEM_ARROWSL;
	Menu_AddItem( &s_tem.menu, &side->skinLeft );

	side->skinRight.generic.type = MTYPE_BITMAP;
	side->skinRight.generic.flags = QMF_LEFT_JUSTIFY | QMF_PULSEIFFOCUS | QMF_HIDDEN;
	side->skinRight.generic.callback = TEM_MenuEvent;
	side->skinRight.generic.id = nextSkinId;
	side->skinRight.generic.x = arrowX + 61;
	side->skinRight.generic.y = TEM_SKINARROWS_Y;
	side->skinRight.width = 64;
	side->skinRight.height = 32;
	side->skinRight.focuspic = TEM_ARROWSR;
	Menu_AddItem( &s_tem.menu, &side->skinRight );

	// 3D model preview
	side->preview.bitmap.generic.type = MTYPE_BITMAP;
	side->preview.bitmap.generic.flags = QMF_INACTIVE;
	side->preview.bitmap.generic.ownerdraw = TEM_DrawPreview;
	side->preview.bitmap.generic.x = side->prevX + 4;
	side->preview.bitmap.generic.y = TEM_GRID_Y;
	side->preview.bitmap.width = TEM_PREV_W - 8;
	side->preview.bitmap.height = 224;
	side->preview.bNoAutoUpdate = qtrue;
	side->preview.bNoIdleAnim = qtrue;
	Menu_AddItem( &s_tem.menu, &side->preview.bitmap );

	// Wide Effects-style color slider
	side->colorSlider.generic.type = MTYPE_SLIDER;
	side->colorSlider.generic.flags = QMF_NODEFAULTINIT | QMF_SMALLFONT | QMF_RWA_COLORBAR;	// RWA: drag follows the mouse
	side->colorSlider.generic.id = colorId;
	side->colorSlider.generic.callback = TEM_MenuEvent;
	side->colorSlider.generic.ownerdraw = TEM_DrawColorSlider;
	side->colorSlider.generic.x = side->colorX + 10;
	side->colorSlider.generic.y = TEM_COLOR_Y + 30;
	side->colorSlider.generic.left = side->colorX + 8;
	side->colorSlider.generic.right = side->colorX + TEM_COLOR_W - 8;
	side->colorSlider.generic.top = TEM_COLOR_Y + 24;
	side->colorSlider.generic.bottom = TEM_COLOR_Y + TEM_COLOR_H - 2;
	side->colorSlider.width = TEM_SLIDER_W;
	side->colorSlider.minvalue = 0;
	side->colorSlider.maxvalue = 10;	// RWA: Auto plus 10 hue colors
	Menu_AddItem( &s_tem.menu, &side->colorSlider );
}


/*
=================
UI_TeamEnemyModels_Cache
=================
*/
void UI_TeamEnemyModels_Cache( void ) {
	trap_R_RegisterShaderNoMip( TEM_BACK0 );
	trap_R_RegisterShaderNoMip( TEM_BACK1 );
	trap_R_RegisterShaderNoMip( TEM_RESET0 );
	trap_R_RegisterShaderNoMip( TEM_RESET1 );
	trap_R_RegisterShaderNoMip( TEM_ARROWSLR );
	trap_R_RegisterShaderNoMip( TEM_ARROWSL );
	trap_R_RegisterShaderNoMip( TEM_ARROWSR );
	s_tem.selectPic = trap_R_RegisterShaderNoMip( TEM_SELECT );
	s_tem.selectedPic = trap_R_RegisterShaderNoMip( TEM_SELECTED );
	s_tem.fxBasePic = trap_R_RegisterShaderNoMip( TEM_FX_BASE );
	s_tem.fxButton[0] = trap_R_RegisterShaderNoMip( TEM_SLIDER_BUTTON0 );
	s_tem.fxButton[1] = trap_R_RegisterShaderNoMip( TEM_SLIDER_BUTTON1 );
}


/*
=================
TEM_MenuInit
=================
*/
static void TEM_MenuInit( void ) {
	memset( &s_tem, 0, sizeof( s_tem ) );

	UI_TeamEnemyModels_Cache();

	s_tem.menu.fullscreen = qtrue;
	s_tem.menu.wrapAround = qtrue;
	s_tem.menu.draw = TEM_MenuDraw;

	TEM_BuildModelList();

	TEM_InitSide( &s_tem.sides[SIDE_TEAM], SIDE_TEAM );
	TEM_InitSide( &s_tem.sides[SIDE_ENEMY], SIDE_ENEMY );

	s_tem.back.generic.type = MTYPE_BITMAP;
	s_tem.back.generic.name = TEM_BACK0;
	s_tem.back.generic.flags = QMF_LEFT_JUSTIFY | QMF_PULSEIFFOCUS;
	s_tem.back.generic.id = ID_BACK;
	s_tem.back.generic.callback = TEM_MenuEvent;
	s_tem.back.generic.x = UI_RWA_Left() - 4;	// RWA: left edge of the wide layout, as in Controls/Preferences
	s_tem.back.generic.y = 480 - 64;
	s_tem.back.width = 128;
	s_tem.back.height = 64;
	s_tem.back.focuspic = TEM_BACK1;
	Menu_AddItem( &s_tem.menu, &s_tem.back );

	// RESET button, bottom right, mirroring BACK
	s_tem.reset.generic.type = MTYPE_BITMAP;
	s_tem.reset.generic.name = TEM_RESET0;
	s_tem.reset.generic.flags = QMF_RIGHT_JUSTIFY | QMF_PULSEIFFOCUS;
	s_tem.reset.generic.id = ID_DEFAULT;
	s_tem.reset.generic.callback = TEM_MenuEvent;
	s_tem.reset.generic.x = UI_RWA_Left() + UI_RWA_Width() + 4;	// RWA: right edge of the wide layout, as in Controls/Preferences
	s_tem.reset.generic.y = 480 - 64;
	s_tem.reset.width = 128;
	s_tem.reset.height = 64;
	s_tem.reset.focuspic = TEM_RESET1;
	Menu_AddItem( &s_tem.menu, &s_tem.reset );

	TEM_SyncSideFromCvars( &s_tem.sides[SIDE_TEAM] );
	TEM_SyncSideFromCvars( &s_tem.sides[SIDE_ENEMY] );
}


/*
=================
UI_TeamEnemyModelsMenu
=================
*/
void UI_TeamEnemyModelsMenu( void ) {
	TEM_MenuInit();
	UI_PushMenu( &s_tem.menu );
}
