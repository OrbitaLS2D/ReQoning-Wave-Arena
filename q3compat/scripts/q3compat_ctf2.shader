// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: ctf2
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/ctf2/blue_banner01
{
	qer_editorimage textures/ctf2/blue_banner01.tga
	surfaceparm alphashadow
	cull none
	{
		map textures/ctf2/blue_banner01.tga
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
		map textures/ctf2/b_dummy.jpg
		blendFunc Add
		rgbGen wave sin 1 .5 0 .5
	}
}

textures/ctf2/blue_pennant
{
	qer_editorimage textures/ctf2/blue_pennant.tga
	deformVertexes autosprite2
	tessSize 64
	deformVertexes wave 128 sin 0 5 0 .2
	deformVertexes normal .5 .2
	surfaceparm nomarks
	surfaceparm nolightmap
	{
		map textures/ctf2/blue_pennant.tga
		rgbGen identity
	}
	{
		map textures/ctf2/blue_pennant.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
}

textures/ctf2/blue_techsign01
{
	qer_editorimage textures/ctf2/blue_techsign01.tga
	surfaceparm alphashadow
	cull none
	{
		map textures/ctf2/blue_techsign01.tga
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
		map textures/ctf2/b_dummy.jpg
		blendFunc Add
		rgbGen wave sin 1 .5 0 .5
	}
}

textures/ctf2/blueteamscore
{
	qer_editorimage textures/ctf2/blueteam01.tga
	cull none
	surfaceparm nolightmap
	surfaceparm trans
	surfaceparm nomarks
	{
		map textures/ctf2/blueteam01.tga
		blendFunc Add
	}
}

textures/ctf2/jaildr_bluescroll
{
	qer_editorimage textures/ctf2/jaildr_blue.jpg
	q3map_lightimage textures/ctf2/jaildr_blue.jpg
	surfaceparm nomarks
	q3map_surfacelight 1000
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/ctf2/jaildr_blue.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		tcMod scroll 0 -.25
		rgbGen identity
	}
	{
		map textures/ctf2/jaildr_blue.blend.jpg
		rgbGen wave sin 0.5 0.5 1 1
		tcMod scroll 0 -.25
		blendFunc GL_ONE GL_ONE
	}
}

textures/ctf2/pj_baseboardb
{
	qer_editorimage textures/ctf2/pj_baseboardb.jpg
	{
		map textures/ctf2/pj_baseboardb.jpg
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc filter
		rgbGen identity
	}
	{
		map textures/ctf2/pj_baseboardb_l.jpg
		blendFunc add
		rgbGen wave sin .9 .5 0 .1
	}
}

textures/ctf2/pj_baseboardr
{
	qer_editorimage textures/ctf2/pj_baseboardr.jpg
	{
		map textures/ctf2/pj_baseboardr.jpg
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc filter
		rgbGen identity
	}
	{
		map textures/ctf2/pj_baseboardr_l.jpg
		blendFunc add
		rgbGen wave sin .9 .5 0 .1
	}
}

textures/ctf2/redteamscore
{
	qer_editorimage textures/ctf2/redteam01.tga
	cull none
	surfaceparm nolightmap
	surfaceparm trans
	surfaceparm nomarks
	{
		map textures/ctf2/redteam01.tga
		blendFunc Add
	}
}

textures/ctf2/test2_r_trans_vert
{
	qer_editorimage textures/ctf/test2_r.jpg
	surfaceparm nonsolid
	surfaceparm pointlight
	{
		map textures/ctf/test2_r.jpg
		rgbGen vertex
	}
}

textures/ctf2/test2_trans_vert
{
	qer_editorimage textures/ctf/test2.tga
	surfaceparm nonsolid
	surfaceparm pointlight
	{
		map textures/ctf/test2.tga
		rgbGen vertex
	}
}

textures/ctf2/tin_blupanel
{
	qer_editorimage textures/proto2/tin_panel.tga
	surfaceparm metalsteps
	{
		map textures/effects/envmapblue.jpg
		tcGen environment
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		map textures/proto2/tin_panel.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/ctf2/tin_redpanel
{
	qer_editorimage textures/proto2/tin_panel.tga
	surfaceparm metalsteps
	{
		map textures/effects/envmapred.jpg
		tcGen environment
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		map textures/proto2/tin_panel.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/ctf2/xblueteam01
{
	qer_editorimage textures/ctf2/blueteam01.tga
	cull none
	surfaceparm nolightmap
	surfaceparm trans
	surfaceparm nomarks
	{
		map textures/ctf2/blueteam01.tga
		blendFunc Add
		rgbGen identity
	}
}

textures/ctf2/xredteam01x
{
	qer_editorimage textures/ctf2/redteam01.tga
	cull none
	surfaceparm nolightmap
	surfaceparm trans
	surfaceparm nomarks
	{
		map textures/ctf2/redteam01.tga
		blendFunc Add
		rgbGen identity
	}
}
