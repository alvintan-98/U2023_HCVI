// ****************************** Unison ***************************************
// svars_test.cpp
// Unit test code for structured variables
// ****************************** Unison ***************************************

#include <Unison.h>		// global definitions 
#include <BaseObjSupport.h>
#include <unit_test/LtxSutMacros.h>

// ***************************************************************************** 
#include <sys/time.h>

using namespace std;

double ev_GetTime ()
{
    struct timeval value;
    double Ret = 0.0;
    if (gettimeofday(&value, NULL) == 0)  {
        Ret = ((double) value.tv_sec + ((double) value.tv_usec * 1e-6));
    }
    return Ret;
}

// ***************************************************************************** 

// this was inserted to cache a crash that was induced by the introduction of the Extension
// capability put on utl_BasicVar. Once the utl_FloatS (needs to use extensions) and 
// utl_StringS (needs to use specialization) classes are put into the utl_BasicS template
// class this can be removed.

void TestPrint()
{
    for (int ii = 0; ii < 20; ii++) {
    	FloatM1D arr1(ii + 1, ii * 513e-3);
    	(void) arr1.GetText();
    }
}

TEST(Units)
{
    // UnitsIfUndefined
    {
        FloatM m1;
        m1[SITE_1] = UTL_VOID;

        m1.SetUnitsIfUndefined("A");
        CHECK_EQUAL("A", m1.GetUnits());
    }
    {
        FloatM1D m1(1);
        m1[SITE_1] = UTL_VOID;

        m1.SetUnitsIfUndefined("A");
        CHECK_EQUAL("A", m1.GetUnits());
    }
    {
        FloatM2D m1(1,1);
        m1[SITE_1] = UTL_VOID;

        m1.SetUnitsIfUndefined("A");
        CHECK_EQUAL("A", m1.GetUnits());
    }
    {
        FloatML m1(1);
        m1[SITE_1] = UTL_VOID;

        m1.SetUnitsIfUndefined("A");
        CHECK_EQUAL("A", m1.GetUnits());
    }

    // Units
    {
        FloatM m1;
        m1[SITE_1] = UTL_VOID;

        m1.SetUnits("A");
        CHECK_EQUAL("A", m1.GetUnits());
    }
    {
        FloatM1D m1(1);
        m1[SITE_1] = UTL_VOID;

        m1.SetUnits("A");
        CHECK_EQUAL("A", m1.GetUnits());
    }
    {
        FloatM2D m1(1,1);
        m1[SITE_1] = UTL_VOID;

        m1.SetUnits("A");
        CHECK_EQUAL("A", m1.GetUnits());
    }
    {
        FloatML m1(1);
        m1[SITE_1] = UTL_VOID;

        m1.SetUnits("A");
        CHECK_EQUAL("A", m1.GetUnits());
    }

    // UnitRange
    {
        FloatM m1;
        m1[SITE_1] = UTL_VOID;

        m1.SetUnitRange(1);
        CHECK_EQUAL(1, m1.GetUnitRange());
    }
    {
        FloatM1D m1(1);
        m1[SITE_1] = UTL_VOID;

        m1.SetUnitRange(1);
        CHECK_EQUAL(1, m1.GetUnitRange());
    }
    {
        FloatM2D m1(1,1);
        m1[SITE_1] = UTL_VOID;

        m1.SetUnitRange(1);
        CHECK_EQUAL(1, m1.GetUnitRange());
    }
    {
        FloatML m1(1);
        m1[SITE_1] = UTL_VOID;

        m1.SetUnitRange(1);
        CHECK_EQUAL(1, m1.GetUnitRange());
    }

    // Precision
    {
        FloatM m1;
        m1[SITE_1] = UTL_VOID;

        m1.SetPrecision(1);
        CHECK_EQUAL(1, m1.GetPrecision());
    }
    {
        FloatM1D m1(1);
        m1[SITE_1] = UTL_VOID;

        m1.SetPrecision(1);
        CHECK_EQUAL(1, m1.GetPrecision());
    }
    {
        FloatM2D m1(1,1);
        m1[SITE_1] = UTL_VOID;

        m1.SetPrecision(1);
        CHECK_EQUAL(1, m1.GetPrecision());
    }
    {
        FloatML m1(1);
        m1[SITE_1] = UTL_VOID;

        m1.SetPrecision(1);
        CHECK_EQUAL(1, m1.GetPrecision());
    }
}

TEST(FloatSTests)
{
    FloatS v1;
    CHECK((double)v1 == 0.0);	// default double value, operator double
    v1 = 10;
    CHECK((int)v1 == 10);	// operator =, operator int
    CHECK(v1 == 10);		// operator == double
    CHECK(v1 != 9);		// operator != double
    CHECK(v1 < 11);		// operator less than double
    CHECK(v1 > 9);		// operator greater than double
    CHECK(v1 <= 11);		// operator <= double
    CHECK(v1 <= 10);		// operator <= double
    CHECK(v1 >= 9);		// operator <= double
    CHECK(v1 >= 10);		// operator <= double

    FloatS v2 = 20;					// double constructor
    CHECK(v2 == 20);
    CHECK(v2 != v1);		// operator != FloatS
    CHECK(v2 > v1);		// operator > FloatS
    CHECK(v2 >= v1);		// operator >= FloatS
    CHECK(v1 < v2);		// operator < FloatS
    CHECK(v1 <= v2);		// operator <= FloatS
    v1 = v2;						// operator = FloatS
    CHECK(v2 == v1);		// operator == FloatS
    CHECK(v2 <= v1);		// operator <= FloatS
    CHECK(v2 >= v1);		// operator >= FloatS
    v1 = v2 + 3;					// operator + double
    CHECK(v1 == 23);
    v1 += 7;						// operator += double
    CHECK(v1 == 30);
    v1 = v2 - 3;					// operator - double
    CHECK(v1 == 17);
    v1 -= 7;						// operator -= double
    CHECK(v1 == 10);
    v1 = v2 * 2;					// operator * double
    CHECK(v1 == 40);
    v1 *= 5;						// operator *= double
    CHECK(v1 == 200);
    v1 = v2 / 2;					// operator / double
    CHECK(v1 == 10);
    v1 /= 5;						// operator /= double
    CHECK(v1 == 2);
    FloatS v3 = 7;
    FloatS v4 = 3;
    FloatS v5 = 2;
    FloatS v6 = 5;
    FloatS v7 = 8;
    v1 = v2 + v4;					// operator + FloatS
    CHECK(v1 == 23);
    v1 += v3;						// operator += FloatS
    CHECK(v1 == 30);
    v1 = v2 - v4;					// operator - FloatS
    CHECK(v1 == 17);
    v1 -= v3;						// operator -= FloatS
    CHECK(v1 == 10);
    v1 = v2 * v5;					// operator * FloatS
    CHECK(v1 == 40);
    v1 *= v6;						// operator *= FloatS
    CHECK(v1 == 200);
    v1 = v2 / v5;					// operator / FloatS
    CHECK(v1 == 10);
    v1 /= v6;						// operator /= FloatS
    CHECK(v1 == 2);
    IntS iv1 = v1;
    CHECK(iv1 == 2);

    v1 = 5.12345678987654321;
    v3 = v1;
    v1.SetPrecision(12);				// SetPrecision
    CHECK(v3.GetPrecision() != v1.GetPrecision());
    StringS s1 = v1.GetText();
    CHECK(s1.Length() == 13);	// extra for decimal point
    v3 = v1;
    v1.SetUnits("V");					// SetUnits
    CHECK(v3.GetUnits() != v1.GetUnits());
    s1 = v1.GetText();
    CHECK((int)(s1.Find("V")) > 0);
    v3 = v1;
    v1.SetUnitRange(1e-3);				// SetUnitRange
    CHECK(v3.GetUnitRange() != v1.GetUnitRange());
    s1 = v1.GetText();
    CHECK((int)(s1.Find("mV")) > 0);

    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    CHECK((v1 < v2) == false);
    CHECK((v1 <= v2) == false);
    CHECK((v1 > v2) == false);
    CHECK((v1 >= v2) == false);
    FloatS vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    TestPrint();
}

// ***************************************************************************** 

struct AnyAllStruct {
    bool anyeq;
    bool anyneq ;
    bool anyl;
    bool anyle;
    bool anyg;
    bool anyge;
    bool alleq;
    bool allneq;
    bool alll;
    bool allle;
    bool allg;
    bool allge;

    void Init()
    {
        anyeq = anyneq = anyl = anyle = anyg = anyge = false;
        alleq = allneq = alll = allle = allg = allge = true;
    }
};

template <class RT, class CT>
void TestMSVals(AnyAllStruct &res, const RT &v1, const CT &val)
{
    res.Init();
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1) {
    	if (v1[*si1] == val)
	    res.anyeq = true;
    	if (v1[*si1] != val)
	    res.anyneq = true;
    	if (v1[*si1] < val)
	    res.anyl = true;
    	if (v1[*si1] <= val)
	    res.anyle = true;
    	if (v1[*si1] > val)
	    res.anyg = true;
    	if (v1[*si1] >= val)
	    res.anyge = true;
	if (v1[*si1] != val)
	    res.alleq = false;
	if (v1[*si1] == val)
	    res.allneq = false;
	if (v1[*si1] >= val)
	    res.alll = false;
	if (v1[*si1] > val)
	    res.allle = false;
	if (v1[*si1] <= val)
	    res.allg = false;
	if (v1[*si1] < val)
	    res.allge = false;
    }
}

template <class RT, class CT>
void TestMMVals(AnyAllStruct &res, const RT &v1, const CT &v2)
{
    res.Init();
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1) {
    	if (v1[*si1] == v2[*si1])
	    res.anyeq = true;
    	if (v1[*si1] != v2[*si1])
	    res.anyneq = true;
    	if (v1[*si1] < v2[*si1])
	    res.anyl = true;
    	if (v1[*si1] <= v2[*si1])
	    res.anyle = true;
    	if (v1[*si1] > v2[*si1])
	    res.anyg = true;
    	if (v1[*si1] >= v2[*si1])
	    res.anyge = true;
	if (v1[*si1] != v2[*si1])
	    res.alleq = false;
	if (v1[*si1] == v2[*si1])
	    res.allneq = false;
	if (v1[*si1] >= v2[*si1])
	    res.alll = false;
	if (v1[*si1] > v2[*si1])
	    res.allle = false;
	if (v1[*si1] <= v2[*si1])
	    res.allg = false;
	if (v1[*si1] < v2[*si1])
	    res.allge = false;
    }
}

// ***************************************************************************** 

struct CompStruct {
    BoolM eq;
    BoolM neq;
    BoolM lt;
    BoolM ltoeq;
    BoolM gt;
    BoolM gtoeq;

    void Init()
    {
	eq = neq = lt = ltoeq = gt = gtoeq = false;
    }
};

template <class RT, class CT>
void TestMSVals(CompStruct &res, const RT &v1, const CT &val)
{
    res.Init();
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1) {
    	res.eq[*si1] = (v1[*si1] == val);
    	res.neq[*si1] = (v1[*si1] != val);
    	res.lt[*si1] = (v1[*si1] < val);
    	res.ltoeq[*si1] = (v1[*si1] <= val);
    	res.gt[*si1] = (v1[*si1] > val);
    	res.gtoeq[*si1] = (v1[*si1] >= val);
    }
}

template <class RT, class CT>
void TestMMVals(CompStruct &res, const RT &v1, const CT &v2)
{
    res.Init();
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1) {
    	res.eq[*si1] = (v1[*si1] == v2[*si1]);
    	res.neq[*si1] = (v1[*si1] != v2[*si1]);
    	res.lt[*si1] = (v1[*si1] < v2[*si1]);
    	res.ltoeq[*si1] = (v1[*si1] <= v2[*si1]);
    	res.gt[*si1] = (v1[*si1] > v2[*si1]);
    	res.gtoeq[*si1] = (v1[*si1] >= v2[*si1]);
    }
}

int CountNum(bool cond, const BoolS1D &b1)
{
    int ret = 0;
    for (RBoolS1DIter it1 = b1.Begin(); !it1.End(); ++it1)
	if ((*it1) == cond)
	    ret++;
    return ret;
}

int CountNum(bool cond, const BoolM1D &b1)
{
    int ret = 0;
    SiteIter si1;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (RBoolS1DIter it1 = b1[*si1].Begin(); !it1.End(); ++it1)
	    if ((*it1) == cond)
	    	ret++;
    return ret;
}

int CountNum(bool cond, const BoolS2D &b1)
{
    int ret = 0;
    for (RBoolS2DIter it2 = b1.Begin(); !it2.End(); ++it2)
    	for (RBoolS1DIter it1 = (*it2).Begin(); !it1.End(); ++it1)
	    if ((*it1) == cond)
	    	ret++;
    return ret;
}

int CountNum(bool cond, const BoolM2D &b1)
{
    int ret = 0;
    SiteIter si1;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (RBoolS2DIter it2 = b1[*si1].Begin(); !it2.End(); ++it2)
    	    for (RBoolS1DIter it1 = (*it2).Begin(); !it1.End(); ++it1)
	    	if ((*it1) == cond)
	    	    ret++;
    return ret;
}

// ***************************************************************************** 

#define ARR22_SZ1	8
#define ARR21_SZ1	4
#define ARR22_SZ2	(2 * ARR22_SZ1)
#define ARR21_SZ2	(2 * ARR21_SZ1)

TEST(FloatM2DTests)
{
    FloatM2D v1;						// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    CHECK(v1.GetSize(1) == 0);				// GetSize(dim) method
    CHECK(v1.GetSize(2) == 0);				// GetSize(dim) method
    SiteIter si1;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v1[*si1].GetSize() == 0);			// operator index SITE
    FloatM2D v2(ARR22_SZ1, ARR21_SZ1);			// initialization constructor, size only
    CHECK(v2.GetSize() == (ARR22_SZ1 * ARR21_SZ1));	// GetSize method
    CHECK(v2.GetSize(1) == ARR21_SZ1);			// GetSize(dim) method
    CHECK(v2.GetSize(2) == ARR22_SZ1);			// GetSize(dim) method
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v2[*si1].GetSize() == (ARR22_SZ1 * ARR21_SZ1));		// operator index SITE
    int ii = 0;
    for (ii = 0; ii < ARR22_SZ1; ii++)
	v2.SetValue(ii, FloatM1D(ARR21_SZ1, ii));		// SetValue method
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v2[ii] == ii);				// operator index
    v2 = 32;						// operator = double
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v2[ii] == 32);				// operator index read
    FloatM2D v3(ARR22_SZ1, ARR21_SZ1, 34);		// initialization constructor, size and value
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v3[ii] == 34);				// operator index read

    ++v2;						// operator ++ post
    ++v2;						// operator ++ pre
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v2[ii] == 34);
    CHECK(v2 == v3);					// operator == FloatM2D
    CHECK(v2 == 34);					// operator == double
    --v3;						// operator -- post
    --v3;						// operator -- pre
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v3[ii] == 32);
    CHECK((v2 == v3) == false);				// operator == FloatM2D
    CHECK((v3 == 34) == false);				// operator == double
    CHECK(v2 != v3);					// operator != FloatM2D
    CHECK(v3 != 34);					// operator != double

    v1.Resize(ARR22_SZ2, ARR21_SZ2);			// Resize method, no initialization
    CHECK(v1.GetSize(1) == ARR21_SZ2);
    CHECK(v1.GetSize(2) == ARR22_SZ2);
    v1 = -2;
    FloatM2D v4 = v1;
    v1 = +v4;						// operator +
    CHECK(v1 == -2);
    v1 = -v4;						// operator -
    CHECK(v1 == 2);

    FloatS2D sv1(ARR22_SZ1, ARR21_SZ1), sv2(ARR22_SZ1, ARR21_SZ1), sv3(ARR22_SZ1, ARR21_SZ1), sv4(ARR22_SZ1, ARR21_SZ1);
    v2 = v3 + 4;					// operator + double
    CHECK(v2 == 36);
    FloatM2D v5 = v2 + v3;				// operator + FloatM2D
    CHECK(v5 == 68);
    v2 = v5 - 33;					// operator - double
    CHECK(v2 == 35);
    v3 = v5 - v2;					// operator - FloatM2D
    CHECK(v3 == 33);

    v2 = sv2 = 10;
    v3 = sv3 = 5;
    v5 = v2 * 8;					// operator * double
    CHECK(v5 == 80);
    v5 = v2 * v3;					// operator * FloatM2D
    CHECK(v5 == 50);
    v3 = v5 / 25;					// operator / double
    CHECK(v3 == 2);
    v5 = v2 / v3;					// operator / FloatM2D
    CHECK(v5 == 5);

    for (ii = 0; ii < ARR22_SZ1; ii++) {
	sv1[ii] = ii + 1;
	sv2[ii] = ii + 2;
	sv3[ii] = ii + 3;
	sv4[ii] = ii + 4;
    }
    v2 = sv1;						// operator = FloatS2D
    CHECK(v2 == sv1);
    v2 += sv4;						// operator += FloatS2D
    v2 -= sv2;						// operator -= FloatS2D
    CHECK(v2 == sv3);
    v3 = v2 + sv3;					// operator + FloatS2D
    v2 = v3 - sv4;					// operator - FloatS2D
    CHECK(v2 == sv2);
    v3 = 10;
    v3 *= sv1;						// operator *= FloatS2D
    v3 += 10;
    v3 /= sv2;						// operator /= FloatS2D
    CHECK(v3 == 10);
    v5 = 11;
    v2 = v5 * sv2;					// operator * FloatS2D
    v3 = v2 + 11;
    v2 = v3 / sv3;					// operator / FloatS2D
    CHECK(v2 == 11);
    
    v2 = 10;
    v3 = 11;
    v5 = 12;
    FloatM2D v6(ARR22_SZ1, ARR21_SZ1, 11);
    CHECK((v6 == 10) == false);				// operator == double
    CHECK((v6 == 11) == true);				// operator == double
    CHECK((v6 == 12) == false);				// operator == double
    CHECK((v6 != 10) == true);				// operator != double
    CHECK((v6 != 11) == false);				// operator != double
    CHECK((v6 != 12) == true);				// operator != double
    CHECK((v6 < 10) == false);				// operator < double
    CHECK((v6 < 11) == false);				// operator < double
    CHECK((v6 < 12) == true);				// operator < double
    CHECK((v6 <= 10) == false);				// operator <= double
    CHECK((v6 <= 11) == true);				// operator <= double
    CHECK((v6 <= 12) == true);				// operator <= double
    CHECK((v6 > 10) == true);				// operator > double
    CHECK((v6 > 11) == false);				// operator > double
    CHECK((v6 > 12) == false);				// operator > double
    CHECK((v6 >= 10) == true);				// operator >= double
    CHECK((v6 >= 11) == true);				// operator >= double
    CHECK((v6 >= 12) == false);				// operator >= double
    CHECK((v6 == v2) == false);				// operator == FloatM2D
    CHECK((v6 == v3) == true);				// operator == FloatM2D
    CHECK((v6 == v5) == false);				// operator == FloatM2D
    CHECK((v6 != v2) == true);				// operator != FloatM2D
    CHECK((v6 != v3) == false);				// operator != FloatM2D
    CHECK((v6 != v5) == true);				// operator != FloatM2D
    CHECK((v6 < v2) == false);				// operator < FloatM2D
    CHECK((v6 < v3) == false);				// operator < FloatM2D
    CHECK((v6 < v5) == true);				// operator < FloatM2D
    CHECK((v6 <= v2) == false);				// operator <= FloatM2D
    CHECK((v6 <= v3) == true);				// operator <= FloatM2D
    CHECK((v6 <= v5) == true);				// operator <= FloatM2D
    CHECK((v6 > v2) == true);				// operator > FloatM2D
    CHECK((v6 > v3) == false);				// operator > FloatM2D
    CHECK((v6 > v5) == false);				// operator > FloatM2D
    CHECK((v6 >= v2) == true);				// operator >= FloatM2D
    CHECK((v6 >= v3) == true);				// operator >= FloatM2D
    CHECK((v6 >= v5) == false);				// operator >= FloatM2D
    v1.Resize(1,1);
    v1 = 11;
    CHECK((v6 == v1) == false);				// different sizes

    sv1 = 10;
    sv2 = 11;
    sv3 = 12;
    CHECK((v6 == sv1) == false);			// operator == FloatS2D
    CHECK((v6 == sv2) == true);				// operator == FloatS2D
    CHECK((v6 == sv3) == false);			// operator == FloatS2D
    CHECK((v6 != sv1) == true);				// operator != FloatS2D
    CHECK((v6 != sv2) == false);			// operator != FloatS2D
    CHECK((v6 != sv3) == true);				// operator != FloatS2D
    CHECK((v6 < sv1) == false);				// operator < FloatS2D
    CHECK((v6 < sv2) == false);				// operator < FloatS2D
    CHECK((v6 < sv3) == true);				// operator < FloatS2D
    CHECK((v6 <= sv1) == false);			// operator <= FloatS2D
    CHECK((v6 <= sv2) == true);				// operator <= FloatS2D
    CHECK((v6 <= sv3) == true);				// operator <= FloatS2D
    CHECK((v6 > sv1) == true);				// operator > FloatS2D
    CHECK((v6 > sv2) == false);				// operator > FloatS2D
    CHECK((v6 > sv3) == false);				// operator > FloatS2D
    CHECK((v6 >= sv1) == true);				// operator >= FloatS2D
    CHECK((v6 >= sv2) == true);				// operator >= FloatS2D
    CHECK((v6 >= sv3) == false);			// operator >= FloatS2D

    v1.Resize(ARR22_SZ1, ARR21_SZ1);
    v4.Resize(ARR22_SZ1, ARR21_SZ1);

    FloatM2D v7 = v3;					// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == 11);
    v3 = 9;
    CHECK(v7 == 11);					// check smart copy
    CHECK(v3 == 9);
    v1 = v6;						// operator = FloatM2D
    CHECK(v1 == v6);
    CHECK(v1 == 11);

    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (ii = 0; ii < ARR22_SZ1; ii++)
	    v4[*si1][ii] = 1 + ii;
    v5 = v4;
    v3 = 3;

    v1 += 9;						// operator += double
    CHECK(v6 == 11);					// check smart copy
    CHECK(v1 == 20);
    v4 += 2;						// operator += double
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v4[ii] == (ii + 3));
    v1 += v6;						// operator += FloatM2D
    CHECK(v1 == 31);
    v4 += v3;						// operator += FloatM2D
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v4[ii] == (ii + 6));

    v1 -= 6;						// operator -= double
    CHECK(v1 == 25);
    v1 -= v6;						// operator -= FloatM2D
    CHECK(v1 == 14);
    v4 -= 1;						// operator -= double
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v4[ii] == (ii + 5));
    v4 -= v5;						// operator -= FloatM2D
    CHECK(v4 == 4);

    v6 *= 4;						// operator *= double
    CHECK(v6 == 44);
    v6 *= v1;						// operator *= FloatM2D
    CHECK(v6 == 616);
    
    v6 /= 4;						// operator /= double
    CHECK(v6 == 154);
    v6 /= v1;						// operator /= FloatM2D
    CHECK(v6 == 11);

    v1.Resize(ARR22_SZ2, ARR21_SZ2, 0);
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (ii = 0; ii < ARR22_SZ2; ii++)
	     v1[*si1][ii] = ii;
    int sstart = ARR22_SZ2 / 4;
    int sstop = ((ARR22_SZ2 / 4) + ARR22_SZ1) - 1;

    IntM startM(sstart),stopM(sstop);

    v2 = v1.Slice(startM, stopM);
    CHECK(v2.GetSize(2) == ARR22_SZ1);
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK_EQUAL((ii + sstart), v2[ii]);

    startM[SITE_2] += 1;
    stopM [SITE_2] += 1;

    startM[SITE_3] += 2;
    stopM [SITE_3] += 2;

    startM[SITE_4] += 3;
    stopM [SITE_4] += 3;

    v2 = v1.Slice(startM, stopM);
    CHECK(v2.GetSize(2) == ARR22_SZ1);
    for (ii = 0; ii < ARR22_SZ1; ii++)
    {
        CHECK_EQUAL((ii + sstart)  , v2[SITE_1][ii]);
        CHECK_EQUAL((ii + sstart)+1, v2[SITE_2][ii]);
        CHECK_EQUAL((ii + sstart)+2, v2[SITE_3][ii]);
        CHECK_EQUAL((ii + sstart)+3, v2[SITE_4][ii]);
    }

    startM[SITE_4] -= 5;
    cout << "-- 2 expected errors --" << endl;
    v2 = v1.Slice(startM, stopM);
    CHECK_EQUAL(UTL_VOID,v2);

    startM = 1;
    stopM = 0;
    v2 = v1.Slice(startM, stopM);
    cout << "-----------------------" << endl;
    CHECK_EQUAL(UTL_VOID,v2);

    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize(2) == ARR22_SZ1);
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK_EQUAL((ii + sstart), v2[ii]);

    int nsites = 0;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	nsites++;
    
    v3 = 20;
    CHECK(v2.AnyEqual(sstart + 2) == true);		// AnyEqual method
    CHECK(v3.AnyEqual(6) == false);			// AnyEqual method
    CHECK(v2.AnyEqual(FloatS2D(ARR22_SZ1, ARR21_SZ2, sstart + 2)) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(FloatS2D(ARR22_SZ1, ARR21_SZ1, 6)) == false);		// AnyEqual method
    CHECK(v2.AnyEqual(FloatM2D(ARR22_SZ1, ARR21_SZ2, sstart + 2)) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(FloatM2D(ARR22_SZ1, ARR21_SZ1, 6)) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual(142) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual(20) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(FloatS2D(ARR22_SZ1, ARR21_SZ2, 142)) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(FloatS2D(ARR22_SZ1, ARR21_SZ1, 20)) == false);	// AllNotEqual method
    CHECK(v2.AllNotEqual(FloatM2D(ARR22_SZ1, ARR21_SZ2, 142)) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(FloatM2D(ARR22_SZ1, ARR21_SZ1, 20)) == false);	// AllNotEqual method
    CHECK(v2.AnyLess(sstart + 1) == true);		// AnyLess method
    CHECK(v3.AnyLess(5) == false);			// AnyLess method
    CHECK(v2.AnyLess(FloatS2D(ARR22_SZ1, ARR21_SZ2, sstart + 1)) == true);	// AnyLess method
    CHECK(v3.AnyLess(FloatS2D(ARR22_SZ1, ARR21_SZ1, 5)) == false);		// AnyLess method
    CHECK(v2.AnyLess(FloatM2D(ARR22_SZ1, ARR21_SZ2, sstart + 1)) == true);	// AnyLess method
    CHECK(v3.AnyLess(FloatM2D(ARR22_SZ1, ARR21_SZ1, 5)) == false);		// AnyLess method
    CHECK(v2.AnyLessOrEqual(sstart) == true);		// AnyLessOrEqual method
    CHECK(v3.AnyLessOrEqual(19) == false);		// AnyLessOrEqual method
    CHECK(v2.AnyLessOrEqual(FloatS2D(ARR22_SZ1, ARR21_SZ2, sstart)) == true);	// AnyLessOrEqual method
    CHECK(v3.AnyLessOrEqual(FloatS2D(ARR22_SZ1, ARR21_SZ1, 19)) == false);	// AnyLessOrEqual method
    CHECK(v2.AnyLessOrEqual(FloatM2D(ARR22_SZ1, ARR21_SZ2, sstart)) == true);	// AnyLessOrEqual method
    CHECK(v3.AnyLessOrEqual(FloatM2D(ARR22_SZ1, ARR21_SZ1, 19)) == false);	// AnyLessOrEqual method
    CHECK(v2.AnyGreater(sstop - 1) == true);		// AnyGreater method
    CHECK(v2.AnyGreater(sstop) == false);		// AnyGreater method
    CHECK(v2.AnyGreater(FloatS2D(ARR22_SZ1, ARR21_SZ2, sstop - 1)) == true);	// AnyGreater method
    CHECK(v2.AnyGreater(FloatS2D(ARR22_SZ1, ARR21_SZ2, sstop)) == false);	// AnyGreater method
    CHECK(v2.AnyGreater(FloatM2D(ARR22_SZ1, ARR21_SZ2, sstop - 1)) == true);	// AnyGreater method
    CHECK(v2.AnyGreater(FloatM2D(ARR22_SZ1, ARR21_SZ2, sstop)) == false);	// AnyGreater method
    CHECK(v2.AnyGreaterOrEqual(sstop) == true);		// AnyGreaterOrEqual method
    CHECK(v3.AnyGreaterOrEqual(21) == false);		// AnyGreaterOrEqual method
    CHECK(v2.AnyGreaterOrEqual(FloatS2D(ARR22_SZ1, ARR21_SZ2, sstop)) == true);	// AnyGreaterOrEqual method
    CHECK(v3.AnyGreaterOrEqual(FloatS2D(ARR22_SZ1, ARR21_SZ1, 21)) == false);	// AnyGreaterOrEqual method
    CHECK(v2.AnyGreaterOrEqual(FloatM2D(ARR22_SZ1, ARR21_SZ2, sstop)) == true);	// AnyGreaterOrEqual method
    CHECK(v3.AnyGreaterOrEqual(FloatM2D(ARR22_SZ1, ARR21_SZ1, 21)) == false);	// AnyGreaterOrEqual method

    v4.Resize(ARR22_SZ1, ARR21_SZ2);
    v4 = ARR22_SZ1;
    FloatS2D sv5(ARR22_SZ1, ARR21_SZ2, ARR22_SZ1);
    CHECK(CountNum(true, v2.Equal(ARR22_SZ1)) == (nsites * ARR21_SZ2));			// Equal method
    CHECK(CountNum(true, v2.Equal(sv5)) == (nsites * ARR21_SZ2));				// Equal method
    CHECK(CountNum(true, v2.Equal(v4)) == (nsites * ARR21_SZ2));				// Equal method
    CHECK(CountNum(true, v2.NotEqual(ARR22_SZ1)) == (nsites * ARR21_SZ2) * (ARR22_SZ1 - 1));	// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(sv5)) == (nsites * ARR21_SZ2) * (ARR22_SZ1 - 1));		// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(v4)) == (nsites * ARR21_SZ2) * (ARR22_SZ1 - 1));		// NotEqual method
    CHECK(CountNum(true, v2.Less(ARR22_SZ1)) == (nsites * ARR21_SZ2) * (ARR22_SZ1 / 2));		// Less method
    CHECK(CountNum(true, v2.Less(sv5)) == (nsites * ARR21_SZ2) * (ARR22_SZ1 / 2));		// Less method
    CHECK(CountNum(true, v2.Less(v4)) == (nsites * ARR21_SZ2) * (ARR22_SZ1 / 2));		// Less method
    CHECK(CountNum(true, v2.LessOrEqual(ARR22_SZ1)) == (nsites * ARR21_SZ2) * ((ARR22_SZ1 / 2) + 1));	// LessOrEqual method
    CHECK(CountNum(true, v2.LessOrEqual(sv5)) == (nsites * ARR21_SZ2) * ((ARR22_SZ1 / 2) + 1));	// LessOrEqual method
    CHECK(CountNum(true, v2.LessOrEqual(v4)) == (nsites * ARR21_SZ2) * ((ARR22_SZ1 / 2) + 1));	// LessOrEqual method
    CHECK(CountNum(true, v2.Greater(ARR22_SZ1)) == (nsites * ARR21_SZ2) * ((ARR22_SZ1 / 2) - 1));	// Greater method
    CHECK(CountNum(true, v2.Greater(sv5)) == (nsites * ARR21_SZ2) * ((ARR22_SZ1 / 2) - 1));	// Greater method
    CHECK(CountNum(true, v2.Greater(v4)) == (nsites * ARR21_SZ2) * ((ARR22_SZ1 / 2) - 1));	// Greater method
    CHECK(CountNum(true, v2.GreaterOrEqual(ARR22_SZ1)) == (nsites * ARR21_SZ2) * (ARR22_SZ1 / 2));// GreaterOrEqual method
    CHECK(CountNum(true, v2.GreaterOrEqual(sv5)) == (nsites * ARR21_SZ2) * (ARR22_SZ1 / 2));	// GreaterOrEqual method
    CHECK(CountNum(true, v2.GreaterOrEqual(v4)) == (nsites * ARR21_SZ2) * (ARR22_SZ1 / 2));	// GreaterOrEqual method

    FloatM2D v8,v9 = sv5;
    v8 = sv5;
    CHECK_EQUAL(v8,v9);
    CHECK_EQUAL(v8[SITE_1],sv5);
    FloatS2D sv6 = sv5;
    CHECK_EQUAL(v8[SITE_1],sv6);
    sv6[0] = 42.0;
    CHECK(v8[SITE_1] == sv5);
    CHECK(!(v8[SITE_1] == sv6));

    FloatM2D v10 = FloatS2D(19,19,42.42);
    CHECK_CLOSE(42.42,v10,.05);
    CHECK_EQUAL(19*19,v10.GetSize());
    CHECK_EQUAL(19,v10.GetSize(1));
    CHECK_EQUAL(19,v10.GetSize(2));
    v10[SITE_1][18][18] = 5.5;
    CHECK_CLOSE(42.42,v10[SITE_1][0],.05);
    CHECK_CLOSE(42.42,v10[SITE_1][0][0],.05);
    CHECK(!(v10[SITE_1][18] == 42.42));
    CHECK_CLOSE(42.42,v10[SITE_1][18][0],.05);
    CHECK_CLOSE(5.5,v10[SITE_1][18][18],.05);
    v10[SITE_1][18] = 5.5;
    CHECK_CLOSE(5.5,v10[SITE_1][18][0],.05);
    CHECK_CLOSE(5.5,v10[SITE_1][18][18],.05);
    v10[SITE_1] = 24.24;
    CHECK_CLOSE(24.24,v10[SITE_1][0],.05);
    CHECK_CLOSE(24.24,v10[SITE_1][0][0],.05);
    CHECK_CLOSE(24.24,v10[SITE_1][9][0],.05);
    CHECK_CLOSE(24.24,v10[SITE_1][9][18],.05);

    v10.SetUnits("m");
    v10.SetPrecision(4);
    v10.SetUnitRange(1e6);

    CHECK_EQUAL("m",v10.GetUnits());
    CHECK_EQUAL(4,v10.GetPrecision());
    CHECK_CLOSE(1e6,v10.GetUnitRange(),.05);

    for (SiteIter site = LoadedSites.Begin(); !site.End(); ++site)
    {
        CHECK_EQUAL("m",v10[*site].GetUnits());
        CHECK_EQUAL(4,v10[*site].GetPrecision());
        CHECK_CLOSE(1e6,v10[*site].GetUnitRange(),.05);
    }

    v1.SetUnits("m");
    v1.SetPrecision(4);
    v1.SetUnitRange(1e6);

    CHECK_EQUAL("m",v1.GetUnits());
    CHECK_EQUAL(4,v1.GetPrecision());
    CHECK_CLOSE(1e6,v1.GetUnitRange(),.05);

    for (SiteIter site = LoadedSites.Begin(); !site.End(); ++site)
    {
        CHECK_EQUAL("m",v1[*site].GetUnits());
        CHECK_EQUAL(4,v1[*site].GetPrecision());
        CHECK_CLOSE(1e6,v1[*site].GetUnitRange(),.05);
    }

    v1 = FloatS2D(10,19,5.5);
    CHECK_CLOSE(5.5,v1,.05);
    CHECK_EQUAL(10*19,v1.GetSize());
    CHECK_EQUAL(19,v1.GetSize(1));
    CHECK_EQUAL(10,v1.GetSize(2));
    v1[SITE_1][9][18] = 42.42;
    CHECK_CLOSE(5.5,v1[SITE_1][0],.05);
    CHECK_CLOSE(5.5,v1[SITE_1][0][0],.05);
    CHECK(!(v1[SITE_1][9] == 42.42));
    CHECK_CLOSE(5.5,v1[SITE_1][9][0],.05);
    CHECK_CLOSE(42.42,v1[SITE_1][9][18],.05);
    v1[SITE_1][9] = 42.42;
    CHECK_CLOSE(42.42,v1[SITE_1][9][0],.05);
    CHECK_CLOSE(42.42,v1[SITE_1][9][18],.05);
    v1[SITE_1] = 24.24;
    CHECK_CLOSE(24.24,v1[SITE_1][0],.05);
    CHECK_CLOSE(24.24,v1[SITE_1][0][0],.05);
    CHECK_CLOSE(24.24,v1[SITE_1][9][0],.05);
    CHECK_CLOSE(24.24,v1[SITE_1][9][18],.05);

    CHECK_EQUAL("",v1.GetUnits());
    CHECK_EQUAL(-1,v1.GetPrecision());
    CHECK_CLOSE(0.0,v1.GetUnitRange(),.05);
    for (SiteIter site = LoadedSites.Begin(); !site.End(); ++site)
    {
        CHECK_EQUAL("",v1[*site].GetUnits());
        CHECK_EQUAL(-1,v1[*site].GetPrecision());
        CHECK_CLOSE(0.0,v1[*site].GetUnitRange(),.05);
    }

    v1 = v10;
    CHECK_CLOSE(24.24,v1[SITE_1][0],.05);
    CHECK_CLOSE(24.24,v1[SITE_1][0][0],.05);
    CHECK_CLOSE(24.24,v1[SITE_1][9][0],.05);
    CHECK_CLOSE(24.24,v1[SITE_1][9][18],.05);

    CHECK_EQUAL("m",v1.GetUnits());
    CHECK_EQUAL(4,v1.GetPrecision());
    CHECK_CLOSE(1e6,v1.GetUnitRange(),.05);

    for (SiteIter site = LoadedSites.Begin(); !site.End(); ++site)
    {
        CHECK_EQUAL("m",v1[*site].GetUnits());
        CHECK_EQUAL(4,v1[*site].GetPrecision());
        CHECK_CLOSE(1e6,v1[*site].GetUnitRange(),.05);
    }

    const FloatM1D m1d1( 15, 4.2 );
    FloatM1D m1d2( 15, 1.0 );
    m1d2[SITE_1][0] = 2.0;
    m1d2[SITE_2][1] = 3.0;
    m1d2[SITE_3][2] = 4.0;
    FloatM2D v11( m1d1 ),v12(m1d2);
    CHECK_EQUAL(m1d1,v11[0]);
    CHECK_EQUAL(m1d2,v12[0]);
    v11 = m1d2;
    v12 = m1d1;
    CHECK_EQUAL(m1d2,v11[0]);
    CHECK_EQUAL(m1d1,v12[0]);
    v11 = 4.2;
    CHECK_EQUAL(m1d1[SITE_1],v11[SITE_1][0]);


							// MagicVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    CHECK((v1 < v2) == false);
    CHECK((v1 <= v2) == false);
    CHECK((v1 > v2) == false);
    CHECK((v1 >= v2) == false);
    FloatM2D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);
}

TEST(FloatS2DTests)
{
    FloatS2D v1;						// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    CHECK(v1.GetSize(1) == 0);				// GetSize(dim) method
    CHECK(v1.GetSize(2) == 0);				// GetSize(dim) method
    FloatS2D v2(ARR22_SZ1, ARR21_SZ1);			// initialization constructor, size only
    CHECK(v2.GetSize() == (ARR22_SZ1 * ARR21_SZ1));	// GetSize method
    CHECK(v2.GetSize(1) == ARR21_SZ1);			// GetSize(dim) method
    CHECK(v2.GetSize(2) == ARR22_SZ1);			// GetSize(dim) method
    int ii = 0;
    for (ii = 0; ii < ARR22_SZ1; ii++)
	v2[ii] = ii;					// operator index assignment
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v2[ii] == ii);
    v2 = 32;						// operator = int
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v2[ii] == 32);				// operator index read
    FloatS2D v3(ARR22_SZ1, ARR21_SZ1, 34);		// initialization constructor, size and value
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v3[ii] == 34);				// operator index read

    ++v2;						// operator ++ post
    ++v2;						// operator ++ pre
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v2[ii] == 34);
    CHECK(v2 == v3);					// operator == FloatS2D
    CHECK(v2 == 34);					// operator == int
    --v3;						// operator -- post
    --v3;						// operator -- pre
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v3[ii] == 32);
    CHECK((v2 == v3) == false);				// operator == FloatS2D
    CHECK((v3 == 34) == false);				// operator == int
    CHECK(v2 != v3);					// operator != FloatS2D
    CHECK(v3 != 34);					// operator != int

    v1.Resize(ARR22_SZ2, ARR21_SZ2);			// Resize method, no initialization
    CHECK(v1.GetSize() == (ARR22_SZ2 * ARR21_SZ2));
    CHECK(v1.GetSize(1) == ARR21_SZ2);			// GetSize(dim) method
    CHECK(v1.GetSize(2) == ARR22_SZ2);			// GetSize(dim) method
    v1 = 1;
    FloatS2D v4 = v1;					// operator ~
    v4 = -2;
    CHECK(v4 == -2);
    v1 = +v4;						// operator +
    CHECK(v1 == -2);
    v1 = -v4;						// operator -
    CHECK(v1 == 2);

    v2 = v3 + 4;					// operator + int
    CHECK(v2 == 36);
    FloatS2D v5 = v2 + v3;				// operator + FloatS2D
    CHECK(v5 == 68);
    v2 = v5 - 33;					// operator - int
    CHECK(v2 == 35);
    v3 = v5 - v2;					// operator - FloatS2D
    CHECK(v3 == 33);

    v2 = 10;
    v3 = 5;
    v5 = v2 * 8;					// operator * int
    CHECK(v5 == 80);
    v5 = v2 * v3;					// operator * FloatS2D
    CHECK(v5 == 50);
    v3 = v5 / 25;					// operator / int
    CHECK(v3 == 2);
    v5 = v2 / v3;					// operator / FloatS2D
    CHECK(v5 == 5);

    v2 = 10;
    v3 = 11;
    v5 = 12;
    FloatS2D v6(ARR22_SZ1, ARR21_SZ1, 11);
    CHECK((v6 == 10) == false);				// operator == int
    CHECK((v6 == 11) == true);				// operator == int
    CHECK((v6 == 12) == false);				// operator == int
    CHECK((v6 != 10) == true);				// operator != int
    CHECK((v6 != 11) == false);				// operator != int
    CHECK((v6 != 12) == true);				// operator != int
    CHECK((v6 < 10) == false);				// operator < int
    CHECK((v6 < 11) == false);				// operator < int
    CHECK((v6 < 12) == true);				// operator < int
    CHECK((v6 <= 10) == false);				// operator <= int
    CHECK((v6 <= 11) == true);				// operator <= int
    CHECK((v6 <= 12) == true);				// operator <= int
    CHECK((v6 > 10) == true);				// operator > int
    CHECK((v6 > 11) == false);				// operator > int
    CHECK((v6 > 12) == false);				// operator > int
    CHECK((v6 >= 10) == true);				// operator >= int
    CHECK((v6 >= 11) == true);				// operator >= int
    CHECK((v6 >= 12) == false);				// operator >= int
    CHECK((v6 == v2) == false);				// operator == FloatS2D
    CHECK((v6 == v3) == true);				// operator == FloatS2D
    CHECK((v6 == v5) == false);				// operator == FloatS2D
    CHECK((v6 != v2) == true);				// operator != FloatS2D
    CHECK((v6 != v3) == false);				// operator != FloatS2D
    CHECK((v6 != v5) == true);				// operator != FloatS2D
    CHECK((v6 < v2) == false);				// operator < FloatS2D
    CHECK((v6 < v3) == false);				// operator < FloatS2D
    CHECK((v6 < v5) == true);				// operator < FloatS2D
    CHECK((v6 <= v2) == false);				// operator <= FloatS2D
    CHECK((v6 <= v3) == true);				// operator <= FloatS2D
    CHECK((v6 <= v5) == true);				// operator <= FloatS2D
    CHECK((v6 > v2) == true);				// operator > FloatS2D
    CHECK((v6 > v3) == false);				// operator > FloatS2D
    CHECK((v6 > v5) == false);				// operator > FloatS2D
    CHECK((v6 >= v2) == true);				// operator >= FloatS2D
    CHECK((v6 >= v3) == true);				// operator >= FloatS2D
    CHECK((v6 >= v5) == false);				// operator >= FloatS2D
    v1 = 11;
    CHECK((v6 == v1) == false);				// different sizes

    v1.Resize(ARR22_SZ1, ARR21_SZ1);
    v4.Resize(ARR22_SZ1, ARR21_SZ1);

    FloatS2D v7 = v3;					// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == 11);
    v3 = 9;
    CHECK(v7 == 11);					// check smart copy
    CHECK(v3 == 9);
    v1 = v6;						// operator = FloatS2D
    CHECK(v1 == v6);
    CHECK(v1 == 11);

    for (ii = 0; ii < ARR22_SZ1; ii++)
	v4[ii] = 1 + ii;
    v5 = v4;
    v3 = 3;

    v1 += 9;						// operator += int
    CHECK(v6 == 11);					// check smart copy
    CHECK(v1 == 20);
    v4 += 2;						// operator += int
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v4[ii] == (ii + 3));
    v1 += v6;						// operator += FloatS2D
    CHECK(v1 == 31);
    v4 += v3;						// operator += FloatS2D
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v4[ii] == (ii + 6));

    v1 -= 6;						// operator -= int
    CHECK(v1 == 25);
    v1 -= v6;						// operator -= FloatS2D
    CHECK(v1 == 14);
    v4 -= 1;						// operator -= int
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v4[ii] == (ii + 5));
    v4 -= v5;						// operator -= FloatS2D
    CHECK(v4 == 4);

    v6 *= 4;						// operator *= int
    CHECK(v6 == 44);
    v6 *= v1;						// operator *= FloatS2D
    CHECK(v6 == 616);
    
    v6 /= 4;						// operator /= int
    CHECK(v6 == 154);
    v6 /= v1;						// operator /= FloatS2D
    CHECK(v6 == 11);

    v1.Resize(ARR22_SZ2, ARR21_SZ2, 0);
    for (ii = 0; ii < ARR22_SZ2; ii++)
	v1[ii] = ii;
    int sstart = ARR22_SZ2 / 4;
    int sstop = ((ARR22_SZ2 / 4) + ARR22_SZ1) - 1;
    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize(2) == ARR22_SZ1);			// Slice method
    CHECK(v2.GetSize(1) == ARR21_SZ2);			// Slice method
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v2[ii] == (ii + sstart));

    const FloatS2D v8 = v1;
    RFloatS2DIter ri1;					// read iterator
    double cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ++ri1)		// Begin, End, operator ++
	CHECK(*ri1 == cnt++);
    cnt = ARR22_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); --ri1)		// RBegin, REnd, operator --
	CHECK(*ri1 == cnt--);
    cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ri1 += 2) {	// Begin, End, operator +=
	CHECK(*ri1 == cnt);
	cnt += 2;
    }
    cnt = ARR22_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); ri1 -= 2) {	// Begin, End, operator -=
	CHECK(*ri1 == cnt);
	cnt -= 2;
    }

    v4.Resize(ARR22_SZ2, ARR21_SZ2);
    cnt = 234;
    RWFloatS2DIter wi1;
    for (wi1 = v4.Begin(); !wi1.End(); ++wi1)		// Begin, End, operator ++
	*wi1 = cnt++; 
    for (ii = 0; ii < ARR22_SZ2; ii++)
	CHECK(v4[ii] == (234 + ii));

    FloatS2D v9(16, 1);
    cnt = 1;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	// should make 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768
	*wi1 = cnt; 
	cnt *= 2;
    }
							// recursive iterators
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1)[0];
	for (RWFloatS2DIter wi2 = wi1; !wi2.End(); ++wi2)
	   cnt += (*wi2)[0];
    }
    CHECK(cnt == 1048576);
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1)[0];
	for (RWFloatS2DIter wi2 = wi1; !wi2.End(); --wi2)
	   cnt += (*wi2)[0];
    }
    CHECK(cnt == 196589);
							// test cascading iterators
    cnt = 1;
    for (wi1 = v7.Begin(); !wi1.End(); ++wi1)
	for (RWFloatS1DIter wi3 = (*wi1).Begin(); !wi3.End(); ++wi3)
	    (*wi3) = cnt++;
    cnt--;
							// and conversion of RW to R iterator
    for (ri1 = v7.RBegin(); !ri1.REnd(); --ri1)
	for (RFloatS1DIter ri3 = (*ri1).RBegin(); !ri3.REnd(); --ri3)
	   CHECK((*ri3) == cnt--);

    v3 = 20;
    CHECK(v2.AnyEqual(sstart + 2) == true);		// AnyEqual method
    CHECK(v3.AnyEqual(6) == false);			// AnyEqual method
    CHECK(v2.AnyEqual(FloatS2D(ARR22_SZ1, ARR21_SZ2, sstart + 2)) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(FloatS2D(ARR22_SZ1, ARR21_SZ1, 6)) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual(142) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual(20) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(FloatS2D(ARR22_SZ1, ARR21_SZ2, 142)) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(FloatS2D(ARR22_SZ1, ARR21_SZ1, 20)) == false);	// AllNotEqual method
    CHECK(v2.AnyLess(sstart + 1) == true);		// AnyLess method
    CHECK(v3.AnyLess(5) == false);			// AnyLess method
    CHECK(v2.AnyLess(FloatS2D(ARR22_SZ1, ARR21_SZ2, sstart + 1)) == true);	// AnyLess method
    CHECK(v3.AnyLess(FloatS2D(ARR22_SZ1, ARR21_SZ1, 5)) == false);		// AnyLess method
    CHECK(v2.AnyLessOrEqual(sstart) == true);		// AnyLessOrEqual method
    CHECK(v3.AnyLessOrEqual(19) == false);		// AnyLessOrEqual method
    CHECK(v2.AnyLessOrEqual(FloatS2D(ARR22_SZ1, ARR21_SZ2, sstart)) == true);	// AnyLessOrEqual method
    CHECK(v3.AnyLessOrEqual(FloatS2D(ARR22_SZ1, ARR21_SZ1, 19)) == false);	// AnyLessOrEqual method
    CHECK(v2.AnyGreater(sstop - 1) == true);		// AnyGreater method
    CHECK(v2.AnyGreater(sstop) == false);		// AnyGreater method
    CHECK(v2.AnyGreater(FloatS2D(ARR22_SZ1, ARR21_SZ2, sstop - 1)) == true);	// AnyGreater method
    CHECK(v2.AnyGreater(FloatS2D(ARR22_SZ1, ARR21_SZ2, sstop)) == false);	// AnyGreater method
    CHECK(v2.AnyGreaterOrEqual(sstop) == true);		// AnyGreaterOrEqual method
    CHECK(v3.AnyGreaterOrEqual(21) == false);		// AnyGreaterOrEqual method
    CHECK(v2.AnyGreaterOrEqual(FloatS2D(ARR22_SZ1, ARR21_SZ2, sstop)) == true);	// AnyGreaterOrEqual method
    CHECK(v3.AnyGreaterOrEqual(FloatS2D(ARR22_SZ1, ARR21_SZ1, 21)) == false);	// AnyGreaterOrEqual method

    v4.Resize(ARR22_SZ1, ARR21_SZ2);
    v4 = ARR22_SZ1;
    CHECK(CountNum(true, v2.Equal(ARR22_SZ1)) == ARR21_SZ2);		// Equal method
    CHECK(CountNum(true, v2.Equal(v4)) == ARR21_SZ2);			// Equal method
    CHECK(CountNum(true, v2.NotEqual(ARR22_SZ1)) == ((ARR22_SZ1 - 1) * ARR21_SZ2));	// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(v4)) == ((ARR22_SZ1 - 1) * ARR21_SZ2));		// NotEqual method
    CHECK(CountNum(true, v2.Less(ARR22_SZ1)) == ((ARR22_SZ1 / 2) * ARR21_SZ2));		// Less method
    CHECK(CountNum(true, v2.Less(v4)) == ((ARR22_SZ1 / 2) * ARR21_SZ2));		// Less method
    CHECK(CountNum(true, v2.LessOrEqual(ARR22_SZ1)) == (((ARR22_SZ1 / 2) + 1) * ARR21_SZ2));	// LessOrEqual method
    CHECK(CountNum(true, v2.LessOrEqual(v4)) == (((ARR22_SZ1 / 2) + 1) * ARR21_SZ2));	// LessOrEqual method
    CHECK(CountNum(true, v2.Greater(ARR22_SZ1)) == (((ARR22_SZ1 / 2) - 1) * ARR21_SZ2));	// Greater method
    CHECK(CountNum(true, v2.Greater(v4)) == (((ARR22_SZ1 / 2) - 1) * ARR21_SZ2));	// Greater method
    CHECK(CountNum(true, v2.GreaterOrEqual(ARR22_SZ1)) == ((ARR22_SZ1 / 2) * ARR21_SZ2));	// GreaterOrEqual method
    CHECK(CountNum(true, v2.GreaterOrEqual(v4)) == ((ARR22_SZ1 / 2) * ARR21_SZ2));	// GreaterOrEqual method

							// MagicVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    CHECK((v1 < v2) == false);
    CHECK((v1 <= v2) == false);
    CHECK((v1 > v2) == false);
    CHECK((v1 >= v2) == false);
    FloatS2D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v2 = UTL_VOID;
    v1.Resize(2, 4, 20);
    CHECK(v1 == 20);
    v2.Resize(2, 4, 30);
    CHECK(v2 == 30);

    double *ncstart, *ncend;
    const double *cstart, *cend;
    v1.GetPointers(ncstart, ncend);
    CHECK(ncstart != NULL);
    CHECK(ncend != NULL);
    CHECK((ncend - ncstart) == 8);
    if (ncstart != NULL) {
	ncstart[1] = 19;
	CHECK(v1[0][0] == 20);
	CHECK(v1[0][1] == 19);
	CHECK(v1[0][2] == 20);
    }
    const FloatS2D cv1 = v1;
    cv1.GetPointers(cstart, cend);
    CHECK(ncstart != NULL);
    CHECK(ncend != NULL);
    CHECK((ncend - ncstart) == 8);

    v1[1].GetPointers(ncstart, ncend);
    CHECK(ncstart != NULL);
    CHECK(ncend != NULL);
    CHECK((ncend - ncstart) == 4);
    if (ncstart != NULL) {
	ncstart[2] = 19;
	CHECK(v1[1][2] == 19);
    }
}
// ***************************************************************************** 

#define ARR_SZ1		64
#define ARR_SZ2		(ARR_SZ1 * 2)

TEST(FloatM1DTests)
{
    FloatM1D v1;						// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    SiteIter si1;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v1[*si1].GetSize() == 0);			// operator index SITE
    FloatM1D v2(ARR_SZ1);					// initialization constructor, size only
    CHECK(v2.GetSize() == ARR_SZ1);			// GetSize method
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v2[*si1].GetSize() == ARR_SZ1);		// operator index SITE
    int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
        v2.SetValue(ii, ii);                            // SetValue method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == ii);				// operator index
    v2 = 32;						// operator = double
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == 32);				// operator index read
    FloatM1D v3(ARR_SZ1, 34);				// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == 34);				// operator index read

    ++v2;						// operator ++ post
    ++v2;						// operator ++ pre
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == 34);
    CHECK(v2 == v3);					// operator == FloatM1D
    CHECK(v2 == 34);					// operator == double
    --v3;						// operator -- post
    --v3;						// operator -- pre
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == 32);
    CHECK((v2 == v3) == false);				// operator == FloatM1D
    CHECK((v3 == 34) == false);				// operator == double
    CHECK(v2 != v3);					// operator != FloatM1D
    CHECK(v3 != 34);					// operator != double

    v1.Resize(ARR_SZ2);					// Resize method, no initialization
    CHECK(v1.GetSize() == ARR_SZ2);
    v1 = 1;
    FloatM1D v4(ARR_SZ2, -2);
    v1 = +v4;						// operator +
    CHECK(v1 == -2);
    v1 = -v4;						// operator -
    CHECK(v1 == 2);

    FloatS1D sv1(ARR_SZ1), sv2(ARR_SZ1), sv3(ARR_SZ1), sv4(ARR_SZ1);
    v2 = v3 + 4;					// operator + double
    CHECK(v2 == 36);
    FloatM1D v5 = v2 + v3;				// operator + FloatM1D
    CHECK(v5 == 68);
    v2 = v5 - 33;					// operator - double
    CHECK(v2 == 35);
    v3 = v5 - v2;					// operator - FloatM1D
    CHECK(v3 == 33);

    v2 = sv2 = 10;
    v3 = sv3 = 5;
    v5 = v2 * 8;					// operator * double
    CHECK(v5 == 80);
    v5 = v2 * v3;					// operator * FloatM1D
    CHECK(v5 == 50);
    v3 = v5 / 25;					// operator / double
    CHECK(v3 == 2);
    v5 = v2 / v3;					// operator / FloatM1D
    CHECK(v5 == 5);

    for (ii = 0; ii < ARR_SZ1; ii++) {
	sv1[ii] = ii + 1;
	sv2[ii] = ii + 2;
	sv3[ii] = ii + 3;
	sv4[ii] = ii + 4;
    }
    v2 = sv1;						// operator = FloatS1D
    CHECK(v2 == sv1);
    v2 += sv4;						// operator += FloatS1D
    v2 -= sv2;						// operator -= FloatS1D
    CHECK(v2 == sv3);
    v3 = v2 + sv3;					// operator + FloatS1D
    v2 = v3 - sv4;					// operator - FloatS1D
    CHECK(v2 == sv2);
    v3 = 10;
    v3 *= sv1;						// operator *= FloatS1D
    v3 += 10;
    v3 /= sv2;						// operator /= FloatS1D
    CHECK(v3 == 10);
    v5 = 11;
    v2 = v5 * sv2;					// operator * FloatS1D
    v3 = v2 + 11;
    v2 = v3 / sv3;					// operator / FloatS1D
    CHECK(v2 == 11);
    
    v2 = 10;
    v3 = 11;
    v5 = 12;
    FloatM1D v6(ARR_SZ1, 11);
    CHECK((v6 == 10) == false);				// operator == double
    CHECK((v6 == 11) == true);				// operator == double
    CHECK((v6 == 12) == false);				// operator == double
    CHECK((v6 != 10) == true);				// operator != double
    CHECK((v6 != 11) == false);				// operator != double
    CHECK((v6 != 12) == true);				// operator != double
    CHECK((v6 < 10) == false);				// operator < double
    CHECK((v6 < 11) == false);				// operator < double
    CHECK((v6 < 12) == true);				// operator < double
    CHECK((v6 <= 10) == false);				// operator <= double
    CHECK((v6 <= 11) == true);				// operator <= double
    CHECK((v6 <= 12) == true);				// operator <= double
    CHECK((v6 > 10) == true);				// operator > double
    CHECK((v6 > 11) == false);				// operator > double
    CHECK((v6 > 12) == false);				// operator > double
    CHECK((v6 >= 10) == true);				// operator >= double
    CHECK((v6 >= 11) == true);				// operator >= double
    CHECK((v6 >= 12) == false);				// operator >= double
    CHECK((v6 == v2) == false);				// operator == FloatM1D
    CHECK((v6 == v3) == true);				// operator == FloatM1D
    CHECK((v6 == v5) == false);				// operator == FloatM1D
    CHECK((v6 != v2) == true);				// operator != FloatM1D
    CHECK((v6 != v3) == false);				// operator != FloatM1D
    CHECK((v6 != v5) == true);				// operator != FloatM1D
    CHECK((v6 < v2) == false);				// operator < FloatM1D
    CHECK((v6 < v3) == false);				// operator < FloatM1D
    CHECK((v6 < v5) == true);				// operator < FloatM1D
    CHECK((v6 <= v2) == false);				// operator <= FloatM1D
    CHECK((v6 <= v3) == true);				// operator <= FloatM1D
    CHECK((v6 <= v5) == true);				// operator <= FloatM1D
    CHECK((v6 > v2) == true);				// operator > FloatM1D
    CHECK((v6 > v3) == false);				// operator > FloatM1D
    CHECK((v6 > v5) == false);				// operator > FloatM1D
    CHECK((v6 >= v2) == true);				// operator >= FloatM1D
    CHECK((v6 >= v3) == true);				// operator >= FloatM1D
    CHECK((v6 >= v5) == false);				// operator >= FloatM1D
    v1 = 11;
    CHECK((v6 == v1) == false);				// different sizes

    sv1 = 10;
    sv2 = 11;
    sv3 = 12;
    CHECK((v6 == sv1) == false);			// operator == FloatS1D
    CHECK((v6 == sv2) == true);				// operator == FloatS1D
    CHECK((v6 == sv3) == false);			// operator == FloatS1D
    CHECK((v6 != sv1) == true);				// operator != FloatS1D
    CHECK((v6 != sv2) == false);			// operator != FloatS1D
    CHECK((v6 != sv3) == true);				// operator != FloatS1D
    CHECK((v6 < sv1) == false);				// operator < FloatS1D
    CHECK((v6 < sv2) == false);				// operator < FloatS1D
    CHECK((v6 < sv3) == true);				// operator < FloatS1D
    CHECK((v6 <= sv1) == false);			// operator <= FloatS1D
    CHECK((v6 <= sv2) == true);				// operator <= FloatS1D
    CHECK((v6 <= sv3) == true);				// operator <= FloatS1D
    CHECK((v6 > sv1) == true);				// operator > FloatS1D
    CHECK((v6 > sv2) == false);				// operator > FloatS1D
    CHECK((v6 > sv3) == false);				// operator > FloatS1D
    CHECK((v6 >= sv1) == true);				// operator >= FloatS1D
    CHECK((v6 >= sv2) == true);				// operator >= FloatS1D
    CHECK((v6 >= sv3) == false);			// operator >= FloatS1D

    v1.Resize(ARR_SZ1);
    v4.Resize(ARR_SZ1);

    FloatM1D v7 = v3;					// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == 11);
    v3 = 9;
    CHECK(v7 == 11);					// check smart copy
    CHECK(v3 == 9);
    v1 = v6;						// operator = FloatM1D
    CHECK(v1 == v6);
    CHECK(v1 == 11);

    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (ii = 0; ii < ARR_SZ1; ii++)
	    v4[*si1][ii] = 1 + ii;
    v5 = v4;
    v3 = 3;

    v1 += 9;						// operator += double
    CHECK(v6 == 11);					// check smart copy
    CHECK(v1 == 20);
    v4 += 2;						// operator += double
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v4[ii] == (ii + 3));
    v1 += v6;						// operator += FloatM1D
    CHECK(v1 == 31);
    v4 += v3;						// operator += FloatM1D
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v4[ii] == (ii + 6));

    v1 -= 6;						// operator -= double
    CHECK(v1 == 25);
    v1 -= v6;						// operator -= FloatM1D
    CHECK(v1 == 14);
    v4 -= 1;						// operator -= double
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v4[ii] == (ii + 5));
    v4 -= v5;						// operator -= FloatM1D
    CHECK(v4 == 4);

    v6 *= 4;						// operator *= double
    CHECK(v6 == 44);
    v6 *= v1;						// operator *= FloatM1D
    CHECK(v6 == 616);
    
    v6 /= 4;						// operator /= double
    CHECK(v6 == 154);
    v6 /= v1;						// operator /= FloatM1D
    CHECK(v6 == 11);

    v1.Resize(ARR_SZ2, 0);
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (ii = 0; ii < ARR_SZ2; ii++)
	     v1[*si1][ii] = ii;
    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;

    IntM startM(sstart),stopM(sstop);

    v2 = v1.Slice(startM, stopM);
    CHECK(v2.GetSize() == ARR_SZ1);
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK_EQUAL((ii + sstart), v2[ii]);

    startM[SITE_2] += 10;
    stopM [SITE_2] += 10;

    startM[SITE_3] += 15;
    stopM [SITE_3] += 15;

    startM[SITE_4] += 20;
    stopM [SITE_4] += 20;

    v2 = v1.Slice(startM, stopM);
    CHECK(v2.GetSize() == ARR_SZ1);
    for (ii = 0; ii < ARR_SZ1; ii++)
    {
        CHECK_EQUAL((ii + sstart)   , v2[SITE_1][ii]);
        CHECK_EQUAL((ii + sstart)+10, v2[SITE_2][ii]);
        CHECK_EQUAL((ii + sstart)+15, v2[SITE_3][ii]);
        CHECK_EQUAL((ii + sstart)+20, v2[SITE_4][ii]);
    }

    startM[SITE_4] -= 5;
    cout << "-- 2 expected errors --" << endl;
    v2 = v1.Slice(startM, stopM);
    CHECK_EQUAL(UTL_VOID,v2);

    startM = 1;
    stopM = 0;
    v2 = v1.Slice(startM, stopM);
    cout << "-----------------------" << endl;
    CHECK_EQUAL(UTL_VOID,v2);

    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize() == ARR_SZ1);
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK_EQUAL((ii + sstart), v2[ii]);

    int nsites = 0;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	nsites++;
    
    FloatM1D v9(16);
    v3 = 20;
    CHECK(v2.AnyEqual(sstart + 2) == true);		// AnyEqual method
    CHECK(v3.AnyEqual(6) == false);			// AnyEqual method
    CHECK(v2.AnyEqual(FloatS1D(ARR_SZ1, sstart + 2)) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(FloatS1D(ARR_SZ1, 6)) == false);		// AnyEqual method
    CHECK(v2.AnyEqual(FloatM1D(ARR_SZ1, sstart + 2)) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(FloatM1D(ARR_SZ1, 6)) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual(142) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual(20) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(FloatS1D(ARR_SZ1, 142)) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(FloatS1D(ARR_SZ1, 20)) == false);	// AllNotEqual method
    CHECK(v2.AllNotEqual(FloatM1D(ARR_SZ1, 142)) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(FloatM1D(ARR_SZ1, 20)) == false);	// AllNotEqual method
    CHECK(v2.AnyLess(sstart + 1) == true);		// AnyLess method
    CHECK(v3.AnyLess(5) == false);			// AnyLess method
    CHECK(v2.AnyLess(FloatS1D(ARR_SZ1, sstart + 1)) == true);	// AnyLess method
    CHECK(v3.AnyLess(FloatS1D(ARR_SZ1, 5)) == false);		// AnyLess method
    CHECK(v2.AnyLess(FloatM1D(ARR_SZ1, sstart + 1)) == true);	// AnyLess method
    CHECK(v3.AnyLess(FloatM1D(ARR_SZ1, 5)) == false);		// AnyLess method
    CHECK(v2.AnyLessOrEqual(sstart) == true);		// AnyLessOrEqual method
    CHECK(v3.AnyLessOrEqual(19) == false);		// AnyLessOrEqual method
    CHECK(v2.AnyLessOrEqual(FloatS1D(ARR_SZ1, sstart)) == true);	// AnyLessOrEqual method
    CHECK(v3.AnyLessOrEqual(FloatS1D(ARR_SZ1, 19)) == false);	// AnyLessOrEqual method
    CHECK(v2.AnyLessOrEqual(FloatM1D(ARR_SZ1, sstart)) == true);	// AnyLessOrEqual method
    CHECK(v3.AnyLessOrEqual(FloatM1D(ARR_SZ1, 19)) == false);	// AnyLessOrEqual method
    CHECK(v2.AnyGreater(sstop - 1) == true);		// AnyGreater method
    CHECK(v2.AnyGreater(sstop) == false);		// AnyGreater method
    CHECK(v2.AnyGreater(FloatS1D(ARR_SZ1, sstop - 1)) == true);	// AnyGreater method
    CHECK(v2.AnyGreater(FloatS1D(ARR_SZ1, sstop)) == false);	// AnyGreater method
    CHECK(v2.AnyGreater(FloatM1D(ARR_SZ1, sstop - 1)) == true);	// AnyGreater method
    CHECK(v2.AnyGreater(FloatM1D(ARR_SZ1, sstop)) == false);	// AnyGreater method
    CHECK(v2.AnyGreaterOrEqual(sstop) == true);		// AnyGreaterOrEqual method
    CHECK(v3.AnyGreaterOrEqual(21) == false);		// AnyGreaterOrEqual method
    CHECK(v2.AnyGreaterOrEqual(FloatS1D(ARR_SZ1, sstop)) == true);	// AnyGreaterOrEqual method
    CHECK(v3.AnyGreaterOrEqual(FloatS1D(ARR_SZ1, 21)) == false);	// AnyGreaterOrEqual method
    CHECK(v2.AnyGreaterOrEqual(FloatM1D(ARR_SZ1, sstop)) == true);	// AnyGreaterOrEqual method
    CHECK(v3.AnyGreaterOrEqual(FloatM1D(ARR_SZ1, 21)) == false);	// AnyGreaterOrEqual method

    v4.Resize(ARR_SZ1);
    v4 = ARR_SZ1;
    FloatS1D sv5(ARR_SZ1, ARR_SZ1);
    CHECK(CountNum(true, v2.Equal(ARR_SZ1)) == nsites);			// Equal method
    CHECK(CountNum(true, v2.Equal(sv5)) == nsites);				// Equal method
    CHECK(CountNum(true, v2.Equal(v4)) == nsites);				// Equal method
    CHECK(CountNum(true, v2.NotEqual(ARR_SZ1)) == nsites * (ARR_SZ1 - 1));	// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(sv5)) == nsites * (ARR_SZ1 - 1));		// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(v4)) == nsites * (ARR_SZ1 - 1));		// NotEqual method
    CHECK(CountNum(true, v2.Less(ARR_SZ1)) == nsites * (ARR_SZ1 / 2));		// Less method
    CHECK(CountNum(true, v2.Less(sv5)) == nsites * (ARR_SZ1 / 2));		// Less method
    CHECK(CountNum(true, v2.Less(v4)) == nsites * (ARR_SZ1 / 2));		// Less method
    CHECK(CountNum(true, v2.LessOrEqual(ARR_SZ1)) == nsites * ((ARR_SZ1 / 2) + 1));	// LessOrEqual method
    CHECK(CountNum(true, v2.LessOrEqual(sv5)) == nsites * ((ARR_SZ1 / 2) + 1));	// LessOrEqual method
    CHECK(CountNum(true, v2.LessOrEqual(v4)) == nsites * ((ARR_SZ1 / 2) + 1));	// LessOrEqual method
    CHECK(CountNum(true, v2.Greater(ARR_SZ1)) == nsites * ((ARR_SZ1 / 2) - 1));	// Greater method
    CHECK(CountNum(true, v2.Greater(sv5)) == nsites * ((ARR_SZ1 / 2) - 1));	// Greater method
    CHECK(CountNum(true, v2.Greater(v4)) == nsites * ((ARR_SZ1 / 2) - 1));	// Greater method
    CHECK(CountNum(true, v2.GreaterOrEqual(ARR_SZ1)) == nsites * (ARR_SZ1 / 2));// GreaterOrEqual method
    CHECK(CountNum(true, v2.GreaterOrEqual(sv5)) == nsites * (ARR_SZ1 / 2));	// GreaterOrEqual method
    CHECK(CountNum(true, v2.GreaterOrEqual(v4)) == nsites * (ARR_SZ1 / 2));	// GreaterOrEqual method


    FloatM1D v10,v11 = sv5;
    v10 = sv5;
    CHECK_EQUAL(v10,v11);
    CHECK_EQUAL(v10[SITE_1],sv5);
    FloatS1D sv6 = sv5;
    CHECK_EQUAL(v10[SITE_1],sv6);
    sv6[0] = 42.0;
    CHECK(v10[SITE_1] == sv5);
    CHECK(!(v10[SITE_1] == sv6));

    FloatM1D v12 = FloatS1D(19,42.42);
    CHECK_EQUAL(42.42,v12);
    CHECK_EQUAL(19,v12.GetSize());
    v12[SITE_1][18] = 5.5;
    CHECK_CLOSE(42.42,v12[SITE_1][0],.05);
    CHECK(!(v12[SITE_1][18] == 42.42));
    CHECK_CLOSE(5.5,v12[SITE_1][18],.05);
    v12[SITE_1] = 24.24;
    CHECK_CLOSE(24.24,v12[SITE_1][0],.05);
    CHECK_CLOSE(24.24,v12[SITE_1][18],.05);
    
    v1 = FloatS1D(10,5.5);
    CHECK_EQUAL(5.5,v1);
    CHECK_EQUAL(10,v1.GetSize());
    v1[SITE_1][9] = 42.42;
    CHECK_CLOSE(5.5,v1[SITE_1][0],.05);
    CHECK(!(v1[SITE_1][9] == 5.5));
    CHECK_CLOSE(42.42,v1[SITE_1][9],.05);
    v1[SITE_1] = 24.24;
    CHECK_CLOSE(24.24,v1[SITE_1][0],.05);
    CHECK_CLOSE(24.24,v1[SITE_1][9],.05);

							// MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    CHECK((v1 < v2) == false);
    CHECK((v1 <= v2) == false);
    CHECK((v1 > v2) == false);
    CHECK((v1 >= v2) == false);
    FloatM1D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);
}

TEST(FloatS1DTests)
{
    FloatS1D v1;						// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    FloatS1D v2(ARR_SZ1);					// initialization constructor, size only
    CHECK(v2.GetSize() == ARR_SZ1);			// GetSize method
    int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
	v2[ii] = ii;					// operator index assignment
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == ii);
    v2 = 32;						// operator = double
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == 32);				// operator index read
    FloatS1D v3(ARR_SZ1, 34);				// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == 34);				// operator index read

    ++v2;						// operator ++ post
    ++v2;						// operator ++ pre
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == 34);
    CHECK(v2 == v3);					// operator == FloatS1D
    CHECK(v2 == 34);					// operator == double
    --v3;						// operator -- post
    --v3;						// operator -- pre
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == 32);
    CHECK((v2 == v3) == false);				// operator == FloatS1D
    CHECK((v3 == 34) == false);				// operator == double
    CHECK(v2 != v3);					// operator != FloatS1D
    CHECK(v3 != 34);					// operator != double

    v1.Resize(ARR_SZ2);					// Resize method, no initialization
    CHECK(v1.GetSize() == ARR_SZ2);
    v1 = 1;
    FloatS1D v4(ARR_SZ2);
    v4 = -2;
    v1 = -v4;						// operator -
    CHECK(v1 == 2);

    v2 = v3 + 4;					// operator + double
    CHECK(v2 == 36);
    FloatS1D v5 = v2 + v3;				// operator + FloatS1D
    CHECK(v5 == 68);
    v2 = v5 - 33;					// operator - double
    CHECK(v2 == 35);
    v3 = v5 - v2;					// operator - FloatS1D
    CHECK(v3 == 33);

    v2 = 10;
    v3 = 5;
    v5 = v2 * 8;					// operator * double
    CHECK(v5 == 80);
    v5 = v2 * v3;					// operator * FloatS1D
    CHECK(v5 == 50);
    v3 = v5 / 25;					// operator / double
    CHECK(v3 == 2);
    v5 = v2 / v3;					// operator / FloatS1D
    CHECK(v5 == 5);

    v2 = 10;
    v3 = 11;
    v5 = 12;
    FloatS1D v6(ARR_SZ1, 11);
    CHECK((v6 == 10) == false);				// operator == double
    CHECK((v6 == 11) == true);				// operator == double
    CHECK((v6 == 12) == false);				// operator == double
    CHECK((v6 != 10) == true);				// operator != double
    CHECK((v6 != 11) == false);				// operator != double
    CHECK((v6 != 12) == true);				// operator != double
    CHECK((v6 < 10) == false);				// operator < double
    CHECK((v6 < 11) == false);				// operator < double
    CHECK((v6 < 12) == true);				// operator < double
    CHECK((v6 <= 10) == false);				// operator <= double
    CHECK((v6 <= 11) == true);				// operator <= double
    CHECK((v6 <= 12) == true);				// operator <= double
    CHECK((v6 > 10) == true);				// operator > double
    CHECK((v6 > 11) == false);				// operator > double
    CHECK((v6 > 12) == false);				// operator > double
    CHECK((v6 >= 10) == true);				// operator >= double
    CHECK((v6 >= 11) == true);				// operator >= double
    CHECK((v6 >= 12) == false);				// operator >= double
    CHECK((v6 == v2) == false);				// operator == FloatS1D
    CHECK((v6 == v3) == true);				// operator == FloatS1D
    CHECK((v6 == v5) == false);				// operator == FloatS1D
    CHECK((v6 != v2) == true);				// operator != FloatS1D
    CHECK((v6 != v3) == false);				// operator != FloatS1D
    CHECK((v6 != v5) == true);				// operator != FloatS1D
    CHECK((v6 < v2) == false);				// operator < FloatS1D
    CHECK((v6 < v3) == false);				// operator < FloatS1D
    CHECK((v6 < v5) == true);				// operator < FloatS1D
    CHECK((v6 <= v2) == false);				// operator <= FloatS1D
    CHECK((v6 <= v3) == true);				// operator <= FloatS1D
    CHECK((v6 <= v5) == true);				// operator <= FloatS1D
    CHECK((v6 > v2) == true);				// operator > FloatS1D
    CHECK((v6 > v3) == false);				// operator > FloatS1D
    CHECK((v6 > v5) == false);				// operator > FloatS1D
    CHECK((v6 >= v2) == true);				// operator >= FloatS1D
    CHECK((v6 >= v3) == true);				// operator >= FloatS1D
    CHECK((v6 >= v5) == false);				// operator >= FloatS1D
    v1 = 11;
    CHECK((v6 == v1) == false);				// different sizes

    v1.Resize(ARR_SZ1);
    v4.Resize(ARR_SZ1);

    FloatS1D v7 = v3;					// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == 11);
    v3 = 9;
    CHECK(v7 == 11);					// check smart copy
    CHECK(v3 == 9);
    v1 = v6;						// operator = FloatS1D
    CHECK(v1 == v6);
    CHECK(v1 == 11);

    for (ii = 0; ii < ARR_SZ1; ii++)
	v4[ii] = 1 + ii;
    v5 = v4;
    v3 = 3;

    v1 += 9;						// operator += double
    CHECK(v6 == 11);					// check smart copy
    CHECK(v1 == 20);
    v4 += 2;						// operator += double
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v4[ii] == (ii + 3));
    v1 += v6;						// operator += FloatS1D
    CHECK(v1 == 31);
    v4 += v3;						// operator += FloatS1D
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v4[ii] == (ii + 6));

    v1 -= 6;						// operator -= double
    CHECK(v1 == 25);
    v1 -= v6;						// operator -= FloatS1D
    CHECK(v1 == 14);
    v4 -= 1;						// operator -= double
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v4[ii] == (ii + 5));
    v4 -= v5;						// operator -= FloatS1D
    CHECK(v4 == 4);

    v6 *= 4;						// operator *= double
    CHECK(v6 == 44);
    v6 *= v1;						// operator *= FloatS1D
    CHECK(v6 == 616);
    
    v6 /= 4;						// operator /= double
    CHECK(v6 == 154);
    v6 /= v1;						// operator /= FloatS1D
    CHECK(v6 == 11);

    v1.Resize(ARR_SZ2, 0);
    for (ii = 0; ii < ARR_SZ2; ii++)
	v1[ii] = ii;
    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;
    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize() == ARR_SZ1);			// Slice method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == (ii + sstart));

    const FloatS1D v8 = v1;
    RFloatS1DIter ri1;					// read iterator
    int cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ++ri1)		// Begin, End, operator ++
	CHECK(*ri1 == cnt++);
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); --ri1)		// RBegin, REnd, operator --
	CHECK(*ri1 == cnt--);
    cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ri1 += 4) {	// Begin, End, operator +=
	CHECK(*ri1 == cnt);
	cnt += 4;
    }
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); ri1 -= 4) {	// Begin, End, operator -=
	CHECK(*ri1 == cnt);
	cnt -= 4;
    }

    v4.Resize(ARR_SZ2);
    cnt = 234;
    RWFloatS1DIter wi1;
    for (wi1 = v4.Begin(); !wi1.End(); ++wi1)		// Begin, End, operator ++
	*wi1 = cnt++; 
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v4[ii] == (234 + ii));
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v8[ii] == ii);				// check smart copy

    FloatS1D v9(16);
    cnt = 1;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	// should make 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768
	*wi1 = cnt; 
	cnt *= 2;
    }
							// recursive iterators
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (int)*wi1;
	for (RWFloatS1DIter wi2 = wi1; !wi2.End(); ++wi2)
	   cnt += (int)*wi2;
    }
    CHECK(cnt == 1048576);
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (int)*wi1;
	for (RWFloatS1DIter wi2 = wi1; !wi2.End(); --wi2)
	   cnt += (int)*wi2;
    }
    CHECK(cnt == 196589);

    v3 = 20;
    CHECK(v2.AnyEqual(sstart + 2) == true);		// AnyEqual method
    CHECK(v3.AnyEqual(6) == false);			// AnyEqual method
    CHECK(v2.AllNotEqual(142) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual(20) == false);			// AllNotEqual method
    CHECK(v2.AnyLess(sstart + 1) == true);		// AnyLess method
    CHECK(v3.AnyLess(5) == false);			// AnyLess method
    CHECK(v2.AnyLessOrEqual(sstart) == true);		// AnyLessOrEqual method
    CHECK(v3.AnyLessOrEqual(19) == false);		// AnyLessOrEqual method
    CHECK(v2.AnyGreater(sstop - 1) == true);		// AnyGreater method
    CHECK(v2.AnyGreater(sstop) == false);		// AnyGreater method
    CHECK(v2.AnyGreaterOrEqual(sstop) == true);		// AnyGreaterOrEqual method
    CHECK(v3.AnyGreaterOrEqual(21) == false);		// AnyGreaterOrEqual method

    v4.Resize(ARR_SZ1);
    v4 = ARR_SZ1;
    CHECK(CountNum(true, v2.Equal(ARR_SZ1)) == 1);			// Equal method
    CHECK(CountNum(true, v2.Equal(v4)) == 1);				// Equal method
    CHECK(CountNum(true, v2.NotEqual(ARR_SZ1)) == (ARR_SZ1 - 1));	// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(v4)) == (ARR_SZ1 - 1));		// NotEqual method
    CHECK(CountNum(true, v2.Less(ARR_SZ1)) == (ARR_SZ1 / 2));		// Less method
    CHECK(CountNum(true, v2.Less(v4)) == (ARR_SZ1 / 2));		// Less method
    CHECK(CountNum(true, v2.LessOrEqual(ARR_SZ1)) == ((ARR_SZ1 / 2) + 1));	// LessOrEqual method
    CHECK(CountNum(true, v2.LessOrEqual(v4)) == ((ARR_SZ1 / 2) + 1));	// LessOrEqual method
    CHECK(CountNum(true, v2.Greater(ARR_SZ1)) == ((ARR_SZ1 / 2) - 1));	// Greater method
    CHECK(CountNum(true, v2.Greater(v4)) == ((ARR_SZ1 / 2) - 1));	// Greater method
    CHECK(CountNum(true, v2.GreaterOrEqual(ARR_SZ1)) == (ARR_SZ1 / 2));	// GreaterOrEqual method
    CHECK(CountNum(true, v2.GreaterOrEqual(v4)) == (ARR_SZ1 / 2));	// GreaterOrEqual method

							// MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    CHECK((v1 < v2) == false);
    CHECK((v1 <= v2) == false);
    CHECK((v1 > v2) == false);
    CHECK((v1 >= v2) == false);
    FloatS1D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v2 = UTL_VOID;
    v1.Resize(10, 20);
    CHECK(v1 == 20);
    v2.Resize(10, 30);
    CHECK(v2 == 30);

    double *ncstart, *ncend;
    const double *cstart, *cend;
    v1.GetPointers(ncstart, ncend);
    CHECK(ncstart != NULL);
    CHECK(ncend != NULL);
    CHECK((ncend - ncstart) == 10);
    if (ncstart != NULL) {
	ncstart[1] = 19;
	CHECK(v1[0] == 20);
	CHECK(v1[1] == 19);
	CHECK(v1[2] == 20);
    }
    const FloatS1D cv1 = v1;
    cv1.GetPointers(cstart, cend);
    CHECK(ncstart != NULL);
    CHECK(ncend != NULL);
    CHECK((ncend - ncstart) == 10);
}

// ***************************************************************************** 

TEST(FloatMTests)
{
    FloatM v1;
    v1 = 10;
    CHECK(v1 == 10);					// operator == double
    CHECK(v1 != 9);					// operator != double
    CHECK(v1 < 11);					// operator less than double
    CHECK(v1 > 9);					// operator greater than double
    CHECK(v1 <= 11);					// operator <= double
    CHECK(v1 <= 10);					// operator <= double
    CHECK(v1 >= 9);					// operator <= double
    CHECK(v1 >= 10);					// operator <= double

    FloatM v2(20);					// double constructor
    CHECK(v2 == 20);
    CHECK(v2 != v1);					// operator != FloatM
    CHECK(v2 > v1);					// operator > FloatM
    CHECK(v2 >= v1);					// operator >= FloatM
    CHECK(v1 < v2);					// operator < FloatM
    CHECK(v1 <= v2);					// operator <= FloatM
    v1 = v2;						// operator = FloatM
    CHECK(v2 == v1);					// operator == FloatM
    CHECK(v2 <= v1);					// operator <= FloatM
    CHECK(v2 >= v1);					// operator >= FloatM
    v1 = v2 + 3;					// operator + double
    CHECK(v1 == 23);
    v1 += 7;						// operator += double
    CHECK(v1 == 30);
    v1 = v2 - 3;					// operator - double
    CHECK(v1 == 17);
    v1 -= 7;						// operator -= double
    CHECK(v1 == 10);
    v1 = v2 * 2;					// operator * double
    CHECK(v1 == 40);
    v1 *= 5;						// operator *= double
    CHECK(v1 == 200);
    v1 = v2 / 2;					// operator / double
    CHECK(v1 == 10);
    v1 /= 5;						// operator /= double
    CHECK(v1 == 2);
    FloatM v3(7);
    FloatM v4(3);
    FloatM v5(2);
    FloatM v6(5);
    FloatM v7(8);
    v1 = v2 + v4;					// operator + FloatM
    CHECK(v1 == 23);
    v1 += v3;						// operator += FloatM
    CHECK(v1 == 30);
    v1 = v2 - v4;					// operator - FloatM
    CHECK(v1 == 17);
    v1 -= v3;						// operator -= FloatM
    CHECK(v1 == 10);
    v1 = v2 * v5;					// operator * FloatM
    CHECK(v1 == 40);
    v1 *= v6;						// operator *= FloatM
    CHECK(v1 == 200);
    v1 = v2 / v5;					// operator / FloatM
    CHECK(v1 == 10);
    v1 /= v6;						// operator /= FloatM
    CHECK(v1 == 2);
    IntM iv1(v1);
    CHECK(iv1 == 2);

    v1 = 10;
    SiteIter si1;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        CHECK((int)v1[*si1] == 10);                     // operator []
    CHECK(v1 == 10);                                    // operator == double (all equal)
    CHECK(v1 == FloatS(10));                            // operator == FloatS (all equal)
    CHECK(v1 != 11);                                    // operator != double (all equal)
    CHECK(v1 != FloatS(11));                            // operator != FloatS (all equal)
    CHECK(v1.AnyEqual(10));                             // AnyEqual method
    CHECK(v1.AnyEqual(9) == false);                     // AnyEqual method
    v1[SITE_3] = 11;                                    // site assignment
    CHECK((v1 == 10) == false);                         // operator == double (all equal)
    CHECK((v1 != 10) == true);                          // operator != double (any not equal)
    CHECK(v1 != 9);                                     // operator != double (all equal)
    CHECK(v1.AnyEqual(10));                             // AnyEqual method
    CHECK(v1.AnyEqual(11));                             // AnyEqual method
    v1[SITE_2] = 9;                                     // site assignment
    CHECK((v1 != 9) == true);                           // operator != double (any not equal)
    CHECK((v1 > 8));                                    // operator > double (all equal)
    CHECK((v1 > FloatS(8)));                            // operator > FloatS (all equal)
    CHECK((v1 > 9) == false);                           // operator > double (all equal)
    CHECK((v1 > FloatS(9)) == false);                   // operator > FloatS (all equal)
    CHECK((v1 >= 9));                                   // operator >= double (all equal)
    CHECK((v1 >= FloatS(9)));                           // operator >= FloatS (all equal)
    CHECK((v1 >= 10) == false);                         // operator >= double (all equal)
    CHECK((v1 >= FloatS(10)) == false);                 // operator >= FloatS (all equal)
    CHECK((v1 < 12));                                   // operator < double (all equal)
    CHECK((v1 < FloatS(12)));                           // operator < FloatS (all equal)
    CHECK((v1 < 11) == false);                          // operator < double (all equal)
    CHECK((v1 < FloatS(11)) == false);                  // operator < FloatS (all equal)
    CHECK((v1 <= 11));                                  // operator <= double (all equal)
    CHECK((v1 <= FloatS(11)));                          // operator <= FloatS (all equal)
    CHECK((v1 <= 10) == false);                         // operator <= double (all equal)
    CHECK((v1 <= FloatS(10)) == false);                 // operator <= FloatS (all equal)

    CHECK(v1[SITE_1] == 10);                            // check values
    CHECK(v1[SITE_2] == 9);                             // check values
    CHECK(v1[SITE_3] == 11);                            // check values
    CHECK(v1[SITE_4] == 10);                            // check values
    v2 = v1;                                       	// operator = FloatM
    CHECK(v2[SITE_1] == 10);                            // check values
    CHECK(v2[SITE_2] == 9);                             // check values
    CHECK(v2[SITE_3] == 11);                            // check values
    CHECK(v2[SITE_4] == 10);                            // check values
    v3 = 18;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        CHECK(v3[*si1] == 18);                          // operator []
    
    CHECK((v1 == v2));                                  // operator == FloatM (all equal)
    CHECK((v1 <= v2));                                  // operator <= FloatM (all equal)
    CHECK((v1 >= v2));                                  // operator >= FloatM (all equal)
    ++v2;                                               // operator post increment
    CHECK((v1 < v2));                                   // operator < FloatM (all equal)
    CHECK((v1 <= v2));                                  // operator <= FloatM (all equal)
    CHECK((v2 > v1));                                   // operator > FloatM (all equal)
    CHECK((v2 >= v1));                                  // operator >= FloatM (all equal)
    --v2;                                               // operator post decrement
    CHECK((v1 == v2));                                  // operator == FloatM (all equal)
    CHECK((v1 <= v2));                                  // operator <= FloatM (all equal)
    CHECK((v1 >= v2));                                  // operator >= FloatM (all equal)
    --v2;                                               // operator post decrement
    CHECK((v2 < v1));                                   // operator < FloatM (all equal)
    CHECK((v2 <= v1));                                  // operator <= FloatM (all equal)
    CHECK((v1 > v2));                                   // operator > FloatM (all equal)
    CHECK((v1 >= v2));                                  // operator >= FloatM (all equal)


    v3 = 18;
    AnyAllStruct res;
    TestMSVals(res, v3, 18);
    CHECK((v3 == 18) == res.alleq);
    CHECK((v3.AnyEqual(18)) == res.anyeq);
    CHECK((v3 != 18) == res.anyneq);
    CHECK((v3.AllNotEqual(18)) == res.allneq);
    CHECK((v3 < 18) == res.alll);
    CHECK((v3.AnyLess(18)) == res.anyl);
    CHECK((v3 <= 18) == res.allle);
    CHECK((v3.AnyLessOrEqual(18)) == res.anyle);
    CHECK((v3 > 18) == res.allg);
    CHECK((v3.AnyGreater(18)) == res.anyg);
    CHECK((v3 >= 18) == res.allge);
    CHECK((v3.AnyGreaterOrEqual(18)) == res.anyge);
    TestMSVals(res, v3, 17);
    CHECK((v3 == 17) == res.alleq);
    CHECK((v3.AnyEqual(17)) == res.anyeq);
    CHECK((v3 != 17) == res.anyneq);
    CHECK((v3.AllNotEqual(17)) == res.allneq);
    CHECK((v3 < 17) == res.alll);
    CHECK((v3.AnyLess(17)) == res.anyl);
    CHECK((v3 <= 17) == res.allle);
    CHECK((v3.AnyLessOrEqual(17)) == res.anyle);
    CHECK((v3 > 17) == res.allg);
    CHECK((v3.AnyGreater(17)) == res.anyg);
    CHECK((v3 >= 17) == res.allge);
    CHECK((v3.AnyGreaterOrEqual(17)) == res.anyge);
    TestMSVals(res, v3, 19);
    CHECK((v3 == 19) == res.alleq);
    CHECK((v3.AnyEqual(19)) == res.anyeq);
    CHECK((v3 != 19) == res.anyneq);
    CHECK((v3.AllNotEqual(19)) == res.allneq);
    CHECK((v3 < 19) == res.alll);
    CHECK((v3.AnyLess(19)) == res.anyl);
    CHECK((v3 <= 19) == res.allle);
    CHECK((v3.AnyLessOrEqual(19)) == res.anyle);
    CHECK((v3 > 19) == res.allg);
    CHECK((v3.AnyGreater(19)) == res.anyg);
    CHECK((v3 >= 19) == res.allge);
    CHECK((v3.AnyGreaterOrEqual(19)) == res.anyge);

    v1 = 10;
    ++v1[SITE_3];
    --v1[SITE_2];
    BoolM b1(v1.Equal(10));                            // Equal method
    CHECK(b1[SITE_1] == true);
    CHECK(b1[SITE_2] == false);
    CHECK(b1[SITE_3] == false);
    CHECK(b1[SITE_4] == true);
    b1 = v1.NotEqual(10);                               // NotEqual method
    CHECK(b1[SITE_1] == false);
    CHECK(b1[SITE_2] == true);
    CHECK(b1[SITE_3] == true);
    CHECK(b1[SITE_4] == false);
    b1 = v1.Less(11);                                   // Less method
    CHECK(b1[SITE_1] == true);
    CHECK(b1[SITE_2] == true);
    CHECK(b1[SITE_3] == false);
    CHECK(b1[SITE_4] == true);
    b1 = v1.LessOrEqual(10);                            // LessOrEqual method
    CHECK(b1[SITE_1] == true);
    CHECK(b1[SITE_2] == true);
    CHECK(b1[SITE_3] == false);
    CHECK(b1[SITE_4] == true);
    b1 = v1.Greater(9);                                 // Greater method
    CHECK(b1[SITE_1] == true);
    CHECK(b1[SITE_2] == false);
    CHECK(b1[SITE_3] == true);
    CHECK(b1[SITE_4] == true);
    b1 = v1.GreaterOrEqual(10);                         // GreaterOrEqual method
    CHECK(b1[SITE_1] == true);
    CHECK(b1[SITE_2] == false);
    CHECK(b1[SITE_3] == true);
    CHECK(b1[SITE_4] == true);

    v1 = 5.12345678987654321;
    v1.SetPrecision(12);				// SetPrecision
    StringS s1 = v1.GetText();
    CHECK(s1.Length() == ((13 * 4) + 6));		// extra for decimal point, four sites, three ", "
    v1.SetUnits("V");					// SetUnits
    s1 = v1.GetText();
    CHECK((int)(s1.Find("V")) > 0);
    v1.SetUnitRange(1e-3);				// SetUnitRange
    s1 = v1.GetText();
    CHECK((int)(s1.Find("mV")) > 0);

    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    CHECK((v1 < v2) == false);
    CHECK((v1 <= v2) == false);
    CHECK((v1 > v2) == false);
    CHECK((v1 >= v2) == false);
    FloatM vv(UTL_VOID);
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);
}

// ***************************************************************************** 

TEST(FloatSLTests)
{
    FloatSL v1(10);					// initialization constructor
    CHECK(v1.GetSize() == 10);
    FloatSL v2(10, 23);					// initialization constructor
    CHECK(v2.GetSize() == 10);
    int ii = 0;
    for (int ii = 0; ii < 10; ii++)
	CHECK(v2[ii] == 23);				// operator index read
    CHECK(v2 == 23);                                    // operator == double
    CHECK((v2 == 22) == false);                         // operator == double
    CHECK(v2 < 24);                                     // operator < double
    CHECK((v2 < 22) == false);                          // operator < double
    CHECK(v2 <= 24);                                    // operator <= double
    CHECK(v2 <= 23);                                    // operator <= double
    CHECK((v2 <= 22) == false);                         // operator <= double
    CHECK(v2 > 22);                                     // operator > double
    CHECK((v2 > 24) == false);                          // operator > double
    CHECK(v2 >= 22);                                    // operator >= double
    CHECK(v2 >= 23);                                    // operator >= double
    CHECK((v2 >= 24) == false);                         // operator >= double
    for (int ii = 0; ii < 10; ii++)
	v1[ii] = ii;					// operator index write
    for (int ii = 0; ii < 10; ii++)
	CHECK(v1[ii] == ii);
    FloatSL v3 = v1;					// copy constructor
    CHECK(v1 == v3);					// operator == FloatSL
    CHECK(v1 >= v3);					// operator >= FloatSL
    CHECK(v3 <= v1);					// operator <= FloatSL
    for (int ii = 0; ii < 10; ii++)
	CHECK(v3[ii] == ii);
    v1[2] = 20;
    for (int ii = 0; ii < 10; ii++)
	CHECK(v3[ii] == ii);				// test smart copy
    CHECK((v1 == v3) == false);				// operator == FloatSL
    CHECK(v1 != v3);					// operator != FloatSL
    CHECK(v3 < v1);					// operator < FloatSL
    CHECK(v3 <= v1);					// operator <= FloatSL
    CHECK(v1 > v3);					// operator > FloatSL
    CHECK(v1 >= v3);					// operator >= FloatSL
    v1[2] = 2;
    CHECK(v1 == v3);					// operator == FloatSL

    v2 = 44;						// operator = int
    CHECK(v2.GetSize() == 1);
    v2 += 45;						// operator += int
    CHECK(v2.GetSize() == 2);
    CHECK(v2[0] == 44);
    CHECK(v2[1] == 45);
    CHECK(v2.Empty() == false);				// Empty method
    v2.PushFront(43);					// PushFront method
    CHECK(v2.GetSize() == 3);
    CHECK(v2[0] == 43);
    CHECK(v2[1] == 44);
    CHECK(v2[2] == 45);
    CHECK(v2.PopBack() == 45);				// PopBack method
    CHECK(v2.GetSize() == 2);
    CHECK(v2.PopFront() == 43);				// PopFront method
    CHECK(v2.GetSize() == 1);
    CHECK(v2.Front() == 44);				// Front method
    CHECK(v2.Back() == 44);				// Back method
    v2 -= 44;						// operator -= int
    CHECK(v2.Empty());					// Empty method
    v2 += v1;						// operator += FloatSL
    CHECK(v1 == v2);
    v2 -= v1;						// operator -= FloatSL
    CHECK(v2.Empty());					// Empty method
    v2 = 22;
    v2.PushBack(23);					// PushBack int method
    CHECK(v2.GetSize() == 2);
    CHECK(v2[0] == 22);
    CHECK(v2[1] == 23);
    v2.PushBack(v1);					// PushBack int method
    CHECK(v2.GetSize() == 12);
    v3 = v1[5];
    v3 += v1[6];
    v2 -= v3;
    CHECK(v2.GetSize() == 10); 
    FloatSLIter it1;
    int cnt = 0;
    for (it1 = v3.Begin(); !it1.End(); ++it1)		// Begin and End methods, iterator operator ++
	CHECK(*it1 == v3[cnt++]);
    CHECK(cnt == v3.GetSize());
    cnt = 0;
    for (FloatSLIter it2 = v2.Begin(); !it2.End(); it2 += 2)	// Begin and End methods, iterator operator +=
	CHECK(*it2 == v2[cnt++ * 2]);
    cnt = 0;
    for (it1 = v3.RBegin(); !it1.REnd(); --it1)		// RBegin and End methods, iterator operator --
	CHECK(*it1 == v3[v3.GetSize() - 1 - cnt++]);
    CHECK(cnt == v3.GetSize());
    cnt = 0;
    for (it1 = v2.RBegin(); !it1.REnd(); it1 -= 2)	// RBegin and End methods, iterator operator -=
	CHECK(*it1 == v2[v2.GetSize() - 1 - (cnt++ * 2)]);
    v3.Erase();
    CHECK(v3.GetSize() == 0);
    CHECK(v3.Empty());
    for (it1 = v3.Begin(); !it1.End(); ++it1)
	CHECK(false);

    for (ii = 0; ii < 10; ii++)
	v3 += ii;
    cnt = 0;
    double sum = 0;
    for (it1 = v3.Begin(); !it1.End(); ++it1) {
	for (FloatSLIter it3 = it1; !it3.End(); ++it3) {	// nested iterators
	    cnt++;
	    sum += *it3;
	}
    }
    CHECK(cnt == 55);
    CHECK(sum == 330);

    CHECK(v3.Find(3) == 3);
    CHECK(v3.Find(8) == 8);
    CHECK(v3.RFind(2) == 2);
    CHECK(v3.RFind(7) == 7);
    CHECK(v3.Count(8) == 1);
    v3 += 3;
    v3 += 5;
    v3 += 8;
    CHECK(v3.Find(3, 4) == 10);
    CHECK(v3.RFind(8) == 12);
    CHECK(v3.RFind(8, 11) == 8);
    CHECK(v3.Count(3) == 2);

    v1.Erase();
    v2.Erase();
    v3.Erase();
    FloatSL v4;
    for (ii = 0; ii < 10; ii++) {
	v1 += (9 - ii);
	v2 += (9 - ii);
	v3 += (9 - ii);
	v4 += (9 - ii);
    }
    for (ii = 0; ii < 10; ii++) {
	v1 += (ii + 5);
	v2 += (ii + 5);
	v3 += (ii + 5);
	v4 += (ii + 5);
    }
    v1.AscendingSort(false);
    CHECK(v1.GetSize() == 20);
    for (ii = 1; ii < v1.GetSize(); ii++)
	CHECK(v1[ii] >= v1[ii - 1]);
    v2.AscendingSort(true);
    CHECK(v2.GetSize() == 15);
    for (ii = 1; ii < v2.GetSize(); ii++)
	CHECK(v2[ii] > v2[ii - 1]);
    v3.DescendingSort(false);
    CHECK(v3.GetSize() == 20);
    for (ii = 1; ii < v3.GetSize(); ii++)
	CHECK(v3[ii] <= v3[ii - 1]);
    v4.DescendingSort(true);
    CHECK(v4.GetSize() == 15);
    for (ii = 1; ii < v4.GetSize(); ii++)
	CHECK(v4[ii] < v4[ii - 1]);

    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    CHECK((v1 < v2) == false);
    CHECK((v1 <= v2) == false);
    CHECK((v1 > v2) == false);
    CHECK((v1 >= v2) == false);
    FloatSL vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);
}

// ***************************************************************************** 

TEST(FloatMLTests)
{
    FloatML v1(10);					// initialization constructor
    CHECK(v1.GetSize() == 10);
    FloatML v2(10, 23);					// initialization constructor
    CHECK(v2.GetSize() == 10);
    int ii = 0;
    SiteIter si1;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (ii = 0; ii < 10; ii++)
	    CHECK(v2[*si1][ii] == 23);			// operator site index
    for (ii = 0; ii < 10; ii++)
	CHECK(v2[ii] == 23);				// operator index for read
    FloatSL comp1(10, 23);
    CHECK(v2 == 23);					// operator == int
    CHECK((v2 == 22) == false);				// operator == int
    CHECK(v2 == comp1);					// operator == FloatSL
    CHECK(v2 < 24);					// operator < int
    CHECK((v2 < comp1) == false);			// operator < FloatSL
    CHECK((v2 < 22) == false);				// operator < int
    CHECK(v2 <= 24);					// operator <= int
    CHECK(v2 <= 23);					// operator <= int
    CHECK(v2 <= comp1);					// operator <= FloatSL
    CHECK((v2 <= 22) == false);				// operator <= int
    CHECK(v2 > 22);					// operator > int
    CHECK((v2 > 24) == false);				// operator > int
    CHECK((v2 > comp1) == false);			// operator > FloatSL
    CHECK(v2 >= 22);					// operator >= int
    CHECK(v2 >= 23);					// operator >= int
    CHECK(v2 >= comp1);					// operator >= FloatSL
    CHECK((v2 >= 24) == false);				// operator >= int
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (ii = 0; ii < 10; ii++)
	    v1[*si1][ii] = ii;				// operator index write
    CHECK(v1 == v1[SITE_1]);				// operator == FloatSL
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (ii = 0; ii < 10; ii++)
	    CHECK(v1[*si1][ii] == ii);
    FloatML v3 = v1;					// copy constructor
    CHECK(v1 == v3);					// operator == FloatML
    CHECK(v1 >= v3);					// operator >= FloatML
    CHECK(v3 <= v1);					// operator <= FloatML
    for (ii = 0; ii < 10; ii++)
	CHECK(v3[ii] == ii);
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	v1[*si1][2] = 20;
    for (ii = 0; ii < 10; ii++)
	CHECK(v3[ii] == ii);				// test smart copy
    CHECK((v1 == v3) == false);				// operator == FloatML
    CHECK(v1 != v3);					// operator != FloatML
    CHECK(v3 < v1);					// operator < FloatML
    CHECK(v3 <= v1);					// operator <= FloatML
    CHECK(v1 > v3);					// operator > FloatML
    CHECK(v1 >= v3);					// operator >= FloatML
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	v1[*si1][2] = 2;
    CHECK(v1 == v3);					// operator == FloatML

    v2 = 44;						// operator = int
    CHECK(v2.GetSize() == 1);
    v2 += 45;						// operator += int
    CHECK(v2.GetSize() == 2);
    CHECK(v2[0] == 44);
    CHECK(v2[1] == 45);
    CHECK(v2.Empty() == false);				// Empty method
    v2.PushFront(43);					// PushFront method
    CHECK(v2.GetSize() == 3);
    CHECK(v2[0] == 43);
    CHECK(v2[1] == 44);
    CHECK(v2[2] == 45);
    CHECK(v2.PopBack() == 45);				// PopBack method
    CHECK(v2.GetSize() == 2);
    CHECK(v2.PopFront() == 43);				// PopFront method
    CHECK(v2.GetSize() == 1);
    CHECK(v2.Front() == 44);				// Front method
    CHECK(v2.Back() == 44);				// Back method
    v2 -= 44;						// operator -= int
    CHECK(v2.Empty() == true);				// Empty method
    v2 += v1;						// operator += FloatML
    CHECK(v1 == v2);
    v2 -= v1;						// operator -= FloatML
    CHECK(v2.Empty() == true);				// Empty method
    v2 = 22;
    v2.PushBack(23);					// PushBack int method
    CHECK(v2.GetSize() == 2);
    CHECK(v2[0] == 22);
    CHECK(v2[1] == 23);
    v2.PushBack(v1);					// PushBack int method
    CHECK(v2.GetSize() == 12);
    v3 = v1[5];
    v3 += v1[6];
    v2 -= v3;
    CHECK(v2.GetSize() == 10); 
    FloatSLIter it1;
    IntM vsize(v3.GetSize());
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1) {
    	int cnt = 0;
    	for (it1 = v3[*si1].Begin(); !it1.End(); ++it1)		// Begin and End methods, iterator operator ++
	    CHECK(*it1 == v3[*si1][cnt++]);
    	CHECK(cnt == vsize[*si1]);
    }
    //int cnt = 0;
    v3.Erase();
    CHECK(v3.GetSize() == 0);
    CHECK(v3.Empty() == true);
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (it1 = v3[*si1].Begin(); !it1.End(); ++it1)
	    CHECK(false);

    for (ii = 0; ii < 10; ii++)
	v3 += ii;
    //cnt = 0;

    CHECK(v3.Find(3) == 3);
    CHECK(v3.Find(8) == 8);
    CHECK(v3.RFind(2) == 2);
    CHECK(v3.RFind(7) == 7);
    CHECK(v3.Count(8) == 1);
    v3 += 3;
    v3 += 5;
    v3 += 8;
    CHECK(v3.Find(3, 4) == 10);
    CHECK(v3.RFind(8) == 12);
    CHECK(v3.RFind(8, 11) == 8);
    CHECK(v3.Count(3) == 2);

    v1.Erase();
    v2.Erase();
    v3.Erase();
    FloatML v4;
    for (ii = 0; ii < 10; ii++) {
	v1 += (9 - ii);
	v2 += (9 - ii);
	v3 += (9 - ii);
	v4 += (9 - ii);
    }
    for (ii = 0; ii < 10; ii++) {
	v1 += (ii + 5);
	v2 += (ii + 5);
	v3 += (ii + 5);
	v4 += (ii + 5);
    }
    v1.AscendingSort(false);
    CHECK(v1.GetSize() == 20);
    int ssize = v1.GetSize()[SITE_1];
    for (ii = 1; ii < ssize; ii++)
	CHECK(v1[ii] >= v1[ii - 1]);
    v2.AscendingSort(true);
    CHECK(v2.GetSize() == 15);
    ssize = v2.GetSize()[SITE_1];
    for (ii = 1; ii < ssize; ii++)
	CHECK(v2[ii] > v2[ii - 1]);
    v3.DescendingSort(false);
    CHECK(v3.GetSize() == 20);
    ssize = v3.GetSize()[SITE_1];
    for (ii = 1; ii < ssize; ii++)
	CHECK(v3[ii] <= v3[ii - 1]);
    v4.DescendingSort(true);
    CHECK(v4.GetSize() == 15);
    ssize = v4.GetSize()[SITE_1];
    for (ii = 1; ii < ssize; ii++)
	CHECK(v4[ii] < v4[ii - 1]);

    v1.Erase();
    v2.Erase();
    v3.Erase();
    v4.Erase();
    comp1.Erase();
    for (ii = 0; ii < 10; ii++)
	comp1 += ii;
    v1 = comp1;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v1[*si1] == comp1);
    v2 = v1;

    AnyAllStruct res;
    CompStruct res2;
    TestMMVals(res, v2, v1);
    TestMMVals(res2, v2, v1);
    CHECK((v2 == v1) == res.alleq);
    CHECK((v2.AnyEqual(v1)) == res.anyeq);
    CHECK((v2 != v1) == res.anyneq);
    CHECK((v2.AllNotEqual(v1)) == res.allneq);
    CHECK((v2 < v1) == res.alll);
    CHECK((v2.AnyLess(v1)) == res.anyl);
    CHECK((v2 <= v1) == res.allle);
    CHECK((v2.AnyLessOrEqual(v1)) == res.anyle);
    CHECK((v2 > v1) == res.allg);
    CHECK((v2.AnyGreater(v1)) == res.anyg);
    CHECK((v2 >= v1) == res.allge);
    CHECK((v2.AnyGreaterOrEqual(v1)) == res.anyge);
    v2[SITE_2] += 11;
    CHECK(v1.GetSize() == 10);
    CHECK((v1 == v2) == false);
    CHECK((v2.GetSize() == 10) == false);
    TestMMVals(res, v2, v1);
    TestMMVals(res2, v2, v1);
    CHECK((v2 == v1) == res.alleq);
    CHECK((v2.AnyEqual(v1)) == res.anyeq);
    CHECK((v2 != v1) == res.anyneq);
    CHECK((v2.AllNotEqual(v1)) == res.allneq);
    CHECK((v2 < v1) == res.alll);
    CHECK((v2.AnyLess(v1)) == res.anyl);
    CHECK((v2 <= v1) == res.allle);
    CHECK((v2.AnyLessOrEqual(v1)) == res.anyle);
    CHECK((v2 > v1) == res.allg);
    CHECK((v2.AnyGreater(v1)) == res.anyg);
    CHECK((v2 >= v1) == res.allge);
    CHECK((v2.AnyGreaterOrEqual(v1)) == res.anyge);

    TestMSVals(res, v2, comp1);
    TestMSVals(res2, v2, comp1);
    CHECK((v2 == comp1) == res.alleq);
    CHECK((v2.AnyEqual(comp1)) == res.anyeq);
    CHECK((v2 != comp1) == res.anyneq);
    CHECK((v2.AllNotEqual(comp1)) == res.allneq);
    CHECK((v2 < comp1) == res.alll);
    CHECK((v2.AnyLess(comp1)) == res.anyl);
    CHECK((v2 <= comp1) == res.allle);
    CHECK((v2.AnyLessOrEqual(comp1)) == res.anyle);
    CHECK((v2 > comp1) == res.allg);
    CHECK((v2.AnyGreater(comp1)) == res.anyg);
    CHECK((v2 >= comp1) == res.allge);
    CHECK((v2.AnyGreaterOrEqual(comp1)) == res.anyge);
    CHECK(v2.Equal(comp1) == res2.eq);
    CHECK(v2.NotEqual(comp1) == res2.neq);
    CHECK(v2.Less(comp1) == res2.lt);
    CHECK(v2.LessOrEqual(comp1) == res2.ltoeq);
    CHECK(v2.Greater(comp1) == res2.gt);
    CHECK(v2.GreaterOrEqual(comp1) == res2.gtoeq);
    comp1 += 11;
    TestMSVals(res, v2, comp1);
    TestMSVals(res2, v2, comp1);
    CHECK((v2 == comp1) == res.alleq);
    CHECK((v2.AnyEqual(comp1)) == res.anyeq);
    CHECK((v2 != comp1) == res.anyneq);
    CHECK((v2.AllNotEqual(comp1)) == res.allneq);
    CHECK((v2 < comp1) == res.alll);
    CHECK((v2.AnyLess(comp1)) == res.anyl);
    CHECK((v2 <= comp1) == res.allle);
    CHECK((v2.AnyLessOrEqual(comp1)) == res.anyle);
    CHECK((v2 > comp1) == res.allg);
    CHECK((v2.AnyGreater(comp1)) == res.anyg);
    CHECK((v2 >= comp1) == res.allge);
    CHECK((v2.AnyGreaterOrEqual(comp1)) == res.anyge);
    CHECK(v2.Equal(comp1) == res2.eq);
    CHECK(v2.NotEqual(comp1) == res2.neq);
    CHECK(v2.Less(comp1) == res2.lt);
    CHECK(v2.LessOrEqual(comp1) == res2.ltoeq);
    CHECK(v2.Greater(comp1) == res2.gt);
    CHECK(v2.GreaterOrEqual(comp1) == res2.gtoeq);
    comp1 -= 8;
    TestMSVals(res, v2, comp1);
    TestMSVals(res2, v2, comp1);
    CHECK((v2 == comp1) == res.alleq);
    CHECK((v2.AnyEqual(comp1)) == res.anyeq);
    CHECK((v2 != comp1) == res.anyneq);
    CHECK((v2.AllNotEqual(comp1)) == res.allneq);
    CHECK((v2 < comp1) == res.alll);
    CHECK((v2.AnyLess(comp1)) == res.anyl);
    CHECK((v2 <= comp1) == res.allle);
    CHECK((v2.AnyLessOrEqual(comp1)) == res.anyle);
    CHECK((v2 > comp1) == res.allg);
    CHECK((v2.AnyGreater(comp1)) == res.anyg);
    CHECK((v2 >= comp1) == res.allge);
    CHECK((v2.AnyGreaterOrEqual(comp1)) == res.anyge);
    CHECK(v2.Equal(comp1) == res2.eq);
    CHECK(v2.NotEqual(comp1) == res2.neq);
    CHECK(v2.Less(comp1) == res2.lt);
    CHECK(v2.LessOrEqual(comp1) == res2.ltoeq);
    CHECK(v2.Greater(comp1) == res2.gt);
    CHECK(v2.GreaterOrEqual(comp1) == res2.gtoeq);

    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    CHECK((v1 < v2) == false);
    CHECK((v1 <= v2) == false);
    CHECK((v1 > v2) == false);
    CHECK((v1 >= v2) == false);
    FloatML vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);
}

// ***************************************************************************** 

FloatS gs = 23;
FloatM gm(27);
FloatS1D gs1d(ARR_SZ1, 29);
FloatM1D gm1d(ARR_SZ1, 31);
FloatSL gsl(ARR_SZ1, 33);
FloatML gml(ARR_SZ1, 37);

TEST(GlobalVarTest)
{
    CHECK(gs == 23);
    CHECK(gm == 27);
    CHECK(gs1d.GetSize() == ARR_SZ1);
    CHECK(gs1d == 29);
    CHECK(gm1d.GetSize() == ARR_SZ1);
    CHECK(gm1d == 31);
    CHECK(gsl.GetSize() == ARR_SZ1);
    CHECK(gsl == 33);
    CHECK(gml.GetSize() == ARR_SZ1);
    CHECK(gml == 37);
}

// ***************************************************************************** 

FloatM1D TestM2DToM1D ()
{
    FloatM2D test1 (1, 2, 15.0);
    double x11M = test1[SITE_1][0][0];
    double x21M = test1[SITE_2][0][1];
    double x12M = test1[SITE_1][0][0];
    double x22M = test1[SITE_2][0][1];
    return test1[0];
}

TEST(M2DToM1DConversion)
{
    FloatM2D test1 (1, 2, 18.0);
    double x11M = test1[SITE_1][0][0];
    double x21M = test1[SITE_2][0][1];
    double x12M = test1[SITE_1][0][0];
    double x22M = test1[SITE_2][0][1];
    FloatM1D test2 = test1[0];
    double xx11M = test2[SITE_1][0];
    double xx12M = test2[SITE_2][0];
    double xx21M = test2[SITE_1][1];
    double xx22M = test2[SITE_2][1];

    FloatM1D test3 = TestM2DToM1D();
    double xxx11M = test3[SITE_1][0];
    double xxx12M = test3[SITE_2][0];
    double xxx21M = test3[SITE_1][1];
    double xxx22M = test3[SITE_2][1];
}

// ***************************************************************************** 
// Helper for testing string length for Float types
// <type>
// length of stream out for 0.123456789 default precision(6)
// length of stream out for 1.23456789 default precision(6)
// length of stream out for 1.23456789 precision(4)
// length of stream out for 0.123456789 precision(4)
template<class TYPE>
void FloatPrecisionTest(TYPE obj, int v1, int v2, int v3, int v4)
{
    IMPORT_UT_CONTEXT();
    stringstream st1;
    obj = 0.123456789;
    st1 << obj;
    CHECK_EQUAL(v1,st1.str().length()); // Expect: 0.123457
    CHECK(st1.str().find("0.123457") != string::npos);

    obj = 1.23456789;
    st1.str("");
    st1 << obj;
    CHECK_EQUAL(v2,st1.str().length()); // Expect: 1.23457
    CHECK(st1.str().find("1.23457") != string::npos);

    obj.SetPrecision(4);
    st1.str("");
    st1 << obj;
    CHECK_EQUAL(v3,st1.str().length()); // Expect: 1.235
    CHECK(st1.str().find("1.235") != string::npos);

    obj.SetPrecision(4);
    obj = 0.123456789;
    st1.str("");
    st1 << obj;
    CHECK_EQUAL(v4,st1.str().length()); // Expect: 0.1235
    CHECK(st1.str().find("0.1235") != string::npos);

    st1.str("");
    obj.SetUnits("V");
    st1 << obj;
    CHECK(st1.str().find("mV") != string::npos); // Range should become m
    
}

// Tests stream output precision for Float types
TEST(FloatPrecisionTest)
{
    FloatPrecisionTest(FloatS(0.0),8,7,5,6);          // 0.123457
    FloatPrecisionTest(FloatM(0.0),38,34,26,30);      // 0.123457, 0.123457, 0.123457, 0.123457
    FloatPrecisionTest(FloatS1D(1,0.0),17,16,14,15);    // S1D[1] = 0.123457
    FloatPrecisionTest(FloatM1D(1,0.0),74,70,62,66);    // S1D[1] = 0.123457, S1D[1] = 0.123457, S1D[1] = 0.123457, S1D[1] = 0.123457
    FloatPrecisionTest(FloatS2D(1,1,0.0),20,19,17,18);  // S2D[1][1] = 0.123457
    FloatPrecisionTest(FloatM2D(1,1,0.0),86,82,74,78);  // S2D[1][1] = 0.123457, S2D[1][1] = 0.123457, S2D[1][1] = 0.123457, S2D[1][1] = 0.123457
}

// ***************************************************************************** 

template<class MTYPE, class STYPE>
void FloatMultisiteSlaveTest()
{
    IMPORT_UT_CONTEXT();
    MTYPE obj1 (1);
    obj1 = 42;
    STYPE obj1s1 = obj1[SITE_1];
    SiteIter si1;

    // Check defaults:
    CHECK_EQUAL(-1,obj1.GetPrecision());
    CHECK_EQUAL(StringS(""),obj1.GetUnits());
    CHECK_EQUAL(0,obj1.GetUnitRange());

    // Test Precision
    obj1s1.SetPrecision(6);
    CHECK_EQUAL(-1,obj1.GetPrecision());
    CHECK_EQUAL(-1,obj1s1.GetPrecision());
    obj1.SetPrecision(2);
    obj1s1.SetPrecision(6);
    CHECK_EQUAL(2,obj1.GetPrecision());
    CHECK_EQUAL(2,obj1s1.GetPrecision());
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        CHECK_EQUAL(2,obj1[*si1].GetPrecision());

    // Test Units
    obj1s1.SetUnits("V");
    CHECK_EQUAL(StringS(""),obj1.GetUnits());
    CHECK_EQUAL(StringS(""),obj1s1.GetUnits());
    obj1.SetUnits("mV");
    obj1s1.SetUnits("uV");
    CHECK_EQUAL(StringS("mV"),obj1.GetUnits());
    CHECK_EQUAL(StringS("mV"),obj1s1.GetUnits());
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        CHECK_EQUAL(StringS("mV"),obj1[*si1].GetUnits());    // GetPrecision()

    // Test Range
    obj1s1.SetUnitRange(1.0);
    CHECK_EQUAL(0,obj1.GetUnitRange());
    CHECK_EQUAL(0,obj1s1.GetUnitRange());
    obj1.SetUnitRange(1e10);
    obj1s1.SetUnitRange(1.0);
    CHECK_EQUAL(1e9,obj1.GetUnitRange());
    CHECK_EQUAL(1e9,obj1s1.GetUnitRange());
}

// Test slave bit behavior for Float types
// SVReportError does not throw under unit tests,
// so test to see that the precision hasn't changed
TEST(FloatSlaveTest)
{
    FloatMultisiteSlaveTest<FloatM,FloatSRef>();
    FloatMultisiteSlaveTest<FloatML,FloatSLRef>();
    FloatMultisiteSlaveTest<FloatM1D,FloatS1DRef>();
    FloatMultisiteSlaveTest<FloatM2D,FloatS2DRef>();
}

TEST(ArrayOfFloat)
{
    BasicVar bv = ArrayOfFloatS();
    
    CHECK_EQUAL(SV_ARRAY_OF, bv.GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, bv.GetConfig());
    
    CHECK_EQUAL(SV_FLOAT, bv.GetArrayType());
    CHECK_EQUAL(SV_SCALAR_S, bv.GetArrayConfig());

    ArrayOfFloatS farr = bv.GetArrayOfFloatS();
    
    CHECK_EQUAL(SV_FLOAT, farr.GetArrayType());
    CHECK_EQUAL(SV_SCALAR_S, farr.GetArrayConfig());
}

// ***************************************************************************** 

#if 0
TEST(SVOffset)
{
    const int ARR_DIM1 = 20;
    const int ARR_DIM2 = 20;

    // S1D
    FloatS1D s1d1(ARR_DIM1);
    for(int ii = 0; ii < ARR_DIM1; ++ii)
        s1d1[ii] = ii;

    for(int ii = 0; ii < ARR_DIM1; ++ii)
        CHECK_CLOSE(ii,s1d1[ii],0.01);

    for(int oi = 0; oi < ARR_DIM1/2; ++oi)
    {
        s1d1.SetOffset(oi);
        CHECK_EQUAL(oi,s1d1.GetOffset());
        for(int ii = 0; ii < ARR_DIM1/2; ++ii)
            CHECK_CLOSE(oi+ii,s1d1[ii],0.01);
    }

    // M1D
    FloatM1D m1d1(ARR_DIM1);
    for(int ii = 0; ii < ARR_DIM1; ++ii)
    {
        m1d1[SITE_1][ii] = ii;
        m1d1[SITE_2][ii] = ii;
        m1d1[SITE_3][ii] = ii;
        m1d1[SITE_4][ii] = ii;
    }

    for(int ii = 0; ii < ARR_DIM1; ++ii)
    {
        CHECK_CLOSE(ii,m1d1[ii],0.01);
        CHECK_CLOSE(ii,m1d1[ii][SITE_1],0.01);
        CHECK_CLOSE(ii,m1d1[ii][SITE_2],0.01);
        CHECK_CLOSE(ii,m1d1[ii][SITE_3],0.01);
        CHECK_CLOSE(ii,m1d1[ii][SITE_4],0.01);
        CHECK_CLOSE(ii,m1d1[SITE_1][ii],0.01);
        CHECK_CLOSE(ii,m1d1[SITE_2][ii],0.01);
        CHECK_CLOSE(ii,m1d1[SITE_3][ii],0.01);
        CHECK_CLOSE(ii,m1d1[SITE_4][ii],0.01);
    }

    for(int oi = 0; oi < ARR_DIM1/2; ++oi)
    {
        m1d1.SetOffset(oi);
        CHECK_EQUAL(oi,m1d1.GetOffset());
        CHECK_EQUAL(oi,m1d1[SITE_1].GetOffset());
        CHECK_EQUAL(oi,m1d1[SITE_2].GetOffset());
        CHECK_EQUAL(oi,m1d1[SITE_3].GetOffset());
        CHECK_EQUAL(oi,m1d1[SITE_4].GetOffset());
        for(int ii = 0; ii < ARR_DIM1/2; ++ii)
        {
            int val = oi + ii;
            CHECK_CLOSE(val,m1d1[ii],0.01);
            CHECK_CLOSE(val,m1d1[ii][SITE_1],0.01);
            CHECK_CLOSE(val,m1d1[ii][SITE_2],0.01);
            CHECK_CLOSE(val,m1d1[ii][SITE_3],0.01);
            CHECK_CLOSE(val,m1d1[ii][SITE_4],0.01);
            CHECK_CLOSE(val,m1d1[SITE_1][ii],0.01);
            CHECK_CLOSE(val,m1d1[SITE_2][ii],0.01);
            CHECK_CLOSE(val,m1d1[SITE_3][ii],0.01);
            CHECK_CLOSE(val,m1d1[SITE_4][ii],0.01);
        }
    }

    m1d1.SetOffset(0);
    m1d1[SITE_1].SetOffset(1);
    m1d1[SITE_2].SetOffset(1);
    m1d1[SITE_3].SetOffset(1);
    m1d1[SITE_4].SetOffset(1);
    CHECK_EQUAL(0,m1d1.GetOffset());
    CHECK_EQUAL(0,m1d1[SITE_1].GetOffset());
    CHECK_EQUAL(0,m1d1[SITE_2].GetOffset());
    CHECK_EQUAL(0,m1d1[SITE_3].GetOffset());
    CHECK_EQUAL(0,m1d1[SITE_4].GetOffset());

    // S2D
    FloatS2D s2d1(ARR_DIM1, ARR_DIM2);
    for(int xx = 0; xx < ARR_DIM1; ++xx)
        for(int yy = 0; yy < ARR_DIM2; ++yy)
            s2d1[xx][yy] = xx;

    for(int xx = 0; xx < ARR_DIM1; ++xx)
    {
        CHECK_CLOSE(xx,s2d1[xx],0.01);
        for(int yy = 0; yy < ARR_DIM2; ++yy)
            CHECK_CLOSE(xx,s2d1[xx][yy],0.01);
    }

    for(int oi = 0; oi < ARR_DIM1/2; ++oi)
    {
        s2d1.SetOffset(oi);
        CHECK_EQUAL(oi,s2d1.GetOffset());
        for(int xx = 0; xx < ARR_DIM1/2; ++xx)
        {
            int val = oi + xx;
            CHECK_CLOSE(val,s2d1[xx],0.01);
            for(int yy = 0; yy < ARR_DIM2; ++yy)
                CHECK_CLOSE(val,s2d1[xx][yy],0.01);
        }
    }

    s2d1.SetOffset(0);
    s2d1[0].SetOffset(1);
    CHECK_EQUAL(0,s2d1.GetOffset());
    CHECK_EQUAL(0,s2d1[0].GetOffset());

    for(int xx = 0; xx < ARR_DIM1; ++xx)
        for(int yy = 0; yy < ARR_DIM2; ++yy)
            s2d1[xx][yy] = xx * 100 + yy;

    s2d1.SetOffset(1,1);
    CHECK_EQUAL(0,s2d1.GetOffset());
    CHECK_EQUAL(1,s2d1[0].GetOffset());

    for(int oi = 0; oi < ARR_DIM1/2; ++oi)
    {
        s2d1.SetOffset(1, oi);
        CHECK_EQUAL(oi,s2d1.GetOffset(1));
        for(int xx = 0; xx < ARR_DIM1; ++xx)
        {
            double val = xx * 100 + oi;
            CHECK_EQUAL(oi,s2d1[xx].GetOffset());
            for(int yy = 0; yy < ARR_DIM2/2; ++yy)
                CHECK_CLOSE(val + yy,s2d1[xx][yy],0.01);
        }
    }

    // M2D
    FloatM2D m2d1(ARR_DIM1, ARR_DIM2);
    for(int xx = 0; xx < ARR_DIM1; ++xx)
        for(int yy = 0; yy < ARR_DIM2; ++yy)
        {
            m2d1[SITE_1][xx][yy] = xx;
            m2d1[SITE_2][xx][yy] = xx;
            m2d1[SITE_3][xx][yy] = xx;
            m2d1[SITE_4][xx][yy] = xx;
        }

    for(int xx = 0; xx < ARR_DIM1; ++xx)
    {
        CHECK_CLOSE(xx,m2d1[xx],0.01);
        CHECK_CLOSE(xx,m2d1[xx],0.01);
        CHECK_CLOSE(xx,m2d1[xx][SITE_1],0.01);
        CHECK_CLOSE(xx,m2d1[xx][SITE_2],0.01);
        CHECK_CLOSE(xx,m2d1[xx][SITE_3],0.01);
        CHECK_CLOSE(xx,m2d1[xx][SITE_4],0.01);
        CHECK_CLOSE(xx,m2d1[SITE_1][xx],0.01);
        CHECK_CLOSE(xx,m2d1[SITE_2][xx],0.01);
        CHECK_CLOSE(xx,m2d1[SITE_3][xx],0.01);
        CHECK_CLOSE(xx,m2d1[SITE_4][xx],0.01);
        for(int yy = 0; yy < ARR_DIM2; ++yy)
        {
            CHECK_CLOSE(xx,m2d1[xx][yy],0.01);
            CHECK_CLOSE(xx,m2d1[SITE_1][xx][yy],0.01);
            CHECK_CLOSE(xx,m2d1[SITE_2][xx][yy],0.01);
            CHECK_CLOSE(xx,m2d1[SITE_3][xx][yy],0.01);
            CHECK_CLOSE(xx,m2d1[SITE_4][xx][yy],0.01);
            CHECK_CLOSE(xx,m2d1[xx][yy][SITE_1],0.01);
            CHECK_CLOSE(xx,m2d1[xx][yy][SITE_2],0.01);
            CHECK_CLOSE(xx,m2d1[xx][yy][SITE_3],0.01);
            CHECK_CLOSE(xx,m2d1[xx][yy][SITE_4],0.01);
            CHECK_CLOSE(xx,m2d1[xx][SITE_1][yy],0.01);
            CHECK_CLOSE(xx,m2d1[xx][SITE_2][yy],0.01);
            CHECK_CLOSE(xx,m2d1[xx][SITE_3][yy],0.01);
            CHECK_CLOSE(xx,m2d1[xx][SITE_4][yy],0.01);
        }
    }

    for(int oi = 0; oi < ARR_DIM1/2; ++oi)
    {
        m2d1.SetOffset(oi);
        CHECK_EQUAL(oi,m2d1.GetOffset());
        CHECK_EQUAL(oi,m2d1[SITE_1].GetOffset());
        CHECK_EQUAL(oi,m2d1[SITE_2].GetOffset());
        CHECK_EQUAL(oi,m2d1[SITE_3].GetOffset());
        CHECK_EQUAL(oi,m2d1[SITE_4].GetOffset());
        for(int xx = 0; xx < ARR_DIM1/2; ++xx)
        {
            int val = oi + xx;
            CHECK_CLOSE(val,m2d1[xx],0.01);
            CHECK_CLOSE(val,m2d1[xx][SITE_1],0.01);
            CHECK_CLOSE(val,m2d1[xx][SITE_2],0.01);
            CHECK_CLOSE(val,m2d1[xx][SITE_3],0.01);
            CHECK_CLOSE(val,m2d1[xx][SITE_4],0.01);
            CHECK_CLOSE(val,m2d1[SITE_1][xx],0.01);
            CHECK_CLOSE(val,m2d1[SITE_2][xx],0.01);
            CHECK_CLOSE(val,m2d1[SITE_3][xx],0.01);
            CHECK_CLOSE(val,m2d1[SITE_4][xx],0.01);
            for(int yy = 0; yy < ARR_DIM2; ++yy)
            {
                CHECK_CLOSE(val,m2d1[xx][yy],0.01);
                CHECK_CLOSE(val,m2d1[SITE_1][xx][yy],0.01);
                CHECK_CLOSE(val,m2d1[SITE_2][xx][yy],0.01);
                CHECK_CLOSE(val,m2d1[SITE_3][xx][yy],0.01);
                CHECK_CLOSE(val,m2d1[SITE_4][xx][yy],0.01);
                CHECK_CLOSE(val,m2d1[xx][yy][SITE_1],0.01);
                CHECK_CLOSE(val,m2d1[xx][yy][SITE_2],0.01);
                CHECK_CLOSE(val,m2d1[xx][yy][SITE_3],0.01);
                CHECK_CLOSE(val,m2d1[xx][yy][SITE_4],0.01);
                CHECK_CLOSE(val,m2d1[xx][SITE_1][yy],0.01);
                CHECK_CLOSE(val,m2d1[xx][SITE_2][yy],0.01);
                CHECK_CLOSE(val,m2d1[xx][SITE_3][yy],0.01);
                CHECK_CLOSE(val,m2d1[xx][SITE_4][yy],0.01);
            }
        }
    }

    m2d1.SetOffset(0);
    m2d1[SITE_1].SetOffset(1);
    m2d1[SITE_2].SetOffset(1);
    m2d1[SITE_3][0].SetOffset(1);
    m2d1[SITE_4][0].SetOffset(1);
    CHECK_EQUAL(0,m2d1.GetOffset());
    CHECK_EQUAL(0,m2d1[SITE_1].GetOffset());
    CHECK_EQUAL(0,m2d1[SITE_2].GetOffset());
    CHECK_EQUAL(0,m2d1[SITE_3][0].GetOffset());
    CHECK_EQUAL(0,m2d1[SITE_4][0].GetOffset());


    for(int xx = 0; xx < ARR_DIM1; ++xx)
        for(int yy = 0; yy < ARR_DIM2; ++yy)
        {
            double val = xx * 100 + yy;
            m2d1[SITE_1][xx][yy] = val;
            m2d1[SITE_2][xx][yy] = val;
            m2d1[SITE_3][xx][yy] = val;
            m2d1[SITE_4][xx][yy] = val;
        }

    m2d1.SetOffset(1,1);
    m2d1[SITE_1].SetOffset(1);
    m2d1[SITE_2].SetOffset(1);
    m2d1[SITE_3][0].SetOffset(1);
    m2d1[SITE_4][0].SetOffset(1);
    CHECK_EQUAL(0,m2d1.GetOffset());
    CHECK_EQUAL(1,m2d1.GetOffset(1));
    CHECK_EQUAL(0,m2d1[SITE_1].GetOffset());
    CHECK_EQUAL(0,m2d1[SITE_2].GetOffset());
    CHECK_EQUAL(1,m2d1[SITE_1].GetOffset(1));
    CHECK_EQUAL(1,m2d1[SITE_2].GetOffset(1));
    CHECK_EQUAL(1,m2d1[SITE_3][0].GetOffset());
    CHECK_EQUAL(1,m2d1[SITE_4][0].GetOffset());

    for(int oi = 0; oi < ARR_DIM1/2; ++oi)
    {
        m2d1.SetOffset(1, oi);
        CHECK_EQUAL(oi,m2d1.GetOffset(1));
        CHECK_EQUAL(oi,m2d1[SITE_1].GetOffset(1));
        CHECK_EQUAL(oi,m2d1[SITE_2].GetOffset(1));
        CHECK_EQUAL(oi,m2d1[SITE_3].GetOffset(1));
        CHECK_EQUAL(oi,m2d1[SITE_4].GetOffset(1));
        for(int xx = 0; xx < ARR_DIM1; ++xx)
        {
            double val = xx * 100 + oi;
            CHECK_EQUAL(oi,m2d1[xx].GetOffset());
            for(int yy = 0; yy < ARR_DIM2/2; ++yy)
            {
                double ival = val + yy;
                CHECK_CLOSE(ival,m2d1[SITE_1][xx][yy],0.01);
                CHECK_CLOSE(ival,m2d1[SITE_1][xx][yy],0.01);
                CHECK_CLOSE(ival,m2d1[SITE_2][xx][yy],0.01);
                CHECK_CLOSE(ival,m2d1[SITE_3][xx][yy],0.01);
                CHECK_CLOSE(ival,m2d1[SITE_4][xx][yy],0.01);
                CHECK_CLOSE(ival,m2d1[xx][yy][SITE_1],0.01);
                CHECK_CLOSE(ival,m2d1[xx][yy][SITE_2],0.01);
                CHECK_CLOSE(ival,m2d1[xx][yy][SITE_3],0.01);
                CHECK_CLOSE(ival,m2d1[xx][yy][SITE_4],0.01);
                CHECK_CLOSE(ival,m2d1[xx][SITE_1][yy],0.01);
                CHECK_CLOSE(ival,m2d1[xx][SITE_2][yy],0.01);
                CHECK_CLOSE(ival,m2d1[xx][SITE_3][yy],0.01);
                CHECK_CLOSE(ival,m2d1[xx][SITE_4][yy],0.01);
            }
        }
    }
}
#endif

// ***************************************************************************** 


bool SetupSites()
{
    SITE arr1[MAX_SUPPORTED_SITES];
    arr1[0] = SITE_1;
    arr1[3] = SITE_4;
    arr1[2] = SITE_3;
    arr1[1] = SITE_2;
    utl_Sites::SetLoadedSites(arr1, 4);

    return true;
}

SIMPLE_RUN_ALL_WITH_SETUP(SetupSites);


