// cl: /DNDEBUG /MD /EHsc

// The interleaved stores at 8/0x14, 0xc/0x18 and 0x10/0x1c are one unrolled
// loop over two parallel three-element float arrays, not six separate members:
// retail alternates between them, which is what a single loop body produces.
// 0x7f7fffff is FLT_MAX.

extern "C" const int __identifier("??_7ModuleData@@6B@")[];
extern "C" const int __identifier("??_7ClickReactionBehaviorModuleData@@6B@")[];

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class ModuleData
{
public:
	void *m_vptr;

	int m_moduleTagNameKey;
};

class ClickReactionBehaviorModuleData : public ModuleData
{
public:
	ClickReactionBehaviorModuleData();

	float m_min[3];							///< 0x08
	float m_max[3];							///< 0x14
	bool m_flag20;							///< 0x20
	bool m_flag21;							///< 0x21
};

// ??0ClickReactionBehaviorModuleData@@QAE@XZ
ClickReactionBehaviorModuleData::ClickReactionBehaviorModuleData()
{
	m_vptr = const_cast<int *>(__identifier("??_7ClickReactionBehaviorModuleData@@6B@"));
	m_flag20 = false;
	m_flag21 = false;

	for (int i = 0; i < 3; i++)
	{
		m_min[i] = 0.0f;
		m_max[i] = 3.402823466e+38F;
	}
}
