class LocalFileSystem
{
public:
	LocalFileSystem();

	virtual void bfmeSlot00EBB();
	virtual void bfmeInitEBB();
	virtual void bfmeSlot02EBB();
	virtual void bfmeSlot03EBB();
	virtual char bfmeExistsEBB(const char *name);
};

class ArchiveFileSystem
{
public:
	ArchiveFileSystem();

	virtual void bfmeSlot00EBB();
	virtual void bfmeInitEBB();

	unsigned char m_bfmeBodyEBB[0x28];
};

LocalFileSystem *TheLocalFileSystem = 0;
extern ArchiveFileSystem *TheArchiveFileSystem;
extern char g_rva00061DE0;

// GameEngine::init calls this on the object createFileSystem returns; the body
// uses nothing of it.
class FileSystem { public: void init(); };

void FileSystem::init()
{
	TheLocalFileSystem = new LocalFileSystem();
	TheArchiveFileSystem = new ArchiveFileSystem();

	TheLocalFileSystem->bfmeInitEBB();
	TheArchiveFileSystem->bfmeInitEBB();

	if (!TheLocalFileSystem->bfmeExistsEBB("shaders.big"))
		g_rva00061DE0 = 1;
}
