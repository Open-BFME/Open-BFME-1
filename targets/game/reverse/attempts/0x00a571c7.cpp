// ??0Rva00A571C7BufferA16@D3DXCore@@QAE@XZ
// partial score=1.0 date=2026-12-28
// cl: /O1 /MD /EHs-c-
// CBufferA16::CBufferA16 of cbuffer.obj in the Summer 2003 D3DX (section 47;
// see identity_evidence/d3dx9-unclaimed-comdats.md). The archive classes keep
// their names, layout and complete virtual order. The definition belongs to an
// address-named descendant without a table of its own, so it does not collide
// with d3dx9.lib's constructor.
//
// CBuffer's constructor has to be compiled first, out of line and not COMDAT-any
// (an inline one loses the match): the body relies on it leaving ECX alone. That
// makes ??0CBuffer@D3DXCore@@QAE@XZ a second strong definition beside d3dx9.lib's.
struct _GUID;

namespace D3DXCore
{
	class CBuffer
	{
	public:
		CBuffer();

		virtual long __stdcall QueryInterface(const _GUID &iid, void **object);
		virtual unsigned long __stdcall AddRef();
		virtual unsigned long __stdcall Release();
		virtual void *__stdcall GetBufferPointer();
		virtual unsigned long __stdcall GetBufferSize();
		virtual ~CBuffer();
		virtual long Init(unsigned long size);

	protected:
		unsigned long m_refCount;		// +0x04
		unsigned long m_size;			// +0x08
		void *m_data;					// +0x0C
	};

	CBuffer::CBuffer()
	{
		m_refCount = 1;
		m_data = 0;
		m_size = 0;
	}

	class CBufferA16 : public CBuffer
	{
	public:
		CBufferA16() {}
		virtual ~CBufferA16();
		virtual long Init(unsigned long size);
	};

	class __declspec(novtable) Rva00A571C7BufferA16 : public CBufferA16
	{
	public:
		Rva00A571C7BufferA16();
	};

	Rva00A571C7BufferA16::Rva00A571C7BufferA16()
	{
	}
}
