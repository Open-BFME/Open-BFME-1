// cl: /Od

char *bfmeFillV14(char *p, unsigned n, char v);
class BfmeStrV14
{
public:
	BfmeStrV14 *bfmeAssignV14(char *first, char *last, unsigned n, char v);
	void bfmeEraseV14(char *first, char *last);
	void bfmeInsertV14(char *at, unsigned n, char v);
};

BfmeStrV14 *BfmeStrV14::bfmeAssignV14(char *first, char *last, unsigned n, char v)
{
	char unused[8];
	unsigned dist = (unsigned)(last - first);

	if (dist >= n)
	{
		bfmeFillV14(first, n, v);
		bfmeEraseV14(first + n, last);
	}
	else
	{
		bfmeFillV14(first, dist, v);
		bfmeInsertV14(last, n - dist, v);
	}
	return this;
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?bfmeInsertV14@BfmeStrV14@@QAEXPADID@Z=?bfmeInsertNChV48@@YGPADPADID@Z")
#pragma comment(linker, "/alternatename:?bfmeEraseV14@BfmeStrV14@@QAEXPAD0@Z=?erase@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAEPADPAD0@Z")
