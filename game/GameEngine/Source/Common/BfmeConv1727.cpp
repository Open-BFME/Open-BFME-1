class BfmeRoomQR
{
public:
	BfmeRoomQR(const BfmeRoomQR &other);
	~BfmeRoomQR() throw() {}

	int m_bfmeHandleQR;
};

struct BfmeElemQR
{
	int m_bfmeAQR;
	int m_bfmeBQR;
	int m_bfmeCQR;
	BfmeRoomQR m_bfmeRoomQR;
};

void __cdecl bfmeDoQR(BfmeElemQR *slot, BfmeElemQR value, void *extra);

void __cdecl bfmeEachQR(BfmeElemQR *first, BfmeElemQR *last, int unused, void *extra)
{
	while (first != last)
	{
		bfmeDoQR(first, *first, extra);
		++first;
	}
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:??0BfmeRoomQR@@QAE@ABV0@@Z=??0?$StringBase@D@@AAE@ABV0@@Z")
#pragma comment(linker, "/alternatename:?bfmeDoQR@@YAXPAUBfmeElemQR@@U1@PAX@Z=?__unguarded_linear_insert@@YAXPAUQ3SortElem16@@U1@UQ3SortCompare@@@Z")
