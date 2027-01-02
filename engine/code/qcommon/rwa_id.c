// RWA: Ed25519 signed player identity (rwakey -> keypair -> player ID)
#include "q_shared.h"
#include "qcommon.h"
#include "rwa_id.h"
#include "monocypher.h"
#include "monocypher-ed25519.h"

#define RWA_KEY_DOMAIN      "RWA-KEY-V1"
#define RWA_ID_DOMAIN       "RWA-ID-V1"
#define RWA_AUTH_DOMAIN     "RWA-AUTH-V1:"
#define RWA_AUTH_DOMAIN_LEN 12

void RWA_BytesToHex( const byte *in, int inLen, char *out, qboolean upper ) {
	static const char hexUpper[] = "0123456789ABCDEF";
	static const char hexLower[] = "0123456789abcdef";
	const char *tbl = upper ? hexUpper : hexLower;
	int i;

	for ( i = 0; i < inLen; i++ ) {
		out[i * 2]     = tbl[( in[i] >> 4 ) & 0x0F];
		out[i * 2 + 1] = tbl[in[i] & 0x0F];
	}
	out[inLen * 2] = '\0';
}

static int RWA_HexVal( char c ) {
	if ( c >= '0' && c <= '9' ) return c - '0';
	if ( c >= 'a' && c <= 'f' ) return 10 + ( c - 'a' );
	if ( c >= 'A' && c <= 'F' ) return 10 + ( c - 'A' );
	return -1;
}

qboolean RWA_HexToBytes( const char *hex, byte *out, int outLen ) {
	int i, hi, lo;

	if ( !hex || (int)strlen( hex ) != outLen * 2 ) {
		return qfalse;
	}

	for ( i = 0; i < outLen; i++ ) {
		hi = RWA_HexVal( hex[i * 2] );
		lo = RWA_HexVal( hex[i * 2 + 1] );
		if ( hi < 0 || lo < 0 ) {
			return qfalse;
		}
		out[i] = (byte)( ( hi << 4 ) | lo );
	}
	return qtrue;
}

void RWA_ComputePlayerID( const byte pubkey[RWA_ID_PUBKEY_BYTES], char outHex[RWA_ID_HEX_SIZE] ) {
	crypto_sha512_ctx ctx;
	uint8_t digest[64];

	crypto_sha512_init( &ctx );
	crypto_sha512_update( &ctx, (const uint8_t *)RWA_ID_DOMAIN, (size_t)strlen( RWA_ID_DOMAIN ) );
	crypto_sha512_update( &ctx, pubkey, RWA_ID_PUBKEY_BYTES );
	crypto_sha512_final( &ctx, digest );

	RWA_BytesToHex( digest, RWA_ID_BYTES, outHex, qtrue );
	crypto_wipe( digest, sizeof( digest ) );
}

qboolean RWA_GenerateNonceHex( char outNonceHex[RWA_ID_NONCE_HEX_SIZE] ) {
	byte nonce[RWA_ID_NONCE_BYTES];

	// RWA: require OS CSPRNG (never fall back to weak rand())
	if ( !Sys_RandomBytes( nonce, sizeof( nonce ) ) ) {
		outNonceHex[0] = '\0';
		return qfalse;
	}
	RWA_BytesToHex( nonce, sizeof( nonce ), outNonceHex, qfalse );
	crypto_wipe( nonce, sizeof( nonce ) );
	return qtrue;
}

qboolean RWA_PubKeysEqual( const byte a[RWA_ID_PUBKEY_BYTES], const byte b[RWA_ID_PUBKEY_BYTES] ) {
	// RWA: constant-time 32-byte comparison via Monocypher
	return ( crypto_verify32( a, b ) == 0 ) ? qtrue : qfalse;
}

static void RWA_BuildAuthMessage( const byte nonce[RWA_ID_NONCE_BYTES],
	byte outMsg[RWA_AUTH_DOMAIN_LEN + RWA_ID_NONCE_BYTES] ) {
	Com_Memcpy( outMsg, RWA_AUTH_DOMAIN, RWA_AUTH_DOMAIN_LEN );
	Com_Memcpy( outMsg + RWA_AUTH_DOMAIN_LEN, nonce, RWA_ID_NONCE_BYTES );
}

qboolean RWA_VerifyNonceSignature( const char *nonceHex,
	const char *pubkeyHex,
	const char *sigHex,
	byte outPubkey[RWA_ID_PUBKEY_BYTES],
	char outIdHex[RWA_ID_HEX_SIZE] ) {
	byte nonce[RWA_ID_NONCE_BYTES];
	byte pubkey[RWA_ID_PUBKEY_BYTES];
	byte sig[RWA_ID_SIG_BYTES];
	byte msg[RWA_AUTH_DOMAIN_LEN + RWA_ID_NONCE_BYTES];

	if ( !RWA_HexToBytes( nonceHex, nonce, sizeof( nonce ) ) ) {
		return qfalse;
	}
	if ( !RWA_HexToBytes( pubkeyHex, pubkey, sizeof( pubkey ) ) ) {
		return qfalse;
	}
	if ( !RWA_HexToBytes( sigHex, sig, sizeof( sig ) ) ) {
		return qfalse;
	}

	RWA_BuildAuthMessage( nonce, msg );
	if ( crypto_ed25519_check( sig, pubkey, msg, sizeof( msg ) ) != 0 ) {
		return qfalse;
	}

	if ( outPubkey ) {
		Com_Memcpy( outPubkey, pubkey, RWA_ID_PUBKEY_BYTES );
	}
	if ( outIdHex ) {
		RWA_ComputePlayerID( pubkey, outIdHex );
	}
	return qtrue;
}

#ifndef DEDICATED

static qboolean rwa_idLoaded = qfalse;
static uint8_t  rwa_secretKey[64];
static uint8_t  rwa_publicKey[RWA_ID_PUBKEY_BYTES];
static char     rwa_playerId[RWA_ID_HEX_SIZE];

static qboolean RWA_ReadKeyFile( const char *filename, byte outBuf[RWA_KEY_SIZE] ) {
	fileHandle_t f = FS_INVALID_HANDLE;
	int len;
	int got;

	len = FS_SV_FOpenFileRead( filename, &f );
	if ( f == FS_INVALID_HANDLE ) {
		return qfalse;
	}
	if ( len != RWA_KEY_SIZE ) {
		FS_FCloseFile( f );
		return qfalse;
	}
	got = FS_Read( outBuf, RWA_KEY_SIZE, f );
	FS_FCloseFile( f );
	return ( got == RWA_KEY_SIZE ) ? qtrue : qfalse;
}

static qboolean RWA_WriteKeyFile( const char *filename, const byte buf[RWA_KEY_SIZE] ) {
	fileHandle_t f;
	int wrote;

	f = FS_SV_FOpenFileWrite( filename );
	if ( f == FS_INVALID_HANDLE ) {
		Com_Printf( S_COLOR_YELLOW "WARNING: could not open %s for write\n", filename );
		return qfalse;
	}
	wrote = FS_Write( buf, RWA_KEY_SIZE, f );
	FS_FCloseFile( f );
	if ( wrote != RWA_KEY_SIZE ) {
		Com_Printf( S_COLOR_YELLOW "WARNING: short write to %s (%d/%d bytes)\n",
			filename, wrote, RWA_KEY_SIZE );
		return qfalse;
	}
	return qtrue;
}

static void RWA_DeriveFromRawKey( const byte rawKey[RWA_KEY_SIZE] ) {
	crypto_sha512_ctx ctx;
	uint8_t digest[64];
	uint8_t seed[32];

	crypto_sha512_init( &ctx );
	crypto_sha512_update( &ctx, (const uint8_t *)RWA_KEY_DOMAIN, (size_t)strlen( RWA_KEY_DOMAIN ) );
	crypto_sha512_update( &ctx, rawKey, RWA_KEY_SIZE );
	crypto_sha512_final( &ctx, digest );

	Com_Memcpy( seed, digest, sizeof( seed ) );
	crypto_ed25519_key_pair( rwa_secretKey, rwa_publicKey, seed );
	RWA_ComputePlayerID( rwa_publicKey, rwa_playerId );
	rwa_idLoaded = qtrue;

	crypto_wipe( digest, sizeof( digest ) );
	crypto_wipe( seed, sizeof( seed ) );
}

qboolean RWA_ClientID_Init( void ) {
	byte rawKey[RWA_KEY_SIZE];
	byte bakKey[RWA_KEY_SIZE];

	RWA_ClientID_Shutdown();

	if ( RWA_ReadKeyFile( RWA_KEY_FILE, rawKey ) ) {
		Com_Printf( "%s found.\n", RWA_KEY_FILE );
		// Keep rwakey.bak in sync as an automatic backup
		if ( !RWA_ReadKeyFile( RWA_KEY_BACKUP_FILE, bakKey ) ||
			memcmp( rawKey, bakKey, RWA_KEY_SIZE ) != 0 ) {
			RWA_WriteKeyFile( RWA_KEY_BACKUP_FILE, rawKey );
		}
		RWA_DeriveFromRawKey( rawKey );
		crypto_wipe( rawKey, sizeof( rawKey ) );
		crypto_wipe( bakKey, sizeof( bakKey ) );
		return qtrue;
	}

	// rwakey missing or invalid: try restoring from rwakey.bak
	if ( RWA_ReadKeyFile( RWA_KEY_BACKUP_FILE, rawKey ) ) {
		Com_Printf( S_COLOR_YELLOW "WARNING: %s was missing or invalid; restoring from %s.\n",
			RWA_KEY_FILE, RWA_KEY_BACKUP_FILE );
		RWA_WriteKeyFile( RWA_KEY_FILE, rawKey );
		RWA_DeriveFromRawKey( rawKey );
		crypto_wipe( rawKey, sizeof( rawKey ) );
		return qtrue;
	}

	// Neither rwakey nor rwakey.bak exists: warn clearly before creating a new ID
	Com_Printf( S_COLOR_YELLOW "WARNING: No valid %s or %s found. Generating a new player identity key.\n",
		RWA_KEY_FILE, RWA_KEY_BACKUP_FILE );
	Com_Printf( S_COLOR_YELLOW "WARNING: This creates a new player ID. Back up %s from your RWA home folder to keep your ID.\n",
		RWA_KEY_FILE );

	// RWA: require OS CSPRNG for identity key generation
	if ( !Sys_RandomBytes( rawKey, sizeof( rawKey ) ) ) {
		Com_Printf( S_COLOR_RED "ERROR: OS secure random source failed; could not generate %s.\n",
			RWA_KEY_FILE );
		crypto_wipe( rawKey, sizeof( rawKey ) );
		return qfalse;
	}
	if ( !RWA_WriteKeyFile( RWA_KEY_FILE, rawKey ) ) {
		crypto_wipe( rawKey, sizeof( rawKey ) );
		return qfalse;
	}
	RWA_WriteKeyFile( RWA_KEY_BACKUP_FILE, rawKey );
	RWA_DeriveFromRawKey( rawKey );
	crypto_wipe( rawKey, sizeof( rawKey ) );

	Com_Printf( "%s generated (backup saved to %s).\n", RWA_KEY_FILE, RWA_KEY_BACKUP_FILE );
	return qtrue;
}

void RWA_ClientID_Shutdown( void ) {
	crypto_wipe( rwa_secretKey, sizeof( rwa_secretKey ) );
	crypto_wipe( rwa_publicKey, sizeof( rwa_publicKey ) );
	crypto_wipe( rwa_playerId, sizeof( rwa_playerId ) );
	rwa_idLoaded = qfalse;
}

qboolean RWA_ClientID_GetID( char outHex[RWA_ID_HEX_SIZE] ) {
	if ( !rwa_idLoaded ) {
		outHex[0] = '\0';
		return qfalse;
	}
	Q_strncpyz( outHex, rwa_playerId, RWA_ID_HEX_SIZE );
	return qtrue;
}

qboolean RWA_ClientID_SignNonce( const char *nonceHex,
	char outPubkeyHex[RWA_ID_PUBKEY_HEX_SIZE],
	char outSigHex[RWA_ID_SIG_HEX_SIZE] ) {
	byte nonce[RWA_ID_NONCE_BYTES];
	byte msg[RWA_AUTH_DOMAIN_LEN + RWA_ID_NONCE_BYTES];
	uint8_t sig[RWA_ID_SIG_BYTES];

	if ( !rwa_idLoaded ) {
		return qfalse;
	}
	if ( !RWA_HexToBytes( nonceHex, nonce, sizeof( nonce ) ) ) {
		return qfalse;
	}

	RWA_BuildAuthMessage( nonce, msg );
	crypto_ed25519_sign( sig, rwa_secretKey, msg, sizeof( msg ) );

	RWA_BytesToHex( rwa_publicKey, RWA_ID_PUBKEY_BYTES, outPubkeyHex, qfalse );
	RWA_BytesToHex( sig, RWA_ID_SIG_BYTES, outSigHex, qfalse );

	crypto_wipe( sig, sizeof( sig ) );
	crypto_wipe( msg, sizeof( msg ) );
	return qtrue;
}

void RWA_MyID_f( void ) {
	if ( !rwa_idLoaded ) {
		Com_Printf( S_COLOR_RED "No player ID available (could not load or generate %s).\n", RWA_KEY_FILE );
		return;
	}
	Com_Printf( "Your player ID: %s\n", rwa_playerId );
}

#endif // !DEDICATED
