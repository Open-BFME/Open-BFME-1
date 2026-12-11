// cl: -Igame/GameEngine/Source/Common/System -Igame/GameEngine/Include/Common -Igame/Libraries/Source/WWVegas/WWMath -Igame/Libraries/Source/WWVegas/WWLib -Igame/GameEngine/Source/GameClient/System/FXParticleSystem
// The editor's `Snapshot` copy constructor, retail 0x00014E29: `mov eax, ecx`,
// `mov dword ptr [eax], ??_7Snapshot@@6B@`, `ret 4` — eleven bytes that copy
// nothing but the vtable pointer. `Snapshot` is the FX-particle snapshot base
// (the default ctor at 0x00014E17 already lands out of
// `fx_particle_system.cpp`), and the game target rows the same body from
// `GeometryInfoCopyConstructor.cpp`, whose `// cl:` line carries game-only
// flags the editor profiles refuse; this unit therefore carries the body and
// only `-I` flags, names retail's exported vtable data directly, and defines
// nothing but the claimed `PROC`.
extern "C" const char __identifier("??_7Snapshot@@6B@")[];

class __declspec(novtable) Snapshot
{
public:
	Snapshot(const Snapshot &that);

private:
	unsigned int m_v0;
};

Snapshot::Snapshot(const Snapshot &that)
{
	*(volatile unsigned int *)&m_v0 = (unsigned int)__identifier("??_7Snapshot@@6B@");
}
