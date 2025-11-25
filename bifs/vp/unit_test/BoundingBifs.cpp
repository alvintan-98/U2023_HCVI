#include "BaseObjSupport.h"
#include "Unison.h"
#include "unit_test/LtxSutMacros.h"
#include <math.h>


using namespace std;

//------------------------------------------------------------------------------
// 
// Tests the single-site int version of the UTL_VP::Bound BIF.
// 
//------------------------------------------------------------------------------
 
const int bnd_Ar1_size = 12;
const int bnd_Ar2_size = 8;

const int bnd_i_array1[bnd_Ar1_size] = { -3, 1, 1, -5, 1, 1, 9, 1, 1 , -4, 1, 1};
const int bnd_i_array2[bnd_Ar2_size] = { 1, 0, 2, 0, 3, 0, 4};
const int bnd_i_array3[bnd_Ar2_size] = { 1, 0, -2, 0, 3, 0, 4};


TEST(Bound_IntS)
{
	cout << endl<<"Bound_IntS"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	IntS1D Array1(bnd_Ar1_size);
	IntS1D Array2(bnd_Ar2_size);	
	IntS1D ErrArray(bnd_Ar2_size);	

	int i;
	for (i = 0; i < bnd_Ar1_size; ++i )
	{
		Array1[i] = bnd_i_array1[i];	
	}
	for (i = 0; i < bnd_Ar2_size; ++i )
	{
		Array2[i] = bnd_i_array2[i];
		ErrArray[i] = bnd_i_array3[i];
	}

	
	const unsigned int Len = 4;
	UnsignedS Inc1 = 3, Inc2 = 2, Inc3 = 4; 
	IntS1D OutpurArray(16,0);  

	//////////////////////
	// Errors 


	IntS1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.Bound(EmptyArray, Inc1, Array2, Inc2, OutpurArray, Inc3, Len);		 
	VP.Bound(Array1, Inc1, EmptyArray, Inc2, OutpurArray, Inc3, Len);
	VP.Bound(Array1, Inc1, EmptyArray, Inc2, EmptyArray, Inc3, Len);

	// Error Check (invalid increments)
	VP.Bound(Array1, 0, Array2, Inc2, OutpurArray, Inc3, Len);
	VP.Bound(Array1, Inc1, Array2, 0, OutpurArray, Inc3, Len);
	VP.Bound(Array1, Inc1, Array2, Inc2, OutpurArray, 0, Len);

	// Error Check (invalid len)
	VP.Bound(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, 0);	

	// Error Check (invalid count of elements)
	VP.Bound(Array1, 15, Array2, Inc2, OutpurArray, Inc3, Len);
	VP.Bound(Array1, Inc1, Array2, 17, OutpurArray, Inc3, Len);
	VP.Bound(Array1, Inc1, Array2, Inc2, OutpurArray, 18, 10);

	// Error Check (not positive values in InputArray2)
	VP.Bound(Array1, Inc1, ErrArray, Inc2, OutpurArray, Inc3, Len);

	//////////////////////
	// 

	VP.Bound(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, Len);
	const int result[Len] = {-1,-2,3,-4};
	
	for( int i = 0; i < Len; ++ i)
		CHECK_EQUAL(result[i], OutpurArray[i*Inc3]);
	
}

//------------------------------------------------------------------------------
// 
// Tests the single-site double version of the UTL_VP::Bound BIF.
// 
//------------------------------------------------------------------------------
 
const double bnd_d_array1[bnd_Ar1_size] = { -3.36, 1, 1, -0.5, 1, 1, 0.9, 1, 1 , -4.69, 1, 1};
const double bnd_d_array2[bnd_Ar2_size] = { 0.1, 0, 0.2, 0, 0.3, 0, 4};
const double bnd_d_array3[bnd_Ar2_size] = { 0.1, 0, 0.2, 0, -0.3, 0, 4};


TEST(Bound_FloatS)
{
	cout << endl<<"Bound_FloatS"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	FloatS1D Array1(bnd_Ar1_size);
	FloatS1D Array2(bnd_Ar2_size);	
	FloatS1D ErrArray(bnd_Ar2_size);	

	int i;
	for (i = 0; i < bnd_Ar1_size; ++i )
	{
		Array1[i] = bnd_d_array1[i];	
	}
	for (i = 0; i < bnd_Ar2_size; ++i )
	{
		Array2[i] = bnd_d_array2[i];
		ErrArray[i] = bnd_d_array3[i];
	}

	
	const unsigned int Len = 4;
	UnsignedS Inc1 = 3, Inc2 = 2, Inc3 = 4; 
	FloatS1D OutpurArray(16,0);  

	//////////////////////
	// Errors 


	FloatS1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.Bound(EmptyArray, Inc1, Array2, Inc2, OutpurArray, Inc3, Len);		 
	VP.Bound(Array1, Inc1, EmptyArray, Inc2, OutpurArray, Inc3, Len);
	VP.Bound(Array1, Inc1, EmptyArray, Inc2, EmptyArray, Inc3, Len);

	// Error Check (invalid increments)
	VP.Bound(Array1, 0, Array2, Inc2, OutpurArray, Inc3, Len);
	VP.Bound(Array1, Inc1, Array2, 0, OutpurArray, Inc3, Len);
	VP.Bound(Array1, Inc1, Array2, Inc2, OutpurArray, 0, Len);


	// Error Check (invalid len)
	VP.Bound(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, 0);	

	// Error Check (invalid count of elements)
	VP.Bound(Array1, 15, Array2, Inc2, OutpurArray, Inc3, Len);
	VP.Bound(Array1, Inc1, Array2, 17, OutpurArray, Inc3, Len);
	VP.Bound(Array1, Inc1, Array2, Inc2, OutpurArray, 18, 10);

	// Error Check (not positive values in InputArray2)
	VP.Bound(Array1, Inc1, ErrArray, Inc2, OutpurArray, Inc3, Len);
	//////////////////////
	// 

	
	VP.Bound(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, Len);
	const double result[Len] = {-0.1,-0.2,0.3,-4};
	
	for( int i = 0; i < Len; ++ i)
		CHECK_EQUAL(result[i], OutpurArray[i*Inc3]);
	
}

//------------------------------------------------------------------------------
// 
// Tests the multi-site int version of the UTL_VP::Bound BIF.
// 
//------------------------------------------------------------------------------
 

TEST(Bound_IntM)
{
	cout << endl<<"Bound_IntM"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	IntM1D Array1(bnd_Ar1_size);
	IntM1D Array2(bnd_Ar2_size);	
	IntM1D ErrArray(bnd_Ar2_size);	

	int i;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		for (i = 0; i < bnd_Ar1_size; ++i )
		{
			Array1[*si1][i] = bnd_i_array1[i];	
		}
		for (i = 0; i < bnd_Ar2_size; ++i )
		{
			Array2[*si1][i] = bnd_i_array2[i];
			ErrArray[*si1][i] = bnd_i_array3[i];
		}
	}

	
	const unsigned int Len = 4;
	UnsignedS Inc1 = 3, Inc2 = 2, Inc3 = 4; 
	IntM1D OutpurArray(16,0);  

	//////////////////////
	// Errors 


	IntM1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.Bound(EmptyArray, Inc1, Array2, Inc2, OutpurArray, Inc3, Len);		 
	VP.Bound(Array1, Inc1, EmptyArray, Inc2, OutpurArray, Inc3, Len);
	VP.Bound(Array1, Inc1, EmptyArray, Inc2, EmptyArray, Inc3, Len);

	// Error Check (invalid increments)
	VP.Bound(Array1, 0, Array2, Inc2, OutpurArray, Inc3, Len);
	VP.Bound(Array1, Inc1, Array2, 0, OutpurArray, Inc3, Len);
	VP.Bound(Array1, Inc1, Array2, Inc2, OutpurArray, 0, Len);

	// Error Check (invalid len)
	VP.Bound(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, 0);	

	// Error Check (invalid count of elements)
	VP.Bound(Array1, 15, Array2, Inc2, OutpurArray, Inc3, Len);
	VP.Bound(Array1, Inc1, Array2, 17, OutpurArray, Inc3, Len);
	VP.Bound(Array1, Inc1, Array2, Inc2, OutpurArray, 18, 10);

	// Error Check (not positive values in InputArray2)
	VP.Bound(Array1, Inc1, ErrArray, Inc2, OutpurArray, Inc3, Len);

	//////////////////////
	// 
	
	VP.Bound(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, Len);
	const int result[Len] = {-1,-2,3,-4};	

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		for( int i = 0; i < Len; ++ i)
			CHECK_EQUAL(result[i], OutpurArray[*si1][i*Inc3]);
	}
	
}

//------------------------------------------------------------------------------
// 
// Tests the multi-site double version of the UTL_VP::Bound BIF.
// 
//------------------------------------------------------------------------------
  

TEST(Bound_FloatM)
{
	cout << endl<<"Bound_FloatM"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	FloatM1D Array1(bnd_Ar1_size);
	FloatM1D Array2(bnd_Ar2_size);	
	FloatM1D ErrArray(bnd_Ar2_size);	

	int i;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		for (i = 0; i < bnd_Ar1_size; ++i )
		{
			Array1[*si1][i] = bnd_d_array1[i];	
		}
		for (i = 0; i < bnd_Ar2_size; ++i )
		{
			Array2[*si1][i] = bnd_d_array2[i];
			ErrArray[*si1][i] = bnd_d_array3[i];
		}
	}

	
	const unsigned int Len = 4;
	UnsignedS Inc1 = 3, Inc2 = 2, Inc3 = 4; 
	FloatM1D OutpurArray(16,0);  

	//////////////////////
	// Errors 


	FloatM1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.Bound(EmptyArray, Inc1, Array2, Inc2, OutpurArray, Inc3, Len);		 
	VP.Bound(Array1, Inc1, EmptyArray, Inc2, OutpurArray, Inc3, Len);
	VP.Bound(Array1, Inc1, EmptyArray, Inc2, EmptyArray, Inc3, Len);

	// Error Check (invalid increments)
	VP.Bound(Array1, 0, Array2, Inc2, OutpurArray, Inc3, Len);
	VP.Bound(Array1, Inc1, Array2, 0, OutpurArray, Inc3, Len);
	VP.Bound(Array1, Inc1, Array2, Inc2, OutpurArray, 0, Len);


	// Error Check (invalid len)
	VP.Bound(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, 0);	

	// Error Check (invalid count of elements)
	VP.Bound(Array1, 15, Array2, Inc2, OutpurArray, Inc3, Len);
	VP.Bound(Array1, Inc1, Array2, 17, OutpurArray, Inc3, Len);
	VP.Bound(Array1, Inc1, Array2, Inc2, OutpurArray, 18, 10);

	// Error Check (not positive values in InputArray2)
	VP.Bound(Array1, Inc1, ErrArray, Inc2, OutpurArray, Inc3, Len);

	//////////////////////
	// 

	
	VP.Bound(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, Len);
	const double result[Len] = {-0.1,-0.2,0.3,-4};

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		for( int i = 0; i < Len; ++ i)
			CHECK_EQUAL(result[i], OutpurArray[*si1][i*Inc3]);
	}
	
}

//------------------------------------------------------------------------------
// 
// Tests the single-site int version of the UTL_VP::InverseBound BIF.
// 
//------------------------------------------------------------------------------
 

const int ibnd_i_array1[bnd_Ar1_size] = { -3, 1, 1, -5, 1, 1, -9, 1, 1 , -4, 1, 1};
const int ibnd_i_array2[bnd_Ar2_size] = { 8, 0, 9, 0, 3, 0, 4};
const int ibnd_i_array3[bnd_Ar2_size] = { 8, 0, 9, 0, 3, 0, -4};


TEST(InverseBound_IntS)
{
	cout << endl<<"InverseBound_IntS"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	IntS1D Array1(bnd_Ar1_size);
	IntS1D Array2(bnd_Ar2_size);	
	IntS1D ErrArray(bnd_Ar2_size);	

	int i;
	for (i = 0; i < bnd_Ar1_size; ++i )
	{
		Array1[i] = ibnd_i_array1[i];	
	}
	for (i = 0; i < bnd_Ar2_size; ++i )
	{
		Array2[i] = ibnd_i_array2[i];
		ErrArray[i] = ibnd_i_array3[i];
	}

	
	const unsigned int Len = 4;
	UnsignedS Inc1 = 3, Inc2 = 2, Inc3 = 4; 
	IntS1D OutpurArray(16,0);  

	//////////////////////
	// Errors 


	IntS1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.InverseBound(EmptyArray, Inc1, Array2, Inc2, OutpurArray, Inc3, Len);		 
	VP.InverseBound(Array1, Inc1, EmptyArray, Inc2, OutpurArray, Inc3, Len);
	VP.InverseBound(Array1, Inc1, EmptyArray, Inc2, EmptyArray, Inc3, Len);

	// Error Check (invalid increments)
	VP.InverseBound(Array1, 0, Array2, Inc2, OutpurArray, Inc3, Len);
	VP.InverseBound(Array1, Inc1, Array2, 0, OutpurArray, Inc3, Len);
	VP.InverseBound(Array1, Inc1, Array2, Inc2, OutpurArray, 0, Len);


	// Error Check (invalid len)
	VP.InverseBound(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, 0);	

	// Error Check (invalid count of elements)
	VP.InverseBound(Array1, 15, Array2, Inc2, OutpurArray, Inc3, Len);
	VP.InverseBound(Array1, Inc1, Array2, 17, OutpurArray, Inc3, Len);
	VP.InverseBound(Array1, Inc1, Array2, Inc2, OutpurArray, 18, 10);

	// Error Check (not positive values in InputArray2)
	VP.Bound(Array1, Inc1, ErrArray, Inc2, OutpurArray, Inc3, Len);

	//////////////////////
	// 

	
	VP.InverseBound(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, Len);
	const int result[Len] = {-8,-9,-9,-4};
	
	for( int i = 0; i < Len; ++ i)
		CHECK_EQUAL(result[i], OutpurArray[i*Inc3]);
	
}

//------------------------------------------------------------------------------
// 
// Tests the single-site double version of the UTL_VP::InverseBound BIF.
// 
//------------------------------------------------------------------------------
 
const double ibnd_d_array1[bnd_Ar1_size] = { -3.36, 1, 1, -0.5, 1, 1, 0.9, 1, 1 , -4.69, 1, 1};
const double ibnd_d_array2[bnd_Ar2_size] = { 10.1, 0, 0.3, 0, 0.2, 0, 4};
const double ibnd_d_array3[bnd_Ar2_size] = { 10.1, 0, -0.3, 0, 0.2, 0, 4};


TEST(InverseBound_FloatS)
{
	cout << endl<<"InverseBound_FloatS"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	FloatS1D Array1(bnd_Ar1_size);
	FloatS1D Array2(bnd_Ar2_size);	
	FloatS1D ErrArray(bnd_Ar2_size);	

	int i;
	for (i = 0; i < bnd_Ar1_size; ++i )
	{
		Array1[i] = ibnd_d_array1[i];	
	}
	for (i = 0; i < bnd_Ar2_size; ++i )
	{
		Array2[i] = ibnd_d_array2[i];
		ErrArray[i] = ibnd_d_array3[i];
	}

	
	const unsigned int Len = 4;
	UnsignedS Inc1 = 3, Inc2 = 2, Inc3 = 4; 
	FloatS1D OutpurArray(16,0);  

	//////////////////////
	// Errors 


	FloatS1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.InverseBound(EmptyArray, Inc1, Array2, Inc2, OutpurArray, Inc3, Len);		 
	VP.InverseBound(Array1, Inc1, EmptyArray, Inc2, OutpurArray, Inc3, Len);
	VP.InverseBound(Array1, Inc1, EmptyArray, Inc2, EmptyArray, Inc3, Len);

	// Error Check (invalid increments)
	VP.InverseBound(Array1, 0, Array2, Inc2, OutpurArray, Inc3, Len);
	VP.InverseBound(Array1, Inc1, Array2, 0, OutpurArray, Inc3, Len);
	VP.InverseBound(Array1, Inc1, Array2, Inc2, OutpurArray, 0, Len);


	// Error Check (invalid len)
	VP.InverseBound(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, 0);	

	// Error Check (invalid count of elements)
	VP.InverseBound(Array1, 15, Array2, Inc2, OutpurArray, Inc3, Len);
	VP.InverseBound(Array1, Inc1, Array2, 17, OutpurArray, Inc3, Len);
	VP.InverseBound(Array1, Inc1, Array2, Inc2, OutpurArray, 18, 10);

	// Error Check (not positive values in InputArray2)
	VP.Bound(Array1, Inc1, ErrArray, Inc2, OutpurArray, Inc3, Len);
	//////////////////////
	// 

	
	VP.InverseBound(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, Len);
	const double result[Len] = {-10.1,-0.5,0.9,-4.69};
	
	for( int i = 0; i < Len; ++ i)
		CHECK_EQUAL(result[i], OutpurArray[i*Inc3]);
	
}

//------------------------------------------------------------------------------
// 
// Tests the multi-site int version of the UTL_VP::InverseBound BIF.
// 
//------------------------------------------------------------------------------
 

TEST(InverseBound_IntM)
{
	cout << endl<<"InverseBound_IntM"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	IntM1D Array1(bnd_Ar1_size);
	IntM1D Array2(bnd_Ar2_size);	
	IntM1D ErrArray(bnd_Ar2_size);	

	int i;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		for (i = 0; i < bnd_Ar1_size; ++i )
		{
			Array1[*si1][i] = ibnd_i_array1[i];	
		}
		for (i = 0; i < bnd_Ar2_size; ++i )
		{
			Array2[*si1][i] = ibnd_i_array2[i];
			ErrArray[*si1][i] = ibnd_i_array3[i];
		}
	}

	
	const unsigned int Len = 4;
	UnsignedS Inc1 = 3, Inc2 = 2, Inc3 = 4; 
	IntM1D OutpurArray(16,0);  

	//////////////////////
	// Errors 


	IntM1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.InverseBound(EmptyArray, Inc1, Array2, Inc2, OutpurArray, Inc3, Len);		 
	VP.InverseBound(Array1, Inc1, EmptyArray, Inc2, OutpurArray, Inc3, Len);
	VP.InverseBound(Array1, Inc1, EmptyArray, Inc2, EmptyArray, Inc3, Len);

	// Error Check (invalid increments)
	VP.InverseBound(Array1, 0, Array2, Inc2, OutpurArray, Inc3, Len);
	VP.InverseBound(Array1, Inc1, Array2, 0, OutpurArray, Inc3, Len);
	VP.InverseBound(Array1, Inc1, Array2, Inc2, OutpurArray, 0, Len);


	// Error Check (invalid len)
	VP.InverseBound(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, 0);	

	// Error Check (invalid count of elements)
	VP.InverseBound(Array1, 15, Array2, Inc2, OutpurArray, Inc3, Len);
	VP.InverseBound(Array1, Inc1, Array2, 17, OutpurArray, Inc3, Len);
	VP.InverseBound(Array1, Inc1, Array2, Inc2, OutpurArray, 18, 10);

	// Error Check (not positive values in InputArray2)
	VP.Bound(Array1, Inc1, ErrArray, Inc2, OutpurArray, Inc3, Len);

	//////////////////////
	// 

	
	VP.InverseBound(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, Len);	
	const int result[Len] = {-8,-9,-9,-4};

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		for( int i = 0; i < Len; ++ i)
			CHECK_EQUAL(result[i], OutpurArray[*si1][i*Inc3]);
	}
	
}

//------------------------------------------------------------------------------
// 
// Tests the multi-site double version of the UTL_VP::InverseBound BIF.
// 
//------------------------------------------------------------------------------ 

TEST(InverseBound_FloatM)
{
	cout << endl<<"InverseBound_FloatM"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	FloatM1D Array1(bnd_Ar1_size);
	FloatM1D Array2(bnd_Ar2_size);	
	FloatM1D ErrArray(bnd_Ar2_size);	

	int i;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		for (i = 0; i < bnd_Ar1_size; ++i )
		{
			Array1[*si1][i] = ibnd_d_array1[i];	
		}
		for (i = 0; i < bnd_Ar2_size; ++i )
		{
			Array2[*si1][i] = ibnd_d_array2[i];
			ErrArray[*si1][i] = ibnd_d_array3[i];
		}
	}

	
	const unsigned int Len = 4;
	UnsignedS Inc1 = 3, Inc2 = 2, Inc3 = 4; 
	FloatM1D OutpurArray(16,0);  

	//////////////////////
	// Errors 


	FloatM1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.InverseBound(EmptyArray, Inc1, Array2, Inc2, OutpurArray, Inc3, Len);		 
	VP.InverseBound(Array1, Inc1, EmptyArray, Inc2, OutpurArray, Inc3, Len);
	VP.InverseBound(Array1, Inc1, EmptyArray, Inc2, EmptyArray, Inc3, Len);

	// Error Check (invalid increments)
	VP.InverseBound(Array1, 0, Array2, Inc2, OutpurArray, Inc3, Len);
	VP.InverseBound(Array1, Inc1, Array2, 0, OutpurArray, Inc3, Len);
	VP.InverseBound(Array1, Inc1, Array2, Inc2, OutpurArray, 0, Len);


	// Error Check (invalid len)
	VP.InverseBound(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, 0);	

	// Error Check (invalid count of elements)
	VP.InverseBound(Array1, 15, Array2, Inc2, OutpurArray, Inc3, Len);
	VP.InverseBound(Array1, Inc1, Array2, 17, OutpurArray, Inc3, Len);
	VP.InverseBound(Array1, Inc1, Array2, Inc2, OutpurArray, 18, 10);

	// Error Check (not positive values in InputArray2)
	VP.Bound(Array1, Inc1, ErrArray, Inc2, OutpurArray, Inc3, Len);

	//////////////////////
	// 

	
	VP.InverseBound(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, Len);
	const double result[Len] = {-10.1,-0.5,0.9,-4.69};

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		for( int i = 0; i < Len; ++ i)
			CHECK_EQUAL(result[i], OutpurArray[*si1][i*Inc3]);
	}
	
}


const static int max_Ar1_size = 12;
const static int max_Ar2_size = 8;

const static int max_i_array1[max_Ar1_size] = { -3, 1, 1, -5, 1, 1, 9, 1, 1 , -4, 1, 1};
const static int max_i_array2[max_Ar2_size] = { 0, 0, -2, 0, 2, 0, 4, 5};
const static int max_ui_array1[max_Ar1_size] = { 31, 10, 1, 5, 1, 1, 8, 1, 1 , 0, 1, 1};
const static int max_ui_array2[max_Ar2_size] = { 1, 0, 2, 0, 3, 0, 4, 5};
const static double max_d_array1[max_Ar1_size] = { 3.1, 1.0, 0.1, 12.5, 1.5, 1.8, 3.6, 1, 1 , 0.6, 1, 1};
const static double max_d_array2[max_Ar2_size] = { 11.02, 10.0, -2.69, 10, -3.65, 40.98, 4.12, 0.5};


const static int min_Ar1_size = 12;
const static int min_Ar2_size = 8;

const static int min_i_array1[min_Ar1_size] = { -3, 1, 1, -5, 1, 1, 9, 1, 1 , -4, 1, 1};
const static int min_i_array2[min_Ar2_size] = { 0, 0, -2, 0, 2, 0, 4, 5};
const static int min_ui_array1[min_Ar1_size] = { 31, 10, 1, 5, 1, 1, 8, 1, 1 , 0, 1, 1};
const static int min_ui_array2[min_Ar2_size] = { 1, 0, 2, 0, 3, 0, 4, 5};
const static double min_d_array1[min_Ar1_size] = { 3.1, 1.0, 0.1, 12.5, 1.5, 1.8, 3.6, 1, 1 , 0.6, 1, 1};
const static double min_d_array2[min_Ar2_size] = { 11.02, 10.0, -2.69, 10, -3.65, 40.98, 4.12, 0.5};



//------------------------------------------------------------------------------
// 
// Tests the single-site int version of the UTL_VP::SMax BIF.
// 
//------------------------------------------------------------------------------

TEST(SMax_IntS)
{
	cout << endl<<"SMax_IntS"<<endl; 
	
	///////////////////////
	//Inilialize arrays

	UnsignedS Inc1 = 3, Inc2 = 2;
	const unsigned int Len = 4;
	IntS Scl = -1;

	IntS1D Array1(max_Ar1_size);		
	IntS1D Result(Len*Inc2);

	int i;
	for (i = 0; i < max_Ar1_size; ++i )
	{
		Array1[i] = max_i_array1[i];	
	}
	

	//////////////////////
	// Errors 


	IntS1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.SMax(Scl, EmptyArray, Inc1, Result, Inc2, Len);		 	
	VP.SMax(Scl, Array1, Inc1, EmptyArray, Inc2, Len);

	// Error Check (invalid increments)
	VP.SMax(Scl, Array1, 0, Result, Inc2, Len);	
	VP.SMax(Scl, Array1, Inc1, Result, 0, Len);	

	// Error Check (invalid len)
	VP.SMax(Scl, Array1, Inc1, Result, Inc2, 0);	

	// Error Check (invalid count of elements)
	VP.SMax(Scl, Array1, 15, Result, Inc2, Len);
	VP.SMax(Scl, Array1, Inc1, Result, 18, 10);

	//////////////////////
	//
	VP.SMax(Scl, Array1, Inc1, Result, Inc2, Len);	

	const int result[Len] = {-1,-1,9,-1};
	
	for( int i = 0; i < Len; ++ i)
		CHECK_EQUAL(result[i], Result[i*Inc2]);

}

//------------------------------------------------------------------------------
// 
// Tests the single-site unsigned version of the UTL_VP::SMax BIF.
// 
//------------------------------------------------------------------------------

TEST(SMax_UnsignedS)
{
	cout << endl<<"SMax_UnsignedS"<<endl; 
	
	///////////////////////
	//Inilialize arrays

	UnsignedS Inc1 = 3, Inc2 = 2;
	const unsigned int Len = 4;
	UnsignedS Scl = 3;

	UnsignedS1D Array1(max_Ar1_size);		
	UnsignedS1D Result(Len*Inc2);

	int i;
	for (i = 0; i < max_Ar1_size; ++i )
	{
		Array1[i] = max_ui_array1[i];	
	}
	

	//////////////////////
	// Errors 


	UnsignedS1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.SMax(Scl, EmptyArray, Inc1, Result, Inc2, Len);		 	
	VP.SMax(Scl, Array1, Inc1, EmptyArray, Inc2, Len);

	// Error Check (invalid increments)
	VP.SMax(Scl, Array1, 0, Result, Inc2, Len);	
	VP.SMax(Scl, Array1, Inc1, Result, 0, Len);	

	// Error Check (invalid len)
	VP.SMax(Scl, Array1, Inc1, Result, Inc2, 0);	

	// Error Check (invalid count of elements)
	VP.SMax(Scl, Array1, 15, Result, Inc2, Len);
	VP.SMax(Scl, Array1, Inc1, Result, 18, 10);

	//////////////////////
	//
	VP.SMax(Scl, Array1, Inc1, Result, Inc2, Len);	

	const unsigned int result[Len] = {31,5,8,3};
	
	for( int i = 0; i < Len; ++ i)
		CHECK_EQUAL(result[i], Result[i*Inc2]);

}

//------------------------------------------------------------------------------
// 
// Tests the single-site double version of the UTL_VP::SMax BIF.
// 
//------------------------------------------------------------------------------

TEST(SMax_FloatS)
{
	cout << endl<<"SMax_FloatS"<<endl; 
	
	///////////////////////
	//Inilialize arrays

	UnsignedS Inc1 = 2, Inc2 = 3;
	const unsigned int Len = 4;
	FloatS Scl = -2.6;

	FloatS1D Array1(max_Ar1_size);		
	FloatS1D Result(Len*Inc2);

	int i;
	for (i = 0; i < max_Ar1_size; ++i )
	{
		Array1[i] = max_d_array1[i];	
	}
	

	//////////////////////
	// Errors 


	FloatS1D  EmptyArray(0);
	// Error Check (arrays sizes)
	VP.SMax(Scl, EmptyArray, Inc1, Result, Inc2, Len);		 	
	VP.SMax(Scl, Array1, Inc1, EmptyArray, Inc2, Len);

	// Error Check (invalid increments)
	VP.SMax(Scl, Array1, 0, Result, Inc2, Len);	
	VP.SMax(Scl, Array1, Inc1, Result, 0, Len);	

	// Error Check (invalid len)
	VP.SMax(Scl, Array1, Inc1, Result, Inc2, 0);	

	// Error Check (invalid count of elements)
	VP.SMax(Scl, Array1, 15, Result, Inc2, Len);
	VP.SMax(Scl, Array1, Inc1, Result, 18, 10);

	//////////////////////
	//
	VP.SMax(Scl, Array1, Inc1, Result, Inc2, Len);	

	const double result[Len] = {3.1, 0.1, 1.5, 3.6};
	
	for( int i = 0; i < Len; ++ i)
		CHECK_EQUAL(result[i], Result[i*Inc2]);

}

//------------------------------------------------------------------------------
// 
// Tests the multi-site int version of the UTL_VP::SMax BIF.
// 
//------------------------------------------------------------------------------

TEST(SMax_IntM)
{
	cout << endl<<"SMax_IntM"<<endl; 
	
	///////////////////////
	//Inilialize arrays

	UnsignedS Inc1 = 3, Inc2 = 2;
	const unsigned int Len = 4;
	IntS Scl = -1;

	IntM1D Array1(max_Ar1_size);		
	IntM1D Result(Len*Inc2);

	int i;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for (i = 0; i < max_Ar1_size; ++i )
		{
			Array1[*si1][i] = max_i_array1[i];	
		}
	}
	

	//////////////////////
	// Errors 


	IntM1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.SMax(Scl, EmptyArray, Inc1, Result, Inc2, Len);		 	
	VP.SMax(Scl, Array1, Inc1, EmptyArray, Inc2, Len);

	// Error Check (invalid increments)
	VP.SMax(Scl, Array1, 0, Result, Inc2, Len);	
	VP.SMax(Scl, Array1, Inc1, Result, 0, Len);	

	// Error Check (invalid len)
	VP.SMax(Scl, Array1, Inc1, Result, Inc2, 0);	

	// Error Check (invalid count of elements)
	VP.SMax(Scl, Array1, 15, Result, Inc2, Len);
	VP.SMax(Scl, Array1, Inc1, Result, 18, 10);

	//////////////////////
	//
	VP.SMax(Scl, Array1, Inc1, Result, Inc2, Len);	

	const int result[Len] = {-1,-1,9,-1};

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for( int i = 0; i < Len; ++ i)
			CHECK_EQUAL(result[i], Result[*si1][i*Inc2]);
	}

}

//------------------------------------------------------------------------------
// 
// Tests the multi-site unsigned version of the UTL_VP::SMax BIF.
// 
//------------------------------------------------------------------------------

TEST(SMax_UnsignedM)
{
	cout << endl<<"SMax_UnsignedM"<<endl; 
	
	///////////////////////
	//Inilialize arrays

	UnsignedS Inc1 = 3, Inc2 = 2;
	const unsigned int Len = 4;
	UnsignedS Scl = 3;

	UnsignedM1D Array1(max_Ar1_size);		
	UnsignedM1D Result(Len*Inc2);

	int i;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		for (i = 0; i < max_Ar1_size; ++i )
		{
			Array1[*si1][i] = max_ui_array1[i];	
		}
	}
	

	//////////////////////
	// Errors 


	UnsignedM1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.SMax(Scl, EmptyArray, Inc1, Result, Inc2, Len);		 	
	VP.SMax(Scl, Array1, Inc1, EmptyArray, Inc2, Len);

	// Error Check (invalid increments)
	VP.SMax(Scl, Array1, 0, Result, Inc2, Len);	
	VP.SMax(Scl, Array1, Inc1, Result, 0, Len);	

	// Error Check (invalid len)
	VP.SMax(Scl, Array1, Inc1, Result, Inc2, 0);	

	// Error Check (invalid count of elements)
	VP.SMax(Scl, Array1, 15, Result, Inc2, Len);
	VP.SMax(Scl, Array1, Inc1, Result, 18, 10);

	//////////////////////
	//
	VP.SMax(Scl, Array1, Inc1, Result, Inc2, Len);	

	const unsigned int result[Len] = {31,5,8,3};
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for( int i = 0; i < Len; ++ i)
			CHECK_EQUAL(result[i], Result[*si1][i*Inc2]);
	}

}

//------------------------------------------------------------------------------
// 
// Tests the multi-site double version of the UTL_VP::SMax BIF.
// 
//------------------------------------------------------------------------------

TEST(SMax_FloatM)
{
	cout << endl<<"SMax_FloatM"<<endl; 
	
	///////////////////////
	//Inilialize arrays

	UnsignedS Inc1 = 2, Inc2 = 3;
	const unsigned int Len = 4;
	FloatS Scl = -2.6;

	FloatM1D Array1(max_Ar1_size);		
	FloatM1D Result(Len*Inc2);

	int i;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		for (i = 0; i < max_Ar1_size; ++i )
		{
			Array1[*si1][i] = max_d_array1[i];	
		}
	}
	

	//////////////////////
	// Errors 


	FloatM1D  EmptyArray(0);
	// Error Check (arrays sizes)
	VP.SMax(Scl, EmptyArray, Inc1, Result, Inc2, Len);		 	
	VP.SMax(Scl, Array1, Inc1, EmptyArray, Inc2, Len);

	// Error Check (invalid increments)
	VP.SMax(Scl, Array1, 0, Result, Inc2, Len);	
	VP.SMax(Scl, Array1, Inc1, Result, 0, Len);	

	// Error Check (invalid len)
	VP.SMax(Scl, Array1, Inc1, Result, Inc2, 0);	

	// Error Check (invalid count of elements)
	VP.SMax(Scl, Array1, 15, Result, Inc2, Len);
	VP.SMax(Scl, Array1, Inc1, Result, 18, 10);

	//////////////////////
	//
	VP.SMax(Scl, Array1, Inc1, Result, Inc2, Len);	

	const double result[Len] = {3.1, 0.1, 1.5, 3.6};

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for( int i = 0; i < Len; ++ i)
			CHECK_EQUAL(result[i], Result[*si1][i*Inc2]);
	}

}

//------------------------------------------------------------------------------
// 
// Tests the single-site int version of the UTL_VP::SMin BIF.
// 
//------------------------------------------------------------------------------

TEST(SMin_IntS)
{
	cout << endl<<"SMin_IntS"<<endl; 
	
	///////////////////////
	//Inilialize arrays

	UnsignedS Inc1 = 3, Inc2 = 2;
	const unsigned int Len = 4;
	IntS Scl = -1;

	IntS1D Array1(min_Ar1_size);		
	IntS1D Result(Len*Inc2);

	int i;
	for (i = 0; i < min_Ar1_size; ++i )
	{
		Array1[i] = min_i_array1[i];	
	}
	

	//////////////////////
	// Errors 


	IntS1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.SMin(Scl, EmptyArray, Inc1, Result, Inc2, Len);		 	
	VP.SMin(Scl, Array1, Inc1, EmptyArray, Inc2, Len);

	// Error Check (invalid increments)
	VP.SMin(Scl, Array1, 0, Result, Inc2, Len);	
	VP.SMin(Scl, Array1, Inc1, Result, 0, Len);	

	// Error Check (invalid len)
	VP.SMin(Scl, Array1, Inc1, Result, Inc2, 0);	

	// Error Check (invalid count of elements)
	VP.SMin(Scl, Array1, 15, Result, Inc2, Len);
	VP.SMin(Scl, Array1, Inc1, Result, 18, 10);

	//////////////////////
	//
	VP.SMin(Scl, Array1, Inc1, Result, Inc2, Len);	

	const int result[Len] = {-3,-5,-1,-4};
	
	for( int i = 0; i < Len; ++ i)
		CHECK_EQUAL(result[i], Result[i*Inc2]);

}
//------------------------------------------------------------------------------
// 
// Tests the single-site unsigned version of the UTL_VP::SMin BIF.
// 
//------------------------------------------------------------------------------

TEST(SMin_UnsignedS)
{
	cout << endl<<"SMin_UnsignedS"<<endl; 
	
	///////////////////////
	//Inilialize arrays

	UnsignedS Inc1 = 3, Inc2 = 2;
	const unsigned int Len = 4;
	UnsignedS Scl = 3;

	UnsignedS1D Array1(min_Ar1_size);		
	UnsignedS1D Result(Len*Inc2);

	int i;
	for (i = 0; i < min_Ar1_size; ++i )
	{
		Array1[i] = min_ui_array1[i];	
	}
	

	//////////////////////
	// Errors 


	UnsignedS1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.SMin(Scl, EmptyArray, Inc1, Result, Inc2, Len);		 	
	VP.SMin(Scl, Array1, Inc1, EmptyArray, Inc2, Len);

	// Error Check (invalid increments)
	VP.SMin(Scl, Array1, 0, Result, Inc2, Len);	
	VP.SMin(Scl, Array1, Inc1, Result, 0, Len);	

	// Error Check (invalid len)
	VP.SMin(Scl, Array1, Inc1, Result, Inc2, 0);	

	// Error Check (invalid count of elements)
	VP.SMin(Scl, Array1, 15, Result, Inc2, Len);
	VP.SMin(Scl, Array1, Inc1, Result, 18, 10);

	//////////////////////
	//
	VP.SMin(Scl, Array1, Inc1, Result, Inc2, Len);	

	const unsigned int result[Len] = {3,3,3,0};
	
	for( int i = 0; i < Len; ++ i)
		CHECK_EQUAL(result[i], Result[i*Inc2]);

}

//------------------------------------------------------------------------------
// 
// Tests the single-site double version of the UTL_VP::SMin BIF.
// 
//------------------------------------------------------------------------------

TEST(SMin_FloatS)
{
	cout << endl<<"SMin_FloatS"<<endl; 
	
	///////////////////////
	//Inilialize arrays

	UnsignedS Inc1 = 2, Inc2 = 3;
	const unsigned int Len = 4;
	FloatS Scl = -2.6;

	FloatS1D Array1(min_Ar1_size);		
	FloatS1D Result(Len*Inc2);

	int i;
	for (i = 0; i < min_Ar1_size; ++i )
	{
		Array1[i] = min_d_array1[i];	
	}
	

	//////////////////////
	// Errors 


	FloatS1D  EmptyArray(0);
	// Error Check (arrays sizes)
	VP.SMin(Scl, EmptyArray, Inc1, Result, Inc2, Len);		 	
	VP.SMin(Scl, Array1, Inc1, EmptyArray, Inc2, Len);

	// Error Check (invalid increments)
	VP.SMin(Scl, Array1, 0, Result, Inc2, Len);	
	VP.SMin(Scl, Array1, Inc1, Result, 0, Len);	

	// Error Check (invalid len)
	VP.SMin(Scl, Array1, Inc1, Result, Inc2, 0);	

	// Error Check (invalid count of elements)
	VP.SMin(Scl, Array1, 15, Result, Inc2, Len);
	VP.SMin(Scl, Array1, Inc1, Result, 18, 10);

	//////////////////////
	//
	VP.SMin(Scl, Array1, Inc1, Result, Inc2, Len);	

	const double result[Len] = {-2.6, -2.6, -2.6, -2.6};
	
	for( int i = 0; i < Len; ++ i)
		CHECK_EQUAL(result[i], Result[i*Inc2]);

}

//------------------------------------------------------------------------------
// 
// Tests the multi-site int version of the UTL_VP::SMin BIF.
// 
//------------------------------------------------------------------------------

TEST(SMin_IntM)
{
	cout << endl<<"SMin_IntM"<<endl; 
	
	///////////////////////
	//Inilialize arrays

	UnsignedS Inc1 = 3, Inc2 = 2;
	const unsigned int Len = 4;
	IntS Scl = -1;

	IntM1D Array1(min_Ar1_size);		
	IntM1D Result(Len*Inc2);

	int i;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for (i = 0; i < min_Ar1_size; ++i )
		{
			Array1[*si1][i] = min_i_array1[i];	
		}
	}
	

	//////////////////////
	// Errors 


	IntM1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.SMin(Scl, EmptyArray, Inc1, Result, Inc2, Len);		 	
	VP.SMin(Scl, Array1, Inc1, EmptyArray, Inc2, Len);

	// Error Check (invalid increments)
	VP.SMin(Scl, Array1, 0, Result, Inc2, Len);	
	VP.SMin(Scl, Array1, Inc1, Result, 0, Len);	

	// Error Check (invalid len)
	VP.SMin(Scl, Array1, Inc1, Result, Inc2, 0);	

	// Error Check (invalid count of elements)
	VP.SMin(Scl, Array1, 15, Result, Inc2, Len);
	VP.SMin(Scl, Array1, Inc1, Result, 18, 10);

	//////////////////////
	//
	VP.SMin(Scl, Array1, Inc1, Result, Inc2, Len);	
	
	const int result[Len] = {-3,-5,-1,-4};

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for( int i = 0; i < Len; ++ i)
			CHECK_EQUAL(result[i], Result[*si1][i*Inc2]);
	}

}

//------------------------------------------------------------------------------
// 
// Tests the multi-site unsigned version of the UTL_VP::SMin BIF.
// 
//------------------------------------------------------------------------------

TEST(SMin_UnsignedM)
{
	cout << endl<<"SMin_UnsignedM"<<endl; 
	
	///////////////////////
	//Inilialize arrays

	UnsignedS Inc1 = 3, Inc2 = 2;
	const unsigned int Len = 4;
	UnsignedS Scl = 3;

	UnsignedM1D Array1(min_Ar1_size);		
	UnsignedM1D Result(Len*Inc2);

	int i;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		for (i = 0; i < min_Ar1_size; ++i )
		{
			Array1[*si1][i] = min_ui_array1[i];	
		}
	}
	

	//////////////////////
	// Errors 


	UnsignedM1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.SMin(Scl, EmptyArray, Inc1, Result, Inc2, Len);		 	
	VP.SMin(Scl, Array1, Inc1, EmptyArray, Inc2, Len);

	// Error Check (invalid increments)
	VP.SMin(Scl, Array1, 0, Result, Inc2, Len);	
	VP.SMin(Scl, Array1, Inc1, Result, 0, Len);	

	// Error Check (invalid len)
	VP.SMin(Scl, Array1, Inc1, Result, Inc2, 0);	

	// Error Check (invalid count of elements)
	VP.SMin(Scl, Array1, 15, Result, Inc2, Len);
	VP.SMin(Scl, Array1, Inc1, Result, 18, 10);

	//////////////////////
	//
	VP.SMin(Scl, Array1, Inc1, Result, Inc2, Len);	
	
	const unsigned int result[Len] = {3,3,3,0};

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for( int i = 0; i < Len; ++ i)
			CHECK_EQUAL(result[i], Result[*si1][i*Inc2]);
	}

}
//------------------------------------------------------------------------------
// 
// Tests the multi-site double version of the UTL_VP::SMin BIF.
// 
//------------------------------------------------------------------------------

TEST(SMin_FloatM)
{
	cout << endl<<"SMin_FloatM"<<endl; 
	
	///////////////////////
	//Inilialize arrays

	UnsignedS Inc1 = 2, Inc2 = 3;
	const unsigned int Len = 4;
	FloatS Scl = -2.6;

	FloatM1D Array1(min_Ar1_size);		
	FloatM1D Result(Len*Inc2);

	int i;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		for (i = 0; i < min_Ar1_size; ++i )
		{
			Array1[*si1][i] = min_d_array1[i];	
		}
	}
	

	//////////////////////
	// Errors 


	FloatM1D  EmptyArray(0);
	// Error Check (arrays sizes)
	VP.SMin(Scl, EmptyArray, Inc1, Result, Inc2, Len);		 	
	VP.SMin(Scl, Array1, Inc1, EmptyArray, Inc2, Len);

	// Error Check (invalid increments)
	VP.SMin(Scl, Array1, 0, Result, Inc2, Len);	
	VP.SMin(Scl, Array1, Inc1, Result, 0, Len);	

	// Error Check (invalid len)
	VP.SMin(Scl, Array1, Inc1, Result, Inc2, 0);	

	// Error Check (invalid count of elements)
	VP.SMin(Scl, Array1, 15, Result, Inc2, Len);
	VP.SMin(Scl, Array1, Inc1, Result, 18, 10);

	//////////////////////
	//
	VP.SMin(Scl, Array1, Inc1, Result, Inc2, Len);	
	
	const double result[Len] = {-2.6, -2.6, -2.6, -2.6};

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for( int i = 0; i < Len; ++ i)
			CHECK_EQUAL(result[i], Result[*si1][i*Inc2]);
	}

}

//------------------------------------------------------------------------------
//
// Test for UTL_VP::Clip function.
// Single site variant
//
// v1 = {3.0, 4.0, 1.0, 1.0, -2.0, -3.0, -1.0, -4.0}
// v2 = {-5.0,-5.0,-5.0,-5.0,-5.0,-5.0,-5.0,-5.0}
// limit =  2.5
// then after the procedure
//     clip(limit, v1,1, v2,1, 6)
// results array equates to:            
// v2  = {2.5, 2.5, 1.0, 1.0, -2.0, -2.5, -5.0, -5.0}
//-----------------------------------------------------------------------------
// limit = 2.5
static double inClipArrF[]  = {3.0, 4.0, 1.0, 1.0, -2.0, -3.0, -1.0, -4.0};
static double answClipArrF[] = {2.5, 2.5, 1.0, 1.0, -2.0, -2.5, -5.0, -5.0};
// limit = 1.5, with increment 2
static double answ2ClipArrF[] = {1.5, -5.0, 1.0, -5.0, -1.5, -5.0, -1.0, -5.0};

//limit = 2
static int inClipArrInt[]  = {3, 4, 1, 1, -2, -3, -1, -4};
static int answClipArrInt[] = {2, 2, 1, 1, -2, -2, -5, -5};

static FloatS1D  InArrayF(8);
static FloatS1D  AnswerArrayF(8);
static FloatS1D  Answer2ArrayF(8);

static IntS1D  InArrayInt(8);
static IntS1D  AnswerArrayInt(8);

static void initClipArray()
{
	for (int i = 0; i < 8; i++)
	{
		InArrayF[i] = inClipArrF[i];
		AnswerArrayF[i] = answClipArrF[i];
		Answer2ArrayF[i] = answ2ClipArrF[i];
		InArrayInt[i] = inClipArrInt[i];
		AnswerArrayInt[i] = answClipArrInt[i];
	}
}


TEST(Clip_S)
{
	std::cout << "-------\nStarting Clip_S test\n";
	initClipArray();
	FloatS1D  OutArrayF(8,-5.0);
	IntS1D    OutArrayInt(8,-5);
	FloatS1D  emptyArrayF;
	IntS1D    emptyArrayInt;
	
	// Checking call Clip with FloatS parameters   
	
	// Checking - input array size cannot be zero
    VP.Clip(2.5,FloatS1D(0),1,OutArrayF,1,6);
	// Checking - output array size cannot be zero
    VP.Clip(2.5,InArrayF,1,emptyArrayF,1,6);
	// Checking - Inc1,Incr2,Len must greater than 0
    VP.Clip(2.5,InArrayF,0,OutArrayF,0,0);
	// Checking - last index value must be less than size of input array
    VP.Clip(2.5,InArrayF,2,OutArrayF,1,6);
	// Checking - last index value must be less than size of output array
    VP.Clip(2.5,InArrayF,1,OutArrayF,2,6);

	OutArrayF = -5.0;
	FloatS Limit = 2.5;
    VP.Clip(Limit,InArrayF,1,OutArrayF,1,6);
    CHECK_CLOSE(AnswerArrayF,OutArrayF,1e-11);

    FloatS1D InArrayFCopy = InArrayF;
    // Calling clip with Incr value equal 2 
	OutArrayF = -5.0;
	Limit = 1.5;
    VP.Clip(Limit,InArrayF,2,OutArrayF,2,4);
    CHECK_CLOSE(Answer2ArrayF,OutArrayF,1e-11);

    // Checking that input arrray has been not changed after 
    // function's call
    CHECK_CLOSE(InArrayFCopy,InArrayF,1e-11);
	// Checking call Clip with IntS parameters
    
	// Checking input array size cannot be zero
    VP.Clip(2,IntS1D(0),1,OutArrayInt,1,6);
	// Checking output array size cannot be zero
    VP.Clip(2,InArrayInt,1,emptyArrayInt,1,6);
    // All other IntS errors are the same as for calls for FloatS
    // and were checked above  
   
    VP.Clip(2,InArrayInt,1,OutArrayInt,1,6);
    CHECK_EQUAL(AnswerArrayInt,OutArrayInt);

}

//------------------------------------------------------------------------------
//
// Test for UTL_VP::Clip function.
// Multi site variant
// 
//------------------------------------------------------------------------------

TEST(Clip_M)
{
	std::cout << "-------\nStarting Clip_M test\n";
	FloatM1D  OutArrayFM(8,-5.0);
	IntM1D    OutArrayIntM(8,-5);
	
	initClipArray();

	// Checking call Clip with FloatM parameters   
	
	FloatM1D  InArrayFM(InArrayF);
	FloatM1D  AnswerArrayFM(AnswerArrayF);

	// Checking input array size cannot be zero
    // All other errors are the same as for calls for single site test
    // and were checked in Clip_S test function  
    VP.Clip(FloatM(2.5),FloatM1D(0),1,OutArrayFM,1,6);
	
    VP.Clip(FloatM(2.5),InArrayFM,1,OutArrayFM,1,6);
    CHECK_CLOSE(AnswerArrayFM,OutArrayFM,1e-11);

	// Checking call Clip with IntM parameters   

    IntM1D  InArrayIntM(InArrayInt);
	IntM1D  AnswerArrayIntM(AnswerArrayInt);
    
	// Checking - input array size cannot be zero
    // All other errors are the same as for calls for single site test
    // and were checked in Clip_S test function  
    VP.Clip(IntM(2),IntM1D(0),1,OutArrayIntM,1,6);

    VP.Clip(IntM(2),InArrayIntM,1,OutArrayIntM,1,6);
    CHECK_EQUAL(AnswerArrayIntM,OutArrayIntM);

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


