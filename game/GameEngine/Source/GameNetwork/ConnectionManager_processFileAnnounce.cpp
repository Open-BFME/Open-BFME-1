// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport
// ConnectionManager::processFileAnnounce, RVA0x0066A030, 256 bytes.
// Matched incoming type20 dispatcher calls ILT0x89F4 to this body.
// Record the filename and recipient mask by command ID, then initialize each
// player's file-transfer progress: zero for recipients and 100 for nonrecipients.
// BFME owns these maps in ConnectionManager at +12118/+12124/+12130.
// The filename result is a full-expression temporary. Inline forwarding to
// StringBase<char> preserves its real assignment and destruction lifetime.

#include <stl/_config.h>
#undef _STLP_DEFAULT_CONSTRUCTOR_BUG

#include "../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

class NetFileAnnounceCommandMsg
{
public:
	unsigned short getFileID();
	AsciiString getRealFilename();
	unsigned char getPlayerMask();
};

// symbols.csv pins this getter spelling to 0x000106D6, the rowed five-byte
// incremental-link thunk ?j_000106d6 whose target 0x00675610 is the matched
// StringBase<char> return body (NetCommandMsg_text.cpp); the call site keeps
// retail's target.
#pragma comment(linker, "/alternatename:?getRealFilename@NetFileAnnounceCommandMsg@@QAE?AVAsciiString@@XZ=?getRealFilename@NetFileAnnounceCommandMsg@@QAE?AV?$StringBase@D@@XZ")

#include <map>

typedef std::map<unsigned short, AsciiString> FileCommandMap;
typedef std::map<unsigned short, unsigned char> FileMaskMap;
typedef std::map<unsigned short, int> FileProgressMap;

class ConnectionManager
{
private:
	void processFileAnnounce(NetFileAnnounceCommandMsg *msg);

	unsigned char m_unknown[0x12118];
	FileCommandMap m_fileCommandMap;
	FileMaskMap m_fileRecipientMaskMap;
	FileProgressMap m_fileProgressMap[8];
};

void ConnectionManager::processFileAnnounce(NetFileAnnounceCommandMsg *msg)
{
	m_fileCommandMap[msg->getFileID()] = msg->getRealFilename();
	m_fileRecipientMaskMap[msg->getFileID()] = msg->getPlayerMask();
	for (int i = 0; i < 8; ++i) {
		if ((1 << i) & msg->getPlayerMask()) {
			m_fileProgressMap[i][msg->getFileID()] = 0;
		} else {
			m_fileProgressMap[i][msg->getFileID()] = 100;
		}
	}
}
