// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// Open-BFME5 conversions.

// The base is the real SubsystemInterface, not a TU-local stand-in: retail runs
// 0x009A1A30 here, which is ??0SubsystemInterface@@QAE@XZ, and the header's
// `AsciiString m_name` at +0x04 is the same four bytes the old
// `char *m_bfme00 / int m_bfme04` placeholder pair stood for. The paired
// destructor TU (BfmeConv1134Destructor.cpp) already spells BfmeA1134 that way.
#include "../../../Libraries/Source/string/StringBase.h"

#include "ascii_string.h"

typedef bool Bool;
#include "../../../Libraries/Source/subsystem/SubsystemInterface.h"

// Retail's constructor stores 0x010F0AE0 over the base's vptr at +0x0A. That
// address is this class's own vftable, `??_7BfmeA1134@@6B@`, which no C++
// spelling can name and which the only emitter, the paired destructor TU
// (BfmeConv1134Destructor.cpp), already defines as a COMDAT. The old
// `extern "C" char g_bfmeV1134[]` stood in for it with a name nothing defines,
// so this object never linked.
//
// Taking the address of a virtual member makes MSVC 7.1 emit
// the standard *external-vftable reference* `??_9@$BBI@AE` instead of a local
// copy, and link.exe rewrites it to whatever `??_7BfmeA1134@@6B@` resolves to in
// the TU that defines the vftable. The store then stays where retail has it.
// Letting the compiler place the implicit vptr store itself does not work: the
// `volatile` members make /O2 sink it to the end of the ctor (byte-identical
// everything else, but the store lands at +0xB4 instead of +0x0A).
//
// The member is slot 6, inherited from SubsystemInterface; its address is taken
// only to name the vftable, and no second definition of the vftable is added.
class BfmeA1134 : public SubsystemInterface
{
public:
	BfmeA1134(void);
	volatile int m_cloudTexture;
	volatile int m_darkCloudTexture;
	volatile int m_alphaTexture;
	volatile int m_propagateSpeed;
	volatile int m_bfme18;
	volatile char m_bfme1c;
	char m_bfmePad1d[3];
	volatile int m_dissipateTexture;
	volatile int m_dissipateStartLevel;
	volatile int m_dissipateSpeed;
	volatile int m_bfme2c;
	volatile int m_bfme30;
	volatile int m_bfme34;
	volatile int m_darkeningRate;
	volatile int m_lighteningRate;
	volatile int m_bfme40;
	volatile int m_bfme44;
	volatile float m_dissipateRateScale;
	volatile char m_lightningShadows;
	char m_bfmePad4d[3];
	volatile int m_lightningChance;
	volatile int m_bfme54;
	volatile int m_bfme58;
	volatile int m_bfme5c;
	volatile int m_lightningShadowIntensity;
	volatile int m_bfme64;
	volatile int m_bfme68;
	volatile int m_bfme6c;
	volatile int m_lightningFrequency;
	volatile int m_bfme74;
	volatile int m_bfme78;
	volatile int m_bfme7c;
	volatile char m_jitterLightningLightPosition;
	volatile char m_jitterLightningLightIntensity;
	char m_bfmePad82[2];
	volatile int m_bfme84;
	volatile int m_bfme88;
	volatile int m_bfme8c;
	volatile int m_bfme90;
	volatile int m_bfme94;
	volatile int m_bfme98;
	volatile int m_lightningFX;
	volatile int m_bfmea0;
	volatile int m_bfmea4;
	volatile int m_bfmea8;
};

BfmeA1134::BfmeA1134(void)
{
	// this class's own vftable goes over the base's, at the same slot (+0x00).
	// The union is this repo's convention for naming a __thiscall entity from a
	// raw address; here it names the vftable, through the external-vftable
	// reference described above.
	typedef Bool (BfmeA1134::*Slot6)(int);
	union { void (*raw)(void); Slot6 member; } fn;
	fn.member = &BfmeA1134::rva00067940;
	*(void *volatile *)this = (void *)fn.raw;
	m_cloudTexture = 0;
	m_darkCloudTexture = 0;
	m_alphaTexture = 0;
	m_propagateSpeed = 0;
	m_bfme18 = 0;
	m_bfme1c = 0;
	m_dissipateTexture = 0;
	m_dissipateStartLevel = 0;
	m_dissipateSpeed = 0;
	m_darkeningRate = 0;
	m_lighteningRate = 0;
	m_bfme40 = 0;
	m_bfme44 = 0;
	m_lightningShadows = 0;
	m_lightningChance = 0;
	m_lightningShadowIntensity = 0;
	m_dissipateRateScale = 1.0f;
	m_bfme64 = 0;
	m_bfme68 = 0;
	m_bfme6c = 0;
	m_lightningFrequency = 0;
	m_bfme74 = 0;
	m_bfme78 = 0;
	m_bfme7c = 0;
	m_jitterLightningLightPosition = 0;
	m_jitterLightningLightIntensity = 0;
	m_bfme84 = 0;
	m_bfme88 = 0;
	m_bfme8c = 0;
	m_bfme90 = 0;
	m_bfme94 = 0;
	m_bfme98 = 0;
	m_lightningFX = 0;
	m_bfmea0 = 0;
	m_bfmea4 = 0;
	m_bfmea8 = 0;
	m_bfme34 = 0;
	m_bfme30 = 0;
	m_bfme2c = 0;
	m_bfme5c = 0;
	m_bfme58 = 0;
	m_bfme54 = 0;
}
