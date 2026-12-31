#pragma once

#include "../../../GameEngine/Source/Common/System/xfer.h"

// A version pair written before a block of saved data.
struct XferVersionPair
{
	XferVersionPair( unsigned char version, unsigned char currentVersion )
	{
		m_version.data[0] = version;
		m_version.data[1] = currentVersion;
	}

	operator Xfer::Version &() { return m_version; }

	Xfer::Version m_version;
};
