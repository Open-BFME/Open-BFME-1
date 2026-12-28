// ?gen008CBDF0@@YAXPAX0H0@Z
// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHs-c-
// Apt action-stream relocate/unrelocate at 0x008CBDF0, from BFME 2's
// AptActionInterpreter::_parseStream. A null constant file means unrelocate.
class BfmeNode3AF0;
class AptValue
{
public:
	virtual void AddRef();
	virtual void Release();
	__forceinline int type() const { return m_flags & 0x3f; }
	__forceinline bool isUndefined() const { return (~(m_flags >> 15) & 1) != 0; }
	__forceinline bool isString() const { return (type() == 1 || type() == 0x2a) && !isUndefined(); }
	__forceinline BfmeNode3AF0 *c_string() { return type() == 1 ? reinterpret_cast<BfmeNode3AF0 *>(this) : m_string; }
	unsigned int m_flags;
	char m_pad08[0x18];
	BfmeNode3AF0 *m_string;
};

struct PooledValue
{
	void *m_vtable;
	unsigned int m_flags;
	union
	{
		PooledValue *m_next;
		int m_int;
		float m_float;
		bool m_bool;
	};
};

class BfmeG1211
{
public:
	void bfmeStep1211C();
};

struct Rva00899560Pool
{
	int m_capacity;
	int m_count;
	PooledValue **m_items;
	__forceinline void addPooled(PooledValue *node)
	{
		int &count = m_count;
		if (count >= m_capacity)
		{
			node->m_flags &= 0xbfffffff;
		}
		else
		{
			m_items[count] = node;
			count++;
		}
	}
	__forceinline void ReleaseValues() { ((BfmeG1211 *)this)->bfmeStep1211C(); }
};

class Rva008D29A0;
extern Rva008D29A0 *g_rva008D29A0;
struct Rva008D29C0Node;
// VA 0x013387D0. The integer pool links released nodes through +8.
Rva008D29C0Node *Rva008D29C0Head;
class Rva008D2A80;
extern Rva008D2A80 *g_rva008D2A80;
extern Rva00899560Pool *g_rva01337810GcRoots;
extern void *(*Rva008C5D70Alloc)(unsigned int bytes);
extern AptValue *g_bfmeFallbackDB;
extern "C" const char __identifier("??_7Rva00899560Value@@6B@")[];
extern "C" const char __identifier("??_7Rva008A4C00Value@@6B@")[];
extern "C" const char __identifier("??_7AptInteger@@6B@")[];
extern "C" const char __identifier("??_7Rva008995E0Value@@6B@")[];

struct Rva008C3B60Node;
Rva008C3B60Node *rva008C3C00(const char *string);
void bfmeUnlink3AF0(BfmeNode3AF0 *node);

class BfmeDerivedVNF
{
public:
	BfmeDerivedVNF(int value);
	void *operator new(unsigned int size) { return Rva008C5D70Alloc(size); }
	char m_bytes[12];
};

class BfmeDerivedVN4
{
public:
	BfmeDerivedVN4(int value);
	void *operator new(unsigned int size) { return Rva008C5D70Alloc(size); }
	char m_bytes[12];
};

struct AptFloat : public PooledValue
{
	static __forceinline AptValue *Create(float value)
	{
		AptFloat *object = (AptFloat *)g_rva008D29A0;
		if (object)
		{
			g_rva008D29A0 = (Rva008D29A0 *)object->m_next;
			g_rva01337810GcRoots->addPooled(object);
			object->m_float = value;
			return (AptValue *)object;
		}
		object = new AptFloat(value);
		return (AptValue *)object;
	}
	void *operator new(unsigned int size) { return Rva008C5D70Alloc(size); }
	__forceinline AptFloat(float value)
	{
		m_vtable = (void *)__identifier("??_7Rva00899560Value@@6B@");
		m_flags = (m_flags & 0xf0008006) | 0x40008006;
		g_rva01337810GcRoots->addPooled(this);
		m_vtable = (void *)__identifier("??_7Rva008A4C00Value@@6B@");
		m_float = value;
	}
};

struct AptInteger : public PooledValue
{
	static __forceinline AptValue *Create(int value)
	{
		AptInteger *object = (AptInteger *)Rva008D29C0Head;
		if (object)
		{
			Rva008D29C0Head = (Rva008D29C0Node *)object->m_next;
			g_rva01337810GcRoots->addPooled(object);
			object->m_int = value;
			return (AptValue *)object;
		}
		object = new AptInteger(value);
		return (AptValue *)object;
	}
	void *operator new(unsigned int size) { return Rva008C5D70Alloc(size); }
	__forceinline AptInteger(int value)
	{
		m_vtable = (void *)__identifier("??_7Rva00899560Value@@6B@");
		m_flags = (m_flags & 0xf0008007) | 0x40008007;
		g_rva01337810GcRoots->addPooled(this);
		m_vtable = (void *)__identifier("??_7AptInteger@@6B@");
		m_int = value;
	}
};

struct AptBoolean : public PooledValue
{
	static __forceinline AptValue *Create(bool value)
	{
		AptBoolean *object = (AptBoolean *)g_rva008D2A80;
		if (object)
		{
			g_rva008D2A80 = (Rva008D2A80 *)object->m_next;
			g_rva01337810GcRoots->addPooled(object);
			object->m_bool = value;
			return (AptValue *)object;
		}
		object = new AptBoolean(value);
		return (AptValue *)object;
	}
	void *operator new(unsigned int size) { return Rva008C5D70Alloc(size); }
	__forceinline AptBoolean(bool value)
	{
		m_vtable = (void *)__identifier("??_7Rva00899560Value@@6B@");
		m_flags = (m_flags & 0xf0008005) | 0x40008005;
		g_rva01337810GcRoots->addPooled(this);
		m_vtable = (void *)__identifier("??_7Rva008995E0Value@@6B@");
		m_bool = value;
	}
};

struct AptConstantItem
{
	int type;
	union
	{
		const char *szString;
		int nValue;
		float fValue;
	};
};

struct AptConstantFile
{
	char pad00[0x1C];
	AptConstantItem *aConstants;		// +0x1C
};

struct ActionPushStringData { const char *szStringToBePushed; };
struct ActionItemsData { int nItems; void **apItems; };
struct ActionPushData { ActionItemsData items; };
struct ActionGetURLData { const char *szUrl; const char *szWin; };
struct ActionSetTargetData { const char *szTarget; };
struct ActionGotoLabelData { const char *szLabel; };
struct ActionDefineFunctionData
{
	const char *szName;
	int nParams;
	const char **aszParams;
	int nBodySize;
	int nMarker0;
	int nMarker1;
};
struct ActionParamInfo { int nRegister; const char *szParamName; };
struct ActionDefineFunction2Data
{
	const char *szName;
	int nParams;
	int nFlags;
	ActionParamInfo *aszParams;
	int nBodySize;
	int nMarker0;
	int nMarker1;
};
struct ActionTryData
{
	int nTrySize;
	int nCatchSize;
	int nFinallySize;
	unsigned char flags;
	const char *szCaughtVarName;
};
struct ActionWithData { int nOffset; };

#define ALIGN_STREAM(p) ((const unsigned char *)(((unsigned int)(p) + 3) & ~3))
#define RELOCATE_BY(field, base) if (field) *(int *)&(field) += (base)
#define UNRELOCATE_BY(field, base) if (field) *(int *)&(field) -= (base)
#define RELOCATE(field) RELOCATE_BY(field, pBase)
#define UNRELOCATE(field) UNRELOCATE_BY(field, pBase)

// The switch tables follow the 1,757 bytes of code.
void __cdecl gen008CBDF0(void *incomingActionStream, void *base, int constantFile, void *currentConstantIndex)
{
	int pBase = (int)base;
	AptConstantFile *aConstantFile = (AptConstantFile *)constantFile;
	int *pnCurrentConstantIndex = (int *)currentConstantIndex;
	int bUnrelocate = (constantFile == 0);
	const unsigned char *aActionStream = (const unsigned char *)incomingActionStream;
	g_rva01337810GcRoots->ReleaseValues();
	for (;;)
	{
		int eAction = *aActionStream++;
		if (eAction == 0)
			return;

		switch (eAction)
		{
		case 0xB0:
			aActionStream += 1;
			break;

		case 0xA2: case 0xAE: case 0xAF: case 0xB1: case 0xB2: case 0xB3: case 0xB5:
			aActionStream += 1;
			break;

		case 0xA3: case 0xB6:
			aActionStream += 2;
			break;

		case 0xB4: case 0xB7:
			aActionStream += 4;
			break;

		case 0xA1: case 0xA4: case 0xA5: case 0xA6: case 0xA7:
		{
			aActionStream = ALIGN_STREAM(aActionStream);
			ActionPushStringData *pData = (ActionPushStringData *)aActionStream;
			aActionStream += sizeof(ActionPushStringData);
			if (bUnrelocate)
			{
				UNRELOCATE(pData->szStringToBePushed);
			}
			else
			{
				RELOCATE(pData->szStringToBePushed);
			}
			break;
		}

		case 0x88: case 0x96:
		{
			aActionStream = ALIGN_STREAM(aActionStream);
			ActionPushData *pData = (ActionPushData *)aActionStream;
			aActionStream += sizeof(ActionPushData);
			if (!bUnrelocate)
			{
				RELOCATE(pData->items.apItems);
			}
			if (bUnrelocate)
			{
				for (int i = 0; i < pData->items.nItems; i++)
				{
					AptValue *pAtom = (AptValue *)pData->items.apItems[i];
					if (pAtom->isString())
						bfmeUnlink3AF0(pAtom->c_string());
					else
						pAtom->Release();
					pData->items.apItems[i] = (void *)*pnCurrentConstantIndex;
					(*pnCurrentConstantIndex)++;
					if ((i % 16) == 0)
						g_rva01337810GcRoots->ReleaseValues();
				}
			}
			else
			{
				for (int i = 0; i < pData->items.nItems; i++)
				{
					int nConstTableIndex = (int)pData->items.apItems[i];
					(*pnCurrentConstantIndex)++;
					int constantType = aConstantFile->aConstants[nConstTableIndex].type;
					AptValue *pAtom = 0;
					if (constantType == 1)
					{
						// String constants are stored relative to the constant file itself.
						RELOCATE_BY(aConstantFile->aConstants[nConstTableIndex].szString, constantFile);
						pAtom = (AptValue *)rva008C3C00(aConstantFile->aConstants[nConstTableIndex].szString);
						UNRELOCATE_BY(aConstantFile->aConstants[nConstTableIndex].szString, constantFile);
					}
					else if (constantType == 6)
						pAtom = AptFloat::Create(aConstantFile->aConstants[nConstTableIndex].fValue);
					else if (constantType == 7)
						pAtom = AptInteger::Create(aConstantFile->aConstants[nConstTableIndex].nValue);
					else if (constantType == 8)
						pAtom = (AptValue *)new BfmeDerivedVNF(aConstantFile->aConstants[nConstTableIndex].nValue);
					else if (constantType == 5)
						pAtom = AptBoolean::Create(aConstantFile->aConstants[nConstTableIndex].nValue != 0);
					else if (constantType == 4)
						pAtom = (AptValue *)new BfmeDerivedVN4(aConstantFile->aConstants[nConstTableIndex].nValue);
					else if (constantType == 3)
						pAtom = g_bfmeFallbackDB;
					pData->items.apItems[i] = pAtom;
					if (!pAtom->isString())
						pAtom->AddRef();
					if ((i % 16) == 0)
						g_rva01337810GcRoots->ReleaseValues();
				}
			}
			if (bUnrelocate)
			{
				UNRELOCATE(pData->items.apItems);
			}
			break;
		}

		case 0x99: case 0x9D: case 0xB8:
			aActionStream = ALIGN_STREAM(aActionStream);
			aActionStream += 4;
			break;

		case 0x83:
		{
			aActionStream = ALIGN_STREAM(aActionStream);
			ActionGetURLData *pData = (ActionGetURLData *)aActionStream;
			aActionStream += sizeof(ActionGetURLData);
			if (bUnrelocate)
			{
				UNRELOCATE(pData->szUrl);
			}
			else
			{
				RELOCATE(pData->szUrl);
			}
			if (bUnrelocate)
			{
				UNRELOCATE(pData->szWin);
			}
			else
			{
				RELOCATE(pData->szWin);
			}
			break;
		}

		case 0x81:
			aActionStream = ALIGN_STREAM(aActionStream);
			aActionStream += 4;
			break;

		case 0x9F:
			aActionStream = ALIGN_STREAM(aActionStream);
			aActionStream += 4;
			break;

		case 0x8B:
		{
			aActionStream = ALIGN_STREAM(aActionStream);
			ActionSetTargetData *pData = (ActionSetTargetData *)aActionStream;
			aActionStream += sizeof(ActionSetTargetData);
			if (bUnrelocate)
			{
				UNRELOCATE(pData->szTarget);
			}
			else
			{
				RELOCATE(pData->szTarget);
			}
			break;
		}

		case 0x8C:
		{
			aActionStream = ALIGN_STREAM(aActionStream);
			ActionGotoLabelData *pData = (ActionGotoLabelData *)aActionStream;
			aActionStream += sizeof(ActionGotoLabelData);
			if (bUnrelocate)
			{
				UNRELOCATE(pData->szLabel);
			}
			else
			{
				RELOCATE(pData->szLabel);
			}
			break;
		}

		case 0x9B:
		{
			aActionStream = ALIGN_STREAM(aActionStream);
			ActionDefineFunctionData *pData = (ActionDefineFunctionData *)aActionStream;
			aActionStream += sizeof(ActionDefineFunctionData);
			if (bUnrelocate)
			{
				UNRELOCATE(pData->szName);
			}
			else
			{
				RELOCATE(pData->szName);
			}
			if (!bUnrelocate)
			{
				RELOCATE(pData->aszParams);
			}
			for (int i = 0; i < pData->nParams; i++)
			{
				if (bUnrelocate)
				{
					UNRELOCATE(pData->aszParams[i]);
				}
				else
				{
					RELOCATE(pData->aszParams[i]);
				}
			}
			if (bUnrelocate)
			{
				UNRELOCATE(pData->aszParams);
			}
			if (bUnrelocate)
			{
				pData->nMarker0 = 0x98765432;
				pData->nMarker1 = 0x12345678;
			}
			break;
		}

		case 0x87:
			aActionStream = ALIGN_STREAM(aActionStream);
			aActionStream += 4;
			break;

		case 0x94:
		{
			aActionStream = ALIGN_STREAM(aActionStream);
			ActionWithData *pData = (ActionWithData *)aActionStream;
			aActionStream += sizeof(ActionWithData);
			if (bUnrelocate)
				pData->nOffset = pData->nOffset - (int)aActionStream;
			else
				pData->nOffset = (int)aActionStream + pData->nOffset;
			break;
		}

		case 0x8E:
		{
			aActionStream = ALIGN_STREAM(aActionStream);
			ActionDefineFunction2Data *pData = (ActionDefineFunction2Data *)aActionStream;
			aActionStream += sizeof(ActionDefineFunction2Data);
			if (bUnrelocate)
			{
				UNRELOCATE(pData->szName);
			}
			else
			{
				RELOCATE(pData->szName);
			}
			if (!bUnrelocate)
			{
				RELOCATE(pData->aszParams);
			}
			for (int i = 0; i < pData->nParams; i++)
			{
				if (bUnrelocate)
				{
					UNRELOCATE(pData->aszParams[i].szParamName);
				}
				else
				{
					RELOCATE(pData->aszParams[i].szParamName);
				}
			}
			if (bUnrelocate)
			{
				UNRELOCATE(pData->aszParams);
			}
			if (bUnrelocate)
			{
				pData->nMarker0 = 0x98765432;
				pData->nMarker1 = 0x12345678;
			}
			break;
		}

		case 0x8F:
		{
			aActionStream = ALIGN_STREAM(aActionStream);
			ActionTryData *pData = (ActionTryData *)aActionStream;
			aActionStream += sizeof(ActionTryData);
			if (pData->flags & 4)
				break;
			if (bUnrelocate)
			{
				UNRELOCATE(pData->szCaughtVarName);
			}
			else
			{
				RELOCATE(pData->szCaughtVarName);
			}
			break;
		}
		}

		g_rva01337810GcRoots->ReleaseValues();
	}
}

// Retail 0x008CC560 (5 bytes): forwards to the relocator above by tail jump. The
// movie fixups at 0x008A2130 and 0x008D32B0 call this one.
// ?rva008CC560@@YAXPAX0H0@Z
void __cdecl rva008CC560(void *incomingActionStream, void *base, int constantFile, void *currentConstantIndex)
{
	gen008CBDF0(incomingActionStream, base, constantFile, currentConstantIndex);
}
