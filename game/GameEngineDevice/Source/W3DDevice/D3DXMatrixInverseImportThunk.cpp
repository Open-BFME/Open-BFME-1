// cl: /DNDEBUG /MD /EHsc

typedef void *(__stdcall *D3DXMatrixInverseFunction)(void *, float *, const void *);
extern D3DXMatrixInverseFunction g_D3DXMatrixInverseImport;

extern "C" void *__stdcall D3DXMatrixInverse(void *output, float *determinant,
                                              const void *input)
{
    return g_D3DXMatrixInverseImport(output, determinant, input);
}

// Globals this unit owns, read from the retail image.
extern "C" void __identifier("?init_D3DXMatrixInverse@@YGPAUD3DXMATRIX@@PAU1@PAMPBU1@@Z")() throw(...);
// retail 0x012DBE40: single code pointer the matched thunk jumps through
extern "C" void * __identifier("?g_D3DXMatrixInverseImport@@3P6GPAXPAXPAMPBX@ZA") = (void *)__identifier("?init_D3DXMatrixInverse@@YGPAUD3DXMATRIX@@PAU1@PAMPBU1@@Z");
