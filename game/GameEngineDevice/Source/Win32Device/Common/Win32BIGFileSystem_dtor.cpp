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


#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?init@Win32BIGFileSystem@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?openArchiveFile@Win32BIGFileSystem@@UAEPAVArchiveFile@@PBD@Z" )() throw( ... );
extern "C" void __identifier( "?closeArchiveFile@Win32BIGFileSystem@@UAEXPBD@Z" )() throw( ... );
extern "C" void __identifier( "?closeAllArchiveFiles@Win32BIGFileSystem@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?openFile@ArchiveFileSystem@@UAEPAVFile@@PBDH@Z" )() throw( ... );
extern "C" void __identifier( "?openFile@ArchiveFileSystem@@UAEPAVFile@@PBDHHH@Z" )() throw( ... );
extern "C" void __identifier( "?closeAllFiles@Win32BIGFileSystem@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?doesFileExist@ArchiveFileSystem@@UBE_NPBD@Z" )() throw( ... );
extern "C" void __identifier( "?loadBigFilesFromDirectory@Win32BIGFileSystem@@UAE_NVAsciiString@@0_N@Z" )() throw( ... );
extern "C" void __identifier( "?loadIntoDirectoryTree@ArchiveFileSystem@@MAEXPBVArchiveFile@@ABVAsciiString@@_N@Z" )() throw( ... );
extern "C" void __identifier( "?Rva009CC390Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva009CC380Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva009CC3A0Noop@@YAXXZ" )() throw( ... );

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
public:
	BFME_TABLE_BASE
	virtual void archiveFileSystemSlot01() = 0;
	virtual void archiveFileSystemSlot02() = 0;
	virtual void archiveFileSystemSlot03() = 0;
	virtual void archiveFileSystemSlot04() = 0;
	virtual void archiveFileSystemSlot05() = 0;
	virtual void archiveFileSystemSlot06() = 0;
	virtual void archiveFileSystemSlot07() = 0;
	virtual void archiveFileSystemSlot08() = 0;
	virtual void archiveFileSystemSlot09() = 0;
	virtual void archiveFileSystemSlot10() = 0;
	virtual void archiveFileSystemSlot11() = 0;
	virtual void archiveFileSystemSlot12() = 0;
	virtual void archiveFileSystemSlot13() = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/Win32Device/Common/Win32BIGFileSystem.h
class Win32BIGFileSystem : public ArchiveFileSystem
{
public:
	virtual ~Win32BIGFileSystem();
public:
	BFME_TABLE_SLOT( archiveFileSystemSlot01, ArchiveFileSystem, "?init@Win32BIGFileSystem@@UAEXXZ" )
	BFME_TABLE_SLOT( archiveFileSystemSlot02, ArchiveFileSystem, "?openArchiveFile@Win32BIGFileSystem@@UAEPAVArchiveFile@@PBD@Z" )
	BFME_TABLE_SLOT( archiveFileSystemSlot03, ArchiveFileSystem, "?closeArchiveFile@Win32BIGFileSystem@@UAEXPBD@Z" )
	BFME_TABLE_SLOT( archiveFileSystemSlot04, ArchiveFileSystem, "?closeAllArchiveFiles@Win32BIGFileSystem@@UAEXXZ" )
	BFME_TABLE_SLOT( archiveFileSystemSlot05, ArchiveFileSystem, "?openFile@ArchiveFileSystem@@UAEPAVFile@@PBDH@Z" )
	BFME_TABLE_SLOT( archiveFileSystemSlot06, ArchiveFileSystem, "?openFile@ArchiveFileSystem@@UAEPAVFile@@PBDHHH@Z" )
	BFME_TABLE_SLOT( archiveFileSystemSlot07, ArchiveFileSystem, "?closeAllFiles@Win32BIGFileSystem@@UAEXXZ" )
	BFME_TABLE_SLOT( archiveFileSystemSlot08, ArchiveFileSystem, "?doesFileExist@ArchiveFileSystem@@UBE_NPBD@Z" )
	BFME_TABLE_SLOT( archiveFileSystemSlot09, ArchiveFileSystem, "?loadBigFilesFromDirectory@Win32BIGFileSystem@@UAE_NVAsciiString@@0_N@Z" )
	BFME_TABLE_SLOT( archiveFileSystemSlot10, ArchiveFileSystem, "?loadIntoDirectoryTree@ArchiveFileSystem@@MAEXPBVArchiveFile@@ABVAsciiString@@_N@Z" )
	BFME_TABLE_SLOT( archiveFileSystemSlot11, ArchiveFileSystem, "?Rva009CC390Noop@@YAXXZ" )
	BFME_TABLE_SLOT( archiveFileSystemSlot12, ArchiveFileSystem, "?Rva009CC380Noop@@YAXXZ" )
	BFME_TABLE_SLOT( archiveFileSystemSlot13, ArchiveFileSystem, "?Rva009CC3A0Noop@@YAXXZ" )
};

// ??1Win32BIGFileSystem@@UAE@XZ
Win32BIGFileSystem::~Win32BIGFileSystem()
{
}
