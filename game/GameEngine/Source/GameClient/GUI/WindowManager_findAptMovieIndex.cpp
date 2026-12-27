class AsciiString;

struct AptMovieRecord
{
	char fields[8];
	int index;
};

class AptMovieRegistry
{
public:
	AptMovieRecord *find(const AsciiString &movie);
// Nothing defines this name; its pin is the ILT ?j_00014d49@@YAXXZ
// (gen-thunk thunks_009.cpp; target 0x0086a470), so bind it there.
#pragma comment(linker, "/alternatename:?find@AptMovieRegistry@@QAEPAUAptMovieRecord@@ABVAsciiString@@@Z=??$_M_find@VAsciiString@@@?$hashtable@URva0046A470Value@@VAsciiString@@U?$hash@VAsciiString@@@rts@@URva0046A470ExtractKey@@U?$equal_to@VAsciiString@@@_STL@@V?$allocator@URva0046A470Value@@@7@@_STL@@ABEPAU?$_Hashtable_node@URva0046A470Value@@@1@ABVAsciiString@@@Z")

};

class WindowManager
{
public:
	int findAptMovieIndex(const AsciiString &movie);

private:
	char m_fieldsBeforeAptMovies[0x58];
	AptMovieRegistry m_aptMovies;
};

int WindowManager::findAptMovieIndex(const AsciiString &movie)
{
	AptMovieRecord *record = m_aptMovies.find(movie);
	if (!record)
		return -1;
	return record->index;
}
