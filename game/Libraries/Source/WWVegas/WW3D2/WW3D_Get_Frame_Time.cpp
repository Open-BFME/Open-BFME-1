// cl: /DNDEBUG /MD /EHsc

// Retail 0x007239A0. Out-of-line WW3D::Get_Frame_Time -- the header inline
// `return SyncTime - PreviousSyncTime` compiled as its own body.

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2/ww3d.h
class WW3D
{
public:
	static unsigned int Get_Frame_Time(void);

private:
	static unsigned int SyncTime;
	static unsigned int PreviousSyncTime;
};

// ?Get_Frame_Time@WW3D@@SAIXZ
// Select-any COMDAT: a strong definition would collide in the link with the
// inline copies in Rva0076C080AdvanceAnimation.cpp,
// W3DSnowManagerUpdate.cpp,
// W3DViewUpdateBfme.cpp,
// others.
inline __declspec(noinline) unsigned int WW3D::Get_Frame_Time(void)
{
	return SyncTime - PreviousSyncTime;
}

// ?forceWW3DGet_Frame_Time@@YAPAXXZ absent-from-retail
void *forceWW3DGet_Frame_Time()
{
	unsigned int (*function)(void) = &WW3D::Get_Frame_Time;
	return *(void **)&function;
}
