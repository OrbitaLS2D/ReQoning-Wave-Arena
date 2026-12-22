// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: jk_tourney1
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/jk_tourney1/jk_bluemetal3b_trans
{
	qer_editorimage textures/jk_tourney1/jk_bluemetal3b_trans.jpg
	surfaceparm nonsolid
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/jk_tourney1/jk_bluemetal3b_trans.jpg
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/jk_tourney1/jk_bouncepad_floor1
{
	qer_editorimage textures/jk_tourney1/jk_bouncepad_floor1.jpg
	surfaceparm nodamage
	q3map_lightimage textures/jk_tourney1/jk_jumppadsmall.jpg
	q3map_surfacelight 400
	{
		map textures/jk_tourney1/jk_bouncepad_floor1.jpg
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		map textures/jk_tourney1/jk_bouncepad_layer1.jpg
		blendFunc gl_one gl_one
		rgbGen wave sin .5 .5 0 1.5
	}
	{
		clampMap textures/jk_tourney1/jk_jumppadsmall.jpg
		blendFunc gl_one gl_one
		tcMod stretch sin 1.2 .8 0 1.5
		rgbGen wave square .5 .5 .25 1.5
	}
}

textures/jk_tourney1/jk_q3redflag
{
	qer_editorimage textures/jk_tourney1/jk_q3redflag.tga
	cull disable
	surfaceparm alphashadow
	surfaceparm trans
	surfaceparm nomarks
	tessSize 64
	deformVertexes wave 30 sin 0 3 0 .2
	deformVertexes wave 100 sin 0 3 0 .7
	{
		map textures/jk_tourney1/jk_q3redflag.tga
		alphaFunc GE128
		depthWrite
		rgbGen vertex
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc filter
		depthFunc equal
	}
}

textures/jk_tourney1/jk_t1fog_test
{
	qer_editorimage textures/jk_tourney1/jk_t1fog_test.tga
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm fog
	surfaceparm nodrop
	surfaceparm nolightmap
	fogParms ( .85 .10 .01 ) 980
	{
		map textures/jk_tourney1/jkt1_fogcloud3_test.jpg
		blendFunc gl_dst_color gl_zero
		tcMod scale -.05 -.05
		tcMod scroll .01 -.01
		rgbGen identity
	}
	{
		map textures/jk_tourney1/jkt1_fogcloud3_test.jpg
		blendFunc gl_dst_color gl_zero
		tcMod scale .05 .05
		tcMod scroll .01 -.01
		rgbGen identity
	}
}

textures/jk_tourney1/jk_toxicsky_dm1
{
	qer_editorimage textures/jk_tourney1/jk_toxicsky_dm1.jpg
	surfaceparm noimpact
	surfaceparm nolightmap
	surfaceparm sky
	q3map_lightsubdivide 512
	q3map_surfacelight 280
	q3map_sun 1 1 0.5 110 90 70
	skyParms - 256 -
	{
		map textures/jk_tourney1/jk_inteldimclouds.jpg
		tcMod scroll 0.03 0.03
		tcMod scale 3 2
		depthWrite
	}
	{
		map textures/jk_tourney1/jk_intelredclouds.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scroll 0.01 0.01
		tcMod scale 3 3
	}
}

textures/jk_tourney1/jkt1_q3abanner
{
	qer_editorimage textures/jk_tourney1/jkt1_q3abanner.jpg
	q3map_lightimage textures/jk_tourney1/ss_jkt1_golgothabanner.jpg
	q3map_surfacelight 100
	{
		animMap 0.40 textures/jk_tourney1/jkt1_q3abanner.jpg textures/jk_tourney1/ss_jkt1_golgothabanner.jpg textures/jk_tourney1/jkt1_powzerbanner.jpg
		rgbGen wave square 0 3 0 .40
	}
	{
		map textures/base_wall/comp3text.jpg
		blendFunc add
		rgbGen identity
		tcMod scroll 3 3
	}
	{
		map textures/base_wall/comp3textb.jpg
		blendFunc add
		rgbGen identity
		tcMod scroll 3 3
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		map $lightmap
		tcGen environment
		tcMod scale .5 .5
		rgbGen wave sin .25 0 0 0
		blendFunc add
	}
}

textures/jk_tourney1/runway_dblue
{
	qer_editorimage textures/jk_tourney1/runway_dblue.tga
	q3map_lightimage textures/jk_tourney1/runway_glow_dblue.jpg
	surfaceparm nomarks
	q3map_surfacelight 400
	{
		map textures/jk_tourney1/runway_glow_dblue.jpg
		tcMod scale 1 .25
		rgbGen wave square -1 2 .5 8
		tcMod scroll 0 .5
	}
	{
		map textures/jk_tourney1/runway_dblue.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc filter
	}
	{
		map textures/jk_tourney1/runwayb_dblue.jpg
		blendFunc add
		rgbGen identity
	}
}
