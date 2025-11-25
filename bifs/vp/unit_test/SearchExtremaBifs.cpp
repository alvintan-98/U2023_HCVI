#include "BaseObjSupport.h"
#include "Unison.h"
#include "unit_test/LtxSutMacros.h"
#include <math.h>

using namespace std;


// Tests the Max function for single-site
TEST(VpMax_UnsignedS)
{
	UnsignedS1D Array1(10);
	Array1[0] = 4;
	Array1[1] = 66;
	Array1[2] = 133;
	Array1[3] = 1;
	Array1[4] = 76;
	Array1[5] = 6677;
	Array1[6] = 77;
	Array1[7] = 88;
	Array1[8] = 888;
	Array1[9] = 7;

	const UnsignedS Incr1 = 2;
	UnsignedS iscl1 = VP.Max(Array1, Incr1, 5);
	CHECK_EQUAL(888, iscl1);

	iscl1 = VP.Max(Array1, 1, 10);
	CHECK_EQUAL(6677, iscl1);

	Array1.Resize(0);
	iscl1 = VP.Max(Array1, 1, 10);
}

// Tests the Max function for multi-site
TEST(VpMax_UnsignedM)
{
	UnsignedM1D Array1(10);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		Array1[*si][0] = 4;
		Array1[*si][1] = 66;
		Array1[*si][2] = 133;
		Array1[*si][3] = 1;
		Array1[*si][4] = 76;
		Array1[*si][5] = 6677;
		Array1[*si][6] = 77;
		Array1[*si][7] = 88;
		Array1[*si][8] = 888;
		Array1[*si][9] = 7;
	}
	const UnsignedS Incr1 = 2;
	UnsignedM iscl1 = VP.Max(Array1, Incr1, 5);
	CHECK_EQUAL(888, iscl1);

	iscl1 = VP.Max(Array1, 1, 10);
	CHECK_EQUAL(6677, iscl1);

	Array1.Resize(0);
	iscl1 = VP.Max(Array1, 1, 10);
}

// Tests the Max function for single-site
TEST(VpMax_IntS)
{
	IntS1D Array1(10);
	Array1[0] = 4;
	Array1[1] = 66;
	Array1[2] = 133;
	Array1[3] = 1;
	Array1[4] = 76;
	Array1[5] = -6677;
	Array1[6] = 77;
	Array1[7] = 88;
	Array1[8] = -888;
	Array1[9] = 7;

	const UnsignedS Incr1 = 2;
	IntS iscl1 = VP.Max(Array1, Incr1, 5);
	CHECK_EQUAL(133, iscl1);

	iscl1 = VP.Max(Array1, 1, 10);
	CHECK_EQUAL(133, iscl1);

	Array1.Resize(0);
	iscl1 = VP.Max(Array1, 1, 10);
}

// Tests the Max function for multi-site
TEST(VpMax_IntM)
{
	IntM1D Array1(10);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		Array1[*si][0] = 4;
		Array1[*si][1] = 66;
		Array1[*si][2] = 133;
		Array1[*si][3] = 1;
		Array1[*si][4] = 76;
		Array1[*si][5] = -6677;
		Array1[*si][6] = 77;
		Array1[*si][7] = 88;
		Array1[*si][8] = -888;
		Array1[*si][9] = 7;
	}
	const UnsignedS Incr1 = 2;
	IntM iscl1 = VP.Max(Array1, Incr1, 5);
	CHECK_EQUAL(133, iscl1);

	iscl1 = VP.Max(Array1, 1, 10);
	CHECK_EQUAL(133, iscl1);

    Array1.Resize(0);
	iscl1 = VP.Max(Array1, 1, 10);
}

// Tests the Max function for single-site
TEST(VpMax_FloatS)
{
	FloatS1D Array1(10);
	Array1[0] = 4.0;
	Array1[1] = 66.0;
	Array1[2] = 133.0;
	Array1[3] = 1.0;
	Array1[4] = 76.0;
	Array1[5] = -6677.0;
	Array1[6] = 77.0;
	Array1[7] = 88.0;
	Array1[8] = -888.0;
	Array1[9] = 7.0;

	const UnsignedS Incr1 = 2;
	FloatS iscl1 = VP.Max(Array1, Incr1, 5);
	CHECK_EQUAL(133.0, iscl1);

	iscl1 = VP.Max(Array1, 1, 10);
	CHECK_EQUAL(133.0, iscl1);

	Array1.Resize(0);
	iscl1 = VP.Max(Array1, 1, 10);
}

// Tests the Max function for multi-site
TEST(VpMax_FloatM)
{
	FloatM1D Array1(10);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		Array1[*si][0] = 4.0;
		Array1[*si][1] = 66.0;
		Array1[*si][2] = 133.0;
		Array1[*si][3] = 1.0;
		Array1[*si][4] = 76.0;
		Array1[*si][5] = -6677.0;
		Array1[*si][6] = 77.0;
		Array1[*si][7] = 88.0;
		Array1[*si][8] = -888.0;
		Array1[*si][9] = 7.0;
	}
	const UnsignedS Incr1 = 2;
	FloatM iscl1 = VP.Max(Array1, Incr1, 5);
	CHECK_EQUAL(133.0, iscl1);

	iscl1 = VP.Max(Array1, 1, 10);
	CHECK_EQUAL(133.0, iscl1);

	Array1.Resize(0);
	iscl1 = VP.Max(Array1, 1, 10);
}

// Tests the Min function for single-site
TEST(VpMin_UnsignedS)
{
	UnsignedS1D Array1(10);
	Array1[0] = 4;
	Array1[1] = 66;
	Array1[2] = 133;
	Array1[3] = 1;
	Array1[4] = 76;
	Array1[5] = 6677;
	Array1[6] = 77;
	Array1[7] = 88;
	Array1[8] = 888;
	Array1[9] = 7;

	const UnsignedS Incr1 = 2;
	UnsignedS iscl1 = VP.Min(Array1, Incr1, 5);
	CHECK_EQUAL(4, iscl1);

	iscl1 = VP.Min(Array1, 1, 10);
	CHECK_EQUAL(1, iscl1);

	Array1.Resize(0);
	iscl1 = VP.Min(Array1, 1, 10);
}

// Tests the Min function for multi-site
TEST(VpMin_UnsignedM)
{
	UnsignedM1D Array1(10);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		Array1[*si][0] = 4;
		Array1[*si][1] = 66;
		Array1[*si][2] = 133;
		Array1[*si][3] = 1;
		Array1[*si][4] = 76;
		Array1[*si][5] = 6677;
		Array1[*si][6] = 77;
		Array1[*si][7] = 88;
		Array1[*si][8] = 888;
		Array1[*si][9] = 7;
	}
	const UnsignedS Incr1 = 2;
	UnsignedM iscl1 = VP.Min(Array1, Incr1, 5);
	CHECK_EQUAL(4, iscl1);

	iscl1 = VP.Min(Array1, 1, 10);
	CHECK_EQUAL(1, iscl1);

	Array1.Resize(0);
	iscl1 = VP.Min(Array1, 1, 10);
}

// Tests the Min function for single-site
TEST(VpMin_IntS)
{
	IntS1D Array1(10);
	Array1[0] = 4;
	Array1[1] = 66;
	Array1[2] = 133;
	Array1[3] = 1;
	Array1[4] = 76;
	Array1[5] = -6677;
	Array1[6] = 77;
	Array1[7] = 88;
	Array1[8] = -888;
	Array1[9] = 7;

	const UnsignedS Incr1 = 2;
	IntS iscl1 = VP.Min(Array1, Incr1, 5);
	CHECK_EQUAL(-888, iscl1);

	iscl1 = VP.Min(Array1, 1, 10);
	CHECK_EQUAL(-6677, iscl1);

	Array1.Resize(0);
	iscl1 = VP.Min(Array1, 1, 10);
}

// Tests the Min function for multi-site
TEST(VpMin_IntM)
{
	IntM1D Array1(10);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		Array1[*si][0] = 4;
		Array1[*si][1] = 66;
		Array1[*si][2] = 133;
		Array1[*si][3] = 1;
		Array1[*si][4] = 76;
		Array1[*si][5] = -6677;
		Array1[*si][6] = 77;
		Array1[*si][7] = 88;
		Array1[*si][8] = -888;
		Array1[*si][9] = 7;
	}
	const UnsignedS Incr1 = 2;
	IntM iscl1 = VP.Min(Array1, Incr1, 5);
	CHECK_EQUAL(-888, iscl1);

	iscl1 = VP.Min(Array1, 1, 10);
	CHECK_EQUAL(-6677, iscl1);

	Array1.Resize(0);
	iscl1 = VP.Min(Array1, 1, 10);
}

// Tests the Min function for single-site
TEST(VpMin_FloatS)
{
	FloatS1D Array1(10);
	Array1[0] = 4.0;
	Array1[1] = 66.0;
	Array1[2] = 133.0;
	Array1[3] = 1.0;
	Array1[4] = 76.0;
	Array1[5] = -6677.0;
	Array1[6] = 77.0;
	Array1[7] = 88.0;
	Array1[8] = -888.0;
	Array1[9] = 7.0;

	const UnsignedS Incr1 = 2;
	FloatS iscl1 = VP.Min(Array1, Incr1, 5);
	CHECK_EQUAL(-888.0, iscl1);

	iscl1 = VP.Min(Array1, 1, 10);
	CHECK_EQUAL(-6677.0, iscl1);

	Array1.Resize(0);
	iscl1 = VP.Min(Array1, 1, 10);
}

// Tests the Min function for multi-site
TEST(VpMin_FloatM)
{
	FloatM1D Array1(10);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		Array1[*si][0] = 4.0;
		Array1[*si][1] = 66.0;
		Array1[*si][2] = 133.0;
		Array1[*si][3] = 1.0;
		Array1[*si][4] = 76.0;
		Array1[*si][5] = -6677.0;
		Array1[*si][6] = 77.0;
		Array1[*si][7] = 88.0;
		Array1[*si][8] = -888.0;
		Array1[*si][9] = 7.0;
	}
	const UnsignedS Incr1 = 2;
	FloatM iscl1 = VP.Min(Array1, Incr1, 5);
	CHECK_EQUAL(-888.0, iscl1);

	iscl1 = VP.Min(Array1, 1, 10);
	CHECK_EQUAL(-6677.0, iscl1);

	Array1.Resize(0);
	iscl1 = VP.Min(Array1, 1, 10);
}



//------------------------------------------------------------------------------
// 
// Tests the single-site int version of the UTL_VP::Max BIF.
// 
//------------------------------------------------------------------------------

const static int max_Ar1_size = 12;
const static int max_Ar2_size = 8;


const static int max_i_array1[max_Ar1_size] = { -3, 1, 1, -5, 1, 1, 9, 1, 1 , -4, 1, 1};

const static int max_i_array2[max_Ar2_size] = { 0, 0, -2, 0, 2, 0, 4, 5};


TEST(Max_IntS)
{
	cout << endl<<"Max_IntS"<<endl; 
	
	///////////////////////
	//Inilialize arrays

	UnsignedS Inc1 = 3, Inc2 = 2, Inc3 = 4; 
	const unsigned int Len = 4;		

	IntS1D Array1(max_Ar1_size);	
	IntS1D Array2(max_Ar2_size);
	IntS1D Result(Len*Inc3);

	int i;
	for (i = 0; i < max_Ar1_size; ++i )
	{
		Array1[i] = max_i_array1[i];	
	}

	for (i = 0; i < max_Ar2_size; ++i )
	{
		Array2[i] = max_i_array2[i];	
	}

	//////////////////////
	// Errors 


	IntS1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.Max(EmptyArray, Inc1, Array2, Inc2, Result, Inc3, Len);		 
	VP.Max(Array1, Inc1, EmptyArray, Inc2, Result, Inc3, Len);
	VP.Max(Array1, Inc1, EmptyArray, Inc2, EmptyArray, Inc3, Len);

	// Error Check (invalid increments)
	VP.Max(Array1, 0, Array2, Inc2, Result, Inc3, Len);	 
	VP.Max(Array1, Inc1, Array2, 0, Result, Inc3, Len);	 
	VP.Max(Array1, Inc1, Array2, Inc2, Result, 0, Len);	 

	// Error Check (invalid len)
	VP.Max(Array1, Inc1, Array2, Inc2, Result, Inc3, 0);	

	// Error Check (invalid count of elements)
	VP.Max(Array1, 15, Array2, Inc2, Result, Inc3, Len);
	VP.Max(Array1, Inc1, Array2, 17, Result, Inc3, Len);
	VP.Max(Array1, Inc1, Array2, Inc2, Result, 18, 10);

	//////////////////////
	//
	VP.Max(Array1, Inc1, Array2, Inc2, Result, Inc3, Len);	

	const int result[Len] = {0,-2,9,4};
	
	for( int i = 0; i < Len; ++ i)
		CHECK_EQUAL(result[i], Result[i*Inc3]);

}

//------------------------------------------------------------------------------
// 
// Tests the single-site unsigned version of the UTL_VP::Max BIF.
// 
//------------------------------------------------------------------------------

const static int max_ui_array1[max_Ar1_size] = { 31, 10, 1, 5, 1, 1, 8, 1, 1 , 0, 1, 1};
const static int max_ui_array2[max_Ar2_size] = { 1, 0, 2, 0, 3, 0, 4, 5};


TEST(Max_UnsignedS)
{
	cout << endl<<"Max_UnsignedS"<<endl; 
	
	///////////////////////
	//Inilialize arrays

	UnsignedS Inc1 = 3, Inc2 = 2, Inc3 = 4; 
	const unsigned int Len = 4;		

	UnsignedS1D Array1(max_Ar1_size);	
	UnsignedS1D Array2(max_Ar2_size);
	UnsignedS1D Result(Len*Inc3);

	int i;
	for (i = 0; i < max_Ar1_size; ++i )
	{
		Array1[i] = max_ui_array1[i];	
	}

	for (i = 0; i < max_Ar2_size; ++i )
	{
		Array2[i] = max_ui_array2[i];	
	}

	//////////////////////
	// Errors 


	UnsignedS1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.Max(EmptyArray, Inc1, Array2, Inc2, Result, Inc3, Len);		 
	VP.Max(Array1, Inc1, EmptyArray, Inc2, Result, Inc3, Len);
	VP.Max(Array1, Inc1, EmptyArray, Inc2, EmptyArray, Inc3, Len);

	// Error Check (invalid increments)
	VP.Max(Array1, 0, Array2, Inc2, Result, Inc3, Len);	 
	VP.Max(Array1, Inc1, Array2, 0, Result, Inc3, Len);	 
	VP.Max(Array1, Inc1, Array2, Inc2, Result, 0, Len);	 

	// Error Check (invalid len)
	VP.Max(Array1, Inc1, Array2, Inc2, Result, Inc3, 0);	

	// Error Check (invalid count of elements)
	VP.Max(Array1, 15, Array2, Inc2, Result, Inc3, Len);
	VP.Max(Array1, Inc1, Array2, 17, Result, Inc3, Len);
	VP.Max(Array1, Inc1, Array2, Inc2, Result, 18, 10);

	//////////////////////
	//
	VP.Max(Array1, Inc1, Array2, Inc2, Result, Inc3, Len);	

	const unsigned int result[Len] = {31,5,8,4};
	
	for( int i = 0; i < Len; ++ i)
		CHECK_EQUAL(result[i], Result[i*Inc3]);

}

//------------------------------------------------------------------------------
// 
// Tests the single-site double version of the UTL_VP::Max BIF.
// 
//------------------------------------------------------------------------------

const static double max_d_array1[max_Ar1_size] = { 3.1, 1.0, 0.1, 12.5, 1.5, 1.8, 3.6, 1, 1 , 0.6, 1, 1};

const static double max_d_array2[max_Ar2_size] = { 11.02, 10.0, -2.69, 10, -3.65, 40.98, 4.12, 0.5};


TEST(Max_FloatS)
{
	cout << endl<<"Max_FloatS"<<endl; 
	
	///////////////////////
	//Inilialize arrays

	UnsignedS Inc1 = 3, Inc2 = 4, Inc3 = 4; 
	const unsigned int Len = 2;		

	FloatS1D Array1(max_Ar1_size);	
	FloatS1D Array2(max_Ar2_size);
	FloatS1D Result(Len*Inc3);

	int i;
	for (i = 0; i < max_Ar1_size; ++i )
	{
		Array1[i] = max_d_array1[i];	
	}

	for (i = 0; i < max_Ar2_size; ++i )
	{
		Array2[i] = max_d_array2[i];	
	}

	//////////////////////
	// Errors 


	FloatS1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.Max(EmptyArray, Inc1, Array2, Inc2, Result, Inc3, Len);		 
	VP.Max(Array1, Inc1, EmptyArray, Inc2, Result, Inc3, Len);
	VP.Max(Array1, Inc1, EmptyArray, Inc2, EmptyArray, Inc3, Len);

	// Error Check (invalid increments)
	VP.Max(Array1, 0, Array2, Inc2, Result, Inc3, Len);	 
	VP.Max(Array1, Inc1, Array2, 0, Result, Inc3, Len);	 
	VP.Max(Array1, Inc1, Array2, Inc2, Result, 0, Len);	 

	// Error Check (invalid len)
	VP.Max(Array1, Inc1, Array2, Inc2, Result, Inc3, 0);	

	// Error Check (invalid count of elements)
	VP.Max(Array1, 15, Array2, Inc2, Result, Inc3, Len);
	VP.Max(Array1, Inc1, Array2, 17, Result, Inc3, Len);
	VP.Max(Array1, Inc1, Array2, Inc2, Result, 18, 10);

	//////////////////////
	//
	VP.Max(Array1, Inc1, Array2, Inc2, Result, Inc3, Len);	

	const double result[Len] = {11.02, 12.5};
	
	for( int i = 0; i < Len; ++ i)
		CHECK_EQUAL(result[i], Result[i*Inc3]);

}

//------------------------------------------------------------------------------
// 
// Tests the multi-site int version of the UTL_VP::Max BIF.
// 
//------------------------------------------------------------------------------

TEST(Max_IntM)
{
	cout << endl<<"Max_IntM"<<endl; 
	
	///////////////////////
	//Inilialize arrays

	UnsignedS Inc1 = 3, Inc2 = 2, Inc3 = 4; 
	const unsigned int Len = 4;		

	IntM1D Array1(max_Ar1_size);	
	IntM1D Array2(max_Ar2_size);
	IntM1D Result(Len*Inc3);

	int i;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		for (i = 0; i < max_Ar1_size; ++i )
		{
			Array1[*si1][i] = max_i_array1[i];	
		}
	
		for (i = 0; i < max_Ar2_size; ++i )
		{
			Array2[*si1][i] = max_i_array2[i];	
		}
	}

	//////////////////////
	// Errors 


	IntM1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.Max(EmptyArray, Inc1, Array2, Inc2, Result, Inc3, Len);		 
	VP.Max(Array1, Inc1, EmptyArray, Inc2, Result, Inc3, Len);
	VP.Max(Array1, Inc1, EmptyArray, Inc2, EmptyArray, Inc3, Len);

	// Error Check (invalid increments)
	VP.Max(Array1, 0, Array2, Inc2, Result, Inc3, Len);	 
	VP.Max(Array1, Inc1, Array2, 0, Result, Inc3, Len);	 
	VP.Max(Array1, Inc1, Array2, Inc2, Result, 0, Len);	 

	// Error Check (invalid len)
	VP.Max(Array1, Inc1, Array2, Inc2, Result, Inc3, 0);	

	// Error Check (invalid count of elements)
	VP.Max(Array1, 15, Array2, Inc2, Result, Inc3, Len);
	VP.Max(Array1, Inc1, Array2, 17, Result, Inc3, Len);
	VP.Max(Array1, Inc1, Array2, Inc2, Result, 18, 10);

	//////////////////////
	//
	VP.Max(Array1, Inc1, Array2, Inc2, Result, Inc3, Len);	

	const int result[Len] = {0,-2,9,4};

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		for( int i = 0; i < Len; ++ i)
			CHECK_EQUAL(result[i], Result[*si1][i*Inc3]);
	}

}

//------------------------------------------------------------------------------
// 
// Tests the multi-site unsigned version of the UTL_VP::Max BIF.
// 
//------------------------------------------------------------------------------

TEST(Max_UnsignedM)
{
	cout << endl<<"Max_UnsignedM"<<endl; 
	
	///////////////////////
	//Inilialize arrays

	UnsignedS Inc1 = 3, Inc2 = 2, Inc3 = 4; 
	const unsigned int Len = 4;		

	UnsignedM1D Array1(max_Ar1_size);	
	UnsignedM1D Array2(max_Ar2_size);
	UnsignedM1D Result(Len*Inc3);

	int i;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for (i = 0; i < max_Ar1_size; ++i )
		{
			Array1[*si1][i] = max_ui_array1[i];	
		}
	
		for (i = 0; i < max_Ar2_size; ++i )
		{
			Array2[*si1][i] = max_ui_array2[i];	
		}
	}

	//////////////////////
	// Errors 


	UnsignedM1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.Max(EmptyArray, Inc1, Array2, Inc2, Result, Inc3, Len);		 
	VP.Max(Array1, Inc1, EmptyArray, Inc2, Result, Inc3, Len);
	VP.Max(Array1, Inc1, EmptyArray, Inc2, EmptyArray, Inc3, Len);

	// Error Check (invalid increments)
	VP.Max(Array1, 0, Array2, Inc2, Result, Inc3, Len);	 
	VP.Max(Array1, Inc1, Array2, 0, Result, Inc3, Len);	 
	VP.Max(Array1, Inc1, Array2, Inc2, Result, 0, Len);	 


	// Error Check (invalid len)
	VP.Max(Array1, Inc1, Array2, Inc2, Result, Inc3, 0);	

	// Error Check (invalid count of elements)
	VP.Max(Array1, 15, Array2, Inc2, Result, Inc3, Len);
	VP.Max(Array1, Inc1, Array2, 17, Result, Inc3, Len);
	VP.Max(Array1, Inc1, Array2, Inc2, Result, 18, 10);

	//////////////////////
	//
	VP.Max(Array1, Inc1, Array2, Inc2, Result, Inc3, Len);	

	const unsigned int result[Len] = {31,5,8,4};

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		for( int i = 0; i < Len; ++ i)
		CHECK_EQUAL(result[i], Result[*si1][i*Inc3]);
	}

}

//------------------------------------------------------------------------------
// 
// Tests the multi-site double version of the UTL_VP::Max BIF.
// 
//------------------------------------------------------------------------------

TEST(Max_FloatM)
{
	cout << endl<<"Max_FloatM"<<endl; 
	
	///////////////////////
	//Inilialize arrays

	UnsignedS Inc1 = 3, Inc2 = 4, Inc3 = 4; 
	const unsigned int Len = 2;		

	FloatM1D Array1(max_Ar1_size);	
	FloatM1D Array2(max_Ar2_size);
	FloatM1D Result(Len*Inc3);

	int i;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
			for (i = 0; i < max_Ar1_size; ++i )
		{
			Array1[*si1][i] = max_d_array1[i];	
		}
	
		for (i = 0; i < max_Ar2_size; ++i )
		{
			Array2[*si1][i] = max_d_array2[i];	
		}
	}

	//////////////////////
	// Errors 


	FloatM1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.Max(EmptyArray, Inc1, Array2, Inc2, Result, Inc3, Len);		 
	VP.Max(Array1, Inc1, EmptyArray, Inc2, Result, Inc3, Len);
	VP.Max(Array1, Inc1, EmptyArray, Inc2, EmptyArray, Inc3, Len);

	// Error Check (invalid increments)
	VP.Max(Array1, 0, Array2, Inc2, Result, Inc3, Len);	 
	VP.Max(Array1, Inc1, Array2, 0, Result, Inc3, Len);	 
	VP.Max(Array1, Inc1, Array2, Inc2, Result, 0, Len);	 

	// Error Check (invalid len)
	VP.Max(Array1, Inc1, Array2, Inc2, Result, Inc3, 0);	

	// Error Check (invalid count of elements)
	VP.Max(Array1, 15, Array2, Inc2, Result, Inc3, Len);
	VP.Max(Array1, Inc1, Array2, 17, Result, Inc3, Len);
	VP.Max(Array1, Inc1, Array2, Inc2, Result, 18, 10);

	//////////////////////
	//
	VP.Max(Array1, Inc1, Array2, Inc2, Result, Inc3, Len);	

	const double result[Len] = {11.02, 12.5};

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		for( int i = 0; i < Len; ++ i)
		CHECK_EQUAL(result[i], Result[*si1][i*Inc3]);
	}

}

//------------------------------------------------------------------------------
// 
// Tests the single-site int version of the UTL_VP::Min BIF.
// 
//------------------------------------------------------------------------------

const static int min_Ar1_size = 12;
const static int min_Ar2_size = 8;
const static int min_i_array1[min_Ar1_size] = { -3, 1, 1, -5, 1, 1, 9, 1, 1 , -4, 1, 1};
const static int min_i_array2[min_Ar2_size] = { 0, 0, -2, 0, 2, 0, 4, 5};


TEST(Min_IntS)
{
	cout << endl<<"Min_IntS"<<endl; 
	
	///////////////////////
	//Inilialize arrays

	UnsignedS Inc1 = 3, Inc2 = 2, Inc3 = 4; 
	const unsigned int Len = 4;		

	IntS1D Array1(min_Ar1_size);	
	IntS1D Array2(min_Ar2_size);
	IntS1D Result(Len*Inc3);

	int i;
	for (i = 0; i < min_Ar1_size; ++i )
	{
		Array1[i] = min_i_array1[i];	
	}

	for (i = 0; i < min_Ar2_size; ++i )
	{
		Array2[i] = min_i_array2[i];	
	}

	//////////////////////
	// Errors 


	IntS1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.Min(EmptyArray, Inc1, Array2, Inc2, Result, Inc3, Len);		 
	VP.Min(Array1, Inc1, EmptyArray, Inc2, Result, Inc3, Len);
	VP.Min(Array1, Inc1, EmptyArray, Inc2, EmptyArray, Inc3, Len);

	// Error Check (invalid increments)
	VP.Min(Array1, 0, Array2, Inc2, Result, Inc3, Len);	 
	VP.Min(Array1, Inc1, Array2, 0, Result, Inc3, Len);	 
	VP.Min(Array1, Inc1, Array2, Inc2, Result, 0, Len);	 

	// Error Check (invalid len)
	VP.Min(Array1, Inc1, Array2, Inc2, Result, Inc3, 0);	

	// Error Check (invalid count of elements)
	VP.Min(Array1, 15, Array2, Inc2, Result, Inc3, Len);
	VP.Min(Array1, Inc1, Array2, 17, Result, Inc3, Len);
	VP.Min(Array1, Inc1, Array2, Inc2, Result, 18, 10);

	//////////////////////
	//
	VP.Min(Array1, Inc1, Array2, Inc2, Result, Inc3, Len);	

	const int result[Len] = {-3,-5,2,-4};
	
	for( int i = 0; i < Len; ++ i)
		CHECK_EQUAL(result[i], Result[i*Inc3]);

}

//------------------------------------------------------------------------------
// 
// Tests the single-site unsigned version of the UTL_VP::Min BIF.
// 
//------------------------------------------------------------------------------

const static int min_ui_array1[min_Ar1_size] = { 31, 10, 1, 5, 1, 1, 8, 1, 1 , 0, 1, 1};
const static int min_ui_array2[min_Ar2_size] = { 1, 0, 2, 0, 3, 0, 4, 5};
const static double min_d_array1[min_Ar1_size] = { 3.1, 1.0, 0.1, 12.5, 1.5, 1.8, 3.6, 1, 1 , 0.6, 1, 1};
const static double min_d_array2[min_Ar2_size] = { 11.02, 10.0, -2.69, 10, -3.65, 40.98, 4.12, 0.5};


TEST(Min_UnsignedS)
{
	cout << endl<<"Min_UnsignedS"<<endl; 
	
	///////////////////////
	//Inilialize arrays

	UnsignedS Inc1 = 3, Inc2 = 2, Inc3 = 4; 
	const unsigned int Len = 4;		

	UnsignedS1D Array1(min_Ar1_size);	
	UnsignedS1D Array2(min_Ar2_size);
	UnsignedS1D Result(Len*Inc3);

	int i;
	for (i = 0; i < min_Ar1_size; ++i )
	{
		Array1[i] = min_ui_array1[i];	
	}

	for (i = 0; i < min_Ar2_size; ++i )
	{
		Array2[i] = min_ui_array2[i];	
	}

	//////////////////////
	// Errors 


	UnsignedS1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.Min(EmptyArray, Inc1, Array2, Inc2, Result, Inc3, Len);		 
	VP.Min(Array1, Inc1, EmptyArray, Inc2, Result, Inc3, Len);
	VP.Min(Array1, Inc1, EmptyArray, Inc2, EmptyArray, Inc3, Len);

	// Error Check (invalid increments)
	VP.Min(Array1, 0, Array2, Inc2, Result, Inc3, Len);	 
	VP.Min(Array1, Inc1, Array2, 0, Result, Inc3, Len);	 
	VP.Min(Array1, Inc1, Array2, Inc2, Result, 0, Len);	 

	// Error Check (invalid len)
	VP.Min(Array1, Inc1, Array2, Inc2, Result, Inc3, 0);	

	// Error Check (invalid count of elements)
	VP.Min(Array1, 15, Array2, Inc2, Result, Inc3, Len);
	VP.Min(Array1, Inc1, Array2, 17, Result, Inc3, Len);
	VP.Min(Array1, Inc1, Array2, Inc2, Result, 18, 10);

	//////////////////////
	//
	VP.Min(Array1, Inc1, Array2, Inc2, Result, Inc3, Len);	

	const unsigned int result[Len] = {1,2,3,0};
	
	for( int i = 0; i < Len; ++ i)
		CHECK_EQUAL(result[i], Result[i*Inc3]);

}

//------------------------------------------------------------------------------
// 
// Tests the single-site double version of the UTL_VP::Min BIF.
// 
//------------------------------------------------------------------------------


TEST(Min_FloatS)
{
	cout << endl<<"Min_FloatS"<<endl; 
	
	///////////////////////
	//Inilialize arrays

	UnsignedS Inc1 = 3, Inc2 = 4, Inc3 = 4; 
	const unsigned int Len = 2;		

	FloatS1D Array1(min_Ar1_size);	
	FloatS1D Array2(min_Ar2_size);
	FloatS1D Result(Len*Inc3);

	int i;
	for (i = 0; i < min_Ar1_size; ++i )
	{
		Array1[i] = min_d_array1[i];	
	}

	for (i = 0; i < min_Ar2_size; ++i )
	{
		Array2[i] = min_d_array2[i];	
	}

	//////////////////////
	// Errors 


	FloatS1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.Min(EmptyArray, Inc1, Array2, Inc2, Result, Inc3, Len);		 
	VP.Min(Array1, Inc1, EmptyArray, Inc2, Result, Inc3, Len);
	VP.Min(Array1, Inc1, EmptyArray, Inc2, EmptyArray, Inc3, Len);

	// Error Check (invalid increments)
	VP.Min(Array1, 0, Array2, Inc2, Result, Inc3, Len);	 
	VP.Min(Array1, Inc1, Array2, 0, Result, Inc3, Len);	 
	VP.Min(Array1, Inc1, Array2, Inc2, Result, 0, Len);	 

	// Error Check (invalid len)
	VP.Min(Array1, Inc1, Array2, Inc2, Result, Inc3, 0);	

	// Error Check (invalid count of elements)
	VP.Min(Array1, 15, Array2, Inc2, Result, Inc3, Len);
	VP.Min(Array1, Inc1, Array2, 17, Result, Inc3, Len);
	VP.Min(Array1, Inc1, Array2, Inc2, Result, 18, 10);

	//////////////////////
	//
	VP.Min(Array1, Inc1, Array2, Inc2, Result, Inc3, Len);	

	const double result[Len] = {3.1, -3.65};
	
	for( int i = 0; i < Len; ++ i)
		CHECK_EQUAL(result[i], Result[i*Inc3]);

}

//------------------------------------------------------------------------------
// 
// Tests the multi-site int version of the UTL_VP::Min BIF.
// 
//------------------------------------------------------------------------------

TEST(Min_IntM)
{
	cout << endl<<"Min_IntM"<<endl; 
	
	///////////////////////
	//Inilialize arrays

	UnsignedS Inc1 = 3, Inc2 = 2, Inc3 = 4; 
	const unsigned int Len = 4;		

	IntM1D Array1(min_Ar1_size);	
	IntM1D Array2(min_Ar2_size);
	IntM1D Result(Len*Inc3);

	int i;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		for (i = 0; i < min_Ar1_size; ++i )
		{
			Array1[*si1][i] = min_i_array1[i];	
		}
	
		for (i = 0; i < min_Ar2_size; ++i )
		{
			Array2[*si1][i] = min_i_array2[i];	
		}
	}

	//////////////////////
	// Errors 


	IntM1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.Min(EmptyArray, Inc1, Array2, Inc2, Result, Inc3, Len);		 
	VP.Min(Array1, Inc1, EmptyArray, Inc2, Result, Inc3, Len);
	VP.Min(Array1, Inc1, EmptyArray, Inc2, EmptyArray, Inc3, Len);

	// Error Check (invalid increments)
	VP.Min(Array1, 0, Array2, Inc2, Result, Inc3, Len);	 
	VP.Min(Array1, Inc1, Array2, 0, Result, Inc3, Len);	 
	VP.Min(Array1, Inc1, Array2, Inc2, Result, 0, Len);	 

	// Error Check (invalid len)
	VP.Min(Array1, Inc1, Array2, Inc2, Result, Inc3, 0);	

	// Error Check (invalid count of elements)
	VP.Min(Array1, 15, Array2, Inc2, Result, Inc3, Len);
	VP.Min(Array1, Inc1, Array2, 17, Result, Inc3, Len);
	VP.Min(Array1, Inc1, Array2, Inc2, Result, 18, 10);

	//////////////////////
	//
	VP.Min(Array1, Inc1, Array2, Inc2, Result, Inc3, Len);	
	
	const int result[Len] = {-3,-5,2,-4};

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		for( int i = 0; i < Len; ++ i)
			CHECK_EQUAL(result[i], Result[*si1][i*Inc3]);
	}

}

//------------------------------------------------------------------------------
// 
// Tests the multi-site unsigned version of the UTL_VP::Min BIF.
// 
//------------------------------------------------------------------------------

TEST(Min_UnsignedM)
{
	cout << endl<<"Min_UnsignedM"<<endl; 
	
	///////////////////////
	//Inilialize arrays

	UnsignedS Inc1 = 3, Inc2 = 2, Inc3 = 4; 
	const unsigned int Len = 4;		

	UnsignedM1D Array1(min_Ar1_size);	
	UnsignedM1D Array2(min_Ar2_size);
	UnsignedM1D Result(Len*Inc3);

	int i;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for (i = 0; i < min_Ar1_size; ++i )
		{
			Array1[*si1][i] = min_ui_array1[i];	
		}
	
		for (i = 0; i < min_Ar2_size; ++i )
		{
			Array2[*si1][i] = min_ui_array2[i];	
		}
	}

	//////////////////////
	// Errors 


	UnsignedM1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.Min(EmptyArray, Inc1, Array2, Inc2, Result, Inc3, Len);		 
	VP.Min(Array1, Inc1, EmptyArray, Inc2, Result, Inc3, Len);
	VP.Min(Array1, Inc1, EmptyArray, Inc2, EmptyArray, Inc3, Len);

	// Error Check (invalid increments)
	VP.Min(Array1, 0, Array2, Inc2, Result, Inc3, Len);	 
	VP.Min(Array1, Inc1, Array2, 0, Result, Inc3, Len);	 
	VP.Min(Array1, Inc1, Array2, Inc2, Result, 0, Len);	 

	// Error Check (invalid len)
	VP.Min(Array1, Inc1, Array2, Inc2, Result, Inc3, 0);	

	// Error Check (invalid count of elements)
	VP.Min(Array1, 15, Array2, Inc2, Result, Inc3, Len);
	VP.Min(Array1, Inc1, Array2, 17, Result, Inc3, Len);
	VP.Min(Array1, Inc1, Array2, Inc2, Result, 18, 10);

	//////////////////////
	//
	VP.Min(Array1, Inc1, Array2, Inc2, Result, Inc3, Len);	
	
	const unsigned int result[Len] = {1,2,3,0};

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		for( int i = 0; i < Len; ++ i)
		CHECK_EQUAL(result[i], Result[*si1][i*Inc3]);
	}

}

//------------------------------------------------------------------------------
// 
// Tests the multi-site double version of the UTL_VP::Min BIF.
// 
//------------------------------------------------------------------------------

TEST(Min_FloatM)
{
	cout << endl<<"Min_FloatM"<<endl; 
	
	///////////////////////
	//Inilialize arrays

	UnsignedS Inc1 = 3, Inc2 = 4, Inc3 = 4; 
	const unsigned int Len = 2;		

	FloatM1D Array1(min_Ar1_size);	
	FloatM1D Array2(min_Ar2_size);
	FloatM1D Result(Len*Inc3);

	int i;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
			for (i = 0; i < min_Ar1_size; ++i )
		{
			Array1[*si1][i] = min_d_array1[i];	
		}
	
		for (i = 0; i < min_Ar2_size; ++i )
		{
			Array2[*si1][i] = min_d_array2[i];	
		}
	}

	//////////////////////
	// Errors 


	FloatM1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.Min(EmptyArray, Inc1, Array2, Inc2, Result, Inc3, Len);		 
	VP.Min(Array1, Inc1, EmptyArray, Inc2, Result, Inc3, Len);
	VP.Min(Array1, Inc1, EmptyArray, Inc2, EmptyArray, Inc3, Len);

	// Error Check (invalid increments)
	VP.Min(Array1, 0, Array2, Inc2, Result, Inc3, Len);	 
	VP.Min(Array1, Inc1, Array2, 0, Result, Inc3, Len);	 
	VP.Min(Array1, Inc1, Array2, Inc2, Result, 0, Len);	 

	// Error Check (invalid len)
	VP.Min(Array1, Inc1, Array2, Inc2, Result, Inc3, 0);	

	// Error Check (invalid count of elements)
	VP.Min(Array1, 15, Array2, Inc2, Result, Inc3, Len);
	VP.Min(Array1, Inc1, Array2, 17, Result, Inc3, Len);
	VP.Min(Array1, Inc1, Array2, Inc2, Result, 18, 10);

	//////////////////////
	//
	VP.Min(Array1, Inc1, Array2, Inc2, Result, Inc3, Len);	
	
	const double result[Len] = {3.1, -3.65};

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		for( int i = 0; i < Len; ++ i)
		CHECK_EQUAL(result[i], Result[*si1][i*Inc3]);
	}

}


// Tests the AbsMax function for single-site
TEST(VpAbsMax_UnsignedS)
{
	UnsignedS1D Array1(10);
	Array1[0] = 4;
	Array1[1] = 66;
	Array1[2] = 133;
	Array1[3] = 1;
	Array1[4] = 76;
	Array1[5] = 6677;
	Array1[6] = 77;
	Array1[7] = 88;
	Array1[8] = 888;
	Array1[9] = 7;

	const UnsignedS Incr1 = 2;
	UnsignedS iscl1 = VP.AbsMax(Array1, Incr1, 5);
	CHECK_EQUAL(888, iscl1);

	iscl1 = VP.AbsMax(Array1, 1, 10);
	CHECK_EQUAL(6677, iscl1);

	Array1.Resize(0);
	iscl1 = VP.AbsMax(Array1, 1, 10);
}

// Tests the AbsMax function for multi-site
TEST(VpAbsMax_UnsignedM)
{
	UnsignedM1D Array1(10);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		Array1[*si][0] = 4;
		Array1[*si][1] = 66;
		Array1[*si][2] = 133;
		Array1[*si][3] = 1;
		Array1[*si][4] = 76;
		Array1[*si][5] = 6677;
		Array1[*si][6] = 77;
		Array1[*si][7] = 88;
		Array1[*si][8] = 888;
		Array1[*si][9] = 7;
	}
	const UnsignedS Incr1 = 2;
	UnsignedM iscl1 = VP.AbsMax(Array1, Incr1, 5);
	CHECK_EQUAL(888, iscl1);

	iscl1 = VP.AbsMax(Array1, 1, 10);
	CHECK_EQUAL(6677, iscl1);

	Array1.Resize(0);
	iscl1 = VP.AbsMax(Array1, 1, 10);
}

// Tests the AbsMax function for single-site
TEST(VpAbsMax_IntS)
{
	IntS1D Array1(10);
	Array1[0] = 4;
	Array1[1] = 66;
	Array1[2] = 133;
	Array1[3] = 1;
	Array1[4] = 76;
	Array1[5] = -6677;
	Array1[6] = 77;
	Array1[7] = 88;
	Array1[8] = -888;
	Array1[9] = 7;

	const UnsignedS Incr1 = 2;
	IntS iscl1 = VP.AbsMax(Array1, Incr1, 5);
	CHECK_EQUAL(888, iscl1);

	iscl1 = VP.AbsMax(Array1, 1, 10);
	CHECK_EQUAL(6677, iscl1);

	Array1.Resize(0);
	iscl1 = VP.AbsMax(Array1, 1, 10);
}

// Tests the AbsMax function for multi-site
TEST(VpAbsMax_IntM)
{
	IntM1D Array1(10);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		Array1[*si][0] = 4;
		Array1[*si][1] = 66;
		Array1[*si][2] = 133;
		Array1[*si][3] = 1;
		Array1[*si][4] = 76;
		Array1[*si][5] = -6677;
		Array1[*si][6] = 77;
		Array1[*si][7] = 88;
		Array1[*si][8] = -888;
		Array1[*si][9] = 7;
	}
	const UnsignedS Incr1 = 2;
	IntM iscl1 = VP.AbsMax(Array1, Incr1, 5);
	CHECK_EQUAL(888, iscl1);

	iscl1 = VP.AbsMax(Array1, 1, 10);
	CHECK_EQUAL(6677, iscl1);

	Array1.Resize(0);
	iscl1 = VP.AbsMax(Array1, 1, 10);
}

// Tests the AbsMax function for single-site
TEST(VpAbsMax_FloatS)
{
	FloatS1D Array1(10);
	Array1[0] = 4.0;
	Array1[1] = 66.0;
	Array1[2] = 133.0;
	Array1[3] = 1.0;
	Array1[4] = 76.0;
	Array1[5] = -6677.0;
	Array1[6] = 77.0;
	Array1[7] = 88.0;
	Array1[8] = -888.0;
	Array1[9] = 7.0;

	const UnsignedS Incr1 = 2;
	FloatS iscl1 = VP.AbsMax(Array1, Incr1, 5);
	CHECK_EQUAL(888.0, iscl1);

	iscl1 = VP.AbsMax(Array1, 1, 10);
	CHECK_EQUAL(6677.0, iscl1);

	Array1.Resize(0);
	iscl1 = VP.AbsMax(Array1, 1, 10);
}

// Tests the AbsMax function for multi-site
TEST(VpAbsMax_FloatM)
{
	FloatM1D Array1(10);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		Array1[*si][0] = 4.0;
		Array1[*si][1] = 66.0;
		Array1[*si][2] = 133.0;
		Array1[*si][3] = 1.0;
		Array1[*si][4] = 76.0;
		Array1[*si][5] = -6677.0;
		Array1[*si][6] = 77.0;
		Array1[*si][7] = 88.0;
		Array1[*si][8] = -888.0;
		Array1[*si][9] = 7.0;
	}
	const UnsignedS Incr1 = 2;
	FloatM iscl1 = VP.AbsMax(Array1, Incr1, 5);
	CHECK_EQUAL(888.0, iscl1);

	iscl1 = VP.AbsMax(Array1, 1, 10);
	CHECK_EQUAL(6677.0, iscl1);

	Array1.Resize(0);
	iscl1 = VP.AbsMax(Array1, 1, 10);
}

// Tests the AbsMin function for single-site
TEST(VpAbsMin_UnsignedS)
{
	UnsignedS1D Array1(10);
	Array1[0] = 4;
	Array1[1] = 66;
	Array1[2] = 133;
	Array1[3] = 1;
	Array1[4] = 76;
	Array1[5] = 6677;
	Array1[6] = 77;
	Array1[7] = 88;
	Array1[8] = 888;
	Array1[9] = 7;

	const UnsignedS Incr1 = 2;
	UnsignedS iscl1 = VP.AbsMin(Array1, Incr1, 5);
	CHECK_EQUAL(4, iscl1);

	iscl1 = VP.AbsMin(Array1, 1, 10);
	CHECK_EQUAL(1, iscl1);

	Array1.Resize(0);
	iscl1 = VP.AbsMin(Array1, 1, 10);
}

// Tests the AbsMin function for multi-site
TEST(VpAbsMin_UnsignedM)
{
	UnsignedM1D Array1(10);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		Array1[*si][0] = 4;
		Array1[*si][1] = 66;
		Array1[*si][2] = 133;
		Array1[*si][3] = 1;
		Array1[*si][4] = 76;
		Array1[*si][5] = 6677;
		Array1[*si][6] = 77;
		Array1[*si][7] = 88;
		Array1[*si][8] = 888;
		Array1[*si][9] = 7;
	}
	const UnsignedS Incr1 = 2;
	UnsignedM iscl1 = VP.AbsMin(Array1, Incr1, 5);
	CHECK_EQUAL(4, iscl1);

	iscl1 = VP.AbsMin(Array1, 1, 10);
	CHECK_EQUAL(1, iscl1);

	Array1.Resize(0);
	iscl1 = VP.AbsMin(Array1, 1, 10);
}

// Tests the AbsMin function for single-site
TEST(VpAbsMin_IntS)
{
	IntS1D Array1(10);
	Array1[0] = 4;
	Array1[1] = 66;
	Array1[2] = 133;
	Array1[3] = 1;
	Array1[4] = 76;
	Array1[5] = -6677;
	Array1[6] = 77;
	Array1[7] = 88;
	Array1[8] = -888;
	Array1[9] = 7;

	const UnsignedS Incr1 = 2;
	IntS iscl1 = VP.AbsMin(Array1, Incr1, 5);
	CHECK_EQUAL(4, iscl1);

	iscl1 = VP.AbsMin(Array1, 1, 10);
	CHECK_EQUAL(1, iscl1);

	Array1.Resize(0);
	iscl1 = VP.AbsMin(Array1, 1, 10);
}

// Tests the AbsMin function for multi-site
TEST(VpAbsMin_IntM)
{
	IntM1D Array1(10);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		Array1[*si][0] = 4;
		Array1[*si][1] = 66;
		Array1[*si][2] = 133;
		Array1[*si][3] = 1;
		Array1[*si][4] = 76;
		Array1[*si][5] = -6677;
		Array1[*si][6] = 77;
		Array1[*si][7] = 88;
		Array1[*si][8] = -888;
		Array1[*si][9] = 7;
	}
	const UnsignedS Incr1 = 2;
	IntM iscl1 = VP.AbsMin(Array1, Incr1, 5);
	CHECK_EQUAL(4, iscl1);

	iscl1 = VP.AbsMin(Array1, 1, 10);
	CHECK_EQUAL(1, iscl1);

	Array1.Resize(0);
	iscl1 = VP.AbsMin(Array1, 1, 10);
}

// Tests the AbsMin function for single-site
TEST(VpAbsMin_FloatS)
{
	FloatS1D Array1(10);
	Array1[0] = 4.0;
	Array1[1] = 66.0;
	Array1[2] = 133.0;
	Array1[3] = 1.0;
	Array1[4] = 76.0;
	Array1[5] = -6677.0;
	Array1[6] = 77.0;
	Array1[7] = 88.0;
	Array1[8] = -888.0;
	Array1[9] = 7.0;

	const UnsignedS Incr1 = 2;
	FloatS iscl1 = VP.AbsMin(Array1, Incr1, 5);
	CHECK_EQUAL(4.0, iscl1);

	iscl1 = VP.AbsMin(Array1, 1, 10);
	CHECK_EQUAL(1.0, iscl1);

	Array1.Resize(0);
	iscl1 = VP.AbsMin(Array1, 1, 10);
}

// Tests the AbsMin function for multi-site
TEST(VpAbsMin_FloatM)
{
	FloatM1D Array1(10);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		Array1[*si][0] = 4.0;
		Array1[*si][1] = 66.0;
		Array1[*si][2] = 133.0;
		Array1[*si][3] = 1.0;
		Array1[*si][4] = 76.0;
		Array1[*si][5] = -6677.0;
		Array1[*si][6] = 77.0;
		Array1[*si][7] = 88.0;
		Array1[*si][8] = -888.0;
		Array1[*si][9] = 7.0;
	}
	const UnsignedS Incr1 = 2;
	FloatM iscl1 = VP.AbsMin(Array1, Incr1, 5);
	CHECK_EQUAL(4.0, iscl1);

	iscl1 = VP.AbsMin(Array1, 1, 10);
	CHECK_EQUAL(1.0, iscl1);

	Array1.Resize(0);
	iscl1 = VP.AbsMin(Array1, 1, 10);
}

// Tests the IndexMax function for single-site
TEST(VpIndexMax_UnsignedS)
{
	UnsignedS1D Array1(10);
	Array1[0] = 4;
	Array1[1] = 66;
	Array1[2] = 133;
	Array1[3] = 1;
	Array1[4] = 76;
	Array1[5] = 6677;
	Array1[6] = 77;
	Array1[7] = 88;
	Array1[8] = 888;
	Array1[9] = 7;

	const UnsignedS Incr1 = 2;
	UnsignedS iscl1 = VP.IndexMax(Array1, Incr1, 5);
	CHECK_EQUAL(8, iscl1);

	iscl1 = VP.IndexMax(Array1, 1, 10);
	CHECK_EQUAL(5, iscl1);

	Array1.Resize(0);
	iscl1 = VP.IndexMax(Array1, 1, 10);
}

// Tests the IndexMax function for multi-site
TEST(VpIndexMax_UnsignedM)
{
	UnsignedM1D Array1(10);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		Array1[*si][0] = 4;
		Array1[*si][1] = 66;
		Array1[*si][2] = 133;
		Array1[*si][3] = 1;
		Array1[*si][4] = 76;
		Array1[*si][5] = 6677;
		Array1[*si][6] = 77;
		Array1[*si][7] = 88;
		Array1[*si][8] = 888;
		Array1[*si][9] = 7;
	}
	const UnsignedS Incr1 = 2;
	UnsignedM iscl1 = VP.IndexMax(Array1, Incr1, 5);
	CHECK_EQUAL(8, iscl1);

	iscl1 = VP.IndexMax(Array1, 1, 10);
	CHECK_EQUAL(5, iscl1);

	Array1.Resize(0);
	iscl1 = VP.IndexMax(Array1, 1, 10);
}

// Tests the IndexMax function for single-site
TEST(VpIndexMax_IntS)
{
	IntS1D Array1(10);
	Array1[0] = 4;
	Array1[1] = 66;
	Array1[2] = 133;
	Array1[3] = 1;
	Array1[4] = 76;
	Array1[5] = -6677;
	Array1[6] = 77;
	Array1[7] = 88;
	Array1[8] = -888;
	Array1[9] = 7;

	const UnsignedS Incr1 = 2;
	UnsignedS iscl1 = VP.IndexMax(Array1, Incr1, 5);
	CHECK_EQUAL(2, iscl1);

	iscl1 = VP.IndexMax(Array1, 1, 10);
	CHECK_EQUAL(2, iscl1);

	Array1.Resize(0);
	iscl1 = VP.IndexMax(Array1, 1, 10);
}

// Tests the IndexMax function for multi-site
TEST(VpIndexMax_IntM)
{
	IntM1D Array1(10);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		Array1[*si][0] = 4;
		Array1[*si][1] = 66;
		Array1[*si][2] = 133;
		Array1[*si][3] = 1;
		Array1[*si][4] = 76;
		Array1[*si][5] = -6677;
		Array1[*si][6] = 77;
		Array1[*si][7] = 88;
		Array1[*si][8] = -888;
		Array1[*si][9] = 7;
	}
	const UnsignedS Incr1 = 2;
	UnsignedM iscl1 = VP.IndexMax(Array1, Incr1, 5);
	CHECK_EQUAL(2, iscl1);

	iscl1 = VP.IndexMax(Array1, 1, 10);
	CHECK_EQUAL(2, iscl1);

	Array1.Resize(0);
	iscl1 = VP.IndexMax(Array1, 1, 10);
}

// Tests the IndexMax function for single-site
TEST(VpIndexMax_FloatS)
{
	FloatS1D Array1(10);
	Array1[0] = 4.0;
	Array1[1] = 66.0;
	Array1[2] = 133.0;
	Array1[3] = 1.0;
	Array1[4] = 76.0;
	Array1[5] = -6677.0;
	Array1[6] = 77.0;
	Array1[7] = 88.0;
	Array1[8] = -888.0;
	Array1[9] = 7.0;

	const UnsignedS Incr1 = 2;
	UnsignedS iscl1 = VP.IndexMax(Array1, Incr1, 5);
	CHECK_EQUAL(2, iscl1);

	iscl1 = VP.IndexMax(Array1, 1, 10);
	CHECK_EQUAL(2, iscl1);

	Array1.Resize(0);
	iscl1 = VP.IndexMax(Array1, 1, 10);
}

// Tests the IndexMax function for multi-site
TEST(VpIndexMax_FloatM)
{
	FloatM1D Array1(10);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		Array1[*si][0] = 4.0;
		Array1[*si][1] = 66.0;
		Array1[*si][2] = 133.0;
		Array1[*si][3] = 1.0;
		Array1[*si][4] = 76.0;
		Array1[*si][5] = -6677.0;
		Array1[*si][6] = 77.0;
		Array1[*si][7] = 88.0;
		Array1[*si][8] = -888.0;
		Array1[*si][9] = 7.0;
	}
	const UnsignedS Incr1 = 2;
	UnsignedM iscl1 = VP.IndexMax(Array1, Incr1, 5);
	CHECK_EQUAL(2, iscl1);

	iscl1 = VP.IndexMax(Array1, 1, 10);
	CHECK_EQUAL(2, iscl1);

	Array1.Resize(0);
	iscl1 = VP.IndexMax(Array1, 1, 10);
}

// Tests the IndexMin function for single-site
TEST(VpIndexMin_UnsignedS)
{
	UnsignedS1D Array1(10);
	Array1[0] = 4;
	Array1[1] = 66;
	Array1[2] = 133;
	Array1[3] = 1;
	Array1[4] = 76;
	Array1[5] = 6677;
	Array1[6] = 77;
	Array1[7] = 88;
	Array1[8] = 888;
	Array1[9] = 7;

	const UnsignedS Incr1 = 2;
	UnsignedS iscl1 = VP.IndexMin(Array1, Incr1, 5);
	CHECK_EQUAL(0, iscl1);

	iscl1 = VP.IndexMin(Array1, 1, 10);
	CHECK_EQUAL(3, iscl1);

	Array1.Resize(0);
	iscl1 = VP.IndexMin(Array1, 1, 10);
}

// Tests the IndexMin function for multi-site
TEST(VpIndexMin_UnsignedM)
{
	UnsignedM1D Array1(10);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		Array1[*si][0] = 4;
		Array1[*si][1] = 66;
		Array1[*si][2] = 133;
		Array1[*si][3] = 1;
		Array1[*si][4] = 76;
		Array1[*si][5] = 6677;
		Array1[*si][6] = 77;
		Array1[*si][7] = 88;
		Array1[*si][8] = 888;
		Array1[*si][9] = 7;
	}
	const UnsignedS Incr1 = 2;
	UnsignedM iscl1 = VP.IndexMin(Array1, Incr1, 5);
	CHECK_EQUAL(0, iscl1);

	iscl1 = VP.IndexMin(Array1, 1, 10);
	CHECK_EQUAL(3, iscl1);

	Array1.Resize(0);
	iscl1 = VP.IndexMin(Array1, 1, 10);
}

// Tests the IndexMin function for single-site
TEST(VpIndexMin_IntS)
{
	IntS1D Array1(10);
	Array1[0] = 4;
	Array1[1] = 66;
	Array1[2] = 133;
	Array1[3] = 1;
	Array1[4] = 76;
	Array1[5] = -6677;
	Array1[6] = 77;
	Array1[7] = 88;
	Array1[8] = -888;
	Array1[9] = 7;

	const UnsignedS Incr1 = 2;
	UnsignedS iscl1 = VP.IndexMin(Array1, Incr1, 5);
	CHECK_EQUAL(8, iscl1);

	iscl1 = VP.IndexMin(Array1, 1, 10);
	CHECK_EQUAL(5, iscl1);

	Array1.Resize(0);
	iscl1 = VP.IndexMin(Array1, 1, 10);
}

// Tests the IndexMin function for multi-site
TEST(VpIndexMin_IntM)
{
	IntM1D Array1(10);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		Array1[*si][0] = 4;
		Array1[*si][1] = 66;
		Array1[*si][2] = 133;
		Array1[*si][3] = 1;
		Array1[*si][4] = 76;
		Array1[*si][5] = -6677;
		Array1[*si][6] = 77;
		Array1[*si][7] = 88;
		Array1[*si][8] = -888;
		Array1[*si][9] = 7;
	}
	const UnsignedS Incr1 = 2;
	UnsignedM iscl1 = VP.IndexMin(Array1, Incr1, 5);
	CHECK_EQUAL(8, iscl1);

	iscl1 = VP.IndexMin(Array1, 1, 10);
	CHECK_EQUAL(5, iscl1);

	Array1.Resize(0);
	iscl1 = VP.IndexMin(Array1, 1, 10);
}

// Tests the IndexMin function for single-site
TEST(VpIndexMin_FloatS)
{
	FloatS1D Array1(10);
	Array1[0] = 4.0;
	Array1[1] = 66.0;
	Array1[2] = 133.0;
	Array1[3] = 1.0;
	Array1[4] = 76.0;
	Array1[5] = -6677.0;
	Array1[6] = 77.0;
	Array1[7] = 88.0;
	Array1[8] = -888.0;
	Array1[9] = 7.0;

	const UnsignedS Incr1 = 2;
	UnsignedS iscl1 = VP.IndexMin(Array1, Incr1, 5);
	CHECK_EQUAL(8, iscl1);

	iscl1 = VP.IndexMin(Array1, 1, 10);
	CHECK_EQUAL(5, iscl1);

	Array1.Resize(0);
	iscl1 = VP.IndexMin(Array1, 1, 10);
}

// Tests the IndexMin function for multi-site
TEST(VpIndexMin_FloatM)
{
	FloatM1D Array1(10);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		Array1[*si][0] = 4.0;
		Array1[*si][1] = 66.0;
		Array1[*si][2] = 133.0;
		Array1[*si][3] = 1.0;
		Array1[*si][4] = 76.0;
		Array1[*si][5] = -6677.0;
		Array1[*si][6] = 77.0;
		Array1[*si][7] = 88.0;
		Array1[*si][8] = -888.0;
		Array1[*si][9] = 7.0;
	}
	const UnsignedS Incr1 = 2;
	UnsignedM iscl1 = VP.IndexMin(Array1, Incr1, 5);
	CHECK_EQUAL(8, iscl1);

	iscl1 = VP.IndexMin(Array1, 1, 10);
	CHECK_EQUAL(5, iscl1);

	Array1.Resize(0);
	iscl1 = VP.IndexMin(Array1, 1, 10);
}


// Tests the IndexAbsMax function for single-site
TEST(VpIndexAbsMax_UnsignedS)
{
	UnsignedS1D Array1(10);
	Array1[0] = 4;
	Array1[1] = 66;
	Array1[2] = 133;
	Array1[3] = 1;
	Array1[4] = 76;
	Array1[5] = 6677;
	Array1[6] = 77;
	Array1[7] = 88;
	Array1[8] = 888;
	Array1[9] = 7;

	const UnsignedS Incr1 = 2;
	UnsignedS iscl1 = VP.IndexAbsMax(Array1, Incr1, 5);
	CHECK_EQUAL(8, iscl1);

	iscl1 = VP.IndexAbsMax(Array1, 1, 10);
	CHECK_EQUAL(5, iscl1);

	Array1.Resize(0);
	iscl1 = VP.IndexAbsMax(Array1, 1, 10);
}

// Tests the IndexAbsMax function for multi-site
TEST(VpIndexAbsMax_UnsignedM)
{
	UnsignedM1D Array1(10);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		Array1[*si][0] = 4;
		Array1[*si][1] = 66;
		Array1[*si][2] = 133;
		Array1[*si][3] = 1;
		Array1[*si][4] = 76;
		Array1[*si][5] = 6677;
		Array1[*si][6] = 77;
		Array1[*si][7] = 88;
		Array1[*si][8] = 888;
		Array1[*si][9] = 7;
	}
	const UnsignedS Incr1 = 2;
	UnsignedM iscl1 = VP.IndexAbsMax(Array1, Incr1, 5);
	CHECK_EQUAL(8, iscl1);

	iscl1 = VP.IndexAbsMax(Array1, 1, 10);
	CHECK_EQUAL(5, iscl1);

	Array1.Resize(0);
	iscl1 = VP.IndexAbsMax(Array1, 1, 10);
}

// Tests the IndexAbsMax function for single-site
TEST(VpIndexAbsMax_IntS)
{
	IntS1D Array1(10);
	Array1[0] = 4;
	Array1[1] = 66;
	Array1[2] = 133;
	Array1[3] = 1;
	Array1[4] = 76;
	Array1[5] = -6677;
	Array1[6] = 77;
	Array1[7] = 88;
	Array1[8] = -888;
	Array1[9] = 7;

	const UnsignedS Incr1 = 2;
	UnsignedS iscl1 = VP.IndexAbsMax(Array1, Incr1, 5);
	CHECK_EQUAL(8, iscl1);

	iscl1 = VP.IndexAbsMax(Array1, 1, 10);
	CHECK_EQUAL(5, iscl1);

	Array1.Resize(0);
	iscl1 = VP.IndexAbsMax(Array1, 1, 10);
}

// Tests the IndexAbsMax function for multi-site
TEST(VpIndexAbsMax_IntM)
{
	IntM1D Array1(10);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		Array1[*si][0] = 4;
		Array1[*si][1] = 66;
		Array1[*si][2] = 133;
		Array1[*si][3] = 1;
		Array1[*si][4] = 76;
		Array1[*si][5] = -6677;
		Array1[*si][6] = 77;
		Array1[*si][7] = 88;
		Array1[*si][8] = -888;
		Array1[*si][9] = 7;
	}
	const UnsignedS Incr1 = 2;
	UnsignedM iscl1 = VP.IndexAbsMax(Array1, Incr1, 5);
	CHECK_EQUAL(8, iscl1);

	iscl1 = VP.IndexAbsMax(Array1, 1, 10);
	CHECK_EQUAL(5, iscl1);

	Array1.Resize(0);
	iscl1 = VP.IndexAbsMax(Array1, 1, 10);
}

// Tests the IndexAbsMax function for single-site
TEST(VpIndexAbsMax_FloatS)
{
	FloatS1D Array1(10);
	Array1[0] = 4.0;
	Array1[1] = 66.0;
	Array1[2] = 133.0;
	Array1[3] = 1.0;
	Array1[4] = 76.0;
	Array1[5] = -6677.0;
	Array1[6] = 77.0;
	Array1[7] = 88.0;
	Array1[8] = -888.0;
	Array1[9] = 7.0;

	const UnsignedS Incr1 = 2;
	UnsignedS iscl1 = VP.IndexAbsMax(Array1, Incr1, 5);
	CHECK_EQUAL(8, iscl1);

	iscl1 = VP.IndexAbsMax(Array1, 1, 10);
	CHECK_EQUAL(5, iscl1);

	Array1.Resize(0);
	iscl1 = VP.IndexAbsMax(Array1, 1, 10);
}

// Tests the IndexAbsMax function for multi-site
TEST(VpIndexAbsMax_FloatM)
{
	FloatM1D Array1(10);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		Array1[*si][0] = 4.0;
		Array1[*si][1] = 66.0;
		Array1[*si][2] = 133.0;
		Array1[*si][3] = 1.0;
		Array1[*si][4] = 76.0;
		Array1[*si][5] = -6677.0;
		Array1[*si][6] = 77.0;
		Array1[*si][7] = 88.0;
		Array1[*si][8] = -888.0;
		Array1[*si][9] = 7.0;
	}
	const UnsignedS Incr1 = 2;
	UnsignedM iscl1 = VP.IndexAbsMax(Array1, Incr1, 5);
	CHECK_EQUAL(8, iscl1);

	iscl1 = VP.IndexAbsMax(Array1, 1, 10);
	CHECK_EQUAL(5, iscl1);

	Array1.Resize(0);
	iscl1 = VP.IndexAbsMax(Array1, 1, 10);
}

// Tests the IndexAbsMin function for single-site
TEST(VpIndexAbsMin_UnsignedS)
{
	UnsignedS1D Array1(10);
	Array1[0] = 4;
	Array1[1] = 66;
	Array1[2] = 133;
	Array1[3] = 1;
	Array1[4] = 76;
	Array1[5] = 6677;
	Array1[6] = 77;
	Array1[7] = 88;
	Array1[8] = 888;
	Array1[9] = 7;

	const UnsignedS Incr1 = 2;
	UnsignedS iscl1 = VP.IndexAbsMin(Array1, Incr1, 5);
	CHECK_EQUAL(0, iscl1);

	iscl1 = VP.IndexAbsMin(Array1, 1, 10);
	CHECK_EQUAL(3, iscl1);

	Array1.Resize(0);
	iscl1 = VP.IndexAbsMin(Array1, 1, 10);
}

// Tests the IndexAbsMin function for multi-site
TEST(VpIndexAbsMin_UnsignedM)
{
	UnsignedM1D Array1(10);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		Array1[*si][0] = 4;
		Array1[*si][1] = 66;
		Array1[*si][2] = 133;
		Array1[*si][3] = 1;
		Array1[*si][4] = 76;
		Array1[*si][5] = 6677;
		Array1[*si][6] = 77;
		Array1[*si][7] = 88;
		Array1[*si][8] = 888;
		Array1[*si][9] = 7;
	}
	const UnsignedS Incr1 = 2;
	UnsignedM iscl1 = VP.IndexAbsMin(Array1, Incr1, 5);
	CHECK_EQUAL(0, iscl1);

	iscl1 = VP.IndexAbsMin(Array1, 1, 10);
	CHECK_EQUAL(3, iscl1);

	Array1.Resize(0);
	iscl1 = VP.IndexAbsMin(Array1, 1, 10);
}

// Tests the IndexAbsMin function for single-site
TEST(VpIndexAbsMin_IntS)
{
	IntS1D Array1(10);
	Array1[0] = 4;
	Array1[1] = 66;
	Array1[2] = 133;
	Array1[3] = 1;
	Array1[4] = 76;
	Array1[5] = -6677;
	Array1[6] = 77;
	Array1[7] = 88;
	Array1[8] = -888;
	Array1[9] = 7;

	const UnsignedS Incr1 = 2;
	UnsignedS iscl1 = VP.IndexAbsMin(Array1, Incr1, 5);
	CHECK_EQUAL(0, iscl1);

	iscl1 = VP.IndexAbsMin(Array1, 1, 10);
	CHECK_EQUAL(3, iscl1);

	Array1.Resize(0);
	iscl1 = VP.IndexAbsMin(Array1, 1, 10);
}

// Tests the IndexAbsMin function for multi-site
TEST(VpIndexAbsMin_IntM)
{
	IntM1D Array1(10);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		Array1[*si][0] = 4;
		Array1[*si][1] = 66;
		Array1[*si][2] = 133;
		Array1[*si][3] = 1;
		Array1[*si][4] = 76;
		Array1[*si][5] = -6677;
		Array1[*si][6] = 77;
		Array1[*si][7] = 88;
		Array1[*si][8] = -888;
		Array1[*si][9] = 7;
	}
	const UnsignedS Incr1 = 2;
	UnsignedM iscl1 = VP.IndexAbsMin(Array1, Incr1, 5);
	CHECK_EQUAL(0, iscl1);

	iscl1 = VP.IndexAbsMin(Array1, 1, 10);
	CHECK_EQUAL(3, iscl1);

	Array1.Resize(0);
	iscl1 = VP.IndexAbsMin(Array1, 1, 10);
}

// Tests the IndexAbsMin function for single-site
TEST(VpIndexAbsMin_FloatS)
{
	FloatS1D Array1(10);
	Array1[0] = 4.0;
	Array1[1] = 66.0;
	Array1[2] = 133.0;
	Array1[3] = 1.0;
	Array1[4] = 76.0;
	Array1[5] = -6677.0;
	Array1[6] = 77.0;
	Array1[7] = 88.0;
	Array1[8] = -888.0;
	Array1[9] = 7.0;

	const UnsignedS Incr1 = 2;
	UnsignedS iscl1 = VP.IndexAbsMin(Array1, Incr1, 5);
	CHECK_EQUAL(0, iscl1);

	iscl1 = VP.IndexAbsMin(Array1, 1, 10);
	CHECK_EQUAL(3, iscl1);

	Array1.Resize(0);
	iscl1 = VP.IndexAbsMin(Array1, 1, 10);
}

// Tests the IndexAbsMin function for multi-site
TEST(VpIndexAbsMin_FloatM)
{
	FloatM1D Array1(10);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		Array1[*si][0] = 4.0;
		Array1[*si][1] = 66.0;
		Array1[*si][2] = 133.0;
		Array1[*si][3] = 1.0;
		Array1[*si][4] = 76.0;
		Array1[*si][5] = -6677.0;
		Array1[*si][6] = 77.0;
		Array1[*si][7] = 88.0;
		Array1[*si][8] = -888.0;
		Array1[*si][9] = 7.0;
	}
	const UnsignedS Incr1 = 2;
	UnsignedM iscl1 = VP.IndexAbsMin(Array1, Incr1, 5);
	CHECK_EQUAL(0, iscl1);

	iscl1 = VP.IndexAbsMin(Array1, 1, 10);
	CHECK_EQUAL(3, iscl1);

	Array1.Resize(0);
	iscl1 = VP.IndexAbsMin(Array1, 1, 10);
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
