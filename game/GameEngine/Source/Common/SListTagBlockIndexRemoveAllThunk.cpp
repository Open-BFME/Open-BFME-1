// cl: /DNDEBUG /MD /EHsc
// The node destructor is defined in MemberOffsetTailThunks.cpp under this exact
// name (retail 0x009ED2F0: `add ecx,8 / jmp releaseBuffer`), so Remove_All binds
// to it directly.


// Open-BFME5: SList<TagBlockIndex>::Remove_All retail bucket cleanup.

class TagBlockIndex;

template <class T>
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib/SLIST.H
class SList
{
private:
	// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib/LISTNODE.H
	struct Node
	{
		Node *next;
		~Node();
	};

public:
	virtual void Remove_All();

private:
	Node *m_buckets[45007];
};

// ?Remove_All@?$SList@VTagBlockIndex@@@@UAEXXZ
template <>
void SList<TagBlockIndex>::Remove_All()
{
	for (int i = 0; i < 45007; ++i)
	{
		Node *node = m_buckets[i];
		while (node)
		{
			Node *next = node->next;
			delete node;
			node = next;
		}
		m_buckets[i] = 0;
	}
}
