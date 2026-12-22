// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: base_light
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/base_light/baslt3_1_2k
{
	qer_editorimage textures/base_light/baslt3_1.jpg
	surfaceparm nomarks
	q3map_surfacelight 2000
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_light/baslt3_1.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_light/baslt3_1.blend.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/base_light/border11light
{
	qer_editorimage textures/base_light/border11light.jpg
	q3map_surfacelight 500
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_light/border11light.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_light/border11light.blend.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/base_light/border11light_300
{
	qer_editorimage textures/base_light/border11light.jpg
	q3map_lightimage textures/base_light/border11light.blend.jpg
	q3map_surfacelight 235
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_light/border11light.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_light/border11light.blend.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/base_light/btactmach0
{
	qer_editorimage textures/base_light/btactmach0.jpg
	q3map_surfacelight 1000
	light 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_light/btactmach0.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_light/btactmach0.blend.jpg
		rgbGen wave sin 0.5 0.5 0 .2
		blendFunc GL_ONE GL_ONE
	}
}

textures/base_light/ceil1_2
{
	qer_editorimage textures/base_light/ceil1_2.jpg
	surfaceparm nomarks
	q3map_surfacelight 10000
	light 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_light/ceil1_2.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_light/ceil1_2.blend.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/base_light/ceil1_26
{
	qer_editorimage textures/base_light/ceil1_26.jpg
	surfaceparm nomarks
	q3map_surfacelight 10000
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_light/ceil1_26.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/base_light/ceil1_28
{
	qer_editorimage textures/base_light/ceil1_28.jpg
	surfaceparm nomarks
	q3map_surfacelight 10000
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_light/ceil1_28.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/base_light/ceil1_3
{
	qer_editorimage textures/base_light/ceil1_3.jpg
	surfaceparm nomarks
	q3map_surfacelight 10000
	light 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_light/ceil1_3.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_light/ceil1_3.blend.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/base_light/ceil1_31
{
	qer_editorimage textures/base_light/ceil1_31.jpg
	surfaceparm nomarks
	q3map_surfacelight 10000
	light 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_light/ceil1_31.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_light/ceil1_31.blend.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/base_light/ceil1_32
{
	qer_editorimage textures/base_light/ceil1_32.jpg
	surfaceparm nomarks
	q3map_surfacelight 10000
	light 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_light/ceil1_32.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_light/ceil1_32.blend.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/base_light/ceil1_33
{
	qer_editorimage textures/base_light/ceil1_33.jpg
	surfaceparm nomarks
	q3map_surfacelight 10000
	light 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_light/ceil1_33.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_light/ceil1_33.blend.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/base_light/ceil1_34_10ktrans
{
	qer_editorimage textures/base_light/ceil1_34.tga
	surfaceparm nomarks
	q3map_surfacelight 10000
	light 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_light/ceil1_34.tga
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_light/ceil1_34.blend.tga
		blendFunc GL_ONE GL_ONE
	}
}

textures/base_light/ceil1_35
{
	qer_editorimage textures/base_light/ceil1_35.jpg
	surfaceparm nomarks
	q3map_surfacelight 10000
	light 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_light/ceil1_35.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_light/ceil1_35.blend.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/base_light/ceil1_6
{
	qer_editorimage textures/base_light/ceil1_6.jpg
	surfaceparm nomarks
	q3map_surfacelight 10000
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_light/ceil1_6.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/base_light/cornerlight
{
	qer_editorimage textures/base_light/cornerlight.tga
	q3map_lightimage textures/base_light/cornerlight.glow.jpg
	surfaceparm nomarks
	q3map_surfacelight 2500
	{
		map textures/base_light/cornerlight.tga
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc gl_dst_color gl_zero
		rgbGen identity
	}
	{
		map textures/base_light/cornerlight.glow.jpg
		blendFunc GL_one gl_one
		rgbGen wave sawtooth .6 .1 0 7
	}
}

textures/base_light/dm18twr
{
	qer_editorimage textures/base_light/dm18twr.tga
	q3map_lightimage textures/base_light/dm18twr_glow.jpg
	surfaceparm nomarks
	q3map_surfacelight 4000
	light 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_light/dm18twr.tga
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		rgbGen identity
		alphaGen lightingSpecular
	}
	{
		map textures/base_light/dm18twr_glow.jpg
		blendFunc add
		rgbGen wave sin .575 .025 0 10
	}
}

textures/base_light/dm18twr_1k
{
	qer_editorimage textures/base_light/dm18twr.tga
	q3map_lightimage textures/base_light/dm18twr_glow.jpg
	surfaceparm nomarks
	q3map_surfacelight 1000
	light 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_light/dm18twr.tga
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		rgbGen identity
		alphaGen lightingSpecular
	}
	{
		map textures/base_light/dm18twr_glow.jpg
		blendFunc add
		rgbGen wave sin .575 .025 0 10
	}
}

textures/base_light/dm18twr_2k
{
	qer_editorimage textures/base_light/dm18twr.tga
	q3map_lightimage textures/base_light/dm18twr_glow.jpg
	surfaceparm nomarks
	q3map_surfacelight 2000
	light 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_light/dm18twr.tga
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		rgbGen identity
		alphaGen lightingSpecular
	}
	{
		map textures/base_light/dm18twr_glow.jpg
		blendFunc add
		rgbGen wave sin .575 .025 0 10
	}
}

textures/base_light/dm18twr_3k
{
	qer_editorimage textures/base_light/dm18twr.tga
	q3map_lightimage textures/base_light/dm18twr_glow.jpg
	surfaceparm nomarks
	q3map_surfacelight 3000
	light 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_light/dm18twr.tga
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		rgbGen identity
		alphaGen lightingSpecular
	}
	{
		map textures/base_light/dm18twr_glow.jpg
		blendFunc add
		rgbGen wave sin .575 .025 0 10
	}
}

textures/base_light/invisi_light1
{
	qer_editorimage textures/base_light/ceil1_30.tga
	qer_trans 50
	surfaceparm nomarks
	q3map_surfacelight 50000
	light 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_light/invisi_light1.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/base_light/jaildr01_3
{
	qer_editorimage textures/base_light/jaildr01_3.jpg
	surfaceparm nomarks
	q3map_surfacelight 1000
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_light/jaildr01_3.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_light/jaildr01_3.blend.jpg
		rgbGen wave sin 0.5 0.5 1 1
		blendFunc GL_ONE GL_ONE
	}
}

textures/base_light/jaildr02_3
{
	qer_editorimage textures/base_light/jaildr02_3.jpg
	surfaceparm nomarks
	q3map_surfacelight 1000
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_light/jaildr02_3.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_light/jaildr02_3.blend.jpg
		rgbGen wave sin 0.5 0.5 1 1
		blendFunc GL_ONE GL_ONE
	}
}

textures/base_light/jaildr03_1
{
	qer_editorimage textures/base_light/jaildr03_1.jpg
	surfaceparm nomarks
	q3map_surfacelight 1000
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_light/jaildr03_1.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_light/jaildr03_1.jpg
		rgbGen wave sin 0.5 0.5 1 1
		blendFunc GL_ONE GL_ONE
	}
}

textures/base_light/jaildr2_3
{
	qer_editorimage textures/base_light/jaildr2_3.jpg
	surfaceparm nomarks
	q3map_surfacelight 1000
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_light/jaildr2_3.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_light/jaildr2_3.blend.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/base_light/light3b_2500
{
	qer_editorimage textures/base_light/light3b.jpg
	light 1
	surfaceparm nomarks
	q3map_surfacelight 2500
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_light/light3b.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_light/light3b.blend.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/base_light/light4_2500
{
	qer_editorimage textures/base_light/light4.jpg
	light 1
	surfaceparm nomarks
	q3map_surfacelight 2500
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_light/light4.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_light/light4.blend.jpg
		rgbGen wave sin 0.5 0.5 0 3
		blendFunc GL_ONE GL_ONE
	}
}

textures/base_light/light6_2500
{
	qer_editorimage textures/base_light/light6.jpg
	light 1
	surfaceparm nomarks
	q3map_surfacelight 2500
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_light/light6.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_light/light6.blend.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/base_light/lightflare_500
{
	qer_editorimage textures/base_light/light_flare.jpg
	deformVertexes autoSprite
	q3map_surfacelight 500
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap
	cull none
	{
		map textures/base_light/light_flare.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/base_light/lightflare_wht500
{
	qer_editorimage textures/base_light/light_flare.jpg
	q3map_lightimage textures/base_light/light1.blend.jpg
	deformVertexes autoSprite
	q3map_surfacelight 500
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap
	cull none
	{
		map textures/base_light/light_flare.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/base_light/lt6_2500
{
	qer_editorimage textures/base_light/light6.jpg
	light 1
	surfaceparm nomarks
	q3map_surfacelight 2500
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_light/light6.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_light/light6.blend.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/base_light/lt6_2p5k
{
	qer_editorimage textures/base_light/light6.jpg
	light 1
	surfaceparm nomarks
	q3map_surfacelight 5000
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_light/light6.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_light/light6.blend.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/base_light/pj_wstlt1_3k
{
	qer_editorimage textures/base_light/wstlt1_5.jpg
	q3map_lightimage textures/base_light/wstlt1_5.blend.jpg
	q3map_surfacelight 3000
	surfaceparm nomarks
	light 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_light/wstlt1_5.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_light/wstlt1_5.blend.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/base_light/pjceil1_39_1k
{
	qer_editorimage textures/base_light/ceil1_39.tga
	surfaceparm nomarks
	q3map_surfacelight 1000
	light 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_light/ceil1_39.tga
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_light/ceil1_39.blend.tga
		blendFunc GL_ONE GL_ONE
	}
}

textures/base_light/pjceil1_39_1p5k
{
	qer_editorimage textures/base_light/ceil1_39.tga
	surfaceparm nomarks
	q3map_surfacelight 1500
	light 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_light/ceil1_39.tga
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_light/ceil1_39.blend.tga
		blendFunc GL_ONE GL_ONE
	}
}

textures/base_light/proto_bulb
{
	qer_editorimage textures/base_light/proto_bulb.jpg
	deformVertexes autoSprite2
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap
	cull none
	{
		map textures/base_light/proto_bulb.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/base_light/proto_lightgreen
{
	qer_editorimage textures/base_light/proto_lightgreen.jpg
	q3map_lightimage textures/base_light/proto_lightgreen.jpg
	surfaceparm nomarks
	q3map_surfacelight 300
	light 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_light/proto_lightgreen.jpg
		blendFunc filter
		rgbGen identity
	}
	{
		map textures/base_light/proto_lightgreen.jpg
		blendFunc add
	}
}

textures/base_light/s_proto_light
{
	qer_editorimage textures/base_light/s_proto_light.jpg
	q3map_lightimage textures/base_light/s_proto_lightmap.jpg
	surfaceparm nomarks
	q3map_surfacelight 100
	light 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_light/proto_light.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_light/proto_lightmap.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin .5 0.5 1 .1
	}
	{
		map textures/base_light/proto_light2.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave triangle 1 5 1 3
	}
	{
		map textures/base_light/proto_light2.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scale -1 -1
		rgbGen wave triangle 1 2 0 7
	}
}

textures/base_light/shi
{
	qer_editorimage textures/base_light/shi.jpg
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap
	cull disable
	{
		map textures/base_light/shi.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scale .5 .5
		rgbGen wave triangle 1 5.1 1 3
	}
	{
		map textures/base_light/shi.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scale .5 .5
		rgbGen wave triangle 1 2 0 7.3
	}
}

textures/base_light/steedmetallight
{
	qer_editorimage textures/base_light/steedmetallight.jpg
	q3map_surfacelight 2000
	light 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_light/steedmetallight.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_light/steedmetallight.blend.jpg
		rgbGen wave sin 0.5 0.5 0 .2
		blendFunc GL_ONE GL_ONE
	}
}

textures/base_light/tlight05
{
	qer_editorimage textures/base_light/tlight05.jpg
	surfaceparm nomarks
	q3map_surfacelight 5000
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_light/tlight05.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/base_light/wstlt1_5
{
	qer_editorimage textures/base_light/wstlt1_5.jpg
	q3map_surfacelight 2000
	surfaceparm nomarks
	light 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_light/wstlt1_5.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_light/wstlt1_5.blend.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/base_light/wsupprt1_12h
{
	qer_editorimage textures/base_light/wsupprt1_12h.jpg
	surfaceparm nomarks
	q3map_surfacelight 1000
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_light/wsupprt1_12h.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_light/wsupprt1_12h.blend.jpg
		rgbGen wave sin 0.5 0.5 1 1
		blendFunc GL_ONE GL_ONE
	}
}

textures/base_light/x_proto_light
{
	qer_editorimage textures/base_light/s_proto_light.jpg
	q3map_lightimage textures/base_light/s_proto_lightmap.jpg
	surfaceparm nomarks
	q3map_surfacelight 100
	light 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_light/proto_light.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}
