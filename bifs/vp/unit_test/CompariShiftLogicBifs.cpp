#include "BaseObjSupport.h"
#include "Unison.h"
#include "unit_test/LtxSutMacros.h"
#include <math.h>

using namespace std;


// Tests the CompareEqual function for single-site
TEST(VpCompareEqual_UnsignedS)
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

	UnsignedS1D Array2(10);
	Array2[0] = 4;
	Array2[1] = 66;
	Array2[2] = 133;
	Array2[3] = 1;
	Array2[4] = 76;
	Array2[5] = 6677;
	Array2[6] = 77;
	Array2[7] = 88;
	Array2[8] = 888;
	Array2[9] = 7;

	UnsignedS1D Array3(10);
	UnsignedS1D Result_calc(10);
	Result_calc[0] = 1;
	Result_calc[1] = 1;
	Result_calc[2] = 1;
	Result_calc[3] = 1;
	Result_calc[4] = 1;
	Result_calc[5] = 1;
	Result_calc[6] = 1;
	Result_calc[7] = 1;
	Result_calc[8] = 1;
	Result_calc[9] = 1;

	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	CHECK_ARRAY_EQUAL(Result_calc, Array3, 10);
	Array2[0] += 1;
	Result_calc[0] = 0;
	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	CHECK_ARRAY_EQUAL(Result_calc, Array3, 10);

	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 0);
	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 20);
	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 0, 10);
	VP.CompareEqual(Array1, 1, Array2, 0, Array3, 1, 10);
	VP.CompareEqual(Array1, 0, Array2, 1, Array3, 1, 10);
	Array3.Resize(0);
	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	Array2.Resize(0);
	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	Array1.Resize(0);
	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 10);
}

// Tests the CompareEqual function for multi-site
TEST(VpCompareEqual_UnsignedM)
{
	UnsignedM1D Array1(10);
	UnsignedM1D Array2(10);
	UnsignedM1D Array3(10);
	UnsignedM1D Result_calc(10);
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

		Array2[*si][0] = 4;
		Array2[*si][1] = 66;
		Array2[*si][2] = 133;
		Array2[*si][3] = 1;
		Array2[*si][4] = 76;
		Array2[*si][5] = 6677;
		Array2[*si][6] = 77;
		Array2[*si][7] = 88;
		Array2[*si][8] = 888;
		Array2[*si][9] = 7;

		Result_calc[*si][0] = 1;
		Result_calc[*si][1] = 1;
		Result_calc[*si][2] = 1;
		Result_calc[*si][3] = 1;
		Result_calc[*si][4] = 1;
		Result_calc[*si][5] = 1;
		Result_calc[*si][6] = 1;
		Result_calc[*si][7] = 1;
		Result_calc[*si][8] = 1;
		Result_calc[*si][9] = 1;
	}
	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	CHECK_ARRAY_EQUAL(Result_calc, Array3, 10);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		Array2[*si][0] += 1;
		Result_calc[*si][0] = 0;
	}
	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	CHECK_ARRAY_EQUAL(Result_calc, Array3, 10);

	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 0);
	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 20);
	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 0, 10);
	VP.CompareEqual(Array1, 1, Array2, 0, Array3, 1, 10);
	VP.CompareEqual(Array1, 0, Array2, 1, Array3, 1, 10);
	Array3.Resize(0);
	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	Array2.Resize(0);
	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	Array1.Resize(0);
	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 10);
}

// Tests the CompareEqual function for single-site
TEST(VpCompareEqual_IntS)
{
	IntS1D Array1(10);
	Array1[0] = -4;
	Array1[1] = 66;
	Array1[2] = -133;
	Array1[3] = 1;
	Array1[4] = -76;
	Array1[5] = 6677;
	Array1[6] = -77;
	Array1[7] = 88;
	Array1[8] = -888;
	Array1[9] = 7;

	IntS1D Array2(10);
	Array2[0] = -4;
	Array2[1] = 66;
	Array2[2] = -133;
	Array2[3] = 1;
	Array2[4] = -76;
	Array2[5] = 6677;
	Array2[6] = -77;
	Array2[7] = 88;
	Array2[8] = -888;
	Array2[9] = 7;

	IntS1D Array3(10);
	IntS1D Result_calc(10);
	Result_calc[0] = 1;
	Result_calc[1] = 1;
	Result_calc[2] = 1;
	Result_calc[3] = 1;
	Result_calc[4] = 1;
	Result_calc[5] = 1;
	Result_calc[6] = 1;
	Result_calc[7] = 1;
	Result_calc[8] = 1;
	Result_calc[9] = 1;

	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	CHECK_ARRAY_EQUAL(Result_calc, Array3, 10);
	Array2[0] += 1;
	Result_calc[0] = 0;
	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	CHECK_ARRAY_EQUAL(Result_calc, Array3, 10);

	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 0);
	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 20);
	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 0, 10);
	VP.CompareEqual(Array1, 1, Array2, 0, Array3, 1, 10);
	VP.CompareEqual(Array1, 0, Array2, 1, Array3, 1, 10);
	Array3.Resize(0);
	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	Array2.Resize(0);
	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	Array1.Resize(0);
	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 10);
}

// Tests the CompareEqual function for multi-site
TEST(VpCompareEqual_IntM)
{
	IntM1D Array1(10);
	IntM1D Array2(10);
	IntM1D Array3(10);
	IntM1D Result_calc(10);
	for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
	{
		Array1[*si][0] = -4;
		Array1[*si][1] = 66;
		Array1[*si][2] = -133;
		Array1[*si][3] = 1;
		Array1[*si][4] = -76;
		Array1[*si][5] = 6677;
		Array1[*si][6] = -77;
		Array1[*si][7] = 88;
		Array1[*si][8] = -888;
		Array1[*si][9] = 7;
	
		Array2[*si][0] = -4;
		Array2[*si][1] = 66;
		Array2[*si][2] = -133;
		Array2[*si][3] = 1;
		Array2[*si][4] = -76;
		Array2[*si][5] = 6677;
		Array2[*si][6] = -77;
		Array2[*si][7] = 88;
		Array2[*si][8] = -888;
		Array2[*si][9] = 7;
	
		Result_calc[*si][0] = 1;
		Result_calc[*si][1] = 1;
		Result_calc[*si][2] = 1;
		Result_calc[*si][3] = 1;
		Result_calc[*si][4] = 1;
		Result_calc[*si][5] = 1;
		Result_calc[*si][6] = 1;
		Result_calc[*si][7] = 1;
		Result_calc[*si][8] = 1;
		Result_calc[*si][9] = 1;
	}
	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	CHECK_ARRAY_EQUAL(Result_calc, Array3, 10);
	for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
	{
		Array2[*si][0] += 1;
		Result_calc[*si][0] = 0;
	}
	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	CHECK_ARRAY_EQUAL(Result_calc, Array3, 10);

	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 0);
	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 20);
	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 0, 10);
	VP.CompareEqual(Array1, 1, Array2, 0, Array3, 1, 10);
	VP.CompareEqual(Array1, 0, Array2, 1, Array3, 1, 10);
	Array3.Resize(0);
	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	Array2.Resize(0);
	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	Array1.Resize(0);
	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 10);
}

// Tests the CompareEqual function for single-site
TEST(VpCompareEqual_FloatS)
{
	FloatS1D Array1(10);
	Array1[0] = -4.6;
	Array1[1] = 66.6;
	Array1[2] = -133.6;
	Array1[3] = 1.6;
	Array1[4] = -76.6;
	Array1[5] = 6677.6;
	Array1[6] = -77.6;
	Array1[7] = 88.6;
	Array1[8] = -888.6;
	Array1[9] = 7.6;

	FloatS1D Array2(10);
	Array2[0] = -4.6;
	Array2[1] = 66.6;
	Array2[2] = -133.6;
	Array2[3] = 1.6;
	Array2[4] = -76.6;
	Array2[5] = 6677.6;
	Array2[6] = -77.6;
	Array2[7] = 88.6;
	Array2[8] = -888.6;
	Array2[9] = 7.6;

	FloatS1D Array3(10);
	FloatS1D Result_calc(10);
	Result_calc[0] = 1;
	Result_calc[1] = 1;
	Result_calc[2] = 1;
	Result_calc[3] = 1;
	Result_calc[4] = 1;
	Result_calc[5] = 1;
	Result_calc[6] = 1;
	Result_calc[7] = 1;
	Result_calc[8] = 1;
	Result_calc[9] = 1;

	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	CHECK_ARRAY_EQUAL(Result_calc, Array3, 10);
	Array2[0] += 1;
	Result_calc[0] = 0;
	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	CHECK_ARRAY_EQUAL(Result_calc, Array3, 10);

	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 0);
	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 20);
	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 0, 10);
	VP.CompareEqual(Array1, 1, Array2, 0, Array3, 1, 10);
	VP.CompareEqual(Array1, 0, Array2, 1, Array3, 1, 10);
	Array3.Resize(0);
	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	Array2.Resize(0);
	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	Array1.Resize(0);
	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 10);
}

// Tests the CompareEqual function for multi-site
TEST(VpCompareEqual_FloatM)
{
	FloatM1D Array1(10);
	FloatM1D Array2(10);
	FloatM1D Array3(10);
	FloatM1D Result_calc(10);
	for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
	{
		Array1[*si][0] = -4.6;
		Array1[*si][1] = 66.6;
		Array1[*si][2] = -133.6;
		Array1[*si][3] = 1.6;
		Array1[*si][4] = -76.6;
		Array1[*si][5] = 6677.6;
		Array1[*si][6] = -77.6;
		Array1[*si][7] = 88.6;
		Array1[*si][8] = -888.6;
		Array1[*si][9] = 7.6;
	
		Array2[*si][0] = -4.6;
		Array2[*si][1] = 66.6;
		Array2[*si][2] = -133.6;
		Array2[*si][3] = 1.6;
		Array2[*si][4] = -76.6;
		Array2[*si][5] = 6677.6;
		Array2[*si][6] = -77.6;
		Array2[*si][7] = 88.6;
		Array2[*si][8] = -888.6;
		Array2[*si][9] = 7.6;
	
		Result_calc[*si][0] = 1;
		Result_calc[*si][1] = 1;
		Result_calc[*si][2] = 1;
		Result_calc[*si][3] = 1;
		Result_calc[*si][4] = 1;
		Result_calc[*si][5] = 1;
		Result_calc[*si][6] = 1;
		Result_calc[*si][7] = 1;
		Result_calc[*si][8] = 1;
		Result_calc[*si][9] = 1;
	}
	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	CHECK_ARRAY_EQUAL(Result_calc, Array3, 10);
	for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
	{
		Array2[*si][0] += 1;
		Result_calc[*si][0] = 0;
	}
	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	CHECK_ARRAY_EQUAL(Result_calc, Array3, 10);

	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 0);
	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 20);
	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 0, 10);
	VP.CompareEqual(Array1, 1, Array2, 0, Array3, 1, 10);
	VP.CompareEqual(Array1, 0, Array2, 1, Array3, 1, 10);
	Array3.Resize(0);
	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	Array2.Resize(0);
	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	Array1.Resize(0);
	VP.CompareEqual(Array1, 1, Array2, 1, Array3, 1, 10);
}

// Tests the CompareEqual function for single-site
TEST(VpCompareGreaterOrEqual_UnsignedS)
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

	UnsignedS1D Array2(10);
	Array2[0] = 4;
	Array2[1] = 666;
	Array2[2] = 133;
	Array2[3] = 11;
	Array2[4] = 76;
	Array2[5] = 6677;
	Array2[6] = 777;
	Array2[7] = 88;
	Array2[8] = 888;
	Array2[9] = 7;

	UnsignedS1D Array3(10);
	UnsignedS1D Result_calc(10);
	Result_calc[0] = 1;
	Result_calc[1] = 0;
	Result_calc[2] = 1;
	Result_calc[3] = 0;
	Result_calc[4] = 1;
	Result_calc[5] = 1;
	Result_calc[6] = 0;
	Result_calc[7] = 1;
	Result_calc[8] = 1;
	Result_calc[9] = 1;

	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	CHECK_ARRAY_EQUAL(Result_calc, Array3, 10);
	Array1[0] -= 1;
	Result_calc[0] = 0;
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	CHECK_ARRAY_EQUAL(Result_calc, Array3, 10);

	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 0);
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 20);
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 0, 10);
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 0, Array3, 1, 10);
	VP.CompareGreaterOrEqual(Array1, 0, Array2, 1, Array3, 1, 10);
	Array3.Resize(0);
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	Array2.Resize(0);
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	Array1.Resize(0);
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 10);
}

// Tests the CompareEqual function for multi-site
TEST(VpCompareGreaterOrEqual_UnsignedM)
{
	UnsignedM1D Array1(10);
	UnsignedM1D Array2(10);
	UnsignedM1D Array3(10);
	UnsignedM1D Result_calc(10);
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
	
		Array2[*si][0] = 4;
		Array2[*si][1] = 666;
		Array2[*si][2] = 133;
		Array2[*si][3] = 11;
		Array2[*si][4] = 76;
		Array2[*si][5] = 6677;
		Array2[*si][6] = 777;
		Array2[*si][7] = 88;
		Array2[*si][8] = 888;
		Array2[*si][9] = 7;
	
		Result_calc[*si][0] = 1;
		Result_calc[*si][1] = 0;
		Result_calc[*si][2] = 1;
		Result_calc[*si][3] = 0;
		Result_calc[*si][4] = 1;
		Result_calc[*si][5] = 1;
		Result_calc[*si][6] = 0;
		Result_calc[*si][7] = 1;
		Result_calc[*si][8] = 1;
		Result_calc[*si][9] = 1;
	}
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	CHECK_ARRAY_EQUAL(Result_calc, Array3, 10);
	for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
	{
		Array1[*si][0] -= 1;
		Result_calc[*si][0] = 0;
	}
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	CHECK_ARRAY_EQUAL(Result_calc, Array3, 10);

	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 0);
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 20);
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 0, 10);
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 0, Array3, 1, 10);
	VP.CompareGreaterOrEqual(Array1, 0, Array2, 1, Array3, 1, 10);
	Array3.Resize(0);
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	Array2.Resize(0);
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	Array1.Resize(0);
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 10);
}

// Tests the CompareGreaterOrEqual function for single-site
TEST(VpCompareGreaterOrEqual_IntS)
{
	IntS1D Array1(10);
	Array1[0] = -4;
	Array1[1] = 66;
	Array1[2] = -133;
	Array1[3] = 1;
	Array1[4] = -76;
	Array1[5] = 6677;
	Array1[6] = -77;
	Array1[7] = 88;
	Array1[8] = -888;
	Array1[9] = 7;

	IntS1D Array2(10);
	Array2[0] = -4;
	Array2[1] = 667;
	Array2[2] = -133;
	Array2[3] = 19;
	Array2[4] = -76;
	Array2[5] = 6677;
	Array2[6] = -7;
	Array2[7] = 88;
	Array2[8] = -888;
	Array2[9] = 70;

	IntS1D Array3(10);
	IntS1D Result_calc(10);
	Result_calc[0] = 1;
	Result_calc[1] = 0;
	Result_calc[2] = 1;
	Result_calc[3] = 0;
	Result_calc[4] = 1;
	Result_calc[5] = 1;
	Result_calc[6] = 0;
	Result_calc[7] = 1;
	Result_calc[8] = 1;
	Result_calc[9] = 0;

	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	CHECK_ARRAY_EQUAL(Result_calc, Array3, 10);
	Array1[0] -= 1;
	Result_calc[0] = 0;
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	CHECK_ARRAY_EQUAL(Result_calc, Array3, 10);

	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 0);
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 20);
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 0, 10);
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 0, Array3, 1, 10);
	VP.CompareGreaterOrEqual(Array1, 0, Array2, 1, Array3, 1, 10);
	Array3.Resize(0);
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	Array2.Resize(0);
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	Array1.Resize(0);
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 10);
}

// Tests the CompareGreaterOrEqual function for multi-site
TEST(VpCompareGreaterOrEqual_IntM)
{
	IntM1D Array1(10);
	IntM1D Array2(10);
	IntM1D Array3(10);
	IntM1D Result_calc(10);
	for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
	{
		Array1[*si][0] = -4;
		Array1[*si][1] = 66;
		Array1[*si][2] = -133;
		Array1[*si][3] = 1;
		Array1[*si][4] = -76;
		Array1[*si][5] = 6677;
		Array1[*si][6] = -77;
		Array1[*si][7] = 88;
		Array1[*si][8] = -888;
		Array1[*si][9] = 7;
	
		Array2[*si][0] = -4;
		Array2[*si][1] = 667;
		Array2[*si][2] = -133;
		Array2[*si][3] = 19;
		Array2[*si][4] = -76;
		Array2[*si][5] = 6677;
		Array2[*si][6] = -7;
		Array2[*si][7] = 88;
		Array2[*si][8] = -888;
		Array2[*si][9] = 70;
	
		Result_calc[*si][0] = 1;
		Result_calc[*si][1] = 0;
		Result_calc[*si][2] = 1;
		Result_calc[*si][3] = 0;
		Result_calc[*si][4] = 1;
		Result_calc[*si][5] = 1;
		Result_calc[*si][6] = 0;
		Result_calc[*si][7] = 1;
		Result_calc[*si][8] = 1;
		Result_calc[*si][9] = 0;
	}
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	CHECK_ARRAY_EQUAL(Result_calc, Array3, 10);
	for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
	{
		Array1[*si][0] -= 1;
		Result_calc[*si][0] = 0;
	}
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	CHECK_ARRAY_EQUAL(Result_calc, Array3, 10);

	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 0);
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 20);
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 0, 10);
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 0, Array3, 1, 10);
	VP.CompareGreaterOrEqual(Array1, 0, Array2, 1, Array3, 1, 10);
	Array3.Resize(0);
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	Array2.Resize(0);
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	Array1.Resize(0);
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 10);
}

// Tests the CompareGreaterOrEqual function for single-site
TEST(VpCompareGreaterOrEqual_FloatS)
{
	FloatS1D Array1(10);
	Array1[0] = -4.6;
	Array1[1] = 66.6;
	Array1[2] = -133.6;
	Array1[3] = 1.6;
	Array1[4] = -76.6;
	Array1[5] = 6677.6;
	Array1[6] = -77.6;
	Array1[7] = 88.6;
	Array1[8] = -888.6;
	Array1[9] = 7.6;

	FloatS1D Array2(10);
	Array2[0] = -4.6;
	Array2[1] = 676.6;
	Array2[2] = -133.6;
	Array2[3] = 15.6;
	Array2[4] = -76.6;
	Array2[5] = 6677.6;
	Array2[6] = -77.6;
	Array2[7] = 885.6;
	Array2[8] = -8848.6;
	Array2[9] = 7.6;

	FloatS1D Array3(10);
	FloatS1D Result_calc(10);
	Result_calc[0] = 1;
	Result_calc[1] = 0;
	Result_calc[2] = 1;
	Result_calc[3] = 0;
	Result_calc[4] = 1;
	Result_calc[5] = 1;
	Result_calc[6] = 1;
	Result_calc[7] = 0;
	Result_calc[8] = 1;
	Result_calc[9] = 1;

	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	CHECK_ARRAY_EQUAL(Result_calc, Array3, 10);
	Array1[0] -= 1;
	Result_calc[0] = 0;
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	CHECK_ARRAY_EQUAL(Result_calc, Array3, 10);

	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 0);
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 20);
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 0, 10);
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 0, Array3, 1, 10);
	VP.CompareGreaterOrEqual(Array1, 0, Array2, 1, Array3, 1, 10);
	Array3.Resize(0);
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	Array2.Resize(0);
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	Array1.Resize(0);
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 10);
}

// Tests the CompareGreaterOrEqual function for multi-site
TEST(VpCompareGreaterOrEqual_FloatM)
{
	FloatM1D Array1(10);
	FloatM1D Array2(10);
	FloatM1D Array3(10);
	FloatM1D Result_calc(10);
	for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
	{
		Array1[*si][0] = -4.6;
		Array1[*si][1] = 66.6;
		Array1[*si][2] = -133.6;
		Array1[*si][3] = 1.6;
		Array1[*si][4] = -76.6;
		Array1[*si][5] = 6677.6;
		Array1[*si][6] = -77.6;
		Array1[*si][7] = 88.6;
		Array1[*si][8] = -888.6;
		Array1[*si][9] = 7.6;
	
		Array2[*si][0] = -4.6;
		Array2[*si][1] = 676.6;
		Array2[*si][2] = -133.6;
		Array2[*si][3] = 15.6;
		Array2[*si][4] = -76.6;
		Array2[*si][5] = 6677.6;
		Array2[*si][6] = -77.6;
		Array2[*si][7] = 885.6;
		Array2[*si][8] = -8848.6;
		Array2[*si][9] = 7.6;
	
		Result_calc[*si][0] = 1;
		Result_calc[*si][1] = 0;
		Result_calc[*si][2] = 1;
		Result_calc[*si][3] = 0;
		Result_calc[*si][4] = 1;
		Result_calc[*si][5] = 1;
		Result_calc[*si][6] = 1;
		Result_calc[*si][7] = 0;
		Result_calc[*si][8] = 1;
		Result_calc[*si][9] = 1;
	}
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	CHECK_ARRAY_EQUAL(Result_calc, Array3, 10);
	for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
	{
		Array1[*si][0] -= 1;
		Result_calc[*si][0] = 0;
	}
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	CHECK_ARRAY_EQUAL(Result_calc, Array3, 10);

	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 0);
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 20);
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 0, 10);
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 0, Array3, 1, 10);
	VP.CompareGreaterOrEqual(Array1, 0, Array2, 1, Array3, 1, 10);
	Array3.Resize(0);
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	Array2.Resize(0);
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 10);
	Array1.Resize(0);
	VP.CompareGreaterOrEqual(Array1, 1, Array2, 1, Array3, 1, 10);
}

// Tests the CompareGreater function for single-site
TEST(VpCompareGreater_UnsignedS)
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

	UnsignedS1D Array2(10);
	Array2[0] = 4;
	Array2[1] = 66;
	Array2[2] = 133;
	Array2[3] = 1;
	Array2[4] = 76;
	Array2[5] = 6677;
	Array2[6] = 77;
	Array2[7] = 88;
	Array2[8] = 888;
	Array2[9] = 7;

	UnsignedS1D Array3(10);
	UnsignedS1D Result_calc(10);
	Result_calc[0] = 0;
	Result_calc[1] = 0;
	Result_calc[2] = 0;
	Result_calc[3] = 0;
	Result_calc[4] = 0;
	Result_calc[5] = 0;
	Result_calc[6] = 0;
	Result_calc[7] = 0;
	Result_calc[8] = 0;
	Result_calc[9] = 0;

	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 10);
	CHECK_ARRAY_EQUAL(Result_calc, Array3, 10);
	Array1[0] += 1;
	Result_calc[0] = 1;
	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 10);
	CHECK_ARRAY_EQUAL(Result_calc, Array3, 10);

	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 0);
	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 20);
	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 0, 10);
	VP.CompareGreater(Array1, 1, Array2, 0, Array3, 1, 10);
	VP.CompareGreater(Array1, 0, Array2, 1, Array3, 1, 10);
	Array3.Resize(0);
	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 10);
	Array2.Resize(0);
	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 10);
	Array1.Resize(0);
	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 10);
}

// Tests the CompareGreater function for multi-site
TEST(VpCompareGreater_UnsignedM)
{
	UnsignedM1D Array1(10);
	UnsignedM1D Array2(10);
	UnsignedM1D Array3(10);
	UnsignedM1D Result_calc(10);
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

		Array2[*si][0] = 4;
		Array2[*si][1] = 66;
		Array2[*si][2] = 133;
		Array2[*si][3] = 1;
		Array2[*si][4] = 76;
		Array2[*si][5] = 6677;
		Array2[*si][6] = 77;
		Array2[*si][7] = 88;
		Array2[*si][8] = 888;
		Array2[*si][9] = 7;

		Result_calc[*si][0] = 0;
		Result_calc[*si][1] = 0;
		Result_calc[*si][2] = 0;
		Result_calc[*si][3] = 0;
		Result_calc[*si][4] = 0;
		Result_calc[*si][5] = 0;
		Result_calc[*si][6] = 0;
		Result_calc[*si][7] = 0;
		Result_calc[*si][8] = 0;
		Result_calc[*si][9] = 0;
	}
	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 10);
	CHECK_ARRAY_EQUAL(Result_calc, Array3, 10);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		Array1[*si][0] += 1;
		Result_calc[*si][0] = 1;
	}
	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 10);
	CHECK_ARRAY_EQUAL(Result_calc, Array3, 10);

	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 0);
	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 20);
	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 0, 10);
	VP.CompareGreater(Array1, 1, Array2, 0, Array3, 1, 10);
	VP.CompareGreater(Array1, 0, Array2, 1, Array3, 1, 10);
	Array3.Resize(0);
	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 10);
	Array2.Resize(0);
	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 10);
	Array1.Resize(0);
	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 10);
}

// Tests the CompareGreater function for single-site
TEST(VpCompareGreater_IntS)
{
	IntS1D Array1(10);
	Array1[0] = -4;
	Array1[1] = 66;
	Array1[2] = -133;
	Array1[3] = 1;
	Array1[4] = -76;
	Array1[5] = 6677;
	Array1[6] = -77;
	Array1[7] = 88;
	Array1[8] = -888;
	Array1[9] = 7;

	IntS1D Array2(10);
	Array2[0] = -4;
	Array2[1] = 66;
	Array2[2] = -133;
	Array2[3] = 1;
	Array2[4] = -76;
	Array2[5] = 6677;
	Array2[6] = -77;
	Array2[7] = 88;
	Array2[8] = -888;
	Array2[9] = 7;

	IntS1D Array3(10);
	IntS1D Result_calc(10);
	Result_calc[0] = 0;
	Result_calc[1] = 0;
	Result_calc[2] = 0;
	Result_calc[3] = 0;
	Result_calc[4] = 0;
	Result_calc[5] = 0;
	Result_calc[6] = 0;
	Result_calc[7] = 0;
	Result_calc[8] = 0;
	Result_calc[9] = 0;

	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 10);
	CHECK_ARRAY_EQUAL(Result_calc, Array3, 10);
	Array1[0] += 1;
	Result_calc[0] = 1;
	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 10);
	CHECK_ARRAY_EQUAL(Result_calc, Array3, 10);

	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 0);
	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 20);
	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 0, 10);
	VP.CompareGreater(Array1, 1, Array2, 0, Array3, 1, 10);
	VP.CompareGreater(Array1, 0, Array2, 1, Array3, 1, 10);
	Array3.Resize(0);
	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 10);
	Array2.Resize(0);
	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 10);
	Array1.Resize(0);
	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 10);
}

// Tests the CompareGreater function for multi-site
TEST(VpCompareGreater_IntM)
{
	IntM1D Array1(10);
	IntM1D Array2(10);
	IntM1D Array3(10);
	IntM1D Result_calc(10);
	for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
	{
		Array1[*si][0] = -4;
		Array1[*si][1] = 66;
		Array1[*si][2] = -133;
		Array1[*si][3] = 1;
		Array1[*si][4] = -76;
		Array1[*si][5] = 6677;
		Array1[*si][6] = -77;
		Array1[*si][7] = 88;
		Array1[*si][8] = -888;
		Array1[*si][9] = 7;
	
		Array2[*si][0] = -4;
		Array2[*si][1] = 66;
		Array2[*si][2] = -133;
		Array2[*si][3] = 1;
		Array2[*si][4] = -76;
		Array2[*si][5] = 6677;
		Array2[*si][6] = -77;
		Array2[*si][7] = 88;
		Array2[*si][8] = -888;
		Array2[*si][9] = 7;
	
		Result_calc[*si][0] = 0;
		Result_calc[*si][1] = 0;
		Result_calc[*si][2] = 0;
		Result_calc[*si][3] = 0;
		Result_calc[*si][4] = 0;
		Result_calc[*si][5] = 0;
		Result_calc[*si][6] = 0;
		Result_calc[*si][7] = 0;
		Result_calc[*si][8] = 0;
		Result_calc[*si][9] = 0;
	}
	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 10);
	CHECK_ARRAY_EQUAL(Result_calc, Array3, 10);
	for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
	{
		Array1[*si][0] += 1;
		Result_calc[*si][0] = 1;
	}
	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 10);
	CHECK_ARRAY_EQUAL(Result_calc, Array3, 10);

	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 0);
	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 20);
	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 0, 10);
	VP.CompareGreater(Array1, 1, Array2, 0, Array3, 1, 10);
	VP.CompareGreater(Array1, 0, Array2, 1, Array3, 1, 10);
	Array3.Resize(0);
	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 10);
	Array2.Resize(0);
	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 10);
	Array1.Resize(0);
	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 10);
}

// Tests the CompareGreater function for single-site
TEST(VpCompareGreater_FloatS)
{
	FloatS1D Array1(10);
	Array1[0] = -4.6;
	Array1[1] = 66.6;
	Array1[2] = -133.6;
	Array1[3] = 1.6;
	Array1[4] = -76.6;
	Array1[5] = 6677.6;
	Array1[6] = -77.6;
	Array1[7] = 88.6;
	Array1[8] = -888.6;
	Array1[9] = 7.6;

	FloatS1D Array2(10);
	Array2[0] = -4.6;
	Array2[1] = 66.6;
	Array2[2] = -133.6;
	Array2[3] = 1.6;
	Array2[4] = -76.6;
	Array2[5] = 6677.6;
	Array2[6] = -77.6;
	Array2[7] = 88.6;
	Array2[8] = -888.6;
	Array2[9] = 7.6;

	FloatS1D Array3(10);
	FloatS1D Result_calc(10);
	Result_calc[0] = 0;
	Result_calc[1] = 0;
	Result_calc[2] = 0;
	Result_calc[3] = 0;
	Result_calc[4] = 0;
	Result_calc[5] = 0;
	Result_calc[6] = 0;
	Result_calc[7] = 0;
	Result_calc[8] = 0;
	Result_calc[9] = 0;

	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 10);
	CHECK_ARRAY_EQUAL(Result_calc, Array3, 10);
	Array1[0] += 1;
	Result_calc[0] = 1;
	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 10);
	CHECK_ARRAY_EQUAL(Result_calc, Array3, 10);

	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 0);
	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 20);
	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 0, 10);
	VP.CompareGreater(Array1, 1, Array2, 0, Array3, 1, 10);
	VP.CompareGreater(Array1, 0, Array2, 1, Array3, 1, 10);
	Array3.Resize(0);
	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 10);
	Array2.Resize(0);
	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 10);
	Array1.Resize(0);
	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 10);
}

// Tests the CompareGreater function for multi-site
TEST(VpCompareGreater_FloatM)
{
	FloatM1D Array1(10);
	FloatM1D Array2(10);
	FloatM1D Array3(10);
	FloatM1D Result_calc(10);
	for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
	{
		Array1[*si][0] = -4.6;
		Array1[*si][1] = 66.6;
		Array1[*si][2] = -133.6;
		Array1[*si][3] = 1.6;
		Array1[*si][4] = -76.6;
		Array1[*si][5] = 6677.6;
		Array1[*si][6] = -77.6;
		Array1[*si][7] = 88.6;
		Array1[*si][8] = -888.6;
		Array1[*si][9] = 7.6;
	
		Array2[*si][0] = -4.6;
		Array2[*si][1] = 66.6;
		Array2[*si][2] = -133.6;
		Array2[*si][3] = 1.6;
		Array2[*si][4] = -76.6;
		Array2[*si][5] = 6677.6;
		Array2[*si][6] = -77.6;
		Array2[*si][7] = 88.6;
		Array2[*si][8] = -888.6;
		Array2[*si][9] = 7.6;
	
		Result_calc[*si][0] = 0;
		Result_calc[*si][1] = 0;
		Result_calc[*si][2] = 0;
		Result_calc[*si][3] = 0;
		Result_calc[*si][4] = 0;
		Result_calc[*si][5] = 0;
		Result_calc[*si][6] = 0;
		Result_calc[*si][7] = 0;
		Result_calc[*si][8] = 0;
		Result_calc[*si][9] = 0;
	}
	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 10);
	CHECK_ARRAY_EQUAL(Result_calc, Array3, 10);
	for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
	{
		Array1[*si][0] += 1;
		Result_calc[*si][0] = 1;
	}
	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 10);
	CHECK_ARRAY_EQUAL(Result_calc, Array3, 10);

	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 0);
	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 20);
	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 0, 10);
	VP.CompareGreater(Array1, 1, Array2, 0, Array3, 1, 10);
	VP.CompareGreater(Array1, 0, Array2, 1, Array3, 1, 10);
	Array3.Resize(0);
	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 10);
	Array2.Resize(0);
	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 10);
	Array1.Resize(0);
	VP.CompareGreater(Array1, 1, Array2, 1, Array3, 1, 10);
}

//------------------------------------------------------------------------------
// 
// Tests the single-site int version of the UTL_VP::And BIF.
// 
//------------------------------------------------------------------------------
const int Ar1_size = 7;
const int Ar2_size = 12;

const int array1[Ar1_size] = { -1, 0, 2, 0, 4, 0, 8};
const int array2[Ar2_size] = { 2, 0, 0, -3, 0, 0, 4, 0, 0, -5, 0, 0};


TEST(And_IntS)
{
	cout << endl<<"And_S"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	IntS1D Array1(Ar1_size);
	IntS1D Array2(Ar2_size);	

	int i;
	for (i = 0; i < Ar1_size; ++i )
	{
		Array1[i] = array1[i];	
	}
	for (i = 0; i < Ar2_size; ++i )
	{
		Array2[i] = array2[i];
	}


	//UnsignedS Len = 4;
	const unsigned int Len = 4;
	UnsignedS Inc1 = 2, Inc2 = 3, Inc3 = 4; 
	IntS1D OutpurArray(16,0);  

	//////////////////////
	// Errors 


	IntS1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.And(EmptyArray, Inc1, Array2, Inc2, OutpurArray, Inc3, Len);		 
	VP.And(Array1, Inc1, EmptyArray, Inc2, OutpurArray, Inc3, Len);
	VP.And(Array1, Inc1, EmptyArray, Inc2, EmptyArray, Inc3, Len);

	// Error Check (invalid increments)
	VP.And(Array1, 0, Array2, Inc2, OutpurArray, Inc3, Len);
	VP.And(Array1, Inc1, Array2, 0, OutpurArray, 0, Len);
	VP.And(Array1, Inc1, Array2, Inc2, OutpurArray, 0, Len);

	// Error Check (invalid len)
	VP.And(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, 0);	

	// Error Check (invalid count of elements)
	VP.And(Array1, 5, Array2, Inc2, OutpurArray, Inc3, Len);
	VP.And(Array1, Inc1, Array2, 7, OutpurArray, Inc3, Len);
	VP.And(Array1, Inc1, Array2, Inc2, OutpurArray, 8, 10);



	//////////////////////
	// 	
	VP.And(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, Len);
	const int result[Len] = {2,0,4,8};
	
	for( int i = 0; i < Len; ++ i)
		CHECK_EQUAL(result[i], OutpurArray[i*Inc3]);
	
}

//------------------------------------------------------------------------------
// 
// Tests the multi-site int version of the UTL_VP::And BIF.
// 
//------------------------------------------------------------------------------

TEST(And_IntM)
{
	cout << endl<<"And_M"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	IntM1D Array1(Ar1_size);
	IntM1D Array2(Ar2_size);	

	int i;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for (i = 0; i < Ar1_size; ++i )
		{
			Array1[*si1][i] = array1[i];	
		}
		for (i = 0; i < Ar2_size; ++i )
		{
			Array2[*si1][i] = array2[i];
		}
	}

	
	const unsigned int Len = 4;
	UnsignedS Inc1 = 2, Inc2 = 3, Inc3 = 4; 
	IntM1D OutpurArray(16,0);  

	//////////////////////
	// Errors 


	IntM1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.And(EmptyArray, Inc1, Array2, Inc2, OutpurArray, Inc3, Len);		 
	VP.And(Array1, Inc1, EmptyArray, Inc2, OutpurArray, Inc3, Len);
	VP.And(Array1, Inc1, EmptyArray, Inc2, EmptyArray, Inc3, Len);

	// Error Check (invalid increments)
	VP.And(Array1, 0, Array2, Inc2, OutpurArray, Inc3, Len);
	VP.And(Array1, Inc1, Array2, 0, OutpurArray, 0, Len);
	VP.And(Array1, Inc1, Array2, Inc2, OutpurArray, 0, Len);

	// Error Check (invalid len)
	VP.And(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, 0);	

	// Error Check (invalid count of elements)
	VP.And(Array1, 5, Array2, Inc2, OutpurArray, Inc3, Len);
	VP.And(Array1, Inc1, Array2, 7, OutpurArray, Inc3, Len);
	VP.And(Array1, Inc1, Array2, Inc2, OutpurArray, 8, 10);



	//////////////////////
	// 

	
	VP.And(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, Len);
	const int result[Len] = {2,0,4,8};

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		for( int i = 0; i < Len; ++ i)
		CHECK_EQUAL(result[i], OutpurArray[*si1][i*Inc3] );
	}
	
}

//------------------------------------------------------------------------------
// 
// Tests the single-site unsigned version of the UTL_VP::And BIF.
// 
//------------------------------------------------------------------------------
// 
const unsigned int ui_array1[Ar1_size] = { 1, 0, 2, 0, 4, 0, 8};
const unsigned int ui_array2[Ar2_size] = { 2, 0, 0, 3, 0, 0, 4, 0, 0, 5, 0, 0};


TEST(And_UnsignedS)
{
	cout << endl<<"And_UnsignedS"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	UnsignedS1D Array1(Ar1_size);
	UnsignedS1D Array2(Ar2_size);	

	unsigned int i;
	for (i = 0; i < Ar1_size; ++i )
	{
		Array1[i] = ui_array1[i];	
	}
	for (i = 0; i < Ar2_size; ++i )
	{
		Array2[i] = ui_array2[i];
	}


	
	const unsigned int len = 4;
	UnsignedS Inc1 = 2, Inc2 = 3, Inc3 = 4; 
	UnsignedS1D OutpurArray(16,0);  

	//////////////////////
	// Errors 


	UnsignedS1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.And(EmptyArray, Inc1, Array2, Inc2, OutpurArray, Inc3, len);		 
	VP.And(Array1, Inc1, EmptyArray, Inc2, OutpurArray, Inc3, len);
	VP.And(Array1, Inc1, EmptyArray, Inc2, EmptyArray, Inc3, len);

	// Error Check (invalid increments)
	VP.And(Array1, 0, Array2, Inc2, OutpurArray, Inc3, len);
	VP.And(Array1, Inc1, Array2, 0, OutpurArray, 0, len);
	VP.And(Array1, Inc1, Array2, Inc2, OutpurArray, 0, len);

	// Error Check (invalid len)
	VP.And(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, 0);	

	// Error Check (invalid count of elements)
	VP.And(Array1, 5, Array2, Inc2, OutpurArray, Inc3, len);
	VP.And(Array1, Inc1, Array2, 7, OutpurArray, Inc3, len);
	VP.And(Array1, Inc1, Array2, Inc2, OutpurArray, 8, 10);



	//////////////////////
	// 

	
	VP.And(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, len);
	const int result[len] = {0,2,4,0};	

	for( i = 0; i < len; ++ i)
		CHECK_EQUAL(result[i], OutpurArray[i*Inc3]);
	
}

//------------------------------------------------------------------------------
// 
// Tests the multi-site unsigned version of the UTL_VP::And BIF.
// 
//------------------------------------------------------------------------------

TEST(And_UnsignedM)
{
	cout << endl<<"And_UnsignedM"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	UnsignedM1D Array1(Ar1_size);
	UnsignedM1D Array2(Ar2_size);	

	unsigned int i;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
	
		for (i = 0; i < Ar1_size; ++i )
		{
			Array1[*si1][i] = ui_array1[i];	
		}
		for (i = 0; i < Ar2_size; ++i )
		{
			Array2[*si1][i] = ui_array2[i];
		}
	}


	
	const unsigned int len = 4;
	UnsignedS Inc1 = 2, Inc2 = 3, Inc3 = 4; 
	UnsignedM1D OutpurArray(16,0);  

	//////////////////////
	// Errors 


	UnsignedM1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.And(EmptyArray, Inc1, Array2, Inc2, OutpurArray, Inc3, len);		 
	VP.And(Array1, Inc1, EmptyArray, Inc2, OutpurArray, Inc3, len);
	VP.And(Array1, Inc1, EmptyArray, Inc2, EmptyArray, Inc3, len);

	// Error Check (invalid increments)
	VP.And(Array1, 0, Array2, Inc2, OutpurArray, Inc3, len);
	VP.And(Array1, Inc1, Array2, 0, OutpurArray, 0, len);
	VP.And(Array1, Inc1, Array2, Inc2, OutpurArray, 0, len);

	// Error Check (invalid len)
	VP.And(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, 0);	

	// Error Check (invalid count of elements)
	VP.And(Array1, 5, Array2, Inc2, OutpurArray, Inc3, len);
	VP.And(Array1, Inc1, Array2, 7, OutpurArray, Inc3, len);
	VP.And(Array1, Inc1, Array2, Inc2, OutpurArray, 8, 10);



	//////////////////////
	// 

	
	VP.And(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, len);
	const int result[len] = {0,2,4,0};	

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for( i = 0; i < len; ++ i)
			CHECK_EQUAL(result[i], OutpurArray[*si1][i*Inc3]);
	}
	
}

//------------------------------------------------------------------------------
// 
// Tests the single-site int version of the UTL_VP::Or BIF.
// 
//------------------------------------------------------------------------------

const int or_Ar1_size = 12;
const int or_Ar2_size = 8;

const int or_i_array1[or_Ar1_size] = { -3, 1, 1, -5, 1, 1, 9, 1, 1 , -4, 1, 1};
const int or_i_array2[or_Ar2_size] = { 1, 0, 2, 0, 3, 0, 4};


TEST(Or_IntS)
{
	cout << endl<<"Or_IntS"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	IntS1D Array1(or_Ar1_size);
	IntS1D Array2(or_Ar2_size);	

	int i;
	for (i = 0; i < or_Ar1_size; ++i )
	{
		Array1[i] = or_i_array1[i];	
	}
	for (i = 0; i < or_Ar2_size; ++i )
	{
		Array2[i] = or_i_array2[i];
	}

	
	const unsigned int Len = 4;
	UnsignedS Inc1 = 3, Inc2 = 2, Inc3 = 4; 
	IntS1D OutpurArray(16,0);  

	//////////////////////
	// Errors 


	IntS1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.Or(EmptyArray, Inc1, Array2, Inc2, OutpurArray, Inc3, Len);		 
	VP.Or(Array1, Inc1, EmptyArray, Inc2, OutpurArray, Inc3, Len);
	VP.Or(Array1, Inc1, EmptyArray, Inc2, EmptyArray, Inc3, Len);

	// Error Check (invalid increments)
	VP.Or(Array1, 0, Array2, Inc2, OutpurArray, Inc3, Len);
	VP.Or(Array1, Inc1, Array2, 0, OutpurArray, 0, Len);
	VP.Or(Array1, Inc1, Array2, Inc2, OutpurArray, 0, Len);

	// Error Check (invalid len)
	VP.Or(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, 0);	

	// Error Check (invalid count of elements)
	VP.Or(Array1, 5, Array2, Inc2, OutpurArray, Inc3, Len);
	VP.Or(Array1, Inc1, Array2, 7, OutpurArray, Inc3, Len);
	VP.Or(Array1, Inc1, Array2, Inc2, OutpurArray, 8, 10);



	//////////////////////
	// 

	
	VP.Or(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, Len);
	const int result[Len] = {-3,-5,11,-4};
	
	for( int i = 0; i < Len; ++ i)
		CHECK_EQUAL(result[i], OutpurArray[i*Inc3]) ;
	
}

//------------------------------------------------------------------------------
// 
// Tests the multi-site int version of the UTL_VP::Or BIF.
// 
//------------------------------------------------------------------------------
// 
TEST(Or_IntM)
{
	cout << endl<<"Or_IntM"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	IntM1D Array1(or_Ar1_size);
	IntM1D Array2(or_Ar2_size);	

	int i;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for (i = 0; i < or_Ar1_size; ++i )
		{
			Array1[*si1][i] = or_i_array1[i];	
		}
		for (i = 0; i < or_Ar2_size; ++i )
		{
			Array2[*si1][i] = or_i_array2[i];
		}
	}

	
	const unsigned int Len = 4;
	UnsignedS Inc1 = 3, Inc2 = 2, Inc3 = 4; 
	IntM1D OutpurArray(16,0);  

	//////////////////////
	// Errors 


	IntM1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.Or(EmptyArray, Inc1, Array2, Inc2, OutpurArray, Inc3, Len);		 
	VP.Or(Array1, Inc1, EmptyArray, Inc2, OutpurArray, Inc3, Len);
	VP.Or(Array1, Inc1, EmptyArray, Inc2, EmptyArray, Inc3, Len);

	// Error Check (invalid increments)
	VP.Or(Array1, 0, Array2, Inc2, OutpurArray, Inc3, Len);
	VP.Or(Array1, Inc1, Array2, 0, OutpurArray, 0, Len);
	VP.Or(Array1, Inc1, Array2, Inc2, OutpurArray, 0, Len);

	// Error Check (invalid len)
	VP.Or(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, 0);	

	// Error Check (invalid count of elements)
	VP.Or(Array1, 5, Array2, Inc2, OutpurArray, Inc3, Len);
	VP.Or(Array1, Inc1, Array2, 7, OutpurArray, Inc3, Len);
	VP.Or(Array1, Inc1, Array2, Inc2, OutpurArray, 8, 10);



	//////////////////////
	// 

	
	VP.Or(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, Len);
	const int result[Len] = {-3, -5, 11, -4};

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		for( int i = 0; i < Len; ++ i)
		CHECK_EQUAL(result[i], OutpurArray[*si1][i*Inc3]);
	}
	
}

//------------------------------------------------------------------------------
// 
// Tests the single-site unsigned version of the UTL_VP::Or BIF.
// 
//------------------------------------------------------------------------------

const unsigned int or_ui_array1[or_Ar1_size] = { 2, 1, 1, 3, 1, 1, 5, 1, 1 , 4, 1, 1};
const unsigned int or_ui_array2[or_Ar2_size] = { 1, 0, 2, 0, 3, 0, 4};


TEST(Or_UnsignedS)
{
	cout << endl<<"Or_UnsignedS"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	UnsignedS1D Array1(or_Ar1_size);
	UnsignedS1D Array2(or_Ar2_size);	

	unsigned int i;
	for (i = 0; i < or_Ar1_size; ++i )
	{
		Array1[i] = or_ui_array1[i];	
	}
	for (i = 0; i < or_Ar2_size; ++i )
	{
		Array2[i] = or_ui_array2[i];
	}


	
	const unsigned int len = 4;
	UnsignedS Inc1 = 3, Inc2 = 2, Inc3 = 4; 
	UnsignedS1D OutpurArray(16,0);  

	//////////////////////
	// Errors 


	UnsignedS1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.Or(EmptyArray, Inc1, Array2, Inc2, OutpurArray, Inc3, len);		 
	VP.Or(Array1, Inc1, EmptyArray, Inc2, OutpurArray, Inc3, len);
	VP.Or(Array1, Inc1, EmptyArray, Inc2, EmptyArray, Inc3, len);

	// Error Check (invalid increments)
	VP.Or(Array1, 0, Array2, Inc2, OutpurArray, Inc3, len);
	VP.Or(Array1, Inc1, Array2, 0, OutpurArray, 0, len);
	VP.Or(Array1, Inc1, Array2, Inc2, OutpurArray, 0, len);

	// Error Check (invalid len)
	VP.Or(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, 0);	

	// Error Check (invalid count of elements)
	VP.Or(Array1, 5, Array2, Inc2, OutpurArray, Inc3, len);
	VP.Or(Array1, Inc1, Array2, 7, OutpurArray, Inc3, len);
	VP.Or(Array1, Inc1, Array2, Inc2, OutpurArray, 8, 10);



	//////////////////////
	// 
	
	VP.Or(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, len);
	const unsigned int result[len] = {3,3,7,4};	

	for( i = 0; i < len; ++ i)
		CHECK_EQUAL(result[i], OutpurArray[i*Inc3]);
	
}

//------------------------------------------------------------------------------
// 
// Tests the multi-site unsigned version of the UTL_VP::Or BIF.
// 
//------------------------------------------------------------------------------

TEST(Or_UnsignedM)
{
	cout << endl<<"Or_UnsignedM"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	UnsignedM1D Array1(or_Ar1_size);
	UnsignedM1D Array2(or_Ar2_size);	

	unsigned int i;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for (i = 0; i < or_Ar1_size; ++i )
		{
			Array1[*si1][i] = or_ui_array1[i];	
		}
		for (i = 0; i < or_Ar2_size; ++i )
		{
			Array2[*si1][i] = or_ui_array2[i];
		}
	}


	
	const unsigned int len = 4;
	UnsignedS Inc1 = 3, Inc2 = 2, Inc3 = 4; 
	UnsignedM1D OutpurArray(16,0);  

	//////////////////////
	// Errors 


	UnsignedM1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.Or(EmptyArray, Inc1, Array2, Inc2, OutpurArray, Inc3, len);		 
	VP.Or(Array1, Inc1, EmptyArray, Inc2, OutpurArray, Inc3, len);
	VP.Or(Array1, Inc1, EmptyArray, Inc2, EmptyArray, Inc3, len);

	// Error Check (invalid increments)
	VP.Or(Array1, 0, Array2, Inc2, OutpurArray, Inc3, len);
	VP.Or(Array1, Inc1, Array2, 0, OutpurArray, 0, len);
	VP.Or(Array1, Inc1, Array2, Inc2, OutpurArray, 0, len);

	// Error Check (invalid len)
	VP.Or(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, 0);	

	// Error Check (invalid count of elements)
	VP.Or(Array1, 5, Array2, Inc2, OutpurArray, Inc3, len);
	VP.Or(Array1, Inc1, Array2, 7, OutpurArray, Inc3, len);
	VP.Or(Array1, Inc1, Array2, Inc2, OutpurArray, 8, 10);



	//////////////////////
	// 
	
	VP.Or(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, len);
	const unsigned int result[len] = {3,3,7,4};

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for( i = 0; i < len; ++ i)
			CHECK_EQUAL(result[i], OutpurArray[*si1][i*Inc3] );
	}
	
}

//------------------------------------------------------------------------------
// 
// Tests the single-site int version of the UTL_VP::XOr BIF.
// 
//------------------------------------------------------------------------------
 
const int xor_Ar1_size = 15;
const int xor_Ar2_size = 8;

const int xor_i_array1[xor_Ar1_size] = { -3, 1, 0, 1, -5, 1, 0, 1, 9, 1, 0, 1 , -4, 1, 1};
const int xor_i_array2[xor_Ar2_size] = { 1, 0, 2, 0, 3, 0, 4};


TEST(XOr_IntS)
{
	cout << endl<<"XOr_IntS"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	IntS1D Array1(xor_Ar1_size);
	IntS1D Array2(xor_Ar2_size);	

	int i;
	for (i = 0; i < xor_Ar1_size; ++i )
	{
		Array1[i] = xor_i_array1[i];	
	}
	for (i = 0; i < xor_Ar2_size; ++i )
	{
		Array2[i] = xor_i_array2[i];
	}

	
	const unsigned int Len = 4;
	UnsignedS Inc1 = 4, Inc2 = 2, Inc3 = 4; 
	IntS1D OutpurArray(16,0);  

	//////////////////////
	// Errors 


	IntS1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.XOr(EmptyArray, Inc1, Array2, Inc2, OutpurArray, Inc3, Len);		 
	VP.XOr(Array1, Inc1, EmptyArray, Inc2, OutpurArray, Inc3, Len);
	VP.XOr(Array1, Inc1, EmptyArray, Inc2, EmptyArray, Inc3, Len);

	// Error Check (invalid increments)
	VP.XOr(Array1, 0, Array2, Inc2, OutpurArray, Inc3, Len);
	VP.XOr(Array1, Inc1, Array2, 0, OutpurArray, 0, Len);
	VP.XOr(Array1, Inc1, Array2, Inc2, OutpurArray, 0, Len);

	// Error Check (invalid len)
	VP.XOr(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, 0);	

	// Error Check (invalid count of elements)
	VP.XOr(Array1, 5, Array2, Inc2, OutpurArray, Inc3, Len);
	VP.XOr(Array1, Inc1, Array2, 7, OutpurArray, Inc3, Len);
	VP.XOr(Array1, Inc1, Array2, Inc2, OutpurArray, 8, 10);



	//////////////////////
	// 

	
	VP.XOr(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, Len);
	const int result[Len] = {-4,-7,10,-8};
	
	for( int i = 0; i < Len; ++ i)
		CHECK_EQUAL(result[i], OutpurArray[i*Inc3] );
	
}

//------------------------------------------------------------------------------
// 
// Tests the multi-site int version of the UTL_VP::XOr BIF.
// 
//------------------------------------------------------------------------------

TEST(XOr_IntM)
{
	cout << endl<<"XOr_IntM"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	IntM1D Array1(xor_Ar1_size);
	IntM1D Array2(xor_Ar2_size);	

	int i;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for (i = 0; i < xor_Ar1_size; ++i )
		{
			Array1[*si1][i] = xor_i_array1[i];	
		}
		for (i = 0; i < xor_Ar2_size; ++i )
		{
			Array2[*si1][i] = xor_i_array2[i];
		}
	}

	
	const unsigned int Len = 4;
	UnsignedS Inc1 = 4, Inc2 = 2, Inc3 = 4; 
	IntM1D OutpurArray(16,0);  

	//////////////////////
	// Errors 


	IntM1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.XOr(EmptyArray, Inc1, Array2, Inc2, OutpurArray, Inc3, Len);		 
	VP.XOr(Array1, Inc1, EmptyArray, Inc2, OutpurArray, Inc3, Len);
	VP.XOr(Array1, Inc1, EmptyArray, Inc2, EmptyArray, Inc3, Len);

	// Error Check (invalid increments)
	VP.XOr(Array1, 0, Array2, Inc2, OutpurArray, Inc3, Len);
	VP.XOr(Array1, Inc1, Array2, 0, OutpurArray, 0, Len);
	VP.XOr(Array1, Inc1, Array2, Inc2, OutpurArray, 0, Len);

	// Error Check (invalid len)
	VP.XOr(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, 0);	

	// Error Check (invalid count of elements)
	VP.XOr(Array1, 5, Array2, Inc2, OutpurArray, Inc3, Len);
	VP.XOr(Array1, Inc1, Array2, 7, OutpurArray, Inc3, Len);
	VP.XOr(Array1, Inc1, Array2, Inc2, OutpurArray, 8, 10);



	//////////////////////
	// 

	
	VP.XOr(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, Len);
	const int result[Len] = {-4,-7,10,-8};

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		for( int i = 0; i < Len; ++ i)
		CHECK_EQUAL(result[i], OutpurArray[*si1][i*Inc3] );
	}
	
}

//------------------------------------------------------------------------------
// 
// Tests the single-site unsigned version of the UTL_VP::XOr BIF.
// 
//------------------------------------------------------------------------------
 
const unsigned int xor_ui_array1[xor_Ar1_size] = { 2, 1, 5, 1, 3, 7, 1, 1, 5, 1, 0, 1 , 4, 1, 1};
const unsigned int xor_ui_array2[xor_Ar2_size] = { 1, 0, 2, 0, 3, 0, 4};


TEST(XOr_UnsignedS)
{
	cout << endl<<"XOr_UnsignedS"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	UnsignedS1D Array1(xor_Ar1_size);
	UnsignedS1D Array2(xor_Ar2_size);	

	unsigned int i;
	for (i = 0; i < xor_Ar1_size; ++i )
	{
		Array1[i] = xor_ui_array1[i];	
	}
	for (i = 0; i < xor_Ar2_size; ++i )
	{
		Array2[i] = xor_ui_array2[i];
	}


	
	const unsigned int len = 4;
	UnsignedS Inc1 = 4, Inc2 = 2, Inc3 = 4; 
	UnsignedS1D OutpurArray(16,0);  

	//////////////////////
	// Errors 


	UnsignedS1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.XOr(EmptyArray, Inc1, Array2, Inc2, OutpurArray, Inc3, len);		 
	VP.XOr(Array1, Inc1, EmptyArray, Inc2, OutpurArray, Inc3, len);
	VP.XOr(Array1, Inc1, EmptyArray, Inc2, EmptyArray, Inc3, len);

	// Error Check (invalid increments)
	VP.XOr(Array1, 0, Array2, Inc2, OutpurArray, Inc3, len);
	VP.XOr(Array1, Inc1, Array2, 0, OutpurArray, 0, len);
	VP.XOr(Array1, Inc1, Array2, Inc2, OutpurArray, 0, len);

	// Error Check (invalid len)
	VP.XOr(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, 0);	

	// Error Check (invalid count of elements)
	VP.XOr(Array1, 5, Array2, Inc2, OutpurArray, Inc3, len);
	VP.XOr(Array1, Inc1, Array2, 7, OutpurArray, Inc3, len);
	VP.XOr(Array1, Inc1, Array2, Inc2, OutpurArray, 8, 10);



	//////////////////////
	// 
	
	VP.XOr(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, len);
	const unsigned int result[len] = {3,1,6,0};	

	for( i = 0; i < len; ++ i)
		CHECK_EQUAL(result[i], OutpurArray[i*Inc3] );
	
}

//------------------------------------------------------------------------------
// 
// Tests the multi-site unsigned version of the UTL_VP::XOr BIF.
// 
//------------------------------------------------------------------------------

TEST(XOr_UnsignedM)
{
	cout << endl<<"XOr_UnsignedM"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	UnsignedM1D Array1(xor_Ar1_size);
	UnsignedM1D Array2(xor_Ar2_size);	

	unsigned int i;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for (i = 0; i < xor_Ar1_size; ++i )
		{
			Array1[*si1][i] = xor_ui_array1[i];	
		}
		for (i = 0; i < xor_Ar2_size; ++i )
		{
			Array2[*si1][i] = xor_ui_array2[i];
		}
	}


	
	const unsigned int len = 4;
	UnsignedS Inc1 = 4, Inc2 = 2, Inc3 = 4; 
	UnsignedM1D OutpurArray(16,0);  

	//////////////////////
	// Errors 


	UnsignedM1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.XOr(EmptyArray, Inc1, Array2, Inc2, OutpurArray, Inc3, len);		 
	VP.XOr(Array1, Inc1, EmptyArray, Inc2, OutpurArray, Inc3, len);
	VP.XOr(Array1, Inc1, EmptyArray, Inc2, EmptyArray, Inc3, len);

	// Error Check (invalid increments)
	VP.XOr(Array1, 0, Array2, Inc2, OutpurArray, Inc3, len);
	VP.XOr(Array1, Inc1, Array2, 0, OutpurArray, 0, len);
	VP.XOr(Array1, Inc1, Array2, Inc2, OutpurArray, 0, len);

	// Error Check (invalid len)
	VP.XOr(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, 0);	

	// Error Check (invalid count of elements)
	VP.XOr(Array1, 5, Array2, Inc2, OutpurArray, Inc3, len);
	VP.XOr(Array1, Inc1, Array2, 7, OutpurArray, Inc3, len);
	VP.XOr(Array1, Inc1, Array2, Inc2, OutpurArray, 8, 10);



	//////////////////////
	// 
	
	VP.XOr(Array1, Inc1, Array2, Inc2, OutpurArray, Inc3, len);
	const unsigned int result[len] = {3,1,6,0};

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for( i = 0; i < len; ++ i)
			CHECK_EQUAL(result[i], OutpurArray[*si1][i*Inc3]);
	}
	
}

//------------------------------------------------------------------------------
// 
// Tests the single-site int version of the UTL_VP::LeftShift BIF.
// 
//------------------------------------------------------------------------------

const int lsh_Ar1_size = 15;

const int lsh_i_array1[lsh_Ar1_size] = { -3, 1, 0, 1, 5, 1, 0, 1, 9, 1, 0, 1 , -4, 1, 1};


TEST(LeftShift_IntS)
{
	cout << endl<<"LeftShift_IntS"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	IntS1D Array1(lsh_Ar1_size);	

	int i;
	for (i = 0; i < lsh_Ar1_size; ++i )
	{
		Array1[i] = lsh_i_array1[i];	
	}	

	
	const unsigned int Len = 4;
	UnsignedS Inc1 = 4, Inc2 = 4; 
	IntS Shift = 5;
	IntS1D OutpurArray(16,0);  

	//////////////////////
	// Errors 


	IntS1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.LeftShift(Shift, EmptyArray, Inc1, OutpurArray, Inc2, Len);		 	
	VP.LeftShift(Shift, Array1, Inc1, EmptyArray, Inc2, Len);

	// Error Check (invalid increments)
	VP.LeftShift(Shift, Array1, 0, OutpurArray, Inc2, Len);	
	VP.LeftShift(Shift, Array1, Inc1, OutpurArray, 0, Len);

	// Error Check (invalid len)
	VP.LeftShift(Shift, Array1, Inc1, OutpurArray, Inc2, 0);	

	// Error Check (invalid count of elements)
	VP.LeftShift(Shift, Array1, 5, OutpurArray, Inc2, Len);	
	VP.LeftShift(Shift, Array1, Inc1, OutpurArray, 8, 10);

	// Error Check (invalid count of elements)
	VP.LeftShift(33, Array1, 5, OutpurArray, Inc2, Len);	
	VP.LeftShift(-1, Array1, 5, OutpurArray, Inc2, Len);	


	//////////////////////
	// 

	VP.LeftShift(32, Array1, Inc1, OutpurArray, Inc2, Len);
	for( int i = 0; i < Len; ++ i)
		CHECK_EQUAL( 0, OutpurArray[i*Inc2]);

	VP.LeftShift(Shift, Array1, Inc1, OutpurArray, Inc2, Len);
	const int result[Len] = {-96,160,288,-128};
	
	for( int i = 0; i < Len; ++ i)
		CHECK_EQUAL(result[i], OutpurArray[i*Inc2]);
	
}

//------------------------------------------------------------------------------
// 
// Tests the multi-site int version of the UTL_VP::LeftShift BIF.
// 
//------------------------------------------------------------------------------

TEST(LeftShift_IntM)
{
	cout << endl<<"LeftShift_IntM"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	IntM1D Array1(lsh_Ar1_size);	

	int i;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for (i = 0; i < lsh_Ar1_size; ++i )
		{
			Array1[*si1][i] = lsh_i_array1[i];	
		}	
	}

	
	const unsigned int Len = 4;
	UnsignedS Inc1 = 4, Inc2 = 4; 
	IntS Shift = 5;
	IntM1D OutpurArray(16,0);  

	//////////////////////
	// Errors 


	IntM1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.LeftShift(Shift, EmptyArray, Inc1, OutpurArray, Inc2, Len);		 	
	VP.LeftShift(Shift, Array1, Inc1, EmptyArray, Inc2, Len);

	// Error Check (invalid increments)
	VP.LeftShift(Shift, Array1, 0, OutpurArray, Inc2, Len);	
	VP.LeftShift(Shift, Array1, Inc1, OutpurArray, 0, Len);

	// Error Check (invalid len)
	VP.LeftShift(Shift, Array1, Inc1, OutpurArray, Inc2, 0);	

	// Error Check (invalid count of elements)
	VP.LeftShift(Shift, Array1, 5, OutpurArray, Inc2, Len);	
	VP.LeftShift(Shift, Array1, Inc1, OutpurArray, 8, 10);

	// Error Check (invalid shift value)
	VP.LeftShift(33, Array1, 5, OutpurArray, Inc2, Len);	
	VP.LeftShift(-1, Array1, 5, OutpurArray, Inc2, Len);	


	//////////////////////
	// 

	VP.LeftShift(32, Array1, Inc1, OutpurArray, Inc2, Len);	

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for( int i = 0; i < Len; ++ i)
			CHECK_EQUAL(0, OutpurArray[*si1][i*Inc2]);
	}
	
	VP.LeftShift(Shift, Array1, Inc1, OutpurArray, Inc2, Len);
	const int result[Len] = {-96,160,288,-128};

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for( int i = 0; i < Len; ++ i)
			CHECK_EQUAL(result[i], OutpurArray[*si1][i*Inc2]);
	}
}

//------------------------------------------------------------------------------
// 
// Tests the single-site unsigned version of the UTL_VP::LeftShift BIF.
// 
//------------------------------------------------------------------------------
 
const int lsh_ui_array1[lsh_Ar1_size] = { 3, 1, 0, 1, 5, 1, 0, 1, 9, 1, 0, 1 , 4, 1, 1};


TEST(LeftShift_UnsignedS)
{
	cout << endl<<"LeftShift_UnsignedS"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	UnsignedS1D Array1(lsh_Ar1_size);	

	int i;
	for (i = 0; i < lsh_Ar1_size; ++i )
	{
		Array1[i] = lsh_ui_array1[i];	
	}	

	
	const unsigned int Len = 4;
	UnsignedS Inc1 = 4, Inc2 = 4; 
	IntS Shift = 5;
	UnsignedS1D OutpurArray(16,0);  

	//////////////////////
	// Errors 


	UnsignedS1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.LeftShift(Shift, EmptyArray, Inc1, OutpurArray, Inc2, Len);		 	
	VP.LeftShift(Shift, Array1, Inc1, EmptyArray, Inc2, Len);

	// Error Check (invalid increments)
	VP.LeftShift(Shift, Array1, 0, OutpurArray, Inc2, Len);	
	VP.LeftShift(Shift, Array1, Inc1, OutpurArray, 0, Len);

	// Error Check (invalid len)
	VP.LeftShift(Shift, Array1, Inc1, OutpurArray, Inc2, 0);	

	// Error Check (invalid count of elements)
	VP.LeftShift(Shift, Array1, 5, OutpurArray, Inc2, Len);	
	VP.LeftShift(Shift, Array1, Inc1, OutpurArray, 8, 10);

	// Error Check (invalid shift value)
	VP.LeftShift(33, Array1, 5, OutpurArray, Inc2, Len);	
	VP.LeftShift(-1, Array1, 5, OutpurArray, Inc2, Len);	


	//////////////////////
	// 

	VP.LeftShift(32, Array1, Inc1, OutpurArray, Inc2, Len);	
	
	for( int i = 0; i < Len; ++ i)
		CHECK_EQUAL(0, OutpurArray[i*Inc2]);

	VP.LeftShift(Shift, Array1, Inc1, OutpurArray, Inc2, Len);
	const int result[Len] = {96,160,288,128};
	
	for( int i = 0; i < Len; ++ i)
		CHECK_EQUAL(result[i], OutpurArray[i*Inc2]);
	
}
//------------------------------------------------------------------------------
// 
// Tests the multi-site unsigned version of the UTL_VP::LeftShift BIF.
// 
//------------------------------------------------------------------------------

TEST(LeftShift_UnsignedM)
{
	cout << endl<<"LeftShift_UnsignedM"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	IntM1D Array1(lsh_Ar1_size);	

	int i;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for (i = 0; i < lsh_Ar1_size; ++i )
		{
			Array1[*si1][i] = lsh_ui_array1[i];	
		}	
	}

	
	const unsigned int Len = 4;
	UnsignedS Inc1 = 4, Inc2 = 4; 
	IntS Shift = 5;
	UnsignedM1D OutpurArray(16,0);  

	//////////////////////
	// Errors 


	UnsignedM1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.LeftShift(Shift, EmptyArray, Inc1, OutpurArray, Inc2, Len);		 	
	VP.LeftShift(Shift, Array1, Inc1, EmptyArray, Inc2, Len);

	// Error Check (invalid increments)
	VP.LeftShift(Shift, Array1, 0, OutpurArray, Inc2, Len);	
	VP.LeftShift(Shift, Array1, Inc1, OutpurArray, 0, Len);

	// Error Check (invalid len)
	VP.LeftShift(Shift, Array1, Inc1, OutpurArray, Inc2, 0);	

	// Error Check (invalid count of elements)
	VP.LeftShift(Shift, Array1, 5, OutpurArray, Inc2, Len);	
	VP.LeftShift(Shift, Array1, Inc1, OutpurArray, 8, 10);

	// Error Check (invalid shift value)
	VP.LeftShift(33, Array1, 5, OutpurArray, Inc2, Len);	
	VP.LeftShift(-1, Array1, 5, OutpurArray, Inc2, Len);	


	//////////////////////
	// 

	VP.LeftShift(32, Array1, Inc1, OutpurArray, Inc2, Len);	

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for( int i = 0; i < Len; ++ i)
			CHECK_EQUAL(0, OutpurArray[*si1][i*Inc2]);
	}

	VP.LeftShift(Shift, Array1, Inc1, OutpurArray, Inc2, Len);
	const int result[Len] = {96,160,288,128};

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for( int i = 0; i < Len; ++ i)
			CHECK_EQUAL(result[i], OutpurArray[*si1][i*Inc2]);
	}
}

//------------------------------------------------------------------------------
// 
// Tests the single-site int version of the UTL_VP::RightShift BIF.
// 
//------------------------------------------------------------------------------
 
TEST(RightShift_IntS)
{
	cout << endl<<"RightShift_IntS"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	IntS1D Array1(lsh_Ar1_size);	

	int i;
	for (i = 0; i < lsh_Ar1_size; ++i )
	{
		Array1[i] = lsh_i_array1[i];	
	}	

	
	const unsigned int Len = 4;
	UnsignedS Inc1 = 4, Inc2 = 4; 
	IntS Shift = 5;
	IntS1D OutpurArray(16,0);  

	//////////////////////
	// Errors 


	IntS1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.RightShift(Shift, EmptyArray, Inc1, OutpurArray, Inc2, Len);		 	
	VP.RightShift(Shift, Array1, Inc1, EmptyArray, Inc2, Len);

	// Error Check (invalid increments)
	VP.RightShift(Shift, Array1, 0, OutpurArray, Inc2, Len);	
	VP.RightShift(Shift, Array1, Inc1, OutpurArray, 0, Len);

	// Error Check (invalid len)
	VP.RightShift(Shift, Array1, Inc1, OutpurArray, Inc2, 0);	

	// Error Check (invalid count of elements)
	VP.RightShift(Shift, Array1, 5, OutpurArray, Inc2, Len);	
	VP.RightShift(Shift, Array1, Inc1, OutpurArray, 8, 10);

	// Error Check (invalid shift value)
	VP.RightShift(33, Array1, 5, OutpurArray, Inc2, Len);	
	VP.RightShift(-1, Array1, 5, OutpurArray, Inc2, Len);	


	//////////////////////
	// 

	VP.RightShift(32, Array1, Inc1, OutpurArray, Inc2, Len);	
	
	for( int i = 0; i < Len; ++ i)
		CHECK_EQUAL(0, OutpurArray[i*Inc2]);

	VP.RightShift(Shift, Array1, Inc1, OutpurArray, Inc2, Len);
	const int result[Len] = {-1,0,0,-1};
	
	for( int i = 0; i < Len; ++ i)
		CHECK_EQUAL(result[i], OutpurArray[i*Inc2]);
	
}

//------------------------------------------------------------------------------
// 
// Tests the multi-site int version of the UTL_VP::RightShift BIF.
// 
//------------------------------------------------------------------------------

TEST(RightShift_IntM)
{
	cout << endl<<"RightShift_IntM"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	IntM1D Array1(lsh_Ar1_size);	

	int i;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for (i = 0; i < lsh_Ar1_size; ++i )
		{
			Array1[*si1][i] = lsh_i_array1[i];	
		}	
	}

	
	const unsigned int Len = 4;
	UnsignedS Inc1 = 4, Inc2 = 4; 
	IntS Shift = 5;
	IntM1D OutpurArray(16,0);  

	//////////////////////
	// Errors 


	IntM1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.RightShift(Shift, EmptyArray, Inc1, OutpurArray, Inc2, Len);		 	
	VP.RightShift(Shift, Array1, Inc1, EmptyArray, Inc2, Len);

	// Error Check (invalid increments)
	VP.RightShift(Shift, Array1, 0, OutpurArray, Inc2, Len);	
	VP.RightShift(Shift, Array1, Inc1, OutpurArray, 0, Len);

	// Error Check (invalid len)
	VP.RightShift(Shift, Array1, Inc1, OutpurArray, Inc2, 0);	

	// Error Check (invalid count of elements)
	VP.RightShift(Shift, Array1, 5, OutpurArray, Inc2, Len);	
	VP.RightShift(Shift, Array1, Inc1, OutpurArray, 8, 10);

	// Error Check (invalid shift value)
	VP.RightShift(33, Array1, 5, OutpurArray, Inc2, Len);	
	VP.RightShift(-1, Array1, 5, OutpurArray, Inc2, Len);	


	//////////////////////
	// 

	VP.RightShift(32, Array1, Inc1, OutpurArray, Inc2, Len);
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for( int i = 0; i < Len; ++ i)
			CHECK_EQUAL(0, OutpurArray[*si1][i*Inc2]);
	}

	VP.RightShift(Shift, Array1, Inc1, OutpurArray, Inc2, Len);
	const int result[Len] = {-1,0,0,-1};

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for( int i = 0; i < Len; ++ i)
			CHECK_EQUAL(result[i], OutpurArray[*si1][i*Inc2]);
	}
}

//------------------------------------------------------------------------------
// 
// Tests the single-site unsigned version of the UTL_VP::RightShift BIF.
// 
//------------------------------------------------------------------------------

TEST(RightShift_UnsignedS)
{
	cout << endl<<"RightShift_UnsignedS"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	UnsignedS1D Array1(lsh_Ar1_size);	

	int i;
	for (i = 0; i < lsh_Ar1_size; ++i )
	{
		Array1[i] = lsh_ui_array1[i];	
	}	

	
	const unsigned int Len = 4;
	UnsignedS Inc1 = 4, Inc2 = 4; 
	IntS Shift = 0;
	UnsignedS1D OutpurArray(16,0);  

	//////////////////////
	// Errors 


	UnsignedS1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.RightShift(Shift, EmptyArray, Inc1, OutpurArray, Inc2, Len);		 	
	VP.RightShift(Shift, Array1, Inc1, EmptyArray, Inc2, Len);

	// Error Check (invalid increments)
	VP.RightShift(Shift, Array1, 0, OutpurArray, Inc2, Len);	
	VP.RightShift(Shift, Array1, Inc1, OutpurArray, 0, Len);

	// Error Check (invalid len)
	VP.RightShift(Shift, Array1, Inc1, OutpurArray, Inc2, 0);	

	// Error Check (invalid count of elements)
	VP.RightShift(Shift, Array1, 5, OutpurArray, Inc2, Len);	
	VP.RightShift(Shift, Array1, Inc1, OutpurArray, 8, 10);

	// Error Check (invalid shift value)
	VP.RightShift(33, Array1, 5, OutpurArray, Inc2, Len);	
	VP.RightShift(-1, Array1, 5, OutpurArray, Inc2, Len);	


	//////////////////////

	VP.RightShift(32, Array1, Inc1, OutpurArray, Inc2, Len);	
	
	for( int i = 0; i < Len; ++ i)
		CHECK_EQUAL(0, OutpurArray[i*Inc2]);

	VP.RightShift(Shift, Array1, Inc1, OutpurArray, Inc2, Len);
	const int result[Len] = {3,5,9,4};
	
	for( int i = 0; i < Len; ++ i)
		CHECK_EQUAL(result[i], OutpurArray[i*Inc2]);
	
}

//------------------------------------------------------------------------------
// 
// Tests the multi-site unsigned version of the UTL_VP::RightShift BIF.
// 
//------------------------------------------------------------------------------
 
TEST(RightShift_UnsignedM)
{
	cout << endl<<"RightShift_UnsignedM"<<endl; 

	///////////////////////
	//Inilialize arrays
 
	IntM1D Array1(lsh_Ar1_size);	

	int i;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for (i = 0; i < lsh_Ar1_size; ++i )
		{
			Array1[*si1][i] = lsh_ui_array1[i];	
		}	
	}

	
	const unsigned int Len = 4;
	UnsignedS Inc1 = 4, Inc2 = 4; 
	IntS Shift = 3;
	UnsignedM1D OutpurArray(16,0);  

	//////////////////////
	// Errors 


	UnsignedM1D EmptyArray(0);
	// Error Check (arrays sizes)
	VP.RightShift(Shift, EmptyArray, Inc1, OutpurArray, Inc2, Len);		 	
	VP.RightShift(Shift, Array1, Inc1, EmptyArray, Inc2, Len);

	// Error Check (invalid increments)
	VP.RightShift(Shift, Array1, 0, OutpurArray, Inc2, Len);	
	VP.RightShift(Shift, Array1, Inc1, OutpurArray, 0, Len);

	// Error Check (invalid len)
	VP.RightShift(Shift, Array1, Inc1, OutpurArray, Inc2, 0);	

	// Error Check (invalid count of elements)
	VP.RightShift(Shift, Array1, 5, OutpurArray, Inc2, Len);	
	VP.RightShift(Shift, Array1, Inc1, OutpurArray, 8, 10);

	// Error Check (invalid shift value)
	VP.RightShift(33, Array1, 5, OutpurArray, Inc2, Len);	
	VP.RightShift(-1, Array1, 5, OutpurArray, Inc2, Len);	


	//////////////////////
	// 

	VP.RightShift(32, Array1, Inc1, OutpurArray, Inc2, Len);	

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for( int i = 0; i < Len; ++ i)
			CHECK_EQUAL(0, OutpurArray[*si1][i*Inc2] );
	}

	VP.RightShift(Shift, Array1, Inc1, OutpurArray, Inc2, Len);
	const int result[Len] = {0,0,1,0};

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		for( int i = 0; i < Len; ++ i)
			CHECK_EQUAL(result[i], OutpurArray[*si1][i*Inc2] );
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


