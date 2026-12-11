// cl:
// The WorldBuilder target links the engine statically and keeps its assertion
// paths, so this TU compiles the engine-profile copy of StringBase without the
// game target's /DNDEBUG. It exists only because the target profiles own the
// compiler settings: the game TU's `// cl:` line carries non-include flags that
// target_verify refuses, and dropping them from the game build would change the
// verified game rows over the same functions.
#include "../../../../game/Libraries/Source/WWVegas/WWLib/string_base.h"

#define _DLL
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

template <typename T>
void StringBase<T>::debugIgnoreLeaks()
{
}

template void StringBase<char>::debugIgnoreLeaks();
