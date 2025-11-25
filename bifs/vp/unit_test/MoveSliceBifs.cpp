#include "BaseObjSupport.h"
#include "Unison.h"
#include "unit_test/LtxSutMacros.h"
#include <math.h>
#include <complex>
#include "cosmlib/numeric/Random.h"


static const int ARRAY_SIZE = 8;

static const double faultE = 1e-12; 

static double reverseArr[]  =       {1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0};
static double reverseAnswerArr[] =  {8.0, 7.0, 6.0, 5.0, 4.0, 3.0, 2.0, 1.0};
static double reverseAnswer2Arr[] = {8.0, 2.0, 6.0, 4.0, 5.0, 3.0, 7.0, 1.0};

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


// copy form "in" array to IntS1D "array" and return it.
template <class T>
static IntS1D initIntSArray( T *in, int size)
{
	IntS1D array(size);
	for (int i = 0; i < size; i++)
	{
		array[i] = (int)in[i];
	}
	return array;
}

// copy form "in" array to UnsignedS1D "array" and return it.
template <class T>
    static UnsignedS1D initUnsignedSArray( T *in, int size)
{
	UnsignedS1D array(size);
	for (int i = 0; i < size; i++)
	{
		array[i] = (unsigned int)in[i];
	}
	return array;
}

// copy form *int array to IntS1D "array" and return it.
static IntS1D initIntSArray( int *in, int size)
{
	IntS1D array(size);
	for (int i = 0; i < size; i++)
	{
		array[i] = in[i];
	}
	return array;
}

//------------------------------------------------------------------------------
//
// Test for UTL_VP::Reverse function.
// Single site variant
// 
//------------------------------------------------------------------------------
TEST(Reverse_Int_S)
{
	std::cout << "-------\nStarting Reverse_Int_S test\n";
    IntS1D EmptyArray(0);
    IntS1D Array1(8);  // input/output array
    IntS1D AnswerArray;

	// Checking input array size cannot be zero
    VP.Reverse(EmptyArray,1,4);
	// Checking - Inc1,Len must greater than 0
    VP.Reverse(Array1,0,0);
	// Checking - Len must be even number
    VP.Reverse(Array1,1,3);
	// Checking - last index value must be less than size of input array
    // Array1 is increased for correct checking of boundary cobdition  
    Array1.Resize(9);
    VP.Reverse(Array1,1,10);
	// Checking - last index value must be less than size of input array
    // when Incr1 = 2
    Array1.Resize(11);
    VP.Reverse(Array1,2,6);

	Array1 = initIntSArray(reverseArr,8);
	AnswerArray = initIntSArray(reverseAnswerArr,8);
    VP.Reverse(Array1,1,8);
    CHECK_EQUAL(AnswerArray,Array1);

	// Checking integration with Incr1 = 2
	Array1 = initIntSArray(reverseArr,8);
	AnswerArray = initIntSArray(reverseAnswer2Arr,8);
    VP.Reverse(Array1,2,4);
    CHECK_EQUAL(AnswerArray,Array1);
}



TEST(Reverse_Int_M)
{
	std::cout << "-------\nStarting Reverse_Int_M test\n";
    IntM1D EmptyArray(0);
    IntM1D Array1(8);  // input/output array
    IntM1D AnswerArray;

	// Checking input array size cannot be zero
    VP.Reverse(EmptyArray,1,4);
	// Checking - Inc1,Len must greater than 0
    VP.Reverse(Array1,0,0);
	// Checking - Len must be even number
    VP.Reverse(Array1,1,3);
	// Checking - last index value must be less than size of input array
    // Array1 is increased for correct checking of boundary cobdition  
    Array1.Resize(9);
    VP.Reverse(Array1,1,10);
	// Checking - last index value must be less than size of input array
    // when Incr1 = 2
    Array1.Resize(11);
    VP.Reverse(Array1,2,6);

	Array1 = initIntSArray(reverseArr,8);
	AnswerArray = initIntSArray(reverseAnswerArr,8);
    VP.Reverse(Array1,1,8);
    CHECK_EQUAL(AnswerArray,Array1);

	// Checking integration with Incr1 = 2
	Array1 = initIntSArray(reverseArr,8);
	AnswerArray = initIntSArray(reverseAnswer2Arr,8);
    VP.Reverse(Array1,2,4);
    CHECK_EQUAL(AnswerArray,Array1);
}



TEST(Reverse_Unsigned_S)
{
	std::cout << "-------\nStarting Reverse_Unsigned_S test\n";
	UnsignedS1D EmptyArray(0);
	UnsignedS1D Array1(8);  // input/output array
	UnsignedS1D AnswerArray;

	// Checking input array size cannot be zero
    VP.Reverse(EmptyArray,1,4);
	// Checking - Inc1,Len must greater than 0
    VP.Reverse(Array1,0,0);
	// Checking - Len must be even number
    VP.Reverse(Array1,1,3);
	// Checking - last index value must be less than size of input array
    // Array1 is increased for correct checking of boundary cobdition  
    Array1.Resize(9);
    VP.Reverse(Array1,1,10);
	// Checking - last index value must be less than size of input array
    // when Incr1 = 2
    Array1.Resize(11);
    VP.Reverse(Array1,2,6);

	Array1 = initUnsignedSArray(reverseArr,8);
	AnswerArray = initUnsignedSArray(reverseAnswerArr,8);
    VP.Reverse(Array1,1,8);
    CHECK_EQUAL(AnswerArray,Array1);

	// Checking integration with Incr1 = 2
	Array1 = initUnsignedSArray(reverseArr,8);
	AnswerArray = initUnsignedSArray(reverseAnswer2Arr,8);
    VP.Reverse(Array1,2,4);
    CHECK_EQUAL(AnswerArray,Array1);
}

TEST(Reverse_Unsigned_M)
{
	std::cout << "-------\nStarting Reverse_Unsigned_M test\n";
	UnsignedM1D EmptyArray(0);
	UnsignedM1D Array1(8);  // input/output array
	UnsignedM1D AnswerArray;

	// Checking input array size cannot be zero
    VP.Reverse(EmptyArray,1,4);
	// Checking - Inc1,Len must greater than 0
    VP.Reverse(Array1,0,0);
	// Checking - Len must be even number
    VP.Reverse(Array1,1,3);
	// Checking - last index value must be less than size of input array
    // Array1 is increased for correct checking of boundary cobdition  
    Array1.Resize(9);
    VP.Reverse(Array1,1,10);
	// Checking - last index value must be less than size of input array
    // when Incr1 = 2
    Array1.Resize(11);
    VP.Reverse(Array1,2,6);

	Array1 = initUnsignedSArray(reverseArr,8);
	AnswerArray = initUnsignedSArray(reverseAnswerArr,8);
    VP.Reverse(Array1,1,8);
    CHECK_EQUAL(AnswerArray,Array1);

	// Checking integration with Incr1 = 2
	Array1 = initUnsignedSArray(reverseArr,8);
	AnswerArray = initUnsignedSArray(reverseAnswer2Arr,8);
    VP.Reverse(Array1,2,4);
    CHECK_EQUAL(AnswerArray,Array1);
}



TEST(Reverse_Float_S)
{
	std::cout << "-------\nStarting Reverse_Float_S test\n";
	FloatS1D EmptyArray(0);
	FloatS1D Array1(8);  // input/output array
	FloatS1D AnswerArray;

	// Checking input array size cannot be zero
    VP.Reverse(EmptyArray,1,4);
	// Checking - Inc1,Len must greater than 0
    VP.Reverse(Array1,0,0);
	// Checking - Len must be even number
    VP.Reverse(Array1,1,3);
	// Checking - last index value must be less than size of input array
    // Array1 is increased for correct checking of boundary cobdition  
    Array1.Resize(9);
    VP.Reverse(Array1,1,10);
	// Checking - last index value must be less than size of input array
    // when Incr1 = 2
    Array1.Resize(11);
    VP.Reverse(Array1,2,6);

	Array1 = initFloatSArray(reverseArr,8);
	AnswerArray = initFloatSArray(reverseAnswerArr,8);
    VP.Reverse(Array1,1,8);
    CHECK_CLOSE(AnswerArray,Array1,1e-11);

	// Checking integration with Incr1 = 2
	Array1 = initFloatSArray(reverseArr,8);
	AnswerArray = initFloatSArray(reverseAnswer2Arr,8);
    VP.Reverse(Array1,2,4);
    CHECK_CLOSE(AnswerArray,Array1,1e-11);
}

TEST(Reverse_Float_M)
{
	std::cout << "-------\nStarting Reverse_Float_M test\n";
	FloatM1D EmptyArray(0);
	FloatM1D Array1(8);  // input/output array
	FloatM1D AnswerArray;

	// Checking input array size cannot be zero
    VP.Reverse(EmptyArray,1,4);
	// Checking - Inc1,Len must greater than 0
    VP.Reverse(Array1,0,0);
	// Checking - Len must be even number
    VP.Reverse(Array1,1,3);
	// Checking - last index value must be less than size of input array
    // Array1 is increased for correct checking of boundary cobdition  
    Array1.Resize(9);
    VP.Reverse(Array1,1,10);
	// Checking - last index value must be less than size of input array
    // when Incr1 = 2
    Array1.Resize(11);
    VP.Reverse(Array1,2,6);

	Array1 = initFloatSArray(reverseArr,8);
	AnswerArray = initFloatSArray(reverseAnswerArr,8);
    VP.Reverse(Array1,1,8);
    CHECK_CLOSE(AnswerArray,Array1,1e-11);

	// Checking integration with Incr1 = 2
	Array1 = initFloatSArray(reverseArr,8);
	AnswerArray = initFloatSArray(reverseAnswer2Arr,8);
    VP.Reverse(Array1,2,4);
    CHECK_CLOSE(AnswerArray,Array1,1e-11);
}


static FloatS1D getRandomFloatArray(int size)
{
	FloatS1D array(size);
	for (int i = 0; i < size; i++)
		array[i] = ((double)(LTXC::Cosmos::rand_r())/(double)RAND_MAX);
	return array;
}


static IntS1D getRandomIntArray(int size)
{
	IntS1D array(size);
	for (int i = 0; i < size; i++)
		array[i] = LTXC::Cosmos::rand_r();
	return array;
}

static UnsignedS1D getRandomUnsignedArray(int size)
{
	UnsignedS1D array(size);
	for (int i = 0; i < size; i++)
	{
		array[i] = LTXC::Cosmos::rand_r();
		if (i%2)  // change sign for odd  items
			array[i] = -array[i];
	}
	return array;
}

TEST(Move_S)
{
	std::cout << "-------\nStarting Move_S test\n";
	FloatS1D    OutArrayF(ARRAY_SIZE);
	IntS1D      OutArrayInt(ARRAY_SIZE);
	UnsignedS1D OutArrayU(ARRAY_SIZE);
	FloatS1D    emptyArrayF;
	
	// Checking call Move with FloatS parameters   
	FloatS1D InArrayF = getRandomFloatArray(ARRAY_SIZE);  
	// Checking - input array size cannot be zero
    VP.Move(FloatS1D(0),1,OutArrayF,1,6);
	// Checking - output array size cannot be zero
    VP.Move(InArrayF,1,emptyArrayF,1,6);
	// Checking - Inc1,Incr2,Len must greater than 0
    VP.Move(InArrayF,0,OutArrayF,0,0);
	// Checking - last index value must be less than size of input array
    VP.Move(InArrayF,2,OutArrayF,1,6);
	// Checking - last index value must be less than size of output array
    VP.Move(InArrayF,1,OutArrayF,2,6);

    FloatS1D InArrayFCopy = InArrayF;
    //checking with different step Incr1
    for (int incr = 1; incr <= 4 ; incr++)
    {	
    	OutArrayF = 0;
    	int count = (int)(ARRAY_SIZE/(double)incr+0.5);
    	VP.Move(InArrayF,incr,OutArrayF,1,count);
    	for (int j = 0; j < count; j++)
    		CHECK_CLOSE(InArrayF[j*incr],OutArrayF[j],1e-11);
    }
    //checking with different step Incr2
    for (int incr = 1; incr <= 4 ; incr++)
    {	
    	OutArrayF = 0;
    	int count = (int)(ARRAY_SIZE/(double)incr+0.5);
    	VP.Move(InArrayF,1,OutArrayF,incr,count);
    	for (int j = 0; j < count; j++)
    		CHECK_CLOSE(InArrayF[j],OutArrayF[j*incr],1e-11);
    }

    // Checking that input arrray has been not changed after 
    // function's call
     CHECK_CLOSE(InArrayFCopy,InArrayF,1e-11);

    // Checking call Move with IntS parameters

    // Checking input array size cannot be zero
    // All other IntS errors are the same as for calls for FloatS
    // and were checked above  
    VP.Move(IntS1D(0),1,OutArrayInt,1,6);
   
    // Cheking call of Move with using values Incr1 = 1 and Incr2 = 1
    // All other checkings are the same as for call FloatS above
    // because here is used the same template function 
	IntS1D InArrayInt = getRandomIntArray(ARRAY_SIZE);  
    VP.Move(InArrayInt,1,OutArrayInt,1,8);
    CHECK_ARRAY_EQUAL(InArrayInt,OutArrayInt,ARRAY_SIZE);

    // Checking call Move with UnsignedS parameters

    // Checking input array size cannot be zero
    // All other UnsignedS errors are the same as for calls for FloatS
    // and were checked above  
    VP.Move(UnsignedS1D(0),1,OutArrayU,1,6);
   
    // Cheking call of Move with using values Incr1 = 1 and Incr2 = 1
    // All other checkings are the same as for call FloatS above
    // because here is used the same template function 
	UnsignedS1D InArrayU = getRandomUnsignedArray(ARRAY_SIZE);  
    VP.Move(InArrayU,1,OutArrayU,1,8);
    CHECK_ARRAY_EQUAL(InArrayU,OutArrayU,ARRAY_SIZE);
}

TEST(Move_M)
{
	std::cout << "-------\nStarting Move_M test\n";
	FloatM1D    OutArrayF(ARRAY_SIZE);
	IntM1D      OutArrayInt(ARRAY_SIZE);
	UnsignedM1D OutArrayU(ARRAY_SIZE);
	FloatM1D    emptyArray;
	
	// Checking call Move with FloatS parameters   
	FloatM1D InArrayF(ARRAY_SIZE);
	// initiate every site array with different values  
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	InArrayF[*si1] = getRandomFloatArray(ARRAY_SIZE);  
	
    // Checking - input array size cannot be zero
    VP.Move(FloatM1D(0),1,OutArrayF,1,6);

    FloatM1D InArrayFCopy = InArrayF;
    //checking with different step Incr1
    for (int incr = 1; incr <= 4 ; incr++)
    {	
    	OutArrayF = 0;
    	int count = (int)(ARRAY_SIZE/(double)incr+0.5);
    	VP.Move(InArrayF,incr,OutArrayF,1,count);
        for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	  for (int j = 0; j < count; j++)
    		CHECK_CLOSE(InArrayF[*si1][j*incr],OutArrayF[*si1][j],1e-11);
    }
    //checking with different step Incr2
    for (int incr = 1; incr <= 4 ; incr++)
    {	
    	OutArrayF = 0;
    	int count = (int)(ARRAY_SIZE/(double)incr+0.5);
    	VP.Move(InArrayF,1,OutArrayF,incr,count);
        for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        	for (int j = 0; j < count; j++)
        		CHECK_CLOSE(InArrayF[*si1][j],OutArrayF[*si1][j*incr],1e-11);
    }

    // Checking that input arrray has been not changed after 
    // function's call
    CHECK_CLOSE(InArrayFCopy,InArrayF,1e-11);

    // Checking call Move with IntS parameters

    // Checking input array size cannot be zero
    // All other IntS errors are the same as for calls for FloatS
    // and were checked above  
    VP.Move(IntM1D(0),1,OutArrayInt,1,6);
   
    // Cheking call of Move with using values Incr1 = 1 and Incr2 = 1
    // All other checkings are the same as for call FloatM1D above
    // because here is used the same template function 
	IntM1D InArrayInt = getRandomIntArray(ARRAY_SIZE);  
    VP.Move(InArrayInt,1,OutArrayInt,1,8);
    CHECK_ARRAY_EQUAL(InArrayInt,OutArrayInt,ARRAY_SIZE);

    // Checking call Move with UnsignedS parameters

    // Checking input array size cannot be zero
    // All other IntS errors are the same as for calls for FloatS
    // and were checked above  
    VP.Move(UnsignedM1D(0),1,OutArrayU,1,6);
   
    // Cheking call of Move with using values Incr1 = 1 and Incr2 = 1
    // All other checkings are the same as for call FloatM1D above
    // because here is used the same template function 
    UnsignedM1D InArrayU = getRandomUnsignedArray(ARRAY_SIZE);  
    VP.Move(InArrayU,1,OutArrayU,1,8);
    CHECK_ARRAY_EQUAL(InArrayU,OutArrayU,ARRAY_SIZE);
}


TEST(Pick_S)
{
	std::cout << "-------\nStarting Pick_S test\n";
	FloatS1D    OutArrayF(ARRAY_SIZE);
	IntS1D      OutArrayInt(ARRAY_SIZE);
	UnsignedS1D OutArrayU(ARRAY_SIZE);
	FloatS1D    emptyArrayF;
	
	// Checking call Pick with FloatS parameters   
	FloatS1D InArrayF = getRandomFloatArray(ARRAY_SIZE);  
	// Checking - input array size cannot be zero
    VP.Pick(FloatS1D(0),0,1,OutArrayF,0,1,6);
	// Checking - output array size cannot be zero
    VP.Pick(InArrayF,0,1,emptyArrayF,0,1,6);
	// Checking - Inc1,Incr2,Len must greater than 0
    VP.Pick(InArrayF,0,0,OutArrayF,0,0,0);
	// Checking - last index value must be less than size of input array
    VP.Pick(InArrayF,2,1,OutArrayF,0,1,7);
	// Checking - last index value must be less than size of output array
    VP.Pick(InArrayF,0,1,OutArrayF,2,2,5);

    FloatS1D InArrayFCopy = InArrayF;
    //checking with different step Incr1
    for (int incr = 1; incr <= 4 ; incr++)
    {	
    	int count = (int)(ARRAY_SIZE/(double)incr+0.5);
    	int start = incr;
    	OutArrayF = 0;
    	VP.Pick(InArrayF,0,incr,OutArrayF,0,1,count);
    	for (int j = 0; j < count; j++)
    		CHECK_CLOSE(InArrayF[j*incr],OutArrayF[j],1e-11);
    	// Check with different Start2 values
    	OutArrayF = 0;
    	VP.Pick(InArrayF,start,incr,OutArrayF,0,1,count - 1);
    	for (int j = 0; j < count-1; j++)
    		CHECK_CLOSE(InArrayF[j*incr+start],OutArrayF[j],1e-11);
    }
    //checking with different step Incr2
    for (int incr = 1; incr <= 4 ; incr++)
    {	
    	int count = (int)(ARRAY_SIZE/(double)incr+0.5);
    	int start = incr;
    	OutArrayF = 0;
    	VP.Pick(InArrayF,0,1,OutArrayF,0,incr,count);
       	for (int j = 0; j < count; j++)
       		CHECK_CLOSE(InArrayF[j],OutArrayF[j*incr],1e-11);
    	// Check with different Start2 values
    	OutArrayF = 0;
    	VP.Pick(InArrayF,0,1,OutArrayF,start,incr,count-1);
       	for (int j = 0; j < count-1; j++)
       		CHECK_CLOSE(InArrayF[j],OutArrayF[j*incr+start],1e-11);
    }

    // Checking that input arrray has been not changed after 
    // function's call
     CHECK_CLOSE(InArrayFCopy,InArrayF,1e-11);

    // Checking call Pick with IntS parameters

    // Checking input array size cannot be zero
    // All other IntS errors are the same as for calls for FloatS
    // and were checked above  
    VP.Pick(IntS1D(0),0,1,OutArrayInt,0,1,6);
   
    // Cheking call of Pick with using values Incr1 = 1 and Incr2 = 1
    // All other checkings are the same as for call FloatS above
    // because here is used the same template function 
	IntS1D InArrayInt = getRandomIntArray(ARRAY_SIZE);  
    VP.Pick(InArrayInt,0,1,OutArrayInt,0,1,8);
    CHECK_ARRAY_EQUAL(InArrayInt,OutArrayInt,ARRAY_SIZE);

    // Checking call Pick with UnsignedS parameters

    // Checking input array size cannot be zero
    // All other UnsignedS errors are the same as for calls for FloatS
    // and were checked above  
    VP.Pick(UnsignedS1D(0),0,1,OutArrayU,0,1,6);
   
    // Cheking call of Pick with using values Incr1 = 1 and Incr2 = 1
    // All other checkings are the same as for call FloatS above
    // because here is used the same template function 
	UnsignedS1D InArrayU = getRandomUnsignedArray(ARRAY_SIZE);  
    VP.Pick(InArrayU,0,1,OutArrayU,0,1,8);
    CHECK_ARRAY_EQUAL(InArrayU,OutArrayU,ARRAY_SIZE);
}



TEST(Pick_M)
{
	std::cout << "-------\nStarting Pick_M test\n";
	FloatM1D    OutArrayF(ARRAY_SIZE);
	IntM1D      OutArrayInt(ARRAY_SIZE);
	UnsignedM1D OutArrayU(ARRAY_SIZE);
	FloatM1D    emptyArrayF;
	
	// Checking call Pick with FloatM parameters   
	FloatM1D InArrayF(ARRAY_SIZE);
	// initiate every site array with different values  
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	InArrayF[*si1] = getRandomFloatArray(ARRAY_SIZE);  

	// Checking - input array size cannot be zero
    VP.Pick(FloatM1D(0),0,1,OutArrayF,0,1,6);

    FloatM1D InArrayFCopy = InArrayF;
    //checking with different step Incr1
    for (int incr = 1; incr <= 4 ; incr++)
    {	
    	int count = (int)(ARRAY_SIZE/(double)incr+0.5);
    	int start = incr;
    	OutArrayF = 0;
    	VP.Pick(InArrayF,0,incr,OutArrayF,0,1,count);
        for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        	for (int j = 0; j < count; j++)
        		CHECK_CLOSE(InArrayF[*si1][j*incr],OutArrayF[*si1][j],1e-11);
    	// Check with different Start2 values
    	OutArrayF = 0;
    	VP.Pick(InArrayF,start,incr,OutArrayF,0,1,count - 1);
        for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        	for (int j = 0; j < count-1; j++)
        		CHECK_CLOSE(InArrayF[*si1][j*incr+start],OutArrayF[*si1][j],1e-11);
    }
    //checking with different step Incr2
    for (int incr = 1; incr <= 4 ; incr++)
    {	
    	int count = (int)(ARRAY_SIZE/(double)incr+0.5);
    	int start = incr;
    	OutArrayF = 0;
    	VP.Pick(InArrayF,0,1,OutArrayF,0,incr,count);
        for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        	for (int j = 0; j < count; j++)
        		CHECK_CLOSE(InArrayF[*si1][j],OutArrayF[*si1][j*incr],1e-11);
    	// Check with different Start2 values
    	OutArrayF = 0;
    	VP.Pick(InArrayF,0,1,OutArrayF,start,incr,count-1);
        for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        	for (int j = 0; j < count-1; j++)
        		CHECK_CLOSE(InArrayF[*si1][j],OutArrayF[*si1][j*incr+start],1e-11);
    }

    // Checking that input arrray has been not changed after 
    // function's call
     CHECK_CLOSE(InArrayFCopy,InArrayF,1e-11);

     // Checking call Pick with IntM parameters

    // Checking input array size cannot be zero
    // All other IntS errors are the same as for calls for FloatS
    // and were checked above  
    VP.Pick(IntM1D(0),0,1,OutArrayInt,0,1,6);
   
    // Cheking call of Pick with using values Incr1 = 1 and Incr2 = 1
    // All other checkings are the same as for call FloatS above
    // because here is used the same template function 
	IntM1D InArrayInt = getRandomIntArray(ARRAY_SIZE);  
    VP.Pick(InArrayInt,0,1,OutArrayInt,0,1,8);
    CHECK_ARRAY_EQUAL(InArrayInt,OutArrayInt,ARRAY_SIZE);

    // Checking call Pick with UnsignedM parameters

    // Checking input array size cannot be zero
    // All other UnsignedS errors are the same as for calls for FloatS
    // and were checked above  
    VP.Pick(UnsignedM1D(0),0,1,OutArrayU,0,1,6);
   
    // Cheking call of Pick with using values Incr1 = 1 and Incr2 = 1
    // All other checkings are the same as for call FloatS above
    // because here is used the same template function 
	UnsignedM1D InArrayU = getRandomUnsignedArray(ARRAY_SIZE);  
    VP.Pick(InArrayU,0,1,OutArrayU,0,1,8);
    CHECK_ARRAY_EQUAL(InArrayU,OutArrayU,ARRAY_SIZE);
}

TEST(Swap_S)
{
	std::cout << "-------\nStarting Swap_S test\n";
	FloatS1D    OutArrayF(ARRAY_SIZE);
	FloatS1D    InArrayF;
	IntS1D      OutArrayInt(ARRAY_SIZE);
	IntS1D      InArrayInt;
	UnsignedS1D OutArrayU(ARRAY_SIZE);
	UnsignedS1D InArrayU;
	FloatS1D    emptyArrayF;
	IntS1D      emptyArrayInt;
	UnsignedS1D emptyArrayU;
	
	// Checking call Swap with FloatS parameters   
	InArrayF = getRandomFloatArray(ARRAY_SIZE);  
	// Checking - input array size cannot be zero
    VP.Swap(emptyArrayF,1,OutArrayF,1,ARRAY_SIZE);
	// Checking - output array size cannot be zero
    VP.Swap(InArrayF,1,emptyArrayF,1,ARRAY_SIZE);
	// Checking - Inc1,Incr2,Len must greater than 0
    VP.Swap(InArrayF,0,OutArrayF,0,0);
	// Checking - last index value must be less than size of input array
    VP.Swap(InArrayF,2,OutArrayF,1,ARRAY_SIZE);
	// Checking - last index value must be less than size of output array
    VP.Swap(InArrayF,1,OutArrayF,2,ARRAY_SIZE);

    FloatS1D InArrayCopyF;
    FloatS1D OutArrayCopyF;
	InArrayCopyF = getRandomFloatArray(ARRAY_SIZE); 
    OutArrayCopyF = getRandomFloatArray(ARRAY_SIZE);  
    //checking with different step Incr1
    for (int incr = 1; incr <= 4 ; incr++)
    {	
    	InArrayF = InArrayCopyF;
        OutArrayF = OutArrayCopyF;
        OutArrayF[0] = OutArrayF[0];
        InArrayF[0] = InArrayF[0];
    	int count = (int)(ARRAY_SIZE/(double)incr+0.5);
    	VP.Swap(InArrayF,incr,OutArrayF,1,count);
    	for (int j = 0; j < count; j++)
    	{
    		CHECK_CLOSE(InArrayF[j*incr],OutArrayCopyF[j],1e-11);
    		CHECK_CLOSE(InArrayCopyF[j*incr],OutArrayF[j],1e-11);
    	}
    }
    //checking with different step Incr2
    for (int incr = 1; incr <= 4 ; incr++)
    {	
    	InArrayF = InArrayCopyF;
        OutArrayF = OutArrayCopyF;
        OutArrayF[0] = OutArrayF[0];
        InArrayF[0] = InArrayF[0];
    	int count = (int)(ARRAY_SIZE/(double)incr+0.5);
    	VP.Swap(InArrayF,1,OutArrayF,incr,count);
    	for (int j = 0; j < count; j++)
    	{	
    		CHECK_CLOSE(InArrayF[j],OutArrayCopyF[j*incr],1e-11);
    		CHECK_CLOSE(InArrayCopyF[j],OutArrayF[j*incr],1e-11);
    	}	
    }


    // Checking call Swap with IntS parameters

    // Checking input array size cannot be zero
    // All other IntS errors are the same as for calls for FloatS
    // and were checked above  
    VP.Swap(emptyArrayInt,1,OutArrayInt,1,6);
   
    // Cheking call of Swap with using values Incr1 = 1 and Incr2 = 1
    // All other checkings are the same as for call FloatS above
    // because here is used the same template function 
	InArrayInt = getRandomIntArray(ARRAY_SIZE);
	OutArrayInt = getRandomIntArray(ARRAY_SIZE);
	IntS1D InArrayCopyInt = InArrayInt;
	IntS1D OutArrayCopyInt = OutArrayInt;
	InArrayInt[0] = InArrayInt[0];
	OutArrayInt[0] = OutArrayInt[0];
    VP.Swap(InArrayInt,1,OutArrayInt,1,8);
    CHECK_ARRAY_EQUAL(InArrayInt,OutArrayCopyInt,ARRAY_SIZE);
    CHECK_ARRAY_EQUAL(InArrayCopyInt,OutArrayInt,ARRAY_SIZE);

    // Checking call Swap with UnsignedS parameters

    // Checking input array size cannot be zero
    // All other UnsignedS errors are the same as for calls for FloatS
    // and were checked above  
    VP.Swap(emptyArrayU,1,OutArrayU,1,6);
   
    // Cheking call of Swap with using values Incr1 = 1 and Incr2 = 1
    // All other checkings are the same as for call FloatS above
    // because here is used the same template function 
	InArrayU = getRandomUnsignedArray(ARRAY_SIZE);  
	OutArrayU = getRandomIntArray(ARRAY_SIZE);
	UnsignedS1D InArrayCopyU = InArrayU;
	UnsignedS1D OutArrayCopyU = OutArrayU;
	InArrayU[0] = InArrayU[0];
	OutArrayU[0] = OutArrayU[0];
    VP.Swap(InArrayU,1,OutArrayU,1,8);
    CHECK_ARRAY_EQUAL(InArrayU,OutArrayCopyU,ARRAY_SIZE);
    CHECK_ARRAY_EQUAL(InArrayCopyU,OutArrayU,ARRAY_SIZE);
} 



TEST(Swap_M)
{
	std::cout << "-------\nStarting Swap_M test\n";
	FloatM1D    OutArrayF(ARRAY_SIZE);
	FloatM1D    InArrayF(ARRAY_SIZE);
	IntM1D      OutArrayInt(ARRAY_SIZE);
	IntM1D      InArrayInt;
	UnsignedM1D OutArrayU(ARRAY_SIZE);
	UnsignedM1D InArrayU;
	FloatM1D    emptyArrayF;
	IntM1D      emptyArrayInt;
	UnsignedM1D  emptyArrayU;
	
	// Checking call Swap with FloatS parameters   
	// Checking - input array size cannot be zero
    VP.Swap(emptyArrayF,1,OutArrayF,1,ARRAY_SIZE);


    FloatM1D InArrayCopyF(ARRAY_SIZE);
    FloatM1D OutArrayCopyF(ARRAY_SIZE);
	// initiate every site array with different values  
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {	
    	InArrayF[*si1] = getRandomFloatArray(ARRAY_SIZE); 
    	OutArrayF[*si1] = getRandomFloatArray(ARRAY_SIZE);
    }	
    //checking with different step Incr1
    for (int incr = 1; incr <= 1 ; incr++)
    {	
      	InArrayCopyF = InArrayF;
        OutArrayCopyF = OutArrayF;
    	int count = (int)(ARRAY_SIZE/(double)incr+0.5);
    	VP.Swap(InArrayF,incr,OutArrayF,1,count);
        for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        	for (int j = 0; j < count; j++)
        	{
        		CHECK_CLOSE(InArrayF[*si1][j*incr],OutArrayCopyF[*si1][j],1e-11);
        		CHECK_CLOSE(InArrayCopyF[*si1][j*incr],OutArrayF[*si1][j],1e-11);
        	}
    }
    //checking with different step Incr2
    for (int incr = 1; incr <= 4 ; incr++)
    {	
       	InArrayCopyF = InArrayF;
        OutArrayCopyF = OutArrayF;
    	int count = (int)(ARRAY_SIZE/(double)incr+0.5);
    	VP.Swap(InArrayF,1,OutArrayF,incr,count);
        for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        	for (int j = 0; j < count; j++)
        	{	
        		CHECK_CLOSE(InArrayF[*si1][j],OutArrayCopyF[*si1][j*incr],1e-11);
        		CHECK_CLOSE(InArrayCopyF[*si1][j],OutArrayF[*si1][j*incr],1e-11);
        	}	
    }


    // Checking call Swap with IntS parameters

    // Checking input array size cannot be zero
    // All other IntS errors are the same as for calls for FloatS
    // and were checked above  
    VP.Swap(emptyArrayInt,1,OutArrayInt,1,6);
   
    // Cheking call of Swap with using values Incr1 = 1 and Incr2 = 1
    // All other checkings are the same as for call FloatS above
    // because here is used the same template function 
	InArrayInt = getRandomIntArray(ARRAY_SIZE);
	OutArrayInt = getRandomIntArray(ARRAY_SIZE);
	IntM1D InArrayCopyInt = InArrayInt;
	IntM1D OutArrayCopyInt = OutArrayInt;
    VP.Swap(InArrayInt,1,OutArrayInt,1,8);
    CHECK_ARRAY_EQUAL(InArrayInt,OutArrayCopyInt,ARRAY_SIZE);
    CHECK_ARRAY_EQUAL(InArrayCopyInt,OutArrayInt,ARRAY_SIZE);

    // Checking call Swap with UnsignedS parameters

    // Checking input array size cannot be zero
    // All other UnsignedS errors are the same as for calls for FloatS
    // and were checked above  
    VP.Swap(emptyArrayU,1,OutArrayU,1,6);
   
    // Cheking call of Swap with using values Incr1 = 1 and Incr2 = 1
    // All other checkings are the same as for call FloatS above
    // because here is used the same template function 
	InArrayU = getRandomUnsignedArray(ARRAY_SIZE);  
	OutArrayU = getRandomIntArray(ARRAY_SIZE);
	UnsignedM1D InArrayCopyU = InArrayU;
	UnsignedM1D OutArrayCopyU = OutArrayU;
    VP.Swap(InArrayU,1,OutArrayU,1,8);
    CHECK_ARRAY_EQUAL(InArrayU,OutArrayCopyU,ARRAY_SIZE);
    CHECK_ARRAY_EQUAL(InArrayCopyU,OutArrayU,ARRAY_SIZE);
} 




static void fill_array_d(FloatS1D& array, double value, double val_inc, int len, int inc, int start)
{
    for (int i = start; i < len;  i += inc)
    {	
        array[i] = value;
        value  += val_inc;
    }    
}

static void fill_array_i(IntS1D& array, int value, int val_inc, int len, int inc, int start)
{
    for (int i = start; i < len;  i += inc)
    {	
        array[i] = value;
        value  += val_inc;
    }    
}

static void fill_array_u(UnsignedS1D& array, int value, int val_inc, int len, int inc, int start)
{
    for (int i = start; i < len;  i += inc)
    {	
        array[i] = value;
        value  += val_inc;
    }    
}


static double rampAnsw[]  =  {1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0};
static double rampAnswIncr2[] = {1.0, 0.0, 2.0, 0.0, 3.0, 0.0, 4.0, 0.0, 5.0, 0.0};
static double rampAnswGain2[]  =  {1.0, 3.0, 5.0, 7.0, 9.0, 11.0, 13.0, 15.0, 17.0, 19.0};
static double rampAnswGain2Incr2[] = {1.0, 0.0, 3.0, 0.0, 5.0, 0.0, 7.0, 0.0, 9.0, 0.0};

// Testing vector processing function - GenerateRamp with FloatS/M parameters 
// Single site and multi site versions
TEST(VP_GenerateRamp_Float)
{
    FloatS1D array1(10);
    FloatS1D answer(10);
    FloatM1D AnswerM(10);
    FloatS1D emptyArray;
    
    std::cout << "-------\nStarting VP_GenerateRamp_Float test\n";

    double offset = 1.0, gain = 1.0;
    int  inc1;

    // Checking call with wrong parameters
    // Parameters Incr1,Len when is zero
    VP.GenerateRamp(offset,gain,array1,0,0);
    // When arrays are empty
    VP.GenerateRamp(offset,gain,emptyArray,1,10);
    // Checking - Lastindex values must be less than sizes of arrays
    VP.GenerateRamp(offset,gain,array1,2,6);
    
    // Cheking single site call
    offset =  1.0;
    gain = 1.0;

    // Check with with incr1 = 1;
    inc1   = 1;
    answer = initFloatSArray( rampAnsw, 10);

    array1 = 0.0;
    // Cheking with Offset = 1, Gain = 1
    VP.GenerateRamp(offset,gain,array1,inc1,10); 
    CHECK_ARRAY_CLOSE(answer,array1,10,faultE);        

    // Cheking with Offset = 1, Gain = 2
    answer = initFloatSArray( rampAnswGain2, 10);
    array1 = 0.0;
    VP.GenerateRamp(offset,2,array1,inc1,10);
    CHECK_ARRAY_CLOSE(answer,array1,10,faultE);        

    //  Check with incr1 = 2
    inc1 = 2;
    answer = initFloatSArray( rampAnswIncr2, 10);;
    //  Check with Offset = 1, Gain = 1;
    array1 = 0.0;
    VP.GenerateRamp(offset,gain,array1,inc1,5);
    CHECK_ARRAY_CLOSE(answer,array1,10,faultE);        

    // Cheking with Offset = 1, Gain = 2
    answer = initFloatSArray( rampAnswGain2Incr2, 10);
    array1 = 0.0;
    VP.GenerateRamp(offset,2,array1,inc1,5);
    CHECK_ARRAY_CLOSE(answer,array1,10,faultE);        

    // Cheking multy site call
    FloatM1D array1M(10,0);

    // Checking call with wrong parameters
    // Checking - Lastindex values must be less than sizes of arrays
    VP.GenerateRamp(FloatM(offset),gain,array1M,2,6);

    AnswerM = initFloatSArray( rampAnsw, 10);
    
    array1M = 0.0;
    VP.GenerateRamp(offset,gain,array1M,1,10);
    
    for (SiteIter si = ActiveSites.Begin();!si.End(); ++si)
    {
        CHECK_ARRAY_CLOSE(AnswerM[*si], array1M[*si],10,faultE );
    }
}

static int irampAnsw[]  =  {-5, -4, -3, -2, -1, 0, 1, 2, 3, 4};
static int irampAnswIncr2[] = {-5, 0, -4, 0, -3, 0, -2, 0, -1, 0};
static int irampAnswGain2[]  =  {-5, -3, -1, 1, 3, 5, 7, 9, 11, 13};
static int irampAnswGain2Incr2[] = {-5, 0, -3, 0, -1, 0, 1, 0, 3, 0};

// Testing vector processing function - GenerateRamp with IntS/M parameters 
// Single site and multi site versions
TEST(VP_GenerateRamp_Int)
{
    IntS1D array1(10);
    IntS1D answer(10);
    IntM1D AnswerM(10);
    IntS1D emptyArray;
    
    std::cout << "-------\nStarting VP_GenerateRamp_Int test\n";
    
    int offset = 1, gain = 1;
    int  inc1;
    
    // Checking call with wrong parameters
    // Parameters Incr1,Len when is zero
    VP.GenerateRamp(offset,gain,array1,0,0);
    // When arrays are empty
    VP.GenerateRamp(offset,gain,emptyArray,1,10);
    // Checking - Lastindex values must be less than sizes of arrays
    VP.GenerateRamp(offset,gain,array1,2,6);
    
    // Cheking single site call
    offset =  -5;
    gain = 1;
    
    // Check with with incr1 = 1;
    inc1   = 1;
    answer = initIntSArray( irampAnsw, 10);
    
    array1 = 0;
    // Cheking with Offset = -5, Gain = 1
    VP.GenerateRamp(offset,gain,array1,inc1,10); 
    CHECK_ARRAY_CLOSE(answer,array1,10,faultE);        
    
    // Cheking with Offset = 1, Gain = 2
    answer = initIntSArray( irampAnswGain2, 10);
    array1 = 0;
    VP.GenerateRamp(offset,2,array1,inc1,10);
    CHECK_ARRAY_CLOSE(answer,array1,10,faultE);        
    
    //  Check with incr1 = 2
    inc1 = 2;
    answer = initIntSArray( irampAnswIncr2, 10);;
    //  Check with Offset = 1, Gain = 1;
    array1 = 0;
    VP.GenerateRamp(offset,gain,array1,inc1,5);
    CHECK_ARRAY_CLOSE(answer,array1,10,faultE);        
    
    // Cheking with Offset = 1, Gain = 2
    answer = initIntSArray( irampAnswGain2Incr2, 10);
    array1 = 0;
    VP.GenerateRamp(offset,2,array1,inc1,5);
    CHECK_ARRAY_CLOSE(answer,array1,10,faultE);        
    
    // Cheking multy site call
    IntM1D array1M(10,0);
    
    // Checking call with wrong parameters
    // Checking - Lastindex values must be less than sizes of arrays
    VP.GenerateRamp(IntM(offset),gain,array1M,2,6);
    
    AnswerM = initIntSArray( irampAnsw, 10);
    
    array1M = 0;
    VP.GenerateRamp(offset,gain,array1M,1,10);
    
    for (SiteIter si = ActiveSites.Begin();!si.End(); ++si)
    {
    	CHECK_ARRAY_CLOSE(AnswerM[*si], array1M[*si],10,faultE );
    }
}

// Testing vector processing function - GenerateRamp with UnsignedS/M parameters 
// Single site and multi site versions
TEST(VP_GenerateRamp_Unsigned)
{
    UnsignedS1D array1(10);
    UnsignedS1D answer(10);
    UnsignedM1D AnswerM(10);
    UnsignedS1D emptyArray;
    
    std::cout << "-------\nStarting VP_GenerateRamp_Unsigned test\n";
    
    unsigned int offset = 1, gain = 1;
    int  inc1;
    
    // Checking call with wrong parameters
    // Parameters Incr1,Len when is zero
    VP.GenerateRamp(offset,gain,array1,0,0);
    // When arrays are empty
    VP.GenerateRamp(offset,gain,emptyArray,1,10);
    // Checking - Lastindex values must be less than sizes of arrays
    VP.GenerateRamp(offset,gain,array1,2,6);
    
    // Cheking single site call
    offset =  1;
    gain = 1;
    
    // Check with with incr1 = 1;
    inc1   = 1;
    answer = initUnsignedSArray( rampAnsw, 10);
    
    array1 = 0;
    // Cheking with Offset = 1, Gain = 1
    VP.GenerateRamp(offset,gain,array1,inc1,10); 
    CHECK_ARRAY_CLOSE(answer,array1,10,faultE);        
    
    // Cheking with Offset = 1, Gain = 2
    answer = initUnsignedSArray( rampAnswGain2, 10);
    array1 = 0;
    VP.GenerateRamp(offset,2,array1,inc1,10);
    CHECK_ARRAY_CLOSE(answer,array1,10,faultE);        
    
    //  Check with incr1 = 2
    inc1 = 2;
    answer = initUnsignedSArray( rampAnswIncr2, 10);;
    //  Check with Offset = 1, Gain = 1;
    array1 = 0;
    VP.GenerateRamp(offset,gain,array1,inc1,5);
    CHECK_ARRAY_CLOSE(answer,array1,10,faultE);        
    
    // Cheking with Offset = 1, Gain = 2
    answer = initUnsignedSArray( rampAnswGain2Incr2, 10);
    array1 = 0;
    VP.GenerateRamp(offset,2,array1,inc1,5);
    CHECK_ARRAY_CLOSE(answer,array1,10,faultE);        
    
    // Cheking multy site call
    UnsignedM1D array1M(10,0);
    
    // Checking call with wrong parameters
    // Checking - Lastindex values must be less than sizes of arrays
    VP.GenerateRamp(UnsignedM(offset),gain,array1M,2,6);
    
    AnswerM = initUnsignedSArray( rampAnsw, 10);
    
    array1M = 0;
    VP.GenerateRamp(offset,gain,array1M,1,10);
    
    for (SiteIter si = ActiveSites.Begin();!si.End(); ++si)
    {
    	CHECK_ARRAY_CLOSE(AnswerM[*si], array1M[*si],10,faultE );
    }
}


// Testing vector processing function - Set with FloatS parameters 
// Single site and multi site versions
TEST(VP_Set_FloatS)
{
	FloatS1D array1(40);
    FloatS1D answer(40);
    FloatM1D AnswerM(40);
    FloatS1D emptyArray;

	std::cout << "-------\nStarting VP_Set_FloatS test\n";

    double value = 1.0;
    int  inc1;

    // Checking call with wrong parameters
    // Parameters Incr1,Incr2,Incr3,Incr4,Len when is zero
    VP.Set(value,array1,0,0);
    // When arrays are empty
    VP.Set(value,emptyArray,1,40);
    // Checking - Lastindex values must be less than sizes of arrays
    VP.Set(value,array1,2,21);
    
    // Cheking single site call
    value =  123.456; 

    // Check with with incr1 = 1;
    inc1   = 1;
    answer     =   123.456;
      
    array1 = 0.0;
    VP.Set(value,array1,inc1,40);
    CHECK_ARRAY_CLOSE(answer,array1,40,faultE);        
    
   // Check with incr1 = 5;
    inc1 = 5;
    answer = 0;
    fill_array_d(answer, value, 0, 40, 5, 0);    

    array1 = 0.0;
    VP.Set(value,array1,inc1,8);
    CHECK_ARRAY_CLOSE(answer,array1,40,faultE);        

    // Cheking multy site call
    FloatM1D array1M(40);

    // Checking call with wrong parameters
    // Checking - Lastindex values must be less than sizes of arrays
    VP.Set(value,array1M,2,21);

    FloatM ValueM     =   123.456;
    ValueM[SITE_2] =  -ValueM[SITE_2];
    AnswerM = ValueM;
    
    array1M = 0;
    VP.Set(ValueM,array1M,1,40);
    
    for (SiteIter si = ActiveSites.Begin();!si.End(); ++si)
	{
    	CHECK_ARRAY_CLOSE(AnswerM[*si], array1M[*si],40,faultE );
	}
}


// Testing vector processing function - Set with IntS parameters 
// Single site and multi site versions
TEST(VP_Set_IntS)
{
	IntS1D array1(40);
    IntS1D answer(40);
    IntS1D emptyArray;
    IntM1D AnswerM(40);

	std::cout << "-------\nStarting VP_Set_IntS test\n";

    int value = 1;
    int  inc1;

    // Checking call with wrong parameters
    // Parameters Incr1,Incr2,Incr3,Incr4,Len when is zero
    VP.Set(value,array1,0,0);
    // When arrays are empty
    VP.Set(value,emptyArray,1,40);
    // Checking - Lastindex values must be less than sizes of arrays
    VP.Set(value,array1,2,21);
    
    // Cheking single site call
    value =  123; 

    // Check with with incr1 = 1;
    inc1   = 1;
    answer     =   123;
      
    array1 = 0;
    VP.Set(value,array1,inc1,40);
    CHECK_ARRAY_EQUAL(answer,array1,40);        
    
   // Check with with incr1 = 5;
    inc1 = 5;
    answer = 0;
    fill_array_i(answer, value, 0, 40, 5, 0);    

    array1 = 0;
    VP.Set(value,array1,inc1,8);
    CHECK_ARRAY_EQUAL(answer,array1,40);        

    // Cheking multy site call
    IntM1D array1M(40);

    // Checking call with wrong parameters
    // Checking - Lastindex values must be less than sizes of arrays
    VP.Set(value,array1M,2,21);

    IntM ValueM     =   123;
    ValueM[SITE_2] =  -ValueM[SITE_2];
    AnswerM = ValueM;
    
    array1M = 0;
    VP.Set(ValueM,array1M,1,40);
    
    for (SiteIter si = ActiveSites.Begin();!si.End(); ++si)
	{
    	CHECK_ARRAY_EQUAL(AnswerM[*si], array1M[*si],40);
	}
}


// Testing vector processing function - Set with UnsignedS parameters 
// Single site and multi site versions
TEST(VP_Set_UnsignedS)
{
	UnsignedS1D array1(40);
	UnsignedS1D answer(40);
	UnsignedS1D emptyArray;
	UnsignedM1D AnswerM(40);

	std::cout << "-------\nStarting VP_Set_UnsignedS test\n";

    unsigned int value = 1;
    int  inc1;

    // Checking call with wrong parameters
    // Parameters Incr1,Incr2,Incr3,Incr4,Len when is zero
    VP.Set(value,array1,0,0);
    // When arrays are empty
    VP.Set(value,emptyArray,1,40);
    // Checking - Lastindex values must be less than sizes of arrays
    VP.Set(value,array1,2,21);
    
    // Cheking single site call
    value =  123; 

    // Check with with incr1 = 1;
    inc1   = 1;
    answer     =   123;
      
    array1 = 0;
    VP.Set(value,array1,inc1,40);
    CHECK_ARRAY_EQUAL(answer,array1,40);        
    
   // Check with with incr1 = 5;
    inc1 = 5;
    answer = 0;
    fill_array_u(answer, value, 0, 40, 5, 0);    

    array1 = 0;
    VP.Set(value,array1,inc1,8);
    CHECK_ARRAY_EQUAL(answer,array1,40);        

    // Cheking multy site call
    UnsignedM1D array1M(40);

    // Checking call with wrong parameters
    // Checking - Lastindex values must be less than sizes of arrays
    VP.Set(value,array1M,2,21);

    UnsignedM ValueM     =   123;
    ValueM[SITE_2] =  456;
    AnswerM = ValueM;
    
    array1M = 0;
    VP.Set(ValueM,array1M,1,40);
    
    for (SiteIter si = ActiveSites.Begin();!si.End(); ++si)
	{
    	CHECK_ARRAY_EQUAL(AnswerM[*si], array1M[*si],40);
	}
}


TEST(PickElements_S)
{
	std::cout << "-------\nStarting PickElements_S test\n";
	int arrSize = ARRAY_SIZE*5;
	FloatS1D    OutArrayF(arrSize);
	IntS1D      OutArrayInt(arrSize);
	UnsignedS1D OutArrayU(arrSize);
	FloatS1D    emptyArrayF;

	// Checking call PickElements with FloatS parameters   
	FloatS1D InArrayF = getRandomFloatArray(arrSize);  
	// Checking - input array size cannot be zero
    VP.PickElements(FloatS1D(0),0,1,0,OutArrayF,0,1,arrSize);
	// Checking - output array size cannot be zero
    VP.PickElements(InArrayF,0,1,0,emptyArrayF,0,1,arrSize);
	// Checking - Len must greater than 0
    VP.PickElements(InArrayF,0,0,0,OutArrayF,0,0,0);
	// Checking - Start1 index must be less of Array1 size
    VP.PickElements(InArrayF,arrSize,1,5,OutArrayF,0,1,arrSize);
	// Checking - WrapAt index must be less of Array1 size
    VP.PickElements(InArrayF,0,1,arrSize,OutArrayF,0,1,arrSize);
    // Checking - Array2 size must be greater of Last index
    VP.PickElements(InArrayF,0,1,5,OutArrayF,1,1,arrSize);
    // Checking - Last index: Start2 + (Len-1)*Incr2 has negative value
    VP.PickElements(InArrayF,0,1,5,OutArrayF,0,-1,arrSize);
    FloatS1D InArrayFCopy = InArrayF;
    // Incr1=Incr2 = 1;
    // if wrapAt = arrSize-1, then copied whole InArrayF to OutArrayF
    // if wrapAt = 0 then copied InArrayF[0] to OutArrayF
	for (int wrapAt = 0; wrapAt < arrSize; wrapAt++)
	{	
		OutArrayF = 0;
		VP.PickElements(InArrayF,0,1,wrapAt,OutArrayF,0,1,arrSize);
    	for ( int j = 0, k = 0; j < arrSize; j++)
    	{	
		    CHECK_CLOSE(InArrayF[k],OutArrayF[j],1e-11);
		    k++;
    		if (k >= wrapAt ) k %= (wrapAt+1);
     	}
	}
    //checking with different step Incr1
    int incr = 1;
    while ( incr <= 5)
    {	
    	if (incr == 3) incr = 4; // skip value 3, arrSize is 40, and it is not devided to 3
    	int count = arrSize/incr;
    	int wrapAt = incr*2;
    	OutArrayF = 0;
    	VP.PickElements(InArrayF,0,incr,wrapAt,OutArrayF,0,1,count);
    	for (int j = 0,k = 0; j < count; j++)
    	{	
    		CHECK_CLOSE(InArrayF[k],OutArrayF[j],1e-11);
    		k += incr;
    		if (k >= wrapAt ) k %= (wrapAt+1);
    	}
        
    	// Check with different Start1 values
    	int start = incr;
    	wrapAt = incr*3;
    	OutArrayF = 0;
    	VP.PickElements(InArrayF,start,incr,wrapAt,OutArrayF,0,1,count);
    	for (int j = 0,k = start; j < count; j++)
    	{	
    		CHECK_CLOSE(InArrayF[k],OutArrayF[j],1e-11);
    		k += incr;
    		if (k >= wrapAt ) k %= (wrapAt+1);
    	}
    	incr++;
    }
    //checking with different step Incr2
    incr = 1;
    while ( incr <= 5)
    {	
    	if (incr == 3) incr = 4; // skip value 3, arrSize is 40, and it is not devided to 3
    	int count = arrSize/incr;
    	int wrapAt = incr*2;
    	OutArrayF = 0;
    	VP.PickElements(InArrayF,0,1,wrapAt,OutArrayF,0,incr,count);
    	for (int j = 0,k = 0; j < count; j++)
    	{	
    		CHECK_CLOSE(InArrayF[k],OutArrayF[j*incr],1e-11);
    		k ++;
    		if (k >= wrapAt ) k %= (wrapAt+1);
    	}
    	// Check with different Start2 values
    	int start = incr;
    	wrapAt = incr*3;
    	OutArrayF = 0;
    	VP.PickElements(InArrayF,0,1,wrapAt,OutArrayF,start,incr,count-1);
    	for (int j = 0,k = 0; j < count-1; j++)
    	{	
    		CHECK_CLOSE(InArrayF[k],OutArrayF[j*incr+start],1e-11);
    		k++;
    		if (k >= wrapAt ) k %= (wrapAt+1);
    	}
    	incr++;
    }
    // Checking that input arrray has been not changed after 
    // function's call
     CHECK_CLOSE(InArrayFCopy,InArrayF,1e-11);

     // reverse copy - two halfs of input array  
     VP.PickElements(InArrayF,19, -1, 39, OutArrayF, 0, 1, 40);
     for (int j = 0,k = 19; j < arrSize; j++)
     {	
         CHECK_CLOSE(InArrayF[k],OutArrayF[j],1e-11);
         k--;
         if (k < 0)
             k  =  k % (39+1) + (39+1);
     }
     
     UnsignedS WrapAt = 5;
    // Checking call PickElements with IntS parameters

    // Checking input array size cannot be zero
    // All other IntS errors are the same as for calls for FloatS
    // and were checked above  
    VP.PickElements(IntS1D(0),0,1,WrapAt,OutArrayInt,0,1,arrSize);
   
    // Cheking call of PickElemets with using values Incr1 = 1 and Incr2 = 1, WrapAt = 5
    // All other checkings are the same as for call FloatS above
    // because here is used the same template function 
	IntS1D InArrayInt = getRandomIntArray(arrSize);  
    VP.PickElements(InArrayInt,0,1,WrapAt,OutArrayInt,0,1,arrSize);
	for (int j = 0,k = 0; j < arrSize; j++)
	{	
		CHECK_EQUAL(InArrayInt[k],OutArrayInt[j]);
		k ++;
		if (k >= WrapAt ) k %= (WrapAt+1);
	}

    // Checking call PickElements with UnsignedS parameters
    // Checking input array size cannot be zero
    // All other UnsignedS errors are the same as for calls for FloatS
    // and were checked above  
    VP.PickElements(UnsignedS1D(0),0,1,WrapAt,OutArrayU,0,1,arrSize);
   
    // Cheking call of PickElements with using values Incr1 = 1 and Incr2 = 1, WrapAt = 5
    // All other checkings are the same as for call FloatS above
    // because here is used the same template function 
	UnsignedS1D InArrayU = getRandomUnsignedArray(arrSize);  
    VP.PickElements(InArrayU,0,1,WrapAt,OutArrayU,0,1,arrSize);
	for (int j = 0,k = 0; j < arrSize; j++)
	{	
		CHECK_EQUAL(InArrayU[k],OutArrayU[j]);
		k ++;
		if (k >= WrapAt ) k %= (WrapAt+1);
	}
    
    
}


TEST(PickElements_M)
{
	std::cout << "-------\nStarting PickElements_M test\n";
	int arrSize = ARRAY_SIZE*5;
	FloatM1D    OutArrayF(arrSize);
	IntM1D      OutArrayInt(arrSize);
	UnsignedM1D OutArrayU(arrSize);
	FloatM1D    emptyArrayF;
	
	// Checking call PickElements with FloatS parameters   
	FloatM1D InArrayF(arrSize);
	// initiate every site array with different values  
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	InArrayF[*si1] = getRandomFloatArray(arrSize);  

	// Checking - input array size cannot be zero
    VP.PickElements(FloatM1D(0),0,1,5,OutArrayF,0,1,6);

    FloatM1D InArrayFCopy = InArrayF;
    // if wrapAt = arrSize-1, then copied whole InArrayF to OutArrayF
    // if wrapAt = 0 then copied InArrayF[0] to OutArrayF
	for (int i = 0; i < arrSize; i++)
	{	
		OutArrayF = 0;
		int  wrapAt = i;
		VP.PickElements(InArrayF,0,1,wrapAt,OutArrayF,0,1,arrSize);
        for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        	for ( int j = 0, k = 0; j < arrSize; j++)
        	{	
        		CHECK_CLOSE(InArrayF[*si1][k],OutArrayF[*si1][j],1e-11);
        		k++;
        		if (k >= wrapAt ) k %= (wrapAt+1);
        	}
	}
    //checking with different step Incr1
    int incr = 1;
    while ( incr <= 5)
    {	
    	if (incr == 3) incr = 4; // skip value 3, arrSize is 40, and it is not devided to 3
    	int count = arrSize/incr;
    	int wrapAt = incr*2;
    	OutArrayF = 0;
    	VP.PickElements(InArrayF,0,incr,wrapAt,OutArrayF,0,1,count);
        for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        	for (int j = 0,k = 0; j < count; j++)
        	{	
        		CHECK_CLOSE(InArrayF[*si1][k],OutArrayF[*si1][j],1e-11);
        		k += incr;
        		if (k >= wrapAt ) k %= (wrapAt+1);
        	}
    	// Check with different Start1 values
    	int start = incr;
    	wrapAt = incr*3;
    	OutArrayF = 0;
    	VP.PickElements(InArrayF,start,incr,wrapAt,OutArrayF,0,1,count);
        for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        	for (int j = 0,k = start; j < count-1; j++)
        	{	
        		CHECK_CLOSE(InArrayF[*si1][k],OutArrayF[*si1][j],1e-11);
        		k += incr;
        		if (k >= wrapAt ) k %= (wrapAt+1);
        	}
    	incr++;
    }
    //checking with different step Incr2
    incr = 1;
    while ( incr <= 5)
    {	
    	if (incr == 3) incr = 4; // skip value 3, arrSize is 40, and it is not devided to 3
    	int count = arrSize/incr;
    	int wrapAt = incr*2;
    	OutArrayF = 0;
    	VP.PickElements(InArrayF,0,1,wrapAt,OutArrayF,0,incr,count);
        for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        	for (int j = 0,k = 0; j < count; j++)
        	{	
        		CHECK_CLOSE(InArrayF[*si1][k],OutArrayF[*si1][j*incr],1e-11);
        		k ++;
        		if (k >= wrapAt ) k %= (wrapAt+1);
        	}
    	// Check with different Start2 values
    	int start = incr;
    	wrapAt = incr*3;
    	OutArrayF = 0;
    	VP.PickElements(InArrayF,0,1,wrapAt,OutArrayF,start,incr,count-1);
        for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        	for (int j = 0,k = 0; j < count-1; j++)
        	{	
        		CHECK_CLOSE(InArrayF[*si1][k],OutArrayF[*si1][j*incr+start],1e-11);
        		k++;
        		if (k >= wrapAt ) k %= (wrapAt+1);
        	}
    	incr++;
    }

    // Checking that input arrray has been not changed after 
    // function's call
     CHECK_CLOSE(InArrayFCopy,InArrayF,1e-11);

     UnsignedS WrapAt = 5;
    // Checking call PickElements with IntM parameters

    // Checking input array size cannot be zero
    // All other IntS errors are the same as for calls for FloatS
    // and were checked above  
    VP.PickElements(IntM1D(0),0,1,WrapAt,OutArrayInt,0,1,arrSize);
   
    // Cheking call of PickElements with using values Incr1 = 1 and Incr2 = 1
    // All other checkings are the same as for call FloatS above
    // because here is used the same template function 
	IntM1D InArrayInt = getRandomIntArray(arrSize);  
    VP.PickElements(InArrayInt,0,1,WrapAt,OutArrayInt,0,1,arrSize);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (int j = 0,k = 0; j < arrSize; j++)
    	{	
    		CHECK_EQUAL(InArrayInt[*si1][k],OutArrayInt[*si1][j]);
    		k ++;
    		if (k >= WrapAt ) k %= (WrapAt+1);
    	}

    // Checking call PickElements with UnsignedM parameters

    // Checking input array size cannot be zero
    // All other UnsignedS errors are the same as for calls for FloatS
    // and were checked above  
    VP.PickElements(UnsignedM1D(0),0,1,WrapAt,OutArrayU,0,1,arrSize);
   
    // Cheking call of PickElements with using values Incr1 = 1 and Incr2 = 1
    // All other checkings are the same as for call FloatS above
    // because here is used the same template function 
	UnsignedM1D InArrayU = getRandomUnsignedArray(arrSize);  
    VP.PickElements(InArrayU,0,1,WrapAt,OutArrayU,0,1,arrSize);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (int j = 0,k = 0; j < arrSize; j++)
    	{	
    		CHECK_EQUAL(InArrayU[*si1][k],OutArrayU[*si1][j]);
    		k ++;
    		if (k >= WrapAt ) k %= (WrapAt+1);
    	}
}


TEST(PickSegments_S)
{
	std::cout << "-------\nStarting PickSegments_S test\n";
	const int arrSize = 42;
	const int segLen = 8;
	const int segNum = 4;
	const int segSpace1 = 3;
	const int segSpace2 = 2;
	const int start1 = 1;
	const int start2 = 2;
    int loc1,loc2;
	FloatS1D    OutArrayF(arrSize);
	IntS1D      OutArrayInt(arrSize);
	UnsignedS1D OutArrayU(arrSize);
	FloatS1D    emptyArrayF;
	
	// Checking call PickSegments with FloatS parameters   
	FloatS1D InArrayF = getRandomFloatArray(arrSize);  
	// Checking - input array size cannot be zero
    VP.PickSegments(FloatS1D(0),0,segLen,segSpace1,OutArrayF,0,2,segNum);
	// Checking - output array size cannot be zero
    VP.PickSegments(InArrayF,0,segLen,segSpace1,emptyArrayF,0,segSpace2,segNum);
	// Checking - segLen,segNum must greater than 0
    VP.PickSegments(InArrayF,0,0,segSpace1,OutArrayF,0,segSpace2,0);
	// Checking - last index value must be less than size of Array1
    // Last index =  start1 + segLen*segNum + segSpace1 * (segNum-1) -1
    VP.PickSegments(InArrayF,2,segLen,segSpace1,OutArrayF,0,segSpace2,segNum);
	// Checking - last index value must be less than size of Array2
    // Last indexe =  start2 + segLen*segNum + segSpace2 * (segNum-1) -1
    VP.PickSegments(InArrayF,0,segLen,segSpace1,OutArrayF,5,segSpace2,segNum);

    // Cheking call of function for FloatS1D arrays
    FloatS1D InArrayFCopy = InArrayF;
    OutArrayF = 0;
    VP.PickSegments(InArrayF,start1,segLen,segSpace1,OutArrayF,start2,segSpace2,segNum);
    loc1 = start1,loc2 = start2;
	for (unsigned int i = 0; i < segNum; i++)	
	{    
	    for (unsigned int j = 0; j < segLen; j++,loc1++,loc2++)
    		CHECK_CLOSE(InArrayF[loc1],OutArrayF[loc2],1e-11);
	    // checking that elements in segments spacing2 were not changed
	    for (unsigned int j = 0; j < segSpace2; j++,loc2++)
    		CHECK_CLOSE(0.0,OutArrayF[loc2],1e-11);
	    loc1  += segSpace1;
   }    

    // Checking that input arrray has been not changed after 
    // function's call
     CHECK_ARRAY_CLOSE(InArrayFCopy,InArrayF,arrSize,1e-11);

    // Checking call PickSegments with IntS parameters

    // Checking input array size cannot be zero
    // All other IntS errors are the same as for calls for FloatS
    // and were checked above  
    VP.PickSegments(IntS1D(0),0,segLen,segSpace1,OutArrayInt,0,2,segNum);
   
	IntS1D InArrayInt = getRandomIntArray(arrSize);  
    OutArrayInt = 0;
    VP.PickSegments(InArrayInt,start1,segLen,segSpace1,OutArrayInt,start2,segSpace2,segNum);
    loc1 = start1,loc2 = start2;
	for (unsigned int i = 0; i < segNum; i++)	
	{    
	    for (unsigned int j = 0; j < segLen; j++,loc1++,loc2++)
	    	CHECK_EQUAL(InArrayInt[loc1],OutArrayInt[loc2]);
	    for (unsigned int j = 0; j < segSpace2; j++,loc2++)
	    	CHECK_EQUAL(0,OutArrayInt[loc2]);
	    loc1  += segSpace1;
   }    

	// Checking call PickSegments with UnsignedS parameters
    // Checking input array size cannot be zero
    // All other UnsignedS errors are the same as for calls for FloatS
    // and were checked above  
    VP.PickSegments(UnsignedS1D(0),0,segLen,segSpace1,OutArrayInt,0,2,segNum);
   
	UnsignedS1D InArrayU = getRandomUnsignedArray(arrSize);  
    OutArrayU = 0;
    VP.PickSegments(InArrayU,start1,segLen,segSpace1,OutArrayU,start2,segSpace2,segNum);
    loc1 = start1,loc2 = start2;
	for (unsigned int i = 0; i < segNum; i++)	
	{    
	    for (unsigned int j = 0; j < segLen; j++,loc1++,loc2++)
	    	CHECK_EQUAL(InArrayU[loc1],OutArrayU[loc2]);
	    for (unsigned int j = 0; j < segSpace2; j++,loc2++)
	    	CHECK_EQUAL(0,OutArrayU[loc2]);
	    loc1  += segSpace1;
   }    
}


TEST(PickSegments_M)
{
	std::cout << "-------\nStarting PickSegments_M test\n";
	const int arrSize = 42;
	const int segLen = 8;
	const int segNum = 4;
	const int segSpace1 = 3;
	const int segSpace2 = 2;
	const int start1 = 1;
	const int start2 = 2;
    int loc1,loc2;
	FloatM1D    OutArrayF(arrSize);
	IntM1D      OutArrayInt(arrSize);
	UnsignedM1D OutArrayU(arrSize);
	FloatM1D    emptyArrayF;
	
	// Checking call PickSegments with FloatS parameters   
	FloatM1D InArrayF(arrSize);
	// initiate every site array with different values  
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	InArrayF[*si1] = getRandomFloatArray(arrSize);  

    // Checking - input array size cannot be zero
    VP.PickSegments(FloatM1D(0),0,segLen,segSpace1,OutArrayF,0,2,segNum);
	// Checking - output array size cannot be zero
    VP.PickSegments(InArrayF,0,segLen,segSpace1,emptyArrayF,0,segSpace2,segNum);
	// Checking - segLen,segNum must greater than 0
    VP.PickSegments(InArrayF,0,0,segSpace1,OutArrayF,0,segSpace1,0);
	// Checking - last index value must be less than size of Array1
    // Last index =  start1 + segLen*segNum + segSpace1 * (segNum-1) -1
    VP.PickSegments(InArrayF,2,segLen,segSpace1,OutArrayF,0,segSpace2,segNum);
	// Checking - last index value must be less than size of Array2
    // Last index =  start2 + segLen*segNum + segSpace2 * (segNum-1) - 1
    VP.PickSegments(InArrayF,0,segLen,segSpace1,OutArrayF,5,segSpace2,segNum);

    // Cheking call of function for FloatS1D arrays
    FloatM1D InArrayFCopy = InArrayF;
    OutArrayF = 0;
    VP.PickSegments(InArrayF,start1,segLen,segSpace1,OutArrayF,start2,segSpace2,segNum);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {	
	    loc1 = start1,loc2 = start2;
    	for (unsigned int i = 0; i < segNum; i++)	
    	{    
    		for (unsigned int j = 0; j < segLen; j++,loc1++,loc2++)
    			CHECK_CLOSE(InArrayF[*si1][loc1],OutArrayF[*si1][loc2],1e-11);
    		// checking that elements in segments spacing2 were not changed
    		for (unsigned int j = 0; j < segSpace2; j++,loc2++)
    			CHECK_CLOSE(0.0,OutArrayF[*si1][loc2],1e-11);
    		loc1  += segSpace1;
    	}    
    }
    // Checking that input arrray has been not changed after 
    // function's call
     CHECK_ARRAY_CLOSE(InArrayFCopy,InArrayF,arrSize,1e-11);
     
    // Checking call PickSegments with IntM parameters

    // Checking input array size cannot be zero
    // All other IntS errors are the same as for calls for FloatS
    // and were checked above  
    VP.PickSegments(IntM1D(0),0,segLen,segSpace1,OutArrayInt,0,2,segNum);
   
	IntM1D InArrayInt = getRandomIntArray(arrSize);  
    OutArrayInt = 0;
    VP.PickSegments(InArrayInt,start1,segLen,segSpace1,OutArrayInt,start2,segSpace2,segNum);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {	
    	loc1 = start1,loc2 = start2;
    	for (unsigned int i = 0; i < segNum; i++)	
    	{    
    		for (unsigned int j = 0; j < segLen; j++,loc1++,loc2++)
    			CHECK_EQUAL(InArrayInt[*si1][loc1],OutArrayInt[*si1][loc2]);
    		for (unsigned int j = 0; j < segSpace2; j++,loc2++)
    			CHECK_EQUAL(0,OutArrayInt[*si1][loc2]);
    		loc1  += segSpace1;
    	}    
    }
	// Checking call PickSegments with UnsignedM parameters
    // Checking input array size cannot be zero
    // All other UnsignedS errors are the same as for calls for FloatS
    // and were checked above  
    VP.PickSegments(UnsignedM1D(0),0,segLen,segSpace1,OutArrayInt,0,2,segNum);
   
	UnsignedM1D InArrayU = getRandomUnsignedArray(arrSize);  
    OutArrayU = 0;
    VP.PickSegments(InArrayU,start1,segLen,segSpace1,OutArrayU,start2,segSpace2,segNum);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {	
	    loc1 = start1,loc2 = start2;
	    for (unsigned int i = 0; i < segNum; i++)	
	    {    
	    	for (unsigned int j = 0; j < segLen; j++,loc1++,loc2++)
	    		CHECK_EQUAL(InArrayU[*si1][loc1],OutArrayU[*si1][loc2]);
	    	for (unsigned int j = 0; j < segSpace2; j++,loc2++)
	    		CHECK_EQUAL(0,OutArrayU[*si1][loc2]);
	    	loc1  += segSpace1;
	    }
    } 
       
}


TEST(ExpandSegments_S)
{
	std::cout << "-------\nStarting ExpandSegments_S test\n";
	const int arrSize = 42;
	const int segLen = 8;
	const int segNum = 4;
	const int incr1 = 3;
	const int segSpace = 2;
	const int start1 = 3;
	const int start2 = 2;
    int loc1,loc2;
	FloatS1D    OutArrayF(arrSize);
	IntS1D      OutArrayInt(arrSize);
	UnsignedS1D OutArrayU(arrSize);
	FloatS1D    emptyArrayF;
	
	// Checking call ExpandSegments with FloatS parameters   
	FloatS1D InArrayF = getRandomFloatArray(arrSize);  
	// Checking - input array size cannot be zero
    VP.ExpandSegments(FloatS1D(0),0,incr1,OutArrayF,0,segLen,segSpace,segNum);
	// Checking - output array size cannot be zero
    VP.ExpandSegments(InArrayF,0,incr1,emptyArrayF,0,segLen,segSpace,segNum);
	// Checking - incr1,segLen,segNum must greater than 0
    VP.ExpandSegments(InArrayF,0,0,OutArrayF,0,0,segSpace,0);
	// Checking - last index value must be less than size of Array1
    // Last index =  start1 + (segNum-1)*incr1
    VP.ExpandSegments(InArrayF,33,incr1,OutArrayF,start2,segLen,segSpace,segNum);
	// Checking - last index value must be less than size of Array2
    // Last index =  start2 + segLen*segNum + segSpace*(segNum-1) - 1
    VP.ExpandSegments(InArrayF,0,incr1,OutArrayF,start2+3,segLen,segSpace,segNum);

    // Cheking call of function for FloatS1D arrays
    FloatS1D InArrayFCopy = InArrayF;
    OutArrayF = 0;
    VP.ExpandSegments(InArrayF,start1,incr1,OutArrayF,start2,segLen,segSpace,segNum);
    
   	loc1 = start1,loc2 = start2;
   	for (unsigned int i = 0; i < segNum; i++, loc1+=incr1)	
   	{    
   		for (unsigned int j = 0; j < segLen; j++,loc2++)
   			CHECK_CLOSE(InArrayF[loc1],OutArrayF[loc2],1e-11);
   		// checking that elements in segments spacing were not changed
   		for (unsigned int j = 0; j < segSpace; j++,loc2++)
   			CHECK_CLOSE(0.0,OutArrayF[loc2],1e-11);
   	}

    // Checking that input arrray has been not changed after 
    // function's call
     CHECK_ARRAY_CLOSE(InArrayFCopy,InArrayF,arrSize,1e-11);

    // Checking call ExpandSegments with IntS parameters

    // Checking input array size cannot be zero
    // All other IntS errors are the same as for calls for FloatS
    // and were checked above  
    VP.ExpandSegments(IntS1D(0),start1,incr1,OutArrayInt,start2,segLen,segSpace,segNum);
   
	IntS1D InArrayInt = getRandomIntArray(arrSize);  
    OutArrayInt = 0;
    VP.ExpandSegments(InArrayInt,start1,incr1,OutArrayInt,start2,segLen,segSpace,segNum);
   	loc1 = start1,loc2 = start2;
   	for (unsigned int i = 0; i < segNum; i++, loc1+=incr1)	
   	{    
   		for (unsigned int j = 0; j < segLen; j++,loc2++)
   			CHECK_EQUAL(InArrayInt[loc1],OutArrayInt[loc2]);
   		for (unsigned int j = 0; j < segSpace; j++,loc2++)
   			CHECK_EQUAL(0,OutArrayInt[loc2]);
   	}    
	// Checking call ExpandSegments with UnsignedS parameters
    // Checking input array size cannot be zero
    // All other UnsignedS errors are the same as for calls for FloatS
    // and were checked above  
    VP.ExpandSegments(UnsignedS1D(0),start1,incr1,OutArrayInt,start2,segLen,segSpace,segNum);
   
	UnsignedS1D InArrayU = getRandomUnsignedArray(arrSize);  
    OutArrayU = 0;
    VP.ExpandSegments(InArrayU,start1,incr1,OutArrayU,start2,segLen,segSpace,segNum);
   	loc1 = start1,loc2 = start2;
   	for (unsigned int i = 0; i < segNum; i++, loc1+=incr1)	
   	{    
   		for (unsigned int j = 0; j < segLen; j++,loc2++)
   			CHECK_EQUAL(InArrayU[loc1],OutArrayU[loc2]);
   		for (unsigned int j = 0; j < segSpace; j++,loc2++)
   			CHECK_EQUAL(0,OutArrayU[loc2]);
   	}
}


TEST(ExpandSegments_M)
{
	std::cout << "-------\nStarting ExpandSegments_M test\n";
	const int arrSize = 42;
	const int segLen = 8;
	const int segNum = 4;
	const int incr1 = 3;
	const int segSpace = 2;
	const int start1 = 3;
	const int start2 = 2;
    int loc1,loc2;
	FloatM1D    OutArrayF(arrSize);
	IntM1D      OutArrayInt(arrSize);
	UnsignedM1D OutArrayU(arrSize);
	FloatM1D    emptyArrayF;
	
	// Checking call ExpandSegments with FloatM parameters   
	FloatM1D InArrayF(arrSize);
	// initiate every site array with different values  
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	InArrayF[*si1] = getRandomFloatArray(arrSize);  

    // Checking - input array size cannot be zero
    VP.ExpandSegments(FloatM1D(0),0,incr1,OutArrayF,0,segLen,segSpace,segNum);
	// Checking - output array size cannot be zero
    VP.ExpandSegments(InArrayF,0,incr1,emptyArrayF,0,segLen,segSpace,segNum);
	// Checking - incr1,segLen,segNum must greater than 0
    VP.ExpandSegments(InArrayF,0,0,OutArrayF,0,0,segSpace,0);
	// Checking - last index value must be less than size of Array1
    // Last index =  start1 + (segNum-1)*incr1
    VP.ExpandSegments(InArrayF,33,incr1,OutArrayF,start2,segLen,segSpace,segNum);
	// Checking - last index value must be less than size of Array2
    // Last index =  start2 + segLen*segNum + segSpace*(segNum-1) - 1
    VP.ExpandSegments(InArrayF,0,incr1,OutArrayF,start2+3,segLen,segSpace,segNum);

    // Cheking call of function for FloatM1D arrays
    FloatM1D InArrayFCopy = InArrayF;
    OutArrayF = 0;
    VP.ExpandSegments(InArrayF,start1,incr1,OutArrayF,start2,segLen,segSpace,segNum);
    
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {	
    	loc1 = start1,loc2 = start2;
    	for (unsigned int i = 0; i < segNum; i++, loc1+=incr1)	
    	{    
    		for (unsigned int j = 0; j < segLen; j++,loc2++)
    			CHECK_CLOSE(InArrayF[*si1][loc1],OutArrayF[*si1][loc2],1e-11);
    		// checking that elements in segments spacing were not changed
    		for (unsigned int j = 0; j < segSpace; j++,loc2++)
    			CHECK_CLOSE(0.0,OutArrayF[*si1][loc2],1e-11);
    	}    
    }
    // Checking that input arrray has been not changed after 
    // function's call
     CHECK_ARRAY_CLOSE(InArrayFCopy,InArrayF,arrSize,1e-11);

    // Checking call ExpandSegments with IntM parameters

    // Checking input array size cannot be zero
    // All other IntS errors are the same as for calls for FloatS
    // and were checked above  
    VP.ExpandSegments(IntM1D(0),start1,incr1,OutArrayInt,start2,segLen,segSpace,segNum);
   
	IntM1D InArrayInt = getRandomIntArray(arrSize);  
    OutArrayInt = 0;
    VP.ExpandSegments(InArrayInt,start1,incr1,OutArrayInt,start2,segLen,segSpace,segNum);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {	
    	loc1 = start1,loc2 = start2;
    	for (unsigned int i = 0; i < segNum; i++, loc1+=incr1)	
    	{    
    		for (unsigned int j = 0; j < segLen; j++,loc2++)
    			CHECK_EQUAL(InArrayInt[*si1][loc1],OutArrayInt[*si1][loc2]);
    		for (unsigned int j = 0; j < segSpace; j++,loc2++)
    			CHECK_EQUAL(0,OutArrayInt[*si1][loc2]);
    	}    
    }
	// Checking call ExpandSegments with UnsignedM parameters
    // Checking input array size cannot be zero
    // All other UnsignedS errors are the same as for calls for FloatS
    // and were checked above  
    VP.ExpandSegments(UnsignedM1D(0),start1,incr1,OutArrayInt,start2,segLen,segSpace,segNum);
   
	UnsignedM1D InArrayU = getRandomUnsignedArray(arrSize);  
    OutArrayU = 0;
    VP.ExpandSegments(InArrayU,start1,incr1,OutArrayU,start2,segLen,segSpace,segNum);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {	
    	loc1 = start1,loc2 = start2;
    	for (unsigned int i = 0; i < segNum; i++, loc1+=incr1)	
    	{    
    		for (unsigned int j = 0; j < segLen; j++,loc2++)
    			CHECK_EQUAL(InArrayU[*si1][loc1],OutArrayU[*si1][loc2]);
    		for (unsigned int j = 0; j < segSpace; j++,loc2++)
    			CHECK_EQUAL(0,OutArrayU[*si1][loc2]);
    	}
    }	
}


// Testing vector processing function - Histogram 
// Single site and multi site versions for Float type parameters

TEST(VP_Histogram_Float)
{
	int length  = 30;
    FloatS1D InpArr(length);
    FloatS1D Result(length);
    FloatS1D Answer(length);
	FloatS1D emptyArrayF;
    FloatM1D InpArrM(length);
    FloatM1D ResultM(length);
    FloatM1D AnswerM(length);
	std::cout << "-------\nStarting VP_Histogram_Float test\n";

	FloatS Max = 10;
	FloatS Min = -10;

	FloatM MaxM = 10;
	FloatM MinM = -10;

    // Checking - input array size cannot be zero
    VP.Histogram(Max,Min,FloatS1D(0),1,Result,length,length);
    // Checking - output array size cannot be zero
    VP.Histogram(Max,Min,InpArr,1,emptyArrayF,length,length);
	// Checking - Incr1,BinCount,Len must greater of 0
    VP.Histogram(Max,Min,InpArr,0,Result,0,0);
	// Checking - last index value must be less than size of Array1
    // Last index =  (Len-1)*Incr1
    VP.Histogram(Max,Min,InpArr,1,Result,30,31);
	// Checking - Array2 size must be greater or equal to BinCount value
    VP.Histogram(Max,Min,InpArr,1,Result,31,30);
	// Checking - Max value must be greater of Min value
    VP.Histogram(Max,10,InpArr,1,Result,30,30);

    // Multi site - Checking input array size cannot be zero
    // All other parameters are the same as for calls for FloatS
    // and were checked above  
    VP.Histogram(MaxM,MinM,FloatM1D(0),1,ResultM,length,length);
	// Checking - Max value must be greater of Min value
    MinM[SITE_2] = 10;
    VP.Histogram(MaxM,MinM,InpArrM,1,ResultM,30,30);
    // restorring MinM values
    MinM = -10;
    
	Answer[ 0] = 6.00;  
	Answer[ 1] = 1.00; 
	Answer[ 2] = 0.00;  
	Answer[ 3] = 1.00;  
	Answer[ 4] = 1.00;  
	Answer[ 5] = 0.00;  
	Answer[ 6] = 1.00; 
	Answer[ 7] = 1.00; 
	Answer[ 8] = 0.00; 
	Answer[ 9] = 1.00; 
    Answer[10] = 1.00; 
    Answer[11] = 0.00; 
    Answer[12] = 1.00; 
    Answer[13] = 1.00; 
    Answer[14] = 0.00; 
    Answer[15] = 1.00;
    Answer[16] = 1.00;
    Answer[17] = 0.00; 
    Answer[18] = 1.00; 
    Answer[19] = 1.00; 
    Answer[20] = 0.00;
    Answer[21] = 1.00;
    Answer[22] = 1.00;
    Answer[23] = 0.00;
    Answer[24] = 1.00;
    Answer[25] = 1.00;
    Answer[26] = 0.00;
    Answer[27] = 1.00;
    Answer[28] = 1.00;
    Answer[29] = 5.00;	
    AnswerM = Answer;
    
    double step   =   1.0;
    double value  = -15.0;
    InpArr  =   0.0;
	fill_array_d(InpArr, value, step, length, 1, 0);    
	InpArrM = InpArr;

	UnsignedS Incr1   = 1;
	Result = 0;
	VP.Histogram(Max,Min, InpArr,Incr1,Result,30,length);
	CHECK_ARRAY_CLOSE(Answer, Result, length, faultE );

	ResultM = 0;
	VP.Histogram(MaxM,MinM, InpArrM,Incr1,ResultM,30,length);
	CHECK_ARRAY_CLOSE(AnswerM, ResultM, length, faultE );
	
	// checking with incr1 = 5
    Incr1   = 5;

    Answer     =  0.0;
	Answer[ 0] =  2.00;    
	Answer[ 7] =  1.000;  
	Answer[15] = 25.00; 
	Answer[22] =  1.00;
	Answer[29] =  1.00;
    AnswerM = Answer;

    FloatS1D InpArrBig (length*5,0);
	FloatM1D InpArrBigM (length*5,0);
	fill_array_d(InpArrBig, value, step, length, 1, 0);    
	InpArrBigM = InpArrBig;
	
	Result = 0;
	VP.Histogram(Max,Min,InpArrBig,Incr1,Result,30,length);
	CHECK_ARRAY_CLOSE(Answer, Result, length, faultE );

	ResultM = 0;
	VP.Histogram(MaxM,MinM, InpArrBig,Incr1,ResultM,30,length);
	CHECK_ARRAY_CLOSE(AnswerM, ResultM, length, faultE );
}


// Testing vector processing function - Histogram 
// Single site and multi site versions for Int type parameters

TEST(VP_Histogram_Int)
{
	int length  = 30;
    IntS1D InpArr(length);
    IntS1D Result(length);
    IntS1D Answer(length);
	IntS1D emptyArrayF;
    IntM1D InpArrM(length);
    IntM1D ResultM(length);
    IntM1D AnswerM(length);
	std::cout << "-------\nStarting VP_Histogram_Int test\n";

	IntS Max = 10;
	IntS Min = -10;

	IntM MaxM = 10;
	IntM MinM = -10;

    // Checking - input array size cannot be zero
    VP.Histogram(Max,Min,IntS1D(0),1,Result,length,length);
    // Checking - output array size cannot be zero
    VP.Histogram(Max,Min,InpArr,1,emptyArrayF,length,length);
	// Checking - Incr1,BinCount,Len must greater of 0
    VP.Histogram(Max,Min,InpArr,0,Result,0,0);
	// Checking - last index value must be less than size of Array1
    // Last index =  (Len-1)*Incr1
    VP.Histogram(Max,Min,InpArr,1,Result,30,31);
	// Checking - Array2 size must be greater or equal to BinCount value
    VP.Histogram(Max,Min,InpArr,1,Result,31,30);
	// Checking - Max value must be greater of Min value
    VP.Histogram(Max,10,InpArr,1,Result,30,30);

    // Multi site - Checking input array size cannot be zero
    // All other parameters are the same as for calls for IntS
    // and were checked above  
    VP.Histogram(MaxM,MinM,IntM1D(0),1,ResultM,length,length);
	// Checking - Max value must be greater of Min value
    MinM[SITE_2] = 10;
    VP.Histogram(MaxM,MinM,InpArrM,1,ResultM,30,30);
    // restorring MinM values
    MinM = -10;
    
	Answer[ 0] = 6;  
	Answer[ 1] = 1; 
	Answer[ 2] = 1;  
	Answer[ 3] = 1;  
	Answer[ 4] = 1;  
	Answer[ 5] = 1;  
	Answer[ 6] = 1; 
	Answer[ 7] = 1; 
	Answer[ 8] = 1; 
	Answer[ 9] = 1; 
    Answer[10] = 1; 
    Answer[11] = 1; 
    Answer[12] = 1; 
    Answer[13] = 1; 
    Answer[14] = 1; 
    Answer[15] = 1;
    Answer[16] = 1;
    Answer[17] = 1; 
    Answer[18] = 1; 
    Answer[19] = 1; 
    Answer[20] = 0;
    Answer[21] = 0;
    Answer[22] = 0;
    Answer[23] = 0;
    Answer[24] = 0;
    Answer[25] = 0;
    Answer[26] = 0;
    Answer[27] = 0;
    Answer[28] = 0;
    Answer[29] = 5;	
    AnswerM = Answer;
    
    int step   =   1;
    int value  =  -15;
    InpArr  =   0;
	fill_array_i(InpArr, value, step, length, 1, 0);    
	InpArrM = InpArr;

	UnsignedS Incr1   = 1;
	Result = 0;
	VP.Histogram(Max,Min, InpArr,Incr1,Result,30,length);
	CHECK_ARRAY_EQUAL(Answer, Result, length);

	ResultM = 0;
	VP.Histogram(MaxM,MinM, InpArrM,Incr1,ResultM,30,length);
	CHECK_ARRAY_EQUAL(AnswerM, ResultM, length);
	
	// checking with incr1 = 5
    Incr1   = 5;

    Answer     =  0;
	Answer[ 0] =  2;    
	Answer[ 5] =  1;  
	Answer[10] = 25; 
	Answer[15] =  1;
	Answer[29] =  1;
    AnswerM = Answer;

    IntS1D InpArrBig (length*5,0);
	IntM1D InpArrBigM (length*5,0);
	fill_array_i(InpArrBig, value, step, length, 1, 0);    
	InpArrBigM = InpArrBig;
	
	Result = 0;
	VP.Histogram(Max,Min,InpArrBig,Incr1,Result,30,length);
	CHECK_ARRAY_EQUAL(Answer, Result, length);

	ResultM = 0;
	VP.Histogram(MaxM,MinM, InpArrBig,Incr1,ResultM,30,length);
	CHECK_ARRAY_EQUAL(AnswerM, ResultM, length);
}

// Testing vector processing function - Histogram 
// Single site and multi site versions for Unsigned type parameters

TEST(VP_Histogram_Unsigned)
{
	int length  = 30;
    UnsignedS1D InpArr(length);
    UnsignedS1D Result(length);
    UnsignedS1D Answer(length);
	UnsignedS1D emptyArrayF;
    UnsignedM1D InpArrM(length);
    UnsignedM1D ResultM(length);
    UnsignedM1D AnswerM(length);
	std::cout << "-------\nStarting VP_Histogram_Unsigned test\n";

	UnsignedS Max = 20;
	UnsignedS Min = 10;

	UnsignedM MaxM = 20;
	UnsignedM MinM = 10;

    // Checking - input array size cannot be zero
    VP.Histogram(Max,Min,UnsignedS1D(0),1,Result,length,length);
    // Checking - output array size cannot be zero
    VP.Histogram(Max,Min,InpArr,1,emptyArrayF,length,length);
	// Checking - Incr1,BinCount,Len must greater of 0
    VP.Histogram(Max,Min,InpArr,0,Result,0,0);
	// Checking - last index value must be less than size of Array1
    // Last index =  (Len-1)*Incr1
    VP.Histogram(Max,Min,InpArr,1,Result,30,31);
	// Checking - Array2 size must be greater or equal to BinCount value
    VP.Histogram(Max,Min,InpArr,1,Result,31,30);
	// Checking - Max value must be greater of Min value
    VP.Histogram(Max,20,InpArr,1,Result,30,30);

    // Multi site - Checking input array size cannot be zero
    // All other parameters are the same as for calls for UnsignedS
    // and were checked above  
    VP.Histogram(MaxM,MinM,UnsignedM1D(0),1,ResultM,length,length);
	// Checking - Max value must be greater of Min value
    MinM[SITE_2] = 20;
    VP.Histogram(MaxM,MinM,InpArrM,1,ResultM,30,30);
    // restorring MinM values
    MinM = 10;
    
	Answer[ 0] = 1;  
	Answer[ 1] = 0; 
	Answer[ 2] = 0;  
	Answer[ 3] = 1;  
	Answer[ 4] = 0;  
	Answer[ 5] = 0;  
	Answer[ 6] = 1; 
	Answer[ 7] = 0; 
	Answer[ 8] = 0; 
	Answer[ 9] = 1; 
    Answer[10] = 0; 
    Answer[11] = 0; 
    Answer[12] = 1; 
    Answer[13] = 0; 
    Answer[14] = 0; 
    Answer[15] = 1;
    Answer[16] = 0;
    Answer[17] = 0; 
    Answer[18] = 1; 
    Answer[19] = 0; 
    Answer[20] = 0;
    Answer[21] = 1;
    Answer[22] = 0;
    Answer[23] = 0;
    Answer[24] = 1;
    Answer[25] = 0;
    Answer[26] = 0;
    Answer[27] = 1;
    Answer[28] = 0;
    Answer[29] = 20;	
    AnswerM = Answer;
    
    unsigned int step   =   1;
    unsigned int value  = 10;
    InpArr  =   0;
	fill_array_u(InpArr, value, step, length, 1, 0);    
	InpArrM = InpArr;

	UnsignedS Incr1   = 1;
	Result = 0;
	VP.Histogram(Max,Min, InpArr,Incr1,Result,30,length);
	CHECK_ARRAY_EQUAL(Answer, Result, length);

	ResultM = 0;
	VP.Histogram(MaxM,MinM, InpArrM,Incr1,ResultM,30,length);
	CHECK_ARRAY_EQUAL(AnswerM, ResultM, length);
	
	// checking with incr1 = 5
    Incr1   = 5;

    Answer     =  0;
	Answer[ 0] =  25;    
	Answer[15] =  1;
	Answer[29] =  4;
    AnswerM = Answer;

    UnsignedS1D InpArrBig (length*5,0);
	UnsignedM1D InpArrBigM (length*5,0);
	fill_array_u(InpArrBig, value, step, length, 1, 0);    
	InpArrBigM = InpArrBig;
	
	Result = 0;
	VP.Histogram(Max,Min,InpArrBig,Incr1,Result,30,length);
	CHECK_ARRAY_EQUAL(Answer, Result, length);

	ResultM = 0;
	VP.Histogram(MaxM,MinM, InpArrBig,Incr1,ResultM,30,length);
	CHECK_ARRAY_EQUAL(AnswerM, ResultM, length);
}


//    FloatS1D InArrayFE(42,0);
//    FloatS1D OutArrayFE(42,0);
//    CHECK_ARRAY_CLOSE(InArrayF,InArrayFE,42,1e-11);
//    CHECK_ARRAY_CLOSE(OutArrayF,OutArrayFE,42,1e-11);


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
