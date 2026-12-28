#include "../../../Include/GameClient/BfmeAptScreenBaseLayout.h"
// Retail 0x00579480: BfmeAptScreenSkirmish destructor.

#include "../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"


#include "../../../../Libraries/Source/WWVegas/WWLib/unicode_string.h"
inline UnicodeString::UnicodeString() { m_text = 0; }
inline UnicodeString::~UnicodeString() { ((StringBase<unsigned short> *)this)->releaseBuffer(); }


#include "../../../Include/Common/bfme_table_slot.h"

class WindowManager
{
public:
	void removeAptObject( const AsciiString &name );
};

void _bfme_closeAptScreen( const AsciiString &name );

class _bfme_AptGameWindow
{
public:
	virtual ~_bfme_AptGameWindow();

private:
	BfmeAptScreenBaseLayout<> m_primaryStorage;
};

class BfmeAptFunctorMarker
{
public:
	virtual void slot00() = 0;

private:
	char m_unmodelled[ 0x3C ];
};

class BfmeAptScreenSecondary
{
public:
	virtual ~BfmeAptScreenSecondary() {}
public:
	BFME_TABLE_BASE
	virtual void bfmeAptScreenSecondarySlot01() = 0;
	virtual void bfmeAptScreenSecondarySlot02() = 0;
	virtual void bfmeAptScreenSecondarySlot03() = 0;
	virtual void bfmeAptScreenSecondarySlot04() = 0;
	virtual void bfmeAptScreenSecondarySlot05() = 0;
	virtual void bfmeAptScreenSecondarySlot06() = 0;
	virtual void bfmeAptScreenSecondarySlot07() = 0;
	virtual void bfmeAptScreenSecondarySlot08() = 0;
	virtual void bfmeAptScreenSecondarySlot09() = 0;
	virtual void bfmeAptScreenSecondarySlot10() = 0;
	virtual void bfmeAptScreenSecondarySlot11() = 0;
	virtual void bfmeAptScreenSecondarySlot12() = 0;
	virtual void bfmeAptScreenSecondarySlot13() = 0;
	virtual void bfmeAptScreenSecondarySlot14() = 0;
	virtual void bfmeAptScreenSecondarySlot15() = 0;
};

class Gen_uwm_0000b42e
{
public:
	~Gen_uwm_0000b42e();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0000b42e@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??1Gen_uwm_0000b42e@@QAE@XZ=?j_0000b42e@@YAXXZ")

private:
	void *m_vftable;
	char m_unmodelled[ 0x130 ];
};

class Gen_uwm_0004ac4b
{
public:
	~Gen_uwm_0004ac4b();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0004ac4b@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??1Gen_uwm_0004ac4b@@QAE@XZ=?j_0004ac4b@@YAXXZ")

private:
	void *m_vftable;
	char m_unmodelled[ 0x18 ];
};

class Gen_uwm_00046b82
{
public:
	~Gen_uwm_00046b82();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00046b82@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??1Gen_uwm_00046b82@@QAE@XZ=?j_00046b82@@YAXXZ")

private:
	void *m_vftable;
	char m_unmodelled[ 0x14 ];
};

class Gen_uwm_0003f6d4
{
public:
	~Gen_uwm_0003f6d4();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0003f6d4@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??1Gen_uwm_0003f6d4@@QAE@XZ=?j_0003f6d4@@YAXXZ")

private:
	void *m_vftable;
	char m_unmodelled[ 0x38 ];
};

class Gen_uwm_0004598f
{
public:
	~Gen_uwm_0004598f();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0004598f@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??1Gen_uwm_0004598f@@QAE@XZ=?j_0004598f@@YAXXZ")

private:
	void *m_vftable;
	char m_unmodelled[ 0x10 ];
};

extern WindowManager *g_rva012F19E8WindowManager;
class BfmeAptScreenSkirmish;
extern BfmeAptScreenSkirmish *Rva012F4B54Skirmish;
// The three Skirmish vftables this destructor restores, each spelled exactly
// as the object that defines it spells it: the primary view selected by the
// Rva0057DA50Primary base at +0x00, the Rva00465200GameWindow base at +0x218
// and the complete-object table at +0x258. The defining class is
// game/GameEngine/Source/GameClient/GUI/GUICallbacks/Apt/AptSkirmishConstructor.cpp,
// whose base list gives these three mangled names.
extern "C" const void *__identifier("??_7BfmeAptScreenSkirmish@@6BRva0057DA50Primary@@@")[];
extern "C" const void *__identifier("??_7BfmeAptScreenSkirmish@@6BRva00465200GameWindow@@@")[];
extern "C" const void *__identifier("??_7BfmeAptScreenSkirmish@@6B@")[];

class __declspec(novtable) BfmeAptScreenSkirmish
	: public _bfme_AptGameWindow, public BfmeAptFunctorMarker,
	  public BfmeAptScreenSecondary
{
public:
	virtual ~BfmeAptScreenSkirmish();

private:
	Gen_uwm_0000b42e m_state;
	Gen_uwm_0004ac4b m_animation;
	Gen_uwm_00046b82 m_preferences;
	Gen_uwm_0003f6d4 m_honors;
	char m_unmodelled400[ 0x24 ];
	Gen_uwm_0004598f m_profile;
	UnicodeString m_unusedName;
};

BfmeAptScreenSkirmish::~BfmeAptScreenSkirmish()
{
	*(const void ***)this = __identifier("??_7BfmeAptScreenSkirmish@@6BRva0057DA50Primary@@@");
	*(const void ***)((char *)this + 0x218) = __identifier("??_7BfmeAptScreenSkirmish@@6BRva00465200GameWindow@@@");
	*(const void ***)((char *)this + 0x258) = __identifier("??_7BfmeAptScreenSkirmish@@6B@");

	if( reinterpret_cast<void * &>(Rva012F4B54Skirmish) == this )
	{
		if( g_rva012F19E8WindowManager )
		{
			AsciiString name( "Skirmish/tooltipPlayerLevelIcon" );
			g_rva012F19E8WindowManager->removeAptObject( name );
		}
		{
			AsciiString name( "AptSkirmish::InitGadgets" );
			_bfme_closeAptScreen( name );
		}
		reinterpret_cast<void * &>(Rva012F4B54Skirmish) = 0;
	}
}
