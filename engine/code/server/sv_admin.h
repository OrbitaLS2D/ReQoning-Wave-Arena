// RWA: server-side admin backend (owner, permissions, bans/kicks, aliases)
#ifndef SV_ADMIN_H
#define SV_ADMIN_H

#include "../qcommon/q_shared.h"
#include "../qcommon/qcommon.h"

// Shared constants with gamecode (keep in sync with g_admin.h)
#define RWA_PERM_NONE           0
#define RWA_PERM_PROTECTED      1
#define RWA_PERM_MOD            2
#define RWA_PERM_ADMIN          3
#define RWA_PERM_SENIOR         4
#define RWA_PERM_SUPER          5
#define RWA_PERM_OWNER          6

// Syscall ops for G_RWA_ADMIN
typedef enum {
	RWA_ADMIN_GET_CLIENT_LEVEL = 1,
	RWA_ADMIN_GET_CLIENT_ID,
	RWA_ADMIN_GET_ID_LEVEL,
	RWA_ADMIN_SET_PERM,
	RWA_ADMIN_IS_BOT,
	RWA_ADMIN_CHECK_BAN,
	RWA_ADMIN_ADD_BAN,
	RWA_ADMIN_UNBAN,
	RWA_ADMIN_BANLIST,
	RWA_ADMIN_GET_ALIASES,
	RWA_ADMIN_MOVE_ID,
	RWA_ADMIN_EXEC_RCON,
	RWA_ADMIN_DROP_CLIENT,
	RWA_ADMIN_LIST_MAPS
} rwaAdminOp_t;

extern cvar_t *sv_reqserverowner;

void SV_Admin_Init( void );
void SV_Admin_OnMapChange( void );
void SV_Admin_ImportLegacyBans( void );

qboolean SV_Admin_IsClientOwner( int clientNum );
qboolean SV_Admin_IsIdOwner( const char *id );
int SV_Admin_GetClientLevel( int clientNum );
int SV_Admin_GetIdLevel( const char *id );

// Connection ban/kick check; returns qtrue if blocked and writes formatted message to outReason
qboolean SV_Admin_CheckConnectBan( const char *verifiedId, const netadr_t *from, char *outReason, int outSize );

// Record alias for a verified human client (bots ignored)
void SV_Admin_RecordAlias( const char *verifiedId, const char *name );

// Format remaining duration in words ("29 minutes", "1 year 2 months 5 days 4 hours", "until this map ends", "permanent")
void SV_Admin_FormatRemaining( int64_t expires, char *out, int outSize );
void SV_Admin_FormatBanMessage( qboolean isKick, const char *reason, int64_t expires, char *out, int outSize );

// Engine server console commands
void SV_Admin_Cp_f( void );
void SV_Admin_Ban_f( void );
void SV_Admin_Unban_f( void );
void SV_Admin_Banlist_f( void );

// Game VM syscall entry point
int SV_Admin_Syscall( int op, int a1, int a2, const char *s1, const char *s2, char *out, int outSize );

#endif // SV_ADMIN_H
