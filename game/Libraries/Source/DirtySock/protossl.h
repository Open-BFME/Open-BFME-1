/* EA DirtySDK protossl.h, reconciled to the release BFME 1 shipped.
 *
 * Names are EA's, from the public DirtySDKEAWebKit 7.5.3 copy at
 * achellies/DuiBrowser commit 03db25634fe8696ee060e1c01bff8fa0911fcba8
 * (local/core/include/protossl.h). Signatures and layouts are retail's where retail
 * differs from 7.5.3; each difference is noted at the declaration.
 * BFME 1 evidence: targets/game/reverse/identity_evidence/0080ad00-dirtysdk-protossl.md.
 */
#ifndef _protossl_h
#define _protossl_h

#ifdef __cplusplus
extern "C" {
#endif

/* Declarations only. The sources still address the state through their own
 * retail-derived views and do not include this header yet. */

struct sockaddr;
typedef struct ProtoSSLRefT ProtoSSLRefT;

ProtoSSLRefT *ProtoSSLCreate(void);                                                  /* 0x0080B000 */
void ProtoSSLReset(ProtoSSLRefT *pState);                                            /* 0x0080B050 */
void ProtoSSLDestroy(ProtoSSLRefT *pState);                                          /* 0x0080B070 */
ProtoSSLRefT *ProtoSSLAccept(ProtoSSLRefT *pState, int iSecure, struct sockaddr *pAddr, int *pAddrlen); /* 0x0080B0A0 */
int ProtoSSLBind(ProtoSSLRefT *pState, const struct sockaddr *pAddr, int iAddrlen);  /* 0x0080B150 */
int ProtoSSLConnect(ProtoSSLRefT *pState, int iSecure, const char *pAddr, unsigned int uAddr, int iPort); /* 0x0080B1B0 */
int ProtoSSLListen(ProtoSSLRefT *pState, int iBacklog);                              /* 0x0080B460 */
int ProtoSSLDisconnect(ProtoSSLRefT *pState);                                        /* 0x0080B480 */
void ProtoSSLUpdate(ProtoSSLRefT *pState);                                           /* 0x0080B4B0 */
int ProtoSSLSend(ProtoSSLRefT *pState, const char *pBuffer, int iLength);            /* 0x0080D980 */
int ProtoSSLRecv(ProtoSSLRefT *pState, char *pBuffer, int iLength);                  /* 0x0080DA50 */
int ProtoSSLStat(ProtoSSLRefT *pState, int iSelect, void *pBuffer, int iLength);     /* 0x0080DBF0 */
/* Retail has no ProtoSSLControl, ProtoSSLSetCACert or ProtoSSLClrCACerts. */

#ifdef __cplusplus
}
#endif

#endif
