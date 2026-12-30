// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport
// TextFile, retail block 0x009CB970..0x009CC27A, one-slot vtable VA 0x01143B3C. It reads
// a whole File, splits it into lines and drops comments; INI holds one.

#include "TextFile.h"

extern "C" void *__cdecl memset( void *, int, unsigned int );
extern "C" __declspec(dllimport) int __cdecl isspace( int c );

extern "C" {
int g_Va0134CC58[0x100] = { 0 };	// each character's class
char g_Va0134D058 = 0;			// set once the table is filled
}

class File
{
public:
	virtual void slot0();
	virtual void slot1();
	virtual void slot2();
	virtual int read(void *buffer, int bytes);
	virtual void slot4();
	virtual void slot5();
	virtual void slot6();
	virtual void slot7();
	virtual void slot8();
	virtual void slot9();
	virtual void slot10();
	virtual int size(void);
};

void TextFile::rva009CB970() throw()
{
	int i;
	int (__cdecl *fn)( int c );

	if( g_Va0134D058 )
		return;
	memset( g_Va0134CC58, 0, 0x100 );
	fn = isspace;
	g_Va0134D058 = 1;
	for( i = 0; i < 0x100; i++ )
		if( fn( i ) )
			g_Va0134CC58[i] = 2;
	g_Va0134CC58['\n'] = 1;
	g_Va0134CC58['\r'] = 1;
	g_Va0134CC58[';'] = 3;
}

int TextFile::classifyChar( int c )
{
	return g_Va0134CC58[c];
}

const char *TextFile::getText( int index )
{
	if( index < (int)m_lines.size() )
		return m_lines[index].m_text;
	return 0;
}

int TextFile::rva009CBC90( int index ) const
{
	if( index < (int)m_lines.size() )
		return m_lines[index].m_lineNum;
	return 0;
}

// Retail 0x009CBDC0. Its row, 0x009CBFE0's and 0x009CC220's stay under their old names until
// the table's address can be recorded; see identity_evidence/file-library-textfile.md.
// ??0TextFile@@ present-unmatched
TextFile::TextFile()
	: m_buffer( 0 )
{
	rva009CB970();
}

void TextFile::clear()
{
	m_lines.clear();
	if( m_buffer != 0 )
	{
		delete [] m_buffer;
		m_buffer = 0;
	}
}

// Retail 0x009CBFE0.
// ??1TextFile@@ present-unmatched
TextFile::~TextFile()
{
	clear();
}

bool TextFile::ParseFile(File *file)
{
	int lineStart = 1;
	int size = file->size();
	int i = 0;
	char *token = 0;
	int line = 1;
	m_buffer = new char[size + 1];
	file->read(m_buffer, size);
	m_buffer[size] = 0;
	int cls = g_Va0134CC58[(unsigned char)m_buffer[0]];
	while (i < size) {
		switch (cls) {
		case 0:
		case 2: {
			bool meaningful = cls == 0;
			if (lineStart == 1) {
				token = m_buffer + i;
				++i;
				cls = g_Va0134CC58[(unsigned char)m_buffer[i]];
			}
			lineStart = 0;
			while ((i < size && cls == 0) || cls == 2) {
				if (cls == 2)
					m_buffer[i] = ' ';
				else
					meaningful = true;
				++i;
				cls = g_Va0134CC58[(unsigned char)m_buffer[i]];
			}
			if (meaningful) {
				Rva009CBFA0Elem elem;
				elem.m_text = token;
				elem.m_lineNum = line;
				m_lines.push_back(elem);
			} else {
				token = 0;
			}
			break;
		}
		case 1:
			lineStart = 1;
			while (i < size && cls == 1) {
				line += m_buffer[i] == '\r';
				m_buffer[i] = 0;
				++i;
				cls = g_Va0134CC58[(unsigned char)m_buffer[i]];
			}
			break;
		case 3:
			while (i < size && cls != 1) {
				m_buffer[i] = 0;
				++i;
				cls = g_Va0134CC58[(unsigned char)m_buffer[i]];
			}
			lineStart = 1;
			break;
		}
	}
	return true;
}

// Retail 0x009CC220.
// ??0TextFile@@QAE@PAVFile@@@Z present-unmatched
TextFile::TextFile( File *file )
	: m_buffer( 0 )
{
	rva009CB970();
	ParseFile( file );
}
