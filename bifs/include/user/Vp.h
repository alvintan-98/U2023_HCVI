// Container class for the math bifs.

#pragma once

#include "UnisonVars.h"

namespace UTL
{
    /** @file
    @brief Defines @ref VPAPIs "VP.*" built-in math functions */
    /** @brief Class for @ref VPAPIs "VP.*" built-in math functions */
    class UTL_VP
    {
    public:
        /** @addtogroup MATHAPIs Math
        @{
        @ingroup BIFS
        @anchor VPAPIs
        @par VP Procedures

        VP class math procedures (for a full list, see UTL_VP) include
        stride and length variables. 

        Using the stride setting, the operation can be performed on every
        Nth element starting with the first. The destination array may also
        have a stride, which need not be the same as the stride used for
        the input array(s). A stride of one means no elements are skipped.

        The length variable is used to specify how many elements to perform the 
        operation on.                             
        */

        /** @addtogroup BOUND Bounding and Clipping
        @{
        @ingroup MATHAPIs
        */
        /**
        @par Synopsis
        
        - VP.Clip(Limit,Array1,Incr1,Array2,Incr2,Len);
        
        @starttable 
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS\, FloatS\, IntM\, FloatM Limit }
             @cell{ I }
             @cell{ An integer or floating point value }
          @endrow
          @startrow
             @cell{ IntS1D\,FloatS1D\, IntM1D\, FloatM1D Array1 }
             @cell{ I }
             @cell{ An array of floating point or integer values }
          @endrow
          @startrow
             @cell{ UnsignedS Incr1 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ IntS1D\,FloatS1D\, IntM1D\, FloatM1D Array2 }
             @cell{ O }
             @cell{ An array of floating point or integer values where bounding results are put }
          @endrow
          @startrow
             @cell{ UnsignedS Incr2 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ UnsignedS Len }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
        @endtable
        
        @par Description
        
         
        The routine bounds the absolute value of the selected elements
        of Array1 to the size of Limit, and puts the results into Array2.
        The sign of the bounded array elements remains the same as before
        the calling of the routine.
        
        Array2 elements with absolute values less than the value of Limit
        are left unchanged. Limit, Array1 and Array2 must all be FloatS(M) or IntS(M) type.
        
        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Limit }
             @cell{ Limitation value for input values from Array1 }
          @endrow
          @startrow
             @cell{ Array1 }
             @cell{ Array of input values }
          @endrow
          @startrow
             @cell{ Incr1 }
             @cell{ give the increment by which the array processing steps through Array1 }
          @endrow
          @startrow
             @cell{ Array2 }
             @cell{ An array where puts the bounding results }
          @endrow
          @startrow
             @cell{ Incr2 }
             @cell{ give the increment by which the array processing steps through Array2 }
          @endrow
          @startrow
             @cell{ Len }
             @cell{ the number of elements to process }
          @endrow
        @endtable
        
        @par Restrictions
        
        The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
        
        @par Errors
        
        - #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
        than the size of Array1 or Array2. Len, Incr1, Incr2 value must be greater than 0.
        
        @par Examples
        
        @code
FloatS1D InArr(8);
//e.g. InArr elements have values: 
// 3.0, 4.0, 1.0, 2.0, -2.0, -3.0, -1.0, -4.0
FloatS1D OutArray(8,-5.0); // initiate array with value -5.0
// -5.0, -5.0, -5.0, -5.0, -5.0, -5.0, -5.0, -5.0
// Example with increment value 1
VP.Clip(2.5,InArr,1,OutArray,1,6);
//After call OutArray values are: 
// 2.5, 2.5, 1.0, 2.0, -2.0, -2.5, -5.0, -5.0
// Example with increment value 2
OutArray = -5.0; // initiate array with value -5.0
VP.Clip(1.5,InArr,2,OutArray,2,4);
//After call OutArray values are: 
// 1.5, -5.0, 1.0, -5.0, -1.5, -5.0, -1.0, -5.0
        @endcode
        
        @par See Also
        
        - Bound() - sets designated elements of Array3 to the smaller of the absolute values 
                of the selected element of Array1 or Array2
        - InverseBound() - sets designated elements of Array3 to the larger of the absolute 
                values of the selected element of Array1 or Array2
        */
        static  void Clip(const IntS& Limit,const IntS1D& Array1,const UnsignedS& Incr1,
                      IntS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

        /** See @ref Clip() */
        static  void Clip(const FloatS& Limit,const FloatS1D& Array1,const UnsignedS& Incr1,
                      FloatS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

        /** See @ref Clip() */
        static  void Clip(const IntM& Limit,const IntM1D& Array1,const UnsignedS& Incr1,
                      IntM1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

        /** See @ref Clip() */
        static  void Clip(const FloatM& Limit,const FloatM1D& Array1,const UnsignedS& Incr1,
                  FloatM1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

        /** @} BOUND */
        /** @addtogroup INTEGRATION Integration
        @{
        @ingroup MATHAPIs
        */
        /**
        @par Synopsis
        
        - VP.Trapezoidal(IntegrationStep, Array1, Incr1, Array2, Incr2, Len);
        
        @starttable 
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS\, FloatM IntegrationStep }
             @cell{ I }
             @cell{ An floating point value }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D Array1 }
             @cell{ I }
             @cell{ An array of floating point values }
          @endrow
          @startrow
             @cell{ UnsignedS Incr1 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ FloatS1D\,FloatM1D Array2 }
             @cell{ O }
             @cell{ An array of floating point values where integration results are put }
          @endrow
          @startrow
             @cell{ UnsignedS Incr2 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ UnsignedS Len }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
        @endtable
        
        @par Description
        
         
        The routine performs a trapezoidal integration. It integrates
        the values in Array1, using integration step size IntegrationStep,
        and puts the result into Array2.
        
        Array1 may not be the same array as Array2.
        
        @image html trapzIntn.gif "Trapezoidal Integration"        
        
        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ IntegrationStep }
             @cell{ A value of integration step }
          @endrow
          @startrow
             @cell{ Array1 }
             @cell{ Array of input values }
          @endrow
          @startrow
             @cell{ Incr1 }
             @cell{ give the increment by which the array processing steps through Array1 }
          @endrow
          @startrow
             @cell{ Array2 }
             @cell{ An array where puts the integration results }
          @endrow
          @startrow
             @cell{ Incr2 }
             @cell{ give the increment by which the array processing steps through Array2 }
          @endrow
          @startrow
             @cell{ Len }
             @cell{ the number of elements to process }
          @endrow
        @endtable
        
        @par Restrictions
        
        The expression Len *Incr1 gives the value of the last array index
        that is used by the accessing Array1, and must be less than the size of Array1.
        
        The expression (Len-1)*Incr2 gives the value of the last array
        index that is used by the accessing Array2, and must be less than the size of Array2.
        
        @par Errors
        
        
        - #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
        than the sizes of Array1 or Array2. Len, Incr1, Incr2 values must be greater than 0.
        
        @par Examples
        
        @code
FloatS1D Array1(8);
// e.g. array elements have values
// 4.0 , 7.0, 9.0, 6.0 , 5.0, 9.0, 3.2, 5.3
FloatS1D Array2(7, 0.0); // initiate array with value 0
VP.Trapezoidal(4,Array1,1,Array2,1,7);
//After call Array2 values are: 
// 22, 54, 84, 106, 134, 158.4, 175.4
Array2.Resize(3); // resize Array2 to size 3;
// Checking call with Incr1 = 2 and Incr2 = 1
VP.Trapezoidal(4,Array1,2,Array2,1,3);
//After call Array2 values are: 
// 26, 54, 70.4
        @endcode
        
        @par See Also
        
        - Simpsons() - Performs a Simpson's rule integration.
        */
        static  void Trapezoidal(const FloatS& IntegrationStep,const FloatS1D& Array1,const UnsignedS& Incr1,
                         FloatS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

        /** See @ref Trapezoidal() */
        static  void Trapezoidal(const FloatM& IntegrationStep,const FloatM1D& Array1,const UnsignedS& Incr1,
                     FloatM1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);
        /**
        @par Synopsis
        
        - VP.Simpsons(IntegrationStep,Array1,Incr1,Array2,Incr2,Len);
        
        @starttable 
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS\, FloatM IntegrationStep }
             @cell{ I }
             @cell{ An floating point value }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D Array1 }
             @cell{ I }
             @cell{ An array of floating point values }
          @endrow
          @startrow
             @cell{ UnsignedS Incr1 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ FloatS1D\,FloatM1D Array2 }
             @cell{ O }
             @cell{ An array of floating point values where integration results are put }
          @endrow
          @startrow
             @cell{ UnsignedS Incr2 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ UnsignedS Len }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
        @endtable
        
        @par Description
        
         
        The routine performs a Simpsons' rule integration. It integrates
        the values in Array1, using integration step size IntegrationStep,
        and puts the result into Array2.
        
        Array1 may not be the same array as Array2.
        
        
        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ IntegrationStep }
             @cell{ A value of integration step }
          @endrow
          @startrow
             @cell{ Array1 }
             @cell{ Array of input values }
          @endrow
          @startrow
             @cell{ Incr1 }
             @cell{ give the increment by which the array processing steps through Array1 }
          @endrow
          @startrow
             @cell{ Array2 }
             @cell{ An array where puts the integration results }
          @endrow
          @startrow
             @cell{ Incr2 }
             @cell{ give the increment by which the array processing steps through Array2 }
          @endrow
          @startrow
             @cell{ Len }
             @cell{ the number of elements to process }
          @endrow
        @endtable
        
        @par Restrictions
        
        The expression 2*Len*Incr1 gives the value of the last array
        index that is used by the accessing Array1, and must be less than the size of Array1.
        
        The expression (Len-1)*Incr2 gives the value of the last array
        index that is used by the accessing Array2, and must be less than the size of Array2.
        
        Because three arguments (points) are required for correct calculation
        of every element, the size of Array1 must be an odd number.
        
        In the picture below the size of Array is 5. The number of calculated elements are equal 2. 
        
        @image html SimpsonsOdd.gif "Simpsons integration, odd number of elements"
        
        In the case of even size of Array1 (e.g. 6 as in the picture),
        integration for the last element will not be calculated.

        @image html SimpsonsEven.gif "Simpsons integration, even number of elements"
        
        @par Errors
        
        
        - #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
        than the sizes of Array1 or Array2. Len, Incr1, Incr2 values must be greater than 0.
        
        @par Examples
        
        @code
// e.g. Array1 elements have values
// 1, 0.984615, 0.941176, 0.876712, 0.8, 0.719101, 0.64, 0.566372, 0.5
// These values were calculated as arguments of function - 1/(1+x*x) 
// for 0 <= x <= 1 with step for x = 1/8,
// x0 = 0, x1=0.125, x2=0.25, x3 = 0.375 . . . x8 = 1
// integral of this function is used to calculate value of PI
FloatS1D Array1(9); // input array
FloatS1D Array2(4); // output array
VP.Simpsons(Step,Array1,1,Array2,1,4);
//After call Array2 values are: 
// 0.244985, 0.463653, 0.643503, 0.785398
// With just four steps of Simpson's Rule, we have computed PI to six 
// decimal places! Last element of Array2 is 1/4 of pi.
FloatS PI = Array2[3]* 4; 
        @endcode
        
        @par See Also
        
        - Trapezoidal() - Performs a trapezoidal integration.
        */
        static  void Simpsons(const FloatS& IntegrationStep,const FloatS1D& Array1,const UnsignedS& Incr1,
                        FloatS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

        /** See @ref Simpsons() */
        static  void Simpsons(const FloatM& IntegrationStep,const FloatM1D& Array1,const UnsignedS& Incr1,
                        FloatM1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);
        /** @} INTEGRATION */
        
        /** @addtogroup ARRANGE Array Pick and Place
        @{
        @ingroup MATHAPIs
        */
        /**
        @par Synopsis
        
        - VP.Reverse(Array1,Incr1,Len);
        
        @starttable 
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS1D\, UnsignedS1D\,FloatS1D\, IntM1D\,UnsignedM1D\,FloatM1D Array1 }
             @cell{ I/O }
             @cell{ An array of int\,unsigned\,floating point values that must be reversed }
          @endrow
          @startrow
             @cell{ UnsignedS Incr1 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ UnsignedS Len }
             @cell{ I }
             @cell{ An unsigned integer greater than 1 }
          @endrow
        @endtable
        
        @par Description
        
         
        The routine reverses the order of elements in Array1.
        
        The first elements value moves to the last elements value and
        the last elements becomes the first elements value and so on for Len number of elements.
        
        
        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array1 }
             @cell{ Array of input/output values }
          @endrow
          @startrow
             @cell{ Incr1 }
             @cell{ Gives the increment by which the array processing steps through Array1 }
          @endrow
          @startrow
             @cell{ Len }
             @cell{ The number of elements to process. }
          @endrow
        @endtable
        
        @par Restrictions
        
        The expression Len*Incr1-1 gives the value of the last array
        index that is used by the accessing Array1, and must be less than the size of Array1.
        
        Len value must be greater than zero and must be even number, because it characterize a pair of reversed values.
        
        @par Errors
        
        
        - #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
        than the sizes of Array1 and Incr1,Len values must be greater than 0.
        
        @par Examples
        
        @code
FloatS1D Array1(8); // input array
// e.g. Array1 elements have values
// 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0
VP.Reverse(Array1,1,8);
//After call Array1 values are: 
// 8.0, 7.0, 6.0, 5.0, 4.0, 3.0, 2.0, 1.0
// Another example
// e.g. Array1 elements have values
// 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0
// Checking integration with Incr1 = 2
VP.Reverse(Array1,2,4);
//After call Array1 values are: 
//8.0, 2.0, 6.0, 4.0, 5.0, 3.0, 7.0, 1.0
        @endcode
                
        */
        static  void Reverse(IntS1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len);

        /** See @ref Reverse() */
        static  void Reverse(IntM1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len);

        /** See @ref Reverse() */
        static  void Reverse(UnsignedS1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len);

        /** See @ref Reverse() */
        static  void Reverse(UnsignedM1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len);

        /** See @ref Reverse() */
        static  void Reverse(FloatS1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len);

        /** See @ref Reverse() */
        static  void Reverse(FloatM1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len);
        
    	
        /** @} ARRANGE */

        /** @addtogroup ARITH Arithmetic
        @{
        @ingroup MATHAPIs
        */
        /**
        @par Synopsis
        
        - VP.Expe( Array1, Incr1, Array2, Incr2, Len );
        
        @starttable 
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D Array1 }
             @cell{ I }
             @cell{ An array of floating point values }
          @endrow
          @startrow
             @cell{ UnsignedS Incr1 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D Array2 }
             @cell{ O }
             @cell{ An array of floating point values\, where results are put }
          @endrow
          @startrow
             @cell{ UnsignedS Incr2 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ UnsignedS Len }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
        @endtable
        
        @par Description
        
        The procedure performs e<sup>x</sup>. It sets designated elements
        of Array2 equal to e (~2.718281828) raised to the power of selected elements of Array1.
        
        
        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array1 }
             @cell{ Array of input values }
          @endrow
          @startrow
             @cell{ Incr1 }
             @cell{ give the increment by which the array processing steps through Array1 }
          @endrow
          @startrow
             @cell{ Array2 }
             @cell{ An array where puts the results }
          @endrow
          @startrow
             @cell{ Incr2 }
             @cell{ give the increment by which the array processing steps through Array2 }
          @endrow
          @startrow
             @cell{ Len }
             @cell{ the number of elements to process }
          @endrow
        @endtable
        
        @par Restrictions
        
        The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
        
        @par Errors
        
        
        - #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
        than the size of Array1 or Array2. Len, Incr1, Incr2 value must be greater than 0.
        
        @par Examples
        
        @code
FloatS1D InArr1( 10, 3.2 );
FloatS1D OutArr( 10 );
// Process each 2-nd element
VP.Expe( InArr1, 2, OutArr, 2, 5 );
        @endcode
        
        @par See Also
        
        - @ref UTL_MATH::Exp() "MATH.Exp()" -  e<sup>x</sup> without array stepping
        - Log() - Performs log<sub>10</sub> for selected elements of the array.
        - Ln() - Performs log<sub>e</sub> or ln for selected elements of the array.
        */
        static void            Expe( const FloatS1D& Array1, const UnsignedS& Incr1,
                                     FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /** See @ref Expe() */
        static void            Expe( const FloatM1D& Array1, const UnsignedS& Incr1,
                                     FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /**
        @par Synopsis
        
        - VP.Log( Array1, Incr1, Array2, Incr2, Len );
        
        @starttable 
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D Array1 }
             @cell{ I }
             @cell{ An array of floating point values }
          @endrow
          @startrow
             @cell{ UnsignedS Incr1 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D Array2 }
             @cell{ O }
             @cell{ An array of floating point values\, where results are put }
          @endrow
          @startrow
             @cell{ UnsignedS Incr2 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ UnsignedS Len }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
        @endtable
        
        @par Description
        
        The procedure performs log<sub>10</sub>. It sets designated elements
        of Array2 equal to common (base 10) logarithm of selected elements of Array1.
        
        
        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array1 }
             @cell{ Array of input values }
          @endrow
          @startrow
             @cell{ Incr1 }
             @cell{ give the increment by which the array processing steps through Array1 }
          @endrow
          @startrow
             @cell{ Array2 }
             @cell{ An array where puts the results }
          @endrow
          @startrow
             @cell{ Incr2 }
             @cell{ give the increment by which the array processing steps through Array2 }
          @endrow
          @startrow
             @cell{ Len }
             @cell{ the number of elements to process }
          @endrow
        @endtable
        
        @par Restrictions
        
        The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
        
        @par Errors
        
        
        - #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
        than the size of Array1 or Array2. Len, Incr1, Incr2 value must be greater than 0.
        
        @par Examples
        
        @code
FloatS1D InArr1( 10, 3.2 );
FloatS1D OutArr( 10 );
// Process each 2-nd element
VP.Log( InArr1, 2, OutArr, 2, 5 );
        @endcode
        
        @par See Also
        
        - Ln() - Performs log<sub>e</sub> or ln for selected elements of the array.
        - Expe() - Performs e<sup>x</sup> for selected elements of the array.
        - @ref UTL_MATH::Log() "MATH.Log()" - Log without array stepping
        - @ref UTL_MATH::Ln() "MATH.Ln()" - Natural log without array stepping
        */
        static void            Log( const FloatS1D& Array1, const UnsignedS& Incr1,
                                     FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /** See @ref Log() */
        static void            Log( const FloatM1D& Array1, const UnsignedS& Incr1,
                                     FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /**
        @par Synopsis
        
        - VP.Ln( Array1, Incr1, Array2, Incr2, Len );
        
        @starttable 
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D Array1 }
             @cell{ I }
             @cell{ An array of floating point values }
          @endrow
          @startrow
             @cell{ UnsignedS Incr1 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D Array2 }
             @cell{ O }
             @cell{ An array of floating point values\, where results are put }
          @endrow
          @startrow
             @cell{ UnsignedS Incr2 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ UnsignedS Len }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
        @endtable
        
        @par Description
        
        The procedure performs log<sub>e</sub>, or ln. It sets designated
        elements of Array2 equal to the natural base (base e) logarithm
        of selected elements of Array1.
        
        
        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array1 }
             @cell{ Array of input values }
          @endrow
          @startrow
             @cell{ Incr1 }
             @cell{ give the increment by which the array processing steps through Array1 }
          @endrow
          @startrow
             @cell{ Array2 }
             @cell{ An array where puts the results }
          @endrow
          @startrow
             @cell{ Incr2 }
             @cell{ give the increment by which the array processing steps through Array2 }
          @endrow
          @startrow
             @cell{ Len }
             @cell{ the number of elements to process }
          @endrow
        @endtable
        
        @par Restrictions
        
        The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
        
        @par Errors
        
        
        - #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
        than the size of Array1 or Array2. Len, Incr1, Incr2 value must be greater than 0.
        
        @par Examples
        
        @code
FloatS1D InArr1( 10, 3.2 );
FloatS1D OutArr( 10 );
// Process each 2-nd element
VP.Ln( InArr1, 2, OutArr, 2, 5 );
        @endcode
        
        @par See Also
        
        - Log() - Performs log<sub>10</sub> for selected elements of the array.
        - Expe() - Performs e<sup>x</sup> for selected elements of the array.
        - @ref UTL_MATH::Log() "MATH.Log()" - Log without array stepping
        - @ref UTL_MATH::Ln() "MATH.Ln()" - Natural log without array stepping
        */
        static void            Ln( const FloatS1D& Array1, const UnsignedS& Incr1,
                                     FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /** See @ref Ln() */
        static void            Ln( const FloatM1D& Array1, const UnsignedS& Incr1,
                                     FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /**
        @par Synopsis
        
        - VP.Sqr( Array1, Incr1, Array2, Incr2, Len );
        
        @starttable 
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D Array1 }
             @cell{ I }
             @cell{ An array of floating point values }
          @endrow
          @startrow
             @cell{ UnsignedS Incr1 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D Array2 }
             @cell{ O }
             @cell{ An array of floating point values\, where results are put }
          @endrow
          @startrow
             @cell{ UnsignedS Incr2 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ UnsignedS Len }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
        @endtable
        
        @par Description
        
        The procedure sets designated elements of Array2 to the squares (x<sup>2</sup>) of selected elements of Array1.
        
        
        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array1 }
             @cell{ Array of input values }
          @endrow
          @startrow
             @cell{ Incr1 }
             @cell{ give the increment by which the array processing steps through Array1 }
          @endrow
          @startrow
             @cell{ Array2 }
             @cell{ An array where puts the results }
          @endrow
          @startrow
             @cell{ Incr2 }
             @cell{ give the increment by which the array processing steps through Array2 }
          @endrow
          @startrow
             @cell{ Len }
             @cell{ the number of elements to process }
          @endrow
        @endtable
        
        @par Restrictions
        
        The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
        
        @par Errors
        
        
        - #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
        than the size of Array1 or Array2. Len, Incr1, Incr2 value must be greater than 0.
        
        @par Examples
        
        @code
FloatS1D InArr1( 10, 3.2 );
FloatS1D OutArr( 10 );
// Process each 2-nd element
VP.Sqr( InArr1, 2, OutArr, 2, 5 );
        @endcode
        
        @par See Also
        
        - Sqrt() - Calculates the square root for selected elements of the array.
        */
        static void            Sqr( const FloatS1D& Array1, const UnsignedS& Incr1,
                                    FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /** See @ref Sqr() */
        static void            Sqr( const FloatM1D& Array1, const UnsignedS& Incr1,
                                    FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );
        /**
        @par Synopsis
        
        - VP.Sqrt( Array1, Incr1, Array2, Incr2, Len );
        
        @starttable 
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D Array1 }
             @cell{ I }
             @cell{ An array of floating point values }
          @endrow
          @startrow
             @cell{ UnsignedS Incr1 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D Array2 }
             @cell{ O }
             @cell{ An array of floating point values\, where results are put }
          @endrow
          @startrow
             @cell{ UnsignedS Incr2 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ UnsignedS Len }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
        @endtable
        
        @par Description
        
        The procedure sets designated elements of Array2 equal to the
        square root (&#8730; ) of selected elements of Array1. The selected
        elements of Array1 must be non-negative.
        
        
        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array1 }
             @cell{ Array of input values }
          @endrow
          @startrow
             @cell{ Incr1 }
             @cell{ give the increment by which the array processing steps through Array1 }
          @endrow
          @startrow
             @cell{ Array2 }
             @cell{ An array where puts the results }
          @endrow
          @startrow
             @cell{ Incr2 }
             @cell{ give the increment by which the array processing steps through Array2 }
          @endrow
          @startrow
             @cell{ Len }
             @cell{ the number of elements to process }
          @endrow
        @endtable
        
        @par Restrictions
        
        The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
        
        @par Errors
        
        - #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
        than the size of Array1 or Array2. Len, Incr1, Incr2 value must be greater than 0.
        
        @par Examples
        
        @code
FloatS1D InArr1( 10, 3.2 );
FloatS1D OutArr( 10 );
// Process each 2-nd element
VP.Sqrt( InArr1, 2, OutArr, 2, 5 );
        @endcode
        
        @par See Also
        
        - Sqr() - Calculates square (x<sup>2</sup>) for selected elements of the array.
        - @ref UTL_MATH::Sqrt() "MATH.Sqrt()" - Square root without array stepping
        */
        static void            Sqrt( const FloatS1D& Array1, const UnsignedS& Incr1,
                                     FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /** See @ref Sqrt() */
        static void            Sqrt( const FloatM1D& Array1, const UnsignedS& Incr1,
                                     FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /**
        @par Synopsis
        
        - VP.Xpwy( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len );
        
        @starttable 
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D Array1 }
             @cell{ I }
             @cell{ An array of floating point values }
          @endrow
          @startrow
             @cell{ UnsignedS Incr1 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D Array2 }
             @cell{ I }
             @cell{ An array of floating point values }
          @endrow
          @startrow
             @cell{ UnsignedS Incr2 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D Array3 }
             @cell{ O }
             @cell{ An array of floating point values\, where results are put }
          @endrow
          @startrow
             @cell{ UnsignedS Incr3 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ UnsignedS Len }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
        @endtable
        
        @par Description
        
        The procedure sets the designated elements of Array3 to the selected
        elements of Array1 raised to the power of selected elements of Array2.
        
        
        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array1 }
             @cell{ Array of input values }
          @endrow
          @startrow
             @cell{ Incr1 }
             @cell{ give the increment by which the array processing steps through Array1 }
          @endrow
          @startrow
             @cell{ Array2 }
             @cell{ Array of input values }
          @endrow
          @startrow
             @cell{ Incr2 }
             @cell{ give the increment by which the array processing steps through Array2 }
          @endrow
          @startrow
             @cell{ Array3 }
             @cell{ An array where puts the results }
          @endrow
          @startrow
             @cell{ Incr3 }
             @cell{ give the increment by which the array processing steps through Array3 }
          @endrow
          @startrow
             @cell{ Len }
             @cell{ the number of elements to process }
          @endrow
        @endtable
        
        @par Restrictions
        
        The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
        
        @par Errors
        
        
        - #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
        than the size of Array1, Array2 or Array3. Len, Incr1, Incr2,
        Incr3 value must be greater than 0.
        
        @par Examples
        
        @code
FloatS1D InArr1( 10, 3.2 );
FloatS1D InArr2( 10, 5.4 );
FloatS1D OutArr( 10 );
// Process each 2-nd element
VP.Xpwy( InArr1, 2, InArr2, 2, OutArr, 2, 5 );
        @endcode
        
        @par See Also
        - @ref UTL_MATH::Pow() "MATH.Pow()" - x<sup>y</sup> without array stepping
        
        */
        static void            Xpwy( const FloatS1D& Array1, const UnsignedS& Incr1,
                                     const FloatS1D& Array2, const UnsignedS& Incr2,
                                     FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        /** See @ref Xpwy() */
        static void            Xpwy( const FloatM1D& Array1, const UnsignedS& Incr1,
                                     const FloatM1D& Array2, const UnsignedS& Incr2,
                                     FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

	    /** @} ARITH */
        /** @addtogroup BOUND
        @{
        @ingroup MATHAPIs
        */
        /**
        @par Synopsis
        
        - VP.Abs( Array1, Incr1, Array2, Incr2, Len );
        
        @starttable 
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D\, IntS1D\, IntM1D Array1 }
             @cell{ I }
             @cell{ An array of floating point or integer values }
          @endrow
          @startrow
             @cell{ UnsignedS Incr1 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D\, IntS1D\, IntM1D Array2 }
             @cell{ O }
             @cell{ An array of floating point or integer values\, where results are put }
          @endrow
          @startrow
             @cell{ UnsignedS Incr2 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ UnsignedS Len }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
        @endtable
        
        @par Description
        
        The procedure sets the designated elements of Array2 to the absolute value of selected elements of Array1.
        
        
        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array1 }
             @cell{ Array of input values }
          @endrow
          @startrow
             @cell{ Incr1 }
             @cell{ give the increment by which the array processing steps through Array1 }
          @endrow
          @startrow
             @cell{ Array2 }
             @cell{ An array where puts the results }
          @endrow
          @startrow
             @cell{ Incr2 }
             @cell{ give the increment by which the array processing steps through Array2 }
          @endrow
          @startrow
             @cell{ Len }
             @cell{ the number of elements to process }
          @endrow
        @endtable
        
        @par Restrictions
        
        The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
        
        @par Errors
        
        
        - #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
        than the size of Array1 or Array2. Len, Incr1, Incr2 value must be greater than 0.
        
        @par Examples
        
        @code
FloatS1D InArr1( 10, 3.2 );
FloatS1D OutArr( 10 );
// Process each 2-nd element
VP.Abs( InArr1, 2, OutArr, 2, 5 );
        @endcode
        
        @par See Also
                
        - Neg() - negate the selected values
        - @ref UTL_MATH::Abs() "MATH.Abs()" - Absolute value without array stepping
        
        */
        static void            Abs( const FloatS1D& Array1, const UnsignedS& Incr1,
                                    FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /** See @ref Abs() */
        static void            Abs( const FloatM1D& Array1, const UnsignedS& Incr1,
                                    FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /** See @ref Abs() */
        static void            Abs( const IntS1D& Array1, const UnsignedS& Incr1,
                                    IntS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /** See @ref Abs() */
        static void            Abs( const IntM1D& Array1, const UnsignedS& Incr1,
                                    IntM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

	    /** @} BOUND */
        /** @addtogroup ARITH
        @{
        @ingroup MATHAPIs
        */
        /**
        @par Synopsis
        
        - VP.Neg( Array1, Incr1, Array2, Incr2, Len );
        
        @starttable 
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D\, IntS1D\, IntM1D Array1 }
             @cell{ I }
             @cell{ An array of floating point or integer values }
          @endrow
          @startrow
             @cell{ UnsignedS Incr1 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D\, IntS1D\, IntM1D Array2 }
             @cell{ O }
             @cell{ An array of floating point or integer values\, where results are put }
          @endrow
          @startrow
             @cell{ UnsignedS Incr2 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ UnsignedS Len }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
        @endtable
        
        @par Description
        
        The procedure sets designated elements of Array2 to the negatives of selected elements of Array1.
        
        
        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array1 }
             @cell{ Array of input values }
          @endrow
          @startrow
             @cell{ Incr1 }
             @cell{ give the increment by which the array processing steps through Array1 }
          @endrow
          @startrow
             @cell{ Array2 }
             @cell{ An array where puts the results }
          @endrow
          @startrow
             @cell{ Incr2 }
             @cell{ give the increment by which the array processing steps through Array2 }
          @endrow
          @startrow
             @cell{ Len }
             @cell{ the number of elements to process }
          @endrow
        @endtable
        
        @par Restrictions
        
        The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
        
        @par Errors
        
        
        - #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
        than the size of Array1 or Array2. Len, Incr1, Incr2 value must be greater than 0.
        
        @par Examples
        
        @code
FloatS1D InArr1( 10, 3.2 );
FloatS1D OutArr( 10 );
// Process each 2-nd element
VP.Neg( InArr1, 2, OutArr, 2, 5 );
        @endcode
        
        @par See Also
        
        - Abs() - take the absolute value.
        - @ref Type_Operators "Unary Operators"
        */
        static void            Neg( const FloatS1D& Array1, const UnsignedS& Incr1,
                                    FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /** See @ref Neg() */
        static void            Neg( const FloatM1D& Array1, const UnsignedS& Incr1,
                                    FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /** See @ref Neg() */
        static void            Neg( const IntS1D& Array1, const UnsignedS& Incr1,
                                    IntS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /** See @ref Neg() */
        static void            Neg( const IntM1D& Array1, const UnsignedS& Incr1,
                                    IntM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /**
        @par Synopsis
        
        - VP.Reciprocal( Array1, Incr1, Array2, Incr2, Len );
        
        @starttable 
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D Array1 }
             @cell{ I }
             @cell{ An array of floating point values }
          @endrow
          @startrow
             @cell{ UnsignedS Incr1 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D Array2 }
             @cell{ O }
             @cell{ An array of floating point values\, where results are put }
          @endrow
          @startrow
             @cell{ UnsignedS Incr2 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ UnsignedS Len }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
        @endtable
        
        @par Description
        
        The procedure computes 1/Array1 and puts the result into Array2.
        No checks are performed for division by zero. Zero values in
        Array1 will produce unpredictable results. InverseBound() can be 
        used to prevent values of zero.
        
        
        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array1 }
             @cell{ Array of input values }
          @endrow
          @startrow
             @cell{ Incr1 }
             @cell{ give the increment by which the array processing steps through Array1 }
          @endrow
          @startrow
             @cell{ Array2 }
             @cell{ An array where puts the results }
          @endrow
          @startrow
             @cell{ Incr2 }
             @cell{ give the increment by which the array processing steps through Array2 }
          @endrow
          @startrow
             @cell{ Len }
             @cell{ the number of elements to process }
          @endrow
        @endtable
        
        @par Restrictions
        
        The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
        
        @par Errors
        
        
        - #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
        than the size of Array1 or Array2. Len, Incr1, Incr2 value must be greater than 0.
        
        @par Examples
        
        @code
FloatS1D InArr1( 10, 3.2 );
FloatS1D OutArr( 10 );
// Process each 2-nd element
VP.Reciprocal( InArr1, 2, OutArr, 2, 5 );
        @endcode
        
        @par See Also
        
        - SDiv() - divide a scalar by values of the array.
        - InverseBound() - set the output to the larger of the values of input arrays.
        
        */
        static void            Reciprocal( const FloatS1D& Array1, const UnsignedS& Incr1,
                                           FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /** See @ref Reciprocal() */
        static void            Reciprocal( const FloatM1D& Array1, const UnsignedS& Incr1,
                                           FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /**
        @par Synopsis
        
        - VP.Add( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len );
        
        @starttable 
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D\, IntS1D\, IntM1D\, UnsignedS1D\, UnsignedM1D Array1 }
             @cell{ I }
             @cell{ An array of floating point\, integer or unsigned values }
          @endrow
          @startrow
             @cell{ UnsignedS Incr1 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D\, IntS1D\, IntM1D\, UnsignedS1D\, UnsignedM1D Array2 }
             @cell{ I }
             @cell{ An array of floating point\, integer or unsigned values }
          @endrow
          @startrow
             @cell{ UnsignedS Incr2 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D\, IntS1D\, IntM1D\, UnsignedS1D\, UnsignedM1D Array3 }
             @cell{ O }
             @cell{ An array of floating point\, integer or unsigned values\, where results are put }
          @endrow
          @startrow
             @cell{ UnsignedS Incr3 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ UnsignedS Len }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
        @endtable
        
        @par Description
        
        The procedure adds selected elements of Array1 and Array2, puts the sum in designated elements of Array3.
        
        
        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array1 }
             @cell{ Array of input values }
          @endrow
          @startrow
             @cell{ Incr1 }
             @cell{ give the increment by which the array processing steps through Array1 }
          @endrow
          @startrow
             @cell{ Array2 }
             @cell{ Array of input values }
          @endrow
          @startrow
             @cell{ Incr2 }
             @cell{ give the increment by which the array processing steps through Array2 }
          @endrow
          @startrow
             @cell{ Array3 }
             @cell{ An array where puts the results }
          @endrow
          @startrow
             @cell{ Incr3 }
             @cell{ give the increment by which the array processing steps through Array3 }
          @endrow
          @startrow
             @cell{ Len }
             @cell{ the number of elements to process }
          @endrow
        @endtable
        
        @par Restrictions
        
        The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
        
        @par Errors
        
        
        - #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
        than the size of Array1, Array2 or Array3. Len, Incr1, Incr2,
        Incr3 value must be greater than 0.
        
        @par Examples
        
        @code
FloatS1D InArr1( 10, 3.2 );
FloatS1D InArr2( 10, 5.4 );
FloatS1D OutArr( 10 );
// Process each 2-nd element
VP.Add( InArr1, 2, InArr2, 2, OutArr, 2, 5 );
        @endcode
        
        @par See Also
        
        - Div() - Divides selected elements of the arrays.
        - Sub() - Subtracts selected elements of the arrays.
        - Mul() - Multiplies selected elements of the arrays.
        - @ref Type_Math "Arithmetic Operators"
        */
        static void            Add( const FloatS1D& Array1, const UnsignedS& Incr1,
                                    const FloatS1D& Array2, const UnsignedS& Incr2,
                                    FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        /** See @ref Add() */
        static void            Add( const FloatM1D& Array1, const UnsignedS& Incr1,
                                    const FloatM1D& Array2, const UnsignedS& Incr2,
                                    FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        /** See @ref Add() */
        static void            Add( const IntS1D& Array1, const UnsignedS& Incr1,
                                    const IntS1D& Array2, const UnsignedS& Incr2,
                                    IntS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        /** See @ref Add() */
        static void            Add( const IntM1D& Array1, const UnsignedS& Incr1,
                                    const IntM1D& Array2, const UnsignedS& Incr2,
                                    IntM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        /** See @ref Add() */
        static void            Add( const UnsignedS1D& Array1, const UnsignedS& Incr1,
                                    const UnsignedS1D& Array2, const UnsignedS& Incr2,
                                    UnsignedS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        /** See @ref Add() */
        static void            Add( const UnsignedM1D& Array1, const UnsignedS& Incr1,
                                    const UnsignedM1D& Array2, const UnsignedS& Incr2,
                                    UnsignedM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        /**
        @par Synopsis
        
        - VP.Div( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len );
        
        @starttable 
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D\, IntS1D\, IntM1D\, UnsignedS1D\, UnsignedM1D Array1 }
             @cell{ I }
             @cell{ An array of floating point\, integer or unsigned values }
          @endrow
          @startrow
             @cell{ UnsignedS Incr1 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D\, IntS1D\, IntM1D\, UnsignedS1D\, UnsignedM1D Array2 }
             @cell{ I }
             @cell{ An array of floating point\, integer or unsigned values }
          @endrow
          @startrow
             @cell{ UnsignedS Incr2 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D\, IntS1D\, IntM1D\, UnsignedS1D\, UnsignedM1D Array3 }
             @cell{ O }
             @cell{ An array of floating point\, integer or unsigned values\, where results are put }
          @endrow
          @startrow
             @cell{ UnsignedS Incr3 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ UnsignedS Len }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
        @endtable
        
        @par Description
        
        The procedure sets the designated elements of Array3 to the quotient
        of selected elements of Array1 divided by selected element of Array2.
        
        
        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array1 }
             @cell{ Array of input values }
          @endrow
          @startrow
             @cell{ Incr1 }
             @cell{ give the increment by which the array processing steps through Array1 }
          @endrow
          @startrow
             @cell{ Array2 }
             @cell{ Array of input values }
          @endrow
          @startrow
             @cell{ Incr2 }
             @cell{ give the increment by which the array processing steps through Array2 }
          @endrow
          @startrow
             @cell{ Array3 }
             @cell{ An array where puts the results }
          @endrow
          @startrow
             @cell{ Incr3 }
             @cell{ give the increment by which the array processing steps through Array3 }
          @endrow
          @startrow
             @cell{ Len }
             @cell{ the number of elements to process }
          @endrow
        @endtable
        
        @par Restrictions
        
        The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
        
        @par Errors
        
        
        - #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
        than the size of Array1, Array2 or Array3. Len, Incr1, Incr2,
        Incr3 value must be greater than 0.
        
        @par Examples
        
        @code
FloatS1D InArr1( 10, 3.2 );
FloatS1D InArr2( 10, 5.4 );
FloatS1D OutArr( 10 );
// Process each 2-nd element
VP.Div( InArr1, 2, InArr2, 2, OutArr, 2, 5 );
        @endcode
        
        @par See Also
        
        - Add() - Adds selected elements of the arrays.
        - Sub() - Subtracts selected elements of the arrays.
        - Mul() - Multiplies selected elements of the arrays.
        - @ref Type_Math "Arithmetic Operators"
        */
        static void            Div( const FloatS1D& Array1, const UnsignedS& Incr1,
                                    const FloatS1D& Array2, const UnsignedS& Incr2,
                                    FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        /** See @ref Div() */
        static void            Div( const FloatM1D& Array1, const UnsignedS& Incr1,
                                    const FloatM1D& Array2, const UnsignedS& Incr2,
                                    FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        /** See @ref Div() */
        static void            Div( const IntS1D& Array1, const UnsignedS& Incr1,
                                    const IntS1D& Array2, const UnsignedS& Incr2,
                                    IntS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        /** See @ref Div() */
        static void            Div( const IntM1D& Array1, const UnsignedS& Incr1,
                                    const IntM1D& Array2, const UnsignedS& Incr2,
                                    IntM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        /** See @ref Div() */
        static void            Div( const UnsignedS1D& Array1, const UnsignedS& Incr1,
                                    const UnsignedS1D& Array2, const UnsignedS& Incr2,
                                    UnsignedS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        /** See @ref Div() */
        static void            Div( const UnsignedM1D& Array1, const UnsignedS& Incr1,
                                    const UnsignedM1D& Array2, const UnsignedS& Incr2,
                                    UnsignedM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        /**
        @par Synopsis
        
        - VP.Mul( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len );
        
        @starttable 
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D\, IntS1D\, IntM1D\, UnsignedS1D\, UnsignedM1D Array1 }
             @cell{ I }
             @cell{ An array of floating point\, integer or unsigned values }
          @endrow
          @startrow
             @cell{ UnsignedS Incr1 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D\, IntS1D\, IntM1D\, UnsignedS1D\, UnsignedM1D Array2 }
             @cell{ I }
             @cell{ An array of floating point\, integer or unsigned values }
          @endrow
          @startrow
             @cell{ UnsignedS Incr2 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D\, IntS1D\, IntM1D\, UnsignedS1D\, UnsignedM1D Array3 }
             @cell{ O }
             @cell{ An array of floating point\, integer or unsigned values\, where results are put }
          @endrow
          @startrow
             @cell{ UnsignedS Incr3 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ UnsignedS Len }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
        @endtable
        
        @par Description
        
        The procedure multiplies selected elements of Array1 by selected
        elements of Array2 and puts the results in designated elements of Array3.
        
        
        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array1 }
             @cell{ Array of input values }
          @endrow
          @startrow
             @cell{ Incr1 }
             @cell{ give the increment by which the array processing steps through Array1 }
          @endrow
          @startrow
             @cell{ Array2 }
             @cell{ Array of input values }
          @endrow
          @startrow
             @cell{ Incr2 }
             @cell{ give the increment by which the array processing steps through Array2 }
          @endrow
          @startrow
             @cell{ Array3 }
             @cell{ An array where puts the results }
          @endrow
          @startrow
             @cell{ Incr3 }
             @cell{ give the increment by which the array processing steps through Array3 }
          @endrow
          @startrow
             @cell{ Len }
             @cell{ the number of elements to process }
          @endrow
        @endtable
        
        @par Restrictions
        
        The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
        
        @par Errors
        
        
        - #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
        than the size of Array1, Array2 or Array3. Len, Incr1, Incr2,
        Incr3 value must be greater than 0.
        
        @par Examples
        
        @code
FloatS1D InArr1( 10, 3.2 );
FloatS1D InArr2( 10, 5.4 );
FloatS1D OutArr( 10 );
// Process each 2-nd element
VP.Mul( InArr1, 2, InArr2, 2, OutArr, 2, 5 );
        @endcode
        
        @par See Also
        
        - Add() - Adds selected elements of the arrays.
        - Div() - Divides selected elements of the arrays.
        - Sub() - Subtracts selected elements of the arrays.
        - @ref Type_Math "Arithmetic Operators"
        */
        static void            Mul( const FloatS1D& Array1, const UnsignedS& Incr1,
                                    const FloatS1D& Array2, const UnsignedS& Incr2,
                                    FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        /** See @ref Mul() */
        static void            Mul( const FloatM1D& Array1, const UnsignedS& Incr1,
                                    const FloatM1D& Array2, const UnsignedS& Incr2,
                                    FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        /** See @ref Mul() */
        static void            Mul( const IntS1D& Array1, const UnsignedS& Incr1,
                                    const IntS1D& Array2, const UnsignedS& Incr2,
                                    IntS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        /** See @ref Mul() */
        static void            Mul( const IntM1D& Array1, const UnsignedS& Incr1,
                                    const IntM1D& Array2, const UnsignedS& Incr2,
                                    IntM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        /** See @ref Mul() */
        static void            Mul( const UnsignedS1D& Array1, const UnsignedS& Incr1,
                                    const UnsignedS1D& Array2, const UnsignedS& Incr2,
                                    UnsignedS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        /** See @ref Mul() */
        static void            Mul( const UnsignedM1D& Array1, const UnsignedS& Incr1,
                                    const UnsignedM1D& Array2, const UnsignedS& Incr2,
                                    UnsignedM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        /**
        @par Synopsis
        
        - VP.Sub( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len );
        
        @starttable 
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D\, IntS1D\, IntM1D\, UnsignedS1D\, UnsignedM1D Array1 }
             @cell{ I }
             @cell{ An array of floating point\, integer or unsigned values }
          @endrow
          @startrow
             @cell{ UnsignedS Incr1 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D\, IntS1D\, IntM1D\, UnsignedS1D\, UnsignedM1D Array2 }
             @cell{ I }
             @cell{ An array of floating point\, integer or unsigned values }
          @endrow
          @startrow
             @cell{ UnsignedS Incr2 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D\, IntS1D\, IntM1D\, UnsignedS1D\, UnsignedM1D Array3 }
             @cell{ O }
             @cell{ An array of floating point\, integer or unsigned values\, where results are put }
          @endrow
          @startrow
             @cell{ UnsignedS Incr3 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ UnsignedS Len }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
        @endtable
        
        @par Description
        
        The procedure subtracts selected elements of Array2 from selected
        elements of Array1 and puts the results in designated elements of Array3.
        
        
        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array1 }
             @cell{ Array of input values }
          @endrow
          @startrow
             @cell{ Incr1 }
             @cell{ give the increment by which the array processing steps through Array1 }
          @endrow
          @startrow
             @cell{ Array2 }
             @cell{ Array of input values }
          @endrow
          @startrow
             @cell{ Incr2 }
             @cell{ give the increment by which the array processing steps through Array2 }
          @endrow
          @startrow
             @cell{ Array3 }
             @cell{ An array where puts the results }
          @endrow
          @startrow
             @cell{ Incr3 }
             @cell{ give the increment by which the array processing steps through Array3 }
          @endrow
          @startrow
             @cell{ Len }
             @cell{ the number of elements to process }
          @endrow
        @endtable
        
        @par Restrictions
        
        The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
        
        @par Errors
        
        
        - #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
        than the size of Array1, Array2 or Array3. Len, Incr1, Incr2,
        Incr3 value must be greater than 0.
        
        @par Examples
        
        @code
FloatS1D InArr1( 10, 3.2 );
FloatS1D InArr2( 10, 5.4 );
FloatS1D OutArr( 10 );
// Process each 2-nd element
VP.Sub( InArr1, 2, InArr2, 2, OutArr, 2, 5 );
        @endcode
        
        @par See Also
        
        - Add() - Adds selected elements of the arrays.
        - Div() - Divides selected elements of the arrays.
        - Mul() - Multiplies selected elements of the arrays.
        - @ref Type_Math "Arithmetic Operators"
        */
        static void            Sub( const FloatS1D& Array1, const UnsignedS& Incr1,
                                    const FloatS1D& Array2, const UnsignedS& Incr2,
                                    FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        /** See @ref Sub() */
        static void            Sub( const FloatM1D& Array1, const UnsignedS& Incr1,
                                    const FloatM1D& Array2, const UnsignedS& Incr2,
                                    FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        /** See @ref Sub() */
        static void            Sub( const IntS1D& Array1, const UnsignedS& Incr1,
                                    const IntS1D& Array2, const UnsignedS& Incr2,
                                    IntS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        /** See @ref Sub() */
        static void            Sub( const IntM1D& Array1, const UnsignedS& Incr1,
                                    const IntM1D& Array2, const UnsignedS& Incr2,
                                    IntM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        /** See @ref Sub() */
        static void            Sub( const UnsignedS1D& Array1, const UnsignedS& Incr1,
                                    const UnsignedS1D& Array2, const UnsignedS& Incr2,
                                    UnsignedS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        /** See @ref Sub() */
        static void            Sub( const UnsignedM1D& Array1, const UnsignedS& Incr1,
                                    const UnsignedM1D& Array2, const UnsignedS& Incr2,
                                    UnsignedM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );


        /**
        @par Synopsis
        
        - VP.SAdd( Scl, Array1, Incr1, Array2, Incr2, Len );
        
        @starttable 
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS\, FloatM\, IntS\, IntM\, UnsignedS\, UnsignedM Scl }
             @cell{ I }
             @cell{ A scalar value }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D\, IntS1D\, IntM1D\, UnsignedS1D\, UnsignedM1D Array1 }
             @cell{ I }
             @cell{ An array of floating point\, integer or unsigned values }
          @endrow
          @startrow
             @cell{ UnsignedS Incr1 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D\, IntS1D\, IntM1D\, UnsignedS1D\, UnsignedM1D Array2 }
             @cell{ O }
             @cell{ An array of floating point\, integer or unsigned values\, where results are put }
          @endrow
          @startrow
             @cell{ UnsignedS Incr2 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ UnsignedS Len }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
        @endtable
        
        @par Description
        
        The procedure sets designated elements of Array2 to the value Scl plus the selected value of Array1.
        
        
        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Scl }
             @cell{ A scalar value }
          @endrow
          @startrow
             @cell{ Array1 }
             @cell{ Array of input values }
          @endrow
          @startrow
             @cell{ Incr1 }
             @cell{ give the increment by which the array processing steps through Array1 }
          @endrow
          @startrow
             @cell{ Array2 }
             @cell{ An array where puts the results }
          @endrow
          @startrow
             @cell{ Incr2 }
             @cell{ give the increment by which the array processing steps through Array2 }
          @endrow
          @startrow
             @cell{ Len }
             @cell{ the number of elements to process }
          @endrow
        @endtable
        
        @par Restrictions
        
        The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
        
        @par Errors
        
        
        - #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
        than the size of Array1 or Array2. Len, Incr1, Incr2 value must be greater than 0.
        
        @par Examples
        
        @code
FloatS Scl = 2;
FloatS1D InArr1( 10, 3.2 );
FloatS1D OutArr( 10 );
// Process each 2-nd element
VP.SAdd( Scl, InArr1, 2, OutArr, 2, 5 );
        @endcode
        
        @par See Also
        
        - SMul() - Multiplies scalar value and selected elements of the array.
        - SDiv() - Divides scalar value and selected elements of the array.
        - @ref Type_Math "Arithmetic Operators"
        */
        static void            SAdd( const FloatS& Scl, const FloatS1D& Array1, const UnsignedS& Incr1,
                                     FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /** See @ref SAdd() */
        static void            SAdd( const FloatM& Scl, const FloatM1D& Array1, const UnsignedS& Incr1,
                                     FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /** See @ref SAdd() */
        static void            SAdd( const IntS& Scl, const IntS1D& Array1, const UnsignedS& Incr1,
                                     IntS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /** See @ref SAdd() */
        static void            SAdd( const IntM& Scl, const IntM1D& Array1, const UnsignedS& Incr1,
                                     IntM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /** See @ref SAdd() */
        static void            SAdd( const UnsignedS& Scl, const UnsignedS1D& Array1, const UnsignedS& Incr1,
                                     UnsignedS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /** See @ref SAdd() */
        static void            SAdd( const UnsignedM& Scl, const UnsignedM1D& Array1, const UnsignedS& Incr1,
                                     UnsignedM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /**
        @par Synopsis
        
        - VP.SDiv( Scl, Array1, Incr1, Array2, Incr2, Len );
        
        @starttable 
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS\, FloatM\, IntS\, IntM\, UnsignedS\, UnsignedM Scl }
             @cell{ I }
             @cell{ A scalar value }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D\, IntS1D\, IntM1D\, UnsignedS1D\, UnsignedM1D Array1 }
             @cell{ I }
             @cell{ An array of floating point\, integer or unsigned values }
          @endrow
          @startrow
             @cell{ UnsignedS Incr1 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D\, IntS1D\, IntM1D\, UnsignedS1D\, UnsignedM1D Array2 }
             @cell{ O }
             @cell{ An array of floating point\, integer or unsigned values\, where results are put }
          @endrow
          @startrow
             @cell{ UnsignedS Incr2 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ UnsignedS Len }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
        @endtable
        
        @par Description
        
        The procedure divides the scalar by each specified element in
        Array1, storing the results in the specified elements of Array2.
        No checks are performed for division by zero.
        
        
        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Scl }
             @cell{ A scalar value }
          @endrow
          @startrow
             @cell{ Array1 }
             @cell{ Array of input values }
          @endrow
          @startrow
             @cell{ Incr1 }
             @cell{ give the increment by which the array processing steps through Array1 }
          @endrow
          @startrow
             @cell{ Array2 }
             @cell{ An array where puts the results }
          @endrow
          @startrow
             @cell{ Incr2 }
             @cell{ give the increment by which the array processing steps through Array2 }
          @endrow
          @startrow
             @cell{ Len }
             @cell{ the number of elements to process }
          @endrow
        @endtable
        
        @par Restrictions
        
        The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
        
        @par Errors
        
        
        - #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
        than the size of Array1 or Array2. Len, Incr1, Incr2 value must be greater than 0.
        
        @par Examples
        
        @code
FloatS Scl = 2;
FloatS1D InArr1( 10, 3.2 );
FloatS1D OutArr( 10 );
// Process each 2-nd element
VP.SDiv( Scl, InArr1, 2, OutArr, 2, 5 );
        @endcode
        
        @par See Also
        
        - SAdd() - Adds scalar value and selected elements of the array.
        - SMul() - Multiplies scalar value and selected elements of the array.
        - Reciprocal() - 1.0/array
        - @ref Type_Math "Arithmetic Operators"
        */
        static void            SDiv( const FloatS& Scl, const FloatS1D& Array1, const UnsignedS& Incr1,
                                     FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /** See @ref SDiv() */
        static void            SDiv( const FloatM& Scl, const FloatM1D& Array1, const UnsignedS& Incr1,
                                     FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /** See @ref SDiv() */
        static void            SDiv( const IntS& Scl, const IntS1D& Array1, const UnsignedS& Incr1,
                                     IntS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /** See @ref SDiv() */
        static void            SDiv( const IntM& Scl, const IntM1D& Array1, const UnsignedS& Incr1,
                                     IntM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /** See @ref SDiv() */
        static void            SDiv( const UnsignedS& Scl, const UnsignedS1D& Array1, const UnsignedS& Incr1,
                                     UnsignedS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /** See @ref SDiv() */
        static void            SDiv( const UnsignedM& Scl, const UnsignedM1D& Array1, const UnsignedS& Incr1,
                                     UnsignedM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /**
        @par Synopsis
        
        - VP.SMul( Scl, Array1, Incr1, Array2, Incr2, Len );
        
        @starttable 
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS\, FloatM\, IntS\, IntM\, UnsignedS\, UnsignedM Scl }
             @cell{ I }
             @cell{ A scalar value }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D\, IntS1D\, IntM1D\, UnsignedS1D\, UnsignedM1D Array1 }
             @cell{ I }
             @cell{ An array of floating point\, integer or unsigned values }
          @endrow
          @startrow
             @cell{ UnsignedS Incr1 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D\, IntS1D\, IntM1D\, UnsignedS1D\, UnsignedM1D Array2 }
             @cell{ O }
             @cell{ An array of floating point\, integer or unsigned values\, where results are put }
          @endrow
          @startrow
             @cell{ UnsignedS Incr2 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ UnsignedS Len }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
        @endtable
        
        @par Description
        
        The procedure sets selected elements of Array2 to the value Scl times the selected value of Array1.
        
        
        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Scl }
             @cell{ A scalar value }
          @endrow
          @startrow
             @cell{ Array1 }
             @cell{ Array of input values }
          @endrow
          @startrow
             @cell{ Incr1 }
             @cell{ give the increment by which the array processing steps through Array1 }
          @endrow
          @startrow
             @cell{ Array2 }
             @cell{ An array where puts the results }
          @endrow
          @startrow
             @cell{ Incr2 }
             @cell{ give the increment by which the array processing steps through Array2 }
          @endrow
          @startrow
             @cell{ Len }
             @cell{ the number of elements to process }
          @endrow
        @endtable
        
        @par Restrictions
        
        The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
        
        @par Errors
        
        
        - #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
        than the size of Array1 or Array2. Len, Incr1, Incr2 value must be greater than 0.
        
        @par Examples
        
        @code
FloatS Scl = 2;
FloatS1D InArr1( 10, 3.2 );
FloatS1D OutArr( 10 );
// Process each 2-nd element
VP.SMul( Scl, InArr1, 2, OutArr, 2, 5 );
        @endcode
        
        @par See Also
        
        - SAdd() - Adds scalar value and selected elements of the array.
        - SDiv() - Divides scalar value and selected elements of the array.
        - @ref Type_Math "Arithmetic Operators"
        */
        static void            SMul( const FloatS& Scl, const FloatS1D& Array1, const UnsignedS& Incr1,
                                     FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /** See @ref SMul() */
        static void            SMul( const FloatM& Scl, const FloatM1D& Array1, const UnsignedS& Incr1,
                                     FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /** See @ref SMul() */
        static void            SMul( const IntS& Scl, const IntS1D& Array1, const UnsignedS& Incr1,
                                     IntS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /** See @ref SMul() */
        static void            SMul( const IntM& Scl, const IntM1D& Array1, const UnsignedS& Incr1,
                                     IntM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /** See @ref SMul() */
        static void            SMul( const UnsignedS& Scl, const UnsignedS1D& Array1, const UnsignedS& Incr1,
                                     UnsignedS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /** See @ref SMul() */
        static void            SMul( const UnsignedM& Scl, const UnsignedM1D& Array1, const UnsignedS& Incr1,
                                     UnsignedM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /**
        @par Synopsis
        
        - Scl = VP.Dot( Array1, Incr1, Array2, Incr2, Len );
        
        @starttable 
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D\, IntS1D\, IntM1D\, UnsignedS1D\, UnsignedM1D Array1 }
             @cell{ I }
             @cell{ An array of floating point\, integer or unsigned values }
          @endrow
          @startrow
             @cell{ UnsignedS Incr1 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D\, IntS1D\, IntM1D\, UnsignedS1D\, UnsignedM1D Array2 }
             @cell{ I }
             @cell{ An array of floating point\, integer or unsigned values\, where results are put }
          @endrow
          @startrow
             @cell{ UnsignedS Incr2 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ UnsignedS Len }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS\, FloatM\, IntS\, IntM\, UnsignedS\, UnsignedM Scl }
             @cell{ O }
             @cell{ A scalar value }
          @endrow
        @endtable
        
        @par Description
        
        The procedure calculates the dot product of the two incremented
        arrays and returns the result as a scalar value. The calculation
        performed is an element-by-element multiplication of the two
        arrays according to the specified increments, and then the products
        are added to produce the final scalar result.
        
        
        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array1 }
             @cell{ Array of input values }
          @endrow
          @startrow
             @cell{ Incr1 }
             @cell{ give the increment by which the array processing steps through Array1 }
          @endrow
          @startrow
             @cell{ Array2 }
             @cell{ An array where puts the results }
          @endrow
          @startrow
             @cell{ Incr2 }
             @cell{ give the increment by which the array processing steps through Array2 }
          @endrow
          @startrow
             @cell{ Len }
             @cell{ the number of elements to process }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A scalar value }
          @endrow
        @endtable
        
        @par Restrictions
        
        The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
        
        @par Errors
        
        
        - #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
        than the size of Array1 or Array2. Len, Incr1, Incr2 value must be greater than 0.
        
        @par Examples
        
        @code
FloatS1D InArr1( 10, 3.2 );
FloatS1D InArr2( 10, 7.6 );
// Process each 2-nd element
FloatS Scl = VP.Dot( InArr1, 2, InArr2, 2, 5 );
        @endcode
        
        */
        static FloatS          Dot( const FloatS1D& Array1, const UnsignedS& Incr1,
                                    const FloatS1D& Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /** See @ref Dot() */
        static FloatM          Dot( const FloatM1D& Array1, const UnsignedS& Incr1,
                                    const FloatM1D& Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /** See @ref Dot() */
        static IntS            Dot( const IntS1D& Array1, const UnsignedS& Incr1,
                                    const IntS1D& Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /** See @ref Dot() */
        static IntM            Dot( const IntM1D& Array1, const UnsignedS& Incr1,
                                    const IntM1D& Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /** See @ref Dot() */
        static UnsignedS       Dot( const UnsignedS1D& Array1, const UnsignedS& Incr1,
                                    const UnsignedS1D& Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /** See @ref Dot() */
        static UnsignedM       Dot( const UnsignedM1D& Array1, const UnsignedS& Incr1,
                                    const UnsignedM1D& Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /**
        @par Synopsis
        
        - Scl = VP.Sigma( Array1, Incr1, Len );
        
        @starttable 
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D\, IntS1D\, IntM1D\, UnsignedS1D\, UnsignedM1D Array1 }
             @cell{ I }
             @cell{ An array of floating point\, integer or unsigned values }
          @endrow
          @startrow
             @cell{ UnsignedS Incr1 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ UnsignedS Len }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS\, FloatM\, IntS\, IntM\, UnsignedS\, UnsignedM Scl }
             @cell{ O }
             @cell{ A scalar value }
          @endrow
        @endtable
        
        @par Description
        
        The procedure computes the standard deviation of the Array1 and returns it as a scalar value.
        
        
        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array1 }
             @cell{ Array of input values }
          @endrow
          @startrow
             @cell{ Incr1 }
             @cell{ give the increment by which the array processing steps through Array1 }
          @endrow
          @startrow
             @cell{ Len }
             @cell{ the number of elements to process }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A scalar value }
          @endrow
        @endtable
        
        @par Restrictions
        
        The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
        
        @par Errors
        
        
        - #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
        than the size of Array1. Len, Incr1 value must be greater than 0.
        
        @par Examples
        
        @code
FloatS1D InArr1( 10, 3.2 );
// Process each 2-nd element
FloatS Scl = VP.Sigma( InArr1, 2, 5 );
        @endcode
                
        @sa
        - @ref UTL_MATH::Sigma() "MATH.Sigma()" - Sigma without array stepping
        
        */
        static FloatS          Sigma( const FloatS1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len );

        /** See @ref Sigma() */
        static FloatM          Sigma( const FloatM1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len );

        /** See @ref Sigma() */
        static IntS            Sigma( const IntS1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len );

        /** See @ref Sigma() */
        static IntM            Sigma( const IntM1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len );

        /** See @ref Sigma() */
        static UnsignedS       Sigma( const UnsignedS1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len );

        /** See @ref Sigma() */
        static UnsignedM       Sigma( const UnsignedM1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len );

        /**
        @par Synopsis
        
        - Scl = VP.Sum( Array1, Incr1, Len );
        
        @starttable 
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D\, IntS1D\, IntM1D\, UnsignedS1D\, UnsignedM1D Array1 }
             @cell{ I }
             @cell{ An array of floating point\, integer or unsigned values }
          @endrow
          @startrow
             @cell{ UnsignedS Incr1 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ UnsignedS Len }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS\, FloatM\, IntS\, IntM\, UnsignedS\, UnsignedM Scl }
             @cell{ O }
             @cell{ A scalar value }
          @endrow
        @endtable
        
        @par Description
        
        The procedure computes the sum of the selected elements of Array1 and returns it as a scalar value.
        
        
        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array1 }
             @cell{ Array of input values }
          @endrow
          @startrow
             @cell{ Incr1 }
             @cell{ give the increment by which the array processing steps through Array1 }
          @endrow
          @startrow
             @cell{ Len }
             @cell{ the number of elements to process }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A scalar value }
          @endrow
        @endtable
        
        @par Restrictions
        
        The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
        
        @par Errors
        
        
        - #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
        than the size of Array1. Len, Incr1 value must be greater than 0.
        
        @par Examples
        
        @code
FloatS1D InArr1( 10, 3.2 );
// Process each 2-nd element
FloatS Scl = VP.Sum( InArr1, 2, 5 );
        @endcode
        
        @par See Also
        
        - @ref UTL_MATH::Sum() "MATH.Sum()" - Sum without array stepping
        - Sumsq() - Calculates sum of squares of selected elements of the array.
        */
        static FloatS          Sum( const FloatS1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len );

        /** See @ref Sum() */
        static FloatM          Sum( const FloatM1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len );

        /** See @ref Sum() */
        static IntS            Sum( const IntS1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len );

        /** See @ref Sum() */
        static IntM            Sum( const IntM1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len );

        /** See @ref Sum() */
        static UnsignedS       Sum( const UnsignedS1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len );

        /** See @ref Sum() */
        static UnsignedM       Sum( const UnsignedM1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len );

        /**
        @par Synopsis
        
        - Scl = VP.Sumsq( Array1, Incr1, Len );
        
        @starttable 
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D\, IntS1D\, IntM1D\, UnsignedS1D\, UnsignedM1D Array1 }
             @cell{ I }
             @cell{ An array of floating point\, integer or unsigned values }
          @endrow
          @startrow
             @cell{ UnsignedS Incr1 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ UnsignedS Len }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS\, FloatM\, IntS\, IntM\, UnsignedS\, UnsignedM Scl }
             @cell{ O }
             @cell{ A scalar value }
          @endrow
        @endtable
        
        @par Description
        
        The procedure computes the sum of the squared selected elements of Array1 and returns it as a scalar value.
        
        
        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array1 }
             @cell{ Array of input values }
          @endrow
          @startrow
             @cell{ Incr1 }
             @cell{ give the increment by which the array processing steps through Array1 }
          @endrow
          @startrow
             @cell{ Len }
             @cell{ the number of elements to process }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A scalar value }
          @endrow
        @endtable
        
        @par Restrictions
        
        The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
        
        @par Errors
        
        
        - #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
        than the size of Array1. Len, Incr1 value must be greater than 0.
        
        @par Examples
        
        @code
FloatS1D InArr1( 10, 3.2 );
// Process each 2-nd element
FloatS Scl = VP.Sumsq( InArr1, 2, 5 );
        @endcode
        
        @par See Also
        
        - @ref UTL_MATH::SumOfSquares() "MATH.SumOfSquares()" - Sum of squares without array stepping
        - Sum() - Calculates sum of selected elements of the array.
        */
        static FloatS          Sumsq( const FloatS1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len );

        /** See @ref Sumsq() */
        static FloatM          Sumsq( const FloatM1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len );

        /** See @ref Sumsq() */
        static IntS            Sumsq( const IntS1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len );

        /** See @ref Sumsq() */
        static IntM            Sumsq( const IntM1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len );

        /** See @ref Sumsq() */
        static UnsignedS       Sumsq( const UnsignedS1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len );

        /** See @ref Sumsq() */
        static UnsignedM       Sumsq( const UnsignedM1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len );

        /**
        @par Synopsis
        
        - VP.Npolynomial( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len );
        
        @starttable 
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D Array1 }
             @cell{ I }
             @cell{ An array of floating point values }
          @endrow
          @startrow
             @cell{ UnsignedS Incr1 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D CoeffArray2 }
             @cell{ I }
             @cell{ An array of floating point values }
          @endrow
          @startrow
             @cell{ UnsignedS Incr2 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D Array3 }
             @cell{ O }
             @cell{ An array of floating point values\, where results are put }
          @endrow
          @startrow
             @cell{ UnsignedS Incr3 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ UnsignedS Len }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ UnsignedS Iorder }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
        @endtable
        
        @par Description
        
        The procedure computes an element-by-element polynomial Array3
        of order Iorder. It uses Array1 as its argument, and uses the
        first Iorder+1 elements of CoeffArray2 as its coefficients.
        The highest coefficients are first. Values in the coefficient
        array past element Iorder+1 are ignored.
        
        
        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array1 }
             @cell{ Array of input values }
          @endrow
          @startrow
             @cell{ Incr1 }
             @cell{ give the increment by which the array processing steps through Array1 }
          @endrow
          @startrow
             @cell{ CoeffArray2 }
             @cell{ Array of input values }
          @endrow
          @startrow
             @cell{ Incr2 }
             @cell{ give the increment by which the array processing steps through Array2 }
          @endrow
          @startrow
             @cell{ Array3 }
             @cell{ An array where puts the results }
          @endrow
          @startrow
             @cell{ Incr3 }
             @cell{ give the increment by which the array processing steps through Array3 }
          @endrow
          @startrow
             @cell{ Len }
             @cell{ the number of elements to process }
          @endrow
          @startrow
             @cell{ Iorder }
             @cell{ the number of CoeffArray2 elements to process }
          @endrow
        @endtable
        
        @par Restrictions
        
        The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
        
        @par Errors
        
        
        - #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
        than the size of Array1, CoeffArray2 or Array3. Len, Incr1,
        Incr2, Incr3, Iorder value must be greater than 0.
        
        @par Examples
        
        @code
For example, if iorder = 3 and coeff_array2 has the values 4,5,6,7,
then the polynomial 4x3 + 5x2 + 6x + 7 will be evaluated for each
value (as x) from Array1, and the result placed in Array3.
FloatS1D InArr1( 10, 3.2 );
FloatS1D CoArr2( 10, 5.4 );
FloatS1D OutArr( 10 );
// Process each 2-nd element
VP.Npolynomial( InArr1, 2, CoArr2, 2, OutArr, 2, 5, 3 );
        @endcode
        
        */
        static void            Npolynomial( const FloatS1D& Array1, const UnsignedS& Incr1,
                                            const FloatS1D& CoeffArray2, const UnsignedS& Incr2,
                                            FloatS1DRef Array3, const UnsignedS& Incr3, 
                                            const UnsignedS& Len, const UnsignedS& Iorder );

        /** See @ref Npolynomial() */
        static void            Npolynomial( const FloatM1D& Array1, const UnsignedS& Incr1,
                                            const FloatM1D& CoeffArray2, const UnsignedS& Incr2,
                                            FloatM1DRef Array3, const UnsignedS& Incr3, 
                                            const UnsignedS& Len, const UnsignedS& Iorder );

        /** @} ARITH */
        
        /** @addtogroup COMPLEX Complex Math
        @{
        @ingroup MATHAPIs
        */
        /**
        @par Synopsis
        
        - VP.ComplexMultiply( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len );
        
        @starttable 
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatS2D\, FloatM1D\, FloatM2D Array1 }
             @cell{ I }
             @cell{ An array of floating point values }
          @endrow
          @startrow
             @cell{ UnsignedS Incr1 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatS2D\, FloatM1D\, FloatM2D Array2 }
             @cell{ I }
             @cell{ An array of floating point values }
          @endrow
          @startrow
             @cell{ UnsignedS Incr2 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatS2D\, FloatM1D\, FloatM2D Array3 }
             @cell{ O }
             @cell{ An array of floating point values\, where results are put }
          @endrow
          @startrow
             @cell{ UnsignedS Incr3 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ UnsignedS Len }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
        @endtable
        
        @par Description
        
        The procedure multiplies the complex vector element pairs of
        Array1 by the complex element pairs of Array2, placing the complex
        result pair of elements into complex array
        
        Array3.
        
        
        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array1 }
             @cell{ One dimensional array with Real = Array[index + 0]
                    Imaginary = Array[index + 1] or a two-dimensional
                    array with Real = Array[index\, 1] Imaginary = Array[index\, 2] }
          @endrow
          @startrow
             @cell{ Incr1 }
             @cell{ The number of complex data pairs (real\, imaginary) to increment through Array1 }
          @endrow
          @startrow
             @cell{ Array2 }
             @cell{ One dimensional array with Real = Array[index + 0]
                    Imaginary = Array[index + 1] or a two-dimensional
                    array with Real = Array[index\, 1] Imaginary = Array[index\, 2] }
          @endrow
          @startrow
             @cell{ Incr2 }
             @cell{ The number of complex data pairs (real\, imaginary) to increment through Array2 }
          @endrow
          @startrow
             @cell{ Array3 }
             @cell{ One dimensional array with Real = Array[index + 0]
                    Imaginary = Array[index + 1] or a two-dimensional
                    array with Real = Array[index\, 1] Imaginary = Array[index\, 2] }
          @endrow
          @startrow
             @cell{ Incr3 }
             @cell{ The number of complex data pairs (real\, imaginary) to increment through Array3 }
          @endrow
          @startrow
             @cell{ Len }
             @cell{ The number of complex data pairs (real\, imaginary) to process. }
          @endrow
        @endtable
        
        @par Restrictions
        
        The expression ((Len-1)*Incr<i>N</i>+1)*2 gives the value of the last
        array index that is used by the accessing one dimensional Array<i>N</i>
        and must be less than the size of Array<i>N</i>. The expression (Len-1)*Incr<i>N</i>+1
        correspondingly gives that value for two dimensional Array<i>N</i> usage.
        
        @par Errors
        
        
        - #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
        than the size of Array1, Array2 or Array3. Len, Incr1, Incr2,
        Incr3 value must be greater than 0.
        
        @par Examples
        
        @code
FloatS1D InArr1( 10, 3.2 );
FloatS1D InArr2( 10, 5.4 );
FloatS1D OutArr( 10 );
// Process each 2-nd element
VP.ComplexMultiply( InArr1, 2, InArr2, 2, OutArr, 2, 5 );
        @endcode
        
        @par See Also
        
        - @ref UTL_MATH::ComplexMultiply() "MATH.ComplexMultiply()" - Complex Multiply without array stepping
        - ComplexDivide() - Divides complex vector pairs of selected elements of the arrays.
        */
        static void            ComplexMultiply( const FloatS1D& Array1, const UnsignedS& Incr1,
                                     const FloatS1D& Array2, const UnsignedS& Incr2,
                                     FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        /** See @ref ComplexMultiply() */
        static void            ComplexMultiply( const FloatM1D& Array1, const UnsignedS& Incr1,
                                     const FloatM1D& Array2, const UnsignedS& Incr2,
                                     FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        /** See @ref ComplexMultiply() */
        static void            ComplexMultiply( const FloatS2D& Array1, const UnsignedS& Incr1,
                                     const FloatS2D& Array2, const UnsignedS& Incr2,
                                     FloatS2DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        /** See @ref ComplexMultiply() */
        static void            ComplexMultiply( const FloatM2D& Array1, const UnsignedS& Incr1,
                                     const FloatM2D& Array2, const UnsignedS& Incr2,
                                     FloatM2DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        /**
        @par Synopsis
        
        - VP.ComplexDivide( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len );
        
        @starttable 
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatS2D\, FloatM1D\, FloatM2D Array1 }
             @cell{ I }
             @cell{ An array of floating point values }
          @endrow
          @startrow
             @cell{ UnsignedS Incr1 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatS2D\, FloatM1D\, FloatM2D Array2 }
             @cell{ I }
             @cell{ An array of floating point values }
          @endrow
          @startrow
             @cell{ UnsignedS Incr2 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatS2D\, FloatM1D\, FloatM2D Array3 }
             @cell{ O }
             @cell{ An array of floating point values\, where results are put }
          @endrow
          @startrow
             @cell{ UnsignedS Incr3 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ UnsignedS Len }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
        @endtable
        
        @par Description
        
        The procedure divides the complex vector element pairs of Array1
        by the complex element pairs of Array2, placing the complex
        result pair of elements into complex array Array3. No checks
        are performed for division by zero.
        
        
        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array1 }
             @cell{ One dimensional array with Real = Array[index + 0]
                    Imaginary = Array[index + 1] or a two-dimensional
                    array with Real = Array[index\, 1] Imaginary = Array[index\, 2] }
          @endrow
          @startrow
             @cell{ Incr1 }
             @cell{ The number of complex data pairs (real\, imaginary) to increment through Array1 }
          @endrow
          @startrow
             @cell{ Array2 }
             @cell{ One dimensional array with Real = Array[index + 0]
                    Imaginary = Array[index + 1] or a two-dimensional
                    array with Real = Array[index\, 1] Imaginary = Array[index\, 2] }
          @endrow
          @startrow
             @cell{ Incr2 }
             @cell{ The number of complex data pairs (real\, imaginary) to increment through Array2 }
          @endrow
          @startrow
             @cell{ Array3 }
             @cell{ One dimensional array with Real = Array[index + 0]
                    Imaginary = Array[index + 1] or a two-dimensional
                    array with Real = Array[index\, 1] Imaginary = Array[index\, 2] }
          @endrow
          @startrow
             @cell{ Incr3 }
             @cell{ The number of complex data pairs (real\, imaginary) to increment through Array3 }
          @endrow
          @startrow
             @cell{ Len }
             @cell{ The number of complex data pairs (real\, imaginary) to process. }
          @endrow
        @endtable
        
        @par Restrictions
        
        The expression ((Len-1)*Incr<i>N</i>+1)*2 gives the value of the last
        array index that is used by the accessing one dimensional Array<i>N</i>
        and must be less than the size of Array<i>N</i>. The expression (Len-1)*Incr<i>N</i>+1
        correspondingly gives that value for two dimensional Array<i>N</i> usage.
        
        @par Errors
        
        
        - #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
        than the size of Array1, Array2 or Array3. Len, Incr1, Incr2,
        Incr3 value must be greater than 0.
        
        @par Examples
        
        @code
FloatS1D InArr1( 10, 3.2 );
FloatS1D InArr2( 10, 5.4 );
FloatS1D OutArr( 10 );
// Process each 2-nd element
VP.ComplexDivide( InArr1, 2, InArr2, 2, OutArr, 2, 5 );
        @endcode
        
        @par See Also
        
        - @ref UTL_MATH::ComplexDivide() "MATH.ComplexDivide()" - Complex Divide without array stepping
        - ComplexMultiply() - Multiplies complex vector pairs of selected elements of the arrays.
        */
        static void            ComplexDivide( const FloatS1D& Array1, const UnsignedS& Incr1,
                                     const FloatS1D& Array2, const UnsignedS& Incr2,
                                     FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        /** See @ref ComplexDivide() */
        static void            ComplexDivide( const FloatM1D& Array1, const UnsignedS& Incr1,
                                     const FloatM1D& Array2, const UnsignedS& Incr2,
                                     FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        /** See @ref ComplexDivide() */
        static void            ComplexDivide( const FloatS2D& Array1, const UnsignedS& Incr1,
                                     const FloatS2D& Array2, const UnsignedS& Incr2,
                                     FloatS2DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        /** See @ref ComplexDivide() */
        static void            ComplexDivide( const FloatM2D& Array1, const UnsignedS& Incr1,
                                     const FloatM2D& Array2, const UnsignedS& Incr2,
                                     FloatM2DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        /**
        @par Synopsis
        
        - VP.Mgsq( Array1, Incr1, Array2, Incr2, Len );
        
        @starttable 
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatS2D\, FloatM1D\, FloatM2D Array1 }
             @cell{ I }
             @cell{ An array of floating point values }
          @endrow
          @startrow
             @cell{ UnsignedS Incr1 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatS2D\, FloatM1D\, FloatM2D Array2 }
             @cell{ O }
             @cell{ An array of floating point values\, where results are put }
          @endrow
          @startrow
             @cell{ UnsignedS Incr2 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ UnsignedS Len }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
        @endtable
        
        @par Description
        
        The procedure sets designated elements of Array2 to the square
        of the magnitude of selected elements of Array1. Array1 is considered
        to be complex, but Array2 is real. Incrementing of Array1 is
        by Incr1 complex numbers, and incrementing of Array2 is by Incr2+1
        real numbers. Incr2 can be set to zero to get contiguous real values.
        
        
        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array1 }
             @cell{ One dimensional array with Real = Array[index + 0]
                    Imaginary = Array[index + 1] or a two-dimensional
                    array with Real = Array[index\, 1] Imaginary = Array[index\, 2] }
          @endrow
          @startrow
             @cell{ Incr1 }
             @cell{ The number of complex data pairs (real\, imaginary) to increment through Array1 }
          @endrow
          @startrow
             @cell{ Array2 }
             @cell{ One dimensional array with Real = Array[index + 0]
                    Imaginary = Array[index + 1] or a two-dimensional
                    array with Real = Array[index\, 1] Imaginary = Array[index\, 2] }
          @endrow
          @startrow
             @cell{ Incr2 }
             @cell{ The number of complex data pairs (real\, imaginary) to increment through Array2 }
          @endrow
          @startrow
             @cell{ Len }
             @cell{ The number of complex data pairs (real\, imaginary) to process. }
          @endrow
        @endtable
        
        @par Restrictions
        
        The expression ((Len-1)*Incr<i>N</i>+1)*2 gives the value of the last
        array index that is used by the accessing one dimensional Array<i>N</i>
        and must be less than the size of Array<i>N</i>. The expression (Len-1)*Incr<i>N</i>+1
        correspondingly gives that value for two dimensional Array<i>N</i> usage.
        
        @par Errors
        
        
        - #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
        than the size of Array1 or Array2. Len, Incr1, Incr2 value must be greater than 0.
        
        @par Examples
        
        @code
FloatS1D InArr1( 10, 3.2 );
FloatS1D OutArr( 10 );
// Process each 2-nd element
VP.Mgsq( InArr1, 2, OutArr, 2, 5 );
        @endcode
        
        */
        static void            Mgsq( const FloatS1D& Array1, const UnsignedS& Incr1,
                                     FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /** See @ref Mgsq() */
        static void            Mgsq( const FloatM1D& Array1, const UnsignedS& Incr1,
                                     FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /** See @ref Mgsq() */
        static void            Mgsq( const FloatS2D& Array1, const UnsignedS& Incr1,
                                     FloatS2DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /** See @ref Mgsq() */
        static void            Mgsq( const FloatM2D& Array1, const UnsignedS& Incr1,
                                     FloatM2DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /** @} COMPLEX */

        /** @addtogroup TRIG Trigonometry
        @{
        @ingroup MATHAPIs
        */
        /**
        @par Synopsis
        
        - VP.PolarToCartesian( Array1, Incr1, Array2, Incr2, Len );
        
        @starttable 
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatS2D\, FloatM1D\, FloatM2D Array1 }
             @cell{ I }
             @cell{ An array of floating point values }
          @endrow
          @startrow
             @cell{ UnsignedS Incr1 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatS2D\, FloatM1D\, FloatM2D Array2 }
             @cell{ O }
             @cell{ An array of floating point values\, where results are put }
          @endrow
          @startrow
             @cell{ UnsignedS Incr2 }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
          @startrow
             @cell{ UnsignedS Len }
             @cell{ I }
             @cell{ An unsigned integer greater than 0 }
          @endrow
        @endtable
        
        @par Description
        
        The procedure converts polar coordinates complex vector element
        pairs of Array1 into Cartesian coordinate pairs in Array2. The
        real part of the input pair is the radius while the
        imaginary part is the angle in radians.
        
        
        @starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array1 }
             @cell{ One dimensional array with Real = Array[index + 0]
                    Imaginary = Array[index + 1] or a two-dimensional
                    array with Real = Array[index\, 1] Imaginary = Array[index\, 2] }
          @endrow
          @startrow
             @cell{ Incr1 }
             @cell{ The number of complex data pairs (real\, imaginary) to increment through Array1 }
          @endrow
          @startrow
             @cell{ Array2 }
             @cell{ One dimensional array with Real = Array[index + 0]
                    Imaginary = Array[index + 1] or a two-dimensional
                    array with Real = Array[index\, 1] Imaginary = Array[index\, 2] }
          @endrow
          @startrow
             @cell{ Incr2 }
             @cell{ The number of complex data pairs to increment through Array2 }
          @endrow
          @startrow
             @cell{ Len }
             @cell{ The number of complex data pairs (real\, imaginary) to process. }
          @endrow
        @endtable
        
        @par Restrictions
        
        The expression ((Len-1)*Incr<i>N</i>+1)*2 gives the value of the last
        array index that is used by the accessing one dimensional Array<i>N</i>
        and must be less than the size of Array<i>N</i>. The expression (Len-1)*Incr<i>N</i>+1
        correspondingly gives that value for two dimensional Array<i>N</i> usage.
        
        @par Errors
        
        - #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
        than the size of Array1 or Array2. Len, Incr1, Incr2 value must be greater than 0.
        
        @par Examples
        
        @code
FloatS1D InArr1( 10, 3.2 );
FloatS1D OutArr( 10 );
// Process each 2-nd element
VP.PolarToCartesian( InArr1, 2, OutArr, 2, 5 );
        @endcode
        
        @par See Also
                
        - CONV.CartesianToPolar() - cartesian to polar
        - CONV.PolarToCartesian() - polar to cartesian
        
        */
        static void            PolarToCartesian( const FloatS1D& Array1, const UnsignedS& Incr1,
                                            FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /** See @ref PolarToCartesian() */
        static void            PolarToCartesian( const FloatM1D& Array1, const UnsignedS& Incr1,
                                            FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /** See @ref PolarToCartesian() */
        static void            PolarToCartesian( const FloatS2D& Array1, const UnsignedS& Incr1,
                                            FloatS2DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        /** See @ref PolarToCartesian() */
        static void            PolarToCartesian( const FloatM2D& Array1, const UnsignedS& Incr1,
                                            FloatM2DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

		/**
		@par Synopsis
		
		- VP.ASin(Array1, Incr1, Array2, Incr2, Len)
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\, FloatM1D Array1 }
		     @cell{ I }
		     @cell{ An array of floating point values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\,FloatM1D Array2 }
		     @cell{ O }
		     @cell{ An array of floating point values where integration results are put }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr2 }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		@endtable
		
		@par Description
		
		The routine computes the arc sine of elements of Array1 and puts
		the result into Array2. Values returned are in radians from -pi/2 to +pi/2.		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ Array of input values }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ give the increment by which the array processing steps through Array1 }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ An array where puts the integration results }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ give the increment by which the array processing steps through Array2 }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ the number of elements to process }
		  @endrow
		@endtable
		
		@par Restrictions
		
		The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
		than the size of Array1 or Array2. Len, Incr1, Incr2 value must be greater than 0.
		
		@par Examples
		
		@code
FloatS1D Array1(5);
//e.g. InArr elements have values: 
// -0.9, -0.85, -0.8, -0.75, -0.7
FloatS1D Array2(8, 0.0); // initiate array with value 0.0
// 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0
// Example with increment value Incr1 = 2, Incr2 = 3
// and number of elements Len = 2
VP.ASin(Array1, Incr1, Array2, Incr2, Len);
//After call Array2 values are: 
//-1.119769, 0.0, 0.0, -0.927295, 0.0, 0.0, 0.0, 0.0
		@endcode
		
		@par See Also
		
        - @ref UTL_MATH::ASin() "MATH.ASin()" - Arcsine without array stepping
        - ACos() - arccosine
        - ATan() - arctangent
        - ATan2() - arctangent, 2 pi
		*/
		static void				ASin(const FloatS1D& Array1, const UnsignedS Incr1, 
										FloatS1DRef Array2, const UnsignedS Incr2, const UnsignedS Len);

		/** See @ref ASin() */
		static void				ASin(const FloatM1D& Array1, const UnsignedS Incr1, 
										FloatM1DRef Array2, const UnsignedS Incr2, const UnsignedS Len);

		/**
				@par Synopsis

				- VP.ACos(Array1, Incr1, Array2, Incr2, Len)

				@starttable
				  @startrow
				     @header{ Arguments }
				     @header{ In/Out }
				     @header{ Acceptable Values }
				  @endrow
				  @startrow
				     @cell{ FloatS1D\, FloatM1D Array1 }
				     @cell{ I }
				     @cell{ An array of floating point values }
				  @endrow
				  @startrow
				     @cell{ UnsignedS Incr1 }
				     @cell{ I }
				     @cell{ An unsigned integer greater than 0 }
				  @endrow
				  @startrow
				     @cell{ FloatS1D\,FloatM1D Array2 }
				     @cell{ O }
				     @cell{ An array of floating point values where integration results are put }
				  @endrow
				  @startrow
				     @cell{ UnsignedS Incr2 }
				     @cell{ I }
				     @cell{ An unsigned integer greater than 0 }
				  @endrow
				  @startrow
				     @cell{ UnsignedS Len }
				     @cell{ I }
				     @cell{ An unsigned integer greater than 0 }
				  @endrow
				@endtable

				@par Description

				The routine computes the arc cosine of elements of Array1 and puts
				the result into Array2. Values returned are in radians from 0 to +pi.


				@starttable
				  @startrow
				     @header{ Argument }
				     @header{ Description }
				  @endrow
				  @startrow
				     @cell{ Array1 }
				     @cell{ Array of input values }
				  @endrow
				  @startrow
				     @cell{ Incr1 }
				     @cell{ give the increment by which the array processing steps through Array1 }
				  @endrow
				  @startrow
				     @cell{ Array2 }
				     @cell{ An array where puts the integration results }
				  @endrow
				  @startrow
				     @cell{ Incr2 }
				     @cell{ give the increment by which the array processing steps through Array2 }
				  @endrow
				  @startrow
				     @cell{ Len }
				     @cell{ the number of elements to process }
				  @endrow
				@endtable

				@par Restrictions

				The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.

				@par Errors


				- #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
				than the size of Array1 or Array2. Len, Incr1, Incr2 value must be greater than 0.

				@par Examples

				@code
		FloatS1D Array1(5);
		//e.g. InArr elements have values:
		// -0.9, -0.85, -0.8, -0.75, -0.7
		FloatS1D Array2(8, 0.0); // initiate array with value 0.0
		// 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0
		// Example with increment value Incr1 = 2, Incr2 = 3
		// and number of elements Len = 2
		VP.ACos(Array1, Incr1, Array2, Incr2, Len);
		//After call Array2 values are:
		//2.690565, 0.0, 0.0, 2.498091, 0.0, 0.0, 0.0, 0.0
				@endcode

				@par See Also

		        - @ref UTL_MATH::ACos() "MATH.ACos()" - Arccosine without array stepping
                - ASin() - arcsine
		        - ATan() - arctangent
		        - ATan2() - arctangent, 2 pi
				*/


		static void				ACos(const FloatS1D& Array1, const UnsignedS Incr1,
										FloatS1DRef Array2, const UnsignedS Incr2, const UnsignedS Len);

		/** See @ref ACos() */
		static void 			ACos(const FloatM1D& Array1, const UnsignedS Incr1,
										FloatM1DRef Array2, const UnsignedS Incr2, const UnsignedS Len);



		/**
		@par Synopsis
		
		- VP.ATan (Array1, Incr1, Array2, Incr2, Len)
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\, FloatM1D Array1 }
		     @cell{ I }
		     @cell{ An array of floating point values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\,FloatM1D Array2 }
		     @cell{ O }
		     @cell{ An array of floating point values where integration results are put }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr2 }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		@endtable
		
		@par Description
		
		 
		The procedure sets designated elements of Array2 equal to the
		arc tangent of selected elements of Array1. Results are in radians,
		in the range (-pi/2, +pi/2). Array1 and Array2 must be arrays
		of float type, not expressions.
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ Array of input values }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ give the increment by which the array processing steps through Array1 }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ An array where puts the integration results }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ give the increment by which the array processing steps through Array2 }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ the number of elements to process }
		  @endrow
		@endtable
		
		@par Restrictions
		
		The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
		than the size of Array1 or Array2. Len, Incr1, Incr2 value must be greater than 0.
		
		@par Examples
		
		@code
FloatS1D Array1(5);
//e.g. InArr elements have values: 
// -0.9, -0.85, -0.8, -0.75, -0.7
FloatS1D Array2(8, 0.0); // initiate array with value 0.0
// 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0
// Example with increment value Incr1 = 2, Incr2 = 3
// and number of elements Len = 2
VP.ATan(Array1, Incr1, Array2, Incr2, Len);
//After call Array2 values are: 
//-0.732815, 0.0, 0.0, -0.674740, 0.0, 0.0, 0.0, 0.0
		@endcode
		
		@par See Also
                
        - @ref UTL_MATH::ATan() "MATH.ATan()" - Arctangent without array stepping
        - ATan2() - arctangent, 2 pi
        - ASin() - arcsine
        - ACos() - arccosine
		
		*/
		static void				ATan(const FloatS1D& Array1, const UnsignedS Incr1, 
										FloatS1DRef Array2, const UnsignedS Incr2, const UnsignedS Len);

		/** See @ref ATan() */
		static void				ATan(const FloatM1D& Array1, const UnsignedS Incr1, 
										FloatM1DRef Array2, const UnsignedS Incr2, const UnsignedS Len);
		/**
		@par Synopsis
		
		- VP.ATan2(Array1, Incr1,Array2, Incr2, Array3, Incr3, len)
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\, FloatM1D Array1 }
		     @cell{ I }
		     @cell{ An array of floating point values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\, FloatM1D Array2 }
		     @cell{ I }
		     @cell{ An array of floating point values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr2 }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\,FloatM1D Array3 }
		     @cell{ O }
		     @cell{ An array of floating point values where integration results are put }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr3 }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		@endtable
		
		@par Description
		
		The procedure sets designated elements of Array3 equal to the
		arc tangent of complex numbers represented by pairs of selected
		elements of Array1, Array2 with four-quadrant results.
		
		Array3[n] = arc tangent (Array1[n] / Array2[n]).
		
		Results are in radians, in the range -pi to +pi. If both values of the input are zero, a zero is returned.
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ Array of input values }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ give the increment by which the array processing steps through Array1 }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ Array of input values }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ give the increment by which the array processing steps through Array2 }
		  @endrow
		  @startrow
		     @cell{ Array3 }
		     @cell{ An array where puts the integration results }
		  @endrow
		  @startrow
		     @cell{ Incr3 }
		     @cell{ give the increment by which the array processing steps through Array2 }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ the number of elements to process }
		  @endrow
		@endtable
		
		@par Restrictions
		
		The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
		than the size of Array1, Array2 or Array3. Len, Incr1, Incr2,
		Incr2 value must be greater than 0.
		
		@par Examples
		
		@code
FloatS1D Array1(5);
//e.g. InArr elements have values: 
// -0.9, -0.85, -0.8, -0.75, -0.7
FloatS1D Array2(5);
//e.g. InArr elements have values: 
// -2.3, -2.15, -2.0, -1.85, -1.7
FloatS1D Array3(9, 0.0); // initiate array with value 0.0
// 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0
// Example with increment value Incr1 = 2, Incr2 = 3, Incr3 = 4
// and number of elements Len = 2
VP.ATan2(Array1, Incr1, Array2, Incr2, Array3, Incr3, Len);
//After call Array3 values are: 
//-2.768604, 0.0, 0.0, 0.0 -2.733443, 0.0, 0.0, 0.0, -2.677945
		@endcode
		
		@par See Also
		
        - @ref UTL_MATH::ATan2() "MATH.ATan2()" - 4-quadrant arctangent without array stepping
        - ATan() - arctangent
        - ASin() - arcsine
        - ACos() - arccosine
		*/
		static void				ATan2(const FloatS1D& Array1, const UnsignedS Incr1, 
									  const FloatS1D& Array2, const UnsignedS Incr2,
									  FloatS1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);

		/** See @ref ATan2() */
		static void				ATan2(const FloatM1D& Array1, const UnsignedS Incr1,
									  const FloatM1D& Array2, const UnsignedS Incr2,
									  FloatM1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);
		/**
		@par Synopsis
		
		- VP.Cos (Array1, Incr1, Array2, Incr2, Len)
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\, FloatM1D Array1 }
		     @cell{ I }
		     @cell{ An array of floating point values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\,FloatM1D Array2 }
		     @cell{ O }
		     @cell{ An array of floating point values where integration results are put }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr2 }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		@endtable
		
		@par Description
		
		The procedure sets designated elements of Array2 equal to the
		cosine of selected elements of Array1. Input values are in radians.
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ Array of input values }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ give the increment by which the array processing steps through Array1 }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ An array where puts the integration results }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ give the increment by which the array processing steps through Array2 }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ the number of elements to process }
		  @endrow
		@endtable
		
		@par Restrictions
		
		The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
		than the size of Array1 or Array2. Len, Incr1, Incr2 value must be greater than 0.
		
		@par Examples
		
		@code
FloatS1D Array1(5);
//e.g. InArr elements have values: 
// -0.5, -0.2, 1.1, 1.4, 1.7
FloatS1D Array2(8, 0.0); // initiate array with value 0.0
// 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0
// Example with increment value Incr1 = 1, Incr2 = 2
// and number of elements Len = 3
VP.Cos(Array1, Incr1, Array2, Incr2, Len);
//After call Array2 values are: 
//0.877582, 0.0, 0.980066, 0.0, 0.995004, 0.0, 0.0, 0.0
		@endcode
		
		@par See Also
		
        - @ref UTL_MATH::Cos() "MATH.Cos()" - Cosine without array stepping
        - Tan() - tangent
        - Sin() - sine
		*/
		static void				Cos(const FloatS1D& Array1, const UnsignedS Incr1, 
										FloatS1DRef Array2, const UnsignedS Incr2, const UnsignedS Len);

		/** See @ref Cos() */
		static void				Cos(const FloatM1D& Array1, const UnsignedS Incr1, 
										FloatM1DRef Array2, const UnsignedS Incr2, const UnsignedS Len);
		/**
		@par Synopsis
		
		- VP.Sin (Array1, Incr1, Array2, Incr2, Len)
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\, FloatM1D Array1 }
		     @cell{ I }
		     @cell{ An array of floating point values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\,FloatM1D Array2 }
		     @cell{ O }
		     @cell{ An array of floating point values where integration results are put }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr2 }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		@endtable
		
		@par Description
		
		The procedure sets designated elements of Array2 equal to the
		sine of selected elements of Array1. Input values are in radians.
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ Array of input values }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ give the increment by which the array processing steps through Array1 }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ An array where puts the integration results }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ give the increment by which the array processing steps through Array2 }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ the number of elements to process }
		  @endrow
		@endtable
		
		@par Restrictions
		
		The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
		than the size of Array1 or Array2. Len, Incr1, Incr2 value must be greater than 0.
		
		@par Examples
		
		@code
FloatS1D Array1(5);
//e.g. InArr elements have values: 
// -0.5, -0.2, 1.1, 1.4, 1.7
FloatS1D Array2(8, 0.0); // initiate array with value 0.0
// 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0
// Example with increment value Incr1 = 1, Incr2 = 2
// and number of elements Len = 3
VP.Sin(Array1, Incr1, Array2, Incr2, Len);
//After call Array2 values are: 
//-0.479425, 0.0, -0.198669, 0.0, 0.099833, 0.0, 0.0, 0.0
		@endcode
		
		@par See Also
		
        - @ref UTL_MATH::Sin() "MATH.Sin()" - Sine without array stepping
        - Tan() - tangent
        - Cos() - cosine
		*/
		static void				Sin(const FloatS1D& Array1, const UnsignedS Incr1, 
										FloatS1DRef Array2, const UnsignedS Incr2, const UnsignedS Len);

		/** See @ref Sin() */
		static void				Sin(const FloatM1D& Array1, const UnsignedS Incr1, 
										FloatM1DRef Array2, const UnsignedS Incr2, const UnsignedS Len);
		/**
		@par Synopsis
		
		- VP.Tan (Array1, Incr1, Array2, Incr2, Len)
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\, FloatM1D Array1 }
		     @cell{ I }
		     @cell{ An array of floating point values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\,FloatM1D Array2 }
		     @cell{ O }
		     @cell{ An array of floating point values where integration results are put }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr2 }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		@endtable
		
		@par Description
		
		The procedure sets designated elements of Array2 equal to the
		tangent of selected elements of Array1. Input values are in radians.
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ Array of input values }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ give the increment by which the array processing steps through Array1 }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ An array where puts the integration results }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ give the increment by which the array processing steps through Array2 }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ the number of elements to process }
		  @endrow
		@endtable
		
		@par Restrictions
		
		The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
		than the size of Array1 or Array2. Len, Incr1, Incr2 value must be greater than 0.
		
		@par Examples
		
		@code
FloatS1D Array1(5);
//e.g. InArr elements have values: 
// -0.5, -0.2, 1.1, 1.4, 1.7
FloatS1D Array2(8, 0.0); // initiate array with value 0.0
// 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0
// Example with increment value Incr1 = 1, Incr2 = 2
// and number of elements Len = 3
VP.Tan(Array1, Incr1, Array2, Incr2, Len);
//After call Array2 values are: 
//-0.546302, 0.0, -0.202710, 0.0, 0.100334, 0.0, 0.0, 0.0
		@endcode
		
		@par See Also
		
        - @ref UTL_MATH::Tan() "MATH.Tan()" - Tangent without array stepping
        - Sin() - sine
        - Cos() - cosine
		*/
		static void				Tan(const FloatS1D& Array1, const UnsignedS Incr1, 
										FloatS1DRef Array2, const UnsignedS Incr2, const UnsignedS Len);

		/** See @ref Tan() */
		static void				Tan(const FloatM1D& Array1, const UnsignedS Incr1, 
										FloatM1DRef Array2, const UnsignedS Incr2, const UnsignedS Len);

		/**
		@par Synopsis
		
		- VP.PhaseUnwrapRad(Scalar, Array1, Incr1, Array2, Incr2, Len)
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ FloatS\, FloatM scalar }
		     @cell{ I }
		     @cell{ A variable of floating point value }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\, FloatM1D Array1 }
		     @cell{ I }
		     @cell{ An array of floating point values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\,FloatM1D Array2 }
		     @cell{ O }
		     @cell{ An array of floating point values where integration results are put }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr2 }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		@endtable
		
		@par Description
		
		The PhaseUnwrapRad routine performs a Schafer's Phase Unwrap.
		It limits the discontinuities of a vector of consecutive phase
		angles, in radians, by monitoring the change in angle along
		the array. The scalar must be a variable, it cannot be a literal
		number, constant or expression. It uses the following algorithm:
		
        @code
t[0] = 0.0; // t is temp array with size Len		
Array2[0] = Array1[0];		
for (int i = 1; I < Len-1; ++i)		
{		
 if (array1[i*Incr1] - array1[(i-1)*Incr1] > (2*(pi) - Scalar))		
   t[i] = t[i-1] - 2*(pi);	
 else if (Array1[i*Incr1] - Array1[(i-1)*Incr1] < (Scalar - 2*(pi)))		
   t[i] = t[i-1] + 2*(pi);
 else		
   t[i] = t[i-1];		
 Array2[i*Incr2] = Array1[i*Incr1] + t[i];	
}
		@endcode
                
		For example, if a set of sample data has phase angles as shown:
		
        @image html PhaseAngles.gif "Array of Phase Angles, in Radians"
				
		then the code
		
        @code
PhaseUnwrapRad (PI, sample_array,1, out_array,1, sample_size);
		@endcode
		
		"unwraps" the phases to produce an array as seen below.
		
		@image html UnwrappedPhaseAngles.gif "Unwrapped Phase Angles, in Radians"
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Scalar }
		     @cell{ A scalar variable }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ Array of input values }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ give the increment by which the array processing steps through Array1 }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ An array where puts the integration results }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ give the increment by which the array processing steps through Array2 }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ the number of elements to process }
		  @endrow
		@endtable
		
		@par Restrictions
		
		The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
		than the size of Array1 or Array2. Len, Incr1, Incr2 value must be greater than 0.
		
		@par See Also
		
        - PhaseUnwrap() - phase unwrap, fractions of a circle
		*/
		static void				PhaseUnwrapRad(FloatS scalar, const FloatS1D& Array1, const UnsignedS Incr1, 
										FloatS1DRef Array2, const UnsignedS Incr2, const UnsignedS Len);

		/** See @ref PhaseUnwrapRad() */
		static void				PhaseUnwrapRad(FloatS scalar, const FloatM1D& Array1, const UnsignedS Incr1, 
										FloatM1DRef Array2, const UnsignedS Incr2, const UnsignedS Len);
		/**
		@par Synopsis
		
		- VP.PhaseUnwrap(Scalar, Array1, Incr1, Array2, Incr2, Len)
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ FloatS\, FloatM scalar }
		     @cell{ I }
		     @cell{ A variable of floating point value }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\, FloatM1D Array1 }
		     @cell{ I }
		     @cell{ An array of floating point values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\,FloatM1D Array2 }
		     @cell{ O }
		     @cell{ An array of floating point values where integration results are put }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr2 }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		@endtable
		
		@par Description
		
		The PhaseUnwrap routine performs a Schafer's Phase Unwrap. It
		limits the discontinuities of a vector of consecutive phase
		angles, expressed as fractions of a circle per array index,
		by monitoring the change in angle along the array. The scalar
		must be a variable, it cannot be a literal number, constant,
		or expression. It uses the following algorithm:
		
        @code
t[0] = 0.0; // t is temp array with size Len 
Array2[0] = Array1[0];
for (int i = 1; I < Len-1; ++i)
{
 if (array1[i*Incr1] - array1[(i-1)*Incr1] > (1.0 - Scalar))
   t[i] = t[i-1] - 1.0;
 else if (Array1[i*Incr1] - Array1[(i-1)*Incr1] < (Scalar - 1.0))
   t[i] = t[i-1] + 1.0;
 else
   t[i] = t[i-1];
 Array2[i*Incr2] = Array1[i*Incr1] + t[i];
}
        @endcode
		
		PhaseUnwrap is the same as PhaseUnwrapRad except that angles
		are expected to be values between 0.0 and 1.0, instead of in
		radians.		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Scalar }
		     @cell{ A scalar variable }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ Array of input values }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ give the increment by which the array processing steps through Array1 }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ An array where puts the integration results }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ give the increment by which the array processing steps through Array2 }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ the number of elements to process }
		  @endrow
		@endtable
		
		@par Restrictions
		
		The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
		than the size of Array1 or Array2. Len, Incr1, Incr2 value must be greater than 0.
		
		@par See Also
		
        - PhaseUnwrapRad() - Phase Unwrap radians
		*/
		static void				PhaseUnwrap(FloatS scalar, const FloatS1D& Array1, const UnsignedS Incr1, 
										FloatS1DRef Array2, const UnsignedS Incr2, const UnsignedS Len);

		/** See @ref PhaseUnwrap() */
		static void				PhaseUnwrap(FloatS scalar, const FloatM1D& Array1, const UnsignedS Incr1, 
										FloatM1DRef Array2, const UnsignedS Incr2, const UnsignedS Len);

        /** @} TRIG */

        /** @addtogroup BOUND Bounding and Clipping
        @{
        @ingroup MATHAPIs
        */
		/**
		@par Synopsis
		
		- Result = VP.Max(Array1, Incr1, Len)
		- VP.Max(Array1, Incr1, Array2, Incr2, Array3, Incr3, Len);
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ IntS1D\,UnsignedS1D\,FloatS1D\, IntM1D\,UnsignedM1D\, FloatM1D Array1 }
		     @cell{ I }
		     @cell{ An array of values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\, FloatS1D\, IntM1D\, UnsignedM1D\, FloatM1D Array2 }
		     @cell{ I }
		     @cell{ A one-dimensional array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr2 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\, FloatS1D\, IntM1D\, UnsignedM1D\, FloatM1D Array3 }
		     @cell{ O }
		     @cell{ A one-dimensional array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr3 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		  @startrow
		     @cell{ UnsignedS\, IntS\, FloatS\, UnsignedM\, IntM\, FloatM Result }
		     @cell{ O }
		     @cell{ A value where the result is put }
		  @endrow
		@endtable
		
		@par Description
		
		First type of the Max procedure returns scalar variable Result
		equal to the largest value among the selected elements of Array1.
		
		Second type of the Max procedure sets the designated elements
		of Array3 to the greater than the selected element of Array1 or
		Array2 (element-by-element maximum).
		
		Array1,Array2, Array3 and Result must be of the same type - Float, Int, or Unsigned.
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ Array of input values }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ Give the increment by which the array processing steps through Array1 }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ Second array of input values. }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ Increment step of Array2 indices. }
		  @endrow
		  @startrow
		     @cell{ Array3 }
		     @cell{ A one dimensional array containing the result. }
		  @endrow
		  @startrow
		     @cell{ Incr3 }
		     @cell{ Increment step of Array3 indices. }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ the number of elements to process }
		  @endrow
		@endtable
		
		@par Restrictions
		
		The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
		
		@par Errors
		
		- #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
		than the size of Array<i>N</i>. Len, Incr<i>N</i> values must be greater than 0.
		
		@par Examples
		
		@code
IntS1D Array1(5);
//e.g. Array elements have values: 
// -9, 85, 11, -75, -44
// Example with increment value Incr1 = 2 and number of elements // Len = 2
Result = VP.Max(Array1, Incr1, Len);
//After call Result = 85: 
IntS1D InArray1(12); // input array
IntS1D InArray2(8); // input array
IntS1D Output(16); // output array
VP.Max(InArray1, 3, InArray2, 2, Output, 4, 4);
		@endcode
		
		@par See Also
		
        - @ref UTL_MATH::Max() "MATH.Max()" - Max without array stepping
        - AbsMax() - returns the largest absolute value
        - AbsMin() - returns the minimum absolute value
        - Min() - returns the smallest value
        - IndexMin() - returns the index for the minimum value
        - IndexMax() - returns the index for the maximum value
        - @ref UTL_MATH::Xtrm() "MATH.Xtrm()" - Max, min, and their indices
		*/
		static UnsignedS		Max(const UnsignedS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref Max() */
		static IntS				Max(const IntS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref Max() */
		static FloatS			Max(const FloatS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref Max() */
		static UnsignedM		Max(const UnsignedM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref Max() */
		static IntM				Max(const IntM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref Max() */
		static FloatM			Max(const FloatM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/**
		@par Synopsis
		
		- Result = VP.Min(Array1, Incr1, Len)
		- VP.Min(Array1, Incr1, Array2, Incr2, Array3, Incr3, Len);
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ IntS1D\,UnsignedS1D\,FloatS1D\, IntM1D\,UnsignedM1D\,FloatM1D Array1 }
		     @cell{ I }
		     @cell{ An array of values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\, FloatS1D\, IntM1D\, UnsignedM1D\, FloatM1D Array2 }
		     @cell{ I }
		     @cell{ A one-dimensional array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr2 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\, FloatS1D\, IntM1D\, UnsignedM1D\, FloatM1D Array3 }
		     @cell{ O }
		     @cell{ A one-dimensional array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr3 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		  @startrow
		     @cell{ UnsignedS\, IntS\, FloatS\, UnsignedM\, IntM\, FloatM Result }
		     @cell{ O }
		     @cell{ A value where the result is put }
		  @endrow
		@endtable
		
		@par Description
		
		First type of the Min procedure returns scalar variable Result
		equal to the smallest value among the selected elements of Array1.
		
		Second type of the Max procedure sets the designated elements
		of Array3 to the smaller of the selected element of Array1 or
		Array2 (element-by-element maximum).
		
		Array1,Array2, Array3 and Result must be of the same type - Float, Int, or Unsigned.
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ Array of input values }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ give the increment by which the array processing steps through Array1 }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ Second array of input values. }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ Increment step of Array2 indices. }
		  @endrow
		  @startrow
		     @cell{ Array3 }
		     @cell{ A one dimensional array containing the result. }
		  @endrow
		  @startrow
		     @cell{ Incr3 }
		     @cell{ Increment step of Array3 indices. }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ the number of elements to process }
		  @endrow
		@endtable
		
		@par Restrictions
		
		The expression (Len -1)*Incr<i>N</i> gives the value of the last index 
        of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
		
		@par Errors
		
		- #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
		than the size of Array<i>N</i>. Len, Incr<i>N</i> values must be greater than 0.
		
		@par Examples
		@code
IntS1D Array1(5);
// Array elements have values: 
// -9, 85, 11, -75, -44
// Example with increment value Incr1 = 2 and number of elements 
// Len = 2
Result = VP.Min(Array1, Incr1, Len);
//After call Result = -75: 
IntS1D InArray1(12); // input array
IntS1D InArray2(8); // input array
IntS1D Output(16); // output array
VP.Min(InArray1, 3, InArray2, 2, Output, 4, 4);
		@endcode
		
		@par See Also
		
        - @ref UTL_MATH::Min() "MATH.Min()" - Min without array stepping
        - Max() - Calculates element-by-element maximum.
        - Max() - returns the largest value
        - AbsMax() - returns the largest absolute value
        - AbsMin() - returns the minimum absolute value
        - IndexMin() - returns the index for the minimum value
        - IndexMax() - returns the index for the maximum value
        - @ref UTL_MATH::Xtrm() "MATH.Xtrm()" - Max, min, and their indices
		*/
		static UnsignedS		Min(const UnsignedS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref Min() */
		static IntS				Min(const IntS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref Min() */
		static FloatS			Min(const FloatS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref Min() */
		static UnsignedM		Min(const UnsignedM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref Min() */
		static IntM				Min(const IntM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref Min() */
		static FloatM			Min(const FloatM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);


		/** See @ref Max() */
		static void Max(const IntS1D& Array1, const UnsignedS& Incr1,
					const IntS1D& Array2, const UnsignedS& Incr2, 
					      IntS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);

		/** See @ref Max() */
		static void Max(const UnsignedS1D& Array1, const UnsignedS& Incr1,
					const UnsignedS1D& Array2, const UnsignedS& Incr2, 
					      UnsignedS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);

		/** See @ref Max() */
		static void Max(const FloatS1D& Array1, const UnsignedS& Incr1,
					const FloatS1D& Array2, const UnsignedS& Incr2, 
					      FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);

		/** See @ref Max() */
		static void Max(const IntM1D& Array1, const UnsignedS& Incr1,
					const IntM1D& Array2, const UnsignedS& Incr2,
					      IntM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);

		/** See @ref Max() */
		static void Max(const UnsignedM1D& Array1, const UnsignedS& Incr1,
					const UnsignedM1D& Array2, const UnsignedS& Incr2,
					      UnsignedM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);

		/** See @ref Max() */
		static void Max(const FloatM1D& Array1, const UnsignedS& Incr1,
					const FloatM1D& Array2, const UnsignedS& Incr2,
					      FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);


		/** See @ref Min() */
		static void Min(const IntS1D& Array1, const UnsignedS& Incr1,
					const IntS1D& Array2, const UnsignedS& Incr2, 
					      IntS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);

		/** See @ref Min() */
		static void Min(const UnsignedS1D& Array1, const UnsignedS& Incr1,
					const UnsignedS1D& Array2, const UnsignedS& Incr2, 
					      UnsignedS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);

		/** See @ref Min() */
		static void Min(const FloatS1D& Array1, const UnsignedS& Incr1,
					const FloatS1D& Array2, const UnsignedS& Incr2, 
					      FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);

		/** See @ref Min() */
		static void Min(const IntM1D& Array1, const UnsignedS& Incr1,
					const IntM1D& Array2, const UnsignedS& Incr2,
					      IntM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);

		/** See @ref Min() */
		static void Min(const UnsignedM1D& Array1, const UnsignedS& Incr1,
					const UnsignedM1D& Array2, const UnsignedS& Incr2,
					      UnsignedM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);

		/** See @ref Min() */
		static void Min(const FloatM1D& Array1, const UnsignedS& Incr1,
					const FloatM1D& Array2, const UnsignedS& Incr2,
					      FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);
		
		/**
		@par Synopsis
		
		- Result = VP.AbsMax(Array1, Incr1, Len)
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS1D\, IntS1D\, FloatS1D\, UnsignedM1D\, IntM1D\, FloatM1D Array1 }
		     @cell{ I }
		     @cell{ An array of values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		  @startrow
		     @cell{ UnsignedS\, IntS\, FloatS\, UnsignedM\, IntM\, FloatM Result }
		     @cell{ O }
		     @cell{ A value where the result is put }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		@endtable
		
		@par Description
		
		The AbsMax function returns scalar variable Result equal to
		the largest absolute value among the selected elements of Array1.
		Result and Array1 must be of the same type, Float, Int, or Unsigned.
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ Array of input values }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ give the increment by which the array processing steps through Array1 }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ the number of elements to process }
		  @endrow
		@endtable
		
		@par Restrictions
		
		The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
		than the size of Array1. Len, Incr1 value must be greater than 0.
		
		@par Examples
		
		@code
IntS1D Array1(5);
//e.g. Array elements have values: 
// -9, 85, 11, -75, -44
// Example with increment value Incr1 = 2 and number of elements // Len = 2
Result = VP.AbsMax(Array1, Incr1, Len);
//After call Result = 85: 
		@endcode
		
		@par See Also
		
        - AbsMin() - returns the absolute minimum value in the array
        - Max() - returns the largest value
        - Min() - returns the smallest value
        - IndexMin() - returns the index for the minimum value
        - IndexMax() - returns the index for the maximum value
		*/
		static UnsignedS		AbsMax(const UnsignedS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref AbsMax() */
		static IntS				AbsMax(const IntS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref AbsMax() */
		static FloatS			AbsMax(const FloatS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref AbsMax() */
		static UnsignedM		AbsMax(const UnsignedM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref AbsMax() */
		static IntM				AbsMax(const IntM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref AbsMax() */
		static FloatM			AbsMax(const FloatM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/**
		@par Synopsis
		
		- Result = VP.AbsMin(Array1, Incr1, Len)
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS1D\, IntS1D\, FloatS1D\, UnsignedM1D\, IntM1D\, FloatM1D Array1 }
		     @cell{ I }
		     @cell{ An array of values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		  @startrow
		     @cell{ UnsignedS\, IntS\, FloatS\, UnsignedM\, IntM\, FloatM Result }
		     @cell{ O }
		     @cell{ A value where the result is put }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		@endtable
		
		@par Description
		
		The AbsMin function returns scalar variable Result equal to
		the smallest absolute value among the selected elements of Array1.
		Result and Array1 must be of the same type, Float, Int, or Unsigned.
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ Array of input values }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ give the increment by which the array processing steps through Array1 }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ the number of elements to process }
		  @endrow
		@endtable
		
		@par Restrictions
		
		The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
		than the size of Array<i>N</i>. Len, Incr<i>N</i> values must be greater than 0.
		
		@par Examples
		
		@code
IntS1D Array1(5);
//e.g. Array elements have values: 
// -9, 85, 11, -75, -44
// Example with increment value Incr1 = 2 and number of elements // Len = 2
Result = VP.AbsMin(Array1, Incr1, Len);
//After call Result = 9: 
		@endcode
		
		@par See Also
		
        - AbsMax() - returns the absolute maximum value in the array
        - Max() - returns the largest value
        - Min() - returns the smallest value
        - IndexMin() - returns the index for the minimum value
        - IndexMax() - returns the index for the maximum value
		*/
		static UnsignedS		AbsMin(const UnsignedS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref AbsMin() */
		static IntS				AbsMin(const IntS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref AbsMin() */
		static FloatS			AbsMin(const FloatS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref AbsMin() */
		static UnsignedM		AbsMin(const UnsignedM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref AbsMin() */
		static IntM				AbsMin(const IntM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref AbsMin() */
		static FloatM			AbsMin(const FloatM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/**
		@par Synopsis
		
		- Result = VP.IndexMax(Array1, Incr1, Len)
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS1D\, IntS1D\, FloatS1D\, UnsignedM1D\, IntM1D\, FloatM1D Array1 }
		     @cell{ I }
		     @cell{ An array of values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		  @startrow
		     @cell{ UnsignedS\, UnsignedM Result }
		     @cell{ O }
		     @cell{ A value where the result is put }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		@endtable
		
		@par Description
		
		The IndexMax function returns scalar variable Result equal to
		the array index of the largest element of Array1. Result and
		Array1 must be of the same type, Float, Int, or Unsigned.
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ Array of input values }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ give the increment by which the array processing steps through Array1 }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ the number of elements to process }
		  @endrow
		@endtable
		
		@par Restrictions
		
		The expression (Len -1)*Incr1 gives the value of the last index of Array1 and must be less than the size of Array1.
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
		than the size of Array1. Len, Incr1 value must be greater than 0.
		
		@par Examples
		
		@code
IntS1D Array1(5);
//e.g. Array1 elements have values: 
// -9, 85, 11, -75, -44
// Example with increment value Incr1 = 2 and number of elements 
// Len = 3
Result = VP.IndexMax(Array1, Incr1, Len);
//After call Result = 2: Array1[2} is max of -9, 11, -44
		@endcode
		
		@par See Also
                
        - AbsMax() - returns the largest absolute value
        - Max() - returns the largest value
        - AbsMin() - returns the minimum absolute value
        - Min() - returns the smallest value
        - IndexMin() - returns the index for the minimum value
        - IndexAbsMin() - returns the index for the minimum absolute value
        - IndexAbsMax() - returns the index for the maximum absolute value
        - @ref UTL_MATH::Xtrm() "MATH.Xtrm()" - Max, min, and their indices
		
		*/
		static UnsignedS		IndexMax(const UnsignedS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref IndexMax() */
		static UnsignedS		IndexMax(const IntS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref IndexMax() */
		static UnsignedS		IndexMax(const FloatS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref IndexMax() */
		static UnsignedM		IndexMax(const UnsignedM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref IndexMax() */
		static UnsignedM		IndexMax(const IntM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref IndexMax() */
		static UnsignedM		IndexMax(const FloatM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/**
		@par Synopsis
		
		- Result = VP.IndexMin(Array1, Incr1, Len)
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS1D\, IntS1D\, FloatS1D\, UnsignedM1D\, IntM1D\, FloatM1D Array1 }
		     @cell{ I }
		     @cell{ An array of values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		  @startrow
		     @cell{ UnsignedS\, UnsignedM Result }
		     @cell{ O }
		     @cell{ A value where the result is put }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		@endtable
		
		@par Description
		
		The IndexMin function returns scalar variable Result equal to
		the array index of the smallest element of Array1. Result and
		Array1 must be of the same type, Float, Int, or Unsigned.
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ Array of input values }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ give the increment by which the array processing steps through Array1 }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ The number of elements to process }
		  @endrow
		@endtable
		
		@par Restrictions
		
		The expression (Len -1)*Incr1 gives the value of the last index of Array1 and must be less than the size of Array1.
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
		than the size of Array1. Len, Incr1 value must be greater than 0.
		
		@par Examples
		
		@code
IntS1D Array1(5);
//e.g. Array1 elements have values: 
// -9, 85, 11, -75, -44
// Example with increment value Incr1 = 2 and number of elements 
// Len = 3
Result = VP.IndexMin(Array1, Incr1, Len);
//After call Result = 4: Array1[4] is min of -9, 11, -44
		@endcode
		
		@par See Also
		
        - AbsMax() - returns the largest absolute value
        - Max() - returns the largest value
        - AbsMin() - returns the minimum absolute value
        - Min() - returns the smallest value
        - IndexMax() - returns the index for the maximum value
        - IndexAbsMin() - returns the index for the minimum absolute value
        - IndexAbsMax() - returns the index for the maximum absolute value
        - @ref UTL_MATH::Xtrm() "MATH.Xtrm()" - Max, min, and their indices
		*/
		static UnsignedS		IndexMin(const UnsignedS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref IndexMin() */
		static UnsignedS		IndexMin(const IntS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref IndexMin() */
		static UnsignedS		IndexMin(const FloatS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref IndexMin() */
		static UnsignedM		IndexMin(const UnsignedM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref IndexMin() */
		static UnsignedM		IndexMin(const IntM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref IndexMin() */
		static UnsignedM		IndexMin(const FloatM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/**
		@par Synopsis
		
		- Result = VP.IndexAbsMax(Array1, Incr1, Len)
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS1D\, IntS1D\, FloatS1D\, UnsignedM1D\, IntM1D\, FloatM1D Array1 }
		     @cell{ I }
		     @cell{ An array of values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		  @startrow
		     @cell{ UnsignedS\, UnsignedM Result }
		     @cell{ O }
		     @cell{ A value where the result is put }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		@endtable
		
		@par Description
		
		The IndexAbsMax procedure returns scalar variable Result equal
		to the array index of the selected elements of Array1 with the
		largest absolute value. Result and Array1 must be of the same
		type, Float, Int, or Unsigned.
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ Array of input values }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ give the increment by which the array processing steps through Array1 }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ The number of elements to process }
		  @endrow
		@endtable
		
		@par Restrictions
		
		The expression (Len -1)*Incr1 gives the value of the last index of Array1 and must be less than the size of Array1.
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
		than the size of Array1. Len, Incr1 value must be greater than 0.
		
		@par Examples
		
		@code
IntS1D Array1(5);
//e.g. Array1 elements have values: 
// -9, 85, 11, -75, -44
// Example with increment value Incr1 = 2 and number of elements 
// Len = 2
Result = VP.IndexAbsMax(Array1, Incr1, Len);
//After call Result = 2: Array1[2] is absolute max of -9, 11
		@endcode
		
		@par See Also
		
        - AbsMax() - returns the largest absolute value
        - Max() - returns the largest value
        - AbsMin() - returns the minimum absolute value
        - Min() - returns the smallest value
        - IndexMin() - returns the index for the minimum value
        - IndexMax() - returns the index for the maximum value
        - IndexAbsMin() - returns the index for the minimum absolute value
		*/
		static UnsignedS		IndexAbsMax(const UnsignedS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref IndexAbsMax() */
		static UnsignedS		IndexAbsMax(const IntS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref IndexAbsMax() */
		static UnsignedS		IndexAbsMax(const FloatS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref IndexAbsMax() */
		static UnsignedM		IndexAbsMax(const UnsignedM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref IndexAbsMax() */
		static UnsignedM		IndexAbsMax(const IntM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref IndexAbsMax() */
		static UnsignedM		IndexAbsMax(const FloatM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/**
		@par Synopsis
		
		- Result = VP.IndexAbsMin(Array1, Incr1, Len)
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS1D\, IntS1D\, FloatS1D\, UnsignedM1D\, IntM1D\, FloatM1D Array1 }
		     @cell{ I }
		     @cell{ An array of values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		  @startrow
		     @cell{ UnsignedS\, UnsignedM Result }
		     @cell{ O }
		     @cell{ A value where the result is put }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		@endtable
		
		@par Description
		
		The IndexAbsMin procedure returns scalar variable Result equal
		to the array index of the selected elements of Array1 with the
		smallest absolute value. Result and Array1 must be of the same
		type, Float, Int, or Unsigned.
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ Array of input values }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ give the increment by which the array processing steps through Array1 }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ The number of elements to process }
		  @endrow
		@endtable
		
		@par Restrictions
		
		The expression (Len -1)*Incr1 gives the value of the last index of Array1 and must be less than the size of Array1.
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
		than the size of Array1. Len, Incr1 value must be greater than 0.
		
		@par Examples
		
		@code
IntS1D Array1(5);
//e.g. Array1 elements have values: 
// -9, 85, 11, -75, -44
// Example with increment value Incr1 = 2 and number of elements 
// Len = 3
Result = VP.IndexAbsMin(Array1, Incr1, Len);
//After call Result = 0: Array1[0] is absolute min of -9, 11, -44
		@endcode
		
		@par See Also
		
        - AbsMax() - returns the largest absolute value
        - Max() - returns the largest value
        - AbsMin() - returns the minimum absolute value
        - Min() - returns the smallest value
        - IndexMin() - returns the index for the minimum value
        - IndexMax() - returns the index for the maximum value
        - IndexAbsMax() - returns the index for the maximum absolute value
		*/
		static UnsignedS		IndexAbsMin(const UnsignedS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref IndexAbsMin() */
		static UnsignedS		IndexAbsMin(const IntS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref IndexAbsMin() */
		static UnsignedS		IndexAbsMin(const FloatS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref IndexAbsMin() */
		static UnsignedM		IndexAbsMin(const UnsignedM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref IndexAbsMin() */
		static UnsignedM		IndexAbsMin(const IntM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		/** See @ref IndexAbsMin() */
		static UnsignedM		IndexAbsMin(const FloatM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

        /** @} BOUND */
        
        /** @addtogroup COMPARE Array Comparison
        @{
        @ingroup MATHAPIs
        */
		/**
		@par Synopsis
		
		- VP.CompareEqual(Array1, Incr1, Array2, Incr2, Array3, Incr3, Len)
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS1D\, IntS1D\, FloatS1D\, UnsignedM1D\, IntM1D\, FloatM1D Array1\, Array2 }
		     @cell{ I }
		     @cell{ An array of values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1\, Incr2\, Incr3 }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		  @startrow
		     @cell{ UnsignedS1D\, IntS1D\, FloatS1D\, UnsignedM1D\, IntM1D\, FloatM1D Array3 }
		     @cell{ O }
		     @cell{ A array of values where the result is put }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		@endtable
		
		@par Description
		
		The CompareEqual procedure compares two vectors, element-by-element,
		and returns the results to a third vector. The elements of Array1
		and Array2 are compared to each other: if the particular element
		of Array1 is not equal to the particular element of Array2,
		then a zero (0) is returned to the particular element of Array3.
		If the Array1 element is equal to the Array2 element, a one (1) is returned to Array3.
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1\, Array2 }
		     @cell{ Array of input values }
		  @endrow
		  @startrow
		     @cell{ Array3 }
		     @cell{ Array of output values }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ gives the increment by which the array processing steps through Array1 }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ gives the increment by which the array processing steps through Array2 }
		  @endrow
		  @startrow
		     @cell{ Incr3 }
		     @cell{ gives the increment by which the array processing steps through Array3 }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ The number of elements to process }
		  @endrow
		@endtable
		
		@par Restrictions
		
		The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
		than the size of Array1. Len, Incr1 value must be greater than 0.
		
		@par Examples
		
		@code
IntS1D Array1(5);
//e.g. Array elements have values: 
// -4, 66, -133, 1, -76
IntS1D Array2(5), Array3(5);
//e.g. Array elements have values: 
// -4, 166, -133, 1, -76
// Example with increment value Incr1 = 1, Incr2 = 1 and number 
// of elements Len = 5
VP.CompareEqual(Array1, Incr1, Array2, Incr2, Array3, Incr3, Len);
//After call Array3 = {1, 0, 1, 1, 1}
		@endcode
		
		@par See Also
        
        - CompareGreaterOrEqual() - element-by-element compare greater or equal
        - CompareGreater() - element-by-element compare greater
        - Merge() - select elements from one array or another depending on zero or non-zero values in selection array
        - Compress() - select elements from an array depending on non-zero values in selection array
        - @ref Type_Cond "Conditional Operators & BIFs"
		*/
		static void				CompareEqual(const UnsignedS1D& Array1, const UnsignedS Incr1,
										   const UnsignedS1D& Array2, const UnsignedS Incr2,
										   UnsignedS1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);

		/** See @ref CompareEqual() */
		static void				CompareEqual(const IntS1D& Array1, const UnsignedS Incr1,
										   const IntS1D& Array2, const UnsignedS Incr2,
										   IntS1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);

		/** See @ref CompareEqual() */
		static void				CompareEqual(const FloatS1D& Array1, const UnsignedS Incr1,
										   const FloatS1D& Array2, const UnsignedS Incr2,
										   FloatS1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);

		/** See @ref CompareEqual() */
		static void				CompareEqual(const UnsignedM1D& Array1, const UnsignedS Incr1,
										   const UnsignedM1D& Array2, const UnsignedS Incr2,
										   UnsignedM1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);

		/** See @ref CompareEqual() */
		static void				CompareEqual(const IntM1D& Array1, const UnsignedS Incr1,
										   const IntM1D& Array2, const UnsignedS Incr2,
										   IntM1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);

		/** See @ref CompareEqual() */
		static void				CompareEqual(const FloatM1D& Array1, const UnsignedS Incr1,
										   const FloatM1D& Array2, const UnsignedS Incr2,
										   FloatM1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);

		/**
		@par Synopsis
		
		- VP.CompareGreaterOrEqual(Array1, Incr1, Array2, Incr2, Array3, Incr3, Len)
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS1D\, IntS1D\, FloatS1D\, UnsignedM1D\, IntM1D\, FloatM1D Array1\, Array2 }
		     @cell{ I }
		     @cell{ An array of values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1\, Incr2\, Incr3 }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		  @startrow
		     @cell{ UnsignedS1D\, IntS1D\, FloatS1D\, UnsignedM1D\, IntM1D\, FloatM1D Array3 }
		     @cell{ O }
		     @cell{ A array of values where the result is put }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		@endtable
		
		@par Description
		
		The CompareGreaterOrEqual procedure compares two vectors, element-by-element,
		and returns the results to a third vector. The elements of Array1
		and Array2 are compared to each other: if the particular element
		of Array1 is less than the particular element of Array2, then
		a zero (0) is returned to the particular element of Array3.
		If the Array1 element is greater than or equal to the Array2
		element, a one (1) is returned to Array3.
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1\, Array2 }
		     @cell{ Array of input values }
		  @endrow
		  @startrow
		     @cell{ Array3 }
		     @cell{ Array of output values }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ gives the increment by which the array processing steps through Array1 }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ gives the increment by which the array processing steps through Array2 }
		  @endrow
		  @startrow
		     @cell{ Incr3 }
		     @cell{ gives the increment by which the array processing steps through Array3 }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ The number of elements to process }
		  @endrow
		@endtable
		
		@par Restrictions
		
		The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
		than the size of Array1. Len, Incr1 value must be greater than 0.
		
		@par Examples
		
		@code
IntS1D Array1(5);
//e.g. Array elements have values: 
// -4, 66, 133, 1, -7
IntS1D Array2(5), Array3(5);
//e.g. Array elements have values: 
// -4, 166, -133, 1, -76
// Example with increment value Incr1 = 1, Incr2 = 1 and number 
// of elements Len = 5
VP.CompareGreaterOrEqual(Array1, Incr1, Array2, Incr2, Array3, Incr3, Len);
//After call Array3 = {1, 0, 1, 1, 0}
		@endcode
		
		@par See Also
		
        - CompareEqual() - element-by-element compare equal
        - CompareGreater() - element-by-element compare greater
        - Merge() - select elements from one array or another depending on zero or non-zero values in selection array
        - Compress() - select elements from an array depending on non-zero values in selection array
        - @ref Type_Cond "Conditional Operators & BIFs"
		*/
		static void				CompareGreaterOrEqual(const UnsignedS1D& Array1, const UnsignedS Incr1,
										   const UnsignedS1D& Array2, const UnsignedS Incr2,
										   UnsignedS1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);

		/** See @ref CompareGreaterOrEqual() */
		static void				CompareGreaterOrEqual(const IntS1D& Array1, const UnsignedS Incr1,
										   const IntS1D& Array2, const UnsignedS Incr2,
										   IntS1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);

		/** See @ref CompareGreaterOrEqual() */
		static void				CompareGreaterOrEqual(const FloatS1D& Array1, const UnsignedS Incr1,
										   const FloatS1D& Array2, const UnsignedS Incr2,
										   FloatS1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);

		/** See @ref CompareGreaterOrEqual() */
		static void				CompareGreaterOrEqual(const UnsignedM1D& Array1, const UnsignedS Incr1,
										   const UnsignedM1D& Array2, const UnsignedS Incr2,
										   UnsignedM1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);

		/** See @ref CompareGreaterOrEqual() */
		static void				CompareGreaterOrEqual(const IntM1D& Array1, const UnsignedS Incr1,
										   const IntM1D& Array2, const UnsignedS Incr2,
										   IntM1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);

		/** See @ref CompareGreaterOrEqual() */
		static void				CompareGreaterOrEqual(const FloatM1D& Array1, const UnsignedS Incr1,
										   const FloatM1D& Array2, const UnsignedS Incr2,
										   FloatM1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);

		/**
		@par Synopsis
		
		- VP.CompareGreater (Array1, Incr1, Array2, Incr2, Array3, Incr3, Len)
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS1D\, IntS1D\, FloatS1D\, UnsignedM1D\, IntM1D\, FloatM1D Array1\, Array2 }
		     @cell{ I }
		     @cell{ An array of values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1\, Incr2\, Incr3 }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		  @startrow
		     @cell{ UnsignedS1D\, IntS1D\, FloatS1D\, UnsignedM1D\, IntM1D\, FloatM1D Array3 }
		     @cell{ O }
		     @cell{ A array of values where the result is put }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		@endtable
		
		@par Description
		
		The CompareGreater procedure compares two vectors, element-by-element,
		and returns the results to a third vector. The elements of Array1
		and Array2 are compared to each other: if the particular element
		of Array1 is less than or equal to the particular element of
		Array2, then a zero (0) is returned to the particular element
		of Array3. If the Array1 element is greater than the Array2
		element, a one (1) is returned to Array3.
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1\, Array2 }
		     @cell{ Array of input values }
		  @endrow
		  @startrow
		     @cell{ Array3 }
		     @cell{ Array of output values }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ gives the increment by which the array processing steps through Array1 }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ gives the increment by which the array processing steps through Array2 }
		  @endrow
		  @startrow
		     @cell{ Incr3 }
		     @cell{ gives the increment by which the array processing steps through Array3 }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ The number of elements to process }
		  @endrow
		@endtable
		
		@par Restrictions
		
		The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
		than the size of Array1. Len, Incr1 value must be greater than 0.
		
		@par Examples
		
		@code
IntS1D Array1(5);
//e.g. Array elements have values: 
// -4, 66, 133, 1, -7
IntS1D Array2(5), Array3(5);
//e.g. Array elements have values: 
// -4, 166, -133, 1, -76
// Example with increment value Incr1 = 1, Incr2 = 1 and number 
// of elements Len = 5
VP.CompareGreater(Array1, Incr1, Array2, Incr2, Array3, Incr3, Len);
//After call Array3 = {0, 0, 1, 0, 1}
		@endcode
		
		@par See Also
		
        - CompareEqual() - element-by-element compare equal
        - CompareGreaterOrEqual() - element-by-element compare greater or equal
        - Merge() - select elements from one array or another depending on zero or non-zero values in selection array
        - Compress() - select elements from an array depending on non-zero values in selection array
        - @ref Type_Cond "Conditional Operators & BIFs"
		*/
		static void				CompareGreater(const UnsignedS1D& Array1, const UnsignedS Incr1,
										   const UnsignedS1D& Array2, const UnsignedS Incr2,
										   UnsignedS1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);

		/** See @ref CompareGreater() */
		static void				CompareGreater(const IntS1D& Array1, const UnsignedS Incr1,
										   const IntS1D& Array2, const UnsignedS Incr2,
										   IntS1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);

		/** See @ref CompareGreater() */
		static void				CompareGreater(const FloatS1D& Array1, const UnsignedS Incr1,
										   const FloatS1D& Array2, const UnsignedS Incr2,
										   FloatS1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);

		/** See @ref CompareGreater() */
		static void				CompareGreater(const UnsignedM1D& Array1, const UnsignedS Incr1,
										   const UnsignedM1D& Array2, const UnsignedS Incr2,
										   UnsignedM1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);

		/** See @ref CompareGreater() */
		static void				CompareGreater(const IntM1D& Array1, const UnsignedS Incr1,
										   const IntM1D& Array2, const UnsignedS Incr2,
										   IntM1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);

		/** See @ref CompareGreater() */
		static void				CompareGreater(const FloatM1D& Array1, const UnsignedS Incr1,
										   const FloatM1D& Array2, const UnsignedS Incr2,
										   FloatM1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);

        /** @} COMPARE */
        
        /** @defgroup MATRIX Matrix Math
        @{
        @ingroup MATHAPIs
        */
		/**
		@par Synopsis
		
		- VP.MatrixMultiply(Array1, Incr1C, Incr1R, Array2, Incr2C, Incr2R, Array3, Incr3C, Incr3R, R1, C2, R2)
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ FloatS2D\, FloatM2D Array1\, Array2 }
		     @cell{ I }
		     @cell{ An array of values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS c_incr1C\, Incr1R\, Incr2C \, Incr2R\, Incr3C\, Incr3R\, R1\, C2\, R2 }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		  @startrow
		     @cell{ FloatS2D\, FloatM2D Array3 }
		     @cell{ O }
		     @cell{ A array of values where the result is put }
		  @endrow
		@endtable
		
		@par Description
		
		The arguments IncrNC and IncrNR are the column and row increments,
		respectively, for Array1, Array2, and Array3. The arguments R1
		and R2 are the number of rows in arrays 1 and 2, respectively;
		C2 is the number of columns in Array2 (the number of columns
		in Array1 is equal to the number of rows in Array2). The result
		matrix Array3 is of dimension R1 by C2. The dimensions of two-dimensional
		arrays are defined as [row,column].
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1\, Array2 }
		     @cell{ Array of input values }
		  @endrow
		  @startrow
		     @cell{ Array3 }
		     @cell{ Array of output values }
		  @endrow
		  @startrow
		     @cell{ IncrNC\, IncrNR }
		     @cell{ the column and row increments }
		  @endrow
		  @startrow
		     @cell{ R1 }
		     @cell{ number of rows in Array1 }
		  @endrow
		  @startrow
		     @cell{ R2 }
		     @cell{ number of rows in Array2 }
		  @endrow
		  @startrow
		     @cell{ C2 }
		     @cell{ number of columns in Array2 }
		  @endrow
		@endtable
		
		@par Restrictions
		
		The actual dimensions of the arrays do not
		matter, as long as they are large enough; R1, R2, and C2, and
		the individual array increments are used to determine the stride through the arrays. 
		
		Array1 must be of at least (Incr1R * R1 * Incr1C * R2) elements. 
		
		Array2 must be of at least: (R2 * Incr2R * C2 * Incr2C) elements.
		
		Array3 must be of at least (R1 * Incr3R * C2 * Incr3C) elements. 
		
		Array1, Array2, and Array3 must be of type float. R1, R2, and C2 are of any integer type.
		
		Neither Array1 nor Array2 may be the same array as Array3.
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
		than the size of Array<i>N</i> and ,IncrNC, IncrNR value must be greater than 0.
		
		@par Examples
		
		@code
FloatS2D Array1(3, 4);
//e.g. arr1 elements have values: 
//1.5, 2, 2.5, 3, 3.5, 4, 4.5, 5, 5.5, 6, 6.5, 7
FloatS2D Array2(4, 3), Array3(3, 3);
//e.g. arr2 elements have values: 
//-1, 2, -3, 4, -5, 6, -7, 8, -9, 10, -11, 12
// Example with increment value Incr1C = 1, Incr1R = 1, 
// Incr2C = 1, Incr2R = 1, Incr3C = 1, Incr3R = 1, R1 = 3, 
// C2 = 3, R2 = 4
VP.MatrixMultiply(Array1, 1, 1, Array2, 1, 1, Array3, 1, 1, 3, 3, 4);
//After call Array3 = {19, -20, 21, 31, -32, 33, 43, -44, 45}
		@endcode
		
		*/
		static void				MatrixMultiply(const FloatS2D& Array1, const UnsignedS Incr1C, const UnsignedS Incr1R,
									 const FloatS2D& Array2, const UnsignedS Incr2C, const UnsignedS Incr2R,
									 FloatS2DRef Array3, const UnsignedS Incr3C, const UnsignedS Incr3R, 
									 const UnsignedS R1, const UnsignedS C2, const UnsignedS R2);

		/** See @ref MatrixMultiply() */
		static void				MatrixMultiply(const FloatM2D& Array1, const UnsignedS Incr1C, const UnsignedS Incr1R,
									 const FloatM2D& Array2, const UnsignedS Incr2C, const UnsignedS Incr2R,
									 FloatM2DRef Array3, const UnsignedS Incr3C, const UnsignedS Incr3R, 
									 const UnsignedS R1, const UnsignedS C2, const UnsignedS R2);

        /** @} MATRIX */

        /** @addtogroup ARRANGE Array Pick and Place
        @{
        @ingroup MATHAPIs
        */
		/**
		@par Synopsis
		
		- VP.Gather(TableArray, Array1, Incr1, Array2, Incr2, Len)
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS1D\, IntS1D\, FloatS1D\, UnsignedM1D\, IntM1D\, FloatM1D TableArray }
		     @cell{ I }
		     @cell{ An array of input data }
		  @endrow
		  @startrow
		     @cell{ UnsignedS1D\, UnsignedM1D Array1 }
		     @cell{ I }
		     @cell{ An array of indexes for table_array }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1\, Incr2\, Len }
		     @cell{ I }
		     @cell{ Increments for Array1 and Array2 and loops count }
		  @endrow
		  @startrow
		     @cell{ UnsignedS1D\, IntS1D\, FloatS1D\, UnsignedM1D\, IntM1D\, FloatM1D Array2 }
		     @cell{ O }
		     @cell{ An array of values where the result is put }
		  @endrow
		@endtable
		
		@par Description
		
		The Gather routine performs an indirect addressing or table lookup.
		Values of Array1 become index offsets to TableArray for insertion into Array2. 
		
		Array2[n]=TableArray[(Array1[n])]. 
		
		Note that Len elements of the output array always get set, unlike
		the functionality of Scatter. Gather is the same as Index, except
		that Array1 is of integer type.
		A zero value in Array1 indexes the first value in TableArray.
		No checks are performed for the legality of index values in
		Array1 but they should be valid index offsets for table_array,
		from 0 to dimsize(TableArray) -1.
		
		Since the table TableArray cannot be overwritten, TableArray and Array2 cannot be the same array.
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ TableArray }
		     @cell{ Array of input values }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ Indices values for TableArray }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ Increment value by which the array processing steps through Array1 }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ Array of output values }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ Increment value by which the array processing steps through Array2 }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ Number of elements to process. }
		  @endrow
		@endtable
		
		@par Restrictions
		
		The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE - last array index must be less
		than the size of Array* and , Inc* value must be greater than 0.
		
		@par Examples
		
		@code
IntS1D TableArray(6), Array2(6);
//e.g. table_array elements have values: 
//-10, 20, -30, 40, -50, 60
UnsignedS1D Array1(6);
//e.g. array1 elements have values: 
//0, 1, 2, 3, 4, 5
// Example with increment value Incr1 = 1, Incr2 = 1 
VP.Gather(TableArray, Array1, Incr1, Array2, Incr2, 6);
//After call Array2 = {-10, 20, -30, 40, -50, 60}
		@endcode
		
		@par See Also
        
        - TableLookup() - table lookup with no interpolation
        - Index() - table lookup with no interpolation, float indices
		
		*/
		static void				Gather(const UnsignedS1D& TableArray,  
									   const UnsignedS1D& Array1, const UnsignedS Incr1, UnsignedS1DRef Array2, 
									   const UnsignedS Incr2, const UnsignedS Len);

		/** See @ref Gather() */
		static void				Gather(const IntS1D& TableArray,  
									   const UnsignedS1D& Array1, const UnsignedS Incr1, IntS1DRef Array2, 
									   const UnsignedS Incr2, const UnsignedS Len);

		/** See @ref Gather() */
		static void				Gather(const FloatS1D& TableArray,  
									   const UnsignedS1D& Array1, const UnsignedS Incr1, FloatS1DRef Array2, 
									   const UnsignedS Incr2, const UnsignedS Len);

		/** See @ref Gather() */
		static void 			Gather(const UnsignedM1D& TableArray,  
									   const UnsignedM1D& Array1, const UnsignedS Incr1,
									   UnsignedM1DRef Array2, const UnsignedS Incr2, const UnsignedS Len);

		/** See @ref Gather() */
		static void 			Gather(const IntM1D& TableArray,  
									   const UnsignedM1D& Array1, const UnsignedS Incr1, 
									   IntM1DRef Array2, const UnsignedS Incr2, const UnsignedS Len);

		/** See @ref Gather() */
		static void 			Gather(const FloatM1D& TableArray, 
									   const UnsignedM1D& Array1, const UnsignedS Incr1, 
									   FloatM1DRef Array2, const UnsignedS Incr2, const UnsignedS Len);

        /** @} ARRANGE */


        /** @addtogroup FILTER Filter and Window
        @{
        @ingroup MATHAPIs
        */
		/**
		@par Synopsis
		
		- VP.Convolution(Array1, Incr1, Len1, Array2, Incr2, Len2, Array3, Incr3, Len3);
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\, FloatM1D Array1 }
		     @cell{ I }
		     @cell{ An floating point array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len1 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\, FloatM1D Array2 }
		     @cell{ I }
		     @cell{ An floating point array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr2 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len2 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\, FloatM1D Array3 }
		     @cell{ O }
		     @cell{ An floating point array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr3 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len3 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		@endtable
		
		@par Description
		
		This procedure performs convolution between Array1and Array2
		and places the result in Array3. The three arrays involved are
		permitted to have different lengths, where the lengths must satisfy the requirement 
		
		Len1 = Len2 + Len3 - 1.
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ First array of input values. }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ Increment step of Array1 indices. }
		  @endrow
		  @startrow
		     @cell{ Len1 }
		     @cell{ Number of elements to process in Array1. }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ Second array of input values. }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ Increment step of Array2 indices. }
		  @endrow
		  @startrow
		     @cell{ Len2 }
		     @cell{ Number of elements to process in Array2. }
		  @endrow
		  @startrow
		     @cell{ Array3 }
		     @cell{ A one dimensional floating point array containing the convolved result. }
		  @endrow
		  @startrow
		     @cell{ Incr3 }
		     @cell{ Increment step of Array3 indices. }
		  @endrow
		  @startrow
		     @cell{ Len3 }
		     @cell{ Number of elements to process in Array3. }
		  @endrow
		@endtable
		
		@par Errors
		
		- #ERR_INVALID_PARAMETER - Number of elements to process in Array1
		is not equal to the sum of number of elements to process in
		Array2 and InputArray3 minus one.
		
		@par  Examples
		@code
FloatS1D PadSig(12); // input array
FloatS1D Filter(4); // input array
FloatS1D Result(9); // output array
VP.Convolution(PadSig, 1, 12, Filter, 1, 4, Result, 1, 9);
		@endcode
		@par See Also
		
		- Correlation() - Performs correlation.
		*/
		static void Convolution(const FloatS1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len1,
					const FloatS1D& Array2, const UnsignedS& Incr2, const UnsignedS& Len2,
					      FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len3);

		/** See @ref Convolution() */
		static void Convolution(const FloatM1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len1,
					const FloatM1D& Array2, const UnsignedS& Incr2, const UnsignedS& Len2,
					      FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len3);

		/**
		@par Synopsis
		
		- VP.Correlation(Array1, Incr1, Len1, Array2, Incr2, Len2, Array3, Incr3, Len3);
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\, FloatM1D Array1 }
		     @cell{ I }
		     @cell{ An floating point array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len1 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\, FloatM1D Array2 }
		     @cell{ I }
		     @cell{ An floating point array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr2 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len2 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\, FloatM1D Array3 }
		     @cell{ O }
		     @cell{ An floating point array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr3 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len3 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		@endtable
		
		@par Description
		
		This procedure performs correlation between Array1and Array2
		and places the result in Array3. The three arrays involved are
		permitted to have different lengths, where the lengths must satisfy the requirement 
		
		Len1 = Len2 + Len3 - 1.
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ First array of input values. }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ Increment step of Array1 indices. }
		  @endrow
		  @startrow
		     @cell{ Len1 }
		     @cell{ Number of elements to process in Array1. }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ Second array of input values. }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ Increment step of Array2 indices. }
		  @endrow
		  @startrow
		     @cell{ Len2 }
		     @cell{ Number of elements to process in Array2. }
		  @endrow
		  @startrow
		     @cell{ Array3 }
		     @cell{ A one dimensional floating point array containing the correlated result. }
		  @endrow
		  @startrow
		     @cell{ Incr3 }
		     @cell{ Increment step of Array3 indices. }
		  @endrow
		  @startrow
		     @cell{ Len3 }
		     @cell{ Number of elements to process in Array3. }
		  @endrow
		@endtable
		
		@par Errors
		
		- #ERR_INVALID_PARAMETER - Number of elements to process in Array1
		is not equal to the sum of number of elements to process in
		Array2 and InputArray3 minus one.
		
		@par Examples
		@code
FloatS1D PadSig(12); // input array
FloatS1D Filter(4); // input array
FloatS1D Result(9); // output array
VP.Convolution(PadSig, 1, 12, Filter, 1, 4, Result, 1, 9);
		@endcode
                
		@par See Also
		
        - @ref UTL_MATH::Correlation() "MATH.Correlation()" - Correlation without array stepping
		- Convolution() - Performs convolution
		*/
		static void Correlation(const FloatS1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len1,
					const FloatS1D& Array2, const UnsignedS& Incr2, const UnsignedS& Len2,
					      FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len3);

		/** See @ref Correlation() */
		static void Correlation(const FloatM1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len1,
					const FloatM1D& Array2, const UnsignedS& Incr2, const UnsignedS& Len2,
					      FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len3);

        /** @} FILTER */

        /** @addtogroup BITS Bit Manipulation
        @{
        @ingroup MATHAPIs
        */
		/**
		@par Synopsis
		
		- VP.And(Array1, Incr1, Array2, Incr2, Array3, Incr3, Len);
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\, IntM1D\, UnsignedM1D Array1 }
		     @cell{ I }
		     @cell{ A one-dimensional array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\, IntM1D\, UnsignedM1D Array2 }
		     @cell{ I }
		     @cell{ A one-dimensional array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr2 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\, IntM1D\, UnsignedM1D Array3 }
		     @cell{ O }
		     @cell{ A one-dimensional array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr3 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		@endtable
		
		@par Description
		
		This procedure ANDs the selected elements of Array1 and Array2
		bit-by-bit, and puts the results in designated elements of Array3.
		The arguments Array1 Array2 and Array3 must all be of the same
		type, either integer or unsigned int.
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ First array of input values. }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ Increment step of Array1 indices. }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ Second array of input values. }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ Increment step of Array2 indices. }
		  @endrow
		  @startrow
		     @cell{ Array3 }
		     @cell{ A one dimensional array containing the result. }
		  @endrow
		  @startrow
		     @cell{ Incr3 }
		     @cell{ Increment step of Array3 indices. }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ Number of elements to process in Array3. }
		  @endrow
		@endtable
		
		@par Errors
		
		- #ERR_PARAMETER_OUT_OF_RANGE - last array index of arrays must
		be less than the sizes of arrays, and Len value must be greater than 0.
		
		@par Examples
		
		@code
IntS1D Array1(7); // input array
IntS1D Array2(12); // input array
IntS1D Output(16); // output array
VP.And(Array1, 2, Array2, 3, Output, 4, 4);
		@endcode
		
		@par See Also
		
		- Or() - Performs bitwise OR
		- XOr() - Preforms bitwise XOR
        - @ref Type_Bitwise "Bitwise Operators & BIFs"
		*/
		static void And(const IntS1D& Array1, const UnsignedS& Incr1,
					const IntS1D& Array2, const UnsignedS& Incr2, 
					      IntS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len3);

		/** See @ref And() */
		static void And(const UnsignedS1D& Array1, const UnsignedS& Incr1,
					const UnsignedS1D& Array2, const UnsignedS& Incr2, 
					      UnsignedS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len3);

		/** See @ref And() */
		static void And(const IntM1D& Array1, const UnsignedS& Incr1,
					const IntM1D& Array2, const UnsignedS& Incr2,
					      IntM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len3);

		/** See @ref And() */
		static void And(const UnsignedM1D& Array1, const UnsignedS& Incr1,
					const UnsignedM1D& Array2, const UnsignedS& Incr2,
					      UnsignedM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);


		/**
		@par Synopsis
		
		- VP.Or(Array1, Incr1, Array2, Incr2, Array3, Incr3, Len);
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\, IntM1D\, UnsignedM1D Array1 }
		     @cell{ I }
		     @cell{ A one-dimensional array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\, IntM1D\, UnsignedM1D Array2 }
		     @cell{ I }
		     @cell{ A one-dimensional array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr2 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\, IntM1D\, UnsignedM1D Array3 }
		     @cell{ O }
		     @cell{ A one-dimensional array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr3 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		@endtable
		
		@par Description
		
		This procedure ORs the selected elements of Array1 and Array2
		bit-by-bit, and puts the results in designated elements of Array3.
		The arguments Array1 Array2 and Array3 must all be of the same
		type, either integer or unsigned int.
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ First array of input values. }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ Increment step of Array1 indices. }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ Second array of input values. }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ Increment step of Array2 indices. }
		  @endrow
		  @startrow
		     @cell{ Array3 }
		     @cell{ A one dimensional array containing the result. }
		  @endrow
		  @startrow
		     @cell{ Incr3 }
		     @cell{ Increment step of Array3 indices. }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ Number of elements to process in Array3. }
		  @endrow
		@endtable
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE - last array index of arrays must
		be less than the sizes of arrays, and Len value must be greater than 0.
		
		@par Examples
		
		@code
IntS1D Array1(12); // input array
IntS1D Array2(8); // input array
IntS1D Output(16); // output array
VP.Or(Array1, 3, Array2, 2, Output, 4, 4);
		@endcode
		
		@par See Also
        - And() - Performs bitwise AND
        - XOr() - Preforms bitwise XOR
        - @ref Type_Bitwise "Bitwise Operators & BIFs"
		*/
		static void Or(const IntS1D& Array1, const UnsignedS& Incr1,
					const IntS1D& Array2, const UnsignedS& Incr2, 
						  IntS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len3);

		/** See @ref Or() */
		static void Or(const UnsignedS1D& Array1, const UnsignedS& Incr1,
					const UnsignedS1D& Array2, const UnsignedS& Incr2, 
						  UnsignedS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len3);

		/** See @ref Or() */
		static void Or(const IntM1D& Array1, const UnsignedS& Incr1,
					const IntM1D& Array2, const UnsignedS& Incr2,
						  IntM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len3);

		/** See @ref Or() */
		static void Or(const UnsignedM1D& Array1, const UnsignedS& Incr1,
					const UnsignedM1D& Array2, const UnsignedS& Incr2,
						  UnsignedM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);

		/**
		@par Synopsis
		
		- VP.XOr(Array1, Incr1, Array2, Incr2, Array3, Incr3, Len);
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\, IntM1D\, UnsignedM1D Array1 }
		     @cell{ I }
		     @cell{ A one-dimensional array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\, IntM1D\, UnsignedM1D Array1 }
		     @cell{ I }
		     @cell{ A one-dimensional array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr2 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\, IntM1D\, UnsignedM1D Array3 }
		     @cell{ O }
		     @cell{ A one-dimensional array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr3 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		@endtable
		
		@par Description
		
		This procedure XORs the selected elements of Array1 and Array2
		bit-by-bit, and puts the results in designated elements of Array3.
		The arguments Array1 Array2 and Array3 must all be of the same
		type, either integer or unsigned int.
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ First array of input values. }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ Increment step of Array1 indices. }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ Second array of input values. }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ Increment step of Array2 indices. }
		  @endrow
		  @startrow
		     @cell{ Array3 }
		     @cell{ A one dimensional array containing the result. }
		  @endrow
		  @startrow
		     @cell{ Incr3 }
		     @cell{ Increment step of Array3 indices. }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ Number of elements to process in Array3. }
		  @endrow
		@endtable
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE - last array index of arrays must
		be less than the sizes of arrays, and Len value must be greater than 0.
		
		@par Examples
		
		@code
IntS1D Array1(15); // input array
IntS1D Array2(8); // input array
IntS1D Output(16); // output array
VP.XOr(Array1, 4, Array2, 2, Output, 4, 4);
		@endcode
		
		@par See Also
		
		- And() - Performs bitwise And
		- Or() - Preforms bitwise Or
        - @ref Type_Bitwise "Bitwise Operators & BIFs"
		*/
		static void XOr(const IntS1D& Array1, const UnsignedS& Incr1,
					const IntS1D& Array2, const UnsignedS& Incr2, 
						  IntS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len3);

		/** See @ref XOr() */
		static void XOr(const UnsignedS1D& Array1, const UnsignedS& Incr1,
					const UnsignedS1D& Array2, const UnsignedS& Incr2, 
						  UnsignedS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len3);

		/** See @ref XOr() */
		static void XOr(const IntM1D& Array1, const UnsignedS& Incr1,
					const IntM1D& Array2, const UnsignedS& Incr2,
						  IntM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len3);

		/** See @ref XOr() */
		static void XOr(const UnsignedM1D& Array1, const UnsignedS& Incr1,
					const UnsignedM1D& Array2, const UnsignedS& Incr2,
						  UnsignedM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);

		/**
		@par Synopsis
		
		- VP.LeftShift(Shift, Array1, Incr1, Array2, Incr2, Len);
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ IntS Shift }
		     @cell{ I }
		     @cell{ An integer value. }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\, IntM1D\, UnsignedM1D Array1 }
		     @cell{ I }
		     @cell{ A one-dimensional array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\, IntM1D\, UnsignedM1D Array2 }
		     @cell{ O }
		     @cell{ A one-dimensional array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr2 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		@endtable
		
		@par Description
		
        This procedure performs a left shift, by Shift bits, of the
        selected elements of Array1, and puts the results into
        designated elements of Array2. Array2 and Array2 must be of
        type integer or unsigned int. Shift must be in the range 0 to
        32.

		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Shift }
		     @cell{ Number of bits the bit pattern to be shifted left. }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ An array of input values. }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ Increment step of Array1 indices. }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ A one dimensional array containing the result. }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ Increment step of Array2 indices. }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ Number of elements to process. }
		  @endrow
		@endtable
		
		@par Errors
		
		         - #ERR_PARAMETER_OUT_OF_RANGE - last array index of arrays
		must be less than the sizes of arrays. Len value must be greater
		than 0. Shift must be in range 0 to 32.
		
		@par Examples
		
		@code
IntS1D Array1(15); // input array
IntS1D Output(16); // output array
VP.LeftShift(5, Array1, 4, Output, 4, 4);
		@endcode
		
		@par See Also
		
		- RightShift() - Performs right shift.
        - @ref Type_Bitwise "Bitwise Operators & BIFs"
		*/
		static void LeftShift(const IntS& Shift, const IntS1D& Array1, const UnsignedS& Incr1,					
					      IntS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);


		/** See @ref LeftShift() */
		static void LeftShift(const IntS& Shift, const UnsignedS1D& Array1, const UnsignedS& Incr1,
					      UnsignedS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);


		/** See @ref LeftShift() */
		static void LeftShift(const IntS& Shift, const IntM1D& Array1, const UnsignedS& Incr1,					
					      IntM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);


		/** See @ref LeftShift() */
		static void LeftShift(const IntS& Shift, const UnsignedM1D& Array1, const UnsignedS& Incr1,
					      UnsignedM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);


		/**
		@par Synopsis
		
		- VP.RightShift(Shift, Array1, Incr1, Array2, Incr2, Len);
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ IntS Shift }
		     @cell{ I }
		     @cell{ An integer value. }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\, IntM1D\, UnsignedM1D Array1 }
		     @cell{ I }
		     @cell{ A one-dimensional array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\, IntM1D\, UnsignedM1D Array2 }
		     @cell{ O }
		     @cell{ A one-dimensional array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr2 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		@endtable
		
		@par Description
		
		This procedure performs a right shift, by Shift bits, of the
		selected elements of Array1, and puts the results into designated
		elements of Array2. Array1 and Array2 must be of type integer
		or unsigned int. If the type is unsigned, the vacated left bits
		are set to 0. Otherwise, they are filled with copies of the sign bit.
		
		Shift must be in the range 0 to 32.
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Shift }
		     @cell{ Number of bits the bit pattern to be shifted right. }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ An array of input values. }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ Increment step of Array1 indices. }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ A one dimensional array containing the result. }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ Increment step of Array2 indices. }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ Number of elements to process. }
		  @endrow
		@endtable
		
		@par Errors
		
		         - #ERR_PARAMETER_OUT_OF_RANGE - last array index of arrays
		must be less than the sizes of arrays. Len value must be greater
		than 0. Shift must be in range 0 to 32.
		
		@par Examples
		
		@code
IntS1D Array1(15); // input array
IntS1D Output(16); // output array
VP.RightShift(5, Array1, 4, Output, 4, 4);
		@endcode
		
		@par See Also
		
		- LeftShift() - Performs left shift
        - @ref Type_Bitwise "Bitwise Operators & BIFs"
		*/
		static void RightShift(const IntS& Shift, const IntS1D& Array1, const UnsignedS& Incr1,					
						  IntS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);


		/** See @ref RightShift() */
		static void RightShift(const IntS& Shift, const UnsignedS1D& Array1, const UnsignedS& Incr1,
						  UnsignedS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);


		/** See @ref RightShift() */
		static void RightShift(const IntS& Shift, const IntM1D& Array1, const UnsignedS& Incr1,					
						  IntM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);


		/** See @ref RightShift() */
		static void RightShift(const IntS& Shift, const UnsignedM1D& Array1, const UnsignedS& Incr1,
						  UnsignedM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);

        /** @} BITS */

        /** @addtogroup BOUND Bounding and Clipping
        @{
        @ingroup MATHAPIs
        */
		/**
		@par Synopsis
		
		- VP.Bound(Array1, Incr1, Array2, Incr2, Array3, Incr3, Len);
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, FloatS1D\, IntM1D\, FloatM1D Array1 }
		     @cell{ I }
		     @cell{ A one-dimensional array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, FloatS1D\, IntM1D\, FloatM1D Array2 }
		     @cell{ I }
		     @cell{ A one-dimensional array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr2 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, FloatS1D\, IntM1D\, FloatM1D Array3 }
		     @cell{ O }
		     @cell{ A one-dimensional array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr3 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		@endtable
		
		@par Description
		
		This procedure sets designated elements of Array3 to the smaller
		of the absolute values of the selected element of Array1 or
		Array2, with the sign of the element of Array1.
		
		The procedure output is the input Array1 limited to the bipolar
		bounds specified in Array2. All elements of Array2 should be positive.
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ First array of input values. }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ Increment step of Array1 indices. }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ Second array of input values. }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ Increment step of Array2 indices. }
		  @endrow
		  @startrow
		     @cell{ Array3 }
		     @cell{ A one dimensional array containing the result. }
		  @endrow
		  @startrow
		     @cell{ Incr3 }
		     @cell{ Increment step of Array3 indices. }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ Number of elements to process in Array3. }
		  @endrow
		@endtable
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE - last array index of arrays must
		be less than the sizes of arrays, and Len value must be greater than 0.
		
		- #ERR_INVALID_PARAMETER - All elements of Array2 should be positive.
		
		@par Examples
		
		@code
IntS1D Array1(12); // input array
IntS1D Array2(8); // input array
IntS1D Output(16); // output array
VP.Bound(Array1, 3, Array2, 2, Output, 4, 4);
		@endcode
		
		@par See Also
		
		- InverseBound() - Performs inverse bounding.
		*/
		static void Bound(const IntS1D& Array1, const UnsignedS& Incr1,
				   const IntS1D& Array2, const UnsignedS& Incr2, 
				   IntS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);


		/** See @ref Bound() */
		static void Bound(const FloatS1D& Array1, const UnsignedS& Incr1,
				   const FloatS1D& Array2, const UnsignedS& Incr2, 
				   FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);


		/** See @ref Bound() */
		static void Bound(const IntM1D& Array1, const UnsignedS& Incr1,
				   const IntM1D& Array2, const UnsignedS& Incr2,
				   IntM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);		


		/** See @ref Bound() */
		static void Bound(const FloatM1D& Array1, const UnsignedS& Incr1,
				   const FloatM1D& Array2, const UnsignedS& Incr2,
				   FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);

		/**
		@par Synopsis
		
		- VP.InverseBound(Array1, Incr1, Array2, Incr2, Array3, Incr3, Len);
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, FloatS1D\, IntM1D\, FloatM1D Array1 }
		     @cell{ I }
		     @cell{ A one-dimensional array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, FloatS1D\, IntM1D\, FloatM1D Array2 }
		     @cell{ I }
		     @cell{ A one-dimensional array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr2 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, FloatS1D\, IntM1D\, FloatM1D Array3 }
		     @cell{ O }
		     @cell{ A one-dimensional array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr3 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		@endtable
		
		@par Description
		
		This procedure sets designated elements of Array3 to the larger
		of the absolute values of the selected element of Array1 or
		Array2, with the sign of the element of Array1.
		
		The procedure output is the input Array1 limited to outside
		of the bipolar bounds specified in Array2. Array2 can be thought
		of as specifying a forbidden zone within which no signal is
		allowed. All elements of Array2 should be positive.
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ First array of input values. }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ Increment step of Array1 indices. }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ Second array of input values. }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ Increment step of Array2 indices. }
		  @endrow
		  @startrow
		     @cell{ Array3 }
		     @cell{ A one dimensional array containing the result. }
		  @endrow
		  @startrow
		     @cell{ Incr3 }
		     @cell{ Increment step of Array3 indices. }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ Number of elements to process in Array3. }
		  @endrow
		@endtable
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE - last array index of arrays must
		be less than the sizes of arrays, and Len value must be greater than 0.
		
		- #ERR_INVALID_PARAMETER - All elements of Array2 should be positive.
		
		@par Examples
		
		@code
IntS1D Array1(12); // input array
IntS1D Array2(8); // input array
IntS1D Output(16); // output array
VP.InverseBound(Array1, 3, Array2, 2, Output, 4, 4);
		@endcode
		
		@par See Also
		
		- Bound() - Performs bounding.
		*/
		static void InverseBound(const IntS1D& Array1, const UnsignedS& Incr1,
				   const IntS1D& Array2, const UnsignedS& Incr2, 
				   IntS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);


		/** See @ref InverseBound() */
		static void InverseBound(const FloatS1D& Array1, const UnsignedS& Incr1,
				   const FloatS1D& Array2, const UnsignedS& Incr2, 
				   FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);


		/** See @ref InverseBound() */
		static void InverseBound(const IntM1D& Array1, const UnsignedS& Incr1,
				   const IntM1D& Array2, const UnsignedS& Incr2,
				   IntM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);


		/** See @ref InverseBound() */
		static void InverseBound(const FloatM1D& Array1, const UnsignedS& Incr1,
				   const FloatM1D& Array2, const UnsignedS& Incr2,
				   FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);

		/**
		@par Synopsis
		
		- VP.SMax(Scl, Array1, Incr1, Array2, Incr2, Len);
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ IntS\, UnsignedS\, FloatS Scl }
		     @emptycell
		     @cell{ A scalar value. }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\, FloatS1D\, IntM1D\, UnsignedM1D\, FloatM1D Array1 }
		     @cell{ I }
		     @cell{ A one-dimensional array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\, FloatS1D\, IntM1D\, UnsignedM1D\, FloatM1D Array2 }
		     @cell{ O }
		     @cell{ A one-dimensional array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr2 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		@endtable
		
		@par Description
		
		This procedure sets designated slots of Array2 to the selected
		value of Array1, lower-bounded by the value of Scl. Array1,
		Array2 arrays and Scl must be of that same type.
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Scl }
		     @cell{ Boundary value. }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ First array of input values. }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ Increment step of Array1 indices. }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ A one dimensional array containing the result. }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ Increment step of Array2 indices. }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ Number of elements to process in Array2. }
		  @endrow
		@endtable
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE - last array index of arrays must
		be less than the sizes of arrays, and Len value must be greater than 0.
		
		@par Examples
		
		@code
IntS Scl;
IntS1D Array(12); // input array
IntS1D Output(16); // output array
VP.SMax(Scl, Array, 3, Output, 4, 4);
		@endcode
		
		@par See Also
		
		- SMin() - Elements upper-bounded by scalar.
		*/
		static void SMax(const IntS& Scl, const IntS1D& Array1, const UnsignedS& Incr1,					
					      IntS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);


		/** See @ref SMax() */
		static void SMax(const UnsignedS& Scl, const UnsignedS1D& Array1, const UnsignedS& Incr1,					
					      UnsignedS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);


		/** See @ref SMax() */
		static void SMax(const FloatS& Scl, const FloatS1D& Array1, const UnsignedS& Incr1,					
					      FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);


		/** See @ref SMax() */
		static void SMax(const IntS& Scl, const IntM1D& Array1, const UnsignedS& Incr1,					
					      IntM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);


		/** See @ref SMax() */
		static void SMax(const UnsignedS& Scl, const UnsignedM1D& Array1, const UnsignedS& Incr1,					
					      UnsignedM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);


		/** See @ref SMax() */
		static void SMax(const FloatS& Scl, const FloatM1D& Array1, const UnsignedS& Incr1,					
					      FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);

		/**
		@par Synopsis
		
		- VP.SMin(Scl, Array1, Incr1, Array2, Incr2, Len);
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ IntS\, UnsignedS\, FloatS Scl }
		     @emptycell
		     @cell{ A scalar value. }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\, FloatS1D\, IntM1D\, UnsignedM1D\, FloatM1D Array1 }
		     @cell{ I }
		     @cell{ A one-dimensional array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\, FloatS1D\, IntM1D\, UnsignedM1D\, FloatM1D Array2 }
		     @cell{ O }
		     @cell{ A one-dimensional array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr2 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		@endtable
		
		@par Description
		
		This procedure sets designated slots of Array2 to the selected
		value of Array1, upper-bounded by the value of Scl. Array1,
		Array2 arrays and Scl must be of that same type.
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Scl }
		     @cell{ Boundary value. }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ First array of input values. }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ Increment step of Array1 indices. }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ A one dimensional array containing the result. }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ Increment step of Array2 indices. }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ Number of elements to process in Array2. }
		  @endrow
		@endtable
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE - last array index of arrays must
		be less than the sizes of arrays, and Len value must be greater than 0.
		
		@par Examples
		
		@code
IntS Scl;
IntS1D Array(12); // input array
IntS1D Output(16); // output array
VP.SMin(Scl, Array, 3, Output, 4, 4);
		@endcode
		
		@par See Also
		
		- SMax() - Elements lower-bounded by scalar.

		*/
		static void SMin(const IntS& Scl, const IntS1D& Array1, const UnsignedS& Incr1,					
					      IntS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);


		/** See @ref SMin() */
		static void SMin(const UnsignedS& Scl, const UnsignedS1D& Array1, const UnsignedS& Incr1,					
					      UnsignedS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);


		/** See @ref SMin() */
		static void SMin(const FloatS& Scl, const FloatS1D& Array1, const UnsignedS& Incr1,					
					      FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);


		/** See @ref SMin() */
		static void SMin(const IntS& Scl, const IntM1D& Array1, const UnsignedS& Incr1,					
					      IntM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);


		/** See @ref SMin() */
		static void SMin(const UnsignedS& Scl, const UnsignedM1D& Array1, const UnsignedS& Incr1,					
					      UnsignedM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);


		/** See @ref SMin() */
		static void SMin(const FloatS& Scl, const FloatM1D& Array1, const UnsignedS& Incr1,					
					      FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);

        /** @} BOUND */

        /** @addtogroup ARRANGE Array Pick and Place
        @{
        @ingroup MATHAPIs
        */
		/**
		@par Synopsis
		
		- VP.Compress(Array1, Incr1, Array2, Incr2, Array3, Incr3, Len);
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\, FloatS1D\, IntM1D\, UnsignedM1D\, FloatM1D Array1 }
		     @cell{ I }
		     @cell{ A one-dimensional array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\, FloatS1D\, IntM1D\, UnsignedM1D\, FloatM1D Array2 }
		     @cell{ I }
		     @cell{ A one-dimensional array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr2 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\, FloatS1D\, IntM1D\, UnsignedM1D\, FloatM1D Array3 }
		     @cell{ O }
		     @cell{ A one-dimensional array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr3 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		@endtable
		
		@par Description
		
        This procedure selects elements to be loaded into Array3 from
        corresponding elements in Array1, based on the value of
        elements in Array2. If the element of Array2 is non-zero, then
        the corresponding element of Array1 will be loaded into the
        next unloaded element of Array3. If the value of the Array2
        element is 0.0, then Array3 will remain unchanged, and its
        pointer un-incremented. Len is the number of elements of Array2
        to search for nonzero values. 
        
        Note that Array3 may have fewer
        than Len elements changed, if any values in Array2 are 0.0.

		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ First array of input values. }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ Increment step of Array1 indices. }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ Second array of input values. }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ Increment step of Array2 indices. }
		  @endrow
		  @startrow
		     @cell{ Array3 }
		     @cell{ A one dimensional array containing the result. }
		  @endrow
		  @startrow
		     @cell{ Incr3 }
		     @cell{ Increment step of Array3 indices. }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ Number of elements to process in Array3. }
		  @endrow
		@endtable
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE - last array index of arrays must
		be less than the sizes of arrays, and Len value must be greater than 0.
		
		@par Examples
		
		@code
IntS1D Array1(12); // input array
IntS1D Array2(8); // input array
IntS1D Output(16); // output array
VP.Compress(Array1, 3, Array2, 2, Output, 4, 4);
		@endcode
		
		@par See Also
		
        - CompareEqual() - element-by-element compare equal
        - CompareGreaterOrEqual() - element-by-element compare greater or equal
        - CompareGreater() - element-by-element compare greater
        - Merge() - select elements from one array or another depending on zero or non-zero values in selection array
		*/
		static void Compress(const IntS1D& Array1, const UnsignedS& Incr1,
					const IntS1D& Array2, const UnsignedS& Incr2, 
					      IntS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);


		/** See @ref Compress() */
		static void Compress(const UnsignedS1D& Array1, const UnsignedS& Incr1,
					const UnsignedS1D& Array2, const UnsignedS& Incr2, 
					      UnsignedS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);


		/** See @ref Compress() */
		static void Compress(const FloatS1D& Array1, const UnsignedS& Incr1,
					const FloatS1D& Array2, const UnsignedS& Incr2, 
					      FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);


		/** See @ref Compress() */
		static void Compress(const IntM1D& Array1, const UnsignedS& Incr1,
					const IntM1D& Array2, const UnsignedS& Incr2,
					      IntM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);


		/** See @ref Compress() */
		static void Compress(const UnsignedM1D& Array1, const UnsignedS& Incr1,
					const UnsignedM1D& Array2, const UnsignedS& Incr2,
					      UnsignedM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);


		/** See @ref Compress() */
		static void Compress(const FloatM1D& Array1, const UnsignedS& Incr1,
					const FloatM1D& Array2, const UnsignedS& Incr2,
					      FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);


		/**
		@par Synopsis
		
		- VP.Scatter(Array1, Incr1, Array2, Incr2, Array3, Len);
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\,FloatS1D\, IntM1D\, UnsignedM1D\, FloatM1D Array1 }
		     @cell{ I }
		     @cell{ A one-dimensional array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\, FloatS1D\, IntM1D\, UnsignedM1D\, FloatM1D Array2 }
		     @cell{ I }
		     @cell{ A one-dimensional array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr2 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\, FloatS1D\, IntM1D\, UnsignedM1D\, FloatM1D Array3 }
		     @cell{ O }
		     @cell{ A one-dimensional array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		@endtable
		
		@par Description
		
		This procedure uses an array of integers Array2 to assign values from Array1 for insertion into Array3:
		@code
Array3 [Array2 [n]] = Array1 [n]
        @endcode         
        Note that Len elements of the input array always set an output
        array location, but that nothing prevents locations in Array3
        being set redundantly or not set at all.
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ An array of input values. }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ Increment step of Array1 indices. }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ An array of index offsets for array Array3 }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ Increment step of Array2 indices. }
		  @endrow
		  @startrow
		     @cell{ Array3 }
		     @cell{ A one dimensional array containing the result. }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ Number of elements to process in Array3. }
		  @endrow
		@endtable
		
		@par Errors
		
		- #ERR_PARAMETER_OUT_OF_RANGE - The contents of Array2 must be
		valid array index offsets for array Array3, and Len value must be greater than 0.
		
		@par Examples
		
		@code
IntS1D Array1(12); // input array
IntS1D Array2(8); // input array
IntS1D Output(16); // output array
VP.Scatter(Array1, 3, Array2, 2, Output, 4);
		@endcode
		
		@par See Also
		
		- ScatteredAdd() - Performs scattered add.
		*/
		static void Scatter(const IntS1D& Array1, const UnsignedS& Incr1,
					const UnsignedS1D& Array2, const UnsignedS& Incr2, 
					      IntS1DRef Array3, const UnsignedS& Len);


		/** See @ref Scatter() */
		static void Scatter(const UnsignedS1D& Array1, const UnsignedS& Incr1,
					const UnsignedS1D& Array2, const UnsignedS& Incr2, 
					      UnsignedS1DRef Array3, const UnsignedS& Len);


		/** See @ref Scatter() */
		static void Scatter(const FloatS1D& Array1, const UnsignedS& Incr1,
					const UnsignedS1D& Array2, const UnsignedS& Incr2, 
					      FloatS1DRef Array3, const UnsignedS& Len);


		/** See @ref Scatter() */
		static void Scatter(const IntM1D& Array1, const UnsignedS& Incr1,
					const UnsignedM1D& Array2, const UnsignedS& Incr2,
					      IntM1DRef Array3, const UnsignedS& Len);


		/** See @ref Scatter() */
		static void Scatter(const UnsignedM1D& Array1, const UnsignedS& Incr1,
					const UnsignedM1D& Array2, const UnsignedS& Incr2,
					      UnsignedM1DRef Array3, const UnsignedS& Len);


		/** See @ref Scatter() */
		static void Scatter(const FloatM1D& Array1, const UnsignedS& Incr1,
					const UnsignedM1D& Array2, const UnsignedS& Incr2,
					      FloatM1DRef Array3, const UnsignedS& Len);

		/**
		@par Synopsis
		
		- VP.ScatteredAdd(Array1, Incr1, Array2, Incr2, Array3, Len);
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\,FloatS1D\, IntM1D\, UnsignedM1D\, FloatM1D Array1 }
		     @cell{ I }
		     @cell{ A one-dimensional array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\, FloatS1D\, IntM1D\, UnsignedM1D\, FloatM1D Array2 }
		     @cell{ I }
		     @cell{ A one-dimensional array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr2 }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\, FloatS1D\, IntM1D\, UnsignedM1D\, FloatM1D Array3 }
		     @cell{ O }
		     @cell{ A one-dimensional array. }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer value. }
		  @endrow
		@endtable
		
		@par Description
		
        This procedure uses an array of integers Array2 to assign
        values from Array1 to be added to Array3:
        @code
Array3 [Array2 [n]] = Array3 [Array2 [n]] + Array1 [n]
		@endcode
		Note that Len elements of the input array always cause an addition
		to an output array Array3 location, but that nothing prevents
		locations in Array3 being set redundantly or not set at all.
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ An array of input values. }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ Increment step of Array1 indices. }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ An array of index offsets for array Array3 }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ Increment step of Array2 indices. }
		  @endrow
		  @startrow
		     @cell{ Array3 }
		     @cell{ A one dimensional array containing the result. }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ Number of elements to process in Array3. }
		  @endrow
		@endtable
		
		@par Errors
		
		- #ERR_PARAMETER_OUT_OF_RANGE - The contents of Array2 must be
		valid array index offsets for array Array3, and Len value must be greater than 0.
		
		@par Examples
		
		@code
IntS1D Array1(12); // input array
IntS1D Array2(8); // input array
IntS1D Output(16); // output array
VP.ScatteredAdd(Array1, 3, Array2, 2, Output, 4);
		@endcode
		
		@par See Also
		
		- Scatter() - Performs scattered insertion.
		*/
		static void ScatteredAdd(const IntS1D& Array1, const UnsignedS& Incr1,
					const UnsignedS1D& Array2, const UnsignedS& Incr2, 
					      IntS1DRef Array3, const UnsignedS& Len);


		/** See @ref ScatteredAdd() */
		static void ScatteredAdd(const UnsignedS1D& Array1, const UnsignedS& Incr1,
					const UnsignedS1D& Array2, const UnsignedS& Incr2, 
					      UnsignedS1DRef Array3, const UnsignedS& Len);


		/** See @ref ScatteredAdd() */
		static void ScatteredAdd(const FloatS1D& Array1, const UnsignedS& Incr1,
					const UnsignedS1D& Array2, const UnsignedS& Incr2, 
					      FloatS1DRef Array3, const UnsignedS& Len);


		/** See @ref ScatteredAdd() */
		static void ScatteredAdd(const IntM1D& Array1, const UnsignedS& Incr1,
					const UnsignedM1D& Array2, const UnsignedS& Incr2,
					      IntM1DRef Array3, const UnsignedS& Len);


		/** See @ref ScatteredAdd() */
		static void ScatteredAdd(const UnsignedM1D& Array1, const UnsignedS& Incr1,
					const UnsignedM1D& Array2, const UnsignedS& Incr2,
					      UnsignedM1DRef Array3, const UnsignedS& Len);


		/** See @ref ScatteredAdd() */
		static void ScatteredAdd(const FloatM1D& Array1, const UnsignedS& Incr1,
					const UnsignedM1D& Array2, const UnsignedS& Incr2,
					      FloatM1DRef Array3, const UnsignedS& Len);

		
		/**
		@par Synopsis
		
		- VP.Move(Array1,Incr1, Array2, Incr2, Len);
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\,FloatS1D\, IntM1D\,UnsignedM1D\,FloatM1D Array1 }
		     @cell{ I }
		     @cell{ An array of input }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\,FloatS1D\, IntM1D\,UnsignedM1D\,FloatM1D Array2 }
		     @cell{ O }
		     @cell{ An array of output values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr2 }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		@endtable
		
		@par Description
		
		 
		The Move procedure copies selected elements of Array1 into
		designated slots of Array2.
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ Array of input values }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ Increment value by which the array processing steps through Array1 }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ Array of output values }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ Increment value by which the array processing steps through Array2 }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ Number of elements to process. }
		  @endrow
		@endtable
		
		@par Restrictions
		
		The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE   last array index must be less
		than the sizes of Array<i>N</i>;  Incr1, Incr2, Len values must be
		greater than 0;  Array<i>N</i> size must greater than 0.
		
		@par Examples
		
		@code
FloatS1D Array1(100); // input array
FloatS1D Array2(40); // output array
VP.Move(Array1,4,Array2,1,20);
// copies 20 points of data into 'Array2'. The data moves an every 
// fourth element (0,4,8,12, etc.) of the array 'Array1', into the 
// first 20 elements of 'Array2'
		@endcode
		
		@par See Also
        
		- Pick() - Copy elements, with starting indices
		- PickElements() - Copy elements, with starting indices, wrapping
		- PickSegments() - Copy segments
		- ExpandSegments() - Produce spaced segments
		*/
		static  void Move(const IntS1D& Array1,const UnsignedS& Incr1,IntS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

		/** See @ref Move() */
		static  void Move(const UnsignedS1D& Array1,const UnsignedS& Incr1,UnsignedS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

		/** See @ref Move() */
		static  void Move(const FloatS1D& Array1,const UnsignedS& Incr1,FloatS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

		/** See @ref Move() */
		static  void Move(const IntM1D& Array1,const UnsignedS& Incr1,IntM1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

		/** See @ref Move() */
		static  void Move(const UnsignedM1D& Array1,const UnsignedS& Incr1,UnsignedM1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

		/** See @ref Move() */
		static  void Move(const FloatM1D& Array1,const UnsignedS& Incr1,FloatM1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);
		
		/**
		@par Synopsis
		
		- VP.Pick(Array1,Start1,Incr1, Array2, Start2, Incr2, Len);
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\,FloatS1D\, IntM1D\,UnsignedM1D\,FloatM1D Array1 }
		     @cell{ I }
		     @cell{ An array of input values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Start1 }
		     @cell{ I }
		     @cell{ An unsigned integer - 0 or greater }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\,FloatS1D\, IntM1D\,UnsignedM1D\,FloatM1D Array2 }
		     @cell{ O }
		     @cell{ An array of output values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Start2 }
		     @cell{ I }
		     @cell{ An unsigned integer - 0 or greater }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr2 }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		@endtable
		
		@par Description
		
		 
		The Pick procedure sets designated elements of Array2, starting
		at index Start2, to the value of selected elements of Array1, starting at Start1. 
		
		It allows the user to pick every n-th (Incr1) element of Array1,
		starting at any position Start1, and copy them to every m-th
		(Incr2) spot in Array2, starting at any position (Start2).
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ Array of input values }
		  @endrow
		  @startrow
		     @cell{ Start1 }
		     @cell{ Starting index of the Array1 }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ Increment value by which the array processing steps through Array1 }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ Array of output values }
		  @endrow
		  @startrow
		     @cell{ Start2 }
		     @cell{ Starting index of the Array2 }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ Increment value by which the array processing steps through Array2 }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ Number of elements to process. }
		  @endrow
		@endtable
		
		@par Restrictions
		
		The expression Start<i>N</i> + (Len-1)*Incr<i>N</i> gives the value of the
		last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE   last array index must be less
		than the sizes of Array<i>N</i>;  Incr1, Incr2, Len values must be
		greater than 0;  Array<i>N</i> size must greater than 0.
		
		@par Examples
		
		@code
FloatS1D Array1(8); // input array
FloatS1D Array2(8); // output array
VP.Pick(Array1,0,1,Array2,0,1,8);
		@endcode
		
		@par See Also
		
		- Move() - Copy elements
		- PickElements() - Copy elements, with starting indices, wrapping
		- PickSegments() - Copy segments
		- ExpandSegments() - Produce spaced segments
		*/
		static  void Pick(const IntS1D& Array1, const UnsignedS& Start1, const UnsignedS& Incr1,
						IntS1DRef Array2, const UnsignedS& Start2, const UnsignedS& Incr2, const UnsignedS& Len);

		/** See @ref Pick() */
		static  void Pick(const UnsignedS1D& Array1, const UnsignedS& Start1, const UnsignedS& Incr1, 
						UnsignedS1DRef Array2,const UnsignedS& Start2, const UnsignedS& Incr2,const UnsignedS& Len);

		/** See @ref Pick() */
		static  void Pick(const FloatS1D& Array1,const UnsignedS& Start1,const UnsignedS& Incr1,
						FloatS1DRef Array2,const UnsignedS& Start2,const UnsignedS& Incr2,const UnsignedS& Len);

		/** See @ref Pick() */
		static  void Pick(const IntM1D& Array1,const UnsignedS& Start1,const UnsignedS& Incr1,
						IntM1DRef Array2,const UnsignedS& Start2, const UnsignedS& Incr2, const UnsignedS& Len);

		/** See @ref Pick() */
		static  void Pick(const UnsignedM1D& Array1,const UnsignedS& Start1,const UnsignedS& Incr1,
						UnsignedM1DRef Array2, const UnsignedS& Start2,const UnsignedS& Incr2, const UnsignedS& Len);

		/** See @ref Pick() */
		static  void Pick(const FloatM1D& Array1,const UnsignedS& Start1,const UnsignedS& Incr1,
						FloatM1DRef Array2,const UnsignedS& Start2,const UnsignedS& Incr2, const UnsignedS& Len);

		/**
		@par Synopsis
		
		- VP.PickElements(Array1,Start1,Incr1,WrapAt, Array2, Start2, Incr2, Len);
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\,FloatS1D\, IntM1D\,UnsignedM1D\,FloatM1D Array1 }
		     @cell{ I }
		     @cell{ An array of input values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Start1 }
		     @cell{ I }
		     @cell{ An unsigned integer - 0 or greater }
		  @endrow
		  @startrow
		     @cell{ IntS Incr1 }
		     @cell{ I }
		     @cell{ An integer - any value }
		  @endrow
		  @startrow
		     @cell{ UnsignedS WrapAt }
		     @cell{ I }
		     @cell{ An unsigned integer - 0 or greater}
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\,FloatS1D\, IntM1D\,UnsignedM1D\,FloatM1D Array2 }
		     @cell{ O }
		     @cell{ An array of output values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Start2 }
		     @cell{ I }
		     @cell{ An unsigned integer - 0 or greater }
		  @endrow
		  @startrow
		     @cell{ IntS Incr2 }
		     @cell{ I }
		     @cell{ An integer - any value }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		@endtable
		
		@par Description
		
		 
		This is essentially a modified version of the Pick() procedure which
		will "wrap around" the input array. This is useful when reordering
		under-sampled data or when isolating a portion of a periodic
		waveform which wraps from the beginning to the end of an array.
		
		If the "wrap-around" feature is not needed, then the WrapAt parameter
		can be set to the value Len.
		
		The PickElements allows the user to pick every nth (Incr1) element
		of an array, starting at any position (Start1) and move them
		to every mth (Incr2) spot in Array2, starting at any position
		(Start2). The WrapAt element dictates the index where the picking
		will wrap back around to the beginning of the input array Array1.
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ Array of input values }
		  @endrow
		  @startrow
		     @cell{ Start1 }
		     @cell{ Starting index of the Array1 }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ Increment value by which the array processing steps through Array1 }
		  @endrow
		  @startrow
		     @cell{ WrapAt }
		     @cell{ Value of index where picking will wrap back around to the beginning of Array1 }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ Array of output values }
		  @endrow
		  @startrow
		     @cell{ Start2 }
		     @cell{ Starting index of the Array2 }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ Increment value by which the array processing steps through Array2 }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ Number of elements to process. }
		  @endrow
		@endtable
		
		@par Restrictions
		
		- The expression Start1 + (Len-1)*Incr1 gives the value of the
		last accessed index of Array1 and must be less than the size of Array1.
		- The expression Start2 + (Len-1)*Incr2 gives the value of the
		last accessed index of Array2 and must be less than the size of Array2.
		
		@par Errors
        
		#ERR_PARAMETER_OUT_OF_RANGE :
        - largest array indexes accessed must be less than the sizes of Array1, Array2;
        - WrapAt, Len values must be greater than 0;
        - WrapAt value must be equal or less than Array1 size 
        - Array1, Array2 size must greater than 0.
		
		@par Examples
		
		@code
FloatS1D Array1(10); // input array
FloatS1D Array2(10); // output array
// E.g. Array1 values are {3,4,5,6,7,1,2,3,8,9}
VP.PickElements(Array1,0,1,4,Array2,0,1,10); 
// After function call Array2 values will be
// {3,4,5,6,7,3,4,5,6,7}

// reverse copy two halves of Array1, start picking from the array end index  
VP.PickElements(Array1,4,-1,9,Array2,0,1,10); 
// After function call Array2 values will be
// {7,6,5,4,3,9,8,3,2,1}

FloatS1D cplx_array(16384);
FloatS1D cplx_shift(16384) ;
// Start picking cplx_array at 8192, continue until it hits the last element
// and then roll back around to index 0. 
VP.PickElements(cplx_array, 8192, 1, 16383, cplx_shift, 0, 1, 16384);
		@endcode
		
		@par See Also
		
		- Move() - Copy elements
		- Pick() - Copy elements, with starting indices
		- PickSegments() - Copy segments
		- ExpandSegments() - Produce spaced segments
		*/
		static  void PickElements(const IntS1D& Array1, const UnsignedS& Start1, const IntS& Incr1,const UnsignedS& WrapAt,
                                  IntS1DRef Array2, const UnsignedS& Start2, const IntS& Incr2, const UnsignedS& Len);

		/** See @ref PickElements() */
		static  void PickElements(const UnsignedS1D& Array1, const UnsignedS& Start1, const IntS& Incr1,const UnsignedS& WrapAt, 
                                  UnsignedS1DRef Array2,const UnsignedS& Start2, const IntS& Incr2,const UnsignedS& Len);

		/** See @ref PickElements() */
		static  void PickElements(const FloatS1D& Array1,const UnsignedS& Start1,const IntS& Incr1,const UnsignedS& WrapAt,
                                  FloatS1DRef Array2,const UnsignedS& Start2,const IntS& Incr2,const UnsignedS& Len);

		/** See @ref PickElements() */
		static  void PickElements(const IntM1D& Array1,const UnsignedS& Start1,const IntS& Incr1,const UnsignedS& WrapAt,
                                  IntM1DRef Array2,const UnsignedS& Start2, const IntS& Incr2, const UnsignedS& Len);

		/** See @ref PickElements() */
		static  void PickElements(const UnsignedM1D& Array1,const UnsignedS& Start1,const IntS& Incr1,const UnsignedS& WrapAt,
                                  UnsignedM1DRef Array2, const UnsignedS& Start2,const IntS& Incr2, const UnsignedS& Len);

		/** See @ref PickElements() */
		static  void PickElements(const FloatM1D& Array1,const UnsignedS& Start1,const IntS& Incr1,const UnsignedS& WrapAt,
                                  FloatM1DRef Array2,const UnsignedS& Start2,const IntS& Incr2, const UnsignedS& Len);

		/**
		@par Synopsis
		
		- VP.PickSegments(Array1,Start1,SegLen,SegSpacing1,Array2, Start2, SegSpacing2, NumSegments);
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\,FloatS1D\, IntM1D\,UnsignedM1D\,FloatM1D Array1 }
		     @cell{ I }
		     @cell{ An array of input values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Start1 }
		     @cell{ I }
		     @cell{ An unsigned integer - 0 or greater }
		  @endrow
		  @startrow
		     @cell{ UnsignedS SegLen }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		  @startrow
		     @cell{ UnsignedS SegSpacing1 }
		     @cell{ I }
		     @cell{ An unsigned integer - 0 or greater }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\,FloatS1D\, IntM1D\,UnsignedM1D\,FloatM1D Array2 }
		     @cell{ O }
		     @cell{ An array of output values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Start2 }
		     @cell{ I }
		     @cell{ An unsigned integer - 0 or greater }
		  @endrow
		  @startrow
		     @cell{ UnsignedS SegSpacing2 }
		     @cell{ I }
		     @cell{ An unsigned integer - 0 or greater }
		  @endrow
		  @startrow
		     @cell{ UnsignedS NumSegments }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		@endtable
		
		@par Description
		
		The PickSegments procedure copies NumSegments segments of SegLen
		elements each, from Array1 starting at Start1 and spaced by
		SegSpacing1, into Array2 starting at Start2 and spaced by SegSpacing2.
		The SegSpacing1 and SegSpacing2 arguments represent the number
		of elements to skip between the segments, and may be zero, meaning adjacent segments.
		
		Array2 must be dimensioned large enough to hold all NumSegments
		segments and all skipped elements, including SegSpacing2 elements after the last segment.
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ Array of input values }
		  @endrow
		  @startrow
		     @cell{ Start1 }
		     @cell{ Starting index of the Array1 }
		  @endrow
		  @startrow
		     @cell{ SegLen }
		     @cell{ Length of the segment }
		  @endrow
		  @startrow
		     @cell{ SegSpacing1 }
		     @cell{ Number of spaced elements between segments in Array1 }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ Array of output values }
		  @endrow
		  @startrow
		     @cell{ Start2 }
		     @cell{ Starting index of the Array2 }
		  @endrow
		  @startrow
		     @cell{ SegSpacing2 }
		     @cell{ Number of spaced elements between segments in Array2 }
		  @endrow
		  @startrow
		     @cell{ NumSegments }
		     @cell{ Number of segments to process. }
		  @endrow
		@endtable
		
		@par Restrictions
		
		The expression 
		
		 (Start<i>N</i> + (SegSpacing<i>N</i> * (NumSegments-1)) + (SegLen* NumSegments) - 1) 
		
		gives the value of the last index for the Array<i>N</i> and must be less than the size of Array<i>N</i>.
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE  Last index must be less than the sizes of Array<i>N</i>;
		
		- SegLen, NumSegments values must be greater than 0;
		
		- Array<i>N</i> size must greater than 0.
		
		@par Examples
		
		@code
FloatS1D Array1(10); // input array
FloatS1D Array2(12); // output array
// E.g. Array1 values are {1, 2, 3, 4, 5, 6, 7, 8, 9, 10}
VP.PickSegments(Array1,0,3,2,Array2,3,2,2);
// After function call Array2 values will be
// { 0, 0, 0, 1, 2, 3, 0, 0 ,6, 7, 8, 0}
		@endcode
		
		@par See Also
		
		- Move() - Copy elements
		- Pick() - Copy elements, with starting indices
		- PickElements() - Copy elements, with starting indices and wrapping
		- ExpandSegments() - Produce spaced segments
		*/
		static  void PickSegments(const IntS1D& Array1, const UnsignedS& Start1, const UnsignedS& SegLen,const UnsignedS& SegSpacing1,
						IntS1DRef Array2, const UnsignedS& Start2, const UnsignedS& SegSpacing2, const UnsignedS& NumSegments);

		/** See @ref PickSegments() */
		static  void PickSegments(const UnsignedS1D& Array1, const UnsignedS& Start1, const UnsignedS& SegLen,const UnsignedS& SegSpacing1, 
						UnsignedS1DRef Array2,const UnsignedS& Start2, const UnsignedS& SegSpacing2,const UnsignedS& NumSegments);

		/** See @ref PickSegments() */
		static  void PickSegments(const FloatS1D& Array1,const UnsignedS& Start1,const UnsignedS& SegLen,const UnsignedS& SegSpacing1,
						FloatS1DRef Array2,const UnsignedS& Start2,const UnsignedS& SegSpacing2,const UnsignedS& NumSegments);

		/** See @ref PickSegments() */
		static  void PickSegments(const IntM1D& Array1,const UnsignedS& Start1,const UnsignedS& SegLen,const UnsignedS& SegSpacing1,
						IntM1DRef Array2,const UnsignedS& Start2, const UnsignedS& SegSpacing2, const UnsignedS& NumSegments);

		/** See @ref PickSegments() */
		static  void PickSegments(const UnsignedM1D& Array1,const UnsignedS& Start1,const UnsignedS& SegLen,const UnsignedS& SegSpacing1,
						UnsignedM1DRef Array2, const UnsignedS& Start2,const UnsignedS& SegSpacing2, const UnsignedS& NumSegments);

		/** See @ref PickSegments() */
		static  void PickSegments(const FloatM1D& Array1,const UnsignedS& Start1,const UnsignedS& SegLen,const UnsignedS& SegSpacing1,
						FloatM1DRef Array2,const UnsignedS& Start2,const UnsignedS& SegSpacing2, const UnsignedS& NumSegments);

		/**
		@par Synopsis
		
		- VP.ExpandSegments(Array1,Start1,Incr1,Array2, Start2, SegLen, SegSpacing,NumSegments);
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\,FloatS1D\, IntM1D\,UnsignedM1D\,FloatM1D Array1 }
		     @cell{ I }
		     @cell{ An array of input values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Start1 }
		     @cell{ I }
		     @cell{ An unsigned integer - 0 or greater }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\,FloatS1D\, IntM1D\,UnsignedM1D\,FloatM1D Array2 }
		     @cell{ O }
		     @cell{ An array of output values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Start2 }
		     @cell{ I }
		     @cell{ An unsigned integer - 0 or greater }
		  @endrow
		  @startrow
		     @cell{ UnsignedS SegLen }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		  @startrow
		     @cell{ UnsignedS SegSpacing }
		     @cell{ I }
		     @cell{ An unsigned integer - 0 or greater }
		  @endrow
		  @startrow
		     @cell{ UnsignedS NumSegments }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		@endtable
		
		@par Description
		
		The ExpandSegments routine copies designated elements of Array1
		into specified segments of elements in Array2. It copies NumSegments
		elements of Array1 starting at index Start1 and incrementing
		every Incr1 elements. Each element is written into Array2 in
		SegLen copies starting at Start2 index with SegSpacing elements
		left between consecutive segments.
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ Array of input values }
		  @endrow
		  @startrow
		     @cell{ Start1 }
		     @cell{ Starting index of the Array1 }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ Increment value by which the array processing steps through Array1 }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ Array of output values }
		  @endrow
		  @startrow
		     @cell{ Start2 }
		     @cell{ Starting index of the Array2 }
		  @endrow
		  @startrow
		     @cell{ SegLen }
		     @cell{ Length of the segment }
		  @endrow
		  @startrow
		     @cell{ SegSpacing }
		     @cell{ Number of spaced elements between segments in Array2 }
		  @endrow
		  @startrow
		     @cell{ NumSegments }
		     @cell{ Number of segments to process. }
		  @endrow
		@endtable
		
		@par Restrictions
		
		The expression:
		
		 Start1 + (NumSegments - 1)*Incr1 
		
		gives the value of the last index for the Array1 and must be less than the size of Array1.
		
		The expression: 
		
		 (Start2 + (SegSpacing * (NumSegments-1)) + (SegLen* NumSegments) - 1) 
		
		gives the value of the last index for the Array2 and must be less than the size of Array2.
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE  Last index must be less than the sizes of Array<i>N</i>;
		
		- Incr1,SegLen, NumSegments values must be greater than 0;
		
		- Array<i>N</i> size must greater than 0.
		
		@par Examples
		
		@code
FloatS1D Array1(10); // input array
FloatS1D Array2(12); // output array
// E.g. Array1 values are {1, 2, 3, 4, 5, 6, 7, 8, 9, 10}
VP.ExpandSegments(Array1,0,3,Array2,1,2,1,3);
// After function call Array2 values will be
// { 0, 1, 1, 0, 4, 4, 0, 7, 7, 0}
		@endcode
		
		@par See Also
		
		- Move() - Copy elements
		- Pick() - Copy elements, with starting indices
		- PickElements() - Copy elements, with starting indices and wrapping
		- PickSegments() - Copy segments
		*/
		static  void ExpandSegments(const IntS1D& Array1, const UnsignedS& Start1,const UnsignedS& Incr1,
						IntS1DRef Array2, const UnsignedS& Start2, const UnsignedS& SegLen, const UnsignedS& SegSpacing, const UnsignedS& NumSegments);

		/** See @ref ExpandSegments() */
		static  void ExpandSegments(const UnsignedS1D& Array1, const UnsignedS& Start1, const UnsignedS& Incr1, 
						UnsignedS1DRef Array2,const UnsignedS& Start2, const UnsignedS& SegLen, const UnsignedS& SegSpacing,const UnsignedS& NumSegments);

		/** See @ref ExpandSegments() */
		static  void ExpandSegments(const FloatS1D& Array1,const UnsignedS& Start1,const UnsignedS& Incr1,
						FloatS1DRef Array2,const UnsignedS& Start2,const UnsignedS& SegLen,const UnsignedS& SegSpacing,const UnsignedS& NumSegments);

		/** See @ref ExpandSegments() */
		static  void ExpandSegments(const IntM1D& Array1,const UnsignedS& Start1,const UnsignedS& Incr1,
						IntM1DRef Array2,const UnsignedS& Start2, const UnsignedS& SegLen, const UnsignedS& SegSpacing, const UnsignedS& NumSegments);

		/** See @ref ExpandSegments() */
		static  void ExpandSegments(const UnsignedM1D& Array1,const UnsignedS& Start1,const UnsignedS& Incr1,
						UnsignedM1DRef Array2, const UnsignedS& Start2, const UnsignedS& SegLen, const UnsignedS& SegSpacing, const UnsignedS& NumSegments);

		/** See @ref ExpandSegments() */
		static  void ExpandSegments(const FloatM1D& Array1,const UnsignedS& Start1,const UnsignedS& Incr1,
						FloatM1DRef Array2,const UnsignedS& Start2, const UnsignedS& SegLen, const UnsignedS& SegSpacing, const UnsignedS& NumSegments);
		

        /** @} ARRANGE */

        /** @addtogroup ConverterTest
        @{
        @ingroup MATHAPIs
        */
        /** @addtogroup ADCAPIs
        @{
        @ingroup ConverterTest
        */
		/**
		@par Synopsis
		
		- VP.Histogram(Max,Min,Array1,Incr1, Array2, BinCount, Len);
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ FloatS\,IntS\,UnsignedS\, IntM\,UnsignedM\,FloatM Max }
		     @cell{ I }
		     @cell{ Any value }
		  @endrow
		  @startrow
		     @cell{ FloatS\,IntS\,UnsignedS\, IntM\,UnsignedM\,FloatM Max }
		     @cell{ I }
		     @cell{ Any value }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\,IntS1D\,UnsignedS1D\, IntM1D\,UnsignedM1D\,FloatM1D Array1 }
		     @cell{ I }
		     @cell{ An array of values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\,IntS1D\,UnsignedS1D\, IntM1D\,UnsignedM1D\,FloatM1D Array2 }
		     @cell{ O }
		     @cell{ An array of values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS BinCount }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer - must be a power of 2\, less than or equal to 2^20 }
		  @endrow
		@endtable
		
		@par Description
		
		The Histogram procedure creates a histogram of the values in
		Array1 and puts the histogram into Array2. Histogram function
		divides the span between values Max and Min into BinCount bins
		or ranges. It then sorts through Len elements of Array1, incrementing
		the values stored in Array2 according to the value of the elements
		in Array1. For each element in Array1, the bin for its value
		is found, and the element representing that bin in Array2 has
		1.0 added to its value. Values Array1 less than Min are counted
		in the first bin of Array2, and values greater than Max are
		counted in the last bin of Array2. 
		
		Arrays Array1 and Array2 may be of differing sizes. Array2 must be of at least BinCount elements. 
		
		Note that Array2 does not get initialized to zero, so that histograms
		may be accumulated. Array2 must always be set to a known value first.
		
		Max value must be always greater than Min value.
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Max }
		     @cell{ The value for restriction the upper value of Array1 elements }
		  @endrow
		  @startrow
		     @cell{ Min }
		     @cell{ The value for restriction the lower value of Array1 elements }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ Array of input values }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ Increment value by which the array processing steps through Array1 }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ Array of output values }
		  @endrow
		  @startrow
		     @cell{ BinCount }
		     @cell{ Number of bins of histogram graph }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ Number of elements to process. }
		  @endrow
		@endtable
		
		@par Restrictions
		
		The expression (Len-1)*Incr1 gives the value of the last array
		index for Array1 and must be less than the size of Array1.
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE 
		
		 Incr1, BinCount, Len values must be greater than 0;   Array<i>N</i> size must greater than 0;
		
		 Array1 size must be greater than Last index value;
		
		 Array2 size must be greater or equal to BinCount value
		
		@par Examples
		
		@code
FloatS1D Array1(200); // input array
FloatS1D Array2(100); // output array
VP.Histogram(10,-10,Array1,1,Array2,100,200);
		@endcode
		
		@par See Also
        - CumulativeHistogram()
		
		*/
		static  void Histogram(const FloatS& Max,const FloatS& Min,const FloatS1D& Array1,const UnsignedS& Incr1,
						FloatS1DRef Array2,const UnsignedS& BinCount,const UnsignedS& Len);

		/** See @ref Histogram() */
		static  void Histogram(const IntS& Max,const IntS& Min,const IntS1D& Array1,const UnsignedS& Incr1,
						IntS1DRef Array2,const UnsignedS& BinCount,const UnsignedS& Len);

		/** See @ref Histogram() */
		static  void Histogram(const UnsignedS& Max,const UnsignedS& Min,const UnsignedS1D& Array1,const UnsignedS& Incr1,
					UnsignedS1DRef Array2,const UnsignedS& BinCount,const UnsignedS& Len);

		/** See @ref Histogram() */
		static  void Histogram(const FloatM& Max,const FloatM& Min,const FloatM1D& Array1,const UnsignedS& Incr1,
						FloatM1DRef Array2,const UnsignedS& BinCount,const UnsignedS& Len);

		/** See @ref Histogram() */
		static  void Histogram(const IntM& Max,const IntM& Min,const IntM1D& Array1,const UnsignedS& Incr1,
						IntM1DRef Array2,const UnsignedS& BinCount,const UnsignedS& Len);

		/** See @ref Histogram() */
		static  void Histogram(const UnsignedM& Max,const UnsignedM& Min,const UnsignedM1D& Array1,const UnsignedS& Incr1,
					UnsignedM1DRef Array2,const UnsignedS& BinCount,const UnsignedS& Len);
		
        /** @} ADC */
        /** @} ConverterTest */

        /** @addtogroup ARRANGE Array Pick and Place
        @{
        @ingroup MATHAPIs
        */
		/**
		@par Synopsis
		
		- VP.Swap(Array1,Incr1, Array2, Incr2, Len);
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\,FloatS1D\, IntM1D\,UnsignedM1D\,FloatM1D Array1 }
		     @cell{ I/O }
		     @cell{ An array of values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, UnsignedS1D\,FloatS1D\, IntM1D\,UnsignedM1D\,FloatM1D Array2 }
		     @cell{ I/O }
		     @cell{ An array of values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr2 }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer greater than 0 }
		  @endrow
		@endtable
		
		@par Description
		
		The Swap procedure exchanges elements in Array1 with
		elements in Array2. 
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ First array of values for swapping }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ Increment value by which the array processing steps through Array1 }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ Second array of values for swapping }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ Increment value by which the array processing steps through Array2 }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ Number of elements to process. }
		  @endrow
		@endtable
		
		@par Restrictions
		
		The expression (Len-1)*Incr<i>N</i> gives the value of the last index of the Array<i>N</i> and must be less than the size of Array<i>N</i>.
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE   last array index must be less
		than the sizes of Array<i>N</i>;  Incr1, Incr2, Len values must be
		greater than 0;  Array<i>N</i> size must greater than 0.
		
		@par Examples
		
		@code
FloatS1D Array1(30); // input array
FloatS1D Array2(40); // output array
// swaps first 20 elements between Array1 and Array2 
VP.Swap(Array1,1,Array2,1,20);
		@endcode
		
		@par See Also
        - Pick() - set selected elements
		
		*/
		static  void Swap(IntS1DRef Array1,const UnsignedS& Incr1,IntS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

		/** See @ref Swap() */
		static  void Swap(UnsignedS1DRef Array1,const UnsignedS& Incr1,UnsignedS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

		/** See @ref Swap() */
		static  void Swap(FloatS1DRef Array1,const UnsignedS& Incr1,FloatS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

		/** See @ref Swap() */
		static  void Swap(IntM1DRef Array1,const UnsignedS& Incr1,IntM1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

		/** See @ref Swap() */
		static  void Swap(UnsignedM1DRef Array1,const UnsignedS& Incr1,UnsignedM1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

		/** See @ref Swap() */
		static  void Swap(FloatM1DRef Array1,const UnsignedS& Incr1,FloatM1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

        /** @} ARRANGE */

        /** @addtogroup FREQ Fourier and Frequency Analysis
        @{
        @ingroup MATHAPIs
        */
		/**
		@par Synopsis
		
		- VP.FFT(Array1,Incr1, Array2, Incr2, Len);
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\,FloatM1D Array1 }
		     @cell{ I }
		     @cell{ An array of floating point values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\,FloatM1D Array2 }
		     @cell{ O }
		     @cell{ An array of floating point values- must be (Len*Incr2 + 2) elements long }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr2 }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer - must be a power of 2\, less than or equal to 2^20 }
		  @endrow
		@endtable
		
		@par Description
		
		The routine computes Array 2 (elements incremented by Incr2)
		as the fast Fourier transform of Array1 (elements incremented by Incr1). 
		
		FFT returns in Array2 the frequency domain representation of
		the time-domain Array1 in cosine, sine pairs. The cosine of
		the first bin is returned in element 2, the sine in element
		3, the cosine of the second bin in element 4, the sine in element 5, etc. 
		
		The DC component (sine of the Nyquist frequency) is placed in
		the Array2[0] location. The cosine of the Nyquist frequency
		(element Array2[1]) is moved into the Array2[Len].
		
		The Array2[1] and the last Array2[Len+1] elements are set to zero.
		
		The output array Array2 must be (Len*Incr2 + 2) elements long or a fault result.
		
		These two extra elements were formerly used during calculations
		when executed on vector processors. The FFT uses
		the same scheme to be back-compatible. 
		
		This procedure differs in scaling from the standard FFT():
		
		- The result of this procedure is Len/2 times the result of the standard FFT (i.e., Len/2 * signal_amplitude);
		
		- The DC and Nyquist components are scaled by Len.
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ Array of input values }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ Increment value by which the array processing steps through Array1 }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ Array of output values }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ Increment value by which the array processing steps through Array2 }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ Number of elements to process. }
		  @endrow
		@endtable
		
        @note The sine component is inverted. A pure sine wave will 
        return a sine amplitude of -Len/2.
         
		@par Restrictions
		
		The expression (Len-1)*Incr1 gives the value of the last array
		index for Array1 and must be less than the size of Array1.
		
		The expression (Len*Incr2+1) gives the value of the last array
		index for Array2 and must be less than the size of Array2.
		
		Len must be a power of 2, less than or equal to 2^20.
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE 
		
		 Incr1, Incr2, Len values must be greater than 0;   Array<i>N</i> size must greater than 0;
		
		 Array<i>N</i> size must be greater than Last index value;
		
		- Len parameter is not a power of 2;
		
		 Len parameter is more than 2^20.
		
		@par Examples
		
		@code
FloatS1D Array1(128); // input array
FloatS1D Array2(130); // output array
VP.FFT(Array1,1,Array2,1,128);
VP.FFT(Array1,2,Array2,2,64);
		@endcode
		
		@par See Also
		
        - @ref UTL_MATH::FFT() "MATH.FFT()" - FFT without array stepping
		- InverseFFT() - Performs inverse fast Fourier transformation
		*/
		static  void FFT(const FloatS1D& Array1,const UnsignedS& Incr1,FloatS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

		/** See @ref FFT() */
		static  void FFT(const FloatM1D& Array1,const UnsignedS& Incr1,FloatM1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

		/**
		@par Synopsis
		
		- VP.InverseFFT(Array1,Incr1, Array2, Incr2, Len);
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\,FloatM1D Array1 }
		     @cell{ I }
		     @cell{ An array of floating point values- must be (Len*Incr1 + 2) elements long }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\,FloatM1D Array2 }
		     @cell{ O }
		     @cell{ An array of floating point values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr2 }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer - must be a power of 2\, less than or equal to 2^20 }
		  @endrow
		@endtable
		
		@par Description
		
		The routine computes Array 2 (incremented by Incr2) as the inverse
		fast Fourier transform of Array1 (incremented by Incr1). 
		
		InverseFFT() returns in Array2 the time-domain representation
		of the frequency-domain (as cosine, sine pairs) Array1. In the
		Array1 the cosine of the first bin is stored in element 2, the
		sine in element 3, the cosine of the second bin in element 4, the sine in element 5, etc.
		
		Array1[0] element is used for DC component (sine of the Nyquist
		frequency). Array1[Len] element is used for cosine of the Nyquist frequency.
		
		The Array1[1] and the last Array1[Len+1] elements are unused.
		
		The input array Array1 must be (Len*Incr1 + 2) elements long or a fault result.
		
		These two extra elements were formerly used during calculations
		when executed on vector processors. The InverseFFT
		uses the same scheme to be back-compatible. 
		
		This procedure differs in scaling from the standard InverseFFT():
		
		- The result of this procedure is 2.0/Len times the result of the InverseFFT() (i.e., Len/2 *signal_amplitude);
		
		- The DC and Nyquist components are scaled by Len.
		
		FFT() followed by InverseFFT() returns the original array started
		with because the scaling differences cancel each other.
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ Array of input values }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ Increment value by which the array processing steps through Array1 }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ Array of output values }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ Increment value by which the array processing steps through Array2 }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ Number of elements to process. }
		  @endrow
		@endtable
		
        @note The sine component is inverted. A sine amplitude 
        of -2.0/Len will return a pure sine wave of amplitude 1.
        
		@par Restrictions
		
		The expression (Len*Incr1+1) gives the value of the last array
		index for Array1 and must be less than the size of Array1.
		
		The expression ) (Len-1)*Incr2 gives the value of the last array
		index for Array2 and must be less than the size of Array2.
		
		Len must be a power of 2, less than or equal to 2^20.
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE 
		
		 Incr1, Incr2, Len values must be greater than 0;   Array<i>N</i> size must greater than 0;
		
		 Array<i>N</i> size must be greater than Last index value;
		
		- Len parameter is not a power of 2;
		
		 Len parameter is more than 2^20.
		
		@par Examples
		
		@code
FloatS1D Array1(130); // input array
FloatS1D Array2(128); // output array
VP.InverseFFT(Array1,1,Array2,1,128);
VP.InverseFFT(Array1,2,Array2,2,64);
		@endcode
		
		@par See Also
		
        - @ref UTL_MATH::InverseFFT() "MATH.InverseFFT()" - InverseFFT without array stepping
		- FFT() - Performs fast Fourier transformation.
		*/
		static  void InverseFFT(const FloatS1D& Array1,const UnsignedS& Incr1,FloatS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

		/** See @ref InverseFFT() */
		static  void InverseFFT(const FloatM1D& Array1,const UnsignedS& Incr1,FloatM1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

        /** @} FREQ */

        /** @addtogroup CONVAPIs
        @{
        @ingroup BIFS
        */
		/**
		@par Synopsis
		
		- VP.FractionalToFloat(Array1, Incr1, Array2, Incr2,Len, Bits);
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, IntM1D \,UnsignedS1D\, UnsignedM1D Array1 }
		     @cell{ I }
		     @cell{ A right-aligned value in 2's complement format }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\,FloatM1D Array2 }
		     @cell{ O }
		     @cell{ The floating-point representation of the value }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr2 }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Bits }
		     @cell{ I }
		     @cell{ The number of significant bits in the value including the sign }
		  @endrow
		@endtable
		
		@par Description
		
		The routine set designated elements of Array2 to the floating-point
		value equivalent of selected elements of Array1. Array1 is an
		array of fractional values in 2's complement format.
		
		This function is same as CONV.FractionalToFloat(), except that
		it can processing steps through the arrays with different steps
		values (Incr1, Incr2) and ScaleFactor is always equal 1.
		
		The conversion formula is the following.
		
		float_value = (2's comp. integer_value) / (2^(Bits-1))
		
		For example, a 20-bit fractional value of 0x80000 will be converted to -1.0 and 0x7FFFF will be converted to +0.999998.
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ Array of input values }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ Increment value by which the array processing steps through Array1 }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ Array of output values }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ Increment value by which the array processing steps through Array2 }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ Number of elements to process. }
		  @endrow
		  @startrow
		     @cell{ Bits }
		     @cell{ The number of significant bits in the value including the sign (2..32). }
		  @endrow
		@endtable
		
		@par Restrictions
		
		The expression (Len-1)*Incr<i>N</i> gives the value of the last array
		index for Array<i>N</i> and must be less than the size of Array<i>N</i>.
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE 
		
		Incr<i>N</i>, Len values must be greater than 0;  Array<i>N</i> size must greater than 0;
		
		 Array<i>N</i> size must be greater than Last index value;
		
		@par Examples
		
		@code
IntS1D Array1(10);
//e.g. Array1 elements have values: 
//0x00008000, 0x0000999a, 0x0000b334, 0x0000cccd,0x0000e667
//0x00000000, 0x00001999,0x00003333,0x00004ccc,0x00006666
FloatS1D Array2(10);
VP.FractionalToFloat(Array1,1,Array2,1,10,16);
//After call Array2 = {-1.0, -0.8, -0.6, -0.4, -0.2, 0.0, 0.2, 0.40, 0.6, 0.8}
		@endcode
		
		@par See Also
		
		- CONV.FractionalToFloat() - Converts a 2's complement integer to a floating-point value.
		*/
		static void FractionalToFloat(const IntS1D& Array1,const UnsignedS& Incr1,FloatS1DRef Array2,const UnsignedS& Incr2, const UnsignedS& Len,const UnsignedS& Bits);

		/** See @ref FractionalToFloat() */
		static void FractionalToFloat(const IntM1D& Array1,const UnsignedS& Incr1,FloatM1DRef Array2,const UnsignedS& Incr2, const UnsignedS& Len,const UnsignedS& Bits);

		/** See @ref FractionalToFloat() */
		static void FractionalToFloat(const UnsignedS1D& Array1,const UnsignedS& Incr1,FloatS1DRef Array2,const UnsignedS& Incr2, const UnsignedS& Len,const UnsignedS& Bits);

		/** See @ref FractionalToFloat() */
		static void FractionalToFloat(const UnsignedM1D& Array1,const UnsignedS& Incr1,FloatM1DRef Array2,const UnsignedS& Incr2, const UnsignedS& Len,const UnsignedS& Bits);

		/**
		@par Synopsis
		
		- VP.FloatToFractional (Array1, Incr1, Array2, Incr2,Len, Bits);
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\,FloatM1D Array1 }
		     @cell{ I }
		     @cell{ The floating-point representation of the values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		  @startrow
		     @cell{ IntS1D\, IntM1D Array2 }
		     @cell{ O }
		     @cell{ A right-aligned value in 2's complement format }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr2 }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Bits }
		     @cell{ I }
		     @cell{ The number of significant bits in the value including the sign }
		  @endrow
		@endtable
		
		@par Description
		
		The routine set designated elements of Array2 to the n Bits
		fractional float (all values are -1.0 to +1.0) equivalent of
		selected elements of Array1. 
		
		Array2 is an array of fractional values in 2's complement format.
		
		This function is same as CONV. Float To,Fractional except that
		it can processing steps trough the arrays with different steps
		values (Incr1, Incr2) and ScaleFactor is always equal 1.
		
		The conversion formula is the following.
		
		integer_value = floating_point_value * (2^(Bits-1))
		
		For example, a 20-bit fractional value of 0x80000 will be converted to -1.0 and 0x7FFFF will be converted to +0.999998.
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ Array of input values }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ Increment value by which the array processing steps through Array1 }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ Array of output values. An array of the right-aligned integer values in 2's complement format }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ Increment value by which the array processing steps through Array2 }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ Number of elements to process. }
		  @endrow
		  @startrow
		     @cell{ Bits }
		     @cell{ The number of significant bits in the value including the sign (2..32). }
		  @endrow
		@endtable
		
		@par Restrictions
		
		The expression (Len-1)*Incr<i>N</i> gives the value of the last array
		index for Array<i>N</i> and must be less than the size of Array<i>N</i>.
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE 
		
		Incr<i>N</i>, Len values must be greater than 0;  Array<i>N</i> size must greater than 0;
		
		 Array<i>N</i> size must be greater than Last index value;
		
		@par Examples
		
		@code
FloatS1D Array1(10);
//e.g. Array1 elements have values: 
// -1.0, -0.8, -0.6, -0.4, -0.2, 0.0, 0.2, 0.40, 0.6, 0.8
IntS1D Array2(10);
VP.FloatToFractional (Array1,1,Array2,1,10,16);
//After call Array2 elements have values:
//0x00008000, 0x0000999a, 0x0000b334, 0x0000cccd,0x0000e667
//0x00000000, 0x00001999,0x00003333,0x00004ccc,0x00006666
		@endcode
		
		@par See Also
		
		-  CONV.FloatToFractional() - Converts a floating-point values to a 2's complement integers.
		*/
		static void FloatToFractional(const FloatS1D& Array1,const UnsignedS& Incr1,IntS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len,const UnsignedS& Bits);

		/** See @ref FloatToFractional() */
		static void FloatToFractional(const FloatM1D& Array1,const UnsignedS& Incr1,IntM1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len,const UnsignedS& Bits);

        /** @} CONV */
        
        /** @addtogroup BOUND Bounding and Clipping
        @{
        @ingroup MATHAPIs
        */
		/**
		@par Synopsis
		
		- VP.Round(Array1, Incr1, Array2, Incr2,Len);
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\,FloatM1D Array1 }
		     @cell{ I }
		     @cell{ An array of input values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\,FloatM1D Array2 }
		     @cell{ O }
		     @cell{ An array of output values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr2 }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		@endtable
		
		@par Description
		
		The routine rounds the fractional part (sets everything to the
		right of the decimal point to zero) to the nearest whole number
		elements of Array1 and puts the result into Array2.
		
		If the fractional part is exactly 0.5, then the rounding is to the even integer. 
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ Array of input values }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ Increment value by which the array processing steps through Array1 }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ Array of output values }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ Increment value by which the array processing steps through Array2 }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ Number of elements to process. }
		  @endrow
		@endtable
		
		@par Restrictions
		
		The expression (Len-1)*Incr<i>N</i> gives the value of the last array
		index for Array<i>N</i> and must be less than the size of Array<i>N</i>.
		
        @par Errors
		
        - #ERR_PARAMETER_OUT_OF_RANGE 
            - Incr<i>N</i>, Len values must be greater than 0;  
            - Array<i>N</i> size must greater than 0;
            - Array<i>N</i> size must be greater than Last index value;
		
		@par Examples
		
		@code
FloatS1D Array1(9);
//e.g. Array1 elements have values: 
//9.9,3.6,3.1,3.5,2.5,-3.6,-3.1,-3.5,-2.5;
FloatS1D Array2(9);
VP.Round(Array1,1,Array2,1,9);
//After call Array2 = {10.0,4.0,3.0,4.0,2.0,-4.0,-3.0,-4.0,-2.0}
		@endcode
		
		@par See Also
        
        - @ref UTL_MATH::Round() "MATH.Round()" - Round without array stepping
        - Truncate() - chop off the decimal value.
        - LegacyRound() - round using older rule for halfway cases
		*/
		static void Round(const FloatS1D& Array1,const UnsignedS& Incr1,FloatS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

		/** See @ref Round() */
		static void Round(const FloatM1D& Array1,const UnsignedS& Incr1,FloatM1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);
		/**
		@par Synopsis
		
		- VP.LegacyRound(Array1, Incr1, Array2, Incr2,Len);
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\,FloatM1D Array1 }
		     @cell{ I }
		     @cell{ An array of input values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\,FloatM1D Array2 }
		     @cell{ O }
		     @cell{ An array of output values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr2 }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		@endtable
		
		@par Description
		
		The routine rounds the elements of Array1 according to the old
		rounding rules (i.e. the halfway cases are rounded to the nearest
		integer larger in absolute value) and puts the result into Array2.
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ Array of input values }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ Increment value by which the array processing steps through Array1 }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ Array of output values }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ Increment value by which the array processing steps through Array2 }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ Number of elements to process. }
		  @endrow
		@endtable
		
		@par Restrictions
		
		The expression (Len-1)*Incr<i>N</i> gives the value of the last array
		index for Array<i>N</i> and must be less than the size of Array<i>N</i>.
		
		@par Errors
		
        - #ERR_PARAMETER_OUT_OF_RANGE 
            - Incr<i>N</i>, Len values must be greater than 0;  
            - Array<i>N</i> size must greater than 0;
            - Array<i>N</i> size must be greater than Last index value;
		
		@par Examples
		
		@code
FloatS1D Array1(9);
//e.g. Array1 elements have values: 
//9.9,3.6,3.1,3.5,2.5,-3.6,-3.1,-3.5,-2.5;
FloatS1D Array2(9);
VP.LegacyRound(Array1,1,Array2,1,9);
//After call Array2 = {10.0,4.0,3.0,4.0,3.0,-4.0,-3.0,-4.0,-3.0}
		@endcode
		
		@par See Also
		
        - @ref UTL_MATH::LegacyRound() "MATH.LegacyRound()" - LegacyRound without array stepping
        - Truncate() - chop off the decimal value.
        - Round() - round using newer rule for halfway cases
		*/
		static void LegacyRound(const FloatS1D& Array1,const UnsignedS& Incr1,FloatS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

		/** See @ref LegacyRound() */
		static void LegacyRound(const FloatM1D& Array1,const UnsignedS& Incr1,FloatM1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

		/**
		@par Synopsis
		
		- VP.Truncate(Array1, Incr1, Array2, Incr2,Len);
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\,FloatM1D Array1 }
		     @cell{ I }
		     @cell{ An array of input values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\,FloatM1D Array2 }
		     @cell{ O }
		     @cell{ An array of output values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr2 }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		@endtable
		
		@par Description
		
		The routine removes the fractional part (sets everything to the
		right of the decimal point to zero) of Array1 and puts the result into Array2. 
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ Array of input values }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ Increment value by which the array processing steps through Array1 }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ Array of output values }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ Increment value by which the array processing steps through Array2 }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ Number of elements to process. }
		  @endrow
		@endtable
		
		@par Restrictions
		
		The expression (Len-1)*Incr<i>N</i> gives the value of the last array
		index for Array<i>N</i> and must be less than the size of Array<i>N</i>.
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE 
		
		Incr<i>N</i>, Len values must be greater than 0;  Array<i>N</i> size must greater than 0;
		
		 Array<i>N</i> size must be greater than Last index value;
		
		@par Examples
		
		@code
FloatS1D Array1(9);
//e.g. Array1 elements have values: 
//9.9,3.6,3.1,3.5,2.5,-3.6,-3.1,-3.5,-3.0;
FloatS1D Array2(9);
VP.Round(Array1,1,Array2,1,9);
//After call Array2 = {9.0,3.0,3.0,3.0,2.0,-3.0,-3.0,-3.0,-3.0}
		@endcode
		
		@par See Also
		
        - @ref UTL_MATH::Truncate() "MATH.Truncate()" - Truncate without array stepping
        - Round() - round using newer rule for halfway cases
		*/
		static void Truncate(const FloatS1D& Array1,const UnsignedS& Incr1,FloatS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

		/** See @ref Truncate() */
		static void Truncate(const FloatM1D& Array1,const UnsignedS& Incr1,FloatM1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

        /** @} BOUND */

        /** @addtogroup ARRANGE Array Pick and Place
        @{
        @ingroup MATHAPIs
        */
		/**
		@par Synopsis
		
		- VP.Merge(Array1, Incr1, Array2, Incr2, Array3, Incr3, Array4, Incr4, Len);
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\,IntS1D\,FloatM1D\,IntM1D Array1 }
		     @cell{ I }
		     @cell{ An array of input values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\,IntS1D\,FloatM1D\,IntM1D Array2 }
		     @cell{ I }
		     @cell{ An array of values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr2 }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\,IntS1D\,FloatM1D\,IntM1D Array3 }
		     @cell{ I }
		     @cell{ An array of values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr3 }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\,IntS1D\,FloatM1D\,IntM1DArray4 }
		     @cell{ O }
		     @cell{ An array output values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr4 }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		@endtable
		
		@par Description
		
		The routine will select elements to be loaded into Array4 from
		corresponding elements in either Array1 or Array2, based on
		the values contained in array Array3.
		
		If the element of Array3 is greater than or equal to zero, then
		the element of Array4 will be loaded with the corresponding element of Array1.
		
		If the element of Array3 is less than zero, then the element
		of Array4 will be loaded with the corresponding element of Array2.
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ Array of input values }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ Increment value by which the array processing steps through Array1 }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ Array of input values }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ Increment value by which the array processing steps through Array2 }
		  @endrow
		  @startrow
		     @cell{ Array3 }
		     @cell{ Array of input values for array element selection decision. }
		  @endrow
		  @startrow
		     @cell{ Incr3 }
		     @cell{ Increment value by which the array processing steps through Array3 }
		  @endrow
		  @startrow
		     @cell{ Array4 }
		     @cell{ Array of output values }
		  @endrow
		  @startrow
		     @cell{ Incr4 }
		     @cell{ Increment value by which the array processing steps through Array4 }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ Number of elements to process. }
		  @endrow
		@endtable
		
		@par Restrictions
		
		The expression (Len-1)*Incr<i>N</i> gives the value of the last array
		index for Array<i>N</i> and must be less than the size of Array<i>N</i>.
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE 
		
		Incr<i>N</i>, Len values must be greater than 0;  Array<i>N</i> size must greater than 0;
		
		 Array<i>N</i> size must be greater than Last index value;
		
		@par Examples
		
		@code
FloatS1D Array1(10); // input array
//e.g. Array1 elements have values: 
// 10,11,12,13,14,15,16,17,18,19
FloatS1D Array2(10); // input array
//e.g. Array2 elements have values: 
// 20,21,22,23,24,25,26,27,28,29
FloatS1D Array3(10); // input array
//e.g. Array3 elements have values: 
//  0,-1,-1,-1, 0, 1, 1, 1, 1,-1
FloatS1D Array4(10); // output array
VP.Merge(Array1,1,Array2,1,Array3,1, Array4,1,10);
//After call Array4 = {10,21,22,23,14,15,16,17,18,29}
		@endcode
		
		@par See Also
		
        - CompareEqual() - element-by-element compare equal
        - CompareGreaterOrEqual() - element-by-element compare greater or equal
        - CompareGreater() - element-by-element compare greater
        - Compress() - select elements from an array depending on non-zero values in selection array
		*/
		static void Merge(const FloatS1D& Array1,const UnsignedS& Incr1,const FloatS1D& Array2,const UnsignedS& Incr2,
				const FloatS1D& Array3,const UnsignedS& Incr3,FloatS1DRef Array4,const UnsignedS& Incr4,const UnsignedS& Len);

		/** See @ref Merge() */
		static void Merge(const IntS1D& Array1,const UnsignedS& Incr1,const IntS1D& Array2,const UnsignedS& Incr2,
				const IntS1D& Array3,const UnsignedS& Incr3,IntS1DRef Array4,const UnsignedS& Incr4,const UnsignedS& Len);

		/** See @ref Merge() */
		static void Merge(const FloatM1D& Array1,const UnsignedS& Incr1,const FloatM1D& Array2,const UnsignedS& Incr2,
				const FloatM1D& Array3,const UnsignedS& Incr3,FloatM1DRef Array4,const UnsignedS& Incr4,const UnsignedS& Len);

		/** See @ref Merge() */
		static void Merge(const IntM1D& Array1,const UnsignedS& Incr1,const IntM1D& Array2,const UnsignedS& Incr2,
				const IntM1D& Array3,const UnsignedS& Incr3,IntM1DRef Array4,const UnsignedS& Incr4,const UnsignedS& Len);

		/**
		@par Synopsis
		
		- VP.Index(Array1, Array2, Incr2, Array3, Incr3, Len);
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\,IntS1D\,UnsignedS1D\, FloatM1D\,IntM1D\,UnsignedM1D Array1 }
		     @cell{ I }
		     @cell{ An array of input values }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\,FloatM1D Array2 }
		     @cell{ I }
		     @cell{ An array of floating point values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr2 }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\,IntS1D\,UnsignedS1D\, FloatM1D\,IntM1D\,UnsignedM1D Array3 }
		     @cell{ O }
		     @cell{ An array output values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr3 }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		@endtable
		
		@par Description
		
        The routine performs an indirect addressing or table lookup.
        Values of Array2 become indices to Array1 for insertion into
        Array3: 

		 Array3[n] = Array1[integer(Array2[n])]
		
        Array2 must be of float type. Array2 values are truncated, not
        rounded, to form the array index. Index() is the same as
        Gather(), except that Array2 is floating point. 

        Checks are performed for the legality of index values in Array2
        and error message is generated if there is not valid indices
        for Array1.

        Since the table Array1 cannot be overwritten, Array1 and Array3
        cannot be the same array.

		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ Array of input values }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ Indices values for Array1 }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ Increment value by which the array processing steps through Array2 }
		  @endrow
		  @startrow
		     @cell{ Array3 }
		     @cell{ Array of output values }
		  @endrow
		  @startrow
		     @cell{ Incr3 }
		     @cell{ Increment value by which the array processing steps through Array3 }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ Number of elements to process. }
		  @endrow
		@endtable
		
		@par Restrictions
		
		The expression (Len-1)*Incr2 gives the value of the last array
		index for Array2 and must be less than the size of Array2.
		
		The expression (Len-1)*Incr3 gives the value of the last array
		index for Array3 and must be less than the size of Array3.
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE 
		
		Incr2, Incr3, Len values must be greater than 0;  Array<i>N</i> size must greater than 0;
		
		 Array2,Array3 size must be greater than Last index value;
		
		- Array2 index attempted to go beyond the length of Array1
		
		@par Examples
		
		@code
FloatS1D Array1(20); // input array
//e.g. Array1 elements have values: 
//10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29
FloatS1D Array2(10); // indices input array
//e.g. Array2 elements have values: 
//0,2,4,6,8,10,12,14,16,18
FloatS1D Array3(10); // output array
VP.Index(Array1,Array2,1,Array3,1,10);
//After call Array3 = {10,12,14,16,18,20,22,24,26,28}
		@endcode
		
		@par See Also
		
        - TableLookup() - table lookup with no interpolation
        - Gather() - table lookup with no interpolation, integer indices
		*/
		static void Index(const FloatS1D& Array1,const FloatS1D& Array2,const UnsignedS& Incr2,
				FloatS1DRef Array3,const UnsignedS& Incr3,const UnsignedS& Len);

		/** See @ref Index() */
		static void Index(const FloatM1D& Array1,const FloatM1D& Array2,const UnsignedS& Incr2,
				FloatM1DRef Array3,const UnsignedS& Incr3,const UnsignedS& Len);

		/** See @ref Index() */
		static void Index(const IntS1D& Array1,const FloatS1D& Array2,const UnsignedS& Incr2,
				IntS1DRef Array3,const UnsignedS& Incr3,const UnsignedS& Len);

		/** See @ref Index() */
		static void Index(const IntM1D& Array1,const FloatM1D& Array2,const UnsignedS& Incr2,
				IntM1DRef Array3,const UnsignedS& Incr3,const UnsignedS& Len);

		/** See @ref Index() */
		static void Index(const UnsignedS1D& Array1,const FloatS1D& Array2,const UnsignedS& Incr2,
				UnsignedS1DRef Array3,const UnsignedS& Incr3,const UnsignedS& Len);

		/** See @ref Index() */
		static void Index(const UnsignedM1D& Array1,const FloatM1D& Array2,const UnsignedS& Incr2,
				UnsignedM1DRef Array3,const UnsignedS& Incr3,const UnsignedS& Len);

		/**
		@par Synopsis
		
		- VP.TableLookup(Array1, Array2, Gain, Offset, Incr2, Array3, Incr3, Len);
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\,IntS1D\,UnsignedS1D\, FloatM1D\,IntM1D\,UnsignedM1D Array1 }
		     @cell{ I }
		     @cell{ An array of input values }
		  @endrow
		  @startrow
		     @cell{ F FloatS1D\,IntS1D\,UnsignedS1D\, FloatM1D\,IntM1D\,UnsignedM1D Array2 }
		     @cell{ I }
		     @cell{ An array of input values }
		  @endrow
		  @startrow
		     @cell{ FloatS\,IntS\,UnsignedS Gain }
		     @cell{ I }
		     @cell{ Any value }
		  @endrow
		  @startrow
		     @cell{ FloatS\,IntS\,UnsignedS Offset }
		     @cell{ I }
		     @cell{ Any value }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr2 }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr2 }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\,IntS1D\,UnsignedS1D\, FloatM1D\,IntM1D\,UnsignedM1D Array3 }
		     @cell{ O }
		     @cell{ An array output values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr3 }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		@endtable
		
		@par Description
		
        The routine performs an indirect addressing or table lookup,
        with interpolation for values between whole indices.

		Values of Array2 become index offsets to Array1 values for insertion into Array3.
		
		Index offsets outside the range of the Array1, that is, less
		than 0.0 or greater than (Array1_length -1), are clipped at
		the values of Array1[0] or Array1[Array1_length -1]. With indices
		between whole numbers, the routine performs a linear interpolation
		between adjacent Array1 values to compute the value for Array3.
		
		The parameters Gain and Offset are first applied to the Array2
		elements, to allow it to be scaled to a legal range of array indices of the Array1.
		
		The algorithm used is:
		@code
for (int i = 0; i < len; i++) 
{
 index = (Gain * Array2[i*Incr2]) + Offset;
 if (index <= 0)
   Array3[i*Incr3] = Array1[0];
 else if (index >= (array1_len - 1))
   Array3[i*Incr3] = Array1[array1_len - 1];
 else
   {
   index_i = int(index);
   index_frac = index - (float)index_i;
   interpolation = index_frac*(Array1[j + 1] - Array1[j]);
   Array3[i*Incr3] = (Array1[index_i] + interpolation);
   }
}
		@endcode
		Since the table Array1 cannot be overwritten, Array1 and Array3 cannot be the same array.
		
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ Array of input values }
		  @endrow
		  @startrow
		     @cell{ Array2 }
		     @cell{ Indices values for Array1 }
		  @endrow
		  @startrow
		     @cell{ Gain }
		     @cell{ Used for scaling to a legal range of array indices of the Array1 }
		  @endrow
		  @startrow
		     @cell{ Offset }
		     @cell{ Used for scaling to a legal range of array indices of the Array1 }
		  @endrow
		  @startrow
		     @cell{ Incr2 }
		     @cell{ Increment value by which the array processing steps through Array2 }
		  @endrow
		  @startrow
		     @cell{ Array3 }
		     @cell{ Array of output values }
		  @endrow
		  @startrow
		     @cell{ Incr3 }
		     @cell{ Increment value by which the array processing steps through Array3 }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ Number of elements to process. }
		  @endrow
		@endtable
		
		@par Restrictions
		
		The expression (Len-1)*Incr2 gives the value of the last array
		index for Array2 and must be less than the size of Array2.
		
		The expression (Len-1)*Incr3 gives the value of the last array
		index for Array3 and must be less than the size of Array3.
		
		@par Errors
		
        - #ERR_PARAMETER_OUT_OF_RANGE 
          - Incr2, Incr3, Len values must be greater than 0;  
          - Array<i>N</i> size must greater than 0;
		  - Array2,Array3 size must be greater than Last index value;
		
		@par Examples
		
		@code
FloatS1D Array1(30);
FloatS1D Array2(32);
FloatS1D Array3(32);
//Array1 initiated by values - 0,5,10,15,20 ...140, 145 
//Array2 initiated by values - 1(0), 1.1(1), 1.2(2), 1.3(3), 1.4(4) ...
// ... 3.8(28), 3.9(29), -5(30) 100(31)
FloatS gain = 1.23;
FloatS offset = 4.56;
VP.TableLookup(Array1,Array2,gain,offset,1,Array3,1,32);
// array3 output values will be:
Array3[ 0] = 28.95000076; 
Array3[ 1] = 29.56500053; 
Array3[ 2] = 0.18000031;
Array3[ 3] = 30.79500008; 
Array3[ 4] = 31.40999985; 
Array3[ 5] = 32.02500153; 
Array3[ 6] = 32.63999939; 
Array3[ 7] = 33.25500107;
Array3[ 8] = 33.87000275;
Array3[ 9] = 34.48500061;
Array3[10] = 35.10000229;
Array3[11] = 35.71500015; 
Array3[17] = 39.40499878; 
Array3[18] = 40.01999664; 
Array3[19] = 40.63499451; 
Array3[20] = 41.24999619; 
Array3[21] = 41.86499786;
Array3[22] = 42.47999191; 
Array3[22] = 42.47999191; 
Array3[23] = 43.09499741; 
Array3[24] = 43.70999146; 
Array3[25] = 44.32498932; 
Array3[26] = 44.93999481; 
Array3[27] = 45.55499268; 
Array3[28] = 46.16999054; 
Array3[29] = 46.78499222; 
Array3[30] = 0.0; 
Array3[31] =145.00000000;
		@endcode

        @par See Also
        - Index() - table lookup with no interpolation, float indices
        - Gather() - table lookup with no interpolation, integer indices
*/
		static void TableLookup(const FloatS1D& Array1,const FloatS1D& Array2,const FloatS& Gain,const FloatS& Offset,const UnsignedS& Incr2,
				FloatS1DRef Array3,const UnsignedS& Incr3,const UnsignedS& Len);

		/** See @ref TableLookup() */
		static void TableLookup(const FloatM1D& Array1,const FloatM1D& Array2,const FloatS& Gain,const FloatS& Offset,const UnsignedS& Incr2,
				FloatM1DRef Array3,const UnsignedS& Incr3,const UnsignedS& Len);

		/** See @ref TableLookup() */
		static void TableLookup(const IntS1D& Array1,const IntS1D& Array2,const IntS& Gain,const IntS& Offset,const UnsignedS& Incr2,
				IntS1DRef Array3,const UnsignedS& Incr3,const UnsignedS& Len);

		/** See @ref TableLookup() */
		static void TableLookup(const IntM1D& Array1,const IntM1D& Array2,const IntS& Gain,const IntS& Offset,const UnsignedS& Incr2,
				IntM1DRef Array3,const UnsignedS& Incr3,const UnsignedS& Len);

		/** See @ref TableLookup() */
		static void TableLookup(const UnsignedS1D& Array1,const UnsignedS1D& Array2,const UnsignedS& Gain,const UnsignedS& Offset,const UnsignedS& Incr2,
				UnsignedS1DRef Array3,const UnsignedS& Incr3,const UnsignedS& Len);

		/** See @ref TableLookup() */
		static void TableLookup(const UnsignedM1D& Array1,const UnsignedM1D& Array2,const UnsignedS& Gain,const UnsignedS& Offset,const UnsignedS& Incr2,
				UnsignedM1DRef Array3,const UnsignedS& Incr3,const UnsignedS& Len);

        /** @} ARRANGE */

        /** @addtogroup GENERATE Array Generation
        @{
        @ingroup MATHAPIs
        */
		/**
		@par Synopsis
		
		- VP.Set(Value, Array1, Incr1, Len);
		
		@starttable 
		  @startrow
		     @header{ Arguments }
		     @header{ In/Out }
		     @header{ Acceptable Values }
		  @endrow
		  @startrow
		     @cell{ FloatS\, IntS\, UnsignedS\, FloatM\, IntM\, UnsignedM Value }
		     @cell{ I }
		     @cell{ Any value }
		  @endrow
		  @startrow
		     @cell{ FloatS1D\,IntS1D\,UnsignedS1D\, FloatM1D\,IntM1D\,UnsignedM1D Array1 }
		     @cell{ O }
		     @cell{ An array of output values }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Incr1 }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		  @startrow
		     @cell{ UnsignedS Len }
		     @cell{ I }
		     @cell{ An unsigned integer - greater than 0 }
		  @endrow
		@endtable
		
		@par Description
		
		The routine sets designated element of Array1 to the value Value. 
		
		@starttable 
		  @startrow
		     @header{ Argument }
		     @header{ Description }
		  @endrow
		  @startrow
		     @cell{ Value }
		     @cell{ The value for array initiation }
		  @endrow
		  @startrow
		     @cell{ Array1 }
		     @cell{ Output array of initiated values }
		  @endrow
		  @startrow
		     @cell{ Incr1 }
		     @cell{ Increment value by which the array processing steps through Array1 }
		  @endrow
		  @startrow
		     @cell{ Len }
		     @cell{ Number of elements to process. }
		  @endrow
		@endtable
		
		@par Restrictions
		
		The expression (Len-1)*Incr1 gives the value of the last array
		index for Array1 and must be less than the size of Array1.
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE 
		    - Incr1, Len values must be greater than 0;  Array1 size must greater than 0;
		    - Array1 size must be greater than Last index value;
		
		@par Examples
		
		@code
FloatS1D Array1(10, 5); // output array, initiated by 5.0 value
VP.Set(21,Array1,2,5);
//After call Array1 = {21,5,21,5,21,5,21,5,21,5}
		@endcode
		
		@par See Also
        
        - @ref Type_Assign "Assignment Operators & BIFs"
		
		*/
		static void Set(const FloatS& Value,FloatS1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len);

		/** See @ref Set() */
		static void Set(const FloatM& Value,FloatM1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len);

		/** See @ref Set() */
		static void Set(const IntS& Value,IntS1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len);

		/** See @ref Set() */
		static void Set(const IntM& Value,IntM1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len);

		/** See @ref Set() */
		static void Set(const UnsignedS& Value,UnsignedS1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len);

		/** See @ref Set() */
		static void Set(const UnsignedM& Value,UnsignedM1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len);
		
		/**
		@par Synopsis
		
		- VP.GenerateRamp(Offset, Gain, Array1, Incr1, Len);
		
		@starttable 
		@startrow
		@header{ Arguments }
		@header{ In/Out }
		@header{ Acceptable Values }
		@endrow
		@startrow
		@cell{ FloatS\, IntS\, UnsignedS\, FloatM\, IntM\, UnsignedM Offset }
		@cell{ I }
		@cell{ Any value }
		@endrow
		@startrow
		@cell{ FloatS\, IntS\, UnsignedS\, FloatM\, IntM\, UnsignedM Gain }
		@cell{ I }
		@cell{ Any value }
		@endrow
		@startrow
		@cell{ FloatS1D\, IntS1D\, UnsignedS1D\, FloatM1D\, IntM1D\, UnsignedM1D Array1 }
		@cell{ O }
		@cell{ An array of output values }
		@endrow
		@startrow
		@cell{ UnsignedS Incr1 }
		@cell{ I }
		@cell{ An unsigned integer - greater than 0 }
		@endrow
		@startrow
		@cell{ UnsignedS Len }
		@cell{ I }
		@cell{ An unsigned integer - greater than 0 }
		@endrow
		@endtable
		
		@par Description
		
		The routine creates a linear sequence with selectable starting 
        point(Offset) and slope(Gain). @newline
		Array1[i] = Gain*i + Offset. 
		
		@starttable 
		@startrow
		@header{ Argument }
		@header{ Description }
		@endrow
		@startrow
		@cell{ Offset }
		@cell{ The starting value of the ramp }
		@endrow
		@startrow
		@cell{ Gain }
		@cell{ The value of the slope/gain }
		@endrow
		@startrow
		@cell{ Array1 }
		@cell{ Output array of ramp values }
		@endrow
		@startrow
		@cell{ Incr1 }
		@cell{ Increment value by which the array processing steps through Array1 }
		@endrow
		@startrow
		@cell{ Len }
		@cell{ Number of elements to process. }
		@endrow
		@endtable
		
		@par Restrictions
		
		The expression (Len-1)*Incr1 gives the value of the last array
		index for Array1 and must be less than the size of Array1. The 
        Offset, Gain, and output array must all be the same type.
		
		@par Errors
		
		
		- #ERR_PARAMETER_OUT_OF_RANGE 
		- Incr1, Len values must be greater than 0;  Array1 size must greater than 0;
		- Array1 size must be greater than last index value;
		
		@par Examples
		
		@code
FloatS1D Array1(10,0.0); // output array, initiated by 0.0 value
VP.GenerateRamp(1,2,Array1,1,10); // Offset=1,Gain=2
//After call Array1 = {1,3,5,7,9,11,13,15,17,19}
Array1 = 0.0;
VP.GenerateRamp(1,2,Array1,2,5); // Incr1=2
//After call Array1 = {1,0,3,0,5,0,7,0,9,0}
		@endcode
		
		@par See Also
        
        - @ref UTL_MATH::GenerateRamp() "MATH.GenerateRamp()" - generate ramp but no step increment argument
		
		*/
		static void GenerateRamp(const FloatS& Offset,const FloatS& Gain,FloatS1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len);
		
		/** See @ref GenerateRamp() */
		static void GenerateRamp(const FloatM& Offset,const FloatM& Gain,FloatM1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len);
		
		/** See @ref GenerateRamp() */
		static void GenerateRamp(const IntS& Offset,const IntS& Gain,IntS1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len);
		
		/** See @ref GenerateRamp() */
		static void GenerateRamp(const IntM& Offset,const IntM& Gain,IntM1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len);
		
		/** See @ref GenerateRamp() */
		static void GenerateRamp(const UnsignedS& Offset,const UnsignedS& Gain,UnsignedS1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len);
		
		/** See @ref GenerateRamp() */
		static void GenerateRamp(const UnsignedM& Offset,const UnsignedM& Gain,UnsignedM1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len);
        /** @} GENERATE */
      /** @} MATH */
		
    };
    extern UTL_VP VP;     /**< Instantiated class for @ref VPAPIs "VP.*" built-in math functions */
		

}

