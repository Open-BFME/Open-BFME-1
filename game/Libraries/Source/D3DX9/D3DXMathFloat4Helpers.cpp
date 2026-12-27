// cl: /O1 /MD
// Six d3dxmath.obj inline helpers over four floats, emitted out of line in the
// Summer 2003 D3DX. Archive symbols, sections and boundaries:
// identity_evidence/d3dx9-unclaimed-comdats.md. Class names carry the address
// so they do not collide with the archive's own D3DXQUATERNION and D3DXPLANE.
struct D3DXVECTOR4
{
	float x, y, z, w;
};

// D3DXQUATERNION::D3DXQUATERNION(float, float, float, float)
struct Rva009FAEE9Quaternion
{
	Rva009FAEE9Quaternion(float fx, float fy, float fz, float fw);

	float x, y, z, w;
};

Rva009FAEE9Quaternion::Rva009FAEE9Quaternion(float fx, float fy, float fz, float fw)
{
	x = fx;
	y = fy;
	z = fz;
	w = fw;
}

// D3DXPLANE::D3DXPLANE(float, float, float, float)
struct Rva009FB2CFPlane
{
	Rva009FB2CFPlane(float fa, float fb, float fc, float fd);

	float a, b, c, d;
};

Rva009FB2CFPlane::Rva009FB2CFPlane(float fa, float fb, float fc, float fd)
{
	a = fa;
	b = fb;
	c = fc;
	d = fd;
}

// The operators build their result through the inlined four-float constructor.
struct D3DXQUATERNION
{
	D3DXQUATERNION(float fx, float fy, float fz, float fw)
	{
		x = fx;
		y = fy;
		z = fz;
		w = fw;
	}

	D3DXQUATERNION rva009FAF55Add(const D3DXQUATERNION &other) const;
	D3DXQUATERNION rva009FAF8ESubtract(const D3DXQUATERNION &other) const;

	float x, y, z, w;
};

D3DXQUATERNION D3DXQUATERNION::rva009FAF55Add(const D3DXQUATERNION &other) const
{
	return D3DXQUATERNION(x + other.x, y + other.y, z + other.z, w + other.w);
}

D3DXQUATERNION D3DXQUATERNION::rva009FAF8ESubtract(const D3DXQUATERNION &other) const
{
	return D3DXQUATERNION(x - other.x, y - other.y, z - other.z, w - other.w);
}

struct D3DXPLANE
{
	float a, b, c, d;
};

float __stdcall Rva009FBE45QuaternionDot(const D3DXQUATERNION *first,
	const D3DXQUATERNION *second)
{
	return first->x * second->x + first->y * second->y
		+ first->z * second->z + first->w * second->w;
}

float __stdcall Rva009FBF7FPlaneDot(const D3DXPLANE *plane,
	const D3DXVECTOR4 *vector)
{
	return plane->a * vector->x + plane->b * vector->y
		+ plane->c * vector->z + plane->d * vector->w;
}
