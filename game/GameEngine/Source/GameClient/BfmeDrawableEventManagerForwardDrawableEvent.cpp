// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// Candidate for the drawable-event manager forwarder at retail 0x006CCC50.

#include "../../../Libraries/Source/string/StringBase.h"

#include "../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

#include "../../Include/Common/DrawableID.h"




extern "C" void __identifier("?addElement006F9A90@Rva006F9900Owner@@QAEPAVBaseHeightMapFloorElement@@HVAsciiString@@EE@Z")() throw(...);

class Gen006CCC50EventTarget
{
public:
	void dispatch(DrawableID id, AsciiString text,
		unsigned char secondSelector, unsigned char firstSelector);
};

class BfmeDrawableEventManager
{
public:
	void forwardDrawableEvent(DrawableID id, const void *text,
		unsigned char secondSelector, unsigned char firstSelector);

private:
	char m_beforeTarget[0x30a4];
	Gen006CCC50EventTarget *m_target;
};

void BfmeDrawableEventManager::forwardDrawableEvent(DrawableID id,
	const void *text, unsigned char secondSelector,
	unsigned char firstSelector)
{
	BfmeDrawableEventManager *self = this;
	if (self->m_target != 0)
	{
		typedef void (Gen006CCC50EventTarget::*MemberThunk)(DrawableID,
			AsciiString, unsigned char, unsigned char);
		union
		{
			void (*function)(void);
			MemberThunk member;
		} thunk;
		thunk.function = __identifier("?addElement006F9A90@Rva006F9900Owner@@QAEPAVBaseHeightMapFloorElement@@HVAsciiString@@EE@Z");
		(self->m_target->*thunk.member)(id,
			*(const AsciiString *)text, secondSelector, firstSelector);
	}
}
