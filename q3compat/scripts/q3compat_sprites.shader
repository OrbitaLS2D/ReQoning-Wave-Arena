// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: sprites
// Part of rwapak5-q3compat.pk3. Original RWA definition: rendering parameters follow
// stock Q3/TA behaviour so stock and third-party maps play the same.
// Note: stock Q3/TA define the shader "sprites/plasma2" but ship no sprites/plasma2
// image in any pak, so this clean-room definition uses RWA's existing plasma sprite
// (sprites/plasmaa.tga) with the same additive, two-sided sprite behaviour.

sprites/plasma2
{
	cull disable
	{
		map sprites/plasmaa.tga
		blendfunc GL_ONE GL_ONE
	}
}
