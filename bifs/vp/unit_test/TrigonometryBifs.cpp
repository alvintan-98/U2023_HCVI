#include "BaseObjSupport.h"
#include "Unison.h"
#include "unit_test/LtxSutMacros.h"
#include <math.h>


// Tests the ASin function for single-site
TEST(VpASin_UnsignedS)
{
	FloatS1D Array1(44);
	Array1[0] = -0.9;
	for (int i = 1; i < 44; ++i)
	{
		Array1[i] = Array1[i-1] + 0.05;
	}
	const UnsignedS Incr1 = 2;
	const UnsignedS Incr2 = 3;
	FloatS1D Array2(64, 0.0);
	const UnsignedS Len = 20;
	VP.ASin(Array1, Incr1, Array2, Incr2, Len);

	FloatS1D preCalculated(62, 0.0);
	preCalculated[0] = -1.11976951;
	preCalculated[3] = -0.927295218;
	preCalculated[6] = -0.7753997497;
	preCalculated[9] = -0.643501109;
	preCalculated[12] = -0.523598776;
	preCalculated[15] = -0.411516846;
	preCalculated[18] = -0.304692654;
	preCalculated[21] = -0.201357921;
	preCalculated[24] = -0.100167421;
	preCalculated[27] = 0;
	preCalculated[30] = 0.100167421;
	preCalculated[33] = 0.201357921;
	preCalculated[36] = 0.304692654;
	preCalculated[39] = 0.411516846;
	preCalculated[42] = 0.523598776;
	preCalculated[45] = 0.643501109;
	preCalculated[48] = 0.7753997497;
	preCalculated[51] = 0.927295218;
	preCalculated[54] = 1.11976951;

	CHECK_ARRAY_CLOSE(preCalculated, Array2, 55, 1e-5);

	VP.ASin(Array1, Incr1, Array2, Incr2, 23);
	VP.ASin(Array1, Incr1, Array2, Incr2, 0);
	Array2.Resize(0);
	VP.ASin(Array1, Incr1, Array2, Incr2, 23);
	Array1.Resize(0);
	VP.ASin(Array1, Incr1, Array2, Incr2, 23);
}

// Tests the ASin function for multi-site
TEST(VpASin_UnsignedM)
{
	FloatM1D Array1(44);
	UnsignedS Incr1;
	UnsignedS Incr2;
	FloatM1D Array2(64, 0.0);
	UnsignedS Len;
	FloatM1D preCalculated(62, 0.0);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		Array1[*si][0] = -0.9;
		for (int i = 1; i < 44; ++i)
		{
			Array1[*si][i] = Array1[*si][i-1] + 0.05;
		}
		Len = 20;
		Incr1 = 2;
		Incr2 = 3;

		preCalculated[*si][0] = -1.11976951;
		preCalculated[*si][3] = -0.927295218;
		preCalculated[*si][6] = -0.7753997497;
		preCalculated[*si][9] = -0.643501109;
		preCalculated[*si][12] = -0.523598776;
		preCalculated[*si][15] = -0.411516846;
		preCalculated[*si][18] = -0.304692654;
		preCalculated[*si][21] = -0.201357921;
		preCalculated[*si][24] = -0.100167421;
		preCalculated[*si][27] = 0.0;
		preCalculated[*si][30] = 0.100167421;
		preCalculated[*si][33] = 0.201357921;
		preCalculated[*si][36] = 0.304692654;
		preCalculated[*si][39] = 0.411516846;
		preCalculated[*si][42] = 0.523598776;
		preCalculated[*si][45] = 0.643501109;
		preCalculated[*si][48] = 0.7753997497;
		preCalculated[*si][51] = 0.927295218;
		preCalculated[*si][54] = 1.11976951;
	}
	VP.ASin(Array1, Incr1, Array2, Incr2, Len);

    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		CHECK_ARRAY_CLOSE(Array2[*si], preCalculated[*si], 55, 1e-5);
	}
	Array1.Resize(0);
	VP.ASin(Array1, Incr1, Array2, Incr2, 23);
}

// Tests the ACos function for single-site
TEST(VpACos_FloatS1D)
{
	FloatS1D Array1(44);
	Array1[0] = -0.9;
	for (int i = 1; i < 44; ++i)
	{
		Array1[i] = Array1[i-1] + 0.05;
	}
	const UnsignedS Incr1 = 2;
	const UnsignedS Incr2 = 3;
	FloatS1D Array2(64, 0.0);
	const UnsignedS Len = 20;
	VP.ACos(Array1, Incr1, Array2, Incr2, Len);

	FloatS1D preCalculated(62, 0.0);
	preCalculated[0] = 2.6905658418;
	preCalculated[3] = 2.4980915448;
	preCalculated[6] = 2.3461938234;
	preCalculated[9] = 2.2142974356;
	preCalculated[12] = 2.0943951024;
	preCalculated[15] = 1.9823131729;
	preCalculated[18] = 1.8754889808;
	preCalculated[21] = 1.7721542476;
	preCalculated[24] = 1.6709637480;
	preCalculated[27] = 1.5707963268;
	preCalculated[30] = 1.4706289056;
	preCalculated[33] = 1.3694384060;
	preCalculated[36] = 1.2661036728;
	preCalculated[39] = 1.1592794807;
	preCalculated[42] = 1.0471975512;
	preCalculated[45] = 0.9272952180;
	preCalculated[48] = 0.7953988302;
	preCalculated[51] = 0.6435011088;
	preCalculated[54] = 0.4510268118;

	CHECK_ARRAY_CLOSE(Array2, preCalculated, 55, 1e-5);

	VP.ACos(Array1, Incr1, Array2, Incr2, 23);
	VP.ACos(Array1, Incr1, Array2, Incr2, 0);
	Array2.Resize(0);
	VP.ACos(Array1, Incr1, Array2, Incr2, 23);
	Array1.Resize(0);
	VP.ACos(Array1, Incr1, Array2, Incr2, 23);
}

// Tests the ACos function for multi-site
TEST(VpACos_FloatM1D)
{
	FloatM1D Array1(44);
	UnsignedS Incr1;
	UnsignedS Incr2;
	FloatM1D Array2(64, 0.0);
	UnsignedS Len;
	FloatM1D preCalculated(62, 0.0);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		Array1[*si][0] = -0.9;
		for (int i = 1; i < 44; ++i)
		{
			Array1[*si][i] = Array1[*si][i-1] + 0.05;
		}
		Len = 20;
		Incr1 = 2;
		Incr2 = 3;

		preCalculated[*si][0] = 2.6905658418;
		preCalculated[*si][3] = 2.4980915448;
		preCalculated[*si][6] = 2.3461938234;
		preCalculated[*si][9] = 2.2142974356;
		preCalculated[*si][12] = 2.0943951024;
		preCalculated[*si][15] = 1.9823131729;
		preCalculated[*si][18] = 1.8754889808;
		preCalculated[*si][21] = 1.7721542476;
		preCalculated[*si][24] = 1.6709637480;
		preCalculated[*si][27] = 1.5707963268;
		preCalculated[*si][30] = 1.4706289056;
		preCalculated[*si][33] = 1.3694384060;
		preCalculated[*si][36] = 1.2661036728;
		preCalculated[*si][39] = 1.1592794807;
		preCalculated[*si][42] = 1.0471975512;
		preCalculated[*si][45] = 0.9272952180;
		preCalculated[*si][48] = 0.7953988302;
		preCalculated[*si][51] = 0.6435011088;
		preCalculated[*si][54] = 0.4510268118;
	}
	VP.ACos(Array1, Incr1, Array2, Incr2, Len);

    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		CHECK_ARRAY_CLOSE(Array2[*si], preCalculated[*si], 55, 1e-5);
	}

	Array1.Resize(0);
	VP.ACos(Array1, Incr1, Array2, Incr2, 23);
}


// Tests the ATan function for single-site
TEST(VpATan_UnsignedS)
{
	FloatS1D Array1(44);
	Array1[0] = -0.9;
	for (int i = 1; i < 44; ++i)
	{
		Array1[i] = Array1[i-1] + 0.05;
	}
	const UnsignedS Incr1 = 2;
	const UnsignedS Incr2 = 3;
	FloatS1D Array2(64, 0.0);
	const UnsignedS Len = 21;
	VP.ATan(Array1, Incr1, Array2, Incr2, 21);

	FloatS1D preCalculated(62, 0.0);
	preCalculated[0] = -0.732815102;
	preCalculated[3] = -0.674740942;
	preCalculated[6] = -0.610725964;
	preCalculated[9] = -0.5404195;
	preCalculated[12] = -0.463647609;
	preCalculated[15] = -0.380506377;
	preCalculated[18] = -0.291456794;
	preCalculated[21] = -0.19739556;
	preCalculated[24] = -0.0996686525;
	preCalculated[27] = 0;
	preCalculated[30] = 0.0996686525;
	preCalculated[33] = 0.19739556;
	preCalculated[36] = 0.291456794;
	preCalculated[39] = 0.380506377;
	preCalculated[42] = 0.463647609;
	preCalculated[45] = 0.5404195;
	preCalculated[48] = 0.610725964;
	preCalculated[51] = 0.674740942;
	preCalculated[54] = 0.732815102;
	preCalculated[57] = 1.10714872;

	CHECK_ARRAY_CLOSE(Array2, preCalculated, 21, 1e-5);

	VP.ATan(Array1, Incr1, Array2, Incr2, 23);
	VP.ATan(Array1, Incr1, Array2, Incr2, 0);
	Array2.Resize(0);
	VP.ATan(Array1, Incr1, Array2, Incr2, 23);
	Array1.Resize(0);
	VP.ATan(Array1, Incr1, Array2, Incr2, 23);
}

// Tests the ATan function for multi-site
TEST(VpATan_UnsignedM)
{
	FloatM1D Array1(44);
	UnsignedS Incr1;
	UnsignedS Incr2;
	FloatM1D Array2(64, 0.0);
	UnsignedS Len;
	FloatM1D preCalculated(62, 0.0);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		Array1[*si][0] = -0.9;
		for (int i = 1; i < 44; ++i)
		{
			Array1[*si][i] = Array1[*si][i-1] + 0.05;
		}
		Len = 21;
		Incr1 = 2;
		Incr2 = 3;

		preCalculated[*si][0] = -0.732815102;
		preCalculated[*si][3] = -0.674740942;
		preCalculated[*si][6] = -0.610725964;
		preCalculated[*si][9] = -0.5404195;
		preCalculated[*si][12] = -0.463647609;
		preCalculated[*si][15] = -0.380506377;
		preCalculated[*si][18] = -0.291456794;
		preCalculated[*si][21] = -0.19739556;
		preCalculated[*si][24] = -0.0996686525;
		preCalculated[*si][27] = 0;
		preCalculated[*si][30] = 0.0996686525;
		preCalculated[*si][33] = 0.19739556;
		preCalculated[*si][36] = 0.291456794;
		preCalculated[*si][39] = 0.380506377;
		preCalculated[*si][42] = 0.463647609;
		preCalculated[*si][45] = 0.5404195;
		preCalculated[*si][48] = 0.610725964;
		preCalculated[*si][51] = 0.674740942;
		preCalculated[*si][54] = 0.732815102;
		preCalculated[*si][57] = 1.10714872;
	}
	VP.ATan(Array1, Incr1, Array2, Incr2, Len);

    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		CHECK_ARRAY_CLOSE(Array2[*si], preCalculated[*si], Len, 1e-5);
	}
	Array1.Resize(0);
	VP.ATan(Array1, Incr1, Array2, Incr2, Len);
}

// Tests the ATan2 function for single-site
TEST(VpATan2_UnsignedS)
{
	FloatS1D Array1(44);
	Array1[0] = -0.9;
	int i;
	for (i = 1; i < 44; ++i)
	{
		Array1[i] = Array1[i-1] + 0.05;
	}
	FloatS1D Array2(34, 0.0);
	Array2[0] = -2.3;
	for (i = 1; i < 20; ++i)
	{
		Array2[i] = Array2[i-1] + 0.15;
	}
	const UnsignedS Incr1 = 2;
	const UnsignedS Incr2 = 3;
	const UnsignedS Incr3 = 4;
	FloatS1D Array3(20, 0.0);
	const UnsignedS Len = 20;
	VP.ATan2(Array1, Incr1, Array2, Incr2, Array3, Incr3, 5);

	FloatS1D preCalculated(62, 0.0);
	preCalculated[0] = -2.7686049317897;
	preCalculated[4] = -2.7334435498347;
	preCalculated[8] = -2.677945044589;
	preCalculated[12] = -2.5782763920978;
	preCalculated[16] = -2.3561944901923;

	CHECK_ARRAY_CLOSE(Array3, preCalculated, 20, 1e-5);
	VP.ATan2(Array1, Incr1, Array2, Incr2, Array3, Incr3, 9);
	Array2.Resize(15);
	VP.ATan2(Array1, Incr1, Array2, Incr2, Array3, Incr3, 9);
	Array1.Resize(15);
	VP.ATan2(Array1, Incr1, Array2, Incr2, Array3, Incr3, 9);

	Array3.Resize(0);
	VP.ATan2(Array1, Incr1, Array2, Incr2, Array3, Incr3, 9);
	Array2.Resize(0);
	VP.ATan2(Array1, Incr1, Array2, Incr2, Array3, Incr3, 9);
	Array1.Resize(0);
	VP.ATan2(Array1, Incr1, Array2, Incr2, Array3, Incr3, 9);
}

// Tests the ATan2 function for multi-site
TEST(VpATan2_UnsignedM)
{
	const UnsignedS Incr1 = 2;
	const UnsignedS Incr2 = 3;
	const UnsignedS Incr3 = 4;
	FloatM1D Array1(44);
	FloatM1D Array2(34, 0.0);
	FloatM1D Array3(20, 0.0);
	const UnsignedM Len(20);
	int i;
	FloatM1D preCalculated(62, 0.0);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		Array1[*si][0] = -0.9;
		for (i = 1; i < 44; ++i)
		{
			Array1[*si][i] = Array1[*si][i-1] + 0.05;
		}
		Array2[*si][0] = -2.3;
		for (i = 1; i < 20; ++i)
		{
			Array2[*si][i] = Array2[*si][i-1] + 0.15;
		}
		preCalculated[*si][0] = -2.7686049317897;
		preCalculated[*si][4] = -2.7334435498347;
		preCalculated[*si][8] = -2.677945044589;
		preCalculated[*si][12] = -2.5782763920978;
		preCalculated[*si][16] = -2.3561944901923;
	}
	VP.ATan2(Array1, Incr1, Array2, Incr2, Array3, Incr3, 5);

    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		CHECK_ARRAY_CLOSE(Array3[*si], preCalculated[*si], 20, 1e-5);
	}
	Array1.Resize(0);
	VP.ATan2(Array1, Incr1, Array2, Incr2, Array3, Incr3, 5);
}

// Tests the Cos function for single-site
TEST(VpCos_UnsignedS)
{
	FloatS1D Array1(5);
	Array1[0] = -0.5;
	for (int i = 1; i < 5; ++i)
	{
		Array1[i] = Array1[i-1] + 0.3;
	}
	const UnsignedS Incr1 = 1;
	const UnsignedS Incr2 = 2;
	FloatS1D Array2(8, 0.0);
	VP.Cos(Array1, Incr1, Array2, Incr2, 4);

	FloatS1D preCalculated(62, 0.0);
	preCalculated[0] = 0.877582562;
	preCalculated[2] = 0.980066578;
	preCalculated[4] = 0.995004165;
	preCalculated[6] = 0.921060994;

	CHECK_ARRAY_CLOSE(Array2, preCalculated, 8, 1e-5);

	VP.Cos(Array1, Incr1, Array2, Incr2, 9);
	VP.Cos(Array1, Incr1, Array2, Incr2, 0);
	Array2.Resize(0);
	VP.Cos(Array1, Incr1, Array2, Incr2, 8);
	Array1.Resize(0);
	VP.Cos(Array1, Incr1, Array2, Incr2, 8);
}

// Tests the Cos function for multi-site
TEST(VpCos_UnsignedM)
{
	FloatM1D Array1(44);
	const UnsignedS Incr1 = 1;
	const UnsignedS Incr2 = 2;
	FloatM1D Array2(8, 0.0);
	FloatM1D preCalculated(8, 0.0);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		Array1[*si][0] = -0.5;
		for (int i = 1; i < 5; ++i)
		{
			Array1[*si][i] = Array1[*si][i-1] + 0.3;
		}
		preCalculated[*si][0] = 0.877582562;
		preCalculated[*si][2] = 0.980066578;
		preCalculated[*si][4] = 0.995004165;
		preCalculated[*si][6] = 0.921060994;
	}
	VP.Cos(Array1, Incr1, Array2, Incr2, 4);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		CHECK_ARRAY_CLOSE(Array2[*si], preCalculated[*si], 8, 1e-5);
	}
	VP.Cos(Array1, Incr1, Array2, Incr2, 9);
	VP.Cos(Array1, Incr1, Array2, Incr2, 0);
	Array2.Resize(0);
	VP.Cos(Array1, Incr1, Array2, Incr2, 8);
	Array1.Resize(0);
	VP.Cos(Array1, Incr1, Array2, Incr2, 8);
}

// Tests the Sin function for single-site
TEST(VpSin_UnsignedS)
{
	FloatS1D Array1(5);
	Array1[0] = -0.5;
	for (int i = 1; i < 5; ++i)
	{
		Array1[i] = Array1[i-1] + 0.3;
	}
	const UnsignedS Incr1 = 1;
	const UnsignedS Incr2 = 2;
	FloatS1D Array2(8, 0.0);
	VP.Sin(Array1, Incr1, Array2, Incr2, 4);

	FloatS1D preCalculated(62, 0.0);
	preCalculated[0] = -0.479425539;
	preCalculated[2] = -0.198669331;
	preCalculated[4] = 0.0998334166;
	preCalculated[6] = 0.389418342;

	CHECK_ARRAY_CLOSE(Array2, preCalculated, 8, 1e-5);

	VP.Sin(Array1, Incr1, Array2, Incr2, 9);
	VP.Sin(Array1, Incr1, Array2, Incr2, 0);
	Array2.Resize(0);
	VP.Sin(Array1, Incr1, Array2, Incr2, 8);
	Array1.Resize(0);
	VP.Sin(Array1, Incr1, Array2, Incr2, 8);
}

// Tests the Sin function for multi-site
TEST(VpSin_UnsignedM)
{
	FloatM1D Array1(44);
	const UnsignedS Incr1 = 1;
	const UnsignedS Incr2 = 2;
	FloatM1D Array2(8, 0.0);
	FloatM1D preCalculated(8, 0.0);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		Array1[*si][0] = -0.5;
		for (int i = 1; i < 5; ++i)
		{
			Array1[*si][i] = Array1[*si][i-1] + 0.3;
		}
		preCalculated[*si][0] = -0.479425539;
		preCalculated[*si][2] = -0.198669331;
		preCalculated[*si][4] = 0.0998334166;
		preCalculated[*si][6] = 0.389418342;
	}
	VP.Sin(Array1, Incr1, Array2, Incr2, 4);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		CHECK_ARRAY_CLOSE(Array2[*si], preCalculated[*si], 8, 1e-5);
	}
	VP.Sin(Array1, Incr1, Array2, Incr2, 9);
	VP.Sin(Array1, Incr1, Array2, Incr2, 0);
	Array2.Resize(0);
	VP.Sin(Array1, Incr1, Array2, Incr2, 8);
	Array1.Resize(0);
	VP.Sin(Array1, Incr1, Array2, Incr2, 8);
}

// Tests the Tan function for single-site
TEST(VpTan_UnsignedS)
{
	FloatS1D Array1(5);
	Array1[0] = -0.5;
	for (int i = 1; i < 5; ++i)
	{
		Array1[i] = Array1[i-1] + 0.3;
	}
	const UnsignedS Incr1 = 1;
	const UnsignedS Incr2 = 2;
	FloatS1D Array2(8, 0.0);
	VP.Tan(Array1, Incr1, Array2, Incr2, 4);

	FloatS1D preCalculated(62, 0.0);
	preCalculated[0] = -0.54630249;
	preCalculated[2] = -0.202710036;
	preCalculated[4] = 0.100334672;
	preCalculated[6] = 0.422793219;

	CHECK_ARRAY_CLOSE(Array2, preCalculated, 8, 1e-5);

	VP.Tan(Array1, Incr1, Array2, Incr2, 9);
	VP.Tan(Array1, Incr1, Array2, Incr2, 0);
	Array2.Resize(0);
	VP.Tan(Array1, Incr1, Array2, Incr2, 8);
	Array1.Resize(0);
	VP.Tan(Array1, Incr1, Array2, Incr2, 8);
}

// Tests the Tan function for multi-site
TEST(VpTan_UnsignedM)
{
	FloatM1D Array1(44);
	const UnsignedS Incr1 = 1;
	const UnsignedS Incr2 = 2;
	FloatM1D Array2(8, 0.0);
	FloatM1D preCalculated(8, 0.0);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		Array1[*si][0] = -0.5;
		for (int i = 1; i < 5; ++i)
		{
			Array1[*si][i] = Array1[*si][i-1] + 0.3;
		}
		preCalculated[*si][0] = -0.54630249;
		preCalculated[*si][2] = -0.202710036;
		preCalculated[*si][4] = 0.100334672;
		preCalculated[*si][6] = 0.422793219;
	}
	VP.Tan(Array1, Incr1, Array2, Incr2, 4);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		CHECK_ARRAY_CLOSE(Array2[*si], preCalculated[*si], 8, 1e-5);
	}
	VP.Tan(Array1, Incr1, Array2, Incr2, 9);
	VP.Tan(Array1, Incr1, Array2, Incr2, 0);
	Array2.Resize(0);
	VP.Tan(Array1, Incr1, Array2, Incr2, 8);
	Array1.Resize(0);
	VP.Tan(Array1, Incr1, Array2, Incr2, 8);
}

static void FillArray(FloatS1DRef d_array, FloatS d_value, FloatS d_inc, IntS i_len, IntS i_inc, IntS i_start)
{
    for (int i = i_start - 1; i <= (i_len - 1) + (i_start - 1); i += i_inc)
	{
		d_array[i] = d_value;
		d_value    = d_value + d_inc;
	}
}

static bool test_vp_array_d_fail_inc(FloatS1D d_array3, FloatS1D d_arrayc, IntS i_inc3, IntS i_len)
{
    bool b_test_failure = false;
    int i_inc = 1;

	for (int i_i = 1; i_i <= i_len; ++i_i)
	{
		if (i_inc == i_i)
		{
			  i_inc += i_inc3;
			  if (d_array3[i_i - 1] != d_arrayc[i_i - 1])
				  return true;
		}
		else
		{
			  if (d_array3[i_i - 1] != 0.0)
				  return true;
		}
	}
	return false;
}

// Tests the PhaseUnwrap function for single-site
TEST(VpPhaseUnwrap_FloatS)
{
	FloatS1D d_array1(30, 100.0);
	FloatS1D d_array2(30);
	FloatS1D d_arrayb(30, 85.0);
	
	IntS i_inc1   = 1;
	IntS i_inc2   = 1;
	
	FloatS d_value  =   1.0;
	FloatS d_step   =   1.0;
	FloatS d_start  = -15.0;
	FillArray(d_array1, d_start, d_step, 15, 1, 1);
	
	FloatS d_step2  =  0.0;
	FillArray(d_arrayb, d_start, d_step2, 15, 1, 1);
	
	VP.PhaseUnwrap(d_value, d_array1, i_inc1, d_array2, i_inc2, 30);
	
	CHECK_ARRAY_EQUAL(d_arrayb, d_array2, 30);

	i_inc1   = 1;
	i_inc2   = 1;
	
	d_value  = 1.0;
	d_step   = -1.0;
	d_start  = 15.0;
	FillArray(d_array1, d_start, d_step, 15, 1, 1);
	
	d_step2  =  0.0;
	FillArray(d_arrayb, d_start, d_step2, 15, 1, 1);
	FillArray(d_arrayb, 113, d_step2, 15, 1, 16);
	
	VP.PhaseUnwrap(d_value, d_array1, i_inc1, d_array2, i_inc2, 30);
	CHECK_ARRAY_EQUAL(d_arrayb, d_array2, 30);

	i_inc1   = 5;
	i_inc2   = 5;
	
	for (int j = 0; j < d_array1.GetSize(); ++j)
	{
		d_array1[j] = 100.0;
	}
	d_value  =   1.0;
	d_step   =   1.0;
	d_start  = -15.0;
	FillArray(d_array1, d_start, d_step, 15, 1, 1);
	
	for (int j = 0; j < d_arrayb.GetSize(); ++j)
	{
		d_arrayb[j] = 97.0;
	}
	d_arrayb[0]  = -15.0;
	d_arrayb[5]  = -11.0;
	d_arrayb[10] =  -7.0;
	
	for (int j = 0; j < d_array2.GetSize(); ++j)
	{
		d_array2[j] = 0.0;
	}
	VP.PhaseUnwrap(d_value, d_array1,i_inc1, d_array2,i_inc2, (30 / i_inc2));
	CHECK(!test_vp_array_d_fail_inc(d_array2, d_arrayb, i_inc2, 30));

	d_array1.Resize(3);
	VP.PhaseUnwrap(d_value, d_array1,i_inc1, d_array2,i_inc2, (30 / i_inc2));
}

// Tests the PhaseUnwrap function for multi-site
TEST(VpPhaseUnwrap_FloatM)
{
	FloatM1D d_array1(30, 100.0);
	FloatM1D d_array2(30);
	FloatM1D d_arrayb(30, 85.0);
	
	IntS i_inc1   = 1;
	IntS i_inc2   = 1;
	
	FloatS d_value  =   1.0;
	FloatS d_step   =   1.0;
	FloatS d_start  = -15.0;
	FloatS d_step2  =  0.0;

	for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
	{
		FillArray(d_array1[*si], d_start, d_step, 15, 1, 1);  
		FillArray(d_arrayb[*si], d_start, d_step2, 15, 1, 1);
	}
	
	VP.PhaseUnwrap(d_value, d_array1, i_inc1, d_array2, i_inc2, 30);
	
	CHECK_ARRAY_EQUAL(d_arrayb, d_array2, 30);
	
	i_inc1   = 5;
	i_inc2   = 5;
	
	d_value  =   1.0;
	d_step   =   1.0;
	d_start  = -15.0;

	for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
	{
		for (int j = 0; j < d_array1.GetSize(); ++j)
		{
			d_array1[*si][j] = 100.0;
		}
		FillArray(d_array1[*si], d_start, d_step, 15, 1, 1);
		
		for (int j = 0; j < d_arrayb.GetSize(); ++j)
		{
			d_arrayb[*si][j] = 97.0;
		}
		d_arrayb[*si][0]  = -15.0;
		d_arrayb[*si][5]  = -11.0;
		d_arrayb[*si][10] =  -7.0;
		
		for (int j = 0; j < d_array2.GetSize(); ++j)
		{
			d_array2[*si][j] = 0.0;
		}
	}
	VP.PhaseUnwrap(d_value, d_array1,i_inc1, d_array2,i_inc2, (30 / i_inc2));
	for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
	{
		CHECK(!test_vp_array_d_fail_inc(d_array2[*si], d_arrayb[*si], i_inc2, 30));
	}

	d_array1.Resize(3);
	VP.PhaseUnwrap(d_value, d_array1,i_inc1, d_array2,i_inc2, (30 / i_inc2));
}

// Tests the PhaseUnwrap_rad function for single-site
TEST(VpPhaseUnwrap_rad_FloatS)
{
	FloatS1D d_array1(30, 100.0);
	FloatS1D d_array2(30, 0.0);
	FloatS1D d_arrayb(30, -15.0);
	
	FloatS d_step, d_step2, d_start, d_start2, d_value;
	
	unsigned int i;
	
	IntS i_inc1   = 1;
	IntS i_inc2   = 1;
	
	d_value  =   0.62831853071795862e001;
	d_step   =   1.0;
	d_start  = -15.0;
	FillArray(d_array1, d_start, d_value, 15, 1, 1);  
	
	d_start2 =  85.0;
	d_step2  =  -1.0;
	FillArray(d_arrayb, d_start2, d_step2, 15, 1, 16) ;
	
	VP.PhaseUnwrapRad(d_value, d_array1, i_inc1, d_array2, i_inc2, 30);
	CHECK_ARRAY_CLOSE(d_arrayb, d_array2, 15, 1e-13);
	
	i_inc1   = 5;
	i_inc2   = 5;
	
	for (i = 0; i < d_array1.GetSize(); ++i)
	{
		d_array1[i] = 100.0;
	}
	d_value  =   0.62831853071795862e001; // two pi...
	d_step   =   1.0;
	d_start  = -15.0;
	FillArray(d_array1, d_start, d_step, 15, 1, 1);
	
	for (i = 0; i < d_arrayb.GetSize(); ++i)
	{
		d_arrayb[i] = 0.0;
	}
	d_arrayb[0]  = -15;
	d_arrayb[5]  = -16.2832;
	d_arrayb[10] =  -17.5664;
	d_arrayb[15] =  81.1504;
	d_arrayb[20] =  81.1504;
	d_arrayb[25] =  81.1504;
	
	for (i = 0; i < d_array2.GetSize(); ++i)
	{
		d_array2[i] = 0.0;
	}
	VP.PhaseUnwrapRad(d_value, d_array1, i_inc1, d_array2, i_inc2, (30 / i_inc2));
	CHECK_ARRAY_CLOSE(d_arrayb, d_array2, 30, 1e-4);

	d_array1.Resize(3);
	VP.PhaseUnwrapRad(d_value, d_array1, i_inc1, d_array2, i_inc2, (30 / i_inc2));
}

// Tests the Phase_unwrap_rad function for multi-site
TEST(VpPhaseUnwrapRad_FloatM)
{
	FloatM1D d_array1(30, 100.0);
	FloatM1D d_array2(30, 0.0);
	FloatM1D d_arrayb(30, -15.0);
	
	FloatS d_step, d_step2, d_start, d_start2, d_value;
	
	unsigned int i;
	
	IntS i_inc1   = 1;
	IntS i_inc2   = 1;
	
	d_value  =   0.62831853071795862e001;
	d_step   =   1.0;
	d_start  = -15.0;
	d_start2 =  85.0;
	d_step2  =  -1.0;
	
	for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
	{
		FillArray(d_array1[*si], d_start, d_value, 15, 1, 1);  
		FillArray(d_arrayb[*si], d_start2, d_step2, 15, 1, 16) ;
	}
	VP.PhaseUnwrapRad(d_value, d_array1, i_inc1, d_array2, i_inc2, 30);
	CHECK_ARRAY_CLOSE(d_arrayb, d_array2, 15, 1e-13);
	
	i_inc1   = 5;
	i_inc2   = 5;
	d_value  =   0.62831853071795862e001; // two pi...
	d_step   =   1.0;
	d_start  = -15.0;
	
	for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
	{
		for (i = 0; i < d_array1.GetSize(); ++i)
		{
			d_array1[*si][i] = 100.0;
		}
		FillArray(d_array1[*si], d_start, d_step, 15, 1, 1);
		
		for (i = 0; i < d_arrayb.GetSize(); ++i)
		{
			d_arrayb[*si][i] = 0.0;
		}
		d_arrayb[*si][0]  = -15;
		d_arrayb[*si][5]  = -16.2832;
		d_arrayb[*si][10] =  -17.5664;
		d_arrayb[*si][15] =  81.1504;
		d_arrayb[*si][20] =  81.1504;
		d_arrayb[*si][25] =  81.1504;
		
		for (i = 0; i < d_array2.GetSize(); ++i)
		{
			d_array2[*si][i] = 0.0;
		}
	}
	VP.PhaseUnwrapRad(d_value, d_array1, i_inc1, d_array2, i_inc2, (30 / i_inc2));
	CHECK_ARRAY_CLOSE(d_arrayb, d_array2, 30, 1e-4);

	d_array1.Resize(3);
	VP.PhaseUnwrapRad(d_value, d_array1, i_inc1, d_array2, i_inc2, (30 / i_inc2));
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



