#pragma once

// EA's ReferencePtr, a pointer that counts references to its object. WorldBuilder names this file, and
// its copies of operator-> and operator* check m_obj != NULL with the lines 0xCF and 0xD6 of it. BFME 2's
// WorldBuilder names the class and the types it is used with. What EA calls the object's two counting
// functions is not known; Add_Ref and Release_Ref are this repo's names.
// See targets/game/reverse/identity_evidence/templates-referenceptr.md.
template <class T>
class ReferencePtr
{
public:
	ReferencePtr() : m_obj( 0 ) {}
	ReferencePtr( T *obj ) : m_obj( obj )
	{
		if( m_obj )
			m_obj->Add_Ref();
	}
	ReferencePtr( const ReferencePtr &that ) : m_obj( that.m_obj )
	{
		if( m_obj )
			m_obj->Add_Ref();
	}
	~ReferencePtr()
	{
		if( m_obj )
			m_obj->Release_Ref();
	}

	ReferencePtr &operator=( const ReferencePtr &that )
	{
		if( that.m_obj )
			that.m_obj->Add_Ref();
		if( m_obj )
			m_obj->Release_Ref();
		m_obj = that.m_obj;
		return *this;
	}

	T *operator->() const { return m_obj; }
	T &operator*() const { return *m_obj; }

	T *m_obj;
};
