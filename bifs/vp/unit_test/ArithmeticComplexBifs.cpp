// ****************************** Unison ***************************************
// ArithmeticComplexBifs.cpp 
// Unit test code for vector processor arithmetic and complex bif functions
// ****************************** Unison ***************************************
#include <complex>
#include <BaseObjSupport.h>
#include <Unison.h>     // global definitions 
#include <unit_test/LtxSutMacros.h>

//#define CHECK_UNIMPLEMENTED

// ***************************************************************************** 
#include <sys/time.h>

double ev_GetTime()
{
    struct timeval value;
    double Ret = 0.0;
    if( gettimeofday( &value, NULL ) == 0 )  
    {
        Ret = ( (double)value.tv_sec + ( (double)value.tv_usec * 1e-6 ) );
    }
    return Ret;
}

// ***************************************************************************** 

#define ARRAY_SIZE_1    100
#define ARRAY_SIZE_1_COUNT  10  // ARRAY_SIZE_1 should be the multiple of these 2
#define ARRAY_SIZE_1_RSLT   10
#define ARRAY_SIZE_2    20
#define ARRAY_SIZE_3    10
#define F_VAL       0.0
#define ERROR_LIMIT  1e-11
#define LOADED_SITES_NUM 4

//##############################################################################
//#############  Helper functions  #############################################
//##############################################################################


template <class T, class TRef, class U>
static bool inputParamCheck( T& Array1, T& Array2, T& Array3,
                             void (*function)( const T& Array1, const U& Incr1,
                                               const T& Array2, const U& Incr2,
                                               TRef Array3, const U& Incr3, const U& Len ) )
{
    // check empty arrays
    (function)( Array1, 1, Array2, 2, Array3, 3, ARRAY_SIZE_1/2 );
    if( Array3 != 0 )
        return false;

    Array1.Resize( ARRAY_SIZE_1, 1 );    
    Array2.Resize( ARRAY_SIZE_1, 1 );
    Array3.Resize( ARRAY_SIZE_1, 0 );

    // check zero increments
    (function)( Array1, 0, Array2, 0, Array3, 0, 0 );
    if( Array3 != 0 )
        return false;

    return true;
}

template <class T, class TRef, class U>
static bool inputParamCheck( T& Array1, T& Array2,
                             void (*function)( const T& Array1, const U& Incr1,
                                               TRef Array2, const U& Incr2, const U& Len ) )
{
    // check empty arrays
    (function)( Array1, 1, Array2, 2, ARRAY_SIZE_1/2 );
    if( Array2 != 0 )
        return false;

    Array1.Resize( ARRAY_SIZE_1, 1 );    
    Array2.Resize( ARRAY_SIZE_1, 0 );

    // check zero increments
    (function)( Array1, 0, Array2, 0, 0 );
    if( Array2 != 0 )
        return false;

    return true;
}

template <class T, class TRef, class U, class S>
static bool inputParamCheck( T& Array1, T& Array2,
                             void (*function)( const S& Scl, const T& Array1, const U& Incr1,
                                               TRef Array2, const U& Incr2, const U& Len ) )
{
    // check empty arrays
    (function)( S(1), Array1, U(1), Array2, U(2), U(ARRAY_SIZE_1/2) );
    if( Array2 != 0 )
        return false;

    Array1.Resize( ARRAY_SIZE_1, 1 );    
    Array2.Resize( ARRAY_SIZE_1, 0 );

    // check zero increments
    (function)( S(1), Array1, U(0), Array2, U(0), U(0) );
    if( Array2 != 0 )
        return false;

    return true;
}

template <class T , class U, class S>
static bool inputParamCheck( T& Array1, T& Array2,
                             S (*function)( const T& Array1, const U& Incr1,
                                            const T& Array2, const U& Incr2, const U& Len ) )
{
    // check empty arrays
    S result = (function)( Array1, 1, Array2, 2, ARRAY_SIZE_1/2 );
    if( result != 0 )
        return false;

    Array1.Resize( ARRAY_SIZE_1, 1 );    
    Array2.Resize( ARRAY_SIZE_1, 0 );

    // check zero increments
    result = (function)( Array1, 0, Array2, 0, 0 );
    if( result != 0 )
        return false;

    return true;
}

template <class T , class U, class S>
static bool inputParamCheck( T& Array1, 
                             S (*function)( const T& Array1, const U& Incr1, const U& Len ) )
{
    // check empty arrays
    S result = (function)( Array1, 1, ARRAY_SIZE_1/2 );
    if( result != 0 )
        return false;

    Array1.Resize( ARRAY_SIZE_1, 1 );    

    // check zero increments
    result = (function)( Array1, 0, 0 );
    if( result != 0 )
        return false;

    return true;
}

template <class T, class TRef, class U>
static bool inputParamCheck( T& Array1, T& Array2, T& Array3,
                             void (*function)( const T& Array1, const U& Incr1,
                                               const T& Array2, const U& Incr2,
                                               TRef Array3, const U& Incr3, const U& Len, const U& Iorder ) )
{
    // check empty arrays
    (function)( Array1, 1, Array2, 2, Array3, 3, ARRAY_SIZE_1/2, 3 );
    if( Array3 != 0 )
        return false;

    Array1.Resize( ARRAY_SIZE_1, 1 );    
    Array2.Resize( ARRAY_SIZE_1, 1 );
    Array3.Resize( ARRAY_SIZE_1, 0 );

    // check zero increments
    (function)( Array1, 0, Array2, 0, Array3, 0, 0, 3 );
    if( Array3 != 0 )
        return false;

	// check Iorder
	(function)( Array1, 0, Array2, 0, Array3, 0, 0, 1 );
	if( Array3 != 0 )
		return false;

    return true;
}

template <class T, class TRef, class U>
static bool inputParamCheckComplex( T& Array1, T& Array2, T& Array3,
                                    void (*function)( const T& Array1, const U& Incr1,
                                                      const T& Array2, const U& Incr2,
                                                      TRef Array3, const U& Incr3, const U& Len ) )
{
    // check empty arrays
    (function)( Array1, 1, Array2, 2, Array3, 3, ARRAY_SIZE_1 );
    if( Array3 != 0.0 )
        return false;

    Array1.Resize( ARRAY_SIZE_1, 2, 1.0 );    
    Array2.Resize( ARRAY_SIZE_1, 2, 1.0 );
    Array3.Resize( ARRAY_SIZE_1, 2, 0.0 );

    // check zero increments
    (function)( Array1, 0, Array2, 0, Array3, 0, 0 );
    if( Array3 != 0.0 )
        return false;

    return true;
}

template <class T, class TRef, class U>
static bool inputParamCheckComplex( T& Array1, T& Array2,
                                    void (*function)( const T& Array1, const U& Incr1,
                                                      TRef Array2, const U& Incr2, const U& Len ) )
{
    // check empty arrays
    (function)( Array1, 1, Array2, 2, ARRAY_SIZE_1 );
    if( Array2 != 0.0 )
        return false;

    Array1.Resize( ARRAY_SIZE_1, 2, 1.0 );    
    Array2.Resize( ARRAY_SIZE_1, 2, 0.0 );

    // check zero increments
    (function)( Array1, 0, Array2, 0, 0 );
    if( Array2 != 0.0 )
        return false;

    return true;
}

/**
 * \brief Multiply complex numbers
 *  
 * \param real1   - first number real part
 * \param imag1   - first number imaginary part
 * \param real2   - second number real part
 * \param imag2   - second number imaginary part
 * \param realRes - result real part
 * \param imagRes - result imaginary part
 */
static inline void ComplexMultiply( const double& real1, const double& imag1, 
                                    const double& real2, const double& imag2, 
                                    double& realRes, double& imagRes )
{
    // Use temp vars to handle passing same vars as argument and as a result
    double real = real1 * real2 - imag1 * imag2;
    double imag = imag1 * real2 + real1 * imag2;
    
    realRes = real;
    imagRes = imag;
}

/**
 * \brief Divide complex numbers
 *  
 * \param real1   - first number real part
 * \param imag1   - first number imaginary part
 * \param real2   - second number real part
 * \param imag2   - second number imaginary part
 * \param realRes - result real part
 * \param imagRes - result imaginary part
 *
 * \return false if operation failed because of division by zero
 */
static inline bool ComplexDivide( const double& real1, const double& imag1, 
                                  const double& real2, const double& imag2, 
                                  double& realRes, double& imagRes )
{    
    const double divisor = real2 * real2 + imag2 * imag2;
    if( 0.0 == divisor )
        return false;
     
    // Use temp vars to handle passing same vars as argument and as a result   
    double real = ( real1 * real2 + imag1 * imag2 ) / divisor;
    double imag = ( imag1 * real2 - real1 * imag2 ) / divisor;
    
    realRes = real;
    imagRes = imag;
    
    return true;
}

/**
 * \brief Converts complex number from polar to rectangular
 *  
 * \param mag     -  magnitude in polar
 * \param ph      -  phase in polar
 * \param realRes -  result real part in rectangular
 * \param imagRes -  result imaginary part in rectangular
 */
static inline void ComplexPolarToCartesian( const double& mag, const double& ph, 
                                       double& realRes, double& imagRes )
{    
    // Use temp vars to handle passing same vars as argument and as a result   
    double real = mag * cos( ph );
    double imag = mag * sin( ph );
    
    realRes = real;
    imagRes = imag;
}

/**
 * \brief Calculates the squared absolute value
 *  
 * \param real - real part
 * \param imag - imaginary part
 * 
 * \return squared absolute value
 */
static inline double ComplexMgsq( const double& real, const double& imag )
{    
    return real * real + imag * imag;
}

//##############################################################################
//#############  Expe Tests   ##################################################
//##############################################################################

TEST( ExpeTestsS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nExpe Tests: one dimensional single site array" << std::endl;
    
    FloatS1D inputs1( 1, 1.0 );
    FloatS1D results( 1, 0.0 );
    FloatS1D answers( ARRAY_SIZE_1, 0.0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.Expe ) );

    
    // VP.Expe data prepare
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = 4.85;
        answers[i] = 127.74038984602885668755247077214;
    }

    // Check full array calculation
    VP.Expe( inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
    

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
    {
        answers[i] = 0.0;
    }

    VP.Expe( inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

TEST( ExpeTestsM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nExpe Tests: one dimensional multisite array" << std::endl;

    FloatM1D inputs1( 1, 1.0 );
    FloatM1D results( 1, 0.0 );
    FloatM1D answers( ARRAY_SIZE_1, 0.0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.Expe ) );

     
    // VP.Expe data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = 4.85;
            answers[*si][i] = 127.74038984602885668755247077214;
        }
    }

    // Check full array calculation
    VP.Expe( inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
        {
            answers[*si][i] = 0.0;
        }
    }

    VP.Expe( inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

//##############################################################################
//#############  Log Tests   ##################################################
//##############################################################################

TEST( LogTestsS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nLog Tests: one dimensional single site array" << std::endl;
    
    FloatS1D inputs1( 1, 1.0 );
    FloatS1D results( 1, 0.0 );
    FloatS1D answers( ARRAY_SIZE_1, 0.0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.Log ) );

    
    // VP.Log data prepare
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = 5.43;
        answers[i] = 0.73479982958884694758477157966741;
    }

    // Check full array calculation
    VP.Log( inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
    

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
    {
        answers[i] = 0.0;
    }

    VP.Log( inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

TEST( LogTestsM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nLog Tests: one dimensional multisite array" << std::endl;

    FloatM1D inputs1( 1, 1.0 );
    FloatM1D results( 1, 0.0 );
    FloatM1D answers( ARRAY_SIZE_1, 0.0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.Log ) );

     
    // VP.Log data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = 5.43;
            answers[*si][i] = 0.73479982958884694758477157966741;
        }
    }

    // Check full array calculation
    VP.Log( inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
        {
            answers[*si][i] = 0.0;
        }
    }

    VP.Log( inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

//##############################################################################
//#############  Ln Tests   ##################################################
//##############################################################################

TEST( LnTestsS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nLn Tests: one dimensional single site array" << std::endl;
    
    FloatS1D inputs1( 1, 1.0 );
    FloatS1D results( 1, 0.0 );
    FloatS1D answers( ARRAY_SIZE_1, 0.0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.Ln ) );

    
    // VP.Ln data prepare
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = 6.42;
        answers[i] = 1.8594181177018698060808932660353;
    }

    // Check full array calculation
    VP.Ln( inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
    

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
    {
        answers[i] = 0.0;
    }

    VP.Ln( inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

TEST( LnTestsM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nLn Tests: one dimensional multisite array" << std::endl;

    FloatM1D inputs1( 1, 1.0 );
    FloatM1D results( 1, 0.0 );
    FloatM1D answers( ARRAY_SIZE_1, 0.0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.Ln ) );

     
    // VP.Ln data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = 6.42;
            answers[*si][i] = 1.8594181177018698060808932660353;
        }
    }

    // Check full array calculation
    VP.Ln( inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
        {
            answers[*si][i] = 0.0;
        }
    }

    VP.Ln( inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

//##############################################################################
//#############  Sqr Tests   ###################################################
//##############################################################################

TEST( SqrTestsS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nSqr Tests: one dimensional single site array" << std::endl;
    
    FloatS1D inputs1( 1, 1.0 );
    FloatS1D results( 1, 0.0 );
    FloatS1D answers( ARRAY_SIZE_1, 0.0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.Sqr ) );

    
    // VP.Sqr data prepare
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = 7.58;
        answers[i] = 57.4564;
    }

    // Check full array calculation
    VP.Sqr( inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
    

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
    {
        answers[i] = 0.0;
    }

    VP.Sqr( inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

TEST( SqrTestsM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nSqr Tests: one dimensional multisite array" << std::endl;

    FloatM1D inputs1( 1, 1.0 );
    FloatM1D results( 1, 0.0 );
    FloatM1D answers( ARRAY_SIZE_1, 0.0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.Sqr ) );

     
    // VP.Sqr data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = 7.58;
            answers[*si][i] = 57.4564;
        }
    }

    // Check full array calculation
    VP.Sqr( inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
        {
            answers[*si][i] = 0.0;
        }
    }

    VP.Sqr( inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

//##############################################################################
//#############  Sqrt Tests   ##################################################
//##############################################################################

TEST( SqrtTestsS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nSqrt Tests: one dimensional single site array" << std::endl;
    
    FloatS1D inputs1( 1, 1.0 );
    FloatS1D results( 1, 0.0 );
    FloatS1D answers( ARRAY_SIZE_1, 0.0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.Sqrt ) );

    
    // VP.Sqrt data prepare
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = 57.4564;
        answers[i] = 7.58;
    }

    // Check full array calculation
    VP.Sqrt( inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
    

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
    {
        answers[i] = 0.0;
    }

    VP.Sqrt( inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

TEST( SqrtTestsM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nSqrt Tests: one dimensional multisite array" << std::endl;

    FloatM1D inputs1( 1, 1.0 );
    FloatM1D results( 1, 0.0 );
    FloatM1D answers( ARRAY_SIZE_1, 0.0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.Sqrt ) );

     
    // VP.Sqrt data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = 57.4564;
            answers[*si][i] = 7.58;
        }
    }

    // Check full array calculation
    VP.Sqrt( inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
        {
            answers[*si][i] = 0.0;
        }
    }

    VP.Sqrt( inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

//##############################################################################
//#############  Xpwy Tests   ##################################################
//##############################################################################

TEST( XpwyTestsS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nXpwy Tests: one dimensional single site array" << std::endl;
    
    FloatS1D inputs1( 1, 1.0 );
    FloatS1D inputs2( 1, 1.0 );
    FloatS1D results( 1, 0.0 );
    FloatS1D answers( ARRAY_SIZE_1, 0.0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, inputs2, results, VP.Xpwy ) );

    
    // VP.Xpwy data prepare
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = 2.1;
        inputs2[i] = 10.5;
        answers[i] = 2417.1443933670951717625347415206;
    }

    // Check full array calculation
    VP.Xpwy( inputs1, 1, inputs2, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
    

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
    {
        answers[i] = 0.0;
    }

    VP.Xpwy( inputs1, 2, inputs2, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

TEST( XpwyTestsM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nXpwy Tests: one dimensional multisite array" << std::endl;

    FloatM1D inputs1( 1, 1.0 );
    FloatM1D inputs2( 1, 1.0 );
    FloatM1D results( 1, 0.0 );
    FloatM1D answers( ARRAY_SIZE_1, 0.0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, inputs2, results, VP.Xpwy ) );

     
    // VP.Xpwy data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = 2.1;
            inputs2[*si][i] = 10.5;
            answers[*si][i] = 2417.1443933670951717625347415206;
        }
    }

    // Check full array calculation
    VP.Xpwy( inputs1, 1, inputs2, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
        {
            answers[*si][i] = 0.0;
        }
    }

    VP.Xpwy( inputs1, 2, inputs2, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

//##############################################################################
//#############  Abs Tests   ###################################################
//##############################################################################

TEST( AbsTestsS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nAbs Tests: one dimensional single site array" << std::endl;
    
    FloatS1D inputs1( 1, 1.0 );
    FloatS1D results( 1, 0.0 );
    FloatS1D answers( ARRAY_SIZE_1, 0.0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.Abs ) );

    
    // VP.Abs data prepare
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = -57.4564;
        answers[i] = 57.4564;
    }

    // Check full array calculation
    VP.Abs( inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
    

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
    {
        answers[i] = 0.0;
    }

    VP.Abs( inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

TEST( AbsTestsM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nAbs Tests: one dimensional multisite array" << std::endl;

    FloatM1D inputs1( 1, 1.0 );
    FloatM1D results( 1, 0.0 );
    FloatM1D answers( ARRAY_SIZE_1, 0.0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.Abs ) );

     
    // VP.Abs data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = 7.58;
            answers[*si][i] = 7.58;
        }
    }

    // Check full array calculation
    VP.Abs( inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
        {
            answers[*si][i] = 0.0;
        }
    }

    VP.Abs( inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

TEST( AbsTestsIntS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nAbs Tests: one dimensional single site Int array" << std::endl;
    
    IntS1D inputs1( 1, 1 );
    IntS1D results( 1, 0 );
    IntS1D answers( ARRAY_SIZE_1, 0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.Abs ) );

    
    // VP.Abs data prepare
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = -57;
        answers[i] = 57;
    }

    // Check full array calculation
    VP.Abs( inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
    

    // Check partial array calculation with incr 2 
    results = 0;
    for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
    {
        answers[i] = 0;
    }

    VP.Abs( inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
}

TEST( AbsTestsIntM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nAbs Tests: one dimensional multisite Int array" << std::endl;

    IntM1D inputs1( 1, 1 );
    IntM1D results( 1, 0 );
    IntM1D answers( ARRAY_SIZE_1, 0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.Abs ) );

     
    // VP.Abs data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = 7;
            answers[*si][i] = 7;
        }
    }

    // Check full array calculation
    VP.Abs( inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );

    // Check partial array calculation with incr 2 
    results = 0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
        {
            answers[*si][i] = 0;
        }
    }

    VP.Abs( inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
}

//##############################################################################
//#############  Neg Tests   ###################################################
//##############################################################################

TEST( NegTestsS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nNeg Tests: one dimensional single site array" << std::endl;
    
    FloatS1D inputs1( 1, 1.0 );
    FloatS1D results( 1, 0.0 );
    FloatS1D answers( ARRAY_SIZE_1, 0.0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.Neg ) );

    
    // VP.Neg data prepare
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = 57.4564;
        answers[i] = -57.4564;
    }

    // Check full array calculation
    VP.Neg( inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
    

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
    {
        answers[i] = 0.0;
    }

    VP.Neg( inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

TEST( NegTestsM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nNeg Tests: one dimensional multisite array" << std::endl;

    FloatM1D inputs1( 1, 1.0 );
    FloatM1D results( 1, 0.0 );
    FloatM1D answers( ARRAY_SIZE_1, 0.0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.Neg ) );

     
    // VP.Neg data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = -7.58;
            answers[*si][i] = 7.58;
        }
    }

    // Check full array calculation
    VP.Neg( inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
        {
            answers[*si][i] = 0.0;
        }
    }

    VP.Neg( inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

TEST( NegTestsIntS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nNeg Tests: one dimensional single site Int array" << std::endl;
    
    IntS1D inputs1( 1, 1 );
    IntS1D results( 1, 0 );
    IntS1D answers( ARRAY_SIZE_1, 0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.Neg ) );

    
    // VP.Neg data prepare
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = 57;
        answers[i] = -57;
    }

    // Check full array calculation
    VP.Neg( inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
    

    // Check partial array calculation with incr 2 
    results = 0;
    for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
    {
        answers[i] = 0;
    }

    VP.Neg( inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
}

TEST( NegTestsIntM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nNeg Tests: one dimensional multisite Int array" << std::endl;

    IntM1D inputs1( 1, 1 );
    IntM1D results( 1, 0 );
    IntM1D answers( ARRAY_SIZE_1, 0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.Neg ) );

     
    // VP.Neg data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = -7;
            answers[*si][i] = 7;
        }
    }

    // Check full array calculation
    VP.Neg( inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );

    // Check partial array calculation with incr 2 
    results = 0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
        {
            answers[*si][i] = 0;
        }
    }

    VP.Neg( inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
}

//##############################################################################
//#############  Reciprocal Tests   ############################################
//##############################################################################

TEST( ReciprocalTestsS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nReciprocal Tests: one dimensional single site array" << std::endl;
    
    FloatS1D inputs1( 1, 1.0 );
    FloatS1D results( 1, 0.0 );
    FloatS1D answers( ARRAY_SIZE_1, 0.0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.Reciprocal ) );

    
    // VP.Reciprocal data prepare
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = 100;
        answers[i] = 0.01;
    }

    // Check full array calculation
    VP.Reciprocal( inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
    

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
    {
        answers[i] = 0.0;
    }

    VP.Reciprocal( inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

TEST( ReciprocalTestsM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nReciprocal Tests: one dimensional multisite array" << std::endl;

    FloatM1D inputs1( 1, 1.0 );
    FloatM1D results( 1, 0.0 );
    FloatM1D answers( ARRAY_SIZE_1, 0.0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.Reciprocal ) );

     
    // VP.Reciprocal data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = 1.25;
            answers[*si][i] = 0.8;
        }
    }

    // Check full array calculation
    VP.Reciprocal( inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
        {
            answers[*si][i] = 0.0;
        }
    }

    VP.Reciprocal( inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

//##############################################################################
//#############  Add Tests   ###################################################
//##############################################################################

TEST( AddTestsS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nAdd Tests: one dimensional single site array" << std::endl;
    
    FloatS1D inputs1( 1, 1.0 );
    FloatS1D inputs2( 1, 1.0 );
    FloatS1D results( 1, 0.0 );
    FloatS1D answers( ARRAY_SIZE_1, 0.0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, inputs2, results, VP.Add ) );

    
    // VP.Add data prepare
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = 3.45;
        inputs2[i] = 1000.1;
        answers[i] = 1003.55;
    }

    // Check full array calculation
    VP.Add( inputs1, 1, inputs2, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
    

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
    {
        answers[i] = 0.0;
    }

    VP.Add( inputs1, 2, inputs2, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

TEST( AddTestsM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nAdd Tests: one dimensional multisite array" << std::endl;

    FloatM1D inputs1( 1, 1.0 );
    FloatM1D inputs2( 1, 1.0 );
    FloatM1D results( 1, 0.0 );
    FloatM1D answers( ARRAY_SIZE_1, 0.0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, inputs2, results, VP.Add ) );

     
    // VP.Add data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = 2.1;
            inputs2[*si][i] = -10.8;
            answers[*si][i] = -8.7;
        }
    }

    // Check full array calculation
    VP.Add( inputs1, 1, inputs2, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
        {
            answers[*si][i] = 0.0;
        }
    }

    VP.Add( inputs1, 2, inputs2, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

TEST( AddTestsIntS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nAdd Tests: one dimensional single site Int array" << std::endl;
    
    IntS1D inputs1( 1, 1 );
    IntS1D inputs2( 1, 1 );
    IntS1D results( 1, 0 );
    IntS1D answers( ARRAY_SIZE_1, 0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, inputs2, results, VP.Add ) );

    
    // VP.Add data prepare
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = 3;
        inputs2[i] = 1000;
        answers[i] = 1003;
    }

    // Check full array calculation
    VP.Add( inputs1, 1, inputs2, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
    

    // Check partial array calculation with incr 2 
    results = 0;
    for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
    {
        answers[i] = 0;
    }

    VP.Add( inputs1, 2, inputs2, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
}

TEST( AddTestsIntM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nAdd Tests: one dimensional multisite Int array" << std::endl;

    IntM1D inputs1( 1, 1 );
    IntM1D inputs2( 1, 1 );
    IntM1D results( 1, 0 );
    IntM1D answers( ARRAY_SIZE_1, 0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, inputs2, results, VP.Add ) );

     
    // VP.Add data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = 2;
            inputs2[*si][i] = -10;
            answers[*si][i] = -8;
        }
    }

    // Check full array calculation
    VP.Add( inputs1, 1, inputs2, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );

    // Check partial array calculation with incr 2 
    results = 0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
        {
            answers[*si][i] = 0;
        }
    }

    VP.Add( inputs1, 2, inputs2, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
}

TEST( AddTestsUnsignedS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nAdd Tests: one dimensional single site Unsigned array" << std::endl;
    
    UnsignedS1D inputs1( 1, 1 );
    UnsignedS1D inputs2( 1, 1 );
    UnsignedS1D results( 1, 0 );
    UnsignedS1D answers( ARRAY_SIZE_1, 0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, inputs2, results, VP.Add ) );

    
    // VP.Add data prepare
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = 3;
        inputs2[i] = 1000;
        answers[i] = 1003;
    }

    // Check full array calculation
    VP.Add( inputs1, 1, inputs2, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
    

    // Check partial array calculation with incr 2 
    results = 0;
    for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
    {
        answers[i] = 0;
    }

    VP.Add( inputs1, 2, inputs2, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
}

TEST( AddTestsUnsignedM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nAdd Tests: one dimensional multisite Unsigned array" << std::endl;

    UnsignedM1D inputs1( 1, 1 );
    UnsignedM1D inputs2( 1, 1 );
    UnsignedM1D results( 1, 0 );
    UnsignedM1D answers( ARRAY_SIZE_1, 0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, inputs2, results, VP.Add ) );

     
    // VP.Add data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = 2;
            inputs2[*si][i] = 10;
            answers[*si][i] = 12;
        }
    }

    // Check full array calculation
    VP.Add( inputs1, 1, inputs2, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );

    // Check partial array calculation with incr 2 
    results = 0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
        {
            answers[*si][i] = 0;
        }
    }

    VP.Add( inputs1, 2, inputs2, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
}

//##############################################################################
//#############  Div Tests   ###################################################
//##############################################################################

TEST( DivTestsS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nDiv Tests: one dimensional single site array" << std::endl;
    
    FloatS1D inputs1( 1, 1.0 );
    FloatS1D inputs2( 1, 1.0 );
    FloatS1D results( 1, 0.0 );
    FloatS1D answers( ARRAY_SIZE_1, 0.0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, inputs2, results, VP.Div ) );

    
    // VP.Div data prepare
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = 3.75;
        inputs2[i] = 0.5;
        answers[i] = 7.5;
    }

    // Check full array calculation
    VP.Div( inputs1, 1, inputs2, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
    

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
    {
        answers[i] = 0.0;
    }

    VP.Div( inputs1, 2, inputs2, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

TEST( DivTestsM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nDiv Tests: one dimensional multisite array" << std::endl;

    FloatM1D inputs1( 1, 1.0 );
    FloatM1D inputs2( 1, 1.0 );
    FloatM1D results( 1, 0.0 );
    FloatM1D answers( ARRAY_SIZE_1, 0.0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, inputs2, results, VP.Div ) );

     
    // VP.Div data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = 2.1;
            inputs2[*si][i] = 10.5;
            answers[*si][i] = 0.2;
        }
    }

    // Check full array calculation
    VP.Div( inputs1, 1, inputs2, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
        {
            answers[*si][i] = 0.0;
        }
    }

    VP.Div( inputs1, 2, inputs2, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

TEST( DivTestsIntS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nDiv Tests: one dimensional single site Int array" << std::endl;
    
    IntS1D inputs1( 1, 1 );
    IntS1D inputs2( 1, 1 );
    IntS1D results( 1, 0 );
    IntS1D answers( ARRAY_SIZE_1, 0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, inputs2, results, VP.Div ) );

    
    // VP.Div data prepare
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = -24;
        inputs2[i] = 4;
        answers[i] = -6;
    }

    // Check full array calculation
    VP.Div( inputs1, 1, inputs2, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
    

    // Check partial array calculation with incr 2 
    results = 0;
    for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
    {
        answers[i] = 0;
    }

    VP.Div( inputs1, 2, inputs2, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
}

TEST( DivTestsIntM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nDiv Tests: one dimensional multisite Int array" << std::endl;

    IntM1D inputs1( 1, 1 );
    IntM1D inputs2( 1, 1 );
    IntM1D results( 1, 0 );
    IntM1D answers( ARRAY_SIZE_1, 0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, inputs2, results, VP.Div ) );

     
    // VP.Div data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = 12;
            inputs2[*si][i] = 4;
            answers[*si][i] = 3;
        }
    }

    // Check full array calculation
    VP.Div( inputs1, 1, inputs2, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );

    // Check partial array calculation with incr 2 
    results = 0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
        {
            answers[*si][i] = 0;
        }
    }

    VP.Div( inputs1, 2, inputs2, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
}

TEST( DivTestsUnsignedS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nDiv Tests: one dimensional single site Unsigned array" << std::endl;
    
    UnsignedS1D inputs1( 1, 1 );
    UnsignedS1D inputs2( 1, 1 );
    UnsignedS1D results( 1, 0 );
    UnsignedS1D answers( ARRAY_SIZE_1, 0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, inputs2, results, VP.Div ) );

    
    // VP.Div data prepare
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = 24;
        inputs2[i] = 4;
        answers[i] = 6;
    }

    // Check full array calculation
    VP.Div( inputs1, 1, inputs2, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
    

    // Check partial array calculation with incr 2 
    results = 0;
    for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
    {
        answers[i] = 0;
    }

    VP.Div( inputs1, 2, inputs2, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
}

TEST( DivTestsUnsignedM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nDiv Tests: one dimensional multisite Unsigned array" << std::endl;

    UnsignedM1D inputs1( 1, 1 );
    UnsignedM1D inputs2( 1, 1 );
    UnsignedM1D results( 1, 0 );
    UnsignedM1D answers( ARRAY_SIZE_1, 0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, inputs2, results, VP.Div ) );

     
    // VP.Div data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = 12;
            inputs2[*si][i] = 4;
            answers[*si][i] = 3;
        }
    }

    // Check full array calculation
    VP.Div( inputs1, 1, inputs2, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );

    // Check partial array calculation with incr 2 
    results = 0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
        {
            answers[*si][i] = 0;
        }
    }

    VP.Div( inputs1, 2, inputs2, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
}

//##############################################################################
//#############  Mul Tests   ###################################################
//##############################################################################

TEST( MulTestsS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nMul Tests: one dimensional single site array" << std::endl;
    
    FloatS1D inputs1( 1, 1.0 );
    FloatS1D inputs2( 1, 1.0 );
    FloatS1D results( 1, 0.0 );
    FloatS1D answers( ARRAY_SIZE_1, 0.0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, inputs2, results, VP.Mul ) );

    
    // VP.Mul data prepare
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = 2.5;
        inputs2[i] = -10.1;
        answers[i] = -25.25;
    }

    // Check full array calculation
    VP.Mul( inputs1, 1, inputs2, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
    

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
    {
        answers[i] = 0.0;
    }

    VP.Mul( inputs1, 2, inputs2, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

TEST( MulTestsM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nMul Tests: one dimensional multisite array" << std::endl;

    FloatM1D inputs1( 1, 1.0 );
    FloatM1D inputs2( 1, 1.0 );
    FloatM1D results( 1, 0.0 );
    FloatM1D answers( ARRAY_SIZE_1, 0.0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, inputs2, results, VP.Mul ) );

     
    // VP.Mul data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = 57.4;
            inputs2[*si][i] = 0.1;
            answers[*si][i] = 5.74;
        }
    }

    // Check full array calculation
    VP.Mul( inputs1, 1, inputs2, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
        {
            answers[*si][i] = 0.0;
        }
    }

    VP.Mul( inputs1, 2, inputs2, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

TEST( MulTestsIntS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nMul Tests: one dimensional single site Int array" << std::endl;
    
    IntS1D inputs1( 1, 1 );
    IntS1D inputs2( 1, 1 );
    IntS1D results( 1, 0 );
    IntS1D answers( ARRAY_SIZE_1, 0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, inputs2, results, VP.Mul ) );

    
    // VP.Mul data prepare
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = 12;
        inputs2[i] = -5;
        answers[i] = -60;
    }

    // Check full array calculation
    VP.Mul( inputs1, 1, inputs2, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
    

    // Check partial array calculation with incr 2 
    results = 0;
    for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
    {
        answers[i] = 0;
    }

    VP.Mul( inputs1, 2, inputs2, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
}

TEST( MulTestsIntM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nMul Tests: one dimensional multisite Int array" << std::endl;

    IntM1D inputs1( 1, 1 );
    IntM1D inputs2( 1, 1 );
    IntM1D results( 1, 0 );
    IntM1D answers( ARRAY_SIZE_1, 0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, inputs2, results, VP.Mul ) );

     
    // VP.Mul data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = 45;
            inputs2[*si][i] = 4;
            answers[*si][i] = 180;
        }
    }

    // Check full array calculation
    VP.Mul( inputs1, 1, inputs2, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );

    // Check partial array calculation with incr 2 
    results = 0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
        {
            answers[*si][i] = 0;
        }
    }

    VP.Mul( inputs1, 2, inputs2, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
}

TEST( MulTestsUnsignedS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nMul Tests: one dimensional single site Unsigned array" << std::endl;
    
    UnsignedS1D inputs1( 1, 1 );
    UnsignedS1D inputs2( 1, 1 );
    UnsignedS1D results( 1, 0 );
    UnsignedS1D answers( ARRAY_SIZE_1, 0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, inputs2, results, VP.Mul ) );

    
    // VP.Mul data prepare
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = 12;
        inputs2[i] = 5;
        answers[i] = 60;
    }

    // Check full array calculation
    VP.Mul( inputs1, 1, inputs2, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
    

    // Check partial array calculation with incr 2 
    results = 0;
    for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
    {
        answers[i] = 0;
    }

    VP.Mul( inputs1, 2, inputs2, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
}

TEST( MulTestsUnsignedM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nMul Tests: one dimensional multisite Unsigned array" << std::endl;

    UnsignedM1D inputs1( 1, 1 );
    UnsignedM1D inputs2( 1, 1 );
    UnsignedM1D results( 1, 0 );
    UnsignedM1D answers( ARRAY_SIZE_1, 0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, inputs2, results, VP.Mul ) );

     
    // VP.Mul data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = 45;
            inputs2[*si][i] = 4;
            answers[*si][i] = 180;
        }
    }

    // Check full array calculation
    VP.Mul( inputs1, 1, inputs2, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );

    // Check partial array calculation with incr 2 
    results = 0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
        {
            answers[*si][i] = 0;
        }
    }

    VP.Mul( inputs1, 2, inputs2, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
}

//##############################################################################
//#############  Sub Tests   ###################################################
//##############################################################################

TEST( SubTestsS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nSub Tests: one dimensional single site array" << std::endl;
    
    FloatS1D inputs1( 1, 1.0 );
    FloatS1D inputs2( 1, 1.0 );
    FloatS1D results( 1, 0.0 );
    FloatS1D answers( ARRAY_SIZE_1, 0.0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, inputs2, results, VP.Sub ) );

    
    // VP.Sub data prepare
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = 12.7;
        inputs2[i] = 8.2;
        answers[i] = 4.5;
    }

    // Check full array calculation
    VP.Sub( inputs1, 1, inputs2, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
    

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
    {
        answers[i] = 0.0;
    }

    VP.Sub( inputs1, 2, inputs2, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

TEST( SubTestsM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nSub Tests: one dimensional multisite array" << std::endl;

    FloatM1D inputs1( 1, 1.0 );
    FloatM1D inputs2( 1, 1.0 );
    FloatM1D results( 1, 0.0 );
    FloatM1D answers( ARRAY_SIZE_1, 0.0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, inputs2, results, VP.Sub ) );

     
    // VP.Sub data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = 2.1;
            inputs2[*si][i] = 2.2;
            answers[*si][i] = -0.1;
        }
    }

    // Check full array calculation
    VP.Sub( inputs1, 1, inputs2, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
        {
            answers[*si][i] = 0.0;
        }
    }

    VP.Sub( inputs1, 2, inputs2, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

TEST( SubTestsIntS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nSub Tests: one dimensional single site Int array" << std::endl;
    
    IntS1D inputs1( 1, 1 );
    IntS1D inputs2( 1, 1 );
    IntS1D results( 1, 0 );
    IntS1D answers( ARRAY_SIZE_1, 0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, inputs2, results, VP.Sub ) );

    
    // VP.Sub data prepare
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = 12;
        inputs2[i] = -8;
        answers[i] = 20;
    }

    // Check full array calculation
    VP.Sub( inputs1, 1, inputs2, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
    

    // Check partial array calculation with incr 2 
    results = 0;
    for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
    {
        answers[i] = 0;
    }

    VP.Sub( inputs1, 2, inputs2, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
}

TEST( SubTestsIntM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nSub Tests: one dimensional multisite Int array" << std::endl;

    IntM1D inputs1( 1, 1 );
    IntM1D inputs2( 1, 1 );
    IntM1D results( 1, 0 );
    IntM1D answers( ARRAY_SIZE_1, 0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, inputs2, results, VP.Sub ) );

     
    // VP.Sub data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = -6;
            inputs2[*si][i] = 2;
            answers[*si][i] = -8;
        }
    }

    // Check full array calculation
    VP.Sub( inputs1, 1, inputs2, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );

    // Check partial array calculation with incr 2 
    results = 0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
        {
            answers[*si][i] = 0;
        }
    }

    VP.Sub( inputs1, 2, inputs2, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
}

TEST( SubTestsUnsignedS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nSub Tests: one dimensional single site Unsigned array" << std::endl;
    
    UnsignedS1D inputs1( 1, 1 );
    UnsignedS1D inputs2( 1, 1 );
    UnsignedS1D results( 1, 0 );
    UnsignedS1D answers( ARRAY_SIZE_1, 0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, inputs2, results, VP.Sub ) );

    
    // VP.Sub data prepare
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = 12;
        inputs2[i] = 8;
        answers[i] = 4;
    }

    // Check full array calculation
    VP.Sub( inputs1, 1, inputs2, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
    

    // Check partial array calculation with incr 2 
    results = 0;
    for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
    {
        answers[i] = 0;
    }

    VP.Sub( inputs1, 2, inputs2, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
}

TEST( SubTestsUnsignedM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nSub Tests: one dimensional multisite Unsigned array" << std::endl;

    UnsignedM1D inputs1( 1, 1 );
    UnsignedM1D inputs2( 1, 1 );
    UnsignedM1D results( 1, 0 );
    UnsignedM1D answers( ARRAY_SIZE_1, 0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, inputs2, results, VP.Sub ) );

     
    // VP.Sub data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = 6;
            inputs2[*si][i] = 2;
            answers[*si][i] = 4;
        }
    }

    // Check full array calculation
    VP.Sub( inputs1, 1, inputs2, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );

    // Check partial array calculation with incr 2 
    results = 0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
        {
            answers[*si][i] = 0;
        }
    }

    VP.Sub( inputs1, 2, inputs2, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
}

//##############################################################################
//#############  SAdd Tests   ##################################################
//##############################################################################

TEST( SAddTestsS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nSAdd Tests: one dimensional single site array" << std::endl;

    FloatS scl;
    FloatS1D inputs1( 1, 1.0 );
    FloatS1D results( 1, 0.0 );
    FloatS1D answers( ARRAY_SIZE_1, 0.0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.SAdd ) );

    
    // VP.SAdd data prepare
    scl = 3.5;
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = -5.2;
        answers[i] = -1.7;
    }

    // Check full array calculation
    VP.SAdd( scl, inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
    

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
    {
        answers[i] = 0.0;
    }

    VP.SAdd( scl, inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

TEST( SAddTestsM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nSAdd Tests: one dimensional multisite array" << std::endl;

    FloatM scl;
    FloatM1D inputs1( 1, 1.0 );
    FloatM1D results( 1, 0.0 );
    FloatM1D answers( ARRAY_SIZE_1, 0.0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.SAdd ) );

     
    // VP.SAdd data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        scl[*si] = -3.6;
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = -2.6;
            answers[*si][i] = -6.2;
        }
    }

    // Check full array calculation
    VP.SAdd( scl, inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
        {
            answers[*si][i] = 0.0;
        }
    }

    VP.SAdd( scl, inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

TEST( SAddTestsIntS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nSAdd Tests: one dimensional single site Int array" << std::endl;

    IntS scl;
    IntS1D inputs1( 1, 1 );
    IntS1D results( 1, 0 );
    IntS1D answers( ARRAY_SIZE_1, 0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.SAdd ) );

    
    // VP.SAdd data prepare
    scl = 3;
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = -5;
        answers[i] = -2;
    }

    // Check full array calculation
    VP.SAdd( scl, inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
    

    // Check partial array calculation with incr 2 
    results = 0;
    for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
    {
        answers[i] = 0;
    }

    VP.SAdd( scl, inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
}

TEST( SAddTestsIntM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nSAdd Tests: one dimensional multisite Int array" << std::endl;

    IntM scl;
    IntM1D inputs1( 1, 1 );
    IntM1D results( 1, 0 );
    IntM1D answers( ARRAY_SIZE_1, 0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.SAdd ) );

     
    // VP.SAdd data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        scl[*si] = -3;
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = -2;
            answers[*si][i] = -5;
        }
    }

    // Check full array calculation
    VP.SAdd( scl, inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );

    // Check partial array calculation with incr 2 
    results = 0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
        {
            answers[*si][i] = 0;
        }
    }

    VP.SAdd( scl, inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
}

TEST( SAddTestsUnsignedS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nSAdd Tests: one dimensional single site Unsigned array" << std::endl;

    UnsignedS scl;
    UnsignedS1D inputs1( 1, 1 );
    UnsignedS1D results( 1, 0 );
    UnsignedS1D answers( ARRAY_SIZE_1, 0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.SAdd ) );

    
    // VP.SAdd data prepare
    scl = 3;
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = 5;
        answers[i] = 8;
    }

    // Check full array calculation
    VP.SAdd( scl, inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
    

    // Check partial array calculation with incr 2 
    results = 0;
    for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
    {
        answers[i] = 0;
    }

    VP.SAdd( scl, inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
}

TEST( SAddTestsUnsignedM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nSAdd Tests: one dimensional multisite Unsigned array" << std::endl;

    UnsignedM scl;
    UnsignedM1D inputs1( 1, 1 );
    UnsignedM1D results( 1, 0 );
    UnsignedM1D answers( ARRAY_SIZE_1, 0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.SAdd ) );

     
    // VP.SAdd data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        scl[*si] = 3;
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = 2;
            answers[*si][i] = 5;
        }
    }

    // Check full array calculation
    VP.SAdd( scl, inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );

    // Check partial array calculation with incr 2 
    results = 0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
        {
            answers[*si][i] = 0;
        }
    }

    VP.SAdd( scl, inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
}

//##############################################################################
//#############  SDiv Tests   ##################################################
//##############################################################################

TEST( SDivTestsS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nSDiv Tests: one dimensional single site array" << std::endl;

    FloatS scl;
    FloatS1D inputs1( 1, 1.0 );
    FloatS1D results( 1, 0.0 );
    FloatS1D answers( ARRAY_SIZE_1, 0.0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.SDiv ) );

    
    // VP.SDiv data prepare
    scl = 3.3;
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = -2.2;
        answers[i] = -1.5;
    }

    // Check full array calculation
    VP.SDiv( scl, inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
    

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
    {
        answers[i] = 0.0;
    }

    VP.SDiv( scl, inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

TEST( SDivTestsM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nSDiv Tests: one dimensional multisite array" << std::endl;

    FloatM scl;
    FloatM1D inputs1( 1, 1.0 );
    FloatM1D results( 1, 0.0 );
    FloatM1D answers( ARRAY_SIZE_1, 0.0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.SDiv ) );

     
    // VP.SDiv data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        scl[*si] = -6.6;
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = 4.4;
            answers[*si][i] = -1.5;
        }
    }

    // Check full array calculation
    VP.SDiv( scl, inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
        {
            answers[*si][i] = 0.0;
        }
    }

    VP.SDiv( scl, inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

TEST( SDivTestsIntS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nSDiv Tests: one dimensional single site Int array" << std::endl;

    IntS scl;
    IntS1D inputs1( 1, 1 );
    IntS1D results( 1, 0 );
    IntS1D answers( ARRAY_SIZE_1, 0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.SDiv ) );

    
    // VP.SDiv data prepare
    scl = 12;
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = -4;
        answers[i] = -3;
    }

    // Check full array calculation
    VP.SDiv( scl, inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
    

    // Check partial array calculation with incr 2 
    results = 0;
    for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
    {
        answers[i] = 0;
    }

    VP.SDiv( scl, inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
}

TEST( SDivTestsIntM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nSDiv Tests: one dimensional multisite Int array" << std::endl;

    IntM scl;
    IntM1D inputs1( 1, 1 );
    IntM1D results( 1, 0 );
    IntM1D answers( ARRAY_SIZE_1, 0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.SDiv ) );

     
    // VP.SDiv data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        scl[*si] = 12;
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = -2;
            answers[*si][i] = -6;
        }
    }

    // Check full array calculation
    VP.SDiv( scl, inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );

    // Check partial array calculation with incr 2 
    results = 0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
        {
            answers[*si][i] = 0;
        }
    }

    VP.SDiv( scl, inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
}

TEST( SDivTestsUnsignedS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nSDiv Tests: one dimensional single site Unsigned array" << std::endl;

    UnsignedS scl;
    UnsignedS1D inputs1( 1, 1 );
    UnsignedS1D results( 1, 0 );
    UnsignedS1D answers( ARRAY_SIZE_1, 0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.SDiv ) );

    
    // VP.SDiv data prepare
    scl = 55;
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = 11;
        answers[i] = 5;
    }

    // Check full array calculation
    VP.SDiv( scl, inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
    

    // Check partial array calculation with incr 2 
    results = 0;
    for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
    {
        answers[i] = 0;
    }

    VP.SDiv( scl, inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
}

TEST( SDivTestsUnsignedM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nSDiv Tests: one dimensional multisite Unsigned array" << std::endl;

    UnsignedM scl;
    UnsignedM1D inputs1( 1, 1 );
    UnsignedM1D results( 1, 0 );
    UnsignedM1D answers( ARRAY_SIZE_1, 0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.SDiv ) );

     
    // VP.SDiv data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        scl[*si] = 60;
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = 12;
            answers[*si][i] = 5;
        }
    }

    // Check full array calculation
    VP.SDiv( scl, inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );

    // Check partial array calculation with incr 2 
    results = 0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
        {
            answers[*si][i] = 0;
        }
    }

    VP.SDiv( scl, inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
}

//##############################################################################
//#############  SMul Tests   ##################################################
//##############################################################################

TEST( SMulTestsS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nSMul Tests: one dimensional single site array" << std::endl;

    FloatS scl;
    FloatS1D inputs1( 1, 1.0 );
    FloatS1D results( 1, 0.0 );
    FloatS1D answers( ARRAY_SIZE_1, 0.0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.SMul ) );

    
    // VP.SMul data prepare
    scl = 2.4;
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = -1.5;
        answers[i] = -3.6;
    }

    // Check full array calculation
    VP.SMul( scl, inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
    

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
    {
        answers[i] = 0.0;
    }

    VP.SMul( scl, inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

TEST( SMulTestsM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nSMul Tests: one dimensional multisite array" << std::endl;

    FloatM scl;
    FloatM1D inputs1( 1, 1.0 );
    FloatM1D results( 1, 0.0 );
    FloatM1D answers( ARRAY_SIZE_1, 0.0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.SMul ) );

     
    // VP.SMul data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        scl[*si] = -3.6;
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = -0.5;
            answers[*si][i] = 1.8;
        }
    }

    // Check full array calculation
    VP.SMul( scl, inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
        {
            answers[*si][i] = 0.0;
        }
    }

    VP.SMul( scl, inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

TEST( SMulTestsIntS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nSMul Tests: one dimensional single site Int array" << std::endl;

    IntS scl;
    IntS1D inputs1( 1, 1 );
    IntS1D results( 1, 0 );
    IntS1D answers( ARRAY_SIZE_1, 0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.SMul ) );

    
    // VP.SMul data prepare
    scl = 3;
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = -2;
        answers[i] = -6;
    }

    // Check full array calculation
    VP.SMul( scl, inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
    

    // Check partial array calculation with incr 2 
    results = 0;
    for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
    {
        answers[i] = 0;
    }

    VP.SMul( scl, inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
}

TEST( SMulTestsIntM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nSMul Tests: one dimensional multisite Int array" << std::endl;

    IntM scl;
    IntM1D inputs1( 1, 1 );
    IntM1D results( 1, 0 );
    IntM1D answers( ARRAY_SIZE_1, 0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.SMul ) );

     
    // VP.SMul data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        scl[*si] = 10;
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = -2;
            answers[*si][i] = -20;
        }
    }

    // Check full array calculation
    VP.SMul( scl, inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );

    // Check partial array calculation with incr 2 
    results = 0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
        {
            answers[*si][i] = 0;
        }
    }

    VP.SMul( scl, inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
}

TEST( SMulTestsUnsignedS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nSMul Tests: one dimensional single site Unsigned array" << std::endl;

    UnsignedS scl;
    UnsignedS1D inputs1( 1, 1 );
    UnsignedS1D results( 1, 0 );
    UnsignedS1D answers( ARRAY_SIZE_1, 0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.SMul ) );

    
    // VP.SMul data prepare
    scl = 5;
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = 6;
        answers[i] = 30;
    }

    // Check full array calculation
    VP.SMul( scl, inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
    

    // Check partial array calculation with incr 2 
    results = 0;
    for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
    {
        answers[i] = 0;
    }

    VP.SMul( scl, inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
}

TEST( SMulTestsUnsignedM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nSMul Tests: one dimensional multisite Unsigned array" << std::endl;

    UnsignedM scl;
    UnsignedM1D inputs1( 1, 1 );
    UnsignedM1D results( 1, 0 );
    UnsignedM1D answers( ARRAY_SIZE_1, 0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.SMul ) );

     
    // VP.SMul data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        scl[*si] = 3;
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = 2;
            answers[*si][i] = 6;
        }
    }

    // Check full array calculation
    VP.SMul( scl, inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );

    // Check partial array calculation with incr 2 
    results = 0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
        {
            answers[*si][i] = 0;
        }
    }

    VP.SMul( scl, inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY_EQUAL( answers, results, ARRAY_SIZE_1 );
}

//##############################################################################
//#############  Dot Tests   ###################################################
//##############################################################################

TEST( DotTestsS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nDot Tests: one dimensional single site array" << std::endl;
    
    FloatS1D inputs1( 1, 1.0 );
    FloatS1D inputs2( 1, 1.0 );
    FloatS results( 1.0 );
    FloatS answers( 0.0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, inputs2, VP.Dot ) );

    
    // VP.Dot data prepare
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = 3.4;
        inputs2[i] = 2.8;
    }
    // VP.Dot function uses other method of calculation
    answers = inputs1[0] * inputs2[0] * ARRAY_SIZE_1;

    // Check full array calculation
    results = VP.Dot( inputs1, 1, inputs2, 1, ARRAY_SIZE_1 );
    
    CHECK_CLOSE( answers, results, ERROR_LIMIT );
    

    // Check partial array calculation with incr 2 
    // VP.Dot function uses other method of calculation
    answers = inputs1[0] * inputs2[0] * ARRAY_SIZE_1 / 2;

    results = VP.Dot( inputs1, 2, inputs2, 2, ARRAY_SIZE_1/2 );

    CHECK_CLOSE( answers, results, ERROR_LIMIT );
}

TEST( DotTestsM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nDot Tests: one dimensional multisite array" << std::endl;

    FloatM1D inputs1( 1, 1.0 );
    FloatM1D inputs2( 1, 1.0 );
    FloatM results( 1.0 );
    FloatM answers( 0.0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, inputs2, VP.Dot ) );

     
    // VP.Dot data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = 3.4;
            inputs2[*si][i] = 2.8;
        }
        // VP.Dot function uses other method of calculation
        answers[*si] = inputs1[*si][0] * inputs2[*si][0] * ARRAY_SIZE_1;
    }

    // Check full array calculation
    results = VP.Dot( inputs1, 1, inputs2, 1, ARRAY_SIZE_1 );
    
    CHECK_CLOSE( answers, results, ERROR_LIMIT );

    // Check partial array calculation with incr 2 
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        // VP.Dot function uses other method of calculation
        answers[*si] = inputs1[*si][0] * inputs2[*si][0] * ARRAY_SIZE_1 / 2;
    }

    results = VP.Dot( inputs1, 2, inputs2, 2, ARRAY_SIZE_1/2 );

    CHECK_CLOSE( answers, results, ERROR_LIMIT );
}

TEST( DotTestsIntS1 )
{
    //######################################################################
    //############# One dimensional single site Int array ######################
    std::cout << "\n-------------------\nDot Tests: one dimensional single site Int array" << std::endl;
    
    IntS1D inputs1( 1, 1 );
    IntS1D inputs2( 1, 1 );
    IntS results( 1 );
    IntS answers( 0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, inputs2, VP.Dot ) );

    
    // VP.Dot data prepare
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = 3;
        inputs2[i] = -6;
    }
    // VP.Dot function uses other method of calculation
    answers = inputs1[0] * inputs2[0] * ARRAY_SIZE_1;

    // Check full array calculation
    results = VP.Dot( inputs1, 1, inputs2, 1, ARRAY_SIZE_1 );
    
    CHECK_EQUAL( answers, results );
    

    // Check partial array calculation with incr 2 
    // VP.Dot function uses other method of calculation
    answers = inputs1[0] * inputs2[0] * ARRAY_SIZE_1 / 2;

    results = VP.Dot( inputs1, 2, inputs2, 2, ARRAY_SIZE_1/2 );

    CHECK_EQUAL( answers, results );
}

TEST( DotTestsIntM1 )
{
    //######################################################################
    //############# One dimensional multisite Int array ######################
    std::cout << "\n-------------------\nDot Tests: one dimensional multisite Int array" << std::endl;

    IntM1D inputs1( 1, 1 );
    IntM1D inputs2( 1, 1 );
    IntM results( 1 );
    IntM answers( 0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, inputs2, VP.Dot ) );

     
    // VP.Dot data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = -3;
            inputs2[*si][i] = 2;
        }
        // VP.Dot function uses other method of calculation
        answers[*si] = inputs1[*si][0] * inputs2[*si][0] * ARRAY_SIZE_1;
    }

    // Check full array calculation
    results = VP.Dot( inputs1, 1, inputs2, 1, ARRAY_SIZE_1 );
    
    CHECK_EQUAL( answers, results );

    // Check partial array calculation with incr 2 
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        // VP.Dot function uses other method of calculation
        answers[*si] = inputs1[*si][0] * inputs2[*si][0] * ARRAY_SIZE_1 / 2;
    }

    results = VP.Dot( inputs1, 2, inputs2, 2, ARRAY_SIZE_1/2 );

    CHECK_EQUAL( answers, results );
}

TEST( DotTestsUnsignedS1 )
{
    //######################################################################
    //############# One dimensional single site Unsigned array ######################
    std::cout << "\n-------------------\nDot Tests: one dimensional single site Unsigned array" << std::endl;
    
    UnsignedS1D inputs1( 1, 1 );
    UnsignedS1D inputs2( 1, 1 );
    UnsignedS results( 1 );
    UnsignedS answers( 0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, inputs2, VP.Dot ) );

    
    // VP.Dot data prepare
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = 3;
        inputs2[i] = 4;
    }
    // VP.Dot function uses other method of calculation
    answers = inputs1[0] * inputs2[0] * ARRAY_SIZE_1;

    // Check full array calculation
    results = VP.Dot( inputs1, 1, inputs2, 1, ARRAY_SIZE_1 );
    
    CHECK_EQUAL( answers, results );
    

    // Check partial array calculation with incr 2 
    // VP.Dot function uses other method of calculation
    answers = inputs1[0] * inputs2[0] * ARRAY_SIZE_1 / 2;

    results = VP.Dot( inputs1, 2, inputs2, 2, ARRAY_SIZE_1/2 );

    CHECK_EQUAL( answers, results );
}

TEST( DotTestsUnsignedM1 )
{
    //######################################################################
    //############# One dimensional multisite Unsigned array ######################
    std::cout << "\n-------------------\nDot Tests: one dimensional multisite Unsigned array" << std::endl;

    UnsignedM1D inputs1( 1, 1 );
    UnsignedM1D inputs2( 1, 1 );
    UnsignedM results( 1 );
    UnsignedM answers( 0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, inputs2, VP.Dot ) );

     
    // VP.Dot data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = 4;
            inputs2[*si][i] = 2;
        }
        // VP.Dot function uses other method of calculation
        answers[*si] = inputs1[*si][0] * inputs2[*si][0] * ARRAY_SIZE_1;
    }

    // Check full array calculation
    results = VP.Dot( inputs1, 1, inputs2, 1, ARRAY_SIZE_1 );
    
    CHECK_EQUAL( answers, results );

    // Check partial array calculation with incr 2 
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        // VP.Dot function uses other method of calculation
        answers[*si] = inputs1[*si][0] * inputs2[*si][0] * ARRAY_SIZE_1 / 2;
    }

    results = VP.Dot( inputs1, 2, inputs2, 2, ARRAY_SIZE_1/2 );

    CHECK_EQUAL( answers, results );
}

//##############################################################################
//#############  Sigma Tests   #################################################
//##############################################################################

TEST( SigmaTestsS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nSigma Tests: one dimensional single site array" << std::endl;
    
    FloatS1D inputs1( 1, 1.0 );
    FloatS results( 1.0 );
    FloatS answers( 0.0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, VP.Sigma ) );

    
    // VP.Sigma data prepare
    inputs1[0] = 2.0;
    inputs1[1] = 4.0;
    inputs1[2] = 4.0;
    inputs1[3] = 4.0;
    inputs1[4] = 5.0;
    inputs1[5] = 5.0;
    inputs1[6] = 7.0;
    inputs1[7] = 9.0;
    answers = 2.138089935299395;

    // Check full array calculation
    results = VP.Sigma( inputs1, 1, 8 );
    
    CHECK_CLOSE( answers, results, ERROR_LIMIT );
    

    // Check partial array calculation with incr 2 
    inputs1[0] = 2.0;
    inputs1[2] = 4.0;
    inputs1[4] = 4.0;
    inputs1[6] = 4.0;
    inputs1[8] = 5.0;
    inputs1[10] = 5.0;
    inputs1[12] = 7.0;
    inputs1[14] = 9.0;

    results = VP.Sigma( inputs1, 2, 8 );

    CHECK_CLOSE( answers, results, ERROR_LIMIT );
}

TEST( SigmaTestsM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nSigma Tests: one dimensional multisite array" << std::endl;

    FloatM1D inputs1( 1, 1.0 );
    FloatM results( 1.0 );
    FloatM answers( 0.0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, VP.Sigma ) );

     
    // VP.Sigma data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        inputs1[*si][0] = 2.0;
        inputs1[*si][1] = 4.0;
        inputs1[*si][2] = 4.0;
        inputs1[*si][3] = 4.0;
        inputs1[*si][4] = 5.0;
        inputs1[*si][5] = 5.0;
        inputs1[*si][6] = 7.0;
        inputs1[*si][7] = 9.0;
        answers[*si] = 2.138089935299395;
    }

    // Check full array calculation
    results = VP.Sigma( inputs1, 1, 8 );
    
    CHECK_CLOSE( answers, results, ERROR_LIMIT );

    // Check partial array calculation with incr 2 
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        inputs1[*si][0] = 2.0;
        inputs1[*si][2] = 4.0;
        inputs1[*si][4] = 4.0;
        inputs1[*si][6] = 4.0;
        inputs1[*si][8] = 5.0;
        inputs1[*si][10] = 5.0;
        inputs1[*si][12] = 7.0;
        inputs1[*si][14] = 9.0;
    }

    results = VP.Sigma( inputs1, 2, 8 );

    CHECK_CLOSE( answers, results, ERROR_LIMIT );
}

TEST( SigmaTestsIntS1 )
{
    //######################################################################
    //############# One dimensional single site Int array ######################
    std::cout << "\n-------------------\nSigma Tests: one dimensional single site Int array" << std::endl;
    
    IntS1D inputs1( 1, 1 );
    IntS results( 1 );
    IntS answers( 0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, VP.Sigma ) );

    
    // VP.Sigma data prepare
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = i;
    }
    // VP.Sigma function uses other method of calculation
    answers = 29;

    // Check full array calculation
    results = VP.Sigma( inputs1, 1, ARRAY_SIZE_1 );
    
    CHECK_EQUAL( answers, results );
    

    // Check partial array calculation with incr 2 
    // VP.Sigma function uses other method of calculation
    answers = 29;

    results = VP.Sigma( inputs1, 2, ARRAY_SIZE_1/2 );

    CHECK_EQUAL( answers, results );
}

TEST( SigmaTestsIntM1 )
{
    //######################################################################
    //############# One dimensional multisite Int array ######################
    std::cout << "\n-------------------\nSigma Tests: one dimensional multisite Int array" << std::endl;

    IntM1D inputs1( 1, 1 );
    IntM results( 1 );
    IntM answers( 0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, VP.Sigma ) );

     
    // VP.Sigma data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = i;
        }
        // VP.Sigma function uses other method of calculation
        answers[*si] = 29;
    }

    // Check full array calculation
    results = VP.Sigma( inputs1, 1, ARRAY_SIZE_1 );
    
    CHECK_EQUAL( answers, results );

    // Check partial array calculation with incr 2 
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        // VP.Sigma function uses other method of calculation
        answers[*si] = 29;
    }

    results = VP.Sigma( inputs1, 2, ARRAY_SIZE_1/2 );

    CHECK_EQUAL( answers, results );
}

TEST( SigmaTestsUnsignedS1 )
{
    //######################################################################
    //############# One dimensional single site Unsigned array ######################
    std::cout << "\n-------------------\nSigma Tests: one dimensional single site Unsigned array" << std::endl;
    
    UnsignedS1D inputs1( 1, 1 );
    UnsignedS results( 1 );
    UnsignedS answers( 0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, VP.Sigma ) );

    
    // VP.Sigma data prepare
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = i;
    }
    // VP.Sigma function uses other method of calculation
    answers = 29;

    // Check full array calculation
    results = VP.Sigma( inputs1, 1, ARRAY_SIZE_1 );
    
    CHECK_EQUAL( answers, results );
    

    // Check partial array calculation with incr 2 
    // VP.Sigma function uses other method of calculation
    answers = 29;

    results = VP.Sigma( inputs1, 2, ARRAY_SIZE_1/2 );

    CHECK_EQUAL( answers, results );
}

TEST( SigmaTestsUnsignedM1 )
{
    //######################################################################
    //############# One dimensional multisite Unsigned array ######################
    std::cout << "\n-------------------\nSigma Tests: one dimensional multisite Unsigned array" << std::endl;

    UnsignedM1D inputs1( 1, 1 );
    UnsignedM results( 1 );
    UnsignedM answers( 0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, VP.Sigma ) );

     
    // VP.Sigma data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = i;
        }
        // VP.Sigma function uses other method of calculation
        answers[*si] = 29;
    }

    // Check full array calculation
    results = VP.Sigma( inputs1, 1, ARRAY_SIZE_1 );
    
    CHECK_EQUAL( answers, results );

    // Check partial array calculation with incr 2 
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        // VP.Sigma function uses other method of calculation
        answers[*si] = 29;
    }

    results = VP.Sigma( inputs1, 2, ARRAY_SIZE_1/2 );

    CHECK_EQUAL( answers, results );
}

//##############################################################################
//#############  Sum Tests   ###################################################
//##############################################################################

TEST( SumTestsS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nSum Tests: one dimensional single site array" << std::endl;
    
    FloatS1D inputs1( 1, 1.0 );
    FloatS results( 1.0 );
    FloatS answers( 0.0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, VP.Sum ) );

    
    // VP.Sum data prepare
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = 3.4;
    }
    // VP.Sum function uses other method of calculation
    answers = inputs1[0] * ARRAY_SIZE_1;

    // Check full array calculation
    results = VP.Sum( inputs1, 1, ARRAY_SIZE_1 );
    
    CHECK_CLOSE( answers, results, ERROR_LIMIT );
    

    // Check partial array calculation with incr 2 
    // VP.Sum function uses other method of calculation
    answers = inputs1[0] * ARRAY_SIZE_1 / 2;

    results = VP.Sum( inputs1, 2, ARRAY_SIZE_1/2 );

    CHECK_CLOSE( answers, results, ERROR_LIMIT );
}

TEST( SumTestsM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nSum Tests: one dimensional multisite array" << std::endl;

    FloatM1D inputs1( 1, 1.0 );
    FloatM results( 1.0 );
    FloatM answers( 0.0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, VP.Sum ) );

     
    // VP.Sum data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = 3.4;
        }
        // VP.Sum function uses other method of calculation
        answers[*si] = inputs1[*si][0] * ARRAY_SIZE_1;
    }

    // Check full array calculation
    results = VP.Sum( inputs1, 1, ARRAY_SIZE_1 );
    
    CHECK_CLOSE( answers, results, ERROR_LIMIT );

    // Check partial array calculation with incr 2 
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        // VP.Sum function uses other method of calculation
        answers[*si] = inputs1[*si][0] * ARRAY_SIZE_1 / 2;
    }

    results = VP.Sum( inputs1, 2, ARRAY_SIZE_1/2 );

    CHECK_CLOSE( answers, results, ERROR_LIMIT );
}

TEST( SumTestsIntS1 )
{
    //######################################################################
    //############# One dimensional single site Int array ######################
    std::cout << "\n-------------------\nSum Tests: one dimensional single site Int array" << std::endl;
    
    IntS1D inputs1( 1, 1 );
    IntS results( 1 );
    IntS answers( 0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, VP.Sum ) );

    
    // VP.Sum data prepare
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = -4;
    }
    // VP.Sum function uses other method of calculation
    answers = inputs1[0] * ARRAY_SIZE_1;

    // Check full array calculation
    results = VP.Sum( inputs1, 1, ARRAY_SIZE_1 );
    
    CHECK_EQUAL( answers, results );
    

    // Check partial array calculation with incr 2 
    // VP.Sum function uses other method of calculation
    answers = inputs1[0] * ARRAY_SIZE_1 / 2;

    results = VP.Sum( inputs1, 2, ARRAY_SIZE_1/2 );

    CHECK_EQUAL( answers, results );
}

TEST( SumTestsIntM1 )
{
    //######################################################################
    //############# One dimensional multisite Int array ######################
    std::cout << "\n-------------------\nSum Tests: one dimensional multisite Int array" << std::endl;

    IntM1D inputs1( 1, 1 );
    IntM results( 1 );
    IntM answers( 0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, VP.Sum ) );

     
    // VP.Sum data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = -3;
        }
        // VP.Sum function uses other method of calculation
        answers[*si] = inputs1[*si][0] * ARRAY_SIZE_1;
    }

    // Check full array calculation
    results = VP.Sum( inputs1, 1, ARRAY_SIZE_1 );
    
    CHECK_EQUAL( answers, results );

    // Check partial array calculation with incr 2 
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        // VP.Sum function uses other method of calculation
        answers[*si] = inputs1[*si][0] * ARRAY_SIZE_1 / 2;
    }

    results = VP.Sum( inputs1, 2, ARRAY_SIZE_1/2 );

    CHECK_EQUAL( answers, results );
}

TEST( SumTestsUnsignedS1 )
{
    //######################################################################
    //############# One dimensional single site Unsigned array ######################
    std::cout << "\n-------------------\nSum Tests: one dimensional single site Unsigned array" << std::endl;
    
    UnsignedS1D inputs1( 1, 1 );
    UnsignedS results( 1 );
    UnsignedS answers( 0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, VP.Sum ) );

    
    // VP.Sum data prepare
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = 3;
    }
    // VP.Sum function uses other method of calculation
    answers = inputs1[0] * ARRAY_SIZE_1;

    // Check full array calculation
    results = VP.Sum( inputs1, 1, ARRAY_SIZE_1 );
    
    CHECK_EQUAL( answers, results );
    

    // Check partial array calculation with incr 2 
    // VP.Sum function uses other method of calculation
    answers = inputs1[0] * ARRAY_SIZE_1 / 2;

    results = VP.Sum( inputs1, 2, ARRAY_SIZE_1/2 );

    CHECK_EQUAL( answers, results );
}

TEST( SumTestsUnsignedM1 )
{
    //######################################################################
    //############# One dimensional multisite Unsigned array ######################
    std::cout << "\n-------------------\nSum Tests: one dimensional multisite Unsigned array" << std::endl;

    UnsignedM1D inputs1( 1, 1 );
    UnsignedM results( 1 );
    UnsignedM answers( 0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, VP.Sum ) );

     
    // VP.Sum data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = 4;
        }
        // VP.Sum function uses other method of calculation
        answers[*si] = inputs1[*si][0] * ARRAY_SIZE_1;
    }

    // Check full array calculation
    results = VP.Sum( inputs1, 1, ARRAY_SIZE_1 );
    
    CHECK_EQUAL( answers, results );

    // Check partial array calculation with incr 2 
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        // VP.Sum function uses other method of calculation
        answers[*si] = inputs1[*si][0] * ARRAY_SIZE_1 / 2;
    }

    results = VP.Sum( inputs1, 2, ARRAY_SIZE_1/2 );

    CHECK_EQUAL( answers, results );
}

//##############################################################################
//#############  Sumsq Tests   #################################################
//##############################################################################

TEST( SumsqTestsS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nSumsq Tests: one dimensional single site array" << std::endl;
    
    FloatS1D inputs1( 1, 1.0 );
    FloatS results( 1.0 );
    FloatS answers( 0.0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, VP.Sumsq ) );

    
    // VP.Sumsq data prepare
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = 3.4;
    }
    // VP.Sumsq function uses other method of calculation
    answers = inputs1[0] * inputs1[0] * ARRAY_SIZE_1;

    // Check full array calculation
    results = VP.Sumsq( inputs1, 1, ARRAY_SIZE_1 );
    
    CHECK_CLOSE( answers, results, ERROR_LIMIT );
    

    // Check partial array calculation with incr 2 
    // VP.Sumsq function uses other method of calculation
    answers = inputs1[0] * inputs1[0] * ARRAY_SIZE_1 / 2;

    results = VP.Sumsq( inputs1, 2, ARRAY_SIZE_1/2 );

    CHECK_CLOSE( answers, results, ERROR_LIMIT );
}

TEST( SumsqTestsM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nSumsq Tests: one dimensional multisite array" << std::endl;

    FloatM1D inputs1( 1, 1.0 );
    FloatM results( 1.0 );
    FloatM answers( 0.0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, VP.Sumsq ) );

     
    // VP.Sumsq data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = 3.4;
        }
        // VP.Sumsq function uses other method of calculation
        answers[*si] = inputs1[*si][0] * inputs1[*si][0] * ARRAY_SIZE_1;
    }

    // Check full array calculation
    results = VP.Sumsq( inputs1, 1, ARRAY_SIZE_1 );
    
    CHECK_CLOSE( answers, results, ERROR_LIMIT );

    // Check partial array calculation with incr 2 
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        // VP.Sumsq function uses other method of calculation
        answers[*si] = inputs1[*si][0] * inputs1[*si][0] * ARRAY_SIZE_1 / 2;
    }

    results = VP.Sumsq( inputs1, 2, ARRAY_SIZE_1/2 );

    CHECK_CLOSE( answers, results, ERROR_LIMIT );
}

TEST( SumsqTestsIntS1 )
{
    //######################################################################
    //############# One dimensional single site Int array ######################
    std::cout << "\n-------------------\nSumsq Tests: one dimensional single site Int array" << std::endl;
    
    IntS1D inputs1( 1, 1 );
    IntS results( 1 );
    IntS answers( 0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, VP.Sumsq ) );

    
    // VP.Sumsq data prepare
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = -4;
    }
    // VP.Sumsq function uses other method of calculation
    answers = inputs1[0] * inputs1[0] * ARRAY_SIZE_1;

    // Check full array calculation
    results = VP.Sumsq( inputs1, 1, ARRAY_SIZE_1 );
    
    CHECK_EQUAL( answers, results );
    

    // Check partial array calculation with incr 2 
    // VP.Sumsq function uses other method of calculation
    answers = inputs1[0] * inputs1[0] * ARRAY_SIZE_1 / 2;

    results = VP.Sumsq( inputs1, 2, ARRAY_SIZE_1/2 );

    CHECK_EQUAL( answers, results );
}

TEST( SumsqTestsIntM1 )
{
    //######################################################################
    //############# One dimensional multisite Int array ######################
    std::cout << "\n-------------------\nSumsq Tests: one dimensional multisite Int array" << std::endl;

    IntM1D inputs1( 1, 1 );
    IntM results( 1 );
    IntM answers( 0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, VP.Sumsq ) );

     
    // VP.Sumsq data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = -3;
        }
        // VP.Sumsq function uses other method of calculation
        answers[*si] = inputs1[*si][0] * inputs1[*si][0] * ARRAY_SIZE_1;
    }

    // Check full array calculation
    results = VP.Sumsq( inputs1, 1, ARRAY_SIZE_1 );
    
    CHECK_EQUAL( answers, results );

    // Check partial array calculation with incr 2 
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        // VP.Sumsq function uses other method of calculation
        answers[*si] = inputs1[*si][0] * inputs1[*si][0] * ARRAY_SIZE_1 / 2;
    }

    results = VP.Sumsq( inputs1, 2, ARRAY_SIZE_1/2 );

    CHECK_EQUAL( answers, results );
}

TEST( SumsqTestsUnsignedS1 )
{
    //######################################################################
    //############# One dimensional single site Unsigned array ######################
    std::cout << "\n-------------------\nSumsq Tests: one dimensional single site Unsigned array" << std::endl;
    
    UnsignedS1D inputs1( 1, 1 );
    UnsignedS results( 1 );
    UnsignedS answers( 0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, VP.Sumsq ) );

    
    // VP.Sumsq data prepare
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = 3;
    }
    // VP.Sumsq function uses other method of calculation
    answers = inputs1[0] * inputs1[0] * ARRAY_SIZE_1;

    // Check full array calculation
    results = VP.Sumsq( inputs1, 1, ARRAY_SIZE_1 );
    
    CHECK_EQUAL( answers, results );
    

    // Check partial array calculation with incr 2 
    // VP.Sumsq function uses other method of calculation
    answers = inputs1[0] * inputs1[0] * ARRAY_SIZE_1 / 2;

    results = VP.Sumsq( inputs1, 2, ARRAY_SIZE_1/2 );

    CHECK_EQUAL( answers, results );
}

TEST( SumsqTestsUnsignedM1 )
{
    //######################################################################
    //############# One dimensional multisite Unsigned array ######################
    std::cout << "\n-------------------\nSumsq Tests: one dimensional multisite Unsigned array" << std::endl;

    UnsignedM1D inputs1( 1, 1 );
    UnsignedM results( 1 );
    UnsignedM answers( 0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, VP.Sumsq ) );

     
    // VP.Sumsq data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i] = 4;
        }
        // VP.Sumsq function uses other method of calculation
        answers[*si] = inputs1[*si][0] * inputs1[*si][0] * ARRAY_SIZE_1;
    }

    // Check full array calculation
    results = VP.Sumsq( inputs1, 1, ARRAY_SIZE_1 );
    
    CHECK_EQUAL( answers, results );

    // Check partial array calculation with incr 2 
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        // VP.Sumsq function uses other method of calculation
        answers[*si] = inputs1[*si][0] * inputs1[*si][0] * ARRAY_SIZE_1 / 2;
    }

    results = VP.Sumsq( inputs1, 2, ARRAY_SIZE_1/2 );

    CHECK_EQUAL( answers, results );
}

//##############################################################################
//#############  Npolynomial Tests   ###########################################
//##############################################################################

TEST( NpolynomialTestsS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nNpolynomial Tests: one dimensional single site array" << std::endl;
    
    FloatS1D inputs1( 1, 1.0 );
    FloatS1D inputs2( 1, 1.0 );
    FloatS1D results( 1, 0.0 );
    FloatS1D answers( ARRAY_SIZE_1, 0.0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, inputs2, results, VP.Npolynomial ) );

    
    // VP.Npolynomial data prepare
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i] = 10.0;
        answers[i] = 4567.0;
    }
    inputs2[0] = 4.0;
	inputs2[1] = 5.0;
	inputs2[2] = 6.0;
	inputs2[3] = 7.0;

    // Check full array calculation
    VP.Npolynomial( inputs1, 1, inputs2, 1, results, 1, ARRAY_SIZE_1, 3 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
    

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
    {
        answers[i] = 0.0;
    }
	inputs2[0] = 4.0;
	inputs2[1] = 0.0;
	inputs2[2] = 5.0;
	inputs2[3] = 0.0;
	inputs2[4] = 6.0;
	inputs2[5] = 0.0;
	inputs2[6] = 7.0;

    VP.Npolynomial( inputs1, 2, inputs2, 2, results, 2, ARRAY_SIZE_1/2, 3 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

TEST( NpolynomialTestsM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nNpolynomial Tests: one dimensional multisite array" << std::endl;

    FloatM1D inputs1( 1, 1.0 );
    FloatM1D inputs2( 1, 1.0 );
    FloatM1D results( 1, 0.0 );
    FloatM1D answers( ARRAY_SIZE_1, 0.0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, inputs2, results, VP.Npolynomial ) );

     
    // VP.Npolynomial data prepare
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
		for( int i = 0; i < ARRAY_SIZE_1; i++ )
		{
			inputs1[*si][i] = 10.0;
			answers[*si][i] = 4567.0;
		}
		inputs2[*si][0] = 4.0;
		inputs2[*si][1] = 5.0;
		inputs2[*si][2] = 6.0;
		inputs2[*si][3] = 7.0;
    }

    // Check full array calculation
    VP.Npolynomial( inputs1, 1, inputs2, 1, results, 1, ARRAY_SIZE_1, 3 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
		for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
		{
			answers[*si][i] = 0.0;
		}
		inputs2[*si][0] = 4.0;
		inputs2[*si][1] = 0.0;
		inputs2[*si][2] = 5.0;
		inputs2[*si][3] = 0.0;
		inputs2[*si][4] = 6.0;
		inputs2[*si][5] = 0.0;
		inputs2[*si][6] = 7.0;
    }

    VP.Npolynomial( inputs1, 2, inputs2, 2, results, 2, ARRAY_SIZE_1/2, 3 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

//##############################################################################
//#############  ComplexMultiply Tests   ##################################################
//##############################################################################

TEST( ComplexMultiplyTestsS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nComplexMultiply Tests: one dimensional single site array" << std::endl;
    
    FloatS1D inputs1( 1, 1.0 );
    FloatS1D inputs2( 1, 1.0 );
    FloatS1D results( 1, 0.0 );
    FloatS1D answers( ARRAY_SIZE_1, 1.0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, inputs2, results, VP.ComplexMultiply ) );

    
    // Check (3.5+7.2i) * (2.5+4.8i) = -25.81+34.8i
    // VP.ComplexMultiply uses other method of calculation with std::complex
    double real1 = 3.5, imag1 = 7.2;
    double real2 = 2.5, imag2 = 4.8;
    double realRes, imagRes;
    ComplexMultiply( real1, imag1, real2, imag2, realRes, imagRes );
    
    bool real_part = true;
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        if( real_part )
        {        
            // Real parts
            inputs1[i] = real1;
            inputs2[i] = real2;
            answers[i] = realRes;
            
            real_part = false;
        }
        else
        {
            // Imaginary parts
            inputs1[i] = imag1;
            inputs2[i] = imag2;
            answers[i] = imagRes;
            
            real_part = true;
        }
    }

    // Check full array calculation
    VP.ComplexMultiply( inputs1, 1, inputs2, 1, results, 1, ARRAY_SIZE_1/2 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
    

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( int i = 2; i < ARRAY_SIZE_1; i+=4 )
    {
        answers[i] = 0.0;
        answers[i+1] = 0.0;
    }

    VP.ComplexMultiply( inputs1, 2, inputs2, 2, results, 2, ARRAY_SIZE_1/4 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

TEST( ComplexMultiplyTestsM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nComplexMultiply Tests: one dimensional multisite array" << std::endl;

    FloatM1D inputs1( 1, 1.0 );
    FloatM1D inputs2( 1, 1.0 );        
    FloatM1D results( 1, 0.0 );
    FloatM1D answers( ARRAY_SIZE_1, 0.0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, inputs2, results, VP.ComplexMultiply ) );


    // Check (3.5+7.2i) * (2.5+4.8i) = -25.81+34.8i
    // VP.ComplexMultiply uses other method of calculation with std::complex
    double real1 = 3.5, imag1 = 7.2;
    double real2 = 2.5, imag2 = 4.8;
    double realRes, imagRes;
    ComplexMultiply( real1, imag1, real2, imag2, realRes, imagRes );

    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        bool real_part = true;
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            if( real_part )
            {
                // Real parts
                inputs1[*si][i] = real1;
                inputs2[*si][i] = real2;
                answers[*si][i] = realRes;
                
                real_part = false;
            }
            else
            {
                // Imaginary parts
                inputs1[*si][i] = imag1; 
                inputs2[*si][i] = imag2;
                answers[*si][i] = imagRes;
                
                real_part = true;
            }
        }
    }

    // Check full array calculation
    VP.ComplexMultiply( inputs1, 1, inputs2, 1, results, 1, ARRAY_SIZE_1/2 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 2; i < ARRAY_SIZE_1; i+=4 )
        {
            answers[*si][i] = 0.0;
            answers[*si][i+1] = 0.0;
        }
    }

    VP.ComplexMultiply( inputs1, 2, inputs2, 2, results, 2, ARRAY_SIZE_1/4 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

TEST( ComplexMultiplyTestsS2 )
{
    //######################################################################
    //############# Two dimensional single site array ######################
    std::cout << "\n-------------------\nComplexMultiply Tests: two dimensional single site array" << std::endl;
    
    FloatS2D inputs1( 1, 2, 1.0 );
    FloatS2D inputs2( 1, 2, 1.0 );
    FloatS2D results( 1, 2, 0.0 );
    FloatS2D answers( ARRAY_SIZE_1, 2, 0.0 );
    
    
    // Input parameter check
    CHECK( inputParamCheckComplex( inputs1, inputs2, results, VP.ComplexMultiply ) );

    
    // Check (3.5+7.2i) * (2.5+4.8i) = -25.81+34.8i
    // VP.ComplexMultiply uses other method of calculation with std::complex
    double real1 = 3.5, imag1 = 7.2;
    double real2 = 2.5, imag2 = 4.8;
    double realRes, imagRes;
    ComplexMultiply( real1, imag1, real2, imag2, realRes, imagRes );
    
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i][0] = real1;
        inputs1[i][1] = imag1;
        inputs2[i][0] = real2;
        inputs2[i][1] = imag2;
        answers[i][0] = realRes;
        answers[i][1] = imagRes;
    }

    // Check full array calculation
    VP.ComplexMultiply( inputs1, 1, inputs2, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY2D_CLOSE( answers, results, ARRAY_SIZE_1, 2, ERROR_LIMIT );
    

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
    {
        answers[i][0] = 0.0;
        answers[i][1] = 0.0;
    }

    VP.ComplexMultiply( inputs1, 2, inputs2, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY2D_CLOSE( answers, results, ARRAY_SIZE_1, 2, ERROR_LIMIT );
}

TEST( ComplexMultiplyTestsM2 )
{
    //######################################################################
    //############# Two dimensional multisite array ######################
    std::cout << "\n-------------------\nComplexMultiply Tests: two dimensional multisite array" << std::endl;

    FloatM2D inputs1( 1, 2, 1.0 );
    FloatM2D inputs2( 1, 2, 1.0 );        
    FloatM2D results( 1, 2, 0.0 );
    FloatM2D answers( ARRAY_SIZE_1, 2, 0.0 );


    // Input parameter check
    CHECK( inputParamCheckComplex( inputs1, inputs2, results, VP.ComplexMultiply ) );


    // Check (3.5+7.2i) * (2.5+4.8i) = -25.81+34.8i
    // VP.ComplexMultiply uses other method of calculation with std::complex
    double real1 = 3.5, imag1 = 7.2;
    double real2 = 2.5, imag2 = 4.8;
    double realRes, imagRes;
    ComplexMultiply( real1, imag1, real2, imag2, realRes, imagRes );

    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        bool real_part = true;
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i][0] = real1;
            inputs1[*si][i][1] = imag1;
            inputs2[*si][i][0] = real2;
            inputs2[*si][i][1] = imag2;
            answers[*si][i][0] = realRes;
            answers[*si][i][1] = imagRes;
        }
    }

    // Check full array calculation
    VP.ComplexMultiply( inputs1, 1, inputs2, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY2D_CLOSE( answers, results, ARRAY_SIZE_1, 2, ERROR_LIMIT );

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
        {
            answers[*si][i][0] = 0.0;
            answers[*si][i][1] = 0.0;
        }
    }

    VP.ComplexMultiply( inputs1, 2, inputs2, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY2D_CLOSE( answers, results, ARRAY_SIZE_1, 2, ERROR_LIMIT );
}

//##############################################################################
//#############  ComplexDivide Tests   ##################################################
//##############################################################################

TEST( ComplexDivideTestsS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nComplexDivide Tests: one dimensional single site array" << std::endl;
    
    FloatS1D inputs1( 1, 1.0 );
    FloatS1D inputs2( 1, 1.0 );
    FloatS1D results( 1, 0.0 );
    FloatS1D answers( ARRAY_SIZE_1, 0.0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, inputs2, results, VP.ComplexDivide ) );

    
    // Check (5.6+7.5i) / (1.2+6.7i) = 1.23138-0.61558i
    // VP.ComplexDivide uses other method of calculation with std::complex
    double real1 = 5.6, imag1 = 7.5;
    double real2 = 1.2, imag2 = 6.7;
    double realRes, imagRes;
    ComplexDivide( real1, imag1, real2, imag2, realRes, imagRes );
    
    bool real_part = true;
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        if( real_part )
        {        
            // Real parts
            inputs1[i] = real1;
            inputs2[i] = real2;
            answers[i] = realRes;
            
            real_part = false;
        }
        else
        {
            // Imaginary parts
            inputs1[i] = imag1;
            inputs2[i] = imag2;
            answers[i] = imagRes;
            
            real_part = true;
        }
    }

    // Check full array calculation
    VP.ComplexDivide( inputs1, 1, inputs2, 1, results, 1, ARRAY_SIZE_1/2 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
    

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( int i = 2; i < ARRAY_SIZE_1; i+=4 )
    {
        answers[i] = 0.0;
        answers[i+1] = 0.0;
    }

    VP.ComplexDivide( inputs1, 2, inputs2, 2, results, 2, ARRAY_SIZE_1/4 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

TEST( ComplexDivideTestsM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nComplexDivide Tests: one dimensional multisite array" << std::endl;

    FloatM1D inputs1( 1, 1.0 );
    FloatM1D inputs2( 1, 1.0 );        
    FloatM1D results( 1, 0.0 );
    FloatM1D answers( ARRAY_SIZE_1, 0.0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, inputs2, results, VP.ComplexDivide ) );

     
    // Check (5.6+7.5i) / (1.2+6.7i) = 1.23138-0.61558i
    // VP.ComplexDivide uses other method of calculation with std::complex
    double real1 = 5.6, imag1 = 7.5;
    double real2 = 1.2, imag2 = 6.7;
    double realRes, imagRes;
    ComplexDivide( real1, imag1, real2, imag2, realRes, imagRes );

    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        bool real_part = true;
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            if( real_part )
            {
                // Real parts
                inputs1[*si][i] = real1;
                inputs2[*si][i] = real2;
                answers[*si][i] = realRes;
                
                real_part = false;
            }
            else
            {
                // Imaginary parts
                inputs1[*si][i] = imag1; 
                inputs2[*si][i] = imag2;
                answers[*si][i] = imagRes;
                
                real_part = true;
            }
        }
    }

    // Check full array calculation
    VP.ComplexDivide( inputs1, 1, inputs2, 1, results, 1, ARRAY_SIZE_1/2 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 2; i < ARRAY_SIZE_1; i+=4 )
        {
            answers[*si][i] = 0.0;
            answers[*si][i+1] = 0.0;
        }
    }

    VP.ComplexDivide( inputs1, 2, inputs2, 2, results, 2, ARRAY_SIZE_1/4 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

TEST( ComplexDivideTestsS2 )
{
    //######################################################################
    //############# Two dimensional single site array ######################
    std::cout << "\n-------------------\nComplexDivide Tests: two dimensional single site array" << std::endl;
    
    FloatS2D inputs1( 1, 2, 1.0 );
    FloatS2D inputs2( 1, 2, 1.0 );
    FloatS2D results( 1, 2, 0.0 );
    FloatS2D answers( ARRAY_SIZE_1, 2, 0.0 );
    
    
    // Input parameter check
    CHECK( inputParamCheckComplex( inputs1, inputs2, results, VP.ComplexDivide ) );

    
    // Check (5.6+7.5i) / (1.2+6.7i) = 1.23138-0.61558i
    // VP.ComplexDivide uses other method of calculation with std::complex
    double real1 = 5.6, imag1 = 7.5;
    double real2 = 1.2, imag2 = 6.7;
    double realRes, imagRes;
    ComplexDivide( real1, imag1, real2, imag2, realRes, imagRes );
    
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i][0] = real1;
        inputs1[i][1] = imag1;
        inputs2[i][0] = real2;
        inputs2[i][1] = imag2;
        answers[i][0] = realRes;
        answers[i][1] = imagRes;
    }

    // Check full array calculation
    VP.ComplexDivide( inputs1, 1, inputs2, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY2D_CLOSE( answers, results, ARRAY_SIZE_1, 2, ERROR_LIMIT );
    

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
    {
        answers[i][0] = 0.0;
        answers[i][1] = 0.0;
    }

    VP.ComplexDivide( inputs1, 2, inputs2, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY2D_CLOSE( answers, results, ARRAY_SIZE_1, 2, ERROR_LIMIT );
}

TEST( ComplexDivideTestsM2 )
{
    //######################################################################
    //############# Two dimensional multisite array ######################
    std::cout << "\n-------------------\nComplexDivide Tests: two dimensional multisite array" << std::endl;

    FloatM2D inputs1( 1, 2, 1.0 );
    FloatM2D inputs2( 1, 2, 1.0 );        
    FloatM2D results( 1, 2, 0.0 );
    FloatM2D answers( ARRAY_SIZE_1, 2, 0.0 );


    // Input parameter check
    CHECK( inputParamCheckComplex( inputs1, inputs2, results, VP.ComplexDivide ) );


    // Check (5.6+7.5i) / (1.2+6.7i) = 1.23138-0.61558i
    // VP.ComplexDivide uses other method of calculation with std::complex
    double real1 = 5.6, imag1 = 7.5;
    double real2 = 1.2, imag2 = 6.7;
    double realRes, imagRes;
    ComplexDivide( real1, imag1, real2, imag2, realRes, imagRes );

    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        bool real_part = true;
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i][0] = real1;
            inputs1[*si][i][1] = imag1;
            inputs2[*si][i][0] = real2;
            inputs2[*si][i][1] = imag2;
            answers[*si][i][0] = realRes;
            answers[*si][i][1] = imagRes;
        }
    }

    // Check full array calculation
    VP.ComplexDivide( inputs1, 1, inputs2, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY2D_CLOSE( answers, results, ARRAY_SIZE_1, 2, ERROR_LIMIT );

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
        {
            answers[*si][i][0] = 0.0;
            answers[*si][i][1] = 0.0;
        }
    }

    VP.ComplexDivide( inputs1, 2, inputs2, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY2D_CLOSE( answers, results, ARRAY_SIZE_1, 2, ERROR_LIMIT );
}

//##############################################################################
//#############  Mgsq Tests   ##################################################
//##############################################################################

double mgsq_ar[] = {3.0, 4.0, 1.0, 1.0, -2.0, -3.0, -1.0, -1.0};
double mgsq_answer_withIncr1eq2[] = {25.0, 0.0, 13.0, 0.0};
double mgsq_answer_withIncr2eq0[] = {25.0, 2.0, 13.0, 2.0};

// copy form "in" array to FloatS1D "array" and return it.
static FloatS1D initFloatSArray( double *in, int size)
{
	FloatS1D array(size);
	for (int i = 0; i < size; i++)
	{
		array[i] = in[i];
	}
	return array;
}

TEST( MgsqTestsS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nMgsq Tests: one dimensional single site array" << std::endl;
    
    FloatS1D inputs1( 1, 1.0 );
    FloatS1D results( 1, 0.0 );
    FloatS1D answers( ARRAY_SIZE_1, 0.0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.Mgsq ) );

    
    // VP.Mgsq uses other method of calculation with std::complex
    double real1 = 5.3, imag1 = 4.75;
    double realRes, imagRes = 0.0;
    realRes = ComplexMgsq( real1, imag1 );
    
    bool real_part = true;
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        if( real_part )
        {        
            // Real parts
            inputs1[i] = real1;
            answers[i] = realRes;
            
            real_part = false;
        }
        else
        {
            // Imaginary parts
            inputs1[i] = imag1;
            answers[i] = imagRes;
            
            real_part = true;
        }
    }

    // Check full array calculation
    VP.Mgsq( inputs1, 1, results, 1, ARRAY_SIZE_1/2 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
    

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( int i = 2; i < ARRAY_SIZE_1; i+=4 )
    {
        answers[i] = 0.0;
        answers[i+1] = 0.0;
    }

    VP.Mgsq( inputs1, 2, results, 2, ARRAY_SIZE_1/4 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );

    // Check contiguous real numbers in answer incr2 = 0
    results = 0.0;
    answers = 0.0;
    for( int i = 0; i < ARRAY_SIZE_1/4; i++ )
    {
        answers[i] = realRes;
    }

    VP.Mgsq( inputs1, 2, results, 0, ARRAY_SIZE_1/4 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );

    FloatS1D MgsqIn = initFloatSArray(mgsq_ar,8);
    FloatS1D MgSqAnsw(4,0.0);

    //  coverige test - Required Array2 size error when Incr2 = 0 
    VP.Mgsq(MgsqIn,1,MgSqAnsw, 0, 5);

    VP.Mgsq(MgsqIn, 2,MgSqAnsw, 1, 2);
    CHECK_ARRAY_CLOSE( mgsq_answer_withIncr1eq2, MgSqAnsw, 4, ERROR_LIMIT );
    // Check contiguous real numbers with Incr2 = 0
    VP.Mgsq(MgsqIn, 1,MgSqAnsw, 0, 4);
    CHECK_ARRAY_CLOSE( mgsq_answer_withIncr2eq0, MgSqAnsw, 4, ERROR_LIMIT );

}

TEST( MgsqTestsM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nMgsq Tests: one dimensional multisite array" << std::endl;

    FloatM1D inputs1( 1, 1.0 );
    FloatM1D results( 1, 0.0 );
    FloatM1D answers( ARRAY_SIZE_1, 0.0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.Mgsq ) );

     
    // VP.Mgsq uses other method of calculation with std::complex
    double real1 = 5.3, imag1 = 4.75;
    double realRes, imagRes = 0.0;
    realRes = ComplexMgsq( real1, imag1 );

    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        bool real_part = true;
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            if( real_part )
            {
                // Real parts
                inputs1[*si][i] = real1;
                answers[*si][i] = realRes;
                
                real_part = false;
            }
            else
            {
                // Imaginary parts
                inputs1[*si][i] = imag1; 
                answers[*si][i] = imagRes;
                
                real_part = true;
            }
        }
    }

    // Check full array calculation
    VP.Mgsq( inputs1, 1, results, 1, ARRAY_SIZE_1/2 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 2; i < ARRAY_SIZE_1; i+=4 )
        {
            answers[*si][i] = 0.0;
            answers[*si][i+1] = 0.0;
        }
    }

    VP.Mgsq( inputs1, 2, results, 2, ARRAY_SIZE_1/4 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );

    // Check contiguous real numbers in answer incr2 = 0
    results = 0.0;
    answers = 0.0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 0; i < ARRAY_SIZE_1/4; i++ )
        {
            answers[*si][i] = realRes;
        }
    }

    VP.Mgsq( inputs1, 2, results, 0, ARRAY_SIZE_1/4 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );

    FloatM1D MgsqIn = initFloatSArray(mgsq_ar,8);
    FloatM1D MgSqAnsw(4,0.0);

    VP.Mgsq(MgsqIn, 2,MgSqAnsw, 1, 2);
    CHECK_ARRAY_CLOSE( mgsq_answer_withIncr1eq2, MgSqAnsw, 4, ERROR_LIMIT );
    // Check contiguous real numbers with Incr2 = 0
    VP.Mgsq(MgsqIn, 1,MgSqAnsw, 0, 4);
    CHECK_ARRAY_CLOSE( mgsq_answer_withIncr2eq0, MgSqAnsw, 4, ERROR_LIMIT );

}

TEST( MgsqTestsS2 )
{
    //######################################################################
    //############# Two dimensional single site array ######################
    std::cout << "\n-------------------\nMgsq Tests: two dimensional single site array" << std::endl;
    
    FloatS2D inputs1( 1, 2, 1.0 );
    FloatS2D results( 1, 2, 0.0 );
    FloatS2D answers( ARRAY_SIZE_1, 2, 0.0 );
    
    
    // Input parameter check
    CHECK( inputParamCheckComplex( inputs1, results, VP.Mgsq ) );

    
    // VP.Mgsq uses other method of calculation with std::complex
    double real1 = 5.3, imag1 = 4.75;
    double realRes, imagRes = 0.0;
    realRes = ComplexMgsq( real1, imag1 );
    
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i][0] = real1;
        inputs1[i][1] = imag1;
        answers[i][0] = realRes;
        answers[i][1] = imagRes;
    }

    // Check full array calculation
    VP.Mgsq( inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY2D_CLOSE( answers, results, ARRAY_SIZE_1, 2, ERROR_LIMIT );
    

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
    {
        answers[i][0] = 0.0;
        answers[i][1] = 0.0;
    }

    VP.Mgsq( inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY2D_CLOSE( answers, results, ARRAY_SIZE_1, 2, ERROR_LIMIT );
}

TEST( MgsqTestsM2 )
{
    //######################################################################
    //############# Two dimensional multisite array ######################
    std::cout << "\n-------------------\nMgsq Tests: two dimensional multisite array" << std::endl;

    FloatM2D inputs1( 1, 2, 1.0 );
    FloatM2D results( 1, 2, 0.0 );
    FloatM2D answers( ARRAY_SIZE_1, 2, 0.0 );


    // Input parameter check
    CHECK( inputParamCheckComplex( inputs1, results, VP.Mgsq ) );


    // VP.Mgsq uses other method of calculation with std::complex
    double real1 = 5.3, imag1 = 4.75;
    double realRes, imagRes = 0.0;
    realRes = ComplexMgsq( real1, imag1 );

    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        bool real_part = true;
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i][0] = real1;
            inputs1[*si][i][1] = imag1;
            answers[*si][i][0] = realRes;
            answers[*si][i][1] = imagRes;
        }
    }

    // Check full array calculation
    VP.Mgsq( inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY2D_CLOSE( answers, results, ARRAY_SIZE_1, 2, ERROR_LIMIT );

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
        {
            answers[*si][i][0] = 0.0;
            answers[*si][i][1] = 0.0;
        }
    }

    VP.Mgsq( inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY2D_CLOSE( answers, results, ARRAY_SIZE_1, 2, ERROR_LIMIT );
}

//##############################################################################
//#############  PolarToCartesian Tests   ###########################################
//##############################################################################

TEST( PolarToCartesianTestsS1 )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "\n-------------------\nPolarToCartesian Tests: one dimensional single site array" << std::endl;
    
    FloatS1D inputs1( 1, 1.0 );
    FloatS1D results( 1, 0.0 );
    FloatS1D answers( ARRAY_SIZE_1, 0.0 );
    
    
    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.PolarToCartesian ) );

    
    // VP.PolarToCartesian uses other method of calculation with std::complex
    double real1 = 5.0, imag1 = 0.75;
    double realRes, imagRes;
    ComplexPolarToCartesian( real1, imag1, realRes, imagRes );
    
    bool real_part = true;
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        if( real_part )
        {        
            // Real parts
            inputs1[i] = real1;
            answers[i] = realRes;
            
            real_part = false;
        }
        else
        {
            // Imaginary parts
            inputs1[i] = imag1;
            answers[i] = imagRes;
            
            real_part = true;
        }
    }

    // Check full array calculation
    VP.PolarToCartesian( inputs1, 1, results, 1, ARRAY_SIZE_1/2 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
    

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( int i = 2; i < ARRAY_SIZE_1; i+=4 )
    {
        answers[i] = 0.0;
        answers[i+1] = 0.0;
    }

    VP.PolarToCartesian( inputs1, 2, results, 2, ARRAY_SIZE_1/4 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

TEST( PolarToCartesianTestsM1 )
{
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "\n-------------------\nPolarToCartesian Tests: one dimensional multisite array" << std::endl;

    FloatM1D inputs1( 1, 1.0 );
    FloatM1D results( 1, 0.0 );
    FloatM1D answers( ARRAY_SIZE_1, 0.0 );


    // Input parameter check
    CHECK( inputParamCheck( inputs1, results, VP.PolarToCartesian ) );

     
    // VP.PolarToCartesian uses other method of calculation with std::complex
    double real1 = 5.0, imag1 = 0.75;
    double realRes, imagRes;
    ComplexPolarToCartesian( real1, imag1, realRes, imagRes );

    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        bool real_part = true;
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            if( real_part )
            {
                // Real parts
                inputs1[*si][i] = real1;
                answers[*si][i] = realRes;
                
                real_part = false;
            }
            else
            {
                // Imaginary parts
                inputs1[*si][i] = imag1; 
                answers[*si][i] = imagRes;
                
                real_part = true;
            }
        }
    }

    // Check full array calculation
    VP.PolarToCartesian( inputs1, 1, results, 1, ARRAY_SIZE_1/2 );
    
    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 2; i < ARRAY_SIZE_1; i+=4 )
        {
            answers[*si][i] = 0.0;
            answers[*si][i+1] = 0.0;
        }
    }

    VP.PolarToCartesian( inputs1, 2, results, 2, ARRAY_SIZE_1/4 );

    CHECK_ARRAY_CLOSE( answers, results, ARRAY_SIZE_1, ERROR_LIMIT );
}

TEST( PolarToCartesianTestsS2 )
{
    //######################################################################
    //############# Two dimensional single site array ######################
    std::cout << "\n-------------------\nPolarToCartesian Tests: two dimensional single site array" << std::endl;
    
    FloatS2D inputs1( 1, 2, 1.0 );
    FloatS2D results( 1, 2, 0.0 );
    FloatS2D answers( ARRAY_SIZE_1, 2, 0.0 );
    
    
    // Input parameter check
    CHECK( inputParamCheckComplex( inputs1, results, VP.PolarToCartesian ) );

    
    // VP.PolarToCartesian uses other method of calculation with std::complex
    double real1 = 5.0, imag1 = 0.75;
    double realRes, imagRes;
    ComplexPolarToCartesian( real1, imag1, realRes, imagRes );
    
    for( int i = 0; i < ARRAY_SIZE_1; i++ )
    {
        inputs1[i][0] = real1;
        inputs1[i][1] = imag1;
        answers[i][0] = realRes;
        answers[i][1] = imagRes;
    }

    // Check full array calculation
    VP.PolarToCartesian( inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY2D_CLOSE( answers, results, ARRAY_SIZE_1, 2, ERROR_LIMIT );
    

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
    {
        answers[i][0] = 0.0;
        answers[i][1] = 0.0;
    }

    VP.PolarToCartesian( inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY2D_CLOSE( answers, results, ARRAY_SIZE_1, 2, ERROR_LIMIT );
}

TEST( PolarToCartesianTestsM2 )
{
    //######################################################################
    //############# Two dimensional multisite array ######################
    std::cout << "\n-------------------\nPolarToCartesian Tests: two dimensional multisite array" << std::endl;

    FloatM2D inputs1( 1, 2, 1.0 );
    FloatM2D results( 1, 2, 0.0 );
    FloatM2D answers( ARRAY_SIZE_1, 2, 0.0 );


    // Input parameter check
    CHECK( inputParamCheckComplex( inputs1, results, VP.PolarToCartesian ) );


    // VP.PolarToCartesian uses other method of calculation with std::complex
    double real1 = 5.0, imag1 = 0.75;
    double realRes, imagRes;
    ComplexPolarToCartesian( real1, imag1, realRes, imagRes );

    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        bool real_part = true;
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            inputs1[*si][i][0] = real1;
            inputs1[*si][i][1] = imag1;
            answers[*si][i][0] = realRes;
            answers[*si][i][1] = imagRes;
        }
    }

    // Check full array calculation
    VP.PolarToCartesian( inputs1, 1, results, 1, ARRAY_SIZE_1 );
    
    CHECK_ARRAY2D_CLOSE( answers, results, ARRAY_SIZE_1, 2, ERROR_LIMIT );

    // Check partial array calculation with incr 2 
    results = 0.0;
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i = 1; i < ARRAY_SIZE_1; i+=2 )
        {
            answers[*si][i][0] = 0.0;
            answers[*si][i][1] = 0.0;
        }
    }

    VP.PolarToCartesian( inputs1, 2, results, 2, ARRAY_SIZE_1/2 );

    CHECK_ARRAY2D_CLOSE( answers, results, ARRAY_SIZE_1, 2, ERROR_LIMIT );
}

//==============================================================================
//   Support
//==============================================================================
bool SetupSites()
{
    SITE arr1[MAX_SUPPORTED_SITES];
    arr1[0] = SITE_1;
    arr1[3] = SITE_4;
    arr1[2] = SITE_3;
    arr1[1] = SITE_2;
    utl_Sites::SetLoadedSites(arr1, LOADED_SITES_NUM);
    return true;
}

SIMPLE_RUN_ALL_WITH_SETUP(SetupSites);
