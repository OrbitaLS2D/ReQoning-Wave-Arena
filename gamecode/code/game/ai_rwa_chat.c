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
// RWA: bot chat: short, rare, non-spammy lines for match events (respects bot_nochat / bot_fastchat)
// RWA: clean-room RWA bot AI, written from first principles for RWA (GPL v2).

#include "g_local.h"
#include "ai_rwa.h"

#define RWA_CHAT_COOLDOWN		25000	// one bot: at most one line per 25 s
#define RWA_CHAT_GLOBAL_GAP		6000	// all bots: a line per 6 s at most

// RWA: original RWA lines (Pew Pew Productions). %s is the other player.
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

// RWA: base chance per event (scaled by the bot's chattiness)
static const float rwaChatChance[RWA_CHAT_NUM] = {
	0.35f, 0.25f, 0.10f, 0.10f, 0.15f, 0.30f, 0.6f, 0.6f
};

static int RWA_CountLines( const char **lines ) {
	int		n;

	n = 0;
	while ( lines[n] ) {
		n++;
	}
	return n;
}

void RWA_ChatEvent( rwaBot_t *bs, int event, int other ) {
	const char	**lines;
	const char	*line;
	char		name[MAX_NETNAME];
	float		chance;
	int			n, typing;

	if ( bot_nochat.integer || event < 0 || event >= RWA_CHAT_NUM ) {
		return;
	}
	if ( g_gametype.integer == GT_SINGLE_PLAYER && event != RWA_CHAT_WIN && event != RWA_CHAT_START ) {
		return;	// RWA: keep single player quiet
	}
	if ( bs->chatAt ) {
		return;
	}
	if ( event != RWA_CHAT_WIN && event != RWA_CHAT_LOSE && event != RWA_CHAT_ENTER ) {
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
	// RWA: end of match: losers say the losing lines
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
	lines = rwaChatLines[event];
	n = RWA_CountLines( lines );
	if ( n <= 0 ) {
		return;
	}
	line = lines[rand() % n];
	RWA_Name( other, name, sizeof( name ) );
	if ( strstr( line, "%s" ) ) {
		Com_sprintf( bs->chatText, sizeof( bs->chatText ), line, name );
	} else {
		Q_strncpyz( bs->chatText, line, sizeof( bs->chatText ) );
	}
	// RWA: a human needs a moment to type (unless bot_fastchat)
	typing = bot_fastchat.integer ? 200 : 400 + (int)strlen( bs->chatText ) * 50;
	bs->chatAt = level.time + typing;
	bs->chatTeam = qfalse;
	bs->lastChat = level.time;
	rwaLevel.lastGlobalChat = level.time;
}

void RWA_ChatThink( rwaBot_t *bs ) {
	if ( !bs->chatAt ) {
		return;
	}
	if ( bot_nochat.integer ) {
		bs->chatAt = 0;
		return;
	}
	// RWA: nobody types in the middle of a fight
	if ( bs->enemyVisible && !level.intermissiontime && bs->skill >= 2 ) {
		bs->chatAt = 0;
		return;
	}
	if ( level.time < bs->chatAt ) {
		return;
	}
	bs->chatAt = 0;
	RWA_Say( bs, bs->chatText, bs->chatTeam );
}

// RWA: someone said something: very rarely answer a greeting or a gg
void RWA_ChatMessage( rwaBot_t *bs, int sender, const char *text, qboolean team ) {
	char	msg[MAX_SAY_TEXT];

	if ( bot_nochat.integer || bs->chatAt || team ) {
		return;
	}
	if ( sender < 0 || sender >= MAX_CLIENTS || ( g_entities[sender].r.svFlags & SVF_BOT ) ) {
		return;	// RWA: bots never chat with each other (no bot chains)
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
