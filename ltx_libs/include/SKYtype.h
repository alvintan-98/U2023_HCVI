/*
 *--------------------------------------------------------------------------
 *
 *	****  Copyright (c) 1990 SKY Computers, Inc.    ****
 *	****  27 Industrial Ave., Chelmsford, MA 01824  ****
 >++
 *
 *   FILE: SKYtype.h - This file is specific to the SKYBolt hardware
 *
 *   Calling Sequence:  None, this is an include file only
 *
 *   Function: 
 *	To define the commonly used data types.
 *
 *   Implementation Details:
 *	1.  Put all of the data 'types' in this one file.
 *
 *   Restrictions: 
 *	Comments show the number of bytes the define or typedef MUST be set
 *	up for.  When porting to other systems, change the C-type accordingly
 *	to preserve these sizes and to maintain compatibility between data
 *	types from system to system.
 *
 >**
 *   Revision Information:
 *	Date	   By	Base Rev	Changes Made....
 *	04/09/90   bc	1.0		Created this file.
 *	04/18/90   bc			Added SKYERR data type.
 *	04/20/90   bc			Added prefix to all data types.
 *	06/26/90   bbs			Added complex data types.
 *	06/29/90   bbs			Added FOREVER define
 *      12/28/90   bwj  1.10            Changed FOREVER to W_FOREVER
 * 
 >--
 *--------------------------------------------------------------------------
 */

#ifndef SKYTYPE_H
#define SKYTYPE_H

/* Storage Classes */

#define W_AUTO	auto
#define W_EXPORT
#define W_IMPORT	extern
#define W_STATIC	static
#define W_static static
#define W_FAST	register

#define W_SHORT	short			/* 2 byte value */
#define W_INT	int			/* 4 byte value */
#define W_LONG	long			/* 4 byte value */
#define W_FLOAT	float			/* 4 byte value */

#define W_VOID	void

typedef int		W_BOOL;		/* 4 byte value */
typedef unsigned char	W_TEXT;		/* unsigned 1 byte value */
typedef unsigned char	W_UTINY;	/* unsigned 1 byte value */
typedef unsigned short	W_USHORT;	/* unsigned 2 byte value */
typedef unsigned int	W_UINT;		/* unsigned 4 byte value */
typedef unsigned int	W_ULONG;	/* unsigned 4 byte value */
typedef double		W_DOUBLE;	/* 8 byte value */
typedef struct
       { 
        W_FLOAT re;			/* Real Part */
        W_FLOAT im;			/* Imaginary Part */
       }W_CMPLX;			/* New complex data type */

typedef struct
       { 
        W_DOUBLE re;			/* Real Part */
        W_DOUBLE im;			/* Imaginary Part */
       }W_DCMPLX;			/* New complex data type */

/* The following types should be used to point to data or code */
typedef char	*DATAPTR;		/* pointer to data */
typedef int	((*CODEPTR)());		/* pointer to code (functions) */

/* use the following types for bit mapping variables */
typedef unsigned char	H8;		/* 8-bit value */
typedef unsigned short	H16;		/* 16-bit value */
typedef unsigned int	H32;		/* 32-bit value */

/* SKYERR type is used for error return values from functions */
typedef unsigned int	SKYERR;

#define W_TRUE	  1
#define W_FALSE	  0
#define W_NULL	  0
#define W_FOREVER 1

#endif
/* ------------------ End of Module -----------------------------*/
