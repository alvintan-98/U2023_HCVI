// ****************************** Unison ***************************************
// ComplexBifs.cpp
// Unit test code for complex bif functions
// ****************************** Unison ***************************************
#include <complex>
#include <BaseObjSupport.h>
#include <Unison.h>		// global definitions 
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
    // Use temp vars to handle passing same array as argument and as a result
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
     
    // Use temp vars to handle passing same array as argument and as a result   
    double real = ( real1 * real2 + imag1 * imag2 ) / divisor;
    double imag = ( imag1 * real2 - real1 * imag2 ) / divisor;
    
    realRes = real;
    imagRes = imag;
    
    return true;
}

//##############################################################################
//#############  ComplexMultiply              ##################################
//##############################################################################

TEST( ComplexMultiplyTests )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "-------\nComplexMultiplyTests: one dimensional single site array" << std::endl;
    
    FloatS1D inputs1_1d;
    FloatS1D inputs2_1d;        
    FloatS1D answers_1d( ARRAY_SIZE_1, 0.0 );
    FloatS1D results_1d( ARRAY_SIZE_1, 0.0 );
    
    
    // Input parameter check: empty arrays
    results_1d = MATH.ComplexMultiply( inputs1_1d, inputs2_1d ); 
    CHECK_EQUAL( 0, results_1d.GetSize() );
        
    
    // Input parameter check: array size difference
    inputs1_1d.Resize( ARRAY_SIZE_1, 0.0 );   
    inputs2_1d.Resize( ARRAY_SIZE_1 - 1, 0.0 );
       
    results_1d = MATH.ComplexMultiply( inputs1_1d, inputs2_1d );
    CHECK_EQUAL( 0, results_1d.GetSize() );
    
    
    // Input parameter check: array size even number for real and imaginary pairs
    inputs1_1d.Resize( ARRAY_SIZE_1 - 1, 0.0 );
       
    results_1d = MATH.ComplexMultiply( inputs1_1d, inputs2_1d );
    CHECK_EQUAL( 0, results_1d.GetSize() );
    
    inputs1_1d.Resize( ARRAY_SIZE_1, 0.0 );    
    inputs2_1d.Resize( ARRAY_SIZE_1, 0.0 );
      
    
    // Check (3.5+7.2i) * (2.5+4.8i) = -25.81+34.8i
    // MATH.ComplexMultiply uses other method of calculation with std::complex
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
            inputs1_1d[i] = real1;
            inputs2_1d[i] = real2;
            answers_1d[i] = realRes;
            
            real_part = false;
        }
        else
        {
            // Imaginary parts
            inputs1_1d[i] = imag1;
            inputs2_1d[i] = imag2;
            answers_1d[i] = imagRes;
            
            real_part = true;
        }
    }
            
    results_1d = MATH.ComplexMultiply( inputs1_1d, inputs2_1d );
    
    CHECK_EQUAL( ARRAY_SIZE_1, results_1d.GetSize() );
       
    if( results_1d.GetSize() == ARRAY_SIZE_1 )
        CHECK_ARRAY_CLOSE( answers_1d, results_1d, ARRAY_SIZE_1, ERROR_LIMIT );
    
    
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "-------\nComplexMultiplyTests: one dimensional multisite array" << std::endl;

    FloatM1D inputs1_m1d;
    FloatM1D inputs2_m1d;        
    FloatM1D answers_m1d( ARRAY_SIZE_1, 0.0 );
    FloatM1D results_m1d( ARRAY_SIZE_1, 0.0 );
        
    // Input parameter check: empty arrays
    results_m1d = MATH.ComplexMultiply( inputs1_m1d, inputs2_m1d ); 
    CHECK_EQUAL( 0, results_m1d.GetSize() );
        
    
    // Input parameter check: array size difference
    inputs1_m1d.Resize( ARRAY_SIZE_1, 0.0 );   
    inputs2_m1d.Resize( ARRAY_SIZE_1 - 1, 0.0 );
       
    results_m1d = MATH.ComplexMultiply( inputs1_m1d, inputs2_m1d );
    CHECK_EQUAL( 0, results_m1d.GetSize() );
    
    
    // Input parameter check: array size even number for real and imaginary pairs
    inputs1_m1d.Resize( ARRAY_SIZE_1 - 1, 0.0 );
       
    results_m1d = MATH.ComplexMultiply( inputs1_m1d, inputs2_m1d );
    CHECK_EQUAL( 0, results_m1d.GetSize() );
    
    inputs1_m1d.Resize( ARRAY_SIZE_1, 0.0 );    
    inputs2_m1d.Resize( ARRAY_SIZE_1, 0.0 );

     
    // Check (3.5+7.2i) * (2.5+4.8i) = -25.81+34.8i
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        real_part = true;
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            if( real_part )
            {
                // Real parts
                inputs1_m1d[*si][i] = real1;
                inputs2_m1d[*si][i] = real2;
                answers_m1d[*si][i] = realRes;
                
                real_part = false;
            }
            else
            {
                // Imaginary parts
                inputs1_m1d[*si][i] = imag1; 
                inputs2_m1d[*si][i] = imag2;
                answers_m1d[*si][i] = imagRes;
                
                real_part = true;
            }
        }
    }
           
    results_m1d = MATH.ComplexMultiply( inputs1_m1d, inputs2_m1d );
    
    CHECK_EQUAL( ARRAY_SIZE_1, results_m1d.GetSize() );
       
    if( results_m1d.GetSize() == ARRAY_SIZE_1 )
        CHECK_ARRAY_CLOSE( answers_m1d, results_m1d, ARRAY_SIZE_1, ERROR_LIMIT );
    
}

//##############################################################################
//#############  ComplexDivide              ####################################
//##############################################################################

TEST( ComplexDivideTests )
{
    //######################################################################
    //############# One dimensional single site array ######################
    std::cout << "-------\nComplexDivideTests: one dimensional single site array" << std::endl;

    FloatS1D inputs1_1d;
    FloatS1D inputs2_1d;        
    FloatS1D answers_1d( ARRAY_SIZE_1, 0.0 );
    FloatS1D results_1d( ARRAY_SIZE_1, 0.0 );

    // Input parameter check: empty arrays
    results_1d = MATH.ComplexDivide( inputs1_1d, inputs2_1d ); 
    CHECK_EQUAL( 0, results_1d.GetSize() );

            
    // Input parameter check: array size difference
    inputs1_1d.Resize( ARRAY_SIZE_1, 0.0 );   
    inputs2_1d.Resize( ARRAY_SIZE_1 - 1, 0.0 );
       
    results_1d = MATH.ComplexDivide( inputs1_1d, inputs2_1d );
    CHECK_EQUAL( 0, results_1d.GetSize() );
    
    
    // Input parameter check: array size even number for real and imaginary pairs
    inputs1_1d.Resize( ARRAY_SIZE_1 - 1, 0.0 );
       
    results_1d = MATH.ComplexDivide( inputs1_1d, inputs2_1d );
    CHECK_EQUAL( 0, results_1d.GetSize() );
    
    inputs1_1d.Resize( ARRAY_SIZE_1, 0.0 );    
    inputs2_1d.Resize( ARRAY_SIZE_1, 0.0 );

     
    // Check (5.6+7.5i) / (1.2+6.7i) = 1.23138-0.61558i
    // MATH.ComplexDivide uses other method of calculation with std::complex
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
            inputs1_1d[i] = real1;
            inputs2_1d[i] = real2;
            answers_1d[i] = realRes;
            
            real_part = false;
        }
        else
        {        
            // Imaginary parts
            inputs1_1d[i] = imag1; 
            inputs2_1d[i] = imag2;
            answers_1d[i] = imagRes;
            
            real_part = true;
        }
    }
            
    results_1d = MATH.ComplexDivide( inputs1_1d, inputs2_1d );
    
    CHECK_EQUAL( ARRAY_SIZE_1, results_1d.GetSize() );
       
    if( results_1d.GetSize() == ARRAY_SIZE_1 )
        CHECK_ARRAY_CLOSE( answers_1d, results_1d, ARRAY_SIZE_1, ERROR_LIMIT );
    

    // Divide by zero check
    // Make [2] element divisor zero
    inputs2_1d[4] = 0.0; 
    inputs2_1d[5] = 0.0;
    results_1d = MATH.ComplexDivide( inputs1_1d, inputs2_1d );
    CHECK_EQUAL( 0, results_1d.GetSize() );
            
    //######################################################################
    //############# One dimensional multisite array ######################
    std::cout << "-------\nComplexDivideTests: one dimensional multisite array" << std::endl;

    FloatM1D inputs1_m1d;
    FloatM1D inputs2_m1d;        
    FloatM1D answers_m1d( ARRAY_SIZE_1, 0.0 );
    FloatM1D results_m1d( ARRAY_SIZE_1, 0.0 );

    // Input parameter check: empty arrays
    results_m1d = MATH.ComplexDivide( inputs1_m1d, inputs2_m1d ); 
    CHECK_EQUAL( 0, results_m1d.GetSize() );

            
    // Input parameter check: array size difference
    inputs1_m1d.Resize( ARRAY_SIZE_1, 0.0 );   
    inputs2_m1d.Resize( ARRAY_SIZE_1 - 1, 0.0 );
       
    results_m1d = MATH.ComplexDivide( inputs1_m1d, inputs2_m1d );
    CHECK_EQUAL( 0, results_m1d.GetSize() );
    
    
    // Input parameter check: array size even number for real and imaginary pairs
    inputs1_m1d.Resize( ARRAY_SIZE_1 - 1, 0.0 );
       
    results_m1d = MATH.ComplexDivide( inputs1_m1d, inputs2_m1d );
    CHECK_EQUAL( 0, results_m1d.GetSize() );
    
    inputs1_m1d.Resize( ARRAY_SIZE_1, 0.0 );    
    inputs2_m1d.Resize( ARRAY_SIZE_1, 0.0 );

      
    // Check (5.6+7.5i) / (1.2+6.7i) = 1.23138-0.61558i
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        real_part = true;
        for( int i = 0; i < ARRAY_SIZE_1; i++ )
        {
            if( real_part )
            {
                // Real parts
                inputs1_m1d[*si][i] = real1; 
                inputs2_m1d[*si][i] = real2;
                answers_m1d[*si][i] = realRes;
                
                real_part = false;
            }
            else
            {
                // Imaginary parts
                inputs1_m1d[*si][i] = imag1; 
                inputs2_m1d[*si][i] = imag2;
                answers_m1d[*si][i] = imagRes;
                
                real_part = true;
            }
        }
    }
           
    results_m1d = MATH.ComplexDivide( inputs1_m1d, inputs2_m1d );
    
    CHECK_EQUAL( ARRAY_SIZE_1, results_m1d.GetSize() );
       
    if( results_m1d.GetSize() == ARRAY_SIZE_1 )
        CHECK_ARRAY_CLOSE( answers_m1d, results_m1d, ARRAY_SIZE_1, ERROR_LIMIT );

        
    // Divide by zero check
    // Make [4] element divisor zero for site 2
    SiteIter si=ActiveSites.Begin();
    ++si;
    inputs2_m1d[*si][8] = 0.0;
    inputs2_m1d[*si][9] = 0.0;
    results_m1d = MATH.ComplexDivide( inputs1_m1d, inputs2_m1d );        
    CHECK_EQUAL( 0, results_m1d.GetSize() );    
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
