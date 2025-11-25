#include "BaseObjSupport.h"
#include "Unison.h"
#include "unit_test/LtxSutMacros.h"
#include <math.h>

using namespace std;

const int FIR_Sig_size1 = 4;
const int FIR_Fil_size1 = 4;

const double timeDomain1[FIR_Sig_size1] = { 1, 2, 4, 8};
const double filter1[FIR_Fil_size1] = {2, 3, 4, 5};

const int FIR_Sig_size = 15;
const int FIR_Fil_size = 11;
const double timeDomain[FIR_Sig_size] = {2, 0, 4, 0, 8, 0, 1, 0, 2, 0, 4, 0, 8, 0, 0};
const double filter[FIR_Fil_size] = {2, 0, 0, 3, 0, 0, 4, 0, 0, 5, 0};

const double epsilon = 0.0001; 

//------------------------------------------------------------------------------
// 
// Tests the single-site version of the UTL_VP::Convolution BIF.
// 
//------------------------------------------------------------------------------

TEST(Conv_S)
{
	cout << endl<<"Conv_S"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	FloatS1D TimeDom(FIR_Sig_size);
	FloatS1D Filter(FIR_Fil_size);	

	int i;
	for (i = 0; i < FIR_Sig_size; ++i )
	{
		TimeDom[i] = timeDomain[i];	
	}
	for (i = 0; i < FIR_Fil_size; ++i )
	{
		Filter[i] = filter[i];
	}



	FloatS1D TimeDom1(FIR_Sig_size1);
	FloatS1D Filter1(FIR_Fil_size1);	
	
	for (i = 0; i < FIR_Sig_size1; ++i )
	{
		TimeDom1[i] = timeDomain1[i];	
	}
	for (i = 0; i < FIR_Fil_size1; ++i )
	{
		Filter1[i] = filter1[i];
	}

	UnsignedS Len1 = 7, Len2 = 4, Len3 = 4; 
	UnsignedS Inc1 = 2, Inc2 = 3, Inc3 = 4; 
	FloatS1D OutpurArray(16,0);  

	//////////////////////
	// Errors 


	FloatS1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.Convolution(EmptyArray, Inc1, Len1, Filter, Inc2, Len2, OutpurArray, Inc3, Len3);		 
	VP.Convolution(TimeDom, Inc1, Len1, EmptyArray, Inc2, Len2, OutpurArray, Inc3, Len3);
	VP.Convolution(TimeDom, Inc1, Len1, EmptyArray, Inc2, Len2, EmptyArray, Inc3, Len3);

	// Error Check (invalid increments)
	VP.Convolution(TimeDom, 0, Len1, Filter, Inc2, Len2, OutpurArray, Inc3, Len3);
	VP.Convolution(TimeDom, Inc1, Len1, Filter, 0, Len2, OutpurArray, 0, Len3);
	VP.Convolution(TimeDom, Inc1, Len1, Filter, Inc2, Len2, OutpurArray, 0, Len3);

	// Error Check (invalid len)
	VP.Convolution(TimeDom, Inc1, 0, Filter, Inc2, Len2, OutpurArray, Inc3, Len3);
	VP.Convolution(TimeDom, Inc1, Len1, Filter, Inc2, 0, OutpurArray, Inc3, Len3);
	VP.Convolution(TimeDom, 0, Len1, Filter, Inc2, Len2, OutpurArray, Inc3, 0); // 2 err

	// Error Check (invalid count of elements)
	VP.Convolution(TimeDom, 5, 6, Filter, Inc2, Len2, OutpurArray, Inc3, Len3);
	VP.Convolution(TimeDom, Inc1, Len1, Filter, 7, 8, OutpurArray, Inc3, Len3);
	VP.Convolution(TimeDom, Inc1, Len1, Filter, Inc2, Len2, OutpurArray, 8, 10);



	//////////////////////
	// Convolution 	 

	
	VP.Convolution(TimeDom, Inc1, Len1, Filter, Inc2, Len2, OutpurArray, Inc3, Len3);

	FloatS1D Result = MATH.FirFilter(TimeDom1, Filter1);	
	for( int i = 0; i < Len3; ++ i)
		CHECK_CLOSE(Result[i], OutpurArray[i*Inc3], epsilon);
	
}
//------------------------------------------------------------------------------
// 
// Tests the multi-site version of the UTL_VP::Convolution BIF.
// 
//------------------------------------------------------------------------------

TEST(Conv_M)
{
	cout << endl<<"Conv_M<"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	FloatM1D TimeDom(FIR_Sig_size);
	FloatM1D Filter(FIR_Fil_size);	

	int i;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for (i = 0; i < FIR_Sig_size; ++i )
		{
			TimeDom[*si1][i] = timeDomain[i];	
		}
		for (i = 0; i < FIR_Fil_size; ++i )
		{
			Filter[*si1][i] = filter[i];
		}
	}


	FloatM1D TimeDom1(FIR_Sig_size1);
	FloatM1D Filter1(FIR_Fil_size1);	

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for (i = 0; i < FIR_Sig_size1; ++i )
		{
			TimeDom1[*si1][i] = timeDomain1[i];	
		}
		for (i = 0; i < FIR_Fil_size1; ++i )
		{
			Filter1[*si1][i] = filter1[i];
		}
	}

	UnsignedS Len1 = 7, Len2 = 4, Len3 = 4; 
	UnsignedS Inc1 = 2, Inc2 = 3, Inc3 = 4; 
	FloatM1D OutpurArray(16,0);  

	//////////////////////
	// Errors 


	FloatM1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.Convolution(EmptyArray, Inc1, Len1, Filter, Inc2, Len2, OutpurArray, Inc3, Len3);		 
	VP.Convolution(TimeDom, Inc1, Len1, EmptyArray, Inc2, Len2, OutpurArray, Inc3, Len3);
	VP.Convolution(TimeDom, Inc1, Len1, EmptyArray, Inc2, Len2, EmptyArray, Inc3, Len3);

	// Error Check (invalid increments)
	VP.Convolution(TimeDom, 0, Len1, Filter, Inc2, Len2, OutpurArray, Inc3, Len3);
	VP.Convolution(TimeDom, Inc1, Len1, Filter, 0, Len2, OutpurArray, 0, Len3);
	VP.Convolution(TimeDom, Inc1, Len1, Filter, Inc2, Len2, OutpurArray, 0, Len3);

	// Error Check (invalid len)
	VP.Convolution(TimeDom, Inc1, 0, Filter, Inc2, Len2, OutpurArray, Inc3, Len3);
	VP.Convolution(TimeDom, Inc1, Len1, Filter, Inc2, 0, OutpurArray, Inc3, Len3);
	VP.Convolution(TimeDom, 0, Len1, Filter, Inc2, Len2, OutpurArray, Inc3, 0); // 2 err

	// Error Check (invalid count of elements)
	VP.Convolution(TimeDom, 5, 6, Filter, Inc2, Len2, OutpurArray, Inc3, Len3);
	VP.Convolution(TimeDom, Inc1, Len1, Filter, 7, 8, OutpurArray, Inc3, Len3);
	VP.Convolution(TimeDom, Inc1, Len1, Filter, Inc2, Len2, OutpurArray, 8, 10);



	//////////////////////
	// Convolution 	 

	
	VP.Convolution(TimeDom, Inc1, Len1, Filter, Inc2, Len2, OutpurArray, Inc3, Len3);

	FloatM1D Result = MATH.FirFilter(TimeDom1, Filter1);	
	for( int i = 0; i < Len3; ++ i)
		CHECK_CLOSE(Result[i], OutpurArray[i*Inc3], epsilon);
	
}

//------------------------------------------------------------------------------
// 
// Tests the single-site version of the UTL_VP::Correlation BIF.
// 
//------------------------------------------------------------------------------

const double filter2[FIR_Fil_size1] = {5, 4, 3, 2,};//inverted filter1

TEST(Corr_S)
{
	cout << endl<<"Corr_S"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	FloatS1D TimeDom(FIR_Sig_size);
	FloatS1D Filter(FIR_Fil_size);	

	int i;
	for (i = 0; i < FIR_Sig_size; ++i )
	{
		TimeDom[i] = timeDomain[i];	
	}
	for (i = 0; i < FIR_Fil_size; ++i )
	{
		Filter[i] = filter[i];
	}

	
	FloatS1D Filter2(FIR_Fil_size1);	
	
	
	for (i = 0; i < FIR_Fil_size1; ++i )
	{
		Filter2[i] = filter2[i];
	}

	UnsignedS Len1 = 7, Len2 = 4, Len3 = 4; 
	UnsignedS Inc1 = 2, Inc2 = 3, Inc3 = 4; 
	FloatS1D OutpurArray(16,0);  

	//////////////////////
	// Errors 

	// Error Check (invalid len)
	VP.Correlation(TimeDom, Inc1, 0, Filter, Inc2, Len2, OutpurArray, Inc3, Len3);
	VP.Correlation(TimeDom, Inc1, Len1, Filter, Inc2, 0, OutpurArray, Inc3, Len3);
	VP.Correlation(TimeDom, 0, Len1, Filter, Inc2, Len2, OutpurArray, Inc3, 0); // 2 err

	// Error Check (invalid increments)
	VP.Correlation(TimeDom, 0, Len1, Filter, Inc2, Len2, OutpurArray, Inc3, Len3);
	VP.Correlation(TimeDom, Inc1, Len1, Filter, 0, Len2, OutpurArray, 0, Len3);
	VP.Correlation(TimeDom, Inc1, Len1, Filter, Inc2, Len2, OutpurArray, 0, Len3);


	// Error Check (invalid count of elements)
	VP.Correlation(TimeDom, 5, 6, Filter, Inc2, Len2, OutpurArray, Inc3, Len3);
	VP.Correlation(TimeDom, Inc1, Len1, Filter, 7, 8, OutpurArray, Inc3, Len3);
	VP.Correlation(TimeDom, Inc1, Len1, Filter, Inc2, Len2, OutpurArray, 8, 10);

	
	//////////////////////
	// Correlation 	 

	
	VP.Correlation(TimeDom, Inc1, Len1, Filter, Inc2, Len2, OutpurArray, Inc3, Len3);

	FloatS1D Result(16,0);
	VP.Convolution(TimeDom, Inc1, Len1, Filter2, 1, Len2, Result, 1, Len3);
	for( int i = 0; i < Len3; ++ i){		
		CHECK_CLOSE(Result[i*1], OutpurArray[i*Inc3], epsilon);
	}
	
}

//------------------------------------------------------------------------------
// 
// Tests the multi-site version of the UTL_VP::Correlation BIF.
// 
//------------------------------------------------------------------------------

TEST(Corr_M)
{
	cout << endl<<"Corr_M"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	FloatM1D TimeDom(FIR_Sig_size);
	FloatM1D Filter(FIR_Fil_size);	

	int i;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	

		for (i = 0; i < FIR_Sig_size; ++i )
		{
			TimeDom[*si1][i] = timeDomain[i];	
		}
		for (i = 0; i < FIR_Fil_size; ++i )
		{
			Filter[*si1][i] = filter[i];
		}
	}
	
	FloatM1D Filter2(FIR_Fil_size1);	
	
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
	
		for (i = 0; i < FIR_Fil_size1; ++i )
		{
			Filter2[*si1][i] = filter2[i];
		}
	}

	UnsignedS Len1 = 7, Len2 = 4, Len3 = 4; 
	UnsignedS Inc1 = 2, Inc2 = 3, Inc3 = 4; 
	FloatM1D OutpurArray(16,0);  

	//////////////////////
	// Errors 

	// Error Check (invalid len)
	VP.Correlation(TimeDom, Inc1, 0, Filter, Inc2, Len2, OutpurArray, Inc3, Len3);
	VP.Correlation(TimeDom, Inc1, Len1, Filter, Inc2, 0, OutpurArray, Inc3, Len3);
	VP.Correlation(TimeDom, 0, Len1, Filter, Inc2, Len2, OutpurArray, Inc3, 0); // 2 err

	// Error Check (invalid increments)
	VP.Correlation(TimeDom, 0, Len1, Filter, Inc2, Len2, OutpurArray, Inc3, Len3);
	VP.Correlation(TimeDom, Inc1, Len1, Filter, 0, Len2, OutpurArray, 0, Len3);
	VP.Correlation(TimeDom, Inc1, Len1, Filter, Inc2, Len2, OutpurArray, 0, Len3);

	// Error Check (invalid count of elements)
	VP.Correlation(TimeDom, 5, 6, Filter, Inc2, Len2, OutpurArray, Inc3, Len3);
	VP.Correlation(TimeDom, Inc1, Len1, Filter, 7, 8, OutpurArray, Inc3, Len3);
	VP.Correlation(TimeDom, Inc1, Len1, Filter, Inc2, Len2, OutpurArray, 8, 10);


	
	//////////////////////
	// Correlation 	 

	
	VP.Correlation(TimeDom, Inc1, Len1, Filter, Inc2, Len2, OutpurArray, Inc3, Len3);

	FloatM1D Result(16,0);
	VP.Convolution(TimeDom, Inc1, Len1, Filter2, 1, Len2, Result, 1, Len3);
	for( int i = 0; i < Len3; ++ i)
		CHECK_CLOSE(Result[i*1], OutpurArray[i*Inc3], epsilon);
	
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

