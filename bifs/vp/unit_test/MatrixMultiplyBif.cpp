#include "BaseObjSupport.h"
#include "Unison.h"
#include "unit_test/LtxSutMacros.h"
#include <math.h>



// Tests the MatrixMultiply function for single-site
TEST(VpMatrixMultiply_FloatS)
{
	FloatS2D arr1(3, 4);
	arr1[0][0] = 1.5;
	arr1[0][1] = 2;
	arr1[0][2] = 2.5;
	arr1[0][3] = 3;
	arr1[1][0] = 3.5;
	arr1[1][1] = 4;
	arr1[1][2] = 4.5;
	arr1[1][3] = 5;
	arr1[2][0] = 5.5;
	arr1[2][1] = 6;
	arr1[2][2] = 6.5;
	arr1[2][3] = 7;

	FloatS2D arr2(4, 3);
	arr2[0][0] = -1;
	arr2[0][1] = 2;
	arr2[0][2] = -3;
	arr2[1][0] = 4;
	arr2[1][1] = -5;
	arr2[1][2] = 6;
	arr2[2][0] = -7;
	arr2[2][1] = 8;
	arr2[2][2] = -9;
	arr2[3][0] = 10;
	arr2[3][1] = -11;
	arr2[3][2] = 12;

	FloatS2D arr3(3, 3);

	FloatS2D Result_calc(3, 3);
	Result_calc[0][0] = 19;
	Result_calc[0][1] = -20;
	Result_calc[0][2] = 21;
	Result_calc[1][0] = 31;
	Result_calc[1][1] = -32;
	Result_calc[1][2] = 33;
	Result_calc[2][0] = 43;
	Result_calc[2][1] = -44;
	Result_calc[2][2] = 45;

	VP.MatrixMultiply(arr1, 1, 1, arr2, 1, 1, arr3, 1, 1, 3, 3, 4);
	CHECK_ARRAY_EQUAL(Result_calc, arr3, 9);

	VP.MatrixMultiply(arr1, 1, 1, arr2, 1, 1, arr2, 1, 1, 3, 3, 4);
	VP.MatrixMultiply(arr1, 1, 1, arr2, 1, 1, arr1, 1, 1, 3, 3, 4);

	VP.MatrixMultiply(arr1, 1, 1, arr2, 1, 1, arr3, 1, 1, 3, 6, 4);
	VP.MatrixMultiply(arr1, 1, 1, arr2, 1, 1, arr3, 1, 1, 7, 3, 4);
	VP.MatrixMultiply(arr1, 1, 1, arr2, 1, 1, arr3, 1, 1, 3, 3, 8);
	VP.MatrixMultiply(arr1, 1, 1, arr2, 1, 1, arr3, 1, 5, 3, 3, 4);
	VP.MatrixMultiply(arr1, 1, 1, arr2, 1, 1, arr3, 5, 1, 3, 3, 4);
	VP.MatrixMultiply(arr1, 1, 1, arr2, 1, 5, arr3, 1, 1, 3, 3, 4);
	VP.MatrixMultiply(arr1, 1, 1, arr2, 5, 1, arr3, 1, 1, 3, 3, 4);
	VP.MatrixMultiply(arr1, 1, 5, arr2, 1, 1, arr3, 1, 1, 3, 3, 4);
	VP.MatrixMultiply(arr1, 5, 1, arr2, 1, 1, arr3, 1, 1, 3, 3, 4);

	arr3.Resize(6, 6);
	VP.MatrixMultiply(arr1, 1, 1, arr2, 1, 1, arr3, 1, 1, 3, 3, 4);

	arr2.Resize(8, 6);
	VP.MatrixMultiply(arr1, 1, 1, arr2, 1, 1, arr3, 1, 1, 3, 3, 4);

	arr1.Resize(6, 8);
	VP.MatrixMultiply(arr1, 1, 1, arr2, 1, 1, arr3, 1, 1, 3, 3, 4);

	FloatS2D arr4(6, 6);
	FloatS2D calc1(6, 6);


	arr1[0][0] = 1.1;
	arr1[0][1] = 1.2;
	arr1[0][2] = 1.3;
	arr1[0][3] = 1.4;
	arr1[0][4] = 1.5;
	arr1[0][5] = 1.6;
	arr1[0][6] = 1.7;
	arr1[0][7] = 1.8;

	arr1[1][0] = 2.1;
	arr1[1][1] = 2.2;
	arr1[1][2] = 2.3;
	arr1[1][3] = 2.4;
	arr1[1][4] = 2.5;
	arr1[1][5] = 2.6;
	arr1[1][6] = 2.7;
	arr1[1][7] = 2.8;

	arr1[2][0] = 3.1;
	arr1[2][1] = 3.2;
	arr1[2][2] = 3.3;
	arr1[2][3] = 3.4;
	arr1[2][4] = 3.5;
	arr1[2][5] = 3.6;
	arr1[2][6] = 3.7;
	arr1[2][7] = 3.8;

	arr1[3][0] = 4.1;
	arr1[3][1] = 4.2;
	arr1[3][2] = 4.3;
	arr1[3][3] = 4.4;
	arr1[3][4] = 4.5;
	arr1[3][5] = 4.6;
	arr1[3][6] = 4.7;
	arr1[3][7] = 4.8;

	arr1[4][0] = 5.1;
	arr1[4][1] = 5.2;
	arr1[4][2] = 5.3;
	arr1[4][3] = 5.4;
	arr1[4][4] = 5.5;
	arr1[4][5] = 5.6;
	arr1[4][6] = 5.7;
	arr1[4][7] = 5.8;

	arr1[5][0] = 6.1;
	arr1[5][1] = 6.2;
	arr1[5][2] = 6.3;
	arr1[5][3] = 6.4;
	arr1[5][4] = 6.5;
	arr1[5][5] = 6.6;
	arr1[5][6] = 6.7;
	arr1[5][7] = 6.8;

	arr2[0][0] = 10.1;
	arr2[0][1] = 10.2;
	arr2[0][2] = 10.3;
	arr2[0][3] = 10.4;
	arr2[0][4] = 10.5;
	arr2[0][5] = 10.6;

	arr2[1][0] = 11.1;
	arr2[1][1] = 11.2;
	arr2[1][2] = 11.3;
	arr2[1][3] = 11.4;
	arr2[1][4] = 11.5;
	arr2[1][5] = 11.6;

	arr2[2][0] = 12.1;
	arr2[2][1] = 12.2;
	arr2[2][2] = 12.3;
	arr2[2][3] = 12.4;
	arr2[2][4] = 12.5;
	arr2[2][5] = 12.6;

	arr2[3][0] = 13.1;
	arr2[3][1] = 13.2;
	arr2[3][2] = 13.3;
	arr2[3][3] = 13.4;
	arr2[3][4] = 13.5;
	arr2[3][5] = 13.6;

	arr2[4][0] = 14.1;
	arr2[4][1] = 14.2;
	arr2[4][2] = 14.3;
	arr2[4][3] = 14.4;
	arr2[4][4] = 14.5;
	arr2[4][5] = 14.6;

	arr2[5][0] = 15.1;
	arr2[5][1] = 15.2;
	arr2[5][2] = 15.3;
	arr2[5][3] = 15.4;
	arr2[5][4] = 15.5;
	arr2[5][5] = 15.6;

	arr2[6][0] = 16.1;
	arr2[6][1] = 16.2;
	arr2[6][2] = 16.3;
	arr2[6][3] = 16.4;
	arr2[6][4] = 16.5;
	arr2[6][5] = 16.6;

	arr2[7][0] = 17.1;
	arr2[7][1] = 17.2;
	arr2[7][2] = 17.3;
	arr2[7][3] = 17.4;
	arr2[7][4] = 17.5;
	arr2[7][5] = 17.6;
}

// Tests the MatrixMultiply function for multi-site
TEST(VpMatrixMultiply_FloatM)
{
	FloatM2D arr1(3, 4);
	FloatM2D arr2(4, 3);
	FloatM2D arr3(3, 3);
	FloatM2D Result_calc(3, 3);
	for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
	{
		arr1[*si][0][0] = 1.5;
		arr1[*si][0][1] = 2;
		arr1[*si][0][2] = 2.5;
		arr1[*si][0][3] = 3;
		arr1[*si][1][0] = 3.5;
		arr1[*si][1][1] = 4;
		arr1[*si][1][2] = 4.5;
		arr1[*si][1][3] = 5;
		arr1[*si][2][0] = 5.5;
		arr1[*si][2][1] = 6;
		arr1[*si][2][2] = 6.5;
		arr1[*si][2][3] = 7;
	
		arr2[*si][0][0] = -1;
		arr2[*si][0][1] = 2;
		arr2[*si][0][2] = -3;
		arr2[*si][1][0] = 4;
		arr2[*si][1][1] = -5;
		arr2[*si][1][2] = 6;
		arr2[*si][2][0] = -7;
		arr2[*si][2][1] = 8;
		arr2[*si][2][2] = -9;
		arr2[*si][3][0] = 10;
		arr2[*si][3][1] = -11;
		arr2[*si][3][2] = 12;
	
		Result_calc[*si][0][0] = 19;
		Result_calc[*si][0][1] = -20;
		Result_calc[*si][0][2] = 21;
		Result_calc[*si][1][0] = 31;
		Result_calc[*si][1][1] = -32;
		Result_calc[*si][1][2] = 33;
		Result_calc[*si][2][0] = 43;
		Result_calc[*si][2][1] = -44;
		Result_calc[*si][2][2] = 45;
	}
	VP.MatrixMultiply(arr1, 1, 1, arr2, 1, 1, arr3, 1, 1, 3, 3, 4);
	CHECK_ARRAY_EQUAL(Result_calc, arr3, 9);

	VP.MatrixMultiply(arr1, 1, 1, arr2, 1, 1, arr3, 1, 1, 3, 6, 4);
	VP.MatrixMultiply(arr1, 1, 1, arr2, 1, 1, arr3, 1, 1, 7, 3, 4);
	VP.MatrixMultiply(arr1, 1, 1, arr2, 1, 1, arr3, 1, 1, 3, 3, 8);
	VP.MatrixMultiply(arr1, 1, 1, arr2, 1, 1, arr3, 1, 5, 3, 3, 4);
	VP.MatrixMultiply(arr1, 1, 1, arr2, 1, 1, arr3, 5, 1, 3, 3, 4);
	VP.MatrixMultiply(arr1, 1, 1, arr2, 1, 5, arr3, 1, 1, 3, 3, 4);
	VP.MatrixMultiply(arr1, 1, 1, arr2, 5, 1, arr3, 1, 1, 3, 3, 4);
	VP.MatrixMultiply(arr1, 1, 5, arr2, 1, 1, arr3, 1, 1, 3, 3, 4);
	VP.MatrixMultiply(arr1, 5, 1, arr2, 1, 1, arr3, 1, 1, 3, 3, 4);

	arr3.Resize(4, 4);
	VP.MatrixMultiply(arr1, 1, 1, arr2, 1, 1, arr3, 1, 1, 3, 3, 4);

	arr2.Resize(5, 4);
	VP.MatrixMultiply(arr1, 1, 1, arr2, 1, 1, arr3, 1, 1, 3, 3, 4);

	arr1.Resize(4, 7);
	VP.MatrixMultiply(arr1, 1, 1, arr2, 1, 1, arr3, 1, 1, 3, 3, 4);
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

