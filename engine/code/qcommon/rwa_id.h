// RWA: Ed25519 signed player identity (rwakey -> keypair -> player ID)
#ifndef RWA_ID_H
#define RWA_ID_H

#include "q_shared.h"

#define RWA_KEY_FILE            "rwakey"
#define RWA_KEY_BACKUP_FILE     "rwakey.bak"
#define RWA_KEY_SIZE            2048

#define RWA_ID_PUBKEY_BYTES     32
#define RWA_ID_PUBKEY_HEX_LEN   64
#define RWA_ID_PUBKEY_HEX_SIZE  65

#define RWA_ID_SIG_BYTES        64
#define RWA_ID_SIG_HEX_LEN      128
#define RWA_ID_SIG_HEX_SIZE     129

#define RWA_ID_NONCE_BYTES      16
#define RWA_ID_NONCE_HEX_LEN    32
#define RWA_ID_NONCE_HEX_SIZE   33

#define RWA_ID_BYTES            16
#define RWA_ID_HEX_LEN          32
#define RWA_ID_HEX_SIZE         33

void RWA_BytesToHex( const byte *in, int inLen, char *out, qboolean upper );
qboolean RWA_HexToBytes( const char *hex, byte *out, int outLen );

void RWA_ComputePlayerID( const byte pubkey[RWA_ID_PUBKEY_BYTES], char outHex[RWA_ID_HEX_SIZE] );

qboolean RWA_GenerateNonceHex( char outNonceHex[RWA_ID_NONCE_HEX_SIZE] );

qboolean RWA_PubKeysEqual( const byte a[RWA_ID_PUBKEY_BYTES], const byte b[RWA_ID_PUBKEY_BYTES] );

qboolean RWA_VerifyNonceSignature( const char *nonceHex,
	const char *pubkeyHex,
	const char *sigHex,
	byte outPubkey[RWA_ID_PUBKEY_BYTES],
	char outIdHex[RWA_ID_HEX_SIZE] );

#ifndef DEDICATED
qboolean RWA_ClientID_Init( void );
void RWA_ClientID_Shutdown( void );
qboolean RWA_ClientID_GetID( char outHex[RWA_ID_HEX_SIZE] );
qboolean RWA_ClientID_SignNonce( const char *nonceHex,
	char outPubkeyHex[RWA_ID_PUBKEY_HEX_SIZE],
	char outSigHex[RWA_ID_SIG_HEX_SIZE] );
void RWA_MyID_f( void );
#endif

#endif // RWA_ID_H
