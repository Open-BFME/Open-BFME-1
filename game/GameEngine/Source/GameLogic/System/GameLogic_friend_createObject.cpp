// The body at retail RVA 0x003830C0 creates an Object through GameLogic.
// ThingFactory::newObject calls this body through ILT 0x000168DD.
// Thirteen named callers identify ThingFactory::newObject.
// The retail newObj debug string identifies the same method.
// The allocator requests 0x3C4 bytes.
// The body calls the Object constructor at retail RVA 0x001D29A0.
// The constructor receives four caller arguments and a trailing 1, the flag the
// compiler adds because Object has a virtual base.
// Both decorations are confirmed by retail's thunk table; the evidence is in
// targets/game/reverse/identity_evidence/003830c0-object-status-mask-spelling.md.
#include "../../../Include/Common/ScalarTypes.h"

enum ObjectStatusType
{
	OBJECT_STATUS_NONE = 0
};

enum ObjectID
{
	INVALID_ID = 0
};

template <int N, class E>
class BitFlags
{
public:
	UnsignedInt m_words[( N + 31 ) / 32];
};

typedef BitFlags<86, ObjectStatusType> ObjectStatusMaskType;

class ThingTemplate;
class Team;

class Rva00C9EDB8VirtualBase
{
	char m_unmodelled[ 4 ];
};

class Object : public virtual Rva00C9EDB8VirtualBase
{
public:
	Object( const ThingTemplate *p1, const ObjectStatusMaskType &p2,
		Team *p3, ObjectID p4 );

private:
	char m_unmodelled[ 0x3C4 - 8 ];
};

class GameLogic
{
public:
	Object *friend_createObject( const ThingTemplate *,
		const ObjectStatusMaskType &, Team *, ObjectID );
};

// ?friend_createObject@GameLogic@@QAEPAVObject@@PBVThingTemplate@@ABV?$BitFlags@$0FG@W4ObjectStatusType@@@@PAVTeam@@W4ObjectID@@@Z
Object *GameLogic::friend_createObject( const ThingTemplate *p1,
	const ObjectStatusMaskType &p2, Team *p3, ObjectID p4 )
{
	return new Object( p1, p2, p3, p4 );
}
