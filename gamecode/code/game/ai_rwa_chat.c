/*
===========================================================================
ReQoning Wave Arena - ai_rwa_chat.c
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
// bot chat: short, rare, non-spammy lines for match events (respects bot_nochat / bot_fastchat)
// clean-room RWA bot AI, written from first principles for RWA (GPL v2).

#include "g_local.h"
#include "ai_rwa.h"

#define RWA_CHAT_COOLDOWN		25000	// one bot: at most one line per 25 s
#define RWA_CHAT_GLOBAL_GAP		6000	// all bots: a line per 6 s at most

// original RWA lines (Pew Pew Productions). %s is the other player.
static const char *rwaChatEnter[] = {
	"hey all", "evening", "let's go", "gl hf", "ready when you are", NULL
};
static const char *rwaChatStart[] = {
	"gl hf", "here we go", "good luck", "let's have a clean one", NULL
};
static const char *rwaChatKill[] = {
	"sorry %s", "gotcha %s", "too slow %s", "nice try %s", "that one was mine", "lucky angle", "keep moving %s", NULL
};
static const char *rwaChatDeath[] = {
	"nice one %s", "ok that was good", "ugh", "lag... just kidding, gg %s", "you got me %s", "next time %s", NULL
};
static const char *rwaChatSuicide[] = {
	"oops", "that did not go as planned", "my bad", "physics wins again", NULL
};
static const char *rwaChatPraise[] = {
	"great shot %s", "clean rail %s", "wow %s", "respect %s", NULL
};
static const char *rwaChatWin[] = {
	"gg all", "gg wp", "good games", "fun match, gg", NULL
};
static const char *rwaChatLose[] = {
	"gg", "gg, you earned it", "good game everyone", NULL
};

static const char **rwaChatLines[RWA_CHAT_NUM] = {
	rwaChatEnter, rwaChatStart, rwaChatKill, rwaChatDeath, rwaChatSuicide, rwaChatPraise, rwaChatWin, rwaChatLose
};

// base chance per event (scaled by the bot's chattiness)
static const float rwaChatChance[RWA_CHAT_NUM] = {
	0.35f, 0.25f, 0.10f, 0.10f, 0.15f, 0.30f, 0.6f, 0.6f,
	0.15f, 0.5f, 0.5f	// enemy_suicide, hit_talking, random
};

static int RWA_CountLines( const char **lines ) {
	int		n;

	n = 0;
	while ( lines[n] ) {
		n++;
	}
	return n;
}

/*
==========================================================================
BotLib _t.c chat (stock Q3 style)

Each bot gets a BotLib chat state that loads the chat file named by its
character file (CHARACTERISTIC_CHAT_FILE / CHARACTERISTIC_CHAT_NAME, e.g.
botfiles/bots/beret_t.c "beret"). Lines are picked and expanded by BotLib
(trap_BotInitialChat) and then read out with trap_BotGetChatMessage, so the
RWA pacing below (cooldowns, typing delay, talk balloon, bot_nochat /
bot_fastchat) still decides when the line is actually said.
If a chat file cannot be loaded the bot falls back to the built-in RWA lines.
==========================================================================
*/

#define RWA_CHAT_GENDERLESS		0
#define RWA_CHAT_GENDERFEMALE	1
#define RWA_CHAT_GENDERMALE		2

#define RWA_CHAT_RANDOM_GAP		45000	// random_insult / random_misc: one try per 45 s per bot

// load this bot's botfiles/bots/<name>_t.c through BotLib
void RWA_ChatSetup( rwaBot_t *bs ) {
	char	file[MAX_QPATH], name[MAX_QPATH], gender[MAX_QPATH], netname[MAX_NETNAME];
	char	userinfo[MAX_INFO_STRING];
	int		cs;

	bs->cs = 0;
	bs->chatLoaded = qfalse;
	bs->chatKeep = qfalse;
	bs->chatMod = MOD_UNKNOWN;
	bs->lastRandomChat = level.time;
	bs->lastKilled = -1;
	if ( !bs->character ) {
		return;
	}
	cs = trap_BotAllocChatState();
	if ( !cs ) {
		G_Printf( S_COLOR_YELLOW "RWA bot chat: no chat state for client %d, using built-in lines\n", bs->client );
		return;
	}
	bs->cs = cs;
	trap_Characteristic_String( bs->character, CHARACTERISTIC_CHAT_FILE, file, sizeof( file ) );
	trap_Characteristic_String( bs->character, CHARACTERISTIC_CHAT_NAME, name, sizeof( name ) );
	if ( !file[0] || !name[0] || trap_BotLoadChatFile( cs, file, name ) != BLERR_NOERROR ) {
		G_Printf( S_COLOR_YELLOW "RWA bot chat: client %d could not load chat %s from %s, using built-in lines\n",
			bs->client, name, file );
		trap_BotFreeChatState( cs );
		bs->cs = 0;
		return;
	}
	trap_Characteristic_String( bs->character, CHARACTERISTIC_GENDER, gender, sizeof( gender ) );
	switch ( gender[0] ) {
	case 'f':
		trap_BotSetChatGender( cs, RWA_CHAT_GENDERFEMALE );
		break;
	case 'm':
		trap_BotSetChatGender( cs, RWA_CHAT_GENDERMALE );
		break;
	default:
		trap_BotSetChatGender( cs, RWA_CHAT_GENDERLESS );
		break;
	}
	// the client name is not in the entity yet at setup time; use the userinfo
	trap_GetUserinfo( bs->client, userinfo, sizeof( userinfo ) );
	Q_strncpyz( netname, Info_ValueForKey( userinfo, "name" ), sizeof( netname ) );
	Q_CleanStr( netname );
	trap_BotSetChatName( cs, netname, bs->client );
	bs->chatLoaded = qtrue;
	G_Printf( "RWA bot chat: %s using botfiles/%s (%s)\n", netname, file, name );
}

void RWA_ChatShutdown( rwaBot_t *bs ) {
	if ( bs->cs ) {
		trap_BotFreeChatState( bs->cs );
	}
	bs->cs = 0;
	bs->chatLoaded = qfalse;
}

static const char *RWA_ChatWeaponName( int mod ) {
	switch ( mod ) {
	case MOD_SHOTGUN: return "Shotgun";
	case MOD_GAUNTLET: return "Gauntlet";
	case MOD_MACHINEGUN: return "Machinegun";
	case MOD_GRENADE:
	case MOD_GRENADE_SPLASH: return "Grenade Launcher";
	case MOD_ROCKET:
	case MOD_ROCKET_SPLASH: return "Rocket Launcher";
	case MOD_PLASMA:
	case MOD_PLASMA_SPLASH: return "Plasma Gun";
	case MOD_RAILGUN: return "Railgun";
	case MOD_LIGHTNING: return "Lightning Gun";
	case MOD_BFG:
	case MOD_BFG_SPLASH: return "BFG10K";
#ifdef MISSIONPACK
	case MOD_NAIL: return "Nailgun";
	case MOD_CHAINGUN: return "Chaingun";
	case MOD_PROXIMITY_MINE: return "Proximity Launcher";
	case MOD_KAMIKAZE: return "Kamikaze";
	case MOD_JUICED: return "Prox mine";
#endif
	case MOD_GRAPPLE: return "Grappling Hook";
	default: return "weapon";
	}
}

// a random connected player other than the bot (-1 if alone)
static int RWA_ChatRandomPlayer( rwaBot_t *bs ) {
	int		i, n, pick;
	int		list[MAX_CLIENTS];

	n = 0;
	for ( i = 0; i < level.maxclients && i < MAX_CLIENTS; i++ ) {
		if ( i == bs->client || !g_entities[i].inuse || !g_entities[i].client ) {
			continue;
		}
		if ( g_entities[i].client->pers.connected != CON_CONNECTED
			|| g_entities[i].client->sess.sessionTeam == TEAM_SPECTATOR ) {
			continue;
		}
		list[n++] = i;
	}
	if ( !n ) {
		return -1;
	}
	pick = (int)( RWA_Rand() * n );
	if ( pick >= n ) {
		pick = n - 1;
	}
	return list[pick];
}

static void RWA_ChatLevelTitle( char *buf, int size ) {
	char	info[MAX_INFO_STRING];

	trap_GetServerinfo( info, sizeof( info ) );
	Q_strncpyz( buf, Info_ValueForKey( info, "mapname" ), size );
	if ( !buf[0] ) {
		Q_strncpyz( buf, g_mapname.string, size );
	}
}

// players in first and last place
static void RWA_ChatRankNames( char *first, char *last, int size ) {
	int		i, best, worst, bestScore, worstScore, score;

	best = worst = -1;
	bestScore = -0x7fffffff;
	worstScore = 0x7fffffff;
	for ( i = 0; i < level.maxclients && i < MAX_CLIENTS; i++ ) {
		if ( !g_entities[i].inuse || !g_entities[i].client ) {
			continue;
		}
		if ( g_entities[i].client->pers.connected != CON_CONNECTED
			|| g_entities[i].client->sess.sessionTeam == TEAM_SPECTATOR ) {
			continue;
		}
		score = g_entities[i].client->ps.persistant[PERS_SCORE];
		if ( score > bestScore ) {
			bestScore = score;
			best = i;
		}
		if ( score <= worstScore ) {
			worstScore = score;
			worst = i;
		}
	}
	RWA_Name( best, first, size );
	RWA_Name( worst, last, size );
}

// true when the bot is last in the rankings (alone counts as not last)
static qboolean RWA_ChatIsLast( rwaBot_t *bs ) {
	gclient_t	*cl;
	int			i, players, score;

	cl = g_entities[bs->client].client;
	if ( RWA_IsTeamGame() ) {
		if ( cl->sess.sessionTeam != TEAM_RED && cl->sess.sessionTeam != TEAM_BLUE ) {
			return qfalse;
		}
		return level.teamScores[cl->sess.sessionTeam] < level.teamScores[( cl->sess.sessionTeam == TEAM_RED ? TEAM_BLUE : TEAM_RED )];
	}
	players = 0;
	score = cl->ps.persistant[PERS_SCORE];
	for ( i = 0; i < level.maxclients && i < MAX_CLIENTS; i++ ) {
		if ( i == bs->client || !g_entities[i].inuse || !g_entities[i].client ) {
			continue;
		}
		if ( g_entities[i].client->pers.connected != CON_CONNECTED
			|| g_entities[i].client->sess.sessionTeam == TEAM_SPECTATOR ) {
			continue;
		}
		players++;
		if ( g_entities[i].client->ps.persistant[PERS_SCORE] < score ) {
			return qfalse;
		}
	}
	return players > 0;
}

/*
RWA_ChatFromFile: ask BotLib for a line of the given _t.c type.
The variables follow the comments in the chat files.
Returns qfalse when the bot has no chat file or the type has no lines.
*/
static qboolean RWA_ChatFromFile( rwaBot_t *bs, const char *type, int other, int mod, char *out, int size ) {
	char	v0[MAX_NETNAME], v1[MAX_NETNAME], v2[MAX_NETNAME], v3[MAX_NETNAME];
	char	v4[MAX_QPATH], v5[MAX_NETNAME], me[MAX_NETNAME];
	char	msg[MAX_SAY_TEXT * 2];
	int		rnd, i;

	if ( !bs->chatLoaded || !bs->cs ) {
		return qfalse;
	}
	if ( trap_BotNumInitialChats( bs->cs, (char *)type ) <= 0 ) {
		return qfalse;
	}
	RWA_Name( bs->client, me, sizeof( me ) );
	rnd = RWA_ChatRandomPlayer( bs );
	RWA_Name( other >= 0 ? other : rnd, v0, sizeof( v0 ) );
	Q_strncpyz( v1, RWA_ChatWeaponName( mod ), sizeof( v1 ) );
	v2[0] = v3[0] = '\0';
	RWA_ChatLevelTitle( v4, sizeof( v4 ) );
	v5[0] = '\0';

	if ( !Q_stricmp( type, "game_enter" ) || !Q_stricmp( type, "game_exit" ) || !Q_stricmp( type, "level_start" ) ) {
		Q_strncpyz( v0, me, sizeof( v0 ) );
		RWA_Name( rnd, v1, sizeof( v1 ) );
	} else if ( !Q_stricmpn( type, "level_end", 9 ) ) {
		Q_strncpyz( v0, me, sizeof( v0 ) );
		RWA_Name( rnd, v1, sizeof( v1 ) );
		RWA_ChatRankNames( v2, v3, sizeof( v2 ) );
	} else if ( !Q_stricmpn( type, "random_", 7 ) ) {
		RWA_Name( rnd, v0, sizeof( v0 ) );
		RWA_Name( bs->lastKilled, v1, sizeof( v1 ) );
		Q_strncpyz( v5, RWA_ChatWeaponName( MOD_SHOTGUN + (int)( RWA_Rand() * 8 ) ), sizeof( v5 ) );
	} else if ( !Q_stricmpn( type, "death_", 6 ) && other < 0 ) {
		// environmental deaths: 0 = random opponent
		RWA_Name( rnd, v0, sizeof( v0 ) );
	}

	trap_BotInitialChat( bs->cs, (char *)type, 0, v0, v1, v2, v3, v4, v5, NULL, NULL );
	msg[0] = '\0';
	trap_BotGetChatMessage( bs->cs, msg, sizeof( msg ) );
	// drop characters that would break the say command or the chat line
	for ( i = 0; msg[i]; i++ ) {
		if ( msg[i] == '"' ) {
			msg[i] = '\'';
		} else if ( (unsigned char)msg[i] < ' ' ) {
			msg[i] = ' ';
		}
	}
	if ( !msg[0] ) {
		return qfalse;
	}
	Q_strncpyz( out, msg, size );
	return qtrue;
}

// pick the _t.c chat type(s) for an RWA chat event and fetch a line
static qboolean RWA_ChatFileLine( rwaBot_t *bs, int event, int other, char *out, int size ) {
	const char	*type, *alt;
	int			mod;

	if ( !bs->chatLoaded ) {
		return qfalse;
	}
	mod = bs->chatMod;
	type = alt = NULL;
	switch ( event ) {
	case RWA_CHAT_ENTER:
		type = "game_enter";
		break;
	case RWA_CHAT_START:
		type = "level_start";
		break;
	case RWA_CHAT_KILL:
		bs->lastKilled = other;
		if ( mod == MOD_GAUNTLET ) {
			type = "kill_gauntlet";
		} else if ( mod == MOD_RAILGUN ) {
			type = "kill_rail";
		} else if ( mod == MOD_TELEFRAG ) {
			type = "kill_telefrag";
		} else if ( RWA_Rand() < 0.2f ) {
			type = "kill_praise";
		} else {
			type = "kill_insult";
		}
		alt = "kill_insult";
		break;
	case RWA_CHAT_DEATH:
		if ( mod == MOD_GAUNTLET ) {
			type = "death_gauntlet";
		} else if ( mod == MOD_RAILGUN ) {
			type = "death_rail";
		} else if ( mod == MOD_BFG || mod == MOD_BFG_SPLASH ) {
			type = "death_bfg";
		} else if ( mod == MOD_TELEFRAG ) {
			type = "death_telefrag";
		} else if ( RWA_Rand() < 0.3f ) {
			type = "death_praise";
		} else {
			type = "death_insult";
		}
		alt = "death_insult";
		break;
	case RWA_CHAT_PRAISE:
		type = "death_praise";
		alt = "death_insult";
		break;
	case RWA_CHAT_SUICIDE:
		if ( mod == MOD_LAVA ) {
			type = "death_lava";
		} else if ( mod == MOD_SLIME ) {
			type = "death_slime";
		} else if ( mod == MOD_WATER ) {
			type = "death_drown";
		} else if ( mod == MOD_FALLING ) {
			type = "death_cratered";
		} else {
			type = "death_suicide";
		}
		alt = "death_suicide";
		break;
	case RWA_CHAT_ENEMY_SUICIDE:
		type = "enemy_suicide";
		break;
	case RWA_CHAT_HIT_TALKING:
		type = "hit_talking";
		break;
	case RWA_CHAT_WIN:
		type = "level_end_victory";
		break;
	case RWA_CHAT_LOSE:
		type = RWA_ChatIsLast( bs ) ? "level_end_lose" : "level_end";
		alt = "level_end_lose";
		break;
	case RWA_CHAT_RANDOM:
		type = ( RWA_Rand() < 0.5f ) ? "random_insult" : "random_misc";
		alt = "random_misc";
		break;
	default:
		return qfalse;
	}
	if ( type && RWA_ChatFromFile( bs, type, other, mod, out, size ) ) {
		return qtrue;
	}
	if ( alt && type && Q_stricmp( alt, type ) && RWA_ChatFromFile( bs, alt, other, mod, out, size ) ) {
		return qtrue;
	}
	return qfalse;
}

// queue a line to be said after the typing delay
static void RWA_ChatQueue( rwaBot_t *bs, const char *line ) {
	int		typing;

	Q_strncpyz( bs->chatText, line, sizeof( bs->chatText ) );
	// a human needs a moment to type (unless bot_fastchat)
	typing = bot_fastchat.integer ? 200 : 400 + (int)strlen( bs->chatText ) * 50;
	bs->chatAt = level.time + typing;
	bs->chatTeam = qfalse;
	bs->lastChat = level.time;
	rwaLevel.lastGlobalChat = level.time;
}

void RWA_ChatEvent( rwaBot_t *bs, int event, int other ) {
	const char	**lines;
	const char	*line;
	char		name[MAX_NETNAME];
	char		fileLine[RWA_MAX_CHATLEN];
	float		chance;
	int			n;

	if ( bot_nochat.integer || event < 0 || event >= RWA_CHAT_NUM ) {
		return;
	}
	if ( g_gametype.integer == GT_SINGLE_PLAYER && event != RWA_CHAT_WIN && event != RWA_CHAT_START ) {
		return;	// keep single player quiet
	}
	if ( bs->chatAt && event != RWA_CHAT_HIT_TALKING ) {
		return;
	}
	if ( event != RWA_CHAT_WIN && event != RWA_CHAT_LOSE && event != RWA_CHAT_ENTER && event != RWA_CHAT_HIT_TALKING ) {
		if ( level.time - bs->lastChat < RWA_CHAT_COOLDOWN || level.time - rwaLevel.lastGlobalChat < RWA_CHAT_GLOBAL_GAP ) {
			return;
		}
	}
	chance = rwaChatChance[event] * ( 0.5f + bs->chatty );
	if ( bot_fastchat.integer ) {
		chance *= 1.5f;
	}
	if ( RWA_Rand() > chance ) {
		return;
	}
	// end of match: losers say the losing lines
	if ( event == RWA_CHAT_WIN && level.intermissiontime ) {
		gclient_t *cl = g_entities[bs->client].client;
		if ( RWA_IsTeamGame() ) {
			if ( level.teamScores[cl->sess.sessionTeam] < level.teamScores[( cl->sess.sessionTeam == TEAM_RED ? TEAM_BLUE : TEAM_RED )] ) {
				event = RWA_CHAT_LOSE;
			}
		} else if ( cl->ps.persistant[PERS_RANK] != 0 ) {
			event = RWA_CHAT_LOSE;
		}
	}
	bs->chatKeep = qfalse;
	if ( RWA_ChatFileLine( bs, event, other, fileLine, sizeof( fileLine ) ) ) {
		if ( event == RWA_CHAT_HIT_TALKING ) {
			bs->chatKeep = qtrue;	// the complaint is about being shot while talking
		}
		RWA_ChatQueue( bs, fileLine );
		return;
	}
	// no chat file (or no line of that type): built-in RWA lines
	if ( event >= (int)( sizeof( rwaChatLines ) / sizeof( rwaChatLines[0] ) ) ) {
		return;
	}
	lines = rwaChatLines[event];
	n = RWA_CountLines( lines );
	if ( n <= 0 ) {
		return;
	}
	line = lines[rand() % n];
	RWA_Name( other, name, sizeof( name ) );
	if ( strstr( line, "%s" ) ) {
		Com_sprintf( fileLine, sizeof( fileLine ), line, name );
	} else {
		Q_strncpyz( fileLine, line, sizeof( fileLine ) );
	}
	RWA_ChatQueue( bs, fileLine );
}

void RWA_ChatThink( rwaBot_t *bs ) {
	if ( !bs->chatAt ) {
		return;
	}
	if ( bot_nochat.integer ) {
		bs->chatAt = 0;
		return;
	}
	// nobody types in the middle of a fight (hit_talking lines are kept)
	if ( bs->enemyVisible && !bs->chatKeep && !level.intermissiontime && bs->skill >= 2 ) {
		bs->chatAt = 0;
		return;
	}
	if ( level.time < bs->chatAt ) {
		return;
	}
	bs->chatAt = 0;
	bs->chatKeep = qfalse;
	RWA_Say( bs, bs->chatText, bs->chatTeam );
}

// the bot was hurt while it was composing a line: complain about it (hit_talking)
void RWA_ChatHitTalking( rwaBot_t *bs, int attacker, int mod ) {
	if ( !bs->chatAt || !bs->chatLoaded || bot_nochat.integer || bs->chatKeep ) {
		return;
	}
	bs->chatMod = mod;
	bs->chatAt = 0;
	RWA_ChatEvent( bs, RWA_CHAT_HIT_TALKING, attacker );
}

// now and then a bot says something unprompted (random_insult / random_misc)
void RWA_ChatRandom( rwaBot_t *bs ) {
	float	chance;

	if ( !bs->chatLoaded || bot_nochat.integer || bs->chatAt || level.intermissiontime ) {
		return;
	}
	if ( g_gametype.integer == GT_SINGLE_PLAYER ) {
		return;
	}
	if ( level.time - bs->lastRandomChat < RWA_CHAT_RANDOM_GAP ) {
		return;
	}
	bs->lastRandomChat = level.time;
	if ( level.time - bs->lastChat < RWA_CHAT_COOLDOWN || level.time - rwaLevel.lastGlobalChat < RWA_CHAT_GLOBAL_GAP ) {
		return;
	}
	chance = rwaChatChance[RWA_CHAT_RANDOM] * ( 0.5f + bs->chatty );
	if ( bot_fastchat.integer ) {
		chance *= 1.5f;
	}
	if ( RWA_Rand() > chance ) {
		return;
	}
	bs->chatMod = MOD_UNKNOWN;
	RWA_ChatEvent( bs, RWA_CHAT_RANDOM, -1 );
}

// someone said something: very rarely answer a greeting or a gg
void RWA_ChatMessage( rwaBot_t *bs, int sender, const char *text, qboolean team ) {
	char	msg[MAX_SAY_TEXT];

	if ( bot_nochat.integer || bs->chatAt || team ) {
		return;
	}
	if ( sender < 0 || sender >= MAX_CLIENTS || ( g_entities[sender].r.svFlags & SVF_BOT ) ) {
		return;	// bots never chat with each other (no bot chains)
	}
	if ( level.time - bs->lastChat < RWA_CHAT_COOLDOWN || RWA_Rand() > 0.25f * ( 0.5f + bs->chatty ) ) {
		return;
	}
	Q_strncpyz( msg, text, sizeof( msg ) );
	Q_strlwr( msg );
	if ( strstr( msg, "gg" ) ) {
		Q_strncpyz( bs->chatText, "gg", sizeof( bs->chatText ) );
	} else if ( !Q_stricmpn( msg, "hi", 2 ) || !Q_stricmpn( msg, "hello", 5 ) || !Q_stricmpn( msg, "hey", 3 ) ) {
		Q_strncpyz( bs->chatText, "hey", sizeof( bs->chatText ) );
	} else if ( strstr( msg, "gl" ) ) {
		Q_strncpyz( bs->chatText, "you too", sizeof( bs->chatText ) );
	} else {
		return;
	}
	bs->chatAt = level.time + ( bot_fastchat.integer ? 200 : 900 + (int)( RWA_Rand() * 1200 ) );
	bs->chatTeam = qfalse;
	bs->lastChat = level.time;
}
