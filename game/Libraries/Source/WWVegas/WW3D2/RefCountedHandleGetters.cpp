// The four byte-identical 29-byte refcounting getters at 0x00912830, 0x00912850,
// 0x0098ECC0 and 0x0098ECE0.  Retail:
//
//     push ecx / mov ecx,[ecx+0x24] / test ecx,ecx / mov eax,[esp+8]
//     mov dword ptr [esp],0 / mov [eax],ecx / je done
//     inc word ptr [ecx+4]
//     done: pop ecx / ret 4
//
// WHAT THE BYTES SHOW.  `this` in ecx and `ret 4` with one incoming stack dword
// that is never read as a value, only stored through: that dword is the hidden
// return pointer, so this is a __thiscall member returning a class BY VALUE.
// `this` itself is never written and the only member touched is the pointer at
// +0x24, so the function is a const accessor.
//
// The returned class is one pointer wide -- exactly one dword is stored into the
// return buffer -- and the pointer it wraps has its 16-bit counter at +4 bumped
// when it is non-null.  `inc word ptr` is a two-byte counter, not a dword one:
// the member at offset 4 of the pointee is a 16-bit reference count.  A getter
// that hands out a pointer and increments its refcount is a smart-pointer
// return, and that is what the C++ below spells.
//
// THE ZEROED FRAME SLOT IS NOT THE RETURN TEMP. The return value goes to
// [esp+8], the caller's buffer. For the two texture getters, declaring the
// nontrivial destructor makes MSVC 7.1 emit the zeroed slot with no source
// local. Keeping the volatile guard as well emits two stores and a 30-byte
// function. The other pair has no such destructor evidence and retains the
// volatile guard needed to reproduce its original 29 bytes.
//
// THE STORE ORDER IS EVIDENCE.  The retail body stores the return buffer BEFORE
// testing, then bumps the count.  Writing the obvious `h.m_p = m_obj; if (m_obj)
// ++m_obj->m_ref;` compiles with the store SUNK past the branch -- probed, 29
// bytes, two instructions transposed.  What reproduces the retail order is
// initialising the returned object through a constructor that takes the pointer,
// which is also what a smart-pointer return looks like in source.
//
// SEPARATE FUNCTIONS, NOT ALIASES.  Four distinct addresses in two unrelated
// gen_asm dumps, in adjacent pairs (0x00912830/0x00912850 and
// 0x0098ECC0/0x0098ECE0); each is written as its own class below.
//
// The owner names remain address-derived. Only the second getter of each
// pair has a proven texture-handle consumer (see below).

class RefCountedTarget
{
public:
	int m_first;
	unsigned short m_refCount;
	unsigned short m_pad;
};

class RefCountedHandle
{
public:
	RefCountedHandle( RefCountedTarget *target );
	RefCountedTarget *m_target;
};

// This constructor is inlined into the two opaque getters and is referenced
// nowhere else, so the retail linker dead-stripped its own copy: these exact
// nineteen bytes occur nowhere in .text.  It is kept because it is what shapes
// the two opaque returns, and marked accordingly.
// ??0RefCountedHandle@@QAE@PAVRefCountedTarget@@@Z absent-from-retail
inline RefCountedHandle::RefCountedHandle( RefCountedTarget *target ) : m_target( target )
{
	if ( m_target )
	{
		++m_target->m_refCount;
	}
}

#define BFME_HANDLE_GETTER( NAME )                                            	class NAME                                                                 	{                                                                          	public:                                                                    		char m_pad[ 0x24 ];                                                     		RefCountedTarget *m_target;                                             		RefCountedHandle getHandle() const;                                     	};                                                                         	RefCountedHandle NAME::getHandle() const                                   	{                                                                          		volatile int guard = 0;                                                 		return RefCountedHandle( m_target );                                    	}

BFME_HANDLE_GETTER( Rva00912830Owner )
BFME_HANDLE_GETTER( Rva0098ECC0Owner )

// ParticleBufferClass's copy constructor (0x00989A20) passes the results
// from 0x00912850 and 0x0098ECE0 to Set_Texture. Its four unwind states at
// 0x00C5FDFE, 0x00C5FE11, 0x00C5FE2F and 0x00C5FE55 destroy the temporaries
// through 0x00030652 -> BfmeHandleCX::~BfmeHandleCX (0x0005CC00). The
// TextureClass release at 0x009EB7A0 decrements the same 16-bit count at +4.
// Keep the existing target layout view for the inlined increment.
class BfmeHandleCX
{
public:
	BfmeHandleCX( RefCountedTarget *target );
	~BfmeHandleCX();
private:
	RefCountedTarget *m_target;
};

// The same 19-byte constructor sequence is absent from the retail image.
// ??0BfmeHandleCX@@QAE@PAVRefCountedTarget@@@Z absent-from-retail
inline BfmeHandleCX::BfmeHandleCX( RefCountedTarget *target ) : m_target( target )
{
	if ( m_target )
	{
		++m_target->m_refCount;
	}
}

class Rva00912850Owner
{
public:
	char m_pad[ 0x24 ];
	RefCountedTarget *m_target;
	BfmeHandleCX getHandle() const;
};

BfmeHandleCX Rva00912850Owner::getHandle() const
{
	return BfmeHandleCX( m_target );
}

class Rva0098ECE0Owner
{
public:
	char m_pad[ 0x24 ];
	RefCountedTarget *m_target;
	BfmeHandleCX getHandle() const;
};

BfmeHandleCX Rva0098ECE0Owner::getHandle() const
{
	return BfmeHandleCX( m_target );
}

// Callers name these bodies from outside this file differently. A member wrapper would
// call the body and return, so the jump is written on the symbol itself.
extern "C" void __cdecl __identifier( "?getHandle@Rva00912830Owner@@QBE?AVRefCountedHandle@@XZ" )();
// ?getTexture@PointGroupShim@ParticleBufferClass@@QBE?AVTextureHandleClass@2@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "?getTexture@PointGroupShim@ParticleBufferClass@@QBE?AVTextureHandleClass@2@XZ" )()
{
	__identifier( "?getHandle@Rva00912830Owner@@QBE?AVRefCountedHandle@@XZ" )();
}
extern "C" void __cdecl __identifier( "?getHandle@Rva0098ECC0Owner@@QBE?AVRefCountedHandle@@XZ" )();
// ?getTexture@LineGroupShim@ParticleBufferClass@@QBE?AVTextureHandleClass@2@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "?getTexture@LineGroupShim@ParticleBufferClass@@QBE?AVTextureHandleClass@2@XZ" )()
{
	__identifier( "?getHandle@Rva0098ECC0Owner@@QBE?AVRefCountedHandle@@XZ" )();
}
