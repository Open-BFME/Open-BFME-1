// cl: /EHsc
#include "Rva00899F00Base.h"

class Q4Base00D35D68
{
public:
	void notify(int a, int b);
};

// Restore the common value table at VA 01135D68.
__forceinline Rva00899560Value::~Rva00899560Value() {}

Gen_uwm_00899380::~Gen_uwm_00899380()
{
	((Q4Base00D35D68 *)this)->notify(0, 0);
	m_flag = 0;
}
