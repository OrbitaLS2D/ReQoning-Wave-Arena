/*
=======================================================================

DYANMIC MENU SYSTEM

=======================================================================
*/


/*
The work contained within this file is software written by various
copyright holders.  The initial contributor, Id Software holds all
copyright over their software.  However, software used and written by
and for UI Enhanced has copyrights held by the initial author of the
software.

The changes written by and for UI Enhanced are contained alongside the
original work from Id Software for convenience and ease of interoperability.

For the code contained herein that was written by Id Software, see
the license agreement on their original archive for restrictions and
limitations.

The UI Enhanced copyright owner permit free reuse of his code contained
herein, as long as the following terms are met:

----------------------------------------------------------------------
1) Credit is given in a place where users of the mod may read
   it. (Title screen, credit screen or README will do).  The
   recommended format is: "First, Last, alias, email"

2) There are no attempts to misrepresent the public as to who made the
   alterations.  The UI Enhanced copyright owner does not give permission
   for others to release software under the UI Enhanced name.
----------------------------------------------------------------------

Ian Jefferies   - HypoThermia ( uie@planetquake.com )
http://www.planetquake.com/uie
*/


#include "ui_local.h"
#include "ui_dynamicmenu.h"


#define MAX_DYNAMICDEPTH 6
// RWA: was 16 (15 characters), which cut "Capture the Flag" to "Capture the Fla"
// in the Call Vote > Mode list. Mode titles go up to 19 characters ("Instagib
// Freeze Tag"); 24 leaves room, and player names in the lists get the same room.
#define MAX_MENUSTRING 24

#define MAX_BOT_ICON 64

#define MENUICON_WIDTH 		20
#define MENUICON_HEIGHT 	20
#define MENUICON_GAP		2

#define MENUSPACE_X		4
#define MENUSPACE_Y		1



typedef struct {
	char text[MAX_MENUSTRING];
	int index;
	int id;
	qhandle_t icon;
	createHandler createSubMenu;
	eventHandler runEvent;
} dynamicitem_t;



typedef struct {
	menuframework_s menu;

	menutext_s item[MAX_MENUITEMS];
	dynamicitem_t data[MAX_MENUITEMS];
	qhandle_t	background[MAX_MENUITEMS];

	int start[MAX_DYNAMICDEPTH];
	int end[MAX_DYNAMICDEPTH];	// indicates to (last item + 1)
	int active[MAX_DYNAMICDEPTH];
	qboolean icon[MAX_DYNAMICDEPTH];

	int gametype;
	int depth;
} dynamicmenu_t;

static dynamicmenu_t s_dynamic;




/*
=======================================================================

DYANMIC MENU CORE SERVICES

=======================================================================
*/



typedef struct {
	const char* longname;
	const char* shortname;
	const char* classname;	
	qboolean loaded;
	const char* icon;

	int game;
} itemList_t;



// The machine gun is excluded from the list because it
// is the default weapon, maps usually don't have it as
// available for pickup.
static itemList_t dm_itemList[] = {
	{ "Red Armour", "ra", "item_armor_body", qfalse, "uie_icons/iconr_red", 0 },
	{ "Yel Armour", "ya", "item_armor_combat", qfalse, "uie_icons/iconr_yellow", 0 },
	{ "Mega", "mh", "item_health_mega", qfalse, "uie_icons/iconh_mega", 0},
//	{ "Machine G", "mg", "weapon_machinegun", qfalse, "uie_icons/iconw_machinegun", 0 },
	{ "Shotgun", "sg", "weapon_shotgun", qfalse, "uie_icons/iconw_shotgun", 0 },
	{ "Grenade L", "gl", "weapon_grenadelauncher", qfalse, "uie_icons/iconw_grenade", 0 },
	{ "Rocket L", "rl", "weapon_rocketlauncher", qfalse, "uie_icons/iconw_rocket", 0 },
	{ "Plasma G", "pg", "weapon_plasmagun", qfalse, "uie_icons/iconw_plasma", 0 },
	{ "Lightning", "lg", "weapon_lightning", qfalse, "uie_icons/iconw_lightning", 0 },
	{ "Railgun", "rg", "weapon_railgun", qfalse, "uie_icons/iconw_railgun", 0 },
	{ "BFG10k", "bfg", "weapon_bfg", qfalse, "uie_icons/iconw_bfg", 0 },
	{ "Quad", "quad", "item_quad", qfalse, "uie_icons/quad", 0 },
	{ "Regen", "regen", "item_regen", qfalse, "uie_icons/regen", 0 },
	{ "Invis", "invis", "item_invis", qfalse, "uie_icons/invis", 0 },
	{ "Btl Suit", "bs", "item_enviro", qfalse, "uie_icons/envirosuit", 0 },
	{ "Haste", "haste", "item_haste", qfalse, "uie_icons/haste", 0 }
};


static int dm_numMenuItems = sizeof(dm_itemList)/sizeof(dm_itemList[0]);



/*
=================
DynamicMenu_ItemShortname
=================
*/
const char* DynamicMenu_ItemShortname(int index)
{
	return dm_itemList[index].shortname;
}







/*
=================
DynamicMenu_AddListOfItems
=================
*/
void DynamicMenu_AddListOfItems( int exclude, createHandler crh, eventHandler evh )
{
	int i;

	for (i = 0; i < dm_numMenuItems; i++)
	{
		if (!dm_itemList[i].loaded)
			continue;

		if (dm_itemList[i].game && dm_itemList[i].game != s_dynamic.gametype)
			continue;

		if (!DynamicMenu_AddIconItem(dm_itemList[i].longname, i, dm_itemList[i].icon, crh, evh))
			continue;

		if (i == exclude)
		{
			// gray the item
			s_dynamic.item[s_dynamic.end[ s_dynamic.depth - 1] - 1].generic.flags |= QMF_GRAYED;
		}
	}
}



/*
=================
DynamicMenu_InitMapItems
=================
*/
static void DynamicMenu_InitMapItems( void )
{
	int		i, j;
	char	items[MAX_ITEMS+1];
	int 	type;

	for (i = 0; i < dm_numMenuItems; i++)
		dm_itemList[i].loaded = qfalse;

	trap_GetConfigString( CS_ITEMS, items, sizeof(items) );
	for ( i = 1; i < bg_numItems; i++)
	{
		if (items[i] != '1')
			continue;

		// locate item on our list
		type = bg_itemlist[i].giType;
		for (j = 0 ; j < dm_numMenuItems; j++)
		{
			if (!Q_stricmp(bg_itemlist[i].classname, dm_itemList[j].classname))
			{
				dm_itemList[j].loaded = qtrue;
				break;
			}
		}
	}
}


/*
=================
DynamicMenu_AddListOfPlayers
=================
*/
void DynamicMenu_AddListOfPlayers( int type, createHandler crh, eventHandler evh )
{
	uiClientState_t	cs;
	int		numPlayers;
	int		isBot;
	int		n;
	char	info[MAX_INFO_STRING];
	char	boticon[MAX_BOT_ICON];
	char 	name[64];
	int 	playerTeam, team;
	int 	depth;

	trap_GetConfigString( CS_SERVERINFO, info, sizeof(info) );
	numPlayers = atoi( Info_ValueForKey( info, "sv_maxclients" ) );

	trap_GetClientState( &cs );
	trap_GetConfigString( CS_PLAYERS + cs.clientNum, info, MAX_INFO_STRING );
	playerTeam = atoi(Info_ValueForKey(info, "t"));

	depth = s_dynamic.depth - 1;
	for( n = 0; n < numPlayers; n++ ) {
		trap_GetConfigString( CS_PLAYERS + n, info, MAX_INFO_STRING );

		if (n == cs.clientNum)
			continue;

		isBot = atoi( Info_ValueForKey( info, "skill" ) );
		if( (type & PT_BOTONLY) && !isBot ) {
			continue;
		}

		if( (type & PT_PLAYERONLY) && isBot ) {
			continue;
		}

		team = atoi(Info_ValueForKey(info, "t"));
		if ((type & PT_FRIENDLY) && team != playerTeam)
			continue;

		if ((type & PT_ENEMY) && team == playerTeam)
			continue;

		Q_strncpyz(name, Info_ValueForKey(info, "n"), 64);
		Q_CleanStr(name);

		if (!name[0])
			continue;

		if (type & PT_EXCLUDEPARENT && depth >= 1)
		{
			// depth has been increased by init of (sub)menu
			if (!Q_stricmp(name, s_dynamic.data[s_dynamic.active[depth - 1]].text))
				continue;
		}

		if (type & PT_EXCLUDEGRANDPARENT && depth >= 2)
		{
			// depth has been increased by init of (sub)menu
			if (!Q_stricmp(name, s_dynamic.data[s_dynamic.active[depth - 2]].text))
				continue;
		}

		UI_ServerPlayerIcon(Info_ValueForKey(info, "model"), boticon, MAX_BOT_ICON);

		DynamicMenu_AddIconItem(name, 0, boticon, crh, evh);
	}
}





/*
=======================================================================

DYANMIC MENU

=======================================================================
*/



/*
=================
DynamicMenu_Depth
=================
*/
int DynamicMenu_Depth(void)
{
	return s_dynamic.depth;
}



/*
=================
DynamicMenu_ActiveIdAtDepth
=================
*/
int DynamicMenu_ActiveIdAtDepth(int depth)
{
	return s_dynamic.data[s_dynamic.active[depth - 1]].id;
}




/*
=================
DynamicMenu_ActiveIndexAtDepth
=================
*/
int DynamicMenu_ActiveIndexAtDepth(int depth)
{
	return s_dynamic.active[depth - 1];
}


/*
=================
DynamicMenu_IdAtIndex
=================
*/
int DynamicMenu_IdAtIndex(int index)
{
	return s_dynamic.data[index].id;
}



/*
=================
DynamicMenu_StringAtIndex
=================
*/
const char* DynamicMenu_StringAtIndex(int index)
{
	return s_dynamic.data[index].text;
}



/*
=================
DynamicMenu_SetFlags
=================
*/
void DynamicMenu_SetFlags(int depth, int id, int flags)
{
	int i;

	for (i = s_dynamic.start[depth - 1]; i < s_dynamic.end[depth - 1]; i++) {
		if (s_dynamic.data[i].id == id) {
			s_dynamic.item[i].generic.flags |= flags;
			return;
		}
	}
}




/*
=================
DynamicMenu_InitSubMenu
=================
*/
qboolean DynamicMenu_SubMenuInit( void)
{
	int pos;

	if (s_dynamic.depth == MAX_DYNAMICDEPTH)
		return qfalse;

	if (s_dynamic.depth == 0)
		pos = 0;
	else
		pos = s_dynamic.end[s_dynamic.depth - 1];

	if (pos == MAX_MENUITEMS)
		return qfalse;

	s_dynamic.depth++;
	s_dynamic.active[s_dynamic.depth - 1] = -1;
	s_dynamic.start[s_dynamic.depth - 1] = pos;
	s_dynamic.end[s_dynamic.depth - 1] = pos;

    s_dynamic.background[s_dynamic.depth - 1] = 0;

	return qtrue;
}




/*
=================
DynamicMenu_AddIconItem
=================
*/
qboolean DynamicMenu_AddIconItem( const char* string, int id, const char* icon, createHandler crh, eventHandler evh)
{
	int index, depth;

	depth = s_dynamic.depth - 1;
	index = s_dynamic.end[depth];

	if (index == MAX_MENUITEMS)
		return qfalse;

	// can't have submenu and event attached to menu item
	if (crh && evh)
		return qfalse;

	if (!string || !string[0])
		string = "[no text]";

	s_dynamic.data[index].index = index;
	s_dynamic.data[index].id = id;
	s_dynamic.data[index].createSubMenu = crh;
	s_dynamic.data[index].runEvent = evh;
	Q_strncpyz(s_dynamic.data[index].text, string, MAX_MENUSTRING);

	if (icon) {
		s_dynamic.data[index].icon = trap_R_RegisterShaderNoMip(icon);
	}
	else {
		s_dynamic.data[index].icon = 0;
	}

	s_dynamic.end[depth]++;

	return qtrue;
}




/*
=================
DynamicMenu_AddItem
=================
*/
qboolean DynamicMenu_AddItem( const char* string, int id, createHandler crh, eventHandler evh)
{
	return DynamicMenu_AddIconItem(string, id, NULL, crh, evh);
}



/*
=================
DynamicMenu_AddBackground
=================
*/
void DynamicMenu_AddBackground( const char* background)
{
	if (!background || !background[0])
		return;

	s_dynamic.background[ s_dynamic.depth - 1 ] = trap_R_RegisterShaderNoMip(background);
}



/*
=================
DynamicMenu_FinishInitSubMenu
=================
*/
void DynamicMenu_FinishSubMenuInit( void )
{
	int depth;
	int width, maxwidth;
	int height, lineheight;
	int posx, posy;
	int i, count, start, active;
	float scale;
	menutext_s* ptr;
	qboolean submenu;
	qboolean icon;

	depth = s_dynamic.depth - 1;

	// find the widest item
	submenu = qfalse;
	icon = qfalse;
	maxwidth = 0;
	start = s_dynamic.start[depth];
	count = s_dynamic.end[depth] - start;
	for ( i = 0; i < count; i++)
	{
		width = UI_ProportionalStringWidth(s_dynamic.data[i + start].text);
		if (width > maxwidth)
			maxwidth = width;

		if (s_dynamic.data[i + start].createSubMenu)
			submenu = qtrue;

		if (s_dynamic.data[i + start].icon)
			icon = qtrue;
	}

	scale = UI_ProportionalSizeScale(UI_SMALLFONT);
	if (submenu)
	{
		maxwidth += UI_ProportionalStringWidth(" \r");	// space and submenu pointer
	}

	maxwidth *= scale;

	if (icon)
		maxwidth += MENUICON_WIDTH + MENUICON_GAP;

	s_dynamic.icon[depth] = icon;

	// determine the position of the menu
	lineheight = PROP_HEIGHT * scale + 2*MENUSPACE_Y;
	height = count * lineheight;

	if (depth == 0)
	{
		posy = 240 - height/2;
		posx = 0;
	}
	else
	{
		active = s_dynamic.active[depth - 1];
		posx = s_dynamic.item[active].generic.right;
		posy = s_dynamic.item[active].generic.top;

		if (posy + height > 480 - 64)
			posy = 480 - 64 - height;
	}

	for (i = 0; i < count; i++)
	{
		ptr = &s_dynamic.item[start + i];

		ptr->generic.x = posx + MENUSPACE_X;
		ptr->generic.y = posy + i*lineheight + MENUSPACE_Y;

		ptr->generic.left = posx;
		ptr->generic.right = posx + maxwidth + 2*MENUSPACE_X;
		ptr->generic.top = posy + i*lineheight;
		ptr->generic.bottom = posy + (i+1)*lineheight - 1;

		ptr->generic.flags &= ~(QMF_HIDDEN|QMF_INACTIVE);
	}
}




/*
=================
DynamicMenu_OnActiveList
=================
*/
qboolean DynamicMenu_OnActiveList( int index )
{
	int depth;
	int i;

	depth = s_dynamic.depth;

	for ( i = 0; i < depth ; i++)
		if (s_dynamic.active[i] == index)
			return qtrue;

	return qfalse;
}



/*
=================
DynamicMenu_DrawBackground
=================
*/
static void DynamicMenu_DrawBackground( int depth )
{
	int x, y, w, h;
	int first, last;

	if (!s_dynamic.background[depth])
		return;

	first = s_dynamic.start[depth];
	last = s_dynamic.end[depth] - 1;

	x = s_dynamic.item[first].generic.left;
	y = s_dynamic.item[first].generic.top;

	w = s_dynamic.item[first].generic.right - x;
	h = s_dynamic.item[last].generic.bottom - y;

	UI_DrawHandlePic(x, y, w, h, s_dynamic.background[ depth ]);
}



/*
=================
DynamicMenu_MenuItemDraw
=================
*/
static void DynamicMenu_MenuItemDraw( void* self )
{
	int		x;
	int		y;

	int		w,h;
	float *	color;
	int		style;
	menutext_s* t;
	vec4_t	tmp_color;
	int 	depth;

	t = (menutext_s*)self;

	depth = DynamicMenu_DepthOfIndex(t->generic.id) - 1;

	if (s_dynamic.start[depth] == t->generic.id)
		DynamicMenu_DrawBackground(depth);

	// draw the background;
	x = t->generic.left;
	y = t->generic.top;
	w = t->generic.right - x;
	h = t->generic.bottom - y;

	tmp_color[0] = 1.0;
	tmp_color[1] = 1.0;
	tmp_color[2] = 1.0;
	if (DynamicMenu_OnActiveList(t->generic.id))
	{
		tmp_color[3] = 0.33;
	}
	else
	{
		tmp_color[3] = 0.1;
	}

	UI_FillRect(x, y, w, h, tmp_color);

	// draw the icon if present
	x = t->generic.x;
	y = t->generic.y;

	if (s_dynamic.data[ t->generic.id ].icon) {
		tmp_color[3] = 0.8;

		if (t->generic.flags & QMF_GRAYED)
			tmp_color[3] = 0.5;

		trap_R_SetColor(tmp_color);
		UI_DrawHandlePic(x, y, MENUICON_WIDTH, MENUICON_HEIGHT, s_dynamic.data[ t->generic.id ].icon);
		trap_R_SetColor(NULL);
	}

	if (s_dynamic.icon[depth])
		x += (MENUICON_WIDTH + MENUICON_GAP);


	// draw the text
	if (t->generic.flags & QMF_GRAYED)
		color = text_color_disabled;
	else
		color = t->color;

	style = t->style;
	if( t->generic.flags & QMF_PULSEIFFOCUS ) {
		if( Menu_ItemAtCursor( t->generic.parent ) == t ) {
			style |= UI_PULSE;
		}
		else {
			style |= UI_INVERSE;
		}
	}

	UI_DrawProportionalString( x, y, t->string, style, color );


	// draw the cursor for submenu if needed
	x = t->generic.left + w;
	if (s_dynamic.data[ t->generic.id ].createSubMenu)
	{
		UI_DrawChar( x, y, 13, style|UI_RIGHT, color);
	}
}




/*
=================
DynamicMenu_MenuDraw
=================
*/
static void DynamicMenu_MenuDraw( void )
{
//	UI_DrawString(0, 0, va("depth:%i", s_dynamic.depth), UI_SMALLFONT, color_white);
//	UI_DrawString(0, 32, va("active: %i %i %i", s_dynamic.active[0], s_dynamic.active[1], s_dynamic.active[2] ), UI_SMALLFONT, color_white);

	Menu_Draw(&s_dynamic.menu);
}




/*
=================
DynamicMenu_DepthOfIndex
=================
*/
int DynamicMenu_DepthOfIndex( int pos )
{
	int i;
	int maxdepth, depth;

	maxdepth = s_dynamic.depth;
	depth = 0;
	for (i = 0; i < maxdepth; i++)
	{
		if (pos < s_dynamic.end[i])
		{
			depth = i + 1;
			break;
		}
	}

	return depth;
}



/*
=================
DynamicMenu_SetFocus
=================
*/
void DynamicMenu_SetFocus( int pos )
{
	int i;
	int depth, newdepth;

	depth = s_dynamic.depth;
	newdepth = DynamicMenu_DepthOfIndex(pos);

	if (newdepth == 0)
	{
		Com_Printf("SetFocus: index %i outside menu\n", pos);
		return;
	}

	s_dynamic.active[ newdepth - 1 ] = pos;
	s_dynamic.depth = newdepth;

	// hide any previous submenus
	if (newdepth < depth)
	{
		for (i = s_dynamic.start[ newdepth ]; i < s_dynamic.end[depth - 1]; i++)
		{
			s_dynamic.item[i].generic.flags |= (QMF_HIDDEN|QMF_INACTIVE);
			s_dynamic.item[i].generic.flags &= ~QMF_GRAYED;
		}
	}

	s_dynamic.active[newdepth - 1] = pos;

	// show this one (if needed)
	if (s_dynamic.data[pos].createSubMenu)
		s_dynamic.data[pos].createSubMenu();
}


/*
=================
DynamicMenu_ClearFocus
=================
*/
void DynamicMenu_ClearFocus( int pos )
{
}



/*
=================
DynamicMenu_ActivateControl
=================
*/
static void DynamicMenu_ActivateControl( int pos )
{
	int i;
	int depth;

	depth = DynamicMenu_DepthOfIndex(pos);

	if (depth == 0)
	{
		Com_Printf("ActivateControl: index %i outside menu\n", pos);
		return;
	}

	// not at the deepest level, can't be a command
	if (depth < s_dynamic.depth)
		return;

	if (s_dynamic.data[pos].runEvent)
		s_dynamic.data[pos].runEvent(pos);
	else
		Com_Printf("ActivateControl: index %i has no event\n", pos);
}



/*
=================
DynamicMenu_MenuEvent
=================
*/
static void DynamicMenu_MenuEvent( void* self, int event )
{
	menutext_s* t;

	t = (menutext_s*)self;

	switch (event)
	{
	case QM_GOTFOCUS:
		DynamicMenu_SetFocus(t->generic.id);
		break;
	case QM_LOSTFOCUS:
		DynamicMenu_ClearFocus(t->generic.id);
		break;
	case QM_ACTIVATED:
		DynamicMenu_ActivateControl(t->generic.id);
		break;
	}
}





/*
=================
DynamicMenu_MenuInit
=================
*/
void DynamicMenu_MenuInit( qboolean full, qboolean wrap)
{
	int i;

	memset(&s_dynamic.menu, 0, sizeof(dynamicmenu_t));

	s_dynamic.gametype = (int)trap_Cvar_VariableValue("g_gametype");

	s_dynamic.menu.draw = DynamicMenu_MenuDraw;
	s_dynamic.menu.fullscreen = full;
	s_dynamic.menu.wrapAround = wrap;

	// start up the menu system
	s_dynamic.depth = 0;

	// force as top level menu
	trap_Key_SetCatcher( KEYCATCH_UI );
	uis.menusp = 0;

	// set menu cursor to a nice location
	uis.cursorx = 50;
	uis.cursory = 240;

	for (i = 0; i < MAX_MENUITEMS; i++)
	{
		s_dynamic.item[i].generic.type = MTYPE_PTEXT;
		s_dynamic.item[i].generic.flags = QMF_INACTIVE|QMF_HIDDEN|QMF_NODEFAULTINIT|QMF_PULSEIFFOCUS;
		s_dynamic.item[i].generic.ownerdraw = DynamicMenu_MenuItemDraw ;
		s_dynamic.item[i].generic.callback = DynamicMenu_MenuEvent ;
		s_dynamic.item[i].generic.id = i;
		s_dynamic.item[i].string = s_dynamic.data[i].text;
		s_dynamic.item[i].style = UI_SMALLFONT|UI_DROPSHADOW;
		// RWA: RWA menu theme color
		s_dynamic.item[i].color = color_menu;

		Menu_AddItem(&s_dynamic.menu, &s_dynamic.item[i]);
	}

	DynamicMenu_InitMapItems();

	UI_PushMenu( &s_dynamic.menu );
}







