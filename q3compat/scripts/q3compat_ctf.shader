// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: ctf
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/ctf/ctf_arch_b_shiny
{
	qer_editorimage textures/ctf/ctf_arch_b.tga
	{
		map textures/ctf/ctf_arch_b.tga
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		map textures/sfx/specular.jpg
		blendFunc GL_ONE GL_ONE
		tcGen environment
		tcMod scale 10 10
		rgbGen identity
	}
	{
		map textures/ctf/ctf_arch_b.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc gl_dst_color gl_zero
		rgbGen identity
	}
}

textures/ctf/ctf_arch_r_shiny
{
	qer_editorimage textures/ctf/ctf_arch_r.tga
	{
		map textures/ctf/ctf_arch_r.tga
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		map textures/sfx/specular.jpg
		blendFunc GL_ONE GL_ONE
		tcGen environment
		tcMod scale 10 10
		rgbGen identity
	}
	{
		map textures/ctf/ctf_arch_r.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc gl_dst_color gl_zero
		rgbGen identity
	}
}

textures/ctf/ctf_blueflag
{
	qer_editorimage textures/ctf/ctf_blueflag.tga
	tessSize 64
	deformVertexes wave 194 sin 0 3 0 .4
	deformVertexes normal .5 .1
	surfaceparm nomarks
	cull none
	{
		map textures/ctf/ctf_blueflag.tga
		rgbGen identity
	}
	{
		map textures/effects/redflagmap.jpg
		tcGen environment
		tcMod scale 9 3
		tcMod scroll .1 .7
		blendFunc GL_ONE GL_ONE
		rgbGen identity
	}
	{
		map textures/ctf/ctf_blueflag.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
	{
		map textures/sfx/shadow.jpg
		tcGen environment
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/ctf/ctf_redflag
{
	qer_editorimage textures/ctf/ctf_redflag.tga
	tessSize 64
	deformVertexes wave 194 sin 0 3 0 .4
	deformVertexes normal .3 .2
	surfaceparm nomarks
	cull none
	{
		map textures/ctf/ctf_redflag.tga
		rgbGen identity
	}
	{
		map textures/effects/blueflagmap.jpg
		tcGen environment
		tcMod scale 9 3
		tcMod scroll .1 .7
		blendFunc GL_ONE GL_ONE
		rgbGen identity
	}
	{
		map textures/ctf/ctf_redflag.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
	{
		map textures/sfx/shadow.jpg
		tcGen environment
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/ctf/ctf_tower_bluefin_shiny
{
	qer_editorimage textures/ctf/ctf_tower_bluefin.tga
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/ctf/ctf_tower_bluefin.tga
		blendFunc GL_dst_color GL_SRC_ALPHA
		alphaGen lightingspecular
		rgbGen identity
	}
}

textures/ctf/ctf_tower_redfin_shiny
{
	qer_editorimage textures/ctf/ctf_tower_redfin.tga
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/ctf/ctf_tower_redfin.tga
		blendFunc GL_dst_color GL_SRC_ALPHA
		alphaGen lightingspecular
		rgbGen identity
	}
}

textures/ctf/killblockctf_b
{
	qer_editorimage textures/gothic_block/killblockgeomtrn.tga
	{
		map textures/sfx/fire_ctfblue.jpg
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

textures/ctf/killblockctf_r
{
	qer_editorimage textures/gothic_block/blocks15cgeomtrn.tga
	{
		map textures/sfx/fire_ctfred.jpg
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

textures/ctf/metalbase09_bluekillblock_shiny
{
	qer_editorimage textures/ctf/metalbase09_bluekillblock.tga
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/ctf/metalbase09_bluekillblock.tga
		blendFunc GL_dst_color GL_SRC_ALPHA
		alphaGen lightingspecular
		rgbGen identity
	}
}

textures/ctf/red_scary4_cfin
{
	qer_editorimage textures/ctf/red_scary4_cfin.tga
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/ctf/red_scary4_cfin.tga
		blendFunc GL_dst_color GL_SRC_ALPHA
		alphaGen lightingspecular
		rgbGen identity
	}
}

textures/ctf/red_scary4_csansfacefin
{
	qer_editorimage textures/ctf/red_scary4_csansfacefin.tga
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/ctf/red_scary4_csansfacefin.tga
		blendFunc GL_dst_color GL_SRC_ALPHA
		alphaGen lightingspecular
		rgbGen identity
	}
}

textures/ctf/red_scary4_d3fin
{
	qer_editorimage textures/ctf/red_scary4_d3fin.tga
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/ctf/red_scary4_d3fin.tga
		blendFunc GL_dst_color GL_SRC_ALPHA
		alphaGen lightingspecular
		rgbGen identity
	}
}

textures/ctf/tallblue_1l_fin_shiny
{
	qer_editorimage textures/ctf/tallblue_1l_fin.tga
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/ctf/tallblue_1r_fin.tga
		blendFunc GL_dst_color GL_SRC_ALPHA
		alphaGen lightingspecular
		rgbGen identity
	}
}

textures/ctf/tallblue_1r_fin_shiny
{
	qer_editorimage textures/ctf/tallblue_1r_fin.tga
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/ctf/tallblue_1r_fin.tga
		blendFunc GL_dst_color GL_SRC_ALPHA
		alphaGen lightingspecular
		rgbGen identity
	}
}

textures/ctf/tallblue_2_fin
{
	qer_editorimage textures/ctf/tallblue_2_fin.tga
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/ctf/tallblue_2_fin.tga
		blendFunc GL_dst_color GL_SRC_ALPHA
		alphaGen lightingspecular
		rgbGen identity
	}
}

textures/ctf/tallblue_2b_fin
{
	qer_editorimage textures/ctf/tallblue_2b_fin.tga
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/ctf/tallblue_2b_fin.tga
		blendFunc GL_dst_color GL_SRC_ALPHA
		alphaGen lightingspecular
		rgbGen identity
	}
}

textures/ctf/tallblue_4bsmall_fin
{
	qer_editorimage textures/ctf/tallblue_4bsmall_fin.tga
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/ctf/tallblue_4bsmall_fin.tga
		blendFunc GL_dst_color GL_SRC_ALPHA
		alphaGen lightingspecular
		rgbGen identity
	}
}

textures/ctf/tallblue_4c_fin_shiny
{
	qer_editorimage textures/ctf/tallblue_4c_fin.tga
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/ctf/tallblue_4c_fin.tga
		blendFunc GL_dst_color GL_SRC_ALPHA
		alphaGen lightingspecular
		rgbGen identity
	}
}

textures/ctf/tallblue_5esmallb_fin
{
	qer_editorimage textures/ctf/tallblue_5esmallb_fin.tga
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/ctf/tallblue_5esmallb_fin.tga
		blendFunc GL_dst_color GL_SRC_ALPHA
		alphaGen lightingspecular
		rgbGen identity
	}
}

textures/ctf/xctf_blueflag_noenv
{
	qer_editorimage textures/ctf/ctf_blueflag.tga
	tessSize 64
	deformVertexes wave 194 sin 0 3 0 .4
	deformVertexes normal .5 .1
	surfaceparm nomarks
	cull none
	{
		map textures/ctf/ctf_blueflag.tga
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
	{
		map textures/sfx/shadow.jpg
		tcGen environment
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/ctf/xctf_redflag_noenv
{
	qer_editorimage textures/ctf/ctf_redflag.tga
	tessSize 64
	deformVertexes wave 194 sin 0 3 0 .4
	deformVertexes normal .3 .2
	surfaceparm nomarks
	cull none
	{
		map textures/ctf/ctf_redflag.tga
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
	{
		map textures/sfx/shadow.jpg
		tcGen environment
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}
