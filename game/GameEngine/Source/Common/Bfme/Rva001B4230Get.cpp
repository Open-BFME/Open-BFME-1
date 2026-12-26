// cl: /DNDEBUG /MD /EHsc

// LocomotorTemplate's INI field table (0x0109D860), defined in
// GameLogic/Object/LocomotorTemplateFieldParse.cpp.
struct FieldParse;
extern const FieldParse LocomotorTemplateFieldParse[];

void *Rva001B4230Get()
{
	return (void *)LocomotorTemplateFieldParse;
}
