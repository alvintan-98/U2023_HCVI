/*
 *  Copyright (c) Tektronix 1985
 *  Copyright (c) 1991 Credence Systems Corp.
 *
 *
 * This file contains common definitions used in signal processing
 * routines.
 */

/*
 * general mathematical constants
 */

#define EXP		2.71828182845904523536
#define SQRT2		1.41421356237309504880
#define	HALFSQRT2	.70710678118654752440


/*
 * Polar and rectangular coordinate definitions
 */

#define RAD	0
#define GRAD	1
#define DEGREE	2

typedef int UNIT;


/* Square_wave transitions types
 *
 *
 * RAMP --	transition edge is a sloped line:	
 *		rising edge -- slope * time
 *		falling edge-- amplitude + slope * time
 *
 *		(a step wave can also be formed using 0 rise time and fall time)
 *
 * EXPON --	*** NOT IMPLEMENTED ***
 *
 * SIN2 --	transition edge is the integral of sin(x)**2:
 *		rising edge -- integral of (2 * amplitude / pi) * sin(x)**2
 *			       from x = 0 to x = theta, as theta ranges from
 *			       0 to pi
 *		falling edge-- integral of (2 * amplitude / pi) * sin(x)**2
 *			       from x = 0 to x = theta, as theta ranges from
 *		 	       pi to 0
 */
	
#define RAMP	1
#define EXPON 	0
#define SIN2    2

typedef int TRANSTYPE;

/*
 * Symmetry conditions for convolution used in the differentiation
 *
 * NOSYM	-- no symmetry involved
 *
 * ODDSYM	-- odd symmetry; h[n] = -h[N-1-n]
 *
 * EVENSYM	-- even symmetry; h[n] = h[N-1-n]
 */

#define NOSYM 	0
#define ODDSYM  1
#define EVENSYM 2

/*
 * Type of interpolator to use for simple 1 point interpolation
 * Two types are available. Sinc interpolation, and Lagrange interpolation
 *
 */

#define	SINC	0
#define	LAGRANGE	1

/*
 * Flag to indicate SUM or AVE in sumave.  SUM will produce a sum,
 * and AVE will average.
 */

#define	SUM	0
#define	AVE	1


/*
 * The following definitions are used to choose an interpolation filter
 * type in the routine w_interp.c. In addition to this, w_interp.c needs
 * SINC to be defined. This has been previously done for pt_interp.c
 */

#define	LINEAR	1
#define	USER_FILT	2
