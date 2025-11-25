#include <assert.h>
#include <string.h> 
#include <stdlib.h>
#include <math.h>
#include <stdio.h>
#include "CComplex.h"

// ******************************************************************
// * 05/31/00	JC	Added override Shift for int and short
// ******************************************************************

MathLib mathLib;
float MathLib::fft_tbuf[2048];
intptr_t MathLib::fftwts_tab[4];	// 32_to_64_porting

unsigned int MathLib::tblsize = 0;
float *MathLib::wtable = 0;

unsigned int MathLib::m_coeffTableSize = 0;
float *MathLib::m_coeff_table = 0;

MathLib::MathLib()
{
}

MathLib::~MathLib()
{
	FreeTables();
}

/*-------------------------------------------------------------------
 *
 *  FUNCTION:  Rfft
 *  
 *  ABSTRACT:
 *		Real Forward Fourier Transform
 *  
 *  INPUTS:
 *		src		input vector
 *		dst		output vector
 *		n		transform size
 *
 *
 *  RETURNS
 *     
 *
 *-----------------------------------------------------------------*/

void MathLib::Rfft( const float *src, float *dst, unsigned int n )
{
	if ( src == dst )
		RfftInPlace( dst, n, 1 );
	else
		Rfftb( const_cast<float*>(src), dst, n, 1 );

	for ( unsigned int i = 0;  i < n;  i++ )	// 3/23/00 JC
		dst[i] *= 0.5;
}


void
MathLib::Cfftb ( float *c, float *d, unsigned int n, I31    f)
{
   int     i, j, log2m, log2n, log2n1, log2n2, mvn, n1, n2;
   int     findex, iindex, mindex, oindex, windex;
   float   *w;

/* check table */
   if(tblsize < n)
	Tblgen (n);
 
   if (n <= 1024) {
      j = n << 1;
      for (i=0; i<j; i++)
         d[i] = c[i];
      Cfftsm ( d, 2, n, f, 1 );
   }

   else {

      switch (n) {

/***
      case 128:
         log2n1 = 3;
         log2n2 = 4;
         break;
      case 256:
         log2n1 = 4;
         log2n2 = 4;
         break;
      case 512:
         log2n1 = 4;
         log2n2 = 5;
         break;
      case 1024:
         log2n1 = 5;
         log2n2 = 5;
         break;
      case 2048:
         log2n1 = 5;
         log2n2 = 6;
         break;
 ***/

      case 2048:
         log2n1 = 6;
         log2n2 = 5;
         break;
      case 4096:
         log2n1 = 6;
         log2n2 = 6;
         break;
      case 8192:
         log2n1 = 6;
         log2n2 = 7;
         break;
      case 16384:
         log2n1 = 7;
         log2n2 = 7;
         break;
      case 32768:
         log2n1 = 6;
         log2n2 = 9;
         break;
      case 65536:
         log2n1 = 6;
         log2n2 = 10;
         break;
      case 131072:
         log2n1 = 7;
         log2n2 = 10;
         break;
      case 262144:
         log2n1 = 8;
         log2n2 = 10;
         break;
      case 524288:
         log2n1 = 9;
         log2n2 = 10;
         break;
      case 1048576:
         log2n1 = 10;
         log2n2 = 10;
         break;
      default:
         return;
      }

      log2n = log2n1 + log2n2;
      n1 = 1 << log2n1;
      n2 = 1 << log2n2;
      w = (float *) (fftwts_tab[0]);
      log2m = (int)fftwts_tab[3];	// 32_to_64_porting
      mvn = 2 << (log2m - log2n);

      findex = 0;
      for (i=0; i<n2; i++) {
         Cfftsm ( &c[findex], (n2 << 1), n1, f, 1 );
         findex += 2;
      }

      mindex = 0;
      findex = 0;
      windex = 0;
      for (i=0; i<n1; i++) {
         Cvmul ( w, windex, &c[mindex], 2, &c[mindex], 2, n2, -f );
         Cfftsm ( &c[mindex], 2, n2, f, 1 );
         iindex = mindex;
         oindex = findex;
         for (j=0; j<n2; j++) {
            d[oindex] = c[iindex];
            d[oindex+1] = c[iindex+1];
            iindex += 2;
            oindex += (n1 << 1);
         }
         mindex += (n2 << 1);
         findex += 2;
         windex += mvn;
      }
   }

	if (f == -1)
	{
		for( unsigned int i = 0;  i < (n<<1);  i++ )
			d[i] /= n;
	}
}


void
MathLib::CfftInPlace ( float *c, unsigned int n, I31   f)
{
   int     i, j, log2m, log2n, log2n1, log2n2, log2mvn, n1, n2;
   int     findex, mindex, windex;
   float   *w;

/* check table */
   if(tblsize < n)
        Tblgen (n);
 
   if (n <= 1024) {
      Cfftsm ( c, 2, n, f, 1 );
   }

   else {

      switch (n) {

/***
      case 64:
         log2n1 = 3;
         log2n2 = 3;
         break;
      case 128:
         log2n1 = 3;
         log2n2 = 4;
         break;
      case 256:
         log2n1 = 4;
         log2n2 = 4;
         break;
      case 512:
         log2n1 = 4;
         log2n2 = 5;
         break;
      case 1024:
         log2n1 = 5;
         log2n2 = 5;
         break;
      case 2048:
         log2n1 = 6;
         log2n2 = 5;
         break;
 ***/

      case 2048:
         log2n1 = 5;
         log2n2 = 6;
         break;
      case 4096:
         log2n1 = 6;
         log2n2 = 6;
         break;
      case 8192:
         log2n1 = 6;
         log2n2 = 7;
         break;
      case 16384:
         log2n1 = 7;
         log2n2 = 7;
         break;
      case 32768:
         log2n1 = 8;
         log2n2 = 7;
         break;
      case 65536:
         log2n1 = 8;
         log2n2 = 8;
         break;
      case 131072:
         log2n1 = 10;
         log2n2 = 7;
         break;
      case 262144:
         log2n1 = 9;
         log2n2 = 9;
         break;
      case 524288:
         log2n1 = 10;
         log2n2 = 9;
         break;
      case 1048576:
         log2n1 = 10;
         log2n2 = 10;
         break;
      default:
         return;
      }

      log2n = log2n1 + log2n2;
      n1 = 1 << log2n1;
      n2 = 1 << log2n2;
      w = (float *) (fftwts_tab[0]);
      log2m = (int)fftwts_tab[3];		// 32_to_64_porting
      log2mvn = log2m - log2n;

      findex = 0;
      for (i=0; i<n2; i++) {
         Cfftsm ( &c[findex], (n2 << 1), n1, f, 0 );
         findex += 2;
      }

      mindex = 0;
      windex = 0;
      for (i=0; i<n1; i++) {
         if (i > 0) {
            mindex += (n2 << 1);
            j = n1 << log2mvn;
            while ( j <= windex ) {
               windex -= j;
               j >>= 1;
            }
            windex += j;
         }
         Cvmul ( w, windex, &c[mindex], 2, &c[mindex], 2, n2, -f );
         Cfftsm ( &c[mindex], 2, n2, f, 0 );
      }

      Bitr ( c, log2n );
   }

	if (f == -1)
	{
		for( unsigned int i = 0;  i < (n<<1);  i++ )
			c[i] /= n;
	}
}


void
MathLib::Rfftb ( float *c, float *d, unsigned int n, I31    f)
{
   int   i, log2m, log2mvn, log2n, winc;
   float *w;
   float ar, ai, gr, gi, xr, xi;

 /* check table */
   if(tblsize < 2*n)
	Tblgen (2*n);

   log2n = 0;
   i = n >> 1;
   while (i) {
      ++log2n;
      i >>= 1;
   }
   w = (float *) (fftwts_tab[0]);
   log2m = (int)fftwts_tab[3];		// 32_to_64_porting
   log2mvn = log2m - log2n;
   winc = 2 << log2mvn;

   if (f >= 0) {
      Cfftb (c, d, (n>>1), f);
      ar = d[0];
      ai = d[1];
      gr = ar + ar;
      gi = ai + ai;
      xr = gr + gi;
      xi = gr - gi;
      d[0] = xr;
      d[1] = xi;
      Freal ( (n>>2), &d[2], &d[n-2], &w[winc], winc );
   }
   else {
      ar = c[0];
      ai = c[1];
      xr = ar + ai;
      xi = ar - ai;
      c[0] = xr;
      c[1] = xi;
      Ireal ( (n>>2), &c[2], &c[n-2], &w[winc], winc );
      Cfftb (c, d, (n>>1), f);
   }
}


void
MathLib::RfftInPlace ( float *c, unsigned int n, I31    f)
{
   int   i, log2m, log2mvn, log2n, winc;
   float *w;
   float ar, ai, gr, gi, xr, xi;

  /* check table */
   if(tblsize < 2*n)
	Tblgen (2*n);

   log2n = 0;
   i = n >> 1;
   while (i) {
      ++log2n;
      i >>= 1;
   }
   w = (float *) (fftwts_tab[0]);
   log2m = (int)fftwts_tab[3];		// 32_to_64_porting
   log2mvn = log2m - log2n;
   winc = 2 << log2mvn;

   if (f >= 0) {
      CfftInPlace (c, (n>>1), f);
      ar = c[0];
      ai = c[1];
      gr = ar + ar;
      gi = ai + ai;
      xr = gr + gi;
      xi = gr - gi;
      c[0] = xr;
      c[1] = xi;
      Freal ( (n>>2), &c[2], &c[n-2], &w[winc], winc );
   }
   else {
      ar = c[0];
      ai = c[1];
      xr = ar + ai;
      xi = ar - ai;
      c[0] = xr;
      c[1] = xi;
      Ireal ( (n>>2), &c[2], &c[n-2], &w[winc], winc );
      CfftInPlace (c, (n>>1), f);
   }
}




void
MathLib::Cfftsm( float *c, int    stride, int    n, I31    f, int    brflag)

{

   int   i, j, k, log2n, log2m, log2mvn;
   int   loopcnt, passcnt;
   int   coff, maskc, maskw, stcoff, winc, woff;
   float *tptr, *w, *wptr;
   float a0r,a0i,a1r,a1i,a2r,a2i,a3r,a3i,a4r,a4i,a5r,a5i,a6r,a6i,a7r,a7i;
   float d1r, d1i, d2r, d2i;
   float em4r, em4i, em7r, em7i;
   float m2r, m2i, m3r, m3i, m5r, m5i;
   float p1r, p1i, p2r, p2i;
   float s1r, s1i, s2r, s2i, s3r, s3i, s4r, s4i;
   float t1r,t1i,t2r,t2i,t3r,t3i,t4r,t4i,t5r,t5i,t6r,t6i,t7r,t7i,t8r,t8i;
   float rr1, ii1, ri1, ir1, rr2, ii2, ri2, ir2, rr3, ii3, ri3, ir3;
   float w1r, w1i, w2r, w2i, w3r, w3i;
   float x1r, x1i, x2r, x2i, x3r, x3i;
   float y0r,y0i,y1r,y1i,y2r,y2i,y3r,y3i,y4r,y4i,y5r,y5i,y6r,y6i,y7r,y7i;
   float rad2v2 = 0.70710678118654752440;      /* = SQRT (2) / 2 */

   j = 0;
   k = 0;
   for (i=0; i<n; i++) {
      fft_tbuf[j] = c[k];
      fft_tbuf[j+1] = c[k+1];
      j += 2;
      k += stride;
   }

   log2n = 0;
   i = n >> 1;
   while (i) {
      ++log2n;
      i >>= 1;
   }
   log2m = (int)fftwts_tab[3];	// 32_to_64_porting
   log2mvn = log2m - log2n;
   coff = n >> 1;
   maskc = n + coff;
   w = (float *) (fftwts_tab[0]);
   maskw = coff << log2mvn;
   winc = 2 << log2mvn;
   passcnt = (log2n >> 1) - 1;
   loopcnt = n >> 2;

/***
   printf ("log2n = %ld   log2m = %ld\n", log2n, log2m);
   printf ("coff = %ld   maskc = %08lx\n", coff, maskc);
   printf ("maskw = %08lx   winc = %ld\n", maskw, winc);
   printf ("passcnt = %ld   loopcnt = %ld\n", passcnt, loopcnt);
   printf ("cr[0] = %f   ci[0] = %f\n", fft_tbuf[0],
          fft_tbuf[1]);
   printf ("wr[0] = %f   wi[0] = %f\n", w[0], w[1]);
 ***/

   for (i=0; i<passcnt; i++) {
      stcoff = 0;
      woff = 0;
      for (j=0; j<loopcnt; j++) {
         tptr = fft_tbuf;
         a0r = *(tptr += stcoff);
         a0i = *(tptr + 1);
         a1r = *(tptr += coff);
         a1i = *(tptr + 1);
         a2r = *(tptr += coff);
         a2i = *(tptr + 1);
         a3r = *(tptr += coff);
         a3i = *(tptr + 1);
         m2r = a0r - a2r;
         m2i = a0i - a2i;
         t1r = a0r + a2r;
         t1i = a0i + a2i;
         t2r = a1r + a3r;
         t2i = a1i + a3i;
         if ( f == 1 ) {
            m3r = a1i - a3i;
            m3i = a3r - a1r;
         }
         else {
            m3r = a3i - a1i;
            m3i = a1r - a3r;
         }
         y0r = t1r + t2r;
         y0i = t1i + t2i;
         x1r = m2r + m3r;
         x1i = m2i + m3i;
         x2r = t1r - t2r;
         x2i = t1i - t2i;
         x3r = m2r - m3r;
         x3i = m2i - m3i;
         wptr = w;
         w1r = *(wptr += woff);
         w1i = *(wptr + 1);
         w2r = *(wptr += woff);
         w2i = *(wptr + 1);
         w3r = *(wptr += woff);
         w3i = *(wptr + 1);
         rr1 = w1r * x1r;
         ii1 = w1i * x1i;
         ri1 = w1r * x1i;
         ir1 = w1i * x1r;
         rr2 = w2r * x2r;
         ii2 = w2i * x2i;
         ri2 = w2r * x2i;
         ir2 = w2i * x2r;
         rr3 = w3r * x3r;
         ii3 = w3i * x3i;
         ri3 = w3r * x3i;
         ir3 = w3i * x3r;
         if ( f == 1 ) {
            y1r = rr1 + ii1;
            y1i = ri1 - ir1;
            y2r = rr2 + ii2;
            y2i = ri2 - ir2;
            y3r = rr3 + ii3;
            y3i = ri3 - ir3;
         }
         else {
            y1r = rr1 - ii1;
            y1i = ri1 + ir1;
            y2r = rr2 - ii2;
            y2i = ri2 + ir2;
            y3r = rr3 - ii3;
            y3i = ri3 + ir3;
         }
         tptr = fft_tbuf;
         *(tptr += stcoff) = y0r;
         *(tptr + 1) = y0i;
         *(tptr += coff) = y2r;
         *(tptr + 1) = y2i;
         *(tptr += coff) = y1r;
         *(tptr + 1) = y1i;
         *(tptr += coff) = y3r;
         *(tptr + 1) = y3i;

         stcoff |= maskc;
         stcoff += 2;
         stcoff &= ~maskc;
         woff += winc;
         woff &= ~maskw;
      }
      coff >>= 2;
      maskc >>= 2;
      winc <<= 2;
   }

   if ( coff == 2 ) {                        /* Last pass radix 4 */
      stcoff = 0;
      for (j=0; j<loopcnt; j++) {
         tptr = fft_tbuf;
         a0r = *(tptr += stcoff);
         a0i = *(tptr + 1);
         a1r = *(tptr += 2);
         a1i = *(tptr + 1);
         a2r = *(tptr += 2);
         a2i = *(tptr + 1);
         a3r = *(tptr += 2);
         a3i = *(tptr + 1);
         m2r = a0r - a2r;
         m2i = a0i - a2i;
         t1r = a0r + a2r;
         t1i = a0i + a2i;
         t2r = a1r + a3r;
         t2i = a1i + a3i;
         if ( f == 1 ) {
            m3r = a1i - a3i;
            m3i = a3r - a1r;
         }
         else {
            m3r = a3i - a1i;
            m3i = a1r - a3r;
         }
         y0r = t1r + t2r;
         y0i = t1i + t2i;
         y1r = m2r + m3r;
         y1i = m2i + m3i;
         y2r = t1r - t2r;
         y2i = t1i - t2i;
         y3r = m2r - m3r;
         y3i = m2i - m3i;
         tptr = fft_tbuf;
         *(tptr += stcoff) = y0r;
         *(tptr + 1) = y0i;
         *(tptr += 2) = y2r;
         *(tptr + 1) = y2i;
         *(tptr += 2) = y1r;
         *(tptr + 1) = y1i;
         *(tptr += 2) = y3r;
         *(tptr + 1) = y3i;

         stcoff += 8;
      }
   }
   else {                                    /* Last pass radix 8 */
      stcoff = 0;
      loopcnt >>= 1;
      for (j=0; j<loopcnt; j++) {
         tptr = fft_tbuf;
         a0r = *(tptr += stcoff);
         a0i = *(tptr + 1);
         a1r = *(tptr += 2);
         a1i = *(tptr + 1);
         a2r = *(tptr += 2);
         a2i = *(tptr + 1);
         a3r = *(tptr += 2);
         a3i = *(tptr + 1);
         a4r = *(tptr += 2);
         a4i = *(tptr + 1);
         a5r = *(tptr += 2);
         a5i = *(tptr + 1);
         a6r = *(tptr += 2);
         a6i = *(tptr + 1);
         a7r = *(tptr += 2);
         a7i = *(tptr + 1);
         t1r = a0r + a4r;
         t1i = a0i + a4i;
         t3r = a1r + a5r;
         t3i = a1i + a5i;
         t2r = a2r + a6r;
         t2i = a2i + a6i;
         t5r = a3r + a7r;
         t5i = a3i + a7i;
         t7r = t1r + t2r;
         t7i = t1i + t2i;
         t8r = t3r + t5r;
         t8i = t3i + t5i;
         m2r = t1r - t2r;
         m2i = t1i - t2i;
         if ( f == 1 ) {
            m5r = t3i - t5i;
            m5i = t5r - t3r;
         }
         else {
            m5r = t5i - t3i;
            m5i = t3r - t5r;
         }
         y0r = t7r + t8r;
         y0i = t7i + t8i;
         y4r = t7r - t8r;
         y4i = t7i - t8i;
         y2r = m2r + m5r;
         y2i = m2i + m5i;
         y6r = m2r - m5r;
         y6i = m2i - m5i;
         if ( f == 1 ) {
            t4r = a5r - a1r;
            t4i = a1i - a5i;
            t6r = a7r - a3r;
            t6i = a3i - a7i;
         }
         else {
            t4r = a1r - a5r;
            t4i = a5i - a1i;
            t6r = a3r - a7r;
            t6i = a7i - a3i;
         }
         d1r = a0r - a4r;
         d1i = a0i - a4i;
         if ( f == 1 ) {
            em4r = t6r - t4r;
            em4i = t4i - t6i;
            d2r = a6r - a2r;
            d2i = a2i - a6i;
         }
         else {
            em4r = t4r - t6r;
            em4i = t6i - t4i;
            d2r = a2r - a6r;
            d2i = a6i - a2i;
         }
         p1r = rad2v2 * em4r;
         p1i = rad2v2 * em4i;
         em7r = t4i + t6i;
         em7i = t4r + t6r;
         s1r = d1r + p1r;
         s2r = d1r - p1r;
         p2r = rad2v2 * em7r;
         p2i = rad2v2 * em7i;
         s1i = d1i + p1i;
         s2i = d1i - p1i;
         s3r = d2i + p2r;
         s4r = d2i - p2r;
         s3i = d2r + p2i;
         s4i = d2r - p2i;
         y1r = s1r + s3r;
         y1i = s1i + s3i;
         y5r = s2r + s4r;
         y5i = s2i + s4i;
         y3r = s2r - s4r;
         y3i = s2i - s4i;
         y7r = s1r - s3r;
         y7i = s1i - s3i;
         tptr = fft_tbuf;
         *(tptr += stcoff) = y0r;
         *(tptr + 1) = y0i;
         *(tptr += 2) = y4r;
         *(tptr + 1) = y4i;
         *(tptr += 2) = y2r;
         *(tptr + 1) = y2i;
         *(tptr += 2) = y6r;
         *(tptr + 1) = y6i;
         *(tptr += 2) = y1r;
         *(tptr + 1) = y1i;
         *(tptr += 2) = y5r;
         *(tptr + 1) = y5i;
         *(tptr += 2) = y3r;
         *(tptr + 1) = y3i;
         *(tptr += 2) = y7r;
         *(tptr + 1) = y7i;

         stcoff += 16;
      }
   }

   if ( brflag ) {
      tptr = fft_tbuf;
      Bitr ( tptr, log2n );
   }

   j = 0;
   k = 0;
   for (i=0; i<n; i++) {
      c[k] = fft_tbuf[j];
      c[k+1] = fft_tbuf[j+1];
      j += 2;
      k += stride;
   }
}

void
MathLib::Bitr( float *c, int    log2n)
{
   int   i, j, k, n, nm1;
   float tempr, tempi;

   n = 1 << log2n;
   nm1 = (n-1) << 1;
   j = 0;

   for (i=2; i<nm1; i+=2) {
      k = n;
      while ( k <= j ) {
         j -= k;
         k >>= 1;
      }
      j += k;
      if ( i < j ) {
         tempr = c[i];
         tempi = c[i+1];
         c[i] = c[j];
         c[i+1] = c[j+1];
         c[j] = tempr;
         c[j+1] = tempi;
      }
   }
}

void
MathLib::Freal ( int    n, float *top, float *bot, float *w, int    winc)

{
   int   i, j, k, woff;
   float ar, ai, br, bi, gr, gi, hr, hi;
   float wr, wi, wrgr, wigi, wrgi, wigr;
   float tr, ti, xr, xi, yr, yi;

   j = 0;
   k = 0;
   woff = 0;
   for (i=0; i<n; i++) {
      ar = top[j];
      ai = top[j+1];
      br = bot[k];
      bi = bot[k+1];
      gr = ai + bi;
      gi = br - ar;
      hr = ar + br;
      hi = ai - bi;
      wr = w[woff];
      wi = w[woff+1];
      wrgr = wr * gr;
      wigi = wi * gi;
      wrgi = wr * gi;
      wigr = wi * gr;
      tr = wrgr + wigi;
      ti = wrgi - wigr;
      xr = hr + tr;
      xi = hi + ti;
      yr = hr - tr;
      yi = ti - hi;
      bot[k] = yr;
      bot[k+1] = yi;
      top[j] = xr;
      top[j+1] = xi;
      woff += winc;
      j += 2;
      k -= 2;
   }
}

void
MathLib::Ireal ( int    n, float *top, float *bot, float *w, int    winc)
{
   int   i, j, k, woff;
   float ar, ai, br, bi, gr, gi, hr, hi;
   float wr, wi, wrgr, wigi, wrgi, wigr;
   float tr, ti, xr, xi, yr, yi;

   j = 0;
   k = 0;
   woff = 0;
   for (i=0; i<n; i++) {
      ar = top[j];
      ai = top[j+1];
      br = bot[k];
      bi = bot[k+1];
      gr = ai + bi;
      gi = ar - br;
      hr = ar + br;
      hi = ai - bi;
      wr = w[woff];
      wi = w[woff+1];
      wrgr = wr * gr;
      wigi = wi * gi;
      wrgi = wr * gi;
      wigr = wi * gr;
      tr = wrgr + wigi;
      ti = wrgi - wigr;
      xr = hr - tr;
      xi = hi + ti;
      yr = hr + tr;
      yi = ti - hi;
      bot[k] = yr;
      bot[k+1] = yi;
      top[j] = xr;
      top[j+1] = xi;
      woff += winc;
      j += 2;
      k -= 2;
   }
}

void MathLib::FreeTables()
{
    if ( m_coeffTableSize )
	{
		delete[] m_coeff_table;
		m_coeffTableSize = 0;
	}
		
    if ( wtable )
	{
		free( wtable );
		wtable = 0;
		tblsize = 0;
	}
}

void
MathLib::Tblgen (int n)
{	
   float theta,*wptr;
   int i,log2n;

   if (wtable != 0)
		free (wtable);
   wtable = (float*)malloc(sizeof(float)*n*2);

   log2n = 0;
   i = n >> 1;
   while (i) {
      ++log2n;
      i >>= 1;
   }
	tblsize = n;

	fftwts_tab[0] = reinterpret_cast<intptr_t>(wtable);		// 32_to_64_porting
	fftwts_tab[3] = log2n;

	wptr = wtable;
	for(i=0;i<n;i++) {
	  theta = (+6.28318530717959/n)*i;
	  *wptr++ = cos(theta);
	  *wptr++ = sin(theta);
	}
}
void 
MathLib::Cvmul (float *w, int winc, float *s, int sinc, float *d, int dinc, int n, int flag)
{
   int i;
   float sr,si, wr,wi, dr,di;
   float *wptr, *sptr, *dptr;

   sptr = s;
   dptr = d;
   wptr = w;
   
   for(i=0;i<n;i++) {
	wr = *wptr;
	wi = *(wptr+1);
	sr = *sptr;
	si = *(sptr+1);
	if (flag == -1)
	   wi = -wi;
	dr = sr*wr - si*wi;
	di = sr*wi + si*wr;
	*dptr = dr;
	*(dptr+1) = di;
	wptr = wptr + winc;
	sptr = sptr + sinc;
	dptr = dptr + dinc;
   }
}








// from: sp_dmod.cpp

/*------------------------------------------------------------
 * DATA DECLARATIONS STATIC
 */


/*------------------------------------------------------------
 * END MODULE DECLARATIONS
 */
                     
/*-------------------------------------------------------------------
 *
 *  FUNCTION:  Dfdt
 *  
 *  ABSTRACT:
 * 
 *
 *function z = dfdt(time_array)
 *% This function differentiates the time domain array time_array in the frequency domain and then
 *% goes back to time.
 *
 *y = fft(time_array);
 *
 *x = length(y);
 *v(1) = 0;
 *v(1+x/2) = 0;
 *for k = 2:x/2
 *	rl = real(y(k));
 *	im = imag(y(k));
 *	v(k) = (-im + j*rl)*(k-1)*2*pi/x;
 *	v(x-(k-2)) = conj(v(k));
 *end
 *% Back to time.
 *z =ifft(v);
 *
 *  INPUTS:
 *
 *
 *  RETURNS
 *     
 *
 *-----------------------------------------------------------------*/

/*-------------------------------------------------------------------
 *
 *  FUNCTION:  Shift
 *  
 *  ABSTRACT:
 *
 *function z = shift(time_array,n)
 *
 *x = length(time_array);
 *y = zeros(1,x);
 *z = y;
 *if n > 0
 *	y(1:x-n) = time_array(n+1:x);
 *	y(x-n+1:x) = time_array(1:n);
 *else
 *  n = abs(n);
 *  y(n+1:x) = time_array(1:x-n);
 *	y(1:n) = time_array(x-n+1:x);
 *end   
 *	z = y;
 *
 *  
 *  INPUTS:
 *
 *
 *  RETURNS
 *     
 *
 *-----------------------------------------------------------------*/





//	Checks given array for amplitude overranges.
//	false - no overranges,
//	true - at least one overrange detected
bool MathLib::FindOverranges( const float fArr[], unsigned int Npnts, float AmpltdThreshold )
{
	for ( unsigned int i = 0;  i < Npnts;  i++ )
		if ( fabs(fArr[i]) > AmpltdThreshold )	// see if signal amplitude exceeds 'AmpltdThreshold'
			return true;

	return false;
}

// Computes specifed frequency bin 'BinNum' of given real data array 'fArr' 'Npnts' points long.
// Static data array coeff_table[] must be initiated with cosine table.
CComplex MathLib::DFT( const float *fArr, unsigned int Npnts, unsigned int BinNum )
{
	double	xr = 0.0,
			xi = 0.0;

	if ( Npnts != m_coeffTableSize )
		InitCoeffTable( Npnts );

	unsigned int	isin = m_coeffTableSize / 4,
					icos = 0,
					incr = BinNum * (m_coeffTableSize / Npnts);

	// use fact that sin(x) = cos (pi/2 -x)
	for ( unsigned int i = 0;  i < Npnts;  i++, icos += incr, isin += incr )
	{
		// don't allow table index to cross 2pi boundary
		if ( icos >= m_coeffTableSize )
			icos = icos - m_coeffTableSize;

		if ( isin >= m_coeffTableSize )
			isin = isin - m_coeffTableSize;

		xr += fArr[i] * m_coeff_table[icos];
		xi += fArr[i] * m_coeff_table[isin];
	}

	xr /= Npnts;
	xi /= Npnts;

	return CComplex( xr, xi );
}


// This function takes in a time domain array and returns the magnitude frequency domain array in watts.
// The flag avgPwr allows the user to specify watts peak, or average power (vrms^2).
void MathLib::PwrFFT( unsigned int Npoints, const float *Tarr, float *Parr, bool avgPwr )
{
	float *Farr = new float[Npoints];
	unsigned int	i = 0, j = 0,
					sz = Npoints/2;
	float denom = sz * sz * (avgPwr ? 2.0 : 1.0);

	MathLib::Rfft( Tarr, Farr, Npoints );

	for ( ;  i < sz;  i++, j += 2 )
	{
		Parr[i] = (Farr[j]*Farr[j] + Farr[j+1]*Farr[j+1]) / denom;
	}

	delete[] Farr;
}

/* 
 *  DESCRIPTION
 *
 * 		This function inits coefficient table for the scalar measurement.
 *
 * 		It generates cosine table to be used for the computaion
 * 		of the single bin of the DFT transform.
 *		The table has the fixed size (NPTS_MEAS), and is allocated as the
 *		static data array.
 *
 *	CALLED ROUTINES
 *		cos()
 *-----------------------------------------------------------------------------
 */


void MathLib::InitCoeffTable( unsigned int Npnts )
{
	if ( m_coeffTableSize  &&  Npnts != m_coeffTableSize )
		delete[] m_coeff_table;

	m_coeff_table = new float[Npnts*sizeof(float)];
	assert( m_coeff_table );
	m_coeffTableSize = Npnts;

	double theta = -2.0 * M_PI / m_coeffTableSize;

	for ( unsigned int i = 0;  i < m_coeffTableSize;  i++ )
	{
		m_coeff_table[i] = cos( theta * i );
	}
}

