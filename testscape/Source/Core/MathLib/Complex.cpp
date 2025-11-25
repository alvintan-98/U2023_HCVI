#include "MathLib.h"
#include <string.h> 
#include <stdlib.h>
#include <math.h>
#include <stdio.h>

/***************************************
 * Elemental Complex Math
 */

/*  Internal function
 *------------------------------------------------------------------------------
 *
 *  NAME		
 *		Complex		complex number
 *
 *  SYNOPSIS
 *
 *	complex Complex ( float re, float im )
 *
 *  RETURN VALUE
 *		compex (re, im)
 *		
 *  ARGUMENTS
 *			re		real part
 *			im		imaginary part
 *
 *  DESCRIPTION
 *		Return a complex number consisting of two real input parts..
 *
 *------------------------------------------------------------------------------
 */
complex 
MathLib::Complex(float re, float im)
{
    complex         c;

    c.real = re;
    c.imag = im;
    return c;
}


/*  Internal function
 *------------------------------------------------------------------------------
 *  NAME		
 *		Csub	complex subtract
 *
 *  SYNOPSIS
 *
 *	complex Csub ( complex a, complex b )
 *
 *  RETURN VALUE
 *		complex (a-b)
 *		
 *  ARGUMENTS
 *		a		1st input
 *		b		2nd input
 *
 *  DESCRIPTION
 *		Return a complex difference of two complex inputs.
 *
 *------------------------------------------------------------------------------
 */

complex 
MathLib::Csub(complex a, complex b)
{
    complex         c;

    c.real = a.real - b.real;
    c.imag = a.imag - b.imag;
    return c;
}


/*  Internal function
 *------------------------------------------------------------------------------
 *
 *  NAME		
 *		Cmul		complex multiplication
 *
 *  SYNOPSIS
 *
 *	complex Cmul ( complex a, complex b )
 *
 *  RETURN VALUE
 *		complex (a*b)
 *		
 *  ARGUMENTS
 *		a	1st complex input
 *		b	2nd complex input
 *
 *  DESCRIPTION
 *		Return a complex product of two complex numbers.
 *
 *------------------------------------------------------------------------------
 */

complex 
MathLib::Cmul(complex a, complex b)
{
    complex         c;

    c.real = a.real * b.real - a.imag * b.imag;
    c.imag = a.imag * b.real + a.real * b.imag;
    return c;
}

/*  Internal function
 *------------------------------------------------------------------------------
 *
 *  NAME		
 *		Cdiv		complex division
 *
 *  SYNOPSIS
 *
 *	complex Cdiv ( complex a, complex b)
 *
 *  RETURN VALUE
 *		complex (a/b)
 *		
 *  ARGUMENTS
 *		a		1st input - divisor
 *		b		2nd input - divident
 *
 *  DESCRIPTION
 *		Return a complex ratio of two complex inputs.
 *
 *------------------------------------------------------------------------------
 */

complex 
MathLib::Cdiv(complex a, complex b)
{
    complex         c;
    complex         cz = Complex (0,0);
    float          r, den;

    if (fabs(b.real) >= fabs(b.imag)) {
	if (b.real == 0)
		return (cz);
	r = b.imag / b.real;
	den = b.real + r * b.imag;
	c.real = (a.real + r * a.imag) / den;
	c.imag = (a.imag - r * a.real) / den;
    } else {
	r = b.real / b.imag;
	den = b.imag + r * b.real;
	c.real = (a.real * r + a.imag) / den;
	c.imag = (a.imag * r - a.real) / den;
    }
    return c;
}

/*  Internal function
 *------------------------------------------------------------------------------
 *
 *  NAME		
 *		Cabs	complex absolute value
 *
 *  SYNOPSIS
 *
 *	complex Cabs ( complex a )
 *
 *  RETURN VALUE
 *		complex abs(a)
 *		
 *  ARGUMENTS
 *		a		complex input
 *
 *  DESCRIPTION
 *		Return a complex absolute value.
 *
 *------------------------------------------------------------------------------
 */

float 
MathLib::Cabs(complex z)
{
    float          x, y, ans, temp;

    x = fabs(z.real);
    y = fabs(z.imag);
    if (x == 0.0)
	ans = y;
    else if (y == 0.0)
	ans = x;
    else if (x > y) {
	temp = y / x;
	ans = x * sqrt(1.0 + temp * temp);
    } else {
	temp = x / y;
	ans = y * sqrt(1.0 + temp * temp);
    }
    return ans;
}

