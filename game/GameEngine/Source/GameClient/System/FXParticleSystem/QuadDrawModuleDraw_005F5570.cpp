// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WW3D2 /Igame/Libraries/Source/WWVegas/WWDebug
//
// ?Rva005F5570Draw@QuadDrawModule@FXParticleSystem@@UAEHAAVRenderInfoClass@@ABVAABoxClass@@PAH@Z
//
// Quad particle draw (fxpsquaddrawmodule.cpp), retail 0x005F5570: every visible
// particle inside the box becomes one quad in the shared sprite buffers, turned
// around the axis the particle asks for, up to 512 quads. The texture, the shader
// and the buffers then go to the shared sprite renderer. The class is vtable
// 0x01111E2C, which the matched QuadDrawModule factory installs; this is its slot 4
// and the method name is address-derived.

#define protected public	// ShaderClass presets, Matrix4 rows
#include "aabox.h"
#include "ascii_string.h"
#include "matrix4.h"
#include "shader.h"
#include "sharebuf.h"
#include "texture.h"
#include "vector3.h"
#include "vector4.h"

class RenderInfoClass;

class Rva005C30A0Owner
{
public:
	float Rva005C30A0() const;		// size
	float Rva005C3120() const;		// angle
};

class Rva005C3160Owner
{
public:
	float Rva005C3160() const;		// alpha
};

class Rva005C3140
{
public:
	int query() const;				// rotation axis
};

class Rva005C3180
{
public:
	int dispatch() const;			// address of the colour, or 0
};

class Particle
{
public:
	bool isInvisible();

	unsigned char m_00[0x10];
	Vector3 m_axis;					// +0x10
	Vector3 m_position;				// +0x1C
	unsigned char m_28[0x14];
	Particle *m_next;				// +0x3C
};

class ParticleSystemZA
{
public:
	int getPriority() const { return m_priority; }

	unsigned char m_00[8];
	int m_shader;					// +0x08
	unsigned char m_0c[4];
	AsciiString m_textureName;		// +0x10
	unsigned char m_14[0x68];
	int m_priority;					// +0x7C
	bool m_ground;					// +0x80
	unsigned char m_81[0x1f];
	Particle *m_firstParticle;		// +0xA0
};

ParticleSystemZA *bfmeNullSystemZA();

class BFMEWaterTrackTextureHandle
{
public:
	__forceinline const BFMEWaterTrackTextureHandle &operator=( const BFMEWaterTrackTextureHandle &other )
	{
		if (other.m_texture)
			other.m_texture->Add_Ref();
		if (m_texture)
			m_texture->Release_Ref();
		m_texture = other.m_texture;
		return *this;
	}
	~BFMEWaterTrackTextureHandle()
	{
		if (m_texture)
			m_texture->Release_Ref();
	}

	TextureClass *m_texture;
};

BFMEWaterTrackTextureHandle BFMEGetWaterTrackTexture( char *name, int, int );

class Rva0090F8C0Holder
{
public:
	void set( int count, RefCountClass *positions, RefCountClass *colors, RefCountClass *, RefCountClass * );
};

class Gen0090F680
{
public:
	void render( unsigned info );	// takes the render info by address

	RefCountClass *m_buffers[4];
	int m_count;
	BFMEWaterTrackTextureHandle m_texture;	// +0x14
	ShaderClass m_shader;					// +0x18
};

extern ShareBufferClass<Vector3> *g_vector3Buffer;
extern ShareBufferClass<Vector4> *g_vector4Buffer;
extern Gen0090F680 *TheGen012F6DFC;

// Preset shaders the ledger has no name for.
extern ShaderClass g_Va012D6E24;
extern ShaderClass g_Va012D6E28;
extern ShaderClass g_Va012D6E30;
extern ShaderClass g_Va012D6E48;

// Known only by address: the import stub of D3DXMatrixRotationZ.
extern void ji_009fb93b();

struct D3DXMATRIX;
typedef D3DXMATRIX *(__stdcall *D3DXMatrixRotationZProc)( D3DXMATRIX *out, float angle );
extern "C" D3DXMATRIX *__stdcall D3DXMatrixRotationX( D3DXMATRIX *out, float angle );
extern "C" D3DXMATRIX *__stdcall D3DXMatrixRotationY( D3DXMATRIX *out, float angle );
extern "C" D3DXMATRIX *__stdcall D3DXMatrixRotationAxis( D3DXMATRIX *out, const Vector3 *axis, float angle );

extern "C" char __identifier("?render_state@DX8Wrapper@@1URenderStateStruct@@A")[];
#undef protected	// render_state_changed's linker name carries its access
class DX8Wrapper
{
protected:
	static unsigned render_state_changed;

public:
	// Get_Transform(D3DTS_VIEW, m) of dx8wrapper.h, with the identity built by value.
	static __forceinline void getViewTransform( Matrix4 &m )
	{
		const Matrix4 &view = *(const Matrix4 *)&__identifier("?render_state@DX8Wrapper@@1URenderStateStruct@@A")[524];
		if (render_state_changed & 0x80000)
			m = Matrix4( Vector4( 1, 0, 0, 0 ), Vector4( 0, 1, 0, 0 ), Vector4( 0, 0, 1, 0 ), Vector4( 0, 0, 0, 1 ) );
		else
			m = view.Transpose();
	}
};

static __forceinline Vector4 rotateCorner( const Matrix4 &m, Vector4 v )
{
	const Vector4 row( m[0] );
	return Vector4( row * v, m[1] * v, m[2] * v, m[3] * v );
}

namespace FXParticleSystem
{
class QuadDrawModule
{
public:
	virtual int Rva005F5570Draw( RenderInfoClass &info, const AABoxClass &box, int *fieldCount );

private:
	ParticleSystemZA *system() const { return !m_system ? bfmeNullSystemZA() : m_system; }

	ParticleSystemZA *m_system;		// +0x04
};
}

int FXParticleSystem::QuadDrawModule::Rva005F5570Draw( RenderInfoClass &info, const AABoxClass &box, int *fieldCount )
{
	// The order of the float sums below depends on which locals start here.
	int count = 0;
	int axis = 0;
	float angle = 0.0f;
	const Vector3 *position = 0;

	Vector3 *positions = g_vector3Buffer->Get_Array();
	Vector4 *colors = g_vector4Buffer->Get_Array();

	float centerX = box.Center.X, centerY = box.Center.Y, centerZ = box.Center.Z;
	float extentX = box.Extent.X, extentY = box.Extent.Y, extentZ = box.Extent.Z;

	Matrix4 view;
	view.Row[0].X = 0;
	DX8Wrapper::getViewTransform( view );

	for (Particle *p = system()->m_firstParticle; p; p = p->m_next)
	{
		if (p->isInvisible())
			continue;

		position = &p->m_position;
		float size = ((Rva005C30A0Owner *)p)->Rva005C30A0();
		angle = ((Rva005C30A0Owner *)p)->Rva005C3120();
		if (WWMath::Fabs( position->X - centerX ) > (extentX + size))
			continue;
		if (WWMath::Fabs( position->Y - centerY ) > (extentY + size))
			continue;
		if (WWMath::Fabs( position->Z - centerZ ) > (extentZ + size))
			continue;

		*fieldCount += (system()->getPriority() == 11 && system()->m_ground);

		Matrix4 rotation;
		Vector4 v[4];
		Vector4 &a = v[0], &b = v[1], &c = v[2], &d = v[3];
		v[0].X = -size; a.Y = 0; a.Z = size; a.W = 1;
		v[1].X = size; b.Y = 0; b.Z = size; b.W = 1;
		v[2].X = -size; c.Y = 0; c.Z = -size; c.W = 1;
		v[3].X = size; d.Y = 0; d.Z = -size; d.W = 1;

		axis = ((Rva005C3140 *)p)->query();
		if (axis == 4)
			((D3DXMatrixRotationZProc)ji_009fb93b)( (D3DXMATRIX *)&rotation, angle );
		else if (axis == 2)
			D3DXMatrixRotationX( (D3DXMATRIX *)&rotation, angle );
		else if (axis == 3)
			D3DXMatrixRotationY( (D3DXMATRIX *)&rotation, angle );
		else if (axis == 5)
		{
			Vector3 own( p->m_axis.X, -p->m_axis.Y, p->m_axis.Z );
			D3DXMatrixRotationAxis( (D3DXMATRIX *)&rotation, &own, angle );
		}
		else
		{
			// Identity. How the elements are named decides the order of the sums below.
			Vector4 *r = &rotation[0];
			rotation.Row[0].X = 1; r[0].Y = 0; r[0].Z = 0; r[0].W = 0;
			r[1].X = 0; r[1].Y = 1; r[1].Z = 0; r[1].W = 0;
			r[2].X = 0; r[2].Y = 0; r[2].Z = 1; r[2].W = 0;
			r[3].X = 0; r[3].Y = 0; r[3].Z = 0; r[3].W = 1;
		}

		for (int i = 0; i < 4; ++i)
			v[i] = rotateCorner( rotation, v[i] );

		Vector4 offset;
		offset = Vector4( position->X, position->Y, position->Z, 0 );
		int start = count * 4;
		for (int j = 0; j < 4; ++j)
		{
			v[j] += offset;
			v[j] = view * v[j];
			const Vector4 &corner = v[j];
			positions[start + j].X = corner.X;
			positions[start + j].Y = corner.Y;
			positions[start + j].Z = corner.Z;
		}

		const Vector3 *color = (const Vector3 *)((Rva005C3180 *)p)->dispatch();
		float alpha = ((Rva005C3160Owner *)p)->Rva005C3160();
		if (color)
		{
			for (int k = 0; k < 4; ++k)
			{
				colors[start + k].X = color->X;
				colors[start + k].Y = color->Y;
				colors[start + k].Z = color->Z;
				colors[start + k].W = alpha;
			}
		}
		else
		{
			for (int k = 0; k < 4; ++k)
			{
				colors[start + k].X = 0;
				colors[start + k].Y = 0;
				colors[start + k].Z = 0;
				colors[start + k].W = alpha;
			}
		}

		if (++count == 512)
			break;
	}

	if (count > 0)
	{
		BFMEWaterTrackTextureHandle texture =
			BFMEGetWaterTrackTexture( const_cast<char *>( system()->m_textureName.str() ), 0, 0 );
		if (TheGen012F6DFC)
		{
			TheGen012F6DFC->m_texture = texture;
			switch (system()->m_shader)
			{
				case 1: TheGen012F6DFC->m_shader = ShaderClass::_PresetAdditiveSpriteShader; break;
				case 2: TheGen012F6DFC->m_shader = g_Va012D6E30; break;
				case 3: TheGen012F6DFC->m_shader = ShaderClass::_PresetAlphaSpriteShader; break;
				case 4: TheGen012F6DFC->m_shader = g_Va012D6E48; break;
				case 5: TheGen012F6DFC->m_shader = ShaderClass::_PresetMultiplicativeSpriteShader; break;
				case 6: TheGen012F6DFC->m_shader = g_Va012D6E24; break;
				case 7: TheGen012F6DFC->m_shader = g_Va012D6E28; break;
			}
			((Rva0090F8C0Holder *)TheGen012F6DFC)->set( count, g_vector3Buffer, g_vector4Buffer, 0, 0 );
			TheGen012F6DFC->render( (unsigned)&info );
		}
	}
	return count;
}
