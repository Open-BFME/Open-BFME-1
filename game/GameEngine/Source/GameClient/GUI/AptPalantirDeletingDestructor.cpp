// cl: /DNDEBUG /MD /EHsc
// Scalar wrapper 0x0079DBD0 calls AptPalantir::~AptPalantir through ILT 0x0000867F.

class AptPalantir
{
	friend void forceAptPalantirDeletingDestructorCopy(const AptPalantir &that);
public:
	virtual ~AptPalantir();
};


// The ledger row for ~AptPalantir (0x0079D1D0) is built from
// AptPalantirDestructor.cpp's object symbol ??1Rva0079D1D0AptPalantir@@UAE@XZ,
// so nothing defines this spelling: bind it to that row's body.
#pragma comment(linker, "/alternatename:??1AptPalantir@@UAE@XZ=??1Rva0079D1D0AptPalantir@@UAE@XZ")

void Force_AptPalantir_Deleting_Destructor(AptPalantir *palantir)
{
	delete palantir;
}

// ~AptPalantir is matched out of line (AptPalantirDestructor.cpp). The implicit copy constructor (no
// retail twin) emits the vftable and with it ??_G without a second destructor body.
void forceAptPalantirDeletingDestructorCopy(const AptPalantir &that)
{
	AptPalantir value(that);
}
