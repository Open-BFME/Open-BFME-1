// cl: /DNDEBUG /MD /EHs-c-

class BfmeHandleCX
{
public:
	BfmeHandleCX(void) : m_bfmeThing(0) {}
	void *m_bfmeThing;
};

class Gen_00929A20
{
public:
	char m_bfmeHead[0xB4];
	void *m_bfmeArrays[8];
};

class Gen_0092F070
{
public:
	BfmeHandleCX bfmeGet(int pidx, int pass, int stage) const;
	char m_bfmeHead[0x9C];
	Gen_00929A20 *m_cur;
};

class BfmeThingBUZA
{
public:
	BfmeHandleCX bfmeGoBUZA(int a, int b) const;
};

class Gen_00945B20
{
public:
	BfmeHandleCX bfmeGet(int pidx, int pass, int stage) const;

private:
	Gen_0092F070 *m_model;
};

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in DX8RigidFVFCategoryContainerAddMesh.cpp.
inline __declspec(noinline) BfmeHandleCX Gen_00945B20::bfmeGet(int pidx, int pass, int stage) const
{
	volatile int dead = 0;
	Gen_0092F070 *model = m_model;
	Gen_00929A20 *desc = model->m_cur;
	if (desc->m_bfmeArrays[stage + pass * 2])
		return model->bfmeGet(pidx, pass, stage);
	return ((BfmeThingBUZA *)model)->bfmeGoBUZA(pass, stage);
}

// ?forceGen_00945B20BfmeGet@@YAPAXXZ absent-from-retail
void *forceGen_00945B20BfmeGet()
{
	BfmeHandleCX (Gen_00945B20::*function)(int pidx, int pass, int stage) const = &Gen_00945B20::bfmeGet;
	return *(void **)&function;
}
