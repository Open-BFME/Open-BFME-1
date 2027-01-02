// cl: -Igame/GameEngine/Source/Common/System -Igame/GameEngine/Include/Common -Igame/Libraries/Source/WWVegas/WWMath -Igame/Libraries/Source/WWVegas/WWLib -Igame/GameEngine/Source/GameClient/System/FXParticleSystem
// The editor's `FXParticleSystem::RGBColorKeyframe` constructor, retail
// 0x0035018, 21 bytes: the frame member cleared first as a bit pattern
// (`and dword ptr [eax + 0Ch], 0`), then blue, green and red each stored from
// an x87 zero, highest offset first.
// `fx_particle_system.h` holds the game target's sibling body, which clears all four
// members through `unsigned int` stores and is 16 bytes at 0x0005C700; the
// editor build mixes one bit-pattern clear with three float stores, so this row
// carries its own layout and body.
namespace FXParticleSystem
{

struct RGBColorKeyframe
{
	RGBColorKeyframe();

	float red;
	float green;
	float blue;
	float frame;
};

RGBColorKeyframe::RGBColorKeyframe()
{
	*(unsigned int *)&frame = 0;
	blue = 0.0f;
	green = 0.0f;
	red = 0.0f;
}

}
