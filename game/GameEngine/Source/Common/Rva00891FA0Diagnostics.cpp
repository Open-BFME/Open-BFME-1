// cl: /DNDEBUG /MD /EHs-c-

extern "C" int sprintf(char *buffer, const char *format, ...);

struct Rva00891FA0Record
{
    int value;
    int kind;
};

int g_rva00891FA0Ready;
int g_rva00891FA0Value;
// Installed by bfmeInstallHandlersVB at VA 0x01337840 and 0x01337844.
extern void (__cdecl *g_bfmeSlot05VB)(void);
extern void (__cdecl *g_bfmeSlot06VB)(void);

// ?d_00891fa0@@YAXXZ
void d_00891fa0(void)
{
    if (!g_rva00891FA0Ready)
        return;

    char text[16];
    Rva00891FA0Record record;
    sprintf(text, "%06d", g_rva00891FA0Value);
    ((void (__cdecl *)(const char *))g_bfmeSlot06VB)(text);
    record.value = g_rva00891FA0Value;
    record.kind = 3;
    ((void (__cdecl *)(const void *, int))g_bfmeSlot05VB)(&record, 5);
}

void Rva00892150SetReady(int ready)
{
    g_rva00891FA0Ready = ready;
    g_rva00891FA0Value = 0;
}

// 0x008921A0 (10 bytes), unreferenced: stores its argument into the dword at
// VA 0x013377D0 (zero-filled .data tail, no other reference). Neither the
// cell nor the setter has a recovered identity.
int g_Va013377D0;

void Rva008921A0Store(int value)
{
    g_Va013377D0 = value;
}
