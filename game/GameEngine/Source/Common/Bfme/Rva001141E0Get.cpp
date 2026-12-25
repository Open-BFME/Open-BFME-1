// cl: /DNDEBUG /MD /EHsc

struct FieldParse;

// The inherited (upgrade mux) table at VA 0x010898A0; data_rows.csv owns it.
extern const FieldParse g_bfmeBaseTableABF[];

void *Rva001141E0Get()
{
	return (void *)g_bfmeBaseTableABF;
}
