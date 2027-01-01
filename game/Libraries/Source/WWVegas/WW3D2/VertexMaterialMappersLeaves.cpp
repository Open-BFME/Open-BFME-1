// cl: /DNDEBUG /MD /EHsc /O2 /Ob2
// Reconstructed leaf methods of VertexMaterialClass (WW3D2).

class TextureMapperClass
{
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual bool Is_Time_Variant();
	virtual void v5();
	virtual void Reset();
};

class VertexMaterialClass
{
public:
	void Reset_Mappers();
	bool Are_Mappers_Time_Variant() const;

private:
	unsigned char m_pad[0x20];
	TextureMapperClass *m_mapper[8];
};

void VertexMaterialClass::Reset_Mappers()
{
	for (int i = 0; i < 8; i++)
	{
		if (m_mapper[i])
		{
			m_mapper[i]->Reset();
		}
	}
}

bool VertexMaterialClass::Are_Mappers_Time_Variant() const
{
	for (int i = 0; i < 8; i++)
	{
		if (m_mapper[i] && m_mapper[i]->Is_Time_Variant())
		{
			return true;
		}
	}
	return false;
}
