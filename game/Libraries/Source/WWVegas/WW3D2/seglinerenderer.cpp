// cl: /DNDEBUG /MD /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WW3D2 /Igame/Libraries/Source/WWVegas/WWSaveLoad /Igame/Libraries/Source/WWVegas/Wwutil /Igame/Libraries/Source/WWVegas/WWDownload /Igame/Libraries/Source/Compression /Igame/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/shims/sweep
/*
**	Command & Conquer Generals Zero Hour(tm)
**	Copyright 2025 Electronic Arts Inc.
**
**	This program is free software: you can redistribute it and/or modify
**	it under the terms of the GNU General Public License as published by
**	the Free Software Foundation, either version 3 of the License, or
**	(at your option) any later version.
**
**	This program is distributed in the hope that it will be useful,
**	but WITHOUT ANY WARRANTY; without even the implied warranty of
**	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
**	GNU General Public License for more details.
**
**	You should have received a copy of the GNU General Public License
**	along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : ww3d                                                         *
 *                                                                                             *
 *                     $Archive:: /Commando/Code/ww3d2/seglinerenderer.cpp                    $*
 *                                                                                             *
 *              Original Author:: Greg Hjelstrom                                               *
 *                                                                                             *
 *                      $Author:: Kenny Mitchell                                               * 
 *                                                                                             * 
 *                     $Modtime:: 06/26/02 4:04p                                             $*
 *                                                                                             *
 *                    $Revision:: 5                                                           $*
 *                                                                                             *
 * 06/26/02 KM Matrix name change to avoid MAX conflicts                                       *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#include "matrix3d.h"
// BFME's dynamic vertex buffer access class, before dx8wrapper.h.
#include "SegLineRendererRenderDx8.h"
#include "seglinerenderer.h"
#include "ww3d.h"
class CameraClass;
#include "rinfo.h"
#include "dx8wrapper.h"
#include "sortingrenderer.h"
#include "vp.h"
#include "vector3i.h"
// Retail calls Random3Class::Random3Class here rather than expanding it --
// `lea ecx,[esp+0x74]; push 0; push 0; call` in subdivision_util -- while it
// expands it in rndstraw.cpp, so the decision is per translation unit. The
// out-of-line copy already exists and is already matched, at 0x009E5EB0, and
// is emitted from this very file.
#define BFME_RANDOM3CLASS_CTOR_NOINLINE
#include "random.h"
#include "v3_rnd.h"
#include "meshgeometry.h"

#ifndef W3D_ELINE_TILED_TEXTURE_MAP
#define W3D_ELINE_MERGE_INTERSECTIONS 				0x00000001
#define W3D_ELINE_FREEZE_RANDOM						0x00000002
#define W3D_ELINE_DISABLE_SORTING					0x00000004
#define W3D_ELINE_END_CAPS 							0x00000008
#define W3D_ELINE_TEXTURE_MAP_MODE_MASK 			0xFF000000
#define W3D_ELINE_TEXTURE_MAP_MODE_OFFSET 		24
#define W3D_ELINE_UNIFORM_WIDTH_TEXTURE_MAP		0x00000000
#define W3D_ELINE_UNIFORM_LENGTH_TEXTURE_MAP 	0x00000001
#define W3D_ELINE_TILED_TEXTURE_MAP					0x00000002
#define W3D_ELINE_DEFAULT_BITS	(W3D_ELINE_MERGE_INTERSECTIONS | (W3D_ELINE_UNIFORM_WIDTH_TEXTURE_MAP << W3D_ELINE_TEXTURE_MAP_MODE_OFFSET))
#include "w3d_file.h"
#endif


/* We have chunking logic which handles N segments at a time. To simplify the subdivision logic,
** we will ensure that N is a power of two and that N >= 2^MAX_SEGLINE_SUBDIV_LEVELS, so that the
** subdivision logic can be inside the chunking loop.
*/

#if MAX_SEGLINE_SUBDIV_LEVELS > 7
#define SEGLINE_CHUNK_SIZE (1 << MAX_SEGLINE_SUBDIV_LEVELS)
#else
#define SEGLINE_CHUNK_SIZE (128)
#endif

#ifdef _INTERNAL
// for occasional debugging...
//#pragma optimize("", off)
//#pragma MESSAGE("************************************** WARNING, optimization disabled for debugging purposes")
#endif

#define MAX_SEGLINE_POINT_BUFFER_SIZE (1 + SEGLINE_CHUNK_SIZE)
// This macro depends on the assumption that each line segment is two polys.
#define MAX_SEGLINE_POLY_BUFFER_SIZE (SEGLINE_CHUNK_SIZE * 2)




SegLineRendererClass::SegLineRendererClass(void) :
		Texture(NULL),
		Shader(ShaderClass::_PresetAdditiveSpriteShader),
		Width(0.0f),
		Color(Vector3(1,1,1)),
		Opacity(1.0f),
		_BFME_Unknown_Member(0.0f),
		SubdivisionLevel(0),
		NoiseAmplitude(0.0f),
		MergeAbortFactor(1.5f),
		TextureTileFactor(1.0f),
		LastUsedSyncTime(WW3D::Get_Sync_Time()),
		CurrentUVOffset(0.0f,0.0f),
		UVOffsetDeltaPerMS(0.0f, 0.0f),
		Bits(DEFAULT_BITS),
		m_vertexBufferSize(0),
		m_vertexBuffer(NULL)
{
	// EMPTY
}

// The exact retail copy constructor is emitted by SegLineRendererClassCopyCtorThunk.cpp.

// SegLineRendererClass::operator= is emitted by SegLineRendererClassAssignThunk.cpp (retail 0x009600F0).

SegLineRendererClass::~SegLineRendererClass(void)
{
	// BFME reorders these vs GeneralsMD: the vertex buffer is freed before the
	// texture reference (verified against the dtor at 0x960030). The texture
	// release is a bare conditional call (no NULL-out), so it tail-jmps.
	delete [] m_vertexBuffer;
	if (Texture) Texture->Release_Ref();
}

void SegLineRendererClass::Init(const W3dEmitterLinePropertiesStruct & props)
{
	// translate the flags
	Set_Merge_Intersections(props.Flags & W3D_ELINE_MERGE_INTERSECTIONS);
	Set_Freeze_Random(props.Flags & W3D_ELINE_FREEZE_RANDOM);
	Set_Disable_Sorting(props.Flags & W3D_ELINE_DISABLE_SORTING);
	Set_End_Caps(props.Flags & W3D_ELINE_END_CAPS);

	int texture_mode = ((props.Flags & W3D_ELINE_TEXTURE_MAP_MODE_MASK) >> W3D_ELINE_TEXTURE_MAP_MODE_OFFSET);
	switch (texture_mode) 
	{
	case W3D_ELINE_UNIFORM_WIDTH_TEXTURE_MAP:
		Set_Texture_Mapping_Mode(UNIFORM_WIDTH_TEXTURE_MAP);
		break;
	case W3D_ELINE_UNIFORM_LENGTH_TEXTURE_MAP:
		Set_Texture_Mapping_Mode(UNIFORM_LENGTH_TEXTURE_MAP);		
		break;
	case W3D_ELINE_TILED_TEXTURE_MAP:
		Set_Texture_Mapping_Mode(TILED_TEXTURE_MAP);		
		break;
	};

	// install all other settings
	Set_Current_Subdivision_Level(props.SubdivisionLevel);
	Set_Noise_Amplitude(props.NoiseAmplitude);
	Set_Merge_Abort_Factor(props.MergeAbortFactor);
	Set_Texture_Tile_Factor(props.TextureTileFactor);
	Set_UV_Offset_Rate(Vector2(props.UPerSec,props.VPerSec));
}


// SegLineRendererClass::Set_Texture: retail body lives in SegLineRendererSetTexture.cpp.

// ?SegLineRendererClass::Get_Texture present-unmatched
TextureClass * SegLineRendererClass::Get_Texture(void) const
{
	if (Texture != NULL) {
		Texture->Add_Ref();
	}
	return Texture;
}

// ?SegLineRendererClass::Set_Current_UV_Offset present-unmatched
void SegLineRendererClass::Set_Current_UV_Offset(const Vector2 & offset)
{
	CurrentUVOffset = offset;
}

void SegLineRendererClass::Set_Texture_Tile_Factor(float factor)
{
	// Care should be taken to avoid tiling a texture too many times over a single polygon;
	// otherwise performance may be adversely affected.
	///@todo: I raised this number and didn't see much difference on our min-spec. -MW
	const static float MAX_LINE_TILING_FACTOR = 50.0f;
	if (factor > MAX_LINE_TILING_FACTOR) {
		WWDEBUG_SAY(("Texture (%s) Tile Factor (%.2f) too large in SegLineRendererClass!\r\n", Get_Texture()->Get_Texture_Name(), TextureTileFactor));
		factor = MAX_LINE_TILING_FACTOR;
	} else {
		factor = MAX(factor, 0.0f);
	}
	TextureTileFactor = factor;
}

void SegLineRendererClass::Reset_Line(void)
{
	LastUsedSyncTime = WW3D::Get_Sync_Time();
	CurrentUVOffset.Set(0.0f,0.0f);
}



// SegLineRendererClass::Render, 0x00960A30 (14081 bytes): Zero Hour's body with
// BFME's additions (per-point diffuse colours, the cached vertex array, the edge
// spread by _BFME_Unknown_Member).
//
// The arithmetic is Zero Hour's. The file-local vector helpers below only
// choose the order in which MSVC 7.1 evaluates x87 sums and products, which it
// sorts by value number. Three constructs have no other purpose and are not
// evidence of the retail source: the unused parameters of Sum_Top_Planes,
// Spread_Locals(), and the "+ 0.0f" in the last merge copy.
void BoxSetTexture(unsigned,TextureBaseClass *&);

struct DirectionZ { float Z; __forceinline DirectionZ &operator=(const DirectionZ &v) { Z = v.Z; return *this; } };
struct DirectionCopy { float X, Y; DirectionZ Z; __forceinline DirectionCopy &operator=(const DirectionCopy &v) { X = v.X; Y = v.Y; Z = v.Z; return *this; } };
static __forceinline float Merge_Weight(float scale, const unsigned int &count) { float weight = scale * (float)count; return weight; }
static __forceinline void Spread_Locals() { int z0 = 0; int z1 = 0; }
static __forceinline void Cross_Top_Edges(const Vector3 &a, const Vector3 &b, Vector3 *result)
{
	result->X = a.Y * b.Z - (float)(a.Z * b.Y);
	result->Y = a.Z * b.X - (float)(a.X * b.Z);
	result->Z = (float)(a.X * b.Y) - a.Y * b.X;
}
static __forceinline float Dot_Top_Vertex(const Vector3 &a, const Vector3 &b) { return (float)(a.X*b.X) + a.Y*b.Y + a.Z*b.Z; }
static __forceinline float Dot_Last_Bottom(const Vector3 &b, const Vector3 &a) { return a.X*b.X + a.Y*b.Y + a.Z*b.Z; }
static __forceinline float Dot_Last_Top(const Vector3 &a, const Vector3 &b) { return a.X*b.X + (float)(a.Y*b.Y) + (float)(a.Z*b.Z); }
static __forceinline void Cross_Merged_Edge(const Vector3 &a, Vector3 *r, const Vector3 &b) { r->X = ((float)((float)(a.Y * b.Z)) - a.Z * b.Y); r->Y = (a.Z * b.X - a.X * b.Z); r->Z = (a.X * b.Y - a.Y * b.X); }
static __forceinline float Dot_Merge_Point(const Vector3 &a, const Vector3 &b) { return (float)(a.X*b.X) + a.Y*b.Y + a.Z*b.Z; }
static __forceinline float Dot_First_Bottom(const Vector3 &a, const Vector3 &b) { return (float)(a.Y*b.Y + a.Z*b.Z) + a.X*b.X; }
static __forceinline Vector3 Sum_Top_Planes(const Vector3 &a, int spare0, int spare1, int spare2, const Vector3 &b) { return Vector3(a.X + b.X, a.Y + b.Y, a.Z + b.Z); }
static __forceinline Vector3 Sum_Planes(const Vector3 &a, const Vector3 &b) { return a + b; }
static __forceinline float Load(const float &v) { return v; }
static __forceinline float Dot_First_Top_Vertex(const float &x, const float &y, const Vector3 &a, const Vector3 &b) { return x*b.X + Load(y)*b.Y + a.Z*b.Z; }
static __forceinline float Dot_First_Bottom_Vertex(const Vector3 &a, const Vector3 &b) { return a.X*b.X + a.Y*b.Y + a.Z*b.Z; }
static __forceinline float Length2_XY_First(const Vector3 &v) { return (float)(v.X*v.X + v.Y*v.Y) + v.Z*v.Z; }
static __forceinline void Normalize_XY_First(Vector3 &v)
{
	float len2 = Length2_XY_First(v);
	if (len2 != 0.0f)
	{
		float oolen = WWMath::Inv_Sqrt(len2);
		v.X *= oolen;
		v.Y *= oolen;
		v.Z *= oolen;
	}
}
static __forceinline float Length2_X_First(const Vector3 &v) { return (float)(v.X*v.X) + v.Y*v.Y + v.Z*v.Z; }
static __forceinline void Normalize_X_First(Vector3 &v)
{
	float len2 = Length2_X_First(v);
	if (len2 != 0.0f)
	{
		float oolen = WWMath::Inv_Sqrt(len2);
		v.X *= oolen;
		v.Y *= oolen;
		v.Z *= oolen;
	}
}
static __forceinline float Length2_XZ_First(const Vector3 &v) { return (float)(v.X*v.X + v.Z*v.Z) + v.Y*v.Y; }
static __forceinline void Normalize_XZ_First(Vector3 &v)
{
	float len2 = Length2_XZ_First(v);
	if (len2 != 0.0f)
	{
		float oolen = WWMath::Inv_Sqrt(len2);
		v.X *= oolen;
		v.Y *= oolen;
		v.Z *= oolen;
	}
}

void SegLineRendererClass::Render
(
RenderInfoClass & rinfo,
const Matrix3D & transform,
unsigned int num_points,
Vector3 * points,
const SphereClass & obj_sphere,
Vector4 * rgbas
)
{
	Matrix4x4 view;
	DX8Wrapper::Get_Transform(D3DTS_VIEW,view);
	Matrix4x4 identity(true);
	DX8Wrapper::Set_Transform(D3DTS_WORLD,identity);
	DX8Wrapper::Set_Transform(D3DTS_VIEW,identity);
	unsigned int delta = WW3D::Get_Sync_Time() - LastUsedSyncTime;
	float del = (float)delta;
	Vector2 uv_offset = CurrentUVOffset + UVOffsetDeltaPerMS * del;
	uv_offset.X = uv_offset.X - floorf(uv_offset.X);
	uv_offset.Y = uv_offset.Y - floorf(uv_offset.Y);
	CurrentUVOffset = uv_offset;
	LastUsedSyncTime = WW3D::Get_Sync_Time();
	TextureMapMode map_mode = Get_Texture_Mapping_Mode();
	unsigned int chunk_size = (SEGLINE_CHUNK_SIZE >> SubdivisionLevel) + 1;
	if (chunk_size > num_points) chunk_size = num_points;
	for (unsigned int chidx = 0; chidx < num_points - 1; chidx += (chunk_size - 1)) {
		unsigned int point_cnt = num_points - chidx;
		point_cnt = MIN(point_cnt, chunk_size);
		unsigned int pidx;
		unsigned int sidx;
		unsigned int iidx;
		Vector3 xformed_pts[MAX_SEGLINE_POINT_BUFFER_SIZE];
		Matrix3D view2(	view[0].X,view[0].Y,view[0].Z,view[0].W,
		view[1].X,view[1].Y,view[1].Z,view[1].W,
		view[2].X,view[2].Y,view[2].Z,view[2].W);
#ifdef ALLOW_TEMPORARIES
		Matrix3D modelview=view2*transform;
#else
		Matrix3D modelview;
		modelview.mul(view2, transform);
#endif
		VectorProcessorClass::Transform(&xformed_pts[0],
		&points[chidx], modelview, point_cnt);
		float base_tex_v[MAX_SEGLINE_POINT_BUFFER_SIZE];
		float u_values[2];
		switch (map_mode) {
			case UNIFORM_WIDTH_TEXTURE_MAP:
			for (pidx = 0; pidx < point_cnt; pidx++) {
				base_tex_v[pidx] = 0.0f;
			}
			u_values[0] = 0.0f;
			u_values[1] = 1.0f;
			break;
			case UNIFORM_LENGTH_TEXTURE_MAP:
			for (pidx = 0; pidx < point_cnt; pidx++) {
				base_tex_v[pidx] = (float)(pidx + chidx) * TextureTileFactor;
			}
			u_values[0] = 0.0f;
			u_values[1] = 0.0f;
			break;
			case TILED_TEXTURE_MAP: ;
			default:
			for (pidx = 0; pidx < point_cnt; pidx++) {
				base_tex_v[pidx] = (float)(pidx + chidx) * TextureTileFactor;
			}
			u_values[0] = 0.0f;
			u_values[1] = 1.0f;
			break;
		}
		Vector3 xformed_subdiv_pts[MAX_SEGLINE_POINT_BUFFER_SIZE];
		float subdiv_tex_v[MAX_SEGLINE_POINT_BUFFER_SIZE];
		Vector4 subdiv_rgbas[MAX_SEGLINE_POINT_BUFFER_SIZE];
		unsigned int sub_point_cnt;
		subdivision_util(point_cnt, xformed_pts, base_tex_v, &sub_point_cnt, xformed_subdiv_pts, subdiv_tex_v, rgbas ? &rgbas[ chidx ] : NULL, subdiv_rgbas);
		Vector3 *points = xformed_subdiv_pts;
		float *tex_v = subdiv_tex_v;
		Vector4 *diffuse = subdiv_rgbas;
		point_cnt = sub_point_cnt;
		enum SegmentEdge {
			FIRST_EDGE     = 0,
			TOP_EDGE			= 0,
			BOTTOM_EDGE		= 1,
			MAX_EDGE			= 1,
			NUM_EDGES		= 2
		};
		bool switch_edges = false;
		struct LineSegment {
			Vector3	StartPlane;
			Vector3	EdgePlane[NUM_EDGES];
		};
		LineSegment segment[MAX_SEGLINE_POINT_BUFFER_SIZE + 1];
		struct LineSegmentIntersection  {
			unsigned int	PointCount;
			unsigned int	NextSegmentID;
			Vector3			Direction;
			Vector3			Point;
			float				TexV;
			Vector4			RGBA;
			bool				Fold;
			bool				Parallel;
		};
		float radius = Width * 0.5f;
		LineSegmentIntersection intersection[MAX_SEGLINE_POINT_BUFFER_SIZE + 1][NUM_EDGES];
		for (sidx = 1; sidx < point_cnt; sidx++) {
			Vector3 &curr_point = points[sidx - 1];
			Vector3 &next_point = points[sidx];
			if (Equal_Within_Epsilon(curr_point, next_point, 0.0001f))
			{
				next_point.X += 0.001f;
			}
			Vector3 &segdir = segment[sidx].StartPlane;
			segdir = next_point - curr_point;
			segdir.Normalize();
			Vector3 nearest = curr_point + segdir * -Vector3::Dot_Product(segdir, curr_point);
			Vector3 offset;
			Vector3::Cross_Product(segdir, nearest, &offset);
			offset.Normalize();
			Vector3 top = curr_point + offset * radius;
			Vector3 bottom = curr_point + offset * -radius;
			Vector3 top_normal;
			Vector3::Cross_Product(top, segdir, &top_normal);
			top_normal.Normalize();
			segment[sidx].EdgePlane[TOP_EDGE] = top_normal;
			Vector3 bottom_normal;
			Vector3::Cross_Product(segdir, bottom, &bottom_normal);
			bottom_normal.Normalize();
			segment[sidx].EdgePlane[BOTTOM_EDGE] = bottom_normal;
			if (sidx > 1) {
				Vector3 prev_plane;
				Vector3::Cross_Product(points[sidx - 2], curr_point, &prev_plane);
				prev_plane.Normalize();
				Vector3 curr_plane;
				Vector3::Cross_Product(curr_point, next_point, &curr_plane);
				curr_plane.Normalize();
				if (Vector3::Dot_Product(prev_plane, curr_plane) < 0.0f) {
					switch_edges = !switch_edges;
					intersection[sidx][TOP_EDGE].Fold = true;
					intersection[sidx][BOTTOM_EDGE].Fold = true;
				} else {
					intersection[sidx][TOP_EDGE].Fold = false;
					intersection[sidx][BOTTOM_EDGE].Fold = false;
				}
			}
			if (switch_edges) {
				segment[sidx].EdgePlane[TOP_EDGE] = -bottom_normal;
				segment[sidx].EdgePlane[BOTTOM_EDGE] = -top_normal;
			}
		}
		unsigned int numsegs = point_cnt - 1;
		unsigned int num_intersections[NUM_EDGES];
		num_intersections[TOP_EDGE] = point_cnt;
		num_intersections[BOTTOM_EDGE] = point_cnt;
		intersection[0][TOP_EDGE].PointCount = 0;
		intersection[0][TOP_EDGE].NextSegmentID = 0;
		intersection[0][TOP_EDGE].Direction.Set(1,0,0);
		intersection[0][TOP_EDGE].Point.Set(0,0,0);
		intersection[0][TOP_EDGE].TexV = 0.0f;
		intersection[0][TOP_EDGE].RGBA.Set(0, 0, 0, 0);
		intersection[0][TOP_EDGE].Fold = true;
		intersection[0][TOP_EDGE].Parallel = false;
		intersection[0][BOTTOM_EDGE].PointCount = 0;
		intersection[0][BOTTOM_EDGE].NextSegmentID = 0;
		intersection[0][BOTTOM_EDGE].Point.Set(0,0,0);
		intersection[0][BOTTOM_EDGE].TexV = 0.0f;
		intersection[0][BOTTOM_EDGE].RGBA.Set(0, 0, 0, 0);
		intersection[0][BOTTOM_EDGE].Direction.Set(1,0,0);
		intersection[0][BOTTOM_EDGE].Fold = true;
		intersection[0][BOTTOM_EDGE].Parallel = false;
		intersection[1][TOP_EDGE].PointCount = 1;
		intersection[1][TOP_EDGE].NextSegmentID = 1;
		intersection[1][TOP_EDGE].Point = points[0];
		intersection[1][TOP_EDGE].TexV = tex_v[0];
		intersection[1][TOP_EDGE].RGBA = diffuse[0];
		intersection[1][TOP_EDGE].Fold = true;
		intersection[1][TOP_EDGE].Parallel = false;
		intersection[1][BOTTOM_EDGE].PointCount = 1;
		intersection[1][BOTTOM_EDGE].NextSegmentID = 1;
		intersection[1][BOTTOM_EDGE].Point = points[0];
		intersection[1][BOTTOM_EDGE].TexV = tex_v[0];
		intersection[1][BOTTOM_EDGE].RGBA = diffuse[0];
		intersection[1][BOTTOM_EDGE].Fold = true;
		intersection[1][BOTTOM_EDGE].Parallel = false;
		Vector3 top;
		Vector3 bottom;
		Vector3 &first_point = points[0];
		Vector3 *first_plane = &(segment[1].EdgePlane[0]);
		top = first_point - first_plane[TOP_EDGE] * Vector3::Dot_Product(first_plane[TOP_EDGE], first_point);
		Normalize_XY_First(top);
		*(DirectionCopy *)&intersection[1][TOP_EDGE].Direction = *(const DirectionCopy *)&top;
		bottom = first_point - first_plane[BOTTOM_EDGE] * Dot_First_Bottom(first_plane[BOTTOM_EDGE], first_point);
		Normalize_X_First(bottom);
		*(DirectionCopy *)&intersection[1][BOTTOM_EDGE].Direction = *(const DirectionCopy *)&bottom;
		Vector3 segdir = points[1] - points[0];
		segdir.Normalize();
		Vector3 start_pl;
		Vector3::Cross_Product(top, bottom, &start_pl);
		Normalize_X_First(start_pl);
		float dp = Vector3::Dot_Product(segdir, start_pl);
		if (dp > 0.0f) {
			segment[0].StartPlane = segment[0].EdgePlane[TOP_EDGE] = segment[0].EdgePlane[BOTTOM_EDGE] = start_pl;
		} else {
			segment[0].StartPlane = segment[0].EdgePlane[TOP_EDGE] = segment[0].EdgePlane[BOTTOM_EDGE] = -start_pl;
		}
		segment[1].StartPlane = segment[0].StartPlane;
		Vector3 &last_point = points[point_cnt - 1];
		unsigned int last_isec = num_intersections[TOP_EDGE];
		intersection[last_isec][TOP_EDGE].PointCount = 1;
		intersection[last_isec][TOP_EDGE].NextSegmentID = numsegs + 1;
		intersection[last_isec][TOP_EDGE].Point = last_point;
		intersection[last_isec][TOP_EDGE].TexV = tex_v[point_cnt - 1];
		intersection[last_isec][TOP_EDGE].RGBA = diffuse[point_cnt - 1];
		intersection[last_isec][TOP_EDGE].Fold = true;
		intersection[last_isec][TOP_EDGE].Parallel = false;
		intersection[last_isec][BOTTOM_EDGE].PointCount = 1;
		intersection[last_isec][BOTTOM_EDGE].NextSegmentID = numsegs + 1;
		intersection[last_isec][BOTTOM_EDGE].Point = last_point;
		intersection[last_isec][BOTTOM_EDGE].TexV = tex_v[point_cnt - 1];
		intersection[last_isec][BOTTOM_EDGE].RGBA = diffuse[point_cnt - 1];
		intersection[last_isec][BOTTOM_EDGE].Fold = true;
		intersection[last_isec][BOTTOM_EDGE].Parallel = false;
		float vdp = 0.0f;
		Vector3 *last_plane = &(segment[numsegs].EdgePlane[0]);
		top = last_point - last_plane[TOP_EDGE] * Dot_Last_Top(last_plane[TOP_EDGE], last_point);
		top.Normalize();
		intersection[last_isec][TOP_EDGE].Direction = top;
		bottom = last_point - last_plane[BOTTOM_EDGE] * Dot_Last_Bottom(last_point, last_plane[BOTTOM_EDGE]);
		bottom.Normalize();
		intersection[last_isec][BOTTOM_EDGE].Direction = bottom;
		segdir = points[point_cnt - 1] - points[point_cnt - 2];
		Normalize_X_First(segdir);
		Vector3::Cross_Product(top, bottom, &start_pl);
		start_pl.Normalize();
		dp = Vector3::Dot_Product(segdir, start_pl);
		if (dp > 0.0f) {
			segment[numsegs + 1].StartPlane = segment[numsegs + 1].EdgePlane[TOP_EDGE] =
			segment[numsegs + 1].EdgePlane[BOTTOM_EDGE] = start_pl;
		} else {
			segment[numsegs + 1].StartPlane = segment[numsegs + 1].EdgePlane[TOP_EDGE] =
			segment[numsegs + 1].EdgePlane[BOTTOM_EDGE] = -start_pl;
		}
		for (iidx = 2; iidx < num_intersections[TOP_EDGE]; iidx++) {
			Vector3 &midpoint = points[iidx - 1];
			float mid_tex_v = tex_v[iidx - 1];
			Vector4 mid_diffuse = diffuse[iidx - 1];
			intersection[iidx][TOP_EDGE].PointCount = 1;
			intersection[iidx][TOP_EDGE].NextSegmentID = iidx;
			intersection[iidx][TOP_EDGE].Point = midpoint;
			intersection[iidx][TOP_EDGE].TexV = mid_tex_v;
			intersection[iidx][TOP_EDGE].RGBA = mid_diffuse;
			intersection[iidx][BOTTOM_EDGE].PointCount = 1;
			intersection[iidx][BOTTOM_EDGE].NextSegmentID = iidx;
			intersection[iidx][BOTTOM_EDGE].Point = midpoint;
			intersection[iidx][BOTTOM_EDGE].TexV = mid_tex_v;
			intersection[iidx][BOTTOM_EDGE].RGBA = mid_diffuse;
			vdp = Vector3::Dot_Product(segment[iidx - 1].EdgePlane[TOP_EDGE], segment[iidx].EdgePlane[TOP_EDGE]);
			if (fabs(vdp) < 0.9f) {
				Cross_Top_Edges(segment[iidx - 1].EdgePlane[TOP_EDGE], segment[iidx].EdgePlane[TOP_EDGE],
				&(intersection[iidx][TOP_EDGE].Direction));
				Normalize_X_First(intersection[iidx][TOP_EDGE].Direction);
				if (Vector3::Dot_Product(intersection[iidx][TOP_EDGE].Direction, midpoint) < 0.0f) {
					intersection[iidx][TOP_EDGE].Direction = -intersection[iidx][TOP_EDGE].Direction;
				}
				intersection[iidx][TOP_EDGE].Parallel = false;
			} else {
				Vector3 pl;
				if (vdp > 0.0f) {
					pl = Sum_Top_Planes(segment[iidx - 1].EdgePlane[TOP_EDGE], 0, 0, 0, segment[iidx].EdgePlane[TOP_EDGE]);
				} else {
					pl = segment[iidx - 1].EdgePlane[TOP_EDGE] - segment[iidx].EdgePlane[TOP_EDGE];
				}
				Normalize_XZ_First(pl);
				intersection[iidx][TOP_EDGE].Direction = midpoint - pl * Vector3::Dot_Product(pl, midpoint);
				Normalize_X_First(intersection[iidx][TOP_EDGE].Direction);
				intersection[iidx][TOP_EDGE].Parallel = true;
			}
			vdp = Vector3::Dot_Product(segment[iidx - 1].EdgePlane[BOTTOM_EDGE], segment[iidx].EdgePlane[BOTTOM_EDGE]);
			if (fabs(vdp) < 0.9f) {
				Vector3::Cross_Product(segment[iidx - 1].EdgePlane[BOTTOM_EDGE], segment[iidx].EdgePlane[BOTTOM_EDGE],
				&(intersection[iidx][BOTTOM_EDGE].Direction));
				Normalize_X_First(intersection[iidx][BOTTOM_EDGE].Direction);
				if (Vector3::Dot_Product(intersection[iidx][BOTTOM_EDGE].Direction, midpoint) < 0.0f) {
					intersection[iidx][BOTTOM_EDGE].Direction = -intersection[iidx][BOTTOM_EDGE].Direction;
				}
				intersection[iidx][BOTTOM_EDGE].Parallel = false;
			} else {
				Vector3 pl;
				if (vdp > 0.0f) {
					pl = Sum_Planes(segment[iidx - 1].EdgePlane[BOTTOM_EDGE], segment[iidx].EdgePlane[BOTTOM_EDGE]);
				} else {
					pl = segment[iidx - 1].EdgePlane[BOTTOM_EDGE] - segment[iidx].EdgePlane[BOTTOM_EDGE];
				}
				pl.Normalize();
				intersection[iidx][BOTTOM_EDGE].Direction = midpoint - pl * Vector3::Dot_Product(pl, midpoint);
				Normalize_X_First(intersection[iidx][BOTTOM_EDGE].Direction);
				intersection[iidx][BOTTOM_EDGE].Parallel = true;
			}
			Vector3::Cross_Product(intersection[iidx][TOP_EDGE].Direction, intersection[iidx][BOTTOM_EDGE].Direction, &start_pl);
			start_pl.Normalize();
			dp = Vector3::Dot_Product(segment[iidx].StartPlane, start_pl);
			if (dp > 0.0f) {
				segment[iidx].StartPlane = start_pl;
			} else {
				segment[iidx].StartPlane = -start_pl;
			}
		}
		if (Is_Merge_Intersections()) {
			unsigned int iidx_r;
			unsigned int iidx_w;
			bool merged = true;
			while (merged) {
				merged = false;
				SegmentEdge edge;
				for (edge = FIRST_EDGE; edge <= MAX_EDGE; edge = (SegmentEdge)((int)edge + 1)) {
					unsigned int num_isects = num_intersections[edge];
					for (iidx_r = 1, iidx_w = 1; iidx_r < num_isects; iidx_r++, iidx_w++) {
						LineSegmentIntersection *curr_int = &(intersection[iidx_r][edge]);
						LineSegmentIntersection *next_int = &(intersection[iidx_r + 1][edge]);
						LineSegmentIntersection *write_int = &(intersection[iidx_w][edge]);
						LineSegmentIntersection *prev_int = &(intersection[iidx_w - 1][edge]);
						LineSegment *next_seg = &(segment[next_int->NextSegmentID]);
						LineSegment *curr_seg = &(segment[curr_int->NextSegmentID]);
						LineSegment *prev_seg = &(segment[prev_int->NextSegmentID]);
						while	(	(!next_int->Fold &&
						(Vector3::Dot_Product(curr_int->Direction, next_seg->StartPlane) > 0.0f) &&
						(Vector3::Dot_Product(curr_int->Direction, next_seg->EdgePlane[edge]) > 0.0f )) ||
						(!curr_int->Fold &&
						(Vector3::Dot_Product(next_int->Direction, -curr_seg->StartPlane) > 0.0f) &&
						(Vector3::Dot_Product(next_int->Direction, prev_seg->EdgePlane[edge]) > 0.0f )) ) {
							unsigned int new_count = curr_int->PointCount + next_int->PointCount;
							float oo_new_count = 1.0f / (float)new_count;
							float curr_factor = Merge_Weight(oo_new_count, curr_int->PointCount);
							float next_factor = oo_new_count * (float)curr_int->PointCount;
							Vector3 new_point = curr_int->Point * curr_factor + next_int->Point * next_factor;
							float new_tex_v = curr_int->TexV * curr_factor + next_int->TexV * next_factor;
							Vector4 new_diffuse = curr_int->RGBA * curr_factor + next_int->RGBA * next_factor;
							bool new_parallel;
							Vector3 new_direction;
							vdp = Vector3::Dot_Product(prev_seg->EdgePlane[edge], next_seg->EdgePlane[edge]);
							if (fabs(vdp) < 0.9f) {
								Cross_Merged_Edge(prev_seg->EdgePlane[edge], &new_direction, next_seg->EdgePlane[edge]);
								new_direction.Normalize();
								if (Vector3::Dot_Product(new_direction, new_point) < 0.0f) {
									new_direction = -new_direction;
								}
								new_parallel = false;
							} else {
								Vector3 pl;
								if (vdp > 0.0f) {
									pl = prev_seg->EdgePlane[edge] + next_seg->EdgePlane[edge];
								} else {
									pl = prev_seg->EdgePlane[edge] - next_seg->EdgePlane[edge];
								}
								pl.Normalize();
								if (curr_int->Parallel) {
									new_direction = new_direction - pl * Vector3::Dot_Product(pl, new_direction);
									new_direction.Normalize();
								} else {
									Vector3::Cross_Product(curr_seg->EdgePlane[edge], pl, &new_direction);
									new_direction.Normalize();
								}
								new_parallel = true;
							}
							if (MergeAbortFactor > 0.0f) {
								float abort_dist2 = radius * MergeAbortFactor; abort_dist2 *= abort_dist2;
								Vector3 diff_curr = curr_int->Point -
								new_direction * Vector3::Dot_Product(curr_int->Point, new_direction);
								if (diff_curr.Length2() > abort_dist2) break;
								Vector3 next_curr = next_int->Point -
								new_direction * Dot_Merge_Point(next_int->Point, new_direction);
								if (next_curr.Length2() > abort_dist2) break;
							}
							merged = true;
							curr_int->Direction = new_direction;
							curr_int->Parallel = new_parallel;
							curr_int->Point = new_point;
							curr_int->TexV = new_tex_v;
							curr_int->RGBA = new_diffuse;
							curr_int->PointCount = new_count;
							curr_int->NextSegmentID = next_int->NextSegmentID;
							curr_int->Fold = curr_int->Fold || next_int->Fold;
							num_intersections[edge]--;
							iidx_r++;
							if (iidx_r == num_isects) {
								break;
							}
							next_int = &(intersection[iidx_r + 1][edge]);
							next_seg = &(segment[next_int->NextSegmentID]);
						}
						write_int->PointCount		= curr_int->PointCount;
						write_int->NextSegmentID	= curr_int->NextSegmentID;
						write_int->Point				= curr_int->Point;
						write_int->TexV				= curr_int->TexV;
						write_int->RGBA				= curr_int->RGBA;
						write_int->Direction			= curr_int->Direction;
						write_int->Fold				= curr_int->Fold;
					}
					if (iidx_r == num_isects) {
						LineSegmentIntersection *write_int = &(intersection[iidx_w][edge]);
						LineSegmentIntersection *curr_int = &(intersection[iidx_r][edge]);
						write_int->PointCount		= curr_int->PointCount;
						write_int->NextSegmentID	= curr_int->NextSegmentID;
						write_int->Point				= curr_int->Point;
						write_int->TexV				= (float)((float)(curr_int->TexV + 0.0f));
						write_int->RGBA				= curr_int->RGBA;
						write_int->Direction			= curr_int->Direction;
						write_int->Fold				= curr_int->Fold;
					}
#ifdef ENABLE_WWDEBUGGING
					unsigned int total_cnt = 0;
					for (unsigned int nidx = 0; nidx <= num_intersections[edge]; nidx++) {
						total_cnt += intersection[nidx][edge].PointCount;
					}
					assert(total_cnt == point_cnt);
#endif
				}
			}
		}
		unsigned int vnum = num_intersections[TOP_EDGE] + num_intersections[BOTTOM_EDGE];
		VertexFormatXYZDUV1 *vArray = getVertexBuffer(vnum);
		TriIndex v_index_array[MAX_SEGLINE_POLY_BUFFER_SIZE];
		unsigned int vidx = 0;
		unsigned int tidx = 0;
		Vector3 &top_dir = intersection[1][TOP_EDGE].Direction;
		top = top_dir * Dot_First_Top_Vertex(xformed_subdiv_pts[0].X, xformed_subdiv_pts[0].Y, points[0], top_dir);
		Vector3 &bottom_dir = intersection[1][BOTTOM_EDGE].Direction;
		bottom = bottom_dir * Dot_First_Bottom_Vertex(points[0], bottom_dir);
		vArray[vidx].x = top.X;
		vArray[vidx].y = top.Y;
		vArray[vidx].z = top.Z;
		vArray[vidx].diffuse = DX8Wrapper::Convert_Color(intersection[1][TOP_EDGE].RGBA);
		vArray[vidx].u1 = u_values[0] + uv_offset.X;
		vArray[vidx].v1 = intersection[1][TOP_EDGE].TexV + uv_offset.Y;
		vidx++;
		vArray[vidx].x = bottom.X;
		vArray[vidx].y = bottom.Y;
		vArray[vidx].z = bottom.Z;
		vArray[vidx].diffuse = DX8Wrapper::Convert_Color(reinterpret_cast<const Vector3 &>(intersection[1][BOTTOM_EDGE].RGBA), intersection[1][BOTTOM_EDGE].RGBA.W);
		vArray[vidx].u1 = u_values[1] + uv_offset.X;
		vArray[vidx].v1 = intersection[1][BOTTOM_EDGE].TexV + uv_offset.Y;
		vidx++;
		unsigned int last_top_vidx = 0;
		unsigned int last_bottom_vidx = 1;
		unsigned int top_int_idx = 1;
		unsigned int bottom_int_idx = 1;
		pidx = 0;
		unsigned int residual_top_points = intersection[1][TOP_EDGE].PointCount;
		unsigned int residual_bottom_points = intersection[1][BOTTOM_EDGE].PointCount;
		unsigned int delta = MIN(residual_top_points, residual_bottom_points) - 1;
		residual_top_points -= delta;
		residual_bottom_points -= delta;
		pidx += delta;
		for (; ; ) {
			if (residual_top_points == 1 && residual_bottom_points == 1) {
				v_index_array[tidx].I = last_top_vidx;
				v_index_array[tidx].J = last_bottom_vidx;
				v_index_array[tidx].K = vidx;
				tidx++;
				v_index_array[tidx].I = last_bottom_vidx;
				v_index_array[tidx].J = vidx + 1;
				v_index_array[tidx].K = vidx;
				tidx++;
				last_top_vidx = vidx;
				last_bottom_vidx = vidx + 1;
				top_int_idx++;
				bottom_int_idx++;
				residual_top_points = intersection[top_int_idx][TOP_EDGE].PointCount;
				residual_bottom_points = intersection[bottom_int_idx][BOTTOM_EDGE].PointCount;
				pidx++;
				Vector3 &top_dir = intersection[top_int_idx][TOP_EDGE].Direction;
				top = top_dir * Dot_Top_Vertex(points[pidx], top_dir);
				Vector3 &bottom_dir = intersection[bottom_int_idx][BOTTOM_EDGE].Direction;
				{ float along = Vector3::Dot_Product(points[pidx], bottom_dir); bottom = bottom_dir * along; }
				if (_BFME_Unknown_Member > 0.0f) { Vector3 delta = top - bottom; delta *= _BFME_Unknown_Member; top += delta; bottom -= delta; }
				Spread_Locals(); vArray[vidx].x = top.X;
				vArray[vidx].y = top.Y;
				vArray[vidx].z = top.Z;
				vArray[vidx].diffuse = DX8Wrapper::Convert_Color(intersection[top_int_idx][TOP_EDGE].RGBA);
				vArray[vidx].u1 = u_values[0] + uv_offset.X;
				vArray[vidx].v1 = intersection[top_int_idx][TOP_EDGE].TexV + uv_offset.Y;
				vidx++;
				vArray[vidx].x = bottom.X;
				vArray[vidx].y = bottom.Y;
				vArray[vidx].z = bottom.Z;
				vArray[vidx].diffuse = DX8Wrapper::Convert_Color(intersection[bottom_int_idx][BOTTOM_EDGE].RGBA);
				vArray[vidx].u1 = u_values[1] + uv_offset.X;
				vArray[vidx].v1 = intersection[bottom_int_idx][BOTTOM_EDGE].TexV + uv_offset.Y;
				vidx++;
			} else {
				if (residual_top_points > 1) {
					v_index_array[tidx].I = last_top_vidx;
					v_index_array[tidx].J = last_bottom_vidx;
					v_index_array[tidx].K = vidx;
					tidx++;
					last_bottom_vidx = vidx;
					residual_top_points--;
					bottom_int_idx++;
					residual_bottom_points = intersection[bottom_int_idx][BOTTOM_EDGE].PointCount;
					pidx++;
					Vector3 &bottom_dir = intersection[bottom_int_idx][BOTTOM_EDGE].Direction;
					bottom = bottom_dir * Vector3::Dot_Product(points[pidx], bottom_dir);
					vArray[vidx].x = bottom.X;
					vArray[vidx].y = bottom.Y;
					vArray[vidx].z = bottom.Z;
					vArray[vidx].diffuse = DX8Wrapper::Convert_Color(intersection[bottom_int_idx][BOTTOM_EDGE].RGBA);
					vArray[vidx].u1 = u_values[1] + uv_offset.X;
					vArray[vidx].v1 = intersection[bottom_int_idx][BOTTOM_EDGE].TexV + uv_offset.Y;
					vidx++;
				} else {
					v_index_array[tidx].I = last_top_vidx;
					v_index_array[tidx].J = last_bottom_vidx;
					v_index_array[tidx].K = vidx;
					tidx++;
					last_top_vidx = vidx;
					residual_bottom_points--;
					top_int_idx++;
					residual_top_points = intersection[top_int_idx][TOP_EDGE].PointCount;
					pidx++;
					Vector3 &top_dir = intersection[top_int_idx][TOP_EDGE].Direction;
					top = top_dir * Vector3::Dot_Product(points[pidx], top_dir);
					vArray[vidx].x = top.X;
					vArray[vidx].y = top.Y;
					vArray[vidx].z = top.Z;
					vArray[vidx].diffuse = DX8Wrapper::Convert_Color(intersection[top_int_idx][TOP_EDGE].RGBA);
					vArray[vidx].u1 = u_values[0] + uv_offset.X;
					vArray[vidx].v1 = intersection[top_int_idx][TOP_EDGE].TexV + uv_offset.Y;
					vidx++;
				}
			}
			delta = MIN(residual_top_points, residual_bottom_points) - 1;
			residual_top_points -= delta;
			residual_bottom_points -= delta;
			pidx += delta;
			if (	(top_int_idx >= num_intersections[TOP_EDGE] && residual_top_points == 1) ||
			(bottom_int_idx >= num_intersections[BOTTOM_EDGE] && residual_bottom_points == 1)) {
				assert(top_int_idx == num_intersections[TOP_EDGE]);
				assert(bottom_int_idx == num_intersections[BOTTOM_EDGE]);
				assert(pidx == point_cnt - 1);
				break;
			}
		}
		unsigned int rgba;
		rgba=DX8Wrapper::Convert_Color(Color,Opacity);
		bool rgba_all=(rgba==0xFFFFFFFF);
		bool sorting = (!Is_Sorting_Disabled()) && (Shader.Get_Dst_Blend_Func() != ShaderClass::DSTBLEND_ZERO && Shader.Get_Alpha_Test() == ShaderClass::ALPHATEST_DISABLE);
		ShaderClass shader = Shader;
		// Retail BFME cull bit, confirmed by matched PointGroupClass::prepare_shader.
		reinterpret_cast<unsigned int &>(shader) &= ~0x100000u;
		VertexMaterialClass *mat;
		if (!rgba_all || (rgba != 0) ) {
			// Retail BFME primary gradient modulate value is 6 rather than the ZH value 1.
			reinterpret_cast<unsigned int &>(shader) &= ~0x1c00u;
			reinterpret_cast<unsigned int &>(shader) |= 0x1800u;
			mat=VertexMaterialClass::Get_Preset(VertexMaterialClass::PRELIT_DIFFUSE);
		} else {
			reinterpret_cast<unsigned int &>(shader) &= ~0x1c00u;
			mat=VertexMaterialClass::Get_Preset(VertexMaterialClass::PRELIT_NODIFFUSE);
		}
		if (Texture) {
			reinterpret_cast<unsigned int &>(shader) &= ~0x10000u; reinterpret_cast<unsigned int &>(shader) |= 0x10000u;
		} else {
			reinterpret_cast<unsigned int &>(shader) &= ~0x10000u;
		}
		BoxDynamicVBAccessClass Verts((sorting?BUFFER_TYPE_DYNAMIC_SORTING:BUFFER_TYPE_DYNAMIC_DX8),5,vnum,0);
		{
			BoxDynamicVBAccessClass::WriteLockClass Lock(&Verts);
			unsigned int i;
			unsigned char *vb=(unsigned char*)Lock.Get_Formatted_Vertex_Array();
			const FVFInfoClass& fvfinfo=Verts.FVF_Info();
			const unsigned int verticesOffset = fvfinfo.Get_Location_Offset();
			const unsigned diffuseOffset = fvfinfo.Get_Diffuse_Offset();
			const unsigned textureOffset = fvfinfo.Get_Tex_Offset(0);
			const unsigned vbSize = fvfinfo.Get_FVF_Size();
			for (i=0; i<vnum; i++)
			{
				Vector3 *vertex = reinterpret_cast<Vector3 *>(vb + verticesOffset);
				vertex->X = vArray[i].x;
				vertex->Y = vArray[i].y;
				vertex->Z = vArray[i].z;
				*reinterpret_cast<unsigned int *>(vb + diffuseOffset) = vArray[i].diffuse;
				Vector2 *texture = reinterpret_cast<Vector2 *>(vb + textureOffset);
				texture->U = vArray[i].u1;
				texture->V = vArray[i].v1;
				vb += vbSize;
			}
		}
		DynamicIBAccessClass ib_access((sorting?BUFFER_TYPE_DYNAMIC_SORTING:BUFFER_TYPE_DYNAMIC_DX8),tidx*3);
		{
			unsigned int i;
			DynamicIBAccessClass::WriteLockClass lock(&ib_access);
			unsigned short* inds=lock.Get_Index_Array();
			{
				for (i=0; i<tidx; i++)
				{
					*inds++=v_index_array[i].I;
					*inds++=v_index_array[i].J;
					*inds++=v_index_array[i].K;
				}
			}
		}
		DX8Wrapper::Set_Index_Buffer(ib_access,0);
		DX8Wrapper::Set_Vertex_Buffer(*reinterpret_cast<const DynamicVBAccessClass *>(&Verts));
		DX8Wrapper::Set_Material(mat);
		BoxSetTexture(0,(TextureBaseClass *&)Texture);
		DX8Wrapper::Set_Shader(shader);
		if (sorting) {
			SortingRendererClass::Insert_Triangles(obj_sphere,0,tidx,0,vnum);
		} else {
			DX8Wrapper::Draw_Triangles(0,tidx,0,vnum);
		}
		REF_PTR_RELEASE(mat);
	}
	DX8Wrapper::Set_Transform(D3DTS_VIEW,view);
}

// ?SegLineRendererClass::subdivision_util present-unmatched (addr 0x9602A0, size 1724; scheduling drift at +0x28 near Is_Freeze_Random; Vector3SolidBoxRandomizer callees unresolved)
void SegLineRendererClass::subdivision_util(unsigned int point_cnt, const Vector3 *xformed_pts,
	const float *base_tex_v, unsigned int *p_sub_point_cnt, Vector3 *xformed_subdiv_pts,
	float *subdiv_tex_v, Vector4 *base_diffuse, Vector4 *subdiv_diffuse)
{
	// CAUTION: freezing the random offsets will make it more readily apparent that the offsets
	// are in camera space rather than worldspace.
	int freeze_random = Is_Freeze_Random();
	Random3Class randomize;
	const float oo_int_max = 1.0f / (float)INT_MAX;
	Vector3SolidBoxRandomizer randomizer(Vector3(1,1,1));
	Vector3 randvec(0,0,0);
	unsigned int sub_pidx = 0;

	struct SegLineSubdivision {
		Vector3			StartPos;
		Vector3			EndPos;
		float				StartTexV;	// V texture coordinate of start point
		float				EndTexV;		// V texture coordinate of end point
		Vector4			StartDiffuse;
		Vector4			EndDiffuse;
		float				Rand;
		unsigned int	Level;		// Subdivision level
	};

	SegLineSubdivision stack[2 * MAX_SEGLINE_SUBDIV_LEVELS];	// Maximum number needed
	int tos = 0;

	for (unsigned int pidx = 0; pidx < point_cnt - 1; pidx++) {

		// Subdivide the (pidx, pidx + 1) segment. Produce pidx and all subdivided points up to
		// (not including) pidx + 1.
		tos = 0;
		stack[0].StartPos = xformed_pts[pidx];
		stack[0].EndPos = xformed_pts[pidx + 1];
		stack[0].StartTexV = base_tex_v[pidx];
		stack[0].EndTexV = base_tex_v[pidx + 1];
		
		if (base_diffuse) {
			stack[0].StartDiffuse = base_diffuse[pidx];
			stack[0].EndDiffuse = base_diffuse[pidx+1];
		} else {
			stack[0].StartDiffuse.Set(Color.X, Color.Y, Color.Z, Opacity);
			stack[0].EndDiffuse = stack[0].StartDiffuse;
		}

		stack[0].Rand = NoiseAmplitude;
		stack[0].Level = 0;

		for (; tos >= 0;) {
			if (stack[tos].Level == SubdivisionLevel) {
				// Generate point location and texture V coordinate
				xformed_subdiv_pts[sub_pidx] = stack[tos].StartPos;
				subdiv_tex_v[sub_pidx] = stack[tos].StartTexV;
				subdiv_diffuse[sub_pidx] = stack[tos].StartDiffuse;

				sub_pidx = sub_pidx + 1;

				// Pop
				tos--;
			} else {
				// Recurse down: pop existing entry and push two subdivided ones.
				if (freeze_random) {
					randvec.Set(randomize * oo_int_max, randomize * oo_int_max, randomize * oo_int_max);
				} else {
					randomizer.Get_Vector(randvec);
				}
				stack[tos + 1].StartPos = stack[tos].StartPos;
				stack[tos + 1].EndPos = (stack[tos].StartPos + stack[tos].EndPos) * 0.5f + randvec * stack[tos].Rand;
				stack[tos + 1].StartTexV = stack[tos].StartTexV;
				stack[tos + 1].EndTexV = (stack[tos].StartTexV + stack[tos].EndTexV) * 0.5f;
				stack[tos + 1].StartDiffuse = stack[tos].StartDiffuse;
				stack[tos + 1].EndDiffuse = (stack[tos].StartDiffuse + stack[tos].EndDiffuse) * 0.5f;
				stack[tos + 1].Rand = stack[tos].Rand * 0.5f;
				stack[tos + 1].Level = stack[tos].Level + 1;
				stack[tos].StartPos = stack[tos + 1].EndPos;
				// stack[tos].EndPos already has the right value
				stack[tos].StartTexV = stack[tos + 1].EndTexV;
				// stack[tos].EndTexV already has the right value
				stack[tos].Rand = stack[tos + 1].Rand;
				stack[tos].Level = stack[tos + 1].Level;
				tos++;
			}
		}
	}
	// Last point
	xformed_subdiv_pts[sub_pidx] = xformed_pts[point_cnt - 1];
	subdiv_tex_v[sub_pidx] = base_tex_v[point_cnt - 1];
	if (base_diffuse) {
		subdiv_diffuse[sub_pidx] = base_diffuse[point_cnt - 1];
	} else {
		subdiv_diffuse[sub_pidx].Set(Color.X, Color.Y, Color.Z, Opacity);
	}

	sub_pidx = sub_pidx + 1;

	// Output:
	*p_sub_point_cnt = sub_pidx;
}

// ?SegLineRendererClass::Scale present-unmatched
void SegLineRendererClass::Scale(float scale)
{
	Width *= scale;
	NoiseAmplitude *= scale;
	_BFME_Unknown_Member *= scale;
}

VertexFormatXYZDUV1 *SegLineRendererClass::getVertexBuffer(unsigned int number)
{
	// TODO: use a stl vector instead of our own array.
	if (number > m_vertexBufferSize)
	{
		unsigned int numberToAlloc = number + (number >> 1);
		VertexFormatXYZDUV1 *oldBuffer = m_vertexBuffer;
		delete [] oldBuffer;
		m_vertexBuffer = W3DNEWARRAY VertexFormatXYZDUV1[numberToAlloc];
		m_vertexBufferSize = numberToAlloc;
	}

	return m_vertexBuffer;
}
