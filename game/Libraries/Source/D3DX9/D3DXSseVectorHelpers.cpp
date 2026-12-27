// cl: /O1 /MD
// F32vec4 and F32vec1 inline members (Intel's fvec.h) that d3dxmathsse.obj,
// arraymath.obj and skinning.obj emitted out of line in the Summer 2003 D3DX.
// Archive symbols, sections and boundaries:
// identity_evidence/d3dx9-unclaimed-comdats.md.
#include <xmmintrin.h>

// F32vec4::F32vec4(__m128)
struct Rva00A9CD2FVec4
{
	Rva00A9CD2FVec4(__m128 value);

	__m128 vec;
};

Rva00A9CD2FVec4::Rva00A9CD2FVec4(__m128 value)
{
	vec = value;
}

// F32vec1::F32vec1(__m128)
struct Rva00A9CDB9Vec1
{
	Rva00A9CDB9Vec1(__m128 value);

	__m128 vec;
};

Rva00A9CDB9Vec1::Rva00A9CDB9Vec1(__m128 value)
{
	vec = value;
}

// F32vec4::F32vec4()
struct Rva00A9D1D0Vec4
{
	Rva00A9D1D0Vec4();

	__m128 vec;
};

Rva00A9D1D0Vec4::Rva00A9D1D0Vec4()
{
}

// F32vec4::F32vec4(const F32vec4 &)
struct Rva00A9E03DVec4
{
	Rva00A9E03DVec4(const Rva00A9E03DVec4 &other);

	__m128 vec;
};

Rva00A9E03DVec4::Rva00A9E03DVec4(const Rva00A9E03DVec4 &other)
{
	vec = other.vec;
}

class F32vec4
{
public:
	__m128 rva00A9CD5CValue() const;		// operator __m128
	F32vec4 &rva00A9D215Assign(const F32vec4 &other);	// operator=
	F32vec4 &rva00A9D224Assign(const __m128 &value);	// operator=

private:
	__m128 vec;
};

__m128 F32vec4::rva00A9CD5CValue() const
{
	return vec;
}

F32vec4 &F32vec4::rva00A9D215Assign(const F32vec4 &other)
{
	vec = other.vec;
	return *this;
}

F32vec4 &F32vec4::rva00A9D224Assign(const __m128 &value)
{
	vec = value;
	return *this;
}

class F32vec1
{
public:
	__m128 rva00A9CDBFValue() const;		// operator __m128

private:
	__m128 vec;
};

__m128 F32vec1::rva00A9CDBFValue() const
{
	return vec;
}
