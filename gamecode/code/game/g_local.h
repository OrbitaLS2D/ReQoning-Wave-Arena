// Copyright (C) 1999-2000 Id Software, Inc.
//
// g_local.h -- local definitions for game module

#include "q_shared.h"
#include "bg_public.h"
#include "g_public.h"
#include "g_tuning.h"	// RWA: hard-coded gameplay numbers (former cvars)

//==================================================================

// the "gameversion" client command will print this plus compile date
#define	GAMEVERSION	"baserwa"

#define BODY_QUEUE_SIZE		8

#define INFINITE			1000000

#define	FRAMETIME			100					// msec
#define	CARNAGE_REWARD_TIME	3000
#define REWARD_SPRITE_TIME	2000

#define	INTERMISSION_DELAY_TIME	1000
#define	SP_INTERMISSION_DELAY_TIME	5000

// gentity->flags
#define	FL_GODMODE				0x00000010
#define	FL_NOTARGET				0x00000020
#define	FL_TEAMSLAVE			0x00000400	// not the first on the team
#define FL_NO_KNOCKBACK			0x00000800
#define FL_DROPPED_ITEM			0x00001000
#define FL_NO_BOTS				0x00002000	// spawn point not for bot use
#define FL_NO_HUMANS			0x00004000	// spawn point just for bots
#define FL_FORCE_GESTURE		0x00008000	// force gesture on client

// movers are things like doors, plats, buttons, etc
typedef enum {
	MOVER_POS1,
	MOVER_POS2,
	MOVER_1TO2,
	MOVER_2TO1
} moverState_t;

#define SP_PODIUM_MODEL		"models/mapobjects/podium/podium4.md3"

//============================================================================

typedef struct gentity_s gentity_t;
typedef struct gclient_s gclient_t;

struct gentity_s {
	entityState_t	s;				// communicated by server to clients
	entityShared_t	r;				// shared by both the server system and game

	// DO NOT MODIFY ANYTHING ABOVE THIS, THE SERVER
	// EXPECTS THE FIELDS IN THAT ORDER!
	//================================

	struct gclient_s	*client;			// NULL if not a client

	qboolean	inuse;

	const char	*classname;			// set in QuakeEd
	int			spawnflags;			// set in QuakeEd

	qboolean	neverFree;			// if true, FreeEntity will only unlink
									// bodyque uses this

	int			flags;				// FL_* variables

	const char	*model;
	const char	*model2;
	int			freetime;			// level.time when the object was freed
	
	int			eventTime;			// events will be cleared EVENT_VALID_MSEC after set
	qboolean	freeAfterEvent;
	qboolean	unlinkAfterEvent;

	qboolean	physicsObject;		// if true, it can be pushed by movers and fall off edges
									// all game items are physicsObjects, 
	float		physicsBounce;		// 1.0 = continuous bounce, 0.0 = no bounce
	int			clipmask;			// brushes with this content value will be collided against
									// when moving.  items and corpses do not collide against
									// players, for instance

	// movers
	moverState_t moverState;
	int			soundPos1;
	int			sound1to2;
	int			sound2to1;
	int			soundPos2;
	int			soundLoop;
	gentity_t	*parent;
	gentity_t	*nextTrain;
	gentity_t	*prevTrain;
	vec3_t		pos1, pos2;

	char		*message;

	int			timestamp;		// body queue sinking, etc

	float		angle;			// set in editor, -1 = up, -2 = down
	const char	*target;
	const char	*targetname;
	const char	*team;
	const char	*targetShaderName;
	const char	*targetShaderNewName;
	gentity_t	*target_ent;

	float		speed;
	vec3_t		movedir;

	int			nextthink;
	void		(*think)(gentity_t *self);
	void		(*reached)(gentity_t *self);	// movers call this when hitting endpoint
	void		(*blocked)(gentity_t *self, gentity_t *other);
	void		(*touch)(gentity_t *self, gentity_t *other, trace_t *trace);
	void		(*use)(gentity_t *self, gentity_t *other, gentity_t *activator);
	void		(*pain)(gentity_t *self, gentity_t *attacker, int damage);
	void		(*die)(gentity_t *self, gentity_t *inflictor, gentity_t *attacker, int damage, int mod);

	int			pain_debounce_time;
	int			fly_sound_debounce_time;	// wind tunnel
	int			last_move_time;

	int			health;

	qboolean	takedamage;

	int			damage;
	int			splashDamage;	// quad will increase this without increasing radius
	int			splashRadius;
	int			methodOfDeath;
	int			splashMethodOfDeath;

	int			count;

	gentity_t	*chain;
	gentity_t	*enemy;
	gentity_t	*activator;
	gentity_t	*teamchain;		// next entity in team
	gentity_t	*teammaster;	// master of the team

	int			rwaMissileTeleports;	// RWA: times this missile went through a teleporter
	qboolean	rwaMissileTeleported;	// RWA: this missile went through a teleporter (Interdimensional award)

#ifdef MISSIONPACK
	int			kamikazeTime;
	qboolean	rwaKamikazeTimer;	// RWA: kamikaze set off by the death timer (Dead Hand award)
	qboolean	rwaKamikazeAwarded;	// RWA: this explosion already gave its Kamikaze award
	int			kamikazeShockTime;
#endif

	int			watertype;
	int			waterlevel;

	int			noise_index;

	// timing variables
	float		wait;
	float		random;

	gitem_t		*item;			// for bonus items

	// team for spawn spot
	team_t		fteam;

	tag_t		tag;

	// RWA: Multitourney (mt / ReQ1v1) per-arena entity isolation
	int			rwaGameId;
	qboolean	rwaWasLinked;
	int			rwaClientExcludeMask;
};


typedef enum {
	CON_DISCONNECTED,
	CON_CONNECTING,
	CON_CONNECTED
} clientConnected_t;

typedef enum {
	SPECTATOR_NOT,
	SPECTATOR_FREE,
	SPECTATOR_FOLLOW,
	SPECTATOR_SCOREBOARD
} spectatorState_t;

typedef enum {
	TEAM_BEGIN,		// Beginning a team game, spawn at base
	TEAM_ACTIVE		// Now actively playing
} playerTeamStateState_t;

typedef struct {
	playerTeamStateState_t	state;

	int			location;

	int			captures;
	int			basedefense;
	int			carrierdefense;
	int			flagrecovery;
	int			fragcarrier;
	int			assists;

	float		lasthurtcarrier;
	float		lastreturnedflag;
	float		flagsince;
	float		lastfraggedcarrier;
	float		lastFlagFromBase;	// RWA: last time this player took the enemy flag from its base (Hero award)
} playerTeamState_t;

// the auto following clients don't follow a specific client
// number, but instead follow the first two active players
#define	FOLLOW_ACTIVE1	-1
#define	FOLLOW_ACTIVE2	-2

// client data that stays across multiple levels or tournament restarts
// this is achieved by writing all the data to cvar strings at game shutdown
// time and reading them back at connection time.  Anything added here
// MUST be dealt with in G_InitSessionData() / G_ReadSessionData() / G_WriteSessionData()
typedef struct {
	team_t		sessionTeam;
	int			spectatorTime;		// for determining next-in-line to play
	spectatorState_t	spectatorState;
	int			spectatorClient;	// for chasecam and follow mode
	int			wins, losses;		// tournament stats
	qboolean	teamLeader;			// true when this client is a team leader
	qboolean	queued;				// RWA: spectator waiting in line to play (TODO 37); spectatorTime orders the line
	qboolean	afk;				// RWA: away (/afk): a spectator out of line until /here
	int			rwaGameId;			// RWA: Multitourney arena index (0..rwaMtNumGames-1)
} clientSession_t;

//
#define MAX_NETNAME			36
#define	MAX_VOTE_COUNT		3

// client data that stays across multiple respawns, but is cleared
// on each level change or team change at ClientBegin()
typedef struct {
	clientConnected_t	connected;	
	usercmd_t	cmd;				// we would lose angles if not persistant
	int			wstatsRequestTime;	// RWA: last "wstats" answered (at most one a second)
	qboolean	localClient;		// true if "ip" info key is "localhost"
	qboolean	initialSpawn;		// the first spawn should be at a cool location
	qboolean	predictItemPickup;	// based on cg_predictItems userinfo
	qboolean	autoHop;			// RWA: based on cg_autoHop userinfo
	char		netname[MAX_NETNAME];
	int			maxHealth;			// for handicapping
	int			enterTime;			// level.time the client entered the game
	playerTeamState_t teamState;	// status in teamplay games
	int			voteCount;			// to prevent people from constantly calling votes
	int			teamVoteCount;		// to prevent people from constantly calling votes
	qboolean	teamInfo;			// send team overlay updates?
	int			voted;
	int			teamVoted;

	qboolean	inGame;
	int			scoreRequestTime;	// RWA: level.time of the last "score" answer (rate limit)
	qboolean	ready;				// RWA: ready-up during warmup (/ready)
	qboolean	muted;				// RWA: muted by !mute
} clientPersistant_t;

// RWA: per-player match stats for the scoreboard ("rwscores" / "rwwstats").
// Kept across respawns (ClientSpawn) and across team changes (ClientBegin
// keeps them for a player who is already in the game; the score does not).
// They start over with a new map (ClientConnect clears the client) and at the
// start of the match (G_WarmupEnd). Deaths are ps.persistant[PERS_KILLED] and
// follow the same rule.
typedef struct {
	int			kills;						// RWA: frags on enemies (no suicides, no team kills)
	int			damageGiven;				// RWA: damage to enemies: the whole hit, overkill included (health + armor absorbed)
	int			damageTaken;				// RWA: the same hits, received from enemies (mirrors damageGiven)
	int			thaws;						// RWA: phase C hook: teammates thawed (freeze modes)
	int			freezes;					// RWA: phase C hook: enemies frozen (freeze modes)
	int			shots[WP_NUM_WEAPONS];		// RWA: shots per weapon, counted where accuracy_shots is
	int			hits[WP_NUM_WEAPONS];		// RWA: hits per weapon, counted where accuracy_hits is
	int			weaponKills[WP_NUM_WEAPONS];	// RWA: enemy kills per weapon (from the means of death)
} rwaStats_t;

// RWA: Ratmod award tracking (Ratmod by Rodent Control, GPL v2).
#define RWA_VIEW_HISTORY	10		// RWA: Ratmod VIEWVECTOR_HISTORY (Aimbot award)
#define RWA_DAMAGE_HISTORY	16		// RWA: Ratmod DAMAGE_HISTORY (Vaporized award)

typedef struct {
	gentity_t	*target;			// RWA
	int			mod;				// RWA
	int			damage;				// RWA
	int			time;				// RWA
	qboolean	died;				// RWA: the hit killed the target
} rwaDamageRecord_t;

// RWA: kept across respawns and team changes; cleared with rwaStats
// (new map, first join of the map, start of the match). Client numbers are
// stored plus one, so zero means nobody.
typedef struct {
	int			counts[EAWARD_NUM_AWARDS];	// RWA: awards this match
	int			roundShotsBase;			// RWA: accuracy_shots at the start of the round
	int			roundHitsBase;			// RWA: accuracy_hits at the start of the round
	int			roundTakenBase;			// RWA: rwaStats.damageTaken at the start of the round
	qboolean	roundInRound;			// RWA: was playing when the round started
	int			kills;					// RWA: enemy kills (Kamikaze award)
	int			deaths;					// RWA: deaths (Kamikaze award)
	int			lastKiller;				// RWA: client that last killed this player, plus one
	int			lastDeathTime;			// RWA: level.time of the last death
	qboolean	gotRevenge;				// RWA: Revenge given since the last death
	int			multiKillCount;			// RWA: kills chained within CARNAGE_REWARD_TIME (Frags award)
	int			killStreak;				// RWA: enemy kills since the last death (sprees)
	int			strongmanBy;			// RWA: strongman candidate that last killed this player, plus one
} rwaAwardTrack_t;

// RWA: cleared on every respawn (ClientSpawn clears the client)
typedef struct {
	int			ratFragCounter;			// RWA: kills in a row with 30 health or less
	int			gauntSpree;				// RWA: gauntlet kills in a row (Berserker)
	int			dmgTakenImmortality;	// RWA: enemy damage taken since the last Immortality
	int			lastGroundTime;			// RWA: last time on the ground or in water
	int			lastTeleportTime;		// RWA: last time through a teleporter
	int			lastDmgGivenEntityNum;	// RWA: last enemy damaged
	int			lastDmgGivenTime;		// RWA
	int			lastDmgGivenMOD;		// RWA
	int			consecutiveHits;		// RWA: hits without a miss (Accuracy)
	int			consecutiveHitsWeapon;	// RWA: weapon those hits are counted for
	vec3_t		viewHistory[RWA_VIEW_HISTORY];	// RWA: view directions of recent frames (Aimbot)
	int			viewHead;				// RWA
	int			viewHistorySize;		// RWA
	rwaDamageRecord_t damageHistory[RWA_DAMAGE_HISTORY];	// RWA: recent damage given (Vaporized)
	int			damageHistoryHead;		// RWA
} rwaAwardLife_t;

// RWA: a single hit this big is an instant kill (telefrag, kamikaze: 100000),
// not a real hit. The scoreboard damage counts only what the target had then
// (G_Damage). Real weapon hits are at most a few hundred.
#define RWA_HIT_MAX		1000

// unlagged
#define NUM_CLIENT_HISTORY 18

typedef struct {
	vec3_t		mins, maxs;
	vec3_t		currentOrigin;
	int			leveltime;
} clientHistory_t;

// this structure is cleared on each ClientSpawn(),
// except for 'client->pers' and 'client->sess'
struct gclient_s {
	// ps MUST be the first element, because the server expects it
	playerState_t	ps;				// communicated by server to clients

	// the rest of the structure is private to game
	clientPersistant_t	pers;
	clientSession_t		sess;

	qboolean	readyToExit;		// wishes to leave the intermission

	qboolean	noclip;
	qboolean	rwaEliminated;		// RWA: out until next round (round-based modes)
	qboolean	rwaFrozen;			// RWA: frozen in place (Freeze Tag modes)
	qboolean	rwaFreezeRespawn;	// RWA: frozen shell removed by the environment; respawn alive (QL)
	int			rwaRoundDamage;		// RWA: CA damage toward the next +1 per 100 (survives respawn)
	qboolean	rwaThawSpawning;	// RWA: thawing respawn bypasses late-joiner elimination
	int			rwaSpawnRetryTime;	// RWA: round modes: no free spawn spot yet, retry ClientSpawn at this level.time (0 = not waiting)
	int			rwaSpawnRetries;	// RWA: spawns deferred in a row; after RWA_MAX_SPAWN_RETRIES a spot near a player is allowed
	qboolean	rwaRoundStartSpawn;	// RWA: deferred while a round was being set up, so a later retry is not a mid-round join
	int			rwaFreezeTime;		// RWA: level.time when frozen
	int			rwaThawTimeLeft;	// RWA: remaining thaw msec
	int			rwaThawHelper;		// RWA: clientNum currently thawing this player (-1 = none)
	int			rwaThawHudTime;		// RWA: level.time until helper thaw HUD bar expires

	int			lastCmdTime;		// level.time of last usercmd_t, for EF_CONNECTION
									// we can't just use pers.lastCommand.time, because
									// of the g_sycronousclients case
	int			buttons;
	int			oldbuttons;
	int			latched_buttons;

	vec3_t		oldOrigin;

	// sum up damage over an entire frame, so
	// shotgun blasts give a single big kick
	int			damage_armor;		// damage absorbed by armor
	int			damage_blood;		// damage taken out of health
	int			damage_knockback;	// impact damage
	vec3_t		damage_from;		// origin for vector calculation
	qboolean	damage_fromWorld;	// if true, don't use the damage_from vector

	int			accurateCount;		// for "impressive" reward sound

	int			accuracy_shots;		// total number of shots
	int			accuracy_hits;		// total number of hits

	rwaStats_t	rwaStats;			// RWA: scoreboard stats (see rwaStats_t)
	rwaAwardTrack_t	awardTrack;		// RWA: Ratmod award state that outlives a respawn
	rwaAwardLife_t	awardLife;		// RWA: Ratmod award state for this life

	//
	int			lastkilled_client;	// last client that this client killed
	int			lasthurt_client;	// last client that damaged this client
	int			lasthurt_mod;		// type of damage the client did

	// timers
	int			respawnTime;		// can respawn when time > this, force after g_forcerespwan
	int			inactivityTime;		// kick players when time > this
	qboolean	inactivityWarning;	// qtrue if the five seoond warning has been given
	int			rewardTime;			// clear the EF_AWARD_IMPRESSIVE, etc when time > this

	int			airOutTime;

	int			lastKillTime;		// for multiple kill rewards

	qboolean	fireHeld;			// used for hook
	gentity_t	*hook;				// grapple hook if out

	int			switchTeamTime;		// time the player switched teams

	// timeResidual is used to handle events that happen every second
	// like health / armor countdowns and regeneration
	int			timeResidual;

#ifdef MISSIONPACK
	gentity_t	*persistantPowerup;
	int			portalID;
	int			ammoTimes[WP_NUM_WEAPONS];
	int			invulnerabilityTime;
#endif

	char		*areabits;
	unsigned int grapple_release_time;

	// unlagged
	clientHistory_t	history[ NUM_CLIENT_HISTORY ];
	clientHistory_t	saved;

	int			historyHead;
	int			frameOffset;
	int			lastUpdateFrame;

	// hitsounds
	struct {
		int		team;
		int		enemy;
		int		amount;
	} damage;
};


//
// this structure is cleared as each map is entered
//
#define	MAX_SPAWN_VARS			64
#define	MAX_SPAWN_VARS_CHARS	4096

#define NUM_SPAWN_SPOTS MAX_GENTITIES
#define SPAWN_SPOT_INTERMISSION NUM_SPAWN_SPOTS-1

// RWA: Multitourney (mt / ReQ1v1) per-arena state
#define RWA_MT_MAX_GAMES	6
#define RWA_MT_GAMEID_ANY	(-1)
typedef struct {
	int		numPlayers;
	int		clients[2];
	int		clientMask;
} rwaMtGame_t;

typedef struct {
	struct gclient_s	*clients;		// [maxclients]

	struct gentity_s	*gentities;
	int			gentitySize;
	int			num_entities;		// current number, <= MAX_GENTITIES

	int			warmupTime;			// restart match at this time

	fileHandle_t	logFile;

	// store latched cvars here that we want to get at often
	int			maxclients;

	int			framenum;
	int			time;					// in msec
	int			previousTime;			// so movers can back up when blocked

	int			startTime;				// level.time the map was started
	int			msec;					// current frame duration

	int			teamScores[TEAM_NUM_TEAMS];
	gentity_t	*rwaKamikaze;		// RWA: kamikaze explosion dealing damage right now (awards)
	qboolean	teamLocked[TEAM_NUM_TEAMS];	// RWA: /lock (TODO 10); cleared on every map load, and when the team is empty
	int			lastTeamLocationTime;		// last time of client team location update

	qboolean	newSession;				// don't use any old session data, because
										// we changed gametype

	qboolean	restarted;				// waiting for a map_restart to fire

	// RWA: a queued map change that the engine may refuse (see G_QueueMapCommand).
	// restarted freezes the game only until the engine has begun the change; if it
	// has not within RWA_MAPCMD_TIMEOUT_MS of engine time, G_MapCommandWatchdog gives up.
	qboolean	rwaMapCmdPending;
	int			rwaMapCmdTime;			// level.time when the command was queued
	int			rwaMapCmdFlags;			// RWA_MAPCMD_*
	char		rwaMapCmdWhat[MAX_QPATH];	// map (or action) named in the failure message
	int			rwaDust;		// RWA: worldspawn enableDust (CS_GAMEFX)
	int			rwaBreath;		// RWA: worldspawn enableBreath (CS_GAMEFX)
	qboolean	rwaExitReload;			// ExitLevel moved clients to CON_CONNECTING; a refused change must reload

	int			numConnectedClients;
	int			numNonSpectatorClients;	// includes connecting clients
	int			numPlayingClients;		// connected, non-spectators
	int			sortedClients[MAX_CLIENTS];		// sorted by score
	int			follow1, follow2;		// clientNums for auto-follow spectators

	int			snd_fry;				// sound index for standing in lava

	int			warmupModificationCount;	// for detecting if g_warmup is changed

	// voting state
	char		voteString[MAX_CVAR_VALUE_STRING];
	char		voteDisplayString[MAX_CVAR_VALUE_STRING];
	int			voteTime;				// level.time vote was called
	int			voteExecuteTime;		// time the vote is executed
	int			voteYes;
	int			voteNo;
	int			voteKickTarget;		// RWA: target client for kick/clientkick vote (-1 if none)
	qboolean	voteKickByAdmin;	// RWA: L4+ vote-kick on protected player -> 'You were kicked by admin'
	int			numVotingClients;		// set by CalculateRanks

	// team voting state
	char		teamVoteString[2][MAX_STRING_CHARS];
	int			teamVoteTime[2];		// level.time vote was called
	int			teamVoteYes[2];
	int			teamVoteNo[2];
	int			numteamVotingClients[TEAM_NUM_TEAMS];// set by CalculateRanks

	// spawn variables
	qboolean	spawning;				// the G_Spawn*() functions are valid
	int			numSpawnVars;
	char		*spawnVars[MAX_SPAWN_VARS][2];	// key / value pairs
	int			numSpawnVarChars;
	char		spawnVarChars[MAX_SPAWN_VARS_CHARS];

	// intermission state
	int			overtimePeriods;	// RWA: overtime periods added this match (overtime mode rule)

	// RWA: shared round state machine (g_rwa_rounds.c)
	rwaRoundState_t	roundState;
	int			roundNum;
	int			roundStateTime;
	int			roundWinner;
	int			roundAliveRed;
	int			roundAliveBlue;
	int			infectedLast;			// RWA: Infected: previous round's last survivor (-1 if none)
	int			infectedSpreadTime;		// RWA: Infected: level.time of last infection or round start
	qboolean	infectedSpreadWarned;	// RWA: Infected: 10s spread warning already sent

	// RWA: Multitourney (mt / ReQ1v1) state (g_rwa_mt.c)
	int			rwaMtNumGames;
	int			rwaMtCurrentGame;
	rwaMtGame_t	rwaMtGames[RWA_MT_MAX_GAMES];
	int			intermissionQueued;		// intermission was qualified, but
										// wait INTERMISSION_DELAY_TIME before
										// actually going there so the last
										// frag can be watched.  Disable future
										// kills during this delay
	int			intermissiontime;		// time the intermission was started
	qboolean	readyToExit;			// at least one client wants to exit
	int			exitTime;
	
	vec3_t		intermission_origin;	// also used for spectator spawns
	vec3_t		intermission_angle;
	qboolean	intermission_spot;

	// RWA: end-of-match pool map vote (up to 3 maps, no mode change)
	qboolean	mapVoteActive;
	int			mapVoteCount;
	char		mapVoteNames[3][MAX_QPATH];
	int			mapVoteTally[3];
	int			mapVoteModes[3];	// RWA: bg_modeTable index the slot plays in
	int			mapVoteLines[3];	// RWA: pool line of the slot, 0 = not a pool line
	int			mapVoteChoice[MAX_CLIENTS];	// 1-based slot, 0 = none

	qboolean	locationLinked;			// target_locations get linked
	gentity_t	*locationHead;			// head of the location list
	int			bodyQueIndex;			// dead bodies
	gentity_t	*bodyQue[BODY_QUEUE_SIZE];
#ifdef MISSIONPACK
	int			portalSequence;
#endif

	// spawn spots
	gentity_t	*spawnSpots[NUM_SPAWN_SPOTS];
	int			numSpawnSpots;
	int			numSpawnSpotsTeam;
	int			numSpawnSpotsFFA;

	// map rotation
	qboolean	denyMapRestart;

	// unlagged
	int			frameStartTime;

	int			queueCheckTime;		// RWA: next time G_CheckQueue looks for a free slot

} level_locals_t;


//
// g_spawn.c
//
qboolean	G_SpawnString( const char *key, const char *defaultString, char **out );
// spawn string returns a temporary reference, you must CopyString() if you want to keep it
qboolean	G_SpawnFloat( const char *key, const char *defaultString, float *out );
qboolean	G_SpawnInt( const char *key, const char *defaultString, int *out );
qboolean	G_SpawnVector( const char *key, const char *defaultString, float *out );
void		G_SpawnEntitiesFromString( void );
char *G_NewString( const char *string );

//
// g_cmds.c
//
void Cmd_Score_f (gentity_t *ent);
void StopFollowing( gentity_t *ent, qboolean release );
void BroadcastTeamChange( gclient_t *client, team_t oldTeam );
const char *G_TeamDisplayName( team_t team );	// RWA: g_redteam / g_blueteam or Red / Blue, colored
qboolean SetTeam( gentity_t *ent, const char *s );
void Cmd_FollowCycle_f( gentity_t *ent, int dir );
void G_RevertVote( gclient_t *client );

//
// g_items.c
//
qboolean Registered( gitem_t *item );
void G_CheckTeamItems( void );
void G_RunItem( gentity_t *ent );
void RespawnItem( gentity_t *ent );
int SpawnTime( gentity_t *ent, qboolean firstSpawn );

void UseHoldableItem( gentity_t *ent );
void PrecacheItem (gitem_t *it);
gentity_t *Drop_Item( gentity_t *ent, gitem_t *item, float angle );
gentity_t *LaunchItem( gitem_t *item, vec3_t origin, vec3_t velocity );
void SetRespawn (gentity_t *ent, float delay);
void G_SpawnItem (gentity_t *ent, gitem_t *item);
void FinishSpawningItem( gentity_t *ent );
void Think_Weapon (gentity_t *ent);
int ArmorIndex (gentity_t *ent);
void Touch_Item (gentity_t *ent, gentity_t *other, trace_t *trace);

void ClearRegisteredItems( void );
void RegisterItem( gitem_t *item );
void SaveRegisteredItems( void );

//
// g_utils.c
//
int		G_ModelIndex( const char *name );
int		G_SoundIndex( const char *name );
void	G_TeamCommand( team_t team, const char *cmd );
void	G_KillBox (gentity_t *ent);
gentity_t *G_Find (gentity_t *from, int fieldofs, const char *match);
gentity_t *G_PickTarget (const char *targetname);
void	G_UseTargets (gentity_t *ent, gentity_t *activator);
void	G_SetMovedir ( vec3_t angles, vec3_t movedir);

void	G_InitGentity( gentity_t *e );
gentity_t	*G_Spawn (void);
gentity_t *G_TempEntity( vec3_t origin, int event );
void	G_Sound( gentity_t *ent, int channel, int soundIndex );
void	G_FreeEntity( gentity_t *e );
qboolean	G_EntitiesFree( void );

void	G_TouchTriggers (gentity_t *ent);
void	G_TouchSolids (gentity_t *ent);

float	*tv (float x, float y, float z);
char	*vtos( const vec3_t v );

float vectoyaw( const vec3_t vec );

void G_AddPredictableEvent( gentity_t *ent, entity_event_t event, int eventParm );
void G_AddEvent( gentity_t *ent, int event, int eventParm );
void G_SetOrigin( gentity_t *ent, vec3_t origin );
void AddRemap(const char *oldShader, const char *newShader, float timeOffset);
const char *BuildShaderStateConfig( void );

//
// g_combat.c
//
qboolean CanDamage (gentity_t *targ, vec3_t origin);
void G_Damage (gentity_t *targ, gentity_t *inflictor, gentity_t *attacker, vec3_t dir, vec3_t point, int damage, int dflags, int mod);
void G_DamagePlum( gentity_t *attacker, const vec3_t origin, int damage, int weapon );	// RWA: QL damage numbers
extern int rwaShotgunPlum[MAX_CLIENTS];	// RWA
void G_RwaStatShot( gentity_t *ent, int weapon, int count );	// RWA: per-weapon shot counter (scoreboard)
void G_RwaStatHit( gentity_t *ent, int weapon );				// RWA: per-weapon hit counter (scoreboard)
qboolean G_RadiusDamage (vec3_t origin, gentity_t *attacker, float damage, float radius, gentity_t *ignore, int mod);
int G_InvulnerabilityEffect( gentity_t *targ, vec3_t dir, vec3_t point, vec3_t impactpoint, vec3_t bouncedir );
void G_SetupTeleporterPrediction( void );	// RWA: g_trigger.c
void body_die( gentity_t *self, gentity_t *inflictor, gentity_t *attacker, int damage, int meansOfDeath );
void G_AwardEAward( gentity_t *player, extAward_t award );				// RWA: Ratmod awards
void G_CheckKamikazeAward( gentity_t *attacker, int killsBefore, int deathsBefore );	// RWA
void G_CheckAccuracyAward( gentity_t *ent, int oldAccuracyHits );		// RWA
void G_AwardStoreView( gclient_t *client );							// RWA: Aimbot award view history
void G_AwardsReset( gclient_t *client );								// RWA: clear the award state with rwaStats
void TossClientItems( gentity_t *self );
#ifdef MISSIONPACK
void TossClientPersistantPowerups( gentity_t *self );
#endif
void TossClientCubes( gentity_t *self );

// damage flags
#define DAMAGE_RADIUS				0x00000001	// damage was indirect
#define DAMAGE_NO_ARMOR				0x00000002	// armor does not protect from this damage
#define DAMAGE_NO_KNOCKBACK			0x00000004	// do not affect velocity, just view angles
#define DAMAGE_NO_PROTECTION		0x00000008  // armor, shields, invulnerability, and godmode have no effect
#ifdef MISSIONPACK
#define DAMAGE_NO_TEAM_PROTECTION	0x00000010  // armor, shields, invulnerability, and godmode have no effect
#endif

//
// g_missile.c
//
void G_RunMissile( gentity_t *ent );

gentity_t *fire_blaster (gentity_t *self, vec3_t start, vec3_t aimdir);
gentity_t *fire_plasma (gentity_t *self, vec3_t start, vec3_t aimdir);
gentity_t *fire_grenade (gentity_t *self, vec3_t start, vec3_t aimdir);
gentity_t *fire_rocket (gentity_t *self, vec3_t start, vec3_t dir);
gentity_t *fire_bfg (gentity_t *self, vec3_t start, vec3_t dir);
gentity_t *fire_grapple (gentity_t *self, vec3_t start, vec3_t dir);
#ifdef MISSIONPACK
gentity_t *fire_nail( gentity_t *self, vec3_t start, vec3_t forward, vec3_t right, vec3_t up );
gentity_t *fire_prox( gentity_t *self, vec3_t start, vec3_t aimdir );
#endif


//
// g_mover.c
//
void G_RunMover( gentity_t *ent );
void Touch_DoorTrigger( gentity_t *ent, gentity_t *other, trace_t *trace );

//
// g_trigger.c
//
void trigger_teleporter_touch (gentity_t *self, gentity_t *other, trace_t *trace );


//
// g_misc.c
//
void TeleportPlayer( gentity_t *player, vec3_t origin, vec3_t angles );
#ifdef MISSIONPACK
void DropPortalSource( gentity_t *ent );
void DropPortalDestination( gentity_t *ent );
#endif


//
// g_weapon.c
//
qboolean LogAccuracyHit( gentity_t *target, gentity_t *attacker );
void CalcMuzzlePoint ( gentity_t *ent, vec3_t forward, vec3_t right, vec3_t up, vec3_t muzzlePoint );
void SnapVectorTowards( vec3_t v, vec3_t to );
qboolean CheckGauntletAttack( gentity_t *ent );
void Weapon_HookFree (gentity_t *ent);
void Weapon_HookThink (gentity_t *ent);


//
// g_client.c
//
int TeamCount( int ignoreClientNum, team_t team );
int TeamConnectedCount( int ignoreClientNum, team_t team );
int TeamLeader( team_t team );
team_t PickTeam( int ignoreClientNum );
team_t RWA_PickTeam( int ignoreClientNum, qboolean isBot );	// RWA: PickTeam, but a human counts humans first
int RWA_TeamHumanCount( int ignoreClientNum, team_t team );	// RWA: like TeamCount, humans only
void SetClientViewAngle( gentity_t *ent, vec3_t angle );
gentity_t *SelectSpawnPoint( gentity_t *ent, vec3_t avoidPoint, vec3_t origin, vec3_t angles );
gentity_t *RWA_PickRankedSpawn( const gentity_t *ent, team_t classTeam, int initial, team_t enemyTeam, vec3_t origin, vec3_t angles );	// RWA: QL spawn picker
void CopyToBodyQue( gentity_t *ent );
void respawn (gentity_t *ent);
void BeginIntermission (void);
void InitBodyQue (void);
void ClientBackupStats(gentity_t *ent, int *weapon, qboolean *god, int *persistantPW, int *portalID, int stats[MAX_STATS], int ammo[MAX_WEAPONS], int powerups[MAX_POWERUPS]);
void ClientRestoreStats(gentity_t *ent, int *weapon, qboolean *god, int *persistantPW, int *portalID, int stats[MAX_STATS], int ammo[MAX_WEAPONS], int powerups[MAX_POWERUPS]);
void ClientSpawn( gentity_t *ent );
void G_GenericDeathCleanup( gentity_t *self );
void player_die (gentity_t *self, gentity_t *inflictor, gentity_t *attacker, int damage, int mod);
void AddScore( gentity_t *ent, vec3_t origin, int score );
void CalculateRanks( void );
qboolean SpotWouldTelefrag( gentity_t *spot );

//
// g_svcmds.c
//
qboolean	ConsoleCommand( void );
// RWA: G_ProcessIPBans / G_FilterPacket retired (replaced by banlist.txt in engine sv_admin.c)

//
// g_weapon.c
//
void FireWeapon( gentity_t *ent );
#ifdef MISSIONPACK
void G_StartKamikaze( gentity_t *ent );
#endif

//
// g_cmds.c
//
void DeathmatchScoreboardMessage( gentity_t *ent );

//
// g_main.c
//
void MoveClientToIntermission( gentity_t *ent );
void FindIntermissionPoint( void );
void SetLeader( team_t team, int client );
void CheckTeamLeader( team_t team );
void G_RunThink (gentity_t *ent);
void QDECL G_LogPrintf( const char *fmt, ... );
void QDECL G_Printf( const char *fmt, ... );
void QDECL G_Error( const char *fmt, ... );
void G_BroadcastServerCommand( int ignoreClient, const char *command );

// RWA: shared round system (g_rwa_rounds.c)
void G_RoundInit( void );
void G_RoundFrame( void );
void G_RoundOnWarmupEnd( void );
void G_RoundOnClientSpawn( gentity_t *ent );
void G_RoundOnClientDeath( gentity_t *ent );
void G_RoundOnClientDisconnect( gentity_t *ent );
void G_RoundEliminateClient( gentity_t *ent );
void G_RoundPickFollowTarget( gentity_t *ent );
qboolean G_RoundTeamHasLivingMate( gentity_t *ent );	// RWA
qboolean G_RoundLockedToFollow( gentity_t *ent );	// RWA: eliminated player must follow a living teammate
qboolean G_RoundIsAlive( int clientNum );
qboolean G_RoundIsCountdown( void );
void G_RoundUpdateAttackLockout( gclient_t *client );	// RWA: block weapon fire during the countdown before each round
qboolean G_RoundBlockDamage( void );
void G_RoundUpdateConfigstring( void );
void G_RoundRefreshCounts( void );

// RWA: Freeze Tag & fast grapple helpers (g_rwa_freeze.c)
void G_FreezePlayer( gentity_t *self, gentity_t *inflictor, gentity_t *attacker, int meansOfDeath );
void G_FreezeThaw( gentity_t *ent, gentity_t *helper );
void G_FreezeThink( gentity_t *ent, int msec );
void G_FreezeClearClient( gclient_t *cl );
qboolean G_FreezeEnvironmentalDamage( gentity_t *targ, int mod );	// RWA: QL frozen body in lava/void/crush
int G_GrappleSpeed( void );
int G_GrapplePull( void );
int G_GrappleDelayMs( void );
void ClearBodyQue( void );	// RWA: exported from g_main.c for round cleanup

// RWA: mode system (g_main.c / g_svcmds.c)
void G_InitMode( void );
void G_UpdateRwaConfigstrings( void );	// RWA: CS_AVAILMODES + CS_GAMEFX
const char *G_CurrentModeName( void );
void G_ModeList( char *buf, int bufSize, qboolean votableOnly );
void Svcmd_Mode_f( void );
const bg_mode_t *G_Mode( void );
void G_RunFlagPhysics( gentity_t *flag );	// RWA: QL 1-Flag flag physics
void Team_TouchCaptureZone( gentity_t *zone, gentity_t *other, trace_t *trace );	// RWA
int Team_TouchOurFlagDropped( gentity_t *ent, gentity_t *other, team_t team, gentity_t *droppedFlag, int points );
int G_AmmoRespawnSeconds( void );			// RWA: QL ammo respawn per mode, 0 = stock				// RWA: rules of the running mode, never NULL
void G_CaptureLimitAdmin( void );			// RWA: remember admin score-limit overrides from config
void G_ApplyLimitBaseline( int restart );	// RWA: next map restores mode default unless admin override
void G_ShutdownLimitVotes( int restart );	// RWA: drop current-map score-limit votes on map change
qboolean G_ConsoleMapLimit( void );			// RWA: rwa_maplimit, used by a passed score-limit vote
void G_NoteLimitCvarChanges( void );		// RWA: an admin change to a score limit becomes the override
void G_MakeScoreLimitVotesTemporary( void );	// RWA: passed score-limit votes last for this map only
void G_MakeSpectateVotesExecute( void );	// RWA: passed spectate vote runs forceteam <client> spectator
int G_MaxTeamPlayers( void );					// RWA: g_maxTeamPlayers and the mode's teamSize rule, 0 = no limit
qboolean G_TeamLocked( team_t team );			// RWA: red / blue locked with /lock (an empty team unlocks itself)
qboolean G_QueueEligible( const gclient_t *client );	// RWA: g_main.c, spectator in line to play (TODO 37)
int G_QueueCompare( const gclient_t *a, const gclient_t *b );	// RWA: below zero when a is ahead of b in line
int G_QueuePosition( const gclient_t *client );	// RWA: place in line from 1, 0 = not in line
gclient_t *G_NextInLine( void );				// RWA: first in line, or NULL
qboolean G_TeamHasRoom( team_t team, qboolean human );	// RWA: the team (or the FFA game) can take one more player
void G_CheckQueue( void );						// RWA: put the first in line in the game when a slot is free
void G_GiveStartWeapons( gclient_t *client );	// RWA: step 2

// RWA: Multitourney (mt / ReQ1v1) (g_rwa_mt.c)
void		G_MT_Init( void );
qboolean	G_MT_ValidGameId( int gameId );
qboolean	G_MT_EntityInGame( const gentity_t *ent, int gameId );
qboolean	G_MT_SameGame( int c1, int c2 );
int			G_MT_MaxPlayingClients( void );
void		G_MT_SetGameIdMask( gentity_t *ent, int gameId );
void		G_MT_LinkGameId( int gameId );
void		G_MT_UpdateGames( void );
void		G_MT_CalculateRanks( void );
qboolean	G_MT_ScoreIsTied( void );
void		G_MT_AdjustScoresAndRepair( void );
void		G_MT_Cmd_Game_f( gentity_t *ent );

// RWA: map pool / rotation / mode-vote apply / end-of-match map vote (g_mappool.c)
void G_MappoolReload( qboolean silent );	// RWA: reads server_mapPoolFile
void G_MappoolSeedRng( void );	// RWA: seed vote/pool PRNG once per game init
qboolean G_RotationAdvance( qboolean keepIfCurrent );	// RWA: server_rotation 0/1 pick; qfalse = use nextmap
qboolean G_RotationPoolActive( void );	// RWA: server_rotation 1 with a usable pool
qboolean G_RotationRotate( int line );	// RWA: rotate [line] (admin / passed nextmap vote)
qboolean G_MapVoteFinish( void );	// RWA: ExitLevel: load the ballot winner
qboolean G_ArenaSupportsMode( const char *map, const bg_mode_t *m );
qboolean G_MapFitsMode( const char *map, const bg_mode_t *m );
qboolean RWA_ValidMapName( const char *map );	// RWA: shared map-name filter
qboolean RWA_ReadyPhase( void );	// RWA: warmup ready-up is running (g_main.c)
qboolean RWA_ClientReady( const gclient_t *cl );	// RWA: counts as ready (bots always do)
void G_ApplyModeNow( const bg_mode_t *m, const char *map );
void G_StartMapVote( void );
int G_MapVoteExitTime( void );	// RWA: when the intermission ends during a map vote (0 = no vote)
qboolean G_CastMapVote( gentity_t *ent, int choice );
void G_MapVoteSetCS( void );
void G_MapVotePulse( void );
void Svcmd_MappoolReload_f( void );
void G_MappoolPrintToClient( int clientNum );	// RWA: !mappool
void Svcmd_ReadyAll_f( void );	// RWA: !allready
void Svcmd_Abort_f( void );	// RWA: !abort
void Svcmd_ApplyMode_f( void );
void G_CheckAvailableVotes( void );	// RWA: warn once about unknown server_availableVotes names
void G_EnforceDevOnlyCvars( void );	// RWA

//
// g_client.c
//
const char *ClientConnect( int clientNum, qboolean firstTime, qboolean isBot );
qboolean ClientUserinfoChanged( int clientNum );
void ClientDisconnect( int clientNum );
void ClientBegin( int clientNum );
void ClientCommand( int clientNum );

//
// g_active.c
//
void ClientThink( int clientNum );
void ClientEndFrame( gentity_t *ent );
void G_RunClient( gentity_t *ent );

//
// g_team.c
//
qboolean OnSameTeam( gentity_t *ent1, gentity_t *ent2 );
void Team_CheckDroppedItem( gentity_t *dropped );
qboolean CheckObeliskAttack( gentity_t *obelisk, gentity_t *attacker );
void Team_ResetFlags( void );

//
// g_mem.c
//
void *G_Alloc( size_t size );
void G_InitMemory( void );
void Svcmd_GameMem_f( void );

//
// g_session.c
//
void G_InitWorldSession( void );
void G_WriteSessionData( void );

void G_InitSessionData( gclient_t *client, const char *team, qboolean isBot );
void G_ReadClientSessionData( gclient_t *client );
void G_WriteClientSessionData( gclient_t *client );
void G_ClearClientSessionData( gclient_t *client );

//
// g_arenas.c
//
void UpdateTournamentInfo( void );
void SpawnModelsOnVictoryPads( void );
void Svcmd_AbortPodium_f( void );

//
// g_unlagged.c
//
void G_ResetHistory( gentity_t *ent );
void G_StoreHistory( gentity_t *ent );
void G_TimeShiftAllClients( int time, gentity_t *skip );
void G_UnTimeShiftAllClients( gentity_t *skip );
void G_DoTimeShiftFor( gentity_t *ent );
void G_UndoTimeShiftFor( gentity_t *ent );
void G_UnTimeShiftClient( gentity_t *client );
void G_PredictPlayerMove( gentity_t *ent, float frametime );

//
// g_bot.c
//
void G_InitBots( qboolean restart );
const char *G_GetArenaInfoByMap( const char *map );
int G_GetArenaCount( void );	// RWA: for end-of-match vote top-up
const char *G_GetArenaInfoByNumber( int n );	// RWA
char *G_GetBotInfoByNumber( int num );
char *G_GetBotInfoByName( const char *name );
void G_CheckBotSpawn( void );
qboolean G_BotsAllJoined( void );	// RWA: single player start countdown
qboolean RWA_TeamHasBot( team_t team );	// RWA: g_bot.c, a bot is on this team (or in the FFA game)
void RWA_MakeRoomForHuman( int clientNum, team_t team );	// RWA: g_bot.c, over g_maxTeamPlayers / g_maxPlayers: kick a bot
void G_RemoveQueuedBotBegin( int clientNum );
qboolean G_BotConnect( int clientNum, qboolean restart );
void Svcmd_AddBot_f( void );
void Svcmd_BotList_f( void );
// RWA: BotInterbreedEndMatch removed with the legacy bot AI

// ai_rwa_main.c (RWA: clean-room RWA bot AI, see ai_rwa.h)
#define MAX_FILEPATH			144

//bot settings
typedef struct bot_settings_s
{
	char characterfile[MAX_FILEPATH];
	float skill;
	char team[MAX_FILEPATH];
} bot_settings_t;

int BotAISetup( int restart );
int BotAIShutdown( int restart );
int BotAILoadMap( int restart );
qboolean BotAISetupClient(int client, struct bot_settings_s *settings, qboolean restart);
int BotAIShutdownClient( int client, qboolean restart );
int BotAIStartFrame( int time );
// RWA: BotTestAAS (bot_testsolid debug) removed with the legacy bot AI


// g_mappool.c
#define SV_ROTATION "sessionMapIndex"	// RWA: next pool line (1-based) of server_mapPoolFile
void G_LoadMap( const char *map );
// RWA: queue a map change/restart and freeze only until the engine has begun it
#define RWA_MAPCMD_TIMEOUT_MS	3000	// engine time to wait before treating the command as refused
#define RWA_MAPCMD_SETPENDING	1		// the game set g_modePending for this change: clear it on refusal
#define RWA_MAPCMD_LATCHGT		2		// the game latched g_gametype for this change: reset it on refusal
#define RWA_MAPCMD_NOFALLBACK	4		// this is already the fallback reload: do not try another
void G_QueueMapCommand( const char *cmd, const char *what, int flags );
void G_QueueNextmap( void );	// RWA: vstr nextmap through the map-command watchdog
void G_MapCommandWatchdog( int engineTime );
qboolean G_MapExist( const char *map );
int G_GametypeForName( const char *s ); /* RWA-GT */
const char *G_NameForGametype( int gt ); /* RWA-GT */

// custom weapons
void G_RegisterWeapon( void );
qboolean G_RemoveAmmo( gitem_t *item );
qboolean G_RemoveItem( gitem_t *item );
qboolean G_RemovePowerup( gitem_t *item );
void G_SetInfiniteAmmo ( gclient_t *client );
void Hook_Fire( gentity_t *ent );

#include "g_team.h" // teamplay specific stuff

extern	level_locals_t	level;
extern	gentity_t		g_entities[MAX_GENTITIES];

#define	FOFS(x) ((intptr_t)&(((gentity_t *)0)->x))

#define EXTERN_G_CVAR
	#include "g_cvar.h"
#undef EXTERN_G_CVAR

void	trap_Print( const char *text );
void	trap_Error( const char *text );
int		trap_Milliseconds( void );
int		trap_RealTime( qtime_t *qtime );
int		trap_Argc( void );
void	trap_Argv( int n, char *buffer, int bufferLength );
void	trap_Args( char *buffer, int bufferLength );
int		trap_FS_FOpenFile( const char *qpath, fileHandle_t *f, fsMode_t mode );
void	trap_FS_Read( void *buffer, int len, fileHandle_t f );
void	trap_FS_Write( const void *buffer, int len, fileHandle_t f );
void	trap_FS_FCloseFile( fileHandle_t f );
int		trap_FS_GetFileList( const char *path, const char *extension, char *listbuf, int bufsize );
int		trap_FS_Seek( fileHandle_t f, long offset, fsOrigin_t origin );
void	trap_SendConsoleCommand( int exec_when, const char *text );
void	trap_Cvar_Register( vmCvar_t *cvar, const char *var_name, const char *value, int flags );
void	trap_Cvar_Update( vmCvar_t *cvar );
void	trap_Cvar_Set( const char *var_name, const char *value );
int		trap_Cvar_VariableIntegerValue( const char *var_name );
float	trap_Cvar_VariableValue( const char *var_name );
void	trap_Cvar_VariableStringBuffer( const char *var_name, char *buffer, int bufsize );
void	trap_LocateGameData( gentity_t *gEnts, int numGEntities, int sizeofGEntity_t, playerState_t *gameClients, int sizeofGameClient );
void	trap_DropClient( int clientNum, const char *reason );
void	trap_SendServerCommand( int clientNum, const char *text );
void	trap_SetConfigstring( int num, const char *string );
void	trap_GetConfigstring( int num, char *buffer, int bufferSize );
void	trap_GetUserinfo( int num, char *buffer, int bufferSize );
void	trap_SetUserinfo( int num, const char *buffer );
void	trap_GetServerinfo( char *buffer, int bufferSize );
void	trap_SetBrushModel( gentity_t *ent, const char *name );
void	trap_Trace( trace_t *results, const vec3_t start, const vec3_t mins, const vec3_t maxs, const vec3_t end, int passEntityNum, int contentmask );
void	trap_TraceCapsule( trace_t *results, const vec3_t start, const vec3_t mins, const vec3_t maxs, const vec3_t end, int passEntityNum, int contentmask );

int		trap_PointContents( const vec3_t point, int passEntityNum );
qboolean trap_InPVS( const vec3_t p1, const vec3_t p2 );
qboolean trap_InPVSIgnorePortals( const vec3_t p1, const vec3_t p2 );
void	trap_AdjustAreaPortalState( gentity_t *ent, qboolean open );
qboolean trap_AreasConnected( int area1, int area2 );
void	trap_LinkEntity( gentity_t *ent );
void	trap_UnlinkEntity( gentity_t *ent );
int		trap_EntitiesInBox( const vec3_t mins, const vec3_t maxs, int *entityList, int maxcount );
qboolean trap_EntityContact( const vec3_t mins, const vec3_t maxs, const gentity_t *ent );
int		trap_BotAllocateClient( void );
void	trap_BotFreeClient( int clientNum );
void	trap_GetUsercmd( int clientNum, usercmd_t *cmd );
qboolean	trap_GetEntityToken( char *buffer, int bufferSize );

int		trap_DebugPolygonCreate(int color, int numPoints, vec3_t *points);
void	trap_DebugPolygonDelete(int id);

int		trap_BotLibSetup( void );
int		trap_BotLibShutdown( void );
int		trap_BotLibVarSet( const char *var_name, const char *value );
int		trap_BotLibVarGet( const char *var_name, char *value, int size );
int		trap_BotLibDefine(char *string);
int		trap_BotLibStartFrame(float time);
int		trap_BotLibLoadMap(const char *mapname);
int		trap_BotLibUpdateEntity(int ent, void /* struct bot_updateentity_s */ *bue);
int		trap_BotLibTest(int parm0, char *parm1, vec3_t parm2, vec3_t parm3);

int		trap_BotGetSnapshotEntity( int clientNum, int sequence );
int		trap_BotGetServerCommand(int clientNum, char *message, int size);
void	trap_BotUserCommand(int client, usercmd_t *ucmd);

int		trap_AAS_BBoxAreas(vec3_t absmins, vec3_t absmaxs, int *areas, int maxareas);
int		trap_AAS_AreaInfo( int areanum, void /* struct aas_areainfo_s */ *info );
void	trap_AAS_EntityInfo(int entnum, void /* struct aas_entityinfo_s */ *info);

int		trap_AAS_Initialized(void);
void	trap_AAS_PresenceTypeBoundingBox(int presencetype, vec3_t mins, vec3_t maxs);
float	trap_AAS_Time(void);

int		trap_AAS_PointAreaNum(vec3_t point);
int		trap_AAS_PointReachabilityAreaIndex(vec3_t point);
int		trap_AAS_TraceAreas(vec3_t start, vec3_t end, int *areas, vec3_t *points, int maxareas);

int		trap_AAS_PointContents(vec3_t point);
int		trap_AAS_NextBSPEntity(int ent);
int		trap_AAS_ValueForBSPEpairKey(int ent, char *key, char *value, int size);
int		trap_AAS_VectorForBSPEpairKey(int ent, char *key, vec3_t v);
int		trap_AAS_FloatForBSPEpairKey(int ent, char *key, float *value);
int		trap_AAS_IntForBSPEpairKey(int ent, char *key, int *value);

int		trap_AAS_AreaReachability(int areanum);

int		trap_AAS_AreaTravelTimeToGoalArea(int areanum, vec3_t origin, int goalareanum, int travelflags);
int		trap_AAS_EnableRoutingArea( int areanum, int enable );
int		trap_AAS_PredictRoute(void /*struct aas_predictroute_s*/ *route, int areanum, vec3_t origin,
							int goalareanum, int travelflags, int maxareas, int maxtime,
							int stopevent, int stopcontents, int stoptfl, int stopareanum);

int		trap_AAS_AlternativeRouteGoals(vec3_t start, int startareanum, vec3_t goal, int goalareanum, int travelflags,
										void /*struct aas_altroutegoal_s*/ *altroutegoals, int maxaltroutegoals,
										int type);
int		trap_AAS_Swimming(vec3_t origin);
int		trap_AAS_PredictClientMovement(void /* aas_clientmove_s */ *move, int entnum, vec3_t origin, int presencetype, int onground, vec3_t velocity, vec3_t cmdmove, int cmdframes, int maxframes, float frametime, int stopevent, int stopareanum, int visualize);


void	trap_EA_Say(int client, char *str);
void	trap_EA_SayTeam(int client, char *str);
void	trap_EA_Command(int client, char *command);

void	trap_EA_Action(int client, int action);
void	trap_EA_Gesture(int client);
void	trap_EA_Talk(int client);
void	trap_EA_Attack(int client);
void	trap_EA_Use(int client);
void	trap_EA_Respawn(int client);
void	trap_EA_Crouch(int client);
void	trap_EA_MoveUp(int client);
void	trap_EA_MoveDown(int client);
void	trap_EA_MoveForward(int client);
void	trap_EA_MoveBack(int client);
void	trap_EA_MoveLeft(int client);
void	trap_EA_MoveRight(int client);
void	trap_EA_SelectWeapon(int client, int weapon);
void	trap_EA_Jump(int client);
void	trap_EA_DelayedJump(int client);
void	trap_EA_Move(int client, vec3_t dir, float speed);
void	trap_EA_View(int client, vec3_t viewangles);

void	trap_EA_EndRegular(int client, float thinktime);
void	trap_EA_GetInput(int client, float thinktime, void /* struct bot_input_s */ *input);
void	trap_EA_ResetInput(int client);


int		trap_BotLoadCharacter(char *charfile, float skill);
void	trap_BotFreeCharacter(int character);
float	trap_Characteristic_Float(int character, int index);
float	trap_Characteristic_BFloat(int character, int index, float min, float max);
int		trap_Characteristic_Integer(int character, int index);
int		trap_Characteristic_BInteger(int character, int index, int min, int max);
void	trap_Characteristic_String(int character, int index, char *buf, int size);

int		trap_BotAllocChatState(void);
void	trap_BotFreeChatState(int handle);
void	trap_BotQueueConsoleMessage(int chatstate, int type, char *message);
void	trap_BotRemoveConsoleMessage(int chatstate, int handle);
int		trap_BotNextConsoleMessage(int chatstate, void /* struct bot_consolemessage_s */ *cm);
int		trap_BotNumConsoleMessages(int chatstate);
void	trap_BotInitialChat(int chatstate, char *type, int mcontext, char *var0, char *var1, char *var2, char *var3, char *var4, char *var5, char *var6, char *var7 );
int		trap_BotNumInitialChats(int chatstate, char *type);
int		trap_BotReplyChat(int chatstate, char *message, int mcontext, int vcontext, char *var0, char *var1, char *var2, char *var3, char *var4, char *var5, char *var6, char *var7 );
int		trap_BotChatLength(int chatstate);
void	trap_BotEnterChat(int chatstate, int client, int sendto);
void	trap_BotGetChatMessage(int chatstate, char *buf, int size);
int		trap_StringContains(char *str1, char *str2, int casesensitive);
int		trap_BotFindMatch(char *str, void /* struct bot_match_s */ *match, unsigned long int context);
void	trap_BotMatchVariable(void /* struct bot_match_s */ *match, int variable, char *buf, int size);
void	trap_UnifyWhiteSpaces(char *string);
void	trap_BotReplaceSynonyms(char *string, unsigned long int context);
int		trap_BotLoadChatFile(int chatstate, char *chatfile, char *chatname);
void	trap_BotSetChatGender(int chatstate, int gender);
void	trap_BotSetChatName(int chatstate, char *name, int client);
void	trap_BotResetGoalState(int goalstate);
void	trap_BotRemoveFromAvoidGoals(int goalstate, int number);
void	trap_BotResetAvoidGoals(int goalstate);
void	trap_BotPushGoal(int goalstate, void /* struct bot_goal_s */ *goal);
void	trap_BotPopGoal(int goalstate);
void	trap_BotEmptyGoalStack(int goalstate);
void	trap_BotDumpAvoidGoals(int goalstate);
void	trap_BotDumpGoalStack(int goalstate);
void	trap_BotGoalName(int number, char *name, int size);
int		trap_BotGetTopGoal(int goalstate, void /* struct bot_goal_s */ *goal);
int		trap_BotGetSecondGoal(int goalstate, void /* struct bot_goal_s */ *goal);
int		trap_BotChooseLTGItem(int goalstate, vec3_t origin, int *inventory, int travelflags);
int		trap_BotChooseNBGItem(int goalstate, vec3_t origin, int *inventory, int travelflags, void /* struct bot_goal_s */ *ltg, float maxtime);
int		trap_BotTouchingGoal(vec3_t origin, void /* struct bot_goal_s */ *goal);
int		trap_BotItemGoalInVisButNotVisible(int viewer, vec3_t eye, vec3_t viewangles, void /* struct bot_goal_s */ *goal);
int		trap_BotGetNextCampSpotGoal(int num, void /* struct bot_goal_s */ *goal);
int		trap_BotGetMapLocationGoal(char *name, void /* struct bot_goal_s */ *goal);
int		trap_BotGetLevelItemGoal(int index, char *classname, void /* struct bot_goal_s */ *goal);
float	trap_BotAvoidGoalTime(int goalstate, int number);
void	trap_BotSetAvoidGoalTime(int goalstate, int number, float avoidtime);
void	trap_BotInitLevelItems(void);
void	trap_BotUpdateEntityItems(void);
int		trap_BotLoadItemWeights(int goalstate, char *filename);
void	trap_BotFreeItemWeights(int goalstate);
void	trap_BotInterbreedGoalFuzzyLogic(int parent1, int parent2, int child);
void	trap_BotSaveGoalFuzzyLogic(int goalstate, char *filename);
void	trap_BotMutateGoalFuzzyLogic(int goalstate, float range);
int		trap_BotAllocGoalState(int state);
void	trap_BotFreeGoalState(int handle);

void	trap_BotResetMoveState(int movestate);
void	trap_BotMoveToGoal(void /* struct bot_moveresult_s */ *result, int movestate, void /* struct bot_goal_s */ *goal, int travelflags);
int		trap_BotMoveInDirection(int movestate, vec3_t dir, float speed, int type);
void	trap_BotResetAvoidReach(int movestate);
void	trap_BotResetLastAvoidReach(int movestate);
int		trap_BotReachabilityArea(vec3_t origin, int testground);
int		trap_BotMovementViewTarget(int movestate, void /* struct bot_goal_s */ *goal, int travelflags, float lookahead, vec3_t target);
int		trap_BotPredictVisiblePosition(vec3_t origin, int areanum, void /* struct bot_goal_s */ *goal, int travelflags, vec3_t target);
int		trap_BotAllocMoveState(void);
void	trap_BotFreeMoveState(int handle);
void	trap_BotInitMoveState(int handle, void /* struct bot_initmove_s */ *initmove);
void	trap_BotAddAvoidSpot(int movestate, vec3_t origin, float radius, int type);

int		trap_BotChooseBestFightWeapon(int weaponstate, int *inventory);
void	trap_BotGetWeaponInfo(int weaponstate, int weapon, void /* struct weaponinfo_s */ *weaponinfo);
int		trap_BotLoadWeaponWeights(int weaponstate, char *filename);
int		trap_BotAllocWeaponState(void);
void	trap_BotFreeWeaponState(int weaponstate);
void	trap_BotResetWeaponState(int weaponstate);

int		trap_GeneticParentsAndChildSelection(int numranks, float *ranks, int *parent1, int *parent2, int *child);

void	trap_SnapVector( float *v );

// Rail jumping
void G_RailgunRadiusDamage (vec3_t origin, gentity_t *ent);

// extension interface

#ifdef Q3_VM
extern void (*trap_Cvar_SetHelp)( const char *var_name, const char *help );	// RWA
extern void (*trap_Cmd_SetHelp)( const char *cmd_name, const char *help );	// RWA
extern int (*trap_RWA_Admin)( int op, int a1, int a2, const char *s1, const char *s2, char *out, int outSize );	// RWA
#else
qboolean trap_GetValue( char *value, int valueSize, const char *key );
void trap_Cvar_SetHelp( const char *var_name, const char *help );	// RWA
void trap_Cmd_SetHelp( const char *cmd_name, const char *help );	// RWA
int trap_RWA_Admin( int op, int a1, int a2, const char *s1, const char *s2, char *out, int outSize );	// RWA
extern int dll_com_trapGetValue;
extern int dll_trap_Cvar_SetHelp;	// RWA
extern int dll_trap_Cmd_SetHelp;	// RWA
extern int dll_trap_RWA_Admin;	// RWA
#endif

extern	int svf_self_portal2;
extern	int svf_rwa_teammate_pvs;	// RWA: engine SVF_RWA_TEAMMATE_PVS flag, 0 if unsupported

void InitTrigger( gentity_t *self );	// RWA
