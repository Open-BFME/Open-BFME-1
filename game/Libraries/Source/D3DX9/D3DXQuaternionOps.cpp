// cl: /O1 /MD
// Reconstructed D3DXQUATERNION inline operator bodies (d3dx9-summer2003).

struct D3DXQUATERNION {
    float x, y, z, w;

    D3DXQUATERNION() {}
    D3DXQUATERNION(float fx, float fy, float fz, float fw)
        : x(fx), y(fy), z(fz), w(fw) {}

    D3DXQUATERNION& operator+=(const D3DXQUATERNION& q);
    D3DXQUATERNION operator+(const D3DXQUATERNION& q) const;
    D3DXQUATERNION operator-(const D3DXQUATERNION& q) const;
    D3DXQUATERNION operator*(float f) const;
};

D3DXQUATERNION& D3DXQUATERNION::operator+=(const D3DXQUATERNION& q)
{
    x += q.x;
    y += q.y;
    z += q.z;
    w += q.w;
    return *this;
}

D3DXQUATERNION D3DXQUATERNION::operator+(const D3DXQUATERNION& q) const
{
    return D3DXQUATERNION(x + q.x, y + q.y, z + q.z, w + q.w);
}

D3DXQUATERNION D3DXQUATERNION::operator-(const D3DXQUATERNION& q) const
{
    return D3DXQUATERNION(x - q.x, y - q.y, z - q.z, w - q.w);
}

D3DXQUATERNION D3DXQUATERNION::operator*(float f) const
{
    return D3DXQUATERNION(x * f, y * f, z * f, w * f);
}
