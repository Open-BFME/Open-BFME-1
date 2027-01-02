// cl: /Od
// stlport
#include <string>

namespace _STL
{
	template <> unsigned int basic_string<char>::find_last_of(const char *, unsigned int, unsigned int) const;
}

int stringLength(const char *s);

class BfmeThingPB
{
public:
	void bfmeGoPB(void *one, void *two);
};

void BfmeThingPB::bfmeGoPB(void *one, void *two)
{
	((const _STL::string *)this)->find_last_of(
		(const char *)one, (unsigned int)two, stringLength((const char *)one));
}
