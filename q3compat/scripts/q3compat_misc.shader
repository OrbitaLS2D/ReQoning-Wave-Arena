// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: misc
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/blueteam1
{
	qer_editorimage textures/base_wall2/blueteam1.jpg
	{
		map textures/base_wall2/blueteam1.jpg
		rgbGen identity
	}
}

textures/redteam1
{
	qer_editorimage textures/base_wall2/redteam1.jpg
	{
		map textures/base_wall2/redteam1.jpg
		rgbGen identity
	}
}

textures/screenswitch
{
	qer_editorimage textures/base_wall2/blankscreen.jpg
	{
		map textures/base_wall2/blankscreen.jpg
		rgbGen identity
	}
}

textures/vector
{
	qer_editorimage textures/gothic_block/blocks10.jpg
	nomipmaps
	{
		map textures/gothic_block/blocks10.jpg
		tcGen vector ( 0.0001 0.0001 0.0001 ) ( 0 0 0 )
		tcMod scroll 0.01 0
		rgbGen identity
	}
}
