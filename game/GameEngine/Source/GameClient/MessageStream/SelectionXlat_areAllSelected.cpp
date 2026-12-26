// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /DBFME_STLP_NODE_ALLOC /Iinputs/reference/shims/stlp_nodealloc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad
// stlport
#define Matrix4x4 Matrix4
#include "PreRTS.h"
#include <list>
#include <hash_map>

class Drawable;
typedef std::list<Drawable *> DrawableList;
typedef std::list<Drawable *>::const_iterator DrawableListCIt;

class BFMESelectionRedirectTemplate : public Overridable
{
private:
	unsigned char m_opaque[0xD4 - sizeof(Overridable)];
	UnsignedInt m_flags;
public:
	__forceinline UnsignedInt getFlags() const { return m_flags; }
};

class BFMESelectionRedirect
{
private:
	const BFMESelectionRedirectTemplate *m_template;
public:
	virtual void slot00() = 0;
	virtual void slot04() = 0;
	virtual void slot08() = 0;
	virtual void slot0C() = 0;
	virtual void slot10() = 0;
	virtual void slot14() = 0;
	virtual void slot18() = 0;
	virtual void slot1C() = 0;
	virtual void slot20() = 0;
	virtual void slot24() = 0;
	virtual Drawable *selectionDrawable() = 0;

	__forceinline const BFMESelectionRedirectTemplate *getTemplate() const
	{
		const Overridable *value = reinterpret_cast<const Overridable *>(m_template);
		if (value == 0)
			return 0;
		if (value->getNextOverride() != 0)
			value = value->getFinalOverride();
		return reinterpret_cast<const BFMESelectionRedirectTemplate *>(value);
	}
};

class BFMESelectionObject
{
private:
	unsigned char m_opaque[0x214];
	BFMESelectionRedirect *m_selectionRedirect;
public:
	__forceinline BFMESelectionRedirect *getSelectionRedirect() const { return m_selectionRedirect; }
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/Drawable.h
class Drawable
{
public:
	unsigned char m_beforeObject[0xFC];
	BFMESelectionObject *m_object;
	unsigned char m_beforeSelected[0x3AC - 0x100];
	Bool m_selected;
};

Bool areAllSelected(const DrawableList& listToCheck)
{
	DrawableListCIt it;
	Drawable *draw;
	for (it = listToCheck.begin(); it != listToCheck.end(); ++it) {
		draw = *it;
		if (draw == 0)
			continue;
		if (draw->m_object != 0) {
			BFMESelectionRedirect *redirect = draw->m_object->getSelectionRedirect();
			if (redirect != 0) {
				const BFMESelectionRedirectTemplate *redirectTemplate = redirect->getTemplate();
				if ((redirectTemplate->getFlags() & 0x1000) != 0) {
					Drawable *replacement = redirect->selectionDrawable();
					if (replacement != 0)
						draw = replacement;
				}
			}
		}
		if (!draw->m_selected)
			return FALSE;
	}
	return TRUE;
}

class ThingTemplate;
namespace _STL {
template <> struct hash<const ThingTemplate *>
{
	size_t operator()(const ThingTemplate *value) const
	{
		return reinterpret_cast<size_t>(value);
	}
};
}
// Retail's _M_insert for this map is the 111-byte body at 0x005B7CE0, reached
// through the incremental-link thunk at 0x00010488 that symbols.csv pins this
// name to (pin_consistency.py: consistent, route 0x005B7CE0, extent 111
// matched). The byte-true body is matched in Libraries/Source/WWVegas/WWLib/
// Open2Twins004.cpp under its placeholder row; stock STLport instantiates a
// different 76-byte shape here, and this TU is its only definer, so the link
// kept the wrong copy. Declare the specialization without a body so this TU
// emits no copy, and bind the name to the pinned ILT thunk that
// game/gen_small/thunks_007.cpp already defines as ?j_00010488@@YAXXZ (the
// body at this name's pinned address, so the alias is not a different body).
#pragma comment(linker, "/alternatename:?_M_insert@?$hashtable@U?$pair@QBVThingTemplate@@_N@_STL@@PBVThingTemplate@@U?$hash@PBVThingTemplate@@@2@U?$_Select1st@U?$pair@QBVThingTemplate@@_N@_STL@@@2@U?$equal_to@PBVThingTemplate@@@2@V?$allocator@U?$pair@QBVThingTemplate@@_N@_STL@@@2@@_STL@@QAEAAU?$pair@QBVThingTemplate@@_N@2@ABU32@@Z=?j_00010488@@YAXXZ")
namespace _STL {
template <>
pair<const ThingTemplate *const, Bool> &hashtable<
	pair<const ThingTemplate *const, Bool>, const ThingTemplate *, hash<const ThingTemplate *>,
	_Select1st<pair<const ThingTemplate *const, Bool> >, equal_to<const ThingTemplate *>,
	allocator<pair<const ThingTemplate *const, Bool> > >::_M_insert(const pair<const ThingTemplate *const, Bool> &);
}

typedef std::hash_map<const ThingTemplate *, Bool> SelectCountMap;

Bool &selectionCountFor(SelectCountMap &counts, const ThingTemplate *thingTemplate)
{
	return counts[thingTemplate];
}
