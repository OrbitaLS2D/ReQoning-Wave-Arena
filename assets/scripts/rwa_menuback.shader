// RWA_MENUBACK.SHADER
//
// RWA: 16:9 main menu / error menu background (title painted in).
// Drawn full window by UI_Refresh for showlogo menus; the id "menuback"
// shader is left alone and is still used by the connect screen and as
// the fallback if this one fails to load.

rwa_menuback
{
	nopicmip
	nomipmaps
	{
		map ui/assets/rwa_menuback.jpg
		rgbGen identity
	}
}
