// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/toolchains/vs2003/PROG~FBU/MICR~2RR.NET/Vc7/PLAT~MIB/Include
// RVA 0x00958F20: int3 before start, ret at 0x009591EC then three int3.
// BrowserEngine.DLL / DllRegisterServer and the interface / class UUIDs
// identify DX8WebBrowser::Initialize. Native VS2003 COM smart-pointer code
// reproduces the complete 717-byte body. Dependency proofs:
// WW3D::Get_Window at 0x008FD170 reads the witnessed WW3D HWND global;
// _bstr_t::Data_t::Release at 0x00958BF0 independently matches the native
// 70-byte InterlockedDecrement / string-buffer destruction implementation.
#include <objbase.h>
#include <ole2.h>
#define _INC_COMUTIL
class _variant_t;
#include <comip.h>
// Match WebBrowserComWrappers.cpp so this TU reuses the out-of-line _bstr_t ctor/dtor
// instead of emitting duplicate ??0_bstr_t@@QAE@PBD@Z or wrong Data_t::Release (30f349af5f16).
class BfmeThingVGP
{
public:
	void *m_bfme00;
	void *m_bfme04;
	int m_bfme08;
	int bfmeGoVGP() throw();
};

class _bstr_t
{
public:
	BfmeThingVGP *m_data;
	_bstr_t(const char *value);
	~_bstr_t() throw()
	{
		if (m_data)
			m_data->bfmeGoVGP();
	}
	operator BSTR() const throw()
	{
		return m_data ? (BSTR)m_data->m_bfme00 : 0;
	}
};
extern void __stdcall _com_issue_errorex(HRESULT,IUnknown *,const IID &);
struct __declspec(uuid("ee883b17-0778-4b18-a12b-e44c0d298412")) IFEBrowserEngine2 : IDispatch {
    virtual HRESULT __stdcall raw_Initialize(long *) = 0;
    virtual void __stdcall slot08() = 0;
    virtual void __stdcall slot09() = 0;
    virtual void __stdcall slot10() = 0;
    virtual void __stdcall slot11() = 0;
    virtual void __stdcall slot12() = 0;
    virtual void __stdcall slot13() = 0;
    virtual void __stdcall slot14() = 0;
    virtual void __stdcall slot15() = 0;
    virtual void __stdcall slot16() = 0;
    virtual void __stdcall slot17() = 0;
    virtual void __stdcall slot18() = 0;
    virtual HRESULT __stdcall put_BadPageURL(BSTR) = 0;
    virtual void __stdcall slot20() = 0;
    virtual HRESULT __stdcall put_LoadingPageURL(BSTR) = 0;
    virtual void __stdcall slot22() = 0;
    virtual HRESULT __stdcall put_MouseFileName(BSTR) = 0;
    virtual void __stdcall slot24() = 0;
    virtual HRESULT __stdcall put_MouseBusyFileName(BSTR) = 0;
    void Initialize(long *device) {
        HRESULT hr=raw_Initialize(device);
        if (hr<0) _com_issue_errorex(hr,this,__uuidof(IFEBrowserEngine2));
    }
};
struct __declspec(uuid("2b2cc8b0-2dc0-48c6-b6fd-c07820a6477e")) FEBrowserEngine2;
typedef _com_ptr_t<_com_IIID<IFEBrowserEngine2,&__uuidof(IFEBrowserEngine2)> > IFEBrowserEngine2Ptr;
// Retail 0x0134B280 is owned by the data row
// ?Rva00959410Dispatch@@3URva00959410Ptr@@A (DX8WebBrowserShutdownStorage.cpp).
// This TU keeps its smart-pointer view of the same four-byte cell.
extern "C" IFEBrowserEngine2Ptr __identifier("?Rva00959410Dispatch@@3URva00959410Ptr@@A");
#define Rva0134B280Browser __identifier("?Rva00959410Dispatch@@3URva00959410Ptr@@A")
class WW3D { public: static void *Get_Window(); };
struct IDirect3DDevice8;
class DX8Wrapper { protected: static IDirect3DDevice8 *D3DDevice; public: static IDirect3DDevice8 *_Get_D3D_Device8(){return D3DDevice;} };
// Existing owner of the retail DX8WebBrowser::hWnd cell at VA 0x0134B27C.
// Retire ?hWnd@DX8WebBrowser@@2PAUHWND__@@A
extern HWND g_bfmeObjECFFlag27C;
class DX8WebBrowser {
public:
    static HWND hWnd;
    static bool Initialize(const char *,const char *,const char *,const char *);
};
bool DX8WebBrowser::Initialize(const char *badpageurl,const char *loadingpageurl,const char *mousefilename,const char *mousebusyfilename)
{
    if (Rva0134B280Browser == 0) {
        CoInitialize(0);
        HRESULT hr=Rva0134B280Browser.CreateInstance(__uuidof(FEBrowserEngine2));
        if (hr == REGDB_E_CLASSNOTREG) {
            HMODULE lib=LoadLibraryA("BrowserEngine.DLL");
            if (lib) {
                FARPROC proc=GetProcAddress(lib,"DllRegisterServer");
                if (proc) {
                    proc();
                    hr=Rva0134B280Browser.CreateInstance(__uuidof(FEBrowserEngine2));
                }
                FreeLibrary(lib);
            }
        }
        if (hr == S_OK) {
            g_bfmeObjECFFlag27C=(HWND)WW3D::Get_Window();
            Rva0134B280Browser->Initialize((long *)DX8Wrapper::_Get_D3D_Device8());
            if (badpageurl) Rva0134B280Browser->put_BadPageURL(_bstr_t(badpageurl));
            if (loadingpageurl) Rva0134B280Browser->put_LoadingPageURL(_bstr_t(loadingpageurl));
            if (mousefilename) Rva0134B280Browser->put_MouseFileName(_bstr_t(mousefilename));
            if (mousebusyfilename) Rva0134B280Browser->put_MouseBusyFileName(_bstr_t(mousebusyfilename));
        } else {
            Rva0134B280Browser=0;
            return false;
        }
    }
    return true;
}
