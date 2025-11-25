/*
 *  Copyright (c) 1991 Credence Systems Corp.
 *
 *	Header file for cubic-spline package
 *
 *	Use #define DOUBLE if real numbers
 *	should be stored as doubles rather than just floats.
 */

#pragma once

#define REAL_VAL   double

struct spline
{
	int     n;  /* Number of points to interpolate:  array size */
	REAL_VAL    *x; /* Abcissas of points (strictly increasing order) */
	REAL_VAL    *y; /* Ordinates of points */
	REAL_VAL    *b; /* Coefficients of cubic polynomial's 1st-degree term */
	REAL_VAL    *c; /* Coefficients of cubic polynomial's 2nd-degree term */
	REAL_VAL    *d; /* Coefficients of cubic polynomial's 3rd-degree term */
};
