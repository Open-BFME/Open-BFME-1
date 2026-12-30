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
