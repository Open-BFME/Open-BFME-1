// cl: /O2 /Ob0

extern "C" void __identifier("??_GGen_dtor_003a58b0@@UAEPAXI@Z")();
extern "C" void __identifier("?Rva003A54D0Noop@@YAXXZ")();
extern "C" void __identifier("?GetSnapshotName@LivingWorldArmy@@UAEPBDXZ")();
extern "C" void __identifier("?xfer@Rva003A5A10@@QAEXPAVRva003A5A10XferView@@@Z")();

// Retail VA010EC738: four existing ILT entries (vtable_lookup.py), the vftable installed by
// the 0x003A5450 constructor and the 0x003A5670 destructor.
void *g_OwnerBaseVftable[4] = {
	reinterpret_cast<void *>(&__identifier("??_GGen_dtor_003a58b0@@UAEPAXI@Z")),
	reinterpret_cast<void *>(&__identifier("?Rva003A54D0Noop@@YAXXZ")),
	reinterpret_cast<void *>(&__identifier("?GetSnapshotName@LivingWorldArmy@@UAEPBDXZ")),
	reinterpret_cast<void *>(&__identifier("?xfer@Rva003A5A10@@QAEXPAVRva003A5A10XferView@@@Z")),
};

class Rva003A5450
{
	void *m_00;
	int m_04;
	int m_08;
	int m_0C;
	int m_10;
	int m_14;
	int m_18;
	char m_1C;
	char m_1D;
	char m_1E;
	char m_1F;
	int m_20;
	int m_24;
	int m_28;
	int m_2C;
	int m_30;
	int m_34;
	char m_38;
	int m_3C;
	int m_40;
	char m_44;
	int m_48;
	int m_4C;
	int m_50;

public:
	Rva003A5450();
};

Rva003A5450::Rva003A5450()
{
	m_00 = g_OwnerBaseVftable;
	m_04 = 0;
	m_08 = 0;
	m_0C = 0;
	m_10 = 0;
	m_14 = 0;
	m_18 = 0;
	m_1C = 0;
	m_1D = 0;
	m_1E = 0;
	m_1F = 0;
	m_24 = 1;
	m_28 = 0;
	m_2C = 0;
	m_30 = 0;
	m_34 = 0;
	m_38 = 0;
	m_3C = 2;
	m_40 = 0;
	m_44 = 0;
	m_48 = 0;
	m_4C = 0;
	m_50 = 0;
	m_20 = 0x3F2AAAAB;
}
