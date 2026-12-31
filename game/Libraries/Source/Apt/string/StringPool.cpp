// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc

//
// Retail 0x008BF100, 18,655 bytes: sets up Apt's constant string pool. It puts the
// shared empty string into every empty slot of the 178-entry table, assigns the
// constant names in order and allocates the pool's hash buckets. EA's file list
// places it in Libraries/Source/Apt/string/StringPool.cpp; the function's own name
// is not known, so it keeps an address name. The caller 0x00894800 passes the
// configured bucket count.
//
// The statements follow the BFME 2 body (open-bfme-2, EA/Apt/StringPoolInitialize.cpp).
// Here the string operations are inline. How many inline helpers the 178 entries
// expand to matters: past a certain number of variables the compiler stops sharing
// the entries' stack slots and moves fewer stores, as retail shows.

extern "C" void *__cdecl memset(void *destination, int value, unsigned int count);
#pragma intrinsic(memset)

struct BfmeStringPool3AF0
{
	void *(__cdecl *allocate)(unsigned int bytes);
	void (__cdecl *free)(void *storage);
};
extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;
class BfmeNode3AF0;

// Constructs a string from text (0x0089E680).
class BfmeStrVKI
{
public:
	void bfmeSetVKI(const char *text);
};

class EAStringC
{
public:
	class StringDataC
	{
	public:
		unsigned short m_uRefCount;
		unsigned short m_uSize;
		unsigned short m_uMaxSize;
		unsigned short m_uHash;
	};

	EAStringC(const char *text) { ((BfmeStrVKI *)this)->bfmeSetVKI(text); }
	__forceinline ~EAStringC() { Release(); }
	__forceinline EAStringC &operator=(const EAStringC &other) { return Assign(other); }

	__forceinline bool IsNull() const { return m_pData == 0; }
	__forceinline void SetEmpty()
	{
		extern StringDataC g_rva012D5298Empty;
		m_pData = &g_rva012D5298Empty;
		++m_pData->m_uRefCount;
	}

private:
	static __forceinline void AddRefData(StringDataC *source)
	{
		StringDataC *data = source;
		++data->m_uRefCount;
	}
	static __forceinline void ReleaseData(StringDataC *data)
	{
		if (--data->m_uRefCount == 0)
			g_rva01337A30AllocPair->free(data);
	}
	__forceinline void Release() { ReleaseData(m_pData); }
	__forceinline StringDataC *GetData() const { return m_pData; }
	__forceinline void SetData(StringDataC *source)
	{
		StringDataC *data = source;
		m_pData = data;
	}
	__forceinline EAStringC &Assign(const EAStringC &other)
	{
		AddRefData(other.GetData());
		Release();
		SetData(other.GetData());
		return *this;
	}

	StringDataC *m_pData;
};

enum { POOL_STRING_COUNT = 178 };

extern "C" EAStringC bfmeObjDAE[POOL_STRING_COUNT];
extern void *(__cdecl *Rva008C5D70Alloc)(unsigned int bytes);
// The string table this function allocates: buckets at 0x01338470, count at 0x01338474,
// both zero-filled at load.
BfmeNode3AF0 **g_bfmeHashArr3AF0 = 0;
int g_bfmeHashCount3AF0 = 0;

void Rva008BF100Initialize(int bucketCount)
{
	for (int i = 0; i < POOL_STRING_COUNT; ++i)
	{
		if (bfmeObjDAE[i].IsNull())
			bfmeObjDAE[i].SetEmpty();
	}

	{ EAStringC text("__proto__"); bfmeObjDAE[0] = text; }
	{ EAStringC text("_alpha"); bfmeObjDAE[1] = text; }
	{ EAStringC text("_currentframe"); bfmeObjDAE[2] = text; }
	{ EAStringC text("_down"); bfmeObjDAE[3] = text; }
	{ EAStringC text("_droptarget"); bfmeObjDAE[4] = text; }
	{ EAStringC text("_focusrect"); bfmeObjDAE[5] = text; }
	{ EAStringC text("_framesloaded"); bfmeObjDAE[6] = text; }
	{ EAStringC text("_global"); bfmeObjDAE[7] = text; }
	{ EAStringC text("_height"); bfmeObjDAE[8] = text; }
	{ EAStringC text("_highquality"); bfmeObjDAE[9] = text; }
	{ EAStringC text("_left"); bfmeObjDAE[10] = text; }
	{ EAStringC text("_name"); bfmeObjDAE[11] = text; }
	{ EAStringC text("_quality"); bfmeObjDAE[12] = text; }
	{ EAStringC text("_right"); bfmeObjDAE[13] = text; }
	{ EAStringC text("_rotation"); bfmeObjDAE[14] = text; }
	{ EAStringC text("_soundbuftime"); bfmeObjDAE[15] = text; }
	{ EAStringC text("_target"); bfmeObjDAE[16] = text; }
	{ EAStringC text("_totalframes"); bfmeObjDAE[17] = text; }
	{ EAStringC text("_type"); bfmeObjDAE[18] = text; }
	{ EAStringC text("_up"); bfmeObjDAE[19] = text; }
	{ EAStringC text("_url"); bfmeObjDAE[20] = text; }
	{ EAStringC text("_visible"); bfmeObjDAE[21] = text; }
	{ EAStringC text("_width"); bfmeObjDAE[22] = text; }
	{ EAStringC text("_x"); bfmeObjDAE[23] = text; }
	{ EAStringC text("_xmouse"); bfmeObjDAE[24] = text; }
	{ EAStringC text("_xscale"); bfmeObjDAE[25] = text; }
	{ EAStringC text("_y"); bfmeObjDAE[26] = text; }
	{ EAStringC text("_ymouse"); bfmeObjDAE[27] = text; }
	{ EAStringC text("_yscale"); bfmeObjDAE[28] = text; }
	{ EAStringC text("aa"); bfmeObjDAE[29] = text; }
	{ EAStringC text("ab"); bfmeObjDAE[30] = text; }
	{ EAStringC text("abs"); bfmeObjDAE[31] = text; }
	{ EAStringC text("acos"); bfmeObjDAE[32] = text; }
	{ EAStringC text("Array"); bfmeObjDAE[33] = text; }
	{ EAStringC text("asin"); bfmeObjDAE[34] = text; }
	{ EAStringC text("atan"); bfmeObjDAE[35] = text; }
	{ EAStringC text("atan2"); bfmeObjDAE[36] = text; }
	{ EAStringC text("ba"); bfmeObjDAE[37] = text; }
	{ EAStringC text("bb"); bfmeObjDAE[38] = text; }
	{ EAStringC text("boolean"); bfmeObjDAE[39] = text; }
	{ EAStringC text("ceil"); bfmeObjDAE[40] = text; }
	{ EAStringC text("center"); bfmeObjDAE[41] = text; }
	{ EAStringC text("charAt"); bfmeObjDAE[42] = text; }
	{ EAStringC text("charCodeAt"); bfmeObjDAE[43] = text; }
	{ EAStringC text("Color"); bfmeObjDAE[44] = text; }
	{ EAStringC text("concat"); bfmeObjDAE[45] = text; }
	{ EAStringC text("contentType"); bfmeObjDAE[46] = text; }
	{ EAStringC text("controller"); bfmeObjDAE[47] = text; }
	{ EAStringC text("cos"); bfmeObjDAE[48] = text; }
	{ EAStringC text("Date"); bfmeObjDAE[49] = text; }
	{ EAStringC text("Error"); bfmeObjDAE[50] = text; }
	{ EAStringC text("exp"); bfmeObjDAE[51] = text; }
	{ EAStringC text("false"); bfmeObjDAE[52] = text; }
	{ EAStringC text("floor"); bfmeObjDAE[53] = text; }
	{ EAStringC text("fromCharCode"); bfmeObjDAE[54] = text; }
	{ EAStringC text("function"); bfmeObjDAE[55] = text; }
	{ EAStringC text("fXAxisValue"); bfmeObjDAE[56] = text; }
	{ EAStringC text("fYAxisValue"); bfmeObjDAE[57] = text; }
	{ EAStringC text("ga"); bfmeObjDAE[58] = text; }
	{ EAStringC text("gb"); bfmeObjDAE[59] = text; }
	{ EAStringC text("getBytesLoaded"); bfmeObjDAE[60] = text; }
	{ EAStringC text("getBytesTotal"); bfmeObjDAE[61] = text; }
	{ EAStringC text("getDate"); bfmeObjDAE[62] = text; }
	{ EAStringC text("getDay"); bfmeObjDAE[63] = text; }
	{ EAStringC text("getFullYear"); bfmeObjDAE[64] = text; }
	{ EAStringC text("getHours"); bfmeObjDAE[65] = text; }
	{ EAStringC text("getMilliseconds"); bfmeObjDAE[66] = text; }
	{ EAStringC text("getMinutes"); bfmeObjDAE[67] = text; }
	{ EAStringC text("getMonth"); bfmeObjDAE[68] = text; }
	{ EAStringC text("getRGB"); bfmeObjDAE[69] = text; }
	{ EAStringC text("getSeconds"); bfmeObjDAE[70] = text; }
	{ EAStringC text("getTime"); bfmeObjDAE[71] = text; }
	{ EAStringC text("getTimezoneOffset"); bfmeObjDAE[72] = text; }
	{ EAStringC text("getTransform"); bfmeObjDAE[73] = text; }
	{ EAStringC text("getUTCDate"); bfmeObjDAE[74] = text; }
	{ EAStringC text("getUTCDay"); bfmeObjDAE[75] = text; }
	{ EAStringC text("getUTCFullYear"); bfmeObjDAE[76] = text; }
	{ EAStringC text("getUTCHours"); bfmeObjDAE[77] = text; }
	{ EAStringC text("getUTCMilliseconds"); bfmeObjDAE[78] = text; }
	{ EAStringC text("getUTCMinutes"); bfmeObjDAE[79] = text; }
	{ EAStringC text("getUTCMonth"); bfmeObjDAE[80] = text; }
	{ EAStringC text("getUTCSeconds"); bfmeObjDAE[81] = text; }
	{ EAStringC text("getYear"); bfmeObjDAE[82] = text; }
	{ EAStringC text("indexOf"); bfmeObjDAE[83] = text; }
	{ EAStringC text("join"); bfmeObjDAE[84] = text; }
	{ EAStringC text("lastIndexOf"); bfmeObjDAE[85] = text; }
	{ EAStringC text("left"); bfmeObjDAE[86] = text; }
	{ EAStringC text("length"); bfmeObjDAE[87] = text; }
	{ EAStringC text("load"); bfmeObjDAE[88] = text; }
	{ EAStringC text("loaded"); bfmeObjDAE[89] = text; }
	{ EAStringC text("LoadVars"); bfmeObjDAE[90] = text; }
	{ EAStringC text("log"); bfmeObjDAE[91] = text; }
	{ EAStringC text("max"); bfmeObjDAE[92] = text; }
	{ EAStringC text("min"); bfmeObjDAE[93] = text; }
	{ EAStringC text("movieclip"); bfmeObjDAE[94] = text; }
	{ EAStringC text("NodeName"); bfmeObjDAE[95] = text; }
	{ EAStringC text("NodeValue"); bfmeObjDAE[96] = text; }
	{ EAStringC text("none"); bfmeObjDAE[97] = text; }
	{ EAStringC text("null"); bfmeObjDAE[98] = text; }
	{ EAStringC text("number"); bfmeObjDAE[99] = text; }
	{ EAStringC text("object"); bfmeObjDAE[100] = text; }
	{ EAStringC text("onData"); bfmeObjDAE[101] = text; }
	{ EAStringC text("onDragOut"); bfmeObjDAE[102] = text; }
	{ EAStringC text("onDragOver"); bfmeObjDAE[103] = text; }
	{ EAStringC text("onEnterFrame"); bfmeObjDAE[104] = text; }
	{ EAStringC text("onKeyDown"); bfmeObjDAE[105] = text; }
	{ EAStringC text("onKeyUp"); bfmeObjDAE[106] = text; }
	{ EAStringC text("onLoad"); bfmeObjDAE[107] = text; }
	{ EAStringC text("onMouseDown"); bfmeObjDAE[108] = text; }
	{ EAStringC text("onMouseMove"); bfmeObjDAE[109] = text; }
	{ EAStringC text("onMouseUp"); bfmeObjDAE[110] = text; }
	{ EAStringC text("onMouseWheel"); bfmeObjDAE[111] = text; }
	{ EAStringC text("onPress"); bfmeObjDAE[112] = text; }
	{ EAStringC text("onRelease"); bfmeObjDAE[113] = text; }
	{ EAStringC text("onReleaseOutside"); bfmeObjDAE[114] = text; }
	{ EAStringC text("onRollOut"); bfmeObjDAE[115] = text; }
	{ EAStringC text("onRollOver"); bfmeObjDAE[116] = text; }
	{ EAStringC text("onUnload"); bfmeObjDAE[117] = text; }
	{ EAStringC text("pop"); bfmeObjDAE[118] = text; }
	{ EAStringC text("pow"); bfmeObjDAE[119] = text; }
	{ EAStringC text("prototype"); bfmeObjDAE[120] = text; }
	{ EAStringC text("push"); bfmeObjDAE[121] = text; }
	{ EAStringC text("ra"); bfmeObjDAE[122] = text; }
	{ EAStringC text("random"); bfmeObjDAE[123] = text; }
	{ EAStringC text("rb"); bfmeObjDAE[124] = text; }
	{ EAStringC text("reverse"); bfmeObjDAE[125] = text; }
	{ EAStringC text("right"); bfmeObjDAE[126] = text; }
	{ EAStringC text("round"); bfmeObjDAE[127] = text; }
	{ EAStringC text("send"); bfmeObjDAE[128] = text; }
	{ EAStringC text("sendAndLoad"); bfmeObjDAE[129] = text; }
	{ EAStringC text("setDate"); bfmeObjDAE[130] = text; }
	{ EAStringC text("setFullYear"); bfmeObjDAE[131] = text; }
	{ EAStringC text("setHours"); bfmeObjDAE[132] = text; }
	{ EAStringC text("setMilliseconds"); bfmeObjDAE[133] = text; }
	{ EAStringC text("setMinutes"); bfmeObjDAE[134] = text; }
	{ EAStringC text("setMonth"); bfmeObjDAE[135] = text; }
	{ EAStringC text("setRGB"); bfmeObjDAE[136] = text; }
	{ EAStringC text("setSeconds"); bfmeObjDAE[137] = text; }
	{ EAStringC text("setTime"); bfmeObjDAE[138] = text; }
	{ EAStringC text("setTransform"); bfmeObjDAE[139] = text; }
	{ EAStringC text("setUTCDate"); bfmeObjDAE[140] = text; }
	{ EAStringC text("setUTCFullYear"); bfmeObjDAE[141] = text; }
	{ EAStringC text("setUTCHours"); bfmeObjDAE[142] = text; }
	{ EAStringC text("setUTCMilliseconds"); bfmeObjDAE[143] = text; }
	{ EAStringC text("setUTCMinutes"); bfmeObjDAE[144] = text; }
	{ EAStringC text("setUTCMonth"); bfmeObjDAE[145] = text; }
	{ EAStringC text("setUTCSeconds"); bfmeObjDAE[146] = text; }
	{ EAStringC text("setYear"); bfmeObjDAE[147] = text; }
	{ EAStringC text("shift"); bfmeObjDAE[148] = text; }
	{ EAStringC text("sin"); bfmeObjDAE[149] = text; }
	{ EAStringC text("slice"); bfmeObjDAE[150] = text; }
	{ EAStringC text("sort"); bfmeObjDAE[151] = text; }
	{ EAStringC text("sortOn"); bfmeObjDAE[152] = text; }
	{ EAStringC text("Sound"); bfmeObjDAE[153] = text; }
	{ EAStringC text("splice"); bfmeObjDAE[154] = text; }
	{ EAStringC text("split"); bfmeObjDAE[155] = text; }
	{ EAStringC text("sqrt"); bfmeObjDAE[156] = text; }
	{ EAStringC text("string"); bfmeObjDAE[157] = text; }
	{ EAStringC text("substr"); bfmeObjDAE[158] = text; }
	{ EAStringC text("substring"); bfmeObjDAE[159] = text; }
	{ EAStringC text("super"); bfmeObjDAE[160] = text; }
	{ EAStringC text("tan"); bfmeObjDAE[161] = text; }
	{ EAStringC text("target"); bfmeObjDAE[162] = text; }
	{ EAStringC text("TextFormat"); bfmeObjDAE[163] = text; }
	{ EAStringC text("this"); bfmeObjDAE[164] = text; }
	{ EAStringC text("toLowerCase"); bfmeObjDAE[165] = text; }
	{ EAStringC text("toString"); bfmeObjDAE[166] = text; }
	{ EAStringC text("toUpperCase"); bfmeObjDAE[167] = text; }
	{ EAStringC text("true"); bfmeObjDAE[168] = text; }
	{ EAStringC text("undefined"); bfmeObjDAE[169] = text; }
	{ EAStringC text("undefKey"); bfmeObjDAE[170] = text; }
	{ EAStringC text("unshift"); bfmeObjDAE[171] = text; }
	{ EAStringC text("UTC"); bfmeObjDAE[172] = text; }
	{ EAStringC text("xMax"); bfmeObjDAE[173] = text; }
	{ EAStringC text("xMin"); bfmeObjDAE[174] = text; }
	{ EAStringC text("XML"); bfmeObjDAE[175] = text; }
	{ EAStringC text("yMax"); bfmeObjDAE[176] = text; }
	{ EAStringC text("yMin"); bfmeObjDAE[177] = text; }

	g_bfmeHashArr3AF0 = (BfmeNode3AF0 **)Rva008C5D70Alloc(bucketCount * sizeof(BfmeNode3AF0 *));
	memset(g_bfmeHashArr3AF0, 0, bucketCount * sizeof(BfmeNode3AF0 *));
	g_bfmeHashCount3AF0 = bucketCount;
}
