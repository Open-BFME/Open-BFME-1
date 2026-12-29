#ifndef BFME_DELETING_BODY_H
#define BFME_DELETING_BODY_H

// The deleting destructor of a class whose identity is unknown: it calls the
// matched destructor body DTOR, frees the object when bit 0 of the flags is
// set and returns it.  NAME keeps the address of the retail body.
//
// The explicit instantiation emits a shared copy, so that table slots in several
// units can name it: "?destroy@?$NAME@$0A@@@QAEPAXI@Z".

#define BFME_DELETING_BODY( NAME, DTOR )                                      \
	extern "C" void __identifier( DTOR )() throw( ... );                      \
	template < int UNUSED > struct NAME                                       \
	{                                                                         \
		void *destroy( unsigned int flags );                                  \
	};                                                                        \
	template < int UNUSED > void *NAME< UNUSED >::destroy( unsigned int flags ) \
	{                                                                         \
		struct __single_inheritance Body {};                                  \
		union { void (*symbol)(); void (Body::*member)(); } call;             \
		call.symbol = &__identifier( DTOR );                                  \
		(reinterpret_cast<Body *>(this)->*call.member)();                     \
		if( flags & 1 )                                                       \
			::operator delete( this );                                        \
		return this;                                                          \
	}                                                                         \
	template struct NAME< 0 >;

#endif
