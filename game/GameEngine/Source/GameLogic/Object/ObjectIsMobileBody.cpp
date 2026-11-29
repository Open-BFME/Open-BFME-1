// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
//
// ?isMobile@Object@@QBE_NXZ -- retail 0x001C9270, 118 bytes.
//
// Identity: tools/ilt_oracle.py check '?isMobile@Object@@QBE_NXZ' 0x001C9270
// reports CONFIRMED (exact, p_false=8.48e-04): the incremental-link slot that
// carries the decorated name thunks to this body.  Object.cpp's Zero Hour copy
// of isMobile is a different, shorter body, so this TU carries the retail shape
// as a TU-local `Object` view (m_template +0x04, m_status +0x94,
// m_disabledFlags +0x1a4 -- all read off the retail body); the same private
// per-unit view practice as the other Object callers in this tree.
//
// Three retail clauses: KINDOF_IMMOBILE (final template data byte +0xc8 bit 2),
// the isDisabled() DISABLED_HELD exception (13-bit mask at +0x1a4), and the
// BFME-only clause at +0xd0 bit 0x10000000 paired with object status
// 0x04000000.  Object.cpp no longer defines a wrong isMobile under this name.

#include "../../../Include/Common/ScalarTypes/Bool.h"
typedef unsigned char Byte;
#include "../../../Include/Common/ScalarTypes/UnsignedInt.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Overridable.h
class Overridable
{
public:
	const Overridable *getFinalOverride() const;

	UnsignedInt m_data;
	const Overridable *m_next;
};

template<int BitCount>
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/BitFlags.h
class BitFlags
{
public:
	int count() const;
	UnsignedInt m_bits;
};

class Object
{
public:
	Bool isMobile() const;

private:
	const Byte *finalTemplateData() const;

	Byte m_pad00[4];
	const Overridable *m_template;
	Byte m_pad08[0x94 - 0x08];
	UnsignedInt m_status;
	Byte m_pad98[0x1a4 - 0x98];
	BitFlags<13> m_disabledFlags;
};

// The final override in the template chain owns the KindOf bits.  Inlined at
// both call sites in isMobile, which is why retail expands the walk twice.
// ?finalTemplateData@Object@@ absent-from-retail
const Byte *Object::finalTemplateData() const
{
	const Overridable *value = m_template;
	if (value != 0 && value->m_next != 0)
		value = value->m_next->getFinalOverride();
	return reinterpret_cast<const Byte *>(value);
}

Bool Object::isMobile() const
{
	const Byte *templateData = finalTemplateData();
	if ((templateData[0xc8] & 4) != 0)
		return false;

	if (m_disabledFlags.m_bits != 0)
	{
		if ((m_disabledFlags.m_bits & 0x100) == 0)
			return false;

		BitFlags<13> flags = m_disabledFlags;
		if (flags.count() != 1)
			return false;
	}

	templateData = finalTemplateData();
	if ((*reinterpret_cast<const UnsignedInt *>(templateData + 0xd0) & 0x10000000) != 0
		&& (m_status & 0x04000000) != 0)
		return false;

	return true;
}
