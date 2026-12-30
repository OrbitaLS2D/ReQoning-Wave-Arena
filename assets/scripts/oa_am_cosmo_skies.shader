// OpenArena 0.8.8 shaders (GNU GPL v2), imported for RWA.
// May replace id Quake 3 shaders of the same name; RWA and Ratmod shaders are kept.

textures/cosmo_skies/tim_tourney3
{
	qer_editorimage textures/skies/s18.png
	surfaceparm noimpact
	surfaceparm nolightmap
	surfaceparm nomarks
	surfaceparm sky
	q3map_lightimage textures/skies/s17.png
	q3map_surfacelight 80
	q3map_sun .5 .5 .5 100 65 90
	skyparms - 1024 -
	{
		map textures/skies/s18.png
		tcmod scale 2 3
		tcmod scroll 0.03 0.03
	}
	{
		map textures/skies/s14.png
		blendfunc add
		tcmod scale 3 2
		tcmod scroll 0.015 0.015
	}
}
