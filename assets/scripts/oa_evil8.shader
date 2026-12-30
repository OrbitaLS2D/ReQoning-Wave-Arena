// OpenArena 0.8.8 shaders (GNU GPL v2), imported for RWA.
// May replace id Quake 3 shaders of the same name; RWA and Ratmod shaders are kept.

textures/bubctf1/bubctf1_skybox
{
	qer_editorimage textures/bubctf1/bubctf1_view.tga
	surfaceparm noimpact
	surfaceparm nolightmap
	surfaceparm sky
	q3map_lightsubdivide 256
	q3map_surfacelight 42
	q3map_globaltexture
	q3map_sun 0.419608 0.34902 0.270588 210 42 33
	skyParms env/bubctf1/bubctf1 128 -
}

textures/bubctf1/e8_launchpad1
{
	q3map_lightimage textures/bubctf1/e8_launchpad1.blend.png
	surfaceparm nodamage
	q3map_surfacelight 100
	{
		map textures/bubctf1/e8_launchpad1_fx.png
		rgbGen identity
		tcMod scroll 0 3
	}
	{
		map textures/bubctf1/e8_launchpad1.png
		blendfunc blend
		rgbGen identity
	}
	{
		map textures/bubctf1/e8_launchpad1.blend.png
		blendfunc add
		rgbGen wave triangle 0.2 2 1 2 
	}
	{
		map $lightmap 
		blendfunc gl_dst_color gl_one_minus_dst_alpha
		rgbGen identity
		tcGen lightmap 
	}
}

textures/bubctf1/e8_launchpad1r
{
	q3map_lightimage textures/bubctf1/e8_launchpad1.blendr.png
	surfaceparm nodamage
	q3map_surfacelight 100
	{
		map textures/bubctf1/e8_launchpad1_fxr.png
		rgbGen identity
		tcMod scroll 0 3
	}
	{
		map textures/bubctf1/e8_launchpad1r.png
		blendfunc blend
		rgbGen identity
	}
	{
		map textures/bubctf1/e8_launchpad1.blendr.png
		blendfunc add
		rgbGen wave triangle 0.2 2 1 2 
	}
	{
		map $lightmap 
		blendfunc gl_dst_color gl_one_minus_dst_alpha
		rgbGen identity
		tcGen lightmap 
	}
}

textures/bubctf1/e8_jumppad02
{
	q3map_lightimage textures/bubctf1/e8_jumppad02_fx.tga
	surfaceparm nodamage
	polygonoffset
	q3map_surfacelight 200
	{
		map textures/bubctf1/e8_jumppad02.png
		rgbGen identity
	}
	{
		map textures/bubctf1/e8_jumppad02_fx.tga
		blendfunc add
		tcMod rotate 360
		tcMod stretch sin 1 0.8 1 0.4 
	}
	{
		map textures/bubctf1/e8_jumppad02.png
		blendfunc blend
		rgbGen identity
	}
	{
		map $lightmap 
		blendfunc gl_dst_color gl_one_minus_dst_alpha
		rgbGen identity
		tcGen lightmap 
	}
}

textures/bubctf1/e8_jumppad02r
{
	q3map_lightimage textures/bubctf1/e8_jumppad02_fxr.tga
	surfaceparm nodamage
	polygonoffset
	q3map_surfacelight 200
	{
		map textures/bubctf1/e8_jumppad02r.png
		rgbGen identity
	}
	{
		map textures/bubctf1/e8_jumppad02_fxr.tga
		blendfunc add
		tcMod rotate 360
		tcMod stretch sin 1 0.8 1 0.4 
	}
	{
		map textures/bubctf1/e8_jumppad02r.png
		blendfunc blend
		rgbGen identity
	}
	{
		map $lightmap 
		blendfunc gl_dst_color gl_one_minus_dst_alpha
		rgbGen identity
		tcGen lightmap 
	}
}

textures/ctf/blue_telep
{
	q3map_lightimage textures/effects/jumpcircblue.png
	surfaceparm noimpact
	surfaceparm nolightmap
	surfaceparm nomarks
	surfaceparm trans
	cull disable
	q3map_surfacelight 455
	{
		clampmap textures/effects/jumpcircblue.png
		blendfunc add
		tcMod rotate 46
	}
	{
		clampmap textures/effects/jumpcircblue.png
		blendfunc add
		tcMod rotate -80
		tcMod stretch sin 0.6 -0.3 0 0.5 
	}
	{
		clampmap textures/effects/jumpcircblue.png
		blendfunc add
		tcMod rotate -80
		tcMod stretch sin 0.5 0.3 0 0.5 
	}
}

textures/ctf/red_telep
{
	q3map_lightimage textures/effects/jumpcircred.png
	surfaceparm noimpact
	surfaceparm nolightmap
	surfaceparm nomarks
	surfaceparm trans
	cull disable
	q3map_surfacelight 455
	{
		clampmap textures/effects/jumpcircred.png
		blendfunc add
		tcMod rotate 46
	}
	{
		clampmap textures/effects/jumpcircred.png
		blendfunc add
		tcMod rotate -80
		tcMod stretch sin 0.6 -0.3 0 0.5 
	}
	{
		clampmap textures/effects/jumpcircred.png
		blendfunc add
		tcMod rotate -80
		tcMod stretch sin 0.5 0.3 0 0.5 
	}
}

textures/bubctf1/weapfloor_red
{
	cull disable
	{
		clampmap textures/flares/largeglow.png
		blendfunc add
		rgbGen const ( 0.85098 0.701961 0.701961 )
		tcMod rotate -40
	}
	{
		clampmap textures/flares/wide.png
		blendfunc add
		rgbGen const ( 1 0 0 )
		tcMod rotate 42
		tcMod stretch sin 1 0.1 0 1 
	}
}

textures/bubctf1/weapfloor_blue
{
	cull disable
	{
		clampmap textures/flares/largeglow.png
		blendfunc add
		rgbGen const ( 0.705882 0.717647 0.847059 )
		tcMod rotate -40
	}
	{
		clampmap textures/flares/wide.png
		blendfunc add
		rgbGen const ( 0 0 1 )
		tcMod rotate 42
		tcMod stretch sin 1 0.1 0 1 
	}
}

textures/bubctf1/weapfloor_neutral
{
	cull disable
	{
		clampmap textures/flares/largeglow.png
		blendfunc add
		tcMod rotate -40
	}
	{
		clampmap textures/flares/wide.png
		blendfunc add
		tcMod rotate 42
		tcMod stretch sin 1 0.1 0 1 
	}
}

textures/evil8_lights/e8trimlight
{
	qer_editorimage textures/evil8_lights/e8trimlight.tga
	q3map_lightimage textures/evil8_lights/e8trimlight.blend.tga
	surfaceparm nomarks
	q3map_surfacelight 250
	{
		map textures/evil8_lights/e8trimlight.tga
	}
	{
		map $lightmap 
		blendfunc filter
		tcGen lightmap 
	}
	{
		map textures/evil8_lights/e8trimlight.blend.tga
		blendfunc add
	}
}

textures/dsi/weapspawn01
{
	surfaceparm nomarks
	surfaceparm trans
	surfaceparm pointlight
	nopicmip
	polygonoffset
	{
		clampmap textures/dsi/weapspawn01.png
		blendfunc add
		rgbGen Vertex
		tcMod rotate 45
	}
	{
		map textures/dsi/weapspawn01_glow.png
		blendfunc add
		rgbGen Vertex
	}
}

textures/dsi/dsiglass
{
	qer_editorimage textures/dsi/dsiglass.png
	surfaceparm trans
	cull disable
	qer_trans 0.5
	{
		map textures/effects/tinfx.png
		blendfunc add
		rgbGen identity
		tcGen environment 
	}
	{
		map $lightmap 
		blendfunc filter
		rgbGen identity
		tcGen lightmap 
	}
}
