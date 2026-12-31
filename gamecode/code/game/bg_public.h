// Copyright (C) 1999-2000 Id Software, Inc.
//
// bg_public.h -- definitions shared by both the server game and client game modules

// because games can change separately from the main system version, we need a
// second version that must match between game and cgame

#define	GAME_VERSION		"baserwa-1"
#define	RWA_GAMECODE_VERSION	"1.16 beta" /* RWA-VER */	// RWA: gamecode version, keep in step with Q3_VERSION

#define	DEFAULT_GRAVITY		800
#define	GIB_HEALTH			-40
#define	ARMOR_PROTECTION	0.66

#define	HEALTH_SOFT_LIMIT	100
#define	AMMO_HARD_LIMIT		200

#define	MAX_ITEMS			256

#define	RANK_TIED_FLAG		0x4000

#define DEFAULT_SHOTGUN_SPREAD	700
#define DEFAULT_SHOTGUN_COUNT	11

#define	ITEM_RADIUS			15		// item sizes are needed for client side pickup detection

#define	LIGHTNING_RANGE		768

#define	SCORE_NOT_PRESENT	-9999	// for the CS_SCORES[12] when only one player is present

#define	VOTE_TIME			30000	// 30 seconds before vote times out

#define	DROPPED_TIME		30000   // 30 seconds before removing  dropped items

#define	MINS_Z				-24
#define	DEFAULT_VIEWHEIGHT	26
#define CROUCH_VIEWHEIGHT	12
#define	DEAD_VIEWHEIGHT		-16

#define	PM_STEP_HEIGHT		22		// RWA: QL pmove_StepHeight 22 (was 18)

//
// config strings are a general means of communicating variable length strings
// from the server to all connected clients.
//

// CS_SERVERINFO and CS_SYSTEMINFO are defined in q_shared.h
#define	CS_MUSIC				2
#define	CS_MESSAGE				3		// from the map worldspawn's message field
#define	CS_MOTD					4		// g_motd string for server message of the day
#define	CS_WARMUP				5		// server time when the match will be restarted
#define	CS_SCORES1				6
#define	CS_SCORES2				7
#define CS_VOTE_TIME			8
#define CS_VOTE_STRING			9
#define	CS_VOTE_YES				10
#define	CS_VOTE_NO				11

#define CS_TEAMVOTE_TIME		12
#define CS_TEAMVOTE_STRING		14
#define	CS_TEAMVOTE_YES			16
#define	CS_TEAMVOTE_NO			18

#define	CS_GAME_VERSION			20
#define	CS_LEVEL_START_TIME		21		// so the timer only shows the current level
#define	CS_INTERMISSION			22		// when 1, fraglimit/timelimit has been hit and intermission will start in a second or two
#define CS_FLAGSTATUS			23		// string indicating flag status in CTF
#define CS_SHADERSTATE			24
#define CS_BOTINFO				25
// RWA: end-of-match pool map vote (up to 3 maps + tallies). 26 and 28 were unused.
#define CS_MAPVOTE				26
#define	CS_ITEMS				27		// string of 0's and 1's that tell which items are present
#define CS_MAPVOTE_TALLY		28
// RWA: 29-31 were unused (CS_MODELS starts at 32). 13/15/17/19 are team-vote +1.
// server_availableModes, server_availableVotes and the old serverinfo
// effect/timing keys live here so they do not compete for MAX_INFO_STRING
// on CS_SERVERINFO. The server browser (getinfo/getstatus) does not read
// these keys.
#define CS_AVAILMODES			29	// RWA: raw server_availableModes list
#define CS_GAMEFX				30	// RWA: info string: dust, breath, grappleDelay, grapplePull, obeliskRespawnDelay
#define CS_AVAILVOTES			31	// RWA: raw server_availableVotes list

#define	CS_MODELS				32
#define	CS_SOUNDS				(CS_MODELS+MAX_MODELS)
#define	CS_PLAYERS				(CS_SOUNDS+MAX_SOUNDS)
#define CS_LOCATIONS			(CS_PLAYERS+MAX_CLIENTS)
#define CS_PARTICLES			(CS_LOCATIONS+MAX_LOCATIONS) 
#define CS_ROUNDSTATE			(CS_PARTICLES+MAX_LOCATIONS)	// RWA: round state info string (s, n, t, r, b, w)

#define CS_MAX					(CS_ROUNDSTATE+1)	// RWA

#if (CS_MAX) > MAX_CONFIGSTRINGS
#error overflow: (CS_MAX) > MAX_CONFIGSTRINGS
#endif

typedef enum {
	GT_FFA,				// free for all
	GT_TOURNAMENT,		// one on one tournament
	GT_SINGLE_PLAYER,	// single player ffa

	//-- team games go after this --

	GT_TEAM,			// team deathmatch
	GT_CTF,				// capture the flag
#ifdef MISSIONPACK
	GT_1FCTF,
	GT_OBELISK,
	GT_HARVESTER,
#endif
	GT_MAX_GAME_TYPE
} gametype_t;

// RWA: modes (plan step 1). A mode is a named rule set on top of a g_gametype.
// The table is hard-coded in bg_misc.c (no mode files) and is shared by game,
// cgame and q3_ui. Per-mode rules (damage rules, spawn loadout, pickups,
// instagib, footsteps, spawn weapon) are NOT cvars: the running mode
// decides them. /kill is the g_allowKill cvar (default 0), not a mode rule.
// Only the match limits (timelimit, fraglimit, capturelimit) are written
// to their normal cvars when a mode is applied.
// Overload and Harvester have no mode, so they never show up in votes or
// menus; they use the stock rules (bg_modeStock).
// The mode name list lives in this table only (game / cgame / ui). The
// engine must not keep a copy.
typedef struct {
	const char	*name;			// RWA: vote / console name, lower case
	const char	*title;			// RWA: display name
	const char	*group;			// RWA: family: Tourney, Clan Arena, CTF, FFA, TDM, Freeze
	int			gametype;		// RWA: underlying g_gametype
	qboolean	available;		// RWA: qfalse = needs mechanics from a later step
	int			timelimit;		// RWA: applied to timelimit (minutes)
	int			fraglimit;		// RWA: applied to fraglimit
	int			capturelimit;	// RWA: applied to capturelimit
	int			fallingDamage;	// RWA: rule: falling damage (0/1)
	int			selfDamage;		// RWA: rule: damage you do to yourself (RWA_DMG_*)
	int			startHealth;	// RWA: rule: spawn health (0 = stock 125 spawn)
	int			startArmor;		// RWA: rule: spawn armor
	int			startWeapons;	// RWA: rule: spawn weapons (RWA_WPBIT bitmask); the gauntlet is always given
	const char	*startAmmo;		// RWA: rule: spawn ammo "mg,sg,gl,rl,lg,rg,pg,bfg,ng,pl,cg"; NULL = RWA_AMMO_QL
	int			noPickups;		// RWA: rule: no item or weapon pickups (flags still spawn, no weapon drops)
	int			instagib;		// RWA: rule: instagib (rail + gauntlet, rail and gauntlet kill in one hit)
	int			footsteps;		// RWA: rule: footstep sounds (0 = silent)
	int			spawnWeapon;	// RWA: weapon in hand at spawn; 0 = highest held
	int			railJump;		// RWA: rule: rail hit does radius damage so you can rail-jump (was g_railJump)
	int			grapple;		// RWA: rule: off-hand grapple enabled (was g_grapple)
	int			teamSize;		// RWA: rule: most players per team (0 = no mode cap; g_maxTeamPlayers still applies)
	int			weaponRespawn;	// RWA: rule: weapon respawn seconds (0 = g_tuning.h default)
	int			overtime;		// RWA: rule: overtime period seconds on a tied score at the timelimit (0 = stock sudden death)
	int			noDrops;		// RWA: rule: a dead player drops no weapon
	int			readyUp;		// RWA: rule: QL ready-up warmup (g_warmup countdown once enough humans are /ready)
	int			startCountdown;	// RWA: rule: readyUp 0 only: fixed countdown (s) once every bot has joined (not g_warmup)
	int			startTimeout;	// RWA: rule: readyUp 0 only: start the countdown anyway after this many seconds
	int			taWeapons;		// RWA: rule: Team Arena weapons and ammo on the map spawn (nailgun, prox launcher, chaingun, nails, mines, belt)
	int			taRunes;		// RWA: rule: Team Arena runes and TA holdables on the map spawn (scout, guard, doubler, ammo regen, kamikaze, invulnerability)
	int			roundBased;		// RWA: rule: round-based match flow (CA, RWA, TA, Freeze, Infected)
	int			roundLimit;		// RWA: applied to roundlimit (rounds to win)
	int			roundTimeLimit;	// RWA: applied to roundtimelimit (seconds per round, 0 = none)
	int			noKill;			// RWA: rule: /kill blocked during countdown and active rounds
	int			freeze;			// RWA: rule: Freeze Tag (killed players freeze in place and can be thawed)
	int			thawTime;		// RWA: rule: teammate proximity thaw time (ms)
	int			autoThawTime;	// RWA: rule: automatic thaw delay (ms, 0 = none)
	int			infected;		// RWA: rule: QL Infected (Red = zombies, Blue = survivors)
	int			multitourney;	// RWA: rule: Multitourney (ReQ1v1: multiple simultaneous isolated 1v1 duels)
	int			chaingunHMG;	// RWA: rule: chaingun acts as QL's Heavy Machinegun, no spin-up (ca, rwa, ta, rfa)
} bg_mode_t;

// RWA: shared round state machine values (published via CS_ROUNDSTATE)
typedef enum {
	ROUND_NONE = 0,
	ROUND_WAITING,
	ROUND_COUNTDOWN,
	ROUND_ACTIVE,
	ROUND_OVER
} rwaRoundState_t;

// RWA: damage rule values (CPMA selfdamage scale)
#define RWA_DMG_NONE		0	// RWA: no damage
#define RWA_DMG_HEALTH		1	// RWA: health only, armor is not touched
#define RWA_DMG_ARMOR		2	// RWA: armor only, health is not touched
#define RWA_DMG_FULL		3	// RWA: health and armor (stock Q3)

// RWA: start weapon bit for a weapon. Same layout as Quake Live's
// g_startingWeapons (1 gauntlet, 2 MG, 4 SG ... 4096 CG), so QL values
// carry over. QL's 8192 (HMG) has no RWA weapon; CA uses the chaingun.
#define RWA_WPBIT( w )		( 1 << ( (w) - 1 ) )
#define RWA_WEAPONS_STOCK	3		// RWA: gauntlet + MG
#define RWA_WEAPONS_INSTA	65		// RWA: gauntlet + railgun
#define RWA_WEAPONS_CA		4351	// RWA: gauntlet..PG + CG (QL CA 8447 with CG for HMG)
#define RWA_WEAPONS_INFECTED	7		// RWA: gauntlet + MG + SG (QL infected factory g_startingWeapons 7)
#define RWA_WEAPONS_FT		3		// RWA: Freeze Tag (ft): gauntlet + MG (QL default g_startingWeapons 3)

// RWA: Quake Live default spawn ammo (g_startingAmmo_*): MG 100, SG 10, GL 10,
// RL 5, LG 100, RG 5, PG 50, BFG 10. NG/PL/CG: QL has no NG/PL value, CG 100.
#define RWA_AMMO_QL			"100,10,10,5,100,5,50,10,20,10,100"
// RWA: same, MG 50 (CPMA / OSP TDM spawn ammo)
#define RWA_AMMO_MG50		"50,10,10,5,100,5,50,10,20,10,100"

extern const bg_mode_t	bg_modeTable[];	// RWA
extern const int		bg_numModes;	// RWA
#define RWA_MODE_TABLE_ROWS	20	// RWA: rows in bg_modeTable[]; bg_misc.c checks it at compile time in every module
extern const bg_mode_t	bg_modeStock;	// RWA: rules for gametypes without a mode
extern const bg_mode_t	bg_modeSinglePlayer;	// RWA: rules for single player (no ready-up)

const bg_mode_t	*BG_ModeForName( const char *name );			// RWA
const bg_mode_t	*BG_DefaultModeForGametype( int gametype );	// RWA
qboolean		BG_ModeListHas( const char *list, const char *name );	// RWA
const bg_mode_t	*BG_RulesForMode( const char *name, int gametype );	// RWA: never NULL
int				BG_ModeStartAmmo( const bg_mode_t *m, int weapon );	// RWA: -1 = no start ammo value
void			BG_ShotgunBasis( const vec3_t forward, vec3_t right, vec3_t up );	// RWA: QL shotgun orientation, shared by game and cgame
void			BG_ShotgunPelletOffset( int pellet, float *right, float *up );	// RWA: fixed shotgun pattern (g_tuning.h), shared by game and cgame

// RWA: scoreboard player flags, sent per player in the "rwscores" command
// (g_cmds.c RWA_ScoreboardMessage, parsed in cg_servercmds.c)
#define RWA_SBF_CONNECTING	0x0001	// RWA: still connecting (no ping yet)
#define RWA_SBF_READY		0x0002	// RWA: ready to leave the intermission, or ready-up in warmup (/ready)
#define RWA_SBF_QUEUED		0x0004	// RWA: spectator waiting in line to play (duel queue)
#define RWA_SBF_REDFLAG		0x0008	// RWA: carrying the red flag
#define RWA_SBF_BLUEFLAG	0x0010	// RWA: carrying the blue flag
#define RWA_SBF_NEUTRALFLAG	0x0020	// RWA: carrying the neutral flag (1FCTF)
#define RWA_SBF_DEAD		0x0040	// RWA: phase C hook: out until the next round (round modes)
#define RWA_SBF_FROZEN		0x0080	// RWA: phase C hook: frozen (freeze modes)
#define RWA_SBF_AFK			0x0100	// RWA: away spectator (/afk), out of line until /here
#define RWA_SBF_QPOS_SHIFT	16		// RWA: place in line (1-255) in bits 16-23 with RWA_SBF_QUEUED

// RWA: short names (TODO 30): at most this many letters or digits (color codes do not count)
#define BG_SHORTNAME_CHARS	5
#define BG_SHORTNAME_SIZE	32		// RWA: buffer: 5 characters with color codes around them
void BG_ShortName( const char *in, const char *name, char *out, int outSize );
void BG_ClanTag( const char *in, char *out, int outSize );	// RWA: /clan tag, "" when none

typedef enum { GENDER_MALE, GENDER_FEMALE, GENDER_NEUTER } gender_t;

/*
===================================================================================

PMOVE MODULE

The pmove code takes a player_state_t and a usercmd_t and generates a new player_state_t
and some other output data.  Used for local prediction on the client game and true
movement on the server game.
===================================================================================
*/

typedef enum {
	PM_NORMAL,		// can accelerate and turn
	PM_NOCLIP,		// noclip movement
	PM_SPECTATOR,	// still run into walls
	PM_DEAD,		// no acceleration or turning, but free falling
	PM_FREEZE,		// stuck in place with no control
	PM_INTERMISSION,	// no movement or status bar
	PM_SPINTERMISSION	// no movement or status bar
} pmtype_t;

typedef enum {
	WEAPON_READY, 
	WEAPON_RAISING,
	WEAPON_DROPPING,
	WEAPON_FIRING
} weaponstate_t;

// pmove->pm_flags
#define	PMF_DUCKED			1
#define	PMF_JUMP_HELD		2
#define	PMF_BACKWARDS_JUMP	8		// go into backwards land
#define	PMF_BACKWARDS_RUN	16		// coast down to backwards run
#define	PMF_TIME_LAND		32		// pm_time is time before rejump
#define	PMF_TIME_KNOCKBACK	64		// pm_time is an air-accelerate only time
#define	PMF_TIME_WATERJUMP	256		// pm_time is waterjump
#define	PMF_RESPAWNED		512		// clear after attack and jump buttons come up
#define	PMF_USE_ITEM_HELD	1024
#define PMF_GRAPPLE_PULL	2048	// pull towards grapple location
#define PMF_FOLLOW			4096	// spectate following another player
#define PMF_SCOREBOARD		8192	// spectate as a scoreboard
#define PMF_INVULEXPAND		16384	// invulnerability sphere set to full size
#define PMF_AIR_CONTROL		4		// RWA: Infected zombie PQL air control (unused 16-bit pm_flags bit)
#define PMF_DOUBLE_JUMP		128		// RWA: Infected zombie mid-air double jump (unused 16-bit pm_flags bit)
#define PMF_DOUBLE_JUMPED	32768	// RWA: mid-air double jump already spent until landing (16-bit pm_flags bit)
#define PMF_ATTACK_LOCKOUT	65536	// RWA: no weapon fire or holdable use (round modes: countdown before each round)

#define	PMF_ALL_TIMES	(PMF_TIME_WATERJUMP|PMF_TIME_LAND|PMF_TIME_KNOCKBACK)

#define	MAXTOUCH	32
typedef struct {
	// state (in / out)
	playerState_t	*ps;

	// command (in)
	usercmd_t	cmd;
	int			tracemask;			// collide against these types of surfaces
	int			debugLevel;			// if set, diagnostic output will be printed
	qboolean	gauntletHit;		// true if a gauntlet attack would actually hit something

	int			framecount;

	// results (out)
	int			numtouch;
	int			touchents[MAXTOUCH];

	vec3_t		mins, maxs;			// bounding box size

	int			watertype;
	int			waterlevel;

	//float		xyspeed;

	// for fixed msec Pmove
	int			pmove_fixed;
	int			pmove_msec;
	int			pmove_float;	// RWA: pmove_float (Ratmod/OpenArena): don't snap the velocity

	int			grapplePull;

	qboolean	noFootsteps;	// RWA: mode rule footsteps 0, no footstep events (game and cgame)

	qboolean	autoHop;	// RWA: cg_autoHop (this player's userinfo): 1 holding jump hops again, 0 release jump each time

	qboolean	duelPhysics;	// RWA: QL duel factory movement: no bunny-hop boost, no crouch step jump, 50 ms between jumps (1v1, mt)
	qboolean	chaingunHMG;	// RWA: mode rule chaingunHMG (game and cgame)

	// callbacks to test the world
	// these will be different functions during game and cgame
	void		(*trace)( trace_t *results, const vec3_t start, const vec3_t mins, const vec3_t maxs, const vec3_t end, int passEntityNum, int contentMask );
	int			(*pointcontents)( const vec3_t point, int passEntityNum );
} pmove_t;

// if a full pmove isn't done on the client, you can just update the angles
void PM_UpdateViewAngles( playerState_t *ps, const usercmd_t *cmd );
void Pmove (pmove_t *pmove);

//===================================================================================


// player_state->stats[] indexes
// NOTE: may not have more than 16
typedef enum {
	STAT_HEALTH,
	STAT_HOLDABLE_ITEM,
#ifdef MISSIONPACK
	STAT_PERSISTANT_POWERUP,
#endif
	STAT_WEAPONS,					// 16 bit fields
	STAT_ARMOR,				
	STAT_DEAD_YAW,					// look this direction when dead (FIXME: get rid of?)
	STAT_CLIENTS_READY,				// bit mask of clients wishing to exit the intermission (FIXME: configstring?)
	STAT_MAX_HEALTH,				// health / armor limit, changable by handicap
	STAT_THAW,						// RWA: Freeze Tag thaw progress (0..100) for frozen player or thawing helper
	STAT_JUMPTIME,				// RWA: time since the last jump in ms, 0..32767 (QL jumpTime, for chained jumps); keeps protocol 75
	STAT_CHAINGUN_SPINUP		// RWA: chaingun spin, 0..1000 (QL); spare stat slot, keeps protocol 75
} statIndex_t;


// player_state->persistant[] indexes
// these fields are the only part of player_state that isn't
// cleared on respawn
// NOTE: may not have more than 16
typedef enum {
	PERS_SCORE,						// !!! MUST NOT CHANGE, SERVER AND GAME BOTH REFERENCE !!!
	PERS_HITS,						// total points damage inflicted so damage beeps can sound on change
	PERS_RANK,						// player rank or team rank
	PERS_TEAM,						// player team
	PERS_SPAWN_COUNT,				// incremented every respawn
	PERS_PLAYEREVENTS,				// 16 bits that can be flipped for events
	PERS_ATTACKER,					// clientnum of last damage inflicter
	PERS_ATTACKEE_ARMOR,			// health/armor of last person we attacked
	PERS_KILLED,					// count of the number of times you died
	// player awards tracking
	PERS_IMPRESSIVE_COUNT,			// two railgun hits in a row
	PERS_EXCELLENT_COUNT,			// two successive kills in a short amount of time
	PERS_DEFEND_COUNT,				// defend awards
	PERS_ASSIST_COUNT,				// assist awards
	PERS_GAUNTLET_FRAG_COUNT,		// kills with the gauntlet
	PERS_CAPTURES					// captures
} persEnum_t;


// entityState_t->eFlags
#define	EF_DEAD				0x00000001		// don't draw a foe marker over players with EF_DEAD
#ifdef MISSIONPACK
#define EF_TICKING			0x00000002		// used to make players play the prox mine ticking sound
#endif
#define	EF_TELEPORT_BIT		0x00000004		// toggled every time the origin abruptly changes
#define	EF_AWARD_EXCELLENT	0x00000008		// draw an excellent sprite
#define EF_PLAYER_EVENT		0x00000010
#define	EF_BOUNCE			0x00000010		// for missiles
#define	EF_BOUNCE_HALF		0x00000020		// for missiles
#define	EF_AWARD_GAUNTLET	0x00000040		// draw a gauntlet sprite
#define	EF_NODRAW			0x00000080		// may have an event, but no model (unspawned items)
#define	EF_FIRING			0x00000100		// for lightning gun
#ifdef MISSIONPACK
#define	EF_KAMIKAZE			0x00000200
#endif
#define	EF_MOVER_STOP		0x00000400		// will push otherwise
#define EF_AWARD_CAP		0x00000800		// draw the capture sprite
#define	EF_TALK				0x00001000		// draw a talk balloon
#define	EF_CONNECTION		0x00002000		// draw a connection trouble sprite
#define	EF_VOTED			0x00004000		// already cast a vote
#define	EF_AWARD_IMPRESSIVE	0x00008000		// draw an impressive sprite
#define	EF_AWARD_DEFEND		0x00010000		// draw a defend sprite
#define	EF_AWARD_ASSIST		0x00020000		// draw a assist sprite
#define EF_AWARD_DENIED		0x00040000		// denied
#define EF_TEAMVOTED		0x00080000		// already cast a team vote

#define EF_PERSISTANT ( EF_CONNECTION | EF_VOTED | EF_TEAMVOTED )
#define EF_AWARDS ( EF_AWARD_IMPRESSIVE | EF_AWARD_EXCELLENT | EF_AWARD_GAUNTLET | EF_AWARD_ASSIST | EF_AWARD_DEFEND | EF_AWARD_CAP )

// RWA: Ratmod extra awards (Ratmod by Rodent Control, ratoa_gamecode, GPL v2).
// Sent to the player and their followers as "award <id> <count>". Same order
// as Ratmod's extAward_t. Thaw Buddy has no trigger yet (it needs freeze modes).
typedef enum {
	EAWARD_FRAGS,				// RWA: 3 kills chained within the Excellent time
	EAWARD_ACCURACY,			// RWA: consecutive hits without a miss
	EAWARD_TELEFRAG,			// RWA: telefrag
	EAWARD_TELEMISSILE_FRAG,	// RWA: Interdimensional: kill with a missile that went through a teleporter
	EAWARD_ROCKETSNIPER,		// RWA: direct rocket from 800+ units
	EAWARD_FULLSG,				// RWA: every pellet of a shotgun blast hit
	EAWARD_IMMORTALITY,			// RWA: 800 enemy damage taken without dying
	EAWARD_AIRROCKET,			// RWA: direct rocket on an airborne enemy
	EAWARD_AIRGRENADE,			// RWA: direct grenade on an airborne enemy
	EAWARD_ROCKETRAIL,			// RWA: rocket then rail kill on an airborne enemy
	EAWARD_LGRAIL,				// RWA: lightning then rail kill
	EAWARD_RAILTWO,				// RWA: one rail shot kills two enemies
	EAWARD_DEADHAND,			// RWA: killed your killer while dead
	EAWARD_TWITCHRAIL,			// RWA: rail kill right after a fast turn
	EAWARD_SHOWSTOPPER,			// RWA: killed an enemy holding a powerup
	EAWARD_AMBUSH,				// RWA: kill right after the enemy teleported or spawned
	EAWARD_KAMIKAZE,			// RWA: your explosion killed an enemy and you
	EAWARD_STRONGMAN,			// RWA: killed every enemy (3+) in a row
	EAWARD_HERO,				// RWA: returned your flag, then captured alone
	EAWARD_RAT,					// RWA: 3 kills in a row with 30 health or less
	EAWARD_BUTCHER,				// RWA: gibbed a corpse with the gauntlet
	EAWARD_KILLINGSPREE,		// RWA: 5 kills without dying
	EAWARD_RAMPAGE,				// RWA: 10
	EAWARD_MASSACRE,			// RWA: 15
	EAWARD_UNSTOPPABLE,			// RWA: 20
	EAWARD_GRIMREAPER,			// RWA: 25, then every 5 more
	EAWARD_REVENGE,				// RWA: killed your killer right after respawning
	EAWARD_BERSERKER,			// RWA: every 3rd gauntlet kill in a row
	EAWARD_VAPORIZED,			// RWA: 100+ plasma damage in 800 ms, then the kill
	EAWARD_THAWBUDDY,			// RWA: thawed a teammate (not triggered yet)
	EAWARD_PERFECT,				// RWA: round modes: won the round without taking damage

	EAWARD_NUM_AWARDS
} extAward_t;

// RWA: "rwawards" ids after the Ratmod ones: the stock medals (TODO 20)
#define RWA_AWARD_IMPRESSIVE	( EAWARD_NUM_AWARDS + 0 )
#define RWA_AWARD_EXCELLENT		( EAWARD_NUM_AWARDS + 1 )
#define RWA_AWARD_GAUNTLET		( EAWARD_NUM_AWARDS + 2 )
#define RWA_AWARD_CAPTURE		( EAWARD_NUM_AWARDS + 3 )
#define RWA_AWARD_ASSIST		( EAWARD_NUM_AWARDS + 4 )
#define RWA_AWARD_DEFEND		( EAWARD_NUM_AWARDS + 5 )
#define RWA_AWARD_NUM			( EAWARD_NUM_AWARDS + 6 )

#define EF_NOPREDICT ( EF_AWARDS | EF_PERSISTANT | EF_TALK )

// NOTE: may not have more than 16
typedef enum {
	PW_NONE,

	PW_QUAD,
	PW_BATTLESUIT,
	PW_HASTE,
	PW_INVIS,
	PW_REGEN,
	PW_FLIGHT,

	PW_REDFLAG,
	PW_BLUEFLAG,
	PW_NEUTRALFLAG,

	PW_SCOUT,
	PW_GUARD,
	PW_DOUBLER,
	PW_AMMOREGEN,
	PW_INVULNERABILITY,
	PW_FROZEN,		// RWA: Freeze Tag frozen state (slot 15, within MAX_POWERUPS 16)

	PW_NUM_POWERUPS

} powerup_t;

typedef enum {
	HI_NONE,

	HI_TELEPORTER,
	HI_MEDKIT,
	HI_KAMIKAZE,
	HI_PORTAL,
	HI_INVULNERABILITY,

	HI_NUM_HOLDABLE
} holdable_t;


typedef enum {
	WP_NONE,

	WP_GAUNTLET,
	WP_MACHINEGUN,
	WP_SHOTGUN,
	WP_GRENADE_LAUNCHER,
	WP_ROCKET_LAUNCHER,
	WP_LIGHTNING,
	WP_RAILGUN,
	WP_PLASMAGUN,
	WP_BFG,
	WP_GRAPPLING_HOOK,
#ifdef MISSIONPACK
	WP_NAILGUN,
	WP_PROX_LAUNCHER,
	WP_CHAINGUN,
#endif

	WP_NUM_WEAPONS,
	WP_PENDING = WP_NUM_WEAPONS, // used in ui_players.c
	WP_MAX_WEAPONS = 16
} weapon_t;


// reward sounds (stored in ps->persistant[PERS_PLAYEREVENTS])
#define	PLAYEREVENT_DENIEDREWARD		0x0001
#define	PLAYEREVENT_GAUNTLETREWARD		0x0002
#define PLAYEREVENT_HOLYSHIT			0x0004

// entityState_t->event values
// entity events are for effects that take place relative
// to an existing entities origin.  Very network efficient.

// two bits at the top of the entityState->event field
// will be incremented with each change in the event so
// that an identical event started twice in a row can
// be distinguished.  And off the value with ~EV_EVENT_BITS
// to retrieve the actual event number
#define	EV_EVENT_BIT1		0x00000100
#define	EV_EVENT_BIT2		0x00000200
#define	EV_EVENT_BITS		(EV_EVENT_BIT1|EV_EVENT_BIT2)

#define	EVENT_VALID_MSEC	300

typedef enum {
	EV_NONE,

	EV_FOOTSTEP,
	EV_FOOTSTEP_METAL,
	EV_FOOTSPLASH,
	EV_FOOTWADE,
	EV_SWIM,

	EV_STEP_4,
	EV_STEP_8,
	EV_STEP_12,
	EV_STEP_16,

	EV_FALL_SHORT,
	EV_FALL_MEDIUM,
	EV_FALL_FAR,

	EV_JUMP_PAD,			// boing sound at origin, jump sound on player

	EV_JUMP,
	EV_WATER_TOUCH,	// foot touches
	EV_WATER_LEAVE,	// foot leaves
	EV_WATER_UNDER,	// head touches
	EV_WATER_CLEAR,	// head leaves

	EV_ITEM_PICKUP,			// normal item pickups are predictable
	EV_GLOBAL_ITEM_PICKUP,	// powerup / team sounds are broadcast to everyone

	EV_NOAMMO,
	EV_CHANGE_WEAPON,
	EV_FIRE_WEAPON,

	EV_USE_ITEM0,
	EV_USE_ITEM1,
	EV_USE_ITEM2,
	EV_USE_ITEM3,
	EV_USE_ITEM4,
	EV_USE_ITEM5,
	EV_USE_ITEM6,
	EV_USE_ITEM7,
	EV_USE_ITEM8,
	EV_USE_ITEM9,
	EV_USE_ITEM10,
	EV_USE_ITEM11,
	EV_USE_ITEM12,
	EV_USE_ITEM13,
	EV_USE_ITEM14,
	EV_USE_ITEM15,

	EV_ITEM_RESPAWN,
	EV_ITEM_POP,
	EV_PLAYER_TELEPORT_IN,
	EV_PLAYER_TELEPORT_OUT,

	EV_GRENADE_BOUNCE,		// eventParm will be the soundindex

	EV_GENERAL_SOUND,
	EV_GLOBAL_SOUND,		// no attenuation
	EV_GLOBAL_TEAM_SOUND,

	EV_BULLET_HIT_FLESH,
	EV_BULLET_HIT_WALL,

	EV_MISSILE_HIT,
	EV_MISSILE_MISS,
	EV_MISSILE_MISS_METAL,
	EV_RAILTRAIL,
	EV_SHOTGUN,
	EV_BULLET,				// otherEntity is the shooter

	EV_PAIN,
	EV_DEATH1,
	EV_DEATH2,
	EV_DEATH3,
	EV_OBITUARY,

	EV_POWERUP_QUAD,
	EV_POWERUP_BATTLESUIT,
	EV_POWERUP_REGEN,

	EV_GIB_PLAYER,			// gib a previously living player
	EV_SCOREPLUM,			// score plum

//#ifdef MISSIONPACK
	EV_PROXIMITY_MINE_STICK,
	EV_PROXIMITY_MINE_TRIGGER,
	EV_KAMIKAZE,			// kamikaze explodes
	EV_OBELISKEXPLODE,		// obelisk explodes
	EV_OBELISKPAIN,			// obelisk is in pain
	EV_INVUL_IMPACT,		// invulnerability sphere impact
	EV_JUICED,				// invulnerability juiced effect
	EV_LIGHTNINGBOLT,		// lightning bolt bounced of invulnerability sphere
//#endif

	EV_DEBUG_LINE,
	EV_STOPLOOPINGSOUND,
	EV_TAUNT,
	EV_TAUNT_YES,
	EV_TAUNT_NO,
	EV_TAUNT_FOLLOWME,
	EV_TAUNT_GETFLAG,
	EV_TAUNT_GUARDBASE,
	EV_TAUNT_PATROL,
	EV_MISSILE_TELEPORT,	// RWA: a missile went through a teleporter (both ends)
	EV_FOOTSTEP_SNOW,
	EV_FOOTSTEP_WOOD,
	EV_DAMAGEPLUM,			// RWA: floating damage number (QL)
	EV_MAX

} entity_event_t;


typedef enum {
	GTS_RED_CAPTURE,
	GTS_BLUE_CAPTURE,
	GTS_RED_RETURN,
	GTS_BLUE_RETURN,
	GTS_RED_TAKEN,
	GTS_BLUE_TAKEN,
	GTS_REDOBELISK_ATTACKED,
	GTS_BLUEOBELISK_ATTACKED,
	GTS_REDTEAM_SCORED,
	GTS_BLUETEAM_SCORED,
	GTS_REDTEAM_TOOK_LEAD,
	GTS_BLUETEAM_TOOK_LEAD,
	GTS_TEAMS_ARE_TIED,
	GTS_KAMIKAZE,
	// RWA: round modes (values after the stock ones so demos keep theirs)
	GTS_REDTEAM_WINS_ROUND,	// modelindex2 = winning client in Tourney Arena
	GTS_BLUETEAM_WINS_ROUND,	// modelindex2 = winning client in Tourney Arena
	GTS_ROUND_DRAW,
	GTS_LAST_STANDING,		// modelindex2 = team (or client in Tourney Arena) down to one
	GTS_INFECTED_BITE,		// RWA: Infected round starts
	GTS_INFECTED			// RWA: a survivor was infected
} global_team_sound_t;

// animations
typedef enum {
	BOTH_DEATH1,
	BOTH_DEAD1,
	BOTH_DEATH2,
	BOTH_DEAD2,
	BOTH_DEATH3,
	BOTH_DEAD3,

	TORSO_GESTURE,

	TORSO_ATTACK,
	TORSO_ATTACK2,

	TORSO_DROP,
	TORSO_RAISE,

	TORSO_STAND,
	TORSO_STAND2,

	LEGS_WALKCR,
	LEGS_WALK,
	LEGS_RUN,
	LEGS_BACK,
	LEGS_SWIM,

	LEGS_JUMP,
	LEGS_LAND,

	LEGS_JUMPB,
	LEGS_LANDB,

	LEGS_IDLE,
	LEGS_IDLECR,

	LEGS_TURN,

	TORSO_GETFLAG,
	TORSO_GUARDBASE,
	TORSO_PATROL,
	TORSO_FOLLOWME,
	TORSO_AFFIRMATIVE,
	TORSO_NEGATIVE,

	MAX_ANIMATIONS,

	LEGS_BACKCR,
	LEGS_BACKWALK,
	FLAG_RUN,
	FLAG_STAND,
	FLAG_STAND2RUN,

	MAX_TOTALANIMATIONS
} animNumber_t;


typedef struct animation_s {
	int		firstFrame;
	int		numFrames;
	int		loopFrames;			// 0 to numFrames
	int		frameLerp;			// msec between frames
	int		initialLerp;		// msec to get to first frame
	int		reversed;			// true if animation is reversed
	int		flipflop;			// true if animation should flipflop back to base
} animation_t;


// flip the togglebit every time an animation
// changes so a restart of the same anim can be detected
#define	ANIM_TOGGLEBIT		128


typedef enum {
	TEAM_FREE,
	TEAM_RED,
	TEAM_BLUE,
	TEAM_SPECTATOR,

	TEAM_NUM_TEAMS
} team_t;

typedef enum {
	TAG_NONE = 0,
	TAG_DONTSPAWN,
} tag_t;

// Time between location updates
#define TEAM_LOCATION_UPDATE_TIME		1000

// How many players on the overlay
#define TEAM_MAXOVERLAY		32

//team task
typedef enum {
	TEAMTASK_NONE,
	TEAMTASK_OFFENSE, 
	TEAMTASK_DEFENSE,
	TEAMTASK_PATROL,
	TEAMTASK_FOLLOW,
	TEAMTASK_RETRIEVE,
	TEAMTASK_ESCORT,
	TEAMTASK_CAMP
} teamtask_t;

// means of death
typedef enum {
	MOD_UNKNOWN,
	MOD_SHOTGUN,
	MOD_GAUNTLET,
	MOD_MACHINEGUN,
	MOD_GRENADE,
	MOD_GRENADE_SPLASH,
	MOD_ROCKET,
	MOD_ROCKET_SPLASH,
	MOD_PLASMA,
	MOD_PLASMA_SPLASH,
	MOD_RAILGUN,
	MOD_LIGHTNING,
	MOD_BFG,
	MOD_BFG_SPLASH,
	MOD_WATER,
	MOD_SLIME,
	MOD_LAVA,
	MOD_CRUSH,
	MOD_TELEFRAG,
	MOD_FALLING,
	MOD_SUICIDE,
	MOD_TARGET_LASER,
	MOD_TRIGGER_HURT,
#ifdef MISSIONPACK
	MOD_NAIL,
	MOD_CHAINGUN,
	MOD_PROXIMITY_MINE,
	MOD_KAMIKAZE,
	MOD_JUICED,
#endif
	MOD_GRAPPLE,
	MOD_THAW		// RWA: Freeze Tag thaw (appended to preserve existing values)
} meansOfDeath_t;


//---------------------------------------------------------

// gitem_t->type
typedef enum {
	IT_BAD,
	IT_WEAPON,				// EFX: rotate + upscale + minlight
	IT_AMMO,				// EFX: rotate
	IT_ARMOR,				// EFX: rotate + minlight
	IT_HEALTH,				// EFX: static external sphere + rotating internal
	IT_POWERUP,				// instant on, timer based
							// EFX: rotate + external ring that rotates
	IT_HOLDABLE,			// single use, holdable item
							// EFX: rotate + bob
	IT_PERSISTANT_POWERUP,
	IT_TEAM
} itemType_t;

#define MAX_ITEM_MODELS 4

typedef struct gitem_s {
	const char	*classname;	// spawning name
	char		*pickup_sound;
	char		*world_model[MAX_ITEM_MODELS];

	char		*icon;
	char		*pickup_name;	// for printing on pickup

	int			quantity;		// for ammo how much, or duration of powerup
	itemType_t  giType;			// IT_* flags

	int			const giTag;

	char		const *precaches;		// string of all models and images this item will use
	char		const *sounds;		// string of all sounds this item will use
} gitem_t;

// included in both the game dll and the client
extern	gitem_t	bg_itemlist[];
extern	int		bg_numItems;

gitem_t	*BG_FindItem( const char *pickupName );
gitem_t	*BG_FindItemForWeapon( weapon_t weapon );
gitem_t	*BG_FindItemForPowerup( powerup_t pw );
gitem_t	*BG_FindItemForHoldable( holdable_t pw );
#define	ITEM_INDEX(x) ((x)-bg_itemlist)

qboolean	BG_CanItemBeGrabbed( int gametype, const entityState_t *ent, const playerState_t *ps );


// content masks
#define	MASK_ALL				(-1)
#define	MASK_SOLID				(CONTENTS_SOLID)
#define	MASK_PLAYERSOLID		(CONTENTS_SOLID|CONTENTS_PLAYERCLIP|CONTENTS_BODY)
#define	MASK_DEADSOLID			(CONTENTS_SOLID|CONTENTS_PLAYERCLIP)
#define	MASK_WATER				(CONTENTS_WATER|CONTENTS_LAVA|CONTENTS_SLIME)
#define	MASK_OPAQUE				(CONTENTS_SOLID|CONTENTS_SLIME|CONTENTS_LAVA)
#define	MASK_SHOT				(CONTENTS_SOLID|CONTENTS_BODY|CONTENTS_CORPSE)


//
// entityState_t->eType
//
typedef enum {
	ET_GENERAL,
	ET_PLAYER,
	ET_ITEM,
	ET_MISSILE,
	ET_MOVER,
	ET_BEAM,
	ET_PORTAL,
	ET_SPEAKER,
	ET_PUSH_TRIGGER,
	ET_TELEPORT_TRIGGER,
	ET_INVISIBLE,
	ET_GRAPPLE,				// grapple hooked on wall
	ET_TEAM,

	ET_EVENTS				// any of the EV_* events can be added freestanding
							// by setting eType to ET_EVENTS + eventNum
							// this avoids having to set eFlags and eventNum
} entityType_t;

// Precomputed moduli so (time % TMOD_n) stays close to a multiple of 2*pi*n, keeping sin() pulses smooth.
#define TMOD_004  4272943
#define TMOD_075  2292106
#define TMOD_1000 5730265
#define TMOD_2000 5730265

void	BG_EvaluateTrajectory( const trajectory_t *tr, int atTime, vec3_t result );
void	BG_EvaluateTrajectoryDelta( const trajectory_t *tr, int atTime, vec3_t result );

void	BG_AddPredictableEventToPlayerstate( entity_event_t newEvent, int eventParm, playerState_t *ps, int entityNum );

void	BG_TouchJumpPad( playerState_t *ps, entityState_t *jumppad );

void	BG_PlayerStateToEntityState( playerState_t *ps, entityState_t *s, qboolean snap );
void	BG_PlayerStateToEntityStateExtraPolate( playerState_t *ps, entityState_t *s, int time, qboolean snap );

qboolean	BG_PlayerTouchesItem( playerState_t *ps, entityState_t *item, int atTime );


#define ARENAS_PER_TIER		4
#define MAX_ARENAS			1024
#define	MAX_ARENAS_TEXT		8192

#define MAX_BOTS			1024
#define MAX_BOTS_TEXT		8192


// Kamikaze

// 1st shockwave times
#define KAMI_SHOCKWAVE_STARTTIME		0
#define KAMI_SHOCKWAVEFADE_STARTTIME	1500
#define KAMI_SHOCKWAVE_ENDTIME			2000
// explosion/implosion times
#define KAMI_EXPLODE_STARTTIME			250
#define KAMI_IMPLODE_STARTTIME			2000
#define KAMI_IMPLODE_ENDTIME			2250
// 2nd shockwave times
#define KAMI_SHOCKWAVE2_STARTTIME		2000
#define KAMI_SHOCKWAVE2FADE_STARTTIME	2500
#define KAMI_SHOCKWAVE2_ENDTIME			3000
// radius of the models without scaling
#define KAMI_SHOCKWAVEMODEL_RADIUS		88
#define KAMI_BOOMSPHEREMODEL_RADIUS		72
// maximum radius of the models during the effect
#define KAMI_SHOCKWAVE_MAXRADIUS		1320
#define KAMI_BOOMSPHERE_MAXRADIUS		720
#define KAMI_SHOCKWAVE2_MAXRADIUS		704

// custom functions

int BG_sprintf( char *buf, const char *format, ... );
int ED_vsprintf( char *buffer, const char *fmt, va_list argptr );

char *Q_stristr( const char * str1, const char * str2 );

char *strtok( char *strToken, const char *strDelimit );
char *EncodedString( const char *str );
char *DecodedString( const char *str );

void BG_CleanName( const char *in, char *out, int outSize, const char *blankString );
char *BG_StripColor( char *string );

void Q_strcpy( char *dst, const char *src );
char *Q_stradd( char *dst, const char *src );
int Q_sscanf( const char *buffer, const char *fmt, ... );

qboolean replace1( const char match, const char replace, char *str );

qboolean  BigEndian( void );

//#endif // __BG_PUBLIC_H
