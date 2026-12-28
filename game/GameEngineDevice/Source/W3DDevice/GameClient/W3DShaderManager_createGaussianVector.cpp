// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
//
// W3DShaderManager::createGaussianVector, retail 0x00719CD0, 534 bytes.
//
// Builds the blur kernel the glow and screen filters use: one (offset, 0, weight)
// sample per tap, whose weight is the sum of up to two Gaussian terms. Samples too
// light to matter are left out, and the kernel is padded with empty samples to a
// multiple of four, because the filters draw four taps at a time.
//
// Reference: the BFME 2 body createGaussianVector in Open-BFME-2
// W3DShaderManager.cpp. BFME 1 has the same constants and loops over an ordinary
// vector of 12-byte samples; its reallocation helper is matched as
// Rva00719AF0VectorInsertOverflowBody.cpp, which names the element type.

#define _STLP_NO_EXCEPTIONS 1
#include <vector>
#include <math.h>

// One tap: x is the offset, y is zero and z the weight.
struct Rva00719AF0Element
{
	float x, y, z;
};

// The folded 12-byte copy at 0x00717C20 is recorded under this element type.
struct Gen_p12pod
{
	float x, y, z;
};

namespace _STL
{
	template <>
	__forceinline Rva00719AF0Element *__copy(Rva00719AF0Element *first, Rva00719AF0Element *last,
		Rva00719AF0Element *result, const random_access_iterator_tag &tag, int *distance)
	{
		return (Rva00719AF0Element *)__copy((Gen_p12pod *)first, (Gen_p12pod *)last,
			(Gen_p12pod *)result, tag, distance);
	}

	// _M_insert_overflow (0x00719AF0) reaches the 12-byte uninitialized helpers at
	// 0x00717B80 and 0x00717BD0 through ILTs 0x000216FC and 0x00025018. The pins
	// name them BfmeRva00719AF0Copy and BfmeRva00719AF0FillN. The bodies stay
	// visible here: the compiler has to see that they keep no address of the
	// sample, which decides the frame of the kernel builder.
	inline __declspec(noinline) Rva00719AF0Element *BfmeRva00719AF0Copy(Rva00719AF0Element *first,
		Rva00719AF0Element *last, Rva00719AF0Element *result, const __false_type &)
	{
		Rva00719AF0Element *current = result;
		for (; first != last; ++first, ++current)
			_Construct(&*current, *first);
		return current;
	}

	inline __declspec(noinline) Rva00719AF0Element *BfmeRva00719AF0FillN(Rva00719AF0Element *first,
		unsigned int count, const Rva00719AF0Element &value, const __false_type &)
	{
		Rva00719AF0Element *current = first;
		for (; count > 0; --count, ++current)
			_Construct(&*current, value);
		return current;
	}

	// Same body as in Rva00719AF0VectorInsertOverflowBody.cpp: the vendored
	// template gives other registers, and this unit's copy has to equal retail.
	template <>
	inline __declspec(noinline) void vector<Rva00719AF0Element, allocator<Rva00719AF0Element> >::_M_insert_overflow(
		Rva00719AF0Element *position, const Rva00719AF0Element &value,
		const __false_type &, size_type fillLength, bool atEnd)
	{
		size_type oldSize = (size_type)(_M_finish - _M_start);
		const size_type &growth = oldSize < fillLength ? fillLength : oldSize;
		size_type length = growth + oldSize;

		Rva00719AF0Element *newStart = _M_end_of_storage.allocate(length);
		Rva00719AF0Element *newFinish = BfmeRva00719AF0Copy(_M_start, position, newStart,
			reinterpret_cast<const __false_type &>(atEnd));

		if (fillLength == 1)
		{
			_Construct(newFinish, value);
			++newFinish;
		}
		else
			newFinish = BfmeRva00719AF0FillN(newFinish, fillLength, value,
				reinterpret_cast<const __false_type &>(atEnd));
		if (!atEnd)
			newFinish = BfmeRva00719AF0Copy(position, _M_finish, newFinish,
				reinterpret_cast<const __false_type &>(atEnd));
		if (_M_start)
			_M_end_of_storage.deallocate(_M_start, _M_end_of_storage._M_data - _M_start);

		_M_finish = newFinish;
		_M_start = newStart;
		_M_end_of_storage._M_data = newStart + length;
	}
}

typedef _STL::vector<Rva00719AF0Element> GaussianVector;

struct GaussianParams
{
	int m_components;
	int m_taps;
	float m_coefficient0;
	float m_amplitude0;
	float m_coefficient1;
	float m_amplitude1;
};

class W3DShaderManager
{
public:
	static void rva00719CD0CreateGaussianVector(GaussianVector *kernel, const GaussianParams *params);
};

void W3DShaderManager::rva00719CD0CreateGaussianVector(GaussianVector *kernel, const GaussianParams *params)
{
	int taps = params->m_taps;
	int components = params->m_components;

	struct
	{
		float coefficient;
		float amplitude;
	} terms[2];
	terms[0].coefficient = params->m_coefficient0;
	terms[1].coefficient = params->m_coefficient1;
	float amplitude0 = params->m_amplitude0;
	float amplitude1 = params->m_amplitude1;

	// With fewer than 15 taps the weights grow, by half of the excess.
	float scale = 15.0f / taps;
	if (scale > 1.0f)
		scale += (1.0f - scale) * 0.5f;
	terms[0].amplitude = scale * amplitude0;
	terms[1].amplitude = scale * amplitude1;

	float center = (taps - 1.0f) * 0.5f;
	kernel->clear();

	Rva00719AF0Element sample;
	for (int i = 0; i < taps; ++i)
	{
		sample.x = i - center - 0.1f;
		sample.y = 0.0f;
		float norm = sample.x * sample.x / (center * center);
		sample.z = 0.0f;
		for (int j = 0; j < components; ++j)
			sample.z += terms[j].amplitude * (1.0f / exp(norm * terms[j].coefficient));
		if (sample.z > 0.01f)
			kernel->push_back(sample);
	}

	Rva00719AF0Element empty;
	empty.x = 0.0f;
	empty.y = 0.0f;
	empty.z = 0.0f;
	int padding = (int)(4 - kernel->size() % 4) % 4;
	for (int n = 0; n < padding; ++n)
		kernel->push_back(empty);
}
