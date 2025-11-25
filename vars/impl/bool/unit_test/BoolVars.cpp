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
 
static bool ET(int val)
{
    return (val % 3) ? false : true;
}

static bool ETF(int val)
{
    return (val % 3) ? true : false;
}

// ***************************************************************************** 

#define ARR22_SZ1       8
#define ARR21_SZ1       4
#define ARR22_SZ2       (2 * ARR22_SZ1)
#define ARR21_SZ2       (2 * ARR21_SZ1)

TEST(BoolM2DTests)
{
    BoolM2D v1;                                         // default constructor
    CHECK(v1.GetSize() == 0);                           // GetSize method
    CHECK(v1.GetSize(1) == 0);                          // GetSize(dim) method
    CHECK(v1.GetSize(2) == 0);                          // GetSize(dim) method
    BoolM2D v2(ARR22_SZ1, ARR21_SZ1);                   // initialization constructor, size only
    CHECK(v2.GetSize() == (ARR22_SZ1 * ARR21_SZ1));     // GetSize method
    CHECK(v2.GetSize(1) == ARR21_SZ1);                  // GetSize(dim) method
    CHECK(v2.GetSize(2) == ARR22_SZ1);                  // GetSize(dim) method
    int ii = 0;
    BoolS2D sv2(ARR22_SZ1, ARR21_SZ1);
    for (ii = 0; ii < ARR22_SZ1; ii++)
        sv2[ii] = ET(ii);
    BoolS2D sv1 = !sv2;
    v2 = sv2;						// operator = BoolS2D
    CHECK(v2 == sv2);					// operator == BoolS2D
    for (ii = 0; ii < ARR22_SZ1; ii++)
        CHECK(v2[ii] == ET(ii));			// operator index

    SiteIter si1;

    v1.Resize(ARR22_SZ1, ARR21_SZ1);
    v1 = false;						// operator = bool
    for (ii = 0; ii < ARR22_SZ1; ii++)
        CHECK(v1[ii] == false);
    BoolM2D v3(ARR22_SZ1, ARR21_SZ1, true);				// initialization constructor, size and value
    for (ii = 0; ii < ARR22_SZ1; ii++)
        CHECK(v3[ii] == true);

    v1 = !v2;						// operator !
    for (ii = 0; ii < ARR22_SZ1; ii++)
        CHECK(v1[ii] == ETF(ii));

    BoolM2D v4(ARR22_SZ1, ARR21_SZ1, true);
    BoolM2D v5(ARR22_SZ1, ARR21_SZ1, false);
    BoolM2D v6(ARR22_SZ1, ARR21_SZ1, false);

    v3 = v1;
    CHECK(v3 == v1);					// operator == BoolM2D
    CHECK(v3 == sv1);					// operator == BoolS2D
    CHECK(v4 == true);					// operator == bool
    CHECK((v3 == true) == false);
    CHECK(v4 != false);					// operator != bool
    CHECK(v5 != v4);					// operator != BoolM2D

    BoolS2D sv3(ARR22_SZ1, ARR21_SZ1, true);
    BoolS2D sv4(ARR22_SZ1, ARR21_SZ1, false);
    v5 = v1 & true;					// operator & bool
    CHECK(v5 == v1);
    v5 = v1 & sv3;					// operator & BoolS2D
    CHECK(v5 == sv1);
    v5 = v1 & false;					// operator & bool
    CHECK(v5 == false);
    v5 = v1 & sv4;					// operator & BoolS2D
    CHECK(v5 == false);
    v5 = v1 ^ true;					// operator ^ bool
    CHECK(v5 == v2);
    v5 = v1 ^ sv3;					// operator ^ BoolS2D
    CHECK(v5 == sv2);
    v5 = v1 ^ false;					// operator ^ bool
    CHECK(v5 == v1);
    v5 = v1 | v6;					// operator | bool
    CHECK(v5 == v1);
    v5 = v1 | v2;					// operator | BoolM2D
    CHECK(v5 == true);

    v6 = false;
    v5 = v6;
    v6.SetValue(0, BoolM1D(ARR21_SZ1, true));		// SetValue method
    CHECK(v6[0] == true);
    CHECK(v5 == false);					// check smart copy


    BoolM2D v7 = BoolS2D(19,19,true);
    CHECK_EQUAL(true,v7);
    CHECK_EQUAL(19*19,v7.GetSize());
    CHECK_EQUAL(19,v7.GetSize(1));
    CHECK_EQUAL(19,v7.GetSize(2));
    v7[SITE_1][18][18] = false;
    CHECK_EQUAL(true,v7[SITE_1][0]);
    CHECK_EQUAL(true,v7[SITE_1][0][0]);
    CHECK(!(v7[SITE_1][18] == true));
    CHECK_EQUAL(true,v7[SITE_1][18][0]);
    CHECK_EQUAL(false,v7[SITE_1][18][18]);
    v7[SITE_1][18] = false;
    CHECK_EQUAL(false,v7[SITE_1][18][0]);
    CHECK_EQUAL(false,v7[SITE_1][18][18]);
    v7[SITE_1] = true;
    CHECK_EQUAL(true,v7[SITE_1][0]);
    CHECK_EQUAL(true,v7[SITE_1][0][0]);
    CHECK_EQUAL(true,v7[SITE_1][9][0]);
    CHECK_EQUAL(true,v7[SITE_1][9][18]);
    
    v1 = BoolS2D(10,19,false);
    CHECK_EQUAL(false,v1);
    CHECK_EQUAL(10*19,v1.GetSize());
    CHECK_EQUAL(19,v1.GetSize(1));
    CHECK_EQUAL(10,v1.GetSize(2));
    v1[SITE_1][9][18] = true;
    CHECK_EQUAL(false,v1[SITE_1][0]);
    CHECK_EQUAL(false,v1[SITE_1][0][0]);
    CHECK(!(v1[SITE_1][9] == true));
    CHECK_EQUAL(false,v1[SITE_1][9][0]);
    CHECK_EQUAL(true,v1[SITE_1][9][18]);
    v1[SITE_1][9] = true;
    CHECK_EQUAL(true,v1[SITE_1][9][0]);
    CHECK_EQUAL(true,v1[SITE_1][9][18]);
    v1[SITE_1] = true;
    CHECK_EQUAL(true,v1[SITE_1][0]);
    CHECK_EQUAL(true,v1[SITE_1][0][0]);
    CHECK_EQUAL(true,v1[SITE_1][9][0]);
    CHECK_EQUAL(true,v1[SITE_1][9][18]);

    const BoolM1D m1d1( 15, true );
    BoolM1D m1d2( 15, false );
    m1d2[SITE_1][0] = true;
    m1d2[SITE_2][1] = false;
    m1d2[SITE_3][2] = true;
    BoolM2D v11( m1d1 ),v12(m1d2);
    CHECK_EQUAL(m1d1,v11[0]);
    CHECK_EQUAL(m1d2,v12[0]);
    v11 = m1d2;
    v12 = m1d1;
    CHECK_EQUAL(m1d2,v11[0]);
    CHECK_EQUAL(m1d1,v12[0]);
    v11 = true;
    CHECK_EQUAL(m1d1[SITE_1],v11[SITE_1][0]);


    v1.Resize(ARR22_SZ2, ARR21_SZ2, 0);
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (ii = 0; ii < ARR22_SZ2; ii++)
	     v1[*si1][ii] = ii % 2 == 0 ? true : false;
    int sstart = ARR22_SZ2 / 4;
    int sstop = ((ARR22_SZ2 / 4) + ARR22_SZ1) - 1;

    IntM startM(sstart),stopM(sstop);

    v2 = v1.Slice(startM, stopM);
    CHECK(v2.GetSize(2) == ARR22_SZ1);
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK_EQUAL((ii + sstart) % 2 == 0 ? true : false, v2[ii]);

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
        CHECK_EQUAL((ii + sstart)     % 2 == 0 ? true : false, v2[SITE_1][ii]);
        CHECK_EQUAL(((ii + sstart)+1) % 2 == 0 ? true : false, v2[SITE_2][ii]);
        CHECK_EQUAL(((ii + sstart)+2) % 2 == 0 ? true : false, v2[SITE_3][ii]);
        CHECK_EQUAL(((ii + sstart)+3) % 2 == 0 ? true : false, v2[SITE_4][ii]);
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
	CHECK_EQUAL((ii + sstart) % 2 == 0 ? true : false, v2[ii]);


                                                        // MagicVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    BoolM2D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);
}

TEST(BoolS2DTests)
{
    BoolS2D v1;                                         // default constructor
    CHECK(v1.GetSize() == 0);                           // GetSize method
    CHECK(v1.GetSize(1) == 0);                          // GetSize(dim) method
    CHECK(v1.GetSize(2) == 0);                          // GetSize(dim) method
    BoolS2D v2(ARR22_SZ1, ARR21_SZ1);                   // initialization constructor, size only
    CHECK(v2.GetSize() == (ARR22_SZ1 * ARR21_SZ1));     // GetSize method
    CHECK(v2.GetSize(1) == ARR21_SZ1);                  // GetSize(dim) method
    CHECK(v2.GetSize(2) == ARR22_SZ1);                  // GetSize(dim) method
    int ii = 0;
    for (ii = 0; ii < ARR22_SZ1; ii++)
        v2[ii] = ET(ii);                                // operator index assignment
    for (ii = 0; ii < ARR22_SZ1; ii++)
        CHECK(v2[ii] == ET(ii));

    v1.Resize(ARR22_SZ1, ARR21_SZ1);
    v1 = false;						// operator = bool
    for (ii = 0; ii < ARR22_SZ1; ii++)
        CHECK(v1[ii] == false);
    BoolS2D v3(ARR22_SZ1, ARR21_SZ1, true);				// initialization constructor, size and value
    for (ii = 0; ii < ARR22_SZ1; ii++)
        CHECK(v3[ii] == true);

    v1 = !v2;						// operator !
    for (ii = 0; ii < ARR22_SZ1; ii++)
        CHECK(v1[ii] == ETF(ii));

    BoolS2D v4(ARR22_SZ1, ARR21_SZ1, true);
    BoolS2D v5(ARR22_SZ1, ARR21_SZ1, false);
    BoolS2D v6(ARR22_SZ1, ARR21_SZ1, false);

    v3 = v1;
    CHECK(v1 == v3);					// operator == BoolS2D
    CHECK(v4 == true);					// operator == bool
    CHECK((v3 == true) == false);
    CHECK(v4 != false);					// operator != bool
    CHECK(v5 != v4);					// operator != BoolS2D

    v5 = v1 & true;					// operator & bool
    CHECK(v5 == v1);
    v5 = v1 & false;					// operator & bool
    CHECK(v5 == false);
    v5 = v1 ^ true;					// operator ^ bool
    CHECK(v5 == v2);
    v5 = v1 ^ false;					// operator ^ bool
    CHECK(v5 == v1);
    v5 = v1 | v6;					// operator | bool
    CHECK(v5 == v1);
    v5 = v1 | v2;					// operator | BoolS2D
    CHECK(v5 == true);

    v6 = false;
    v5 = v6;
    v6[0] = true;
    CHECK(v5 == false);					// check smart copy

    BoolS2D v7(ARR22_SZ1, ARR21_SZ1);
    RWBoolS2DIter wi1;
    int cnt = 0;
    for (wi1 = v7.Begin(); !wi1.End(); ++wi1)
        for (RWBoolS1DIter wi3 = (*wi1).Begin(); !wi3.End(); ++wi3)
            (*wi3) = (cnt++ % 3) ? true : false; 
    cnt--;
                                                        // and conversion of RW to R iterator
    RBoolS2DIter ri1;
    for (ri1 = v7.RBegin(); !ri1.REnd(); --ri1)
        for (RBoolS1DIter ri3 = (*ri1).RBegin(); !ri3.REnd(); --ri3)
           CHECK((*ri3) == ((cnt-- % 3) ? true : false));
    
                                                        // MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    BoolS2D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v2 = UTL_VOID;
    v1.Resize(2, 4, true);
    CHECK(v1 == true);
    v2.Resize(2, 4, false);
    CHECK(v2 == false);

    bool *ncstart, *ncend;
    const bool *cstart, *cend;
    v1.GetPointers(ncstart, ncend);
    CHECK(ncstart != NULL);
    CHECK(ncend != NULL);
    CHECK((ncend - ncstart) == 8);
    if (ncstart != NULL) {
	ncstart[1] = false;
	CHECK(v1[0][0] == true);
	CHECK(v1[0][1] == false);
	CHECK(v1[0][2] == true);
    }
    const BoolS2D cv1 = v1;
    cv1.GetPointers(cstart, cend);
    CHECK(ncstart != NULL);
    CHECK(ncend != NULL);
    CHECK((ncend - ncstart) == 8);

    v1[1].GetPointers(ncstart, ncend);
    CHECK(ncstart != NULL);
    CHECK(ncend != NULL);
    CHECK((ncend - ncstart) == 4);
    if (ncstart != NULL) {
	ncstart[2] = false;
	CHECK(v1[1][2] == false);
    }
}

// ***************************************************************************** 

#define ARR_SZ1		8
#define ARR_SZ2		(ARR_SZ1 * 2)

TEST(BoolM1DTests)
{
    BoolM1D v1;                                         // default constructor
    CHECK(v1.GetSize() == 0);                           // GetSize method
    BoolM1D v2(ARR_SZ1);                                // initialization constructor, size only
    CHECK(v2.GetSize() == ARR_SZ1);                     // GetSize method
    int ii = 0;
    BoolS1D sv2(ARR_SZ1);
    for (ii = 0; ii < ARR_SZ1; ii++)
        sv2[ii] = ET(ii);
    BoolS1D sv1 = !sv2;
    v2 = sv2;						// operator = BoolS1D
    CHECK(v2 == sv2);					// operator == BoolS1D
    for (ii = 0; ii < ARR_SZ1; ii++)
        CHECK(v2[ii] == ET(ii));			// operator index

    SiteIter si1;

    v1.Resize(ARR_SZ1);
    v1 = false;						// operator = bool
    for (ii = 0; ii < ARR_SZ1; ii++)
        CHECK(v1[ii] == false);
    BoolM1D v3(ARR_SZ1, true);				// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
        CHECK(v3[ii] == true);

    v1 = !v2;						// operator !
    for (ii = 0; ii < ARR_SZ1; ii++)
        CHECK(v1[ii] == ETF(ii));

    BoolM1D v4(ARR_SZ1, true);
    BoolM1D v5(ARR_SZ1, false);
    BoolM1D v6(ARR_SZ1, false);

    v3 = v1;
    CHECK(v3 == v1);					// operator == BoolM1D
    CHECK(v3 == sv1);					// operator == BoolS1D
    CHECK(v4 == true);					// operator == bool
    CHECK((v3 == true) == false);
    CHECK(v4 != false);					// operator != bool
    CHECK(v5 != v4);					// operator != BoolM1D

    BoolS1D sv3(ARR_SZ1, true);
    BoolS1D sv4(ARR_SZ1, false);
    v5 = v1 & true;					// operator & bool
    CHECK(v5 == v1);
    v5 = v1 & sv3;					// operator & BoolS1D
    CHECK(v5 == sv1);
    v5 = v1 & false;					// operator & bool
    CHECK(v5 == false);
    v5 = v1 & sv4;					// operator & BoolS1D
    CHECK(v5 == false);
    v5 = v1 ^ true;					// operator ^ bool
    CHECK(v5 == v2);
    v5 = v1 ^ sv3;					// operator ^ BoolS1D
    CHECK(v5 == sv2);
    v5 = v1 ^ false;					// operator ^ bool
    CHECK(v5 == v1);
    v5 = v1 | v6;					// operator | bool
    CHECK(v5 == v1);
    v5 = v1 | v2;					// operator | BoolM1D
    CHECK(v5 == true);

    v6 = false;
    v5 = v6;
    v6.SetValue(0, true);				// SetValue method
    CHECK(v6[0] == true);
    CHECK(v5 == false);					// check smart copy

    BoolM1D v7 = BoolS1D(19,true);
    CHECK_EQUAL(true,v7);
    CHECK_EQUAL(19,v7.GetSize());
    v7[SITE_1][18] = false;
    CHECK_EQUAL(true,v7[SITE_1][0]);
    CHECK(!(v7[SITE_1][18] == true));
    CHECK_EQUAL(false,v7[SITE_1][18]);
    v7[SITE_1] = true;
    CHECK_EQUAL(true,v7[SITE_1][0]);
    CHECK_EQUAL(true,v7[SITE_1][18]);
    
    v1 = BoolS1D(10,false);
    CHECK_EQUAL(false,v1);
    CHECK_EQUAL(10,v1.GetSize());
    v1[SITE_1][9] = true;
    CHECK_EQUAL(false,v1[SITE_1][0]);
    CHECK(!(v1[SITE_1][9] == false));
    CHECK_EQUAL(true,v1[SITE_1][9]);
    v1[SITE_1] = true;
    CHECK_EQUAL(true,v1[SITE_1][0]);
    CHECK_EQUAL(true,v1[SITE_1][9]);



    v1.Resize(ARR_SZ2, 0);
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (ii = 0; ii < ARR_SZ2; ii++)
	     v1[*si1][ii] = ii % 2 == 0 ? true : false;
    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;

    IntM startM(sstart),stopM(sstop);

    v2 = v1.Slice(startM, stopM);
    CHECK(v2.GetSize() == ARR_SZ1);
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK_EQUAL((ii + sstart) % 2 == 0 ? true : false, v2[ii]);

    startM[SITE_2] += 1;
    stopM [SITE_2] += 1;

    startM[SITE_3] += 2;
    stopM [SITE_3] += 2;

    startM[SITE_4] += 3;
    stopM [SITE_4] += 3;

    v2 = v1.Slice(startM, stopM);
    CHECK(v2.GetSize() == ARR_SZ1);
    for (ii = 0; ii < ARR_SZ1; ii++)
    {
        CHECK_EQUAL((ii + sstart)      % 2 == 0 ? true : false, v2[SITE_1][ii]);
        CHECK_EQUAL(((ii + sstart)+1) % 2 == 0 ? true : false, v2[SITE_2][ii]);
        CHECK_EQUAL(((ii + sstart)+2) % 2 == 0 ? true : false, v2[SITE_3][ii]);
        CHECK_EQUAL(((ii + sstart)+3) % 2 == 0 ? true : false, v2[SITE_4][ii]);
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
	CHECK_EQUAL((ii + sstart) % 2 == 0 ? true : false, v2[ii]);



                                                        // MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    BoolM1D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);
}

TEST(BoolS1DTests)
{
    BoolS1D v1;                                         // default constructor
    CHECK(v1.GetSize() == 0);                           // GetSize method
    BoolS1D v2(ARR_SZ1);                                // initialization constructor, size only
    CHECK(v2.GetSize() == ARR_SZ1);                     // GetSize method
    int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
        v2[ii] = ET(ii);                                // operator index assignment
    for (ii = 0; ii < ARR_SZ1; ii++)
        CHECK(v2[ii] == ET(ii));

    v1.Resize(ARR_SZ1);
    v1 = false;						// operator = bool
    for (ii = 0; ii < ARR_SZ1; ii++)
        CHECK(v1[ii] == false);
    BoolS1D v3(ARR_SZ1, true);				// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
        CHECK(v3[ii] == true);

    v1 = !v2;						// operator !
    for (ii = 0; ii < ARR_SZ1; ii++)
        CHECK(v1[ii] == ETF(ii));

    BoolS1D v4(ARR_SZ1, true);
    BoolS1D v5(ARR_SZ1, false);
    BoolS1D v6(ARR_SZ1, false);

    v3 = v1;
    CHECK(v1 == v3);					// operator == BoolS1D
    CHECK(v4 == true);					// operator == bool
    CHECK((v3 == true) == false);
    CHECK(v4 != false);					// operator != bool
    CHECK(v5 != v4);					// operator != BoolS1D

    v5 = v1 & true;					// operator & bool
    CHECK(v5 == v1);
    v5 = v1 & false;					// operator & bool
    CHECK(v5 == false);
    v5 = v1 ^ true;					// operator ^ bool
    CHECK(v5 == v2);
    v5 = v1 ^ false;					// operator ^ bool
    CHECK(v5 == v1);
    v5 = v1 | v6;					// operator | bool
    CHECK(v5 == v1);
    v5 = v1 | v2;					// operator | BoolS1D
    CHECK(v5 == true);

    v6 = false;
    v5 = v6;
    v6[0] = true;
    CHECK(v5 == false);					// check smart copy
    
                                                        // MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK(v1.Valid() == false);
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    BoolS1D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK(vv == v1);

    v2 = UTL_VOID;
    v1.Resize(10, true);
    CHECK(v1 == true);
    v2.Resize(10, false);
    CHECK(v2 == false);

    bool *ncstart, *ncend;
    const bool *cstart, *cend;
    v1.GetPointers(ncstart, ncend);
    CHECK(ncstart != NULL);
    CHECK(ncend != NULL);
    CHECK((ncend - ncstart) == 10);
    if (ncstart != NULL) {
	ncstart[1] = false;
	CHECK(v1[0] == true);
	CHECK(v1[1] == false);
	CHECK(v1[2] == true);
    }
    const BoolS1D cv1 = v1;
    cv1.GetPointers(cstart, cend);
    CHECK(ncstart != NULL);
    CHECK(ncend != NULL);
    CHECK((ncend - ncstart) == 10);
}

// ***************************************************************************** 

TEST(BoolSTests)
{
    BoolS b1;
    CHECK((bool)b1 == false);	// operator == bool
    CHECK(b1 == false);		// operator == BoolS
    b1 = true;
    CHECK((bool)b1 == true);	// operator == bool
    CHECK(b1 == true);		// operator == BoolS
    BoolS b2 = false;					// contructor = bool
    CHECK(b2 == false);
    BoolS b3 = b2;					// contructor = BoolS
    CHECK(b3 == false);
    BoolS b4 = !b3;					// operator !
    CHECK(b4 == true);
    CHECK((b1 & true) == true);	// operator & bool
    CHECK((b1 & b2) == false);	// operator & BoolS
    CHECK((b2 & true) == false);	// operator & bool
    CHECK((b1 & b4) == true);	// operator & BoolS
    CHECK((b1 | false) == true);	// operator | bool
    CHECK((b1 | b2) == true);	// operator | BoolS
    CHECK((b2 | false) == false);	// operator | bool
    CHECK((b2 | b3) == false);	// operator | BoolS
    CHECK((b1 ^ true) == false);	// operator ^ bool
    CHECK((b1 ^ b2) == true);	// operator ^ BoolS
    CHECK((b4 ^ false) == true);	// operator ^ bool
    CHECK((b1 ^ b4) == false);	// operator ^ BoolS

    CHECK(b1 != false);		// operator != bool
    CHECK(b1 != b2);		// operator != BoolS
    CHECK(b2 != true);		// operator != bool
    CHECK((b1 != b4) == false);	// operator != BoolS

    b1 = false;						// operator = bool
    CHECK(b1 == false);
    b2 = true;						// operator = bool
    CHECK(b2 == true);
    CHECK(b3 == false);		// verify smart copy worked
    b1 &= true;						// operator &= bool
    CHECK(b1 == false);
    b1 &= b2;						// operator &= BoolS
    CHECK(b1 == false);
    b2 &= true;						// operator &= bool
    CHECK(b2 == true);
    b2 &= b3;						// operator &= BoolS
    CHECK(b2 == false);
    b1 |= false;					// operator |= bool
    CHECK(b1 == false);
    b1 |= true;						// operator |= bool
    CHECK(b1 == true);
    b2 |= b3;						// operator |= BoolS
    CHECK(b2 == false);
    b2 |= b1;						// operator |= BoolS
    CHECK(b2 == true);
    b1 ^= false;					// operator |= bool
    CHECK(b1 == true);
    b1 ^= true;						// operator |= bool
    CHECK(b1 == false);
    b1 ^= b3;						// operator |= BoolS
    CHECK(b1 == false);
    b1 ^= b4;						// operator |= BoolS
    CHECK(b1 == true);
    int bv = (int)b1;					// operator int
    CHECK(bv == 1);

    b1 = UTL_VOID;
    CHECK(b1 == UTL_VOID);
    CHECK((b1 != UTL_VOID) == false);
    CHECK(b2 != UTL_VOID);
    CHECK(b1.Valid() == false);
    CHECK((b1 == b2) == false);
    CHECK((b1 != b2) == true);
    CHECK((b1 != b2) != (b1 == b2));
    BoolS bb = UTL_VOID;
    CHECK(bb == UTL_VOID);
    CHECK(bb == b1);
}
// ***************************************************************************** 

TEST(BoolMTests)
{
    BoolM b1(true);
    SiteIter site;
    for (site = LoadedSites.Begin(); !site.End(); ++site)
    	CHECK((bool)b1[*site] == true);			// operator == bool
    CHECK(b1 == true);					// operator == BoolM
    BoolM b2(false);					// contructor = bool
    CHECK(b2 == false);
    BoolM b3(b2);					// contructor = BoolS
    CHECK(b3 == false);
    BoolM b4(!b3);					// operator !
    CHECK(b4 == true);
    CHECK((b1 & true) == true);	// operator & bool
    CHECK((b1 & b2) == false);	// operator & BoolM
    CHECK((b2 & true) == false);	// operator & bool
    CHECK((b1 & b4) == true);	// operator & BoolM
    CHECK((b1 | false) == true);	// operator | bool
    CHECK((b1 | b2) == true);	// operator | BoolM
    CHECK((b2 | false) == false);	// operator | bool
    CHECK((b2 | b3) == false);	// operator | BoolM
    CHECK((b1 ^ true) == false);	// operator ^ bool
    CHECK((b1 ^ b2) == true);	// operator ^ BoolM
    CHECK((b4 ^ false) == true);	// operator ^ bool
    CHECK((b1 ^ b4) == false);	// operator ^ BoolM

    CHECK(b1 != false);		// operator != bool
    CHECK(b1 != b2);		// operator != BoolM
    CHECK(b2 != true);		// operator != bool
    CHECK((b1 != b4) == false);	// operator != BoolM

    b1 = false;						// operator = bool
    CHECK(b1 == false);
    b2 = true;						// operator = bool
    CHECK(b2 == true);
    CHECK(b3 == false);		// verify smart copy worked
    b1 &= true;						// operator &= bool
    CHECK(b1 == false);
    b1 &= b2;						// operator &= BoolM
    CHECK(b1 == false);
    b2 &= true;						// operator &= bool
    CHECK(b2 == true);
    b2 &= b3;						// operator &= BoolM
    CHECK(b2 == false);
    b1 |= false;					// operator |= bool
    CHECK(b1 == false);
    b1 |= true;						// operator |= bool
    CHECK(b1 == true);
    b2 |= b3;						// operator |= BoolM
    CHECK(b2 == false);
    b2 |= b1;						// operator |= BoolM
    CHECK(b2 == true);
    b1 ^= false;					// operator |= bool
    CHECK(b1 == true);
    b1 ^= true;						// operator |= bool
    CHECK(b1 == false);
    b1 ^= b3;						// operator |= BoolM
    CHECK(b1 == false);
    b1 ^= b4;						// operator |= BoolM
    CHECK(b1 == true);
    IntM bv((IntM)b1);					// operator int
    CHECK(bv == 1);

    b1 = true;
    CHECK(b1.AnyEqual(true));
    CHECK(b1.AnyEqual(false) == false);
    CHECK(b1.AllNotEqual(true) == false);
    CHECK(b1.AllNotEqual(false));
    b1[SITE_2] = false;
    b1[SITE_3] = false;
    CHECK(b1.AnyEqual(true));
    CHECK(b1.AnyEqual(false));
    CHECK(b1 != true);
    CHECK(b1 != false);

    b1 = UTL_VOID;
    CHECK(b1 == UTL_VOID);
    CHECK((b1 != UTL_VOID) == false);
    CHECK(b2 != UTL_VOID);
    CHECK(b1.Valid() == false);
    CHECK((b1 == b2) == false);
    CHECK((b1 != b2) == true);
    CHECK((b1 != b2) != (b1 == b2));
    BoolM bb(UTL_VOID);
    CHECK(bb == UTL_VOID);
    CHECK(bb == b1);
}

// ***************************************************************************** 

BoolS gs = false;
BoolM gm(true);
BoolS1D gs1d(ARR_SZ1, false);
BoolM1D gm1d(ARR_SZ1, true);

TEST(GlobalVarTest)
{
    CHECK(gs == false);
    CHECK(gm == true);
    CHECK(gs1d.GetSize() == ARR_SZ1);
    CHECK(gs1d == false);
    CHECK(gm1d.GetSize() == ARR_SZ1);
    CHECK(gm1d == true);
}

// ***************************************************************************** 

#if 0
TEST(SVOffset)
{
    const int ARR_DIM1 = 20;
    const int ARR_DIM2 = 20;

    // S1D
    BoolS1D s1d1(ARR_DIM1);
    for(int ii = 0; ii < ARR_DIM1; ++ii)
        s1d1[ii] = ET(ii);

    for(int ii = 0; ii < ARR_DIM1; ++ii)
        CHECK_EQUAL(ET(ii),s1d1[ii]);

    for(int oi = 0; oi < ARR_DIM1/2; ++oi)
    {
        s1d1.SetOffset(oi);
        CHECK_EQUAL(oi,s1d1.GetOffset());
        for(int ii = 0; ii < ARR_DIM1/2; ++ii)
            CHECK_EQUAL(ET(oi+ii),s1d1[ii]);
    }

    // M1D
    BoolM1D m1d1(ARR_DIM1);
    for(int ii = 0; ii < ARR_DIM1; ++ii)
    {
        m1d1[SITE_1][ii] = ET(ii);
        m1d1[SITE_2][ii] = ET(ii);
        m1d1[SITE_3][ii] = ET(ii);
        m1d1[SITE_4][ii] = ET(ii);
    }

    for(int ii = 0; ii < ARR_DIM1; ++ii)
    {
        bool val = ET(ii);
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
            bool val = ET(oi + ii);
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
    BoolS2D s2d1(ARR_DIM1, ARR_DIM2);
    for(int xx = 0; xx < ARR_DIM1; ++xx)
        for(int yy = 0; yy < ARR_DIM2; ++yy)
            s2d1[xx][yy] = ET(xx);

    for(int xx = 0; xx < ARR_DIM1; ++xx)
    {
        bool val = ET(xx);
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
            bool val = ET(oi + xx);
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
            s2d1[xx][yy] = ET(xx * 100 + yy);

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
                CHECK_EQUAL(ET(val + yy),s2d1[xx][yy]);
        }
    }

    // M2D
    BoolM2D m2d1(ARR_DIM1, ARR_DIM2);
    for(int xx = 0; xx < ARR_DIM1; ++xx)
        for(int yy = 0; yy < ARR_DIM2; ++yy)
        {
            m2d1[SITE_1][xx][yy] = ET(xx);
            m2d1[SITE_2][xx][yy] = ET(xx);
            m2d1[SITE_3][xx][yy] = ET(xx);
            m2d1[SITE_4][xx][yy] = ET(xx);
        }

    for(int xx = 0; xx < ARR_DIM1; ++xx)
    {
        CHECK_EQUAL(ET(xx),m2d1[xx]);
        CHECK_EQUAL(ET(xx),m2d1[xx]);
        CHECK_EQUAL(ET(xx),m2d1[xx][SITE_1]);
        CHECK_EQUAL(ET(xx),m2d1[xx][SITE_2]);
        CHECK_EQUAL(ET(xx),m2d1[xx][SITE_3]);
        CHECK_EQUAL(ET(xx),m2d1[xx][SITE_4]);
        CHECK_EQUAL(ET(xx),m2d1[SITE_1][xx]);
        CHECK_EQUAL(ET(xx),m2d1[SITE_2][xx]);
        CHECK_EQUAL(ET(xx),m2d1[SITE_3][xx]);
        CHECK_EQUAL(ET(xx),m2d1[SITE_4][xx]);
        for(int yy = 0; yy < ARR_DIM2; ++yy)
        {
            bool val = ET(xx);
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
            bool val = ET(oi + xx);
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
            bool val = ET(xx * 100 + yy);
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
                bool ival = ET(val + yy);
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
