// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD
//
// Win32BIGFileSystem's two destructors.
//
//   ??1Win32BIGFileSystem@@   0x009CC370, 11 bytes: installs its own vtable
//                             0x01143B40 and tail-jumps to ~ArchiveFileSystem at
//                             0x009CA550, which is matched.
//   ??_GWin32BIGFileSystem@@  0x009CC440, 30 bytes: slot 0 of that same vtable,
//                             and it calls the scalar one above.
//
// The pair confirms itself -- the deleting destructor's call to the scalar one
// is a REL32, which build.py resolves by name and compares against retail, so a
// wrong address for either fails rather than hides. That is worth stating
// because a 30-byte deleting destructor is otherwise the classic unfalsifiable
// row: strip the two relocations and every one of them looks the same.
//
// The destructor emits this unit's copy of ??_7Win32BIGFileSystem@@6B@. Retail's
// table at 0x01143B40 is slot 0 above and then ten implemented slots, none of
// them pure: init 0x009CC590, the unnamed 0x009CC710, closeArchiveFile
// 0x009CD660, closeAllArchiveFiles 0x009CD780, ArchiveFileSystem's two openFile
// 0x009CA5E0/0x009CA6E0, closeAllFiles 0x009CC3B0, doesFileExist 0x009CA150,
// loadBigFilesFromDirectory 0x009CDB90 and loadIntoDirectoryTree 0x009CACF0.
// Ten pure placeholders here made the copy [??_E, __purecall x10]. Slot 2 has
// no ledger name to reference, so the view declares slot zero only.


class ArchiveFileMapStandIn
{
	void *m_node[4];	// _Rb_tree is 0x10 bytes; only the size matters here
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/ArchiveFileSystem.h
class ArchiveFileSystem
{
public:
	virtual ~ArchiveFileSystem();											// slot 0

protected:
	ArchiveFileMapStandIn m_archiveFileMap;	// +0x04
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/Win32Device/Common/Win32BIGFileSystem.h
class Win32BIGFileSystem : public ArchiveFileSystem
{
public:
	virtual ~Win32BIGFileSystem();
};

// ??1Win32BIGFileSystem@@UAE@XZ
Win32BIGFileSystem::~Win32BIGFileSystem()
{
}
