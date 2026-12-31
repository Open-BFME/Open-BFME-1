#ifndef RVA89A110_DELETING_DESTRUCTOR_THUNK_H
#define RVA89A110_DELETING_DESTRUCTOR_THUNK_H

// Retail tables 01136178 and 011361B8 each have a separate slot 13
// and a separate complete cleanup. Both delete eight-byte values.
struct Rva89A110DeletingDestructorThunk
{
	void destroyBody();
	void *destroyAndMaybeDelete(unsigned int flags);
};

struct Rva0089A280
{
	void destroyBody();
	void *destroyAndMaybeDelete(unsigned int flags);
};

#endif
