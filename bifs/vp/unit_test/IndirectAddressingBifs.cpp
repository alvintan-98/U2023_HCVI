#include "BaseObjSupport.h"
#include "Unison.h"
#include "unit_test/LtxSutMacros.h"
#include <math.h>

using namespace std;


// Tests the Gather function for single-site
TEST(VpGather_UnsignedS)
{
	UnsignedS1D table_array(6);
	table_array[0] = 10;
	table_array[1] = 20;
	table_array[2] = 30;
	table_array[3] = 40;
	table_array[4] = 50;
	table_array[5] = 60;

	UnsignedS1D array1(6);
	array1[0] = 0;
	array1[1] = 1;
	array1[2] = 2;
	array1[3] = 3;
	array1[4] = 4;
	array1[5] = 5;

	UnsignedS1D array2(6);
	UnsignedS1D Result_calc(6);
	Result_calc[0] = 10;
	Result_calc[1] = 20;
	Result_calc[2] = 30;
	Result_calc[3] = 40;
	Result_calc[4] = 50;
	Result_calc[5] = 60;

	VP.Gather(table_array,array1, 1, array2, 1, 6);
	CHECK_ARRAY_EQUAL(Result_calc, array2, 6);

	array1[5] = 22;
	VP.Gather(table_array,array1, 1, array2, 1, 6);

	table_array.Resize(0);
	VP.Gather(table_array,array1, 1, array2, 1, 6);
}

// Tests the Gather function for multi-site
TEST(VpGather_UnsignedM)
{
	UnsignedM1D table_array(6);
	UnsignedM1D array1(6);
	UnsignedM1D array2(6);
	UnsignedM1D array4(6);
	UnsignedM1D Result_calc(6);

	for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
	{
		table_array[*si][0] = 10;
		table_array[*si][1] = 20;
		table_array[*si][2] = 30;
		table_array[*si][3] = 40;
		table_array[*si][4] = 50;
		table_array[*si][5] = 60;
	
		array1[*si][0] = 0;
		array1[*si][1] = 1;
		array1[*si][2] = 2;
		array1[*si][3] = 3;
		array1[*si][4] = 4;
		array1[*si][5] = 5;

		array4[*si][0] = 0;
		array4[*si][1] = 11;
		array4[*si][2] = 22;
		array4[*si][3] = 34;
		array4[*si][4] = 44;
		array4[*si][5] = 56;
	
		Result_calc[*si][0] = 10;
		Result_calc[*si][1] = 20;
		Result_calc[*si][2] = 30;
		Result_calc[*si][3] = 40;
		Result_calc[*si][4] = 50;
		Result_calc[*si][5] = 60;
	}
	VP.Gather(table_array,array1, 1, array2, 1, 6);
	CHECK_ARRAY_EQUAL(Result_calc, array2, 6);

	VP.Gather(table_array,array4, 1, array2, 1, 6);
	VP.Gather(table_array,array1, 1, array2, 1, 6);

	table_array.Resize(0);
	VP.Gather(table_array,array1, 1, array2, 1, 6);
}

// Tests the Gather function for single-site
TEST(VpGather_IntS)
{
	IntS1D table_array(6);
	table_array[0] = -10;
	table_array[1] = 20;
	table_array[2] = -30;
	table_array[3] = 40;
	table_array[4] = -50;
	table_array[5] = 60;

	UnsignedS1D array1(6);
	array1[0] = 0;
	array1[1] = 1;
	array1[2] = 2;
	array1[3] = 3;
	array1[4] = 4;
	array1[5] = 5;

	IntS1D array2(6);
	IntS1D Result_calc(6);
	Result_calc[0] = -10;
	Result_calc[1] = 20;
	Result_calc[2] = -30;
	Result_calc[3] = 40;
	Result_calc[4] = -50;
	Result_calc[5] = 60;

	VP.Gather(table_array,array1, 1, array2, 1, 6);
	CHECK_ARRAY_EQUAL(Result_calc, array2, 6);

	array1[5] = 22;
	VP.Gather(table_array,array1, 1, array2, 1, 6);

	table_array.Resize(0);
	VP.Gather(table_array,array1, 1, array2, 1, 6);
}

// Tests the Gather function for multi-site
TEST(VpGather_IntM)
{
	IntM1D table_array(6);
	UnsignedM1D array1(6);
	IntM1D array2(6);
	UnsignedM1D array4(6);
	IntM1D Result_calc(6);

	for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
	{
		table_array[*si][0] = -10;
		table_array[*si][1] = -20;
		table_array[*si][2] = -30;
		table_array[*si][3] = 40;
		table_array[*si][4] = 50;
		table_array[*si][5] = 60;
	
		array1[*si][0] = 0;
		array1[*si][1] = 1;
		array1[*si][2] = 2;
		array1[*si][3] = 3;
		array1[*si][4] = 4;
		array1[*si][5] = 5;

		array4[*si][0] = 0;
		array4[*si][1] = 11;
		array4[*si][2] = 22;
		array4[*si][3] = 34;
		array4[*si][4] = 44;
		array4[*si][5] = 56;
	
		Result_calc[*si][0] = -10;
		Result_calc[*si][1] = -20;
		Result_calc[*si][2] = -30;
		Result_calc[*si][3] = 40;
		Result_calc[*si][4] = 50;
		Result_calc[*si][5] = 60;
	}
	VP.Gather(table_array,array1, 1, array2, 1, 6);
	CHECK_ARRAY_EQUAL(Result_calc, array2, 6);

	VP.Gather(table_array,array4, 1, array2, 1, 6);
	VP.Gather(table_array,array1, 1, array2, 1, 6);

	table_array.Resize(0);
	VP.Gather(table_array,array1, 1, array2, 1, 6);
}

// Tests the Gather function for single-site
TEST(VpGather_FloatS)
{
	FloatS1D table_array(6);
	table_array[0] = -10.6;
	table_array[1] = 20.6;
	table_array[2] = -30.6;
	table_array[3] = 40.6;
	table_array[4] = -50.6;
	table_array[5] = 60.6;

	UnsignedS1D array1(6);
	array1[0] = 0;
	array1[1] = 1;
	array1[2] = 2;
	array1[3] = 3;
	array1[4] = 4;
	array1[5] = 5;

	FloatS1D array2(6);
	FloatS1D Result_calc(6);
	Result_calc[0] = -10.6;
	Result_calc[1] = 20.6;
	Result_calc[2] = -30.6;
	Result_calc[3] = 40.6;
	Result_calc[4] = -50.6;
	Result_calc[5] = 60.6;

	VP.Gather(table_array,array1, 1, array2, 1, 6);
	CHECK_ARRAY_EQUAL(Result_calc, array2, 6);

	array1[5] = 22;
	VP.Gather(table_array,array1, 1, array2, 1, 6);

	table_array.Resize(0);
	VP.Gather(table_array,array1, 1, array2, 1, 6);
}

// Tests the Gather function for multi-site
TEST(VpGather_FloatM)
{
	FloatM1D table_array(6);
	UnsignedM1D array1(6);
	FloatM1D array2(6);
	UnsignedM1D array4(6);
	FloatM1D Result_calc(6);

	for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
	{
		table_array[*si][0] = -10.6;
		table_array[*si][1] = -20.6;
		table_array[*si][2] = -30.6;
		table_array[*si][3] = 40.6;
		table_array[*si][4] = 50.6;
		table_array[*si][5] = 60.6;
	
		array1[*si][0] = 0;
		array1[*si][1] = 1;
		array1[*si][2] = 2;
		array1[*si][3] = 3;
		array1[*si][4] = 4;
		array1[*si][5] = 5;

		array4[*si][0] = 0;
		array4[*si][1] = 11;
		array4[*si][2] = 22;
		array4[*si][3] = 34;
		array4[*si][4] = 44;
		array4[*si][5] = 56;
	
		Result_calc[*si][0] = -10.6;
		Result_calc[*si][1] = -20.6;
		Result_calc[*si][2] = -30.6;
		Result_calc[*si][3] = 40.6;
		Result_calc[*si][4] = 50.6;
		Result_calc[*si][5] = 60.6;
	}
	VP.Gather(table_array,array1, 1, array2, 1, 6);
	CHECK_ARRAY_EQUAL(Result_calc, array2, 6);

	VP.Gather(table_array,array4, 1, array2, 1, 6);
	VP.Gather(table_array,array1, 1, array2, 1, 6);

	table_array.Resize(0);
	VP.Gather(table_array,array1, 1, array2, 1, 6);
}




//------------------------------------------------------------------------------
// 
// Tests the single-site int version of the UTL_VP::Compress BIF.
// 
//------------------------------------------------------------------------------

const int com_Ar1_size = 12;
const int com_Ar2_size = 8;
const int com_Ar3_size = 16;


const int com_i_array1[com_Ar1_size] = { -3, 1, 1, -5, 1, 1, 9, 1, 1 , -4, 1, 1};

const int com_i_array2[com_Ar2_size] = { 1, 2, 0, 4, 0, 6, 7, 8};

const int com_i_array3[com_Ar3_size] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};


TEST(Compress_IntS)
{
	cout << endl<<"Compress_IntS"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	IntS1D Array1(com_Ar1_size);
	IntS1D Array2(com_Ar2_size);		
	IntS1D Result(com_Ar3_size);		

	unsigned int i;
	for (i = 0; i < com_Ar1_size; ++i )
	{
		Array1[i] = com_i_array1[i];	
	}

	for (i = 0; i < com_Ar2_size; ++i )
	{
		Array2[i] = com_i_array2[i];
	}

	for (i = 0; i < com_Ar3_size; ++i )
	{
		Result[i] = com_i_array3[i];
	}


	UnsignedS Inc1 = 3, Inc2 = 2, Inc3 = 4; 
	const unsigned int Len = 4;		

	

	//////////////////////
	// Errors 
	// Error Check (invalid len)
	VP.Compress(Array1, Inc1, Array2, Inc2, Result, Inc3, 0);	


	IntS1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.Compress(EmptyArray, Inc1, Array2, Inc2, Result, Inc3, Len);	
	VP.Compress(Array1, Inc1, EmptyArray, Inc2, Result, Inc3, Len);		
	VP.Compress(Array1, Inc1, Array2, Inc2, EmptyArray, Inc3, Len);	
	
	// Error Check (invalid increments)
	VP.Compress(Array1, 0, Array2, Inc2, Result, Inc3, Len);			
	VP.Compress(Array1, Inc1, Array2, 0, Result, Inc3, Len);			
	VP.Compress(Array1, Inc1, Array2, Inc2, Result, 0, Len);			

	// Error Check (invalid count of elements)
	VP.Compress(Array1, 18, Array2, Inc2, Result, Inc3, Len);	
	VP.Compress(Array1, Inc1, Array2, 19, Result, Inc3, Len);		

	//////////////////////
	// 

	VP.Compress(Array1, Inc1, Array2, Inc2, Result, Inc3, Len);			


	const int result[com_Ar3_size] = { -3, 2, 3, 4, -4, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};

	for( int i = 0; i < com_Ar3_size; ++ i)
		CHECK_EQUAL(result[i], Result[i]);
			
}

//------------------------------------------------------------------------------
// 
// Tests the single-site unsigned version of the UTL_VP::Compress BIF.
// 
//------------------------------------------------------------------------------

const unsigned int com_ui_array1[com_Ar1_size] = { 38, 1, 1, 7, 1, 1, 9, 1, 1 , 4, 1, 1};

const unsigned int com_ui_array2[com_Ar2_size] = { 0, 2, 0, 4, 0, 6, 7, 8};

const unsigned int com_ui_array3[com_Ar3_size] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};


TEST(Compress_UnsignedS)
{
	cout << endl<<"Compress_UnsignedS"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	UnsignedS1D Array1(com_Ar1_size);
	UnsignedS1D Array2(com_Ar2_size);		
	UnsignedS1D Result(com_Ar3_size);		

	unsigned int i;
	for (i = 0; i < com_Ar1_size; ++i )
	{
		Array1[i] = com_ui_array1[i];	
	}

	for (i = 0; i < com_Ar2_size; ++i )
	{
		Array2[i] = com_ui_array2[i];
	}

	for (i = 0; i < com_Ar3_size; ++i )
	{
		Result[i] = com_ui_array3[i];
	}


	UnsignedS Inc1 = 3, Inc2 = 2, Inc3 = 4; 
	const unsigned int Len = 4;		

	

	//////////////////////
	// Errors 
	// Error Check (invalid len)
	VP.Compress(Array1, Inc1, Array2, Inc2, Result, Inc3, 0);	


	UnsignedS1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.Compress(EmptyArray, Inc1, Array2, Inc2, Result, Inc3, Len);	
	VP.Compress(Array1, Inc1, EmptyArray, Inc2, Result, Inc3, Len);		
	VP.Compress(Array1, Inc1, Array2, Inc2, EmptyArray, Inc3, Len);	

	// Error Check (invalid increments)
	VP.Compress(Array1, 0, Array2, Inc2, Result, Inc3, Len);			
	VP.Compress(Array1, Inc1, Array2, 0, Result, Inc3, Len);			
	VP.Compress(Array1, Inc1, Array2, Inc2, Result, 0, Len);			


	// Error Check (invalid count of elements)
	VP.Compress(Array1, 18, Array2, Inc2, Result, Inc3, Len);	
	VP.Compress(Array1, Inc1, Array2, 19, Result, Inc3, Len);		

	//////////////////////
	// 

	VP.Compress(Array1, Inc1, Array2, Inc2, Result, Inc3, Len);			


	const unsigned int result[com_Ar3_size] = { 4, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};

	for( int i = 0; i < com_Ar3_size; ++ i)
		CHECK_EQUAL(result[i], Result[i]);
			
}

//------------------------------------------------------------------------------
// 
// Tests the single-site double version of the UTL_VP::Compress BIF.
// 
//------------------------------------------------------------------------------

const double com_d_array1[com_Ar1_size] = { -1.1, 1, 1, -5.5, 1, 1, 9.6, 1, 1 , -4.6, 1, 1};

const double com_d_array2[com_Ar2_size] = { 0, 2, 0, 4, 0, 6, 0, 8};

const double com_d_array3[com_Ar3_size] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};


TEST(Compress_FloatS)
{
	cout << endl<<"Compress_FloatS"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	FloatS1D Array1(com_Ar1_size);
	FloatS1D Array2(com_Ar2_size);		
	FloatS1D Result(com_Ar3_size);		

	unsigned int i;
	for (i = 0; i < com_Ar1_size; ++i )
	{
		Array1[i] = com_d_array1[i];	
	}

	for (i = 0; i < com_Ar2_size; ++i )
	{
		Array2[i] = com_d_array2[i];
	}

	for (i = 0; i < com_Ar3_size; ++i )
	{
		Result[i] = com_d_array3[i];
	}


	UnsignedS Inc1 = 3, Inc2 = 2, Inc3 = 4; 
	const unsigned int Len = 4;		

	

	//////////////////////
	// Errors 
	// Error Check (invalid len)
	VP.Compress(Array1, Inc1, Array2, Inc2, Result, Inc3, 0);	


	FloatS1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.Compress(EmptyArray, Inc1, Array2, Inc2, Result, Inc3, Len);	
	VP.Compress(Array1, Inc1, EmptyArray, Inc2, Result, Inc3, Len);		
	VP.Compress(Array1, Inc1, Array2, Inc2, EmptyArray, Inc3, Len);	

	// Error Check (invalid increments)
	VP.Compress(Array1, 0, Array2, Inc2, Result, Inc3, Len);			
	VP.Compress(Array1, Inc1, Array2, 0, Result, Inc3, Len);			
	VP.Compress(Array1, Inc1, Array2, Inc2, Result, 0, Len);			


	// Error Check (invalid count of elements)
	VP.Compress(Array1, 18, Array2, Inc2, Result, Inc3, Len);	
	VP.Compress(Array1, Inc1, Array2, 19, Result, Inc3, Len);		

	//////////////////////
	// 

	VP.Compress(Array1, Inc1, Array2, Inc2, Result, Inc3, Len);			

	for( int i = 0; i < com_Ar3_size; ++ i)
		CHECK_EQUAL(com_d_array3[i], Result[i]);
			
}
//------------------------------------------------------------------------------
// 
// Tests the multi-site int version of the UTL_VP::Compress BIF.
// 
//------------------------------------------------------------------------------

TEST(Compress_IntM)
{
	cout << endl<<"Compress_IntM"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	IntM1D Array1(com_Ar1_size);
	IntM1D Array2(com_Ar2_size);		
	IntM1D Result(com_Ar3_size);		

	unsigned int i;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		for (i = 0; i < com_Ar1_size; ++i )
		{
			Array1[*si1][i] = com_i_array1[i];	
		}
	
		for (i = 0; i < com_Ar2_size; ++i )
		{
			Array2[*si1][i] = com_i_array2[i];
		}
	
		for (i = 0; i < com_Ar3_size; ++i )
		{
			Result[*si1][i] = com_i_array3[i];
		}
	}


	UnsignedS Inc1 = 3, Inc2 = 2, Inc3 = 4; 
	const unsigned int Len = 4;		

	

	//////////////////////
	// Errors 
	// Error Check (invalid len)
	VP.Compress(Array1, Inc1, Array2, Inc2, Result, Inc3, 0);	


	IntM1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.Compress(EmptyArray, Inc1, Array2, Inc2, Result, Inc3, Len);	
	VP.Compress(Array1, Inc1, EmptyArray, Inc2, Result, Inc3, Len);		
	VP.Compress(Array1, Inc1, Array2, Inc2, EmptyArray, Inc3, Len);	

	// Error Check (invalid increments)
	VP.Compress(Array1, 0, Array2, Inc2, Result, Inc3, Len);			
	VP.Compress(Array1, Inc1, Array2, 0, Result, Inc3, Len);			
	VP.Compress(Array1, Inc1, Array2, Inc2, Result, 0, Len);			


	// Error Check (invalid count of elements)
	VP.Compress(Array1, 18, Array2, Inc2, Result, Inc3, Len);	
	VP.Compress(Array1, Inc1, Array2, 19, Result, Inc3, Len);		

	//////////////////////
	// 

	VP.Compress(Array1, Inc1, Array2, Inc2, Result, Inc3, Len);			


	const int result[com_Ar3_size] = { -3, 2, 3, 4, -4, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		for( int i = 0; i < com_Ar3_size; ++ i)
			CHECK_EQUAL(result[i], Result[*si1][i]);
	}
			
}

//------------------------------------------------------------------------------
// 
// Tests the multi-site unsigned version of the UTL_VP::Compress BIF.
// 
//------------------------------------------------------------------------------

TEST(Compress_UnsignedM)
{
	cout << endl<<"Compress_UnsignedM"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	UnsignedM1D Array1(com_Ar1_size);
	UnsignedM1D Array2(com_Ar2_size);		
	UnsignedM1D Result(com_Ar3_size);		

	unsigned int i;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		for (i = 0; i < com_Ar1_size; ++i )
		{
			Array1[*si1][i] = com_ui_array1[i];	
		}
	
		for (i = 0; i < com_Ar2_size; ++i )
		{
			Array2[*si1][i] = com_ui_array2[i];
		}
	
		for (i = 0; i < com_Ar3_size; ++i )
		{
			Result[*si1][i] = com_ui_array3[i];
		}
	}


	UnsignedS Inc1 = 3, Inc2 = 2, Inc3 = 4; 
	const unsigned int Len = 4;		

	

	//////////////////////
	// Errors 
	// Error Check (invalid len)
	VP.Compress(Array1, Inc1, Array2, Inc2, Result, Inc3, 0);	


	UnsignedM1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.Compress(EmptyArray, Inc1, Array2, Inc2, Result, Inc3, Len);	
	VP.Compress(Array1, Inc1, EmptyArray, Inc2, Result, Inc3, Len);		
	VP.Compress(Array1, Inc1, Array2, Inc2, EmptyArray, Inc3, Len);	

	// Error Check (invalid increments)
	VP.Compress(Array1, 0, Array2, Inc2, Result, Inc3, Len);			
	VP.Compress(Array1, Inc1, Array2, 0, Result, Inc3, Len);			
	VP.Compress(Array1, Inc1, Array2, Inc2, Result, 0, Len);			


	// Error Check (invalid count of elements)
	VP.Compress(Array1, 18, Array2, Inc2, Result, Inc3, Len);	
	VP.Compress(Array1, Inc1, Array2, 19, Result, Inc3, Len);		

	//////////////////////
	// 

	VP.Compress(Array1, Inc1, Array2, Inc2, Result, Inc3, Len);			


	const unsigned int result[com_Ar3_size] = { 4, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for( int i = 0; i < com_Ar3_size; ++ i)
			CHECK_EQUAL(result[i], Result[*si1][i]);
	}
			
}

//------------------------------------------------------------------------------
// 
// Tests the multi-site double version of the UTL_VP::Compress BIF.
// 
//------------------------------------------------------------------------------


TEST(Compress_FloatM)
{
	cout << endl<<"Compress_FloatM"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	FloatM1D Array1(com_Ar1_size);
	FloatM1D Array2(com_Ar2_size);		
	FloatM1D Result(com_Ar3_size);		

	unsigned int i;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		for (i = 0; i < com_Ar1_size; ++i )
		{
			Array1[*si1][i] = com_d_array1[i];	
		}
	
		for (i = 0; i < com_Ar2_size; ++i )
		{
			Array2[*si1][i] = com_d_array2[i];
		}
	
		for (i = 0; i < com_Ar3_size; ++i )
		{
			Result[*si1][i] = com_d_array3[i];
		}
	}


	UnsignedS Inc1 = 3, Inc2 = 2, Inc3 = 4; 
	const unsigned int Len = 4;		

	

	//////////////////////
	// Errors 
	// Error Check (invalid len)
	VP.Compress(Array1, Inc1, Array2, Inc2, Result, Inc3, 0);	


	FloatM1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.Compress(EmptyArray, Inc1, Array2, Inc2, Result, Inc3, Len);	
	VP.Compress(Array1, Inc1, EmptyArray, Inc2, Result, Inc3, Len);		
	VP.Compress(Array1, Inc1, Array2, Inc2, EmptyArray, Inc3, Len);	

	// Error Check (invalid increments)
	VP.Compress(Array1, 0, Array2, Inc2, Result, Inc3, Len);			
	VP.Compress(Array1, Inc1, Array2, 0, Result, Inc3, Len);			
	VP.Compress(Array1, Inc1, Array2, Inc2, Result, 0, Len);			

	// Error Check (invalid count of elements)
	VP.Compress(Array1, 18, Array2, Inc2, Result, Inc3, Len);	
	VP.Compress(Array1, Inc1, Array2, 19, Result, Inc3, Len);		

	//////////////////////
	// 

	VP.Compress(Array1, Inc1, Array2, Inc2, Result, Inc3, Len);			

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		for( int i = 0; i < com_Ar3_size; ++ i)
			CHECK_EQUAL(com_d_array3[i], Result[*si1][i]);
	}
			
}

//------------------------------------------------------------------------------
// 
// Tests the single-site int version of the UTL_VP::Scatter BIF.
// 
//------------------------------------------------------------------------------

const int scat_Ar1_size = 12;
const int scat_ArInd_size = 8;
const int scat_Ar3_size = 8;


const int scat_i_array1[scat_Ar1_size] = { -3, 1, 1, -5, 1, 1, 9, 1, 1 , -4, 1, 1};

const unsigned int scat_i_ind[scat_ArInd_size] = { 0, 0, 2, 0, 2, 0, 4, 5};

const int scat_i_array3[scat_Ar3_size] = { 1, 2, 3, 4, 5, 6, 7, 8};


TEST(Scatter_IntS)
{
	cout << endl<<"Scatter_IntS"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	IntS1D Array1(scat_Ar1_size);
	UnsignedS1D IndArray(scat_ArInd_size);
	IntS1D Array3(scat_Ar3_size);	

	unsigned int i;
	for (i = 0; i < scat_Ar1_size; ++i )
	{
		Array1[i] = scat_i_array1[i];	
	}
	for (i = 0; i < scat_ArInd_size; ++i )
	{
		IndArray[i] = scat_i_ind[i];	
	}
	for (i = 0; i < scat_Ar3_size; ++i )
	{
		Array3[i] = scat_i_array3[i];
	}


	UnsignedS Inc1 = 3, Inc2 = 2; 
	const unsigned int Len = 4;		

	//////////////////////
	// Errors 
	// Error Check (invalid len)
	VP.Scatter(Array1, Inc1, IndArray, Inc2, Array3, 0);	


	IntS1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.Scatter(EmptyArray, Inc1, IndArray, Inc2, Array3, Len);	
	VP.Scatter(Array1, Inc1, EmptyArray, Inc2, Array3, Len);		
	VP.Scatter(Array1, Inc1, IndArray, Inc2, EmptyArray, Len);	
	
	// Error Check (invalid increments)
	VP.Scatter(Array1, 0, IndArray, Inc2, Array3, Len);			
	VP.Scatter(Array1, Inc1, IndArray, 0, Array3, Len);			

	// Error Check (invalid count of elements)
	VP.Scatter(Array1, 8, IndArray, Inc2, Array3, Len);	
	VP.Scatter(Array1, Inc1, IndArray, 9, Array3, Len);		

	//////////////////////
	// 

	VP.Scatter(Array1, Inc1, IndArray, Inc2, Array3, Len);			

	const int Ind[Len - 1] = {0,2,4};	
	const int result[Len - 1] = {-3,9,-4};	


	unsigned int j;
	for( int i = 0; i < scat_Ar3_size ; ++ i){		

		for( j = 0; j < Len - 1 ; ++j){				
		if(i == Ind[j] )
			break;
		}

		if(j == Len - 1)
			CHECK_EQUAL(scat_i_array3[i], Array3[i]);
		else
			CHECK_EQUAL(result[j], Array3[i]);
	}

			
}

//------------------------------------------------------------------------------
// 
// Tests the single-site unsigned version of the UTL_VP::Scatter BIF.
// 
//------------------------------------------------------------------------------

const unsigned int scat_ui_array1[scat_Ar1_size] = { 3, 1, 1, 5, 1, 1, 7, 1, 1 , 9, 1, 1};

const unsigned int scat_ui_ind[scat_ArInd_size] = { 0, 0, 2, 0, 2, 0, 4, 5};

const unsigned int scat_ui_array3[scat_Ar3_size] = { 1, 2, 3, 4, 5, 6, 7, 8};


TEST(Scatter_UnsignedS)
{
	cout << endl<<"Scatter_UnsignedS"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	UnsignedS1D Array1(scat_Ar1_size);
	UnsignedS1D IndArray(scat_ArInd_size);
	UnsignedS1D Array3(scat_Ar3_size);	

	unsigned int i;
	for (i = 0; i < scat_Ar1_size; ++i )
	{
		Array1[i] = scat_ui_array1[i];	
	}
	for (i = 0; i < scat_ArInd_size; ++i )
	{
		IndArray[i] = scat_ui_ind[i];	
	}
	for (i = 0; i < scat_Ar3_size; ++i )
	{
		Array3[i] = scat_ui_array3[i];
	}


	UnsignedS Inc1 = 3, Inc2 = 2; 
	const unsigned int Len = 4;		

	//////////////////////
	// Errors 
	// Error Check (invalid len)
	VP.Scatter(Array1, Inc1, IndArray, Inc2, Array3, 0);	


	UnsignedS1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.Scatter(EmptyArray, Inc1, IndArray, Inc2, Array3, Len);	
	VP.Scatter(Array1, Inc1, EmptyArray, Inc2, Array3, Len);		
	VP.Scatter(Array1, Inc1, IndArray, Inc2, EmptyArray, Len);		

	// Error Check (invalid increments)
	VP.Scatter(Array1, 0, IndArray, Inc2, Array3, Len);			
	VP.Scatter(Array1, Inc1, IndArray, 0, Array3, Len);			

	// Error Check (invalid count of elements)
	VP.Scatter(Array1, 8, IndArray, Inc2, Array3, Len);	
	VP.Scatter(Array1, Inc1, IndArray, 9, Array3, Len);		

	//////////////////////
	// 

	VP.Scatter(Array1, Inc1, IndArray, Inc2, Array3, Len);			

	const int Ind[Len - 1] = {0,2,4};	
	const int result[Len - 1] = {3,7,9};	

	
	unsigned int j;
	for( int i = 0; i < scat_Ar3_size ; ++ i){		

		for( j = 0; j < Len - 1 ; ++j){				
		if(i == Ind[j] )
			break;
		}

		if(j == Len - 1)
			CHECK_EQUAL(scat_ui_array3[i], Array3[i]);
		else
			CHECK_EQUAL(result[j], Array3[i]);
	}

			
}

//------------------------------------------------------------------------------
// 
// Tests the single-site double version of the UTL_VP::Scatter BIF.
// 
//------------------------------------------------------------------------------

const double scat_d_array1[scat_Ar1_size] = { -3.23, 1, 1, -5.58, 1, 1, 9.65, 1, 1 , -4.54, 1, 1};

const unsigned int scat_d_ind[scat_ArInd_size] = { 4, 0, 3, 0, 2, 0, 0, 5};

const double scat_d_array3[scat_Ar3_size] = { 1, 2, 3, 4, 5, 6, 7, 8};


TEST(Scatter_FloatS)
{
	cout << endl<<"Scatter_FloatS"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	FloatS1D Array1(scat_Ar1_size);
	UnsignedS1D IndArray(scat_ArInd_size);
	FloatS1D Array3(scat_Ar3_size);	

	unsigned int i;
	for (i = 0; i < scat_Ar1_size; ++i )
	{
		Array1[i] = scat_d_array1[i];	
	}
	for (i = 0; i < scat_ArInd_size; ++i )
	{
		IndArray[i] = scat_d_ind[i];	
	}
	for (i = 0; i < scat_Ar3_size; ++i )
	{
		Array3[i] = scat_d_array3[i];
	}


	UnsignedS Inc1 = 3, Inc2 = 2; 
	const unsigned int Len = 4;		

	//////////////////////
	// Errors 
	// Error Check (invalid len)
	VP.Scatter(Array1, Inc1, IndArray, Inc2, Array3, 0);	


	FloatS1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.Scatter(EmptyArray, Inc1, IndArray, Inc2, Array3, Len);	
	VP.Scatter(Array1, Inc1, EmptyArray, Inc2, Array3, Len);		
	VP.Scatter(Array1, Inc1, IndArray, Inc2, EmptyArray, Len);	

	// Error Check (invalid increments)
	VP.Scatter(Array1, 0, IndArray, Inc2, Array3, Len);			
	VP.Scatter(Array1, Inc1, IndArray, 0, Array3, Len);			

	// Error Check (invalid count of elements)
	VP.Scatter(Array1, 8, IndArray, Inc2, Array3, Len);	
	VP.Scatter(Array1, Inc1, IndArray, 9, Array3, Len);		

	//////////////////////
	// 

	VP.Scatter(Array1, Inc1, IndArray, Inc2, Array3, Len);			

	
	unsigned int j;
	for( int i = 0; i < scat_Ar3_size ; ++ i){		

		for( j = 0; j < Len ; ++j){				
		if(i == scat_d_ind[j*Inc2] )
			break;
		}

		if(j == Len )
			CHECK_EQUAL(scat_d_array3[i], Array3[i]);
		else
			CHECK_EQUAL(scat_d_array1[j*Inc1], Array3[i]);
	}
	
			
}


//------------------------------------------------------------------------------
// 
// Tests the multi-site int version of the UTL_VP::Scatter BIF.
// 
//------------------------------------------------------------------------------

TEST(Scatter_IntM)
{
	cout << endl<<"Scatter_IntM"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	IntM1D Array1(scat_Ar1_size);
	UnsignedM1D IndArray(scat_ArInd_size);
	IntM1D Array3(scat_Ar3_size);	

	unsigned int i;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for (i = 0; i < scat_Ar1_size; ++i )
		{
			Array1[*si1][i] = scat_i_array1[i];	
		}
		for (i = 0; i < scat_ArInd_size; ++i )
		{
			IndArray[*si1][i] = scat_i_ind[i];	
		}
		for (i = 0; i < scat_Ar3_size; ++i )
		{
			Array3[*si1][i] = scat_i_array3[i];
		}
	}


	UnsignedS Inc1 = 3, Inc2 = 2; 
	const unsigned int Len = 4;		

	//////////////////////
	// Errors 
	// Error Check (invalid len)
	VP.Scatter(Array1, Inc1, IndArray, Inc2, Array3, 0);	


	IntM1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.Scatter(EmptyArray, Inc1, IndArray, Inc2, Array3, Len);	
	VP.Scatter(Array1, Inc1, EmptyArray, Inc2, Array3, Len);		
	VP.Scatter(Array1, Inc1, IndArray, Inc2, EmptyArray, Len);	
	
	// Error Check (invalid increments)
	VP.Scatter(Array1, 0, IndArray, Inc2, Array3, Len);			
	VP.Scatter(Array1, Inc1, IndArray, 0, Array3, Len);			

	// Error Check (invalid count of elements)
	VP.Scatter(Array1, 8, IndArray, Inc2, Array3, Len);	
	VP.Scatter(Array1, Inc1, IndArray, 9, Array3, Len);		

	//////////////////////
	// 

	VP.Scatter(Array1, Inc1, IndArray, Inc2, Array3, Len);			

	const int Ind[Len - 1] = {0,2,4};	
	const int result[Len - 1] = {-3,9,-4};	


	unsigned int j;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for( int i = 0; i < scat_Ar3_size ; ++ i){		
	
			for( j = 0; j < Len - 1 ; ++j){				
			if(i == Ind[j] )
				break;
			}
	
			if(j == Len - 1)
				CHECK_EQUAL(scat_i_array3[i], Array3[*si1][i]);
			else
				CHECK_EQUAL(result[j], Array3[*si1][i]);
		}
	}

			
}

//------------------------------------------------------------------------------
// 
// Tests the multi-site unsigned version of the UTL_VP::Scatter BIF.
// 
//------------------------------------------------------------------------------

TEST(Scatter_UnsignedM)
{
	cout << endl<<"Scatter_UnsignedM"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	UnsignedM1D Array1(scat_Ar1_size);
	UnsignedM1D IndArray(scat_ArInd_size);
	UnsignedM1D Array3(scat_Ar3_size);	

	unsigned int i;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		for (i = 0; i < scat_Ar1_size; ++i )
		{
			Array1[*si1][i] = scat_ui_array1[i];	
		}
		for (i = 0; i < scat_ArInd_size; ++i )
		{
			IndArray[*si1][i] = scat_ui_ind[i];	
		}
		for (i = 0; i < scat_Ar3_size; ++i )
		{
			Array3[*si1][i] = scat_ui_array3[i];
		}
	}


	UnsignedS Inc1 = 3, Inc2 = 2; 
	const unsigned int Len = 4;		

	//////////////////////
	// Errors 
	// Error Check (invalid len)
	VP.Scatter(Array1, Inc1, IndArray, Inc2, Array3, 0);	


	UnsignedM1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.Scatter(EmptyArray, Inc1, IndArray, Inc2, Array3, Len);	
	VP.Scatter(Array1, Inc1, EmptyArray, Inc2, Array3, Len);		
	VP.Scatter(Array1, Inc1, IndArray, Inc2, EmptyArray, Len);	

	// Error Check (invalid increments)
	VP.Scatter(Array1, 0, IndArray, Inc2, Array3, Len);			
	VP.Scatter(Array1, Inc1, IndArray, 0, Array3, Len);			

	// Error Check (invalid count of elements)
	VP.Scatter(Array1, 8, IndArray, Inc2, Array3, Len);	
	VP.Scatter(Array1, Inc1, IndArray, 9, Array3, Len);		

	//////////////////////
	// 

	VP.Scatter(Array1, Inc1, IndArray, Inc2, Array3, Len);			

	const int Ind[Len - 1] = {0,2,4};	
	const int result[Len - 1] = {3,7,9};	

	
	unsigned int j;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for( int i = 0; i < scat_Ar3_size ; ++ i){		
	
			for( j = 0; j < Len - 1 ; ++j){				
			if(i == Ind[j] )
				break;
			}
	
			if(j == Len - 1)
				CHECK_EQUAL(scat_ui_array3[i], Array3[*si1][i]);
			else
				CHECK_EQUAL(result[j], Array3[*si1][i]);
		}
	}

			
}

//------------------------------------------------------------------------------
// 
// Tests the multi-site double version of the UTL_VP::Scatter BIF.
// 
//------------------------------------------------------------------------------
 

TEST(Scatter_FloatM)
{
	cout << endl<<"Scatter_FloatM"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	FloatM1D Array1(scat_Ar1_size);
	UnsignedM1D IndArray(scat_ArInd_size);
	FloatM1D Array3(scat_Ar3_size);	

	unsigned int i;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for (i = 0; i < scat_Ar1_size; ++i )
		{
			Array1[*si1][i] = scat_d_array1[i];	
		}
		for (i = 0; i < scat_ArInd_size; ++i )
		{
			IndArray[*si1][i] = scat_d_ind[i];	
		}
		for (i = 0; i < scat_Ar3_size; ++i )
		{
			Array3[*si1][i] = scat_d_array3[i];
		}
	}

	UnsignedS Inc1 = 3, Inc2 = 2; 
	const unsigned int Len = 4;		

	//////////////////////
	// Errors 
	// Error Check (invalid len)
	VP.Scatter(Array1, Inc1, IndArray, Inc2, Array3, 0);	


	FloatM1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.Scatter(EmptyArray, Inc1, IndArray, Inc2, Array3, Len);	
	VP.Scatter(Array1, Inc1, EmptyArray, Inc2, Array3, Len);		
	VP.Scatter(Array1, Inc1, IndArray, Inc2, EmptyArray, Len);	

	// Error Check (invalid increments)
	VP.Scatter(Array1, 0, IndArray, Inc2, Array3, Len);			
	VP.Scatter(Array1, Inc1, IndArray, 0, Array3, Len);			

	// Error Check (invalid count of elements)
	VP.Scatter(Array1, 8, IndArray, Inc2, Array3, Len);	
	VP.Scatter(Array1, Inc1, IndArray, 9, Array3, Len);		

	//////////////////////
	// 

	VP.Scatter(Array1, Inc1, IndArray, Inc2, Array3, Len);			

	
	unsigned int j;

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for( int i = 0; i < scat_Ar3_size ; ++ i){		
	
			for( j = 0; j < Len ; ++j){				
			if(i == scat_d_ind[j*Inc2] )
				break;
			}
	
			if(j == Len )
				CHECK_EQUAL(scat_d_array3[i], Array3[*si1][i]);
			else
				CHECK_EQUAL(scat_d_array1[j*Inc1], Array3[*si1][i]);
		}
	}
				
}

//------------------------------------------------------------------------------
// 
// Tests the single-site int version of the UTL_VP::ScatteredAdd BIF.
// 
//------------------------------------------------------------------------------


TEST(ScatteredAdd_IntS)
{
	cout << endl<<"ScatteredAdd_IntS"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	IntS1D Array1(scat_Ar1_size);
	UnsignedS1D IndArray(scat_ArInd_size);
	IntS1D Array3(scat_Ar3_size);	

	unsigned int i;
	for (i = 0; i < scat_Ar1_size; ++i )
	{
		Array1[i] = scat_i_array1[i];	
	}
	for (i = 0; i < scat_ArInd_size; ++i )
	{
		IndArray[i] = scat_i_ind[i];	
	}
	for (i = 0; i < scat_Ar3_size; ++i )
	{
		Array3[i] = scat_i_array3[i];
	}


	UnsignedS Inc1 = 3, Inc2 = 2; 
	const unsigned int Len = 4;		

	//////////////////////
	// Errors 
	// Error Check (invalid len)
	VP.ScatteredAdd(Array1, Inc1, IndArray, Inc2, Array3, 0);	


	// Error Check (invalid increments)
	VP.ScatteredAdd(Array1, 0, IndArray, Inc2, Array3, Len);			
	VP.ScatteredAdd(Array1, Inc1, IndArray, 0, Array3, Len);			

	IntS1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.ScatteredAdd(EmptyArray, Inc1, IndArray, Inc2, Array3, Len);	
	VP.ScatteredAdd(Array1, Inc1, EmptyArray, Inc2, Array3, Len);		
	VP.ScatteredAdd(Array1, Inc1, IndArray, Inc2, EmptyArray, Len);	
	

	// Error Check (invalid count of elements)
	VP.ScatteredAdd(Array1, 8, IndArray, Inc2, Array3, Len);	
	VP.ScatteredAdd(Array1, Inc1, IndArray, 9, Array3, Len);		

	//////////////////////
	// 

	VP.ScatteredAdd(Array1, Inc1, IndArray, Inc2, Array3, Len);			

	const int Ind[Len - 1] = {0,2,4};	
	const int result[Len - 1] = {-2,7,1};	


	unsigned int j;
	for( int i = 0; i < scat_Ar3_size ; ++ i){		

		for( j = 0; j < Len - 1 ; ++j){				
		if(i == Ind[j] )
			break;
		}

		if(j == Len - 1)
			CHECK_EQUAL(scat_i_array3[i], Array3[i]);
		else
			CHECK_EQUAL(result[j], Array3[i]);
	}			
}

//------------------------------------------------------------------------------
// 
// Tests the single-site unsigned version of the UTL_VP::ScatteredAdd BIF.
// 
//------------------------------------------------------------------------------

TEST(ScatteredAdd_UnsignedS)
{
	cout << endl<<"ScatteredAdd_UnsignedS"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	UnsignedS1D Array1(scat_Ar1_size);
	UnsignedS1D IndArray(scat_ArInd_size);
	UnsignedS1D Array3(scat_Ar3_size);	

	unsigned int i;
	for (i = 0; i < scat_Ar1_size; ++i )
	{
		Array1[i] = scat_ui_array1[i];	
	}
	for (i = 0; i < scat_ArInd_size; ++i )
	{
		IndArray[i] = scat_ui_ind[i];	
	}
	for (i = 0; i < scat_Ar3_size; ++i )
	{
		Array3[i] = scat_ui_array3[i];
	}


	UnsignedS Inc1 = 3, Inc2 = 2; 
	const unsigned int Len = 4;		

	//////////////////////
	// Errors 
	// Error Check (invalid len)
	VP.ScatteredAdd(Array1, Inc1, IndArray, Inc2, Array3, 0);	

	// Error Check (invalid increments)
	VP.ScatteredAdd(Array1, 0, IndArray, Inc2, Array3, Len);			
	VP.ScatteredAdd(Array1, Inc1, IndArray, 0, Array3, Len);			

	UnsignedS1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.ScatteredAdd(EmptyArray, Inc1, IndArray, Inc2, Array3, Len);	
	VP.ScatteredAdd(Array1, Inc1, EmptyArray, Inc2, Array3, Len);		
	VP.ScatteredAdd(Array1, Inc1, IndArray, Inc2, EmptyArray, Len);	
	

	// Error Check (invalid count of elements)
	VP.ScatteredAdd(Array1, 8, IndArray, Inc2, Array3, Len);	
	VP.ScatteredAdd(Array1, Inc1, IndArray, 9, Array3, Len);		

	//////////////////////
	// 

	VP.ScatteredAdd(Array1, Inc1, IndArray, Inc2, Array3, Len);			

	const int Ind[Len - 1] = {0,2,4};	
	const int result[Len - 1] = {4,15,14};	

	
	unsigned int j;
	for( int i = 0; i < scat_Ar3_size ; ++ i){		

		for( j = 0; j < Len - 1 ; ++j){				
		if(i == Ind[j] )
			break;
		}

		if(j == Len - 1)
			CHECK_EQUAL(scat_ui_array3[i], Array3[i]);
		else
			CHECK_EQUAL(result[j], Array3[i]);
	}

			
}


//------------------------------------------------------------------------------
// 
// Tests the single-site double version of the UTL_VP::ScatteredAdd BIF.
// 
//------------------------------------------------------------------------------

TEST(ScatteredAdd_FloatS)
{
	cout << endl<<"ScatteredAdd_FloatS"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	FloatS1D Array1(scat_Ar1_size);
	UnsignedS1D IndArray(scat_ArInd_size);
	FloatS1D Array3(scat_Ar3_size);	

	unsigned int i;
	for (i = 0; i < scat_Ar1_size; ++i )
	{
		Array1[i] = scat_d_array1[i];	
	}
	for (i = 0; i < scat_ArInd_size; ++i )
	{
		IndArray[i] = scat_d_ind[i];	
	}
	for (i = 0; i < scat_Ar3_size; ++i )
	{
		Array3[i] = scat_d_array3[i];
	}


	UnsignedS Inc1 = 3, Inc2 = 2; 
	const unsigned int Len = 4;		

	//////////////////////
	// Errors 
	// Error Check (invalid len)
	VP.ScatteredAdd(Array1, Inc1, IndArray, Inc2, Array3, 0);	


	FloatS1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.ScatteredAdd(EmptyArray, Inc1, IndArray, Inc2, Array3, Len);	
	VP.ScatteredAdd(Array1, Inc1, EmptyArray, Inc2, Array3, Len);		
	VP.ScatteredAdd(Array1, Inc1, IndArray, Inc2, EmptyArray, Len);	

	// Error Check (invalid increments)
	VP.ScatteredAdd(Array1, 0, IndArray, Inc2, Array3, Len);			
	VP.ScatteredAdd(Array1, Inc1, IndArray, 0, Array3, Len);			


	// Error Check (invalid count of elements)
	VP.ScatteredAdd(Array1, 8, IndArray, Inc2, Array3, Len);	
	VP.ScatteredAdd(Array1, Inc1, IndArray, 9, Array3, Len);		

	//////////////////////
	// 

	VP.ScatteredAdd(Array1, Inc1, IndArray, Inc2, Array3, Len);			

	
	unsigned int j;
	for( int i = 0; i < scat_Ar3_size ; ++ i){		

		for( j = 0; j < Len ; ++j){				
		if(i == scat_d_ind[j*Inc2] )
			break;
		}

		if(j == Len )
			CHECK_EQUAL(scat_d_array3[i], Array3[i]);
		else
			CHECK_EQUAL(scat_d_array1[j*Inc1] + scat_d_array3[i], Array3[i]);
	}
	
			
}


//------------------------------------------------------------------------------
// 
// Tests the multi-site int version of the UTL_VP::ScatteredAdd BIF.
// 
//------------------------------------------------------------------------------

TEST(ScatteredAdd_IntM)
{
	cout << endl<<"ScatteredAdd_IntS"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	IntM1D Array1(scat_Ar1_size);
	UnsignedM1D IndArray(scat_ArInd_size);
	IntM1D Array3(scat_Ar3_size);	

	unsigned int i;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		for (i = 0; i < scat_Ar1_size; ++i )
		{
			Array1[*si1][i] = scat_i_array1[i];	
		}
		for (i = 0; i < scat_ArInd_size; ++i )
		{
			IndArray[*si1][i] = scat_i_ind[i];	
		}
		for (i = 0; i < scat_Ar3_size; ++i )
		{
			Array3[*si1][i] = scat_i_array3[i];
		}
	}


	UnsignedS Inc1 = 3, Inc2 = 2; 
	const unsigned int Len = 4;		

	//////////////////////
	// Errors 
	// Error Check (invalid len)
	VP.ScatteredAdd(Array1, Inc1, IndArray, Inc2, Array3, 0);	

	// Error Check (invalid increments)
	VP.ScatteredAdd(Array1, 0, IndArray, Inc2, Array3, Len);			
	VP.ScatteredAdd(Array1, Inc1, IndArray, 0, Array3, Len);			

	IntM1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.ScatteredAdd(EmptyArray, Inc1, IndArray, Inc2, Array3, Len);	
	VP.ScatteredAdd(Array1, Inc1, EmptyArray, Inc2, Array3, Len);		
	VP.ScatteredAdd(Array1, Inc1, IndArray, Inc2, EmptyArray, Len);	
	

	// Error Check (invalid count of elements)
	VP.ScatteredAdd(Array1, 8, IndArray, Inc2, Array3, Len);	
	VP.ScatteredAdd(Array1, Inc1, IndArray, 9, Array3, Len);		

	//////////////////////
	// 

	VP.ScatteredAdd(Array1, Inc1, IndArray, Inc2, Array3, Len);			

	const int Ind[Len - 1] = {0,2,4};	
	const int result[Len - 1] = {-2,7,1};	


	unsigned int j;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for( int i = 0; i < scat_Ar3_size ; ++ i){		
	
			for( j = 0; j < Len - 1 ; ++j){				
			if(i == Ind[j] )
				break;
			}
	
			if(j == Len - 1)
				CHECK_EQUAL(scat_i_array3[i], Array3[*si1][i]);
			else
				CHECK_EQUAL(result[j], Array3[*si1][i]);
		}			
	}
}


//------------------------------------------------------------------------------
// 
// Tests the multi-site unsigned version of the UTL_VP::ScatteredAdd BIF.
// 
//------------------------------------------------------------------------------

TEST(ScatteredAdd_UnsignedM)
{
	cout << endl<<"ScatteredAdd_UnsignedM"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	UnsignedM1D Array1(scat_Ar1_size);
	UnsignedM1D IndArray(scat_ArInd_size);
	UnsignedM1D Array3(scat_Ar3_size);	

	unsigned int i;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		for (i = 0; i < scat_Ar1_size; ++i )
		{
			Array1[*si1][i] = scat_ui_array1[i];	
		}
		for (i = 0; i < scat_ArInd_size; ++i )
		{
			IndArray[*si1][i] = scat_ui_ind[i];	
		}
		for (i = 0; i < scat_Ar3_size; ++i )
		{
			Array3[*si1][i] = scat_ui_array3[i];
		}
	}


	UnsignedS Inc1 = 3, Inc2 = 2; 
	const unsigned int Len = 4;		

	//////////////////////
	// Errors 
	// Error Check (invalid len)
	VP.ScatteredAdd(Array1, Inc1, IndArray, Inc2, Array3, 0);	

	// Error Check (invalid increments)
	VP.ScatteredAdd(Array1, 0, IndArray, Inc2, Array3, Len);			
	VP.ScatteredAdd(Array1, Inc1, IndArray, 0, Array3, Len);			


	UnsignedM1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.ScatteredAdd(EmptyArray, Inc1, IndArray, Inc2, Array3, Len);	
	VP.ScatteredAdd(Array1, Inc1, EmptyArray, Inc2, Array3, Len);		
	VP.ScatteredAdd(Array1, Inc1, IndArray, Inc2, EmptyArray, Len);	
	

	// Error Check (invalid count of elements)
	VP.ScatteredAdd(Array1, 8, IndArray, Inc2, Array3, Len);	
	VP.ScatteredAdd(Array1, Inc1, IndArray, 9, Array3, Len);		

	//////////////////////
	// 

	VP.ScatteredAdd(Array1, Inc1, IndArray, Inc2, Array3, Len);			

	const int Ind[Len - 1] = {0,2,4};		
	const int result[Len - 1] = {4,15,14};		

	
	unsigned int j;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for( int i = 0; i < scat_Ar3_size ; ++ i){		
	
			for( j = 0; j < Len - 1 ; ++j){				
			if(i == Ind[j] )
				break;
			}
	
			if(j == Len - 1)
				CHECK_EQUAL(scat_ui_array3[i], Array3[*si1][i]);
			else
				CHECK_EQUAL(result[j], Array3[*si1][i]);
		}
	}

			
}

//------------------------------------------------------------------------------
// 
// Tests the multi-site double version of the UTL_VP::ScatteredAdd BIF.
// 
//------------------------------------------------------------------------------

TEST(ScatteredAdd_FloatM)
{
	cout << endl<<"ScatteredAdd_FloatM"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	FloatM1D Array1(scat_Ar1_size);
	UnsignedM1D IndArray(scat_ArInd_size);
	FloatM1D Array3(scat_Ar3_size);	

	unsigned int i;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for (i = 0; i < scat_Ar1_size; ++i )
		{
			Array1[*si1][i] = scat_d_array1[i];	
		}
		for (i = 0; i < scat_ArInd_size; ++i )
		{
			IndArray[*si1][i] = scat_d_ind[i];	
		}
		for (i = 0; i < scat_Ar3_size; ++i )
		{
			Array3[*si1][i] = scat_d_array3[i];
		}
	}

	UnsignedS Inc1 = 3, Inc2 = 2; 
	const unsigned int Len = 4;		

	//////////////////////
	// Errors 
	// Error Check (invalid len)
	VP.ScatteredAdd(Array1, Inc1, IndArray, Inc2, Array3, 0);	


	FloatM1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.ScatteredAdd(EmptyArray, Inc1, IndArray, Inc2, Array3, Len);	
	VP.ScatteredAdd(Array1, Inc1, EmptyArray, Inc2, Array3, Len);		
	VP.ScatteredAdd(Array1, Inc1, IndArray, Inc2, EmptyArray, Len);	
	
	// Error Check (invalid increments)
	VP.ScatteredAdd(Array1, 0, IndArray, Inc2, Array3, Len);			
	VP.ScatteredAdd(Array1, Inc1, IndArray, 0, Array3, Len);			

	// Error Check (invalid count of elements)
	VP.ScatteredAdd(Array1, 8, IndArray, Inc2, Array3, Len);	
	VP.ScatteredAdd(Array1, Inc1, IndArray, 9, Array3, Len);		

	//////////////////////
	// 

	VP.ScatteredAdd(Array1, Inc1, IndArray, Inc2, Array3, Len);			

	
	unsigned int j;

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for( int i = 0; i < scat_Ar3_size ; ++ i){		
	
			for( j = 0; j < Len ; ++j){				
			if(i == scat_d_ind[j*Inc2] )
				break;
			}
	
			if(j == Len )
				CHECK_EQUAL(scat_d_array3[i], Array3[*si1][i]);
			else				
				CHECK_EQUAL(scat_d_array1[j*Inc1] + scat_d_array3[i], Array3[i]);
		}
	}
				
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

// Testing vector processing function - Merge with FloatS parameters 
// Single site and multi site versions
TEST(VP_Merge_FloatS)
{
    FloatS1D array1(40);
    FloatS1D array2(40);
    FloatS1D array3(40);
    FloatS1D array4(40);
    FloatS1D answer(40);
    FloatS1D emptyArray;

	std::cout << "-------\nStarting VP_Merge_FloatS test\n";

    double  step, value;
    
    int  inc1, inc2, inc3, inc4;

    // Checking call with wrong parameters
    // Parameters Incr1,Incr2,Incr3,Incr4,Len when is zero
    VP.Merge(array1,0, array2,0, array3,0, array4,0,0);
    // When arrays are empty
    VP.Merge(emptyArray,1, emptyArray,1,emptyArray,1,emptyArray,1,40);
    // Checking - Lastindex values must be less than sizes of arrays
    VP.Merge(array1,2,array2,2,array3,2, array4,2,21);
       
    // Cheking single site call
    // Checking with Incr = 1
    inc1   = 1;
    inc2   = 1;
    inc3   = 1;
    inc4   = 1;
    
    array1 = 123.456;
    array2 = 789.012;
    
    // fill 40 elements array with index -20, -19 ...-1 0 1... 18 19
    array3 =   0.0;
    step   =   1.0;
    value  = double((40 / 2) * -1);
    fill_array_d(array3, value, step, 40, 1, 0);    

    // fill 20 elements array with index 20 to 39  with value 123.456
    answer = 789.012;   
    step   =   0.0;
    value  = 123.456; 
    fill_array_d(answer, value, step, 40, 1, (40 / 2));    
    
    array4 = 0.0;
    VP.Merge(array1,inc1,array2,inc2,array3,inc3,array4,inc4,40);
    CHECK_ARRAY_CLOSE(answer,array4,40,0.001);     
   
    // Checking with Incr = 5
    inc1   = 5;
    inc2   = 5;
    inc3   = 5;
    inc4   = 5;
    answer =  0;   
    step   =   0.0;
    value  = 789.012; 
    fill_array_d(answer, value, step, 20, 5, 0);    
    value  = 123.456; 
    fill_array_d(answer, value, step, 40, 5, 20);    
    
    array4 = 0.0;
    VP.Merge(array1,inc1, array2,inc2, array3,inc3, array4,inc4, (40 / inc4));
    CHECK_ARRAY_CLOSE(answer,array4,40,0.001);
    
    // Cheking multy site call
    FloatM1D array1M(40);
    FloatM1D array2M(40);
    FloatM1D array3M(40);
    FloatM1D array4M(40);

    // Checking call with wrong parameters
    // Checking - Lastindex values must be less than sizes of arrays
    VP.Merge(array1M,2,array2M,1,array3M,1, array4M,1,21);

    array1M = array1;
    array2M = array2;
    array3M = array3;

    // initiate answer array
    answer = 789.012;   
    // fill 20 elements array with index 20 to 39  with value 123.456
    step   =   0.0;
    value  = 123.456; 
    fill_array_d(answer, value, step, 40, 1, (40 / 2));    
    
    array4M = 0.0;
    VP.Merge(array1M,1,array2M,1,array3M,1,array4M,1,40);
    
    for (SiteIter si = ActiveSites.Begin();!si.End(); ++si)
	{
    	CHECK_ARRAY_CLOSE(answer, array4M[*si],40,0.001);
	}
}

// Testing vector processing function - Merge with IntS parameters 
// Single site and multi site versions
TEST(VP_Merge_IntS)
{
    IntS1D array1(40);
    IntS1D array2(40);
    IntS1D array3(40);
    IntS1D array4(40);
    IntS1D answer(40);
    IntS1D emptyArray;

	std::cout << "-------\nStarting VP_Merge_IntS test\n";

    int  step, value;
    
    int  inc1, inc2, inc3, inc4;

    // Checking call with wrong parameters
    // Parameters Incr1,Incr2,Incr3,Incr4,Len when is zero
    VP.Merge(array1,0, array2,0, array3,0, array4,0,0);
    // When arrays are empty
    VP.Merge(emptyArray,1, emptyArray,1,emptyArray,1,emptyArray,1,40);
    // Checking - Lastindex values must be less than sizes of arrays
    VP.Merge(array1,2,array2,2,array3,2, array4,2,21);
       
    // Cheking single site call
    // Checking with Incr = 1
    inc1   = 1;
    inc2   = 1;
    inc3   = 1;
    inc4   = 1;
    
    array1 = 123;
    array2 = 789;
    
    // fill 40 elements array with index -20, -19 ...-1 0 1... 18 19
    array3 =   0;
    step   =   1;
    value  = (40 / 2) * -1;
    fill_array_i(array3, value, step, 40, 1, 0);    

    // fill 20 elements array with index 20 to 39  with value 123.456
    answer = 789;   
    step   =   0;
    value  = 123; 
    fill_array_i(answer, value, step, 40, 1, (40 / 2));    
    
    array4 = 0;
    VP.Merge(array1,inc1,array2,inc2,array3,inc3,array4,inc4,40);
    CHECK_ARRAY_EQUAL(answer,array4,40);     
   
    // Checking with Incr = 5
    inc1   = 5;
    inc2   = 5;
    inc3   = 5;
    inc4   = 5;
    answer =  0;   
    step   =   0;
    value  = 789; 
    fill_array_i(answer, value, step, 20, 5, 0);    
    value  = 123; 
    fill_array_i(answer, value, step, 40, 5, 20);    
    
    array4 = 0;
    VP.Merge(array1,inc1, array2,inc2, array3,inc3, array4,inc4, (40 / inc4));
    CHECK_ARRAY_EQUAL(answer,array4,40);
    
    // Cheking multy site call
    IntM1D array1M(40);
    IntM1D array2M(40);
    IntM1D array3M(40);
    IntM1D array4M(40);

    // Checking call with wrong parameters
    // Checking - Lastindex values must be less than sizes of arrays
    VP.Merge(array1M,2,array2M,1,array3M,1, array4M,1,21);

    array1M = array1;
    array2M = array2;
    array3M = array3;

    // initiate answer array
    answer = 789;   
    // fill 20 elements array with index 20 to 39  with value 123.456
    step   =   0;
    value  = 123; 
    fill_array_i(answer, value, step, 40, 1, (40 / 2));    
    
    array4M = 0;
    VP.Merge(array1M,1,array2M,1,array3M,1,array4M,1,40);
    
    for (SiteIter si = ActiveSites.Begin();!si.End(); ++si)
	{
    	CHECK_ARRAY_EQUAL(answer, array4M[*si],40 );
	}
}

// Testing vector processing function - Index with FloatS parameters 
// Single site and multi site versions
TEST(VP_Index_FloatS)
{
	FloatS1D array1(40);
    FloatS1D array2(40);
    FloatS1D array3(40);
    FloatS1D answer(40);
    FloatS1D emptyArray;

	std::cout << "-------\nStarting VP_Index_FloatS test\n";

    double  step, value;
    
    int  inc2, inc3;

    // Checking call with wrong parameters
    // Parameters Incr1,Incr2,Incr3,Incr4,Len when is zero
    VP.Index(array1,array2,0,array3,0,0);
    // When arrays are empty
    VP.Index(emptyArray,emptyArray,1,emptyArray,1,40);
    // Checking - Lastindex values must be less than sizes of arrays
    VP.Index(array1,array2,2,array3,2,21);
    
    // Checking call with wrong indexes
    // index cannot be negative value
    array2 =  2.0;
    array2[1]  = 0.0;
    array2[2] = -1;
    VP.Index(array1,array2,1,array3,1,5);
    // index value must be less than size of array1
    array2[2] = 40; 
    VP.Index(array1,array2,1,array3,1,5);
    
    // Cheking single site call
    // Checking with Incr = 1
    inc2   = 1;
    inc3   = 1;
    
    array1 =  0.0;
    step   =  1.0;
    value  = 10.0;
    // initiate  array1  - 10,11,12,13,14..48,49
    fill_array_d(array1, value, step, 40, 1, 0);    
    
    answer =  0.0;
    step   =  2.0;
    value  = 10.0;
    // intitate answer array - 10,12,14,16,18..
    fill_array_d(answer, value, step, 20, 1, 0);    
     
    array2 = 40.0;
    step   =  2.0;
    value  =  0.0;
    // fill 20 elements array2(indexes) with values - 0,2,4,6,8,10,12..
    fill_array_d(array2, value, step, 20, 1, 0); 
     
    array3 = 0.0;
    VP.Index(array1,array2,inc2,array3,inc3,20);
    CHECK_ARRAY_CLOSE(answer,array3,20,0.001);     

    // Checking with Incr = 5
    inc2   = 5;
    inc3   = 5;
    
    answer     =  0.0;
    answer[0]  = 10.0;
    answer[5]  = 20.0;
    answer[10] = 30.0;
    answer[15] = 40.0;
    
    
    array3 = 0.0;
    VP.Index(array1,array2,inc2,array3,inc3,4);
    CHECK_ARRAY_CLOSE(answer,array3,40,0.001);     
        
    
    // Cheking multy site call
    FloatM1D array1M(40);
    FloatM1D array2M(40);
    FloatM1D array3M(40);

    // Checking call with wrong parameters
    // Checking - Lastindex values must be less than sizes of arrays
    VP.Index(array1M,array2M,2,array3M,1,21);

    array1M = array1;
    array2M = array2;

    // initiate answer array
    answer =  0.0;
    step   =  2.0;
    value  = 10.0;
    // intitate answer array - 10,12,14,16,18..
    fill_array_d(answer, value, step, 20, 1, 0);    
    
    array3M = 0;
    VP.Index(array1M,array2M,1,array3M,1,20);
    
    for (SiteIter si = ActiveSites.Begin();!si.End(); ++si)
	{
    	CHECK_ARRAY_CLOSE(answer, array3M[*si],20,0.001 );
	}
}



// Testing vector processing function - Index with IntS parameters 
// Single site and multi site versions
TEST(VP_Index_IntS)
{
	IntS1D array1(40);
    FloatS1D array2(40);
    IntS1D array3(40);
    IntS1D answer(40);
    IntS1D emptyArray;

	std::cout << "-------\nStarting VP_Index_IntS test\n";

    int  step, value;
    
    int  inc2, inc3;

    // Checking call with wrong parameters
    // Parameters Incr1,Incr2,Incr3,Incr4,Len when is zero
    VP.Index(array1,array2,0,array3,0,0);
    // When arrays are empty
    VP.Index(emptyArray,emptyArray,1,emptyArray,1,40);
    // Checking - Lastindex values must be less than sizes of arrays
    VP.Index(array1,array2,2,array3,2,21);
    
    // Checking call with wrong indexes
    // index cannot be negative value
    array2 =  2.0;
    array2[1]  = 0.0;
    array2[2] = -1;
    VP.Index(array1,array2,1,array3,1,5);
    // index value must be less than size of array1
    array2[2] = 40; 
    VP.Index(array1,array2,1,array3,1,5);
    
    // Cheking single site call
    // Checking with Incr = 1
    inc2   = 1;
    inc3   = 1;
    
    array1 =  0;
    step   =  1;
    value  = 10;
    // initiate  array1  - 10,11,12,13,14..48,49
    fill_array_i(array1, value, step, 40, 1, 0);    
    
    answer =  0;
    step   =  2;
    value  = 10;
    // intitate answer array - 10,12,14,16,18..
    fill_array_i(answer, value, step, 20, 1, 0);    
     
    array2 = 40.0;
    step   =  2;
    value  =  0;
    // fill 20 elements array2(indexes) with values - 0,2,4,6,8,10,12..
    fill_array_d(array2, value, step, 20, 1, 0); 
     
    array3 = 0;
    VP.Index(array1,array2,inc2,array3,inc3,20);
    CHECK_ARRAY_EQUAL(answer,array3,20);     

    // Checking with Incr = 5
    inc2   = 5;
    inc3   = 5;
    
    answer     =  0;
    answer[0]  = 10;
    answer[5]  = 20;
    answer[10] = 30;
    answer[15] = 40;
    
    
    array3 = 0;
    VP.Index(array1,array2,inc2,array3,inc3,4);
    CHECK_ARRAY_EQUAL(answer,array3,40);     
        
    
    // Cheking multy site call
    IntM1D array1M(40);
    FloatM1D array2M(40);
    IntM1D array3M(40);

    // Checking call with wrong parameters
    // Checking - Lastindex values must be less than sizes of arrays
    VP.Index(array1M,array2M,2,array3M,1,21);

    array1M = array1;
    array2M = array2;

    // initiate answer array
    answer =  0;
    step   =  2;
    value  = 10;
    // intitate answer array - 10,12,14,16,18..
    fill_array_i(answer, value, step, 20, 1, 0);    
    
    array3M = 0;
    VP.Index(array1M,array2M,1,array3M,1,20);
    
    for (SiteIter si = ActiveSites.Begin();!si.End(); ++si)
	{
    	CHECK_ARRAY_EQUAL(answer, array3M[*si],20);
	}
}

// Testing vector processing function - Index with UnsignedS parameters 
// Single site and multi site versions
TEST(VP_Index_UnsignedS)
{
	UnsignedS1D array1(40);
    FloatS1D array2(40);
    UnsignedS1D array3(40);
    UnsignedS1D answer(40);
    UnsignedS1D emptyArray;

	std::cout << "-------\nStarting VP_Index_UnsignedS test\n";

    int  step, value;
    
    int  inc2, inc3;

    // Checking call with wrong parameters
    // Parameters Incr1,Incr2,Incr3,Incr4,Len when is zero
    VP.Index(array1,array2,0,array3,0,0);
    // When arrays are empty
    VP.Index(emptyArray,emptyArray,1,emptyArray,1,40);
    // Checking - Lastindex values must be less than sizes of arrays
    VP.Index(array1,array2,2,array3,2,21);
    
    // Checking call with wrong indexes
    // index cannot be negative value
    array2 =  2.0;
    array2[1]  = 0.0;
    array2[2] = -1;
    VP.Index(array1,array2,1,array3,1,5);
    // index value must be less than size of array1
    array2[2] = 40; 
    VP.Index(array1,array2,1,array3,1,5);
    
    // Cheking single site call
    // Checking with Incr = 1
    inc2   = 1;
    inc3   = 1;
    
    array1 =  0;
    step   =  1;
    value  = 10;
    // initiate  array1  - 10,11,12,13,14..48,49
    fill_array_u(array1, value, step, 40, 1, 0);    
    
    answer =  0;
    step   =  2;
    value  = 10;
    // intitate answer array - 10,12,14,16,18..
    fill_array_u(answer, value, step, 20, 1, 0);    
     
    array2 = 40.0;
    step   =  2;
    value  =  0;
    // fill 20 elements array2(indexes) with values - 0,2,4,6,8,10,12..
    fill_array_d(array2, value, step, 20, 1, 0); 
     
    array3 = 0;
    VP.Index(array1,array2,inc2,array3,inc3,20);
    CHECK_ARRAY_EQUAL(answer,array3,20);     

    // Checking with Incr = 5
    inc2   = 5;
    inc3   = 5;
    
    answer     =  0;
    answer[0]  = 10;
    answer[5]  = 20;
    answer[10] = 30;
    answer[15] = 40;
    
    
    array3 = 0;
    VP.Index(array1,array2,inc2,array3,inc3,4);
    CHECK_ARRAY_EQUAL(answer,array3,40);     
        
    
    // Cheking multy site call
    UnsignedM1D array1M(40);
    FloatM1D array2M(40);
    UnsignedM1D array3M(40);

    // Checking call with wrong parameters
    // Checking - Lastindex values must be less than sizes of arrays
    VP.Index(array1M,array2M,2,array3M,1,21);

    array1M = array1;
    array2M = array2;

    // initiate answer array
    answer =  0;
    step   =  2;
    value  = 10;
    // intitate answer array - 10,12,14,16,18..
    fill_array_u(answer, value, step, 20, 1, 0);    
    
    array3M = 0;
    VP.Index(array1M,array2M,1,array3M,1,20);
    
    for (SiteIter si = ActiveSites.Begin();!si.End(); ++si)
	{
    	CHECK_ARRAY_EQUAL(answer, array3M[*si],20);
	}
}


// Testing vector processing function - TableLookup with FloatS parameters 
// Single site and multi site versions
TEST(VP_TableLookup_FloatS)
{
	FloatS1D array1(30);
    FloatS1D array2(40);
    FloatS1D array3(40);
    FloatS1D answer(40);
    FloatS1D emptyArray;

	std::cout << "-------\nStarting VP_TableLookup_FloatS test\n";

    double  step, value;
    double gain,  offset;
    
    int  inc2, inc3;

    // Checking call with wrong parameters
    // Parameters Incr1,Incr2,Incr3,Incr4,Len when is zero
    VP.TableLookup(array1,array2,5,6,0,array3,0,0);
    // When arrays are empty
    VP.TableLookup(emptyArray,emptyArray,5,6,1,emptyArray,1,40);
    // Checking - Lastindex values must be less than sizes of arrays
    VP.TableLookup(array1,array2,5,6,2,array3,2,21);
    
    
    // Cheking single site call

    answer     =   0.0;
    answer[ 0] =  28.95000076;  
    answer[ 1] =  29.56500053; 
    answer[ 2] =  30.18000031;  
    answer[ 3] =  30.79500008;  
    answer[ 4] =  31.40999985;  
    answer[ 5] =  32.02500153;  
    answer[ 6] =  32.63999939;  
    answer[ 7] =  33.25500107;  
    answer[ 8] =  33.87000275;  
    answer[9] =  34.48500061;  
    answer[10] =  35.10000229; 
    answer[11] =  35.71500015;  
    answer[12] =  36.32999802;  
    answer[13] =  36.94499969;  
    answer[14] =  37.56000137;  
    answer[15] =  38.17499924;  
    answer[16] =  38.78999710;  
    answer[17] =  39.40499878;  
    answer[18] =  40.01999664;  
    answer[19] =  40.63499451;  
    answer[20] =  41.24999619;  
    answer[21] =  41.86499786;  
    answer[22] =  42.47999191;  
    answer[23] =  43.09499741;  
    answer[24] =  43.70999146;  
    answer[25] =  44.32498932;  
    answer[26] =  44.93999481;  
    answer[27] =  45.55499268;  
    answer[28] =  46.16999054;  
    answer[29] =  46.78499222;  
    answer[30] =  0.0;   
    answer[31] = 145.00000000; 
      
    inc2   = 1;
    inc3   = 1;
    
    array1 = 0.0;
    step   = 5.0;
    value  = 0.0;
    //array1 initiated by values - 0,5,10,15,20 ...140, 145(29)   
    fill_array_d(array1, value, step, 30, 1, 0);    
      
    array2     =  -5.0;
    array2[31] = 100.0; 
    step       =   0.1;
    value      =   1.0;
    //array2 initiated by values - 1(0), 1.1(1), 1.2(2), 1.3(3), 1.4 ... 3.8(28), 3.9(29), -5(30) 100(31)     
    fill_array_d(array2, value, step, 30, 1, 0);    
      
    array3 = 1234.5678;
    gain   =    1.23;
    offset =    4.56;

    VP.TableLookup(array1,array2,gain,offset,inc2,array3,inc3,32);
    CHECK_ARRAY_CLOSE(answer,array3,32,0.0001);        
    
    // Cheking multy site call
    FloatM1D array1M(30);
    FloatM1D array2M(40);
    FloatM1D array3M(40);

    // Checking call with wrong parameters
    // Checking - Lastindex values must be less than sizes of arrays
    VP.TableLookup(array1M,array2M,5,6,2,array3M,1,21);

    array1M = array1;
    array2M = array2;

    array3M = 1234.5678;
    VP.TableLookup(array1M,array2M,gain,offset,1,array3M,1,32);
    
    for (SiteIter si = ActiveSites.Begin();!si.End(); ++si)
	{
    	CHECK_ARRAY_CLOSE(answer, array3M[*si],32,0.0001 );
	}
}


// Testing vector processing function - TableLookup with IntS parameters 
// Single site and multi site versions
TEST(VP_TableLookup_IntS)
{
	IntS1D array1(30);
    IntS1D array2(40);
    IntS1D array3(40);
    IntS1D answer(40);
    IntS1D emptyArray;

	std::cout << "-------\nStarting VP_TableLookup_IntS test\n";

    int  step, value;
    int gain,  offset;
    
    int  inc2, inc3;

    // Checking call with wrong parameters
    // Parameters Incr1,Incr2,Incr3,Incr4,Len when is zero
    VP.TableLookup(array1,array2,5,6,0,array3,0,0);
    // When arrays are empty
    VP.TableLookup(emptyArray,emptyArray,5,6,1,emptyArray,1,40);
    // Checking - Lastindex values must be less than sizes of arrays
    VP.TableLookup(array1,array2,5,6,2,array3,2,21);
    
    
    // Cheking single site call

    answer     =   0;
    answer[ 0] =  25;   
    answer[ 1] =  30; 
    answer[ 2] =  35;   
    answer[ 3] =  40;   
    answer[ 4] =  45;   
    answer[ 5] =  50;   
    answer[ 6] =  55;   
    answer[ 7] =  60;   
    answer[ 8] =  65;   
    answer[ 9] =  70;  
    answer[10] =  75;  
    answer[11] =  80;   
    answer[12] =  85;   
    answer[13] =  90;   
    answer[14] =  95;   
    answer[15] = 100;   
    answer[16] = 105;   
    answer[17] = 110;   
    answer[18] = 115;   
    answer[19] = 120;   
    answer[20] = 125;   
    answer[21] = 130;   
    answer[22] = 135;   
    answer[23] = 140;   
    answer[24] = 145;   
    answer[25] = 145;   
    answer[26] = 145;   
    answer[27] = 145;   
    answer[28] = 145;   
    answer[29] = 145;   
    answer[30] =  0; 
    answer[31] = 145;
	
      
    inc2   = 1;
    inc3   = 1;
    
    array1 = 0;
    step   = 5;
    value  = 0;
    //array1 initiated by values - 0,5,10,15,20 ...140, 145(29)   
    fill_array_i(array1, value, step, 30, 1, 0);    
      
    array2     =  -5;
    array2[31] = 100; 
    step       =   1;
    value      =   1;
    //array2 initiated by values - 1(0), 2(1), 3(2),4(3) ...29(28),30(29), -5(30), 100(31)     
    fill_array_i(array2, value, step, 30, 1, 0);    
      
    array3 = 1234;
    gain   =    1;
    offset =    4;

    VP.TableLookup(array1,array2,gain,offset,inc2,array3,inc3,32);
    CHECK_ARRAY_EQUAL(answer,array3,32);        

    // Cheking multy site call
    IntM1D array1M(30);
    IntM1D array2M(40);
    IntM1D array3M(40);

    // Checking call with wrong parameters
    // Checking - Lastindex values must be less than sizes of arrays
    VP.TableLookup(array1M,array2M,5,6,2,array3M,1,21);

    array1M = array1;
    array2M = array2;

    array3M = 1234;
    VP.TableLookup(array1M,array2M,gain,offset,1,array3M,1,32);
    
    for (SiteIter si = ActiveSites.Begin();!si.End(); ++si)
	{
    	CHECK_ARRAY_EQUAL(answer, array3M[*si],32);
	}
}


// Testing vector processing function - TableLookup with UnsignedS parameters 
// Single site and multi site versions
TEST(VP_TableLookup_UnsignedS)
{
	UnsignedS1D array1(30);
    UnsignedS1D array2(40);
    UnsignedS1D array3(40);
    UnsignedS1D answer(40);
    UnsignedS1D emptyArray;

	std::cout << "-------\nStarting VP_TableLookup_UnsignedS test\n";

    unsigned int  step, value;
    unsigned int  gain,  offset;
    
    int  inc2, inc3;

    // Checking call with wrong parameters
    // Parameters Incr1,Incr2,Incr3,Incr4,Len when is zero
    VP.TableLookup(array1,array2,5,6,0,array3,0,0);
    // When arrays are empty
    VP.TableLookup(emptyArray,emptyArray,5,6,1,emptyArray,1,40);
    // Checking - Lastindex values must be less than sizes of arrays
    VP.TableLookup(array1,array2,5,6,2,array3,2,21);
    
    
    // Cheking single site call

    answer     =   0;
    answer[ 0] =  25;   
    answer[ 1] =  30; 
    answer[ 2] =  35;   
    answer[ 3] =  40;   
    answer[ 4] =  45;   
    answer[ 5] =  50;   
    answer[ 6] =  55;   
    answer[ 7] =  60;   
    answer[ 8] =  65;   
    answer[ 9] =  70;  
    answer[10] =  75;  
    answer[11] =  80;   
    answer[12] =  85;   
    answer[13] =  90;   
    answer[14] =  95;   
    answer[15] = 100;   
    answer[16] = 105;   
    answer[17] = 110;   
    answer[18] = 115;   
    answer[19] = 120;   
    answer[20] = 125;   
    answer[21] = 130;   
    answer[22] = 135;   
    answer[23] = 140;   
    answer[24] = 145;   
    answer[25] = 145;   
    answer[26] = 145;   
    answer[27] = 145;   
    answer[28] = 145;   
    answer[29] = 145;   
    answer[30] =  25; 
    answer[31] = 145;
	
      
    inc2   = 1;
    inc3   = 1;
    
    array1 = 0;
    step   = 5;
    value  = 0;
    //array1 initiated by values - 0,5,10,15,20 ...140, 145(29)   
    fill_array_u(array1, value, step, 30, 1, 0);    
      
    array2     =  1;
    array2[31] = 100; 
    step       =   1;
    value      =   1;
    //array2 initiated by values - 1(0), 2(1), 3(2),4(3) ...29(28),30(29), 1(30), 100(31)     
    fill_array_u(array2, value, step, 30, 1, 0);    
      
    array3 = 1234;
    gain   =    1;
    offset =    4;

    VP.TableLookup(array1,array2,gain,offset,inc2,array3,inc3,32);
    CHECK_ARRAY_EQUAL(answer,array3,32);        

    // Cheking multy site call
    UnsignedM1D array1M(30);
    UnsignedM1D array2M(40);
    UnsignedM1D array3M(40);

    // Checking call with wrong parameters
    // Checking - Lastindex values must be less than sizes of arrays
    VP.TableLookup(array1M,array2M,5,6,2,array3M,1,21);

    array1M = array1;
    array2M = array2;

    array3M = 1234;
    VP.TableLookup(array1M,array2M,gain,offset,1,array3M,1,32);
    
    for (SiteIter si = ActiveSites.Begin();!si.End(); ++si)
	{
    	CHECK_ARRAY_EQUAL(answer, array3M[*si],32);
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
