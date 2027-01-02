// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// Open-BFME5: EmotionTrackerUpdate module-data constructor. The exact named
// friend_newModuleData factory and destructor establish the class identity;
// the destructor fixes four owned handles at +10..+1C and a pointer vector at
// +30.

#include <bitset>
#include <vector>

class EmotionTrackerUpdateEntry;

class KindOfMask
{
public:
	KindOfMask() {}
private:
	std::bitset<181> m_bits;
};

// The linked build has ONE KINDOFMASK_NONE, defined by Common/System/KindOf.cpp;
// this is its canonical spelling (?KINDOFMASK_NONE@@3V?$BitFlags@$0MA@@@B). The
// TU-local KindOfMask above stays as this file's view of the same 24 bytes.
template<int N> class BitFlags;
extern const BitFlags<192> KINDOFMASK_NONE;
static inline const KindOfMask *kindOfMaskNoneView() { return (const KindOfMask *)&KINDOFMASK_NONE; }

// The handle is constructed at 0x003A0410 (ILT 0x0003747A) and released at
// 0x0039D550 (ILT 0x0001A401), matched under the names below.
#pragma comment(linker, "/alternatename:??0AttributeHandleStandIn@@QAE@XZ=??0Gen003A0410@@QAE@XZ")
class AttributeHandleStandIn
{
public:
	AttributeHandleStandIn();
	~AttributeHandleStandIn();

private:
	int m_handle;
};

// 0x0039FBA0 (ILT 0x0000D3E1) is matched as RespawnPolicyMember's setter; both
// arguments are the same 24 bytes by value.
#pragma comment(linker, "/alternatename:?setPoliciesRva0039FBA0@EmotionTrackerUpdateName@@QAEXVKindOfMask@@0@Z=?setPoliciesRva0039FBA0@RespawnPolicyMember@@QAEXURespawnPolicy@@0@Z")
class EmotionTrackerUpdateName
{
public:
	void setPoliciesRva0039FBA0(KindOfMask required, KindOfMask excluded);
	static EmotionTrackerUpdateName &of(AttributeHandleStandIn &handle) { return reinterpret_cast<EmotionTrackerUpdateName &>(handle); }
private:
	int m_handle;
};

// Unwind state 0 of 0x0028F910 calls ILT 0x000374D4, the 7-byte destructor
// 0x00122D40 that only restores the base vtable pointer.
#pragma comment(linker, "/alternatename:??1Gen_dtor_00125260@@UAE@XZ=?m@Gen_00122d40@@QAEXXZ")
#include "../../../../Include/Common/bfme_module_data_slots.h"

class __declspec(novtable) Gen_dtor_00125260
{
public:
	virtual ~Gen_dtor_00125260();
private:
	unsigned int m_value04;

};

class EmotionTrackerUpdateModuleData : public Gen_dtor_00125260
{
public:
	EmotionTrackerUpdateModuleData();
	virtual ~EmotionTrackerUpdateModuleData();
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( EmotionTrackerUpdateModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( EmotionTrackerUpdateModuleData )
private:
	unsigned int m_value08;
	unsigned int m_value0C;
	AttributeHandleStandIn m_name0;
	AttributeHandleStandIn m_name1;
	AttributeHandleStandIn m_name2;
	AttributeHandleStandIn m_name3;
	unsigned int m_value20;
	unsigned int m_value24;
	unsigned int m_value28;
	unsigned char m_flag2C;
	unsigned char m_pad2D[3];
	std::vector<EmotionTrackerUpdateEntry *> m_entries;
};

// ??0EmotionTrackerUpdateModuleData@@QAE@XZ
EmotionTrackerUpdateModuleData::EmotionTrackerUpdateModuleData()
	: m_value08(0),
	  m_value0C(0),
	  m_value20(0),
	  m_value24(0),
	  m_value28(0),
	  m_flag2C(0)
{
	EmotionTrackerUpdateName::of(m_name0).setPoliciesRva0039FBA0(*kindOfMaskNoneView(), *kindOfMaskNoneView());
	EmotionTrackerUpdateName::of(m_name1).setPoliciesRva0039FBA0(*kindOfMaskNoneView(), *kindOfMaskNoneView());
	EmotionTrackerUpdateName::of(m_name2).setPoliciesRva0039FBA0(*kindOfMaskNoneView(), *kindOfMaskNoneView());
	EmotionTrackerUpdateName::of(m_name3).setPoliciesRva0039FBA0(*kindOfMaskNoneView(), *kindOfMaskNoneView());
}
