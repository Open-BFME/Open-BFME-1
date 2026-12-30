// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// Open-BFME: GeometryInfo five-argument constructor, retail 0x00100580.
//
// BFME's extended GeometryInfo layout is established by the exact default and
// copy constructors in this directory.  It owns shape and record vectors at
// +0x2C/+0x38 and cached extent fields at +0x44..+0x58.  The constructor's
// ordered volatile tail retains the source-visible write order while keeping
// the scaled height live on the x87 stack across the two preceding zero stores.

#include <vector>

#include "../../../Include/Common/ScalarTypes.h"


#include "../../../Include/Common/Enums/GeometryType.h"






#include "ascii_string.h"

struct GeometryShape
{
	int m_type;
	Real m_height;
	Real m_majorRadius;
	char m_unmodelled00c[0x0C];
	Real m_offsetZ;
	AsciiString m_name;
	Bool m_enabled;
	char m_unmodelled21[0x03];
};

struct GeometryRecord
{
	int m_first;
	int m_second;
	int m_third;
	AsciiString m_name;
};

// GeometryRecordVector.cpp owns the range erase used below.
extern template GeometryRecord *_STL::vector<GeometryRecord>::erase(
	GeometryRecord *, GeometryRecord *);

class Xfer;

class Snapshot
{
public:
	virtual ~Snapshot() {}
	virtual void LoadPostProcess() = 0;
	virtual const char *GetSnapshotName() = 0;
	virtual void DoXfer(Xfer &xfer) = 0;
};

extern const Real g_rva0107533C;

class GeometryInfo : public Snapshot
{
public:
	// ??1GeometryInfo@@UAE@XZ (0x000FFCA0) is emitted by the TUs that inline-destroy one.
	virtual ~GeometryInfo();

protected:
	virtual void LoadPostProcess();
	virtual const char *GetSnapshotName();

public:
	virtual void DoXfer(Xfer &xfer);

	GeometryInfo(GeometryType type, Bool isSmall, Real height,
		Real majorRadius, Real minorRadius);
	void set(GeometryType type, Bool isSmall, Real height,
		Real majorRadius, Real minorRadius);

private:
	Bool m_isSmall;
	int m_scalar08;
	int m_scalar0c;
	int m_scalar10;
	int m_scalar14;
	int m_scalar18;
	int m_scalar1c;
	int m_scalar20;
	int m_scalar24;
	int m_scalar28;
	std::vector<GeometryShape> m_shapes;
	std::vector<GeometryRecord> m_records;
	int m_cached44;
	int m_cached48;
	Real m_cached4c;
	int m_cached50;
	int m_cached54;
	int m_cached58;
};

GeometryInfo::GeometryInfo(GeometryType type, Bool isSmall, Real height,
	Real majorRadius, Real minorRadius)
{
	m_scalar08 = 0;
	m_scalar0c = 0;
	std::vector<GeometryRecord> *records = &m_records;
	set(type, isSmall, height, majorRadius, minorRadius);
	Real scaledHeight = *(volatile Real *)&height * g_rva0107533C;
	m_cached44 = 0;
	m_cached48 = 0;
	volatile Real *scaledOutput = &m_cached4c;
	*scaledOutput = scaledHeight;
	volatile int *orderedTail = (volatile int *)(scaledOutput + 1);
	orderedTail[0] = 0;
	orderedTail[1] = 0;
	orderedTail[2] = 0;
	records->erase(records->begin(), records->end());
}
