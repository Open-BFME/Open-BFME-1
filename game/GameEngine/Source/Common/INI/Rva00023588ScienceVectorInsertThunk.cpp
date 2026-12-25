// cl: /O2 /MD

void ScienceVectorInsertOverflow(void);

__declspec(noinline) void Rva00023588ScienceVectorInsertThunk(void)
{
  ScienceVectorInsertOverflow();
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?ScienceVectorInsertOverflow@@YAXXZ=?_M_insert_overflow@?$vector@W4ScienceType@@V?$allocator@W4ScienceType@@@_STL@@@_STL@@IAEXPAW4ScienceType@@ABW43@ABU__false_type@2@I_N@Z")
