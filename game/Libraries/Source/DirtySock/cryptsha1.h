/* EA DirtySDK cryptsha1.h, reconciled to the release BFME 1 shipped.
 *
 * Names are EA's, from the public DirtySDKEAWebKit 7.5.3 copy at
 * achellies/DuiBrowser commit 03db25634fe8696ee060e1c01bff8fa0911fcba8
 * (local/core/include/cryptsha1.h). Signatures and layouts are retail's where retail
 * differs from 7.5.3; each difference is noted at the declaration.
 * BFME 1 evidence: targets/game/reverse/identity_evidence/0080f5a0-dirtysdk-crypt.md.
 */
#ifndef _cryptsha1_h
#define _cryptsha1_h

#ifdef __cplusplus
extern "C" {
#endif

#define CRYPTSHA1_HASHSIZE (160/8)

typedef struct CryptSha1T CryptSha1T;

/* 92 bytes; offsets witnessed in the retail bodies. */
struct CryptSha1T
{
    unsigned int uCount;            /* +0x00 total length in bytes */
    unsigned int uPartialCount;     /* +0x04 bytes in the partial block */
    unsigned int H[5];              /* +0x08 */
    unsigned char strData[16*4];    /* +0x1C */
};

void CryptSha1Init(CryptSha1T *pSha1);                                               /* 0x00811180 */
void CryptSha1Update(CryptSha1T *pSha1, const unsigned char *pInput, unsigned int uInputLen); /* 0x008111D0 */
void CryptSha1Final(CryptSha1T *pSha1, void *pBuffer, unsigned int uLength);          /* 0x008116B0 */

#ifdef __cplusplus
}
#endif

#endif
