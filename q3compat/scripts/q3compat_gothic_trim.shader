// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: gothic_trim
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/gothic_trim/barbedwire
{
	qer_editorimage textures/gothic_trim/barbedwire.tga
	surfaceparm trans
	cull disable
	{
		map textures/gothic_trim/barbedwire.tga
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

textures/gothic_trim/baseboard09_p_shiny
{
	qer_editorimage textures/gothic_trim/baseboard09_p_shiny.tga
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_trim/baseboard09_p_shiny.tga
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		alphaGen lightingspecular
		rgbGen identity
	}
}

textures/gothic_trim/border6_trans
{
	qer_editorimage textures/gothic_trim/border6.jpg
	surfaceparm nonsolid
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_trim/border6.jpg
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/gothic_trim/chrome_rivet
{
	qer_editorimage textures/gothic_trim/chrome_rivet.tga
	{
		map textures/effects/tinfx.tga
		tcGen environment
		rgbGen identity
	}
	{
		map textures/gothic_trim/chrome_rivet.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/gothic_trim/gothgrate3
{
	qer_editorimage textures/gothic_trim/gothgrate3.tga
	surfaceparm metalsteps
	cull none
	{
		map textures/gothic_trim/gothgrate3.tga
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
		alphaFunc GT0
		depthWrite
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
		depthFunc equal
	}
}

textures/gothic_trim/hellodolly
{
	qer_editorimage textures/gothic_trim/metalbase13_d.tga
	{
		map textures/gothic_block/blocks10.jpg
		rgbGen identity
	}
	{
		map textures/gothic_trim/metalbase13_d.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
	}
	{
		rgbGen identity
		map $lightmap
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/gothic_trim/km_arena1tower4_shiny
{
	qer_editorimage textures/gothic_trim/km_arena1tower4_shiny.tga
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_trim/km_arena1tower4_shiny.tga
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		rgbGen identity
		alphaGen lightingSpecular
	}
}

textures/gothic_trim/km_arena1tower4fx
{
	qer_editorimage textures/gothic_trim/km_arena1tower4fx.tga
	{
		map textures/effects/tinfx.tga
		tcGen environment
		rgbGen identity
	}
	{
		map textures/gothic_trim/km_arena1tower4fx.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/gothic_trim/km_arena1towerblue
{
	qer_editorimage textures/gothic_trim/km_arena1towerblue.tga
	{
		map textures/effects/tinfx.tga
		tcGen environment
		rgbGen identity
	}
	{
		map textures/gothic_trim/km_arena1towerblue.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/gothic_trim/metalbase02b_iron
{
	qer_editorimage textures/gothic_trim/metalbase02_b.tga
	{
		map textures/gothic_wall/iron01_e.jpg
		rgbGen identity
	}
	{
		map textures/gothic_trim/metalbase02_b.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/gothic_trim/metalbase02c_iron
{
	qer_editorimage textures/gothic_trim/metalbase02_c.tga
	{
		map textures/gothic_wall/iron01_e.jpg
		rgbGen identity
	}
	{
		map textures/gothic_trim/metalbase02_c.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/gothic_trim/metalbase03a_brick
{
	qer_editorimage textures/gothic_trim/metalbase03_a.tga
	{
		map textures/gothic_wall/streetbricks10.jpg
		tcMod scale 2 2
		rgbGen identity
	}
	{
		map textures/gothic_trim/metalbase03_a.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/gothic_trim/metalbase03b_iron
{
	qer_editorimage textures/gothic_trim/metalbase03_b.tga
	{
		map textures/gothic_wall/iron01_e.jpg
		rgbGen identity
	}
	{
		map textures/gothic_trim/metalbase03_b.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/gothic_trim/metalbase03c_iron
{
	qer_editorimage textures/gothic_trim/metalbase03_c.tga
	{
		map textures/gothic_wall/iron01_e.jpg
		rgbGen identity
	}
	{
		map textures/gothic_trim/metalbase03_c.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/gothic_trim/metalbase03d_iron
{
	qer_editorimage textures/gothic_trim/metalbase03_d.tga
	{
		map textures/gothic_wall/iron01_e.jpg
		rgbGen identity
	}
	{
		map textures/gothic_trim/metalbase03_d.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/gothic_trim/metalbase09b_iron
{
	qer_editorimage textures/gothic_trim/metalbase09_b.tga
	{
		map textures/gothic_wall/iron01_e.jpg
		rgbGen identity
	}
	{
		map textures/gothic_trim/metalbase09_b.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/gothic_trim/metalbase09d_iron
{
	qer_editorimage textures/gothic_trim/metalbase09_d.tga
	{
		map textures/gothic_wall/iron01_e.jpg
		rgbGen identity
	}
	{
		map textures/gothic_trim/metalbase09_d.tga
		rgbGen identity
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/gothic_trim/metalbase09e_iron
{
	qer_editorimage textures/gothic_trim/metalbase09_e.tga
	{
		map textures/gothic_wall/iron01_e.jpg
		rgbGen identity
	}
	{
		map textures/gothic_trim/metalbase09_e.tga
		rgbGen identity
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/gothic_trim/metalsupport4b_trans
{
	qer_editorimage textures/gothic_trim/metalsupport4b.jpg
	surfaceparm nonsolid
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_trim/metalsupport4b.jpg
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/gothic_trim/metalsupport4j_trans
{
	qer_editorimage textures/gothic_trim/metalsupport4j.jpg
	surfaceparm nonsolid
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_trim/metalsupport4j.jpg
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/gothic_trim/pitted_rust2_trans
{
	qer_editorimage textures/gothic_trim/pitted_rust2.jpg
	surfaceparm nonsolid
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_trim/pitted_rust2.jpg
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/gothic_trim/pitted_rust3_trans
{
	qer_editorimage textures/gothic_trim/pitted_rust3.jpg
	surfaceparm nonsolid
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_trim/pitted_rust3.jpg
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/gothic_trim/pr3t
{
	qer_editorimage textures/gothic_trim/pitted_rust3.jpg
	surfaceparm nonsolid
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_trim/pitted_rust3.jpg
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/gothic_trim/supportborderside_shiney
{
	qer_editorimage textures/gothic_trim/xsupportborderside_shiney.tga
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_trim/xsupportborderside_shiney.tga
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		rgbGen identity
		alphaGen lightingSpecular
	}
}

textures/gothic_trim/tongue_bone
{
	qer_editorimage textures/gothic_trim/tongue_bone.jpg
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_trim/tongue_bone.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/gothic_trim/tongue_bone.blend.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.5 0.5 0 0.2
	}
}

textures/gothic_trim/x_noblight
{
	qer_editorimage textures/gothic_trim/x_noblight.tga
	q3map_lightimage textures/gothic_trim/x_noblightfx.jpg
	q3map_surfacelight 100
	{
		map textures/sfx/firegorre2.jpg
		tcMod scroll .1 1
		tcMod scale 1 1
	}
	{
		map textures/gothic_trim/x_noblight.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
	{
		map textures/gothic_trim/x_noblightfx.jpg
		blendFunc add
		rgbGen wave sin .5 .5 0 .1
	}
}
