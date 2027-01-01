// ?method@Rva0016EE00@@QAE_NPAVCoord3D@@PAX@Z
// cl: /DNDEBUG /MD /Igame/Libraries/Source/WWVegas/WWMath
//
// Retail RVA 0x0016EE00, 669 bytes. The body returns with ret 8 at +0x29A,
// and INT3 padding starts at +0x29D.
//
// The byte-true AIAttackApproachTargetState::computePath body at 0x00182360
// calls ILT 0x0001041A with Coord3D* and Object*. Those arguments establish
// the ABI. The caller does not name the operation, so this body keeps the
// address-derived identity Rva0016EE00::method.
//
// The position pointer follows the destination X/Y copies. That source order
// reproduces retail's FLD destination Y before LEA object+0x38.
// Existing ILTs provide the query, path check, preparation, and adjustment
// calls. Object+0xBC and AI data+0xD0 remain address-derived field offsets.
#include <math.h>
#include "../../../../Libraries/Source/math/MathCoord3D.h"
inline Coord3D::Coord3D() {}
inline Coord3D::~Coord3D() {}
inline Coord3D::Coord3D(const Coord3D &p) {x=p.x;y=p.y;z=p.z;}
inline Coord3DBase &Coord3DBase::operator=(const Coord3DBase &p) {struct Raw {unsigned x,y,z;};*(Raw*)this=*(const Raw*)&p;return *this;}
inline Coord3D &Coord3D::operator=(const Coord3D &p) {Coord3DBase *base=this;*base=p;return *this;}
inline void Coord3D::set(const Coord3DBase *p) {x=p->x;y=p->y;z=p->z;}
static inline void subLocal(Coord3D &d, const Coord3DBase *p) {d.x-=p->x;d.y-=p->y;d.z-=p->z;}
static inline float getLength2DLocal(const Coord3D &d) {float a=d.x,b=d.y;return (float)sqrt(a*a+b*b);}
static inline float getLengthLocal(const Coord3D &d) {float a=d.x*d.x; a+=d.y*d.y;a+=d.z*d.z;return (float)sqrt(a);}
static inline float normalizeLocal(Coord3D &d) {float len=getLengthLocal(d);float inv=1.0f/len;d.x*=inv;d.y*=inv;d.z*=inv;return len;}
inline void Coord3D::scale(float s) {x*=s;y*=s;z*=s;}
__forceinline void Coord3D::normalize() {float len=(float)sqrt(x*x+y*y+z*z);if(len!=0.0f){float inv=1.0f/len;x*=inv;y*=inv;z*=inv;}}
class Receiver {};
extern void j_0003a391();
extern void j_0004a327();
extern void j_00011252();
extern void j_00027ffc();
template<class T> __forceinline T member(void (*raw)()) {union {void (*raw)(); T m;} u;u.raw=raw;return u.m;}
#define CALL(T,p,f) (((Receiver*)(p))->*member<T>(f))
typedef int (Receiver::*Query)();
typedef bool (Receiver::*Check)(void*,const Coord3D*,Coord3D*,int);
typedef unsigned (Receiver::*Prepare)(void*,void*,Coord3D*);
typedef bool (Receiver::*Adjust)(void*,void*,Coord3D*,const Coord3D*);
class AI {public: char pad0[12];void *pathfinder;char pad10[4];void *data;};
extern AI *TheAI;
class Rva0016EE00 {
public: bool method(Coord3D *destination, void *object);
};
bool Rva0016EE00::method(Coord3D *destination, void *object)
{
 if(CALL(Query,object,j_0003a391)()>1) return true;
 void *ai=*(void**)((char*)object+0x204);
 if(!ai) return false;
 Coord3D delta; delta.x=destination->x; delta.y=destination->y;
 const Coord3D *position=(Coord3D*)((char*)object+0x38);
 delta.z=destination->z; subLocal(delta, position); float distance=getLength2DLocal(delta);
 Coord3D direction;direction=*destination;
 Coord3D candidate=*destination;
 subLocal(direction, position);
 direction.z=0.0f;
 int count=-(int)(getLength2DLocal(direction)*-0.05f)-1;
 normalizeLocal(direction);
 direction.scale(20.0f);
 int i;
 for(i=0;i<count;++i) {
  subLocal(candidate, &direction);
  void *pathfinder=TheAI->pathfinder;
  if(CALL(Check,pathfinder,j_0004a327)(object,position,&candidate,0)) {
 float clearance=*(float*)((char*)TheAI->data+0xd0)+*(float*)((char*)object+0xbc);
 direction.normalize();
 direction.scale(clearance);
 subLocal(candidate, &direction);
 direction=*destination;
 subLocal(direction, &candidate);
 if(getLength2DLocal(direction)+20.0f>distance) return false;
 CALL(Prepare,TheAI->pathfinder,j_00011252)(object,(char*)ai+0x1a8,&candidate);
 CALL(Adjust,TheAI->pathfinder,j_00027ffc)(object,(char*)ai+0x1a8,&candidate,0);
 *destination=candidate;
 return true;
  }
 }
 return false;
}
