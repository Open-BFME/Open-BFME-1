// cl: /DNDEBUG /MD /O2
// Memberwise swap of a 32-byte block: six dwords exchanged in place and two
// 4-byte proxy members swapped through already-pinned cdecl helpers.

struct Rva00356830Proxy8
{
	int m_value;
};

struct Rva00356830Proxy14
{
	int m_value;
};

struct Rva003569D0Proxy14
{
	int m_value;
};

void __cdecl swap(Rva00356830Proxy8 &left, Rva00356830Proxy8 &right);
void __cdecl swap(Rva00356830Proxy14 &left, Rva00356830Proxy14 &right);
void __cdecl swap(Rva003569D0Proxy14 &left, Rva003569D0Proxy14 &right);

class Rva00356830Blk
{
public:
	void swap(Rva00356830Blk &other);

private:
	int m_00;
	int m_04;
	Rva00356830Proxy8 m_08;
	int m_0c;
	int m_10;
	Rva00356830Proxy14 m_14;
	int m_18;
	int m_1c;
};

class Rva003569D0Blk
{
public:
	void swap(Rva003569D0Blk &other);

private:
	int m_00;
	int m_04;
	Rva00356830Proxy8 m_08;
	int m_0c;
	int m_10;
	Rva003569D0Proxy14 m_14;
	int m_18;
	int m_1c;
};

static void swapInt(int &left, int &right)
{
	int value = left;
	left = right;
	right = value;
}

// ?swap@Rva00356830Blk@@QAEXAAV1@@Z
void Rva00356830Blk::swap(Rva00356830Blk &other)
{
	swapInt(m_00, other.m_00);
	swapInt(m_04, other.m_04);
	::swap(m_08, other.m_08);
	swapInt(m_0c, other.m_0c);
	swapInt(m_10, other.m_10);
	::swap(m_14, other.m_14);
	swapInt(m_18, other.m_18);
	swapInt(m_1c, other.m_1c);
}

// ?swap@Rva003569D0Blk@@QAEXAAV1@@Z
void Rva003569D0Blk::swap(Rva003569D0Blk &other)
{
	swapInt(m_00, other.m_00);
	swapInt(m_04, other.m_04);
	::swap(m_08, other.m_08);
	swapInt(m_0c, other.m_0c);
	swapInt(m_10, other.m_10);
	::swap(m_14, other.m_14);
	swapInt(m_18, other.m_18);
	swapInt(m_1c, other.m_1c);
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?swap@@YAXAAURva00356830Proxy14@@0@Z=??$swap@V?$_STLP_alloc_proxy@PAU?$_List_node@UGen_t_00351ed0_p12cd@@@_STL@@U12@V?$allocator@U?$_List_node@UGen_t_00351ed0_p12cd@@@_STL@@@2@@_STL@@@_STL@@YAXAAV?$_STLP_alloc_proxy@PAU?$_List_node@UGen_t_00351ed0_p12cd@@@_STL@@U12@V?$allocator@U?$_List_node@UGen_t_00351ed0_p12cd@@@_STL@@@2@@0@0@Z")
#pragma comment(linker, "/alternatename:?swap@@YAXAAURva00356830Proxy8@@0@Z=??$swap@V?$_STLP_alloc_proxy@PAU?$_List_node@UGen_t_00351ea0_p12cd@@@_STL@@U12@V?$allocator@U?$_List_node@UGen_t_00351ea0_p12cd@@@_STL@@@2@@_STL@@@_STL@@YAXAAV?$_STLP_alloc_proxy@PAU?$_List_node@UGen_t_00351ea0_p12cd@@@_STL@@U12@V?$allocator@U?$_List_node@UGen_t_00351ea0_p12cd@@@_STL@@@2@@0@0@Z")
#pragma comment(linker, "/alternatename:?swap@@YAXAAURva003569D0Proxy14@@0@Z=??$swap@V?$_STLP_alloc_proxy@PAU?$_List_node@UGen_t_00351f00_p12cd@@@_STL@@U12@V?$allocator@U?$_List_node@UGen_t_00351f00_p12cd@@@_STL@@@2@@_STL@@@_STL@@YAXAAV?$_STLP_alloc_proxy@PAU?$_List_node@UGen_t_00351f00_p12cd@@@_STL@@U12@V?$allocator@U?$_List_node@UGen_t_00351f00_p12cd@@@_STL@@@2@@0@0@Z")
