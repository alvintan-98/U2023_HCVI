/*
 * Copyright 12/31/99 Sun Microsystems, Inc.  All Rights Reserved.
 */

#ifndef _FENV96_H
#define	_FENV96_H

#pragma ident	"@(#)fenv96.h	1.2	99/12/31"

#include <fenv.h>

#ifdef __cplusplus
extern "C" {
#endif

extern int fegetround96 __P((void));
extern int fesetround96 __P((int));
extern void feclearexcept96 __P((int));
extern void feraiseexcept96 __P((int));
extern int fetestexcept96 __P((int));
extern void fegetexceptflag96 __P((fexcept_t *, int));
extern void fesetexceptflag96 __P((const fexcept_t *, int));
extern void fegetenv96 __P((fenv_t *));
extern void fesetenv96 __P((const fenv_t *));
extern int feholdexcept96 __P((fenv_t *));
extern void feupdateenv96 __P((const fenv_t *));

#ifdef __cplusplus
}
#endif

#endif	/* !defined(_FENV96_H) */
