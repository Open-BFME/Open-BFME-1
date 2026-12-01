// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for GameSpyLoadScreen.
// Vtable 0x00CF9B44 slots name this class (?update@GameSpyLoadScreen@@UAEXH@Z); its slot zero routes
// through ILT 0x00023F65 to this 30-byte wrapper, whose complete destructor
// route ILT 0x00041272 reaches cleanup body 0x00490AC0.

// symbols.csv pins the protected complete destructor to 0x00041272, the rowed
// five-byte incremental-link thunk ?j_00041272 (target 0x00490AC0) that the
// vtable's slot zero route uses; the wrapper here needs that one body.
#pragma comment(linker, "/alternatename:??1GameSpyLoadScreen@@MAE@XZ=?j_00041272@@YAXXZ")

class GameSpyLoadScreen
{
protected:
	virtual ~GameSpyLoadScreen();
private:
	friend void forceGameSpyLoadScreenDeletingDestructor();
};

void forceGameSpyLoadScreenDeletingDestructor()
{
	GameSpyLoadScreen value;
}
