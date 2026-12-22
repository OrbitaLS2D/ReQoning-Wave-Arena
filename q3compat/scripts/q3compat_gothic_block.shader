// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: gothic_block
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/gothic_block/blocks11ct
{
	qer_editorimage textures/gothic_block/blocks11c.tga
	surfaceparm trans
	{
		map textures/gothic_block/blocks11c.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/gothic_block/blocks15_ow
{
	qer_editorimage textures/gothic_block/blocks15_ow.tga
	{
		map textures/liquids/proto_grueldark.jpg
		tcMod scroll 0 -.05
		tcMod scale 4 4
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		map textures/liquids/proto_grueldark.jpg
		tcMod scroll 0.01 -.02
		tcMod scale 4 4
		blendFunc GL_ONE GL_ONE
		rgbGen identity
	}
	{
		map textures/gothic_block/blocks15_ow.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/gothic_block/blocks15_sandy
{
	qer_editorimage textures/gothic_block/blocks15.jpg
	q3map_globaltexture
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_block/sand2.jpg
		blendFunc GL_DST_COLOR GL_SRC_COLOR
		rgbGen identity
		detail
		tcMod scale 2.90 2.234
	}
	{
		map textures/gothic_block/blocks15.jpg
		tcMod scale 0.25 0.25
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/gothic_block/blocks15cgeomtrn
{
	qer_editorimage textures/gothic_block/blocks15cgeomtrn.tga
	{
		map textures/sfx/firegorre.tga
		tcMod scroll 0 1
		tcMod turb 0 .25 0 1.6
		tcMod scale 2 2
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		map textures/gothic_block/blocks18cgeomtrn2.tga
		blendFunc blend
		tcMod rotate 30
		tcMod stretch sin .8 0.2 0 .2
		rgbGen identity
	}
	{
		map textures/gothic_block/blocks18cgeomtrn2.tga
		blendFunc blend
		tcMod rotate 20
		tcMod stretch sin .8 0.2 0 .1
		rgbGen identity
	}
	{
		map textures/gothic_block/blocks15cgeomtrn.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/gothic_block/blocks17_sandy
{
	qer_editorimage textures/gothic_block/blocks17.jpg
	q3map_globaltexture
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_block/sand2.jpg
		blendFunc GL_DST_COLOR GL_SRC_COLOR
		rgbGen identity
		detail
		tcMod scale 2.90 2.234
	}
	{
		map textures/gothic_block/blocks17.jpg
		tcMod scale 0.25 0.25
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/gothic_block/blocks17g_ow
{
	qer_editorimage textures/gothic_block/blocks17g_ow.tga
	{
		map textures/sfx/firegorre.tga
		tcMod scroll 0 1
		tcMod turb 0 .25 0 5.6
		tcMod scale 1.5 1.5
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		map textures/gothic_block/blocks17g_ow.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc filter
		rgbGen identity
	}
}

textures/gothic_block/blocks17gwater
{
	qer_editorimage textures/gothic_block/blocks17gwater.tga
	{
		map textures/gothic_block/blocks17gwater.tga
		blendFunc GL_dst_color GL_one
		alphaFunc GT0
		depthWrite
	}
	{
		map $lightmap
		blendFunc gl_dst_color gl_one
		tcGen environment
		depthFunc equal
	}
}

textures/gothic_block/blocks18cgeomtrn
{
	qer_editorimage textures/gothic_block/blocks18cgeomtrn.tga
	{
		map textures/sfx/firegorre.tga
		tcMod scroll 0 1
		tcMod turb 0 .25 0 1.6
		tcMod scale 2 2
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		map textures/gothic_block/blocks18cgeomtrn2.tga
		blendFunc blend
		tcMod rotate 30
		tcMod stretch sin .8 0.2 0 .2
		rgbGen identity
	}
	{
		map textures/gothic_block/blocks18cgeomtrn2.tga
		blendFunc blend
		tcMod rotate 20
		tcMod stretch sin .8 0.2 0 .1
		rgbGen identity
	}
	{
		map textures/gothic_block/blocks18cgeomtrn.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/gothic_block/blocks18cgeomtrn2
{
	qer_editorimage textures/gothic_block/blocks18cgeomtrn2.tga
	cull disable
	surfaceparm alphashadow
	{
		clampMap textures/gothic_block/blocks18cgeomtrn2.tga
		alphaFunc GE128
		tcMod rotate 40
		tcMod stretch sin .8 0.2 0 .3
		rgbGen identity
	}
	{
		clampMap textures/gothic_block/blocks18cgeomtrn2.tga
		alphaFunc GE128
		tcMod rotate 30
		tcMod stretch sin .8 0.2 0 .2
		rgbGen identity
	}
	{
		clampMap textures/gothic_block/blocks18cgeomtrn2.tga
		alphaFunc GE128
		tcMod rotate 20
		tcMod stretch sin .8 0.2 0 .1
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
		depthFunc equal
	}
}

textures/gothic_block/blocks18cgeomtrnx
{
	qer_editorimage textures/gothic_block/blocks18cgeomtrnx.tga
	{
		map textures/sfx/fireswirl2blue.jpg
		tcMod stretch sin .8 0.3 0 9.7
		tcMod rotate 333
		rgbGen identity
	}
	{
		map textures/gothic_block/blocks18cgeomtrn2.tga
		blendFunc blend
		tcMod rotate 30
		tcMod stretch sin .8 0.2 0 .2
		rgbGen identity
	}
	{
		map textures/gothic_block/blocks18cgeomtrn2.tga
		blendFunc blend
		tcMod rotate 20
		tcMod stretch sin .8 0.2 0 .1
		rgbGen identity
	}
	{
		map textures/gothic_block/blocks18cgeomtrnx.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/gothic_block/blocks18d_trans
{
	qer_editorimage textures/gothic_block/blocks18d.jpg
	surfaceparm nonsolid
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_block/blocks18d.jpg
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/gothic_block/demon_block15fx
{
	qer_editorimage textures/gothic_block/demon_block15fx.tga
	{
		map textures/sfx/firegorre.tga
		tcMod scroll 0 1
		tcMod turb 0 .25 0 1.6
		tcMod scale 4 4
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		map textures/gothic_block/demon_block15fx.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/gothic_block/electrohell
{
	qer_editorimage textures/gothic_block/gkc14c.jpg
	q3map_surfacelight 400
	{
		rgbGen identity
		map $lightmap
	}
	{
		map textures/gothic_block/gkc14c.jpg
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
	{
		map textures/gothic_block/gkc14c.jpg
		blendFunc GL_ONE GL_ONE
	}
	{
		map textures/sfx/electro2.jpg
		rgbGen wave sin .7 .7 0 2
		tcMod rotate 1
		tcMod turb 0 0.2 0 0.4
		tcMod stretch sin 1 .5 0 .1
		tcMod scroll .2 .2
		blendFunc GL_ONE GL_ONE
	}
}

textures/gothic_block/flicker_blocks10
{
	qer_editorimage textures/gothic_block/blocks10.jpg
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_block/blocks10.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen wave noise 0.75 0.25 0 10
	}
}

textures/gothic_block/gkc17d
{
	qer_editorimage textures/gothic_block/gkc17d.tga
	{
		rgbGen identity
		map $lightmap
	}
	{
		map textures/gothic_block/gkc17d.tga
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		rgbGen identity
		alphaGen lightingSpecular
	}
}

textures/gothic_block/gkcspinemove
{
	qer_editorimage textures/gothic_block/gkc17d.tga
	tessSize 128
	deformVertexes bulge 3 10 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_block/gkc17d.tga
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		rgbGen identity
		alphaGen lightingSpecular
	}
}

textures/gothic_block/killblock_i4b
{
	qer_editorimage textures/gothic_block/killblock_i4.jpg
	q3map_surfacelight 300
	q3map_lightimage textures/gothic_block/killblock_i4glow.jpg
	{
		map textures/gothic_block/killblock_i4.jpg
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		map textures/gothic_block/killblock_i4glow.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin .9 .1 0 .1
	}
}

textures/gothic_block/killblockgeomtrn
{
	qer_editorimage textures/gothic_block/killblockgeomtrn.tga
	{
		map textures/sfx/firegorre.tga
		tcMod scroll 0 1
		tcMod turb 0 .25 0 1.6
		tcMod scale 2 2
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		map textures/gothic_block/blocks18cgeomtrn2.tga
		blendFunc blend
		tcMod rotate 30
		tcMod stretch sin .8 0.2 0 .2
		rgbGen identity
	}
	{
		map textures/gothic_block/blocks18cgeomtrn2.tga
		blendFunc blend
		tcMod rotate 20
		tcMod stretch sin .8 0.2 0 .1
		rgbGen identity
	}
	{
		map textures/gothic_block/killblockgeomtrn.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/gothic_block/killtrim_trans
{
	qer_editorimage textures/gothic_block/killtrim.jpg
	surfaceparm nonsolid
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_block/killtrim.jpg
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/gothic_block/xblocks17i_shiney
{
	qer_editorimage textures/gothic_block/xblocks17i_alpha.jpg
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_block/xblocks17i_alpha.jpg
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		rgbGen identity
		alphaGen lightingSpecular
	}
}
