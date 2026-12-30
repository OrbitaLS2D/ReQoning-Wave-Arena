// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: proto2
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/proto2/5_dcl
{
	qer_editorimage textures/proto2/5_dcl.tga
	surfaceparm pointlight
	surfaceparm alphashadow
	surfaceparm nomarks
	cull none
	{
		map textures/proto2/5_dcl.tga
		blendFunc add
		depthWrite
		rgbGen vertex
	}
}

textures/proto2/barbedwire
{
	qer_editorimage textures/proto2/barbedwire.tga
	surfaceparm pointlight
	surfaceparm trans
	surfaceparm alphashadow
	deformVertexes autoSprite2
	cull twosided
	{
		map textures/proto2/barbedwire.tga
		blendFunc Blend
		rgbGen vertex
	}
}

textures/proto2/black
{
	qer_editorimage textures/effects2/black.tga
	surfaceparm nolightmap
	{
		map textures/effects2/black.tga
		rgbGen vertex
	}
}

textures/proto2/blueflag
{
	qer_editorimage textures/proto2/blueflag.tga
	surfaceparm trans
	surfaceparm nolightmap
	nopicmip
	{
		map textures/proto2/blueflag.tga
		alphaFunc GE128
	}
}

textures/proto2/blueob
{
	qer_editorimage textures/proto2/blueob.tga
	surfaceparm trans
	surfaceparm nolightmap
	nopicmip
	{
		map textures/proto2/blueob.tga
		alphaFunc GE128
	}
}

textures/proto2/bluetrim01
{
	qer_editorimage textures/proto2/bluetrim01.tga
	{
		map textures/effects2/envmap_blu.png
		blendFunc GL_ONE GL_ZERO
		tcMod scale .025 .05
		tcMod Scroll .005 .04
		rgbGen identity
	}
	{
		map textures/proto2/bluetrim01.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/proto2/bsbluelight_off
{
	qer_editorimage textures/proto2/bluelight_off.tga
	{
		map textures/proto2/bluelight_off.tga
		rgbGen identity
	}
}

textures/proto2/bsbluelight_on
{
	qer_editorimage textures/proto2/bluelight_on.tga
	surfaceparm nolightmap
	{
		map textures/proto2/bluelight_on.tga
		rgbGen identity
	}
}

textures/proto2/bsredlight_off
{
	qer_editorimage textures/proto2/redlight_off.tga
	{
		map textures/proto2/redlight_off.tga
		rgbGen identity
	}
}

textures/proto2/bsredlight_on
{
	qer_editorimage textures/proto2/redlight_on.tga
	surfaceparm nolightmap
	{
		map textures/proto2/redlight_on.tga
		rgbGen identity
	}
}

textures/proto2/ceiling_pipe01
{
	qer_editorimage textures/proto2/ceiling_pipe01.tga
	surfaceparm alphashadow
	cull none
	{
		map textures/proto2/ceiling_pipe01.tga
		alphaFunc GE128
		depthWrite
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
		depthFunc equal
	}
}

textures/proto2/chain
{
	qer_editorimage textures/proto2/chain.tga
	cull disable
	deformVertexes autoSprite2
	deformVertexes wave 100 sin 0 3 0 .05
	deformVertexes wave 100 sin 0 3 0 .3
	{
		map textures/proto2/chain.tga
		alphaFunc GE128
		depthWrite
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
		depthFunc equal
	}
}

textures/proto2/concrete01wetfloor
{
	qer_editorimage textures/proto2/concrete01wetfloor.tga
	{
		map textures/proto2/ooze.tga
		tcMod scale 2 2
		tcMod turb 0 .2 0 .1
		rgbGen identity
	}
	{
		map textures/proto2/concrete01wetfloor.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc filter
		rgbGen identity
	}
}

textures/proto2/concrete01wetfloorkc
{
	qer_editorimage textures/proto2/basewall01test.tga
	{
		map $lightmap
	}
	{
		map textures/proto2/basewall01test.tga
		blendFunc GL_DST_COLOR GL_src_color
		rgbGen identity
	}
}

textures/proto2/dirt01
{
	qer_editorimage textures/proto2/dirt01.tga
	{
		map textures/proto2/dirt01.tga
		rgbGen identity
	}
	{
		map textures/proto2/dirt01b.tga
		tcMod Scale 1.1 1.2
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/proto2/door_right
{
	qer_editorimage textures/proto2/door_right.tga
	surfaceparm metalsteps
	{
		map textures/effects2/envmap_sky.png
		tcGen environment
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		map textures/proto2/door_right.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/proto2/duct01
{
	qer_editorimage textures/proto2/duct01.tga
	surfaceparm metalsteps
	{
		map textures/effects/tinfx.tga
		tcGen environment
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		map textures/proto2/duct01.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/proto2/flare
{
	qer_editorimage textures/proto2/flare.tga
	cull disable
	deformVertexes autoSprite
	surfaceparm trans
	surfaceparm nolightmap
	{
		clampMap textures/proto2/flare.tga
		tcMod rotate 10
		blendFunc Add
		rgbGen identity
	}
}

textures/proto2/flare2
{
	qer_editorimage textures/proto2/flare2.tga
	cull disable
	deformVertexes autoSprite2
	surfaceparm trans
	surfaceparm nolightmap
	{
		map textures/proto2/flare2.tga
		blendFunc Add
		rgbGen identity
	}
}

textures/proto2/floorvent01
{
	qer_editorimage textures/proto2/floorvent01.tga
	surfaceparm pointlight
	surfaceparm alphashadow
	cull none
	{
		map textures/proto2/floorvent01.tga
		blendFunc blend
		depthWrite
		rgbGen vertex
	}
}

textures/proto2/gear02
{
	qer_editorimage textures/proto2/gear02.tga
	surfaceparm trans
	surfaceparm alphashadow
	cull none
	{
		clampMap textures/proto2/gear02.tga
		alphaFunc GE128
		tcMod rotate 123
		depthWrite
		rgbGen identity
	}
	{
		clampMap textures/proto2/gear02b.tga
		blendFunc add
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
		depthFunc equal
	}
}

textures/proto2/girder03
{
	qer_editorimage textures/proto2/girder03.tga
	surfaceparm trans
	surfaceparm alphashadow
	cull none
	nopicmip
	{
		map textures/proto2/girder03.tga
		alphaFunc GE128
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
		depthFunc equal
	}
}

textures/proto2/girder04
{
	qer_editorimage textures/proto2/girder04.tga
	surfaceparm trans
	surfaceparm alphashadow
	cull none
	{
		map textures/proto2/girder04.tga
		alphaFunc GE128
		depthWrite
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
		depthFunc equal
	}
}

textures/proto2/girder05
{
	qer_editorimage textures/proto2/girder05.tga
	surfaceparm trans
	surfaceparm alphashadow
	cull none
	{
		map textures/proto2/girder05.tga
		alphaFunc GE128
		depthWrite
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
		depthFunc equal
	}
}

textures/proto2/gothic_light
{
	qer_editorimage textures/proto2/gothic_light.tga
	surfaceparm alphashadow
	surfaceparm nomarks
	cull none
	{
		map textures/proto2/gothic_light.tga
		alphaFunc GE128
		depthWrite
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
		depthFunc equal
	}
}

textures/proto2/gothic_lightfx
{
	qer_editorimage textures/proto2/gothic_lightfx.tga
	q3map_surfacelight 2000
	surfaceparm alphashadow
	surfaceparm nomarks
	{
		map textures/proto2/gothic_lightfx.tga
		blendFunc add
		rgbGen identity
	}
}

textures/proto2/grassy_0
{
	qer_editorimage textures/proto2/jim/image2.tga
	surfaceparm nolightmap
	{
		map textures/proto2/jim/image2.tga
		rgbGen vertex
		tcMod scale 0.5 0.5
	}
}

textures/proto2/grassy_0to1
{
	qer_editorimage textures/proto2/jim/image2.tga
	surfaceparm nolightmap
	{
		map textures/proto2/jim/image2.tga
		rgbGen vertex
		alphaGen vertex
		tcMod scale 0.5 0.5
	}
	{
		map textures/proto2/jim/image3.tga
		tcMod scale 0.5 0.5
		rgbGen vertex
		alphaGen vertex
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
	}
}

textures/proto2/grassy_0to2
{
	qer_editorimage textures/proto2/jim/image2.tga
	surfaceparm nolightmap
	{
		map textures/proto2/jim/image2.tga
		rgbGen vertex
		alphaGen vertex
		tcMod scale 0.5 0.5
	}
	{
		map textures/proto2/jim/image4.tga
		tcMod scale 0.5 0.5
		rgbGen vertex
		alphaGen vertex
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
	}
}

textures/proto2/grassy_1
{
	qer_editorimage textures/proto2/jim/image3.tga
	surfaceparm nolightmap
	{
		map textures/proto2/jim/image3.tga
		rgbGen vertex
		tcMod scale 0.5 0.5
	}
}

textures/proto2/grassy_1to2
{
	qer_editorimage textures/proto2/jim/image3.tga
	surfaceparm nolightmap
	{
		map textures/proto2/jim/image3.tga
		rgbGen vertex
		alphaGen vertex
		tcMod scale 0.5 0.5
	}
	{
		map textures/proto2/jim/image4.tga
		tcMod scale 0.5 0.5
		rgbGen vertex
		alphaGen vertex
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
	}
}

textures/proto2/grassy_2
{
	qer_editorimage textures/proto2/jim/image4.tga
	surfaceparm nolightmap
	{
		map textures/proto2/jim/image4.tga
		tcMod scale 0.5 0.5
		rgbGen vertex
	}
}

textures/proto2/grate_trim
{
	qer_editorimage textures/proto2/grate_trim.tga
	surfaceparm metalsteps
	{
		map textures/sfx/specular.tga
		tcGen environment
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		map textures/proto2/grate_trim.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/proto2/grill01
{
	qer_editorimage textures/proto2/grill01.tga
	surfaceparm trans
	surfaceparm alphashadow
	cull none
	{
		map textures/proto2/grill01.tga
		alphaFunc GE128
		depthWrite
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
		depthFunc equal
	}
}

textures/proto2/grill02
{
	qer_editorimage textures/proto2/grill02.tga
	surfaceparm alphashadow
	surfaceparm nomarks
	cull none
	{
		map textures/proto2/grill02.tga
		alphaFunc GE128
		depthWrite
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
		depthFunc equal
	}
}

textures/proto2/grill03b
{
	qer_editorimage textures/proto2/grill03b.tga
	surfaceparm alphashadow
	surfaceparm nomarks
	cull none
	{
		map textures/proto2/grill03b.tga
		alphaFunc GE128
		depthWrite
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
		depthFunc equal
	}
}

textures/proto2/harvest
{
	qer_editorimage textures/proto2/harvest.tga
	surfaceparm trans
	surfaceparm nolightmap
	nopicmip
	{
		map textures/proto2/harvest.tga
		alphaFunc GE128
	}
}

textures/proto2/jimtest_0
{
	qer_editorimage textures/proto2/jim/image1.tga
	surfaceparm nolightmap
	{
		map textures/proto2/jim/image1.tga
		tcMod scale 1 1
		rgbGen vertex
	}
}

textures/proto2/jimtest_0to1
{
	qer_editorimage textures/proto2/jim/image1.tga
	surfaceparm nolightmap
	{
		map textures/proto2/jim/image1.tga
		tcMod scale 1 1
		rgbGen vertex
		alphaGen vertex
	}
	{
		map textures/proto2/jim/image2.tga
		rgbGen vertex
		alphaGen vertex
		tcMod scale 1 1
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
	}
}

textures/proto2/jimtest_0to2
{
	qer_editorimage textures/proto2/jim/image1.tga
	surfaceparm nolightmap
	{
		map textures/proto2/jim/image1.tga
		tcMod scale 1 1
		rgbGen vertex
		alphaGen vertex
	}
	{
		map textures/proto2/jim/image3.tga
		rgbGen vertex
		alphaGen vertex
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		tcMod scale 1 1
	}
}

textures/proto2/jimtest_0to3
{
	qer_editorimage textures/proto2/jim/image1.tga
	surfaceparm nolightmap
	{
		map textures/proto2/jim/image1.tga
		tcMod scale 1 1
		rgbGen vertex
		alphaGen vertex
	}
	{
		map textures/proto2/jim/image4.tga
		tcMod scale 2 2
		rgbGen vertex
		alphaGen vertex
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
	}
}

textures/proto2/jimtest_1
{
	qer_editorimage textures/proto2/jim/image2.tga
	surfaceparm nolightmap
	{
		map textures/proto2/jim/image2.tga
		rgbGen vertex
		tcMod scale 1 1
	}
}

textures/proto2/jimtest_1to2
{
	qer_editorimage textures/proto2/jim/image2.tga
	surfaceparm nolightmap
	{
		map textures/proto2/jim/image2.tga
		rgbGen vertex
		alphaGen vertex
		tcMod scale 1 1
	}
	{
		map textures/proto2/jim/image3.tga
		tcMod scale 1 1
		rgbGen vertex
		alphaGen vertex
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
	}
}

textures/proto2/jimtest_1to3
{
	qer_editorimage textures/proto2/jim/image2.tga
	surfaceparm nolightmap
	{
		map textures/proto2/jim/image2.tga
		rgbGen vertex
		alphaGen vertex
		tcMod scale 1 1
	}
	{
		map textures/proto2/jim/image4.tga
		tcMod scale 2 2
		rgbGen vertex
		alphaGen vertex
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
	}
}

textures/proto2/jimtest_2
{
	qer_editorimage textures/proto2/jim/image3.tga
	surfaceparm nolightmap
	{
		map textures/proto2/jim/image3.tga
		rgbGen vertex
		tcMod scale 1 1
	}
}

textures/proto2/jimtest_2to3
{
	qer_editorimage textures/proto2/jim/image3.tga
	surfaceparm nolightmap
	{
		map textures/proto2/jim/image3.tga
		rgbGen vertex
		alphaGen vertex
		tcMod scale 1 1
	}
	{
		map textures/proto2/jim/image4.tga
		tcMod scale 2 2
		rgbGen vertex
		alphaGen vertex
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
	}
}

textures/proto2/jimtest_3
{
	qer_editorimage textures/proto2/jim/image4.tga
	surfaceparm nolightmap
	{
		map textures/proto2/jim/image4.tga
		tcMod scale 2 2
		rgbGen vertex
	}
}

textures/proto2/light_nv
{
	qer_editorimage textures/proto2/light_nv.tga
	surfaceparm nolightmap
	{
		map textures/proto2/light_nv.tga
		rgbGen identity
	}
	{
		map textures/effects/tinfx2b.tga
		tcGen environment
		blendFunc add
		rgbGen identity
	}
}

textures/proto2/lightbulb
{
	qer_editorimage textures/proto2/lightbulb.tga
	cull disable
	deformVertexes autoSprite2
	surfaceparm trans
	surfaceparm nolightmap
	{
		map textures/proto2/lightbulb.tga
		blendFunc Add
		rgbGen identity
	}
}

textures/proto2/lightbulb2
{
	qer_editorimage textures/proto2/lightbulb2.tga
	cull disable
	deformVertexes autoSprite
	surfaceparm trans
	surfaceparm nolightmap
	{
		map textures/proto2/lightbulb2.tga
		blendFunc Add
		rgbGen identity
	}
}

textures/proto2/marble02btrim03
{
	qer_editorimage textures/proto2/marble02btrim03.tga
	{
		map textures/proto2/marble02btrim03.tga
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc filter
		rgbGen identity
	}
	{
		map textures/proto2/marble02btrim03_lt.tga
		blendFunc add
		rgbGen wave sin .9 .5 0 .2
	}
}

textures/proto2/marble02rtrim03
{
	qer_editorimage textures/proto2/marble02rtrim03.tga
	{
		map textures/proto2/marble02rtrim03.tga
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc filter
		rgbGen identity
	}
	{
		map textures/proto2/marble02rtrim03_lt.tga
		blendFunc add
		rgbGen wave sin .9 .5 0 .2
	}
}

textures/proto2/marbledoor_blue
{
	qer_editorimage textures/proto2/marbledoor_blue.tga
	surfaceparm metalsteps
	{
		map textures/effects/tinfx2.tga
		tcGen environment
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		map textures/proto2/marbledoor_blue.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/proto2/marbledoor_red
{
	qer_editorimage textures/proto2/marbledoor_red.tga
	surfaceparm metalsteps
	{
		map textures/effects/tinfx2.tga
		tcGen environment
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		map textures/proto2/marbledoor_red.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/proto2/marbletrim01
{
	qer_editorimage textures/proto2/marbletrim01.tga
	surfaceparm alphashadow
	cull none
	{
		map textures/proto2/marbletrim01.tga
		alphaFunc GE128
		depthWrite
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
		depthFunc equal
	}
}

textures/proto2/marbletrim02
{
	qer_editorimage textures/proto2/marbletrim02.tga
	surfaceparm alphashadow
	cull none
	{
		map textures/proto2/marbletrim02.tga
		alphaFunc GE128
		depthWrite
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
		depthFunc equal
	}
}

// RWA: match id shader functions.
textures/proto2/mpintro
{

    qer_editorimage textures/proto2/ed_movie.tga
    surfaceparm trans
    surfaceparm nolightmap
    cull disable

        {
		map textures/proto2/shiny_black.tga
                tcGen environment
                rgbGen identity
	}

	{
		videoMap mpteam6.roq
		blendFunc add
                rgbGen identity
	}

       
}

// RWA: match id shader functions.
textures/proto2/mpteam1
{

    qer_editorimage textures/proto2/ed_movie.tga
    surfaceparm trans
    surfaceparm nolightmap
    cull disable

        {
		map textures/proto2/shiny_black.tga
                tcGen environment
                rgbGen identity
	}

	{
		videoMap mpteam1.roq
		blendFunc add
                rgbGen identity
	}

       
}

// RWA: match id shader functions.
textures/proto2/mpteam3_movie
{

    qer_editorimage textures/proto2/ed_movie.tga
    surfaceparm trans
    surfaceparm nolightmap
    cull disable

        {
		map textures/proto2/shiny_black.tga
                tcGen environment
                rgbGen identity
	}

	{
		videoMap mpteam3.roq
		blendFunc add
                rgbGen identity
	}

       
}

// RWA: match id shader functions.
textures/proto2/mpteam5_mv
{

    qer_editorimage textures/proto2/ed_movie.tga
    surfaceparm trans
    surfaceparm nolightmap
    cull disable

        {
		map textures/proto2/shiny_black.tga
                tcGen environment
                rgbGen identity
	}

	{
		videoMap mpteam5.roq
		blendFunc add
                rgbGen identity
	}
       
}

// RWA: match id shader functions.
textures/proto2/mpterra2_mv
{

    qer_editorimage textures/proto2/ed_movie.tga
    surfaceparm trans
    surfaceparm nolightmap
    cull disable

        {
		map textures/proto2/shiny_black.tga
                tcGen environment
                rgbGen identity
	}

	{
		videoMap mpterra2.roq
		blendFunc add
                rgbGen identity
	}
       
}

textures/proto2/oneflag
{
	qer_editorimage textures/proto2/oneflag.tga
	surfaceparm trans
	surfaceparm nolightmap
	nopicmip
	{
		map textures/proto2/oneflag.tga
		alphaFunc GE128
	}
}

textures/proto2/pagans_name
{
	qer_editorimage textures/proto2/pagans_name.tga
	{
		map textures/proto2/pagans_name.tga
		alphaFunc GE128
		rgbGen wave sin .5 0 0 0
		depthWrite
	}
	{
		map textures/sfx2/jumpadr2.tga
		blendFunc gl_one gl_zero
		tcMod rotate 130
		tcMod stretch sin 1.2 .8 0 1.4
		depthFunc equal
	}
}

textures/proto2/pipes01
{
	qer_editorimage textures/proto2/pipes01.tga
	surfaceparm alphashadow
	cull none
	{
		map textures/proto2/pipes01.tga
		alphaFunc GE128
		depthWrite
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
		depthFunc equal
	}
}

textures/proto2/pipewall01
{
	qer_editorimage textures/proto2/pipewall01.tga
	surfaceparm alphashadow
	cull none
	{
		map textures/proto2/pipewall01.tga
		alphaFunc GE128
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
		depthFunc equal
	}
}

textures/proto2/pulsebeam
{
	qer_editorimage textures/proto2/pulsebeam.tga
	surfaceparm metalsteps
	{
		map textures/proto2/pulsebeam.tga
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/proto2/pulsebeam2.tga
		blendFunc add
		rgbGen wave inversesawtooth -.3 1.3 0 1
	}
}

textures/proto2/rail01
{
	qer_editorimage textures/proto2/rail01.tga
	surfaceparm trans
	surfaceparm alphashadow
	cull none
	{
		map textures/proto2/rail01.tga
		alphaFunc GE128
		depthWrite
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
		depthFunc equal
	}
}

textures/proto2/redflag
{
	qer_editorimage textures/proto2/redflag.tga
	surfaceparm trans
	surfaceparm nolightmap
	nopicmip
	{
		map textures/proto2/redflag.tga
		alphaFunc GE128
	}
}

textures/proto2/redob
{
	qer_editorimage textures/proto2/redob.tga
	surfaceparm trans
	surfaceparm nolightmap
	nopicmip
	{
		map textures/proto2/redob.tga
		alphaFunc GE128
	}
}

textures/proto2/redtrim01
{
	qer_editorimage textures/proto2/bluetrim01.tga
	{
		map textures/effects2/envmap_red.png
		blendFunc GL_ONE GL_ZERO
		tcMod scale .025 .05
		tcMod Scroll .005 .04
		rgbGen identity
	}
	{
		map textures/proto2/bluetrim01.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/proto2/rsbluelight_off
{
	qer_editorimage textures/proto2/bluelight_off.tga
	{
		map textures/proto2/bluelight_off.tga
		rgbGen identity
	}
}

textures/proto2/rsbluelight_on
{
	qer_editorimage textures/proto2/bluelight_on.tga
	surfaceparm nolightmap
	{
		map textures/proto2/bluelight_on.tga
		rgbGen identity
	}
}

textures/proto2/rsredlight_off
{
	qer_editorimage textures/proto2/redlight_off.tga
	{
		map textures/proto2/redlight_off.tga
		rgbGen identity
	}
}

textures/proto2/rsredlight_on
{
	qer_editorimage textures/proto2/redlight_on.tga
	surfaceparm nolightmap
	{
		map textures/proto2/redlight_on.tga
		rgbGen identity
	}
}

textures/proto2/screw01
{
	qer_editorimage textures/proto2/screw01.tga
	surfaceparm metalsteps
	surfaceparm nomarks
	surfaceparm alphashadow
	{
		map textures/proto2/screw01.tga
		alphaFunc GE128
		depthWrite
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
		depthFunc equal
	}
}

textures/proto2/shiny_black
{
	qer_editorimage textures/proto2/shiny_black.tga
	surfaceparm nolightmap
	{
		map textures/proto2/shiny_black.tga
		tcGen environment
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/proto2/sign01
{
	qer_editorimage textures/proto2/sign01.tga
	{
		map textures/proto2/sign01.tga
		blendFunc Add
		rgbGen identity
	}
}

textures/proto2/skull_blue_dcl
{
	qer_editorimage textures/proto2/pjdecal_blue.tga
	surfaceparm nomarks
	surfaceparm trans
	nomipmaps
	surfaceparm pointlight
	{
		map textures/proto2/pjdecal_blue.tga
		blendFunc add
		rgbGen vertex
	}
}

textures/proto2/skull_red_dcl
{
	qer_editorimage textures/proto2/pjdecal_red.tga
	surfaceparm nomarks
	surfaceparm trans
	nomipmaps
	surfaceparm pointlight
	{
		map textures/proto2/pjdecal_red.tga
		blendFunc add
		rgbGen vertex
	}
}

textures/proto2/stadlight01
{
	qer_editorimage textures/proto2/stadlight01.tga
	surfaceparm alphashadow
	surfaceparm nomarks
	cull none
	{
		map textures/proto2/stadlight01.tga
		alphaFunc GE128
		depthWrite
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
		depthFunc equal
	}
	{
		map textures/proto2/stadlight01fx.tga
		blendFunc add
		rgbGen wave sin .5 .5 0 2
	}
}

textures/proto2/supportctfblu
{
	qer_editorimage textures/proto2/supportctfblu.tga
	{
		map textures/effects2/envmap_blu.png
		blendFunc GL_ONE GL_ZERO
		tcMod scale .025 .05
		tcMod Scroll .005 .02
		rgbGen identity
	}
	{
		map textures/proto2/supportctfblu.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/proto2/supportctfred
{
	qer_editorimage textures/proto2/supportctfred.tga
	{
		map textures/effects2/envmap_red.png
		blendFunc GL_ONE GL_ZERO
		tcMod scale .025 .05
		tcMod Scroll .005 .02
		rgbGen identity
	}
	{
		map textures/proto2/supportctfred.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/proto2/teamwerkz_blue1
{
	qer_editorimage textures/proto2/teamwerkz_blue1.tga
	cull disable
	surfaceparm trans
	surfaceparm nolightmap
	{
		map textures/proto2/teamwerkz_blue2.tga
		blendFunc add
		tcMod scroll 1 0
		rgbGen wave sin 0 1 0 9
	}
	{
		map textures/proto2/teamwerkz_blue1.tga
		blendFunc add
		tcMod scroll -.2 0
		rgbGen wave sin 0 1 0 .19
	}
}

textures/proto2/teamwerkz_red1
{
	qer_editorimage textures/proto2/teamwerkz_red1.tga
	cull disable
	surfaceparm trans
	surfaceparm nolightmap
	{
		map textures/proto2/teamwerkz_red2.tga
		blendFunc add
		tcMod scroll 1 0
		rgbGen wave sin 0 1 0 9
	}
	{
		map textures/proto2/teamwerkz_red1.tga
		blendFunc add
		tcMod scroll -.2 0
		rgbGen wave sin 0 1 0 .19
	}
}

textures/proto2/techtrim02
{
	qer_editorimage textures/proto2/techtrim02.tga
	surfaceparm metalsteps
	{
		map textures/sfx/specular.tga
		tcGen environment
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		map textures/proto2/techtrim02.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/proto2/terramap01
{
	qer_editorimage textures/proto2/terramap01.tga
	surfaceparm trans
	surfaceparm nolightmap
	nopicmip
	{
		map textures/proto2/terramap01.tga
		blendFunc add
		rgbGen wave sin 1 .2 0 .75
	}
	{
		map textures/proto2/terramap02.tga
		blendFunc add
		tcMod scale 1.75 1
		tcMod scroll -3.75 0
		rgbGen wave inversesawtooth 1 .2 0 .75
	}
}

textures/proto2/torchstone02_trans
{
	qer_editorimage textures/proto2/marbledge01.tga
	surfaceparm nonsolid
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/proto2/marbledge01.tga
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/proto2/torchstone03_trans
{
	qer_editorimage textures/proto2/marble02b.tga
	surfaceparm nonsolid
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/proto2/marble02b.tga
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/proto2/torchstone_trans
{
	qer_editorimage textures/proto2/marble02btrim.tga
	surfaceparm nonsolid
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/proto2/marble02btrim.tga
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/proto2/tproto_0
{
	qer_editorimage textures/proto2/xsandy01.tga
	surfaceparm nolightmap
	{
		map textures/proto2/xsandy01.tga
		tcMod scale .2 .2
		rgbGen vertex
	}
}

textures/proto2/tproto_0to1
{
	qer_editorimage textures/proto2/xsandy01.tga
	surfaceparm nolightmap
	{
		map textures/proto2/xsandy01.tga
		tcMod scale .3 .3
		rgbGen vertex
		alphaGen vertex
	}
	{
		map textures/proto2/xrocky01.tga
		rgbGen vertex
		alphaGen vertex
		tcMod scale .1 .1
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
	}
}

textures/proto2/tproto_1
{
	qer_editorimage textures/proto2/xrocky01.tga
	surfaceparm nolightmap
	{
		map textures/proto2/xrocky01.tga
		tcMod scale .1 .1
		rgbGen vertex
	}
}

textures/proto2/urhere
{
	qer_editorimage textures/proto2/urhere.tga
	surfaceparm trans
	surfaceparm nolightmap
	nopicmip
	{
		map textures/proto2/urhere.tga
		alphaFunc GE128
	}
}

textures/proto2/v_support02
{
	qer_editorimage textures/proto2/v_support02.tga
	surfaceparm alphashadow
	cull none
	nomipmaps
	{
		map textures/proto2/v_support02.tga
		alphaFunc GE128
		depthWrite
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
		depthFunc equal
	}
}

textures/proto2/vent01
{
	qer_editorimage textures/proto2/vent01.tga
	surfaceparm trans
	surfaceparm alphashadow
	cull none
	{
		map textures/proto2/vent01.tga
		alphaFunc GE128
		depthWrite
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
		depthFunc equal
	}
}

textures/proto2/vertex_cavestone_mru
{
	qer_editorimage textures/stone/pjrock5_mru.tga
	surfaceparm pointlight
	{
		map textures/stone/pjrock5_mru.tga
		rgbGen vertex
	}
}

textures/proto2/vertex_con
{
	qer_editorimage textures/proto2/concrete03c.tga
	surfaceparm pointlight
	{
		map textures/proto2/concrete03c.tga
		rgbGen vertex
	}
}

textures/proto2/wheel01
{
	qer_editorimage textures/proto2/wheel01.tga
	surfaceparm alphashadow
	surfaceparm nomarks
	cull none
	{
		map textures/proto2/wheel01.tga
		alphaFunc GE128
		depthWrite
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
		depthFunc equal
	}
}

textures/proto2/winframe
{
	qer_editorimage textures/proto2/winframe.tga
	{
		map textures/effects2/envmap_blu.png
		tcGen environment
		rgbGen identity
	}
	{
		map textures/proto2/winframe.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/proto2/wire
{
	qer_editorimage textures/proto2/wire.tga
	cull disable
	deformVertexes autoSprite2
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/proto2/wire.tga
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/proto2/wirepipe
{
	qer_editorimage textures/proto2/wirepipe.tga
	surfaceparm alphashadow
	surfaceparm nomarks
	cull none
	{
		map textures/proto2/wirepipe.tga
		alphaFunc GE128
		depthWrite
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
		depthFunc equal
	}
}

textures/proto2/x_rocky01
{
	qer_editorimage textures/proto2/xrocky01.tga
	surfaceparm nolightmap
	{
		map textures/proto2/xrocky01.tga
		tcMod scale .8 .8
		rgbGen vertex
	}
}

textures/proto2/x_sandy01
{
	qer_editorimage textures/proto2/xsandy01.tga
	surfaceparm nolightmap
	{
		map textures/proto2/xsandy01.tga
		tcMod scale .8 .8
		rgbGen vertex
	}
}

textures/proto2/x_smallpipe
{
	qer_editorimage textures/proto2/x_smallpipe.tga
	deformVertexes autoSprite2
	surfaceparm trans
	surfaceparm alphashadow
	cull none
	{
		map textures/proto2/x_smallpipe.tga
		alphaFunc GE128
		depthWrite
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
		depthFunc equal
	}
}

textures/proto2/xblueflare2
{
	qer_editorimage textures/proto2/blueflare2.tga
	cull disable
	surfaceparm trans
	surfaceparm nolightmap
	{
		map textures/proto2/blueflare2.tga
		blendFunc Add
		rgbGen identity
	}
}

textures/proto2/xflag01
{
	qer_editorimage textures/proto2/xflag01.tga
	surfaceparm alphashadow
	cull none
	{
		map textures/proto2/xflag01.tga
		alphaFunc GE128
		depthWrite
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
		depthFunc equal
	}
}

textures/proto2/xproto_0
{
	qer_editorimage textures/proto2/px01.tga
	surfaceparm nolightmap
	surfaceparm dust
	{
		map textures/proto2/px01.tga
		tcMod scale .1 .1
		rgbGen vertex
	}
}

textures/proto2/xproto_0to1
{
	qer_editorimage textures/proto2/px01.tga
	surfaceparm nolightmap
	surfaceparm dust
	{
		map textures/proto2/px01.tga
		tcMod scale .1 .1
		rgbGen vertex
	}
	{
		map textures/proto2/px02.tga
		rgbGen vertex
		alphaGen vertex
		tcMod scale .1 .1
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
	}
}

textures/proto2/xproto_0to2
{
	qer_editorimage textures/proto2/px01.tga
	surfaceparm nolightmap
	surfaceparm dust
	{
		map textures/proto2/px01.tga
		tcMod scale .1 .1
		rgbGen vertex
	}
	{
		map textures/proto2/px03.tga
		rgbGen vertex
		alphaGen vertex
		tcMod scale .1 .1
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
	}
}

textures/proto2/xproto_1
{
	qer_editorimage textures/proto2/px02.tga
	surfaceparm nolightmap
	surfaceparm dust
	{
		map textures/proto2/px02.tga
		tcMod scale .1 .1
		rgbGen vertex
	}
}

textures/proto2/xproto_1to2
{
	qer_editorimage textures/proto2/px02.tga
	surfaceparm nolightmap
	surfaceparm dust
	{
		map textures/proto2/px02.tga
		tcMod scale .1 .1
		rgbGen vertex
		alphaGen vertex
	}
	{
		map textures/proto2/px03.tga
		rgbGen vertex
		alphaGen vertex
		tcMod scale .1 .1
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
	}
}

textures/proto2/xproto_2
{
	qer_editorimage textures/proto2/px03.tga
	surfaceparm nolightmap
	surfaceparm dust
	{
		map textures/proto2/px03.tga
		tcMod scale .1 .1
		rgbGen vertex
	}
}

textures/proto2/xredflare2
{
	qer_editorimage textures/proto2/xredflare2.tga
	cull disable
	surfaceparm trans
	surfaceparm nolightmap
	{
		map textures/proto2/xredflare2.tga
		blendFunc Add
		rgbGen identity
	}
}

textures/proto2/xrocky01
{
	qer_editorimage textures/proto2/xrocky01.tga
	surfaceparm nolightmap
	{
		map textures/proto2/xrocky01.tga
		tcMod scale .8 .8
		rgbGen vertex
	}
}

textures/proto2/xsandy01
{
	qer_editorimage textures/proto2/xsandy01.tga
	surfaceparm nolightmap
	{
		map textures/proto2/xsandy01.tga
		tcMod scale .8 .8
		rgbGen vertex
	}
}

textures/proto2/yellow
{
	qer_editorimage textures/proto2/yellow.tga
	surfaceparm metalsteps
	{
		map textures/effects/tinfx.tga
		tcGen environment
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		map textures/proto2/yellow.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

// RWA: restore missing id shader definitions.
textures/proto2/bluelight_on
{
	surfaceparm nolightmap
	{
		map textures/proto2/bluelight_on.tga
		rgbGen identity
	}
}

textures/proto2/concrete03c_aqua
{
	surfaceparm pointlight
	{
		map textures/proto2/concrete03c_aqua.tga
		rgbGen vertex
	}
}

textures/proto2/redlight_on
{
	surfaceparm nolightmap
	{
		map textures/proto2/redlight_on.tga
		rgbGen identity
	}
}
