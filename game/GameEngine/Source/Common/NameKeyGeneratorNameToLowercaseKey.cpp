// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/sweep /Iinputs/reference/shims/namekeygenerator /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib
// stlport
/*
**	Command & Conquer Generals Zero Hour(tm)
**	Copyright 2025 Electronic Arts Inc.
**
**	This program is free software: you can redistribute it and/or modify
**	it under the terms of the GNU General Public License as published by
**	the Free Software Foundation, either version 3 of the License, or
**	(at your option) any later version.
**
**	This program is distributed in the hope that it will be useful,
**	but WITHOUT ANY WARRANTY; without even the implied warranty of
**	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
**	GNU General Public License for more details.
**
**	You should have received a copy of the GNU General Public License
**	along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

// The asset library's own string-to-key table, retail 0x009EDD70. Its layout is
// older than the engine's NameKeyGenerator: buckets without a vtable, sockets at
// +0x04, no key-to-bucket index. The engine's nameToLowercaseKey (0x00090140) is
// NameKeyGeneratorNameToLowercaseKeyIndexed.cpp. See
// targets/game/reverse/identity_evidence/009edd70-asset-library-namekey-class.md.

#include "PreRTS.h"

// calcHashForLowercaseString lives in Common/NameKeyGenerator.cpp (matched
// standalone body @0x8F3C0); declared here rather than shared so this TU
// emits the same out-of-line call retail makes (through its ILT thunk).
UnsignedInt calcHashForLowercaseString(const char* p);

class Rva009EDD70NameKeyGenerator
{
public:
	NameKeyType nameToLowercaseKey(const char *nameString);

private:
	enum { SOCKET_COUNT = 45007 };

	struct Bucket
	{
		Bucket() : m_nextInSocket(NULL), m_key(NAMEKEY_INVALID) { }
		Bucket *m_nextInSocket;
		NameKeyType m_key;
		AsciiString m_nameString;
	};

	unsigned char m_pad00[4];
	Bucket *m_sockets[SOCKET_COUNT];	// +0x04
	UnsignedInt m_nextID;				// +0x2BF40
};

NameKeyType Rva009EDD70NameKeyGenerator::nameToLowercaseKey(const char *nameString)
{
	if (nameString == NULL)
		return NAMEKEY_INVALID;

	UnsignedInt hash = calcHashForLowercaseString(nameString) % SOCKET_COUNT;

	for (Bucket *b = m_sockets[hash]; b; b = b->m_nextInSocket)
	{
		if (_strcmpi(nameString, b->m_nameString.str()) == 0)
			return b->m_key;
	}

	Bucket *b = new Bucket;
	b->m_key = (NameKeyType)m_nextID++;
	b->m_nameString = nameString;
	b->m_nextInSocket = m_sockets[hash];
	m_sockets[hash] = b;

	return b->m_key;
}
