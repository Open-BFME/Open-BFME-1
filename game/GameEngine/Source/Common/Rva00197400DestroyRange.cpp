// cl: /DNDEBUG /MD /EHsc
// The STLport _Destroy(first, last) range loop at retail 0x00197400, and the element
// destructor 0x00191910 it calls through ILT 0x0003D041.
//
// The element is 16 bytes with a Dict at +0x0C. Its class is unknown, so its name keeps
// the destructor's address. It is not ChinookCombatDropState::RopeInfo; see
// targets/game/reverse/identity_evidence/00197400-dict-element-destroy-range.md

class Dict
{
public:
	~Dict() { releaseData(); }

private:
	void releaseData();		// 0x000681C0

	void *m_data;
};

struct Rva00191910Element
{
	char m_unreconstructed_00[0x0C];
	Dict m_dict;
};

namespace _STL
{

template <class _Tp>
inline void _Destroy_one(_Tp *__pointer)
{
	__pointer->~_Tp();
}

template <class _ForwardIterator>
void _Destroy(_ForwardIterator __first, _ForwardIterator __last)
{
	for ( ; __first != __last; ++__first)
		_Destroy_one(&*__first);
}

template void _Destroy<Rva00191910Element *>(Rva00191910Element *, Rva00191910Element *);

}
