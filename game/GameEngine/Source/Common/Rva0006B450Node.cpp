// cl: /DNDEBUG /MD /EHs-c-
//
// The vtable at 0x01075BC0 identifies this compiler-generated scalar
// deleting destructor.  Its paired virtual destructor body is the seven-byte
// vptr store at 0x0006B430.

class Rva0006B450Node
{
public:
	Rva0006B450Node(void);
	virtual ~Rva0006B450Node();
};

// ??1Rva0006B450Node@@UAE@XZ present-unmatched
// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in U3_deleting_dtors.cpp.
inline Rva0006B450Node::~Rva0006B450Node()
{
}

// ?forceRva0006B450NodeDtorRva0006B450Node@@YAXPAVRva0006B450Node@@@Z absent-from-retail
void forceRva0006B450NodeDtorRva0006B450Node(Rva0006B450Node *object)
{
	object->Rva0006B450Node::~Rva0006B450Node();
}
