// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: gothic_door
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/gothic_door/door02_bred2_shiny
{
	qer_editorimage textures/gothic_door/door02_bred2.png
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_door/door02_bred2.png
		blendFunc GL_dst_color GL_SRC_ALPHA
		alphaGen lightingspecular
		rgbGen identity
	}
}

textures/gothic_door/door02_eblue2_shiny
{
	qer_editorimage textures/gothic_door/door02_eblue2.png
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_door/door02_eblue2.png
		blendFunc GL_dst_color GL_SRC_ALPHA
		alphaGen lightingspecular
		rgbGen identity
	}
}

textures/gothic_door/door02_i_ornate5_fin
{
	qer_editorimage textures/gothic_door/door02_i_ornate5_fin.png
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_door/door02_i_ornate5_fin.png
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		rgbGen identity
		alphaGen lightingSpecular
	}
}

textures/gothic_door/skullarch_b
{
	qer_editorimage textures/gothic_door/skullarch_b.png
	{
		map textures/sfx/firegorre.png
		tcMod scroll 0 1
		tcMod turb 0 .25 0 5.6
		tcMod scale 1.5 1.5
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		map textures/gothic_door/skullarch_b.png
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc filter
		rgbGen identity
	}
}
