// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for BaseUpgrade.
// Vtable 0x00CCC0EC slots name this class (?getModuleNameKey@BaseUpgrade@@UBE?AW4NameKeyType@@XZ); its slot zero routes
// through ILT 0x0000DEF9 to this 30-byte wrapper, whose complete destructor
// route ILT 0x0001A785 reaches cleanup body 0x002D3770.


// ??1BaseUpgrade@@MAE@XZ is pinned at 0x0001A785, the ILT row ?j_0001a785@@YAXXZ; nothing defines the name, so bind
// it to that row (the address retail calls) instead of adding a second voice.
#pragma comment(linker, "/alternatename:??1BaseUpgrade@@MAE@XZ=?j_0001a785@@YAXXZ")
class BaseUpgrade
{
protected:
	virtual ~BaseUpgrade();
private:
	friend void forceBaseUpgradeDeletingDestructor();
};

void forceBaseUpgradeDeletingDestructor()
{
	BaseUpgrade value;
}
