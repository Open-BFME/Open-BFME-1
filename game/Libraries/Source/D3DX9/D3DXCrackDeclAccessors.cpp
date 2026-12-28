// cl: /O1 /MD
// CD3DXCrackDecl accessors that loadx.obj of the Summer 2003 D3DX emitted out
// of line. Archive symbols, sections and boundaries:
// identity_evidence/d3dx9-unclaimed-comdats.md.

struct _D3DVERTEXELEMENT9;

class CD3DXCrackDecl
{
public:
	const _D3DVERTEXELEMENT9 *rva00A58EAEGetElements();
	unsigned long rva00A58EB1GetNumElements();

protected:
	const _D3DVERTEXELEMENT9 *m_elements;		// +0x00
	unsigned long m_numElements;				// +0x04
};

const _D3DVERTEXELEMENT9 *CD3DXCrackDecl::rva00A58EAEGetElements()
{
	return m_elements;
}

unsigned long CD3DXCrackDecl::rva00A58EB1GetNumElements()
{
	return m_numElements;
}
