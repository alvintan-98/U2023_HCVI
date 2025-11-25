// ****************************** Unison ***************************************
// ScalarFcts.cpp
// Source for scalar math functions
// ****************************** Unison ***************************************

#include <MtStack.h>
#include "vector"
#include "UnisonErrors.h"
#include <UTL_TracerExtensions.h>
#include <Profiler/ProfilerTimer.hxx>
#include <math.h>
#include "cosmlib/thread_support/Mutex.h"

#define NATLOG_10       2.302585092994049

using namespace UTL;
using namespace LTXC;
using namespace Cosmos;

const double defaultReturn = 0.0;

static unsigned int stSeed;
static LTXC::Cosmos::Mutex seedMutex;

//######################################################################
//###########    Power - pow()   #######################################
//######################################################################
template <class T>
static bool checkInputArraySize( const T& X, const T& Y, unsigned int dim )
{
    bool diffDim1 = (X.GetSize(1) != Y.GetSize(1));
    bool diffDim2 = false;
    bool diffDim3 = false;

    if( dim > 1 )
        diffDim2 = (X.GetSize(2) != Y.GetSize(2));
    if( dim > 2 )        
        diffDim3 = (X.GetSize(3) != Y.GetSize(3));
        
    if( diffDim1 || diffDim2 || diffDim3 )
    {
        UTL_ErrorValueList  value_list;
        if( diffDim1 )
        {
            value_list.push_back (UTL_ErrorValueInfo("Y size[1]", FloatS(Y.GetSize(1))));
            value_list.push_back (UTL_ErrorValueInfo("X size[1]", FloatS(X.GetSize(1))));
        }
        if( diffDim2 )
        {        
            value_list.push_back (UTL_ErrorValueInfo("Y size[2]", FloatS(Y.GetSize(2))));
            value_list.push_back (UTL_ErrorValueInfo("X size[2]", FloatS(X.GetSize(2))));
        }
        if( diffDim3 )
        {        
            value_list.push_back (UTL_ErrorValueInfo("Y size[3]", FloatS(Y.GetSize(3))));
            value_list.push_back (UTL_ErrorValueInfo("X size[3]", FloatS(X.GetSize(3))));
        }
        UTL_ReportError( UTL_ERR_INVALID_PARAMETER, 
            "UTL_MATH::Pow function - "
            "Input array sizes unequal", 
            UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__ );                         
        return false;
    }
    
    return true;
}


static void Pow( const double* x_from, const double* y_from, double* result_from, int count, const SITE& site )
{
    if( !x_from || !y_from || !result_from || count<1 )
        return;
    
    double tmp_y;
    for( int i=0; i<count; i++ )
    {
        if(( *x_from < 0.0) && (modf(*y_from, &tmp_y) != 0.0))
        {
            UTL_ErrorValueList  value_list;
            value_list.push_back (UTL_ErrorValueInfo("X Value", FloatS(*x_from++)));
            value_list.push_back (UTL_ErrorValueInfo("Y Value", FloatS(*y_from++)));
            UTL_ReportError( UTL_ERR_PARAMETER_OUT_OF_RANGE, 
                "UTL_MATH::Pow function - "
                "X is negative and Y is fractional", 
                UTL_VOID, site, value_list, __FILE__, __LINE__ );    
                
            *result_from++ = defaultReturn;
        }
        else
            *result_from++ = pow(*x_from++, *y_from++);
    }
}

template <class T>
static void runPowSingleArray( const T& X, const T& Y, T& result, unsigned int dim )
{
    // Make sure the two input arrays are the same size
    if ( !checkInputArraySize( X, Y, dim ) )
    {
        result = defaultReturn;
        return;
    }

    // Obtain pointers to the raw data:
    const double *x_from, *x_to;
    const double *y_from, *y_to;
    double *result_from, *result_to;

    UTL_SV_Helpers::GetPointers( X ,  x_from, x_to );
    UTL_SV_Helpers::GetPointers( Y ,  y_from, y_to );
    UTL_SV_Helpers::GetPointers( result ,  result_from, result_to );

    // Run
    ::Pow( x_from, y_from, result_from, x_to-x_from, NO_SITES );
}

static void Pow_ss (UTL_MT_StackS& stack)
{
    // Pop pointers to the arguments from the stack:
    const double *x_from, *x_to;
    const double *y_from, *y_to;
    double *result_from, *result_to;

    stack.PopConstFloat( x_from, x_to ); 
    stack.PopConstFloat( y_from, y_to ); 
    stack.PopFloat( result_from, result_to ); 

    ::Pow( x_from, y_from, result_from, x_to-x_from, stack.GetSite() );
}

template <class T>
static void runPowMultiArray( const T& X, const T& Y, T& result, unsigned int dim )
{
    // Make sure the two input arrays are the same size
    if ( !checkInputArraySize( X, Y, dim ) )
    {
        result = defaultReturn;
        return;
    }

    UTL_MT_Stack stack;
    stack.Push( X );
    stack.Push( Y );
    stack.Push( result );
    UTL_MT_Execute( Pow_ss, stack );
}

//######################################################################
//###########    Common functions (except of Pow)  #####################
//######################################################################

static void runMultisite( const FloatM& Value, FloatM& result, void (*function)(const double*, double*, int, const SITE&) )
{
    double Value_s, result_s;
    
    for( SiteIter si1=ActiveSites.Begin(); !si1.End(); ++si1 )
    {
        Value_s = Value[*si1]; 
        
        (function)( &Value_s, &result_s, 1, *si1 );
        
        result[*si1] = result_s;
    }
}

static void runMultisite( const FloatM& Value, FloatM& result, unsigned int& seed, void (*function)(const double*, double*, int, const SITE&, unsigned int&) )
{
    double Value_s, result_s;
    
    for( SiteIter si1=ActiveSites.Begin(); !si1.End(); ++si1 )
    {
        Value_s = Value[*si1]; 
        
        (function)( &Value_s, &result_s, 1, *si1, seed );
        
        result[*si1] = result_s;
    }
}

static void runMultisiteInt( const IntM& Value, IntM& result, void (*function)(const int*, int*, int, const SITE&) )
{
    int Value_s, result_s;
    
    for( SiteIter si1=ActiveSites.Begin(); !si1.End(); ++si1 )
    {
        Value_s = Value[*si1]; 
        
        (function)( &Value_s, &result_s, 1, *si1 );
        
        result[*si1] = result_s;
    }
}

template <class T>
static void runSingleArray( const T& Value, T& result, void (*function)(const double*, double*, int, const SITE&) )
{
    // Obtain pointers to the raw data:
    const double *value_from, *value_to;
    double *result_from, *result_to;

    UTL_SV_Helpers::GetPointers( Value ,  value_from, value_to );
    UTL_SV_Helpers::GetPointers( result ,  result_from, result_to );

    // Run
    (function)( value_from, result_from, value_to-value_from, NO_SITES );
}

template <class T>
static void runSingleArray( const T& Value, T& result, unsigned int& seed, void (*function)(const double*, double*, int, const SITE&, unsigned int&) )
{
    // Obtain pointers to the raw data:
    const double *value_from, *value_to;
    double *result_from, *result_to;

    UTL_SV_Helpers::GetPointers( Value ,  value_from, value_to );
    UTL_SV_Helpers::GetPointers( result ,  result_from, result_to );

    // Run
    (function)( value_from, result_from, value_to-value_from, NO_SITES, seed );
}

template <class T>
static void runSingleArrayInt( const T& Value, T& result, void (*function)(const int*, int*, int, const SITE&) )
{
    // Obtain pointers to the raw data:
    const int *value_from, *value_to;
    int *result_from, *result_to;

    UTL_SV_Helpers::GetPointers( Value ,  value_from, value_to );
    UTL_SV_Helpers::GetPointers( result ,  result_from, result_to );

    // Run
    (function)( value_from, result_from, value_to-value_from, NO_SITES );
}

template <class T>
static void runMultiArray( const T& Value, T& result, void (*function)(UTL_MT_StackS &) )
{
    UTL_MT_Stack stack;
    stack.Push( Value );
    stack.Push( result );
    UTL_MT_Execute( (function), stack );
}

static void Run_ss( UTL_MT_StackS& stack, void (*function)(const double*, double*, int, const SITE&) )
{
    // Pop pointers to the arguments from the stack:
    const double *value_from, *value_to;
    double *result_from, *result_to;

    stack.PopConstFloat( value_from, value_to ); 
    stack.PopFloat( result_from, result_to ); 

    (function)( value_from, result_from, value_to-value_from, stack.GetSite() );
}

static void Run_ss( UTL_MT_StackS& stack, unsigned int& seed, void (*function)(const double*, double*, int, const SITE&, unsigned int&) )
{
    // Pop pointers to the arguments from the stack:
    const double *value_from, *value_to;
    double *result_from, *result_to;

    stack.PopConstFloat( value_from, value_to ); 
    stack.PopFloat( result_from, result_to ); 

    (function)( value_from, result_from, value_to-value_from, stack.GetSite(), seed );
}

static void Run_ssInt( UTL_MT_StackS& stack, void (*function)(const int*, int*, int, const SITE&) )
{
    // Pop pointers to the arguments from the stack:
    const int *value_from, *value_to;
    int *result_from, *result_to;

    stack.PopConstInt( value_from, value_to ); 
    stack.PopInt( result_from, result_to ); 

    (function)( value_from, result_from, value_to-value_from, stack.GetSite() );
}

//######################################################################
//###########    Exp - exp()  ##########################################
//######################################################################

static void Exp( const double* value_from, double* result_from, int count, const SITE& site )
{
    if( !value_from || !result_from || count<1 )
        return;
    
    for( int i=0; i<count; i++ )
    {
        *result_from++ = exp( *value_from++ );
    }
}

static void Exp_ss( UTL_MT_StackS& stack )
{
    Run_ss( stack, ::Exp );
}


//######################################################################
//###########    Ln - log() ############################################
//######################################################################

static void Ln( const double* value_from, double* result_from, int count, const SITE& site )
{
    if( !value_from || !result_from || count<1 )
        return;
    
    for( int i=0; i<count; i++ )
    {
        if( *value_from <= 0.0 )
        {
            UTL_ErrorValueList  value_list;
            value_list.push_back (UTL_ErrorValueInfo("Value", FloatS(*value_from++)));
            value_list.push_back (UTL_ErrorValueInfo("Min constraint", FloatS(0.0)));
            UTL_ReportError( UTL_ERR_PARAMETER_OUT_OF_RANGE, 
                "UTL_MATH::Ln function - "
                "Value out of range", 
                UTL_VOID, site, value_list, __FILE__, __LINE__ );    
                
            *result_from++ = defaultReturn;
        }
        else
            *result_from++ = log( *value_from++ );
    }
}

static void Ln_ss( UTL_MT_StackS& stack )
{
    Run_ss( stack, ::Ln );
}

//######################################################################
//###########    Log - (log(Value) / NATLOG_10) or log10() #############
//######################################################################

static void Log( const double* value_from, double* result_from, int count, const SITE& site )
{
    if( !value_from || !result_from || count<1 )
        return;
    
    for( int i=0; i<count; i++ )
    {
        if( *value_from <= 0.0 )
        {
            UTL_ErrorValueList  value_list;
            value_list.push_back (UTL_ErrorValueInfo("Value", FloatS(*value_from++)));
            value_list.push_back (UTL_ErrorValueInfo("Min constraint", FloatS(0.0)));
            UTL_ReportError( UTL_ERR_PARAMETER_OUT_OF_RANGE, 
                "UTL_MATH::Log function - "
                "Value out of range", 
                UTL_VOID, site, value_list, __FILE__, __LINE__ );    
                
            *result_from++ = defaultReturn;
        }
        else
            *result_from++ = log10( *value_from++ );
    }
}

static void Log_ss( UTL_MT_StackS& stack )
{
    Run_ss( stack, ::Log );
}


//######################################################################
//###########    Sqrt - sqrt() #########################################
//######################################################################

static void Sqrt( const double* value_from, double* result_from, int count, const SITE& site )
{
    if( !value_from || !result_from || count<1 )
        return;
    
    for( int i=0; i<count; i++ )
    {
        if( *value_from < 0.0 )
        {
            UTL_ErrorValueList  value_list;
            value_list.push_back (UTL_ErrorValueInfo("Value", FloatS(*value_from++)));
            value_list.push_back (UTL_ErrorValueInfo("Min constraint", FloatS(0.0)));
            UTL_ReportError( UTL_ERR_PARAMETER_OUT_OF_RANGE, 
                "UTL_MATH::Sqrt function - "
                "Value out of range", 
                UTL_VOID, site, value_list, __FILE__, __LINE__ );    
                
            *result_from++ = defaultReturn;
        }
        else
            *result_from++ = sqrt( *value_from++ );
    }
}

static void Sqrt_ss( UTL_MT_StackS& stack )
{
    Run_ss( stack, ::Sqrt );
}

//######################################################################
//###########    Abs double - fabs() ###################################
//######################################################################

static void Abs( const double* value_from, double* result_from, int count, const SITE& site )
{
    if( !value_from || !result_from || count<1 )
        return;
    
    for( int i=0; i<count; i++ )
    {
        *result_from++ = fabs( *value_from++ );
    }
}

static void Abs_ss( UTL_MT_StackS& stack )
{
    Run_ss( stack, ::Abs );
}

//######################################################################
//###########    Abs int - abs() #######################################
//######################################################################

static void AbsInt( const int* value_from, int* result_from, int count, const SITE& site )
{
    if( !value_from || !result_from || count<1 )
        return;
    
    for( int i=0; i<count; i++ )
    {
        *result_from++ = abs( *value_from++ );
    }
}

static void Abs_ssInt( UTL_MT_StackS& stack )
{
    Run_ssInt( stack, ::AbsInt );
}

//######################################################################
//#####   Sign double - (Value < 0 ? -1 : (Value > 0 ? 1 : 0)) #########
//######################################################################

static void Sign( const double* value_from, double* result_from, int count, const SITE& site )
{
    if( !value_from || !result_from || count<1 )
        return;
    
    for( int i=0; i<count; i++ )
    {
        *result_from++ = (*value_from < 0.0 ? -1.0 : (*value_from > 0.0 ? 1.0 : 0.0));
        value_from++;
    }
}

static void Sign_ss( UTL_MT_StackS& stack )
{
    Run_ss( stack, ::Sign );
}

//######################################################################
//#####   Sign int - (Value < 0 ? -1 : (Value > 0 ? 1 : 0)) ############
//######################################################################

static void SignInt( const int* value_from, int* result_from, int count, const SITE& site )
{
    if( !value_from || !result_from || count<1 )
        return;
    
    for( int i=0; i<count; i++ )
    {
        *result_from++ = (*value_from < 0 ? -1 : (*value_from > 0 ? 1 : 0));
        value_from++;
    }
}

static void Sign_ssInt( UTL_MT_StackS& stack )
{
    Run_ssInt( stack, ::SignInt );
}


//######################################################################
//###########    Round - nearbyint() ###################################
//######################################################################

static void Round( const double* value_from, double* result_from, int count, const SITE& site )
{
    if( !value_from || !result_from || count<1 )
        return;
    
    for( int i=0; i<count; i++ )
    {
        *result_from++ = nearbyint( *value_from++ );
    }
}

static void Round_ss( UTL_MT_StackS& stack )
{
    Run_ss( stack, ::Round );
}


//######################################################################
//###########    LegacyRound - round() #################################
//######################################################################

static void LegacyRound( const double* value_from, double* result_from, int count, const SITE& site )
{
    if( !value_from || !result_from || count<1 )
        return;
    
    for( int i=0; i<count; i++ )
    {
        *result_from++ = round( *value_from++ );
    }
}

static void LegacyRound_ss( UTL_MT_StackS& stack )
{
    Run_ss( stack, ::LegacyRound );
}


//######################################################################
//###########    Truncate - modf() #####################################
//######################################################################

static void Truncate( const double* value_from, double* result_from, int count, const SITE& site )
{
    if( !value_from || !result_from || count<1 )
        return;
    
    for( int i=0; i<count; i++ )
    {
        double res;
        modf( *value_from++, &res );
        *result_from++ = res;
    }
}

static void Truncate_ss( UTL_MT_StackS& stack )
{
    Run_ss( stack, ::Truncate );
}

//######################################################################
//###########    Rnd - Rnd() #####################################
//######################################################################

static void Rnd( const double* value_from, double* result_from, int count, const SITE& site, unsigned int& seed )
    {
    if( !value_from || !result_from || count<1 )
        return;
    
    for( int i=0; i<count; i++ )
        {
        *result_from++ = ((double)(rand_r(&seed))/(double)RAND_MAX);
        }
    }

static void Rnd_ss( UTL_MT_StackS& stack )
    {
    Mutex::Lock lock(seedMutex);
    Run_ss( stack, stSeed, ::Rnd );
    }

//######################################################################
//###########    UTL_MATH::Pow()   #####################################
//######################################################################

FloatS UTL_MATH::Pow( const FloatS& X, const FloatS& Y )     // Scalar
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    double x = X.GetScalarValue();
    double y = Y.GetScalarValue();
    double result;

    ::Pow( &x, &y, &result, 1, NO_SITES );
    
    return result;
}

FloatS1D UTL_MATH::Pow( const FloatS1D& X, const FloatS1D& Y )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      

    FloatS1D result( X.GetSize() );
    
    runPowSingleArray( X, Y, result, 1 );
    
    return result;
}


FloatS2D UTL_MATH::Pow( const FloatS2D& X, const FloatS2D& Y )  // 2 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS2D result( X.GetSize(2), X.GetSize(1) );
    
    runPowSingleArray( X, Y, result, 2 );
        
    return result;
}


#ifdef ENABLE_3D
FloatS3D UTL_MATH::Pow( const FloatS3D& X, const FloatS3D& Y )  // 3 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS3D result( X.GetSize(3), X.GetSize(2), X.GetSize(1) );
    
    runPowSingleArray( X, Y, result, 3 );
        
    return result;
}
#endif

// ==================== Multisite

FloatM UTL_MATH::Pow( const FloatM& X, const FloatM& Y )    // Multisite Scalar
{
    UTL_TRACE_BIFS_MSITE();      

    FloatM result;  
    double X_s, Y_s, result_s;
    
    for( SiteIter si1=ActiveSites.Begin(); !si1.End(); ++si1 )
    {
        X_s = X[*si1]; 
        Y_s = Y[*si1];  
        
        ::Pow( &X_s, &Y_s, &result_s, 1, *si1 );
        
        result[*si1] = result_s;
    }
    
    return result;
}
    
                          

FloatM1D UTL_MATH::Pow( const FloatM1D& X, const FloatM1D& Y )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM1D result( X.GetSize() );

    runPowMultiArray( X, Y, result, 1 );
    
    return result;
}


FloatM2D UTL_MATH::Pow( const FloatM2D& X, const FloatM2D& Y )  // 2 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM2D result( X.GetSize(2), X.GetSize(1) );
    
    runPowMultiArray( X, Y, result, 2 );
    
    return result;
}


#ifdef ENABLE_3D
FloatM3D UTL_MATH::Pow( const FloatM3D& X, const FloatM3D& Y )  // 3 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM3D result( X.GetSize(3), X.GetSize(2), X.GetSize(1) );
    
    runPowMultiArray( X, Y, result, 3 );
    
    return result;
}
#endif

//######################################################################
//###########    UTL_MATH::Exp()  ######################################
//######################################################################

FloatS UTL_MATH::Exp( const FloatS& Value )     // Scalar
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    double value = Value.GetScalarValue();
    double result;

    ::Exp( &value, &result, 1, NO_SITES );
    
    return result;
}


FloatS1D UTL_MATH::Exp( const FloatS1D& Value )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS1D result( Value.GetSize() );
    
    runSingleArray( Value, result, ::Exp );
    
    return result;
}


FloatS2D UTL_MATH::Exp( const FloatS2D& Value )  // 2 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS2D result( Value.GetSize(2), Value.GetSize(1) );

    runSingleArray( Value, result, ::Exp );
    
    return result;
}

#ifdef ENABLE_3D
FloatS3D UTL_MATH::Exp( const FloatS3D& Value )  // 3 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS3D result( Value.GetSize(3), Value.GetSize(2), Value.GetSize(1) );
    
    runSingleArray( Value, result, ::Exp );
    
    return result;
}
#endif
    

// ==================== Multisite

FloatM UTL_MATH::Exp( const FloatM& Value )    // Multisite Scalar
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM result;  
    
    runMultisite( Value, result, ::Exp );
    
    return result;
}


FloatM1D UTL_MATH::Exp( const FloatM1D& Value )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM1D result( Value.GetSize() );

    runMultiArray( Value, result, Exp_ss );
    
    return result;
}


FloatM2D UTL_MATH::Exp( const FloatM2D& Value )  // 2 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM2D result( Value.GetSize(2), Value.GetSize(1) );
    
    runMultiArray( Value, result, Exp_ss );
        
    return result;
}

#ifdef ENABLE_3D
FloatM3D UTL_MATH::Exp( const FloatM3D& Value )  // 3 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM3D result( Value.GetSize(3), Value.GetSize(2), Value.GetSize(1) );
    
    runMultiArray( Value, result, Exp_ss );
        
    return result;
}
#endif

double UTL_MATH::Exp( double Value )
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    double value = Value;
    double result;

    ::Exp( &value, &result, 1, NO_SITES );

    return result;
}

//######################################################################
//###########    UTL_MATH::Ln() ########################################
//######################################################################

FloatS UTL_MATH::Ln( const FloatS& Value )     // Scalar
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    double value = Value.GetScalarValue();
    double result;

    ::Ln( &value, &result, 1, NO_SITES );
    
    return result;
}


FloatS1D UTL_MATH::Ln( const FloatS1D& Value )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS1D result( Value.GetSize() );
    
    runSingleArray( Value, result, ::Ln );
    
    return result;
}


FloatS2D UTL_MATH::Ln( const FloatS2D& Value )  // 2 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS2D result( Value.GetSize(2), Value.GetSize(1) );

    runSingleArray( Value, result, ::Ln );
    
    return result;
}

#ifdef ENABLE_3D
FloatS3D UTL_MATH::Ln( const FloatS3D& Value )  // 3 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS3D result( Value.GetSize(3), Value.GetSize(2), Value.GetSize(1) );
    
    runSingleArray( Value, result, ::Ln );
    
    return result;
}
#endif
    

// ==================== Multisite

FloatM UTL_MATH::Ln( const FloatM& Value )    // Multisite Scalar
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM result;  
    
    runMultisite( Value, result, ::Ln );
        
    return result;
}


FloatM1D UTL_MATH::Ln( const FloatM1D& Value )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM1D result( Value.GetSize() );

    runMultiArray( Value, result, Ln_ss );
    
    return result;
}


FloatM2D UTL_MATH::Ln( const FloatM2D& Value )  // 2 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM2D result( Value.GetSize(2), Value.GetSize(1) );
    
    runMultiArray( Value, result, Ln_ss );
        
    return result;
}

#ifdef ENABLE_3D
FloatM3D UTL_MATH::Ln( const FloatM3D& Value )  // 3 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM3D result( Value.GetSize(3), Value.GetSize(2), Value.GetSize(1) );
    
    runMultiArray( Value, result, Ln_ss );
        
    return result;
}
#endif

double UTL_MATH::Ln( double Value )
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    double value = Value;
    double result;

    ::Ln( &value, &result, 1, NO_SITES );

    return result;
}

//######################################################################
//###########    UTL_MATH::Log() #######################################
//######################################################################

FloatS UTL_MATH::Log( const FloatS& Value )     // Scalar
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    double value = Value.GetScalarValue();
    double result;

    ::Log( &value, &result, 1, NO_SITES );
    
    return result;
}


FloatS1D UTL_MATH::Log( const FloatS1D& Value )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS1D result( Value.GetSize() );
    
    runSingleArray( Value, result, ::Log );
    
    return result;
}


FloatS2D UTL_MATH::Log( const FloatS2D& Value )  // 2 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS2D result( Value.GetSize(2), Value.GetSize(1) );

    runSingleArray( Value, result, ::Log );
    
    return result;
}

#ifdef ENABLE_3D
FloatS3D UTL_MATH::Log( const FloatS3D& Value )  // 3 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS3D result( Value.GetSize(3), Value.GetSize(2), Value.GetSize(1) );
    
    runSingleArray( Value, result, ::Log );
    
    return result;
}
#endif
    

// ==================== Multisite

FloatM UTL_MATH::Log( const FloatM& Value )    // Multisite Scalar
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM result;  
    
    runMultisite( Value, result, ::Log );
        
    return result;
}


FloatM1D UTL_MATH::Log( const FloatM1D& Value )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM1D result( Value.GetSize() );

    runMultiArray( Value, result, Log_ss );
    
    return result;
}


FloatM2D UTL_MATH::Log( const FloatM2D& Value )  // 2 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM2D result( Value.GetSize(2), Value.GetSize(1) );
    
    runMultiArray( Value, result, Log_ss );
        
    return result;
}

#ifdef ENABLE_3D
FloatM3D UTL_MATH::Log( const FloatM3D& Value )  // 3 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM3D result( Value.GetSize(3), Value.GetSize(2), Value.GetSize(1) );
    
    runMultiArray( Value, result, Log_ss );
        
    return result;
}
#endif

double UTL_MATH::Log( double Value )
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    double value = Value;
    double result;

    ::Log( &value, &result, 1, NO_SITES );

    return result;
}

//######################################################################
//###########    UTL_MATH::Sqrt() ######################################
//######################################################################

FloatS UTL_MATH::Sqrt( const FloatS& Value )     // Scalar
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    double value = Value.GetScalarValue();
    double result;

    ::Sqrt( &value, &result, 1, NO_SITES );
    
    return result;
}


FloatS1D UTL_MATH::Sqrt( const FloatS1D& Value )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS1D result( Value.GetSize() );
    
    runSingleArray( Value, result, ::Sqrt );
    
    return result;
}


FloatS2D UTL_MATH::Sqrt( const FloatS2D& Value )  // 2 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS2D result( Value.GetSize(2), Value.GetSize(1) );

    runSingleArray( Value, result, ::Sqrt );
    
    return result;
}

#ifdef ENABLE_3D
FloatS3D UTL_MATH::Sqrt( const FloatS3D& Value )  // 3 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS3D result( Value.GetSize(3), Value.GetSize(2), Value.GetSize(1) );
    
    runSingleArray( Value, result, ::Sqrt );
    
    return result;
}
#endif
    

// ==================== Multisite

FloatM UTL_MATH::Sqrt( const FloatM& Value )    // Multisite Scalar
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM result;  
    
    runMultisite( Value, result, ::Sqrt );
        
    return result;
}


FloatM1D UTL_MATH::Sqrt( const FloatM1D& Value )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM1D result( Value.GetSize() );

    runMultiArray( Value, result, Sqrt_ss );
    
    return result;
}


FloatM2D UTL_MATH::Sqrt( const FloatM2D& Value )  // 2 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM2D result( Value.GetSize(2), Value.GetSize(1) );
    
    runMultiArray( Value, result, Sqrt_ss );
        
    return result;
}

#ifdef ENABLE_3D
FloatM3D UTL_MATH::Sqrt( const FloatM3D& Value )  // 3 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM3D result( Value.GetSize(3), Value.GetSize(2), Value.GetSize(1) );
    
    runMultiArray( Value, result, Sqrt_ss );
        
    return result;
}
#endif

double UTL_MATH::Sqrt( double Value )
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    double value = Value;
    double result;

    ::Sqrt( &value, &result, 1, NO_SITES );

    return result;
}

//######################################################################
//###########    UTL_MATH::Abs() for Float #############################
//######################################################################

FloatS UTL_MATH::Abs( const FloatS& Value )     // Scalar
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    double value = Value.GetScalarValue();
    double result;

    ::Abs( &value, &result, 1, NO_SITES );
    
    return result;
}


FloatS1D UTL_MATH::Abs( const FloatS1D& Value )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS1D result( Value.GetSize() );
    
    runSingleArray( Value, result, ::Abs );
    
    return result;
}


FloatS2D UTL_MATH::Abs( const FloatS2D& Value )  // 2 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS2D result( Value.GetSize(2), Value.GetSize(1) );

    runSingleArray( Value, result, ::Abs );
    
    return result;
}

#ifdef ENABLE_3D
FloatS3D UTL_MATH::Abs( const FloatS3D& Value )  // 3 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS3D result( Value.GetSize(3), Value.GetSize(2), Value.GetSize(1) );
    
    runSingleArray( Value, result, ::Abs );
    
    return result;
}
#endif
    

// ==================== Multisite

FloatM UTL_MATH::Abs( const FloatM& Value )    // Multisite Scalar
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM result;  
    
    runMultisite( Value, result, ::Abs );
        
    return result;
}


FloatM1D UTL_MATH::Abs( const FloatM1D& Value )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM1D result( Value.GetSize() );

    runMultiArray( Value, result, Abs_ss );
    
    return result;
}


FloatM2D UTL_MATH::Abs( const FloatM2D& Value )  // 2 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM2D result( Value.GetSize(2), Value.GetSize(1) );
    
    runMultiArray( Value, result, Abs_ss );
        
    return result;
}

#ifdef ENABLE_3D
FloatM3D UTL_MATH::Abs( const FloatM3D& Value )  // 3 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM3D result( Value.GetSize(3), Value.GetSize(2), Value.GetSize(1) );
    
    runMultiArray( Value, result, Abs_ss );
        
    return result;
}
#endif

//######################################################################
//###########    UTL_MATH::Abs() for Int ###############################
//######################################################################

IntS UTL_MATH::Abs( const IntS& Value )     // Scalar
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    int value = Value.GetScalarValue();
    int result;

    ::AbsInt( &value, &result, 1, NO_SITES );
    
    return result;
}


IntS1D UTL_MATH::Abs( const IntS1D& Value )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    IntS1D result( Value.GetSize() );
    
    runSingleArrayInt( Value, result, ::AbsInt );
    
    return result;
}


IntS2D UTL_MATH::Abs( const IntS2D& Value )  // 2 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    IntS2D result( Value.GetSize(2), Value.GetSize(1) );

    runSingleArrayInt( Value, result, ::AbsInt );
    
    return result;
}

#ifdef ENABLE_3D
IntS3D UTL_MATH::Abs( const IntS3D& Value )  // 3 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    IntS3D result( Value.GetSize(3), Value.GetSize(2), Value.GetSize(1) );
    
    runSingleArrayInt( Value, result, ::AbsInt );
    
    return result;
}
#endif
    

// ==================== Multisite

IntM UTL_MATH::Abs( const IntM& Value )    // Multisite Scalar
{
    UTL_TRACE_BIFS_MSITE();      
    
    IntM result;  
    
    runMultisiteInt( Value, result, ::AbsInt );
        
    return result;
}


IntM1D UTL_MATH::Abs( const IntM1D& Value )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    IntM1D result( Value.GetSize() );

    runMultiArray( Value, result, Abs_ssInt );
    
    return result;
}


IntM2D UTL_MATH::Abs( const IntM2D& Value )  // 2 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    IntM2D result( Value.GetSize(2), Value.GetSize(1) );
    
    runMultiArray( Value, result, Abs_ssInt );
        
    return result;
}

#ifdef ENABLE_3D
IntM3D UTL_MATH::Abs( const IntM3D& Value )  // 3 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    IntM3D result( Value.GetSize(3), Value.GetSize(2), Value.GetSize(1) );
    
    runMultiArray( Value, result, Abs_ssInt );
        
    return result;
}
#endif

/** @copydoc Abs() */
int UTL_MATH::Abs( int Value )
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    int value = Value;
    int result;

    ::AbsInt( &value, &result, 1, NO_SITES );

    return result;
}

/** @copydoc Abs() */
double UTL_MATH::Abs( double Value )
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    double value = Value;
    double result;

    ::Abs( &value, &result, 1, NO_SITES );

    return result;
}

//######################################################################
//#############   UTL_MATH::Sign for Float #############################
//######################################################################

FloatS UTL_MATH::Sign( const FloatS& Value )     // Scalar
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    double value = Value.GetScalarValue();
    double result;

    ::Sign( &value, &result, 1, NO_SITES );
    
    return result;
}


FloatS1D UTL_MATH::Sign( const FloatS1D& Value )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS1D result( Value.GetSize() );
    
    runSingleArray( Value, result, ::Sign );
    
    return result;
}


FloatS2D UTL_MATH::Sign( const FloatS2D& Value )  // 2 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS2D result( Value.GetSize(2), Value.GetSize(1) );

    runSingleArray( Value, result, ::Sign );
    
    return result;
}

#ifdef ENABLE_3D
FloatS3D UTL_MATH::Sign( const FloatS3D& Value )  // 3 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS3D result( Value.GetSize(3), Value.GetSize(2), Value.GetSize(1) );
    
    runSingleArray( Value, result, ::Sign );
    
    return result;
}
#endif
    

// ==================== Multisite

FloatM UTL_MATH::Sign( const FloatM& Value )    // Multisite Scalar
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM result;  
    
    runMultisite( Value, result, ::Sign );    
    
    return result;
}


FloatM1D UTL_MATH::Sign( const FloatM1D& Value )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM1D result( Value.GetSize() );

    runMultiArray( Value, result, Sign_ss );
    
    return result;
}


FloatM2D UTL_MATH::Sign( const FloatM2D& Value )  // 2 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM2D result( Value.GetSize(2), Value.GetSize(1) );
    
    runMultiArray( Value, result, Sign_ss );
        
    return result;
}

#ifdef ENABLE_3D
FloatM3D UTL_MATH::Sign( const FloatM3D& Value )  // 3 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM3D result( Value.GetSize(3), Value.GetSize(2), Value.GetSize(1) );
    
    runMultiArray( Value, result, Sign_ss );
        
    return result;
}
#endif

//######################################################################
//#############   UTL_MATH::Sign for Int ###############################
//######################################################################

IntS UTL_MATH::Sign( const IntS& Value )     // Scalar
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    int value = Value.GetScalarValue();
    int result;

    ::SignInt( &value, &result, 1, NO_SITES );
    
    return result;
}


IntS1D UTL_MATH::Sign( const IntS1D& Value )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    IntS1D result( Value.GetSize() );
    
    runSingleArrayInt( Value, result, ::SignInt );
    
    return result;
}


IntS2D UTL_MATH::Sign( const IntS2D& Value )  // 2 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    IntS2D result( Value.GetSize(2), Value.GetSize(1) );

    runSingleArrayInt( Value, result, ::SignInt );
    
    return result;
}

#ifdef ENABLE_3D
IntS3D UTL_MATH::Sign( const IntS3D& Value )  // 3 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    IntS3D result( Value.GetSize(3), Value.GetSize(2), Value.GetSize(1) );
    
    runSingleArrayInt( Value, result, ::SignInt );
    
    return result;
}
#endif
    

// ==================== Multisite

IntM UTL_MATH::Sign( const IntM& Value )    // Multisite Scalar
{
    UTL_TRACE_BIFS_MSITE();      
    
    IntM result;  
    
    runMultisiteInt( Value, result, ::SignInt );
        
    return result;
}


IntM1D UTL_MATH::Sign( const IntM1D& Value )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    IntM1D result( Value.GetSize() );

    runMultiArray( Value, result, Sign_ssInt );
    
    return result;
}


IntM2D UTL_MATH::Sign( const IntM2D& Value )  // 2 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    IntM2D result( Value.GetSize(2), Value.GetSize(1) );
    
    runMultiArray( Value, result, Sign_ssInt );
        
    return result;
}

#ifdef ENABLE_3D
IntM3D UTL_MATH::Sign( const IntM3D& Value )  // 3 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    IntM3D result( Value.GetSize(3), Value.GetSize(2), Value.GetSize(1) );
    
    runMultiArray( Value, result, Sign_ssInt );
        
    return result;
}
#endif

int UTL_MATH::Sign( int Value )
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    int value = Value;
    int result;

    ::SignInt( &value, &result, 1, NO_SITES );

    return result;
}

double UTL_MATH::Sign( double Value )
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    double value = Value;
    double result;

    ::Sign( &value, &result, 1, NO_SITES );

    return result;
}

//######################################################################
//###########    UTL_MATH::Round() #####################################
//######################################################################

FloatS UTL_MATH::Round( const FloatS& Value )     // Scalar
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    double value = Value.GetScalarValue();
    double result;

    ::Round( &value, &result, 1, NO_SITES );
    
    return result;
}


FloatS1D UTL_MATH::Round( const FloatS1D& Value )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS1D result( Value.GetSize() );
    
    runSingleArray( Value, result, ::Round );
    
    return result;
}


FloatS2D UTL_MATH::Round( const FloatS2D& Value )  // 2 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS2D result( Value.GetSize(2), Value.GetSize(1) );

    runSingleArray( Value, result, ::Round );
    
    return result;
}

#ifdef ENABLE_3D
FloatS3D UTL_MATH::Round( const FloatS3D& Value )  // 3 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS3D result( Value.GetSize(3), Value.GetSize(2), Value.GetSize(1) );
    
    runSingleArray( Value, result, ::Round );
    
    return result;
}
#endif
    

// ==================== Multisite

FloatM UTL_MATH::Round( const FloatM& Value )    // Multisite Scalar
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM result;  
    
    runMultisite( Value, result, ::Round );    
    
    return result;
}


FloatM1D UTL_MATH::Round( const FloatM1D& Value )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM1D result( Value.GetSize() );

    runMultiArray( Value, result, Round_ss );
    
    return result;
}


FloatM2D UTL_MATH::Round( const FloatM2D& Value )  // 2 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM2D result( Value.GetSize(2), Value.GetSize(1) );
    
    runMultiArray( Value, result, Round_ss );
        
    return result;
}

#ifdef ENABLE_3D
FloatM3D UTL_MATH::Round( const FloatM3D& Value )  // 3 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM3D result( Value.GetSize(3), Value.GetSize(2), Value.GetSize(1) );
    
    runMultiArray( Value, result, Round_ss );
        
    return result;
}
#endif

double UTL_MATH::Round( double Value )
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    double value = Value;
    double result;

    ::Round( &value, &result, 1, NO_SITES );

    return result;
}

//######################################################################
//###########    UTL_MATH::LegacyRound() ###############################
//######################################################################

FloatS UTL_MATH::LegacyRound( const FloatS& Value )     // Scalar
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    double value = Value.GetScalarValue();
    double result;

    ::LegacyRound( &value, &result, 1, NO_SITES );
    
    return result;
}


FloatS1D UTL_MATH::LegacyRound( const FloatS1D& Value )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS1D result( Value.GetSize() );
    
    runSingleArray( Value, result, ::LegacyRound );
    
    return result;
}


FloatS2D UTL_MATH::LegacyRound( const FloatS2D& Value )  // 2 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS2D result( Value.GetSize(2), Value.GetSize(1) );

    runSingleArray( Value, result, ::LegacyRound );
    
    return result;
}

#ifdef ENABLE_3D
FloatS3D UTL_MATH::LegacyRound( const FloatS3D& Value )  // 3 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS3D result( Value.GetSize(3), Value.GetSize(2), Value.GetSize(1) );
    
    runSingleArray( Value, result, ::LegacyRound );
    
    return result;
}
#endif
    

// ==================== Multisite

FloatM UTL_MATH::LegacyRound( const FloatM& Value )    // Multisite Scalar
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM result;  
    
    runMultisite( Value, result, ::LegacyRound );
        
    return result;
}


FloatM1D UTL_MATH::LegacyRound( const FloatM1D& Value )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM1D result( Value.GetSize() );

    runMultiArray( Value, result, LegacyRound_ss );
    
    return result;
}


FloatM2D UTL_MATH::LegacyRound( const FloatM2D& Value )  // 2 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM2D result( Value.GetSize(2), Value.GetSize(1) );
    
    runMultiArray( Value, result, LegacyRound_ss );
        
    return result;
}

#ifdef ENABLE_3D
FloatM3D UTL_MATH::LegacyRound( const FloatM3D& Value )  // 3 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM3D result( Value.GetSize(3), Value.GetSize(2), Value.GetSize(1) );
    
    runMultiArray( Value, result, LegacyRound_ss );
        
    return result;
}
#endif

double UTL_MATH::LegacyRound( double Value )
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    double value = Value;
    double result;

    ::LegacyRound( &value, &result, 1, NO_SITES );

    return result;
}

//######################################################################
//###########    UTL_MATH::Truncate() ##################################
//######################################################################

FloatS UTL_MATH::Truncate( const FloatS& Value )     // Scalar
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    double value = Value.GetScalarValue();
    double result;

    ::Truncate( &value, &result, 1, NO_SITES );
    
    return result;
}


FloatS1D UTL_MATH::Truncate( const FloatS1D& Value )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS1D result( Value.GetSize() );
    
    runSingleArray( Value, result, ::Truncate );
    
    return result;
}


FloatS2D UTL_MATH::Truncate( const FloatS2D& Value )  // 2 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS2D result( Value.GetSize(2), Value.GetSize(1) );

    runSingleArray( Value, result, ::Truncate );
    
    return result;
}

#ifdef ENABLE_3D
FloatS3D UTL_MATH::Truncate( const FloatS3D& Value )  // 3 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS3D result( Value.GetSize(3), Value.GetSize(2), Value.GetSize(1) );
    
    runSingleArray( Value, result, ::Truncate );
    
    return result;
}
#endif
    

// ==================== Multisite

FloatM UTL_MATH::Truncate( const FloatM& Value )    // Multisite Scalar
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM result;  
    
    runMultisite( Value, result, ::Truncate );
    
    return result;
}


FloatM1D UTL_MATH::Truncate( const FloatM1D& Value )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM1D result( Value.GetSize() );

    runMultiArray( Value, result, Truncate_ss );
    
    return result;
}


FloatM2D UTL_MATH::Truncate( const FloatM2D& Value )  // 2 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM2D result( Value.GetSize(2), Value.GetSize(1) );
    
    runMultiArray( Value, result, Truncate_ss );
        
    return result;
}

#ifdef ENABLE_3D
FloatM3D UTL_MATH::Truncate( const FloatM3D& Value )  // 3 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM3D result( Value.GetSize(3), Value.GetSize(2), Value.GetSize(1) );
    
    runMultiArray( Value, result, Truncate_ss );
        
    return result;
}
#endif

double UTL_MATH::Truncate( double Value )
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    double value = Value;
    double result;

    ::Truncate( &value, &result, 1, NO_SITES );

    return result;
}

//######################################################################
//###########    UTL_MATH::Rnd() ##################################
//######################################################################

void UTL_MATH::Randomize (const IntS Seed)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    Mutex::Lock lock(seedMutex);
    if (Seed != 0)
        stSeed = Seed;
    else
        stSeed = (unsigned int)time(NULL);
    }

FloatS UTL_MATH::Rnd ()
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    Mutex::Lock lock(seedMutex);
    return ((double)(rand_r(&stSeed))/(double)RAND_MAX);
    }

FloatS UTL_MATH::Rnd( const FloatS& Value )     // Scalar
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    double value = Value.GetScalarValue();
    double result;

    Mutex::Lock lock(seedMutex);
    ::Rnd( &value, &result, 1, NO_SITES, stSeed );
    
    return result;
}


FloatS1D UTL_MATH::Rnd( const FloatS1D& Value )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS1D result( Value.GetSize() );
    
    Mutex::Lock lock(seedMutex);
    runSingleArray( Value, result, stSeed, ::Rnd );
    
    return result;
}


FloatS2D UTL_MATH::Rnd( const FloatS2D& Value )  // 2 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS2D result( Value.GetSize(2), Value.GetSize(1) );

    Mutex::Lock lock(seedMutex);
    runSingleArray( Value, result, stSeed, ::Rnd );
    
    return result;
}

#ifdef ENABLE_3D
FloatS3D UTL_MATH::Rnd( const FloatS3D& Value )  // 3 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS3D result( Value.GetSize(3), Value.GetSize(2), Value.GetSize(1) );
    
    Mutex::Lock lock(seedMutex);
    runSingleArray( Value, result, stSeed, ::Rnd );
    
    return result;
}
#endif
    

// ==================== Multisite

FloatM UTL_MATH::Rnd( const FloatM& Value )    // Multisite Scalar
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM result;  
    
    Mutex::Lock lock(seedMutex);
    runMultisite( Value, result, stSeed, ::Rnd );
    
    return result;
}


FloatM1D UTL_MATH::Rnd( const FloatM1D& Value )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM1D result( Value.GetSize() );

    runMultiArray( Value, result, Rnd_ss );
    
    return result;
}


FloatM2D UTL_MATH::Rnd( const FloatM2D& Value )  // 2 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM2D result( Value.GetSize(2), Value.GetSize(1) );
    
    runMultiArray( Value, result, Rnd_ss );
        
    return result;
}

#ifdef ENABLE_3D
FloatM3D UTL_MATH::Rnd( const FloatM3D& Value )  // 3 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM3D result( Value.GetSize(3), Value.GetSize(2), Value.GetSize(1) );
    
    runMultiArray( Value, result, Rnd_ss );
        
    return result;
}
#endif

double UTL_MATH::Rnd( double Value )
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    
    double value = Value;
    double result;

    Mutex::Lock lock(seedMutex);
    ::Rnd( &value, &result, 1, NO_SITES, stSeed );

    return result;
}
