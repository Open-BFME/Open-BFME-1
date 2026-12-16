// cl: /O2

class BfmeMapEZC
{
public:
	int *find(void *key);
	// Nothing defines this name; its pin is the five-byte ILT ?j_00037d6c@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?find@BfmeMapEZC@@QAEPAHPAX@Z=?j_00037d6c@@YAXXZ")
	int *insert(void *key);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0000b271@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?insert@BfmeMapEZC@@QAEPAHPAX@Z=?j_0000b271@@YAXXZ")
	int *fetch(void *key);
	// Nothing defines this name; its pin is the five-byte ILT ?j_00043c43@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?fetch@BfmeMapEZC@@QAEPAHPAX@Z=?j_00043c43@@YAXXZ")
	void drop1(void *key);
	// Nothing defines this name; its pin is the five-byte ILT ?j_00009aa2@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?drop1@BfmeMapEZC@@QAEXPAX@Z=?j_00009aa2@@YAXXZ")
	void drop2(void *key);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001f979@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?drop2@BfmeMapEZC@@QAEXPAX@Z=?j_0001f979@@YAXXZ")
	void erase(void **pair);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001a5be@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?erase@BfmeMapEZC@@QAEXPAPAX@Z=?j_0001a5be@@YAXXZ")

private:
	unsigned char m_bytes[0x14];
};

class BfmeThingEZC
{
public:
	void setMaps(void *key, void *val1, void *val2);
	void eraseMaps(void *key);

private:
	unsigned char m_head[0x1D8];
	BfmeMapEZC m_map0;
	BfmeMapEZC m_map1;
	BfmeMapEZC m_map2;
};

void BfmeThingEZC::setMaps(void *key, void *val1, void *val2)
{
	BfmeMapEZC *map1 = &m_map1;
	int *node = map1->find(key);
	if (!node)
	{
		node = map1->insert(key);
		*node = 0;
	}
	*m_map2.fetch(key) = (int)val2;
	*m_map0.insert(key) = (int)val1;
}

void BfmeThingEZC::eraseMaps(void *key)
{
	BfmeMapEZC *map0 = &m_map0;
	int *node = map0->find(key);
	if (node)
	{
		m_map1.drop1(key);
		m_map2.drop2(key);
		void *pair[2];
		pair[0] = node;
		pair[1] = map0;
		map0->erase(pair);
	}
}
