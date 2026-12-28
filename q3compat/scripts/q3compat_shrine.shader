// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: shrine
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

// RWA: match id shader functions.
textures/shrine/ceil1_6
{
	q3map_surfacelight 5000
}

// RWA: match id shader functions.
textures/shrine/core1_1
{
	q3map_surfacelight 1000
}

// RWA: match id shader functions.
textures/shrine/reflt3_10
{
	q3map_surfacelight 6000
}

// RWA: match id shader functions.
textures/shrine/reflt3_5
{
	q3map_surfacelight 3000
}

// RWA: match id shader functions.
textures/shrine/reflt3_9
{
	q3map_surfacelight 6000
}

// RWA: match id shader functions.
textures/shrine/rlight1_2
{
	q3map_surfacelight 150
}

textures/shrine/stained15d
{
	qer_editorimage textures/shrine/stained15d.blend.tga
	surfaceparm trans
	{
		map textures/shrine/stained15d.blend.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
	}
}
