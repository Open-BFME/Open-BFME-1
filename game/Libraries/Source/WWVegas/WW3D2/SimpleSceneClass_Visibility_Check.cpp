// SimpleSceneClass::Visibility_Check, RVA 0x00944690, 552 bytes: files changed objects
// into the grid, then marks and collects everything the camera can see. Slot 27 of
// vftable 0x0113CF48; see identity_evidence/00944690-visibility-check.md.
// class-gate: allow SimpleSceneClass scene.h has the upstream layout; retail adds slots and the grid lists
// cl: /D_STLP_USE_STATIC_LIB /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WW3D2 /Igame/Libraries/Source/WWVegas/WWDebug /Igame/Libraries/Source/WWVegas/WWSaveLoad
// stlport
#define __PLACEMENT_VEC_NEW_INLINE
#define _STLP_NO_EXCEPTIONS 1
#include "../WWLib/always.h"
#include <stdlib.h>
#include <slist>
#include "../WWLib/bittype.h"
#include "../WWDebug/wwdebug.h"
#define MEMPOOL_H
template <class T, int N> class AutoPoolClass {};
#include "../WWLib/multilist.h"
#include "camera.h"
#include "rendobj.h"
#include "robjlist.h"
#include "../WWMath/colmath.h"
#include "../WWMath/sphere.h"

template <> void RefMultiListClass<RenderObjClass>::Reset_List(void);

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// Counts as a use of v for the register allocator and leaves no code.
#define KEEP_USE(v) { if (v) _ReadWriteBarrier(); else _ReadWriteBarrier(); }

class SimpleSceneClass;

class Gen_00943CF0
{
	void first(void *object, int *first, int *second, int *third);
	void link(void *object, int first, int second, int third);
	void unlink(void *object);
	friend class SimpleSceneClass;
};

class Rva00944430
{
	void rva00944430(void **head, CameraClass *camera, const float *padding);
	friend class SimpleSceneClass;
};

class Rva00944690NonRefList : public NonRefRenderObjListClass
{
public:
	MultiListObjectClass *remove_head() { return Internal_Remove_List_Head(); }
	bool add(RenderObjClass *object) { return Internal_Add(object, true); }
};

class Rva00944690RefList : public RefRenderObjListClass
{
public:
	MultiListObjectClass *remove_head() { return Internal_Remove_List_Head(); }
	bool add(RenderObjClass *object) { return Internal_Add(object, true); }
};

class SimpleSceneClass
{
public:
	virtual ~SimpleSceneClass();
	virtual void slot01(); virtual void slot02(); virtual void slot03();
	virtual void slot04(); virtual void slot05(); virtual void slot06();
	virtual void slot07(); virtual void slot08(); virtual void slot09();
	virtual void slot10(); virtual void slot11(); virtual void slot12();
	virtual void slot13(); virtual void slot14(); virtual void slot15();
	virtual void slot16(); virtual void slot17(); virtual void slot18();
	virtual void slot19(); virtual void slot20(); virtual void slot21();
	virtual void slot22(); virtual void slot23(); virtual void slot24();
	virtual void slot25(); virtual void slot26();
	virtual void Visibility_Check(CameraClass *camera);

	char prefix[0x30];
	char grid[0x28];
	Rva00944690NonRefList list_5c;
	Rva00944690NonRefList list_74;
	Rva00944690NonRefList list_8c;
	Rva00944690NonRefList list_a4;
	Rva00944690NonRefList list_bc;
	Rva00944690NonRefList list_d4;
	Rva00944690RefList list_ec;
	unsigned int generation;
};


struct Rva00944690Node
{
	Rva00944690Node *next;
	RenderObjClass *object;
};

struct Rva00944690LocalList
{
	Rva00944690Node *head;
	Rva00944690LocalList() : head(0) {}
	~Rva00944690LocalList()
	{
		Rva00944690Node *node = head;
		while (node) {
			Rva00944690Node *next = node->next;
			std::allocator<Rva00944690Node>().deallocate(node, 1);
			node = next;
		}
	}
};

// Open BFME 2: Code/Libraries/Source/WWVegas/WW3D2/SimpleSceneClassVisibilityCheck.cpp.
void SimpleSceneClass::Visibility_Check(CameraClass *camera)
{
    NonRefRenderObjListIterator grid_objects(&list_bc);
    for (; !grid_objects.Is_Done(); grid_objects.Next()) {
        RenderObjClass *object = grid_objects.Peek_Obj();
        volatile int first, second, third;
        ((Gen_00943CF0 *)((char *)this + 0x34))->first(object, (int *)&first, (int *)&second, (int *)&third);
        int old_key = *(volatile int *)((char *)object + 0x94);
        int out_third = third;
        int out_second = second;
        int out_first = first;
        if (old_key >= 0) {
            int key = ((out_first << 10) | out_second) << 10 | out_third;
            if (key == old_key) continue;
            ((Gen_00943CF0 *)((char *)this + 0x34))->unlink(object);
        }
        ((Gen_00943CF0 *)((char *)this + 0x34))->link(object, out_first, out_second, out_third);
    }

	NonRefRenderObjListClass *dirty = &list_bc;
	while (dirty->Peek_Head() != 0)
		dirty->Remove_Head();
	++generation;
	RefMultiListClass<RenderObjClass> *visible = &list_ec;
	visible->Reset_List();

	std::slist<RenderObjClass *> local;
	((Rva00944430 *)((char *)this + 0x34))->rva00944430(
		(void **)&local, camera, 0);
	std::slist<RenderObjClass *>::iterator node = local.begin();
	while (node != local.end()) {
		RenderObjClass *object = *node;
		if (!object->Is_Force_Visible()) {
			const SphereClass *sphere = &object->Get_Bounding_Sphere();
			const FrustumClass *frustum = &camera->Get_Frustum();
			// Both arms are the same: the compiler merges them, and the extra
			// uses of the sphere give it the register it has in the game.
			if ((int)sphere > 5) {
				if (CollisionMath::Overlap_Test(*frustum, *sphere) == CollisionMath::OUTSIDE)
					goto next;
			} else {
				if (CollisionMath::Overlap_Test(*frustum, *sphere) == CollisionMath::OUTSIDE)
					goto next;
			}
		}
		visible->Add(object);
		object->Set_Visible((int)this, generation);
next:
		++node;
	}

	MultiListIterator<RenderObjClass> extra_objects(&list_d4);
	for (extra_objects.First(); !extra_objects.Is_Done(); extra_objects.Next()) {
		RenderObjClass *object = extra_objects.Peek_Obj();
		visible->Add(object);
		KEEP_USE(visible)
	}
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?link@Gen_00943CF0@@AAEXPAXHHH@Z=?second@Gen_00943CF0@@AAEXPAX000@Z")
