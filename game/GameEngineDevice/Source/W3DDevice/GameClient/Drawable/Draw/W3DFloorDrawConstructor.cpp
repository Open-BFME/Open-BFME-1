// cl: /DNDEBUG /MD /EHsc

// W3DFloorDraw's constructor, retail 0x007517A0.
//
// The base constructor it calls through ILT 0x00039770 is 0x007592C0, the
// matched W3DPropDraw constructor. ilt_oracle confirms
// ??0W3DPropDraw@@QAE@PAVThing@@PBVModuleData@@@Z at that slot exactly and
// contradicts the stand-in base name this file used before; BFME2-Rebuild's
// W3DFloorDraw.h derives W3DFloorDraw from W3DPropDraw as well.
//
// What the bytes do fix: the base runs to +0x10, the flag W3DFloorDraw adds
// sits there, and it is set from a byte at +0x0E of the module data - which the
// base left at this+0x04. Retail zeroes the flag first and only overwrites it
// on the true side, which is a member-init plus an `if', not an assignment of
// the module-data byte.
//
// Slot zero of the table this constructor installs (0x00D22220) is the
// protected scalar deleting destructor 0x00751A40, the only virtual this view
// declares.

class Thing;
class ModuleData;

// Only the one field this constructor reads.
struct W3DFloorDrawModuleData
{
	unsigned char m_unmodelled_00[0x0E];
	bool m_unmodelled_0E;					// +0x0E
};

class W3DPropDraw
{
public:
	W3DPropDraw( Thing *thing, const ModuleData *moduleData );

protected:
	virtual ~W3DPropDraw();

	const ModuleData *m_moduleData;			// +0x04

private:
	unsigned char m_unmodelled_08[8];
};

class W3DFloorDraw : public W3DPropDraw
{
public:
	W3DFloorDraw( Thing *thing, const ModuleData *moduleData );

protected:
	virtual ~W3DFloorDraw();

private:
	bool m_unmodelled_10;					// +0x10
};

W3DFloorDraw::W3DFloorDraw( Thing *thing, const ModuleData *moduleData )
	: W3DPropDraw( thing, moduleData ), m_unmodelled_10( false )
{
	if( ((const W3DFloorDrawModuleData *)m_moduleData)->m_unmodelled_0E )
		m_unmodelled_10 = true;
}
