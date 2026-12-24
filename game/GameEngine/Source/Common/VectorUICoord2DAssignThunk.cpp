// cl: /O2 /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport

#include <vector>



#include "../../../Libraries/Include/Lib/ICoord2D.h"

template _STL::vector<ICoord2D> &_STL::vector<ICoord2D>::operator=(
	const _STL::vector<ICoord2D> &);
