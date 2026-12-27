// GameEngine::init builds TheSubsystemList with this body (0x009A1E10, 16
// bytes): Zero Hour's SubsystemInterfaceList, an empty vector and a null Xfer.
// The plain class name is taken by a different body at 0x0040D800.

struct SubsystemVector
{
	SubsystemVector() : m_start(0), m_finish(0), m_end(0) {}
	void *m_start;
	void *m_finish;
	void *m_end;
};

class Rva009A1E10List
{
public:
	Rva009A1E10List();
	SubsystemVector m_subsystems;
	void *m_xfer;
};

// ??0Rva009A1E10List@@QAE@XZ
Rva009A1E10List::Rva009A1E10List() : m_xfer(0)
{
}
