// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// stlport
// Open-BFME5: CritterEmitterUpdate module-data constructor. The matched
// friend_newModuleData factory allocates this class, while the independently
// matched destructor fixes the owned strings and vectors at +A4 through +C0.

#include <string.h>
#include <bitset>
#include <vector>

class CritterEmitterUpdateModuleDataInner
{
public:
	CritterEmitterUpdateModuleDataInner();
	~CritterEmitterUpdateModuleDataInner();
private:
	unsigned char m_storage[0x68];
};

class CritterEmitterMask
{
public:
	CritterEmitterMask() {}
	void clear() { m_bits.reset(); }
	void flip() { m_bits.flip(); }
private:
	std::bitset<181> m_bits;
};

class BFMERetailAsciiString
{
public:
	BFMERetailAsciiString() : m_data(0) {}
	~BFMERetailAsciiString();
	void releaseBuffer();
private:
	char *m_data;
};

class UnicodeString
{
public:
	UnicodeString() : m_data(0) {}
	~UnicodeString();
	void set(const UnicodeString &other);
private:
	wchar_t *m_data;
};

// Retail 0x01336E50 is defined as AsciiString::TheEmptyString in Rva00C6DC10StaticInit.cpp.
extern "C" const UnicodeString __identifier("?TheEmptyString@AsciiString@@2V1@A");

struct CritterEmitterPair { unsigned int m_words[2]; };

class __declspec(novtable) CritterEmitterUpdateModuleDataBase
{
public:
	virtual ~CritterEmitterUpdateModuleDataBase();
protected:
	void *m_unknown04;
	CritterEmitterUpdateModuleDataInner m_inner; // +08
};

class CritterEmitterUpdateModuleData
	: public CritterEmitterUpdateModuleDataBase
{
public:
	CritterEmitterUpdateModuleData();
	virtual ~CritterEmitterUpdateModuleData();
private:
	unsigned int m_value70;
	CritterEmitterMask m_allKinds;
	CritterEmitterMask m_excludedKinds;
	BFMERetailAsciiString m_name;
	_STL::vector<CritterEmitterPair> m_pairs;
	_STL::vector<_STL::vector<int> > m_nested;
	UnicodeString m_displayName;
	unsigned char m_flagC4;
	unsigned char m_flagC5;
	unsigned char m_padC6[2];
	int m_valueC8;
	unsigned int m_valueCC;
	unsigned int m_valueD0;
	unsigned int m_valueD4;
	float m_distance;
	unsigned int m_valueDC;
};

// ??0CritterEmitterUpdateModuleData@@QAE@XZ
CritterEmitterUpdateModuleData::CritterEmitterUpdateModuleData()
	: m_value70(0),
	  m_displayName(),
	  m_flagC4(0),
	  m_flagC5(0),
	  m_valueC8(-1),
	  m_distance(5.0f),
	  m_valueDC(0)
{
	m_displayName.set(__identifier("?TheEmptyString@AsciiString@@2V1@A"));
	m_name.releaseBuffer();
	m_pairs.clear();
	m_allKinds.clear();
	m_allKinds.flip();
	m_excludedKinds.clear();
	m_valueCC = 0;
	m_valueD0 = 0;
	m_valueD4 = 0;
}

// Retail 0x0000F0A6 jumps to the matched upgrade data constructor at 0x00129C10.
#pragma comment(linker, "/alternatename:??0CritterEmitterUpdateModuleDataInner@@QAE@XZ=?j_0000f0a6@@YAXXZ")
