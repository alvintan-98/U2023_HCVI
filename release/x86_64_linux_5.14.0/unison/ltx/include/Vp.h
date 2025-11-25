// Container class for the math bifs.

#pragma once

#include "UnisonVars.h"

namespace UTL
{

    class UTL_VP
    {
    public:




        static  void Clip(const IntS& Limit,const IntS1D& Array1,const UnsignedS& Incr1,
                      IntS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

        static  void Clip(const FloatS& Limit,const FloatS1D& Array1,const UnsignedS& Incr1,
                      FloatS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

        static  void Clip(const IntM& Limit,const IntM1D& Array1,const UnsignedS& Incr1,
                      IntM1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

        static  void Clip(const FloatM& Limit,const FloatM1D& Array1,const UnsignedS& Incr1,
                  FloatM1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);



        static  void Trapezoidal(const FloatS& IntegrationStep,const FloatS1D& Array1,const UnsignedS& Incr1,
                         FloatS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

        static  void Trapezoidal(const FloatM& IntegrationStep,const FloatM1D& Array1,const UnsignedS& Incr1,
                     FloatM1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

        static  void Simpsons(const FloatS& IntegrationStep,const FloatS1D& Array1,const UnsignedS& Incr1,
                        FloatS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

        static  void Simpsons(const FloatM& IntegrationStep,const FloatM1D& Array1,const UnsignedS& Incr1,
                        FloatM1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);
        


        static  void Reverse(IntS1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len);

        static  void Reverse(IntM1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len);

        static  void Reverse(UnsignedS1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len);

        static  void Reverse(UnsignedM1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len);

        static  void Reverse(FloatS1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len);

        static  void Reverse(FloatM1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len);
        
    	



        static void            Expe( const FloatS1D& Array1, const UnsignedS& Incr1,
                                     FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        static void            Expe( const FloatM1D& Array1, const UnsignedS& Incr1,
                                     FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );


        static void            Log( const FloatS1D& Array1, const UnsignedS& Incr1,
                                     FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        static void            Log( const FloatM1D& Array1, const UnsignedS& Incr1,
                                     FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );


        static void            Ln( const FloatS1D& Array1, const UnsignedS& Incr1,
                                     FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        static void            Ln( const FloatM1D& Array1, const UnsignedS& Incr1,
                                     FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );


        static void            Sqr( const FloatS1D& Array1, const UnsignedS& Incr1,
                                    FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        static void            Sqr( const FloatM1D& Array1, const UnsignedS& Incr1,
                                    FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        static void            Sqrt( const FloatS1D& Array1, const UnsignedS& Incr1,
                                     FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        static void            Sqrt( const FloatM1D& Array1, const UnsignedS& Incr1,
                                     FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );


        static void            Xpwy( const FloatS1D& Array1, const UnsignedS& Incr1,
                                     const FloatS1D& Array2, const UnsignedS& Incr2,
                                     FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        static void            Xpwy( const FloatM1D& Array1, const UnsignedS& Incr1,
                                     const FloatM1D& Array2, const UnsignedS& Incr2,
                                     FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );



        static void            Abs( const FloatS1D& Array1, const UnsignedS& Incr1,
                                    FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        static void            Abs( const FloatM1D& Array1, const UnsignedS& Incr1,
                                    FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        static void            Abs( const IntS1D& Array1, const UnsignedS& Incr1,
                                    IntS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        static void            Abs( const IntM1D& Array1, const UnsignedS& Incr1,
                                    IntM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );



        static void            Neg( const FloatS1D& Array1, const UnsignedS& Incr1,
                                    FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        static void            Neg( const FloatM1D& Array1, const UnsignedS& Incr1,
                                    FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        static void            Neg( const IntS1D& Array1, const UnsignedS& Incr1,
                                    IntS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        static void            Neg( const IntM1D& Array1, const UnsignedS& Incr1,
                                    IntM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );


        static void            Reciprocal( const FloatS1D& Array1, const UnsignedS& Incr1,
                                           FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        static void            Reciprocal( const FloatM1D& Array1, const UnsignedS& Incr1,
                                           FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );


        static void            Add( const FloatS1D& Array1, const UnsignedS& Incr1,
                                    const FloatS1D& Array2, const UnsignedS& Incr2,
                                    FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        static void            Add( const FloatM1D& Array1, const UnsignedS& Incr1,
                                    const FloatM1D& Array2, const UnsignedS& Incr2,
                                    FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        static void            Add( const IntS1D& Array1, const UnsignedS& Incr1,
                                    const IntS1D& Array2, const UnsignedS& Incr2,
                                    IntS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        static void            Add( const IntM1D& Array1, const UnsignedS& Incr1,
                                    const IntM1D& Array2, const UnsignedS& Incr2,
                                    IntM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        static void            Add( const UnsignedS1D& Array1, const UnsignedS& Incr1,
                                    const UnsignedS1D& Array2, const UnsignedS& Incr2,
                                    UnsignedS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        static void            Add( const UnsignedM1D& Array1, const UnsignedS& Incr1,
                                    const UnsignedM1D& Array2, const UnsignedS& Incr2,
                                    UnsignedM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );


        static void            Div( const FloatS1D& Array1, const UnsignedS& Incr1,
                                    const FloatS1D& Array2, const UnsignedS& Incr2,
                                    FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        static void            Div( const FloatM1D& Array1, const UnsignedS& Incr1,
                                    const FloatM1D& Array2, const UnsignedS& Incr2,
                                    FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        static void            Div( const IntS1D& Array1, const UnsignedS& Incr1,
                                    const IntS1D& Array2, const UnsignedS& Incr2,
                                    IntS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        static void            Div( const IntM1D& Array1, const UnsignedS& Incr1,
                                    const IntM1D& Array2, const UnsignedS& Incr2,
                                    IntM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        static void            Div( const UnsignedS1D& Array1, const UnsignedS& Incr1,
                                    const UnsignedS1D& Array2, const UnsignedS& Incr2,
                                    UnsignedS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        static void            Div( const UnsignedM1D& Array1, const UnsignedS& Incr1,
                                    const UnsignedM1D& Array2, const UnsignedS& Incr2,
                                    UnsignedM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );


        static void            Mul( const FloatS1D& Array1, const UnsignedS& Incr1,
                                    const FloatS1D& Array2, const UnsignedS& Incr2,
                                    FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        static void            Mul( const FloatM1D& Array1, const UnsignedS& Incr1,
                                    const FloatM1D& Array2, const UnsignedS& Incr2,
                                    FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        static void            Mul( const IntS1D& Array1, const UnsignedS& Incr1,
                                    const IntS1D& Array2, const UnsignedS& Incr2,
                                    IntS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        static void            Mul( const IntM1D& Array1, const UnsignedS& Incr1,
                                    const IntM1D& Array2, const UnsignedS& Incr2,
                                    IntM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        static void            Mul( const UnsignedS1D& Array1, const UnsignedS& Incr1,
                                    const UnsignedS1D& Array2, const UnsignedS& Incr2,
                                    UnsignedS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        static void            Mul( const UnsignedM1D& Array1, const UnsignedS& Incr1,
                                    const UnsignedM1D& Array2, const UnsignedS& Incr2,
                                    UnsignedM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );


        static void            Sub( const FloatS1D& Array1, const UnsignedS& Incr1,
                                    const FloatS1D& Array2, const UnsignedS& Incr2,
                                    FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        static void            Sub( const FloatM1D& Array1, const UnsignedS& Incr1,
                                    const FloatM1D& Array2, const UnsignedS& Incr2,
                                    FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        static void            Sub( const IntS1D& Array1, const UnsignedS& Incr1,
                                    const IntS1D& Array2, const UnsignedS& Incr2,
                                    IntS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        static void            Sub( const IntM1D& Array1, const UnsignedS& Incr1,
                                    const IntM1D& Array2, const UnsignedS& Incr2,
                                    IntM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        static void            Sub( const UnsignedS1D& Array1, const UnsignedS& Incr1,
                                    const UnsignedS1D& Array2, const UnsignedS& Incr2,
                                    UnsignedS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        static void            Sub( const UnsignedM1D& Array1, const UnsignedS& Incr1,
                                    const UnsignedM1D& Array2, const UnsignedS& Incr2,
                                    UnsignedM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );



        static void            SAdd( const FloatS& Scl, const FloatS1D& Array1, const UnsignedS& Incr1,
                                     FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        static void            SAdd( const FloatM& Scl, const FloatM1D& Array1, const UnsignedS& Incr1,
                                     FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        static void            SAdd( const IntS& Scl, const IntS1D& Array1, const UnsignedS& Incr1,
                                     IntS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        static void            SAdd( const IntM& Scl, const IntM1D& Array1, const UnsignedS& Incr1,
                                     IntM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        static void            SAdd( const UnsignedS& Scl, const UnsignedS1D& Array1, const UnsignedS& Incr1,
                                     UnsignedS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        static void            SAdd( const UnsignedM& Scl, const UnsignedM1D& Array1, const UnsignedS& Incr1,
                                     UnsignedM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );


        static void            SDiv( const FloatS& Scl, const FloatS1D& Array1, const UnsignedS& Incr1,
                                     FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        static void            SDiv( const FloatM& Scl, const FloatM1D& Array1, const UnsignedS& Incr1,
                                     FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        static void            SDiv( const IntS& Scl, const IntS1D& Array1, const UnsignedS& Incr1,
                                     IntS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        static void            SDiv( const IntM& Scl, const IntM1D& Array1, const UnsignedS& Incr1,
                                     IntM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        static void            SDiv( const UnsignedS& Scl, const UnsignedS1D& Array1, const UnsignedS& Incr1,
                                     UnsignedS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        static void            SDiv( const UnsignedM& Scl, const UnsignedM1D& Array1, const UnsignedS& Incr1,
                                     UnsignedM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );


        static void            SMul( const FloatS& Scl, const FloatS1D& Array1, const UnsignedS& Incr1,
                                     FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        static void            SMul( const FloatM& Scl, const FloatM1D& Array1, const UnsignedS& Incr1,
                                     FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        static void            SMul( const IntS& Scl, const IntS1D& Array1, const UnsignedS& Incr1,
                                     IntS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        static void            SMul( const IntM& Scl, const IntM1D& Array1, const UnsignedS& Incr1,
                                     IntM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        static void            SMul( const UnsignedS& Scl, const UnsignedS1D& Array1, const UnsignedS& Incr1,
                                     UnsignedS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        static void            SMul( const UnsignedM& Scl, const UnsignedM1D& Array1, const UnsignedS& Incr1,
                                     UnsignedM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );


        static FloatS          Dot( const FloatS1D& Array1, const UnsignedS& Incr1,
                                    const FloatS1D& Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        static FloatM          Dot( const FloatM1D& Array1, const UnsignedS& Incr1,
                                    const FloatM1D& Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        static IntS            Dot( const IntS1D& Array1, const UnsignedS& Incr1,
                                    const IntS1D& Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        static IntM            Dot( const IntM1D& Array1, const UnsignedS& Incr1,
                                    const IntM1D& Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        static UnsignedS       Dot( const UnsignedS1D& Array1, const UnsignedS& Incr1,
                                    const UnsignedS1D& Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        static UnsignedM       Dot( const UnsignedM1D& Array1, const UnsignedS& Incr1,
                                    const UnsignedM1D& Array2, const UnsignedS& Incr2, const UnsignedS& Len );


        static FloatS          Sigma( const FloatS1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len );

        static FloatM          Sigma( const FloatM1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len );

        static IntS            Sigma( const IntS1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len );

        static IntM            Sigma( const IntM1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len );

        static UnsignedS       Sigma( const UnsignedS1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len );

        static UnsignedM       Sigma( const UnsignedM1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len );


        static FloatS          Sum( const FloatS1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len );

        static FloatM          Sum( const FloatM1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len );

        static IntS            Sum( const IntS1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len );

        static IntM            Sum( const IntM1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len );

        static UnsignedS       Sum( const UnsignedS1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len );

        static UnsignedM       Sum( const UnsignedM1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len );


        static FloatS          Sumsq( const FloatS1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len );

        static FloatM          Sumsq( const FloatM1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len );

        static IntS            Sumsq( const IntS1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len );

        static IntM            Sumsq( const IntM1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len );

        static UnsignedS       Sumsq( const UnsignedS1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len );

        static UnsignedM       Sumsq( const UnsignedM1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len );


        static void            Npolynomial( const FloatS1D& Array1, const UnsignedS& Incr1,
                                            const FloatS1D& CoeffArray2, const UnsignedS& Incr2,
                                            FloatS1DRef Array3, const UnsignedS& Incr3, 
                                            const UnsignedS& Len, const UnsignedS& Iorder );

        static void            Npolynomial( const FloatM1D& Array1, const UnsignedS& Incr1,
                                            const FloatM1D& CoeffArray2, const UnsignedS& Incr2,
                                            FloatM1DRef Array3, const UnsignedS& Incr3, 
                                            const UnsignedS& Len, const UnsignedS& Iorder );

        


        static void            ComplexMultiply( const FloatS1D& Array1, const UnsignedS& Incr1,
                                     const FloatS1D& Array2, const UnsignedS& Incr2,
                                     FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        static void            ComplexMultiply( const FloatM1D& Array1, const UnsignedS& Incr1,
                                     const FloatM1D& Array2, const UnsignedS& Incr2,
                                     FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        static void            ComplexMultiply( const FloatS2D& Array1, const UnsignedS& Incr1,
                                     const FloatS2D& Array2, const UnsignedS& Incr2,
                                     FloatS2DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        static void            ComplexMultiply( const FloatM2D& Array1, const UnsignedS& Incr1,
                                     const FloatM2D& Array2, const UnsignedS& Incr2,
                                     FloatM2DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );


        static void            ComplexDivide( const FloatS1D& Array1, const UnsignedS& Incr1,
                                     const FloatS1D& Array2, const UnsignedS& Incr2,
                                     FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        static void            ComplexDivide( const FloatM1D& Array1, const UnsignedS& Incr1,
                                     const FloatM1D& Array2, const UnsignedS& Incr2,
                                     FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        static void            ComplexDivide( const FloatS2D& Array1, const UnsignedS& Incr1,
                                     const FloatS2D& Array2, const UnsignedS& Incr2,
                                     FloatS2DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );

        static void            ComplexDivide( const FloatM2D& Array1, const UnsignedS& Incr1,
                                     const FloatM2D& Array2, const UnsignedS& Incr2,
                                     FloatM2DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len );


        static void            Mgsq( const FloatS1D& Array1, const UnsignedS& Incr1,
                                     FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        static void            Mgsq( const FloatM1D& Array1, const UnsignedS& Incr1,
                                     FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        static void            Mgsq( const FloatS2D& Array1, const UnsignedS& Incr1,
                                     FloatS2DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        static void            Mgsq( const FloatM2D& Array1, const UnsignedS& Incr1,
                                     FloatM2DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );




        static void            PolarToCartesian( const FloatS1D& Array1, const UnsignedS& Incr1,
                                            FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        static void            PolarToCartesian( const FloatM1D& Array1, const UnsignedS& Incr1,
                                            FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        static void            PolarToCartesian( const FloatS2D& Array1, const UnsignedS& Incr1,
                                            FloatS2DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );

        static void            PolarToCartesian( const FloatM2D& Array1, const UnsignedS& Incr1,
                                            FloatM2DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len );


		static void				ASin(const FloatS1D& Array1, const UnsignedS Incr1, 
										FloatS1DRef Array2, const UnsignedS Incr2, const UnsignedS Len);

		static void				ASin(const FloatM1D& Array1, const UnsignedS Incr1, 
										FloatM1DRef Array2, const UnsignedS Incr2, const UnsignedS Len);




		static void				ACos(const FloatS1D& Array1, const UnsignedS Incr1,
										FloatS1DRef Array2, const UnsignedS Incr2, const UnsignedS Len);

		static void 			ACos(const FloatM1D& Array1, const UnsignedS Incr1,
										FloatM1DRef Array2, const UnsignedS Incr2, const UnsignedS Len);




		static void				ATan(const FloatS1D& Array1, const UnsignedS Incr1, 
										FloatS1DRef Array2, const UnsignedS Incr2, const UnsignedS Len);

		static void				ATan(const FloatM1D& Array1, const UnsignedS Incr1, 
										FloatM1DRef Array2, const UnsignedS Incr2, const UnsignedS Len);

		static void				ATan2(const FloatS1D& Array1, const UnsignedS Incr1, 
									  const FloatS1D& Array2, const UnsignedS Incr2,
									  FloatS1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);

		static void				ATan2(const FloatM1D& Array1, const UnsignedS Incr1,
									  const FloatM1D& Array2, const UnsignedS Incr2,
									  FloatM1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);

		static void				Cos(const FloatS1D& Array1, const UnsignedS Incr1, 
										FloatS1DRef Array2, const UnsignedS Incr2, const UnsignedS Len);

		static void				Cos(const FloatM1D& Array1, const UnsignedS Incr1, 
										FloatM1DRef Array2, const UnsignedS Incr2, const UnsignedS Len);

		static void				Sin(const FloatS1D& Array1, const UnsignedS Incr1, 
										FloatS1DRef Array2, const UnsignedS Incr2, const UnsignedS Len);

		static void				Sin(const FloatM1D& Array1, const UnsignedS Incr1, 
										FloatM1DRef Array2, const UnsignedS Incr2, const UnsignedS Len);

		static void				Tan(const FloatS1D& Array1, const UnsignedS Incr1, 
										FloatS1DRef Array2, const UnsignedS Incr2, const UnsignedS Len);

		static void				Tan(const FloatM1D& Array1, const UnsignedS Incr1, 
										FloatM1DRef Array2, const UnsignedS Incr2, const UnsignedS Len);


		static void				PhaseUnwrapRad(FloatS scalar, const FloatS1D& Array1, const UnsignedS Incr1, 
										FloatS1DRef Array2, const UnsignedS Incr2, const UnsignedS Len);

		static void				PhaseUnwrapRad(FloatS scalar, const FloatM1D& Array1, const UnsignedS Incr1, 
										FloatM1DRef Array2, const UnsignedS Incr2, const UnsignedS Len);

		static void				PhaseUnwrap(FloatS scalar, const FloatS1D& Array1, const UnsignedS Incr1, 
										FloatS1DRef Array2, const UnsignedS Incr2, const UnsignedS Len);

		static void				PhaseUnwrap(FloatS scalar, const FloatM1D& Array1, const UnsignedS Incr1, 
										FloatM1DRef Array2, const UnsignedS Incr2, const UnsignedS Len);




		static UnsignedS		Max(const UnsignedS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static IntS				Max(const IntS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static FloatS			Max(const FloatS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static UnsignedM		Max(const UnsignedM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static IntM				Max(const IntM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static FloatM			Max(const FloatM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);


		static UnsignedS		Min(const UnsignedS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static IntS				Min(const IntS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static FloatS			Min(const FloatS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static UnsignedM		Min(const UnsignedM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static IntM				Min(const IntM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static FloatM			Min(const FloatM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);


		static void Max(const IntS1D& Array1, const UnsignedS& Incr1,
					const IntS1D& Array2, const UnsignedS& Incr2, 
					      IntS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);

		static void Max(const UnsignedS1D& Array1, const UnsignedS& Incr1,
					const UnsignedS1D& Array2, const UnsignedS& Incr2, 
					      UnsignedS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);

		static void Max(const FloatS1D& Array1, const UnsignedS& Incr1,
					const FloatS1D& Array2, const UnsignedS& Incr2, 
					      FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);

		static void Max(const IntM1D& Array1, const UnsignedS& Incr1,
					const IntM1D& Array2, const UnsignedS& Incr2,
					      IntM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);

		static void Max(const UnsignedM1D& Array1, const UnsignedS& Incr1,
					const UnsignedM1D& Array2, const UnsignedS& Incr2,
					      UnsignedM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);

		static void Max(const FloatM1D& Array1, const UnsignedS& Incr1,
					const FloatM1D& Array2, const UnsignedS& Incr2,
					      FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);


		static void Min(const IntS1D& Array1, const UnsignedS& Incr1,
					const IntS1D& Array2, const UnsignedS& Incr2, 
					      IntS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);

		static void Min(const UnsignedS1D& Array1, const UnsignedS& Incr1,
					const UnsignedS1D& Array2, const UnsignedS& Incr2, 
					      UnsignedS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);

		static void Min(const FloatS1D& Array1, const UnsignedS& Incr1,
					const FloatS1D& Array2, const UnsignedS& Incr2, 
					      FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);

		static void Min(const IntM1D& Array1, const UnsignedS& Incr1,
					const IntM1D& Array2, const UnsignedS& Incr2,
					      IntM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);

		static void Min(const UnsignedM1D& Array1, const UnsignedS& Incr1,
					const UnsignedM1D& Array2, const UnsignedS& Incr2,
					      UnsignedM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);

		static void Min(const FloatM1D& Array1, const UnsignedS& Incr1,
					const FloatM1D& Array2, const UnsignedS& Incr2,
					      FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);
		

		static UnsignedS		AbsMax(const UnsignedS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static IntS				AbsMax(const IntS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static FloatS			AbsMax(const FloatS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static UnsignedM		AbsMax(const UnsignedM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static IntM				AbsMax(const IntM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static FloatM			AbsMax(const FloatM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);


		static UnsignedS		AbsMin(const UnsignedS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static IntS				AbsMin(const IntS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static FloatS			AbsMin(const FloatS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static UnsignedM		AbsMin(const UnsignedM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static IntM				AbsMin(const IntM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static FloatM			AbsMin(const FloatM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);


		static UnsignedS		IndexMax(const UnsignedS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static UnsignedS		IndexMax(const IntS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static UnsignedS		IndexMax(const FloatS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static UnsignedM		IndexMax(const UnsignedM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static UnsignedM		IndexMax(const IntM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static UnsignedM		IndexMax(const FloatM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);


		static UnsignedS		IndexMin(const UnsignedS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static UnsignedS		IndexMin(const IntS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static UnsignedS		IndexMin(const FloatS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static UnsignedM		IndexMin(const UnsignedM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static UnsignedM		IndexMin(const IntM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static UnsignedM		IndexMin(const FloatM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);


		static UnsignedS		IndexAbsMax(const UnsignedS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static UnsignedS		IndexAbsMax(const IntS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static UnsignedS		IndexAbsMax(const FloatS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static UnsignedM		IndexAbsMax(const UnsignedM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static UnsignedM		IndexAbsMax(const IntM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static UnsignedM		IndexAbsMax(const FloatM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);


		static UnsignedS		IndexAbsMin(const UnsignedS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static UnsignedS		IndexAbsMin(const IntS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static UnsignedS		IndexAbsMin(const FloatS1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static UnsignedM		IndexAbsMin(const UnsignedM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static UnsignedM		IndexAbsMin(const IntM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

		static UnsignedM		IndexAbsMin(const FloatM1D& Array1, const UnsignedS Incr1, const UnsignedS Len);

        


		static void				CompareEqual(const UnsignedS1D& Array1, const UnsignedS Incr1,
										   const UnsignedS1D& Array2, const UnsignedS Incr2,
										   UnsignedS1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);

		static void				CompareEqual(const IntS1D& Array1, const UnsignedS Incr1,
										   const IntS1D& Array2, const UnsignedS Incr2,
										   IntS1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);

		static void				CompareEqual(const FloatS1D& Array1, const UnsignedS Incr1,
										   const FloatS1D& Array2, const UnsignedS Incr2,
										   FloatS1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);

		static void				CompareEqual(const UnsignedM1D& Array1, const UnsignedS Incr1,
										   const UnsignedM1D& Array2, const UnsignedS Incr2,
										   UnsignedM1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);

		static void				CompareEqual(const IntM1D& Array1, const UnsignedS Incr1,
										   const IntM1D& Array2, const UnsignedS Incr2,
										   IntM1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);

		static void				CompareEqual(const FloatM1D& Array1, const UnsignedS Incr1,
										   const FloatM1D& Array2, const UnsignedS Incr2,
										   FloatM1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);


		static void				CompareGreaterOrEqual(const UnsignedS1D& Array1, const UnsignedS Incr1,
										   const UnsignedS1D& Array2, const UnsignedS Incr2,
										   UnsignedS1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);

		static void				CompareGreaterOrEqual(const IntS1D& Array1, const UnsignedS Incr1,
										   const IntS1D& Array2, const UnsignedS Incr2,
										   IntS1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);

		static void				CompareGreaterOrEqual(const FloatS1D& Array1, const UnsignedS Incr1,
										   const FloatS1D& Array2, const UnsignedS Incr2,
										   FloatS1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);

		static void				CompareGreaterOrEqual(const UnsignedM1D& Array1, const UnsignedS Incr1,
										   const UnsignedM1D& Array2, const UnsignedS Incr2,
										   UnsignedM1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);

		static void				CompareGreaterOrEqual(const IntM1D& Array1, const UnsignedS Incr1,
										   const IntM1D& Array2, const UnsignedS Incr2,
										   IntM1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);

		static void				CompareGreaterOrEqual(const FloatM1D& Array1, const UnsignedS Incr1,
										   const FloatM1D& Array2, const UnsignedS Incr2,
										   FloatM1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);


		static void				CompareGreater(const UnsignedS1D& Array1, const UnsignedS Incr1,
										   const UnsignedS1D& Array2, const UnsignedS Incr2,
										   UnsignedS1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);

		static void				CompareGreater(const IntS1D& Array1, const UnsignedS Incr1,
										   const IntS1D& Array2, const UnsignedS Incr2,
										   IntS1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);

		static void				CompareGreater(const FloatS1D& Array1, const UnsignedS Incr1,
										   const FloatS1D& Array2, const UnsignedS Incr2,
										   FloatS1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);

		static void				CompareGreater(const UnsignedM1D& Array1, const UnsignedS Incr1,
										   const UnsignedM1D& Array2, const UnsignedS Incr2,
										   UnsignedM1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);

		static void				CompareGreater(const IntM1D& Array1, const UnsignedS Incr1,
										   const IntM1D& Array2, const UnsignedS Incr2,
										   IntM1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);

		static void				CompareGreater(const FloatM1D& Array1, const UnsignedS Incr1,
										   const FloatM1D& Array2, const UnsignedS Incr2,
										   FloatM1DRef Array3, const UnsignedS Incr3, const UnsignedS Len);

        


		static void				MatrixMultiply(const FloatS2D& Array1, const UnsignedS Incr1C, const UnsignedS Incr1R,
									 const FloatS2D& Array2, const UnsignedS Incr2C, const UnsignedS Incr2R,
									 FloatS2DRef Array3, const UnsignedS Incr3C, const UnsignedS Incr3R, 
									 const UnsignedS R1, const UnsignedS C2, const UnsignedS R2);

		static void				MatrixMultiply(const FloatM2D& Array1, const UnsignedS Incr1C, const UnsignedS Incr1R,
									 const FloatM2D& Array2, const UnsignedS Incr2C, const UnsignedS Incr2R,
									 FloatM2DRef Array3, const UnsignedS Incr3C, const UnsignedS Incr3R, 
									 const UnsignedS R1, const UnsignedS C2, const UnsignedS R2);




		static void				Gather(const UnsignedS1D& TableArray,  
									   const UnsignedS1D& Array1, const UnsignedS Incr1, UnsignedS1DRef Array2, 
									   const UnsignedS Incr2, const UnsignedS Len);

		static void				Gather(const IntS1D& TableArray,  
									   const UnsignedS1D& Array1, const UnsignedS Incr1, IntS1DRef Array2, 
									   const UnsignedS Incr2, const UnsignedS Len);

		static void				Gather(const FloatS1D& TableArray,  
									   const UnsignedS1D& Array1, const UnsignedS Incr1, FloatS1DRef Array2, 
									   const UnsignedS Incr2, const UnsignedS Len);

		static void 			Gather(const UnsignedM1D& TableArray,  
									   const UnsignedM1D& Array1, const UnsignedS Incr1,
									   UnsignedM1DRef Array2, const UnsignedS Incr2, const UnsignedS Len);

		static void 			Gather(const IntM1D& TableArray,  
									   const UnsignedM1D& Array1, const UnsignedS Incr1, 
									   IntM1DRef Array2, const UnsignedS Incr2, const UnsignedS Len);

		static void 			Gather(const FloatM1D& TableArray, 
									   const UnsignedM1D& Array1, const UnsignedS Incr1, 
									   FloatM1DRef Array2, const UnsignedS Incr2, const UnsignedS Len);





		static void Convolution(const FloatS1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len1,
					const FloatS1D& Array2, const UnsignedS& Incr2, const UnsignedS& Len2,
					      FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len3);

		static void Convolution(const FloatM1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len1,
					const FloatM1D& Array2, const UnsignedS& Incr2, const UnsignedS& Len2,
					      FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len3);


		static void Correlation(const FloatS1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len1,
					const FloatS1D& Array2, const UnsignedS& Incr2, const UnsignedS& Len2,
					      FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len3);

		static void Correlation(const FloatM1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len1,
					const FloatM1D& Array2, const UnsignedS& Incr2, const UnsignedS& Len2,
					      FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len3);




		static void And(const IntS1D& Array1, const UnsignedS& Incr1,
					const IntS1D& Array2, const UnsignedS& Incr2, 
					      IntS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len3);

		static void And(const UnsignedS1D& Array1, const UnsignedS& Incr1,
					const UnsignedS1D& Array2, const UnsignedS& Incr2, 
					      UnsignedS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len3);

		static void And(const IntM1D& Array1, const UnsignedS& Incr1,
					const IntM1D& Array2, const UnsignedS& Incr2,
					      IntM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len3);

		static void And(const UnsignedM1D& Array1, const UnsignedS& Incr1,
					const UnsignedM1D& Array2, const UnsignedS& Incr2,
					      UnsignedM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);



		static void Or(const IntS1D& Array1, const UnsignedS& Incr1,
					const IntS1D& Array2, const UnsignedS& Incr2, 
						  IntS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len3);

		static void Or(const UnsignedS1D& Array1, const UnsignedS& Incr1,
					const UnsignedS1D& Array2, const UnsignedS& Incr2, 
						  UnsignedS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len3);

		static void Or(const IntM1D& Array1, const UnsignedS& Incr1,
					const IntM1D& Array2, const UnsignedS& Incr2,
						  IntM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len3);

		static void Or(const UnsignedM1D& Array1, const UnsignedS& Incr1,
					const UnsignedM1D& Array2, const UnsignedS& Incr2,
						  UnsignedM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);


		static void XOr(const IntS1D& Array1, const UnsignedS& Incr1,
					const IntS1D& Array2, const UnsignedS& Incr2, 
						  IntS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len3);

		static void XOr(const UnsignedS1D& Array1, const UnsignedS& Incr1,
					const UnsignedS1D& Array2, const UnsignedS& Incr2, 
						  UnsignedS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len3);

		static void XOr(const IntM1D& Array1, const UnsignedS& Incr1,
					const IntM1D& Array2, const UnsignedS& Incr2,
						  IntM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len3);

		static void XOr(const UnsignedM1D& Array1, const UnsignedS& Incr1,
					const UnsignedM1D& Array2, const UnsignedS& Incr2,
						  UnsignedM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);


		static void LeftShift(const IntS& Shift, const IntS1D& Array1, const UnsignedS& Incr1,					
					      IntS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);


		static void LeftShift(const IntS& Shift, const UnsignedS1D& Array1, const UnsignedS& Incr1,
					      UnsignedS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);


		static void LeftShift(const IntS& Shift, const IntM1D& Array1, const UnsignedS& Incr1,					
					      IntM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);


		static void LeftShift(const IntS& Shift, const UnsignedM1D& Array1, const UnsignedS& Incr1,
					      UnsignedM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);



		static void RightShift(const IntS& Shift, const IntS1D& Array1, const UnsignedS& Incr1,					
						  IntS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);


		static void RightShift(const IntS& Shift, const UnsignedS1D& Array1, const UnsignedS& Incr1,
						  UnsignedS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);


		static void RightShift(const IntS& Shift, const IntM1D& Array1, const UnsignedS& Incr1,					
						  IntM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);


		static void RightShift(const IntS& Shift, const UnsignedM1D& Array1, const UnsignedS& Incr1,
						  UnsignedM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);




		static void Bound(const IntS1D& Array1, const UnsignedS& Incr1,
				   const IntS1D& Array2, const UnsignedS& Incr2, 
				   IntS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);


		static void Bound(const FloatS1D& Array1, const UnsignedS& Incr1,
				   const FloatS1D& Array2, const UnsignedS& Incr2, 
				   FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);


		static void Bound(const IntM1D& Array1, const UnsignedS& Incr1,
				   const IntM1D& Array2, const UnsignedS& Incr2,
				   IntM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);		


		static void Bound(const FloatM1D& Array1, const UnsignedS& Incr1,
				   const FloatM1D& Array2, const UnsignedS& Incr2,
				   FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);


		static void InverseBound(const IntS1D& Array1, const UnsignedS& Incr1,
				   const IntS1D& Array2, const UnsignedS& Incr2, 
				   IntS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);


		static void InverseBound(const FloatS1D& Array1, const UnsignedS& Incr1,
				   const FloatS1D& Array2, const UnsignedS& Incr2, 
				   FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);


		static void InverseBound(const IntM1D& Array1, const UnsignedS& Incr1,
				   const IntM1D& Array2, const UnsignedS& Incr2,
				   IntM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);


		static void InverseBound(const FloatM1D& Array1, const UnsignedS& Incr1,
				   const FloatM1D& Array2, const UnsignedS& Incr2,
				   FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);


		static void SMax(const IntS& Scl, const IntS1D& Array1, const UnsignedS& Incr1,					
					      IntS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);


		static void SMax(const UnsignedS& Scl, const UnsignedS1D& Array1, const UnsignedS& Incr1,					
					      UnsignedS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);


		static void SMax(const FloatS& Scl, const FloatS1D& Array1, const UnsignedS& Incr1,					
					      FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);


		static void SMax(const IntS& Scl, const IntM1D& Array1, const UnsignedS& Incr1,					
					      IntM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);


		static void SMax(const UnsignedS& Scl, const UnsignedM1D& Array1, const UnsignedS& Incr1,					
					      UnsignedM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);


		static void SMax(const FloatS& Scl, const FloatM1D& Array1, const UnsignedS& Incr1,					
					      FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);


		static void SMin(const IntS& Scl, const IntS1D& Array1, const UnsignedS& Incr1,					
					      IntS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);


		static void SMin(const UnsignedS& Scl, const UnsignedS1D& Array1, const UnsignedS& Incr1,					
					      UnsignedS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);


		static void SMin(const FloatS& Scl, const FloatS1D& Array1, const UnsignedS& Incr1,					
					      FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);


		static void SMin(const IntS& Scl, const IntM1D& Array1, const UnsignedS& Incr1,					
					      IntM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);


		static void SMin(const UnsignedS& Scl, const UnsignedM1D& Array1, const UnsignedS& Incr1,					
					      UnsignedM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);


		static void SMin(const FloatS& Scl, const FloatM1D& Array1, const UnsignedS& Incr1,					
					      FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len);




		static void Compress(const IntS1D& Array1, const UnsignedS& Incr1,
					const IntS1D& Array2, const UnsignedS& Incr2, 
					      IntS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);


		static void Compress(const UnsignedS1D& Array1, const UnsignedS& Incr1,
					const UnsignedS1D& Array2, const UnsignedS& Incr2, 
					      UnsignedS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);


		static void Compress(const FloatS1D& Array1, const UnsignedS& Incr1,
					const FloatS1D& Array2, const UnsignedS& Incr2, 
					      FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);


		static void Compress(const IntM1D& Array1, const UnsignedS& Incr1,
					const IntM1D& Array2, const UnsignedS& Incr2,
					      IntM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);


		static void Compress(const UnsignedM1D& Array1, const UnsignedS& Incr1,
					const UnsignedM1D& Array2, const UnsignedS& Incr2,
					      UnsignedM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);


		static void Compress(const FloatM1D& Array1, const UnsignedS& Incr1,
					const FloatM1D& Array2, const UnsignedS& Incr2,
					      FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len);



		static void Scatter(const IntS1D& Array1, const UnsignedS& Incr1,
					const UnsignedS1D& Array2, const UnsignedS& Incr2, 
					      IntS1DRef Array3, const UnsignedS& Len);


		static void Scatter(const UnsignedS1D& Array1, const UnsignedS& Incr1,
					const UnsignedS1D& Array2, const UnsignedS& Incr2, 
					      UnsignedS1DRef Array3, const UnsignedS& Len);


		static void Scatter(const FloatS1D& Array1, const UnsignedS& Incr1,
					const UnsignedS1D& Array2, const UnsignedS& Incr2, 
					      FloatS1DRef Array3, const UnsignedS& Len);


		static void Scatter(const IntM1D& Array1, const UnsignedS& Incr1,
					const UnsignedM1D& Array2, const UnsignedS& Incr2,
					      IntM1DRef Array3, const UnsignedS& Len);


		static void Scatter(const UnsignedM1D& Array1, const UnsignedS& Incr1,
					const UnsignedM1D& Array2, const UnsignedS& Incr2,
					      UnsignedM1DRef Array3, const UnsignedS& Len);


		static void Scatter(const FloatM1D& Array1, const UnsignedS& Incr1,
					const UnsignedM1D& Array2, const UnsignedS& Incr2,
					      FloatM1DRef Array3, const UnsignedS& Len);


		static void ScatteredAdd(const IntS1D& Array1, const UnsignedS& Incr1,
					const UnsignedS1D& Array2, const UnsignedS& Incr2, 
					      IntS1DRef Array3, const UnsignedS& Len);


		static void ScatteredAdd(const UnsignedS1D& Array1, const UnsignedS& Incr1,
					const UnsignedS1D& Array2, const UnsignedS& Incr2, 
					      UnsignedS1DRef Array3, const UnsignedS& Len);


		static void ScatteredAdd(const FloatS1D& Array1, const UnsignedS& Incr1,
					const UnsignedS1D& Array2, const UnsignedS& Incr2, 
					      FloatS1DRef Array3, const UnsignedS& Len);


		static void ScatteredAdd(const IntM1D& Array1, const UnsignedS& Incr1,
					const UnsignedM1D& Array2, const UnsignedS& Incr2,
					      IntM1DRef Array3, const UnsignedS& Len);


		static void ScatteredAdd(const UnsignedM1D& Array1, const UnsignedS& Incr1,
					const UnsignedM1D& Array2, const UnsignedS& Incr2,
					      UnsignedM1DRef Array3, const UnsignedS& Len);


		static void ScatteredAdd(const FloatM1D& Array1, const UnsignedS& Incr1,
					const UnsignedM1D& Array2, const UnsignedS& Incr2,
					      FloatM1DRef Array3, const UnsignedS& Len);

		

		static  void Move(const IntS1D& Array1,const UnsignedS& Incr1,IntS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

		static  void Move(const UnsignedS1D& Array1,const UnsignedS& Incr1,UnsignedS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

		static  void Move(const FloatS1D& Array1,const UnsignedS& Incr1,FloatS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

		static  void Move(const IntM1D& Array1,const UnsignedS& Incr1,IntM1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

		static  void Move(const UnsignedM1D& Array1,const UnsignedS& Incr1,UnsignedM1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

		static  void Move(const FloatM1D& Array1,const UnsignedS& Incr1,FloatM1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);
		

		static  void Pick(const IntS1D& Array1, const UnsignedS& Start1, const UnsignedS& Incr1,
						IntS1DRef Array2, const UnsignedS& Start2, const UnsignedS& Incr2, const UnsignedS& Len);

		static  void Pick(const UnsignedS1D& Array1, const UnsignedS& Start1, const UnsignedS& Incr1, 
						UnsignedS1DRef Array2,const UnsignedS& Start2, const UnsignedS& Incr2,const UnsignedS& Len);

		static  void Pick(const FloatS1D& Array1,const UnsignedS& Start1,const UnsignedS& Incr1,
						FloatS1DRef Array2,const UnsignedS& Start2,const UnsignedS& Incr2,const UnsignedS& Len);

		static  void Pick(const IntM1D& Array1,const UnsignedS& Start1,const UnsignedS& Incr1,
						IntM1DRef Array2,const UnsignedS& Start2, const UnsignedS& Incr2, const UnsignedS& Len);

		static  void Pick(const UnsignedM1D& Array1,const UnsignedS& Start1,const UnsignedS& Incr1,
						UnsignedM1DRef Array2, const UnsignedS& Start2,const UnsignedS& Incr2, const UnsignedS& Len);

		static  void Pick(const FloatM1D& Array1,const UnsignedS& Start1,const UnsignedS& Incr1,
						FloatM1DRef Array2,const UnsignedS& Start2,const UnsignedS& Incr2, const UnsignedS& Len);


		static  void PickElements(const IntS1D& Array1, const UnsignedS& Start1, const IntS& Incr1,const UnsignedS& WrapAt,
                                  IntS1DRef Array2, const UnsignedS& Start2, const IntS& Incr2, const UnsignedS& Len);

		static  void PickElements(const UnsignedS1D& Array1, const UnsignedS& Start1, const IntS& Incr1,const UnsignedS& WrapAt, 
                                  UnsignedS1DRef Array2,const UnsignedS& Start2, const IntS& Incr2,const UnsignedS& Len);

		static  void PickElements(const FloatS1D& Array1,const UnsignedS& Start1,const IntS& Incr1,const UnsignedS& WrapAt,
                                  FloatS1DRef Array2,const UnsignedS& Start2,const IntS& Incr2,const UnsignedS& Len);

		static  void PickElements(const IntM1D& Array1,const UnsignedS& Start1,const IntS& Incr1,const UnsignedS& WrapAt,
                                  IntM1DRef Array2,const UnsignedS& Start2, const IntS& Incr2, const UnsignedS& Len);

		static  void PickElements(const UnsignedM1D& Array1,const UnsignedS& Start1,const IntS& Incr1,const UnsignedS& WrapAt,
                                  UnsignedM1DRef Array2, const UnsignedS& Start2,const IntS& Incr2, const UnsignedS& Len);

		static  void PickElements(const FloatM1D& Array1,const UnsignedS& Start1,const IntS& Incr1,const UnsignedS& WrapAt,
                                  FloatM1DRef Array2,const UnsignedS& Start2,const IntS& Incr2, const UnsignedS& Len);


		static  void PickSegments(const IntS1D& Array1, const UnsignedS& Start1, const UnsignedS& SegLen,const UnsignedS& SegSpacing1,
						IntS1DRef Array2, const UnsignedS& Start2, const UnsignedS& SegSpacing2, const UnsignedS& NumSegments);

		static  void PickSegments(const UnsignedS1D& Array1, const UnsignedS& Start1, const UnsignedS& SegLen,const UnsignedS& SegSpacing1, 
						UnsignedS1DRef Array2,const UnsignedS& Start2, const UnsignedS& SegSpacing2,const UnsignedS& NumSegments);

		static  void PickSegments(const FloatS1D& Array1,const UnsignedS& Start1,const UnsignedS& SegLen,const UnsignedS& SegSpacing1,
						FloatS1DRef Array2,const UnsignedS& Start2,const UnsignedS& SegSpacing2,const UnsignedS& NumSegments);

		static  void PickSegments(const IntM1D& Array1,const UnsignedS& Start1,const UnsignedS& SegLen,const UnsignedS& SegSpacing1,
						IntM1DRef Array2,const UnsignedS& Start2, const UnsignedS& SegSpacing2, const UnsignedS& NumSegments);

		static  void PickSegments(const UnsignedM1D& Array1,const UnsignedS& Start1,const UnsignedS& SegLen,const UnsignedS& SegSpacing1,
						UnsignedM1DRef Array2, const UnsignedS& Start2,const UnsignedS& SegSpacing2, const UnsignedS& NumSegments);

		static  void PickSegments(const FloatM1D& Array1,const UnsignedS& Start1,const UnsignedS& SegLen,const UnsignedS& SegSpacing1,
						FloatM1DRef Array2,const UnsignedS& Start2,const UnsignedS& SegSpacing2, const UnsignedS& NumSegments);


		static  void ExpandSegments(const IntS1D& Array1, const UnsignedS& Start1,const UnsignedS& Incr1,
						IntS1DRef Array2, const UnsignedS& Start2, const UnsignedS& SegLen, const UnsignedS& SegSpacing, const UnsignedS& NumSegments);

		static  void ExpandSegments(const UnsignedS1D& Array1, const UnsignedS& Start1, const UnsignedS& Incr1, 
						UnsignedS1DRef Array2,const UnsignedS& Start2, const UnsignedS& SegLen, const UnsignedS& SegSpacing,const UnsignedS& NumSegments);

		static  void ExpandSegments(const FloatS1D& Array1,const UnsignedS& Start1,const UnsignedS& Incr1,
						FloatS1DRef Array2,const UnsignedS& Start2,const UnsignedS& SegLen,const UnsignedS& SegSpacing,const UnsignedS& NumSegments);

		static  void ExpandSegments(const IntM1D& Array1,const UnsignedS& Start1,const UnsignedS& Incr1,
						IntM1DRef Array2,const UnsignedS& Start2, const UnsignedS& SegLen, const UnsignedS& SegSpacing, const UnsignedS& NumSegments);

		static  void ExpandSegments(const UnsignedM1D& Array1,const UnsignedS& Start1,const UnsignedS& Incr1,
						UnsignedM1DRef Array2, const UnsignedS& Start2, const UnsignedS& SegLen, const UnsignedS& SegSpacing, const UnsignedS& NumSegments);

		static  void ExpandSegments(const FloatM1D& Array1,const UnsignedS& Start1,const UnsignedS& Incr1,
						FloatM1DRef Array2,const UnsignedS& Start2, const UnsignedS& SegLen, const UnsignedS& SegSpacing, const UnsignedS& NumSegments);
		





		static  void Histogram(const FloatS& Max,const FloatS& Min,const FloatS1D& Array1,const UnsignedS& Incr1,
						FloatS1DRef Array2,const UnsignedS& BinCount,const UnsignedS& Len);

		static  void Histogram(const IntS& Max,const IntS& Min,const IntS1D& Array1,const UnsignedS& Incr1,
						IntS1DRef Array2,const UnsignedS& BinCount,const UnsignedS& Len);

		static  void Histogram(const UnsignedS& Max,const UnsignedS& Min,const UnsignedS1D& Array1,const UnsignedS& Incr1,
					UnsignedS1DRef Array2,const UnsignedS& BinCount,const UnsignedS& Len);

		static  void Histogram(const FloatM& Max,const FloatM& Min,const FloatM1D& Array1,const UnsignedS& Incr1,
						FloatM1DRef Array2,const UnsignedS& BinCount,const UnsignedS& Len);

		static  void Histogram(const IntM& Max,const IntM& Min,const IntM1D& Array1,const UnsignedS& Incr1,
						IntM1DRef Array2,const UnsignedS& BinCount,const UnsignedS& Len);

		static  void Histogram(const UnsignedM& Max,const UnsignedM& Min,const UnsignedM1D& Array1,const UnsignedS& Incr1,
					UnsignedM1DRef Array2,const UnsignedS& BinCount,const UnsignedS& Len);
		



		static  void Swap(IntS1DRef Array1,const UnsignedS& Incr1,IntS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

		static  void Swap(UnsignedS1DRef Array1,const UnsignedS& Incr1,UnsignedS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

		static  void Swap(FloatS1DRef Array1,const UnsignedS& Incr1,FloatS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

		static  void Swap(IntM1DRef Array1,const UnsignedS& Incr1,IntM1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

		static  void Swap(UnsignedM1DRef Array1,const UnsignedS& Incr1,UnsignedM1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

		static  void Swap(FloatM1DRef Array1,const UnsignedS& Incr1,FloatM1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);




		static  void FFT(const FloatS1D& Array1,const UnsignedS& Incr1,FloatS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

		static  void FFT(const FloatM1D& Array1,const UnsignedS& Incr1,FloatM1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);


		static  void InverseFFT(const FloatS1D& Array1,const UnsignedS& Incr1,FloatS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

		static  void InverseFFT(const FloatM1D& Array1,const UnsignedS& Incr1,FloatM1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);




		static void FractionalToFloat(const IntS1D& Array1,const UnsignedS& Incr1,FloatS1DRef Array2,const UnsignedS& Incr2, const UnsignedS& Len,const UnsignedS& Bits);

		static void FractionalToFloat(const IntM1D& Array1,const UnsignedS& Incr1,FloatM1DRef Array2,const UnsignedS& Incr2, const UnsignedS& Len,const UnsignedS& Bits);

		static void FractionalToFloat(const UnsignedS1D& Array1,const UnsignedS& Incr1,FloatS1DRef Array2,const UnsignedS& Incr2, const UnsignedS& Len,const UnsignedS& Bits);

		static void FractionalToFloat(const UnsignedM1D& Array1,const UnsignedS& Incr1,FloatM1DRef Array2,const UnsignedS& Incr2, const UnsignedS& Len,const UnsignedS& Bits);


		static void FloatToFractional(const FloatS1D& Array1,const UnsignedS& Incr1,IntS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len,const UnsignedS& Bits);

		static void FloatToFractional(const FloatM1D& Array1,const UnsignedS& Incr1,IntM1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len,const UnsignedS& Bits);

        


		static void Round(const FloatS1D& Array1,const UnsignedS& Incr1,FloatS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

		static void Round(const FloatM1D& Array1,const UnsignedS& Incr1,FloatM1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

		static void LegacyRound(const FloatS1D& Array1,const UnsignedS& Incr1,FloatS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

		static void LegacyRound(const FloatM1D& Array1,const UnsignedS& Incr1,FloatM1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);


		static void Truncate(const FloatS1D& Array1,const UnsignedS& Incr1,FloatS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);

		static void Truncate(const FloatM1D& Array1,const UnsignedS& Incr1,FloatM1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len);




		static void Merge(const FloatS1D& Array1,const UnsignedS& Incr1,const FloatS1D& Array2,const UnsignedS& Incr2,
				const FloatS1D& Array3,const UnsignedS& Incr3,FloatS1DRef Array4,const UnsignedS& Incr4,const UnsignedS& Len);

		static void Merge(const IntS1D& Array1,const UnsignedS& Incr1,const IntS1D& Array2,const UnsignedS& Incr2,
				const IntS1D& Array3,const UnsignedS& Incr3,IntS1DRef Array4,const UnsignedS& Incr4,const UnsignedS& Len);

		static void Merge(const FloatM1D& Array1,const UnsignedS& Incr1,const FloatM1D& Array2,const UnsignedS& Incr2,
				const FloatM1D& Array3,const UnsignedS& Incr3,FloatM1DRef Array4,const UnsignedS& Incr4,const UnsignedS& Len);

		static void Merge(const IntM1D& Array1,const UnsignedS& Incr1,const IntM1D& Array2,const UnsignedS& Incr2,
				const IntM1D& Array3,const UnsignedS& Incr3,IntM1DRef Array4,const UnsignedS& Incr4,const UnsignedS& Len);


		static void Index(const FloatS1D& Array1,const FloatS1D& Array2,const UnsignedS& Incr2,
				FloatS1DRef Array3,const UnsignedS& Incr3,const UnsignedS& Len);

		static void Index(const FloatM1D& Array1,const FloatM1D& Array2,const UnsignedS& Incr2,
				FloatM1DRef Array3,const UnsignedS& Incr3,const UnsignedS& Len);

		static void Index(const IntS1D& Array1,const FloatS1D& Array2,const UnsignedS& Incr2,
				IntS1DRef Array3,const UnsignedS& Incr3,const UnsignedS& Len);

		static void Index(const IntM1D& Array1,const FloatM1D& Array2,const UnsignedS& Incr2,
				IntM1DRef Array3,const UnsignedS& Incr3,const UnsignedS& Len);

		static void Index(const UnsignedS1D& Array1,const FloatS1D& Array2,const UnsignedS& Incr2,
				UnsignedS1DRef Array3,const UnsignedS& Incr3,const UnsignedS& Len);

		static void Index(const UnsignedM1D& Array1,const FloatM1D& Array2,const UnsignedS& Incr2,
				UnsignedM1DRef Array3,const UnsignedS& Incr3,const UnsignedS& Len);


		static void TableLookup(const FloatS1D& Array1,const FloatS1D& Array2,const FloatS& Gain,const FloatS& Offset,const UnsignedS& Incr2,
				FloatS1DRef Array3,const UnsignedS& Incr3,const UnsignedS& Len);

		static void TableLookup(const FloatM1D& Array1,const FloatM1D& Array2,const FloatS& Gain,const FloatS& Offset,const UnsignedS& Incr2,
				FloatM1DRef Array3,const UnsignedS& Incr3,const UnsignedS& Len);

		static void TableLookup(const IntS1D& Array1,const IntS1D& Array2,const IntS& Gain,const IntS& Offset,const UnsignedS& Incr2,
				IntS1DRef Array3,const UnsignedS& Incr3,const UnsignedS& Len);

		static void TableLookup(const IntM1D& Array1,const IntM1D& Array2,const IntS& Gain,const IntS& Offset,const UnsignedS& Incr2,
				IntM1DRef Array3,const UnsignedS& Incr3,const UnsignedS& Len);

		static void TableLookup(const UnsignedS1D& Array1,const UnsignedS1D& Array2,const UnsignedS& Gain,const UnsignedS& Offset,const UnsignedS& Incr2,
				UnsignedS1DRef Array3,const UnsignedS& Incr3,const UnsignedS& Len);

		static void TableLookup(const UnsignedM1D& Array1,const UnsignedM1D& Array2,const UnsignedS& Gain,const UnsignedS& Offset,const UnsignedS& Incr2,
				UnsignedM1DRef Array3,const UnsignedS& Incr3,const UnsignedS& Len);




		static void Set(const FloatS& Value,FloatS1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len);

		static void Set(const FloatM& Value,FloatM1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len);

		static void Set(const IntS& Value,IntS1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len);

		static void Set(const IntM& Value,IntM1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len);

		static void Set(const UnsignedS& Value,UnsignedS1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len);

		static void Set(const UnsignedM& Value,UnsignedM1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len);
		

		static void GenerateRamp(const FloatS& Offset,const FloatS& Gain,FloatS1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len);
		
		static void GenerateRamp(const FloatM& Offset,const FloatM& Gain,FloatM1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len);
		
		static void GenerateRamp(const IntS& Offset,const IntS& Gain,IntS1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len);
		
		static void GenerateRamp(const IntM& Offset,const IntM& Gain,IntM1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len);
		
		static void GenerateRamp(const UnsignedS& Offset,const UnsignedS& Gain,UnsignedS1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len);
		
		static void GenerateRamp(const UnsignedM& Offset,const UnsignedM& Gain,UnsignedM1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len);
		
    };
    extern UTL_VP VP;     /* Instantiated class for "VP.*" built-in math functions */
		

}

