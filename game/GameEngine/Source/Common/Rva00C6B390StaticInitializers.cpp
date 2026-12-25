// cl: /O2 /MD
// Fourteen $E dynamic-initializer stubs (seat small20260927T211619_06,
// retail 0x00C6B390..0x00C6B940, 22 bytes each). The 0x00C6B7D0
// initializer now belongs to TheSupplyAndTechImageLocations in
// SkirmishGameOptionsMenu.cpp; the remaining globals emit bare _$En bodies.
// stub is ecx = global, call thiscall ctor through its ILT thunk, push the
// teardown forwarder, atexit. The ctor is invoked through the same union
// member-pointer call the retail bytes encode (a direct call through the
// j_ ILT name the ledger already owns for that thunk); the teardown the
// compiler registers is TU-local and masked like any other relocation.
// Only the ledger name is address-derived; no semantic identity is claimed
// for any of these globals.
extern void j_00010375();
extern void j_00008c92();
extern void j_0001ea83();
extern void j_0003493c();
extern void j_0001221f();
extern void j_0003dcb2();
extern void j_00027c7d();
extern void j_0000f632();
extern void j_0001dd8b();
extern void j_00017bd9();

struct Rva00C6B390Init
{
	Rva00C6B390Init()
	{
		typedef void *(Rva00C6B390Init::*Member)();
		union { void (*function)(); Member method; } call;
		call.function = (void (*)())j_00010375;
		(this->*call.method)();
	}
	~Rva00C6B390Init();
};

struct Rva00C6B3D0Init
{
	// The shared cell is the 12-byte tree, not an empty-class placeholder.
	unsigned char storage[12];
	Rva00C6B3D0Init()
	{
		typedef void *(Rva00C6B3D0Init::*Member)();
		union { void (*function)(); Member method; } call;
		call.function = (void (*)())j_00008c92;
		(this->*call.method)();
	}
	~Rva00C6B3D0Init();
};

struct Rva00C6B3F0Init
{
	Rva00C6B3F0Init()
	{
		typedef void *(Rva00C6B3F0Init::*Member)();
		union { void (*function)(); Member method; } call;
		call.function = (void (*)())j_0001ea83;
		(this->*call.method)();
	}
	~Rva00C6B3F0Init();
};

struct Rva00C6B450Init
{
	Rva00C6B450Init()
	{
		typedef void *(Rva00C6B450Init::*Member)();
		union { void (*function)(); Member method; } call;
		call.function = (void (*)())j_0003493c;
		(this->*call.method)();
	}
	~Rva00C6B450Init();
};

struct Rva00C6B4E0Init
{
	Rva00C6B4E0Init()
	{
		typedef void *(Rva00C6B4E0Init::*Member)();
		union { void (*function)(); Member method; } call;
		call.function = (void (*)())j_0001221f;
		(this->*call.method)();
	}
	~Rva00C6B4E0Init();

	char m_storage[0x14];
};

struct Rva00C6B840Init
{
	Rva00C6B840Init()
	{
		typedef void *(Rva00C6B840Init::*Member)();
		union { void (*function)(); Member method; } call;
		call.function = (void (*)())j_0003dcb2;
		(this->*call.method)();
	}
	~Rva00C6B840Init();
};

struct Rva00C6B860Init
{
	Rva00C6B860Init()
	{
		typedef void *(Rva00C6B860Init::*Member)();
		union { void (*function)(); Member method; } call;
		call.function = (void (*)())j_00027c7d;
		(this->*call.method)();
	}
	~Rva00C6B860Init();
};

struct Rva00C6B880Init
{
	Rva00C6B880Init()
	{
		typedef void *(Rva00C6B880Init::*Member)();
		union { void (*function)(); Member method; } call;
		call.function = (void (*)())j_0000f632;
		(this->*call.method)();
	}
	~Rva00C6B880Init();
};

struct Rva00C6B8A0Init
{
	Rva00C6B8A0Init()
	{
		typedef void *(Rva00C6B8A0Init::*Member)();
		union { void (*function)(); Member method; } call;
		call.function = (void (*)())j_0001dd8b;
		(this->*call.method)();
	}
	~Rva00C6B8A0Init();
};

struct Rva00C6B900Init
{
	Rva00C6B900Init()
	{
		typedef void *(Rva00C6B900Init::*Member)();
		union { void (*function)(); Member method; } call;
		call.function = (void (*)())j_00017bd9;
		(this->*call.method)();
	}
	~Rva00C6B900Init();
};

// 0x012F1050 is recorded (DIR32) as ?TheBfmeObject_00C6FF00@@3VGen_00C6FF00Target@@A,
// the name its consumers bind; define the storage under that symbol.
// Retire ?g_rva012F1050@@3URva00C6B390Init@@A
extern "C" { Rva00C6B390Init __identifier("?TheBfmeObject_00C6FF00@@3VGen_00C6FF00Target@@A"); }
// 0x012F10DC is recorded (DIR32) as ?TheBfmeObject_00C6FF10@@3VGen_00C6FF10Target@@A,
// Both definitions are select-any 12-byte cells; this one retains the initializer.
extern "C" { __declspec(selectany) Rva00C6B3D0Init __identifier("?TheBfmeObject_00C6FF10@@3VGen_00C6FF10Target@@A"); }
// 0x012F10F4 is recorded (DIR32) as ?TheBfmeObject_00C6FF30@@3VGen_00C6FF30Target@@A,
// the name its consumers bind; define the storage under that symbol.
// Retire ?g_rva012F10F4@@3URva00C6B3F0Init@@A
extern "C" { Rva00C6B3F0Init __identifier("?TheBfmeObject_00C6FF30@@3VGen_00C6FF30Target@@A"); }
// 0x012F10F8 is recorded (DIR32) as ?TheBfmeObject_00C6FF20@@3VGen_00C6FF20Target@@A,
// the name its consumers bind; define the storage under that symbol.
// Retire ?g_rva012F10F8@@3URva00C6B3F0Init@@A
extern "C" { Rva00C6B3F0Init __identifier("?TheBfmeObject_00C6FF20@@3VGen_00C6FF20Target@@A"); }
// 0x012F1108 is recorded (DIR32) as ?TheCloudEffectSaved@@3UCloudEffect@@A,
// the name its consumers bind; define the storage under that symbol.
// Retire ?g_rva012F1108@@3URva00C6B450Init@@A
extern "C" { Rva00C6B450Init __identifier("?TheCloudEffectSaved@@3UCloudEffect@@A"); }
// 0x012F1198 is recorded (DIR32) as ?TheCloudEffectActive@@3UCloudEffect@@A,
// the name its consumers bind; define the storage under that symbol.
// Retire ?g_rva012F1198@@3URva00C6B450Init@@A
extern "C" { Rva00C6B450Init __identifier("?TheCloudEffectActive@@3UCloudEffect@@A"); }
// 0x012F1404 is TheSkyboxTextureSets (parseSkyboxTextureSet, 0x000B8C90): the
// 20-byte STLport hash_map that the INI and water units share.
// Retire ?g_rva012F1404@@3URva00C6B4E0Init@@A
extern "C" { Rva00C6B4E0Init __identifier("?TheSkyboxTextureSets@@3V?$hash_map@VAsciiString@@PAVSkyboxTextureSet@@U?$hash@VAsciiString@@@rts@@U?$equal_to@VAsciiString@@@4@V?$allocator@U?$pair@$$CBVAsciiString@@PAVSkyboxTextureSet@@@_STL@@@_STL@@@_STL@@A"); }
// 0x012F1990 is recorded (DIR32) as ?TheBfmeObject_00C70090@@3VGen_00C70090Target@@A,
// the name its consumers bind; define the storage under that symbol.
extern "C" { Rva00C6B840Init __identifier("?TheBfmeObject_00C70090@@3VGen_00C70090Target@@A"); }
// 0x012F19A4 is recorded (DIR32) as ?TheBfmeObject_00C700A0@@3VGen_00C700A0Target@@A,
// the name its consumers bind; define the storage under that symbol.
extern "C" { Rva00C6B860Init __identifier("?TheBfmeObject_00C700A0@@3VGen_00C700A0Target@@A"); }
// 0x012F19B8 is recorded (DIR32) as ?TheBfmeObject_00C70070@@3VGen_00C70070Target@@A,
// the name its consumers bind; define the storage under that symbol.
extern "C" { Rva00C6B880Init __identifier("?TheBfmeObject_00C70070@@3VGen_00C70070Target@@A"); }
// 0x012F19CC is recorded (DIR32) as ?TheBfmeObject_00C70080@@3VGen_00C70080Target@@A,
// the name its consumers bind; define the storage under that symbol.
extern "C" { Rva00C6B8A0Init __identifier("?TheBfmeObject_00C70080@@3VGen_00C70080Target@@A"); }
// 0x012F2570 is recorded (DIR32) as ?TheBfmeObject_00C700B0@@3VGen_00C700B0Target@@A,
// the name its consumers bind; define the storage under that symbol.
// Retire ?g_rva012F2570@@3URva00C6B900Init@@A
extern "C" { Rva00C6B900Init __identifier("?TheBfmeObject_00C700B0@@3VGen_00C700B0Target@@A"); }
// 0x012F2578 is recorded (DIR32) as ?TheBfmeObject_00C700D0@@3VGen_00C700D0Target@@A,
// the name its consumers bind; define the storage under that symbol.
// Retire ?g_rva012F2578@@3URva00C6B900Init@@A
extern "C" { Rva00C6B900Init __identifier("?TheBfmeObject_00C700D0@@3VGen_00C700D0Target@@A"); }
