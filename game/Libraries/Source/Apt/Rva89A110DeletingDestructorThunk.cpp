// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
extern void (__cdecl *TheBfmeFree)(void *block, unsigned int bytes);

#include "Rva89A110DeletingDestructorThunk.h"

void *Rva89A110DeletingDestructorThunk::destroyAndMaybeDelete(unsigned int flags)
{
	destroyBody();
	if (flags & 1)
		TheBfmeFree(this, 8);
	return this;
}

void *Rva0089A280::destroyAndMaybeDelete(unsigned int flags)
{
	destroyBody();
	if (flags & 1)
		TheBfmeFree(this, 8);
	return this;
}
