/* EA DirtySDK cryptrsa.h, reconciled to the release BFME 1 shipped.
 *
 * Names are EA's, from the public DirtySDKEAWebKit 7.5.3 copy at
 * achellies/DuiBrowser commit 03db25634fe8696ee060e1c01bff8fa0911fcba8
 * (local/core/include/cryptrsa.h). Signatures and layouts are retail's where retail
 * differs from 7.5.3; each difference is noted at the declaration.
 * BFME 1 evidence: targets/game/reverse/identity_evidence/0080f5a0-dirtysdk-crypt.md.
 */
#ifndef _cryptrsa_h
#define _cryptrsa_h

#ifdef __cplusplus
extern "C" {
#endif

typedef struct CryptRSAT CryptRSAT;

/* Retail layout: 7.5.3 puts both sizes first. The key array bounds are only
 * what the witnessed offsets and the 0x518-byte caller frame leave room for. */
struct CryptRSAT
{
    unsigned char EncryptBlock[1024];   /* +0x000 */
    int iKeyModSize;                    /* +0x400 */
    unsigned char KeyModData[0x84];     /* +0x404 */
    int iKeyExpSize;                    /* +0x488 */
    unsigned char KeyExpData[0x8C];     /* +0x48C */
};

void CryptRSAInit(CryptRSAT *pState, const unsigned char *pModulus, int iModSize, const unsigned char *pExponent, int iExpSize); /* 0x0080F3D0 */
void CryptRSAInitMaster(CryptRSAT *pState, const unsigned char *pMaster, int iMasterLen);       /* 0x0080F430 */
void CryptRSAInitSignature(CryptRSAT *pState, const unsigned char *pSig, int iSigLen);          /* 0x0080F530 */
void CryptRSAEncrypt(CryptRSAT *pState);                                                        /* 0x0080F550 */

#ifdef __cplusplus
}
#endif

#endif
