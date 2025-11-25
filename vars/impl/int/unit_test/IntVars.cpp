// ****************************** Unison ***************************************
// svars_test.cpp
// Unit test code for structured variables
// ****************************** Unison ***************************************

#include <Unison.h>		// global definitions 

#include <BaseObjSupport.h>
#include <unit_test/LtxSutMacros.h>

using namespace std;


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

timeval tv;

void start_timer ()
    {gettimeofday(&tv, NULL);}
    
float stop_timer ()
{
    timeval tve;
    gettimeofday(&tve, NULL);
    return tve.tv_sec - tv.tv_sec + float(tve.tv_usec - tv.tv_usec)/1e6;
} 

TEST(SliceTests)
{
    cout.setf (ios::unitbuf);

    IntM1D v1(10,0);
    for(int it = 0; it < 10; ++it)
        v1.SetValue(it,IntM(it));
    IntM1D v2;

    v2 = v1.Slice(3,6);

    for(int it = 0; it < 3; ++it)
        CHECK_EQUAL(3+it,v2[it]);

    v2[SITE_1][0] = 5;
    {
        IntM1D v3 = v1.Slice(3,6);
        v3[SITE_2][0] = 6;
        CHECK_EQUAL(3, v1[SITE_2][3]);
        IntM1DRef r1 = v1.Slice(3,6);
        r1[SITE_2][0] = 6;
        CHECK_EQUAL(6, v1[SITE_2][3]);
    }


    v1[SITE_2][3] = 3;

    for(int it = 1; it < 10; ++it)
        CHECK_EQUAL(it,v1[it]);

    IntM start(3),stop(6);

    start[SITE_1] += 1;
    stop[SITE_1] += 1;

    v2 = v1.Slice(start,stop);

    for(int it = 0; it < 3; ++it)
    {
        CHECK_EQUAL(4+it,v2[SITE_1][it]);
        CHECK_EQUAL(3+it,v2[SITE_2][it]);
        CHECK_EQUAL(3+it,v2[SITE_3][it]);
        CHECK_EQUAL(3+it,v2[SITE_4][it]);
    }

    for(int it = 0; it < 10; ++it)
        CHECK_EQUAL(it,v1[it]);

    v2 = v1.Slice(3,6);

    for(int it = 0; it < 3; ++it)
        CHECK_EQUAL(3+it,v2[it]);

    for(int it = 0; it < 10; ++it)
        CHECK_EQUAL(it,v1[it]);



    IntS2D s2d(10,10,0);
    IntS1D s1d = s2d[0];

    s2d[0][0] = 42;
    s1d[0] = 1;
    CHECK_EQUAL(42,s2d[0][0]);
    CHECK_EQUAL(1,s1d[0]);

    s1d = s2d[1];
    CHECK_EQUAL(42,s2d[0][0]);

    IntS1D s1d2;
    s1d2 = s2d[0];
    s1d2[0] = 10;

    CHECK_EQUAL(42,s2d[0][0]);

    {
        IntS2D s2d(10,10);
        CHECK_EQUAL(100,s2d.GetSize(0));
        CHECK_EQUAL(10,s2d.GetSize(1));
        CHECK_EQUAL(10,s2d.GetSize(2));
    
        IntS1D s1d(10,10);
        CHECK_EQUAL(10,s1d.GetSize(0));
        CHECK_EQUAL(10,s1d);
    }
}

// ***************************************************************************** 
#define NUM_LOOPS	100000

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

TEST(IntM2DTests)
{
    IntM2D v1;						// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    CHECK(v1.GetSize(1) == 0);				// GetSize(dim) method
    CHECK(v1.GetSize(2) == 0);				// GetSize(dim) method
    SiteIter si1;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v1[*si1].GetSize() == 0);			// operator index SITE
    IntM2D v2(ARR22_SZ1, ARR21_SZ1);			// initialization constructor, size only
    CHECK(v2.GetSize() == (ARR22_SZ1 * ARR21_SZ1));	// GetSize method
    CHECK(v2.GetSize(1) == ARR21_SZ1);			// GetSize(dim) method
    CHECK(v2.GetSize(2) == ARR22_SZ1);			// GetSize(dim) method
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v2[*si1].GetSize() == (ARR22_SZ1 * ARR21_SZ1));		// operator index SITE
    int ii = 0;
    for (ii = 0; ii < ARR22_SZ1; ii++)
	v2.SetValue(ii, IntM1D(ARR21_SZ1, ii));		// SetValue method
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v2[ii] == ii);				// operator index
    v2 = 32;						// operator = int
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v2[ii] == 32);				// operator index read
    IntM2D v3(ARR22_SZ1, ARR21_SZ1, 34);		// initialization constructor, size and value
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v3[ii] == 34);				// operator index read

    ++v2;						// operator ++ post
    ++v2;						// operator ++ pre
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v2[ii] == 34);
    CHECK(v2 == v3);					// operator == IntM2D
    CHECK(v2 == 34);					// operator == int
    --v3;						// operator -- post
    --v3;						// operator -- pre
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v3[ii] == 32);
    CHECK((v2 == v3) == false);				// operator == IntM2D
    CHECK((v3 == 34) == false);				// operator == int
    CHECK(v2 != v3);					// operator != IntM2D
    CHECK(v3 != 34);					// operator != int

    v1.Resize(ARR22_SZ2, ARR21_SZ2);			// Resize method, no initialization
    CHECK(v1.GetSize(1) == ARR21_SZ2);
    CHECK(v1.GetSize(2) == ARR22_SZ2);
    v1 = 1;
    IntM2D v4 = ~v1;					// operator ~
    CHECK(v4 == -2);
    v1 = +v4;						// operator +
    CHECK(v1 == -2);
    v1 = -v4;						// operator -
    CHECK(v1 == 2);

    IntS2D sv1(ARR22_SZ1, ARR21_SZ1), sv2(ARR22_SZ1, ARR21_SZ1), sv3(ARR22_SZ1, ARR21_SZ1), sv4(ARR22_SZ1, ARR21_SZ1);
    v2 = v3 + 4;					// operator + int
    CHECK(v2 == 36);
    IntM2D v5 = v2 + v3;				// operator + IntM2D
    CHECK(v5 == 68);
    v2 = v5 - 33;					// operator - int
    CHECK(v2 == 35);
    v3 = v5 - v2;					// operator - IntM2D
    CHECK(v3 == 33);

    v2 = sv2 = 10;
    v3 = sv3 = 5;
    v5 = v2 * 8;					// operator * int
    CHECK(v5 == 80);
    v5 = v2 * v3;					// operator * IntM2D
    CHECK(v5 == 50);
    v3 = v5 / 25;					// operator / int
    CHECK(v3 == 2);
    v5 = v2 / v3;					// operator / IntM2D
    CHECK(v5 == 5);
    v3 = v2 % 7;					// operator % int
    CHECK(v3 == 3);
    sv1 = 7;
    v3 = v2 % sv1;					// operator % IntS2D
    CHECK(v3 == 3);
    v5 = v2 % v3;					// operator % IntM2D
    CHECK(v5 == 1);

    v2 = 0x80;
    v5 = v2 << 4;					// operator << int
    CHECK(v5 == 0x800);
    v3 = v5 >> 3;					// operator >> int
    CHECK(v3 == 0x100);
    sv3 = 3;
    v5 = v2 << sv3;					// operator << IntS2D
    CHECK(v5 == 0x400);
    v5 = v2 >> sv3;					// operator >> IntS2D
    CHECK(v5 == 0x10);
    v3 = 3;
    v5 = v2 << v3;					// operator << IntM2D
    CHECK(v5 == 0x400);
    v5 = v2 >> v3;					// operator >> IntM2D
    CHECK(v5 == 0x10);

    v2 = 0x777;
    v5 = v2 & 0x70;					// operator & int
    CHECK(v5 == 0x70);
    sv1 = 0x70;
    v3 = v2 & sv1;					// operator & IntS2D
    CHECK(v3 == 0x70);
    v3 = v2 & v5;					// operator & IntM2D
    CHECK(v3 == 0x70);
    v2 = v3 ^ 0x31;					// operator ^ int
    CHECK(v2 == 0x41);
    sv1 = 0x70;
    v3 = v2 ^ sv1;					// operator ^ IntS2D
    CHECK(v3 == 0x31);
    v3 = v2 ^ v5;					// operator ^ IntM2D
    CHECK(v3 == 0x31);
    v2 = v5 | 0x7;					// operator | int
    CHECK(v2 == 0x77);
    sv1 = 0x7000;
    v3 = v2 | sv1;					// operator | IntS2D
    CHECK(v3 == 0x7077);
    v5 = 0x7000;
    v3 = v2 | v5;					// operator | IntM2D
    CHECK(v3 == 0x7077);

    for (ii = 0; ii < ARR22_SZ1; ii++) {
	sv1[ii] = ii + 1;
	sv2[ii] = ii + 2;
	sv3[ii] = ii + 3;
	sv4[ii] = ii + 4;
    }
    v2 = sv1;						// operator = IntS2D
    CHECK(v2 == sv1);
    v2 += sv4;						// operator += IntS2D
    v2 -= sv2;						// operator -= IntS2D
    CHECK(v2 == sv3);
    v3 = v2 + sv3;					// operator + IntS2D
    v2 = v3 - sv4;					// operator - IntS2D
    CHECK(v2 == sv2);
    v3 = 10;
    v3 *= sv1;						// operator *= IntS2D
    v3 += 10;
    v3 /= sv2;						// operator /= IntS2D
    CHECK(v3 == 10);
    v5 = 11;
    v2 = v5 * sv2;					// operator * IntS2D
    v3 = v2 + 11;
    v2 = v3 / sv3;					// operator / IntS2D
    CHECK(v2 == 11);
    
    v2 = 10;
    v3 = 11;
    v5 = 12;
    IntM2D v6(ARR22_SZ1, ARR21_SZ1, 11);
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
    CHECK((v6 == v2) == false);				// operator == IntM2D
    CHECK((v6 == v3) == true);				// operator == IntM2D
    CHECK((v6 == v5) == false);				// operator == IntM2D
    CHECK((v6 != v2) == true);				// operator != IntM2D
    CHECK((v6 != v3) == false);				// operator != IntM2D
    CHECK((v6 != v5) == true);				// operator != IntM2D
    CHECK((v6 < v2) == false);				// operator < IntM2D
    CHECK((v6 < v3) == false);				// operator < IntM2D
    CHECK((v6 < v5) == true);				// operator < IntM2D
    CHECK((v6 <= v2) == false);				// operator <= IntM2D
    CHECK((v6 <= v3) == true);				// operator <= IntM2D
    CHECK((v6 <= v5) == true);				// operator <= IntM2D
    CHECK((v6 > v2) == true);				// operator > IntM2D
    CHECK((v6 > v3) == false);				// operator > IntM2D
    CHECK((v6 > v5) == false);				// operator > IntM2D
    CHECK((v6 >= v2) == true);				// operator >= IntM2D
    CHECK((v6 >= v3) == true);				// operator >= IntM2D
    CHECK((v6 >= v5) == false);				// operator >= IntM2D
    v1 = 11;
    CHECK((v6 == v1) == false);				// different sizes

    sv1 = 10;
    sv2 = 11;
    sv3 = 12;
    CHECK((v6 == sv1) == false);			// operator == IntS2D
    CHECK((v6 == sv2) == true);				// operator == IntS2D
    CHECK((v6 == sv3) == false);			// operator == IntS2D
    CHECK((v6 != sv1) == true);				// operator != IntS2D
    CHECK((v6 != sv2) == false);			// operator != IntS2D
    CHECK((v6 != sv3) == true);				// operator != IntS2D
    CHECK((v6 < sv1) == false);				// operator < IntS2D
    CHECK((v6 < sv2) == false);				// operator < IntS2D
    CHECK((v6 < sv3) == true);				// operator < IntS2D
    CHECK((v6 <= sv1) == false);			// operator <= IntS2D
    CHECK((v6 <= sv2) == true);				// operator <= IntS2D
    CHECK((v6 <= sv3) == true);				// operator <= IntS2D
    CHECK((v6 > sv1) == true);				// operator > IntS2D
    CHECK((v6 > sv2) == false);				// operator > IntS2D
    CHECK((v6 > sv3) == false);				// operator > IntS2D
    CHECK((v6 >= sv1) == true);				// operator >= IntS2D
    CHECK((v6 >= sv2) == true);				// operator >= IntS2D
    CHECK((v6 >= sv3) == false);			// operator >= IntS2D

    v1.Resize(ARR22_SZ1, ARR21_SZ1);
    v4.Resize(ARR22_SZ1, ARR21_SZ1);

    IntM2D v7 = v3;					// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == 11);
    v3 = 9;
    CHECK(v7 == 11);					// check smart copy
    CHECK(v3 == 9);
    v1 = v6;						// operator = IntM2D
    CHECK(v1 == v6);
    CHECK(v1 == 11);

    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (ii = 0; ii < ARR22_SZ1; ii++)
	    v4[*si1][ii] = 1 + ii;
    v5 = v4;
    v3 = 3;

    v1 += 9;						// operator += int
    CHECK(v6 == 11);					// check smart copy
    CHECK(v1 == 20);
    v4 += 2;						// operator += int
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v4[ii] == (ii + 3));
    v1 += v6;						// operator += IntM2D
    CHECK(v1 == 31);
    v4 += v3;						// operator += IntM2D
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v4[ii] == (ii + 6));

    v1 -= 6;						// operator -= int
    CHECK(v1 == 25);
    v1 -= v6;						// operator -= IntM2D
    CHECK(v1 == 14);
    v4 -= 1;						// operator -= int
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v4[ii] == (ii + 5));
    v4 -= v5;						// operator -= IntM2D
    CHECK(v4 == 4);

    v6 *= 4;						// operator *= int
    CHECK(v6 == 44);
    v6 *= v1;						// operator *= IntM2D
    CHECK(v6 == 616);
    
    v6 /= 4;						// operator /= int
    CHECK(v6 == 154);
    v6 /= v1;						// operator /= IntM2D
    CHECK(v6 == 11);

    v6 %= 6;						// operator %= int
    CHECK(v6 == 5);
    v6 %= v4;						// operator %= IntM2D
    CHECK(v6 == 1);
    v6 = 5;
    sv1 = 3;
    v6 %= sv1;						// operator %= IntS2D
    CHECK(v6 == 2);

    v2 = 0x80;
    v2 <<= 4;						// operator <<= int
    CHECK(v2 == 0x800);
    v2 >>= 3;						// operator >>= int
    CHECK(v2 == 0x100);
    v3 = 2;
    v4 = 6;
    v2 <<= v3;						// operator <<= IntM2D
    CHECK(v2 == 0x400);
    v2 >>= v4;						// operator >>= IntM2D
    CHECK(v2 == 0x10);
    sv1 = 5;
    sv2 = 4;
    v2 <<= sv1;						// operator <<= IntS2D
    CHECK(v2 == 0x200);
    v2 >>= sv2;						// operator >>= IntS2D
    CHECK(v2 == 0x20);
    
    v2 = 0x777;
    v3 = 0x777;
    v2 &= 0x70;						// operator &= int
    CHECK(v2 == 0x70);
    v3 &= v2;						// operator &= IntM2D
    CHECK(v3 == 0x70);
    v2 ^= 0x31;						// operator ^= int
    CHECK(v2 == 0x41);
    v2 ^= v3;						// operator ^= IntM2D
    CHECK(v2 == 0x31);
    v3 |= 0x7;						// operator |= int
    CHECK(v3 == 0x77);
    v5 = 0x7000;
    v3 |= v5;						// operator |= IntM2D
    CHECK(v3 == 0x7077);
    v2 = 0x777;
    sv1 = 0x70;
    v2 &= sv1;						// operator &= IntS2D
    CHECK(v2 == 0x70);
    sv2 = 0x31;
    v2 ^= sv2;						// operator ^= IntS2D
    CHECK(v2 == 0x41);
    v2 |= sv2;						// operator |= IntS2D
    CHECK(v2 == 0x71);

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
    CHECK(v2.AnyEqual(IntS2D(ARR22_SZ1, ARR21_SZ2, sstart + 2)) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(IntS2D(ARR22_SZ1, ARR21_SZ1, 6)) == false);		// AnyEqual method
    CHECK(v2.AnyEqual(IntM2D(ARR22_SZ1, ARR21_SZ2, sstart + 2)) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(IntM2D(ARR22_SZ1, ARR21_SZ1, 6)) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual(42) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual(20) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(IntS2D(ARR22_SZ1, ARR21_SZ2, 42)) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(IntS2D(ARR22_SZ1, ARR21_SZ1, 20)) == false);	// AllNotEqual method
    CHECK(v2.AllNotEqual(IntM2D(ARR22_SZ1, ARR21_SZ2, 42)) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(IntM2D(ARR22_SZ1, ARR21_SZ1, 20)) == false);	// AllNotEqual method
    CHECK(v2.AnyLess(sstart + 1) == true);		// AnyLess method
    CHECK(v3.AnyLess(5) == false);			// AnyLess method
    CHECK(v2.AnyLess(IntS2D(ARR22_SZ1, ARR21_SZ2, sstart + 1)) == true);	// AnyLess method
    CHECK(v3.AnyLess(IntS2D(ARR22_SZ1, ARR21_SZ1, 5)) == false);		// AnyLess method
    CHECK(v2.AnyLess(IntM2D(ARR22_SZ1, ARR21_SZ2, sstart + 1)) == true);	// AnyLess method
    CHECK(v3.AnyLess(IntM2D(ARR22_SZ1, ARR21_SZ1, 5)) == false);		// AnyLess method
    CHECK(v2.AnyLessOrEqual(sstart) == true);		// AnyLessOrEqual method
    CHECK(v3.AnyLessOrEqual(19) == false);		// AnyLessOrEqual method
    CHECK(v2.AnyLessOrEqual(IntS2D(ARR22_SZ1, ARR21_SZ2, sstart)) == true);	// AnyLessOrEqual method
    CHECK(v3.AnyLessOrEqual(IntS2D(ARR22_SZ1, ARR21_SZ1, 19)) == false);	// AnyLessOrEqual method
    CHECK(v2.AnyLessOrEqual(IntM2D(ARR22_SZ1, ARR21_SZ2, sstart)) == true);	// AnyLessOrEqual method
    CHECK(v3.AnyLessOrEqual(IntM2D(ARR22_SZ1, ARR21_SZ1, 19)) == false);	// AnyLessOrEqual method
    CHECK(v2.AnyGreater(sstop - 1) == true);		// AnyGreater method
    CHECK(v2.AnyGreater(sstop) == false);		// AnyGreater method
    CHECK(v2.AnyGreater(IntS2D(ARR22_SZ1, ARR21_SZ2, sstop - 1)) == true);	// AnyGreater method
    CHECK(v2.AnyGreater(IntS2D(ARR22_SZ1, ARR21_SZ2, sstop)) == false);	// AnyGreater method
    CHECK(v2.AnyGreater(IntM2D(ARR22_SZ1, ARR21_SZ2, sstop - 1)) == true);	// AnyGreater method
    CHECK(v2.AnyGreater(IntM2D(ARR22_SZ1, ARR21_SZ2, sstop)) == false);	// AnyGreater method
    CHECK(v2.AnyGreaterOrEqual(sstop) == true);		// AnyGreaterOrEqual method
    CHECK(v3.AnyGreaterOrEqual(21) == false);		// AnyGreaterOrEqual method
    CHECK(v2.AnyGreaterOrEqual(IntS2D(ARR22_SZ1, ARR21_SZ2, sstop)) == true);	// AnyGreaterOrEqual method
    CHECK(v3.AnyGreaterOrEqual(IntS2D(ARR22_SZ1, ARR21_SZ1, 21)) == false);	// AnyGreaterOrEqual method
    CHECK(v2.AnyGreaterOrEqual(IntM2D(ARR22_SZ1, ARR21_SZ2, sstop)) == true);	// AnyGreaterOrEqual method
    CHECK(v3.AnyGreaterOrEqual(IntM2D(ARR22_SZ1, ARR21_SZ1, 21)) == false);	// AnyGreaterOrEqual method

    v4.Resize(ARR22_SZ1, ARR21_SZ2);
    v4 = ARR22_SZ1;
    IntS2D sv5(ARR22_SZ1, ARR21_SZ2, ARR22_SZ1);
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

    IntM2D v8 = IntS2D(19,19,-42);
    CHECK_EQUAL(-42,v8);
    CHECK_EQUAL(19*19,v8.GetSize());
    CHECK_EQUAL(19,v8.GetSize(1));
    CHECK_EQUAL(19,v8.GetSize(2));
    v8[SITE_1][18][18] = 5;
    CHECK_EQUAL(-42,v8[SITE_1][0]);
    CHECK_EQUAL(-42,v8[SITE_1][0][0]);
    CHECK(!(v8[SITE_1][18] == -42));
    CHECK_EQUAL(-42,v8[SITE_1][18][0]);
    CHECK_EQUAL(5,v8[SITE_1][18][18]);
    v8[SITE_1][18] = 5;
    CHECK_EQUAL(5,v8[SITE_1][18][0]);
    CHECK_EQUAL(5,v8[SITE_1][18][18]);
    v8[SITE_1] = 24;
    CHECK_EQUAL(24,v8[SITE_1][0]);
    CHECK_EQUAL(24,v8[SITE_1][0][0]);
    CHECK_EQUAL(24,v8[SITE_1][9][0]);
    CHECK_EQUAL(24,v8[SITE_1][9][18]);
    
    v1 = IntS2D(10,19,5);
    CHECK_EQUAL(5,v1);
    CHECK_EQUAL(10*19,v1.GetSize());
    CHECK_EQUAL(19,v1.GetSize(1));
    CHECK_EQUAL(10,v1.GetSize(2));
    v1[SITE_1][9][18] = -42;
    CHECK_EQUAL(5,v1[SITE_1][0]);
    CHECK_EQUAL(5,v1[SITE_1][0][0]);
    CHECK(!(v1[SITE_1][9] == -42));
    CHECK_EQUAL(5,v1[SITE_1][9][0]);
    CHECK_EQUAL(-42,v1[SITE_1][9][18]);
    v1[SITE_1][9] = -42;
    CHECK_EQUAL(-42,v1[SITE_1][9][0]);
    CHECK_EQUAL(-42,v1[SITE_1][9][18]);
    v1[SITE_1] = 24;
    CHECK_EQUAL(24,v1[SITE_1][0]);
    CHECK_EQUAL(24,v1[SITE_1][0][0]);
    CHECK_EQUAL(24,v1[SITE_1][9][0]);
    CHECK_EQUAL(24,v1[SITE_1][9][18]);


    const IntM1D m1d1( 15, 42 );
    IntM1D m1d2( 15, 1 );
    m1d2[SITE_1][0] = 2;
    m1d2[SITE_2][1] = 3;
    m1d2[SITE_3][2] = 4;
    IntM2D v11( m1d1 ),v12(m1d2);
    CHECK_EQUAL(m1d1,v11[0]);
    CHECK_EQUAL(m1d2,v12[0]);
    v11 = m1d2;
    v12 = m1d1;
    CHECK_EQUAL(m1d2,v11[0]);
    CHECK_EQUAL(m1d1,v12[0]);
    v11 = 42;
    CHECK_EQUAL(m1d1[SITE_1],v11[SITE_1][0]);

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
    IntM2D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v2 = UTL_VOID;
    v1.Resize(2, 4, 20);				// verify return from UTL_VOID
    CHECK(v1 == 20);
    v2.Resize(2, 8, 30);
    CHECK(v2 == 30);

    IntM ms1;
    int cnt = 13;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	ms1[*si1] = cnt++;
    IntM2D v9(3, 5, ms1);				// contructor with IntM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v9[*si1] == ms1[*si1]);
    ++ms1;
    v9 = ms1;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v9[*si1] == ms1[*si1]);
    ++ms1;
    v9.Resize(2, 8, ms1, SV_CONTENT_LOSE);		// Resize IntM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v9[*si1] == ms1[*si1]);
    IntM ms2 = ms1 - ms1[SITE_1];
    ++ms2;
    v2 = v9 + ms2;					// operator + IntM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v2[*si1] == (ms1[*si1] + ms2[*si1]));
    v2 = v9 - ms2;					// operator - IntM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v2[*si1] == (ms1[*si1] - ms2[*si1]));
    v2 = v9 * ms2;					// operator * IntM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v2[*si1] == (ms1[*si1] * ms2[*si1]));
    v2 = v9 / ms2;					// operator / IntM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v2[*si1] == (ms1[*si1] / ms2[*si1]));
    v2 = v9 % ms2;					// operator % IntM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v2[*si1] == (ms1[*si1] % ms2[*si1]));
    v2 = v9 & ms2;					// operator & IntM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v2[*si1] == (ms1[*si1] & ms2[*si1]));
    v2 = v9 | ms2;					// operator | IntM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v2[*si1] == (ms1[*si1] | ms2[*si1]));
    v2 = v9 ^ ms2;					// operator ^ IntM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v2[*si1] == (ms1[*si1] ^ ms2[*si1]));
    v2 = v9;
    v9 += ms2;						// operator += IntM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v9[*si1] == (ms1[*si1] + ms2[*si1]));
    v9 -= ms2;						// operator -= IntM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v9[*si1] == ms1[*si1]);
    v9 *= ms2;						// operator *= IntM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v9[*si1] == (ms1[*si1] * ms2[*si1]));
    v9 /= ms2;						// operator /= IntM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v9[*si1] == ms1[*si1]);
    v9 = ms1;						// operator = IntM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v9[*si1] == ms1[*si1]);
    v9 = v2;
    v9 %= ms2;						// operator %= IntM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v9[*si1] == (ms1[*si1] % ms2[*si1]));
    v9 = v2;
    v9 &= ms2;						// operator &= IntM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v9[*si1] == (ms1[*si1] & ms2[*si1]));
    v9 = v2;
    v9 |= ms2;						// operator |= IntM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v9[*si1] == (ms1[*si1] | ms2[*si1]));
    v9 = v2;
    v9 ^= ms2;						// operator ^= IntM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v9[*si1] == (ms1[*si1] ^ ms2[*si1]));
}

// ***************************************************************************** 

TEST(IntS2DTests)
{
    IntS2D v1;						// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    CHECK(v1.GetSize(1) == 0);				// GetSize(dim) method
    CHECK(v1.GetSize(2) == 0);				// GetSize(dim) method
    IntS2D v2(ARR22_SZ1, ARR21_SZ1);			// initialization constructor, size only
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
    IntS2D v3(ARR22_SZ1, ARR21_SZ1, 34);		// initialization constructor, size and value
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v3[ii] == 34);				// operator index read

    ++v2;						// operator ++ post
    ++v2;						// operator ++ pre
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v2[ii] == 34);
    CHECK(v2 == v3);					// operator == IntS2D
    CHECK(v2 == 34);					// operator == int
    --v3;						// operator -- post
    --v3;						// operator -- pre
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v3[ii] == 32);
    CHECK((v2 == v3) == false);				// operator == IntS2D
    CHECK((v3 == 34) == false);				// operator == int
    CHECK(v2 != v3);					// operator != IntS2D
    CHECK(v3 != 34);					// operator != int

    v1.Resize(ARR22_SZ2, ARR21_SZ2);			// Resize method, no initialization
    CHECK(v1.GetSize() == (ARR22_SZ2 * ARR21_SZ2));
    CHECK(v1.GetSize(1) == ARR21_SZ2);			// GetSize(dim) method
    CHECK(v1.GetSize(2) == ARR22_SZ2);			// GetSize(dim) method
    v1 = 1;
    IntS2D v4 = ~v1;					// operator ~
    CHECK(v4 == -2);
    v1 = +v4;						// operator +
    CHECK(v1 == -2);
    v1 = -v4;						// operator -
    CHECK(v1 == 2);

    v2 = v3 + 4;					// operator + int
    CHECK(v2 == 36);
    IntS2D v5 = v2 + v3;				// operator + IntS2D
    CHECK(v5 == 68);
    v2 = v5 - 33;					// operator - int
    CHECK(v2 == 35);
    v3 = v5 - v2;					// operator - IntS2D
    CHECK(v3 == 33);

    v2 = 10;
    v3 = 5;
    v5 = v2 * 8;					// operator * int
    CHECK(v5 == 80);
    v5 = v2 * v3;					// operator * IntS2D
    CHECK(v5 == 50);
    v3 = v5 / 25;					// operator / int
    CHECK(v3 == 2);
    v5 = v2 / v3;					// operator / IntS2D
    CHECK(v5 == 5);
    v3 = v2 % 7;					// operator % int
    CHECK(v3 == 3);
    v5 = v2 % v3;					// operator % IntS2D
    CHECK(v5 == 1);

    v2 = 0x80;
    v5 = v2 << 4;					// operator << int
    CHECK(v5 == 0x800);
    v3 = v5 >> 3;					// operator >> int
    CHECK(v3 == 0x100);
    v3 = 3;
    v5 = v2 << v3;					// operator << IntS2D
    CHECK(v5 == 0x400);
    v5 = v2 >> v3;					// operator >> IntS2D
    CHECK(v5 == 0x10);

    v2 = 0x777;
    v5 = v2 & 0x70;					// operator & int
    CHECK(v5 == 0x70);
    v3 = v2 & v5;					// operator & IntS2D
    CHECK(v3 == 0x70);
    v2 = v3 ^ 0x31;					// operator ^ int
    CHECK(v2 == 0x41);
    v3 = v2 ^ v5;					// operator ^ IntS2D
    CHECK(v3 == 0x31);
    v2 = v5 | 0x7;					// operator | int
    CHECK(v2 == 0x77);
    v5 = 0x7000;
    v3 = v2 | v5;					// operator | IntS2D
    CHECK(v3 == 0x7077);
    
    v2 = 10;
    v3 = 11;
    v5 = 12;
    IntS2D v6(ARR22_SZ1, ARR21_SZ1, 11);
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
    CHECK((v6 == v2) == false);				// operator == IntS2D
    CHECK((v6 == v3) == true);				// operator == IntS2D
    CHECK((v6 == v5) == false);				// operator == IntS2D
    CHECK((v6 != v2) == true);				// operator != IntS2D
    CHECK((v6 != v3) == false);				// operator != IntS2D
    CHECK((v6 != v5) == true);				// operator != IntS2D
    CHECK((v6 < v2) == false);				// operator < IntS2D
    CHECK((v6 < v3) == false);				// operator < IntS2D
    CHECK((v6 < v5) == true);				// operator < IntS2D
    CHECK((v6 <= v2) == false);				// operator <= IntS2D
    CHECK((v6 <= v3) == true);				// operator <= IntS2D
    CHECK((v6 <= v5) == true);				// operator <= IntS2D
    CHECK((v6 > v2) == true);				// operator > IntS2D
    CHECK((v6 > v3) == false);				// operator > IntS2D
    CHECK((v6 > v5) == false);				// operator > IntS2D
    CHECK((v6 >= v2) == true);				// operator >= IntS2D
    CHECK((v6 >= v3) == true);				// operator >= IntS2D
    CHECK((v6 >= v5) == false);				// operator >= IntS2D
    v1 = 11;
    CHECK((v6 == v1) == false);				// different sizes

    v1.Resize(ARR22_SZ1, ARR21_SZ1);
    v4.Resize(ARR22_SZ1, ARR21_SZ1);

    IntS2D v7 = v3;					// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == 11);
    v3 = 9;
    CHECK(v7 == 11);					// check smart copy
    CHECK(v3 == 9);
    v1 = v6;						// operator = IntS2D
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
    v1 += v6;						// operator += IntS2D
    CHECK(v1 == 31);
    v4 += v3;						// operator += IntS2D
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v4[ii] == (ii + 6));

    v1 -= 6;						// operator -= int
    CHECK(v1 == 25);
    v1 -= v6;						// operator -= IntS2D
    CHECK(v1 == 14);
    v4 -= 1;						// operator -= int
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v4[ii] == (ii + 5));
    v4 -= v5;						// operator -= IntS2D
    CHECK(v4 == 4);

    v6 *= 4;						// operator *= int
    CHECK(v6 == 44);
    v6 *= v1;						// operator *= IntS2D
    CHECK(v6 == 616);
    
    v6 /= 4;						// operator /= int
    CHECK(v6 == 154);
    v6 /= v1;						// operator /= IntS2D
    CHECK(v6 == 11);

    v6 %= 6;						// operator %= int
    CHECK(v6 == 5);
    v6 %= v4;						// operator %= IntS2D
    CHECK(v6 == 1);

    v2 = 0x80;
    v2 <<= 4;						// operator <<= int
    CHECK(v2 == 0x800);
    v2 >>= 3;						// operator >>= int
    CHECK(v2 == 0x100);
    v3 = 2;
    v4 = 6;
    v2 <<= v3;						// operator <<= IntS2D
    CHECK(v2 == 0x400);
    v2 >>= v4;						// operator >>= IntS2D
    CHECK(v2 == 0x10);
    
    v2 = 0x777;
    v3 = 0x777;
    v2 &= 0x70;						// operator &= int
    CHECK(v2 == 0x70);
    v3 &= v2;						// operator &= IntS2D
    CHECK(v3 == 0x70);
    v2 ^= 0x31;						// operator ^= int
    CHECK(v2 == 0x41);
    v2 ^= v3;						// operator ^= IntS2D
    CHECK(v2 == 0x31);
    v3 |= 0x7;						// operator |= int
    CHECK(v3 == 0x77);
    v5 = 0x7000;
    v3 |= v5;						// operator |= IntS2D
    CHECK(v3 == 0x7077);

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

    const IntS2D v8 = v1;
    RIntS2DIter ri1;					// read iterator
    int cnt = 0;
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
    RWIntS2DIter wi1;
    for (wi1 = v4.Begin(); !wi1.End(); ++wi1)		// Begin, End, operator ++
	*wi1 = cnt++; 
    for (ii = 0; ii < ARR22_SZ2; ii++)
	CHECK(v4[ii] == (234 + ii));

    IntS2D v9(16, 1);
    cnt = 1;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	// should make 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768
	*wi1 = cnt; 
	cnt *= 2;
    }
    // cout << "v9 = " << v9 << endl;
							// recursive iterators
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1)[0];
	for (RWIntS2DIter wi2 = wi1; !wi2.End(); ++wi2)
	   cnt += (*wi2)[0];
    }
    CHECK(cnt == 1048576);
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1)[0];
	for (RWIntS2DIter wi2 = wi1; !wi2.End(); --wi2)
	   cnt += (*wi2)[0];
    }
    CHECK(cnt == 196589);
							// test cascading iterators
    cnt = 1;
    for (wi1 = v7.Begin(); !wi1.End(); ++wi1)
	for (RWIntS1DIter wi3 = (*wi1).Begin(); !wi3.End(); ++wi3)
	    (*wi3) = cnt++;
    cnt--;
							// and conversion of RW to R iterator
    for (ri1 = v7.RBegin(); !ri1.REnd(); --ri1)
	for (RIntS1DIter ri3 = (*ri1).RBegin(); !ri3.REnd(); --ri3)
	   CHECK_EQUAL((*ri3),cnt--);

    v3 = 20;
    CHECK(v2.AnyEqual(sstart + 2) == true);		// AnyEqual method
    CHECK(v3.AnyEqual(6) == false);			// AnyEqual method
    CHECK(v2.AnyEqual(IntS2D(ARR22_SZ1, ARR21_SZ2, sstart + 2)) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(IntS2D(ARR22_SZ1, ARR21_SZ1, 6)) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual(42) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual(20) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(IntS2D(ARR22_SZ1, ARR21_SZ2, 42)) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(IntS2D(ARR22_SZ1, ARR21_SZ1, 20)) == false);	// AllNotEqual method
    CHECK(v2.AnyLess(sstart + 1) == true);		// AnyLess method
    CHECK(v3.AnyLess(5) == false);			// AnyLess method
    CHECK(v2.AnyLess(IntS2D(ARR22_SZ1, ARR21_SZ2, sstart + 1)) == true);	// AnyLess method
    CHECK(v3.AnyLess(IntS2D(ARR22_SZ1, ARR21_SZ1, 5)) == false);		// AnyLess method
    CHECK(v2.AnyLessOrEqual(sstart) == true);		// AnyLessOrEqual method
    CHECK(v3.AnyLessOrEqual(19) == false);		// AnyLessOrEqual method
    CHECK(v2.AnyLessOrEqual(IntS2D(ARR22_SZ1, ARR21_SZ2, sstart)) == true);	// AnyLessOrEqual method
    CHECK(v3.AnyLessOrEqual(IntS2D(ARR22_SZ1, ARR21_SZ1, 19)) == false);	// AnyLessOrEqual method
    CHECK(v2.AnyGreater(sstop - 1) == true);		// AnyGreater method
    CHECK(v2.AnyGreater(sstop) == false);		// AnyGreater method
    CHECK(v2.AnyGreater(IntS2D(ARR22_SZ1, ARR21_SZ2, sstop - 1)) == true);	// AnyGreater method
    CHECK(v2.AnyGreater(IntS2D(ARR22_SZ1, ARR21_SZ2, sstop)) == false);	// AnyGreater method
    CHECK(v2.AnyGreaterOrEqual(sstop) == true);		// AnyGreaterOrEqual method
    CHECK(v3.AnyGreaterOrEqual(21) == false);		// AnyGreaterOrEqual method
    CHECK(v2.AnyGreaterOrEqual(IntS2D(ARR22_SZ1, ARR21_SZ2, sstop)) == true);	// AnyGreaterOrEqual method
    CHECK(v3.AnyGreaterOrEqual(IntS2D(ARR22_SZ1, ARR21_SZ1, 21)) == false);	// AnyGreaterOrEqual method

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
    CHECK((v1 == v2) != (v1 != v2));
    CHECK((v1 < v2) == false);
    CHECK((v1 <= v2) == false);
    CHECK((v1 > v2) == false);
    CHECK((v1 >= v2) == false);
    IntS2D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v2 = UTL_VOID;
    v1.Resize(2, 4, 20);
    CHECK(v1 == 20);
    v2.Resize(2, 4, 30);
    CHECK(v2 == 30);

    int *ncstart, *ncend;
    const int *cstart, *cend;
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
    const IntS2D cv1 = v1;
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

#if 0
    utl_IntArr arr1(4, 8);
    cout << "arr1 size = " << arr1.GetSize() << endl;
    int *start, *last;
    if (arr1.GetRangePointers(start, last)) {
    	int cnt = 1;
    	for (int *ptr = start; ptr < last; ptr++)
	   *ptr = cnt++;
	utl_IntDimRWIter it1(1);
	arr1.SetupIter(it1);
	for (it1.Begin(); !it1.End(); it1++) {
	    int sz = (*it1).GetSize();
	    cout << "Index size = " << sz << ", Data = " << *((*it1).GetValue(0));
	    for (int ii = 1; ii < sz; ii++)
		cout << ", " << *((*it1).GetValue(ii));
	    cout << endl;
	}
    }
#endif

// ***************************************************************************** 

#define ARR_SZ1		64
#define ARR_SZ2		(ARR_SZ1 * 2)

TEST(IntM1DTests)
{
    IntM1D v1;						// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    SiteIter si1;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v1[*si1].GetSize() == 0);			// operator index SITE
    IntM1D v2(ARR_SZ1);					// initialization constructor, size only
    CHECK(v2.GetSize() == ARR_SZ1);			// GetSize method
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v2[*si1].GetSize() == ARR_SZ1);		// operator index SITE
    int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
	v2.SetValue(ii, ii);				// SetValue method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == ii);				// operator index
    v2 = 32;						// operator = int
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == 32);				// operator index read
    IntM1D v3(ARR_SZ1, 34);				// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == 34);				// operator index read

    ++v2;						// operator ++ post
    ++v2;						// operator ++ pre
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == 34);
    CHECK(v2 == v3);					// operator == IntM1D
    CHECK(v2 == 34);					// operator == int
    --v3;						// operator -- post
    --v3;						// operator -- pre
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == 32);
    CHECK((v2 == v3) == false);				// operator == IntM1D
    CHECK((v3 == 34) == false);				// operator == int
    CHECK(v2 != v3);					// operator != IntM1D
    CHECK(v3 != 34);					// operator != int

    v1.Resize(ARR_SZ2);					// Resize method, no initialization
    CHECK(v1.GetSize() == ARR_SZ2);
    v1 = 1;
    IntM1D v4 = ~v1;					// operator ~
    CHECK(v4 == -2);
    v1 = +v4;						// operator +
    CHECK(v1 == -2);
    v1 = -v4;						// operator -
    CHECK(v1 == 2);

    IntS1D sv1(ARR_SZ1), sv2(ARR_SZ1), sv3(ARR_SZ1), sv4(ARR_SZ1);
    v2 = v3 + 4;					// operator + int
    CHECK(v2 == 36);
    IntM1D v5 = v2 + v3;				// operator + IntM1D
    CHECK(v5 == 68);
    v2 = v5 - 33;					// operator - int
    CHECK(v2 == 35);
    v3 = v5 - v2;					// operator - IntM1D
    CHECK(v3 == 33);

    v2 = sv2 = 10;
    v3 = sv3 = 5;
    v5 = v2 * 8;					// operator * int
    CHECK(v5 == 80);
    v5 = v2 * v3;					// operator * IntM1D
    CHECK(v5 == 50);
    v3 = v5 / 25;					// operator / int
    CHECK(v3 == 2);
    v5 = v2 / v3;					// operator / IntM1D
    CHECK(v5 == 5);
    v3 = v2 % 7;					// operator % int
    CHECK(v3 == 3);
    sv1 = 7;
    v3 = v2 % sv1;					// operator % IntS1D
    CHECK(v3 == 3);
    v5 = v2 % v3;					// operator % IntM1D
    CHECK(v5 == 1);

    v2 = 0x80;
    v5 = v2 << 4;					// operator << int
    CHECK(v5 == 0x800);
    v3 = v5 >> 3;					// operator >> int
    CHECK(v3 == 0x100);
    sv3 = 3;
    v5 = v2 << sv3;					// operator << IntS1D
    CHECK(v5 == 0x400);
    v5 = v2 >> sv3;					// operator >> IntS1D
    CHECK(v5 == 0x10);
    v3 = 3;
    v5 = v2 << v3;					// operator << IntM1D
    CHECK(v5 == 0x400);
    v5 = v2 >> v3;					// operator >> IntM1D
    CHECK(v5 == 0x10);

    v2 = 0x777;
    v5 = v2 & 0x70;					// operator & int
    CHECK(v5 == 0x70);
    sv1 = 0x70;
    v3 = v2 & sv1;					// operator & IntS1D
    CHECK(v3 == 0x70);
    v3 = v2 & v5;					// operator & IntM1D
    CHECK(v3 == 0x70);
    v2 = v3 ^ 0x31;					// operator ^ int
    CHECK(v2 == 0x41);
    sv1 = 0x70;
    v3 = v2 ^ sv1;					// operator ^ IntS1D
    CHECK(v3 == 0x31);
    v3 = v2 ^ v5;					// operator ^ IntM1D
    CHECK(v3 == 0x31);
    v2 = v5 | 0x7;					// operator | int
    CHECK(v2 == 0x77);
    sv1 = 0x7000;
    v3 = v2 | sv1;					// operator | IntS1D
    CHECK(v3 == 0x7077);
    v5 = 0x7000;
    v3 = v2 | v5;					// operator | IntM1D
    CHECK(v3 == 0x7077);

    for (ii = 0; ii < ARR_SZ1; ii++) {
	sv1[ii] = ii + 1;
	sv2[ii] = ii + 2;
	sv3[ii] = ii + 3;
	sv4[ii] = ii + 4;
    }
    v2 = sv1;						// operator = IntS1D
    CHECK(v2 == sv1);
    v2 += sv4;						// operator += IntS1D
    v2 -= sv2;						// operator -= IntS1D
    CHECK(v2 == sv3);
    v3 = v2 + sv3;					// operator + IntS1D
    v2 = v3 - sv4;					// operator - IntS1D
    CHECK(v2 == sv2);
    v3 = 10;
    v3 *= sv1;						// operator *= IntS1D
    v3 += 10;
    v3 /= sv2;						// operator /= IntS1D
    CHECK(v3 == 10);
    v5 = 11;
    v2 = v5 * sv2;					// operator * IntS1D
    v3 = v2 + 11;
    v2 = v3 / sv3;					// operator / IntS1D
    CHECK(v2 == 11);
    
    v2 = 10;
    v3 = 11;
    v5 = 12;
    IntM1D v6(ARR_SZ1, 11);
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
    CHECK((v6 == v2) == false);				// operator == IntM1D
    CHECK((v6 == v3) == true);				// operator == IntM1D
    CHECK((v6 == v5) == false);				// operator == IntM1D
    CHECK((v6 != v2) == true);				// operator != IntM1D
    CHECK((v6 != v3) == false);				// operator != IntM1D
    CHECK((v6 != v5) == true);				// operator != IntM1D
    CHECK((v6 < v2) == false);				// operator < IntM1D
    CHECK((v6 < v3) == false);				// operator < IntM1D
    CHECK((v6 < v5) == true);				// operator < IntM1D
    CHECK((v6 <= v2) == false);				// operator <= IntM1D
    CHECK((v6 <= v3) == true);				// operator <= IntM1D
    CHECK((v6 <= v5) == true);				// operator <= IntM1D
    CHECK((v6 > v2) == true);				// operator > IntM1D
    CHECK((v6 > v3) == false);				// operator > IntM1D
    CHECK((v6 > v5) == false);				// operator > IntM1D
    CHECK((v6 >= v2) == true);				// operator >= IntM1D
    CHECK((v6 >= v3) == true);				// operator >= IntM1D
    CHECK((v6 >= v5) == false);				// operator >= IntM1D
    v1 = 11;
    CHECK((v6 == v1) == false);				// different sizes

    sv1 = 10;
    sv2 = 11;
    sv3 = 12;
    CHECK((v6 == sv1) == false);			// operator == IntS1D
    CHECK((v6 == sv2) == true);				// operator == IntS1D
    CHECK((v6 == sv3) == false);			// operator == IntS1D
    CHECK((v6 != sv1) == true);				// operator != IntS1D
    CHECK((v6 != sv2) == false);			// operator != IntS1D
    CHECK((v6 != sv3) == true);				// operator != IntS1D
    CHECK((v6 < sv1) == false);				// operator < IntS1D
    CHECK((v6 < sv2) == false);				// operator < IntS1D
    CHECK((v6 < sv3) == true);				// operator < IntS1D
    CHECK((v6 <= sv1) == false);			// operator <= IntS1D
    CHECK((v6 <= sv2) == true);				// operator <= IntS1D
    CHECK((v6 <= sv3) == true);				// operator <= IntS1D
    CHECK((v6 > sv1) == true);				// operator > IntS1D
    CHECK((v6 > sv2) == false);				// operator > IntS1D
    CHECK((v6 > sv3) == false);				// operator > IntS1D
    CHECK((v6 >= sv1) == true);				// operator >= IntS1D
    CHECK((v6 >= sv2) == true);				// operator >= IntS1D
    CHECK((v6 >= sv3) == false);			// operator >= IntS1D

    v1.Resize(ARR_SZ1);
    v4.Resize(ARR_SZ1);

    IntM1D v7 = v3;					// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == 11);
    v3 = 9;
    CHECK(v7 == 11);					// check smart copy
    CHECK(v3 == 9);
    v1 = v6;						// operator = IntM1D
    CHECK(v1 == v6);
    CHECK(v1 == 11);

    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (ii = 0; ii < ARR_SZ1; ii++)
	    v4[*si1][ii] = 1 + ii;
    v5 = v4;
    v3 = 3;

    v1 += 9;						// operator += int
    CHECK(v6 == 11);					// check smart copy
    CHECK(v1 == 20);
    v4 += 2;						// operator += int
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v4[ii] == (ii + 3));
    v1 += v6;						// operator += IntM1D
    CHECK(v1 == 31);
    v4 += v3;						// operator += IntM1D
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v4[ii] == (ii + 6));

    v1 -= 6;						// operator -= int
    CHECK(v1 == 25);
    v1 -= v6;						// operator -= IntM1D
    CHECK(v1 == 14);
    v4 -= 1;						// operator -= int
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v4[ii] == (ii + 5));
    v4 -= v5;						// operator -= IntM1D
    CHECK(v4 == 4);

    v6 *= 4;						// operator *= int
    CHECK(v6 == 44);
    v6 *= v1;						// operator *= IntM1D
    CHECK(v6 == 616);
    
    v6 /= 4;						// operator /= int
    CHECK(v6 == 154);
    v6 /= v1;						// operator /= IntM1D
    CHECK(v6 == 11);

    v6 %= 6;						// operator %= int
    CHECK(v6 == 5);
    v6 %= v4;						// operator %= IntM1D
    CHECK(v6 == 1);
    v6 = 5;
    sv1 = 3;
    v6 %= sv1;						// operator %= IntS1D
    CHECK(v6 == 2);

    v2 = 0x80;
    v2 <<= 4;						// operator <<= int
    CHECK(v2 == 0x800);
    v2 >>= 3;						// operator >>= int
    CHECK(v2 == 0x100);
    v3 = 2;
    v4 = 6;
    v2 <<= v3;						// operator <<= IntM1D
    CHECK(v2 == 0x400);
    v2 >>= v4;						// operator >>= IntM1D
    CHECK(v2 == 0x10);
    sv1 = 5;
    sv2 = 4;
    v2 <<= sv1;						// operator <<= IntS1D
    CHECK(v2 == 0x200);
    v2 >>= sv2;						// operator >>= IntS1D
    CHECK(v2 == 0x20);
    
    v2 = 0x777;
    v3 = 0x777;
    v2 &= 0x70;						// operator &= int
    CHECK(v2 == 0x70);
    v3 &= v2;						// operator &= IntM1D
    CHECK(v3 == 0x70);
    v2 ^= 0x31;						// operator ^= int
    CHECK(v2 == 0x41);
    v2 ^= v3;						// operator ^= IntM1D
    CHECK(v2 == 0x31);
    v3 |= 0x7;						// operator |= int
    CHECK(v3 == 0x77);
    v5 = 0x7000;
    v3 |= v5;						// operator |= IntM1D
    CHECK(v3 == 0x7077);
    v2 = 0x777;
    sv1 = 0x70;
    v2 &= sv1;						// operator &= IntS1D
    CHECK(v2 == 0x70);
    sv2 = 0x31;
    v2 ^= sv2;						// operator ^= IntS1D
    CHECK(v2 == 0x41);
    v2 |= sv2;						// operator |= IntS1D
    CHECK(v2 == 0x71);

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
    
    IntM1D v9(16);
    v3 = 20;
    CHECK(v2.AnyEqual(sstart + 2) == true);		// AnyEqual method
    CHECK(v3.AnyEqual(6) == false);			// AnyEqual method
    CHECK(v2.AnyEqual(IntS1D(ARR_SZ1, sstart + 2)) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(IntS1D(ARR_SZ1, 6)) == false);		// AnyEqual method
    CHECK(v2.AnyEqual(IntM1D(ARR_SZ1, sstart + 2)) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(IntM1D(ARR_SZ1, 6)) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual(142) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual(20) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(IntS1D(ARR_SZ1, 142)) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(IntS1D(ARR_SZ1, 20)) == false);	// AllNotEqual method
    CHECK(v2.AllNotEqual(IntM1D(ARR_SZ1, 142)) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(IntM1D(ARR_SZ1, 20)) == false);	// AllNotEqual method
    CHECK(v2.AnyLess(sstart + 1) == true);		// AnyLess method
    CHECK(v3.AnyLess(5) == false);			// AnyLess method
    CHECK(v2.AnyLess(IntS1D(ARR_SZ1, sstart + 1)) == true);	// AnyLess method
    CHECK(v3.AnyLess(IntS1D(ARR_SZ1, 5)) == false);		// AnyLess method
    CHECK(v2.AnyLess(IntM1D(ARR_SZ1, sstart + 1)) == true);	// AnyLess method
    CHECK(v3.AnyLess(IntM1D(ARR_SZ1, 5)) == false);		// AnyLess method
    CHECK(v2.AnyLessOrEqual(sstart) == true);		// AnyLessOrEqual method
    CHECK(v3.AnyLessOrEqual(19) == false);		// AnyLessOrEqual method
    CHECK(v2.AnyLessOrEqual(IntS1D(ARR_SZ1, sstart)) == true);	// AnyLessOrEqual method
    CHECK(v3.AnyLessOrEqual(IntS1D(ARR_SZ1, 19)) == false);	// AnyLessOrEqual method
    CHECK(v2.AnyLessOrEqual(IntM1D(ARR_SZ1, sstart)) == true);	// AnyLessOrEqual method
    CHECK(v3.AnyLessOrEqual(IntM1D(ARR_SZ1, 19)) == false);	// AnyLessOrEqual method
    CHECK(v2.AnyGreater(sstop - 1) == true);		// AnyGreater method
    CHECK(v2.AnyGreater(sstop) == false);		// AnyGreater method
    CHECK(v2.AnyGreater(IntS1D(ARR_SZ1, sstop - 1)) == true);	// AnyGreater method
    CHECK(v2.AnyGreater(IntS1D(ARR_SZ1, sstop)) == false);	// AnyGreater method
    CHECK(v2.AnyGreater(IntM1D(ARR_SZ1, sstop - 1)) == true);	// AnyGreater method
    CHECK(v2.AnyGreater(IntM1D(ARR_SZ1, sstop)) == false);	// AnyGreater method
    CHECK(v2.AnyGreaterOrEqual(sstop) == true);		// AnyGreaterOrEqual method
    CHECK(v3.AnyGreaterOrEqual(21) == false);		// AnyGreaterOrEqual method
    CHECK(v2.AnyGreaterOrEqual(IntS1D(ARR_SZ1, sstop)) == true);	// AnyGreaterOrEqual method
    CHECK(v3.AnyGreaterOrEqual(IntS1D(ARR_SZ1, 21)) == false);	// AnyGreaterOrEqual method
    CHECK(v2.AnyGreaterOrEqual(IntM1D(ARR_SZ1, sstop)) == true);	// AnyGreaterOrEqual method
    CHECK(v3.AnyGreaterOrEqual(IntM1D(ARR_SZ1, 21)) == false);	// AnyGreaterOrEqual method

    v4.Resize(ARR_SZ1);
    v4 = ARR_SZ1;
    IntS1D sv5(ARR_SZ1, ARR_SZ1);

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

    IntM1D v8 = IntS1D(19,-42);
    CHECK_EQUAL(-42,v8);
    CHECK_EQUAL(19,v8.GetSize());
    v8[SITE_1][18] = 5;
    CHECK_EQUAL(-42,v8[SITE_1][0]);
    CHECK(!(v8[SITE_1][18] == -42));
    CHECK_EQUAL(5,v8[SITE_1][18]);
    v8[SITE_1] = 24;
    CHECK_EQUAL(24,v8[SITE_1][0]);
    CHECK_EQUAL(24,v8[SITE_1][18]);
    
    v1 = IntS1D(10,5);
    CHECK_EQUAL(5,v1);
    CHECK_EQUAL(10,v1.GetSize());
    v1[SITE_1][9] = -42;
    CHECK_EQUAL(5,v1[SITE_1][0]);
    CHECK(!(v1[SITE_1][9] == 5));
    CHECK_EQUAL(-42,v1[SITE_1][9]);
    v1[SITE_1] = 24;
    CHECK_EQUAL(24,v1[SITE_1][0]);
    CHECK_EQUAL(24,v1[SITE_1][9]);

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
    IntM1D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v2 = UTL_VOID;
    v1.Resize(4, 20);					// verify return from UTL_VOID
    CHECK(v1 == 20);
    v2.Resize(8, 30);
    CHECK(v2 == 30);

    IntM ms1;
    int cnt = 13;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	ms1[*si1] = cnt++;
    IntM1D v10(5, ms1);					// contructor with IntM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v10[*si1] == ms1[*si1]);
    ++ms1;
    v10 = ms1;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v10[*si1] == ms1[*si1]);
    ++ms1;
    v10.Resize(8, ms1, SV_CONTENT_LOSE);		// Resize IntM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v10[*si1] == ms1[*si1]);
    IntM ms2 = ms1 - ms1[SITE_1];
    ++ms2;
    v2 = v10 + ms2;					// operator + IntM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v2[*si1] == (ms1[*si1] + ms2[*si1]));
    v2 = v10 - ms2;					// operator - IntM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v2[*si1] == (ms1[*si1] - ms2[*si1]));
    v2 = v10 * ms2;					// operator * IntM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v2[*si1] == (ms1[*si1] * ms2[*si1]));
    v2 = v10 / ms2;					// operator / IntM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v2[*si1] == (ms1[*si1] / ms2[*si1]));
    v2 = v10 % ms2;					// operator % IntM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v2[*si1] == (ms1[*si1] % ms2[*si1]));
    v2 = v10 & ms2;					// operator & IntM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v2[*si1] == (ms1[*si1] & ms2[*si1]));
    v2 = v10 | ms2;					// operator | IntM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v2[*si1] == (ms1[*si1] | ms2[*si1]));
    v2 = v10 ^ ms2;					// operator ^ IntM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v2[*si1] == (ms1[*si1] ^ ms2[*si1]));
    v2 = v10;
    v10 += ms2;						// operator += IntM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v10[*si1] == (ms1[*si1] + ms2[*si1]));
    v10 -= ms2;						// operator -= IntM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v10[*si1] == ms1[*si1]);
    v10 *= ms2;						// operator *= IntM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v10[*si1] == (ms1[*si1] * ms2[*si1]));
    v10 /= ms2;						// operator /= IntM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v10[*si1] == ms1[*si1]);
    v10 = ms1;						// operator = IntM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v10[*si1] == ms1[*si1]);
    v10 = v2;
    v10 %= ms2;						// operator %= IntM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v10[*si1] == (ms1[*si1] % ms2[*si1]));
    v10 = v2;
    v10 &= ms2;						// operator &= IntM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v10[*si1] == (ms1[*si1] & ms2[*si1]));
    v10 = v2;
    v10 |= ms2;						// operator |= IntM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v10[*si1] == (ms1[*si1] | ms2[*si1]));
    v10 = v2;
    v10 ^= ms2;						// operator ^= IntM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v10[*si1] == (ms1[*si1] ^ ms2[*si1]));
}

// ***************************************************************************** 

TEST(IntS1DTests)
{
    IntS1D v1;						// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    IntS1D v2(ARR_SZ1);					// initialization constructor, size only
    CHECK(v2.GetSize() == ARR_SZ1);			// GetSize method
    int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
	v2[ii] = ii;					// operator index assignment
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == ii);
    v2 = 32;						// operator = int
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == 32);				// operator index read
    IntS1D v3(ARR_SZ1, 34);				// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == 34);				// operator index read

    ++v2;						// operator ++ post
    ++v2;						// operator ++ pre
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == 34);
    CHECK(v2 == v3);					// operator == IntS1D
    CHECK(v2 == 34);					// operator == int
    --v3;						// operator -- post
    --v3;						// operator -- pre
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == 32);
    CHECK((v2 == v3) == false);				// operator == IntS1D
    CHECK((v3 == 34) == false);				// operator == int
    CHECK(v2 != v3);					// operator != IntS1D
    CHECK(v3 != 34);					// operator != int

    v1.Resize(ARR_SZ2);					// Resize method, no initialization
    CHECK(v1.GetSize() == ARR_SZ2);
    v1 = 1;
    IntS1D v4 = ~v1;					// operator ~
    CHECK(v4 == -2);
    v1 = +v4;						// operator +
    CHECK(v1 == -2);
    v1 = -v4;						// operator -
    CHECK(v1 == 2);

    v2 = v3 + 4;					// operator + int
    CHECK(v2 == 36);
    IntS1D v5 = v2 + v3;				// operator + IntS1D
    CHECK(v5 == 68);
    v2 = v5 - 33;					// operator - int
    CHECK(v2 == 35);
    v3 = v5 - v2;					// operator - IntS1D
    CHECK(v3 == 33);

    v2 = 10;
    v3 = 5;
    v5 = v2 * 8;					// operator * int
    CHECK(v5 == 80);
    v5 = v2 * v3;					// operator * IntS1D
    CHECK(v5 == 50);
    v3 = v5 / 25;					// operator / int
    CHECK(v3 == 2);
    v5 = v2 / v3;					// operator / IntS1D
    CHECK(v5 == 5);
    v3 = v2 % 7;					// operator % int
    CHECK(v3 == 3);
    v5 = v2 % v3;					// operator % IntS1D
    CHECK(v5 == 1);

    v2 = 0x80;
    v5 = v2 << 4;					// operator << int
    CHECK(v5 == 0x800);
    v3 = v5 >> 3;					// operator >> int
    CHECK(v3 == 0x100);
    v3 = 3;
    v5 = v2 << v3;					// operator << IntS1D
    CHECK(v5 == 0x400);
    v5 = v2 >> v3;					// operator >> IntS1D
    CHECK(v5 == 0x10);

    v2 = 0x777;
    v5 = v2 & 0x70;					// operator & int
    CHECK(v5 == 0x70);
    v3 = v2 & v5;					// operator & IntS1D
    CHECK(v3 == 0x70);
    v2 = v3 ^ 0x31;					// operator ^ int
    CHECK(v2 == 0x41);
    v3 = v2 ^ v5;					// operator ^ IntS1D
    CHECK(v3 == 0x31);
    v2 = v5 | 0x7;					// operator | int
    CHECK(v2 == 0x77);
    v5 = 0x7000;
    v3 = v2 | v5;					// operator | IntS1D
    CHECK(v3 == 0x7077);
    
    v2 = 10;
    v3 = 11;
    v5 = 12;
    IntS1D v6(ARR_SZ1, 11);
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
    CHECK((v6 == v2) == false);				// operator == IntS1D
    CHECK((v6 == v3) == true);				// operator == IntS1D
    CHECK((v6 == v5) == false);				// operator == IntS1D
    CHECK((v6 != v2) == true);				// operator != IntS1D
    CHECK((v6 != v3) == false);				// operator != IntS1D
    CHECK((v6 != v5) == true);				// operator != IntS1D
    CHECK((v6 < v2) == false);				// operator < IntS1D
    CHECK((v6 < v3) == false);				// operator < IntS1D
    CHECK((v6 < v5) == true);				// operator < IntS1D
    CHECK((v6 <= v2) == false);				// operator <= IntS1D
    CHECK((v6 <= v3) == true);				// operator <= IntS1D
    CHECK((v6 <= v5) == true);				// operator <= IntS1D
    CHECK((v6 > v2) == true);				// operator > IntS1D
    CHECK((v6 > v3) == false);				// operator > IntS1D
    CHECK((v6 > v5) == false);				// operator > IntS1D
    CHECK((v6 >= v2) == true);				// operator >= IntS1D
    CHECK((v6 >= v3) == true);				// operator >= IntS1D
    CHECK((v6 >= v5) == false);				// operator >= IntS1D
    v1 = 11;
    CHECK((v6 == v1) == false);				// different sizes

    v1.Resize(ARR_SZ1);
    v4.Resize(ARR_SZ1);

    IntS1D v7 = v3;					// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == 11);
    v3 = 9;
    CHECK(v7 == 11);					// check smart copy
    CHECK(v3 == 9);
    v1 = v6;						// operator = IntS1D
    CHECK(v1 == v6);
    CHECK(v1 == 11);

    for (ii = 0; ii < ARR_SZ1; ii++)
	v4[ii] = 1 + ii;
    v5 = v4;
    v3 = 3;

    v1 += 9;						// operator += int
    CHECK(v6 == 11);					// check smart copy
    CHECK(v1 == 20);
    v4 += 2;						// operator += int
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v4[ii] == (ii + 3));
    v1 += v6;						// operator += IntS1D
    CHECK(v1 == 31);
    v4 += v3;						// operator += IntS1D
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v4[ii] == (ii + 6));

    v1 -= 6;						// operator -= int
    CHECK(v1 == 25);
    v1 -= v6;						// operator -= IntS1D
    CHECK(v1 == 14);
    v4 -= 1;						// operator -= int
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v4[ii] == (ii + 5));
    v4 -= v5;						// operator -= IntS1D
    CHECK(v4 == 4);

    v6 *= 4;						// operator *= int
    CHECK(v6 == 44);
    v6 *= v1;						// operator *= IntS1D
    CHECK(v6 == 616);
    
    v6 /= 4;						// operator /= int
    CHECK(v6 == 154);
    v6 /= v1;						// operator /= IntS1D
    CHECK(v6 == 11);

    v6 %= 6;						// operator %= int
    CHECK(v6 == 5);
    v6 %= v4;						// operator %= IntS1D
    CHECK(v6 == 1);

    v2 = 0x80;
    v2 <<= 4;						// operator <<= int
    CHECK(v2 == 0x800);
    v2 >>= 3;						// operator >>= int
    CHECK(v2 == 0x100);
    v3 = 2;
    v4 = 6;
    v2 <<= v3;						// operator <<= IntS1D
    CHECK(v2 == 0x400);
    v2 >>= v4;						// operator >>= IntS1D
    CHECK(v2 == 0x10);
    
    v2 = 0x777;
    v3 = 0x777;
    v2 &= 0x70;						// operator &= int
    CHECK(v2 == 0x70);
    v3 &= v2;						// operator &= IntS1D
    CHECK(v3 == 0x70);
    v2 ^= 0x31;						// operator ^= int
    CHECK(v2 == 0x41);
    v2 ^= v3;						// operator ^= IntS1D
    CHECK(v2 == 0x31);
    v3 |= 0x7;						// operator |= int
    CHECK(v3 == 0x77);
    v5 = 0x7000;
    v3 |= v5;						// operator |= IntS1D
    CHECK(v3 == 0x7077);

    v1.Resize(ARR_SZ2, 0, SV_CONTENT_LOSE);
    for (ii = 0; ii < ARR_SZ2; ii++)
    {
        CHECK_EQUAL(0,v1[ii]);
	v1[ii] = ii;
    }
    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;
    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize() == ARR_SZ1);			// Slice method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == (ii + sstart));

    const IntS1D v8 = v1;
    RIntS1DIter ri1;					// read iterator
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
    RWIntS1DIter wi1;
    for (wi1 = v4.Begin(); !wi1.End(); ++wi1)		// Begin, End, operator ++
	*wi1 = cnt++; 
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v4[ii] == (234 + ii));
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v8[ii] == ii);				// check smart copy

    IntS1D v9(16);
    cnt = 1;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	// should make 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768
	*wi1 = cnt; 
	cnt *= 2;
    }
    // cout << "v9 = " << v9 << endl;
							// recursive iterators
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += *wi1;
	for (RWIntS1DIter wi2 = wi1; !wi2.End(); ++wi2)
	   cnt += *wi2;
    }
    CHECK(cnt == 1048576);
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += *wi1;
	for (RWIntS1DIter wi2 = wi1; !wi2.End(); --wi2)
	   cnt += *wi2;
    }
    CHECK(cnt == 196589);

    v3 = 20;
    CHECK(v2.AnyEqual(sstart + 2) == true);		// AnyEqual method
    CHECK(v3.AnyEqual(6) == false);			// AnyEqual method
    CHECK(v2.AnyEqual(IntS1D(ARR_SZ1, sstart + 2)) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(IntS1D(ARR_SZ1, 6)) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual(142) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual(20) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(IntS1D(ARR_SZ1, 142)) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(IntS1D(ARR_SZ1, 20)) == false);	// AllNotEqual method
    CHECK(v2.AnyLess(sstart + 1) == true);		// AnyLess method
    CHECK(v3.AnyLess(5) == false);			// AnyLess method
    CHECK(v2.AnyLess(IntS1D(ARR_SZ1, sstart + 1)) == true);	// AnyLess method
    CHECK(v3.AnyLess(IntS1D(ARR_SZ1, 5)) == false);		// AnyLess method
    CHECK(v2.AnyLessOrEqual(sstart) == true);		// AnyLessOrEqual method
    CHECK(v3.AnyLessOrEqual(19) == false);		// AnyLessOrEqual method
    CHECK(v2.AnyLessOrEqual(IntS1D(ARR_SZ1, sstart)) == true);	// AnyLessOrEqual method
    CHECK(v3.AnyLessOrEqual(IntS1D(ARR_SZ1, 19)) == false);	// AnyLessOrEqual method
    CHECK(v2.AnyGreater(sstop - 1) == true);		// AnyGreater method
    CHECK(v2.AnyGreater(sstop) == false);		// AnyGreater method
    CHECK(v2.AnyGreater(IntS1D(ARR_SZ1, sstop - 1)) == true);	// AnyGreater method
    CHECK(v2.AnyGreater(IntS1D(ARR_SZ1, sstop)) == false);	// AnyGreater method
    CHECK(v2.AnyGreaterOrEqual(sstop) == true);		// AnyGreaterOrEqual method
    CHECK(v3.AnyGreaterOrEqual(21) == false);		// AnyGreaterOrEqual method
    CHECK(v2.AnyGreaterOrEqual(IntS1D(ARR_SZ1, sstop)) == true);	// AnyGreaterOrEqual method
    CHECK(v3.AnyGreaterOrEqual(IntS1D(ARR_SZ1, 21)) == false);	// AnyGreaterOrEqual method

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

    // Resize tests
    IntS1D v10 ( 5, 0 );
    CHECK_EQUAL(5,v10.GetSize(0));
    CHECK_EQUAL(5,v10.GetSize(1));
    CHECK_EQUAL(0,v10);
    v10.Resize(6);
    CHECK_EQUAL(6,v10.GetSize(0));
    CHECK_EQUAL(6,v10.GetSize(1));
    for(int it = 0; it < 5; ++it)
        CHECK_EQUAL(0,v10[it]);
    v10.Resize(7,42);
    CHECK_EQUAL(7,v10.GetSize(0));
    CHECK_EQUAL(7,v10.GetSize(1));
    CHECK_EQUAL(42,v10[6]);
    for(int it = 0; it < 5; ++it)
        CHECK_EQUAL(0,v10[it]);
    v10.Resize(6);
    CHECK_EQUAL(6,v10.GetSize(0));
    CHECK_EQUAL(6,v10.GetSize(1));
    for(int it = 0; it < 5; ++it)
        CHECK_EQUAL(0,v10[it]);
    v10.Resize(6,84,SV_CONTENT_LOSE);
    CHECK_EQUAL(6,v10.GetSize(0));
    CHECK_EQUAL(6,v10.GetSize(1));
    for(int it = 0; it < 6; ++it)
        CHECK_EQUAL(84,v10[it]);
    v10.Resize(1,42,SV_CONTENT_KEEP);
    CHECK_EQUAL(1,v10.GetSize(0));
    CHECK_EQUAL(1,v10.GetSize(1));
    CHECK_EQUAL(84,v10[0]);
    v10.Resize(1,42,SV_CONTENT_LOSE);
    CHECK_EQUAL(1,v10.GetSize(0));
    CHECK_EQUAL(1,v10.GetSize(1));
    CHECK_EQUAL(42,v10[0]);

    v10.Resize(10,25,SV_CONTENT_LOSE);
    CHECK_EQUAL(10,v10.GetSize(0));
    CHECK_EQUAL(10,v10.GetSize(1));
    for(int it = 0; it < 10; ++it)
        CHECK_EQUAL(25,v10[it]);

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
    IntS1D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v2 = UTL_VOID;
    v1.Resize(10, 20);
    CHECK(v1 == 20);
    v2.Resize(10, 30);
    CHECK(v2 == 30);

    int *ncstart, *ncend;
    const int *cstart, *cend;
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
    const IntS1D cv1 = v1;
    cv1.GetPointers(cstart, cend);
    CHECK(ncstart != NULL);
    CHECK(ncend != NULL);
    CHECK((ncend - ncstart) == 10);
}

// ***************************************************************************** 

TEST(IntMTests)
{
    IntM v1;
    SiteIter si1;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	CHECK((int)v1[*si1] == 0);			// default integer value
    v1 = 10;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	CHECK((int)v1[*si1] == 10);			// operator []
    CHECK(v1 == 10);					// operator == int (all equal)
    CHECK(v1 == IntS(10));				// operator == IntS (all equal)
    CHECK(v1 != 11);					// operator != int (all equal)
    CHECK(v1 != IntS(11));				// operator != IntS (all equal)
    CHECK(v1.AnyEqual(10));				// AnyEqual method
    CHECK(v1.AnyEqual(9) == false);			// AnyEqual method
    v1[SITE_3] = 11;					// site assignment
    CHECK((v1 == 10) == false);				// operator == int (all equal)
    CHECK((v1 != 10) == true);				// operator != int (any not equal)
    CHECK(v1 != 9);					// operator != int (all equal)
    CHECK(v1.AnyEqual(10));				// AnyEqual method
    CHECK(v1.AnyEqual(11));				// AnyEqual method
    v1[SITE_2] = 9;					// site assignment
    CHECK((v1 != 9) == true);				// operator != int (any not equal)
    CHECK((v1 > 8));					// operator > int (all equal)
    CHECK((v1 > IntS(8)));				// operator > IntS (all equal)
    CHECK((v1 > 9) == false);				// operator > int (all equal)
    CHECK((v1 > IntS(9)) == false);			// operator > IntS (all equal)
    CHECK((v1 >= 9));					// operator >= int (all equal)
    CHECK((v1 >= IntS(9)));				// operator >= IntS (all equal)
    CHECK((v1 >= 10) == false);				// operator >= int (all equal)
    CHECK((v1 >= IntS(10)) == false);			// operator >= IntS (all equal)
    CHECK((v1 < 12));					// operator < int (all equal)
    CHECK((v1 < IntS(12)));				// operator < IntS (all equal)
    CHECK((v1 < 11) == false);				// operator < int (all equal)
    CHECK((v1 < IntS(11)) == false);			// operator < IntS (all equal)
    CHECK((v1 <= 11));					// operator <= int (all equal)
    CHECK((v1 <= IntS(11)));				// operator <= IntS (all equal)
    CHECK((v1 <= 10) == false);				// operator <= int (all equal)
    CHECK((v1 <= IntS(10)) == false);			// operator <= IntS (all equal)

    CHECK(v1[SITE_1] == 10);				// check values
    CHECK(v1[SITE_2] == 9);				// check values
    CHECK(v1[SITE_3] == 11);				// check values
    CHECK(v1[SITE_4] == 10);				// check values
    IntM v2(v1);					// initialization constructor = IntM
    CHECK(v2[SITE_1] == 10);				// check values
    CHECK(v2[SITE_2] == 9);				// check values
    CHECK(v2[SITE_3] == 11);				// check values
    CHECK(v2[SITE_4] == 10);				// check values
    IntM v3(18);					// initialization constructor = int
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	CHECK(v3[*si1] == 18);				// operator []

    CHECK((v1 == v2));					// operator == IntM (all equal)
    CHECK((v1 <= v2));					// operator <= IntM (all equal)
    CHECK((v1 >= v2));					// operator >= IntM (all equal)
    ++v2;						// operator post increment
    CHECK((v1 < v2));					// operator < IntM (all equal)
    CHECK((v1 <= v2));					// operator <= IntM (all equal)
    CHECK((v2 > v1));					// operator > IntM (all equal)
    CHECK((v2 >= v1));					// operator >= IntM (all equal)
    --v2;						// operator post decrement
    CHECK((v1 == v2));					// operator == IntM (all equal)
    CHECK((v1 <= v2));					// operator <= IntM (all equal)
    CHECK((v1 >= v2));					// operator >= IntM (all equal)
    --v2;						// operator post decrement
    CHECK((v2 < v1));					// operator < IntM (all equal)
    CHECK((v2 <= v1));					// operator <= IntM (all equal)
    CHECK((v1 > v2));					// operator > IntM (all equal)
    CHECK((v1 >= v2));					// operator >= IntM (all equal)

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

    IntM v4(20);					// int constructor
    CHECK(v4 == 20);					// operator == int
    CHECK(v4 == IntS(20));				// operator == IntS
    CHECK(v4 != v3);					// operator != IntM
    CHECK(v4 > v3);					// operator > IntM
    CHECK(v4 >= v3);					// operator >= IntM
    CHECK(v3 < v4);					// operator < IntM
    CHECK(v3 <= v4);					// operator <= IntM
    v3 = v4;						// operator = IntM
    CHECK(v4 == v3);					// operator == IntM
    CHECK(v4 <= v3);					// operator <= IntM
    CHECK(v4 >= v3);					// operator >= IntM
    v3 = v4 + 3;					// operator + int
    CHECK(v3 == 23);
    v3 += 7;						// operator += int
    CHECK(v3 == 30);
    v3 = v4 - 3;					// operator - int
    CHECK(v3 == 17);
    v3 -= 7;						// operator -= int
    CHECK(v3 == 10);
    v3 = v4 * 2;					// operator * int
    CHECK(v3 == 40);
    v3 *= 5;						// operator *= int
    CHECK(v3 == 200);
    v3 = v4 / 2;					// operator / int
    CHECK(v3 == 10);
    v3 /= 5;						// operator /= int
    CHECK(v3 == 2);
    v3 = v4 % 8;					// operator % int
    CHECK(v3 == 4);
    v3 %= 3;						// operator %= int
    CHECK(v3 == 1);
    IntM v5(7);
    IntM v6(3);
    IntM v7(2);
    IntM v8(5);
    IntM v9(8);
    v3 = v4 + v6;					// operator + IntM
    CHECK(v3 == 23);
    v3 += v5;						// operator += IntM
    CHECK(v3 == 30);
    v3 = v4 - v6;					// operator - IntM
    CHECK(v3 == 17);
    v3 -= v5;						// operator -= IntM
    CHECK(v3 == 10);
    v3 = v4 * v7;					// operator * IntM
    CHECK(v3 == 40);
    v3 *= v8;						// operator *= IntM
    CHECK(v3 == 200);
    v3 = v4 / v7;					// operator / IntM
    CHECK(v3 == 10);
    v3 /= v8;						// operator /= IntM
    CHECK(v3 == 2);
    v3 = v4 % v9;					// operator % IntM
    CHECK(v3 == 4);
    v3 %= v6;						// operator %= IntM

    v3 = v9 << 8;					// operator << int
    CHECK(v3 == 0x800);
    v3 = v9 >> 2;					// operator >> int
    CHECK(v3 == 2);
    v3 = v5 & 0x55;					// operator & int
    CHECK(v3 == 5);
    v3 = v5 | 0x55;					// operator | int
    CHECK(v3 == 0x57);
    v3 = v5 ^ 0x55;					// operator ^ int
    CHECK(v3 == 0x52);

    IntM v10(0x55);
    v3 = v9 << v9;					// operator << IntM
    CHECK(v3 == 0x800);
    v3 = v9 >> v7;					// operator >> IntM
    CHECK(v3 == 2);
    v3 = v5 & v10;					// operator & IntM
    CHECK(v3 == 5);
    v3 = v5 | v10;					// operator | IntM
    CHECK(v3 == 0x57);
    v3 = v5 ^ v10;					// operator ^ IntM
    CHECK(v3 == 0x52);

    v3 = v9;
    v3 <<= 8;						// operator <<= int
    CHECK(v3 == 0x800);
    v3 >>= 2;						// operator >>= int
    CHECK(v3 == 0x200);
    v3 = v5;
    v3 &= 0x55;						// operator &= int
    CHECK(v3 == 5);
    v3 = v5;
    v3 |= 0x55;						// operator |= int
    CHECK(v3 == 0x57);
    v3 = v5;
    v3 ^= 0x55;						// operator ^= int
    CHECK(v3 == 0x52);

    v3 = v9;
    v3 <<= v9;						// operator <<= IntM
    CHECK(v3 == 0x800);
    v3 >>= v7;						// operator >>= IntM
    CHECK(v3 == 0x200);
    v3 = v5;
    v3 &= v10;						// operator &= IntM
    CHECK(v3 == 5);
    v3 = v5;
    v3 |= v10;						// operator |= IntM
    CHECK(v3 == 0x57);
    v3 = v5;
    v3 ^= v10;						// operator ^= IntM
    CHECK(v3 == 0x52);

    v3 = 0x5555FFC0;
    v4 = v3.RotateLeft(6, 16);				// RotateLeft
    CHECK(v4 == 0x5555F03F);
    v3 = v4.RotateRight(9, 16);				// RotateRight
    CHECK(v3 == 0x55551FF8);

    v1 = 10;
    ++v1[SITE_3];
    --v1[SITE_2];
    BoolM b1(v1.Equal(10));				// Equal method
    CHECK(b1[SITE_1] == true);
    CHECK(b1[SITE_2] == false);
    CHECK(b1[SITE_3] == false);
    CHECK(b1[SITE_4] == true);
    b1 = v1.NotEqual(10);				// NotEqual method
    CHECK(b1[SITE_1] == false);
    CHECK(b1[SITE_2] == true);
    CHECK(b1[SITE_3] == true);
    CHECK(b1[SITE_4] == false);
    b1 = v1.Less(11);					// Less method
    CHECK(b1[SITE_1] == true);
    CHECK(b1[SITE_2] == true);
    CHECK(b1[SITE_3] == false);
    CHECK(b1[SITE_4] == true);
    b1 = v1.LessOrEqual(10);				// LessOrEqual method
    CHECK(b1[SITE_1] == true);
    CHECK(b1[SITE_2] == true);
    CHECK(b1[SITE_3] == false);
    CHECK(b1[SITE_4] == true);
    b1 = v1.Greater(9);					// Greater method
    CHECK(b1[SITE_1] == true);
    CHECK(b1[SITE_2] == false);
    CHECK(b1[SITE_3] == true);
    CHECK(b1[SITE_4] == true);
    b1 = v1.GreaterOrEqual(10);				// GreaterOrEqual method
    CHECK(b1[SITE_1] == true);
    CHECK(b1[SITE_2] == false);
    CHECK(b1[SITE_3] == true);
    CHECK(b1[SITE_4] == true);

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
    IntM vv(UTL_VOID);
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

//    v1[SITE_1] = 10;

    v1 = 20;
    CHECK(v1 == 20);
    v2 = 30;
    CHECK(v2 == 30);

//    v1[SITE_10] = 11;
}

// ***************************************************************************** 

static const IntM func2(const IntS &offs)
{
    IntM temp (offs);
    return temp;
}
    
static const IntM func1(const IntS &offs)
{
    return func2(offs);
}

void IntMPerf()
{
    int ii = 0;
    IntM v1;
    double start = ev_GetTime();
    for (ii = 0; ii < NUM_LOOPS; ii++)
	v1 = ii;
    double stop = ev_GetTime();
    fprintf(stdout, "operator = int : Took %fS (%fnS each)\n", stop - start, ((stop - start) / NUM_LOOPS) * 1e9);
    start = ev_GetTime();
    for (ii = 0; ii < NUM_LOOPS; ii++)
	IntM v2(ii);
    stop = ev_GetTime();
    fprintf(stdout, "constructor int: Took %fS (%fnS each)\n", stop - start, ((stop - start) / NUM_LOOPS) * 1e9);
    start = ev_GetTime();
    for (ii = 0; ii < NUM_LOOPS; ii++)
	IntM v2 = v1 + ii;
    stop = ev_GetTime();
    fprintf(stdout, "constructor IntM, operator +: Took %fS (%fnS each)\n", stop - start, ((stop - start) / NUM_LOOPS) * 1e9);
    IntM v3;
    start = ev_GetTime();
    for (ii = 0; ii < NUM_LOOPS; ii++)
	v3 ^= ii;
    stop = ev_GetTime();
    fprintf(stdout, "operator ^= int: Took %fS (%fnS each)\n", stop - start, ((stop - start) / NUM_LOOPS) * 1e9);
    start = ev_GetTime();
    IntS dummy = 303;
    for (ii = 0; ii < NUM_LOOPS; ii++) {
	IntM v2(func1(dummy));
    }
    stop = ev_GetTime();
    fprintf(stdout, "func1 IntM: Took %fS (%fnS each)\n", stop - start, ((stop - start) / NUM_LOOPS) * 1e9);
}

// ***************************************************************************** 

TEST(IntSTests)
{
    IntS v1;
    CHECK((int)v1 == 0);				// default integer value, operator int
    v1 = 10;
    CHECK((int)v1 == 10);				// operator =, operator int
    CHECK(v1 == 10);					// operator == int
    CHECK(v1 != 9);					// operator != int
    CHECK(v1 < 11);					// operator less than int
    CHECK(v1 > 9);					// operator greater than int
    CHECK(v1 <= 11);					// operator <= int
    CHECK(v1 <= 10);					// operator <= int
    CHECK(v1 >= 9);					// operator <= int
    CHECK(v1 >= 10);					// operator <= int

    IntS v2 = 20;					// int constructor
    CHECK(v2 == 20);
    CHECK(v2 != v1);					// operator != IntS
    CHECK(v2 > v1);					// operator > IntS
    CHECK(v2 >= v1);					// operator >= IntS
    CHECK(v1 < v2);					// operator < IntS
    CHECK(v1 <= v2);					// operator <= IntS
    v1 = v2;						// operator = IntS
    CHECK(v2 == v1);					// operator == IntS
    CHECK(v2 <= v1);					// operator <= IntS
    CHECK(v2 >= v1);					// operator >= IntS
    v1 = v2 + 3;					// operator + int
    CHECK(v1 == 23);
    v1 += 7;						// operator += int
    CHECK(v1 == 30);
    v1 = v2 - 3;					// operator - int
    CHECK(v1 == 17);
    v1 -= 7;						// operator -= int
    CHECK(v1 == 10);
    v1 = v2 * 2;					// operator * int
    CHECK(v1 == 40);
    v1 *= 5;						// operator *= int
    CHECK(v1 == 200);
    v1 = v2 / 2;					// operator / int
    CHECK(v1 == 10);
    v1 /= 5;						// operator /= int
    CHECK(v1 == 2);
    v1 = v2 % 8;					// operator % int
    CHECK(v1 == 4);
    v1 %= 3;						// operator %= int
    CHECK(v1 == 1);
    IntS v3 = 7;
    IntS v4 = 3;
    IntS v5 = 2;
    IntS v6 = 5;
    IntS v7 = 8;
    v1 = v2 + v4;					// operator + IntS
    CHECK(v1 == 23);
    v1 += v3;						// operator += IntS
    CHECK(v1 == 30);
    v1 = v2 - v4;					// operator - IntS
    CHECK(v1 == 17);
    v1 -= v3;						// operator -= IntS
    CHECK(v1 == 10);
    v1 = v2 * v5;					// operator * IntS
    CHECK(v1 == 40);
    v1 *= v6;						// operator *= IntS
    CHECK(v1 == 200);
    v1 = v2 / v5;					// operator / IntS
    CHECK(v1 == 10);
    v1 /= v6;						// operator /= IntS
    CHECK(v1 == 2);
    v1 = v2 % v7;					// operator % IntS
    CHECK(v1 == 4);
    v1 %= v4;						// operator %= IntS

    v1 = v7 << 8;					// operator << int
    CHECK(v1 == 0x800);
    v1 = v7 >> 2;					// operator >> int
    CHECK(v1 == 2);
    v1 = v3 & 0x55;					// operator & int
    CHECK(v1 == 5);
    v1 = v3 | 0x55;					// operator | int
    CHECK(v1 == 0x57);
    v1 = v3 ^ 0x55;					// operator ^ int
    CHECK(v1 == 0x52);

    IntS v8 = 0x55;
    v1 = v7 << v7;					// operator << IntS
    CHECK(v1 == 0x800);
    v1 = v7 >> v5;					// operator >> IntS
    CHECK(v1 == 2);
    v1 = v3 & v8;					// operator & IntS
    CHECK(v1 == 5);
    v1 = v3 | v8;					// operator | IntS
    CHECK(v1 == 0x57);
    v1 = v3 ^ v8;					// operator ^ IntS
    CHECK(v1 == 0x52);

    v1 = v7;
    v1 <<= 8;						// operator <<= int
    CHECK(v1 == 0x800);
    v1 >>= 2;						// operator >>= int
    CHECK(v1 == 0x200);
    v1 = v3;
    v1 &= 0x55;						// operator &= int
    CHECK(v1 == 5);
    v1 = v3;
    v1 |= 0x55;						// operator |= int
    CHECK(v1 == 0x57);
    v1 = v3;
    v1 ^= 0x55;						// operator ^= int
    CHECK(v1 == 0x52);

    v1 = v7;
    v1 <<= v7;						// operator <<= IntS
    CHECK(v1 == 0x800);
    v1 >>= v5;						// operator >>= IntS
    CHECK(v1 == 0x200);
    v1 = v3;
    v1 &= v8;						// operator &= IntS
    CHECK(v1 == 5);
    v1 = v3;
    v1 |= v8;						// operator |= IntS
    CHECK(v1 == 0x57);
    v1 = v3;
    v1 ^= v8;						// operator ^= IntS
    CHECK(v1 == 0x52);

    v1 = 0x5555FFC0;
    v2 = v1.RotateLeft(6, 16);				// RotateLeft
    CHECK(v2 == 0x5555F03F);
    v1 = v2.RotateRight(9, 16);				// RotateRight
    CHECK(v1 == 0x55551FF8);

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
    IntS vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v1 = 20;
    CHECK(v1 == 20);
    v2 = 30;
    CHECK(v2 == 30);
}

// ***************************************************************************** 

TEST(IntSLTests)
{
    IntSL v1(10);					// initialization constructor
    CHECK(v1.GetSize() == 10);
    IntSL v2(10, 23);					// initialization constructor
    CHECK(v2.GetSize() == 10);
    int ii = 0;
    for (ii = 0; ii < 10; ii++)
	CHECK(v2[ii] == 23);				// operator index read
    CHECK(v2 == 23);					// operator == int
    CHECK((v2 == 22) == false);				// operator == int
    CHECK(v2 < 24);					// operator < int
    CHECK((v2 < 22) == false);				// operator < int
    CHECK(v2 <= 24);					// operator <= int
    CHECK(v2 <= 23);					// operator <= int
    CHECK((v2 <= 22) == false);				// operator <= int
    CHECK(v2 > 22);					// operator > int
    CHECK((v2 > 24) == false);				// operator > int
    CHECK(v2 >= 22);					// operator >= int
    CHECK(v2 >= 23);					// operator >= int
    CHECK((v2 >= 24) == false);				// operator >= int
    for (ii = 0; ii < 10; ii++)
	v1[ii] = ii;					// operator index write
    for (ii = 0; ii < 10; ii++)
	CHECK(v1[ii] == ii);
    IntSL v3 = v1;					// copy constructor
    CHECK(v1 == v3);					// operator == IntSL
    CHECK(v1 >= v3);					// operator >= IntSL
    CHECK(v3 <= v1);					// operator <= IntSL
    for (ii = 0; ii < 10; ii++)
	CHECK(v3[ii] == ii);
    v1[2] = 20;
    for (ii = 0; ii < 10; ii++)
	CHECK(v3[ii] == ii);				// test smart copy
    CHECK((v1 == v3) == false);				// operator == IntSL
    CHECK(v1 != v3);					// operator != IntSL
    CHECK(v3 < v1);					// operator < IntSL
    CHECK(v3 <= v1);					// operator <= IntSL
    CHECK(v1 > v3);					// operator > IntSL
    CHECK(v1 >= v3);					// operator >= IntSL
    v1[2] = 2;
    CHECK(v1 == v3);					// operator == IntSL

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
    v2 += v1;						// operator += IntSL
    CHECK(v1 == v2);
    v2 -= v1;						// operator -= IntSL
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
    IntSLIter it1;
    int cnt = 0;
    for (it1 = v3.Begin(); !it1.End(); ++it1)		// Begin and End methods, iterator operator ++
	CHECK(*it1 == v3[cnt++]);
    CHECK(cnt == v3.GetSize());
    cnt = 0;
    for (IntSLIter it2 = v2.Begin(); !it2.End(); it2 += 2)	// Begin and End methods, iterator operator +=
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
    int sum = 0;
    for (it1 = v3.Begin(); !it1.End(); ++it1) {
	for (IntSLIter it3 = it1; !it3.End(); ++it3) {	// nested iterators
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
    IntSL v4;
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
    CHECK((v1 == v2) != (v1 != v2));
    CHECK((v1 < v2) == false);
    CHECK((v1 <= v2) == false);
    CHECK((v1 > v2) == false);
    CHECK((v1 >= v2) == false);
    IntSL vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v2 = UTL_VOID;
    v1.Resize(10, 20);
    CHECK(v1 == 20);
    v2.Resize(10, 30);
    CHECK(v2 == 30);
}

// ***************************************************************************** 

TEST(IntMLTests)
{
    IntML v1(10);					// initialization constructor
    CHECK(v1.GetSize() == 10);
    IntML v2(10, 23);					// initialization constructor
    CHECK(v2.GetSize() == 10);
    int ii = 0;
    SiteIter si1;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (ii = 0; ii < 10; ii++)
	    CHECK(v2[*si1][ii] == 23);			// operator site index
    for (ii = 0; ii < 10; ii++)
	CHECK(v2[ii] == 23);				// operator index for read
    IntSL comp1(10, 23);
    CHECK(v2 == 23);					// operator == int
    CHECK((v2 == 22) == false);				// operator == int
    CHECK(v2 == comp1);					// operator == IntSL
    CHECK(v2 < 24);					// operator < int
    CHECK((v2 < comp1) == false);			// operator < IntSL
    CHECK((v2 < 22) == false);				// operator < int
    CHECK(v2 <= 24);					// operator <= int
    CHECK(v2 <= 23);					// operator <= int
    CHECK(v2 <= comp1);					// operator <= IntSL
    CHECK((v2 <= 22) == false);				// operator <= int
    CHECK(v2 > 22);					// operator > int
    CHECK((v2 > 24) == false);				// operator > int
    CHECK((v2 > comp1) == false);			// operator > IntSL
    CHECK(v2 >= 22);					// operator >= int
    CHECK(v2 >= 23);					// operator >= int
    CHECK(v2 >= comp1);					// operator >= IntSL
    CHECK((v2 >= 24) == false);				// operator >= int
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (ii = 0; ii < 10; ii++)
	    v1[*si1][ii] = ii;				// operator index write
    CHECK(v1 == v1[SITE_1]);				// operator == IntSL
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (ii = 0; ii < 10; ii++)
	    CHECK(v1[*si1][ii] == ii);
    IntML v3 = v1;					// copy constructor
    CHECK(v1 == v3);					// operator == IntML
    CHECK(v1 >= v3);					// operator >= IntML
    CHECK(v3 <= v1);					// operator <= IntML
    for (ii = 0; ii < 10; ii++)
	CHECK(v3[ii] == ii);
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	v1[*si1][2] = 20;
    for (ii = 0; ii < 10; ii++)
	CHECK(v3[ii] == ii);				// test smart copy
    CHECK((v1 == v3) == false);				// operator == IntML
    CHECK(v1 != v3);					// operator != IntML
    CHECK(v3 < v1);					// operator < IntML
    CHECK(v3 <= v1);					// operator <= IntML
    CHECK(v1 > v3);					// operator > IntML
    CHECK(v1 >= v3);					// operator >= IntML
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	v1[*si1][2] = 2;
    CHECK(v1 == v3);					// operator == IntML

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
    v2 += v1;						// operator += IntML
    CHECK(v1 == v2);
    v2 -= v1;						// operator -= IntML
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
    IntSLIter it1;
    IntM vsize(v3.GetSize());
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1) {
    	int cnt = 0;
    	for (it1 = v3[*si1].Begin(); !it1.End(); ++it1)		// Begin and End methods, iterator operator ++
	    CHECK(*it1 == v3[*si1][cnt++]);
    	CHECK(cnt == vsize[*si1]);
    }
    int cnt = 0;
    v3.Erase();
    CHECK(v3.GetSize() == 0);
    CHECK(v3.Empty() == true);
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (it1 = v3[*si1].Begin(); !it1.End(); ++it1)
	    CHECK(false);

    for (ii = 0; ii < 10; ii++)
	v3 += ii;
    cnt = 0;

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
    IntML v4;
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
    CHECK((v1 == v2) != (v1 != v2));
    CHECK((v1 < v2) == false);
    CHECK((v1 <= v2) == false);
    CHECK((v1 > v2) == false);
    CHECK((v1 >= v2) == false);
    IntML vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v2 = UTL_VOID;
    v1.Resize(10, 20);
    CHECK(v1 == 20);
    v2.Resize(10, 30);
    CHECK(v2 == 30);

    IntM ms1;
    cnt = 13;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	ms1[*si1] = cnt++;
    IntM2D v10(2, 8, ms1);
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v10[*si1] == ms1[*si1]);
    ++ms1;
    v10 = ms1;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v10[*si1] == ms1[*si1]);
    ++ms1;
    v10.Resize(3, 5, ms1, SV_CONTENT_LOSE);
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v10[*si1] == ms1[*si1]);
}

// ***************************************************************************** 

IntS gs = 23;
IntM gm(27);
IntS1D gs1d(ARR_SZ1, 29);
IntM1D gm1d(ARR_SZ1, 31);
IntSL gsl(ARR_SZ1, 33);
IntML gml(ARR_SZ1, 37);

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

static const IntS func2(int offs)
{
// cout << "enter func2" << endl;
    IntS temp = offs;
// cout << "exit func2" << endl;
    return temp;
}
    
static const IntS func1(int offs)
{
// cout << "enter func1" << endl;
    return func2(offs);
}

void IntSPerf()
{
    int ii = 0;
    IntS v1;
    double start = ev_GetTime();
    for (ii = 0; ii < NUM_LOOPS; ii++)
	v1 = ii;
    double stop = ev_GetTime();
    fprintf(stdout, "operator = int : Took %fS (%fnS each)\n", stop - start, ((stop - start) / NUM_LOOPS) * 1e9);
    start = ev_GetTime();
    for (ii = 0; ii < NUM_LOOPS; ii++)
	IntS v2 = ii;
    stop = ev_GetTime();
    fprintf(stdout, "constructor int: Took %fS (%fnS each)\n", stop - start, ((stop - start) / NUM_LOOPS) * 1e9);
    start = ev_GetTime();
    for (ii = 0; ii < NUM_LOOPS; ii++)
	IntS v2 = v1 + ii;
    stop = ev_GetTime();
    fprintf(stdout, "constructor IntS, operator +: Took %fS (%fnS each)\n", stop - start, ((stop - start) / NUM_LOOPS) * 1e9);
    IntS v3;
    start = ev_GetTime();
    for (ii = 0; ii < NUM_LOOPS; ii++)
	v3 ^= ii;
    stop = ev_GetTime();
    fprintf(stdout, "operator ^= int: Took %fS (%fnS each)\n", stop - start, ((stop - start) / NUM_LOOPS) * 1e9);
    start = ev_GetTime();
    for (ii = 0; ii < NUM_LOOPS; ii++) {
	IntS v2 = func1(ii);
    }
    stop = ev_GetTime();
    fprintf(stdout, "func1 IntS: Took %fS (%fnS each)\n", stop - start, ((stop - start) / NUM_LOOPS) * 1e9);
}

// ***************************************************************************** 

#if 0
TEST(SVOffset)
{
    const int ARR_DIM1 = 20;
    const int ARR_DIM2 = 20;

    // S1D
    IntS1D s1d1(ARR_DIM1);
    for(int ii = 0; ii < ARR_DIM1; ++ii)
        s1d1[ii] = ii;

    for(int ii = 0; ii < ARR_DIM1; ++ii)
        CHECK_EQUAL(ii,s1d1[ii]);

    for(int oi = 0; oi < ARR_DIM1/2; ++oi)
    {
        s1d1.SetOffset(oi);
        CHECK_EQUAL(oi,s1d1.GetOffset());
        for(int ii = 0; ii < ARR_DIM1/2; ++ii)
            CHECK_EQUAL(oi+ii,s1d1[ii]);
    }

    // M1D
    IntM1D m1d1(ARR_DIM1);
    for(int ii = 0; ii < ARR_DIM1; ++ii)
    {
        m1d1[SITE_1][ii] = ii;
        m1d1[SITE_2][ii] = ii;
        m1d1[SITE_3][ii] = ii;
        m1d1[SITE_4][ii] = ii;
    }

    for(int ii = 0; ii < ARR_DIM1; ++ii)
    {
        CHECK_EQUAL(ii,m1d1[ii]);
        CHECK_EQUAL(ii,m1d1[ii][SITE_1]);
        CHECK_EQUAL(ii,m1d1[ii][SITE_2]);
        CHECK_EQUAL(ii,m1d1[ii][SITE_3]);
        CHECK_EQUAL(ii,m1d1[ii][SITE_4]);
        CHECK_EQUAL(ii,m1d1[SITE_1][ii]);
        CHECK_EQUAL(ii,m1d1[SITE_2][ii]);
        CHECK_EQUAL(ii,m1d1[SITE_3][ii]);
        CHECK_EQUAL(ii,m1d1[SITE_4][ii]);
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
    IntS2D s2d1(ARR_DIM1, ARR_DIM2);
    for(int xx = 0; xx < ARR_DIM1; ++xx)
        for(int yy = 0; yy < ARR_DIM2; ++yy)
            s2d1[xx][yy] = xx;

    for(int xx = 0; xx < ARR_DIM1; ++xx)
    {
        CHECK_EQUAL(xx,s2d1[xx]);
        for(int yy = 0; yy < ARR_DIM2; ++yy)
            CHECK_EQUAL(xx,s2d1[xx][yy]);
    }

    for(int oi = 0; oi < ARR_DIM1/2; ++oi)
    {
        s2d1.SetOffset(oi);
        CHECK_EQUAL(oi,s2d1.GetOffset());
        for(int xx = 0; xx < ARR_DIM1/2; ++xx)
        {
            int val = oi + xx;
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
            int val = xx * 100 + oi;
            CHECK_EQUAL(oi,s2d1[xx].GetOffset());
            for(int yy = 0; yy < ARR_DIM2/2; ++yy)
                CHECK_EQUAL(val + yy,s2d1[xx][yy]);
        }
    }


    // M2D
    IntM2D m2d1(ARR_DIM1, ARR_DIM2);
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
        CHECK_EQUAL(xx,m2d1[xx]);
        CHECK_EQUAL(xx,m2d1[xx]);
        CHECK_EQUAL(xx,m2d1[xx][SITE_1]);
        CHECK_EQUAL(xx,m2d1[xx][SITE_2]);
        CHECK_EQUAL(xx,m2d1[xx][SITE_3]);
        CHECK_EQUAL(xx,m2d1[xx][SITE_4]);
        CHECK_EQUAL(xx,m2d1[SITE_1][xx]);
        CHECK_EQUAL(xx,m2d1[SITE_2][xx]);
        CHECK_EQUAL(xx,m2d1[SITE_3][xx]);
        CHECK_EQUAL(xx,m2d1[SITE_4][xx]);
        for(int yy = 0; yy < ARR_DIM2; ++yy)
        {
            CHECK_EQUAL(xx,m2d1[xx][yy]);
            CHECK_EQUAL(xx,m2d1[SITE_1][xx][yy]);
            CHECK_EQUAL(xx,m2d1[SITE_2][xx][yy]);
            CHECK_EQUAL(xx,m2d1[SITE_3][xx][yy]);
            CHECK_EQUAL(xx,m2d1[SITE_4][xx][yy]);
            CHECK_EQUAL(xx,m2d1[xx][yy][SITE_1]);
            CHECK_EQUAL(xx,m2d1[xx][yy][SITE_2]);
            CHECK_EQUAL(xx,m2d1[xx][yy][SITE_3]);
            CHECK_EQUAL(xx,m2d1[xx][yy][SITE_4]);
            CHECK_EQUAL(xx,m2d1[xx][SITE_1][yy]);
            CHECK_EQUAL(xx,m2d1[xx][SITE_2][yy]);
            CHECK_EQUAL(xx,m2d1[xx][SITE_3][yy]);
            CHECK_EQUAL(xx,m2d1[xx][SITE_4][yy]);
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
            CHECK_EQUAL(val,m2d1[xx]);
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
            int val = xx * 100 + yy;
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
                int ival = val + yy;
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
// ***************************************************************************** 

TEST(Conversion)
{
    IntM im1(10);
    UnsignedM um1(im1);
    FloatM fm1(im1);
    CHECK_EQUAL(im1,um1);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        CHECK_CLOSE((double)fm1[(*si1)],(double)(int)im1[(*si1)],0.001);
}

// ***************************************************************************** 

#include <dev/UTLDriverManager.h>
bool PreSetup(void)
{
    // unison managers
    UTL_DRIVER_MANAGER          *pDM = UTL_DRIVER_MANAGER::GetDriverManager();

    pDM->LoadDrivers( UTL_DRIVER_TYPE_GENERIC_APPS );
        //      these are the only physical drivers we need
    pDM->LoadDriver( "global_xs_digital" );
    if ( pDM->GetDriver( "global_xs_digital" ) == NULL ) {
        printf( "\n    Driver global_xs_digital failed to load\n" );
    }
    pDM->Initialize();

    return true;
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

//    IntSPerf(ST);
//    IntMPerf(ST);

    return true;
}

SIMPLE_RUN_ALL_WITH_PRE_AND_POST_SETUP(PreSetup, SetupSites);

