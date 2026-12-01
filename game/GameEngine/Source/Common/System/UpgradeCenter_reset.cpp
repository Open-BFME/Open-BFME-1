// cl: /DNDEBUG /MD /EHsc

class Image;

class AsciiString
{
public:
	bool isNotEmpty() const
	{
		return m_data && *(unsigned short *)(m_data + 4) != 0;
	}

	void clear();

private:
	char *m_data;
};

class ImageCollection
{
public:
	const Image *findImageByName(const AsciiString &name);
};

extern ImageCollection *TheMappedImageCollection;

class UpgradeTemplate
{
public:
	void cacheButtonImageLocal()
	{
		if (m_buttonImageName.isNotEmpty())
		{
			m_buttonImage = TheMappedImageCollection->findImageByName(m_buttonImageName);
			m_buttonImageName.clear();
		}
	}

	UpgradeTemplate *friendGetNextLocal()
	{
		return m_next;
	}

private:
	char m_padding[0x108];
	UpgradeTemplate *m_next;
	UpgradeTemplate *m_prev;
	AsciiString m_buttonImageName;
	const Image *m_buttonImage;
};

class UpgradeCenter
{
public:
	virtual void reset();

private:
	char m_vtable[4];
	UpgradeTemplate *m_upgradeList;
	int m_nextTemplateMaskBit;
	bool buttonImagesCached;
};

void UpgradeCenter::reset()
{
	if (TheMappedImageCollection && !buttonImagesCached)
	{
		UpgradeTemplate *upgrade;
		for (upgrade = m_upgradeList; upgrade; upgrade = upgrade->friendGetNextLocal())
		{
			upgrade->cacheButtonImageLocal();
		}
		buttonImagesCached = true;
	}
}
