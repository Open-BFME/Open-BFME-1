// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME5: Win32LocalFile scalar-deleting destructor at retail RVA
// 0x009D1960.  The matched constructor at 0x009D1930 and complete destructor
// at 0x009D1950 install vtable 0x01143C10, whose LocalFile/File method slots
// and Win32LocalFileSystem::openFile allocation establish the concrete type.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?open@LocalFile@@UAE_NPBDH@Z" )() throw( ... );
extern "C" void __identifier( "?close@File@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?read@LocalFile@@UAEHPAXH@Z" )() throw( ... );
extern "C" void __identifier( "?write@LocalFile@@UAEHPBXH@Z" )() throw( ... );
extern "C" void __identifier( "?seek@LocalFile@@UAEHHW4seekMode@File@@@Z" )() throw( ... );
extern "C" void __identifier( "?nextLine@LocalFile@@UAEXPADH@Z" )() throw( ... );
extern "C" void __identifier( "?scanInt@LocalFile@@UAE_NAAH@Z" )() throw( ... );
extern "C" void __identifier( "?scanReal@LocalFile@@UAE_NAAM@Z" )() throw( ... );
extern "C" void __identifier( "?scanString@LocalFile@@UAE_NAAVAsciiString@@@Z" )() throw( ... );
extern "C" void __identifier( "?print@File@@UAA_NPBDZZ" )() throw( ... );
extern "C" void __identifier( "?size@File@@UAEHXZ" )() throw( ... );
extern "C" void __identifier( "?position@File@@UAEHXZ" )() throw( ... );
extern "C" void __identifier( "?readEntireAndClose@LocalFile@@UAEPADXZ" )() throw( ... );
extern "C" void __identifier( "?convertToRAMFile@LocalFile@@UAEPAVFile@@XZ" )() throw( ... );
extern "C" void __identifier( "?lock@File@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?unlock@File@@UAEXXZ" )() throw( ... );

class Win32LocalFile
{
public:
	virtual ~Win32LocalFile();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( win32LocalFileSlot01, Win32LocalFile, "?open@LocalFile@@UAE_NPBDH@Z" )
	BFME_TABLE_SLOT( win32LocalFileSlot02, Win32LocalFile, "?close@File@@UAEXXZ" )
	BFME_TABLE_SLOT( win32LocalFileSlot03, Win32LocalFile, "?read@LocalFile@@UAEHPAXH@Z" )
	BFME_TABLE_SLOT( win32LocalFileSlot04, Win32LocalFile, "?write@LocalFile@@UAEHPBXH@Z" )
	BFME_TABLE_SLOT( win32LocalFileSlot05, Win32LocalFile, "?seek@LocalFile@@UAEHHW4seekMode@File@@@Z" )
	BFME_TABLE_SLOT( win32LocalFileSlot06, Win32LocalFile, "?nextLine@LocalFile@@UAEXPADH@Z" )
	BFME_TABLE_SLOT( win32LocalFileSlot07, Win32LocalFile, "?scanInt@LocalFile@@UAE_NAAH@Z" )
	BFME_TABLE_SLOT( win32LocalFileSlot08, Win32LocalFile, "?scanReal@LocalFile@@UAE_NAAM@Z" )
	BFME_TABLE_SLOT( win32LocalFileSlot09, Win32LocalFile, "?scanString@LocalFile@@UAE_NAAVAsciiString@@@Z" )
	BFME_TABLE_SLOT( win32LocalFileSlot10, Win32LocalFile, "?print@File@@UAA_NPBDZZ" )
	BFME_TABLE_SLOT( win32LocalFileSlot11, Win32LocalFile, "?size@File@@UAEHXZ" )
	BFME_TABLE_SLOT( win32LocalFileSlot12, Win32LocalFile, "?position@File@@UAEHXZ" )
	BFME_TABLE_SLOT( win32LocalFileSlot13, Win32LocalFile, "?readEntireAndClose@LocalFile@@UAEPADXZ" )
	BFME_TABLE_SLOT( win32LocalFileSlot14, Win32LocalFile, "?convertToRAMFile@LocalFile@@UAEPAVFile@@XZ" )
	BFME_TABLE_SLOT( win32LocalFileSlot15, Win32LocalFile, "?lock@File@@UAEXXZ" )
	BFME_TABLE_SLOT( win32LocalFileSlot16, Win32LocalFile, "?unlock@File@@UAEXXZ" )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceWin32LocalFileDeletingDestructor(const Win32LocalFile &that)
{
	Win32LocalFile value(that);
}
