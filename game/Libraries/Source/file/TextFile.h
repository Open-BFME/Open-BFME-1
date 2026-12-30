#pragma once

// TextFile: a text file read whole and split into lines, without its comments. INI holds
// one at +0x834. WorldBuilder names this header (libraries/source/file/TextFile.h) and
// TextFile::ParseFile; its text "Invalid chr index in TextFile::classifyChar()" names the
// class and that function. getText and clear keep the ledger's names; members with no
// evidence for a name keep their address.

#include <vector>

class File;

struct Rva009CBFA0Elem
{
	const char *m_text;
	int m_lineNum;
};

class TextFile
{
public:
	TextFile();
	TextFile( File *file );
	virtual ~TextFile();

	bool ParseFile( File *file );
	void clear();
	int getNumLines() const { return m_lines.size(); }	// this header's own helper
	const char *getText( int index );
	int rva009CBC90( int index ) const;	// the line number; INI::getLineNum returns it

	static int classifyChar( int c );
	static void rva009CB970() throw();

private:
	char *m_buffer;				// +0x04
	_STL::vector<Rva009CBFA0Elem> m_lines;		// +0x08
};
