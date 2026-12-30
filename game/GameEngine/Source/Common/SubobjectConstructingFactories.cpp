// One hundred and one allocating factories in two sizes -- sixty 33-byte
// bodies and forty-one 39-byte bodies -- that allocate a fixed-size block,
// construct a subobject inside it from the single argument, and return the
// block.
//
// 33 bytes, 0x18 allocated, subobject at +0x10:
//
//     push esi / push 0x18 / call allocate / mov esi,eax / mov eax,[esp+0xC]
//     push eax / lea ecx,[esi+0x10] / push ecx / call <REL32> / add esp,0xC
//     mov eax,esi / pop esi / ret 4
//
// 39 bytes, 0xC allocated, first dword zeroed, subobject at +4:
//
//     push esi / push 0xC / call allocate / mov esi,eax / mov eax,[esp+0xC]
//     push eax / lea ecx,[esi+4] / push ecx / mov dword ptr [esi],0
//     call <REL32> / add esp,0xC / mov eax,esi / pop esi / ret 4
//
// WHAT THE BYTES SHOW.  0x0082E540 is already matched as
// __node_alloc<true, 0>::_M_allocate and is called DIRECTLY, not through a thunk.  The
// single `add esp,0xC` after the second call retires all three pushes at once
// -- the allocation size and the second call's two arguments -- so both calls
// are __cdecl and the second takes exactly two dwords: the address of the
// subobject and the incoming argument.  `ret 4` with ecx never read is one
// stack argument and no `this`.
//
// The 39-byte shape differs only by the block size, the subobject offset and
// one `mov dword ptr [esi],0` scheduled between the argument pushes and the
// call -- a leading pointer field explicitly set null before the subobject is
// built.
//
// THE ONLY AXIS IS THE REL32 TARGET.  Sixty distinct callees in the 33-byte
// shape and forty-one in the 39-byte shape; four callees are shared between the
// two shapes, which is consistent with one constructor helper being reachable
// from two differently-shaped owners.  Every other byte is identical within a
// shape.
//
// IDENTITY IS NOT RECOVERED.  The block layouts here carry only what the bytes
// witness: a total size, an offset, and (in the 39-byte shape) a leading
// pointer that is nulled.  The subobject is opaque -- nothing in these bodies
// reads it.  Names are address-derived and the callee pins are additive.

// 0x0082E540 is STLport's private _STL::__node_alloc<true, 0>::_M_allocate;
// this TU-local helper reaches it under its real name.
namespace _STL
{
	static void *nodePoolAllocate( unsigned int bytes );
	template <bool __threads, int __inst>
	class __node_alloc
	{
		friend void *nodePoolAllocate( unsigned int );
		static void *__cdecl _M_allocate( unsigned int __n );
	};
	static inline void *nodePoolAllocate( unsigned int bytes ) { return __node_alloc<true, 0>::_M_allocate( bytes ); }
}

// 0x18 total, opaque subobject at +0x10.
struct AllocatedBlock18
{
	char m_leading[ 0x10 ];
	char m_subobject[ 8 ];
};

// 0xC total, nulled pointer at +0, opaque subobject at +4.
struct AllocatedBlockC
{
	void *m_head;
	char m_subobject[ 8 ];
};

#define BFME_SUBOBJECT_CTOR( ADDR )                                           \
	void __cdecl gen##ADDR( void *subobject, void *source );

#define BFME_BLOCK18_FACTORY( NAME, CALLEE )                                  \
	AllocatedBlock18 * __stdcall NAME( void *source );                        \
	AllocatedBlock18 * __stdcall NAME( void *source )                         \
	{                                                                         \
		AllocatedBlock18 *block = (AllocatedBlock18 *)                        \
			_STL::nodePoolAllocate( sizeof( AllocatedBlock18 ) );        \
		CALLEE( block->m_subobject, source );                                 \
		return block;                                                         \
	}

#define BFME_BLOCKC_FACTORY( NAME, CALLEE )                                   \
	AllocatedBlockC * __stdcall NAME( void *source );                         \
	AllocatedBlockC * __stdcall NAME( void *source )                          \
	{                                                                         \
		AllocatedBlockC *block = (AllocatedBlockC *)                          \
			_STL::nodePoolAllocate( sizeof( AllocatedBlockC ) );         \
		block->m_head = 0;                                                    \
		CALLEE( block->m_subobject, source );                                 \
		return block;                                                         \
	}


BFME_SUBOBJECT_CTOR( 00062900 )
BFME_SUBOBJECT_CTOR( 00072390 )
BFME_SUBOBJECT_CTOR( 000723B0 )
BFME_SUBOBJECT_CTOR( 0007CD50 )
BFME_SUBOBJECT_CTOR( 00080E00 )
BFME_SUBOBJECT_CTOR( 0008F6D0 )
BFME_SUBOBJECT_CTOR( 000933C0 )
BFME_SUBOBJECT_CTOR( 000A0C20 )
BFME_SUBOBJECT_CTOR( 000A36F0 )
BFME_SUBOBJECT_CTOR( 000A9EA0 )
BFME_SUBOBJECT_CTOR( 000B86B0 )
BFME_SUBOBJECT_CTOR( 000CD380 )
BFME_SUBOBJECT_CTOR( 000CD3A0 )
BFME_SUBOBJECT_CTOR( 000CD4C0 )
BFME_SUBOBJECT_CTOR( 000CD4E0 )
BFME_SUBOBJECT_CTOR( 000D14F0 )
BFME_SUBOBJECT_CTOR( 000D1570 )
BFME_SUBOBJECT_CTOR( 000E7140 )
BFME_SUBOBJECT_CTOR( 000E91E0 )
BFME_SUBOBJECT_CTOR( 000EEFA0 )
BFME_SUBOBJECT_CTOR( 001344A0 )
BFME_SUBOBJECT_CTOR( 001344C0 )
BFME_SUBOBJECT_CTOR( 001344E0 )
BFME_SUBOBJECT_CTOR( 00134DF0 )
BFME_SUBOBJECT_CTOR( 00135030 )
BFME_SUBOBJECT_CTOR( 001A6F30 )
BFME_SUBOBJECT_CTOR( 001B6050 )
BFME_SUBOBJECT_CTOR( 00222520 )
BFME_SUBOBJECT_CTOR( 00222570 )
BFME_SUBOBJECT_CTOR( 00222590 )
BFME_SUBOBJECT_CTOR( 002233E0 )
BFME_SUBOBJECT_CTOR( 0037B0B0 )
BFME_SUBOBJECT_CTOR( 00381F80 )
BFME_SUBOBJECT_CTOR( 00385E30 )
BFME_SUBOBJECT_CTOR( 003885B0 )
BFME_SUBOBJECT_CTOR( 00388630 )
BFME_SUBOBJECT_CTOR( 003B9090 )
BFME_SUBOBJECT_CTOR( 003DAB10 )
BFME_SUBOBJECT_CTOR( 003DAB30 )
BFME_SUBOBJECT_CTOR( 003FE700 )
BFME_SUBOBJECT_CTOR( 003FE720 )
BFME_SUBOBJECT_CTOR( 0040A240 )
BFME_SUBOBJECT_CTOR( 00423E00 )
BFME_SUBOBJECT_CTOR( 00423E90 )
BFME_SUBOBJECT_CTOR( 0042F520 )
BFME_SUBOBJECT_CTOR( 00442C20 )
BFME_SUBOBJECT_CTOR( 004490E0 )
BFME_SUBOBJECT_CTOR( 0044D660 )
BFME_SUBOBJECT_CTOR( 0045F740 )
BFME_SUBOBJECT_CTOR( 0045F8F0 )
BFME_SUBOBJECT_CTOR( 004603F0 )
BFME_SUBOBJECT_CTOR( 00467BC0 )
BFME_SUBOBJECT_CTOR( 00467C40 )
BFME_SUBOBJECT_CTOR( 00469840 )
BFME_SUBOBJECT_CTOR( 0046A6E0 )
BFME_SUBOBJECT_CTOR( 0046A7F0 )
BFME_SUBOBJECT_CTOR( 00473B00 )
BFME_SUBOBJECT_CTOR( 004741D0 )
BFME_SUBOBJECT_CTOR( 00474240 )
BFME_SUBOBJECT_CTOR( 00489AF0 )
BFME_SUBOBJECT_CTOR( 00494890 )
BFME_SUBOBJECT_CTOR( 004980F0 )
BFME_SUBOBJECT_CTOR( 004A6980 )
BFME_SUBOBJECT_CTOR( 004B05A0 )
BFME_SUBOBJECT_CTOR( 004E3130 )
BFME_SUBOBJECT_CTOR( 0054D970 )
BFME_SUBOBJECT_CTOR( 00585BD0 )
BFME_SUBOBJECT_CTOR( 0058D640 )
BFME_SUBOBJECT_CTOR( 005A7CD0 )
BFME_SUBOBJECT_CTOR( 005B7670 )
BFME_SUBOBJECT_CTOR( 005C4B80 )
BFME_SUBOBJECT_CTOR( 005D2240 )
BFME_SUBOBJECT_CTOR( 0060FD10 )
BFME_SUBOBJECT_CTOR( 0060FE30 )
BFME_SUBOBJECT_CTOR( 00610BC0 )
BFME_SUBOBJECT_CTOR( 00610C40 )
BFME_SUBOBJECT_CTOR( 00631290 )
BFME_SUBOBJECT_CTOR( 00644760 )
BFME_SUBOBJECT_CTOR( 00652930 )
BFME_SUBOBJECT_CTOR( 00665260 )
BFME_SUBOBJECT_CTOR( 00666FF0 )
BFME_SUBOBJECT_CTOR( 0068F900 )
BFME_SUBOBJECT_CTOR( 00692480 )
BFME_SUBOBJECT_CTOR( 00692510 )
BFME_SUBOBJECT_CTOR( 0069CB60 )
BFME_SUBOBJECT_CTOR( 0069CB80 )
BFME_SUBOBJECT_CTOR( 0069CBA0 )
BFME_SUBOBJECT_CTOR( 0069CD90 )
BFME_SUBOBJECT_CTOR( 006A1550 )
BFME_SUBOBJECT_CTOR( 006A15D0 )
BFME_SUBOBJECT_CTOR( 007850E0 )
BFME_SUBOBJECT_CTOR( 00785100 )
BFME_SUBOBJECT_CTOR( 00852240 )
BFME_SUBOBJECT_CTOR( 0094C690 )
BFME_SUBOBJECT_CTOR( 009A3520 )
BFME_SUBOBJECT_CTOR( 009D73D0 )
BFME_SUBOBJECT_CTOR( 009ED790 )

BFME_BLOCK18_FACTORY( Rva00062E70Create, gen00062900 )
BFME_BLOCK18_FACTORY( Rva00075B10Create, gen00072390 )
BFME_BLOCK18_FACTORY( Rva00075B40Create, gen000723B0 )
BFME_BLOCK18_FACTORY( Rva0007D2A0Create, gen0007CD50 )
BFME_BLOCK18_FACTORY( Rva00080F10Create, gen00080E00 )
BFME_BLOCK18_FACTORY( Rva00093540Create, gen000933C0 )
BFME_BLOCK18_FACTORY( Rva000A0E90Create, gen000A0C20 )
BFME_BLOCK18_FACTORY( Rva000A3B90Create, gen000A36F0 )
BFME_BLOCK18_FACTORY( Rva000AA260Create, gen000A9EA0 )
BFME_BLOCK18_FACTORY( Rva000CF9A0Create, gen000CD4C0 )
BFME_BLOCK18_FACTORY( Rva000CF9D0Create, gen000CD4E0 )
BFME_BLOCK18_FACTORY( Rva000E73B0Create, gen000E7140 )
BFME_BLOCK18_FACTORY( Rva000E94C0Create, gen000E91E0 )
BFME_BLOCK18_FACTORY( Rva00134E90Create, gen001344A0 )
BFME_BLOCK18_FACTORY( Rva00134EC0Create, gen001344C0 )
BFME_BLOCK18_FACTORY( Rva00134EF0Create, gen001344E0 )
BFME_BLOCK18_FACTORY( Rva00135990Create, gen00135030 )
BFME_BLOCK18_FACTORY( Rva001A8780Create, gen001A6F30 )
BFME_BLOCK18_FACTORY( Rva001B68F0Create, gen001B6050 )
BFME_BLOCK18_FACTORY( Rva00223320Create, gen00222520 )
BFME_BLOCK18_FACTORY( Rva00223380Create, gen00222570 )
BFME_BLOCK18_FACTORY( Rva002233B0Create, gen00222590 )
BFME_BLOCK18_FACTORY( Rva002242E0Create, gen002233E0 )
BFME_BLOCK18_FACTORY( Rva0033D4B0Create, gen000EEFA0 )
BFME_BLOCK18_FACTORY( Rva0033D4E0Create, gen000D1570 )
BFME_BLOCK18_FACTORY( Rva0037B430Create, gen0037B0B0 )
BFME_BLOCK18_FACTORY( Rva003B95B0Create, gen003B9090 )
BFME_BLOCK18_FACTORY( Rva003DB460Create, gen003DAB10 )
BFME_BLOCK18_FACTORY( Rva003DB490Create, gen003DAB30 )
BFME_BLOCK18_FACTORY( Rva003FEA90Create, gen003FE700 )
BFME_BLOCK18_FACTORY( Rva003FEAC0Create, gen003FE720 )
BFME_BLOCK18_FACTORY( Rva0040A760Create, gen0040A240 )
BFME_BLOCK18_FACTORY( Rva00424040Create, gen00423E90 )
BFME_BLOCK18_FACTORY( Rva00443EC0Create, gen00442C20 )
BFME_BLOCK18_FACTORY( Rva00449760Create, gen004490E0 )
BFME_BLOCK18_FACTORY( Rva0044D760Create, gen0044D660 )
BFME_BLOCK18_FACTORY( Rva004604E0Create, gen0045F8F0 )
BFME_BLOCK18_FACTORY( Rva004741A0Create, gen00473B00 )
BFME_BLOCK18_FACTORY( Rva00474790Create, gen004741D0 )
BFME_BLOCK18_FACTORY( Rva004747C0Create, gen00474240 )
BFME_BLOCK18_FACTORY( Rva004A6AC0Create, gen004A6980 )
BFME_BLOCK18_FACTORY( Rva004B0820Create, gen004B05A0 )
BFME_BLOCK18_FACTORY( Rva004E4760Create, gen004E3130 )
BFME_BLOCK18_FACTORY( Rva0054E530Create, gen0054D970 )
BFME_BLOCK18_FACTORY( Rva00586330Create, gen00585BD0 )
BFME_BLOCK18_FACTORY( Rva0058FD30Create, gen0058D640 )
BFME_BLOCK18_FACTORY( Rva005C63D0Create, gen000D14F0 )
BFME_BLOCK18_FACTORY( Rva005D27E0Create, gen005D2240 )
BFME_BLOCK18_FACTORY( Rva00610CF0Create, gen0060FE30 )
BFME_BLOCK18_FACTORY( Rva00631E80Create, gen00631290 )
BFME_BLOCK18_FACTORY( Rva006452A0Create, gen00644760 )
BFME_BLOCK18_FACTORY( Rva006530B0Create, gen00652930 )
BFME_BLOCK18_FACTORY( Rva00666FC0Create, gen00665260 )
BFME_BLOCK18_FACTORY( Rva00667EE0Create, gen00666FF0 )
BFME_BLOCK18_FACTORY( Rva0068F9B0Create, gen0068F900 )
BFME_BLOCK18_FACTORY( Rva00692B70Create, gen00692510 )
BFME_BLOCK18_FACTORY( Rva0069EF80Create, gen0069CD90 )
BFME_BLOCK18_FACTORY( Rva0094C8B0Create, gen0094C690 )
BFME_BLOCK18_FACTORY( Rva009A3930Create, gen009A3520 )
BFME_BLOCK18_FACTORY( Rva009ED7B0Create, gen009ED790 )

BFME_BLOCKC_FACTORY( Rva0008F750Create, gen0008F6D0 )
BFME_BLOCKC_FACTORY( Rva000B8770Create, gen000B86B0 )
BFME_BLOCKC_FACTORY( Rva000CF6A0Create, gen000CD380 )
BFME_BLOCKC_FACTORY( Rva000CF700Create, gen000CD3A0 )
BFME_BLOCKC_FACTORY( Rva000D3710Create, gen000D14F0 )
BFME_BLOCKC_FACTORY( Rva000D37B0Create, gen000D1570 )
BFME_BLOCKC_FACTORY( Rva000EFC50Create, gen000EEFA0 )
BFME_BLOCKC_FACTORY( Rva001357D0Create, gen00134DF0 )
BFME_BLOCKC_FACTORY( Rva00381FE0Create, gen00381F80 )
BFME_BLOCKC_FACTORY( Rva003877D0Create, gen00385E30 )
BFME_BLOCKC_FACTORY( Rva00389B00Create, gen003885B0 )
BFME_BLOCKC_FACTORY( Rva00389B60Create, gen00388630 )
BFME_BLOCKC_FACTORY( Rva00423FB0Create, gen00423E00 )
BFME_BLOCKC_FACTORY( Rva004308B0Create, gen0042F520 )
BFME_BLOCKC_FACTORY( Rva0045FD20Create, gen0045F740 )
BFME_BLOCKC_FACTORY( Rva004608B0Create, gen004603F0 )
BFME_BLOCKC_FACTORY( Rva00468800Create, gen00467BC0 )
BFME_BLOCKC_FACTORY( Rva004688A0Create, gen00467C40 )
BFME_BLOCKC_FACTORY( Rva0046A0D0Create, gen00469840 )
BFME_BLOCKC_FACTORY( Rva0046B160Create, gen0046A6E0 )
BFME_BLOCKC_FACTORY( Rva0046B220Create, gen0046A7F0 )
BFME_BLOCKC_FACTORY( Rva00489FA0Create, gen00489AF0 )
BFME_BLOCKC_FACTORY( Rva004949A0Create, gen00494890 )
BFME_BLOCKC_FACTORY( Rva00498390Create, gen004980F0 )
BFME_BLOCKC_FACTORY( Rva005A8090Create, gen005A7CD0 )
BFME_BLOCKC_FACTORY( Rva005B78F0Create, gen005B7670 )
BFME_BLOCKC_FACTORY( Rva005C5FE0Create, gen005C4B80 )
BFME_BLOCKC_FACTORY( Rva00610AC0Create, gen0060FD10 )
BFME_BLOCKC_FACTORY( Rva00611BE0Create, gen00610BC0 )
BFME_BLOCKC_FACTORY( Rva00611C40Create, gen00610C40 )
BFME_BLOCKC_FACTORY( Rva00692900Create, gen00692480 )
BFME_BLOCKC_FACTORY( Rva0069EC30Create, gen0069CB60 )
BFME_BLOCKC_FACTORY( Rva0069EC90Create, gen0069CB80 )
BFME_BLOCKC_FACTORY( Rva0069ECF0Create, gen0069CBA0 )
BFME_BLOCKC_FACTORY( Rva006A4D50Create, gen006A1550 )
BFME_BLOCKC_FACTORY( Rva006A4DC0Create, gen006A15D0 )
BFME_BLOCKC_FACTORY( Rva00785E40Create, gen007850E0 )
BFME_BLOCKC_FACTORY( Rva00785EC0Create, gen00785100 )
BFME_BLOCKC_FACTORY( Rva009D7600Create, gen009D73D0 )
BFME_BLOCKC_FACTORY( Rva009EDBB0Create, gen009ED790 )
