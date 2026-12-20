// cl: /O2 /MD
extern void j_000203ce(void);
extern const unsigned short g_Rva01088AF4EmptyWideString[];

extern "C" int __cdecl atexit(void (__cdecl *callback)());
void bfmeForward_00C70E40();

// The wide string at 0x0130C0BC fills the three words before 0x0130C0C8.
// Register the matched cleanup directly, as the initializer at 0x00C6DB30 does.
class Gen_00C70E40Target
{
public:
	Gen_00C70E40Target()
	{
		char allocator;
		typedef void *(Gen_00C70E40Target::*Member)(const unsigned short *, void *);
		union { void (*function)(void); Member method; } call;
		call.function = (void (*)(void))j_000203ce;
		(this->*call.method)(g_Rva01088AF4EmptyWideString, &allocator);
		atexit(bfmeForward_00C70E40);
	}
private:
	unsigned short *m_start;
	unsigned short *m_finish;
	unsigned short *m_end_of_storage;
};

Gen_00C70E40Target TheBfmeObject_00C70E40;
