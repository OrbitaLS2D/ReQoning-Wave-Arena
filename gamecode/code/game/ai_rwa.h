/*
===========================================================================
ReQoning Wave Arena - ai_rwa.h
Copyright (C) 2026 OrbitaLS2D / Pew Pew Productions

This file is part of ReQoning Wave Arena.

ReQoning Wave Arena is free software; you can redistribute it
and/or modify it under the terms of the GNU General Public License as
published by the Free Software Foundation; either version 2 of the License,
or (at your option) any later version.

ReQoning Wave Arena is distributed in the hope that it will be
useful, but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with ReQoning Wave Arena; if not, write to the Free Software
Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
===========================================================================
*/
// shared types, tuning and prototypes of the RWA bot AI
// clean-room RWA bot AI, written from first principles for RWA (GPL v2).

#ifndef AI_RWA_H
#define AI_RWA_H

#include "botlib.h"
#include "be_aas.h"
#include "be_ai_goal.h"
#include "be_ai_move.h"
#include "chars.h"

// AAS presence types (same values as the engine botlib)
#define RWA_PRESENCE_NORMAL		2
#define RWA_PRESENCE_CROUCH		4

// botlib travel types we look at (same values as the engine botlib)
#define RWA_TRAVEL_WALK			2
#define RWA_TRAVEL_CROUCH		3
#define RWA_TRAVEL_JUMPPAD		18
#define RWA_TRAVELTYPE_MASK		0xFFFFFF

#define RWA_MAX_SOUNDS			96		// global ring of recent noises
#define RWA_MAX_ITEMS			256		// level items the bots know about
#define RWA_MAX_CHATLEN			150

// skill levels are always 1..5 (Practice menu, addbot, bot_skill)
#define RWA_SKILL_MIN			1
#define RWA_SKILL_MAX			5

// kinds of noise a bot can hear
typedef enum {
	RWA_SND_NONE,
	RWA_SND_STEP,
	RWA_SND_JUMP,
	RWA_SND_FIRE,
	RWA_SND_PICKUP,
	RWA_SND_TELEPORT,
	RWA_SND_PAIN,
	RWA_SND_POWERUP		// broadcast powerup pickup (heard map-wide)
} rwaSoundType_t;

typedef struct {
	vec3_t	origin;
	int		time;		// level.time it happened
	int		type;		// rwaSoundType_t
	int		source;		// entity (client) that made it, or -1
	float	radius;		// distance it carries
	int		item;		// level item index for pickups, or -1
} rwaSound_t;

// what a bot remembers about one opponent
typedef struct {
	int		lastSeen;		// level.time last seen (0 = never)
	int		lastHeard;		// level.time last heard / felt
	int		firstSeen;		// start of the current sighting
	int		prevSeen;		// lastSeen before the current sighting
	vec3_t	pos;			// last known position
	vec3_t	vel;			// last known velocity
	qboolean visible;		// visible this think
} rwaMemory_t;

// per-skill human profile (filled from the 1..5 table, nudged by personality)
typedef struct {
	float	reaction;		// seconds before reacting to a new target
	float	turnRate;		// max view turn speed (deg/s)
	float	stiffness;		// aim spring natural frequency (rad/s)
	float	damping;		// aim spring damping ratio (<1 overshoots)
	float	aimError;		// base aim scatter (deg)
	float	settle;			// seconds for tracking error to settle
	float	lead;			// 0..1 how well projectiles are led
	float	fov;			// half field of view (deg)
	float	hearing;		// hearing range scale
	float	memory;			// seconds an unseen enemy stays remembered
	float	strafeJump;		// 0..1 chance / consistency of strafejumping
	float	dodge;			// 0..1 combat strafing quality
	float	missileDodge;	// 0..1 projectile avoidance
	float	itemTiming;		// 0..1 major item respawn timing
	float	weaponSense;	// 0..1 smart weapon choice
	float	splashAim;		// 0..1 aiming rockets at feet
	float	fireTolerance;	// aim tolerance multiplier before firing
	float	teamSense;		// 0..1 teamplay discipline
} rwaSkill_t;

// goal kinds
typedef enum {
	RWA_GOAL_NONE,
	RWA_GOAL_ITEM,			// pick up an item
	RWA_GOAL_TIMED,			// wait for a major item to respawn
	RWA_GOAL_ROAM,			// wander
	RWA_GOAL_HUNT,			// chase an enemy's last known position
	RWA_GOAL_RETREAT,		// get away / heal up
	RWA_GOAL_TEAM			// objective from the team module
} rwaGoalType_t;

// team roles
typedef enum {
	RWA_ROLE_NONE,
	RWA_ROLE_ATTACK,		// flag runner / offense
	RWA_ROLE_DEFEND,		// base defense
	RWA_ROLE_SUPPORT		// midfield / escort
} rwaRole_t;

// orders from teammates (team chat, Team Orders menu)
typedef enum {
	RWA_ORDER_NONE,
	RWA_ORDER_FOLLOW,		// follow / help / escort a teammate
	RWA_ORDER_ATTACK,		// get the flag / attack the base
	RWA_ORDER_DEFEND,		// defend the base
	RWA_ORDER_RETURN,		// return our flag
	RWA_ORDER_HUNT,			// kill a named enemy
	RWA_ORDER_CAMP,			// hold a spot
	RWA_ORDER_GETITEM,		// get a named item
	RWA_ORDER_ESCORT,		// follow the flag carrier
	RWA_ORDER_PATROL		// roam the map
} rwaOrder_t;

// chat events
typedef enum {
	RWA_CHAT_ENTER,
	RWA_CHAT_START,
	RWA_CHAT_KILL,
	RWA_CHAT_DEATH,
	RWA_CHAT_SUICIDE,
	RWA_CHAT_PRAISE,
	RWA_CHAT_WIN,
	RWA_CHAT_LOSE,
	RWA_CHAT_ENEMY_SUICIDE,
	RWA_CHAT_HIT_TALKING,
	RWA_CHAT_RANDOM,
	RWA_CHAT_NUM
} rwaChatEvent_t;

// a level item the AI tracks
typedef struct {
	int		ent;			// entity number
	gitem_t	*item;
	vec3_t	origin;
	int		areanum;
	qboolean major;			// big item worth timing
} rwaItem_t;

typedef struct rwaBot_s {
	qboolean	inuse;
	int			client;
	bot_settings_t settings;
	int			skill;			// 1..5
	rwaSkill_t	sk;
	int			character;		// botlib character handle (0 = defaults)
	int			ms;				// botlib move state

	// personality (0..1)
	float		aggression;
	float		caution;
	float		camper;
	float		jumper;
	float		chatty;

	// think scheduling
	int			thinkResidual;
	float		thinktime;		// seconds between thinks
	int			lastThinkTime;
	qboolean	wasAlive;

	// world view
	vec3_t		origin;
	vec3_t		eye;
	vec3_t		velocity;
	int			areanum;
	qboolean	onGround;

	// view model (actual angles without delta_angles)
	vec3_t		viewangles;
	vec3_t		idealAngles;
	float		angVel[2];		// pitch, yaw angular velocity (deg/s)
	vec3_t		lastTargetAngles;	// aim direction last frame (no scatter)
	int			lastTargetEnt;
	float		weaponBias[WP_NUM_WEAPONS];	// per-life taste in weapons (weak players)
	qboolean	aimAtEnemy;		// ideal angles come from the aim model
	vec3_t		aimNoise;		// current aim scatter (deg)
	vec3_t		aimNoiseTarget;
	int			aimNoiseTime;

	// perception
	rwaMemory_t	mem[MAX_CLIENTS];
	int			lastHealth;
	int			alertTime;
	vec3_t		alertPos;
	int			alertEnt;
	int			lastSoundSeq;	// last processed global sound sequence

	// combat
	int			enemy;			// entity number, -1 = none
	int			enemySince;		// level.time this enemy became the target
	int			reactTime;		// can fire at/after this time
	int			trackStart;
	qboolean	enemyVisible;
	qboolean	wantFire;
	qboolean	fireHeld;		// hold fire button (MG/LG/PG streams)
	int			fireUntil;		// keep firing until (short bursts after losing aim)
	vec3_t		aimPoint;		// world point being aimed at
	int			weapon;			// weapon being selected
	int			weaponTime;		// last switch
	float		accShots[WP_NUM_WEAPONS];	// decayed shot counts
	float		accHits[WP_NUM_WEAPONS];	// decayed hit counts
	int			seenShots[WP_NUM_WEAPONS];	// last read rwaStats.shots
	int			seenHits[WP_NUM_WEAPONS];	// last read rwaStats.hits

	// goals
	int			goalType;
	bot_goal_t	goal;
	int			goalEnt;		// item / objective entity, -1 = none
	int			goalItem;		// index into rwa level items, -1 = none
	int			goalPicked;		// level.time chosen
	int			goalExpire;		// re-evaluate at/after this time
	int			avoidItem[RWA_MAX_ITEMS];	// do not choose this item until level.time
	int			itemTimer[RWA_MAX_ITEMS];	// expected respawn time of known-taken major items (0 = unknown)

	// movement
	int			strafeDir;		// -1 / +1 combat strafe side
	int			strafeChange;	// next side change
	int			jumpTime;		// next random combat jump
	qboolean	strafeJumping;
	int			sjSide;			// strafejump turn side
	int			sjCheck;		// next straightaway check
	int			dodgeUntil;		// projectile sidestep active until
	vec3_t		dodgeDir;
	vec3_t		lastPos;
	int			lastProgress;	// last time real distance was covered
	int			recoverUntil;	// stuck recovery active until
	vec3_t		recoverDir;
	int			stuckCount;
	vec3_t		moveDir;		// final movement direction (world)
	float		moveSpeed;		// 0..400
	qboolean	moveJump;
	qboolean	moveCrouch;
	qboolean	moveWalk;
	qboolean	useMoveView;	// movement code wants to set the view
	vec3_t		moveView;
	int			moveFlags;		// last botlib move result flags
	int			travelType;		// last botlib travel type (RWA_TRAVEL_*)
	int			lastEFlags;		// teleport bit watch
	vec3_t		sjDir;			// strafejump heading
	int			sjUntil;		// strafejump run ends by this time
	qboolean	holdUse;		// use holdable this frame
	qboolean	moveAttack;		// movement needs the fire button (rocket jump)

	// team
	int			role;
	int			roleTime;
	int			order;
	int			orderTarget;	// client for follow / hunt, item index for get item
	int			orderFrom;
	int			orderUntil;
	vec3_t		orderPos;
	int			lastTeamSay;

	// chat
	int			cs;				// botlib chat state (0 = none)
	qboolean	chatLoaded;		// botfiles/bots/<name>_t.c loaded into cs
	int			chatMod;		// means of death of the current chat event
	qboolean	chatKeep;		// pending line is not cancelled by a visible enemy
	int			lastRandomChat;	// last random_insult / random_misc try
	int			lastKilled;		// last player this bot killed (-1 = none)
	int			lastChat;
	char		chatText[RWA_MAX_CHATLEN];
	int			chatAt;			// send pending chat at this time (0 = none)
	qboolean	chatTeam;
	qboolean	saidStart;
	qboolean	saidEnd;

	// bot_report counters (debugging / tests)
	int			cntStrafeJump;
	int			cntDodge;
	int			cntStuck;
	int			cntTimed;
	int			cntWeapon;
	int			cntHunt;		// bot_report: fight-or-collect chose the fight
	int			cntEngaged;		// bot_report: thinks with an enemy in sight

	// input
	usercmd_t	lastucmd;
	int			respawnToggle;
	int			lastJumpFrame;

	// anti-loiter tracker and goal re-check triggers
	vec3_t		loiterPos;		// centre of the area the bot is hanging around in
	int			loiterSince;	// level.time it entered that area
	int			loiterUntil;	// keep the leave-this-area roam goal until this time
	int			goalHealth;		// health + armor when the current goal was chosen / checked
	int			seenEnemySince;	// enemySince already reacted to by the goal code
} rwaBot_t;

// shared level knowledge
typedef struct {
	int			numItems;
	rwaItem_t	items[RWA_MAX_ITEMS];
	rwaSound_t	sounds[RWA_MAX_SOUNDS];
	int			soundSeq;		// total sounds ever added
	int			flagBase[TEAM_NUM_TEAMS];	// base flag entity per team (TEAM_FREE = neutral), -1 = none
	vec3_t		basePos[TEAM_NUM_TEAMS];	// red/blue base position (flag or obelisk)
	int			baseArea[TEAM_NUM_TEAMS];
	qboolean	haveBase[TEAM_NUM_TEAMS];
	int			obelisk[TEAM_NUM_TEAMS];	// damageable obelisk entity (overload), -1 = none
	vec3_t		centerPos;		// neutral flag / neutral obelisk
	int			centerArea;
	qboolean	haveCenter;
	int			lastGlobalChat;
	int			lastItemRefresh;
} rwaLevel_t;

extern rwaBot_t		*rwaBots[MAX_CLIENTS];
extern rwaLevel_t	rwaLevel;
extern vmCvar_t		bot_thinktime;
extern vmCvar_t		bot_nochat;
extern vmCvar_t		bot_fastchat;
extern vmCvar_t		bot_rocketjump;
extern vmCvar_t		bot_grapple;
extern vmCvar_t		bot_pause;

// ai_rwa_main.c
float	RWA_Rand( void );						// 0..1
float	RWA_CRand( void );						// -1..1
float	RWA_Clamp( float v, float lo, float hi );
int		RWA_AreaForPoint( vec3_t origin );
qboolean RWA_SetGoal( bot_goal_t *goal, vec3_t origin, int ent );
int		RWA_TravelTime( rwaBot_t *bs, vec3_t origin, int areanum );	// centiseconds, 0 = unreachable
qboolean RWA_IsAlive( gentity_t *ent );
qboolean RWA_IsTeamGame( void );
qboolean RWA_SameTeam( int a, int b );
team_t	RWA_Team( int client );
const char *RWA_Name( int client, char *buf, int size );
void	RWA_Say( rwaBot_t *bs, const char *text, qboolean team );

// ai_rwa_sense.c
void	RWA_SenseFrame( void );					// every server frame: collect noises
void	RWA_SenseThink( rwaBot_t *bs );			// every think: sight, hearing, damage
qboolean RWA_CanSee( rwaBot_t *bs, gentity_t *ent, qboolean useFov );
qboolean RWA_PointVisible( vec3_t from, vec3_t to, int passent );
qboolean RWA_InFov( rwaBot_t *bs, vec3_t point, float halfFov );
void	RWA_SenseClear( rwaBot_t *bs );
void	RWA_NoteItemTaken( rwaBot_t *bs, int itemIndex, float accuracy );

// ai_rwa_combat.c
void	RWA_SelectEnemy( rwaBot_t *bs );
void	RWA_ChooseWeapon( rwaBot_t *bs );
void	RWA_AimThink( rwaBot_t *bs );
void	RWA_AimFrame( rwaBot_t *bs, float dt );	// smooth view + final fire decision
void	RWA_TrackAccuracy( rwaBot_t *bs );
float	RWA_WeaponRange( int weapon, float *minRange, float *maxRange );
qboolean RWA_HasWeapon( rwaBot_t *bs, int weapon );
int		RWA_Ammo( rwaBot_t *bs, int weapon );
float	RWA_Strength( rwaBot_t *bs );			// 0..1 how ready to fight
void	RWA_UseHoldable( rwaBot_t *bs );

// ai_rwa_goal.c
void	RWA_LevelItemsInit( void );
int		RWA_ItemIndexForEnt( int ent );
void	RWA_GoalThink( rwaBot_t *bs );
void	RWA_ClearGoal( rwaBot_t *bs );
qboolean RWA_ItemPresent( int index );
float	RWA_ItemValue( rwaBot_t *bs, gitem_t *item );
void	RWA_LoiterReset( rwaBot_t *bs );	// fresh spawn / map: restart the anti-loiter tracker

// ai_rwa_move.c
void	RWA_MoveThink( rwaBot_t *bs );
void	RWA_MoveFrame( rwaBot_t *bs, usercmd_t *ucmd, float dt );
void	RWA_ResetMove( rwaBot_t *bs );
qboolean RWA_SafeDirection( rwaBot_t *bs, vec3_t dir, float dist );

// ai_rwa_team.c
void	RWA_TeamLevelInit( void );
void	RWA_TeamThink( rwaBot_t *bs, bot_goal_t *goal, int *goalEnt, float *priority );
void	RWA_TeamCommand( rwaBot_t *bs, int sender, const char *text );
qboolean RWA_IsFlagCarrier( int client );
void	RWA_TeamOrdersFrame( void );	// RWA: team tasks and bot team callouts
int		RWA_ObjectiveTarget( rwaBot_t *bs );	// attackable objective entity (obelisk) or -1

// ai_rwa_chat.c
void	RWA_ChatEvent( rwaBot_t *bs, int event, int other );
void	RWA_ChatThink( rwaBot_t *bs );
void	RWA_ChatMessage( rwaBot_t *bs, int sender, const char *text, qboolean team );
void	RWA_ChatSetup( rwaBot_t *bs );	// allocate cs and load the bot's _t.c chat file
void	RWA_ChatShutdown( rwaBot_t *bs );
void	RWA_ChatHitTalking( rwaBot_t *bs, int attacker, int mod );
void	RWA_ChatRandom( rwaBot_t *bs );

#endif
