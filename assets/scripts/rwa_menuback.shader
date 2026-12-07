// RWA_MENUBACK.SHADER
//
// RWA: 16:9 main menu / error menu background (title painted in).
// Drawn full window by UI_Refresh for showlogo menus. The "menuback"
// shader in gfx.shader uses the same art as a fallback if this one fails
// to load.

rwa_menuback
{
	nopicmip
	nomipmaps
	{
		map ui/assets/rwa_menuback.jpg
		rgbGen identity
	}
}
