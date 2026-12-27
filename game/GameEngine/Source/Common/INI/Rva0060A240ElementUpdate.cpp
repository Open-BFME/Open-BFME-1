// cl: /DNDEBUG /MD /EHsc

// Address-derived element identity: a matched counted loop calls this body
// through its ILT.  The element owns a record at +4; before deleting it the
// record's optional +8 interface receives its slot-0x40 shutdown callback.
class Rva0060A240Shutdown
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0C();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1C();
	virtual void slot20();
	virtual void slot24();
	virtual void slot28();
	virtual void slot2C();
	virtual void slot30();
	virtual void slot34();
	virtual void slot38();
	virtual void slot3C();
	virtual void shutdown();
};

extern "C" void __identifier("??1Rva01117624Owner@@QAE@XZ")();

class Gen_uwm_00009eda
{
private:
	char m_pad[8];
	Rva0060A240Shutdown *m_shutdown;

	friend class Rva0060A240Element;
};

class Rva0060A240Element
{
public:
	void update();

private:
	char m_pad[4];
	Gen_uwm_00009eda *m_owned;
};

// ?update@Rva0060A240Element@@QAEXXZ
void Rva0060A240Element::update()
{
	Gen_uwm_00009eda *owned = m_owned;
	if (owned != 0)
	{
		Rva0060A240Shutdown *shutdown = owned->m_shutdown;
		if (shutdown != 0)
			shutdown->shutdown();
		// The element destructor is reached through its ILT; a fastcall
		// pointer keeps this in ECX with no stack arguments, then the
		// scalar delete's free is spelled explicitly.
		Gen_uwm_00009eda *freed = m_owned;
		if (freed != 0)
		{
			((void (__fastcall *)(Gen_uwm_00009eda *))__identifier("??1Rva01117624Owner@@QAE@XZ"))(freed);
			::operator delete(freed);
		}
		m_owned = 0;
	}
}
