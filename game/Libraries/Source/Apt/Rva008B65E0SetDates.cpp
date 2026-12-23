// ?apply@Rva8CB8C0Bounds@@QAEXPAURva8CB8C0BoundsBlock@@0H@Z
// cl: /O2 /MD
// Apt date conversion, retail 0x008B65E0 (207 bytes): copies one calendar
// block to another and shifts the hours by an offset, rolling the day, month
// and year over. The Date setters (0x008B6D70 and its neighbours) call it to
// refresh the UTC block from the local one or back.
// Open BFME 2 has the same function as AptDate::setDates, named from debug
// symbols. BFME 1 has no such evidence, so this keeps the name that the
// matched constructor at 0x008CB8C0 already uses.

struct Rva8CB8C0BoundsBlock
{
	int m_00;	// second
	int m_04;	// minute
	int m_08;	// hour
	int m_0c;	// weekday, not touched here
	int m_10;	// day of the month
	int m_14;	// month, 0 to 11
	int m_18;	// year
	int m_1c;	// part of a second
};

// 0x008B6580; it ignores its receiver.
class Rva008B6580Date
{
public:
	int daysInMonth(unsigned int month, int year);
};

class Rva8CB8C0Bounds
{
public:
	void apply(Rva8CB8C0BoundsBlock *first, Rva8CB8C0BoundsBlock *second, int offset);
};

void Rva8CB8C0Bounds::apply(Rva8CB8C0BoundsBlock *first, Rva8CB8C0BoundsBlock *second, int offset)
{
	Rva008B6580Date *calendar = reinterpret_cast<Rva008B6580Date *>(this);

	second->m_18 = first->m_18;
	second->m_14 = first->m_14;
	second->m_10 = first->m_10;
	second->m_08 = first->m_08 - offset;

	if (first->m_08 - offset > 23)
	{
		second->m_08 %= 24;
		int month = second->m_14;
		int year = second->m_18;
		if (++second->m_10 > calendar->daysInMonth(month, year))
		{
			second->m_10 = 1;
			second->m_14 = month + 1;
			if (month + 1 > 11)
			{
				second->m_14 = 0;
				second->m_18 = year + 1;
			}
		}
	}
	else if (first->m_08 - offset < 0)
	{
		second->m_08 = 24 - offset;
		if (--second->m_10 < 1)
		{
			if (--second->m_14 < 0)
			{
				second->m_14 = 11;
				--second->m_18;
			}
			second->m_10 = calendar->daysInMonth(second->m_14, second->m_18);
		}
	}

	second->m_04 = first->m_04;
	second->m_00 = first->m_00;
	second->m_1c = first->m_1c;
}
