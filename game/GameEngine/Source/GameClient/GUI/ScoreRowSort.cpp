// cl: /O2 /Ob0 /DNDEBUG /MD
// Retail 0x00577880: STLport sort driver for eight-byte score rows.

struct ScoreRowSortValue
{
	unsigned int first;
	unsigned int second;
};

void scoreRowIntrosort( ScoreRowSortValue *, ScoreRowSortValue *, int,
	int, ScoreRowSortValue * );
void scoreRowFinalInsertionSort( ScoreRowSortValue *, ScoreRowSortValue *,
	ScoreRowSortValue * );

void _bfme_sortScoreRows( ScoreRowSortValue *first, ScoreRowSortValue *last )
{
	if( first != last )
	{
		int count = (int)( last - first );
		int depth = 0;
		while( count != 1 )
		{
			count >>= 1;
			++depth;
		}
		scoreRowIntrosort( first, last, 0, depth * 2,
			*(ScoreRowSortValue * volatile *)&first );
		scoreRowFinalInsertionSort( first, last,
			*(ScoreRowSortValue * volatile *)&first );
	}
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?scoreRowFinalInsertionSort@@YAXPAUScoreRowSortValue@@00@Z=?Rva00576FF0@@YAXPAVRva00576FF0Elem@@0PAX@Z")
#pragma comment(linker, "/alternatename:?scoreRowIntrosort@@YAXPAUScoreRowSortValue@@0HH0@Z=??$__introsort_loop@PAUS4SortElem8@@U1@HUS4Cmp00575AA0@@@_STL@@YAXPAUS4SortElem8@@00HUS4Cmp00575AA0@@@Z")
