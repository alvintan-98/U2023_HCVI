#ifndef MATHLIB_H
#define MATHLIB_H

#define _USE_MATH_DEFINES
#include <stdint.h>

#ifdef WIN32
	#ifdef DSP_MATH_DLL_EXPORTS
		#define DSP_MATH_DLL __declspec(dllexport)
	#else
		#define DSP_MATH_DLL __declspec(dllimport)
	#endif
#else
	#define DSP_MATH_DLL
#endif

#ifdef WIN32
//warning C4244: '=' : conversion from 'float' to 'float', possible loss of data
#pragma warning ( disable : 4244 )
//warning C4305: 'initializing' : truncation from 'const float' to 'float'
#pragma warning ( disable : 4305 )
#endif
///////////////////////////////////////////////////////////////////////////
///				sp_ffr4													///
///////////////////////////////////////////////////////////////////////////
typedef int				I31; 

#define SQR(a) ((a)*(a))
#define SIGN(a,b) ((b) >= 0.0 ? fabs(a) : -fabs(a))
#define SWAP(a,b) { swap=(a);(a)=(b);(b)=swap;}

#define nrerror(str) printf("%s\n", str)

#define IA 16807
#define IM 2147483647
#define AM (1.0/IM)
#define IQ 127773
#define IR 2836
#define NTAB 32
#define NDIV (1+(IM-1)/NTAB)
#define EPS 1.2e-7
#define RNMX (1.0-EPS)
#define NR_END 1
#define FREE_ARG char*
#define NPTS_MEAS	16384
#define NP 3
#define NP2 (2*NP)


#ifndef COMPLEX_DEFINED
typedef struct {
    float real;
    float imag;
}complex;
#define  COMPLEX_DEFINED
#endif

typedef struct {
	::complex s11;
	::complex s12;
	::complex s21;
	::complex s22;
} SParam;

typedef struct {
	::complex t11;
	::complex t12;
	::complex t21;
	::complex t22;
} TParam;

class CComplex;

class DSP_MATH_DLL MathLib
{
public:
    MathLib();
    ~MathLib();
	static void InitCoeffTable( unsigned int n );
	static void Rfft( const float *src, float *dst, unsigned int n );

	static void Cfftb(float*, float*, unsigned int, int);
	static void Tblgen(int);
	static void Cfftsm(float*, int, int, int, int);
	static void CfftInPlace(float* c, unsigned int n, int f);
	static void Bitr(float*, int);

	static void RfftInPlace(float*, unsigned int, int);
	static void Rfftb (float*, float*, unsigned int, int);
	static void Freal (int, float*, float*, float*, int);

	static CComplex DFT( const float *fArr, unsigned int Npnts, unsigned int BinNum );
	static void PwrFFT( unsigned int Npoints, const float *Tarr, float *Parr, bool avgPwr = true );


	static void Cvmul (float*, int, float*, int, float*, int, int, int);
	static void Ireal (int, float*, float*, float*, int); 
	static void Four1 (float *, int, int);
//	static void Four1 (float *, int, int);

	static bool FindOverranges( const float fArr[], unsigned int Npnts, float AmpltdThreshold = 0.95 );
	static double CalcWhiteNoisePower( float *power, unsigned int StartBin, unsigned int Nbins, double Ppeak_Pave );

    static void FreeTables(void);

///////////////////////////////////////////////////////////////////////////
///				end of sp_ffr4											///
///////////////////////////////////////////////////////////////////////////


///////////////////////////////////////////////////////////////////////////
///				curveFit												///
///////////////////////////////////////////////////////////////////////////
private:
//	void nrerror(char error_text[]);
	static float *Vector(signed int nl, signed int nh);
	static int *IVector(signed int nl, signed int nh);
	static ::complex *CVector(signed int nl, signed int nh);
// made public	static float **Matrix(long nrl, long nrh, long ncl, long nch);
	static ::complex ** CMatrix(signed int nrl, signed int nrh, signed int ncl, signed int nch);
	static float **ConvertMatrix(float *a, signed int nrl, signed int nrh, signed int ncl, signed int nch);
	static void FreeVector(float *v, signed int nl, signed int nh);
	static void FreeIVector(int *v, signed int nl, signed int nh);
	static void FreeCVector(::complex *v, signed int nl, signed int nh);
// made public	static void FreeMatrix(float **m, long nrl, long nrh, long ncl, long nch);
	static void FreeCMatrix(::complex **m, signed int nrl, signed int nrh, signed int ncl, signed int nch);
	static unsigned int  m_coeffTableSize;
	static unsigned int  tblsize;
	static float *m_coeff_table;
	static float fft_tbuf[2048];
	static float *wtable;
 	static intptr_t fftwts_tab[4];	// 32_to_64_porting


///////////////////////////////////////////////////////////////////////////
///				end of curveFit											///
///////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////
///				Complex math.											///
///////////////////////////////////////////////////////////////////////////

public:
	static ::complex Csub(::complex a, ::complex b);
	static ::complex Cmul(::complex a, ::complex b);
	static ::complex Complex(float re, float im);
	static ::complex Cdiv(::complex a, ::complex b);
	static float  Cabs(::complex z);

///////////////////////////////////////////////////////////////////////////
///				end of ComplexMath										///
///////////////////////////////////////////////////////////////////////////


///////////////////////////////////////////////////////////////////////////
///				S, T parametrs.											///
///////////////////////////////////////////////////////////////////////////
////////////////////RF MATH/////////////////////////////////////////////
	static void Clubksb(::complex ** a, int n, int *indx, ::complex b[]);
	static void Cludcmp(::complex ** a, int n, int *indx, ::complex * d);
	static void DoCsolv(::complex ** c, int n, ::complex ** b, int m);
	static void GetErrorTerms( const CComplex msr[], const CComplex act[], CComplex err_terms[] );
};

extern DSP_MATH_DLL MathLib mathLib;
#endif
