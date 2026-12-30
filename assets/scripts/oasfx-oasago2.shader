// OpenArena 0.8.8 shaders (GNU GPL v2), imported for RWA.
// May replace id Quake 3 shaders of the same name; RWA and Ratmod shaders are kept.

textures/sfx/flame-oasago
{
	q3map_lightimage textures/sfx/flame1-blend.png
	qer_editorimage textures/sfx/flame1.png
	surfaceparm nolightmap
	surfaceparm nomarks
	cull disable
	q3map_surfacelight 30000
	q3map_flare flareShader-lava
	deformVertexes wave 194 sin 0 1 0 .6
	{
		animmap 10 textures/sfx/flame2.png textures/sfx/flame3.png textures/sfx/flame4.png textures/sfx/flame5.png textures/sfx/flame6.png textures/sfx/flame7.png textures/sfx/flame8.png textures/sfx/flame1.png
		blendfunc gl_src_alpha gl_one
		alphaGen wave sawtooth 0 1 0 10 
	}
	{
		animmap 10 textures/sfx/flame1.png textures/sfx/flame2.png textures/sfx/flame3.png textures/sfx/flame4.png textures/sfx/flame5.png textures/sfx/flame6.png textures/sfx/flame7.png textures/sfx/flame8.png 
		blendfunc gl_src_alpha gl_one
		alphaGen wave inversesawtooth 0 1 0 10 
	}
	{
		map textures/sfx/flameball.jpg
		blendfunc add
		rgbgen wave sin .4 .1 .5 2
	}
}

textures/sfx/r_flame-oasago
{
	q3map_lightimage textures/sfx/r_flame1-blend.png
	qer_editorimage textures/sfx/r_flame1.png
	surfaceparm nolightmap
	surfaceparm nomarks
	cull disable
	q3map_surfacelight 30000
	q3map_flare flareShader-lava
	deformVertexes wave 194 sin 0 1 0 .6
	{
		animmap 10 textures/sfx/r_flame2.png textures/sfx/r_flame3.png textures/sfx/r_flame4.png textures/sfx/r_flame5.png textures/sfx/r_flame6.png textures/sfx/r_flame7.png textures/sfx/r_flame8.png textures/sfx/r_flame1.png
		blendfunc gl_src_alpha gl_one
		alphaGen wave sawtooth 0 1 0 10 
	}
	{
		animmap 10 textures/sfx/r_flame1.png textures/sfx/r_flame2.png textures/sfx/r_flame3.png textures/sfx/r_flame4.png textures/sfx/r_flame5.png textures/sfx/r_flame6.png textures/sfx/r_flame7.png textures/sfx/r_flame8.png 
		blendfunc gl_src_alpha gl_one
		alphaGen wave inversesawtooth 0 1 0 10 
	}
	{
		map textures/sfx/r_flameball.jpg
		blendfunc add
		rgbgen wave sin .4 .1 .5 2
	}
}

textures/sfx/b_flame-oasago
{
	q3map_lightimage textures/sfx/b_flame1-blend.png
	qer_editorimage textures/sfx/b_flame1.png
	surfaceparm nolightmap
	surfaceparm nomarks
	cull disable
	q3map_surfacelight 30000
	q3map_flare flareShader-lava
	deformVertexes wave 194 sin 0 1 0 .6
	{
		animmap 10 textures/sfx/b_flame2.png textures/sfx/b_flame3.png textures/sfx/b_flame4.png textures/sfx/b_flame5.png textures/sfx/b_flame6.png textures/sfx/b_flame7.png textures/sfx/b_flame8.png textures/sfx/b_flame1.png
		blendfunc gl_src_alpha gl_one
		alphaGen wave sawtooth 0 1 0 10 
	}
	{
		animmap 10 textures/sfx/b_flame1.png textures/sfx/b_flame2.png textures/sfx/b_flame3.png textures/sfx/b_flame4.png textures/sfx/b_flame5.png textures/sfx/b_flame6.png textures/sfx/b_flame7.png textures/sfx/b_flame8.png 
		blendfunc gl_src_alpha gl_one
		alphaGen wave inversesawtooth 0 1 0 10 
	}
	{
		map textures/sfx/b_flameball.jpg
		blendfunc add
		rgbgen wave sin .4 .1 .5 2
	}
}
