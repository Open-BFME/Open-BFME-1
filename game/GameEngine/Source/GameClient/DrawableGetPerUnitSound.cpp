// ?getPerUnitSound@Drawable@@QBEPBVAudioEventRTS@@ABVAsciiString@@@Z
// cl: /O1
// Drawable::getPerUnitSound(const AsciiString &) const, retail 0x00416FE0 (97 B, ret 4).
// Identity: ILT 0x0000FD44 (tools/ilt_oracle.py CONFIRMED); matched callers include
// CommandXlatVoice and AIChargeTargetState::onEnter.
// /O1 is unusual for game code (other Drawable units use the default flags) and is
// why this body has its own file: /O1 reproduces retail's registers (name in
// EBX, this in EDI); at default flags the bank stayed 16 bytes off. Other game
// units built with /O1 include BfmeConv778.cpp and BfmeThreeHundredFiftySix.cpp.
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
};

// Retail calls ILT 0x0003B548, which jumps to the matched 48-byte name lookup
// BfmeThingSD::bfmeLookSD (0x001462D0, BfmeThreeHundredThirtyTwo.cpp): an
// empty-name check, then a find in the map at this+0x328, returning the
// mapped value's address or null.
struct BfmeKeySD;
class BfmeThingSD
{
public:
	void **bfmeLookSD(BfmeKeySD *key);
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
		// Retail calls the lookup with a null this when there is no parent;
		// the callee checks for it. Spelled out because the bytes need this form.
		sound = (const AudioEventRTS *)((BfmeThingSD *)0)->bfmeLookSD((BfmeKeySD *)&name);
	else
		sound = (const AudioEventRTS *)((BfmeThingSD *)resolveParent(m_parent))->bfmeLookSD((BfmeKeySD *)&name);
	if (sound != 0)
		return sound;
	return &BfmeTheEmptyAudioEvent;
}
