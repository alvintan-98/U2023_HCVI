/*
 *  Copyright (c) Tektronix 1988-1990
 *  Copyright (c) 1991-2005 Credence Systems Corp.
 */

#ifndef INCLUDE_TEKSPD_H
#define INCLUDE_TEKSPD_H

#ifndef __STDC__
#  define const
#endif

#ifdef DSP_LIBRARY
#  include <stdio.h>
#  include <ctype.h>
#ifdef VXWORKS
/*Use the library functions rather than the macros for reliability*/
#undef	isalpha
#undef	isupper
#undef	islower
#undef	isdigit
#undef	isxdigit
#undef	isspace
#undef ispunct
#undef isalnum
#undef isprint
#undef	isgraph
#undef iscntrl
#undef toupper
#undef tolower
#endif
#  include <math.h>
#  include <string.h>
#ifndef	WIN32
#  if !defined(_PPC7400) && !defined(VXWORKS)
#    include <values.h>
#  endif /* _PPC7400 */
#endif /* WIN32 */
#  ifdef unix
#    include <sys/types.h>
#    include <malloc.h>
#    include <memory.h>
#    include <sys/time.h>	/* it include's time.h */
#  endif /* unix */
#  ifdef __STDC__
#    include <float.h>
#    include <limits.h>
#    include <stddef.h>
#    include <stdlib.h>
#    include <stdarg.h>
#  else
#    ifndef WIN32
#      include <varargs.h>
#    endif
#    ifndef CHAR_BIT
#      define CHAR_BIT 8	/* number of bits in a char */
#    endif /* CHAR_BIT */
#  endif /* __STDC__ */
#endif /* DSP_LIBRARY */

#ifdef  WIN32
#define FILENO          _fileno
#define anint(d)        (d)
#else
#define FILENO          fileno
#endif

#define MINVAL(A, B)   ((A) < (B) ? (A) : (B))

#define MINWFMSIZE     ((INDEX) 4)	/* minimum waveform size in elements */

#ifdef DSP_REENTRANT
/* 
 * For the reentrant DSP library the return type will be encoded with the type and 
 * message number ID. 
 */
#define DSP_ERRORTYPE_MASK  0x000000FF
#define DSP_SET_ERRORTYPE(a,b) (a) |= ((b) & DSP_ERRORTYPE_MASK)
#define DSP_GET_ERRORTYPE(a,b) (b) = ((a) & DSP_ERRORTYPE_MASK)

#define DSP_ERROR_MSGID_MASK 0xFFFFFF00
#define DSP_ERROR_MSGID_BIT_OFFSET 8
#define DSP_SET_ERROR_MSGID(a,b) (a) |= ((b) << DSP_ERROR_MSGID_BIT_OFFSET) & \
				              DSP_ERROR_MSGID_MASK
#define DSP_GET_ERROR_MSGID(a,b) (b) = ((a)  & DSP_ERROR_MSGID_MASK) >> \
				              DSP_ERROR_MSGID_BIT_OFFSET
#define DSP_SET_ERR(a,b,c) a = NOERROR; DSP_SET_ERRORTYPE(a,b); DSP_SET_ERROR_MSGID(a,c);
#endif

#include "dsp_elem.h"

#ifdef EMULATOR
#define double float
#endif

#include "wav.h"
#include "eq_fir.h"
#include "units.h"

#ifdef DSP_LIBRARY
#  include "functs.h"
#  include "scanner.h"
#  include "dsp_parser.h"
#endif

#include "errors.h"

typedef CUBIC       * CUBIC_ID;
typedef WAVEFORM    * WFM_ID;

typedef  ERRORTYPE (* SPLINEFUNC) (WAVEFORM *, int, CUBIC **);
typedef  double    (* DFUNC) (double);

#include "externs.h"

#ifdef DSP_REENTRANT
#include "dsp_reentrant_proto.h"
#include "system/include/dsp/lib/dsp_defs.h"
#include "system/include/dsp/lib/spline.h"
#include "system/include/dsp/lib/dsp_sys_controller_proto.h"
#include "system/include/dsp/lib/dsp_reentrant_macros.h"
#include "system/include/dsp/lib/sp.h"
#include "system/include/dsp/lib/wf_internal.h"
#include "system/include/dsp/lib/wav.h"
#include "system/include/dsp/lib/spd.h"
#include "system/include/dsp/lib/prim_types.h"
#include "system/include/dsp/lib/options.h"
#else
#endif


#endif
