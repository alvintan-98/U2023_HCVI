// ****************************** Unison ***************************************
// Unit test code for structured variables
// ****************************** Unison ***************************************

#include <Unison.h>		// global definitions 
#include <BaseObjSupport.h>
#include <unit_test/LtxSutMacros.h>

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

// ***************************************************************************** 

#define ARR_SZ1		8
#define ARR_SZ2		(ARR_SZ1 * 2)

TEST(IterEmpty)
{
    ArrayOfPinML arr;
    for(RArrayOfPinMLIter it = arr.Begin(); !it.End(); ++it)
    {
        CHECK(false);
    }
}
TEST(FloatTest)
{
    ArrayOfFloatS arr(1);
    arr[0].SetUnits("A");

    ArrayOfFloatS arr2 = arr;

    CHECK(arr[0].GetUnits() == "A");
}

TEST(VerifyConversion)
{
    ArrayOfIntS is1(10,42);
    BasicVar bv = is1;
    CHECK_EQUAL(SV_INT,bv.GetArrayType());
    CHECK_EQUAL(SV_SCALAR_S,bv.GetArrayConfig());

    ArrayOfBasicVar bvArr = bv.GetArrayOfBasicVar();

    CHECK(bvArr.Valid());
    CHECK_EQUAL(10,bvArr.GetSize());
    for(int it = 0; it < bvArr.GetSize(); ++it)
    {
        CHECK_EQUAL(SV_INT,bvArr[it].GetType());
        CHECK_EQUAL(SV_SCALAR_S,bvArr[it].GetConfig());
        CHECK_EQUAL(42,bvArr[it].GetIntS());
    }

    StringS str = bv.GetText();

    CHECK_EQUAL("ArrayOf[10] = 42...42",str);
}

TEST(ArrayOfBasicVarTests)
{
    ArrayOfBasicVar v1;					// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    ArrayOfBasicVar v2(ARR_SZ1);			// initialization constructor, size only
    CHECK(v2.GetSize() == ARR_SZ1);			// GetSize method
    int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
	v2[ii] = IntS(ii);				// operator index assignment
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii].GetIntS() == ii);
    IntS is1 = 32;
    v2 = is1;
    ArrayOfBasicVar v4(ARR_SZ1, is1);
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == is1);				// operator index read
    ArrayOfBasicVar v3(ARR_SZ1, IntS(34));		// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == IntS(34));			// operator index read
    is1 = 34;
    v2 = is1;

    CHECK(v2 == v3);					// operator == ArrayOfBasicVar
    CHECK(v3 == is1);					// operator == BasicVar

    CHECK((v4 == v2) == false);				// operator == ArrayOfBasicVar
    CHECK((v4 == is1) == false);			// operator == BasicVar
    CHECK(v4 != v2);					// operator != ArrayOfBasicVar
    CHECK(v4 != is1);					// operator != BasicVar

    v1.Resize(ARR_SZ2);					// Resize method, no initialization
    CHECK(v1.GetSize() == ARR_SZ2);
    v1 = IntS(1);
    v2 = IntS(10);
    v3 = IntS(11);
    v4 = IntS(12);
    ArrayOfBasicVar v6(ARR_SZ1, IntS(11));
    CHECK((v6 == IntS(10)) == false);			// operator == int
    CHECK((v6 == IntS(11)) == true);			// operator == int
    CHECK((v6 == IntS(12)) == false);			// operator == int
    CHECK((v6 != IntS(10)) == true);			// operator != int
    CHECK((v6 != IntS(11)) == false);			// operator != int
    CHECK((v6 != IntS(12)) == true);			// operator != int
    CHECK((v6 == v2) == false);				// operator == ArrayOfBasicVar
    CHECK((v6 == v3) == true);				// operator == ArrayOfBasicVar
    CHECK((v6 == v4) == false);				// operator == ArrayOfBasicVar
    CHECK((v6 != v2) == true);				// operator != ArrayOfBasicVar
    CHECK((v6 != v3) == false);				// operator != ArrayOfBasicVar
    CHECK((v6 != v4) == true);				// operator != ArrayOfBasicVar
    v1 = IntS(11);
    CHECK((v6 == v1) == false);				// different sizes

    v1.Resize(ARR_SZ1);

    ArrayOfBasicVar v7 = v3;				// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == IntS(11));
    v3 = IntS(9);
    CHECK(v7 == IntS(11));				// check smart copy
    CHECK(v3 == IntS(9));
    v1 = v6;						// operator = ArrayOfBasicVar
    CHECK(v1 == v6);
    CHECK(v1 == IntS(11));

    v1.Resize(ARR_SZ2, IntS(0));
    for (ii = 0; ii < ARR_SZ2; ii++)
	v1[ii] = IntS(ii);
    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;
    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize() == ARR_SZ1);			// Slice method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == IntS(ii + sstart));

    const ArrayOfBasicVar v8 = v1;
    RArrayOfBasicVarIter ri1;					// read iterator
    int cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ++ri1)		// Begin, End, operator ++
	CHECK(*ri1 == IntS(cnt++));
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); --ri1)		// RBegin, REnd, operator --
	CHECK(*ri1 == IntS(cnt--));
    cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ri1 += 4) {	// Begin, End, operator +=
	CHECK(*ri1 == IntS(cnt));
	cnt += 4;
    }
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); ri1 -= 4) {	// Begin, End, operator -=
	CHECK(*ri1 == IntS(cnt));
	cnt -= 4;
    }

    v4.Resize(ARR_SZ2);
    cnt = 234;
    RWArrayOfBasicVarIter wi1;
    for (wi1 = v4.Begin(); !wi1.End(); ++wi1)		// Begin, End, operator ++
	*wi1 = IntS(cnt++); 
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v4[ii] == IntS(234 + ii));
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v8[ii] == IntS(ii));			// check smart copy

    ArrayOfBasicVar v9(16);
    cnt = 1;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	// should make 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768
	*wi1 = IntS(cnt); 
	cnt *= 2;
    }
    // cout << "v9 = " << v9 << endl;
							// recursive iterators
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1).GetIntS();
	for (RWArrayOfBasicVarIter wi2 = wi1; !wi2.End(); ++wi2)
	   cnt += (*wi2).GetIntS();
    }
    CHECK(cnt == 1048576);
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1).GetIntS();
	for (RWArrayOfBasicVarIter wi2 = wi1; !wi2.End(); --wi2)
	   cnt += (*wi2).GetIntS();
    }
    CHECK(cnt == 196589);

    v3 = IntS(20);
    CHECK(v2.AnyEqual(IntS(sstart + 2)) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(IntS(6)) == false);		// AnyEqual method
    CHECK(v2.AnyEqual(ArrayOfBasicVar(ARR_SZ1, IntS(sstart + 2))) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(ArrayOfBasicVar(ARR_SZ1, IntS(6))) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual(IntS(142)) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual(IntS(20)) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(ArrayOfBasicVar(ARR_SZ1, IntS(142))) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(ArrayOfBasicVar(ARR_SZ1, IntS(20))) == false);	// AllNotEqual method

    v4.Resize(ARR_SZ1);
    v4 = IntS(ARR_SZ1);
    CHECK(CountNum(true, v2.Equal(IntS(ARR_SZ1))) == 1);			// Equal method
    CHECK(CountNum(true, v2.Equal(v4)) == 1);				// Equal method
    CHECK(CountNum(true, v2.NotEqual(IntS(ARR_SZ1))) == (ARR_SZ1 - 1));	// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(v4)) == (ARR_SZ1 - 1));		// NotEqual method

							// MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    ArrayOfBasicVar vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v2 = UTL_VOID;
    v1.Resize(10, IntS(20));
    CHECK(v1 == IntS(20));
    v2.Resize(10, IntS(30));
    CHECK(v2 == IntS(30));
}

// ***************************************************************************** 

TEST(ArrayOfIntSTests)
{
    ArrayOfIntS v1;					// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    ArrayOfIntS v2(ARR_SZ1);				// initialization constructor, size only
    CHECK(v2.GetSize() == ARR_SZ1);			// GetSize method
    int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
	v2[ii] = ii;					// operator index assignment
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == ii);
    IntS is1 = 32;
    v2 = is1;
    ArrayOfIntS v4(ARR_SZ1, is1);
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == is1);				// operator index read
    ArrayOfIntS v3(ARR_SZ1, 34);			// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == 34);				// operator index read
    is1 = 34;
    v2 = is1;

    CHECK(v2 == v3);					// operator == ArrayOfIntS
    CHECK(v3 == is1);					// operator == IntS

    CHECK((v4 == v2) == false);				// operator == ArrayOfIntS
    CHECK((v4 == is1) == false);			// operator == IntS
    CHECK(v4 != v2);					// operator != ArrayOfIntS
    CHECK(v4 != is1);					// operator != IntS

    v1.Resize(ARR_SZ2);					// Resize method, no initialization
    CHECK(v1.GetSize() == ARR_SZ2);
    v1 = 1;
    v2 = 10;
    v3 = 11;
    v4 = 12;
    ArrayOfIntS v6(ARR_SZ1, 11);
    CHECK((v6 == 10) == false);				// operator == int
    CHECK((v6 == 11) == true);				// operator == int
    CHECK((v6 == 12) == false);				// operator == int
    CHECK((v6 != 10) == true);				// operator != int
    CHECK((v6 != 11) == false);				// operator != int
    CHECK((v6 != 12) == true);				// operator != int
    CHECK((v6 == v2) == false);				// operator == ArrayOfIntS
    CHECK((v6 == v3) == true);				// operator == ArrayOfIntS
    CHECK((v6 == v4) == false);				// operator == ArrayOfIntS
    CHECK((v6 != v2) == true);				// operator != ArrayOfIntS
    CHECK((v6 != v3) == false);				// operator != ArrayOfIntS
    CHECK((v6 != v4) == true);				// operator != ArrayOfIntS
    v1 = 11;
    CHECK((v6 == v1) == false);				// different sizes

    v1.Resize(ARR_SZ1);

    ArrayOfIntS v7 = v3;				// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == 11);
    v3 = 9;
    CHECK(v7 == 11);				// check smart copy
    CHECK(v3 == 9);
    v1 = v6;						// operator = ArrayOfIntS
    CHECK(v1 == v6);
    CHECK(v1 == 11);

    v1.Resize(ARR_SZ2, 0);
    for (ii = 0; ii < ARR_SZ2; ii++)
	v1[ii] = ii;
    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;
    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize() == ARR_SZ1);			// Slice method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == ii + sstart);

    const ArrayOfIntS v8 = v1;
    RArrayOfIntSIter ri1;					// read iterator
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
    RWArrayOfIntSIter wi1;
    for (wi1 = v4.Begin(); !wi1.End(); ++wi1)		// Begin, End, operator ++
	*wi1 = cnt++; 
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v4[ii] == 234 + ii);
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v8[ii] == ii);				// check smart copy

    ArrayOfIntS v9(16);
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
	cnt += (*wi1).GetIntS();
	for (RWArrayOfIntSIter wi2 = wi1; !wi2.End(); ++wi2)
	   cnt += *wi2;
    }
    CHECK(cnt == 1048576);
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1).GetIntS();
	for (RWArrayOfIntSIter wi2 = wi1; !wi2.End(); --wi2)
	   cnt += *wi2;
    }
    CHECK(cnt == 196589);

    v3 = 20;
    CHECK(v2.AnyEqual((sstart + 2)) == true);		// AnyEqual method
    CHECK(v3.AnyEqual((6)) == false);			// AnyEqual method
    CHECK(v2.AnyEqual(ArrayOfIntS(ARR_SZ1, (sstart + 2))) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(ArrayOfIntS(ARR_SZ1, (6))) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual((142)) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual((20)) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(ArrayOfIntS(ARR_SZ1, (142))) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(ArrayOfIntS(ARR_SZ1, (20))) == false);	// AllNotEqual method

    v4.Resize(ARR_SZ1);
    v4 = IntS(ARR_SZ1);
    CHECK(CountNum(true, v2.Equal((ARR_SZ1))) == 1);			// Equal method
    CHECK(CountNum(true, v2.Equal(v4)) == 1);				// Equal method
    CHECK(CountNum(true, v2.NotEqual((ARR_SZ1))) == (ARR_SZ1 - 1));	// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(v4)) == (ARR_SZ1 - 1));		// NotEqual method

							// MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    ArrayOfIntS vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v2 = UTL_VOID;
    v1.Resize(10, (20));
    CHECK(v1 == (20));
    v2.Resize(10, (30));
    CHECK(v2 == (30));
}

// ***************************************************************************** 

TEST(ArrayOfIntMTests)
{
    ArrayOfIntM v1;					// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    ArrayOfIntM v2(ARR_SZ1);				// initialization constructor, size only
    CHECK(v2.GetSize() == ARR_SZ1);			// GetSize method
    int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
	v2[ii] = ii;					// operator index assignment
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == ii);
    IntM is1(32);
    v2 = is1;
    ArrayOfIntM v4(ARR_SZ1, is1);
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == is1);				// operator index read
    ArrayOfIntM v3(ARR_SZ1, 34);			// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == 34);				// operator index read
    is1 = 34;
    v2 = is1;

    CHECK(v2 == v3);					// operator == ArrayOfIntM
    CHECK(v3 == is1);					// operator == IntM

    CHECK((v4 == v2) == false);				// operator == ArrayOfIntM
    CHECK((v4 == is1) == false);			// operator == IntM
    CHECK(v4 != v2);					// operator != ArrayOfIntM
    CHECK(v4 != is1);					// operator != IntM

    v1.Resize(ARR_SZ2);					// Resize method, no initialization
    CHECK(v1.GetSize() == ARR_SZ2);
    v1 = 1;
    v2 = 10;
    v3 = 11;
    v4 = 12;
    ArrayOfIntM v6(ARR_SZ1, 11);
    CHECK((v6 == 10) == false);				// operator == int
    CHECK((v6 == 11) == true);				// operator == int
    CHECK((v6 == 12) == false);				// operator == int
    CHECK((v6 != 10) == true);				// operator != int
    CHECK((v6 != 11) == false);				// operator != int
    CHECK((v6 != 12) == true);				// operator != int
    CHECK((v6 == v2) == false);				// operator == ArrayOfIntM
    CHECK((v6 == v3) == true);				// operator == ArrayOfIntM
    CHECK((v6 == v4) == false);				// operator == ArrayOfIntM
    CHECK((v6 != v2) == true);				// operator != ArrayOfIntM
    CHECK((v6 != v3) == false);				// operator != ArrayOfIntM
    CHECK((v6 != v4) == true);				// operator != ArrayOfIntM
    v1 = 11;
    CHECK((v6 == v1) == false);				// different sizes

    v1.Resize(ARR_SZ1);

    ArrayOfIntM v7 = v3;				// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == 11);
    v3 = 9;
    CHECK(v7 == 11);				// check smart copy
    CHECK(v3 == 9);
    v1 = v6;						// operator = ArrayOfIntM
    CHECK(v1 == v6);
    CHECK(v1 == 11);

    v1.Resize(ARR_SZ2, 0);
    for (ii = 0; ii < ARR_SZ2; ii++)
	v1[ii] = ii;
    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;
    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize() == ARR_SZ1);			// Slice method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == ii + sstart);

    const ArrayOfIntM v8 = v1;
    RArrayOfIntMIter ri1;					// read iterator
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
    RWArrayOfIntMIter wi1;
    for (wi1 = v4.Begin(); !wi1.End(); ++wi1)		// Begin, End, operator ++
	*wi1 = cnt++; 
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v4[ii] == 234 + ii);
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v8[ii] == ii);				// check smart copy

    ArrayOfIntM v9(16);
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
	cnt += (*wi1)[SITE_1];
	for (RWArrayOfIntMIter wi2 = wi1; !wi2.End(); ++wi2)
	   cnt += (*wi2)[SITE_1];
    }
    CHECK(cnt == 1048576);
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1)[SITE_1];
	for (RWArrayOfIntMIter wi2 = wi1; !wi2.End(); --wi2)
	   cnt += (*wi2)[SITE_1];
    }
    CHECK(cnt == 196589);

    v3 = 20;
    CHECK(v2.AnyEqual((sstart + 2)) == true);		// AnyEqual method
    CHECK(v3.AnyEqual((6)) == false);			// AnyEqual method
    CHECK(v2.AnyEqual(ArrayOfIntM(ARR_SZ1, (sstart + 2))) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(ArrayOfIntM(ARR_SZ1, (6))) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual((142)) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual((20)) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(ArrayOfIntM(ARR_SZ1, (142))) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(ArrayOfIntM(ARR_SZ1, (20))) == false);	// AllNotEqual method

    v4.Resize(ARR_SZ1);
    v4 = IntM(ARR_SZ1);
    CHECK(CountNum(true, v2.Equal((ARR_SZ1))) == 1);			// Equal method
    CHECK(CountNum(true, v2.Equal(v4)) == 1);				// Equal method
    CHECK(CountNum(true, v2.NotEqual((ARR_SZ1))) == (ARR_SZ1 - 1));	// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(v4)) == (ARR_SZ1 - 1));		// NotEqual method

							// MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    ArrayOfIntM vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v2 = UTL_VOID;
    v1.Resize(10, (20));
    CHECK(v1 == (20));
    v2.Resize(10, (30));
    CHECK(v2 == (30));
}

// ***************************************************************************** 

TEST(ArrayOfIntS1DTests)
{
    ArrayOfIntS1D v1;					// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    ArrayOfIntS1D v2(ARR_SZ1);				// initialization constructor, size only
    CHECK(v2.GetSize() == ARR_SZ1);			// GetSize method
    int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
	v2[ii] = IntS1D(ARR_SZ1,ii);					// operator index assignment
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == ii);
    IntS1D is1(ARR_SZ1,32);
    v2 = is1;
    ArrayOfIntS1D v4(ARR_SZ1, is1);
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == is1);				// operator index read
    ArrayOfIntS1D v3(ARR_SZ1, IntS1D(ARR_SZ1,34));			// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == 34);				// operator index read
    is1 = 34;
    v2 = is1;

    CHECK(v2 == v3);					// operator == ArrayOfIntS1D
    CHECK(v3 == is1);					// operator == IntS

    CHECK((v4 == v2) == false);				// operator == ArrayOfIntS1D
    CHECK((v4 == is1) == false);			// operator == IntS
    CHECK(v4 != v2);					// operator != ArrayOfIntS1D
    CHECK(v4 != is1);					// operator != IntS

    v1.Resize(ARR_SZ2);					// Resize method, no initialization
    CHECK(v1.GetSize() == ARR_SZ2);
    v1 = IntS1D(ARR_SZ1,1);
    v2 = IntS1D(ARR_SZ1,10);
    v3 = IntS1D(ARR_SZ1,11);
    v4 = IntS1D(ARR_SZ1,12);
    ArrayOfIntS1D v6(ARR_SZ1, IntS1D(ARR_SZ1,11));
    CHECK((v6 == IntS1D(ARR_SZ1,10)) == false);				// operator == int
    CHECK((v6 == IntS1D(ARR_SZ1,11)) == true);				// operator == int
    CHECK((v6 == IntS1D(ARR_SZ1,12)) == false);				// operator == int
    CHECK((v6 != IntS1D(ARR_SZ1,10)) == true);				// operator != int
    CHECK((v6 != IntS1D(ARR_SZ1,11)) == false);				// operator != int
    CHECK((v6 != IntS1D(ARR_SZ1,12)) == true);				// operator != int
    CHECK((v6 == v2) == false);				// operator == ArrayOfIntS1D
    CHECK((v6 == v3) == true);				// operator == ArrayOfIntS1D
    CHECK((v6 == v4) == false);				// operator == ArrayOfIntS1D
    CHECK((v6 != v2) == true);				// operator != ArrayOfIntS1D
    CHECK((v6 != v3) == false);				// operator != ArrayOfIntS1D
    CHECK((v6 != v4) == true);				// operator != ArrayOfIntS1D
    v1 = IntS1D(ARR_SZ1,11);
    CHECK((v6 == v1) == false);				// different sizes

    v1.Resize(ARR_SZ1);

    ArrayOfIntS1D v7 = v3;				// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == IntS1D(ARR_SZ1,11));
    v3 = IntS1D(ARR_SZ1,9);
    CHECK(v7 == IntS1D(ARR_SZ1,11));				// check smart copy
    CHECK(v3 == IntS1D(ARR_SZ1,9));
    v1 = v6;						// operator = ArrayOfIntS1D
    CHECK(v1 == v6);
    CHECK(v1 == IntS1D(ARR_SZ1,11));

    v1.Resize(ARR_SZ2, IntS1D(ARR_SZ1,0));
    for (ii = 0; ii < ARR_SZ2; ii++)
	v1[ii] = IntS1D(ARR_SZ1,ii);
    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;
    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize() == ARR_SZ1);			// Slice method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == IntS1D(ARR_SZ1,ii + sstart));

    const ArrayOfIntS1D v8 = v1;
    RArrayOfIntS1DIter ri1;					// read iterator
    int cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ++ri1)		// Begin, End, operator ++
	CHECK(*ri1 == IntS1D(ARR_SZ1,cnt++));
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); --ri1)		// RBegin, REnd, operator --
	CHECK(*ri1 == IntS1D(ARR_SZ1,cnt--));
    cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ri1 += 4) {	// Begin, End, operator +=
	CHECK(*ri1 == IntS1D(ARR_SZ1,cnt));
	cnt += 4;
    }
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); ri1 -= 4) {	// Begin, End, operator -=
	CHECK(*ri1 == IntS1D(ARR_SZ1,cnt));
	cnt -= 4;
    }

    v4.Resize(ARR_SZ2);
    cnt = 234;
    RWArrayOfIntS1DIter wi1;
    for (wi1 = v4.Begin(); !wi1.End(); ++wi1)		// Begin, End, operator ++
	*wi1 = IntS1D(ARR_SZ1,cnt++);
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v4[ii] == IntS1D(ARR_SZ1,234 + ii));
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v8[ii] == IntS1D(ARR_SZ1,ii));				// check smart copy

    ArrayOfIntS1D v9(16);
    cnt = 1;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	// should make 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768
	*wi1 = IntS1D(ARR_SZ1,cnt); 
	cnt *= 2;
    }
    // cout << "v9 = " << v9 << endl;
							// recursive iterators
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1).GetIntS1D()[0];
	for (RWArrayOfIntS1DIter wi2 = wi1; !wi2.End(); ++wi2)
	   cnt += (*wi2)[0];
    }
    CHECK(cnt == 1048576);
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1).GetIntS1D()[0];
	for (RWArrayOfIntS1DIter wi2 = wi1; !wi2.End(); --wi2)
	   cnt += (*wi2)[0];
    }
    CHECK(cnt == 196589);

    v3 = IntS1D(ARR_SZ1,20);
    CHECK(v2.AnyEqual(IntS1D(ARR_SZ1,sstart + 2)) == true);		// AnyEqual method
    CHECK(v3.AnyEqual(IntS1D(ARR_SZ1,6)) == false);			// AnyEqual method
    CHECK(v2.AnyEqual(ArrayOfIntS1D(ARR_SZ1, IntS1D(ARR_SZ1,sstart + 2))) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(ArrayOfIntS1D(ARR_SZ1, IntS1D(ARR_SZ1,6))) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual(IntS1D(ARR_SZ1,142)) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual(IntS1D(ARR_SZ1,20)) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(ArrayOfIntS1D(ARR_SZ1, IntS1D(ARR_SZ1,142))) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(ArrayOfIntS1D(ARR_SZ1, IntS1D(ARR_SZ1,20))) == false);	// AllNotEqual method

    v4.Resize(ARR_SZ1);
    v4 = IntS1D(ARR_SZ1,ARR_SZ1);
    CHECK(CountNum(true, v2.Equal(IntS1D(ARR_SZ1,ARR_SZ1))) == 1);			// Equal method
    CHECK(CountNum(true, v2.Equal(v4)) == 1);				// Equal method
    CHECK(CountNum(true, v2.NotEqual(IntS1D(ARR_SZ1,ARR_SZ1))) == (ARR_SZ1 - 1));	// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(v4)) == (ARR_SZ1 - 1));		// NotEqual method

							// MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    ArrayOfIntS1D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v2 = UTL_VOID;
    v1.Resize(10, IntS1D(ARR_SZ1,20));
    CHECK(v1 == IntS1D(ARR_SZ1,20));
    v2.Resize(10, IntS1D(ARR_SZ1,30));
    CHECK(v2 == IntS1D(ARR_SZ1,30));
}

// ***************************************************************************** 

TEST(ArrayOfIntS2DTests)
{
    ArrayOfIntS2D v1;					// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    ArrayOfIntS2D v2(ARR_SZ1);				// initialization constructor, size only
    CHECK(v2.GetSize() == ARR_SZ1);			// GetSize method
    int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
	v2[ii] = IntS2D(ARR_SZ1,ARR_SZ1,ii);					// operator index assignment
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == ii);
    IntS2D is1(ARR_SZ1,ARR_SZ1,32);
    v2 = is1;
    ArrayOfIntS2D v4(ARR_SZ1, is1);
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == is1);				// operator index read
    ArrayOfIntS2D v3(ARR_SZ1, IntS2D(ARR_SZ1,ARR_SZ1,34));			// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == 34);				// operator index read
    is1 = 34;
    v2 = is1;

    CHECK(v2 == v3);					// operator == ArrayOfIntS2D
    CHECK(v3 == is1);					// operator == IntS

    CHECK((v4 == v2) == false);				// operator == ArrayOfIntS2D
    CHECK((v4 == is1) == false);			// operator == IntS
    CHECK(v4 != v2);					// operator != ArrayOfIntS2D
    CHECK(v4 != is1);					// operator != IntS

    v1.Resize(ARR_SZ2);					// Resize method, no initialization
    CHECK(v1.GetSize() == ARR_SZ2);
    v1 = IntS2D(ARR_SZ1,ARR_SZ1,1);
    v2 = IntS2D(ARR_SZ1,ARR_SZ1,10);
    v3 = IntS2D(ARR_SZ1,ARR_SZ1,11);
    v4 = IntS2D(ARR_SZ1,ARR_SZ1,12);
    ArrayOfIntS2D v6(ARR_SZ1, IntS2D(ARR_SZ1,ARR_SZ1,11));
    CHECK((v6 == IntS2D(ARR_SZ1,ARR_SZ1,10)) == false);				// operator == int
    CHECK((v6 == IntS2D(ARR_SZ1,ARR_SZ1,11)) == true);				// operator == int
    CHECK((v6 == IntS2D(ARR_SZ1,ARR_SZ1,12)) == false);				// operator == int
    CHECK((v6 != IntS2D(ARR_SZ1,ARR_SZ1,10)) == true);				// operator != int
    CHECK((v6 != IntS2D(ARR_SZ1,ARR_SZ1,11)) == false);				// operator != int
    CHECK((v6 != IntS2D(ARR_SZ1,ARR_SZ1,12)) == true);				// operator != int
    CHECK((v6 == v2) == false);				// operator == ArrayOfIntS2D
    CHECK((v6 == v3) == true);				// operator == ArrayOfIntS2D
    CHECK((v6 == v4) == false);				// operator == ArrayOfIntS2D
    CHECK((v6 != v2) == true);				// operator != ArrayOfIntS2D
    CHECK((v6 != v3) == false);				// operator != ArrayOfIntS2D
    CHECK((v6 != v4) == true);				// operator != ArrayOfIntS2D
    v1 = IntS2D(ARR_SZ1,ARR_SZ1,11);
    CHECK((v6 == v1) == false);				// different sizes

    v1.Resize(ARR_SZ1);

    ArrayOfIntS2D v7 = v3;				// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == IntS2D(ARR_SZ1,ARR_SZ1,11));
    v3 = IntS2D(ARR_SZ1,ARR_SZ1,9);
    CHECK(v7 == IntS2D(ARR_SZ1,ARR_SZ1,11));				// check smart copy
    CHECK(v3 == IntS2D(ARR_SZ1,ARR_SZ1,9));
    v1 = v6;						// operator = ArrayOfIntS2D
    CHECK(v1 == v6);
    CHECK(v1 == IntS2D(ARR_SZ1,ARR_SZ1,11));

    v1.Resize(ARR_SZ2, IntS2D(ARR_SZ1,ARR_SZ1,0));
    for (ii = 0; ii < ARR_SZ2; ii++)
	v1[ii] = IntS2D(ARR_SZ1,ARR_SZ1,ii);
    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;
    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize() == ARR_SZ1);			// Slice method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == IntS2D(ARR_SZ1,ARR_SZ1,ii + sstart));

    const ArrayOfIntS2D v8 = v1;
    RArrayOfIntS2DIter ri1;					// read iterator
    int cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ++ri1)		// Begin, End, operator ++
	CHECK(*ri1 == IntS2D(ARR_SZ1,ARR_SZ1,cnt++));
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); --ri1)		// RBegin, REnd, operator --
	CHECK(*ri1 == IntS2D(ARR_SZ1,ARR_SZ1,cnt--));
    cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ri1 += 4) {	// Begin, End, operator +=
	CHECK(*ri1 == IntS2D(ARR_SZ1,ARR_SZ1,cnt));
	cnt += 4;
    }
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); ri1 -= 4) {	// Begin, End, operator -=
	CHECK(*ri1 == IntS2D(ARR_SZ1,ARR_SZ1,cnt));
	cnt -= 4;
    }

    v4.Resize(ARR_SZ2);
    cnt = 234;
    RWArrayOfIntS2DIter wi1;
    for (wi1 = v4.Begin(); !wi1.End(); ++wi1)		// Begin, End, operator ++
	*wi1 = IntS2D(ARR_SZ1,ARR_SZ1,cnt++);
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v4[ii] == IntS2D(ARR_SZ1,ARR_SZ1,234 + ii));
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v8[ii] == IntS2D(ARR_SZ1,ARR_SZ1,ii));				// check smart copy

    ArrayOfIntS2D v9(16);
    cnt = 1;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	// should make 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768
	*wi1 = IntS2D(ARR_SZ1,ARR_SZ1,cnt); 
	cnt *= 2;
    }
    // cout << "v9 = " << v9 << endl;
							// recursive iterators
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1).GetIntS2D()[0][0];
	for (RWArrayOfIntS2DIter wi2 = wi1; !wi2.End(); ++wi2)
	   cnt += (*wi2)[0][0];
    }
    CHECK(cnt == 1048576);
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1).GetIntS2D()[0][0];
	for (RWArrayOfIntS2DIter wi2 = wi1; !wi2.End(); --wi2)
	   cnt += (*wi2)[0][0];
    }
    CHECK(cnt == 196589);

    v3 = IntS2D(ARR_SZ1,ARR_SZ1,20);
    CHECK(v2.AnyEqual(IntS2D(ARR_SZ1,ARR_SZ1,sstart + 2)) == true);		// AnyEqual method
    CHECK(v3.AnyEqual(IntS2D(ARR_SZ1,ARR_SZ1,6)) == false);			// AnyEqual method
    CHECK(v2.AnyEqual(ArrayOfIntS2D(ARR_SZ1, IntS2D(ARR_SZ1,ARR_SZ1,sstart + 2))) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(ArrayOfIntS2D(ARR_SZ1, IntS2D(ARR_SZ1,ARR_SZ1,6))) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual(IntS2D(ARR_SZ1,ARR_SZ1,142)) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual(IntS2D(ARR_SZ1,ARR_SZ1,20)) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(ArrayOfIntS2D(ARR_SZ1, IntS2D(ARR_SZ1,ARR_SZ1,142))) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(ArrayOfIntS2D(ARR_SZ1, IntS2D(ARR_SZ1,ARR_SZ1,20))) == false);	// AllNotEqual method

    v4.Resize(ARR_SZ1);
    v4 = IntS2D(ARR_SZ1,ARR_SZ1,ARR_SZ1);
    CHECK(CountNum(true, v2.Equal(IntS2D(ARR_SZ1,ARR_SZ1,ARR_SZ1))) == 1);			// Equal method
    CHECK(CountNum(true, v2.Equal(v4)) == 1);				// Equal method
    CHECK(CountNum(true, v2.NotEqual(IntS2D(ARR_SZ1,ARR_SZ1,ARR_SZ1))) == (ARR_SZ1 - 1));	// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(v4)) == (ARR_SZ1 - 1));		// NotEqual method

							// MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    ArrayOfIntS2D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v2 = UTL_VOID;
    v1.Resize(10, IntS2D(ARR_SZ1,ARR_SZ1,20));
    CHECK(v1 == IntS2D(ARR_SZ1,ARR_SZ1,20));
    v2.Resize(10, IntS2D(ARR_SZ1,ARR_SZ1,30));
    CHECK(v2 == IntS2D(ARR_SZ1,ARR_SZ1,30));
}

// ***************************************************************************** 

TEST(ArrayOfIntM1DTests)
{
    ArrayOfIntM1D v1;					// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    ArrayOfIntM1D v2(ARR_SZ1);				// initialization constructor, size only
    CHECK(v2.GetSize() == ARR_SZ1);			// GetSize method
    int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
	v2[ii] = IntM1D(ARR_SZ1,ii);					// operator index assignment
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == ii);
    IntM1D is1(ARR_SZ1,32);
    v2 = is1;
    ArrayOfIntM1D v4(ARR_SZ1, is1);
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == is1);				// operator index read
    ArrayOfIntM1D v3(ARR_SZ1, IntM1D(ARR_SZ1,34));			// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == 34);				// operator index read
    is1 = 34;
    v2 = is1;

    CHECK(v2 == v3);					// operator == ArrayOfIntM1D
    CHECK(v3 == is1);					// operator == IntM

    CHECK((v4 == v2) == false);				// operator == ArrayOfIntM1D
    CHECK((v4 == is1) == false);			// operator == IntM
    CHECK(v4 != v2);					// operator != ArrayOfIntM1D
    CHECK(v4 != is1);					// operator != IntM

    v1.Resize(ARR_SZ2);					// Resize method, no initialization
    CHECK(v1.GetSize() == ARR_SZ2);
    v1 = IntM1D(ARR_SZ1,1);
    v2 = IntM1D(ARR_SZ1,10);
    v3 = IntM1D(ARR_SZ1,11);
    v4 = IntM1D(ARR_SZ1,12);
    ArrayOfIntM1D v6(ARR_SZ1, IntM1D(ARR_SZ1,11));
    CHECK((v6 == IntM1D(ARR_SZ1,10)) == false);				// operator == int
    CHECK((v6 == IntM1D(ARR_SZ1,11)) == true);				// operator == int
    CHECK((v6 == IntM1D(ARR_SZ1,12)) == false);				// operator == int
    CHECK((v6 != IntM1D(ARR_SZ1,10)) == true);				// operator != int
    CHECK((v6 != IntM1D(ARR_SZ1,11)) == false);				// operator != int
    CHECK((v6 != IntM1D(ARR_SZ1,12)) == true);				// operator != int
    CHECK((v6 == v2) == false);				// operator == ArrayOfIntM1D
    CHECK((v6 == v3) == true);				// operator == ArrayOfIntM1D
    CHECK((v6 == v4) == false);				// operator == ArrayOfIntM1D
    CHECK((v6 != v2) == true);				// operator != ArrayOfIntM1D
    CHECK((v6 != v3) == false);				// operator != ArrayOfIntM1D
    CHECK((v6 != v4) == true);				// operator != ArrayOfIntM1D
    v1 = IntM1D(ARR_SZ1,11);
    CHECK((v6 == v1) == false);				// different sizes

    v1.Resize(ARR_SZ1);

    ArrayOfIntM1D v7 = v3;				// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == IntM1D(ARR_SZ1,11));
    v3 = IntM1D(ARR_SZ1,9);
    CHECK(v7 == IntM1D(ARR_SZ1,11));				// check smart copy
    CHECK(v3 == IntM1D(ARR_SZ1,9));
    v1 = v6;						// operator = ArrayOfIntM1D
    CHECK(v1 == v6);
    CHECK(v1 == IntM1D(ARR_SZ1,11));

    v1.Resize(ARR_SZ2, IntM1D(ARR_SZ1,0));
    for (ii = 0; ii < ARR_SZ2; ii++)
	v1[ii] = IntM1D(ARR_SZ1,ii);
    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;
    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize() == ARR_SZ1);			// Slice method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == IntM1D(ARR_SZ1,ii + sstart));

    const ArrayOfIntM1D v8 = v1;
    RArrayOfIntM1DIter ri1;					// read iterator
    int cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ++ri1)		// Begin, End, operator ++
	CHECK(*ri1 == IntM1D(ARR_SZ1,cnt++));
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); --ri1)		// RBegin, REnd, operator --
	CHECK(*ri1 == IntM1D(ARR_SZ1,cnt--));
    cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ri1 += 4) {	// Begin, End, operator +=
	CHECK(*ri1 == IntM1D(ARR_SZ1,cnt));
	cnt += 4;
    }
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); ri1 -= 4) {	// Begin, End, operator -=
	CHECK(*ri1 == IntM1D(ARR_SZ1,cnt));
	cnt -= 4;
    }

    v4.Resize(ARR_SZ2);
    cnt = 234;
    RWArrayOfIntM1DIter wi1;
    for (wi1 = v4.Begin(); !wi1.End(); ++wi1)		// Begin, End, operator ++
	*wi1 = IntM1D(ARR_SZ1,cnt++);
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v4[ii] == IntM1D(ARR_SZ1,234 + ii));
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v8[ii] == IntM1D(ARR_SZ1,ii));				// check smart copy

    ArrayOfIntM1D v9(16);
    cnt = 1;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	// should make 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768
	*wi1 = IntM1D(ARR_SZ1,cnt); 
	cnt *= 2;
    }
    // cout << "v9 = " << v9 << endl;
							// recursive iterators
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1).GetIntM1D()[SITE_1][0];
	for (RWArrayOfIntM1DIter wi2 = wi1; !wi2.End(); ++wi2)
	   cnt += (*wi2)[SITE_1][0];
    }
    CHECK(cnt == 1048576);
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1).GetIntM1D()[SITE_1][0];
	for (RWArrayOfIntM1DIter wi2 = wi1; !wi2.End(); --wi2)
	   cnt += (*wi2)[SITE_1][0];
    }
    CHECK(cnt == 196589);

    v3 = IntM1D(ARR_SZ1,20);
    CHECK(v2.AnyEqual(IntM1D(ARR_SZ1,sstart + 2)) == true);		// AnyEqual method
    CHECK(v3.AnyEqual(IntM1D(ARR_SZ1,6)) == false);			// AnyEqual method
    CHECK(v2.AnyEqual(ArrayOfIntM1D(ARR_SZ1, IntM1D(ARR_SZ1,sstart + 2))) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(ArrayOfIntM1D(ARR_SZ1, IntM1D(ARR_SZ1,6))) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual(IntM1D(ARR_SZ1,142)) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual(IntM1D(ARR_SZ1,20)) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(ArrayOfIntM1D(ARR_SZ1, IntM1D(ARR_SZ1,142))) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(ArrayOfIntM1D(ARR_SZ1, IntM1D(ARR_SZ1,20))) == false);	// AllNotEqual method

    v4.Resize(ARR_SZ1);
    v4 = IntM1D(ARR_SZ1,ARR_SZ1);
    CHECK(CountNum(true, v2.Equal(IntM1D(ARR_SZ1,ARR_SZ1))) == 1);			// Equal method
    CHECK(CountNum(true, v2.Equal(v4)) == 1);				// Equal method
    CHECK(CountNum(true, v2.NotEqual(IntM1D(ARR_SZ1,ARR_SZ1))) == (ARR_SZ1 - 1));	// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(v4)) == (ARR_SZ1 - 1));		// NotEqual method

							// MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    ArrayOfIntM1D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v2 = UTL_VOID;
    v1.Resize(10, IntM1D(ARR_SZ1,20));
    CHECK(v1 == IntM1D(ARR_SZ1,20));
    v2.Resize(10, IntM1D(ARR_SZ1,30));
    CHECK(v2 == IntM1D(ARR_SZ1,30));
}

// ***************************************************************************** 

TEST(ArrayOfIntM2DTests)
{
    ArrayOfIntM2D v1;					// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    ArrayOfIntM2D v2(ARR_SZ1);				// initialization constructor, size only
    CHECK(v2.GetSize() == ARR_SZ1);			// GetSize method
    int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
	v2[ii] = IntM2D(ARR_SZ1,ARR_SZ1,ii);					// operator index assignment
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == ii);
    IntM2D is1(ARR_SZ1,ARR_SZ1,32);
    v2 = is1;
    ArrayOfIntM2D v4(ARR_SZ1, is1);
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == is1);				// operator index read
    ArrayOfIntM2D v3(ARR_SZ1, IntM2D(ARR_SZ1,ARR_SZ1,34));			// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == 34);				// operator index read
    is1 = 34;
    v2 = is1;

    CHECK(v2 == v3);					// operator == ArrayOfIntM2D
    CHECK(v3 == is1);					// operator == IntM

    CHECK((v4 == v2) == false);				// operator == ArrayOfIntM2D
    CHECK((v4 == is1) == false);			// operator == IntM
    CHECK(v4 != v2);					// operator != ArrayOfIntM2D
    CHECK(v4 != is1);					// operator != IntM

    v1.Resize(ARR_SZ2);					// Resize method, no initialization
    CHECK(v1.GetSize() == ARR_SZ2);
    v1 = IntM2D(ARR_SZ1,ARR_SZ1,1);
    v2 = IntM2D(ARR_SZ1,ARR_SZ1,10);
    v3 = IntM2D(ARR_SZ1,ARR_SZ1,11);
    v4 = IntM2D(ARR_SZ1,ARR_SZ1,12);
    ArrayOfIntM2D v6(ARR_SZ1, IntM2D(ARR_SZ1,ARR_SZ1,11));
    CHECK((v6 == IntM2D(ARR_SZ1,ARR_SZ1,10)) == false);				// operator == int
    CHECK((v6 == IntM2D(ARR_SZ1,ARR_SZ1,11)) == true);				// operator == int
    CHECK((v6 == IntM2D(ARR_SZ1,ARR_SZ1,12)) == false);				// operator == int
    CHECK((v6 != IntM2D(ARR_SZ1,ARR_SZ1,10)) == true);				// operator != int
    CHECK((v6 != IntM2D(ARR_SZ1,ARR_SZ1,11)) == false);				// operator != int
    CHECK((v6 != IntM2D(ARR_SZ1,ARR_SZ1,12)) == true);				// operator != int
    CHECK((v6 == v2) == false);				// operator == ArrayOfIntM2D
    CHECK((v6 == v3) == true);				// operator == ArrayOfIntM2D
    CHECK((v6 == v4) == false);				// operator == ArrayOfIntM2D
    CHECK((v6 != v2) == true);				// operator != ArrayOfIntM2D
    CHECK((v6 != v3) == false);				// operator != ArrayOfIntM2D
    CHECK((v6 != v4) == true);				// operator != ArrayOfIntM2D
    v1 = IntM2D(ARR_SZ1,ARR_SZ1,11);
    CHECK((v6 == v1) == false);				// different sizes

    v1.Resize(ARR_SZ1);

    ArrayOfIntM2D v7 = v3;				// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == IntM2D(ARR_SZ1,ARR_SZ1,11));
    v3 = IntM2D(ARR_SZ1,ARR_SZ1,9);
    CHECK(v7 == IntM2D(ARR_SZ1,ARR_SZ1,11));				// check smart copy
    CHECK(v3 == IntM2D(ARR_SZ1,ARR_SZ1,9));
    v1 = v6;						// operator = ArrayOfIntM2D
    CHECK(v1 == v6);
    CHECK(v1 == IntM2D(ARR_SZ1,ARR_SZ1,11));

    v1.Resize(ARR_SZ2, IntM2D(ARR_SZ1,ARR_SZ1,0));
    for (ii = 0; ii < ARR_SZ2; ii++)
	v1[ii] = IntM2D(ARR_SZ1,ARR_SZ1,ii);
    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;
    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize() == ARR_SZ1);			// Slice method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == IntM2D(ARR_SZ1,ARR_SZ1,ii + sstart));

    const ArrayOfIntM2D v8 = v1;
    RArrayOfIntM2DIter ri1;					// read iterator
    int cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ++ri1)		// Begin, End, operator ++
	CHECK(*ri1 == IntM2D(ARR_SZ1,ARR_SZ1,cnt++));
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); --ri1)		// RBegin, REnd, operator --
	CHECK(*ri1 == IntM2D(ARR_SZ1,ARR_SZ1,cnt--));
    cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ri1 += 4) {	// Begin, End, operator +=
	CHECK(*ri1 == IntM2D(ARR_SZ1,ARR_SZ1,cnt));
	cnt += 4;
    }
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); ri1 -= 4) {	// Begin, End, operator -=
	CHECK(*ri1 == IntM2D(ARR_SZ1,ARR_SZ1,cnt));
	cnt -= 4;
    }

    v4.Resize(ARR_SZ2);
    cnt = 234;
    RWArrayOfIntM2DIter wi1;
    for (wi1 = v4.Begin(); !wi1.End(); ++wi1)		// Begin, End, operator ++
	*wi1 = IntM2D(ARR_SZ1,ARR_SZ1,cnt++);
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v4[ii] == IntM2D(ARR_SZ1,ARR_SZ1,234 + ii));
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v8[ii] == IntM2D(ARR_SZ1,ARR_SZ1,ii));				// check smart copy

    ArrayOfIntM2D v9(16);
    cnt = 1;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	// should make 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768
	*wi1 = IntM2D(ARR_SZ1,ARR_SZ1,cnt); 
	cnt *= 2;
    }
    // cout << "v9 = " << v9 << endl;
							// recursive iterators
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1).GetIntM2D()[SITE_1][0][0];
	for (RWArrayOfIntM2DIter wi2 = wi1; !wi2.End(); ++wi2)
	   cnt += (*wi2)[SITE_1][0][0];
    }
    CHECK(cnt == 1048576);
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1).GetIntM2D()[SITE_1][0][0];
	for (RWArrayOfIntM2DIter wi2 = wi1; !wi2.End(); --wi2)
	   cnt += (*wi2)[SITE_1][0][0];
    }
    CHECK(cnt == 196589);

    v3 = IntM2D(ARR_SZ1,ARR_SZ1,20);
    CHECK(v2.AnyEqual(IntM2D(ARR_SZ1,ARR_SZ1,sstart + 2)) == true);		// AnyEqual method
    CHECK(v3.AnyEqual(IntM2D(ARR_SZ1,ARR_SZ1,6)) == false);			// AnyEqual method
    CHECK(v2.AnyEqual(ArrayOfIntM2D(ARR_SZ1, IntM2D(ARR_SZ1,ARR_SZ1,sstart + 2))) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(ArrayOfIntM2D(ARR_SZ1, IntM2D(ARR_SZ1,ARR_SZ1,6))) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual(IntM2D(ARR_SZ1,ARR_SZ1,142)) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual(IntM2D(ARR_SZ1,ARR_SZ1,20)) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(ArrayOfIntM2D(ARR_SZ1, IntM2D(ARR_SZ1,ARR_SZ1,142))) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(ArrayOfIntM2D(ARR_SZ1, IntM2D(ARR_SZ1,ARR_SZ1,20))) == false);	// AllNotEqual method

    v4.Resize(ARR_SZ1);
    v4 = IntM2D(ARR_SZ1,ARR_SZ1,ARR_SZ1);
    CHECK(CountNum(true, v2.Equal(IntM2D(ARR_SZ1,ARR_SZ1,ARR_SZ1))) == 1);			// Equal method
    CHECK(CountNum(true, v2.Equal(v4)) == 1);				// Equal method
    CHECK(CountNum(true, v2.NotEqual(IntM2D(ARR_SZ1,ARR_SZ1,ARR_SZ1))) == (ARR_SZ1 - 1));	// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(v4)) == (ARR_SZ1 - 1));		// NotEqual method

							// MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    ArrayOfIntM2D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v2 = UTL_VOID;
    v1.Resize(10, IntM2D(ARR_SZ1,ARR_SZ1,20));
    CHECK(v1 == IntM2D(ARR_SZ1,ARR_SZ1,20));
    v2.Resize(10, IntM2D(ARR_SZ1,ARR_SZ1,30));
    CHECK(v2 == IntM2D(ARR_SZ1,ARR_SZ1,30));
}

// ***************************************************************************** 

TEST(ArrayOfUnsignedSTests)
{
    ArrayOfUnsignedS v1;					// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    ArrayOfUnsignedS v2(ARR_SZ1);				// initialization constructor, size only
    CHECK(v2.GetSize() == ARR_SZ1);			// GetSize method
    int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
	v2[ii] = ii;					// operator index assignment
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == ii);
    UnsignedS is1 = 32;
    v2 = is1;
    ArrayOfUnsignedS v4(ARR_SZ1, is1);
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == is1);				// operator index read
    ArrayOfUnsignedS v3(ARR_SZ1, 34);			// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == 34);				// operator index read
    is1 = 34;
    v2 = is1;

    CHECK(v2 == v3);					// operator == ArrayOfUnsignedS
    CHECK(v3 == is1);					// operator == UnsignedS

    CHECK((v4 == v2) == false);				// operator == ArrayOfUnsignedS
    CHECK((v4 == is1) == false);			// operator == UnsignedS
    CHECK(v4 != v2);					// operator != ArrayOfUnsignedS
    CHECK(v4 != is1);					// operator != UnsignedS

    v1.Resize(ARR_SZ2);					// Resize method, no initialization
    CHECK(v1.GetSize() == ARR_SZ2);
    v1 = 1;
    v2 = 10;
    v3 = 11;
    v4 = 12;
    ArrayOfUnsignedS v6(ARR_SZ1, 11);
    CHECK((v6 == 10) == false);				// operator == int
    CHECK((v6 == 11) == true);				// operator == int
    CHECK((v6 == 12) == false);				// operator == int
    CHECK((v6 != 10) == true);				// operator != int
    CHECK((v6 != 11) == false);				// operator != int
    CHECK((v6 != 12) == true);				// operator != int
    CHECK((v6 == v2) == false);				// operator == ArrayOfUnsignedS
    CHECK((v6 == v3) == true);				// operator == ArrayOfUnsignedS
    CHECK((v6 == v4) == false);				// operator == ArrayOfUnsignedS
    CHECK((v6 != v2) == true);				// operator != ArrayOfUnsignedS
    CHECK((v6 != v3) == false);				// operator != ArrayOfUnsignedS
    CHECK((v6 != v4) == true);				// operator != ArrayOfUnsignedS
    v1 = 11;
    CHECK((v6 == v1) == false);				// different sizes

    v1.Resize(ARR_SZ1);

    ArrayOfUnsignedS v7 = v3;				// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == 11);
    v3 = 9;
    CHECK(v7 == 11);				// check smart copy
    CHECK(v3 == 9);
    v1 = v6;						// operator = ArrayOfUnsignedS
    CHECK(v1 == v6);
    CHECK(v1 == 11);

    v1.Resize(ARR_SZ2, 0);
    for (ii = 0; ii < ARR_SZ2; ii++)
	v1[ii] = ii;
    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;
    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize() == ARR_SZ1);			// Slice method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == ii + sstart);

    const ArrayOfUnsignedS v8 = v1;
    RArrayOfUnsignedSIter ri1;					// read iterator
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
    RWArrayOfUnsignedSIter wi1;
    for (wi1 = v4.Begin(); !wi1.End(); ++wi1)		// Begin, End, operator ++
	*wi1 = cnt++; 
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v4[ii] == 234 + ii);
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v8[ii] == ii);				// check smart copy

    ArrayOfUnsignedS v9(16);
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
	cnt += (*wi1);
	for (RWArrayOfUnsignedSIter wi2 = wi1; !wi2.End(); ++wi2)
	   cnt += *wi2;
    }
    CHECK(cnt == 1048576);
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1);
	for (RWArrayOfUnsignedSIter wi2 = wi1; !wi2.End(); --wi2)
	   cnt += *wi2;
    }
    CHECK(cnt == 196589);

    v3 = 20;
    CHECK(v2.AnyEqual((sstart + 2)) == true);		// AnyEqual method
    CHECK(v3.AnyEqual((6)) == false);			// AnyEqual method
    CHECK(v2.AnyEqual(ArrayOfUnsignedS(ARR_SZ1, (sstart + 2))) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(ArrayOfUnsignedS(ARR_SZ1, (6))) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual((142)) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual((20)) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(ArrayOfUnsignedS(ARR_SZ1, (142))) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(ArrayOfUnsignedS(ARR_SZ1, (20))) == false);	// AllNotEqual method

    v4.Resize(ARR_SZ1);
    v4 = UnsignedS(ARR_SZ1);
    CHECK(CountNum(true, v2.Equal((ARR_SZ1))) == 1);			// Equal method
    CHECK(CountNum(true, v2.Equal(v4)) == 1);				// Equal method
    CHECK(CountNum(true, v2.NotEqual((ARR_SZ1))) == (ARR_SZ1 - 1));	// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(v4)) == (ARR_SZ1 - 1));		// NotEqual method

							// MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    ArrayOfUnsignedS vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v2 = UTL_VOID;
    v1.Resize(10, (20));
    CHECK(v1 == (20));
    v2.Resize(10, (30));
    CHECK(v2 == (30));
}

// ***************************************************************************** 

TEST(ArrayOfUnsignedMTests)
{
    ArrayOfUnsignedM v1;					// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    ArrayOfUnsignedM v2(ARR_SZ1);				// initialization constructor, size only
    CHECK(v2.GetSize() == ARR_SZ1);			// GetSize method
    int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
	v2[ii] = ii;					// operator index assignment
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == ii);
    UnsignedM is1(32);
    v2 = is1;
    ArrayOfUnsignedM v4(ARR_SZ1, is1);
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == is1);				// operator index read
    ArrayOfUnsignedM v3(ARR_SZ1, 34);			// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == 34);				// operator index read
    is1 = 34;
    v2 = is1;

    CHECK(v2 == v3);					// operator == ArrayOfUnsignedM
    CHECK(v3 == is1);					// operator == UnsignedM

    CHECK((v4 == v2) == false);				// operator == ArrayOfUnsignedM
    CHECK((v4 == is1) == false);			// operator == UnsignedM
    CHECK(v4 != v2);					// operator != ArrayOfUnsignedM
    CHECK(v4 != is1);					// operator != UnsignedM

    v1.Resize(ARR_SZ2);					// Resize method, no initialization
    CHECK(v1.GetSize() == ARR_SZ2);
    v1 = 1;
    v2 = 10;
    v3 = 11;
    v4 = 12;
    ArrayOfUnsignedM v6(ARR_SZ1, 11);
    CHECK((v6 == 10) == false);				// operator == int
    CHECK((v6 == 11) == true);				// operator == int
    CHECK((v6 == 12) == false);				// operator == int
    CHECK((v6 != 10) == true);				// operator != int
    CHECK((v6 != 11) == false);				// operator != int
    CHECK((v6 != 12) == true);				// operator != int
    CHECK((v6 == v2) == false);				// operator == ArrayOfUnsignedM
    CHECK((v6 == v3) == true);				// operator == ArrayOfUnsignedM
    CHECK((v6 == v4) == false);				// operator == ArrayOfUnsignedM
    CHECK((v6 != v2) == true);				// operator != ArrayOfUnsignedM
    CHECK((v6 != v3) == false);				// operator != ArrayOfUnsignedM
    CHECK((v6 != v4) == true);				// operator != ArrayOfUnsignedM
    v1 = 11;
    CHECK((v6 == v1) == false);				// different sizes

    v1.Resize(ARR_SZ1);

    ArrayOfUnsignedM v7 = v3;				// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == 11);
    v3 = 9;
    CHECK(v7 == 11);				// check smart copy
    CHECK(v3 == 9);
    v1 = v6;						// operator = ArrayOfUnsignedM
    CHECK(v1 == v6);
    CHECK(v1 == 11);

    v1.Resize(ARR_SZ2, 0);
    for (ii = 0; ii < ARR_SZ2; ii++)
	v1[ii] = ii;
    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;
    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize() == ARR_SZ1);			// Slice method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == ii + sstart);

    const ArrayOfUnsignedM v8 = v1;
    RArrayOfUnsignedMIter ri1;					// read iterator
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
    RWArrayOfUnsignedMIter wi1;
    for (wi1 = v4.Begin(); !wi1.End(); ++wi1)		// Begin, End, operator ++
	*wi1 = cnt++; 
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v4[ii] == 234 + ii);
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v8[ii] == ii);				// check smart copy

    ArrayOfUnsignedM v9(16);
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
	cnt += (*wi1)[SITE_1];
	for (RWArrayOfUnsignedMIter wi2 = wi1; !wi2.End(); ++wi2)
	   cnt += (*wi2)[SITE_1];
    }
    CHECK(cnt == 1048576);
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1)[SITE_1];
	for (RWArrayOfUnsignedMIter wi2 = wi1; !wi2.End(); --wi2)
	   cnt += (*wi2)[SITE_1];
    }
    CHECK(cnt == 196589);

    v3 = 20;
    CHECK(v2.AnyEqual((sstart + 2)) == true);		// AnyEqual method
    CHECK(v3.AnyEqual((6)) == false);			// AnyEqual method
    CHECK(v2.AnyEqual(ArrayOfUnsignedM(ARR_SZ1, (sstart + 2))) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(ArrayOfUnsignedM(ARR_SZ1, (6))) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual((142)) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual((20)) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(ArrayOfUnsignedM(ARR_SZ1, (142))) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(ArrayOfUnsignedM(ARR_SZ1, (20))) == false);	// AllNotEqual method

    v4.Resize(ARR_SZ1);
    v4 = UnsignedM(ARR_SZ1);
    CHECK(CountNum(true, v2.Equal((ARR_SZ1))) == 1);			// Equal method
    CHECK(CountNum(true, v2.Equal(v4)) == 1);				// Equal method
    CHECK(CountNum(true, v2.NotEqual((ARR_SZ1))) == (ARR_SZ1 - 1));	// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(v4)) == (ARR_SZ1 - 1));		// NotEqual method

							// MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    ArrayOfUnsignedM vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v2 = UTL_VOID;
    v1.Resize(10, (20));
    CHECK(v1 == (20));
    v2.Resize(10, (30));
    CHECK(v2 == (30));
}

// ***************************************************************************** 

TEST(ArrayOfUnsignedS1DTests)
{
    ArrayOfUnsignedS1D v1;					// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    ArrayOfUnsignedS1D v2(ARR_SZ1);				// initialization constructor, size only
    CHECK(v2.GetSize() == ARR_SZ1);			// GetSize method
    int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
	v2[ii] = UnsignedS1D(ARR_SZ1,ii);					// operator index assignment
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == ii);
    UnsignedS1D is1(ARR_SZ1,32);
    v2 = is1;
    ArrayOfUnsignedS1D v4(ARR_SZ1, is1);
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == is1);				// operator index read
    ArrayOfUnsignedS1D v3(ARR_SZ1, UnsignedS1D(ARR_SZ1,34));			// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == 34);				// operator index read
    is1 = 34;
    v2 = is1;

    CHECK(v2 == v3);					// operator == ArrayOfUnsignedS1D
    CHECK(v3 == is1);					// operator == UnsignedS

    CHECK((v4 == v2) == false);				// operator == ArrayOfUnsignedS1D
    CHECK((v4 == is1) == false);			// operator == UnsignedS
    CHECK(v4 != v2);					// operator != ArrayOfUnsignedS1D
    CHECK(v4 != is1);					// operator != UnsignedS

    v1.Resize(ARR_SZ2);					// Resize method, no initialization
    CHECK(v1.GetSize() == ARR_SZ2);
    v1 = UnsignedS1D(ARR_SZ1,1);
    v2 = UnsignedS1D(ARR_SZ1,10);
    v3 = UnsignedS1D(ARR_SZ1,11);
    v4 = UnsignedS1D(ARR_SZ1,12);
    ArrayOfUnsignedS1D v6(ARR_SZ1, UnsignedS1D(ARR_SZ1,11));
    CHECK((v6 == UnsignedS1D(ARR_SZ1,10)) == false);				// operator == int
    CHECK((v6 == UnsignedS1D(ARR_SZ1,11)) == true);				// operator == int
    CHECK((v6 == UnsignedS1D(ARR_SZ1,12)) == false);				// operator == int
    CHECK((v6 != UnsignedS1D(ARR_SZ1,10)) == true);				// operator != int
    CHECK((v6 != UnsignedS1D(ARR_SZ1,11)) == false);				// operator != int
    CHECK((v6 != UnsignedS1D(ARR_SZ1,12)) == true);				// operator != int
    CHECK((v6 == v2) == false);				// operator == ArrayOfUnsignedS1D
    CHECK((v6 == v3) == true);				// operator == ArrayOfUnsignedS1D
    CHECK((v6 == v4) == false);				// operator == ArrayOfUnsignedS1D
    CHECK((v6 != v2) == true);				// operator != ArrayOfUnsignedS1D
    CHECK((v6 != v3) == false);				// operator != ArrayOfUnsignedS1D
    CHECK((v6 != v4) == true);				// operator != ArrayOfUnsignedS1D
    v1 = UnsignedS1D(ARR_SZ1,11);
    CHECK((v6 == v1) == false);				// different sizes

    v1.Resize(ARR_SZ1);

    ArrayOfUnsignedS1D v7 = v3;				// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == UnsignedS1D(ARR_SZ1,11));
    v3 = UnsignedS1D(ARR_SZ1,9);
    CHECK(v7 == UnsignedS1D(ARR_SZ1,11));				// check smart copy
    CHECK(v3 == UnsignedS1D(ARR_SZ1,9));
    v1 = v6;						// operator = ArrayOfUnsignedS1D
    CHECK(v1 == v6);
    CHECK(v1 == UnsignedS1D(ARR_SZ1,11));

    v1.Resize(ARR_SZ2, UnsignedS1D(ARR_SZ1,0));
    for (ii = 0; ii < ARR_SZ2; ii++)
	v1[ii] = UnsignedS1D(ARR_SZ1,ii);
    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;
    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize() == ARR_SZ1);			// Slice method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == UnsignedS1D(ARR_SZ1,ii + sstart));

    const ArrayOfUnsignedS1D v8 = v1;
    RArrayOfUnsignedS1DIter ri1;					// read iterator
    int cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ++ri1)		// Begin, End, operator ++
	CHECK(*ri1 == UnsignedS1D(ARR_SZ1,cnt++));
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); --ri1)		// RBegin, REnd, operator --
	CHECK(*ri1 == UnsignedS1D(ARR_SZ1,cnt--));
    cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ri1 += 4) {	// Begin, End, operator +=
	CHECK(*ri1 == UnsignedS1D(ARR_SZ1,cnt));
	cnt += 4;
    }
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); ri1 -= 4) {	// Begin, End, operator -=
	CHECK(*ri1 == UnsignedS1D(ARR_SZ1,cnt));
	cnt -= 4;
    }

    v4.Resize(ARR_SZ2);
    cnt = 234;
    RWArrayOfUnsignedS1DIter wi1;
    for (wi1 = v4.Begin(); !wi1.End(); ++wi1)		// Begin, End, operator ++
	*wi1 = UnsignedS1D(ARR_SZ1,cnt++);
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v4[ii] == UnsignedS1D(ARR_SZ1,234 + ii));
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v8[ii] == UnsignedS1D(ARR_SZ1,ii));				// check smart copy

    ArrayOfUnsignedS1D v9(16);
    cnt = 1;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	// should make 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768
	*wi1 = UnsignedS1D(ARR_SZ1,cnt); 
	cnt *= 2;
    }
    // cout << "v9 = " << v9 << endl;
							// recursive iterators
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1).GetUnsignedS1D()[0];
	for (RWArrayOfUnsignedS1DIter wi2 = wi1; !wi2.End(); ++wi2)
	   cnt += (*wi2)[0];
    }
    CHECK(cnt == 1048576);
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1).GetUnsignedS1D()[0];
	for (RWArrayOfUnsignedS1DIter wi2 = wi1; !wi2.End(); --wi2)
	   cnt += (*wi2)[0];
    }
    CHECK(cnt == 196589);

    v3 = UnsignedS1D(ARR_SZ1,20);
    CHECK(v2.AnyEqual(UnsignedS1D(ARR_SZ1,sstart + 2)) == true);		// AnyEqual method
    CHECK(v3.AnyEqual(UnsignedS1D(ARR_SZ1,6)) == false);			// AnyEqual method
    CHECK(v2.AnyEqual(ArrayOfUnsignedS1D(ARR_SZ1, UnsignedS1D(ARR_SZ1,sstart + 2))) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(ArrayOfUnsignedS1D(ARR_SZ1, UnsignedS1D(ARR_SZ1,6))) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual(UnsignedS1D(ARR_SZ1,142)) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual(UnsignedS1D(ARR_SZ1,20)) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(ArrayOfUnsignedS1D(ARR_SZ1, UnsignedS1D(ARR_SZ1,142))) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(ArrayOfUnsignedS1D(ARR_SZ1, UnsignedS1D(ARR_SZ1,20))) == false);	// AllNotEqual method

    v4.Resize(ARR_SZ1);
    v4 = UnsignedS1D(ARR_SZ1,ARR_SZ1);
    CHECK(CountNum(true, v2.Equal(UnsignedS1D(ARR_SZ1,ARR_SZ1))) == 1);			// Equal method
    CHECK(CountNum(true, v2.Equal(v4)) == 1);				// Equal method
    CHECK(CountNum(true, v2.NotEqual(UnsignedS1D(ARR_SZ1,ARR_SZ1))) == (ARR_SZ1 - 1));	// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(v4)) == (ARR_SZ1 - 1));		// NotEqual method

							// MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    ArrayOfUnsignedS1D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v2 = UTL_VOID;
    v1.Resize(10, UnsignedS1D(ARR_SZ1,20));
    CHECK(v1 == UnsignedS1D(ARR_SZ1,20));
    v2.Resize(10, UnsignedS1D(ARR_SZ1,30));
    CHECK(v2 == UnsignedS1D(ARR_SZ1,30));
}

// ***************************************************************************** 

TEST(ArrayOfUnsignedS2DTests)
{
    ArrayOfUnsignedS2D v1;					// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    ArrayOfUnsignedS2D v2(ARR_SZ1);				// initialization constructor, size only
    CHECK(v2.GetSize() == ARR_SZ1);			// GetSize method
    int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
	v2[ii] = UnsignedS2D(ARR_SZ1,ARR_SZ1,ii);					// operator index assignment
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == ii);
    UnsignedS2D is1(ARR_SZ1,ARR_SZ1,32);
    v2 = is1;
    ArrayOfUnsignedS2D v4(ARR_SZ1, is1);
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == is1);				// operator index read
    ArrayOfUnsignedS2D v3(ARR_SZ1, UnsignedS2D(ARR_SZ1,ARR_SZ1,34));			// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == 34);				// operator index read
    is1 = 34;
    v2 = is1;

    CHECK(v2 == v3);					// operator == ArrayOfUnsignedS2D
    CHECK(v3 == is1);					// operator == UnsignedS

    CHECK((v4 == v2) == false);				// operator == ArrayOfUnsignedS2D
    CHECK((v4 == is1) == false);			// operator == UnsignedS
    CHECK(v4 != v2);					// operator != ArrayOfUnsignedS2D
    CHECK(v4 != is1);					// operator != UnsignedS

    v1.Resize(ARR_SZ2);					// Resize method, no initialization
    CHECK(v1.GetSize() == ARR_SZ2);
    v1 = UnsignedS2D(ARR_SZ1,ARR_SZ1,1);
    v2 = UnsignedS2D(ARR_SZ1,ARR_SZ1,10);
    v3 = UnsignedS2D(ARR_SZ1,ARR_SZ1,11);
    v4 = UnsignedS2D(ARR_SZ1,ARR_SZ1,12);
    ArrayOfUnsignedS2D v6(ARR_SZ1, UnsignedS2D(ARR_SZ1,ARR_SZ1,11));
    CHECK((v6 == UnsignedS2D(ARR_SZ1,ARR_SZ1,10)) == false);				// operator == int
    CHECK((v6 == UnsignedS2D(ARR_SZ1,ARR_SZ1,11)) == true);				// operator == int
    CHECK((v6 == UnsignedS2D(ARR_SZ1,ARR_SZ1,12)) == false);				// operator == int
    CHECK((v6 != UnsignedS2D(ARR_SZ1,ARR_SZ1,10)) == true);				// operator != int
    CHECK((v6 != UnsignedS2D(ARR_SZ1,ARR_SZ1,11)) == false);				// operator != int
    CHECK((v6 != UnsignedS2D(ARR_SZ1,ARR_SZ1,12)) == true);				// operator != int
    CHECK((v6 == v2) == false);				// operator == ArrayOfUnsignedS2D
    CHECK((v6 == v3) == true);				// operator == ArrayOfUnsignedS2D
    CHECK((v6 == v4) == false);				// operator == ArrayOfUnsignedS2D
    CHECK((v6 != v2) == true);				// operator != ArrayOfUnsignedS2D
    CHECK((v6 != v3) == false);				// operator != ArrayOfUnsignedS2D
    CHECK((v6 != v4) == true);				// operator != ArrayOfUnsignedS2D
    v1 = UnsignedS2D(ARR_SZ1,ARR_SZ1,11);
    CHECK((v6 == v1) == false);				// different sizes

    v1.Resize(ARR_SZ1);

    ArrayOfUnsignedS2D v7 = v3;				// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == UnsignedS2D(ARR_SZ1,ARR_SZ1,11));
    v3 = UnsignedS2D(ARR_SZ1,ARR_SZ1,9);
    CHECK(v7 == UnsignedS2D(ARR_SZ1,ARR_SZ1,11));				// check smart copy
    CHECK(v3 == UnsignedS2D(ARR_SZ1,ARR_SZ1,9));
    v1 = v6;						// operator = ArrayOfUnsignedS2D
    CHECK(v1 == v6);
    CHECK(v1 == UnsignedS2D(ARR_SZ1,ARR_SZ1,11));

    v1.Resize(ARR_SZ2, UnsignedS2D(ARR_SZ1,ARR_SZ1,0));
    for (ii = 0; ii < ARR_SZ2; ii++)
	v1[ii] = UnsignedS2D(ARR_SZ1,ARR_SZ1,ii);
    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;
    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize() == ARR_SZ1);			// Slice method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == UnsignedS2D(ARR_SZ1,ARR_SZ1,ii + sstart));

    const ArrayOfUnsignedS2D v8 = v1;
    RArrayOfUnsignedS2DIter ri1;					// read iterator
    int cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ++ri1)		// Begin, End, operator ++
	CHECK(*ri1 == UnsignedS2D(ARR_SZ1,ARR_SZ1,cnt++));
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); --ri1)		// RBegin, REnd, operator --
	CHECK(*ri1 == UnsignedS2D(ARR_SZ1,ARR_SZ1,cnt--));
    cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ri1 += 4) {	// Begin, End, operator +=
	CHECK(*ri1 == UnsignedS2D(ARR_SZ1,ARR_SZ1,cnt));
	cnt += 4;
    }
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); ri1 -= 4) {	// Begin, End, operator -=
	CHECK(*ri1 == UnsignedS2D(ARR_SZ1,ARR_SZ1,cnt));
	cnt -= 4;
    }

    v4.Resize(ARR_SZ2);
    cnt = 234;
    RWArrayOfUnsignedS2DIter wi1;
    for (wi1 = v4.Begin(); !wi1.End(); ++wi1)		// Begin, End, operator ++
	*wi1 = UnsignedS2D(ARR_SZ1,ARR_SZ1,cnt++);
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v4[ii] == UnsignedS2D(ARR_SZ1,ARR_SZ1,234 + ii));
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v8[ii] == UnsignedS2D(ARR_SZ1,ARR_SZ1,ii));				// check smart copy

    ArrayOfUnsignedS2D v9(16);
    cnt = 1;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	// should make 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768
	*wi1 = UnsignedS2D(ARR_SZ1,ARR_SZ1,cnt); 
	cnt *= 2;
    }
    // cout << "v9 = " << v9 << endl;
							// recursive iterators
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1).GetUnsignedS2D()[0][0];
	for (RWArrayOfUnsignedS2DIter wi2 = wi1; !wi2.End(); ++wi2)
	   cnt += (*wi2)[0][0];
    }
    CHECK(cnt == 1048576);
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1).GetUnsignedS2D()[0][0];
	for (RWArrayOfUnsignedS2DIter wi2 = wi1; !wi2.End(); --wi2)
	   cnt += (*wi2)[0][0];
    }
    CHECK(cnt == 196589);

    v3 = UnsignedS2D(ARR_SZ1,ARR_SZ1,20);
    CHECK(v2.AnyEqual(UnsignedS2D(ARR_SZ1,ARR_SZ1,sstart + 2)) == true);		// AnyEqual method
    CHECK(v3.AnyEqual(UnsignedS2D(ARR_SZ1,ARR_SZ1,6)) == false);			// AnyEqual method
    CHECK(v2.AnyEqual(ArrayOfUnsignedS2D(ARR_SZ1, UnsignedS2D(ARR_SZ1,ARR_SZ1,sstart + 2))) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(ArrayOfUnsignedS2D(ARR_SZ1, UnsignedS2D(ARR_SZ1,ARR_SZ1,6))) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual(UnsignedS2D(ARR_SZ1,ARR_SZ1,142)) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual(UnsignedS2D(ARR_SZ1,ARR_SZ1,20)) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(ArrayOfUnsignedS2D(ARR_SZ1, UnsignedS2D(ARR_SZ1,ARR_SZ1,142))) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(ArrayOfUnsignedS2D(ARR_SZ1, UnsignedS2D(ARR_SZ1,ARR_SZ1,20))) == false);	// AllNotEqual method

    v4.Resize(ARR_SZ1);
    v4 = UnsignedS2D(ARR_SZ1,ARR_SZ1,ARR_SZ1);
    CHECK(CountNum(true, v2.Equal(UnsignedS2D(ARR_SZ1,ARR_SZ1,ARR_SZ1))) == 1);			// Equal method
    CHECK(CountNum(true, v2.Equal(v4)) == 1);				// Equal method
    CHECK(CountNum(true, v2.NotEqual(UnsignedS2D(ARR_SZ1,ARR_SZ1,ARR_SZ1))) == (ARR_SZ1 - 1));	// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(v4)) == (ARR_SZ1 - 1));		// NotEqual method

							// MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    ArrayOfUnsignedS2D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v2 = UTL_VOID;
    v1.Resize(10, UnsignedS2D(ARR_SZ1,ARR_SZ1,20));
    CHECK(v1 == UnsignedS2D(ARR_SZ1,ARR_SZ1,20));
    v2.Resize(10, UnsignedS2D(ARR_SZ1,ARR_SZ1,30));
    CHECK(v2 == UnsignedS2D(ARR_SZ1,ARR_SZ1,30));
}

// ***************************************************************************** 

TEST(ArrayOfUnsignedM1DTests)
{
    ArrayOfUnsignedM1D v1;					// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    ArrayOfUnsignedM1D v2(ARR_SZ1);				// initialization constructor, size only
    CHECK(v2.GetSize() == ARR_SZ1);			// GetSize method
    int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
	v2[ii] = UnsignedM1D(ARR_SZ1,ii);					// operator index assignment
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == ii);
    UnsignedM1D is1(ARR_SZ1,32);
    v2 = is1;
    ArrayOfUnsignedM1D v4(ARR_SZ1, is1);
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == is1);				// operator index read
    ArrayOfUnsignedM1D v3(ARR_SZ1, UnsignedM1D(ARR_SZ1,34));			// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == 34);				// operator index read
    is1 = 34;
    v2 = is1;

    CHECK(v2 == v3);					// operator == ArrayOfUnsignedM1D
    CHECK(v3 == is1);					// operator == UnsignedM

    CHECK((v4 == v2) == false);				// operator == ArrayOfUnsignedM1D
    CHECK((v4 == is1) == false);			// operator == UnsignedM
    CHECK(v4 != v2);					// operator != ArrayOfUnsignedM1D
    CHECK(v4 != is1);					// operator != UnsignedM

    v1.Resize(ARR_SZ2);					// Resize method, no initialization
    CHECK(v1.GetSize() == ARR_SZ2);
    v1 = UnsignedM1D(ARR_SZ1,1);
    v2 = UnsignedM1D(ARR_SZ1,10);
    v3 = UnsignedM1D(ARR_SZ1,11);
    v4 = UnsignedM1D(ARR_SZ1,12);
    ArrayOfUnsignedM1D v6(ARR_SZ1, UnsignedM1D(ARR_SZ1,11));
    CHECK((v6 == UnsignedM1D(ARR_SZ1,10)) == false);				// operator == int
    CHECK((v6 == UnsignedM1D(ARR_SZ1,11)) == true);				// operator == int
    CHECK((v6 == UnsignedM1D(ARR_SZ1,12)) == false);				// operator == int
    CHECK((v6 != UnsignedM1D(ARR_SZ1,10)) == true);				// operator != int
    CHECK((v6 != UnsignedM1D(ARR_SZ1,11)) == false);				// operator != int
    CHECK((v6 != UnsignedM1D(ARR_SZ1,12)) == true);				// operator != int
    CHECK((v6 == v2) == false);				// operator == ArrayOfUnsignedM1D
    CHECK((v6 == v3) == true);				// operator == ArrayOfUnsignedM1D
    CHECK((v6 == v4) == false);				// operator == ArrayOfUnsignedM1D
    CHECK((v6 != v2) == true);				// operator != ArrayOfUnsignedM1D
    CHECK((v6 != v3) == false);				// operator != ArrayOfUnsignedM1D
    CHECK((v6 != v4) == true);				// operator != ArrayOfUnsignedM1D
    v1 = UnsignedM1D(ARR_SZ1,11);
    CHECK((v6 == v1) == false);				// different sizes

    v1.Resize(ARR_SZ1);

    ArrayOfUnsignedM1D v7 = v3;				// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == UnsignedM1D(ARR_SZ1,11));
    v3 = UnsignedM1D(ARR_SZ1,9);
    CHECK(v7 == UnsignedM1D(ARR_SZ1,11));				// check smart copy
    CHECK(v3 == UnsignedM1D(ARR_SZ1,9));
    v1 = v6;						// operator = ArrayOfUnsignedM1D
    CHECK(v1 == v6);
    CHECK(v1 == UnsignedM1D(ARR_SZ1,11));

    v1.Resize(ARR_SZ2, UnsignedM1D(ARR_SZ1,0));
    for (ii = 0; ii < ARR_SZ2; ii++)
	v1[ii] = UnsignedM1D(ARR_SZ1,ii);
    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;
    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize() == ARR_SZ1);			// Slice method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == UnsignedM1D(ARR_SZ1,ii + sstart));

    const ArrayOfUnsignedM1D v8 = v1;
    RArrayOfUnsignedM1DIter ri1;					// read iterator
    int cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ++ri1)		// Begin, End, operator ++
	CHECK(*ri1 == UnsignedM1D(ARR_SZ1,cnt++));
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); --ri1)		// RBegin, REnd, operator --
	CHECK(*ri1 == UnsignedM1D(ARR_SZ1,cnt--));
    cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ri1 += 4) {	// Begin, End, operator +=
	CHECK(*ri1 == UnsignedM1D(ARR_SZ1,cnt));
	cnt += 4;
    }
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); ri1 -= 4) {	// Begin, End, operator -=
	CHECK(*ri1 == UnsignedM1D(ARR_SZ1,cnt));
	cnt -= 4;
    }

    v4.Resize(ARR_SZ2);
    cnt = 234;
    RWArrayOfUnsignedM1DIter wi1;
    for (wi1 = v4.Begin(); !wi1.End(); ++wi1)		// Begin, End, operator ++
	*wi1 = UnsignedM1D(ARR_SZ1,cnt++);
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v4[ii] == UnsignedM1D(ARR_SZ1,234 + ii));
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v8[ii] == UnsignedM1D(ARR_SZ1,ii));				// check smart copy

    ArrayOfUnsignedM1D v9(16);
    cnt = 1;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	// should make 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768
	*wi1 = UnsignedM1D(ARR_SZ1,cnt); 
	cnt *= 2;
    }
    // cout << "v9 = " << v9 << endl;
							// recursive iterators
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1).GetUnsignedM1D()[SITE_1][0];
	for (RWArrayOfUnsignedM1DIter wi2 = wi1; !wi2.End(); ++wi2)
	   cnt += (*wi2)[SITE_1][0];
    }
    CHECK(cnt == 1048576);
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1).GetUnsignedM1D()[SITE_1][0];
	for (RWArrayOfUnsignedM1DIter wi2 = wi1; !wi2.End(); --wi2)
	   cnt += (*wi2)[SITE_1][0];
    }
    CHECK(cnt == 196589);

    v3 = UnsignedM1D(ARR_SZ1,20);
    CHECK(v2.AnyEqual(UnsignedM1D(ARR_SZ1,sstart + 2)) == true);		// AnyEqual method
    CHECK(v3.AnyEqual(UnsignedM1D(ARR_SZ1,6)) == false);			// AnyEqual method
    CHECK(v2.AnyEqual(ArrayOfUnsignedM1D(ARR_SZ1, UnsignedM1D(ARR_SZ1,sstart + 2))) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(ArrayOfUnsignedM1D(ARR_SZ1, UnsignedM1D(ARR_SZ1,6))) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual(UnsignedM1D(ARR_SZ1,142)) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual(UnsignedM1D(ARR_SZ1,20)) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(ArrayOfUnsignedM1D(ARR_SZ1, UnsignedM1D(ARR_SZ1,142))) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(ArrayOfUnsignedM1D(ARR_SZ1, UnsignedM1D(ARR_SZ1,20))) == false);	// AllNotEqual method

    v4.Resize(ARR_SZ1);
    v4 = UnsignedM1D(ARR_SZ1,ARR_SZ1);
    CHECK(CountNum(true, v2.Equal(UnsignedM1D(ARR_SZ1,ARR_SZ1))) == 1);			// Equal method
    CHECK(CountNum(true, v2.Equal(v4)) == 1);				// Equal method
    CHECK(CountNum(true, v2.NotEqual(UnsignedM1D(ARR_SZ1,ARR_SZ1))) == (ARR_SZ1 - 1));	// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(v4)) == (ARR_SZ1 - 1));		// NotEqual method

							// MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    ArrayOfUnsignedM1D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v2 = UTL_VOID;
    v1.Resize(10, UnsignedM1D(ARR_SZ1,20));
    CHECK(v1 == UnsignedM1D(ARR_SZ1,20));
    v2.Resize(10, UnsignedM1D(ARR_SZ1,30));
    CHECK(v2 == UnsignedM1D(ARR_SZ1,30));
}

// ***************************************************************************** 

TEST(ArrayOfUnsignedM2DTests)
{
    ArrayOfUnsignedM2D v1;					// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    ArrayOfUnsignedM2D v2(ARR_SZ1);				// initialization constructor, size only
    CHECK(v2.GetSize() == ARR_SZ1);			// GetSize method
    int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
	v2[ii] = UnsignedM2D(ARR_SZ1,ARR_SZ1,ii);					// operator index assignment
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == ii);
    UnsignedM2D is1(ARR_SZ1,ARR_SZ1,32);
    v2 = is1;
    ArrayOfUnsignedM2D v4(ARR_SZ1, is1);
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == is1);				// operator index read
    ArrayOfUnsignedM2D v3(ARR_SZ1, UnsignedM2D(ARR_SZ1,ARR_SZ1,34));			// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == 34);				// operator index read
    is1 = 34;
    v2 = is1;

    CHECK(v2 == v3);					// operator == ArrayOfUnsignedM2D
    CHECK(v3 == is1);					// operator == UnsignedM

    CHECK((v4 == v2) == false);				// operator == ArrayOfUnsignedM2D
    CHECK((v4 == is1) == false);			// operator == UnsignedM
    CHECK(v4 != v2);					// operator != ArrayOfUnsignedM2D
    CHECK(v4 != is1);					// operator != UnsignedM

    v1.Resize(ARR_SZ2);					// Resize method, no initialization
    CHECK(v1.GetSize() == ARR_SZ2);
    v1 = UnsignedM2D(ARR_SZ1,ARR_SZ1,1);
    v2 = UnsignedM2D(ARR_SZ1,ARR_SZ1,10);
    v3 = UnsignedM2D(ARR_SZ1,ARR_SZ1,11);
    v4 = UnsignedM2D(ARR_SZ1,ARR_SZ1,12);
    ArrayOfUnsignedM2D v6(ARR_SZ1, UnsignedM2D(ARR_SZ1,ARR_SZ1,11));
    CHECK((v6 == UnsignedM2D(ARR_SZ1,ARR_SZ1,10)) == false);				// operator == int
    CHECK((v6 == UnsignedM2D(ARR_SZ1,ARR_SZ1,11)) == true);				// operator == int
    CHECK((v6 == UnsignedM2D(ARR_SZ1,ARR_SZ1,12)) == false);				// operator == int
    CHECK((v6 != UnsignedM2D(ARR_SZ1,ARR_SZ1,10)) == true);				// operator != int
    CHECK((v6 != UnsignedM2D(ARR_SZ1,ARR_SZ1,11)) == false);				// operator != int
    CHECK((v6 != UnsignedM2D(ARR_SZ1,ARR_SZ1,12)) == true);				// operator != int
    CHECK((v6 == v2) == false);				// operator == ArrayOfUnsignedM2D
    CHECK((v6 == v3) == true);				// operator == ArrayOfUnsignedM2D
    CHECK((v6 == v4) == false);				// operator == ArrayOfUnsignedM2D
    CHECK((v6 != v2) == true);				// operator != ArrayOfUnsignedM2D
    CHECK((v6 != v3) == false);				// operator != ArrayOfUnsignedM2D
    CHECK((v6 != v4) == true);				// operator != ArrayOfUnsignedM2D
    v1 = UnsignedM2D(ARR_SZ1,ARR_SZ1,11);
    CHECK((v6 == v1) == false);				// different sizes

    v1.Resize(ARR_SZ1);

    ArrayOfUnsignedM2D v7 = v3;				// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == UnsignedM2D(ARR_SZ1,ARR_SZ1,11));
    v3 = UnsignedM2D(ARR_SZ1,ARR_SZ1,9);
    CHECK(v7 == UnsignedM2D(ARR_SZ1,ARR_SZ1,11));				// check smart copy
    CHECK(v3 == UnsignedM2D(ARR_SZ1,ARR_SZ1,9));
    v1 = v6;						// operator = ArrayOfUnsignedM2D
    CHECK(v1 == v6);
    CHECK(v1 == UnsignedM2D(ARR_SZ1,ARR_SZ1,11));

    v1.Resize(ARR_SZ2, UnsignedM2D(ARR_SZ1,ARR_SZ1,0));
    for (ii = 0; ii < ARR_SZ2; ii++)
	v1[ii] = UnsignedM2D(ARR_SZ1,ARR_SZ1,ii);
    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;
    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize() == ARR_SZ1);			// Slice method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == UnsignedM2D(ARR_SZ1,ARR_SZ1,ii + sstart));

    const ArrayOfUnsignedM2D v8 = v1;
    RArrayOfUnsignedM2DIter ri1;					// read iterator
    int cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ++ri1)		// Begin, End, operator ++
	CHECK(*ri1 == UnsignedM2D(ARR_SZ1,ARR_SZ1,cnt++));
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); --ri1)		// RBegin, REnd, operator --
	CHECK(*ri1 == UnsignedM2D(ARR_SZ1,ARR_SZ1,cnt--));
    cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ri1 += 4) {	// Begin, End, operator +=
	CHECK(*ri1 == UnsignedM2D(ARR_SZ1,ARR_SZ1,cnt));
	cnt += 4;
    }
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); ri1 -= 4) {	// Begin, End, operator -=
	CHECK(*ri1 == UnsignedM2D(ARR_SZ1,ARR_SZ1,cnt));
	cnt -= 4;
    }

    v4.Resize(ARR_SZ2);
    cnt = 234;
    RWArrayOfUnsignedM2DIter wi1;
    for (wi1 = v4.Begin(); !wi1.End(); ++wi1)		// Begin, End, operator ++
	*wi1 = UnsignedM2D(ARR_SZ1,ARR_SZ1,cnt++);
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v4[ii] == UnsignedM2D(ARR_SZ1,ARR_SZ1,234 + ii));
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v8[ii] == UnsignedM2D(ARR_SZ1,ARR_SZ1,ii));				// check smart copy

    ArrayOfUnsignedM2D v9(16);
    cnt = 1;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	// should make 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768
	*wi1 = UnsignedM2D(ARR_SZ1,ARR_SZ1,cnt); 
	cnt *= 2;
    }
    // cout << "v9 = " << v9 << endl;
							// recursive iterators
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1).GetUnsignedM2D()[SITE_1][0][0];
	for (RWArrayOfUnsignedM2DIter wi2 = wi1; !wi2.End(); ++wi2)
	   cnt += (*wi2)[SITE_1][0][0];
    }
    CHECK(cnt == 1048576);
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1).GetUnsignedM2D()[SITE_1][0][0];
	for (RWArrayOfUnsignedM2DIter wi2 = wi1; !wi2.End(); --wi2)
	   cnt += (*wi2)[SITE_1][0][0];
    }
    CHECK(cnt == 196589);

    v3 = UnsignedM2D(ARR_SZ1,ARR_SZ1,20);
    CHECK(v2.AnyEqual(UnsignedM2D(ARR_SZ1,ARR_SZ1,sstart + 2)) == true);		// AnyEqual method
    CHECK(v3.AnyEqual(UnsignedM2D(ARR_SZ1,ARR_SZ1,6)) == false);			// AnyEqual method
    CHECK(v2.AnyEqual(ArrayOfUnsignedM2D(ARR_SZ1, UnsignedM2D(ARR_SZ1,ARR_SZ1,sstart + 2))) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(ArrayOfUnsignedM2D(ARR_SZ1, UnsignedM2D(ARR_SZ1,ARR_SZ1,6))) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual(UnsignedM2D(ARR_SZ1,ARR_SZ1,142)) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual(UnsignedM2D(ARR_SZ1,ARR_SZ1,20)) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(ArrayOfUnsignedM2D(ARR_SZ1, UnsignedM2D(ARR_SZ1,ARR_SZ1,142))) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(ArrayOfUnsignedM2D(ARR_SZ1, UnsignedM2D(ARR_SZ1,ARR_SZ1,20))) == false);	// AllNotEqual method

    v4.Resize(ARR_SZ1);
    v4 = UnsignedM2D(ARR_SZ1,ARR_SZ1,ARR_SZ1);
    CHECK(CountNum(true, v2.Equal(UnsignedM2D(ARR_SZ1,ARR_SZ1,ARR_SZ1))) == 1);			// Equal method
    CHECK(CountNum(true, v2.Equal(v4)) == 1);				// Equal method
    CHECK(CountNum(true, v2.NotEqual(UnsignedM2D(ARR_SZ1,ARR_SZ1,ARR_SZ1))) == (ARR_SZ1 - 1));	// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(v4)) == (ARR_SZ1 - 1));		// NotEqual method

							// MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    ArrayOfUnsignedM2D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v2 = UTL_VOID;
    v1.Resize(10, UnsignedM2D(ARR_SZ1,ARR_SZ1,20));
    CHECK(v1 == UnsignedM2D(ARR_SZ1,ARR_SZ1,20));
    v2.Resize(10, UnsignedM2D(ARR_SZ1,ARR_SZ1,30));
    CHECK(v2 == UnsignedM2D(ARR_SZ1,ARR_SZ1,30));
}

// ***************************************************************************** 

TEST(ArrayOfFloatSTests)
{
    ArrayOfFloatS v1;					// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    ArrayOfFloatS v2(ARR_SZ1);				// initialization constructor, size only
    CHECK(v2.GetSize() == ARR_SZ1);			// GetSize method
    int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
	v2[ii] = ii;					// operator index assignment
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == ii);
    FloatS is1 = 32;
    v2 = is1;
    ArrayOfFloatS v4(ARR_SZ1, is1);
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == is1);				// operator index read
    ArrayOfFloatS v3(ARR_SZ1, 34);			// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == 34);				// operator index read
    is1 = 34;
    v2 = is1;

    CHECK(v2 == v3);					// operator == ArrayOfFloatS
    CHECK(v3 == is1);					// operator == FloatS

    CHECK((v4 == v2) == false);				// operator == ArrayOfFloatS
    CHECK((v4 == is1) == false);			// operator == FloatS
    CHECK(v4 != v2);					// operator != ArrayOfFloatS
    CHECK(v4 != is1);					// operator != FloatS

    v1.Resize(ARR_SZ2);					// Resize method, no initialization
    CHECK(v1.GetSize() == ARR_SZ2);
    v1 = 1;
    v2 = 10;
    v3 = 11;
    v4 = 12;
    ArrayOfFloatS v6(ARR_SZ1, 11);
    CHECK((v6 == 10) == false);				// operator == int
    CHECK((v6 == 11) == true);				// operator == int
    CHECK((v6 == 12) == false);				// operator == int
    CHECK((v6 != 10) == true);				// operator != int
    CHECK((v6 != 11) == false);				// operator != int
    CHECK((v6 != 12) == true);				// operator != int
    CHECK((v6 == v2) == false);				// operator == ArrayOfFloatS
    CHECK((v6 == v3) == true);				// operator == ArrayOfFloatS
    CHECK((v6 == v4) == false);				// operator == ArrayOfFloatS
    CHECK((v6 != v2) == true);				// operator != ArrayOfFloatS
    CHECK((v6 != v3) == false);				// operator != ArrayOfFloatS
    CHECK((v6 != v4) == true);				// operator != ArrayOfFloatS
    v1 = 11;
    CHECK((v6 == v1) == false);				// different sizes

    v1.Resize(ARR_SZ1);

    ArrayOfFloatS v7 = v3;				// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == 11);
    v3 = 9;
    CHECK(v7 == 11);				// check smart copy
    CHECK(v3 == 9);
    v1 = v6;						// operator = ArrayOfFloatS
    CHECK(v1 == v6);
    CHECK(v1 == 11);

    v1.Resize(ARR_SZ2, 0);
    for (ii = 0; ii < ARR_SZ2; ii++)
	v1[ii] = ii;
    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;
    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize() == ARR_SZ1);			// Slice method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == ii + sstart);

    const ArrayOfFloatS v8 = v1;
    RArrayOfFloatSIter ri1;					// read iterator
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
    RWArrayOfFloatSIter wi1;
    for (wi1 = v4.Begin(); !wi1.End(); ++wi1)		// Begin, End, operator ++
	*wi1 = cnt++; 
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v4[ii] == 234 + ii);
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v8[ii] == ii);				// check smart copy

    ArrayOfFloatS v9(16);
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
	cnt += int(*wi1);
	for (RWArrayOfFloatSIter wi2 = wi1; !wi2.End(); ++wi2)
	   cnt += int(*wi2);
    }
    CHECK(cnt == 1048576);
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += int(*wi1);
	for (RWArrayOfFloatSIter wi2 = wi1; !wi2.End(); --wi2)
	   cnt += int(*wi2);
    }
    CHECK(cnt == 196589);

    v3 = 20;
    CHECK(v2.AnyEqual((sstart + 2)) == true);		// AnyEqual method
    CHECK(v3.AnyEqual((6)) == false);			// AnyEqual method
    CHECK(v2.AnyEqual(ArrayOfFloatS(ARR_SZ1, (sstart + 2))) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(ArrayOfFloatS(ARR_SZ1, (6))) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual((142)) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual((20)) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(ArrayOfFloatS(ARR_SZ1, (142))) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(ArrayOfFloatS(ARR_SZ1, (20))) == false);	// AllNotEqual method

    v4.Resize(ARR_SZ1);
    v4 = FloatS(ARR_SZ1);
    CHECK(CountNum(true, v2.Equal((ARR_SZ1))) == 1);			// Equal method
    CHECK(CountNum(true, v2.Equal(v4)) == 1);				// Equal method
    CHECK(CountNum(true, v2.NotEqual((ARR_SZ1))) == (ARR_SZ1 - 1));	// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(v4)) == (ARR_SZ1 - 1));		// NotEqual method

							// MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    ArrayOfFloatS vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v2 = UTL_VOID;
    v1.Resize(10, (20));
    CHECK(v1 == (20));
    v2.Resize(10, (30));
    CHECK(v2 == (30));
}

// ***************************************************************************** 

TEST(ArrayOfFloatMTests)
{
    ArrayOfFloatM v1;					// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    ArrayOfFloatM v2(ARR_SZ1);				// initialization constructor, size only
    CHECK(v2.GetSize() == ARR_SZ1);			// GetSize method
    int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
	v2[ii] = ii;					// operator index assignment
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == ii);
    FloatM is1(32);
    v2 = is1;
    ArrayOfFloatM v4(ARR_SZ1, is1);
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == is1);				// operator index read
    ArrayOfFloatM v3(ARR_SZ1, 34);			// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == 34);				// operator index read
    is1 = 34;
    v2 = is1;

    CHECK(v2 == v3);					// operator == ArrayOfFloatM
    CHECK(v3 == is1);					// operator == FloatM

    CHECK((v4 == v2) == false);				// operator == ArrayOfFloatM
    CHECK((v4 == is1) == false);			// operator == FloatM
    CHECK(v4 != v2);					// operator != ArrayOfFloatM
    CHECK(v4 != is1);					// operator != FloatM

    v1.Resize(ARR_SZ2);					// Resize method, no initialization
    CHECK(v1.GetSize() == ARR_SZ2);
    v1 = 1;
    v2 = 10;
    v3 = 11;
    v4 = 12;
    ArrayOfFloatM v6(ARR_SZ1, 11);
    CHECK((v6 == 10) == false);				// operator == int
    CHECK((v6 == 11) == true);				// operator == int
    CHECK((v6 == 12) == false);				// operator == int
    CHECK((v6 != 10) == true);				// operator != int
    CHECK((v6 != 11) == false);				// operator != int
    CHECK((v6 != 12) == true);				// operator != int
    CHECK((v6 == v2) == false);				// operator == ArrayOfFloatM
    CHECK((v6 == v3) == true);				// operator == ArrayOfFloatM
    CHECK((v6 == v4) == false);				// operator == ArrayOfFloatM
    CHECK((v6 != v2) == true);				// operator != ArrayOfFloatM
    CHECK((v6 != v3) == false);				// operator != ArrayOfFloatM
    CHECK((v6 != v4) == true);				// operator != ArrayOfFloatM
    v1 = 11;
    CHECK((v6 == v1) == false);				// different sizes

    v1.Resize(ARR_SZ1);

    ArrayOfFloatM v7 = v3;				// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == 11);
    v3 = 9;
    CHECK(v7 == 11);				// check smart copy
    CHECK(v3 == 9);
    v1 = v6;						// operator = ArrayOfFloatM
    CHECK(v1 == v6);
    CHECK(v1 == 11);

    v1.Resize(ARR_SZ2, 0);
    for (ii = 0; ii < ARR_SZ2; ii++)
	v1[ii] = ii;
    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;
    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize() == ARR_SZ1);			// Slice method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == ii + sstart);

    const ArrayOfFloatM v8 = v1;
    RArrayOfFloatMIter ri1;					// read iterator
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
    RWArrayOfFloatMIter wi1;
    for (wi1 = v4.Begin(); !wi1.End(); ++wi1)		// Begin, End, operator ++
	*wi1 = cnt++; 
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v4[ii] == 234 + ii);
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v8[ii] == ii);				// check smart copy

    ArrayOfFloatM v9(16);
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
	cnt += int((*wi1)[SITE_1]);
	for (RWArrayOfFloatMIter wi2 = wi1; !wi2.End(); ++wi2)
	   cnt += int((*wi2)[SITE_1]);
    }
    CHECK(cnt == 1048576);
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += int((*wi1)[SITE_1]);
	for (RWArrayOfFloatMIter wi2 = wi1; !wi2.End(); --wi2)
	   cnt += int((*wi2)[SITE_1]);
    }
    CHECK(cnt == 196589);

    v3 = 20;
    CHECK(v2.AnyEqual((sstart + 2)) == true);		// AnyEqual method
    CHECK(v3.AnyEqual((6)) == false);			// AnyEqual method
    CHECK(v2.AnyEqual(ArrayOfFloatM(ARR_SZ1, (sstart + 2))) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(ArrayOfFloatM(ARR_SZ1, (6))) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual((142)) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual((20)) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(ArrayOfFloatM(ARR_SZ1, (142))) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(ArrayOfFloatM(ARR_SZ1, (20))) == false);	// AllNotEqual method

    v4.Resize(ARR_SZ1);
    v4 = FloatM(ARR_SZ1);
    CHECK(CountNum(true, v2.Equal((ARR_SZ1))) == 1);			// Equal method
    CHECK(CountNum(true, v2.Equal(v4)) == 1);				// Equal method
    CHECK(CountNum(true, v2.NotEqual((ARR_SZ1))) == (ARR_SZ1 - 1));	// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(v4)) == (ARR_SZ1 - 1));		// NotEqual method

							// MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    ArrayOfFloatM vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v2 = UTL_VOID;
    v1.Resize(10, (20));
    CHECK(v1 == (20));
    v2.Resize(10, (30));
    CHECK(v2 == (30));
}
// ***************************************************************************** 

TEST(ArrayOfFloatS1DTests)
{
    ArrayOfFloatS1D v1;					// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    ArrayOfFloatS1D v2(ARR_SZ1);				// initialization constructor, size only
    CHECK(v2.GetSize() == ARR_SZ1);			// GetSize method
    int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
	v2[ii] = FloatS1D(ARR_SZ1,ii);					// operator index assignment
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == ii);
    FloatS1D is1(ARR_SZ1,32);
    v2 = is1;
    ArrayOfFloatS1D v4(ARR_SZ1, is1);
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == is1);				// operator index read
    ArrayOfFloatS1D v3(ARR_SZ1, FloatS1D(ARR_SZ1,34));			// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == 34);				// operator index read
    is1 = 34;
    v2 = is1;

    CHECK(v2 == v3);					// operator == ArrayOfFloatS1D
    CHECK(v3 == is1);					// operator == FloatS

    CHECK((v4 == v2) == false);				// operator == ArrayOfFloatS1D
    CHECK((v4 == is1) == false);			// operator == FloatS
    CHECK(v4 != v2);					// operator != ArrayOfFloatS1D
    CHECK(v4 != is1);					// operator != FloatS

    v1.Resize(ARR_SZ2);					// Resize method, no initialization
    CHECK(v1.GetSize() == ARR_SZ2);
    v1 = FloatS1D(ARR_SZ1,1);
    v2 = FloatS1D(ARR_SZ1,10);
    v3 = FloatS1D(ARR_SZ1,11);
    v4 = FloatS1D(ARR_SZ1,12);
    ArrayOfFloatS1D v6(ARR_SZ1, FloatS1D(ARR_SZ1,11));
    CHECK((v6 == FloatS1D(ARR_SZ1,10)) == false);				// operator == int
    CHECK((v6 == FloatS1D(ARR_SZ1,11)) == true);				// operator == int
    CHECK((v6 == FloatS1D(ARR_SZ1,12)) == false);				// operator == int
    CHECK((v6 != FloatS1D(ARR_SZ1,10)) == true);				// operator != int
    CHECK((v6 != FloatS1D(ARR_SZ1,11)) == false);				// operator != int
    CHECK((v6 != FloatS1D(ARR_SZ1,12)) == true);				// operator != int
    CHECK((v6 == v2) == false);				// operator == ArrayOfFloatS1D
    CHECK((v6 == v3) == true);				// operator == ArrayOfFloatS1D
    CHECK((v6 == v4) == false);				// operator == ArrayOfFloatS1D
    CHECK((v6 != v2) == true);				// operator != ArrayOfFloatS1D
    CHECK((v6 != v3) == false);				// operator != ArrayOfFloatS1D
    CHECK((v6 != v4) == true);				// operator != ArrayOfFloatS1D
    v1 = FloatS1D(ARR_SZ1,11);
    CHECK((v6 == v1) == false);				// different sizes

    v1.Resize(ARR_SZ1);

    ArrayOfFloatS1D v7 = v3;				// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == FloatS1D(ARR_SZ1,11));
    v3 = FloatS1D(ARR_SZ1,9);
    CHECK(v7 == FloatS1D(ARR_SZ1,11));				// check smart copy
    CHECK(v3 == FloatS1D(ARR_SZ1,9));
    v1 = v6;						// operator = ArrayOfFloatS1D
    CHECK(v1 == v6);
    CHECK(v1 == FloatS1D(ARR_SZ1,11));

    v1.Resize(ARR_SZ2, FloatS1D(ARR_SZ1,0));
    for (ii = 0; ii < ARR_SZ2; ii++)
	v1[ii] = FloatS1D(ARR_SZ1,ii);
    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;
    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize() == ARR_SZ1);			// Slice method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == FloatS1D(ARR_SZ1,ii + sstart));

    const ArrayOfFloatS1D v8 = v1;
    RArrayOfFloatS1DIter ri1;					// read iterator
    double cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ++ri1)		// Begin, End, operator ++
	CHECK(*ri1 == FloatS1D(ARR_SZ1,cnt++));
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); --ri1)		// RBegin, REnd, operator --
	CHECK(*ri1 == FloatS1D(ARR_SZ1,cnt--));
    cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ri1 += 4) {	// Begin, End, operator +=
	CHECK(*ri1 == FloatS1D(ARR_SZ1,cnt));
	cnt += 4;
    }
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); ri1 -= 4) {	// Begin, End, operator -=
	CHECK(*ri1 == FloatS1D(ARR_SZ1,cnt));
	cnt -= 4;
    }

    v4.Resize(ARR_SZ2);
    cnt = 234;
    RWArrayOfFloatS1DIter wi1;
    for (wi1 = v4.Begin(); !wi1.End(); ++wi1)		// Begin, End, operator ++
	*wi1 = FloatS1D(ARR_SZ1,cnt++);
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v4[ii] == FloatS1D(ARR_SZ1,234 + ii));
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v8[ii] == FloatS1D(ARR_SZ1,ii));				// check smart copy

    ArrayOfFloatS1D v9(16);
    cnt = 1;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	// should make 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768
	*wi1 = FloatS1D(ARR_SZ1,cnt); 
	cnt *= 2;
    }
    // cout << "v9 = " << v9 << endl;
							// recursive iterators
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1).GetFloatS1D()[0];
	for (RWArrayOfFloatS1DIter wi2 = wi1; !wi2.End(); ++wi2)
	   cnt += (*wi2)[0];
    }
    CHECK(cnt == 1048576);
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1).GetFloatS1D()[0];
	for (RWArrayOfFloatS1DIter wi2 = wi1; !wi2.End(); --wi2)
	   cnt += (*wi2)[0];
    }
    CHECK(cnt == 196589);

    v3 = FloatS1D(ARR_SZ1,20);
    CHECK(v2.AnyEqual(FloatS1D(ARR_SZ1,sstart + 2)) == true);		// AnyEqual method
    CHECK(v3.AnyEqual(FloatS1D(ARR_SZ1,6)) == false);			// AnyEqual method
    CHECK(v2.AnyEqual(ArrayOfFloatS1D(ARR_SZ1, FloatS1D(ARR_SZ1,sstart + 2))) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(ArrayOfFloatS1D(ARR_SZ1, FloatS1D(ARR_SZ1,6))) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual(FloatS1D(ARR_SZ1,142)) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual(FloatS1D(ARR_SZ1,20)) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(ArrayOfFloatS1D(ARR_SZ1, FloatS1D(ARR_SZ1,142))) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(ArrayOfFloatS1D(ARR_SZ1, FloatS1D(ARR_SZ1,20))) == false);	// AllNotEqual method

    v4.Resize(ARR_SZ1);
    v4 = FloatS1D(ARR_SZ1,ARR_SZ1);
    CHECK(CountNum(true, v2.Equal(FloatS1D(ARR_SZ1,ARR_SZ1))) == 1);			// Equal method
    CHECK(CountNum(true, v2.Equal(v4)) == 1);				// Equal method
    CHECK(CountNum(true, v2.NotEqual(FloatS1D(ARR_SZ1,ARR_SZ1))) == (ARR_SZ1 - 1));	// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(v4)) == (ARR_SZ1 - 1));		// NotEqual method

							// MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    ArrayOfFloatS1D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v2 = UTL_VOID;
    v1.Resize(10, FloatS1D(ARR_SZ1,20));
    CHECK(v1 == FloatS1D(ARR_SZ1,20));
    v2.Resize(10, FloatS1D(ARR_SZ1,30));
    CHECK(v2 == FloatS1D(ARR_SZ1,30));
}

// ***************************************************************************** 

TEST(ArrayOfFloatS2DTests)
{
    ArrayOfFloatS2D v1;					// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    ArrayOfFloatS2D v2(ARR_SZ1);				// initialization constructor, size only
    CHECK(v2.GetSize() == ARR_SZ1);			// GetSize method
    int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
	v2[ii] = FloatS2D(ARR_SZ1,ARR_SZ1,ii);					// operator index assignment
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == ii);
    FloatS2D is1(ARR_SZ1,ARR_SZ1,32);
    v2 = is1;
    ArrayOfFloatS2D v4(ARR_SZ1, is1);
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == is1);				// operator index read
    ArrayOfFloatS2D v3(ARR_SZ1, FloatS2D(ARR_SZ1,ARR_SZ1,34));			// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == 34);				// operator index read
    is1 = 34;
    v2 = is1;

    CHECK(v2 == v3);					// operator == ArrayOfFloatS2D
    CHECK(v3 == is1);					// operator == FloatS

    CHECK((v4 == v2) == false);				// operator == ArrayOfFloatS2D
    CHECK((v4 == is1) == false);			// operator == FloatS
    CHECK(v4 != v2);					// operator != ArrayOfFloatS2D
    CHECK(v4 != is1);					// operator != FloatS

    v1.Resize(ARR_SZ2);					// Resize method, no initialization
    CHECK(v1.GetSize() == ARR_SZ2);
    v1 = FloatS2D(ARR_SZ1,ARR_SZ1,1);
    v2 = FloatS2D(ARR_SZ1,ARR_SZ1,10);
    v3 = FloatS2D(ARR_SZ1,ARR_SZ1,11);
    v4 = FloatS2D(ARR_SZ1,ARR_SZ1,12);
    ArrayOfFloatS2D v6(ARR_SZ1, FloatS2D(ARR_SZ1,ARR_SZ1,11));
    CHECK((v6 == FloatS2D(ARR_SZ1,ARR_SZ1,10)) == false);				// operator == int
    CHECK((v6 == FloatS2D(ARR_SZ1,ARR_SZ1,11)) == true);				// operator == int
    CHECK((v6 == FloatS2D(ARR_SZ1,ARR_SZ1,12)) == false);				// operator == int
    CHECK((v6 != FloatS2D(ARR_SZ1,ARR_SZ1,10)) == true);				// operator != int
    CHECK((v6 != FloatS2D(ARR_SZ1,ARR_SZ1,11)) == false);				// operator != int
    CHECK((v6 != FloatS2D(ARR_SZ1,ARR_SZ1,12)) == true);				// operator != int
    CHECK((v6 == v2) == false);				// operator == ArrayOfFloatS2D
    CHECK((v6 == v3) == true);				// operator == ArrayOfFloatS2D
    CHECK((v6 == v4) == false);				// operator == ArrayOfFloatS2D
    CHECK((v6 != v2) == true);				// operator != ArrayOfFloatS2D
    CHECK((v6 != v3) == false);				// operator != ArrayOfFloatS2D
    CHECK((v6 != v4) == true);				// operator != ArrayOfFloatS2D
    v1 = FloatS2D(ARR_SZ1,ARR_SZ1,11);
    CHECK((v6 == v1) == false);				// different sizes

    v1.Resize(ARR_SZ1);

    ArrayOfFloatS2D v7 = v3;				// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == FloatS2D(ARR_SZ1,ARR_SZ1,11));
    v3 = FloatS2D(ARR_SZ1,ARR_SZ1,9);
    CHECK(v7 == FloatS2D(ARR_SZ1,ARR_SZ1,11));				// check smart copy
    CHECK(v3 == FloatS2D(ARR_SZ1,ARR_SZ1,9));
    v1 = v6;						// operator = ArrayOfFloatS2D
    CHECK(v1 == v6);
    CHECK(v1 == FloatS2D(ARR_SZ1,ARR_SZ1,11));

    v1.Resize(ARR_SZ2, FloatS2D(ARR_SZ1,ARR_SZ1,0));
    for (ii = 0; ii < ARR_SZ2; ii++)
	v1[ii] = FloatS2D(ARR_SZ1,ARR_SZ1,ii);
    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;
    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize() == ARR_SZ1);			// Slice method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == FloatS2D(ARR_SZ1,ARR_SZ1,ii + sstart));

    const ArrayOfFloatS2D v8 = v1;
    RArrayOfFloatS2DIter ri1;					// read iterator
    double cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ++ri1)		// Begin, End, operator ++
	CHECK(*ri1 == FloatS2D(ARR_SZ1,ARR_SZ1,cnt++));
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); --ri1)		// RBegin, REnd, operator --
	CHECK(*ri1 == FloatS2D(ARR_SZ1,ARR_SZ1,cnt--));
    cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ri1 += 4) {	// Begin, End, operator +=
	CHECK(*ri1 == FloatS2D(ARR_SZ1,ARR_SZ1,cnt));
	cnt += 4;
    }
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); ri1 -= 4) {	// Begin, End, operator -=
	CHECK(*ri1 == FloatS2D(ARR_SZ1,ARR_SZ1,cnt));
	cnt -= 4;
    }

    v4.Resize(ARR_SZ2);
    cnt = 234;
    RWArrayOfFloatS2DIter wi1;
    for (wi1 = v4.Begin(); !wi1.End(); ++wi1)		// Begin, End, operator ++
	*wi1 = FloatS2D(ARR_SZ1,ARR_SZ1,cnt++);
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v4[ii] == FloatS2D(ARR_SZ1,ARR_SZ1,234 + ii));
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v8[ii] == FloatS2D(ARR_SZ1,ARR_SZ1,ii));				// check smart copy

    ArrayOfFloatS2D v9(16);
    cnt = 1;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	// should make 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768
	*wi1 = FloatS2D(ARR_SZ1,ARR_SZ1,cnt); 
	cnt *= 2;
    }
    // cout << "v9 = " << v9 << endl;
							// recursive iterators
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1).GetFloatS2D()[0][0];
	for (RWArrayOfFloatS2DIter wi2 = wi1; !wi2.End(); ++wi2)
	   cnt += (*wi2)[0][0];
    }
    CHECK(cnt == 1048576);
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1).GetFloatS2D()[0][0];
	for (RWArrayOfFloatS2DIter wi2 = wi1; !wi2.End(); --wi2)
	   cnt += (*wi2)[0][0];
    }
    CHECK(cnt == 196589);

    v3 = FloatS2D(ARR_SZ1,ARR_SZ1,20);
    CHECK(v2.AnyEqual(FloatS2D(ARR_SZ1,ARR_SZ1,sstart + 2)) == true);		// AnyEqual method
    CHECK(v3.AnyEqual(FloatS2D(ARR_SZ1,ARR_SZ1,6)) == false);			// AnyEqual method
    CHECK(v2.AnyEqual(ArrayOfFloatS2D(ARR_SZ1, FloatS2D(ARR_SZ1,ARR_SZ1,sstart + 2))) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(ArrayOfFloatS2D(ARR_SZ1, FloatS2D(ARR_SZ1,ARR_SZ1,6))) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual(FloatS2D(ARR_SZ1,ARR_SZ1,142)) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual(FloatS2D(ARR_SZ1,ARR_SZ1,20)) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(ArrayOfFloatS2D(ARR_SZ1, FloatS2D(ARR_SZ1,ARR_SZ1,142))) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(ArrayOfFloatS2D(ARR_SZ1, FloatS2D(ARR_SZ1,ARR_SZ1,20))) == false);	// AllNotEqual method

    v4.Resize(ARR_SZ1);
    v4 = FloatS2D(ARR_SZ1,ARR_SZ1,ARR_SZ1);
    CHECK(CountNum(true, v2.Equal(FloatS2D(ARR_SZ1,ARR_SZ1,ARR_SZ1))) == 1);			// Equal method
    CHECK(CountNum(true, v2.Equal(v4)) == 1);				// Equal method
    CHECK(CountNum(true, v2.NotEqual(FloatS2D(ARR_SZ1,ARR_SZ1,ARR_SZ1))) == (ARR_SZ1 - 1));	// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(v4)) == (ARR_SZ1 - 1));		// NotEqual method

							// MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    ArrayOfFloatS2D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v2 = UTL_VOID;
    v1.Resize(10, FloatS2D(ARR_SZ1,ARR_SZ1,20));
    CHECK(v1 == FloatS2D(ARR_SZ1,ARR_SZ1,20));
    v2.Resize(10, FloatS2D(ARR_SZ1,ARR_SZ1,30));
    CHECK(v2 == FloatS2D(ARR_SZ1,ARR_SZ1,30));
}

// ***************************************************************************** 

TEST(ArrayOfFloatM1DTests)
{
    ArrayOfFloatM1D v1;					// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    ArrayOfFloatM1D v2(ARR_SZ1);				// initialization constructor, size only
    CHECK(v2.GetSize() == ARR_SZ1);			// GetSize method
    int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
	v2[ii] = FloatM1D(ARR_SZ1,ii);					// operator index assignment
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == ii);
    FloatM1D is1(ARR_SZ1,32);
    v2 = is1;
    ArrayOfFloatM1D v4(ARR_SZ1, is1);
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == is1);				// operator index read
    ArrayOfFloatM1D v3(ARR_SZ1, FloatM1D(ARR_SZ1,34));			// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == 34);				// operator index read
    is1 = 34;
    v2 = is1;

    CHECK(v2 == v3);					// operator == ArrayOfFloatM1D
    CHECK(v3 == is1);					// operator == FloatM

    CHECK((v4 == v2) == false);				// operator == ArrayOfFloatM1D
    CHECK((v4 == is1) == false);			// operator == FloatM
    CHECK(v4 != v2);					// operator != ArrayOfFloatM1D
    CHECK(v4 != is1);					// operator != FloatM

    v1.Resize(ARR_SZ2);					// Resize method, no initialization
    CHECK(v1.GetSize() == ARR_SZ2);
    v1 = FloatM1D(ARR_SZ1,1);
    v2 = FloatM1D(ARR_SZ1,10);
    v3 = FloatM1D(ARR_SZ1,11);
    v4 = FloatM1D(ARR_SZ1,12);
    ArrayOfFloatM1D v6(ARR_SZ1, FloatM1D(ARR_SZ1,11));
    CHECK((v6 == FloatM1D(ARR_SZ1,10)) == false);				// operator == int
    CHECK((v6 == FloatM1D(ARR_SZ1,11)) == true);				// operator == int
    CHECK((v6 == FloatM1D(ARR_SZ1,12)) == false);				// operator == int
    CHECK((v6 != FloatM1D(ARR_SZ1,10)) == true);				// operator != int
    CHECK((v6 != FloatM1D(ARR_SZ1,11)) == false);				// operator != int
    CHECK((v6 != FloatM1D(ARR_SZ1,12)) == true);				// operator != int
    CHECK((v6 == v2) == false);				// operator == ArrayOfFloatM1D
    CHECK((v6 == v3) == true);				// operator == ArrayOfFloatM1D
    CHECK((v6 == v4) == false);				// operator == ArrayOfFloatM1D
    CHECK((v6 != v2) == true);				// operator != ArrayOfFloatM1D
    CHECK((v6 != v3) == false);				// operator != ArrayOfFloatM1D
    CHECK((v6 != v4) == true);				// operator != ArrayOfFloatM1D
    v1 = FloatM1D(ARR_SZ1,11);
    CHECK((v6 == v1) == false);				// different sizes

    v1.Resize(ARR_SZ1);

    ArrayOfFloatM1D v7 = v3;				// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == FloatM1D(ARR_SZ1,11));
    v3 = FloatM1D(ARR_SZ1,9);
    CHECK(v7 == FloatM1D(ARR_SZ1,11));				// check smart copy
    CHECK(v3 == FloatM1D(ARR_SZ1,9));
    v1 = v6;						// operator = ArrayOfFloatM1D
    CHECK(v1 == v6);
    CHECK(v1 == FloatM1D(ARR_SZ1,11));

    v1.Resize(ARR_SZ2, FloatM1D(ARR_SZ1,0));
    for (ii = 0; ii < ARR_SZ2; ii++)
	v1[ii] = FloatM1D(ARR_SZ1,ii);
    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;
    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize() == ARR_SZ1);			// Slice method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == FloatM1D(ARR_SZ1,ii + sstart));

    const ArrayOfFloatM1D v8 = v1;
    RArrayOfFloatM1DIter ri1;					// read iterator
    double cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ++ri1)		// Begin, End, operator ++
	CHECK(*ri1 == FloatM1D(ARR_SZ1,cnt++));
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); --ri1)		// RBegin, REnd, operator --
	CHECK(*ri1 == FloatM1D(ARR_SZ1,cnt--));
    cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ri1 += 4) {	// Begin, End, operator +=
	CHECK(*ri1 == FloatM1D(ARR_SZ1,cnt));
	cnt += 4;
    }
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); ri1 -= 4) {	// Begin, End, operator -=
	CHECK(*ri1 == FloatM1D(ARR_SZ1,cnt));
	cnt -= 4;
    }

    v4.Resize(ARR_SZ2);
    cnt = 234;
    RWArrayOfFloatM1DIter wi1;
    for (wi1 = v4.Begin(); !wi1.End(); ++wi1)		// Begin, End, operator ++
	*wi1 = FloatM1D(ARR_SZ1,cnt++);
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v4[ii] == FloatM1D(ARR_SZ1,234 + ii));
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v8[ii] == FloatM1D(ARR_SZ1,ii));				// check smart copy

    ArrayOfFloatM1D v9(16);
    cnt = 1;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	// should make 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768
	*wi1 = FloatM1D(ARR_SZ1,cnt); 
	cnt *= 2;
    }
    // cout << "v9 = " << v9 << endl;
							// recursive iterators
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1).GetFloatM1D()[SITE_1][0];
	for (RWArrayOfFloatM1DIter wi2 = wi1; !wi2.End(); ++wi2)
	   cnt += (*wi2)[SITE_1][0];
    }
    CHECK(cnt == 1048576);
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1).GetFloatM1D()[SITE_1][0];
	for (RWArrayOfFloatM1DIter wi2 = wi1; !wi2.End(); --wi2)
	   cnt += (*wi2)[SITE_1][0];
    }
    CHECK(cnt == 196589);

    v3 = FloatM1D(ARR_SZ1,20);
    CHECK(v2.AnyEqual(FloatM1D(ARR_SZ1,sstart + 2)) == true);		// AnyEqual method
    CHECK(v3.AnyEqual(FloatM1D(ARR_SZ1,6)) == false);			// AnyEqual method
    CHECK(v2.AnyEqual(ArrayOfFloatM1D(ARR_SZ1, FloatM1D(ARR_SZ1,sstart + 2))) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(ArrayOfFloatM1D(ARR_SZ1, FloatM1D(ARR_SZ1,6))) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual(FloatM1D(ARR_SZ1,142)) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual(FloatM1D(ARR_SZ1,20)) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(ArrayOfFloatM1D(ARR_SZ1, FloatM1D(ARR_SZ1,142))) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(ArrayOfFloatM1D(ARR_SZ1, FloatM1D(ARR_SZ1,20))) == false);	// AllNotEqual method

    v4.Resize(ARR_SZ1);
    v4 = FloatM1D(ARR_SZ1,ARR_SZ1);
    CHECK(CountNum(true, v2.Equal(FloatM1D(ARR_SZ1,ARR_SZ1))) == 1);			// Equal method
    CHECK(CountNum(true, v2.Equal(v4)) == 1);				// Equal method
    CHECK(CountNum(true, v2.NotEqual(FloatM1D(ARR_SZ1,ARR_SZ1))) == (ARR_SZ1 - 1));	// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(v4)) == (ARR_SZ1 - 1));		// NotEqual method

							// MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    ArrayOfFloatM1D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v2 = UTL_VOID;
    v1.Resize(10, FloatM1D(ARR_SZ1,20));
    CHECK(v1 == FloatM1D(ARR_SZ1,20));
    v2.Resize(10, FloatM1D(ARR_SZ1,30));
    CHECK(v2 == FloatM1D(ARR_SZ1,30));
}

// ***************************************************************************** 

TEST(ArrayOfFloatM2DTests)
{
    ArrayOfFloatM2D v1;					// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    ArrayOfFloatM2D v2(ARR_SZ1);				// initialization constructor, size only
    CHECK(v2.GetSize() == ARR_SZ1);			// GetSize method
    int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
	v2[ii] = FloatM2D(ARR_SZ1,ARR_SZ1,ii);					// operator index assignment
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == ii);
    FloatM2D is1(ARR_SZ1,ARR_SZ1,32);
    v2 = is1;
    ArrayOfFloatM2D v4(ARR_SZ1, is1);
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == is1);				// operator index read
    ArrayOfFloatM2D v3(ARR_SZ1, FloatM2D(ARR_SZ1,ARR_SZ1,34));			// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == 34);				// operator index read
    is1 = 34;
    v2 = is1;

    CHECK(v2 == v3);					// operator == ArrayOfFloatM2D
    CHECK(v3 == is1);					// operator == FloatM

    CHECK((v4 == v2) == false);				// operator == ArrayOfFloatM2D
    CHECK((v4 == is1) == false);			// operator == FloatM
    CHECK(v4 != v2);					// operator != ArrayOfFloatM2D
    CHECK(v4 != is1);					// operator != FloatM

    v1.Resize(ARR_SZ2);					// Resize method, no initialization
    CHECK(v1.GetSize() == ARR_SZ2);
    v1 = FloatM2D(ARR_SZ1,ARR_SZ1,1);
    v2 = FloatM2D(ARR_SZ1,ARR_SZ1,10);
    v3 = FloatM2D(ARR_SZ1,ARR_SZ1,11);
    v4 = FloatM2D(ARR_SZ1,ARR_SZ1,12);
    ArrayOfFloatM2D v6(ARR_SZ1, FloatM2D(ARR_SZ1,ARR_SZ1,11));
    CHECK((v6 == FloatM2D(ARR_SZ1,ARR_SZ1,10)) == false);				// operator == int
    CHECK((v6 == FloatM2D(ARR_SZ1,ARR_SZ1,11)) == true);				// operator == int
    CHECK((v6 == FloatM2D(ARR_SZ1,ARR_SZ1,12)) == false);				// operator == int
    CHECK((v6 != FloatM2D(ARR_SZ1,ARR_SZ1,10)) == true);				// operator != int
    CHECK((v6 != FloatM2D(ARR_SZ1,ARR_SZ1,11)) == false);				// operator != int
    CHECK((v6 != FloatM2D(ARR_SZ1,ARR_SZ1,12)) == true);				// operator != int
    CHECK((v6 == v2) == false);				// operator == ArrayOfFloatM2D
    CHECK((v6 == v3) == true);				// operator == ArrayOfFloatM2D
    CHECK((v6 == v4) == false);				// operator == ArrayOfFloatM2D
    CHECK((v6 != v2) == true);				// operator != ArrayOfFloatM2D
    CHECK((v6 != v3) == false);				// operator != ArrayOfFloatM2D
    CHECK((v6 != v4) == true);				// operator != ArrayOfFloatM2D
    v1 = FloatM2D(ARR_SZ1,ARR_SZ1,11);
    CHECK((v6 == v1) == false);				// different sizes

    v1.Resize(ARR_SZ1);

    ArrayOfFloatM2D v7 = v3;				// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == FloatM2D(ARR_SZ1,ARR_SZ1,11));
    v3 = FloatM2D(ARR_SZ1,ARR_SZ1,9);
    CHECK(v7 == FloatM2D(ARR_SZ1,ARR_SZ1,11));				// check smart copy
    CHECK(v3 == FloatM2D(ARR_SZ1,ARR_SZ1,9));
    v1 = v6;						// operator = ArrayOfFloatM2D
    CHECK(v1 == v6);
    CHECK(v1 == FloatM2D(ARR_SZ1,ARR_SZ1,11));

    v1.Resize(ARR_SZ2, FloatM2D(ARR_SZ1,ARR_SZ1,0));
    for (ii = 0; ii < ARR_SZ2; ii++)
	v1[ii] = FloatM2D(ARR_SZ1,ARR_SZ1,ii);
    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;
    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize() == ARR_SZ1);			// Slice method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == FloatM2D(ARR_SZ1,ARR_SZ1,ii + sstart));

    const ArrayOfFloatM2D v8 = v1;
    RArrayOfFloatM2DIter ri1;					// read iterator
    double cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ++ri1)		// Begin, End, operator ++
	CHECK(*ri1 == FloatM2D(ARR_SZ1,ARR_SZ1,cnt++));
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); --ri1)		// RBegin, REnd, operator --
	CHECK(*ri1 == FloatM2D(ARR_SZ1,ARR_SZ1,cnt--));
    cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ri1 += 4) {	// Begin, End, operator +=
	CHECK(*ri1 == FloatM2D(ARR_SZ1,ARR_SZ1,cnt));
	cnt += 4;
    }
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); ri1 -= 4) {	// Begin, End, operator -=
	CHECK(*ri1 == FloatM2D(ARR_SZ1,ARR_SZ1,cnt));
	cnt -= 4;
    }

    v4.Resize(ARR_SZ2);
    cnt = 234;
    RWArrayOfFloatM2DIter wi1;
    for (wi1 = v4.Begin(); !wi1.End(); ++wi1)		// Begin, End, operator ++
	*wi1 = FloatM2D(ARR_SZ1,ARR_SZ1,cnt++);
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v4[ii] == FloatM2D(ARR_SZ1,ARR_SZ1,234 + ii));
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v8[ii] == FloatM2D(ARR_SZ1,ARR_SZ1,ii));				// check smart copy

    ArrayOfFloatM2D v9(16);
    cnt = 1;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	// should make 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768
	*wi1 = FloatM2D(ARR_SZ1,ARR_SZ1,cnt); 
	cnt *= 2;
    }
    // cout << "v9 = " << v9 << endl;
							// recursive iterators
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1).GetFloatM2D()[SITE_1][0][0];
	for (RWArrayOfFloatM2DIter wi2 = wi1; !wi2.End(); ++wi2)
	   cnt += (*wi2)[SITE_1][0][0];
    }
    CHECK(cnt == 1048576);
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1).GetFloatM2D()[SITE_1][0][0];
	for (RWArrayOfFloatM2DIter wi2 = wi1; !wi2.End(); --wi2)
	   cnt += (*wi2)[SITE_1][0][0];
    }
    CHECK(cnt == 196589);

    v3 = FloatM2D(ARR_SZ1,ARR_SZ1,20);
    CHECK(v2.AnyEqual(FloatM2D(ARR_SZ1,ARR_SZ1,sstart + 2)) == true);		// AnyEqual method
    CHECK(v3.AnyEqual(FloatM2D(ARR_SZ1,ARR_SZ1,6)) == false);			// AnyEqual method
    CHECK(v2.AnyEqual(ArrayOfFloatM2D(ARR_SZ1, FloatM2D(ARR_SZ1,ARR_SZ1,sstart + 2))) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(ArrayOfFloatM2D(ARR_SZ1, FloatM2D(ARR_SZ1,ARR_SZ1,6))) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual(FloatM2D(ARR_SZ1,ARR_SZ1,142)) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual(FloatM2D(ARR_SZ1,ARR_SZ1,20)) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(ArrayOfFloatM2D(ARR_SZ1, FloatM2D(ARR_SZ1,ARR_SZ1,142))) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(ArrayOfFloatM2D(ARR_SZ1, FloatM2D(ARR_SZ1,ARR_SZ1,20))) == false);	// AllNotEqual method

    v4.Resize(ARR_SZ1);
    v4 = FloatM2D(ARR_SZ1,ARR_SZ1,ARR_SZ1);
    CHECK(CountNum(true, v2.Equal(FloatM2D(ARR_SZ1,ARR_SZ1,ARR_SZ1))) == 1);			// Equal method
    CHECK(CountNum(true, v2.Equal(v4)) == 1);				// Equal method
    CHECK(CountNum(true, v2.NotEqual(FloatM2D(ARR_SZ1,ARR_SZ1,ARR_SZ1))) == (ARR_SZ1 - 1));	// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(v4)) == (ARR_SZ1 - 1));		// NotEqual method

							// MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    ArrayOfFloatM2D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v2 = UTL_VOID;
    v1.Resize(10, FloatM2D(ARR_SZ1,ARR_SZ1,20));
    CHECK(v1 == FloatM2D(ARR_SZ1,ARR_SZ1,20));
    v2.Resize(10, FloatM2D(ARR_SZ1,ARR_SZ1,30));
    CHECK(v2 == FloatM2D(ARR_SZ1,ARR_SZ1,30));
}

// ***************************************************************************** 

TEST(ArrayOfObjectSTests)
{
    ArrayOfObjectS v1;					// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    ArrayOfObjectS v2(ARR_SZ1);				// initialization constructor, size only
    CHECK(v2.GetSize() == ARR_SZ1);			// GetSize method
    /*int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
	v2[ii] = ii;					// operator index assignment
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == ii);
    ObjectS is1 = 32;
    v2 = is1;
    ArrayOfObjectS v4(ARR_SZ1, is1);
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == is1);				// operator index read
    ArrayOfObjectS v3(ARR_SZ1, 34);			// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == 34);				// operator index read
    is1 = 34;
    v2 = is1;

    CHECK(v2 == v3);					// operator == ArrayOfObjectS
    CHECK(v3 == is1);					// operator == ObjectS

    CHECK((v4 == v2) == false);				// operator == ArrayOfObjectS
    CHECK((v4 == is1) == false);			// operator == ObjectS
    CHECK(v4 != v2);					// operator != ArrayOfObjectS
    CHECK(v4 != is1);					// operator != ObjectS

    v1.Resize(ARR_SZ2);					// Resize method, no initialization
    CHECK(v1.GetSize() == ARR_SZ2);
    v1 = 1;
    v2 = 10;
    v3 = 11;
    v4 = 12;
    ArrayOfObjectS v6(ARR_SZ1, 11);
    CHECK((v6 == 10) == false);				// operator == int
    CHECK((v6 == 11) == true);				// operator == int
    CHECK((v6 == 12) == false);				// operator == int
    CHECK((v6 != 10) == true);				// operator != int
    CHECK((v6 != 11) == false);				// operator != int
    CHECK((v6 != 12) == true);				// operator != int
    CHECK((v6 == v2) == false);				// operator == ArrayOfObjectS
    CHECK((v6 == v3) == true);				// operator == ArrayOfObjectS
    CHECK((v6 == v4) == false);				// operator == ArrayOfObjectS
    CHECK((v6 != v2) == true);				// operator != ArrayOfObjectS
    CHECK((v6 != v3) == false);				// operator != ArrayOfObjectS
    CHECK((v6 != v4) == true);				// operator != ArrayOfObjectS
    v1 = 11;
    CHECK((v6 == v1) == false);				// different sizes

    v1.Resize(ARR_SZ1);

    ArrayOfObjectS v7 = v3;				// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == 11);
    v3 = 9;
    CHECK(v7 == 11);				// check smart copy
    CHECK(v3 == 9);
    v1 = v6;						// operator = ArrayOfObjectS
    CHECK(v1 == v6);
    CHECK(v1 == 11);

    v1.Resize(ARR_SZ2, 0);
    for (ii = 0; ii < ARR_SZ2; ii++)
	v1[ii] = ii;
    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;
    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize() == ARR_SZ1);			// Slice method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == ii + sstart);

    const ArrayOfObjectS v8 = v1;
    RArrayOfObjectSIter ri1;					// read iterator
    int cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ri1++)		// Begin, End, operator ++
	CHECK(*ri1 == cnt++);
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); ri1--)		// RBegin, REnd, operator --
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
    RWArrayOfObjectSIter wi1;
    for (wi1 = v4.Begin(); !wi1.End(); wi1++)		// Begin, End, operator ++
	*wi1 = cnt++; 
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v4[ii] == 234 + ii);
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v8[ii] == ii);				// check smart copy

    ArrayOfObjectS v9(16);
    cnt = 1;
    for (wi1 = v9.Begin(); !wi1.End(); wi1++) {		// Begin, End, operator ++
	// should make 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768
	*wi1 = cnt; 
	cnt *= 2;
    }
    // cout << "v9 = " << v9 << endl;
							// recursive iterators
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); wi1++) {		// Begin, End, operator ++
	cnt += (*wi1).GetObjectS();
	for (RWArrayOfObjectSIter wi2 = wi1; !wi2.End(); wi2++)
	   cnt += *wi2;
    }
    CHECK(cnt == 1048576);
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); wi1++) {		// Begin, End, operator ++
	cnt += (*wi1).GetObjectS();
	for (RWArrayOfObjectSIter wi2 = wi1; !wi2.End(); wi2--)
	   cnt += *wi2;
    }
    CHECK(cnt == 196589);

    v3 = 20;
    CHECK(v2.AnyEqual((sstart + 2)) == true);		// AnyEqual method
    CHECK(v3.AnyEqual((6)) == false);			// AnyEqual method
    CHECK(v2.AnyEqual(ArrayOfObjectS(ARR_SZ1, (sstart + 2))) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(ArrayOfObjectS(ARR_SZ1, (6))) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual((sstart + 2)) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual((20)) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(ArrayOfObjectS(ARR_SZ1, (sstart + 2))) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(ArrayOfObjectS(ARR_SZ1, (20))) == false);	// AllNotEqual method

    v4.Resize(ARR_SZ1);
    v4 = ObjectS(ARR_SZ1);
    CHECK(CountNum(true, v2.Equal((ARR_SZ1))) == 1);			// Equal method
    CHECK(CountNum(true, v2.Equal(v4)) == 1);				// Equal method
    CHECK(CountNum(true, v2.NotEqual((ARR_SZ1))) == (ARR_SZ1 - 1));	// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(v4)) == (ARR_SZ1 - 1));		// NotEqual method
*/
							// MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    ArrayOfObjectS vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);
/*
    v1.Resize(10, (20));
    CHECK(v1 == (20));
    v2.Resize(10, (30));
    CHECK(v2 == (30));
*/
}

// ***************************************************************************** 

TEST(ArrayOfObjectMTests)
{
    ArrayOfObjectM v1;					// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    ArrayOfObjectM v2(ARR_SZ1);				// initialization constructor, size only
    CHECK(v2.GetSize() == ARR_SZ1);			// GetSize method
/*
    int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
	v2[ii] = ii;					// operator index assignment
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == ii);
    ObjectM is1 = 32;
    v2 = is1;
    ArrayOfObjectM v4(ARR_SZ1, is1);
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == is1);				// operator index read
    ArrayOfObjectM v3(ARR_SZ1, 34);			// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == 34);				// operator index read
    is1 = 34;
    v2 = is1;

    CHECK(v2 == v3);					// operator == ArrayOfObjectM
    CHECK(v3 == is1);					// operator == ObjectM

    CHECK((v4 == v2) == false);				// operator == ArrayOfObjectM
    CHECK((v4 == is1) == false);			// operator == ObjectM
    CHECK(v4 != v2);					// operator != ArrayOfObjectM
    CHECK(v4 != is1);					// operator != ObjectM

    v1.Resize(ARR_SZ2);					// Resize method, no initialization
    CHECK(v1.GetSize() == ARR_SZ2);
    v1 = 1;
    v2 = 10;
    v3 = 11;
    v4 = 12;
    ArrayOfObjectM v6(ARR_SZ1, 11);
    CHECK((v6 == 10) == false);				// operator == int
    CHECK((v6 == 11) == true);				// operator == int
    CHECK((v6 == 12) == false);				// operator == int
    CHECK((v6 != 10) == true);				// operator != int
    CHECK((v6 != 11) == false);				// operator != int
    CHECK((v6 != 12) == true);				// operator != int
    CHECK((v6 == v2) == false);				// operator == ArrayOfObjectM
    CHECK((v6 == v3) == true);				// operator == ArrayOfObjectM
    CHECK((v6 == v4) == false);				// operator == ArrayOfObjectM
    CHECK((v6 != v2) == true);				// operator != ArrayOfObjectM
    CHECK((v6 != v3) == false);				// operator != ArrayOfObjectM
    CHECK((v6 != v4) == true);				// operator != ArrayOfObjectM
    v1 = 11;
    CHECK((v6 == v1) == false);				// different sizes

    v1.Resize(ARR_SZ1);

    ArrayOfObjectM v7 = v3;				// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == 11);
    v3 = 9;
    CHECK(v7 == 11);				// check smart copy
    CHECK(v3 == 9);
    v1 = v6;						// operator = ArrayOfObjectM
    CHECK(v1 == v6);
    CHECK(v1 == 11);

    v1.Resize(ARR_SZ2, 0);
    for (ii = 0; ii < ARR_SZ2; ii++)
	v1[ii] = ii;
    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;
    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize() == ARR_SZ1);			// Slice method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == ii + sstart);

    const ArrayOfObjectM v8 = v1;
    RArrayOfObjectMIter ri1;					// read iterator
    int cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ri1++)		// Begin, End, operator ++
	CHECK(*ri1 == cnt++);
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); ri1--)		// RBegin, REnd, operator --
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
    RWArrayOfObjectMIter wi1;
    for (wi1 = v4.Begin(); !wi1.End(); wi1++)		// Begin, End, operator ++
	*wi1 = cnt++; 
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v4[ii] == 234 + ii);
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v8[ii] == ii);				// check smart copy

    ArrayOfObjectM v9(16);
    cnt = 1;
    for (wi1 = v9.Begin(); !wi1.End(); wi1++) {		// Begin, End, operator ++
	// should make 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768
	*wi1 = cnt; 
	cnt *= 2;
    }
    // cout << "v9 = " << v9 << endl;
							// recursive iterators
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); wi1++) {		// Begin, End, operator ++
	cnt += (*wi1)[SITE_1];
	for (RWArrayOfObjectMIter wi2 = wi1; !wi2.End(); wi2++)
	   cnt += (*wi2)[SITE_1];
    }
    CHECK(cnt == 1048576);
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); wi1++) {		// Begin, End, operator ++
	cnt += (*wi1)[SITE_1];
	for (RWArrayOfObjectMIter wi2 = wi1; !wi2.End(); wi2--)
	   cnt += (*wi2)[SITE_1];
    }
    CHECK(cnt == 196589);

    v3 = 20;
    CHECK(v2.AnyEqual((sstart + 2)) == true);		// AnyEqual method
    CHECK(v3.AnyEqual((6)) == false);			// AnyEqual method
    CHECK(v2.AnyEqual(ArrayOfObjectM(ARR_SZ1, (sstart + 2))) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(ArrayOfObjectM(ARR_SZ1, (6))) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual((sstart + 2)) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual((20)) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(ArrayOfObjectM(ARR_SZ1, (sstart + 2))) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(ArrayOfObjectM(ARR_SZ1, (20))) == false);	// AllNotEqual method

    v4.Resize(ARR_SZ1);
    v4 = ObjectM(ARR_SZ1);
    CHECK(CountNum(true, v2.Equal((ARR_SZ1))) == 1);			// Equal method
    CHECK(CountNum(true, v2.Equal(v4)) == 1);				// Equal method
    CHECK(CountNum(true, v2.NotEqual((ARR_SZ1))) == (ARR_SZ1 - 1));	// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(v4)) == (ARR_SZ1 - 1));		// NotEqual method
*/
							// MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    ArrayOfObjectM vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);
/*
    v1.Resize(10, (20));
    CHECK(v1 == (20));
    v2.Resize(10, (30));
    CHECK(v2 == (30));
*/
}

// ***************************************************************************** 

enum RegEnum {
    RE_OFF,
    RE_LOW,
    RE_MEDIUM,
    RE_REGULAR,
    RE_HIGH,
    RE_KABOOM
};

typedef EnumS<RegEnum> RegEnumS;

typedef EnumM<RegEnum> RegEnumM;

typedef EnumS1D<RegEnum> RegEnumS1D;
typedef REnumS1DIter<RegEnum> RRegEnumS1DIter;
typedef RWEnumS1DIter<RegEnum> RWRegEnumS1DIter;

typedef EnumM1D<RegEnum> RegEnumM1D;

typedef EnumSL<RegEnum> RegEnumSL;
typedef EnumML<RegEnum> RegEnumML;

typedef ArrayOfEnumS<RegEnum> ArrayOfRegEnumS;
typedef RArrayOfEnumSIter<RegEnum> RArrayOfRegEnumSIter;
typedef RWArrayOfEnumSIter<RegEnum> RWArrayOfRegEnumSIter;

typedef ArrayOfEnumM<RegEnum> ArrayOfRegEnumM;
typedef RArrayOfEnumMIter<RegEnum> RArrayOfRegEnumMIter;
typedef RWArrayOfEnumMIter<RegEnum> RWArrayOfRegEnumMIter;

typedef ArrayOfEnumS1D<RegEnum> ArrayOfRegEnumS1D;
typedef RArrayOfEnumS1DIter<RegEnum> RArrayOfRegEnumS1DIter;
typedef RWArrayOfEnumS1DIter<RegEnum> RWArrayOfRegEnumS1DIter;

typedef ArrayOfEnumM1D<RegEnum> ArrayOfRegEnumM1D;
typedef RArrayOfEnumM1DIter<RegEnum> RArrayOfRegEnumM1DIter;
typedef RWArrayOfEnumM1DIter<RegEnum> RWArrayOfRegEnumM1DIter;

typedef ArrayOfEnumSL<RegEnum> ArrayOfRegEnumSL;
typedef RArrayOfEnumSLIter<RegEnum> RArrayOfRegEnumSLIter;
typedef RWArrayOfEnumSLIter<RegEnum> RWArrayOfRegEnumSLIter;

typedef ArrayOfEnumML<RegEnum> ArrayOfRegEnumML;
typedef RArrayOfEnumMLIter<RegEnum> RArrayOfRegEnumMLIter;
typedef RWArrayOfEnumMLIter<RegEnum> RWArrayOfRegEnumMLIter;

// ***************************************************************************** 

TEST(ArrayOfEnumSTests)
{
    ArrayOfRegEnumS v1;					// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    ArrayOfRegEnumS v2(ARR_SZ1);				// initialization constructor, size only
    CHECK(v2.GetSize() == ARR_SZ1);			// GetSize method
    int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
	v2[ii] = (RegEnum)ii;					// operator index assignment
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == (RegEnum)ii);
    RegEnumS is1 = (RegEnum)32;
    v2 = is1;
    ArrayOfRegEnumS v4(ARR_SZ1, is1);
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == is1);				// operator index read
    ArrayOfRegEnumS v3(ARR_SZ1, (RegEnum)34);			// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == (RegEnum)34);				// operator index read
    is1 = (RegEnum)34;
    v2 = is1;

    CHECK(v2 == v3);					// operator == ArrayOfRegEnumS
    CHECK(v3 == is1);					// operator == RegEnumS

    CHECK((v4 == v2) == false);				// operator == ArrayOfRegEnumS
    CHECK((v4 == is1) == false);			// operator == RegEnumS
    CHECK(v4 != v2);					// operator != ArrayOfRegEnumS
    CHECK(v4 != is1);					// operator != RegEnumS

    v1.Resize(ARR_SZ2);					// Resize method, no initialization
    CHECK(v1.GetSize() == ARR_SZ2);
    v1 = (RegEnum)1;
    v2 = (RegEnum)10;
    v3 = (RegEnum)11;
    v4 = (RegEnum)12;
    ArrayOfRegEnumS v6(ARR_SZ1, (RegEnum)11);
    CHECK((v6 == (RegEnum)10) == false);				// operator == int
    CHECK((v6 == (RegEnum)11) == true);				// operator == int
    CHECK((v6 == (RegEnum)12) == false);				// operator == int
    CHECK((v6 != (RegEnum)10) == true);				// operator != int
    CHECK((v6 != (RegEnum)11) == false);				// operator != int
    CHECK((v6 != (RegEnum)12) == true);				// operator != int
    CHECK((v6 == v2) == false);				// operator == ArrayOfRegEnumS
    CHECK((v6 == v3) == true);				// operator == ArrayOfRegEnumS
    CHECK((v6 == v4) == false);				// operator == ArrayOfRegEnumS
    CHECK((v6 != v2) == true);				// operator != ArrayOfRegEnumS
    CHECK((v6 != v3) == false);				// operator != ArrayOfRegEnumS
    CHECK((v6 != v4) == true);				// operator != ArrayOfRegEnumS
    v1 = (RegEnum)11;
    CHECK((v6 == v1) == false);				// different sizes

    v1.Resize(ARR_SZ1);

    ArrayOfRegEnumS v7 = v3;				// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == (RegEnum)11);
    v3 = (RegEnum)9;
    CHECK(v7 == (RegEnum)11);				// check smart copy
    CHECK(v3 == (RegEnum)9);
    v1 = v6;						// operator = ArrayOfRegEnumS
    CHECK(v1 == v6);
    CHECK(v1 == (RegEnum)11);

    v1.Resize(ARR_SZ2, (RegEnum)0);
    for (ii = 0; ii < ARR_SZ2; ii++)
	v1[ii] = (RegEnum)ii;
    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;
    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize() == ARR_SZ1);			// Slice method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == (RegEnum)(ii + sstart));

    const ArrayOfRegEnumS v8 = v1;
    RArrayOfRegEnumSIter ri1;					// read iterator
    int cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ++ri1)		// Begin, End, operator ++
	CHECK(*ri1 == (RegEnum)(cnt++));
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); --ri1)		// RBegin, REnd, operator --
	CHECK(*ri1 == (RegEnum)(cnt--));
    cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ri1 += 4) {	// Begin, End, operator +=
	CHECK(*ri1 == (RegEnum)cnt);
	cnt += 4;
    }
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); ri1 -= 4) {	// Begin, End, operator -=
	CHECK(*ri1 == (RegEnum)cnt);
	cnt -= 4;
    }

    v4.Resize(ARR_SZ2);
    cnt = 234;
    RWArrayOfRegEnumSIter wi1;
    for (wi1 = v4.Begin(); !wi1.End(); ++wi1)		// Begin, End, operator ++
	*wi1 = (RegEnum)(cnt++); 
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v4[ii] == (RegEnum)(234 + ii));
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v8[ii] == (RegEnum)ii);				// check smart copy

    ArrayOfRegEnumS v9(16);
    cnt = 1;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	// should make 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768
	*wi1 = (RegEnum)cnt; 
	cnt *= 2;
    }
    // cout << "v9 = " << v9 << endl;
							// recursive iterators
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1);
	for (RWArrayOfRegEnumSIter wi2 = wi1; !wi2.End(); ++wi2)
	   cnt += *wi2;
    }
    CHECK(cnt == 1048576);
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1);
	for (RWArrayOfRegEnumSIter wi2 = wi1; !wi2.End(); --wi2)
	   cnt += *wi2;
    }
    CHECK(cnt == 196589);

    v3 = (RegEnum)20;
    CHECK(v2.AnyEqual((RegEnum)(sstart + 2)) == true);		// AnyEqual method
    CHECK(v3.AnyEqual((RegEnum)(6)) == false);			// AnyEqual method
    CHECK(v2.AnyEqual(ArrayOfRegEnumS(ARR_SZ1, (RegEnum)(sstart + 2))) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(ArrayOfRegEnumS(ARR_SZ1, (RegEnum)(6))) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual((RegEnum)(142)) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual((RegEnum)(20)) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(ArrayOfRegEnumS(ARR_SZ1, (RegEnum)(142))) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(ArrayOfRegEnumS(ARR_SZ1, (RegEnum)(20))) == false);	// AllNotEqual method

    v4.Resize(ARR_SZ1);
    v4 = RegEnumS(ARR_SZ1);
    CHECK(CountNum(true, v2.Equal((RegEnum)(ARR_SZ1))) == 1);			// Equal method
    CHECK(CountNum(true, v2.Equal(v4)) == 1);				// Equal method
    CHECK(CountNum(true, v2.NotEqual((RegEnum)(ARR_SZ1))) == (ARR_SZ1 - 1));	// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(v4)) == (ARR_SZ1 - 1));		// NotEqual method

							// MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    ArrayOfRegEnumS vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v2 = UTL_VOID;
    v1.Resize(10, (RegEnum)(20));
    CHECK(v1 == (RegEnum)(20));
    v2.Resize(10, (RegEnum)(30));
    CHECK(v2 == (RegEnum)(30));
}

// ***************************************************************************** 

TEST(ArrayOfEnumMTests)
{
    ArrayOfRegEnumM v1;					// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    ArrayOfRegEnumM v2(ARR_SZ1);				// initialization constructor, size only
    CHECK(v2.GetSize() == ARR_SZ1);			// GetSize method
    int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
	v2[ii] = (RegEnum)ii;					// operator index assignment
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == (RegEnum)ii);
    RegEnumM is1((RegEnum)32);
    v2 = is1;
    ArrayOfRegEnumM v4(ARR_SZ1, is1);
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == is1);				// operator index read
    ArrayOfRegEnumM v3(ARR_SZ1, (RegEnum)34);			// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == (RegEnum)34);				// operator index read
    is1 = (RegEnum)34;
    v2 = is1;

    CHECK(v2 == v3);					// operator == ArrayOfRegEnumM
    CHECK(v3 == is1);					// operator == RegEnumM

    CHECK((v4 == v2) == false);				// operator == ArrayOfRegEnumM
    CHECK((v4 == is1) == false);			// operator == RegEnumM
    CHECK(v4 != v2);					// operator != ArrayOfRegEnumM
    CHECK(v4 != is1);					// operator != RegEnumM

    v1.Resize(ARR_SZ2);					// Resize method, no initialization
    CHECK(v1.GetSize() == ARR_SZ2);
    v1 = (RegEnum)1;
    v2 = (RegEnum)10;
    v3 = (RegEnum)11;
    v4 = (RegEnum)12;
    ArrayOfRegEnumM v6(ARR_SZ1, (RegEnum)11);
    CHECK((v6 == (RegEnum)10) == false);				// operator == int
    CHECK((v6 == (RegEnum)11) == true);				// operator == int
    CHECK((v6 == (RegEnum)12) == false);				// operator == int
    CHECK((v6 != (RegEnum)10) == true);				// operator != int
    CHECK((v6 != (RegEnum)11) == false);				// operator != int
    CHECK((v6 != (RegEnum)12) == true);				// operator != int
    CHECK((v6 == v2) == false);				// operator == ArrayOfRegEnumM
    CHECK((v6 == v3) == true);				// operator == ArrayOfRegEnumM
    CHECK((v6 == v4) == false);				// operator == ArrayOfRegEnumM
    CHECK((v6 != v2) == true);				// operator != ArrayOfRegEnumM
    CHECK((v6 != v3) == false);				// operator != ArrayOfRegEnumM
    CHECK((v6 != v4) == true);				// operator != ArrayOfRegEnumM
    v1 = (RegEnum)11;
    CHECK((v6 == v1) == false);				// different sizes

    v1.Resize(ARR_SZ1);

    ArrayOfRegEnumM v7 = v3;				// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == (RegEnum)11);
    v3 = (RegEnum)9;
    CHECK(v7 == (RegEnum)11);				// check smart copy
    CHECK(v3 == (RegEnum)9);
    v1 = v6;						// operator = ArrayOfRegEnumM
    CHECK(v1 == v6);
    CHECK(v1 == (RegEnum)11);

    v1.Resize(ARR_SZ2, (RegEnum)0);
    for (ii = 0; ii < ARR_SZ2; ii++)
	v1[ii] = (RegEnum)ii;
    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;
    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize() == ARR_SZ1);			// Slice method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == (RegEnum)(ii + sstart));

    const ArrayOfRegEnumM v8 = v1;
    RArrayOfRegEnumMIter ri1;					// read iterator
    int cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ++ri1)		// Begin, End, operator ++
	CHECK(*ri1 == (RegEnum)(cnt++));
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); --ri1)		// RBegin, REnd, operator --
	CHECK(*ri1 == (RegEnum)(cnt--));
    cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ri1 += 4) {	// Begin, End, operator +=
	CHECK(*ri1 == (RegEnum)cnt);
	cnt += 4;
    }
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); ri1 -= 4) {	// Begin, End, operator -=
	CHECK(*ri1 == (RegEnum)cnt);
	cnt -= 4;
    }

    v4.Resize(ARR_SZ2);
    cnt = 234;
    RWArrayOfRegEnumMIter wi1;
    for (wi1 = v4.Begin(); !wi1.End(); ++wi1)		// Begin, End, operator ++
	*wi1 = (RegEnum)(cnt++);
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v4[ii] == (RegEnum)(234 + ii));
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v8[ii] == (RegEnum)ii);				// check smart copy

    ArrayOfRegEnumM v9(16);
    cnt = 1;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	// should make 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768
	*wi1 = (RegEnum)cnt; 
	cnt *= 2;
    }
    // cout << "v9 = " << v9 << endl;
							// recursive iterators
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1)[SITE_1];
	for (RWArrayOfRegEnumMIter wi2 = wi1; !wi2.End(); ++wi2)
	   cnt += (*wi2)[SITE_1];
    }
    CHECK(cnt == 1048576);
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1)[SITE_1];
	for (RWArrayOfRegEnumMIter wi2 = wi1; !wi2.End(); --wi2)
	   cnt += (*wi2)[SITE_1];
    }
    CHECK(cnt == 196589);

    v3 = (RegEnum)20;
    CHECK(v2.AnyEqual((RegEnum)(sstart + 2)) == true);		// AnyEqual method
    CHECK(v3.AnyEqual((RegEnum)(6)) == false);			// AnyEqual method
    CHECK(v2.AnyEqual(ArrayOfRegEnumM(ARR_SZ1, (RegEnum)(sstart + 2))) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(ArrayOfRegEnumM(ARR_SZ1, (RegEnum)(6))) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual((RegEnum)(142)) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual((RegEnum)(20)) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(ArrayOfRegEnumM(ARR_SZ1, (RegEnum)(142))) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(ArrayOfRegEnumM(ARR_SZ1, (RegEnum)(20))) == false);	// AllNotEqual method

    v4.Resize(ARR_SZ1);
    v4 = RegEnumM((RegEnum)ARR_SZ1);
    CHECK(CountNum(true, v2.Equal((RegEnum)(ARR_SZ1))) == 1);			// Equal method
    CHECK(CountNum(true, v2.Equal(v4)) == 1);				// Equal method
    CHECK(CountNum(true, v2.NotEqual((RegEnum)(ARR_SZ1))) == (ARR_SZ1 - 1));	// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(v4)) == (RegEnum)(ARR_SZ1 - 1));		// NotEqual method

							// MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    ArrayOfRegEnumM vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v2 = UTL_VOID;
    v1.Resize(10, (RegEnum)(20));
    CHECK(v1 == (RegEnum)(20));
    v2.Resize(10, (RegEnum)(30));
    CHECK(v2 == (RegEnum)(30));
}

// ***************************************************************************** 

TEST(ArrayOfEnumS1DTests)
{
    ArrayOfRegEnumS1D v1;					// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    ArrayOfRegEnumS1D v2(ARR_SZ1);				// initialization constructor, size only
    CHECK(v2.GetSize() == ARR_SZ1);			// GetSize method
    int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
	v2[ii] = RegEnumS1D(1,(RegEnum)ii);					// operator index assignment
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == (RegEnum)ii);
    RegEnumS1D is1(1,(RegEnum)32);
    RegEnumS1D is2(1,(RegEnum)34);
    v2 = is1;
    ArrayOfRegEnumS1D v4(ARR_SZ1, is1);
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == is1);				// operator index read
    ArrayOfRegEnumS1D v3(ARR_SZ1, is2);			// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == RegEnumS1D(1,(RegEnum)34));				// operator index read
    is1 = (RegEnum)34;
    v2 = is1;

    CHECK(v2 == v3);					// operator == ArrayOfRegEnumS1D
    CHECK(v3 == is1);					// operator == RegEnumS1D

    CHECK((v4 == v2) == false);				// operator == ArrayOfRegEnumS1D
    CHECK((v4 == is1) == false);			// operator == RegEnumS1D
    CHECK(v4 != v2);					// operator != ArrayOfRegEnumS1D
    CHECK(v4 != is1);					// operator != RegEnumS1D

    v1.Resize(ARR_SZ2);					// Resize method, no initialization
    CHECK(v1.GetSize() == ARR_SZ2);
    v1 = RegEnumS1D(1,(RegEnum)1);
    v2 = RegEnumS1D(1,(RegEnum)10);
    v3 = RegEnumS1D(1,(RegEnum)11);
    v4 = RegEnumS1D(1,(RegEnum)12);
    ArrayOfRegEnumS1D v6(ARR_SZ1, RegEnumS1D(1,(RegEnum)11));
    CHECK((v6 == RegEnumS1D(1,(RegEnum)10)) == false);				// operator == int
    CHECK((v6 == RegEnumS1D(1,(RegEnum)11)) == true);				// operator == int
    CHECK((v6 == RegEnumS1D(1,(RegEnum)12)) == false);				// operator == int
    CHECK((v6 != RegEnumS1D(1,(RegEnum)10)) == true);				// operator != int
    CHECK((v6 != RegEnumS1D(1,(RegEnum)11)) == false);				// operator != int
    CHECK((v6 != RegEnumS1D(1,(RegEnum)12)) == true);				// operator != int
    CHECK((v6 == v2) == false);				// operator == ArrayOfRegEnumS1D
    CHECK((v6 == v3) == true);				// operator == ArrayOfRegEnumS1D
    CHECK((v6 == v4) == false);				// operator == ArrayOfRegEnumS1D
    CHECK((v6 != v2) == true);				// operator != ArrayOfRegEnumS1D
    CHECK((v6 != v3) == false);				// operator != ArrayOfRegEnumS1D
    CHECK((v6 != v4) == true);				// operator != ArrayOfRegEnumS1D
    v1 = RegEnumS1D(1,(RegEnum)11);
    CHECK((v6 == v1) == false);				// different sizes

    v1.Resize(ARR_SZ1);

    ArrayOfRegEnumS1D v7 = v3;				// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == RegEnumS1D(1,(RegEnum)11));
    v3 = RegEnumS1D(1,(RegEnum)9);
    CHECK(v7 == RegEnumS1D(1,(RegEnum)11));				// check smart copy
    CHECK(v3 == RegEnumS1D(1,(RegEnum)9));
    v1 = v6;						// operator = ArrayOfRegEnumS1D
    CHECK(v1 == v6);
    CHECK(v1 == RegEnumS1D(1,(RegEnum)11));

    v1.Resize(ARR_SZ2, RegEnumS1D(1,(RegEnum)0));
    for (ii = 0; ii < ARR_SZ2; ii++)
	v1[ii] = RegEnumS1D(1,(RegEnum)ii);
    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;
    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize() == ARR_SZ1);			// Slice method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == RegEnumS1D(1,(RegEnum)(ii + sstart)));

    const ArrayOfRegEnumS1D v8 = v1;
    RArrayOfRegEnumS1DIter ri1;					// read iterator
    int cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ++ri1)		// Begin, End, operator ++
	CHECK(*ri1 == RegEnumS1D(1,(RegEnum)(cnt++)));
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); --ri1)		// RBegin, REnd, operator --
	CHECK(*ri1 == RegEnumS1D(1,(RegEnum)(cnt--)));
    cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ri1 += 4) {	// Begin, End, operator +=
	CHECK(*ri1 == RegEnumS1D(1,(RegEnum)cnt));
	cnt += 4;
    }
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); ri1 -= 4) {	// Begin, End, operator -=
	CHECK(*ri1 == RegEnumS1D(1,(RegEnum)cnt));
	cnt -= 4;
    }

    v4.Resize(ARR_SZ2);
    cnt = 234;
    RWArrayOfRegEnumS1DIter wi1;
    for (wi1 = v4.Begin(); !wi1.End(); ++wi1)		// Begin, End, operator ++
	*wi1 = RegEnumS1D(1,(RegEnum)(cnt++)); 
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v4[ii] == RegEnumS1D(1,(RegEnum)(234 + ii)));
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v8[ii] == RegEnumS1D(1,(RegEnum)ii));				// check smart copy

    ArrayOfRegEnumS1D v9(16);
    cnt = 1;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	// should make 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768
	*wi1 = RegEnumS1D(1,(RegEnum)cnt); 
	cnt *= 2;
    }
    // cout << "v9 = " << v9 << endl;
							// recursive iterators
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1)[0];
	for (RWArrayOfRegEnumS1DIter wi2 = wi1; !wi2.End(); ++wi2)
	   cnt += (*wi2)[0];
    }
    CHECK(cnt == 1048576);
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1)[0];
	for (RWArrayOfRegEnumS1DIter wi2 = wi1; !wi2.End(); --wi2)
	   cnt += (*wi2)[0];
    }
    CHECK(cnt == 196589);

    v3 = RegEnumS1D(1,(RegEnum)20);
    CHECK(v2.AnyEqual(RegEnumS1D(1,(RegEnum)(sstart + 2))) == true);		// AnyEqual method
    CHECK(v3.AnyEqual(RegEnumS1D(1,(RegEnum)(6))) == false);			// AnyEqual method
    CHECK(v2.AnyEqual(ArrayOfRegEnumS1D(ARR_SZ1, RegEnumS1D(1,(RegEnum)(sstart + 2)))) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(ArrayOfRegEnumS1D(ARR_SZ1, RegEnumS1D(1,(RegEnum)(6)))) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual(RegEnumS1D(1,(RegEnum)(142))) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual(RegEnumS1D(1,(RegEnum)(20))) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(ArrayOfRegEnumS1D(ARR_SZ1, RegEnumS1D(1,(RegEnum)(142)))) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(ArrayOfRegEnumS1D(ARR_SZ1, RegEnumS1D(1,(RegEnum)(20)))) == false);	// AllNotEqual method

    v4.Resize(ARR_SZ1);
    v4 = RegEnumS1D(1,(RegEnum)ARR_SZ1);
    CHECK(CountNum(true, v2.Equal(RegEnumS1D(1,(RegEnum)(ARR_SZ1)))) == 1);			// Equal method
    CHECK(CountNum(true, v2.Equal(v4)) == 1);				// Equal method
    CHECK(CountNum(true, v2.NotEqual(RegEnumS1D(1,(RegEnum)(ARR_SZ1)))) == (ARR_SZ1 - 1));	// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(v4)) == (ARR_SZ1 - 1));		// NotEqual method

							// MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    ArrayOfRegEnumS1D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v2 = UTL_VOID;
    v1.Resize(10, RegEnumS1D(1,(RegEnum)(20)));
    CHECK(v1 == RegEnumS1D(1,(RegEnum)(20)));
    v2.Resize(10, RegEnumS1D(1,(RegEnum)(30)));
    CHECK(v2 == RegEnumS1D(1,(RegEnum)(30)));
}

// ***************************************************************************** 

TEST(ArrayOfEnumM1DTests)
{
    ArrayOfRegEnumM1D v1;					// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    ArrayOfRegEnumM1D v2(ARR_SZ1);				// initialization constructor, size only
    CHECK(v2.GetSize() == ARR_SZ1);			// GetSize method
    int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
	v2[ii] = RegEnumM1D(1,(RegEnum)ii);					// operator index assignment
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == RegEnumM1D(1,(RegEnum)ii));
    RegEnumM1D is1(1,(RegEnum)32);
    v2 = is1;
    ArrayOfRegEnumM1D v4(ARR_SZ1, is1);
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == is1);				// operator index read
    ArrayOfRegEnumM1D v3(ARR_SZ1, RegEnumM1D(1,(RegEnum)34));			// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == RegEnumM1D(1,(RegEnum)34));				// operator index read
    is1 = RegEnumM1D(1,(RegEnum)34);
    v2 = is1;

    CHECK(v2 == v3);					// operator == ArrayOfRegEnumM1D
    CHECK(v3 == is1);					// operator == RegEnumM1D

    CHECK((v4 == v2) == false);				// operator == ArrayOfRegEnumM1D
    CHECK((v4 == is1) == false);			// operator == RegEnumM1D
    CHECK(v4 != v2);					// operator != ArrayOfRegEnumM1D
    CHECK(v4 != is1);					// operator != RegEnumM1D

    v1.Resize(ARR_SZ2);					// Resize method, no initialization
    CHECK(v1.GetSize() == ARR_SZ2);
    v1 = RegEnumM1D(1,(RegEnum)1);
    v2 = RegEnumM1D(1,(RegEnum)10);
    v3 = RegEnumM1D(1,(RegEnum)11);
    v4 = RegEnumM1D(1,(RegEnum)12);
    ArrayOfRegEnumM1D v6(ARR_SZ1, RegEnumM1D(1,(RegEnum)11));
    CHECK((v6 == RegEnumM1D(1,(RegEnum)10)) == false);				// operator == int
    CHECK((v6 == RegEnumM1D(1,(RegEnum)11)) == true);				// operator == int
    CHECK((v6 == RegEnumM1D(1,(RegEnum)12)) == false);				// operator == int
    CHECK((v6 != RegEnumM1D(1,(RegEnum)10)) == true);				// operator != int
    CHECK((v6 != RegEnumM1D(1,(RegEnum)11)) == false);				// operator != int
    CHECK((v6 != RegEnumM1D(1,(RegEnum)12)) == true);				// operator != int
    CHECK((v6 == v2) == false);				// operator == ArrayOfRegEnumM1D
    CHECK((v6 == v3) == true);				// operator == ArrayOfRegEnumM1D
    CHECK((v6 == v4) == false);				// operator == ArrayOfRegEnumM1D
    CHECK((v6 != v2) == true);				// operator != ArrayOfRegEnumM1D
    CHECK((v6 != v3) == false);				// operator != ArrayOfRegEnumM1D
    CHECK((v6 != v4) == true);				// operator != ArrayOfRegEnumM1D
    v1 = RegEnumM1D(1,(RegEnum)11);
    CHECK((v6 == v1) == false);				// different sizes

    v1.Resize(ARR_SZ1);

    ArrayOfRegEnumM1D v7 = v3;				// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == RegEnumM1D(1,(RegEnum)11));
    v3 = RegEnumM1D(1,(RegEnum)9);
    CHECK(v7 == RegEnumM1D(1,(RegEnum)11));				// check smart copy
    CHECK(v3 == RegEnumM1D(1,(RegEnum)9));
    v1 = v6;						// operator = ArrayOfRegEnumM1D
    CHECK(v1 == v6);
    CHECK(v1 == RegEnumM1D(1,(RegEnum)11));

    v1.Resize(ARR_SZ2, RegEnumM1D(1,(RegEnum)0));
    for (ii = 0; ii < ARR_SZ2; ii++)
	v1[ii] = RegEnumM1D(1,(RegEnum)ii);
    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;
    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize() == ARR_SZ1);			// Slice method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == RegEnumM1D(1,(RegEnum)(ii + sstart)));

    const ArrayOfRegEnumM1D v8 = v1;
    RArrayOfRegEnumM1DIter ri1;					// read iterator
    int cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ++ri1)		// Begin, End, operator ++
	CHECK(*ri1 == RegEnumM1D(1,(RegEnum)(cnt++)));
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); --ri1)		// RBegin, REnd, operator --
	CHECK(*ri1 == RegEnumM1D(1,(RegEnum)(cnt--)));
    cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ri1 += 4) {	// Begin, End, operator +=
	CHECK(*ri1 == RegEnumM1D(1,(RegEnum)cnt));
	cnt += 4;
    }
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); ri1 -= 4) {	// Begin, End, operator -=
	CHECK(*ri1 == RegEnumM1D(1,(RegEnum)cnt));
	cnt -= 4;
    }

    v4.Resize(ARR_SZ2);
    cnt = 234;
    RWArrayOfRegEnumM1DIter wi1;
    for (wi1 = v4.Begin(); !wi1.End(); ++wi1)		// Begin, End, operator ++
	*wi1 = RegEnumM1D(1,(RegEnum)(cnt++));
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v4[ii] == RegEnumM1D(1,(RegEnum)(234 + ii)));
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v8[ii] == RegEnumM1D(1,(RegEnum)ii));				// check smart copy

    ArrayOfRegEnumM1D v9(16);
    cnt = 1;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	// should make 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768
	*wi1 = RegEnumM1D(1,(RegEnum)cnt); 
	cnt *= 2;
    }
    // cout << "v9 = " << v9 << endl;
							// recursive iterators
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1)[SITE_1][0];
	for (RWArrayOfRegEnumM1DIter wi2 = wi1; !wi2.End(); ++wi2)
	   cnt += (*wi2)[SITE_1][0];
    }
    CHECK(cnt == 1048576);
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1)[SITE_1][0];
	for (RWArrayOfRegEnumM1DIter wi2 = wi1; !wi2.End(); --wi2)
	   cnt += (*wi2)[SITE_1][0];
    }
    CHECK(cnt == 196589);

    v3 = RegEnumM1D(1,(RegEnum)20);
    CHECK(v2.AnyEqual(RegEnumM1D(1,(RegEnum)(sstart + 2))) == true);		// AnyEqual method
    CHECK(v3.AnyEqual(RegEnumM1D(1,(RegEnum)(6))) == false);			// AnyEqual method
    CHECK(v2.AnyEqual(ArrayOfRegEnumM1D(ARR_SZ1, RegEnumM1D(1,(RegEnum)(sstart + 2)))) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(ArrayOfRegEnumM1D(ARR_SZ1, RegEnumM1D(1,(RegEnum)(6)))) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual(RegEnumM1D(1,(RegEnum)(142))) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual(RegEnumM1D(1,(RegEnum)(20))) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(ArrayOfRegEnumM1D(ARR_SZ1, RegEnumM1D(1,(RegEnum)(142)))) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(ArrayOfRegEnumM1D(ARR_SZ1, RegEnumM1D(1,(RegEnum)(20)))) == false);	// AllNotEqual method

    v4.Resize(ARR_SZ1);
    v4 = RegEnumM1D(1,(RegEnum)ARR_SZ1);
    CHECK(CountNum(true, v2.Equal(RegEnumM1D(1,(RegEnum)(ARR_SZ1)))) == 1);			// Equal method
    CHECK(CountNum(true, v2.Equal(v4)) == 1);				// Equal method
    CHECK(CountNum(true, v2.NotEqual(RegEnumM1D(1,(RegEnum)(ARR_SZ1)))) == (ARR_SZ1 - 1));	// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(v4)) == (ARR_SZ1 - 1));		// NotEqual method

							// MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    ArrayOfRegEnumM1D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v2 = UTL_VOID;
    v1.Resize(10, RegEnumM1D(1,(RegEnum)(20)));
    CHECK(v1 == RegEnumM1D(1,(RegEnum)(20)));
    v2.Resize(10, RegEnumM1D(1,(RegEnum)(30)));
    CHECK(v2 == RegEnumM1D(1,(RegEnum)(30)));
}

// ***************************************************************************** 

TEST(ArrayOfEnumSLTests)
{
    ArrayOfRegEnumSL v1;					// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    ArrayOfRegEnumSL v2(ARR_SZ1);				// initialization constructor, size only
    CHECK(v2.GetSize() == ARR_SZ1);			// GetSize method
    int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
	v2[ii] = RegEnumSL(1,(RegEnum)ii);					// operator index assignment
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == (RegEnum)ii);
    RegEnumSL is1(1,(RegEnum)32);
    RegEnumSL is2(1,(RegEnum)34);
    v2 = is1;
    ArrayOfRegEnumSL v4(ARR_SZ1, is1);
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == is1);				// operator index read
    ArrayOfRegEnumSL v3(ARR_SZ1, is2);			// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == RegEnumSL(1,(RegEnum)34));				// operator index read
    is1 = (RegEnum)34;
    v2 = is1;

    CHECK(v2 == v3);					// operator == ArrayOfRegEnumSL
    CHECK(v3 == is1);					// operator == RegEnumSL

    CHECK((v4 == v2) == false);				// operator == ArrayOfRegEnumSL
    CHECK((v4 == is1) == false);			// operator == RegEnumSL
    CHECK(v4 != v2);					// operator != ArrayOfRegEnumSL
    CHECK(v4 != is1);					// operator != RegEnumSL

    v1.Resize(ARR_SZ2);					// Resize method, no initialization
    CHECK(v1.GetSize() == ARR_SZ2);
    v1 = RegEnumSL(1,(RegEnum)1);
    v2 = RegEnumSL(1,(RegEnum)10);
    v3 = RegEnumSL(1,(RegEnum)11);
    v4 = RegEnumSL(1,(RegEnum)12);
    ArrayOfRegEnumSL v6(ARR_SZ1, RegEnumSL(1,(RegEnum)11));
    CHECK((v6 == RegEnumSL(1,(RegEnum)10)) == false);				// operator == int
    CHECK((v6 == RegEnumSL(1,(RegEnum)11)) == true);				// operator == int
    CHECK((v6 == RegEnumSL(1,(RegEnum)12)) == false);				// operator == int
    CHECK((v6 != RegEnumSL(1,(RegEnum)10)) == true);				// operator != int
    CHECK((v6 != RegEnumSL(1,(RegEnum)11)) == false);				// operator != int
    CHECK((v6 != RegEnumSL(1,(RegEnum)12)) == true);				// operator != int
    CHECK((v6 == v2) == false);				// operator == ArrayOfRegEnumSL
    CHECK((v6 == v3) == true);				// operator == ArrayOfRegEnumSL
    CHECK((v6 == v4) == false);				// operator == ArrayOfRegEnumSL
    CHECK((v6 != v2) == true);				// operator != ArrayOfRegEnumSL
    CHECK((v6 != v3) == false);				// operator != ArrayOfRegEnumSL
    CHECK((v6 != v4) == true);				// operator != ArrayOfRegEnumSL
    v1 = RegEnumSL(1,(RegEnum)11);
    CHECK((v6 == v1) == false);				// different sizes

    v1.Resize(ARR_SZ1);

    ArrayOfRegEnumSL v7 = v3;				// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == RegEnumSL(1,(RegEnum)11));
    v3 = RegEnumSL(1,(RegEnum)9);
    CHECK(v7 == RegEnumSL(1,(RegEnum)11));				// check smart copy
    CHECK(v3 == RegEnumSL(1,(RegEnum)9));
    v1 = v6;						// operator = ArrayOfRegEnumSL
    CHECK(v1 == v6);
    CHECK(v1 == RegEnumSL(1,(RegEnum)11));

    v1.Resize(ARR_SZ2, RegEnumSL(1,(RegEnum)0));
    for (ii = 0; ii < ARR_SZ2; ii++)
	v1[ii] = RegEnumSL(1,(RegEnum)ii);
    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;
    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize() == ARR_SZ1);			// Slice method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == RegEnumSL(1,(RegEnum)(ii + sstart)));

    const ArrayOfRegEnumSL v8 = v1;
    RArrayOfRegEnumSLIter ri1;					// read iterator
    int cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ++ri1)		// Begin, End, operator ++
	CHECK(*ri1 == RegEnumSL(1,(RegEnum)(cnt++)));
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); --ri1)		// RBegin, REnd, operator --
	CHECK(*ri1 == RegEnumSL(1,(RegEnum)(cnt--)));
    cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ri1 += 4) {	// Begin, End, operator +=
	CHECK(*ri1 == RegEnumSL(1,(RegEnum)cnt));
	cnt += 4;
    }
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); ri1 -= 4) {	// Begin, End, operator -=
	CHECK(*ri1 == RegEnumSL(1,(RegEnum)cnt));
	cnt -= 4;
    }

    v4.Resize(ARR_SZ2);
    cnt = 234;
    RWArrayOfRegEnumSLIter wi1;
    for (wi1 = v4.Begin(); !wi1.End(); ++wi1)		// Begin, End, operator ++
	*wi1 = RegEnumSL(1,(RegEnum)(cnt++)); 
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v4[ii] == RegEnumSL(1,(RegEnum)(234 + ii)));
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v8[ii] == RegEnumSL(1,(RegEnum)ii));				// check smart copy

    ArrayOfRegEnumSL v9(16);
    cnt = 1;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	// should make 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768
	*wi1 = RegEnumSL(1,(RegEnum)cnt); 
	cnt *= 2;
    }
    // cout << "v9 = " << v9 << endl;
							// recursive iterators
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1)[0];
	for (RWArrayOfRegEnumSLIter wi2 = wi1; !wi2.End(); ++wi2)
	   cnt += (*wi2)[0];
    }
    CHECK(cnt == 1048576);
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1)[0];
	for (RWArrayOfRegEnumSLIter wi2 = wi1; !wi2.End(); --wi2)
	   cnt += (*wi2)[0];
    }
    CHECK(cnt == 196589);

    v3 = RegEnumSL(1,(RegEnum)20);
    CHECK(v2.AnyEqual(RegEnumSL(1,(RegEnum)(sstart + 2))) == true);		// AnyEqual method
    CHECK(v3.AnyEqual(RegEnumSL(1,(RegEnum)(6))) == false);			// AnyEqual method
    CHECK(v2.AnyEqual(ArrayOfRegEnumSL(ARR_SZ1, RegEnumSL(1,(RegEnum)(sstart + 2)))) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(ArrayOfRegEnumSL(ARR_SZ1, RegEnumSL(1,(RegEnum)(6)))) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual(RegEnumSL(1,(RegEnum)(142))) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual(RegEnumSL(1,(RegEnum)(20))) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(ArrayOfRegEnumSL(ARR_SZ1, RegEnumSL(1,(RegEnum)(142)))) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(ArrayOfRegEnumSL(ARR_SZ1, RegEnumSL(1,(RegEnum)(20)))) == false);	// AllNotEqual method

    v4.Resize(ARR_SZ1);
    v4 = RegEnumSL(1,(RegEnum)ARR_SZ1);
    CHECK(CountNum(true, v2.Equal(RegEnumSL(1,(RegEnum)(ARR_SZ1)))) == 1);			// Equal method
    CHECK(CountNum(true, v2.Equal(v4)) == 1);				// Equal method
    CHECK(CountNum(true, v2.NotEqual(RegEnumSL(1,(RegEnum)(ARR_SZ1)))) == (ARR_SZ1 - 1));	// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(v4)) == (ARR_SZ1 - 1));		// NotEqual method

							// MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    ArrayOfRegEnumSL vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v2 = UTL_VOID;
    v1.Resize(10, RegEnumSL(1,(RegEnum)(20)));
    CHECK(v1 == RegEnumSL(1,(RegEnum)(20)));
    v2.Resize(10, RegEnumSL(1,(RegEnum)(30)));
    CHECK(v2 == RegEnumSL(1,(RegEnum)(30)));
}

// ***************************************************************************** 

TEST(ArrayOfEnumMLTests)
{
    ArrayOfRegEnumML v1;					// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    ArrayOfRegEnumML v2(ARR_SZ1);				// initialization constructor, size only
    CHECK(v2.GetSize() == ARR_SZ1);			// GetSize method
    int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
	v2[ii] = RegEnumML(1,(RegEnum)ii);					// operator index assignment
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == RegEnumML(1,(RegEnum)ii));
    RegEnumML is1(1,(RegEnum)32);
    v2 = is1;
    ArrayOfRegEnumML v4(ARR_SZ1, is1);
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == is1);				// operator index read
    ArrayOfRegEnumML v3(ARR_SZ1, RegEnumML(1,(RegEnum)34));			// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v3[ii] == RegEnumML(1,(RegEnum)34));				// operator index read
    is1 = RegEnumML(1,(RegEnum)34);
    v2 = is1;

    CHECK(v2 == v3);					// operator == ArrayOfRegEnumML
    CHECK(v3 == is1);					// operator == RegEnumML

    CHECK((v4 == v2) == false);				// operator == ArrayOfRegEnumML
    CHECK((v4 == is1) == false);			// operator == RegEnumML
    CHECK(v4 != v2);					// operator != ArrayOfRegEnumML
    CHECK(v4 != is1);					// operator != RegEnumML

    v1.Resize(ARR_SZ2);					// Resize method, no initialization
    CHECK(v1.GetSize() == ARR_SZ2);
    v1 = RegEnumML(1,(RegEnum)1);
    v2 = RegEnumML(1,(RegEnum)10);
    v3 = RegEnumML(1,(RegEnum)11);
    v4 = RegEnumML(1,(RegEnum)12);
    ArrayOfRegEnumML v6(ARR_SZ1, RegEnumML(1,(RegEnum)11));
    CHECK((v6 == RegEnumML(1,(RegEnum)10)) == false);				// operator == int
    CHECK((v6 == RegEnumML(1,(RegEnum)11)) == true);				// operator == int
    CHECK((v6 == RegEnumML(1,(RegEnum)12)) == false);				// operator == int
    CHECK((v6 != RegEnumML(1,(RegEnum)10)) == true);				// operator != int
    CHECK((v6 != RegEnumML(1,(RegEnum)11)) == false);				// operator != int
    CHECK((v6 != RegEnumML(1,(RegEnum)12)) == true);				// operator != int
    CHECK((v6 == v2) == false);				// operator == ArrayOfRegEnumML
    CHECK((v6 == v3) == true);				// operator == ArrayOfRegEnumML
    CHECK((v6 == v4) == false);				// operator == ArrayOfRegEnumML
    CHECK((v6 != v2) == true);				// operator != ArrayOfRegEnumML
    CHECK((v6 != v3) == false);				// operator != ArrayOfRegEnumML
    CHECK((v6 != v4) == true);				// operator != ArrayOfRegEnumML
    v1 = RegEnumML(1,(RegEnum)11);
    CHECK((v6 == v1) == false);				// different sizes

    v1.Resize(ARR_SZ1);

    ArrayOfRegEnumML v7 = v3;				// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == RegEnumML(1,(RegEnum)11));
    v3 = RegEnumML(1,(RegEnum)9);
    CHECK(v7 == RegEnumML(1,(RegEnum)11));				// check smart copy
    CHECK(v3 == RegEnumML(1,(RegEnum)9));
    v1 = v6;						// operator = ArrayOfRegEnumML
    CHECK(v1 == v6);
    CHECK(v1 == RegEnumML(1,(RegEnum)11));

    v1.Resize(ARR_SZ2, RegEnumML(1,(RegEnum)0));
    for (ii = 0; ii < ARR_SZ2; ii++)
	v1[ii] = RegEnumML(1,(RegEnum)ii);
    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;
    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize() == ARR_SZ1);			// Slice method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == RegEnumML(1,(RegEnum)(ii + sstart)));

    const ArrayOfRegEnumML v8 = v1;
    RArrayOfRegEnumMLIter ri1;					// read iterator
    int cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ++ri1)		// Begin, End, operator ++
	CHECK(*ri1 == RegEnumML(1,(RegEnum)(cnt++)));
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); --ri1)		// RBegin, REnd, operator --
	CHECK(*ri1 == RegEnumML(1,(RegEnum)(cnt--)));
    cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ri1 += 4) {	// Begin, End, operator +=
	CHECK(*ri1 == RegEnumML(1,(RegEnum)cnt));
	cnt += 4;
    }
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); ri1 -= 4) {	// Begin, End, operator -=
	CHECK(*ri1 == RegEnumML(1,(RegEnum)cnt));
	cnt -= 4;
    }

    v4.Resize(ARR_SZ2);
    cnt = 234;
    RWArrayOfRegEnumMLIter wi1;
    for (wi1 = v4.Begin(); !wi1.End(); ++wi1)		// Begin, End, operator ++
	*wi1 = RegEnumML(1,(RegEnum)(cnt++));
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v4[ii] == RegEnumML(1,(RegEnum)(234 + ii)));
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK(v8[ii] == RegEnumML(1,(RegEnum)ii));				// check smart copy

    ArrayOfRegEnumML v9(16);
    cnt = 1;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	// should make 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768
	*wi1 = RegEnumML(1,(RegEnum)cnt); 
	cnt *= 2;
    }
    // cout << "v9 = " << v9 << endl;
							// recursive iterators
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1)[SITE_1][0];
	for (RWArrayOfRegEnumMLIter wi2 = wi1; !wi2.End(); ++wi2)
	   cnt += (*wi2)[SITE_1][0];
    }
    CHECK(cnt == 1048576);
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (*wi1)[SITE_1][0];
	for (RWArrayOfRegEnumMLIter wi2 = wi1; !wi2.End(); --wi2)
	   cnt += (*wi2)[SITE_1][0];
    }
    CHECK(cnt == 196589);

    v3 = RegEnumML(1,(RegEnum)20);
    CHECK(v2.AnyEqual(RegEnumML(1,(RegEnum)(sstart + 2))) == true);		// AnyEqual method
    CHECK(v3.AnyEqual(RegEnumML(1,(RegEnum)(6))) == false);			// AnyEqual method
    CHECK(v2.AnyEqual(ArrayOfRegEnumML(ARR_SZ1, RegEnumML(1,(RegEnum)(sstart + 2)))) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(ArrayOfRegEnumML(ARR_SZ1, RegEnumML(1,(RegEnum)(6)))) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual(RegEnumML(1,(RegEnum)(142))) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual(RegEnumML(1,(RegEnum)(20))) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(ArrayOfRegEnumML(ARR_SZ1, RegEnumML(1,(RegEnum)(142)))) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(ArrayOfRegEnumML(ARR_SZ1, RegEnumML(1,(RegEnum)(20)))) == false);	// AllNotEqual method

    v4.Resize(ARR_SZ1);
    v4 = RegEnumML(1,(RegEnum)ARR_SZ1);
    CHECK(CountNum(true, v2.Equal(RegEnumML(1,(RegEnum)(ARR_SZ1)))) == 1);			// Equal method
    CHECK(CountNum(true, v2.Equal(v4)) == 1);				// Equal method
    CHECK(CountNum(true, v2.NotEqual(RegEnumML(1,(RegEnum)(ARR_SZ1)))) == (ARR_SZ1 - 1));	// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(v4)) == (ARR_SZ1 - 1));		// NotEqual method

							// MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    ArrayOfRegEnumML vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v2 = UTL_VOID;
    v1.Resize(10, RegEnumML(1,(RegEnum)(20)));
    CHECK(v1 == RegEnumML(1,(RegEnum)(20)));
    v2.Resize(10, RegEnumML(1,(RegEnum)(30)));
    CHECK(v2 == RegEnumML(1,(RegEnum)(30)));
}


// ***************************************************************************** 

ArrayOfBasicVar gaobv(ARR_SZ1, IntS(29));

TEST(GlobalVarTest)
{
    CHECK(gaobv.GetSize() == ARR_SZ1);
    CHECK(gaobv == IntS(29));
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

