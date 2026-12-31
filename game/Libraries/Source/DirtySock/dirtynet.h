/* EA DirtySDK dirtynet.h, reconciled to the release BFME 1 shipped.
 *
 * Names are EA's, from the public DirtySDKEAWebKit 7.5.3 copy at
 * achellies/DuiBrowser commit 03db25634fe8696ee060e1c01bff8fa0911fcba8
 * (local/core/include/dirtynet.h). Signatures and layouts are retail's where retail
 * differs from 7.5.3; each difference is noted at the declaration.
 * BFME 1 evidence: targets/game/reverse/identity_evidence/007ff720-dirtysdk-dirtynet.md and 007fd080-dirtysdk-dirtynetwin.md.
 */
#ifndef _dirtynet_h
#define _dirtynet_h

#ifdef __cplusplus
extern "C" {
#endif

/* Declarations only. The sources still address the socket record and
 * sockaddr through their own retail-derived views and do not include this
 * header yet; adopt it with the header-adoption lane. */

struct sockaddr;
typedef struct SocketT SocketT;
typedef struct HostentT HostentT;

/* dirtynet.c, 0x007FF720..0x007FFF8A */
int SockaddrCompare(struct sockaddr *addr1, struct sockaddr *addr2);                 /* 0x007FF720 */
int SockaddrInSetAddrText(struct sockaddr *addr, const char *str);                   /* 0x007FF790 */
char *SockaddrInGetAddrText(struct sockaddr *addr, char *str, int len);              /* 0x007FF860 */
int SocketHtons(unsigned short addr);                                                /* 0x007FF990; 7.5.3 returns uint16_t */
int SocketHtonl(unsigned int addr);                                                  /* 0x007FF9F0; 7.5.3 returns uint32_t */
unsigned short SocketNtohs(unsigned short addr);                                     /* 0x007FFA60 */
unsigned int SocketNtohl(unsigned int addr);                                         /* 0x007FFAD0 */
const char *SocketInAddrGetText(int addr);                                           /* 0x007FFB50 */
int SocketInTextGetAddr(const char *addrtext);                                       /* 0x007FFC10 */
int SockaddrInParse(struct sockaddr *addr, const char *parse);                       /* 0x007FFCB0 */
int SockaddrInParse2(unsigned int *pAddr, int *pPort, int *pPort2, const char *parse); /* 0x007FFDD0 */
/* Retail has no SocketInAddrGetText2. */

/* dirtynetwin.c, 0x007FD080..0x007FE4FF */
void SocketCreate(int iThreadPrio);                                                  /* 0x007FD080; 7.5.3 returns int32_t */
void SocketDestroy(void);                                                            /* 0x007FD270; 7.5.3 takes uFlags and returns int32_t */
SocketT *SocketOpen(int af, int type, int protocol);                                 /* 0x007FD2D0 */
int SocketClose(SocketT *pSocket);                                                   /* 0x007FD3F0 */
int SocketShutdown(SocketT *pSocket, int how);                                       /* 0x007FD4E0 */
int SocketBind(SocketT *pSocket, const struct sockaddr *name, int namelen);          /* 0x007FD510 */
int SocketConnect(SocketT *pSocket, struct sockaddr *name, int namelen);             /* 0x007FD5C0 */
int SocketListen(SocketT *pSocket, int backlog);                                     /* 0x007FD7A0 */
SocketT *SocketAccept(SocketT *pSocket, struct sockaddr *addr, int *addrlen);        /* 0x007FD7D0 */
int SocketSendto(SocketT *pSocket, const char *buf, int len, int flags, const struct sockaddr *to, int tolen);  /* 0x007FD920 */
int SocketRecvfrom(SocketT *pSocket, char *buf, int len, int flags, struct sockaddr *from, int *fromlen);       /* 0x007FDA50 */
int SocketInfo(SocketT *pSocket, int iInfo, void *pBuf, int iLen);                   /* 0x007FDB60; 7.5.3 adds iData */
int SocketCallback(SocketT *pSocket, int flags, int timeout, void *ref, int (*proc)(SocketT *pSocket, int flags, void *ref)); /* 0x007FDE80 */
int SocketControl(int option, int data1, void *data2);                               /* 0x007FDEB0; 7.5.3 adds pSocket and data3 */
unsigned int SocketGetLocalAddr(void);                                               /* 0x007FDEE0 */
HostentT *SocketLookup(const char *text, int timeout);                               /* 0x007FDFF0 */
int SocketHost(struct sockaddr *host, int hostlen, const struct sockaddr *dest, int destlen); /* 0x007FE310 */

#ifdef __cplusplus
}
#endif

#endif
