// cl: /O2 /MD
// Six-byte FF 25 [IAT] import stubs from the MSVCR71 import-stub table at 0x009F6C40 that no row claimed.
// Retail links several copies of some stubs, so each keeps an address-derived
// name, as the matched _mbslen stub at 0x009F7262 does. stdcall stubs take
// the argument bytes their Platform SDK import decoration states; the cdecl
// CRT stubs never touch their arguments. A tail call is exactly `jmp [slot]`.

extern "C" __declspec(dllimport) int __cdecl __getmainargs(void);
extern "C" __declspec(dllimport) int __cdecl __p__commode(void);
extern "C" __declspec(dllimport) int __cdecl __p__fmode(void);
extern "C" __declspec(dllimport) int __cdecl __set_app_type(void);
extern "C" __declspec(dllimport) int __cdecl __setusermatherr(void);
extern "C" __declspec(dllimport) int __cdecl _access(void);
extern "C" __declspec(dllimport) int __cdecl _atoi64(void);
extern "C" __declspec(dllimport) int __cdecl _beginthread(void);
extern "C" __declspec(dllimport) int __cdecl _beginthreadex(void);
extern "C" __declspec(dllimport) int __cdecl _c_exit(void);
extern "C" __declspec(dllimport) int __cdecl _cexit(void);
extern "C" __declspec(dllimport) int __cdecl _chmod(void);
extern "C" __declspec(dllimport) int __cdecl _control87(void);
extern "C" __declspec(dllimport) int __cdecl _copysign(void);
extern "C" __declspec(dllimport) int __cdecl _ecvt(void);
extern "C" __declspec(dllimport) int __cdecl _errno(void);
// _except_handler3 is the four-argument x86 SEH dispatcher registered by
// the original __SEH_prolog; excpt.h supplies its public disposition and
// exception/context types. The strong IAT cell is owned by msvcrt.lib.
#include <excpt.h>
extern "C" EXCEPTION_DISPOSITION (__cdecl *_imp___except_handler3)(
    _EXCEPTION_RECORD *, void *, _CONTEXT *, void *);
extern "C" __declspec(dllimport) int __cdecl _exit(void);
extern "C" __declspec(dllimport) int __cdecl _fcvt(void);
extern "C" __declspec(dllimport) int __cdecl _fpreset(void);
extern "C" __declspec(dllimport) int __cdecl _fstat(void);
extern "C" __declspec(dllimport) int __cdecl _get_osfhandle(void);
extern "C" __declspec(dllimport) int __cdecl _getcwd(void);
extern "C" __declspec(dllimport) int __cdecl _i64toa(void);
extern "C" __declspec(dllimport) int __cdecl _ismbblead(void);
extern "C" __declspec(dllimport) int __cdecl _itoa(void);
extern "C" __declspec(dllimport) int __cdecl _lseek(void);
extern "C" __declspec(dllimport) int __cdecl _mbscmp(void);
extern "C" __declspec(dllimport) int __cdecl _memicmp(void);
extern "C" __declspec(dllimport) int __cdecl _mkdir(void);
extern "C" __declspec(dllimport) int __cdecl _read(void);
extern "C" __declspec(dllimport) int __cdecl _resetstkoflw(void);
extern "C" __declspec(dllimport) int __cdecl _splitpath(void);
extern "C" __declspec(dllimport) int __cdecl _stat(void);
extern "C" __declspec(dllimport) int __cdecl _statusfp(void);
extern "C" __declspec(dllimport) int __cdecl _time64(void);
extern "C" __declspec(dllimport) int __cdecl _ui64toa(void);
extern "C" __declspec(dllimport) int __cdecl _ultoa(void);
extern "C" __declspec(dllimport) int __cdecl _wfopen(void);
extern "C" __declspec(dllimport) int __cdecl _write(void);
extern "C" __declspec(dllimport) int __cdecl _wtoi(void);
extern "C" __declspec(dllimport) int __cdecl _wunlink(void);
extern "C" __declspec(dllimport) int __cdecl abort(void);
extern "C" __declspec(dllimport) int __cdecl asctime(void);
extern "C" __declspec(dllimport) int __cdecl atol(void);
extern "C" __declspec(dllimport) int __cdecl bsearch(void);
extern "C" __declspec(dllimport) int __cdecl calloc(void);
extern "C" __declspec(dllimport) int __cdecl clock(void);
extern "C" __declspec(dllimport) int __cdecl feof(void);
extern "C" __declspec(dllimport) int __cdecl fflush(void);
extern "C" __declspec(dllimport) int __cdecl fgetpos(void);
extern "C" __declspec(dllimport) int __cdecl fgets(void);
extern "C" __declspec(dllimport) int __cdecl fgetwc(void);
extern "C" __declspec(dllimport) int __cdecl fopen(void);
extern "C" __declspec(dllimport) int __cdecl fprintf(void);
extern "C" __declspec(dllimport) int __cdecl fputc(void);
extern "C" __declspec(dllimport) int __cdecl fputs(void);
extern "C" __declspec(dllimport) int __cdecl fputwc(void);
extern "C" __declspec(dllimport) int __cdecl freopen(void);
extern "C" __declspec(dllimport) int __cdecl fscanf(void);
extern "C" __declspec(dllimport) int __cdecl fsetpos(void);
extern "C" __declspec(dllimport) int __cdecl ftell(void);
extern "C" __declspec(dllimport) int __cdecl fwprintf(void);
extern "C" __declspec(dllimport) int __cdecl getc(void);
extern "C" __declspec(dllimport) int __cdecl getenv(void);
extern "C" __declspec(dllimport) int __cdecl iscntrl(void);
extern "C" __declspec(dllimport) int __cdecl islower(void);
extern "C" __declspec(dllimport) int __cdecl ispunct(void);
extern "C" __declspec(dllimport) int __cdecl isupper(void);
extern "C" __declspec(dllimport) int __cdecl iswalnum(void);
extern "C" __declspec(dllimport) int __cdecl iswalpha(void);
extern "C" __declspec(dllimport) int __cdecl iswascii(void);
extern "C" __declspec(dllimport) int __cdecl iswdigit(void);
extern "C" __declspec(dllimport) int __cdecl iswspace(void);
extern "C" __declspec(dllimport) int __cdecl memchr(void);
extern "C" __declspec(dllimport) int __cdecl puts(void);
extern "C" __declspec(dllimport) int __cdecl rename(void);
extern "C" __declspec(dllimport) int __cdecl rewind(void);
extern "C" __declspec(dllimport) int __cdecl setvbuf(void);
extern "C" __declspec(dllimport) int __cdecl strcoll(void);
extern "C" __declspec(dllimport) int __cdecl strcspn(void);
extern "C" __declspec(dllimport) int __cdecl strftime(void);
extern "C" __declspec(dllimport) int __cdecl strpbrk(void);
extern "C" __declspec(dllimport) int __cdecl strrchr(void);
extern "C" __declspec(dllimport) int __cdecl strspn(void);
extern "C" __declspec(dllimport) int __cdecl strtod(void);
extern "C" __declspec(dllimport) int __cdecl strtok(void);
extern "C" __declspec(dllimport) int __cdecl swprintf(void);
extern "C" __declspec(dllimport) int __cdecl swscanf(void);
extern "C" __declspec(dllimport) int __cdecl system(void);
extern "C" __declspec(dllimport) int __cdecl tmpnam(void);
extern "C" __declspec(dllimport) int __cdecl towlower(void);
extern "C" __declspec(dllimport) int __cdecl towupper(void);
extern "C" __declspec(dllimport) int __cdecl ungetc(void);
extern "C" __declspec(dllimport) int __cdecl wcscat(void);
extern "C" __declspec(dllimport) int __cdecl wcscmp(void);
extern "C" __declspec(dllimport) int __cdecl wcscpy(void);
extern "C" __declspec(dllimport) int __cdecl wcsncpy(void);
extern "C" __declspec(dllimport) int __cdecl wcsrchr(void);
extern "C" __declspec(dllimport) int __cdecl wcsstr(void);
extern "C" __declspec(dllimport) int __cdecl wcstok(void);

int Rva009F6C40_resetstkoflw(void) { return _resetstkoflw(); }
extern "C" EXCEPTION_DISPOSITION __cdecl _except_handler3(
    _EXCEPTION_RECORD *record, void *frame, _CONTEXT *context, void *dispatcher)
{
    return _imp___except_handler3(record, frame, context, dispatcher);
}
int Rva009F6C9Ewcscpy(void) { return wcscpy(); }
int Rva009F6DDCstrpbrk(void) { return strpbrk(); }
int Rva009F6DF4_stat(void) { return _stat(); }
int Rva009F6EBAfopen(void) { return fopen(); }
int Rva009F6ECCcalloc(void) { return calloc(); }
int Rva009F6ED8_memicmp(void) { return _memicmp(); }
int Rva009F6EDEstrrchr(void) { return strrchr(); }
int Rva009F6F46_exit(void) { return _exit(); }
int Rva009F6F4Cgetenv(void) { return getenv(); }
int Rva009F6F70fprintf(void) { return fprintf(); }
int Rva009F6F76_wfopen(void) { return _wfopen(); }
int Rva009F6F82wcscat(void) { return wcscat(); }
int Rva009F6F88iswalnum(void) { return iswalnum(); }
int Rva009F6F8Eiswdigit(void) { return iswdigit(); }
int Rva009F6F94iswascii(void) { return iswascii(); }
int Rva009F6FBEftell(void) { return ftell(); }
int Rva009F6FCAfflush(void) { return fflush(); }
int Rva009F6FD0fgetwc(void) { return fgetwc(); }
int Rva009F6FD6getc(void) { return getc(); }
int Rva009F6FDCfgetpos(void) { return fgetpos(); }
int Rva009F6FE8fputwc(void) { return fputwc(); }
int Rva009F6FEEfwprintf(void) { return fwprintf(); }
int Rva009F6FF4_access(void) { return _access(); }
int Rva009F6FFAfputc(void) { return fputc(); }
int Rva009F7000towlower(void) { return towlower(); }
int Rva009F7006asctime(void) { return asctime(); }
int Rva009F7012strftime(void) { return strftime(); }
int Rva009F7018_wunlink(void) { return _wunlink(); }
int Rva009F701Efgets(void) { return fgets(); }
int Rva009F70B4_mbscmp(void) { return _mbscmp(); }
int Rva009F70C6fputs(void) { return fputs(); }
int Rva009F718Awcstok(void) { return wcstok(); }
int Rva009F7190iswspace(void) { return iswspace(); }
int Rva009F7196wcsncpy(void) { return wcsncpy(); }
int Rva009F71A2wcsrchr(void) { return wcsrchr(); }
int Rva009F71A8wcsstr(void) { return wcsstr(); }
int Rva009F71B4strtok(void) { return strtok(); }
int Rva009F71BAswscanf(void) { return swscanf(); }
int Rva009F71C0_wtoi(void) { return _wtoi(); }
int Rva009F71C6wcscmp(void) { return wcscmp(); }
int Rva009F71D2swprintf(void) { return swprintf(); }
int Rva009F71DEtowupper(void) { return towupper(); }
int Rva009F71E4iswalpha(void) { return iswalpha(); }
int Rva009F724A_splitpath(void) { return _splitpath(); }
int Rva009F7250_time64(void) { return _time64(); }
int Rva009F7BA6abort(void) { return abort(); }
int Rva009F7BACputs(void) { return puts(); }
int Rva009F7D2C_copysign(void) { return _copysign(); }
int Rva009F7D32_ecvt(void) { return _ecvt(); }
int Rva009F7D38_fcvt(void) { return _fcvt(); }
int Rva009F7D3Esetvbuf(void) { return setvbuf(); }
int Rva009F7D44feof(void) { return feof(); }
int Rva009F7D4Afsetpos(void) { return fsetpos(); }
int Rva009F7D50ungetc(void) { return ungetc(); }
int Rva009F7D56getc(void) { return getc(); }
int Rva009F7D5Cfputc(void) { return fputc(); }
int Rva009F7D62_get_osfhandle(void) { return _get_osfhandle(); }
int Rva009F7D68memchr(void) { return memchr(); }
int Rva009F7D6Estrcspn(void) { return strcspn(); }
int Rva009F7D74clock(void) { return clock(); }
int Rva009F7D8C_atoi64(void) { return _atoi64(); }
int Rva009F7D92strspn(void) { return strspn(); }
int Rva009F7D98rewind(void) { return rewind(); }
int Rva009F7DA4_mkdir(void) { return _mkdir(); }
int Rva009F7DAAatol(void) { return atol(); }
int Rva009F7DB0_chmod(void) { return _chmod(); }
int Rva009F7DB6rename(void) { return rename(); }
int Rva009F7DBC_getcwd(void) { return _getcwd(); }
int Rva009F7DC8_ultoa(void) { return _ultoa(); }
int Rva009F7DCE_itoa(void) { return _itoa(); }
int Rva009F7DD4_i64toa(void) { return _i64toa(); }
int Rva009F7DDA_ui64toa(void) { return _ui64toa(); }
int Rva009F7DE0_control87(void) { return _control87(); }
int Rva009F7DE6fscanf(void) { return fscanf(); }
int Rva009F7DEC_fstat(void) { return _fstat(); }
int Rva009F7DF8_statusfp(void) { return _statusfp(); }
int Rva009F7DFE_fpreset(void) { return _fpreset(); }
int Rva009F7E16isupper(void) { return isupper(); }
int Rva009F7E1Cispunct(void) { return ispunct(); }
int Rva009F7E22iscntrl(void) { return iscntrl(); }
int Rva009F7E2Eislower(void) { return islower(); }
int Rva009F7E34system(void) { return system(); }
int Rva009F7E3Atmpnam(void) { return tmpnam(); }
int Rva009F7E46freopen(void) { return freopen(); }
int Rva009F7E52strtod(void) { return strtod(); }
int Rva009F7E58strcoll(void) { return strcoll(); }
int Rva009F7E5E_read(void) { return _read(); }
int Rva009F7E64_lseek(void) { return _lseek(); }
int Rva009F7E6A_write(void) { return _write(); }
int Rva009F7E70_beginthreadex(void) { return _beginthreadex(); }
int Rva009F7E76_errno(void) { return _errno(); }
int Rva009F7E7Cbsearch(void) { return bsearch(); }
int Rva009F7E82_beginthread(void) { return _beginthread(); }
int Rva009F7EE6_c_exit(void) { return _c_exit(); }
int Rva009F7EF2_ismbblead(void) { return _ismbblead(); }
int Rva009F7EF8_cexit(void) { return _cexit(); }
int Rva009F7F04__getmainargs(void) { return __getmainargs(); }
int Rva009F7FB6__p__commode(void) { return __p__commode(); }
int Rva009F7FBC__p__fmode(void) { return __p__fmode(); }
int Rva009F7FC2__set_app_type(void) { return __set_app_type(); }

int Rva009F7FAA__setusermatherr(void) { return __setusermatherr(); }

// The exception class members are thiscall imports. Each stub is only
// `jmp [slot]`, so ecx and the stack pass through untouched. __identifier spells
// the import cell's own name; C linkage supplies the leading underscore.
extern "C" {
extern void (*__identifier("_imp_?what@exception@@UBEPBDXZ"))();
extern void (*__identifier("_imp_??0exception@@QAE@XZ"))();
extern void (*__identifier("_imp_??1exception@@UAE@XZ"))();
extern void (*__identifier("_imp_??0exception@@QAE@ABV0@@Z"))();
extern void (*__identifier("_imp_?_set_se_translator@@YAP6AXIPAU_EXCEPTION_POINTERS@@@ZP6AXI0@Z@Z"))();
}
void Rva009F6F58exception_what() { __identifier("_imp_?what@exception@@UBEPBDXZ")(); }
void Rva009F6F5Eexception_ctor() { __identifier("_imp_??0exception@@QAE@XZ")(); }
void Rva009F6F64exception_dtor() { __identifier("_imp_??1exception@@UAE@XZ")(); }
void Rva009F6F6Aexception_copy() { __identifier("_imp_??0exception@@QAE@ABV0@@Z")(); }
void Rva009F7DC2_set_se_translator() { __identifier("_imp_?_set_se_translator@@YAP6AXIPAU_EXCEPTION_POINTERS@@@ZP6AXI0@Z@Z")(); }
