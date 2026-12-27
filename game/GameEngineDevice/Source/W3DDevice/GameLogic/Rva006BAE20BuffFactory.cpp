// cl: /DNDEBUG /MD /EHsc
// W3DGameLogic::createBuffLogic, retail 0x006BAE20, 86 bytes. It allocates the 12
// bytes of W3DBuffLogic and runs its constructor 0x006BC530, which W3DBuffLogic.cpp
// defines under the recorded name Gen_006BC530. See
// identity_evidence/001b0d20-buff-logic.md.
// The 11-byte unwind at 0x00C495A0 is this allocation's constructor-failure cleanup.
class BuffLogic;

class Gen_006BC530
{
public:
	Gen_006BC530();
	char m_storage[12];
};

class W3DGameLogic
{
protected:
	virtual BuffLogic *createBuffLogic();
};

BuffLogic *W3DGameLogic::createBuffLogic()
{
	return reinterpret_cast<BuffLogic *>( new Gen_006BC530 );
}
