// Copyright (C) 1999-2000 Id Software, Inc.
//
// cg_drawtools.c -- helper functions called by cg_draw, cg_scoreboard, cg_info, etc
#include "cg_local.h"

/*
================
CG_AdjustFrom640

Adjusted for resolution and screen aspect ratio
================
*/
void CG_AdjustFrom640( float *x, float *y, float *w, float *h ) 
{
	// scale for screen sizes
	*x = *x * cgs.screenXScale + cgs.screenXBias;
	*y = *y * cgs.screenYScale + cgs.screenYBias;
	*w *= cgs.screenXScale;
	*h *= cgs.screenYScale;
}


/*
================
CG_FillRect

Coordinates are 640*480 virtual values
=================
*/
void CG_FillRect( float x, float y, float width, float height, const float *color ) {
	trap_R_SetColor( color );

	CG_AdjustFrom640( &x, &y, &width, &height );
	trap_R_DrawStretchPic( x, y, width, height, 0, 0, 0, 0, cgs.media.whiteShader );

	trap_R_SetColor( NULL );
}


/*
================
CG_FillScreen
================
*/
void CG_FillScreen( const float *color )
{
	trap_R_SetColor( color );
	trap_R_DrawStretchPic( 0, 0, cgs.glconfig.vidWidth, cgs.glconfig.vidHeight, 0, 0, 0, 0, cgs.media.whiteShader );
	trap_R_SetColor( NULL );
}


/*
================
CG_DrawSides

Coords are virtual 640x480
================
*/
void CG_DrawSides(float x, float y, float w, float h, float size) {
	CG_AdjustFrom640( &x, &y, &w, &h );
	size *= cgs.screenXScale;
	trap_R_DrawStretchPic( x, y, size, h, 0, 0, 0, 0, cgs.media.whiteShader );
	trap_R_DrawStretchPic( x + w - size, y, size, h, 0, 0, 0, 0, cgs.media.whiteShader );
}


void CG_DrawTopBottom(float x, float y, float w, float h, float size) {
	CG_AdjustFrom640( &x, &y, &w, &h );
	size *= cgs.screenYScale;
	trap_R_DrawStretchPic( x, y, w, size, 0, 0, 0, 0, cgs.media.whiteShader );
	trap_R_DrawStretchPic( x, y + h - size, w, size, 0, 0, 0, 0, cgs.media.whiteShader );
}


/*
================
UI_DrawRect

Coordinates are 640*480 virtual values
=================
*/
void CG_DrawRect( float x, float y, float width, float height, float size, const float *color ) {
	trap_R_SetColor( color );

	CG_DrawTopBottom(x, y, width, height, size);
	CG_DrawSides(x, y, width, height, size);

	trap_R_SetColor( NULL );
}


/*
================
CG_DrawPic

Coordinates are 640*480 virtual values
=================
*/
void CG_DrawPic( float x, float y, float width, float height, qhandle_t hShader ) {
	CG_AdjustFrom640( &x, &y, &width, &height );
	trap_R_DrawStretchPic( x, y, width, height, 0, 0, 1, 1, hShader );
}


/*
===============
CG_DrawChar

Coordinates and size in 640*480 virtual screen size
===============
*/
static void CG_DrawChar( int x, int y, int width, int height, int ch ) {
	int row, col;
	float frow, fcol;
	float size;
	float	ax, ay, aw, ah;

	ch &= 255;

	if ( ch == ' ' ) {
		return;
	}

	ax = x;
	ay = y;
	aw = width;
	ah = height;
	CG_AdjustFrom640( &ax, &ay, &aw, &ah );

	row = ch>>4;
	col = ch&15;

	frow = row*0.0625;
	fcol = col*0.0625;
	size = 0.0625;

	trap_R_DrawStretchPic( ax, ay, aw, ah,
					   fcol, frow, 
					   fcol + size, frow + size, 
					   cgs.media.charsetShader );
}


/*
==================
CG_DrawStringExt

Draws a multi-colored string with a drop shadow, optionally forcing
to a fixed color.

Coordinates are at 640 by 480 virtual resolution
==================
*/

/*
===============================================================================
RWA: TrueType font helpers for cgame (Michroma HUD + JetBrains Mono labels)
===============================================================================
*/
static qboolean CG_TTFReady( const fontInfo_t *f ) {
	return ( f && f->glyphs[0].glyph != 0 && f->glyphs[0].xSkip > 0 ) ? qtrue : qfalse;
}

static float CG_TTFStringWidth( const fontInfo_t *f, const char *str, float pixelHeight, qboolean uppercase, float maxWidth ) {
	const char *s = str;
	float sc, width = 0.0f;

	if ( !str || !CG_TTFReady( f ) ) {
		return 0.0f;
	}
	sc = pixelHeight / (float)f->glyphs[0].xSkip;
	while ( *s ) {
		unsigned char ch;
		float adv;
		if ( Q_IsColorString( s ) ) {
			s += 2;
			continue;
		}
		ch = (unsigned char)*s;
		if ( uppercase && ch >= 'a' && ch <= 'z' ) {
			ch = ch - 'a' + 'A';
		}
		if ( ch >= 32 && ch <= 126 ) {
			adv = f->glyphs[ch].xSkip * sc;
			if ( maxWidth > 0.0f && width + adv > maxWidth ) {
				break;
			}
			width += adv;
		}
		s++;
	}
	return width;
}

static void CG_DrawTTFStringInternal( const fontInfo_t *f, float x, float y, float boxH,
	const char *str, const float *color, float pixelHeight, qboolean uppercase,
	qboolean forceColor, float maxWidth ) {
	const char *s = str;
	float pt, scX, scY, ax, maxAx, baselineY, capH;
	vec4_t c;

	if ( !str || !CG_TTFReady( f ) ) {
		return;
	}
	pt = (float)f->glyphs[0].xSkip;
	scX = ( pixelHeight / pt ) * cgs.screenXScale;
	scY = ( pixelHeight / pt ) * cgs.screenYScale;
	capH = f->glyphs['H'].top * scY;
	ax = x * cgs.screenXScale + cgs.screenXBias;
	maxAx = ( maxWidth > 0.0f ) ? ( ax + maxWidth * cgs.screenXScale ) : 9999999.0f;
	baselineY = ( y * cgs.screenYScale + cgs.screenYBias ) + ( boxH * cgs.screenYScale + capH ) * 0.5f;

	Vector4Copy( color, c );
	trap_R_SetColor( c );
	while ( *s ) {
		unsigned char ch;
		if ( Q_IsColorString( s ) ) {
			if ( !forceColor ) {
				VectorCopy( g_color_table[ ColorIndex( s[1] ) ], c );
				c[3] = color[3];
				trap_R_SetColor( c );
			}
			s += 2;
			continue;
		}
		ch = (unsigned char)*s;
		if ( uppercase && ch >= 'a' && ch <= 'z' ) {
			ch = ch - 'a' + 'A';
		}
		if ( ch >= 32 && ch <= 126 ) {
			const glyphInfo_t *g = &f->glyphs[ch];
			float adv = g->xSkip * scX;
			if ( ax + adv > maxAx || ax >= cgs.glconfig.vidWidth ) {
				break;
			}
			if ( ch != ' ' && g->imageWidth > 0 && g->imageHeight > 0 ) {
				float gx = ax + g->pitch * scX;
				float gy = baselineY - g->top * scY;
				trap_R_DrawStretchPic( gx, gy, g->imageWidth * scX, g->imageHeight * scY,
					g->s, g->t, g->s2, g->t2, g->glyph );
			}
			ax += adv;
		}
		s++;
	}
	trap_R_SetColor( NULL );
}

static float CG_TTFPixelHeight( float charWidth, float charHeight, qboolean mono ) {
	float pxH;
	if ( mono ) {
		pxH = charHeight * 1.35f;
		if ( pxH > charWidth * 2.15f ) {
			pxH = charWidth * 2.15f;
		}
	} else {
		pxH = charHeight * 1.25f;
		if ( pxH > charWidth * 1.75f ) {
			pxH = charWidth * 1.75f;
		}
	}
	return pxH;
}

void CG_DrawStringExt( int x, int y, const char *string, const float *setColor, 
		qboolean forceColor, qboolean shadow, int charWidth, int charHeight, int maxChars ) {
	vec4_t		color;
	const char	*s;
	int			xx;
	int			cnt;

	if (maxChars <= 0)
		maxChars = 32767; // do them all!

	// RWA: use TrueType Michroma for HUD strings
	if ( CG_TTFReady( &cgs.media.ttfMichroma ) ) {
		int flags = 0;
		if ( shadow ) flags |= DS_SHADOW;
		if ( forceColor ) flags |= DS_FORCE_COLOR;
		CG_DrawString( (float)x, (float)y, string, setColor, (float)charWidth, (float)charHeight, maxChars, flags );
		return;
	}

	// draw the drop shadow
	if (shadow) {
		color[0] = color[1] = color[2] = 0;
		color[3] = setColor[3];
		trap_R_SetColor( color );
		s = string;
		xx = x;
		cnt = 0;
		while ( *s && cnt < maxChars) {
			if ( Q_IsColorString( s ) ) {
				s += 2;
				continue;
			}
			CG_DrawChar( xx + 2, y + 2, charWidth, charHeight, *s );
			cnt++;
			xx += charWidth;
			s++;
		}
	}

	// draw the colored text
	s = string;
	xx = x;
	cnt = 0;
	trap_R_SetColor( setColor );
	while ( *s && cnt < maxChars) {
		if ( Q_IsColorString( s ) ) {
			if ( !forceColor ) {
				memcpy( color, g_color_table[ColorIndex(*(s+1))], sizeof( color ) );
				color[3] = setColor[3];
				trap_R_SetColor( color );
			}
			s += 2;
			continue;
		}
		CG_DrawChar( xx, y, charWidth, charHeight, *s );
		xx += charWidth;
		cnt++;
		s++;
	}
	trap_R_SetColor( NULL );
}


// new font renderer

#ifdef USE_NEW_FONT_RENDERER

#define MAX_FONT_SHADERS 4

typedef struct {
	float tc_prop[4];
	float tc_mono[4];
	float space1;
	float space2;
	float width;
} font_metric_t;

typedef struct {
	font_metric_t	metrics[256];
	qhandle_t		shader[ MAX_FONT_SHADERS ];
	int				shaderThreshold[ MAX_FONT_SHADERS ];
	int				shaderCount;
} font_t;

static font_t bigchars;
static font_t numbers;
static const font_t *font = &bigchars;
static const font_metric_t *metrics = &bigchars.metrics[0];


void CG_SelectFont( int index ) 
{
	if ( index == 0 )
		font = &bigchars;
	else
		font = &numbers;

	metrics = &font->metrics[0];
}


static qboolean CG_FileExist( const char *file )
{
	fileHandle_t	f;

	if ( !file || !file[0] )
		return qfalse;
	
	trap_FS_FOpenFile( file, &f, FS_READ );
	if ( f == FS_INVALID_HANDLE )
		return qfalse;
	else {
		trap_FS_FCloseFile( f );
		return qtrue;
	}
}


static void CG_LoadFont( font_t *fnt, const char *fontName )
{
	char buf[ 8000 ];
	fileHandle_t f;
	char *token, *text;
	float width, height, r_width, r_height;
	float char_width;
	float char_height;
	char shaderName[ MAX_FONT_SHADERS ][ MAX_QPATH ], tmpName[ MAX_QPATH ];
	int shaderCount;
	int shaderThreshold[ MAX_FONT_SHADERS ];
	font_metric_t *fm;
	int i, tmp, len, chars;
	float w1, w2;
	float s1, s2;
	float x0, y0;
	qboolean swapped;

	memset( fnt, 0, sizeof( *fnt ) );

	len = trap_FS_FOpenFile( fontName, &f, FS_READ );
	if ( f == FS_INVALID_HANDLE ) {
		CG_Printf( S_COLOR_YELLOW "CG_LoadFont: error opening %s\n", fontName );
		return;
	}

	if ( len >= sizeof( buf ) ) {
		CG_Printf( S_COLOR_YELLOW "CG_LoadFont: font file is too long: %i\n", len );
		len = sizeof( buf )-1;
	}

	trap_FS_Read( buf, len, f );
	trap_FS_FCloseFile( f );
	buf[ len ] = '\0';

	shaderCount = 0;

	text = buf; // initialize parser
	COM_BeginParseSession( fontName );

	while ( 1 )
	{
		token = COM_ParseExt( &text, qtrue );
		if ( token[0] == '\0' ) {
			Com_Printf( S_COLOR_RED "CG_LoadFont: parse error.\n" );
			return;
		}

		// font image
		if ( strcmp( token, "img" ) == 0 ) {
			if ( shaderCount >= MAX_FONT_SHADERS ) {
				Com_Printf( "CG_LoadFont: too many font images, ignoring.\n" );
				SkipRestOfLine( &text );
				continue;
			}
			token = COM_ParseExt( &text, qfalse );
			if ( !CG_FileExist( token ) ) {
				Com_Printf( "CG_LoadFont: font image '%s' doesn't exist.\n", token );
				return;
			}
			// save shader name
			Q_strncpyz( shaderName[ shaderCount ], token, sizeof( shaderName[ shaderCount ] ) );
			// get threshold
			token = COM_ParseExt( &text, qfalse );
			shaderThreshold[ shaderCount ] = atoi( token );

			//Com_Printf( S_COLOR_CYAN "img: %s, threshold: %i\n", shaderName[ shaderCount ], shaderThreshold[ shaderCount ] );
			shaderCount++;
			
			SkipRestOfLine( &text );
			continue;
		}

		// font parameters
		if ( strcmp( token, "fnt" ) == 0 ) {
			token = COM_ParseExt( &text, qfalse );
			if ( token[0] == '\0' || (width = atof( token )) <= 0.0 ) {
				Com_Printf( "CG_LoadFont: error reading image width.\n" );
				return;
			}
			r_width = 1.0 / width;

			token = COM_ParseExt( &text, qfalse );
			if ( token[0] == '\0' || (height = atof( token )) <= 0.0 ) {
				Com_Printf( "CG_LoadFont: error reading image height.\n" );
				return;
			}
			r_height = 1.0 / height;
			
			token = COM_ParseExt( &text, qfalse );
			if ( token[0] == '\0' ) {
				Com_Printf( "CG_LoadFont: error reading char widht.\n" );
				return;
			}
			char_width = atof( token );

			token = COM_ParseExt( &text, qfalse );
			if ( token[0] == '\0' ) {
				Com_Printf( "CG_LoadFont: error reading char height.\n" );
				return;
			}
			char_height = atof( token );

			break; // parse char metrics
		}
	}

	if ( shaderCount == 0 ) {
		Com_Printf( "CG_LoadFont: no font images specified in %s.\n", fontName );
		return;
	}

	fm = fnt->metrics;

	chars = 0;
	for ( ;; ) {
		// char index
		token = COM_ParseExt( &text, qtrue );
		if ( !token[0] )
			break;

		if ( token[0] == '\'' && token[1] && token[2] == '\'' ) // char code in form 'X'
			i = token[1] & 255;
		else // integer code
			i = atoi( token );

		if ( i < 0 || i > 255 ) {
			CG_Printf( S_COLOR_RED "CG_LoadFont: bad char index %i.\n", i );
			return;
		}
		fm = fnt->metrics + i;

		// x0
		token = COM_ParseExt( &text, qfalse );
		if ( !token[0] ) {
			CG_Printf( S_COLOR_RED "CG_LoadFont: error reading x0.\n" );
			return;
		}
		x0 = atof( token );
	
		// y0
		token = COM_ParseExt( &text, qfalse );
		if ( !token[0] ) {
			CG_Printf( S_COLOR_RED "CG_LoadFont: error reading y0.\n" );
			return;
		}
		y0 = atof( token );
		
		// w1-offset
		token = COM_ParseExt( &text, qfalse );
		if ( !token[0] ) {
			CG_Printf( S_COLOR_RED "CG_LoadFont: error reading x-offset.\n" );
			return;
		}
		w1 = atof( token );

		// w2-offset
		token = COM_ParseExt( &text, qfalse );
		if ( !token[0] ) {
			CG_Printf( S_COLOR_RED "CG_LoadFont: error reading x-length.\n" );
			return;
		}
		w2 = atof( token );

		// space1
		token = COM_ParseExt( &text, qfalse );
		if ( !token[0] ) {
			CG_Printf( S_COLOR_RED "CG_LoadFont: error reading space1.\n" );
			return;
		}
		s1 = atof( token );

		// space2
		token = COM_ParseExt( &text, qfalse );
		if ( !token[0] ) {
			CG_Printf( S_COLOR_RED "CG_LoadFont: error reading space2.\n" );
			return;
		}
		s2 = atof( token );

		fm->tc_mono[0] = x0 * r_width;
		fm->tc_mono[1] = y0 * r_height;
		fm->tc_mono[2] = ( x0 + char_width ) * r_width;
		fm->tc_mono[3] = ( y0 + char_height ) * r_height;

		// proportional y-coords is matching with mono
		fm->tc_prop[1] = fm->tc_mono[1];
		fm->tc_prop[3] = fm->tc_mono[3];

		fm->width = w2 / char_width;
		fm->space1 = s1 / char_width;
		fm->space2 = (s2 + w2) / char_width;
		fm->tc_prop[0] = fm->tc_mono[0] + (w1 * r_width);
		fm->tc_prop[2] = fm->tc_prop[0] + (w2 * r_width);

		chars++;

		SkipRestOfLine( &text );
	}

	// sort images by threshold
	do {
		for ( swapped = qfalse, i = 1 ; i < shaderCount; i++ ) {
			if ( shaderThreshold[i-1] > shaderThreshold[i] ) {
				tmp = shaderThreshold[i-1];
				shaderThreshold[i-1] = shaderThreshold[i];
				shaderThreshold[i] = tmp;
				strcpy( tmpName, shaderName[i-1] );
				strcpy( shaderName[i-1], shaderName[i] );
				strcpy( shaderName[i], tmpName );
				swapped = qtrue;
			}
		}
	} while ( swapped );

	// always assume zero threshold for lowest-quality shader
	shaderThreshold[0] = 0;
	
	fnt->shaderCount = shaderCount;
	for ( i = 0; i < shaderCount; i++ ) {
		fnt->shader[i] = trap_R_RegisterShaderNoMip( shaderName[i] );
		fnt->shaderThreshold[i] = shaderThreshold[i];
	}

	CG_Printf( "Font '%s' loaded with %i chars and %i images\n", fontName, chars, shaderCount );
}


void CG_LoadFonts( void ) 
{
	CG_LoadFont( &bigchars, "gfx/2d/bigchars.cfg" );
	// RWA: unused missionpackplus numbers font removed; nothing selects it (CG_SelectFont is never called)
	//CG_LoadFont( &numbers, "gfx/2d/numbers.cfg" );
}


static float DrawStringLength( const char *string, float ax, float aw, float max_ax, int proportional )
{
	const font_metric_t	*fm;
	//float			aw1;
	float			x_end;
	const byte		*s;
	float			xx;

	if ( !string )
		return 0.0f;

	s = (const byte*)string;

	xx = ax;

	while ( *s != '\0' ) {

		if ( *s == Q_COLOR_ESCAPE && s[1] != '\0' && s[1] != '^' ) {
			//if ( !(flags & DS_SHOW_CODE) ) {
			s += 2;
			continue;
			//}
		}

		//fm = &font->metrics[ *s ];
		fm = &metrics[ *s ];
		if ( proportional ) {
			//aw1 = fm->width * aw;
			ax += fm->space1 * aw;			// add extra space if required by metrics
			x_end = ax + fm->space2 * aw;	// final position
		} else {
			//aw1 = aw;
			x_end = ax + aw;
		}

		if ( x_end > max_ax ) 
			break;

		ax = x_end;
		s++;
	}

	return (ax - xx);
}


void CG_DrawString( float x, float y, const char *string, const vec4_t setColor, float charWidth, float charHeight, int maxChars, int flags ) 
{
	const font_metric_t *fm;
	const float		*tc; // texture coordinates for char
	float			ax, ay, aw, aw1, ah; // absolute positions/dimensions
	float			scale;
	float			x_end, xx;
	vec4_t			color;
	const byte		*s;
	float			xx_add, yy_add;
	float			max_ax;
	int				i;
	qhandle_t		sh;
	int				proportional;

	if ( !string )
		return;

	// RWA: draw with TrueType (Michroma by default, JetBrains Mono ExtraBold when DS_MONO is set)
	{
		const fontInfo_t *ttf = ( flags & DS_MONO ) ? &cgs.media.ttfMono : &cgs.media.ttfMichroma;
		if ( CG_TTFReady( ttf ) ) {
			float pxH = CG_TTFPixelHeight( charWidth, charHeight, ( flags & DS_MONO ) ? qtrue : qfalse );
			float maxW = ( maxChars > 0 ) ? ( charWidth * maxChars ) : 0.0f;
			float dx = x;
			if ( flags & ( DS_CENTER | DS_RIGHT ) ) {
				float w = CG_TTFStringWidth( ttf, string, pxH, qfalse, maxW );
				dx -= ( flags & DS_CENTER ) ? ( w * 0.5f ) : w;
			}
			if ( flags & DS_SHADOW ) {
				vec4_t shColor;
				float ofs = charHeight * 0.09f;
				if ( ofs < 0.75f ) ofs = 0.75f;
				shColor[0] = shColor[1] = shColor[2] = 0.0f;
				shColor[3] = setColor[3] * 0.75f;
				CG_DrawTTFStringInternal( ttf, dx + ofs, y + ofs, charHeight, string, shColor, pxH, qfalse, qtrue, maxW );
			}
			CG_DrawTTFStringInternal( ttf, dx, y, charHeight, string, setColor, pxH, qfalse, ( flags & DS_FORCE_COLOR ) ? qtrue : qfalse, maxW );
			return;
		}
	}

	s = (const byte *)string;

	ax = x * cgs.screenXScale + cgs.screenXBias;
	ay = y * cgs.screenYScale + cgs.screenYBias;

	aw = charWidth * cgs.screenXScale;
	ah = charHeight * cgs.screenYScale;

	if ( maxChars <= 0 ) {
		max_ax = 9999999.0f;
	} else {
		max_ax = ax + aw * maxChars;
	}

	proportional = (flags & DS_PROPORTIONAL);

	if ( flags & ( DS_CENTER | DS_RIGHT ) ) {
		if ( flags & DS_CENTER ) {
			ax -= 0.5f * DrawStringLength( string, ax, aw, max_ax, proportional );
		} else {
			ax -= DrawStringLength( string, ax, aw, max_ax, proportional );
		}
	}

	sh = font->shader[0]; // low-res shader by default

	if ( flags & DS_SHADOW ) { 
		xx = ax;

		// calculate shadow offsets
		scale = charWidth * 0.075f; // charWidth/15
		xx_add = scale * cgs.screenXScale;
		yy_add = scale * cgs.screenYScale;

		color[0] = color[1] = color[2] = 0.0f;
		color[3] = setColor[3] * 0.5f;
		trap_R_SetColor( color );

		while ( *s != '\0' ) {
			if ( *s == Q_COLOR_ESCAPE && s[1] != '\0' && s[1] != '^' ) {
				//if ( !(options & DS_SHOW_CODE) ) {
				s += 2;
				continue;
				//}
			}
			//fm = &font->metrics[ *s ];
			fm = &metrics[ *s ];
			if ( proportional ) {
				tc = fm->tc_prop;
				aw1 = fm->width * aw;
				ax += fm->space1 * aw;			// add extra space if required by metrics
				x_end = ax + fm->space2 * aw;	// final position
			} else {
				tc = fm->tc_mono;
				aw1 = aw;
				x_end = ax + aw;
			}

			if ( x_end > max_ax || ax >= cgs.glconfig.vidWidth )
				break;

			trap_R_DrawStretchPic( ax + xx_add, ay + yy_add, aw1, ah, tc[0], tc[1], tc[2], tc[3], sh );

			ax = x_end;
			s++;
		}

		// recover altered parameters
		s = (const byte*)string;
		ax = xx;
	}

	// select hi-res shader if accepted
	for ( i = 1; i < font->shaderCount; i++ ) {
		if ( ah >= font->shaderThreshold[i] ) {
			sh = font->shader[i];
		}
	}
	
	Vector4Copy( setColor, color );
	trap_R_SetColor( color );
	
	while ( *s != '\0' ) {

		if ( *s == Q_COLOR_ESCAPE && s[1] != '\0' && s[1] != '^' ) {
			if ( !( flags & DS_FORCE_COLOR ) ) {
				VectorCopy( g_color_table[ ColorIndex( s[1] ) ], color );
				trap_R_SetColor( color );
			}
			//if ( !(options & DS_SHOW_CODE) ) {
			s += 2;
			continue;
			//}
		}

		//fm = &font->metrics[ *s ];
		fm = &metrics[ *s ];
		if ( proportional ) {
			tc = fm->tc_prop;
			aw1 = fm->width * aw;
			ax += fm->space1 * aw;			// add extra space if required by metrics
			x_end = ax + fm->space2 * aw;	// final position
		} else {
			tc = fm->tc_mono;
			aw1 = aw;
			x_end = ax + aw;
		}

		if ( x_end > max_ax || ax >= cgs.glconfig.vidWidth )
			break;

		trap_R_DrawStretchPic( ax, ay, aw1, ah, tc[0], tc[1], tc[2], tc[3], sh );

		ax = x_end;
		s++;
	}

	//trap_R_SetColor( NULL );
}

/*
=================
CG_DrawStringWidth

RWA: width of "string" in 640x480 units, as CG_DrawString draws it with
the same charWidth, charHeight and flags (color codes not counted).
=================
*/
float CG_DrawStringWidth( const char *string, float charWidth, float charHeight, int flags ) {	// RWA
	const fontInfo_t *ttf;

	if ( !string ) {
		return 0.0f;
	}
	ttf = ( flags & DS_MONO ) ? &cgs.media.ttfMono : &cgs.media.ttfMichroma;
	if ( CG_TTFReady( ttf ) ) {
		float pxH = CG_TTFPixelHeight( charWidth, charHeight, ( flags & DS_MONO ) ? qtrue : qfalse );
		return CG_TTFStringWidth( ttf, string, pxH, qfalse, 0.0f );	// RWA: already in 640x480 units
	}
	if ( cgs.screenXScale <= 0.0f ) {
		return 0.0f;
	}
	return DrawStringLength( string, 0.0f, charWidth * cgs.screenXScale, 9999999.0f, flags & DS_PROPORTIONAL ) / cgs.screenXScale;
}
#else


static float DrawStringLen( const char *s, float charWidth ) 
{
	int count;
	count = 0;
	while ( *s ) {
		if ( Q_IsColorString( s ) ) {
			s += 2;
		} else {
			count++;
			s++;
		}
	}
	return count * charWidth;
}


void CG_DrawString( float x, float y, const char *s, const vec4_t color, float charWidth, float charHeight, int maxChars, int flags )
{
	if ( !color ) 
	{
		color = g_color_table[ ColorIndex( COLOR_WHITE ) ];
	}

	if ( flags & ( DS_CENTER | DS_RIGHT ) )
	{
		float w;
		w = DrawStringLen( s, charWidth );
		if ( flags & DS_CENTER )
			x -= w * 0.5f;
		else
			x -= w;
	}

	CG_DrawStringExt( x, y, s, color, flags & DS_FORCE_COLOR, flags & DS_SHADOW, charWidth, charHeight, maxChars );
}
#endif


/*
=================
CG_DrawStrlen

Returns character count, skiping color escape codes
=================
*/
int CG_DrawStrlen( const char *str ) {
	const char *s = str;
	int count = 0;

	while ( *s ) {
		if ( Q_IsColorString( s ) ) {
			s += 2;
		} else {
			count++;
			s++;
		}
	}

	return count;
}


/*
=============
CG_TileClearBox

This repeats a 64*64 tile graphic to fill the screen around a sized down
refresh window.
=============
*/
static void CG_TileClearBox( int x, int y, int w, int h, qhandle_t hShader ) {
	float	s1, t1, s2, t2;

	s1 = x/64.0;
	t1 = y/64.0;
	s2 = (x+w)/64.0;
	t2 = (y+h)/64.0;
	trap_R_DrawStretchPic( x, y, w, h, s1, t1, s2, t2, hShader );
}


/*
==============
CG_TileClear

Clear around a sized down screen
==============
*/
void CG_TileClear( void ) {
	int		top, bottom, left, right;
	int		w, h;

	w = cgs.glconfig.vidWidth;
	h = cgs.glconfig.vidHeight;

	if ( cg.refdef.x == 0 && cg.refdef.y == 0 && 
		cg.refdef.width == w && cg.refdef.height == h ) {
		return;		// full screen rendering
	}

	top = cg.refdef.y;
	bottom = top + cg.refdef.height-1;
	left = cg.refdef.x;
	right = left + cg.refdef.width-1;

	// clear above view screen
	CG_TileClearBox( 0, 0, w, top, cgs.media.backTileShader );

	// clear below view screen
	CG_TileClearBox( 0, bottom, w, h - bottom, cgs.media.backTileShader );

	// clear left of view screen
	CG_TileClearBox( 0, top, left, bottom - top + 1, cgs.media.backTileShader );

	// clear right of view screen
	CG_TileClearBox( right, top, w - right, bottom - top + 1, cgs.media.backTileShader );
}


/*
================
CG_FadeColor
================
*/
float *CG_FadeColor( int startMsec, int totalMsec ) {
	static vec4_t		color;
	int			t;

	if ( startMsec == 0 ) {
		return NULL;
	}

	t = cg.time - startMsec;

	if ( t >= totalMsec ) {
		return NULL;
	}

	// fade out
	if ( totalMsec - t < FADE_TIME ) {
		color[3] = ( totalMsec - t ) * 1.0/FADE_TIME;
	} else {
		color[3] = 1.0;
	}
	color[0] = color[1] = color[2] = 1;

	return color;
}


/*
================
CG_FadeColorTime
================
*/
float *CG_FadeColorTime( int startMsec, int totalMsec, int fadeMsec ) {
	static vec4_t		color;
	int			t;

	if ( startMsec == 0 ) {
		return NULL;
	}

	t = cg.time - startMsec;

	if ( t >= totalMsec ) {
		return NULL;
	}

	// fade out
	if ( totalMsec - t < fadeMsec ) {
		color[3] = ( totalMsec - t ) * 1.0f/(float)fadeMsec;
	} else {
		color[3] = 1.0f;
	}
	color[0] = color[1] = color[2] = 1.0f;

	return color;
}


/*
================
CG_TeamColor
================
*/
const float *CG_TeamColor( team_t team ) {
	static vec4_t	red = {1, 0.2f, 0.2f, 1};
	static vec4_t	blue = {0.2f, 0.2f, 1, 1};
	static vec4_t	other = {1, 1, 1, 1};
	static vec4_t	spectator = {0.7f, 0.7f, 0.7f, 1};

	switch ( team ) {
	case TEAM_RED:
		return red;
	case TEAM_BLUE:
		return blue;
	case TEAM_SPECTATOR:
		return spectator;
	default:
		return other;
	}
}



/*
=================
CG_GetColorForHealth
=================
*/
void CG_GetColorForHealth( int health, int armor, vec4_t hcolor ) {
	int		count;
	int		max;

	// calculate the total points of damage that can
	// be sustained at the current health / armor level
	if ( health <= 0 ) {
		VectorClear( hcolor );	// black
		hcolor[3] = 1;
		return;
	}
	count = armor;
	max = health * ARMOR_PROTECTION / ( 1.0 - ARMOR_PROTECTION );
	if ( max < count ) {
		count = max;
	}
	health += count;

	// set the color based on health
	hcolor[0] = 1.0;
	hcolor[3] = 1.0;
	if ( health >= 100 ) {
		hcolor[2] = 1.0;
	} else if ( health < 66 ) {
		hcolor[2] = 0;
	} else {
		hcolor[2] = ( health - 66 ) / 33.0;
	}

	if ( health > 60 ) {
		hcolor[1] = 1.0;
	} else if ( health < 30 ) {
		hcolor[1] = 0;
	} else {
		hcolor[1] = ( health - 30 ) / 30.0;
	}
}


/*
=================
CG_ColorForHealth
=================
*/
void CG_ColorForHealth( vec4_t hcolor ) {

	CG_GetColorForHealth( cg.snap->ps.stats[STAT_HEALTH], 
		cg.snap->ps.stats[STAT_ARMOR], hcolor );
}



// bk001205 - code below duplicated in q3_ui/ui-atoms.c
// bk001205 - FIXME: does this belong in ui_shared.c?
// bk001205 - FIXME: HARD_LINKED flags not visible here
#ifndef Q3_STATIC // bk001205 - q_shared defines not visible here 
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
UI_DrawBannerString
=================
*/
static void UI_DrawBannerString2( int x, int y, const char* str, vec4_t color )
{
	const char* s;
	unsigned char	ch; // bk001204 : array subscript
	float	ax;
	float	ay;
	float	aw;
	float	ah;
	float	frow;
	float	fcol;
	float	fwidth;
	float	fheight;

	// draw the colored text
	trap_R_SetColor( color );
	
	ax = x * cgs.screenXScale + cgs.screenXBias;
	ay = y * cgs.screenYScale + cgs.screenYBias;

	s = str;
	while ( *s )
	{
		ch = *s & 127;
		if ( ch == ' ' ) {
			ax += ((float)PROPB_SPACE_WIDTH + (float)PROPB_GAP_WIDTH)* cgs.screenXScale;
		}
		else if ( ch >= 'A' && ch <= 'Z' ) {
			ch -= 'A';
			fcol = (float)propMapB[ch][0] / 256.0f;	// RWA: normalized UV; atlas is any whole multiple of the id 256 layout (now 2048)
			frow = (float)propMapB[ch][1] / 256.0f;	// RWA: normalized UV; atlas is any whole multiple of the id 256 layout (now 2048)
			fwidth = (float)propMapB[ch][2] / 256.0f;	// RWA: normalized UV; atlas is any whole multiple of the id 256 layout (now 2048)
			fheight = (float)PROPB_HEIGHT / 256.0f;	// RWA: normalized UV; atlas is any whole multiple of the id 256 layout (now 2048)
			aw = (float)propMapB[ch][2] * cgs.screenXScale;
			ah = (float)PROPB_HEIGHT * cgs.screenXScale;
			trap_R_DrawStretchPic( ax, ay, aw, ah, fcol, frow, fcol+fwidth, frow+fheight, cgs.media.charsetPropB );
			ax += (aw + (float)PROPB_GAP_WIDTH * cgs.screenXScale);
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

	if ( style & UI_DROPSHADOW ) {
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

	s = str;
	width = 0;
	while ( *s ) {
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

static void UI_DrawProportionalString2( int x, int y, const char* str, vec4_t color, float sizeScale, qhandle_t charset )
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

	// draw the colored text
	trap_R_SetColor( color );
	
	ax = x * cgs.screenXScale + cgs.screenXBias;
	ay = y * cgs.screenYScale + cgs.screenYBias;

	s = str;
	while ( *s )
	{
		ch = *s & 127;
		if ( ch == ' ' ) {
			aw = (float)PROP_SPACE_WIDTH * cgs.screenXScale * sizeScale;
		} else if ( propMap[ch][2] != -1 ) {
			fcol = (float)propMap[ch][0] / 256.0f;	// RWA: normalized UV; atlas is any whole multiple of the id 256 layout (now 2048)
			frow = (float)propMap[ch][1] / 256.0f;	// RWA: normalized UV; atlas is any whole multiple of the id 256 layout (now 2048)
			fwidth = (float)propMap[ch][2] / 256.0f;	// RWA: normalized UV; atlas is any whole multiple of the id 256 layout (now 2048)
			fheight = (float)PROP_HEIGHT / 256.0f;	// RWA: normalized UV; atlas is any whole multiple of the id 256 layout (now 2048)
			aw = (float)propMap[ch][2] * cgs.screenXScale * sizeScale;
			ah = (float)PROP_HEIGHT * cgs.screenXScale * sizeScale;
			trap_R_DrawStretchPic( ax, ay, aw, ah, fcol, frow, fcol+fwidth, frow+fheight, charset );
		} else {
			aw = 0;
		}

		ax += (aw + (float)PROP_GAP_WIDTH * cgs.screenXScale * sizeScale);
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
		return 0.75;
	}

	return 1.00;
}


/*
=================
UI_DrawProportionalStringScale

RWA: like UI_DrawProportionalString, but uses an explicit size scale instead
of the SMALLFONT / default scale from the style. The loading-screen map title
uses this to shrink (or wrap at a smaller scale) so long names fit the
levelshot without an ellipsis. Style still honours UI_LEFT / UI_CENTER /
UI_RIGHT, UI_DROPSHADOW, UI_INVERSE and UI_PULSE.
=================
*/
void UI_DrawProportionalStringScale( int x, int y, const char* str, int style, vec4_t color, float sizeScale ) {
	vec4_t	drawcolor;
	int		width;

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

	if ( style & UI_DROPSHADOW ) {
		drawcolor[0] = drawcolor[1] = drawcolor[2] = 0;
		drawcolor[3] = color[3];
		UI_DrawProportionalString2( x+2, y+2, str, drawcolor, sizeScale, cgs.media.charsetProp );
	}

	if ( style & UI_INVERSE ) {
		drawcolor[0] = color[0] * 0.8;
		drawcolor[1] = color[1] * 0.8;
		drawcolor[2] = color[2] * 0.8;
		drawcolor[3] = color[3];
		UI_DrawProportionalString2( x, y, str, drawcolor, sizeScale, cgs.media.charsetProp );
		return;
	}

	if ( style & UI_PULSE ) {
		drawcolor[0] = color[0] * 0.8;
		drawcolor[1] = color[1] * 0.8;
		drawcolor[2] = color[2] * 0.8;
		drawcolor[3] = color[3];
		UI_DrawProportionalString2( x, y, str, color, sizeScale, cgs.media.charsetProp );

		drawcolor[0] = color[0];
		drawcolor[1] = color[1];
		drawcolor[2] = color[2];
		drawcolor[3] = 0.5 + 0.5 * sin( ( cg.time % TMOD_075 ) / PULSE_DIVISOR );
		UI_DrawProportionalString2( x, y, str, drawcolor, sizeScale, cgs.media.charsetPropGlow );
		return;
	}

	UI_DrawProportionalString2( x, y, str, color, sizeScale, cgs.media.charsetProp );
}

void UI_DrawProportionalString( int x, int y, const char* str, int style, vec4_t color ) {
	// RWA: shared implementation lives in UI_DrawProportionalStringScale
	UI_DrawProportionalStringScale( x, y, str, style, color, UI_ProportionalSizeScale( style ) );
}

#define RWA_XSCALE	cgs.screenXScale
#define RWA_YSCALE	cgs.screenYScale
#define RWA_XBIAS	cgs.screenXBias
#define RWA_YBIAS	cgs.screenYBias
#define RWA_CHARSET	cgs.media.charsetProp

/*
=================
RWA colored, fitted proportional string (connect / loading screen hostname)

Draws str on ONE line with ^x color codes honored. Starts at 1.0 and
shrinks to the largest scale in [PROP_SMALL_SIZE_SCALE, 1.0] that fits maxw
virtual px; if it still does not fit at the small scale it is cut with "..."
(measured at that scale). Color codes take no room, are never split, and the
ones before the cut are kept; "..." is always drawn in the default color.
^7 returns to the passed default color. The drop shadow stays
black and skips the codes so it lines up with the glyphs.
Only used by the connect screen and the cgame loading screen, which must
look the same.
=================
*/
static int RWA_ColorPropWidth( const char *str ) {
	const char *s = str;
	int width = 0, cw, ch;

	while ( *s ) {
		if ( Q_IsColorString( s ) ) {
			s += 2;
			continue;
		}
		ch = *s & 127;
		cw = ( ch < ' ' ) ? -1 : propMap[ch][2];
		if ( cw != -1 )
			width += cw + PROP_GAP_WIDTH;
		s++;
	}
	if ( width )
		width -= PROP_GAP_WIDTH;
	return width;
}

// cut buf so visible prefix + "..." fits maxw unscaled px; keeps codes, never leaves a dangling '^'
static void RWA_ColorPropEllipsis( char *buf, int size, float maxw ) {
	const char *s = buf;
	int dots = RWA_ColorPropWidth( "..." ) + PROP_GAP_WIDTH;
	int width = 0, cw, ch, cut = 0;

	while ( *s ) {
		if ( Q_IsColorString( s ) ) {
			s += 2;		// a code after the last kept char would only tint "...", so it is not kept
			continue;
		}
		ch = *s & 127;
		cw = ( ch < ' ' ) ? -1 : propMap[ch][2];
		if ( cw != -1 ) {
			if ( width + cw + dots > maxw )
				break;
			width += cw + PROP_GAP_WIDTH;
		}
		s++;
		cut = s - buf;
	}
	// no trailing blanks before "...", and no lone '^' that would eat a dot as a color code
	while ( cut > 0 && ( buf[cut - 1] == ' ' || buf[cut - 1] == Q_COLOR_ESCAPE ) )
		cut--;
	buf[cut] = '\0';
	Q_strcat( buf, size, S_COLOR_WHITE "..." );	// "..." always in the default hostname color (^7 = default here)
}

static void RWA_ColorPropDraw( float x, float y, const char *str, const float *color, qboolean useCodes, float sizeScale ) {
	const char *s = str;
	vec4_t c;
	float ax, ay, aw, ah;
	int ch;

	c[0] = color[0]; c[1] = color[1]; c[2] = color[2]; c[3] = color[3];
	trap_R_SetColor( c );
	ax = x * RWA_XSCALE + RWA_XBIAS;
	ay = y * RWA_YSCALE + RWA_YBIAS;
	ah = (float)PROP_HEIGHT * RWA_XSCALE * sizeScale;

	while ( *s ) {
		if ( Q_IsColorString( s ) ) {
			if ( useCodes ) {
				if ( s[1] == COLOR_WHITE ) {
					c[0] = color[0]; c[1] = color[1]; c[2] = color[2];
				} else {
					const float *tc = g_color_table[ ColorIndex( s[1] ) ];
					c[0] = tc[0]; c[1] = tc[1]; c[2] = tc[2];
				}
				trap_R_SetColor( c );
			}
			s += 2;
			continue;
		}
		ch = *s & 127;
		if ( ch == ' ' ) {
			aw = (float)PROP_SPACE_WIDTH * RWA_XSCALE * sizeScale;
		} else if ( ch >= ' ' && propMap[ch][2] != -1 ) {
			aw = (float)propMap[ch][2] * RWA_XSCALE * sizeScale;
			trap_R_DrawStretchPic( ax, ay, aw, ah,
				(float)propMap[ch][0] / 256.0f, (float)propMap[ch][1] / 256.0f,
				(float)( propMap[ch][0] + propMap[ch][2] ) / 256.0f, (float)( propMap[ch][1] + PROP_HEIGHT ) / 256.0f,
				RWA_CHARSET );
		} else {
			s++;
			continue;
		}
		ax += aw + (float)PROP_GAP_WIDTH * RWA_XSCALE * sizeScale;
		s++;
	}
	trap_R_SetColor( NULL );
}

float UI_DrawRWAHostname( int x, int y, const char *str, float maxw, vec4_t color ) {
	char buf[1024];
	vec4_t shadow;
	float scale;
	int w;

	Q_strncpyz( buf, str, sizeof( buf ) );
	w = RWA_ColorPropWidth( buf );
	if ( w <= 0 )
		return 1.0f;

	if ( w <= maxw ) {
		scale = 1.0f;
	} else {
		scale = (float)( (int)( maxw * 100.0f / w ) ) / 100.0f;	// largest 0.01 step that fits
		if ( scale < PROP_SMALL_SIZE_SCALE ) {
			scale = PROP_SMALL_SIZE_SCALE;
			RWA_ColorPropEllipsis( buf, sizeof( buf ), maxw / scale );
		}
	}

	shadow[0] = shadow[1] = shadow[2] = 0;
	shadow[3] = color[3];
	RWA_ColorPropDraw( x + 2, y + 2, buf, shadow, qfalse, scale );
	RWA_ColorPropDraw( x, y, buf, color, qtrue, scale );
	return scale;
}

#undef RWA_XSCALE
#undef RWA_YSCALE
#undef RWA_XBIAS
#undef RWA_YBIAS
#undef RWA_CHARSET
#endif // Q3STATIC


/*
===============================================================================

RWA: HUD text in the menu font (TODO 25)

The q3_ui proportional font (menu/art/font1_prop, pre-rendered Michroma, see
CREDITS) drawn by the cgame, with the glyph table of id's q3_ui
(ui_atoms.c propMap, GPL). The font has capitals only: lower case letters
draw as capitals. Color codes change the color unless DS_FORCE_COLOR is set;
DS_SHADOW adds a drop shadow; DS_CENTER / DS_RIGHT align on x.

===============================================================================
*/

#define CG_PROP_HEIGHT	27	// RWA: glyph height in the 256-unit table (q3_ui PROP_HEIGHT)
#define CG_PROP_GAP		3	// RWA: q3_ui PROP_GAP_WIDTH
#define CG_PROP_SPACE	8	// RWA: q3_ui PROP_SPACE_WIDTH

static const int cg_propMap[128][3] = {
{0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1},
{0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1},

{0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1},
{0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1},

{0, 0, CG_PROP_SPACE},		// SPACE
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

float CG_PropStringWidth( const char *str, float height ) {
	float	scale = height / CG_PROP_HEIGHT;
	float	width = 0;
	int		ch, chars = 0;

	// RWA: measure TrueType Michroma width
	if ( CG_TTFReady( &cgs.media.ttfMichroma ) ) {
		return CG_TTFStringWidth( &cgs.media.ttfMichroma, str, height * ( 28.0f / 27.0f ), qtrue, 0.0f );
	}

	while ( str && *str ) {
		if ( Q_IsColorString( str ) ) {
			str += 2;
			continue;
		}
		ch = *str & 127;
		if ( cg_propMap[ ch ][ 2 ] != -1 ) {
			width += ( cg_propMap[ ch ][ 2 ] + CG_PROP_GAP ) * scale;
			chars++;
		}
		str++;
	}
	if ( chars ) {
		width -= CG_PROP_GAP * scale;
	}
	return width;
}

static void CG_DrawPropString2( float x, float y, const char *str, const float *color, float height, qboolean forceColor ) {
	float	scale = height / CG_PROP_HEIGHT;
	float	ax, aw, px, py, pw, ph, fcol, frow;
	vec4_t	c;
	int		ch;

	// RWA: draw HUD proportional text with TrueType Michroma (uppercase)
	if ( CG_TTFReady( &cgs.media.ttfMichroma ) ) {
		CG_DrawTTFStringInternal( &cgs.media.ttfMichroma, x, y, height, str, color, height * ( 28.0f / 27.0f ), qtrue, forceColor, 0.0f );
		return;
	}

	Vector4Copy( color, c );
	trap_R_SetColor( c );
	ax = x;
	while ( str && *str ) {
		if ( Q_IsColorString( str ) ) {
			if ( !forceColor ) {
				VectorCopy( g_color_table[ ColorIndex( str[1] ) ], c );
				c[3] = color[3];
				trap_R_SetColor( c );
			}
			str += 2;
			continue;
		}
		ch = *str & 127;
		aw = 0;
		if ( ch == ' ' ) {
			aw = CG_PROP_SPACE * scale;
		} else if ( cg_propMap[ ch ][ 2 ] != -1 ) {
			fcol = cg_propMap[ ch ][ 0 ] / 256.0f;
			frow = cg_propMap[ ch ][ 1 ] / 256.0f;
			aw = cg_propMap[ ch ][ 2 ] * scale;
			px = ax; py = y; pw = aw; ph = height;
			CG_AdjustFrom640( &px, &py, &pw, &ph );
			trap_R_DrawStretchPic( px, py, pw, ph, fcol, frow,
				fcol + cg_propMap[ ch ][ 2 ] / 256.0f, frow + CG_PROP_HEIGHT / 256.0f, cgs.media.propFontShader );
		}
		if ( aw > 0 ) {
			ax += aw + CG_PROP_GAP * scale;
		}
		str++;
	}
	trap_R_SetColor( NULL );
}

void CG_DrawPropString( float x, float y, const char *str, const float *color, float height, int flags ) {
	float w;

	w = CG_PropStringWidth( str, height );
	if ( flags & DS_CENTER ) {
		x -= w * 0.5f;
	} else if ( flags & DS_RIGHT ) {
		x -= w;
	}
	if ( flags & DS_SHADOW ) {
		vec4_t	shadow;
		float	ofs = height / 14.0f;

		if ( ofs < 1.0f ) {
			ofs = 1.0f;
		}
		shadow[0] = shadow[1] = shadow[2] = 0.0f;
		shadow[3] = color[3] * 0.85f;
		CG_DrawPropString2( x + ofs, y + ofs, str, shadow, height, qtrue );
	}
	CG_DrawPropString2( x, y, str, color, height, ( flags & DS_FORCE_COLOR ) ? qtrue : qfalse );
}


/*
================
CG_WorldToScreen

RWA: a world point on the 640x480 virtual screen (cgs.screenXmin ..
cgs.screenXmax wide); qfalse when it is behind the view. For HUD markers.
================
*/
qboolean CG_WorldToScreen( const vec3_t point, float *x, float *y ) {
	vec3_t	trans;
	float	z, xc, yc, px, py;

	VectorSubtract( point, cg.refdef.vieworg, trans );
	z = DotProduct( trans, cg.refdef.viewaxis[0] );
	if ( z <= 1.0f ) {
		return qfalse;
	}
	xc = cg.refdef.x + cg.refdef.width * 0.5f;
	yc = cg.refdef.y + cg.refdef.height * 0.5f;
	px = xc - DotProduct( trans, cg.refdef.viewaxis[1] ) / z * ( cg.refdef.width * 0.5f ) / tan( DEG2RAD( cg.refdef.fov_x * 0.5f ) );
	py = yc - DotProduct( trans, cg.refdef.viewaxis[2] ) / z * ( cg.refdef.height * 0.5f ) / tan( DEG2RAD( cg.refdef.fov_y * 0.5f ) );
	*x = ( px - cgs.screenXBias ) / cgs.screenXScale;
	*y = ( py - cgs.screenYBias ) / cgs.screenYScale;
	return qtrue;
}
