// ****************************** Unison ***************************************
// svars_test.cpp
// Unit test code for structured variables
// ****************************** Unison ***************************************

#include "BaseSharedObject.hxx"
#include "symtab.hxx"
#include "array_typedefs.hxx"
#include "Chrptr1dArray.hxx"
#include "SiteSegmentMap.hxx"
#include "set"
#include "iosfwd"
#include "PinType.hxx"

#include <Unison.h>             // global definitions 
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

using namespace std;

Object GetObject(int val)
{
    stringstream strm;
    strm << "BD_Site_" << (val % 15);
    return Object(strm.str().c_str());
}

std::string GetObjectString(int val)
{
    stringstream strm;
    strm << "BD_Site_" << (val % 15);
    return strm.str();
}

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
        /*if (v1[*si1] < val)
            res.anyl = true;
        if (v1[*si1] <= val)
            res.anyle = true;
        if (v1[*si1] > val)
            res.anyg = true;
        if (v1[*si1] >= val)
            res.anyge = true;*/
        if (v1[*si1] != val)
            res.alleq = false;
        if (v1[*si1] == val)
            res.allneq = false;
        /*if (v1[*si1] >= val)
            res.alll = false;
        if (v1[*si1] > val)
            res.allle = false;
        if (v1[*si1] <= val)
            res.allg = false;
        if (v1[*si1] < val)
            res.allge = false;*/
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
        /*if (v1[*si1] < v2[*si1])
            res.anyl = true;
        if (v1[*si1] <= v2[*si1])
            res.anyle = true;
        if (v1[*si1] > v2[*si1])
            res.anyg = true;
        if (v1[*si1] >= v2[*si1])
            res.anyge = true;*/
        if (v1[*si1] != v2[*si1])
            res.alleq = false;
        if (v1[*si1] == v2[*si1])
            res.allneq = false;
        /*if (v1[*si1] >= v2[*si1])
            res.alll = false;
        if (v1[*si1] > v2[*si1])
            res.allle = false;
        if (v1[*si1] <= v2[*si1])
            res.allg = false;
        if (v1[*si1] < v2[*si1])
            res.allge = false;*/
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
        /*res.lt[*si1] = (v1[*si1] < val);
        res.ltoeq[*si1] = (v1[*si1] <= val);
        res.gt[*si1] = (v1[*si1] > val);
        res.gtoeq[*si1] = (v1[*si1] >= val);*/
    }
}

template <class RT, class CT>
void TestMMVals(CompStruct &res, const RT &v1, const CT &v2)
{
    res.Init();
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1) {
        res.eq[*si1] = (v1[*si1] == v2[*si1]);
        res.neq[*si1] = (v1[*si1] != v2[*si1]);
        /*res.lt[*si1] = (v1[*si1] < v2[*si1]);
        res.ltoeq[*si1] = (v1[*si1] <= v2[*si1]);
        res.gt[*si1] = (v1[*si1] > v2[*si1]);
        res.gtoeq[*si1] = (v1[*si1] >= v2[*si1]);*/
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

TEST(ObjectSTests)
{
    //ObjectS o1 = "BD_2_Sites";
    //ObjectS o1 = (const char *) &"BD_3_Sites";
    ObjectS v1;
    CHECK((Object)v1 == UTL_VOID);                      // default object value, operator Object
    v1 = GetObject(10);
    CHECK((Object)v1 == GetObject(10));              // operator =, operator Object
    CHECK(v1 == GetObject(10));                      // operator =, operator Object
    CHECK(v1 == GetObject(10));                      // operator == Object
    CHECK(v1 != GetObject(9));                       // operator != Object

    ObjectS v2("BD_3_Sites");                           // Object constructor
    CHECK(v2 == "BD_3_Sites");
    CHECK(v2 != v1);                                    // operator != ObjectS
    v1 = v2;                                            // operator = ObjectS
    CHECK(v2 == v1);                                    // operator == ObjectS

    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    ObjectS vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v1 = "BD_3_Sites";
    CHECK(v1 == "BD_3_Sites");
    v2 = "BD_2_Sites";
    CHECK(v2 == "BD_2_Sites");
}
// ***************************************************************************** 

TEST(ObjectMTests)
{
    ObjectM v1;
    SiteIter si1;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        CHECK((Object)v1[*si1] == UTL_VOID);                    // default integer value
    v1 = GetObject(10);
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        CHECK((Object)v1[*si1] == GetObject(10));                    // operator []
    CHECK(v1 == GetObject(10));                                      // operator == Object (all equal)
    CHECK(v1 == ObjectS(GetObject(10)));                             // operator == ObjectS (all equal)
    CHECK(v1 != GetObject(11));                                      // operator != Object (all equal)
    CHECK(v1 != ObjectS(GetObject(11)));                             // operator != ObjectS (all equal)
    CHECK(v1.AnyEqual(GetObject(10)));                               // AnyEqual method
    CHECK(v1.AnyEqual(GetObject(9)) == false);                       // AnyEqual method
    v1[SITE_3] = GetObject(11);                                      // site assignment
    CHECK((v1 == GetObject(10)) == false);                           // operator == Object (all equal)
    CHECK((v1 != GetObject(10)) == true);                           // operator != Object (all equal)
    CHECK(v1 != GetObject(9));                                       // operator != Object (all equal)
    CHECK(v1.AnyEqual(GetObject(10)));                               // AnyEqual method
    CHECK(v1.AnyEqual(GetObject(11)));                               // AnyEqual method
    v1[SITE_2] = GetObject(9);                                       // site assignment
    CHECK((v1 != GetObject(9)) == true);                            // operator != Object (all equal)

    CHECK(v1[SITE_1] == GetObject(10));                              // check values
    CHECK(v1[SITE_2] == GetObject(9));                               // check values
    CHECK(v1[SITE_3] == GetObject(11));                              // check values
    CHECK(v1[SITE_4] == GetObject(10));                              // check values
    ObjectM v2 = v1;                                    // initialization constructor = ObjectM
    CHECK(v2[SITE_1] == GetObject(10));                              // check values
    CHECK(v2[SITE_2] == GetObject(9));                               // check values
    CHECK(v2[SITE_3] == GetObject(11));                              // check values
    CHECK(v2[SITE_4] == GetObject(10));                              // check values
    ObjectM v3(GetObject(0));                                       // initialization constructor = Object
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        CHECK(v3[*si1] == GetObject(0));                             // operator []

    AnyAllStruct res;
    TestMSVals(res, v3, GetObject(0));
    CHECK((v3 == GetObject(0)) == res.alleq);
    CHECK((v3.AnyEqual(GetObject(0))) == res.anyeq);
    CHECK((v3 != GetObject(0)) == res.anyneq);
    CHECK((v3.AllNotEqual(GetObject(0))) == res.allneq);
    TestMSVals(res, v3, GetObject(1));
    CHECK((v3 == GetObject(1)) == res.alleq);
    CHECK((v3.AnyEqual(GetObject(1))) == res.anyeq);
    CHECK((v3 != GetObject(1)) == res.anyneq);
    CHECK((v3.AllNotEqual(GetObject(1))) == res.allneq);
    TestMSVals(res, v3, GetObject(2));
    CHECK((v3 == GetObject(2)) == res.alleq);
    CHECK((v3.AnyEqual(GetObject(2))) == res.anyeq);
    CHECK((v3 != GetObject(2)) == res.anyneq);
    CHECK((v3.AllNotEqual(GetObject(2))) == res.allneq);

    ObjectM v4(GetObject(3));                                       // Object constructor
    CHECK(v4 == GetObject(3));                                       // operator == Object
    CHECK(v4 == ObjectS(GetObject(3)));                              // operator == ObjectS
    CHECK(v4 != v3);                                    // operator != ObjectM
    v3 = v4;                                            // operator = ObjectM
    CHECK(v4 == v3);                                    // operator == ObjectM
    v1 = GetObject(10);
    v1[SITE_3] = GetObject(11);
    v1[SITE_2] = GetObject(9);
    BoolM b1 = v1.Equal(GetObject(10));                              // Equal method
    CHECK(b1[SITE_1] == true);
    CHECK(b1[SITE_2] == false);
    CHECK(b1[SITE_3] == false);
    CHECK(b1[SITE_4] == true);
    b1 = v1.NotEqual(GetObject(10));                         // NotEqual method
    CHECK(b1[SITE_1] == false);
    CHECK(b1[SITE_2] == true);
    CHECK(b1[SITE_3] == true);
    CHECK(b1[SITE_4] == false);

    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    ObjectM vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v1 = "BD_3_Sites";
    CHECK(v1 == "BD_3_Sites");
    v2 = "BD_2_Sites";
    CHECK(v2 == "BD_2_Sites");
}

// ***************************************************************************** 
#define ARR_SZ1         64
#define ARR_SZ2         (ARR_SZ1 * 2)

TEST(ObjectS1DTests1)
{
    ObjectS1D v1;                                       // default constructor
    CHECK(v1.GetSize() == 0);                           // GetSize method
    ObjectS1D v2(ARR_SZ1);                              // initialization constructor, size only
    CHECK(v2.GetSize() == ARR_SZ1);                     // GetSize method
    int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
        v2[ii] = GetObject(ii);                      // operator index assignment
    for (ii = 0; ii < ARR_SZ1; ii++)
        CHECK(v2[ii] == GetObject(ii));
    v2 = "BD_2_Sites";                                         // operator = Object
    for (ii = 0; ii < ARR_SZ1; ii++)
        CHECK(v2[ii] == "BD_2_Sites");                         // operator index read
    ObjectS1D v3(ARR_SZ1, "BD_3_Sites");                     // initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
        CHECK(v3[ii] == "BD_3_Sites");                       // operator index read

    v2 = "BD_3_Sites";

    for (ii = 0; ii < ARR_SZ1; ii++)
        CHECK(v2[ii] == "BD_3_Sites");
    CHECK(v2 == v3);                                    // operator == ObjectS1D
    CHECK(v2 == "BD_3_Sites");                               // operator == Object

    v3 = "BD_2_Sites";

    for (ii = 0; ii < ARR_SZ1; ii++)
        CHECK(v3[ii] == "BD_2_Sites");
    CHECK((v2 == v3) == false);                         // operator == ObjectS1D
    CHECK((v3 == "BD_3_Sites") == false);                    // operator == Object
    CHECK(v2 != v3);                                    // operator != ObjectS1D
    CHECK(v3 != "BD_3_Sites");                               // operator != Object

    v1.Resize(ARR_SZ2);                                 // Resize method, no initialization
    CHECK(v1.GetSize() == ARR_SZ2);
    ObjectS1D v4 = v1;
    ObjectS1D v5 = v2;

    v2 = GetObject(10);
    v3 = GetObject(11);
    v5 = GetObject(12);
    ObjectS1D v6(ARR_SZ1, GetObject(11));
    CHECK((v6 == GetObject(10)) == false);           // operator == Object
    CHECK((v6 == GetObject(11)) == true);            // operator == Object
    CHECK((v6 == GetObject(12)) == false);           // operator == Object
    CHECK((v6 != GetObject(10)) == true);            // operator != Object
    CHECK((v6 != GetObject(11)) == false);           // operator != Object
    CHECK((v6 != GetObject(12)) == true);            // operator != Object
    CHECK((v6 == v2) == false);                         // operator == ObjectS1D
    CHECK((v6 == v3) == true);                          // operator == ObjectS1D
    CHECK((v6 == v5) == false);                         // operator == ObjectS1D
    CHECK((v6 != v2) == true);                          // operator != ObjectS1D
    CHECK((v6 != v3) == false);                         // operator != ObjectS1D
    CHECK((v6 != v5) == true);                          // operator != ObjectS1D
    v1 = GetObject(11);
    CHECK((v6 == v1) == false);                         // different sizes

    v1.Resize(ARR_SZ1);
    v4.Resize(ARR_SZ1);

    ObjectS1D v7 = v3;                                  // copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == GetObject(11));
    v3 = GetObject(9);
    CHECK(v7 == GetObject(11));                      // check smart copy
    CHECK(v3 == GetObject(9));
    v1 = v6;                                            // operator = ObjectS1D
    CHECK(v1 == v6);
    CHECK(v1 == GetObject(11));

    v1.Resize(ARR_SZ2, GetObject(0));
    for (ii = 0; ii < ARR_SZ2; ii++)
        v1[ii] = GetObject(ii);
    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;

    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize() == ARR_SZ1);                     // Slice method
    for (ii = 0; ii < ARR_SZ1; ii++)
        CHECK(v2[ii] == GetObject(ii + sstart));

    const ObjectS1D v8 = v1;
    RObjectS1DIter ri1;                                 // read iterator
    int cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ++ri1)           // Begin, End, operator ++
        CHECK(*ri1 == GetObject(cnt++));
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); --ri1)         // RBegin, REnd, operator --
        CHECK(*ri1 == GetObject(cnt--));
    cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ri1 += 4) {      // Begin, End, operator +=
        CHECK(*ri1 == GetObject(cnt));
        cnt += 4;
    }
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); ri1 -= 4) {    // Begin, End, operator -=
        CHECK(*ri1 == GetObject(cnt));
        cnt -= 4;
    }

    v4.Resize(ARR_SZ2);
    cnt = 0;
    RWObjectS1DIter wi1;
    for (wi1 = v4.Begin(); !wi1.End(); ++wi1)           // Begin, End, operator ++
        *wi1 = GetObject(cnt++); 
    for (ii = 0; ii < ARR_SZ2; ii++)
        CHECK(v4[ii] == GetObject(ii));
    for (ii = 0; ii < ARR_SZ2; ii++)
        CHECK(v8[ii] == GetObject(ii));              // check smart copy

    ObjectS1D v9(16);
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {         // Begin, End, operator ++
        cnt++;
    }
    // cout << "v9 = " << v9 << endl;
                                                        // recursive iterators
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {         // Begin, End, operator ++
        cnt ++;
        for (RWObjectS1DIter wi2 = wi1; !wi2.End(); ++wi2)
           cnt ++;
    }
    CHECK_EQUAL(152,cnt);

    v3 = GetObject(20);
    CHECK(v2.AnyEqual(GetObject(sstart + 2)) == true);                       // AnyEqual method
    CHECK(v3.AnyEqual(GetObject(6)) == false);                               // AnyEqual method
    CHECK(v2.AnyEqual(ObjectS1D(ARR_SZ1, GetObject(sstart + 2))) == true);   // AnyEqual method
    CHECK(v3.AnyEqual(ObjectS1D(ARR_SZ1, GetObject(6))) == false);           // AnyEqual method
    CHECK(v2.AllNotEqual(UTL::Object()) == true);                    // AllNotEqual method
    CHECK(v3.AllNotEqual(GetObject(20)) == false);                           // AllNotEqual method
    CHECK(v2.AllNotEqual(ObjectS1D(ARR_SZ1, UTL::Object())) == true);// AllNotEqual method
    CHECK(v3.AllNotEqual(ObjectS1D(ARR_SZ1, GetObject(20))) == false);       // AllNotEqual method

    v2[0] = "BD_5_Sites";

    v4.Resize(ARR_SZ1);
    v4 = "BD_5_Sites";
    CHECK_EQUAL(1,CountNum(true, v2.Equal("BD_5_Sites")));                  // Equal method
    CHECK_EQUAL(1,CountNum(true, v2.Equal(v4)));                    // Equal method
    CHECK_EQUAL(ARR_SZ1-1,CountNum(true, v2.NotEqual("BD_5_Sites")));       // NotEqual method
    CHECK_EQUAL(ARR_SZ1-1,CountNum(true, v2.NotEqual(v4)));         // NotEqual method

                                                        // MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    ObjectS1D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v2 = UTL_VOID;
    v1.Resize(10, "BD_3_Sites");
    CHECK(v1 == "BD_3_Sites");
    v2.Resize(10, "BD_2_Sites");
    CHECK(v2 == "BD_2_Sites");
}

// ***************************************************************************** 

TEST(ObjectM1DTests)
{
    ObjectM1D v1(5),v2(1);


    ObjectM1D b3 = ObjectS1D(19,"BD_2_Sites");
    CHECK_EQUAL("BD_2_Sites",b3);
    CHECK_EQUAL(19,b3.GetSize());
    b3[SITE_1][18] = "BD_3_Sites";
    CHECK_EQUAL("BD_2_Sites",b3[SITE_1][0]);
    CHECK(!(b3[SITE_1][18] == "BD_2_Sites"));
    CHECK_EQUAL("BD_3_Sites",b3[SITE_1][18]);
    b3[SITE_1] = "BD_5_Sites";
    CHECK_EQUAL("BD_5_Sites",b3[SITE_1][0]);
    CHECK_EQUAL("BD_5_Sites",b3[SITE_1][18]);
    
    v1 = ObjectS1D(10,"BD_3_Sites");
    CHECK_EQUAL("BD_3_Sites",v1);
    CHECK_EQUAL(10,v1.GetSize());
    v1[SITE_1][9] = "BD_2_Sites";
    CHECK_EQUAL("BD_3_Sites",v1[SITE_1][0]);
    CHECK(!(v1[SITE_1][9] == "BD_3_Sites"));
    CHECK_EQUAL("BD_2_Sites",v1[SITE_1][9]);
    v1[SITE_1] = "BD_5_Sites";
    CHECK_EQUAL("BD_5_Sites",v1[SITE_1][0]);
    CHECK_EQUAL("BD_5_Sites",v1[SITE_1][9]);

    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;

    SiteIter si1;
    int ii;
    v1.Resize(ARR_SZ2, 0);
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (ii = 0; ii < ARR_SZ2; ii++)
	     v1[*si1][ii] = GetObject(ii);
    IntM startM(sstart),stopM(sstop);

    v2 = v1.Slice(startM, stopM);
    CHECK(v2.GetSize() == ARR_SZ1);
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK_EQUAL(GetObject(ii + sstart), v2[ii]);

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
        CHECK_EQUAL(GetObject(ii + sstart)     , v2[SITE_1][ii]);
        CHECK_EQUAL(GetObject((ii + sstart)+10), v2[SITE_2][ii]);
        CHECK_EQUAL(GetObject((ii + sstart)+15), v2[SITE_3][ii]);
        CHECK_EQUAL(GetObject((ii + sstart)+20), v2[SITE_4][ii]);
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
	CHECK_EQUAL(GetObject(ii + sstart), v2[ii]);


    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    ObjectM1D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);
}

// ***************************************************************************** 

TEST(ObjectM2DTests)
{
    const int ARR22_SZ1 = 4;
    const int ARR21_SZ1 = 2;

    const int ARR22_SZ2 = (2 * ARR22_SZ1);
    const int ARR21_SZ2 = (2 * ARR21_SZ1);

    ObjectM2D v1;						// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    CHECK(v1.GetSize(1) == 0);				// GetSize(dim) method
    CHECK(v1.GetSize(2) == 0);				// GetSize(dim) method
    SiteIter si1;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v1[*si1].GetSize() == 0);			// operator index SITE
    ObjectM2D v2(ARR22_SZ1, ARR21_SZ1);			// initialization constructor, size only
    CHECK(v2.GetSize() == (ARR22_SZ1 * ARR21_SZ1));	// GetSize method
    CHECK(v2.GetSize(1) == ARR21_SZ1);			// GetSize(dim) method
    CHECK(v2.GetSize(2) == ARR22_SZ1);			// GetSize(dim) method
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK(v2[*si1].GetSize(1) == ARR21_SZ1);	// operator index SITE
    int ii = 0;
    for (ii = 0; ii < ARR22_SZ1; ii++)
        v2.SetValue(ii, ObjectM1D(ARR21_SZ1, GetObject(ii)));	// SetValue method
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v2[ii] == GetObject(ii));			// operator index
    v2 = GetObject(32);					// operator = const char *
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v2[ii] == GetObject(32));			// operator index read
    ObjectM2D v3(ARR22_SZ1, ARR21_SZ1, GetObject(34));			// initialization constructor, size and value
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v3[ii] == GetObject(34));			// operator index read

    ObjectM2D v4(ARR22_SZ2, ARR22_SZ1);
    ObjectS2D sv1(ARR22_SZ1, ARR21_SZ1), sv2(ARR22_SZ1, ARR21_SZ1), sv3(ARR22_SZ1, ARR21_SZ1), sv4(ARR22_SZ1, ARR21_SZ1);

    sv4 = GetObject(3);
    for (ii = 0; ii < ARR22_SZ1; ii++) {
	sv1[ii] = GetObject(ii + 1);
	sv2[ii] = GetObject(((ii + 1) * 10) + 3);
	sv3[ii] = GetObject(((ii + 1) * 100) + 33);
    }
    v2 = sv1;						// operator = ObjectS2D
    CHECK(v2 == sv1);
    
    v2 = GetObject(10);
    v3 = GetObject(11);
    ObjectM2D v6(ARR22_SZ1, ARR21_SZ1, GetObject(11));
    CHECK((v6 == GetObjectString(10).c_str()) == false);			// operator == const char *
    CHECK((v6 == GetObjectString(11).c_str()) == true);			// operator == const char *
    CHECK((v6 == GetObjectString(12).c_str()) == false);			// operator == const char *
    CHECK((v6 != GetObjectString(10).c_str()) == true);			// operator != const char *
    CHECK((v6 != GetObjectString(11).c_str()) == false);			// operator != const char *
    CHECK((v6 != GetObjectString(12).c_str()) == true);			// operator != const char *
    CHECK((v6 == v2) == false);				// operator == ObjectM2D
    CHECK((v6 == v3) == true);				// operator == ObjectM2D
    CHECK((v6 != v2) == true);				// operator != ObjectM2D
    CHECK((v6 != v3) == false);				// operator != ObjectM2D
    v1.Resize(1, 1);
    v1 = GetObject(11);
    CHECK((v6 == v1) == false);				// different sizes

    sv1 = GetObject(10);
    sv2 = GetObject(11);
    sv3 = GetObject(12);
    CHECK((v6 == sv1) == false);			// operator == ObjectS2D
    CHECK((v6 == sv2) == true);				// operator == ObjectS2D
    CHECK((v6 == sv3) == false);			// operator == ObjectS2D
    CHECK((v6 != sv1) == true);				// operator != ObjectS2D
    CHECK((v6 != sv2) == false);			// operator != ObjectS2D
    CHECK((v6 != sv3) == true);				// operator != ObjectS2D

    v1.Resize(ARR22_SZ1, ARR21_SZ1);
    v4.Resize(ARR22_SZ1, ARR21_SZ1);

    ObjectM2D v7 = v3;					// copy constructor
    CHECK(v7 == v3);
    CHECK(v7 == GetObject(11));
    v3 = GetObject(9);
    CHECK(v7 == GetObject(11));				// check smart copy
    CHECK(v3 == GetObject(9));
    v1 = v6;						// operator = ObjectM2D
    CHECK(v1 == v6);
    CHECK(v1 == GetObject(11));

    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (ii = 0; ii < ARR22_SZ1; ii++)
	    v4[*si1][ii] = GetObject(1 + ii);

    v3 = GetObject(3);

    v1.Resize(ARR22_SZ2, ARR22_SZ1, 0);
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (ii = 0; ii < ARR22_SZ2; ii++)
	     v1[*si1][ii] = GetObject(ii);
    int sstart = ARR22_SZ2 / 4;
    int sstop = ((ARR22_SZ2 / 4) + ARR22_SZ1) - 1;
    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize(2) == ARR22_SZ1);			// Slice method
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v2[ii] == GetObject(ii + sstart));

    int nsites = 0;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	nsites++;
    
    ObjectM2D v9(16);
    v3.Resize(ARR22_SZ1, ARR21_SZ2);
    v3 = GetObject(60);
    CHECK(v2.AnyEqual(GetObject(sstart + 2)) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(GetObject(6)) == false);			// AnyEqual method
    CHECK(v2.AnyEqual(ObjectS2D(ARR22_SZ1, ARR21_SZ2, GetObject(sstart + 2))) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(ObjectS2D(ARR22_SZ1, ARR21_SZ2, GetObject(6))) == false);		// AnyEqual method
    CHECK(v2.AnyEqual(ObjectM2D(ARR22_SZ1, ARR21_SZ2, GetObject(sstart + 2))) == true);	// AnyEqual method
    CHECK(v3.AnyEqual(ObjectM2D(ARR22_SZ1, ARR21_SZ2, GetObject(6))) == false);		// AnyEqual method
    CHECK(v2.AllNotEqual(GetObject(142)) == true);		// AllNotEqual method
    CHECK(v3.AllNotEqual(GetObject(60)) == false);			// AllNotEqual method
    CHECK(v2.AllNotEqual(ObjectS2D(ARR22_SZ1, ARR21_SZ2, GetObject(142))) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(ObjectS2D(ARR22_SZ1, ARR21_SZ2, GetObject(60))) == false);	// AllNotEqual method
    CHECK(v2.AllNotEqual(ObjectM2D(ARR22_SZ1, ARR21_SZ2, GetObject(142))) == true);	// AllNotEqual method
    CHECK(v3.AllNotEqual(ObjectM2D(ARR22_SZ1, ARR21_SZ2, GetObject(60))) == false);	// AllNotEqual method

    v4.Resize(ARR22_SZ1, ARR21_SZ2);
    v4 = GetObject(ARR22_SZ1);
    ObjectS2D sv5(ARR22_SZ1, ARR21_SZ2, GetObject(ARR22_SZ1));
    CHECK(CountNum(true, v2.Equal(GetObject(ARR22_SZ1))) == (nsites * ARR21_SZ2));			// Equal method
    CHECK(CountNum(true, v2.Equal(sv5)) == (nsites * ARR21_SZ2));				// Equal method
    CHECK(CountNum(true, v2.Equal(v4)) == (nsites * ARR21_SZ2));				// Equal method
    CHECK(CountNum(true, v2.NotEqual(GetObject(ARR22_SZ1))) == (nsites * ARR21_SZ2) * (ARR22_SZ1 - 1));	// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(sv5)) == (nsites * ARR21_SZ2) * (ARR22_SZ1 - 1));		// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(v4)) == (nsites * ARR21_SZ2) * (ARR22_SZ1 - 1));		// NotEqual method

    ObjectM2D v11 = ObjectS2D(19,19,GetObject(42));
    CHECK_EQUAL(GetObject(42),v11);
    CHECK_EQUAL(19*19,v11.GetSize());
    CHECK_EQUAL(19,v11.GetSize(1));
    CHECK_EQUAL(19,v11.GetSize(2));
    v11[SITE_1][18][18] = GetObject(5);
    CHECK_EQUAL(GetObject(42),v11[SITE_1][0]);
    CHECK_EQUAL(GetObject(42),v11[SITE_1][0][0]);
    CHECK(!(v11[SITE_1][18] == GetObject(42)));
    CHECK_EQUAL(GetObject(42),v11[SITE_1][18][0]);
    CHECK_EQUAL(GetObject(5),v11[SITE_1][18][18]);
    v11[SITE_1][18] = GetObject(5);
    CHECK_EQUAL(GetObject(5),v11[SITE_1][18][0]);
    CHECK_EQUAL(GetObject(5),v11[SITE_1][18][18]);
    v11[SITE_1] = GetObject(24);
    CHECK_EQUAL(GetObject(24),v11[SITE_1][0]);
    CHECK_EQUAL(GetObject(24),v11[SITE_1][0][0]);
    CHECK_EQUAL(GetObject(24),v11[SITE_1][9][0]);
    CHECK_EQUAL(GetObject(24),v11[SITE_1][9][18]);
    
    v1 = ObjectS2D(10,19,GetObject(5));
    CHECK_EQUAL(GetObject(5),v1);
    CHECK_EQUAL(10*19,v1.GetSize());
    CHECK_EQUAL(19,v1.GetSize(1));
    CHECK_EQUAL(10,v1.GetSize(2));
    v1[SITE_1][9][18] = GetObject(42);
    CHECK_EQUAL(GetObject(5),v1[SITE_1][0]);
    CHECK_EQUAL(GetObject(5),v1[SITE_1][0][0]);
    CHECK(!(v1[SITE_1][9] == GetObject(42)));
    CHECK_EQUAL(GetObject(5),v1[SITE_1][9][0]);
    CHECK_EQUAL(GetObject(42),v1[SITE_1][9][18]);
    v1[SITE_1][9] = GetObject(42);
    CHECK_EQUAL(GetObject(42),v1[SITE_1][9][0]);
    CHECK_EQUAL(GetObject(42),v1[SITE_1][9][18]);
    v1[SITE_1] = GetObject(24);
    CHECK_EQUAL(GetObject(24),v1[SITE_1][0]);
    CHECK_EQUAL(GetObject(24),v1[SITE_1][0][0]);
    CHECK_EQUAL(GetObject(24),v1[SITE_1][9][0]);
    CHECK_EQUAL(GetObject(24),v1[SITE_1][9][18]);

    const ObjectM1D m1d1( 15, GetObject(42) );
    ObjectM1D m1d2( 15, GetObject(10) );
    m1d2[SITE_1][0] = GetObject(20);
    m1d2[SITE_2][1] = GetObject(30);
    m1d2[SITE_3][2] = GetObject(40);
    ObjectM2D v12( m1d1 ),v13(m1d2);
    CHECK_EQUAL(m1d1,v12[0]);
    CHECK_EQUAL(m1d2,v13[0]);
    v12 = m1d2;
    v13 = m1d1;
    CHECK_EQUAL(m1d2,v12[0]);
    CHECK_EQUAL(m1d1,v13[0]);
    v12 = GetObject(42);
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
    ObjectM2D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);
}

TEST(ObjectS2DTests)
{
    const int ARR22_SZ1 = 4;
    const int ARR21_SZ1 = 2;

    const int ARR22_SZ2 = (2 * ARR22_SZ1);
    const int ARR21_SZ2 = (2 * ARR21_SZ1);

    ObjectS2D v1;					// default constructor
    CHECK(v1.GetSize() == 0);				// GetSize method
    CHECK(v1.GetSize(1) == 0);				// GetSize(dim) method
    CHECK(v1.GetSize(2) == 0);				// GetSize(dim) method
    ObjectS2D v2(ARR22_SZ1, ARR21_SZ1);			// initialization constructor, size only
    CHECK(v2.GetSize() == (ARR22_SZ1 * ARR21_SZ1));	// GetSize method
    CHECK(v2.GetSize(1) == ARR21_SZ1);			// GetSize(dim) method
    CHECK(v2.GetSize(2) == ARR22_SZ1);			// GetSize(dim) method
    int ii = 0;
    for (ii = 0; ii < ARR22_SZ1; ii++)
	v2[ii] = GetObject(ii);				// operator index assignment
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v2[ii] == GetObject(ii));
    v2 = GetObject(32);					// operator = ObjectS
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v2[ii] == GetObject(32));			// operator index read
    ObjectS2D v3(ARR22_SZ1, ARR21_SZ1, GetObject(34));			// initialization constructor, size and value
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v3[ii] == GetObject(34));			// operator index read

    CHECK((v2 == v3) == false);				// operator == ObjectS2D
    CHECK((v3 == GetObject(33)) == false);			// operator == ObjectS
    CHECK(v2 != v3);					// operator != ObjectS2D
    CHECK(v3 != GetObject(33));				// operator != ObjectS

    v1.Resize(ARR22_SZ2, ARR21_SZ2);			// Resize method, no initialization
    CHECK(v1.GetSize() == (ARR22_SZ2 * ARR21_SZ2));

    v2 = GetObject(10);
    v3 = GetObject(11);
    ObjectS2D v5(ARR22_SZ1, ARR21_SZ1, GetObject(12));
    ObjectS2D v6(ARR22_SZ1, ARR21_SZ1, GetObject(11));
    CHECK((v6 == GetObject(10)) == false);			// operator == ObjectS
    CHECK((v6 == GetObject(11)) == true);			// operator == ObjectS
    CHECK((v6 == GetObject(12)) == false);			// operator == ObjectS
    CHECK((v6 != GetObject(10)) == true);			// operator != ObjectS
    CHECK((v6 != GetObject(11)) == false);			// operator != ObjectS
    CHECK((v6 != GetObject(12)) == true);			// operator != ObjectS
    CHECK((v6 == v2) == false);				// operator == ObjectS2D
    CHECK((v6 == v3) == true);				// operator == ObjectS2D
    CHECK((v6 == v5) == false);				// operator == ObjectS2D
    CHECK((v6 != v2) == true);				// operator != ObjectS2D
    CHECK((v6 != v3) == false);				// operator != ObjectS2D
    CHECK((v6 != v5) == true);				// operator != ObjectS2D
    v1 = GetObject(11);
    CHECK((v6 == v1) == false);				// different sizes

    v1.Resize(ARR22_SZ1, ARR21_SZ1);
    ObjectS2D v4(ARR22_SZ1, ARR21_SZ1);

    ObjectS2D v7 = v3;
    CHECK(v7 == v3);
    CHECK(v7 == GetObject(11));
    v3 = GetObject(9);
    CHECK(v7 == GetObject(11));				// check smart copy
    CHECK(v3 == GetObject(9));
    v1 = v6;						// operator = ObjectS2D
    CHECK(v1 == v6);
    CHECK(v1 == GetObject(11));

    for (ii = 0; ii < ARR22_SZ1; ii++)
	v4[ii] = GetObject(1 + ii);
    v5 = v4;
    v3 = GetObject(3);

    v1.Resize(ARR22_SZ2, ARR21_SZ2, 0);
    for (ii = 0; ii < ARR22_SZ2; ii++)
	v1[ii] = GetObject(ii);
    int sstart = ARR22_SZ2 / 4;
    int sstop = ((ARR22_SZ2 / 4) + ARR22_SZ1) - 1;
    v2 = v1.Slice(sstart, sstop);
    CHECK(v2.GetSize(2) == ARR22_SZ1);			// Slice method
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK(v2[ii] == GetObject(ii + sstart));

    const ObjectS2D v8 = v1;
    RObjectS2DIter ri1;					// read iterator
    int cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ++ri1)		// Begin, End, operator ++
	CHECK(*ri1 == GetObject(cnt++));
    cnt = ARR22_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); --ri1)		// RBegin, REnd, operator --
	CHECK(*ri1 == GetObject(cnt--));
    cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ri1 += 4) {	// Begin, End, operator +=
	CHECK(*ri1 == GetObject(cnt));
	cnt += 4;
    }
    cnt = ARR22_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); ri1 -= 4) {	// Begin, End, operator -=
	CHECK(*ri1 == GetObject(cnt));
	cnt -= 4;
    }

    v4.Resize(ARR22_SZ2, ARR21_SZ2);
    cnt = 234;
    RWObjectS2DIter wi1;
    for (wi1 = v4.Begin(); !wi1.End(); ++wi1)		// Begin, End, operator ++
	*wi1 = GetObject(cnt++); 
    for (ii = 0; ii < ARR22_SZ2; ii++)
	CHECK(v4[ii] == GetObject(234 + ii));
    for (ii = 0; ii < ARR22_SZ2; ii++)
	CHECK(v8[ii] == GetObject(ii));			// check smart copy

    ii = 0;

    ObjectS2D v9(16,1);
    cnt = 1;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	*wi1 = GetObject(10);
    }
							// recursive iterators
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	for (RWObjectS2DIter wi2 = wi1; !wi2.End(); ++wi2)
	   CHECK_EQUAL(GetObject(10), (*wi2));
    }
                                                       // test cascading iterators

    ii = 0;
    for (wi1 = v7.Begin(); !wi1.End(); ++wi1)
        for (RWObjectS1DIter wi3 = (*wi1).Begin(); !wi3.End(); ++wi3, ++ii)
            (*wi3) = GetObject(ii);

    ii--;
                                                        // and conversion of RW to R iterator
    for (ri1 = v7.RBegin(); !ri1.REnd(); --ri1)
        for (RObjectS1DIter ri3 = (*ri1).RBegin(); !ri3.REnd(); --ri3, --ii)
            CHECK((*ri3) == GetObject(ii));

    v3 = GetObject(20);
    CHECK(v2.AnyEqual(GetObject(sstart + 2)) == true);		// AnyEqual method
    CHECK(v3.AnyEqual(GetObject(6)) == false);			// AnyEqual method
    CHECK(v2.AllNotEqual(GetObject(142)) == true);		        // AllNotEqual method
    CHECK(v3.AllNotEqual(GetObject(20)) == false);			// AllNotEqual method

    v4.Resize(ARR22_SZ1, ARR21_SZ2);
    v4 = GetObject(ARR22_SZ1);
    CHECK(CountNum(true, v2.Equal(GetObject(ARR22_SZ1))) == ARR21_SZ2);		// Equal method
    CHECK(CountNum(true, v2.Equal(v4)) == ARR21_SZ2);				// Equal method
    CHECK(CountNum(true, v2.NotEqual(GetObject(ARR22_SZ1))) == ((ARR22_SZ1 - 1) * ARR21_SZ2));	// NotEqual method
    CHECK(CountNum(true, v2.NotEqual(v4)) == ((ARR22_SZ1 - 1) * ARR21_SZ2));			// NotEqual method


							// MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 == v2) != (v1 != v2));
    ObjectS2D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);
}

// ***************************************************************************** 

TEST(ObjectSLTests)
{
    ObjectSL v1(10);                                    // initialization constructor
    CHECK(v1.GetSize() == 10);
    ObjectSL v2(10, "BD_Site_2");                                       // initialization constructor
    CHECK(v2.GetSize() == 10);
    int ii = 0;
    for (ii = 0; ii < 10; ii++)
        CHECK(v2[ii] == "BD_Site_2");                           // operator index read
    CHECK(v2 == "BD_Site_2");                                   // operator == Object
    CHECK((v2 == "BD_Site_1") == false);                                // operator == Object
    for (ii = 0; ii < 10; ii++)
        v1[ii] = GetObject(ii);                                      // operator index write
    for (ii = 0; ii < 10; ii++)
        CHECK(v1[ii] == GetObject(ii));
    ObjectSL v3 = v1;                                   // copy constructor
    CHECK(v1 == v3);                                    // operator == ObjectSL
    for (ii = 0; ii < 10; ii++)
        CHECK(v3[ii] == GetObject(ii));
    v1[2] = "BD_2_Sites";
    for (ii = 0; ii < 10; ii++)
        CHECK(v3[ii] == GetObject(ii));                              // test smart copy
    CHECK((v1 == v3) == false);                         // operator == ObjectSL
    CHECK(v1 != v3);                                    // operator != ObjectSL
    v1[2] = GetObject(2);
    CHECK(v1 == v3);                                    // operator == ObjectSL

    v2 = "BID";                                          // operator = Object
    CHECK(v2.GetSize() == 1);
    v2 += "OUT";                                         // operator += Object
    CHECK(v2.GetSize() == 2);
    CHECK(v2[0] == "BID");
    CHECK(v2[1] == "OUT");
    CHECK(v2.Empty() == false);                         // Empty method
    v2.PushFront("BD_5_Sites");                                 // PushFront method
    CHECK(v2.GetSize() == 3);
    CHECK(v2[0] == "BD_5_Sites");
    CHECK(v2[1] == "BID");
    CHECK(v2[2] == "OUT");
    CHECK(v2.PopBack() == "OUT");                                // PopBack method
    CHECK(v2.GetSize() == 2);
    CHECK(v2.PopFront() == "BD_5_Sites");                               // PopFront method
    CHECK(v2.GetSize() == 1);
    CHECK(v2.Front() == "BID");                          // Front method
    CHECK(v2.Back() == "BID");                           // Back method
    v2 -= "BID";                                         // operator -= Object
    CHECK(v2.Empty());                                  // Empty method
    v2 += v1;                                           // operator += ObjectSL
    CHECK(v1 == v2);
    v2 -= v1;                                           // operator -= ObjectSL
    CHECK(v2.Empty());                                  // Empty method
    v2 = "BD_Site_1";
    v2.PushBack("BD_Site_2");                                   // PushBack Object method
    CHECK(v2.GetSize() == 2);
    CHECK(v2[0] == "BD_Site_1");
    CHECK(v2[1] == "BD_Site_2");
    v2.PushBack(v1);                                    // PushBack Object method
    CHECK(v2.GetSize() == 12);
    v3 = v1[5];
    v3 += v1[6];
    v2 -= v3;
    CHECK(v2.GetSize() == 10);

    ObjectSLIter it1;
    int cnt = 0;
    for (it1 = v3.Begin(); !it1.End(); ++it1)           // Begin and End methods, iterator operator ++
        CHECK(*it1 == v3[cnt++]);
    CHECK(cnt == v3.GetSize());
    cnt = 0;
    for (ObjectSLIter it2 = v2.Begin(); !it2.End(); it2 += 2)   // Begin and End methods, iterator operator +=
        CHECK(*it2 == v2[cnt++ * 2]);
    cnt = 0;
    for (it1 = v3.RBegin(); !it1.REnd(); --it1)         // RBegin and End methods, iterator operator --
        CHECK(*it1 == v3[v3.GetSize() - 1 - cnt++]);
    CHECK(cnt == v3.GetSize());
    cnt = 0;
    for (it1 = v2.RBegin(); !it1.REnd(); it1 -= 2)      // RBegin and End methods, iterator operator -=
        CHECK(*it1 == v2[v2.GetSize() - 1 - (cnt++ * 2)]);
    v3.Erase();
    CHECK(v3.GetSize() == 0);
    CHECK(v3.Empty());
    for (it1 = v3.Begin(); !it1.End(); ++it1)
        CHECK(false);

    for (ii = 0; ii < 10; ii++)
        v3 += GetObject(ii);
    cnt = 0;
    for (it1 = v3.Begin(); !it1.End(); ++it1) {
        for (ObjectSLIter it3 = it1; !it3.End(); ++it3) {       // nested iterators
            cnt++;
        }
    }
    CHECK(cnt == 55);

    CHECK(v3.Find(GetObject(3)) == 3);
    CHECK(v3.Find(GetObject(8)) == 8);
    CHECK(v3.RFind(GetObject(2)) == 2);
    CHECK(v3.RFind(GetObject(7)) == 7);
    CHECK(v3.Count(GetObject(8)) == 1);
    v3 += GetObject(3);
    v3 += GetObject(5);
    v3 += GetObject(8);
    CHECK(v3.Find(GetObject(3), 4) == 10);
    CHECK(v3.RFind(GetObject(8)) == 12);
    CHECK(v3.RFind(GetObject(8), 11) == 8);
    CHECK(v3.Count(GetObject(3)) == 2);

    v1.Erase();
    v2.Erase();
    v3.Erase();
    

    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    ObjectSL vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v1.Resize(10, "BD_2_Sites");
    CHECK(v1 == "BD_2_Sites");
    v2.Resize(10, "BD_3_Sites");
    CHECK(v2 == "BD_3_Sites");
}

// ***************************************************************************** 

TEST(ObjectMLTests)
{
    ObjectML v1(10);                                    // initialization constructor
    CHECK(v1.GetSize() == 10);
    ObjectML v2(10, "BD_Site_2");                                       // initialization constructor
    CHECK(v2.GetSize() == 10);

    int ii = 0;
    SiteIter si1;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (ii = 0; ii < 10; ii++)
            CHECK(v2[*si1][ii] == "BD_Site_2");                 // operator site index
    for (ii = 0; ii < 10; ii++)
        CHECK(v2[ii] == "BD_Site_2");                           // operator index for read
    ObjectSL comp1(10, "BD_Site_2");
    CHECK(v2 == "BD_Site_2");                                   // operator == Object
    CHECK((v2 == "BD_Site_1") == false);                                // operator == Object
    CHECK(v2 == comp1);                                 // operator == ObjectSL
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (ii = 0; ii < 10; ii++)
            v1[*si1][ii] = GetObject(ii);                            // operator index write
    CHECK(v1 == v1[SITE_1]);                            // operator == ObjectSL
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (ii = 0; ii < 10; ii++)
            CHECK(v1[*si1][ii] == GetObject(ii));
    ObjectML v3 = v1;                                   // copy constructor
    CHECK(v1 == v3);                                    // operator == ObjectML
    for (ii = 0; ii < 10; ii++)
        CHECK(v3[ii] == GetObject(ii));
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        v1[*si1][2] = "BD_2_Sites";
    for (ii = 0; ii < 10; ii++)
        CHECK(v3[ii] == GetObject(ii));                              // test smart copy
    CHECK((v1 == v3) == false);                         // operator == ObjectML
    CHECK(v1 != v3);                                    // operator != ObjectML
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        v1[*si1][2] = GetObject(2);
    CHECK(v1 == v3);                                    // operator == ObjectML

    v2 = "BID";                                          // operator = Object
    CHECK(v2.GetSize() == 1);
    v2 += "OUT";                                         // operator += Object
    CHECK(v2.GetSize() == 2);
    CHECK(v2[0] == "BID");
    CHECK(v2[1] == "OUT");
    CHECK(v2.Empty() == false);                         // Empty method
    v2.PushFront("BD_5_Sites");                                 // PushFront method
    CHECK(v2.GetSize() == 3);
    CHECK(v2[0] == "BD_5_Sites");
    CHECK(v2[1] == "BID");
    CHECK(v2[2] == "OUT");
    CHECK(v2.PopBack() == "OUT");                                // PopBack method
    CHECK(v2.GetSize() == 2);
    CHECK(v2.PopFront() == "BD_5_Sites");                               // PopFront method
    CHECK(v2.GetSize() == 1);
    CHECK(v2.Front() == "BID");                          // Front method
    CHECK(v2.Back() == "BID");                           // Back method
    v2 -= "BID";                                         // operator -= Object
    CHECK(v2.Empty() == true);                          // Empty method
    v2 += v1;                                           // operator += ObjectML
    CHECK(v1 == v2);
    v2 -= v1;                                           // operator -= ObjectML
    CHECK(v2.Empty() == true);                          // Empty method
    v2 = "BD_Site_1";
    v2.PushBack("BD_Site_2");                                   // PushBack Object method
    CHECK(v2.GetSize() == 2);
    CHECK(v2[0] == "BD_Site_1");
    CHECK(v2[1] == "BD_Site_2");
    v2.PushBack(v1);                                    // PushBack Object method
    CHECK(v2.GetSize() == 12);
    v3 = v1[5];
    v3 += v1[6];
    v2 -= v3;
    CHECK(v2.GetSize() == 10); 
    ObjectSLIter it1;
    IntM vsize = v3.GetSize();
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1) {
        int cnt = 0;
        for (it1 = v3[*si1].Begin(); !it1.End(); ++it1)         // Begin and End methods, iterator operator ++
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
        v3 += GetObject(ii);
    cnt = 0;

    CHECK(v3.Find(GetObject(3)) == 3);
    CHECK(v3.Find(GetObject(8)) == 8);
    CHECK(v3.RFind(GetObject(2)) == 2);
    CHECK(v3.RFind(GetObject(7)) == 7);
    CHECK(v3.Count(GetObject(8)) == 1);
    v3 += GetObject(3);
    v3 += GetObject(5);
    v3 += GetObject(8);
    CHECK(v3.Find(GetObject(3), 4) == 10);
    CHECK(v3.RFind(GetObject(8)) == 12);
    CHECK(v3.RFind(GetObject(8), 11) == 8);
    CHECK(v3.Count(GetObject(3)) == 2);

    v1.Erase();
    v2.Erase();
    v3.Erase();
    
    comp1.Erase();
    for (ii = 0; ii < 10; ii++)
        comp1 += GetObject(ii);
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
    v2[SITE_1] += GetObject(11);
    CHECK(v1.GetSize() == 10);
    CHECK((v1 == v2) == false);
    CHECK((v2.GetSize() == 10) == false);
    TestMMVals(res, v2, v1);
    TestMMVals(res2, v2, v1);
    CHECK((v2 == v1) == res.alleq);
    CHECK((v2.AnyEqual(v1)) == res.anyeq);
    CHECK((v2 != v1) == res.anyneq);
    CHECK((v2.AllNotEqual(v1)) == res.allneq);

    TestMSVals(res, v2, comp1);
    TestMSVals(res2, v2, comp1);
    CHECK((v2 == comp1) == res.alleq);
    CHECK((v2.AnyEqual(comp1)) == res.anyeq);
    CHECK((v2 != comp1) == res.anyneq);
    CHECK((v2.AllNotEqual(comp1)) == res.allneq);
    CHECK(v2.Equal(comp1) == res2.eq);
    CHECK(v2.NotEqual(comp1) == res2.neq);
    comp1 += GetObject(11);
    TestMSVals(res, v2, comp1);
    TestMSVals(res2, v2, comp1);
    CHECK((v2 == comp1) == res.alleq);
    CHECK((v2.AnyEqual(comp1)) == res.anyeq);
    CHECK((v2 != comp1) == res.anyneq);
    CHECK((v2.AllNotEqual(comp1)) == res.allneq);
    CHECK(v2.Equal(comp1) == res2.eq);
    CHECK(v2.NotEqual(comp1) == res2.neq);
    comp1 -= GetObject(8);
    TestMSVals(res, v2, comp1);
    TestMSVals(res2, v2, comp1);
    CHECK((v2 == comp1) == res.alleq);
    CHECK((v2.AnyEqual(comp1)) == res.anyeq);
    CHECK((v2 != comp1) == res.anyneq);
    CHECK((v2.AllNotEqual(comp1)) == res.allneq);
    CHECK(v2.Equal(comp1) == res2.eq);
    CHECK(v2.NotEqual(comp1) == res2.neq);

    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    ObjectML vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v1.Resize(10, "BD_2_Sites");
    CHECK(v1 == "BD_2_Sites");
    v2.Resize(10, "BD_3_Sites");
    CHECK(v2 == "BD_3_Sites");

    ObjectM ms1;
    cnt = 0;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        ms1[*si1] = GetObject(cnt++);
    ObjectM1D v10(2, ms1);
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        CHECK(v10[*si1] == ms1[*si1]);
    ms1 = "BD_3_Sites";
    v10 = ms1;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        CHECK(v10[*si1] == ms1[*si1]);
    ms1 = "BD_2_Sites";
    v10.Resize(3, ms1, SV_CONTENT_LOSE);
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        CHECK(v10[*si1] == ms1[*si1]);
    
}

// ***************************************************************************** 

#if 0
TEST(SVOffset)
{
    const int ARR_DIM1 = 20;
    const int ARR_DIM2 = 20;

    // S1D
    ObjectS1D s1d1(ARR_DIM1);
    for(int ii = 0; ii < ARR_DIM1; ++ii)
        s1d1[ii] = GetObject(ii);

    for(int ii = 0; ii < ARR_DIM1; ++ii)
        CHECK_EQUAL(GetObject(ii),s1d1[ii]);

    for(int oi = 0; oi < ARR_DIM1/2; ++oi)
    {
        s1d1.SetOffset(oi);
        CHECK_EQUAL(oi,s1d1.GetOffset());
        for(int ii = 0; ii < ARR_DIM1/2; ++ii)
            CHECK_EQUAL(GetObject(oi+ii),s1d1[ii]);
    }

    // M1D
    ObjectM1D m1d1(ARR_DIM1);
    for(int ii = 0; ii < ARR_DIM1; ++ii)
    {
        m1d1[SITE_1][ii] = GetObject(ii);
        m1d1[SITE_2][ii] = GetObject(ii);
        m1d1[SITE_3][ii] = GetObject(ii);
        m1d1[SITE_4][ii] = GetObject(ii);
        m1d1[SITE_5][ii] = GetObject(ii);
    }

    for(int ii = 0; ii < ARR_DIM1; ++ii)
    {
        Object val = GetObject(ii);
        CHECK_EQUAL(val,m1d1[ii]);
        CHECK_EQUAL(val,m1d1[ii][SITE_1]);
        CHECK_EQUAL(val,m1d1[ii][SITE_2]);
        CHECK_EQUAL(val,m1d1[ii][SITE_3]);
        CHECK_EQUAL(val,m1d1[ii][SITE_4]);
        CHECK_EQUAL(val,m1d1[ii][SITE_5]);
        CHECK_EQUAL(val,m1d1[SITE_1][ii]);
        CHECK_EQUAL(val,m1d1[SITE_2][ii]);
        CHECK_EQUAL(val,m1d1[SITE_3][ii]);
        CHECK_EQUAL(val,m1d1[SITE_4][ii]);
        CHECK_EQUAL(val,m1d1[SITE_5][ii]);
    }

    for(int oi = 0; oi < ARR_DIM1/2; ++oi)
    {
        m1d1.SetOffset(oi);
        CHECK_EQUAL(oi,m1d1.GetOffset());
        CHECK_EQUAL(oi,m1d1[SITE_1].GetOffset());
        CHECK_EQUAL(oi,m1d1[SITE_2].GetOffset());
        CHECK_EQUAL(oi,m1d1[SITE_3].GetOffset());
        CHECK_EQUAL(oi,m1d1[SITE_4].GetOffset());
        CHECK_EQUAL(oi,m1d1[SITE_5].GetOffset());
        for(int ii = 0; ii < ARR_DIM1/2; ++ii)
        {
            Object val = GetObject(oi + ii);
            CHECK_EQUAL(val,m1d1[ii]);
            CHECK_EQUAL(val,m1d1[ii][SITE_1]);
            CHECK_EQUAL(val,m1d1[ii][SITE_2]);
            CHECK_EQUAL(val,m1d1[ii][SITE_3]);
            CHECK_EQUAL(val,m1d1[ii][SITE_4]);
            CHECK_EQUAL(val,m1d1[ii][SITE_5]);
            CHECK_EQUAL(val,m1d1[SITE_1][ii]);
            CHECK_EQUAL(val,m1d1[SITE_2][ii]);
            CHECK_EQUAL(val,m1d1[SITE_3][ii]);
            CHECK_EQUAL(val,m1d1[SITE_4][ii]);
            CHECK_EQUAL(val,m1d1[SITE_5][ii]);
        }
    }

    m1d1.SetOffset(0);
    m1d1[SITE_1].SetOffset(1);
    m1d1[SITE_2].SetOffset(1);
    m1d1[SITE_3].SetOffset(1);
    m1d1[SITE_4].SetOffset(1);
    m1d1[SITE_5].SetOffset(1);
    CHECK_EQUAL(0,m1d1.GetOffset());
    CHECK_EQUAL(0,m1d1[SITE_1].GetOffset());
    CHECK_EQUAL(0,m1d1[SITE_2].GetOffset());
    CHECK_EQUAL(0,m1d1[SITE_3].GetOffset());
    CHECK_EQUAL(0,m1d1[SITE_4].GetOffset());
    CHECK_EQUAL(0,m1d1[SITE_5].GetOffset());

    // S2D
    ObjectS2D s2d1(ARR_DIM1, ARR_DIM2);
    for(int xx = 0; xx < ARR_DIM1; ++xx)
        for(int yy = 0; yy < ARR_DIM2; ++yy)
            s2d1[xx][yy] = GetObject(xx);

    for(int xx = 0; xx < ARR_DIM1; ++xx)
    {
        Object val = GetObject(xx);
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
            Object val = GetObject(oi + xx);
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
            s2d1[xx][yy] = GetObject(xx * 100 + yy);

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
                CHECK_EQUAL(GetObject(val + yy),s2d1[xx][yy]);
        }
    }

    // M2D
    ObjectM2D m2d1(ARR_DIM1, ARR_DIM2);
    for(int xx = 0; xx < ARR_DIM1; ++xx)
        for(int yy = 0; yy < ARR_DIM2; ++yy)
        {
            m2d1[SITE_1][xx][yy] = GetObject(xx);
            m2d1[SITE_2][xx][yy] = GetObject(xx);
            m2d1[SITE_3][xx][yy] = GetObject(xx);
            m2d1[SITE_4][xx][yy] = GetObject(xx);
            m2d1[SITE_5][xx][yy] = GetObject(xx);
        }

    for(int xx = 0; xx < ARR_DIM1; ++xx)
    {
        CHECK_EQUAL(GetObject(xx),m2d1[xx]);
        CHECK_EQUAL(GetObject(xx),m2d1[xx][SITE_1]);
        CHECK_EQUAL(GetObject(xx),m2d1[xx][SITE_2]);
        CHECK_EQUAL(GetObject(xx),m2d1[xx][SITE_3]);
        CHECK_EQUAL(GetObject(xx),m2d1[xx][SITE_4]);
        CHECK_EQUAL(GetObject(xx),m2d1[xx][SITE_5]);
        CHECK_EQUAL(GetObject(xx),m2d1[SITE_1][xx]);
        CHECK_EQUAL(GetObject(xx),m2d1[SITE_2][xx]);
        CHECK_EQUAL(GetObject(xx),m2d1[SITE_3][xx]);
        CHECK_EQUAL(GetObject(xx),m2d1[SITE_4][xx]);
        CHECK_EQUAL(GetObject(xx),m2d1[SITE_5][xx]);
        for(int yy = 0; yy < ARR_DIM2; ++yy)
        {
            Object val = GetObject(xx);
            CHECK_EQUAL(val,m2d1[xx][yy]);
            CHECK_EQUAL(val,m2d1[SITE_1][xx][yy]);
            CHECK_EQUAL(val,m2d1[SITE_2][xx][yy]);
            CHECK_EQUAL(val,m2d1[SITE_3][xx][yy]);
            CHECK_EQUAL(val,m2d1[SITE_4][xx][yy]);
            CHECK_EQUAL(val,m2d1[SITE_5][xx][yy]);
            CHECK_EQUAL(val,m2d1[xx][yy][SITE_1]);
            CHECK_EQUAL(val,m2d1[xx][yy][SITE_2]);
            CHECK_EQUAL(val,m2d1[xx][yy][SITE_3]);
            CHECK_EQUAL(val,m2d1[xx][yy][SITE_4]);
            CHECK_EQUAL(val,m2d1[xx][yy][SITE_5]);
            CHECK_EQUAL(val,m2d1[xx][SITE_1][yy]);
            CHECK_EQUAL(val,m2d1[xx][SITE_2][yy]);
            CHECK_EQUAL(val,m2d1[xx][SITE_3][yy]);
            CHECK_EQUAL(val,m2d1[xx][SITE_4][yy]);
            CHECK_EQUAL(val,m2d1[xx][SITE_5][yy]);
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
        CHECK_EQUAL(oi,m2d1[SITE_5].GetOffset());
        for(int xx = 0; xx < ARR_DIM1/2; ++xx)
        {
            Object val = GetObject(oi + xx);
            CHECK_EQUAL(val,m2d1[xx]);
            CHECK_EQUAL(val,m2d1[xx][SITE_1]);
            CHECK_EQUAL(val,m2d1[xx][SITE_2]);
            CHECK_EQUAL(val,m2d1[xx][SITE_3]);
            CHECK_EQUAL(val,m2d1[xx][SITE_4]);
            CHECK_EQUAL(val,m2d1[xx][SITE_5]);
            CHECK_EQUAL(val,m2d1[SITE_1][xx]);
            CHECK_EQUAL(val,m2d1[SITE_2][xx]);
            CHECK_EQUAL(val,m2d1[SITE_3][xx]);
            CHECK_EQUAL(val,m2d1[SITE_4][xx]);
            CHECK_EQUAL(val,m2d1[SITE_5][xx]);
            for(int yy = 0; yy < ARR_DIM2; ++yy)
            {
                CHECK_EQUAL(val,m2d1[xx][yy]);
                CHECK_EQUAL(val,m2d1[SITE_1][xx][yy]);
                CHECK_EQUAL(val,m2d1[SITE_2][xx][yy]);
                CHECK_EQUAL(val,m2d1[SITE_3][xx][yy]);
                CHECK_EQUAL(val,m2d1[SITE_4][xx][yy]);
                CHECK_EQUAL(val,m2d1[SITE_5][xx][yy]);
                CHECK_EQUAL(val,m2d1[xx][yy][SITE_1]);
                CHECK_EQUAL(val,m2d1[xx][yy][SITE_2]);
                CHECK_EQUAL(val,m2d1[xx][yy][SITE_3]);
                CHECK_EQUAL(val,m2d1[xx][yy][SITE_4]);
                CHECK_EQUAL(val,m2d1[xx][yy][SITE_5]);
                CHECK_EQUAL(val,m2d1[xx][SITE_1][yy]);
                CHECK_EQUAL(val,m2d1[xx][SITE_2][yy]);
                CHECK_EQUAL(val,m2d1[xx][SITE_3][yy]);
                CHECK_EQUAL(val,m2d1[xx][SITE_4][yy]);
                CHECK_EQUAL(val,m2d1[xx][SITE_5][yy]);
            }
        }
    }

    m2d1.SetOffset(0);
    m2d1[SITE_1].SetOffset(1);
    m2d1[SITE_2].SetOffset(1);
    m2d1[SITE_3][0].SetOffset(1);
    m2d1[SITE_4][0].SetOffset(1);
    m2d1[SITE_5][0].SetOffset(1);
    CHECK_EQUAL(0,m2d1.GetOffset());
    CHECK_EQUAL(0,m2d1[SITE_1].GetOffset());
    CHECK_EQUAL(0,m2d1[SITE_2].GetOffset());
    CHECK_EQUAL(0,m2d1[SITE_3][0].GetOffset());
    CHECK_EQUAL(0,m2d1[SITE_4][0].GetOffset());
    CHECK_EQUAL(0,m2d1[SITE_5][0].GetOffset());


    for(int xx = 0; xx < ARR_DIM1; ++xx)
        for(int yy = 0; yy < ARR_DIM2; ++yy)
        {
            Object val = GetObject(xx * 100 + yy);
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
                Object ival = GetObject(val + yy);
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

#include <dev/UTLDriverManager.h>
bool MyPreSetup()
{
#if 0
  // Got this code from Sean who got it from Mark
  // This only loads one driver so the test starts up faster

  UTL_DRIVER_MANAGER          *pDM = UTL_DRIVER_MANAGER::GetDriverManager();

  pDM->LoadDrivers( UTL_DRIVER_TYPE_GENERIC_APPS );
  //      these are the only physical drivers we need
  pDM->LoadDriver( "global_xs_digital" );
  if ( pDM->GetDriver( "global_xs_digital" ) == NULL ) {
    printf( "\n    Driver global_xs_digital failed to load\n" );
  }
  pDM->Initialize();
#endif

  return true;
}

bool SetupSites()
{
    SITE arr1[MAX_SUPPORTED_SITES];
    arr1[0] = SITE_1;
    arr1[1] = SITE_2;
    arr1[2] = SITE_3;
    arr1[3] = SITE_4;
    arr1[4] = SITE_5;
    utl_Sites::SetLoadedSites(arr1, 5);

    return true;
}

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("ObjectVars.uno", MyPreSetup, SetupSites);
