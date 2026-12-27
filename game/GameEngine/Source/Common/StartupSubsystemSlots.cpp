// cl: /DNDEBUG /MD /O2 /EHsc

// init, reset and update of three subsystems GameEngine::init builds in
// place. The vtable each one installs holds these bodies in slots 1, 4 and 5,
// where SubsystemInterface declares the three. The classes keep the names
// GameEngineInit.cpp uses; only the slots defined here are declared.

class Rva0036B6B0OwnedPointerCollection { public: void clearOwnedRecords(); };
void bfmeGo1016T(void);

#define STARTUP_SUBSYSTEM( NAME )                                          \
	class NAME                                                             \
	{                                                                      \
	public:                                                                \
		virtual void init();                                                \
		virtual void reset();                                               \
		virtual void update();                                              \
	};

STARTUP_SUBSYSTEM( Rva01075FC4Subsystem )	// ThePlayerAITypeSet
STARTUP_SUBSYSTEM( Rva01075F6CSubsystem )	// TheAttributeModifierStore
STARTUP_SUBSYSTEM( Rva01075D24Subsystem )	// TheHouseColorSystem

void Rva01075FC4Subsystem::init() {}
void Rva01075FC4Subsystem::reset() {}
void Rva01075FC4Subsystem::update() {}

void Rva01075F6CSubsystem::init()
{
	reinterpret_cast<Rva0036B6B0OwnedPointerCollection *>(this)->clearOwnedRecords();
}
void Rva01075F6CSubsystem::reset() {}
void Rva01075F6CSubsystem::update() {}

void Rva01075D24Subsystem::init()
{
	bfmeGo1016T();
}
void Rva01075D24Subsystem::reset() {}
void Rva01075D24Subsystem::update() {}

