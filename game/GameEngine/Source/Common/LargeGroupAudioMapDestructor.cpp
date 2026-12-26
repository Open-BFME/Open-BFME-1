// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /DBFME_STLP_NODE_ALLOC /Igame/Libraries/Source/WWVegas/WWLib
// stlport

#include <vector>

class SoundKeyPair
{
public:
	~SoundKeyPair();
};

#include "ascii_string.h"

class BfmeSinkVUH
{
public:
	virtual ~BfmeSinkVUH();
};

class BfmeBaseVUH
{
public:
	virtual ~BfmeBaseVUH()
	{
		if (m_owner)
			delete m_owner;
		m_owner = 0;
	}

	BfmeSinkVUH *m_owner;
	unsigned char m_isOverride;
	unsigned char m_padding09[3];
};

class LargeGroupAudioMap : public BfmeBaseVUH
{
public:
	virtual ~LargeGroupAudioMap();

private:
	unsigned char m_padding0c[8];
	AsciiString m_soundName;
	_STL::vector<SoundKeyPair *> m_sound;
};

// ??1LargeGroupAudioMap@@UAE@XZ
LargeGroupAudioMap::~LargeGroupAudioMap()
{
	SoundKeyPair **it = m_sound.begin();
	SoundKeyPair **end = m_sound.end();
	while (it != end)
	{
		SoundKeyPair *pair = *it;
		if (pair)
		{
			pair->~SoundKeyPair();
			operator delete(pair);
		}
		++it;
		end = m_sound.end();
	}
}
