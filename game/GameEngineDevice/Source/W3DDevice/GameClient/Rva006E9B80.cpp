// cl: /DNDEBUG /MD
// Forwards to the batched 2D renderer at 0x00934940.
class Rva00934940Renderer { public: void render(); };
class Rva006E9B80
{
public:
 virtual void method();
 unsigned char m_unreconstructed04[0x160];
 Rva00934940Renderer *m_target164;
};
void Rva006E9B80::method()
{
 m_target164->render();
}

// Boundary and ABI evidence: identity_evidence/006e9b80-0092c320-wrappers.md.
