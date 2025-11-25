#include "Math.h"
#include <complex>

static const int c_no_err_element = -1;


/**
 * \brief Multiply complex numbers in array
 *  
 * \param array1_from - pointer to first input array in format
 * \param array2_from - pointer to second input array in same format
 * \param result_from - pointer to results array in same format
 * \param count       - number of elements in each array
 *
 * \return false if invalid parameters
 */
bool LTXC::Math::ComplexMultiply( const std::complex<double>* array1_from, const std::complex<double>* array2_from, 
                                  std::complex<double>* result_from, unsigned int count )
{
    if( !array1_from || !array2_from ||
        !result_from )
        return false;
        
    // Go through the array, computing the complex multiply
    for( unsigned int i=0; i<count; i++ )
    {
        *result_from = (*array1_from) * (*array2_from);
        
        array1_from++;
        array2_from++;
        result_from++;
    }
    
    return true;
}

/**
 * \brief Divide complex numbers in array
 *  
 * \param array1_from - pointer to first input array in format
 * \param array2_from - pointer to second input array in same format
 * \param result_from - pointer to results array in same format
 * \param count       - number of elements in each array
 *
 * \return Element number with failed operation (division by zero) or any negative number other than c_no_err_element if invalid parameters
 */
int LTXC::Math::ComplexDivide( const std::complex<double>* array1_from, const std::complex<double>* array2_from, 
                               std::complex<double>* result_from, unsigned int count )
{
    if( !array1_from || !array2_from ||
        !result_from )
        return -2;
        
    // Go through the array, computing the complex divide
    for( unsigned int i=0; i<count; i++ )
    {
        if( *array2_from == 0.0 )
            return i;
        *result_from = (*array1_from) / (*array2_from);
        
        array1_from++;
        array2_from++;
        result_from++;
    }
    
    return c_no_err_element;
}

