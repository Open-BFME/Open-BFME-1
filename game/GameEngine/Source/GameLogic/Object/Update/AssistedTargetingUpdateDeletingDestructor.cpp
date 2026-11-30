// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for AssistedTargetingUpdate.
// Vtable 0x00CBACD4 slots name this class (?getClassMemoryPool@AssistedTargetingUpdate@@CAPAVMemoryPool@@XZ); its slot zero routes
// through ILT 0x00005957 to this 30-byte wrapper, whose complete destructor
// route ILT 0x00044A21 reaches cleanup body 0x0027FAF0.


// ??1AssistedTargetingUpdate@@MAE@XZ is pinned at 0x00044A21, the ILT row ?j_00044a21@@YAXXZ; nothing defines the name, so bind
// it to that row (the address retail calls) instead of adding a second voice.
#pragma comment(linker, "/alternatename:??1AssistedTargetingUpdate@@MAE@XZ=?j_00044a21@@YAXXZ")
class AssistedTargetingUpdate
{
protected:
	virtual ~AssistedTargetingUpdate();
private:
	friend void forceAssistedTargetingUpdateDeletingDestructor();
};

void forceAssistedTargetingUpdateDeletingDestructor()
{
	AssistedTargetingUpdate value;
}
