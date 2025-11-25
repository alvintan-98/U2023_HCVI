/*	values.h  */
/*  Copyright (c) 1982, 1987 by LTX Corporation */
/*                                                */
/*	This file includes some definitions from sys5 <values.h> which was not	*/
/*  installed on bsd4.3                                         */

#ifndef BITSPERBYTE
/* These values work with any binary representation of integers */
/* where the high-order bit contains the sign. */

/* a number used normally for size of a shift */
#if gcos
#define BITSPERBYTE	9
#else
#define BITSPERBYTE	8
#endif
#define BITS(type)	(BITSPERBYTE * (int)sizeof(type))

/* short, regular and long ints with only the high-order bit turned on */
#define HIBITS	((short)(1 << (BITS(short) - 1)))
#define HIBITI	(1 << (BITS(int) - 1))
#define HIBITL	(1L << (BITS(signed int) - 1))

/* largest short, regular and long int */
#define MAXSHORT	((short)~HIBITS)
#define MAXINT	(~HIBITI)
#define MAXLONG	(~HIBITL)

#ifdef apollo
/*
 * On systems with peb boards an exponent of 0 means the value is 0.
 * On systems with a m68881 an exponent of all 1 bits indicates an error.
 * Thus both exponents are assumed to be invalid
 */

#ifndef MAXDOUBLE
#define MAXDOUBLE	0.179769313486231570e+309
#endif
#define MAXFLOAT	((float)0.3402823466e+39)
#define MINDOUBLE	0.22250738585072016e-307
#define MINFLOAT	((float)0.1175494351e-37)
#define DMAXEXP	((1 << _DEXPLEN - 1) - 1)
#define FMAXEXP	((1 << _FEXPLEN - 1) - 1)
#define DMINEXP	(-(DMAXEXP - 1))
#define FMINEXP	(-(FMAXEXP - 1))
#define	_IEEE		1
#define _DEXPLEN	11
#define _HIDDENBIT	1
#endif

#endif
