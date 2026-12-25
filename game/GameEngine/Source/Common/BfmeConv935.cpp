// Open-BFME5 conversions.

class BfmeGlob935A
{
public:
	void bfmeCall935A();
};

// retail reads the audio manager singleton (0x012ED668) here; see
// game/GameEngine/Source/Common/Audio/GameAudio.cpp for the definition.
class AudioManager;
extern AudioManager *TheAudio;

void __stdcall bfmeGo935A(void *a)
{
	BfmeGlob935A *g = (BfmeGlob935A *)TheAudio;
	if (g)
		g->bfmeCall935A();
}

class BfmeSub935B
{
public:
	char bfmeTail935B();
};

class BfmeThing935B
{
public:
	char bfmeGo935B();
	char m_bfmePad[0xc];
	char m_bfmeFlag;
};

char BfmeThing935B::bfmeGo935B()
{
	if (!m_bfmeFlag)
		return 0;
	return ((BfmeSub935B *)((char *)this + 0x58))->bfmeTail935B();
}

struct BfmeObj935C
{
	char m_bfmePad[0x26c];
	char m_bfmeFlag;
};

class BfmeAptScreenLanLobby;
extern BfmeAptScreenLanLobby *g_rva012F4998LanLobby;
void bfmeTail935C(void);

void bfmeGo935C(void)
{
	BfmeObj935C *p = reinterpret_cast<BfmeObj935C * &>(g_rva012F4998LanLobby);
	if (p) {
		p->m_bfmeFlag = 1;
		return;
	}
	bfmeTail935C();
}

class BfmeSub935E
{
public:
	void bfmeCall935E(void *a);
};

class BfmeThing935E
{
public:
	void bfmeGo935E(void *a, void *b);
};

void BfmeThing935E::bfmeGo935E(void *a, void *b)
{
	((BfmeSub935E *)((char *)this + 0x9c))->bfmeCall935E(a);
}

class BfmeSub935F
{
public:
	void bfmeCall935F(void **a);
};

class BfmeThing935F
{
public:
	void bfmeGo935F(void *a);
};

void BfmeThing935F::bfmeGo935F(void *a)
{
	((BfmeSub935F *)((char *)this + 0x6e0))->bfmeCall935F(&a);
}

void __stdcall bfmeCall935G(void *a, int b, int c, int d);

void __stdcall bfmeGo935G(void *a)
{
	bfmeCall935G(a, 0, 0, 1);
}

class BfmeObj935H
{
public:
	void bfmeTail935H();
};

class BfmeThing935H
{
public:
	void bfmeGo935H();
	BfmeObj935H *m_bfmeP;
};

void BfmeThing935H::bfmeGo935H()
{
	BfmeObj935H *o = m_bfmeP;
	int d = *(int *)(*(char **)o + 4);
	unsigned int bits = *(unsigned int *)((char *)o + d + 4);
	if (bits & 0x2000)
		o->bfmeTail935H();
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?bfmeCall935A@BfmeGlob935A@@QAEXXZ=?Rva006B61C0Pump@MilesAudioManager@@QAEXXZ")
#pragma comment(linker, "/alternatename:?bfmeTail935B@BfmeSub935B@@QAEDXZ=?isLocalPlayer@LANGameSlot@@QBE_NXZ")
#pragma comment(linker, "/alternatename:?bfmeTail935C@@YAXXZ=?lanUpdateSlotList004CAF70@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeCall935E@BfmeSub935E@@QAEXPAX@Z=??$_M_find@VAsciiString@@@?$hashtable@U?$pair@$$CBVAsciiString@@PAVParticleSystemTemplate@@@_STL@@VAsciiString@@U?$hash@VAsciiString@@@rts@@U?$_Select1st@U?$pair@$$CBVAsciiString@@PAVParticleSystemTemplate@@@_STL@@@2@U?$equal_to@VAsciiString@@@2@V?$allocator@U?$pair@$$CBVAsciiString@@PAVParticleSystemTemplate@@@_STL@@@2@@_STL@@ABEPAU?$_Hashtable_node@U?$pair@$$CBVAsciiString@@PAVParticleSystemTemplate@@@_STL@@@1@ABVAsciiString@@@Z")
#pragma comment(linker, "/alternatename:?bfmeCall935F@BfmeSub935F@@QAEXPAPAX@Z=?erase@?$_Rb_tree@HU?$pair@$$CBHUGen_t_00625fe0_p12cd@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_00625fe0_p12cd@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_00625fe0_p12cd@@@_STL@@@2@@_STL@@QAEIABH@Z")
#pragma comment(linker, "/alternatename:?bfmeCall935G@@YGXPAXHHH@Z=?rva006B9500@AudioManager@@QAEIPBVAudioEventRTS@@HHH@Z")
#pragma comment(linker, "/alternatename:?bfmeTail935H@BfmeObj935H@@QAEXXZ=?bfmeApplyVLN@BfmeOwnVLN@@QAEPAV1@XZ")
