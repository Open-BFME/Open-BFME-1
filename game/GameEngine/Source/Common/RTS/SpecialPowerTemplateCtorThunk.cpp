// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// readable body of ??0SpecialPowerTemplate@@: game/GameEngine/Source/Common/RTS/SpecialPower.cpp
// Open-BFME5: lift MASM dump to standalone C++ thunk.

#include "ascii_string.h"

extern const AsciiString Rva01336E50EmptyString;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AudioEventRTS.h
class AudioEventRTS
{
private:
	unsigned char m_data[0x6c];

public:
	AudioEventRTS(void *allocator = (void *)&Rva01336E50EmptyString, int zero = 0);
	virtual ~AudioEventRTS();
};

extern "C" const int __identifier("??_7Overridable@@6B@")[];
extern "C" const int __identifier("??_7SpecialPowerTemplate@@6B@")[];

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Overridable.h
class Overridable
{
protected:
	__forceinline Overridable() : m_nextOverride(0), m_isOverride(false) {}
	__forceinline Overridable(void *vptr) : m_nextOverride(0), m_isOverride(false) { m_vptr = vptr; }
	inline ~Overridable()
	{
		m_vptr = const_cast<int *>(__identifier("??_7Overridable@@6B@"));
	}

	void *m_vptr;
	Overridable *m_nextOverride;
	bool m_isOverride;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/SpecialPower.h
class SpecialPowerTemplate : public Overridable
{
public:
	SpecialPowerTemplate();

private:
	AsciiString m_name;
	int m_id;
	int m_type;
	int m_reloadTime;
	int m_requiredScience;
	int m_academyClassificationType;
	AudioEventRTS m_initiateSound;
	AudioEventRTS m_initiateAtLocationSound;
	int m_detectionTime;
	int m_viewObjectDuration;
	float m_viewObjectRange;
	float m_radiusCursorRadius;
	bool m_publicTimer;
	bool m_sharedNSync;
	bool m_shortcutPower;
	AsciiString m_tail;
};

// ??0SpecialPowerTemplate@@QAE@XZ
SpecialPowerTemplate::SpecialPowerTemplate()
	: Overridable(const_cast<int *>(__identifier("??_7SpecialPowerTemplate@@6B@")))
{
	m_id = 0;
	m_type = 0;
	m_reloadTime = 0;
	m_requiredScience = -1;
	m_academyClassificationType = 0;
	m_publicTimer = false;
	m_detectionTime = 50;
	m_sharedNSync = false;
	m_viewObjectDuration = 0;
	m_viewObjectRange = 0.0f;
	m_radiusCursorRadius = 0.0f;
}
