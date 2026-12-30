// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: gothic_floor
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/gothic_floor/center2trn
{
	qer_editorimage textures/gothic_floor/center2trn.png
	{
		map textures/sfx/fireswirl2.tga
		tcMod rotate 333
		tcMod stretch sin .8 0.2 0 9.7
		rgbGen identity
	}
	{
		map textures/gothic_floor/center2trn.png
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		tcMod rotate 30
		tcMod stretch sin .8 0.2 0 .2
		rgbGen identity
	}
	{
		map textures/gothic_floor/center2trn.png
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
		map textures/liquids/protolava2.tga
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
	qer_editorimage textures/gothic_block/blocks17g.tga
	q3map_lightimage textures/gothicfloor/glowfloor1.tga
	q3map_surfacelight 600
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_block/blocks17g.tga
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/gothic_floor/glowred2.blend.tga
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.5 0.1 1 0.5
	}
}

textures/gothic_floor/pent_metalbridge02
{
	qer_editorimage textures/gothic_floor/pent_metalbridge02.png
	q3map_lightimage textures/gothic_floor/pent_glow.png
	q3map_surfacelight 500
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_floor/pent_metalbridge02.png
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/gothic_floor/pent_glow.png
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin .5 .5 0 0.5
	}
}

textures/gothic_floor/pent_metalbridge06b
{
	qer_editorimage textures/gothic_floor/pent_metalbridge06b.png
	q3map_lightimage textures/gothic_floor/pent_glow.png
	q3map_surfacelight 500
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_floor/pent_metalbridge06b.png
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/gothic_floor/pent_glow.png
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
		map textures/sfx/fire_ctfblue.png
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
		map textures/sfx/fire_ctfred.png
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
	qer_editorimage textures/gothic_floor/xlargeblockfloor5_pent.tga
	{
		map textures/gothic_floor/xlargeblockfloor5_pent.tga
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		map textures/sfx/pentfloor_256_glow.tga
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin .5 .5 0 .5
		depthFunc equal
	}
}

textures/gothic_floor/xlargeblockfloor5_pent_offset
{
	qer_editorimage textures/gothic_floor/xlargeblockfloor5_pent_offset.tga
	{
		map textures/gothic_floor/xlargeblockfloor5_pent_offset.tga
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		map textures/sfx/pentfloor_256_glow.tga
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin .5 .5 0 .5
		depthFunc equal
	}
}

textures/gothic_floor/xq1metalbig_ow
{
	qer_editorimage textures/gothic_floor/xq1metalbig_ow.png
	{
		map textures/gothic_floor/xq1metalbig_ow.png
		rgbGen identity
	}
	{
		map textures/sfx/specular.tga
		tcGen environment
		tcMod scale 3 3
		tcMod turb 0 .25 0 .05
		blendFunc GL_ONE GL_ONE
		rgbGen identity
	}
	{
		map textures/gothic_floor/xq1metalbig_ow.png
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
	qer_editorimage textures/gothic_floor/xstepborder3_alpha.png
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_floor/xstepborder3_alpha.png
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		rgbGen identity
		alphaGen lightingSpecular
	}
}
