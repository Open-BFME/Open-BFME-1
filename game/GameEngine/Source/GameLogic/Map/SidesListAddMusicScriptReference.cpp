// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/stringbaseascii /Iinputs/reference/shims/buildlistinfo /Iinputs/reference/shims/moduledata /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// Retail 0x0019FF20 (693 B, ret at 0x001A01D4): find the first side record whose
// playerName entry is empty, read a string from the audio manager's settings
// object (vtable slot 72, string at +0x74), then fill and merge script data
// through the matched fillHelper (0x0019F890) and buildScriptData (0x0019D200).
// Owner/record layout and helper ABIs: matched Rva0019FD00Fill.cpp and
// Rva0019F890FillHelper.cpp. Structural twin (lead, not BFME 1 proof): BFME 2
// SidesList::addMusicScriptReference, open-bfme-2 e2e999599
// Code/GameEngine/Source/GameLogic/Map/SidesListDataChunks.cpp (break-out
// neutral search, then name/cache/set/vector/ScriptList/team lifetimes).
// Native STLport vector (visible _M_insert_overflow) and the break-out loop
// together reproduce retail's frame packing; the hand-written vector does not.
#define _STLP_NO_EXCEPTIONS 1
#include "PreRTS.h"
#include "Common/Dict.h"
#include <vector>

// Retail inlines ~AsciiString: temporaries are released by a direct call to
// StringBase<char>::releaseBuffer (0x00887940), not the ??1AsciiString stub.
inline AsciiString::~AsciiString() { ((StringBase<char> *)this)->releaseBuffer(); }
template<> inline bool StringBase<char>::isEmpty() const {return !m_data || !m_data->length;}

class Rva0019A7D0Vector {
public:
 Rva0019A7D0Vector():m_begin(0),m_end(0),m_capacity(0) {}
 ~Rva0019A7D0Vector();
 void *m_begin,*m_end,*m_capacity;
};
class Rva0019A1D0Tree {public:~Rva0019A1D0Tree();private:char m_body[0x0c];};
class Rva0019A1D0Member {public:~Rva0019A1D0Member();private:char m_body[0x0c];};
class Rva0019A1D0Owner {
public:
 Rva0019A1D0Owner();
 Rva0019A1D0Tree m_tree;
 Rva0019A1D0Member m_member;
 short m_a;
 short m_b;
};
class ScriptList {
 char body[0x4c];
public:
 ScriptList();
 ~ScriptList();
};
struct Rva001A0320Record {int field00;Dict m_dict;ScriptList *field08;_STL::vector<AsciiString> names;};
extern const StaticNameKey TheKey_playerName;
class Rva00197AE0Temporary
{
public:
	__forceinline Rva00197AE0Temporary()
		: m_header( 0 )
	{
		m_header = _STL::__node_alloc<true, 0>::allocate( 0x14 );
		m_count = 0;
		*(unsigned char *)m_header = 0;
		*(void **)((char *)m_header + 4) = 0;
		*(void **)((char *)m_header + 8) = m_header;
		*(void **)((char *)m_header + 12) = m_header;
	}
	~Rva00197AE0Temporary();

	void *m_header;
	int m_count;
	int m_compare;
};
struct Rva0019FF20AudioData {char prefix[0x74]; AsciiString field74;};
class Rva0019FF20AudioSlots {public:
 virtual void slot0();
 virtual void slot1();
 virtual void slot2();
 virtual void slot3();
 virtual void slot4();
 virtual void slot5();
 virtual void slot6();
 virtual void slot7();
 virtual void slot8();
 virtual void slot9();
 virtual void slot10();
 virtual void slot11();
 virtual void slot12();
 virtual void slot13();
 virtual void slot14();
 virtual void slot15();
 virtual void slot16();
 virtual void slot17();
 virtual void slot18();
 virtual void slot19();
 virtual void slot20();
 virtual void slot21();
 virtual void slot22();
 virtual void slot23();
 virtual void slot24();
 virtual void slot25();
 virtual void slot26();
 virtual void slot27();
 virtual void slot28();
 virtual void slot29();
 virtual void slot30();
 virtual void slot31();
 virtual void slot32();
 virtual void slot33();
 virtual void slot34();
 virtual void slot35();
 virtual void slot36();
 virtual void slot37();
 virtual void slot38();
 virtual void slot39();
 virtual void slot40();
 virtual void slot41();
 virtual void slot42();
 virtual void slot43();
 virtual void slot44();
 virtual void slot45();
 virtual void slot46();
 virtual void slot47();
 virtual void slot48();
 virtual void slot49();
 virtual void slot50();
 virtual void slot51();
 virtual void slot52();
 virtual void slot53();
 virtual void slot54();
 virtual void slot55();
 virtual void slot56();
 virtual void slot57();
 virtual void slot58();
 virtual void slot59();
 virtual void slot60();
 virtual void slot61();
 virtual void slot62();
 virtual void slot63();
 virtual void slot64();
 virtual void slot65();
 virtual void slot66();
 virtual void slot67();
 virtual void slot68();
 virtual void slot69();
 virtual void slot70();
 virtual void slot71();
 virtual Rva0019FF20AudioData *slot72();
};
class SidesList;
class Rva001A0320Owner {
 friend class SidesList;
public:
 char m_prefix[0x28];int m_count;Rva001A0320Record m_records[32];
private:
 void fillHelper(int index,Rva0019A7D0Vector *out,void *entry,Rva00197AE0Temporary *temporary,ScriptList *scripts,Rva0019A1D0Owner *tree);
 void buildScriptData(Rva001A0320Record *record,ScriptList *scripts,Rva0019A1D0Owner *tree);
};
// ILT order confirms the decorated name ?addMusicScriptReference@SidesList@@QAEXXZ;
// Rva001A0320Owner is this unit's view of the same object (matched fill/fillHelper).
class SidesList {public: void addMusicScriptReference();};
void SidesList::addMusicScriptReference() {
 Rva001A0320Owner *sides=(Rva001A0320Owner *)this;
 int index=-1;
 Rva001A0320Record *record=0;
 int count=sides->m_count;
 for(int i=0;i<count;++i) {
  Rva001A0320Record *side;
  if(i<0 || i>=sides->m_count) side=0;
  else side=&sides->m_records[i];
  Dict *dict=&side->m_dict;
  Bool exists;
  if(dict && dict->getAsciiString(TheKey_playerName.key(),&exists).isEmpty()) {
   index=i;
   record=side;
   break;
  }
 }
 if(index==-1) return;
 AsciiString name;
 if(TheAudio) name=((Rva0019FF20AudioSlots*)TheAudio)->slot72()->field74;
 if(name.isEmpty()) return;
 Rva0019A7D0Vector out;
 Rva00197AE0Temporary temporary;
 _STL::vector<AsciiString> names;
 ScriptList scripts;
 Rva0019A1D0Owner tree;
 names.push_back(name);
 sides->fillHelper(index,&out,&names,&temporary,&scripts,&tree);
 sides->buildScriptData(record,&scripts,&tree);
}
