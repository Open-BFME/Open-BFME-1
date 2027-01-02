// cl: /O1 /MD
#include <math.h>

// Keep the native merr.obj flag and callback together so its strong archive member stays unselected.
int __defaultmatherr = 1;
int _adjust_fdiv;
// Retail keeps these three together in this order: 0x0134FBA0, 0x0134FBA4, 0x0134FBA8.
int _dowildcard = 0;
int _newmode = 0;
int _commode = 0;

int __cdecl _matherr(struct _exception *error)
{
    return 0;
}

int __cdecl _setargv(void)
{
    return 0;
}
