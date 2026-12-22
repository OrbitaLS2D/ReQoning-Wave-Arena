// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: natestah
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/natestah/leaf2
{
	qer_editorimage textures/natestah/leaf2.tga
	surfaceparm alphashadow
	cull disable
	{
		map textures/natestah/leaf2.tga
		rgbGen Vertex
		depthWrite
		alphaFunc GE128
	}
	{
		map $lightmap
		blendFunc filter
		rgbGen identity
	}
}

textures/natestah/nateswater
{
	qer_editorimage textures/natestah/nateswater.jpg
	surfaceparm nonsolid
	surfaceparm trans
	surfaceparm water
	cull disable
	deformVertexes wave 64 sin 0.25 0.25 0 0.5
	qer_trans 0.5
	q3map_globaltexture
	{
		map textures/natestah/nateswater.jpg
		blendFunc add
		rgbGen identity
		tcMod scale 0.5 0.5
		tcMod scroll 0.025 0.01
	}
	{
		map textures/liquids/pool3d_3e.jpg
		blendFunc GL_dst_color GL_one
		tcMod scale -.5 -.5
		tcMod scroll .025 .025
	}
	{
		map $lightmap
		blendFunc filter
		rgbGen identity
	}
}

textures/natestah/nateweb
{
	qer_editorimage textures/natestah/nateweb.tga
	surfaceparm noimpact
	surfaceparm nomarks
	surfaceparm trans
	surfaceparm nolightmap
	cull disable
	{
		map textures/natestah/nateweb.tga
		blendFunc add
		rgbGen identity
	}
}
