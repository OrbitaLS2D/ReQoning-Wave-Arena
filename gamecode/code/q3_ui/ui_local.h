// Copyright (C) 1999-2000 Id Software, Inc.
//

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


#ifndef __UI_LOCAL_H__
#define __UI_LOCAL_H__

#include "../game/q_shared.h"
#include "../cgame/tr_types.h"
//NOTE: ui_public.h (formerly in code/ui, the removed Team Arena UI) now lives in q3_ui
// RWA: ui_public.h now lives in q3_ui (Team Arena ui folder removed)
#include "ui_public.h"
//redefine to old API version
#undef UI_API_VERSION
#define UI_API_VERSION	4
#include "keycodes.h"
#include "../game/bg_public.h"

typedef void (*voidfunc_f)(void);

// RWA: qagame/cgame are built with MISSIONPACK, these q3_ui menus are not.
// Mirror the Missionpack+ gametype numbers (bg_public.h) so the menus can
// offer One Flag CTF, Overload and Harvester without pulling in the TA UI.
#ifndef MISSIONPACK
#define GT_1FCTF		(GT_CTF + 1)
#define GT_OBELISK		(GT_CTF + 2)
#define GT_HARVESTER	(GT_CTF + 3)
#define RWA_GT_MAX		(GT_CTF + 4)
#else
#define RWA_GT_MAX		GT_MAX_GAME_TYPE
#endif

// RWA: gametypes that use capturelimit instead of fraglimit
#define RWA_GT_CAPTURELIMITED(gt)	((gt) >= GT_CTF)

// HypoThermia: UIE version string
#define UIE_VERSION "v1.0" 

// model screen position
#define PLAYERMODEL_X 360
#define PLAYERMODEL_Y  -40
#define PLAYERMODEL_WIDTH 32*10
#define PLAYERMODEL_HEIGHT 56*10
#define PLAYERMODEL_TEXTHEIGHT  370

// status bar text buffer
#define MAX_STATUSBAR_TEXT 64
#define STATUSBAR_FADETIME 1500

// map lists
#define MAX_MAPS_LIST 512




//
// ui_main.c
//


#define EXTERN_UI_CVAR
	#include "ui_cvar.h"
#undef EXTERN_UI_CVAR

extern vmCvar_t	ui_ffa_fraglimit;
extern vmCvar_t	ui_ffa_timelimit;

extern vmCvar_t	ui_tourney_fraglimit;
extern vmCvar_t	ui_tourney_timelimit;

extern vmCvar_t	ui_team_fraglimit;
extern vmCvar_t	ui_team_timelimit;
extern vmCvar_t	ui_team_friendly;

extern vmCvar_t	ui_ctf_capturelimit;
extern vmCvar_t	ui_ctf_timelimit;
extern vmCvar_t	ui_ctf_friendly;

extern vmCvar_t	ui_arenasFile;
extern vmCvar_t	ui_botsFile;
extern vmCvar_t	ui_spVideos;	// RWA: still used by the Cinematics menu
// RWA: ui_spScores1-5, ui_spAwards and ui_spSelection removed with the Single Player menus
extern vmCvar_t	ui_botSkill;


extern vmCvar_t	ui_browserMaster;
extern vmCvar_t	ui_browserGameType;
extern vmCvar_t	ui_browserSortKey;
extern vmCvar_t	ui_browserShowFull;
extern vmCvar_t	ui_browserShowEmpty;

extern vmCvar_t	ui_brassTime;
extern vmCvar_t	ui_drawCrosshair;
extern vmCvar_t	ui_drawCrosshairNames;
extern vmCvar_t	ui_marks;

extern vmCvar_t	ui_server1;
extern vmCvar_t	ui_server2;
extern vmCvar_t	ui_server3;
extern vmCvar_t	ui_server4;
extern vmCvar_t	ui_server5;
extern vmCvar_t	ui_server6;
extern vmCvar_t	ui_server7;
extern vmCvar_t	ui_server8;
extern vmCvar_t	ui_server9;
extern vmCvar_t	ui_server10;
extern vmCvar_t	ui_server11;
extern vmCvar_t	ui_server12;
extern vmCvar_t	ui_server13;
extern vmCvar_t	ui_server14;
extern vmCvar_t	ui_server15;
extern vmCvar_t	ui_server16;


extern vmCvar_t	uie_animsfx;
extern vmCvar_t	uie_mapicons;
extern vmCvar_t	uie_autoclosebotmenu;
extern vmCvar_t	uie_ingame_dynamicmenu;

qboolean UI_IsValidCvar(const char* cvar);


//
// ui_qmenu.c
//

#define RCOLUMN_OFFSET			( BIGCHAR_WIDTH )
#define LCOLUMN_OFFSET			(-BIGCHAR_WIDTH )

#define SLIDER_RANGE			10
#define	MAX_EDIT_LINE			256

#define MAX_MENUDEPTH			8
#define MAX_MENUITEMS			96

#define MTYPE_NULL				0
#define MTYPE_SLIDER			1	
#define MTYPE_ACTION			2
#define MTYPE_SPINCONTROL		3
#define MTYPE_FIELD				4
#define MTYPE_RADIOBUTTON		5
#define MTYPE_BITMAP			6	
#define MTYPE_TEXT				7
#define MTYPE_SCROLLLIST		8
#define MTYPE_PTEXT				9
#define MTYPE_BTEXT				10

#define QMF_BLINK				0x00000001u // RWA: u suffix
#define QMF_SMALLFONT			0x00000002u // RWA: u suffix
#define QMF_LEFT_JUSTIFY		0x00000004u // RWA: u suffix
#define QMF_CENTER_JUSTIFY		0x00000008u // RWA: u suffix
#define QMF_RIGHT_JUSTIFY		0x00000010u // RWA: u suffix
#define QMF_NUMBERSONLY			0x00000020u	// edit field is only numbers // RWA: u suffix
#define QMF_HIGHLIGHT			0x00000040u // RWA: u suffix
#define QMF_HIGHLIGHT_IF_FOCUS	0x00000080u	// steady focus // RWA: u suffix
#define QMF_PULSEIFFOCUS		0x00000100u	// pulse if focus // RWA: u suffix
#define QMF_HASMOUSEFOCUS		0x00000200u // RWA: u suffix
#define QMF_NOONOFFTEXT			0x00000400u // RWA: u suffix
#define QMF_MOUSEONLY			0x00000800u	// only mouse input allowed // RWA: u suffix
#define QMF_HIDDEN				0x00001000u	// skips drawing // RWA: u suffix
#define QMF_GRAYED				0x00002000u	// grays and disables // RWA: u suffix
#define QMF_INACTIVE			0x00004000u	// disables any input // RWA: u suffix
#define QMF_NODEFAULTINIT		0x00008000u	// skip default initialization // RWA: u suffix
#define QMF_OWNERDRAW			0x00010000u // RWA: u suffix
#define QMF_PULSE				0x00020000u // RWA: u suffix
#define QMF_LOWERCASE			0x00040000u	// edit field is all lower case // RWA: u suffix
#define QMF_UPPERCASE			0x00080000u	// edit field is all upper case // RWA: u suffix
#define QMF_SILENT				0x00100000u // RWA: u suffix
#define QMF_RWA_COLALIGN		0x00200000u	// RWA: System page: label left at rwaLabelX, option right edge at rwaRight
#define QMF_RWA_CYCLER			0x00400000u	// RWA: Preferences: multi-choice value as plain right-aligned text
#define QMF_RWA_COLORBAR		0x00800000u	// RWA: color bar that jumps to the clicked color and follows a mouse drag
#define QMF_RWA_DRAGSLIDER	0x01000000u	// RWA: original-looking slider that can be dragged
#define QMF_RWA_COMPACT		0x02000000u	// RWA: smaller font and widgets fitted to the row
#define UI_MenuFont(flags)	( UI_SMALLFONT + ( ( (flags) & QMF_RWA_COMPACT ) != 0 ) * ( UI_TINYFONT - UI_SMALLFONT ) )

// callback notifications
#define QM_GOTFOCUS				1
#define QM_LOSTFOCUS			2
#define QM_ACTIVATED			3

// control event handler
typedef void (*callbackFunc)(void* self, int event);


typedef struct _tag_menuframework
{
	int	cursor;
	int cursor_prev;

	int	nitems;
	void *items[MAX_MENUITEMS];

	void (*draw) (void);
	sfxHandle_t (*key) (int key);

	qboolean	wrapAround;
	qboolean	fullscreen;
	qboolean	showlogo;
} menuframework_s;

typedef struct
{
	int type;
	const char *name;
	int	id;
	int x, y;
	int left;
	int	top;
	int	right;
	int	bottom;
	menuframework_s *parent;
	int menuPosition;
	unsigned flags;

	void (*callback)( void *self, int event );
	void (*statusbar)( void *self );
	void (*ownerdraw)( void *self );
	void (*dblclick)( void *self );
	int		rwaLabelX;		// RWA: QMF_RWA_COLALIGN label left
	int		rwaRight;		// RWA: QMF_RWA_COLALIGN option right edge
	int		rwaBoxW;		// RWA: QMF_RWA_CYCLER box width
	const char	*help;		// RWA: hover tooltip text, NULL = none
} menucommon_s;

typedef struct {
	int		cursor;
	int		scroll;
	int		widthInChars;
	char	buffer[MAX_EDIT_LINE];
	int		maxchars;
	qboolean skipKey; // skip single key event
} mfield_t;

typedef struct
{
	menucommon_s	generic;
	mfield_t		field;
} menufield_s;

typedef struct 
{
	menucommon_s generic;

	float minvalue;
	float maxvalue;
	float curvalue;

	float range;
	int		width;		// RWA: slider bar width in virtual units; 0 = default 96
} menuslider_s;

typedef struct
{
	menucommon_s generic;

	int	oldvalue;
	int curvalue;
	int	numitems;
	int	top;
	int	scroll;
	int mouse1time;
		
	const char **itemnames;

	int width;
	int height;
	int	columns;
	int	seperation;
} menulist_s;

typedef struct
{
	menucommon_s generic;
} menuaction_s;

typedef struct
{
	menucommon_s generic;
	int curvalue;
} menuradiobutton_s;

typedef struct
{
	menucommon_s	generic;
	char*			focuspic;	
	char*			errorpic;
	qhandle_t		shader;
	qhandle_t		focusshader;
	int				width;
	int				height;
	float*			focuscolor;
} menubitmap_s;

typedef struct
{
	menucommon_s	generic;
	char*			string;
	int				style;
	float*			color;
} menutext_s;

extern void			Menu_Cache( void );
extern void			Menu_Focus( menucommon_s *m );
extern void			Menu_AddItem( menuframework_s *menu, void *item );
extern void			Menu_AdjustCursor( menuframework_s *menu, int dir );
extern void			Menu_Draw( menuframework_s *menu );
extern void			*Menu_ItemAtCursor( menuframework_s *m );
void				UI_RWA_ColorBarDrag( void );	// RWA: follow a held mouse on a color bar
void				UI_RWA_ColorBarPress( void );	// RWA: start a color-bar drag
void				UI_RWA_SliderRelease( void );	// RWA: end a System slider drag
qboolean			UI_RWA_EffectsBarClick( void );	// RWA: jump an Effects bar to the clicked color
extern sfxHandle_t	Menu_ActivateItem( menuframework_s *s, menucommon_s* item );
extern void			Menu_SetCursor( menuframework_s *s, int cursor );
extern void			Menu_SetCursorToItem( menuframework_s *m, void* ptr );
extern sfxHandle_t	Menu_DefaultKey( menuframework_s *s, int key );
extern void			Bitmap_Init( menubitmap_s *b );
extern void			Bitmap_Draw( menubitmap_s *b );
extern void			ScrollList_Draw( menulist_s *l );
extern sfxHandle_t	ScrollList_Key( menulist_s *l, int key );
extern sfxHandle_t	menu_in_sound;
extern sfxHandle_t	menu_move_sound;
extern sfxHandle_t	menu_out_sound;
extern sfxHandle_t	menu_buzz_sound;
extern sfxHandle_t	menu_null_sound;
extern sfxHandle_t	weaponChangeSound;
extern vec4_t		menu_text_color;
extern vec4_t		menu_grayed_color;
extern vec4_t		menu_dark_color;
extern vec4_t		menu_highlight_color;
extern vec4_t		menu_red_color;
extern vec4_t		menu_black_color;
extern vec4_t		menu_dim_color;
extern vec4_t		color_black;
extern vec4_t		color_white;
extern vec4_t		color_yellow;
extern vec4_t		color_blue;
extern vec4_t		color_orange;
extern vec4_t		color_red;
// RWA: RWA menu theme color
extern vec4_t		color_menu;
extern vec4_t		color_menu_focus;
extern vec4_t		color_dim;
extern vec4_t		name_color;
extern vec4_t		list_color;
extern vec4_t		listbar_color;
extern vec4_t		pulse_color;
extern vec4_t		text_color_disabled;
extern vec4_t		text_color_normal;
extern vec4_t		text_color_highlight;

extern void PText_Init( menutext_s *b );
extern void	ScrollList_Init( menulist_s *l );

// RWA: ui_medalNames/ui_medalPicNames/ui_medalSounds removed with the Single Player menus

//
// ui_main.c
//
extern void UI_VideoCheck( int time );

//
// ui_mfield.c
//
extern void			MField_Clear( mfield_t *edit );
extern void			MField_KeyDownEvent( mfield_t *edit, int key );
extern void			MField_CharEvent( mfield_t *edit, int ch );
extern void			MField_Draw( mfield_t *edit, int x, int y, int style, vec4_t color );
extern void			MenuField_Init( menufield_s* m );
extern void			MenuField_Draw( menufield_s *f );
extern sfxHandle_t	MenuField_Key( menufield_s* m, int* key );

//
// ui_credits.c
//
extern void UI_CreditMenu( void );

//
// ui_ingame.c
//
extern int UI_CurrentPlayerTeam( void );
extern void InGame_Cache( void );
extern void UI_InGameMenu(void);
extern void UI_DynamicMenuCache(void);
extern void UI_BotCommandMenu_f( void );

//
// ui_confirm.c
//
extern void ConfirmMenu_Cache( void );
extern void UI_ConfirmMenu( const char *question, void (*draw)( void ), void (*action)( qboolean result ) );
extern void UI_ConfirmMenu_Style( const char *question, int style, void (*draw)( void ), void (*action)( qboolean result ) );
extern void UI_Message( const char **lines );

//
// ui_setup.c
//
extern void UI_SetupMenu_Cache( void );
extern void UI_SetupMenu(void);

// RWA: ui_teamenemymodels.c
extern void UI_TeamEnemyModels_Cache( void );
extern void UI_TeamEnemyModelsMenu( void );

//
// ui_team.c
//
extern void UI_TeamMainMenu( void );
extern void TeamMain_Cache( void );

//
// ui_connect.c
//
extern void UI_DrawConnectScreen( qboolean overlay );

//
// ui_controls2.c
//
extern void UI_ControlsMenu( void );
extern void Controls_Cache( void );

//
// ui_demo2.c
//
extern void UI_DemosMenu( void );
extern void Demos_Cache( void );

//
// ui_cinematics.c
//
extern void UI_CinematicsMenu( void );
extern void UI_CinematicsMenu_f( void );
extern void UI_CinematicsMenu_Cache( void );

//
// ui_mods.c
//
// RWA: ui_mods.c is not built; no Mods menu

//
// ui_playermodel.c
//
#define LOW_MEMORY			(5 * 1024 * 1024)

extern void UI_PlayerModelMenu( void );
extern void PlayerModel_Cache( void );

//
// ui_playersettings.c
//
extern void UI_PlayerSettingsMenu( void );
extern void PlayerSettings_Cache( void );

//
// ui_preferences.c
//
extern void UI_PreferencesMenu( void );
extern void Preferences_Cache( void );

//
// ui_specifyserver.c
//
extern void UI_SpecifyServerMenu( void );
extern void SpecifyServer_Cache( void );

//
// ui_servers2.c
//
#define MAX_FAVORITESERVERS 16

extern void UI_ArenaServersMenu( void );
extern void ArenaServers_Cache( void );

//
// ui_startserver.c group of files
//
extern void UI_StartServerMenu( qboolean multiplayer );
extern void StartServer_Cache( void );
extern void ServerOptions_Cache( void );
extern void UI_BotSelect( char *bot );
extern void UI_BotSelect_Cache( void );
extern int Clamp_Random(int range);
extern void UI_ServerPlayerIcon( const char *modelAndSkin, char *iconName, int iconNameMaxSize );
extern void UIE_InGame_EnabledItems(void);
extern void UIE_StartServer_RegisterDisableCvars(qboolean init);
extern const char* UIE_DefaultIconFromGameType(int gametype);



//
// ui_serverinfo.c
//
extern void UI_ServerInfoMenu( void );
extern void ServerInfo_Cache( void );

//
// ui_video.c
//
extern void UI_GraphicsOptionsMenu( void );
extern void GraphicsOptions_Cache( void );
extern void DriverInfo_Cache( void );

//
// ui_players.c
//

//FIXME ripped from cg_local.h
typedef struct {
	int			oldFrame;
	int			oldFrameTime;		// time when ->oldFrame was exactly on

	int			frame;
	int			frameTime;			// time when ->frame will be exactly on

	float		backlerp;

	float		yawAngle;
	qboolean	yawing;
	float		pitchAngle;
	qboolean	pitching;

	int			animationNumber;	// may include ANIM_TOGGLEBIT
	animation_t	*animation;
	int			animationTime;		// time when the first frame of the animation will be exact
} lerpFrame_t;

typedef struct {
	// model info
	qhandle_t		legsModel;
	qhandle_t		legsSkin;
	lerpFrame_t		legs;

	qhandle_t		torsoModel;
	qhandle_t		torsoSkin;
	lerpFrame_t		torso;

	qhandle_t		headModel;
	qhandle_t		headSkin;

	animation_t		animations[MAX_ANIMATIONS];

	qhandle_t		weaponModel;
	qhandle_t		barrelModel;
	qhandle_t		flashModel;
	vec3_t			flashDlightColor;
	int				muzzleFlashTime;
	int				humTimer;
	int				delayFireTimer;

	// currently in use drawing parms
	vec3_t			viewAngles;
	vec3_t			moveAngles;
	weapon_t		currentWeapon;
	int				legsAnim;
	int				torsoAnim;

	// animation vars
	weapon_t		weapon;
	weapon_t		lastWeapon;
	weapon_t		pendingWeapon;
	int				weaponTimer;
	int				pendingLegsAnim;
	int				torsoAnimationTimer;

	int				pendingTorsoAnim;
	int				legsAnimationTimer;

	qboolean		chat;
	qboolean		newModel;

	qboolean		barrelSpinning;
	float			barrelAngle;
	int				barrelTime;

	int				realWeapon;

	int 			oldFrame;
} playerInfo_t;


#define ANIM_IDLE		1
#define ANIM_RUN		2
#define ANIM_WALK		3
#define ANIM_BACK		4
#define ANIM_JUMP		5
#define ANIM_CROUCH		6
#define ANIM_STEPLEFT	7
#define ANIM_STEPRIGHT	8
#define ANIM_TURNLEFT	9
#define ANIM_TURNRIGHT	10
#define ANIM_LOOKUP		11
#define ANIM_LOOKDOWN	12
#define ANIM_WEAPON1	13
#define ANIM_WEAPON2	14
#define ANIM_WEAPON3	15
#define ANIM_WEAPON4	16
#define ANIM_WEAPON5	17
#define ANIM_WEAPON6	18
#define ANIM_WEAPON7	19
#define ANIM_WEAPON8	20
#define ANIM_WEAPON9	21
#define ANIM_WEAPON10	22
#define ANIM_ATTACK		23
#define ANIM_GESTURE	24
#define ANIM_DIE		25
#define ANIM_DIE2		26
#define ANIM_DIE3		27
#define ANIM_SWIM		28

// ANIM_CHAT should always be the last animation value
#define ANIM_CHAT		29

#define ANIM_MAX (ANIM_CHAT + 1)

#define MAX_RECENT_ANIMS 10
#define MODELNAME_BUFFER MAX_QPATH



typedef struct {
	menubitmap_s stop;
	menubitmap_s pause;
	menubitmap_s left;
	menubitmap_s right;

	float yaw;
	int rotate;
	qboolean paused;

	qboolean useSpin;
} modelRotate_t;



typedef struct {
	playerInfo_t player;
	char modelskin[MODELNAME_BUFFER];
	char headskin[MODELNAME_BUFFER];	// head model for 1.27
	char team_modelskin[MODELNAME_BUFFER];	// team model
	char team_headskin[MODELNAME_BUFFER];	// team head for 1.27
	menubitmap_s bitmap;

	modelRotate_t spin;

	int anim;
	int playerLegs;
	int playerTorso;
	int playerWeapon;
	qboolean playerChat;
	vec3_t viewangles;
	vec3_t moveangles;

	int cursorx;
	int cursory;
	int NextIdleAnimTime;
	qboolean bDoingIdleAnim;
	int recent_anims[MAX_RECENT_ANIMS];
	int recent_anims_index;
	int current_weapon;
	int shotsRemaining;
	int nextFireTime;

	qboolean bUnknownModel;
	qboolean bUnknownHeadModel;
	qboolean bNoIdleAnim;
	qboolean bNoAutoUpdate;
	qboolean bForceUpdate;
	qboolean allowCursorFire;
	qboolean useCustomColor;	// RWA: optional preview tint
	byte customRGBA[4];		// RWA: RGBA tint when useCustomColor is set
} modelAnim_t;


// these enums are used in several places
// and match the items on drawmodel_list[]
enum {
	DRAWMODEL_DM,
	DRAWMODEL_TEAM
};


typedef void (*callbackOwnerDraw)(void* self);

// finally: function declarations
//extern void UI_DrawPlayer( float x, float y, float w, float h, playerInfo_t *pi, int time );
//extern void UI_PlayerInfo_SetInfo( playerInfo_t *pi, int legsAnim, int torsoAnim, vec3_t viewAngles, vec3_t moveAngles, weapon_t weaponNum, qboolean chat );

extern void UIE_PlayerInfo_ChangeTimedAnimation( modelAnim_t* m, int anim);
extern void UIE_PlayerInfo_ChangeAnimation( modelAnim_t* m, int anim);
extern void UIE_PlayerInfo_InitModel(modelAnim_t* m);
extern void UIE_PlayerInfo_AnimateModel( modelAnim_t* m);

extern const char* UIE_ModelName( const char* modelname );
extern const char* UIE_ModelSkin( const char* modelname );

extern void UIE_PlayerInfo_DrawTeamModel( modelAnim_t* m, qboolean teamModel );
extern qboolean UIE_PlayerInfo_IsTeamModel( void );

// spin/rotate controls
extern void PlayerInfo_ModelSpinEvent( modelRotate_t* rm, int id);
extern void UIE_PlayerInfo_InitRotateModel(menuframework_s* mf, modelRotate_t* rm, callbackFunc event_handler, int x, int y);

//
// ui_atoms.c
//
typedef struct {
	int					frametime;
	int					realtime;
	float				cursorx;
	float				cursory;
	int					menusp;
	menuframework_s*	activemenu;
	menuframework_s*	stack[MAX_MENUDEPTH];
	glconfig_t			glconfig;
	qboolean			debug;
	qhandle_t			whiteShader;
	qhandle_t			menuBackShader;
	qhandle_t			menuBackNoLogoShader;
	qhandle_t			rwaMenuBackShader;	// RWA: 16:9 main menu art, 0 if missing
	qhandle_t			rwaMenuBackWordlessShader;	// RWA: wordless art behind the other full-screen menus, 0 if missing
	qhandle_t			charset;
	qhandle_t			charsetProp;
	qhandle_t			charsetPropGlow;
	qhandle_t			charsetPropB;
	fontInfo_t			ttfFont;		// RWA: Michroma TrueType font
	qhandle_t			cursor;
	qhandle_t			rb_on;
	qhandle_t			rb_off;

	float				scale;
	float				biasX;
	float				biasY;

	float				cursorScaleR;		// clamped 1/scale for mouse

	float				screenXmin;
	float				screenXmax;

	float				screenYmin;
	float				screenYmax;

	qboolean			demoversion;
	qboolean			firstdraw;
	int					lastVideoCheck;
} uiStatic_t;

// RWA: ui_rwa.c, shared look of the RWA menus
#define RWA_LAYOUT_MAXW		853.333f	// RWA: 16:9 at 480 virtual lines
#define RWA_SECTION_H		20			// RWA: section header height
extern vec4_t		rwa_panelFill;
extern vec4_t		rwa_panelEdge;
extern vec4_t		rwa_headerColor;
extern vec4_t		rwa_hintColor;
float	UI_RWA_Width( void );
float	UI_RWA_Left( void );
void	UI_RWA_DrawPanel( float x, float y, float w, float h );
void	UI_RWA_DrawRowShade( float x, float y, float w, float h );
void	UI_RWA_DrawBanner( const char *title );
void	UI_RWA_DrawSection( float x, float y, float w, const char *title );
void	UI_RWA_DrawSettingsSection( float x, float y, float w, const char *title );
extern void			UI_CreditsMenu( void );	// RWA: Credits from the main menu (Esc goes back)
extern void			UI_PracticeMenu( void );	// RWA: ui_practice.c, mode grid + bot skill
extern void			UI_PracticeMenu_Cache( void );	// RWA
extern void			UI_PracticeRestorePool( void );	// RWA: undo the Practice pool settings on Leave Arena
extern void			UI_PracticeInGameMenu( void );	// RWA: ui_ingame.c, the Esc menu in a Practice game

// RWA: option tables (ui_rwa.c), used by Preferences and System
#define PT_SECTION				0		// section header
#define PT_RADIO				1		// on/off
#define PT_LIST					2		// choice list
#define PT_SLIDER				3		// slider, cvar = position * scale
#define PT_FIELD				4		// number field
#define PT_CROSSHAIR			5		// crosshair picker (max = number of crosshairs)

#define PF_INVERT				1		// radio: on writes 0 (e.g. r_fastsky)	// RWA: was cg_noVoiceChats
#define PF_RESET				2		// radio: on resets the cvar to its default, off writes 0
#define PF_KEEPSIGN				4		// list: keep a negative cvar negative (cg_drawWeaponSelect)
#define PF_FLOAT				8		// field: allow a decimal point
#define PF_SNDRESTART			16		// run snd_restart after a change
#define PF_APPLY				32		// written only by the page's Apply (needs vid_restart)
#define PF_STRING				64		// RWA: list stores a string cvar (cg_damagePlum)
#define PF_SECONDS				128		// RWA: field shows seconds, cvar stays milliseconds

typedef struct {
	int			type;
	int			column;
	const char	*label;
	const char	*cvar;
	const char	**names;		// PT_LIST
	const int	*values;		// PT_LIST: cvar value of each name (NULL = index)
	float		min, max;		// PT_SLIDER: positions; PT_FIELD: allowed range
	float		scale;			// PT_SLIDER: cvar = position * scale; PT_FIELD: width in chars
	int			flags;
	const char	*status;		// status bar help
} rwaOption_t;

typedef struct {
	menuradiobutton_s	radio;
	menulist_s			list;
	menuslider_s		slider;
	menufield_s			field;
	int					x, y;		// control x (labels end left of it), row y
	int					page;
	int					loaded;		// RWA: value when the page opened (PF_APPLY change check)
} rwaOptionWidget_t;

menucommon_s	*UI_RWA_OptionCommon( const rwaOption_t *o, rwaOptionWidget_t *w );
void	UI_RWA_OptionSetup( const rwaOption_t *o, rwaOptionWidget_t *w, int id, void (*callback)( void *, int ), void (*statusbar)( void * ) );
void	UI_RWA_OptionLoad( const rwaOption_t *o, rwaOptionWidget_t *w );
void	UI_RWA_OptionStore( const rwaOption_t *o, rwaOptionWidget_t *w );
int		UI_RWA_OptionValue( const rwaOption_t *o, rwaOptionWidget_t *w );
void	UI_RWA_OptionDrawValue( const rwaOption_t *o, rwaOptionWidget_t *w );
void	UI_RWA_DrawCycler( int labelX, int right, int y, const char *label, const char *value, int boxW, int style, float *color );	// RWA: Preferences multi-choice value
void	UI_RWA_TooltipMoved( void );	// RWA: hover help
void	UI_RWA_TooltipKey( void );	// RWA
void	UI_RWA_DrawTooltip( void );	// RWA


extern void			UI_Init( void );
extern void			UI_Shutdown( void );
extern void			UI_KeyEvent( int key, int down );
extern void			UI_MouseEvent( int dx, int dy );
extern void			UI_Refresh( int realtime );
extern qboolean		UI_ConsoleCommand( int realTime );
extern float		UI_ClampCvar( float min, float max, float value );
extern void			UI_DrawNamedPic( float x, float y, float width, float height, const char *picname );
extern void			UI_DrawHandlePic( float x, float y, float w, float h, qhandle_t hShader );
extern void			UI_FillRect( float x, float y, float width, float height, const float *color );
extern void			UI_DrawRect( float x, float y, float width, float height, const float *color );
extern void			UI_UpdateScreen( void );
extern void			UI_SetColor( const float *rgba );
extern void			UI_LerpColor(vec4_t a, vec4_t b, vec4_t c, float t);
extern void			UI_DrawBannerString( int x, int y, const char* str, int style, vec4_t color );
extern float		UI_ProportionalSizeScale( int style );
extern void			UI_DrawProportionalString( int x, int y, const char* str, int style, vec4_t color );
extern void			UI_DrawProportionalString_AutoWrapped( int x, int ystart, int xmax, int ystep, const char* str, int style, vec4_t color );
extern int			UI_ProportionalStringWidth( const char* str );
extern void			UI_DrawString( int x, int y, const char* str, int style, vec4_t color );
extern void			UI_DrawChar( int x, int y, int ch, int style, vec4_t color );
extern int			UI_StringWidthN( const char *str, int maxChars, int style );	// RWA: TrueType edit field width
extern void			UI_DrawSwitchString( int px, float py, int pw, int ph, const char *str, qboolean on, vec4_t color );
extern int			UI_SizedStringWidth( const char *str, float fontH );	// RWA
extern void			UI_DrawCenteredSizedString( int x, int y, int boxH, float fontH, const char *str, vec4_t color );	// RWA
extern qboolean 	UI_CursorInRect (int x, int y, int width, int height);
extern void			UI_AdjustFrom640( float *x, float *y, float *w, float *h );
extern void			UI_DrawTextBox (int x, int y, int width, int lines);
extern qboolean		UI_IsFullscreen( void );
extern void			UI_SetActiveMenu( uiMenuCommand_t menu );
extern void			UI_PushMenu ( menuframework_s *menu );
extern void			UI_PopMenu (void);
extern void			UI_ForceMenuOff (void);
extern char			*UI_Argv( int arg );
extern char			*UI_Cvar_VariableString( const char *var_name );
extern void			UI_Refresh( int time );
extern void			UI_StartDemoLoop( void );
extern qboolean		m_entersound;
extern uiStatic_t	uis;

// RWA: Single Player menus (ui_spLevel.c, ui_spArena.c, ui_spPostgame.c, ui_spSkill.c) removed

//
// ui_syscalls.c
//
void			trap_Print( const char *string );
void			trap_Error( const char *string );
int				trap_Milliseconds( void );
void			trap_Cvar_Register( vmCvar_t *vmCvar, const char *varName, const char *defaultValue, int flags );
void			trap_Cvar_Update( vmCvar_t *vmCvar );
void			trap_Cvar_Set( const char *var_name, const char *value );
float			trap_Cvar_VariableValue( const char *var_name );
void			trap_Cvar_VariableStringBuffer( const char *var_name, char *buffer, int bufsize );
void			trap_Cvar_SetValue( const char *var_name, float value );
void			trap_Cvar_Reset( const char *name );
void			trap_Cvar_Create( const char *var_name, const char *var_value, int flags );
void			trap_Cvar_InfoStringBuffer( int bit, char *buffer, int bufsize );
int				trap_Argc( void );
void			trap_Argv( int n, char *buffer, int bufferLength );
void			trap_Cmd_ExecuteText( int exec_when, const char *text );	// don't use EXEC_NOW!
int				trap_FS_FOpenFile( const char *qpath, fileHandle_t *f, fsMode_t mode );
void			trap_FS_Read( void *buffer, int len, fileHandle_t f );
void			trap_FS_Write( const void *buffer, int len, fileHandle_t f );
void			trap_FS_FCloseFile( fileHandle_t f );
int				trap_FS_GetFileList(  const char *path, const char *extension, char *listbuf, int bufsize );
int				trap_FS_Seek( fileHandle_t f, long offset, fsOrigin_t origin );
qhandle_t		trap_R_RegisterModel( const char *name );
qhandle_t		trap_R_RegisterSkin( const char *name );
qhandle_t		trap_R_RegisterShaderNoMip( const char *name );
void			trap_R_RegisterFont( const char *fontName, int pointSize, fontInfo_t *font );	// RWA: TrueType
void			trap_R_ClearScene( void );
void			trap_R_AddRefEntityToScene( const refEntity_t *re );
void			trap_R_AddPolyToScene( qhandle_t hShader , int numVerts, const polyVert_t *verts );
void			trap_R_AddLightToScene( const vec3_t org, float intensity, float r, float g, float b );
void			trap_R_RenderScene( const refdef_t *fd );
void			trap_R_SetColor( const float *rgba );
void			trap_R_DrawStretchPic( float x, float y, float w, float h, float s1, float t1, float s2, float t2, qhandle_t hShader );
void			trap_UpdateScreen( void );
int				trap_CM_LerpTag( orientation_t *tag, clipHandle_t mod, int startFrame, int endFrame, float frac, const char *tagName );
void			trap_S_StartLocalSound( sfxHandle_t sfx, int channelNum );
sfxHandle_t	trap_S_RegisterSound( const char *sample, qboolean compressed );
void			trap_Key_KeynumToStringBuf( int keynum, char *buf, int buflen );
void			trap_Key_GetBindingBuf( int keynum, char *buf, int buflen );
void			trap_Key_SetBinding( int keynum, const char *binding );
qboolean		trap_Key_IsDown( int keynum );
qboolean		trap_Key_GetOverstrikeMode( void );
void			trap_Key_SetOverstrikeMode( qboolean state );
void			trap_Key_ClearStates( void );
int				trap_Key_GetCatcher( void );
void			trap_Key_SetCatcher( int catcher );
void			trap_GetClipboardData( char *buf, int bufsize );
void			trap_GetClientState( uiClientState_t *state );
void			trap_GetGlconfig( glconfig_t *glconfig );
int				trap_GetConfigString( int index, char* buff, int buffsize );
int				trap_LAN_GetServerCount( int source );
void			trap_LAN_GetServerAddressString( int source, int n, char *buf, int buflen );
void			trap_LAN_GetServerInfo( int source, int n, char *buf, int buflen );
int				trap_LAN_GetPingQueueCount( void );
void			trap_LAN_SaveCachedServers( void );
void			trap_LAN_LoadCachedServers( void );
int				trap_LAN_ServerStatus( const char *serverAddress, char *serverStatus, int maxLen );
void			trap_LAN_ClearPing( int n );
void			trap_LAN_GetPing( int n, char *buf, int buflen, int *pingtime );
void			trap_LAN_GetPingInfo( int n, char *buf, int buflen );
int				trap_MemoryRemaining( void );

//
// ui_addbots.c
//
void UI_AddBots_Cache( void );
void UI_AddBotsMenu( void );

//
// ui_removebots.c
//
enum {
	RBM_KICKBOT,
	RBM_CALLVOTEKICK,
	RBM_CALLVOTELEADER
};

void UI_RemoveBots_Cache( void );
void UI_RemoveBotsMenu( int menutype );

//
// ui_loadconfig.c
//
typedef qboolean (*configCallback)(const char* filename);

void LoadConfig_SetStatusText(const char* text);
void UI_LoadConfig_Cache( void );
void UI_LoadConfigMenu( void );
void UI_SaveConfigMenu( void );
void UI_ConfigMenu(const char* title, qboolean load, configCallback handler);

//
// ui_display.c
//
void UI_DisplayOptionsMenu_Cache( void );
void UI_DisplayOptionsMenu( void );

//
// ui_sound.c
//
void UI_SoundOptionsMenu_Cache( void );
void UI_SoundOptionsMenu( void );

//
// ui_network.c
//
void UI_NetworkOptionsMenu_Cache( void );
void UI_NetworkOptionsMenu( void );



//
// ui_menu.c
//

extern vec4_t		color_translucent;


extern void MainMenu_Cache( void );
extern void UI_MainMenu(void);
extern void UI_RegisterCvars( void );
extern void UI_UpdateCvars( void );

// RWA: cnq3-style help extension syscalls
#ifdef Q3_VM
extern qboolean (*trap_GetValue)( char *value, int valueSize, const char *key );
extern void (*trap_Cvar_SetHelp)( const char *var_name, const char *help );
extern void (*trap_Cmd_SetHelp)( const char *cmd_name, const char *help );
#else
qboolean trap_GetValue( char *value, int valueSize, const char *key );
void trap_Cvar_SetHelp( const char *var_name, const char *help );
void trap_Cmd_SetHelp( const char *cmd_name, const char *help );
extern int dll_com_trapGetValue;
extern int dll_trap_Cvar_SetHelp;
extern int dll_trap_Cmd_SetHelp;
#endif

//
// ui_gameinfo.c
//
// RWA: awardType_t removed with the Single Player menus

const char *UI_GetArenaInfoByNumber( int num );
const char *UI_GetArenaInfoByMap( const char *map );
int UI_GetNumArenas( void );

char *UI_GetBotInfoByNumber( int num );
char *UI_GetBotInfoByName( const char *name );
int UI_GetBotNumByName( const char *name );
int UI_GetNumBots( void );

qboolean UI_CanShowTierVideo( int tier );	// RWA: still used by the Cinematics menu

void UI_InitGameinfo( void );

//
// ui_ingame_mapvote.c
//

typedef qboolean (*callbackMapList)(const char*);

void UI_MapCallVote( void );
int GametypeBits( char *string );
int UI_BuildMapListByType(int* list, int listmax, int gametype, callbackMapList);

// RWA: end-of-match pool map vote (ui_eom_mapvote.c)
void UI_EomMapVote_f( void );
qboolean UI_EomMapVoteLocked( void );	// RWA
qboolean UI_EomMapVoteIs( menuframework_s *menu );	// RWA
void UI_EomMapVoteRestore( void );	// RWA
void UI_EomMapVoteReset( void );	// RWA
extern qboolean uiEomAllowInGameMenu;	// RWA
void UI_ControlsPublishCapture( void );	// RWA


#endif
