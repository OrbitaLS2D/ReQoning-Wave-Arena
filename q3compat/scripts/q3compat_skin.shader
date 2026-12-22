// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: skin
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/skin/chapthroat2
{
	qer_editorimage textures/skin/chapthroat2.jpg
	surfaceparm nonsolid
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/skin/chapthroat2.jpg
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/skin/nibbles
{
	qer_editorimage textures/skin/nibbles.tga
	deformVertexes wave 10 sin 4 3 0 0.3
	{
		rgbGen identity
		map $lightmap
	}
	{
		map textures/skin/nibbles.tga
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		rgbGen identity
		alphaGen lightingSpecular
	}
}

textures/skin/pjwal2f
{
	qer_editorimage textures/skin/pjwal2f.jpg
	tessSize 128
	deformVertexes wave 100 sin 0 2 0 .3
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/skin/pjwal2f.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/skin/proto_skin
{
	qer_editorimage textures/skin/proto_skin.jpg
	tessSize 256
	deformVertexes wave 100 sin 2 2 0 0.3
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/skin/proto_skin.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/skin/proto_skin2
{
	qer_editorimage textures/skin/proto_skin2.tga
	tessSize 128
	deformVertexes bulge 3 10 1
	deformVertexes normal .1 .1
	{
		map textures/liquids/proto_gruel3.jpg
		tcMod turb 0 .2 0 .1
		tcMod scale 2 2
		rgbGen identity
	}
	{
		map textures/skin/proto_skin2.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/skin/proto_skin2b
{
	qer_editorimage textures/skin/proto_skin2b.tga
	{
		map textures/liquids/proto_gruel3.jpg
		tcMod turb 0 .2 0 .1
		tcMod scale 2 2
		rgbGen identity
	}
	{
		map textures/skin/proto_skin2b.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/skin/skin1_trans
{
	qer_editorimage textures/skin/skin1.jpg
	surfaceparm nonsolid
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/skin/skin1.jpg
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/skin/skin1move
{
	qer_editorimage textures/skin/skin1move.jpg
	tessSize 128
	deformVertexes wave 100 sin 3 2 0 0.3
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/skin/skin1move.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/skin/skin4_side
{
	qer_editorimage textures/skin/skin4_side.jpg
	surfaceparm nomarks
	tessSize 128
	deformVertexes bulge 3 10 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/skin/skin4_side.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/skin/skin5_trans
{
	qer_editorimage textures/skin/skin5.jpg
	surfaceparm nonsolid
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/skin/skin5.jpg
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/skin/skin6_trans
{
	qer_editorimage textures/skin/skin6.jpg
	surfaceparm nonsolid
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/skin/skin6.jpg
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/skin/snake
{
	qer_editorimage textures/skin/snake.jpg
	tessSize 128
	deformVertexes wave 100 sin 0 2 0 .3
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/skin/snake.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/skin/soylent
{
	qer_editorimage textures/skin/soylent.jpg
	tessSize 64
	deformVertexes wave 100 sin 4 3 0 0.3
	{
		rgbGen identity
		map $lightmap
	}
	{
		map textures/skin/soylent.jpg
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		rgbGen identity
		alphaGen lightingSpecular
	}
}

textures/skin/spikemove
{
	qer_editorimage textures/skin/spikemove.jpg
	tessSize 128
	deformVertexes wave 100 sin 0 .5 0 0.1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/skin/spikemove.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/skin/surface8_trans
{
	qer_editorimage textures/skin/surface8.jpg
	surfaceparm nonsolid
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/skin/surface8.jpg
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/skin/teeth
{
	qer_editorimage textures/skin/teeth.jpg
	{
		map textures/skin/teeth.jpg
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
	{
		map textures/sfx/specular4.jpg
		blendFunc GL_ONE GL_ONE
		tcGen environment
		rgbGen identity
	}
}

textures/skin/tongue_trans
{
	qer_editorimage textures/skin/tongue.jpg
	surfaceparm nomarks
	surfaceparm nonsolid
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/skin/tongue.jpg
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}
