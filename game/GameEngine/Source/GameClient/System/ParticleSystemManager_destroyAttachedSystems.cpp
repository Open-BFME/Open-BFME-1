// cl: /DNDEBUG /MD /EHsc
// Open-BFME: ParticleSystemManager::destroyAttachedSystems, retail
// 0x005C3C80 (299 bytes).

typedef unsigned int ObjectID;

class ParticleSystem;
struct BfmeParticleSystemNode;

#include "../../../../Libraries/Source/templates/templates_trackingptr.h"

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

class BfmeParticleSystemHandle : public TrackingPtr<FXParticleSystem::ParticleSystem>
{
public:
	BfmeParticleSystemHandle(const BfmeParticleSystemNode *node);
	operator bool() const { return m_obj != 0; }
	ParticleSystem *operator->() const { return (ParticleSystem *)m_obj; }
};

class ParticleSystem
{
public:
	void destroy();
	ObjectID getAttachedObject() const { return m_attachedToObjectID; }

	unsigned char m_unmodelled_000[0x98];
	BfmeParticleSystemHandle *m_firstHandle;
	BfmeParticleSystemHandle *m_lastHandle;
	unsigned char m_unmodelled_0A0[0x18];
	ObjectID m_attachedToObjectID;
};

struct BfmeParticleSystemNode
{
	BfmeParticleSystemNode *m_next;
	BfmeParticleSystemNode *m_previous;
	BfmeParticleSystemHandle m_value;
};

// ??0BfmeParticleSystemHandle@@QAE@PBUBfmeParticleSystemNode@@@Z absent-from-retail
inline BfmeParticleSystemHandle::BfmeParticleSystemHandle(
	const BfmeParticleSystemNode *node)
	: TrackingPtr<FXParticleSystem::ParticleSystem>(node->m_value)
{
}

class BfmeParticleSystemIterator
{
public:
	BfmeParticleSystemIterator(BfmeParticleSystemNode *node) : m_node(node) { }
	BfmeParticleSystemHandle &operator*() const { return m_node->m_value; }
	BfmeParticleSystemIterator operator++(int)
	{
		BfmeParticleSystemIterator old(*this);
		m_node = m_node->m_next;
		return old;
	}

	BfmeParticleSystemNode *m_node;
};

class BfmeParticleSystemList
{
	friend class ParticleSystemManager;
	BfmeParticleSystemNode *m_node;
};

class Object
{
public:
	ObjectID getID() const { return m_id; }

private:
	unsigned char m_unmodelled_000[0x74];
	ObjectID m_id;
};

class ParticleSystemManager
{
public:
	void destroyAttachedSystems(Object *obj);

private:
	unsigned char m_unmodelled_000[0x80];
	BfmeParticleSystemList m_systems;
};

// ?destroyAttachedSystems@ParticleSystemManager@@QAEXPAVObject@@@Z
void ParticleSystemManager::destroyAttachedSystems(Object *obj)
{
	if (obj == 0)
		return;

	BfmeParticleSystemIterator it(m_systems.m_node->m_next);
	while (it.m_node != m_systems.m_node)
	{
		BfmeParticleSystemNode *current = it.m_node;
		it++;
		BfmeParticleSystemHandle system(current);
		if (!system)
			continue;

		if (system->getAttachedObject() == obj->getID())
			system->destroy();
	}
}
