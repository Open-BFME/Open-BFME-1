// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /DBFME_STLP_NODE_ALLOC /Iinputs/reference/shims/stlp_nodealloc /Iinputs/reference/shims/asciistring_outofline /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main
// stlport
#pragma comment(linker, "/alternatename:?getListName@ObjectTypes@@QBEABVAsciiString@@XZ=?j_0003eae0@@YAXXZ")
// Retail's containers use STLport's node allocator (see inputs/reference/shims/stlp_nodealloc), so the vector COMDATs this TU emits match the retail-shaped copies.
#define Matrix4x4 Matrix4  // BFME renamed it
#define __PLACEMENT_VEC_NEW_INLINE  // always.h/GameMemory.h define array placement-new themselves
// stlport
/*
**	Command & Conquer Generals Zero Hour(tm)
**	Copyright 2025 Electronic Arts Inc.
**
**	This program is free software: you can redistribute it and/or modify
**	it under the terms of the GNU General Public License as published by
**	the Free Software Foundation, either version 3 of the License, or
**	(at your option) any later version.
**
**	This program is distributed in the hope that it will be useful,
**	but WITHOUT ANY WARRANTY; without even the implied warranty of
**	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
**	GNU General Public License for more details.
**
**	You should have received a copy of the GNU General Public License
**	along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

////////////////////////////////////////////////////////////////////////////////
//																																						//
//  (c) 2001-2003 Electronic Arts Inc.																				//
//																																						//
////////////////////////////////////////////////////////////////////////////////

// FILE: ObjectTypes.cpp //////////////////////////////////////////////////////////////////////////
// Author: John McDonald, Jr.
// September 2002
///////////////////////////////////////////////////////////////////////////////////////////////////

#include "PreRTS.h"
#include "GameLogic/ObjectTypes.h"

// Retail's 0x001DBEC0 expands the string compare in the find loop. This shim's
// operator== does not, so the loop reads the retail string header directly.
extern "C" int __cdecl memcmp(const void *left, const void *right, unsigned int count);
#pragma intrinsic(memcmp)
struct FoundStringView
{
	struct Header
	{
		int ref_count;
		unsigned short length;
		unsigned short capacity;
		char data[1];
	};

	// ?compare@FoundStringView@@QBEHABU1@@Z absent-from-retail
	int compare(const FoundStringView &that) const
	{
		const int len = that.m_data ? that.m_data->length : 0;
		const char *data = that.m_data ? &that.m_data->data[0] : "";
		const int myLen = m_data ? m_data->length : 0;
		const char *myData = m_data ? &m_data->data[0] : "";
		const int result = memcmp(myData, data, myLen < len ? myLen : len);
		if (result != 0)
			return result;
		return myLen - len;
	}

	Header *m_data;
};
static bool operator==(const FoundStringView &left, const FoundStringView &right)
{
	return left.compare(right) == 0;
}

namespace _STL
{
template <>
inline const AsciiString *__find(const AsciiString *first, const AsciiString *last, const AsciiString &value,
	const random_access_iterator_tag &tag)
{
	int trips = (last - first) >> 2;
	for (; trips > 0; --trips)
	{
		if (*(const FoundStringView *)first == (const FoundStringView &)value) return first;
		++first;
		if (*(const FoundStringView *)first == (const FoundStringView &)value) return first;
		++first;
		if (*(const FoundStringView *)first == (const FoundStringView &)value) return first;
		++first;
		if (*(const FoundStringView *)first == (const FoundStringView &)value) return first;
		++first;
	}
	switch (last - first)
	{
	case 3:
		if (*(const FoundStringView *)first == (const FoundStringView &)value) return first;
		++first;
	case 2:
		if (*(const FoundStringView *)first == (const FoundStringView &)value) return first;
		++first;
	case 1:
		if (*(const FoundStringView *)first == (const FoundStringView &)value) return first;
		++first;
	case 0:
	default:
		return last;
	}
}
}

#include "Common/GameState.h"
#include "Common/Player.h"
#include "Common/ThingFactory.h"
#include "Common/ThingTemplate.h"
#include "Common/Xfer.h"

// BFME's findTemplate is out of line and takes only the name; ZH's is an inline
// forwarder that passes the default check flag as a second argument.
struct BfmeThingFactory { const ThingTemplate *findTemplate(const AsciiString &name); };

//-------------------------------------------------------------------------------------------------
// ??0ObjectTypes@@ present-unmatched
ObjectTypes::ObjectTypes(const AsciiString& listName) : m_listName(listName)
{
	// Nada
}

// The vector<AsciiString> COMDAT this TU reaches is the _M_insert_overflow copy
// at 0x00063700 -- the one whose element copy calls StringBase<char>'s
// constructor out of line, which 38 retail sites encode -- not the inlined-copy
// twin at 0x00757C70. No pin can bridge the two (pin_consistency:
// divergent-bodies at +0x77), so spell the element with the name the ledger
// carries at 0x00063700. Deriving keeps the layout and both string callees.
class Open2Elem063700 : public AsciiString
{
public:
	Open2Elem063700( const Open2Elem063700 &other ) : AsciiString( other ) {}
};

//-------------------------------------------------------------------------------------------------
void ObjectTypes::addObjectType(const AsciiString &objectType)
{
	if (isInSet(objectType)) {
		return;
	}

	// same +0x08 overlay as isInSet below
	struct BFMEObjectTypes { char pad[0x08]; std::vector<Open2Elem063700> m_objectTypes; };
	((BFMEObjectTypes *)this)->m_objectTypes.push_back(*(const Open2Elem063700 *)&objectType);
}

//-------------------------------------------------------------------------------------------------
// The BFME removeObjectType body is defined in ObjectTypesRemoveObjectType.cpp.

//-------------------------------------------------------------------------------------------------
// BFME keeps m_listName at +4, the Zero Hour header here says +8, so
// getListName is not defined in this file; retail reaches the body at 0x001DB5B0 by ILT.

//-------------------------------------------------------------------------------------------------
// ?setListName@ObjectTypes@@ present-unmatched
void ObjectTypes::setListName(const AsciiString& listName)
{
	m_listName = listName;
}

//-------------------------------------------------------------------------------------------------
Bool ObjectTypes::isInSet(const AsciiString& objectType) const
{
	// m_objectTypes starts at ObjectTypes+0x08 in BFME; this tree lands it at
	// +0x0c -- one base vtable pointer fewer, the same pattern PlayerRelationMap
	// and Module show. The overlay has to be function-local: AsciiStringVec is a
	// nested typedef and does not name at file scope.
	struct BFMEObjectTypes { char pad[0x08]; AsciiStringVec m_objectTypes; };
	const BFMEObjectTypes *self = (const BFMEObjectTypes *)this;
	return (std::find(self->m_objectTypes.begin(), self->m_objectTypes.end(), objectType) != self->m_objectTypes.end());

}

//-------------------------------------------------------------------------------------------------
Bool ObjectTypes::isInSet(const ThingTemplate* objectType) const
{
	if (!objectType) {
		return FALSE;
	}

	// ThingTemplate::m_name is at +0x20 in BFME; this tree lands it at +0x10.
	return isInSet(*(const AsciiString *)((const char *)objectType + 0x20));
}

//-------------------------------------------------------------------------------------------------
Int ObjectTypes::prepForPlayerCounting( std::vector<const ThingTemplate *>& templates, std::vector<Int>& counts)
{
	// same +0x08 overlay as isInSet above
	struct BFMEObjectTypes { char pad[0x08]; AsciiStringVec m_objectTypes; };
	BFMEObjectTypes *self = (BFMEObjectTypes *)this;

	AsciiStringVecIt it;
	for (it = self->m_objectTypes.begin(); it != self->m_objectTypes.end(); ++it) {
		const ThingTemplate *templ = ((BfmeThingFactory *)TheThingFactory)->findTemplate(*it);
		if (templ) {
			templates.push_back(templ);
		}
	}

	Int retVal = templates.size();
	counts.resize(retVal);

	return retVal;
}

//-------------------------------------------------------------------------------------------------
// ?canBuildAny@ObjectTypes@@ present-unmatched
Bool ObjectTypes::canBuildAny(Player *player)
{
	AsciiStringVecIt it;
	for (it = m_objectTypes.begin(); it != m_objectTypes.end(); ++it) {
		const ThingTemplate *templ = TheThingFactory->findTemplate(*it);
		if (templ && player->canBuild(templ)) {
			return TRUE;
		}
	}

	return FALSE;
}

// ------------------------------------------------------------------------------------------------
// ?crc@ObjectTypes@@ present-unmatched
void ObjectTypes::crc(Xfer *xfer)
{

}

// ------------------------------------------------------------------------------------------------
/** Version Info:
	* 1: Initial version
	*/
// ------------------------------------------------------------------------------------------------
// ?xfer@ObjectTypes@@MAEXPAVXfer@@@Z: retail body 0x001DC690 lives in game/GameEngine/Source/GameLogic/Object/ObjectTypesXfer.cpp; the Zero Hour body here was a second strong definition.

// ------------------------------------------------------------------------------------------------
void ObjectTypes::loadPostProcess()
{

}
