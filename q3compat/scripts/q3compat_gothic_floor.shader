// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: gothic_floor
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/gothic_floor/center2trn
{
	qer_editorimage textures/gothic_floor/center2trn.tga
	{
		map textures/sfx/fireswirl2.jpg
		tcMod rotate 333
		tcMod stretch sin .8 0.2 0 9.7
		rgbGen identity
	}
	{
		map textures/gothic_floor/center2trn.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		tcMod rotate 30
		tcMod stretch sin .8 0.2 0 .2
		rgbGen identity
	}
	{
		map textures/gothic_floor/center2trn.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/gothic_floor/fireblocks17floor3
{
	qer_editorimage textures/gothic_floor/fireblocks17floor3.tga
	{
		map textures/liquids/protolava2.jpg
		tcMod scale .2 .2
		tcMod scroll .04 .03
		tcMod turb 0 .1 0 .01
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		map textures/gothic_floor/fireblocks17floor3.tga
		blendFunc blend
	}
	{
		map $lightmap
		blendFunc filter
	}
}

textures/gothic_floor/glowfloor1
{
	qer_editorimage textures/gothic_block/blocks17g.jpg
	q3map_lightimage textures/gothicfloor/glowfloor1.jpg
	q3map_surfacelight 600
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_block/blocks17g.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/gothic_floor/glowred2.blend.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.5 0.1 1 0.5
	}
}

textures/gothic_floor/pent_metalbridge02
{
	qer_editorimage textures/gothic_floor/pent_metalbridge02.jpg
	q3map_lightimage textures/gothic_floor/pent_glow.jpg
	q3map_surfacelight 500
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_floor/pent_metalbridge02.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/gothic_floor/pent_glow.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin .5 .5 0 0.5
	}
}

textures/gothic_floor/pent_metalbridge06b
{
	qer_editorimage textures/gothic_floor/pent_metalbridge06b.jpg
	q3map_lightimage textures/gothic_floor/pent_glow.jpg
	q3map_surfacelight 500
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_floor/pent_metalbridge06b.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/gothic_floor/pent_glow.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin .5 .5 0 0.5
	}
}

textures/gothic_floor/q1metal7_97redow
{
	qer_editorimage textures/gothic_floor/q1metal7_97redow.tga
	{
		map textures/gothic_floor/q1metal7_97redow.tga
		rgbGen identity
	}
	{
		map textures/sfx/fire_ctfblue.jpg
		tcMod scroll 0 1
		tcMod turb 0 .25 0 1.6
		tcMod scale 4 4
		blendFunc GL_ONE GL_ONE
		rgbGen identity
	}
	{
		map textures/gothic_floor/q1metal7_97redow.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/gothic_floor/q1metal7_98blueow
{
	qer_editorimage textures/gothic_floor/q1metal7_98blueow.tga
	{
		map textures/gothic_floor/q1metal7_98blueow.tga
		rgbGen identity
	}
	{
		map textures/sfx/fire_ctfred.jpg
		tcMod scroll 0 1
		tcMod turb 0 .25 0 1.6
		tcMod scale 4 4
		blendFunc GL_ONE GL_ONE
		rgbGen identity
	}
	{
		map textures/gothic_floor/q1metal7_98blueow.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/gothic_floor/xlargeblockfloor5_pent
{
	qer_editorimage textures/gothic_floor/xlargeblockfloor5_pent.jpg
	{
		map textures/gothic_floor/xlargeblockfloor5_pent.jpg
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		map textures/sfx/pentfloor_256_glow.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin .5 .5 0 .5
		depthFunc equal
	}
}

textures/gothic_floor/xlargeblockfloor5_pent_offset
{
	qer_editorimage textures/gothic_floor/xlargeblockfloor5_pent_offset.jpg
	{
		map textures/gothic_floor/xlargeblockfloor5_pent_offset.jpg
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		map textures/sfx/pentfloor_256_glow.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin .5 .5 0 .5
		depthFunc equal
	}
}

textures/gothic_floor/xq1metalbig_ow
{
	qer_editorimage textures/gothic_floor/xq1metalbig_ow.tga
	{
		map textures/gothic_floor/xq1metalbig_ow.tga
		rgbGen identity
	}
	{
		map textures/sfx/specular.jpg
		tcGen environment
		tcMod scale 3 3
		tcMod turb 0 .25 0 .05
		blendFunc GL_ONE GL_ONE
		rgbGen identity
	}
	{
		map textures/gothic_floor/xq1metalbig_ow.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/gothic_floor/xstepborder3_shiney
{
	qer_editorimage textures/gothic_floor/xstepborder3_alpha.tga
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_floor/xstepborder3_alpha.tga
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		rgbGen identity
		alphaGen lightingSpecular
	}
}
