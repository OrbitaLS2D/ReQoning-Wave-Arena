// RWA: gamecode ! admin commands and permission helpers
#ifndef G_ADMIN_H
#define G_ADMIN_H

// Must match engine/code/server/sv_admin.h
#define RWA_PERM_NONE           0
#define RWA_PERM_PROTECTED      1
#define RWA_PERM_MOD            2
#define RWA_PERM_ADMIN          3
#define RWA_PERM_SENIOR         4
#define RWA_PERM_SUPER          5
#define RWA_PERM_OWNER          6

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

int G_Admin_ClientLevel( int clientNum );
qboolean G_Admin_IsOwner( int clientNum );
qboolean G_Admin_IsBot( int clientNum );
qboolean G_Admin_CanActOn( int issuerNum, int targetNum );
qboolean G_Admin_CanActOnId( int issuerNum, const char *targetId );
qboolean G_Admin_TryCommand( gentity_t *ent, const char *text );
qboolean G_Admin_TryConsoleCommand( gentity_t *ent, const char *cmd0 );
qboolean G_Admin_CheckVoteKick( int callerNum, const char *voteType, const char *targetArg );

#endif // G_ADMIN_H
