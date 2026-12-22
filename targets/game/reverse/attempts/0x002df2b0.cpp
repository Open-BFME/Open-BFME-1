// ??0GenBase002DF2B0@@QAE@XZ
// partial score=0.3478 date=2026-12-22
// ??0GenBase002DF2B0@@QAE@XZ
// cl: /DNDEBUG /MD /EHsc

class RS_Member
{
public:
	RS_Member();
	~RS_Member();

private:
	void *m_data;
};

class Guard4
{
public:
	Guard4() { m = 0; }
	~Guard4();
	int m;
};

class Zero24
{
public:
	Zero24() : m_00(0), m_04(0), m_08(0), m_0c(0), m_10(0), m_14(0) {}
private:
	int m_00, m_04, m_08, m_0c, m_10, m_14;
};

class GenBase002DF2B0
{
public:
	GenBase002DF2B0();
	virtual void slot();

private:
	Zero24 m_04;
	Zero24 m_1c;
	Zero24 m_34;
	Guard4 m_4c;
	RS_Member m_50;
	char m_54;
};

// ??0GenBase002DF2B0@@QAE@XZ
GenBase002DF2B0::GenBase002DF2B0()
{
	m_54 = 0;
}
