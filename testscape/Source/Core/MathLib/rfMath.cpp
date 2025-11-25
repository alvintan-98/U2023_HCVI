#include <string.h> 
#include <stdlib.h>
#include <math.h>
#include <stdio.h>
#include "CComplex.h"

/*
 *------------------------------------------------------------------------------
 *
 *  NAME
 *		c_ludcmp		complex LU decomposition
 *
 *  RETURN VALUE
 *		a			LU decomposed matrix
 *		indx		vector holding the row permutations (pivots)
 *		d			set to +/- 1 depending on whether the number of
 *						row interchanges was even or odd.
 *
 *  ARGUMENTS
 *		a		n by n matrix input/output matrix
 *		n		matrix dimensions
 *		indx	output vector holding the row permutations
 *		d		output set to +/- 1 depending on whether the number of
 *
 *  DESCRIPTION
 *		Complex LU decomposition. This routines is used in combination with c_lubksb
 *		to solve the system of complex linear equations.
 *
 *		For the comlete description refer to the "Numerical Recipes in C" by
 *		William H.Press, Saul A.Teukolsky, William T.Vettering and
 *		    Brian P.Flannery
 *
 *------------------------------------------------------------------------------
 */

void MathLib::Cludcmp(complex ** a, int n, int *indx, complex * d)
{
    int             i, imax, j, k;
    float          big, temp, dum;
    complex         cdum, sum, ctemp;
    complex         c0 = Complex(0.0, 0.0), c1 = Complex(1.0, 0.0);
    float         *vv;

    vv = Vector(1, n);
    *d = c1;
    for (i = 1; i <= n; i++) {
	big = 0.0;
	for (j = 1; j <= n; j++)
	    if ((temp = Cabs(a[i][j])) > big)
		big = temp;
	if (big == 0.0)
	    nrerror("Singular matrix in routine ludcmp");
	vv[i] = 1.0 / big;
    }
    for (j = 1; j <= n; j++) {
	for (i = 1; i < j; i++) {
	    sum = a[i][j];
	    for (k = 1; k < i; k++) {
		ctemp = Cmul(a[i][k], a[k][j]);
		sum = Csub(sum, ctemp);
	    }
	    a[i][j] = sum;
	}
	big = 0.0;
	for (i = j; i <= n; i++) {
	    sum = a[i][j];
	    for (k = 1; k < j; k++) {
		ctemp = Cmul(a[i][k], a[k][j]);
		sum = Csub(sum, ctemp);
	    }
	    a[i][j] = sum;
	    if ((dum = vv[i] * Cabs(sum)) >= big) {
		big = dum;
		imax = i;
	    }
	}
	if (j != imax) {
	    for (k = 1; k <= n; k++) {
		cdum = a[imax][k];
		a[imax][k] = a[j][k];
		a[j][k] = cdum;
	    }
	    *d = Csub(c0, *d);
	    vv[imax] = vv[j];
	}
	indx[j] = imax;
	if (Cabs(a[j][j]) == 0.0)
	    a[j][j] = Complex(1.0e-20, 0.0);
	if (j != n) {
	    cdum = Cdiv(c1, a[j][j]);
	    for (i = j + 1; i <= n; i++)
		a[i][j] = Cmul(a[i][j], cdum);
	}
    }
    FreeVector(vv, 1, n);
}


/*
 *------------------------------------------------------------------------------
 *
 *  NAME
 *		c_lubksb	complex back substitution
 *
 *  RETURN VALUE
 *		b		solution vector
 *
 *  ARGUMENTS
 *		a		n by n matrix to be solved
 *		n		matrix dimensions
 *		indx	vector holding the row permutations (comes for c_ludcmp)
 *		b[]		sets as input right rand side vector b, returns the solution
 *						vector
 *
 *  DESCRIPTION
 *		Complex back substitution. This routines is used in combination with c_ludcmp
 *		to solve the system of complex linear equations.
 *
 *		For the comlete description refer to the "Numerical Recipes in C" by
 *		William H.Press, Saul A.Teukolsky, William T.Vettering and
 *		    Brian P.Flannery
 *
 *------------------------------------------------------------------------------
 */
void
MathLib::Clubksb(complex ** a, int n, int *indx, complex b[])
{
    int             i, ii = 0, ip, j;
    complex         temp, sum;

    for (i = 1; i <= n; i++) {
	ip = indx[i];
	sum = b[ip];
	b[ip] = b[i];
	if (ii)
	    for (j = ii; j <= i - 1; j++) {
		temp = Cmul(a[i][j], b[j]);
		sum = Csub(sum, temp);
	    }
	else if (Cabs(sum))
	    ii = i;
	b[i] = sum;
    }
    for (i = n; i >= 1; i--) {
	sum = b[i];
	for (j = i + 1; j <= n; j++) {
	    temp = Cmul(a[i][j], b[j]);
	    sum = Csub(sum, temp);
	}
	b[i] = Cdiv(sum, a[i][i]);
    }
}

/*
 *------------------------------------------------------------------------------
 *
 *  NAME
 *		do_csolv		complex matrix solver
 *
 *  RETURN VALUE
 *		b		contains the solution vector
 *
 *  ARGUMENTS
 *		c			input square matrix
 *		n			matrix dimensions
 *		b			right hand side of the linear equations
 *
 *  DESCRIPTION
 *		The following routines returns the solution of a system of linear equations.
 *
 *			Ax = b
 *
 *		The solution is placed into vector b.
 *
 *		For the comlete description refer to the "Numerical Recipes in C" by
 *		William H.Press, Saul A.Teukolsky, William T.Vettering and
 *		    Brian P.Flannery
 *
 *	CALLED ROUTINES
 *
 *		ivector
 *		vector
 *		c_lubksb
 *		c_ludcmp
 *
 *------------------------------------------------------------------------------
 */

void
MathLib::DoCsolv(complex ** c, int n, complex ** b, int m)
{
    int            *indx, k, l;
    complex        *x, p;

    indx = IVector(1, NP);
    x = CVector(1, NP2);


/* Do LU decomposition */
    Cludcmp(c, n, indx, &p);
/* Solve equations for each right-hand vector */
    for (k = 1; k <= m; k++) {
	for (l = 1; l <= n; l++)
	    x[l] = b[l][k];
	Clubksb(c, n, indx, x);
	for (l = 1; l <= n; l++)
	    b[l][k] = x[l];
    }
    FreeCVector(x, 1, NP2);
    FreeIVector(indx, 1, NP);
}

/*  Internal function
 *------------------------------------------------------------------------------
 *
 *  NAME
 *		_get_error_terms		compute  1port error terms
 *
 *  RETURN VALUE
 *		error_terms		returned error terms (3 complex data points)
 *
 *  ARGUMENTS
 *		gam_meas		measured data
 *		gam_act			actual data (from standard file)
 *		err_terms		returned error terms
 *
 *  DESCRIPTION
 *		Returns three point error terms computed during the single port
 *		RF vector calibration.
 *
 *	CALLED ROUTINES
 *		Sub
 *		Mul
 *		_do_solv
 *
 *
 *------------------------------------------------------------------------------
 */
void MathLib::GetErrorTerms( const CComplex msr[], const CComplex act[], CComplex err_terms[] )
{
    complex	**a = CMatrix( 1, NP, 1, NP2 ),
			**b = CMatrix( 1, NP, 1, NP2 );

	for ( unsigned int i = 0;  i < 3;  i++ )
	{
		a[i+1][1].real = act[i].Re();
		a[i+1][1].imag = act[i].Im();
		a[i+1][2] = Complex(1, 0);
		CComplex cT = -act[i] * msr[i];
		a[i+1][3].real = cT.Re();
		a[i+1][3].imag = cT.Im();
	    b[i+1][1].real = msr[i].Re();
	    b[i+1][1].imag = msr[i].Im();
	}

    DoCsolv( a, 3, b, 1 );

    err_terms[0] = CComplex(b[2][1]);
    err_terms[1] = CComplex(b[1][1]) - CComplex(b[2][1]) * CComplex(b[3][1]);
    err_terms[2] = -CComplex(b[3][1]);

    FreeCMatrix( b, 1, NP, 1, NP2);
    FreeCMatrix( a, 1, NP, 1, NP2);
}


double MathLib::CalcWhiteNoisePower( float *power, unsigned int StartBin, unsigned int Nbins, double Ppeak_Pave )
{
	// The function calculates total power of "Nbins" in "power" frequency domain array starting from "StartBin".
	// It is designed to calculate power of white noise so it expects even power distribution over frequency range.
	// If there is a high power peak at some frequency bin it is replaced with the power average over the whole range.
	// The replacement takes place when power of bin is "Ppeak_Pave" times greater than the average power.
	// Since each replacement changes total bandwidth power the algorithm passes several times through
	// the whole bandwidth until change of total power during the last pass is less than 1%
	// NOTE: changes "power" array.
	double Ptotal = 0.0;

	if ( !power )
		return Ptotal;

	unsigned int f, EndBin = StartBin + Nbins;

	for ( f = StartBin;  f < EndBin;  f++ )
		Ptotal += power[f];

	double PperBin = Ptotal/Nbins, Pthreshold = Ppeak_Pave*PperBin,
		Nbins_div_Nbins_1 = (double)Nbins / (Nbins - 1);

	for ( unsigned int pass = 0;  pass < 10;  pass++ )
	{
		double Ptotal_prev = Ptotal;

		for ( f = StartBin;  f < EndBin;  f++ )
		{
			if ( power[f] > Pthreshold )
			{
				// { Ptotal_new = Ptotal_prev - power[f] + PperBin_new					   Nbins
				// {													==> Ptotal_new = --------- * ( Ptotal_prev - power[f] )
				// { PperBin_new = Ptotal_new / Nbins									 Nbins - 1
				Ptotal = Nbins_div_Nbins_1 * (Ptotal - power[f]);
				PperBin = power[f] = Ptotal / Nbins;
			}
		}

		if ( (Ptotal_prev-Ptotal)/Ptotal_prev < 0.01 )
			break;
	}

	return Ptotal;
}
