// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
#include "ascii_string.h"
#include <stdlib.h>
#include <string.h>
class SkirmishBattleHonors {
public:
 int getRank(AsciiString) const;
 int getRankWidth(AsciiString,int) const;
 int getPointsToNextRank(AsciiString,int) const;
};
template<class T> inline const T &clamp00579990(const T &low,const T &value,const T &high)
{ const T &bounded = value<low ? low:value; return bounded<high ? bounded:high; }
class RankProgress00579990 { public: void write(int,char*,bool); private: char pad00[0x3c4]; SkirmishBattleHonors honors; };
void RankProgress00579990::write(int side,char *output,bool skip)
{
 AsciiString name;
 char buffer[256];
 if(!skip) *output=0;
 switch(side) {
 case 0:
  if(!skip) { _itoa(0,buffer,10); strcpy(output,buffer); }
  return;
 case 1: if(skip) return; name="Gondor"; break;
 case 2: if(skip) return; name="Rohan"; break;
 case 3: if(skip) return; name="Isengard"; break;
 case 4: if(skip) return; name="Mordor"; break;
 }
 int rank=honors.getRank(name);
 int width=honors.getRankWidth(name,rank);
 int remaining=honors.getPointsToNextRank(name,rank);
 int percentage=(int)((float)(width-remaining)/honors.getRankWidth(name,rank)*100.0f);
 int bounded=clamp00579990(0,percentage,100);
 _itoa(bounded,buffer,10);
 strcpy(output,buffer);
}


// ---------------------------------------------------------------------------
// BfmeAptScreenSkirmish slot 5 (retail 0x0057EDB0): the screen's per-update
// mode step. Identity and layout evidence:
// targets/game/reverse/identity_evidence/0057edb0-skirmish-screen-slot5.md
// Structure follows the BFME 2 rebuild donor's AptSkirmish::OnUpdateData
// (inputs/reference/bfme2-rebuild 2d1a75fbbfef,
// src/Code/GameEngine/Source/GameClient/Gui/GUICallbacks/Apt/AptSkirmish.cpp);
// that name is a donor lead only, so the method keeps its address.

#include "unicode_string.h"

// By-value UnicodeString arguments copy through the matched
// StringBase<unsigned short> copy constructor (0x00888400).
inline UnicodeString::UnicodeString(const UnicodeString &that)
{
	((StringBase<unsigned short> *)this)->StringBase<unsigned short>::StringBase(
		*(const StringBase<unsigned short> *)&that);
}

class GameWindow;

void GadgetTextEntrySetText(GameWindow *window, UnicodeString text);

// TheWindowManager view: only slot 44 (+0xB0) is used here.
class GameWindowManager
{
public:
	virtual void slot00(); virtual void slot01(); virtual void slot02();
	virtual void slot03(); virtual void slot04(); virtual void slot05();
	virtual void slot06(); virtual void slot07(); virtual void slot08();
	virtual void slot09(); virtual void slot10(); virtual void slot11();
	virtual void slot12(); virtual void slot13(); virtual void slot14();
	virtual void slot15(); virtual void slot16(); virtual void slot17();
	virtual void slot18(); virtual void slot19(); virtual void slot20();
	virtual void slot21(); virtual void slot22(); virtual void slot23();
	virtual void slot24(); virtual void slot25(); virtual void slot26();
	virtual void slot27(); virtual void slot28(); virtual void slot29();
	virtual void slot30(); virtual void slot31(); virtual void slot32();
	virtual void slot33(); virtual void slot34(); virtual void slot35();
	virtual void slot36(); virtual void slot37(); virtual void slot38();
	virtual void slot39(); virtual void slot40(); virtual void slot41();
	virtual void slot42(); virtual void slot43();
	virtual int winSetFocus(GameWindow *window);	// +0xB0
};

extern GameWindowManager *TheWindowManager;

class WindowManager;
extern WindowManager *g_rva012F19E8WindowManager;	// retail 0x012F19E8

// ILT 0x00015235 reaches the matched dispatcher 0x004675F0 under its ledger
// name: eight dword arguments, thiscall, pointer return unused here.
class BfmeLevelAN
{
public:
	char *bfmeBuildAN(unsigned int level, int p2, int p3, int p4, int p5,
		int p6, int p7, int p8);
};

// ILT 0x00017AF8 reaches the matched +0x3AC preferences predicate 0x0009ED10
// under its ledger name.
struct Gen_0009ed10
{
	bool m();
};

class SkirmishPreferences
{
	char m_unmodelled00[1];
};

// The +0x25C setup panel: 0x0052AD00 and 0x00527930 carry it under two
// ledger class names.
class SkirmishScreenState
{
public:
	bool flushPendingUpdates();

	char m_unmodelled00[0x10];
	bool m_dirty;							// +0x10
};

class MpGameSetup
{
public:
	bool rva00527930(bool flag);
};

class Gen_0057ED70
{
public:
	void bfmeForward();
};

// The +0x424 window link (constructed with 10 by 0x0057DA50); the linked
// text entry sits at +0x08, as in the donor's AptWindowLink.
class Rva0057EDB0WindowLink
{
public:
	GameWindow *getTarget() const { return m_target; }

private:
	void *m_vtable;
	int m_unmodelled04;
	GameWindow *m_target;					// +0x08
	int m_maxChars;							// +0x0C
};

// __declspec(novtable): this TU only defines rva0057EDB0; the vtable COMDAT
// it would emit carries a non-retail rva0057BE50 copy that wins COMDAT
// selection over the retail-proven body in BfmeAptScreenSkirmishRva0057BE50.cpp.
class __declspec(novtable) BfmeAptScreenSkirmish
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual int rva0057EDB0();				// slot 5 of vtable 0x0110B030
	// Not in vtable 0x0110B030; declared virtual only to spell the ledger
	// row ?rva0057BE50@BfmeAptScreenSkirmish@@UAE_NXZ. Retail calls it
	// directly, hence the qualified call below.
	virtual bool rva0057BE50();

	void _bfme_updateProfileDisplay();
	bool _bfme_refresh();

private:
	char m_unmodelled004[0x250 - 0x4];
	int m_movie;							// +0x250
	char m_unmodelled254[0x25c - 0x254];
	SkirmishScreenState m_screenState;		// +0x25C
	char m_unmodelled26D[0x3ac - 0x26d];
	SkirmishPreferences m_preferences;		// +0x3AC
	char m_unmodelled3AD[0x400 - 0x3ad];
	int m_mode;								// +0x400
	char m_unmodelled404[5];
	bool m_profileOpen;						// +0x409
	char m_unmodelled40A[0x424 - 0x40a];
	Rva0057EDB0WindowLink m_personaLink;	// +0x424
};

// ?rva0057EDB0@BfmeAptScreenSkirmish@@UAEHXZ
int BfmeAptScreenSkirmish::rva0057EDB0()
{
	if (m_profileOpen)
	{
		m_screenState.m_dirty = true;
		m_profileOpen = false;
	}

	switch (m_mode)
	{
	case 1:
		if (!reinterpret_cast<Gen_0009ed10 *>(&m_preferences)->m())
		{
			_bfme_updateProfileDisplay();
			m_mode = 2;
			TheWindowManager->winSetFocus(m_personaLink.getTarget());
			GadgetTextEntrySetText(m_personaLink.getTarget(), UnicodeString::TheEmptyString);
			((BfmeLevelAN *)g_rva012F19E8WindowManager)->bfmeBuildAN((unsigned int)m_movie, (int)"PopUpPersona", 0, 0, 0, 0, 0, 0);
			break;
		}
		((BfmeLevelAN *)g_rva012F19E8WindowManager)->bfmeBuildAN((unsigned int)m_movie, (int)"OpenDefault", 0, 0, 0, 0, 0, 0);
		m_mode = 5;
		return rva0057EDB0();

	case 5:
		if (reinterpret_cast<Gen_0009ed10 *>(&m_preferences)->m() && BfmeAptScreenSkirmish::rva0057BE50())
		{
			m_mode = 6;
			return rva0057EDB0();
		}
		break;

	case 6:
		if (_bfme_refresh())
			m_mode = 7;
		break;

	case 10:
		if (reinterpret_cast<MpGameSetup *>(&m_screenState)->rva00527930(false))
		{
			((BfmeLevelAN *)g_rva012F19E8WindowManager)->bfmeBuildAN((unsigned int)m_movie, (int)"CloseMain", 0, 0, 0, 0, 0, 0);
			m_mode = 11;
		}
		else
		{
			((BfmeLevelAN *)g_rva012F19E8WindowManager)->bfmeBuildAN((unsigned int)m_movie, (int)"ButtonReset", 0, 0, 0, 0, 0, 0);
			m_mode = 7;
		}
		break;

	case 8:
		reinterpret_cast<Gen_0057ED70 *>(this)->bfmeForward();
		m_mode = 9;
		break;
	}

	m_screenState.flushPendingUpdates();
	return 1;
}
