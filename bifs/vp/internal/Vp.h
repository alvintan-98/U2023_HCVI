

namespace LTXC
{
	//-----------------------------------------------------------------------------
	//!
	//! This is the interface definitions for a general purpose vector processing library.
	//!
	//-----------------------------------------------------------------------------

	namespace Vp
	{
		typedef struct 
		{
			double re;                         // real portion of the number 
			double im;                         // complex portion of the number 
		} COMPLEX_TYPE;               // complex data type 

		void Trapezoidal(const double step,const double *v1,const unsigned int i1,
				double *v2, const unsigned int i2, const unsigned int len);
		void Simpsons(const double step,const double *v1,const unsigned int i1,
				double *v2, const unsigned int i2, const unsigned int len);

		
		void FractionalToFloat(const int *v1,const unsigned int i1,double *v2,const unsigned int i2, 
				                const unsigned int len,const unsigned int bits);
		void FractionalToFloat(const unsigned int *v1,const unsigned int i1,double *v2,const unsigned int i2, 
				                         const unsigned int len,const unsigned int bits);
		void FloatToFractional(const double *v1,const unsigned int i1,int *v2,const unsigned int i2, 
				                const unsigned int len,const unsigned int bits);

		void Round(const double *v1,const unsigned int i1,double *v2,const unsigned int i2, 
				                const unsigned int len);
		void LegacyRound(const double *v1,const unsigned int i1,double *v2,const unsigned int i2, 
				                const unsigned int len);

		void Truncate(const double *v1,const unsigned int i1,double *v2,const unsigned int i2, 
				                const unsigned int len);

		void Merge(const double *v1,const unsigned int i1,const double *v2,const unsigned int i2, 
				               const double *v3,const unsigned int i3,double *v4,const unsigned int i4,
		  	                   const unsigned int len);
		void Merge(const int *v1,const unsigned int i1,const int *v2,const unsigned int i2, 
				               const int *v3,const unsigned int i3,int *v4,const unsigned int i4,
		  	                   const unsigned int len);

		int Index(const double *v1,const unsigned int l1,const double *v2,const unsigned int i2, 
				               double *v3,const unsigned int i3, const unsigned int len);
		int Index(const int *v1,const unsigned int l1,const double *v2,const unsigned int i2, 
				               int *v3,const unsigned int i3, const unsigned int len);
		int Index(const unsigned int *v1,const unsigned int l1,const double *v2,const unsigned int i2, 
				               unsigned int *v3,const unsigned int i3, const unsigned int len);
		
		void TableLookup(const double *v1, const unsigned int l1, 
				     const double *v2, const double gain,const double offset, const unsigned int i2,
		             double *v3, const unsigned int i3, const unsigned int len);
		void TableLookup(const int *v1, const unsigned int l1, 
				     const int *v2, const int gain,const int offset, const unsigned int i2,
				     int *v3, const unsigned int i3, const unsigned int len);
		void TableLookup(const unsigned int *v1, const unsigned int l1, 
				     const unsigned int *v2, const unsigned int gain,const unsigned int offset, const unsigned int i2,
				     unsigned int *v3, const unsigned int i3, const unsigned int len);

		void Set(const double val, double *v1, const unsigned int i1, const unsigned int len);
		void Set(const int val, int *v1, const unsigned int i1, const unsigned int len);
		void Set(const unsigned int val, unsigned int *v1, const unsigned int i1, const unsigned int len);

		void GenerateRamp(const double offset,const double ramp, double *v1, const unsigned int i1, const unsigned int len);
		void GenerateRamp(const int offset,const int ramp, int *v1, const unsigned int i1, const unsigned int len);
		void GenerateRamp(const unsigned int offset,const unsigned int ramp, unsigned int *v1, const unsigned int i1, const unsigned int len);

		void 	Expe( const double* a1, unsigned int i1,
					  double* a2, unsigned int i2, unsigned int len );
		void 	Log( const double* a1, unsigned int i1,
					  double* a2, unsigned int i2, unsigned int len );
		void 	Ln( const double* a1, unsigned int i1,
					  double* a2, unsigned int i2, unsigned int len );
		void 	Sqr( const double* a1, unsigned int i1,
					 double* a2, unsigned int i2, unsigned int len );
		void 	Sqrt( const double* a1, unsigned int i1,
					  double* a2, unsigned int i2, unsigned int len );
		void 	Xpwy( const double* a1, unsigned int i1,
					  const double* a2, unsigned int i2,
					  double* a3, unsigned int i3, unsigned int len );

		void 	Abs( const double* a1, unsigned int i1,
					 double* a2, unsigned int i2, unsigned int len );
		void 	Abs( const int* a1, unsigned int i1,
					 int* a2, unsigned int i2, unsigned int len );
		void 	Neg( const double* a1, unsigned int i1,
					 double* a2, unsigned int i2, unsigned int len );
		void 	Neg( const int* a1, unsigned int i1,
					 int* a2, unsigned int i2, unsigned int len );
		void 	Reciprocal( const double* a1, unsigned int i1,
							double* a2, unsigned int i2, unsigned int len );

		void 	Add( const double* a1, unsigned int i1,
					 const double* a2, unsigned int i2,
					 double* a3, unsigned int i3, unsigned int len );
		void 	Add( const int* a1, unsigned int i1,
					 const int* a2, unsigned int i2,
					 int* a3, unsigned int i3, unsigned int len );
		void 	Add( const unsigned int* a1, unsigned int i1,
					 const unsigned int* a2, unsigned int i2,
					 unsigned int* a3, unsigned int i3, unsigned int len );
		void 	Div( const double* a1, unsigned int i1,
					 const double* a2, unsigned int i2,
					 double* a3, unsigned int i3, unsigned int len );
		void 	Div( const int* a1, unsigned int i1,
					 const int* a2, unsigned int i2,
					 int* a3, unsigned int i3, unsigned int len );
		void 	Div( const unsigned int* a1, unsigned int i1,
					 const unsigned int* a2, unsigned int i2,
					 unsigned int* a3, unsigned int i3, unsigned int len );
		void 	Mul( const double* a1, unsigned int i1,
					 const double* a2, unsigned int i2,
					 double* a3, unsigned int i3, unsigned int len );
		void 	Mul( const int* a1, unsigned int i1,
					 const int* a2, unsigned int i2,
					 int* a3, unsigned int i3, unsigned int len );
		void 	Mul( const unsigned int* a1, unsigned int i1,
					 const unsigned int* a2, unsigned int i2,
					 unsigned int* a3, unsigned int i3, unsigned int len );
		void 	Sub( const double* a1, unsigned int i1,
					 const double* a2, unsigned int i2,
					 double* a3, unsigned int i3, unsigned int len );
		void 	Sub( const int* a1, unsigned int i1,
					 const int* a2, unsigned int i2,
					 int* a3, unsigned int i3, unsigned int len );
		void 	Sub( const unsigned int* a1, unsigned int i1,
					 const unsigned int* a2, unsigned int i2,
					 unsigned int* a3, unsigned int i3, unsigned int len );

		void 	SAdd( double scl, const double* a1, unsigned int i1,
					  double* a2, unsigned int i2, unsigned int len );
		void 	SAdd( int scl, const int* a1, unsigned int i1,
					  int* a2, unsigned int i2, unsigned int len );
		void 	SAdd( unsigned int scl, const unsigned int* a1, unsigned int i1,
					  unsigned int* a2, unsigned int i2, unsigned int len );
		void 	SDiv( double scl, const double* a1, unsigned int i1,
					  double* a2, unsigned int i2, unsigned int len );
		void 	SDiv( int scl, const int* a1, unsigned int i1,
					  int* a2, unsigned int i2, unsigned int len );
		void 	SDiv( unsigned int scl, const unsigned int* a1, unsigned int i1,
					  unsigned int* a2, unsigned int i2, unsigned int len );
		void 	SMul( double scl, const double* a1, unsigned int i1,
					  double* a2, unsigned int i2, unsigned int len );
		void 	SMul( int scl, const int* a1, unsigned int i1,
					  int* a2, unsigned int i2, unsigned int len );
		void 	SMul( unsigned int scl, const unsigned int* a1, unsigned int i1,
					  unsigned int* a2, unsigned int i2, unsigned int len );

		double 		 Dot( const double* a1, unsigned int i1,
						  const double* a2, unsigned int i2, unsigned int len );
		int 		 Dot( const int* a1, unsigned int i1,
						  const int* a2, unsigned int i2, unsigned int len );
		unsigned int Dot( const unsigned int* a1, unsigned int i1,
						  const unsigned int* a2, unsigned int i2, unsigned int len );
		double 		 Sigma( const double* a1, unsigned int i1, unsigned int len );
		int 		 Sigma( const int* a1, unsigned int i1, unsigned int len );
		unsigned int Sigma( const unsigned int* a1, unsigned int i1, unsigned int len );
		double 		 Sum( const double* a1, unsigned int i1, unsigned int len );
		int 		 Sum( const int* a1, unsigned int i1, unsigned int len );
		unsigned int Sum( const unsigned int* a1, unsigned int i1, unsigned int len );
		double 		 Sumsq( const double* a1, unsigned int i1, unsigned int len );
		int 		 Sumsq( const int* a1, unsigned int i1, unsigned int len );
		unsigned int Sumsq( const unsigned int* a1, unsigned int i1, unsigned int len );

		void    Npolynomial( const double* a1, unsigned int i1,
							 const double* ca2, unsigned int i2, 
							 double* a3, unsigned int i3, 
							 unsigned int len, unsigned int iorder );

		void 	ComplexMultiply( const double* a1, unsigned int i1,
					  const double* a2, unsigned int i2,
					  double* a3, unsigned int i3, unsigned int len );
		void 	ComplexDivide( const double* a1, unsigned int i1,
					  const double* a2, unsigned int i2,
					  double* a3, unsigned int i3, unsigned int len );
		void 	Mgsq( const double* a1, unsigned int i1,
					  double* a2, unsigned int i2, unsigned int len );
		void 	PolarToCartesian( const double* a1, unsigned int i1,
							 double* a2, unsigned int i2, unsigned int len );


		void ASin(const double* arg_from, const unsigned int Incr1, double* result_from, 
					 const unsigned int Incr2, const unsigned int Len, int* index);
		void ACos(const double* arg_from, const unsigned int Incr1, double* result_from,
					 const unsigned int Incr2, const unsigned int Len, int* index);
		void ATan(const double* arg_from, const unsigned int Incr1, double* result_from, 
					const unsigned int Incr2, const unsigned int Len);
		void ATan2(const double* arg1_from, const unsigned int Incr1, 
					 const double* arg2_from, const unsigned int Incr2, 
					 double* result_from, const unsigned int Incr3, const unsigned int Len);
		void Cos(const double* arg_from, const unsigned int Incr1, double* result_from, 
					 const unsigned int Incr2, const unsigned int Len);
		void Sin(const double* arg_from, const unsigned int Incr1, double* result_from, 
					 const unsigned int Incr2, const unsigned int Len);
		void Tan(const double* arg_from, const unsigned int Incr1, double* result_from, 
					 const unsigned int Incr2, const unsigned int Len);
		void PhaseUnwrap(double fac, double scl, const double* v1, const unsigned int i1, 
                          double* v2, const unsigned int i2, const unsigned int el);

		void Convolution(const double* inputFrom1,unsigned int incr1,
				  const double* inputFrom2,unsigned int incr2,unsigned int len2,
				  double* outFrom,unsigned int incr3,unsigned int len3);

		void Correlation(const double* inputFrom1, unsigned int incr1,
				  const double* inputFrom2, unsigned int incr2, unsigned int len2,
				  double* result, unsigned int incr3, unsigned int len3);

		void And(const int* inputFrom1, unsigned int incr1,
				     const int* inputFrom2, unsigned int incr2, 
					       int* result, unsigned int incr3, unsigned int len3);


		void And(const unsigned int* inputFrom1, unsigned int incr1,
				     const unsigned int* inputFrom2, unsigned int incr2, 
					       unsigned int* result, unsigned int incr3, unsigned int len3);


		void Or(const int* inputFrom1, unsigned int incr1,
					 const int* inputFrom2, unsigned int incr2, 
						   int* result, unsigned int incr3, unsigned int len3);


		void Or(const unsigned int* inputFrom1, unsigned int incr1,
					 const unsigned int* inputFrom2, unsigned int incr2, 
						   unsigned int* result, unsigned int incr3, unsigned int len);

		void XOr(const int* inputFrom1, unsigned int incr1,
					 const int* inputFrom2, unsigned int incr2, 
						   int* result, unsigned int incr3, unsigned int len);


		void XOr(const unsigned int* inputFrom1, unsigned int incr1,
					 const unsigned int* inputFrom2, unsigned int incr2, 
						   unsigned int* result, unsigned int incr3, unsigned int len);

		void LeftShift(int shift, const int* inputFrom1, unsigned int incr1,				     
					       int* result, unsigned int incr2, unsigned int len);

		void LeftShift(int shift, const unsigned int* inputFrom1, unsigned int incr1,
					       unsigned int* result, unsigned int incr2, unsigned int len);

		void RightShift(int shift, const int* inputFrom1, unsigned int incr1,				     
					       int* result, unsigned int incr2, unsigned int len);

		void RightShift(int shift, const unsigned int* inputFrom1, unsigned int incr1,
					       unsigned int* result, unsigned int incr2, unsigned int len);

		void Bound(const int* inputFrom1, unsigned int incr1,
				     const int* inputFrom2, unsigned int incr2, 
					       int* result, unsigned int incr3, unsigned int len);


		void Bound(const double* inputFrom1, unsigned int incr1,
				     const double* inputFrom2, unsigned int incr2, 
					       double* result, unsigned int incr3, unsigned int len);


		void InverseBound(const int* inputFrom1, unsigned int incr1,
					 const int* inputFrom2, unsigned int incr2, 
						   int* result, unsigned int incr3, unsigned int len);

		void InverseBound(const double* inputFrom1, unsigned int incr1,
					 const double* inputFrom2, unsigned int incr2, 
						   double* result, unsigned int incr3, unsigned int len);

		void Max(const int* inputFrom1, unsigned int incr1,
				     const int* inputFrom2, unsigned int incr2, 
					       int* result, unsigned int incr3, unsigned int len);

		void Max(const unsigned int* inputFrom1, unsigned int incr1,
				     const unsigned int* inputFrom2, unsigned int incr2, 
					       unsigned int* result, unsigned int incr3, unsigned int len);

		void Max(const double* inputFrom1, unsigned int incr1,
				     const double* inputFrom2, unsigned int incr2, 
					       double* result, unsigned int incr3, unsigned int len3);

		void Min(const int* inputFrom1, unsigned int incr1,
				     const int* inputFrom2, unsigned int incr2, 
					       int* result, unsigned int incr3, unsigned int len);

		void Min(const unsigned int* inputFrom1, unsigned int incr1,
				     const unsigned int* inputFrom2, unsigned int incr2, 
					       unsigned int* result, unsigned int incr3, unsigned int len);

		void Min(const double* inputFrom1, unsigned int incr1,
				     const double* inputFrom2, unsigned int incr2, 
					       double* result, unsigned int incr3, unsigned int len);

		void SMax(int scl,const int* inputFrom1, unsigned int incr1,
					       int* result, unsigned int incr2, unsigned int len);

		void SMax(unsigned int scl,const unsigned int* inputFrom1, unsigned int incr1,
					       unsigned int* result, unsigned int incr2, unsigned int len);

		void SMax(double scl, const double* inputFrom1, unsigned int incr1,
					       double* result, unsigned int incr2, unsigned int len);

		void SMin(int scl,const int* inputFrom1, unsigned int incr1,
					       int* result, unsigned int incr2, unsigned int len);

		void SMin(unsigned  int scl, const unsigned int* inputFrom1, unsigned int incr1,
					       unsigned int* result, unsigned int incr2, unsigned int len);

		void SMin(double scl, const double* inputFrom1, unsigned int incr1,				
					       double* result, unsigned int incr2, unsigned int len);

		void Compress(const int* inputFrom1, unsigned int incr1,
						  const int* inputFrom2, unsigned int incr2,
					       int* result, unsigned int incr3, unsigned int len);

		void Compress(const unsigned int* inputFrom1, unsigned int incr1,
						  const unsigned int* inputFrom2, unsigned int incr2,
					       unsigned int* result, unsigned int incr3, unsigned int len);

		void Compress(const double* inputFrom1, unsigned int incr1,
						  const double* inputFrom2, unsigned int incr2,
					       double* result, unsigned int incr3, unsigned int len);

		void Scatter(const int* inputFrom1, unsigned int incr1,
						  const unsigned int* indices, unsigned int incr2,
					       int* result, unsigned int len);

		void Scatter(const unsigned int* inputFrom1, unsigned int incr1,
						  const unsigned int* indices, unsigned int incr2,
					       unsigned int* result, unsigned int len);

		void Scatter(const double* inputFrom1, unsigned int incr1,
						  const unsigned int* indices, unsigned int incr2,
					       double* result, unsigned int len);

		void ScatteredAdd(const int* inputFrom1, unsigned int incr1,
						  const unsigned int* indices, unsigned int incr2,
					       int* result, unsigned int len);

		void ScatteredAdd(const unsigned int* inputFrom1, unsigned int incr1,
						  const unsigned int* indices, unsigned int incr2,
					       unsigned int* result, unsigned int len);

		void ScatteredAdd(const double* inputFrom1, unsigned int incr1,
						  const unsigned int* indices, unsigned int incr2,
					       double* result, unsigned int len);


	};
};

