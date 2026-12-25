// cl: /O1
// Clean reconstruction of the three-field pointer-array RemoveAll operation.

// BFME releases this array through the CRT free import at 0x009F6C3A, not
// through ::operator delete.
extern "C" void __cdecl free(void *memory);

class Rva009F68C6PointerArray
{
public:
	void RemoveAll();

private:
	void *values;
	int count;
	int capacity;
};

void Rva009F68C6PointerArray::RemoveAll()
{
	if (values != 0) {
		free(values);
		values = 0;
	}
	count = 0;
	capacity = 0;
}

// 0x009F69CB: an owner with this array at +0x30 releases it with a tail jump.
// 0x009F69D3 beside it reaches the same array after deleting its lock at +0x18.
class Rva009F69CBOwner
{
public:
	void releaseArray();

private:
	unsigned char lead[0x30];
	Rva009F68C6PointerArray array;
};

void Rva009F69CBOwner::releaseArray()
{
	array.RemoveAll();
}

extern "C" void *__cdecl memset(void *memory, int value, unsigned int size);
#pragma intrinsic(memset)

// 0x009F6848: clears four dwords and returns the receiver.
class Rva009F6848Record
{
public:
	Rva009F6848Record *clear();

private:
	int fields[4];
};

Rva009F6848Record *Rva009F6848Record::clear()
{
	memset(this, 0, sizeof(*this));
	return this;
}
