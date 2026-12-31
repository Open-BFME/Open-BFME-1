/* EA DirtySDK cryptmd5.h, reconciled to the release BFME 1 shipped.
 *
 * Names are EA's, from the public DirtySDKEAWebKit 7.5.3 copy at
 * achellies/DuiBrowser commit 03db25634fe8696ee060e1c01bff8fa0911fcba8
 * (local/core/include/cryptmd5.h). Signatures and layouts are retail's where retail
 * differs from 7.5.3; each difference is noted at the declaration.
 * BFME 1 evidence: targets/game/reverse/identity_evidence/0080f200-dirtysdk-cryptarc4-md5.md.
 */
#ifndef _cryptmd5_h
#define _cryptmd5_h

#ifdef __cplusplus
extern "C" {
#endif

#define MD5_BINARY_OUT 16       /* length of binary output */
#define MD5_STRING_OUT 33       /* length of string output */

typedef struct CryptMD5T CryptMD5T;

/* Retail layout: 7.5.3 orders these strData[64+8], uCount, uRegs. */
struct CryptMD5T
{
    unsigned int uCount;            /* +0x00 total length in bytes */
    unsigned int uRegs[4];          /* +0x04 */
    unsigned char strData[64];      /* +0x14 */
};

void CryptMD5Init(CryptMD5T *pContext);                                             /* 0x00810020 */
void CryptMD5Update(CryptMD5T *pContext, const unsigned char *pBuffer, int iLength); /* 0x00810060; 7.5.3 takes const void * */
void CryptMD5Final(CryptMD5T *pContext, char *pBuffer, int iLength);                /* 0x00810FF0; 7.5.3 takes void * */

#ifdef __cplusplus
}
#endif

#endif
