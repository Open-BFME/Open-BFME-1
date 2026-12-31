extern "C" void __identifier("?bfmeSetSize@BfmeShadowPart@@QAEXMM@Z")() throw(...);
extern "C" void __identifier("?evaluateContextCommand@CommandTranslator@@QAE?AW4Type@GameMessage@@PAVDrawable@@PBVCoord3D@@W4CommandEvaluateType@1@@Z")() throw(...);
// Thirty-six guarded delegates, written from the shape they share.
//
// Each reads one pointer -- a member at a fixed offset, or a global -- and
// tail-jumps to the same call when it is not null. The jump only appears
// because the callee takes exactly the arguments the wrapper was handed; the
// false path falls through to whatever constant the body returns.
//
// Three decoding rules carry the whole family. The ret immediate divided by
// four is the argument count. The width of the constant on the fall-through
// path fixes the return type: xor al,al and mov al,1 are Bool, xor eax,eax,
// or eax,-1 and mov eax,imm are Int, and no constant at all is void. And the
// source of the pointer fixes the calling convention: a member read through
// ecx is a thiscall member, a global read is a free function, __stdcall when
// it has arguments to clean and __cdecl when it has none.

typedef bool Bool;

class Gen_000C9770Target
{
public:
	void bfmeForward(void *a0);		// retail 0x000107D5
};
class Gen_000C9770
{
public:
	void bfmeForward(void *a0);

private:
	char m_bfmeHead[0x220];
	Gen_000C9770Target *m_bfmeImpl;				// +0x220
};
class Gen_000C9B40Target
{
public:
	void bfmeForward(void *a0);		// retail 0x0004AFAC
};
class Gen_000C9B40
{
public:
	void bfmeForward(void *a0);

private:
	char m_bfmeHead[0x67C];
	Gen_000C9B40Target *m_bfmeImpl;				// +0x67C
};
extern "C" void __identifier( "?bfmeGetNumConsecutiveShotsAtVictim@FiringTracker@@QBEHPBVObject@@PBVCoord3D@@@Z" )() throw( ... );
class Gen_001BF950Target
{
public:
	__forceinline int bfmeForward( void * a0, void * a1 )
	{
		union { void (*symbol)(); int (Gen_001BF950Target::*member)( void *, void * ); } call;
		call.symbol = &__identifier( "?bfmeGetNumConsecutiveShotsAtVictim@FiringTracker@@QBEHPBVObject@@PBVCoord3D@@@Z" );
		return (this->*call.member)( a0, a1 );
	}		// retail 0x000044C6
};
class Gen_001BF950
{
public:
	int bfmeForward(void *a0, void *a1);

private:
	char m_bfmeHead[0x1EC];
	Gen_001BF950Target *m_bfmeImpl;				// +0x1EC
};
class Gen_001D5EE0Target
{
public:
	void bfmeForward(void *a0, void *a1);		// retail 0x0002133C
};
class Gen_001D5EE0
{
public:
	void bfmeForward(void *a0, void *a1);

private:
	char m_bfmeHead[0x4];
	Gen_001D5EE0Target *m_bfmeImpl;				// +0x4
};
class Gen_002DDCC0Target
{
public:
	__forceinline void bfmeForward(void * a0, void * a1) { union { void (*raw)(); void (Gen_002DDCC0Target::*call)(void *, void *); } u; u.raw = __identifier("?bfmeSetSize@BfmeShadowPart@@QAEXMM@Z"); (this->*u.call)(a0, a1); }		// retail 0x00022D86
};
class Gen_002DDCC0
{
public:
	void bfmeForward(void *a0, void *a1);

private:
	char m_bfmeHead[0x64];
	Gen_002DDCC0Target *m_bfmeImpl;				// +0x64
};
class Gen_002F1290Target
{
public:
	void bfmeForward(void *a0);		// retail 0x00005E25
};
// Retail 0x012F1028: use the existing data owner; retain the local pointee view.
extern class LivingWorldLogic *TheLivingWorldLogic;			// 0x12f1028
class Gen_003C6340Target
{
public:
	void bfmeForward(void *a0);		// retail 0x0000600F
};
class Gen_003C6340
{
public:
	void bfmeForward(void *a0);

private:
	char m_bfmeHead[0x8];
	Gen_003C6340Target *m_bfmeImpl;				// +0x8
};
extern "C" void __identifier("?dispatchSlot@Rva00409930@@QAEXHE@Z")() throw(...);
class Gen_004125F0Target
{
public:
	__forceinline void bfmeForward(void *a0, void *a1)
	{
		union { void (*symbol)(); void (Gen_004125F0Target::*member)(void *, void *); } call;
		call.symbol = &__identifier("?dispatchSlot@Rva00409930@@QAEXHE@Z");
		(this->*call.member)(a0, a1);
	} // retail 0x0002A8D3
};
class Gen_004125F0
{
public:
	void bfmeForward(void *a0, void *a1);

private:
	char m_bfmeHead[0x3BC];
	Gen_004125F0Target *m_bfmeImpl;				// +0x3BC
};
class Gen_00429F60Target
{
public:
	void bfmeForward(void *a0, void *a1);		// retail 0x00022D86
};
class Gen_00429F60
{
public:
	void bfmeForward(void *a0, void *a1);

private:
	char m_bfmeHead[0xB4];
	Gen_00429F60Target *m_bfmeImpl;				// +0xB4
};
class Gen_0042E700Target
{
public:
	__forceinline int bfmeForward(void * a0, void * a1, void * a2) { union { void (*raw)(); int (Gen_0042E700Target::*call)(void *, void *, void *); } u; u.raw = __identifier("?evaluateContextCommand@CommandTranslator@@QAE?AW4Type@GameMessage@@PAVDrawable@@PBVCoord3D@@W4CommandEvaluateType@1@@Z"); return (this->*u.call)(a0, a1, a2); }		// retail 0x0002282C
};
class Gen_0042E700
{
public:
	int bfmeForward(void *a0, void *a1, void *a2);

private:
	char m_bfmeHead[0xB0];
	Gen_0042E700Target *m_bfmeImpl;				// +0xB0
};
class Gen_0043A570Target
{
public:
	void bfmeForward(void *a0);		// retail 0x0002B526
};
class Gen_0043A570
{
public:
	void bfmeForward(void *a0);

private:
	char m_bfmeHead[0x4];
	Gen_0043A570Target *m_bfmeImpl;				// +0x4
};
extern "C" void __identifier("?rva0048FC90@Rva0048FAC0Owner@@QAEXABVUnicodeString@@H@Z")() throw(...);
extern "C" void __identifier("?bfmeForward@Gen_006C8A60@@QAE_NPAX@Z")() throw(...);
extern "C" void __identifier("?bfmeForward@Gen_006C8870@@QAEXPAX@Z")() throw(...);
extern "C" void __identifier("?removeTree@BaseHeightMapRenderObjClass@@QAEXW4DrawableID@@@Z")() throw(...);
extern "C" void __identifier("?bfmeForward@Gen_006C89D0@@QAEHPAX0@Z")() throw(...);

class Gen_0043BC10Target
{
public:
	__forceinline void bfmeForward(void *a0, void *a1)
	{
		union { void (*symbol)(); void (Gen_0043BC10Target::*member)(void *, void *); } call;
		call.symbol = &__identifier("?rva0048FC90@Rva0048FAC0Owner@@QAEXABVUnicodeString@@H@Z");
		(this->*call.member)(a0, a1);
	}		// retail 0x000198B2
};
class Gen_0043BC10
{
public:
	void bfmeForward(void *a0, void *a1);

private:
	char m_bfmeHead[0x81C];
	Gen_0043BC10Target *m_bfmeImpl;				// +0x81C
};
class Gen_005169E0Target
{
public:
	bool bfmeForward(void *a0);		// retail 0x00024B7C
};
extern Gen_005169E0Target *TheBfmeTarget_005169E0;			// 0x12f7730
extern "C" void __identifier("?bfmeAppend@Gen0060CF90@@QAEXPBURva001E9020Element@@@Z")() throw(...);
class Gen_0060D600Target
{
public:
	__forceinline void bfmeForward(void *a0)
	{
		union { void (*symbol)(); void (Gen_0060D600Target::*member)(void *); } call;
		call.symbol = &__identifier("?bfmeAppend@Gen0060CF90@@QAEXPBURva001E9020Element@@@Z");
		(this->*call.member)(a0);
	} // retail 0x00017544
};
class Gen_0060D600
{
public:
	void bfmeForward(void *a0);

private:
	char m_bfmeHead[0x28C];
	Gen_0060D600Target *m_bfmeImpl;				// +0x28C
};
extern "C" void __identifier("?attachPlayersFromGameInfo@BFMEConnectionManager@@QAEXPAX@Z")() throw(...);
class Gen_00681960Target
{
public:
	__forceinline void bfmeForward( void *a0 )
	{
		union { void (*symbol)(); void (Gen_00681960Target::*member)( void * ); } call;
		call.symbol = &__identifier("?attachPlayersFromGameInfo@BFMEConnectionManager@@QAEXPAX@Z");
		(this->*call.member)( a0 );
	}		// retail 0x0001D1BA
};
class Gen_00681960
{
public:
	void bfmeForward(void *a0);

private:
	char m_bfmeHead[0x8];
	Gen_00681960Target *m_bfmeImpl;				// +0x8
};
extern "C" void __identifier( "?getNumPlayers@ConnectionManager@@QAEHXZ" )() throw( ... );
class Gen_00681B60Target
{
public:
	__forceinline int bfmeForward(  )
	{
		union { void (*symbol)(); int (Gen_00681B60Target::*member)(  ); } call;
		call.symbol = &__identifier( "?getNumPlayers@ConnectionManager@@QAEHXZ" );
		return (this->*call.member)(  );
	}		// retail 0x0000355D
};
class Gen_00681B60
{
public:
	int bfmeForward(void);

private:
	char m_bfmeHead[0x8];
	Gen_00681B60Target *m_bfmeImpl;				// +0x8
};
extern "C" void __identifier( "?getLocalPlayerID@ConnectionManager@@QAEIXZ" )() throw( ... );
class Gen_00681B80Target
{
public:
	__forceinline int bfmeForward(  )
	{
		union { void (*symbol)(); int (Gen_00681B80Target::*member)(  ); } call;
		call.symbol = &__identifier( "?getLocalPlayerID@ConnectionManager@@QAEIXZ" );
		return (this->*call.member)(  );
	}		// retail 0x0004A291
};
class Gen_00681B80
{
public:
	int bfmeForward(void);

private:
	char m_bfmeHead[0x8];
	Gen_00681B80Target *m_bfmeImpl;				// +0x8
};
extern "C" void __identifier( "?isPlayerSlotActive@BFMEConnectionManager@@QAEHH@Z" )() throw( ... );
class Gen_00681DD0Target
{
public:
	__forceinline bool bfmeForward( void * a0 )
	{
		union { void (*symbol)(); bool (Gen_00681DD0Target::*member)( void * ); } call;
		call.symbol = &__identifier( "?isPlayerSlotActive@BFMEConnectionManager@@QAEHH@Z" );
		return (this->*call.member)( a0 );
	}		// retail 0x000486B2
};
class Gen_00681DD0
{
public:
	bool bfmeForward(void *a0);

private:
	char m_bfmeHead[0x8];
	Gen_00681DD0Target *m_bfmeImpl;				// +0x8
};
enum ObjectShroudStatus;
class ShroudManager
{
public:
	class Data;
};
class ShroudManager::Data
{
public:
	ObjectShroudStatus GetShroudedStatus(int playerIndex);	// retail 0x008F8110
};
class Gen_006BC890
{
public:
	void bfmeForward(void *a0);

private:
	char m_bfmeHead[0x7C];
	ShroudManager::Data *m_bfmeImpl;				// +0x7C
};
extern "C" void __identifier( "?isClearLineOfSight@BaseHeightMapRenderObjClass@@QBE_NABUCoord3D@@0@Z" )() throw( ... );
class Gen_006BE210Target
{
public:
	__forceinline bool bfmeForward( void * a0, void * a1 )
	{
		union { void (*symbol)(); bool (Gen_006BE210Target::*member)( void *, void * ); } call;
		call.symbol = &__identifier( "?isClearLineOfSight@BaseHeightMapRenderObjClass@@QBE_NABUCoord3D@@0@Z" );
		return (this->*call.member)( a0, a1 );
	}		// retail 0x00020923
};
// Retail 0x012F7FE0: use the existing data owner; retain the local pointee view.
extern class BaseHeightMapRenderObjClass *TheTerrainRenderObject;			// 0x12f7fe0
class Gen_006C7690Target
{
public:
	void bfmeForward(void *a0);		// retail 0x0000DB11
};
class Gen_006C7690
{
public:
	void bfmeForward(void *a0);

private:
	char m_bfmeHead[0x30B0];
	Gen_006C7690Target *m_bfmeImpl;				// +0x30B0
};
extern "C" void __identifier("?rva006DEE60@Rva006DE5A0LodRenderSlot@@QAEPAURva006DE9B0Target@@PAVDrawable@@PAURva006DE5A0Input@@@Z")() throw(...);
extern "C" void __identifier("?unitMoved@W3DShrubBuffer@@QAEXPAVObject@@@Z")() throw(...);

class Gen_006C8870Target
{
public:
	__forceinline void bfmeForward(void *a0)
	{
		union { void (*symbol)(); void (Gen_006C8870Target::*member)(void *); } call;
		call.symbol = &__identifier("?unitMoved@W3DShrubBuffer@@QAEXPAVObject@@@Z");
		(this->*call.member)(a0);
	}		// retail 0x00014051
};
class Gen_006C8870
{
public:
	void bfmeForward(void *a0);

private:
	char m_bfmeHead[0x3098];
	Gen_006C8870Target *m_bfmeImpl;				// +0x3098
};
class Gen_006C89D0Target
{
public:
	__forceinline int bfmeForward(void *a0, void *a1)
	{
		union { void (*symbol)(); int (Gen_006C89D0Target::*member)(void *, void *); } call;
		call.symbol = &__identifier("?rva006DEE60@Rva006DE5A0LodRenderSlot@@QAEPAURva006DE9B0Target@@PAVDrawable@@PAURva006DE5A0Input@@@Z");
		return (this->*call.member)(a0, a1);
	}		// retail 0x0002E771
};
class Gen_006C89D0
{
public:
	int bfmeForward(void *a0, void *a1);

private:
	char m_bfmeHead[0x30B4];
	Gen_006C89D0Target *m_bfmeImpl;				// +0x30B4
};
class Gen_006C8A60Target
{
public:
	bool bfmeForward(void *a0);		// retail 0x0001F640
};
class Gen_006C8A60
{
public:
	bool bfmeForward(void *a0);

private:
	char m_bfmeHead[0x3094];
	Gen_006C8A60Target *m_bfmeImpl;				// +0x3094
};
class Gen_006C8A80Target
{
public:
	bool bfmeForward(void *a0);		// retail 0x00027B0B
};
class Gen_006C8A80
{
public:
	bool bfmeForward(void *a0);

private:
	char m_bfmeHead[0x3094];
	Gen_006C8A80Target *m_bfmeImpl;				// +0x3094
};
class Gen_006C8C00Target
{
public:
	void bfmeForward(void *a0);		// retail 0x00002257
};
class Gen_006C8C00
{
public:
	void bfmeForward(void *a0);

private:
	char m_bfmeHead[0x30B4];
	Gen_006C8C00Target *m_bfmeImpl;				// +0x30B4
};
class Gen_00730E00Target
{
public:
	__forceinline void bfmeForward(void *a0)
	{
		union { void (*symbol)(); void (Gen_00730E00Target::*member)(void *); } call;
		call.symbol = &__identifier("?removeTree@BaseHeightMapRenderObjClass@@QAEXW4DrawableID@@@Z");
		(this->*call.member)(a0);
	}		// retail 0x0001E597
};
class Gen_00730E00
{
public:
	void bfmeForward(void *a0);

private:
	char m_bfmeHead[0x10];
	Gen_00730E00Target *m_bfmeImpl;				// +0x10
};
class Gen_00730E60Target
{
public:
	__forceinline int bfmeForward(void *a0, void *a1)
	{
		union { void (*symbol)(); int (Gen_00730E60Target::*member)(void *, void *); } call;
		call.symbol = &__identifier("?bfmeForward@Gen_006C89D0@@QAEHPAX0@Z");
		return (this->*call.member)(a0, a1);
	}		// retail 0x0001847B
};
class Gen_00730E60
{
public:
	int bfmeForward(void *a0, void *a1);

private:
	char m_bfmeHead[0x10];
	Gen_00730E60Target *m_bfmeImpl;				// +0x10
};
class Gen_00730F10Target
{
public:
	__forceinline bool bfmeForward(void *a0)
	{
		union { void (*symbol)(); bool (Gen_00730F10Target::*member)(void *); } call;
		call.symbol = &__identifier("?bfmeForward@Gen_006C8A60@@QAE_NPAX@Z");
		return (this->*call.member)(a0);
	}		// retail 0x000164FF
};
class Gen_00730F10
{
public:
	bool bfmeForward(void *a0);

private:
	char m_bfmeHead[0x10];
	Gen_00730F10Target *m_bfmeImpl;				// +0x10
};
class Gen_00730F50Target
{
public:
	__forceinline void bfmeForward(void *a0)
	{
		union { void (*symbol)(); void (Gen_00730F50Target::*member)(void *); } call;
		call.symbol = &__identifier("?bfmeForward@Gen_006C8870@@QAEXPAX@Z");
		(this->*call.member)(a0);
	}		// retail 0x00047604
};
class Gen_00730F50
{
public:
	void bfmeForward(void *a0);

private:
	char m_bfmeHead[0x10];
	Gen_00730F50Target *m_bfmeImpl;				// +0x10
};
extern "C" void __identifier( "?bfmeSetABK@BfmeColourABK@@QAEXH@Z" )() throw( ... );
class Gen_0075BE40Target
{
public:
	__forceinline void bfmeForward( void * a0 )
	{
		union { void (*symbol)(); void (Gen_0075BE40Target::*member)( void * ); } call;
		call.symbol = &__identifier( "?bfmeSetABK@BfmeColourABK@@QAEXH@Z" );
		(this->*call.member)( a0 );
	}		// retail 0x0002B526
};
class Gen_0075BE40
{
public:
	void bfmeForward(void *a0);

private:
	char m_bfmeHead[0x17C];
	Gen_0075BE40Target *m_bfmeImpl;				// +0x17C
};
class Gen_0094BFA0Target
{
public:
	void bfmeForward(void);		// retail 0x009EB7A0
};
class Gen_0094BFA0
{
public:
	void bfmeForward(void);

private:
	char m_bfmeHead[0x4];
	Gen_0094BFA0Target *m_bfmeImpl;				// +0x4
};
class Gen_0094BFB0Target
{
public:
	void bfmeForward(void);		// retail 0x009EB7A0
};
class Gen_0094BFB0
{
public:
	void bfmeForward(void);

private:
	char m_bfmeHead[0x4];
	Gen_0094BFB0Target *m_bfmeImpl;				// +0x4
};
extern "C" void __identifier("?bfmeForward@Gen_009EBB60Target@@QAEHXZ")() throw(...);
class Gen_009EBB40Target
{
public:
	__forceinline int bfmeForward()
	{
		union { void (*symbol)(); int (Gen_009EBB40Target::*member)(); } call;
		call.symbol = &__identifier("?bfmeForward@Gen_009EBB60Target@@QAEHXZ");
		return (this->*call.member)();
	} // retail 0x009EE620
};
class AssetManagerImpl;
class AssetRegistry;
extern "C" AssetRegistry *__identifier("?g_q1Receiver0134FAAC@@3PAVQ1Receiver0134FAAC@@A");
#define g_theAssetRegistry __identifier("?g_q1Receiver0134FAAC@@3PAVQ1Receiver0134FAAC@@A")				// 0x134faac
class Gen_009EBB60Target
{
public:
	int bfmeForward(void);		// retail 0x009EDE40
};

// ?bfmeForward@Gen_001BF950@@QAEHPAX0@Z
int Gen_001BF950::bfmeForward(void *a0, void *a1)
{
	if (m_bfmeImpl)
		return m_bfmeImpl->bfmeForward(a0, a1);

	return 0;
}
// ?bfmeForward@Gen_001D5EE0@@QAEXPAX0@Z
void Gen_001D5EE0::bfmeForward(void *a0, void *a1)
{
	if (m_bfmeImpl)
		m_bfmeImpl->bfmeForward(a0, a1);
}
// ?bfmeForward@Gen_002DDCC0@@QAEXPAX0@Z
void Gen_002DDCC0::bfmeForward(void *a0, void *a1)
{
	if (m_bfmeImpl)
		m_bfmeImpl->bfmeForward(a0, a1);
}
// ?bfmeForward_002F1290@@YGXPAX@Z
void __stdcall bfmeForward_002F1290(void *a0)
{
	if (reinterpret_cast<Gen_002F1290Target *>(TheLivingWorldLogic))
		reinterpret_cast<Gen_002F1290Target *>(TheLivingWorldLogic)->bfmeForward(a0);
}
// ?bfmeForward@Gen_003C6340@@QAEXPAX@Z
void Gen_003C6340::bfmeForward(void *a0)
{
	if (m_bfmeImpl)
		m_bfmeImpl->bfmeForward(a0);
}
// ?bfmeForward@Gen_004125F0@@QAEXPAX0@Z
void Gen_004125F0::bfmeForward(void *a0, void *a1)
{
	if (m_bfmeImpl)
		m_bfmeImpl->bfmeForward(a0, a1);
}
// ?bfmeForward@Gen_00429F60@@QAEXPAX0@Z
void Gen_00429F60::bfmeForward(void *a0, void *a1)
{
	if (m_bfmeImpl)
		m_bfmeImpl->bfmeForward(a0, a1);
}
// ?bfmeForward@Gen_0042E700@@QAEHPAX00@Z
int Gen_0042E700::bfmeForward(void *a0, void *a1, void *a2)
{
	if (m_bfmeImpl)
		return m_bfmeImpl->bfmeForward(a0, a1, a2);

	return 0;
}
// ?bfmeForward@Gen_0043A570@@QAEXPAX@Z
void Gen_0043A570::bfmeForward(void *a0)
{
	if (m_bfmeImpl)
		m_bfmeImpl->bfmeForward(a0);
}
// ?bfmeForward@Gen_0043BC10@@QAEXPAX0@Z
void Gen_0043BC10::bfmeForward(void *a0, void *a1)
{
	if (m_bfmeImpl)
		m_bfmeImpl->bfmeForward(a0, a1);
}
// ?bfmeForward@Gen_0060D600@@QAEXPAX@Z
void Gen_0060D600::bfmeForward(void *a0)
{
	if (m_bfmeImpl)
		m_bfmeImpl->bfmeForward(a0);
}
// ?bfmeForward@Gen_00681960@@QAEXPAX@Z
void Gen_00681960::bfmeForward(void *a0)
{
	if (m_bfmeImpl)
		m_bfmeImpl->bfmeForward(a0);
}
// ?bfmeForward@Gen_00681B60@@QAEHXZ
int Gen_00681B60::bfmeForward(void)
{
	if (m_bfmeImpl)
		return m_bfmeImpl->bfmeForward();

	return -1;
}
// ?bfmeForward@Gen_00681B80@@QAEHXZ
int Gen_00681B80::bfmeForward(void)
{
	if (m_bfmeImpl)
		return m_bfmeImpl->bfmeForward();

	return 0x31;
}
// ?bfmeForward@Gen_00681DD0@@QAE_NPAX@Z
bool Gen_00681DD0::bfmeForward(void *a0)
{
	if (m_bfmeImpl)
		return m_bfmeImpl->bfmeForward(a0);

	return false;
}
// ?bfmeForward@Gen_006BC890@@QAEXPAX@Z
void Gen_006BC890::bfmeForward(void *a0)
{
	if (m_bfmeImpl)
		m_bfmeImpl->GetShroudedStatus((int)a0);
}
// ?bfmeForward_006BE210@@YG_NPAX0@Z
bool __stdcall bfmeForward_006BE210(void *a0, void *a1)
{
	if (reinterpret_cast<Gen_006BE210Target *>(TheTerrainRenderObject))
		return reinterpret_cast<Gen_006BE210Target *>(TheTerrainRenderObject)->bfmeForward(a0, a1);

	return false;
}
// ?bfmeForward@Gen_006C7690@@QAEXPAX@Z
void Gen_006C7690::bfmeForward(void *a0)
{
	if (m_bfmeImpl)
		m_bfmeImpl->bfmeForward(a0);
}
// ?bfmeForward@Gen_006C8870@@QAEXPAX@Z
void Gen_006C8870::bfmeForward(void *a0)
{
	if (m_bfmeImpl)
		m_bfmeImpl->bfmeForward(a0);
}
// ?bfmeForward@Gen_006C89D0@@QAEHPAX0@Z
int Gen_006C89D0::bfmeForward(void *a0, void *a1)
{
	if (m_bfmeImpl)
		return m_bfmeImpl->bfmeForward(a0, a1);

	return 0;
}
// ?bfmeForward@Gen_006C8A60@@QAE_NPAX@Z
bool Gen_006C8A60::bfmeForward(void *a0)
{
	if (m_bfmeImpl)
		return m_bfmeImpl->bfmeForward(a0);

	return false;
}
// ?bfmeForward@Gen_006C8A80@@QAE_NPAX@Z
bool Gen_006C8A80::bfmeForward(void *a0)
{
	if (m_bfmeImpl)
		return m_bfmeImpl->bfmeForward(a0);

	return false;
}
// ?bfmeForward@Gen_006C8C00@@QAEXPAX@Z
void Gen_006C8C00::bfmeForward(void *a0)
{
	if (m_bfmeImpl)
		m_bfmeImpl->bfmeForward(a0);
}
// ?bfmeForward@Gen_00730E00@@QAEXPAX@Z
void Gen_00730E00::bfmeForward(void *a0)
{
	if (m_bfmeImpl)
		m_bfmeImpl->bfmeForward(a0);
}
// ?bfmeForward@Gen_00730E60@@QAEHPAX0@Z
int Gen_00730E60::bfmeForward(void *a0, void *a1)
{
	if (m_bfmeImpl)
		return m_bfmeImpl->bfmeForward(a0, a1);

	return 0;
}
// ?bfmeForward@Gen_00730F10@@QAE_NPAX@Z
bool Gen_00730F10::bfmeForward(void *a0)
{
	if (m_bfmeImpl)
		return m_bfmeImpl->bfmeForward(a0);

	return false;
}
// ?bfmeForward@Gen_00730F50@@QAEXPAX@Z
void Gen_00730F50::bfmeForward(void *a0)
{
	if (m_bfmeImpl)
		m_bfmeImpl->bfmeForward(a0);
}
// ?bfmeForward@Gen_0075BE40@@QAEXPAX@Z
void Gen_0075BE40::bfmeForward(void *a0)
{
	if (m_bfmeImpl)
		m_bfmeImpl->bfmeForward(a0);
}
// ?bfmeForward@Gen_0094BFA0@@QAEXXZ
void Gen_0094BFA0::bfmeForward(void)
{
	if (m_bfmeImpl)
		m_bfmeImpl->bfmeForward();
}
// ?bfmeForward@Gen_0094BFB0@@QAEXXZ
void Gen_0094BFB0::bfmeForward(void)
{
	if (m_bfmeImpl)
		m_bfmeImpl->bfmeForward();
}
// ?bfmeForward_009EBB40@@YAHXZ
int bfmeForward_009EBB40(void)
{
	if (g_theAssetRegistry)
		return ((Gen_009EBB40Target *)g_theAssetRegistry)->bfmeForward();

	return 100;
}
// ?bfmeForward_009EBB60@@YAHXZ
int bfmeForward_009EBB60(void)
{
	if (g_theAssetRegistry)
		return ((Gen_009EBB60Target *)g_theAssetRegistry)->bfmeForward();

	return 100;
}
