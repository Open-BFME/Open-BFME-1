// cl: /DNDEBUG /MD /EHsc
// GameEngine::createFileSystem, retail 0x0006C100, 86 bytes. GameEngine::init calls it
// through table slot +0x50 and stores the result in TheFileSystem. See
// targets/game/reverse/identity_evidence/file-library-filesystem.md.
class FileSystem;

// FileSystem's constructor, 0x009C85B0, under its recorded name (TinyVfptrCtors.cpp).
class Rva009C85B0
{
public:
	Rva009C85B0();
	int m_vftable;
};

class GameEngine
{
protected:
	virtual FileSystem *createFileSystem();
};

FileSystem *GameEngine::createFileSystem()
{
	return reinterpret_cast<FileSystem *>( new Rva009C85B0 );
}
