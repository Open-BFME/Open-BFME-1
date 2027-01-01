// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/GameEngine/Source/Common/System
// stlport
// Squad::xfer, retail 0x0018BF80 (274 bytes): slot 3 (BFME's Snapshot xfer
// slot) of Squad's vftable 0x01083E78, the only table holding it. Zero Hour
// Squad.cpp's xfer through BFME's Xfer interface: a light CRC skips it, the
// count goes through the unsigned-short overload, and saving is asked of the
// Xfer directly.
#include "../../../../Libraries/Source/xfer/xfer.h"
#include <vector>

struct BfmeFormattedText
{
	void *text;
	int tag;
};

class XferException
{
public:
	XferException(int tag, const char *format, ...);
	XferException(const XferException &that);
	~XferException(void);
	char *text;
	int tag;
};

// The XferException throw record at VA 0x011DFE5C is recorded as
// ?g_guardTargetTypeThrowInfo@@3HA. A throw expression would mint the compiler's
// private name for it, so the exception is built in eight bytes of stack
// storage and thrown through the recorded name.
extern void __declspec(noreturn) __stdcall _CxxThrowException(void *, void *);
extern int g_guardTargetTypeThrowInfo;
struct XferErrorStorage { char *text; int tag; };
#define THROW_XFER_EXCEPTION(args) do { XferErrorStorage xferErrorStorage; \
	((XferException *)&xferErrorStorage)->XferException::XferException args; \
	_CxxThrowException(&xferErrorStorage, &g_guardTargetTypeThrowInfo); } while (0)

struct XferVersion : public Xfer::Version
{
	XferVersion(unsigned char version, unsigned char currentVersion)
	{
		data[0] = version;
		data[1] = currentVersion;
	}
};

#include "../../../Include/Common/ObjectID.h"




class Xfer; class MidVirtualSlot90Receiver; Xfer &Rva0010C3C0(MidVirtualSlot90Receiver *receiver, void *value);

class Object;

typedef _STL::vector<ObjectID> VecObjectID;
typedef VecObjectID::iterator VecObjectIDIt;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Squad.h
class Squad
{
protected:
	virtual void xfer( Xfer *xfer );

private:
	VecObjectID m_objectIDs;						// +0x04
	_STL::vector<Object *> m_objectsCached;			// +0x10
};

// ?xfer@Squad@@MAEXPAVXfer@@@Z
void Squad::xfer( Xfer *xfer )
{
	if( xfer->IsLightCRC() )
		return;

	// version
	{
		XferVersion version( 1, 1 );
		*xfer == version;
	}

	// length of object ID list
	unsigned short objectCount = m_objectIDs.size();
	*xfer == objectCount;

	// object id elements
	ObjectID objectID;
	if( xfer->IsStoring() )
	{

		// save each object id
		VecObjectIDIt it;
		for( it = m_objectIDs.begin(); it != m_objectIDs.end(); ++it )
		{

			// save object ID
			objectID = *it;
			Rva0010C3C0((MidVirtualSlot90Receiver *)xfer, &objectID );

		}  // end for, it

	}  // end if, save
	else
	{

		// the cached objects list should be empty
		if( m_objectsCached.size() != 0 )
		{
			THROW_XFER_EXCEPTION((5, 0));
		}  // end of

		// read all items
		for( unsigned short i = 0; i < objectCount; ++i )
		{

			// read id
			Rva0010C3C0((MidVirtualSlot90Receiver *)xfer, &objectID );

			// put on list
			m_objectIDs.push_back( objectID );

		}  // end for, i

	}  // end else, load

}  // end xfer
