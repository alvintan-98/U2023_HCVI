#include "BaseObjSupport.h"
#include "Unison.h"
#include "unit_test/LtxSutMacros.h"
#include <math.h>
#include <complex>

static double trapezArrF[]  = {4.0, 7.0, 9.0, 6.0, 5.0, 9.0, 3.2, 5.3};
static double trapez2ArrF[] =  {4.0,      9.0,      5.0,      3.2};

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


// calcucate trapezoidal integration for given double array "in"
// with given "step"
// return integration's sums in FloatS1D array.
static FloatS1D calcTrapezIntegr(double step, double *in, int size)
{
	FloatS1D out(size-1);
	double a = in[0];
	double coeff = step/2.0; 
	for (int i = 1; i < size; i++)
	{
		double b = in[i];
		double sum = a+b;
		for (int j = 1; j < i; j++)
			sum += 2*in[j];
		out[i-1] = coeff*sum;	
	}
	return out;
}




//------------------------------------------------------------------------------
//
// Test for UTL_MATH:Trapezoidal function.
// Single site variant
// 
//------------------------------------------------------------------------------
TEST(Trapezoidal_S)
{
	std::cout << "-------\nStarting Trapezoidal_S test\n";
    FloatS1D EmptyArray(0);
    FloatS1D Array1(8);  // input array
    FloatS1D Array2(7);  // output array
    FloatS   Step = 4;

	// Checking - input and output must be not the same
    VP.Trapezoidal(4,Array1,1,Array1,1,7);
    // Checking input array size cannot be zero
    VP.Trapezoidal(4,EmptyArray,1,Array2,1,7);
	// Checking - output array size cannot be zero
    VP.Trapezoidal(4,Array1,1,EmptyArray,1,7);
	// Checking - Inc1,Incr2,Len must greater than 0
    VP.Trapezoidal(4,Array1,0,Array2,0,0);
	// Checking - last index value must be less than size of input array
    // output array size is incresed to exclude its error
    Array2.Resize(8);
    VP.Trapezoidal(4,Array1,1,Array2,1,8);
	// Checking - last index value must be less than size of output array
    // input array size is incresed to exclude its error
    Array1.Resize(9);
    Array2.Resize(7);
    VP.Trapezoidal(4,Array1,1,Array2,1,8);

	Array1 = initFloatSArray(trapezArrF,8);
	FloatS1D AnswerArray = calcTrapezIntegr(Step,trapezArrF,8);
	
	Array2 = 0;
	VP.Trapezoidal(Step,Array1,1,Array2,1,7);
	CHECK_CLOSE(AnswerArray,Array2,1e-11);
	Array2.Resize(8);
	Array2 = 0;
	VP.Trapezoidal(Step,Array1,1,Array2,1,7);
	// Checking first seven elements of output array ;
	CHECK_ARRAY_CLOSE(AnswerArray,Array2,7,1e-11);
	// Checking that last element(8) of output array is equal 0;
	CHECK_CLOSE(0,Array2[7],1e-11);
	

    FloatS1D Array1Copy = Array1;

	Array2.Resize(3);
	Array2 = 0;
	AnswerArray = calcTrapezIntegr(Step,trapez2ArrF,4);
	// Checking integration with Incr1 = 2,Incr2 = 1
	VP.Trapezoidal(Step,Array1,2,Array2,1,3);
	CHECK_CLOSE(AnswerArray,Array2,1e-11);

	Array2.Resize(5);
	Array2 = 0;
	AnswerArray = calcTrapezIntegr(Step,trapez2ArrF,4);
	// Checking integration with Incr1 = 2,Incr2 = 2
	VP.Trapezoidal(Step,Array1,2,Array2,2,3);
	for (int i = 0; i < 5; i++)
	{
		if (i%2) // odd index
			CHECK_CLOSE(0,Array2[i],1e-11);
		else // even index	
			CHECK_CLOSE(AnswerArray[i/2],Array2[i],1e-11);
	}
	
	
    //Checking that input arrray has been not changed after 
    //function's call
    CHECK_CLOSE(Array1Copy,Array1,1e-11);

}


//------------------------------------------------------------------------------
//
// Test for UTL_MATH:Trapezoidal function.
// Multi site variant
// 
//------------------------------------------------------------------------------
TEST(Trapezoidal_M)
{
	std::cout << "-------\nStarting Trapezoidal_M test\n";
    FloatM1D EmptyArray(0);
    FloatM1D Array1(8);  // input array
    FloatM1D Array2(7);  // output array
    FloatM   Step(4);
    double   step = 4;
    

	// Checking - input and output must be not the same
    VP.Trapezoidal(FloatM(4),Array1,1,Array1,1,7);
	// Checking input array size cannot be zero
    VP.Trapezoidal(FloatM(4),EmptyArray,1,Array2,1,7);
	// Checking - output array size cannot be zero
    VP.Trapezoidal(FloatM(4),Array1,1,EmptyArray,1,7);
	// Checking - Inc1,Incr2,Len must greater than 0
    VP.Trapezoidal(FloatM(4),Array1,0,Array2,0,0);
	// Checking - last index value must be less than size of input array
    // output array size is incresed to exclude its error
    Array2.Resize(8);
    VP.Trapezoidal(FloatM(4),Array1,1,Array2,1,8);
	// Checking - last index value must be less than size of output array
    // input array size is incresed to exclude its error
    Array1.Resize(9);
    Array2.Resize(7);
    VP.Trapezoidal(FloatM(4),Array1,1,Array2,1,8);

	Array1 = initFloatSArray(trapezArrF,8);
	FloatM1D AnswerArrayM = calcTrapezIntegr(step,trapezArrF,8);
	
	Array2 = 0;
	VP.Trapezoidal(Step,Array1,1,Array2,1,7);
	CHECK_CLOSE(AnswerArrayM,Array2,1e-11);

	Array2.Resize(8);
	Array2 = 0;
	VP.Trapezoidal(Step,Array1,1,Array2,1,7);
	// Checking first seven elements of output array ;
	CHECK_ARRAY_CLOSE(AnswerArrayM,Array2,7,1e-11);
	// Checking that last element(8) of output array is equal 0;
	CHECK_CLOSE(0,Array2[7],1e-11);
	

    FloatM1D Array1Copy = Array1;

	Array2.Resize(3);
	Array2 = 0;
	AnswerArrayM = calcTrapezIntegr(step,trapez2ArrF,4);
	// Checking integration with Incr1 = 2,Incr2 = 1
	VP.Trapezoidal(Step,Array1,2,Array2,1,3);
	CHECK_CLOSE(AnswerArrayM,Array2,1e-11);

	Array2.Resize(5);
	Array2 = 0;
	AnswerArrayM = calcTrapezIntegr(step,trapez2ArrF,4);
	// Checking integration with Incr1 = 2,Incr2 = 2
	VP.Trapezoidal(Step,Array1,2,Array2,2,3);
	for (int i = 0; i < 5; i++)
	{
		if (i%2) // odd index
			CHECK_CLOSE(0,Array2[i],1e-11);
		else // even index	
			CHECK_CLOSE(AnswerArrayM[i/2],Array2[i],1e-11);
	}
	
	
    //Checking that input arrray has been not changed after 
    //function's call
    CHECK_CLOSE(Array1Copy,Array1,1e-11);

}

// integral of this function is used to calculate value of PI
// function -  1/(1+x*x)  for  0 <= x <= 1
// step = max(x)/(size) , size must be even
static FloatS1D getFunctionArguments(int size)
{ 
	double x = 0;
	double step = 1.0/(size-1);
	FloatS1D array(size);
	for (int i = 0; i < size; i++)
	{
		array[i] = 1/(1+x*x);
		x += step;
	}
	return array;
}

static FloatS1D calcSimpsIntegr(double step,FloatS1D& in)
{
	int len = in.GetSize();
	FloatS1D out(len/2);
	double sum = 0;
	
	for (int i = 0, j = 0; i < len/2; i++, j+=2)
	{
		double integr = step/6*(in[j]+4*in[j+1]+in[j+2]);
		sum +=  integr;
		out[i] = sum;	
	}
	return out;
}


//------------------------------------------------------------------------------
//
// Test for UTL_MATH:Simpsons function.
// Single site variant
// 
//------------------------------------------------------------------------------
TEST(Simpsons_S)
{
	std::cout << "-------\nStarting Simpsons_S test\n";
    FloatS1D EmptyArray(0);
    FloatS1D Array1(9);  // input array
    FloatS1D Array2(4);  // output array
	FloatS1D AnswerArray;

	// Checking - input and output must be not the same
    VP.Simpsons(4,Array1,1,Array1,1,4);
	// Checking input array size cannot be zero
    VP.Simpsons(4,EmptyArray,1,Array2,1,4);
	// Checking - output array size cannot be zero
    VP.Simpsons(4,Array1,1,EmptyArray,1,4);
	// Checking - Inc1,Incr2,Len must greater than 0
    VP.Simpsons(4,Array1,0,Array2,0,0);
	// Checking - last index value must be less than size of input array
    // output array size is incresed to exclude its error
    Array2.Resize(5);
    VP.Simpsons(4,Array1,1,Array2,1,5);
	// Checking - last index value must be less than size of output array
    // input array size is incresed to exclude its error
    Array1.Resize(11);
    Array2.Resize(4);
    VP.Simpsons(4,Array1,1,Array2,1,5);

	
	FloatS   Step = 1.0/8;
    Array1 = getFunctionArguments(9);
    AnswerArray = calcSimpsIntegr(Step*2,Array1);
    VP.Simpsons(Step,Array1,1,Array2,1,4);
    CHECK_CLOSE(AnswerArray,Array2,1e-11);

    //With just four steps of Simpson's Rule, we have computed PI to six decimal places!
    CHECK_CLOSE(M_PI,Array2[3]*4,1e-6);

	// Checking integration with Incr1 = 2,Incr2 = 1
    Array1 = getFunctionArguments(17);
    VP.Simpsons(Step,Array1,2,Array2,1,4);
    CHECK_CLOSE(AnswerArray,Array2,1e-11);

	// Checking integration with Incr1 = 2,Incr2 = 2
	Array2.Resize(8);
	Array2 = 0;
	VP.Simpsons(Step,Array1,2,Array2,2,4);
	for (int i = 0; i < 8; i++)
	{
		if (i%2) // odd index
			CHECK_CLOSE(0,Array2[i],1e-11);
		else // even index	
			CHECK_CLOSE(AnswerArray[i/2],Array2[i],1e-11);
	}
}


//------------------------------------------------------------------------------
//
// Test for UTL_MATH:Simpsons function.
// Multi site variant
// 
//------------------------------------------------------------------------------
TEST(Simpsons_M)
{
	std::cout << "-------\nStarting Simpsons_M test\n";
    FloatM1D EmptyArray(0);
    FloatM1D Array1(9);  // input array
    FloatM1D Array2(4);  // output array
	FloatM1D AnswerArray;

	// Checking - input and output must be not the same
    VP.Simpsons(FloatM(4),Array1,1,Array1,1,4);
	// Checking input array size cannot be zero
    VP.Simpsons(FloatM(4),EmptyArray,1,Array2,1,4);
	// Checking - output array size cannot be zero
    VP.Simpsons(FloatM(4),Array1,1,EmptyArray,1,4);
	// Checking - Inc1,Incr2,Len must greater than 0
    VP.Simpsons(FloatM(4),Array1,0,Array2,0,0);
	// Checking - last index value must be less than size of input array
    // output array size is incresed to exclude its error
    Array2.Resize(5);
    VP.Simpsons(FloatM(4),Array1,1,Array2,1,5);
	// Checking - last index value must be less than size of output array
    // input array size is incresed to exclude its error
    Array1.Resize(11);
    Array2.Resize(4);
    VP.Simpsons(FloatM(4),Array1,1,Array2,1,5);

	
	FloatM  Step(1.0/8);
	double step = 1.0/8;
	FloatS1D sArray1 = getFunctionArguments(9);
    Array1 = sArray1; 
    AnswerArray = calcSimpsIntegr(step*2,sArray1);
    VP.Simpsons(Step,Array1,1,Array2,1,4);
    CHECK_CLOSE(AnswerArray,Array2,1e-11);

    //With just four steps of Simpson's Rule, we have computed PI to six decimal places!
    CHECK_CLOSE(M_PI,Array2[SITE_1][3]*4,1e-6);

	// Checking integration with Incr1 = 2,Incr2 = 1
    sArray1 = getFunctionArguments(17);
    Array1 = sArray1; 
    VP.Simpsons(Step,Array1,2,Array2,1,4);
    CHECK_CLOSE(AnswerArray,Array2,1e-11);

	// Checking integration with Incr1 = 2,Incr2 = 2
	Array2.Resize(8);
	Array2 = 0;
	VP.Simpsons(Step,Array1,2,Array2,2,4);
	for (int i = 0; i < 8; i++)
	{
		if (i%2) // odd index
			CHECK_CLOSE(0,Array2[i],1e-11);
		else // even index	
			CHECK_CLOSE(AnswerArray[i/2],Array2[i],1e-11);
	}
}

static bool SetupSites()
{
	int NUM_LOADED_SITES = 4;

	SITE arr1[MAX_SUPPORTED_SITES];

	arr1[0] = SITE_1;
	arr1[1] = SITE_2;
	arr1[2] = SITE_3;
	arr1[3] = SITE_4;

	utl_Sites::SetLoadedSites(arr1, NUM_LOADED_SITES);

	return true;
}

SIMPLE_RUN_ALL_WITH_SETUP(SetupSites);
