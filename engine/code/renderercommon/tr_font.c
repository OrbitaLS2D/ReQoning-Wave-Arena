/*
===========================================================================
Copyright (C) 1999-2005 Id Software, Inc.

This file is part of Quake III Arena source code.

Quake III Arena source code is free software; you can redistribute it
and/or modify it under the terms of the GNU General Public License as
published by the Free Software Foundation; either version 2 of the License,
or (at your option) any later version.

Quake III Arena source code is distributed in the hope that it will be
useful, but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with Quake III Arena source code; if not, write to the Free Software
Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
===========================================================================
*/
// tr_font.c
//
// RWA: runtime TrueType font rasterizer using stb_truetype.h (public domain /
// MIT, no external FreeType dependency, shared by both OpenGL and Vulkan
// renderers on Linux and Windows). Also keeps the legacy pre-rendered
// "fonts/fontImage_<pointSize>.dat" fallback for Q3TA compatibility.

#include <math.h>
#include <stdlib.h>

#include "../qcommon/q_shared.h"
#include "../qcommon/qcommon.h"
#include "../renderercommon/tr_public.h"

#define STBTT_STATIC
#define STB_TRUETYPE_IMPLEMENTATION
#include "stb_truetype.h"

// RWA: shared renderer entry points (identical in renderer/ and renderervk/)
typedef struct image_s image_t;

typedef enum {
	IMGFLAG_NONE           = 0x0000,
	IMGFLAG_MIPMAP         = 0x0001,
	IMGFLAG_PICMIP         = 0x0002,
	IMGFLAG_CLAMPTOEDGE    = 0x0004,
	IMGFLAG_CLAMPTOBORDER  = 0x0008,
	IMGFLAG_NO_COMPRESSION = 0x0010,
	IMGFLAG_NOLIGHTSCALE   = 0x0020,
	IMGFLAG_LIGHTMAP       = 0x0040,
	IMGFLAG_NOSCALE        = 0x0080,
	IMGFLAG_RGB            = 0x0100,
	IMGFLAG_COLORSHIFT     = 0x0200,
} imgFlags_t;

#define LIGHTMAP_2D -4

extern void R_IssuePendingRenderCommands( void );
extern qhandle_t RE_RegisterShaderNoMip( const char *name );
extern image_t *R_CreateImage( const char *name, const char *name2, byte *pic, int width, int height, imgFlags_t flags );
extern qhandle_t RE_RegisterShaderFromImage( const char *name, int lightmapIndex, image_t *image, qboolean mipRawImage );

#define MAX_FONTS 32	// RWA: raised from 6 for multiple TrueType fonts & sizes
static int registeredFontCount = 0;
static fontInfo_t registeredFont[MAX_FONTS];

static int fdOffset;
static byte	*fdFile;

static int readInt( void ) {
	int i = ((unsigned int)fdFile[fdOffset] | ((unsigned int)fdFile[fdOffset+1]<<8) | ((unsigned int)fdFile[fdOffset+2]<<16) | ((unsigned int)fdFile[fdOffset+3]<<24));
	fdOffset += 4;
	return i;
}

typedef union {
	byte	fred[4];
	float	ffred;
} poor;

float readFloat( void ) {
	poor	me;
#if defined Q3_BIG_ENDIAN
	me.fred[0] = fdFile[fdOffset+3];
	me.fred[1] = fdFile[fdOffset+2];
	me.fred[2] = fdFile[fdOffset+1];
	me.fred[3] = fdFile[fdOffset+0];
#elif defined Q3_LITTLE_ENDIAN
	me.fred[0] = fdFile[fdOffset+0];
	me.fred[1] = fdFile[fdOffset+1];
	me.fred[2] = fdFile[fdOffset+2];
	me.fred[3] = fdFile[fdOffset+3];
#endif
	fdOffset += 4;
	return me.ffred;
}

// RWA: rasterize a TrueType font (.ttf/.otf) into an RGBA atlas texture
static qboolean R_RegisterTrueTypeFont( const char *fontName, int pointSize, const char *cacheKey, fontInfo_t *font ) {
	void			*faceData = NULL;
	int				fileLen;
	stbtt_fontinfo	ttf;
	float			scale;
	int				ascent, descent, lineGap;
	int				baseline, lineHeight;
	int				atlasSize;
	int				pad = 2;
	int				ch;
	int				penX, penY, rowH;
	int				gx[GLYPHS_PER_FONT], gy[GLYPHS_PER_FONT];
	int				gw[GLYPHS_PER_FONT], gh[GLYPHS_PER_FONT];
	int				ix0[GLYPHS_PER_FONT], iy0[GLYPHS_PER_FONT], iy1[GLYPHS_PER_FONT];
	int				adv[GLYPHS_PER_FONT];
	byte			*atlas = NULL;
	byte			*tmpBmp = NULL;
	int				tmpCap = 0;
	image_t			*image;
	qhandle_t		shader;
	char			imageName[MAX_QPATH];
	qboolean		packed;

	fileLen = ri.FS_ReadFile( fontName, &faceData );
	if ( fileLen <= 0 || !faceData ) {
		return qfalse;
	}

	if ( !stbtt_InitFont( &ttf, (const unsigned char *)faceData,
			stbtt_GetFontOffsetForIndex( (const unsigned char *)faceData, 0 ) ) ) {
		ri.Printf( PRINT_WARNING, "RE_RegisterFont: failed to parse TrueType font %s\n", fontName );
		ri.FS_FreeFile( faceData );
		return qfalse;
	}

	Com_Memset( font, 0, sizeof( *font ) );
	scale = stbtt_ScaleForPixelHeight( &ttf, (float)pointSize );
	stbtt_GetFontVMetrics( &ttf, &ascent, &descent, &lineGap );
	baseline = (int)ceilf( ascent * scale );
	lineHeight = (int)ceilf( ( ascent - descent ) * scale );

	Com_Memset( gx, 0, sizeof( gx ) );
	Com_Memset( gy, 0, sizeof( gy ) );
	Com_Memset( gw, 0, sizeof( gw ) );
	Com_Memset( gh, 0, sizeof( gh ) );
	Com_Memset( ix0, 0, sizeof( ix0 ) );
	Com_Memset( iy0, 0, sizeof( iy0 ) );
	Com_Memset( iy1, 0, sizeof( iy1 ) );
	Com_Memset( adv, 0, sizeof( adv ) );

	for ( ch = 32; ch <= 126; ch++ ) {
		int advance, lsb, x0, y0, x1, y1;
		stbtt_GetCodepointHMetrics( &ttf, ch, &advance, &lsb );
		stbtt_GetCodepointBitmapBox( &ttf, ch, scale, scale, &x0, &y0, &x1, &y1 );
		adv[ch] = (int)floorf( advance * scale + 0.5f );
		ix0[ch] = x0;
		iy0[ch] = y0;
		iy1[ch] = y1;
		gw[ch] = x1 - x0;
		gh[ch] = y1 - y0;
	}

	// Pick smallest power-of-two atlas that fits all printable ASCII glyphs
	atlasSize = ( pointSize <= 20 ) ? 256 : ( ( pointSize <= 48 ) ? 512 : 1024 );
	packed = qfalse;
	while ( atlasSize <= 2048 ) {
		penX = pad;
		penY = pad;
		rowH = 0;
		packed = qtrue;
		for ( ch = 32; ch <= 126; ch++ ) {
			if ( gw[ch] <= 0 || gh[ch] <= 0 ) {
				continue;
			}
			if ( penX + gw[ch] + pad > atlasSize ) {
				penX = pad;
				penY += rowH + pad;
				rowH = 0;
			}
			if ( penY + gh[ch] + pad > atlasSize ) {
				packed = qfalse;
				break;
			}
			gx[ch] = penX;
			gy[ch] = penY;
			penX += gw[ch] + pad;
			if ( gh[ch] > rowH ) {
				rowH = gh[ch];
			}
		}
		if ( packed ) {
			break;
		}
		atlasSize *= 2;
	}

	if ( !packed ) {
		ri.Printf( PRINT_WARNING, "RE_RegisterFont: %s at %ipx too large for 2048 atlas\n", fontName, pointSize );
		ri.FS_FreeFile( faceData );
		return qfalse;
	}

	atlas = (byte *)ri.Malloc( (size_t)atlasSize * (size_t)atlasSize * 4 );
	Com_Memset( atlas, 0, (size_t)atlasSize * (size_t)atlasSize * 4 );

	for ( ch = 32; ch <= 126; ch++ ) {
		int w = gw[ch], h = gh[ch];
		int y, x;
		if ( w <= 0 || h <= 0 ) {
			continue;
		}
		if ( w * h > tmpCap ) {
			if ( tmpBmp ) {
				ri.Free( tmpBmp );
			}
			tmpCap = w * h;
			tmpBmp = (byte *)ri.Malloc( (size_t)tmpCap );
		}
		stbtt_MakeCodepointBitmap( &ttf, tmpBmp, w, h, w, scale, scale, ch );
		for ( y = 0; y < h; y++ ) {
			byte *dst = atlas + ( (size_t)( gy[ch] + y ) * atlasSize + gx[ch] ) * 4;
			const byte *src = tmpBmp + (size_t)y * w;
			for ( x = 0; x < w; x++ ) {
				dst[x * 4 + 0] = 255;
				dst[x * 4 + 1] = 255;
				dst[x * 4 + 2] = 255;
				dst[x * 4 + 3] = src[x];
			}
		}
	}

	if ( tmpBmp ) {
		ri.Free( tmpBmp );
	}

	Com_sprintf( imageName, sizeof( imageName ), "*ttf_%i_%i", registeredFontCount, pointSize );
	image = R_CreateImage( imageName, NULL, atlas, atlasSize, atlasSize,
		IMGFLAG_CLAMPTOEDGE | IMGFLAG_NO_COMPRESSION | IMGFLAG_NOLIGHTSCALE | IMGFLAG_NOSCALE );
	ri.Free( atlas );
	ri.FS_FreeFile( faceData );

	if ( !image ) {
		ri.Printf( PRINT_WARNING, "RE_RegisterFont: failed to create atlas image for %s\n", fontName );
		return qfalse;
	}

	shader = RE_RegisterShaderFromImage( imageName, LIGHTMAP_2D, image, qfalse );

	for ( ch = 32; ch <= 126; ch++ ) {
		glyphInfo_t *g = &font->glyphs[ch];
		g->height      = gh[ch];
		g->imageWidth  = gw[ch];
		g->imageHeight = gh[ch];
		g->pitch       = ix0[ch];
		g->top         = -iy0[ch];
		g->bottom      = iy1[ch];
		g->xSkip       = adv[ch];
		g->s           = (float)gx[ch] / (float)atlasSize;
		g->t           = (float)gy[ch] / (float)atlasSize;
		g->s2          = (float)( gx[ch] + gw[ch] ) / (float)atlasSize;
		g->t2          = (float)( gy[ch] + gh[ch] ) / (float)atlasSize;
		g->glyph       = shader;
		Q_strncpyz( g->shaderName, imageName, sizeof( g->shaderName ) );
	}

	// RWA: store font-wide vertical metrics & pixel height in unused glyph 0
	font->glyphs[0].top    = baseline;
	font->glyphs[0].height = lineHeight;
	font->glyphs[0].xSkip  = pointSize;
	font->glyphs[0].glyph  = shader;
	font->glyphScale       = 48.0f / (float)pointSize;
	Q_strncpyz( font->name, cacheKey, sizeof( font->name ) );

	Com_Memcpy( &registeredFont[registeredFontCount++], font, sizeof( fontInfo_t ) );
	return qtrue;
}

void RE_RegisterFont(const char *fontName, int pointSize, fontInfo_t *font) {
	void *faceData;
	int i, len;
	char name[1024];
	char cacheKey[MAX_QPATH];

	if (!fontName || !fontName[0]) {
		ri.Printf(PRINT_ALL, "RE_RegisterFont: called with empty name\n");
		return;
	}

	if (pointSize <= 0) {
		pointSize = 12;
	}

	//R_IssuePendingRenderCommands();

	// RWA: check cache by (fontName, pointSize) first
	Com_sprintf( cacheKey, sizeof( cacheKey ), "%s:%i", fontName, pointSize );
	for (i = 0; i < registeredFontCount; i++) {
		if (Q_stricmp(cacheKey, registeredFont[i].name) == 0) {
			Com_Memcpy(font, &registeredFont[i], sizeof(fontInfo_t));
			return;
		}
	}

	if (registeredFontCount >= MAX_FONTS) {
		ri.Printf(PRINT_WARNING, "RE_RegisterFont: Too many fonts registered already.\n");
		return;
	}

	// RWA: try loading as a TrueType font (.ttf/.otf) directly from the VFS
	if ( R_RegisterTrueTypeFont( fontName, pointSize, cacheKey, font ) ) {
		return;
	}

	// Legacy Q3TA pre-rendered fontImage_<pointSize>.dat fallback
	Com_sprintf(name, sizeof(name), "fonts/fontImage_%i.dat",pointSize);
	for (i = 0; i < registeredFontCount; i++) {
		if (Q_stricmp(name, registeredFont[i].name) == 0) {
			Com_Memcpy(font, &registeredFont[i], sizeof(fontInfo_t));
			return;
		}
	}

	len = ri.FS_ReadFile(name, NULL);
	if (len == sizeof(fontInfo_t)) {
		ri.FS_ReadFile(name, &faceData);
		fdOffset = 0;
		fdFile = faceData;
		for(i=0; i<GLYPHS_PER_FONT; i++) {
			font->glyphs[i].height		= readInt();
			font->glyphs[i].top			= readInt();
			font->glyphs[i].bottom		= readInt();
			font->glyphs[i].pitch		= readInt();
			font->glyphs[i].xSkip		= readInt();
			font->glyphs[i].imageWidth	= readInt();
			font->glyphs[i].imageHeight = readInt();
			font->glyphs[i].s			= readFloat();
			font->glyphs[i].t			= readFloat();
			font->glyphs[i].s2			= readFloat();
			font->glyphs[i].t2			= readFloat();
			font->glyphs[i].glyph		= readInt();
			Q_strncpyz(font->glyphs[i].shaderName, (const char *)&fdFile[fdOffset], sizeof(font->glyphs[i].shaderName));
			fdOffset += sizeof(font->glyphs[i].shaderName);
		}
		font->glyphScale = readFloat();
		Com_Memcpy(font->name, &fdFile[fdOffset], MAX_QPATH);

		Q_strncpyz(font->name, name, sizeof(font->name));
		for (i = GLYPH_START; i <= GLYPH_END; i++) {
			font->glyphs[i].glyph = RE_RegisterShaderNoMip(font->glyphs[i].shaderName);
		}
		Com_Memcpy(&registeredFont[registeredFontCount++], font, sizeof(fontInfo_t));
		ri.FS_FreeFile(faceData);
		return;
	}

	ri.Printf(PRINT_WARNING, "RE_RegisterFont: failed to load font %s (pointSize %i)\n", fontName, pointSize);
}


void R_InitFreeType(void) {
	registeredFontCount = 0;
}


void R_DoneFreeType(void) {
	registeredFontCount = 0;
}
