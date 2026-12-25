class BfmeLexEAO
{
public:
	char skipComment();

	char *m_pos;
};

char BfmeLexEAO::skipComment()
{
	char *p = m_pos + 2;

	m_pos = p;

	if (*p != 0x2d)
		return 0;

	p++;
	m_pos = p;

	if (*p != 0x2d)
		return 0;

	p++;
	m_pos = p;

	if (*p == 0)
		return 0;

	for (;;)
	{
		char *q = m_pos;
		char c = *q;

		while (c != 0 && c != 0x2d)
		{
			c = q[1];
			q++;
		}

		m_pos = q;

		if (*q == 0)
			return 0;

		q++;
		m_pos = q;

		c = *q;

		if (c == 0)
			return 0;

		if (c == 0x2d)
		{
			q++;
			m_pos = q;

			c = *q;

			if (c == 0)
				return 0;

			if (c == 0x3e)
			{
				q++;
				m_pos = q;

				return 1;
			}
		}
	}
}

// ---------------------------------------------------------------------------
// Retail 0x0035EE70, 164 bytes: the XML reader's token step.  Answers 0 at the
// end of the text, 2 for the "/>" that closes an empty tag, the tag scanner's
// status for a tag, the text scanner's 3 for text and -1 after an error.
// Open-BFME-2 has the same body at 0x00542890 (BfmeLexEAN.cpp).
//
// skipComment stays above it: the compiler then knows that the call keeps ECX
// and joins the two error returns, as retail does.  The reader's own class name
// is not recorded; each callee keeps the owner of its ledger row.

class LineScanner
{
public:
	const char *skipWhitespace(const char *s);
};

class BfmeLexEAN
{
public:
	int bfmeFailEAN(int code);
	int bfmeScanEAN();
};

class Rva0035E8B0Tail
{
public:
	int scan();
};

class XmlNameSlotList
{
public:
	int rva0035EE70();

private:
	int fail() { return reinterpret_cast<BfmeLexEAN *>(this)->bfmeFailEAN(-1); }

	char *m_pos;							// +0x00
	int m_depth;							// +0x04
	char *m_line;							// +0x08
	int m_lineNumber;						// +0x0C
	unsigned char m_emptyTag;				// +0x10
	char *m_buffer;							// +0x14
	int m_limit;							// +0x18
	char *m_name;							// +0x1C
	char *m_nameEnd;						// +0x20
	char m_nameEndChar;						// +0x24
	int m_attributeCount;					// +0x28
};

int XmlNameSlotList::rva0035EE70()
{
	if (m_emptyTag != 0 && *m_pos == '/')
	{
		++m_pos;
		if (*m_pos != '>')
			return fail();
		++m_pos;
		return 2;
	}

	if (m_nameEnd != 0)
	{
		*m_nameEnd = m_nameEndChar;
		m_nameEnd = 0;
		m_nameEndChar = 0;
	}

	if (m_pos == 0)
		return fail();
	else
	{
		while (*(m_pos = const_cast<char *>(reinterpret_cast<LineScanner *>(this)->skipWhitespace(m_pos))) != 0)
		{
			if (*m_pos == '<')
			{
				if (m_pos[1] != '!')
					return reinterpret_cast<Rva0035E8B0Tail *>(this)->scan();
			}
			else
				return reinterpret_cast<BfmeLexEAN *>(this)->bfmeScanEAN();

			if (!reinterpret_cast<BfmeLexEAO *>(this)->skipComment())
				return fail();
		}
		m_name = 0;
		m_attributeCount = 0;
		return 0;
	}
}
