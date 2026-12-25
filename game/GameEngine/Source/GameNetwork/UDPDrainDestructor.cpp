// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include

#include "GameNetwork/udp.h"

extern "C" __declspec(dllimport) int __stdcall shutdown(SOCKET socket, int how);

UDP::~UDP()
{
	char pending[1024];
	if (fd != -1) {
		shutdown(fd, 2);
		while (recvfrom(fd, pending, sizeof(pending), 0, 0, 0) > 0) {
		}
		closesocket(fd);
	}
}
