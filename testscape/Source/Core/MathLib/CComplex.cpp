#include "CComplex.h"
#define _USE_MATH_DEFINES
#include <math.h>


CComplex::CComplex()
{
	m_Re = m_Im = 0.0;
}

CComplex::CComplex( double Re, double Im )
{
	m_Re = Re;
	m_Im = Im;
}

CComplex::CComplex( const double c[2] )
{
	m_Re = c[0];
	m_Im = c[1];
}

CComplex::CComplex( const float c[2] )
{
	m_Re = c[0];
	m_Im = c[1];
}

CComplex::CComplex( const CComplex& x )
{
	*this = x;
}

CComplex::CComplex( const complex& x )
{
	m_Re = x.real;
	m_Im = x.imag;
}

CComplex::~CComplex()
{
}

CComplex& CComplex::operator=( const CComplex& x )
{
	m_Re = x.m_Re;
	m_Im = x.m_Im;
	return *this;
}

CComplex& CComplex::operator+=( const CComplex& x )
{
	m_Re += x.m_Re;
	m_Im += x.m_Im;
	return *this;
}

CComplex& CComplex::operator-=( const CComplex& x )
{
	m_Re -= x.m_Re;
	m_Im -= x.m_Im;
	return *this;
}

CComplex& CComplex::operator*=( const CComplex& x )
{
	return (*this = *this * x);
}

CComplex& CComplex::operator/=( double x )
{
	m_Re /= x;
	m_Im /= x;
	return *this;
}

CComplex& CComplex::operator*=( double x )
{
	m_Re *= x;
	m_Im *= x;
	return *this;
}

CComplex& CComplex::operator/=( const CComplex& x )
{
	return (*this = *this / x);
}

CComplex CComplex::operator+( const CComplex& x ) const
{
	return CComplex( m_Re + x.m_Re, m_Im + x.m_Im );
}

CComplex CComplex::operator-( const CComplex& x ) const
{
	return CComplex( m_Re - x.m_Re, m_Im - x.m_Im );
}

CComplex CComplex::operator*( const CComplex& x ) const
{
	return CComplex( m_Re * x.m_Re - m_Im * x.m_Im, m_Im * x.m_Re + m_Re * x.m_Im );
}

CComplex CComplex::operator*( double x ) const
{
	return CComplex( x*m_Re, x*m_Im );
}

CComplex CComplex::operator/( const CComplex& x ) const
{
    if ( fabs(x.m_Re) >= fabs(x.m_Im) )
	{
		if ( x.m_Re == 0 )
			return CComplex();

		double	r = x.m_Im / x.m_Re,
				den = x.m_Re + r * x.m_Im;

		return CComplex( (m_Re + r * m_Im) / den,  (m_Im - r * m_Re) / den );
    } else
	{
		double	r = x.m_Re / x.m_Im,
				den = x.m_Im + r * x.m_Re;

		return CComplex( (m_Re * r + m_Im) / den,  (m_Im * r - m_Re) / den );
    }
}

CComplex CComplex::operator/( double x ) const
{
	return CComplex( m_Re/x, m_Im/x );
}

CComplex CComplex::operator-() const
{
	return CComplex( -m_Re, -m_Im );
}

CComplex CComplex::Conj() const
{
	return CComplex( m_Re, -m_Im );
}

double CComplex::Abs() const
{
	return hypot( m_Re, m_Im );
/*	// answer of hypot() seems to be in compliance with algorithm below
    double	x = fabs(m_Re),
			y = fabs(m_Im);

    if ( x == 0.0 )
		return y;

    if ( y == 0.0 )
		return x;

    if ( x > y )
	{
		double t = y / x;
		return x * sqrt( 1.0 + t * t );
    } else
	{
		double t = x / y;
		return y * sqrt( 1.0 + t * t );
    }
*/
}


double CComplex::Square() const
{
	return m_Re*m_Re + m_Im*m_Im;
}


double CComplex::GetPhase() const
{
	return atan2( m_Im, m_Re );
}


void CComplex::ConvertToPolarRad()
{
	double	real = hypot( m_Re, m_Im ),
			imag = atan2( m_Im, m_Re );

	m_Re = real;
	m_Im = imag;
}


void CComplex::ConvertToPolarDeg()
{
	ConvertToPolarRad();
	m_Im *= 90.0 * M_2_PI;
}


void phaseUnwrap2pt ( double inValues1,  double inValues2, double& outValues)
{

  int k = 0;
  int phaseSign;
	double phaseDelta = inValues2 - inValues1;
	phaseSign = int(phaseDelta/fabs(phaseDelta));
	if (fabs(phaseDelta)>M_PI) 
    k = k-phaseSign;
	outValues = inValues2+(2.0*M_PI*(double)k);
}

// Interpolates two complex numbers linearly in magnitude-phase terms.
//                   (F-Fa)
// c = a + (b - a) * ------- = a + (b - a) * coef
//                   (Fb-Fa)
// default value of 'coef' = 1/2 for a simple averaging of the numbers.
CComplex CComplex::InterpolatePolar( const CComplex& a, const CComplex& b, double f1, double f2, double freq )
{
  // convert to polar
  double mag1 = sqrt(a.Re() * a.Re() + a.Im() * a.Im());
  double mag2 = sqrt(b.Re() * b.Re() + b.Im() * b.Im());  
  double phase1 = atan2(a.Im(), a.Re() );
  double phase2 = atan2(b.Im(), b.Re() );   
  double phase2Unwrap; 
  phaseUnwrap2pt ( phase1,  phase2, phase2Unwrap);
   
  CComplex result;
  // use linear calculation (((f - f1) * (c2 - c1)) / (f2 - f1)) + c1
  double resultMag   = (((freq - f1) * (mag2 - mag1)) / (f2 - f1)) + mag1;
  double resultPhase = (((freq - f1) * (phase2Unwrap - phase1)) / (f2 - f1)) + phase1;
  result =  CComplex( resultMag*cos(resultPhase), resultMag*sin(resultPhase)  );
	return result;
}


// Interpolates two complex numbers linearly in cartesian terms.
//                   (F-Fa)
// c = a + (b - a) * ------- = a + (b - a) * coef
//                   (Fb-Fa)
// default value of 'coef' = 1/2 for a simple averaging of the numbers.
CComplex CComplex::InterpolateCartesian( const CComplex& a, const CComplex& b, double coef )
{
	return CComplex( a.Re() + coef*(b.Re() - a.Re()),
					 a.Im() + coef*(b.Im() - a.Im()) );
}


