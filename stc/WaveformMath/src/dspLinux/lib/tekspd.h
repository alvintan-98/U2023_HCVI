/*
 *  Copyright (c) Tektronix 1988-1990
 *  Copyright (c) 1991 Credence Systems Corp.
 */

#ifndef INCLUDE_TEKSPD_H
#define INCLUDE_TEKSPD_H

#ifndef __STDC__
#  define const
#endif

#ifdef DSP_LIBRARY

#  include <stdio.h>
#  include <ctype.h>
#  include <math.h>
#  include <string.h>
/*#  include <values.h>*/

#  ifdef unix
#    include <sys/types.h>
#    include <malloc.h>
#    include <memory.h>
#    include <sys/time.h>	/* it include's time.h */
#  endif

#  ifdef __STDC__
#    include <float.h>
#    include <limits.h>
#    include <stddef.h>
#    include <stdlib.h>
#    include <stdarg.h>
#  else
#    include <varargs.h>

#    ifndef CHAR_BIT
#      define CHAR_BIT 8	/* number of bits in a char */
#    endif
#  endif

#endif

#define	anint(d)	(d)
#ifdef	WIN32
#define	FILENO		_fileno

#else
#define	FILENO		fileno
#endif

#define MINVAL(A, B)   ((A) < (B) ? (A) : (B))

#define MINWFMSIZE     ((INDEX) 4)	/* minimum waveform size in elements */

#include "dsp_elem.h"

#ifdef EMULATOR
#define double float
#endif

#include "wav.h"
#include "spd.h"
#include "sp.h"
#include "eq_fir.h"
#include "units.h"
#include "options.h"

#ifdef DSP_LIBRARY
#  include "dsp_defs.h"
#  include "functs.h"
#  include "scanner.h"
#  include "dsp_parser.h"
#endif

#include "spline.h"
#include "errors.h"

typedef CUBIC       * CUBIC_ID;
typedef WAVEFORM    * WFM_ID;

#include "externs.h"

#endif
