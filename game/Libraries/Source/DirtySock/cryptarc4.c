// cl: /Od /GZ /GS /MD /DNDEBUG
/* EA DirtySDK ARC4. Source: the public DirtySDKEAWebKit 7.5.3 copy at
 * achellies/DuiBrowser commit 03db25634fe8696ee060e1c01bff8fa0911fcba8
 * (local/core/source/crypt/cryptarc4.c). 7.5.3 is the donor release; the
 * release BFME 1 shipped is older and not established.
 * CryptArc4Init is the donor body unchanged. CryptArc4Apply is retail's: it
 * keeps the indices and the two swap temporaries in bytes where 7.5.3 widens
 * them and masks with 255. CryptArc4T has walk and swap ahead of state, as
 * retail addresses them (+0, +1, +2); the donor puts state first. Retail has
 * no CryptArc4Advance between 0x0080F300 and CryptRSAInit at 0x0080F3D0.
 * BFME 1 evidence: targets/game/reverse/identity_evidence/0080f200-dirtysdk-cryptarc4-md5.md5.md.
 */
/*
Copyright (C) 2000-2005,2009-2010 Electronic Arts, Inc.  All rights reserved.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions
are met:

1.  Redistributions of source code must retain the above copyright
    notice, this list of conditions and the following disclaimer.
2.  Redistributions in binary form must reproduce the above copyright
    notice, this list of conditions and the following disclaimer in the
    documentation and/or other materials provided with the distribution.
3.  Neither the name of Electronic Arts, Inc. ("EA") nor the names of
    its contributors may be used to endorse or promote products derived
    from this software without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY ELECTRONIC ARTS AND ITS CONTRIBUTORS "AS IS" AND ANY
EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
DISCLAIMED. IN NO EVENT SHALL ELECTRONIC ARTS OR ITS CONTRIBUTORS BE LIABLE FOR ANY
DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
(INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
(INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF
THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
*/

/*H********************************************************************************/
/*!
    \File cryptarc4.c

*/
/********************************************************************************H*/


/*** Include files ****************************************************************/

/* TU-local: the donor's Win32 scalar types and its cryptarc4.h state. */
typedef unsigned int uint32_t;
typedef int int32_t;

#include "cryptarc4.h"

/*** Public Functions *************************************************************/

void CryptArc4Init(CryptArc4T *pState, const unsigned char *pKeyBuf, int32_t iKeyLen, int32_t iIter)
{
    uint32_t uWalk;
    unsigned char uSwap;
    unsigned char uTemp0;
    unsigned char uTemp1;

    if (iIter < 1)
    {
        iIter = 1;
    }

    pState->walk = 0;
    pState->swap = 0;

    for (uWalk = 0; uWalk < 256; ++uWalk)
    {
        pState->state[uWalk] = (unsigned char)uWalk;
    }

    if (iKeyLen > 0)
    {
        for (uSwap = 0; iIter > 0; --iIter)
        {
            for (uWalk = 0; uWalk < 256; ++uWalk)
            {
                uSwap += pState->state[uWalk] + pKeyBuf[uWalk % iKeyLen];
                uTemp0 = pState->state[uWalk];
                uTemp1 = pState->state[uSwap];
                pState->state[uWalk] = uTemp1;
                pState->state[uSwap] = uTemp0;
            }
        }
    }
}

void CryptArc4Apply(CryptArc4T *pState, unsigned char *pBuffer, int32_t iLength)
{
    unsigned char uTemp0;
    unsigned char uTemp1;
    unsigned char uWalk = pState->walk;
    unsigned char uSwap = pState->swap;

    // do each data byte
    for (; iLength > 0; --iLength)
    {
        // update xor table
        uWalk++;
        uSwap += pState->state[uWalk];

        // do the byte swap
        uTemp0 = pState->state[uWalk];
        uTemp1 = pState->state[uSwap];
        pState->state[uWalk] = uTemp1;
        pState->state[uSwap] = uTemp0;

        // do the xor
        *pBuffer++ ^= pState->state[(uTemp0+uTemp1)&255];
    }

    // update the state
    pState->walk = uWalk;
    pState->swap = uSwap;
}
