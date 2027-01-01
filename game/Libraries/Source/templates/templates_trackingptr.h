#pragma once

// EA's TrackingPtr, a pointer that its object keeps in a list. WorldBuilder names this file, and BFME 2's
// WorldBuilder names AddTrackingPtr, RemoveTrackingPtr and operator->. Retail's thunk table confirms the
// constructors, the destructor, the assignment and RemoveTrackingPtr for FXParticleSystem::ParticleSystem.
// m_firstTrackingPtr and m_lastTrackingPtr, the ends of the list in the object, are this repo's names, like
// m_previous and m_next.
// See targets/game/reverse/identity_evidence/templates-trackingptr.md.
template <class T>
class TrackingPtr
{
public:
	TrackingPtr() : m_obj( 0 ), m_previous( 0 ), m_next( 0 ) {}
	TrackingPtr( T *obj ) : m_obj( obj )
	{
		if( m_obj )
			AddTrackingPtr();
		else
		{
			m_next = 0;
			m_previous = 0;
		}
	}
	TrackingPtr( const TrackingPtr &that ) : m_obj( that.m_obj )
	{
		if( m_obj )
			AddTrackingPtr();
		else
		{
			m_next = 0;
			m_previous = 0;
		}
	}
	~TrackingPtr()
	{
		if( m_obj )
			RemoveTrackingPtr();
	}

	TrackingPtr &operator=( const TrackingPtr &that )
	{
		if( this != &that )
		{
			if( m_obj )
				RemoveTrackingPtr();
			m_obj = that.m_obj;
			if( m_obj )
				AddTrackingPtr();
		}
		return *this;
	}

	// Not defined here: with a null m_obj, retail returns the object that 0x005CFF50 supplies, and that
	// function's name is not known.
	T *operator->() const;

	T *m_obj;
	TrackingPtr *m_previous;
	TrackingPtr *m_next;

private:
	void AddTrackingPtr()
	{
		TrackingPtr *&last = m_obj->m_lastTrackingPtr;
		m_previous = last;
		m_next = 0;
		last = this;
		if( m_previous )
			m_previous->m_next = this;
		else
			m_obj->m_firstTrackingPtr = this;
	}
	void RemoveTrackingPtr()
	{
		if( m_previous )
			m_previous->m_next = m_next;
		else
			m_obj->m_firstTrackingPtr = m_next;
		if( m_next )
			m_next->m_previous = m_previous;
		else
			m_obj->m_lastTrackingPtr = m_previous;
		m_previous = 0;
		m_next = 0;
	}
};
