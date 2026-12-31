// Open-BFME5 conversions.

class TextureBaseClass;
// retail ILT 0x00905AC0 is the matched BoxSetTexture row
void BoxSetTexture(unsigned stage, TextureBaseClass *&texture);
#define bfmeSetTextureVDA(n, tex) BoxSetTexture((n), *(TextureBaseClass **)(tex))

// upstream layout: game/Libraries/Source/WWVegas/WW3D2/dx8wrapper.h
class DX8Wrapper
{
public:
	static void Draw_Triangles(unsigned short, unsigned short, unsigned short, unsigned short);
};

class BfmeThingVDA
{
public:
	void bfmeDrawVDA(char skip);
	char m_bfmePad[0x34];
	void *m_bfmeTex;
	char m_bfmePad2[0xbc];
	unsigned short m_bfmef4;
	char m_bfmePad3[2];
	unsigned short m_bfmef8;
	char m_bfmePad4[2];
	unsigned short m_bfmefc;
	char m_bfmePad5[2];
	unsigned short m_bfme100;
	char m_bfmePad6[2];
	char m_bfmeEnabled;
};

void BfmeThingVDA::bfmeDrawVDA(char skip)
{
	if (!m_bfmeEnabled)
		return;
	if (!skip)
		bfmeSetTextureVDA(0, &m_bfmeTex);
	DX8Wrapper::Draw_Triangles(m_bfmef4, m_bfme100, m_bfmefc, m_bfmef8);
}
