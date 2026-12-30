// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: base_support
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/base_support/grate1_3
{
	qer_editorimage textures/base_support/grate1_3.png
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_support/grate1_3.png
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		alphaGen lightingSpecular
		rgbGen identity
	}
}

// RWA: match id shader functions.
textures/base_support/metal1_5
{
	surfaceparm	metalsteps
}

textures/base_support/pj_metal14_1
{
	qer_editorimage textures/base_support/metal14_1.tga
	surfaceparm metalsteps
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_support/metal14_1.tga
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/base_support/shinysupport1
{
	qer_editorimage textures/base_support/shinysupport1.tga
	{
		map $lightmap
		tcGen environment
		tcMod scale .25 .25
		rgbGen identity
	}
	{
		map textures/base_support/shinysupport1.tga
		blendFunc GL_ONE_MINUS_SRC_ALPHA GL_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/base_support/shinysupport2
{
	qer_editorimage textures/base_support/shinysupport2.tga
	{
		map textures/base_wall/chrome_env.tga
		rgbGen identity
	}
	{
		map textures/base_support/shinysupport2.tga
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		alphaGen lightingSpecular
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc gl_dst_color gl_zero
		rgbGen identity
	}
}

textures/base_support/support1rust
{
	qer_editorimage textures/base_support/support1rust.png
	{
		rgbGen identity
		map $lightmap
	}
	{
		map textures/base_support/support1rust.png
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		rgbGen identity
		alphaGen lightingSpecular
	}
	{
		map textures/base_trim/tinfx.tga
		tcGen environment
		blendFunc GL_ONE GL_ONE
		rgbGen identity
	}
	{
		map textures/base_support/support1rust.png
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/base_support/support1shiny
{
	qer_editorimage textures/base_support/support1shiny.png
	{
		map textures/effects/tinfx.png
		tcGen environment
		rgbGen identity
	}
	{
		map textures/base_support/support1shiny.png
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/base_support/support2rust
{
	qer_editorimage textures/base_support/support1rust.png
	{
		rgbGen identity
		map $lightmap
	}
	{
		map textures/base_support/support1rust.png
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/base_support/x_support3
{
	qer_editorimage textures/base_support/x_support3.png
	surfaceparm metalsteps
	surfaceparm trans
	surfaceparm alphashadow
	surfaceparm nomarks
	cull none
	nopicmip
	{
		map textures/base_support/x_support3.png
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

textures/base_support/x_support4
{
	qer_editorimage textures/base_support/x_support4.tga
	surfaceparm metalsteps
	surfaceparm trans
	surfaceparm alphashadow
	surfaceparm nomarks
	cull none
	nopicmip
	{
		map textures/base_support/x_support4.tga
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

textures/base_support/z_support
{
	qer_editorimage textures/base_support/z_support.png
	surfaceparm metalsteps
	surfaceparm trans
	surfaceparm alphashadow
	surfaceparm nomarks
	cull none
	nopicmip
	{
		map textures/base_support/z_support.png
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

// RWA: restore missing id shader definition.
textures/base_support/cable_trans
{
	surfaceparm nonsolid
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_support/cable_trans.png
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}
