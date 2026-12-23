// cl: /DNDEBUG /MD /EHsc
//
// RVA 0x006E1BE0, slot 16 of vtable 0x0111E250 (constructor 0x006E2310): the
// signed distance of a point from the plane at +0x84 of the shared object, or
// 999999.0f while there is none. No caller or literal names the method, so it
// stays address-derived.

struct Rva006E1BE0Vec4
{
	float x;
	float y;
	float z;
	float w;
};

// The global dword is defined in W3DDevice/GameClient/Gen_00710fb0_Global.cpp.
extern int g_get_00710fb0;

class Rva006E1BE0
{
public:
	virtual float method(float x, float y, float z) const;
};

float Rva006E1BE0::method(float x, float y, float z) const
{
	char *object = reinterpret_cast<char *>(g_get_00710fb0);
	float result = 999999.0f;
	if (object)
	{
		Rva006E1BE0Vec4 row = *(Rva006E1BE0Vec4 *)(object + 0x84);
		float &sum = result;
		sum = row.z * z;
		sum += row.y * y;
		sum += row.x * x;
		sum += row.w;
	}
	return result;
}
