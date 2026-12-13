// ?getPerUnitSound@Drawable@@QBEPBVAudioEventRTS@@ABVAsciiString@@@Z
// cl: /O1
// Drawable::getPerUnitSound(const AsciiString &) const, retail 0x00416FE0 (97 B, ret 4).
// Identity: ILT pin 0x0003B548 (tools/ilt_oracle.py CONFIRMED) and the DozerAction,
// VoiceCrush and VoiceSupply callers. Walks the per-unit sound providers at +0x158,
// then asks the final override of the parent template; falls back to the shared
// empty event (0x012F1318). /O1 settles retail's register choice (name in EBX,
// this in EDI) and with no barrier the name loads first, as in retail.
class AudioEventRTS;
class AsciiString;

extern AudioEventRTS BfmeTheEmptyAudioEvent;

class BfmePerUnitSoundFinder
{
public:
	virtual void unused();
	virtual const AudioEventRTS *find(const AsciiString &name);
};

class BfmePerUnitSoundEntry
{
public:
	virtual void slot00(); virtual void slot04(); virtual void slot08();
	virtual void slot0c(); virtual void slot10(); virtual void slot14();
	virtual void slot18(); virtual void slot1c(); virtual void slot20();
	virtual void slot24(); virtual void slot28();
	virtual BfmePerUnitSoundFinder *getFinder();
};

class Overridable
{
public:
	const Overridable *getFinalOverride() const;

	void *m_vtable;
	Overridable *m_nextOverride;
};

class BfmeOverridable : public Overridable
{
public:
	const AudioEventRTS *bfmeLookupPerUnitSound(const AsciiString &name);
};

__forceinline BfmeOverridable *resolveParent(BfmeOverridable *parent)
{
	if (parent->m_nextOverride != 0)
		return (BfmeOverridable *)parent->m_nextOverride->getFinalOverride();
	return parent;
}

class Drawable
{
public:
	const AudioEventRTS *getPerUnitSound(const AsciiString &name) const;
	BfmePerUnitSoundEntry **getPerUnitSounds() const { return m_perUnitSounds; }

private:
	void *m_vtable;
	BfmeOverridable *m_parent;
	unsigned char m_unreconstructed08[0x150];
	BfmePerUnitSoundEntry **m_perUnitSounds;
};

const AudioEventRTS *Drawable::getPerUnitSound(const AsciiString &name) const
{
	BfmePerUnitSoundEntry **entry = getPerUnitSounds();
	if (entry != 0)
	{
		do
		{
			BfmePerUnitSoundEntry *current = *entry;
			if (current == 0)
				break;
			BfmePerUnitSoundFinder *finder = current->getFinder();
			if (finder != 0)
			{
				const AudioEventRTS *sound = finder->find(name);
				if (sound != 0)
					return sound;
			}
			entry++;
		} while (entry != 0);
	}

	const AudioEventRTS *sound;
	if (m_parent == 0)
		sound = ((BfmeOverridable *)0)->bfmeLookupPerUnitSound(name);
	else
		sound = resolveParent(m_parent)->bfmeLookupPerUnitSound(name);
	if (sound != 0)
		return sound;
	return &BfmeTheEmptyAudioEvent;
}
