// ?rva0069AE40@Rva006B9320Owner@@AAE_NPAURva006B9320Request@@@Z
// cl: /O2 /EHsc /DNDEBUG /DWIN32 /D_WINDOWS /MD
//
// First test of the audio request dispatcher at 0x006B9320: a request runs only
// when none of its three hold flags is set, its event delay fits in the current
// elapsed time, and its target, if any, reports one of its two finished flags.

extern float g_bfmeElapsedScale;

struct Rva006B9320Field
{
	char m_pad00[0x54];
	float m_field54;
};

struct Rva006B9320Target
{
	char m_pad00[0x41];
	bool m_flag41;
	bool m_flag42;
};

// Retail tests the pointer again in each query and reads it again for the
// second one, so the queries belong to the reference and not to the target.
struct Rva006B9320TargetRef
{
	Rva006B9320Target *m_ptr;

	operator bool() const { return m_ptr != 0; }
	bool isFlag41() const
	{
		if (m_ptr && m_ptr->m_flag41)
			return true;
		return false;
	}
	bool isFlag42() const
	{
		if (m_ptr == 0)
			return true;
		return m_ptr->m_flag42;
	}
};

struct Rva006B9320Request
{
	int m_action;
	Rva006B9320Field *m_field;
	void *m_payload;
	Rva006B9320TargetRef m_target;
	unsigned char m_flag10;
	unsigned char m_flag11;
	bool m_flag12;
	bool m_flag13;
	bool m_flag14;
};

class Rva006B9320Owner
{
private:
	bool rva0069AE40(Rva006B9320Request *request);
};

bool Rva006B9320Owner::rva0069AE40(Rva006B9320Request *request)
{
	if (request->m_flag12)
		return false;
	if (request->m_flag13)
		return false;
	if (request->m_flag14)
		return false;
	if (request->m_field && request->m_field->m_field54 >= g_bfmeElapsedScale)
		return false;
	if (request->m_target)
	{
		if (!request->m_target.isFlag41() && !request->m_target.isFlag42())
			return false;
	}
	return true;
}
