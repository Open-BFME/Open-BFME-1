// Test driver for tools/component_link.py crt: the part of the VS2003 C
// run-time that is linked statically into the game -- the GUI entry point,
// the initializer tables, the security cookie, the vector constructor and
// destructor iterators, type_info's table and the run-time checks.
//
// The program starts at the component's own WinMainCRTStartup, so reaching
// WinMain at all is the first test. The run-time checks are driven through
// the public rtcapi.h interface with hand-built frame descriptors, not with
// /RTC, so that each check is reached with inputs the test controls.
//
// TEST DOUBLES, the only ones, both things a program supplies to its CRT:
// WinMain, which the entry point calls, and the replaceable global operator
// delete, which type_info's deleting destructor names. Retail's program
// replaces that operator too; the CRT itself depends on no game library.
//
// Structured exceptions in this file are dispatched through the component's
// own _except_handler3 import stub: the link gives it an import library copy
// that supplies only the import address cell (tools/import_binding.py).
#include <float.h>
#include <rtcapi.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <typeinfo>

extern "C" {
__declspec(dllimport) char *__stdcall GetCommandLineA(void);
__declspec(dllimport) void *__stdcall GetModuleHandleA(const char *);
extern unsigned long __security_cookie;
struct _exception;
int __cdecl _matherr(struct _exception *);
int __cdecl _setargv(void);
}

// TEST DOUBLE: the program's replacement of the global operator delete.
static int deletes;
void operator delete(void *memory)
{
    deletes++;
    free(memory);
}

static int failures;

static void check(bool ok, const char *what)
{
    printf("%s %s\n", ok ? "PASS" : "FAIL", what);
    if (!ok)
        failures++;
}

// ---------------------------------------------------------------- startup

// Constructed by the C++ initializer table (__xc_a..__xc_z) the entry point
// hands to _initterm, before WinMain runs.
struct Early
{
    int value;
    Early() : value(0x1234) {}
};
static Early early;
static int from_initializer = early.value + 1;

static void __cdecl at_exit() {}
static int __cdecl on_exit() { return 0; }

static void test_startup(void *instance, void *previous, char *command)
{
    check(early.value == 0x1234, "startup: a static object is constructed before WinMain");
    check(from_initializer == 0x1235, "startup: a dynamic initializer ran, after the object it reads");
    check(instance == GetModuleHandleA(0), "startup: WinMain gets the module handle");
    check(previous == 0, "startup: WinMain gets no previous instance");
    // The entry point skips the program name and the blanks after it.
    const char *full = GetCommandLineA();
    size_t full_length = strlen(full), tail_length = strlen(command);
    check(tail_length > 0 && tail_length < full_length, "startup: the command tail is shorter than the command line");
    check(strcmp(full + full_length - tail_length, command) == 0, "startup: the command tail is the end of the command line");
    check(command[0] != ' ' && command[0] != '\t', "startup: blanks before the first argument are skipped");
    check(strstr(command, "component.exe") == 0, "startup: the program name is not part of the command tail");
    check((_controlfp(0, 0) & _MCW_PC) == _PC_53, "startup: floating point precision is 53 bits");
    check(_matherr(0) == 0, "startup: the default _matherr reports the error as unhandled");
    check(_setargv() == 0, "startup: the default _setargv does nothing");
    check(atexit(at_exit) == 0, "startup: atexit accepts a function");
    check(_onexit(on_exit) == on_exit, "startup: _onexit returns the function it registered");
}

// --------------------------------------------------------- security cookie

static int guarded(const char *text)
{
    char buffer[32];
    strcpy(buffer, text);
    return (int)strlen(buffer);
}

// Windows sets the cookie itself when an image has a load configuration
// directory that names it. Retail has none, and neither may this image, or
// the two checks after it would pass without the component doing anything.
static bool has_load_configuration()
{
    const unsigned char *image = (const unsigned char *)GetModuleHandleA(0);
    const unsigned char *headers = image + *(const int *)(image + 0x3C);
    const unsigned char *optional = headers + 0x18;
    const unsigned int *directory = (const unsigned int *)(optional + 0x60 + 10 * 8);
    return *(const unsigned short *)optional != 0x10B || directory[0] != 0 || directory[1] != 0;
}

static void test_cookie()
{
    check(!has_load_configuration(), "cookie: the image has no load configuration, so Windows does not set it");
    check(__security_cookie != 0, "cookie: it is not zero after startup");
    check(__security_cookie != 0xBB40E64E, "cookie: startup replaced the compiled-in default");
    check(guarded("minas tirith") == 12, "cookie: a guarded function returns through the check");
}

// ------------------------------------------------- structured exceptions

static volatile int *nowhere;

__declspec(noinline) static int faulted()
{
    int code = 0;
    __try {
        *nowhere = 1;
    } __except (1) {
        code = 1;
    }
    return code;
}

__declspec(noinline) static int unwound()
{
    int finished = 0;
    __try {
        __try {
            *nowhere = 2;
        } __finally {
            finished += 1;
        }
    } __except (1) {
        finished += 10;
    }
    return finished;
}

static void test_seh()
{
    check(faulted() == 1, "seh: an access violation reaches its __except block");
    check(unwound() == 11, "seh: the __finally block runs before the outer __except block");
}

// ------------------------------------------------------- vector iterators

// The exception the fourth constructor throws. A class of the driver's own:
// an int would bring in a type descriptor the component also carries.
struct Thrown
{
    int value;
};

static int constructed, destroyed, copied, throw_at;
static int order[16];

struct Counted
{
    int id;
    Counted() : id(constructed)
    {
        if (constructed == throw_at)
        {
            Thrown thrown = {7};
            throw thrown;
        }
        constructed++;
    }
    Counted(const Counted &other) : id(other.id) { copied++; }
    ~Counted() { order[destroyed++ & 15] = id; }
};

struct Holder
{
    Counted items[3];
};

static void reset(int throwing)
{
    constructed = destroyed = copied = 0;
    throw_at = throwing;
    memset(order, -1, sizeof order);
}

static void test_vectors()
{
    reset(-1);
    deletes = 0;
    Counted *array = new Counted[5];
    check(constructed == 5 && array[0].id == 0 && array[4].id == 4, "vector: new[] constructs every element in order");
    delete[] array;
    check(destroyed == 5, "vector: delete[] destroys every element");
    check(deletes == 1, "vector: the array is freed through the program's operator delete");
    check(order[0] == 4 && order[4] == 0, "vector: elements are destroyed last to first");

    reset(3);
    int caught = 0;
    try {
        Counted *partial = new Counted[5];
        delete[] partial;
    } catch (const Thrown &thrown) {
        caught = thrown.value;
    }
    check(caught == 7, "vector: an exception from the fourth constructor reaches the caller");
    check(constructed == 3 && destroyed == 3, "vector: only the three constructed elements are destroyed");
    check(order[0] == 2 && order[2] == 0, "vector: the unwind destroys them last to first");

    reset(-1);
    {
        Holder first;
        Holder second(first);
        check(constructed == 3 && copied == 3, "vector: copying an array member copy-constructs each element");
        check(second.items[0].id == 0 && second.items[2].id == 2, "vector: the copies are made in order");
    }
    check(destroyed == 6, "vector: both arrays are destroyed");
}

// ------------------------------------------------------------- type_info

struct Shape
{
    virtual ~Shape() {}
};
struct Circle : Shape
{
};

static void test_type_info()
{
    Circle circle;
    Shape &shape = circle;
    check(typeid(shape) == typeid(Circle), "type_info: a base reference reports the dynamic type");
    check(typeid(shape) != typeid(Shape), "type_info: it is not the static type");
    check(strstr(typeid(shape).name(), "Circle") != 0, "type_info: the name is the class name");
}

// ------------------------------------------------------ run-time checks

// volatile: one report arrives through a call made in inline assembly, which
// the optimizer does not treat as able to change them.
static volatile int reports, reported_level, reported_type;
static char reported_message[256];

static int __cdecl report(int level, const char *, int, const char *, const char *, ...)
{
    va_list arguments;
    const char *format;
    va_start(arguments, level);
    va_arg(arguments, const char *);  // file
    va_arg(arguments, int);           // line
    va_arg(arguments, const char *);  // module
    format = va_arg(arguments, const char *);
    reported_type = va_arg(arguments, int);
    const char *message = va_arg(arguments, const char *);
    va_end(arguments);
    reports++;
    reported_level = level;
    strncpy(reported_message, message ? message : "", sizeof reported_message - 1);
    (void)format;
    return 0;  // 1 would break into the debugger
}

// Compares two values and calls _RTC_CheckEsp with the resulting flags, the
// way compiler-inserted code does, then hands back EAX and EDX as it left them.
__declspec(noinline) static void check_esp(unsigned int expected, unsigned int actual,
                                           unsigned int *eax_after, unsigned int *edx_after)
{
    unsigned int eax_value, edx_value;
    __asm {
        mov ecx, expected
        mov ebx, actual
        mov eax, 11111111h
        mov edx, 22222222h
        cmp ecx, ebx
        call _RTC_CheckEsp
        mov eax_value, eax
        mov edx_value, edx
    }
    *eax_after = eax_value;
    *edx_after = edx_value;
}

static void test_rtc()
{
    check(_RTC_NumErrors() == _RTC_ILLEGAL, "rtc: four kinds of error");
    const char *description = _RTC_GetErrDesc(_RTC_CORRUPT_STACK);
    check(description != 0 && strcmp(description, "Stack memory corruption") == 0, "rtc: the description of a corrupt stack");
    check(_RTC_GetErrDesc(_RTC_ILLEGAL) == 0, "rtc: no description past the last error");
    check(_RTC_GetErrDesc((_RTC_ErrorNumber)-1) == 0, "rtc: no description before the first error");
    check(_RTC_SetErrorType(_RTC_ILLEGAL, 0) == -1, "rtc: setting the type of an unknown error is refused");

    _RTC_error_fn previous = _RTC_SetErrorFunc(report);
    check(_RTC_SetErrorFunc(report) == report, "rtc: the report function is the one that was set");

    // One eight-byte variable at frame+4 between two guard words.
    unsigned int frame[4] = {0xCCCCCCCC, 0, 0, 0xCCCCCCCC};
    _RTC_vardesc variable = {4, 8, "buffer"};
    _RTC_framedesc descriptor = {1, &variable};
    reports = 0;
    _RTC_CheckStackVars(frame, &descriptor);
    check(reports == 0, "rtc: intact guard words are not reported");

    frame[3] = 0;
    reported_type = -1;
    reported_message[0] = 0;
    _RTC_CheckStackVars(frame, &descriptor);
    check(reports == 1, "rtc: an overwritten guard word is reported once");
    check(reported_type == _RTC_CORRUPT_STACK, "rtc: it is reported as stack corruption");
    check(strstr(reported_message, "buffer") != 0, "rtc: the report names the variable");
    check(reported_level == 1, "rtc: the default report level is an error");

    int old_level = _RTC_SetErrorType(_RTC_CORRUPT_STACK, _RTC_ERRTYPE_IGNORE);
    check(old_level == 1, "rtc: setting a type returns the old one");
    reports = 0;
    _RTC_CheckStackVars(frame, &descriptor);
    check(reports == 0, "rtc: an ignored error is not reported");
    _RTC_SetErrorType(_RTC_CORRUPT_STACK, old_level);

    reports = 0;
    reported_type = -1;
    reported_message[0] = 0;
    _RTC_UninitUse("ringbearer");
    check(reports == 1 && reported_type == _RTC_UNINIT_LOCAL_USE, "rtc: an uninitialized use is reported");
    check(strstr(reported_message, "ringbearer") != 0, "rtc: that report names the variable too");

    // _RTC_CheckEsp takes the caller's zero flag: set means the stack pointer
    // compared equal. It must leave EAX and EDX alone on both paths.
    unsigned int eax_after = 0, edx_after = 0;
    reports = 0;
    check_esp(0x11111111, 0x11111111, &eax_after, &edx_after);
    check(reports == 0, "rtc: an equal stack pointer is not reported");
    check(eax_after == 0x11111111 && edx_after == 0x22222222, "rtc: the stack pointer check keeps EAX and EDX when it passes");
    reported_type = -1;
    eax_after = edx_after = 0;
    check_esp(0x11111111, 0x33333333, &eax_after, &edx_after);
    check(reports == 1 && reported_type == _RTC_CHKSTK, "rtc: a changed stack pointer is reported as stack pointer corruption");
    check(eax_after == 0x11111111 && edx_after == 0x22222222, "rtc: the stack pointer check keeps EAX and EDX when it fails");

    _RTC_SetErrorFunc(previous);
}

// TEST DOUBLE: the program's WinMain, called by the component's entry point.
int __stdcall WinMain(void *instance, void *previous, char *command, int)
{
    test_startup(instance, previous, command);
    test_cookie();
    test_seh();
    test_vectors();
    test_type_info();
    test_rtc();
    printf("%s: %d failure(s)\n", failures ? "FAIL" : "PASS", failures);
    fflush(stdout);
    return failures != 0;
}
