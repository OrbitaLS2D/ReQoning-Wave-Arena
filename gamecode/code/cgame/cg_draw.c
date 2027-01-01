// Copyright (C) 1999-2000 Id Software, Inc.
//
// cg_draw.c -- draw all of the graphical elements during
// active (after loading) gameplay

#include "cg_local.h"

int drawTeamOverlayModificationCount = -1;

int sortedTeamPlayers[TEAM_MAXOVERLAY];
int	numSortedTeamPlayers;



/*
==============
CG_DrawField

Draws large numbers for status bar and powerups
==============
*/
static void CG_DrawField (int x, int y, int width, int value) {
	char	num[16], *ptr;
	int		l;
	int		frame;

	if ( width < 1 ) {
		return;
	}

	// draw number string
	if ( width > 5 ) {
		width = 5;
	}

	switch ( width ) {
	case 1:
		value = value > 9 ? 9 : value;
		value = value < 0 ? 0 : value;
		break;
	case 2:
		value = value > 99 ? 99 : value;
		value = value < -9 ? -9 : value;
		break;
	case 3:
		value = value > 999 ? 999 : value;
		value = value < -99 ? -99 : value;
		break;
	case 4:
		value = value > 9999 ? 9999 : value;
		value = value < -999 ? -999 : value;
		break;
	}

	Com_sprintf (num, sizeof(num), "%i", value);
	l = strlen(num);
	if (l > width)
		l = width;
	x += 2 + CHAR_WIDTH*(width - l);

	ptr = num;
	while (*ptr && l)
	{
		if (*ptr == '-')
			frame = STAT_MINUS;
		else
			frame = *ptr -'0';

		CG_DrawPic( x,y, CHAR_WIDTH, CHAR_HEIGHT, cgs.media.numberShaders[frame] );
		x += CHAR_WIDTH;
		ptr++;
		l--;
	}
}


/*
================
CG_Draw3DModel
================
*/
void CG_Draw3DModel( float x, float y, float w, float h, qhandle_t model, qhandle_t skin, vec3_t origin, vec3_t angles ) {
	refdef_t		refdef;
	refEntity_t		ent;

	if ( !cg_draw3dIcons.integer || !cg_drawIcons.integer ) {
		return;
	}

	CG_AdjustFrom640( &x, &y, &w, &h );

	memset( &refdef, 0, sizeof( refdef ) );

	memset( &ent, 0, sizeof( ent ) );
	AnglesToAxis( angles, ent.axis );
	VectorCopy( origin, ent.origin );
	ent.hModel = model;
	ent.customSkin = skin;
	ent.renderfx = RF_NOSHADOW;		// no stencil shadows

	refdef.rdflags = RDF_NOWORLDMODEL;

	AxisClear( refdef.viewaxis );

	refdef.fov_x = 30;
	refdef.fov_y = 30;

	refdef.x = x;
	refdef.y = y;
	refdef.width = w;
	refdef.height = h;

	refdef.time = cg.time;

	trap_R_ClearScene();
	trap_R_AddRefEntityToScene( &ent );
	trap_R_RenderScene( &refdef );
}



/*
================
CG_Draw3DModel
================
*/
void CG_Draw3DModelColor( float x, float y, float w, float h, qhandle_t model, qhandle_t skin, vec3_t origin, vec3_t angles, vec3_t color ) {
	refdef_t		refdef;
	refEntity_t		ent;

	if ( !cg_draw3dIcons.integer || !cg_drawIcons.integer ) {
		return;
	}

	CG_AdjustFrom640( &x, &y, &w, &h );

	memset( &refdef, 0, sizeof( refdef ) );

	memset( &ent, 0, sizeof( ent ) );
	AnglesToAxis( angles, ent.axis );
	VectorCopy( origin, ent.origin );
	ent.hModel = model;
	ent.customSkin = skin;
	ent.renderfx = RF_NOSHADOW;		// no stencil shadows

	refdef.rdflags = RDF_NOWORLDMODEL;

	AxisClear( refdef.viewaxis );

	refdef.fov_x = 30;
	refdef.fov_y = 30;

	refdef.x = x;
	refdef.y = y;
	refdef.width = w;
	refdef.height = h;

	refdef.time = cg.time;

	ent.shaderRGBA[0] = color[0] * 255;
	ent.shaderRGBA[1] = color[1] * 255;
	ent.shaderRGBA[2] = color[2] * 255;
	ent.shaderRGBA[3] = 255;

	trap_R_ClearScene();
	trap_R_AddRefEntityToScene( &ent );
	trap_R_RenderScene( &refdef );
}


/*
================
CG_DrawHead

Used for both the status bar and the scoreboard
================
*/
void CG_DrawHead( float x, float y, float w, float h, int clientNum, vec3_t headAngles ) {
	clipHandle_t	cm;
	clientInfo_t	*ci;
	float			len;
	vec3_t			origin;
	vec3_t			mins, maxs;

	ci = &cgs.clientinfo[ clientNum ];

	if ( cg_draw3dIcons.integer ) {
		cm = ci->headModel;
		if ( !cm ) {
			return;
		}

		// offset the origin y and z to center the head
		trap_R_ModelBounds( cm, mins, maxs );

		origin[2] = -0.5 * ( mins[2] + maxs[2] );
		origin[1] = 0.5 * ( mins[1] + maxs[1] );

		// calculate distance so the head nearly fills the box
		// assume heads are taller than wide
		len = 0.7 * ( maxs[2] - mins[2] );		
		origin[0] = len / 0.268;	// len / tan( fov/2 )

		// allow per-model tweaking
		VectorAdd( origin, ci->headOffset, origin );

		CG_Draw3DModelColor( x, y, w, h, ci->headModel, ci->headSkin, origin, headAngles, ci->headColor );
	} else if ( cg_drawIcons.integer ) {
		trap_R_SetColor ( NULL );
		CG_DrawPic( x, y, w, h, ci->modelIcon );
	}

	// if they are deferred, draw a cross out
	if ( ci->deferred ) {
		trap_R_SetColor ( NULL );
		CG_DrawPic( x, y, w, h, cgs.media.deferShader );
	}
}

/*
================
CG_DrawFlagModel

Used for both the status bar and the scoreboard
================
*/
void CG_DrawFlagModel( float x, float y, float w, float h, int team, qboolean force2D ) {
	qhandle_t		cm;
	float			len;
	vec3_t			origin, angles;
	vec3_t			mins, maxs;
	qhandle_t		handle;

	if ( !force2D && cg_draw3dIcons.integer ) {

		VectorClear( angles );

		cm = cgs.media.redFlagModel;

		// offset the origin y and z to center the flag
		trap_R_ModelBounds( cm, mins, maxs );

		origin[2] = -0.5 * ( mins[2] + maxs[2] );
		origin[1] = 0.5 * ( mins[1] + maxs[1] );

		// calculate distance so the flag nearly fills the box
		// assume heads are taller than wide
		len = 0.5 * ( maxs[2] - mins[2] );		
		origin[0] = len / 0.268;	// len / tan( fov/2 )

		angles[YAW] = 60 * sin( ( cg.time % TMOD_2000 ) / 2000.0 );;

		if( team == TEAM_RED ) {
			handle = cgs.media.redFlagModel;
		} else if( team == TEAM_BLUE ) {
			handle = cgs.media.blueFlagModel;
		} else if( team == TEAM_FREE ) {
			handle = cgs.media.neutralFlagModel;
		} else {
			return;
		}
		CG_Draw3DModel( x, y, w, h, handle, 0, origin, angles );
	} else if ( cg_drawIcons.integer ) {
		gitem_t *item;

		if( team == TEAM_RED ) {
			item = BG_FindItemForPowerup( PW_REDFLAG );
		} else if( team == TEAM_BLUE ) {
			item = BG_FindItemForPowerup( PW_BLUEFLAG );
		} else if( team == TEAM_FREE ) {
			item = BG_FindItemForPowerup( PW_NEUTRALFLAG );
		} else {
			return;
		}
		if (item) {
		  CG_DrawPic( x, y, w, h, cg_items[ ITEM_INDEX(item) ].icon );
		}
	}
}

/*
================
RWA: team background box for the RWA HUD
CG_DrawTeamBackground

================
*/
// RWA: team background box for the RWA HUD
void CG_DrawTeamBackground( int x, int y, int w, int h, float alpha, int team )
{
	vec4_t		hcolor;

	hcolor[3] = alpha;
	if ( team == TEAM_RED ) {
		hcolor[0] = 1.0f;
		hcolor[1] = 0.0f;
		hcolor[2] = 0.0f;
	} else if ( team == TEAM_BLUE ) {
		hcolor[0] = 0.0f;
		hcolor[1] = 0.1f;
		hcolor[2] = 1.0f;
	} else {
		return;
	}
	trap_R_SetColor( hcolor );
	CG_DrawPic( x, y, w, h, cgs.media.teamStatusBar );
	trap_R_SetColor( NULL );
}


/*
================
CG_HudValueColor

RWA: HUD number colors (TODO 25): white normal, yellow low, red critical.
================
*/
static const float *CG_HudValueColor( int value, int low, int critical ) {
	if ( value <= critical ) {
		return colorRed;
	}
	if ( value <= low ) {
		return colorYellow;
	}
	return colorWhite;
}


/*
================
CG_HudIconColor

RWA: team-tinted HUD icons (TODO 25); white when not on a team.
================
*/
static void CG_HudIconColor( vec4_t color ) {
	int team = cg.snap->ps.persistant[ PERS_TEAM ];

	color[3] = 1.0f;
	if ( cgs.gametype >= GT_TEAM && team == TEAM_RED ) {
		color[0] = 1.0f; color[1] = 0.55f; color[2] = 0.55f;
	} else if ( cgs.gametype >= GT_TEAM && team == TEAM_BLUE ) {
		color[0] = 0.55f; color[1] = 0.7f; color[2] = 1.0f;
	} else {
		color[0] = color[1] = color[2] = 1.0f;
	}
}


/*
================
CG_DrawStatusBar

RWA: flat 2D status bar (TODO 25): no 3D models or head; numbers in the
menu font with a drop shadow, icons tinted by team. Stock x positions.
================
*/
#define STATUSBAR_HEIGHT 60
#define HUD_NUMBER_HEIGHT	40	// RWA: status bar numbers in the menu font
static void CG_DrawStatusBar( void ) {
	centity_t	*cent;
	playerState_t	*ps;
	int			value;
	vec4_t		iconColor;
	const float	*numColor;
	float		y;
#ifdef MISSIONPACK
	vec3_t		angles;
	vec3_t		origin;
	qhandle_t	handle;
	static float colors[1][4] = {
		{ 1.0f, 0.69f, 0.0f, 1.0f } };    // normal
#endif
	static const float reloadColor[4] = { 0.5f, 0.5f, 0.5f, 1.0f };	// RWA: weapon firing

	if ( cg_drawStatus.integer == 0 ) {
		return;
	}

	// draw the team background
	CG_DrawTeamBackground( cgs.screenXmin, cgs.screenYmax - STATUSBAR_HEIGHT + 1,
		cgs.screenXmax - cgs.screenXmin + 1, STATUSBAR_HEIGHT, 
		0.33f, cg.snap->ps.persistant[ PERS_TEAM ] );

	y = cgs.screenYmax + 1 - ICON_SIZE;

	cent = &cg_entities[cg.snap->ps.clientNum];
	ps = &cg.snap->ps;

	// RWA: HUD icon colors
	CG_HudIconColor( iconColor );

#ifdef MISSIONPACK
	VectorClear( angles );
	if( cgs.gametype == GT_HARVESTER ) {
		origin[0] = 90;
		origin[1] = 0;
		origin[2] = -10;
		angles[YAW] = ( cg.time & 2047 ) * 360 / 2048.0;
		if( cg.snap->ps.persistant[PERS_TEAM] == TEAM_BLUE ) {
			handle = cgs.media.redCubeModel;
		} else {
			handle = cgs.media.blueCubeModel;
		}
		CG_Draw3DModel( 640 - (TEXT_ICON_SPACE + ICON_SIZE), 416, ICON_SIZE, ICON_SIZE, handle, 0, origin, angles );
	}
#endif
	//
	// ammo
	//
	if ( cent->currentState.weapon ) {
		value = ps->ammo[cent->currentState.weapon];
		// RWA: -1 is infinite ammo; gauntlet and grappling hook stay blank, a ranged
		// weapon with infinite ammo (instagib rail) shows an infinity sign instead
		if ( value > -1 || ( value == -1 && cent->currentState.weapon != WP_GAUNTLET
			&& cent->currentState.weapon != WP_GRAPPLING_HOOK ) ) {
			if ( cg.predictedPlayerState.weaponstate == WEAPON_FIRING
				&& cg.predictedPlayerState.weaponTime > 100 ) {
				// RWA: HUD ammo color: grey when reloading, red when empty or low
				numColor = reloadColor;	// draw as dark grey when reloading
			} else if ( value == 0 || cg.lowAmmoWarning == 2 ) {
				numColor = colorRed;
			} else if ( cg.lowAmmoWarning ) {
				numColor = colorYellow;
			} else {
				numColor = colorWhite;
			}
			if ( value == -1 ) {
				// RWA: infinity sign in place of the ammo count. Sized and placed to match the
				// Michroma digits: same baseline, right edge where the digits end (x ~86.2),
				// about 72% of the digit height as in Michroma. The texture has a little
				// padding (content x 9..247 of 256, y 1..127 of 128), hence the fractions.
				float	ny = y + ( ICON_SIZE - HUD_NUMBER_HEIGHT ) / 2;
				float	infW = 42.11f, infH = 20.45f;
				float	ix = 86.19f - infW * ( 247.0f / 256.0f );
				float	iy = ny + 32.41f - infH * ( 127.0f / 128.0f );
				float	ofs = HUD_NUMBER_HEIGHT / 14.0f;	// RWA: same shadow offset as CG_DrawPropString
				vec4_t	shadow;

				if ( numColor != reloadColor ) {
					numColor = colorWhite;	// RWA: infinite ammo is never low or empty
				}
				shadow[0] = shadow[1] = shadow[2] = 0.0f;
				shadow[3] = numColor[3] * 0.85f;
				trap_R_SetColor( shadow );
				CG_DrawPic( ix + ofs, iy + ofs, infW, infH, cgs.media.hudInfinity );
				trap_R_SetColor( numColor );
				CG_DrawPic( ix, iy, infW, infH, cgs.media.hudInfinity );
				trap_R_SetColor( NULL );
			} else {
				CG_DrawPropString( CHAR_WIDTH*3, y + ( ICON_SIZE - HUD_NUMBER_HEIGHT ) / 2, va( "%i", value ), numColor, HUD_NUMBER_HEIGHT, DS_SHADOW | DS_RIGHT );
			}

			if ( cg_drawIcons.integer ) {
				qhandle_t	icon;

				icon = cg_weapons[ cg.predictedPlayerState.weapon ].ammoIcon;
				if ( icon ) {
					// RWA: HUD icon colors
					trap_R_SetColor( iconColor );
					CG_DrawPic( CHAR_WIDTH*3 + TEXT_ICON_SPACE, y, ICON_SIZE, ICON_SIZE, icon );
					trap_R_SetColor( NULL );
				}
			}
		}
	}

	//
	// health
	//
	value = ps->stats[STAT_HEALTH];
	// RWA: HUD number colors and placement
	CG_DrawPropString( 185 + CHAR_WIDTH*3, y + ( ICON_SIZE - HUD_NUMBER_HEIGHT ) / 2, va( "%i", value ), CG_HudValueColor( value, 50, 25 ), HUD_NUMBER_HEIGHT, DS_SHADOW | DS_RIGHT );
	if ( cg_drawIcons.integer ) {
		trap_R_SetColor( iconColor );
		CG_DrawPic( 185 + CHAR_WIDTH*3 + TEXT_ICON_SPACE, y, ICON_SIZE, ICON_SIZE, cgs.media.healthIcon );
		trap_R_SetColor( NULL );
	}

	// flag carried: 2D flag beside the health icon
	// RWA: HUD flag icon placement
	if( cg.predictedPlayerState.powerups[PW_REDFLAG] ) {
		CG_DrawFlagModel( 185 + CHAR_WIDTH*3 + TEXT_ICON_SPACE + ICON_SIZE, y, ICON_SIZE, ICON_SIZE, TEAM_RED, qtrue );
	} else if( cg.predictedPlayerState.powerups[PW_BLUEFLAG] ) {
		CG_DrawFlagModel( 185 + CHAR_WIDTH*3 + TEXT_ICON_SPACE + ICON_SIZE, y, ICON_SIZE, ICON_SIZE, TEAM_BLUE, qtrue );
	} else if( cg.predictedPlayerState.powerups[PW_NEUTRALFLAG] ) {
		CG_DrawFlagModel( 185 + CHAR_WIDTH*3 + TEXT_ICON_SPACE + ICON_SIZE, y, ICON_SIZE, ICON_SIZE, TEAM_FREE, qtrue );
	}

	//
	// armor
	//
	value = ps->stats[STAT_ARMOR];
	if ( value > 0 ) {
		// RWA: HUD number colors and placement
		CG_DrawPropString( 370 + CHAR_WIDTH*3, y + ( ICON_SIZE - HUD_NUMBER_HEIGHT ) / 2, va( "%i", value ), CG_HudValueColor( value, 50, 25 ), HUD_NUMBER_HEIGHT, DS_SHADOW | DS_RIGHT );
		if ( cg_drawIcons.integer ) {
			trap_R_SetColor( iconColor );
			CG_DrawPic( 370 + CHAR_WIDTH*3 + TEXT_ICON_SPACE, y, ICON_SIZE, ICON_SIZE, cgs.media.armorIcon );
			trap_R_SetColor( NULL );
		}
	}

#ifdef MISSIONPACK
	//
	// cubes
	//
	if( cgs.gametype == GT_HARVESTER ) {
		value = ps->generic1;
		if( value > 99 ) {
			value = 99;
		}
		trap_R_SetColor( colors[0] );
		CG_DrawField (640 - (CHAR_WIDTH*2 + TEXT_ICON_SPACE + ICON_SIZE), y, 2, value);
		trap_R_SetColor( NULL );
		// if we didn't draw a 3D icon, draw a 2D icon for armor
		if ( !cg_draw3dIcons.integer && cg_drawIcons.integer ) {
			if( cg.snap->ps.persistant[PERS_TEAM] == TEAM_BLUE ) {
				handle = cgs.media.redCubeIcon;
			} else {
				handle = cgs.media.blueCubeIcon;
			}
			CG_DrawPic( 640 - (TEXT_ICON_SPACE + ICON_SIZE), y, ICON_SIZE, ICON_SIZE, handle );
		}
	}
#endif
}

/*
===========================================================================================

  UPPER RIGHT CORNER

===========================================================================================
*/

/*
================
CG_DrawSpeedMeter

RWA: cg_drawSpeed 1 under the crosshair, 2 bottom left (returns the new
bottom of the bottom-left stack); was 1 top right, else center.
================
*/
static float CG_DrawSpeedMeter( float y ) {
	const char *s;

	/* speed meter can get in the way of the scoreboard */
	if ( cg.scoreBoardShowing ) {
		return y;
	}

	s = va( "%1.0fups", cg.xyspeed );

	// RWA: cg_drawSpeed 2 draws the speed under the lag meter
	if ( cg_drawSpeed.integer == 2 ) {
		y -= BIGCHAR_HEIGHT + 4;
		CG_DrawString( cgs.screenXmin + 8, y, s, colorWhite, BIGCHAR_WIDTH, BIGCHAR_HEIGHT, 0, DS_SHADOW | DS_PROPORTIONAL );
		return y;
	}
	/* under the crosshair */
	// RWA: cg_drawSpeed draws centered
	CG_DrawString( 320, 300, s, colorWhite, BIGCHAR_WIDTH, BIGCHAR_HEIGHT, 0, DS_SHADOW | DS_CENTER | DS_PROPORTIONAL );
	return y;
}


/*
==================
CG_DrawSnapshot
==================
*/
static float CG_DrawSnapshot( float y ) {
	const char *s;

	s = va( "time:%i snap:%i cmd:%i", cg.snap->serverTime, 
		cg.latestSnapshotNum, cgs.serverCommandSequence );

	CG_DrawString( cgs.screenXmax - 4, y + 2, s, colorWhite, BIGCHAR_WIDTH, BIGCHAR_HEIGHT, 0, DS_SHADOW | DS_RIGHT );

	return y + BIGCHAR_HEIGHT + 4;
}


/*
==================
CG_DrawFPS
==================
*/
#define	FPS_FRAMES	4
static float CG_DrawFPS( float y ) {
	const char	*s;
	static int	previousTimes[FPS_FRAMES];
	static int	index;
	int		i, total;
	int		fps;
	static	int	previous;
	int		t, frameTime;

	// don't use serverTime, because that will be drifting to
	// correct for internet lag changes, timescales, timedemos, etc
	t = trap_Milliseconds();
	frameTime = t - previous;
	previous = t;

	previousTimes[index % FPS_FRAMES] = frameTime;
	index++;
	if ( index > FPS_FRAMES ) {
		// average multiple frames together to smooth changes out a bit
		total = 0;
		for ( i = 0 ; i < FPS_FRAMES ; i++ ) {
			total += previousTimes[i];
		}
		if ( !total ) {
			total = 1;
		}
		fps = 1000 * FPS_FRAMES / total;

		s = va( "%ifps", fps );
		CG_DrawString( cgs.screenXmax - 4, y + 2, s, colorWhite, BIGCHAR_WIDTH, BIGCHAR_HEIGHT, 0, DS_SHADOW | DS_RIGHT | DS_PROPORTIONAL );
	}

	return y + BIGCHAR_HEIGHT + 4;
}


/*
=================
CG_DrawTimer
=================
*/
static float CG_DrawTimer( float y ) {
	const char	*s;
	int			mins, seconds;
	int			msec;

	// RWA: in round-based modes show remaining round clock and round number
	if ( cgs.roundState != ROUND_NONE && !cg.warmup ) {
		if ( cgs.roundState == ROUND_ACTIVE && cgs.roundStateTime > 0 ) {
			msec = cgs.roundStateTime - cg.time;
			if ( msec < 0 ) {
				msec = 0;
			}
		} else {
			msec = 0;
		}
		seconds = ( msec + 999 ) / 1000;
		mins = seconds / 60;
		seconds -= mins * 60;
		s = va( "%i:%02i", mins, seconds );
		CG_DrawString( cgs.screenXmax - 4, y + 2, s, colorWhite, BIGCHAR_WIDTH, BIGCHAR_HEIGHT, 0, DS_SHADOW | DS_RIGHT | DS_PROPORTIONAL );
		y += BIGCHAR_HEIGHT + 4;
		if ( cgs.roundNum > 0 ) {
			s = va( "Round %i", cgs.roundNum );
			CG_DrawString( cgs.screenXmax - 4, y, s, colorWhite, SMALLCHAR_WIDTH, SMALLCHAR_HEIGHT, 0, DS_SHADOW | DS_RIGHT | DS_PROPORTIONAL );
			y += SMALLCHAR_HEIGHT + 4;
		}
		return y;
	}

	msec = cg.time - cgs.levelStartTime;

	seconds = msec / 1000;
	mins = seconds / 60;
	seconds -= mins * 60;

	s = va( "%i:%02i", mins, seconds );
	CG_DrawString( cgs.screenXmax - 4, y + 2, s, colorWhite, BIGCHAR_WIDTH, BIGCHAR_HEIGHT, 0, DS_SHADOW | DS_RIGHT | DS_PROPORTIONAL );

	return y + BIGCHAR_HEIGHT + 4;
}


/*
=================
CG_OverlayValueColor

RWA: team overlay health/armor color: blue over 100, white over 50,
yellow over 25, else red.
=================
*/
static void CG_OverlayValueColor( int value, float alpha, vec4_t color ) {
	if ( value > 100 ) {
		color[0] = 0.4f; color[1] = 0.65f; color[2] = 1.0f;
	} else if ( value > 50 ) {
		color[0] = color[1] = color[2] = 1.0f;
	} else if ( value > 25 ) {
		color[0] = 1.0f; color[1] = 1.0f; color[2] = 0.0f;
	} else {
		color[0] = 1.0f; color[1] = 0.2f; color[2] = 0.2f;
	}
	color[3] = alpha;
}


/*
=================
CG_DrawTeamOverlay

RWA: rewritten (TODO 7). Teammates only (not you), up to 9 rows:
status icon (flag or powerup), short name, health/armor (hidden in
instagib), weapon icon, location. Flag carrier row highlighted, dead
rows dimmed, team-color see-through bar, menu font. Always on the right:
upper = from y down (top right), else from y up (bottom right).
=================
*/
#define OVERLAY_MAXROWS		9
#define OVERLAY_ROW			11
#define OVERLAY_FONT		8
#define OVERLAY_ICON		8
#define OVERLAY_MAXLOCATION	96
static float CG_DrawTeamOverlay( float y, qboolean upper ) {
	int			rows[ OVERLAY_MAXROWS ];
	int			numRows, i, j, team;
	float		x, w, h, xx, rowY, alpha;
	float		nameW, valueW, locW, tw;
	qboolean	showValues, showLocations;
	clientInfo_t *ci;
	gitem_t		*item;
	vec4_t		color;
	char		loc[ 32 ];
	const char	*p;

	if ( !cg_drawTeamOverlay.integer ) {
		return y;
	}

	// RWA: RWA team overlay (columns, instagib hides health and armor)
	team = cg.snap->ps.persistant[ PERS_TEAM ];
	if ( team != TEAM_RED && team != TEAM_BLUE ) {
		return y; // Not on any team
	}

	// RWA: RWA team overlay (columns, instagib hides health and armor)
	numRows = 0;
	for ( i = 0; i < numSortedTeamPlayers && numRows < OVERLAY_MAXROWS; i++ ) {
		ci = cgs.clientinfo + sortedTeamPlayers[i];
		if ( !ci->infoValid || ci->team != team || sortedTeamPlayers[i] == cg.snap->ps.clientNum ) {
			continue;
		}
		rows[ numRows++ ] = sortedTeamPlayers[i];
	}
	if ( !numRows ) {
		return y;
	}

	// RWA: RWA team overlay (columns, instagib hides health and armor)
	showValues = ( cgs.modeRules && cgs.modeRules->instagib ) ? qfalse : qtrue;

	// column widths
	nameW = 0;
	showLocations = qfalse;
	locW = 0;
	for ( i = 0; i < numRows; i++ ) {
		ci = cgs.clientinfo + rows[i];
		tw = CG_PropStringWidth( ci->shortName, OVERLAY_FONT );
		if ( tw > nameW ) {
			nameW = tw;
		}
		p = CG_ConfigString( CS_LOCATIONS + ci->location );
		if ( ci->location > 0 && p && *p ) {
			showLocations = qtrue;
		}
	}
	if ( showLocations ) {
		locW = OVERLAY_MAXLOCATION;
	}
	valueW = showValues ? CG_PropStringWidth( "000/000", OVERLAY_FONT ) : 0;

	w = 2 + OVERLAY_ICON + 3 + nameW + 4 + ( showValues ? valueW + 4 : 0 ) + OVERLAY_ICON + ( showLocations ? 4 + locW : 0 ) + 3;
	h = numRows * OVERLAY_ROW;
	x = cgs.screenXmax + 1 - w;
	if ( !upper ) {
		y -= h;
	}

	CG_DrawTeamBackground( x, y, w, h, 0.33f, team );

	for ( i = 0; i < numRows; i++ ) {
		ci = cgs.clientinfo + rows[i];
		rowY = y + i * OVERLAY_ROW;
		alpha = ( ci->health <= 0 ) ? 0.4f : 1.0f;	// dead rows dimmed

		// flag carrier row highlighted
		if ( ci->powerups & ( ( 1 << PW_REDFLAG ) | ( 1 << PW_BLUEFLAG ) | ( 1 << PW_NEUTRALFLAG ) ) ) {
			color[0] = 1.0f; color[1] = 1.0f; color[2] = 0.3f; color[3] = 0.25f;
			CG_FillRect( x, rowY, w, OVERLAY_ROW, color );
		}

		color[0] = color[1] = color[2] = 1.0f;
		color[3] = alpha;
		trap_R_SetColor( color );

		// status icon: flag first, then the first powerup
		xx = x + 2;
		item = NULL;
		if ( ci->powerups & ( 1 << PW_REDFLAG ) ) {
			item = BG_FindItemForPowerup( PW_REDFLAG );
		} else if ( ci->powerups & ( 1 << PW_BLUEFLAG ) ) {
			item = BG_FindItemForPowerup( PW_BLUEFLAG );
		} else if ( ci->powerups & ( 1 << PW_NEUTRALFLAG ) ) {
			item = BG_FindItemForPowerup( PW_NEUTRALFLAG );
		} else {
			for ( j = PW_QUAD; j < PW_NUM_POWERUPS; j++ ) {
				if ( j == PW_FROZEN ) {	// RWA: not a pickup powerup icon
					continue;
				}
				if ( ci->powerups & ( 1 << j ) ) {
					item = BG_FindItemForPowerup( j );
					if ( item ) {
						break;
					}
				}
			}
		}
		// RWA: RWA team overlay (columns, instagib hides health and armor)
		if ( item ) {
			CG_DrawPic( xx, rowY + 1, OVERLAY_ICON, OVERLAY_ICON, trap_R_RegisterShader( item->icon ) );
		}
		xx += OVERLAY_ICON + 3;

		// short name
		CG_DrawPropString( xx, rowY + 1.5f, ci->shortName, color, OVERLAY_FONT, DS_SHADOW );
		xx += nameW + 4;

		// health/armor
		if ( showValues ) {
			vec4_t vc;

			tw = CG_PropStringWidth( "000", OVERLAY_FONT );
			CG_OverlayValueColor( ci->health, alpha, vc );
			CG_DrawPropString( xx + tw, rowY + 1.5f, va( "%i", ci->health > 0 ? ci->health : 0 ), vc, OVERLAY_FONT, DS_SHADOW | DS_RIGHT );
			CG_DrawPropString( xx + tw + 1, rowY + 1.5f, "/", color, OVERLAY_FONT, DS_SHADOW );
			CG_OverlayValueColor( ci->armor, alpha, vc );
			CG_DrawPropString( xx + valueW, rowY + 1.5f, va( "%i", ci->armor ), vc, OVERLAY_FONT, DS_SHADOW | DS_RIGHT );
			xx += valueW + 4;
		}

		// weapon icon
		// RWA: RWA team overlay (columns, instagib hides health and armor)
		trap_R_SetColor( color );
		if ( cg_weapons[ ci->curWeapon ].weaponIcon ) {
			CG_DrawPic( xx, rowY + 1, OVERLAY_ICON, OVERLAY_ICON, cg_weapons[ ci->curWeapon ].weaponIcon );
		}
		trap_R_SetColor( NULL );
		xx += OVERLAY_ICON;

		// location
		if ( showLocations ) {
			p = CG_ConfigString( CS_LOCATIONS + ci->location );
			if ( ci->location <= 0 || !p || !*p ) {
				p = "";
			}
			Q_strncpyz( loc, p, sizeof( loc ) );
			while ( loc[0] && CG_PropStringWidth( loc, OVERLAY_FONT ) > locW ) {
				loc[ strlen( loc ) - 1 ] = '\0';
			}
			CG_DrawPropString( xx + 4, rowY + 1.5f, loc, color, OVERLAY_FONT, DS_SHADOW );
		}
	}
	trap_R_SetColor( NULL );

	return upper ? y + h : y;
}


/*
=================
CG_DrawTeamMarkers

RWA: QL-style team markers (TODO 23): a locator triangle over each living
teammate in view, white/yellow/red by health, with the short name above
it; drawn through walls, no distance fade. Replaces the cg_drawFriend sprite.
RWA: now QL layout with numbers: the full player name, the health and armor
numbers under it (health white/yellow/red, armor blue, or white at 0), then
a drawn triangle. Teammates come from cg_entities by client number; the
server sends teammates regardless of PVS, so the markers stay through walls.
Dead teammates get a red skull and crossbones where they died, for 3 seconds
(CG_DeadTeammateMark). Frozen teammates are alive and keep the living marker.
=================
*/
#define RWA_DEAD_MARK_MSEC	3000	// RWA: QL cg_drawDeadFriendTime default

static qboolean CG_TeamMarkerPoint( const vec3_t origin, float height, float *x, float *y ) {
	vec3_t	point;

	VectorCopy( origin, point );
	point[2] += height;
	if ( !CG_WorldToScreen( point, x, y ) ) {
		return qfalse;
	}
	if ( *x < cgs.screenXmin || *x > cgs.screenXmax || *y < cgs.screenYmin || *y > cgs.screenYmax ) {
		return qfalse;
	}
	return qtrue;
}

/*
=================
CG_TeamMarkerBox

RWA: QL teammate marker size and placement (FnQL CG_AddTeammateMarker and
CG_ProjectWorldMarker), also used by Infected. The bottom of the icon sits
48 units above the player. The icon is 24 world units wide and at least
4 HUD units (640x480). Returns the box in real screen pixels.
=================
*/
static qboolean CG_TeamMarkerBox( const vec3_t origin, float *x, float *y, float *px, float *py, float *size ) {
	vec3_t	point, edge;
	float	ex, ey;

	if ( !CG_TeamMarkerPoint( origin, 48, x, y ) ) {
		return qfalse;
	}
	VectorCopy( origin, point );
	point[2] += 48.0f;
	VectorMA( point, 24.0f * 0.5f, cg.refdef.viewaxis[2], edge );
	if ( !CG_WorldToScreen( edge, &ex, &ey ) ) {
		return qfalse;
	}
	*size = fabs( ey - *y ) * cgs.screenYScale * 2.0f;
	if ( *size < 4.0f * cgs.screenYScale ) {
		*size = 4.0f * cgs.screenYScale;
	}
	*px = *x * cgs.screenXScale + cgs.screenXBias - *size * 0.5f;
	*py = *y * cgs.screenYScale + cgs.screenYBias - *size;	// bottom of the icon at the point
	return qtrue;
}

void CG_DeadTeammateMark( const entityState_t *obituary ) {
	int				target = obituary->otherEntityNum;
	const char		*info;
	int				team;

	if ( !cg.snap || target < 0 || target >= MAX_CLIENTS || target == cg.snap->ps.clientNum ) {
		return;
	}
	info = CG_ConfigString( CS_PLAYERS + target );
	if ( !info[0] || cgs.gametype < GT_TEAM ) {
		return;
	}
	if ( cgs.modeRules && cgs.modeRules->freeze ) {
		return;	// RWA: Freeze Tag: a killed player is frozen, not dead (QL shows no skull there)
	}
	team = cg.snap->ps.persistant[PERS_TEAM];
	if ( ( team != TEAM_RED && team != TEAM_BLUE ) || cgs.clientinfo[target].team != team ) {
		return;
	}
	cg.rwaDeadMarkTime[target] = cg.time ? cg.time : 1;
	// RWA: the obituary event is placed at the dead player's origin
	BG_EvaluateTrajectory( &obituary->pos, cg.snap->serverTime, cg.rwaDeadMarkOrigin[target] );
}

static void CG_DrawDeadTeamMarkers( int team ) {
	int				i;
	float			x, y, px, py, size;
	static const vec4_t skullColor = { 1.0f, 1.0f, 1.0f, 1.0f };

	for ( i = 0; i < MAX_CLIENTS; i++ ) {
		if ( !cg.rwaDeadMarkTime[i] ) {
			continue;
		}
		if ( cg.time < cg.rwaDeadMarkTime[i] || cg.time - cg.rwaDeadMarkTime[i] >= RWA_DEAD_MARK_MSEC
			|| !cgs.clientinfo[i].infoValid || cgs.clientinfo[i].team != team ) {
			cg.rwaDeadMarkTime[i] = 0;
			continue;
		}
		if ( !CG_TeamMarkerBox( cg.rwaDeadMarkOrigin[i], &x, &y, &px, &py, &size ) ) {
			continue;	// RWA: QL draws dead-teammate markers like living ones
		}
		trap_R_SetColor( skullColor );
		trap_R_DrawStretchPic( px, py, size, size, 0, 0, 1, 1, cgs.media.rwaDeadSkullShader );
		trap_R_SetColor( NULL );
	}
}

/*
=================
CG_DrawInfectedMarkers

RWA: QL Infected bite marker (FnQL cg_playerpresentation.c CG_PlayerSprites,
CG_PlayerFloatSprite; cg_poi.c). Only the local zombie sees it, and only over
survivors. It follows the survivor, 48 units above, through walls, for as
long as the survivor is sent to the client. Size: 24 world units, at least
4 HUD units. Alpha falls with the survivor's speed and reaches 0 at 500
units/s (QL g_rrInfectedSurvivorMinSpeed).
=================
*/
static void CG_DrawInfectedMarkers( void ) {
	int				i, count = 0;
	centity_t		*cent;
	clientInfo_t	*ci;
	vec3_t			point, edge;
	float			x, y, ex, ey, px, py, size;
	vec4_t			color;

	if ( !cgs.media.rwaInfectedBiteShader || cg.clientNum < 0 || cg.clientNum >= MAX_CLIENTS
		|| cgs.clientinfo[cg.clientNum].team != TEAM_RED ) {
		return;
	}
	for ( i = 0; i < MAX_CLIENTS && count < 32; i++ ) {
		cent = &cg_entities[i];
		if ( !cent->currentValid || cent->currentState.eType != ET_PLAYER
			|| cent->currentState.clientNum != i || i == cg.clientNum
			|| ( cent->currentState.eFlags & ( EF_DEAD | EF_NODRAW ) ) ) {
			continue;
		}
		ci = &cgs.clientinfo[i];
		if ( !ci->infoValid || ci->team != TEAM_BLUE ) {
			continue;
		}
		// QL: these higher-priority sprites replace the bite marker
		if ( cent->currentState.eFlags & ( EF_CONNECTION | EF_AWARD_DEFEND | EF_AWARD_ASSIST | EF_AWARD_CAP ) ) {
			continue;
		}
		count++;

		color[0] = color[1] = color[2] = 1.0f;
		color[3] = ( 500.0f - VectorLength( cent->currentState.pos.trDelta ) ) / 500.0f;
		if ( color[3] < 0.0f ) {
			color[3] = 0.0f;
		}

		VectorCopy( cent->lerpOrigin, point );
		point[2] += 48.0f;
		VectorMA( point, 24.0f * 0.5f, cg.refdef.viewaxis[2], edge );
		if ( !CG_WorldToScreen( point, &x, &y ) || !CG_WorldToScreen( edge, &ex, &ey ) ) {
			continue;
		}
		// draw in real screen pixels so the icon stays square
		size = fabs( ey - y ) * cgs.screenYScale * 2.0f;
		if ( size < 4.0f * cgs.screenYScale ) {
			size = 4.0f * cgs.screenYScale;
		}
		px = x * cgs.screenXScale + cgs.screenXBias - size * 0.5f;
		py = y * cgs.screenYScale + cgs.screenYBias - size;	// bottom of the icon at the point
		trap_R_SetColor( color );
		trap_R_DrawStretchPic( px, py, size, size, 0, 0, 1, 1, cgs.media.rwaInfectedBiteShader );
		trap_R_SetColor( NULL );
	}
}

static void CG_DrawTeamMarkers( void ) {
	int				i, team, health, armor;
	centity_t		*cent;
	clientInfo_t	*ci;
	float			x, y, px, py, size;
	const float		*healthColor;
	const float		*armorColor;
	static const vec4_t armorBlue = { 0.3f, 0.6f, 1.0f, 1.0f };
	char			text[16];
	float			tri = 12, numH = 9, nameH = 11;

	if ( cgs.gametype < GT_TEAM ) {
		return;
	}
	if ( cgs.modeRules && cgs.modeRules->infected ) {
		CG_DrawInfectedMarkers();	// RWA: QL Red Rover shows no teammate triangles or dead-teammate skulls
		return;
	}
	team = cg.snap->ps.persistant[ PERS_TEAM ];
	if ( team != TEAM_RED && team != TEAM_BLUE ) {
		return;
	}

	for ( i = 0; i < MAX_CLIENTS; i++ ) {
		cent = &cg_entities[i];
		if ( !cent->currentValid || cent->currentState.eType != ET_PLAYER
			|| cent->currentState.clientNum != i || i == cg.snap->ps.clientNum
			|| ( cent->currentState.eFlags & EF_DEAD ) ) {
			continue;
		}
		ci = &cgs.clientinfo[i];
		if ( !ci->infoValid || ci->team != team ) {
			continue;
		}
		if ( !CG_TeamMarkerBox( cent->lerpOrigin, &x, &y, &px, &py, &size ) ) {
			continue;
		}
		tri = size / cgs.screenYScale;
		health = ci->health;
		armor = ci->armor;
		if ( health > 50 ) {
			healthColor = colorWhite;
		} else if ( health > 25 ) {
			healthColor = colorYellow;
		} else {
			healthColor = colorRed;
		}
		armorColor = armor > 0 ? armorBlue : colorWhite;

		// triangle at the marker point, numbers above it, name on top
		trap_R_SetColor( healthColor );
		trap_R_DrawStretchPic( px, py, size, size, 0, 0, 1, 1, cgs.media.rwaMarkerTriShader );
		trap_R_SetColor( NULL );

		Com_sprintf( text, sizeof( text ), "%i", health );
		CG_DrawString( x - 3, y - tri - numH - 1, text, healthColor, numH * 0.75f, numH, 0, DS_SHADOW | DS_RIGHT );
		Com_sprintf( text, sizeof( text ), "%i", armor );
		CG_DrawString( x + 3, y - tri - numH - 1, text, armorColor, numH * 0.75f, numH, 0, DS_SHADOW );
		CG_DrawString( x, y - tri - numH - nameH - 3, ci->name, colorWhite, nameH * 0.75f, nameH, 0, DS_SHADOW | DS_CENTER );
	}

	CG_DrawDeadTeamMarkers( team );
}


/*
=====================
CG_DrawUpperRight

=====================
*/
static void CG_DrawUpperRight(stereoFrame_t stereoFrame)
{
	float	y;

	y = cgs.screenYmin;

	if ( cgs.gametype >= GT_TEAM && cg_drawTeamOverlay.integer == 1 ) {
		// RWA: RWA team overlay call
		y = CG_DrawTeamOverlay( y, qtrue );
	} 
	if ( cg_drawSnapshot.integer ) {
		y = CG_DrawSnapshot( y );
	}
	if (cg_drawFPS.integer && (stereoFrame == STEREO_CENTER || stereoFrame == STEREO_RIGHT)) {
		y = CG_DrawFPS( y );
	}
	if ( cg_drawTimer.integer ) {
		y = CG_DrawTimer( y );
	}
}


/*
===========================================================================================

  LOWER RIGHT CORNER

===========================================================================================
*/

/*
=================
CG_DrawScores

Draw the small two score display
=================
*/
static float CG_DrawScores( float y ) {
	const char	*s;
	int			s1, s2, score;
	int			x, x0, w;
	int			v;
	vec4_t		color;
	float		y1;
	gitem_t		*item;

	s1 = cgs.scores1;
	s2 = cgs.scores2;

	y -=  BIGCHAR_HEIGHT + 8 - 4;

	y1 = y;

	// draw from the right side to left
	if ( cgs.gametype >= GT_TEAM ) {
		x0 = cgs.screenXmax + 1;
		color[0] = 0.0f;
		color[1] = 0.1f;
		color[2] = 1.0f;
		color[3] = 0.33f;
		// second score
		s = va( "%2i", s2 );
		w = CG_DrawStrlen( s ) * BIGCHAR_WIDTH + 8;
		x = x0 - w;
		CG_FillRect( x, y-4,  w, BIGCHAR_HEIGHT+8, color );
		if ( cg.snap->ps.persistant[PERS_TEAM] == TEAM_BLUE ) {
			CG_DrawRect( x, y-4, w, BIGCHAR_HEIGHT+8, 1, colorWhite );	// RWA: flat frame on your box (TODO 25)
		}
		CG_DrawPropString( x0-4, y, s, colorWhite, BIGCHAR_HEIGHT, DS_SHADOW | DS_RIGHT );	// RWA: menu font (TODO 25)

		if ( cgs.gametype == GT_CTF ) {
			// Display flag status
			item = BG_FindItemForPowerup( PW_BLUEFLAG );

			if (item) {
				y1 = y - BIGCHAR_HEIGHT - 8;
				if( cgs.blueflag >= 0 && cgs.blueflag <= 2 ) {
					CG_DrawPic( x, y1-4, w, BIGCHAR_HEIGHT+8, cgs.media.blueFlagShader[cgs.blueflag] );
				}
			}
		}
		color[0] = 1.0f;
		color[1] = 0.0f;
		color[2] = 0.0f;
		color[3] = 0.33f;
		// first score
		x0 = x;
		s = va( "%2i", s1 );
		w = CG_DrawStrlen( s ) * BIGCHAR_WIDTH + 8;
		x -= w;
		CG_FillRect( x, y-4,  w, BIGCHAR_HEIGHT+8, color );
		if ( cg.snap->ps.persistant[PERS_TEAM] == TEAM_RED ) {
			CG_DrawRect( x, y-4, w, BIGCHAR_HEIGHT+8, 1, colorWhite );	// RWA: flat frame on your box (TODO 25)
		}

		CG_DrawPropString( x0-4, y, s, colorWhite, BIGCHAR_HEIGHT, DS_SHADOW | DS_RIGHT );	// RWA: menu font (TODO 25)

		if ( cgs.gametype == GT_CTF ) {
			// Display flag status
			item = BG_FindItemForPowerup( PW_REDFLAG );

			if (item) {
				y1 = y - BIGCHAR_HEIGHT - 8;
				if( cgs.redflag >= 0 && cgs.redflag <= 2 ) {
					CG_DrawPic( x, y1-4, w, BIGCHAR_HEIGHT+8, cgs.media.redFlagShader[cgs.redflag] );
				}
			}
		}

#ifdef MISSIONPACK
		if ( cgs.gametype == GT_1FCTF ) {
			// Display flag status
			item = BG_FindItemForPowerup( PW_NEUTRALFLAG );

			if (item) {
				y1 = y - BIGCHAR_HEIGHT - 8;
				if( cgs.flagStatus >= 0 && cgs.flagStatus <= 3 ) {
					CG_DrawPic( x, y1-4, w, BIGCHAR_HEIGHT+8, cgs.media.flagShader[cgs.flagStatus] );
				}
			}
		}
#endif
		// RWA: show living player counts above the score boxes in team round modes
		if ( cgs.roundState != ROUND_NONE && !cg.warmup ) {
			const char *aliveStr = va( "R: %i | B: %i", cgs.roundAliveRed, cgs.roundAliveBlue );
			y1 = y - SMALLCHAR_HEIGHT - 8;
			CG_DrawString( cgs.screenXmax - 4, y1, aliveStr, colorWhite, SMALLCHAR_WIDTH, SMALLCHAR_HEIGHT, 0, DS_SHADOW | DS_RIGHT | DS_PROPORTIONAL );
		}

		if ( cgs.roundState != ROUND_NONE ) {	// RWA: round-based modes show roundlimit
			v = cgs.roundlimit;
		} else if ( cgs.gametype >= GT_CTF ) {
			v = cgs.capturelimit;
		} else {
			v = cgs.fraglimit;
		}
		if ( v ) {
			s = va( "%2i", v );
			CG_DrawPropString( x-4, y, s, colorWhite, BIGCHAR_HEIGHT, DS_SHADOW | DS_RIGHT );	// RWA: menu font (TODO 25)
		}

	} else {
		qboolean	spectator;

		x = cgs.screenXmax + 1;

		score = cg.snap->ps.persistant[PERS_SCORE];
		spectator = ( cg.snap->ps.persistant[PERS_TEAM] == TEAM_SPECTATOR );

		// always show your score in the second box if not in first place
		if ( s1 != score ) {
			s2 = score;
		}
		if ( s2 != SCORE_NOT_PRESENT ) {
			x0 = x;
			s = va( "%2i", s2 );
			w = CG_DrawStrlen( s ) * BIGCHAR_WIDTH + 8;
			x -= w;
			if ( !spectator && score == s2 && score != s1 ) {
				color[0] = 1.0f;
				color[1] = 0.0f;
				color[2] = 0.0f;
				color[3] = 0.33f;
				CG_FillRect( x, y-4,  w, BIGCHAR_HEIGHT+8, color );
				CG_DrawRect( x, y-4, w, BIGCHAR_HEIGHT+8, 1, colorWhite );	// RWA: flat frame on your box (TODO 25)
			} else {
				color[0] = 0.5f;
				color[1] = 0.5f;
				color[2] = 0.5f;
				color[3] = 0.33f;
				CG_FillRect( x, y-4,  w, BIGCHAR_HEIGHT+8, color );
			}	
			CG_DrawPropString( x0-4, y, s, colorWhite, BIGCHAR_HEIGHT, DS_SHADOW | DS_RIGHT );	// RWA: menu font (TODO 25)
		}

		// first place
		if ( s1 != SCORE_NOT_PRESENT ) {
			x0 = x;
			s = va( "%2i", s1 );
			w = CG_DrawStrlen( s ) * BIGCHAR_WIDTH + 8;
			x -= w;
			if ( !spectator && score == s1 ) {
				color[0] = 0.0f;
				color[1] = 0.1f;
				color[2] = 1.0f;
				color[3] = 0.33f;
				CG_FillRect( x, y-4,  w, BIGCHAR_HEIGHT+8, color );
				CG_DrawRect( x, y-4, w, BIGCHAR_HEIGHT+8, 1, colorWhite );	// RWA: flat frame on your box (TODO 25)
			} else {
				color[0] = 0.5f;
				color[1] = 0.5f;
				color[2] = 0.5f;
				color[3] = 0.33f;
				CG_FillRect( x, y-4,  w, BIGCHAR_HEIGHT+8, color );
			}
			CG_DrawPropString( x0-4, y, s, colorWhite, BIGCHAR_HEIGHT, DS_SHADOW | DS_RIGHT );	// RWA: menu font (TODO 25)
		}

		if ( cgs.fraglimit ) {
			s = va( "%2i", cgs.fraglimit );
			CG_DrawPropString( x-4, y, s, colorWhite, BIGCHAR_HEIGHT, DS_SHADOW | DS_RIGHT );	// RWA: menu font (TODO 25)
		}
	}

	return y1 - 8;
}


/*
================
CG_DrawPowerups
================
*/
static float CG_DrawPowerups( float y ) {
	int		sorted[MAX_POWERUPS];
	int		sortedTime[MAX_POWERUPS];
	int		i, j, k;
	int		active;
	playerState_t	*ps;
	int		t;
	gitem_t	*item;
	int		x;
	int		color;
	float	size;
	float	f;
	static const float colors[2][4] = { 
		{ 0.2f, 1.0f, 0.2f, 1.0f },
		{ 1.0f, 0.2f, 0.2f, 1.0f } 
	};

	ps = &cg.snap->ps;

	if ( ps->stats[STAT_HEALTH] <= 0 ) {
		return y;
	}

	// sort the list by time remaining
	active = 0;
	for ( i = 0 ; i < MAX_POWERUPS ; i++ ) {
		if ( !ps->powerups[ i ] ) {
			continue;
		}
#ifdef MISSIONPACK
		// RWA: persistent TA runes (Scout/Guard/Doubler/AmmoRegen) and the
		// RWA: invulnerability holdable have no end time: the server sets
		// RWA: ps->powerups[i] = level.time every frame (g_active.c), so their
		// RWA: remaining time is ~0 and they flickered here with a "0" timer.
		// RWA: The carried rune is drawn by CG_DrawPersistantPowerup instead.
		if ( i == PW_SCOUT || i == PW_GUARD || i == PW_DOUBLER ||
			i == PW_AMMOREGEN || i == PW_INVULNERABILITY || i == PW_FROZEN ) {	// RWA
			continue;
		}
#endif
		t = ps->powerups[ i ] - cg.time;
		// ZOID--don't draw if the power up has unlimited time (999 seconds)
		// This is true of the CTF flags
		if ( t < 0 || t > 999000) {
			continue;
		}

		// insert into the list
		for ( j = 0 ; j < active ; j++ ) {
			if ( sortedTime[j] >= t ) {
				for ( k = active - 1 ; k >= j ; k-- ) {
					sorted[k+1] = sorted[k];
					sortedTime[k+1] = sortedTime[k];
				}
				break;
			}
		}
		sorted[j] = i;
		sortedTime[j] = t;
		active++;
	}

	// draw the icons and timers
	x = cgs.screenXmax + 1 - ICON_SIZE - CHAR_WIDTH * 2;
	for ( i = 0 ; i < active ; i++ ) {
		item = BG_FindItemForPowerup( sorted[i] );

		if ( item ) {

			color = 1;

			y -= ICON_SIZE;

			// RWA: timer in the menu font (TODO 25), was CG_DrawField
			CG_DrawPropString( x + CHAR_WIDTH * 2 - 4, y + ( ICON_SIZE - HUD_NUMBER_HEIGHT * 0.75f ) / 2, va( "%i", sortedTime[ i ] / 1000 ), colors[color], HUD_NUMBER_HEIGHT * 0.75f, DS_SHADOW | DS_RIGHT );

			t = ps->powerups[ sorted[i] ];
			if ( t - cg.time >= POWERUP_BLINKS * POWERUP_BLINK_TIME ) {
				trap_R_SetColor( NULL );
			} else {
				vec4_t	modulate;

				f = (float)( t - cg.time ) / POWERUP_BLINK_TIME;
				f -= (int)f;
				modulate[0] = modulate[1] = modulate[2] = modulate[3] = f;
				trap_R_SetColor( modulate );
			}

			if ( cg.powerupActive == sorted[i] && 
				cg.time - cg.powerupTime < PULSE_TIME ) {
				f = 1.0 - ( (float)( cg.time - cg.powerupTime ) / PULSE_TIME );
				size = ICON_SIZE * ( 1.0 + ( PULSE_SCALE - 1.0 ) * f );
			} else {
				size = ICON_SIZE;
			}

			CG_DrawPic( cgs.screenXmax + 1 - size, y + ICON_SIZE / 2 - size / 2, 
				size, size, trap_R_RegisterShader( item->icon ) );
		} // if ( item )
	}
	trap_R_SetColor( NULL );

	return y;
}


/*
=====================
CG_DrawLowerRight

=====================
*/
/*
=================
CG_DrawHudScore

RWA: cg_drawHudscore 1: our own mini scoreboard above the score boxes at
the lower right (idea from the Code3Arena tutorial, own code): place,
short name and score of up to HUDSCORE_ROWS players in scoreboard order,
your row framed and always shown, team-color bar in team games, menu font.
The scores are asked for every 3 s while it is on.
=================
*/
#define HUDSCORE_ROWS	6	// RWA
#define HUDSCORE_ROW	11	// RWA: same row height as the team overlay
static float CG_DrawHudScore( float y ) {	// RWA
	int				rows[ HUDSCORE_ROWS ];
	int				ranks[ HUDSCORE_ROWS ];
	int				numRows, i, rank, me, myIndex;
	float			x, w, h, rowY, nameW, tw;
	const score_t	*sc;
	clientInfo_t	*ci;
	vec4_t			color;

	if ( !cg_drawHudscore.integer || cg.snap->ps.pm_type == PM_INTERMISSION ) {
		return y;
	}
	if ( !cg.demoPlayback && cg.scoresRequestTime + 3000 < cg.time ) {
		cg.scoresRequestTime = cg.time;
		trap_SendClientCommand( "score" );
	}

	me = cg.snap->ps.clientNum;
	myIndex = -1;
	numRows = 0;
	rank = 0;
	for ( i = 0; i < cg.numScores; i++ ) {
		sc = &cg.scores[i];
		if ( sc->client < 0 || sc->client >= MAX_CLIENTS ) {
			continue;
		}
		ci = &cgs.clientinfo[ sc->client ];
		if ( !ci->infoValid || ci->team == TEAM_SPECTATOR || sc->ping == -1 ) {
			continue;	// no spectators or connecting players
		}
		rank++;
		if ( sc->client == me ) {
			myIndex = i;
		}
		if ( numRows < HUDSCORE_ROWS ) {
			rows[ numRows ] = i;
			ranks[ numRows ] = rank;
			numRows++;
		} else if ( sc->client == me ) {
			rows[ HUDSCORE_ROWS - 1 ] = i;	// your row replaces the last one
			ranks[ HUDSCORE_ROWS - 1 ] = rank;
		}
	}
	if ( !numRows ) {
		return y;
	}

	nameW = CG_PropStringWidth( "WWWWW", OVERLAY_FONT );
	tw = CG_PropStringWidth( "00.", OVERLAY_FONT );
	w = 3 + tw + 3 + nameW + 4 + CG_PropStringWidth( "-000", OVERLAY_FONT ) + 3;
	h = numRows * HUDSCORE_ROW;
	x = cgs.screenXmax + 1 - w;
	y -= h + 2;

	for ( i = 0; i < numRows; i++ ) {
		sc = &cg.scores[ rows[i] ];
		ci = &cgs.clientinfo[ sc->client ];
		rowY = y + i * HUDSCORE_ROW;

		if ( cgs.gametype >= GT_TEAM && ( ci->team == TEAM_RED || ci->team == TEAM_BLUE ) ) {
			CG_DrawTeamBackground( x, rowY, w, HUDSCORE_ROW, 0.33f, ci->team );
		} else {
			color[0] = color[1] = color[2] = 0.0f;
			color[3] = 0.33f;
			CG_FillRect( x, rowY, w, HUDSCORE_ROW, color );
		}
		if ( rows[i] == myIndex ) {
			color[0] = color[1] = color[2] = 1.0f;
			color[3] = 0.6f;
			CG_DrawRect( x, rowY, w, HUDSCORE_ROW, 1, color );
		}

		color[0] = color[1] = color[2] = color[3] = 1.0f;
		CG_DrawPropString( x + 3 + tw, rowY + 1.5f, va( "%i.", ranks[i] ), color, OVERLAY_FONT, DS_SHADOW | DS_RIGHT );
		CG_DrawPropString( x + 3 + tw + 3, rowY + 1.5f, ci->shortName, color, OVERLAY_FONT, DS_SHADOW );
		CG_DrawPropString( x + w - 3, rowY + 1.5f, va( "%i", sc->score ), color, OVERLAY_FONT, DS_SHADOW | DS_RIGHT );
	}
	return y - 2;
}


static void CG_DrawLowerRight( void ) {
	float	y;

	y = cgs.screenYmax + 1 - STATUSBAR_HEIGHT;

	if ( cgs.gametype >= GT_TEAM && cg_drawTeamOverlay.integer == 2 ) {
		// RWA: RWA team overlay call
		y = CG_DrawTeamOverlay( y, qfalse );
	} 

	y = CG_DrawScores( y );
	y = CG_DrawHudScore( y );	// RWA: cg_drawHudscore
	y = CG_DrawPowerups( y );
}


/*
===================
CG_DrawPickupItem
===================
*/
static int CG_DrawPickupItem( int y ) {
	int		value;
	float	*fadeColor;
	const char *text;

	if ( cg.snap->ps.stats[STAT_HEALTH] <= 0 ) {
		return y;
	}

	y -= PICKUP_ICON_SIZE;

	value = cg.itemPickup;
	if ( value ) {
		fadeColor = CG_FadeColorTime( cg.itemPickupTime, 3000, 250 );
		if ( fadeColor ) {
			CG_RegisterItemVisuals( value );
			trap_R_SetColor( fadeColor );
			CG_DrawPic( cgs.screenXmin + 8, y, PICKUP_ICON_SIZE, PICKUP_ICON_SIZE, cg_items[ value ].icon );
			if ( cg.itemPickupCount > 1 ) {
				text = va( "%s x%i", bg_itemlist[ value ].pickup_name, cg.itemPickupCount );
			} else {
				text = bg_itemlist[ value ].pickup_name;
			}

			CG_DrawString( cgs.screenXmin + PICKUP_ICON_SIZE + 16, y + (PICKUP_ICON_SIZE/2 - PICKUP_TEXT_SIZE/2), 
				text, fadeColor, PICKUP_TEXT_SIZE, PICKUP_TEXT_SIZE, 0, DS_SHADOW | DS_PROPORTIONAL );
			
			trap_R_SetColor( NULL );
		} else {
			cg.itemPickupCount = 0;
		}
	}
	
	return y;
}


/*
=================
CG_DrawChatBox

RWA: a chat box (TODO 28), stock CG_DrawTeamInfo made general so team chat
and everyone's chat each get one. Lines from x = screenXmin; upper = from
y down, else from y up. Returns the far edge.
=================
*/
static float CG_DrawChatBox( char msgs[][TEAMCHAT_WIDTH*3+1], int *msgTimes, int *pos, int *lastPos,
	int height, int time, float y, qboolean upper ) {	// RWA: no teamColor; chat has no background bar
	int h;
	int i;
	vec4_t		hcolor;
	int		chatHeight;
	float	x, top;

	x = cgs.screenXmin;

	if (height < TEAMCHAT_HEIGHT)
		chatHeight = height;
	else
		chatHeight = TEAMCHAT_HEIGHT;
	if (chatHeight <= 0 || time <= 0)
		return y; // disabled

	if (*lastPos != *pos) {
		if (cg.time - msgTimes[*lastPos % chatHeight] > time) {
			(*lastPos)++;
		}
	}
	if (*lastPos == *pos) {
		return y;
	}

	h = (*pos - *lastPos) * TINYCHAR_HEIGHT;

	top = upper ? y : y - h;

	// RWA: plain Q3 chat text with a shadow; no background bar behind any chat
	hcolor[0] = hcolor[1] = hcolor[2] = 1.0f;
	hcolor[3] = 1.0f;

	for ( i = *pos - 1; i >= *lastPos; i-- ) {
		CG_DrawString( x + TINYCHAR_WIDTH, top + h - (*pos - i)*TINYCHAR_HEIGHT, 
			msgs[i % chatHeight], hcolor, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 0, DS_PROPORTIONAL | DS_SHADOW );
	}

	return upper ? y + h : y - h;
}


/*
=================
CG_DrawChat

RWA: HUD chat (TODO 28). Team chat sits on the bottom-left stack; everyone's
chat goes on top of it (cg_chatPosition 0) or at the top left under the
engine notify lines (1). At intermission both go at the top left.
=================
*/
#define CHAT_TOP_Y	( cgs.screenYmin + 70 )
static float CG_DrawChat2( float y, qboolean intermission ) {
	float top = CHAT_TOP_Y;

	if ( intermission ) {
		top = CG_DrawChatBox( cgs.chatMsgs, cgs.chatMsgTimes, &cgs.chatPos, &cgs.chatLastPos,
			cg_chatHeight.integer, cg_chatTime.integer, top, qtrue );	// RWA
		CG_DrawChatBox( cgs.teamChatMsgs, cgs.teamChatMsgTimes, &cgs.teamChatPos, &cgs.teamLastChatPos,
			cg_teamChatHeight.integer, cg_teamChatTime.integer, top, qtrue );	// RWA
		return y;
	}
	y = CG_DrawChatBox( cgs.teamChatMsgs, cgs.teamChatMsgTimes, &cgs.teamChatPos, &cgs.teamLastChatPos,
		cg_teamChatHeight.integer, cg_teamChatTime.integer, y, qfalse );	// RWA
	if ( cg_chatPosition.integer == 1 ) {
		CG_DrawChatBox( cgs.chatMsgs, cgs.chatMsgTimes, &cgs.chatPos, &cgs.chatLastPos,
			cg_chatHeight.integer, cg_chatTime.integer, top, qtrue );	// RWA
	} else {
		y = CG_DrawChatBox( cgs.chatMsgs, cgs.chatMsgTimes, &cgs.chatPos, &cgs.chatLastPos,
			cg_chatHeight.integer, cg_chatTime.integer, y, qfalse );	// RWA
	}
	return y;
}

void CG_DrawChat( qboolean intermission ) {
	CG_DrawChat2( 0, intermission );
}


/*
=====================
CG_DrawLowerLeft

RWA: from the bottom up: speed (cg_drawSpeed 2), pickup notice, chat.
=====================
*/
static void CG_DrawLowerLeft( void ) {
	float	y;

	y = cgs.screenYmax + 1 - STATUSBAR_HEIGHT;

	if ( cg_drawSpeed.integer == 2 ) {
		y = CG_DrawSpeedMeter( y );
	}

	y = CG_DrawPickupItem( y );

	CG_DrawChat2( y - 4, qfalse );
}


/*
===================
CG_DrawHoldableItem
===================
*/
static void CG_DrawHoldableItem( void ) { 
	int		value;

	value = cg.snap->ps.stats[STAT_HOLDABLE_ITEM];
	if ( value ) {
		CG_RegisterItemVisuals( value );
		CG_DrawPic( cgs.screenXmax + 1 - ICON_SIZE, (SCREEN_HEIGHT-ICON_SIZE)/2, ICON_SIZE, ICON_SIZE, cg_items[ value ].icon );
	}
}

#ifdef MISSIONPACK
/*
===================
CG_DrawPersistantPowerup

RWA: was dead (#if 0); the TA HUD drew these runes via hud.menu.
Used by the stock HUD path so Guard/Scout/Doubler/AmmoRegen still show.
===================
*/
static void CG_DrawPersistantPowerup( void ) { 
	int		value;

	value = cg.snap->ps.stats[STAT_PERSISTANT_POWERUP];
	if ( value ) {
		CG_RegisterItemVisuals( value );
		// RWA: holdable item icon at the right screen edge (widescreen)
		CG_DrawPic( cgs.screenXmax + 1 - ICON_SIZE, (SCREEN_HEIGHT-ICON_SIZE)/2 - ICON_SIZE, ICON_SIZE, ICON_SIZE, cg_items[ value ].icon );
	}
}
#endif // MISSIONPACK


/*
===================
CG_DrawReward
===================
*/
static void CG_DrawReward( void ) { 
	float	*color;
	int		i;	// RWA: count went with the row of icons
	int		shown;	// RWA: medals side by side (cg_drawRewardsRowSize)
	float	x, y;
	char	buf[32];

	if ( !cg_drawRewards.integer ) {
		return;
	}

	color = CG_FadeColor( cg.rewardTime, REWARD_TIME );
	if ( !color ) {
		if (cg.rewardStack > 0) {
			for(i = 0; i < cg.rewardStack; i++) {
				cg.rewardSound[i] = cg.rewardSound[i+1];
				cg.rewardShader[i] = cg.rewardShader[i+1];
				cg.rewardCount[i] = cg.rewardCount[i+1];
			}
			cg.rewardTime = cg.time;
			cg.rewardStack--;
			color = CG_FadeColor( cg.rewardTime, REWARD_TIME );
			trap_S_StartLocalSound(cg.rewardSound[0], CHAN_ANNOUNCER);
		} else {
			return;
		}
	}

	trap_R_SetColor( color );

	/*
	count = cg.rewardCount[0]/10;				// number of big rewards to draw

	if (count) {
		y = 4;
		x = 320 - count * ICON_SIZE;
		for ( i = 0 ; i < count ; i++ ) {
			CG_DrawPic( x, y, (ICON_SIZE*2)-4, (ICON_SIZE*2)-4, cg.rewardShader[0] );
			x += (ICON_SIZE*2);
		}
	}

	count = cg.rewardCount[0] - count*10;		// number of small rewards to draw
	*/

	// RWA: QL style: medals at the top middle with the count under each
	// (was a row of one icon per award below 10). cg_drawRewardsRowSize
	// (1-9) shows that many from the queue side by side. Lower while
	// following so the medal stays clear of the "following" label.
	shown = cg_drawRewardsRowSize.integer;
	if ( shown < 1 ) {
		shown = 1;
	} else if ( shown > 9 ) {
		shown = 9;
	}
	if ( shown > cg.rewardStack + 1 ) {
		shown = cg.rewardStack + 1;
	}
	y = cgs.screenYmin + ( ( cg.snap->ps.pm_flags & PMF_FOLLOW ) ? 92 : 56 );
	for ( i = 0; i < shown; i++ ) {
		x = 320 - shown * ICON_SIZE / 2 + i * ICON_SIZE;
		trap_R_SetColor( color );
		CG_DrawPic( x + 2, y, ICON_SIZE-4, ICON_SIZE-4, cg.rewardShader[i] );
		Com_sprintf( buf, sizeof( buf ), "%d", cg.rewardCount[i] );
		CG_DrawString( x + ICON_SIZE / 2, y + ICON_SIZE, buf, color, SMALLCHAR_WIDTH, SMALLCHAR_HEIGHT, 0, DS_SHADOW | DS_CENTER );
	}
	trap_R_SetColor( NULL );
}


/*
===============================================================================

LAGOMETER

===============================================================================
*/

#define	LAG_SAMPLES		128


typedef struct {
	int		frameSamples[LAG_SAMPLES];
	int		frameCount;
	int		snapshotFlags[LAG_SAMPLES];
	int		snapshotSamples[LAG_SAMPLES];
	int		snapshotCount;
} lagometer_t;

lagometer_t		lagometer;

/*
==============
CG_AddLagometerFrameInfo

Adds the current interpolate / extrapolate bar for this frame
==============
*/
void CG_AddLagometerFrameInfo( void ) {
	int			offset;

	offset = cg.time - cg.latestSnapshotTime;
	lagometer.frameSamples[ lagometer.frameCount & ( LAG_SAMPLES - 1) ] = offset;
	lagometer.frameCount++;
}


/*
==============
CG_AddLagometerSnapshotInfo

Each time a snapshot is received, log its ping time and
the number of snapshots that were dropped before it.

Pass NULL for a dropped packet.
==============
*/
void CG_AddLagometerSnapshotInfo( snapshot_t *snap ) {
	// dropped packet
	if ( !snap ) {
		lagometer.snapshotSamples[ lagometer.snapshotCount & ( LAG_SAMPLES - 1) ] = -1;
		lagometer.snapshotCount++;
		return;
	}

	// add this snapshot's info
	lagometer.snapshotSamples[ lagometer.snapshotCount & ( LAG_SAMPLES - 1) ] = snap->ping;
	lagometer.snapshotFlags[ lagometer.snapshotCount & ( LAG_SAMPLES - 1) ] = snap->snapFlags;
	lagometer.snapshotCount++;
}


/*
==============
CG_DrawDisconnect

Should we draw something differnet for long lag vs no packets?
==============
*/
static void CG_DrawDisconnect( void ) {
	float		x, y;
	int			cmdNum;
	usercmd_t	cmd;
	const char	*s;

	// draw the phone jack if we are completely past our buffers
	cmdNum = trap_GetCurrentCmdNumber() - CMD_BACKUP + 1;
	trap_GetUserCmd( cmdNum, &cmd );
	if ( cmd.serverTime <= cg.snap->ps.commandTime
		|| cmd.serverTime > cg.time ) {	// special check for map_restart // bk 0102165 - FIXME
		return;
	}

	// also add text in center of screen
	s = "Connection Interrupted";
	CG_DrawString( 320, cgs.screenYmin + 100, s, colorWhite, BIGCHAR_WIDTH, BIGCHAR_HEIGHT, 0, DS_SHADOW | DS_PROPORTIONAL | DS_CENTER );

	// blink the icon
	if ( ( cg.time >> 9 ) & 1 ) {
		return;
	}

	x = cgs.screenXmax + 1 - 48;
	y = cgs.screenYmax + 1 - 48;

	CG_DrawPic( x, y, 48, 48, trap_R_RegisterShader( "gfx/2d/net.png" ) );
}


#define	MAX_LAGOMETER_PING	900
#define	MAX_LAGOMETER_RANGE	300

/*
==============
CG_DrawLagometer
==============
*/
static void CG_DrawLagometer( void ) {
	int		a, x, y, i;
	float	v;
	float	ax, ay, aw, ah, mid, range;
	int		color;
	float	vscale;

	if ( !cg_lagometer.integer || cgs.localServer ) {
		CG_DrawDisconnect();
		return;
	}

	//
	// draw the graph
	//
	x = cgs.screenXmax + 1 - 48;
	y = cgs.screenYmax + 1 - 48;

	trap_R_SetColor( NULL );
	CG_DrawPic( x, y, 48, 48, cgs.media.lagometerShader );

	ax = x;
	ay = y;
	aw = 48;
	ah = 48;
	CG_AdjustFrom640( &ax, &ay, &aw, &ah );

	color = -1;
	range = ah / 3;
	mid = ay + range;

	vscale = range / MAX_LAGOMETER_RANGE;

	// draw the frame interpoalte / extrapolate graph
	for ( a = 0 ; a < aw ; a++ ) {
		i = ( lagometer.frameCount - 1 - a ) & (LAG_SAMPLES - 1);
		v = lagometer.frameSamples[i];
		v *= vscale;
		if ( v > 0 ) {
			if ( color != 1 ) {
				color = 1;
				trap_R_SetColor( g_color_table[ColorIndex(COLOR_YELLOW)] );
			}
			if ( v > range ) {
				v = range;
			}
			trap_R_DrawStretchPic ( ax + aw - a, mid - v, 1, v, 0, 0, 0, 0, cgs.media.whiteShader );
		} else if ( v < 0 ) {
			if ( color != 2 ) {
				color = 2;
				trap_R_SetColor( g_color_table[ColorIndex(COLOR_BLUE)] );
			}
			v = -v;
			if ( v > range ) {
				v = range;
			}
			trap_R_DrawStretchPic( ax + aw - a, mid, 1, v, 0, 0, 0, 0, cgs.media.whiteShader );
		}
	}

	// draw the snapshot latency / drop graph
	range = ah / 2;
	vscale = range / MAX_LAGOMETER_PING;

	for ( a = 0 ; a < aw ; a++ ) {
		i = ( lagometer.snapshotCount - 1 - a ) & (LAG_SAMPLES - 1);
		v = lagometer.snapshotSamples[i];
		if ( v > 0 ) {
			if ( lagometer.snapshotFlags[i] & SNAPFLAG_RATE_DELAYED ) {
				if ( color != 5 ) {
					color = 5;	// YELLOW for rate delay
					trap_R_SetColor( g_color_table[ColorIndex(COLOR_YELLOW)] );
				}
			} else {
				if ( color != 3 ) {
					color = 3;
					trap_R_SetColor( g_color_table[ColorIndex(COLOR_GREEN)] );
				}
			}
			v = v * vscale;
			if ( v > range ) {
				v = range;
			}
			trap_R_DrawStretchPic( ax + aw - a, ay + ah - v, 1, v, 0, 0, 0, 0, cgs.media.whiteShader );
		} else if ( v < 0 ) {
			if ( color != 4 ) {
				color = 4;		// RED for dropped snapshots
				trap_R_SetColor( g_color_table[ColorIndex(COLOR_RED)] );
			}
			trap_R_DrawStretchPic( ax + aw - a, ay + ah - range, 1, range, 0, 0, 0, 0, cgs.media.whiteShader );
		}
	}

	trap_R_SetColor( NULL );

	if ( cg_nopredict.integer ) {
		CG_DrawString( cgs.screenXmax-1, y, "snc", colorWhite, 5, 10, 0, DS_PROPORTIONAL | DS_RIGHT );
	}

	if ( !cg.demoPlayback ) {
		CG_DrawString( x+1, y, va( "%ims", cg.meanPing ), colorWhite, 5, 10, 0, DS_PROPORTIONAL );
	}

	CG_DrawDisconnect();
}



/*
===============================================================================

CENTER PRINTING

===============================================================================
*/


/*
==============
CG_CenterPrint

Called for important messages that should stay in the center of the screen
for a few moments
==============
*/
void CG_CenterPrint( const char *str, int y, int charWidth ) {
	char	*s;

	Q_strncpyz( cg.centerPrint, str, sizeof(cg.centerPrint) );

	cg.centerPrintTime = cg.time;
	cg.centerPrintY = y;
	cg.centerPrintCharWidth = charWidth;

	// count the number of lines for centering
	cg.centerPrintLines = 1;
	s = cg.centerPrint;
	while( *s ) {
		if (*s == '\n')
			cg.centerPrintLines++;
		s++;
	}
}


/*
===================
CG_DrawCenterString
===================
*/
static void CG_DrawCenterString( void ) {
	char	*start;
	int		l;
	int		y;
	float	*color;

	if ( !cg_drawCenterPrint.integer ) {
		return;	// RWA: cg_drawCenterPrint 0 hides every center print (TODO 23)
	}
	if ( !cg.centerPrintTime ) {
		return;
	}

	color = CG_FadeColor( cg.centerPrintTime, 1000 * cg_centertime.value );
	if ( !color ) {
		return;
	}

	trap_R_SetColor( color );

	start = cg.centerPrint;

	y = cg.centerPrintY - cg.centerPrintLines * BIGCHAR_HEIGHT / 2;

	while ( 1 ) {
		char linebuffer[1024];

		for ( l = 0; l < 50; l++ ) {
			if ( !start[l] || start[l] == '\n' ) {
				break;
			}
			linebuffer[l] = start[l];
		}
		linebuffer[l] = 0;

		CG_DrawString( 320, y, linebuffer, color, cg.centerPrintCharWidth, cg.centerPrintCharWidth * 1.5, 0, DS_SHADOW | DS_CENTER | DS_PROPORTIONAL );

		y += cg.centerPrintCharWidth * 1.5;
		while ( *start && ( *start != '\n' ) ) {
			start++;
		}
		if ( !*start ) {
			break;
		}
		start++;
	}

	trap_R_SetColor( NULL );
}



/*
================================================================================

CROSSHAIR

================================================================================
*/

/*
=================
CG_SetCrosshairColor
=================
*/
static void CG_SetCrosshairColor( void ) {
	static int		colorNum;
	static float	*colors[] = {
		colorBlack,
		colorRed,
		colorGreen,
		colorYellow,
		colorBlue,	
		colorCyan,
		colorMagenta,
		colorWhite,
		colorOrange,
		colorPink
	};

	colorNum = cg_crosshairColor.integer;
	if ( colorNum > 9 || colorNum < 0 || !colorNum ) { // if it's larger than 9 or less than 0, set it to white
		colorNum = 7;
	}
	colorNum = ( colorNum ) % ARRAY_LEN( colors );

	trap_R_SetColor( colors[colorNum] );
}


/*
=================
CG_DrawCrosshair
=================
*/
static void CG_DrawCrosshair( void ) {
	float		w, h;
	qhandle_t	hShader;
	float		f;
	float		x, y;
	int			ca;

	if ( !cg_drawCrosshair.integer ) {
		return;
	}

	if ( cg.snap->ps.persistant[PERS_TEAM] == TEAM_SPECTATOR) {
		return;
	}

	if ( cg.renderingThirdPerson ) {
		return;
	}

	// set color based on health
	if ( cg_crosshairHealth.integer ) {
		vec4_t		hcolor;

		CG_ColorForHealth( hcolor );
		trap_R_SetColor( hcolor );
	} else {
		CG_SetCrosshairColor();
	}

	w = h = cg_crosshairSize.value;

	// pulse the size of the crosshair when picking up items
	f = cg.time - cg.itemPickupBlendTime;
	if ( f > 0 && f < ITEM_BLOB_TIME ) {
		f /= ITEM_BLOB_TIME;
		w *= ( 1 + f );
		h *= ( 1 + f );
	}

	{
		vec4_t hitColor;
		if ( CG_CrosshairHitStyle( &w, &h, hitColor ) ) {	// RWA: QL crosshair hit style
			trap_R_SetColor( hitColor );
		}
	}

	x = cg_crosshairX.integer;
	y = cg_crosshairY.integer;

	CG_AdjustFrom640( &x, &y, &w, &h );

	ca = cg_drawCrosshair.integer;
	if ( ca < 0 ) {
		ca = 0;
	}

	hShader = cgs.media.crosshairShader[ ca % NUM_CROSSHAIRS ];

	trap_R_DrawStretchPic( x + cg.refdef.x + 0.5 * (cg.refdef.width - w) - cgs.screenXBias,
		y + cg.refdef.y + 0.5 * (cg.refdef.height - h) - cgs.screenYBias,
		w, h, 0, 0, 1, 1, hShader );
}



/*
=================
CG_ScanForCrosshairEntity
=================
*/
static void CG_ScanForCrosshairEntity( void ) {
	trace_t		trace;
	vec3_t		start, end;
	int			content;

	VectorCopy( cg.refdef.vieworg, start );
	VectorMA( start, 131072, cg.refdef.viewaxis[0], end );

	CG_Trace( &trace, start, vec3_origin, vec3_origin, end, 
		cg.snap->ps.clientNum, CONTENTS_SOLID|CONTENTS_BODY );
	if ( trace.entityNum >= MAX_CLIENTS ) {
		return;
	}

	// if the player is in fog, don't show it
	content = CG_PointContents( trace.endpos, 0 );
	if ( content & CONTENTS_FOG ) {
		return;
	}

	// if the player is invisible, don't show it
	if ( cg_entities[ trace.entityNum ].currentState.powerups & ( 1 << PW_INVIS ) ) {
		return;
	}

	// update the fade timer
	cg.crosshairClientNum = trace.entityNum;
	cg.crosshairClientTime = cg.time;
}


/*
=====================
CG_DrawCrosshairNames
=====================
*/
static void CG_DrawCrosshairNames( void ) {
	float		*color;
	const char	*name;

	if ( !cg_drawCrosshair.integer ) {
		return;
	}
	if ( !cg_drawCrosshairNames.integer ) {
		return;
	}
	if ( cg.renderingThirdPerson ) {
		return;
	}

	// scan the known entities to see if the crosshair is sighted on one
	CG_ScanForCrosshairEntity();

	// draw the name of the player being looked at
	color = CG_FadeColor( cg.crosshairClientTime, 1000 );
	if ( !color ) {
		trap_R_SetColor( NULL );
		return;
	}

	// RWA: cg_drawCrosshairNames 2 = teammates only (team games)
	if ( cg_drawCrosshairNames.integer == 2 && ( cgs.gametype < GT_TEAM
		|| cgs.clientinfo[ cg.crosshairClientNum ].team != cg.snap->ps.persistant[PERS_TEAM] ) ) {
		trap_R_SetColor( NULL );
		return;
	}

	name = cgs.clientinfo[ cg.crosshairClientNum ].name;
	color[3] *= 0.5f;
	CG_DrawString( 320, 174, name, color, BIGCHAR_WIDTH, BIGCHAR_HEIGHT, 0, DS_CENTER | DS_PROPORTIONAL );
	trap_R_SetColor( NULL );
}


//==============================================================================

/*
=================
CG_DrawSpectator
=================
*/
static void CG_DrawSpectator( void ) {
	// RWA: spectator queue position
	int i, line;

	CG_DrawString( 320, cgs.screenYmax - 40 + 1, "SPECTATOR", colorWhite, BIGCHAR_WIDTH, BIGCHAR_HEIGHT, 0, DS_SHADOW | DS_CENTER | DS_PROPORTIONAL );

	// RWA: queue (TODO 37): your place in line, from the scoreboard flags;
	// keep the scores fresh while you wait
	line = 0;
	for ( i = 0; i < cg.numScores; i++ ) {
		if ( cg.scores[i].client == cg.snap->ps.clientNum && ( cg.scores[i].sbFlags & RWA_SBF_QUEUED ) ) {
			line = ( cg.scores[i].sbFlags >> RWA_SBF_QPOS_SHIFT ) & 255;
			break;
		}
	}
	if ( !cg.demoPlayback && cg.scoresRequestTime + 5000 < cg.time ) {
		cg.scoresRequestTime = cg.time;
		trap_SendClientCommand( "score" );
	}
	if ( line > 0 ) {
		CG_DrawString( 320, cgs.screenYmax - 20 + 1, va( "in line to play: %i", line ), colorWhite, BIGCHAR_WIDTH, BIGCHAR_HEIGHT, 0, DS_SHADOW | DS_CENTER | DS_PROPORTIONAL );
	} else if ( cgs.gametype == GT_TOURNAMENT ) {
		CG_DrawString( 320, cgs.screenYmax - 20 + 1, "waiting to play", colorWhite, BIGCHAR_WIDTH, BIGCHAR_HEIGHT, 0, DS_SHADOW | DS_CENTER | DS_PROPORTIONAL );
	} else if ( cgs.gametype >= GT_TEAM ) {
		CG_DrawString( 320, cgs.screenYmax - 20 + 1, "press ESC and use the JOIN menu to play", colorWhite, BIGCHAR_WIDTH, BIGCHAR_HEIGHT, 0, DS_SHADOW | DS_CENTER | DS_PROPORTIONAL );
	}
}


/*
=================
CG_DrawVote
=================
*/
static void CG_DrawVote( void ) {
	char	*s;
	int		sec;

	if ( !cgs.voteTime ) {
		return;
	}

	// play a talk beep whenever it is modified
	if ( cgs.voteModified ) {
		cgs.voteModified = qfalse;
		trap_S_StartLocalSound( cgs.media.talkSound, CHAN_LOCAL_SOUND );
	}

	sec = ( VOTE_TIME - ( cg.time - cgs.voteTime ) ) / 1000;
	if ( sec < 0 ) {
		sec = 0;
	}
	s = va( "VOTE(%i):%s yes:%i no:%i", sec, cgs.voteString, cgs.voteYes, cgs.voteNo );
	CG_DrawString( cgs.screenXmin - 0, 58, s, colorWhite, SMALLCHAR_WIDTH, SMALLCHAR_HEIGHT, 0, DS_PROPORTIONAL ); // DS_SHADOW?
}


/*
=================
CG_DrawTeamVote
=================
*/
static void CG_DrawTeamVote(void) {
	char	*s;
	int		sec, cs_offset;

	if ( cgs.clientinfo[ cg.clientNum ].team == TEAM_RED )
		cs_offset = 0;
	else if ( cgs.clientinfo[ cg.clientNum ].team == TEAM_BLUE )
		cs_offset = 1;
	else
		return;

	if ( !cgs.teamVoteTime[cs_offset] ) {
		return;
	}

	// play a talk beep whenever it is modified
	if ( cgs.teamVoteModified[cs_offset] ) {
		cgs.teamVoteModified[cs_offset] = qfalse;
		trap_S_StartLocalSound( cgs.media.talkSound, CHAN_LOCAL_SOUND );
	}

	sec = ( VOTE_TIME - ( cg.time - cgs.teamVoteTime[cs_offset] ) ) / 1000;
	if ( sec < 0 ) {
		sec = 0;
	}
	s = va("TEAMVOTE(%i):%s yes:%i no:%i", sec, cgs.teamVoteString[cs_offset],
							cgs.teamVoteYes[cs_offset], cgs.teamVoteNo[cs_offset] );

	CG_DrawString( cgs.screenXmin - 0, 90, s, colorWhite, SMALLCHAR_WIDTH, SMALLCHAR_HEIGHT, 0, DS_PROPORTIONAL ); // DS_SHADOW?
}


static qboolean CG_DrawScoreboard( void ) {
	return CG_DrawOldScoreboard();
}


/*
=================
CG_DrawIntermission
=================
*/
static void CG_DrawIntermission( void ) {
//	int key;
	if ( cgs.gametype == GT_SINGLE_PLAYER ) {
		CG_DrawCenterString();
		return;
	}
	cg.scoreFadeTime = cg.time;
	cg.scoreBoardShowing = CG_DrawScoreboard();
	CG_UpdateIntermissionMapVote();	// RWA
}


/*
=================
CG_DrawFollow
=================
*/
static qboolean CG_DrawFollow( void ) {

	const char	*name;

	if ( !(cg.snap->ps.pm_flags & PMF_FOLLOW) ) {
		return qfalse;
	}

	CG_DrawString( 320, cgs.screenYmin + 24, "following", colorWhite, BIGCHAR_WIDTH, BIGCHAR_HEIGHT, 0, DS_CENTER | DS_SHADOW );

	name = cgs.clientinfo[ cg.snap->ps.clientNum ].name;

	CG_DrawString( 320, cgs.screenYmin + 40, name, colorWhite, GIANT_WIDTH, GIANT_HEIGHT, 0, DS_FORCE_COLOR | DS_SHADOW | DS_CENTER );

	return qtrue;
}



/*
=================
CG_DrawAmmoWarning
=================
*/
static void CG_DrawAmmoWarning( void ) {
	const char	*s;

	if ( cg_drawAmmoWarning.integer == 0 ) {
		return;
	}

	if ( !cg.lowAmmoWarning ) {
		return;
	}

	if ( cg.lowAmmoWarning == 2 ) {
		s = "OUT OF AMMO";
	} else {
		s = "LOW AMMO WARNING";
	}

	CG_DrawString( 320, 64, s, colorWhite, BIGCHAR_WIDTH, BIGCHAR_HEIGHT, 0, DS_PROPORTIONAL | DS_CENTER | DS_SHADOW );
}


#ifdef MISSIONPACK
/*
=================
CG_DrawProxWarning
=================
*/
static void CG_DrawProxWarning( void ) {
	char s [32];
	static int proxTime;
	static int proxCounter;
	static int proxTick;

	if( !(cg.snap->ps.eFlags & EF_TICKING ) ) {
		proxTime = 0;
		return;
	}

	if ( proxTime == 0 ) {
		proxTime = cg.time + 5000;
		proxCounter = 5;
		proxTick = 0;
	}

	if (cg.time > proxTime) {
		proxTick = proxCounter--;
		proxTime = cg.time + 1000;
	}

	if (proxTick != 0) {
		Com_sprintf( s, sizeof(s), "INTERNAL COMBUSTION IN: %i", proxTick );
	} else {
		Com_sprintf( s, sizeof(s), "YOU HAVE BEEN MINED" );
	}

	CG_DrawString( 320, 64 + 64 + BIGCHAR_HEIGHT, s, g_color_table[ColorIndex(COLOR_RED)], BIGCHAR_WIDTH, BIGCHAR_HEIGHT, 0, DS_SHADOW | DS_FORCE_COLOR | DS_CENTER );
}
#endif


/*
=================
CG_DrawWarmup
=================
*/
static void CG_DrawWarmup( void ) {
	int			w;
	int			i;
	clientInfo_t *ci1, *ci2;
	int			cw;
	const char	*s;

	if ( !cg.warmup ) {
		return;
	}

	// RWA: not while the scoreboard is up (Tab, or fading out): the banner
	// overlapped the board's header. The board shows the countdown itself
	// ("Starts in N" in the time slot, CG_SB_TimeString). scoreBoardShowing is
	// last frame's result, which also covers the fade-out.
	if ( cg.scoreBoardShowing ) {
		return;
	}

	if ( cg.warmup < 0 ) {
		// RWA: QL ready-up: say how many are ready and how to ready up
		if ( cg.warmupReadyNeeded > 0 ) {
			CG_DrawString( 320,24, "Waiting for players to ready up", colorWhite, BIGCHAR_WIDTH, BIGCHAR_HEIGHT, 0,
				DS_PROPORTIONAL | DS_CENTER | DS_SHADOW );
			CG_DrawString( 320, 24 + BIGCHAR_HEIGHT + 4, va( "%i of %i ready - type /ready", cg.warmupReady, cg.warmupReadyNeeded ),
				colorWhite, SMALLCHAR_WIDTH, SMALLCHAR_HEIGHT, 0, DS_PROPORTIONAL | DS_CENTER | DS_SHADOW );
			return;
		}
		CG_DrawString( 320,24, "Waiting for players", colorWhite, BIGCHAR_WIDTH, BIGCHAR_HEIGHT, 0,
			DS_PROPORTIONAL | DS_CENTER | DS_SHADOW );
		return;
	}

	if ( cgs.gametype == GT_TOURNAMENT ) {
		// find the two active players
		ci1 = NULL;
		ci2 = NULL;
		for ( i = 0 ; i < cgs.maxclients ; i++ ) {
			if ( cgs.clientinfo[i].infoValid && cgs.clientinfo[i].team == TEAM_FREE ) {
				if ( !ci1 ) {
					ci1 = &cgs.clientinfo[i];
				} else {
					ci2 = &cgs.clientinfo[i];
				}
			}
		}

		if ( ci1 && ci2 ) {
			s = va( "%s vs %s", ci1->name, ci2->name );
			w = CG_DrawStrlen( s );
			if ( w > 640 / GIANT_WIDTH ) {
				cw = 640 / w;
			} else {
				cw = GIANT_WIDTH;
			}
			CG_DrawString( 320, 20, s, colorWhite, cw, cw*1.5, 0, DS_SHADOW | DS_CENTER | DS_PROPORTIONAL );
		}
	} else {
		// RWA: mode title (or the gametype name if g_mode is empty)
		s = CG_ModeDisplayName();
		w = CG_DrawStrlen( s );
		if ( w > 640 / GIANT_WIDTH ) {
			cw = 640 / w;
		} else {
			cw = GIANT_WIDTH;
		}
		CG_DrawString( 320, 25, s, colorWhite, cw, cw*1.1f, 0, DS_PROPORTIONAL | DS_SHADOW | DS_CENTER );
	}

	if ( cg.warmupCount <= 0 )
		return;

	s = va( "Starts in: %i", cg.warmupCount );

	switch ( cg.warmupCount ) {
	case 1:
		cw = 28;
		break;
	case 2:
		cw = 24;
		break;
	case 3:
		cw = 20;
		break;
	default:
		cw = 16;
		break;
	}

	CG_DrawString( 320, 70, s, colorWhite, cw, cw * 1.5, 0, DS_CENTER | DS_SHADOW | DS_PROPORTIONAL );
}


//==================================================================================


/*
=================
CG_Draw2D
=================
*/

/*
=================
CG_DrawFreezeHUD

RWA: Draws frozen status, thaw progress bar, and autothaw countdown for a
frozen player, or a thawing progress bar for a teammate thawing someone.
=================
*/
static void CG_DrawFreezeHUD( void ) {
	playerState_t	*ps;
	int				thawPct;
	float			barX, barY, barW, barH;
	static const vec4_t	iceColor = { 0.45f, 0.85f, 1.0f, 1.0f };
	static const vec4_t	barBg = { 0.0f, 0.08f, 0.14f, 0.65f };
	static const vec4_t	barFill = { 0.35f, 0.85f, 1.0f, 0.90f };
	static const vec4_t	barBorder = { 0.70f, 0.95f, 1.0f, 0.85f };

	ps = &cg.snap->ps;
	if ( ps->persistant[PERS_TEAM] == TEAM_SPECTATOR ) {
		return;
	}
	thawPct = ps->stats[STAT_THAW];
	if ( thawPct < 0 ) {
		thawPct = 0;
	} else if ( thawPct > 100 ) {
		thawPct = 100;
	}

	barW = 160.0f;
	barH = 10.0f;
	barX = 320.0f - barW * 0.5f;

	if ( ps->powerups[PW_FROZEN] ) {
		CG_DrawString( 320, 128, "FROZEN", iceColor, BIGCHAR_WIDTH, BIGCHAR_HEIGHT, 0, DS_SHADOW | DS_CENTER | DS_PROPORTIONAL );
		if ( thawPct > 0 ) {
			CG_DrawString( 320, 152, va( "THAWING... %i%%", thawPct ), colorWhite, SMALLCHAR_WIDTH, SMALLCHAR_HEIGHT, 0, DS_SHADOW | DS_CENTER | DS_PROPORTIONAL );
			barY = 172.0f;
			CG_FillRect( barX, barY, barW, barH, barBg );
			CG_FillRect( barX + 1, barY + 1, ( barW - 2 ) * ( thawPct / 100.0f ), barH - 2, barFill );
			CG_DrawRect( barX, barY, barW, barH, 1, barBorder );
		} else {
			int rem = ps->powerups[PW_FROZEN] - cg.time;
			if ( rem > 0 && rem < 600000 ) {
				int sec = ( rem + 999 ) / 1000;
				CG_DrawString( 320, 152, va( "Waiting for teammate (auto-thaw in %is)", sec ),
					colorWhite, SMALLCHAR_WIDTH, SMALLCHAR_HEIGHT, 0, DS_SHADOW | DS_CENTER | DS_PROPORTIONAL );
			} else {
				CG_DrawString( 320, 152, "Waiting for teammate to thaw you",
					colorWhite, SMALLCHAR_WIDTH, SMALLCHAR_HEIGHT, 0, DS_SHADOW | DS_CENTER | DS_PROPORTIONAL );
			}
		}
	} else if ( thawPct > 0 ) {
		CG_DrawString( 320, 290, va( "THAWING TEAMMATE... %i%%", thawPct ), iceColor, SMALLCHAR_WIDTH, SMALLCHAR_HEIGHT, 0, DS_SHADOW | DS_CENTER | DS_PROPORTIONAL );
		barY = 308.0f;
		CG_FillRect( barX, barY, barW, barH, barBg );
		CG_FillRect( barX + 1, barY + 1, ( barW - 2 ) * ( thawPct / 100.0f ), barH - 2, barFill );
		CG_DrawRect( barX, barY, barW, barH, 1, barBorder );
	}
}

static void CG_Draw2D( stereoFrame_t stereoFrame )
{
	// if we are taking a levelshot for the menu, don't draw anything
	if ( cg.levelShot ) {
		return;
	}

	if ( cg_draw2D.integer == 0 ) {
		CG_SB_NotifyHidden( qfalse );
		// RWA: hiding the HUD does not hide the end-of-match scoreboard
		if ( cg.snap->ps.pm_type == PM_INTERMISSION && cgs.gametype != GT_SINGLE_PLAYER ) {
			CG_DrawIntermission();
			CG_DrawStatsPanel();
		}
		return;
	}

	if ( cg_vignette.integer && cgs.media.vignetteShader ) {	// RWA: under the HUD
		trap_R_DrawStretchPic( 0, 0, cgs.glconfig.vidWidth, cgs.glconfig.vidHeight, 0, 0, 1, 1, cgs.media.vignetteShader );
	}

	CG_DrawDamagePlums();	// RWA: QL damage numbers, also while following

	if ( cg.snap->ps.pm_type == PM_INTERMISSION ) {
		CG_DrawIntermission();
		CG_DrawStatsPanel();	// RWA: end-of-match stats panel (TODO 12)
		CG_DrawChat( qtrue );	// RWA: HUD chat (TODO 28)
		return;
	}

/*
	if (cg.cameraMode) {
		return;
	}
*/
	if ( cg.snap->ps.persistant[PERS_TEAM] == TEAM_SPECTATOR ) {
		if ( cg.snap->ps.pm_flags & PMF_FOLLOW ) {	// RWA: spectators following a player see that team's markers
			CG_DrawTeamMarkers();	// RWA
		}	// RWA
		CG_DrawSpectator();
		CG_DrawCrosshair();
		CG_DrawCrosshairNames();
	} else {
		// don't draw any status if dead or the scoreboard is being explicitly shown
		if ( !cg.showScores && cg.snap->ps.stats[STAT_HEALTH] > 0 ) {

			CG_DrawTeamMarkers();	// RWA: TODO 23
			CG_DrawStatusBar();
      
			CG_DrawAmmoWarning();

#ifdef MISSIONPACK
			CG_DrawProxWarning();
#endif      
			CG_DrawCrosshair();
			CG_DrawCrosshairNames();
			if ( cg_drawSpeed.integer == 1 ) {
				CG_DrawSpeedMeter( 0 );	// RWA: under the crosshair
			}
			CG_DrawWeaponSelect();

			CG_DrawHoldableItem();
#ifdef MISSIONPACK
			CG_DrawPersistantPowerup();	// RWA: MP+ runes on the stock HUD
#endif
			CG_DrawReward();
		}
    
	}

	CG_DrawVote();
	CG_DrawTeamVote();

	CG_DrawLagometer();

	CG_DrawUpperRight(stereoFrame);

	CG_DrawLowerRight();
	CG_DrawLowerLeft();
	CG_DrawStatsPanel();	// RWA: +wstats (TODO 12)
	CG_DrawFreezeHUD();		// RWA: Freeze Tag frozen / thaw HUD

	if ( !CG_DrawFollow() ) {
		CG_DrawWarmup();
	}
	// RWA: round countdown / waiting HUD overlay and 3-2-1 announcer cues
	if ( cgs.roundState != ROUND_NONE && !cg.warmup ) {
		if ( cgs.roundState == ROUND_COUNTDOWN ) {
			int sec = ( cgs.roundStateTime - cg.time + 999 ) / 1000;
			if ( sec < 1 ) {
				sec = 1;
			}
			// RWA: QL says "Round begins in" with 5 seconds left; the 4 second
			// freeze countdowns never reach 5, so they skip it
			if ( sec == 5 && cgs.roundCountSound != 5 ) {
				cgs.roundCountSound = 5;
				if ( cgs.media.roundBeginsInSound ) {
					trap_S_StartLocalSound( cgs.media.roundBeginsInSound, CHAN_ANNOUNCER );
				}
			}
			if ( sec <= 3 && sec != cgs.roundCountSound ) {
				cgs.roundCountSound = sec;
				if ( sec == 3 ) {
					trap_S_StartLocalSound( cgs.media.count3Sound, CHAN_ANNOUNCER );
				} else if ( sec == 2 ) {
					trap_S_StartLocalSound( cgs.media.count2Sound, CHAN_ANNOUNCER );
				} else if ( sec == 1 ) {
					trap_S_StartLocalSound( cgs.media.count1Sound, CHAN_ANNOUNCER );
				}
			}
			CG_DrawString( 320, 60, va( "Round %i", cgs.roundNum ), colorWhite, 16, 20, 0, DS_SHADOW | DS_CENTER | DS_PROPORTIONAL );
			CG_DrawString( 320, 86, va( "Starts in %i", sec ), colorYellow, 14, 18, 0, DS_SHADOW | DS_CENTER | DS_PROPORTIONAL );
		} else if ( cgs.roundState == ROUND_WAITING ) {
			CG_DrawString( 320, 60, "Waiting for players...", colorWhite, 12, 16, 0, DS_SHADOW | DS_CENTER | DS_PROPORTIONAL );
		}
	}

	// don't draw center string if scoreboard is up
	cg.scoreBoardShowing = CG_DrawScoreboard();
	if ( !cg.scoreBoardShowing ) {
		CG_DrawCenterString();
	}

	if ( cgs.score_catched ) {
		float x, y, w, h;
		trap_R_SetColor( NULL );
		x = cgs.cursorX - 12;
		y = cgs.cursorY - 12;
		w = 24;
		h = 24;
		CG_AdjustFrom640( &x, &y, &w, &h );
		trap_R_DrawStretchPic( x, y, w, h, 0, 0, 1, 1, cgs.media.cursor );
	}
}


static void CG_DrawTourneyScoreboard( void ) {
	CG_DrawOldTourneyScoreboard();
}


static void CG_CalculatePing( void ) {
	int count, i, v;

	cg.meanPing = 0;

	for ( i = 0, count = 0; i < LAG_SAMPLES; i++ ) {

		v = lagometer.snapshotSamples[i];
		if ( v >= 0 ) {
			cg.meanPing += v;
			count++;
		}

	}

	if ( count ) {
		cg.meanPing /= count;
	}
}


static void CG_WarmupEvents( void ) {

	int	count;

	if ( !cg.warmup )
		return;

	if ( cg.warmup < 0 ) {
		cg.warmupCount = -1;
		return;
	}

	if ( cg.warmup < cg.time ) {
		cg.warmup = 0;
		count = 0;
	} else {
		count = ( cg.warmup - cg.time + 999 ) / 1000;
	}

	if ( cg.warmupCount == -2 && cg.demoPlayback ) {
		cg.warmupCount = 0;
	}

	if ( cg.warmupCount == count ) {
		return;
	}

	cg.warmupCount = count;
	cg.timelimitWarnings = 0;

	switch ( count ) {
		case 0:
			if ( cg.warmupFightSound <= cg.time ) {
				trap_S_StartLocalSound( cgs.media.countFightSound, CHAN_ANNOUNCER );
				cg.warmupFightSound = cg.time + 750;
			}
			CG_CenterPrint( "FIGHT!", 120, GIANTCHAR_WIDTH*2 );
			break;

		case 1:
			trap_S_StartLocalSound( cgs.media.count1Sound, CHAN_ANNOUNCER );
			break;

		case 2:
			trap_S_StartLocalSound( cgs.media.count2Sound, CHAN_ANNOUNCER );
			break;

		case 3:
			trap_S_StartLocalSound( cgs.media.count3Sound, CHAN_ANNOUNCER );
			break;

		default:
			break;
	}
}



// will be called on warmup end and when client changed
void CG_WarmupEvent( void ) {

	cg.attackerTime = 0;
	cg.attackerName[0] = '\0';

	cg.itemPickupTime = 0;
	cg.itemPickupBlendTime = 0;
	cg.itemPickupCount = 0;

	cg.killerTime = 0;
	cg.killerName[0] = '\0';
	
	cg.damageTime = 0;

	cg.rewardStack = 0;
	cg.rewardTime = 0;
	
	cg.weaponSelectTime = cg.time;

	cg.lowAmmoWarning = 0;

	cg.followTime = 0;
}


// called each time client team changed
static void CG_ApplyClientChange( void )
{
	CG_WarmupEvent();
	CG_ForceModelChange();
}


/*
=====================
CG_TrackClientTeamChange
=====================
*/
void CG_TrackClientTeamChange( void ) 
{
	static int spec_client = -1;
	static int spec_team = -1;
	static int curr_team = -1;

	int		ti; // team from clientinfo 
	int		tp; // persistant team from snapshot

	if ( !cg.snap )
		return;

	tp = cg.snap->ps.persistant[ PERS_TEAM ];
	ti = cgs.clientinfo[ cg.snap->ps.clientNum ].team;

	if ( !(cg.snap->ps.pm_flags & PMF_FOLLOW) && tp != TEAM_SPECTATOR ) {
		ti = tp; // use team from persistant info
	}

	// team changed
	if ( curr_team != ti )
	{
		curr_team = ti;
		spec_client = cg.snap->ps.clientNum;
		spec_team = tp;

		if ( spec_team == TEAM_SPECTATOR )
			spec_team = curr_team;

		CG_ApplyClientChange();
		CG_ResetPlayerEntity( &cg.predictedPlayerEntity );
		return;
	}

	if ( curr_team == TEAM_SPECTATOR )
	{
		if ( spec_team != tp )
		{
			spec_team  = tp;
			spec_client = cg.snap->ps.clientNum;

			CG_ApplyClientChange();
			CG_ResetPlayerEntity( &cg.predictedPlayerEntity );
			return;
		}

		if ( cgs.gametype >= GT_TEAM ) 
		{
			spec_client = cg.snap->ps.clientNum;
			return;
		}
		// pass through to spec client checks
	}
	
	if ( spec_client != cg.snap->ps.clientNum ) 
	{
		spec_client = cg.snap->ps.clientNum;
		spec_team = tp;

		if ( spec_team == TEAM_SPECTATOR )
			spec_team = cgs.clientinfo[ cg.snap->ps.clientNum ].team;

		CG_ApplyClientChange();
		CG_ResetPlayerEntity( &cg.predictedPlayerEntity );
	}
}


/*
=====================
CG_DrawActive

Perform all drawing needed to completely fill the screen
=====================
*/
/*
=====================
CG_AutoAction

RWA: cg_autoAction (QL numbering): 1 record a demo of each match, 2 take
a screenshot of the end-of-match scoreboard, 3 both. Files are named
YYYY_MM_DD-HH_MM_SS-<map> under demos/ and screenshots/ (the engine makes
the folders). The demo starts once the match is live (CS_WARMUP 0, after
the ready-up warmup and its countdown) and stops 3 s into the intermission;
the screenshot is taken 1 s into it. If the game goes back to warmup while
the demo is still recording (for example a forfeit restart), it stops there,
and the next match records a new demo.
=====================
*/
static void CG_AutoAction( void ) {	// RWA
	qtime_t		t;
	char		map[MAX_QPATH];
	const char	*base;
	int			warmup;	// RWA: CS_WARMUP from the server (-1 waiting, >0 countdown, 0 live)

	if ( !cg_autoAction.integer || cg.demoPlayback || !cg.snap || cgs.gametype == GT_SINGLE_PLAYER ) {
		return;
	}
	// RWA: use the server's CS_WARMUP, not cg.warmup: cg.warmup is also set to
	// cg.time for the "Fight!" sound and is cleared by CG_WarmupEvents
	warmup = atoi( CG_ConfigString( CS_WARMUP ) );	// RWA

	// RWA: back in warmup while this match's demo is still recording (forfeit
	// or other restart without an intermission): stop it and reset, so the
	// next match records a new demo
	if ( warmup != 0 && cg.autoActionRecording && cg.snap->ps.pm_type != PM_INTERMISSION ) {	// RWA
		if ( !cg.autoActionStopped ) {	// RWA
			trap_SendConsoleCommand( "stoprecord\n" );	// RWA
		}	// RWA
		cg.autoActionRecording = qfalse;	// RWA
		cg.autoActionStopped = qfalse;	// RWA
		cg.autoActionShot = qfalse;	// RWA
		cg.autoActionEndTime = 0;	// RWA
		cg.autoActionName[0] = '\0';	// RWA: new name for the next match
		return;	// RWA
	}	// RWA

	if ( !cg.autoActionName[0] ) {
		trap_RealTime( &t );
		base = Q_strrchr( cgs.mapname, '/' );
		COM_StripExtension( base ? base + 1 : cgs.mapname, map, sizeof( map ) );
		Com_sprintf( cg.autoActionName, sizeof( cg.autoActionName ), "%04i_%02i_%02i-%02i_%02i_%02i-%s",
			t.tm_year + 1900, t.tm_mon + 1, t.tm_mday, t.tm_hour, t.tm_min, t.tm_sec, map );
	}

	if ( cg.snap->ps.pm_type != PM_INTERMISSION ) {
		if ( ( cg_autoAction.integer & 1 ) && !cg.autoActionRecording && warmup == 0 ) {	// RWA: was cg.warmup == 0
			trap_SendConsoleCommand( va( "record %s\n", cg.autoActionName ) );
			cg.autoActionRecording = qtrue;
		}
		return;
	}

	if ( warmup != 0 ) {	// RWA: was cg.warmup != 0
		return;
	}
	if ( !cg.autoActionEndTime ) {
		cg.autoActionEndTime = cg.time;
	}
	if ( ( cg_autoAction.integer & 2 ) && !cg.autoActionShot && cg.time - cg.autoActionEndTime > 1000 ) {
		// RWA: plain "screenshot" follows r_screenshotFormat (was screenshotJPEG)
		trap_SendConsoleCommand( va( "screenshot %s\n", cg.autoActionName ) );
		cg.autoActionShot = qtrue;
	}
	if ( cg.autoActionRecording && !cg.autoActionStopped && cg.time - cg.autoActionEndTime > 3000 ) {
		trap_SendConsoleCommand( "stoprecord\n" );	// RWA: the demo stop command is stoprecord ("stop" does nothing)
		cg.autoActionStopped = qtrue;
	}
}

void CG_DrawActive( stereoFrame_t stereoView ) {
	// optionally draw the info screen instead
	if ( !cg.snap ) {
		CG_DrawInformation();
		return;
	}

	CG_AutoAction();	// RWA: cg_autoAction
	CG_CheckOrderPending();	// RWA: nextOrder gives its order after 3 seconds

	if ( !cg.demoPlayback ) {
		CG_CalculatePing();
	}

	// optionally draw the tournement scoreboard instead
	if ( cg.snap->ps.persistant[PERS_TEAM] == TEAM_SPECTATOR &&
		( cg.snap->ps.pm_flags & PMF_SCOREBOARD ) &&
		( cg.snap->ps.pm_type != PM_INTERMISSION || cgs.gametype == GT_SINGLE_PLAYER ) ) {	// RWA: intermission uses the normal scoreboard in every mode
		CG_DrawTourneyScoreboard();
		return;
	}

	// clear around the rendered view if sized down
	CG_TileClear();

	// draw 3D view
	trap_R_RenderScene( &cg.refdef );

	// play warmup sounds and display text
	CG_WarmupEvents();

	// draw status bar and other floating elements
 	CG_Draw2D( stereoView );
}

/*
==================
RWA: QL crosshair hit styles
0 No, 1 Damage Color, 2 Color Flash, 3 Pulse, 4 Damage Pulse, 5 Color Pulse
==================
*/
static int cg_crosshairHitAt;
static int cg_crosshairHitLevel;

void CG_RecordCrosshairHit( void ) {
	int damage = cg.snap ? ( cg.snap->ps.persistant[PERS_ATTACKEE_ARMOR] & 0xFF ) : 0;

	if ( damage >= 75 ) {
		cg_crosshairHitLevel = 4;
	} else if ( damage >= 50 ) {
		cg_crosshairHitLevel = 3;
	} else if ( damage >= 25 ) {
		cg_crosshairHitLevel = 2;
	} else {
		cg_crosshairHitLevel = 1;
	}
	cg_crosshairHitAt = cg.time;
}

qboolean CG_CrosshairHitStyle( float *w, float *h, vec4_t color ) {
	int style = cg_crosshairHitStyle.integer;
	float elapsed, fraction;
	qboolean tint, grow, damageSized, custom;

	if ( style < 1 || style > 5 ) {
		return qfalse;
	}
	elapsed = (float)( cg.time - cg_crosshairHitAt );
	if ( !( elapsed > 0 ) || !( cg_crosshairHitTime.value > elapsed ) ) {
		return qfalse;
	}
	fraction = elapsed / cg_crosshairHitTime.value;
	tint = ( style == 1 || style == 2 || style == 4 || style == 5 );
	grow = ( style == 3 || style == 4 || style == 5 );
	damageSized = ( style == 4 );
	custom = ( style == 2 || style == 5 );
	if ( grow ) {
		float amount = damageSized ? (float)cg_crosshairHitLevel : 1.0f;
		float factor = amount * fraction + 1.0f;
		*w *= factor;
		*h *= factor;
	}
	if ( !tint ) {
		return qfalse;
	}
	if ( custom ) {
		color[0] = 1; color[1] = 0; color[2] = 0; color[3] = 1;	// QL default hit color is red
		return qtrue;
	}
	color[0] = 0.25f; color[1] = 0.5f; color[2] = 1; color[3] = 1;
	switch ( cg_crosshairHitLevel ) {
	case 2: color[0] = 1; color[1] = 1; color[2] = 0; break;
	case 3: color[0] = 1; color[1] = 0.5f; color[2] = 0; break;
	case 4: color[0] = 1; color[1] = 0; color[2] = 0; break;
	default: break;
	}
	return qtrue;
}
