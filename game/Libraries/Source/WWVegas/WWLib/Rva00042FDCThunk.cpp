// cl: /O2 /DNDEBUG /MD

// Retail RVA 0x00042FDC is a five-byte incremental-link jump to the matched
// STLport _Rb_tree::_M_erase body of W3DModelDraw's PristineBoneInfo map at
// 0x007612D0. The thunk is claimed by address; it has no identity of its own.

extern void b_007612d0(void);

void j_00042fdc(void)
{
	b_007612d0();
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?b_007612d0@@YAXXZ=?_M_erase@?$_Rb_tree@W4NameKeyType@@U?$pair@$$CBW4NameKeyType@@UPristineBoneInfo@@@_STL@@U?$_Select1st@U?$pair@$$CBW4NameKeyType@@UPristineBoneInfo@@@_STL@@@3@U?$less@W4NameKeyType@@@3@V?$allocator@U?$pair@$$CBW4NameKeyType@@UPristineBoneInfo@@@_STL@@@3@@_STL@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBW4NameKeyType@@UPristineBoneInfo@@@_STL@@@2@@Z")
