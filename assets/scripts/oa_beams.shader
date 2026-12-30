// OpenArena 0.8.8 shaders (GNU GPL v2), imported for RWA.
// May replace id Quake 3 shaders of the same name; RWA and Ratmod shaders are kept.

lightningBoltNewNPM
{
	cull disable
	{
		animmap 30 textures/oafx/lbeam3.png textures/oafx/lbeam4.png textures/oafx/lbeam5.png textures/oafx/lbeam6.png textures/oafx/lbeam7.png textures/oafx/lbeam8.png textures/oafx/lbeam5.png textures/oafx/lbeam7.png 
		blendfunc add
		tcMod scale 0.5 1
		tcMod scroll -1 0
	}
	{
		animmap 40 textures/oafx/lbeam8.png textures/oafx/lbeam7.png textures/oafx/lbeam4.png textures/oafx/lbeam5.png textures/oafx/lbeam6.png textures/oafx/lbeam3.png textures/oafx/lbeam7.png textures/oafx/lbeam4.png 
		blendfunc add
		tcMod scale 0.2 1
		tcMod scroll -0.3 0
	}
}
