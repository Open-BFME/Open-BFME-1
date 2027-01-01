// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// Open-BFME: ScriptEngine::LoadPostProcess, retail 0x0033C9E0, 82 bytes: slot 1
// of the Snapshot table 0x010E7A18, entered with the Snapshot base at +8. It
// pushes the byte at +0x17634 to TheScriptActions' slot 11, then walks the
// STLport map<AsciiString, byte> at +0x16070 (node key at +0x10, value at +0x14)
// and hands each pair to slot 12.
//
// Both byte arguments are widened as `xor edx,edx; mov dl,[m]`: that is
// what VC7.1 emits for an unsigned char parameter; a bool parameter gives a
// different body (96 bytes).

#include <map>

#include "ascii_string.h"
typedef bool Bool;
#include "../../../../Libraries/Source/subsystem/SubsystemInterface.h"
#include "GameEngine/Source/Common/System/snapshot.h"

typedef _STL::map<AsciiString, unsigned char> Rva0033C9E0FlagMap;

class ScriptActionsInterface
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual void slot10();
	virtual void slot11(unsigned char enable);
	virtual void slot12(const AsciiString &name, unsigned char enable);
};

extern ScriptActionsInterface *TheScriptActions;

class ScriptEngine : public SubsystemInterface, public Snapshot
{
protected:
	virtual void init();
	virtual void reset();
	virtual void update();
	virtual const char *GetSnapshotName();
	virtual void LoadPostProcess();
	virtual void DoXfer(Xfer &xfer);

private:
	unsigned char m_pad0C[0x16070 - 0x0C];
	Rva0033C9E0FlagMap m_flags;				// +0x16070
	unsigned char m_pad1607C[0x17634 - 0x1607C];
	unsigned char m_flag;					// +0x17634
};

// ?LoadPostProcess@ScriptEngine@@MAEXXZ
void ScriptEngine::LoadPostProcess()
{
	TheScriptActions->slot11(m_flag);
	for (Rva0033C9E0FlagMap::iterator it = m_flags.begin(); it != m_flags.end(); ++it)
		TheScriptActions->slot12((*it).first, (*it).second);
}
