// Open-BFME5 conversions.

extern "C" int __cdecl memcmp(const void *a, const void *b, unsigned int n);

struct BfmeW1228
{
	const char *m_bfme00;
	int m_bfme04;
};

// The keyword tables bfmeFind1228 reads, with retail's initial values:
// words at VA 0x012D5DCC, their lengths at 0x012D5DFC, hash slots at 0x012D5E04.
BfmeW1228 g_bfmeWords1228[6] =
{
	{ "align", 1 },
	{ "height", 2 },
	{ "scaleMode", 4 },
	{ "width", 3 },
	{ "addListener", 100 },
	{ "removeListener", 101 }
};
unsigned char g_bfmeLens1228[6] = { 5, 6, 9, 5, 11, 14 };
signed char g_bfmeLookup1228[15] = { -1, -1, -1, -1, -1, 0, 1, -1, -1, 2, 3, 4, -1, -1, 5 };

extern "C" int bfmeHash1228(const char *str, unsigned int len)
{
	const unsigned char asso_values[256] =
	{
		15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15,
		15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15,
		15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15,
		15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15,
		15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 0, 15, 15, 15,
		15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15,
		15, 15, 15, 0, 0, 0, 15, 0, 15, 0, 15, 15, 0, 15, 15, 0,
		15, 15, 15, 15, 5, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15,
		15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15,
		15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15,
		15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15,
		15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15,
		15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15,
		15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15,
		15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15,
		15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15,
	};
	register unsigned int hval = len;
	switch (hval)
	{
	default:
		hval += asso_values[(unsigned char)str[7]];
	case 7:
	case 6:
	case 5:
	case 4:
		hval += asso_values[(unsigned char)str[3]];
	case 3:
	case 2:
		hval += asso_values[(unsigned char)str[1]];
		break;
	}
	return hval;
}

const BfmeW1228 *bfmeFind1228(const char *str, unsigned int len)
{
	int key;
	int index;
	const char *s;

	if (len <= 14 && len >= 5) {
		key = bfmeHash1228(str, len);
		if (key <= 14 && key >= 0) {
			index = g_bfmeLookup1228[key];
			if (index >= 0) {
				if (len == g_bfmeLens1228[index]) {
					s = g_bfmeWords1228[index].m_bfme00;
					if (*str == *s && !memcmp(str + 1, s + 1, len - 1))
						return &g_bfmeWords1228[index];
				}
			}
		}
	}
	return 0;
}
