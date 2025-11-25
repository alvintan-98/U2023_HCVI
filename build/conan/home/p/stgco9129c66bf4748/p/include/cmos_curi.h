#ifndef _CMOS_PHIF_HEADER_INCLUDED_ // Picket fence

//
// WARNING! This header file presents functions that use the
// standard C library (STL) <map> and others.
// If compiling in Microsoft Visual Studio V6, their STL implementation
// of <xtree> required for map is broken with reguard to cross dll
// boundary operation.
// To correct this, a corrected STL <xtree> can be found at:
// http://www.dinkumware.com/vc_fixes.html
//
// This is not a fix for GNU or any other compiler, it is not known yet
// if these compilers have any issue with STL implementations.
//

#include <cmos_curi_types.h>
#include <cmos_curi_ctrl.h>


#define _CMOS_PHIF_HEADER_INCLUDED_ // Picket fence
#endif // _CMOS_PHIF_HEADER_INCLUDED_ // Picket fence
