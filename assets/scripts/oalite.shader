// OpenArena 0.8.8 shaders (GNU GPL v2), imported for RWA.
// May replace id Quake 3 shaders of the same name; RWA and Ratmod shaders are kept.

textures/gothic_light/skulllight01
{
	qer_editorimage textures/gothic_light/skulllight01.tga
	q3map_lightimage textures/gothic_light/s_light2_blend.tga
	surfaceparm nomarks
	q3map_surfacelight 300
	{
		map textures/gothic_light/skulllight01.tga
		blendfunc gl_one gl_zero
		rgbgen identity
	}
	{
		map $lightmap
		blendfunc filter
		tcgen lightmap
	}
	{
		map textures/gothic_light/s_light2_blend.tga
		blendfunc add
		rgbGen wave sin 0.25 0.25 0 .5
	}
}

textures/base_light/xceil1_39_1
{
	qer_editorimage textures/base_light/ceil1_39.tga
	q3map_lightimage textures/base_light/ceil1_39.blend.tga
	surfaceparm nomarks
	q3map_surfacelight 1000
	q3map_flare flareShader-wide
	{
		map textures/base_light/ceil1_39.tga
		rgbGen identity
	}
	{
		map $lightmap 
		blendfunc filter
		tcGen lightmap 
	}
	{
		map textures/base_light/ceil1_39.blend.tga
		blendfunc add
	}
}

textures/base_floor/skylight1
{
	qer_editorimage textures/base_floor/skylight1.tga
	q3map_lightimage textures/base_floor/skylight1_lm.tga
	q3map_surfacelight 150
	{
		map $lightmap
		rgbgen identity
	}
	{
		map textures/base_floor/skylight1.tga
		blendfunc filter
		rgbgen identity
	}
	{
		map textures/base_floor/skylight1_lm.tga
		blendfunc add
		rgbgen wave sin .5 6 0 3.2
	}
}

textures/gothic_light/pentagram_light1_3k
{
	qer_editorimage textures/gothic_light/pentagram_light1_3k.tga
	q3map_lightimage textures/gothic_light/pentagram_light1_3k_blend.tga
	surfaceparm nomarks
	q3map_surfacelight 3000
	q3map_flare flareShader
	{
		map textures/gothic_light/pentagram_light1_3k.tga
		rgbGen identity
	}
	{
		map $lightmap 
		blendfunc filter
		tcGen lightmap 
	}
	{
		map textures/gothic_light/pentagram_light1_3k_blend.tga
		blendfunc add
		rgbGen wave noise 0.8 0.2 0 1 
	}
}

textures/gothic_light/ironcrosslt2_25000
{
	qer_editorimage textures/gothic_light/ironcrosslt2.jpg
	q3map_lightimage textures/gothic_light/icl_blend.jpg
	q3map_surfacelight 25000
	q3map_flare flareShader
	{
		map textures/gothic_light/ironcrosslt2.jpg
		rgbgen identity
	}
	{
		map $lightmap
		blendfunc filter
		tcgen lightmap
	}
	{
		map textures/gothic_light/icl_blend.jpg
		blendfunc add
		rgbGen wave sin .1 .1 0 .2
	}
}

textures/gothic_light/border7_ceil39_6k
{
	qer_editorimage textures/gothic_light/border7_ceil39.jpg
	q3map_lightimage textures/gothic_light/border7_ceil39blend.jpg
	q3map_surfacelight 6000
	q3map_flare flareShader-wide
	{
		map $lightmap
		rgbgen identity
	}
	{
		map textures/gothic_light/border7_ceil39.jpg
		rgbgen identity
		blendfunc filter
	}
	{
		map textures/gothic_light/border7_ceil39blend.jpg
		blendfunc add
	}
}

textures/gothic_light/gothic_light2_1k
{
	qer_editorimage textures/gothic_light/gothic_light2.jpg
	q3map_lightimage textures/gothic_light/gothic_light2_blend.jpg
	q3map_surfacelight 1000
	surfaceparm nomarks
	q3map_flare flareShader
	{
		map $lightmap
		rgbgen identity
	}
	{
		map textures/gothic_light/gothic_light2.jpg
		rgbgen identity
		blendfunc filter
	}
	{
		map textures/gothic_light/gothic_light2_blend.jpg
		blendfunc add
		rgbgen wave sin .4 .4 0 .1
	}
}

textures/gothic_light/gothic_light2_2k
{
	qer_editorimage textures/gothic_light/gothic_light2.jpg
	q3map_lightimage textures/gothic_light/gothic_light2_blend.jpg
	q3map_surfacelight 2000
	surfaceparm nomarks
	q3map_flare flareShader
	{
		map $lightmap
		rgbgen identity
	}
	{
		map textures/gothic_light/gothic_light2.jpg
		rgbgen identity
		blendfunc filter
	}
	{
		map textures/gothic_light/gothic_light2_blend.jpg
		blendfunc add
		rgbgen wave sin .4 .4 0 .1
	}
}

textures/gothic_light/gothic_light2_4k
{
	qer_editorimage textures/gothic_light/gothic_light2.jpg
	q3map_lightimage textures/gothic_light/gothic_light2_blend.jpg
	q3map_surfacelight 4000
	surfaceparm nomarks
	q3map_flare flareShader
	{
		map $lightmap
		rgbgen identity
	}
	{
		map textures/gothic_light/gothic_light2.jpg
		rgbgen identity
		blendfunc filter
	}
	{
		map textures/gothic_light/gothic_light2_blend.jpg
		blendfunc add
		rgbgen wave sin .4 .4 0 .1
	}
}

textures/gothic_light/flicker_light15k
{
	qer_editorimage textures/gothic_light/gothic_light3.jpg
	q3map_lightimage textures/gothic_light/gothic_light2_blend.jpg
	q3map_surfacelight 15000
	surfaceparm nomarks
	q3map_flare flareShader
	{
		map $lightmap
		rgbgen wave noise .4 .4 0 .9
	}
	{
		map textures/gothic_light/gothic_light3.jpg
		rgbgen identity
		blendfunc filter
	}
	{
		map textures/base_light/proto_light2.jpg
		blendfunc add
		rgbgen wave triangle 4 4 0 6
	}
	{
		map textures/gothic_light/gothic_light2_blend.jpg
		blendfunc add
		rgbgen wave noise .4 .4 0 .9
	}
}

textures/gothic_light/gothic_light3_10K
{
	qer_editorimage textures/gothic_light/gothic_light3.jpg
	q3map_lightimage textures/gothic_light/gothic_light2_blend.jpg
	q3map_surfacelight 10000
	surfaceparm nomarks
	q3map_flare flareShader
	{
		map $lightmap
		rgbgen identity
	}
	{
		map textures/gothic_light/gothic_light3.jpg
		rgbgen identity
		blendfunc filter
	}
	{
		map textures/gothic_light/gothic_light2_blend.jpg
		blendfunc add
		rgbgen wave sin .4 .4 0 .1
	}
}

textures/gothic_light/gothic_light3_1K
{
	qer_editorimage textures/gothic_light/gothic_light3.jpg
	q3map_lightimage textures/gothic_light/gothic_light2_blend.jpg
	q3map_surfacelight 1000
	surfaceparm nomarks
	q3map_flare flareShader
	{
		map $lightmap
		rgbgen identity
	}
	{
		map textures/gothic_light/gothic_light3.jpg
		rgbgen identity
		blendfunc filter
	}
	{
		map textures/gothic_light/gothic_light2_blend.jpg
		blendfunc add
		rgbgen wave sin .4 .4 0 .1
	}
}

textures/gothic_light/gothic_light3_15K
{
	qer_editorimage textures/gothic_light/gothic_light3.jpg
	q3map_lightimage textures/gothic_light/gothic_light2_blend.jpg
	q3map_surfacelight 15000
	surfaceparm nomarks
	q3map_flare flareShader
	{
		map $lightmap
		rgbgen identity
	}
	{
		map textures/gothic_light/gothic_light3.jpg
		rgbgen identity
		blendfunc filter
	}
	{
		map textures/gothic_light/gothic_light2_blend.jpg
		blendfunc add
		rgbgen wave sin .4 .4 0 .1
	}
}

textures/gothic_light/gothic_light3_20K
{
	qer_editorimage textures/gothic_light/gothic_light3.jpg
	q3map_lightimage textures/gothic_light/gothic_light2_blend.jpg
	q3map_surfacelight 20000
	surfaceparm nomarks
	q3map_flare flareShader
	{
		map $lightmap
		rgbgen identity
	}
	{
		map textures/gothic_light/gothic_light3.jpg
		rgbgen identity
		blendfunc filter
	}
	{
		map textures/gothic_light/gothic_light2_blend.jpg
		blendfunc add
		rgbgen wave sin .4 .4 0 .1
	}
}

textures/gothic_light/gothic_light3_2K
{
	qer_editorimage textures/gothic_light/gothic_light3.jpg
	q3map_lightimage textures/gothic_light/gothic_light2_blend.jpg
	q3map_surfacelight 2000
	surfaceparm nomarks
	q3map_flare flareShader
	{
		map $lightmap
		rgbgen identity
	}
	{
		map textures/gothic_light/gothic_light3.jpg
		rgbgen identity
		blendfunc filter
	}
	{
		map textures/gothic_light/gothic_light2_blend.jpg
		blendfunc add
		rgbgen wave sin .4 .4 0 .1
	}
}

textures/gothic_light/gothic_light3_3K
{
	qer_editorimage textures/gothic_light/gothic_light3.jpg
	q3map_lightimage textures/gothic_light/gothic_light2_blend.jpg
	q3map_surfacelight 3000
	surfaceparm nomarks
	q3map_flare flareShader
	{
		map $lightmap
		rgbgen identity
	}
	{
		map textures/gothic_light/gothic_light3.jpg
		rgbgen identity
		blendfunc filter
	}
	{
		map textures/gothic_light/gothic_light2_blend.jpg
		blendfunc add
		rgbgen wave sin .4 .4 0 .1
	}
}

textures/gothic_light/gothic_light3_4K
{
	qer_editorimage textures/gothic_light/gothic_light3.jpg
	q3map_lightimage textures/gothic_light/gothic_light2_blend.jpg
	q3map_surfacelight 4000
	surfaceparm nomarks
	q3map_flare flareShader
	{
		map $lightmap
		rgbgen identity
	}
	{
		map textures/gothic_light/gothic_light3.jpg
		rgbgen identity
		blendfunc filter
	}
	{
		map textures/gothic_light/gothic_light2_blend.jpg
		blendfunc add
		rgbgen wave sin .4 .4 0 .1
	}
}

textures/gothic_light/gothic_light3_5K
{
	qer_editorimage textures/gothic_light/gothic_light3.jpg
	q3map_lightimage textures/gothic_light/gothic_light2_blend.jpg
	q3map_surfacelight 5000
	surfaceparm nomarks
	q3map_flare flareShader
	{
		map $lightmap
		rgbgen identity
	}
	{
		map textures/gothic_light/gothic_light3.jpg
		rgbgen identity
		blendfunc filter
	}
	{
		map textures/gothic_light/gothic_light2_blend.jpg
		blendfunc add
		rgbgen wave sin .4 .4 0 .1
	}
}

textures/gothic_light/gothic_light3_6K
{
	qer_editorimage textures/gothic_light/gothic_light3.jpg
	q3map_lightimage textures/gothic_light/gothic_light2_blend.jpg
	q3map_surfacelight 6000
	surfaceparm nomarks
	q3map_flare flareShader
	{
		map $lightmap
		rgbgen identity
	}
	{
		map textures/gothic_light/gothic_light3.jpg
		rgbgen identity
		blendfunc filter
	}
	{
		map textures/gothic_light/gothic_light2_blend.jpg
		blendfunc add
		rgbgen wave sin .4 .4 0 .1
	}
}

textures/gothic_light/gothic_light3_7K
{
	qer_editorimage textures/gothic_light/gothic_light3.jpg
	q3map_lightimage textures/gothic_light/gothic_light2_blend.jpg
	q3map_surfacelight 7000
	surfaceparm nomarks
	q3map_flare flareShader
	{
		map $lightmap
		rgbgen identity
	}
	{
		map textures/gothic_light/gothic_light3.jpg
		rgbgen identity
		blendfunc filter
	}
	{
		map textures/gothic_light/gothic_light2_blend.jpg
		blendfunc add
		rgbgen wave sin .4 .4 0 .1
	}
}

textures/gothic_light/gothic_light3_8K
{
	qer_editorimage textures/gothic_light/gothic_light3.jpg
	q3map_lightimage textures/gothic_light/gothic_light2_blend.jpg
	q3map_surfacelight 8000
	surfaceparm nomarks
	q3map_flare flareShader
	{
		map $lightmap
		rgbgen identity
	}
	{
		map textures/gothic_light/gothic_light3.jpg
		rgbgen identity
		blendfunc filter
	}
	{
		map textures/gothic_light/gothic_light2_blend.jpg
		blendfunc add
		rgbgen wave sin .4 .4 0 .1
	}
}

textures/gothic_light/gothic_light2_lrg_1k
{
	qer_editorimage textures/gothic_light/gothic_light2.jpg
	q3map_lightimage textures/gothic_light/gothic_light2_blend.jpg
	q3map_surfacelight 1000
	surfaceparm nomarks
	q3map_flare flareShader
	{
		map $lightmap
		rgbgen identity
	}
	{
		map textures/gothic_light/gothic_light2.jpg
		rgbgen identity
		blendfunc filter
	}
	{
		map textures/gothic_light/gothic_light2_blend.jpg
		blendfunc add
		rgbgen wave sin .4 .4 0 .1
	}
}

textures/gothic_light/gothic_light2_lrg_200
{
	qer_editorimage textures/gothic_light/gothic_light2.jpg
	q3map_lightimage textures/gothic_light/gothic_light2_blend.jpg
	q3map_surfacelight 200
	surfaceparm nomarks
	q3map_flare flareShader
	{
		map $lightmap
		rgbgen identity
	}
	{
		map textures/gothic_light/gothic_light2.jpg
		rgbgen identity
		blendfunc filter
	}
	{
		map textures/gothic_light/gothic_light2_blend.jpg
		blendfunc add
		rgbgen wave sin .4 .4 0 .1
	}
}

textures/gothic_light/gothic_light2_lrg_2k
{
	qer_editorimage textures/gothic_light/gothic_light2.jpg
	q3map_lightimage textures/gothic_light/gothic_light2_blend.jpg
	q3map_surfacelight 2000
	surfaceparm nomarks
	q3map_flare flareShader
	{
		map $lightmap
		rgbgen identity
	}
	{
		map textures/gothic_light/gothic_light2.jpg
		rgbgen identity
		blendfunc filter
	}
	{
		map textures/gothic_light/gothic_light2_blend.jpg
		blendfunc add
		rgbgen wave sin .4 .4 0 .1
	}
}

textures/gothic_light/goth_lt2_lrg2k
{
	qer_editorimage textures/gothic_light/gothic_light2.jpg
	q3map_lightimage textures/gothic_light/gothic_light2_blend.jpg
	q3map_surfacelight 2000
	surfaceparm nomarks
	q3map_flare flareShader
	{
		map $lightmap
		rgbgen identity
	}
	{
		map textures/gothic_light/gothic_light2.jpg
		rgbgen identity
		blendfunc filter
	}
	{
		map textures/gothic_light/gothic_light2_blend.jpg
		blendfunc add
		rgbgen wave sin .4 .4 0 .1
	}
}

textures/gothic_light/gothic_light2_lrg_500
{
	qer_editorimage textures/gothic_light/gothic_light2.jpg
	q3map_lightimage textures/gothic_light/gothic_light2_blend.jpg
	q3map_surfacelight 500
	surfaceparm nomarks
	q3map_flare flareShader
	{
		map $lightmap
		rgbgen identity
	}
	{
		map textures/gothic_light/gothic_light2.jpg
		rgbgen identity
		blendfunc filter
	}
	{
		map textures/gothic_light/gothic_light2_blend.jpg
		blendfunc add
		rgbgen wave sin .4 .4 0 .1
	}
}

textures/dsi/cretetrimlight2
{
	qer_editorimage textures/dsi/cretetrimlight2.tga
	q3map_lightimage textures/dsi/cretelighttrim2_glow.tga
	surfaceparm nomarks
	q3map_lightsubdivide 32
	q3map_surfacelight 1000
	{
		map textures/dsi/cretetrimlight2.tga
		rgbGen identity
	}
	{
		map $lightmap 
		blendfunc filter
		tcGen lightmap 
	}
	{
		map textures/dsi/cretetrimlight2_glow.tga
		blendfunc add
	}
}

textures/dsi/cretetrimlight2r
{
	qer_editorimage textures/dsi/cretetrimlight2r.tga
	q3map_lightimage textures/dsi/cretelighttrim2r_glow.tga
	surfaceparm nomarks
	q3map_lightsubdivide 32
	q3map_surfacelight 1000
	{
		map textures/dsi/cretetrimlight2r.tga
		rgbGen identity
	}
	{
		map $lightmap 
		blendfunc filter
		tcGen lightmap 
	}
	{
		map textures/dsi/cretetrimlight2r_glow.tga
		blendfunc add
	}
}

textures/dsi/tlight
{
	qer_editorimage textures/dsi/tlight.tga
	q3map_lightimage textures/dsi/tlight.blend.tga
	surfaceparm nomarks
	q3map_lightsubdivide 32
	q3map_surfacelight 1000
	{
		map textures/dsi/tlight.tga
		rgbGen identity
	}
	{
		map $lightmap 
		blendfunc filter
		tcGen lightmap 
	}
	{
		map textures/dsi/tlight.blend.tga
		blendfunc add
	}
}

textures/dsi/tlightr
{
	qer_editorimage textures/dsi/tlightr.tga
	q3map_lightimage textures/dsi/tlightr.blend.tga
	surfaceparm nomarks
	q3map_lightsubdivide 32
	q3map_surfacelight 1000
	{
		map textures/dsi/tlightr.tga
		rgbGen identity
	}
	{
		map $lightmap 
		blendfunc filter
		tcGen lightmap 
	}
	{
		map textures/dsi/tlightr.blend.tga
		blendfunc add
	}
}
