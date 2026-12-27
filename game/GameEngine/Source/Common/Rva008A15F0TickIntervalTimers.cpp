// ?tickIntervalTimers@Rva008A15F0Owner@@QAEXH@Z
// Retail 0x008A15F0 (718 bytes): counts every script interval timer down by the
// elapsed time and calls the ones that ran out.  Arguments are pushed last to
// first.  A script function whose receiver is the fallback value is called on
// its own movie clip instead; if that clip is gone, the timer is dropped.
// Evidence: targets/game/reverse/identity_evidence/008a15f0-timer-abi.md
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc

class AptValue
{
public:
	virtual void retain();
	virtual void release();

	volatile unsigned m_flags;
	char gap08[0x20];
	AptValue *m_indirectValue;
	char gap2c[4];
	void *m_field30;

	bool permanent() const { return ((m_flags >> 30) & 1) != 0; }
	bool invalid() const { return ((unsigned char)~(m_flags >> 15) & 1) != 0; }
	bool isKind(unsigned kind) const
	{
		unsigned f = m_flags;
		return (f & 0x3f) == kind && ((unsigned char)~(f >> 15) & 1) == 0;
	}
};

struct Rva008A15F0Stack
{
	int count, unused;
	AptValue **values;

	__forceinline void push(AptValue *v)
	{
		values[count++] = v;
		if (!v->permanent())
			v->retain();
	}
	AptValue *top() { return values[count - 1]; }
	void pop()
	{
		AptValue *v = top();
		if (!v->permanent())
			v->release();
		--count;
	}
};

struct Rva008A1940Interpreter
{
	Rva008A15F0Stack primary;
};
// VA 0x01338748 is the script stack that Rva00C6DCC0StaticInit.cpp defines.
extern "C" Rva008A1940Interpreter __identifier("?Rva008AE770TheStack@@3URva008AE770Stack@@A");
#define Rva01338748State __identifier("?Rva008AE770TheStack@@3URva008AE770Stack@@A")

struct Rva008A1940Holder
{
	char gap00[0x12a4];
	int timerCapacity;
};
// VA 0x013377D8 is the one pointer defined as g_bfmeHolderBU with another class.
#pragma comment(linker, "/alternatename:?g_bfmeHolderBU@@3PAURva008A1940Holder@@A=?g_bfmeHolderBU@@3PAUBfmePickWorld1284@@A")
extern "C" Rva008A1940Holder *__identifier("?g_bfmeHolderBU@@3PAUBfmePickWorld1284@@A");
#define g_bfmeHolderBU __identifier("?g_bfmeHolderBU@@3PAUBfmePickWorld1284@@A")

extern AptValue *g_bfmeFallbackDB;

class Rva008CF740Value;
class Rva008CF740 { public: void run(Rva008CF740Value *, Rva008CF740Value *, int); };
class BfmeR1226 { public: void bfmeLine1226(char *); };
class BfmeA1232 { public: void bfmePop1232(int); };

class Rva008A0F20Header
{
public:
	int m_unreconstructed_00;
	unsigned m_bits04;

	// The body of 0x008A0F20, which Rva008A0F20KindPredicates.cpp owns.  It has
	// to be visible: retail keeps the timer address and its argument count
	// across this call, so the compiler knew that the call changes nothing.
	__declspec(noinline) int isKind13() const
	{
		unsigned bits = m_bits04;
		return (bits & 0x3f) == 0x13 && !((unsigned char)~(bits >> 15) & 1);
	}
};
class Rva008A0FF0ValueStack { public: void releaseAll(); };

struct Rva008A15F0Arguments
{
	int m_argumentCount;
	int m_capacity;
	AptValue **m_arguments;

	// Counted from the last argument.
	__forceinline AptValue *at(int index) const { return m_arguments[m_argumentCount - index - 1]; }
};

struct Rva008A15F0Timer
{
	AptValue *m_active;
	// Read again for the release at the end of a dropped timer.
	AptValue *volatile m_function;
	float m_period;
	float m_remaining;
	AptValue *m_receiver;
	Rva008A15F0Arguments m_args;
};

class Rva008A15F0Owner
{
public:
	void tickIntervalTimers(int elapsed);

	char gap0000[0x1230];
	Rva008A15F0Timer *m_records;
	int m_count;
	Rva008A15F0Timer &recordAt(int i) { return *((Rva008A15F0Timer *)(i * sizeof(Rva008A15F0Timer) + (unsigned)m_records)); }
};

void Rva008A15F0Owner::tickIntervalTimers(int elapsed)
{
	Rva008CF740 *interpreter = (Rva008CF740 *)&Rva01338748State;
	int left = m_count;
	for (int i = 0; i < g_bfmeHolderBU->timerCapacity; ++i)
	{
		if (!recordAt(i).m_active)
			continue;
		recordAt(i).m_remaining -= elapsed;
		if (recordAt(i).m_remaining < 0.0f)
		{
			AptValue *function = recordAt(i).m_function;
			if (function->isKind(9))
			{
				if (recordAt(i).m_args.m_argumentCount > 0)
				{
					for (int j = 0; j < recordAt(i).m_args.m_argumentCount; ++j)
						Rva01338748State.primary.push(recordAt(i).m_args.at(j));
					interpreter->run((Rva008CF740Value *)recordAt(i).m_receiver,
						(Rva008CF740Value *)function, recordAt(i).m_args.m_argumentCount);
				}
				else
					interpreter->run((Rva008CF740Value *)recordAt(i).m_receiver,
						(Rva008CF740Value *)function, -1);
				Rva01338748State.primary.pop();
				recordAt(i).m_remaining = recordAt(i).m_period + recordAt(i).m_remaining;
			}
			else if (function->isKind(10))
			{
				if (function->m_field30 && !function->m_indirectValue->invalid() &&
					!(unsigned char)((Rva008A0F20Header *)function->m_indirectValue)->isKind13())
				{
					if (recordAt(i).m_args.m_argumentCount > 0)
					{
						for (int j = 0; j < recordAt(i).m_args.m_argumentCount; ++j)
							Rva01338748State.primary.push(recordAt(i).m_args.at(j));
						if (recordAt(i).m_receiver != g_bfmeFallbackDB)
							interpreter->run((Rva008CF740Value *)recordAt(i).m_receiver,
								(Rva008CF740Value *)function, recordAt(i).m_args.m_argumentCount);
						else
							interpreter->run((Rva008CF740Value *)function->m_indirectValue,
								(Rva008CF740Value *)function, recordAt(i).m_args.m_argumentCount);
					}
					else if (recordAt(i).m_receiver != g_bfmeFallbackDB)
						interpreter->run((Rva008CF740Value *)recordAt(i).m_receiver,
							(Rva008CF740Value *)function, 0);
					else
						interpreter->run((Rva008CF740Value *)function->m_indirectValue,
							(Rva008CF740Value *)function, 0);
					((BfmeR1226 *)interpreter)->bfmeLine1226("tickIntervalTimers");
					((BfmeA1232 *)interpreter)->bfmePop1232(Rva01338748State.primary.count);
					recordAt(i).m_remaining = recordAt(i).m_period + recordAt(i).m_remaining;
				}
				else
				{
					recordAt(i).m_function->release();
					((Rva008A0FF0ValueStack *)&recordAt(i))->releaseAll();
					recordAt(i).m_active = 0;
					--m_count;
				}
			}
		}
		if (--left == 0)
			return;
	}
}
