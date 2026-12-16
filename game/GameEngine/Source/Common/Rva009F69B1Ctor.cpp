// cl: /O2 /Ob0

class Rva009F69B1Subobject
{
public:
	Rva009F69B1Subobject();
// Nothing defines this name; its pin is the five-byte ILT ?j_0002c8e0@@YAXXZ, a
// matched gen-thunk that pin_consistency routes to the subobject constructor the
// retail constructor at 0x009F69B1 calls, so bind it there.
#pragma comment(linker, "/alternatename:??0Rva009F69B1Subobject@@QAE@XZ=?j_0002c8e0@@YAXXZ")

private:
	unsigned char storage[0x18];
};

class Rva009F69B1
{
public:
	Rva009F69B1();

private:
	unsigned char reserved[0x18];
	Rva009F69B1Subobject subobject;
	int first;
	int count;
	int capacity;
};

Rva009F69B1::Rva009F69B1()
{
	first = 0;
	count = 0;
	capacity = 0;
}
