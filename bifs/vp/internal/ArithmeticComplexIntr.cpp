#include "Vp.h"
#include <complex>

using namespace std;

//######################################################################
//###########    Local templates #######################################
//######################################################################

template <class T>
static void Neg( const T* a1, unsigned int i1,
                 T* a2, unsigned int i2, unsigned int len )
{
    if( !a1 || !a2 )
        return;

    for( unsigned int i = 0; i < len; i++ )
    {
        *a2 = -( *a1 );
  
        a1 += i1;
        a2 += i2;
    }
}

template <class T>
static void Add( const T* a1, unsigned int i1,
                 const T* a2, unsigned int i2,
                 T* a3, unsigned int i3, unsigned int len )
{
    if( !a1 || !a2 || !a3 )
        return;

    for( unsigned int i = 0; i < len; i++ )
    {
        *a3 = (*a1) + (*a2);
  
        a1 += i1;
        a2 += i2;
        a3 += i3;
    }
}

template <class T>
static void Div( const T* a1, unsigned int i1,
                 const T* a2, unsigned int i2,
                 T* a3, unsigned int i3, unsigned int len )
{
    if( !a1 || !a2 || !a3 )
        return;

    for( unsigned int i = 0; i < len; i++ )
    {
        *a3 = (*a1) / (*a2);
  
        a1 += i1;
        a2 += i2;
        a3 += i3;
    }
}

template <class T>
static void Mul( const T* a1, unsigned int i1,
                 const T* a2, unsigned int i2,
                 T* a3, unsigned int i3, unsigned int len )
{
    if( !a1 || !a2 || !a3 )
        return;

    for( unsigned int i = 0; i < len; i++ )
    {
        *a3 = (*a1) * (*a2);
  
        a1 += i1;
        a2 += i2;
        a3 += i3;
    }
}

template <class T>
static void Sub( const T* a1, unsigned int i1,
                 const T* a2, unsigned int i2,
                 T* a3, unsigned int i3, unsigned int len )
{
    if( !a1 || !a2 || !a3 )
        return;

    for( unsigned int i = 0; i < len; i++ )
    {
        *a3 = (*a1) - (*a2);
  
        a1 += i1;
        a2 += i2;
        a3 += i3;
    }
}

template <class T>
static void SAdd( T scl, const T* a1, unsigned int i1,
                  T* a2, unsigned int i2, unsigned int len )
{
    if( !a1 || !a2 )
        return;

    for( unsigned int i = 0; i < len; i++ )
    {
        *a2 = scl + ( *a1 );
  
        a1 += i1;
        a2 += i2;
    }
}

template <class T>
static void SDiv( T scl, const T* a1, unsigned int i1,
                  T* a2, unsigned int i2, unsigned int len )
{
    if( !a1 || !a2 )
        return;

    for( unsigned int i = 0; i < len; i++ )
    {
        *a2 = scl / ( *a1 );
  
        a1 += i1;
        a2 += i2;
    }
}

template <class T>
static void SMul( T scl, const T* a1, unsigned int i1,
                  T* a2, unsigned int i2, unsigned int len )
{
    if( !a1 || !a2 )
        return;

    for( unsigned int i = 0; i < len; i++ )
    {
        *a2 = scl * ( *a1 );
  
        a1 += i1;
        a2 += i2;
    }
}

template <class T>
static T Dot( const T* a1, unsigned int i1,
              const T* a2, unsigned int i2, unsigned int len )
{
    if( !a1 || !a2 ) return 0;

    T dot = 0;

    for( unsigned int i = 0; i < len; i++ )
    {
        dot += ( *a1 ) * ( *a2 );
  
        a1 += i1;
        a2 += i2;
    }

    return dot;
}

template <class T>
static T Sigma( const T* a1, unsigned int i1, unsigned int len )
{
    if( !a1 )
        return 0;

    double sum = 0.0;
    const T* a = a1;
    for( unsigned int i = 0; i < len; i++ )
    {
        sum += (double)( *a );
  
        a += i1;
    }

    double avg = sum / (double)len;

    double sq_diff_sum = 0.0;
    double val, diff;
    a = a1;
    for( unsigned int i = 0; i < len; i++ )
    {
        val = (double)*a;
        diff = val - avg;

        sq_diff_sum += diff * diff;
  
        a += i1;
    }

    T sigma = (T)sqrt( sq_diff_sum / ( len - 1 ) );

    return sigma;
}

template <class T>
static T Sum( const T* a1, unsigned int i1, unsigned int len )
{
    if( !a1 )
        return 0;

    T sum = 0;

    for( unsigned int i = 0; i < len; i++ )
    {
        sum += ( *a1 );
  
        a1 += i1;
    }

    return sum;
}

template <class T>
static T Sumsq( const T* a1, unsigned int i1, unsigned int len )
{
    if( !a1 )
        return 0;

    T sumsq = 0;

    for( unsigned int i = 0; i < len; i++ )
    {
        sumsq += ( *a1 ) * ( *a1 );
  
        a1 += i1;
    }

    return sumsq;
}

//######################################################################
//###########    LTXC::Math:: functions ################################
//######################################################################

/**
 * \brief Sets designated elements of a2 equal to e (~2.718281828) raised to the power of selected elements of a1.
 *  
 * \param a1  - array of input values
 * \param i1  - give the increment by which the array processing steps through a1
 * \param a2  - an array where puts the results 
 * \param i2  - give the increment by which the array processing steps through a2
 * \param len - the number of elements to process
 */
 
void LTXC::Vp::Expe( const double* a1, unsigned int i1,
                       double* a2, unsigned int i2, unsigned int len )
{
    if( !a1 || !a2 )
        return;

    for( unsigned int i = 0; i < len; i++ )
    {
        *a2 = exp( *a1 );
  
        a1 += i1;
        a2 += i2;
    }
}

/**
 * \brief Sets designated elements of a2 equal to common (base 10) logarithm of selected elements of a1.
 *  
 * \param a1  - array of input values
 * \param i1  - give the increment by which the array processing steps through a1
 * \param a2  - an array where puts the results 
 * \param i2  - give the increment by which the array processing steps through a2
 * \param len - the number of elements to process
 */
 
void LTXC::Vp::Log( const double* a1, unsigned int i1,
                       double* a2, unsigned int i2, unsigned int len )
{
    if( !a1 || !a2 )
        return;

    for( unsigned int i = 0; i < len; i++ )
    {
        *a2 = log10( fabs( *a1 ) );
  
        a1 += i1;
        a2 += i2;
    }
}

/**
 * \brief Sets designated elements of a2 equal to the natural base (base e) logarithm of selected elements of a1.
 *  
 * \param a1  - array of input values
 * \param i1  - give the increment by which the array processing steps through a1
 * \param a2  - an array where puts the results 
 * \param i2  - give the increment by which the array processing steps through a2
 * \param len - the number of elements to process
 */
 
void LTXC::Vp::Ln( const double* a1, unsigned int i1,
                       double* a2, unsigned int i2, unsigned int len )
{
    if( !a1 || !a2 )
        return;

    for( unsigned int i = 0; i < len; i++ )
    {
        *a2 = log( *a1 );
  
        a1 += i1;
        a2 += i2;
    }
}

/**
 * \brief Sets designated elements of a2 to the squares of selected elements of a1.
 *  
 * \param a1  - array of input values
 * \param i1  - give the increment by which the array processing steps through a1
 * \param a2  - an array where puts the results 
 * \param i2  - give the increment by which the array processing steps through a2
 * \param len - the number of elements to process
 */
 
void LTXC::Vp::Sqr( const double* a1, unsigned int i1,
                      double* a2, unsigned int i2, unsigned int len )
{
    if( !a1 || !a2 )
        return;

    for( unsigned int i = 0; i < len; i++ )
    {
        *a2 = ( *a1 ) * ( *a1 );
  
        a1 += i1;
        a2 += i2;
    }
}

/**
 * \brief Sets designated elements of a2 equal to the square root of selected elements of a1.
 *  
 * \param a1  - array of input values
 * \param i1  - give the increment by which the array processing steps through a1
 * \param a2  - an array where puts the results 
 * \param i2  - give the increment by which the array processing steps through a2
 * \param len - the number of elements to process
 */
 
void LTXC::Vp::Sqrt( const double* a1, unsigned int i1,
                       double* a2, unsigned int i2, unsigned int len )
{
    if( !a1 || !a2 )
        return;

    for( unsigned int i = 0; i < len; i++ )
    {
        *a2 = sqrt( *a1 );
  
        a1 += i1;
        a2 += i2;
    }
}

/**
 * \brief Sets the designated elements of a3 to the selected elements of a1 raised to the power of selected elements of a2.
 *  
 * \param a1  - array of input values
 * \param i1  - give the increment by which the array processing steps through a1
 * \param a2  - array of input values
 * \param i2  - give the increment by which the array processing steps through a2
 * \param a3  - an array where puts the results 
 * \param i3  - give the increment by which the array processing steps through a3
 * \param len - the number of elements to process
 */
 
void LTXC::Vp::Xpwy( const double* a1, unsigned int i1,
                       const double* a2, unsigned int i2,
                       double* a3, unsigned int i3, unsigned int len )
{
    if( !a1 || !a2 || !a3 )
        return;

    for( unsigned int i = 0; i < len; i++ )
    {
        *a3 = pow( *a1, *a2 );
  
        a1 += i1;
        a2 += i2;
        a3 += i3;
    }
}

/**
 * \brief Sets the designated elements of a2 to the absolute value of selected elements of a1.
 *  
 * \param a1  - array of input values
 * \param i1  - give the increment by which the array processing steps through a1
 * \param a2  - an array where puts the results 
 * \param i2  - give the increment by which the array processing steps through a2
 * \param len - the number of elements to process
 */
 
void LTXC::Vp::Abs( const double* a1, unsigned int i1,
                      double* a2, unsigned int i2, unsigned int len )
{
    if( !a1 || !a2 )
        return;

    for( unsigned int i = 0; i < len; i++ )
    {
        *a2 = fabs( *a1 );
  
        a1 += i1;
        a2 += i2;
    }
}

void LTXC::Vp::Abs( const int* a1, unsigned int i1,
                      int* a2, unsigned int i2, unsigned int len )
{
    if( !a1 || !a2 )
        return;

    for( unsigned int i = 0; i < len; i++ )
    {
        *a2 = abs( *a1 );
  
        a1 += i1;
        a2 += i2;
    }
}

/**
 * \brief Sets designated elements of a2 to the negatives of selected elements of a1.
 *  
 * \param a1  - array of input values
 * \param i1  - give the increment by which the array processing steps through a1
 * \param a2  - an array where puts the results 
 * \param i2  - give the increment by which the array processing steps through a2
 * \param len - the number of elements to process
 */
 
void LTXC::Vp::Neg( const double* a1, unsigned int i1,
                      double* a2, unsigned int i2, unsigned int len )
{
    ::Neg( a1, i1, a2, i2, len );
}

void LTXC::Vp::Neg( const int* a1, unsigned int i1,
                      int* a2, unsigned int i2, unsigned int len )
{
    ::Neg( a1, i1, a2, i2, len );
}

/**
 * \brief Computes 1/a1 and puts the result into a2.
 *  
 * \param a1  - array of input values
 * \param i1  - give the increment by which the array processing steps through a1
 * \param a2  - an array where puts the results 
 * \param i2  - give the increment by which the array processing steps through a2
 * \param len - the number of elements to process
 */
 
void LTXC::Vp::Reciprocal( const double* a1, unsigned int i1,
                             double* a2, unsigned int i2, unsigned int len )
{
    if( !a1 || !a2 )
        return;

    for( unsigned int i = 0; i < len; i++ )
    {
        *a2 = 1 / ( *a1 );
  
        a1 += i1;
        a2 += i2;
    }
}

/**
 * \brief Adds selected elements of a1 and a2, puts the sum in designated elements of a3.
 *  
 * \param a1  - array of input values
 * \param i1  - give the increment by which the array processing steps through a1
 * \param a2  - array of input values
 * \param i2  - give the increment by which the array processing steps through a2
 * \param a3  - an array where puts the results 
 * \param i3  - give the increment by which the array processing steps through a3
 * \param len - the number of elements to process
 */
 
void LTXC::Vp::Add( const double* a1, unsigned int i1,
                      const double* a2, unsigned int i2,
                      double* a3, unsigned int i3, unsigned int len )
{
    ::Add( a1, i1, a2, i2, a3, i3, len );
}

void LTXC::Vp::Add( const int* a1, unsigned int i1,
                      const int* a2, unsigned int i2,
                      int* a3, unsigned int i3, unsigned int len )
{
    ::Add( a1, i1, a2, i2, a3, i3, len );
}

void LTXC::Vp::Add( const unsigned int* a1, unsigned int i1,
                      const unsigned int* a2, unsigned int i2,
                      unsigned int* a3, unsigned int i3, unsigned int len )
{
    ::Add( a1, i1, a2, i2, a3, i3, len );
}

/**
 * \brief Sets the designated elements of a3 to the quotient of selected elements of a1 divided by selected element of a2.
 *  
 * \param a1  - array of input values
 * \param i1  - give the increment by which the array processing steps through a1
 * \param a2  - array of input values
 * \param i2  - give the increment by which the array processing steps through a2
 * \param a3  - an array where puts the results 
 * \param i3  - give the increment by which the array processing steps through a3
 * \param len - the number of elements to process
 */
 
void LTXC::Vp::Div( const double* a1, unsigned int i1,
                      const double* a2, unsigned int i2,
                      double* a3, unsigned int i3, unsigned int len )
{
    ::Div( a1, i1, a2, i2, a3, i3, len );
}

void LTXC::Vp::Div( const int* a1, unsigned int i1,
                      const int* a2, unsigned int i2,
                      int* a3, unsigned int i3, unsigned int len )
{
    ::Div( a1, i1, a2, i2, a3, i3, len );
}

void LTXC::Vp::Div( const unsigned int* a1, unsigned int i1,
                      const unsigned int* a2, unsigned int i2,
                      unsigned int* a3, unsigned int i3, unsigned int len )
{
    ::Div( a1, i1, a2, i2, a3, i3, len );
}

/**
 * \brief Multiplies selected elements of a1 by selected elements of a2 and puts the results in designated elements of a3.
 *  
 * \param a1  - array of input values
 * \param i1  - give the increment by which the array processing steps through a1
 * \param a2  - array of input values
 * \param i2  - give the increment by which the array processing steps through a2
 * \param a3  - an array where puts the results 
 * \param i3  - give the increment by which the array processing steps through a3
 * \param len - the number of elements to process
 */
 
void LTXC::Vp::Mul( const double* a1, unsigned int i1,
                      const double* a2, unsigned int i2,
                      double* a3, unsigned int i3, unsigned int len )
{
    ::Mul( a1, i1, a2, i2, a3, i3, len );
}

void LTXC::Vp::Mul( const int* a1, unsigned int i1,
                      const int* a2, unsigned int i2,
                      int* a3, unsigned int i3, unsigned int len )
{
    ::Mul( a1, i1, a2, i2, a3, i3, len );
}

void LTXC::Vp::Mul( const unsigned int* a1, unsigned int i1,
                      const unsigned int* a2, unsigned int i2,
                      unsigned int* a3, unsigned int i3, unsigned int len )
{
    ::Mul( a1, i1, a2, i2, a3, i3, len );
}

/**
 * \brief Subtracts selected elements of a2 from selected elements of a1 and puts the results in designated elements of a3.
 *  
 * \param a1  - array of input values
 * \param i1  - give the increment by which the array processing steps through a1
 * \param a2  - array of input values
 * \param i2  - give the increment by which the array processing steps through a2
 * \param a3  - an array where puts the results 
 * \param i3  - give the increment by which the array processing steps through a3
 * \param len - the number of elements to process
 */
 
void LTXC::Vp::Sub( const double* a1, unsigned int i1,
                      const double* a2, unsigned int i2,
                      double* a3, unsigned int i3, unsigned int len )
{
    ::Sub( a1, i1, a2, i2, a3, i3, len );
}

void LTXC::Vp::Sub( const int* a1, unsigned int i1,
                      const int* a2, unsigned int i2,
                      int* a3, unsigned int i3, unsigned int len )
{
    ::Sub( a1, i1, a2, i2, a3, i3, len );
}

void LTXC::Vp::Sub( const unsigned int* a1, unsigned int i1,
                      const unsigned int* a2, unsigned int i2,
                      unsigned int* a3, unsigned int i3, unsigned int len )
{
    ::Sub( a1, i1, a2, i2, a3, i3, len );
}

/**
 * \brief Sets designated elements of a2 to the scalar value plus the selected value of a1.
 *  
 * \param scl - a scalar value
 * \param a1  - array of input values
 * \param i1  - give the increment by which the array processing steps through a1
 * \param a2  - an array where puts the results 
 * \param i2  - give the increment by which the array processing steps through a2
 * \param len - the number of elements to process
 */
 
void LTXC::Vp::SAdd( double scl, const double* a1, unsigned int i1,
                       double* a2, unsigned int i2, unsigned int len )
{
    ::SAdd( scl, a1, i1, a2, i2, len );
}

void LTXC::Vp::SAdd( int scl, const int* a1, unsigned int i1,
                       int* a2, unsigned int i2, unsigned int len )
{
    ::SAdd( scl, a1, i1, a2, i2, len );
}

void LTXC::Vp::SAdd( unsigned int scl, const unsigned int* a1, unsigned int i1,
                       unsigned int* a2, unsigned int i2, unsigned int len )
{
    ::SAdd( scl, a1, i1, a2, i2, len );
}

/**
 * \brief Divides the scalar by each specified element in a1, storing the results in the specified elements of a2. 
 *  
 * \param scl - a scalar value
 * \param a1  - array of input values
 * \param i1  - give the increment by which the array processing steps through a1
 * \param a2  - an array where puts the results 
 * \param i2  - give the increment by which the array processing steps through a2
 * \param len - the number of elements to process
 */
 
void LTXC::Vp::SDiv( double scl, const double* a1, unsigned int i1,
                       double* a2, unsigned int i2, unsigned int len )
{
    ::SDiv( scl, a1, i1, a2, i2, len );
}

void LTXC::Vp::SDiv( int scl, const int* a1, unsigned int i1,
                       int* a2, unsigned int i2, unsigned int len )
{
    ::SDiv( scl, a1, i1, a2, i2, len );
}

void LTXC::Vp::SDiv( unsigned int scl, const unsigned int* a1, unsigned int i1,
                       unsigned int* a2, unsigned int i2, unsigned int len )
{
    ::SDiv( scl, a1, i1, a2, i2, len );
}

/**
 * \brief Sets designated elements of a2 to the scalar value times the selected elements of a1.
 *  
 * \param scl - a scalar value
 * \param a1  - array of input values
 * \param i1  - give the increment by which the array processing steps through a1
 * \param a2  - an array where puts the results 
 * \param i2  - give the increment by which the array processing steps through a2
 * \param len - the number of elements to process
 */
 
void LTXC::Vp::SMul( double scl, const double* a1, unsigned int i1,
                       double* a2, unsigned int i2, unsigned int len )
{
    ::SMul( scl, a1, i1, a2, i2, len );
}

void LTXC::Vp::SMul( int scl, const int* a1, unsigned int i1,
                       int* a2, unsigned int i2, unsigned int len )
{
    ::SMul( scl, a1, i1, a2, i2, len );
}

void LTXC::Vp::SMul( unsigned int scl, const unsigned int* a1, unsigned int i1,
                       unsigned int* a2, unsigned int i2, unsigned int len )
{
    ::SMul( scl, a1, i1, a2, i2, len );
}

/**
 * \brief Calculates the element-by-element multiplication of the two arrays and returns the result as a scalar value.
 *  
 * \param a1  - array of input values
 * \param i1  - give the increment by which the array processing steps through a1
 * \param a2  - array of input values
 * \param i2  - give the increment by which the array processing steps through a2
 * \param len - the number of elements to process
 *
 * \return a scalar value
 */
 
double LTXC::Vp::Dot( const double* a1, unsigned int i1,
                        const double* a2, unsigned int i2, unsigned int len )
{
    return ::Dot( a1, i1, a2, i2, len );
}

int LTXC::Vp::Dot( const int* a1, unsigned int i1,
                     const int* a2, unsigned int i2, unsigned int len )
{
    return ::Dot( a1, i1, a2, i2, len );
}

unsigned int LTXC::Vp::Dot( const unsigned int* a1, unsigned int i1,
                              const unsigned int* a2, unsigned int i2, unsigned int len )
{
    return ::Dot( a1, i1, a2, i2, len );
}

/**
 * \brief Computes the standard deviation of the a1 and returns it as a scalar value.
 *  
 * \param a1  - array of input values
 * \param i1  - give the increment by which the array processing steps through a1
 * \param len - the number of elements to process
 *
 * \return a scalar value
 */
 
double LTXC::Vp::Sigma( const double* a1, unsigned int i1, unsigned int len )
{
    return ::Sigma( a1, i1, len );
}

int LTXC::Vp::Sigma( const int* a1, unsigned int i1, unsigned int len )
{
    return ::Sigma( a1, i1, len );
}

unsigned int LTXC::Vp::Sigma( const unsigned int* a1, unsigned int i1, unsigned int len )
{
    return ::Sigma( a1, i1, len );
}

/**
 * \brief Computes the sum of the selected elements of a1 and returns it as a scalar value.
 *  
 * \param a1  - array of input values
 * \param i1  - give the increment by which the array processing steps through a1
 * \param len - the number of elements to process
 *
 * \return a scalar value
 */
 
double LTXC::Vp::Sum( const double* a1, unsigned int i1, unsigned int len )
{
    return ::Sum( a1, i1, len );
}

int LTXC::Vp::Sum( const int* a1, unsigned int i1, unsigned int len )
{
    return ::Sum( a1, i1, len );
}

unsigned int LTXC::Vp::Sum( const unsigned int* a1, unsigned int i1, unsigned int len )
{
    return ::Sum( a1, i1, len );
}

/**
 * \brief Computes the sum of the squared selected elements of a1 and returns it as a scalar value.
 *  
 * \param a1  - array of input values
 * \param i1  - give the increment by which the array processing steps through a1
 * \param len - the number of elements to process
 *
 * \return a scalar value
 */
 
double LTXC::Vp::Sumsq( const double* a1, unsigned int i1, unsigned int len )
{
    return ::Sumsq( a1, i1, len );
}

int LTXC::Vp::Sumsq( const int* a1, unsigned int i1, unsigned int len )
{
    return ::Sumsq( a1, i1, len );
}

unsigned int LTXC::Vp::Sumsq( const unsigned int* a1, unsigned int i1, unsigned int len )
{
    return ::Sumsq( a1, i1, len );
}

/**
 * \brief Computes an element-by-element polynomial a1 arguments and ca2 coefficients. 
 *  
 * \param a1  - array of input values
 * \param i1  - give the increment by which the array processing steps through a1
 * \param ca2 - array of input values of coefficients
 * \param i2  - give the increment by which the array processing steps through ca2
 * \param a3  - an array where puts the results 
 * \param i3  - give the increment by which the array processing steps through a3
 * \param len - the number of elements to process
 * \param iorder - the number of ca2 elements to process
 */
 
void LTXC::Vp::Npolynomial( const double* a1, unsigned int i1,
                              const double* ca2, unsigned int i2,
                              double* a3, unsigned int i3, 
                              unsigned int len, unsigned int iorder )
{
    if( !a1 || !ca2 || !a3 )
        return;

    // Calculate using Horner scheme, which is more efficient than simple way
    // P(X) = A0 + X(A1 + X(A2 + ... X(An-1 + AnX) ... ))
    for (unsigned i = 0; i < len; ++i)
    {
        const double* a2 = ca2;
        (*a3) = (*a2);
        for (unsigned j = 0; j < iorder; ++j) 
        {
            a2 += i2;

            (*a3) = (*a1) * (*a3) + (*a2);
        }

        a1 += i1;
        a3 += i3;
    }
}

/**
 * \brief Multiplies the complex vector element pairs of a1 by the complex element pairs of a2, and puts results to a3.
 *  
 * \param a1  - one dimensional array with Real = Array[index + 0] Imaginary = Array[index + 1]
 * \param i1  - the number of complex data pairs (real, imaginary) to increment through a1
 * \param a2  - one dimensional array with Real = Array[index + 0] Imaginary = Array[index + 1]
 * \param i2  - the number of complex data pairs (real, imaginary) to increment through a2
 * \param a3  - one dimensional array with Real = Array[index + 0] Imaginary = Array[index + 1]
 * \param i3  - the number of complex data pairs (real, imaginary) to increment through a3
 * \param len - the number of complex data pairs (real, imaginary) to process
 */
 
void LTXC::Vp::ComplexMultiply( const double* a1, unsigned int i1,
                       const double* a2, unsigned int i2,
                       double* a3, unsigned int i3, unsigned int len )
{
    if( !a1 || !a2 || !a3 )
        return;

    const std::complex<double>* ac1 = (const std::complex<double>*)a1;
    const std::complex<double>* ac2 = (const std::complex<double>*)a2;
    std::complex<double>* ac3 = (std::complex<double>*)a3;

    for( unsigned int i = 0; i < len; i++ )
    {
        *ac3 = (*ac1) * (*ac2);
  
        ac1 += i1;
        ac2 += i2;
        ac3 += i3;
    }
}

/**
 * \brief Divides the complex vector element pairs of a1 by the complex element pairs of a2, and puts results to a3.
 *  
 * \param a1  - one dimensional array with Real = Array[index + 0] Imaginary = Array[index + 1]
 * \param i1  - the number of complex data pairs (real, imaginary) to increment through a1
 * \param a2  - one dimensional array with Real = Array[index + 0] Imaginary = Array[index + 1]
 * \param i2  - the number of complex data pairs (real, imaginary) to increment through a2
 * \param a3  - one dimensional array with Real = Array[index + 0] Imaginary = Array[index + 1]
 * \param i3  - the number of complex data pairs (real, imaginary) to increment through a3
 * \param len - the number of complex data pairs (real, imaginary) to process
 */
 
void LTXC::Vp::ComplexDivide( const double* a1, unsigned int i1,
                       const double* a2, unsigned int i2,
                       double* a3, unsigned int i3, unsigned int len )
{
    if( !a1 || !a2 || !a3 )
        return;

    const std::complex<double>* ac1 = (const std::complex<double>*)a1;
    const std::complex<double>* ac2 = (const std::complex<double>*)a2;
    std::complex<double>* ac3 = (std::complex<double>*)a3;

    for( unsigned int i = 0; i < len; i++ )
    {
        *ac3 = (*ac1) / (*ac2);
  
        ac1 += i1;
        ac2 += i2;
        ac3 += i3;
    }
}

/**
 * \brief Sets designated elements of a2 to the square of the magnitude of selected elements of a1.
 *  
 * \param a1  - one dimensional array with Real = Array[index + 0] Imaginary = Array[index + 1]
 * \param i1  - the number of complex data pairs (real, imaginary) to increment through a1
 * \param a2  - one dimensional array with Real = Array[index + 0] Imaginary = Array[index + 1]
 * \param i2  - the number of complex data pairs (real, imaginary) to increment through a2
 * \param len - the number of complex data pairs (real, imaginary) to process
 */
 
void LTXC::Vp::Mgsq( const double* a1, unsigned int i1,
                       double* a2, unsigned int i2, unsigned int len )
{
    if( !a1 || !a2 )
        return;

    std::complex<double>* ac1 = (std::complex<double>*)a1;
    int ic2 = ( i2==0 ) ? 1 : i2 * 2;
    if (ic2 > 1)
    {
        for( unsigned int i = 0; i < len; i++ )
        {
            *a2 = norm( *ac1 );
            *(a2+1) = 0.0;
            ac1 += i1;
            a2 += ic2;
        }
    }
    else
    {
        for( unsigned int i = 0; i < len; i++ )
        {
            *a2 = norm( *ac1 );
            ac1 += i1;
            a2 += ic2;
        }
    }
}

/**
 * \brief Converts polar coordinates complex vector element pairs of a1 into Cartesian coordinate pairs in a2.
 *  
 * \param a1  - one dimensional array with Real = Array[index + 0] Imaginary = Array[index + 1]
 * \param i1  - the number of complex data pairs (real, imaginary) to increment through a1
 * \param a2  - one dimensional array with Real = Array[index + 0] Imaginary = Array[index + 1]
 * \param i2  - the number of complex data pairs (real, imaginary) to increment through a2
 * \param len - the number of complex data pairs (real, imaginary) to process
 */

void LTXC::Vp::PolarToCartesian( const double* a1, unsigned int i1,
                              double* a2, unsigned int i2, unsigned int len )
{
    if( !a1 || !a2 )
        return;

    int ic1 = i1 * 2;
    std::complex<double>* ac2 = (std::complex<double>*)a2;

    for( unsigned int i = 0; i < len; i++ )
    {
        *ac2 = polar( *a1, *(a1+1) );
  
        a1 += ic1;
        ac2 += i2;
    }
}

