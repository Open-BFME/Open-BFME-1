// cl: /DNDEBUG /MD /EHsc /O2 /Ob2
//
// Open-BFME5: a named object constructor at retail 0x0060AAE0, 67 bytes.  The
// caller's name is copied into the by-value argument the base initialiser
// takes, and the vftable lands between two of the field stores.

class StringBaseNarrowBG
{
protected:
	StringBaseNarrowBG(const StringBaseNarrowBG &other) throw();

	~StringBaseNarrowBG(void) throw();

	char *m_bfmeNarrowBG;
};

class AsciiStringBG : public StringBaseNarrowBG
{
public:
	AsciiStringBG(const AsciiStringBG &other) throw() : StringBaseNarrowBG(other)
	{
	}

	~AsciiStringBG(void) throw()
	{
	}
};

// The class's table at retail 0x01115C60: ten slots, ended by zero dwords.
// Each slot names the matched body behind the link thunk it holds.
extern "C" void __identifier("?createRenderObject@BfmeRenderObjectHolder@@QAEPAVRenderObjClass@@VAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?createNonEmptyRenderObject@BfmeRenderObjectHolder@@QAEPAVRenderObjClass@@VAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?setAnimationByName@BfmeAnimationHolder@@QAEPAVHAnimClass@@VAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?refresh@Gen0060BE20@@AAEXXZ")() throw(...);
extern "C" void __identifier("?rva0061DF60@BfmeAnimationHolder@@UAEXXZ")() throw(...);
extern "C" void __identifier("?Rva0061E080@Rva0061E080Owner@@QAEXXZ")() throw(...);
extern "C" void __identifier("?Rva0061E230@Rva0061E230Owner@@QAEXXZ")() throw(...);
extern "C" void __identifier("?applyPayloadOverrides@BfmeAnimationHolder@@QAEXHHH@Z")() throw(...);
extern "C" void __identifier("?m@Gen_0061d140@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeAdvanceDY@BfmeThingDY@@QAEXXZ")() throw(...);
extern "C" void *const bfmeVftableBG[] = {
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

class BfmeNamedBG
{
public:
	BfmeNamedBG(const AsciiStringBG &name);

	void bfmeBaseInitBG(AsciiStringBG name) throw();

	void *volatile m_bfmeVfptrBG;
	char m_bfmePadBG[0x9c];
	volatile char m_bfmeFlagBG;
	char m_bfmePadBBG[3];
	volatile int m_bfmeABG;
	volatile int m_bfmeBBG;
	volatile int m_bfmeCBG;
};

BfmeNamedBG::BfmeNamedBG(const AsciiStringBG &name)
{
	bfmeBaseInitBG(name);

	m_bfmeFlagBG = 0;

	m_bfmeABG = 0;

	m_bfmeBBG = 0;

	m_bfmeVfptrBG = (void *)bfmeVftableBG;

	m_bfmeCBG = 0;
}
