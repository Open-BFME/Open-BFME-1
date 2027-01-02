// cl: /DNDEBUG /MD /EHs-c-
// Overflow-block release loop recovered from the retail image. Its identity is
// address-derived. The wide comparison that the file is named after is
// StringComparer's, in Libraries/Source/string/StringBase.cpp.

#include <stdlib.h>

struct Rva0005C660Block
{
	Rva0005C660Block *m_next;
};

class Rva0005C660BlockList
{
public:
	void releaseAll(void);

private:
	Rva0005C660Block *m_head;
};

// ?releaseAll@Rva0005C660BlockList@@QAEXXZ
void Rva0005C660BlockList::releaseAll(void)
{
	while (m_head != 0) {
		Rva0005C660Block *block = m_head;
		m_head = block->m_next;
		free(block);
	}
}
