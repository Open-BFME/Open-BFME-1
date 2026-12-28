// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport
//
// Retail 0x0018B9A0 / 0x0018B950: vector<ObjectID> at +0x04.  addObjectID is
// the inlined push_back; addObject extracts Object::m_id at +0x74 and then
// does the same push.  ilt_oracle.py confirms both as Squad's methods, like
// their siblings 0x0018B520 (isOnSquad) and 0x0018B620 (removeObject).

#include <vector>

#include "../../../Include/Common/ObjectID.h"




// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Object.h
class Object
{
public:
	ObjectID getID() const { return m_id; }

	unsigned char m_pad[ 0x74 ];
	ObjectID m_id;
};

class Squad
{
public:
	void addObjectID( ObjectID id );
	void addObject( Object *objectToAdd );

private:
	int m_vptr;
	_STL::vector<ObjectID> m_ids;
};

void Squad::addObjectID( ObjectID id )
{
	m_ids.push_back( id );
}

void Squad::addObject( Object *objectToAdd )
{
	if ( objectToAdd )
		m_ids.push_back( objectToAdd->getID() );
}
