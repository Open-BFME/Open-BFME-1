// cl: /O1 /Oi /MD
// D3DXCore's reference counted buffers, cbuffer.obj of the Summer 2003 D3DX.
// Every name, signature and vtable slot is the archive's own symbol.
//
// Left on d3dx9.lib: the three Create functions, which save edi before the
// null test where 13.10.3077 delays it (the member's @comp.id is 13.00.9178),
// and CStringBuffer, whose AddString calls __ftol and whose deleting
// destructor calls ??1CBuffer directly.

#include <string.h>

typedef long HRESULT;

#define E_OUTOFMEMORY ((HRESULT)0x8007000E)
#define E_NOINTERFACE ((HRESULT)0x80004002)

struct _GUID
{
	unsigned long Data1;
	unsigned short Data2;
	unsigned short Data3;
	unsigned char Data4[8];
};

extern "C" const _GUID IID_IUnknown;
extern "C" const _GUID IID_ID3DXBuffer;

inline int operator==(const _GUID &a, const _GUID &b)
{
	return !memcmp(&a, &b, sizeof(_GUID));
}

struct __declspec(novtable) IUnknown
{
	virtual HRESULT __stdcall QueryInterface(const _GUID &iid, void **ppObject) = 0;
	virtual unsigned long __stdcall AddRef() = 0;
	virtual unsigned long __stdcall Release() = 0;
};

struct __declspec(novtable) ID3DXBuffer : public IUnknown
{
	virtual void *__stdcall GetBufferPointer() = 0;
	virtual unsigned long __stdcall GetBufferSize() = 0;
};

namespace D3DXCore
{

class CBuffer : public ID3DXBuffer
{
public:
	CBuffer();
	virtual ~CBuffer();

	virtual HRESULT __stdcall QueryInterface(const _GUID &iid, void **ppObject);
	virtual unsigned long __stdcall AddRef();
	virtual unsigned long __stdcall Release();
	virtual void *__stdcall GetBufferPointer();
	virtual unsigned long __stdcall GetBufferSize();

	virtual HRESULT Init(unsigned long size);
	HRESULT Grow(unsigned long size);

protected:
	unsigned long m_refCount;
	unsigned long m_size;
	unsigned char *m_pData;
};

// A buffer whose data is 16 byte aligned. The byte before the data holds the
// distance back to the allocation.
class CBufferA16 : public CBuffer
{
public:
	virtual ~CBufferA16();
	virtual HRESULT Init(unsigned long size);
};

CBuffer::CBuffer()
{
	m_refCount = 1;
	m_pData = 0;
	m_size = 0;
}

CBuffer::~CBuffer()
{
	delete[] m_pData;
}

HRESULT CBuffer::Init(unsigned long size)
{
	m_pData = new unsigned char[size];
	if (!m_pData)
		return E_OUTOFMEMORY;
	m_size = size;
	return 0;
}

// This body alone keeps an ebp frame in the archive's /Oy object.
#pragma optimize("y", off)
HRESULT __stdcall CBuffer::QueryInterface(const _GUID &iid, void **ppObject)
{
	*ppObject = 0;
	if (iid == IID_IUnknown)
	{
		*ppObject = this;
		AddRef();
		return 0;
	}
	if (iid == IID_ID3DXBuffer)
	{
		*ppObject = this;
		AddRef();
		return 0;
	}
	return E_NOINTERFACE;
}
#pragma optimize("", on)

unsigned long __stdcall CBuffer::Release()
{
	unsigned long refCount = m_refCount--;
	if (refCount == 1)
		delete this;
	return refCount - 1;
}

HRESULT CBuffer::Grow(unsigned long size)
{
	if (size > m_size)
	{
		unsigned char *pData = new unsigned char[size];
		if (!pData)
			return E_OUTOFMEMORY;
		memcpy(pData, m_pData, m_size);
		delete[] m_pData;
		m_pData = pData;
		m_size = size;
	}
	return 0;
}

CBufferA16::~CBufferA16()
{
	if (m_pData)
		m_pData -= m_pData[-1];
}

HRESULT CBufferA16::Init(unsigned long size)
{
	m_size = size;
	HRESULT hr = CBuffer::Init(size + 16);
	if (hr < 0)
		return hr;

	unsigned char offset = 16 - ((unsigned char)(unsigned long)m_pData & 15);
	m_pData += offset;
	m_pData[-1] = offset;
	return hr;
}

}
