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

int CountNum(bool cond, const BoolS1D &b1)
{
    int ret = 0;
    for (RBoolS1DIter it1 = b1.Begin(); !it1.End(); ++it1)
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

TEST(UnsignedM2DTests)
{
    UnsignedM2D v1;						// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    CHECK(v1.GetSize(1) == 0);				// GetSize(dim) method
    CHECK(v1.GetSize(2) == 0);				// GetSize(dim) method
    SiteIter si1;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v1[*si1].GetSize() == 0);			// operator index SITE
    UnsignedM2D v2(ARR22_SZ1, ARR21_SZ1);			// initialization constructor, size only
    CHECK(v2.GetSize() == (ARR22_SZ1 * ARR21_SZ1));	// GetSize method
    CHECK(v2.GetSize(1) == ARR21_SZ1);			// GetSize(dim) method
    CHECK(v2.GetSize(2) == ARR22_SZ1);			// GetSize(dim) method
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v2[*si1].GetSize() == (ARR22_SZ1 * ARR21_SZ1));		// operator index SITE
    int ii = 0;
    for (ii = 0; ii < ARR22_SZ1; ii++)
	v2.SetValue(ii, UnsignedM1D(ARR21_SZ1, ii));		// SetValue method
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v2[ii] == ii);				// operator index
    v2 = 32;						// operator = int
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v2[ii] == 32);				// operator index read
    UnsignedM2D v3(ARR22_SZ1, ARR21_SZ1, 34);		// initialization constructor, size and value
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v3[ii] == 34);				// operator index read

    ++v2;						// operator ++ post
    ++v2;						// operator ++ pre
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v2[ii] == 34);
    CHECK(v2 == v3);					// operator == UnsignedM2D
    CHECK(v2 == 34);					// operator == int
    --v3;						// operator -- post
    --v3;						// operator -- pre
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v3[ii] == 32);
    CHECK((v2 == v3) == false);				// operator == UnsignedM2D
    CHECK((v3 == 34) == false);				// operator == int
    CHECK(v2 != v3);					// operator != UnsignedM2D
    CHECK(v3 != 34);					// operator != int

    v1.Resize(ARR22_SZ2, ARR21_SZ2);			// Resize method, no initialization
    CHECK(v1.GetSize(1) == ARR21_SZ2);
    CHECK(v1.GetSize(2) == ARR22_SZ2);
    v1 = 0x55555555;
    UnsignedM2D v4 = ~v1;					// operator ~
    CHECK(v4 == 0xAAAAAAAA);

    UnsignedS2D sv1(ARR22_SZ1, ARR21_SZ1), sv2(ARR22_SZ1, ARR21_SZ1), sv3(ARR22_SZ1, ARR21_SZ1), sv4(ARR22_SZ1, ARR21_SZ1);
    v2 = v3 + 4;					// operator + int
    CHECK(v2 == 36);
    UnsignedM2D v5 = v2 + v3;				// operator + UnsignedM2D
    CHECK(v5 == 68);
    v2 = v5 - 33;					// operator - int
    CHECK(v2 == 35);
    v3 = v5 - v2;					// operator - UnsignedM2D
    CHECK(v3 == 33);

    v2 = sv2 = 10;
    v3 = sv3 = 5;
    v5 = v2 * 8;					// operator * int
    CHECK(v5 == 80);
    v5 = v2 * v3;					// operator * UnsignedM2D
    CHECK(v5 == 50);
    v3 = v5 / 25;					// operator / int
    CHECK(v3 == 2);
    v5 = v2 / v3;					// operator / UnsignedM2D
    CHECK(v5 == 5);
    v3 = v2 % 7;					// operator % int
    CHECK(v3 == 3);
    sv1 = 7;
    v3 = v2 % sv1;					// operator % UnsignedS2D
    CHECK(v3 == 3);
    v5 = v2 % v3;					// operator % UnsignedM2D
    CHECK(v5 == 1);

    v2 = 0x80;
    v5 = v2 << 4;					// operator << int
    CHECK(v5 == 0x800);
    v3 = v5 >> 3;					// operator >> int
    CHECK(v3 == 0x100);
    sv3 = 3;
    v5 = v2 << sv3;					// operator << UnsignedS2D
    CHECK(v5 == 0x400);
    v5 = v2 >> sv3;					// operator >> UnsignedS2D
    CHECK(v5 == 0x10);
    v3 = 3;
    v5 = v2 << v3;					// operator << UnsignedM2D
    CHECK(v5 == 0x400);
    v5 = v2 >> v3;					// operator >> UnsignedM2D
    CHECK(v5 == 0x10);

    v2 = 0x777;
    v5 = v2 & 0x70;					// operator & int
    CHECK(v5 == 0x70);
    sv1 = 0x70;
    v3 = v2 & sv1;					// operator & UnsignedS2D
    CHECK(v3 == 0x70);
    v3 = v2 & v5;					// operator & UnsignedM2D
    CHECK(v3 == 0x70);
    v2 = v3 ^ 0x31;					// operator ^ int
    CHECK(v2 == 0x41);
    sv1 = 0x70;
    v3 = v2 ^ sv1;					// operator ^ UnsignedS2D
    CHECK(v3 == 0x31);
    v3 = v2 ^ v5;					// operator ^ UnsignedM2D
    CHECK(v3 == 0x31);
    v2 = v5 | 0x7;					// operator | int
    CHECK(v2 == 0x77);
    sv1 = 0x7000;
    v3 = v2 | sv1;					// operator | UnsignedS2D
    CHECK(v3 == 0x7077);
    v5 = 0x7000;
    v3 = v2 | v5;					// operator | UnsignedM2D
    CHECK(v3 == 0x7077);

    for (ii = 0; ii < ARR22_SZ1; ii++) {
	sv1[ii] = ii + 1;
	sv2[ii] = ii + 2;
	sv3[ii] = ii + 3;
	sv4[ii] = ii + 4;
    }
    v2 = sv1;						// operator = UnsignedS2D
    CHECK(v2 == sv1);
    v2 += sv4;						// operator += UnsignedS2D
    v2 -= sv2;						// operator -= UnsignedS2D
    CHECK(v2 == sv3);
    v3 = v2 + sv3;					// operator + UnsignedS2D
    v2 = v3 - sv4;					// operator - UnsignedS2D
    CHECK(v2 == sv2);
    v3 = 10;
    v3 *= sv1;						// operator *= UnsignedS2D
    v3 += 10;
    v3 /= sv2;						// operator /= UnsignedS2D
    CHECK(v3 == 10);
    v5 = 11;
    v2 = v5 * sv2;					// operator * UnsignedS2D
    v3 = v2 + 11;
    v2 = v3 / sv3;					// operator / UnsignedS2D
    CHECK(v2 == 11);
    
    v2 = 10;
    v3 = 11;
    v5 = 12;
    UnsignedM2D v6(ARR22_SZ1, ARR21_SZ1, 11);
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
    CHECK((v6 == v2) == false);				// operator == UnsignedM2D
    CHECK((v6 == v3) == true);				// operator == UnsignedM2D
    CHECK((v6 == v5) == false);				// operator == UnsignedM2D
    CHECK((v6 != v2) == true);				// operator != UnsignedM2D
    CHECK((v6 != v3) == false);				// operator != UnsignedM2D
    CHECK((v6 != v5) == true);				// operator != UnsignedM2D
    CHECK((v6 < v2) == false);				// operator < UnsignedM2D
    CHECK((v6 < v3) == false);				// operator < UnsignedM2D
    CHECK((v6 < v5) == true);				// operator < UnsignedM2D
    CHECK((v6 <= v2) == false);				// operator <= UnsignedM2D
    CHECK((v6 <= v3) == true);				// operator <= UnsignedM2D
    CHECK((v6 <= v5) == true);				// operator <= UnsignedM2D
    CHECK((v6 > v2) == true);				// operator > UnsignedM2D
    CHECK((v6 > v3) == false);				// operator > UnsignedM2D
    CHECK((v6 > v5) == false);				// operator > UnsignedM2D
    CHECK((v6 >= v2) == true);				// operator >= UnsignedM2D
    CHECK((v6 >= v3) == true);				// operator >= UnsignedM2D
    CHECK((v6 >= v5) == false);				// operator >= UnsignedM2D
    v1 = 11;
    CHECK((v6 == v1) == false);				// different sizes

    sv1 = 10;
    sv2 = 11;
    sv3 = 12;
    CHECK((v6 == sv1) == false);			// operator == UnsignedS2D
    CHECK((v6 == sv2) == true);				// operator == UnsignedS2D
    CHECK((v6 == sv3) == false);			// operator == UnsignedS2D
    CHECK((v6 != sv1) == true);				// operator != UnsignedS2D
    CHECK((v6 != sv2) == false);			// operator != UnsignedS2D
    CHECK((v6 != sv3) == true);				// operator != UnsignedS2D
    CHECK((v6 < sv1) == false);				// operator < UnsignedS2D
    CHECK((v6 < sv2) == false);				// operator < UnsignedS2D
    CHECK((v6 < sv3) == true);				// operator < UnsignedS2D
    CHECK((v6 <= sv1) == false);			// operator <= UnsignedS2D
    CHECK((v6 <= sv2) == true);				// operator <= UnsignedS2D
    CHECK((v6 <= sv3) == true);				// operator <= UnsignedS2D
    CHECK((v6 > sv1) == true);				// operator > UnsignedS2D
    CHECK((v6 > sv2) == false);				// operator > UnsignedS2D
    CHECK((v6 > sv3) == false);				// operator > UnsignedS2D
    CHECK((v6 >= sv1) == true);				// operator >= UnsignedS2D
    CHECK((v6 >= sv2) == true);				// operator >= UnsignedS2D
    CHECK((v6 >= sv3) == false);			// operator >= UnsignedS2D

    v1.Resize(ARR22_SZ1, ARR21_SZ1);
    v4.Resize(ARR22_SZ1, ARR21_SZ1);

    UnsignedM2D v7 = v3;					// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == 11);
    v3 = 9;
    CHECK(v7 == 11);					// check smart copy
    CHECK(v3 == 9);
    v1 = v6;						// operator = UnsignedM2D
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
    v1 += v6;						// operator += UnsignedM2D
    CHECK(v1 == 31);
    v4 += v3;						// operator += UnsignedM2D
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v4[ii] == (ii + 6));

    v1 -= 6;						// operator -= int
    CHECK(v1 == 25);
    v1 -= v6;						// operator -= UnsignedM2D
    CHECK(v1 == 14);
    v4 -= 1;						// operator -= int
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v4[ii] == (ii + 5));
    v4 -= v5;						// operator -= UnsignedM2D
    CHECK(v4 == 4);

    v6 *= 4;						// operator *= int
    CHECK(v6 == 44);
    v6 *= v1;						// operator *= UnsignedM2D
    CHECK(v6 == 616);
    
    v6 /= 4;						// operator /= int
    CHECK(v6 == 154);
    v6 /= v1;						// operator /= UnsignedM2D
    CHECK(v6 == 11);

    v6 %= 6;						// operator %= int
    CHECK(v6 == 5);
    v6 %= v4;						// operator %= UnsignedM2D
    CHECK(v6 == 1);
    v6 = 5;
    sv1 = 3;
    v6 %= sv1;						// operator %= UnsignedS2D
    CHECK(v6 == 2);

    v2 = 0x80;
    v2 <<= 4;						// operator <<= int
    CHECK(v2 == 0x800);
    v2 >>= 3;						// operator >>= int
    CHECK(v2 == 0x100);
    v3 = 2;
    v4 = 6;
    v2 <<= v3;						// operator <<= UnsignedM2D
    CHECK(v2 == 0x400);
    v2 >>= v4;						// operator >>= UnsignedM2D
    CHECK(v2 == 0x10);
    sv1 = 5;
    sv2 = 4;
    v2 <<= sv1;						// operator <<= UnsignedS2D
    CHECK(v2 == 0x200);
    v2 >>= sv2;						// operator >>= UnsignedS2D
    CHECK(v2 == 0x20);
    
    v2 = 0x777;
    v3 = 0x777;
    v2 &= 0x70;						// operator &= int
    CHECK(v2 == 0x70);
    v3 &= v2;						// operator &= UnsignedM2D
    CHECK(v3 == 0x70);
    v2 ^= 0x31;						// operator ^= int
    CHECK(v2 == 0x41);
    v2 ^= v3;						// operator ^= UnsignedM2D
    CHECK(v2 == 0x31);
    v3 |= 0x7;						// operator |= int
    CHECK(v3 == 0x77);
    v5 = 0x7000;
    v3 |= v5;						// operator |= UnsignedM2D
    CHECK(v3 == 0x7077);
    v2 = 0x777;
    sv1 = 0x70;
    v2 &= sv1;						// operator &= UnsignedS2D
    CHECK(v2 == 0x70);
    sv2 = 0x31;
    v2 ^= sv2;						// operator ^= UnsignedS2D
    CHECK(v2 == 0x41);
    v2 |= sv2;						// operator |= UnsignedS2D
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
    CHECK(v2.AnyEqual(UnsignedS2D(ARR22_SZ1, ARR21_SZ2, sstart + 2)) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(UnsignedS2D(ARR22_SZ1, ARR21_SZ1, 6)) == false);		// AnyEqual method
    CHECK(v2.AnyEqual(UnsignedM2D(ARR22_SZ1, ARR21_SZ2, sstart + 2)) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(UnsignedM2D(ARR22_SZ1, ARR21_SZ1, 6)) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual(142) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual(20) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(UnsignedS2D(ARR22_SZ1, ARR21_SZ2, 142)) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(UnsignedS2D(ARR22_SZ1, ARR21_SZ1, 20)) == false);	// AllNotEqual method
    CHECK(v2.AllNotEqual(UnsignedM2D(ARR22_SZ1, ARR21_SZ2, 142)) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(UnsignedM2D(ARR22_SZ1, ARR21_SZ1, 20)) == false);	// AllNotEqual method
    CHECK(v2.AnyLess(sstart + 1) == true);		// AnyLess method
    CHECK(v3.AnyLess(5) == false);			// AnyLess method
    CHECK(v2.AnyLess(UnsignedS2D(ARR22_SZ1, ARR21_SZ2, sstart + 1)) == true);	// AnyLess method
    CHECK(v3.AnyLess(UnsignedS2D(ARR22_SZ1, ARR21_SZ1, 5)) == false);		// AnyLess method
    CHECK(v2.AnyLess(UnsignedM2D(ARR22_SZ1, ARR21_SZ2, sstart + 1)) == true);	// AnyLess method
    CHECK(v3.AnyLess(UnsignedM2D(ARR22_SZ1, ARR21_SZ1, 5)) == false);		// AnyLess method
    CHECK(v2.AnyLessOrEqual(sstart) == true);		// AnyLessOrEqual method
    CHECK(v3.AnyLessOrEqual(19) == false);		// AnyLessOrEqual method
    CHECK(v2.AnyLessOrEqual(UnsignedS2D(ARR22_SZ1, ARR21_SZ2, sstart)) == true);	// AnyLessOrEqual method
    CHECK(v3.AnyLessOrEqual(UnsignedS2D(ARR22_SZ1, ARR21_SZ1, 19)) == false);	// AnyLessOrEqual method
    CHECK(v2.AnyLessOrEqual(UnsignedM2D(ARR22_SZ1, ARR21_SZ2, sstart)) == true);	// AnyLessOrEqual method
    CHECK(v3.AnyLessOrEqual(UnsignedM2D(ARR22_SZ1, ARR21_SZ1, 19)) == false);	// AnyLessOrEqual method
    CHECK(v2.AnyGreater(sstop - 1) == true);		// AnyGreater method
    CHECK(v2.AnyGreater(sstop) == false);		// AnyGreater method
    CHECK(v2.AnyGreater(UnsignedS2D(ARR22_SZ1, ARR21_SZ2, sstop - 1)) == true);	// AnyGreater method
    CHECK(v2.AnyGreater(UnsignedS2D(ARR22_SZ1, ARR21_SZ2, sstop)) == false);	// AnyGreater method
    CHECK(v2.AnyGreater(UnsignedM2D(ARR22_SZ1, ARR21_SZ2, sstop - 1)) == true);	// AnyGreater method
    CHECK(v2.AnyGreater(UnsignedM2D(ARR22_SZ1, ARR21_SZ2, sstop)) == false);	// AnyGreater method
    CHECK(v2.AnyGreaterOrEqual(sstop) == true);		// AnyGreaterOrEqual method
    CHECK(v3.AnyGreaterOrEqual(21) == false);		// AnyGreaterOrEqual method
    CHECK(v2.AnyGreaterOrEqual(UnsignedS2D(ARR22_SZ1, ARR21_SZ2, sstop)) == true);	// AnyGreaterOrEqual method
    CHECK(v3.AnyGreaterOrEqual(UnsignedS2D(ARR22_SZ1, ARR21_SZ1, 21)) == false);	// AnyGreaterOrEqual method
    CHECK(v2.AnyGreaterOrEqual(UnsignedM2D(ARR22_SZ1, ARR21_SZ2, sstop)) == true);	// AnyGreaterOrEqual method
    CHECK(v3.AnyGreaterOrEqual(UnsignedM2D(ARR22_SZ1, ARR21_SZ1, 21)) == false);	// AnyGreaterOrEqual method

    v4.Resize(ARR22_SZ1, ARR21_SZ2);
    v4 = ARR22_SZ1;
    UnsignedS2D sv5(ARR22_SZ1, ARR21_SZ2, ARR22_SZ1);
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

    UnsignedM2D v8 = UnsignedS2D(19,19,42);
    CHECK_EQUAL(42,v8);
    CHECK_EQUAL(19*19,v8.GetSize());
    CHECK_EQUAL(19,v8.GetSize(1));
    CHECK_EQUAL(19,v8.GetSize(2));
    v8[SITE_1][18][18] = 5;
    CHECK_EQUAL(42,v8[SITE_1][0]);
    CHECK_EQUAL(42,v8[SITE_1][0][0]);
    CHECK(!(v8[SITE_1][18] == 42));
    CHECK_EQUAL(42,v8[SITE_1][18][0]);
    CHECK_EQUAL(5,v8[SITE_1][18][18]);
    v8[SITE_1][18] = 5;
    CHECK_EQUAL(5,v8[SITE_1][18][0]);
    CHECK_EQUAL(5,v8[SITE_1][18][18]);
    v8[SITE_1] = 24;
    CHECK_EQUAL(24,v8[SITE_1][0]);
    CHECK_EQUAL(24,v8[SITE_1][0][0]);
    CHECK_EQUAL(24,v8[SITE_1][9][0]);
    CHECK_EQUAL(24,v8[SITE_1][9][18]);
    
    v1 = UnsignedS2D(10,19,5);
    CHECK_EQUAL(5,v1);
    CHECK_EQUAL(10*19,v1.GetSize());
    CHECK_EQUAL(19,v1.GetSize(1));
    CHECK_EQUAL(10,v1.GetSize(2));
    v1[SITE_1][9][18] = 42;
    CHECK_EQUAL(5,v1[SITE_1][0]);
    CHECK_EQUAL(5,v1[SITE_1][0][0]);
    CHECK(!(v1[SITE_1][9] == 42));
    CHECK_EQUAL(5,v1[SITE_1][9][0]);
    CHECK_EQUAL(42,v1[SITE_1][9][18]);
    v1[SITE_1][9] = 42;
    CHECK_EQUAL(42,v1[SITE_1][9][0]);
    CHECK_EQUAL(42,v1[SITE_1][9][18]);
    v1[SITE_1] = 24;
    CHECK_EQUAL(24,v1[SITE_1][0]);
    CHECK_EQUAL(24,v1[SITE_1][0][0]);
    CHECK_EQUAL(24,v1[SITE_1][9][0]);
    CHECK_EQUAL(24,v1[SITE_1][9][18]);


    const UnsignedM1D m1d1( 15, 42 );
    UnsignedM1D m1d2( 15, 1 );
    m1d2[SITE_1][0] = 2;
    m1d2[SITE_2][1] = 3;
    m1d2[SITE_3][2] = 4;
    UnsignedM2D v11( m1d1 ),v12(m1d2);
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
    CHECK((v1 != v2) != (v1 == v2));
    CHECK((v1 < v2) == false);
    CHECK((v1 <= v2) == false);
    CHECK((v1 > v2) == false);
    CHECK((v1 >= v2) == false);
    UnsignedM2D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);
}

TEST(UnsignedS2DTests)
{
    UnsignedS2D v1;						// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    CHECK(v1.GetSize(1) == 0);				// GetSize(dim) method
    CHECK(v1.GetSize(2) == 0);				// GetSize(dim) method
    UnsignedS2D v2(ARR22_SZ1, ARR21_SZ1);			// initialization constructor, size only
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
    UnsignedS2D v3(ARR22_SZ1, ARR21_SZ1, 34);		// initialization constructor, size and value
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v3[ii] == 34);				// operator index read

    ++v2;						// operator ++ post
    ++v2;						// operator ++ pre
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v2[ii] == 34);
    CHECK(v2 == v3);					// operator == UnsignedS2D
    CHECK(v2 == 34);					// operator == int
    --v3;						// operator -- post
    --v3;						// operator -- pre
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v3[ii] == 32);
    CHECK((v2 == v3) == false);				// operator == UnsignedS2D
    CHECK((v3 == 34) == false);				// operator == int
    CHECK(v2 != v3);					// operator != UnsignedS2D
    CHECK(v3 != 34);					// operator != int

    v1.Resize(ARR22_SZ2, ARR21_SZ2);			// Resize method, no initialization
    CHECK(v1.GetSize() == (ARR22_SZ2 * ARR21_SZ2));
    CHECK(v1.GetSize(1) == ARR21_SZ2);			// GetSize(dim) method
    CHECK(v1.GetSize(2) == ARR22_SZ2);			// GetSize(dim) method
    v1 = 0x55555555;
    UnsignedS2D v4 = ~v1;					// operator ~
    CHECK(v4 == 0xAAAAAAAA);

    v2 = v3 + 4;					// operator + int
    CHECK(v2 == 36);
    UnsignedS2D v5 = v2 + v3;				// operator + UnsignedS2D
    CHECK(v5 == 68);
    v2 = v5 - 33;					// operator - int
    CHECK(v2 == 35);
    v3 = v5 - v2;					// operator - UnsignedS2D
    CHECK(v3 == 33);

    v2 = 10;
    v3 = 5;
    v5 = v2 * 8;					// operator * int
    CHECK(v5 == 80);
    v5 = v2 * v3;					// operator * UnsignedS2D
    CHECK(v5 == 50);
    v3 = v5 / 25;					// operator / int
    CHECK(v3 == 2);
    v5 = v2 / v3;					// operator / UnsignedS2D
    CHECK(v5 == 5);
    v3 = v2 % 7;					// operator % int
    CHECK(v3 == 3);
    v5 = v2 % v3;					// operator % UnsignedS2D
    CHECK(v5 == 1);

    v2 = 0x80;
    v5 = v2 << 4;					// operator << int
    CHECK(v5 == 0x800);
    v3 = v5 >> 3;					// operator >> int
    CHECK(v3 == 0x100);
    v3 = 3;
    v5 = v2 << v3;					// operator << UnsignedS2D
    CHECK(v5 == 0x400);
    v5 = v2 >> v3;					// operator >> UnsignedS2D
    CHECK(v5 == 0x10);

    v2 = 0x777;
    v5 = v2 & 0x70;					// operator & int
    CHECK(v5 == 0x70);
    v3 = v2 & v5;					// operator & UnsignedS2D
    CHECK(v3 == 0x70);
    v2 = v3 ^ 0x31;					// operator ^ int
    CHECK(v2 == 0x41);
    v3 = v2 ^ v5;					// operator ^ UnsignedS2D
    CHECK(v3 == 0x31);
    v2 = v5 | 0x7;					// operator | int
    CHECK(v2 == 0x77);
    v5 = 0x7000;
    v3 = v2 | v5;					// operator | UnsignedS2D
    CHECK(v3 == 0x7077);
    
    v2 = 10;
    v3 = 11;
    v5 = 12;
    UnsignedS2D v6(ARR22_SZ1, ARR21_SZ1, 11);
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
    CHECK((v6 == v2) == false);				// operator == UnsignedS2D
    CHECK((v6 == v3) == true);				// operator == UnsignedS2D
    CHECK((v6 == v5) == false);				// operator == UnsignedS2D
    CHECK((v6 != v2) == true);				// operator != UnsignedS2D
    CHECK((v6 != v3) == false);				// operator != UnsignedS2D
    CHECK((v6 != v5) == true);				// operator != UnsignedS2D
    CHECK((v6 < v2) == false);				// operator < UnsignedS2D
    CHECK((v6 < v3) == false);				// operator < UnsignedS2D
    CHECK((v6 < v5) == true);				// operator < UnsignedS2D
    CHECK((v6 <= v2) == false);				// operator <= UnsignedS2D
    CHECK((v6 <= v3) == true);				// operator <= UnsignedS2D
    CHECK((v6 <= v5) == true);				// operator <= UnsignedS2D
    CHECK((v6 > v2) == true);				// operator > UnsignedS2D
    CHECK((v6 > v3) == false);				// operator > UnsignedS2D
    CHECK((v6 > v5) == false);				// operator > UnsignedS2D
    CHECK((v6 >= v2) == true);				// operator >= UnsignedS2D
    CHECK((v6 >= v3) == true);				// operator >= UnsignedS2D
    CHECK((v6 >= v5) == false);				// operator >= UnsignedS2D
    v1 = 11;
    CHECK((v6 == v1) == false);				// different sizes

    v1.Resize(ARR22_SZ1, ARR21_SZ1);
    v4.Resize(ARR22_SZ1, ARR21_SZ1);

    UnsignedS2D v7 = v3;					// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == 11);
    v3 = 9;
    CHECK(v7 == 11);					// check smart copy
    CHECK(v3 == 9);
    v1 = v6;						// operator = UnsignedS2D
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
    v1 += v6;						// operator += UnsignedS2D
    CHECK(v1 == 31);
    v4 += v3;						// operator += UnsignedS2D
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v4[ii] == (ii + 6));

    v1 -= 6;						// operator -= int
    CHECK(v1 == 25);
    v1 -= v6;						// operator -= UnsignedS2D
    CHECK(v1 == 14);
    v4 -= 1;						// operator -= int
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v4[ii] == (ii + 5));
    v4 -= v5;						// operator -= UnsignedS2D
    CHECK(v4 == 4);

    v6 *= 4;						// operator *= int
    CHECK(v6 == 44);
    v6 *= v1;						// operator *= UnsignedS2D
    CHECK(v6 == 616);
    
    v6 /= 4;						// operator /= int
    CHECK(v6 == 154);
    v6 /= v1;						// operator /= UnsignedS2D
    CHECK(v6 == 11);

    v6 %= 6;						// operator %= int
    CHECK(v6 == 5);
    v6 %= v4;						// operator %= UnsignedS2D
    CHECK(v6 == 1);

    v2 = 0x80;
    v2 <<= 4;						// operator <<= int
    CHECK(v2 == 0x800);
    v2 >>= 3;						// operator >>= int
    CHECK(v2 == 0x100);
    v3 = 2;
    v4 = 6;
    v2 <<= v3;						// operator <<= UnsignedS2D
    CHECK(v2 == 0x400);
    v2 >>= v4;						// operator >>= UnsignedS2D
    CHECK(v2 == 0x10);
    
    v2 = 0x777;
    v3 = 0x777;
    v2 &= 0x70;						// operator &= int
    CHECK(v2 == 0x70);
    v3 &= v2;						// operator &= UnsignedS2D
    CHECK(v3 == 0x70);
    v2 ^= 0x31;						// operator ^= int
    CHECK(v2 == 0x41);
    v2 ^= v3;						// operator ^= UnsignedS2D
    CHECK(v2 == 0x31);
    v3 |= 0x7;						// operator |= int
    CHECK(v3 == 0x77);
    v5 = 0x7000;
    v3 |= v5;						// operator |= UnsignedS2D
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

    const UnsignedS2D v8 = v1;
    RUnsignedS2DIter ri1;					// read iterator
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
    RWUnsignedS2DIter wi1;
    for (wi1 = v4.Begin(); !wi1.End(); ++wi1)		// Begin, End, operator ++
	*wi1 = cnt++; 
    for (ii = 0; ii < ARR22_SZ2; ii++)
	CHECK(v4[ii] == (234 + ii));

    UnsignedS2D v9(16, 1);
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
	for (RWUnsignedS2DIter wi2 = wi1; !wi2.End(); ++wi2)
	   cnt += (*wi2)[0];
    }
    CHECK(cnt == 1048576);
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1)[0];
	for (RWUnsignedS2DIter wi2 = wi1; !wi2.End(); --wi2)
	   cnt += (*wi2)[0];
    }
    CHECK(cnt == 196589);
							// test cascading iterators
    cnt = 1;
    for (wi1 = v7.Begin(); !wi1.End(); ++wi1)
	for (RWUnsignedS1DIter wi3 = (*wi1).Begin(); !wi3.End(); ++wi3)
	    (*wi3) = cnt++;
    cnt--;
							// and conversion of RW to R iterator
    for (ri1 = v7.RBegin(); !ri1.REnd(); --ri1)
	for (RUnsignedS1DIter ri3 = (*ri1).RBegin(); !ri3.REnd(); --ri3)
	   CHECK((*ri3) == cnt--);

    v3 = 20;
    CHECK(v2.AnyEqual(sstart + 2) == true);		// AnyEqual method
    CHECK(v3.AnyEqual(6) == false);			// AnyEqual method
    CHECK(v2.AnyEqual(UnsignedS2D(ARR22_SZ1, ARR21_SZ2, sstart + 2)) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(UnsignedS2D(ARR22_SZ1, ARR21_SZ1, 6)) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual(142) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual(20) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(UnsignedS2D(ARR22_SZ1, ARR21_SZ2, 142)) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(UnsignedS2D(ARR22_SZ1, ARR21_SZ1, 20)) == false);	// AllNotEqual method
    CHECK(v2.AnyLess(sstart + 1) == true);		// AnyLess method
    CHECK(v3.AnyLess(5) == false);			// AnyLess method
    CHECK(v2.AnyLess(UnsignedS2D(ARR22_SZ1, ARR21_SZ2, sstart + 1)) == true);	// AnyLess method
    CHECK(v3.AnyLess(UnsignedS2D(ARR22_SZ1, ARR21_SZ1, 5)) == false);		// AnyLess method
    CHECK(v2.AnyLessOrEqual(sstart) == true);		// AnyLessOrEqual method
    CHECK(v3.AnyLessOrEqual(19) == false);		// AnyLessOrEqual method
    CHECK(v2.AnyLessOrEqual(UnsignedS2D(ARR22_SZ1, ARR21_SZ2, sstart)) == true);	// AnyLessOrEqual method
    CHECK(v3.AnyLessOrEqual(UnsignedS2D(ARR22_SZ1, ARR21_SZ1, 19)) == false);	// AnyLessOrEqual method
    CHECK(v2.AnyGreater(sstop - 1) == true);		// AnyGreater method
    CHECK(v2.AnyGreater(sstop) == false);		// AnyGreater method
    CHECK(v2.AnyGreater(UnsignedS2D(ARR22_SZ1, ARR21_SZ2, sstop - 1)) == true);	// AnyGreater method
    CHECK(v2.AnyGreater(UnsignedS2D(ARR22_SZ1, ARR21_SZ2, sstop)) == false);	// AnyGreater method
    CHECK(v2.AnyGreaterOrEqual(sstop) == true);		// AnyGreaterOrEqual method
    CHECK(v3.AnyGreaterOrEqual(21) == false);		// AnyGreaterOrEqual method
    CHECK(v2.AnyGreaterOrEqual(UnsignedS2D(ARR22_SZ1, ARR21_SZ2, sstop)) == true);	// AnyGreaterOrEqual method
    CHECK(v3.AnyGreaterOrEqual(UnsignedS2D(ARR22_SZ1, ARR21_SZ1, 21)) == false);	// AnyGreaterOrEqual method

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
    UnsignedS2D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v2 = UTL_VOID;
    v1.Resize(2, 4, 20);
    CHECK(v1 == 20);
    v2.Resize(2, 4, 30);
    CHECK(v2 == 30);

    unsigned int *ncstart, *ncend;
    unsigned const int *cstart, *cend;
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
    const UnsignedS2D cv1 = v1;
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

TEST(UnsignedM1DTests)
{
    UnsignedM1D v1;						// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    SiteIter si1;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v1[*si1].GetSize() == 0);			// operator index SITE
    UnsignedM1D v2(ARR_SZ1);					// initialization constructor, size only
    CHECK(v2.GetSize() == ARR_SZ1);			// GetSize method
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v2[*si1].GetSize() == ARR_SZ1);		// operator index SITE
    unsigned ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
        v2.SetValue(ii, ii);                            // SetValue method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == ii);				// operator index
    v2 = 32;						// operator = unsigned
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == 32);				// operator index read
    UnsignedM1D v3(ARR_SZ1, 34);				// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == 34);				// operator index read

    ++v2;						// operator ++ post
    ++v2;						// operator ++ pre
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == 34);
    CHECK(v2 == v3);					// operator == UnsignedM1D
    CHECK(v2 == 34);					// operator == unsigned
    --v3;						// operator -- post
    --v3;						// operator -- pre
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == 32);
    CHECK((v2 == v3) == false);				// operator == UnsignedM1D
    CHECK((v3 == 34) == false);				// operator == unsigned
    CHECK(v2 != v3);					// operator != UnsignedM1D
    CHECK(v3 != 34);					// operator != unsigned

    v1.Resize(ARR_SZ2);					// Resize method, no initialization
    CHECK(v1.GetSize() == ARR_SZ2);
    v1 = 0xFFFF0000;;
    UnsignedM1D v4 = ~v1;				// operator ~
    CHECK(v4 == 0xFFFF);

    UnsignedS1D sv1(ARR_SZ1), sv2(ARR_SZ1), sv3(ARR_SZ1), sv4(ARR_SZ1);
    v2 = v3 + 4;					// operator + unsigned
    CHECK(v2 == 36);
    UnsignedM1D v5 = v2 + v3;				// operator + UnsignedM1D
    CHECK(v5 == 68);
    v2 = v5 - 33;					// operator - unsigned
    CHECK(v2 == 35);
    v3 = v5 - v2;					// operator - UnsignedM1D
    CHECK(v3 == 33);

    v2 = sv2 = 10;
    v3 = sv3 = 5;
    v5 = v2 * 8;					// operator * unsigned
    CHECK(v5 == 80);
    v5 = v2 * v3;					// operator * UnsignedM1D
    CHECK(v5 == 50);
    v3 = v5 / 25;					// operator / unsigned
    CHECK(v3 == 2);
    v5 = v2 / v3;					// operator / UnsignedM1D
    CHECK(v5 == 5);
    v3 = v2 % 7;					// operator % unsigned
    CHECK(v3 == 3);
    sv1 = 7;
    v3 = v2 % sv1;					// operator % UnsignedS1D
    CHECK(v3 == 3);
    v5 = v2 % v3;					// operator % UnsignedM1D
    CHECK(v5 == 1);

    v2 = 0x80;
    v5 = v2 << 4;					// operator << unsigned
    CHECK(v5 == 0x800);
    v3 = v5 >> 3;					// operator >> unsigned
    CHECK(v3 == 0x100);
    sv3 = 3;
    v5 = v2 << sv3;					// operator << UnsignedS1D
    CHECK(v5 == 0x400);
    v5 = v2 >> sv3;					// operator >> UnsignedS1D
    CHECK(v5 == 0x10);
    v3 = 3;
    v5 = v2 << v3;					// operator << UnsignedM1D
    CHECK(v5 == 0x400);
    v5 = v2 >> v3;					// operator >> UnsignedM1D
    CHECK(v5 == 0x10);

    v2 = 0x777;
    v5 = v2 & 0x70;					// operator & unsigned
    CHECK(v5 == 0x70);
    sv1 = 0x70;
    v3 = v2 & sv1;					// operator & UnsignedS1D
    CHECK(v3 == 0x70);
    v3 = v2 & v5;					// operator & UnsignedM1D
    CHECK(v3 == 0x70);
    v2 = v3 ^ 0x31;					// operator ^ unsigned
    CHECK(v2 == 0x41);
    sv1 = 0x70;
    v3 = v2 ^ sv1;					// operator ^ UnsignedS1D
    CHECK(v3 == 0x31);
    v3 = v2 ^ v5;					// operator ^ UnsignedM1D
    CHECK(v3 == 0x31);
    v2 = v5 | 0x7;					// operator | unsigned
    CHECK(v2 == 0x77);
    sv1 = 0x7000;
    v3 = v2 | sv1;					// operator | UnsignedS1D
    CHECK(v3 == 0x7077);
    v5 = 0x7000;
    v3 = v2 | v5;					// operator | UnsignedM1D
    CHECK(v3 == 0x7077);

    for (ii = 0; ii < ARR_SZ1; ii++) {
	sv1[ii] = ii + 1;
	sv2[ii] = ii + 2;
	sv3[ii] = ii + 3;
	sv4[ii] = ii + 4;
    }
    v2 = sv1;						// operator = UnsignedS1D
    CHECK(v2 == sv1);
    v2 += sv4;						// operator += UnsignedS1D
    v2 -= sv2;						// operator -= UnsignedS1D
    CHECK(v2 == sv3);
    v3 = v2 + sv3;					// operator + UnsignedS1D
    v2 = v3 - sv4;					// operator - UnsignedS1D
    CHECK(v2 == sv2);
    v3 = 10;
    v3 *= sv1;						// operator *= UnsignedS1D
    v3 += 10;
    v3 /= sv2;						// operator /= UnsignedS1D
    CHECK(v3 == 10);
    v5 = 11;
    v2 = v5 * sv2;					// operator * UnsignedS1D
    v3 = v2 + 11;
    v2 = v3 / sv3;					// operator / UnsignedS1D
    CHECK(v2 == 11);
    
    v2 = 10;
    v3 = 11;
    v5 = 12;
    UnsignedM1D v6(ARR_SZ1, 11);
    CHECK((v6 == 10) == false);				// operator == unsigned
    CHECK((v6 == 11) == true);				// operator == unsigned
    CHECK((v6 == 12) == false);				// operator == unsigned
    CHECK((v6 != 10) == true);				// operator != unsigned
    CHECK((v6 != 11) == false);				// operator != unsigned
    CHECK((v6 != 12) == true);				// operator != unsigned
    CHECK((v6 < 10) == false);				// operator < unsigned
    CHECK((v6 < 11) == false);				// operator < unsigned
    CHECK((v6 < 12) == true);				// operator < unsigned
    CHECK((v6 <= 10) == false);				// operator <= unsigned
    CHECK((v6 <= 11) == true);				// operator <= unsigned
    CHECK((v6 <= 12) == true);				// operator <= unsigned
    CHECK((v6 > 10) == true);				// operator > unsigned
    CHECK((v6 > 11) == false);				// operator > unsigned
    CHECK((v6 > 12) == false);				// operator > unsigned
    CHECK((v6 >= 10) == true);				// operator >= unsigned
    CHECK((v6 >= 11) == true);				// operator >= unsigned
    CHECK((v6 >= 12) == false);				// operator >= unsigned
    CHECK((v6 == v2) == false);				// operator == UnsignedM1D
    CHECK((v6 == v3) == true);				// operator == UnsignedM1D
    CHECK((v6 == v5) == false);				// operator == UnsignedM1D
    CHECK((v6 != v2) == true);				// operator != UnsignedM1D
    CHECK((v6 != v3) == false);				// operator != UnsignedM1D
    CHECK((v6 != v5) == true);				// operator != UnsignedM1D
    CHECK((v6 < v2) == false);				// operator < UnsignedM1D
    CHECK((v6 < v3) == false);				// operator < UnsignedM1D
    CHECK((v6 < v5) == true);				// operator < UnsignedM1D
    CHECK((v6 <= v2) == false);				// operator <= UnsignedM1D
    CHECK((v6 <= v3) == true);				// operator <= UnsignedM1D
    CHECK((v6 <= v5) == true);				// operator <= UnsignedM1D
    CHECK((v6 > v2) == true);				// operator > UnsignedM1D
    CHECK((v6 > v3) == false);				// operator > UnsignedM1D
    CHECK((v6 > v5) == false);				// operator > UnsignedM1D
    CHECK((v6 >= v2) == true);				// operator >= UnsignedM1D
    CHECK((v6 >= v3) == true);				// operator >= UnsignedM1D
    CHECK((v6 >= v5) == false);				// operator >= UnsignedM1D
    v1 = 11;
    CHECK((v6 == v1) == false);				// different sizes

    sv1 = 10;
    sv2 = 11;
    sv3 = 12;
    CHECK((v6 == sv1) == false);			// operator == UnsignedS1D
    CHECK((v6 == sv2) == true);				// operator == UnsignedS1D
    CHECK((v6 == sv3) == false);			// operator == UnsignedS1D
    CHECK((v6 != sv1) == true);				// operator != UnsignedS1D
    CHECK((v6 != sv2) == false);			// operator != UnsignedS1D
    CHECK((v6 != sv3) == true);				// operator != UnsignedS1D
    CHECK((v6 < sv1) == false);				// operator < UnsignedS1D
    CHECK((v6 < sv2) == false);				// operator < UnsignedS1D
    CHECK((v6 < sv3) == true);				// operator < UnsignedS1D
    CHECK((v6 <= sv1) == false);			// operator <= UnsignedS1D
    CHECK((v6 <= sv2) == true);				// operator <= UnsignedS1D
    CHECK((v6 <= sv3) == true);				// operator <= UnsignedS1D
    CHECK((v6 > sv1) == true);				// operator > UnsignedS1D
    CHECK((v6 > sv2) == false);				// operator > UnsignedS1D
    CHECK((v6 > sv3) == false);				// operator > UnsignedS1D
    CHECK((v6 >= sv1) == true);				// operator >= UnsignedS1D
    CHECK((v6 >= sv2) == true);				// operator >= UnsignedS1D
    CHECK((v6 >= sv3) == false);			// operator >= UnsignedS1D

    v1.Resize(ARR_SZ1);
    v4.Resize(ARR_SZ1);

    UnsignedM1D v7 = v3;					// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == 11);
    v3 = 9;
    CHECK(v7 == 11);					// check smart copy
    CHECK(v3 == 9);
    v1 = v6;						// operator = UnsignedM1D
    CHECK(v1 == v6);
    CHECK(v1 == 11);

    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (ii = 0; ii < ARR_SZ1; ii++)
	    v4[*si1][ii] = 1 + ii;
    v5 = v4;
    v3 = 3;

    v1 += 9;						// operator += unsigned
    CHECK(v6 == 11);					// check smart copy
    CHECK(v1 == 20);
    v4 += 2;						// operator += unsigned
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v4[ii] == (ii + 3));
    v1 += v6;						// operator += UnsignedM1D
    CHECK(v1 == 31);
    v4 += v3;						// operator += UnsignedM1D
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v4[ii] == (ii + 6));

    v1 -= 6;						// operator -= unsigned
    CHECK(v1 == 25);
    v1 -= v6;						// operator -= UnsignedM1D
    CHECK(v1 == 14);
    v4 -= 1;						// operator -= unsigned
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v4[ii] == (ii + 5));
    v4 -= v5;						// operator -= UnsignedM1D
    CHECK(v4 == 4);

    v6 *= 4;						// operator *= unsigned
    CHECK(v6 == 44);
    v6 *= v1;						// operator *= UnsignedM1D
    CHECK(v6 == 616);
    
    v6 /= 4;						// operator /= unsigned
    CHECK(v6 == 154);
    v6 /= v1;						// operator /= UnsignedM1D
    CHECK(v6 == 11);

    v6 %= 6;						// operator %= unsigned
    CHECK(v6 == 5);
    v6 %= v4;						// operator %= UnsignedM1D
    CHECK(v6 == 1);
    v6 = 5;
    sv1 = 3;
    v6 %= sv1;						// operator %= UnsignedS1D
    CHECK(v6 == 2);

    v2 = 0x80;
    v2 <<= 4;						// operator <<= unsigned
    CHECK(v2 == 0x800);
    v2 >>= 3;						// operator >>= unsigned
    CHECK(v2 == 0x100);
    v3 = 2;
    v4 = 6;
    v2 <<= v3;						// operator <<= UnsignedM1D
    CHECK(v2 == 0x400);
    v2 >>= v4;						// operator >>= UnsignedM1D
    CHECK(v2 == 0x10);
    sv1 = 5;
    sv2 = 4;
    v2 <<= sv1;						// operator <<= UnsignedS1D
    CHECK(v2 == 0x200);
    v2 >>= sv2;						// operator >>= UnsignedS1D
    CHECK(v2 == 0x20);
    
    v2 = 0x777;
    v3 = 0x777;
    v2 &= 0x70;						// operator &= unsigned
    CHECK(v2 == 0x70);
    v3 &= v2;						// operator &= UnsignedM1D
    CHECK(v3 == 0x70);
    v2 ^= 0x31;						// operator ^= unsigned
    CHECK(v2 == 0x41);
    v2 ^= v3;						// operator ^= UnsignedM1D
    CHECK(v2 == 0x31);
    v3 |= 0x7;						// operator |= unsigned
    CHECK(v3 == 0x77);
    v5 = 0x7000;
    v3 |= v5;						// operator |= UnsignedM1D
    CHECK(v3 == 0x7077);
    v2 = 0x777;
    sv1 = 0x70;
    v2 &= sv1;						// operator &= UnsignedS1D
    CHECK(v2 == 0x70);
    sv2 = 0x31;
    v2 ^= sv2;						// operator ^= UnsignedS1D
    CHECK(v2 == 0x41);
    v2 |= sv2;						// operator |= UnsignedS1D
    CHECK(v2 == 0x71);

    v1.Resize(ARR_SZ2, 0);
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (ii = 0; ii < ARR_SZ2; ii++)
	     v1[*si1][ii] = ii;
    unsigned sstart = ARR_SZ2 / 4;
    unsigned sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;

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
    v2 = v1.Slice(startM, stopM);
    cout << "-- 2 expected errors --" << endl;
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
    
    UnsignedM1D v9(16);
    v3 = 20;
    CHECK(v2.AnyEqual(sstart + 2) == true);		// AnyEqual method
    CHECK(v3.AnyEqual(6) == false);			// AnyEqual method
    CHECK(v2.AnyEqual(UnsignedS1D(ARR_SZ1, sstart + 2)) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(UnsignedS1D(ARR_SZ1, 6)) == false);		// AnyEqual method
    CHECK(v2.AnyEqual(UnsignedM1D(ARR_SZ1, sstart + 2)) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(UnsignedM1D(ARR_SZ1, 6)) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual(142) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual(20) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(UnsignedS1D(ARR_SZ1, 142)) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(UnsignedS1D(ARR_SZ1, 20)) == false);	// AllNotEqual method
    CHECK(v2.AllNotEqual(UnsignedM1D(ARR_SZ1, 142)) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(UnsignedM1D(ARR_SZ1, 20)) == false);	// AllNotEqual method
    CHECK(v2.AnyLess(sstart + 1) == true);		// AnyLess method
    CHECK(v3.AnyLess(5) == false);			// AnyLess method
    CHECK(v2.AnyLess(UnsignedS1D(ARR_SZ1, sstart + 1)) == true);	// AnyLess method
    CHECK(v3.AnyLess(UnsignedS1D(ARR_SZ1, 5)) == false);		// AnyLess method
    CHECK(v2.AnyLess(UnsignedM1D(ARR_SZ1, sstart + 1)) == true);	// AnyLess method
    CHECK(v3.AnyLess(UnsignedM1D(ARR_SZ1, 5)) == false);		// AnyLess method
    CHECK(v2.AnyLessOrEqual(sstart) == true);		// AnyLessOrEqual method
    CHECK(v3.AnyLessOrEqual(19) == false);		// AnyLessOrEqual method
    CHECK(v2.AnyLessOrEqual(UnsignedS1D(ARR_SZ1, sstart)) == true);	// AnyLessOrEqual method
    CHECK(v3.AnyLessOrEqual(UnsignedS1D(ARR_SZ1, 19)) == false);	// AnyLessOrEqual method
    CHECK(v2.AnyLessOrEqual(UnsignedM1D(ARR_SZ1, sstart)) == true);	// AnyLessOrEqual method
    CHECK(v3.AnyLessOrEqual(UnsignedM1D(ARR_SZ1, 19)) == false);	// AnyLessOrEqual method
    CHECK(v2.AnyGreater(sstop - 1) == true);		// AnyGreater method
    CHECK(v2.AnyGreater(sstop) == false);		// AnyGreater method
    CHECK(v2.AnyGreater(UnsignedS1D(ARR_SZ1, sstop - 1)) == true);	// AnyGreater method
    CHECK(v2.AnyGreater(UnsignedS1D(ARR_SZ1, sstop)) == false);	// AnyGreater method
    CHECK(v2.AnyGreater(UnsignedM1D(ARR_SZ1, sstop - 1)) == true);	// AnyGreater method
    CHECK(v2.AnyGreater(UnsignedM1D(ARR_SZ1, sstop)) == false);	// AnyGreater method
    CHECK(v2.AnyGreaterOrEqual(sstop) == true);		// AnyGreaterOrEqual method
    CHECK(v3.AnyGreaterOrEqual(21) == false);		// AnyGreaterOrEqual method
    CHECK(v2.AnyGreaterOrEqual(UnsignedS1D(ARR_SZ1, sstop)) == true);	// AnyGreaterOrEqual method
    CHECK(v3.AnyGreaterOrEqual(UnsignedS1D(ARR_SZ1, 21)) == false);	// AnyGreaterOrEqual method
    CHECK(v2.AnyGreaterOrEqual(UnsignedM1D(ARR_SZ1, sstop)) == true);	// AnyGreaterOrEqual method
    CHECK(v3.AnyGreaterOrEqual(UnsignedM1D(ARR_SZ1, 21)) == false);	// AnyGreaterOrEqual method

    v4.Resize(ARR_SZ1);
    v4 = ARR_SZ1;
    UnsignedS1D sv5(ARR_SZ1, ARR_SZ1);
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


    UnsignedM1D v8 = UnsignedS1D(19,42);
    CHECK_EQUAL(42,v8);
    CHECK_EQUAL(19,v8.GetSize());
    v8[SITE_1][18] = 5;
    CHECK_EQUAL(42,v8[SITE_1][0]);
    CHECK(!(v8[SITE_1][18] == 42));
    CHECK_EQUAL(5,v8[SITE_1][18]);
    v8[SITE_1] = 24;
    CHECK_EQUAL(24,v8[SITE_1][0]);
    CHECK_EQUAL(24,v8[SITE_1][18]);
    
    v1 = UnsignedS1D(10,5);
    CHECK_EQUAL(5,v1);
    CHECK_EQUAL(10,v1.GetSize());
    v1[SITE_1][9] = 42;
    CHECK_EQUAL(5,v1[SITE_1][0]);
    CHECK(!(v1[SITE_1][9] == 5));
    CHECK_EQUAL(42,v1[SITE_1][9]);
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
    CHECK((v1 != v2) != (v1 == v2));
    CHECK((v1 < v2) == false);
    CHECK((v1 <= v2) == false);
    CHECK((v1 > v2) == false);
    CHECK((v1 >= v2) == false);
    UnsignedM1D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);
}

TEST(UnsignedS1DTests)
{
    UnsignedS1D v1;						// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    UnsignedS1D v2(ARR_SZ1);					// initialization constructor, size only
    CHECK(v2.GetSize() == ARR_SZ1);			// GetSize method
    int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
	v2[ii] = ii;					// operator index assignment
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == ii);
    v2 = 32;						// operator = unsigned
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == 32);				// operator index read
    UnsignedS1D v3(ARR_SZ1, 34);				// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == 34);				// operator index read

    ++v2;						// operator ++ post
    ++v2;						// operator ++ pre
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == 34);
    CHECK(v2 == v3);					// operator == UnsignedS1D
    CHECK(v2 == 34);					// operator == unsigned
    --v3;						// operator -- post
    --v3;						// operator -- pre
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == 32);
    CHECK((v2 == v3) == false);				// operator == UnsignedS1D
    CHECK((v3 == 34) == false);				// operator == unsigned
    CHECK(v2 != v3);					// operator != UnsignedS1D
    CHECK(v3 != 34);					// operator != unsigned

    v1.Resize(ARR_SZ2);					// Resize method, no initialization
    CHECK(v1.GetSize() == ARR_SZ2);
    v1 = 1;

    v2 = v3 + 4;					// operator + unsigned
    CHECK(v2 == 36);
    UnsignedS1D v5 = v2 + v3;				// operator + UnsignedS1D
    CHECK(v5 == 68);
    v2 = v5 - 33;					// operator - unsigned
    CHECK(v2 == 35);
    v3 = v5 - v2;					// operator - UnsignedS1D
    CHECK(v3 == 33);

    v2 = 10;
    v3 = 5;
    v5 = v2 * 8;					// operator * unsigned
    CHECK(v5 == 80);
    v5 = v2 * v3;					// operator * UnsignedS1D
    CHECK(v5 == 50);
    v3 = v5 / 25;					// operator / unsigned
    CHECK(v3 == 2);
    v5 = v2 / v3;					// operator / UnsignedS1D
    CHECK(v5 == 5);
    v3 = v2 % 7;					// operator % unsigned
    CHECK(v3 == 3);
    v5 = v2 % v3;					// operator % UnsignedS1D
    CHECK(v5 == 1);

    v2 = 0x80;
    v5 = v2 << 4;					// operator << unsigned
    CHECK(v5 == 0x800);
    v3 = v5 >> 3;					// operator >> unsigned
    CHECK(v3 == 0x100);
    v3 = 3;
    v5 = v2 << v3;					// operator << UnsignedS1D
    CHECK(v5 == 0x400);
    v5 = v2 >> v3;					// operator >> UnsignedS1D
    CHECK(v5 == 0x10);

    v2 = 0x777;
    v5 = v2 & 0x70;					// operator & unsigned
    CHECK(v5 == 0x70);
    v3 = v2 & v5;					// operator & UnsignedS1D
    CHECK(v3 == 0x70);
    v2 = v3 ^ 0x31;					// operator ^ unsigned
    CHECK(v2 == 0x41);
    v3 = v2 ^ v5;					// operator ^ UnsignedS1D
    CHECK(v3 == 0x31);
    v2 = v5 | 0x7;					// operator | unsigned
    CHECK(v2 == 0x77);
    v5 = 0x7000;
    v3 = v2 | v5;					// operator | UnsignedS1D
    CHECK(v3 == 0x7077);
    
    v2 = 10;
    v3 = 11;
    v5 = 12;
    UnsignedS1D v6(ARR_SZ1, 11);
    CHECK((v6 == 10) == false);				// operator == unsigned
    CHECK((v6 == 11) == true);				// operator == unsigned
    CHECK((v6 == 12) == false);				// operator == unsigned
    CHECK((v6 != 10) == true);				// operator != unsigned
    CHECK((v6 != 11) == false);				// operator != unsigned
    CHECK((v6 != 12) == true);				// operator != unsigned
    CHECK((v6 < 10) == false);				// operator < unsigned
    CHECK((v6 < 11) == false);				// operator < unsigned
    CHECK((v6 < 12) == true);				// operator < unsigned
    CHECK((v6 <= 10) == false);				// operator <= unsigned
    CHECK((v6 <= 11) == true);				// operator <= unsigned
    CHECK((v6 <= 12) == true);				// operator <= unsigned
    CHECK((v6 > 10) == true);				// operator > unsigned
    CHECK((v6 > 11) == false);				// operator > unsigned
    CHECK((v6 > 12) == false);				// operator > unsigned
    CHECK((v6 >= 10) == true);				// operator >= unsigned
    CHECK((v6 >= 11) == true);				// operator >= unsigned
    CHECK((v6 >= 12) == false);				// operator >= unsigned
    CHECK((v6 == v2) == false);				// operator == UnsignedS1D
    CHECK((v6 == v3) == true);				// operator == UnsignedS1D
    CHECK((v6 == v5) == false);				// operator == UnsignedS1D
    CHECK((v6 != v2) == true);				// operator != UnsignedS1D
    CHECK((v6 != v3) == false);				// operator != UnsignedS1D
    CHECK((v6 != v5) == true);				// operator != UnsignedS1D
    CHECK((v6 < v2) == false);				// operator < UnsignedS1D
    CHECK((v6 < v3) == false);				// operator < UnsignedS1D
    CHECK((v6 < v5) == true);				// operator < UnsignedS1D
    CHECK((v6 <= v2) == false);				// operator <= UnsignedS1D
    CHECK((v6 <= v3) == true);				// operator <= UnsignedS1D
    CHECK((v6 <= v5) == true);				// operator <= UnsignedS1D
    CHECK((v6 > v2) == true);				// operator > UnsignedS1D
    CHECK((v6 > v3) == false);				// operator > UnsignedS1D
    CHECK((v6 > v5) == false);				// operator > UnsignedS1D
    CHECK((v6 >= v2) == true);				// operator >= UnsignedS1D
    CHECK((v6 >= v3) == true);				// operator >= UnsignedS1D
    CHECK((v6 >= v5) == false);				// operator >= UnsignedS1D
    v1 = 11;
    CHECK((v6 == v1) == false);				// different sizes

    UnsignedS1D v4(ARR_SZ1);

    UnsignedS1D v7 = v3;					// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == 11);
    v3 = 9;
    CHECK(v7 == 11);					// check smart copy
    CHECK(v3 == 9);
    v1 = v6;						// operator = UnsignedS1D
    CHECK(v1 == v6);
    CHECK(v1 == 11);

    for (ii = 0; ii < ARR_SZ1; ii++)
	v4[ii] = 1 + ii;
    v5 = v4;
    v3 = 3;

    v1 += 9;						// operator += unsigned
    CHECK(v6 == 11);					// check smart copy
    CHECK(v1 == 20);
    v4 += 2;						// operator += unsigned
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v4[ii] == (ii + 3));
    v1 += v6;						// operator += UnsignedS1D
    CHECK(v1 == 31);
    v4 += v3;						// operator += UnsignedS1D
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v4[ii] == (ii + 6));

    v1 -= 6;						// operator -= unsigned
    CHECK(v1 == 25);
    v1 -= v6;						// operator -= UnsignedS1D
    CHECK(v1 == 14);
    v4 -= 1;						// operator -= unsigned
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v4[ii] == (ii + 5));
    v4 -= v5;						// operator -= UnsignedS1D
    CHECK(v4 == 4);

    v6 *= 4;						// operator *= unsigned
    CHECK(v6 == 44);
    v6 *= v1;						// operator *= UnsignedS1D
    CHECK(v6 == 616);
    
    v6 /= 4;						// operator /= unsigned
    CHECK(v6 == 154);
    v6 /= v1;						// operator /= UnsignedS1D
    CHECK(v6 == 11);

    v6 %= 6;						// operator %= unsigned
    CHECK(v6 == 5);
    v6 %= v4;						// operator %= UnsignedS1D
    CHECK(v6 == 1);

    v2 = 0x80;
    v2 <<= 4;						// operator <<= unsigned
    CHECK(v2 == 0x800);
    v2 >>= 3;						// operator >>= unsigned
    CHECK(v2 == 0x100);
    v3 = 2;
    v4 = 6;
    v2 <<= v3;						// operator <<= UnsignedS1D
    CHECK(v2 == 0x400);
    v2 >>= v4;						// operator >>= UnsignedS1D
    CHECK(v2 == 0x10);
    
    v2 = 0x777;
    v3 = 0x777;
    v2 &= 0x70;						// operator &= unsigned
    CHECK(v2 == 0x70);
    v3 &= v2;						// operator &= UnsignedS1D
    CHECK(v3 == 0x70);
    v2 ^= 0x31;						// operator ^= unsigned
    CHECK(v2 == 0x41);
    v2 ^= v3;						// operator ^= UnsignedS1D
    CHECK(v2 == 0x31);
    v3 |= 0x7;						// operator |= unsigned
    CHECK(v3 == 0x77);
    v5 = 0x7000;
    v3 |= v5;						// operator |= UnsignedS1D
    CHECK(v3 == 0x7077);

    v1.Resize(ARR_SZ2, 0);
    for (ii = 0; ii < ARR_SZ2; ii++)
	v1[ii] = ii;
    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;
    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize() == ARR_SZ1);			// Slice method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == (ii + sstart));

    const UnsignedS1D v8 = v1;
    RUnsignedS1DIter ri1;					// read iterator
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
    RWUnsignedS1DIter wi1;
    for (wi1 = v4.Begin(); !wi1.End(); ++wi1)		// Begin, End, operator ++
	*wi1 = cnt++; 
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v4[ii] == (234 + ii));
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v8[ii] == ii);				// check smart copy

    UnsignedS1D v9(16);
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
	for (RWUnsignedS1DIter wi2 = wi1; !wi2.End(); ++wi2)
	   cnt += *wi2;
    }
    CHECK(cnt == 1048576);
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += *wi1;
	for (RWUnsignedS1DIter wi2 = wi1; !wi2.End(); --wi2)
	   cnt += *wi2;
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
    UnsignedS1D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v2 = UTL_VOID;
    v1.Resize(10, 20);
    CHECK(v1 == 20);
    v2.Resize(10, 30);
    CHECK(v2 == 30);

    unsigned int *ncstart, *ncend;
    const unsigned int *cstart, *cend;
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
    const UnsignedS1D cv1 = v1;
    cv1.GetPointers(cstart, cend);
    CHECK(ncstart != NULL);
    CHECK(ncend != NULL);
    CHECK((ncend - ncstart) == 10);
}

// ***************************************************************************** 

TEST(UnsignedMTests)
{
    UnsignedM v1;
    SiteIter si1;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	CHECK((unsigned)v1[*si1] == 0);			// default unsigned value
    v1 = 10;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	CHECK((unsigned)v1[*si1] == 10);		// operator []
    CHECK(v1 == 10);					// operator == unsigned (all equal)
    CHECK(v1 == UnsignedS(10));				// operator == UnsignedS (all equal)
    CHECK(v1 != 11);					// operator != unsigned (all equal)
    CHECK(v1 != UnsignedS(11));				// operator != UnsignedS (all equal)
    CHECK(v1.AnyEqual(10));				// AnyEqual method
    CHECK(v1.AnyEqual(9) == false);			// AnyEqual method
    v1[SITE_3] = 11;					// site assignment
    CHECK((v1 == 10) == false);				// operator == unsigned (all equal)
    CHECK((v1 != 10) == true);				// operator != unsigned (any not equal)
    CHECK(v1 != 9);					// operator != unsigned (all equal)
    CHECK(v1.AnyEqual(10));				// AnyEqual method
    CHECK(v1.AnyEqual(11));				// AnyEqual method
    v1[SITE_2] = 9;					// site assignment
    CHECK((v1 != 9) == true);				// operator != unsigned (any not equal)
    CHECK((v1 > 8));					// operator > unsigned (all equal)
    CHECK((v1 > UnsignedS(8)));				// operator > UnsignedS (all equal)
    CHECK((v1 > 9) == false);				// operator > unsigned (all equal)
    CHECK((v1 > UnsignedS(9)) == false);		// operator > UnsignedS (all equal)
    CHECK((v1 >= 9));					// operator >= unsigned (all equal)
    CHECK((v1 >= UnsignedS(9)));			// operator >= UnsignedS (all equal)
    CHECK((v1 >= 10) == false);				// operator >= unsigned (all equal)
    CHECK((v1 >= UnsignedS(10)) == false);		// operator >= UnsignedS (all equal)
    CHECK((v1 < 12));					// operator < unsigned (all equal)
    CHECK((v1 < UnsignedS(12)));			// operator < UnsignedS (all equal)
    CHECK((v1 < 11) == false);				// operator < unsigned (all equal)
    CHECK((v1 < UnsignedS(11)) == false);		// operator < UnsignedS (all equal)
    CHECK((v1 <= 11));					// operator <= unsigned (all equal)
    CHECK((v1 <= UnsignedS(11)));			// operator <= UnsignedS (all equal)
    CHECK((v1 <= 10) == false);				// operator <= unsigned (all equal)
    CHECK((v1 <= UnsignedS(10)) == false);		// operator <= UnsignedS (all equal)

    CHECK(v1[SITE_1] == 10);				// check values
    CHECK(v1[SITE_2] == 9);				// check values
    CHECK(v1[SITE_3] == 11);				// check values
    CHECK(v1[SITE_4] == 10);				// check values
    UnsignedM v2(v1);					// initialization constructor = UnsignedM
    CHECK(v2[SITE_1] == 10);				// check values
    CHECK(v2[SITE_2] == 9);				// check values
    CHECK(v2[SITE_3] == 11);				// check values
    CHECK(v2[SITE_4] == 10);				// check values
    UnsignedM v3(18);					// initialization constructor = unsigned
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	CHECK(v3[*si1] == 18);				// operator []

    CHECK((v1 == v2));					// operator == UnsignedM (all equal)
    CHECK((v1 <= v2));					// operator <= UnsignedM (all equal)
    CHECK((v1 >= v2));					// operator >= UnsignedM (all equal)
    ++v2;						// operator post increment
    CHECK((v1 < v2));					// operator < UnsignedM (all equal)
    CHECK((v1 <= v2));					// operator <= UnsignedM (all equal)
    CHECK((v2 > v1));					// operator > UnsignedM (all equal)
    CHECK((v2 >= v1));					// operator >= UnsignedM (all equal)
    --v2;						// operator post decrement
    CHECK((v1 == v2));					// operator == UnsignedM (all equal)
    CHECK((v1 <= v2));					// operator <= UnsignedM (all equal)
    CHECK((v1 >= v2));					// operator >= UnsignedM (all equal)
    --v2;						// operator post decrement
    CHECK((v2 < v1));					// operator < UnsignedM (all equal)
    CHECK((v2 <= v1));					// operator <= UnsignedM (all equal)
    CHECK((v1 > v2));					// operator > UnsignedM (all equal)
    CHECK((v1 >= v2));					// operator >= UnsignedM (all equal)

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

    UnsignedM v4(20);					// unsigned constructor
    CHECK(v4 == 20);					// operator == unsigned
    CHECK(v4 == UnsignedS(20));				// operator == UnsignedS
    CHECK(v4 != v3);					// operator != UnsignedM
    CHECK(v4 > v3);					// operator > UnsignedM
    CHECK(v4 >= v3);					// operator >= UnsignedM
    CHECK(v3 < v4);					// operator < UnsignedM
    CHECK(v3 <= v4);					// operator <= UnsignedM
    v3 = v4;						// operator = UnsignedM
    CHECK(v4 == v3);					// operator == UnsignedM
    CHECK(v4 <= v3);					// operator <= UnsignedM
    CHECK(v4 >= v3);					// operator >= UnsignedM
    v3 = v4 + 3;					// operator + unsigned
    CHECK(v3 == 23);
    v3 += 7;						// operator += unsigned
    CHECK(v3 == 30);
    v3 = v4 - 3;					// operator - unsigned
    CHECK(v3 == 17);
    v3 -= 7;						// operator -= unsigned
    CHECK(v3 == 10);
    v3 = v4 * 2;					// operator * unsigned
    CHECK(v3 == 40);
    v3 *= 5;						// operator *= unsigned
    CHECK(v3 == 200);
    v3 = v4 / 2;					// operator / unsigned
    CHECK(v3 == 10);
    v3 /= 5;						// operator /= unsigned
    CHECK(v3 == 2);
    v3 = v4 % 8;					// operator % unsigned
    CHECK(v3 == 4);
    v3 %= 3;						// operator %= unsigned
    CHECK(v3 == 1);
    UnsignedM v5(7);
    UnsignedM v6(3);
    UnsignedM v7(2);
    UnsignedM v8(5);
    UnsignedM v9(8);
    v3 = v4 + v6;					// operator + UnsignedM
    CHECK(v3 == 23);
    v3 += v5;						// operator += UnsignedM
    CHECK(v3 == 30);
    v3 = v4 - v6;					// operator - UnsignedM
    CHECK(v3 == 17);
    v3 -= v5;						// operator -= UnsignedM
    CHECK(v3 == 10);
    v3 = v4 * v7;					// operator * UnsignedM
    CHECK(v3 == 40);
    v3 *= v8;						// operator *= UnsignedM
    CHECK(v3 == 200);
    v3 = v4 / v7;					// operator / UnsignedM
    CHECK(v3 == 10);
    v3 /= v8;						// operator /= UnsignedM
    CHECK(v3 == 2);
    v3 = v4 % v9;					// operator % UnsignedM
    CHECK(v3 == 4);
    v3 %= v6;						// operator %= UnsignedM

    v3 = v9 << 8;					// operator << unsigned
    CHECK(v3 == 0x800);
    v3 = v9 >> 2;					// operator >> unsigned
    CHECK(v3 == 2);
    v3 = v5 & 0x55;					// operator & unsigned
    CHECK(v3 == 5);
    v3 = v5 | 0x55;					// operator | unsigned
    CHECK(v3 == 0x57);
    v3 = v5 ^ 0x55;					// operator ^ unsigned
    CHECK(v3 == 0x52);

    UnsignedM v10(0x55);
    v3 = v9 << v9;					// operator << UnsignedM
    CHECK(v3 == 0x800);
    v3 = v9 >> v7;					// operator >> UnsignedM
    CHECK(v3 == 2);
    v3 = v5 & v10;					// operator & UnsignedM
    CHECK(v3 == 5);
    v3 = v5 | v10;					// operator | UnsignedM
    CHECK(v3 == 0x57);
    v3 = v5 ^ v10;					// operator ^ UnsignedM
    CHECK(v3 == 0x52);

    v3 = v9;
    v3 <<= 8;						// operator <<= unsigned
    CHECK(v3 == 0x800);
    v3 >>= 2;						// operator >>= unsigned
    CHECK(v3 == 0x200);
    v3 = v5;
    v3 &= 0x55;						// operator &= unsigned
    CHECK(v3 == 5);
    v3 = v5;
    v3 |= 0x55;						// operator |= unsigned
    CHECK(v3 == 0x57);
    v3 = v5;
    v3 ^= 0x55;						// operator ^= unsigned
    CHECK(v3 == 0x52);

    v3 = v9;
    v3 <<= v9;						// operator <<= UnsignedM
    CHECK(v3 == 0x800);
    v3 >>= v7;						// operator >>= UnsignedM
    CHECK(v3 == 0x200);
    v3 = v5;
    v3 &= v10;						// operator &= UnsignedM
    CHECK(v3 == 5);
    v3 = v5;
    v3 |= v10;						// operator |= UnsignedM
    CHECK(v3 == 0x57);
    v3 = v5;
    v3 ^= v10;						// operator ^= UnsignedM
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
    CHECK((v1 != v2) != (v1 == v2));
    CHECK((v1 < v2) == false);
    CHECK((v1 <= v2) == false);
    CHECK((v1 > v2) == false);
    CHECK((v1 >= v2) == false);
    UnsignedM vv(UTL_VOID);
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);
}


TEST(UnsignedSTests)
{
    UnsignedS v1;
    CHECK(v1 == 0);		// default integer value, operator int
    v1 = 10;
    CHECK(v1 == 10);		// operator =, operator int
    CHECK(v1 == 0xA);		// operator == int
    CHECK(v1 != 9);		// operator != int
    CHECK(v1 < 11);		// operator less than int
    CHECK(v1 > 9);		// operator greater than int
    CHECK(v1 <= 11);		// operator <= int
    CHECK(v1 <= 10);		// operator <= int
    CHECK(v1 >= 9);		// operator <= int
    CHECK(v1 >= 10);		// operator <= int

    UnsignedS v2 = 20;					// int constructor
    CHECK(v2 == 20);
    CHECK(v2 != v1);		// operator != UnsignedS
    CHECK(v2 > v1);		// operator > UnsignedS
    CHECK(v2 >= v1);		// operator >= UnsignedS
    CHECK(v1 < v2);		// operator < UnsignedS
    CHECK(v1 <= v2);		// operator <= UnsignedS
    v1 = v2;						// operator = UnsignedS
    CHECK(v2 == v1);		// operator == UnsignedS
    CHECK(v2 <= v1);		// operator <= UnsignedS
    CHECK(v2 >= v1);		// operator >= UnsignedS
    IntS i1 = v2 + 3;					// operator + int
    CHECK(i1 == 23);
    v1 = (int)i1;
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
    UnsignedS v3 = 7;
    UnsignedS v4 = 3;
    UnsignedS v5 = 2;
    UnsignedS v6 = 5;
    UnsignedS v7 = 8;
    v1 = v2 + v4;					// operator + UnsignedS
    CHECK(v1 == 23);
    v1 += v3;						// operator += UnsignedS
    CHECK(v1 == 30);
    v1 = v2 - v4;					// operator - UnsignedS
    CHECK(v1 == 17);
    v1 -= v3;						// operator -= UnsignedS
    CHECK(v1 == 10);
    v1 = v2 * v5;					// operator * UnsignedS
    CHECK(v1 == 40);
    v1 *= v6;						// operator *= UnsignedS
    CHECK(v1 == 200);
    v1 = v2 / v5;					// operator / UnsignedS
    CHECK(v1 == 10);
    v1 /= v6;						// operator /= UnsignedS
    CHECK(v1 == 2);
    v1 = v2 % v7;					// operator % UnsignedS
    CHECK(v1 == 4);
    v1 %= v4;						// operator %= UnsignedS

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

    UnsignedS v8 = 0x55;
    v1 = v7 << v7;					// operator << UnsignedS
    CHECK(v1 == 0x800);
    v1 = v7 >> v5;					// operator >> UnsignedS
    CHECK(v1 == 2);
    v1 = v3 & v8;					// operator & UnsignedS
    CHECK(v1 == 5);
    v1 = v3 | v8;					// operator | UnsignedS
    CHECK(v1 == 0x57);
    v1 = v3 ^ v8;					// operator ^ UnsignedS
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
    v1 <<= v7;						// operator <<= UnsignedS
    CHECK(v1 == 0x800);
    v1 >>= v5;						// operator >>= UnsignedS
    CHECK(v1 == 0x200);
    v1 = v3;
    v1 &= v8;						// operator &= UnsignedS
    CHECK(v1 == 5);
    v1 = v3;
    v1 |= v8;						// operator |= UnsignedS
    CHECK(v1 == 0x57);
    v1 = v3;
    v1 ^= v8;						// operator ^= UnsignedS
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
    CHECK((v1 != v2) != (v1 == v2));
    CHECK((v1 < v2) == false);
    CHECK((v1 <= v2) == false);
    CHECK((v1 > v2) == false);
    CHECK((v1 >= v2) == false);
    UnsignedS vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);
}

// ***************************************************************************** 

TEST(UnsignedSLTests)
{
    UnsignedSL v1(10);					// initialization constructor
    CHECK(v1.GetSize() == 10);
    UnsignedSL v2(10, 23);					// initialization constructor
    CHECK(v2.GetSize() == 10);
    int ii = 0;
    for (int ii = 0; ii < 10; ii++)
	CHECK(v2[ii] == 23);				// operator index read
    CHECK(v2 == 23);                                    // operator == unsigned
    CHECK((v2 == 22) == false);                         // operator == unsigned
    CHECK(v2 < 24);                                     // operator < unsigned
    CHECK((v2 < 22) == false);                          // operator < unsigned
    CHECK(v2 <= 24);                                    // operator <= unsigned
    CHECK(v2 <= 23);                                    // operator <= unsigned
    CHECK((v2 <= 22) == false);                         // operator <= unsigned
    CHECK(v2 > 22);                                     // operator > unsigned
    CHECK((v2 > 24) == false);                          // operator > unsigned
    CHECK(v2 >= 22);                                    // operator >= unsigned
    CHECK(v2 >= 23);                                    // operator >= unsigned
    CHECK((v2 >= 24) == false);                         // operator >= unsigned
    for (int ii = 0; ii < 10; ii++)
	v1[ii] = ii;					// operator index write
    for (int ii = 0; ii < 10; ii++)
	CHECK(v1[ii] == ii);
    UnsignedSL v3 = v1;					// copy constructor
    CHECK(v1 == v3);					// operator == UnsignedSL
    CHECK(v1 >= v3);					// operator >= UnsignedSL
    CHECK(v3 <= v1);					// operator <= UnsignedSL
    for (int ii = 0; ii < 10; ii++)
	CHECK(v3[ii] == ii);
    v1[2] = 20;
    for (int ii = 0; ii < 10; ii++)
	CHECK(v3[ii] == ii);				// test smart copy
    CHECK((v1 == v3) == false);				// operator == UnsignedSL
    CHECK(v1 != v3);					// operator != UnsignedSL
    CHECK(v3 < v1);					// operator < UnsignedSL
    CHECK(v3 <= v1);					// operator <= UnsignedSL
    CHECK(v1 > v3);					// operator > UnsignedSL
    CHECK(v1 >= v3);					// operator >= UnsignedSL
    v1[2] = 2;
    CHECK(v1 == v3);					// operator == UnsignedSL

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
    v2 += v1;						// operator += UnsignedSL
    CHECK(v1 == v2);
    v2 -= v1;						// operator -= UnsignedSL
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
    UnsignedSLIter it1;
    int cnt = 0;
    for (it1 = v3.Begin(); !it1.End(); ++it1)		// Begin and End methods, iterator operator ++
	CHECK(*it1 == v3[cnt++]);
    CHECK(cnt == v3.GetSize());
    cnt = 0;
    for (UnsignedSLIter it2 = v2.Begin(); !it2.End(); it2 += 2)	// Begin and End methods, iterator operator +=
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
	for (UnsignedSLIter it3 = it1; !it3.End(); ++it3) {	// nested iterators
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
    UnsignedSL v4;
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
    UnsignedSL vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);
}

// ***************************************************************************** 

TEST(UnsignedMLTests)
{
    UnsignedML v1(10);					// initialization constructor
    CHECK(v1.GetSize() == 10);
    UnsignedML v2(10, 23);					// initialization constructor
    CHECK(v2.GetSize() == 10);
    int ii = 0;
    SiteIter si1;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (ii = 0; ii < 10; ii++)
	    CHECK(v2[*si1][ii] == 23);			// operator site index
    for (ii = 0; ii < 10; ii++)
	CHECK(v2[ii] == 23);				// operator index for read
    UnsignedSL comp1(10, 23);
    CHECK(v2 == 23);					// operator == int
    CHECK((v2 == 22) == false);				// operator == int
    CHECK(v2 == comp1);					// operator == UnsignedSL
    CHECK(v2 < 24);					// operator < int
    CHECK((v2 < comp1) == false);			// operator < UnsignedSL
    CHECK((v2 < 22) == false);				// operator < int
    CHECK(v2 <= 24);					// operator <= int
    CHECK(v2 <= 23);					// operator <= int
    CHECK(v2 <= comp1);					// operator <= UnsignedSL
    CHECK((v2 <= 22) == false);				// operator <= int
    CHECK(v2 > 22);					// operator > int
    CHECK((v2 > 24) == false);				// operator > int
    CHECK((v2 > comp1) == false);			// operator > UnsignedSL
    CHECK(v2 >= 22);					// operator >= int
    CHECK(v2 >= 23);					// operator >= int
    CHECK(v2 >= comp1);					// operator >= UnsignedSL
    CHECK((v2 >= 24) == false);				// operator >= int
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (ii = 0; ii < 10; ii++)
	    v1[*si1][ii] = ii;				// operator index write
    CHECK(v1 == v1[SITE_1]);				// operator == UnsignedSL
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (ii = 0; ii < 10; ii++)
	    CHECK(v1[*si1][ii] == ii);
    UnsignedML v3 = v1;					// copy constructor
    CHECK(v1 == v3);					// operator == UnsignedML
    CHECK(v1 >= v3);					// operator >= UnsignedML
    CHECK(v3 <= v1);					// operator <= UnsignedML
    for (ii = 0; ii < 10; ii++)
	CHECK(v3[ii] == ii);
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	v1[*si1][2] = 20;
    for (ii = 0; ii < 10; ii++)
	CHECK(v3[ii] == ii);				// test smart copy
    CHECK((v1 == v3) == false);				// operator == UnsignedML
    CHECK(v1 != v3);					// operator != UnsignedML
    CHECK(v3 < v1);					// operator < UnsignedML
    CHECK(v3 <= v1);					// operator <= UnsignedML
    CHECK(v1 > v3);					// operator > UnsignedML
    CHECK(v1 >= v3);					// operator >= UnsignedML
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	v1[*si1][2] = 2;
    CHECK(v1 == v3);					// operator == UnsignedML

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
    v2 += v1;						// operator += UnsignedML
    CHECK(v1 == v2);
    v2 -= v1;						// operator -= UnsignedML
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
    UnsignedSLIter it1;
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
    UnsignedML v4;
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
    UnsignedML vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);
}

// ***************************************************************************** 

#if 0
TEST(SVOffset)
{
    const int ARR_DIM1 = 20;
    const int ARR_DIM2 = 20;

    // S1D
    UnsignedS1D s1d1(ARR_DIM1);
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
    UnsignedM1D m1d1(ARR_DIM1);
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
    UnsignedS2D s2d1(ARR_DIM1, ARR_DIM2);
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
    UnsignedM2D m2d1(ARR_DIM1, ARR_DIM2);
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

UnsignedS gs = 23;
UnsignedM gm(27);
UnsignedS1D gs1d(ARR_SZ1, 29);
UnsignedM1D gm1d(ARR_SZ1, 31);
UnsignedSL gsl(ARR_SZ1, 33);
UnsignedML gml(ARR_SZ1, 37);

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


