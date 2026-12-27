#ifndef BFME_TABLE_SLOT_H
#define BFME_TABLE_SLOT_H

// Virtuals that put a matched body into a vftable slot when the ledger defines
// that body under another name.
//
// BFME_TABLE_BASE goes into the class whose table the slots belong to.
// BFME_TABLE_SLOT is a plain jump to SYMBOL.  tableSelf() hands the body the
// pointer the caller passed: a cast to a second base would add a null check.
// Declare SYMBOL first: extern "C" void __identifier("...")() throw(...);

#define BFME_TABLE_BASE __forceinline void *tableSelf() { return this; }

#define BFME_TABLE_SLOT( METHOD, BASE, SYMBOL )                               \
	virtual void METHOD()                                                     \
	{                                                                         \
		struct __single_inheritance Body {};                                  \
		union { void (*symbol)(); void (Body::*member)(); } call;             \
		call.symbol = &__identifier( SYMBOL );                                \
		(reinterpret_cast<Body *>(BASE::tableSelf())->*call.member)();         \
	}

#endif
