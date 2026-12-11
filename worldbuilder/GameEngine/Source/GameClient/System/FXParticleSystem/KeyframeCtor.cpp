// cl: -Igame/GameEngine/Source/Common/System -Igame/GameEngine/Include/Common -Igame/Libraries/Source/WWVegas/WWMath -Igame/Libraries/Source/WWVegas/WWLib -Igame/GameEngine/Source/GameClient/System/FXParticleSystem
// The editor's `FXParticleSystem::Keyframe` constructor, retail 0x0034FF4:
//   mov  eax, ecx
//   fldz
//   and  dword ptr [eax + 4], 0
//   fstp dword ptr [eax]
//   ret
// eleven bytes. `fx_particle_system.h` cannot be included for this row: its
// `Keyframe::Keyframe` body zeroes both members through `unsigned int` stores,
// which is the game target's 16-byte 0x0005C6C0 body, not the editor's. The
// editor build clears the value as a bit pattern (`and`, one byte of encoding
// cheaper than a `fldz`/`fstp` pair) and stores the frame from the x87 zero, so
// the divergence is written out here as the frozen member layout plus the two
// stores that produce it.
namespace FXParticleSystem
{

struct Keyframe
{
	Keyframe();

	float frame;
	float value;
};

Keyframe::Keyframe()
{
	frame = 0.0f;
	*(unsigned int *)&value = 0;
}

}
