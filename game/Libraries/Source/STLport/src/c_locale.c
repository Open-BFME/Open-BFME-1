// cl: /O2 /G6 /GR /EHsc /MD /DNDEBUG /DWIN32 /D_WINDOWS /D_MBCS /D_STLP_USE_STATIC_LIB /D_STLP_NO_FORCE_INSTANTIATE /D_STLP_NO_EXCEPTIONS /Iinputs/reference/shims/stlport_src
// stlport
// STLport 4.6 src/c_locale.c (STLport-4.6.tar.gz), unmodified below this
// header. Donor copy: BFME2-Rebuild vendor/stlport-4.6/src at d4b755ce.
// <windows.h> is the donor STLport shim inputs/reference/shims/stlport_src/windows.h.
/*
 * Copyright (c) 1999
 * Silicon Graphics Computer Systems, Inc.
 *
 * Copyright (c) 1999 
 * Boris Fomitchev
 *
 * This material is provided "as is", with absolutely no warranty expressed
 * or implied. Any use is at your own risk.
 *
 * Permission to use or copy this software for any purpose is hereby granted 
 * without fee, provided the above notices are retained on all copies.
 * Permission to modify the code and to distribute modified code is granted,
 * provided the above notices are retained, and a notice that the code was
 * modified is included with the above copyright notice.
 *
 */ 

# include "stlport_prefix.h" 

# include <stdlib.h>

# ifdef _STLP_REAL_LOCALE_IMPLEMENTED
#  include <limits.h>
#  include "c_locale.h"
#  if defined (WIN32) || defined (_WIN32)
#   include "c_locale_win32/c_locale_win32.c"
#  elif defined (_STLP_USE_GLIBC) && ! defined (__CYGWIN__)
#   if __GLIBC__ > 2 || (__GLIBC__ == 2 && __GLIBC_MINOR__ > 2)  
#    include "c_locale_glibc/c_locale_glibc2.c"
#   else
#    include "c_locale_glibc/c_locale_glibc.c"
#   endif
#  elif defined __ISCPP__
#   include "c_locale_is/c_locale_is.cpp"
#  endif
# endif
