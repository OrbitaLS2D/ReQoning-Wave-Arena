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

// RWA: self-contained 24-bit RGB PNG writer used by "screenshotPNG" and by
// "screenshot" when r_screenshotFormat is 2. The engine has no zlib (PNG
// loading uses puff.c for inflate only), so this file carries its own small
// deflate encoder (LZ77 + fixed Huffman codes), CRC-32 and Adler-32.
// No new dependencies; shared by the OpenGL and Vulkan renderers.

#include "../qcommon/q_shared.h"
#include "../renderercommon/tr_public.h"

#define PNGW_WSIZE		32768			// deflate window
#define PNGW_WMASK		(PNGW_WSIZE - 1)
#define PNGW_HBITS		15
#define PNGW_HSIZE		(1 << PNGW_HBITS)
#define PNGW_MIN_MATCH	3
#define PNGW_MAX_MATCH	258
#define PNGW_MAX_CHAIN	24				// hash chain search depth
#define PNGW_NICE_MATCH	128				// stop searching at this length

typedef struct {
	byte		*out;
	size_t		pos;
	size_t		size;
	unsigned	bitbuf;
	int			bitcnt;
} pngBits_t;

static const unsigned short pngw_lenBase[29] = {
	3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31,
	35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258 };
static const byte pngw_lenExtra[29] = {
	0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2,
	3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0 };
static const unsigned short pngw_distBase[30] = {
	1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193,
	257, 385, 513, 769, 1025, 1537, 2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577 };
static const byte pngw_distExtra[30] = {
	0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6,
	7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13 };

static unsigned pngw_crcTable[256];
static qboolean pngw_crcReady = qfalse;


static void PNGW_InitCRC( void ) {
	unsigned c;
	int n, k;

	for ( n = 0; n < 256; n++ ) {
		c = (unsigned)n;
		for ( k = 0; k < 8; k++ ) {
			c = ( c & 1 ) ? ( 0xEDB88320U ^ ( c >> 1 ) ) : ( c >> 1 );
		}
		pngw_crcTable[n] = c;
	}
	pngw_crcReady = qtrue;
}


static unsigned PNGW_CRC( const byte *data, size_t len ) {
	unsigned c = 0xFFFFFFFFU;
	size_t i;

	for ( i = 0; i < len; i++ ) {
		c = pngw_crcTable[( c ^ data[i] ) & 0xFF] ^ ( c >> 8 );
	}
	return c ^ 0xFFFFFFFFU;
}


static unsigned PNGW_Adler32( const byte *data, size_t len ) {
	unsigned a = 1, b = 0;
	size_t i, n;

	while ( len > 0 ) {
		n = len < 5552 ? len : 5552; // keeps sums below 2^32 before modulo
		for ( i = 0; i < n; i++ ) {
			a += data[i];
			b += a;
		}
		a %= 65521U;
		b %= 65521U;
		data += n;
		len -= n;
	}
	return ( b << 16 ) | a;
}


static void PNGW_Put32( byte *p, unsigned v ) {
	p[0] = (byte)( v >> 24 );
	p[1] = (byte)( v >> 16 );
	p[2] = (byte)( v >> 8 );
	p[3] = (byte)v;
}


// writes bits LSB first, as deflate requires
static void PNGW_PutBits( pngBits_t *bs, unsigned value, int count ) {
	bs->bitbuf |= value << bs->bitcnt;
	bs->bitcnt += count;
	while ( bs->bitcnt >= 8 ) {
		if ( bs->pos < bs->size ) {
			bs->out[bs->pos] = (byte)( bs->bitbuf & 0xFF );
		}
		bs->pos++;
		bs->bitbuf >>= 8;
		bs->bitcnt -= 8;
	}
}


// Huffman codes are stored MSB first, so reverse them
static void PNGW_PutCode( pngBits_t *bs, unsigned code, int len ) {
	unsigned rev = 0;
	int i;

	for ( i = 0; i < len; i++ ) {
		rev = ( rev << 1 ) | ( ( code >> i ) & 1 );
	}
	PNGW_PutBits( bs, rev, len );
}


// fixed Huffman literal/length alphabet (RFC 1951 3.2.6)
static void PNGW_PutLitLen( pngBits_t *bs, int sym ) {
	if ( sym < 144 ) {
		PNGW_PutCode( bs, 0x30 + sym, 8 );
	} else if ( sym < 256 ) {
		PNGW_PutCode( bs, 0x190 + ( sym - 144 ), 9 );
	} else if ( sym < 280 ) {
		PNGW_PutCode( bs, sym - 256, 7 );
	} else {
		PNGW_PutCode( bs, 0xC0 + ( sym - 280 ), 8 );
	}
}


static void PNGW_PutMatch( pngBits_t *bs, int len, int dist ) {
	int i;

	for ( i = 28; i > 0 && pngw_lenBase[i] > len; i-- )
		;
	PNGW_PutLitLen( bs, 257 + i );
	if ( pngw_lenExtra[i] ) {
		PNGW_PutBits( bs, (unsigned)( len - pngw_lenBase[i] ), pngw_lenExtra[i] );
	}

	for ( i = 29; i > 0 && pngw_distBase[i] > dist; i-- )
		;
	PNGW_PutCode( bs, (unsigned)i, 5 );
	if ( pngw_distExtra[i] ) {
		PNGW_PutBits( bs, (unsigned)( dist - pngw_distBase[i] ), pngw_distExtra[i] );
	}
}


static unsigned PNGW_Hash( const byte *p ) {
	return ( ( (unsigned)p[0] << 10 ) ^ ( (unsigned)p[1] << 5 ) ^ p[2] ) & ( PNGW_HSIZE - 1 );
}


// single final fixed-Huffman deflate block with greedy LZ77 matching
static void PNGW_Deflate( pngBits_t *bs, const byte *data, size_t len, int *head, int *prev ) {
	size_t i, j;
	int k, cand, chain, bestLen, bestDist, maxLen, l;
	unsigned h;

	for ( k = 0; k < PNGW_HSIZE; k++ ) {
		head[k] = -1;
	}

	PNGW_PutBits( bs, 1, 1 );	// BFINAL
	PNGW_PutBits( bs, 1, 2 );	// BTYPE = 01, fixed Huffman

	i = 0;
	while ( i < len ) {
		bestLen = 0;
		bestDist = 0;

		if ( i + PNGW_MIN_MATCH <= len ) {
			maxLen = (int)( ( len - i ) < PNGW_MAX_MATCH ? ( len - i ) : PNGW_MAX_MATCH );
			h = PNGW_Hash( data + i );
			cand = head[h];
			chain = PNGW_MAX_CHAIN;
			while ( cand >= 0 && chain-- > 0 && i - (size_t)cand <= PNGW_WSIZE ) {
				if ( data[cand + bestLen] == data[i + bestLen] ) {
					for ( l = 0; l < maxLen && data[cand + l] == data[i + l]; l++ )
						;
					if ( l > bestLen ) {
						bestLen = l;
						bestDist = (int)( i - (size_t)cand );
						if ( l >= PNGW_NICE_MATCH || l >= maxLen ) {
							break;
						}
					}
				}
				cand = prev[cand & PNGW_WMASK];
			}
			prev[i & PNGW_WMASK] = head[h];
			head[h] = (int)i;
		}

		if ( bestLen >= PNGW_MIN_MATCH ) {
			PNGW_PutMatch( bs, bestLen, bestDist );
			// insert the skipped positions so later matches can find them
			for ( j = i + 1; j < i + (size_t)bestLen && j + PNGW_MIN_MATCH <= len; j++ ) {
				h = PNGW_Hash( data + j );
				prev[j & PNGW_WMASK] = head[h];
				head[h] = (int)j;
			}
			i += (size_t)bestLen;
		} else {
			PNGW_PutLitLen( bs, data[i] );
			i++;
		}
	}

	PNGW_PutLitLen( bs, 256 );	// end of block
	if ( bs->bitcnt > 0 ) {
		PNGW_PutBits( bs, 0, 8 - bs->bitcnt );
	}
}


static int PNGW_Paeth( int a, int b, int c ) {
	int p = a + b - c;
	int pa = abs( p - a );
	int pb = abs( p - b );
	int pc = abs( p - c );

	if ( pa <= pb && pa <= pc )
		return a;
	if ( pb <= pc )
		return b;
	return c;
}


static int PNGW_FilterByte( int type, const byte *row, const byte *up, int x ) {
	int a = ( x >= 3 ) ? row[x - 3] : 0;
	int b = up ? up[x] : 0;
	int c = ( up && x >= 3 ) ? up[x - 3] : 0;

	switch ( type ) {
	case 1: return ( row[x] - a ) & 0xFF;
	case 2: return ( row[x] - b ) & 0xFF;
	case 3: return ( row[x] - ( ( a + b ) >> 1 ) ) & 0xFF;
	case 4: return ( row[x] - PNGW_Paeth( a, b, c ) ) & 0xFF;
	default: return row[x];
	}
}


/*
==================
RE_SavePNG

RWA: Writes a 24-bit RGB PNG. The pixel buffer is in OpenGL read order
(bottom row first) with padlen bytes of padding after each row, exactly as
handed to CL_SaveJPG, so rows are flipped here to give a top-down PNG.
Returns qfalse if the image could not be written.
==================
*/
qboolean RE_SavePNG( const char *fileName, int width, int height, const byte *pixels, int padlen ) {
	byte *filtered, *png;
	int *head, *prev;
	const byte *row, *up;
	size_t stride, pitch, rawSize, maxZ, pngSize, zlen;
	pngBits_t bs;
	byte *p;
	int y, x, t, bestType;
	unsigned sum, bestSum;

	if ( width <= 0 || height <= 0 || !pixels ) {
		return qfalse;
	}

	stride = (size_t)width * 3;
	pitch = stride + (size_t)padlen;
	rawSize = ( stride + 1 ) * (size_t)height;
	if ( rawSize > 0x30000000U ) {
		ri.Printf( PRINT_WARNING, "RE_SavePNG: image too large (%ix%i)\n", width, height );
		return qfalse;
	}

	if ( !pngw_crcReady ) {
		PNGW_InitCRC();
	}

	// worst case for fixed Huffman is 9 bits per literal
	maxZ = 2 + rawSize + rawSize / 8 + 64 + 4;
	pngSize = 8 + 25 + 12 + maxZ + 12;

	filtered = ri.Malloc( rawSize );
	png = ri.Malloc( pngSize );
	head = ri.Malloc( PNGW_HSIZE * sizeof( int ) );
	prev = ri.Malloc( PNGW_WSIZE * sizeof( int ) );

	// filter rows top-down; source rows are bottom-up
	p = filtered;
	for ( y = 0; y < height; y++ ) {
		row = pixels + (size_t)( height - 1 - y ) * pitch;
		up = ( y > 0 ) ? pixels + (size_t)( height - y ) * pitch : NULL;

		// pick the filter with the lowest sum of absolute signed values
		bestType = 0;
		bestSum = 0xFFFFFFFFU;
		for ( t = 0; t < 5; t++ ) {
			sum = 0;
			for ( x = 0; x < (int)stride; x++ ) {
				int v = PNGW_FilterByte( t, row, up, x );
				sum += (unsigned)( v < 128 ? v : 256 - v );
			}
			if ( sum < bestSum ) {
				bestSum = sum;
				bestType = t;
			}
		}

		*p++ = (byte)bestType;
		for ( x = 0; x < (int)stride; x++ ) {
			*p++ = (byte)PNGW_FilterByte( bestType, row, up, x );
		}
	}

	// signature
	p = png;
	p[0] = 0x89; p[1] = 'P'; p[2] = 'N'; p[3] = 'G';
	p[4] = 0x0D; p[5] = 0x0A; p[6] = 0x1A; p[7] = 0x0A;
	p += 8;

	// IHDR
	PNGW_Put32( p, 13 );
	Com_Memcpy( p + 4, "IHDR", 4 );
	PNGW_Put32( p + 8, (unsigned)width );
	PNGW_Put32( p + 12, (unsigned)height );
	p[16] = 8;	// bit depth
	p[17] = 2;	// color type: truecolor RGB
	p[18] = 0;	// compression: deflate
	p[19] = 0;	// filter method: adaptive
	p[20] = 0;	// interlace: none
	PNGW_Put32( p + 21, PNGW_CRC( p + 4, 17 ) );
	p += 25;

	// IDAT: zlib stream
	bs.out = p + 8;
	bs.size = maxZ;
	bs.pos = 0;
	bs.bitbuf = 0;
	bs.bitcnt = 0;
	bs.out[bs.pos++] = 0x78;	// CMF: deflate, 32K window
	bs.out[bs.pos++] = 0x01;	// FLG: check bits, fastest level
	PNGW_Deflate( &bs, filtered, rawSize, head, prev );
	if ( bs.pos + 4 > bs.size ) {
		// can't happen with the worst-case sizing above, but be safe
		ri.Printf( PRINT_WARNING, "RE_SavePNG: compression buffer overflow\n" );
		ri.Free( prev );
		ri.Free( head );
		ri.Free( png );
		ri.Free( filtered );
		return qfalse;
	}
	PNGW_Put32( bs.out + bs.pos, PNGW_Adler32( filtered, rawSize ) );
	bs.pos += 4;
	zlen = bs.pos;

	PNGW_Put32( p, (unsigned)zlen );
	Com_Memcpy( p + 4, "IDAT", 4 );
	PNGW_Put32( p + 8 + zlen, PNGW_CRC( p + 4, zlen + 4 ) );
	p += 12 + zlen;

	// IEND
	PNGW_Put32( p, 0 );
	Com_Memcpy( p + 4, "IEND", 4 );
	PNGW_Put32( p + 8, PNGW_CRC( p + 4, 4 ) );
	p += 12;

	ri.FS_WriteFile( fileName, png, (int)( p - png ) );

	ri.Free( prev );
	ri.Free( head );
	ri.Free( png );
	ri.Free( filtered );

	return qtrue;
}
