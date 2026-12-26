// cl: /O2 /EHsc /D_STLP_NO_EXCEPTIONS
// stlport
#include <vector>

// Retail 0x00423460 is Eva::setShouldPlay(EvaMessage), the one-argument
// sibling of the position-aware overload at 0x004233A0.
#include "../../Include/Common/Enums/EvaMessage.h"




// EvaCheckInfo records occupy 28 bytes in the parsed table at this+0x0c.
struct EvaCheckInfo
{
	unsigned char m_pad[28];
};

// EvaCheck records occupy 24 bytes in the live table at this+0x4c.
struct EvaCheck
{
	// EvaCheck::resetFromInfo is the established body at 0x00422B70.
	void resetFromInfo(const EvaCheckInfo *info);

	unsigned char m_pad[24];
};

// The live table's own size(), retail 0x009F44E0 (EvaUpdate.cpp). The plain
// vector<EvaCheck>::size() COMDAT belongs to units with another element stride.
class EvaCheckVec : public _STL::vector<EvaCheck>
{
public:
	int size() const { return _M_finish - _M_start; }
};

class Eva
{
public:
	void setShouldPlay(EvaMessage message);

	unsigned char m_head[0xc];
	_STL::vector<EvaCheckInfo> m_checkInfos;
	unsigned char m_mid[0x4c - 0x18];
	EvaCheckVec m_checks;
};

void Eva::setShouldPlay(EvaMessage message)
{
	if (message == EvaMessage_Invalid)
		return;

	if (message < 0)
		return;

	unsigned int checksCount = (unsigned int)m_checks.size();
	if ((unsigned int)message >= checksCount)
		return;

	unsigned int infoCount = (unsigned int)m_checkInfos.size();
	unsigned int liveCount = (unsigned int)m_checks.size();
	if (liveCount != infoCount)
		return;

	m_checks[message].resetFromInfo(&m_checkInfos[message]);
}
