// ?cleanup@Rva00785FD0Item@@QAEXXZ
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// stlport
//
// Retail 0x00785300 (1264 bytes): what the APT queue flush 0x00785FD0 runs for
// every queued item (ECX = node->item, through ILT 0x00049062). The symbol
// ledger calls it cleanup, but the body draws the item: it walks the shape
// list, asks each shape its kind through a virtual, transforms the points
// through the item's 2x3 matrix at +0x10, binds the shape's texture or none,
// reserves vertices from the renderer singleton 0x01306954 and fills them in:
//   kind 0: textured triangles, UVs through the shape's own matrix at +0x1C
//   kind 1: flat triangles
//   kind 2: lines, six vertices each through emitLine0078B040
// Open-BFME-2 has the same routine in W3DAptAux.cpp. No class, vtable or
// string names the item or the shapes, so names keep an address token or
// describe only the shape the body proves.
//
// Every corner is written out separately. MSVC 7.1 picks the operand order of
// each x87 product and sum from how the terms are read and grouped, so the
// volatile reads, float casts and parentheses below are load-bearing.

#include <vector>

#include "../../../../../Libraries/Source/WWVegas/WW3D2/texturefilter.h"

// Reads the member at once instead of letting the product pick its operand.
#define READ_NOW *(const volatile float *)&

struct LinePoint0078B040 { float x, y; };
struct LineVertex0078B040 { float x, y, z; unsigned color; float field10[4]; };

void __fastcall emitLine0078B040(void *, LineVertex0078B040 **cursor,
	const LinePoint0078B040 &a, const LinePoint0078B040 &b, float width, unsigned color);

class Rva00785FD0Renderer;
extern Rva00785FD0Renderer *g_rva00785FD0Renderer;

// ILT thunks of four renderer entry points: 0x0078C300, 0x0078C430, 0x0078AE40
// and 0x0078AE70. The recorded names of the last three leave out the EDX
// argument or the returned cursor that this caller uses, and the first is
// recorded with the renderer as a struct while its global is a class.
extern "C" void __identifier("?rva0078C300RendererAppend@@YIPAXPAURva00785FD0Renderer@@H@Z")() throw(...);
extern "C" void __identifier("?rva0078C430DoubleDispatch@@YIXPAXH@Z")() throw(...);
extern "C" void __identifier("?closeA@Rva0078AE40@@QAEXXZ")() throw(...);
extern "C" void __identifier("?closeB@Rva0078AE40@@QAEXXZ")() throw(...);

int bfmeHelpWI(int color);
extern int g_Va012BB860;

class TextureClass
{
public:
	void Release_Ref();
};

// Four-byte texture reference returned by value; its destructor releases.
class Rva007849F0Handle
{
public:
	Rva007849F0Handle() : m_texture(0) {}
	~Rva007849F0Handle() { if (m_texture) m_texture->Release_Ref(); }
	TextureClass *m_texture;
};

// Texture bind 0x0078B220; ECX is the renderer singleton and EDX the argument.
class BfmeTexVGS;
class BfmeThingVGV
{
public:
	void __fastcall bfmeSetVGV(BfmeTexVGS **src);
};
class ShroudFilter;
class ShroudTexture
{
public:
	ShroudFilter *getFilter(void);
};
class BfmeThingIH;

struct Rva00785300Matrix
{
	float a, b, c, d, tx, ty;
};

struct Rva00785300Triangle
{
	LinePoint0078B040 p[3];
};

struct Rva00785300Line
{
	LinePoint0078B040 a, b;
};

class Rva00785300SolidShape
{
public:
	virtual ~Rva00785300SolidShape();
	unsigned m_color;
	std::vector<Rva00785300Triangle> m_triangles;
};

class Rva00785300TexturedShape : public Rva00785300SolidShape
{
public:
	unsigned char m_pad14;
	unsigned char m_scaled;
	unsigned char m_pad16[2];
	void *m_source;
	Rva00785300Matrix m_uv;
};

class Rva00785300LineShape
{
public:
	virtual ~Rva00785300LineShape();
	float m_width;
	unsigned m_color;
	std::vector<Rva00785300Line> m_lines;
};

class BfmeThingRD
{
public:
	Rva007849F0Handle bfmeGoRD();
};
class Gen_00784480
{
public:
	void update(BfmeThingIH &thing);
};

class Rva00785300Shape
{
public:
	virtual ~Rva00785300Shape();
	virtual int kind();
	virtual Rva00785300TexturedShape *textured();
	virtual Rva00785300SolidShape *solid();
	virtual Rva00785300LineShape *lines();
};

class Rva00785FD0Item
{
public:
	void cleanup();
	void *m_vtbl;
	std::vector<Rva00785300Shape *> m_shapes;
	Rva00785300Matrix m_matrix;
};

typedef LineVertex0078B040 *(__fastcall *Rva00785300ReserveFn)(Rva00785FD0Renderer *, int);
typedef void (__fastcall *Rva00785300CloseFn)(Rva00785FD0Renderer *, void *);
#define reserveTriangles ((Rva00785300ReserveFn)__identifier("?rva0078C300RendererAppend@@YIPAXPAURva00785FD0Renderer@@H@Z"))
#define reserveLines ((Rva00785300ReserveFn)__identifier("?rva0078C430DoubleDispatch@@YIXPAXH@Z"))
#define closeTriangles ((Rva00785300CloseFn)__identifier("?closeA@Rva0078AE40@@QAEXXZ"))
#define closeLines ((Rva00785300CloseFn)__identifier("?closeB@Rva0078AE40@@QAEXXZ"))

static inline TextureFilterClass *filterOf(Rva007849F0Handle &tex)
{
	return reinterpret_cast<TextureFilterClass *>(((ShroudTexture *)&tex)->getFilter());
}

// The mode is loaded before each getFilter() call, so each store is an inline
// call that receives the value and fetches the filter itself.
static inline void setMagFilter(Rva007849F0Handle &tex, int value)
{
	filterOf(tex)->Set_Mag_Filter((TextureFilterClass::FilterType)value);
}

static inline void setMinFilter(Rva007849F0Handle &tex, int value)
{
	filterOf(tex)->Set_Min_Filter((TextureFilterClass::FilterType)value);
}

static inline void setMipMapping(Rva007849F0Handle &tex, int value)
{
	filterOf(tex)->Set_Mip_Mapping((TextureFilterClass::FilterType)value);
}

static inline void setTexture(const Rva007849F0Handle &tex)
{
	((BfmeThingVGV *)g_rva00785FD0Renderer)->bfmeSetVGV((BfmeTexVGS **)&tex);
}

static inline void setVertex1(LineVertex0078B040 *v, const Rva00785300Matrix &m, const LinePoint0078B040 &p, unsigned color)
{
	const float *q = &p.x;
	const float *f = &m.a;
	v->x = (p.x * m.a) + (float)(p.y * m.c) + m.tx;
	v->y = (float)(p.x * READ_NOW m.b) + q[1] * m.d + m.ty;
	v->z = 0.0f;
	v->color = color;
}

static inline void setVertex2(LineVertex0078B040 *v, const Rva00785300Matrix &m, const LinePoint0078B040 &p, unsigned color)
{
	const float *q = &p.x;
	const float *f = &m.a;
	v->x = (((q[1] * m.c) + (p.x * f[0])) + m.tx);
	v->y = (p.x * m.b) + (float)(p.y * m.d) + m.ty;
	v->z = 0.0f;
	v->color = color;
}

static inline void setVertex3(LineVertex0078B040 *v, const Rva00785300Matrix &m, const LinePoint0078B040 &p, unsigned color)
{
	const float *q = &p.x;
	const float *f = &m.a;
	v->x = (((p.y * READ_NOW m.c) + (q[0] * m.a)) + m.tx);
	v->y = ((p.x * READ_NOW m.b) + (q[1] * f[3])) + m.ty;
	v->z = 0.0f;
	v->color = color;
}

static inline void setVertex4(LineVertex0078B040 *v, const Rva00785300Matrix &m, const LinePoint0078B040 &p, unsigned color)
{
	const float *q = &p.x;
	const float *f = &m.a;
	v->x = ((q[1] * m.c) + (float)(p.x * f[0])) + m.tx;
	v->y = (float)(p.x * READ_NOW m.b) + p.y * READ_NOW m.d + m.ty;
	v->z = 0.0f;
	v->color = color;
}

static inline void setVertex5(LineVertex0078B040 *v, const Rva00785300Matrix &m, const LinePoint0078B040 &p, unsigned color)
{
	const float *q = &p.x;
	const float *f = &m.a;
	v->x = READ_NOW p.x * m.a + (float)(p.y * READ_NOW m.c) + m.tx;
	v->y = p.x * READ_NOW m.b + (float)(p.y * READ_NOW m.d) + m.ty;
	v->z = 0.0f;
	v->color = color;
}

static inline void setVertex6(LineVertex0078B040 *v, const Rva00785300Matrix &m, const LinePoint0078B040 &p, unsigned color)
{
	const float *q = &p.x;
	const float *f = &m.a;
	v->x = (float)(READ_NOW p.x * m.a) + p.y * READ_NOW m.c + m.tx;
	v->y = READ_NOW p.x * m.b + (float)(READ_NOW p.y * m.d) + m.ty;
	v->z = 0.0f;
	v->color = color;
}

static inline void setUV1(LineVertex0078B040 *v, const Rva00785300Matrix &m, const LinePoint0078B040 &p)
{
	const float *q = &p.x;
	const float *f = &m.a;
	v->field10[0] = (float)(READ_NOW p.x * m.a) + p.y * READ_NOW m.c + m.tx;
	v->field10[1] = (float)(((float)(READ_NOW p.x * m.b)) + (float)(READ_NOW p.y * m.d) + m.ty);
}

static inline void setUV2(LineVertex0078B040 *v, const Rva00785300Matrix &m, const LinePoint0078B040 &p)
{
	const float *q = &p.x;
	const float *f = &m.a;
	v->field10[0] = (float)(READ_NOW p.x * m.a) + READ_NOW p.y * m.c + m.tx;
	v->field10[1] = READ_NOW p.x * m.b + (float)(READ_NOW p.y * m.d) + m.ty;
}

static inline void setUV3(LineVertex0078B040 *v, const Rva00785300Matrix &m, const LinePoint0078B040 &p)
{
	const float *q = &p.x;
	const float *f = &m.a;
	v->field10[0] = ((READ_NOW p.x * m.a) + (float)(q[1] * f[2])) + m.tx;
	v->field10[1] = READ_NOW p.x * m.b + (float)(READ_NOW p.y * m.d) + m.ty;
}

static inline void linea(const Rva00785300Matrix &m, const LinePoint0078B040 &p, float &x, float &y)
{
	const float *q = &p.x;
	const float *f = &m.a;
	x = (float)(p.y * m.c) + p.x * READ_NOW m.a + m.tx;
	y = (((q[1] * f[3]) + (p.x * READ_NOW m.b)) + m.ty);
}

static inline void lineb(const Rva00785300Matrix &m, const LinePoint0078B040 &p, float &x, float &y)
{
	const float *q = &p.x;
	const float *f = &m.a;
	x = (float)(READ_NOW p.x * m.a) + p.y * READ_NOW m.c + m.tx;
	y = READ_NOW p.x * m.b + (float)(p.y * READ_NOW m.d) + m.ty;
}

void Rva00785FD0Item::cleanup()
{
	for (std::vector<Rva00785300Shape *>::iterator it = m_shapes.begin(); it != m_shapes.end(); ++it)
	{
		Rva00785300Shape *shape = *it;
		switch (shape->kind())
		{
		case 0:
		{
			Rva00785300TexturedShape *tri = shape->textured();
			if (!tri)
				break;
			Rva007849F0Handle tex = ((BfmeThingRD *)tri)->bfmeGoRD();
			if (tex.m_texture)
			{
				if (!tri->m_scaled)
					((Gen_00784480 *)tri)->update(*(BfmeThingIH *)&tex);
				if (g_Va012BB860 == 1 && filterOf(tex)->Get_Mag_Filter() != TextureFilterClass::FILTER_TYPE_FAST)
				{
					setMagFilter(tex, g_Va012BB860);
					setMinFilter(tex, g_Va012BB860);
					setMipMapping(tex, g_Va012BB860);
				}
			}
			unsigned color = bfmeHelpWI(tri->m_color);
			setTexture(tex);
			LineVertex0078B040 *v = reserveTriangles(
				g_rva00785FD0Renderer, tri->m_triangles.size());
			if (v)
			{
				for (std::vector<Rva00785300Triangle>::iterator t = tri->m_triangles.begin();
					t != tri->m_triangles.end(); ++t)
				{
					setVertex1(v, m_matrix, t->p[1], color);
					setUV1(v, tri->m_uv, t->p[1]);
					++v;
					setVertex2(v, m_matrix, t->p[0], color);
					setUV2(v, tri->m_uv, t->p[0]);
					++v;
					setVertex3(v, m_matrix, t->p[2], color);
					setUV3(v, tri->m_uv, t->p[2]);
					++v;
				}
				closeTriangles(g_rva00785FD0Renderer, v);
			}
			break;
		}
		case 1:
		{
			Rva00785300SolidShape *tri = shape->solid();
			if (!tri)
				break;
			unsigned color = bfmeHelpWI(tri->m_color);
			setTexture(Rva007849F0Handle());
			LineVertex0078B040 *v = reserveTriangles(
				g_rva00785FD0Renderer, tri->m_triangles.size());
			if (!v)
				break;
			for (std::vector<Rva00785300Triangle>::iterator t = tri->m_triangles.begin();
				t != tri->m_triangles.end(); ++t)
			{
				setVertex4(v, m_matrix, t->p[0], color);
				++v;
				setVertex5(v, m_matrix, t->p[2], color);
				++v;
				setVertex6(v, m_matrix, t->p[1], color);
				++v;
			}
			closeTriangles(g_rva00785FD0Renderer, v);
			break;
		}
		case 2:
		{
			Rva00785300LineShape *line = shape->lines();
			if (!line)
				break;
			unsigned color = bfmeHelpWI(line->m_color);
			setTexture(Rva007849F0Handle());
			LineVertex0078B040 *cursor = reserveLines(g_rva00785FD0Renderer, line->m_lines.size());
			if (!cursor)
				break;
			LinePoint0078B040 a, b;
			for (std::vector<Rva00785300Line>::iterator l = line->m_lines.begin(); l != line->m_lines.end(); ++l)
			{
				linea(m_matrix, l->a, a.x, a.y);
				lineb(m_matrix, l->b, b.x, b.y);
				emitLine0078B040(g_rva00785FD0Renderer, &cursor, a, b, line->m_width, color);
			}
			closeLines(g_rva00785FD0Renderer, cursor);
			break;
		}
		}
	}
}
