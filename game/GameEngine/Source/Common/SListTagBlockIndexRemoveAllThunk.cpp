// cl: /DNDEBUG /MD /EHsc
// ??1Node@?$SList@VTagBlockIndex@@@@QAE@XZ is pinned at 0x009ED2F0 (symbols.csv), which game/GameEngine/Source/Common/MemberOffsetTailThunks.cpp already defines as the matched 8-byte body ?invoke@Rva009ED2F0@@QAEXXZ (retail 0x009ED2F0, 8 B); nothing defines this spelling of the name. Bind the call to the body the pin names.
#pragma comment(linker, "/alternatename:??1Node@?$SList@VTagBlockIndex@@@@QAE@XZ=?invoke@Rva009ED2F0@@QAEXXZ")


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
