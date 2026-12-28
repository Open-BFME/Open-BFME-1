// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// stlport

#include <bitset>

#include "ascii_string.h"

// The interned empty AsciiString at retail 0x01336E50, defined by
// game/GameEngine/Source/Common/Bfme/Rva00C6DC10StaticInit.cpp.
extern "C" AsciiString __identifier("?TheEmptyString@AsciiString@@2V1@A");
#define Rva01336E50EmptyString __identifier("?TheEmptyString@AsciiString@@2V1@A")

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AudioEventRTS.h
class AudioEventRTS
{
private:
	unsigned char m_data[0x6c];

public:
	AudioEventRTS(const AsciiString &eventName = Rva01336E50EmptyString, int timeOfDay = 0);
	virtual ~AudioEventRTS();
};

#include "../../../../Include/Common/BitFlags/BitFlags.h"

typedef BitFlags<192> KindOfMaskType;

#include "../../../../Include/Common/bfme_module_data_slots.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModuleData
{
public:
	virtual ~UpdateModuleData() {}

private:
	unsigned int m_moduleTagNameKey;

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( UpdateModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( UpdateModuleData )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/StealthDetectorUpdate.h
class StealthDetectorUpdateModuleData : public UpdateModuleData
{
public:
	StealthDetectorUpdateModuleData();

private:
	unsigned int m_updateRate;
	float m_detectionRange;
	bool m_initiallyDisabled;
	AudioEventRTS m_pingSound;
	AudioEventRTS m_loudPingSound;
	const void *m_IRBeaconParticleSysTmpl;
	const void *m_IRParticleSysTmpl;
	const void *m_IRBrightParticleSysTmpl;
	const void *m_IRGridParticleSysTmpl;
	AsciiString m_IRParticleSysBone;
	KindOfMaskType m_extraDetectKindof;
	KindOfMaskType m_extraDetectKindofNot;
	bool m_canDetectWhileGarrisoned;
	bool m_canDetectWhileTransported;
	bool m_canDetectWhileContained;
};

// ??0StealthDetectorUpdateModuleData@@QAE@XZ
StealthDetectorUpdateModuleData::StealthDetectorUpdateModuleData()
{
	m_updateRate = 1;
	m_detectionRange = 0.0f;
	m_initiallyDisabled = false;
	m_IRBeaconParticleSysTmpl = 0;
	m_IRParticleSysTmpl = 0;
	m_IRBrightParticleSysTmpl = 0;
	m_IRGridParticleSysTmpl = 0;
	m_extraDetectKindof.clear();
	m_extraDetectKindofNot.clear();
	m_canDetectWhileGarrisoned = false;
	m_canDetectWhileTransported = false;
	m_canDetectWhileContained = false;
}
