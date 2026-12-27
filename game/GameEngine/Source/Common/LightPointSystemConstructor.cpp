// cl: /DNDEBUG /MD /GX- /O2 /Ob2

// LightPointSystem's constructor (0x0039C160). GameEngine::init registers the
// object as TheLightPointSystem. The destructor and the vtable are matched under
// the address-derived class of Bfme5UnwoundClearDtor.cpp; neither class here is
// polymorphic, so the constructor stores that vtable by its recorded name.
// Volatile stores keep the vtable store ahead of the vector fields.

class SubsystemInterface
{
public:
	SubsystemInterface();

protected:
	void *m_vtable;

private:
	unsigned int m_name;
};

extern "C" char __identifier("??_7Gen_0039C6D0@@6B@");

class LightPointSystem : public SubsystemInterface
{
public:
	LightPointSystem();

private:
	void *m_first;		// +0x08: the vector of levels
	void *m_last;
	void *m_end;
};

// ??0LightPointSystem@@QAE@XZ
LightPointSystem::LightPointSystem()
{
	*reinterpret_cast<char *volatile *>(this) = &__identifier("??_7Gen_0039C6D0@@6B@");
	*reinterpret_cast<void *volatile *>(&m_first) = 0;
	*reinterpret_cast<void *volatile *>(&m_last) = 0;
	*reinterpret_cast<void *volatile *>(&m_end) = 0;
}
