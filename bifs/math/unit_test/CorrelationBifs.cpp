#include "BaseObjSupport.h"
#include "Unison.h"
#include "unit_test/LtxSutMacros.h"

namespace {
  // dump helper to debug on tester
  bool isDumpDebug() {
    static bool debug = !!::getenv("DUMP_DEBUG");
    return debug;
  }

const int COR_Fsize = 6;
const double array1[COR_Fsize] = { 2.2, 4.5, 26.3, 4.5, 2.9, 4.6};
const double array2[COR_Fsize] = { 7.8, 9.5,  4.6, 4.2, 3.9, 2.9};
const double array3[COR_Fsize] = { 0,   0,    0,   0,   0,   0};

const double result = -0.1871;

const double epsilon = 0.0001; 

const double d_CPCM_filt[] =
    {
     0.003536,  0.005757,  0.001588, -0.001037, -0.001310,  0.000406,
    -0.005459,  0.004647,  0.000406,  0.007847,  0.004445, -0.004238,
    -0.004238, -0.015000, -0.069166, -0.076617, -0.067742, -0.222212,
     0.437869,  0.438273, -0.219183, -0.074809, -0.077333, -0.070771,
    -0.011204, -0.004470,  0.004970,  0.007847,  0.000851,  0.004970,
    -0.005459,  0.000992, -0.001189, -0.001037,  0.002587,  0.005485
    };

const double d_PPCM_filt[] =
    {
     0.014085,  0.006692,  0.005272,  0.002256, -0.000321, -0.006631,
    -0.002372, -0.007357,  0.000365, -0.005158, -0.001924, -0.021737,
    -0.042505, -0.067184, -0.112970, -0.066976, -0.129639,  0.436405,
     0.436415, -0.129639, -0.066976, -0.112970, -0.067184, -0.042495,
    -0.021737, -0.001924, -0.005934,  0.000345, -0.007755, -0.002500,
    -0.006631, -0.000341,  0.002236,  0.005232,  0.006472,  0.015085
    };
}

//------------------------------------------------------------------------------
// 
// Tests the single-site version of the Correlation BIF.
// 
//------------------------------------------------------------------------------

TEST(Correlation_FloatS)
{	
	FloatS1D arr1_S(COR_Fsize);
	FloatS1D arr2_S(COR_Fsize);
	FloatS1D arr3_S(COR_Fsize+1);
	FloatS1D arr4_S(COR_Fsize);

	int i;
	for (i = 0; i < COR_Fsize; ++i )
	{
		arr1_S[i] = array1[i];
		arr2_S[i] = array2[i];
		arr3_S[i] = array2[i];
		arr4_S[i] = array3[i];
	}

	arr3_S[COR_Fsize] = 0.0;

	FloatS res = MATH.Correlation(arr1_S, arr2_S);
	CHECK_CLOSE( result, res, epsilon);

	// Error Check (the length of the input arrays are not equal)
	res = MATH.Correlation(arr1_S, arr3_S);
	CHECK_CLOSE( 0, res, epsilon);

	// Error Check (division by 0)
	res = MATH.Correlation(arr1_S, arr4_S);		
	CHECK_CLOSE( 0, res, epsilon);
}

//------------------------------------------------------------------------------
// 
// Tests the multi-site version of the Correlation BIF.
// 
//------------------------------------------------------------------------------

TEST(Correlation_FloatM)
{	
	FloatM1D arr1(COR_Fsize);
	FloatM1D arr2(COR_Fsize);
	FloatM1D arr3(COR_Fsize+1);
	FloatM1D arr4(COR_Fsize);

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1){	
		for (int i = 0; i < COR_Fsize; ++i )
		{
			arr1[*si1][i] = array1[i];
			arr2[*si1][i] = array2[i];
			arr3[*si1][i] = array2[i];
			arr4[*si1][i] = array3[i];
		}
		arr3[*si1][COR_Fsize] = 0.0;
	}
	

	FloatM res = MATH.Correlation(arr1, arr2);
	
	for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1){
	
		CHECK_CLOSE(res[*si1], result, epsilon);
	}

	// Error Check (the length of the input arrays are not equal)
	res = MATH.Correlation(arr1, arr3);
	CHECK_CLOSE( 0, res, epsilon);

	// Error Check (division by 0)
	res = MATH.Correlation(arr1, arr4);		
	CHECK_CLOSE( 0, res, epsilon);
}



const int COR_Fsize1 = 5;
const int COR_Fsize2 = 10;
const int COR_Fsize3 = COR_Fsize1-1;

const double array1_[COR_Fsize1] = { 2.2, 4.5, 26.3, 4.5, 2.9};
const double array2_[COR_Fsize2] = { 7.8, 9.5,  4.6, 4.2, 3.9, 2.9, 1.1, 9.5, 4.7, 2.4 };

//------------------------------------------------------------------------------
// 
// Tests the single-site version of the Correlated BIF.
// 
//------------------------------------------------------------------------------

TEST(Correlated_FloatS)
{
	if (isDumpDebug())
		std::cout << std::endl<<"Correlated_FloatS"<<std::endl; 
	/////////////////////////////////////////////////////////
	//Check with positive indices 
	///////////////////////////////////////////////////////// 
	if (isDumpDebug())
		std::cout << "Check with positive indices"<<std::endl; 
	const int start = 2;
	const int end = 7;

	const int resSize = end - start;
	const double result[resSize] = { 0.2247, -0.3032, -0.5568, 0.9167, -0.0265 };

	FloatS1D arr1_S(COR_Fsize1);
	FloatS1D arr2_S(COR_Fsize2);		

	int i;
	for (i = 0; i < COR_Fsize1; ++i )
	{
		arr1_S[i] = array1_[i];
		arr2_S[i] = array2_[i];
	}
	for (i = COR_Fsize1; i < COR_Fsize2; ++i )
	{
		arr2_S[i] = array2_[i];
	}


	FloatS1D res = MATH.Correlated(arr1_S, arr2_S, start, end);
	for(i = 0; i < resSize; ++i)
		CHECK_CLOSE( result[i], res[i], epsilon);

	///////////////////////////////////////////////////////
	//Check with negative indices 
	///////////////////////////////////////////////////////// 
	if (isDumpDebug())
		std::cout << "Check with negative indices "<<std::endl; 
	const int start1 = -8;
	const int end1 = -4;

	const int resSize1 = end1 - start1;
	const double result1[resSize1] = { 0.2247, -0.3032, -0.5568, 0.9167};		

	FloatS1D res1 = MATH.Correlated(arr1_S, arr2_S, start1, end1);	
	for(i = 0; i < resSize1; ++i)
		CHECK_CLOSE( result1[i], res1[i], epsilon);


	///////////////////////////////////////////////////////
	//Check with one negative and one positive indices 
	///////////////////////////////////////////////////////// 
	if (isDumpDebug())
		std::cout << "Check with one negative and one positive indices"<<std::endl;  

	const int start2 = -1;
	const int end2 = 9;

	const int resSize2 = end2 - start2;
	const double result2[resSize2] = { 0.7870, -0.3052, -0.2345, 0.2247, -0.3032, -0.5568,
		0.9167, -0.0265, -0.8262, 0.4156};		

	FloatS1D res2 = MATH.Correlated(arr1_S, arr2_S, start2, end2);	
	for(i = 0; i < resSize2; ++i)
		CHECK_CLOSE( result2[i], res2[i], epsilon);


	///////////////////////////////////////////////////////
	//Check with equal indices 
	///////////////////////////////////////////////////////// 
	if (isDumpDebug())
		std::cout << "Check with equal indices "<<std::endl;   

	const int start3 = 3;
	const int end3 = 3;

	const int resSize3 = end3 - start3;	

	FloatS1D res3 = MATH.Correlated(arr1_S, arr2_S, start3, end3);	
	CHECK_EQUAL( 0, res3.GetSize());


	///////////////////////////////////////////////////////
	// Error Check (the size of the second array is less than size of the first; wrong End index)
	/////////////////////////////////////////////////////////
	if (isDumpDebug())
		std::cout << std::endl<<"Error Check 0"<<std::endl;   
	 
	FloatS1D arr3_S(COR_Fsize3);		
	
	for (i = 0; i < COR_Fsize3 ; ++i )
	{		
		arr3_S[i] = array2_[i];
	}
	FloatS1D res_e = MATH.Correlated(arr1_S, arr3_S, start, end);	
	CHECK_EQUAL( 0, res_e.GetSize());

	///////////////////////////////////////////////////////
	// Error Check ( Start > End)
	///////////////////////////////////////////////////////// 
	if (isDumpDebug())
		std::cout << std::endl<<"Error Check 1"<<std::endl;   

	res_e = MATH.Correlated(arr1_S, arr2_S, 5, -1);	
	CHECK_EQUAL( 0, res_e.GetSize());

	///////////////////////////////////////////////////////
	// Error Check ( wrong index Start)
	///////////////////////////////////////////////////////// 
	if (isDumpDebug())
		std::cout << std::endl<<"Error Check 2"<<std::endl;   

	res_e = MATH.Correlated(arr1_S, arr2_S, -1*COR_Fsize2, end);	
	CHECK_EQUAL( 0, res_e.GetSize());

	///////////////////////////////////////////////////////
	// Error Check ( wrong index End)
	///////////////////////////////////////////////////////// 
	if (isDumpDebug())
		std::cout << std::endl<<"Error Check 3"<<std::endl;   

	res_e = MATH.Correlated(arr1_S, arr2_S, start, COR_Fsize2 + 1);	
	CHECK_EQUAL( 0, res_e.GetSize());

	///////////////////////////////////////////////////////
	//Error Check (bad denominator, division by 0)
	///////////////////////////////////////////////////////// 
	if (isDumpDebug())
		std::cout << std::endl<<"Error Check 4"<<std::endl;   

	FloatS1D arr4_S(COR_Fsize1);
	const double array3_[COR_Fsize] = { -1,   -1,   -1,   -1,   -1 };	
	for (i = 0; i < COR_Fsize1; ++i )
	{
		arr4_S[i] = array3_[i];
	}
	res_e = MATH.Correlated(arr4_S, arr2_S, start, end);	
	CHECK_EQUAL( 0, res_e.GetSize());
}


//------------------------------------------------------------------------------
// 
// Tests the multi-site version of the Correlated BIF.
// 
//------------------------------------------------------------------------------

TEST(Correlated_FloatM)
{
	if (isDumpDebug())
		std::cout << std::endl<<"Correlated_FloatM"<<std::endl; 
	/////////////////////////////////////////////////////////
	//Check with positive indices 
	///////////////////////////////////////////////////////// 
	if (isDumpDebug())
		std::cout << "Check with positive indices"<<std::endl; 

	const int start = 2;
	const int end = 7;

	const int resSize = end - start;
	const double result[resSize] = { 0.2247, -0.3032, -0.5568, 0.9167, -0.0265 };

	FloatM1D arr1(COR_Fsize1);
	FloatM1D arr2(COR_Fsize2);		

	int i;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1){	
		for (i = 0; i < COR_Fsize1; ++i )
		{
			arr1[*si1][i] = array1_[i];
			arr2[*si1][i] = array2_[i];
		}
		for (i = COR_Fsize1; i < COR_Fsize2; ++i )
		{
			arr2[*si1][i] = array2_[i];
		}
	}


	FloatM1D res = MATH.Correlated(arr1, arr2, start, end);
	for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1){
		for(i = 0; i < resSize; ++i)
			CHECK_CLOSE( result[i], res[*si1][i], epsilon);
	}

	///////////////////////////////////////////////////////
	//Check with negative indices 
	///////////////////////////////////////////////////////// 
	if (isDumpDebug())
		std::cout << "Check with negative indices"<<std::endl;  

	const int start1 = -8;
	const int end1 = -4;

	const int resSize1 = end1 - start1;
	const double result1[resSize1] = { 0.2247, -0.3032, -0.5568, 0.9167};		

	FloatM1D res1 = MATH.Correlated(arr1, arr2, start1, end1);	
	for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1){
		for(i = 0; i < resSize1; ++i)
			CHECK_CLOSE( result1[i], res1[*si1][i], epsilon);
	}

	///////////////////////////////////////////////////////
	//Check with one negative and one positive indices 
	///////////////////////////////////////////////////////// 
	if (isDumpDebug())
		std::cout << "Check with one negative and one positive indices"<<std::endl;  

	const int start2 = -1;
	const int end2 = 9;

	const int resSize2 = end2 - start2;
	const double result2[resSize2] = { 0.7870, -0.3052, -0.2345, 0.2247, -0.3032, -0.5568,
		0.9167, -0.0265, -0.8262, 0.4156};		

	FloatM1D res2 = MATH.Correlated(arr1, arr2, start2, end2);	
	for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1){
		for(i = 0; i < resSize2; ++i)
			CHECK_CLOSE( result2[i], res2[*si1][i], epsilon);
	}

	///////////////////////////////////////////////////////
	//Check with equal indices 
	///////////////////////////////////////////////////////// 
	if (isDumpDebug())
		std::cout << "Check with equal indices "<<std::endl;  

	const int start3 = -3;
	const int end3 = -3;

	const int resSize3 = end3 - start3;	

	FloatM1D res3 = MATH.Correlated(arr1, arr2, start3, end3);	
	CHECK_EQUAL( 0, res3.GetSize());


	///////////////////////////////////////////////////////
	// Error Check (the size of the second array is less than size of the first; wrong End index)
	/////////////////////////////////////////////////////////
	if (isDumpDebug())
		std::cout << std::endl<<"Error Check 0"<<std::endl;   

	FloatM1D arr3(COR_Fsize3);		

	for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1){
		for (i = 0; i < COR_Fsize3 ; ++i )
		{		
			arr3[*si1][i] = array2_[i];
		}
	}
	FloatM1D res_e = MATH.Correlated(arr1, arr3, start, end);	
	CHECK_EQUAL( 0, res_e.GetSize());

	///////////////////////////////////////////////////////
	// Error Check ( Start > End)
	///////////////////////////////////////////////////////// 
	if (isDumpDebug())
		std::cout << std::endl<<"Error Check 1"<<std::endl;  

	res_e = MATH.Correlated(arr1, arr2, 5, -1);	
	CHECK_EQUAL( 0, res_e.GetSize());

	///////////////////////////////////////////////////////
	// Error Check ( wrong index Start)
	///////////////////////////////////////////////////////// 
	if (isDumpDebug())
		std::cout << std::endl<<"Error Check 2"<<std::endl;  

	res_e = MATH.Correlated(arr1, arr2, -1*COR_Fsize2, end);	
	CHECK_EQUAL( 0, res_e.GetSize());

	///////////////////////////////////////////////////////
	// Error Check ( wrong index End)
	///////////////////////////////////////////////////////// 
	if (isDumpDebug())
		std::cout << std::endl<<"Error Check 3"<<std::endl;  

	res_e = MATH.Correlated(arr1, arr2, start, COR_Fsize2 + 1);	
	CHECK_EQUAL( 0, res_e.GetSize());

	///////////////////////////////////////////////////////
	//Error Check (bad denominator, division by 0)
	///////////////////////////////////////////////////////// 
	if (isDumpDebug())
		std::cout << std::endl<<"Error Check 4"<<std::endl;   

	FloatM1D arr4(COR_Fsize1);
	const double array3_[COR_Fsize] = { -1,   -1,   -1,   -1,   -1 };	
	for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1){
		for (i = 0; i < COR_Fsize1; ++i )
		{
			arr4[*si1][i] = array3_[i];
		}
	}
	res_e = MATH.Correlated(arr4, arr2, start, end);	
	CHECK_EQUAL( 0, res_e.GetSize());	
	
}


//------------------------------------------------------------------------------
// 
// Tests the single-site version of the CorrelatedOpen BIF.
// 
//------------------------------------------------------------------------------

TEST(CorrelatedOpen_FloatS)
{
	if (isDumpDebug())
		std::cout << std::endl<<"CorrelatedOpen_FloatS"<<std::endl; 
	/////////////////////////////////////////////////////////
	//Check with positive indices 
	///////////////////////////////////////////////////////// 
	if (isDumpDebug())
		std::cout << "Check with positive indices"<<std::endl; 
	const int start = 2;
	const int end = 7;

	const int resSize = end - start;
	const double result[resSize] = { 0.2247, -0.3032, -0.5568, 0.9167, 0.2373 };

	FloatS1D arr1_S(COR_Fsize1);
	FloatS1D arr2_S(COR_Fsize2);		

	int i;
	for (i = 0; i < COR_Fsize1; ++i )
	{
		arr1_S[i] = array1_[i];
		arr2_S[i] = array2_[i];
	}
	for (i = COR_Fsize1; i < COR_Fsize2; ++i )
	{
		arr2_S[i] = array2_[i];
	}


	FloatS1D res = MATH.CorrelatedOpen(arr1_S, arr2_S, start, end);
	for(i = 0; i < resSize; ++i)
		CHECK_CLOSE( result[i], res[i], epsilon);

	///////////////////////////////////////////////////////
	//Check with negative indices 
	///////////////////////////////////////////////////////// 
	if (isDumpDebug())
		std::cout << "Check with negative indices "<<std::endl; 
	const int start1 = -8;
	const int end1 = -4;

	FloatS1D res1 = MATH.CorrelatedOpen(arr1_S, arr2_S, start1, end1);	
	CHECK_EQUAL( 0, res1.GetSize());


	///////////////////////////////////////////////////////
	//Check with one negative and one positive indices 
	///////////////////////////////////////////////////////// 
	if (isDumpDebug())
		std::cout << "Check with one negative and one positive indices"<<std::endl;  

	const int start2 = -1;
	const int end2 = 9;

	const int resSize2 = end2 - start2;
	const double result2[resSize2] = { 0.7132, -0.3052, -0.2345, 0.2247, -0.3032, -0.5568,
			0.9167, 0.2373, -0.1782, -0.4198 };
	

	FloatS1D res2 = MATH.CorrelatedOpen(arr1_S, arr2_S, start2, end2);	
	for(i = 0; i < resSize2; ++i)
		CHECK_CLOSE( result2[i], res2[i], epsilon);

	///////////////////////////////////////////////////////
	//Check with equal indices 
	///////////////////////////////////////////////////////// 
	if (isDumpDebug())
		std::cout << "Check with equal indices "<<std::endl;   

	const int start3 = 3;
	const int end3 = 3;

	const int resSize3 = end3 - start3;	

	FloatS1D res3 = MATH.CorrelatedOpen(arr1_S, arr2_S, start3, end3);	
	CHECK_EQUAL( 0, res3.GetSize());


	///////////////////////////////////////////////////////
	// Error Check (the size of the second array is less than size of the first; wrong End index)
	/////////////////////////////////////////////////////////
	if (isDumpDebug())
		std::cout << std::endl<<"Error Check 0"<<std::endl;   
	 
	FloatS1D arr3_S(COR_Fsize3);		
	
	for (i = 0; i < COR_Fsize3 ; ++i )
	{		
		arr3_S[i] = array2_[i];
	}
	FloatS1D res_e = MATH.CorrelatedOpen(arr1_S, arr3_S, start, end);	
	CHECK_EQUAL( 0, res_e.GetSize());

	///////////////////////////////////////////////////////
	// Error Check ( Start > End)
	///////////////////////////////////////////////////////// 
	if (isDumpDebug())
		std::cout << std::endl<<"Error Check 1"<<std::endl;   

	res_e = MATH.CorrelatedOpen(arr1_S, arr2_S, 5, -1);	
	CHECK_EQUAL( 0, res_e.GetSize());

	///////////////////////////////////////////////////////
	// Error Check ( wrong index Start)
	///////////////////////////////////////////////////////// 
	if (isDumpDebug())
		std::cout << std::endl<<"Error Check 2"<<std::endl;   

	res_e = MATH.CorrelatedOpen(arr1_S, arr2_S, -1*COR_Fsize2, end);	
	CHECK_EQUAL( 0, res_e.GetSize());

	///////////////////////////////////////////////////////
	// Error Check ( wrong index End)
	///////////////////////////////////////////////////////// 
	if (isDumpDebug())
		std::cout << std::endl<<"Error Check 3"<<std::endl;   

	res_e = MATH.CorrelatedOpen(arr1_S, arr2_S, start, COR_Fsize2 + 1);	
	CHECK_EQUAL( 0, res_e.GetSize());

	///////////////////////////////////////////////////////
	//Error Check (bad denominator, division by 0)
	///////////////////////////////////////////////////////// 
	if (isDumpDebug())
		std::cout << std::endl<<"Error Check 4"<<std::endl;   

	FloatS1D arr4_S(COR_Fsize1);
	const double array3_[COR_Fsize] = { -1,   -1,   -1,   -1,   -1 };	
	for (i = 0; i < COR_Fsize1; ++i )
	{
		arr4_S[i] = array3_[i];
	}
	res_e = MATH.CorrelatedOpen(arr4_S, arr2_S, start, end);	
	CHECK_EQUAL( 0, res_e.GetSize());
}


//------------------------------------------------------------------------------
// 
// Tests the multi-site version of the CorrelatedOpen BIF.
// 
//------------------------------------------------------------------------------

TEST(CorrelatedOpen_FloatM)
{
	if (isDumpDebug())
		std::cout << std::endl<<"CorrelatedOpen_FloatM"<<std::endl; 
	/////////////////////////////////////////////////////////
	//Check with positive indices 
	///////////////////////////////////////////////////////// 
	if (isDumpDebug())
		std::cout << "Check with positive indices"<<std::endl; 

	const int start = 2;
	const int end = 7;

	const int resSize = end - start;
	const double result[resSize] = { 0.2247, -0.3032, -0.5568, 0.9167, 0.2373};

	FloatM1D arr1(COR_Fsize1);
	FloatM1D arr2(COR_Fsize2);		

	int i;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1){	
		for (i = 0; i < COR_Fsize1; ++i )
		{
			arr1[*si1][i] = array1_[i];
			arr2[*si1][i] = array2_[i];
		}
		for (i = COR_Fsize1; i < COR_Fsize2; ++i )
		{
			arr2[*si1][i] = array2_[i];
		}
	}


	FloatM1D res = MATH.CorrelatedOpen(arr1, arr2, start, end);	
	for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1){
		for(i = 0; i < resSize; ++i)
			CHECK_CLOSE( result[i], res[*si1][i], epsilon);
	}

	///////////////////////////////////////////////////////
	//Check with negative indices 
	///////////////////////////////////////////////////////// 
	if (isDumpDebug())
		std::cout << "Check with negative indices"<<std::endl;  

	const int start1 = -8;
	const int end1 = -4;

	const int resSize1 = end1 - start1;	

	FloatM1D res1 = MATH.CorrelatedOpen(arr1, arr2, start1, end1);	
	CHECK_EQUAL( 0, res1.GetSize());

	///////////////////////////////////////////////////////
	//Check with one negative and one positive indices 
	///////////////////////////////////////////////////////// 
	if (isDumpDebug())
		std::cout << "Check with one negative and one positive indices"<<std::endl;  

	const int start2 = -1;
	const int end2 = 9;

	const int resSize2 = end2 - start2;	
	const double result2[resSize2] = { 0.7132, -0.3052, -0.2345, 0.2247, -0.3032, -0.5568,
			0.9167, 0.2373, -0.1782, -0.4198 };

	FloatM1D res2 = MATH.CorrelatedOpen(arr1, arr2, start2, end2);	
	for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1){
		for(i = 0; i < resSize2; ++i)
			CHECK_CLOSE( result2[i], res2[*si1][i], epsilon);
	}

	///////////////////////////////////////////////////////
	//Check with equal indices 
	///////////////////////////////////////////////////////// 
	if (isDumpDebug())
		std::cout << "Check with equal indices "<<std::endl;  

	const int start3 = -3;
	const int end3 = -3;

	const int resSize3 = end3 - start3;	

	FloatM1D res3 = MATH.CorrelatedOpen(arr1, arr2, start3, end3);	
	CHECK_EQUAL( 0, res3.GetSize());


	///////////////////////////////////////////////////////
	// Error Check (the size of the second array is less than size of the first; wrong End index)
	/////////////////////////////////////////////////////////
	if (isDumpDebug())
		std::cout << std::endl<<"Error Check 0"<<std::endl;   

	FloatM1D arr3(COR_Fsize3);		

	for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1){
		for (i = 0; i < COR_Fsize3 ; ++i )
		{		
			arr3[*si1][i] = array2_[i];
		}
	}
	FloatM1D res_e = MATH.CorrelatedOpen(arr1, arr3, start, end);	
	CHECK_EQUAL( 0, res_e.GetSize());

	///////////////////////////////////////////////////////
	// Error Check ( Start > End)
	///////////////////////////////////////////////////////// 
	if (isDumpDebug())
		std::cout << std::endl<<"Error Check 1"<<std::endl;  

	res_e = MATH.CorrelatedOpen(arr1, arr2, 5, -1);	
	CHECK_EQUAL( 0, res_e.GetSize());

	///////////////////////////////////////////////////////
	// Error Check ( wrong index Start)
	///////////////////////////////////////////////////////// 
	if (isDumpDebug())
		std::cout << std::endl<<"Error Check 2"<<std::endl;  

	res_e = MATH.CorrelatedOpen(arr1, arr2, -1*COR_Fsize2, end);	
	CHECK_EQUAL( 0, res_e.GetSize());

	///////////////////////////////////////////////////////
	// Error Check ( wrong index End)
	///////////////////////////////////////////////////////// 
	if (isDumpDebug())
		std::cout << std::endl<<"Error Check 3"<<std::endl;  

	res_e = MATH.CorrelatedOpen(arr1, arr2, start, COR_Fsize2 + 1);	
	CHECK_EQUAL( 0, res_e.GetSize());

	///////////////////////////////////////////////////////
	//Error Check (bad denominator, division by 0)
	///////////////////////////////////////////////////////// 
	if (isDumpDebug())
		std::cout << std::endl<<"Error Check 4"<<std::endl;   

	FloatM1D arr4(COR_Fsize1);
	const double array3_[COR_Fsize] = { -1,   -1,   -1,   -1,   -1 };	
	for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1){
		for (i = 0; i < COR_Fsize1; ++i )
		{
			arr4[*si1][i] = array3_[i];
		}
	}
	res_e = MATH.CorrelatedOpen(arr4, arr2, start, end);	
	CHECK_EQUAL( 0, res_e.GetSize());
	
}


const int FIR_Sig_size = 4;
const int FIR_Fil_size = 4;

const double timeDomain[FIR_Sig_size] = {1, 2, 4, 8};
const double filter[FIR_Fil_size] = {2, 3, 4, 5};

//------------------------------------------------------------------------------
// 
// Helper function for Filter testing functions.
// 
//------------------------------------------------------------------------------

// The convolution theorem states that under suitable conditions 
// the Fourier transform of a convolution is the pointwise product of Fourier transforms.
// FT{conv(f, g)} = FT{f}*FT{g} or
// conv(f, g) = IFT{ FT{f}*FT{g} }
// 
static FloatS1D SameSize_FFTConvolution(const double* timeDomain, const double* filter, unsigned int N)
{
	// Resul = InverseFFT( FFT(TimeDom) * FFT(Filter))
	 
	//create complex numbers from given real
	FloatS1D CmplTimeDom(N*2);
	FloatS1D CmplFilter(N*2);

	int i,j;
	for (i = 0, j=0; i < N; ++i, j+=2 )
	{
		CmplTimeDom[j] = timeDomain[i];	
		CmplTimeDom[j+1] = 0;
	
		CmplFilter[j] = filter[i];
		CmplFilter[j+1]=0;
	}

	//Calculate FFTs
	FloatS1D X1 = MATH.ComplexFFT(CmplTimeDom);

	FloatS1D X2 = MATH.ComplexFFT(CmplFilter);

	//multiply
	FloatS1D Y = MATH.ComplexMultiply(X1, X2);	
	for (i = 0; i < 2*N; i+=2 )
	{
		Y[i] *= N;
		Y[i+1] *= N;
	}

	//inverse
	FloatS1D  y_fft = MATH.InverseComplexFFT(Y);

	return y_fft;

}

//------------------------------------------------------------------------------
// 
// Tests the single-site version of the FirFilter BIF.
// 
//------------------------------------------------------------------------------

TEST(FirFilter_FloatS)
{
	if (isDumpDebug())
		std::cout << std::endl<<"FirFilter_FloatS"<<std::endl; 

	///////////////////////
	//Inilialize arrays
 
	FloatS1D TimeDom(FIR_Sig_size);
	FloatS1D Filter(FIR_Fil_size);

	FloatS1D Filter2(FIR_Sig_size+2);	

	int i;
	for (i = 0; i < FIR_Sig_size; ++i )
	{
		TimeDom[i] = timeDomain[i];	
	}
	for (i = 0; i < FIR_Fil_size; ++i )
	{
		Filter[i] = filter[i];
	}

	//////////////////////
	// Errors 

	// Error Check (compare TimeDomain and Filter sizes)
	FloatS1D Result = MATH.FirFilter(TimeDom, Filter2);	
	CHECK_EQUAL( 0, Result.GetSize());

	//////////////////////
	// Filtering 	 
	 
	Result = MATH.FirFilter(TimeDom, Filter); 	
	
	FloatS1D y_fft = SameSize_FFTConvolution(timeDomain, filter, FIR_Sig_size);
	
	int j;
	for (i = 0, j=0; i < FIR_Sig_size; ++i, j+=2 )
	{
		CHECK_CLOSE(y_fft[j], Result[i], epsilon);
	}

}
//------------------------------------------------------------------------------
// 
// Tests the multi-site version of the FirFilter BIF.
// 
//------------------------------------------------------------------------------

TEST(FirFilter_FloatM)
{
	if (isDumpDebug())
		std::cout << std::endl<<"FirFilter_FloatM"<<std::endl; 

	///////////////////////
	//Inilialize arrays
 
	FloatM1D TimeDom(FIR_Sig_size);
	FloatM1D Filter(FIR_Fil_size);

	FloatM1D Filter2(FIR_Sig_size+2);	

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

	//////////////////////
	// Errors 

	// Error Check (compare TimeDomain and Filter sizes)
	FloatM1D Result = MATH.FirFilter(TimeDom, Filter2);	
	CHECK_EQUAL( 0, Result.GetSize());

	//////////////////////
	// Filtering 	 
	 
	Result = MATH.FirFilter(TimeDom, Filter); 	

	FloatS1D y_fft = SameSize_FFTConvolution(timeDomain, filter, FIR_Sig_size);
	
	int j;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		for (i = 0, j=0; i < FIR_Sig_size; ++i, j+=2 )
		{		
			CHECK_CLOSE(y_fft[j], Result[*si1][i], epsilon);
		}
	}
	

}


//------------------------------------------------------------------------------
// 
// Tests the single-site version of the FirFilterOpen BIF.
// 
//------------------------------------------------------------------------------
TEST(FirFilterOpen_FloatS)
{
	if (isDumpDebug())
		std::cout << std::endl<<"FirFilterOpen_FloatS"<<std::endl; 

	///////////////////////
	//Inilialize arrays
 
	FloatS1D TimeDom(FIR_Sig_size);
	FloatS1D Filter(FIR_Fil_size);

	FloatS1D Filter2(FIR_Sig_size+2);	

	int i;
	for (i = 0; i < FIR_Sig_size; ++i )
	{
		TimeDom[i] = timeDomain[i];	
	}
	for (i = 0; i < FIR_Fil_size; ++i )
	{
		Filter[i] = filter[i];
	}

	//////////////////////
	// Errors 

	// Error Check (compare TimeDomain and Filter sizes)
	FloatS1D Result = MATH.FirFilterOpen(TimeDom, Filter2);
	CHECK_EQUAL( 0, Result.GetSize());

	//////////////////////
	// Filtering 	 
	 
	Result = MATH.FirFilterOpen(TimeDom, Filter);

	//checking
	const int newSize = 8;//(4+4-1)=7 < 8(=2pow3)
	double* pTimeDomain = new double [newSize];
	double* pFilter = new double[newSize];
	

	for(int  i = 0; i< FIR_Sig_size; ++i)
	{
		pTimeDomain[i] = timeDomain[i];
	}
	
	for(int  i = FIR_Sig_size; i< newSize; ++i)
	{
		pTimeDomain[i] = 0;
	}

	for(int  i = 0; i < FIR_Fil_size; ++i)
	{
		pFilter[i] = filter[i];
	}
	
	for(int  i = FIR_Fil_size; i< newSize; ++i)
	{
		pFilter[i] = 0.0;
	}

	FloatS1D y_fft = SameSize_FFTConvolution(pTimeDomain, pFilter, newSize);
	
	int j;
	for (i = 0, j=0; i < FIR_Sig_size + FIR_Fil_size - 1; ++i, j+=2 )
	{
		CHECK_CLOSE(y_fft[j], Result[i], epsilon);		
	}

	delete [] pTimeDomain;
	delete [] pFilter;

}

//------------------------------------------------------------------------------
// 
// Tests the multi-site version of the FirFilterOpen BIF.
// 
//------------------------------------------------------------------------------
TEST(FirFilterOpen_FloatM)
{
	if (isDumpDebug())
		std::cout << std::endl<<"FirFilterOpen_FloatM"<<std::endl; 

	///////////////////////
	//Inilialize arrays
 
	FloatM1D TimeDom(FIR_Sig_size);
	FloatM1D Filter(FIR_Fil_size);

	FloatM1D Filter2(FIR_Sig_size+2);	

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

	//////////////////////
	// Errors 

	// Error Check (compare TimeDomain and Filter sizes)
	FloatM1D Result = MATH.FirFilterOpen(TimeDom, Filter2);
	CHECK_EQUAL( 0, Result.GetSize());

	//////////////////////
	// Filtering 	 
	 
	Result = MATH.FirFilterOpen(TimeDom, Filter);

	//checking
	const int newSize = 8;//(4+4-1)=7 < 8(=2pow3)
	double* pTimeDomain = new double [newSize];
	double* pFilter = new double[newSize]; 
	

	for(int  i = 0; i< FIR_Sig_size; ++i)
	{
		pTimeDomain[i] = timeDomain[i];
	}
	
	for(int  i = FIR_Sig_size; i< newSize; ++i)
	{
		pTimeDomain[i] = 0;
	}

	for(int  i = 0; i < FIR_Fil_size; ++i)
	{
		pFilter[i] = filter[i];
	}
	
	for(int  i = FIR_Fil_size; i< newSize; ++i)
	{
		pFilter[i] = 0.0;
	}

	FloatS1D y_fft = SameSize_FFTConvolution(pTimeDomain, pFilter, newSize);
	
	int j;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		for (i = 0, j=0; i < FIR_Sig_size + FIR_Fil_size - 1; ++i, j+=2 )		
		{
			CHECK_CLOSE(y_fft[j], Result[*si1][i], epsilon);
		}
	}
	delete [] pTimeDomain;
	delete [] pFilter;


}
//------------------------------------------------------------------------------
// 
// Tests the single-site version of the Cpcm BIF.
// 
//------------------------------------------------------------------------------

const double d_CPCM_timeDom[] =
    {
     0.006,  0.007,  0.008, -0.007, -0.000,  0.006,
    -0.009,  0.007,  0.006,  0.007,  0.005, -0.008,
    -0.004, -0.01, -0.069, -0.076, -0.742, -0.222, 
     0.469,  0.473, -0.283, -0.009, -0.333, -0.071,
    -0.204, -0.070,  0.000,  0.007,  0.851,  0.070, 
    -0.059,  0.002, -0.089, -0.037,  0.087,  0.085
    };

unsigned int D_CPCM_TIMEDOM_LEN = (sizeof (d_CPCM_timeDom) / sizeof (double));


extern unsigned int D_CPCM_FILT_LEN;



TEST(Cpcm_FloatS)
{
	if (isDumpDebug())
		std::cout << std::endl<<"Cpcm_FloatS"<<std::endl; 

	///////////////////////
	//Inilialize arrays
 
	FloatS1D TimeDom(D_CPCM_TIMEDOM_LEN);
	FloatS1D TimeDom1(FIR_Sig_size);
	FloatS1D Filter(D_CPCM_FILT_LEN);

	int i, j;
	for (i = 0; i < D_CPCM_TIMEDOM_LEN; ++i )
	{
		TimeDom[i] = d_CPCM_timeDom[i];	
	}	
	for (i = 0; i < FIR_Sig_size; ++i )
	{
		TimeDom1[i] = timeDomain[i];	
	}

	//////////////////////
	// Errors 


	//////////////////////
	// Filtering 	 
	 
	FloatS1D Result = MATH.Cpcm(TimeDom);
	FloatS1D fft_Res = SameSize_FFTConvolution(d_CPCM_timeDom, d_CPCM_filt, D_CPCM_FILT_LEN);

	for(i = 0, j=0; i < D_CPCM_FILT_LEN; ++i, j+=2)
	{
	   CHECK_CLOSE(fft_Res[j], Result[i], epsilon);	   
	}

	FloatS1D Result1 = MATH.Cpcm(TimeDom1);	
	
}
//------------------------------------------------------------------------------
// 
// Tests the multi-site version of the Cpcm BIF.
// 
//------------------------------------------------------------------------------
TEST(Cpcm_FloatM)
{
	if (isDumpDebug())
		std::cout << std::endl<<"Cpcm_FloatM"<<std::endl; 

	///////////////////////
	//Inilialize arrays
 
	FloatM1D TimeDom(D_CPCM_TIMEDOM_LEN);
	FloatM1D TimeDom1(FIR_Sig_size);
	FloatM1D Filter(D_CPCM_FILT_LEN);

	int i, j;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		for (i = 0; i < D_CPCM_TIMEDOM_LEN; ++i )
		{
			TimeDom[*si1][i] = d_CPCM_timeDom[i];	
		}	
		for (i = 0; i < FIR_Sig_size; ++i )
		{
			TimeDom1[*si1][i] = timeDomain[i];	
		}
	}

	//////////////////////
	// Errors 


	//////////////////////
	// Filtering 	 
	 
	FloatM1D Result = MATH.Cpcm(TimeDom);
	FloatS1D fft_Res = SameSize_FFTConvolution(d_CPCM_timeDom, d_CPCM_filt, D_CPCM_FILT_LEN);

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		for(i = 0, j=0; i < D_CPCM_FILT_LEN; ++i, j+=2)
		{
			CHECK_CLOSE(fft_Res[j], Result[*si1][i], epsilon);	   
		}
	}

	FloatM1D Result1 = MATH.Cpcm(TimeDom1);
}


//------------------------------------------------------------------------------
// 
// Tests the single-site version of the Ppcm BIF.
// 
//------------------------------------------------------------------------------

const double d_PPCM_timeDom[] =
    {
     0.016,  0.008,  0.008, -0.007, -0.000,  0.006,
	-0.059,  0.002, -0.089, -0.037,  0.087,  0.085,    
    -0.004, -0.01,  -0.069, -0.076, -0.742, -0.222, 
	-0.009,  0.007,  0.006,  0.007,  0.005, -0.008,
     0.469,  0.473, -0.283, -0.009, -0.333, -0.071,
    -0.204, -0.070,  0.000,  0.007,  0.851,  0.070,     
    };

unsigned int D_PPCM_TIMEDOM_LEN = (sizeof (d_PPCM_timeDom) / sizeof (double));


extern unsigned int D_PPCM_FILT_LEN;



TEST(Ppcm_FloatS)
{
	if (isDumpDebug())
		std::cout << std::endl<<"Ppcm_FloatS"<<std::endl; 

	///////////////////////
	//Inilialize arrays
 
	FloatS1D TimeDom(D_PPCM_TIMEDOM_LEN);
	FloatS1D TimeDom1(FIR_Sig_size);
	FloatS1D Filter(D_PPCM_FILT_LEN);

	int i, j;
	for (i = 0; i < D_PPCM_TIMEDOM_LEN; ++i )
	{
		TimeDom[i] = d_PPCM_timeDom[i];	
	}	

	for (i = 0; i < FIR_Sig_size; ++i )
	{
		TimeDom1[i] = timeDomain[i];	
	}
	

	//////////////////////
	// Errors 


	//////////////////////
	// Filtering 	 
	 
	FloatS1D Result = MATH.Ppcm(TimeDom);
	FloatS1D fft_Res = SameSize_FFTConvolution(d_PPCM_timeDom, d_PPCM_filt, D_PPCM_FILT_LEN);

	for(i = 0, j=0; i < D_PPCM_FILT_LEN; ++i, j+=2)
	{
	   CHECK_CLOSE(fft_Res[j], Result[i], epsilon);	   
	}

	FloatS1D Result1 = MATH.Ppcm(TimeDom1);
}

//------------------------------------------------------------------------------
// 
// Tests the multi-site version of the Ppcm BIF.
// 
//------------------------------------------------------------------------------

TEST(Ppcm_FloatM)
{
	if (isDumpDebug())
		std::cout << std::endl<<"Ppcm_FloatM"<<std::endl; 

	///////////////////////
	//Inilialize arrays
 
	FloatM1D TimeDom(D_PPCM_TIMEDOM_LEN);
	FloatM1D TimeDom1(FIR_Sig_size);
	FloatM1D Filter(D_PPCM_FILT_LEN);

	int i, j;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for (i = 0; i < D_PPCM_TIMEDOM_LEN; ++i )
		{
			TimeDom[*si1][i] = d_PPCM_timeDom[i];	
		}
		for (i = 0; i < FIR_Sig_size; ++i )
		{
			TimeDom1[*si1][i] = timeDomain[i];	
		}

	}

	//////////////////////
	// Errors 


	//////////////////////
	// Filtering 	 
	 
	FloatM1D Result = MATH.Ppcm(TimeDom);
	FloatS1D fft_Res = SameSize_FFTConvolution(d_PPCM_timeDom, d_PPCM_filt, D_PPCM_FILT_LEN);

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for(i = 0, j = 0; i < D_PPCM_FILT_LEN; ++i, j+=2)
		{
		   CHECK_CLOSE(fft_Res[j], Result[*si1][i], epsilon);	   
		}
	}

	FloatM1D Result1 = MATH.Ppcm(TimeDom1);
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


 
