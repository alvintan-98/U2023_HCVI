#if _MSC_VER > 1000
#pragma once
#endif
#ifndef MATHLIB_CCOMPLEX_H
#define MATHLIB_CCOMPLEX_H
//#pragma message( "CComplex.h" )
#include "MathLib.h"
#include <string.h> 
#include <stdlib.h>
#include <math.h>
#include <stdio.h>

#ifdef WIN32
	#ifdef DSP_MATH_DLL_EXPORTS
		#define DSP_MATH_DLL __declspec(dllexport)
	#else
		#define DSP_MATH_DLL __declspec(dllimport)
	#endif
#else
	#define DSP_MATH_DLL
#endif


class DSP_MATH_DLL CComplex  
{
	double m_Re;
	double m_Im;

public:
	CComplex();
	CComplex( double Re, double Im );
	CComplex( const double c[2] );	// c[0] - real, c[1] - imaginary
	CComplex( const float c[2] );	// c[0] - real, c[1] - imaginary
	CComplex( const CComplex& x );
	CComplex( const ::complex& x );
	~CComplex();
	CComplex& operator=( const CComplex& x );
	CComplex& operator+=( const CComplex& x );
	CComplex& operator-=( const CComplex& x );
	CComplex& operator*=( const CComplex& x );
	CComplex& operator*=( double x );
	CComplex& operator/=( const CComplex& x );
	CComplex& operator/=( double x );
	CComplex operator+( const CComplex& x ) const;
	CComplex operator-( const CComplex& x ) const;
	CComplex operator*( const CComplex& x ) const;
	CComplex operator*( double x ) const;
	CComplex operator/( const CComplex& x ) const;
	CComplex operator/( double x ) const;
	CComplex operator-() const;

	CComplex Conj() const;

	double Re() const {return m_Re;}
	double Im() const {return m_Im;}
	double Abs() const;
	double Square() const;
	double GetPhase() const;
	void ConvertToPolarRad();	// convert from Cartesian to polar with phase in radians
	void ConvertToPolarDeg();	// convert from Cartesian to polar with phase in degrees
	static CComplex InterpolatePolar( const CComplex& a, const CComplex& b, double f1, double f2, double freq );
	static CComplex InterpolateCartesian( const CComplex& a, const CComplex& b, double coef = 0.5 );
};

#include <vector>
using std::vector;
#if defined(WIN32)
#pragma warning( push )
#pragma warning( disable: 4251 )
#endif
class DSP_MATH_DLL CComplexArr : public vector<CComplex>
{
public:
	CComplexArr() {}
	CComplexArr( const CComplexArr &x ) : vector<CComplex>(x) {}
	virtual ~CComplexArr() {}
	CComplexArr& operator=( const CComplexArr &x ) {vector<CComplex>::operator=(x); return *this;}
};
#if defined(WIN32)
#pragma warning( pop )
#endif

#endif // MATHLIB_CCOMPLEX_H
