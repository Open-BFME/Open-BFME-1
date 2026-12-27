// cl: /DNDEBUG
//
// 0x003C0610 (139B). Posts the two load-game fade steps onto the timed-op
// list at 0x012ED584: parchmentMapFadeLoadGame via ILT 0x004283DF, then
// soloMordorFadeLoadGame via ILT 0x004470E1. Same key 0x012ED588 both times.
// Wrapper/holder are the Rva003BE8F0 / Rva003C00B0 pair (vftable 0x010EDB7C),
// defined locally so `new Wrapper(slot)` inlines; poster is the ILT at
// 0x0000FC72 (body 0x0007BA90). Slot immediates are the ILTs, not the bodies.

#include "../../../Include/Common/bfme_table_slot.h"

extern "C" void __identifier("??_GLoadGameFadeWrapper@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?forward@Rva003BE920Object@@QAEXHH@Z")() throw(...);

struct LoadGameFadeSlot
{
	LoadGameFadeSlot(void *fn) : m_fn(fn) {}

	void *m_fn;
};

class LoadGameFadeWrapperHead
{
public:
	LoadGameFadeWrapperHead() throw() : m_refCount(0) {}
	BFME_TABLE_BASE
	virtual void functor0() = 0;
	virtual void functor1() = 0;

	unsigned int m_refCount;
};

class LoadGameFadeWrapper : public LoadGameFadeWrapperHead
{
public:
	BFME_TABLE_SLOT( functor0, LoadGameFadeWrapperHead, "??_GLoadGameFadeWrapper@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( functor1, LoadGameFadeWrapperHead, "?forward@Rva003BE920Object@@QAEXHH@Z" )
	__forceinline LoadGameFadeWrapper(const LoadGameFadeSlot &slot) throw()
		: m_slot(slot) {}

	LoadGameFadeSlot m_slot;
};

class LoadGameFadeHolder
{
public:
	__forceinline LoadGameFadeHolder(LoadGameFadeSlot binding) throw()
	{
		m_ptr = new LoadGameFadeWrapper(binding);
		if (m_ptr != 0)
			m_ptr->m_refCount++;
	}
	~LoadGameFadeHolder() {}

	LoadGameFadeWrapper *m_ptr;
};

bool postTimedOp(LoadGameFadeHolder holder, void *key);

extern unsigned fadeQueueKey;
extern "C" void __identifier("?parchmentMapFadeLoadGame@@YAHH_N@Z")();
extern "C" void __identifier("?soloMordorFadeLoadGame@@YAHH_N@Z")();

// ?postLoadGameFadeSteps@@YAXXZ
void postLoadGameFadeSteps()
{
	postTimedOp(
		LoadGameFadeSlot(reinterpret_cast<void *>(&__identifier("?parchmentMapFadeLoadGame@@YAHH_N@Z"))),
		&fadeQueueKey);
	postTimedOp(
		LoadGameFadeSlot(reinterpret_cast<void *>(&__identifier("?soloMordorFadeLoadGame@@YAHH_N@Z"))),
		&fadeQueueKey);
}
