// Copyright (C) 1999-2000 Id Software, Inc.
//
/**********************************************************************
	UI_QMENU.C

	Quake's menu framework system.
**********************************************************************/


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

sfxHandle_t menu_in_sound;
sfxHandle_t menu_move_sound;
sfxHandle_t menu_out_sound;
sfxHandle_t menu_buzz_sound;
sfxHandle_t menu_null_sound;
sfxHandle_t weaponChangeSound;

static qhandle_t	sliderBar;
static qhandle_t	sliderButton_0;
static qhandle_t	sliderButton_1;

vec4_t menu_text_color	    = {1.0f, 1.0f, 1.0f, 1.0f};
vec4_t menu_dim_color       = {0.0f, 0.0f, 0.0f, 0.75f};
vec4_t color_black	        = {0.00f, 0.00f, 0.00f, 1.00f};
vec4_t color_white	        = {1.00f, 1.00f, 1.00f, 1.00f};
vec4_t color_yellow	        = {1.00f, 1.00f, 0.00f, 1.00f};
vec4_t color_blue	        = {0.00f, 0.00f, 1.00f, 1.00f};
vec4_t color_lightOrange    = {1.00f, 0.68f, 0.00f, 1.00f };
vec4_t color_orange	        = {1.00f, 0.43f, 0.00f, 1.00f};
vec4_t color_red		    = {1.00f, 0.00f, 0.00f, 1.00f};
vec4_t color_dim		    = {0.00f, 0.00f, 0.00f, 0.25f};
// RWA theme: menu words (was color_red) and their focus colour
vec4_t color_menu		    = {0.97f, 0.99f, 1.00f, 1.00f};	// white
vec4_t color_menu_focus	    = {0.35f, 0.90f, 1.00f, 1.00f};	// hot cyan

// current color scheme
vec4_t pulse_color          = {1.00f, 1.00f, 1.00f, 1.00f};
vec4_t text_color_disabled  = {0.50f, 0.50f, 0.50f, 1.00f};	// light gray
vec4_t text_color_normal	= {0.86f, 0.93f, 1.00f, 1.00f};	// RWA: cool white (was light orange)
vec4_t text_color_highlight = {0.35f, 0.90f, 1.00f, 1.00f};	// RWA: hot cyan (was bright yellow)
vec4_t listbar_color        = {0.00f, 0.69f, 0.86f, 0.30f};	// RWA: translucent cyan (was orange)
vec4_t text_color_status    = {1.00f, 1.00f, 1.00f, 1.00f};	// bright white	

// action widget
static void	Action_Init( menuaction_s *a );
static void	Action_Draw( menuaction_s *a );

// radio button widget
static void	RadioButton_Init( menuradiobutton_s *rb );
static void	RadioButton_Draw( menuradiobutton_s *rb );
static sfxHandle_t RadioButton_Key( menuradiobutton_s *rb, int key );

// slider widget
static void Slider_Init( menuslider_s *s );
static sfxHandle_t Slider_Key( menuslider_s *s, int key );
static void	Slider_Draw( menuslider_s *s );

// spin control widget
static void	SpinControl_Init( menulist_s *s );
static void	SpinControl_Draw( menulist_s *s );
static sfxHandle_t SpinControl_Key( menulist_s *l, int key );

// text widget
static void Text_Init( menutext_s *b );
static void Text_Draw( menutext_s *b );

// scrolllist widget
sfxHandle_t ScrollList_Key( menulist_s *l, int key );

// proportional text widget
static void PText_Draw( menutext_s *b );

// proportional banner text widget
static void BText_Init( menutext_s *b );
static void BText_Draw( menutext_s *b );

/*
=================
Text_Init
=================
*/
static void Text_Init( menutext_s *t )
{
	t->generic.flags |= QMF_INACTIVE;
}

/*
=================
Text_Draw
=================
*/
static void Text_Draw( menutext_s *t )
{
	int		x;
	int		y;
	char	buff[512];	
	float*	color;

	x = t->generic.x;
	y = t->generic.y;

	buff[0] = '\0';

	// possible label
	if (t->generic.name)
		strcpy(buff,t->generic.name);

	// possible value
	if (t->string)
		strcat(buff,t->string);
		
	if (t->generic.flags & QMF_GRAYED)
		color = text_color_disabled;
	else
		color = t->color;

	UI_DrawString( x, y, buff, t->style, color );
}

/*
=================
BText_Init
=================
*/
static void BText_Init( menutext_s *t )
{
	t->generic.flags |= QMF_INACTIVE;
}

/*
=================
BText_Draw
=================
*/
static void BText_Draw( menutext_s *t )
{
	int		x;
	int		y;
	float*	color;

	x = t->generic.x;
	y = t->generic.y;

	if (t->generic.flags & QMF_GRAYED)
		color = text_color_disabled;
	else
		color = t->color;

	UI_DrawBannerString( x, y, t->string, t->style, color );
}

/*
=================
PText_Init
=================
*/
void PText_Init( menutext_s *t )
{
	int	x;
	int	y;
	int	w;
	int	h;
	float	sizeScale;

	sizeScale = UI_ProportionalSizeScale( t->style );

	x = t->generic.x;
	y = t->generic.y;
	w = UI_ProportionalStringWidth( t->string ) * sizeScale;
	h =	PROP_HEIGHT * sizeScale;

	if( t->generic.flags & QMF_RIGHT_JUSTIFY ) {
		x -= w;
	}
	else if( t->generic.flags & QMF_CENTER_JUSTIFY ) {
		x -= w / 2;
	}

	t->generic.left   = x - PROP_GAP_WIDTH * sizeScale;
	t->generic.right  = x + w + PROP_GAP_WIDTH * sizeScale;
	t->generic.top    = y;
	t->generic.bottom = y + h;
}

/*
=================
PText_Draw
=================
*/
static void PText_Draw( menutext_s *t )
{
	int		x;
	int		y;
	float *	color;
	int		style;

	x = t->generic.x;
	y = t->generic.y;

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
}

/*
=================
Bitmap_Init
=================
*/
void Bitmap_Init( menubitmap_s *b )
{
	int	x;
	int	y;
	int	w;
	int	h;

	x = b->generic.x;
	y = b->generic.y;
	w = b->width;
	h =	b->height;
	if( w < 0 ) {
		w = -w;
	}
	if( h < 0 ) {
		h = -h;
	}

	if (b->generic.flags & QMF_RIGHT_JUSTIFY)
	{
		x = x - w;
	}
	else if (b->generic.flags & QMF_CENTER_JUSTIFY)
	{
		x = x - w/2;
	}

	b->generic.left   = x;
	b->generic.right  = x + w;
	b->generic.top    = y;
	b->generic.bottom = y + h;

	b->shader      = 0;
	b->focusshader = 0;
}

/*
=================
Bitmap_Draw
=================
*/
void Bitmap_Draw( menubitmap_s *b )
{
	float	x;
	float	y;
	float	w;
	float	h;
	vec4_t	tempcolor;
	float*	color;

	x = b->generic.x;
	y = b->generic.y;
	w = b->width;
	h =	b->height;

	if (b->generic.flags & QMF_RIGHT_JUSTIFY)
	{
		x = x - w;
	}
	else if (b->generic.flags & QMF_CENTER_JUSTIFY)
	{
		x = x - w/2;
	}

	// used to refresh shader
	if (b->generic.name && !b->shader)
	{
		b->shader = trap_R_RegisterShaderNoMip( b->generic.name );
		if (!b->shader && b->errorpic)
			b->shader = trap_R_RegisterShaderNoMip( b->errorpic );
	}

	if (b->focuspic && !b->focusshader)
		b->focusshader = trap_R_RegisterShaderNoMip( b->focuspic );

	if (b->generic.flags & QMF_GRAYED)
	{
		if (b->shader)
		{
			trap_R_SetColor( colorMdGrey );
			UI_DrawHandlePic( x, y, w, h, b->shader );
			trap_R_SetColor( NULL );
		}
	}
	else
	{
		if (b->shader)
			UI_DrawHandlePic( x, y, w, h, b->shader );

		if ((b->generic.flags & QMF_PULSE) || (b->generic.flags & QMF_PULSEIFFOCUS) && (Menu_ItemAtCursor( b->generic.parent ) == b))
		{	
			if (b->focuscolor)			
			{
				tempcolor[0] = b->focuscolor[0];
				tempcolor[1] = b->focuscolor[1];
				tempcolor[2] = b->focuscolor[2];
				color        = tempcolor;	
			}
			else
				color = pulse_color;
			color[3] = 0.5+0.5*sin( ( uis.realtime % TMOD_075) / PULSE_DIVISOR );

			trap_R_SetColor( color );
			UI_DrawHandlePic( x, y, w, h, b->focusshader );
			trap_R_SetColor( NULL );
		}
		else if ((b->generic.flags & QMF_HIGHLIGHT) || ((b->generic.flags & QMF_HIGHLIGHT_IF_FOCUS) && (Menu_ItemAtCursor( b->generic.parent ) == b)))
		{	
			if (b->focuscolor)
			{
				trap_R_SetColor( b->focuscolor );
				UI_DrawHandlePic( x, y, w, h, b->focusshader );
				trap_R_SetColor( NULL );
			}
			else
				UI_DrawHandlePic( x, y, w, h, b->focusshader );
		}
	}
}

/*
=================
Action_Init
=================
*/
static void Action_Init( menuaction_s *a )
{
	int	len;

	// calculate bounds
	if (a->generic.name)
		len = strlen(a->generic.name);
	else
		len = 0;

	// left justify text
	a->generic.left   = a->generic.x; 
	a->generic.right  = a->generic.x + len*BIGCHAR_WIDTH;
	a->generic.top    = a->generic.y;
	a->generic.bottom = a->generic.y + BIGCHAR_HEIGHT;
}

/*
=================
Action_Draw
=================
*/
static void Action_Draw( menuaction_s *a )
{
	int		x, y;
	int		style;
	float*	color;

	style = 0;
	color = menu_text_color;
	if ( a->generic.flags & QMF_GRAYED )
	{
		color = text_color_disabled;
	}
	else if (( a->generic.flags & QMF_PULSEIFFOCUS ) && ( a->generic.parent->cursor == a->generic.menuPosition ))
	{
		color = text_color_highlight;
		style = UI_PULSE;
	}
	else if (( a->generic.flags & QMF_HIGHLIGHT_IF_FOCUS ) && ( a->generic.parent->cursor == a->generic.menuPosition ))
	{
		color = text_color_highlight;
	}
	else if ( a->generic.flags & QMF_BLINK )
	{
		style = UI_BLINK;
		color = text_color_highlight;
	}

	x = a->generic.x;
	y = a->generic.y;

	UI_DrawString( x, y, a->generic.name, UI_LEFT|style, color );

	if ( a->generic.parent->cursor == a->generic.menuPosition )
	{
		// draw cursor
		UI_DrawChar( x - BIGCHAR_WIDTH, y, 13, UI_LEFT|UI_BLINK, color);
	}
}

/*
=================
RadioButton_Init
=================
*/
static void RadioButton_Init( menuradiobutton_s *rb )
{
	int	len;

	// calculate bounds
	if (rb->generic.name)
		len = strlen(rb->generic.name);
	else
		len = 0;

	rb->generic.left   = rb->generic.x - (len+1)*SMALLCHAR_WIDTH;
	rb->generic.right  = rb->generic.x + 6*SMALLCHAR_WIDTH;
	rb->generic.top    = rb->generic.y;
	rb->generic.bottom = rb->generic.y + SMALLCHAR_HEIGHT;
}

/*
=================
RadioButton_Key
=================
*/
static sfxHandle_t RadioButton_Key( menuradiobutton_s *rb, int key )
{
	switch (key)
	{
		case K_MOUSE1:
			if (!(rb->generic.flags & QMF_HASMOUSEFOCUS))
				break;

		case K_JOY1:
		case K_JOY2:
		case K_JOY3:
		case K_JOY4:
		case K_ENTER:
		case K_KP_ENTER:
		case K_KP_LEFTARROW:
		case K_LEFTARROW:
		case K_KP_RIGHTARROW:
		case K_RIGHTARROW:
			rb->curvalue = !rb->curvalue;
			if ( rb->generic.callback )
				rb->generic.callback( rb, QM_ACTIVATED );

			return (menu_move_sound);
	}

	// key not handled
	return 0;
}

/*
=================
RadioButton_Draw
=================
*/
static void RadioButton_Draw( menuradiobutton_s *rb )
{
	int	x;
	int y;
	float *color;
	int	style;
	qboolean focus;

	x = rb->generic.x;
	y = rb->generic.y;

	focus = (rb->generic.parent->cursor == rb->generic.menuPosition);

	if ( rb->generic.flags & QMF_GRAYED )
	{
		color = text_color_disabled;
		style = UI_LEFT|UI_MenuFont( rb->generic.flags );
	}
	else if ( focus )
	{
		color = text_color_highlight;
		style = UI_LEFT|UI_PULSE|UI_MenuFont( rb->generic.flags );
	}
	else
	{
		color = text_color_normal;
		style = UI_LEFT|UI_MenuFont( rb->generic.flags );
	}

	if ( focus )
	{
		int	cx = x;

		// draw cursor
		UI_FillRect( rb->generic.left, rb->generic.top, rb->generic.right-rb->generic.left+1, rb->generic.bottom-rb->generic.top+1, listbar_color ); 
		if ( rb->generic.flags & QMF_RWA_COLALIGN ) {	// RWA: arrow just left of the switch
			int pw = ( rb->generic.flags & QMF_RWA_COMPACT ) ? 28 : 38;
			cx = rb->generic.rwaRight - pw - SMALLCHAR_WIDTH;
		}
		UI_DrawChar( cx, y, 13, UI_CENTER|UI_BLINK|UI_SMALLFONT, color);
	}

	if ( rb->generic.name ) {
		if ( rb->generic.flags & QMF_RWA_COLALIGN ) {	// RWA: System page label left-justified to its column
			UI_DrawString( rb->generic.rwaLabelX, y, rb->generic.name, UI_LEFT|UI_MenuFont( rb->generic.flags ), color );
		} else
		UI_DrawString( x - SMALLCHAR_WIDTH, y, rb->generic.name, UI_RIGHT|UI_MenuFont( rb->generic.flags ), color );
	}

	if ( rb->generic.flags & QMF_RWA_COLALIGN )
	{	// RWA: System page ON/OFF pill, drawn with rects, right edge at rwaRight
		static vec4_t pillOff = { 0.10f, 0.20f, 0.30f, 0.9f };
		static vec4_t pillOn = { 0.10f, 0.55f, 0.75f, 0.9f };
		static vec4_t knobOff = { 0.45f, 0.55f, 0.65f, 1.0f };
		static vec4_t knobOn = { 0.55f, 0.92f, 1.0f, 1.0f };
		int compact = rb->generic.flags & QMF_RWA_COMPACT;
		int pw = compact ? 30 : 38, ph = compact ? 11 : 14;
		int px = rb->generic.rwaRight - pw;
		int py = y + 1;
		int font = UI_MenuFont( rb->generic.flags );

		if ( compact ) {	// RWA: smaller switch, centered fully inside the 14-unit row
			float top = y + 3.5f;
			float *fill = rb->curvalue ? pillOn : pillOff;
			pw = 28;
			ph = 9;
			px = rb->generic.rwaRight - pw;
			UI_FillRect( px + 2, top, pw - 4, ph, rwa_panelEdge );
			UI_FillRect( px + 1, top + 1, pw - 2, ph - 2, rwa_panelEdge );
			UI_FillRect( px, top + 2, pw, ph - 4, rwa_panelEdge );
			UI_FillRect( px + 2, top + 1, pw - 4, ph - 2, fill );
			UI_FillRect( px + 1, top + 2, pw - 2, ph - 4, fill );
			if ( rb->curvalue ) {
				UI_DrawSwitchString( px, top, pw, ph, "ON", qtrue, color );
				UI_FillRect( px + pw - 8, top + 2, 5, 5, knobOn );
			} else {
				UI_FillRect( px + 3, top + 2, 5, 5, knobOff );
				UI_DrawSwitchString( px, top, pw, ph, "OFF", qfalse, color );
			}
			return;
		}

		UI_FillRect( px + 2, py, pw - 4, ph, rwa_panelEdge );
		UI_FillRect( px, py + 2, pw, ph - 4, rwa_panelEdge );
		UI_FillRect( px + 3, py + 1, pw - 6, ph - 2, rb->curvalue ? pillOn : pillOff );
		UI_FillRect( px + 1, py + 3, pw - 2, ph - 6, rb->curvalue ? pillOn : pillOff );
		if ( rb->curvalue ) {
			UI_DrawString( px + 4, y, "ON", UI_LEFT|font, color );
			UI_FillRect( px + pw - (compact ? 10 : 12), py + 2, compact ? 7 : 9, ph - 5, knobOn );
		} else {
			UI_FillRect( px + 3, py + 2, compact ? 7 : 9, ph - 5, knobOff );
			UI_DrawString( px + pw - 3, y, "OFF", UI_RIGHT|font, color );
		}
		return;
	}

	if ( !rb->curvalue )
	{
		UI_DrawHandlePic( x + SMALLCHAR_WIDTH, y + 2, 16, 16, uis.rb_off);
		UI_DrawString( x + SMALLCHAR_WIDTH + 16, y, "off", style, color );
	}
	else
	{
		UI_DrawHandlePic( x + SMALLCHAR_WIDTH, y + 2, 16, 16, uis.rb_on );
		UI_DrawString( x + SMALLCHAR_WIDTH + 16, y, "on", style, color );
	}
}

/*
=================
Slider_Init
=================
*/
static void Slider_Init( menuslider_s *s )
{
	int len;

	// calculate bounds
	if (s->generic.name)
		len = strlen(s->generic.name);
	else
		len = 0;

	s->generic.left   = s->generic.x - (len+1)*SMALLCHAR_WIDTH; 
	s->generic.right  = s->generic.x + (SLIDER_RANGE+2+1)*SMALLCHAR_WIDTH;
	s->generic.top    = s->generic.y;
	s->generic.bottom = s->generic.y + SMALLCHAR_HEIGHT;
}

/*
=================
RWA: draggable sliders

Pressing the thumb holds it without moving it; pressing elsewhere on the bar
moves it there. Holding the mouse button then moves the thumb with the mouse.
The thumb's outer edges meet the ends of the track at the minimum and maximum.
=================
*/
static menuslider_s	*rwa_sliderDrag;
static float		rwa_sliderOffset;
static float UI_RWA_SliderWidth( menuslider_s *s ) {
	return s->width > 0 ? (float)s->width : 96.0f;
}

static float UI_RWA_SliderThumbWidth( menuslider_s *s ) {
	return ( s->generic.flags & QMF_RWA_COMPACT ) ? 9.0f : 12.0f;
}

static float UI_RWA_SliderTravel( menuslider_s *s ) {
	float travel = UI_RWA_SliderWidth( s ) - UI_RWA_SliderThumbWidth( s );
	return travel > 0 ? travel : 0;
}

static float UI_RWA_SliderThumb( menuslider_s *s ) {
	float range = 0;

	if ( s->maxvalue > s->minvalue ) {
		range = ( s->curvalue - s->minvalue ) / ( s->maxvalue - s->minvalue );
		if ( range < 0 ) {
			range = 0;
		} else if ( range > 1 ) {
			range = 1;
		}
	}
	return s->generic.x + SMALLCHAR_WIDTH + UI_RWA_SliderTravel( s ) * range;
}

static float UI_RWA_SliderValueAt( menuslider_s *s, float offset ) {
	float left = s->generic.x + SMALLCHAR_WIDTH;
	float right = left + UI_RWA_SliderWidth( s );
	float range;

	if ( UI_RWA_SliderTravel( s ) <= 0 ) {
		return s->minvalue;
	}
	if ( uis.cursorx <= left ) {
		return s->minvalue;
	}
	if ( uis.cursorx >= right ) {
		return s->maxvalue;
	}
	range = ( uis.cursorx - offset - left ) / UI_RWA_SliderTravel( s );
	if ( range < 0 ) {
		range = 0;
	} else if ( range > 1 ) {
		range = 1;
	}
	return s->minvalue + range * ( s->maxvalue - s->minvalue );
}

static void UI_RWA_SliderPress( menucommon_s *item ) {
	menuslider_s	*s;
	float			thumb, left, right, width;

	if ( !item || item->type != MTYPE_SLIDER || ( item->flags & QMF_RWA_COLORBAR ) ||
		( item->flags & ( QMF_GRAYED | QMF_INACTIVE | QMF_HIDDEN ) ) ) {
		return;
	}
	if ( uis.cursorx < item->left || uis.cursorx > item->right ||
		uis.cursory < item->top || uis.cursory > item->bottom ) {
		return;
	}
	s = (menuslider_s *)item;
	if ( s->maxvalue <= s->minvalue || UI_RWA_SliderTravel( s ) <= 0 ) {
		return;
	}
	thumb = UI_RWA_SliderThumb( s );
	width = UI_RWA_SliderThumbWidth( s );
	left = item->x + SMALLCHAR_WIDTH;
	right = left + UI_RWA_SliderWidth( s );
	if ( uis.cursorx < left || uis.cursorx > right ) {
		return;
	}
	rwa_sliderDrag = s;
	if ( uis.cursorx >= thumb && uis.cursorx <= thumb + width ) {
		rwa_sliderOffset = uis.cursorx - thumb;
	} else {
		rwa_sliderOffset = width * 0.5f;
	}
}

void UI_RWA_SliderRelease( void ) {
	rwa_sliderDrag = NULL;
}

static void UI_RWA_SliderDrag( void ) {
	menuslider_s	*s = rwa_sliderDrag;
	float			value;

	if ( !s ) {
		return;
	}
	if ( !trap_Key_IsDown( K_MOUSE1 ) || s->generic.parent != uis.activemenu ||
		( s->generic.flags & ( QMF_GRAYED | QMF_INACTIVE | QMF_HIDDEN ) ) ) {
		rwa_sliderDrag = NULL;
		return;
	}
	value = UI_RWA_SliderValueAt( s, rwa_sliderOffset );
	if ( value != s->curvalue ) {
		s->curvalue = value;
		if ( s->generic.callback ) {
			s->generic.callback( s, QM_ACTIVATED );
		}
	}
}

/*
=================
Slider_Key
=================
*/
static sfxHandle_t UI_RWA_ColorSlider_Key( menuslider_s *s, int key )
{
	sfxHandle_t	sound;
	int			x;
	int			oldvalue;

	// RWA: snapshot before the switch so every key path can fire the
	// change callback below (not only mouse-1, which used to set oldvalue)
	oldvalue = s->curvalue;
	if ( key == K_MOUSE1 && rwa_sliderDrag == s ) {
		UI_RWA_SliderDrag();
		return s->curvalue != oldvalue ? menu_move_sound : 0;
	}
	switch (key)
	{
		case K_MOUSE1:
			x           = uis.cursorx - s->generic.x - 2*SMALLCHAR_WIDTH;
			if ( s->width > 0 ) {	// RWA: custom bar width
				s->curvalue = (x/(float)( s->width - 3*SMALLCHAR_WIDTH )) * (s->maxvalue-s->minvalue) + s->minvalue;
			} else
			s->curvalue = (x/(float)(SLIDER_RANGE*SMALLCHAR_WIDTH)) * (s->maxvalue-s->minvalue) + s->minvalue;

			if (s->curvalue < s->minvalue)
				s->curvalue = s->minvalue;
			else if (s->curvalue > s->maxvalue)
				s->curvalue = s->maxvalue;
			if (s->curvalue != oldvalue)
				sound = menu_move_sound;
			else
				sound = 0;
			break;

		case K_KP_LEFTARROW:
		case K_LEFTARROW:
			if (s->curvalue > s->minvalue)
			{
				s->curvalue--;
				sound = menu_move_sound;
			}
			else
				sound = menu_buzz_sound;
			break;			

		case K_KP_RIGHTARROW:
		case K_RIGHTARROW:
			if (s->curvalue < s->maxvalue)
			{
				s->curvalue++;
				sound = menu_move_sound;
			}
			else
				sound = menu_buzz_sound;
			break;			

		default:
			// key not handled
			sound = 0;
			break;
	}

	// RWA: fire the callback when the value changes, not when the sound
	// handle is non-zero (the handle is 0 when s_initsound is 0)
	if ( s->curvalue != oldvalue && s->generic.callback )
		s->generic.callback( s, QM_ACTIVATED );

	return (sound);
}

static sfxHandle_t Slider_Key( menuslider_s *s, int key )
{
	sfxHandle_t	sound;
	float		oldvalue;

	// RWA: snapshot before the switch so every key path can fire the
	// change callback below (not only mouse-1, which used to set oldvalue)
	oldvalue = s->curvalue;
	if ( key == K_MOUSE1 && rwa_sliderDrag == s ) {
		UI_RWA_SliderDrag();
		return s->curvalue != oldvalue ? menu_move_sound : 0;
	}
	if ( s->generic.flags & QMF_RWA_COLORBAR ) {
		return UI_RWA_ColorSlider_Key( s, key );
	}
	switch (key)
	{
		case K_MOUSE1:
			// RWA: only the track itself changes the slider
			if ( uis.cursorx < s->generic.x + SMALLCHAR_WIDTH ||
				uis.cursorx > s->generic.x + SMALLCHAR_WIDTH + UI_RWA_SliderWidth( s ) ) {
				return 0;
			}
			s->curvalue = UI_RWA_SliderValueAt( s, UI_RWA_SliderThumbWidth( s ) * 0.5f );
			if (s->curvalue != oldvalue)
				sound = menu_move_sound;
			else
				sound = 0;
			break;

		case K_KP_LEFTARROW:
		case K_LEFTARROW:
			if (s->curvalue > s->minvalue)
			{
				s->curvalue--;
				if ( s->curvalue < s->minvalue ) {
					s->curvalue = s->minvalue;
				}
				sound = menu_move_sound;
			}
			else
				sound = menu_buzz_sound;
			break;

		case K_KP_RIGHTARROW:
		case K_RIGHTARROW:
			if (s->curvalue < s->maxvalue)
			{
				s->curvalue++;
				if ( s->curvalue > s->maxvalue ) {
					s->curvalue = s->maxvalue;
				}
				sound = menu_move_sound;
			}
			else
				sound = menu_buzz_sound;
			break;

		default:
			// key not handled
			sound = 0;
			break;
	}

	// RWA: fire the callback when the value changes, not when the sound
	// handle is non-zero (the handle is 0 when s_initsound is 0)
	if ( s->curvalue != oldvalue && s->generic.callback )
		s->generic.callback( s, QM_ACTIVATED );

	return (sound);
}

#if 1
/*
=================
Slider_Draw
=================
*/
static void Slider_Draw( menuslider_s *s ) {
	int			x;
	int			y;
	int			style;
	float		*color;
	int			button;
	qboolean	focus;
	
	x =	s->generic.x;
	y = s->generic.y;
	focus = (s->generic.parent->cursor == s->generic.menuPosition);

	if( s->generic.flags & QMF_GRAYED ) {
		color = text_color_disabled;
		style = UI_MenuFont( s->generic.flags );
	}
	else if( focus ) {
		color  = text_color_highlight;
		style = UI_MenuFont( s->generic.flags ) | UI_PULSE;
	}
	else {
		color = text_color_normal;
		style = UI_MenuFont( s->generic.flags );
	}

	// draw label
	if ( s->generic.flags & QMF_RWA_COLALIGN ) {	// RWA: System page label left-justified to its column
		UI_DrawString( s->generic.rwaLabelX, y, s->generic.name, UI_LEFT|style, color );
	} else
	UI_DrawString( x - SMALLCHAR_WIDTH, y, s->generic.name, UI_RIGHT|style, color );

	// draw slider
	UI_SetColor( color );
	if ( s->generic.flags & QMF_RWA_COMPACT ) {	// RWA: bar fitted to the smaller row
		UI_DrawHandlePic( x + SMALLCHAR_WIDTH, y + 2, s->width > 0 ? s->width : 96, 10, sliderBar );
	} else
	UI_DrawHandlePic( x + SMALLCHAR_WIDTH, y, s->width > 0 ? s->width : 96, 16, sliderBar );	// RWA: optional width
	UI_SetColor( NULL );

	// clamp thumb
	if( s->maxvalue > s->minvalue )	{
		s->range = ( s->curvalue - s->minvalue ) / ( float ) ( s->maxvalue - s->minvalue );
		if( s->range < 0 ) {
			s->range = 0;
		}
		else if( s->range > 1) {
			s->range = 1;
		}
	}
	else {
		s->range = 0;
	}

	// draw thumb
	if( style & UI_PULSE) {
		button = sliderButton_1;
	}
	else {
		button = sliderButton_0;
	}

	if ( s->generic.flags & QMF_RWA_COMPACT ) {	// RWA: smaller thumb, centered on the fitted bar
		UI_DrawHandlePic( UI_RWA_SliderThumb( s ), y + 1, UI_RWA_SliderThumbWidth( s ), 13, button );
	} else {
		UI_DrawHandlePic( UI_RWA_SliderThumb( s ), y - 2, UI_RWA_SliderThumbWidth( s ), 20, button );
	}
}
#else
/*
=================
Slider_Draw
=================
*/
static void Slider_Draw( menuslider_s *s )
{
	float *color;
	int	style;
	int	i;
	int x;
	int y;
	qboolean focus;
	
	x =	s->generic.x;
	y = s->generic.y;
	focus = (s->generic.parent->cursor == s->generic.menuPosition);

	style = UI_SMALLFONT;
	if ( s->generic.flags & QMF_GRAYED )
	{
		color = text_color_disabled;
	}
	else if (focus)
	{
		color  = text_color_highlight;
		style |= UI_PULSE;
	}
	else
	{
		color = text_color_normal;
	}

	if ( focus )
	{
		// draw cursor
		UI_FillRect( s->generic.left, s->generic.top, s->generic.right-s->generic.left+1, s->generic.bottom-s->generic.top+1, listbar_color ); 
		UI_DrawChar( x, y, 13, UI_CENTER|UI_BLINK|UI_SMALLFONT, color);
	}

	// draw label
	UI_DrawString( x - SMALLCHAR_WIDTH, y, s->generic.name, UI_RIGHT|style, color );

	// draw slider
	UI_DrawChar( x + SMALLCHAR_WIDTH, y, 128, UI_LEFT|style, color);
	for ( i = 0; i < SLIDER_RANGE; i++ )
		UI_DrawChar( x + (i+2)*SMALLCHAR_WIDTH, y, 129, UI_LEFT|style, color);
	UI_DrawChar( x + (i+2)*SMALLCHAR_WIDTH, y, 130, UI_LEFT|style, color);

	// clamp thumb
	if (s->maxvalue > s->minvalue)
	{
		s->range = ( s->curvalue - s->minvalue ) / ( float ) ( s->maxvalue - s->minvalue );
		if ( s->range < 0)
			s->range = 0;
		else if ( s->range > 1)
			s->range = 1;
	}
	else
		s->range = 0;

	// draw thumb
	if (style & UI_PULSE) {
		style &= ~UI_PULSE;
		style |= UI_BLINK;
	}
	UI_DrawChar( (int)( x + 2*SMALLCHAR_WIDTH + (SLIDER_RANGE-1)*SMALLCHAR_WIDTH* s->range ), y, 131, UI_LEFT|style, color);
}
#endif

/*
=================
SpinControl_Init
=================
*/
static void SpinControl_Init( menulist_s *s ) {
	int	len;
	int	l;
	const char* str;

	// RWA: measure with the drawn TrueType width so the highlight covers the whole option
	if (s->generic.name)
		len = UI_StringWidthN( s->generic.name, -1, UI_SMALLFONT );
	else
		len = 0;

	s->generic.left	= s->generic.x - SMALLCHAR_WIDTH - len;

	len = s->numitems = 0;
	while ( (str = s->itemnames[s->numitems]) != 0 )
	{
		l = UI_StringWidthN( str, -1, UI_SMALLFONT );
		if (l > len)
			len = l;

		s->numitems++;
	}		

	s->generic.top	  =	s->generic.y;
	s->generic.right  =	s->generic.x + SMALLCHAR_WIDTH + len;
	s->generic.bottom =	s->generic.y + SMALLCHAR_HEIGHT;
}

/*
=================
SpinControl_Key
=================
*/
static sfxHandle_t SpinControl_Key( menulist_s *s, int key )
{
	sfxHandle_t	sound;
	int			oldvalue;

	// RWA: snapshot so the change callback below can run even when
	// menu_move_sound is silent (s_initsound 0)
	oldvalue = s->curvalue;
	sound = 0;
	switch (key)
	{
		case K_MOUSE1:
			s->curvalue++;
			if (s->curvalue >= s->numitems)
				s->curvalue = 0;
			sound = menu_move_sound;
			break;
		
		case K_KP_LEFTARROW:
		case K_LEFTARROW:
			if (s->curvalue > 0)
			{
				s->curvalue--;
				sound = menu_move_sound;
			}
			else
				sound = menu_buzz_sound;
			break;

		case K_KP_RIGHTARROW:
		case K_RIGHTARROW:
			if (s->curvalue < s->numitems-1)
			{
				s->curvalue++;
				sound = menu_move_sound;
			}
			else
				sound = menu_buzz_sound;
			break;
	}

	// RWA: fire the callback when the value changes, not when the sound
	// handle is non-zero (the handle is 0 when s_initsound is 0)
	if ( s->curvalue != oldvalue && s->generic.callback )
		s->generic.callback( s, QM_ACTIVATED );
	// RWA: a one-item spin (Video Mode) never changes value, so a click
	// still has to activate it and open the resolution menu
	else if ( key == K_MOUSE1 && s->numitems <= 1 && s->generic.callback )
		s->generic.callback( s, QM_ACTIVATED );

	return (sound);
}

// RWA: Preferences multi-choice values are plain right-aligned text (no box, no arrows)

/*
=================
UI_RWA_DrawCycler

RWA: Preferences multi-choice value. Label left at labelX, the current value
as plain text right-justified at right, like the other right-side values.
A click on the row steps to the next choice; the arrow keys step both ways.
(Was a boxed left/right arrow cycler; boxW is kept for the callers and unused.)
=================
*/
void UI_RWA_DrawCycler( int labelX, int right, int y, const char *label, const char *value, int boxW, int style, float *color ) {
	(void)boxW;	// RWA
	if ( label ) {
		UI_DrawString( labelX, y, label, style|UI_LEFT, color );
	}
	if ( value ) {
		UI_DrawString( right, y, value, (style & ~UI_CENTER)|UI_RIGHT, color );
	}
}

/*
=================
SpinControl_Draw
=================
*/
static void SpinControl_Draw( menulist_s *s )
{
	float *color;
	int	x,y;
	int	style;
	qboolean focus;

	x = s->generic.x;
	y =	s->generic.y;

	style = UI_MenuFont( s->generic.flags );
	focus = (s->generic.parent->cursor == s->generic.menuPosition);

	if ( s->generic.flags & QMF_GRAYED )
		color = text_color_disabled;
	else if ( focus )
	{
		color = text_color_highlight;
		style |= UI_PULSE;
	}
	else if ( s->generic.flags & QMF_BLINK )
	{
		color = text_color_highlight;
		style |= UI_BLINK;
	}
	else
		color = text_color_normal;

	if ( focus )
	{
		int	cx = x;

		// draw cursor
		UI_FillRect( s->generic.left, s->generic.top, s->generic.right-s->generic.left+1, s->generic.bottom-s->generic.top+1, listbar_color ); 
		if ( ( s->generic.flags & QMF_RWA_COLALIGN ) && s->itemnames && s->itemnames[s->curvalue] ) {	// RWA: arrow just left of the value
			cx = s->generic.rwaRight - UI_StringWidthN( s->itemnames[s->curvalue], -1, UI_MenuFont( s->generic.flags ) ) - SMALLCHAR_WIDTH;
		}
		UI_DrawChar( cx, y, 13, UI_CENTER|UI_BLINK|UI_SMALLFONT, color);
	}

	if ( s->generic.flags & QMF_RWA_CYCLER ) {	// RWA: Preferences: label left, plain value right-justified (no box or arrows)
		UI_RWA_DrawCycler( s->generic.rwaLabelX, s->generic.rwaRight, y, s->generic.name,
			s->itemnames[s->curvalue], s->generic.rwaBoxW, style, color );
		return;
	}
	if ( s->generic.flags & QMF_RWA_COLALIGN ) {	// RWA: System page: label left, value right-justified to the column
		UI_DrawString( s->generic.rwaLabelX, y, s->generic.name, style|UI_LEFT, color );
		UI_DrawString( s->generic.rwaRight, y, s->itemnames[s->curvalue], style|UI_RIGHT, color );
	} else {
	UI_DrawString( x - SMALLCHAR_WIDTH, y, s->generic.name, style|UI_RIGHT, color );
	UI_DrawString( x + SMALLCHAR_WIDTH, y, s->itemnames[s->curvalue], style|UI_LEFT, color );
	}

}

/*
=================
ScrollList_Init
=================
*/
void ScrollList_Init( menulist_s *l )
{
	int		w;

	l->oldvalue = 0;
	l->curvalue = 0;
	l->top      = 0;

	if( !l->columns ) {
		l->columns = 1;
		l->seperation = 0;
	}
	else if( !l->seperation ) {
		l->seperation = 3;
	}

	w = ( (l->width + l->seperation) * l->columns - l->seperation) * SMALLCHAR_WIDTH;

	l->generic.left   =	l->generic.x;
	l->generic.top    = l->generic.y;	
	l->generic.right  =	l->generic.x + w;
	l->generic.bottom =	l->generic.y + l->height * SMALLCHAR_HEIGHT;

	if( l->generic.flags & QMF_CENTER_JUSTIFY ) {
		l->generic.left -= w / 2;
		l->generic.right -= w / 2;
	}
}

/*
=================
ScrollList_Key
=================
*/
sfxHandle_t ScrollList_Key( menulist_s *l, int key )
{
	static int clicktime = 0;

	int	x;
	int	y;
	int	w;
	int	i;
	int	j;
	int	c;
	int	cursorx;
	int	cursory;
	int	column;
	int	index;
	int	time;
	int clickdelay;

	switch (key)
	{
		case K_MOUSE1:
			if (l->generic.flags & QMF_HASMOUSEFOCUS)
			{
				// check scroll region
				x = l->generic.x;
				y = l->generic.y;
				w = ( (l->width + l->seperation) * l->columns - l->seperation) * SMALLCHAR_WIDTH;
				if( l->generic.flags & QMF_CENTER_JUSTIFY ) {
					x -= w / 2;
				}
				if (UI_CursorInRect( x, y, w, l->height*SMALLCHAR_HEIGHT ))
				{
					cursorx = (uis.cursorx - x)/SMALLCHAR_WIDTH;
					column = cursorx / (l->width + l->seperation);
					cursory = (uis.cursory - y)/SMALLCHAR_HEIGHT;
					index = column * l->height + cursory;
					if (l->top + index < l->numitems)
					{
						l->oldvalue = l->curvalue;
						l->curvalue = l->top + index;

						// doubleclick
						if ( l->generic.dblclick ) {
							if ( l->oldvalue == l->curvalue ) {
								if  ( l->mouse1time ) {
									time = trap_Milliseconds();
									if ( time - l->mouse1time < 250 ) {
										//Com_Printf("doubleclick\n");
										l->generic.dblclick( l );
										l->mouse1time = 0;
										return (menu_in_sound);
									}
								}
							} 
							l->mouse1time = trap_Milliseconds();
						}
						
						clickdelay = uis.realtime - clicktime;
						clicktime = uis.realtime;
						if (l->oldvalue != l->curvalue)
						{
							if (l->generic.callback) {
								l->generic.callback( l, QM_GOTFOCUS );
							}
							return (menu_move_sound);
						}
						else {
							// double click
							if ((clickdelay < 350) && !(l->generic.flags & (QMF_GRAYED|QMF_INACTIVE)))
							{
								return (Menu_ActivateItem( l->generic.parent, &l->generic ));
							}
						}
					}
				}

				// absorbed, silent sound effect
				return (menu_null_sound);
			}
			break;

		case K_KP_HOME:
		case K_HOME:
			l->oldvalue = l->curvalue;
			l->curvalue = 0;
			l->top      = 0;

			if (l->oldvalue != l->curvalue && l->generic.callback)
			{
				l->generic.callback( l, QM_GOTFOCUS );
				return (menu_move_sound);
			}
			return (menu_buzz_sound);

		case K_KP_END:
		case K_END:
			l->oldvalue = l->curvalue;
			l->curvalue = l->numitems-1;
			if( l->columns > 1 ) {
				c = (l->curvalue / l->height + 1) * l->height;
				l->top = c - (l->columns * l->height);
			}
			else {
				l->top = l->curvalue - (l->height - 1);
			}
			if (l->top < 0)
				l->top = 0;			

			if (l->oldvalue != l->curvalue && l->generic.callback)
			{
				l->generic.callback( l, QM_GOTFOCUS );
				return (menu_move_sound);
			}
			return (menu_buzz_sound);

		case K_PGUP:
		case K_KP_PGUP:
			if( l->columns > 1 ) {
				return menu_null_sound;
			}

			if (l->curvalue > 0)
			{
				l->oldvalue = l->curvalue;
				l->curvalue -= l->height-1;
				if (l->curvalue < 0)
					l->curvalue = 0;
				l->top = l->curvalue;
				if (l->top < 0)
					l->top = 0;

				if (l->generic.callback)
					l->generic.callback( l, QM_GOTFOCUS );

				return (menu_move_sound);
			}
			return (menu_buzz_sound);

		case K_PGDN:
		case K_KP_PGDN:
			if( l->columns > 1 ) {
				return menu_null_sound;
			}

			if (l->curvalue < l->numitems-1)
			{
				l->oldvalue = l->curvalue;
				l->curvalue += l->height-1;
				if (l->curvalue > l->numitems-1)
					l->curvalue = l->numitems-1;
				l->top = l->curvalue - (l->height-1);
				if (l->top < 0)
					l->top = 0;

				if (l->generic.callback)
					l->generic.callback( l, QM_GOTFOCUS );

				return (menu_move_sound);
			}
			return (menu_buzz_sound);

		case K_MWHEELUP:
			if ( !l->scroll )
				return (menu_null_sound);

			if (l->curvalue > 0)
			{
				l->oldvalue = l->curvalue;
				l->curvalue -= l->scroll;
				if (l->curvalue < 0) {
					l->curvalue = 0;
					l->top = 0;
				}
				if ( l->curvalue < l->top )
					l->top -= l->height;

				if (l->top < 0)
					l->top = 0;

				if (l->generic.callback)
					l->generic.callback( l, QM_GOTFOCUS );

				return (menu_move_sound);
			}
			return (menu_buzz_sound);

		case K_MWHEELDOWN:
			if ( !l->scroll )
				return (menu_null_sound);

			if (l->curvalue < l->numitems-1)
			{
				l->oldvalue = l->curvalue;
				l->curvalue += l->scroll;

				if (l->curvalue > l->numitems-1)
					l->curvalue = l->numitems-1;

				if ( l->curvalue - l->top > l->height - 1 ) {
					l->top = l->top + l->height;
					if ( l->numitems - l->top < l->height * l->columns ) {
						l->top = l->numitems - l->height * l->columns;
					}
				}

				if (l->top < 0)
					l->top = 0;

				if (l->generic.callback)
					l->generic.callback( l, QM_GOTFOCUS );

				return (menu_move_sound);
			}
			return (menu_buzz_sound);
		
		case K_KP_UPARROW:
		case K_UPARROW:
			if( l->curvalue == 0 ) {
				return menu_buzz_sound;
			}

			l->oldvalue = l->curvalue;
			l->curvalue--;

			if( l->curvalue < l->top ) {
				if( l->columns == 1 ) {
					l->top--;
				}
				else {
					l->top -= l->height;
				}
			}

			if( l->generic.callback ) {
				l->generic.callback( l, QM_GOTFOCUS );
			}

			return (menu_move_sound);

		case K_KP_DOWNARROW:
		case K_DOWNARROW:
			if( l->curvalue == l->numitems - 1 ) {
				return menu_buzz_sound;
			}

			l->oldvalue = l->curvalue;
			l->curvalue++;

			if( l->curvalue >= l->top + l->columns * l->height ) {
				if( l->columns == 1 ) {
					l->top++;
				}
				else {
					l->top += l->height;
				}
			}

			if( l->generic.callback ) {
				l->generic.callback( l, QM_GOTFOCUS );
			}

			return menu_move_sound;

		case K_KP_LEFTARROW:
		case K_LEFTARROW:
			if( l->columns == 1 ) {
				return menu_null_sound;
			}

			if( l->curvalue < l->height ) {
				return menu_buzz_sound;
			}

			l->oldvalue = l->curvalue;
			l->curvalue -= l->height;

			if( l->curvalue < l->top ) {
				l->top -= l->height;
			}

			if( l->generic.callback ) {
				l->generic.callback( l, QM_GOTFOCUS );
			}

			return menu_move_sound;

		case K_KP_RIGHTARROW:
		case K_RIGHTARROW:
			if( l->columns == 1 ) {
				return menu_null_sound;
			}

			c = l->curvalue + l->height;

			if( c >= l->numitems ) {
				return menu_buzz_sound;
			}

			l->oldvalue = l->curvalue;
			l->curvalue = c;

			if( l->curvalue > l->top + l->columns * l->height - 1 ) {
				l->top += l->height;
			}

			if( l->generic.callback ) {
				l->generic.callback( l, QM_GOTFOCUS );
			}

			return menu_move_sound;
	}

	// cycle look for ascii key inside list items
	if ( !Q_isprint( key ) )
		return (0);

	// force to lower for case insensitive compare
	if ( Q_isupper( key ) )
	{
		key -= 'A' - 'a';
	}

	// iterate list items
	for (i=1; i<=l->numitems; i++)
	{
		j = (l->curvalue + i) % l->numitems;
		c = l->itemnames[j][0];
		if ( Q_isupper( c ) )
		{
			c -= 'A' - 'a';
		}

		if (c == key)
		{
			// set current item, mimic windows listbox scroll behavior
			if (j < l->top)
			{
				// behind top most item, set this as new top
				l->top = j;
			}
			else if (j > l->top+l->height-1)
			{
				// past end of list box, do page down
				l->top = (j+1) - l->height;
			}
			
			if (l->curvalue != j)
			{
				l->oldvalue = l->curvalue;
				l->curvalue = j;
				if (l->generic.callback)
					l->generic.callback( l, QM_GOTFOCUS );
				return ( menu_move_sound );			
			}

			return (menu_buzz_sound);
		}
	}

	return (menu_buzz_sound);
}

/*
=================
ScrollList_Draw
=================
*/
void ScrollList_Draw( menulist_s *l )
{
	int			x;
	int			u;
	int			y;
	int			i;
	int			base;
	int			column;
	float*		color;
	qboolean	hasfocus;
	int			style;

	hasfocus = (l->generic.parent->cursor == l->generic.menuPosition);

	x =	l->generic.x;
	for( column = 0; column < l->columns; column++ ) {
		y =	l->generic.y;
		base = l->top + column * l->height;
		for( i = base; i < base + l->height; i++) {
			if (i >= l->numitems)
				break;

			if (i == l->curvalue)
			{
				u = x - 2;
				if( l->generic.flags & QMF_CENTER_JUSTIFY ) {
					u -= (l->width * SMALLCHAR_WIDTH) / 2 + 1;
				}

				UI_FillRect(u,y,l->width*SMALLCHAR_WIDTH,SMALLCHAR_HEIGHT+2,listbar_color);
				color = text_color_highlight;

				if (hasfocus)
					style = UI_PULSE|UI_LEFT|UI_SMALLFONT;
				else
					style = UI_LEFT|UI_SMALLFONT;
			}
			else
			{
				color = text_color_normal;
				style = UI_LEFT|UI_SMALLFONT;
			}
			if( l->generic.flags & QMF_CENTER_JUSTIFY ) {
				style |= UI_CENTER;
			}

			UI_DrawString(
				x,
				y,
				l->itemnames[i],
				style,
				color);

			y += SMALLCHAR_HEIGHT;
		}
		x += (l->width + l->seperation) * SMALLCHAR_WIDTH;
	}
}

/*
=================
Menu_AddItem
=================
*/
void Menu_AddItem( menuframework_s *menu, void *item )
{
	menucommon_s	*itemptr;

	if (menu->nitems >= MAX_MENUITEMS)
		trap_Error ("Menu_AddItem: excessive items");

	menu->items[menu->nitems] = item;
	((menucommon_s*)menu->items[menu->nitems])->parent        = menu;
	((menucommon_s*)menu->items[menu->nitems])->menuPosition  = menu->nitems;
	((menucommon_s*)menu->items[menu->nitems])->flags        &= ~QMF_HASMOUSEFOCUS;

	// perform any item specific initializations
	itemptr = (menucommon_s*)item;
	if (!(itemptr->flags & QMF_NODEFAULTINIT))
	{
		switch (itemptr->type)
		{
			case MTYPE_ACTION:
				Action_Init((menuaction_s*)item);
				break;

			case MTYPE_FIELD:
				MenuField_Init((menufield_s*)item);
				break;

			case MTYPE_SPINCONTROL:
				SpinControl_Init((menulist_s*)item);
				break;

			case MTYPE_RADIOBUTTON:
				RadioButton_Init((menuradiobutton_s*)item);
				break;

			case MTYPE_SLIDER:
				Slider_Init((menuslider_s*)item);
				break;

			case MTYPE_BITMAP:
				Bitmap_Init((menubitmap_s*)item);
				break;

			case MTYPE_TEXT:
				Text_Init((menutext_s*)item);
				break;

			case MTYPE_SCROLLLIST:
				ScrollList_Init((menulist_s*)item);
				break;

			case MTYPE_PTEXT:
				PText_Init((menutext_s*)item);
				break;

			case MTYPE_BTEXT:
				BText_Init((menutext_s*)item);
				break;

			default:
				trap_Error( va("Menu_Init: unknown type %d", itemptr->type) );
		}
	}

	menu->nitems++;
}

/*
=================
Menu_CursorMoved
=================
*/
void Menu_CursorMoved( menuframework_s *m )
{
	void (*callback)( void *self, int notification );
	
	if (m->cursor_prev == m->cursor)
		return;

	if (m->cursor_prev >= 0 && m->cursor_prev < m->nitems)
	{
		callback = ((menucommon_s*)(m->items[m->cursor_prev]))->callback;
		if (callback)
			callback(m->items[m->cursor_prev],QM_LOSTFOCUS);
	}
	
	if (m->cursor >= 0 && m->cursor < m->nitems)
	{
		callback = ((menucommon_s*)(m->items[m->cursor]))->callback;
		if (callback)
			callback(m->items[m->cursor],QM_GOTFOCUS);
	}
}

/*
=================
Menu_SetCursor
=================
*/
void Menu_SetCursor( menuframework_s *m, int cursor )
{
	if (((menucommon_s*)(m->items[cursor]))->flags & (QMF_GRAYED|QMF_INACTIVE))
	{
		// cursor can't go there
		return;
	}

	m->cursor_prev = m->cursor;
	m->cursor      = cursor;

	Menu_CursorMoved( m );
}

/*
=================
Menu_SetCursorToItem
=================
*/
void Menu_SetCursorToItem( menuframework_s *m, void* ptr )
{
	int	i;

	for (i=0; i<m->nitems; i++)
	{
		if (m->items[i] == ptr)
		{
			Menu_SetCursor( m, i );
			return;
		}
	}
}

/*
** Menu_AdjustCursor
**
** This function takes the given menu, the direction, and attempts
** to adjust the menu's cursor so that it's at the next available
** slot.
*/
void Menu_AdjustCursor( menuframework_s *m, int dir ) {
	menucommon_s	*item = NULL;
	qboolean		wrapped = qfalse;

wrap:
	while ( m->cursor >= 0 && m->cursor < m->nitems ) {
		item = ( menucommon_s * ) m->items[m->cursor];
		if (( item->flags & (QMF_GRAYED|QMF_MOUSEONLY|QMF_INACTIVE) ) ) {
			m->cursor += dir;
		}
		else {
			break;
		}
	}

	if ( dir == 1 ) {
		if ( m->cursor >= m->nitems ) {
			if ( m->wrapAround ) {
				if ( wrapped ) {
					m->cursor = m->cursor_prev;
					return;
				}
				m->cursor = 0;
				wrapped = qtrue;
				goto wrap;
			}
			m->cursor = m->cursor_prev;
		}
	}
	else {
		if ( m->cursor < 0 ) {
			if ( m->wrapAround ) {
				if ( wrapped ) {
					m->cursor = m->cursor_prev;
					return;
				}
				m->cursor = m->nitems - 1;
				wrapped = qtrue;
				goto wrap;
			}
			m->cursor = m->cursor_prev;
		}
	}
}

/*
=================
Menu_Draw
=================
*/
void Menu_Draw( menuframework_s *menu )
{
	int				i;
	menucommon_s	*itemptr;

	// draw menu
	for (i=0; i<menu->nitems; i++)
	{
		itemptr = (menucommon_s*)menu->items[i];

		if (itemptr->flags & QMF_HIDDEN)
			continue;

		if (itemptr->ownerdraw)
		{
			// total subclassing, owner draws everything
			itemptr->ownerdraw( itemptr );
		}	
		else 
		{
			switch (itemptr->type)
			{	
				case MTYPE_RADIOBUTTON:
					RadioButton_Draw( (menuradiobutton_s*)itemptr );
					break;

				case MTYPE_FIELD:
					MenuField_Draw( (menufield_s*)itemptr );
					break;
		
				case MTYPE_SLIDER:
					Slider_Draw( (menuslider_s*)itemptr );
					break;
 
				case MTYPE_SPINCONTROL:
					SpinControl_Draw( (menulist_s*)itemptr );
					break;
		
				case MTYPE_ACTION:
					Action_Draw( (menuaction_s*)itemptr );
					break;
		
				case MTYPE_BITMAP:
					Bitmap_Draw( (menubitmap_s*)itemptr );
					break;

				case MTYPE_TEXT:
					Text_Draw( (menutext_s*)itemptr );
					break;

				case MTYPE_SCROLLLIST:
					ScrollList_Draw( (menulist_s*)itemptr );
					break;
				
				case MTYPE_PTEXT:
					PText_Draw( (menutext_s*)itemptr );
					break;

				case MTYPE_BTEXT:
					BText_Draw( (menutext_s*)itemptr );
					break;

				default:
					trap_Error( va("Menu_Draw: unknown type %d", itemptr->type) );
			}
		}
#ifndef NDEBUG
		if( uis.debug ) {
			int	x;
			int	y;
			int	w;
			int	h;

			if( !( itemptr->flags & QMF_INACTIVE ) ) {
				x = itemptr->left;
				y = itemptr->top;
				w = itemptr->right - itemptr->left + 1;
				h =	itemptr->bottom - itemptr->top + 1;

				if (itemptr->flags & QMF_HASMOUSEFOCUS) {
					UI_DrawRect(x, y, w, h, colorYellow );
				}
				else {
					UI_DrawRect(x, y, w, h, colorWhite );
				}
			}
		}
#endif
	}

	itemptr = Menu_ItemAtCursor( menu );
	if ( itemptr && itemptr->statusbar)
		itemptr->statusbar( ( void * ) itemptr );
}

/*
=================
UI_RWA_ColorBarApply

RWA: set a color bar from the cursor x. Effects bars are spin controls
with 10 hue stops. Team Enemy Models color bars are sliders.
=================
*/
static menucommon_s *rwa_colorDrag;

static void UI_RWA_ColorBarApply( menucommon_s *item )
{
	int		old;
	int		stop;
	float	x;

	if ( !item || !( item->flags & QMF_RWA_COLORBAR ) ) {
		return;
	}

	if ( item->type == MTYPE_SPINCONTROL ) {
		menulist_s	*list = (menulist_s *)item;
		int			barLeft = item->x + 64;

		old = list->curvalue;
		stop = (int)( ( uis.cursorx - barLeft - 10 ) / 12.0f + 0.5f );
		if ( stop < 0 ) {
			stop = 0;
		} else if ( stop > 9 ) {
			stop = 9;
		}
		list->curvalue = stop;
		if ( list->curvalue != old && item->callback ) {
			item->callback( item, QM_ACTIVATED );
		}
		return;
	}

	if ( item->type == MTYPE_SLIDER ) {
		menuslider_s	*slider = (menuslider_s *)item;
		float			oldf = slider->curvalue;

		x = uis.cursorx - slider->generic.x - 2 * SMALLCHAR_WIDTH;
		if ( slider->width > 0 ) {
			slider->curvalue = ( x / (float)( slider->width - 3 * SMALLCHAR_WIDTH ) ) * ( slider->maxvalue - slider->minvalue ) + slider->minvalue;
		} else {
			slider->curvalue = ( x / (float)( SLIDER_RANGE * SMALLCHAR_WIDTH ) ) * ( slider->maxvalue - slider->minvalue ) + slider->minvalue;
		}
		if ( slider->curvalue < slider->minvalue ) {
			slider->curvalue = slider->minvalue;
		} else if ( slider->curvalue > slider->maxvalue ) {
			slider->curvalue = slider->maxvalue;
		}
		if ( slider->curvalue != oldf && item->callback ) {
			item->callback( item, QM_ACTIVATED );
		}
	}
}

/*
=================
UI_RWA_ColorBarPress
=================
*/
void UI_RWA_ColorBarPress( void )
{
	menucommon_s	*item;

	rwa_colorDrag = NULL;
	rwa_sliderDrag = NULL;
	if ( !uis.activemenu ) {
		return;
	}
	item = (menucommon_s *)Menu_ItemAtCursor( uis.activemenu );
	UI_RWA_SliderPress( item );
	if ( item && ( item->flags & QMF_RWA_COLORBAR ) && !( item->flags & ( QMF_GRAYED | QMF_INACTIVE | QMF_HIDDEN ) ) ) {
		rwa_colorDrag = item;
	}
}

/*
=================
UI_RWA_ColorBarDrag
=================
*/
void UI_RWA_ColorBarDrag( void )
{
	UI_RWA_SliderDrag();
	if ( !rwa_colorDrag ) {
		return;
	}
	if ( !trap_Key_IsDown( K_MOUSE1 ) ) {
		rwa_colorDrag = NULL;
		return;
	}
	UI_RWA_ColorBarApply( rwa_colorDrag );
}

/*
=================
UI_RWA_EffectsBarClick

RWA: if the cursor is on an Effects color bar, jump to that color.
Returns qtrue when the click was handled.
=================
*/
qboolean UI_RWA_EffectsBarClick( void )
{
	menucommon_s	*item;
	int				barLeft;

	if ( !uis.activemenu ) {
		return qfalse;
	}
	item = (menucommon_s *)Menu_ItemAtCursor( uis.activemenu );
	if ( !item || !( item->flags & QMF_RWA_COLORBAR ) || item->type != MTYPE_SPINCONTROL ) {
		return qfalse;
	}
	barLeft = item->x + 64;
	if ( uis.cursorx < barLeft || uis.cursorx > barLeft + 128 ) {
		return qfalse;
	}
	UI_RWA_ColorBarApply( item );
	rwa_colorDrag = item;
	return qtrue;
}

/*
=================
Menu_ItemAtCursor
=================
*/
void *Menu_ItemAtCursor( menuframework_s *m )
{
	if ( m->cursor < 0 || m->cursor >= m->nitems )
		return NULL;

	return m->items[m->cursor];
}

/*
=================
Menu_ActivateItem
=================
*/
sfxHandle_t Menu_ActivateItem( menuframework_s *s, menucommon_s* item ) {
	if ( item->callback ) {
		item->callback( item, QM_ACTIVATED );
		if( !( item->flags & QMF_SILENT ) ) {
			return menu_move_sound;
		}
	}

	return 0;
}

/*
=================
Menu_DefaultKey
=================
*/
sfxHandle_t Menu_DefaultKey( menuframework_s *m, int key )
{
	sfxHandle_t		sound = 0;
	menucommon_s	*item;
	int				cursor_prev;

	// RWA: game controller menu navigation (only when a key is not
	// being captured; the Controls menu handles that before it gets here)
	switch ( key )
	{
		case K_PAD0_A:			key = K_ENTER; break;
		case K_PAD0_B:
		case K_PAD0_START:		key = K_ESCAPE; break;
		case K_PAD0_DPAD_UP:
		case K_PAD0_LEFTSTICK_UP:	key = K_UPARROW; break;
		case K_PAD0_DPAD_DOWN:
		case K_PAD0_LEFTSTICK_DOWN:	key = K_DOWNARROW; break;
		case K_PAD0_DPAD_LEFT:
		case K_PAD0_LEFTSTICK_LEFT:	key = K_LEFTARROW; break;
		case K_PAD0_DPAD_RIGHT:
		case K_PAD0_LEFTSTICK_RIGHT:	key = K_RIGHTARROW; break;
	}

	// menu system keys
	switch ( key )
	{
		case K_MOUSE2:
		case K_ESCAPE:
			UI_PopMenu();
			return menu_out_sound;
	}

	if (!m || !m->nitems)
		return 0;

	// route key stimulus to widget
	item = Menu_ItemAtCursor( m );
	if (item && !(item->flags & (QMF_GRAYED|QMF_INACTIVE)))
	{
		switch (item->type)
		{
			case MTYPE_SPINCONTROL:
				sound = SpinControl_Key( (menulist_s*)item, key );
				break;

			case MTYPE_RADIOBUTTON:
				sound = RadioButton_Key( (menuradiobutton_s*)item, key );
				break;

			case MTYPE_SLIDER:
				sound = Slider_Key( (menuslider_s*)item, key );
				break;

			case MTYPE_SCROLLLIST:
				sound = ScrollList_Key( (menulist_s*)item, key );
				break;

			case MTYPE_FIELD:
				sound = MenuField_Key( (menufield_s*)item, &key );
				break;
		}

		if (sound) {
			// key was handled
			return sound;		
		}
	}

	// default handling
	switch ( key )
	{
#ifndef NDEBUG
		case K_F11:
			trap_Cmd_ExecuteText( EXEC_APPEND, "screenshot\n" );
			break;

		case K_F12:
			uis.debug ^= 1;
			break;
#endif
		case K_KP_UPARROW:
		case K_UPARROW:
			cursor_prev    = m->cursor;
			m->cursor_prev = m->cursor;
			m->cursor--;
			Menu_AdjustCursor( m, -1 );
			if ( cursor_prev != m->cursor ) {
				Menu_CursorMoved( m );
				sound = menu_move_sound;
			}
			break;

		case K_TAB:
		case K_KP_DOWNARROW:
		case K_DOWNARROW:
			cursor_prev    = m->cursor;
			m->cursor_prev = m->cursor;
			m->cursor++;
			Menu_AdjustCursor( m, 1 );
			if ( cursor_prev != m->cursor ) {
				Menu_CursorMoved( m );
				sound = menu_move_sound;
			}
			break;

		case K_MOUSE1:
		case K_MOUSE3:
			if (item)
				if ((item->flags & QMF_HASMOUSEFOCUS) && !(item->flags & (QMF_GRAYED|QMF_INACTIVE)))
					return (Menu_ActivateItem( m, item ));
			break;

		case K_JOY1:
		case K_JOY2:
		case K_JOY3:
		case K_JOY4:
		case K_AUX1:
		case K_AUX2:
		case K_AUX3:
		case K_AUX4:
		case K_AUX5:
		case K_AUX6:
		case K_AUX7:
		case K_AUX8:
		case K_AUX9:
		case K_AUX10:
		case K_AUX11:
		case K_AUX12:
		case K_AUX13:
		case K_AUX14:
		case K_AUX15:
		case K_AUX16:
		case K_KP_ENTER:
		case K_ENTER:
			if (item)
				if (!(item->flags & (QMF_MOUSEONLY|QMF_GRAYED|QMF_INACTIVE)))
					return (Menu_ActivateItem( m, item ));
			break;
	}

	return sound;
}

/*
=================
Menu_Cache
=================
*/
void Menu_Cache( void )
{
	uis.charset			= trap_R_RegisterShaderNoMip( "gfx/2d/bigchars" );
	uis.charsetProp		= trap_R_RegisterShaderNoMip( "menu/art/font1_prop.tga" );
	uis.charsetPropGlow	= trap_R_RegisterShaderNoMip( "menu/art/font1_prop_glo.tga" );
	uis.charsetPropB	= trap_R_RegisterShaderNoMip( "menu/art/font2_prop.tga" );
	{
		// RWA: rasterize Michroma at the real screen scale so menu text is not
		// a 64px atlas stretched up from the 640x480 virtual size.
		int pt = 64;
		float sc;
		if ( uis.glconfig.vidHeight > 0 ) {
			if ( uis.glconfig.vidWidth * 480 > uis.glconfig.vidHeight * 640 ) {
				sc = uis.glconfig.vidHeight * ( 1.0f / 480.0f );
			} else {
				sc = uis.glconfig.vidWidth * ( 1.0f / 640.0f );
			}
			pt = (int)( 64.0f * sc + 0.5f );
		}
		if ( pt < 64 ) {
			pt = 64;
		}
		if ( pt > 512 ) {
			pt = 512;
		}
		trap_R_RegisterFont( "fonts/michroma.ttf", pt, &uis.ttfFont );
	}
	uis.cursor          = trap_R_RegisterShaderNoMip( "menu/art/3_cursor2" );
	uis.rb_on           = trap_R_RegisterShaderNoMip( "menu/art/switch_on" );
	uis.rb_off          = trap_R_RegisterShaderNoMip( "menu/art/switch_off" );

	uis.whiteShader = trap_R_RegisterShaderNoMip( "white" );
	if ( uis.glconfig.hardwareType == GLHW_RAGEPRO ) {
		// the blend effect turns to shit with the normal 
		uis.menuBackShader	= trap_R_RegisterShaderNoMip( "menubackRagePro" );
	} else {
		uis.menuBackShader	= trap_R_RegisterShaderNoMip( "menuback" );
	}
	uis.menuBackNoLogoShader = trap_R_RegisterShaderNoMip( "menubacknologo" );
	// RWA: main menu background (assets/scripts/rwa_menuback.shader), 0 if it failed to load
	uis.rwaMenuBackShader = trap_R_RegisterShaderNoMip( "rwa_menuback" );
	// RWA: wordless background of the other full-screen menus, 0 if it failed to load
	uis.rwaMenuBackWordlessShader = trap_R_RegisterShaderNoMip( "rwa_menuback_wordless" );

	menu_in_sound	= trap_S_RegisterSound( "sound/misc/menu1.wav", qfalse );
	menu_move_sound	= trap_S_RegisterSound( "sound/misc/menu2.wav", qfalse );
	menu_out_sound	= trap_S_RegisterSound( "sound/misc/menu3.wav", qfalse );
	menu_buzz_sound	= trap_S_RegisterSound( "sound/misc/menu4.wav", qfalse );
	weaponChangeSound	= trap_S_RegisterSound( "sound/weapons/change.wav", qfalse );

	// need a nonzero sound, make an empty sound for this
	menu_null_sound = -1;

	sliderBar = trap_R_RegisterShaderNoMip( "menu/art/slider2" );
	sliderButton_0 = trap_R_RegisterShaderNoMip( "menu/art/sliderbutt_0" );
	sliderButton_1 = trap_R_RegisterShaderNoMip( "menu/art/sliderbutt_1" );
}
	
