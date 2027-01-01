// Open-BFME5 conversions.

extern "C" int __cdecl memcmp(const void *a, const void *b, unsigned int n);

struct BfmeW1229
{
	const char *m_bfme00;
	int m_bfme04;
};

// The three gperf tables bfmeFind1229 reads, copied from retail .data.
// 0x012D52A8, 26 entries
BfmeW1229 g_bfmeWords1229[26] =
{
	{ "UP", 18 },
	{ "TAB", 17 },
	{ "HOME", 9 },
	{ "SPACE", 16 },
	{ "getCode", 102 },
	{ "getAscii", 107 },
	{ "DELETEKEY", 4 },
	{ "SHIFT", 15 },
	{ "addListener", 104 },
	{ "ESCAPED", 8 },
	{ "getController", 103 },
	{ "removeListener", 105 },
	{ "RIGHT", 14 },
	{ "getAnalogStickInfo", 106 },
	{ "LEFT", 11 },
	{ "CONTROL", 3 },
	{ "END", 6 },
	{ "DOWN", 5 },
	{ "ENTER", 7 },
	{ "INSERT", 10 },
	{ "PGUP", 13 },
	{ "isDown", 100 },
	{ "isToggled", 101 },
	{ "BACKSPACE", 1 },
	{ "CAPSLOCK", 2 },
	{ "PGDN", 12 },
};
// 0x012D5378
unsigned char g_bfmeLens1229[26] =
{
	2, 3, 4, 5, 7, 8, 9, 5, 11, 7, 13, 14, 5, 18, 4, 7,
	3, 4, 5, 6, 4, 6, 9, 9, 8, 4,
};
// 0x012D5394
signed char g_bfmeLookup1229[50] =
{
	-1, -1, 0, 1, 2, 3, -1, 4, 5, 6, 7, 8, 9, 10, 11, 12,
	-1, -1, 13, 14, -1, -1, 15, 16, 17, 18, 19, -1, -1, 20, -1, 21,
	-1, -1, 22, -1, -1, -1, -1, 23, -1, -1, -1, 24, -1, -1, -1, -1,
	-1, 25,
};

extern "C" int bfmeHash1229(const char *str, unsigned int len)
{
	const unsigned char asso_values[256] =
	{
	50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50,
	50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50,
	50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50,
	50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50,
	50, 0, 50, 0, 50, 0, 5, 25, 0, 10, 50, 30, 0, 50, 20, 0,
	0, 50, 50, 5, 15, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50,
	50, 50, 50, 50, 0, 0, 50, 50, 50, 0, 50, 50, 50, 50, 50, 0,
	50, 50, 0, 25, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50,
	50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50,
	50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50,
	50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50,
	50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50,
	50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50,
	50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50,
	50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50,
	50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50,
	};
	register unsigned int hval = len;

	switch (hval)
	{
	default:
		hval += asso_values[(unsigned char)str[7]];
		/*FALLTHROUGH*/
	case 7:
	case 6:
	case 5:
	case 4:
		hval += asso_values[(unsigned char)str[3]];
		/*FALLTHROUGH*/
	case 3:
	case 2:
		hval += asso_values[(unsigned char)str[1]];
		break;
	}
	return hval;
}

const BfmeW1229 *bfmeFind1229(const char *str, unsigned int len)
{
	int key;
	int index;
	const char *s;

	if (len <= 18 && len >= 2) {
		key = bfmeHash1229(str, len);
		if (key <= 49 && key >= 0) {
			index = g_bfmeLookup1229[key];
			if (index >= 0) {
				if (len == g_bfmeLens1229[index]) {
					s = g_bfmeWords1229[index].m_bfme00;
					if (*str == *s && !memcmp(str + 1, s + 1, len - 1))
						return &g_bfmeWords1229[index];
				}
			}
		}
	}
	return 0;
}
