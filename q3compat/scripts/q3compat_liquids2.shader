// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: liquids2
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/liquids2/calm_poollight2nt
{
	qer_editorimage textures/liquids/pool3d_4b.jpg
	q3map_globaltexture
	qer_trans .75
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm water
	surfaceparm nolightmap
	q3map_surfacelight 50
	cull disable
	{
		map textures/liquids/pool3d_5c2.jpg
		blendFunc GL_dst_color GL_zero
		rgbGen identity
		tcMod scale .5 .5
		tcMod transform 1.5 0 1.5 1 1 2
		tcMod scroll -.05 .001
	}
	{
		map textures/liquids/pool3d_6c2.jpg
		blendFunc GL_dst_color GL_zero
		rgbGen identity
		tcMod scale .5 .5
		tcMod transform 0 1.5 1 1.5 2 1
		tcMod scroll .025 -.001
	}
	{
		map textures/liquids/pool3d_3c2.jpg
		blendFunc GL_dst_color GL_zero
		rgbGen identity
		tcMod scale .25 .5
		tcMod scroll .001 .025
	}
	{
		map textures/liquids/pool3d_4b2.jpg
		blendFunc add
		tcMod scale .125 .125
		rgbGen identity
	}
}

textures/liquids2/clear_ripple1v
{
	qer_editorimage textures/liquids/pool3d_3.jpg
	qer_trans .5
	q3map_globaltexture
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm water
	cull disable
	deformVertexes wave 64 sin .5 .5 0 .5
	{
		map textures/liquids/pool3d_5.jpg
		blendFunc GL_dst_color GL_one
		rgbGen identity
		tcMod scale .5 .5
		tcMod transform 1.5 0 1.5 1 1 2
		tcMod scroll -.05 .001
	}
	{
		map textures/liquids/pool3d_6.jpg
		blendFunc GL_dst_color GL_one
		rgbGen identity
		tcMod scale .5 .5
		tcMod transform 0 1.5 1 1.5 2 1
		tcMod scroll .025 -.001
	}
	{
		map textures/liquids/pool3d_3.jpg
		blendFunc GL_dst_color GL_one
		rgbGen vertex
		tcMod scale .25 .5
		tcMod scroll .001 .025
	}
}

textures/liquids2/pjslime
{
	qer_editorimage textures/liquids2/pjslime.tga
	q3map_lightimage textures/proto2/concrete_blue.tga
	q3map_globaltexture
	qer_trans .5
	surfaceparm noimpact
	surfaceparm lava
	surfaceparm trans
	q3map_surfacelight 500
	tessSize 64
	deformVertexes wave 100 sin 1 2 0 .5
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/liquids2/pjslime.tga
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		rgbGen identity
		alphaGen lightingSpecular
		tcMod turb 0 .2 .5 .05
		tcMod scroll .01 .01
	}
	{
		map textures/liquids2/pjslime2.jpg
		blendFunc add
		rgbGen wave inversesawtooth 0 1 0 4
		tcMod turb 0 .2 .5 .05
		tcMod scroll .01 .01
	}
}

textures/liquids2/slime3
{
	qer_editorimage textures/liquids/slime7e.jpg
	q3map_lightimage textures/liquids/slime7e4.jpg
	q3map_globaltexture
	qer_trans .5
	surfaceparm noimpact
	surfaceparm lava
	surfaceparm trans
	q3map_surfacelight 500
	tessSize 64
	deformVertexes wave 100 sin 1 2 0 .5
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/liquids/slime7e.jpg
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		rgbGen identity
		alphaGen lightingSpecular
		tcMod turb 0 .2 .5 .05
		tcMod scroll .01 .01
	}
	{
		map textures/liquids/slime7e4.jpg
		blendFunc add
		rgbGen wave inversesawtooth 0 1 0 4
		tcMod turb 0 .2 .5 .05
		tcMod scroll .01 .01
	}
}

textures/liquids2/water_volume
{
	qer_editorimage textures/liquids/pool3d_3.jpg
	qer_trans .5
	surfaceparm nodraw
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm water
	cull disable
}

textures/liquids2/xproto_pool3
{
	qer_editorimage textures/liquids2/proto_pool3.jpg
	q3map_globaltexture
	qer_trans .80
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm water
	q3map_surfacelight 30
	q3map_lightsubdivide 32
	cull disable
	{
		map textures/liquids2/proto_pool3.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scale 1 1
		tcMod scroll .02 .02
	}
	{
		map textures/liquids2/proto_poolpass2.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scale .5 .6
		tcMod scroll .06 .04
	}
	{
		map textures/liquids2/proto_poolpass.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scale .2 .2
		tcMod scroll .05 .05
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}
