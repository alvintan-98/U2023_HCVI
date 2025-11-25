// ****************************** Unison ***************************************
// Complex.cpp
// Source for complex bif functions
// ****************************** Unison ***************************************

#include "Unison.h"
#include <MtStack.h>
#include "list"
#include "bitset"
#include "VarSites.h"
#include "stdint.h"
#include <UTL_TracerExtensions.h>
#include <Profiler/ProfilerTimer.hxx>
#include "internal/Math.h"
#include <complex>

// Default value if there is no operation error
static const int c_no_err_element = -1;

//######################################################################
//###########    Local functions     ###################################
//######################################################################

/**
 * \brief Check input parameters for size and set that values for output array
 *  
 * \param Array1 - first input array in format {Real1, Imag1, Real2, Imag2, ...}
 * \param Array2 - second input array in same format
 * \param result - result array in same format
 * \param functName - caller function name for error report
 *
 * \return true if all input parameter checks are passed.
 */

template <class T>
static bool checkInputsPrepareOutput( const T& Array1, const T& Array2, T& result, const StringS functName )
{   
    bool checkPass = true;    

    // Ensure input arrays have same size
    int sizeArray1 = Array1.GetSize();
    int sizeArray2 = Array2.GetSize();

    if( sizeArray1 != sizeArray2 )
    {
        UTL_ErrorValueList value_list;
        value_list.push_back( UTL_ErrorValueInfo( "Array1 size", IntS( sizeArray1 ) ) );
        value_list.push_back( UTL_ErrorValueInfo( "Array2 size", IntS( sizeArray2 ) ) );
        UTL_ReportError( UTL_ERR_INVALID_PARAMETER, 
            functName + " function - "
            "Input array sizes unequal", 
            UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__ );    
            
        checkPass = false;
    }

    // Ensure input arrays' size is even number for real and imaginary pairs
    if( ( sizeArray1 % 2 ) != 0 || ( sizeArray2 % 2 ) != 0 )
    {
        UTL_ErrorValueList value_list;
        value_list.push_back( UTL_ErrorValueInfo( "Array1 size", IntS( sizeArray1 ) ) );
        value_list.push_back( UTL_ErrorValueInfo( "Array2 size", IntS( sizeArray2 ) ) );
        UTL_ReportError( UTL_ERR_INVALID_PARAMETER, 
            functName + " function - "
            "Input array sizes is not even number for real and imaginary pairs", 
            UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__ );    
            
        checkPass = false;
    }
    
            
    // Prepare output array size
    if( checkPass )
    {
        result.Resize( sizeArray1 );
    }
    
    return checkPass;
}

/**
 * \brief Reports division by zero error
 *  
 * \param errElem - sequence number of complex pair in array with failed operation
 * \param site    - site number with failed operation
 */
static void ReportZeroDivide( int errElem, const SITE& site )
{
    UTL_ErrorValueList value_list;
    value_list.push_back( UTL_ErrorValueInfo( "Element", IntS( errElem ) ) );        
    UTL_ReportError( UTL_ERR_INVALID_PARAMETER, 
        "UTL_MATH::ComplexDivide function - "
        "Division by zero", 
        UTL_VOID, site, value_list, __FILE__, __LINE__ );    
}


/**
 * \brief Single site complex multiply routine
 *  
 * \param stack - stack containing multiplication parameters
 */
static void complexMultiplySS( UTL_MT_StackS& stack )
{
    // Pop pointers to the arguments from the stack:
    const std::complex<double> *array1_from, *array1_to;
    const std::complex<double> *array2_from, *array2_to;
    std::complex<double>       *result_from, *result_to;
    stack.PopConstFloat( (const double *&)array1_from, (const double *&)array1_to ); 
    stack.PopConstFloat( (const double *&)array2_from, (const double *&)array2_to ); 
    stack.PopFloat( (double *&)result_from, (double *&)result_to ); 
    BoolS& noErr = stack.PopBoolS(); // true specifies succeseful operation

    noErr = LTXC::Math::ComplexMultiply( array1_from, array2_from, result_from, result_to - result_from );
}

/**
 * \brief Single site complex divide routine
 *  
 * \param stack - stack containing multiplication parameters
 */
static void complexDivideSS( UTL_MT_StackS& stack )
{
    // Pop pointers to the arguments from the stack:
    const std::complex<double> *array1_from, *array1_to;
    const std::complex<double> *array2_from, *array2_to;
    std::complex<double>       *result_from, *result_to;
    stack.PopConstFloat( (const double *&)array1_from, (const double *&)array1_to ); 
    stack.PopConstFloat( (const double *&)array2_from, (const double *&)array2_to ); 
    stack.PopFloat( (double *&)result_from, (double *&)result_to ); 
    IntS& errElem = stack.PopIntS(); // specifies element with failed operation

    errElem = LTXC::Math::ComplexDivide( array1_from, array2_from, result_from, result_to - result_from );
    if( errElem > 0 )
    {
        ReportZeroDivide( errElem, stack.GetSite() );
    }    
}

//######################################################################
//###########    UTL_MATH::ComplexMultiply     #########################
//######################################################################

/**
 * \brief Multiply complex numbers in 1 dimension array
 *  
 * \param Array1 - first input array in format {Real1, Imag1, Real2, Imag2, ...}
 * \param Array2 - second input array in same format
 *
 * \return Multiplication results array in same format.
 */

FloatS1D UTL_MATH::ComplexMultiply( const FloatS1D& Array1, const FloatS1D& Array2 )
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS1D result;
    if( !checkInputsPrepareOutput( Array1, Array2, result, "UTL_MATH::ComplexMultiply" ) )
        return FloatS1D();
    
    // Obtain pointers to the raw data:
    const std::complex<double> *array1_from, *array1_to;
    const std::complex<double> *array2_from, *array2_to;
    std::complex<double>       *result_from, *result_to;
    UTL_SV_Helpers::GetPointers( Array1 ,  (const double *&)array1_from, (const double *&)array1_to );
    UTL_SV_Helpers::GetPointers( Array2 ,  (const double *&)array2_from, (const double *&)array2_to );
    UTL_SV_Helpers::GetPointers( result ,  (double *&)result_from, (double *&)result_to );
    
    if( !LTXC::Math::ComplexMultiply( array1_from, array2_from, result_from, result_to - result_from ) )
        return FloatS1D();
    
    return result;
}


/**
 * \brief Multiply complex numbers in 1 dimension multisite array
 *  
 * \param Array1 - first input array in format {Real1, Imag1, Real2, Imag2, ...}
 * \param Array2 - second input array in same format
 *
 * \return Multiplication results array in same format.
 */
FloatM1D UTL_MATH::ComplexMultiply( const FloatM1D& Array1, const FloatM1D& Array2 )
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM1D result;
    if( !checkInputsPrepareOutput( Array1, Array2, result, "UTL_MATH::ComplexMultiply" ) )
        return FloatM1D();
        
    BoolM noErr( false ); // true specifies succeseful operation
    
    UTL_MT_Stack stack;
    stack.Push( Array1 );
    stack.Push( Array2 );
    stack.Push( result );
    stack.Push( noErr );
    UTL_MT_Execute( complexMultiplySS, stack );
    
    if( noErr != true )
        return FloatM1D();    
    
    return result;
}

//######################################################################
//###########    UTL_MATH::ComplexDivide     ###########################
//######################################################################


/**
 * \brief Divide complex numbers in 1 dimension array
 *  
 * \param Array1 - first input array in format {Real1, Imag1, Real2, Imag2, ...}
 * \param Array2 - second input array in same format
 *
 * \return Division results array in same format.
 */
FloatS1D UTL_MATH::ComplexDivide( const FloatS1D& Array1, const FloatS1D& Array2 )
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS1D result;
    if( !checkInputsPrepareOutput( Array1, Array2, result, "UTL_MATH::ComplexDivide" ) )
        return FloatS1D();
    
    // Obtain pointers to the raw data:
    const std::complex<double> *array1_from, *array1_to;
    const std::complex<double> *array2_from, *array2_to;
    std::complex<double>       *result_from, *result_to;
    UTL_SV_Helpers::GetPointers( Array1 ,  (const double *&)array1_from, (const double *&)array1_to );
    UTL_SV_Helpers::GetPointers( Array2 ,  (const double *&)array2_from, (const double *&)array2_to );
    UTL_SV_Helpers::GetPointers( result ,  (double *&)result_from, (double *&)result_to );
        
    int errElem = LTXC::Math::ComplexDivide( array1_from, array2_from, result_from, result_to - result_from );
    if( errElem != c_no_err_element )
    {
        if( errElem > 0 )
            ReportZeroDivide( errElem, NO_SITES );
        return FloatS1D();
    }
    
    return result;
}


/**
 * \brief Divide complex numbers in 1 dimension multisite array
 *  
 * \param Array1 - first input array in format {Real1, Imag1, Real2, Imag2, ...}
 * \param Array2 - second input array in same format
 *
 * \return Division results array in same format.
 */
FloatM1D UTL_MATH::ComplexDivide(  const FloatM1D& Array1, const FloatM1D& Array2 )
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM1D result;
    if( !checkInputsPrepareOutput( Array1, Array2, result, "UTL_MATH::ComplexDivide" ) )
        return FloatM1D();

    IntM errElem( -1 ); // specifies element with failed operation
            
    UTL_MT_Stack stack;
    stack.Push( Array1 );
    stack.Push( Array2 );
    stack.Push( result );
    stack.Push( errElem );
    UTL_MT_Execute( complexDivideSS, stack );
    
    if( errElem != c_no_err_element )
        return FloatM1D();
    
    return result;
}
