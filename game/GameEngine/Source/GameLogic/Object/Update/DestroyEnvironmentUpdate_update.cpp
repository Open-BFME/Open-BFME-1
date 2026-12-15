// cl: /DNDEBUG /MD /EHsc
// DestroyEnvironmentUpdate::update, retail 0x0028D2D0, 155 bytes.
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// Constructor 0x0028CD70 installs vtable 0x010BDAB0 at primary+0x10; slot 0
// routes here. `this` is that UpdateModuleInterface address.

#include "../../../../Include/GameLogic/Module/UpdateSleepTime.h"





class Object;

class GameLogic
{
public:
	Object *findObjectByID(int id);

	unsigned char m_pad[0x3C];
	unsigned int m_frame;
};

extern GameLogic *TheGameLogic;


class DestroyEnvironmentUpdateModuleData
{
public:
	void *m_vtable;
	unsigned int m_gap4;
	unsigned int m_startDelay;
	unsigned int m_duration;
};

class BfmeDestroyable
{
public:
	virtual void slot0(int);
	virtual void apply(float value);
};

class BfmeModuleInterface
{
public:
#define BFME_MODULE_SLOT(n) virtual void slot##n();
	BFME_MODULE_SLOT(00) BFME_MODULE_SLOT(01) BFME_MODULE_SLOT(02) BFME_MODULE_SLOT(03)
	BFME_MODULE_SLOT(04) BFME_MODULE_SLOT(05) BFME_MODULE_SLOT(06) BFME_MODULE_SLOT(07)
	BFME_MODULE_SLOT(08) BFME_MODULE_SLOT(09) BFME_MODULE_SLOT(10) BFME_MODULE_SLOT(11)
	BFME_MODULE_SLOT(12) BFME_MODULE_SLOT(13) BFME_MODULE_SLOT(14) BFME_MODULE_SLOT(15)
	BFME_MODULE_SLOT(16) BFME_MODULE_SLOT(17) BFME_MODULE_SLOT(18) BFME_MODULE_SLOT(19)
	BFME_MODULE_SLOT(20) BFME_MODULE_SLOT(21) BFME_MODULE_SLOT(22) BFME_MODULE_SLOT(23)
	BFME_MODULE_SLOT(24) BFME_MODULE_SLOT(25) BFME_MODULE_SLOT(26) BFME_MODULE_SLOT(27)
	BFME_MODULE_SLOT(28) BFME_MODULE_SLOT(29)
#undef BFME_MODULE_SLOT
	virtual BfmeDestroyable *bfmeFind();
};

// TU-local copy of retail 0x0028CCD0 (matched in Bfme5OwnedObjectRelease.cpp): compiled
// with its caller so the private EAX convention is reproduced instead of a cross-TU call.
// absent-from-retail copy.
// @ai-edited
static __declspec(noinline) BfmeDestroyable *bfmeFindModule(Object *obj)
{
	for (char **u = *reinterpret_cast<char ***>(reinterpret_cast<char *>(obj) + 0x1F0); *u; ++u) {
		BfmeDestroyable *found = reinterpret_cast<BfmeModuleInterface *>(*u + 0xC)->bfmeFind();
		if (found)
			return found;
	}
	return 0;
}
int rva0028D0C0();

class Gen_0028CF50
{
public:
	void bfmeRelease();
};

class DestroyEnvironmentUpdate
{
public:
	virtual UpdateSleepTime update();
};


// ?update@DestroyEnvironmentUpdate@@UAE?AW4UpdateSleepTime@@XZ
UpdateSleepTime DestroyEnvironmentUpdate::update()
{
	unsigned char *self = (unsigned char *)this;
	DestroyEnvironmentUpdateModuleData *data =
		*(DestroyEnvironmentUpdateModuleData **)(self - 0x0C);
	if (data == 0)
	{
		_ReadWriteBarrier();
		return UPDATE_SLEEP_FOREVER;
	}

	unsigned int *objectId = (unsigned int *)(self + 0x14);
	if (*objectId == 0)
	{
		unsigned int spawned = (unsigned int)rva0028D0C0();
		*objectId = spawned;
		if (spawned == 0)
			return UPDATE_SLEEP_FOREVER;
	}

	GameLogic *logic = TheGameLogic;
	unsigned int elapsed = logic->m_frame - *(unsigned int *)(self + 0x10);
	unsigned int startDelay = data->m_startDelay;
	if (elapsed < startDelay)
		return (UpdateSleepTime)(startDelay - elapsed);

	if (elapsed - startDelay >= data->m_duration)
	{
		((Gen_0028CF50 *)(self - 0x10))->bfmeRelease();
		return UPDATE_SLEEP_NONE;
	}

	Object *object = logic->findObjectByID((int)*objectId);
	if (object != 0)
	{
		BfmeDestroyable *module = bfmeFindModule(object);
		if (module != 0)
			module->apply(-1.0f / (float)(unsigned int)data->m_duration);
	}
	return UPDATE_SLEEP_NONE;
}
