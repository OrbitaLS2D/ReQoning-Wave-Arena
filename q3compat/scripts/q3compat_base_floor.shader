// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: base_floor
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/base_floor/clang_floor_ow
{
	qer_editorimage textures/base_floor/clang_floor_ow.tga
	surfaceparm metalsteps
	{
		map textures/sfx/proto_zzztblu2.jpg
		tcMod turb 0 .5 0 9.6
		tcMod scale 2 2
		tcMod scroll 9 5
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_floor/clang_floor_ow.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/base_floor/clang_floor_ow3
{
	qer_editorimage textures/base_floor/clang_floor_ow3.tga
	surfaceparm metalsteps
	{
		map textures/sfx/proto_zzztblu2.jpg
		tcMod turb 0 .5 0 9.6
		tcMod scale 2 2
		tcMod scroll 9 5
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_floor/clang_floor_ow3.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/base_floor/clang_floorshiny
{
	qer_editorimage textures/base_floor/clang_floor.jpg
	{
		map $lightmap
		tcGen environment
		tcMod scale .25 .25
	}
	{
		map textures/base_floor/clang_floorshiny_alpha.tga
		blendFunc GL_ONE GL_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/base_floor/clang_floorshiny2
{
	qer_editorimage textures/base_floor/clang_floor.jpg
	{
		map $lightmap
		tcGen environment
		tcMod scale .25 .25
		rgbGen identity
	}
	{
		map textures/base_floor/clang_floorshiny_alpha2.jpg
		blendFunc GL_ONE GL_SRC_ALPHA
		alphaGen wave triangle .98 .02 0 10
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/base_floor/clang_floorwet
{
	qer_editorimage textures/base_floor/clang_floor.jpg
	{
		map textures/effects/tinfx3.jpg
		tcGen environment
		rgbGen identity
	}
	{
		map textures/base_floor/clang_floorwet.tga
		blendFunc GL_ONE GL_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/base_floor/clangdark_ow3
{
	qer_editorimage textures/base_floor/clangdark_ow3.tga
	surfaceparm metalsteps
	{
		map textures/sfx/proto_zzztblu2.jpg
		tcMod turb 0 .5 0 9.6
		tcMod scale 2 2
		tcMod scroll 9 5
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_floor/clangdark_ow3.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/base_floor/clangdarkspot
{
	qer_editorimage textures/base_floor/clangdarkspot.tga
	surfaceparm metalsteps
	{
		map textures/liquids/proto_grueldark.jpg
		blendFunc GL_ONE GL_ZERO
		tcMod scale 2 2
		tcMod scroll .01 .03
		tcMod turb 0 0.05 0 .05
	}
	{
		map textures/effects/tinfx3.jpg
		blendFunc GL_ONE GL_ONE
		tcGen environment
	}
	{
		map textures/base_floor/clangdarkspot.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/base_floor/clangfloor_noisy
{
	qer_editorimage textures/base_floor/clang_floor.jpg
	surfaceparm metalsteps
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_floor/clang_floor.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/base_floor/clangspot
{
	qer_editorimage textures/base_floor/clangdarkspot.tga
	surfaceparm metalsteps
	{
		map textures/liquids/proto_grueldark.jpg
		blendFunc GL_ONE GL_ZERO
		tcMod scale 2 2
		tcMod scroll .01 .03
		tcMod turb 0 0.05 0 .05
	}
	{
		map textures/effects/tinfx3.jpg
		blendFunc GL_ONE GL_ONE
		tcGen environment
	}
	{
		map textures/base_floor/clangspot.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/base_floor/concfloor_rain
{
	qer_editorimage textures/base_floor/concfloor_rain.jpg
	tessSize 32
	deformVertexes normal 1 15
	{
		map textures/base_floor/concfloor_rain.jpg
		rgbGen identity
	}
	{
		map textures/liquids/pj_e3_reflection2b.jpg
		blendFunc add
		tcGen environment
		rgbGen wave sin .3 0 0 0
		tcMod scale 2 2
		tcMod scroll .5 .5
	}
	{
		map $lightmap
		blendFunc filter
		rgbGen identity
	}
}

textures/base_floor/cybergrate
{
	qer_editorimage textures/base_floor/cybergrate.tga
	cull disable
	surfaceparm alphashadow
	surfaceparm metalsteps
	surfaceparm nomarks
	{
		map textures/base_floor/cybergrate.tga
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

textures/base_floor/diamond2c_ow
{
	qer_editorimage textures/base_floor/diamond2c_ow.tga
	surfaceparm metalsteps
	{
		map textures/sfx/proto_zzztblu2.jpg
		tcMod turb 0 .5 0 9.6
		tcMod scale 2 2
		tcMod scroll 9 5
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_floor/diamond2c_ow.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/base_floor/diamond_dirty
{
	qer_editorimage textures/base_floor/diamond2.jpg
	q3map_globaltexture
	surfaceparm metalsteps
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_floor/grunge2.jpg
		blendFunc GL_DST_COLOR GL_SRC_COLOR
		rgbGen identity
		detail
		tcMod scale 0.0693 0.0712
	}
	{
		map textures/base_floor/diamond2.jpg
		tcMod scale 0.5 0.5
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/base_floor/diamond_noisy
{
	qer_editorimage textures/base_floor/diamond2.jpg
	surfaceparm metalsteps
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_floor/diamond2.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/base_floor/glowfloor2
{
	qer_editorimage textures/base_floor/glowfloor2.jpg
	q3map_surfacelight 800
	q3map_lightimage textures/base_floor/glowfloor2.jpg
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_wall/metalfloor_wall_15.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_floor/glowred1.blend.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.5 0.1 1 0.5
	}
}

textures/base_floor/glowfloor3
{
	qer_editorimage textures/base_floor/diamond2.jpg
	q3map_surfacelight 500
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_floor/diamond2.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_floor/glowred1.blend.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.5 0.1 1 0.5
	}
}

textures/base_floor/kc_grate4b
{
	qer_editorimage textures/base_floor/kc_grate4b.tga
	surfaceparm metalsteps
	surfaceparm alphashadow
	surfaceparm trans
	surfaceparm nonsolid
	cull none
	{
		map textures/base_floor/kc_grate4b.tga
		alphaFunc GE128
		depthWrite
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc filter
		depthFunc equal
	}
}

textures/base_floor/nomarkstone_1
{
	qer_editorimage textures/base_floor/nomarkstone.jpg
	q3map_lightimage textures/base_floor/smallstone.jpg
	q3map_globaltexture
	surfaceparm nomarks
	surfaceparm noimpact
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_floor/smallstone.jpg
		tcMod scale 2 2
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/base_floor/pjgrate1kc
{
	qer_editorimage textures/base_floor/proto_grate5.tga
	surfaceparm metalsteps
	cull none
	{
		map textures/base_floor/proto_grate5.tga
		blendFunc GL_ONE GL_ZERO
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

textures/base_floor/pool_floor2
{
	qer_editorimage textures/base_floor/pool_floor2.jpg
	{
		map textures/liquids/pool3d_5e.jpg
		tcMod scale -.25 -.25
		tcMod scroll .025 .025
		rgbGen wave sin .75 0 0 0
	}
	{
		map textures/liquids/pool3d_6e.jpg
		blendFunc GL_one GL_ONE
		tcMod scale .25 .25
		tcMod scroll .025 .025
		rgbGen wave sin .75 0 0 0
	}
	{
		map textures/base_floor/pool_floor2.jpg
		blendFunc GL_one GL_src_color
		rgbGen identity
	}
	{
		rgbGen identity
		map $lightmap
		blendFunc gl_dst_color gl_zero
	}
}

textures/base_floor/pool_floor3
{
	qer_editorimage textures/base_wall/patch10rusty5.jpg
	{
		map textures/liquids/pool3d_5e.jpg
		tcMod scale -.25 -.25
		tcMod scroll .025 .025
		rgbGen wave sin .75 0 0 0
	}
	{
		map textures/liquids/pool3d_6e.jpg
		blendFunc GL_one GL_ONE
		tcMod scale .25 .25
		tcMod scroll .025 .025
		rgbGen wave sin .75 0 0 0
	}
	{
		map textures/base_wall/patch10rusty5.jpg
		blendFunc GL_one GL_src_color
		rgbGen identity
	}
	{
		rgbGen identity
		map $lightmap
		blendFunc gl_dst_color gl_zero
	}
}

textures/base_floor/pool_side2
{
	qer_editorimage textures/base_floor/pool_side2.jpg
	{
		map textures/liquids/pool3d_5e.jpg
		tcMod scale -.5 -.25
		tcMod scroll .025 .025
		rgbGen wave sin .75 0 0 0
	}
	{
		map textures/liquids/pool3d_6e.jpg
		blendFunc GL_one GL_ONE
		tcMod scale .5 .25
		tcMod scroll .025 .025
		rgbGen wave sin .75 0 0 0
	}
	{
		map textures/base_floor/pool_side2.jpg
		blendFunc GL_one GL_src_color
		tcMod scale .5 .5
		rgbGen identity
	}
	{
		rgbGen identity
		map $lightmap
		blendFunc gl_dst_color gl_zero
	}
}

textures/base_floor/pool_side3
{
	qer_editorimage textures/base_wall/patch10rusty5.jpg
	{
		map textures/liquids/pool3d_5e.jpg
		tcMod scale -.5 -.25
		tcMod scroll .025 .025
		rgbGen wave sin .75 0 0 0
	}
	{
		map textures/liquids/pool3d_6e.jpg
		blendFunc GL_one GL_ONE
		tcMod scale .5 .25
		tcMod scroll .025 .025
		rgbGen wave sin .75 0 0 0
	}
	{
		map textures/base_wall/patch10rusty5.jpg
		blendFunc GL_one GL_src_color
		tcMod scale .5 .5
		rgbGen identity
	}
	{
		rgbGen identity
		map $lightmap
		blendFunc gl_dst_color gl_zero
	}
}

textures/base_floor/proto_grate2
{
	qer_editorimage textures/base_floor/proto_grate2.tga
	surfaceparm metalsteps
	surfaceparm trans
	cull none
	nopicmip
	{
		map textures/base_floor/proto_grate2.tga
		blendFunc GL_ONE GL_ZERO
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

textures/base_floor/proto_grate3
{
	qer_editorimage textures/base_floor/proto_grate3.tga
	surfaceparm metalsteps
	surfaceparm trans
	cull none
	nopicmip
	{
		map textures/base_floor/proto_grate3.tga
		blendFunc GL_ONE GL_ZERO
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

textures/base_floor/proto_grate5
{
	qer_editorimage textures/base_floor/proto_grate5.tga
	surfaceparm metalsteps
	surfaceparm trans
	cull none
	nopicmip
	{
		map textures/base_floor/proto_grate5.tga
		blendFunc GL_ONE GL_ZERO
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

textures/base_floor/proto_skullgrate
{
	qer_editorimage textures/base_floor/proto_skullgrate.tga
	surfaceparm metalsteps
	surfaceparm trans
	cull none
	nopicmip
	{
		map textures/base_floor/proto_skullgrate.tga
		blendFunc GL_ONE GL_ZERO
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

textures/base_floor/rusty_baphograte
{
	qer_editorimage textures/base_floor/rusty_baphograte.tga
	surfaceparm metalsteps
	surfaceparm trans
	cull none
	nopicmip
	{
		map textures/base_floor/rusty_baphograte.tga
		blendFunc GL_ONE GL_ZERO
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
		map textures/base_floor/rusty_baphograte2.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave inversesawtooth 0 1 .2 .5
	}
	{
		map textures/base_floor/rusty_baphograte3.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave inversesawtooth 0 1 .4 .5
	}
}

textures/base_floor/techfloor
{
	qer_editorimage textures/base_floor/techfloor.tga
	surfaceparm metalsteps
	{
		map textures/sfx/proto_zzztpink.jpg
		tcMod turb 0 .5 0 9.6
		tcMod scale 2 2
		tcMod scroll 9 5
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		clampMap textures/base_floor/techfloor2.tga
		blendFunc blend
		tcMod rotate 170
		tcMod stretch sin .8 0.2 0 .4
		rgbGen identity
	}
	{
		map textures/base_floor/techfloor.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
		depthFunc equal
	}
}

textures/base_floor/techfloor2
{
	qer_editorimage textures/base_floor/techfloor2.tga
	cull disable
	surfaceparm nomarks
	{
		clampMap textures/base_floor/techfloor2.tga
		alphaFunc GE128
		tcMod rotate 70
		tcMod stretch sin .8 0.2 0 .3
		rgbGen identity
	}
	{
		clampMap textures/base_floor/techfloor2.tga
		alphaFunc GE128
		tcMod rotate -50
		tcMod stretch sin .8 0.2 0 .2
		rgbGen identity
	}
	{
		clampMap textures/base_floor/techfloor2.tga
		alphaFunc GE128
		tcMod rotate 30
		tcMod stretch sin .8 0.2 0 .1
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
		depthFunc equal
	}
}

textures/base_floor/tile5_plain
{
	qer_editorimage textures/base_floor/tilefloor5.jpg
	{
		rgbGen identity
		map $lightmap
	}
	{
		map textures/base_floor/tilefloor5.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/base_floor/tilefloor5
{
	qer_editorimage textures/base_floor/tilefloor5.jpg
	{
		rgbGen identity
		map $lightmap
	}
	{
		map textures/base_floor/tilefloor5.jpg
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		rgbGen identity
		alphaGen lightingSpecular
	}
}
