/*
===========================================================================
Copyright (C) 2026 OrbitaLS2D / Pew Pew Productions
Copyright (C) 1999-2005 Id Software, Inc.

This file is part of ReQoning Wave Arena source code.

ReQoning Wave Arena source code is free software; you can redistribute it
and/or modify it under the terms of the GNU General Public License as
published by the Free Software Foundation; either version 2 of the License,
or (at your option) any later version.

ReQoning Wave Arena source code is distributed in the hope that it will be
useful, but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with ReQoning Wave Arena source code; if not, write to the Free Software
Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
===========================================================================
*/

// RWA: shared look and layout helpers for the RWA menus (System,
// Preferences, Player, Credits): dark see-through panels with a cyan edge,
// the page banner with its underline, section headers, and the widescreen
// layout area (the whole window up to 16:9, centred).

#include "ui_local.h"

vec4_t	rwa_panelFill	= { 0.02f, 0.06f, 0.10f, 0.72f };	// RWA
vec4_t	rwa_panelEdge	= { 0.25f, 0.70f, 0.90f, 0.85f };	// RWA
vec4_t	rwa_headerColor	= { 0.35f, 0.90f, 1.00f, 1.00f };	// RWA: same cyan as text_color_highlight
vec4_t	rwa_hintColor	= { 0.70f, 0.78f, 0.86f, 1.00f };	// RWA

/*
=================
UI_RWA_Width / UI_RWA_Left

RWA: the area menus lay out in, in 640x480 virtual units: the whole window
width (uis.screenXmin..screenXmax) but never wider than 16:9, centred.
=================
*/
float UI_RWA_Width( void ) {
	float	w;

	w = uis.screenXmax - uis.screenXmin;
	if ( w > RWA_LAYOUT_MAXW ) {
		w = RWA_LAYOUT_MAXW;
	}
	if ( w < SCREEN_WIDTH ) {
		w = SCREEN_WIDTH;
	}
	return w;
}

float UI_RWA_Left( void ) {
	return ( SCREEN_WIDTH - UI_RWA_Width() ) * 0.5f;
}

/*
=================
UI_RWA_DrawPanel

RWA: see-through dark panel with a 1-unit cyan edge.
=================
*/
void UI_RWA_DrawPanel( float x, float y, float w, float h ) {
	UI_FillRect( x, y, w, h, rwa_panelFill );
	UI_FillRect( x, y, w, 1, rwa_panelEdge );
	UI_FillRect( x, y + h - 1, w, 1, rwa_panelEdge );
	UI_FillRect( x, y, 1, h, rwa_panelEdge );
	UI_FillRect( x + w - 1, y, 1, h, rwa_panelEdge );
}

/*
=================
UI_RWA_DrawBanner

RWA: page title at the top centre with a cyan underline.
=================
*/
void UI_RWA_DrawBanner( const char *title ) {
	int		w;

	UI_DrawBannerString( SCREEN_WIDTH / 2, 12, title, UI_CENTER, color_white );
	w = 220;
	UI_FillRect( ( SCREEN_WIDTH - w ) / 2, 47, w, 2, rwa_headerColor );
}

/*
=================
UI_RWA_DrawSection

RWA: section header (small menu font, cyan) with a thin line under it.
=================
*/
void UI_RWA_DrawSection( float x, float y, float w, const char *title ) {
	UI_DrawProportionalString( x, y, title, UI_LEFT | UI_SMALLFONT, rwa_headerColor );
	UI_FillRect( x, y + RWA_SECTION_H - 3, w, 1, rwa_panelEdge );
}


/*
=================
UI_RWA_OptionCommon

RWA: the generic part of an option's widget (NULL for a section header)
=================
*/
menucommon_s *UI_RWA_OptionCommon( const rwaOption_t *o, rwaOptionWidget_t *w ) {
	switch ( o->type ) {
	case PT_RADIO:		return &w->radio.generic;
	case PT_SLIDER:		return &w->slider.generic;
	case PT_FIELD:		return &w->field.generic;
	case PT_LIST:
	case PT_CROSSHAIR:	return &w->list.generic;
	default:			return NULL;
	}
}

/*
=================
UI_RWA_OptionSetup

RWA: fill in the widget for an option at w->x, w->y (before Menu_AddItem).
PT_CROSSHAIR is left to the page (owner draw).
=================
*/
void UI_RWA_OptionSetup( const rwaOption_t *o, rwaOptionWidget_t *w, int id, void (*callback)( void *, int ), void (*statusbar)( void * ) ) {
	menucommon_s	*c;

	c = UI_RWA_OptionCommon( o, w );
	if ( !c ) {
		return;
	}
	c->name = o->label;
	c->flags = QMF_PULSEIFFOCUS|QMF_SMALLFONT;
	c->callback = callback;
	c->statusbar = statusbar;
	c->id = id;
	c->x = w->x;
	c->y = w->y;

	switch ( o->type ) {
	case PT_RADIO:
		c->type = MTYPE_RADIOBUTTON;
		break;
	case PT_LIST:
		c->type = MTYPE_SPINCONTROL;
		w->list.itemnames = o->names;
		break;
	case PT_SLIDER:
		c->type = MTYPE_SLIDER;
		w->slider.minvalue = o->min;
		w->slider.maxvalue = o->max;
		break;
	case PT_FIELD:
		c->type = MTYPE_FIELD;
		if ( !( o->flags & PF_FLOAT ) ) {
			c->flags |= QMF_NUMBERSONLY;
		}
		w->field.field.widthInChars = (int)o->scale + 1;
		w->field.field.maxchars = (int)o->scale + 1;
		break;
	}
}

/*
=================
UI_RWA_OptionValue

RWA: the control's current value as the cvar would get it (lists, radios,
sliders; used to see if a PF_APPLY option changed)
=================
*/
int UI_RWA_OptionValue( const rwaOption_t *o, rwaOptionWidget_t *w ) {
	switch ( o->type ) {
	case PT_RADIO:		return w->radio.curvalue;
	case PT_LIST:
	case PT_CROSSHAIR:	return w->list.curvalue;
	case PT_SLIDER:		return (int)w->slider.curvalue;
	default:			return 0;
	}
}

/*
=================
UI_RWA_OptionLoad

RWA: set a control from its cvar
=================
*/
void UI_RWA_OptionLoad( const rwaOption_t *o, rwaOptionWidget_t *w ) {
	float	v;
	int		n, k;

	if ( o->type == PT_SECTION ) {
		return;
	}
	v = trap_Cvar_VariableValue( o->cvar );

	switch ( o->type ) {
	case PT_RADIO:
		w->radio.curvalue = ( v != 0 );
		if ( o->flags & PF_INVERT ) {
			w->radio.curvalue = !w->radio.curvalue;
		}
		break;
	case PT_LIST:
		n = 0;
		while ( o->names[n] ) {
			n++;
		}
		if ( o->flags & PF_KEEPSIGN ) {
			v = fabs( v );
		}
		w->list.curvalue = 0;
		for ( k = 0; k < n; k++ ) {
			if ( ( o->values ? o->values[k] : k ) == (int)v ) {
				w->list.curvalue = k;
				break;
			}
		}
		break;
	case PT_SLIDER:
		w->slider.curvalue = (int)( v / o->scale + 0.5f );
		if ( w->slider.curvalue < o->min ) {
			w->slider.curvalue = o->min;
		}
		if ( w->slider.curvalue > o->max ) {
			w->slider.curvalue = o->max;
		}
		break;
	case PT_FIELD:
		trap_Cvar_VariableStringBuffer( o->cvar, w->field.field.buffer, sizeof( w->field.field.buffer ) );
		w->field.field.buffer[ w->field.field.maxchars ] = 0;
		w->field.field.cursor = strlen( w->field.field.buffer );
		break;
	case PT_CROSSHAIR:
		w->list.curvalue = (int)v % (int)o->max;
		if ( w->list.curvalue < 0 ) {
			w->list.curvalue = 0;
		}
		break;
	}
	w->loaded = UI_RWA_OptionValue( o, w );
}

/*
=================
UI_RWA_OptionStore

RWA: write a control to its cvar
=================
*/
void UI_RWA_OptionStore( const rwaOption_t *o, rwaOptionWidget_t *w ) {
	float	v;

	switch ( o->type ) {
	case PT_RADIO:
		if ( o->flags & PF_RESET ) {
			if ( w->radio.curvalue ) {
				trap_Cvar_Reset( o->cvar );
			} else {
				trap_Cvar_SetValue( o->cvar, 0 );
			}
		} else if ( o->flags & PF_INVERT ) {
			trap_Cvar_SetValue( o->cvar, !w->radio.curvalue );
		} else {
			trap_Cvar_SetValue( o->cvar, w->radio.curvalue );
		}
		break;
	case PT_LIST:
		v = o->values ? o->values[w->list.curvalue] : w->list.curvalue;
		if ( ( o->flags & PF_KEEPSIGN ) && trap_Cvar_VariableValue( o->cvar ) < 0 ) {
			v = -v;
		}
		trap_Cvar_SetValue( o->cvar, v );
		break;
	case PT_SLIDER:
		trap_Cvar_SetValue( o->cvar, (int)w->slider.curvalue * o->scale );
		break;
	case PT_FIELD:
		if ( !w->field.field.buffer[0] ) {
			// RWA: an empty field goes back to the default
			trap_Cvar_Reset( o->cvar );
		} else {
			v = atof( w->field.field.buffer );
			if ( v < o->min ) {
				v = o->min;
			}
			if ( v > o->max ) {
				v = o->max;
			}
			trap_Cvar_SetValue( o->cvar, v );
		}
		UI_RWA_OptionLoad( o, w );
		break;
	case PT_CROSSHAIR:
		trap_Cvar_SetValue( o->cvar, w->list.curvalue );
		break;
	default:
		return;
	}
	// RWA: PF_SNDRESTART options no longer restart the sound here; the System
	// page shows Accept and restarts when Accept is pressed or the page is left
}

/*
=================
UI_RWA_OptionDrawValue

RWA: a slider's value, right of the slider bar
=================
*/
void UI_RWA_OptionDrawValue( const rwaOption_t *o, rwaOptionWidget_t *w ) {
	const char	*s;

	if ( o->type != PT_SLIDER || ( w->slider.generic.flags & QMF_HIDDEN ) ) {
		return;
	}
	if ( o->scale < 1.0f ) {
		s = va( "%.2f", w->slider.curvalue * o->scale );
	} else {
		s = va( "%i", (int)( w->slider.curvalue * o->scale ) );
	}
	if ( w->slider.generic.flags & QMF_RWA_COLALIGN ) {	// RWA: System page value right-justified to the column
		UI_DrawString( w->slider.generic.rwaRight, w->y, s, UI_RIGHT|UI_SMALLFONT, text_color_normal );
	} else
	// RWA: follow a shortened slider bar
	if ( w->slider.width > 0 ) {
		UI_DrawString( w->x + SMALLCHAR_WIDTH + w->slider.width + 2, w->y, s, UI_LEFT|UI_SMALLFONT, text_color_normal );
	} else {
		UI_DrawString( w->x + SMALLCHAR_WIDTH + 98, w->y, s, UI_LEFT|UI_SMALLFONT, text_color_normal );
	}
}

/*
=================
RWA: ruleset choice for Create Server and Practice

The pickup modes 1v1, 2v2, mt, ffa, tdm and ft follow g_ruleset ("vq3" or
"ta"). Every other mode has a predefined ruleset, so those menus only offer
the choice for these six. g_ruleset is latched, so a value set from the menu
can sit in the latched value while g_ruleset still reads the old one; the
choice is therefore kept in ui_rulesetChoice (archived, not latched) and
copied to g_ruleset when a game starts.
=================
*/
static vmCvar_t	ui_rulesetChoice;	// RWA

qboolean UI_RWA_ModeFollowsRuleset( const char *mode ) {
	if ( !mode ) {
		return qfalse;
	}
	return (qboolean)( !Q_stricmp( mode, "1v1" ) || !Q_stricmp( mode, "2v2" ) ||
		!Q_stricmp( mode, "mt" ) || !Q_stricmp( mode, "ffa" ) ||
		!Q_stricmp( mode, "tdm" ) || !Q_stricmp( mode, "ft" ) );
}

int UI_RWA_RulesetChoice( void ) {
	char	buf[MAX_CVAR_VALUE_STRING];

	trap_Cvar_Register( &ui_rulesetChoice, "ui_rulesetChoice", "", CVAR_ARCHIVE );
	trap_Cvar_Update( &ui_rulesetChoice );
	if ( ui_rulesetChoice.string[0] ) {
		return Q_stricmp( ui_rulesetChoice.string, "ta" ) ? 0 : 1;
	}
	// no saved choice yet: start from g_ruleset (default vq3)
	trap_Cvar_VariableStringBuffer( "g_ruleset", buf, sizeof( buf ) );
	return Q_stricmp( buf, "ta" ) ? 0 : 1;
}

void UI_RWA_SetRulesetChoice( int choice ) {
	trap_Cvar_Register( &ui_rulesetChoice, "ui_rulesetChoice", "", CVAR_ARCHIVE );
	trap_Cvar_Set( "ui_rulesetChoice", choice ? "ta" : "vq3" );
}

void UI_RWA_ApplyRuleset( const char *mode ) {
	if ( !UI_RWA_ModeFollowsRuleset( mode ) ) {
		return;
	}
	trap_Cvar_Set( "g_ruleset", UI_RWA_RulesetChoice() ? "ta" : "vq3" );
}
