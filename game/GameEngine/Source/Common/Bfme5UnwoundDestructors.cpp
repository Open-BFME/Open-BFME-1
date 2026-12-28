// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /DBFME_STLP_NODE_ALLOC /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/stlp_nodealloc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad
// stlport

#define _STLP_NO_EXCEPTIONS 1
#define __PLACEMENT_VEC_NEW_INLINE
#define _STLP_EXPOSE_GLOBALS_IMPLEMENTATION 1
#include "PreRTS.h"
#include <vector>

namespace _STL
{
template <> vector<ICoord2D>::~vector();
}

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?IsLoading@Xfer@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?value@Rva009D9BF0True@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?IsCRC@Xfer@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?IsLightCRC@Xfer@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?append@Rva009D9C70@@QAEHPBD@Z" )() throw( ... );
extern "C" void __identifier( "?closeTag@Gen009D9AD0@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?body@Rva009D90C0Body@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?SkipBadBlock@Xfer@@UAEXAAVSnapshot@@I@Z" )() throw( ... );
extern "C" void __identifier( "?XferRawBytes@XferSaveAsText@@QAEPAV1@PBXI@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeEmit@Gen009D9360@@QAEPAV1@PBUBfmeByteValue@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeEmit@Gen009D93A0@@QAEPAV1@PBI@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeAttachAlways@Gen009D6E10@@QAEPAV1@PAVBfmePeer@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeEmit@Gen009D9950@@QAEPAV1@PBUBfmeRGBAColorInt@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeEmit@Gen009D9900@@QAEPAV1@PBUBfmeRGBAColorReal@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeEmit@Gen009D98B0@@QAEPAV1@PBUBfmeRGBColor@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeEmit@Gen009D9870@@QAEPAV1@PBUBfmeRealRange@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeEmit@Gen009D9830@@QAEPAV1@PBUBfmeIRegion2D@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeEmit@Gen009D97E0@@QAEPAV1@PBUBfmeRegion2D@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeEmit@Gen009D97A0@@QAEPAV1@PBUBfmeICoord2D@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeEmit@Gen009D9760@@QAEPAV1@PBUBfmeCoord2D@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeEmit@Gen009D9710@@QAEPAV1@PBUBfmeIRegion3D@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeEmit@Gen009D96B0@@QAEPAV1@PBUBfmeRegion3D@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeEmit@Gen009D9670@@QAEPAV1@PBUBfmeICoord3D@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeEmit@Gen009D9620@@QAEPAV1@PBUBfmeCoord3D@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeEmit@Gen009D9A80@@QAEPAV1@PAUBfmeUnicodeString@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeEmit@Gen009D9A30@@QAEPAV1@PAUBfmeAsciiString@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeEmit@Gen009D95E0@@QAEPAV1@PBM@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeEmit@Gen009D94E0@@QAEPAV1@PB_J@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeEmit@Gen009D9520@@QAEPAV1@PBI@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeEmit@Gen009D94A0@@QAEPAV1@PBH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeEmit@Gen009D95A0@@QAEPAV1@PBG@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeEmit@Gen009D9560@@QAEPAV1@PBF@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeEmit@Gen009D9420@@QAEPAV1@PBE@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeEmit@Gen009D93E0@@QAEPAV1@PBC@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeEmit@Gen009D9460@@QAEPAV1@PBE@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeEmit@Gen009D9990@@QAEPAV1@PBDPBXI@Z" )() throw( ... );
extern "C" void __identifier( "?body@Rva009D9100@@QAEXHHH@Z" )() throw( ... );
extern "C" void __identifier( "?do_date_order@?$time_get@DV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@MBE?AW4dateorder@time_base@2@XZ" )() throw( ... );
extern "C" void __identifier( "?do_get_time@?$time_get@DV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@MBE?AV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@2@V32@0AAVios_base@2@AAHPAUtm@@@Z" )() throw( ... );
extern "C" void __identifier( "?do_get_date@?$time_get@DV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@MBE?AV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@2@V32@0AAVios_base@2@AAHPAUtm@@@Z" )() throw( ... );
extern "C" void __identifier( "?do_get_weekday@?$time_get@DV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@MBE?AV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@2@V32@0AAVios_base@2@AAHPAUtm@@@Z" )() throw( ... );
extern "C" void __identifier( "?do_get_monthname@?$time_get@DV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@MBE?AV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@2@V32@0AAVios_base@2@AAHPAUtm@@@Z" )() throw( ... );
extern "C" void __identifier( "?do_get_year@?$time_get@DV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@MBE?AV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@2@V32@0AAVios_base@2@AAHPAUtm@@@Z" )() throw( ... );
extern "C" void __identifier( "?do_put@?$time_put@DV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@MBE?AV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@2@V32@AAVios_base@2@DPBUtm@@DD@Z" )() throw( ... );
extern "C" void __identifier( "?do_date_order@?$time_get@GV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@MBE?AW4dateorder@time_base@2@XZ" )() throw( ... );
extern "C" void __identifier( "?do_get_time@?$time_get@GV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@MBE?AV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@2@V32@0AAVios_base@2@AAHPAUtm@@@Z" )() throw( ... );
extern "C" void __identifier( "?do_get_date@?$time_get@GV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@MBE?AV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@2@V32@0AAVios_base@2@AAHPAUtm@@@Z" )() throw( ... );
extern "C" void __identifier( "?do_get_weekday@?$time_get@GV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@MBE?AV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@2@V32@0AAVios_base@2@AAHPAUtm@@@Z" )() throw( ... );
extern "C" void __identifier( "?do_get_monthname@?$time_get@GV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@MBE?AV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@2@V32@0AAVios_base@2@AAHPAUtm@@@Z" )() throw( ... );
extern "C" void __identifier( "?do_get_year@?$time_get@GV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@MBE?AV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@2@V32@0AAVios_base@2@AAHPAUtm@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeMakeWB@BfmeOwnerWB@@QAEPAXPAX0000000@Z" )() throw( ... );

// The retail byte-vector teardown evaluates the capacity delta before testing
// the start pointer.  Keep that source-level order explicit; STLport's vector
// base destructor tests the pointer first and therefore emits a different
// schedule for these five one-byte buffers.
class BfmeDtorByteVector
{
public:
	~BfmeDtorByteVector(void)
	{
		unsigned char *start = m_start;
		size_t bytes = m_end_of_storage - m_start;
		if (start != 0) {
			_STL::allocator<unsigned char> allocator;
			allocator.deallocate(start, bytes);
		}
	}

private:
	unsigned char *m_start;
	unsigned char *m_finish;
	unsigned char *m_end_of_storage;
};

// Five destructors over a base whose own destructor folds in.
//
// Each body is empty in source. What it emits is a full unwind frame -- the
// -1 trylevel, the scope table, the linked fs:[0] record -- because the member
// at +0x0C has a destructor that must run if anything above throws; the state
// word going -1 to 0 is that member becoming live.
//
// The two vftable stores are the two destructors: the derived one on entry and
// the base one on exit, the latter inlined because the base destructor is
// defined in its own class body. Twelve bytes of base -- vptr plus two fields
// -- is what puts the member at +0x0C.


class BfmeDtorMemberA
{
public:
	~BfmeDtorMemberA(void);				// retail 0x00836300

private:
	_STL::vector<ICoord2D> m_vectors0[14];
	_STL::vector<ICoord2D> m_vectorsA8[24];
	_STL::vector<ICoord2D> m_vectors1C8[2];
	BfmeDtorByteVector m_vector1E0;
	BfmeDtorByteVector m_vector1EC;
	BfmeDtorByteVector m_vector1F8;
	BfmeDtorByteVector m_vector204;
	BfmeDtorByteVector m_vector210;
};

class BfmeDtorMemberB
{
public:
	~BfmeDtorMemberB(void);				// retail 0x0000B109

private:
	int m_bfmeValue;
};

template <int RetailCopy>
class BfmeDtorBase
{
public:
	virtual ~BfmeDtorBase(void) {}

private:
	int m_bfmeFields[2];					// +0x04
};

class Gen_00837480 : public BfmeDtorBase<0>
{
public:
	virtual ~Gen_00837480(void);

private:
	BfmeDtorMemberA m_bfmeMember;				// +0x0C
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( gen_00837480Slot01, Gen_00837480, "?do_date_order@?$time_get@DV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@MBE?AW4dateorder@time_base@2@XZ" )
	BFME_TABLE_SLOT( gen_00837480Slot02, Gen_00837480, "?do_get_time@?$time_get@DV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@MBE?AV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@2@V32@0AAVios_base@2@AAHPAUtm@@@Z" )
	BFME_TABLE_SLOT( gen_00837480Slot03, Gen_00837480, "?do_get_date@?$time_get@DV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@MBE?AV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@2@V32@0AAVios_base@2@AAHPAUtm@@@Z" )
	BFME_TABLE_SLOT( gen_00837480Slot04, Gen_00837480, "?do_get_weekday@?$time_get@DV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@MBE?AV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@2@V32@0AAVios_base@2@AAHPAUtm@@@Z" )
	BFME_TABLE_SLOT( gen_00837480Slot05, Gen_00837480, "?do_get_monthname@?$time_get@DV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@MBE?AV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@2@V32@0AAVios_base@2@AAHPAUtm@@@Z" )
	BFME_TABLE_SLOT( gen_00837480Slot06, Gen_00837480, "?do_get_year@?$time_get@DV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@MBE?AV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@2@V32@0AAVios_base@2@AAHPAUtm@@@Z" )
};

class Gen_008374F0 : public BfmeDtorBase<0>
{
public:
	virtual ~Gen_008374F0(void);

private:
	BfmeDtorMemberA m_bfmeMember;				// +0x0C
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( gen_008374F0Slot01, Gen_008374F0, "?do_put@?$time_put@DV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@MBE?AV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@2@V32@AAVios_base@2@DPBUtm@@DD@Z" )
};

class Gen_00837560 : public BfmeDtorBase<0>
{
public:
	virtual ~Gen_00837560(void);

private:
	BfmeDtorMemberA m_bfmeMember;				// +0x0C
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( gen_00837560Slot01, Gen_00837560, "?do_date_order@?$time_get@GV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@MBE?AW4dateorder@time_base@2@XZ" )
	BFME_TABLE_SLOT( gen_00837560Slot02, Gen_00837560, "?do_get_time@?$time_get@GV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@MBE?AV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@2@V32@0AAVios_base@2@AAHPAUtm@@@Z" )
	BFME_TABLE_SLOT( gen_00837560Slot03, Gen_00837560, "?do_get_date@?$time_get@GV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@MBE?AV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@2@V32@0AAVios_base@2@AAHPAUtm@@@Z" )
	BFME_TABLE_SLOT( gen_00837560Slot04, Gen_00837560, "?do_get_weekday@?$time_get@GV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@MBE?AV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@2@V32@0AAVios_base@2@AAHPAUtm@@@Z" )
	BFME_TABLE_SLOT( gen_00837560Slot05, Gen_00837560, "?do_get_monthname@?$time_get@GV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@MBE?AV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@2@V32@0AAVios_base@2@AAHPAUtm@@@Z" )
	BFME_TABLE_SLOT( gen_00837560Slot06, Gen_00837560, "?do_get_year@?$time_get@GV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@MBE?AV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@2@V32@0AAVios_base@2@AAHPAUtm@@@Z" )
};

class Gen_008375D0 : public BfmeDtorBase<0>
{
public:
	virtual ~Gen_008375D0(void);

private:
	BfmeDtorMemberA m_bfmeMember;				// +0x0C
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( gen_008375D0Slot01, Gen_008375D0, "?bfmeMakeWB@BfmeOwnerWB@@QAEPAXPAX0000000@Z" )
};

class Gen_009D9C00 : public BfmeDtorBase<1>
{
public:
	virtual ~Gen_009D9C00(void);
	Gen_009D9C00(void);

private:
	BfmeDtorMemberB m_bfmeMember;				// +0x0C
	unsigned int m_bfmeExtendedState[2];			// +0x10
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( gen_009D9C00Slot01, Gen_009D9C00, "?IsLoading@Xfer@@UBE_NXZ" )
	BFME_TABLE_SLOT( gen_009D9C00Slot02, Gen_009D9C00, "?value@Rva009D9BF0True@@QBE_NXZ" )
	BFME_TABLE_SLOT( gen_009D9C00Slot03, Gen_009D9C00, "?IsCRC@Xfer@@UBE_NXZ" )
	BFME_TABLE_SLOT( gen_009D9C00Slot04, Gen_009D9C00, "?IsLightCRC@Xfer@@UBE_NXZ" )
	BFME_TABLE_SLOT( gen_009D9C00Slot05, Gen_009D9C00, "?append@Rva009D9C70@@QAEHPBD@Z" )
	BFME_TABLE_SLOT( gen_009D9C00Slot06, Gen_009D9C00, "?closeTag@Gen009D9AD0@@UAEXXZ" )
	BFME_TABLE_SLOT( gen_009D9C00Slot07, Gen_009D9C00, "?body@Rva009D90C0Body@@QAEXH@Z" )
	BFME_TABLE_SLOT( gen_009D9C00Slot08, Gen_009D9C00, "?SkipBadBlock@Xfer@@UAEXAAVSnapshot@@I@Z" )
	BFME_TABLE_SLOT( gen_009D9C00Slot09, Gen_009D9C00, "?XferRawBytes@XferSaveAsText@@QAEPAV1@PBXI@Z" )
	BFME_TABLE_SLOT( gen_009D9C00Slot10, Gen_009D9C00, "?bfmeEmit@Gen009D9360@@QAEPAV1@PBUBfmeByteValue@@@Z" )
	BFME_TABLE_SLOT( gen_009D9C00Slot11, Gen_009D9C00, "?bfmeEmit@Gen009D93A0@@QAEPAV1@PBI@Z" )
	BFME_TABLE_SLOT( gen_009D9C00Slot12, Gen_009D9C00, "?bfmeAttachAlways@Gen009D6E10@@QAEPAV1@PAVBfmePeer@@@Z" )
	BFME_TABLE_SLOT( gen_009D9C00Slot13, Gen_009D9C00, "?bfmeEmit@Gen009D9950@@QAEPAV1@PBUBfmeRGBAColorInt@@@Z" )
	BFME_TABLE_SLOT( gen_009D9C00Slot14, Gen_009D9C00, "?bfmeEmit@Gen009D9900@@QAEPAV1@PBUBfmeRGBAColorReal@@@Z" )
	BFME_TABLE_SLOT( gen_009D9C00Slot15, Gen_009D9C00, "?bfmeEmit@Gen009D98B0@@QAEPAV1@PBUBfmeRGBColor@@@Z" )
	BFME_TABLE_SLOT( gen_009D9C00Slot16, Gen_009D9C00, "?bfmeEmit@Gen009D9870@@QAEPAV1@PBUBfmeRealRange@@@Z" )
	BFME_TABLE_SLOT( gen_009D9C00Slot17, Gen_009D9C00, "?bfmeEmit@Gen009D9830@@QAEPAV1@PBUBfmeIRegion2D@@@Z" )
	BFME_TABLE_SLOT( gen_009D9C00Slot18, Gen_009D9C00, "?bfmeEmit@Gen009D97E0@@QAEPAV1@PBUBfmeRegion2D@@@Z" )
	BFME_TABLE_SLOT( gen_009D9C00Slot19, Gen_009D9C00, "?bfmeEmit@Gen009D97A0@@QAEPAV1@PBUBfmeICoord2D@@@Z" )
	BFME_TABLE_SLOT( gen_009D9C00Slot20, Gen_009D9C00, "?bfmeEmit@Gen009D9760@@QAEPAV1@PBUBfmeCoord2D@@@Z" )
	BFME_TABLE_SLOT( gen_009D9C00Slot21, Gen_009D9C00, "?bfmeEmit@Gen009D9710@@QAEPAV1@PBUBfmeIRegion3D@@@Z" )
	BFME_TABLE_SLOT( gen_009D9C00Slot22, Gen_009D9C00, "?bfmeEmit@Gen009D96B0@@QAEPAV1@PBUBfmeRegion3D@@@Z" )
	BFME_TABLE_SLOT( gen_009D9C00Slot23, Gen_009D9C00, "?bfmeEmit@Gen009D9670@@QAEPAV1@PBUBfmeICoord3D@@@Z" )
	BFME_TABLE_SLOT( gen_009D9C00Slot24, Gen_009D9C00, "?bfmeEmit@Gen009D9620@@QAEPAV1@PBUBfmeCoord3D@@@Z" )
	BFME_TABLE_SLOT( gen_009D9C00Slot25, Gen_009D9C00, "?bfmeEmit@Gen009D9A80@@QAEPAV1@PAUBfmeUnicodeString@@@Z" )
	BFME_TABLE_SLOT( gen_009D9C00Slot26, Gen_009D9C00, "?bfmeEmit@Gen009D9A30@@QAEPAV1@PAUBfmeAsciiString@@@Z" )
	BFME_TABLE_SLOT( gen_009D9C00Slot27, Gen_009D9C00, "?bfmeEmit@Gen009D95E0@@QAEPAV1@PBM@Z" )
	BFME_TABLE_SLOT( gen_009D9C00Slot28, Gen_009D9C00, "?bfmeEmit@Gen009D94E0@@QAEPAV1@PB_J@Z" )
	BFME_TABLE_SLOT( gen_009D9C00Slot29, Gen_009D9C00, "?bfmeEmit@Gen009D9520@@QAEPAV1@PBI@Z" )
	BFME_TABLE_SLOT( gen_009D9C00Slot30, Gen_009D9C00, "?bfmeEmit@Gen009D94A0@@QAEPAV1@PBH@Z" )
	BFME_TABLE_SLOT( gen_009D9C00Slot31, Gen_009D9C00, "?bfmeEmit@Gen009D95A0@@QAEPAV1@PBG@Z" )
	BFME_TABLE_SLOT( gen_009D9C00Slot32, Gen_009D9C00, "?bfmeEmit@Gen009D9560@@QAEPAV1@PBF@Z" )
	BFME_TABLE_SLOT( gen_009D9C00Slot33, Gen_009D9C00, "?bfmeEmit@Gen009D9420@@QAEPAV1@PBE@Z" )
	BFME_TABLE_SLOT( gen_009D9C00Slot34, Gen_009D9C00, "?bfmeEmit@Gen009D93E0@@QAEPAV1@PBC@Z" )
	BFME_TABLE_SLOT( gen_009D9C00Slot35, Gen_009D9C00, "?bfmeEmit@Gen009D9460@@QAEPAV1@PBE@Z" )
	BFME_TABLE_SLOT( gen_009D9C00Slot36, Gen_009D9C00, "?bfmeEmit@Gen009D9990@@QAEPAV1@PBDPBXI@Z" )
	BFME_TABLE_SLOT( gen_009D9C00Slot37, Gen_009D9C00, "?body@Rva009D9100@@QAEXHHH@Z" )
};

BfmeDtorMemberA::~BfmeDtorMemberA(void)
{
}

// ??1Gen_00837480@@UAE@XZ
Gen_00837480::~Gen_00837480(void)
{
}

void DeleteGen00837480(Gen_00837480 *value)
{
	delete value;
}

// ??1Gen_008374F0@@UAE@XZ
Gen_008374F0::~Gen_008374F0(void)
{
}

void DeleteGen008374F0(Gen_008374F0 *value)
{
	delete value;
}

// ??1Gen_00837560@@UAE@XZ
Gen_00837560::~Gen_00837560(void)
{
}

void DeleteGen00837560(Gen_00837560 *value)
{
	delete value;
}

// ??1Gen_008375D0@@UAE@XZ
Gen_008375D0::~Gen_008375D0(void)
{
}

void DeleteGen008375D0(Gen_008375D0 *value)
{
	delete value;
}

// ??0Gen_009D9C00@@QAE@XZ
Gen_009D9C00::Gen_009D9C00(void)
{
	unsigned int *fields = reinterpret_cast<unsigned int *>(this);
	reinterpret_cast<unsigned char *>(this)[4] = 0;
	fields[2] = 0;
	fields[3] = 0;
	fields[4] = 0;
	fields[5] = 0;
}

// ??1Gen_009D9C00@@UAE@XZ
Gen_009D9C00::~Gen_009D9C00(void)
{
}

void DeleteGen009D9C00(Gen_009D9C00 *value)
{
	delete value;
}
