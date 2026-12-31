// Copyright (C) 1999-2000 Id Software, Inc.
//
// g_combat.c

#include "g_local.h"

static int RWA_WeaponForMOD( int mod );	// RWA: defined above G_Damage
static void G_AwardsPlayerDied( gentity_t *self, gentity_t *inflictor, gentity_t *attacker, int meansOfDeath );	// RWA: Ratmod awards, defined at the end
static void G_AwardsOnHit( gentity_t *targ, gentity_t *inflictor, gentity_t *attacker, int mod, int damage,
	int taken, int lastDmgGivenEntityNum, int lastDmgGivenTime, int lastDmgGivenMOD );	// RWA
static void G_CheckComboAwards( gentity_t *victim, gentity_t *attacker, int mod,
	int lastDmgGivenEntityNum, int lastDmgGivenTime, int lastDmgGivenMOD );	// RWA
static void G_CheckImmortality( gentity_t *ent );	// RWA


/*
============
ScorePlum
============
*/
void ScorePlum( gentity_t *ent, vec3_t origin, int score ) {
	gentity_t *plum;

	plum = G_TempEntity( origin, EV_SCOREPLUM );
	// only send this temp entity to a single client
	plum->r.svFlags |= SVF_SINGLECLIENT;
	plum->r.singleClient = ent->s.number;
	//
	plum->s.otherEntityNum = ent->s.number;
	plum->s.time = score;
}

/*
============
AddScore

Adds score to both the client and his team
============
*/
void AddScore( gentity_t *ent, vec3_t origin, int score ) {
	if ( !ent->client ) {
		return;
	}
	// no scoring during pre-match warmup
	if ( level.warmupTime ) {
		return;
	}
	// RWA: in round-based tournament (ta), PERS_SCORE tracks round wins, not kills
	if ( G_Mode()->roundBased && g_gametype.integer == GT_TOURNAMENT ) {
		return;
	}
	// show score plum
	ScorePlum(ent, origin, score);
	//
	ent->client->ps.persistant[PERS_SCORE] += score;
	if ( G_Mode()->infected && ent->client->ps.persistant[PERS_SCORE] < 0 ) {
		ent->client->ps.persistant[PERS_SCORE] = 0;	// RWA: Infected scores never go below 0 (QL)
	}
	// RWA: in round-based team modes (ca, rwa), teamScores tracks round wins, not frags
	if ( g_gametype.integer == GT_TEAM && !G_Mode()->roundBased ) {
		AddTeamScore( origin, ent->client->ps.persistant[PERS_TEAM], score );
	}
	CalculateRanks();
}

/*
=================
TossClientItems

Toss the weapon and powerups for the killed player
=================
*/
void TossClientItems( gentity_t *self ) {
	gitem_t		*item;
	int			weapon;
	float		angle;
	int			i;
	gentity_t	*drop;

	// drop the weapon if not a gauntlet or machinegun
	weapon = self->s.weapon;

	// make a special check to see if they are changing to a new
	// weapon that isn't the mg or gauntlet.  Without this, a client
	// can pick up a weapon, be killed, and not drop the weapon because
	// their weapon change hasn't completed yet and they are still holding the MG.
	if ( weapon == WP_MACHINEGUN || weapon == WP_GRAPPLING_HOOK ) {
		if ( self->client->ps.weaponstate == WEAPON_DROPPING ) {
			weapon = self->client->pers.cmd.weapon;
		}
		if ( !( self->client->ps.stats[STAT_WEAPONS] & ( 1 << weapon ) ) ) {
			weapon = WP_NONE;
		}
	}

	if ( weapon > WP_MACHINEGUN && weapon != WP_GRAPPLING_HOOK && 
		self->client->ps.ammo[ weapon ] && !G_Mode()->instagib
		&& !G_Mode()->noPickups	// RWA: no weapon drops with the noPickups mode rule
		&& !G_Mode()->noDrops ) {	// RWA: noDrops mode rule (2v2)
		// find the item type for this weapon
		item = BG_FindItemForWeapon( weapon );

		// spawn the item
		drop = Drop_Item( self, item, 0 );

		// for pickup prediction
		drop->s.time2 = item->quantity;
	}

	// drop all the powerups if not in teamplay
	// RWA: TDM drops powerups (Quad etc.) on death like QL; other GT_TEAM modes keep stock
	if ( g_gametype.integer != GT_TEAM || !Q_stricmp( G_Mode()->name, "tdm" ) || !Q_stricmp( G_Mode()->name, "itdm" ) ) {
		angle = 45;
		for ( i = 1 ; i < PW_NUM_POWERUPS ; i++ ) {
			if ( i == PW_FROZEN ) {	// RWA: never drop frozen state as an item
				continue;
			}
			if ( self->client->ps.powerups[ i ] > level.time ) {
				item = BG_FindItemForPowerup( i );
				if ( !item ) {
					continue;
				}
				drop = Drop_Item( self, item, angle );
				if ( item->giType == IT_TEAM ) {	// RWA: remember who dropped the flag (thrown-flag capture)
					drop->target_ent = self;
				}
				// decide how many seconds it has left
				drop->count = ( self->client->ps.powerups[ i ] - level.time ) / 1000;
				if ( drop->count < 1 ) {
					drop->count = 1;
				}
				// for pickup prediction
				drop->s.time2 = drop->count;
				angle += 45;
			}
		}
	}
}


#ifdef MISSIONPACK
/*
=================
TossClientCubes
=================
*/
extern gentity_t	*neutralObelisk;

void TossClientCubes( gentity_t *self ) {
	gitem_t		*item;
	gentity_t	*drop;
	vec3_t		velocity;
	vec3_t		angles;
	vec3_t		origin;

	self->client->ps.generic1 = 0;

	// this should never happen but we should never
	// get the server to crash due to skull being spawned in
	if (!G_EntitiesFree()) {
		return;
	}

	if( self->client->sess.sessionTeam == TEAM_RED ) {
		item = BG_FindItem( "Red Cube" );
	}
	else {
		item = BG_FindItem( "Blue Cube" );
	}

	angles[YAW] = (float)(level.time % 360);
	angles[PITCH] = 0;	// always forward
	angles[ROLL] = 0;

	AngleVectors( angles, velocity, NULL, NULL );
	VectorScale( velocity, 150, velocity );
	velocity[2] += 200 + crandom() * 50;

	if( neutralObelisk ) {
		VectorCopy( neutralObelisk->s.pos.trBase, origin );
		origin[2] += 44;
	} else {
		VectorClear( origin ) ;
	}

	drop = LaunchItem( item, origin, velocity );

	drop->nextthink = level.time + RWA_CUBE_TIMEOUT * 1000 /* RWA: was g_cubeTimeout */;
	drop->think = G_FreeEntity;
	drop->spawnflags = self->client->sess.sessionTeam;
}


/*
=================
TossClientPersistantPowerups
=================
*/
void TossClientPersistantPowerups( gentity_t *ent ) {
	gentity_t	*powerup;

	if( !ent->client ) {
		return;
	}

	if( !ent->client->persistantPowerup ) {
		return;
	}

	powerup = ent->client->persistantPowerup;

	powerup->r.svFlags &= ~SVF_NOCLIENT;
	powerup->s.eFlags &= ~EF_NODRAW;
	powerup->r.contents = CONTENTS_TRIGGER;
	trap_LinkEntity( powerup );

	ent->client->ps.stats[STAT_PERSISTANT_POWERUP] = 0;
	ent->client->persistantPowerup = NULL;
}
#endif


/*
==================
LookAtKiller
==================
*/
void LookAtKiller( gentity_t *self, gentity_t *inflictor, gentity_t *attacker ) {
	vec3_t		dir;

	if ( attacker && attacker != self ) {
		VectorSubtract (attacker->s.pos.trBase, self->s.pos.trBase, dir);
	} else if ( inflictor && inflictor != self ) {
		VectorSubtract (inflictor->s.pos.trBase, self->s.pos.trBase, dir);
	} else {
		self->client->ps.stats[STAT_DEAD_YAW] = self->s.angles[YAW];
		return;
	}

	self->client->ps.stats[STAT_DEAD_YAW] = vectoyaw ( dir );
}

/*
==================
GibEntity
==================
*/
void GibEntity( gentity_t *self, int killer ) {
#ifdef MISSIONPACK
	gentity_t *ent;
	int i;

	//if this entity still has kamikaze
	if (self->s.eFlags & EF_KAMIKAZE) {
		// check if there is a kamikaze timer around for this owner
		for (i = 0; i < level.num_entities; i++) {
			ent = &g_entities[i];
			if (!ent->inuse)
				continue;
			if (ent->activator != self)
				continue;
			if (strcmp(ent->classname, "kamikaze timer"))
				continue;
			G_FreeEntity(ent);
			break;
		}
	}
#endif

	G_AddEvent( self, EV_GIB_PLAYER, killer );
	self->takedamage = qfalse;
	self->s.eType = ET_INVISIBLE;
	self->r.contents = 0;
}

/*
==================
body_die
==================
*/
void body_die( gentity_t *self, gentity_t *inflictor, gentity_t *attacker, int damage, int meansOfDeath ) {
	if ( self->health > GIB_HEALTH ) {
		return;
	}
	// RWA: corpses can be gibbed (and award Butcher) even with com_blood 0;
	// RWA: blood only controls blood effects

	// RWA: Ratmod Butcher award: gibbed a corpse with the gauntlet
	if ( meansOfDeath == MOD_GAUNTLET && attacker && attacker->client ) {
		G_AwardEAward( attacker, EAWARD_BUTCHER );	// RWA
	}

	GibEntity( self, 0 );
}


// these are just for logging, the client prints its own messages
char	*modNames[] = {
	"MOD_UNKNOWN",
	"MOD_SHOTGUN",
	"MOD_GAUNTLET",
	"MOD_MACHINEGUN",
	"MOD_GRENADE",
	"MOD_GRENADE_SPLASH",
	"MOD_ROCKET",
	"MOD_ROCKET_SPLASH",
	"MOD_PLASMA",
	"MOD_PLASMA_SPLASH",
	"MOD_RAILGUN",
	"MOD_LIGHTNING",
	"MOD_BFG",
	"MOD_BFG_SPLASH",
	"MOD_WATER",
	"MOD_SLIME",
	"MOD_LAVA",
	"MOD_CRUSH",
	"MOD_TELEFRAG",
	"MOD_FALLING",
	"MOD_SUICIDE",
	"MOD_TARGET_LASER",
	"MOD_TRIGGER_HURT",
#ifdef MISSIONPACK
	"MOD_NAIL",
	"MOD_CHAINGUN",
	"MOD_PROXIMITY_MINE",
	"MOD_KAMIKAZE",
	"MOD_JUICED",
#endif
	"MOD_GRAPPLE",
	"MOD_THAW"	// RWA
};

#ifdef MISSIONPACK
/*
==================
Kamikaze_DeathActivate
==================
*/
void Kamikaze_DeathActivate( gentity_t *ent ) {
	G_StartKamikaze(ent);
	G_FreeEntity(ent);
}

/*
==================
Kamikaze_DeathTimer
==================
*/
void Kamikaze_DeathTimer( gentity_t *self ) {
	gentity_t *ent;

	ent = G_Spawn();
	ent->classname = "kamikaze timer";
	VectorCopy(self->s.pos.trBase, ent->s.pos.trBase);
	ent->r.svFlags |= SVF_NOCLIENT;
	ent->think = Kamikaze_DeathActivate;
	ent->nextthink = level.time + 5 * 1000;

	ent->activator = self;
}

#endif

/*
==================
CheckAlmostCapture
==================
*/
void CheckAlmostCapture( gentity_t *self, gentity_t *attacker ) {
	gentity_t	*ent;
	vec3_t		dir;
	char		*classname;

	// if this player was carrying a flag
	if ( self->client->ps.powerups[PW_REDFLAG] ||
		self->client->ps.powerups[PW_BLUEFLAG] ||
		self->client->ps.powerups[PW_NEUTRALFLAG] ) {
		// get the goal flag this player should have been going for
		if ( g_gametype.integer == GT_CTF ) {
			if ( self->client->sess.sessionTeam == TEAM_BLUE ) {
				classname = "team_CTF_blueflag";
			}
			else {
				classname = "team_CTF_redflag";
			}
		}
		else {
			if ( self->client->sess.sessionTeam == TEAM_BLUE ) {
				classname = "team_CTF_redflag";
			}
			else {
				classname = "team_CTF_blueflag";
			}
		}
		ent = NULL;
		do
		{
			ent = G_Find(ent, FOFS(classname), classname);
		} while (ent && (ent->flags & FL_DROPPED_ITEM));
		// if we found the destination flag and it's not picked up
		if (ent && !(ent->r.svFlags & SVF_NOCLIENT) ) {
			// if the player was *very* close
			VectorSubtract( self->client->ps.origin, ent->s.origin, dir );
			if ( VectorLength(dir) < 200 ) {
				self->client->ps.persistant[PERS_PLAYEREVENTS] ^= PLAYEREVENT_HOLYSHIT;
				if ( attacker->client ) {
					attacker->client->ps.persistant[PERS_PLAYEREVENTS] ^= PLAYEREVENT_HOLYSHIT;
				}
			}
		}
	}
}

/*
==================
CheckAlmostScored
==================
*/
void CheckAlmostScored( gentity_t *self, gentity_t *attacker ) {
	gentity_t	*ent;
	vec3_t		dir;
	char		*classname;

	// if the player was carrying cubes
	if ( self->client->ps.generic1 ) {
		if ( self->client->sess.sessionTeam == TEAM_BLUE ) {
			classname = "team_redobelisk";
		}
		else {
			classname = "team_blueobelisk";
		}
		ent = G_Find(NULL, FOFS(classname), classname);
		// if we found the destination obelisk
		if ( ent ) {
			// if the player was *very* close
			VectorSubtract( self->client->ps.origin, ent->s.origin, dir );
			if ( VectorLength(dir) < 200 ) {
				self->client->ps.persistant[PERS_PLAYEREVENTS] ^= PLAYEREVENT_HOLYSHIT;
				if ( attacker->client ) {
					attacker->client->ps.persistant[PERS_PLAYEREVENTS] ^= PLAYEREVENT_HOLYSHIT;
				}
			}
		}
	}
}

void G_GenericDeathCleanup( gentity_t *self ) {
	if (self->client && self->client->hook) {
		Weapon_HookFree(self->client->hook);
	}

#ifdef MISSIONPACK
	if ((self->client->ps.eFlags & EF_TICKING) && self->activator) {
		self->client->ps.eFlags &= ~EF_TICKING;
		self->activator->think = G_FreeEntity;
		self->activator->nextthink = level.time;
	}
#endif
}

/*
==================
player_die
==================
*/
void player_die( gentity_t *self, gentity_t *inflictor, gentity_t *attacker, int damage, int meansOfDeath ) {
	gentity_t	*ent;
	int			anim;
	int			contents;
	int			killer;
	int			i;
	int			rwaWeapon;	// RWA: weapon of the kill (scoreboard)
	char		*killerName, *obit;

	if ( self->client->ps.pm_type == PM_DEAD || self->client->rwaFrozen ) {	// RWA: already dead or frozen
		return;
	}

	if ( level.intermissiontime ) {
		return;
	}

	//unlag the client
	G_UnTimeShiftClient( self );

	// check for an almost capture
	CheckAlmostCapture( self, attacker );
	// check for a player that almost brought in cubes
	CheckAlmostScored( self, attacker );

	if (self->client && self->client->hook) {
		Weapon_HookFree(self->client->hook);
	}
#ifdef MISSIONPACK
	if ((self->client->ps.eFlags & EF_TICKING) && self->activator) {
		self->client->ps.eFlags &= ~EF_TICKING;
		self->activator->think = G_FreeEntity;
		self->activator->nextthink = level.time;
	}
#endif
	G_GenericDeathCleanup(self); // removes hook and prox mines stuck to victim

	self->client->ps.pm_type = PM_DEAD;

	if ( attacker ) {
		killer = attacker->s.number;
		if ( attacker->client ) {
			killerName = attacker->client->pers.netname;
		} else {
			killerName = "<non-client>";
		}
	} else {
		killer = ENTITYNUM_WORLD;
		killerName = "<world>";
	}

	if ( killer < 0 || killer >= MAX_CLIENTS ) {
		killer = ENTITYNUM_WORLD;
		killerName = "<world>";
	}

	if ( (unsigned)meansOfDeath >= ARRAY_LEN( modNames ) ) {
		obit = "<bad obituary>";
	} else {
		obit = modNames[ meansOfDeath ];
	}

	G_LogPrintf("Kill: %i %i %i: %s killed %s by %s\n", 
		killer, self->s.number, meansOfDeath, killerName, 
		self->client->pers.netname, obit );

	// broadcast the death event to everyone
	ent = G_TempEntity( self->r.currentOrigin, EV_OBITUARY );
	ent->s.eventParm = meansOfDeath;
	ent->s.otherEntityNum = self - g_entities;
	ent->s.otherEntityNum2 = killer;
	ent->r.svFlags = SVF_BROADCAST;	// send to everyone

	self->enemy = attacker;

	self->client->ps.persistant[PERS_KILLED]++;

	G_AwardsPlayerDied( self, inflictor, attacker, meansOfDeath );	// RWA: Ratmod awards

	if (attacker && attacker->client) {
		attacker->client->lastkilled_client = self->s.number;

		if ( attacker == self || OnSameTeam (self, attacker ) ) {
			AddScore( attacker, self->r.currentOrigin, -1 );
		} else {
			// RWA: Infected survivor killing a zombie earns +2 (QL g_rrInfectedZombieFragBonus)
			int fragPoints = ( G_Mode()->infected && self->client->sess.sessionTeam == TEAM_RED ) ? 2 : 1;
			AddScore( attacker, self->r.currentOrigin, fragPoints );
			// RWA: QL Infected: the victim of an enemy kill loses 1
			if ( G_Mode()->infected ) {
				AddScore( self, self->r.currentOrigin, -1 );
			}

			// RWA: scoreboard kill counts (enemy kills only)
			attacker->client->rwaStats.kills++;
			rwaWeapon = RWA_WeaponForMOD( meansOfDeath );
			if ( rwaWeapon != WP_NONE ) {
				attacker->client->rwaStats.weaponKills[ rwaWeapon ]++;
			}

			if( meansOfDeath == MOD_GAUNTLET && !( G_Mode()->infected && attacker->client->sess.sessionTeam == TEAM_RED ) ) {	// RWA: no humiliation award on zombie bite
				
				// play humiliation on player
				attacker->client->ps.persistant[PERS_GAUNTLET_FRAG_COUNT]++;

				// add the sprite over the player's head
				attacker->client->ps.eFlags &= ~(EF_AWARD_IMPRESSIVE | EF_AWARD_EXCELLENT | EF_AWARD_GAUNTLET | EF_AWARD_ASSIST | EF_AWARD_DEFEND | EF_AWARD_CAP );
				attacker->client->ps.eFlags |= EF_AWARD_GAUNTLET;
				attacker->client->rewardTime = level.time + REWARD_SPRITE_TIME;

				// also play humiliation on target
				self->client->ps.persistant[PERS_PLAYEREVENTS] ^= PLAYEREVENT_GAUNTLETREWARD;

				// RWA: Ratmod: a gauntlet kill while invisible is an Ambush
				if ( attacker->client->ps.powerups[PW_INVIS] ) {
					G_AwardEAward( attacker, EAWARD_AMBUSH );	// RWA
				}
				// RWA: Ratmod Berserker: every 3rd gauntlet kill in a row
				if ( ( ++attacker->client->awardLife.gauntSpree ) % 3 == 0 ) {
					G_AwardEAward( attacker, EAWARD_BERSERKER );	// RWA
				}
			} else {
				attacker->client->awardLife.gauntSpree = 0;	// RWA: Berserker run broken
			}

			// check for two kills in a short amount of time
			// if this is close enough to the last kill, give a reward sound
			if ( level.time - attacker->client->lastKillTime < CARNAGE_REWARD_TIME ) {
				// play excellent on player
				attacker->client->ps.persistant[PERS_EXCELLENT_COUNT]++;

				// add the sprite over the player's head
				attacker->client->ps.eFlags &= ~(EF_AWARD_IMPRESSIVE | EF_AWARD_EXCELLENT | EF_AWARD_GAUNTLET | EF_AWARD_ASSIST | EF_AWARD_DEFEND | EF_AWARD_CAP );
				attacker->client->ps.eFlags |= EF_AWARD_EXCELLENT;
				attacker->client->rewardTime = level.time + REWARD_SPRITE_TIME;

				// RWA: Ratmod Frags award: every 3rd kill of a chain
				if ( ++attacker->client->awardTrack.multiKillCount % 3 == 0 ) {
					G_AwardEAward( attacker, EAWARD_FRAGS );	// RWA
				}
			} else {
				attacker->client->awardTrack.multiKillCount = 1;	// RWA: a new chain starts with this kill
			}
			attacker->client->lastKillTime = level.time;

		}
	} else {
		AddScore( self, self->r.currentOrigin, -1 );
	}

	// Add team bonuses
	Team_FragBonuses(self, inflictor, attacker);

	// if I committed suicide, the flag does not fall, it returns.
	if (meansOfDeath == MOD_SUICIDE) {
#ifdef MISSIONPACK
		// RWA: QL 1-Flag: a suicide drops the flag instead of returning it
		// (g_returnFlagOnSuicide 0); the drop happens in TossClientItems below
#endif
		if ( self->client->ps.powerups[PW_REDFLAG] ) {		// only happens in standard CTF
			Team_ReturnFlag( TEAM_RED );
			self->client->ps.powerups[PW_REDFLAG] = 0;
		}
		else if ( self->client->ps.powerups[PW_BLUEFLAG] ) {	// only happens in standard CTF
			Team_ReturnFlag( TEAM_BLUE );
			self->client->ps.powerups[PW_BLUEFLAG] = 0;
		}
	}

	// if client is in a nodrop area, don't drop anything (but return CTF flags!)
	contents = trap_PointContents( self->r.currentOrigin, -1 );
	if ( !( contents & CONTENTS_NODROP )) {
		TossClientItems( self );
	}
	else {
		if ( self->client->ps.powerups[PW_NEUTRALFLAG] ) {		// only happens in One Flag CTF
			Team_ReturnFlag( TEAM_FREE );
		}
		else if ( self->client->ps.powerups[PW_REDFLAG] ) {		// only happens in standard CTF
			Team_ReturnFlag( TEAM_RED );
		}
		else if ( self->client->ps.powerups[PW_BLUEFLAG] ) {	// only happens in standard CTF
			Team_ReturnFlag( TEAM_BLUE );
		}
	}
#ifdef MISSIONPACK
	TossClientPersistantPowerups( self );
	if( g_gametype.integer == GT_HARVESTER ) {
		TossClientCubes( self );
	}
#endif

	// RWA: Freeze Tag freezes the player in place instead of turning them into a corpse
	if ( G_Mode()->freeze ) {
		G_FreezePlayer( self, inflictor, attacker, meansOfDeath );
		return;
	}

	Cmd_Score_f( self );		// show scores
	// send updated scores to any clients that are following this one,
	// or they would get stale scoreboards
	for ( i = 0 ; i < level.maxclients ; i++ ) {
		gclient_t	*client;

		client = &level.clients[i];
		if ( client->pers.connected != CON_CONNECTED ) {
			continue;
		}
		if ( client->sess.sessionTeam != TEAM_SPECTATOR ) {
			continue;
		}
		if ( client->sess.spectatorClient == self->s.number ) {
			Cmd_Score_f( g_entities + i );
		}
	}

	self->takedamage = qtrue;	// can still be gibbed

	self->s.weapon = WP_NONE;
	self->s.powerups = 0;
	self->r.contents = CONTENTS_CORPSE;

	self->s.angles[0] = 0;
	self->s.angles[2] = 0;
	LookAtKiller (self, inflictor, attacker);

	VectorCopy( self->s.angles, self->client->ps.viewangles );

	self->s.loopSound = 0;

	self->r.maxs[2] = -8;

	// don't allow respawn until the death anim is done
	// g_forcerespawn may force spawning at some later time
	// RWA: QL g_respawn_delay_min 2100 in respawn modes; round modes keep 1700
	self->client->respawnTime = level.time + ( ( G_Mode()->roundBased && !G_Mode()->infected ) ? 1700 : 2100 );

	// remove powerups
	memset( self->client->ps.powerups, 0, sizeof(self->client->ps.powerups) );

	// never gib in a nodrop
	if ( (self->health <= GIB_HEALTH && !(contents & CONTENTS_NODROP)) || meansOfDeath == MOD_SUICIDE) {	// RWA: gib deaths no longer need com_blood
		// gib death
		GibEntity( self, killer );
	} else {
		// normal death
		static int i;

		switch ( i ) {
		case 0:
			anim = BOTH_DEATH1;
			break;
		case 1:
			anim = BOTH_DEATH2;
			break;
		case 2:
		default:
			anim = BOTH_DEATH3;
			break;
		}

		// for the no-blood option, we need to prevent the health
		// from going to gib level
		if ( self->health <= GIB_HEALTH ) {
			self->health = GIB_HEALTH+1;
		}

		self->client->ps.legsAnim = 
			( ( self->client->ps.legsAnim & ANIM_TOGGLEBIT ) ^ ANIM_TOGGLEBIT ) | anim;
		self->client->ps.torsoAnim = 
			( ( self->client->ps.torsoAnim & ANIM_TOGGLEBIT ) ^ ANIM_TOGGLEBIT ) | anim;

		G_AddEvent( self, EV_DEATH1 + i, killer );

		// the body can still be gibbed
		self->die = body_die;

		// globally cycle through the different death animations
		i = ( i + 1 ) % 3;

#ifdef MISSIONPACK
		if (self->s.eFlags & EF_KAMIKAZE) {
			Kamikaze_DeathTimer( self );
		}
#endif
	}

	trap_LinkEntity (self);

	G_RoundOnClientDeath( self );	// RWA: check round end immediately on kill
}


/*
================
CheckArmor
================
*/
int CheckArmor (gentity_t *ent, int damage, int dflags)
{
	gclient_t	*client;
	int			save;
	int			count;

	if (!damage)
		return 0;

	client = ent->client;

	if (!client)
		return 0;

	if (dflags & DAMAGE_NO_ARMOR)
		return 0;

	// armor
	count = client->ps.stats[STAT_ARMOR];
	save = ceil( damage * ARMOR_PROTECTION );
	if (save >= count)
		save = count;

	if (!save)
		return 0;

	client->ps.stats[STAT_ARMOR] -= save;

	return save;
}

/*
================
RaySphereIntersections
================
*/
int RaySphereIntersections( vec3_t origin, float radius, vec3_t point, vec3_t dir, vec3_t intersections[2] ) {
	float b, c, d, t;

	//	| origin - (point + t * dir) | = radius
	//	a = dir[0]^2 + dir[1]^2 + dir[2]^2;
	//	b = 2 * (dir[0] * (point[0] - origin[0]) + dir[1] * (point[1] - origin[1]) + dir[2] * (point[2] - origin[2]));
	//	c = (point[0] - origin[0])^2 + (point[1] - origin[1])^2 + (point[2] - origin[2])^2 - radius^2;

	// normalize dir so a = 1
	VectorNormalize(dir);
	b = 2 * (dir[0] * (point[0] - origin[0]) + dir[1] * (point[1] - origin[1]) + dir[2] * (point[2] - origin[2]));
	c = (point[0] - origin[0]) * (point[0] - origin[0]) +
		(point[1] - origin[1]) * (point[1] - origin[1]) +
		(point[2] - origin[2]) * (point[2] - origin[2]) -
		radius * radius;

	d = b * b - 4 * c;
	if (d > 0) {
		t = (- b + sqrt(d)) / 2;
		VectorMA(point, t, dir, intersections[0]);
		t = (- b - sqrt(d)) / 2;
		VectorMA(point, t, dir, intersections[1]);
		return 2;
	}
	else if (d == 0) {
		t = (- b ) / 2;
		VectorMA(point, t, dir, intersections[0]);
		return 1;
	}
	return 0;
}

#ifdef MISSIONPACK
/*
================
G_InvulnerabilityEffect
================
*/
int G_InvulnerabilityEffect( gentity_t *targ, vec3_t dir, vec3_t point, vec3_t impactpoint, vec3_t bouncedir ) {
	gentity_t	*impact;
	vec3_t		intersections[2], vec;
	int			n;

	if ( !targ->client ) {
		return qfalse;
	}
	VectorCopy(dir, vec);
	VectorInverse(vec);
	// sphere model radius = 42 units
	n = RaySphereIntersections( targ->client->ps.origin, 42, point, vec, intersections);
	if (n > 0) {
		impact = G_TempEntity( targ->client->ps.origin, EV_INVUL_IMPACT );
		VectorSubtract(intersections[0], targ->client->ps.origin, vec);
		vectoangles(vec, impact->s.angles);
		impact->s.angles[0] += 90;
		if (impact->s.angles[0] > 360)
			impact->s.angles[0] -= 360;
		if ( impactpoint ) {
			VectorCopy( intersections[0], impactpoint );
		}
		if ( bouncedir ) {
			VectorCopy( vec, bouncedir );
			VectorNormalize( bouncedir );
		}
		return qtrue;
	}
	else {
		return qfalse;
	}
}
#endif
/*
============
RWA_WeaponForMOD

RWA: the weapon behind a means of death, WP_NONE if none (world, telefrag,
suicide, kamikaze ...). Used for the per-weapon kill counts.
============
*/
static int RWA_WeaponForMOD( int mod ) {
	switch ( mod ) {
	case MOD_GAUNTLET:			return WP_GAUNTLET;
	case MOD_MACHINEGUN:		return WP_MACHINEGUN;
	case MOD_SHOTGUN:			return WP_SHOTGUN;
	case MOD_GRENADE:
	case MOD_GRENADE_SPLASH:	return WP_GRENADE_LAUNCHER;
	case MOD_ROCKET:
	case MOD_ROCKET_SPLASH:		return WP_ROCKET_LAUNCHER;
	case MOD_LIGHTNING:			return WP_LIGHTNING;
	case MOD_RAILGUN:			return WP_RAILGUN;
	case MOD_PLASMA:
	case MOD_PLASMA_SPLASH:		return WP_PLASMAGUN;
	case MOD_BFG:
	case MOD_BFG_SPLASH:		return WP_BFG;
	case MOD_GRAPPLE:			return WP_GRAPPLING_HOOK;
#ifdef MISSIONPACK
	case MOD_NAIL:				return WP_NAILGUN;
	case MOD_PROXIMITY_MINE:	return WP_PROX_LAUNCHER;
	case MOD_CHAINGUN:			return WP_CHAINGUN;
#endif
	default:					return WP_NONE;
	}
}


/*
============
G_RwaStatShot / G_RwaStatHit

RWA: per-weapon shot and hit counters for the scoreboard. Called right next
to every accuracy_shots / accuracy_hits increment, so the per-weapon numbers
add up to the same totals.
============
*/
void G_RwaStatShot( gentity_t *ent, int weapon, int count ) {
	if ( !ent || !ent->client || weapon <= WP_NONE || weapon >= WP_NUM_WEAPONS ) {
		return;
	}
	ent->client->rwaStats.shots[ weapon ] += count;
}

void G_RwaStatHit( gentity_t *ent, int weapon ) {
	if ( !ent || !ent->client || weapon <= WP_NONE || weapon >= WP_NUM_WEAPONS ) {
		return;
	}
	ent->client->rwaStats.hits[ weapon ]++;
}


/*
================
G_KnockbackScale

RWA: QL g_knockback_<weapon> defaults for the means of death. Means of death
without a weapon count as 1.
================
*/
static float G_KnockbackScale( int mod ) {
	switch ( mod ) {
	case MOD_GRENADE:
	case MOD_GRENADE_SPLASH:
		return 1.10f;
	case MOD_ROCKET:
	case MOD_ROCKET_SPLASH:
		return 0.90f;
	case MOD_PLASMA:
	case MOD_PLASMA_SPLASH:
		return 1.10f;
	case MOD_RAILGUN:
		return 0.85f;
	case MOD_LIGHTNING:
		return 1.75f;
	default:
		return 1.0f;
	}
}

/*
============
G_Damage

targ		entity that is being damaged
inflictor	entity that is causing the damage
attacker	entity that caused the inflictor to damage targ
	example: targ=monster, inflictor=rocket, attacker=player

dir			direction of the attack for knockback
point		point at which the damage is being inflicted, used for headshots
damage		amount of damage being inflicted
knockback	force to be applied against targ as a result of the damage

inflictor, attacker, dir, and point can be NULL for environmental effects

dflags		these flags are used to control how T_Damage works
	DAMAGE_RADIUS			damage was indirect (from a nearby explosion)
	DAMAGE_NO_ARMOR			armor does not protect from this damage
	DAMAGE_NO_KNOCKBACK		do not affect velocity, just view angles
	DAMAGE_NO_PROTECTION	kills godmode, armor, everything
============
*/


/*
================
RWA: QL damage numbers
================
*/
int rwaShotgunPlum[MAX_CLIENTS];

static int G_WeaponForMod( int mod ) {
	switch ( mod ) {
	case MOD_SHOTGUN:			return WP_SHOTGUN;
	case MOD_GAUNTLET:			return WP_GAUNTLET;
	case MOD_MACHINEGUN:		return WP_MACHINEGUN;
	case MOD_GRENADE:
	case MOD_GRENADE_SPLASH:	return WP_GRENADE_LAUNCHER;
	case MOD_ROCKET:
	case MOD_ROCKET_SPLASH:		return WP_ROCKET_LAUNCHER;
	case MOD_PLASMA:
	case MOD_PLASMA_SPLASH:		return WP_PLASMAGUN;
	case MOD_RAILGUN:			return WP_RAILGUN;
	case MOD_LIGHTNING:			return WP_LIGHTNING;
	case MOD_BFG:
	case MOD_BFG_SPLASH:		return WP_BFG;
#ifdef MISSIONPACK
	case MOD_NAIL:				return WP_NAILGUN;
	case MOD_CHAINGUN:			return G_Mode()->chaingunHMG ? 14 : WP_CHAINGUN;
	case MOD_PROXIMITY_MINE:	return WP_PROX_LAUNCHER;
#endif
	case MOD_GRAPPLE:			return WP_GRAPPLING_HOOK;
	default:					return WP_NONE;
	}
}

void G_DamagePlum( gentity_t *attacker, const vec3_t origin, int damage, int weapon ) {
	gentity_t *plum = G_TempEntity( (float *)origin, EV_DAMAGEPLUM );

	plum->r.svFlags |= SVF_BROADCAST;
	plum->s.clientNum = attacker->s.number;
	plum->s.time = damage;
	plum->s.generic1 = weapon;
}

void G_Damage( gentity_t *targ, gentity_t *inflictor, gentity_t *attacker,
			   vec3_t dir, vec3_t point, int damage, int dflags, int mod ) {
	gclient_t	*client;
	int			take;
	int			asave;
	int			knockback;
	int			rule;	// RWA: selfDamage mode rule for this hit
#ifdef MISSIONPACK
	vec3_t		bouncedir, impactpoint;
#endif

	if (!targ->takedamage) {
		return;
	}
	if ( G_RoundBlockDamage() ) {	// RWA: no damage during round countdown / pause
		return;
	}

	// the intermission has allready been qualified for, so don't
	// allow any extra scoring
	if ( level.intermissionQueued ) {
		return;
	}
#ifdef MISSIONPACK
	if ( targ->client && mod != MOD_JUICED) {
		if ( targ->client->invulnerabilityTime > level.time) {
			if ( dir && point ) {
				G_InvulnerabilityEffect( targ, dir, point, impactpoint, bouncedir );
			}
			return;
		}
	}
#endif
	if ( !inflictor ) {
		inflictor = &g_entities[ENTITYNUM_WORLD];
	}
	if ( !attacker ) {
		attacker = &g_entities[ENTITYNUM_WORLD];
	}

	// shootable doors / buttons don't actually have any health
	if ( targ->s.eType == ET_MOVER ) {
		if ( targ->use && targ->moverState == MOVER_POS1 ) {
			targ->use( targ, inflictor, attacker );
		}
		return;
	}
#ifdef MISSIONPACK
	if( g_gametype.integer == GT_OBELISK && CheckObeliskAttack( targ, attacker ) ) {
		return;
	}
#endif
	// RWA: damage and knockback are not scaled by max health or handicap (QL default)
	client = targ->client;

	if ( client ) {
		if ( client->noclip ) {
			return;
		}
	}

	if ( !dir ) {
		dflags |= DAMAGE_NO_KNOCKBACK;
	} else {
		VectorNormalize(dir);
	}

	// RWA: QL knockback: per-weapon scales, rocket and plasma jumps have their own
	// self scales, and the result is capped at g_max_knockback 120 (Q3: cap 200)
	if ( targ->client && targ == attacker && ( mod == MOD_ROCKET || mod == MOD_ROCKET_SPLASH ) ) {
		knockback = (int)( 1.10f * damage );
	} else if ( targ->client && targ == attacker && ( mod == MOD_PLASMA || mod == MOD_PLASMA_SPLASH ) ) {
		knockback = (int)( 1.30f * damage );
	} else {
		knockback = (int)( G_KnockbackScale( mod ) * damage );
	}
	if ( knockback > 120 ) {
		knockback = 120;
	}
	if ( targ->flags & FL_NO_KNOCKBACK ) {
		knockback = 0;
	}
	if ( dflags & DAMAGE_NO_KNOCKBACK ) {
		knockback = 0;
	}

	// figure momentum add, even if the damage won't be taken
	if ( knockback && targ->client ) {
		vec3_t	kvel;
		float	mass;

		mass = 200;

		if (targ != attacker) {
			if (G_Mode()->instagib) {	// RWA: mode rule
				switch (mod) {
					case MOD_GAUNTLET:
					case MOD_RAILGUN:
						damage = INFINITE;
				}
			}
			// RWA: Infected zombie gauntlet bite is a one-hit kill (666 damage, matching QL)
			if ( G_Mode()->infected && attacker && attacker->client && attacker->client->sess.sessionTeam == TEAM_RED && mod == MOD_GAUNTLET ) {
				damage = 666;
			}
		}

		VectorScale (dir, RWA_KNOCKBACK * (float)knockback / mass, kvel);	// RWA: was g_knockback
		VectorAdd (targ->client->ps.velocity, kvel, targ->client->ps.velocity);

		// set the timer so that the other client can't cancel
		// out the movement immediately
		if ( !targ->client->ps.pm_time ) {
			int		t;

			t = knockback * 2;
			if ( t < 50 ) {
				t = 50;
			}
			if ( t > 200 ) {
				t = 200;
			}
			targ->client->ps.pm_time = t;
			targ->client->ps.pm_flags |= PMF_TIME_KNOCKBACK;
		}
	}

	// RWA: a frozen player takes no damage, but the knockback above still
	// moves the body, so other players can shoot frozen players around
	if ( client && client->rwaFrozen ) {
		G_FreezeEnvironmentalDamage( targ, mod );	// RWA: QL removes the shell in lava/void/crush
		return;
	}

	// check for completely getting out of the damage
	if ( !(dflags & DAMAGE_NO_PROTECTION) ) {

		// if TF_NO_FRIENDLY_FIRE is set, don't do damage to the target
		// if the attacker was on the same team
#ifdef MISSIONPACK
		if ( mod != MOD_JUICED && targ != attacker && !(dflags & DAMAGE_NO_TEAM_PROTECTION) && OnSameTeam (targ, attacker)  ) {
#else	
		if ( targ != attacker && OnSameTeam (targ, attacker)  ) {
#endif
			return;	// RWA: no team damage in any mode (TODO 41; was g_friendlyFire)
		}
#ifdef MISSIONPACK
		if (mod == MOD_PROXIMITY_MINE) {
			if (inflictor && inflictor->parent && OnSameTeam(targ, inflictor->parent)) {
				return;
			}
			if (targ == attacker) {
				return;
			}
		}
#endif

		// check for godmode
		if ( targ->flags & FL_GODMODE ) {
			return;
		}

#ifdef MISSIONPACK
        if ( targ == attacker && G_Mode()->selfDamage <= RWA_DMG_NONE && mod != MOD_KAMIKAZE )	// RWA: mode rule (was g_noSelfDamage)
            return;
#else
        if ( targ == attacker && G_Mode()->selfDamage <= RWA_DMG_NONE )	// RWA: mode rule (was g_noSelfDamage)
            return;
#endif
	}

	// RWA: QL battlesuit dampens all damage but falling, to 25%
	// (33% in the CTF factories: ctf, oneflag). Knockback is unchanged.
	if ( client && client->ps.powerups[PW_BATTLESUIT] ) {
		G_AddEvent( targ, EV_POWERUP_BATTLESUIT, 0 );
		if ( mod != MOD_FALLING ) {
			float dampen = 0.25f;
			if ( g_gametype.integer == GT_CTF || g_gametype.integer == GT_1FCTF ) {
				dampen = 0.33f;
			}
			damage = (int)( (float)damage * dampen );
		}
	}

	// always give half damage if hurting self
	// calculated after knockback, so rocket jumping works
	if ( targ == attacker) {
		damage *= 0.5;
	}

	if ( damage < 1 ) {
		damage = 1;
	}
#ifdef MISSIONPACK
	// RWA: QL Guard halves incoming damage, after knockback; outgoing damage is full
	if ( client && bg_itemlist[client->ps.stats[STAT_PERSISTANT_POWERUP]].giTag == PW_GUARD ) {
		damage = (int)( (float)damage * 0.5f );
	}
#endif
	take = damage;

	// RWA: selfDamage mode rule: health only, armor only or both
	rule = RWA_DMG_FULL;
	if ( client && !( dflags & DAMAGE_NO_PROTECTION )
#ifdef MISSIONPACK
		&& mod != MOD_KAMIKAZE	// RWA: kamikaze ignores the rules, as before
#endif
		) {
		if ( targ == attacker ) {
			rule = G_Mode()->selfDamage;
		}
	}

	if ( rule == RWA_DMG_HEALTH ) {
		asave = 0;	// RWA: armor is not touched
	} else if ( rule == RWA_DMG_ARMOR ) {
		// RWA: the armor takes all of it (up to what is left), health none
		asave = client->ps.stats[STAT_ARMOR];
		if ( dflags & DAMAGE_NO_ARMOR ) {
			asave = 0;
		}
		if ( asave > take ) {
			asave = take;
		}
		if ( asave < 0 ) {
			asave = 0;
		}
		client->ps.stats[STAT_ARMOR] -= asave;
		take = 0;
	} else {
    // save some from armor
    asave = CheckArmor( targ, take, dflags );
    take -= asave;
	}

	if ( g_debugDamage.integer ) {
		G_Printf( "%i: client:%i health:%i damage:%i armor:%i\n", level.time, targ->s.number,
			targ->health, take, asave );
	}

	// RWA: QL damage numbers, one per hit, sent to the attacker.
	// Shotgun pellets are summed and sent once per blast.
	if ( client && attacker->client && attacker != targ && targ->health > 0 && ( take || asave ) ) {
		if ( mod == MOD_SHOTGUN ) {
			rwaShotgunPlum[client->ps.clientNum] += damage;
		} else {
			vec3_t plumOrigin;
			VectorCopy( client->ps.origin, plumOrigin );
			plumOrigin[2] += 32;
			G_DamagePlum( attacker, plumOrigin, damage, G_WeaponForMod( mod ) );
		}
	}

	// RWA: scoreboard damage: enemies only (no self, no team, no world). The
	// whole hit counts, overkill included: health taken (not capped at the
	// health the target had) plus armor absorbed. "Taken" is the same number
	// for the victim, so the damage dealt and taken always add up over a match.
	// A hit of RWA_HIT_MAX or more is not a real hit but an instant kill
	// (telefrag, kamikaze: 100000), so only what the target actually had
	// (health + armor absorbed) counts for those.
	if ( client && attacker->client && targ != attacker && targ->health > 0
		&& !OnSameTeam( targ, attacker ) ) {
		int dealt;

		if ( damage >= RWA_HIT_MAX ) {
			dealt = ( targ->health > 0 ? targ->health : 0 ) + asave;
		} else {
			dealt = take + asave;
		}
		if ( dealt < 0 ) {
			dealt = 0;
		}
		attacker->client->rwaStats.damageGiven += dealt;
		client->rwaStats.damageTaken += dealt;

		// RWA: QL Clan Arena: +1 point per 100 damage (health + armor) to enemies
		if ( G_Mode()->roundBased && !G_Mode()->freeze && !G_Mode()->infected
			&& g_gametype.integer == GT_TEAM && !level.warmupTime
			&& level.roundState == ROUND_ACTIVE ) {
			int dmg = dealt;
			if ( damage < RWA_HIT_MAX ) {
				int hp = targ->health > 0 ? targ->health : 0;
				// asave is already capped at the armor the target had
				dmg = ( take < hp ? take : hp ) + asave;
			}
			attacker->client->rwaRoundDamage += dmg;
			while ( attacker->client->rwaRoundDamage >= 100 ) {
				attacker->client->rwaRoundDamage -= 100;
				AddScore( attacker, attacker->r.currentOrigin, 1 );
			}
		}
	}

	// add to the attacker's hit counter (if the target isn't a general entity like a prox mine)
	if ( attacker->client && client && targ != attacker && targ->health > 0
			&& targ->s.eType != ET_MISSILE
			&& targ->s.eType != ET_GENERAL) {
		// RWA: the damage-based hit counter is always used (cg_hitBeep, TODO 32);
		// the armor-based one was only built with MISSIONPACK
		// we may hit multiple targets from different teams
		// so usual PERS_HITS increments/decrements could result in ZERO delta
		if ( OnSameTeam( targ, attacker ) ) {
			attacker->client->damage.team++;
		} else {
			attacker->client->damage.enemy++;
			// accumulate damage during server frame
			attacker->client->damage.amount += take + asave;
		}
	}

	// add to the damage inflicted on a player this frame
	// the total will be turned into screen blends and view angle kicks
	// at the end of the frame
	if ( client ) {
		if ( attacker ) { // FIXME: always true?
			client->ps.persistant[PERS_ATTACKER] = attacker->s.number;
		} else {
			client->ps.persistant[PERS_ATTACKER] = ENTITYNUM_WORLD;
		}
		client->damage_armor += asave;
		client->damage_blood += take;
		client->damage_knockback += knockback;
		if ( dir ) {
			VectorCopy ( dir, client->damage_from );
			client->damage_fromWorld = qfalse;
		} else {
			VectorCopy ( targ->r.currentOrigin, client->damage_from );
			client->damage_fromWorld = qtrue;
		}
	}

	// See if it's the player hurting the emeny flag carrier
#ifdef MISSIONPACK
	if( g_gametype.integer == GT_CTF || g_gametype.integer == GT_1FCTF ) {
#else
	if( g_gametype.integer == GT_CTF) {
#endif
		Team_CheckHurtCarrier(targ, attacker);
	}

	if (targ->client) {
		// set the last client who damaged the target
		targ->client->lasthurt_client = attacker->s.number;
		targ->client->lasthurt_mod = mod;
	}

	// do the damage
	if (take) {
		int	awardTaken;		// RWA: health and armor this hit took (Ratmod dmgTaken)
		int	lastDmgGivenEntityNum = -1;	// RWA: attacker's previous hit, for the combo awards
		int	lastDmgGivenTime = 0;		// RWA
		int	lastDmgGivenMOD = MOD_UNKNOWN;	// RWA

		awardTaken = take + ( asave > 0 ? asave : 0 );	// RWA
		if ( attacker->client ) {
			lastDmgGivenEntityNum = attacker->client->awardLife.lastDmgGivenEntityNum;	// RWA
			lastDmgGivenTime = attacker->client->awardLife.lastDmgGivenTime;	// RWA
			lastDmgGivenMOD = attacker->client->awardLife.lastDmgGivenMOD;	// RWA
		}

		targ->health = targ->health - take;
		if ( targ->client ) {
			targ->client->ps.stats[STAT_HEALTH] = targ->health;
		}

		// RWA: Ratmod hit awards
		G_AwardsOnHit( targ, inflictor, attacker, mod, damage, awardTaken,
			lastDmgGivenEntityNum, lastDmgGivenTime, lastDmgGivenMOD );
			
		if ( targ->health <= 0 ) {
			// RWA: Combo Kill award (Quake Live style: different weapon within 2500 ms)
			G_CheckComboAwards( targ, attacker, mod, lastDmgGivenEntityNum, lastDmgGivenTime, lastDmgGivenMOD );
			if ( client )
				targ->flags |= FL_NO_KNOCKBACK;

			if (targ->health < -999)
				targ->health = -999;

			targ->enemy = attacker;
			targ->die (targ, inflictor, attacker, take, mod);
			return;
		} else if ( targ->pain ) {
			targ->pain (targ, attacker, take);
		}

		// RWA: Ratmod: the player took damage and survived, check for Immortality
		if ( targ->client && targ->client->ps.pm_type != PM_DEAD && awardTaken > 0 ) {
			G_CheckImmortality( targ );
		}
	}

	// RWA: a hit fully absorbed by armor (take == 0) is still damage the
	// RWA: attacker gave, so remember it as their last hit for the Combo Kill
	if ( !take && asave > 0 && targ->client && targ->client->ps.pm_type != PM_DEAD
		&& attacker->client && targ != attacker && !OnSameTeam( targ, attacker ) ) {
		attacker->client->awardLife.lastDmgGivenEntityNum = targ->s.number;	// RWA
		attacker->client->awardLife.lastDmgGivenTime = level.time;	// RWA
		attacker->client->awardLife.lastDmgGivenMOD = mod;	// RWA
	}

}


/*
============
CanDamage

Returns qtrue if the inflictor can directly damage the target.  Used for
explosions and melee attacks.
============
*/
qboolean CanDamage( gentity_t *targ, vec3_t origin )
{
	//we check if the attacker can damage the target, return qtrue if yes, qfalse if no
	vec3_t	dest;
	trace_t	tr;
	vec3_t	midpoint;
	vec3_t				size;

	// use the midpoint of the bounds instead of the origin, because bmodels may have their origin 0,0,0
	VectorAdd (targ->r.absmin, targ->r.absmax, midpoint);
	VectorScale( midpoint, 0.5, dest );

	trap_Trace ( &tr, origin, vec3_origin, vec3_origin, dest, ENTITYNUM_NONE, MASK_SOLID);
	if (tr.fraction == 1.0 || tr.entityNum == targ->s.number)
		return qtrue;

	VectorSubtract( targ->r.absmax, targ->r.absmin, size );
	
	// top quad

	// - +
	// - -
	VectorCopy( targ->r.absmax, dest );
	trap_Trace ( &tr, origin, vec3_origin, vec3_origin, dest, ENTITYNUM_NONE, MASK_SOLID);
	if (tr.fraction == 1.0)
		return qtrue;

	// + -
	// - -
	dest[0] -= size[0];
	trap_Trace( &tr, origin, vec3_origin, vec3_origin, dest, ENTITYNUM_NONE, MASK_SOLID );
	if ( tr.fraction == 1.0 )
		return qtrue;

	// - -
	// + -
	dest[1] -= size[1];
	trap_Trace( &tr, origin, vec3_origin, vec3_origin, dest, ENTITYNUM_NONE, MASK_SOLID );
	if ( tr.fraction == 1.0 )
		return qtrue;

	// - -
	// - +
	dest[0] += size[0];
	trap_Trace( &tr, origin, vec3_origin, vec3_origin, dest, ENTITYNUM_NONE, MASK_SOLID );
	if ( tr.fraction == 1.0 )
		return qtrue;

	// bottom quad

	// - -
	// + -
	VectorCopy( targ->r.absmin, dest );
	trap_Trace ( &tr, origin, vec3_origin, vec3_origin, dest, ENTITYNUM_NONE, MASK_SOLID);
	if (tr.fraction == 1.0)
		return qtrue;

	// - -
	// - +
	dest[0] += size[0];
	trap_Trace ( &tr, origin, vec3_origin, vec3_origin, dest, ENTITYNUM_NONE, MASK_SOLID);
	if (tr.fraction == 1.0)
		return qtrue;

	// - +
	// - -
	dest[1] += size[1];
	trap_Trace ( &tr, origin, vec3_origin, vec3_origin, dest, ENTITYNUM_NONE, MASK_SOLID);
	if (tr.fraction == 1.0)
		return qtrue;

	// + -
	// - -
	dest[0] -= size[0];
	trap_Trace( &tr, origin, vec3_origin, vec3_origin, dest, ENTITYNUM_NONE, MASK_SOLID );
	if ( tr.fraction == 1.0 )
		return qtrue;

	return qfalse;
}


/*
============
G_RadiusDamage
============
*/
qboolean G_RadiusDamage ( vec3_t origin, gentity_t *attacker, float damage, float radius,
					 gentity_t *ignore, int mod) {
	float		points, dist;
	gentity_t	*ent;
	int			entityList[MAX_GENTITIES];
	int			numListedEntities;
	vec3_t		mins, maxs;
	vec3_t		v;
	vec3_t		dir;
	int			i, e;
	qboolean	hitClient = qfalse;

	if ( radius < 1 ) {
		radius = 1;
	}

	for ( i = 0 ; i < 3 ; i++ ) {
		mins[i] = origin[i] - radius;
		maxs[i] = origin[i] + radius;
	}

	numListedEntities = trap_EntitiesInBox( mins, maxs, entityList, MAX_GENTITIES );

	for ( e = 0 ; e < numListedEntities ; e++ ) {
		ent = &g_entities[entityList[ e ]];

		if (ent == ignore)
			continue;
		if (!ent->takedamage)
			continue;

		// find the distance from the edge of the bounding box
		for ( i = 0 ; i < 3 ; i++ ) {
			if ( origin[i] < ent->r.absmin[i] ) {
				v[i] = ent->r.absmin[i] - origin[i];
			} else if ( origin[i] > ent->r.absmax[i] ) {
				v[i] = origin[i] - ent->r.absmax[i];
			} else {
				v[i] = 0;
			}
		}

		dist = VectorLength( v );
		if ( dist >= radius ) {
			continue;
		}

		points = damage * ( 1.0 - dist / radius );

		if( CanDamage (ent, origin) ) {
			if( LogAccuracyHit( ent, attacker ) ) {
				hitClient = qtrue;
			}
			VectorSubtract (ent->r.currentOrigin, origin, dir);
			// push the center of mass higher than the origin so players
			// get knocked into the air more
			dir[2] += 24;
			G_Damage (ent, NULL, attacker, dir, origin, (int)points, DAMAGE_RADIUS, mod);
		}
	}

	return hitClient;
}

// RWA: ===================================================================
// RWA: Ratmod extra awards. Ported from Ratmod (ratoa_gamecode by Rodent
// RWA: Control and contributors, GPL v2): game/g_combat.c, g_client.c,
// RWA: g_cmds.c, g_killspree.c. Trigger rules and numbers are Ratmod's;
// RWA: differences are marked where they are made.
// RWA: ===================================================================

#define RWA_COMBOKILL_TIME		2500	// RWA: Quake Live style Combo Kill window (was Ratmod ROCKETRAIL_TIME 1550 / LGRAIL_TIME 600)
#define RWA_TWITCHRAIL_TIME		135		// RWA: Ratmod TWITCHRAIL_TIME
#define RWA_TWITCHRAIL_COS		0.573576f	// RWA: cos(55 degrees), Ratmod TWITCHRAIL_ANGLE
#define RWA_TWITCHRAIL_DISTANCE	100.0f	// RWA: Ratmod TWITCHRAIL_DISTANCE
#define RWA_IMMORTALITY_DAMAGE	800		// RWA: Ratmod IMMORTALITY_DAMAGE

// RWA: names for the "Award:" log line
static const char *rwaAwardNames[EAWARD_NUM_AWARDS] = {
	"FRAGS", "ACCURACY", "TELEFRAG", "INTERDIMENSIONAL", "ROCKETSNIPER",
	"FULLSG", "IMMORTALITY", "AIRROCKET", "AIRGRENADE", "COMBOKILL",	// RWA: was ROCKETRAIL
	"LGRAIL", "RAILMASTER", "DEADHAND", "AIMBOT", "SHOWSTOPPER",
	"AMBUSH", "KAMIKAZE", "STRONGMAN", "HERO", "RAT",
	"BUTCHER", "KILLINGSPREE", "RAMPAGE", "MASSACRE", "UNSTOPPABLE",
	"GRIMREAPER", "REVENGE", "BERSERKER", "VAPORIZED", "THAWBUDDY",
	"PERFECT"	// RWA: round-end Perfect
};

/*
==================
G_AwardsReset

RWA: clear the award state; called wherever rwaStats is cleared
==================
*/
void G_AwardsReset( gclient_t *client ) {
	memset( &client->awardTrack, 0, sizeof( client->awardTrack ) );
	memset( &client->awardLife, 0, sizeof( client->awardLife ) );
}

/*
==================
G_AwardEAward

RWA: Ratmod G_AwardEAward + AwardMessage: count the award, log it, and tell
the player and everyone following them ("award <id> <count>")
==================
*/
void G_AwardEAward( gentity_t *player, extAward_t award ) {
	int			i, count;
	gentity_t	*other;

	if ( !player || !player->client || award < 0 || award >= EAWARD_NUM_AWARDS ) {
		return;
	}

	count = ++player->client->awardTrack.counts[award];
	G_LogPrintf( "Award: %i %i: %s gained the %s award\n", player->client->ps.clientNum,
		6 + award, player->client->pers.netname, rwaAwardNames[award] );

	for ( i = 0 ; i < level.maxclients ; i++ ) {
		other = &g_entities[i];
		if ( !other->inuse || !other->client
			|| other->client->pers.connected != CON_CONNECTED
			|| ( other->r.svFlags & SVF_BOT )
			|| other->client->ps.clientNum != player - g_entities ) {
			continue;
		}
		trap_SendServerCommand( i, va( "award %i %i", award, count ) );
	}
}

/*
==================
G_ModeHasRounds

RWA: round modes (Clan Arena and Freeze families, Tourney Arena), where
Ratmod turns Immortality off
==================
*/
static qboolean G_ModeHasRounds( void ) {
	const bg_mode_t *rules = G_Mode();

	if ( !Q_stricmp( rules->group, "Clan Arena" ) || !Q_stricmp( rules->group, "Freeze" ) ) {
		return qtrue;
	}
	if ( !Q_stricmp( rules->name, "ta" ) ) {
		return qtrue;
	}
	return qfalse;
}

/*
==================
G_CheckKamikazeAward

RWA: Ratmod: the owner's missile explosion killed an enemy and the owner
==================
*/
void G_CheckKamikazeAward( gentity_t *attacker, int killsBefore, int deathsBefore ) {
	if ( !attacker || !attacker->client ) {
		return;
	}
	if ( attacker->client->awardTrack.kills <= killsBefore || attacker->client->awardTrack.deaths <= deathsBefore ) {
		return;
	}
	G_AwardEAward( attacker, EAWARD_KAMIKAZE );
}

/*
==================
G_CheckStrongmanAward

RWA: Ratmod: killed every enemy (3 or more) with nobody else killing them in
between; a player who dies has to start over
==================
*/
static void G_CheckStrongmanAward( gentity_t *attacker, gentity_t *victim ) {
	int			i;
	int			numKilled = 0, numEnemies = 0;
	qboolean	reset = qfalse;
	gclient_t	*client;

	// the victim's own run is over
	for ( i = 0 ; i < level.maxclients ; i++ ) {
		client = &level.clients[i];
		if ( client->pers.connected != CON_CONNECTED ) {
			continue;
		}
		if ( client->awardTrack.strongmanBy == victim->s.number + 1 ) {
			client->awardTrack.strongmanBy = 0;
		}
	}

	if ( !attacker || !attacker->client || attacker == victim ) {
		return;
	}

	victim->client->awardTrack.strongmanBy = attacker->s.number + 1;

	for ( ;; ) {
		for ( i = 0 ; i < level.maxclients ; i++ ) {
			client = &level.clients[i];
			if ( client->pers.connected != CON_CONNECTED ) {
				continue;
			}
			if ( client->sess.sessionTeam == TEAM_SPECTATOR ) {
				continue;
			}

			if ( g_gametype.integer >= GT_TEAM ) {
				if ( client->sess.sessionTeam == attacker->client->sess.sessionTeam ) {
					continue;
				}
			} else if ( i == attacker->s.number ) {
				client->awardTrack.strongmanBy = 0;
				continue;
			}

			if ( reset ) {
				client->awardTrack.strongmanBy = 0;
				continue;
			}

			numEnemies++;

			if ( client->awardTrack.strongmanBy == attacker->s.number + 1 ) {
				numKilled++;
			} else {
				client->awardTrack.strongmanBy = 0;
			}
		}
		if ( reset ) {
			break;
		}
		if ( numKilled == numEnemies && numEnemies >= 3 ) {
			G_AwardEAward( attacker, EAWARD_STRONGMAN );
			reset = qtrue;
		} else {
			break;
		}
	}
}

/*
==================
G_CheckAmbushAward

RWA: Ratmod: killed an enemy within 800 ms after they came out of a
teleporter (the killer did not teleport in the last 1500 ms), or within
1800 ms after they spawned; not by telefrag or a teleported missile. Ratmod also compares its
unlagged shift time with the teleport time; RWA's Unlagged clears a
player's history when they teleport, so a shifted target is always past the
teleporter and that test is left out.
==================
*/
static void G_CheckAmbushAward( gentity_t *victim, gentity_t *inflictor, gentity_t *attacker, int meansOfDeath ) {	// RWA: + inflictor
	if ( !attacker || !attacker->client || attacker == victim || OnSameTeam( attacker, victim ) ) {
		return;
	}
	if ( meansOfDeath == MOD_TELEFRAG ) {
		return;
	}
	if ( inflictor && inflictor->rwaMissileTeleported ) {
		return;	// RWA: as Ratmod, a teleported missile is Interdimensional instead
	}
	if ( ( victim->client->awardLife.lastTeleportTime
			&& victim->client->awardLife.lastTeleportTime + 800 >= level.time
			&& attacker->client->awardLife.lastTeleportTime + 1500 < level.time )
		|| victim->client->respawnTime + 1800 >= level.time ) {
		G_AwardEAward( attacker, EAWARD_AMBUSH );
	}
}

/*
==================
G_CheckVaporizedAward

RWA: Ratmod: more than 100 plasma damage to the victim within 800 ms
(window / 1.3 with Haste, damage x quad factor with Quad)
==================
*/
static void G_CheckVaporizedAward( gentity_t *attacker, gentity_t *victim ) {
	rwaAwardLife_t		*life = &attacker->client->awardLife;
	int					i = life->damageHistoryHead % RWA_DAMAGE_HISTORY;
	rwaDamageRecord_t	*dr;
	int					totalPlasmaDamage = 0;
	int					awardDamage = 100;
	int					awardTime = 800;

	if ( attacker->client->ps.powerups[PW_HASTE] ) {
		awardTime = (int)( awardTime / 1.3f );
	}
	if ( attacker->client->ps.powerups[PW_QUAD] && RWA_QUAD_FACTOR > 1 ) {
		awardDamage *= RWA_QUAD_FACTOR;
	}

	do {
		dr = &life->damageHistory[i];
		if ( dr->damage <= 0 ) {
			break;
		}
		if ( victim != dr->target
			|| ( dr->mod != MOD_PLASMA && dr->mod != MOD_PLASMA_SPLASH )
			|| ( dr->died && i != ( life->damageHistoryHead % RWA_DAMAGE_HISTORY ) ) ) {
			break;
		}
		totalPlasmaDamage += dr->damage;
		if ( level.time - dr->time > awardTime ) {
			break;
		}
		if ( totalPlasmaDamage > awardDamage ) {
			G_AwardEAward( attacker, EAWARD_VAPORIZED );
			break;
		}
		i = ( i + RWA_DAMAGE_HISTORY - 1 ) % RWA_DAMAGE_HISTORY;
	} while ( i != life->damageHistoryHead );
}

/*
==================
G_CheckSpreeAward

RWA: Ratmod sprees (g_killspree.c with the shipped sprees.dat): 5, 10, 15,
20 and 25 enemy kills without dying, then Grim Reaper every 5 more.
Ratmod also prints a spree line to everyone; RWA only gives the award.
==================
*/
static void G_CheckSpreeAward( gentity_t *attacker ) {
	int streak = attacker->client->awardTrack.killStreak;

	if ( streak < 5 || streak % 5 != 0 ) {
		return;
	}
	switch ( streak / 5 ) {
	case 1:
		G_AwardEAward( attacker, EAWARD_KILLINGSPREE );
		break;
	case 2:
		G_AwardEAward( attacker, EAWARD_RAMPAGE );
		break;
	case 3:
		G_AwardEAward( attacker, EAWARD_MASSACRE );
		break;
	case 4:
		G_AwardEAward( attacker, EAWARD_UNSTOPPABLE );
		break;
	default:
		G_AwardEAward( attacker, EAWARD_GRIMREAPER );
		break;
	}
}

/*
==================
G_CheckDeathEAwards

RWA: Ratmod G_CheckDeathEAwards, plus the TA kamikaze holdable (user
decision): a kamikaze its holder set off counts as Kamikaze (once per
explosion); one set off by the death timer that kills the holder's killer
counts as Dead Hand.
==================
*/
static void G_CheckDeathEAwards( gentity_t *victim, gentity_t *inflictor, gentity_t *attacker, int meansOfDeath ) {	// RWA: + inflictor
	rwaAwardTrack_t *track;

	if ( !attacker || !attacker->client || attacker == victim || OnSameTeam( attacker, victim ) ) {
		return;
	}
	track = &attacker->client->awardTrack;

	if ( victim->s.powerups & ( ( 1 << PW_QUAD ) | ( 1 << PW_BATTLESUIT ) | ( 1 << PW_HASTE )
		| ( 1 << PW_INVIS ) | ( 1 << PW_REGEN ) | ( 1 << PW_FLIGHT ) ) ) {
		G_AwardEAward( attacker, EAWARD_SHOWSTOPPER );
	}

	if ( meansOfDeath == MOD_PLASMA || meansOfDeath == MOD_PLASMA_SPLASH ) {
		G_CheckVaporizedAward( attacker, victim );
	}

	switch ( meansOfDeath ) {
	case MOD_TELEFRAG:
		G_AwardEAward( attacker, EAWARD_TELEFRAG );
		break;
	case MOD_ROCKET:
	case MOD_ROCKET_SPLASH:
	case MOD_GRENADE:
	case MOD_GRENADE_SPLASH:
	case MOD_PLASMA:
	case MOD_PLASMA_SPLASH:
	case MOD_NAIL:
	case MOD_BFG:
	case MOD_BFG_SPLASH:
		if ( attacker->client->ps.pm_type == PM_DEAD
			&& track->lastKiller != 0
			&& track->lastKiller != attacker->s.number + 1
			&& track->lastKiller == victim->s.number + 1 ) {
			G_AwardEAward( attacker, EAWARD_DEADHAND );
		}
		if ( inflictor && inflictor->rwaMissileTeleported ) {
			G_AwardEAward( attacker, EAWARD_TELEMISSILE_FRAG );	// RWA: Interdimensional
		}
		break;
	case MOD_KAMIKAZE:
		if ( !level.rwaKamikaze ) {
			break;
		}
		if ( level.rwaKamikaze->rwaKamikazeTimer ) {
			if ( track->lastKiller != 0 && track->lastKiller == victim->s.number + 1 ) {
				G_AwardEAward( attacker, EAWARD_DEADHAND );
			}
		} else if ( !level.rwaKamikaze->rwaKamikazeAwarded ) {
			level.rwaKamikaze->rwaKamikazeAwarded = qtrue;
			G_AwardEAward( attacker, EAWARD_KAMIKAZE );
		}
		break;
	default:
		break;
	}

	// Revenge: the first kill after respawning, within 5 s, on your last killer, once per death
	if ( track->lastDeathTime > 0
		&& track->lastKiller == victim->s.number + 1
		&& attacker->client->respawnTime > track->lastDeathTime
		&& attacker->client->respawnTime < level.time
		&& attacker->client->respawnTime + 5 * 1000 > level.time
		&& attacker->client->lastkilled_client == -1
		&& !track->gotRevenge ) {
		track->gotRevenge = qtrue;
		G_AwardEAward( attacker, EAWARD_REVENGE );
	}

	// Rat: 3 kills in a row with 30 health or less
	if ( attacker->client->ps.stats[STAT_HEALTH] <= 30 ) {
		if ( ++attacker->client->awardLife.ratFragCounter >= 3 ) {
			attacker->client->awardLife.ratFragCounter = 0;
			G_AwardEAward( attacker, EAWARD_RAT );
		}
	} else {
		attacker->client->awardLife.ratFragCounter = 0;
	}
}

/*
==================
G_AwardsPlayerDied

RWA: player_die hook, in Ratmod's order: Ambush, sprees, the victim's death
record, Strongman, then the death awards
==================
*/
static void G_AwardsPlayerDied( gentity_t *self, gentity_t *inflictor, gentity_t *attacker, int meansOfDeath ) {
	qboolean enemyKill;

	enemyKill = ( attacker && attacker->client && attacker != self && !OnSameTeam( self, attacker ) );

	G_CheckAmbushAward( self, inflictor, attacker, meansOfDeath );

	self->client->awardTrack.deaths++;
	self->client->awardTrack.killStreak = 0;
	if ( enemyKill ) {
		attacker->client->awardTrack.kills++;
		attacker->client->awardTrack.killStreak++;
		G_CheckSpreeAward( attacker );
	}

	self->client->awardTrack.lastDeathTime = level.time;
	self->client->awardTrack.lastKiller = ( attacker && attacker->client ) ? attacker->s.number + 1 : 0;
	self->client->awardTrack.gotRevenge = qfalse;

	G_CheckStrongmanAward( attacker, self );
	G_CheckDeathEAwards( self, inflictor, attacker, meansOfDeath );
}

/*
==================
G_RecordDamageGiven

RWA: Ratmod G_RecordDamageGivenHistory (Vaporized)
==================
*/
static void G_RecordDamageGiven( gentity_t *attacker, int mod, int damage, gentity_t *target ) {
	rwaAwardLife_t		*life = &attacker->client->awardLife;
	rwaDamageRecord_t	*dr;

	if ( damage <= 0 ) {
		return;
	}
	life->damageHistoryHead = ( life->damageHistoryHead + 1 ) % RWA_DAMAGE_HISTORY;
	dr = &life->damageHistory[life->damageHistoryHead];
	dr->target = target;
	dr->mod = mod;
	dr->damage = damage;
	dr->died = ( target->health <= 0 );
	dr->time = level.time;
}

/*
==================
G_AwardsOnHit

RWA: G_Damage hook (after health is taken): Rocket Sniper, Air Rocket and
Air Grenade, Rail Master, Aimbot, Immortality damage, and the attacker's
last-hit record for the combos
==================
*/
static void G_AwardsOnHit( gentity_t *targ, gentity_t *inflictor, gentity_t *attacker, int mod, int damage,
	int taken, int lastDmgGivenEntityNum, int lastDmgGivenTime, int lastDmgGivenMOD ) {
	gclient_t	*cl;
	trace_t		tr;
	vec3_t		below, forward;
	int			sz, idx, i;

	if ( !targ->client || targ->client->ps.pm_type == PM_DEAD ) {
		return;
	}

	// Immortality counts damage from enemy players only, and not in round modes
	if ( attacker && attacker->client && targ != attacker && !OnSameTeam( targ, attacker ) && !G_ModeHasRounds() ) {
		targ->client->awardLife.dmgTakenImmortality += taken;
	}

	if ( !attacker || !attacker->client || targ == attacker || OnSameTeam( targ, attacker ) ) {
		return;
	}

	// Rocket Sniper: direct rocket from 800 or more units (to where the rocket started)
	if ( mod == MOD_ROCKET && inflictor
		&& Distance( targ->r.currentOrigin, inflictor->s.pos.trBase ) >= 800.0f ) {
		G_AwardEAward( attacker, EAWARD_ROCKETSNIPER );
	}

	// Air Rocket / Air Grenade: direct hit on a victim in the air for a while, not point blank
	if ( ( mod == MOD_ROCKET || mod == MOD_GRENADE ) && inflictor ) {
		qboolean airborne = qtrue;

		if ( targ->client->awardLife.lastGroundTime != 0 && level.time - targ->client->awardLife.lastGroundTime < 800 ) {
			if ( level.time - targ->client->awardLife.lastGroundTime < 200 ) {
				airborne = qfalse;
			} else {
				// not airborne for long: at least well above the ground?
				VectorSet( below, 0, 0, -140 );
				VectorAdd( below, targ->r.currentOrigin, below );
				trap_Trace( &tr, targ->r.currentOrigin, vec3_origin, vec3_origin, below, targ->s.number, MASK_SOLID | MASK_WATER );
				if ( tr.fraction < 1.0f ) {
					airborne = qfalse;
				}
			}
		}
		if ( airborne && Distance( targ->r.currentOrigin, inflictor->s.pos.trBase ) >= ( mod == MOD_ROCKET ? 140 : 100 ) ) {
			G_AwardEAward( attacker, mod == MOD_ROCKET ? EAWARD_AIRROCKET : EAWARD_AIRGRENADE );
		}
	}

	// Rail Master: the same rail shot already hit another enemy this frame
	if ( mod == MOD_RAILGUN && lastDmgGivenMOD == MOD_RAILGUN && lastDmgGivenTime == level.time
		&& lastDmgGivenEntityNum != attacker->s.number ) {
		G_AwardEAward( attacker, EAWARD_RAILTWO );
	}

	// Aimbot: rail hit from 100+ units with the view turned more than 55 degrees in the last 135 ms
	cl = attacker->client;
	if ( mod == MOD_RAILGUN && cl->awardLife.lastTeleportTime + RWA_TWITCHRAIL_TIME < level.time
		&& Distance( targ->r.currentOrigin, attacker->r.currentOrigin ) >= RWA_TWITCHRAIL_DISTANCE ) {
		sz = cl->awardLife.viewHistorySize;
		if ( sv_fps.integer > 0 && ( RWA_TWITCHRAIL_TIME * sv_fps.integer ) / 1000 < sz ) {
			sz = ( RWA_TWITCHRAIL_TIME * sv_fps.integer ) / 1000;
		}
		AngleVectors( cl->ps.viewangles, forward, NULL, NULL );
		idx = ( cl->awardLife.viewHead + RWA_VIEW_HISTORY - sz ) % RWA_VIEW_HISTORY;
		for ( i = 0 ; i < sz ; i++ ) {
			// RWA: compares the cosine instead of Ratmod's acos(); same test
			if ( DotProduct( forward, cl->awardLife.viewHistory[idx] ) < RWA_TWITCHRAIL_COS ) {
				G_AwardEAward( attacker, EAWARD_TWITCHRAIL );
				break;
			}
			idx = ( idx + 1 ) % RWA_VIEW_HISTORY;
		}
	}

	G_RecordDamageGiven( attacker, mod, damage, targ );
	cl->awardLife.lastDmgGivenEntityNum = targ->s.number;
	cl->awardLife.lastDmgGivenTime = level.time;
	cl->awardLife.lastDmgGivenMOD = mod;
}

/*
==================
G_CheckComboAwards

RWA: Quake Live style Combo Kill: kill an enemy with a different weapon
RWA: than the one you last damaged an enemy with, within 2500 ms. Direct
RWA: and splash of the same gun are one weapon (RWA_WeaponForMOD). Was
RWA: Ratmod's Rocket-Rail (airborne, 1550 ms) and LG-Rail (600 ms).
==================
*/
static void G_CheckComboAwards( gentity_t *victim, gentity_t *attacker, int mod,
	int lastDmgGivenEntityNum, int lastDmgGivenTime, int lastDmgGivenMOD ) {
	int elapsed;
	int prevWep, killWep;	// RWA

	if ( lastDmgGivenTime == 0
		|| !victim->client || victim->client->ps.pm_type == PM_DEAD
		|| !attacker || !attacker->client || victim == attacker	// RWA: no self kills
		|| OnSameTeam( attacker, victim )
		|| victim->s.number != lastDmgGivenEntityNum ) {
		return;
	}

	elapsed = level.time - lastDmgGivenTime;
	if ( elapsed < 0 || elapsed > RWA_COMBOKILL_TIME ) {	// RWA: 2500 ms window
		return;
	}

	prevWep = RWA_WeaponForMOD( lastDmgGivenMOD );	// RWA
	killWep = RWA_WeaponForMOD( mod );	// RWA
	if ( prevWep == WP_NONE || killWep == WP_NONE || prevWep == killWep ) {	// RWA: weapons only, and different
		return;
	}

	G_AwardEAward( attacker, EAWARD_ROCKETRAIL );	// RWA: the Combo Kill voice (combokill.ogg)
}

/*
==================
G_CheckImmortality

RWA: Ratmod: 800 damage from enemies taken without dying
==================
*/
static void G_CheckImmortality( gentity_t *ent ) {
	if ( ent->client->awardLife.dmgTakenImmortality < RWA_IMMORTALITY_DAMAGE ) {
		return;
	}
	ent->client->awardLife.dmgTakenImmortality -= RWA_IMMORTALITY_DAMAGE;
	G_AwardEAward( ent, EAWARD_IMMORTALITY );
}

/*
==================
G_AwardStoreView

RWA: Ratmod G_StoreViewVectorHistory, once per server frame (Aimbot)
==================
*/
void G_AwardStoreView( gclient_t *client ) {
	rwaAwardLife_t *life = &client->awardLife;

	AngleVectors( client->ps.viewangles, life->viewHistory[life->viewHead], NULL, NULL );
	life->viewHead = ( life->viewHead + 1 ) % RWA_VIEW_HISTORY;
	if ( ++life->viewHistorySize > RWA_VIEW_HISTORY ) {
		life->viewHistorySize = RWA_VIEW_HISTORY;
	}
}
