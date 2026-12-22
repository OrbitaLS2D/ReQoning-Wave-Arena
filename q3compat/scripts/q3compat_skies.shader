// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: skies
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/skies/dc_hell
{
	qer_editorimage textures/skies/stars_red.jpg
	surfaceparm noimpact
	surfaceparm nomarks
	surfaceparm nolightmap
	surfaceparm sky
	q3map_sun 1 .77 .77 80 315 70
	q3map_surfacelight 60
	skyParms - 384 -
	{
		map textures/skies/killsky_1.jpg
		tcMod scroll 0.05 .1
		tcMod scale 2 2
		depthWrite
	}
	{
		map textures/skies/killsky_2.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scroll 0.05 0.06
		tcMod scale 3 2
	}
}

textures/skies/gallery_sky
{
	qer_editorimage textures/skies/pjbasesky.tga
	q3map_lightimage textures/skies/topclouds.jpg
	surfaceparm noimpact
	surfaceparm nolightmap
	surfaceparm sky
	q3map_globaltexture
	q3map_lightsubdivide 512
	q3map_sun 0.266383 0.274632 0.358662 250 90 65
	q3map_surfacelight 100
	skyParms - 128 -
	{
		map textures/skies/bluedimclouds.jpg
		tcMod scroll 0.015 0.016
		tcMod scale 3 3
		depthWrite
	}
	{
		map textures/skies/topclouds.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scroll -0.01 -0.012
		tcMod scale 5 5
	}
}

textures/skies/hellredclouds
{
	qer_editorimage textures/skies/redclouds.jpg
	surfaceparm noimpact
	surfaceparm nolightmap
	surfaceparm sky
	q3map_globaltexture
	q3map_lightsubdivide 512
	q3map_sun 5 2 2 60 135 90
	q3map_surfacelight 80
	skyParms - 512 -
	{
		map textures/skies/redclouds.jpg
		tcMod scroll 0.02 0
		tcMod scale 2 2
	}
	{
		map textures/skies/lightningsky8_kc.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scale 10 10
		tcMod scroll .2 .2
	}
	{
		map textures/skies/redcloudsa.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scale 3 3
		tcMod scroll 0.02 0.01
	}
}

textures/skies/hellskybright
{
	qer_editorimage textures/skies/dimclouds.jpg
	surfaceparm noimpact
	surfaceparm nolightmap
	surfaceparm sky
	q3map_sun 4 3 3 80 45 75
	q3map_surfacelight 60
	skyParms - 512 -
	{
		map textures/skies/dimclouds.jpg
		tcMod scroll 0.05 0
		tcMod scale 2 2
		depthWrite
	}
	{
		map textures/skies/redclouds.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scroll 0.05 0.06
		tcMod scale 1 1
	}
}

textures/skies/hellskyteam
{
	qer_editorimage textures/skies/dimclouds.jpg
	surfaceparm noimpact
	surfaceparm nolightmap
	surfaceparm sky
	q3map_sun 5 3 6 40 80 70
	q3map_surfacelight 45
	skyParms - 512 -
	{
		map textures/skies/dimclouds.jpg
		tcMod scroll 0.1 0.1
		tcMod scale 3 2
		depthWrite
	}
	{
		map textures/skies/redcloudsa.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scroll 0.05 0.05
		tcMod scale 3 3
	}
}

textures/skies/jimsky
{
	qer_editorimage textures/skies/pjbasesky.tga
	surfaceparm noimpact
	surfaceparm nolightmap
	surfaceparm sky
	q3map_sun 1 1 1 300 120 75
	q3map_surfacelight 20
	skyParms - 4096 -
	{
		map textures/skies/dimclouds.jpg
		tcMod scroll 0.015 0.016
		tcMod scale 3 3
		depthWrite
	}
	{
		map textures/skies/pjbasesky.tga
		blendFunc GL_ONE GL_ONE
		tcMod scroll -0.01 -0.012
		tcMod scale 5 5
	}
}

textures/skies/kc_dm10sky
{
	qer_editorimage textures/skies/toxicbluesky.jpg
	q3map_lightsubdivide 512
	q3map_globaltexture
	surfaceparm noimpact
	surfaceparm nolightmap
	q3map_sun .5 .6 .8 90 225 55
	q3map_surfacelight 150
	skyParms - 512 -
	{
		map textures/skies/bluedimclouds.jpg
		tcMod scale 3 2
		tcMod scroll 0.15 0.15
	}
	{
		map textures/skies/topclouds.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scale 3 3
		tcMod scroll 0.05 0.05
	}
}

textures/skies/kcbasesky_arena1_sky
{
	qer_editorimage textures/skies/pjbasesky.tga
	surfaceparm noimpact
	surfaceparm nolightmap
	q3map_globaltexture
	q3map_lightsubdivide 256
	q3map_sun 0.266383 0.274632 0.358662 150 60 85
	q3map_surfacelight 500
	skyParms - 512 -
	{
		map textures/skies/dimclouds.jpg
		tcMod scroll 0.01 0.01
		tcMod scale 3 3
		depthWrite
	}
	{
		map textures/skies/pjbasesky.tga
		blendFunc GL_ONE GL_ONE
		tcMod scroll -0.01 -0.01
		tcMod scale 5 5
	}
}

textures/skies/mkc_ctf5sky
{
	qer_editorimage textures/skies/dimclouds.jpg
	surfaceparm noimpact
	surfaceparm nolightmap
	surfaceparm sky
	q3map_sun 0.9 0.8 1.0 70 45 60
	q3map_surfacelight 50
	skyParms - 512 -
	{
		map textures/skies/nightsky.jpg
		tcMod scale 5 8
		tcMod scroll 0.7 0.1
		depthWrite
	}
	{
		map textures/skies/nightsky_nocloud.tga
		blendFunc GL_DST_COLOR GL_ZERO
		tcMod scale 3 5
		tcMod scroll 0.3 0.1
	}
}

textures/skies/mkc_dm4sky
{
	qer_editorimage textures/skies/dimclouds.jpg
	surfaceparm noimpact
	surfaceparm nolightmap
	surfaceparm sky
	q3map_sun 0.9 0.8 1 25 135 60
	q3map_surfacelight 80
	skyParms - 512 -
	{
		map textures/skies/nightsky.jpg
		tcMod scale 5 8
		tcMod scroll 0.7 0.1
		depthWrite
	}
	{
		map textures/skies/redclouds.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		tcMod scale 3 5
		tcMod scroll 0.3 0.1
	}
}

textures/skies/mkc_sky
{
	qer_editorimage textures/skies/pjbasesky.tga
	surfaceparm noimpact
	surfaceparm nolightmap
	q3map_sun 0.266383 0.274632 0.358662 150 60 80
	q3map_surfacelight 700
	skyParms - 256 -
	{
		map textures/skies/dimclouds.jpg
		tcMod scroll 0.01 0.01
		tcMod scale 3 3
		depthWrite
	}
	{
		map textures/skies/pjbasesky.tga
		blendFunc GL_ONE GL_ONE
		tcMod scroll -0.01 -0.01
		tcMod scale 5 5
	}
}

textures/skies/nightsky_nocloud
{
	qer_editorimage textures/skies/nightsky_nocloud.tga
	surfaceparm sky
	surfaceparm noimpact
	q3map_surfacelight 350
	surfaceparm nolightmap
	skyParms env/xnight2 512 -
}

textures/skies/nightsky_nocloud_100
{
	qer_editorimage textures/skies/nightsky_nocloud.tga
	surfaceparm sky
	surfaceparm noimpact
	q3map_sun 1 1 1 100 -41 58
	q3map_surfacelight 300
	surfaceparm nolightmap
	skyParms env/xnight2 512 -
}

textures/skies/nightsky_nocloud_1000
{
	qer_editorimage textures/skies/nightsky_nocloud.tga
	surfaceparm sky
	surfaceparm noimpact
	q3map_surfacelight 1000
	surfaceparm nolightmap
	skyParms env/xnight2 512 -
}

textures/skies/nightsky_nocloud_200
{
	qer_editorimage textures/skies/nightsky_nocloud.tga
	surfaceparm sky
	surfaceparm noimpact
	q3map_surfacelight 200
	surfaceparm nolightmap
	skyParms env/xnight2 512 -
}

textures/skies/nightsky_nocloud_400
{
	qer_editorimage textures/skies/nightsky_nocloud.tga
	surfaceparm sky
	surfaceparm noimpact
	q3map_surfacelight 400
	surfaceparm nolightmap
	skyParms env/xnight2 512 -
}

textures/skies/nightsky_nocloud_500
{
	qer_editorimage textures/skies/nightsky_nocloud.tga
	surfaceparm sky
	surfaceparm noimpact
	q3map_surfacelight 500
	surfaceparm nolightmap
	skyParms env/xnight2 512 -
}

textures/skies/nightsky_nocloud_600
{
	qer_editorimage textures/skies/nightsky_nocloud.tga
	surfaceparm sky
	surfaceparm noimpact
	q3map_surfacelight 600
	surfaceparm nolightmap
	skyParms env/xnight2 512 -
}

textures/skies/nightsky_xian_dm15
{
	qer_editorimage textures/skies/nightsky_nocloud.tga
	surfaceparm nolightmap
	surfaceparm sky
	surfaceparm noimpact
	q3map_surfacelight 900
	q3map_sun 1 1 1 100 -58 58
	skyParms env/xnight2 - -
}

textures/skies/nightsky_xian_dm2
{
	qer_editorimage textures/skies/nightsky_nocloud.tga
	surfaceparm sky
	surfaceparm noimpact
	surfaceparm nolightmap
	q3map_surfacelight 200
	q3map_sun 1 1 1 100 -41 58
	skyParms env/xnight2 512 -
}

textures/skies/nightsky_xian_dm3
{
	qer_editorimage textures/skies/nightsky_nocloud.tga
	surfaceparm sky
	surfaceparm noimpact
	surfaceparm nolightmap
	q3map_surfacelight 500
	q3map_sun 1 1 1 100 -41 58
	skyParms env/xnight2 512 -
}

textures/skies/nightsky_xian_dm4
{
	qer_editorimage textures/skies/nightsky_nocloud.tga
	surfaceparm sky
	surfaceparm noimpact
	surfaceparm nolightmap
	q3map_sun 1 1 1 80 -41 58
	q3map_surfacelight 50
	skyParms env/xnight2 - -
}

textures/skies/pj_arena2sky
{
	qer_editorimage textures/skies/pjbasesky.tga
	surfaceparm noimpact
	surfaceparm nolightmap
	q3map_globaltexture
	q3map_lightsubdivide 512
	q3map_sun 0.266383 0.274632 0.358662 100 350 55
	q3map_surfacelight 100
	skyParms - 200 -
	{
		map textures/skies/dimclouds.jpg
		tcMod scroll 0.015 0.016
		tcMod scale 3 3
		depthWrite
	}
	{
		map textures/skies/pjbasesky.tga
		blendFunc GL_ONE GL_ONE
		tcMod scroll -0.01 -0.012
		tcMod scale 5 5
	}
}

textures/skies/pj_ctf1sky
{
	qer_editorimage textures/skies/pjbasesky.tga
	surfaceparm noimpact
	surfaceparm nolightmap
	q3map_globaltexture
	q3map_lightsubdivide 512
	q3map_sun 0.266383 0.274632 0.358662 100 350 75
	q3map_surfacelight 150
	skyParms - 200 -
	{
		map textures/skies/dimclouds.jpg
		tcMod scroll 0.015 0.016
		tcMod scale 3 3
		depthWrite
	}
	{
		map textures/skies/pjbasesky.tga
		blendFunc GL_ONE GL_ONE
		tcMod scroll -0.01 -0.012
		tcMod scale 5 5
	}
}

textures/skies/proto_sky
{
	qer_editorimage textures/skies/proto_sky.jpg
	surfaceparm noimpact
	surfaceparm nolightmap
	surfaceparm sky
	skyParms - 512 -
	q3map_surfacelight 30
	q3map_sun .473 .243 .314 30 35 78
	skyParms - 512 -
	{
		map textures/skies/proto_sky.jpg
		tcMod scroll .02 .04
		tcMod scale 3 4
		depthWrite
	}
	{
		map textures/skies/proto_sky2.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scroll 0.005 0.005
		tcMod scale 3 3
	}
}

textures/skies/raster_test_sun
{
	qer_editorimage textures/skies/dimclouds.jpg
	surfaceparm noimpact
	surfaceparm nolightmap
	surfaceparm sky
	q3map_sun 1.0 1.0 1.0 70 0 90
	q3map_surfacelight 50
	skyParms - 512 -
	{
		map textures/skies/nightsky.jpg
		tcMod scale 5 8
		tcMod scroll 0.7 0.1
		depthWrite
	}
	{
		map textures/skies/nightsky_nocloud.tga
		blendFunc GL_DST_COLOR GL_ZERO
		tcMod scale 3 5
		tcMod scroll 0.3 0.1
	}
}

textures/skies/space_holder
{
	qer_editorimage textures/skies/space_holder.jpg
	surfaceparm noimpact
	surfaceparm nolightmap
	skyParms env/space1 512 -
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/skies/space_holder.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/skies/stars_arena7
{
	qer_editorimage textures/skies/stars.jpg
	surfaceparm sky
	surfaceparm noimpact
	surfaceparm nolightmap
	q3map_surfacelight 10
	q3map_sun .6 .6 .6 30 35 78
	skyParms env/black - -
}

textures/skies/tim_dm14
{
	qer_editorimage textures/skies/stars.jpg
	surfaceparm noimpact
	surfaceparm nomarks
	surfaceparm nolightmap
	surfaceparm sky
	q3map_sun 3 2 2 90 314 60
	q3map_surfacelight 80
	skyParms - 512 -
	{
		map textures/skies/killsky_1.jpg
		tcMod scroll 0.05 .1
		tcMod scale 2 2
		depthWrite
	}
	{
		map textures/skies/killsky_2.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scroll 0.05 0.06
		tcMod scale 3 2
	}
}

textures/skies/tim_mpctf1
{
	qer_editorimage textures/skies/toxicbluesky.jpg
	surfaceparm noimpact
	surfaceparm nolightmap
	surfaceparm sky
	q3map_sun .5 .6 .8 100 225 80
	q3map_surfacelight 130
	skyParms - 512 -
	{
		map textures/skies/bluedimclouds.jpg
		tcMod scale 3 2
		tcMod scroll 0.15 0.15
		depthWrite
	}
	{
		map textures/skies/topclouds.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scale 3 3
		tcMod scroll 0.05 0.05
	}
}

textures/skies/toxicsky
{
	qer_editorimage textures/skies/toxicsky.jpg
	surfaceparm noimpact
	surfaceparm nolightmap
	surfaceparm sky
	q3map_surfacelight 80
	q3map_sun 1 1 0.5 100 30 60
	skyParms - 512 -
	{
		map textures/skies/inteldimclouds.jpg
		tcMod scroll 0.1 0.1
		tcMod scale 3 2
		depthWrite
	}
	{
		map textures/skies/intelredclouds.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scroll 0.05 0.05
		tcMod scale 3 3
	}
}

textures/skies/toxicskytim_ctf1
{
	qer_editorimage textures/skies/toxicsky.jpg
	surfaceparm noimpact
	surfaceparm nolightmap
	surfaceparm sky
	q3map_sun 1 1 0.5 90 70 40
	q3map_surfacelight 120
	skyParms - 512 -
	{
		map textures/skies/inteldimclouds.jpg
		tcMod scale 3 2
		tcMod scroll 0.15 0.15
		depthWrite
	}
	{
		map textures/skies/intelredclouds.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scale 3 3
		tcMod scroll 0.05 0.05
	}
}

textures/skies/toxicskytim_dm3
{
	qer_editorimage textures/skies/toxicsky.jpg
	surfaceparm noimpact
	surfaceparm nolightmap
	surfaceparm sky
	skyParms - 512 -
	q3map_surfacelight 80
	q3map_sun 1 1 0.5 100 30 60
	skyParms - 512 -
	{
		map textures/skies/inteldimclouds.jpg
		tcMod scroll 0.1 0.1
		tcMod scale 3 2
		depthWrite
	}
	{
		map textures/skies/intelredclouds.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scroll 0.05 0.05
		tcMod scale 3 3
	}
}

textures/skies/toxicskytim_dm4
{
	qer_editorimage textures/skies/toxicsky.jpg
	surfaceparm noimpact
	surfaceparm nolightmap
	surfaceparm sky
	q3map_sun 1 1 0.5 90 120 75
	q3map_surfacelight 80
	skyParms - 512 -
	{
		map textures/skies/inteldimclouds.jpg
		tcMod scale 3 2
		tcMod scroll 0.15 0.15
		depthWrite
	}
	{
		map textures/skies/intelredclouds.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scale 3 3
		tcMod scroll 0.05 0.05
	}
}

textures/skies/xblacksky
{
	qer_editorimage textures/skies/blacksky.jpg
	surfaceparm noimpact
	surfaceparm nolightmap
	surfaceparm sky
	q3map_surfacelight 300
	q3map_lightsubdivide 512
	q3map_sun 1 1 1 32 45 90
	{
		map gfx/colors/black.jpg
	}
}

textures/skies/xnightsky
{
	qer_editorimage textures/skies/xnightsky.jpg
	surfaceparm sky
	surfaceparm noimpact
	surfaceparm nolightmap
	surfaceparm sky
	q3map_sun 1 1 1 100 -41 58
	q3map_surfacelight 300
	skyParms env/xnight2 512 -
	{
		map env/xnightsky4.jpg
		tcMod scroll 0.005 0.002
		tcMod scale 12 18
		blendFunc GL_ONE GL_ONE
	}
	{
		map env/xnightsky3.jpg
		tcMod scroll 0.001 0.003
		tcMod scale 6 10
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/skies/xnightsky_600
{
	qer_editorimage textures/skies/xnightsky.jpg
	surfaceparm sky
	surfaceparm noimpact
	surfaceparm nolightmap
	q3map_surfacelight 600
	skyParms env/xnight2 512 -
	{
		map env/xnightsky.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scroll 0.010 0.010
		tcMod scale 10 10
	}
	{
		map env/xnightsky1.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		tcMod scroll 0.010 0.007
		tcMod scale 10 10
	}
}

textures/skies/xproto_sky
{
	qer_editorimage textures/skies/proto_sky.jpg
	surfaceparm noimpact
	surfaceparm nolightmap
	surfaceparm sky
	skyParms - 512 -
	q3map_surfacelight 450
	q3map_sun .473 .243 .314 30 35 78
	skyParms - 512 -
	{
		map textures/skies/proto_sky.jpg
		tcMod scroll .02 .04
		tcMod scale 3 4
		depthWrite
	}
	{
		map textures/skies/proto_sky2.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scroll 0.005 0.005
		tcMod scale 3 3
	}
}

textures/skies/xproto_sky2
{
	qer_editorimage textures/skies/proto_sky.jpg
	surfaceparm noimpact
	surfaceparm nolightmap
	surfaceparm sky
	skyParms - 512 -
	q3map_surfacelight 200
	q3map_sun .473 .243 .314 30 35 87
	skyParms - 512 -
	{
		map textures/skies/proto_sky.jpg
		tcMod scroll .02 .04
		tcMod scale 3 4
		depthWrite
	}
	{
		map textures/skies/proto_sky2.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scroll 0.005 0.005
		tcMod scale 3 3
	}
}

textures/skies/xtoxicsky_90_60
{
	qer_editorimage textures/skies/toxicsky.jpg
	surfaceparm noimpact
	surfaceparm nolightmap
	surfaceparm sky
	q3map_surfacelight 80
	q3map_sun 1 1 0.5 200 160 70
	{
		map textures/skies/inteldimclouds.jpg
		tcMod scroll 0.1 0.1
		tcMod scale 3 2
		depthWrite
	}
	{
		map textures/skies/intelredclouds.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scroll 0.05 0.05
		tcMod scale 3 3
	}
}

textures/skies/xtoxicsky_ctf
{
	qer_editorimage textures/skies/toxicsky.jpg
	surfaceparm noimpact
	surfaceparm nolightmap
	surfaceparm sky
	q3map_surfacelight 500
	q3map_sun 1 1 0.5 150 30 60
	skyParms - 512 -
	{
		map textures/skies/inteldimclouds.jpg
		tcMod scroll 0.1 0.1
		tcMod scale 3 2
		depthWrite
	}
	{
		map textures/skies/intelredclouds.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scroll 0.05 0.05
		tcMod scale 3 3
	}
}

textures/skies/xtoxicsky_dm14
{
	qer_editorimage textures/skies/toxicsky.jpg
	surfaceparm noimpact
	surfaceparm nolightmap
	surfaceparm sky
	q3map_surfacelight 800
	q3map_sun 1 1 0.85 100 90 90
	skyParms - 512 -
	{
		map textures/skies/inteldimclouds.jpg
		tcMod scroll 0.1 0.1
		tcMod scale 3 2
		depthWrite
	}
	{
		map textures/skies/intelredclouds.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scroll 0.05 0.05
		tcMod scale 3 3
	}
}

textures/skies/xtoxicsky_dm3
{
	qer_editorimage textures/skies/toxicsky.jpg
	surfaceparm noimpact
	surfaceparm nolightmap
	surfaceparm sky
	q3map_surfacelight 400
	q3map_sun 1 1 0.5 150 30 60
	skyParms - 512 -
	{
		map textures/skies/inteldimclouds.jpg
		tcMod scroll 0.1 0.1
		tcMod scale 3 2
		depthWrite
	}
	{
		map textures/skies/intelredclouds.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scroll 0.05 0.05
		tcMod scale 3 3
	}
}

textures/skies/xtoxicsky_dm4
{
	qer_editorimage textures/skies/toxicsky.jpg
	surfaceparm noimpact
	surfaceparm nolightmap
	surfaceparm sky
	q3map_surfacelight 80
	q3map_sun 1 1 0.95 50 40 90
	{
		map textures/skies/inteldimclouds.jpg
		tcMod scroll 0.1 0.1
		tcMod scale 3 2
		depthWrite
	}
	{
		map textures/skies/intelredclouds.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scroll 0.05 0.05
		tcMod scale 3 3
	}
}

textures/skies/xtoxicsky_newctf1
{
	qer_editorimage textures/skies/toxicsky.jpg
	surfaceparm noimpact
	surfaceparm nolightmap
	surfaceparm sky
	q3map_surfacelight 200
	q3map_sun 1 1 0.5 150 30 85
	skyParms - 512 -
	{
		map textures/skies/inteldimclouds.jpg
		tcMod scroll 0.1 0.1
		tcMod scale 3 2
		depthWrite
	}
	{
		map textures/skies/intelredclouds.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scroll 0.05 0.05
		tcMod scale 3 3
	}
}
