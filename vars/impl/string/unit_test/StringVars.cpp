// ****************************** Unison ***************************************
// svars_test.cpp
// Unit test code for structured variables
// ****************************** Unison ***************************************

#include <Unison.h>		// global definitions 
#include <unit_test/LtxSutMacros.h>

#include "VarInternals.h" // For tests of reserve capability in StringS and StringM

using namespace std;


// ***************************************************************************** 
#include <sys/time.h>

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

using namespace std;

static char StrOfIBuff[8192];
static const char *StrOfI(int ii)
{
    sprintf(StrOfIBuff, "%d", ii);
    return StrOfIBuff;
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

// because of the way that string comparisons work and are tested in this unit test, the largest index can not be greater than 9
// For instance, the strings: 1, 2, 10, 11 will sort to: 1, 10, 11, 2
#define ARR22_SZ1       4
#define ARR21_SZ1       2
#define ARR22_SZ2       (2 * ARR22_SZ1)
#define ARR21_SZ2       (2 * ARR21_SZ1)

TEST(StringM2DTests)
{
    StringM2D v1;						// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    CHECK(v1.GetSize(1) == 0);				// GetSize(dim) method
    CHECK(v1.GetSize(2) == 0);				// GetSize(dim) method
    SiteIter si1;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v1[*si1].GetSize() == 0);			// operator index SITE
    StringM2D v2(ARR22_SZ1, ARR21_SZ1);			// initialization constructor, size only
    CHECK(v2.GetSize() == (ARR22_SZ1 * ARR21_SZ1));	// GetSize method
    CHECK(v2.GetSize(1) == ARR21_SZ1);			// GetSize(dim) method
    CHECK(v2.GetSize(2) == ARR22_SZ1);			// GetSize(dim) method
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v2[*si1].GetSize(1) == ARR21_SZ1);	// operator index SITE
    int ii = 0;
    for (ii = 0; ii < ARR22_SZ1; ii++)
        v2.SetValue(ii, StringM1D(ARR21_SZ1, StrOfI(ii)));	// SetValue method
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v2[ii] == StrOfI(ii));			// operator index
    v2 = StrOfI(32);					// operator = const char *
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v2[ii] == StrOfI(32));			// operator index read
    StringM2D v3(ARR22_SZ1, ARR21_SZ1, StrOfI(34));			// initialization constructor, size and value
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v3[ii] == StrOfI(34));			// operator index read

    StringM2D v4(ARR22_SZ2, ARR22_SZ1);
    StringS2D sv1(ARR22_SZ1, ARR21_SZ1), sv2(ARR22_SZ1, ARR21_SZ1), sv3(ARR22_SZ1, ARR21_SZ1), sv4(ARR22_SZ1, ARR21_SZ1);

    v2 = v3 + StrOfI(4);				// operator + const char *
    CHECK(v2 == StrOfI(344));
    StringM2D v5 = v2 + v3;				// operator + StringM2D
    CHECK(v5 == StrOfI(34434));

    sv4 = StrOfI(3);
    for (ii = 0; ii < ARR22_SZ1; ii++) {
	sv1[ii] = StrOfI(ii + 1);
	sv2[ii] = StrOfI(((ii + 1) * 10) + 3);
	sv3[ii] = StrOfI(((ii + 1) * 100) + 33);
    }
    v2 = sv1;						// operator = StringS2D
    CHECK(v2 == sv1);
    v2 += sv4;						// operator += StringS2D
    CHECK(v2 == sv2);
    v3 = v2 + sv4;					// operator + StringS2D
    CHECK(v3 == sv3);
    
    v2 = StrOfI(10);
    v3 = StrOfI(11);
    v5 = StrOfI(12);
    StringM2D v6(ARR22_SZ1, ARR21_SZ1, StrOfI(11));
    CHECK((v6 == StrOfI(10)) == false);			// operator == const char *
    CHECK((v6 == StrOfI(11)) == true);			// operator == const char *
    CHECK((v6 == StrOfI(12)) == false);			// operator == const char *
    CHECK((v6 != StrOfI(10)) == true);			// operator != const char *
    CHECK((v6 != StrOfI(11)) == false);			// operator != const char *
    CHECK((v6 != StrOfI(12)) == true);			// operator != const char *
    CHECK((v6 < StrOfI(10)) == false);			// operator < const char *
    CHECK((v6 < StrOfI(11)) == false);			// operator < const char *
    CHECK((v6 < StrOfI(12)) == true);			// operator < const char *
    CHECK((v6 <= StrOfI(10)) == false);			// operator <= const char *
    CHECK((v6 <= StrOfI(11)) == true);			// operator <= const char *
    CHECK((v6 <= StrOfI(12)) == true);			// operator <= const char *
    CHECK((v6 > StrOfI(10)) == true);			// operator > const char *
    CHECK((v6 > StrOfI(11)) == false);			// operator > const char *
    CHECK((v6 > StrOfI(12)) == false);			// operator > const char *
    CHECK((v6 >= StrOfI(10)) == true);			// operator >= const char *
    CHECK((v6 >= StrOfI(11)) == true);			// operator >= const char *
    CHECK((v6 >= StrOfI(12)) == false);			// operator >= const char *
    CHECK((v6 == v2) == false);				// operator == StringM2D
    CHECK((v6 == v3) == true);				// operator == StringM2D
    CHECK((v6 == v5) == false);				// operator == StringM2D
    CHECK((v6 != v2) == true);				// operator != StringM2D
    CHECK((v6 != v3) == false);				// operator != StringM2D
    CHECK((v6 != v5) == true);				// operator != StringM2D
    CHECK((v6 < v2) == false);				// operator < StringM2D
    CHECK((v6 < v3) == false);				// operator < StringM2D
    CHECK((v6 < v5) == true);				// operator < StringM2D
    CHECK((v6 <= v2) == false);				// operator <= StringM2D
    CHECK((v6 <= v3) == true);				// operator <= StringM2D
    CHECK((v6 <= v5) == true);				// operator <= StringM2D
    CHECK((v6 > v2) == true);				// operator > StringM2D
    CHECK((v6 > v3) == false);				// operator > StringM2D
    CHECK((v6 > v5) == false);				// operator > StringM2D
    CHECK((v6 >= v2) == true);				// operator >= StringM2D
    CHECK((v6 >= v3) == true);				// operator >= StringM2D
    CHECK((v6 >= v5) == false);				// operator >= StringM2D
    v1.Resize(1, 1);
    v1 = StrOfI(11);
    CHECK((v6 == v1) == false);				// different sizes

    sv1 = StrOfI(10);
    sv2 = StrOfI(11);
    sv3 = StrOfI(12);
    CHECK((v6 == sv1) == false);			// operator == StringS2D
    CHECK((v6 == sv2) == true);				// operator == StringS2D
    CHECK((v6 == sv3) == false);			// operator == StringS2D
    CHECK((v6 != sv1) == true);				// operator != StringS2D
    CHECK((v6 != sv2) == false);			// operator != StringS2D
    CHECK((v6 != sv3) == true);				// operator != StringS2D
    CHECK((v6 < sv1) == false);				// operator < StringS2D
    CHECK((v6 < sv2) == false);				// operator < StringS2D
    CHECK((v6 < sv3) == true);				// operator < StringS2D
    CHECK((v6 <= sv1) == false);			// operator <= StringS2D
    CHECK((v6 <= sv2) == true);				// operator <= StringS2D
    CHECK((v6 <= sv3) == true);				// operator <= StringS2D
    CHECK((v6 > sv1) == true);				// operator > StringS2D
    CHECK((v6 > sv2) == false);				// operator > StringS2D
    CHECK((v6 > sv3) == false);				// operator > StringS2D
    CHECK((v6 >= sv1) == true);				// operator >= StringS2D
    CHECK((v6 >= sv2) == true);				// operator >= StringS2D
    CHECK((v6 >= sv3) == false);			// operator >= StringS2D

    v1.Resize(ARR22_SZ1, ARR21_SZ1);
    v4.Resize(ARR22_SZ1, ARR21_SZ1);

    StringM2D v7 = v3;					// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == StrOfI(11));
    v3 = StrOfI(9);
    CHECK(v7 == StrOfI(11));				// check smart copy
    CHECK(v3 == StrOfI(9));
    v1 = v6;						// operator = StringM2D
    CHECK(v1 == v6);
    CHECK(v1 == StrOfI(11));

    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (ii = 0; ii < ARR22_SZ1; ii++)
	    v4[*si1][ii] = StrOfI(1 + ii);
    v5 = v4;
    v3 = StrOfI(3);

    v1 += StrOfI(9);					// operator += const char *
    CHECK(v6 == StrOfI(11));				// check smart copy
    CHECK(v1 == StrOfI(119));
    v4 += StrOfI(2);					// operator += const char *
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v4[ii] == StrOfI(((ii + 1) * 10) + 2));
    v1 += v6;						// operator += StringM2D
    CHECK(v1 == StrOfI(11911));
    v4 += v3;						// operator += StringM2D
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v4[ii] == StrOfI(((ii + 1) * 100) + 23));

    v1.Resize(ARR22_SZ2, ARR22_SZ1, 0);
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (ii = 0; ii < ARR22_SZ2; ii++)
	     v1[*si1][ii] = StrOfI(ii);
    int sstart = ARR22_SZ2 / 4;
    int sstop = ((ARR22_SZ2 / 4) + ARR22_SZ1) - 1;

    IntM startM(sstart),stopM(sstop);

    v2 = v1.Slice(startM, stopM);
    CHECK(v2.GetSize(2) == ARR22_SZ1);
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK_EQUAL(StrOfI(ii + sstart), v2[ii]);

    startM[SITE_2] += 1;
    stopM [SITE_2] += 1;

    startM[SITE_3] += 2;
    stopM [SITE_3] += 2;

    startM[SITE_4] -= 1;
    stopM [SITE_4] -= 1;

    v2 = v1.Slice(startM, stopM);
    CHECK(v2.GetSize(2) == ARR22_SZ1);
    for (ii = 0; ii < ARR22_SZ1; ii++)
    {
        CHECK_EQUAL(StrOfI(ii + sstart)    , v2[SITE_1][ii]);
        CHECK_EQUAL(StrOfI((ii + sstart)+1), v2[SITE_2][ii]);
        CHECK_EQUAL(StrOfI((ii + sstart)+2), v2[SITE_3][ii]);
        CHECK_EQUAL(StrOfI((ii + sstart)-1), v2[SITE_4][ii]);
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
	CHECK_EQUAL(StrOfI(ii + sstart), v2[ii]);

    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize(2) == ARR22_SZ1);			// Slice method
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v2[ii] == StrOfI(ii + sstart));

    int nsites = 0;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	nsites++;
    
    StringM2D v9(16);
    v3.Resize(ARR22_SZ1, ARR21_SZ2);
    v3 = StrOfI(60);
    CHECK(v2.AnyEqual(StrOfI(sstart + 2)) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(StrOfI(6)) == false);			// AnyEqual method
    CHECK(v2.AnyEqual(StringS2D(ARR22_SZ1, ARR21_SZ2, StrOfI(sstart + 2))) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(StringS2D(ARR22_SZ1, ARR21_SZ2, StrOfI(6))) == false);		// AnyEqual method
    CHECK(v2.AnyEqual(StringM2D(ARR22_SZ1, ARR21_SZ2, StrOfI(sstart + 2))) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(StringM2D(ARR22_SZ1, ARR21_SZ2, StrOfI(6))) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual(StrOfI(142)) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual(StrOfI(60)) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(StringS2D(ARR22_SZ1, ARR21_SZ2, StrOfI(142))) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(StringS2D(ARR22_SZ1, ARR21_SZ2, StrOfI(60))) == false);	// AllNotEqual method
    CHECK(v2.AllNotEqual(StringM2D(ARR22_SZ1, ARR21_SZ2, StrOfI(142))) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(StringM2D(ARR22_SZ1, ARR21_SZ2, StrOfI(60))) == false);	// AllNotEqual method
    CHECK(v2.AnyLess(StrOfI(sstart + 1)) == true);		// AnyLess method
    CHECK(v3.AnyLess(StrOfI(5)) == false);			// AnyLess method
    CHECK(v2.AnyLess(StringS2D(ARR22_SZ1, ARR21_SZ2, StrOfI(sstart + 1))) == true);	// AnyLess method
    CHECK(v3.AnyLess(StringS2D(ARR22_SZ1, ARR21_SZ2, StrOfI(5))) == false);		// AnyLess method
    CHECK(v2.AnyLess(StringM2D(ARR22_SZ1, ARR21_SZ2, StrOfI(sstart + 1))) == true);	// AnyLess method
    CHECK(v3.AnyLess(StringM2D(ARR22_SZ1, ARR21_SZ2, StrOfI(5))) == false);		// AnyLess method
    CHECK(v2.AnyLessOrEqual(StrOfI(sstart)) == true);		// AnyLessOrEqual method
    CHECK(v3.AnyLessOrEqual(StrOfI(59)) == false);		// AnyLessOrEqual method
    CHECK(v2.AnyLessOrEqual(StringS2D(ARR22_SZ1, ARR21_SZ2, StrOfI(sstart))) == true);	// AnyLessOrEqual method
    CHECK(v3.AnyLessOrEqual(StringS2D(ARR22_SZ1, ARR21_SZ2, StrOfI(59))) == false);	// AnyLessOrEqual method
    CHECK(v2.AnyLessOrEqual(StringM2D(ARR22_SZ1, ARR21_SZ2, StrOfI(sstart))) == true);	// AnyLessOrEqual method
    CHECK(v3.AnyLessOrEqual(StringM2D(ARR22_SZ1, ARR21_SZ2, StrOfI(59))) == false);	// AnyLessOrEqual method
    CHECK(v2.AnyGreater(StrOfI(sstop - 1)) == true);		// AnyGreater method
    CHECK(v2.AnyGreater(StrOfI(sstop)) == false);		// AnyGreater method
    CHECK(v2.AnyGreater(StringS2D(ARR22_SZ1, ARR21_SZ2, StrOfI(sstop - 1))) == true);	// AnyGreater method
    CHECK(v2.AnyGreater(StringS2D(ARR22_SZ1, ARR21_SZ2, StrOfI(sstop))) == false);	// AnyGreater method
    CHECK(v2.AnyGreater(StringM2D(ARR22_SZ1, ARR21_SZ2, StrOfI(sstop - 1))) == true);	// AnyGreater method
    CHECK(v2.AnyGreater(StringM2D(ARR22_SZ1, ARR21_SZ2, StrOfI(sstop))) == false);	// AnyGreater method
    CHECK(v2.AnyGreaterOrEqual(StrOfI(sstop)) == true);		// AnyGreaterOrEqual method
    CHECK(v3.AnyGreaterOrEqual(StrOfI(61)) == false);		// AnyGreaterOrEqual method
    CHECK(v2.AnyGreaterOrEqual(StringS2D(ARR22_SZ1, ARR21_SZ2, StrOfI(sstop))) == true);	// AnyGreaterOrEqual method
    CHECK(v3.AnyGreaterOrEqual(StringS2D(ARR22_SZ1, ARR21_SZ2, StrOfI(61))) == false);	// AnyGreaterOrEqual method
    CHECK(v2.AnyGreaterOrEqual(StringM2D(ARR22_SZ1, ARR21_SZ2, StrOfI(sstop))) == true);	// AnyGreaterOrEqual method
    CHECK(v3.AnyGreaterOrEqual(StringM2D(ARR22_SZ1, ARR21_SZ2, StrOfI(61))) == false);	// AnyGreaterOrEqual method

    v4.Resize(ARR22_SZ1, ARR21_SZ2);
    v4 = StrOfI(ARR22_SZ1);
    StringS2D sv5(ARR22_SZ1, ARR21_SZ2, StrOfI(ARR22_SZ1));
    CHECK(CountNum(true, v2.Equal(StrOfI(ARR22_SZ1))) == (nsites * ARR21_SZ2));			// Equal method
    CHECK(CountNum(true, v2.Equal(sv5)) == (nsites * ARR21_SZ2));				// Equal method
    CHECK(CountNum(true, v2.Equal(v4)) == (nsites * ARR21_SZ2));				// Equal method
    CHECK(CountNum(true, v2.NotEqual(StrOfI(ARR22_SZ1))) == (nsites * ARR21_SZ2) * (ARR22_SZ1 - 1));	// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(sv5)) == (nsites * ARR21_SZ2) * (ARR22_SZ1 - 1));		// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(v4)) == (nsites * ARR21_SZ2) * (ARR22_SZ1 - 1));		// NotEqual method
    CHECK(CountNum(true, v2.Less(StrOfI(ARR22_SZ1))) == (nsites * ARR21_SZ2) * (ARR22_SZ1 / 2));		// Less method
    CHECK(CountNum(true, v2.Less(sv5)) == (nsites * ARR21_SZ2) * (ARR22_SZ1 / 2));		// Less method
    CHECK(CountNum(true, v2.Less(v4)) == (nsites * ARR21_SZ2) * (ARR22_SZ1 / 2));		// Less method
    CHECK(CountNum(true, v2.LessOrEqual(StrOfI(ARR22_SZ1))) == (nsites * ARR21_SZ2) * ((ARR22_SZ1 / 2) + 1));	// LessOrEqual method
    CHECK(CountNum(true, v2.LessOrEqual(sv5)) == (nsites * ARR21_SZ2) * ((ARR22_SZ1 / 2) + 1));	// LessOrEqual method
    CHECK(CountNum(true, v2.LessOrEqual(v4)) == (nsites * ARR21_SZ2) * ((ARR22_SZ1 / 2) + 1));	// LessOrEqual method
    CHECK(CountNum(true, v2.Greater(StrOfI(ARR22_SZ1))) == (nsites * ARR21_SZ2) * ((ARR22_SZ1 / 2) - 1));	// Greater method
    CHECK(CountNum(true, v2.Greater(sv5)) == (nsites * ARR21_SZ2) * ((ARR22_SZ1 / 2) - 1));	// Greater method
    CHECK(CountNum(true, v2.Greater(v4)) == (nsites * ARR21_SZ2) * ((ARR22_SZ1 / 2) - 1));	// Greater method
    CHECK(CountNum(true, v2.GreaterOrEqual(StrOfI(ARR22_SZ1))) == (nsites * ARR21_SZ2) * (ARR22_SZ1 / 2));// GreaterOrEqual method
    CHECK(CountNum(true, v2.GreaterOrEqual(sv5)) == (nsites * ARR21_SZ2) * (ARR22_SZ1 / 2));	// GreaterOrEqual method
    CHECK(CountNum(true, v2.GreaterOrEqual(v4)) == (nsites * ARR21_SZ2) * (ARR22_SZ1 / 2));	// GreaterOrEqual method


    StringM2D v10(10,10,"Hello, world!");
    CHECK_EQUAL(13,v10.Length());
    v10[SITE_1].Replace(0,5,"Goodbye");
    CHECK(!(v10.Length() == 13));
    CHECK(v10.AllNotEqual("Hello... world!") == true);

    v10.Erase();
    CHECK_EQUAL(0,v10.Length());
    v10.Insert(0,"Hello again, world!");
    CHECK_EQUAL(19,v10.Length());
    IntM pos1(0);
    IntM len1(0);
    StringM str1("", 8);
    pos1[SITE_1] = 0;
    len1[SITE_1] = 5;
    str1[SITE_1] = "Goodbye";

    pos1[SITE_2] = 5;
    len1[SITE_2] = 6;
    str1[SITE_2] = "";

    pos1[SITE_3] = 13;
    len1[SITE_3] = 5;
    str1[SITE_3] = "Fred";

    v10.Replace(pos1,len1,str1);

    CHECK_EQUAL("Goodbye again, world!", v10[SITE_1]);
    CHECK_EQUAL("Hello, world!", v10[SITE_2]);
    CHECK_EQUAL("Hello again, Fred!", v10[SITE_3]);

    StringM2D v11 = StringS2D(19,19,"42");
    CHECK_EQUAL("42",v11);
    CHECK_EQUAL(19*19,v11.GetSize());
    CHECK_EQUAL(19,v11.GetSize(1));
    CHECK_EQUAL(19,v11.GetSize(2));
    v11[SITE_1][18][18] = "5";
    CHECK_EQUAL("42",v11[SITE_1][0]);
    CHECK_EQUAL("42",v11[SITE_1][0][0]);
    CHECK(!(v11[SITE_1][18] == "42"));
    CHECK_EQUAL("42",v11[SITE_1][18][0]);
    CHECK_EQUAL("5",v11[SITE_1][18][18]);
    v11[SITE_1][18] = "5";
    CHECK_EQUAL("5",v11[SITE_1][18][0]);
    CHECK_EQUAL("5",v11[SITE_1][18][18]);
    v11[SITE_1] = "24";
    CHECK_EQUAL("24",v11[SITE_1][0]);
    CHECK_EQUAL("24",v11[SITE_1][0][0]);
    CHECK_EQUAL("24",v11[SITE_1][9][0]);
    CHECK_EQUAL("24",v11[SITE_1][9][18]);
    
    v1 = StringS2D(10,19,"5");
    CHECK_EQUAL("5",v1);
    CHECK_EQUAL(10*19,v1.GetSize());
    CHECK_EQUAL(19,v1.GetSize(1));
    CHECK_EQUAL(10,v1.GetSize(2));
    v1[SITE_1][9][18] = "42";
    CHECK_EQUAL("5",v1[SITE_1][0]);
    CHECK_EQUAL("5",v1[SITE_1][0][0]);
    CHECK(!(v1[SITE_1][9] == "42"));
    CHECK_EQUAL("5",v1[SITE_1][9][0]);
    CHECK_EQUAL("42",v1[SITE_1][9][18]);
    v1[SITE_1][9] = "42";
    CHECK_EQUAL("42",v1[SITE_1][9][0]);
    CHECK_EQUAL("42",v1[SITE_1][9][18]);
    v1[SITE_1] = "24";
    CHECK_EQUAL("24",v1[SITE_1][0]);
    CHECK_EQUAL("24",v1[SITE_1][0][0]);
    CHECK_EQUAL("24",v1[SITE_1][9][0]);
    CHECK_EQUAL("24",v1[SITE_1][9][18]);

    const StringM1D m1d1( 15, "4.2" );
    StringM1D m1d2( 15, "1.0" );
    m1d2[SITE_1][0] = "2.0";
    m1d2[SITE_2][1] = "3.0";
    m1d2[SITE_3][2] = "4.0";
    StringM2D v12( m1d1 ),v13(m1d2);
    CHECK_EQUAL(m1d1,v12[0]);
    CHECK_EQUAL(m1d2,v13[0]);
    v12 = m1d2;
    v13 = m1d1;
    CHECK_EQUAL(m1d2,v12[0]);
    CHECK_EQUAL(m1d1,v13[0]);
    v12 = "4.2";
    CHECK_EQUAL(m1d1[SITE_1],v12[SITE_1][0]);
							// MagicVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 == v2) != (v1 != v2));
    CHECK((v1 < v2) == false);
    CHECK((v1 <= v2) == false);
    CHECK((v1 > v2) == false);
    CHECK((v1 >= v2) == false);
    StringM2D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);
}

TEST(StringS2DTests)
{
    StringS2D v1;					// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    CHECK(v1.GetSize(1) == 0);				// GetSize(dim) method
    CHECK(v1.GetSize(2) == 0);				// GetSize(dim) method
    StringS2D v2(ARR22_SZ1, ARR21_SZ1);			// initialization constructor, size only
    CHECK(v2.GetSize() == (ARR22_SZ1 * ARR21_SZ1));	// GetSize method
    CHECK(v2.GetSize(1) == ARR21_SZ1);			// GetSize(dim) method
    CHECK(v2.GetSize(2) == ARR22_SZ1);			// GetSize(dim) method
    int ii = 0;
    for (ii = 0; ii < ARR22_SZ1; ii++)
	v2[ii] = StrOfI(ii);				// operator index assignment
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v2[ii] == StrOfI(ii));
    v2 = StrOfI(32);					// operator = StringS
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v2[ii] == StrOfI(32));			// operator index read
    StringS2D v3(ARR22_SZ1, ARR21_SZ1, StrOfI(34));			// initialization constructor, size and value
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v3[ii] == StrOfI(34));			// operator index read

    CHECK((v2 == v3) == false);				// operator == StringS2D
    CHECK((v3 == StrOfI(33)) == false);			// operator == StringS
    CHECK(v2 != v3);					// operator != StringS2D
    CHECK(v3 != StrOfI(33));				// operator != StringS

    v1.Resize(ARR22_SZ2, ARR21_SZ2);			// Resize method, no initialization
    CHECK(v1.GetSize() == (ARR22_SZ2 * ARR21_SZ2));

    v2 = StrOfI(10);
    v3 = StrOfI(11);
    StringS2D v5(ARR22_SZ1, ARR21_SZ1, StrOfI(12));
    StringS2D v6(ARR22_SZ1, ARR21_SZ1, StrOfI(11));
    CHECK((v6 == StrOfI(10)) == false);			// operator == StringS
    CHECK((v6 == StrOfI(11)) == true);			// operator == StringS
    CHECK((v6 == StrOfI(12)) == false);			// operator == StringS
    CHECK((v6 != StrOfI(10)) == true);			// operator != StringS
    CHECK((v6 != StrOfI(11)) == false);			// operator != StringS
    CHECK((v6 != StrOfI(12)) == true);			// operator != StringS
    CHECK((v6 < StrOfI(10)) == false);			// operator < StringS
    CHECK((v6 < StrOfI(11)) == false);			// operator < StringS
    CHECK((v6 < StrOfI(12)) == true);			// operator < StringS
    CHECK((v6 <= StrOfI(10)) == false);			// operator <= StringS
    CHECK((v6 <= StrOfI(11)) == true);			// operator <= StringS
    CHECK((v6 <= StrOfI(12)) == true);			// operator <= StringS
    CHECK((v6 > StrOfI(10)) == true);			// operator > StringS
    CHECK((v6 > StrOfI(11)) == false);			// operator > StringS
    CHECK((v6 > StrOfI(12)) == false);			// operator > StringS
    CHECK((v6 >= StrOfI(10)) == true);			// operator >= StringS
    CHECK((v6 >= StrOfI(11)) == true);			// operator >= StringS
    CHECK((v6 >= StrOfI(12)) == false);			// operator >= StringS
    CHECK((v6 == v2) == false);				// operator == StringS2D
    CHECK((v6 == v3) == true);				// operator == StringS2D
    CHECK((v6 == v5) == false);				// operator == StringS2D
    CHECK((v6 != v2) == true);				// operator != StringS2D
    CHECK((v6 != v3) == false);				// operator != StringS2D
    CHECK((v6 != v5) == true);				// operator != StringS2D
    CHECK((v6 < v2) == false);				// operator < StringS2D
    CHECK((v6 < v3) == false);				// operator < StringS2D
    CHECK((v6 < v5) == true);				// operator < StringS2D
    CHECK((v6 <= v2) == false);				// operator <= StringS2D
    CHECK((v6 <= v3) == true);				// operator <= StringS2D
    CHECK((v6 <= v5) == true);				// operator <= StringS2D
    CHECK((v6 > v2) == true);				// operator > StringS2D
    CHECK((v6 > v3) == false);				// operator > StringS2D
    CHECK((v6 > v5) == false);				// operator > StringS2D
    CHECK((v6 >= v2) == true);				// operator >= StringS2D
    CHECK((v6 >= v3) == true);				// operator >= StringS2D
    CHECK((v6 >= v5) == false);				// operator >= StringS2D
    v1 = StrOfI(11);
    CHECK((v6 == v1) == false);				// different sizes

    v1.Resize(ARR22_SZ1, ARR21_SZ1);
    StringS2D v4(ARR22_SZ1, ARR21_SZ1);

    StringS2D v7 = v3;
    CHECK(v7 == v3);
    CHECK(v7 == StrOfI(11));
    v3 = StrOfI(9);
    CHECK(v7 == StrOfI(11));				// check smart copy
    CHECK(v3 == StrOfI(9));
    v1 = v6;						// operator = StringS2D
    CHECK(v1 == v6);
    CHECK(v1 == StrOfI(11));

    for (ii = 0; ii < ARR22_SZ1; ii++)
	v4[ii] = StrOfI(1 + ii);
    v5 = v4;
    v3 = StrOfI(3);

    v1 += StrOfI(9);					// operator += StringS
    CHECK(v6 == StrOfI(11));				// check smart copy
    CHECK(v1 == StrOfI(119));
    v4 += StrOfI(2);					// operator += StringS
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v4[ii] == StrOfI(((ii + 1) * 10) + 2));

    v1.Resize(ARR22_SZ2, ARR21_SZ2, 0);
    for (ii = 0; ii < ARR22_SZ2; ii++)
	v1[ii] = StrOfI(ii);
    int sstart = ARR22_SZ2 / 4;
    int sstop = ((ARR22_SZ2 / 4) + ARR22_SZ1) - 1;
    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize(2) == ARR22_SZ1);			// Slice method
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v2[ii] == StrOfI(ii + sstart));

    const StringS2D v8 = v1;
    RStringS2DIter ri1;					// read iterator
    int cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ++ri1)		// Begin, End, operator ++
	CHECK(*ri1 == StrOfI(cnt++));
    cnt = ARR22_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); --ri1)		// RBegin, REnd, operator --
	CHECK(*ri1 == StrOfI(cnt--));
    cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ri1 += 4) {	// Begin, End, operator +=
	CHECK(*ri1 == StrOfI(cnt));
	cnt += 4;
    }
    cnt = ARR22_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); ri1 -= 4) {	// Begin, End, operator -=
	CHECK(*ri1 == StrOfI(cnt));
	cnt -= 4;
    }

    v4.Resize(ARR22_SZ2, ARR21_SZ2);
    cnt = 234;
    RWStringS2DIter wi1;
    for (wi1 = v4.Begin(); !wi1.End(); ++wi1)		// Begin, End, operator ++
	*wi1 = StrOfI(cnt++); 
    for (ii = 0; ii < ARR22_SZ2; ii++)
	CHECK(v4[ii] == StrOfI(234 + ii));
    for (ii = 0; ii < ARR22_SZ2; ii++)
	CHECK(v8[ii] == StrOfI(ii));			// check smart copy

    StringS2D v9(16,1);
    cnt = 1;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	// should make 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768
	*wi1 = StrOfI(cnt); 
	cnt *= 2;
    }
							// recursive iterators
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += atoi((const char *)(*wi1)[0]);
	for (RWStringS2DIter wi2 = wi1; !wi2.End(); ++wi2)
	   cnt += atoi((const char *)(*wi2)[0]);
    }
    CHECK(cnt == 1048576);
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += atoi((const char *)(*wi1)[0]);
	for (RWStringS2DIter wi2 = wi1; !wi2.End(); --wi2)
	   cnt += atoi((const char *)(*wi2)[0]);
    }
    CHECK(cnt == 196589);

                                                       // test cascading iterators
    cnt = 1;
    for (wi1 = v7.Begin(); !wi1.End(); ++wi1)
        for (RWStringS1DIter wi3 = (*wi1).Begin(); !wi3.End(); ++wi3)
            (*wi3) = StrOfI(cnt++);
    cnt--;
                                                        // and conversion of RW to R iterator
    for (ri1 = v7.RBegin(); !ri1.REnd(); --ri1)
        for (RStringS1DIter ri3 = (*ri1).RBegin(); !ri3.REnd(); --ri3)
           CHECK((*ri3) == StrOfI(cnt--));

    v3 = StrOfI(20);
    CHECK(v2.AnyEqual(StrOfI(sstart + 2)) == true);		// AnyEqual method
    CHECK(v3.AnyEqual(StrOfI(6)) == false);			// AnyEqual method
    CHECK(v2.AllNotEqual(StrOfI(142)) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual(StrOfI(20)) == false);			// AllNotEqual method
    CHECK(v2.AnyLess(StrOfI(sstart + 1)) == true);		// AnyLess method
    CHECK(v3.AnyLess(StrOfI(1)) == false);			// AnyLess method
    CHECK(v2.AnyLessOrEqual(StrOfI(sstart)) == true);		// AnyLessOrEqual method
    CHECK(v3.AnyLessOrEqual(StrOfI(19)) == false);		// AnyLessOrEqual method
    CHECK(v2.AnyGreater(StrOfI(sstop - 1)) == true);		// AnyGreater method
    CHECK(v2.AnyGreater(StrOfI(sstop)) == false);		// AnyGreater method
    CHECK(v2.AnyGreaterOrEqual(StrOfI(sstop)) == true);		// AnyGreaterOrEqual method
    CHECK(v3.AnyGreaterOrEqual(StrOfI(21)) == false);		// AnyGreaterOrEqual method

    v4.Resize(ARR22_SZ1, ARR21_SZ2);
    v4 = StrOfI(ARR22_SZ1);
    CHECK(CountNum(true, v2.Equal(StrOfI(ARR22_SZ1))) == ARR21_SZ2);		// Equal method
    CHECK(CountNum(true, v2.Equal(v4)) == ARR21_SZ2);				// Equal method
    CHECK(CountNum(true, v2.NotEqual(StrOfI(ARR22_SZ1))) == ((ARR22_SZ1 - 1) * ARR21_SZ2));	// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(v4)) == ((ARR22_SZ1 - 1) * ARR21_SZ2));			// NotEqual method
    CHECK(CountNum(true, v2.Less(StrOfI(ARR22_SZ1))) == ((ARR22_SZ1 / 2) * ARR21_SZ2));		// Less method
    CHECK(CountNum(true, v2.Less(v4)) == ((ARR22_SZ1 / 2) * ARR21_SZ2));			// Less method
    CHECK(CountNum(true, v2.LessOrEqual(StrOfI(ARR22_SZ1))) == (((ARR22_SZ1 / 2) + 1) * ARR21_SZ2));	// LessOrEqual method
    CHECK(CountNum(true, v2.LessOrEqual(v4)) == (((ARR22_SZ1 / 2) + 1) * ARR21_SZ2));		// LessOrEqual method
    CHECK(CountNum(true, v2.Greater(StrOfI(ARR22_SZ1))) == (((ARR22_SZ1 / 2) - 1) * ARR21_SZ2));	// Greater method
    CHECK(CountNum(true, v2.Greater(v4)) == (((ARR22_SZ1 / 2) - 1) * ARR21_SZ2));		// Greater method
    CHECK(CountNum(true, v2.GreaterOrEqual(StrOfI(ARR22_SZ1))) == ((ARR22_SZ1 / 2) * ARR21_SZ2));	// GreaterOrEqual method
    CHECK(CountNum(true, v2.GreaterOrEqual(v4)) == ((ARR22_SZ1 / 2) * ARR21_SZ2));		// GreaterOrEqual method

    StringS2D v10(10, 10, "Hello, world!");
    CHECK_EQUAL(13,v10.Length());
    v10[0][5].Replace(0,5,"Goodbye");
    CHECK(!(v10.Length() == 13));
    CHECK(v10.AllNotEqual("Hello... world!") == true);

    v10.Erase();
    CHECK_EQUAL(0,v10.Length());
    v10.Insert(0,"Hello again, world!");
    CHECK_EQUAL(19,v10.Length());
    IntS pos1(0);
    IntS len1(0);
    StringS str1("", 8);

    pos1 = 13;
    len1 = 5;
    str1 = "Fred";

    v10.Replace(pos1,len1,str1);

    CHECK_EQUAL("Hello again, Fred!", v10);

							// MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 == v2) != (v1 != v2));
    CHECK((v1 < v2) == false);
    CHECK((v1 <= v2) == false);
    CHECK((v1 > v2) == false);
    CHECK((v1 >= v2) == false);
    StringS2D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);
}

// ***************************************************************************** 

#define ARR_SZ1		64
#define ARR_SZ2		(ARR_SZ1 * 2)

TEST(StringM1DTests)
{
    StringM1D v1;						// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    SiteIter si1;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v1[*si1].GetSize() == 0);			// operator index SITE
    StringM1D v2(ARR_SZ1);					// initialization constructor, size only
    CHECK(v2.GetSize() == ARR_SZ1);			// GetSize method
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v2[*si1].GetSize() == ARR_SZ1);		// operator index SITE
    int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
        v2.SetValue(ii, StrOfI(ii));			// SetValue method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == StrOfI(ii));			// operator index
    v2 = StrOfI(32);					// operator = const char *
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == StrOfI(32));			// operator index read
    StringM1D v3(ARR_SZ1, StrOfI(34));			// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == StrOfI(34));			// operator index read

    StringM1D v4(ARR_SZ2);
    StringS1D sv1(ARR_SZ1), sv2(ARR_SZ1), sv3(ARR_SZ1), sv4(ARR_SZ1);

    v2 = v3 + StrOfI(4);				// operator + const char *
    CHECK(v2 == StrOfI(344));
    StringM1D v5 = v2 + v3;				// operator + StringM1D
    CHECK(v5 == StrOfI(34434));

    sv4 = StrOfI(3);
    for (ii = 0; ii < ARR_SZ1; ii++) {
	sv1[ii] = StrOfI(ii + 1);
	sv2[ii] = StrOfI(((ii + 1) * 10) + 3);
	sv3[ii] = StrOfI(((ii + 1) * 100) + 33);
    }
    v2 = sv1;						// operator = StringS1D
    CHECK(v2 == sv1);
    v2 += sv4;						// operator += StringS1D
    CHECK(v2 == sv2);
    v3 = v2 + sv4;					// operator + StringS1D
    CHECK(v3 == sv3);
    
    v2 = StrOfI(10);
    v3 = StrOfI(11);
    v5 = StrOfI(12);
    StringM1D v6(ARR_SZ1, StrOfI(11));
    CHECK((v6 == StrOfI(10)) == false);			// operator == const char *
    CHECK((v6 == StrOfI(11)) == true);			// operator == const char *
    CHECK((v6 == StrOfI(12)) == false);			// operator == const char *
    CHECK((v6 != StrOfI(10)) == true);			// operator != const char *
    CHECK((v6 != StrOfI(11)) == false);			// operator != const char *
    CHECK((v6 != StrOfI(12)) == true);			// operator != const char *
    CHECK((v6 < StrOfI(10)) == false);			// operator < const char *
    CHECK((v6 < StrOfI(11)) == false);			// operator < const char *
    CHECK((v6 < StrOfI(12)) == true);			// operator < const char *
    CHECK((v6 <= StrOfI(10)) == false);			// operator <= const char *
    CHECK((v6 <= StrOfI(11)) == true);			// operator <= const char *
    CHECK((v6 <= StrOfI(12)) == true);			// operator <= const char *
    CHECK((v6 > StrOfI(10)) == true);			// operator > const char *
    CHECK((v6 > StrOfI(11)) == false);			// operator > const char *
    CHECK((v6 > StrOfI(12)) == false);			// operator > const char *
    CHECK((v6 >= StrOfI(10)) == true);			// operator >= const char *
    CHECK((v6 >= StrOfI(11)) == true);			// operator >= const char *
    CHECK((v6 >= StrOfI(12)) == false);			// operator >= const char *
    CHECK((v6 == v2) == false);				// operator == StringM1D
    CHECK((v6 == v3) == true);				// operator == StringM1D
    CHECK((v6 == v5) == false);				// operator == StringM1D
    CHECK((v6 != v2) == true);				// operator != StringM1D
    CHECK((v6 != v3) == false);				// operator != StringM1D
    CHECK((v6 != v5) == true);				// operator != StringM1D
    CHECK((v6 < v2) == false);				// operator < StringM1D
    CHECK((v6 < v3) == false);				// operator < StringM1D
    CHECK((v6 < v5) == true);				// operator < StringM1D
    CHECK((v6 <= v2) == false);				// operator <= StringM1D
    CHECK((v6 <= v3) == true);				// operator <= StringM1D
    CHECK((v6 <= v5) == true);				// operator <= StringM1D
    CHECK((v6 > v2) == true);				// operator > StringM1D
    CHECK((v6 > v3) == false);				// operator > StringM1D
    CHECK((v6 > v5) == false);				// operator > StringM1D
    CHECK((v6 >= v2) == true);				// operator >= StringM1D
    CHECK((v6 >= v3) == true);				// operator >= StringM1D
    CHECK((v6 >= v5) == false);				// operator >= StringM1D
    v1.Resize(1);
    v1 = StrOfI(11);
    CHECK((v6 == v1) == false);				// different sizes

    sv1 = StrOfI(10);
    sv2 = StrOfI(11);
    sv3 = StrOfI(12);
    CHECK((v6 == sv1) == false);			// operator == StringS1D
    CHECK((v6 == sv2) == true);				// operator == StringS1D
    CHECK((v6 == sv3) == false);			// operator == StringS1D
    CHECK((v6 != sv1) == true);				// operator != StringS1D
    CHECK((v6 != sv2) == false);			// operator != StringS1D
    CHECK((v6 != sv3) == true);				// operator != StringS1D
    CHECK((v6 < sv1) == false);				// operator < StringS1D
    CHECK((v6 < sv2) == false);				// operator < StringS1D
    CHECK((v6 < sv3) == true);				// operator < StringS1D
    CHECK((v6 <= sv1) == false);			// operator <= StringS1D
    CHECK((v6 <= sv2) == true);				// operator <= StringS1D
    CHECK((v6 <= sv3) == true);				// operator <= StringS1D
    CHECK((v6 > sv1) == true);				// operator > StringS1D
    CHECK((v6 > sv2) == false);				// operator > StringS1D
    CHECK((v6 > sv3) == false);				// operator > StringS1D
    CHECK((v6 >= sv1) == true);				// operator >= StringS1D
    CHECK((v6 >= sv2) == true);				// operator >= StringS1D
    CHECK((v6 >= sv3) == false);			// operator >= StringS1D

    v1.Resize(ARR_SZ1);
    v4.Resize(ARR_SZ1);

    StringM1D v7 = v3;					// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == StrOfI(11));
    v3 = StrOfI(9);
    CHECK(v7 == StrOfI(11));				// check smart copy
    CHECK(v3 == StrOfI(9));
    v1 = v6;						// operator = StringM1D
    CHECK(v1 == v6);
    CHECK(v1 == StrOfI(11));

    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (ii = 0; ii < ARR_SZ1; ii++)
	    v4[*si1][ii] = StrOfI(1 + ii);
    v5 = v4;
    v3 = StrOfI(3);

    v1 += StrOfI(9);					// operator += const char *
    CHECK(v6 == StrOfI(11));				// check smart copy
    CHECK(v1 == StrOfI(119));
    v4 += StrOfI(2);					// operator += const char *
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v4[ii] == StrOfI(((ii + 1) * 10) + 2));
    v1 += v6;						// operator += StringM1D
    CHECK(v1 == StrOfI(11911));
    v4 += v3;						// operator += StringM1D
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v4[ii] == StrOfI(((ii + 1) * 100) + 23));

    v1.Resize(ARR_SZ2, 0);
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (ii = 0; ii < ARR_SZ2; ii++)
	     v1[*si1][ii] = StrOfI(ii);
    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;

    IntM startM(sstart),stopM(sstop);

    v2 = v1.Slice(startM, stopM);
    CHECK(v2.GetSize() == ARR_SZ1);
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK_EQUAL(StrOfI(ii + sstart), v2[ii]);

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
        CHECK_EQUAL(StrOfI(ii + sstart)     , v2[SITE_1][ii]);
        CHECK_EQUAL(StrOfI((ii + sstart)+10), v2[SITE_2][ii]);
        CHECK_EQUAL(StrOfI((ii + sstart)+15), v2[SITE_3][ii]);
        CHECK_EQUAL(StrOfI((ii + sstart)+20), v2[SITE_4][ii]);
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
	CHECK_EQUAL(StrOfI(ii + sstart), v2[ii]);

    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize() == ARR_SZ1);			// Slice method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == StrOfI(ii + sstart));

    int nsites = 0;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	nsites++;
    
    StringM1D v9(16);
    v3 = StrOfI(60);
    CHECK(v2.AnyEqual(StrOfI(sstart + 2)) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(StrOfI(6)) == false);			// AnyEqual method
    CHECK(v2.AnyEqual(StringS1D(ARR_SZ1, StrOfI(sstart + 2))) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(StringS1D(ARR_SZ1, StrOfI(6))) == false);		// AnyEqual method
    CHECK(v2.AnyEqual(StringM1D(ARR_SZ1, StrOfI(sstart + 2))) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(StringM1D(ARR_SZ1, StrOfI(6))) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual(StrOfI(142)) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual(StrOfI(60)) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(StringS1D(ARR_SZ1, StrOfI(142))) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(StringS1D(ARR_SZ1, StrOfI(60))) == false);	// AllNotEqual method
    CHECK(v2.AllNotEqual(StringM1D(ARR_SZ1, StrOfI(142))) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(StringM1D(ARR_SZ1, StrOfI(60))) == false);	// AllNotEqual method
    CHECK(v2.AnyLess(StrOfI(sstart + 1)) == true);		// AnyLess method
    CHECK(v3.AnyLess(StrOfI(1)) == false);			// AnyLess method
    CHECK(v2.AnyLess(StringS1D(ARR_SZ1, StrOfI(sstart + 1))) == true);	// AnyLess method
    CHECK(v3.AnyLess(StringS1D(ARR_SZ1, StrOfI(5))) == false);		// AnyLess method
    CHECK(v2.AnyLess(StringM1D(ARR_SZ1, StrOfI(sstart + 1))) == true);	// AnyLess method
    CHECK(v3.AnyLess(StringM1D(ARR_SZ1, StrOfI(5))) == false);		// AnyLess method
    CHECK(v2.AnyLessOrEqual(StrOfI(sstart)) == true);		// AnyLessOrEqual method
    CHECK(v3.AnyLessOrEqual(StrOfI(59)) == false);		// AnyLessOrEqual method
    CHECK(v2.AnyLessOrEqual(StringS1D(ARR_SZ1, StrOfI(sstart))) == true);	// AnyLessOrEqual method
    CHECK(v3.AnyLessOrEqual(StringS1D(ARR_SZ1, StrOfI(59))) == false);	// AnyLessOrEqual method
    CHECK(v2.AnyLessOrEqual(StringM1D(ARR_SZ1, StrOfI(sstart))) == true);	// AnyLessOrEqual method
    CHECK(v3.AnyLessOrEqual(StringM1D(ARR_SZ1, StrOfI(59))) == false);	// AnyLessOrEqual method
    CHECK(v2.AnyGreater(StrOfI(sstop - 1)) == true);		// AnyGreater method
    CHECK(v2.AnyGreater(StrOfI(sstop)) == false);		// AnyGreater method
    CHECK(v2.AnyGreater(StringS1D(ARR_SZ1, StrOfI(sstop - 1))) == true);	// AnyGreater method
    CHECK(v2.AnyGreater(StringS1D(ARR_SZ1, StrOfI(sstop))) == false);	// AnyGreater method
    CHECK(v2.AnyGreater(StringM1D(ARR_SZ1, StrOfI(sstop - 1))) == true);	// AnyGreater method
    CHECK(v2.AnyGreater(StringM1D(ARR_SZ1, StrOfI(sstop))) == false);	// AnyGreater method
    CHECK(v2.AnyGreaterOrEqual(StrOfI(sstop)) == true);		// AnyGreaterOrEqual method
    CHECK(v3.AnyGreaterOrEqual(StrOfI(61)) == false);		// AnyGreaterOrEqual method
    CHECK(v2.AnyGreaterOrEqual(StringS1D(ARR_SZ1, StrOfI(sstop))) == true);	// AnyGreaterOrEqual method
    CHECK(v3.AnyGreaterOrEqual(StringS1D(ARR_SZ1, StrOfI(61))) == false);	// AnyGreaterOrEqual method
    CHECK(v2.AnyGreaterOrEqual(StringM1D(ARR_SZ1, StrOfI(sstop))) == true);	// AnyGreaterOrEqual method
    CHECK(v3.AnyGreaterOrEqual(StringM1D(ARR_SZ1, StrOfI(61))) == false);	// AnyGreaterOrEqual method

    v4.Resize(ARR_SZ1);
    v4 = StrOfI(ARR_SZ1);
    StringS1D sv5(ARR_SZ1, StrOfI(ARR_SZ1));
    CHECK(CountNum(true, v2.Equal(StrOfI(ARR_SZ1))) == nsites);			// Equal method
    CHECK(CountNum(true, v2.Equal(sv5)) == nsites);				// Equal method
    CHECK(CountNum(true, v2.Equal(v4)) == nsites);				// Equal method
    CHECK(CountNum(true, v2.NotEqual(StrOfI(ARR_SZ1))) == nsites * (ARR_SZ1 - 1));	// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(sv5)) == nsites * (ARR_SZ1 - 1));		// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(v4)) == nsites * (ARR_SZ1 - 1));		// NotEqual method
    CHECK(CountNum(true, v2.Less(StrOfI(ARR_SZ1))) == nsites * (ARR_SZ1 / 2));		// Less method
    CHECK(CountNum(true, v2.Less(sv5)) == nsites * (ARR_SZ1 / 2));		// Less method
    CHECK(CountNum(true, v2.Less(v4)) == nsites * (ARR_SZ1 / 2));		// Less method
    CHECK(CountNum(true, v2.LessOrEqual(StrOfI(ARR_SZ1))) == nsites * ((ARR_SZ1 / 2) + 1));	// LessOrEqual method
    CHECK(CountNum(true, v2.LessOrEqual(sv5)) == nsites * ((ARR_SZ1 / 2) + 1));	// LessOrEqual method
    CHECK(CountNum(true, v2.LessOrEqual(v4)) == nsites * ((ARR_SZ1 / 2) + 1));	// LessOrEqual method
    CHECK(CountNum(true, v2.Greater(StrOfI(ARR_SZ1))) == nsites * ((ARR_SZ1 / 2) - 1));	// Greater method
    CHECK(CountNum(true, v2.Greater(sv5)) == nsites * ((ARR_SZ1 / 2) - 1));	// Greater method
    CHECK(CountNum(true, v2.Greater(v4)) == nsites * ((ARR_SZ1 / 2) - 1));	// Greater method
    CHECK(CountNum(true, v2.GreaterOrEqual(StrOfI(ARR_SZ1))) == nsites * (ARR_SZ1 / 2));// GreaterOrEqual method
    CHECK(CountNum(true, v2.GreaterOrEqual(sv5)) == nsites * (ARR_SZ1 / 2));	// GreaterOrEqual method
    CHECK(CountNum(true, v2.GreaterOrEqual(v4)) == nsites * (ARR_SZ1 / 2));	// GreaterOrEqual method


    StringM1D v10(ARR_SZ1,"Hello, world!");
    CHECK_EQUAL(13,v10.Length());
    v10[SITE_1][0].Replace(0,5,"Goodbye");
    CHECK(!(v10.Length() == 13));
    CHECK(v10.AllNotEqual("Hello... world!") == true);

    v10.Erase();
    CHECK_EQUAL(0,v10.Length());
    v10.Insert(0,"Hello again, world!");
    CHECK_EQUAL(19,v10.Length());
    IntM pos1(0);
    IntM len1(0);
    StringM str1("", 8);
    pos1[SITE_1] = 0;
    len1[SITE_1] = 5;
    str1[SITE_1] = "Goodbye";

    pos1[SITE_2] = 5;
    len1[SITE_2] = 6;
    str1[SITE_2] = "";

    pos1[SITE_3] = 13;
    len1[SITE_3] = 5;
    str1[SITE_3] = "Fred";

    v10.Replace(pos1,len1,str1);

    CHECK_EQUAL("Goodbye again, world!", v10[SITE_1]);
    CHECK_EQUAL("Hello, world!", v10[SITE_2]);
    CHECK_EQUAL("Hello again, Fred!", v10[SITE_3]);


    StringM1D v11 = StringS1D(19,"42");
    CHECK_EQUAL("42",v11);
    CHECK_EQUAL(19,v11.GetSize());
    v11[SITE_1][18] = "5";
    CHECK_EQUAL("42",v11[SITE_1][0]);
    CHECK(!(v11[SITE_1][18] == "42"));
    CHECK_EQUAL("5",v11[SITE_1][18]);
    v11[SITE_1] = "24";
    CHECK_EQUAL("24",v11[SITE_1][0]);
    CHECK_EQUAL("24",v11[SITE_1][18]);

    v1 = StringS1D(10,"5");
    CHECK_EQUAL("5",v1);
    CHECK_EQUAL(10,v1.GetSize());
    v1[SITE_1][9] = "42";
    CHECK_EQUAL("5",v1[SITE_1][0]);
    CHECK(!(v1[SITE_1][9] == "5"));
    CHECK_EQUAL("42",v1[SITE_1][9]);
    v1[SITE_1] = "24";
    CHECK_EQUAL("24",v1[SITE_1][0]);
    CHECK_EQUAL("24",v1[SITE_1][9]);


							// MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 == v2) != (v1 != v2));
    CHECK((v1 < v2) == false);
    CHECK((v1 <= v2) == false);
    CHECK((v1 > v2) == false);
    CHECK((v1 >= v2) == false);
    StringM1D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);
}

TEST(StringS1DTests)
{
    StringS1D v1;					// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    StringS1D v2(ARR_SZ1);					// initialization constructor, size only
    CHECK(v2.GetSize() == ARR_SZ1);			// GetSize method
    int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
	v2[ii] = StrOfI(ii);				// operator index assignment
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == StrOfI(ii));
    v2 = StrOfI(32);					// operator = StringS
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == StrOfI(32));			// operator index read
    StringS1D v3(ARR_SZ1, StrOfI(34));			// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == StrOfI(34));			// operator index read

    CHECK((v2 == v3) == false);				// operator == StringS1D
    CHECK((v3 == StrOfI(33)) == false);			// operator == StringS
    CHECK(v2 != v3);					// operator != StringS1D
    CHECK(v3 != StrOfI(33));				// operator != StringS

    v1.Resize(ARR_SZ2);					// Resize method, no initialization
    CHECK(v1.GetSize() == ARR_SZ2);

    v2 = StrOfI(10);
    v3 = StrOfI(11);
    StringS1D v5(ARR_SZ1, StrOfI(12));
    StringS1D v6(ARR_SZ1, StrOfI(11));
    CHECK((v6 == StrOfI(10)) == false);			// operator == StringS
    CHECK((v6 == StrOfI(11)) == true);			// operator == StringS
    CHECK((v6 == StrOfI(12)) == false);			// operator == StringS
    CHECK((v6 != StrOfI(10)) == true);			// operator != StringS
    CHECK((v6 != StrOfI(11)) == false);			// operator != StringS
    CHECK((v6 != StrOfI(12)) == true);			// operator != StringS
    CHECK((v6 < StrOfI(10)) == false);			// operator < StringS
    CHECK((v6 < StrOfI(11)) == false);			// operator < StringS
    CHECK((v6 < StrOfI(12)) == true);			// operator < StringS
    CHECK((v6 <= StrOfI(10)) == false);			// operator <= StringS
    CHECK((v6 <= StrOfI(11)) == true);			// operator <= StringS
    CHECK((v6 <= StrOfI(12)) == true);			// operator <= StringS
    CHECK((v6 > StrOfI(10)) == true);			// operator > StringS
    CHECK((v6 > StrOfI(11)) == false);			// operator > StringS
    CHECK((v6 > StrOfI(12)) == false);			// operator > StringS
    CHECK((v6 >= StrOfI(10)) == true);			// operator >= StringS
    CHECK((v6 >= StrOfI(11)) == true);			// operator >= StringS
    CHECK((v6 >= StrOfI(12)) == false);			// operator >= StringS
    CHECK((v6 == v2) == false);				// operator == StringS1D
    CHECK((v6 == v3) == true);				// operator == StringS1D
    CHECK((v6 == v5) == false);				// operator == StringS1D
    CHECK((v6 != v2) == true);				// operator != StringS1D
    CHECK((v6 != v3) == false);				// operator != StringS1D
    CHECK((v6 != v5) == true);				// operator != StringS1D
    CHECK((v6 < v2) == false);				// operator < StringS1D
    CHECK((v6 < v3) == false);				// operator < StringS1D
    CHECK((v6 < v5) == true);				// operator < StringS1D
    CHECK((v6 <= v2) == false);				// operator <= StringS1D
    CHECK((v6 <= v3) == true);				// operator <= StringS1D
    CHECK((v6 <= v5) == true);				// operator <= StringS1D
    CHECK((v6 > v2) == true);				// operator > StringS1D
    CHECK((v6 > v3) == false);				// operator > StringS1D
    CHECK((v6 > v5) == false);				// operator > StringS1D
    CHECK((v6 >= v2) == true);				// operator >= StringS1D
    CHECK((v6 >= v3) == true);				// operator >= StringS1D
    CHECK((v6 >= v5) == false);				// operator >= StringS1D
    v1 = StrOfI(11);
    CHECK((v6 == v1) == false);				// different sizes

    v1.Resize(ARR_SZ1);
    StringS1D v4(ARR_SZ1);

    StringS1D v7 = v3;
    CHECK(v7 == v3);
    CHECK(v7 == StrOfI(11));
    v3 = StrOfI(9);
    CHECK(v7 == StrOfI(11));				// check smart copy
    CHECK(v3 == StrOfI(9));
    v1 = v6;						// operator = StringS1D
    CHECK(v1 == v6);
    CHECK(v1 == StrOfI(11));

    for (ii = 0; ii < ARR_SZ1; ii++)
	v4[ii] = StrOfI(1 + ii);
    v5 = v4;
    v3 = StrOfI(3);

    v1 += StrOfI(9);					// operator += StringS
    CHECK(v6 == StrOfI(11));				// check smart copy
    CHECK(v1 == StrOfI(119));
    v4 += StrOfI(2);					// operator += StringS
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v4[ii] == StrOfI(((ii + 1) * 10) + 2));

    v1.Resize(ARR_SZ2, 0);
    for (ii = 0; ii < ARR_SZ2; ii++)
	v1[ii] = StrOfI(ii);
    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;
    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize() == ARR_SZ1);			// Slice method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == StrOfI(ii + sstart));

    const StringS1D v8 = v1;
    RStringS1DIter ri1;					// read iterator
    int cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ++ri1)		// Begin, End, operator ++
	CHECK(*ri1 == StrOfI(cnt++));
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); --ri1)		// RBegin, REnd, operator --
	CHECK(*ri1 == StrOfI(cnt--));
    cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ri1 += 4) {	// Begin, End, operator +=
	CHECK(*ri1 == StrOfI(cnt));
	cnt += 4;
    }
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); ri1 -= 4) {	// Begin, End, operator -=
	CHECK(*ri1 == StrOfI(cnt));
	cnt -= 4;
    }

    v4.Resize(ARR_SZ2);
    cnt = 234;
    RWStringS1DIter wi1;
    for (wi1 = v4.Begin(); !wi1.End(); ++wi1)		// Begin, End, operator ++
	*wi1 = StrOfI(cnt++); 
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v4[ii] == StrOfI(234 + ii));
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v8[ii] == StrOfI(ii));			// check smart copy

    StringS1D v9(16);
    cnt = 1;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	// should make 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768
	*wi1 = StrOfI(cnt); 
	cnt *= 2;
    }
    // cout << "v9 = " << v9 << endl;
							// recursive iterators
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += atoi((const char *)*wi1);
	for (RWStringS1DIter wi2 = wi1; !wi2.End(); ++wi2)
	   cnt += atoi((const char *)*wi2);
    }
    CHECK(cnt == 1048576);
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += atoi((const char *)*wi1);
	for (RWStringS1DIter wi2 = wi1; !wi2.End(); --wi2)
	   cnt += atoi((const char *)*wi2);
    }
    CHECK(cnt == 196589);

    v3 = StrOfI(20);
    CHECK(v2.AnyEqual(StrOfI(sstart + 2)) == true);		// AnyEqual method
    CHECK(v3.AnyEqual(StrOfI(6)) == false);			// AnyEqual method
    CHECK(v2.AllNotEqual(StrOfI(142)) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual(StrOfI(20)) == false);			// AllNotEqual method
    CHECK(v2.AnyLess(StrOfI(sstart + 1)) == true);		// AnyLess method
    CHECK(v3.AnyLess(StrOfI(1)) == false);			// AnyLess method
    CHECK(v2.AnyLessOrEqual(StrOfI(sstart)) == true);		// AnyLessOrEqual method
    CHECK(v3.AnyLessOrEqual(StrOfI(19)) == false);		// AnyLessOrEqual method
    CHECK(v2.AnyGreater(StrOfI(sstop - 1)) == true);		// AnyGreater method
    CHECK(v2.AnyGreater(StrOfI(sstop)) == false);		// AnyGreater method
    CHECK(v2.AnyGreaterOrEqual(StrOfI(sstop)) == true);		// AnyGreaterOrEqual method
    CHECK(v3.AnyGreaterOrEqual(StrOfI(21)) == false);		// AnyGreaterOrEqual method

    v4.Resize(ARR_SZ1);
    v4 = StrOfI(ARR_SZ1);
    CHECK(CountNum(true, v2.Equal(StrOfI(ARR_SZ1))) == 1);			// Equal method
    CHECK(CountNum(true, v2.Equal(v4)) == 1);					// Equal method
    CHECK(CountNum(true, v2.NotEqual(StrOfI(ARR_SZ1))) == (ARR_SZ1 - 1));	// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(v4)) == (ARR_SZ1 - 1));			// NotEqual method
    CHECK(CountNum(true, v2.Less(StrOfI(ARR_SZ1))) == (ARR_SZ1 / 2));		// Less method
    CHECK(CountNum(true, v2.Less(v4)) == (ARR_SZ1 / 2));			// Less method
    CHECK(CountNum(true, v2.LessOrEqual(StrOfI(ARR_SZ1))) == ((ARR_SZ1 / 2) + 1));	// LessOrEqual method
    CHECK(CountNum(true, v2.LessOrEqual(v4)) == ((ARR_SZ1 / 2) + 1));		// LessOrEqual method
    CHECK(CountNum(true, v2.Greater(StrOfI(ARR_SZ1))) == ((ARR_SZ1 / 2) - 1));	// Greater method
    CHECK(CountNum(true, v2.Greater(v4)) == ((ARR_SZ1 / 2) - 1));		// Greater method
    CHECK(CountNum(true, v2.GreaterOrEqual(StrOfI(ARR_SZ1))) == (ARR_SZ1 / 2));	// GreaterOrEqual method
    CHECK(CountNum(true, v2.GreaterOrEqual(v4)) == (ARR_SZ1 / 2));		// GreaterOrEqual method


    StringS1D v10(10, "Hello, world!");
    CHECK_EQUAL(13,v10.Length());
    v10[0].Replace(0,5,"Goodbye");
    CHECK(!(v10.Length() == 13));
    CHECK(v10.AllNotEqual("Hello... world!") == true);

    v10.Erase();
    CHECK_EQUAL(0,v10.Length());
    v10.Insert(0,"Hello again, world!");
    CHECK_EQUAL(19,v10.Length());
    IntS pos1(0);
    IntS len1(0);
    StringS str1("", 8);

    pos1 = 13;
    len1 = 5;
    str1 = "Fred";

    v10.Replace(pos1,len1,str1);

    CHECK_EQUAL("Hello again, Fred!", v10);

							// MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 == v2) != (v1 != v2));
    CHECK((v1 < v2) == false);
    CHECK((v1 <= v2) == false);
    CHECK((v1 > v2) == false);
    CHECK((v1 >= v2) == false);
    StringS1D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);
}

// ***************************************************************************** 

TEST(StringSTests)
{
    StringS v1;
    CHECK(v1.Valid() == true);
    CHECK(v1.Length() == 0);
    v1 = "Hello there";					// operator = const char *
    CHECK(v1 == "Hello there");	// operator == const char *
    StringS v2 = v1 + " again";				// operator + const char *
    CHECK(v2 == "Hello there again");
    CHECK(v2.Length() == 17);	// Length method
    v1 += " still";					// operator += const char *
    CHECK(v1 == "Hello there still");
    CHECK(v2.Length() == 17);
    v1 = NULL;						// safety test
    CHECK(v1.Valid() == true);
    CHECK(v1.Length() == 0);
    StringS v3 = v2;					// operator = StringS
    CHECK(v2 == v3);		// operator == StringS
    v1 = " you fool";
    StringS v4 = v2 + v1;				// operator + StringS
    CHECK(v4 == "Hello there again you fool");
    v2 += v1;						// operator += StringS
    CHECK(v2 == "Hello there again you fool");
    CHECK(v3 == "Hello there again");
    CHECK(v4 == "Hello there again you fool");

    v1 = "Fred";
    CHECK(v1 != "Fredd");			// operator != const char *
    CHECK(v1 != "Fre");			// operator != const char *
    CHECK(v1 < "Fredd");			// operator < const char *
    CHECK((v1 < "Fred") == false);	// operator < const char *
    CHECK(v1 <= "Fredd");			// operator <= const char *
    CHECK(v1 <= "Fred");			// operator <= const char *
    CHECK((v1 <= "Fre") == false);	// operator <= const char *
    CHECK(v1 > "Fre");			// operator > const char *
    CHECK((v1 > "Fred") == false);	// operator > const char *
    CHECK(v1 >= "Fre");			// operator >= const char *
    CHECK(v1 >= "Fred");			// operator >= const char *
    CHECK((v1 >= "Fredd") == false);	// operator >= const char *
    v2 = "Fre";
    v3 = "Fredd";
    v4 = v1;
    CHECK(v1 != v3);			// operator != StringS
    CHECK(v1 != v2);			// operator != StringS
    CHECK(v1 < v3);			// operator < StringS
    CHECK((v1 < v4) == false);		// operator < StringS
    CHECK(v1 <= v3);			// operator <= StringS
    CHECK(v1 <= v4);			// operator <= StringS
    CHECK((v1 <= v2) == false);		// operator <= StringS
    CHECK(v1 > v2);			// operator > StringS
    CHECK((v1 > v4) == false);		// operator > StringS
    CHECK(v1 >= v2);			// operator >= StringS
    CHECK(v1 >= v4);			// operator >= StringS
    CHECK((v1 >= v3) == false);		// operator >= StringS
    v1 = "again";
    v2 = "there ";
    v3 = "hello ";
    v4 = "still";
    v1.Insert(0, v2);						// Insert StringS
    CHECK(v1 == "there again");
    v1.Insert(0, v3);
    CHECK(v1 == "hello there again");
    int pos = -1;
    int len = v1.Length();
    for (int ii = 0; ii < len; ii++) {
	if (v1[ii] == 'a') {					// operator index
	    pos = ii;
	    break;
	}
    }
    CHECK(pos > 0);
    IntS Pos = v1.Find("again");				// Find
    CHECK((int)Pos == pos);
    v2 = "again";
    Pos = v1.RFind(v2);						// RFind
    CHECK((int)Pos == pos);
    v1.Replace(pos, 5, v4);					// Replace
    CHECK(v1 == "hello there still");
    v4 = v1.Substring(Pos, 5);					// Substring
    CHECK(v4 == "still");
    v1.Erase(Pos - 1, 6);					// Erase
    CHECK(v1 == "hello there");
    v1.Erase();							// Erase
    CHECK(v1.Valid() == true);
    CHECK(v1.Length() == 0);

    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 == v2) != (v1 != v2));
    CHECK((v1 < v2) == false);
    CHECK((v1 <= v2) == false);
    CHECK((v1 > v2) == false);
    CHECK((v1 >= v2) == false);
    StringS vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v1 = "Hello World!";
    v1[5] = '_';
    CHECK_EQUAL(StringS("Hello_World!"),v1);
    const StringS v6 = v1;
    v1[5] = ' ';
    char c1 = v6[5];
    CHECK_EQUAL('_',c1);

    StringS v7,v8;
    v7 = "ABC123";
    v8 = v7;
    v7.Replace(0,3,"XYZ");
    CHECK_EQUAL(StringS("XYZ123"),v7);
    CHECK_EQUAL(StringS("ABC123"),v8);
    v8 = v7;
    v7.Erase(0,3);
    CHECK_EQUAL(StringS("123"),v7);
    CHECK_EQUAL(StringS("XYZ123"),v8);
    v8 = v7;
    v7.Insert(0,"ABC");
    CHECK_EQUAL(StringS("ABC123"),v7);
    CHECK_EQUAL(StringS("123"),v8);
    v8 = v7;
    v7.Erase();
    CHECK_EQUAL(StringS(""),v7);
    CHECK_EQUAL(StringS("ABC123"),v8);

    StringS v9("", 42);
    utl_StringS * v9ptr = (utl_StringS*)utl_BackDoor(v9).GetRawPtr();
    CHECK_EQUAL(42,v9ptr->GetValueReference().capacity());
    v9.Insert(0,"Testing 1 2 3");
    CHECK_EQUAL(42,v9ptr->GetValueReference().capacity());
}
// ***************************************************************************** 

TEST(StringMTests)
{
    SiteIter site;
    StringM v1;
    CHECK(v1.Valid() == true);
    CHECK(v1.Length() == 0);
    v1 = "Hello there";					// operator = const char *
    CHECK(v1 == "Hello there");	// operator == const char *
    StringM v2 = v1 + " again";				// operator + const char *
    CHECK(v2 == "Hello there again");
    CHECK(v2.Length() == 17);	// Length method
    v1 += " still";					// operator += const char *
    CHECK(v1 == "Hello there still");
    CHECK(v2.Length() == 17);
    v1 = NULL;						// safety test
    CHECK(v1.Valid() == true);
    CHECK(v1.Length() == 0);
    StringM v3 = v2;					// operator = StringS
    CHECK(v2 == v3);		// operator == StringM
    v1 = " you fool";
    StringM v4 = v2 + v1;				// operator + StringS
    CHECK(v4 == "Hello there again you fool");
    v2 += v1;						// operator += StringM
    CHECK(v2 == "Hello there again you fool");
    CHECK(v3 == "Hello there again");
    CHECK(v4 == "Hello there again you fool");

    v1 = "Fred";
    CHECK(v1 != "Fredd");			// operator != const char *
    CHECK(v1 != "Fre");			// operator != const char *
    CHECK(v1 < "Fredd");			// operator < const char *
    CHECK((v1 < "Fred") == false);	// operator < const char *
    CHECK(v1 <= "Fredd");			// operator <= const char *
    CHECK(v1 <= "Fred");			// operator <= const char *
    CHECK((v1 <= "Fre") == false);	// operator <= const char *
    CHECK(v1 > "Fre");			// operator > const char *
    CHECK((v1 > "Fred") == false);	// operator > const char *
    CHECK(v1 >= "Fre");			// operator >= const char *
    CHECK(v1 >= "Fred");			// operator >= const char *
    CHECK((v1 >= "Fredd") == false);	// operator >= const char *
    v2 = "Fre";
    v3 = "Fredd";
    v4 = v1;
    CHECK(v1 != v3);			// operator != StringM
    CHECK(v1 != v2);			// operator != StringM
    CHECK(v1 < v3);			// operator < StringM
    CHECK((v1 < v4) == false);		// operator < StringM
    CHECK(v1 <= v3);			// operator <= StringM
    CHECK(v1 <= v4);			// operator <= StringM
    CHECK((v1 <= v2) == false);		// operator <= StringM
    CHECK(v1 > v2);			// operator > StringM
    CHECK((v1 > v4) == false);		// operator > StringM
    CHECK(v1 >= v2);			// operator >= StringM
    CHECK(v1 >= v4);			// operator >= StringM
    CHECK((v1 >= v3) == false);		// operator >= StringM
    v1 = "again";
    v2 = "there ";
    v3 = "hello ";
    v4 = "still";
    v1.Insert(IntM(0), v2);						// Insert StringM
    CHECK(v1 == "there again");
    v1.Insert(IntM(0), v3);
    CHECK(v1 == "hello there again");
    int pos = -1;
    IntM len = v1.Length();
    for (int ii = 0; ii < len[SITE_1]; ii++) {
	if (v1[SITE_1][ii] == 'a') {					// operator index
	    pos = ii;
	    break;
	}
    }
    CHECK(pos > 0);
    IntM Pos = v1.Find("again");				// Find
    for (site = ActiveSites.Begin(); !site.End(); ++site)
    	CHECK(Pos[*site] == pos);
    v2 = "again";
    Pos = v1.RFind(v2);						// RFind
    for (site = ActiveSites.Begin(); !site.End(); ++site)
    	CHECK(Pos[*site] == pos);
    v1.Replace(IntM(pos), IntM(5), v4);					// Replace
    CHECK(v1 == "hello there still");
    v4 = v1.Substring(Pos, IntM(5));					// Substring
    CHECK(v4 == "still");
    v1.Erase(Pos - 1, IntM(6));					// Erase
    CHECK(v1 == "hello there");
    v1.Erase();							// Erase
    CHECK(v1.Valid() == true);
    CHECK(v1.Length() == 0);

    v1 = "SITE_1";
    v1[SITE_2] = "SITE_2";
    v1[SITE_3] = "SITE_3";
    v1[SITE_4] = "SITE_4";
    CHECK((v1 != "SITE_1") == true);				// != is the opposite of ==
    CHECK((v1 == "SITE_1") == false);				// all must be equal
    CHECK((v1 != "SITE_1") != (v1 == "SITE_1"));	        // != is the opposite of ==
    CHECK(v1.AnyEqual("SITE_1"));
    CHECK(v1.AnyEqual("SITE_2"));
    CHECK(v1.AnyEqual("SITE_3"));
    CHECK(v1.AnyEqual("SITE_4"));
    CHECK(v1.AnyEqual("SITE_5") == false);
    CHECK(v1.AllNotEqual("SITE_5"));
    CHECK(v1.AllNotEqual("SITE_6"));
    CHECK(v1.AllNotEqual("SITE_7"));
    CHECK(v1.AllNotEqual("SITE_8"));
    CHECK(v1.AllNotEqual("SITE_9"));
    CHECK((v1 > "SITE_1") == false);				// all must be greater
    CHECK(v1.AnyGreater("SITE_3"));
    CHECK(v1.AnyGreater("SITE_4") == false);
    CHECK((v1 >= "SITE_1"));					// all must be greater or equal
    CHECK(v1.AnyGreaterOrEqual("SITE_4"));
    CHECK((v1 <= "SITE_4"));					// all must be less or equal
    CHECK(v1.AnyLessOrEqual("SITE_1"));
    CHECK((v1 < "SITE_4") == false);				// all must be less
    CHECK(v1.AnyLess("SITE_2"));
    CHECK(v1.AnyLess("SITE_1") == false);


    StringM v5("Hello, world!", 30);
    CHECK_EQUAL(13,v5.Length());
    v5[SITE_1].Replace(0,5,"Goodbye");
    CHECK(!(v5.Length() == 13));
    CHECK(v5.AllNotEqual("Hello... world!") == true);

    v5.Erase();
    CHECK_EQUAL(0,v5.Length());
    v5.Insert(0,"Hello again, world!");
    CHECK_EQUAL(19,v5.Length());
    IntM pos1(0);
    IntM len1(0);
    StringM str1("", 8);
    pos1[SITE_1] = 0;
    len1[SITE_1] = 5;
    str1[SITE_1] = "Goodbye";

    pos1[SITE_2] = 5;
    len1[SITE_2] = 6;
    str1[SITE_2] = "";

    pos1[SITE_3] = 13;
    len1[SITE_3] = 5;
    str1[SITE_3] = "Fred";

    v5.Replace(pos1,len1,str1);

    CHECK_EQUAL("Goodbye again, world!", v5[SITE_1]);
    CHECK_EQUAL("Hello, world!", v5[SITE_2]);
    CHECK_EQUAL("Hello again, Fred!", v5[SITE_3]);


    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 == v2) != (v1 != v2));
    CHECK((v1 < v2) == false);
    CHECK((v1 <= v2) == false);
    CHECK((v1 > v2) == false);
    CHECK((v1 >= v2) == false);
    StringM vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    StringM v6("", 42);
    for (site = ActiveSites.Begin(); !site.End(); ++site)
    {
        utl_StringS * v6ptr = (utl_StringS*)utl_BackDoor(v6[*site]).GetRawPtr();
        CHECK_EQUAL(42,v6ptr->GetValueReference().capacity());
    }
    v6.Insert(IntM(0),StringM("Testing 1 2 3"));
    for (site = ActiveSites.Begin(); !site.End(); ++site)
    {
        utl_StringS * v6ptr = (utl_StringS*)utl_BackDoor(v6[*site]).GetRawPtr();
        CHECK_EQUAL(42,v6ptr->GetValueReference().capacity());
    }
}

// ***************************************************************************** 

TEST(StringSLTests)
{
    StringSL v1(10);					// initialization constructor
    CHECK(v1.GetSize() == 10);
    StringSL v2(10, StrOfI(23));				// initialization constructor
    CHECK(v2.GetSize() == 10);
    int ii = 0;
    for (int ii = 0; ii < 10; ii++)
	CHECK(v2[ii] == StrOfI(23));				// operator index read
    CHECK(v2 == StrOfI(23));                                    // operator == int
    CHECK((v2 == StrOfI(22)) == false);                         // operator == int
    CHECK(v2 < StrOfI(24));                                     // operator < int
    CHECK((v2 < StrOfI(22)) == false);                          // operator < int
    CHECK(v2 <= StrOfI(24));                                    // operator <= int
    CHECK(v2 <= StrOfI(23));                                    // operator <= int
    CHECK((v2 <= StrOfI(22)) == false);                         // operator <= int
    CHECK(v2 > StrOfI(22));                                     // operator > int
    CHECK((v2 > StrOfI(24)) == false);                          // operator > int
    CHECK(v2 >= StrOfI(22));                                    // operator >= int
    CHECK(v2 >= StrOfI(23));                                    // operator >= int
    CHECK((v2 >= StrOfI(24)) == false);                         // operator >= int
    for (int ii = 0; ii < 10; ii++)
	v1[ii] = StrOfI(ii);					// operator index write
    for (int ii = 0; ii < 10; ii++)
	CHECK(v1[ii] == StrOfI(ii));
    StringSL v3 = v1;					// copy constructor
    CHECK(v1 == v3);					// operator == StringSL
    CHECK(v1 >= v3);					// operator >= StringSL
    CHECK(v3 <= v1);					// operator <= StringSL
    for (int ii = 0; ii < 10; ii++)
	CHECK(v3[ii] == StrOfI(ii));
    v1[2] = StrOfI(20);
    for (int ii = 0; ii < 10; ii++)
	CHECK(v3[ii] == StrOfI(ii));			// test smart copy
    CHECK((v1 == v3) == false);				// operator == StringSL
    CHECK(v1 != v3);					// operator != StringSL
    CHECK(v3 < v1);					// operator < StringSL
    CHECK(v3 <= v1);					// operator <= StringSL
    CHECK(v1 > v3);					// operator > StringSL
    CHECK(v1 >= v3);					// operator >= StringSL
    v1[2] = StrOfI(2);
    CHECK(v1 == v3);					// operator == StringSL

    v2 = StrOfI(44);					// operator = StringS
    CHECK(v2.GetSize() == 1);
    v2 += StrOfI(45);					// operator += StringS
    CHECK(v2.GetSize() == 2);
    CHECK(v2[0] == StrOfI(44));
    CHECK(v2[1] == StrOfI(45));
    CHECK(v2.Empty() == false);				// Empty method
    v2.PushFront(StrOfI(43));				// PushFront method
    CHECK(v2.GetSize() == 3);
    CHECK(v2[0] == StrOfI(43));
    CHECK(v2[1] == StrOfI(44));
    CHECK(v2[2] == StrOfI(45));
    CHECK(v2.PopBack() == StrOfI(45));			// PopBack method
    CHECK(v2.GetSize() == 2);
    CHECK(v2.PopFront() == StrOfI(43));			// PopFront method
    CHECK(v2.GetSize() == 1);
    CHECK(v2.Front() == StrOfI(44));			// Front method
    CHECK(v2.Back() == StrOfI(44));			// Back method
    v2 -= StrOfI(44);					// operator -= StringS
    CHECK(v2.Empty());					// Empty method
    v2 += v1;						// operator += StringSL
    CHECK(v1 == v2);
    v2 -= v1;						// operator -= StringSL
    CHECK(v2.Empty());					// Empty method
    v2 = StrOfI(22);
    v2.PushBack(StrOfI(23));				// PushBack StringS method
    CHECK(v2.GetSize() == 2);
    CHECK(v2[0] == StrOfI(22));
    CHECK(v2[1] == StrOfI(23));
    v2.PushBack(v1);					// PushBack StringS method
    CHECK(v2.GetSize() == 12);
    v3 = v1[5];
    v3 += v1[6];
    v2 -= v3;
    CHECK(v2.GetSize() == 10); 
    StringSLIter it1;
    int cnt = 0;
    for (it1 = v3.Begin(); !it1.End(); ++it1)		// Begin and End methods, iterator operator ++
	CHECK(*it1 == v3[cnt++]);
    CHECK(cnt == v3.GetSize());
    cnt = 0;
    for (StringSLIter it2 = v2.Begin(); !it2.End(); it2 += 2)	// Begin and End methods, iterator operator +=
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
	v3 += StrOfI(ii);
    cnt = 0;
    int sum = 0;
    for (it1 = v3.Begin(); !it1.End(); ++it1) {
	for (StringSLIter it3 = it1; !it3.End(); ++it3) {	// nested iterators
	    cnt++;
	    sum += atoi((const char *)*it3);
	}
    }
    CHECK(cnt == 55);
    CHECK(sum == 330);

    CHECK(v3.Find(StrOfI(3)) == 3);
    CHECK(v3.Find(StrOfI(8)) == 8);
    CHECK(v3.RFind(StrOfI(2)) == 2);
    CHECK(v3.RFind(StrOfI(7)) == 7);
    CHECK(v3.Count(StrOfI(8)) == 1);
    v3 += StrOfI(3);
    v3 += StrOfI(5);
    v3 += StrOfI(8);
    CHECK(v3.Find(StrOfI(3), 4) == 10);
    CHECK(v3.RFind(StrOfI(8)) == 12);
    CHECK(v3.RFind(StrOfI(8), 11) == 8);
    CHECK(v3.Count(StrOfI(3)) == 2);

    v1.Erase();
    v2.Erase();
    v3.Erase();
    StringSL v4;
    for (ii = 0; ii < 10; ii++) {
	v1 += StrOfI(9 - ii);
	v2 += StrOfI(9 - ii);
	v3 += StrOfI(9 - ii);
	v4 += StrOfI(9 - ii);
    }
    for (ii = 0; ii < 10; ii++) {
	v1 += StrOfI(ii + 5);
	v2 += StrOfI(ii + 5);
	v3 += StrOfI(ii + 5);
	v4 += StrOfI(ii + 5);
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
    CHECK((v1 == v2) != (v1 != v2));
    CHECK((v1 < v2) == false);
    CHECK((v1 <= v2) == false);
    CHECK((v1 > v2) == false);
    CHECK((v1 >= v2) == false);
    StringSL vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);
}

// ***************************************************************************** 

TEST(StringMLTests)
{
    StringML v1(10);					// initialization constructor
    CHECK(v1.GetSize() == 10);
    StringML v2(10, StrOfI(23));			// initialization constructor
    CHECK(v2.GetSize() == 10);
    int ii = 0;
    SiteIter si1;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (ii = 0; ii < 10; ii++)
	    CHECK(v2[*si1][ii] == StrOfI(23));		// operator site index
    for (ii = 0; ii < 10; ii++)
	CHECK(v2[ii] == StrOfI(23));			// operator index for read
    StringSL comp1(10, StrOfI(23));
    CHECK(v2 == StrOfI(23));				// operator == const char *
    CHECK((v2 == StrOfI(22)) == false);			// operator == const char *
    CHECK(v2 == comp1);					// operator == StringSL
    CHECK(v2 < StrOfI(24));				// operator < const char *
    CHECK((v2 < comp1) == false);			// operator < StringSL
    CHECK((v2 < StrOfI(22)) == false);			// operator < const char *
    CHECK(v2 <= StrOfI(24));				// operator <= const char *
    CHECK(v2 <= StrOfI(23));				// operator <= const char *
    CHECK(v2 <= comp1);					// operator <= StringSL
    CHECK((v2 <= StrOfI(22)) == false);			// operator <= const char *
    CHECK(v2 > StrOfI(22));				// operator > const char *
    CHECK((v2 > StrOfI(24)) == false);			// operator > const char *
    CHECK((v2 > comp1) == false);			// operator > StringSL
    CHECK(v2 >= StrOfI(22));				// operator >= const char *
    CHECK(v2 >= StrOfI(23));				// operator >= const char *
    CHECK(v2 >= comp1);					// operator >= StringSL
    CHECK((v2 >= StrOfI(24)) == false);			// operator >= const char *
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (ii = 0; ii < 10; ii++)
	    v1[*si1][ii] = StrOfI(ii);			// operator index write
    CHECK(v1 == v1[SITE_1]);				// operator == StringSL
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (ii = 0; ii < 10; ii++)
	    CHECK(v1[*si1][ii] == StrOfI(ii));
    StringML v3 = v1;					// copy constructor
    CHECK(v1 == v3);					// operator == StringML
    CHECK(v1 >= v3);					// operator >= StringML
    CHECK(v3 <= v1);					// operator <= StringML
    for (ii = 0; ii < 10; ii++)
	CHECK(v3[ii] == StrOfI(ii));
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	v1[*si1][2] = StrOfI(20);
    for (ii = 0; ii < 10; ii++)
	CHECK(v3[ii] == StrOfI(ii));			// test smart copy
    CHECK((v1 == v3) == false);				// operator == StringML
    CHECK(v1 != v3);					// operator != StringML
    CHECK(v3 < v1);					// operator < StringML
    CHECK(v3 <= v1);					// operator <= StringML
    CHECK(v1 > v3);					// operator > StringML
    CHECK(v1 >= v3);					// operator >= StringML
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	v1[*si1][2] = StrOfI(2);
    CHECK(v1 == v3);					// operator == StringML

    v2 = StringS(StrOfI(44));					// operator = const char *
    CHECK(v2.GetSize() == 1);
    v2 += StrOfI(45);					// operator += const char *
    CHECK(v2.GetSize() == 2);
    CHECK(v2[0] == StrOfI(44));
    CHECK(v2[1] == StrOfI(45));
    CHECK(v2.Empty() == false);				// Empty method
    v2.PushFront(StrOfI(43));				// PushFront method
    CHECK(v2.GetSize() == 3);
    CHECK(v2[0] == StrOfI(43));
    CHECK(v2[1] == StrOfI(44));
    CHECK(v2[2] == StrOfI(45));
    CHECK(v2.PopBack() == StrOfI(45));			// PopBack method
    CHECK(v2.GetSize() == 2);
    CHECK(v2.PopFront() == StrOfI(43));			// PopFront method
    CHECK(v2.GetSize() == 1);
    CHECK(v2.Front() == StrOfI(44));			// Front method
    CHECK(v2.Back() == StrOfI(44));			// Back method
    v2 -= StrOfI(44);					// operator -= const char *
    CHECK(v2.Empty() == true);				// Empty method
    v2 += v1;						// operator += StringML
    CHECK(v1 == v2);
    v2 -= v1;						// operator -= StringML
    CHECK(v2.Empty() == true);				// Empty method
    v2 = StrOfI(22);
    v2.PushBack(StrOfI(23));				// PushBack const char * method
    CHECK(v2.GetSize() == 2);
    CHECK(v2[0] == StrOfI(22));
    CHECK(v2[1] == StrOfI(23));
    v2.PushBack(v1);					// PushBack const char * method
    CHECK(v2.GetSize() == 12);
    v3 = v1[5];
    v3 += v1[6];
    v2 -= v3;
    CHECK(v2.GetSize() == 10); 
    StringSLIter it1;
    IntM vsize = v3.GetSize();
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
	v3 += StrOfI(ii);
    //cnt = 0;

    CHECK(v3.Find(StrOfI(3)) == 3);
    CHECK(v3.Find(StrOfI(8)) == 8);
    CHECK(v3.RFind(StrOfI(2)) == 2);
    CHECK(v3.RFind(StrOfI(7)) == 7);
    CHECK(v3.Count(StrOfI(8)) == 1);
    v3 += StrOfI(3);
    v3 += StrOfI(5);
    v3 += StrOfI(8);
    CHECK(v3.Find(StrOfI(3), 4) == 10);
    CHECK(v3.RFind(StrOfI(8)) == 12);
    CHECK(v3.RFind(StrOfI(8), 11) == 8);
    CHECK(v3.Count(StrOfI(3)) == 2);

    v1.Erase();
    v2.Erase();
    v3.Erase();
    StringML v4;
    for (ii = 0; ii < 10; ii++) {
	v1 += StrOfI(9 - ii);
	v2 += StrOfI(9 - ii);
	v3 += StrOfI(9 - ii);
	v4 += StrOfI(9 - ii);
    }
    for (ii = 0; ii < 10; ii++) {
	v1 += StrOfI(ii + 5);
	v2 += StrOfI(ii + 5);
	v3 += StrOfI(ii + 5);
	v4 += StrOfI(ii + 5);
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
	comp1 += StrOfI(ii);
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
    v2[SITE_2] += StrOfI(11);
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
    comp1 += StrOfI(11);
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
    comp1 -= StrOfI(8);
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
    CHECK((v1 == v2) != (v1 != v2));
    CHECK((v1 < v2) == false);
    CHECK((v1 <= v2) == false);
    CHECK((v1 > v2) == false);
    CHECK((v1 >= v2) == false);
    StringML vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);
}

// ***************************************************************************** 

TEST(StringConstructTest)
{
    StringS s1("s1"); CHECK_EQUAL("s1",s1);
    StringM m1("m1"); CHECK_EQUAL("m1",m1);

    StringS1D s1d1(10,"s1d1");  CHECK_EQUAL("s1d1"  ,s1d1);
    StringS1D s1d2(10,s1);      CHECK_EQUAL("s1"    ,s1d2);

    StringM1D m1d1(10,"m1d1");  CHECK_EQUAL("m1d1"  ,m1d1);
    StringM1D m1d2(10,s1);      CHECK_EQUAL("s1"    ,m1d2);
    StringM1D m1d3(s1d1);       CHECK_EQUAL("s1d1"  ,m1d3);

    StringS2D s2d1(10,10,"s2d1");   CHECK_EQUAL("s2d1"  ,s2d1);
    StringS2D s2d2(10,10,s1);       CHECK_EQUAL("s1"    ,s2d2);

    StringM2D m2d1(10,10,"m2d1");   CHECK_EQUAL("m2d1"  ,m2d1);
    StringM2D m2d2(10,10,s1);       CHECK_EQUAL("s1"    ,m2d2);
    StringM2D m2d3(s2d1);           CHECK_EQUAL("s2d1"  ,m2d3);
}

// ***************************************************************************** 

StringS gs = StrOfI(23);
StringM gm(StrOfI(27));
StringS1D gs1d(ARR_SZ1, StrOfI(29));
StringM1D gm1d(ARR_SZ1, StrOfI(31));
StringSL gsl(ARR_SZ1, StrOfI(33));
StringML gml(ARR_SZ1, StrOfI(37));

TEST(GlobalVarTest)
{
    CHECK(gs == StrOfI(23));
    CHECK(gm == StrOfI(27));
    CHECK(gs1d.GetSize() == ARR_SZ1);
    CHECK(gs1d == StrOfI(29));
    CHECK(gm1d.GetSize() == ARR_SZ1);
    CHECK(gm1d == StrOfI(31));
    CHECK(gsl.GetSize() == ARR_SZ1);
    CHECK(gsl == StrOfI(33));
    CHECK(gml.GetSize() == ARR_SZ1);
    CHECK(gml == StrOfI(37));
}

// ***************************************************************************** 

#if 0
TEST(SVOffset)
{
    const int ARR_DIM1 = 20;
    const int ARR_DIM2 = 20;

    // S1D
    StringS1D s1d1(ARR_DIM1);
    for(int ii = 0; ii < ARR_DIM1; ++ii)
        s1d1[ii] = StrOfI(ii);

    for(int ii = 0; ii < ARR_DIM1; ++ii)
        CHECK_EQUAL(StrOfI(ii),s1d1[ii]);

    for(int oi = 0; oi < ARR_DIM1/2; ++oi)
    {
        s1d1.SetOffset(oi);
        CHECK_EQUAL(oi,s1d1.GetOffset());
        for(int ii = 0; ii < ARR_DIM1/2; ++ii)
            CHECK_EQUAL(StrOfI(oi+ii),s1d1[ii]);
    }

    // M1D
    StringM1D m1d1(ARR_DIM1);
    for(int ii = 0; ii < ARR_DIM1; ++ii)
    {
        m1d1[SITE_1][ii] = StrOfI(ii);
        m1d1[SITE_2][ii] = StrOfI(ii);
        m1d1[SITE_3][ii] = StrOfI(ii);
        m1d1[SITE_4][ii] = StrOfI(ii);
    }

    for(int ii = 0; ii < ARR_DIM1; ++ii)
    {
        StringS val = StrOfI(ii);
        CHECK_EQUAL(val,m1d1[ii]);
        CHECK_EQUAL(val,m1d1[ii][SITE_1]);
        CHECK_EQUAL(val,m1d1[ii][SITE_2]);
        CHECK_EQUAL(val,m1d1[ii][SITE_3]);
        CHECK_EQUAL(val,m1d1[ii][SITE_4]);
        CHECK_EQUAL(val,m1d1[SITE_1][ii]);
        CHECK_EQUAL(val,m1d1[SITE_2][ii]);
        CHECK_EQUAL(val,m1d1[SITE_3][ii]);
        CHECK_EQUAL(val,m1d1[SITE_4][ii]);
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
            StringS val = StrOfI(oi + ii);
            CHECK_EQUAL(val,m1d1[ii]);
            CHECK_EQUAL(val,m1d1[ii][SITE_1]);
            CHECK_EQUAL(val,m1d1[ii][SITE_2]);
            CHECK_EQUAL(val,m1d1[ii][SITE_3]);
            CHECK_EQUAL(val,m1d1[ii][SITE_4]);
            CHECK_EQUAL(val,m1d1[SITE_1][ii]);
            CHECK_EQUAL(val,m1d1[SITE_2][ii]);
            CHECK_EQUAL(val,m1d1[SITE_3][ii]);
            CHECK_EQUAL(val,m1d1[SITE_4][ii]);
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
    StringS2D s2d1(ARR_DIM1, ARR_DIM2);
    for(int xx = 0; xx < ARR_DIM1; ++xx)
        for(int yy = 0; yy < ARR_DIM2; ++yy)
            s2d1[xx][yy] = StrOfI(xx);

    for(int xx = 0; xx < ARR_DIM1; ++xx)
    {
        StringS val = StrOfI(xx);
        CHECK_EQUAL(val,s2d1[xx]);
        for(int yy = 0; yy < ARR_DIM2; ++yy)
            CHECK_EQUAL(val,s2d1[xx][yy]);
    }

    for(int oi = 0; oi < ARR_DIM1/2; ++oi)
    {
        s2d1.SetOffset(oi);
        CHECK_EQUAL(oi,s2d1.GetOffset());
        for(int xx = 0; xx < ARR_DIM1/2; ++xx)
        {
            StringS val = StrOfI(oi + xx);
            CHECK_EQUAL(val,s2d1[xx]);
            for(int yy = 0; yy < ARR_DIM2; ++yy)
                CHECK_EQUAL(val,s2d1[xx][yy]);
        }
    }

    s2d1.SetOffset(0);
    s2d1[0].SetOffset(1);
    CHECK_EQUAL(0,s2d1.GetOffset());
    CHECK_EQUAL(0,s2d1[0].GetOffset());

    for(int xx = 0; xx < ARR_DIM1; ++xx)
        for(int yy = 0; yy < ARR_DIM2; ++yy)
            s2d1[xx][yy] = StrOfI(xx * 100 + yy);

    s2d1.SetOffset(1,1);
    CHECK_EQUAL(0,s2d1.GetOffset());
    CHECK_EQUAL(1,s2d1[0].GetOffset());

    for(int oi = 0; oi < ARR_DIM1/2; ++oi)
    {
        s2d1.SetOffset(1, oi);
        CHECK_EQUAL(oi,s2d1.GetOffset(1));
        for(int xx = 0; xx < ARR_DIM1; ++xx)
        {
            int val = xx * 100 + oi;
            CHECK_EQUAL(oi,s2d1[xx].GetOffset());
            for(int yy = 0; yy < ARR_DIM2/2; ++yy)
                CHECK_EQUAL(StrOfI(val + yy),s2d1[xx][yy]);
        }
    }

    // M2D
    StringM2D m2d1(ARR_DIM1, ARR_DIM2);
    for(int xx = 0; xx < ARR_DIM1; ++xx)
        for(int yy = 0; yy < ARR_DIM2; ++yy)
        {
            m2d1[SITE_1][xx][yy] = StrOfI(xx);
            m2d1[SITE_2][xx][yy] = StrOfI(xx);
            m2d1[SITE_3][xx][yy] = StrOfI(xx);
            m2d1[SITE_4][xx][yy] = StrOfI(xx);
        }

    for(int xx = 0; xx < ARR_DIM1; ++xx)
    {
        CHECK_EQUAL(StrOfI(xx),m2d1[xx]);
        CHECK_EQUAL(StrOfI(xx),m2d1[xx]);
        CHECK_EQUAL(StrOfI(xx),m2d1[xx][SITE_1]);
        CHECK_EQUAL(StrOfI(xx),m2d1[xx][SITE_2]);
        CHECK_EQUAL(StrOfI(xx),m2d1[xx][SITE_3]);
        CHECK_EQUAL(StrOfI(xx),m2d1[xx][SITE_4]);
        CHECK_EQUAL(StrOfI(xx),m2d1[SITE_1][xx]);
        CHECK_EQUAL(StrOfI(xx),m2d1[SITE_2][xx]);
        CHECK_EQUAL(StrOfI(xx),m2d1[SITE_3][xx]);
        CHECK_EQUAL(StrOfI(xx),m2d1[SITE_4][xx]);
        for(int yy = 0; yy < ARR_DIM2; ++yy)
        {
            StringS val(StrOfI(xx));
            CHECK_EQUAL(val,m2d1[xx][yy]);
            CHECK_EQUAL(val,m2d1[SITE_1][xx][yy]);
            CHECK_EQUAL(val,m2d1[SITE_2][xx][yy]);
            CHECK_EQUAL(val,m2d1[SITE_3][xx][yy]);
            CHECK_EQUAL(val,m2d1[SITE_4][xx][yy]);
            CHECK_EQUAL(val,m2d1[xx][yy][SITE_1]);
            CHECK_EQUAL(val,m2d1[xx][yy][SITE_2]);
            CHECK_EQUAL(val,m2d1[xx][yy][SITE_3]);
            CHECK_EQUAL(val,m2d1[xx][yy][SITE_4]);
            CHECK_EQUAL(val,m2d1[xx][SITE_1][yy]);
            CHECK_EQUAL(val,m2d1[xx][SITE_2][yy]);
            CHECK_EQUAL(val,m2d1[xx][SITE_3][yy]);
            CHECK_EQUAL(val,m2d1[xx][SITE_4][yy]);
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
            StringS val(StrOfI(oi + xx));
            CHECK_EQUAL((const char *)val,m2d1[xx]);
            CHECK_EQUAL(val,m2d1[xx][SITE_1]);
            CHECK_EQUAL(val,m2d1[xx][SITE_2]);
            CHECK_EQUAL(val,m2d1[xx][SITE_3]);
            CHECK_EQUAL(val,m2d1[xx][SITE_4]);
            CHECK_EQUAL(val,m2d1[SITE_1][xx]);
            CHECK_EQUAL(val,m2d1[SITE_2][xx]);
            CHECK_EQUAL(val,m2d1[SITE_3][xx]);
            CHECK_EQUAL(val,m2d1[SITE_4][xx]);
            for(int yy = 0; yy < ARR_DIM2; ++yy)
            {
                CHECK_EQUAL(val,m2d1[xx][yy]);
                CHECK_EQUAL(val,m2d1[SITE_1][xx][yy]);
                CHECK_EQUAL(val,m2d1[SITE_2][xx][yy]);
                CHECK_EQUAL(val,m2d1[SITE_3][xx][yy]);
                CHECK_EQUAL(val,m2d1[SITE_4][xx][yy]);
                CHECK_EQUAL(val,m2d1[xx][yy][SITE_1]);
                CHECK_EQUAL(val,m2d1[xx][yy][SITE_2]);
                CHECK_EQUAL(val,m2d1[xx][yy][SITE_3]);
                CHECK_EQUAL(val,m2d1[xx][yy][SITE_4]);
                CHECK_EQUAL(val,m2d1[xx][SITE_1][yy]);
                CHECK_EQUAL(val,m2d1[xx][SITE_2][yy]);
                CHECK_EQUAL(val,m2d1[xx][SITE_3][yy]);
                CHECK_EQUAL(val,m2d1[xx][SITE_4][yy]);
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
            StringS val(StrOfI(xx * 100 + yy));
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
            int val = xx * 100 + oi;
            CHECK_EQUAL(oi,m2d1[xx].GetOffset());
            for(int yy = 0; yy < ARR_DIM2/2; ++yy)
            {
                StringS ival(StrOfI(val + yy));
                CHECK_EQUAL(ival,m2d1[SITE_1][xx][yy]);
                CHECK_EQUAL(ival,m2d1[SITE_1][xx][yy]);
                CHECK_EQUAL(ival,m2d1[SITE_2][xx][yy]);
                CHECK_EQUAL(ival,m2d1[SITE_3][xx][yy]);
                CHECK_EQUAL(ival,m2d1[SITE_4][xx][yy]);
                CHECK_EQUAL(ival,m2d1[xx][yy][SITE_1]);
                CHECK_EQUAL(ival,m2d1[xx][yy][SITE_2]);
                CHECK_EQUAL(ival,m2d1[xx][yy][SITE_3]);
                CHECK_EQUAL(ival,m2d1[xx][yy][SITE_4]);
                CHECK_EQUAL(ival,m2d1[xx][SITE_1][yy]);
                CHECK_EQUAL(ival,m2d1[xx][SITE_2][yy]);
                CHECK_EQUAL(ival,m2d1[xx][SITE_3][yy]);
                CHECK_EQUAL(ival,m2d1[xx][SITE_4][yy]);
            }
        }
    }
}
#endif

template<class T>
void DoOpTests(T & obj)
{
    IMPORT_UT_CONTEXT();

    StringS s1("s1"),s2("abc"),s3("xyz");
    obj = s1;

    CHECK_EQUAL(true,  obj.AnyEqual(s1));
    CHECK_EQUAL(false, obj.AllNotEqual(s1));
    CHECK_EQUAL(false, obj.AnyLess(s1));
    CHECK_EQUAL(true,  obj.AnyLessOrEqual(s1));
    CHECK_EQUAL(false, obj.AnyGreater(s1));
    CHECK_EQUAL(true,  obj.AnyGreaterOrEqual(s1));

    CHECK_EQUAL(true,  obj.Equal(s1));
    CHECK_EQUAL(false, obj.NotEqual(s1));
    CHECK_EQUAL(false, obj.Less(s1));
    CHECK_EQUAL(true,  obj.LessOrEqual(s1));
    CHECK_EQUAL(false, obj.Greater(s1));
    CHECK_EQUAL(true,  obj.GreaterOrEqual(s1));

    CHECK(obj == s1);
    CHECK(obj == "s1");
    CHECK(obj != s2);
    CHECK(obj != "abc");

    CHECK(obj <= s1);
    CHECK(obj >= s1);
    CHECK(obj < s3);
    CHECK(obj > s2);

    obj += s1;

    obj = "c1";
    CHECK(obj == "c1");

}

TEST(StringSOpVersions)
{
    StringM1D m1d1(1);
    StringM2D m2d1(1,1);
    DoOpTests(m1d1);
    DoOpTests(m2d1);
}

TEST(BuildAStringS)
{
    StringS s1 = "Hello";
    StringS s2 = s1 + ", " + "world";

    CHECK_EQUAL("Hello, world", s2);
    IntS i1 = 5;
    s2 = s1 + " " + i1;
    CHECK_EQUAL("Hello 5", s2);
    s2 = i1 + s1;
    CHECK_EQUAL("5Hello", s2);
    s2 = "Hello " + s1;
    CHECK_EQUAL("Hello Hello", s2);
    s2 = s1 + " Hello";
    CHECK_EQUAL("Hello Hello", s2);
    s2 = "Hello " + i1;
    CHECK_EQUAL("Hello 5", s2);
    s2 = i1 + " Hello";
    CHECK_EQUAL("5 Hello", s2);
    
}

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

