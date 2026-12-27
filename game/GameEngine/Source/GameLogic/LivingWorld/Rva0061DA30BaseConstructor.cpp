// Constructor layout view for the address-derived LivingWorld owner.
// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
#include "ascii_string.h"
// ?storeRva0061DA30@@YAXACHH@Z absent-from-retail
static inline void storeRva0061DA30(volatile int &dest, int value)
{
	dest = value;
}

// Retail table at VA 0x01117624: 10 slots, ending before 0x0111764C.
// Keep each witnessed ILT target symbolic so the table relocates with the image.
extern "C" void __identifier("?createRenderObject@BfmeRenderObjectHolder@@QAEPAVRenderObjClass@@VAsciiString@@@Z")();
extern "C" void __identifier("?createNonEmptyRenderObject@BfmeRenderObjectHolder@@QAEPAVRenderObjClass@@VAsciiString@@@Z")();
extern "C" void __identifier("?setAnimationByName@BfmeAnimationHolder@@QAEPAVHAnimClass@@VAsciiString@@@Z")();
extern "C" void __identifier("?refresh@Gen0060BE20@@AAEXXZ")();
extern "C" void __identifier("?rva0061DF60@BfmeAnimationHolder@@UAEXXZ")();
extern "C" void __identifier("?Rva0061E080@Rva0061E080Owner@@QAEXXZ")();
extern "C" void __identifier("?Rva0061E230@Rva0061E230Owner@@QAEXXZ")();
extern "C" void __identifier("?applyPayloadOverrides@BfmeAnimationHolder@@QAEXHHH@Z")();
extern "C" void __identifier("?m@Gen_0061d140@@QAEXXZ")();
extern "C" void __identifier("?bfmeAdvanceDY@BfmeThingDY@@QAEXXZ")();
void *g_Va01117624[] = {
    reinterpret_cast<void *>(&__identifier("?createRenderObject@BfmeRenderObjectHolder@@QAEPAVRenderObjClass@@VAsciiString@@@Z")),
    reinterpret_cast<void *>(&__identifier("?createNonEmptyRenderObject@BfmeRenderObjectHolder@@QAEPAVRenderObjClass@@VAsciiString@@@Z")),
    reinterpret_cast<void *>(&__identifier("?setAnimationByName@BfmeAnimationHolder@@QAEPAVHAnimClass@@VAsciiString@@@Z")),
    reinterpret_cast<void *>(&__identifier("?refresh@Gen0060BE20@@AAEXXZ")),
    reinterpret_cast<void *>(&__identifier("?rva0061DF60@BfmeAnimationHolder@@UAEXXZ")),
    reinterpret_cast<void *>(&__identifier("?Rva0061E080@Rva0061E080Owner@@QAEXXZ")),
    reinterpret_cast<void *>(&__identifier("?Rva0061E230@Rva0061E230Owner@@QAEXXZ")),
    reinterpret_cast<void *>(&__identifier("?applyPayloadOverrides@BfmeAnimationHolder@@QAEXHHH@Z")),
    reinterpret_cast<void *>(&__identifier("?m@Gen_0061d140@@QAEXXZ")),
    reinterpret_cast<void *>(&__identifier("?bfmeAdvanceDY@BfmeThingDY@@QAEXXZ")),
};

class Rva0061DA30Base
{
public:
	Rva0061DA30Base(AsciiString name);
	~Rva0061DA30Base();
	void *m_vftable;
	AsciiString m_name;
	volatile int m_bfme08;
	volatile int m_bfme0c;
	volatile int m_bfme10;
	volatile int m_bfme14;
	volatile int m_bfme18;
	volatile int m_bfme1c;
	volatile int m_bfme20;
	volatile int m_bfme24;
	volatile int m_bfme28;
	int m_bfme2c;
	volatile int m_bfme30;
	volatile int m_bfme34;
	int m_bfme38;
	volatile int m_bfme3c;
	int m_bfme40;
	volatile int m_bfme44;
	volatile int m_bfme48;
	volatile char m_bfme4c;
	volatile int m_bfme50;
	volatile int m_bfme54;
	volatile int m_bfme58;
	volatile int m_bfme5c;
	volatile int m_bfme60;
	volatile int m_bfme64;
	float m_bfme68;
	char m_bfme6c;
	float m_bfme70;
	float m_bfme74;
	float m_bfme78;
	char m_bfme7c;
	volatile int m_bfme80;
	float m_bfme84;
	float m_bfme88;
	float m_bfme8c;
	float m_bfme90;
	float m_bfme94;
	float m_bfme98;
	float m_bfme9c;
};

// ??0Rva0061DA30Base@@QAE@VAsciiString@@@Z
Rva0061DA30Base::Rva0061DA30Base(AsciiString name) : m_vftable(g_Va01117624), m_name(name)
{
	m_bfme08 = 0;
	m_bfme0c = 0;
	m_bfme10 = 0;
	m_bfme14 = 0;
	m_bfme1c = 0;
	m_bfme18 = 0;
	m_bfme20 = 0;
	m_bfme24 = 0;
	m_bfme28 = 0;
	m_bfme30 = 0;
	m_bfme34 = 0;
	m_bfme3c = 0;
	m_bfme44 = 0;
	m_bfme48 = 0;
	m_bfme4c = 0;

	{
		int one = 1;
		storeRva0061DA30(m_bfme2c, one);
		storeRva0061DA30(m_bfme38, one);
		storeRva0061DA30(m_bfme40, one);
	}

	storeRva0061DA30(m_bfme50, 0);
	storeRva0061DA30(m_bfme54, 0);
	storeRva0061DA30(m_bfme58, 0);
	storeRva0061DA30(m_bfme5c, 0);
	storeRva0061DA30(m_bfme60, 0);
	storeRva0061DA30(m_bfme64, 0);

	m_bfme68 = 0.1f;
	m_bfme6c = 0;

	{
		float oneF = 1.0f;
		m_bfme70 = oneF;
		m_bfme74 = oneF;
		m_bfme78 = 0.001f;
		m_bfme7c = 0;

		m_bfme80 = 0;
		m_bfme84 = 6.27f;
		m_bfme88 = 0.3f;
		m_bfme8c = oneF;
		m_bfme90 = oneF;
		m_bfme94 = oneF;
		m_bfme98 = oneF;
		m_bfme9c = oneF;
	}
}
