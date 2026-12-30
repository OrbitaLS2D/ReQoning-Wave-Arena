// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: ctf
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/ctf/ctf_arch_b_shiny
{
	qer_editorimage textures/ctf/ctf_arch_b.png
	{
		map textures/ctf/ctf_arch_b.png
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		map textures/sfx/specular.tga
		blendFunc GL_ONE GL_ONE
		tcGen environment
		tcMod scale 10 10
		rgbGen identity
	}
	{
		map textures/ctf/ctf_arch_b.png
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
	qer_editorimage textures/ctf/ctf_arch_r.png
	{
		map textures/ctf/ctf_arch_r.png
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		map textures/sfx/specular.tga
		blendFunc GL_ONE GL_ONE
		tcGen environment
		tcMod scale 10 10
		rgbGen identity
	}
	{
		map textures/ctf/ctf_arch_r.png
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
	qer_editorimage textures/ctf/ctf_blueflag.png
	tessSize 64
	deformVertexes wave 194 sin 0 3 0 .4
	deformVertexes normal .5 .1
	surfaceparm nomarks
	cull none
	{
		map textures/ctf/ctf_blueflag.png
		rgbGen identity
	}
	{
		map textures/effects/redflagmap.png
		tcGen environment
		tcMod scale 9 3
		tcMod scroll .1 .7
		blendFunc GL_ONE GL_ONE
		rgbGen identity
	}
	{
		map textures/ctf/ctf_blueflag.png
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
	{
		map textures/sfx/shadow.png
		tcGen environment
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/ctf/ctf_redflag
{
	qer_editorimage textures/ctf/ctf_redflag.png
	tessSize 64
	deformVertexes wave 194 sin 0 3 0 .4
	deformVertexes normal .3 .2
	surfaceparm nomarks
	cull none
	{
		map textures/ctf/ctf_redflag.png
		rgbGen identity
	}
	{
		map textures/effects/blueflagmap.png
		tcGen environment
		tcMod scale 9 3
		tcMod scroll .1 .7
		blendFunc GL_ONE GL_ONE
		rgbGen identity
	}
	{
		map textures/ctf/ctf_redflag.png
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
	{
		map textures/sfx/shadow.png
		tcGen environment
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/ctf/ctf_tower_bluefin_shiny
{
	qer_editorimage textures/ctf/ctf_tower_bluefin.png
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/ctf/ctf_tower_bluefin.png
		blendFunc GL_dst_color GL_SRC_ALPHA
		alphaGen lightingspecular
		rgbGen identity
	}
}

textures/ctf/ctf_tower_redfin_shiny
{
	qer_editorimage textures/ctf/ctf_tower_redfin.png
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/ctf/ctf_tower_redfin.png
		blendFunc GL_dst_color GL_SRC_ALPHA
		alphaGen lightingspecular
		rgbGen identity
	}
}

textures/ctf/killblockctf_b
{
	qer_editorimage textures/gothic_block/killblockgeomtrn.png
	{
		map textures/sfx/fire_ctfblue.png
		tcMod scroll 0 1
		tcMod turb 0 .25 0 1.6
		tcMod scale 2 2
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		map textures/gothic_block/blocks18cgeomtrn2.png
		blendFunc blend
		tcMod rotate 30
		tcMod stretch sin .8 0.2 0 .2
		rgbGen identity
	}
	{
		map textures/gothic_block/blocks18cgeomtrn2.png
		blendFunc blend
		tcMod rotate 20
		tcMod stretch sin .8 0.2 0 .1
		rgbGen identity
	}
	{
		map textures/gothic_block/killblockgeomtrn.png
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
	qer_editorimage textures/gothic_block/blocks15cgeomtrn.png
	{
		map textures/sfx/fire_ctfred.png
		tcMod scroll 0 1
		tcMod turb 0 .25 0 1.6
		tcMod scale 2 2
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		map textures/gothic_block/blocks18cgeomtrn2.png
		blendFunc blend
		tcMod rotate 30
		tcMod stretch sin .8 0.2 0 .2
		rgbGen identity
	}
	{
		map textures/gothic_block/blocks18cgeomtrn2.png
		blendFunc blend
		tcMod rotate 20
		tcMod stretch sin .8 0.2 0 .1
		rgbGen identity
	}
	{
		map textures/gothic_block/blocks15cgeomtrn.png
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
	qer_editorimage textures/ctf/metalbase09_bluekillblock.png
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/ctf/metalbase09_bluekillblock.png
		blendFunc GL_dst_color GL_SRC_ALPHA
		alphaGen lightingspecular
		rgbGen identity
	}
}

textures/ctf/red_scary4_cfin
{
	qer_editorimage textures/ctf/red_scary4_cfin.png
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/ctf/red_scary4_cfin.png
		blendFunc GL_dst_color GL_SRC_ALPHA
		alphaGen lightingspecular
		rgbGen identity
	}
}

textures/ctf/red_scary4_csansfacefin
{
	qer_editorimage textures/ctf/red_scary4_csansfacefin.png
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/ctf/red_scary4_csansfacefin.png
		blendFunc GL_dst_color GL_SRC_ALPHA
		alphaGen lightingspecular
		rgbGen identity
	}
}

textures/ctf/red_scary4_d3fin
{
	qer_editorimage textures/ctf/red_scary4_d3fin.png
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/ctf/red_scary4_d3fin.png
		blendFunc GL_dst_color GL_SRC_ALPHA
		alphaGen lightingspecular
		rgbGen identity
	}
}

textures/ctf/tallblue_1l_fin_shiny
{
	qer_editorimage textures/ctf/tallblue_1L_fin.png
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/ctf/tallblue_1R_fin.png
		blendFunc GL_dst_color GL_SRC_ALPHA
		alphaGen lightingspecular
		rgbGen identity
	}
}

textures/ctf/tallblue_1r_fin_shiny
{
	qer_editorimage textures/ctf/tallblue_1R_fin.png
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/ctf/tallblue_1R_fin.png
		blendFunc GL_dst_color GL_SRC_ALPHA
		alphaGen lightingspecular
		rgbGen identity
	}
}

textures/ctf/tallblue_2_fin
{
	qer_editorimage textures/ctf/tallblue_2_fin.png
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/ctf/tallblue_2_fin.png
		blendFunc GL_dst_color GL_SRC_ALPHA
		alphaGen lightingspecular
		rgbGen identity
	}
}

textures/ctf/tallblue_2b_fin
{
	qer_editorimage textures/ctf/tallblue_2b_fin.png
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/ctf/tallblue_2b_fin.png
		blendFunc GL_dst_color GL_SRC_ALPHA
		alphaGen lightingspecular
		rgbGen identity
	}
}

textures/ctf/tallblue_4bsmall_fin
{
	qer_editorimage textures/ctf/tallblue_4bsmall_fin.png
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/ctf/tallblue_4bsmall_fin.png
		blendFunc GL_dst_color GL_SRC_ALPHA
		alphaGen lightingspecular
		rgbGen identity
	}
}

textures/ctf/tallblue_4c_fin_shiny
{
	qer_editorimage textures/ctf/tallblue_4c_fin.png
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/ctf/tallblue_4c_fin.png
		blendFunc GL_dst_color GL_SRC_ALPHA
		alphaGen lightingspecular
		rgbGen identity
	}
}

textures/ctf/tallblue_5esmallb_fin
{
	qer_editorimage textures/ctf/tallblue_5esmallb_fin.png
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/ctf/tallblue_5esmallb_fin.png
		blendFunc GL_dst_color GL_SRC_ALPHA
		alphaGen lightingspecular
		rgbGen identity
	}
}

textures/ctf/xctf_blueflag_noenv
{
	qer_editorimage textures/ctf/ctf_blueflag.png
	tessSize 64
	deformVertexes wave 194 sin 0 3 0 .4
	deformVertexes normal .5 .1
	surfaceparm nomarks
	cull none
	{
		map textures/ctf/ctf_blueflag.png
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
	{
		map textures/sfx/shadow.png
		tcGen environment
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/ctf/xctf_redflag_noenv
{
	qer_editorimage textures/ctf/ctf_redflag.png
	tessSize 64
	deformVertexes wave 194 sin 0 3 0 .4
	deformVertexes normal .3 .2
	surfaceparm nomarks
	cull none
	{
		map textures/ctf/ctf_redflag.png
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
	{
		map textures/sfx/shadow.png
		tcGen environment
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}
