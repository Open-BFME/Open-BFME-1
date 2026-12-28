
struct BfmeThing174
{
	unsigned char pad[0x50c];
	int m_val50C;
	int toInt(int dummy);
};

int BfmeThing174::toInt(int dummy)
{
	return (int)(float)m_val50C;
}

struct BfmeArg171
{
	unsigned char pad[0x10];
	float f10;
};

struct WeaponTemplate
{
	unsigned char pad[0x500];
	int m_preAttackDelay;
	int scaleToInt(BfmeArg171 *arg);
};

int WeaponTemplate::scaleToInt(BfmeArg171 *arg)
{
	return (int)((float)m_preAttackDelay * arg->f10);
}

class BfmeFinderD02
{
public:
	int find(int val);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0002b81e@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?find@BfmeFinderD02@@QAEHH@Z=?j_0002b81e@@YAXXZ")
};

struct BfmeThingD02
{
	unsigned char m_pad[0x8];
	int m_val8;
	bool contains(BfmeFinderD02 *finder);
};

bool BfmeThingD02::contains(BfmeFinderD02 *finder)
{
	return finder->find(m_val8) == 1;
}

class DynamicPortalBehaviour
{
public:
	void createWaypoints();
};

struct BfmeSub4_9BB
{
	unsigned char pad[0xc4];
	char m_flagC4;
};

struct BfmeThing9BB
{
	unsigned char pad[4];
	BfmeSub4_9BB *m_sub4;
	unsigned char pad2[0x34];
	char m_flag3C;
	char m_flag3D;
	void checkAndRun();
};

void BfmeThing9BB::checkAndRun()
{
	if (!m_flag3D) {
		if (m_sub4->m_flagC4 || m_flag3C)
			((DynamicPortalBehaviour*)this)->createWaypoints();
	}
}

class BfmeObjEB2
{
public:
	void trigger(int a, int b);
	// Nothing defines this name; its pin is the five-byte ILT ?j_00014506@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?trigger@BfmeObjEB2@@QAEXHH@Z=?j_00014506@@YAXXZ")
};

extern "C" void __identifier("?findObjectByID@GameLogic@@QAEPAVObject@@H@Z")() throw(...);
class BfmeMgrEB2
{
public:
	__forceinline BfmeObjEB2*find(int id)
	{
		union { void (*symbol)(); BfmeObjEB2* (BfmeMgrEB2::*member)(int); } call;
		call.symbol = &__identifier("?findObjectByID@GameLogic@@QAEPAVObject@@H@Z");
		return (this->*call.member)(id);
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001f253@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
};

class GameLogic;
extern GameLogic *TheGameLogic;

struct BfmeSubEB2
{
	unsigned char m_pad[0x7c];
	int m_id;
};

struct BfmeThingEB2
{
	unsigned char m_pad[0x8];
	BfmeSubEB2 *m_sub;
	void doTrigger();
};

void BfmeThingEB2::doTrigger()
{
	if (m_sub) {
		BfmeObjEB2 *obj = ((BfmeMgrEB2 *)TheGameLogic)->find(m_sub->m_id);
		if (obj)
			obj->trigger(8, 0x16);
	}
}

class BfmeSubHelperCAB
{
public:
	int checkState(void *a, void *b, void *c);
	// Nothing defines this name; its pin is the five-byte ILT ?j_00034c93@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?checkState@BfmeSubHelperCAB@@QAEHPAX00@Z=?getAbleToAttackSpecificObject@Object@@QBE?AW4CanAttackResult@@W4AbleToAttackType@@PBV1@W4CommandSourceType@@@Z")
};

struct BfmeThingCAB
{
	unsigned char m_pad[0x8];
	BfmeSubHelperCAB *m_helper;
	void *m_argC;
	void *m_attackType;
	bool isMatch(void *param);
};

bool BfmeThingCAB::isMatch(void *param)
{
	int res = m_helper->checkState(m_attackType, param, m_argC);
	if (res == 3 || res == 2)
		return true;
	return false;
}

struct BfmeItemE63
{
	unsigned char pad[0x14];
	void *m_p14;
	unsigned char pad2[0x24 - 0x18];
	char m_flag24;
	bool checkValid();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0004b015@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?checkValid@BfmeItemE63@@QAE_NXZ=?j_0004b015@@YAXXZ")
};

BfmeItemE63* __cdecl bfmeFindItemE63(int id);
// Nothing defines this name; its pin is the ILT ?j_0000e6e7@@YAXXZ.
#pragma comment(linker, "/alternatename:?bfmeFindItemE63@@YAPAUBfmeItemE63@@H@Z=?j_0000e6e7@@YAXXZ")

struct BfmeThingE63
{
	unsigned char pad[8];
	int m_id;
	bool isValid();
};

bool BfmeThingE63::isValid()
{
	int id = m_id;
	BfmeItemE63 *item = bfmeFindItemE63(id);
	if (item && item->m_p14 && !item->m_flag24 && item->checkValid())
		return true;
	return false;
}
