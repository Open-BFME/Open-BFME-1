#ifndef RVA00899560_POOL_H
#define RVA00899560_POOL_H

class Rva008A9B00;
class Rva00899560Value;

// The release registry at VA 01337810. Callers test the count at
// offset four before asking the registry to drain pending values.
struct Rva00899560Pool
{
	int m_capacity;
	int m_count;
	void **m_items;

	void rva008A30C0();
	void addPooled(Rva00899560Value *value);
	void addOrClear(Rva008A9B00 *obj);
	bool drainPass();
};

extern Rva00899560Pool *g_rva01337810GcRoots;

#endif
