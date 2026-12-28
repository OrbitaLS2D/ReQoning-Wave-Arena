// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: bwhtest
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/bwhtest/crackedearth
{
	qer_editorimage textures/bwhtest/crackedearth.tga
	{
		map textures/bwhtest/crackedearth.tga
	}
}

textures/bwhtest/lightning
{
	qer_editorimage textures/bwhtest/lightning.tga
	cull disable
	{
		map textures/bwhtest/lightning.tga
		blendFunc GL_ONE GL_ONE
		tcMod turb 0 0.1 0 1
	}
}
