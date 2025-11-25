// ****************************** Unison ***************************************
// ArithmeticComplex.cpp
// Source for VP Arithmetic and Complex functions. 
// Originally called vector processor routines
// ****************************** Unison ***************************************

#include <MtStack.h>
#include "vector"
#include "UnisonErrors.h"
#include <UTL_TracerExtensions.h>
#include <Profiler/ProfilerTimer.hxx>
#include <math.h>
#include <complex>
#include "internal/Vp.h"

using namespace UTL;


static UnsignedS minArraySize( const UnsignedS& Len, const UnsignedS& Incr )
{ 
    return (Len-1)*Incr;
}

static UnsignedS minArraySizeComplex( const UnsignedS& Len, const UnsignedS& Incr )
{ 
    return ((Len-1)*Incr+1)*2;
}

//######################################################################
//###########    Common functions for 3 arrays #########################
//######################################################################
// 
static bool checkInputParams( int sizeArray1, const UnsignedS& Incr1,
                              int sizeArray2, const UnsignedS& Incr2,
                              int sizeArray3, const UnsignedS& Incr3,
                              const UnsignedS& Len, const StringS& functName,
                              UnsignedS (*checker)( const UnsignedS&, const UnsignedS& ) )
{   
    bool checkPass = true; 

    // Ensure increments and len are not zero
    if( Incr1 == 0 || Incr2 == 0 || Incr3 == 0 || Len == 0 )
    {
        UTL_ErrorValueList value_list;
        value_list.push_back( UTL_ErrorValueInfo( "Incr1", Incr1 ) );
        value_list.push_back( UTL_ErrorValueInfo( "Incr2", Incr2 ) );
        value_list.push_back( UTL_ErrorValueInfo( "Incr3", Incr3 ) );
        value_list.push_back( UTL_ErrorValueInfo( "Len", Len ) );
        UTL_ReportError( UTL_ERR_PARAMETER_OUT_OF_RANGE, 
            functName + " function - "
            "Increments and Len must be greater of 0", 
            UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__ );    

        checkPass = false;
    }

    // Ensure last index value must be less than size of Array1
    if( sizeArray1 < (checker)( Len, Incr1 ) )
    {
        UTL_ErrorValueList value_list;
        value_list.push_back( UTL_ErrorValueInfo( "Array1 size", UnsignedS( sizeArray1 ) ) );
        value_list.push_back( UTL_ErrorValueInfo( "Incr1", Incr1 ) );
        value_list.push_back( UTL_ErrorValueInfo( "Len", Len ) );
        value_list.push_back( UTL_ErrorValueInfo( "Required Array1 size", (checker)( Len, Incr1 ) ) );
        UTL_ReportError( UTL_ERR_PARAMETER_OUT_OF_RANGE, 
            functName + " function - "
            "Passed Array1 size is less than required", 
            UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__ );    

        checkPass = false;
    }

    // Ensure last index value must be less than size of Array2
    if( sizeArray2 < (checker)( Len, Incr2 ) )
    {
        UTL_ErrorValueList value_list;
        value_list.push_back( UTL_ErrorValueInfo( "Array2 size", UnsignedS( sizeArray2 ) ) );
        value_list.push_back( UTL_ErrorValueInfo( "Incr2", Incr2 ) );
        value_list.push_back( UTL_ErrorValueInfo( "Len", Len ) );
        value_list.push_back( UTL_ErrorValueInfo( "Required Array2 size", (checker)( Len, Incr2 ) ) );
        UTL_ReportError( UTL_ERR_PARAMETER_OUT_OF_RANGE, 
            functName + " function - "
            "Passed Array2 size is less than required", 
            UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__ );    

        checkPass = false;
    }

    // Ensure last index value must be less than size of Array3
    if( sizeArray3 < (checker)( Len, Incr3 ) )
    {
        UTL_ErrorValueList value_list;
        value_list.push_back( UTL_ErrorValueInfo( "Array3 size", UnsignedS( sizeArray3 ) ) );
        value_list.push_back( UTL_ErrorValueInfo( "Incr3", Incr3 ) );
        value_list.push_back( UTL_ErrorValueInfo( "Len", Len ) );
        value_list.push_back( UTL_ErrorValueInfo( "Required Array3 size",  (checker)( Len, Incr3 ) ) );
        UTL_ReportError( UTL_ERR_PARAMETER_OUT_OF_RANGE, 
            functName + " function - "
            "Passed Array3 size is less than required", 
            UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__ );    

        checkPass = false;
    }

    return checkPass;
}

template <class T, class TRef, class S>
static void runSingleArray( const T& Array1, const UnsignedS& Incr1,
                            const T& Array2, const UnsignedS& Incr2,
                            TRef Array3, const UnsignedS& Incr3, const UnsignedS& Len,
                            void (*function)( const S*, unsigned int, 
                                              const S*, unsigned int, S*, unsigned int, unsigned int ),
                            const StringS& functName, bool isComplex = false )
{
    // Obtain pointers to the raw data:
    const S *array1_from, *array1_to;
    const S *array2_from, *array2_to;
    S *array3_from, *array3_to;

    UTL_SV_Helpers::GetPointers( Array1 ,  array1_from, array1_to );
    UTL_SV_Helpers::GetPointers( Array2 ,  array2_from, array2_to );
    UTL_SV_Helpers::GetPointers( Array3 ,  array3_from, array3_to );

    if( !checkInputParams( array1_to-array1_from, Incr1, array2_to-array2_from, Incr2,
                           array3_to-array3_from, Incr3, Len, functName, 
                           isComplex ? minArraySizeComplex : minArraySize ) )
        return;


    unsigned int incr1 = Incr1.GetScalarValue();
    unsigned int incr2 = Incr2.GetScalarValue();
    unsigned int incr3 = Incr3.GetScalarValue();
    unsigned int len   = Len.GetScalarValue();

    // Run
    (function)(  array1_from, incr1, array2_from, incr2, array3_from, incr3, len );
}

template <class T, class TRef>
static void runMultiArray( const T& Array1, const UnsignedM& Incr1,
                           const T& Array2, const UnsignedM& Incr2,
                           TRef Array3, const UnsignedM& Incr3, const UnsignedM& Len, 
                           void (*function)(UTL_MT_StackS &))
{
    UTL_MT_Stack stack;
    stack.Push( Array1 );
    stack.Push( Incr1 );
    stack.Push( Array2 );
    stack.Push( Incr2 );
    stack.Push( Array3 );
    stack.Push( Incr3 );
    stack.Push( Len );

    UTL_MT_Execute( (function), stack );
}

// S version
template <class T, class TRef>
static void runMultiArray( const T& Array1, const UnsignedS& Incr1,
                           const T& Array2, const UnsignedS& Incr2,
                           TRef Array3, const UnsignedS& Incr3, const UnsignedS& Len, 
                           void (*function)(UTL_MT_StackS &))
{
    runMultiArray
    (
        Array1, UnsignedM(Incr1),
        Array2, UnsignedM(Incr2),
        Array3, UnsignedM(Incr3),
        UnsignedM(Len),
        function
    );
}

static void Run_ss( UTL_MT_StackS& stack, 
                    void (*function)( const double*, unsigned int, 
                                      const double*, unsigned int, double*, unsigned int, unsigned int ))
{
    // Pop pointers to the arguments from the stack:
    const double *array1_from, *array1_to;
    const double *array2_from, *array2_to;
    double *array3_from, *array3_to;

    stack.PopConstFloat( array1_from, array1_to ); 
    const UnsignedS incr1 = stack.PopConstUnsignedS();
    stack.PopConstFloat( array2_from, array2_to ); 
    const UnsignedS incr2 = stack.PopConstUnsignedS();
    stack.PopFloat( array3_from, array3_to ); 
    const UnsignedS incr3 = stack.PopConstUnsignedS();
    const UnsignedS len = stack.PopConstUnsignedS();


    (function)( array1_from, incr1, array2_from, incr2, array3_from, incr3, len );
}

static void Run_ssInt( UTL_MT_StackS& stack, 
                       void (*function)( const int*, unsigned int, 
                                         const int*, unsigned int, int*, unsigned int, unsigned int ))
{
    // Pop pointers to the arguments from the stack:
    const int *array1_from, *array1_to;
    const int *array2_from, *array2_to;
    int *array3_from, *array3_to;

    stack.PopConstInt( array1_from, array1_to ); 
    const UnsignedS incr1 = stack.PopConstUnsignedS();
    stack.PopConstInt( array2_from, array2_to ); 
    const UnsignedS incr2 = stack.PopConstUnsignedS();
    stack.PopInt( array3_from, array3_to ); 
    const UnsignedS incr3 = stack.PopConstUnsignedS();
    const UnsignedS len = stack.PopConstUnsignedS();

    (function)( array1_from, incr1, array2_from, incr2, array3_from, incr3, len );
}

static void Run_ssUns( UTL_MT_StackS& stack, 
                       void (*function)( const unsigned int*, unsigned int, 
                                         const unsigned int*, unsigned int, unsigned int*, unsigned int, unsigned int ))
{
    // Pop pointers to the arguments from the stack:
    const unsigned int *array1_from, *array1_to;
    const unsigned int *array2_from, *array2_to;
    unsigned int *array3_from, *array3_to;

    stack.PopConstUnsigned( array1_from, array1_to ); 
    const UnsignedS incr1 = stack.PopConstUnsignedS();
    stack.PopConstUnsigned( array2_from, array2_to ); 
    const UnsignedS incr2 = stack.PopConstUnsignedS();
    stack.PopUnsigned( array3_from, array3_to ); 
    const UnsignedS incr3 = stack.PopConstUnsignedS();
    const UnsignedS len = stack.PopConstUnsignedS();


    (function)( array1_from, incr1, array2_from, incr2, array3_from, incr3, len );
}

//######################################################################
//###########    Common functions for 2 arrays #########################
//######################################################################
// 
static bool checkInputParams( int sizeArray1, const UnsignedS& Incr1,
                              int sizeArray2, const UnsignedS& Incr2,
                              const UnsignedS& Len, const StringS& functName,
                              UnsignedS (*checker)( const UnsignedS&, const UnsignedS& ) )
{   
    bool checkPass = true;    

    // Ensure increments and len are not zero
    if( Incr1 == 0 || ( Incr2 == 0 && functName != "UTL_VP::Mgsq" ) || Len == 0 )
    {
        UTL_ErrorValueList value_list;
        value_list.push_back( UTL_ErrorValueInfo( "Incr1", Incr1 ) );
        value_list.push_back( UTL_ErrorValueInfo( "Incr2", Incr2 ) );
        value_list.push_back( UTL_ErrorValueInfo( "Len", Len ) );
        UTL_ReportError( UTL_ERR_PARAMETER_OUT_OF_RANGE, 
            functName + " function - "
            "Increments and Len must be greater of 0", 
            UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__ );    

        checkPass = false;
    }

    // Ensure last index value must be less than size of Array1
    if( sizeArray1 < (checker)( Len, Incr1 ) )
    {
        UTL_ErrorValueList value_list;
        value_list.push_back( UTL_ErrorValueInfo( "Array1 size", UnsignedS( sizeArray1 ) ) );
        value_list.push_back( UTL_ErrorValueInfo( "Incr1", Incr1 ) );
        value_list.push_back( UTL_ErrorValueInfo( "Len", Len ) );
        value_list.push_back( UTL_ErrorValueInfo( "Required Array1 size", (checker)( Len, Incr1 ) ) );
        UTL_ReportError( UTL_ERR_PARAMETER_OUT_OF_RANGE, 
            functName + " function - "
            "Passed Array1 size is less than required", 
            UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__ );    

        checkPass = false;
    }
    // check size of array for UTL_VP::Mgsq, when Incr2 = 0 (to get contiguous real values)
    // when Incr2 = 0 return array2 has only real values  - [0]-mag0,[1]-mag1,[2]-mag2,...[Len-1]-mag(Len-1)
    // when Incr2 > 0 return array2 has complex values, but imag part = 0.0
    // e,g. when Incr2 =1 : [0]-mag0,[1]-0.0,[2]-mag1,[3]-0.0,[4]-mag2,[5]-0.0...
    if ( functName == "UTL_VP::Mgsq" && Incr2 == 0 &&  sizeArray2 <  Len )
    {
        UTL_ErrorValueList value_list;
        value_list.push_back( UTL_ErrorValueInfo( "Array2 size", UnsignedS( sizeArray2 ) ) );
        value_list.push_back( UTL_ErrorValueInfo( "Incr2", Incr2 ) );
        value_list.push_back( UTL_ErrorValueInfo( "Len", Len ) );
        value_list.push_back( UTL_ErrorValueInfo( "Required Array2 size", Len ) );
        UTL_ReportError( UTL_ERR_PARAMETER_OUT_OF_RANGE, 
            functName + " function - "
            "Passed Array2 size is less than required", 
            UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__ );    
        checkPass = false;
    }
    // when Incr2 = 0, checker return 2
    // Ensure last index value must be less than size of Array2
    if( sizeArray2 < (checker)( Len, Incr2 ) )
    {
        UTL_ErrorValueList value_list;
        value_list.push_back( UTL_ErrorValueInfo( "Array2 size", UnsignedS( sizeArray2 ) ) );
        value_list.push_back( UTL_ErrorValueInfo( "Incr2", Incr2 ) );
        value_list.push_back( UTL_ErrorValueInfo( "Len", Len ) );
        value_list.push_back( UTL_ErrorValueInfo( "Required Array2 size", (checker)( Len, Incr2 ) ) );
        UTL_ReportError( UTL_ERR_PARAMETER_OUT_OF_RANGE, 
            functName + " function - "
            "Passed Array2 size is less than required", 
            UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__ );    

        checkPass = false;
    }
    return checkPass;
}

template <class T, class TRef, class S>
static void runSingleArray( const T& Array1, const UnsignedS& Incr1,
                            TRef Array2, const UnsignedS& Incr2, const UnsignedS& Len,
                            void (*function)( const S*, unsigned int, 
                                              S*, unsigned int, unsigned int ),
                            const StringS& functName, bool isComplex = false )
{
    // Obtain pointers to the raw data:
    const S *array1_from, *array1_to;
    S *array2_from, *array2_to;

    UTL_SV_Helpers::GetPointers( Array1 ,  array1_from, array1_to );
    UTL_SV_Helpers::GetPointers( Array2 ,  array2_from, array2_to );

    if( !checkInputParams( array1_to-array1_from, Incr1, array2_to-array2_from, Incr2,
                           Len, functName, 
                           isComplex ? minArraySizeComplex : minArraySize ) )
        return;


    unsigned int incr1 = Incr1.GetScalarValue();
    unsigned int incr2 = Incr2.GetScalarValue();
    unsigned int len   = Len.GetScalarValue();

    // Run
    (function)(  array1_from, incr1, array2_from, incr2, len );
}

template <class T, class TRef>
static void runMultiArray( const T& Array1, const UnsignedM& Incr1,
                           TRef Array2, const UnsignedM& Incr2, const UnsignedM& Len, 
                           void (*function)(UTL_MT_StackS &) )
{
    UTL_MT_Stack stack;
    stack.Push( Array1 );
    stack.Push( Incr1 );
    stack.Push( Array2 );
    stack.Push( Incr2 );
    stack.Push( Len );

    UTL_MT_Execute( (function), stack );
}

// S version
template <class T, class TRef>
static void runMultiArray( const T& Array1, const UnsignedS& Incr1,
                           TRef Array2, const UnsignedS& Incr2, const UnsignedS& Len, 
                           void (*function)(UTL_MT_StackS &) )
{
    runMultiArray
    (
        Array1, UnsignedM(Incr1),
        Array2, UnsignedM(Incr2),
        UnsignedM(Len),
        function
    );
}

static void Run_ss( UTL_MT_StackS& stack, 
                    void (*function)( const double*, unsigned int, 
                                      double*, unsigned int, unsigned int ))
{
    // Pop pointers to the arguments from the stack:
    const double *array1_from, *array1_to;
    double *array2_from, *array2_to;

    stack.PopConstFloat( array1_from, array1_to ); 
    const UnsignedS incr1 = stack.PopConstUnsignedS();
    stack.PopFloat( array2_from, array2_to ); 
    const UnsignedS incr2 = stack.PopConstUnsignedS();
    const UnsignedS len = stack.PopConstUnsignedS();


    (function)( array1_from, incr1, array2_from, incr2, len );
}

static void Run_ssInt( UTL_MT_StackS& stack, 
                       void (*function)( const int*, unsigned int, 
                                         int*, unsigned int, unsigned int ))
{
    // Pop pointers to the arguments from the stack:
    const int *array1_from, *array1_to;
    int *array2_from, *array2_to;

    stack.PopConstInt( array1_from, array1_to ); 
    const UnsignedS incr1 = stack.PopConstUnsignedS();
    stack.PopInt( array2_from, array2_to ); 
    const UnsignedS incr2 = stack.PopConstUnsignedS();
    const UnsignedS len = stack.PopConstUnsignedS();


    (function)( array1_from, incr1, array2_from, incr2, len );
}

//######################################################################
//###########    Common functions for scalar + 2 arrays ################
//######################################################################
// 

template <class C, class T, class TRef, class S>
static void runSingleArray( const C& Scl, const T& Array1, const UnsignedS& Incr1,
                            TRef Array2, const UnsignedS& Incr2, const UnsignedS& Len,
                            void (*function)( S, const S*, unsigned int, 
                                              S*, unsigned int, unsigned int ),
                            const StringS& functName )
{
    // Obtain pointers to the raw data:
    const S *array1_from, *array1_to;
    S *array2_from, *array2_to;

    UTL_SV_Helpers::GetPointers( Array1 ,  array1_from, array1_to );
    UTL_SV_Helpers::GetPointers( Array2 ,  array2_from, array2_to );

    if( !checkInputParams( array1_to-array1_from, Incr1, array2_to-array2_from, Incr2,
                           Len, functName, minArraySize ) )
        return;

    S scl = Scl.GetScalarValue();
    unsigned int incr1 = Incr1.GetScalarValue();
    unsigned int incr2 = Incr2.GetScalarValue();
    unsigned int len   = Len.GetScalarValue();

    // Run
    (function)( scl, array1_from, incr1, array2_from, incr2, len );
}

template <class T, class TRef, class C>
static void runMultiArray( const C& Scl, const T& Array1, const UnsignedM& Incr1,
                           TRef Array2, const UnsignedM& Incr2, const UnsignedM& Len, 
                           void (*function)(UTL_MT_StackS &) )
{
    UTL_MT_Stack stack;
    stack.Push( Scl );
    stack.Push( Array1 );
    stack.Push( Incr1 );
    stack.Push( Array2 );
    stack.Push( Incr2 );
    stack.Push( Len );

    UTL_MT_Execute( (function), stack );
}

// S version
template <class T, class TRef, class C>
static void runMultiArray( const C& Scl, const T& Array1, const UnsignedS& Incr1,
                           TRef Array2, const UnsignedS& Incr2, const UnsignedS& Len, 
                           void (*function)(UTL_MT_StackS &) )
{
    runMultiArray
    (
        Scl,
        Array1, UnsignedM(Incr1),
        Array2, UnsignedM(Incr2),
        UnsignedM(Len),
        function
    );
}

static void Run_ss( UTL_MT_StackS& stack, 
                    void (*function)( double, const double*, unsigned int, 
                                      double*, unsigned int, unsigned int ))
{
    // Pop pointers to the arguments from the stack:
    const double *array1_from, *array1_to;
    double *array2_from, *array2_to;

    const FloatS scl = stack.PopConstFloatS();
    stack.PopConstFloat( array1_from, array1_to ); 
    const UnsignedS incr1 = stack.PopConstUnsignedS();
    stack.PopFloat( array2_from, array2_to ); 
    const UnsignedS incr2 = stack.PopConstUnsignedS();
    const UnsignedS len = stack.PopConstUnsignedS();


    (function)( scl, array1_from, incr1, array2_from, incr2, len );
}

static void Run_ssInt( UTL_MT_StackS& stack, 
                       void (*function)( int, const int*, unsigned int, 
                                         int*, unsigned int, unsigned int ))
{
    // Pop pointers to the arguments from the stack:
    const int *array1_from, *array1_to;
    int *array2_from, *array2_to;

    const IntS scl = stack.PopConstIntS();
    stack.PopConstInt( array1_from, array1_to ); 
    const UnsignedS incr1 = stack.PopConstUnsignedS();
    stack.PopInt( array2_from, array2_to ); 
    const UnsignedS incr2 = stack.PopConstUnsignedS();
    const UnsignedS len = stack.PopConstUnsignedS();


    (function)( scl, array1_from, incr1, array2_from, incr2, len );
}

static void Run_ssUns( UTL_MT_StackS& stack, 
                       void (*function)( unsigned int, const unsigned int*, unsigned int, 
                                         unsigned int*, unsigned int, unsigned int ))
{
    // Pop pointers to the arguments from the stack:
    const unsigned int *array1_from, *array1_to;
    unsigned int *array2_from, *array2_to;

    const UnsignedS scl = stack.PopConstUnsignedS();
    stack.PopConstUnsigned( array1_from, array1_to ); 
    const UnsignedS incr1 = stack.PopConstUnsignedS();
    stack.PopUnsigned( array2_from, array2_to ); 
    const UnsignedS incr2 = stack.PopConstUnsignedS();
    const UnsignedS len = stack.PopConstUnsignedS();


    (function)( scl, array1_from, incr1, array2_from, incr2, len );
}

//######################################################################
//###########    Common functions for return scalar + 2 arrays #########
//######################################################################
// 

template <class C, class T, class S>
static C runSingleArray( const T& Array1, const UnsignedS& Incr1,
                         const T& Array2, const UnsignedS& Incr2, const UnsignedS& Len,
                         S (*function)( const S*, unsigned int, 
                                        const S*, unsigned int, unsigned int ),
                         const StringS& functName )
{
    // Obtain pointers to the raw data:
    const S *array1_from, *array1_to;
    const S *array2_from, *array2_to;

    UTL_SV_Helpers::GetPointers( Array1 ,  array1_from, array1_to );
    UTL_SV_Helpers::GetPointers( Array2 ,  array2_from, array2_to );

    if( !checkInputParams( array1_to-array1_from, Incr1, array2_to-array2_from, Incr2,
                           Len, functName, minArraySize ) )
        return 0;

    unsigned int incr1 = Incr1.GetScalarValue();
    unsigned int incr2 = Incr2.GetScalarValue();
    unsigned int len   = Len.GetScalarValue();

    // Run
    return (function)( array1_from, incr1, array2_from, incr2, len );
}

template <class T, class C>
static C runMultiArray( const T& Array1, const UnsignedM& Incr1,
                        const T& Array2, const UnsignedM& Incr2, const UnsignedM& Len, 
                        void (*function)(UTL_MT_StackS &) )
{
    C Result( 0 );
    UTL_MT_Stack stack;
    stack.Push( Result );
    stack.Push( Array1 );
    stack.Push( Incr1 );
    stack.Push( Array2 );
    stack.Push( Incr2 );
    stack.Push( Len );

    UTL_MT_Execute( (function), stack );

    return Result;
}

// S version
template <class T, class C>
static C runMultiArray( const T& Array1, const UnsignedS& Incr1,
                        const T& Array2, const UnsignedS& Incr2, const UnsignedS& Len, 
                        void (*function)(UTL_MT_StackS &) )
{
    return runMultiArray<T,C>
    (
        Array1, UnsignedM(Incr1),
        Array2, UnsignedM(Incr2),
        UnsignedM(Len),
        function
    );
}

static void Run_ss( UTL_MT_StackS& stack, 
                    double (*function)( const double*, unsigned int, 
                                        const double*, unsigned int, unsigned int ))
{
    // Pop pointers to the arguments from the stack:
    const double *array1_from, *array1_to;
    const double *array2_from, *array2_to;

    FloatS& result = stack.PopFloatS();
    stack.PopConstFloat( array1_from, array1_to ); 
    const UnsignedS incr1 = stack.PopConstUnsignedS();
    stack.PopConstFloat( array2_from, array2_to ); 
    const UnsignedS incr2 = stack.PopConstUnsignedS();
    const UnsignedS len = stack.PopConstUnsignedS();


    result = (function)( array1_from, incr1, array2_from, incr2, len );
}

static void Run_ssInt( UTL_MT_StackS& stack, 
                       int (*function)( const int*, unsigned int, 
                                        const int*, unsigned int, unsigned int ))
{
    // Pop pointers to the arguments from the stack:
    const int *array1_from, *array1_to;
    const int *array2_from, *array2_to;

    IntS& result = stack.PopIntS();
    stack.PopConstInt( array1_from, array1_to ); 
    const UnsignedS incr1 = stack.PopConstUnsignedS();
    stack.PopConstInt( array2_from, array2_to ); 
    const UnsignedS incr2 = stack.PopConstUnsignedS();
    const UnsignedS len = stack.PopConstUnsignedS();


    result = (function)( array1_from, incr1, array2_from, incr2, len );
}

static void Run_ssUns( UTL_MT_StackS& stack, 
                       unsigned int (*function)( const unsigned int*, unsigned int, 
                                                 const unsigned int*, unsigned int, unsigned int ))
{
    // Pop pointers to the arguments from the stack:
    const unsigned int *array1_from, *array1_to;
    const unsigned int *array2_from, *array2_to;

    UnsignedS& result = stack.PopUnsignedS();
    stack.PopConstUnsigned( array1_from, array1_to ); 
    const UnsignedS incr1 = stack.PopConstUnsignedS();
    stack.PopConstUnsigned( array2_from, array2_to ); 
    const UnsignedS incr2 = stack.PopConstUnsignedS();
    const UnsignedS len = stack.PopConstUnsignedS();


    result = (function)( array1_from, incr1, array2_from, incr2, len );
}

//######################################################################
//###########    Common functions for return scalar + 1 array ##########
//######################################################################
// 

static bool checkInputParams( int sizeArray1, const UnsignedS& Incr1,
                              const UnsignedS& Len, const StringS& functName )
{   
    bool checkPass = true;    

    // Ensure increments and len are not zero
    if( Incr1 == 0 || Len == 0 )
    {
        UTL_ErrorValueList value_list;
        value_list.push_back( UTL_ErrorValueInfo( "Incr1", Incr1 ) );
        value_list.push_back( UTL_ErrorValueInfo( "Len", Len ) );
        UTL_ReportError( UTL_ERR_PARAMETER_OUT_OF_RANGE, 
            functName + " function - "
            "Increments and Len must be greater of 0", 
            UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__ );    

        checkPass = false;
    }

    // Ensure last index value must be less than size of Array1
    if( sizeArray1 < minArraySize( Len, Incr1 ) )
    {
        UTL_ErrorValueList value_list;
        value_list.push_back( UTL_ErrorValueInfo( "Array1 size", UnsignedS( sizeArray1 ) ) );
        value_list.push_back( UTL_ErrorValueInfo( "Incr1", Incr1 ) );
        value_list.push_back( UTL_ErrorValueInfo( "Len", Len ) );
        value_list.push_back( UTL_ErrorValueInfo( "Required Array1 size", minArraySize( Len, Incr1 ) ) );
        UTL_ReportError( UTL_ERR_PARAMETER_OUT_OF_RANGE, 
            functName + " function - "
            "Passed Array1 size is less than required", 
            UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__ );    

        checkPass = false;
    }

    return checkPass;
}

template <class C, class T, class S>
static C runSingleArray( const T& Array1, const UnsignedS& Incr1,const UnsignedS& Len,
                         S (*function)( const S*, unsigned int, unsigned int ),
                         const StringS& functName )
{
    // Obtain pointers to the raw data:
    const S *array1_from, *array1_to;

    UTL_SV_Helpers::GetPointers( Array1 ,  array1_from, array1_to );

    if( !checkInputParams( array1_to-array1_from, Incr1, Len, functName ) )
        return 0;

    unsigned int incr1 = Incr1.GetScalarValue();
    unsigned int len   = Len.GetScalarValue();

    // Run
    return (function)( array1_from, incr1, len );
}

template <class T, class C>
static C runMultiArray( const T& Array1, const UnsignedM& Incr1, const UnsignedM& Len, 
                        void (*function)(UTL_MT_StackS &) )
{
    C Result( 0 );
    UTL_MT_Stack stack;
    stack.Push( Result );
    stack.Push( Array1 );
    stack.Push( Incr1 );
    stack.Push( Len );

    UTL_MT_Execute( (function), stack );

    return Result;
}

// S version
template <class T, class C>
static C runMultiArray( const T& Array1, const UnsignedS& Incr1, const UnsignedS& Len, 
                        void (*function)(UTL_MT_StackS &) )
{
    return runMultiArray<T,C>
    (
        Array1, UnsignedM(Incr1),
        UnsignedM(Len),
        function
    );
}

static void Run_ss( UTL_MT_StackS& stack, 
                    double (*function)( const double*, unsigned int,  unsigned int ))
{
    // Pop pointers to the arguments from the stack:
    const double *array1_from, *array1_to;

    FloatS& result = stack.PopFloatS();
    stack.PopConstFloat( array1_from, array1_to ); 
    const UnsignedS incr1 = stack.PopConstUnsignedS();
    const UnsignedS len = stack.PopConstUnsignedS();

    result = (function)( array1_from, incr1, len );
}

static void Run_ssInt( UTL_MT_StackS& stack, 
                       int (*function)( const int*, unsigned int, unsigned int ))
{
    // Pop pointers to the arguments from the stack:
    const int *array1_from, *array1_to;

    IntS& result = stack.PopIntS();
    stack.PopConstInt( array1_from, array1_to ); 
    const UnsignedS incr1 = stack.PopConstUnsignedS();
    const UnsignedS len = stack.PopConstUnsignedS();


    result = (function)( array1_from, incr1, len );
}

static void Run_ssUns( UTL_MT_StackS& stack, 
                       unsigned int (*function)( const unsigned int*, unsigned int, unsigned int ))
{
    // Pop pointers to the arguments from the stack:
    const unsigned int *array1_from, *array1_to;

    UnsignedS& result = stack.PopUnsignedS();
    stack.PopConstUnsigned( array1_from, array1_to ); 
    const UnsignedS incr1 = stack.PopConstUnsignedS();
    const UnsignedS len = stack.PopConstUnsignedS();


    result = (function)( array1_from, incr1, len );
}

//######################################################################
//###########    Common functions for Npolinomial ######################
//######################################################################
// 
static bool checkInputParams( int sizeArray1, const UnsignedS& Incr1,
                              int sizeCoeffArray2, const UnsignedS& Incr2,
                              int sizeArray3, const UnsignedS& Incr3,
                              const UnsignedS& Len, const UnsignedS& Iorder, const StringS& functName )
{   
    bool checkPass = true; 

    // Ensure increments and len are not zero
    if( Incr1 == 0 || Incr2 == 0 || Incr3 == 0 || Len == 0 )
    {
        UTL_ErrorValueList value_list;
        value_list.push_back( UTL_ErrorValueInfo( "Incr1", Incr1 ) );
        value_list.push_back( UTL_ErrorValueInfo( "Incr2", Incr2 ) );
        value_list.push_back( UTL_ErrorValueInfo( "Incr3", Incr3 ) );
        value_list.push_back( UTL_ErrorValueInfo( "Len", Len ) );
        UTL_ReportError( UTL_ERR_PARAMETER_OUT_OF_RANGE, 
            functName + " function - "
            "Increments and Len must be greater of 0", 
            UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__ );    

        checkPass = false;
    }

    // Ensure Iorder
    if( Iorder < 2 )
    {
        UTL_ErrorValueList value_list;
        value_list.push_back( UTL_ErrorValueInfo( "Iorder", Iorder ) );
        UTL_ReportError( UTL_ERR_PARAMETER_OUT_OF_RANGE, 
            functName + " function - "
            "Iorder must be greater of 2", 
            UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__ );    

        checkPass = false;
    }

    // Ensure last index value must be less than size of Array1
    if( sizeArray1 < minArraySize( Len, Incr1 ) )
    {
        UTL_ErrorValueList value_list;
        value_list.push_back( UTL_ErrorValueInfo( "Array1 size", UnsignedS( sizeArray1 ) ) );
        value_list.push_back( UTL_ErrorValueInfo( "Incr1", Incr1 ) );
        value_list.push_back( UTL_ErrorValueInfo( "Len", Len ) );
        value_list.push_back( UTL_ErrorValueInfo( "Required Array1 size", minArraySize( Len, Incr1 ) ) );
        UTL_ReportError( UTL_ERR_PARAMETER_OUT_OF_RANGE, 
            functName + " function - "
            "Passed Array1 size is less than required", 
            UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__ );    

        checkPass = false;
    }

    // Ensure last index value must be less than size of CoeffArray2
    if( sizeCoeffArray2 < minArraySize( Len, Incr2 ) )
    {
        UTL_ErrorValueList value_list;
        value_list.push_back( UTL_ErrorValueInfo( "CoeffArray2 size", UnsignedS( sizeCoeffArray2 ) ) );
        value_list.push_back( UTL_ErrorValueInfo( "Incr2", Incr2 ) );
        value_list.push_back( UTL_ErrorValueInfo( "Len", Len ) );
        value_list.push_back( UTL_ErrorValueInfo( "Iorder", Iorder ) );
        value_list.push_back( UTL_ErrorValueInfo( "Required CoeffArray2 size", minArraySize( Len, Incr2 ) ) );
        UTL_ReportError( UTL_ERR_PARAMETER_OUT_OF_RANGE, 
            functName + " function - "
            "Passed CoeffArray2 size is less than required", 
            UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__ );    

        checkPass = false;
    }

    // Ensure last index value must be less than size of Array3
    if( sizeArray3 < minArraySize( Len, Incr3 ) )
    {
        UTL_ErrorValueList value_list;
        value_list.push_back( UTL_ErrorValueInfo( "Array3 size", UnsignedS( sizeArray3 ) ) );
        value_list.push_back( UTL_ErrorValueInfo( "Incr3", Incr3 ) );
        value_list.push_back( UTL_ErrorValueInfo( "Len", Len ) );
        value_list.push_back( UTL_ErrorValueInfo( "Required Array3 size",  minArraySize( Len, Incr3 ) ) );
        UTL_ReportError( UTL_ERR_PARAMETER_OUT_OF_RANGE, 
            functName + " function - "
            "Passed Array3 size is less than required", 
            UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__ );    

        checkPass = false;
    }

    return checkPass;
}

template <class T, class TRef, class S>
static void runSingleArray( const T& Array1, const UnsignedS& Incr1,
                            const T& Array2, const UnsignedS& Incr2,
                            TRef Array3, const UnsignedS& Incr3, 
                            const UnsignedS& Len, const UnsignedS& Iorder,
                            void (*function)( const S*, unsigned int, 
                                              const S*, unsigned int, 
                                              S*, unsigned int, unsigned int, unsigned int ),
                            const StringS& functName )
{
    // Obtain pointers to the raw data:
    const S *array1_from, *array1_to;
    const S *array2_from, *array2_to;
    S *array3_from, *array3_to;

    UTL_SV_Helpers::GetPointers( Array1 ,  array1_from, array1_to );
    UTL_SV_Helpers::GetPointers( Array2 ,  array2_from, array2_to );
    UTL_SV_Helpers::GetPointers( Array3 ,  array3_from, array3_to );

    if( !checkInputParams( array1_to-array1_from, Incr1, array2_to-array2_from, Incr2,
                           array3_to-array3_from, Incr3, Len, Iorder, functName ) )
        return;


    unsigned int incr1 = Incr1.GetScalarValue();
    unsigned int incr2 = Incr2.GetScalarValue();
    unsigned int incr3 = Incr3.GetScalarValue();
    unsigned int len   = Len.GetScalarValue();
    unsigned int iorder = Iorder.GetScalarValue();

    // Run
    (function)(  array1_from, incr1, array2_from, incr2, array3_from, incr3, len, iorder );
}

template <class T, class TRef>
static void runMultiArray( const T& Array1, const UnsignedM& Incr1,
                           const T& Array2, const UnsignedM& Incr2,
                           TRef Array3, const UnsignedM& Incr3, 
                           const UnsignedM& Len, const UnsignedM& Iorder,
                           void (*function)(UTL_MT_StackS &) )
{
    UTL_MT_Stack stack;
    stack.Push( Array1 );
    stack.Push( Incr1 );
    stack.Push( Array2 );
    stack.Push( Incr2 );
    stack.Push( Array3 );
    stack.Push( Incr3 );
    stack.Push( Len );
    stack.Push( Iorder );

    UTL_MT_Execute( (function), stack );
}

// S version
template <class T, class TRef>
static void runMultiArray( const T& Array1, const UnsignedS& Incr1,
                           const T& Array2, const UnsignedS& Incr2,
                           TRef Array3, const UnsignedS& Incr3, 
                           const UnsignedS& Len, const UnsignedS& Iorder,
                           void (*function)(UTL_MT_StackS &) )
{
    runMultiArray
    (
        Array1, UnsignedM(Incr1),
        Array2, UnsignedM(Incr2),
        Array3, UnsignedM(Incr3),
        UnsignedM(Len),
        UnsignedM(Iorder),
        function
    );
}

static void Run_ss( UTL_MT_StackS& stack, 
                    void (*function)( const double*, unsigned int, 
                                      const double*, unsigned int, 
                                      double*, unsigned int, unsigned int, unsigned int ))
{
    // Pop pointers to the arguments from the stack:
    const double *array1_from, *array1_to;
    const double *array2_from, *array2_to;
    double *array3_from, *array3_to;

    stack.PopConstFloat( array1_from, array1_to ); 
    const UnsignedS incr1 = stack.PopConstUnsignedS();
    stack.PopConstFloat( array2_from, array2_to ); 
    const UnsignedS incr2 = stack.PopConstUnsignedS();
    stack.PopFloat( array3_from, array3_to ); 
    const UnsignedS incr3 = stack.PopConstUnsignedS();
    const UnsignedS len = stack.PopConstUnsignedS();
    const UnsignedS iorder = stack.PopConstUnsignedS();

    (function)( array1_from, incr1, array2_from, incr2, array3_from, incr3, len, iorder );
}

//######################################################################
//###########    Single Site functions #################################
//######################################################################

static void Expe_ss( UTL_MT_StackS& stack )
{
    Run_ss( stack, LTXC::Vp::Expe );
}

static void Log_ss( UTL_MT_StackS& stack )
{
    Run_ss( stack, LTXC::Vp::Log );
}

static void Ln_ss( UTL_MT_StackS& stack )
{
    Run_ss( stack, LTXC::Vp::Ln );
}

static void Sqr_ss( UTL_MT_StackS& stack )
{
    Run_ss( stack, LTXC::Vp::Sqr );
}

static void Sqrt_ss( UTL_MT_StackS& stack )
{
    Run_ss( stack, LTXC::Vp::Sqrt );
}

static void Xpwy_ss( UTL_MT_StackS& stack )
{
    Run_ss( stack, LTXC::Vp::Xpwy );
}

static void Abs_ss( UTL_MT_StackS& stack )
{
    Run_ss( stack, LTXC::Vp::Abs );
}

static void Abs_ssInt( UTL_MT_StackS& stack )
{
    Run_ssInt( stack, LTXC::Vp::Abs );
}

static void Neg_ss( UTL_MT_StackS& stack )
{
    Run_ss( stack, LTXC::Vp::Neg );
}

static void Neg_ssInt( UTL_MT_StackS& stack )
{
    Run_ssInt( stack, LTXC::Vp::Neg );
}

static void Reciprocal_ss( UTL_MT_StackS& stack )
{
    Run_ss( stack, LTXC::Vp::Reciprocal );
}

static void Add_ss( UTL_MT_StackS& stack )
{
    Run_ss( stack, LTXC::Vp::Add );
}

static void Add_ssInt( UTL_MT_StackS& stack )
{
    Run_ssInt( stack, LTXC::Vp::Add );
}

static void Add_ssUns( UTL_MT_StackS& stack )
{
    Run_ssUns( stack, LTXC::Vp::Add );
}

static void Div_ss( UTL_MT_StackS& stack )
{
    Run_ss( stack, LTXC::Vp::Div );
}

static void Div_ssInt( UTL_MT_StackS& stack )
{
    Run_ssInt( stack, LTXC::Vp::Div );
}

static void Div_ssUns( UTL_MT_StackS& stack )
{
    Run_ssUns( stack, LTXC::Vp::Div );
}

static void Mul_ss( UTL_MT_StackS& stack )
{
    Run_ss( stack, LTXC::Vp::Mul );
}

static void Mul_ssInt( UTL_MT_StackS& stack )
{
    Run_ssInt( stack, LTXC::Vp::Mul );
}

static void Mul_ssUns( UTL_MT_StackS& stack )
{
    Run_ssUns( stack, LTXC::Vp::Mul );
}

static void Sub_ss( UTL_MT_StackS& stack )
{
    Run_ss( stack, LTXC::Vp::Sub );
}

static void Sub_ssInt( UTL_MT_StackS& stack )
{
    Run_ssInt( stack, LTXC::Vp::Sub );
}

static void Sub_ssUns( UTL_MT_StackS& stack )
{
    Run_ssUns( stack, LTXC::Vp::Sub );
}

static void SAdd_ss( UTL_MT_StackS& stack )
{
    Run_ss( stack, LTXC::Vp::SAdd );
}

static void SAdd_ssInt( UTL_MT_StackS& stack )
{
    Run_ssInt( stack, LTXC::Vp::SAdd );
}

static void SAdd_ssUns( UTL_MT_StackS& stack )
{
    Run_ssUns( stack, LTXC::Vp::SAdd );
}

static void SDiv_ss( UTL_MT_StackS& stack )
{
    Run_ss( stack, LTXC::Vp::SDiv );
}

static void SDiv_ssInt( UTL_MT_StackS& stack )
{
    Run_ssInt( stack, LTXC::Vp::SDiv );
}

static void SDiv_ssUns( UTL_MT_StackS& stack )
{
    Run_ssUns( stack, LTXC::Vp::SDiv );
}

static void SMul_ss( UTL_MT_StackS& stack )
{
    Run_ss( stack, LTXC::Vp::SMul );
}

static void SMul_ssInt( UTL_MT_StackS& stack )
{
    Run_ssInt( stack, LTXC::Vp::SMul );
}

static void SMul_ssUns( UTL_MT_StackS& stack )
{
    Run_ssUns( stack, LTXC::Vp::SMul );
}

static void Dot_ss( UTL_MT_StackS& stack )
{
    Run_ss( stack, LTXC::Vp::Dot );
}

static void Dot_ssInt( UTL_MT_StackS& stack )
{
    Run_ssInt( stack, LTXC::Vp::Dot );
}

static void Dot_ssUns( UTL_MT_StackS& stack )
{
    Run_ssUns( stack, LTXC::Vp::Dot );
}

static void Sigma_ss( UTL_MT_StackS& stack )
{
    Run_ss( stack, LTXC::Vp::Sigma );
}

static void Sigma_ssInt( UTL_MT_StackS& stack )
{
    Run_ssInt( stack, LTXC::Vp::Sigma );
}

static void Sigma_ssUns( UTL_MT_StackS& stack )
{
    Run_ssUns( stack, LTXC::Vp::Sigma );
}

static void Sum_ss( UTL_MT_StackS& stack )
{
    Run_ss( stack, LTXC::Vp::Sum );
}

static void Sum_ssInt( UTL_MT_StackS& stack )
{
    Run_ssInt( stack, LTXC::Vp::Sum );
}

static void Sum_ssUns( UTL_MT_StackS& stack )
{
    Run_ssUns( stack, LTXC::Vp::Sum );
}

static void Sumsq_ss( UTL_MT_StackS& stack )
{
    Run_ss( stack, LTXC::Vp::Sumsq );
}

static void Sumsq_ssInt( UTL_MT_StackS& stack )
{
    Run_ssInt( stack, LTXC::Vp::Sumsq );
}

static void Sumsq_ssUns( UTL_MT_StackS& stack )
{
    Run_ssUns( stack, LTXC::Vp::Sumsq );
}

static void Npolynomial_ss( UTL_MT_StackS& stack )
{
    Run_ss( stack, LTXC::Vp::Npolynomial );
}

static void ComplexMultiply_ss( UTL_MT_StackS& stack )
{
    Run_ss( stack, LTXC::Vp::ComplexMultiply);
}

static void ComplexDivide_ss( UTL_MT_StackS& stack )
{
    Run_ss( stack, LTXC::Vp::ComplexDivide);
}

static void Mgsq_ss( UTL_MT_StackS& stack )
{
    Run_ss( stack, LTXC::Vp::Mgsq);
}

static void PolarToCartesian_ss( UTL_MT_StackS& stack )
{
    Run_ss( stack, LTXC::Vp::PolarToCartesian);
}

//######################################################################
//###########    UTL_VP::Expe() ######################################
//######################################################################

/**
 * \brief Sets designated elements of Array2 equal to e (~2.718281828) raised to the power of selected elements of Array1.
 *  
 * \param Array1 - array of input values
 * \param Incr1  - give the increment by which the array processing steps through Array1
 * \param Array2 - an array where puts the results 
 * \param Incr2  - give the increment by which the array processing steps through Array2
 * \param Len    - the number of elements to process
 */
 
void UTL_VP::Expe( const FloatS1D& Array1, const UnsignedS& Incr1,
                     FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    runSingleArray( Array1, Incr1, Array2, Incr2, Len, LTXC::Vp::Expe, "UTL_VP::Expe" );
}

void UTL_VP::Expe( const FloatM1D& Array1, const UnsignedS& Incr1,
                     FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Len, "UTL_VP::Expe", minArraySize ) )
        return;
    runMultiArray( Array1, Incr1, Array2, Incr2, Len, Expe_ss );
}

//######################################################################
//###########    UTL_VP::Log() ######################################
//######################################################################

/**
 * \brief Sets designated elements of Array2 equal to common (base 10) logarithm of selected elements of Array1.
 *  
 * \param Array1 - array of input values
 * \param Incr1  - give the increment by which the array processing steps through Array1
 * \param Array2 - an array where puts the results 
 * \param Incr2  - give the increment by which the array processing steps through Array2
 * \param Len    - the number of elements to process
 */
 
void UTL_VP::Log( const FloatS1D& Array1, const UnsignedS& Incr1,
                     FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    runSingleArray( Array1, Incr1, Array2, Incr2, Len, LTXC::Vp::Log, "UTL_VP::Log" );
}

void UTL_VP::Log( const FloatM1D& Array1, const UnsignedS& Incr1,
                     FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Len, "UTL_VP::Log", minArraySize ) )
        return;
    runMultiArray( Array1, Incr1, Array2, Incr2, Len, Log_ss );
}

//######################################################################
//###########    UTL_VP::Ln() ######################################
//######################################################################

/**
 * \brief Sets designated elements of Array2 equal to the natural base (base e) logarithm of selected elements of Array1.
 *  
 * \param Array1 - array of input values
 * \param Incr1  - give the increment by which the array processing steps through Array1
 * \param Array2 - an array where puts the results 
 * \param Incr2  - give the increment by which the array processing steps through Array2
 * \param Len    - the number of elements to process
 */
 
void UTL_VP::Ln( const FloatS1D& Array1, const UnsignedS& Incr1,
                     FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    runSingleArray( Array1, Incr1, Array2, Incr2, Len, LTXC::Vp::Ln, "UTL_VP::Ln" );
}

void UTL_VP::Ln( const FloatM1D& Array1, const UnsignedS& Incr1,
                     FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Len, "UTL_VP::Ln", minArraySize ) )
        return;
    runMultiArray( Array1, Incr1, Array2, Incr2, Len, Ln_ss );
}

//######################################################################
//###########    UTL_VP::Sqr() ######################################
//######################################################################

/**
 * \brief Sets designated elements of Array2 to the squares of selected elements of Array1.
 *  
 * \param Array1 - array of input values
 * \param Incr1  - give the increment by which the array processing steps through Array1
 * \param Array2 - an array where puts the results 
 * \param Incr2  - give the increment by which the array processing steps through Array2
 * \param Len    - the number of elements to process
 */
 
void UTL_VP::Sqr( const FloatS1D& Array1, const UnsignedS& Incr1,
                    FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    runSingleArray( Array1, Incr1, Array2, Incr2, Len, LTXC::Vp::Sqr, "UTL_VP::Sqr" );
}

void UTL_VP::Sqr( const FloatM1D& Array1, const UnsignedS& Incr1,
                    FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Len, "UTL_VP::Sqr", minArraySize ) )
        return;
    runMultiArray( Array1, Incr1, Array2, Incr2, Len, Sqr_ss );
}

//######################################################################
//###########    UTL_VP::Sqrt() ######################################
//######################################################################

/**
 * \brief Sets designated elements of Array2 equal to the square root of selected elements of Array1.
 *  
 * \param Array1 - array of input values
 * \param Incr1  - give the increment by which the array processing steps through Array1
 * \param Array2 - an array where puts the results 
 * \param Incr2  - give the increment by which the array processing steps through Array2
 * \param Len    - the number of elements to process
 */
 
void UTL_VP::Sqrt( const FloatS1D& Array1, const UnsignedS& Incr1,
                     FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    runSingleArray( Array1, Incr1, Array2, Incr2, Len, LTXC::Vp::Sqrt, "UTL_VP::Sqrt" );
}

void UTL_VP::Sqrt( const FloatM1D& Array1, const UnsignedS& Incr1,
                     FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Len, "UTL_VP::Sqrt", minArraySize ) )
        return;
    runMultiArray( Array1, Incr1, Array2, Incr2, Len, Sqrt_ss );
}

//######################################################################
//###########    UTL_VP::Xpwy() ######################################
//######################################################################

/**
 * \brief Sets the designated elements of Array3 to the selected elements of Array1 raised to the power of selected elements of Array2.
 *  
 * \param Array1 - array of input values
 * \param Incr1  - give the increment by which the array processing steps through Array1
 * \param Array2 - array of input values
 * \param Incr2  - give the increment by which the array processing steps through Array2
 * \param Array3 - an array where puts the results 
 * \param Incr3  - give the increment by which the array processing steps through Array3
 * \param Len    - the number of elements to process
 */
 
void UTL_VP::Xpwy( const FloatS1D& Array1, const UnsignedS& Incr1,
                     const FloatS1D& Array2, const UnsignedS& Incr2,
                     FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    runSingleArray( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len, LTXC::Vp::Xpwy, "UTL_VP::Xpwy" );
}

void UTL_VP::Xpwy( const FloatM1D& Array1, const UnsignedS& Incr1,
                     const FloatM1D& Array2, const UnsignedS& Incr2,
                     FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Array3.GetSize(), Incr3, Len, "UTL_VP::Xpwy", minArraySize ) ) 
        return;
    runMultiArray( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len, Xpwy_ss );
}

//######################################################################
//###########    UTL_VP::Abs() ######################################
//######################################################################

/**
 * \brief Sets the designated elements of Array2 to the absolute value of selected elements of Array1.
 *  
 * \param Array1 - array of input values
 * \param Incr1  - give the increment by which the array processing steps through Array1
 * \param Array2 - an array where puts the results 
 * \param Incr2  - give the increment by which the array processing steps through Array2
 * \param Len    - the number of elements to process
 */
 
void UTL_VP::Abs( const FloatS1D& Array1, const UnsignedS& Incr1,
                    FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    runSingleArray<FloatS1D, FloatS1DRef, double>( Array1, Incr1, Array2, Incr2, Len, LTXC::Vp::Abs, "UTL_VP::Abs" );
}

void UTL_VP::Abs( const FloatM1D& Array1, const UnsignedS& Incr1,
                    FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      

    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Len, "UTL_VP::Abs", minArraySize ) )
        return;

    runMultiArray( Array1, Incr1, Array2, Incr2, Len, Abs_ss );
}

void UTL_VP::Abs( const IntS1D& Array1, const UnsignedS& Incr1,
                    IntS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    runSingleArray<IntS1D, IntS1DRef, int>( Array1, Incr1, Array2, Incr2, Len, LTXC::Vp::Abs, "UTL_VP::Abs" );
}

void UTL_VP::Abs( const IntM1D& Array1, const UnsignedS& Incr1,
                    IntM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      

    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Len, "UTL_VP::Abs", minArraySize ) )
        return;

    runMultiArray( Array1, Incr1, Array2, Incr2, Len, Abs_ssInt );
}

//######################################################################
//###########    UTL_VP::Neg() ######################################
//######################################################################

/**
 * \brief Sets designated elements of Array2 to the negatives of selected elements of Array1.
 *  
 * \param Array1 - array of input values
 * \param Incr1  - give the increment by which the array processing steps through Array1
 * \param Array2 - an array where puts the results 
 * \param Incr2  - give the increment by which the array processing steps through Array2
 * \param Len    - the number of elements to process
 */
 
void UTL_VP::Neg( const FloatS1D& Array1, const UnsignedS& Incr1,
                    FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    runSingleArray<FloatS1D, FloatS1DRef, double>( Array1, Incr1, Array2, Incr2, Len, LTXC::Vp::Neg, "UTL_VP::Neg" );
}

void UTL_VP::Neg( const FloatM1D& Array1, const UnsignedS& Incr1,
                    FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Len, "UTL_VP::Neg", minArraySize ) )
        return;

    runMultiArray( Array1, Incr1, Array2, Incr2, Len, Neg_ss );
}

void UTL_VP::Neg( const IntS1D& Array1, const UnsignedS& Incr1,
                    IntS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    runSingleArray<IntS1D, IntS1DRef, int>( Array1, Incr1, Array2, Incr2, Len, LTXC::Vp::Neg, "UTL_VP::Neg" );
}

void UTL_VP::Neg( const IntM1D& Array1, const UnsignedS& Incr1,
                    IntM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Len, "UTL_VP::Neg", minArraySize ) )
        return;

    runMultiArray( Array1, Incr1, Array2, Incr2, Len, Neg_ssInt );
}

//######################################################################
//###########    UTL_VP::Reciprocal() ######################################
//######################################################################

/**
 * \brief Computes 1/Array1 and puts the result into Array2.
 *  
 * \param Array1 - array of input values
 * \param Incr1  - give the increment by which the array processing steps through Array1
 * \param Array2 - an array where puts the results 
 * \param Incr2  - give the increment by which the array processing steps through Array2
 * \param Len    - the number of elements to process
 */
 
void UTL_VP::Reciprocal( const FloatS1D& Array1, const UnsignedS& Incr1,
                           FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    runSingleArray( Array1, Incr1, Array2, Incr2, Len, LTXC::Vp::Reciprocal, "UTL_VP::Reciprocal" );
}

void UTL_VP::Reciprocal( const FloatM1D& Array1, const UnsignedS& Incr1,
                           FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Len, "UTL_VP::Reciprocal", minArraySize ) )
        return;
    runMultiArray( Array1, Incr1, Array2, Incr2, Len, Reciprocal_ss );
}

//######################################################################
//###########    UTL_VP::Add() ######################################
//######################################################################

/**
 * \brief Adds selected elements of Array1 and Array2, puts the sum in designated elements of Array3.
 *  
 * \param Array1 - array of input values
 * \param Incr1  - give the increment by which the array processing steps through Array1
 * \param Array2 - array of input values
 * \param Incr2  - give the increment by which the array processing steps through Array2
 * \param Array3 - an array where puts the results 
 * \param Incr3  - give the increment by which the array processing steps through Array3
 * \param Len    - the number of elements to process
 */
 
void UTL_VP::Add( const FloatS1D& Array1, const UnsignedS& Incr1,
                    const FloatS1D& Array2, const UnsignedS& Incr2,
                    FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    runSingleArray<FloatS1D, FloatS1DRef, double>( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len, LTXC::Vp::Add, "UTL_VP::Add" );
}

void UTL_VP::Add( const FloatM1D& Array1, const UnsignedS& Incr1,
                    const FloatM1D& Array2, const UnsignedS& Incr2,
                    FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Array3.GetSize(), Incr3, Len, "UTL_VP::Add", minArraySize ) ) 
        return;
    runMultiArray( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len, Add_ss );
}

void UTL_VP::Add( const IntS1D& Array1, const UnsignedS& Incr1,
                    const IntS1D& Array2, const UnsignedS& Incr2,
                    IntS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    runSingleArray<IntS1D, IntS1DRef, int>( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len, LTXC::Vp::Add, "UTL_VP::Add" );
}

void UTL_VP::Add( const IntM1D& Array1, const UnsignedS& Incr1,
                    const IntM1D& Array2, const UnsignedS& Incr2,
                    IntM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Array3.GetSize(), Incr3, Len, "UTL_VP::Add", minArraySize ) ) 
        return;
    runMultiArray( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len, Add_ssInt );
}

void UTL_VP::Add( const UnsignedS1D& Array1, const UnsignedS& Incr1,
                    const UnsignedS1D& Array2, const UnsignedS& Incr2,
                    UnsignedS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    runSingleArray<UnsignedS1D, UnsignedS1DRef, unsigned int>( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len, LTXC::Vp::Add, "UTL_VP::Add" );
}

void UTL_VP::Add( const UnsignedM1D& Array1, const UnsignedS& Incr1,
                    const UnsignedM1D& Array2, const UnsignedS& Incr2,
                    UnsignedM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Array3.GetSize(), Incr3, Len, "UTL_VP::Add", minArraySize ) ) 
        return;
    runMultiArray( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len, Add_ssUns );
}

//######################################################################
//###########    UTL_VP::Div() ######################################
//######################################################################

/**
 * \brief Sets the designated elements of Array3 to the quotient of selected elements of Array1 divided by selected element of Array2.
 *  
 * \param Array1 - array of input values
 * \param Incr1  - give the increment by which the array processing steps through Array1
 * \param Array2 - array of input values
 * \param Incr2  - give the increment by which the array processing steps through Array2
 * \param Array3 - an array where puts the results 
 * \param Incr3  - give the increment by which the array processing steps through Array3
 * \param Len    - the number of elements to process
 */
 
void UTL_VP::Div( const FloatS1D& Array1, const UnsignedS& Incr1,
                    const FloatS1D& Array2, const UnsignedS& Incr2,
                    FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    runSingleArray<FloatS1D, FloatS1DRef, double>( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len, LTXC::Vp::Div, "UTL_VP::Div" );
}

void UTL_VP::Div( const FloatM1D& Array1, const UnsignedS& Incr1,
                    const FloatM1D& Array2, const UnsignedS& Incr2,
                    FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Array3.GetSize(), Incr3, Len, "UTL_VP::Div", minArraySize ) ) 
        return;
    runMultiArray( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len, Div_ss );
}

void UTL_VP::Div( const IntS1D& Array1, const UnsignedS& Incr1,
                    const IntS1D& Array2, const UnsignedS& Incr2,
                    IntS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    runSingleArray<IntS1D, IntS1DRef, int>( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len, LTXC::Vp::Div, "UTL_VP::Div" );
}

void UTL_VP::Div( const IntM1D& Array1, const UnsignedS& Incr1,
                    const IntM1D& Array2, const UnsignedS& Incr2,
                    IntM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Array3.GetSize(), Incr3, Len, "UTL_VP::Div", minArraySize ) ) 
        return;
    runMultiArray( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len, Div_ssInt );
}

void UTL_VP::Div( const UnsignedS1D& Array1, const UnsignedS& Incr1,
                    const UnsignedS1D& Array2, const UnsignedS& Incr2,
                    UnsignedS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      

    runSingleArray<UnsignedS1D, UnsignedS1DRef, unsigned int>( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len, LTXC::Vp::Div, "UTL_VP::Div" );
}

void UTL_VP::Div( const UnsignedM1D& Array1, const UnsignedS& Incr1,
                    const UnsignedM1D& Array2, const UnsignedS& Incr2,
                    UnsignedM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Array3.GetSize(), Incr3, Len, "UTL_VP::Div", minArraySize ) ) 
        return;
    runMultiArray( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len, Div_ssUns );
}

//######################################################################
//###########    UTL_VP::Mul() ######################################
//######################################################################

/**
 * \brief Multiplies selected elements of Array1 by selected elements of Array2 and puts the results in designated elements of Array3.
 *  
 * \param Array1 - array of input values
 * \param Incr1  - give the increment by which the array processing steps through Array1
 * \param Array2 - array of input values
 * \param Incr2  - give the increment by which the array processing steps through Array2
 * \param Array3 - an array where puts the results 
 * \param Incr3  - give the increment by which the array processing steps through Array3
 * \param Len    - the number of elements to process
 */
 
void UTL_VP::Mul( const FloatS1D& Array1, const UnsignedS& Incr1,
                    const FloatS1D& Array2, const UnsignedS& Incr2,
                    FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    runSingleArray<FloatS1D, FloatS1DRef, double>( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len, LTXC::Vp::Mul, "UTL_VP::Mul" );
}

void UTL_VP::Mul( const FloatM1D& Array1, const UnsignedS& Incr1,
                    const FloatM1D& Array2, const UnsignedS& Incr2,
                    FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Array3.GetSize(), Incr3, Len, "UTL_VP::Mul", minArraySize ) ) 
        return;
    runMultiArray( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len, Mul_ss );
}

void UTL_VP::Mul( const IntS1D& Array1, const UnsignedS& Incr1,
                    const IntS1D& Array2, const UnsignedS& Incr2,
                    IntS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    runSingleArray<IntS1D, IntS1DRef, int>( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len, LTXC::Vp::Mul, "UTL_VP::Mul" );
}

void UTL_VP::Mul( const IntM1D& Array1, const UnsignedS& Incr1,
                    const IntM1D& Array2, const UnsignedS& Incr2,
                    IntM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Array3.GetSize(), Incr3, Len, "UTL_VP::Mul", minArraySize ) ) 
        return;
    runMultiArray( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len, Mul_ssInt );
}

void UTL_VP::Mul( const UnsignedS1D& Array1, const UnsignedS& Incr1,
                    const UnsignedS1D& Array2, const UnsignedS& Incr2,
                    UnsignedS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    runSingleArray<UnsignedS1D, UnsignedS1DRef, unsigned int>( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len, LTXC::Vp::Mul, "UTL_VP::Mul" );
}

void UTL_VP::Mul( const UnsignedM1D& Array1, const UnsignedS& Incr1,
                    const UnsignedM1D& Array2, const UnsignedS& Incr2,
                    UnsignedM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Array3.GetSize(), Incr3, Len, "UTL_VP::Mul", minArraySize ) ) 
        return;
    runMultiArray( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len, Mul_ssUns );
}

//######################################################################
//###########    UTL_VP::Sub() ######################################
//######################################################################

/**
 * \brief Subtracts selected elements of Array2 from selected elements of Array1 and puts the results in designated elements of Array3.
 *  
 * \param Array1 - array of input values
 * \param Incr1  - give the increment by which the array processing steps through Array1
 * \param Array2 - array of input values
 * \param Incr2  - give the increment by which the array processing steps through Array2
 * \param Array3 - an array where puts the results 
 * \param Incr3  - give the increment by which the array processing steps through Array3
 * \param Len    - the number of elements to process
 */
 
void UTL_VP::Sub( const FloatS1D& Array1, const UnsignedS& Incr1,
                    const FloatS1D& Array2, const UnsignedS& Incr2,
                    FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    runSingleArray<FloatS1D, FloatS1DRef, double>( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len, LTXC::Vp::Sub, "UTL_VP::Sub" );
}

void UTL_VP::Sub( const FloatM1D& Array1, const UnsignedS& Incr1,
                    const FloatM1D& Array2, const UnsignedS& Incr2,
                    FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Array3.GetSize(), Incr3, Len, "UTL_VP::Sub", minArraySize ) ) 
        return;
    runMultiArray( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len, Sub_ss );
}

void UTL_VP::Sub( const IntS1D& Array1, const UnsignedS& Incr1,
                    const IntS1D& Array2, const UnsignedS& Incr2,
                    IntS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    runSingleArray<IntS1D, IntS1DRef, int>( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len, LTXC::Vp::Sub, "UTL_VP::Sub" );
}

void UTL_VP::Sub( const IntM1D& Array1, const UnsignedS& Incr1,
                    const IntM1D& Array2, const UnsignedS& Incr2,
                    IntM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Array3.GetSize(), Incr3, Len, "UTL_VP::Sub", minArraySize ) ) 
        return;
    runMultiArray( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len, Sub_ssInt );
}

void UTL_VP::Sub( const UnsignedS1D& Array1, const UnsignedS& Incr1,
                    const UnsignedS1D& Array2, const UnsignedS& Incr2,
                    UnsignedS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    runSingleArray<UnsignedS1D, UnsignedS1DRef, unsigned int>( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len, LTXC::Vp::Sub, "UTL_VP::Sub" );
}

void UTL_VP::Sub( const UnsignedM1D& Array1, const UnsignedS& Incr1,
                    const UnsignedM1D& Array2, const UnsignedS& Incr2,
                    UnsignedM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Array3.GetSize(), Incr3, Len, "UTL_VP::Sub", minArraySize ) ) 
        return;
    runMultiArray( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len, Sub_ssUns );
}

//######################################################################
//###########    UTL_VP::SAdd() ######################################
//######################################################################

/**
 * \brief Sets designated elements of Array2 to the scalar value plus the selected value of Array1.
 *  
 * \param Scl    - a scalar value
 * \param Array1 - array of input values
 * \param Incr1  - give the increment by which the array processing steps through Array1
 * \param Array2 - an array where puts the results 
 * \param Incr2  - give the increment by which the array processing steps through Array2
 * \param Len    - the number of elements to process
 */
 
void UTL_VP::SAdd( const FloatS& Scl, const FloatS1D& Array1, const UnsignedS& Incr1,
                     FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    runSingleArray<FloatS, FloatS1D, FloatS1DRef, double>( Scl, Array1, Incr1, Array2, Incr2, Len, LTXC::Vp::SAdd, "UTL_VP::SAdd" );
}

void UTL_VP::SAdd( const FloatM& Scl, const FloatM1D& Array1, const UnsignedS& Incr1,
                     FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Len, "UTL_VP::SAdd", minArraySize ) )
        return;
    runMultiArray( Scl, Array1, Incr1, Array2, Incr2, Len, SAdd_ss );
}

void UTL_VP::SAdd( const IntS& Scl, const IntS1D& Array1, const UnsignedS& Incr1,
                     IntS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    runSingleArray<IntS, IntS1D, IntS1DRef, int>( Scl, Array1, Incr1, Array2, Incr2, Len, LTXC::Vp::SAdd, "UTL_VP::SAdd" );
}

void UTL_VP::SAdd( const IntM& Scl, const IntM1D& Array1, const UnsignedS& Incr1,
                     IntM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Len, "UTL_VP::SAdd", minArraySize ) )
        return;
    runMultiArray( Scl, Array1, Incr1, Array2, Incr2, Len, SAdd_ssInt );
}

void UTL_VP::SAdd( const UnsignedS& Scl, const UnsignedS1D& Array1, const UnsignedS& Incr1,
                     UnsignedS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    runSingleArray<UnsignedS, UnsignedS1D, UnsignedS1DRef, unsigned int>( Scl, Array1, Incr1, Array2, Incr2, Len, LTXC::Vp::SAdd, "UTL_VP::SAdd" );
}

void UTL_VP::SAdd( const UnsignedM& Scl, const UnsignedM1D& Array1, const UnsignedS& Incr1,
                     UnsignedM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Len, "UTL_VP::SAdd", minArraySize ) )
        return;
    runMultiArray( Scl, Array1, Incr1, Array2, Incr2, Len, SAdd_ssUns );
}

//######################################################################
//###########    UTL_VP::SDiv() ######################################
//######################################################################

/**
 * \brief Divides the scalar by each specified element in Array1, storing the results in the specified elements of Array2. 
 *  
 * \param Scl    - a scalar value
 * \param Array1 - array of input values
 * \param Incr1  - give the increment by which the array processing steps through Array1
 * \param Array2 - an array where puts the results 
 * \param Incr2  - give the increment by which the array processing steps through Array2
 * \param Len    - the number of elements to process
 */
 
void UTL_VP::SDiv( const FloatS& Scl, const FloatS1D& Array1, const UnsignedS& Incr1,
                     FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    runSingleArray<FloatS, FloatS1D, FloatS1DRef, double>( Scl, Array1, Incr1, Array2, Incr2, Len, LTXC::Vp::SDiv, "UTL_VP::SDiv" );
}

void UTL_VP::SDiv( const FloatM& Scl, const FloatM1D& Array1, const UnsignedS& Incr1,
                     FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Len, "UTL_VP::SDiv", minArraySize ) )
        return;
    runMultiArray( Scl, Array1, Incr1, Array2, Incr2, Len, SDiv_ss );
}

void UTL_VP::SDiv( const IntS& Scl, const IntS1D& Array1, const UnsignedS& Incr1,
                     IntS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    runSingleArray<IntS, IntS1D, IntS1DRef, int>( Scl, Array1, Incr1, Array2, Incr2, Len, LTXC::Vp::SDiv, "UTL_VP::SDiv" );
}

void UTL_VP::SDiv( const IntM& Scl, const IntM1D& Array1, const UnsignedS& Incr1,
                     IntM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Len, "UTL_VP::SDiv", minArraySize ) )
        return;
    runMultiArray( Scl, Array1, Incr1, Array2, Incr2, Len, SDiv_ssInt );
}

void UTL_VP::SDiv( const UnsignedS& Scl, const UnsignedS1D& Array1, const UnsignedS& Incr1,
                     UnsignedS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Len, "UTL_VP::SDiv", minArraySize ) )
        return;
    runSingleArray<UnsignedS, UnsignedS1D, UnsignedS1DRef, unsigned int>( Scl, Array1, Incr1, Array2, Incr2, Len, LTXC::Vp::SDiv, "UTL_VP::SDiv" );
}

void UTL_VP::SDiv( const UnsignedM& Scl, const UnsignedM1D& Array1, const UnsignedS& Incr1,
                     UnsignedM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Len, "UTL_VP::SDiv", minArraySize ) )
        return;
    runMultiArray( Scl, Array1, Incr1, Array2, Incr2, Len, SDiv_ssUns );
}

//######################################################################
//###########    UTL_VP::SMul() ######################################
//######################################################################

/**
 * \brief Sets designated elements of Array2 to the scalar value times the selected elements of Array1.
 *  
 * \param Scl    - a scalar value
 * \param Array1 - array of input values
 * \param Incr1  - give the increment by which the array processing steps through Array1
 * \param Array2 - an array where puts the results 
 * \param Incr2  - give the increment by which the array processing steps through Array2
 * \param Len    - the number of elements to process
 */
 
void UTL_VP::SMul( const FloatS& Scl, const FloatS1D& Array1, const UnsignedS& Incr1,
                     FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    runSingleArray<FloatS, FloatS1D, FloatS1DRef, double>( Scl, Array1, Incr1, Array2, Incr2, Len, LTXC::Vp::SMul, "UTL_VP::SMul" );
}

void UTL_VP::SMul( const FloatM& Scl, const FloatM1D& Array1, const UnsignedS& Incr1,
                     FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Len, "UTL_VP::SMul", minArraySize ) )
        return;
    runMultiArray( Scl, Array1, Incr1, Array2, Incr2, Len, SMul_ss );
}

void UTL_VP::SMul( const IntS& Scl, const IntS1D& Array1, const UnsignedS& Incr1,
                     IntS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    runSingleArray<IntS, IntS1D, IntS1DRef, int>( Scl, Array1, Incr1, Array2, Incr2, Len, LTXC::Vp::SMul, "UTL_VP::SMul" );
}

void UTL_VP::SMul( const IntM& Scl, const IntM1D& Array1, const UnsignedS& Incr1,
                     IntM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Len, "UTL_VP::SMul", minArraySize ) )
        return;
    runMultiArray( Scl, Array1, Incr1, Array2, Incr2, Len, SMul_ssInt );
}

void UTL_VP::SMul( const UnsignedS& Scl, const UnsignedS1D& Array1, const UnsignedS& Incr1,
                     UnsignedS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    runSingleArray<UnsignedS, UnsignedS1D, UnsignedS1DRef, unsigned int>( Scl, Array1, Incr1, Array2, Incr2, Len, LTXC::Vp::SMul, "UTL_VP::SMul" );
}

void UTL_VP::SMul( const UnsignedM& Scl, const UnsignedM1D& Array1, const UnsignedS& Incr1,
                     UnsignedM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Len, "UTL_VP::SMul", minArraySize ) )
        return;
    runMultiArray( Scl, Array1, Incr1, Array2, Incr2, Len, SMul_ssUns );
}

//######################################################################
//###########    UTL_VP::Dot() #######################################
//######################################################################

/**
 * \brief Calculates the element-by-element multiplication of the two arrays and returns the result as a scalar value.
 *  
 * \param Array1 - array of input values
 * \param Incr1  - give the increment by which the array processing steps through Array1
 * \param Array2 - array of input values
 * \param Incr2  - give the increment by which the array processing steps through Array2
 * \param Len    - the number of elements to process
 *
 * \return a scalar value
 */
 
FloatS UTL_VP::Dot( const FloatS1D& Array1, const UnsignedS& Incr1,
                      const FloatS1D& Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    return runSingleArray<FloatS, FloatS1D, double>( Array1, Incr1, Array2, Incr2, Len, LTXC::Vp::Dot, "UTL_VP::Dot" );
}

FloatM UTL_VP::Dot( const FloatM1D& Array1, const UnsignedS& Incr1,
                      const FloatM1D& Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Len, "UTL_VP::Dot", minArraySize ) )
        return FloatM(0);
    return runMultiArray<FloatM1D, FloatM>( Array1, Incr1, Array2, Incr2, Len, Dot_ss );
}

IntS UTL_VP::Dot( const IntS1D& Array1, const UnsignedS& Incr1,
                    const IntS1D& Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    return runSingleArray<IntS, IntS1D, int>( Array1, Incr1, Array2, Incr2, Len, LTXC::Vp::Dot, "UTL_VP::Dot" );
}

IntM UTL_VP::Dot( const IntM1D& Array1, const UnsignedS& Incr1,
                    const IntM1D& Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Len, "UTL_VP::Dot", minArraySize ) )
        return IntM(0);
    return runMultiArray<IntM1D, IntM>( Array1, Incr1, Array2, Incr2, Len, Dot_ssInt );
}

UnsignedS UTL_VP::Dot( const UnsignedS1D& Array1, const UnsignedS& Incr1,
                         const UnsignedS1D& Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    return runSingleArray<UnsignedS, UnsignedS1D, unsigned int>( Array1, Incr1, Array2, Incr2, Len, LTXC::Vp::Dot, "UTL_VP::Dot" );
}

UnsignedM UTL_VP::Dot( const UnsignedM1D& Array1, const UnsignedS& Incr1,
                         const UnsignedM1D& Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Len, "UTL_VP::Dot", minArraySize ) )
        return UnsignedM(0);
    return runMultiArray<UnsignedM1D, UnsignedM>( Array1, Incr1, Array2, Incr2, Len, Dot_ssUns );
}

//######################################################################
//###########    UTL_VP::Sigma() #####################################
//######################################################################

/**
 * \brief Computes the standard deviation of the Array1 and returns it as a scalar value.
 *  
 * \param Array1 - array of input values
 * \param Incr1  - give the increment by which the array processing steps through Array1
 * \param Len    - the number of elements to process
 *
 * \return a scalar value
 */
 
FloatS UTL_VP::Sigma( const FloatS1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    return runSingleArray<FloatS, FloatS1D, double>( Array1, Incr1, Len, LTXC::Vp::Sigma, "UTL_VP::Sigma" );
}

FloatM UTL_VP::Sigma( const FloatM1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Len, "UTL_VP::Sigma" ) )
        return FloatM(0);
    return runMultiArray<FloatM1D, FloatM>( Array1, Incr1, Len, Sigma_ss );
}

IntS UTL_VP::Sigma( const IntS1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    return runSingleArray<IntS, IntS1D, int>( Array1, Incr1, Len, LTXC::Vp::Sigma, "UTL_VP::Sigma" );
}

IntM UTL_VP::Sigma( const IntM1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Len, "UTL_VP::Sigma" ) )
        return IntM(0);
    return runMultiArray<IntM1D, IntM>( Array1, Incr1, Len, Sigma_ssInt );
}

UnsignedS UTL_VP::Sigma( const UnsignedS1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    return runSingleArray<UnsignedS, UnsignedS1D, unsigned int>( Array1, Incr1, Len, LTXC::Vp::Sigma, "UTL_VP::Sigma" );
}

UnsignedM UTL_VP::Sigma( const UnsignedM1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Len, "UTL_VP::Sigma" ) )
        return UnsignedM(0);
    return runMultiArray<UnsignedM1D, UnsignedM>( Array1, Incr1, Len, Sigma_ssUns );
}

//######################################################################
//###########    UTL_VP::Sum() #######################################
//######################################################################

/**
 * \brief Computes the sum of the selected elements of Array1 and returns it as a scalar value.
 *  
 * \param Array1 - array of input values
 * \param Incr1  - give the increment by which the array processing steps through Array1
 * \param Len    - the number of elements to process
 *
 * \return a scalar value
 */
 
FloatS UTL_VP::Sum( const FloatS1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    return runSingleArray<FloatS, FloatS1D, double>( Array1, Incr1, Len, LTXC::Vp::Sum, "UTL_VP::Sum" );
}

FloatM UTL_VP::Sum( const FloatM1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Len, "UTL_VP::Sum" ) )
        return FloatM(0);
    return runMultiArray<FloatM1D, FloatM>( Array1, Incr1, Len, Sum_ss );
}

IntS UTL_VP::Sum( const IntS1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    return runSingleArray<IntS, IntS1D, int>( Array1, Incr1, Len, LTXC::Vp::Sum, "UTL_VP::Sum" );
}

IntM UTL_VP::Sum( const IntM1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Len, "UTL_VP::Sum" ) )
        return IntM(0);
    return runMultiArray<IntM1D, IntM>( Array1, Incr1, Len, Sum_ssInt );
}

UnsignedS UTL_VP::Sum( const UnsignedS1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    return runSingleArray<UnsignedS, UnsignedS1D, unsigned int>( Array1, Incr1, Len, LTXC::Vp::Sum, "UTL_VP::Sum" );
}

UnsignedM UTL_VP::Sum( const UnsignedM1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Len, "UTL_VP::Sum" ) )
        return UnsignedM(0);
    return runMultiArray<UnsignedM1D, UnsignedM>( Array1, Incr1, Len, Sum_ssUns );
}

//######################################################################
//###########    UTL_VP::Sumsq() #####################################
//######################################################################

/**
 * \brief Computes the sum of the squared selected elements of Array1 and returns it as a scalar value.
 *  
 * \param Array1 - array of input values
 * \param Incr1  - give the increment by which the array processing steps through Array1
 * \param Len    - the number of elements to process
 *
 * \return a scalar value
 */
 
FloatS UTL_VP::Sumsq( const FloatS1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    return runSingleArray<FloatS, FloatS1D, double>( Array1, Incr1, Len, LTXC::Vp::Sumsq, "UTL_VP::Sumsq" );
}

FloatM UTL_VP::Sumsq( const FloatM1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Len, "UTL_VP::Sumsq" ) )
        return FloatM(0);
    return runMultiArray<FloatM1D, FloatM>( Array1, Incr1, Len, Sumsq_ss );
}

IntS UTL_VP::Sumsq( const IntS1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    return runSingleArray<IntS, IntS1D, int>( Array1, Incr1, Len, LTXC::Vp::Sumsq, "UTL_VP::Sumsq" );
}

IntM UTL_VP::Sumsq( const IntM1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Len, "UTL_VP::Sumsq" ) )
        return IntM(0);
    return runMultiArray<IntM1D, IntM>( Array1, Incr1, Len, Sumsq_ssInt );
}

UnsignedS UTL_VP::Sumsq( const UnsignedS1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    return runSingleArray<UnsignedS, UnsignedS1D, unsigned int>( Array1, Incr1, Len, LTXC::Vp::Sumsq, "UTL_VP::Sumsq" );
}

UnsignedM UTL_VP::Sumsq( const UnsignedM1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, Len, "UTL_VP::Sumsq" ) )
        return UnsignedM(0);
    return runMultiArray<UnsignedM1D, UnsignedM>( Array1, Incr1, Len, Sumsq_ssUns );
}

//######################################################################
//###########    UTL_VP::Npolynomial() ###############################
//######################################################################

/**
 * \brief Computes an element-by-element polynomial Array1 arguments and CoeffArray2 coefficients. 
 *  
 * \param Array1 - array of input values
 * \param Incr1  - give the increment by which the array processing steps through Array1
 * \param CoeffArray2 - array of input values of coefficients
 * \param Incr2  - give the increment by which the array processing steps through CoeffArray2
 * \param Array3 - an array where puts the results 
 * \param Incr3  - give the increment by which the array processing steps through Array3
 * \param Len    - the number of elements to process
 * \param Iorder - the number of CoeffArray2 elements to process
 */
 
void UTL_VP::Npolynomial( const FloatS1D& Array1, const UnsignedS& Incr1,
                            const FloatS1D& CoeffArray2, const UnsignedS& Incr2,
                            FloatS1DRef Array3, const UnsignedS& Incr3, 
							const UnsignedS& Len, const UnsignedS& Iorder )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    runSingleArray( Array1, Incr1, CoeffArray2, Incr2, Array3, Incr3, Len, Iorder, LTXC::Vp::Npolynomial, "UTL_VP::Npolynomial" );
}

void UTL_VP::Npolynomial( const FloatM1D& Array1, const UnsignedS& Incr1,
							const FloatM1D& CoeffArray2, const UnsignedS& Incr2,
							FloatM1DRef Array3, const UnsignedS& Incr3, 
							const UnsignedS& Len, const UnsignedS& Iorder )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    if( !checkInputParams( Array1.GetSize(), Incr1, CoeffArray2.GetSize(), Incr2,
                           Array3.GetSize(), Incr3, Len, Iorder, "UTL_VP::Npolynomial" )  )
        return;
    runMultiArray( Array1, Incr1, CoeffArray2, Incr2, Array3, Incr3, Len, Iorder, Npolynomial_ss );
}

//######################################################################
//###########    UTL_VP::ComplexMultiply() ######################################
//######################################################################

/**
 * \brief Multiplies the complex vector element pairs of Array1 by the complex element pairs of Array2, and puts results to Array3.
 *  
 * \param Array1 - one dimensional array with Real = Array[index + 0] Imaginary = Array[index + 1] or a two-dimensional array with Real = Array[index, 1] Imaginary = Array[index, 2]
 * \param Incr1  - the number of complex data pairs (real, imaginary) to increment through Array1
 * \param Array2 - one dimensional array with Real = Array[index + 0] Imaginary = Array[index + 1] or a two-dimensional array with Real = Array[index, 1] Imaginary = Array[index, 2]
 * \param Incr2  - the number of complex data pairs (real, imaginary) to increment through Array2
 * \param Array3 - one dimensional array with Real = Array[index + 0] Imaginary = Array[index + 1] or a two-dimensional array with Real = Array[index, 1] Imaginary = Array[index, 2]
 * \param Incr3  - the number of complex data pairs (real, imaginary) to increment through Array3
 * \param Len    - the number of complex data pairs (real, imaginary) to process
 */
 
void UTL_VP::ComplexMultiply( const FloatS1D& Array1, const UnsignedS& Incr1,
                     const FloatS1D& Array2, const UnsignedS& Incr2,
                     FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    runSingleArray( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len, LTXC::Vp::ComplexMultiply, "UTL_VP::ComplexMultiply", true  );
}

void UTL_VP::ComplexMultiply( const FloatM1D& Array1, const UnsignedS& Incr1,
                     const FloatM1D& Array2, const UnsignedS& Incr2,
                     FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Array3.GetSize(), Incr3, Len, "UTL_VP::ComplexMultiply", minArraySizeComplex ) ) 
        return;

    runMultiArray( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len, ComplexMultiply_ss );
}

void UTL_VP::ComplexMultiply( const FloatS2D& Array1, const UnsignedS& Incr1,
                     const FloatS2D& Array2, const UnsignedS& Incr2,
                     FloatS2DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len )  // 2 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    runSingleArray( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len, LTXC::Vp::ComplexMultiply, "UTL_VP::ComplexMultiply", true  );
}

void UTL_VP::ComplexMultiply( const FloatM2D& Array1, const UnsignedS& Incr1,
                     const FloatM2D& Array2, const UnsignedS& Incr2,
                     FloatM2DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len )  // 2 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Array3.GetSize(), Incr3, Len, "UTL_VP::ComplexMultiply", minArraySizeComplex ) ) 
        return;

    runMultiArray( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len, ComplexMultiply_ss );
}

//######################################################################
//###########    UTL_VP::ComplexDivide() ######################################
//######################################################################

/**
 * \brief Divides the complex vector element pairs of Array1 by the complex element pairs of Array2, and puts results to Array3.
 *  
 * \param Array1 - one dimensional array with Real = Array[index + 0] Imaginary = Array[index + 1] or a two-dimensional array with Real = Array[index, 1] Imaginary = Array[index, 2]
 * \param Incr1  - the number of complex data pairs (real, imaginary) to increment through Array1
 * \param Array2 - one dimensional array with Real = Array[index + 0] Imaginary = Array[index + 1] or a two-dimensional array with Real = Array[index, 1] Imaginary = Array[index, 2]
 * \param Incr2  - the number of complex data pairs (real, imaginary) to increment through Array2
 * \param Array3 - one dimensional array with Real = Array[index + 0] Imaginary = Array[index + 1] or a two-dimensional array with Real = Array[index, 1] Imaginary = Array[index, 2]
 * \param Incr3  - the number of complex data pairs (real, imaginary) to increment through Array3
 * \param Len    - the number of complex data pairs (real, imaginary) to process
 */
 
void UTL_VP::ComplexDivide( const FloatS1D& Array1, const UnsignedS& Incr1,
                     const FloatS1D& Array2, const UnsignedS& Incr2,
                     FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    runSingleArray( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len, LTXC::Vp::ComplexDivide, "UTL_VP::ComplexDivide", true );
}

void UTL_VP::ComplexDivide( const FloatM1D& Array1, const UnsignedS& Incr1,
                     const FloatM1D& Array2, const UnsignedS& Incr2,
                     FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      

    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Array3.GetSize(), Incr3, Len, "UTL_VP::ComplexDivide", minArraySizeComplex ) ) 
        return;

    runMultiArray( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len, ComplexDivide_ss );
}

void UTL_VP::ComplexDivide( const FloatS2D& Array1, const UnsignedS& Incr1,
                     const FloatS2D& Array2, const UnsignedS& Incr2,
                     FloatS2DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len )  // 2 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    runSingleArray( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len, LTXC::Vp::ComplexDivide, "UTL_VP::ComplexDivide", true );
}

void UTL_VP::ComplexDivide( const FloatM2D& Array1, const UnsignedS& Incr1,
                     const FloatM2D& Array2, const UnsignedS& Incr2,
                     FloatM2DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len )  // 2 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      

    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Array3.GetSize(), Incr3, Len, "UTL_VP::ComplexDivide", minArraySizeComplex ) ) 
        return;

    runMultiArray( Array1, Incr1, Array2, Incr2, Array3, Incr3, Len, ComplexDivide_ss );
}

//######################################################################
//###########    UTL_VP::Mgsq() ######################################
//######################################################################

/**
 * \brief Sets designated elements of Array2 to the square of the magnitude of selected elements of Array1.
 *  
 * \param Array1 - one dimensional array with Real = Array[index + 0] Imaginary = Array[index + 1] or a two-dimensional array with Real = Array[index, 1] Imaginary = Array[index, 2]
 * \param Incr1  - the number of complex data pairs (real, imaginary) to increment through Array1
 * \param Array2 - one dimensional array with Real = Array[index + 0] Imaginary = Array[index + 1] or a two-dimensional array with Real = Array[index, 1] Imaginary = Array[index, 2]
 * \param Incr2  - the number of complex data pairs (real, imaginary) to increment through Array2
 * \param Len    - the number of complex data pairs (real, imaginary) to process
 */
 
void UTL_VP::Mgsq( const FloatS1D& Array1, const UnsignedS& Incr1,
                     FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    runSingleArray( Array1, Incr1, Array2, Incr2, Len, LTXC::Vp::Mgsq, "UTL_VP::Mgsq", true );
}

void UTL_VP::Mgsq( const FloatM1D& Array1, const UnsignedS& Incr1,
                     FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      

    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Len, "UTL_VP::Mgsq", minArraySizeComplex ) )
        return;

    runMultiArray( Array1, Incr1, Array2, Incr2, Len, Mgsq_ss );
}

void UTL_VP::Mgsq( const FloatS2D& Array1, const UnsignedS& Incr1,
                     FloatS2DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 2 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    runSingleArray( Array1, Incr1, Array2, Incr2, Len, LTXC::Vp::Mgsq, "UTL_VP::Mgsq", true );
}

void UTL_VP::Mgsq( const FloatM2D& Array1, const UnsignedS& Incr1,
                     FloatM2DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 2 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      

    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Len, "UTL_VP::Mgsq", minArraySizeComplex ) )
        return;

    runMultiArray( Array1, Incr1, Array2, Incr2, Len, Mgsq_ss );
}

//######################################################################
//###########    UTL_VP::PolarToCartesian() ###############################
//######################################################################

/**
 * \brief Converts polar coordinates complex vector element pairs of Array1 into Cartesian coordinate pairs in Array2.
 *  
 * \param Array1 - one dimensional array with Real = Array[index + 0] Imaginary = Array[index + 1] or a two-dimensional array with Real = Array[index, 1] Imaginary = Array[index, 2]
 * \param Incr1  - the number of complex data pairs (real, imaginary) to increment through Array1
 * \param Array2 - one dimensional array with Real = Array[index + 0] Imaginary = Array[index + 1] or a two-dimensional array with Real = Array[index, 1] Imaginary = Array[index, 2]
 * \param Incr2  - the number of complex data pairs (real, imaginary) to increment through Array2
 * \param Len    - the number of complex data pairs (real, imaginary) to process
 */
 
void UTL_VP::PolarToCartesian( const FloatS1D& Array1, const UnsignedS& Incr1,
                            FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    runSingleArray( Array1, Incr1, Array2, Incr2, Len, LTXC::Vp::PolarToCartesian, "UTL_VP::PolarToCartesian", true );
}

void UTL_VP::PolarToCartesian( const FloatM1D& Array1, const UnsignedS& Incr1,
                            FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      

    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Len, "UTL_VP::PolarToCartesian", minArraySizeComplex ) )
        return;
    runMultiArray( Array1, Incr1, Array2, Incr2, Len, PolarToCartesian_ss );
}

void UTL_VP::PolarToCartesian( const FloatS2D& Array1, const UnsignedS& Incr1,
                            FloatS2DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 2 Dimension array
{
    UTL_TRACE_BIFS_SSITE();      
    
    runSingleArray( Array1, Incr1, Array2, Incr2, Len, LTXC::Vp::PolarToCartesian, "UTL_VP::PolarToCartesian", true );
}

void UTL_VP::PolarToCartesian( const FloatM2D& Array1, const UnsignedS& Incr1,
                            FloatM2DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len )  // 2 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      

    if( !checkInputParams( Array1.GetSize(), Incr1, Array2.GetSize(), Incr2,
                           Len, "UTL_VP::PolarToCartesian", minArraySizeComplex ) )
        return;

    runMultiArray( Array1, Incr1, Array2, Incr2, Len, PolarToCartesian_ss );
}

