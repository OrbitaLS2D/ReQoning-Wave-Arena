// Copyright (C) 1999-2000 Id Software, Inc.
//
#include "ui_local.h"

/*
===============================================================================

CONNECTION SCREEN

===============================================================================
*/

//qboolean	passwordNeeded = qtrue;
//menufield_s passwordField;

static connstate_t	lastConnState;
static char			lastLoadingText[MAX_INFO_VALUE];

static void UI_ReadableSize ( char *buf, int bufsize, int value )
{
	if (value > 1024*1024*1024 ) { // gigs
		Com_sprintf( buf, bufsize, "%d", value / (1024*1024*1024) );
		Com_sprintf( buf+strlen(buf), bufsize-strlen(buf), ".%02d GB", 
			(value % (1024*1024*1024))*100 / (1024*1024*1024) );
	} else if (value > 1024*1024 ) { // megs
		Com_sprintf( buf, bufsize, "%d", value / (1024*1024) );
		Com_sprintf( buf+strlen(buf), bufsize-strlen(buf), ".%02d MB", 
			(value % (1024*1024))*100 / (1024*1024) );
	} else if (value > 1024 ) { // kilos
		Com_sprintf( buf, bufsize, "%d KB", value / 1024 );
	} else { // bytes
		Com_sprintf( buf, bufsize, "%d bytes", value );
	}
}

// Assumes time is in msec
static void UI_PrintTime ( char *buf, int bufsize, int time ) {
	time /= 1000;  // change to seconds

	if (time > 3600) { // in the hours range
		Com_sprintf( buf, bufsize, "%d hr %d min", time / 3600, (time % 3600) / 60 );
	} else if (time > 60) { // mins
		Com_sprintf( buf, bufsize, "%d min %d sec", time / 60, time % 60 );
	} else  { // secs
		Com_sprintf( buf, bufsize, "%d sec", time );
	}
}

/*
===============================================================================

RWA connect screen (QL-style layout in the RWA menu theme).
cgame/cg_info.c CG_DrawInformation draws the same layout while loading, so
the screen does not jump when the client goes from connecting to loading.
All coordinates are virtual 640x480; the layout spreads into the widescreen
side areas through uis.screenXmin/screenXmax without changing the scale.

===============================================================================
*/

#define RWACS_TOP		92		// top of map preview
#define RWACS_PH		240		// preview height (4:3 box, how id draws levelshots)
#define RWACS_PW		320
#define RWACS_GAP		24
#define RWACS_COLMIN	248
#define RWACS_COLMAX	340
#define RWACS_BAR		392		// bottom bar (cgame puts the loading icons here)

typedef struct {
	float	L, R;			// visible virtual x range
	float	sx, total;		// content block
	float	px, py, pw, ph;	// map preview
	float	cx, cw;			// right column
} rwaConnLayout_t;

static vec4_t rwacs_dim		= { 0.62f, 0.72f, 0.82f, 1.00f };
static vec4_t rwacs_panel	= { 0.02f, 0.05f, 0.09f, 0.72f };
static vec4_t rwacs_steel	= { 0.45f, 0.58f, 0.72f, 0.90f };
static vec4_t rwacs_cyan	= { 0.00f, 0.69f, 0.86f, 1.00f };

static void UI_RWAConnLayout( rwaConnLayout_t *l ) {
	float W;

	l->L = uis.screenXmin;
	l->R = uis.screenXmax;
	W = l->R - l->L;

	l->pw = RWACS_PW;
	l->ph = RWACS_PH;
	l->cw = W - 2 * RWACS_GAP - l->pw - RWACS_GAP;
	if ( l->cw > RWACS_COLMAX ) l->cw = RWACS_COLMAX;
	if ( l->cw < RWACS_COLMIN ) l->cw = RWACS_COLMIN;
	l->total = l->pw + RWACS_GAP + l->cw;
	l->sx = l->L + ( W - l->total ) * 0.5f;
	if ( l->sx < l->L + RWACS_GAP ) l->sx = l->L + RWACS_GAP;

	l->px = l->sx;
	l->py = RWACS_TOP;
	l->cx = l->px + l->pw + RWACS_GAP;
}

// trim a string with "..." until it fits maxw virtual pixels
static void UI_RWAFit( char *buf, float maxw, int style, qboolean keepEnd ) {
	float scale = UI_ProportionalSizeScale( style );
	int len = strlen( buf );

	if ( UI_ProportionalStringWidth( buf ) * scale <= maxw )
		return;
	while ( len > 4 && UI_ProportionalStringWidth( buf ) * scale > maxw ) {
		if ( keepEnd ) {
			memmove( buf + 3, buf + 4, len - 3 );	// drop the char after "..."
			buf[0] = buf[1] = buf[2] = '.';
		} else {
			buf[len - 4] = '.'; buf[len - 3] = '.'; buf[len - 2] = '.'; buf[len - 1] = '\0';
		}
		len = strlen( buf );
	}
}

static void UI_RWABox( float x, float y, float w, float h, float t, const float *color ) {
	UI_FillRect( x, y, w, t, color );
	UI_FillRect( x, y + h - t, w, t, color );
	UI_FillRect( x, y + t, t, h - 2 * t, color );
	UI_FillRect( x + w - t, y + t, t, h - 2 * t, color );
}

static void UI_RWAFrame( float x, float y, float w, float h ) {
	UI_FillRect( x - 5, y - 5, w + 10, h + 10, rwacs_panel );
	UI_RWABox( x - 5, y - 5, w + 10, h + 10, 1.5f, rwacs_steel );
	UI_RWABox( x - 2, y - 2, w + 4, h + 4, 1.0f, rwacs_cyan );
}

static void UI_RWABackground( void ) {
	// 16:9 art, cropped (not stretched) to the window aspect
	float aspect = (float)uis.glconfig.vidWidth / (float)uis.glconfig.vidHeight;
	float s0 = 0, s1 = 1, t0 = 0, t1 = 1, f;

	if ( !uis.rwaLoadBackShader ) {
		UI_FillRect( uis.screenXmin, -uis.biasY / uis.scale, uis.screenXmax - uis.screenXmin, 480 + 2 * uis.biasY / uis.scale, rwacs_panel );
		return;
	}
	if ( aspect < 16.0f / 9.0f ) {
		f = aspect / ( 16.0f / 9.0f );
		s0 = 0.5f - f * 0.5f; s1 = 0.5f + f * 0.5f;
	} else {
		f = ( 16.0f / 9.0f ) / aspect;
		t0 = 0.5f - f * 0.5f; t1 = 0.5f + f * 0.5f;
	}
	UI_SetColor( NULL );
	trap_R_DrawStretchPic( 0, 0, uis.glconfig.vidWidth, uis.glconfig.vidHeight, s0, t0, s1, t1, uis.rwaLoadBackShader );
}

static void UI_DisplayDownloadInfo( const char *downloadName, const rwaConnLayout_t *l ) {
	int downloadSize, downloadCount, downloadTime, percentage;
	char dlSizeBuf[64], totalSizeBuf[64], xferRateBuf[64], dlTimeBuf[64], buf[MAX_INFO_VALUE];
	int xferRate, div;
	int style = UI_LEFT|UI_SMALLFONT|UI_DROPSHADOW;
	// RWA: draw progress in the right column (same slot as GAME DETAILS on
	// the loading screen) so it no longer covers the connect shot.
	float x = l->cx, y = l->py, w = l->cw;
	vec4_t barCol;

	trap_Cvar_VariableStringBuffer( "cl_downloadSize", buf, sizeof( buf ) );
	downloadSize = atoi( buf );
	trap_Cvar_VariableStringBuffer( "cl_downloadCount", buf, sizeof( buf ) );
	downloadCount = atoi( buf );
	trap_Cvar_VariableStringBuffer( "cl_downloadTime", buf, sizeof( buf ) );
	downloadTime = atoi( buf );

	// RWA: RWA connect screen download panel
	percentage = 0;
	if ( downloadSize > 0 ) {
		if ( downloadCount > 21474836 ) {// x100 could cause overflow!
			div = downloadSize >> 8;
			if ( div )
				percentage = (downloadCount >> 8) * 100 / div;
		} else
			percentage = downloadCount * 100 / downloadSize;
		if ( percentage > 100 )
			percentage = 100;
	}

	// RWA: RWA connect screen download panel
	UI_DrawProportionalString( x, y, "DOWNLOADING", UI_LEFT|UI_SMALLFONT, color_menu_focus );
	UI_FillRect( x, y + 22, w, 1, rwacs_cyan );

	Q_strncpyz( buf, downloadName, sizeof( buf ) );
	UI_RWAFit( buf, w, style, qtrue );
	UI_DrawProportionalString( x, y + 32, buf, style, color_menu );

	UI_ReadableSize( dlSizeBuf,		sizeof dlSizeBuf,		downloadCount );
	UI_ReadableSize( totalSizeBuf,	sizeof totalSizeBuf,	downloadSize );

	// RWA: RWA connect screen download panel
	if ( downloadSize )
		UI_DrawProportionalString( x, y + 60, va( "%d%%  %s of %s", percentage, dlSizeBuf, totalSizeBuf ), style, color_menu );
	else
		UI_DrawProportionalString( x, y + 60, va( "%s copied", dlSizeBuf ), style, color_menu );

	xferRate = 0;
	if ( downloadCount >= 4096 && downloadTime && ( uis.realtime - downloadTime ) / 1000 )
		xferRate = downloadCount / ( ( uis.realtime - downloadTime ) / 1000 );

	if ( downloadSize && xferRate ) {
		int n = downloadSize / xferRate; // estimated time for entire d/l in secs

		// We do it in K (/1024) because we'd overflow around 4MB
		n = (n - (((downloadCount/1024) * n) / (downloadSize/1024))) * 1000;
		// RWA: RWA connect screen download panel
		UI_PrintTime( dlTimeBuf, sizeof dlTimeBuf, n );
		UI_DrawProportionalString( x, y + 86, va( "Time left: %s", dlTimeBuf ), style, rwacs_dim );
	} else {
		UI_DrawProportionalString( x, y + 86, "Time left: estimating", style, rwacs_dim );
	}

	if ( xferRate ) {
		// RWA: RWA connect screen download panel
		UI_ReadableSize( xferRateBuf, sizeof xferRateBuf, xferRate );
		UI_DrawProportionalString( x, y + 112, va( "Rate: %s/sec", xferRateBuf ), style, rwacs_dim );
	}

	// progress bar
	// RWA: RWA connect screen download panel
	UI_RWABox( x, l->py + l->ph - 30, w, 12, 1.0f, rwacs_steel );
	if ( downloadSize > 0 ) {
		Vector4Copy( rwacs_cyan, barCol );
		UI_FillRect( x + 2, l->py + l->ph - 28, ( w - 4 ) * percentage / 100.0f, 8, barCol );
	}
}

/*
========================
UI_DrawConnectScreen

This will also be overlaid on the cgame info screen during loading
to prevent it from blinking away too rapidly on local or lan games.
RWA: the cgame info screen now draws the full layout itself, so the
overlay pass draws nothing (it would only double the panels).
========================
*/
void UI_DrawConnectScreen( qboolean overlay ) {
	char			*s;
	uiClientState_t	cstate;
	// RWA: RWA connect screen layout
	char			buf[MAX_INFO_VALUE];
	char			pendingDownload[MAX_INFO_VALUE];
	rwaConnLayout_t	l;
	float			fx;		// header / status center
	float			hx, hw;	// header rule x/width
	qboolean		pendingDownloading;

	UI_VideoCheck( trap_Milliseconds() );

	Menu_Cache();

	// see what information we should display
	trap_GetClientState( &cstate );

	if ( lastConnState > cstate.connState ) {
		lastLoadingText[0] = '\0';
	}
	lastConnState = cstate.connState;

	if ( overlay ) {
		return;
	}

	// dark untitled RWA backdrop (not the main menu art)
	UI_RWABackground();
	UI_RWAConnLayout( &l );

	// RWA: the two-column layout (SERVER HOST, levelshot, GAME DETAILS) is
	// drawn by cgame CG_DrawInformation at CA_LOADING. While connecting we
	// only have the address, not serverinfo, so there is no levelshot lookup
	// here. The shot stays centered until a download starts; then we keep
	// the two-column layout so progress can sit in the right column.
	pendingDownload[0] = '\0';
	pendingDownloading = qfalse;
	if ( cstate.connState == CA_CONNECTED ) {
		trap_Cvar_VariableStringBuffer( "cl_downloadName", pendingDownload, sizeof( pendingDownload ) );
		if ( pendingDownload[0] )
			pendingDownloading = qtrue;
	}

	if ( !pendingDownloading ) {
		l.px = l.L + ( l.R - l.L - l.pw ) * 0.5f;
		l.py = RWACS_TOP;
		fx = l.px + l.pw * 0.5f;
		hx = l.px;
		hw = l.pw;
	} else {
		fx = l.sx + l.total * 0.5f;
		hx = l.sx;
		hw = l.total;
	}

	// header: CONNECTING TO <address>
	UI_DrawProportionalString( fx, 24, "CONNECTING TO", UI_CENTER|UI_SMALLFONT, color_menu_focus );
	Q_strncpyz( buf, cstate.servername, sizeof( buf ) );
	UI_RWAFit( buf, hw, 0, qfalse );
	UI_DrawProportionalString( fx, 46, buf, UI_CENTER|UI_DROPSHADOW, color_menu );
	UI_FillRect( hx, 80, hw, 1, rwacs_cyan );
	UI_FillRect( hx, 81, hw, 1, rwacs_steel );

	// frame: always the RWA arena render
	UI_RWAFrame( l.px, l.py, l.pw, l.ph );
	if ( uis.rwaConnectShotShader ) {
		UI_SetColor( NULL );
		UI_DrawHandlePic( l.px, l.py, l.pw, l.ph, uis.rwaConnectShotShader );
	}

	// server info (server full, bad version, etc), centered under the status
	if ( cstate.connState < CA_CONNECTED && cstate.messageString[0] ) {
		UI_DrawProportionalString_AutoWrapped( fx, l.py + l.ph + 32, l.pw, 20, cstate.messageString, UI_CENTER|UI_SMALLFONT|UI_DROPSHADOW, color_menu );
	}

	// bottom bar (global MOTD while connecting; cgame puts loading icons here)
	UI_FillRect( l.L, RWACS_BAR, l.R - l.L, 480 + uis.biasY / uis.scale - RWACS_BAR, rwacs_panel );
	UI_FillRect( l.L, RWACS_BAR, l.R - l.L, 1, rwacs_cyan );
	UI_FillRect( l.L, RWACS_BAR + 1, l.R - l.L, 1, rwacs_steel );
	Q_strncpyz( buf, Info_ValueForKey( cstate.updateInfoString, "motd" ), sizeof( buf ) );
	if ( buf[0] ) {
		UI_RWAFit( buf, l.R - l.L - 32, UI_SMALLFONT, qfalse );
		UI_DrawProportionalString( ( l.L + l.R ) / 2, RWACS_BAR + 30, buf, UI_CENTER|UI_SMALLFONT, rwacs_dim );
	}

	// status under the preview
	switch ( cstate.connState ) {
	case CA_CONNECTING:
		s = va("Awaiting challenge...%i", cstate.connectPacketCount);
		break;
	case CA_CHALLENGING:
		s = va("Awaiting connection...%i", cstate.connectPacketCount);
		break;
	case CA_CONNECTED:
		// RWA: pendingDownload was already read for the layout choice above
		if ( pendingDownloading ) {
			UI_DisplayDownloadInfo( pendingDownload, &l );
			s = "Downloading...";
			break;
		}
		s = "Awaiting gamestate...";
		break;
	default:
		return;
	}

	// RWA: RWA connect screen layout
	UI_DrawProportionalString( fx, l.py + l.ph + 10, s, UI_CENTER|UI_SMALLFONT|UI_DROPSHADOW, color_menu );

	// password required / connection rejected information goes here
}


/*
===================
UI_KeyConnect
===================
*/
void UI_KeyConnect( int key ) {
	if ( key == K_ESCAPE ) {
		trap_Cmd_ExecuteText( EXEC_APPEND, "disconnect\n" );
		return;
	}
}
