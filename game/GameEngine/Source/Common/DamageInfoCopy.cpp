// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Damage.h
class DamageInfoInput
{
public:
	DamageInfoInput &operator=(const DamageInfoInput &);

private:
	char m_unreconstructed[0x48];
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Snapshot.h
class Snapshot
{
protected:
	virtual void crc();
	virtual void xfer();
	virtual void loadPostProcess();
};

// The copy at 0x001C2C60 skips the output vptr at +0x4C, then copies
// both floats and the flag as in DamageInfoOutput::operator= (0x0014FE60).
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Damage.h
class DamageInfoOutput : public Snapshot
{
public:
	float m_actualDamageDealt;
	float m_actualDamageClipped;
	bool m_noEffect;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Damage.h
class DamageInfo : public Snapshot
{
private:
	DamageInfoInput in;
	DamageInfoOutput out;
};

namespace _STL
{
struct random_access_iterator_tag
{
};

template <class InputIterator, class OutputIterator, class Distance>
OutputIterator __copy(InputIterator first, InputIterator last, OutputIterator result,
	const random_access_iterator_tag &, Distance *)
{
	for (Distance count = last - first; count > 0; --count, ++first, ++result)
		*result = *first;
	return result;
}

template DamageInfo *__copy<DamageInfo *, DamageInfo *, int>(DamageInfo *, DamageInfo *,
	DamageInfo *, const random_access_iterator_tag &, int *);
}
