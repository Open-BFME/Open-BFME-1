// cl: -Igame/GameEngine/Source/Common/System -Igame/GameEngine/Include/Common -Igame/Libraries/Source/WWVegas/WWMath -Igame/Libraries/Source/WWVegas/WWLib -Igame/GameEngine/Source/GameClient/System/FXParticleSystem
// The editor's `RandomAlphaKeyframe` constructor, retail 0x0035049, 44 bytes.
// `RandomAlphaKeyframe` is `{ GameClientRandomVariable var; float frame; }` and
// `GameClientRandomVariable` is `{ unsigned int type; float low; float high; }`,
// twelve bytes, so `frame` lands at +0Ch.
//
// Retail zeroes the twelve bytes of `var` first — type as a bit pattern
// (`and dword ptr [esi], 0`), low and high from an x87 zero — then calls
// `?setRange@GameClientRandomVariable@@QAEXMMW4DistributionType@1@@Z(0.0f, 0.0f, 1)`,
// then clears `frame` as a bit pattern. The header's inline body
// (`var.setRange(...); frame = 0.0f;`) cannot produce that: it has no
// pre-call zeroing and `frame = 0.0f` is an x87 store, 32 bytes instead of 44.
// `setRange` is only declared, so the call relocates to the image's export.
class GameClientRandomVariable
{
public:
	enum DistributionType { UNIFORM = 1 };
	void setRange(float low, float high, DistributionType type);

private:
	unsigned int m_type;
	float m_low;
	float m_high;
};

namespace FXParticleSystem
{

struct RandomAlphaKeyframe
{
	RandomAlphaKeyframe();

	GameClientRandomVariable var;
	float frame;
};

RandomAlphaKeyframe::RandomAlphaKeyframe()
{
	*(unsigned int *)this = 0;
	((float *)this)[1] = 0.0f;
	((float *)this)[2] = 0.0f;
	var.setRange(0.0f, 0.0f, GameClientRandomVariable::UNIFORM);
	*(unsigned int *)&frame = 0;
}

}
