// Thirty-three tiny __thiscall constructors, all one shape:
//
//     mov eax,ecx / xor ecx,ecx / <four or five member stores> / ret
//
// WHAT THE BYTES SHOW.  `mov eax,ecx` defines eax, is never read again inside
// the body, and the function ends in a bare `ret`: that is the __thiscall
// CONSTRUCTOR TAIL returning `this`, and it is why these are written as
// constructors rather than as void members.  `xor ecx,ecx` materialises the
// zero ONCE and every zero store then spells it `mov [eax+K],ecx` (or `,cl`
// for a byte), so the compiler saw two or more zero initialisers.
//
// THE STORE ORDER IS SOURCE ORDER.  MSVC 7.1 emits member initialisation in
// the order it is written. Three constructors store fields out of offset order.
// 0x0015C490 stores +4 before +0, 0x00740940 stores +0xC first, and 0x007D3580 stores
// its +0 pointer LAST.  Each is transcribed in the order retail emits.
//
// NONE OF THE LEADING DWORD STORES IS A VPTR.  MSVC always writes the vptr
// before any member initialiser, so 0x007D3580 -- whose +0 store comes last --
// structurally cannot be one; and since that member proves the family holds an
// ordinary pointer-valued member at +0, the identical store at the FRONT of the
// others is written the same way rather than asserting a polymorphic class.
// The bytes do not distinguish the two for the leading case.  The addresses
// those stores hold are DIR32 sites the patcher fills from retail; the extern
// names below are address-derived placeholders and carry no type information.
//
// FIELD WIDTH IS READ FROM THE OPCODE: `mov [eax+K],ecx` is four bytes and
// `mov [eax+K],cl` is one.  Non-zero initialisers are transcribed as written:
// -1, 2, 4, 0x7F7FFFFF, 1.0f and -1.0f.  Whether 0x7F7FFFFF is a float in the
// source is not decidable from a `mov` of a plain immediate, so it is spelled
// as the integer the bytes actually contain.
//
// IDENTITY IS NOT RECOVERED.  Every class, member and extern name is derived
// from an address.  Members that share a layout are still separate rows at
// separate addresses and are instantiated separately.

extern "C" int __identifier("??_7Rva000659E0MultiTailDtor@@6B@");
#define R2Data01075520 __identifier("??_7Rva000659E0MultiTailDtor@@6B@")
extern int R2Data01083CFC;
extern "C" int __identifier("??_7DamageInfoOutput@@6B@");
#define R2Data01085DBC __identifier("??_7DamageInfoOutput@@6B@")
extern "C" int __identifier("??_7RadarObject@@6B@");
#define R2Data01088838 __identifier("??_7RadarObject@@6B@")
extern int R2Data0109FB98;
extern int R2Data010BA790;
extern int R2Data010EC760;
extern "C" int __identifier("??_7Rva003B7740@@6B@");
#define R2Data010EC768 __identifier("??_7Rva003B7740@@6B@")
extern "C" int __identifier("??_7OwnerFieldsY005E4C10@@6B@");
#define R2Data01112ABC __identifier("??_7OwnerFieldsY005E4C10@@6B@")
extern int R2Data01126B2C;
extern int R2Data011289D4;
extern int R2Data01128A2C;
extern int R2Data0109608C;
extern "C" int __identifier("?g_NuggetVftableD8800@@3PAPAXA")[];
extern "C" int __identifier("??_7Rva003B85F0@@6B@");
#define R2Data010EC784 __identifier("??_7Rva003B85F0@@6B@")
extern "C" int __identifier("??_7Rva0040AD80ReferenceState@@6B@");
#define R2Data010F0540 __identifier("??_7Rva0040AD80ReferenceState@@6B@")
extern int R2Data010F0FA0;
extern int R2Data01126AFC;
extern "C" int bfmeVftVG;
#define R2Data010C0D90 bfmeVftVG

class Rva000659C0
{
public:
	void * m_at00;
	int m_at04;
	int m_at08;
	int m_at0C;
	Rva000659C0();
};
Rva000659C0::Rva000659C0()
{
	m_at00 = &R2Data01075520;
	m_at04 = 0;
	m_at08 = 0;
	m_at0C = 0;
}

class Rva0007BDF0
{
public:
	int m_at00;
	int m_at04;
	int m_at08;
	float m_at0C;
	Rva0007BDF0();
};
Rva0007BDF0::Rva0007BDF0()
{
	m_at00 = 0;
	m_at04 = 0;
	m_at08 = 0;
	m_at0C = 1.0f;
}

class Rva000CBA50
{
public:
	void * m_at00;
	int m_at04;
	int m_at08;
	int m_at0C;
	Rva000CBA50();
};
Rva000CBA50::Rva000CBA50()
{
	m_at00 = &R2Data01083CFC;
	m_at04 = 0;
	m_at08 = 0;
	m_at0C = 0;
}

class Rva000EC1E0
{
public:
	void * m_at00;
	int m_at04;
	int m_at08;
	char m_at0C;
	Rva000EC1E0();
};
Rva000EC1E0::Rva000EC1E0()
{
	m_at00 = &R2Data01085DBC;
	m_at04 = 0;
	m_at08 = 0;
	m_at0C = 0;
}

class Rva00106B40
{
public:
	void * m_at00;
	int m_at04;
	int m_at08;
	int m_at0C;
	Rva00106B40();
};
Rva00106B40::Rva00106B40()
{
	m_at00 = &R2Data01088838;
	m_at04 = 0;
	m_at08 = 0;
	m_at0C = -1;
}

class Rva0014FE90
{
public:
	int m_at00;
	char m_at04;
	char m_pad05[ 0x3 ];
	int m_at08;
	int m_at0C;
	Rva0014FE90();
};
Rva0014FE90::Rva0014FE90()
{
	m_at00 = 0;
	m_at04 = 0;
	m_at08 = 0;
	m_at0C = 0;
}

class Rva001DDC70
{
public:
	void * m_at00;
	int m_at04;
	int m_at08;
	int m_at0C;
	Rva001DDC70();
};
Rva001DDC70::Rva001DDC70()
{
	m_at00 = &R2Data0109FB98;
	m_at04 = 0;
	m_at08 = 0;
	m_at0C = 0;
}

class Rva0027EE90
{
public:
	void * m_at00;
	int m_at04;
	int m_at08;
	int m_at0C;
	Rva0027EE90();
};
Rva0027EE90::Rva0027EE90()
{
	m_at00 = &R2Data010BA790;
	m_at04 = 0;
	m_at08 = 0;
	m_at0C = 0;
}

class Rva0029BC80
{
public:
	int m_at00;
	int m_at04;
	int m_at08;
	char m_at0C;
	Rva0029BC80();
};
Rva0029BC80::Rva0029BC80()
{
	m_at00 = 0;
	m_at04 = 0;
	m_at08 = 0;
	m_at0C = 0;
}

class Rva003B7160
{
public:
	void * m_at00;
	int m_at04;
	char m_at08;
	char m_pad09[ 0x3 ];
	int m_at0C;
	Rva003B7160();
};
Rva003B7160::Rva003B7160()
{
	m_at00 = &R2Data010EC760;
	m_at04 = 0;
	m_at08 = 0;
	m_at0C = 0;
}

class Rva003B7720
{
public:
	void * m_at00;
	int m_at04;
	int m_at08;
	char m_at0C;
	Rva003B7720();
};
Rva003B7720::Rva003B7720()
{
	m_at00 = &R2Data010EC768;
	m_at04 = 0;
	m_at08 = 0;
	m_at0C = 0;
}

class Rva005CBCC0
{
public:
	char m_pad00[ 0x4 ];
	int m_at04;
	int m_at08;
	int m_at0C;
	int m_at10;
	Rva005CBCC0();
};
Rva005CBCC0::Rva005CBCC0()
{
	m_at04 = 0;
	m_at08 = 0;
	m_at0C = 0;
	m_at10 = 0;
}

class Rva005CBD00
{
public:
	char m_pad00[ 0x4 ];
	int m_at04;
	int m_at08;
	int m_at0C;
	int m_at10;
	Rva005CBD00();
};
Rva005CBD00::Rva005CBD00()
{
	m_at04 = 0;
	m_at08 = 0;
	m_at0C = 0;
	m_at10 = 0;
}

class Rva005CC640
{
public:
	char m_pad00[ 0x8 ];
	int m_at08;
	int m_at0C;
	int m_at10;
	int m_at14;
	Rva005CC640();
};
Rva005CC640::Rva005CC640()
{
	m_at08 = 0;
	m_at0C = 0;
	m_at10 = 0;
	m_at14 = 0;
}

class Rva005CC680
{
public:
	char m_pad00[ 0x8 ];
	int m_at08;
	int m_at0C;
	int m_at10;
	int m_at14;
	Rva005CC680();
};
Rva005CC680::Rva005CC680()
{
	m_at08 = 0;
	m_at0C = 0;
	m_at10 = 0;
	m_at14 = 0;
}

class Rva005FD120
{
public:
	void * m_at00;
	int m_at04;
	int m_at08;
	char m_at0C;
	Rva005FD120();
};
Rva005FD120::Rva005FD120()
{
	m_at00 = &R2Data01112ABC;
	m_at04 = 0;
	m_at08 = 0;
	m_at0C = 0;
}

class Rva007876D0
{
public:
	void * m_at00;
	char m_pad04[ 0x8 ];
	int m_at0C;
	int m_at10;
	int m_at14;
	Rva007876D0();
};
Rva007876D0::Rva007876D0()
{
	m_at00 = &R2Data01126B2C;
	m_at0C = 0;
	m_at10 = 0;
	m_at14 = 0;
}

class Rva007D2360
{
public:
	void * m_at00;
	int m_at04;
	int m_at08;
	int m_at0C;
	Rva007D2360();
};
Rva007D2360::Rva007D2360()
{
	m_at00 = &R2Data011289D4;
	m_at04 = 0;
	m_at08 = 0;
	m_at0C = 2;
}

class Rva007D3580
{
public:
	void * m_at00;
	int m_at04;
	int m_at08;
	int m_at0C;
	Rva007D3580();
};
Rva007D3580::Rva007D3580()
{
	m_at04 = 0;
	m_at08 = 0;
	m_at0C = 2;
	m_at00 = &R2Data01128A2C;
}

class Rva007E3430
{
public:
	int m_at00;
	int m_at04;
	int m_at08;
	int m_at0C;
	Rva007E3430();
};
Rva007E3430::Rva007E3430()
{
	m_at00 = 0;
	m_at04 = 0;
	m_at08 = 4;
	m_at0C = 0;
}

class Rva00098430
{
public:
	char m_pad00[ 0x20 ];
	int m_at20;
	char m_pad24[ 0x4 ];
	int m_at28;
	char m_pad2C[ 0x4 ];
	int m_at30;
	char m_pad34[ 0x10 ];
	int m_at44;
	int m_at48;
	Rva00098430();
};
Rva00098430::Rva00098430()
{
	m_at20 = 0;
	m_at28 = 0;
	m_at30 = 0;
	m_at44 = 0;
	m_at48 = 0;
}

class Rva000C9180
{
public:
	int m_at00;
	int m_at04;
	int m_at08;
	int m_at0C;
	int m_at10;
	Rva000C9180();
};
Rva000C9180::Rva000C9180()
{
	m_at00 = 0;
	m_at04 = 0;
	m_at08 = 0;
	m_at0C = 0;
	m_at10 = 0x7F7FFFFF;
}

class Rva0015C490
{
public:
	void * m_at00;
	int m_at04;
	int m_at08;
	int m_at0C;
	int m_at10;
	Rva0015C490();
};
Rva0015C490::Rva0015C490()
{
	m_at04 = 0;
	m_at00 = &R2Data0109608C;
	m_at08 = 0;
	m_at0C = 0;
	m_at10 = 0;
}

class Rva001D5F00
{
public:
	void * m_at00;
	int m_at04;
	int m_at08;
	int m_at0C;
	int m_at10;
	Rva001D5F00();
};
Rva001D5F00::Rva001D5F00()
{
	m_at00 = __identifier("?g_NuggetVftableD8800@@3PAPAXA");
	m_at04 = 0;
	m_at08 = 0;
	m_at0C = 0;
	m_at10 = 0;
}

class Rva003B85D0
{
public:
	void * m_at00;
	int m_at04;
	int m_at08;
	int m_at0C;
	char m_at10;
	Rva003B85D0();
};
Rva003B85D0::Rva003B85D0()
{
	m_at00 = &R2Data010EC784;
	m_at04 = 0;
	m_at08 = 0;
	m_at0C = 0;
	m_at10 = 0;
}

class Rva00409520
{
public:
	void * m_at00;
	int m_at04;
	int m_at08;
	int m_at0C;
	int m_at10;
	Rva00409520();
};
Rva00409520::Rva00409520()
{
	m_at00 = &R2Data010F0540;
	m_at04 = 0;
	m_at08 = 0;
	m_at0C = 0;
	m_at10 = 0;
}

class Rva00410000
{
public:
	void * m_at00;
	int m_at04;
	int m_at08;
	int m_at0C;
	int m_at10;
	Rva00410000();
};
Rva00410000::Rva00410000()
{
	m_at00 = &R2Data010F0FA0;
	m_at04 = 0;
	m_at08 = 0;
	m_at0C = 0;
	m_at10 = 0;
}

class Rva005888D0
{
public:
	char m_at00;
	char m_pad01[ 0x3 ];
	int m_at04;
	char m_at08;
	char m_pad09[ 0x3 ];
	int m_at0C;
	float m_at10;
	Rva005888D0();
};
Rva005888D0::Rva005888D0()
{
	m_at00 = 0;
	m_at04 = 0;
	m_at08 = 0;
	m_at0C = 0;
	m_at10 = -1.0f;
}

class Rva005889D0
{
public:
	char m_at00;
	char m_at01;
	char m_at02;
	char m_pad03[ 0x1 ];
	int m_at04;
	int m_at08;
	Rva005889D0();
};
Rva005889D0::Rva005889D0()
{
	m_at00 = 0;
	m_at01 = 0;
	m_at02 = 0;
	m_at04 = 0;
	m_at08 = 0;
}

class Rva005CD520
{
public:
	int m_at00;
	char m_pad04[ 0x8 ];
	int m_at0C;
	int m_at10;
	int m_at14;
	int m_at18;
	Rva005CD520();
};
Rva005CD520::Rva005CD520()
{
	m_at00 = 0;
	m_at0C = 0;
	m_at10 = 0;
	m_at14 = 0;
	m_at18 = 0;
}

class Rva005CD5C0
{
public:
	int m_at00;
	char m_pad04[ 0x8 ];
	int m_at0C;
	int m_at10;
	int m_at14;
	int m_at18;
	Rva005CD5C0();
};
Rva005CD5C0::Rva005CD5C0()
{
	m_at00 = 0;
	m_at0C = 0;
	m_at10 = 0;
	m_at14 = 0;
	m_at18 = 0;
}

class Rva00740940
{
public:
	int m_at00;
	int m_at04;
	int m_at08;
	int m_at0C;
	int m_at10;
	Rva00740940();
};
Rva00740940::Rva00740940()
{
	m_at0C = 0;
	m_at00 = 0;
	m_at04 = 0;
	m_at08 = 0;
	m_at10 = 0;
}

class Rva00787380
{
public:
	void * m_at00;
	int m_at04;
	int m_at08;
	int m_at0C;
	int m_at10;
	Rva00787380();
};
Rva00787380::Rva00787380()
{
	m_at00 = &R2Data01126AFC;
	m_at04 = 0;
	m_at08 = 0;
	m_at0C = 0;
	m_at10 = 0;
}

// retail 0x01083CFC, read from the retail image.
extern "C" void __identifier("??_GGen_dtor_000cd500@@UAEPAXI@Z")();
extern "C" void __identifier("?Rva000CBA70Noop@@YAXXZ")();
extern "C" void __identifier("?name@Rva000CBA80Named@@QBEPBDXZ")();
extern "C" void __identifier("?xfer@BfmeHostBR@@QAEXPAVXfer@@@Z")();
extern "C" void * const __identifier("?R2Data01083CFC@@3HA")[4] =
{
	(void *)&__identifier("??_GGen_dtor_000cd500@@UAEPAXI@Z"),
	(void *)&__identifier("?Rva000CBA70Noop@@YAXXZ"),
	(void *)&__identifier("?name@Rva000CBA80Named@@QBEPBDXZ"),
	(void *)&__identifier("?xfer@BfmeHostBR@@QAEXPAVXfer@@@Z"),
};

// retail 0x01126B2C, read from the retail image.
extern "C" void __identifier("??_GGen_dtor_007883a0@@UAEPAXI@Z")();
extern "C" void __identifier("?m@Gen_007876f0@@QAEIXZ")();
extern "C" void __identifier("?body@Rva00782D70Body@@QBEHXZ")();
extern "C" void __identifier("?body@Rva00782D80Body@@QBEHXZ")();
extern "C" void __identifier("?m@Gen_00787700@@QAEPAXXZ")();
extern "C" void * const __identifier("?R2Data01126B2C@@3HA")[5] =
{
	(void *)&__identifier("??_GGen_dtor_007883a0@@UAEPAXI@Z"),
	(void *)&__identifier("?m@Gen_007876f0@@QAEIXZ"),
	(void *)&__identifier("?body@Rva00782D70Body@@QBEHXZ"),
	(void *)&__identifier("?body@Rva00782D80Body@@QBEHXZ"),
	(void *)&__identifier("?m@Gen_00787700@@QAEPAXXZ"),
};

// The tables below were only declared until now. Each slot is the matched function
// that the retail table reaches, directly or through its incremental-link entry.
// retail 0x01126AFC, read from the retail image.
extern "C" void __identifier("??_GGen_dtor_007881f0@@UAEPAXI@Z")();
extern "C" void __identifier("?Rva007873A0One@@YAHXZ")();
extern "C" void __identifier("?body@Rva00782D70Body@@QBEHXZ")();
extern "C" void __identifier("?get@Rva007873B0@@QAEPAXXZ")();
extern "C" void __identifier("?Rva00782D90Zero@@YAHXZ")();
extern "C" void * const __identifier("?R2Data01126AFC@@3HA")[5] =
{
	(void *)&__identifier("??_GGen_dtor_007881f0@@UAEPAXI@Z"),
	(void *)&__identifier("?Rva007873A0One@@YAHXZ"),
	(void *)&__identifier("?body@Rva00782D70Body@@QBEHXZ"),
	(void *)&__identifier("?get@Rva007873B0@@QAEPAXXZ"),
	(void *)&__identifier("?Rva00782D90Zero@@YAHXZ"),
};
