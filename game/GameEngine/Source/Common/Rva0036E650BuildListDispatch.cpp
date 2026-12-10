// ?Rva0036E650BuildListDispatch@@YAXPAVRva0036E650Owner@@PAX1@Z
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/namekeygenerator /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib
// stlport
// Open-BFME5: retail 0x0036E650, 433 bytes.
//
// The owning type is not identified by a direct caller.  Its proven layout is
// the vector-like range at +0x54 and the STLport map at +0x6c.  The map value
// is the narrow string whose data is read at node+0x14; the other range carries
// the same string plus the observed four-byte companion at +4.

#define _STLP_NO_EXCEPTIONS 1
#include <map>
#include "Common/AsciiString.h"

#include "../../Include/Common/ScalarTypes.h"

#include "../../Include/Common/NameKeyType.h"




class NameKeyGenerator
{
public:
	NameKeyType nameToKey(const char *name);
};

extern NameKeyGenerator *TheNameKeyGenerator;

// One element of the range at +0x54: the name plus its four-byte companion.
// It used to borrow the spelling AsciiStringBN, which BfmeTwoNameResolveBN.cpp
// gives an unrelated string view; the two classes then emitted different
// ??1AsciiStringBN@@QAE@XZ copies, and the link kept the other unit's.
class Rva0036E650NameEntry
{
public:
	AsciiString m_name;
	Int m_index;
};

class ThingTemplate;
class ThingFactory
{
public:
    ThingTemplate *findTemplate(const AsciiString &name);
};

extern ThingFactory *TheThingFactory;
extern void j_00017a12();
extern void j_00028560();

class BfmeResGH
{
public:
	void bfmeTwoGH(void *first, void *second);
};

struct BfmeIndexedMapRecord
{
	char m_data[140];
};

class BfmeIndexedMapConsumer
{
public:
	void bfmeUse(BfmeIndexedMapRecord *record);
};

class BfmeIndexedMapOwner
{
public:
	bool bfmeFindAndUse(Int key, Int index, BfmeIndexedMapConsumer *consumer);
};

class Rva0036E650Owner;
void Rva0036E650BuildListDispatch(
	Rva0036E650Owner *owner,
	void *first,
	void *second);

class BuildListInfo
{
public:
	BuildListInfo();
	__declspec(noinline) AsciiString getTemplateName() const { return m_templateName; }

private:
	AsciiString m_buildingName;
	AsciiString m_templateName;
	char m_tail[0x80];

public:
	virtual ~BuildListInfo();
protected:

	friend void Rva0036E650BuildListDispatch(
		Rva0036E650Owner *owner,
		void *first,
		void *second);
};

class SidesList
{
};

extern SidesList *TheSidesList;

typedef _STL::map<Int, AsciiString> Rva0036E650NameMap;

class Rva0036E650Owner
{
public:
	char m_prefix[0x54];
	Rva0036E650NameEntry *m_begin;
	Rva0036E650NameEntry *m_end;
	char m_gap[0x10];
	Rva0036E650NameMap m_names;
};

void Rva0036E650BuildListDispatch(
	Rva0036E650Owner *owner,
	void *first,
	void *second)
{
	union { void (*entry)(); ThingTemplate *(ThingFactory::*member)(const AsciiString &); } findTemplateCall;
	findTemplateCall.entry = j_00028560;
	union { void (*entry)(); void (BfmeResGH::*member)(void *, void *); } bfmeTwoGHCall;
	bfmeTwoGHCall.entry = j_00017a12;

	for (Rva0036E650NameMap::iterator it = owner->m_names.begin();
		it != owner->m_names.end(); ++it)
	{
		NameKeyType key = TheNameKeyGenerator->nameToKey(it->second.str());
		Int index = 0;
		BuildListInfo info;
		while (reinterpret_cast<BfmeIndexedMapOwner *>(TheSidesList)->bfmeFindAndUse(
			key, index, reinterpret_cast<BfmeIndexedMapConsumer *>(&info)))
		{
			++index;
			AsciiString name = info.getTemplateName();
			ThingTemplate *found = (TheThingFactory->*findTemplateCall.member)(name);
			if (found)
				(reinterpret_cast<BfmeResGH *>(found)->*bfmeTwoGHCall.member)(first, second);
		}
	}

	unsigned count = (unsigned)(owner->m_end - owner->m_begin);
	for (unsigned index = 0; index < count; ++index)
	{
		const unsigned int begin = (unsigned int)owner->m_begin;
		Rva0036E650NameEntry name = *(const Rva0036E650NameEntry *)(begin + index * sizeof(Rva0036E650NameEntry));
		ThingTemplate *found = (TheThingFactory->*findTemplateCall.member)(name.m_name);
		if (found)
			(reinterpret_cast<BfmeResGH *>(found)->*bfmeTwoGHCall.member)(first, second);
	}
}
