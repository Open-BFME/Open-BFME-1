// cl: /DNDEBUG /MD /EHsc
// BFME retail layout witness: bfme_layout.py UpgradeMuxData, plus the
// removal helper at 0x002D9C40.  The two masks lead the BFME object at +0x00
// and +0x18; activation/conflict name vectors follow at +0x30 and +0x3c.
// stlport

#include <bitset>
#include <string.h>
#include <vector>

#include "../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

// Retail has this test pasted in.
template <> inline bool StringBase<char>::isEmpty() const
{
	return !m_data || m_data->length == 0;
}

template <int NUMBITS>
class BitFlags
{
public:
	void set(unsigned int bit)
	{
		m_bits._Unchecked_set((size_t)bit);
	}

	// This mirror holds 192 bits (the masks sit at +0x00 and +0x18), so a
	// member clear() would emit a six-dword ?clear@?$BitFlags@$0IA@@@ copy
	// that loses to retail's four-dword body at 0x00065E10; retail inlines
	// the clear here, so it is a TU-local helper.
	_STL::bitset<192> m_bits;
};

template <int NUMBITS>
static inline void clearMaskBits(BitFlags<NUMBITS> &mask)
{
	mask.m_bits.reset();
}

	typedef BitFlags<128> UpgradeMaskType;

class UpgradeTemplate
{
public:
	unsigned int getUpgradeMask() const
	{
		return *reinterpret_cast<const unsigned int *>(
			reinterpret_cast<const unsigned char *>(this) + 0x20);
	}
};

class UpgradeCenter
{
public:
	const UpgradeTemplate *findUpgrade(const AsciiString &name) const;
};

extern UpgradeCenter *TheUpgradeCenter;

class INIException
{
public:
	char *m_failureMessage;
	int m_argCount;
	INIException(int argCount, const char *message, ...);
	INIException(const INIException &other);
	~INIException();
};

class Rva002D9FF0UpgradeMuxData
{
public:
	void getUpgradeActivationMasks(UpgradeMaskType &activation,
		UpgradeMaskType &conflicting) const;

private:
	mutable UpgradeMaskType m_activationMask;
	mutable UpgradeMaskType m_conflictingMask;
	mutable _STL::vector<AsciiString> m_activationUpgradeNames;
	mutable _STL::vector<AsciiString> m_conflictingUpgradeNames;
};

// ?getUpgradeActivationMasks@UpgradeMuxData@@QBEXAAV?$BitFlags@$0IA@@@0@Z
void Rva002D9FF0UpgradeMuxData::getUpgradeActivationMasks(
	UpgradeMaskType &activation, UpgradeMaskType &conflicting) const
{
	if (!m_activationUpgradeNames.empty() || !m_conflictingUpgradeNames.empty())
	{
		clearMaskBits(m_activationMask);
		clearMaskBits(m_conflictingMask);

		_STL::vector<AsciiString>::const_iterator it;
		for (it = m_activationUpgradeNames.begin();
			it != m_activationUpgradeNames.end(); ++it)
		{
			const UpgradeTemplate *theTemplate =
				TheUpgradeCenter->findUpgrade(*(const AsciiString *)it);
			if (!theTemplate && !it->isEmpty() && !it->isNone())
			{
				throw INIException(3,
					"An upgrade module references %s, which is not an Upgrade",
					it->str());
			}

			m_activationMask.set(theTemplate->getUpgradeMask());
		}

		for (it = m_conflictingUpgradeNames.begin();
			it != m_conflictingUpgradeNames.end(); ++it)
		{
			const UpgradeTemplate *theTemplate =
				TheUpgradeCenter->findUpgrade(*(const AsciiString *)it);
			if (!theTemplate && !it->isEmpty() && !it->isNone())
			{
				throw INIException(3,
					"An upgrade module references %s, which is not an Upgrade",
					it->str());
			}

			m_conflictingMask.set(theTemplate->getUpgradeMask());
		}

		m_activationUpgradeNames.clear();
		m_conflictingUpgradeNames.clear();
	}

	activation = m_activationMask;
	conflicting = m_conflictingMask;
}
