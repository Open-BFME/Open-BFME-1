// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD
// Apt display list: look a node up by its key and unlink what was found
// (retail 0x008BD760, 71 bytes). bfmeQuery1279 has its row in
// BfmeSubmitter1283CreateCharacter.cpp; its body is visible here as well,
// because retail knows that it does not keep the address of the parameter.

extern "C" int memcmp(const void *, const void *, unsigned int);
#pragma intrinsic(memcmp)
struct BfmeQueryData1279
{
	unsigned short m_refCount;
	unsigned short m_length;
	unsigned int m_capacity;
	char m_text[1];
};

struct BfmeQueryNode1279
{
	void *m_vtable;
	unsigned int m_flags;
	int m_key;
	BfmeQueryData1279 *m_name;
	char m_padding10[0x54 - 0x10];
	BfmeQueryNode1279 *m_prev;
	BfmeQueryNode1279 *m_next;
};

// The link pair clears itself through its own method; retail stores two
// immediate zeros here instead of sharing one register for all of them.
struct BfmeQueryLinks1279
{
	void clear() { m_next = m_prev = 0; }

	BfmeQueryNode1279 *m_prev;
	BfmeQueryNode1279 *m_next;
};

class BfmeQuery1279
{
public:
	__declspec(noinline) void bfmeQuery1279(void *key, int name, void **previous, void **found);
	void unlinkAfterQuery(BfmeQueryNode1279 *node);

private:
	BfmeQueryNode1279 *m_root;
};

inline __declspec(noinline) void BfmeQuery1279::bfmeQuery1279(void *key, int name, void **previousResult, void **nodeResult)
{
	BfmeQuery1279 *self = this;
	BfmeQueryNode1279 *node = self->m_root->m_next;
	BfmeQueryNode1279 *namePrevious = self->m_root;

	if (name != 0 && node != 0) {
		do {
			if (((unsigned char)(~(node->m_flags >> 15)) & 1) != 0) {
				BfmeQueryData1279 *wanted = *(BfmeQueryData1279 **)name;
				unsigned int wantedLength = *(const unsigned short *)((const char *)wanted + 2);
				unsigned int nodeLength = *(const unsigned short *)((const char *)node->m_name + 2);
				if (wantedLength == nodeLength &&
					(wanted == node->m_name || memcmp(wanted->m_text, node->m_name->m_text, wantedLength) == 0)) {
					*nodeResult = node;
					*previousResult = namePrevious;
					return;
				}
			}
			namePrevious = node;
			node = node->m_next;
		} while (node != 0);
	}

	node = self->m_root->m_next;
	BfmeQueryNode1279 *keyPrevious = self->m_root;
	while (node != 0 && node->m_key < (int)key) {
		keyPrevious = node;
		node = node->m_next;
	}
	if (node != 0 && node->m_key == (int)key)
		*nodeResult = node;
	else
		*nodeResult = 0;
	*previousResult = keyPrevious;
}

static __forceinline void unlinkFoundNode(BfmeQueryNode1279 *node)
{
	BfmeQueryNode1279 *previous = node->m_prev;
	if (previous != 0)
		previous->m_next = node->m_next;
	BfmeQueryNode1279 *next = node->m_next;
	if (next != 0)
		next->m_prev = node->m_prev;
	((BfmeQueryLinks1279 *)&node->m_prev)->clear();
}

void BfmeQuery1279::unlinkAfterQuery(BfmeQueryNode1279 *node)
{
	void *previous;
	bfmeQuery1279(node, 0, &previous, (void **)&node);
	unlinkFoundNode(node);
}
