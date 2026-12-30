// Five 59-byte __thiscall members that ask a per-field global for a key, use it
// to look a float up in a shared global table, and fall back to a field of a
// third global when the lookup reports failure:
//
//     push ecx                      ; the four bytes of locals
//     lea eax,[esp+7] / push eax    ; &found -- the last byte of that slot
//     mov ecx,OFFSET <key global> / call <REL32>   ; returns a dword
//     push eax / mov ecx,OFFSET <table global> / call <REL32>
//     fstp [this+FIELD]                             ; st0 -- a float result
//     mov al,[esp+7] / test al,al / jne .1
//     mov ecx,[<fallback pointer global>] / mov edx,[ecx+SLOT] /
//     mov [this+FIELD],edx
//  .1 pop esi / pop ecx / ret
//
// WHAT THE BYTES SHOW.  `mov ecx,imm32` -- not `mov ecx,[imm32]` -- means the
// receiver of the first two calls is a global OBJECT, taken by address, while
// the fallback IS dereferenced first and so is a global POINTER.  The flag is
// pushed before the key call remains on the stack for Dict::getReal, which
// writes it; it lives in the single `push ecx` of local space.
// The lookup returns in st0 and is stored with `fstp`, which fixes it as float;
// the fallback copy is a plain dword move, which is how MSVC copies one float
// to another when no arithmetic touches it.
//
// TWO AXES MOVING IN LOCKSTEP: the key global (five addresses eight bytes
// apart) with the destination field (+4, +8, +0xC, +0x10, +0x14) and the
// fallback slot (+0x184 .. +0x194).  Because the destination fields differ but
// nothing else does, these are landed as FIVE MEMBERS OF ONE CLASS -- five
// separate classes would assert five layouts the bytes show to be one.
//
// The five key globals are declared SEPARATELY rather than as one array, even
// though their eight-byte spacing invites the array reading: one symbol
// standing at five addresses is exactly what verify_dir32_consistency exists to
// catch, and the bytes cannot tell an array from five neighbours anyway.
//
// CameraYawAngleKey is a StaticNameKey consumed by Dict::getReal.
// The other four key views and the receiver retain their address-derived names.

class GenKey
{
public:
	int fetch( bool *found );
	int m_a, m_b;
};

class GenTable
{
public:
	float lookup( int key );
};

class GenFallback
{
public:
	char m_pad[ 0x184 ];
	float m_f0, m_f1, m_f2, m_f3, m_f4;
};

extern GenKey GenKey0012A79B8;
extern GenKey GenKey0012A79C0;
extern GenKey GenKey0012A79C8;
#include "../../Include/Common/NameKeyType.h"
class StaticNameKey { public: NameKeyType key() const; };
extern StaticNameKey CameraYawAngleKey;
extern GenKey GenKey0012A79D8;
// 0x012ED5E0 is retail's MapObject::TheWorldDict, the global Dict object this
// lookup is a receiver for -- see the same declaration in
// game/GameEngineDevice/Source/W3DDevice/GameClient/W3DViewBuildCameraTransformBfme.cpp
// and its definition `Dict MapObject::TheWorldDict;` in
// game/GameEngineDevice/Source/W3DDevice/GameClient/WorldHeightMap.cpp.  No
// game/**/*.h declares MapObject or Dict (only a bare `class Dict;` forward
// declaration in GameLogic/TerrainLogic.h), so the spelling is declared here to
// emit retail's `?TheWorldDict@MapObject@@2VDict@@A`.  The table receiver is
// read through GenTable for the four opaque keys and Dict for CameraYawAngleKey.
class Dict { public: float getReal(NameKeyType, bool *) const; };
class MapObject
{
public:
	static Dict TheWorldDict;
};

static inline GenTable *localWorldDict( void )
{
	return reinterpret_cast<GenTable *>( &MapObject::TheWorldDict );
}

// 0x012ED5C8 is retail's TheWritableGlobalData, defined in
// game/GameEngine/Source/Common/GlobalData.cpp as ?TheWritableGlobalData@@3PAVGlobalData@@A.
// The bytes show this one is dereferenced first, so it is a global POINTER.  The fallback
// slots stay a TU-local view; the cast keeps the same load.
class GlobalData;
extern GlobalData *TheWritableGlobalData;

static inline GenFallback *localTheWritableGlobalData( void )
{
	return reinterpret_cast<GenFallback *>( TheWritableGlobalData );
}

class Rva006DF290
{
public:
	void load0();
	void load1();
	void load2();
	void load3();
	void load4();
	int m_00;
	float m_04, m_08, m_0c, m_10, m_14;
};

#define S3_LOAD( NAME, KEY, FIELD, FB )                                   \
	void Rva006DF290::NAME()                                              \
	{                                                                     \
		bool found;                                                       \
		FIELD = localWorldDict()->lookup( KEY.fetch( &found ) );             \
		if( !found )                                                      \
			FIELD = localTheWritableGlobalData()->FB;                      \
	}

S3_LOAD( load0, GenKey0012A79B8, m_04, m_f0 )
S3_LOAD( load1, GenKey0012A79C0, m_08, m_f1 )
S3_LOAD( load2, GenKey0012A79C8, m_0c, m_f2 )
void Rva006DF290::load3()
{
	bool found;
	m_10 = MapObject::TheWorldDict.getReal(CameraYawAngleKey.key(), &found);
	if (!found)
		m_10 = localTheWritableGlobalData()->m_f3;
}
S3_LOAD( load4, GenKey0012A79D8, m_14, m_f4 )

// The four keys the lookups above fetch; retail .data holds a null and the name.
struct NameRva006DF290KeyData { int m_key; const char *m_name; };
extern "C" NameRva006DF290KeyData __identifier("?GenKey0012A79B8@@3VGenKey@@A") = { 0, "cameraMinHeight" };
extern "C" NameRva006DF290KeyData __identifier("?GenKey0012A79C0@@3VGenKey@@A") = { 0, "cameraMaxHeight" };
extern "C" NameRva006DF290KeyData __identifier("?GenKey0012A79C8@@3VGenKey@@A") = { 0, "cameraPitchAngle" };
extern "C" NameRva006DF290KeyData __identifier("?GenKey0012A79D8@@3VGenKey@@A") = { 0, "cameraScrollSpeedScalar" };
