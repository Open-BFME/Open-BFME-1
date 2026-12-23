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

class EmotionTrackerUpdateName
{
public:
	EmotionTrackerUpdateName();
	~EmotionTrackerUpdateName();
	void setPoliciesRva0039FBA0(KindOfMask required, KindOfMask excluded);
private:
	int m_handle;
};

class __declspec(novtable) S4Base009A1A40
{
public:
	virtual ~S4Base009A1A40();
private:
	unsigned int m_value04;
};

class EmotionTrackerUpdateModuleData : public S4Base009A1A40
{
public:
	EmotionTrackerUpdateModuleData();
	virtual ~EmotionTrackerUpdateModuleData();
private:
	unsigned int m_value08;
	unsigned int m_value0C;
	EmotionTrackerUpdateName m_name0;
	EmotionTrackerUpdateName m_name1;
	EmotionTrackerUpdateName m_name2;
	EmotionTrackerUpdateName m_name3;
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
	m_name0.setPoliciesRva0039FBA0(*kindOfMaskNoneView(), *kindOfMaskNoneView());
	m_name1.setPoliciesRva0039FBA0(*kindOfMaskNoneView(), *kindOfMaskNoneView());
	m_name2.setPoliciesRva0039FBA0(*kindOfMaskNoneView(), *kindOfMaskNoneView());
	m_name3.setPoliciesRva0039FBA0(*kindOfMaskNoneView(), *kindOfMaskNoneView());
}
