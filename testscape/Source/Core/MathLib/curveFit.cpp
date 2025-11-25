#include <stddef.h>
#include <malloc.h>
#include "MathLib.h"
#include <string.h> 
#include <stdlib.h>
#include <math.h>
#include <stdio.h>



/*
void 
MathLib::nrerror(char error_text[])
{
	fprintf(stderr,"Numerical Recipes run-time error...\n");
	fprintf(stderr,"%s\n",error_text);
	fprintf(stderr,"...now exiting to system...\n");
	exit(1);
}
*/

float *
MathLib::Vector(signed int nl, signed int nh)
/* allocate a float vector with subscript range v[nl..nh] */
{
	float *v;

	v=(float *)malloc((size_t) ((nh-nl+1+NR_END)*sizeof(float)));
	if (!v) nrerror("allocation failure in vector()");
	return v+NR_END-nl;
}


int *
MathLib::IVector(signed int nl, signed int nh)
/* allocate an int vector with subscript range v[nl..nh] */
{
	int *v;

	v=(int *)malloc((size_t) ((nh-nl+1+NR_END)*sizeof(int)));
	if (!v) nrerror("allocation failure in ivector()");
	return v+NR_END-nl;
}


complex *
MathLib::CVector(signed int nl, signed int nh)
/* allocate an unsigned char vector with subscript range v[nl..nh] */
{
	complex *v;

	v=(complex *)malloc((size_t) ((nh-nl+1+NR_END)*sizeof(complex)));
	if (!v) nrerror("allocation failure in cvector()");
	return v-nl+NR_END;
}


/* 
 *------------------------------------------------------------------------------
 *
 *  NAME		
 *		_cmatrix			allocate complex matrix
 *
 *  RETURN VALUE
 *		address of the allocated matrix
 *		
 *  ARGUMENTS
 *		nrl			row index low
 *		nrl			row index high
 *		ncl			column index low
 *		ncl			column index high
 *
 *  DESCRIPTION
 *		Allocated a complex float precision matrix specified by two pairs of indices:
 *		row[nrl:nrh], colunm[ncl:nch].
 *
 *------------------------------------------------------------------------------
 */

complex        **
MathLib::CMatrix(signed int nrl, signed int nrh, signed int ncl, signed int nch)
/* allocate a complex float matrix with subscript range m[nrl..nrh][ncl..nch] */
{
    signed int            i, nrow = nrh - nrl + 1, ncol = nch - ncl + 1;
    complex        **m;

    /* allocate pointers to rows */
    m = (complex **) malloc((size_t) ((nrow + NR_END) * sizeof(complex *)));
    if (!m)
	nrerror("allocation failure 1 in matrix()");
    m += NR_END;
    m -= nrl;

    /* allocate rows and set pointers to them */
    m[nrl] = (complex *) malloc((size_t) ((nrow * ncol + NR_END) * sizeof(complex)));
    if (!m[nrl])
	nrerror("allocation failure 2 in matrix()");
    m[nrl] += NR_END;
    m[nrl] -= ncl;

    for (i = nrl + 1; i <= nrh; i++)
	m[i] = m[i - 1] + ncol;

    /* return pointer to array of pointers to rows */
    return m;
}


void 
MathLib::FreeVector(float *v, signed int nl, signed int nh)
/* free a float vector allocated with vector() */
{
	free((FREE_ARG) (v+nl-NR_END));
}


void 
MathLib::FreeIVector(int *v, signed int nl, signed int nh)
/* free an int vector allocated with ivector() */
{
	free((FREE_ARG) (v+nl-NR_END));
}


void 
MathLib::FreeCVector(complex *v, signed int nl, signed int nh)
/* free an unsigned char vector allocated with cvector() */
{
	free((FREE_ARG) (v+nl-NR_END));
}


/*  
 *------------------------------------------------------------------------------
 *
 *  NAME		_free_cmatrix
 *
 *  RETURN VALUE
 *		none
 *		
 *  ARGUMENTS
 *		m			matrix to free
 *		nrl			row index low
 *		nrh			row index high
 *		ncl			column index low
 *		nch			column index high
 *
 *  DESCRIPTION
 *		Frees 2-d matrix specified by its location and two sets of dimensions.
 *		It is assumed that the matrix was previously allocated by _cmatrix.
 *
 *------------------------------------------------------------------------------
 */

void 
MathLib::FreeCMatrix(complex **m, signed int nrl, signed int nrh, signed int ncl, signed int nch)
/* free a complex float matrix allocated by _cmatrix() */
{
    free((FREE_ARG) (m[nrl] + ncl - NR_END));
    free((FREE_ARG) (m + nrl - NR_END));
}


