// cl: /O2 /GS
// Small bodies that retail reaches through function tables. Each address holds its own
// copy; the owning classes are unknown, so the names stay address-derived.

// Slot 3 of the image fade table at 0x0110C920: the reverse() slot of the transitions.
class Rva0059DD70Transition
{
public:
	void reverse();

private:
	int m_00;
	int m_04;
	char m_isFinished;	// +0x08
	char m_isForward;	// +0x09
};

void Rva0059DD70Transition::reverse()
{
	m_isFinished = 0;
	m_isForward = 0;
}

// Slot 3 of the table at 0x0110CB6C, the object the screen fade factory creates. The
// incremental-link order contradicts the class name ScreenFadeTransition.
class Rva0059F8D0Transition
{
public:
	void reverse();

private:
	int m_00;
	int m_04;
	char m_isFinished;	// +0x08
	char m_isForward;	// +0x09
};

void Rva0059F8D0Transition::reverse()
{
	m_isFinished = 0;
	m_isForward = 0;
}

// Slot 1 of the table at 0x0112BBE8.
class Rva007FA6B0Owner
{
public:
	void setField04( void *value );

private:
	void *m_00;
	void *m_04;
};

void Rva007FA6B0Owner::setField04( void *value )
{
	m_04 = value;
}

// Slot 1 of the table at 0x01126AFC.
int Rva007873A0One()
{
	return 1;
}

// The message slot that ignores its three arguments.
int __stdcall Rva0050E640Zero( int, int, int )
{
	return 0;
}

// Other files call these bodies under the names below. A member wrapper would
// call the body and return, so the jump is written on the symbol itself.
extern "C" void __cdecl __identifier( "?set@?$StringBase@D@@QAEXABV1@@Z" )();
// ??4BfmeSmallScaleDownString@@QAEAAU0@ABU0@@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??4BfmeSmallScaleDownString@@QAEAAU0@ABU0@@Z" )()
{
	__identifier( "?set@?$StringBase@D@@QAEXABV1@@Z" )();
}
extern "C" void __cdecl __identifier( "?concat@?$StringBase@D@@QAEXPBDH@Z" )();
// ?concat@BfmeSmallScaleDownString@@QAEXPBDH@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "?concat@BfmeSmallScaleDownString@@QAEXPBDH@Z" )()
{
	__identifier( "?concat@?$StringBase@D@@QAEXPBDH@Z" )();
}
extern "C" void __cdecl __identifier( "?releaseBuffer@?$StringBase@G@@AAEXXZ" )();
// ??1CountUpBuffer@@QAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1CountUpBuffer@@QAE@XZ" )()
{
	__identifier( "?releaseBuffer@?$StringBase@G@@AAEXXZ" )();
}

extern "C" void __cdecl __identifier( "??4?$_Rb_tree@HU?$pair@$$CBHUGen_t_00424ac0_p12cd@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_00424ac0_p12cd@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_00424ac0_p12cd@@@_STL@@@2@@_STL@@QAEAAV01@ABV01@@Z" )();
// ??4Rva00426C00Tree@@QAEAAV0@ABV0@@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??4Rva00426C00Tree@@QAEAAV0@ABV0@@Z" )()
{
	__identifier( "??4?$_Rb_tree@HU?$pair@$$CBHUGen_t_00424ac0_p12cd@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_00424ac0_p12cd@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_00424ac0_p12cd@@@_STL@@@2@@_STL@@QAEAAV01@ABV01@@Z" )();
}
extern "C" void __cdecl __identifier( "??1?$pair@$$CBUGen_t_00134590_k4@@UGen_t_00134590_p12cd@@@_STL@@QAE@XZ" )();
// ??1Open2Elem138090@@QAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Open2Elem138090@@QAE@XZ" )()
{
	__identifier( "??1?$pair@$$CBUGen_t_00134590_k4@@UGen_t_00134590_p12cd@@@_STL@@QAE@XZ" )();
}
extern "C" void __cdecl __identifier( "??0?$StringBase@D@@AAE@ABV0@@Z" )();
// ??0Rva003631D0String@@QAE@ABV0@@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??0Rva003631D0String@@QAE@ABV0@@Z" )()
{
	__identifier( "??0?$StringBase@D@@AAE@ABV0@@Z" )();
}

// Complete destructors of the classes in HeaderedDeleteDestructors.cpp and
// SizedDeleteDestructors.cpp, each read from the call in its matched ??_G.
extern "C" void __cdecl __identifier( "??1Rva00896060Owner@@QAE@XZ" )();
// ??1Rva00891D40SizedDeleting@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Rva00891D40SizedDeleting@@UAE@XZ" )()
{
	__identifier( "??1Rva00896060Owner@@QAE@XZ" )();
}
extern "C" void __cdecl __identifier( "?clear@Rva008A30A0Object@@QAEXXZ" )();
// ??1Rva00891DA0SizedDeleting@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Rva00891DA0SizedDeleting@@UAE@XZ" )()
{
	__identifier( "?clear@Rva008A30A0Object@@QAEXXZ" )();
}
extern "C" void __cdecl __identifier( "??1Gen_uw_00893e70@@QAE@XZ" )();
// ??1Rva00894350SizedDeleting@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Rva00894350SizedDeleting@@UAE@XZ" )()
{
	__identifier( "??1Gen_uw_00893e70@@QAE@XZ" )();
}
extern "C" void __cdecl __identifier( "??1?$pair@$$CBUGen_t_00894a10_k4@@UGen_t_00894a10_p12cd@@@_STL@@QAE@XZ" )();
// ??1Rva00894A60SizedDeleting@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Rva00894A60SizedDeleting@@UAE@XZ" )()
{
	__identifier( "??1?$pair@$$CBUGen_t_00894a10_k4@@UGen_t_00894a10_p12cd@@@_STL@@QAE@XZ" )();
}
extern "C" void __cdecl __identifier( "??1BfmeDropObjectA@@QAE@XZ" )();
// ??1Rva008952F0SizedDeleting@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Rva008952F0SizedDeleting@@UAE@XZ" )()
{
	__identifier( "??1BfmeDropObjectA@@QAE@XZ" )();
}
extern "C" void __cdecl __identifier( "?bfmeGoVB@BfmeThingVBW@@QAEXXZ" )();
// ??1Rva008960D0SizedDeleting@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Rva008960D0SizedDeleting@@UAE@XZ" )()
{
	__identifier( "?bfmeGoVB@BfmeThingVBW@@QAEXXZ" )();
}
extern "C" void __cdecl __identifier( "??1Q3EhMember0089C900@@QAE@XZ" )();
// ??1Rva008976F0SizedDeleting@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Rva008976F0SizedDeleting@@UAE@XZ" )()
{
	__identifier( "??1Q3EhMember0089C900@@QAE@XZ" )();
}
extern "C" void __cdecl __identifier( "??1Gen_uwm_00899380@@QAE@XZ" )();
// ??1Rva00899500HeaderedDeleting@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Rva00899500HeaderedDeleting@@UAE@XZ" )()
{
	__identifier( "??1Gen_uwm_00899380@@QAE@XZ" )();
}
extern "C" void __cdecl __identifier( "?m@Gen_008996a0@@QAEXXZ" )();
// ??1Rva00899670SizedDeleting@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Rva00899670SizedDeleting@@UAE@XZ" )()
{
	__identifier( "?m@Gen_008996a0@@QAEXXZ" )();
}
extern "C" void __cdecl __identifier( "??1Rva00899EB0Object@@QAE@XZ" )();
// ??1Rva00899E80HeaderedDeleting@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Rva00899E80HeaderedDeleting@@UAE@XZ" )()
{
	__identifier( "??1Rva00899EB0Object@@QAE@XZ" )();
}
extern "C" void __cdecl __identifier( "??1Rva0089A010@@QAE@XZ" )();
// ??1Rva00899FE0HeaderedDeleting@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Rva00899FE0HeaderedDeleting@@UAE@XZ" )()
{
	__identifier( "??1Rva0089A010@@QAE@XZ" )();
}
extern "C" void __cdecl __identifier( "??1Rva0089A410Object@@QAE@XZ" )();
// ??1Rva0089A3E0HeaderedDeleting@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Rva0089A3E0HeaderedDeleting@@UAE@XZ" )()
{
	__identifier( "??1Rva0089A410Object@@QAE@XZ" )();
}
extern "C" void __cdecl __identifier( "??1Rva0089A4E0@@QAE@XZ" )();
// ??1Rva0089A4B0HeaderedDeleting@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Rva0089A4B0HeaderedDeleting@@UAE@XZ" )()
{
	__identifier( "??1Rva0089A4E0@@QAE@XZ" )();
}
extern "C" void __cdecl __identifier( "??1Rva0089A690Object@@QAE@XZ" )();
// ??1Rva0089A660HeaderedDeleting@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Rva0089A660HeaderedDeleting@@UAE@XZ" )()
{
	__identifier( "??1Rva0089A690Object@@QAE@XZ" )();
}
extern "C" void __cdecl __identifier( "??1EvaCheckInfo@@MAE@XZ" )();
// ??1Rva0089A800HeaderedDeleting@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Rva0089A800HeaderedDeleting@@UAE@XZ" )()
{
	__identifier( "??1EvaCheckInfo@@MAE@XZ" )();
}
extern "C" void __cdecl __identifier( "??1Rva0089A9D0Object@@QAE@XZ" )();
// ??1Rva0089A9A0HeaderedDeleting@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Rva0089A9A0HeaderedDeleting@@UAE@XZ" )()
{
	__identifier( "??1Rva0089A9D0Object@@QAE@XZ" )();
}
extern "C" void __cdecl __identifier( "??1Rva0089AB70Object@@QAE@XZ" )();
// ??1Rva0089AB40HeaderedDeleting@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Rva0089AB40HeaderedDeleting@@UAE@XZ" )()
{
	__identifier( "??1Rva0089AB70Object@@QAE@XZ" )();
}
extern "C" void __cdecl __identifier( "?m@Gen_008a11d0@@QAEXXZ" )();
// ??1Rva008A11A0SizedDeleting@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Rva008A11A0SizedDeleting@@UAE@XZ" )()
{
	__identifier( "?m@Gen_008a11d0@@QAEXXZ" )();
}
extern "C" void __cdecl __identifier( "??1Rva008A2C80@@UAE@XZ" )();
// ??1Rva008A3030SizedDeleting@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Rva008A3030SizedDeleting@@UAE@XZ" )()
{
	__identifier( "??1Rva008A2C80@@UAE@XZ" )();
}
extern "C" void __cdecl __identifier( "?m@Gen_008a4cc0@@QAEXXZ" )();
// ??1Rva008A4C90SizedDeleting@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Rva008A4C90SizedDeleting@@UAE@XZ" )()
{
	__identifier( "?m@Gen_008a4cc0@@QAEXXZ" )();
}
extern "C" void __cdecl __identifier( "??1Rva008A9830@@UAE@XZ" )();
// ??1Rva008A9B60SizedDeleting@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Rva008A9B60SizedDeleting@@UAE@XZ" )()
{
	__identifier( "??1Rva008A9830@@UAE@XZ" )();
}
extern "C" void __cdecl __identifier( "??1Rva008B2DF0TailBase@@UAE@XZ" )();
// ??1Rva008B2F20HeaderedDeleting@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Rva008B2F20HeaderedDeleting@@UAE@XZ" )()
{
	__identifier( "??1Rva008B2DF0TailBase@@UAE@XZ" )();
}
extern "C" void __cdecl __identifier( "??1Rva008B3980TailDtor@@UAE@XZ" )();
// ??1Rva008B3A10HeaderedDeleting@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Rva008B3A10HeaderedDeleting@@UAE@XZ" )()
{
	__identifier( "??1Rva008B3980TailDtor@@UAE@XZ" )();
}
extern "C" void __cdecl __identifier( "??1Rva008B58E0@@QAE@XZ" )();
// ??1Rva008B58B0HeaderedDeleting@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Rva008B58B0HeaderedDeleting@@UAE@XZ" )()
{
	__identifier( "??1Rva008B58E0@@QAE@XZ" )();
}
extern "C" void __cdecl __identifier( "??1Gen_008AC620@@QAE@XZ" )();
// ??1Rva008BD7B0SizedDeleting@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Rva008BD7B0SizedDeleting@@UAE@XZ" )()
{
	__identifier( "??1Gen_008AC620@@QAE@XZ" )();
}
extern "C" void __cdecl __identifier( "??1Gen_008BD820@@QAE@XZ" )();
// ??1Rva008BD7F0SizedDeleting@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Rva008BD7F0SizedDeleting@@UAE@XZ" )()
{
	__identifier( "??1Gen_008BD820@@QAE@XZ" )();
}
extern "C" void __cdecl __identifier( "??1Gen_008BD880@@QAE@XZ" )();
// ??1Rva008BD850SizedDeleting@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Rva008BD850SizedDeleting@@UAE@XZ" )()
{
	__identifier( "??1Gen_008BD880@@QAE@XZ" )();
}
extern "C" void __cdecl __identifier( "??1Gen_008BD8E0@@QAE@XZ" )();
// ??1Rva008BD8B0SizedDeleting@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Rva008BD8B0SizedDeleting@@UAE@XZ" )()
{
	__identifier( "??1Gen_008BD8E0@@QAE@XZ" )();
}
extern "C" void __cdecl __identifier( "??1BfmeDerived1285@@QAE@XZ" )();
// ??1Rva008BED90SizedDeleting@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Rva008BED90SizedDeleting@@UAE@XZ" )()
{
	__identifier( "??1BfmeDerived1285@@QAE@XZ" )();
}
extern "C" void __cdecl __identifier( "?m@Gen_008cb5f0@@QAEXXZ" )();
// ??1Rva008CB5C0SizedDeleting@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Rva008CB5C0SizedDeleting@@UAE@XZ" )()
{
	__identifier( "?m@Gen_008cb5f0@@QAEXXZ" )();
}
extern "C" void __cdecl __identifier( "?m@Gen_008cb6c0@@QAEXXZ" )();
// ??1Rva008CB690SizedDeleting@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Rva008CB690SizedDeleting@@UAE@XZ" )()
{
	__identifier( "?m@Gen_008cb6c0@@QAEXXZ" )();
}
extern "C" void __cdecl __identifier( "??1Rva8CB6D0Derived@@UAE@XZ" )();
// ??1Rva008CB760HeaderedDeleting@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Rva008CB760HeaderedDeleting@@UAE@XZ" )()
{
	__identifier( "??1Rva8CB6D0Derived@@UAE@XZ" )();
}
extern "C" void __cdecl __identifier( "??1Rva008CBA20@@QAE@XZ" )();
// ??1Rva008CB9F0HeaderedDeleting@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Rva008CB9F0HeaderedDeleting@@UAE@XZ" )()
{
	__identifier( "??1Rva008CBA20@@QAE@XZ" )();
}
extern "C" void __cdecl __identifier( "??1Rva008CBAD0@@QAE@XZ" )();
// ??1Rva008CBAA0HeaderedDeleting@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Rva008CBAA0HeaderedDeleting@@UAE@XZ" )()
{
	__identifier( "??1Rva008CBAD0@@QAE@XZ" )();
}
extern "C" void __cdecl __identifier( "??1Rva008A5500@@QAE@XZ" )();
// ??1Rva008CBB50HeaderedDeleting@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Rva008CBB50HeaderedDeleting@@UAE@XZ" )()
{
	__identifier( "??1Rva008A5500@@QAE@XZ" )();
}
extern "C" void __cdecl __identifier( "??1Rva008CBDA0Object@@QAE@XZ" )();
// ??1Rva008CBD70HeaderedDeleting@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Rva008CBD70HeaderedDeleting@@UAE@XZ" )()
{
	__identifier( "??1Rva008CBDA0Object@@QAE@XZ" )();
}
extern "C" void __cdecl __identifier( "??1Rva008D5F70@@QAE@XZ" )();
// ??1Rva008D6260HeaderedDeleting@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Rva008D6260HeaderedDeleting@@UAE@XZ" )()
{
	__identifier( "??1Rva008D5F70@@QAE@XZ" )();
}
extern "C" void __cdecl __identifier( "??1Rva008D5FD0TailDtor@@UAE@XZ" )();
// ??1Rva008D62C0HeaderedDeleting@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Rva008D62C0HeaderedDeleting@@UAE@XZ" )()
{
	__identifier( "??1Rva008D5FD0TailDtor@@UAE@XZ" )();
}
extern "C" void __cdecl __identifier( "??1Rva008D5FF0TailDtor@@UAE@XZ" )();
// ??1Rva008D6320HeaderedDeleting@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Rva008D6320HeaderedDeleting@@UAE@XZ" )()
{
	__identifier( "??1Rva008D5FF0TailDtor@@UAE@XZ" )();
}

// GhostObject overrides of the virtual base table 0x0111CF8C, and the sound list
// destructor EvaCheckInfo calls at 0x0089CC70.
extern "C" void __cdecl __identifier( "?get@Rva001B3A60Address@@QBEPAXXZ" )();
// ?rva001B3A60@GhostObject@@UBEPAXXZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "?rva001B3A60@GhostObject@@UBEPAXXZ" )()
{
	__identifier( "?get@Rva001B3A60Address@@QBEPAXXZ" )();
}
extern "C" void __cdecl __identifier( "?get@Rva001B3A70Address@@QBEPAXXZ" )();
// ?rva001B3A70@GhostObject@@UBEPAXXZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "?rva001B3A70@GhostObject@@UBEPAXXZ" )()
{
	__identifier( "?get@Rva001B3A70Address@@QBEPAXXZ" )();
}
extern "C" void __cdecl __identifier( "?get@Rva001B3A80FloatField@@QBEMXZ" )();
// ?rva001B3A80@GhostObject@@UBEMXZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "?rva001B3A80@GhostObject@@UBEMXZ" )()
{
	__identifier( "?get@Rva001B3A80FloatField@@QBEMXZ" )();
}
extern "C" void __cdecl __identifier( "?m@Gen_001b3e30@@QAEXH@Z" )();
// ?rva001B3E30@GhostObject@@UAEXH@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "?rva001B3E30@GhostObject@@UAEXH@Z" )()
{
	__identifier( "?m@Gen_001b3e30@@QAEXH@Z" )();
}
extern "C" void __cdecl __identifier( "?m@Gen_001b3e50@@QAEHXZ" )();
// ?rva001B3E50@GhostObject@@UBEHXZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "?rva001B3E50@GhostObject@@UBEHXZ" )()
{
	__identifier( "?m@Gen_001b3e50@@QAEHXZ" )();
}
extern "C" void __cdecl __identifier( "??1Q4Sub00C9CC70@@QAE@XZ" )();
// ??1BfmeEvaSideSoundsArray@@QAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1BfmeEvaSideSoundsArray@@QAE@XZ" )()
{
	__identifier( "??1Q4Sub00C9CC70@@QAE@XZ" )();
}
