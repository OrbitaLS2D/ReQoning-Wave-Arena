// Copyright (C) 1999-2000 Id Software, Inc.
//
/*
=======================================================================

MULTIPLAYER MENU (SERVER BROWSER)

=======================================================================
*/


#include "ui_local.h"
#include "../game/q_shared.h"


#define REFRESH_DELAY			10	  // in ms
#define MAX_RESPONSE_TIME		10000 // in ms
#define MAX_GLOBALSERVERS		MAX_GLOBAL_SERVERS
#define MAX_PINGLISTSIZE		MAX_PINGREQUESTS*8
#define MAX_ADDRESSLENGTH		64
#define MAX_HOSTNAMELENGTH		26
#define MAX_MAPNAMELENGTH		11
#define MAX_GAMENAMELENGTH		8
#define MAX_LISTBOXITEMS		512
#define MAX_LOCALSERVERS		512
#define MAX_STATUSLENGTH		64

#define MAX_LISTBOXWIDTH		MAX_HOSTNAMELENGTH + 1 + MAX_MAPNAMELENGTH + 1 + 5 /*players/max*/ + 1 + MAX_GAMENAMELENGTH + 1 + 3 /*netname*/ + 1 + 3 /*ping*/

#define MAX_LISTBOXWIDTH_BUF	MAX_LISTBOXWIDTH + 2 /*color ping */ + 1 /*zero termination*/

#define FILTER_CAPTION_CHARS	13

#define ART_BACK0				"menu/art/back_0"
#define ART_BACK1				"menu/art/back_1"
#define ART_CREATE0				"menu/art/create_0"
#define ART_CREATE1				"menu/art/create_1"
#define ART_SPECIFY0			"menu/art/specify_0"
#define ART_SPECIFY1			"menu/art/specify_1"
#define ART_REFRESH0			"menu/art/refresh_0"
#define ART_REFRESH1			"menu/art/refresh_1"
#define ART_CONNECT0			"menu/art/fight_0"
#define ART_CONNECT1			"menu/art/fight_1"
#define ART_ARROWS0				"menu/art/arrows_vert_0"
#define ART_ARROWS_UP			"menu/art/arrows_vert_top"
#define ART_ARROWS_DOWN			"menu/art/arrows_vert_bot"
#define ART_UNKNOWNMAP			"menu/art/unknownmap"
#define ART_REMOVE0				"menu/art/delete_0"
#define ART_REMOVE1				"menu/art/delete_1"

#define ID_MASTER			10
#define ID_GAMETYPE			11
#define ID_SORTKEY			12
#define ID_SHOW_FULL		13
#define ID_SHOW_EMPTY		14
#define ID_LIST				15
#define ID_SCROLL_UP		16
#define ID_SCROLL_DOWN		17
#define ID_BACK				18
#define ID_REFRESH			19
#define ID_SPECIFY			20
#define ID_CREATE			21
#define ID_CONNECT			22
#define ID_REMOVE			23
#define ID_FILTER			24

#define GR_LOGO				30
#define GR_LETTERS			31

#define SORT_HOST			0
#define SORT_MAP			1
#define SORT_CLIENTS		2
#define SORT_GAME			3
#define SORT_PING			4

#define GAMES_ALL			0
#define GAMES_FFA			1
#define GAMES_TOURNEY		2
#define GAMES_TEAMPLAY		3
#define GAMES_CTF			4

static const char *master_items[] = {
	"Local",
	"Internet",
	"Favorites",
	NULL
};

// RWA: the Mode filter lists "All" and every available bg_modeTable mode;
// filled in ArenaServers_MenuInit (was the fixed gametype list)
static const char	*browser_modeItems[RWA_MODE_TABLE_ROWS + 2];
static int			browser_modeRows[RWA_MODE_TABLE_ROWS + 1];	// RWA: item -> bg_modeTable row, -1 = All

static const char *sortkey_items[] = {
	"Server Name",
	"Map",		// RWA: was Map Name
	"Open Slots",	// RWA: was Open Player Spots
	"Mode",		// RWA: was Game Type
	"Ping",		// RWA: was Ping Time
	NULL
};

// RWA: full width browser layout (16:9 at most, see UI_RWA_Width)
#define BROWSER_ROW1_Y		58		// RWA: Servers, Mode, Sort By
#define BROWSER_ROW2_Y		78		// RWA: name filter, Hide Full, Hide Empty
#define BROWSER_PANEL_Y		98		// RWA: list panel top
#define BROWSER_HEADER_Y	101		// RWA: column titles
#define BROWSER_LIST_Y		122		// RWA: first row
#define BROWSER_LIST_ROWS	15		// RWA: rows on screen
#define BROWSER_STATUS_Y	372		// RWA: status line under the panel

static char* netnames[] = {
	"???",
	"UDP",
	"IPX",
	NULL
};


typedef struct {
	char	adrstr[MAX_ADDRESSLENGTH];
	int		start;
} pinglist_t;

typedef struct servernode_s {
	char	adrstr[MAX_ADDRESSLENGTH];
	char	hostname[MAX_HOSTNAMELENGTH+1];
	char	mapname[MAX_MAPNAMELENGTH+1];
	int		numclients;
	int		maxclients;
	int		pingtime;
	int		gametype;
	char	gamename[MAX_GAMENAMELENGTH+1];
	int		mode;			// RWA: bg_modeTable row, -1 = not an RWA mode
	char	modetitle[20];	// RWA: Mode column text
	int		nettype;
	int		minPing;
	int		maxPing;
} servernode_t; 

typedef struct {
	char			buff[MAX_LISTBOXWIDTH_BUF];
	servernode_t*	servernode;
} table_t;

typedef struct {
	menuframework_s		menu;

	menulist_s			master;
	menulist_s			gametype;
	menulist_s			sortkey;
	menuradiobutton_s	showfull;
	menuradiobutton_s	showempty;

	menulist_s			list;
	menubitmap_s		mappic;
	menubitmap_s		arrows;
	menubitmap_s		up;
	menubitmap_s		down;
	menutext_s			status;
	menutext_s			statusbar;

	menubitmap_s		remove;
	menubitmap_s		back;
	menubitmap_s		refresh;
	menubitmap_s		specify;
	menubitmap_s		create;
	menubitmap_s		go;

	menufield_s			filter;

	pinglist_t			pinglist[MAX_PINGLISTSIZE];
	table_t				table[MAX_LISTBOXITEMS];
	char*				items[MAX_LISTBOXITEMS];
	int					numqueriedservers;
	int					*numservers;
	servernode_t		*serverlist;	
	int					currentping;
	qboolean			refreshservers;
	int					nextpingtime;
	int					maxservers;
	int					refreshtime;
	char				favoriteaddresses[MAX_FAVORITESERVERS][MAX_ADDRESSLENGTH];
	int					numfavoriteaddresses;

	char				serverfilter[ MAX_EDIT_LINE ];
} arenaservers_t;

static arenaservers_t	g_arenaservers;

static servernode_t		g_globalserverlist[MAX_GLOBALSERVERS];
static int				g_numglobalservers;
static servernode_t		g_localserverlist[MAX_LOCALSERVERS];
static int				g_numlocalservers;
static servernode_t		g_favoriteserverlist[MAX_FAVORITESERVERS];
static int				g_numfavoriteservers;
static int				g_servertype;
static int				g_gametype;
static int				g_sortkey;
static int				g_emptyservers;
static int				g_fullservers;

static void ArenaServers_UpdateList( void );
static void ArenaServers_UpdatePicture( void );

/*
=================
ArenaServers_DrawFilter
=================
*/
static void ArenaServers_DrawFilter( void *self ) {
	menufield_s		*f;
	qboolean		focus;
	int				style;
	char			*txt;
	char			c;
	float			*color;
	int				basex, x, y;

	f = (menufield_s*)self;
	basex = f->generic.x;
	y = f->generic.y;
	focus = (f->generic.parent->cursor == f->generic.menuPosition);

	style = UI_LEFT|UI_SMALLFONT;
	color = text_color_normal;

	if( focus ) {
		style |= UI_PULSE;
		color = text_color_highlight;
	}

	UI_DrawString( basex, y, "Filter Name:", style, color );

	basex += FILTER_CAPTION_CHARS * SMALLCHAR_WIDTH;
	//y += PROP_HEIGHT;
	txt = f->field.buffer;
	x = basex;

	if ( strcmp( g_arenaservers.serverfilter, f->field.buffer) ) {
		strcpy( g_arenaservers.serverfilter, f->field.buffer );
		ArenaServers_UpdateList();
		ArenaServers_UpdatePicture();
	}

	// mark input by color depending from filter result
	if ( !g_arenaservers.list.numitems && f->field.buffer[0] && *g_arenaservers.numservers ) 
		color = g_color_table[ ColorIndex( COLOR_RED ) ];
	else
		color = g_color_table[ ColorIndex( COLOR_WHITE ) ];

	while ( (c = *txt) != '\0' ) {
		UI_DrawChar( x, y, c, style, color );
		x += SMALLCHAR_WIDTH;
		txt++;
	}

	// draw cursor if we have focus
	if ( focus ) {
		if ( trap_Key_GetOverstrikeMode() ) {
			c = 11;
		} else {
			c = 10;
		}

		style &= ~UI_PULSE;
		style |= UI_BLINK;

		UI_DrawChar( basex + f->field.cursor * SMALLCHAR_WIDTH, y, c, style, color );
	}
}


/*
=================
ArenaServers_MaxPing
=================
*/
static int ArenaServers_MaxPing( void ) {
	int		maxPing;

	maxPing = (int)trap_Cvar_VariableValue( "cl_maxPing" );
	if( maxPing < 100 ) {
		maxPing = 100;
	}
	return maxPing;
}


/*
=================
ArenaServers_Compare
=================
*/
static int QDECL ArenaServers_Compare( const void *arg1, const void *arg2 ) {
	float			f1;
	float			f2;
	servernode_t*	t1;
	servernode_t*	t2;
	int			result;

	t1 = (servernode_t *)arg1;
	t2 = (servernode_t *)arg2;

	switch( g_sortkey ) {
	case SORT_HOST:
		return Q_stricmp( t1->hostname, t2->hostname );

	case SORT_MAP:
		result = Q_stricmp( t1->mapname, t2->mapname );
		if ( !result ) {
			if( t1->pingtime < t2->pingtime ) {
				return -1;
			}
			if( t1->pingtime > t2->pingtime ) {
				return 1;
			}				
		}
		return result;
	case SORT_CLIENTS:
		f1 = t1->maxclients - t1->numclients;
		if( f1 < 0 ) {
			f1 = 0;
		}

		f2 = t2->maxclients - t2->numclients;
		if( f2 < 0 ) {
			f2 = 0;
		}

		if( f1 < f2 ) {
			return 1;
		}
		if( f1 == f2 ) {
			return 0;
		}
		return -1;

	case SORT_GAME:
		// RWA: by mode name (was by gametype number)
		result = Q_stricmp( t1->modetitle, t2->modetitle );
		if ( result ) {
			return result;
		}
		return Q_stricmp( t1->hostname, t2->hostname );

	case SORT_PING:
		if( t1->pingtime < t2->pingtime ) {
			return -1;
		}
		if( t1->pingtime > t2->pingtime ) {
			return 1;
		}
		return Q_stricmp( t1->hostname, t2->hostname );
	}

	return 0;
}


/*
=================
ArenaServers_Go
=================
*/
static void ArenaServers_Go( void ) {
	const servernode_t* servernode;

	servernode = g_arenaservers.table[ g_arenaservers.list.curvalue ].servernode;
	if ( servernode ) {
		trap_Cmd_ExecuteText( EXEC_APPEND, va( "connect %s\n", servernode->adrstr ) );
	}
}


/*
=================
ArenaServers_Dblclick
=================
*/
static void ArenaServers_Dblclick( void * self ) {
	ArenaServers_Go();
}


/*
=================
ArenaServers_UpdatePicture
=================
*/
static void ArenaServers_UpdatePicture( void ) {
	static char		picname[ MAX_QPATH ];
	const servernode_t* servernodeptr;

	if ( !g_arenaservers.list.numitems ) {
		g_arenaservers.mappic.generic.name = NULL;
	}
	else {
		servernodeptr = g_arenaservers.table[ g_arenaservers.list.curvalue ].servernode;
		Com_sprintf( picname, sizeof(picname), "levelshots/%s.tga", servernodeptr->mapname );
		g_arenaservers.mappic.generic.name = picname;
	
	}

	// force shader update during draw
	g_arenaservers.mappic.shader = 0;
}


/*
=================
ArenaServers_UpdateList
=================
*/
static void ArenaServers_UpdateList( void )
{
	int				i;
	int				j;
	int				count;
	servernode_t*	servernodeptr;
	table_t*		tableptr;

	// build list box strings - apply culling filters
	servernodeptr = g_arenaservers.serverlist;
	count         = *g_arenaservers.numservers;
	for( i = 0, j = 0; i < count; i++, servernodeptr++ ) {
		tableptr = &g_arenaservers.table[j];
		tableptr->servernode = servernodeptr;

		// can only cull valid results
		if( !g_emptyservers && !servernodeptr->numclients ) {
			continue;
		}

		if( !g_fullservers && ( servernodeptr->numclients == servernodeptr->maxclients ) ) {
			continue;
		}

		if ( g_arenaservers.serverfilter[0] && !Q_stristr( servernodeptr->hostname, g_arenaservers.serverfilter ) ) {
			continue;
		}

		// RWA: Mode filter (g_gametype is the picked bg_modeTable row, -1 = All)
		if ( g_gametype >= 0 && servernodeptr->mode != g_gametype ) {
			continue;
		}

		// RWA: the row is drawn in columns by ArenaServers_DrawList; the
		// item text is the server name (scroll list letter search)
		Q_strncpyz( tableptr->buff, servernodeptr->hostname, sizeof( tableptr->buff ) );
		j++;
	}

	g_arenaservers.list.numitems = j;
	g_arenaservers.list.curvalue = 0;
	g_arenaservers.list.top      = 0;
}


/*
=================
ArenaServers_UpdateMenu
=================
*/
static void ArenaServers_UpdateMenu( void ) {

	if ( g_arenaservers.numqueriedservers > 0 )
	{
		// servers found
		if ( g_arenaservers.refreshservers && ( g_arenaservers.currentping <= g_arenaservers.numqueriedservers ) ) 
		{
			// show progress
			Com_sprintf( g_arenaservers.status.string, MAX_STATUSLENGTH, "%d of %d Arena Servers.", g_arenaservers.currentping, g_arenaservers.numqueriedservers);
			g_arenaservers.statusbar.string  = "Press SPACE to stop";
			qsort( g_arenaservers.serverlist, *g_arenaservers.numservers, sizeof( servernode_t ), ArenaServers_Compare);
		}
		else 
		{
			// all servers pinged - enable controls
			//g_arenaservers.gametype.generic.flags	&= ~QMF_GRAYED;
			//g_arenaservers.sortkey.generic.flags	&= ~QMF_GRAYED;
			//g_arenaservers.showempty.generic.flags&= ~QMF_GRAYED;
			//g_arenaservers.showfull.generic.flags	&= ~QMF_GRAYED;
			g_arenaservers.list.generic.flags		&= ~QMF_GRAYED;
			g_arenaservers.refresh.generic.flags	&= ~QMF_GRAYED;
			g_arenaservers.go.generic.flags			&= ~QMF_GRAYED;

			// update status bar
			g_arenaservers.statusbar.string = "";
		}
	}
	else {
		// no servers found
		if( g_arenaservers.refreshservers ) {
			strcpy( g_arenaservers.status.string,"Scanning For Servers." );
			g_arenaservers.statusbar.string = "Press SPACE to stop";

			// disable controls during refresh
			//g_arenaservers.gametype.generic.flags	|= QMF_GRAYED;
			//g_arenaservers.sortkey.generic.flags	|= QMF_GRAYED;
			//g_arenaservers.showempty.generic.flags|= QMF_GRAYED;
			//g_arenaservers.showfull.generic.flags	|= QMF_GRAYED;
			g_arenaservers.list.generic.flags		|= QMF_GRAYED;
			g_arenaservers.refresh.generic.flags	|= QMF_GRAYED;
			g_arenaservers.go.generic.flags			|= QMF_GRAYED;
		}
		else 
		{
			if ( g_arenaservers.numqueriedservers < 0 ) {
				strcpy( g_arenaservers.status.string, "No Response From Master Server." );
			} else {
				strcpy( g_arenaservers.status.string, "No Servers Found." );
			}

			// update status bar
			g_arenaservers.statusbar.string = "";

			// end of refresh - set control state
			g_arenaservers.master.generic.flags		&= ~QMF_GRAYED;
			g_arenaservers.gametype.generic.flags	&= ~QMF_GRAYED;
			g_arenaservers.sortkey.generic.flags	&= ~QMF_GRAYED;
			g_arenaservers.showempty.generic.flags	&= ~QMF_GRAYED;
			g_arenaservers.showfull.generic.flags	&= ~QMF_GRAYED;
			g_arenaservers.list.generic.flags		|= QMF_GRAYED;
			g_arenaservers.refresh.generic.flags	&= ~QMF_GRAYED;
			g_arenaservers.go.generic.flags			|= QMF_GRAYED;
		}

		// zero out list box
		g_arenaservers.list.numitems = 0;
		g_arenaservers.list.curvalue = 0;
		g_arenaservers.list.top      = 0;

		// update picture
		ArenaServers_UpdatePicture();
		return;
	}

	ArenaServers_UpdateList();

	// update picture
	ArenaServers_UpdatePicture();
}


/*
=================
ArenaServers_Remove
=================
*/
static void ArenaServers_Remove( void )
{
	int				i;
	servernode_t*	servernodeptr;
	table_t*		tableptr;

	if (!g_arenaservers.list.numitems)
		return;

	// remove selected item from display list
	// items are in scattered order due to sort and cull
	// perform delete on list box contents, resync all lists

	tableptr      = &g_arenaservers.table[g_arenaservers.list.curvalue];
	servernodeptr = tableptr->servernode;

	// find address in master list
	for (i=0; i<g_arenaservers.numfavoriteaddresses; i++)
		if (!Q_stricmp(g_arenaservers.favoriteaddresses[i],servernodeptr->adrstr))
				break;

	// delete address from master list
	if (i <= g_arenaservers.numfavoriteaddresses-1)
	{
		if (i < g_arenaservers.numfavoriteaddresses-1)
		{
			// shift items up
			memcpy( &g_arenaservers.favoriteaddresses[i], &g_arenaservers.favoriteaddresses[i+1], (g_arenaservers.numfavoriteaddresses - i - 1)*MAX_ADDRESSLENGTH);
		}
		g_arenaservers.numfavoriteaddresses--;
	}	

	// find address in server list
	for (i=0; i<g_numfavoriteservers; i++)
		if (&g_favoriteserverlist[i] == servernodeptr)
				break;

	// delete address from server list
	if (i <= g_numfavoriteservers-1)
	{
		if (i < g_numfavoriteservers-1)
		{
			// shift items up
			memcpy( &g_favoriteserverlist[i], &g_favoriteserverlist[i+1], (g_numfavoriteservers - i - 1)*sizeof(servernode_t));
		}
		g_numfavoriteservers--;
	}	

	g_arenaservers.numqueriedservers = g_arenaservers.numfavoriteaddresses;
	g_arenaservers.currentping       = g_arenaservers.numfavoriteaddresses;
}


static qboolean UI_CleanStr( char *dst, int size, const char *src ) 
{
	char	*max = dst + size - 1;
	int		c;
	qboolean filtered = qfalse;

	while ( (c = *src) != '\0' ) {
		if ( c <= ' ' ) {
			filtered = qtrue;
			src+=1; continue;
		}
		if ( Q_IsColorString( src ) && *(src+2) <= ' ' ) {
			filtered = qtrue;
			src+=2; continue;
		}
		break;
	}

	while ( (c = *src) != '\0' ) {
		if ( Q_IsColorString( src ) ) {
			filtered = qtrue;
			src += 2;
			continue;
		} else if ( c >= ' ' && c <= '~' ) {
			*dst = c; dst++;
			if ( dst >= max )
				break;
		}
		src++;
	}

	*dst = '\0';

	return filtered;
}


/*
=================
ArenaServers_Insert
=================
*/
static void ArenaServers_Insert( const char *adrstr, const char *info, int pingtime )
{
	servernode_t	*servernodeptr;
	char			*s;
	int				i;

	if ((pingtime >= ArenaServers_MaxPing()) && (g_servertype != AS_FAVORITES))
	{
		// slow global or local servers do not get entered
		return;
	}

	// RWA: Internet and LAN lists only show RWA servers (gamename sent in
	// infoResponse). Favorites are left alone so saved servers still appear.
	if ( g_servertype != AS_FAVORITES
		&& Q_stricmp( Info_ValueForKey( info, "gamename" ), GAMENAME_FOR_MASTER ) ) {
		return;
	}

	if ( pingtime < 0 )
		pingtime = 0;
	else if ( pingtime > 999 )
		pingtime = 999;

	if ( *g_arenaservers.numservers >= g_arenaservers.maxservers ) {
		// list full;
		servernodeptr = g_arenaservers.serverlist+(*g_arenaservers.numservers)-1;
	} else {
		// next slot
		servernodeptr = g_arenaservers.serverlist+(*g_arenaservers.numservers);
		(*g_arenaservers.numservers)++;
	}

	Q_strncpyz( servernodeptr->adrstr, adrstr, sizeof( servernodeptr->adrstr ) );

	if ( UI_CleanStr( servernodeptr->hostname, sizeof( servernodeptr->hostname ), Info_ValueForKey( info, "hostname" ) ) ) {
		// some servers abusing color sequences - lets filter them until completely cleaned
		while ( UI_CleanStr( servernodeptr->hostname, sizeof( servernodeptr->hostname ), servernodeptr->hostname ) )
			;
	}
	
	Q_strncpyz( servernodeptr->mapname, Info_ValueForKey( info, "mapname" ), sizeof( servernodeptr->mapname ) );
	Q_CleanStr( servernodeptr->mapname );
	Q_strupr( servernodeptr->mapname );

	servernodeptr->numclients = abs( atoi( Info_ValueForKey( info, "clients") ) );
	servernodeptr->maxclients = abs( atoi( Info_ValueForKey( info, "sv_maxclients") ) );
	servernodeptr->pingtime   = pingtime;
	servernodeptr->minPing    = atoi( Info_ValueForKey( info, "minPing") );
	servernodeptr->maxPing    = atoi( Info_ValueForKey( info, "maxPing") );

	// avoid potential string overflow
	if( servernodeptr->numclients > 99 )
		servernodeptr->numclients = 99;
	if( servernodeptr->maxclients > 99 )
		servernodeptr->maxclients = 99;

	/*
	s = Info_ValueForKey( info, "nettype" );
	for (i=0; ;i++)
	{
		if (!netnames[i])
		{
			servernodeptr->nettype = 0;
			break;
		}
		else if (!Q_stricmp( netnames[i], s ))
		{
			servernodeptr->nettype = i;
			break;
		}
	}
	*/

	servernodeptr->nettype = atoi( Info_ValueForKey( info, "nettype" ) );
	if ( (unsigned)servernodeptr->nettype >= ARRAY_LEN( netnames ) - 1 ) {
		servernodeptr->nettype = 0;
	}

	i = atoi( Info_ValueForKey( info, "gametype" ) );
	if ( (unsigned)i > RWA_GT_MAX-1 ) {	// RWA: keep Missionpack+ gametypes distinct
		i = RWA_GT_MAX-1;
	}
	servernodeptr->gametype = i;

	// RWA: the mode from the server's g_mode (sent in infoResponse), else
	// the stock mode of its gametype
	{
		const bg_mode_t	*m;

		m = BG_ModeForName( Info_ValueForKey( info, "g_mode" ) );
		if ( !m ) {
			m = BG_DefaultModeForGametype( i );
		}
		if ( m ) {
			servernodeptr->mode = m - bg_modeTable;
			Q_strncpyz( servernodeptr->modetitle, m->title, sizeof( servernodeptr->modetitle ) );
		} else {
			servernodeptr->mode = -1;
			Q_strncpyz( servernodeptr->modetitle, "Other", sizeof( servernodeptr->modetitle ) );
		}
	}

	s = Info_ValueForKey( info, "game" );
	if ( *s )
		Q_strncpyz( servernodeptr->gamename, s, sizeof( servernodeptr->gamename ) );
	else
		Q_strncpyz( servernodeptr->gamename, "unknown", sizeof( servernodeptr->gamename ) );
}


/*
=================
ArenaServers_LoadFavorites

Load cvar address book entries into local lists.
=================
*/
void ArenaServers_LoadFavorites( void )
{
	int				i;
	int				j;
	int				numtempitems;
	char			adrstr[MAX_ADDRESSLENGTH];
	servernode_t	templist[MAX_FAVORITESERVERS];
	qboolean		found;

	found        = qfalse;

	// copy the old
	memcpy( templist, g_favoriteserverlist, sizeof(servernode_t)*MAX_FAVORITESERVERS );
	numtempitems = g_numfavoriteservers;

	// clear the current for sync
	memset( g_favoriteserverlist, 0, sizeof(servernode_t)*MAX_FAVORITESERVERS );
	g_numfavoriteservers = 0;

	// resync existing results with new or deleted cvars
	for ( i = 0; i < MAX_FAVORITESERVERS; i++ )
	{
		trap_Cvar_VariableStringBuffer( va("server%d",i+1), adrstr, MAX_ADDRESSLENGTH );
		if ( !adrstr[0] )
			continue;

		// quick sanity check to avoid slow domain name resolving
		// first character must be numeric
		if ( adrstr[0] < '0' || adrstr[0] > '9' )
			continue;

		// favorite server addresses must be maintained outside refresh list
		// this mimics local and global netadr's stored in client
		// these can be fetched to fill ping list
		strcpy( g_arenaservers.favoriteaddresses[g_numfavoriteservers], adrstr );

		// find this server in the old list
		for (j=0; j<numtempitems; j++)
			if (!Q_stricmp( templist[j].adrstr, adrstr ))
				break;

		if (j < numtempitems)
		{
			// found server - add exisiting results
			memcpy( &g_favoriteserverlist[g_numfavoriteservers], &templist[j], sizeof(servernode_t) );
			found = qtrue;
		}
		else
		{
			// add new server
			Q_strncpyz( g_favoriteserverlist[g_numfavoriteservers].adrstr, adrstr, MAX_ADDRESSLENGTH );
			g_favoriteserverlist[g_numfavoriteservers].pingtime = ArenaServers_MaxPing();
		}

		g_numfavoriteservers++;
	}

	g_arenaservers.numfavoriteaddresses = g_numfavoriteservers;

	if (!found)
	{
		// no results were found, reset server list
		// list will be automatically refreshed when selected
		g_numfavoriteservers = 0;
	}
}


/*
=================
ArenaServers_StopRefresh
=================
*/
static void ArenaServers_StopRefresh( void )
{
	if (!g_arenaservers.refreshservers)
		// not currently refreshing
		return;

	g_arenaservers.refreshservers = qfalse;

	// final tally
	if (g_arenaservers.numqueriedservers >= 0)
	{
		g_arenaservers.currentping       = *g_arenaservers.numservers;
		g_arenaservers.numqueriedservers = *g_arenaservers.numservers; 
	}
	
	// sort
	qsort( g_arenaservers.serverlist, *g_arenaservers.numservers, sizeof( servernode_t ), ArenaServers_Compare);

	ArenaServers_UpdateMenu();
}


/*
=================
ArenaServers_DoRefresh
=================
*/
static void ArenaServers_DoRefresh( void )
{
	int		i;
	int		j;
	int		time;
	int		maxPing;
	char	adrstr[MAX_ADDRESSLENGTH];
	char	info[MAX_INFO_STRING];

	if (uis.realtime < g_arenaservers.refreshtime)
	{
	  if (g_servertype != AS_FAVORITES) {
			if (g_servertype == AS_LOCAL) {
				if (!trap_LAN_GetServerCount(g_servertype)) {
					return;
				}
			}
			if (trap_LAN_GetServerCount(g_servertype) < 0) {
			  // still waiting for response
			  return;
			}
	  }
	} else if (g_servertype == AS_LOCAL) {
		if ( !trap_LAN_GetServerCount(AS_LOCAL)) {
			// no local servers found, check again
			trap_Cmd_ExecuteText( EXEC_APPEND, "localservers\n" );
			g_arenaservers.refreshtime = uis.realtime + 5000;
			return;
		}
	}

	if (uis.realtime < g_arenaservers.nextpingtime)
	{
		// wait for time trigger
		return;
	}

	// trigger after REFRESH_DELAY 
	g_arenaservers.nextpingtime = uis.realtime + REFRESH_DELAY;

	// process ping results
	maxPing = ArenaServers_MaxPing();
	for (i=0; i<MAX_PINGREQUESTS; i++)
	{
		trap_LAN_GetPing( i, adrstr, MAX_ADDRESSLENGTH, &time );
		if (!adrstr[0])
		{
			// ignore empty or pending pings
			continue;
		}

		// find ping result in our local list
		for (j=0; j<MAX_PINGLISTSIZE; j++)
			if (!Q_stricmp( adrstr, g_arenaservers.pinglist[j].adrstr ))
				break;

		if (j < MAX_PINGLISTSIZE)
		{
			// found it
			if (!time)
			{
				time = uis.realtime - g_arenaservers.pinglist[j].start;
				if (time < maxPing)
				{
					// still waiting
					continue;
				}
			}

			if (time > maxPing)
			{
				// stale it out
				info[0] = '\0';
				time = maxPing;

				// set hostname for nonresponsive favorite server
				if ( g_servertype == AS_LOCAL ) {
					Info_SetValueForKey( info, "hostname", adrstr );
					Info_SetValueForKey( info, "game", "???" );
				}
			}
			else
			{
				trap_LAN_GetPingInfo( i, info, MAX_INFO_STRING );
			}

			// insert ping results
			if ( time < maxPing && *g_arenaservers.numservers < MAX_LISTBOXITEMS ) 
			{
				ArenaServers_Insert( adrstr, info, time );
			}

			// clear this query from internal list
			g_arenaservers.pinglist[j].adrstr[0] = '\0';
   		}

		// clear this query from external list
		trap_LAN_ClearPing( i );
	}

	// get results of servers query
	// counts can increase as servers respond
	if ( g_servertype == AS_FAVORITES ) {
		g_arenaservers.numqueriedservers = g_arenaservers.numfavoriteaddresses;
	} else {
		g_arenaservers.numqueriedservers = trap_LAN_GetServerCount( g_servertype );
	}

//	if (g_arenaservers.numqueriedservers > g_arenaservers.maxservers)
//		g_arenaservers.numqueriedservers = g_arenaservers.maxservers;

	// send ping requests in reasonable bursts
	// iterate ping through all found servers

	for (i=0; i<MAX_PINGLISTSIZE && g_arenaservers.currentping < g_arenaservers.numqueriedservers; i++)
	{
		if (trap_LAN_GetPingQueueCount() >= MAX_PINGREQUESTS)
		{
			// ping queue is full
			break;
		}

		// find empty slot
		for (j=0; j<MAX_PINGLISTSIZE; j++)
			if (!g_arenaservers.pinglist[j].adrstr[0]) {
				break;
			}

		if (j >= MAX_PINGLISTSIZE) {
			// no empty slots available yet - wait for timeout
#ifdef _DEBUG
			Com_Printf( S_COLOR_YELLOW "no empty slots in ping list\n" );
#endif
			break;
		}
			

		// get an address to ping

		if (g_servertype == AS_FAVORITES) {
		  strcpy( adrstr, g_arenaservers.favoriteaddresses[g_arenaservers.currentping] ); 		
		} else {
		  trap_LAN_GetServerAddressString(g_servertype, g_arenaservers.currentping, adrstr, MAX_ADDRESSLENGTH );
		}

		strcpy( g_arenaservers.pinglist[j].adrstr, adrstr );
		g_arenaservers.pinglist[j].start = uis.realtime;

		trap_Cmd_ExecuteText( EXEC_NOW, va( "ping %s\n", adrstr )  );
		
		// advance to next server
		g_arenaservers.currentping++;
	}

	if ( !trap_LAN_GetPingQueueCount() )
	{
		// all pings completed
		ArenaServers_StopRefresh();
		return;
	}

	// update the user interface with ping status
	ArenaServers_UpdateMenu();
}


/*
=================
ArenaServers_StartRefresh
=================
*/
static void ArenaServers_StartRefresh( void )
{
	int		i;
	char	myargs[32], protocol[24];

	memset( g_arenaservers.serverlist, 0, g_arenaservers.maxservers*sizeof(table_t) );

	for ( i = 0; i < MAX_PINGLISTSIZE; i++ )
		g_arenaservers.pinglist[i].adrstr[0] = '\0';

	for ( i = 0; i < MAX_PINGREQUESTS; i++ )
		trap_LAN_ClearPing( i );

	g_arenaservers.refreshservers    = qtrue;
	g_arenaservers.currentping       = 0;
	g_arenaservers.nextpingtime      = 0;
	*g_arenaservers.numservers       = 0;
	g_arenaservers.numqueriedservers = 0;

	// allow max 10 seconds for responses
	g_arenaservers.refreshtime = uis.realtime + MAX_RESPONSE_TIME;

	// place menu in zeroed state
	ArenaServers_UpdateMenu();

	if ( g_servertype == AS_LOCAL ) {
		trap_Cmd_ExecuteText( EXEC_APPEND, "localservers\n" );
		return;
	}

	if ( g_servertype == AS_GLOBAL ) {
#if 1
		myargs[0] = '\0';
#else
		switch ( g_arenaservers.gametype.curvalue ) {
			default:
			case GAMES_ALL:
				myargs[0] = 0;
				break;

			case GAMES_FFA:
				strcpy( myargs, " ffa" );
				break;

			case GAMES_TEAMPLAY:
				strcpy( myargs, " team" );
				break;

			case GAMES_TOURNEY:
				strcpy( myargs, " tourney" );
				break;

			case GAMES_CTF:
				strcpy( myargs, " ctf" );
				break;
		}
#endif

		//if ( g_emptyservers ) {
			strcat( myargs, " empty" );
		//}

		//if ( g_fullservers ) {
			strcat( myargs, " full" );
		//}

		protocol[0] = '\0';
		trap_Cvar_VariableStringBuffer( "debug_protocol", protocol, sizeof( protocol ) );
		if ( protocol[0] ) {
			trap_Cmd_ExecuteText( EXEC_APPEND, va( "globalservers 0 %s%s\n", protocol, myargs ));
		} else {
			trap_Cmd_ExecuteText( EXEC_APPEND, va( "globalservers 0 %d%s\n", (int)trap_Cvar_VariableValue( "protocol" ), myargs ) );
		}
	}
}


/*
=================
ArenaServers_SaveChanges
=================
*/
void ArenaServers_SaveChanges( void )
{
	int	i;

	for (i=0; i<g_arenaservers.numfavoriteaddresses; i++)
		trap_Cvar_Set( va("server%d",i+1), g_arenaservers.favoriteaddresses[i] );

	for (; i<MAX_FAVORITESERVERS; i++)
		trap_Cvar_Set( va("server%d",i+1), "" );
}


/*
=================
ArenaServers_Sort
=================
*/
void ArenaServers_Sort( int type ) {
	if ( g_sortkey == type ) {
		return;
	}

	g_sortkey = type;
	qsort( g_arenaservers.serverlist, *g_arenaservers.numservers, sizeof( servernode_t ), ArenaServers_Compare );
}


/*
=================
ArenaServers_SetType
=================
*/
void ArenaServers_SetType( int type )
{
	if ( g_servertype == type )
		return;

	ArenaServers_StopRefresh();

	g_servertype = type;

	switch( type ) {
	default:
	case AS_LOCAL:
		g_arenaservers.remove.generic.flags |= (QMF_INACTIVE|QMF_HIDDEN);
		g_arenaservers.serverlist = g_localserverlist;
		g_arenaservers.numservers = &g_numlocalservers;
		g_arenaservers.maxservers = MAX_LOCALSERVERS;
		break;

	case AS_GLOBAL:
	case AS_MPLAYER:
		g_arenaservers.remove.generic.flags |= (QMF_INACTIVE|QMF_HIDDEN);
		g_arenaservers.serverlist = g_globalserverlist;
		g_arenaservers.numservers = &g_numglobalservers;
		g_arenaservers.maxservers = MAX_GLOBALSERVERS;
		break;

	case AS_FAVORITES:
		g_arenaservers.remove.generic.flags &= ~(QMF_INACTIVE|QMF_HIDDEN);
		g_arenaservers.serverlist = g_favoriteserverlist;
		g_arenaservers.numservers = &g_numfavoriteservers;
		g_arenaservers.maxservers = MAX_FAVORITESERVERS;
		break;
	}

	if( !*g_arenaservers.numservers ) {
		ArenaServers_StartRefresh();
	}
	else {
		// avoid slow operation, use existing results
		g_arenaservers.currentping       = *g_arenaservers.numservers;
		g_arenaservers.numqueriedservers = *g_arenaservers.numservers; 
		ArenaServers_UpdateMenu();
	}
	strcpy( g_arenaservers.status.string, "hit refresh to update" );
}


/*
=================
ArenaServers_Event
=================
*/
static void ArenaServers_Event( void* ptr, int event ) {
	int		id;
	int value;

	id = ((menucommon_s*)ptr)->id;

	if( event != QM_ACTIVATED && id != ID_LIST && id != ID_SHOW_EMPTY && id != ID_SHOW_FULL ) {
		return;
	}

	switch( id ) {
	case ID_MASTER:
		value = g_arenaservers.master.curvalue;
		if (value >= 1)
		{
			value++;
		}
		trap_Cvar_SetValue( "ui_browserMaster", value );
		ArenaServers_SetType( value );
		break;

	case ID_GAMETYPE:
		// RWA: Mode filter; the cvar keeps the bg_modeTable row + 1 (0 = All)
		trap_Cvar_SetValue( "ui_browserGameType", browser_modeRows[ g_arenaservers.gametype.curvalue ] + 1 );
		if ( g_gametype != browser_modeRows[ g_arenaservers.gametype.curvalue ] ) 
		{
			g_gametype = browser_modeRows[ g_arenaservers.gametype.curvalue ];
			ArenaServers_UpdateList();
			ArenaServers_UpdatePicture();
		}
		break;

	case ID_SORTKEY:
		trap_Cvar_SetValue( "ui_browserSortKey", g_arenaservers.sortkey.curvalue );
		if ( g_sortkey != g_arenaservers.sortkey.curvalue ) 
		{
			ArenaServers_Sort( g_arenaservers.sortkey.curvalue );
			ArenaServers_UpdateList();
			ArenaServers_UpdatePicture();
		}
		break;

	case ID_SHOW_FULL:
		// RWA: the button is Hide Full, the cvar stays Show Full
		trap_Cvar_SetValue( "ui_browserShowFull", !g_arenaservers.showfull.curvalue );
		if ( g_fullservers != !g_arenaservers.showfull.curvalue )
		{
			g_fullservers = !g_arenaservers.showfull.curvalue;
			ArenaServers_UpdateList();
			ArenaServers_UpdatePicture();
		}
		break;

	case ID_SHOW_EMPTY:
		// RWA: the button is Hide Empty, the cvar stays Show Empty
		trap_Cvar_SetValue( "ui_browserShowEmpty", !g_arenaservers.showempty.curvalue );
		if ( g_emptyservers != !g_arenaservers.showempty.curvalue )
		{
			g_emptyservers = !g_arenaservers.showempty.curvalue;
			ArenaServers_UpdateList();
			ArenaServers_UpdatePicture();
		}
		break;

	case ID_LIST:
		if( event == QM_GOTFOCUS ) {
			ArenaServers_UpdatePicture();
		}
		break;

	case ID_SCROLL_UP:
		ScrollList_Key( &g_arenaservers.list, K_UPARROW );
		break;

	case ID_SCROLL_DOWN:
		ScrollList_Key( &g_arenaservers.list, K_DOWNARROW );
		break;

	case ID_BACK:
		ArenaServers_StopRefresh();
		ArenaServers_SaveChanges();
		UI_PopMenu();
		break;

	case ID_REFRESH:
		ArenaServers_StartRefresh();
		break;

	case ID_SPECIFY:
		UI_SpecifyServerMenu();
		break;

	case ID_CREATE:
		UI_StartServerMenu( qtrue );
		break;

	case ID_CONNECT:
		ArenaServers_Go();
		break;

	case ID_REMOVE:
		ArenaServers_Remove();
		ArenaServers_UpdateMenu();
		break;
	}
}


/*
=================
ArenaServers_MenuDraw
=================
*/
/*
=================
ArenaServers_PingColor

RWA: ping column color (was a color code in the list text)
=================
*/
static float *ArenaServers_PingColor( const servernode_t *n ) {
	if ( n->pingtime < n->minPing ) {
		return g_color_table[ ColorIndex( COLOR_BLUE ) ];
	}
	if ( n->maxPing && n->pingtime > n->maxPing ) {
		return g_color_table[ ColorIndex( COLOR_BLUE ) ];
	}
	if ( n->pingtime < 200 ) {
		return g_color_table[ ColorIndex( COLOR_GREEN ) ];
	}
	if ( n->pingtime < 400 ) {
		return g_color_table[ ColorIndex( COLOR_YELLOW ) ];
	}
	return g_color_table[ ColorIndex( COLOR_RED ) ];
}


/*
=================
ArenaServers_Columns

RWA: x of each list column for the list panel at px, width pw
=================
*/
static void ArenaServers_Columns( float px, float pw, float *name, float *map, float *mode, float *players, float *ping ) {
	*name = px + 8;
	*ping = px + pw - 16;		// right edge
	// RWA: PLAYERS centre leaves room for the PING title (they overlapped)
	*players = *ping - UI_StringWidthN( "PING", -1, UI_SMALLFONT ) - 12
		- UI_StringWidthN( "PLAYERS", -1, UI_SMALLFONT ) / 2;
	*mode = px + pw - 240;
	*map = px + pw - 340;
}


/*
=================
ArenaServers_DrawList

RWA: owner draw for the server list: one row per server in columns (name,
map, mode, players, ping), the picked row highlighted, a scroll bar when the
list is longer than the panel. Input stays with the stock scroll list.
=================
*/
static void ArenaServers_DrawList( void *self ) {
	menulist_s			*l;
	const servernode_t	*n;
	float				xName, xMap, xMode, xPlayers, xPing;
	float				px, pw, y, h, th, ty;
	int					i, row, maxName;
	char				buf[64];
	float				*color;
	qboolean			focus, grayed;
	vec4_t				stripe = { 1.0f, 1.0f, 1.0f, 0.04f };
	vec4_t				pick = { 0.25f, 0.70f, 0.90f, 0.35f };

	l = (menulist_s *)self;
	px = l->generic.left - 2;
	pw = l->generic.right - l->generic.left + 4;
	ArenaServers_Columns( px, pw, &xName, &xMap, &xMode, &xPlayers, &xPing );
	maxName = ( xMap - xName - SMALLCHAR_WIDTH ) / SMALLCHAR_WIDTH;
	if ( maxName > MAX_HOSTNAMELENGTH ) {
		maxName = MAX_HOSTNAMELENGTH;
	}
	if ( maxName >= (int)sizeof( buf ) ) {
		maxName = sizeof( buf ) - 1;
	}
	focus = ( Menu_ItemAtCursor( l->generic.parent ) == l );
	grayed = ( l->generic.flags & QMF_GRAYED ) ? qtrue : qfalse;

	for ( row = 0; row < l->height; row++ ) {
		i = l->top + row;
		if ( i >= l->numitems ) {
			break;
		}
		n = g_arenaservers.table[i].servernode;
		y = l->generic.y + row * SMALLCHAR_HEIGHT;

		if ( i == l->curvalue ) {
			UI_FillRect( px + 1, y, pw - 10, SMALLCHAR_HEIGHT, pick );
		} else if ( row & 1 ) {
			UI_FillRect( px + 1, y, pw - 10, SMALLCHAR_HEIGHT, stripe );
		}
		if ( !n ) {
			continue;
		}

		if ( grayed ) {
			color = text_color_disabled;
		} else if ( i == l->curvalue && focus ) {
			color = rwa_headerColor;
		} else {
			color = color_white;
		}

		Q_strncpyz( buf, n->hostname, maxName + 1 );
		UI_DrawString( xName, y, buf, UI_LEFT | UI_SMALLFONT, color );
		Q_strncpyz( buf, n->mapname, MAX_MAPNAMELENGTH + 1 );
		Q_strlwr( buf );
		UI_DrawString( xMap, y, buf, UI_LEFT | UI_SMALLFONT, color );
		UI_DrawString( xMode, y, n->modetitle, UI_LEFT | UI_SMALLFONT, color );
		Com_sprintf( buf, sizeof( buf ), "%d / %d", n->numclients, n->maxclients );
		UI_DrawString( xPlayers, y, buf, UI_CENTER | UI_SMALLFONT, color );
		Com_sprintf( buf, sizeof( buf ), "%d", n->pingtime );
		UI_DrawString( xPing, y, buf, UI_RIGHT | UI_SMALLFONT, grayed ? text_color_disabled : ArenaServers_PingColor( n ) );
	}

	// scroll bar
	if ( l->numitems > l->height ) {
		h = l->height * SMALLCHAR_HEIGHT;
		th = h * l->height / l->numitems;
		if ( th < 8 ) {
			th = 8;
		}
		ty = l->generic.y + ( h - th ) * l->top / ( l->numitems - l->height );
		UI_FillRect( px + pw - 7, l->generic.y, 4, h, rwa_panelFill );
		UI_FillRect( px + pw - 7, ty, 4, th, rwa_panelEdge );
	}
}


/*
=================
ArenaServers_MenuDraw
=================
*/
static void ArenaServers_MenuDraw( void )
{
	float	px, pw;	// RWA: list panel
	float	xName, xMap, xMode, xPlayers, xPing;	// RWA: columns

	if (g_arenaservers.refreshservers)
		ArenaServers_DoRefresh();

	// RWA: banner, list panel and column titles
	UI_RWA_DrawBanner( "SERVER BROWSER" );
	px = g_arenaservers.list.generic.left - 2;
	pw = g_arenaservers.list.generic.right - g_arenaservers.list.generic.left + 4;
	UI_RWA_DrawPanel( px, BROWSER_PANEL_Y, pw, BROWSER_LIST_Y - BROWSER_PANEL_Y + BROWSER_LIST_ROWS * SMALLCHAR_HEIGHT + 4 );
	ArenaServers_Columns( px, pw, &xName, &xMap, &xMode, &xPlayers, &xPing );
	UI_DrawString( xName, BROWSER_HEADER_Y, "SERVER NAME", UI_LEFT | UI_SMALLFONT, rwa_headerColor );
	UI_DrawString( xMap, BROWSER_HEADER_Y, "MAP", UI_LEFT | UI_SMALLFONT, rwa_headerColor );
	UI_DrawString( xMode, BROWSER_HEADER_Y, "MODE", UI_LEFT | UI_SMALLFONT, rwa_headerColor );
	UI_DrawString( xPlayers, BROWSER_HEADER_Y, "PLAYERS", UI_CENTER | UI_SMALLFONT, rwa_headerColor );
	UI_DrawString( xPing, BROWSER_HEADER_Y, "PING", UI_RIGHT | UI_SMALLFONT, rwa_headerColor );
	UI_FillRect( px + 1, BROWSER_LIST_Y - 3, pw - 2, 1, rwa_panelEdge );

	Menu_Draw( &g_arenaservers.menu );
}


/*
=================
ArenaServers_MenuKey
=================
*/
static sfxHandle_t ArenaServers_MenuKey( int key ) {
	if ( key == K_SPACE  && g_arenaservers.refreshservers ) {
		ArenaServers_StopRefresh();	
		return menu_move_sound;
	}

	if ( ( key == K_DEL || key == K_KP_DEL ) && ( g_servertype == AS_FAVORITES ) &&
		( Menu_ItemAtCursor( &g_arenaservers.menu) == &g_arenaservers.list ) ) {
		ArenaServers_Remove();
		ArenaServers_UpdateMenu();
		return menu_move_sound;
	}

	if ( key == K_MOUSE2 || key == K_ESCAPE ) {
		ArenaServers_StopRefresh();
		ArenaServers_SaveChanges();
	}

	if ( key == '/' && Menu_ItemAtCursor( &g_arenaservers.menu ) == (menucommon_s *)&g_arenaservers.list ) {
		Menu_SetCursorToItem( (menuframework_s *)&g_arenaservers, &g_arenaservers.filter );
		g_arenaservers.filter.field.skipKey = qtrue;
		return menu_in_sound;
	}

	return Menu_DefaultKey( &g_arenaservers.menu, key );
}


/*
=================
ArenaServers_MenuInit
=================
*/

/*
=================
ArenaServers_StyleCycler

RWA: a filter spin control as a plain value after its label (no box or arrows)
=================
*/
static void ArenaServers_StyleCycler( menulist_s *s ) {
	int		i, w = 0, l;

	s->generic.flags |= QMF_RWA_CYCLER | QMF_RWA_COLALIGN;
	s->generic.rwaLabelX = s->generic.x - SMALLCHAR_WIDTH
		- ( s->generic.name ? UI_StringWidthN( s->generic.name, -1, UI_SMALLFONT ) : 0 );
	for ( i = 0; s->itemnames[i]; i++ ) {
		l = UI_StringWidthN( s->itemnames[i], -1, UI_SMALLFONT );
		if ( l > w ) {
			w = l;
		}
	}
	s->generic.rwaBoxW = w + 2 * 5 + 20;
	s->generic.rwaRight = s->generic.x + s->generic.rwaBoxW;
	s->generic.left = s->generic.rwaLabelX - 2;
	s->generic.right = s->generic.rwaRight + 2;
	s->generic.top = s->generic.y - 1;
	s->generic.bottom = s->generic.y + SMALLCHAR_HEIGHT + 1;
}

/*
=================
ArenaServers_StylePill

RWA: a Hide Full / Hide Empty radio as an ON/OFF pill; right is the pill's right edge
=================
*/
static void ArenaServers_StylePill( menuradiobutton_s *rb, int right ) {
	rb->generic.flags |= QMF_RWA_COLALIGN;
	rb->generic.rwaRight = right;
	rb->generic.rwaLabelX = right - 38 - 8
		- ( rb->generic.name ? UI_StringWidthN( rb->generic.name, -1, UI_SMALLFONT ) : 0 );
	rb->generic.left = rb->generic.rwaLabelX - 2;
	rb->generic.right = right + 2;
	rb->generic.top = rb->generic.y - 1;
	rb->generic.bottom = rb->generic.y + SMALLCHAR_HEIGHT + 1;
}

static void ArenaServers_StyleControls( void ) {
	int		right = UI_RWA_Left() + 8 + UI_RWA_Width() - 16;

	ArenaServers_StyleCycler( &g_arenaservers.master );
	ArenaServers_StyleCycler( &g_arenaservers.gametype );
	// RWA: Sort By ends at the right edge of the layout area
	ArenaServers_StyleCycler( &g_arenaservers.sortkey );
	{
		int	d = right - g_arenaservers.sortkey.generic.rwaRight;

		g_arenaservers.sortkey.generic.x += d;
		g_arenaservers.sortkey.generic.rwaLabelX += d;
		g_arenaservers.sortkey.generic.left += d;
		g_arenaservers.sortkey.generic.right += d;
		g_arenaservers.sortkey.generic.rwaRight = right;
	}

	ArenaServers_StylePill( &g_arenaservers.showempty, right );
	ArenaServers_StylePill( &g_arenaservers.showfull, g_arenaservers.showempty.generic.rwaLabelX - 24 );
}

static void ArenaServers_MenuInit( void ) {
	int			i;
	int			type;
	int			y;
	int			value;
	int			n;				// RWA: Mode filter items
	float		left, width;	// RWA: layout area
	static char	statusbuffer[ MAX_STATUSLENGTH ];

	// zero set all our globals
	memset( &g_arenaservers, 0 ,sizeof(arenaservers_t) );

	ArenaServers_Cache();

	g_arenaservers.menu.fullscreen = qtrue;
	g_arenaservers.menu.wrapAround = qtrue;
	g_arenaservers.menu.draw       = ArenaServers_MenuDraw;
	g_arenaservers.menu.key        = ArenaServers_MenuKey;

	// RWA: full width layout (see UI_RWA_Width): filters in two rows at the
	// top, the server list in a panel under them, status and buttons below.
	// Was the 640x480 page with a levelshot and arrow art.
	left = UI_RWA_Left() + 8;
	width = UI_RWA_Width() - 16;

	// RWA: Mode filter items: All, then every available mode
	browser_modeItems[0] = "All";
	browser_modeRows[0] = -1;
	n = 1;
	for ( i = 0; i < RWA_MODE_TABLE_ROWS; i++ ) {
		if ( !bg_modeTable[i].available ) {
			continue;
		}
		// RWA: Infected hidden from the server browser Mode filter for now (dropped; to be rethought)
		if ( !Q_stricmp( bg_modeTable[i].name, "infected" ) ) {
			continue;
		}
		browser_modeItems[n] = bg_modeTable[i].title;
		browser_modeRows[n] = i;
		n++;
	}
	browser_modeItems[n] = NULL;

	y = BROWSER_ROW1_Y;
	g_arenaservers.master.generic.type			= MTYPE_SPINCONTROL;
	g_arenaservers.master.generic.name			= "Servers:";
	g_arenaservers.master.generic.flags			= QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	g_arenaservers.master.generic.callback		= ArenaServers_Event;
	g_arenaservers.master.generic.id			= ID_MASTER;
	g_arenaservers.master.generic.x				= left + 9 * SMALLCHAR_WIDTH;	// RWA
	g_arenaservers.master.generic.y				= y;
	g_arenaservers.master.itemnames				= master_items;

	g_arenaservers.gametype.generic.type		= MTYPE_SPINCONTROL;
	g_arenaservers.gametype.generic.name		= "Mode:";	// RWA: was Game Type
	g_arenaservers.gametype.generic.flags		= QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	g_arenaservers.gametype.generic.callback	= ArenaServers_Event;
	g_arenaservers.gametype.generic.id			= ID_GAMETYPE;
	// RWA: server browser control placement
	g_arenaservers.gametype.generic.x			= left + 28 * SMALLCHAR_WIDTH;
	g_arenaservers.gametype.generic.y			= y;
	g_arenaservers.gametype.itemnames			= browser_modeItems;

	g_arenaservers.sortkey.generic.type			= MTYPE_SPINCONTROL;
	g_arenaservers.sortkey.generic.name			= "Sort By:";
	g_arenaservers.sortkey.generic.flags		= QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	g_arenaservers.sortkey.generic.callback		= ArenaServers_Event;
	g_arenaservers.sortkey.generic.id			= ID_SORTKEY;
	g_arenaservers.sortkey.generic.x			= left + width - 13 * SMALLCHAR_WIDTH;	// RWA
	g_arenaservers.sortkey.generic.y			= y;
	g_arenaservers.sortkey.itemnames			= sortkey_items;

	y = BROWSER_ROW2_Y;
	g_arenaservers.filter.generic.type			= MTYPE_FIELD;
	g_arenaservers.filter.generic.flags			= QMF_NODEFAULTINIT;
	g_arenaservers.filter.generic.ownerdraw		= ArenaServers_DrawFilter;
	g_arenaservers.filter.generic.id			= ID_FILTER;
	g_arenaservers.filter.field.widthInChars	= 20;	// RWA: was 36
	g_arenaservers.filter.field.maxchars		= 20;	// RWA: was 36
	g_arenaservers.filter.generic.x				= left + SMALLCHAR_WIDTH;
	g_arenaservers.filter.generic.y				= y;
	g_arenaservers.filter.generic.left			= g_arenaservers.filter.generic.x;
	g_arenaservers.filter.generic.right			= g_arenaservers.filter.generic.x + (g_arenaservers.filter.field.widthInChars + FILTER_CAPTION_CHARS )* SMALLCHAR_WIDTH + 1;
	g_arenaservers.filter.generic.top			= g_arenaservers.filter.generic.y;
	g_arenaservers.filter.generic.bottom		= g_arenaservers.filter.generic.y + SMALLCHAR_HEIGHT;

	g_arenaservers.showfull.generic.type		= MTYPE_RADIOBUTTON;
	g_arenaservers.showfull.generic.name		= "Hide Full:";	// RWA: was Show Full
	g_arenaservers.showfull.generic.flags		= QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	g_arenaservers.showfull.generic.callback	= ArenaServers_Event;
	g_arenaservers.showfull.generic.id			= ID_SHOW_FULL;
	g_arenaservers.showfull.generic.x			= left + width - 30 * SMALLCHAR_WIDTH;	// RWA: gap before Hide Empty
	g_arenaservers.showfull.generic.y			= y;

	g_arenaservers.showempty.generic.type		= MTYPE_RADIOBUTTON;
	g_arenaservers.showempty.generic.name		= "Hide Empty:";	// RWA: was Show Empty
	g_arenaservers.showempty.generic.flags		= QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	g_arenaservers.showempty.generic.callback	= ArenaServers_Event;
	g_arenaservers.showempty.generic.id			= ID_SHOW_EMPTY;
	// RWA: server browser control placement
	g_arenaservers.showempty.generic.x			= left + width - 7 * SMALLCHAR_WIDTH;
	g_arenaservers.showempty.generic.y			= y;

	g_arenaservers.list.generic.type			= MTYPE_SCROLLLIST;
	g_arenaservers.list.generic.flags			= QMF_HIGHLIGHT_IF_FOCUS;
	g_arenaservers.list.generic.id				= ID_LIST;
	g_arenaservers.list.generic.callback		= ArenaServers_Event;
	g_arenaservers.list.generic.ownerdraw		= ArenaServers_DrawList;	// RWA: columns
	g_arenaservers.list.generic.x				= left + 2;
	g_arenaservers.list.generic.y				= BROWSER_LIST_Y;
	g_arenaservers.list.width					= ( width - 4 ) / SMALLCHAR_WIDTH;
	g_arenaservers.list.height					= BROWSER_LIST_ROWS;
	g_arenaservers.list.scroll					= BROWSER_LIST_ROWS;
	g_arenaservers.list.generic.dblclick		= ArenaServers_Dblclick;
	g_arenaservers.list.itemnames				= (const char **)g_arenaservers.items;
	for( i = 0; i < MAX_LISTBOXITEMS; i++ ) {
		g_arenaservers.items[i] = g_arenaservers.table[i].buff;
	}

	y = BROWSER_STATUS_Y;	// RWA
	g_arenaservers.status.generic.type		= MTYPE_TEXT;
	g_arenaservers.status.generic.x			= 320;
	g_arenaservers.status.generic.y			= y;
	g_arenaservers.status.string			= statusbuffer;
	g_arenaservers.status.style				= UI_CENTER|UI_SMALLFONT;
	g_arenaservers.status.color				= menu_text_color;

	y += SMALLCHAR_HEIGHT;
	g_arenaservers.statusbar.generic.type   = MTYPE_TEXT;
	g_arenaservers.statusbar.generic.x	    = 320;
	g_arenaservers.statusbar.generic.y	    = y;
	g_arenaservers.statusbar.string	        = "";
	g_arenaservers.statusbar.style	        = UI_CENTER|UI_SMALLFONT;
	g_arenaservers.statusbar.color	        = text_color_normal;

	// RWA: Favorites only: remove, under the right end of the panel
	g_arenaservers.remove.generic.type		= MTYPE_BITMAP;
	g_arenaservers.remove.generic.name		= ART_REMOVE0;
	g_arenaservers.remove.generic.flags		= QMF_LEFT_JUSTIFY|QMF_PULSEIFFOCUS;
	g_arenaservers.remove.generic.callback	= ArenaServers_Event;
	g_arenaservers.remove.generic.id		= ID_REMOVE;
	// RWA: server browser control placement
	g_arenaservers.remove.generic.x			= left + width - 96;
	g_arenaservers.remove.generic.y			= BROWSER_STATUS_Y - 4;
	g_arenaservers.remove.width				= 96;
	g_arenaservers.remove.height			= 48;
	g_arenaservers.remove.focuspic			= ART_REMOVE1;

	// RWA: Back and Refresh on the left, Specify, Create and Connect on the
	// right, at the edges of the layout area
	g_arenaservers.back.generic.type		= MTYPE_BITMAP;
	g_arenaservers.back.generic.name		= ART_BACK0;
	g_arenaservers.back.generic.flags		= QMF_LEFT_JUSTIFY|QMF_PULSEIFFOCUS;
	g_arenaservers.back.generic.callback	= ArenaServers_Event;
	g_arenaservers.back.generic.id			= ID_BACK;
	// RWA: server browser control placement
	g_arenaservers.back.generic.x			= left - 8;
	g_arenaservers.back.generic.y			= 480-64;
	g_arenaservers.back.width				= 128;
	g_arenaservers.back.height				= 64;
	g_arenaservers.back.focuspic			= ART_BACK1;

	g_arenaservers.refresh.generic.type		= MTYPE_BITMAP;
	g_arenaservers.refresh.generic.name		= ART_REFRESH0;
	g_arenaservers.refresh.generic.flags	= QMF_LEFT_JUSTIFY|QMF_PULSEIFFOCUS;
	g_arenaservers.refresh.generic.callback	= ArenaServers_Event;
	g_arenaservers.refresh.generic.id		= ID_REFRESH;
	g_arenaservers.refresh.generic.x		= left - 8 + 128;	// RWA
	g_arenaservers.refresh.generic.y		= 480-64;
	g_arenaservers.refresh.width			= 128;
	g_arenaservers.refresh.height			= 64;
	g_arenaservers.refresh.focuspic			= ART_REFRESH1;

	// RWA: Specify moved after Refresh (right side)
	g_arenaservers.specify.generic.type	    = MTYPE_BITMAP;
	g_arenaservers.specify.generic.name		= ART_SPECIFY0;
	g_arenaservers.specify.generic.flags    = QMF_LEFT_JUSTIFY|QMF_PULSEIFFOCUS;
	g_arenaservers.specify.generic.callback = ArenaServers_Event;
	g_arenaservers.specify.generic.id	    = ID_SPECIFY;
	g_arenaservers.specify.generic.x		= left + width + 8 - 3 * 128;	// RWA
	g_arenaservers.specify.generic.y		= 480-64;
	g_arenaservers.specify.width  		    = 128;
	g_arenaservers.specify.height  		    = 64;
	g_arenaservers.specify.focuspic         = ART_SPECIFY1;

	g_arenaservers.create.generic.type		= MTYPE_BITMAP;
	g_arenaservers.create.generic.name		= ART_CREATE0;
	g_arenaservers.create.generic.flags		= QMF_LEFT_JUSTIFY|QMF_PULSEIFFOCUS;
	g_arenaservers.create.generic.callback	= ArenaServers_Event;
	g_arenaservers.create.generic.id		= ID_CREATE;
	g_arenaservers.create.generic.x			= left + width + 8 - 2 * 128;	// RWA
	g_arenaservers.create.generic.y			= 480-64;
	g_arenaservers.create.width				= 128;
	g_arenaservers.create.height			= 64;
	g_arenaservers.create.focuspic			= ART_CREATE1;

	g_arenaservers.go.generic.type			= MTYPE_BITMAP;
	g_arenaservers.go.generic.name			= ART_CONNECT0;
	g_arenaservers.go.generic.flags			= QMF_RIGHT_JUSTIFY|QMF_PULSEIFFOCUS;
	g_arenaservers.go.generic.callback		= ArenaServers_Event;
	g_arenaservers.go.generic.id			= ID_CONNECT;
	g_arenaservers.go.generic.x				= left + width + 8;	// RWA
	g_arenaservers.go.generic.y				= 480-64;
	g_arenaservers.go.width					= 128;
	g_arenaservers.go.height				= 64;
	g_arenaservers.go.focuspic				= ART_CONNECT1;

	// RWA: no banner item (drawn by ArenaServers_MenuDraw), no levelshot or arrows
	Menu_AddItem( &g_arenaservers.menu, (void*) &g_arenaservers.master );
	Menu_AddItem( &g_arenaservers.menu, (void*) &g_arenaservers.gametype );
	Menu_AddItem( &g_arenaservers.menu, (void*) &g_arenaservers.sortkey );
	Menu_AddItem( &g_arenaservers.menu, (void*) &g_arenaservers.filter );	// RWA: before the Hide buttons (row order)
	Menu_AddItem( &g_arenaservers.menu, (void*) &g_arenaservers.showfull);
	Menu_AddItem( &g_arenaservers.menu, (void*) &g_arenaservers.showempty );

	Menu_AddItem( &g_arenaservers.menu, (void*) &g_arenaservers.list );
	Menu_AddItem( &g_arenaservers.menu, (void*) &g_arenaservers.status );
	Menu_AddItem( &g_arenaservers.menu, (void*) &g_arenaservers.statusbar );

	Menu_AddItem( &g_arenaservers.menu, (void*) &g_arenaservers.remove );
	Menu_AddItem( &g_arenaservers.menu, (void*) &g_arenaservers.back );
	Menu_AddItem( &g_arenaservers.menu, (void*) &g_arenaservers.refresh );
	Menu_AddItem( &g_arenaservers.menu, (void*) &g_arenaservers.specify );	// RWA: left to right order
	Menu_AddItem( &g_arenaservers.menu, (void*) &g_arenaservers.create );
	Menu_AddItem( &g_arenaservers.menu, (void*) &g_arenaservers.go );

	// RWA: the filter controls use the System page look: the Servers, Mode and
	// Sort By values in boxed arrow cyclers, Hide Full and Hide Empty as
	// ON/OFF pills (the rest of the approved layout is unchanged)
	ArenaServers_StyleControls();

	ArenaServers_LoadFavorites();

	g_servertype = Com_Clamp( 0, 3, ui_browserMaster.integer );
	// hack to get rid of MPlayer stuff
	value = g_servertype;
	if (value >= 1)
		value--;
	g_arenaservers.master.curvalue = value;

	// RWA: ui_browserGameType is the Mode filter's bg_modeTable row + 1
	g_gametype = -1;
	g_arenaservers.gametype.curvalue = 0;
	for ( i = 1; browser_modeItems[i]; i++ ) {
		if ( browser_modeRows[i] + 1 == ui_browserGameType.integer ) {
			g_gametype = browser_modeRows[i];
			g_arenaservers.gametype.curvalue = i;
			break;
		}
	}

	g_sortkey = Com_Clamp( 0, 4, ui_browserSortKey.integer );
	g_arenaservers.sortkey.curvalue = g_sortkey;

	g_fullservers = Com_Clamp( 0, 1, ui_browserShowFull.integer );
	g_arenaservers.showfull.curvalue = !g_fullservers;	// RWA: Hide Full button

	g_emptyservers = Com_Clamp( 0, 1, ui_browserShowEmpty.integer );
	g_arenaservers.showempty.curvalue = !g_emptyservers;	// RWA: Hide Empty button
	
	// force to initial state and refresh
	type = g_servertype;
	g_servertype = -1;
	ArenaServers_SetType( type );

	trap_Cvar_Register(NULL, "debug_protocol", "", 0 );
}


/*
=================
ArenaServers_Cache
=================
*/
void ArenaServers_Cache( void ) {
	trap_R_RegisterShaderNoMip( ART_BACK0 );
	trap_R_RegisterShaderNoMip( ART_BACK1 );
	trap_R_RegisterShaderNoMip( ART_CREATE0 );
	trap_R_RegisterShaderNoMip( ART_CREATE1 );
	trap_R_RegisterShaderNoMip( ART_SPECIFY0 );
	trap_R_RegisterShaderNoMip( ART_SPECIFY1 );
	trap_R_RegisterShaderNoMip( ART_REFRESH0 );
	trap_R_RegisterShaderNoMip( ART_REFRESH1 );
	trap_R_RegisterShaderNoMip( ART_CONNECT0 );
	trap_R_RegisterShaderNoMip( ART_CONNECT1 );
	trap_R_RegisterShaderNoMip( ART_ARROWS0  );
	trap_R_RegisterShaderNoMip( ART_ARROWS_UP );
	trap_R_RegisterShaderNoMip( ART_ARROWS_DOWN );
	trap_R_RegisterShaderNoMip( ART_UNKNOWNMAP );
}


/*
=================
UI_ArenaServersMenu
=================
*/
void UI_ArenaServersMenu( void ) {
	ArenaServers_MenuInit();
	UI_PushMenu( &g_arenaservers.menu );
}						  
