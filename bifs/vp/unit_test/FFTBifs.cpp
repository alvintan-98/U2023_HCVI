#include "BaseObjSupport.h"
#include "Unison.h"
#include "unit_test/LtxSutMacros.h"
#include <math.h>
#include <complex>


//------------------------------------------------------------------------------
//
// Test for UTL_VP::FFT function.
// Single site variant
//------------------------------------------------------------------------------

TEST(FFT_S)
{
	std::cout << "-------\nStarting FFT_S test\n";
	const int Len = 128;
	FloatS1D result;
	FloatS1D data(Len);
	FloatS1D resultFFT(Len+2);
	FloatS1D emptyArrayF;
	
	// Checking - input array size cannot be zero
    VP.FFT(emptyArrayF,1,resultFFT,1,Len);
	// Checking - Inc1,Incr2,Len must greater than 0
    VP.FFT(data,0,resultFFT,0,0);
	// Checking - Len parameter is not a power of 2
    VP.FFT(data,1,resultFFT,1,Len - 1 );
    // Checking - Len parameter is more than 1048576 (2^20)
    VP.FFT(data,1,resultFFT,1,1048576*2 );
	resultFFT.Resize(Len+1);
    // Checking - Array2 size is less than last index value
    VP.FFT(data,1,resultFFT,1,Len );
    // restoring size 
	resultFFT.Resize(Len+2);

	for (int i = 0; i < Len; i++)
	{
		data[i] = 1+ 2*cos(M_PI * 4.0 * i / (double)Len) 
					  + 3*cos(M_PI * 8.0 * i / (double)Len); 
	}

	result = MATH.FFT(data);
	
	VP.FFT(data,1,resultFFT,1,Len);
	
	for (int i = 0; i < Len+2; ++i)
	{
		if (i == 0 )
		  CHECK_CLOSE(result[0]*Len,resultFFT[0],1e-12);
		else if (i > 1 && i < Len )	
		  CHECK_CLOSE(result[i]*Len/2,resultFFT[i],1e-12);
		else if (i == Len )
		  CHECK_CLOSE(result[1]*Len,resultFFT[Len],1e-12);
		else if (i == Len+1 || i == 1)
		  CHECK_CLOSE(0.0,resultFFT[i],1e-12);
	}
}

//------------------------------------------------------------------------------
//
// Test for UTL_VP::FFT function.
// Multi site variant
//------------------------------------------------------------------------------

TEST(FFT_M)
{
	std::cout << "-------\nStarting FFT_M test\n";
	const int Len = 128;
	FloatM1D result;
	FloatS1D dataS(Len);
	FloatM1D data(Len);
	FloatM1D resultFFT(Len+2);
	FloatM1D    emptyArrayF;
	
	// Checking - input array size cannot be zero
    VP.FFT(emptyArrayF,1,resultFFT,1,Len);
    
	for (int i = 0; i < Len; i++)
	{
		dataS[i] = 1+ 2*cos(M_PI * 4.0 * i / (double)Len) 
					  + 3*cos(M_PI * 8.0 * i / (double)Len); 
	}

	data = dataS;
	result = MATH.FFT(data);
	
	VP.FFT(data,1,resultFFT,1,Len);
	
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (int i = 0; i < Len+2; ++i)
    	{
    		if (i == 0 )
    			CHECK_CLOSE(result[*si1][0]*Len,resultFFT[*si1][0],1e-12);
    		else if (i > 1 && i < Len )	
    			CHECK_CLOSE(result[*si1][i]*Len/2,resultFFT[*si1][i],1e-12);
    		else if (i == Len )
    			CHECK_CLOSE(result[*si1][1]*Len,resultFFT[*si1][Len],1e-12);
    		else if (i == Len+1 || i == 1)
    			CHECK_CLOSE(0.0,resultFFT[*si1][i],1e-12);
    	}
}


//------------------------------------------------------------------------------
//
// Test for UTL_VP::InverseFFT function.
// Single site variant
//------------------------------------------------------------------------------

TEST(InverseFFT_S)
{
	std::cout << "-------\nStarting InverseFFT_S test\n";
	const int Len = 128;
	FloatS1D resultInverseFFT(Len);
	FloatS1D dataFFT(Len+2);
	FloatS1D data(Len);
	FloatS1D emptyArrayF;
	
	// Checking - input array size cannot be zero
    VP.InverseFFT(emptyArrayF,1,resultInverseFFT,1,Len);
	// Checking - Inc1,Incr2,Len must greater than 0
    VP.InverseFFT(dataFFT,0,resultInverseFFT,0,0);
	// Checking - Len parameter is not a power of 2
    VP.InverseFFT(dataFFT,1,resultInverseFFT,1,Len - 1 );
    // Checking - Len parameter is more than 1048576 (2^20)
    VP.InverseFFT(dataFFT,1,resultInverseFFT,1,1048576*2 );

    // Checking - Array1 size is less than (Len+2)
	dataFFT.Resize(Len+1);   
    VP.InverseFFT(dataFFT,1,resultInverseFFT,1,Len );
    // restoring size 
	dataFFT.Resize(Len+2);

    // Checking - Array2 size is less than Len
	resultInverseFFT.Resize(Len-1);   
    VP.InverseFFT(dataFFT,1,resultInverseFFT,1,Len );
    // restoring size 
    resultInverseFFT.Resize(Len);

	
	for (int i = 0; i < Len; i++)
	{
		data[i] = 1+ 2*cos(M_PI * 4.0 * i / (double)Len) 
					  + 3*cos(M_PI * 8.0 * i / (double)Len); 
	}

	VP.FFT(data,1,dataFFT,1,Len);

	VP.InverseFFT(dataFFT,1,resultInverseFFT,1,Len);

	CHECK_ARRAY_CLOSE(data,resultInverseFFT,Len,1e-12);
}

//------------------------------------------------------------------------------
//
// Test for UTL_VP::InverseFFT function.
// Multi site variant
//------------------------------------------------------------------------------

TEST(InverseFFT_M)
{
	std::cout << "-------\nStarting InverseFFT_M test\n";
	const int Len = 128;
	FloatM1D resultInverseFFT(Len);
	FloatM1D dataFFT(Len+2);
	FloatS1D dataS(Len);
	FloatM1D data;
	FloatM1D emptyArrayF;
	
	// Checking - input array size cannot be zero
    VP.InverseFFT(emptyArrayF,1,resultInverseFFT,1,Len);

	
	for (int i = 0; i < Len; i++)
	{
		dataS[i] = 1+ 2*cos(M_PI * 4.0 * i / (double)Len) 
					  + 3*cos(M_PI * 8.0 * i / (double)Len); 
	}

	data = dataS;
	
	VP.FFT(data,1,dataFFT,1,Len);

	VP.InverseFFT(dataFFT,1,resultInverseFFT,1,Len);

	CHECK_ARRAY_CLOSE(data,resultInverseFFT,Len,1e-12);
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
