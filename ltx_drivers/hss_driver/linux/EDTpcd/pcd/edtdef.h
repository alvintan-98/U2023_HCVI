#ifndef _EDTDEF_H
#define _EDTDEF_H

#define EDT_INTERFACE "pcd"

#define PCD 1


#ifndef BUILD
#define BUILD "0001"
#endif

#define FULLBUILD BUILD " " __DATE__ " " __TIME__

#define EDT_LIBRARY_VERSION "4.1.9.67 12/12/2012"


#ifdef _NT_

#define EDTAPI __declspec(dllexport)

#ifdef LIBDLL

#define EDTIMPORT __declspec(dllimport)

#else

#define EDTIMPORT

#endif

#define strncasecmp strnicmp
#define strcasecmp stricmp

#else

#define EDTAPI
#define EDTIMPORT

#endif

#ifdef __cplusplus

extern "C" {

#endif


/* Include OS-Specific stuff in these headers */


#ifdef _WIN32

#include "edt_os_nt.h"

#endif

#ifdef __sun

#include "edt_os_sol.h"

#endif /* __sun */

#ifdef __linux__

#include "edt_os_lnx.h"

#endif

#ifdef __APPLE__
#include "edt_os_mac.h"
#endif
#ifdef VXWORKS

#include "edt_os_vx.h"
#ifdef NO_MAIN
#define exit return
#endif

#endif


/* Changed 9/1/00 jsc */
/* Eventually the Dependent declaration should go away */

#ifdef P53B

#include "p53b_dependent.h"

typedef P53BDependent Dependent;

#elif defined(PDV)

#include "pdv_dependent.h"

typedef PdvDependent Dependent;

#else

typedef void * Dependent;

#endif

#ifdef __cplusplus

}

#endif

#endif
