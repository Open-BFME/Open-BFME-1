/* EA DirtySDK dirtylib.h, reconciled to the release BFME 1 shipped.
 *
 * Names are EA's, from the public DirtySDKEAWebKit 7.5.3 copy at
 * achellies/DuiBrowser commit 03db25634fe8696ee060e1c01bff8fa0911fcba8
 * (local/core/include/dirtylib.h). Signatures and layouts are retail's where retail
 * differs from 7.5.3; each difference is noted at the declaration.
 * BFME 1 evidence: targets/game/reverse/identity_evidence/007fd080-dirtysdk-dirtynetwin.md.
 */
#ifndef _dirtylib_h
#define _dirtylib_h

#ifdef __cplusplus
extern "C" {
#endif

unsigned int NetTick(void);                     /* 0x007FEA00 */
int NetPrintfCode(const char *pFormat, ...);    /* 0x007FE780 */

#ifdef __cplusplus
}
#endif

#endif
