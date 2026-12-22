// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: terrain
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/terrain/mpterra1_0
{
	qer_editorimage textures/stone/pjrock9c.jpg
	surfaceparm nolightmap
	q3map_novertexshadows
	q3map_forcesunlight
	{
		map textures/stone/pjrock9c.jpg
		rgbGen vertex
		tcMod scale 0.125 0.125
	}
	{
		map textures/skies2/clouds2.jpg
		blendFunc filter
		tcMod scale 0.01 0.01
		tcMod scroll -0.1 0.1
	}
}

textures/terrain/mpterra1_0to1
{
	qer_editorimage textures/stone/pjrock9c.jpg
	surfaceparm nolightmap
	q3map_novertexshadows
	q3map_forcesunlight
	{
		map textures/stone/pjrock9c.jpg
		rgbGen vertex
		alphaGen vertex
		tcMod scale 0.125 0.125
	}
	{
		map textures/stone/pjrock12c.jpg
		tcMod scale 0.125 0.125
		rgbGen vertex
		alphaGen vertex
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
	}
	{
		map textures/skies2/clouds2.jpg
		blendFunc filter
		tcMod scale 0.01 0.01
		tcMod scroll -0.1 0.1
	}
}

textures/terrain/mpterra1_0to2
{
	qer_editorimage textures/stone/pjrock9c.jpg
	surfaceparm nolightmap
	q3map_novertexshadows
	q3map_forcesunlight
	{
		map textures/stone/pjrock9c.jpg
		rgbGen vertex
		alphaGen vertex
		tcMod scale 0.125 0.125
	}
	{
		map textures/stone/pjrock10c.jpg
		tcMod scale 0.05 0.05
		rgbGen vertex
		alphaGen vertex
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
	}
	{
		map textures/skies2/clouds2.jpg
		blendFunc filter
		tcMod scale 0.01 0.01
		tcMod scroll -0.1 0.1
	}
}

textures/terrain/mpterra1_1
{
	qer_editorimage textures/stone/pjrock12c.jpg
	surfaceparm nolightmap
	q3map_novertexshadows
	q3map_forcesunlight
	{
		map textures/stone/pjrock12c.jpg
		rgbGen vertex
		tcMod scale 0.125 0.125
	}
	{
		map textures/skies2/clouds2.jpg
		blendFunc filter
		tcMod scale 0.01 0.01
		tcMod scroll -0.1 0.1
	}
}

textures/terrain/mpterra1_1to2
{
	qer_editorimage textures/stone/pjrock12c.jpg
	surfaceparm nolightmap
	q3map_novertexshadows
	q3map_forcesunlight
	{
		map textures/stone/pjrock12c.jpg
		rgbGen vertex
		alphaGen vertex
		tcMod scale 0.125 0.125
	}
	{
		map textures/stone/pjrock10c.jpg
		tcMod scale 0.05 0.05
		rgbGen vertex
		alphaGen vertex
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
	}
	{
		map textures/skies2/clouds2.jpg
		blendFunc filter
		tcMod scale 0.01 0.01
		tcMod scroll -0.1 0.1
	}
}

textures/terrain/mpterra1_2
{
	qer_editorimage textures/stone/pjrock10c.jpg
	surfaceparm nolightmap
	q3map_novertexshadows
	q3map_forcesunlight
	{
		map textures/stone/pjrock10c.jpg
		tcMod scale 0.05 0.05
		rgbGen vertex
	}
	{
		map textures/skies2/clouds2.jpg
		blendFunc filter
		tcMod scale 0.01 0.01
		tcMod scroll -0.1 0.1
	}
}

textures/terrain/mpterra2_0
{
	qer_editorimage textures/stone/pjrock9b_2.jpg
	surfaceparm nolightmap
	q3map_novertexshadows
	q3map_forcesunlight
	{
		map textures/stone/pjrock9b_2.jpg
		rgbGen vertex
		tcMod scale 0.125 0.125
	}
	{
		map textures/skies2/clouds.jpg
		blendFunc filter
		detail
		tcMod scale 0.01 0.01
		tcMod scroll -0.05 0.05
		tcMod transform 1 0 1 1 1 1
	}
}

textures/terrain/mpterra2_0to1
{
	qer_editorimage textures/stone/pjrock9b_2.jpg
	surfaceparm nolightmap
	q3map_novertexshadows
	q3map_forcesunlight
	{
		map textures/stone/pjrock9b_2.jpg
		rgbGen vertex
		alphaGen vertex
		tcMod scale 0.125 0.125
	}
	{
		map textures/stone/pjrock12b_2.jpg
		tcMod scale 0.1 0.1
		rgbGen vertex
		alphaGen vertex
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
	}
	{
		map textures/skies2/clouds.jpg
		blendFunc filter
		detail
		tcMod scale 0.01 0.01
		tcMod scroll -0.05 0.05
		tcMod transform 1 0 1 1 1 1
	}
}

textures/terrain/mpterra2_0to2
{
	qer_editorimage textures/stone/pjrock9b_2.jpg
	surfaceparm nolightmap
	q3map_novertexshadows
	q3map_forcesunlight
	{
		map textures/stone/pjrock9b_2.jpg
		rgbGen vertex
		alphaGen vertex
		tcMod scale 0.125 0.125
	}
	{
		map textures/stone/pjrock10b_2.jpg
		rgbGen vertex
		alphaGen vertex
		tcMod scale 0.05 0.05
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
	}
	{
		map textures/skies2/clouds.jpg
		blendFunc filter
		detail
		tcMod scale 0.01 0.01
		tcMod scroll -0.05 0.05
		tcMod transform 1 0 1 1 1 1
	}
}

textures/terrain/mpterra2_1
{
	qer_editorimage textures/stone/pjrock12b_2.jpg
	surfaceparm nolightmap
	q3map_novertexshadows
	q3map_forcesunlight
	{
		map textures/stone/pjrock12b_2.jpg
		rgbGen vertex
		tcMod scale 0.1 0.1
	}
	{
		map textures/skies2/clouds.jpg
		blendFunc filter
		detail
		tcMod scale 0.01 0.01
		tcMod scroll -0.05 0.05
		tcMod transform 1 0 1 1 1 1
	}
}

textures/terrain/mpterra2_1to2
{
	qer_editorimage textures/stone/pjrock12b_2.jpg
	surfaceparm nolightmap
	q3map_novertexshadows
	q3map_forcesunlight
	{
		map textures/stone/pjrock12b_2.jpg
		rgbGen vertex
		alphaGen vertex
		tcMod scale 0.1 0.1
	}
	{
		map textures/stone/pjrock10b_2.jpg
		tcMod scale 0.05 0.05
		rgbGen vertex
		alphaGen vertex
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
	}
	{
		map textures/skies2/clouds.jpg
		blendFunc filter
		detail
		tcMod scale 0.01 0.01
		tcMod scroll -0.05 0.05
		tcMod transform 1 0 1 1 1 1
	}
}

textures/terrain/mpterra2_2
{
	qer_editorimage textures/stone/pjrock10b_2.jpg
	surfaceparm nolightmap
	q3map_novertexshadows
	q3map_forcesunlight
	{
		map textures/stone/pjrock10b_2.jpg
		tcMod scale 0.05 0.05
		rgbGen vertex
	}
	{
		map textures/skies2/clouds.jpg
		blendFunc filter
		detail
		tcMod scale 0.01 0.01
		tcMod scroll -0.05 0.05
		tcMod transform 1 0 1 1 1 1
	}
}

textures/terrain/vxmpterra1
{
	qer_editorimage textures/stone/pjrock12c.jpg
	surfaceparm nolightmap
	q3map_novertexshadows
	q3map_forcesunlight
	{
		map textures/stone/pjrock12c.jpg
		rgbGen vertex
		tcMod scale 0.125 0.125
	}
}

textures/terrain/vxmpterra2
{
	qer_editorimage textures/stone/pjrock10b_2.jpg
	surfaceparm nolightmap
	q3map_novertexshadows
	q3map_forcesunlight
	{
		map textures/stone/pjrock10b_2.jpg
		rgbGen vertex
		tcMod scale 0.125 0.125
	}
}

textures/terrain/vxmpterra3
{
	qer_editorimage textures/proto2/px02.jpg
	surfaceparm nolightmap
	surfaceparm dust
	{
		map textures/proto2/px02.jpg
		tcMod scale .1 .1
		rgbGen vertex
	}
}
