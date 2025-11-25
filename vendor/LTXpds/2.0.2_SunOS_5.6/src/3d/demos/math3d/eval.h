/*
 * Copyright (c) 2000, KL GROUP INC.  
 * ALL RIGHTS RESERVED 
 *
 * This file is provided for demonstration and educational uses only.
 * Permission to use, copy, modify and distribute this file for
 * any purpose and without fee is hereby granted, provided that the
 * above copyright notice and this permission notice appear in all
 * copies, and that the name of KL Group not be used in advertising
 * or publicity pertaining to this material without the specific,
 * prior written permission of an authorized representative of
 * KL Group.
 *
 * KL GROUP MAKES NO REPRESENTATIONS AND EXTENDS NO WARRANTIES, EX-
 * PRESS OR IMPLIED, WITH RESPECT TO THE SOFTWARE, INCLUDING, BUT
 * NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND
 * FITNESS FOR ANY PARTICULAR PURPOSE, AND THE WARRANTY AGAINST IN-
 * FRINGEMENT OF PATENTS OR OTHER INTELLECTUAL PROPERTY RIGHTS.  THE
 * SOFTWARE IS PROVIDED "AS IS", AND IN NO EVENT SHALL KL GROUP OR
 * ANY OF ITS AFFILIATES BE LIABLE FOR ANY DAMAGES, INCLUDING ANY
 * LOST PROFITS OR OTHER INCIDENTAL OR CONSEQUENTIAL DAMAGES 
 * RELATING TO THE USE OF THIS SOFTWARE.
 */

#ifdef EVAL
#ifdef NDEBUG
static char sccsid_h[] = "@(#)eval.h	3.4	00/03/22	KL Group Inc.";
#endif
#endif

#if defined(sun) && !defined(SOLARIS) && defined(__GNUC__)
int rand(void);
#endif

#ifdef _NO_PROTO
extern double	eval();
#if !defined(sgi) && !defined(__VMS) && !defined(__linux) && !defined(__NUTC__) && !defined(__OPENNT) && !defined(__GNUC__) && !(defined(__hpux) && defined(__LP64__))
extern int		matherr();
#endif
extern double	frac();
extern double	randd();

#else

extern double	eval(double x, double y, Postfix *pf);
#if !defined(sgi) && !defined(__VMS) && !defined(__linux) && !defined(__NUTC__) && !defined(__OPENNT) && !defined(__GNUC__) && !(defined(__hpux) && defined(__LP64__))
extern int		matherr(struct exception *ex);
#endif
extern double	frac(double x, double y);
extern double	randd(double x);

#endif
