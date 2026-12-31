/* EA DirtySDK cryptarc4.h, reconciled to the release BFME 1 shipped.
 *
 * Names are EA's, from the public DirtySDKEAWebKit 7.5.3 copy at
 * achellies/DuiBrowser commit 03db25634fe8696ee060e1c01bff8fa0911fcba8
 * (local/core/include/cryptarc4.h). Signatures and layouts are retail's where retail
 * differs from 7.5.3; each difference is noted at the declaration.
 * BFME 1 evidence: targets/game/reverse/identity_evidence/0080f200-dirtysdk-cryptarc4-md5.md.
 */
#ifndef _cryptarc4_h
#define _cryptarc4_h

#ifdef __cplusplus
extern "C" {
#endif

typedef struct CryptArc4T CryptArc4T;

/* Retail layout: 7.5.3 puts state first. */
struct CryptArc4T
{
    unsigned char walk;         /* +0x00 */
    unsigned char swap;         /* +0x01 */
    unsigned char state[256];   /* +0x02 */
};

void CryptArc4Init(CryptArc4T *pState, const unsigned char *pKeyBuf, int iKeyLen, int iIter);   /* 0x0080F200 */
void CryptArc4Apply(CryptArc4T *pState, unsigned char *pBuffer, int iLength);                  /* 0x0080F300 */
/* Retail has no CryptArc4Advance. */

#ifdef __cplusplus
}
#endif

#endif
