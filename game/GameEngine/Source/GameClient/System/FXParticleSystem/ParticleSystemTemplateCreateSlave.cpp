// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc

class AsciiString
{
public:
	bool isEmpty() const
	{
		return m_data == 0 || *(const unsigned short *)((const char *)m_data + 4) == 0;
	}

	void *m_data;
};

#include "../../../../../Libraries/Source/templates/templates_trackingptr.h"

namespace FXParticleSystem
{
class ParticleSystem
{
public:
	unsigned char m_unreconstructed00[ 0x98 ];
	TrackingPtr<ParticleSystem> *m_firstTrackingPtr;
	TrackingPtr<ParticleSystem> *m_lastTrackingPtr;
};
}

// Retail calls these functions here instead of expanding them.
template <> TrackingPtr<FXParticleSystem::ParticleSystem>::~TrackingPtr() throw();
template <> TrackingPtr<FXParticleSystem::ParticleSystem> &TrackingPtr<FXParticleSystem::ParticleSystem>::operator=( const TrackingPtr<FXParticleSystem::ParticleSystem> & ) throw();

// Retail's global at 0x012F64BC is ParticleSystemManager *TheParticleSystemManager
// in the global namespace, so the manager view below is cast to it at the use.
class ParticleSystemManager;

class ParticleSystemHandle : public TrackingPtr<FXParticleSystem::ParticleSystem>
{
};

extern ParticleSystemManager *TheParticleSystemManager;

namespace FXParticleSystem {

class ParticleSystemTemplate;

class TemplateMap
{
public:
	struct Node { void *unused0; void *unused1; ParticleSystemTemplate *value; };
	Node *find(const AsciiString *name);
};

class ParticleSystemManager
{
public:
	ParticleSystemHandle createParticleSystem(const ParticleSystemTemplate *sysTemplate, bool createSlaves) throw();

	unsigned char m_pad[0x9c];
	TemplateMap m_templates;
};

class ParticleSystemTemplate
{
public:
	TrackingPtr<ParticleSystem> createSlaveSystem(bool createSlaves) const;

private:
	virtual ~ParticleSystemTemplate();
	unsigned char m_pad0[0x64];
	AsciiString m_slaveSystemName;
	unsigned char m_pad1[0x30];
	mutable ParticleSystemTemplate *m_slaveTemplate;
};

TrackingPtr<ParticleSystem> ParticleSystemTemplate::createSlaveSystem(bool createSlaves) const
{
	TrackingPtr<ParticleSystem> slave;
	if (m_slaveTemplate == 0)
	{
		void *nameData = m_slaveSystemName.m_data;
		unsigned int slaveSystemNameAddress = (unsigned int)this + 0x68;
		if (nameData != 0 && *(const unsigned short *)((const char *)nameData + 4) != 0)
		{
			ParticleSystemTemplate *resolvedTemplate = 0;
			ParticleSystemManager *manager = (ParticleSystemManager *)TheParticleSystemManager;
			TemplateMap *templates = &manager->m_templates;
			TemplateMap::Node *node = templates->find((const AsciiString *)slaveSystemNameAddress);
			if (node)
				resolvedTemplate = node->value;
			m_slaveTemplate = resolvedTemplate;
			if (m_slaveTemplate)
				slave = ((ParticleSystemManager *)TheParticleSystemManager)->createParticleSystem(m_slaveTemplate, createSlaves);
		}
	}
	return slave;
}

}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?createParticleSystem@ParticleSystemManager@FXParticleSystem@@QAE?AVParticleSystemHandle@@PBVParticleSystemTemplate@2@_N@Z=?make@Rva005C3A30@@QAE?AUBfmeVec3@@PAX0@Z")
#pragma comment(linker, "/alternatename:?find@TemplateMap@FXParticleSystem@@QAEPAUNode@12@PBVAsciiString@@@Z=??$_M_find@VAsciiString@@@?$hashtable@U?$pair@$$CBVAsciiString@@PAVParticleSystemTemplate@@@_STL@@VAsciiString@@U?$hash@VAsciiString@@@rts@@U?$_Select1st@U?$pair@$$CBVAsciiString@@PAVParticleSystemTemplate@@@_STL@@@2@U?$equal_to@VAsciiString@@@2@V?$allocator@U?$pair@$$CBVAsciiString@@PAVParticleSystemTemplate@@@_STL@@@2@@_STL@@ABEPAU?$_Hashtable_node@U?$pair@$$CBVAsciiString@@PAVParticleSystemTemplate@@@_STL@@@1@ABVAsciiString@@@Z")
