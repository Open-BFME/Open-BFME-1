// cl: /Od /GZ /GS /MD /DNDEBUG
/* EA DirtySDK RSA helpers. Bodies are EA's own, from the public DirtySDKEAWebKit 7.5.3
 * copy at achellies/DuiBrowser commit 03db25634fe8696ee060e1c01bff8fa0911fcba8
 * (local/core/source/crypt/cryptrsa.c), as packaged by Open-BFME-2 e2e99959
 * Code/Libraries/Source/DirtySock/cryptrsa.c. 7.5.3 is the donor release; the
 * release BFME 1 shipped is not established. Function bodies unchanged;
 * platform and header declarations are TU-local below. The four public
 * entries are the donor's with its two size clamps removed (retail has no
 * such branches) and CryptRSAT laid out as retail addresses it. Definition
 * order follows retail (public entries first, then the helpers from
 * 0x0080F5A0 up), which the donor orders differently.
 * BFME 1 evidence: targets/game/reverse/identity_evidence/0080f5a0-dirtysdk-crypt.md.
 */
/*
Copyright (C) 2002,2009-2010 Electronic Arts, Inc.  All rights reserved.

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

#include <string.h>

/* Donor Win32 scalar types and dirtylib.h's non-debug logging macro. */
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef int int32_t;
#define NetPrintf(_x) { }

/* Retail order needs the helpers declared before use. */
static void _Exponentiate(uint8_t *pResult, uint8_t *pPowerof, const uint8_t *pModulus, int32_t iModSize,  const uint8_t *pExponent, int32_t iExpSize);
static void _Multiply(uint16_t *pResult, int32_t iWidth, uint16_t *pMul1, uint16_t *pMul2, uint16_t *pMod);
static int32_t _Addition(uint16_t *pResult, int32_t iWidth, uint16_t *pAdd1, uint16_t *pAdd2);
static int32_t _Subtract(uint16_t *pResult, int32_t iWidth, uint16_t *pSub1, uint16_t *pSub2);
static int32_t _BitTest(uint16_t *pValue, int32_t iWidth, int32_t iBit);
static int32_t _ToWords(uint16_t *pResult, int32_t iWidth, const uint8_t *pSource, int32_t iLength);
static void _FromWords(const uint16_t *pSource, int32_t iWidth, uint8_t *pResult, int32_t iLength);

/* CryptRSAT as retail addresses it: 0x0080F3D0 stores the sizes at +0x400
 * and +0x488 and copies to +0x404 and +0x48C; 0x0080F430 fills from +0.
 * Field names are the donor's. The key array bounds are only what those
 * offsets and the 0x518-byte caller frame at 0x0080D6C0 leave room for. */
#include "cryptrsa.h"
#include "dirtylib.h"

void CryptRSAInit(CryptRSAT *pState, const uint8_t *pModulus, int32_t iModSize, const uint8_t *pExponent, int32_t iExpSize)
{
    pState->iKeyModSize = iModSize;
    pState->iKeyExpSize = iExpSize;
    memcpy(pState->KeyModData, pModulus, iModSize);
    memcpy(pState->KeyExpData, pExponent, iExpSize);
}

void CryptRSAInitMaster(CryptRSAT *pState, const uint8_t *pMaster, int32_t iMasterLen)
{
    int32_t iIndex;
    uint32_t uRandom = NetTick();

    // fill encrypt block with random data
    for (iIndex = 0; iIndex < pState->iKeyModSize; ++iIndex)
    {
        pState->EncryptBlock[iIndex] = ((uRandom & (1<<(iIndex&31))) != 0);
    }
    for (iIndex = 0; iIndex < pState->iKeyModSize; ++iIndex)
    {
        do
        {
            uRandom = (uRandom * 69069) + 69069;
            pState->EncryptBlock[iIndex] ^= (char)uRandom;
        }
        while (pState->EncryptBlock[iIndex] == 0);
    }
    // set PKCS public key signature
    pState->EncryptBlock[0] = 0;        // zero pad
    pState->EncryptBlock[1] = 2;        // public key is type 2
    // add data to encrypt block
    iIndex = pState->iKeyModSize - iMasterLen;
    pState->EncryptBlock[iIndex-1] = 0; // zero byte prior to data
    memcpy(pState->EncryptBlock+iIndex, pMaster, iMasterLen);
}

void CryptRSAInitSignature(CryptRSAT *pState, const uint8_t *pSig, int32_t iSigLen)
{
    memcpy(pState->EncryptBlock, pSig, iSigLen);
}

void CryptRSAEncrypt(CryptRSAT *pState)
{
    _Exponentiate(pState->EncryptBlock, pState->EncryptBlock,
                  pState->KeyModData, pState->iKeyModSize,
                  pState->KeyExpData, pState->iKeyExpSize);
}

static void _Exponentiate(uint8_t *pResult, uint8_t *pPowerof, const uint8_t *pModulus, int32_t iModSize,  const uint8_t *pExponent, int32_t iExpSize)
{
    int32_t iIndex;
    int32_t iWidth;
    uint32_t uExponent;
    uint16_t Modulus[4096/16];
    uint16_t Powerof[4096/16];
    uint16_t Accumul[4096/16];

    iWidth = _ToWords(Modulus, -1, pModulus, iModSize);

    _ToWords(Powerof, -1, pPowerof, iModSize);

    uExponent = 0;
    for (iIndex = 0; iIndex < iExpSize; ++iIndex)
    {
        uExponent = (uExponent << 8) | pExponent[iIndex];
    }

    if (uExponent == 3)
    {
        _Multiply(Accumul, iWidth, Powerof, Powerof, Modulus);
        _Multiply(Accumul, iWidth, Accumul, Powerof, Modulus);
    }
    else if (uExponent == 17)
    {
        _Multiply(Accumul, iWidth, Powerof, Powerof, Modulus);
        _Multiply(Accumul, iWidth, Accumul, Accumul, Modulus);
        _Multiply(Accumul, iWidth, Accumul, Accumul, Modulus);
        _Multiply(Accumul, iWidth, Accumul, Accumul, Modulus);
        _Multiply(Accumul, iWidth, Accumul, Powerof, Modulus);
    }
    else if (uExponent == 65537)
    {
        _Multiply(Accumul, iWidth, Powerof, Powerof, Modulus);
        _Multiply(Accumul, iWidth, Accumul, Accumul, Modulus);
        _Multiply(Accumul, iWidth, Accumul, Accumul, Modulus);
        _Multiply(Accumul, iWidth, Accumul, Accumul, Modulus);
        _Multiply(Accumul, iWidth, Accumul, Accumul, Modulus);
        _Multiply(Accumul, iWidth, Accumul, Accumul, Modulus);
        _Multiply(Accumul, iWidth, Accumul, Accumul, Modulus);
        _Multiply(Accumul, iWidth, Accumul, Accumul, Modulus);
        _Multiply(Accumul, iWidth, Accumul, Accumul, Modulus);
        _Multiply(Accumul, iWidth, Accumul, Accumul, Modulus);
        _Multiply(Accumul, iWidth, Accumul, Accumul, Modulus);
        _Multiply(Accumul, iWidth, Accumul, Accumul, Modulus);
        _Multiply(Accumul, iWidth, Accumul, Accumul, Modulus);
        _Multiply(Accumul, iWidth, Accumul, Accumul, Modulus);
        _Multiply(Accumul, iWidth, Accumul, Accumul, Modulus);
        _Multiply(Accumul, iWidth, Accumul, Accumul, Modulus);
        _Multiply(Accumul, iWidth, Accumul, Powerof, Modulus);
    }
    else
    {
        NetPrintf(("cryptrsa: warning; executing general case code, which is likely to be slow\n"));

        memset(Accumul, 0, sizeof(Accumul));
        Accumul[iWidth-1] = 1;

        for (; uExponent != 0; uExponent >>= 1)
        {
            if (uExponent & 1)
            {
                _Multiply(Accumul, iWidth, Accumul, Powerof, Modulus);
            }
            _Multiply(Powerof, iWidth, Powerof, Powerof, Modulus);
        }
    }

    _FromWords(Accumul, iWidth, pResult, iModSize);
}

static void _Multiply(uint16_t *pResult, int32_t iWidth, uint16_t *pMul1, uint16_t *pMul2, uint16_t *pMod)
{
    int32_t iCount;
    int32_t iCarry;
    uint16_t Temp1[4096/16];
    uint16_t Temp2[4096/16];
    uint16_t *pCur = Temp1;
    uint16_t *pAlt = Temp2;

    memset(pCur, 0, iWidth * sizeof(*pResult));

    for (iCount = iWidth*sizeof(*pResult)*8-1; iCount >= 0; --iCount)
    {
        iCarry = _Addition(pCur, iWidth, pCur, pCur);
        if (!_Subtract(pAlt, iWidth, pCur, pMod) || iCarry)
        {
            uint16_t *pSwap = pCur;
            pCur = pAlt;
            pAlt = pSwap;
        }

        if (_BitTest(pMul1, iWidth, iCount))
        {
            iCarry = _Addition(pCur, iWidth, pCur, pMul2);
            if (!_Subtract(pAlt, iWidth, pCur, pMod) || iCarry)
            {
                uint16_t *pSwap = pCur;
                pCur = pAlt;
                pAlt = pSwap;
            }
        }
    }

    memcpy(pResult, pCur, iWidth * sizeof(*pResult));
}

static int32_t _Addition(uint16_t *pResult, int32_t iWidth, uint16_t *pAdd1, uint16_t *pAdd2)
{
    register uint32_t uAccum;

    pAdd1 += iWidth;
    pAdd2 += iWidth;
    pResult += iWidth;

    for (uAccum = 0; iWidth > 0; --iWidth)
    {
        uAccum += (*--pAdd1 + *--pAdd2);
        *--pResult = (uint16_t)uAccum;
        uAccum >>= 16;
    }

    return(uAccum);
}

static int32_t _Subtract(uint16_t *pResult, int32_t iWidth, uint16_t *pSub1, uint16_t *pSub2)
{
    register uint32_t uAccum;

    pSub1 += iWidth;
    pSub2 += iWidth;
    pResult += iWidth;

    for (uAccum = 0; iWidth > 0; --iWidth)
    {
        uAccum = (*--pSub1 - *--pSub2) - uAccum;
        *--pResult = (uint16_t)uAccum;
        uAccum = (uAccum >> 16) & 1;
    }

    return(uAccum);
}

static int32_t _BitTest(uint16_t *pValue, int32_t iWidth, int32_t iBit)
{
    int32_t iStep = sizeof(*pValue) * 8;
    int32_t iWeight = (iBit % iStep);
    int32_t iOffset = (iStep * iWidth - iBit - 1) / iStep;
    uint16_t uResult;

    uResult = (uint16_t)(pValue[iOffset] & (1 << iWeight));
    return(uResult);
}

static int32_t _ToWords(uint16_t *pResult, int32_t iWidth, const uint8_t *pSource, int32_t iLength)
{
    int32_t iFullWordCount = iLength/2;
    int32_t iWordCount = (iLength+1)/2;

    if (iWidth < 0)
    {
        iWidth = iWordCount;
    }

    for (; iWidth > iWordCount; --iWidth)
    {
        *pResult++ = 0;
    }
    if (iFullWordCount != iWordCount)
    {
        *pResult++ = pSource[0];
        pSource += 1;
        iWidth -= 1;
    }
    for (; iWidth > 0; --iWidth)
    {
        *pResult++ = (pSource[0]<<8)|(pSource[1]<<0);
        pSource += 2;
    }
    return(iWordCount);
}

static void _FromWords(const uint16_t *pSource, int32_t iWidth, uint8_t *pResult, int32_t iLength)
{
    iLength /= 2;

    pSource += (iWidth - iLength);

    for (; iLength > 0; --iLength)
    {
        *pResult++ = (uint8_t)(*pSource>>8);
        *pResult++ = (uint8_t)(*pSource>>0);
        pSource += 1;
    }
}
