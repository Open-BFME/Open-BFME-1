// cl: /O2 /Ob2 /G6 /Igame/GameEngine/Include/Precompiled /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib
// Open-BFME5: clean C++ conversion of the geometry-record pointer update.

// upstream layout: Common/System/geometry.h
// Only the recompute call is declared: that header's inline setters differ from
// retail's 0x000FD030 and 0x000FD070, and this object would keep a copy of them.
class GeometryInfo
{
	friend class BfmeSubCNG;

private:
	void calcBoundingStuff();								///< 0x0087EE60
};

struct Rva0087F270Record
{
	int m_type;
	void *m_primary;
	void *m_secondary;
	unsigned char m_unused00c[0x14];
	unsigned char m_active;
	unsigned char m_unused021[3];
};

class BfmeSubCNG
{
public:
	void bfmeOneCNG(void *value);

private:
	unsigned char m_unused000[0x2c];
	Rva0087F270Record *m_begin;
	Rva0087F270Record *m_end;
};

void BfmeSubCNG::bfmeOneCNG(void *value)
{
	for (Rva0087F270Record *record = m_begin; record != m_end; ++record)
	{
		if (record->m_active)
		{
			if (record->m_type != 0)
			{
				if (record->m_type > 0 && record->m_type <= 2)
					record->m_primary =
						*reinterpret_cast<void * volatile *>(&value);
			}
			else
			{
				record->m_secondary =
					*reinterpret_cast<void * volatile *>(&value);
			}
		}
	}

	GeometryInfo *geometry = reinterpret_cast<GeometryInfo *>(this);
	geometry->calcBoundingStuff();
}
