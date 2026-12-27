// Retail 0x00062330, 151 bytes.
// The image exposes this callback only through its address. Its body reads the
// second AI target string at 0x012F08A4 and enables target dispatch suppression.

template <class T> class StringBase
{
public:
	~StringBase() { releaseBuffer(); }

	void *m_data;
	void set(const StringBase<T> &text);

private:
	StringBase(const T *text);
	friend int __cdecl Rva00062330(char **argv, int argc);
	void releaseBuffer();
};

// VA 0x012F08A0 is one 0x98-byte object (Rva00C6B240AiSuppressInit.cpp): the
// flag at +0x00 and this string handle at +0x04.
extern "C" char __identifier("?g012F08A0@@3URva0038C1E0@@A")[];
#define g_aiTargetDispatchSuppressed (*(bool *)__identifier("?g012F08A0@@3URva0038C1E0@@A"))
#define g_012F08A4 (*(StringBase<char> *)(__identifier("?g012F08A0@@3URva0038C1E0@@A") + 4))

// Local view of the two bytes this body writes; the canonical global at
// 0x012ED5C8 is defined once by game/GameEngine/Source/Common/GlobalData.cpp
// as ?TheWritableGlobalData@@3PAVGlobalData@@A.
struct Rva006C9270GlobalData
{
	unsigned char m_head[0x29];
	unsigned char m_flag;
	unsigned char m_middle[0xb8a];
	unsigned char m_tail;
};

class GlobalData;
extern GlobalData *TheWritableGlobalData;

int __cdecl Rva00062330(char **argv, int argc)
{
	if (argc >= 2)
	{
		const char *argument = argv[1];

		{
			const StringBase<char> &text = StringBase<char>(argument);
			g_012F08A4.set(text);
		}

		g_aiTargetDispatchSuppressed = true;
		((Rva006C9270GlobalData *)TheWritableGlobalData)->m_flag = 1;
		((Rva006C9270GlobalData *)TheWritableGlobalData)->m_tail = 0;

		return 2;
	}

	return 1;
}
