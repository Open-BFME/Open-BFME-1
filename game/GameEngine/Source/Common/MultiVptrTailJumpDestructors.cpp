// 90 empty destructors of classes with MORE THAN ONE vftable, or with a
// non-polymorphic base that is not the first thing in the object.  Companion to
// VptrTailJumpDestructors.cpp, which lands the single-vftable case; read its
// header first.  Two shapes:
//
//     mov [ecx],<vftable> / mov [ecx+<N>],<vftable> ... / jmp <base dtor>
//     mov [ecx],<vftable> / add ecx,<N> / jmp <base dtor>
//
// WHAT THE EXTRA STORES ARE.  A destructor re-seats one vptr per polymorphic
// sub-object of the class being destroyed, so the count of stores is the count
// of vftables and their displacements are where those sub-objects sit.  The
// displacements observed are 0, 4, 8, 12, 16 and 32, in ascending order, which
// fixes the sizes between them.  Only ONE destructor is jumped to, so exactly
// one of those sub-objects has a non-trivial destructor and the rest contribute
// a vftable and nothing else -- they are declared here as mixins with one
// virtual function and the right amount of padding, which is all the bytes say
// about them.
//
// WHY `add ecx` IS THE OTHER CASE.  Where retail adjusts `this` before jumping,
// the destroyed class's own vptr is at +0x00 and the base being destroyed sits
// AFTER it -- which is MSVC 7.1 placing the vptr first when the derived class
// declares the first virtual, and means that base is NOT polymorphic and its
// destructor is not virtual.  Whatever the adjustment exceeds four is base
// sub-objects ahead of it, declared here as padding bases of exactly that size.
//
// BASES AND PINS.  As in VptrTailJumpDestructors.cpp, each jump target is an
// address decoded from the retail displacement and gets an address-derived base
// declared here plus a `targets/game/reverse/symbols.csv` pin -- `??1...@@UAE@XZ` where the
// base is polymorphic, `??1...@@QAE@XZ` where the `add ecx` shape proves it is
// not.  23 distinct targets over 90 bodies; several derived classes share a
// base, which is what a base class is for.
//
// IDENTITY IS NOT RECOVERED.  Every name is derived from an address.

class TailMixinABodyView {};
extern "C" void __identifier( "?Rva00119EC0ReturnZero@@YAHXZ" )() throw( ... );

class TailMixinA
{
public:
	virtual __declspec( noinline ) void tailMixinA()
	{
		// The matched body this call reaches, still filed under another name.
		union { void ( *symbol )(); void ( TailMixinABodyView::*member )(); } call;
		call.symbol = &__identifier( "?Rva00119EC0ReturnZero@@YAHXZ" );
		( ( ( TailMixinABodyView * )( void * )this )->*call.member )();
	}
};

class TailMixinB
{
public:
	virtual void tailMixinB();
};

class TailMixinWide
{
public:
	virtual void tailMixinWide();

	unsigned int m_pad[ 3 ];
};

class TailPad4
{
public:
	char m_pad[ 4 ];
};

class TailPad8
{
public:
	char m_pad[ 8 ];
};

class TailPad24
{
public:
	char m_pad[ 24 ];
};

class TailPad72
{
public:
	char m_pad[ 72 ];
};

class Rva00008D32MultiBase
{
public:
	virtual ~Rva00008D32MultiBase();
};

// The jump target of this shape is the 0x00013994 ILT thunk, which routes to
// the byte-verified 0x001DA440 = GenNode_006fa270::unlink in
// game/GameEngine/Source/Common/Gen_006fa270.cpp.  The base is therefore spelled
// with that defining name and its cleanup is the real `unlink` member rather
// than a destructor: a destructor mangles as ??1...@@QAE@XZ and would leave the
// reference unresolved.
struct GenNode_006fa270
{
	void unlink();
};

class Rva00017EEAMultiBase
{
public:
	virtual ~Rva00017EEAMultiBase();

	unsigned int m_pad[ 2 ];
};

class Rva0001AA9BMultiBase
{
public:
	virtual ~Rva0001AA9BMultiBase();

	unsigned int m_pad[ 2 ];
};

class Rva0002041EMultiBase
{
public:
	virtual ~Rva0002041EMultiBase();

	unsigned int m_pad[ 2 ];
};

class Rva000243A7MultiBase
{
public:
	virtual ~Rva000243A7MultiBase();

	unsigned int m_pad[ 2 ];
};

class Rva0002514EMultiBase
{
public:
	virtual ~Rva0002514EMultiBase();

	unsigned int m_pad[ 2 ];
};

class Rva00026AB2MultiBase
{
public:
	~Rva00026AB2MultiBase();
};

// The base this family tail-jumps to at 0x00026F35 is released through the
// AudioEventRTS destructor (that ILT jumps to the body at 0x000B31F0), so the
// base carries the class's name.  The destructor is declared non-virtual
// because the bytes give no vptr store for the base itself; the virtual
// spelling is pinned at a different address.
class AudioEventRTS
{
public:
	~AudioEventRTS();
};

class Rva00027D81MultiBaseBodyView {};
extern "C" void __identifier( "??1GameClient@@UAE@XZ" )() throw( ... );

class __declspec( novtable ) Rva00027D81MultiBase
{
public:
	virtual __declspec( noinline ) ~Rva00027D81MultiBase()
	{
		// The matched body this call reaches, still filed under another name.
		union { void ( *symbol )(); void ( Rva00027D81MultiBaseBodyView::*member )(); } call;
		call.symbol = &__identifier( "??1GameClient@@UAE@XZ" );
		( ( ( Rva00027D81MultiBaseBodyView * )( void * )this )->*call.member )();
	}

	unsigned int m_pad[ 1 ];
};

class Rva0002FF31MultiBase
{
public:
	virtual ~Rva0002FF31MultiBase();

	unsigned int m_pad[ 2 ];
};

class Rva0004418EMultiBase
{
public:
	virtual ~Rva0004418EMultiBase();

	unsigned int m_pad[ 2 ];
};

class Rva0004634EMultiBase
{
public:
	virtual ~Rva0004634EMultiBase();

	unsigned int m_pad[ 3 ];
};

class Rva00047C53MultiBase
{
public:
	virtual ~Rva00047C53MultiBase();

	unsigned int m_pad[ 2 ];
};

class Rva00887940MultiBase
{
public:
	~Rva00887940MultiBase();
};

class Rva008881D0MultiBase
{
public:
	~Rva008881D0MultiBase();
};

class RenderObjClass
{
public:
	virtual ~RenderObjClass();

	unsigned int m_pad[ 1 ];
};

class Rva0093BE00MultiBase
{
public:
	virtual ~Rva0093BE00MultiBase();

	unsigned int m_pad[ 1 ];
};

class Rva000659E0MultiTailDtor : public Rva00026AB2MultiBase
{
public:
	virtual ~Rva000659E0MultiTailDtor();
};

Rva000659E0MultiTailDtor::~Rva000659E0MultiTailDtor()
{
}

class Rva0008F840MultiTailDtor : public TailPad8, public Rva00887940MultiBase
{
public:
	virtual ~Rva0008F840MultiTailDtor();
};

Rva0008F840MultiTailDtor::~Rva0008F840MultiTailDtor()
{
}

class Rva000B9AD0MultiTailDtor : public AudioEventRTS
{
public:
	virtual ~Rva000B9AD0MultiTailDtor();
};

Rva000B9AD0MultiTailDtor::~Rva000B9AD0MultiTailDtor()
{
}

class Rva001B2AA0MultiTailDtor : public Rva00047C53MultiBase, public TailMixinA
{
public:
	virtual ~Rva001B2AA0MultiTailDtor();
};

Rva001B2AA0MultiTailDtor::~Rva001B2AA0MultiTailDtor()
{
}

class Rva003A8A50MultiTailDtor : public Rva00887940MultiBase
{
public:
	virtual ~Rva003A8A50MultiTailDtor();
};

Rva003A8A50MultiTailDtor::~Rva003A8A50MultiTailDtor()
{
}

class Rva003B7B80MultiTailDtor : public Rva00887940MultiBase
{
public:
	virtual ~Rva003B7B80MultiTailDtor();
};

Rva003B7B80MultiTailDtor::~Rva003B7B80MultiTailDtor()
{
}

class Rva004671F0MultiTailDtor : public Rva008881D0MultiBase
{
public:
	virtual ~Rva004671F0MultiTailDtor();
};

Rva004671F0MultiTailDtor::~Rva004671F0MultiTailDtor()
{
}

class Rva00490550MultiTailDtor : public Rva0004634EMultiBase, public TailMixinA
{
public:
	virtual ~Rva00490550MultiTailDtor();
};

Rva00490550MultiTailDtor::~Rva00490550MultiTailDtor()
{
}

class Rva0059C2F0MultiTailDtor : public Rva0001AA9BMultiBase, public TailMixinA
{
public:
	virtual ~Rva0059C2F0MultiTailDtor();
};

Rva0059C2F0MultiTailDtor::~Rva0059C2F0MultiTailDtor()
{
}

class Rva0059C940MultiTailDtor : public Rva0001AA9BMultiBase, public TailMixinA
{
public:
	virtual ~Rva0059C940MultiTailDtor();
};

Rva0059C940MultiTailDtor::~Rva0059C940MultiTailDtor()
{
}

class Rva0059D400MultiTailDtor : public Rva0001AA9BMultiBase, public TailMixinA
{
public:
	virtual ~Rva0059D400MultiTailDtor();
};

Rva0059D400MultiTailDtor::~Rva0059D400MultiTailDtor()
{
}

class Rva0059DFF0MultiTailDtor : public Rva0001AA9BMultiBase, public TailMixinA
{
public:
	virtual ~Rva0059DFF0MultiTailDtor();
};

Rva0059DFF0MultiTailDtor::~Rva0059DFF0MultiTailDtor()
{
}

class Rva0059E4C0MultiTailDtor : public Rva0001AA9BMultiBase, public TailMixinA
{
public:
	virtual ~Rva0059E4C0MultiTailDtor();
};

Rva0059E4C0MultiTailDtor::~Rva0059E4C0MultiTailDtor()
{
}

class Rva0059E8F0MultiTailDtor : public Rva0001AA9BMultiBase, public TailMixinA
{
public:
	virtual ~Rva0059E8F0MultiTailDtor();
};

Rva0059E8F0MultiTailDtor::~Rva0059E8F0MultiTailDtor()
{
}

class Rva0059EDF0MultiTailDtor : public Rva0001AA9BMultiBase, public TailMixinA
{
public:
	virtual ~Rva0059EDF0MultiTailDtor();
};

Rva0059EDF0MultiTailDtor::~Rva0059EDF0MultiTailDtor()
{
}

class Rva0059EF90MultiTailDtor : public Rva0001AA9BMultiBase, public TailMixinA
{
public:
	virtual ~Rva0059EF90MultiTailDtor();
};

Rva0059EF90MultiTailDtor::~Rva0059EF90MultiTailDtor()
{
}

class Rva0059F340MultiTailDtor : public Rva0001AA9BMultiBase, public TailMixinA
{
public:
	virtual ~Rva0059F340MultiTailDtor();
};

Rva0059F340MultiTailDtor::~Rva0059F340MultiTailDtor()
{
}

class Rva0059F700MultiTailDtor : public Rva0001AA9BMultiBase, public TailMixinA
{
public:
	virtual ~Rva0059F700MultiTailDtor();
};

Rva0059F700MultiTailDtor::~Rva0059F700MultiTailDtor()
{
}

class Rva005A01D0MultiTailDtor : public Rva0001AA9BMultiBase, public TailMixinA
{
public:
	virtual ~Rva005A01D0MultiTailDtor();
};

Rva005A01D0MultiTailDtor::~Rva005A01D0MultiTailDtor()
{
}

class Rva005DD320MultiTailDtor : public GenNode_006fa270
{
public:
	virtual ~Rva005DD320MultiTailDtor();
};

Rva005DD320MultiTailDtor::~Rva005DD320MultiTailDtor()
{
	GenNode_006fa270::unlink();
}

class Rva006BE0C0MultiTailDtor : public Rva00008D32MultiBase, public TailMixinA
{
public:
	virtual ~Rva006BE0C0MultiTailDtor();
};

Rva006BE0C0MultiTailDtor::~Rva006BE0C0MultiTailDtor()
{
}

class Rva006F5BE0MultiTailDtor : public Rva0093BE00MultiBase, public TailMixinA
{
public:
	virtual ~Rva006F5BE0MultiTailDtor();
};

Rva006F5BE0MultiTailDtor::~Rva006F5BE0MultiTailDtor()
{
}

class Rva006FBAD0MultiTailDtor : public Rva00027D81MultiBase, public TailMixinA
{
public:
	virtual ~Rva006FBAD0MultiTailDtor();
};

Rva006FBAD0MultiTailDtor::~Rva006FBAD0MultiTailDtor()
{
}

class Rva00759770MultiTailDtor : public Rva0002FF31MultiBase, public TailMixinA
{
public:
	// ??1Rva00759770MultiTailDtor@@UAE@XZ present-unmatched
	virtual ~Rva00759770MultiTailDtor();
};

Rva00759770MultiTailDtor::~Rva00759770MultiTailDtor()
{
}

class Rva0077DBE0MultiTailDtor : public Rva0002FF31MultiBase, public TailMixinA
{
public:
	// ??1Rva0077DBE0MultiTailDtor@@UAE@XZ present-unmatched
	virtual ~Rva0077DBE0MultiTailDtor();
};

Rva0077DBE0MultiTailDtor::~Rva0077DBE0MultiTailDtor()
{
}

class Rva0093BE00MultiTailDtor : public RenderObjClass, public TailMixinA
{
public:
	virtual ~Rva0093BE00MultiTailDtor();
};

Rva0093BE00MultiTailDtor::~Rva0093BE00MultiTailDtor()
{
}

class Rva00950FC0MultiTailDtor : public RenderObjClass, public TailMixinA
{
public:
	virtual ~Rva00950FC0MultiTailDtor();
};

Rva00950FC0MultiTailDtor::~Rva00950FC0MultiTailDtor()
{
}

// Other files call these bodies under the names below. A member wrapper would
// call the body and return, so the jump is written on the symbol itself.
extern "C" void __cdecl __identifier( "??1Rva0059EF90MultiTailDtor@@UAE@XZ" )();
// ??1ScaleUpTransition@@MAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1ScaleUpTransition@@MAE@XZ" )()
{
	__identifier( "??1Rva0059EF90MultiTailDtor@@UAE@XZ" )();
}
extern "C" void __cdecl __identifier( "??1Rva0059C940MultiTailDtor@@UAE@XZ" )();
// ??1Gen_dtor_0059cb00@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Gen_dtor_0059cb00@@UAE@XZ" )()
{
	__identifier( "??1Rva0059C940MultiTailDtor@@UAE@XZ" )();
}
extern "C" void __cdecl __identifier( "??1Rva0059EDF0MultiTailDtor@@UAE@XZ" )();
// ??1ReverseSoundTransition@@MAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1ReverseSoundTransition@@MAE@XZ" )()
{
	__identifier( "??1Rva0059EDF0MultiTailDtor@@UAE@XZ" )();
}
extern "C" void __cdecl __identifier( "??1Rva0059C2F0MultiTailDtor@@UAE@XZ" )();
// ??1Gen_dtor_0059c490@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Gen_dtor_0059c490@@UAE@XZ" )()
{
	__identifier( "??1Rva0059C2F0MultiTailDtor@@UAE@XZ" )();
}
extern "C" void __cdecl __identifier( "??1Rva005A01D0MultiTailDtor@@UAE@XZ" )();
// ??1TextOnFrameTransition@@MAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1TextOnFrameTransition@@MAE@XZ" )()
{
	__identifier( "??1Rva005A01D0MultiTailDtor@@UAE@XZ" )();
}
extern "C" void __cdecl __identifier( "??1Rva0059F340MultiTailDtor@@UAE@XZ" )();
// ??1ScoreScaleUpTransition@@MAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1ScoreScaleUpTransition@@MAE@XZ" )()
{
	__identifier( "??1Rva0059F340MultiTailDtor@@UAE@XZ" )();
}
extern "C" void __cdecl __identifier( "??1Rva0059E4C0MultiTailDtor@@UAE@XZ" )();
// ??1MainMenuScaleUpTransition@@MAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1MainMenuScaleUpTransition@@MAE@XZ" )()
{
	__identifier( "??1Rva0059E4C0MultiTailDtor@@UAE@XZ" )();
}
extern "C" void __cdecl __identifier( "??1Rva0059DFF0MultiTailDtor@@UAE@XZ" )();
// ??1MainMenuMediumScaleUpTransition@@MAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1MainMenuMediumScaleUpTransition@@MAE@XZ" )()
{
	__identifier( "??1Rva0059DFF0MultiTailDtor@@UAE@XZ" )();
}
extern "C" void __cdecl __identifier( "??1Rva0059F700MultiTailDtor@@UAE@XZ" )();
// ??1Gen_dtor_0059f950@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Gen_dtor_0059f950@@UAE@XZ" )()
{
	__identifier( "??1Rva0059F700MultiTailDtor@@UAE@XZ" )();
}
extern "C" void __cdecl __identifier( "??1Rva0059E8F0MultiTailDtor@@UAE@XZ" )();
// ??1Gen_dtor_0059eb60@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Gen_dtor_0059eb60@@UAE@XZ" )()
{
	__identifier( "??1Rva0059E8F0MultiTailDtor@@UAE@XZ" )();
}
