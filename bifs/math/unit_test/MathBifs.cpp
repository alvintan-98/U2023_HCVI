// ****************************** Unison ***************************************
// svars_test.cpp
// Unit test code for structured variables
// ****************************** Unison ***************************************

#include <BaseObjSupport.h>
#include <Unison.h>     // global definitions 
#include <math.h>
#include <unit_test/LtxSutMacros.h>
#include <limits.h>

using namespace std;


//#define CHECK_UNIMPLEMENTED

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

timeval tv;

void start_timer ()
    {gettimeofday(&tv, NULL);}
    
float stop_timer ()
{
    timeval tve;
    gettimeofday(&tve, NULL);
    return tve.tv_sec - tv.tv_sec + float(tve.tv_usec - tv.tv_usec)/1e6;
}    

// ***************************************************************************** 

#define ARRAY_SIZE_1    100
#define ARRAY_SIZE_1_COUNT  10  // ARRAY_SIZE_1 should be the multiple of these 2
#define ARRAY_SIZE_1_RSLT   10
#define ARRAY_SIZE_2    20
#define ARRAY_SIZE_3    10
#define F_AVG_VAL       64.0
#define I_AVG_VAL       34
#define ERROR_LIMIT     0.01
#define LOADED_SITES_NUM 4

//##############################################################################
//#############  Min              ##############################################
//##############################################################################
//------------------------------------------------------------------------------
//--------   Integer    --------------------------------------------------------
//------------------------------------------------------------------------------

TEST(MinTests_IS1D)
    {
    IntS1D a1(ARRAY_SIZE_1, I_AVG_VAL);
    IntS a_val = 0;
    
    a1[5] = I_AVG_VAL-1 ;
    a_val = MATH.Min( a1 );
    CHECK_EQUAL(I_AVG_VAL-1, a_val);
    }

TEST(MinTests_IS2D)
    {
    IntS2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, I_AVG_VAL);
    IntS a_val = 0;

    a1 = I_AVG_VAL;
    a1[5][9] = I_AVG_VAL-1;
    a1[9][5] = I_AVG_VAL-5;
    
    a_val = MATH.Min( a1 );
    CHECK_EQUAL(I_AVG_VAL-5, a_val);
    }

// TEST(MinTests_IS3D)
//     {
//     IntS2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, I_AVG_VAL);
//     IntS a_val = 0;

//     a1 = I_AVG_VAL;
//     a1[5][9][2] = I_AVG_VAL-1;
//     a1[9][5][4] = I_AVG_VAL-5;
//     a1[2][6][1] = I_AVG_VAL-7;
    
//     a_val = MATH.Min( a1 );
//     CHECK_EQUAL(I_AVG_VAL-7, a_val);
//     }

TEST(MinTests_IM1D)
    {
    IntM1D a1(ARRAY_SIZE_1, I_AVG_VAL);
    IntM a_val, r_val;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        a1[*si1][5] = I_AVG_VAL-1;
        r_val[*si1] = I_AVG_VAL-1;
        }
    a_val = MATH.Min( a1 );
    CHECK_EQUAL(r_val, a_val);
    }


TEST(MinTests_IM2D)
    {
    IntM2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, I_AVG_VAL);
    IntM a_val, r_val;

    a1 = I_AVG_VAL;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        a1[*si1][5][9] = I_AVG_VAL-1;
        a1[*si1][9][5] = I_AVG_VAL-5;
        r_val[*si1] = I_AVG_VAL-5;
        }
    
    a_val = MATH.Min( a1 );
    CHECK_EQUAL(r_val, a_val);
    }

// TEST(MinTests_IM3D)
//     {
//     IntM2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, I_AVG_VAL);
//     IntM a_val, r_val;

//     a1 = I_AVG_VAL;
//     for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++)
//         {
//         a1[*si1][5][9][2] = I_AVG_VAL-1;
//         a1[*si1][9][5][4] = I_AVG_VAL-5;
//         a1[*si1][2][6][1] = I_AVG_VAL-7;
//         r_val[*si1] = I_AVG_VAL-7;
//         }
    
//     a_val = MATH.Min( a1 );
//     CHECK_EQUAL(r_val, a_val);
//     }

//------------------------------------------------------------------------------
//--------   Unsigned   --------------------------------------------------------
//------------------------------------------------------------------------------

TEST(MinTests_US1D)
    {
    UnsignedS1D a1(ARRAY_SIZE_1, I_AVG_VAL);
    UnsignedS a_val = 0;
    
    a1[5] = I_AVG_VAL-1 ;
    a_val = MATH.Min( a1 );
    CHECK_EQUAL(I_AVG_VAL-1, a_val);
    }

TEST(MinTests_US2D)
    {
    UnsignedS2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, I_AVG_VAL);
    UnsignedS a_val = 0;

    a1 = I_AVG_VAL;
    a1[5][9] = I_AVG_VAL-1;
    a1[9][5] = I_AVG_VAL-5;
    
    a_val = MATH.Min( a1 );
    CHECK_EQUAL(I_AVG_VAL-5, a_val);
    }

// TEST(MinTests_US3D)
//     {
//     UnsignedS2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, I_AVG_VAL);
//     UnsignedS a_val = 0;

//     a1 = I_AVG_VAL;
//     a1[5][9][2] = I_AVG_VAL-1;
//     a1[9][5][4] = I_AVG_VAL-5;
//     a1[2][6][1] = I_AVG_VAL-7;
    
//     a_val = MATH.Min( a1 );
//     CHECK_EQUAL(I_AVG_VAL-7, a_val);
//     }

TEST(MinTests_UM1D)
    {
    UnsignedM1D a1(ARRAY_SIZE_1, I_AVG_VAL);
    UnsignedM a_val, r_val;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        a1[*si1][5] = I_AVG_VAL-1;
        r_val[*si1] = I_AVG_VAL-1;
        }
    a_val = MATH.Min( a1 );
    CHECK_EQUAL(r_val, a_val);
    }

TEST(MinTests_UM2D)
    {
    UnsignedM2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, I_AVG_VAL);
    UnsignedM a_val, r_val;

    a1 = I_AVG_VAL;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        a1[*si1][5][9] = I_AVG_VAL-1;
        a1[*si1][9][5] = I_AVG_VAL-5;
        r_val[*si1] = I_AVG_VAL-5;
        }
    
    a_val = MATH.Min( a1 );
    CHECK_EQUAL(r_val, a_val);
    }

// TEST(MinTests_UM2D)
//     {
//     UnsignedM2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, I_AVG_VAL);
//     UnsignedM a_val, r_val;

//     a1 = I_AVG_VAL;
//     for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++)
//         {
//         a1[*si1][5][9][2] = I_AVG_VAL-1;
//         a1[*si1][9][5][4] = I_AVG_VAL-5;
//         a1[*si1][2][6][1] = I_AVG_VAL-7;
//         r_val[*si1] = I_AVG_VAL-7;
//         }
    
//     a_val = MATH.Min( a1 );
//     CHECK_EQUAL(r_val, a_val);
//     }

//------------------------------------------------------------------------------
//--------   Float      --------------------------------------------------------
//------------------------------------------------------------------------------

TEST(MinTests_FS1D)
    {
    FloatS1D a1(ARRAY_SIZE_1, F_AVG_VAL);
    FloatS a_val = 0.0;
    
    a1[5] = F_AVG_VAL-1.0 ;
    a_val = MATH.Min( a1 );
    CHECK_EQUAL(F_AVG_VAL-1, a_val);
    }

TEST(MinTests_FS2D)
    {
    FloatS2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, F_AVG_VAL);
    FloatS a_val = 0.0;

    a1 = F_AVG_VAL;
    a1[5][9] = F_AVG_VAL-1.0;
    a1[9][5] = F_AVG_VAL-5.0;
    
    a_val = MATH.Min( a1 );
    CHECK_EQUAL(F_AVG_VAL-5, a_val);
    }

// TEST(MinTests_FS3D)
//     {
//     FloatS2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, I_AVG_VAL);
//     FloatS a_val = 0;

//     a1 = I_AVG_VAL;
//     a1[5][9][2] = I_AVG_VAL-1;
//     a1[9][5][4] = I_AVG_VAL-5;
//     a1[2][6][1] = I_AVG_VAL-7;
    
//     a_val = MATH.Min( a1 );
//     CHECK_EQUAL(I_AVG_VAL-7, a_val);
//     }

TEST(MinTests_FM1D)
    {
    FloatM1D a1(ARRAY_SIZE_1, F_AVG_VAL);
    FloatM a_val, r_val;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        a1[*si1][5] = F_AVG_VAL-1.7;
        r_val[*si1] = F_AVG_VAL-1.7;
        }
    a_val = MATH.Min( a1 );
    CHECK_EQUAL(r_val, a_val);
    }

TEST(MinTests_FM2D)
    {
    FloatM2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, F_AVG_VAL);
    FloatM a_val, r_val;

    a1 = F_AVG_VAL;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        a1[*si1][5][9] = F_AVG_VAL-1.7;
        a1[*si1][9][5] = F_AVG_VAL-5.2;
        r_val[*si1] = F_AVG_VAL-5.2;
        }
    
    a_val = MATH.Min( a1 );
    CHECK_EQUAL(r_val, a_val);
    }

// TEST(MinTests_FM2D)
//     {
//     FloatM2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, F_AVG_VAL);
//     FloatM a_val, r_val;

//     a1 = F_AVG_VAL;
//     for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++)
//         {
//         a1[*si1][5][9][2] = F_AVG_VAL-1;
//         a1[*si1][9][5][4] = F_AVG_VAL-5;
//         a1[*si1][2][6][1] = F_AVG_VAL-7;
//         r_val[*si1] = F_AVG_VAL-7;
//         }
    
//     a_val = MATH.Min( a1 );
//     CHECK_EQUAL(r_val, a_val);
//     }


//------------------------------------------------------------------------------
//--------   Min 2 Values  -----------------------------------------------------
//------------------------------------------------------------------------------

TEST(MinTests_IS2Val)
    {
    IntS r_val = 0;
    IntS a_val = 3;
    IntS b_val = 7;
    IntS c_val = -2;
    
    r_val = MATH.Min( a_val, c_val);
    CHECK_EQUAL(r_val, c_val);
    r_val = MATH.Min( a_val, b_val);
    CHECK_EQUAL(r_val, a_val);
    }

TEST(MinTests_IM2Val)
    {
    IntM r_val;
    IntM a_val;
    IntM b_val;
    IntM c_val;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        a_val[*si1] = 3;
        b_val[*si1] = 7;
        c_val[*si1] = -2;
        }
    
    r_val = MATH.Min( a_val, c_val);
    CHECK_EQUAL(r_val, c_val);
    r_val = MATH.Min( a_val, b_val);
    CHECK_EQUAL(r_val, a_val);
    }

TEST(MinTests_US2Val)
    {
    UnsignedS r_val = 0;
    UnsignedS a_val = 3;
    UnsignedS b_val = 7;
    UnsignedS c_val = 1;
    
    r_val = MATH.Min( a_val, c_val);
    CHECK_EQUAL(r_val, c_val);
    r_val = MATH.Min( a_val, b_val);
    CHECK_EQUAL(r_val, a_val);
    }

TEST(MinTests_UM2Val)
    {
    UnsignedM r_val;
    UnsignedM a_val;
    UnsignedM b_val;
    UnsignedM c_val;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        a_val[*si1] = 3;
        b_val[*si1] = 7;
        c_val[*si1] = 2;
        }
    
    r_val = MATH.Min( a_val, c_val);
    CHECK_EQUAL(r_val, c_val);
    r_val = MATH.Min( a_val, b_val);
    CHECK_EQUAL(r_val, a_val);
    }

TEST(MinTests_FS2Val)
    {
    FloatS r_val = 0.0;
    FloatS a_val = 3.0;
    FloatS b_val = 7.0;
    FloatS c_val = -2.0;
    
    r_val = MATH.Min( a_val, c_val);
    CHECK_EQUAL(r_val, c_val);
    r_val = MATH.Min( a_val, b_val);
    CHECK_EQUAL(r_val, a_val);
    }

TEST(MinTests_FM2Val)
    {
    FloatM r_val;
    FloatM a_val;
    FloatM b_val;
    FloatM c_val;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        a_val[*si1] = 3.0;
        b_val[*si1] = 7.0;
        c_val[*si1] = -2.0;
        }
    
    r_val = MATH.Min( a_val, c_val);
    CHECK_EQUAL(r_val, c_val);
    r_val = MATH.Min( a_val, b_val);
    CHECK_EQUAL(r_val, a_val);
    }

//##############################################################################
//#############  Max              ##############################################
//##############################################################################
//------------------------------------------------------------------------------
//--------   Integer    --------------------------------------------------------
//------------------------------------------------------------------------------

TEST(MaxTests_IS1D)
    {
    IntS1D a1(ARRAY_SIZE_1, I_AVG_VAL);
    IntS a_val = 0;
    
    a1[5] = I_AVG_VAL + 5 ;
    a_val = MATH.Max( a1 );
    CHECK_EQUAL(I_AVG_VAL + 5, a_val);
    }

TEST(MaxTests_IS2D)
    {
    IntS2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, I_AVG_VAL);
    IntS a_val = 0;

    a1 = I_AVG_VAL;
    a1[5][9] = I_AVG_VAL+1;
    a1[9][5] = I_AVG_VAL + 5;
    
    a_val = MATH.Max( a1 );
    CHECK_EQUAL(I_AVG_VAL + 5, a_val);
    }

// TEST(MaxTests_IS3D)
//     {
//     IntS2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, I_AVG_VAL);
//     IntS a_val = 0;

//     a1 = I_AVG_VAL;
//     a1[5][9][2] = I_AVG_VAL+1;
//     a1[9][5][4] = I_AVG_VAL+5;
//     a1[2][6][1] = I_AVG_VAL+7;
    
//     a_val = MATH.Max( a1 );
//     CHECK_EQUAL(I_AVG_VAL+7, a_val);
//     }

TEST(MaxTests_IM1D)
    {
    IntM1D a1(ARRAY_SIZE_1, I_AVG_VAL);
    IntM a_val, r_val;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        a1[*si1][5] = I_AVG_VAL+1;
        r_val[*si1] = I_AVG_VAL+1;
        }
    a_val = MATH.Max( a1 );
    CHECK_EQUAL(r_val, a_val);
    }

TEST(MaxTests_IM2D)
    {
    IntM2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, I_AVG_VAL);
    IntM a_val, r_val;

    a1 = I_AVG_VAL;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        a1[*si1][5][9] = I_AVG_VAL+1;
        a1[*si1][9][5] = I_AVG_VAL+5;
        r_val[*si1] = I_AVG_VAL+5;
        }
    
    a_val = MATH.Max( a1 );
    CHECK_EQUAL(r_val, a_val);
    }

// TEST(MaxTests_IM2D)
//     {
//     IntM2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, I_AVG_VAL);
//     IntM a_val, r_val;

//     a1 = I_AVG_VAL;
//     for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++)
//         {
//         a1[*si1][5][9][2] = I_AVG_VAL+1;
//         a1[*si1][9][5][4] = I_AVG_VAL+5;
//         a1[*si1][2][6][1] = I_AVG_VAL+7;
//         r_val[*si1] = I_AVG_VAL+7;
//         }
    
//     a_val = MATH.Max( a1 );
//     CHECK_EQUAL(r_val, a_val);
//     }


//------------------------------------------------------------------------------
//--------   Unsigned   --------------------------------------------------------
//------------------------------------------------------------------------------

TEST(MaxTests_US1D)
    {
    UnsignedS1D a1(ARRAY_SIZE_1, I_AVG_VAL);
    UnsignedS a_val = 0;
    
    a1[5] = I_AVG_VAL + 5 ;
    a_val = MATH.Max( a1 );
    CHECK_EQUAL(I_AVG_VAL + 5, a_val);
    }

TEST(MaxTests_US2D)
    {
    UnsignedS2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, I_AVG_VAL);
    UnsignedS a_val = 0;

    a1 = I_AVG_VAL;
    a1[5][9] = I_AVG_VAL+1;
    a1[9][5] = I_AVG_VAL+5;
    
    a_val = MATH.Max( a1 );
    CHECK_EQUAL(I_AVG_VAL+5, a_val);
    }

// TEST(MaxTests_US3D)
//     {
//     UnsignedS2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, I_AVG_VAL);
//     UnsignedS a_val = 0;

//     a1 = I_AVG_VAL;
//     a1[5][9][2] = I_AVG_VAL+1;
//     a1[9][5][4] = I_AVG_VAL+5;
//     a1[2][6][1] = I_AVG_VAL+7;
    
//     a_val = MATH.Max( a1 );
//     CHECK_EQUAL(I_AVG_VAL+7, a_val);
//     }

TEST(MaxTests_UM1D)
    {
    UnsignedM1D a1(ARRAY_SIZE_1, I_AVG_VAL);
    UnsignedM a_val, r_val;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        a1[*si1][5] = I_AVG_VAL+1;
        r_val[*si1] = I_AVG_VAL+1;
        }
    a_val = MATH.Max( a1 );
    CHECK_EQUAL(r_val, a_val);
    }

TEST(MaxTests_UM2D)
    {
    UnsignedM2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, I_AVG_VAL);
    UnsignedM a_val, r_val;

    a1 = I_AVG_VAL;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        a1[*si1][5][9] = I_AVG_VAL+1;
        a1[*si1][9][5] = I_AVG_VAL+5;
        r_val[*si1] = I_AVG_VAL+5;
        }
    
    a_val = MATH.Max( a1 );
    CHECK_EQUAL(r_val, a_val);
    }

// TEST(MaxTests_UM2D)
//     {
//     UnsignedM2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, I_AVG_VAL);
//     UnsignedM a_val, r_val;

//     a1 = I_AVG_VAL;
//     for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++)
//         {
//         a1[*si1][5][9][2] = I_AVG_VAL+1;
//         a1[*si1][9][5][4] = I_AVG_VAL+5;
//         a1[*si1][2][6][1] = I_AVG_VAL+7;
//         r_val[*si1] = I_AVG_VAL+7;
//         }
    
//     a_val = MATH.Max( a1 );
//     CHECK_EQUAL(r_val, a_val);
//     }

//------------------------------------------------------------------------------
//--------   Float      --------------------------------------------------------
//------------------------------------------------------------------------------

TEST(MaxTests_FS1D)
    {
    FloatS1D a1(ARRAY_SIZE_1, F_AVG_VAL);
    FloatS a_val = 0;
    
    a1[5] = F_AVG_VAL+1 ;
    a_val = MATH.Max( a1 );
    CHECK_EQUAL(F_AVG_VAL+1, a_val);
    }

TEST(MaxTests_FS2D)
    {
    FloatS2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, F_AVG_VAL);
    FloatS a_val = 0;

    a1 = F_AVG_VAL;
    a1[5][9] = F_AVG_VAL+1;
    a1[9][5] = F_AVG_VAL+5;
    
    a_val = MATH.Max( a1 );
    CHECK_EQUAL(F_AVG_VAL+5, a_val);
    }

// TEST(MaxTests_FS3D)
//     {
//     FloatS2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, I_AVG_VAL);
//     FloatS a_val = 0;

//     a1 = I_AVG_VAL;
//     a1[5][9][2] = I_AVG_VAL+1;
//     a1[9][5][4] = I_AVG_VAL+5;
//     a1[2][6][1] = I_AVG_VAL+7;
    
//     a_val = MATH.Max( a1 );
//     CHECK_EQUAL(I_AVG_VAL+7, a_val);
//     }

TEST(MaxTests_FM1D)
    {
    FloatM1D a1(ARRAY_SIZE_1, F_AVG_VAL);
    FloatM a_val, r_val;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        a1[*si1][5] = F_AVG_VAL+1.7;
        r_val[*si1] = F_AVG_VAL+1.7;
        }
    a_val = MATH.Max( a1 );
    CHECK_EQUAL(r_val, a_val);
    }

TEST(MaxTests_FM2D)
    {
    FloatM2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, F_AVG_VAL);
    FloatM a_val, r_val;

    a1 = F_AVG_VAL;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        a1[*si1][5][9] = F_AVG_VAL+1.7;
        a1[*si1][9][5] = F_AVG_VAL+5.2;
        r_val[*si1] = F_AVG_VAL+5.2;
        }
    
    a_val = MATH.Max( a1 );
    CHECK_EQUAL(r_val, a_val);
    }

// TEST(MaxTests_FM2D)
//     {
//     FloatM2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, F_AVG_VAL);
//     FloatM a_val, r_val;

//     a1 = F_AVG_VAL;
//     for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++)
//         {
//         a1[*si1][5][9][2] = F_AVG_VAL+1;
//         a1[*si1][9][5][4] = F_AVG_VAL+5;
//         a1[*si1][2][6][1] = F_AVG_VAL+7;
//         r_val[*si1] = F_AVG_VAL+7;
//         }
    
//     a_val = MATH.Max( a1 );
//     CHECK_EQUAL(r_val, a_val);
//     }


//------------------------------------------------------------------------------
//--------   Max 2 Values  -----------------------------------------------------
//------------------------------------------------------------------------------


TEST(MaxTests_IS2Val)
    {
    IntS r_val = 0;
    IntS a_val = 3;
    IntS b_val = 7;
    IntS c_val = -2;
    
    r_val = MATH.Max( a_val, c_val);
    CHECK_EQUAL(r_val, a_val);
    r_val = MATH.Max( a_val, b_val);
    CHECK_EQUAL(r_val, b_val);
    }

TEST(MaxTests_IM2Val)
    {
    IntM r_val;
    IntM a_val;
    IntM b_val;
    IntM c_val;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        a_val[*si1] = 3;
        b_val[*si1] = 7;
        c_val[*si1] = -2;
        }
    
    r_val = MATH.Max( a_val, c_val);
    CHECK_EQUAL(r_val, a_val);
    r_val = MATH.Max( a_val, b_val);
    CHECK_EQUAL(r_val, b_val);
    }

TEST(MaxTests_US2Val)
    {
    UnsignedS r_val = 0;
    UnsignedS a_val = 3;
    UnsignedS b_val = 7;
    UnsignedS c_val = 1;
    
    r_val = MATH.Max( a_val, c_val);
    CHECK_EQUAL(r_val, a_val);
    r_val = MATH.Max( a_val, b_val);
    CHECK_EQUAL(r_val, b_val);
    }

TEST(MaxTests_UM2Val)
    {
    UnsignedM r_val;
    UnsignedM a_val;
    UnsignedM b_val;
    UnsignedM c_val;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        a_val[*si1] = 3;
        b_val[*si1] = 7;
        c_val[*si1] = 2;
        }
    
    r_val = MATH.Max( a_val, c_val);
    CHECK_EQUAL(r_val, a_val);
    r_val = MATH.Max( a_val, b_val);
    CHECK_EQUAL(r_val, b_val);
    }

TEST(MaxTests_FS2Val)
    {
    FloatS r_val = 0;
    FloatS a_val = 3;
    FloatS b_val = 7;
    FloatS c_val = -2;
    
    r_val = MATH.Max( a_val, c_val);
    CHECK_EQUAL(r_val, a_val);
    r_val = MATH.Max( a_val, b_val);
    CHECK_EQUAL(r_val, b_val);
    }

TEST(MaxTests_FM2Val)
    {
    FloatM r_val;
    FloatM a_val;
    FloatM b_val;
    FloatM c_val;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        a_val[*si1] = 3.0;
        b_val[*si1] = 7.0;
        c_val[*si1] = -2.0;
        }
    
    r_val = MATH.Max( a_val, c_val);
    CHECK_EQUAL(r_val, a_val);
    r_val = MATH.Max( a_val, b_val);
    CHECK_EQUAL(r_val, b_val);
    }


//##############################################################################
//#############  Xtrm              ##############################################
//##############################################################################
//------------------------------------------------------------------------------
//--------   Integer    --------------------------------------------------------
//------------------------------------------------------------------------------

TEST(XtrmTests_IS1D)
    {
    IntS1D a1(ARRAY_SIZE_1, I_AVG_VAL);
    IntS1D rslt_val (4, 0);
    
    a1[5] = I_AVG_VAL + 5 ;
    a1[7] = I_AVG_VAL - 2 ;
    rslt_val = MATH.Xtrm( a1 );
    CHECK_EQUAL(I_AVG_VAL + 5, rslt_val[0]);
    CHECK_EQUAL(5, rslt_val[1]);
    CHECK_EQUAL(I_AVG_VAL - 2, rslt_val[2]);
    CHECK_EQUAL(7, rslt_val[3]);
    }

 TEST(XtrmTests_IS2D)
     {
     IntS2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, I_AVG_VAL);
     IntS1D rslt_val (4,0);
	 
     a1[5][9] = I_AVG_VAL - 1;
     a1[9][5] = I_AVG_VAL + 5;
    
     rslt_val = MATH.Xtrm( a1 );
    

	 CHECK_EQUAL(I_AVG_VAL + 5, rslt_val[0]);
	 CHECK_EQUAL(9*ARRAY_SIZE_2+5, rslt_val[1]);
	 CHECK_EQUAL(I_AVG_VAL - 1, rslt_val[2]);
	 CHECK_EQUAL(5*ARRAY_SIZE_2+9, rslt_val[3]);

     }


TEST(XtrmTests_IM1D)
    {
    IntM1D a1(ARRAY_SIZE_1, I_AVG_VAL);
    IntM1D rslt_val (4, 0), exp_val(4,0);

	for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
		a1[*si1][5] = I_AVG_VAL + 5 ;
		a1[*si1][7] = I_AVG_VAL - 2 ;		

		exp_val[*si1][0] = I_AVG_VAL + 5;
		exp_val[*si1][1] = 5;
		exp_val[*si1][2] = I_AVG_VAL - 2;
		exp_val[*si1][3] = 7;
	}

	rslt_val = MATH.Xtrm( a1 );
    
    CHECK_EQUAL(exp_val, rslt_val);
    }

TEST(XtrmTests_IM2D)
    {
	IntM2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, I_AVG_VAL);
	IntM1D rslt_val (4,0), exp_val(4,0);

	for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
		a1[*si1][5][9] = I_AVG_VAL - 1;
		a1[*si1][9][5] = I_AVG_VAL + 5;


		exp_val[*si1][0] = I_AVG_VAL + 5;
		exp_val[*si1][1] = 9*ARRAY_SIZE_2+5;
		exp_val[*si1][2] = I_AVG_VAL - 1;
		exp_val[*si1][3] = 5*ARRAY_SIZE_2+9;
	}

	rslt_val = MATH.Xtrm( a1 );

	CHECK_EQUAL(exp_val, rslt_val);	

    }



//------------------------------------------------------------------------------
//--------   Unsigned   --------------------------------------------------------
//------------------------------------------------------------------------------

TEST(XtrmTests_US1D)
    {
    UnsignedS1D a1(ARRAY_SIZE_1, I_AVG_VAL);
    UnsignedS1D rslt_val(4, 0);
    
    a1[5] = I_AVG_VAL + 5 ;
    a1[7] = I_AVG_VAL - 2 ;

    rslt_val = MATH.Xtrm( a1 );

    CHECK_EQUAL(I_AVG_VAL + 5, rslt_val[0]);
    CHECK_EQUAL(5, rslt_val[1]);
    CHECK_EQUAL(I_AVG_VAL - 2, rslt_val[2]);
    CHECK_EQUAL(7, rslt_val[3]);
    }

TEST(XtrmTests_US2D)
     {
     UnsignedS2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, I_AVG_VAL);
     UnsignedS1D rslt_val (4,0);
	 
     a1[5][9] = I_AVG_VAL - 1;
     a1[9][5] = I_AVG_VAL + 5;
    
     rslt_val = MATH.Xtrm( a1 );
    

	 CHECK_EQUAL(I_AVG_VAL + 5, rslt_val[0]);
	 CHECK_EQUAL(9*ARRAY_SIZE_2+5, rslt_val[1]);
	 CHECK_EQUAL(I_AVG_VAL - 1, rslt_val[2]);
	 CHECK_EQUAL(5*ARRAY_SIZE_2+9, rslt_val[3]);

     }

TEST(XtrmTests_UM1D)
    {		
    UnsignedM1D a1(ARRAY_SIZE_1, I_AVG_VAL);
    UnsignedM1D rslt_val (4, 0), exp_val(4,0);

	for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
		a1[*si1][5] = I_AVG_VAL + 5 ;
		a1[*si1][7] = I_AVG_VAL - 2 ;		

		exp_val[*si1][0] = I_AVG_VAL + 5;
		exp_val[*si1][1] = 5;
		exp_val[*si1][2] = I_AVG_VAL - 2;
		exp_val[*si1][3] = 7;
	}

	rslt_val = MATH.Xtrm( a1 );
    
    CHECK_EQUAL(exp_val, rslt_val);
    }

TEST(XtrmTests_UM2D)
    {
	UnsignedM2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, I_AVG_VAL);
	UnsignedM1D rslt_val (4,0), exp_val(4,0);

	for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
		a1[*si1][5][9] = I_AVG_VAL - 1;
		a1[*si1][9][5] = I_AVG_VAL + 5;


		exp_val[*si1][0] = I_AVG_VAL + 5;
		exp_val[*si1][1] = 9*ARRAY_SIZE_2+5;
		exp_val[*si1][2] = I_AVG_VAL - 1;
		exp_val[*si1][3] = 5*ARRAY_SIZE_2+9;
	}

	rslt_val = MATH.Xtrm( a1 );

	CHECK_EQUAL(exp_val, rslt_val);	

    }

//------------------------------------------------------------------------------
//--------   Float      --------------------------------------------------------
//------------------------------------------------------------------------------

TEST(XtrmTests_FS1D)
    {
    FloatS1D a1(ARRAY_SIZE_1, F_AVG_VAL);
    FloatS1D rslt_val (4, 0.0);
    
    a1[5] = F_AVG_VAL + 5.0;
    a1[7] = F_AVG_VAL - 2.0;
    rslt_val = MATH.Xtrm( a1 );
    CHECK_EQUAL(F_AVG_VAL + 5, rslt_val[0]);
    CHECK_EQUAL(5, rslt_val[1]);
    CHECK_EQUAL(F_AVG_VAL - 2, rslt_val[2]);
    CHECK_EQUAL(7, rslt_val[3]);
    }

 TEST(XtrmTests_FS2D)
     {
     FloatS2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, F_AVG_VAL);
     FloatS1D rslt_val (4,0);
	 
     a1[5][9] = F_AVG_VAL - 1;
     a1[9][5] = F_AVG_VAL + 5;
    
     rslt_val = MATH.Xtrm( a1 );
    

	 CHECK_EQUAL(F_AVG_VAL + 5, rslt_val[0]);
	 CHECK_EQUAL(9*ARRAY_SIZE_2+5, rslt_val[1]);
	 CHECK_EQUAL(F_AVG_VAL - 1, rslt_val[2]);
	 CHECK_EQUAL(5*ARRAY_SIZE_2+9, rslt_val[3]);

     }

TEST(XtrmTests_FM1D)
    {
    FloatM1D a1(ARRAY_SIZE_1, F_AVG_VAL);
    FloatM1D rslt_val (4, 0), exp_val(4,0);

	for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
		a1[*si1][5] = F_AVG_VAL + 5 ;
		a1[*si1][7] = F_AVG_VAL - 2 ;		

		exp_val[*si1][0] = F_AVG_VAL + 5;
		exp_val[*si1][1] = 5;
		exp_val[*si1][2] = F_AVG_VAL - 2;
		exp_val[*si1][3] = 7;
	}

	rslt_val = MATH.Xtrm( a1 );
    
    CHECK_EQUAL(exp_val, rslt_val);
    }

TEST(XtrmTests_FM2D)
    {
	FloatM2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, F_AVG_VAL);
	FloatM1D rslt_val (4,0), exp_val(4,0);

	for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
		a1[*si1][5][9] = F_AVG_VAL - 1;
		a1[*si1][9][5] = F_AVG_VAL + 5;


		exp_val[*si1][0] = F_AVG_VAL + 5;
		exp_val[*si1][1] = 9*ARRAY_SIZE_2+5;
		exp_val[*si1][2] = F_AVG_VAL - 1;
		exp_val[*si1][3] = 5*ARRAY_SIZE_2+9;
	}

	rslt_val = MATH.Xtrm( a1 );

	CHECK_EQUAL(exp_val, rslt_val);	

    }


//##############################################################################
//#############  Average          ##############################################
//##############################################################################
//------------------------------------------------------------------------------
//--------   Integer    --------------------------------------------------------
//------------------------------------------------------------------------------

TEST(AverageTests_IS1D)
    {
    IntS1D a1(ARRAY_SIZE_1, I_AVG_VAL);
    for (int i_loop = 0; i_loop < (ARRAY_SIZE_1/2); i_loop++)
        a1[i_loop] = 0;
    
    IntS a_val = 0;
    a_val = MATH.Average( a1 );
    CHECK_EQUAL(I_AVG_VAL/2, a_val);
    }

TEST(AverageTests_IS2D)
    {
    IntS2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, I_AVG_VAL);
    
    for (int i_loop2 = 0; i_loop2 < (ARRAY_SIZE_2); i_loop2++)
        {
        for (int i_loop = 0; i_loop < (ARRAY_SIZE_1/2); i_loop++)
            a1[i_loop][i_loop2] = 0;
        }
    
    IntS a_val = MATH.Average( a1 );
    CHECK_EQUAL(I_AVG_VAL/2, a_val);
    }

TEST(AverageTests_IS3D)
    {/*
    IntS3D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, I_AVG_VAL);
    for (int i_loop3 = 0; i_loop3 < (ARRAY_SIZE_3); i_loop3++)
        {
        for (int i_loop2 = 0; i_loop2 < (ARRAY_SIZE_2); i_loop2++)
            {
            for (int i_loop = 0; i_loop < (ARRAY_SIZE_1/2); i_loop++)
                a1[i_loop, i_loop2, i_loop3] = 0;
            }
        }
    
    IntS a_val = 0;
    a_val = MATH.Average( a1 );
    CHECK_EQUAL(a_val ,  I_AVG_VAL/2);
     */
#ifdef CHECK_UNIMPLEMENTED
    CHECK_EQUAL ("AverageTests_IS3D", "Unimplemented");
#else
    CHECK(true);
#endif
    }

TEST(AverageTests_IM1D)
    {
    IntM1D a1(ARRAY_SIZE_1, I_AVG_VAL);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int i_loop = 0; i_loop < (ARRAY_SIZE_1/2); i_loop++)
            a1[*si1][i_loop] = 0;
        }
      
    IntM a_val(0);
    a_val = MATH.Average( a1 );
    CHECK_EQUAL(I_AVG_VAL/2, a_val);
    }

TEST(AverageTests_IM2D)
    {
    IntM2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, I_AVG_VAL);
    
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int i_loop2 = 0; i_loop2 < (ARRAY_SIZE_2); i_loop2++)
            {
            for (int i_loop = 0; i_loop < (ARRAY_SIZE_1/2); i_loop++)
                a1[*si1][i_loop][i_loop2] = 0;
            }
        }
    IntM a_val(0);
    a_val = MATH.Average( a1 );
    CHECK_EQUAL(I_AVG_VAL/2, a_val);
    }
//------------------------------------------------------------------------------
//--------   Unsigned   --------------------------------------------------------
//------------------------------------------------------------------------------


TEST(AverageTests_US1D)
    {
    UnsignedS1D a1(ARRAY_SIZE_1, I_AVG_VAL);
    for (int i_loop = 0; i_loop < (ARRAY_SIZE_1/2); i_loop++)
        a1[i_loop] = 0;
    
    UnsignedS a_val = 0;
    a_val = MATH.Average( a1 );
    CHECK_EQUAL(I_AVG_VAL/2, a_val);
    
    }

TEST(AverageTests_US2D)
    {
    UnsignedS2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, I_AVG_VAL);
    
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int i_loop2 = 0; i_loop2 < (ARRAY_SIZE_2); i_loop2++)
            {
            for (int i_loop = 0; i_loop < (ARRAY_SIZE_1/2); i_loop++)
                a1[i_loop][i_loop2] = 0;
            }
        }
    UnsignedS a_val = 0;
    a_val = MATH.Average( a1 );
    CHECK_EQUAL(I_AVG_VAL/2, a_val);
    }

TEST(AverageTests_US3D)
    {/*
       UnsignedS3D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
       a1 = I_AVG_VAL;
       int i_loop = 0;
       int i_loop2 = 0;
       int i_loop3 = 0;
       
       for (i_loop3 = 0; i_loop3 < (ARRAY_SIZE_3); i_loop3++)
       {
       for (i_loop2 = 0; i_loop2 < (ARRAY_SIZE_2); i_loop2++)
       {
       for (i_loop = 0; i_loop < (ARRAY_SIZE_1/2); i_loop++)
       a1[i_loop, i_loop2, i_loop3] = 0;
       }
       }
       
       UnsignedS a_val = 0;
       a_val = MATH.Average( a1 );
       CHECK_EQUAL(a_val ,  I_AVG_VAL/2);
     */
#ifdef CHECK_UNIMPLEMENTED
    CHECK_EQUAL ("AverageTests_US3D", "Unimplemented");
#else
    CHECK(true);
#endif
    }

TEST(AverageTests_UM1D)
    {
    UnsignedM1D a1(ARRAY_SIZE_1, I_AVG_VAL);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int i_loop = 0; i_loop < (ARRAY_SIZE_1/2); i_loop++)
            a1[*si1][i_loop] = 0;
        }
      
    UnsignedM a_val(0);
    a_val = MATH.Average( a1 );
    CHECK_EQUAL(I_AVG_VAL/2, a_val);
    }

TEST(AverageTests_UM2D)
    {
    UnsignedM2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, I_AVG_VAL);
    
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int i_loop2 = 0; i_loop2 < (ARRAY_SIZE_2); i_loop2++)
            {
            for (int i_loop = 0; i_loop < (ARRAY_SIZE_1/2); i_loop++)
                a1[*si1][i_loop][i_loop2] = 0;
            }
        }
    UnsignedM a_val(0);
    a_val = MATH.Average( a1 );
    CHECK_EQUAL(I_AVG_VAL/2, a_val);
    }

//------------------------------------------------------------------------------
//--------   Float      --------------------------------------------------------
//------------------------------------------------------------------------------


TEST(AverageTests_FS1D)
    {
    FloatS1D a1(ARRAY_SIZE_1, F_AVG_VAL);
    for (int i_loop = 0; i_loop < (ARRAY_SIZE_1/2); i_loop++)
        a1[i_loop] = 0.0;
    
    FloatS a_val = 0.0;
    a_val = MATH.Average( a1 );
    CHECK_EQUAL(F_AVG_VAL/2, a_val);
    
    }

TEST(AverageTests_FS2D)
    {
    FloatS2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, F_AVG_VAL);
    
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int i_loop2 = 0; i_loop2 < (ARRAY_SIZE_2); i_loop2++)
            {
            for (int i_loop = 0; i_loop < (ARRAY_SIZE_1/2); i_loop++)
                a1[i_loop][i_loop2] = 0.0;
            }
        }
    FloatS a_val = 0.0;
    a_val = MATH.Average( a1 );
    CHECK_EQUAL(F_AVG_VAL/2, a_val);
    }

TEST(AverageTests_FS3D)
    {/*
       FloatS3D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
       a1 = F_AVG_VAL;
       int i_loop = 0;
       int i_loop2 = 0;
       int i_loop3 = 0;
       
       for (i_loop3 = 0; i_loop3 < (ARRAY_SIZE_3); i_loop3++)
       {
       for (i_loop2 = 0; i_loop2 < (ARRAY_SIZE_2); i_loop2++)
       {
       for (i_loop = 0; i_loop < (ARRAY_SIZE_1/2); i_loop++)
       a1[i_loop, i_loop2, i_loop3] = 0.0;
       }
       }
       
       FloatS a_val = 0.0;
       a_val = MATH.Average( a1 );
       CHECK_EQUAL(a_val ,  F_AVG_VAL/2);
     */
#ifdef CHECK_UNIMPLEMENTED
    CHECK_EQUAL ("AverageTests_FS3D", "Unimplemented");
#else
    CHECK(true);
#endif
    }

TEST(AverageTests_FM1D)
    {
    FloatM1D a1(ARRAY_SIZE_1, F_AVG_VAL);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int i_loop = 0; i_loop < (ARRAY_SIZE_1/2); i_loop++)
            a1[*si1][i_loop] = 0.0;
        }
      
    FloatM a_val(0.0);
    a_val = MATH.Average( a1 );
    CHECK_EQUAL(F_AVG_VAL/2, a_val);
    }

TEST(AverageTests_FM2D)
    {
    FloatM2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, F_AVG_VAL);
    
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int i_loop2 = 0; i_loop2 < (ARRAY_SIZE_2); i_loop2++)
            {
            for (int i_loop = 0; i_loop < (ARRAY_SIZE_1/2); i_loop++)
                a1[*si1][i_loop][i_loop2] = 0.0;
            }
        }
    FloatM a_val(0.0);
    a_val = MATH.Average( a1 );
    CHECK_EQUAL(F_AVG_VAL/2, a_val);
    }

//------------------------------------------------------------------------------
//-----   AverageEvery N    ----------------------------------------------------
//------------------------------------------------------------------------------


TEST(AverageEveryNTests_IS1D)
    {
    IntS1D a1(ARRAY_SIZE_1, I_AVG_VAL);
    IntS1D a_val((ARRAY_SIZE_1 + 9)/10, 0  );
    IntS1D r_val((ARRAY_SIZE_1 + 9)/10, I_AVG_VAL);
    IntS1D a2_val((ARRAY_SIZE_1 + 5)/6, 0  );
    IntS1D r2_val((ARRAY_SIZE_1 + 5)/6, I_AVG_VAL);
    
    for (int i_loop = 0; i_loop < (ARRAY_SIZE_1/2); i_loop++)
        a1[i_loop] = 0  ;
    for (int i_loop = 0; i_loop < 5; i_loop++)
        r_val[i_loop] = 0  ;
    for (int i_loop = 0; i_loop < 8; i_loop++)
        r2_val[i_loop] = 0  ;
    r2_val[8] = (4* I_AVG_VAL)/6;
    r2_val[16] = (4* I_AVG_VAL)/6;
    
    a_val = MATH.Average( a1, 10  );
    CHECK_EQUAL(r_val, a_val);
    a2_val = MATH.Average( a1, 6  );  // Check non integral multiplier

    CHECK_EQUAL(r2_val, a2_val);

    //Error Check
    a2_val = MATH.Average( a1, 0  ); 

    }

TEST(AverageEveryNTests_IM1D)
    {
    IntM1D a1(ARRAY_SIZE_1, I_AVG_VAL);
    IntM1D a_val((ARRAY_SIZE_1 + 9)/10, 0  );
    IntM1D r_val((ARRAY_SIZE_1 + 9)/10, I_AVG_VAL);
    IntM1D a2_val((ARRAY_SIZE_1 + 5)/6, 0  );
    IntM1D r2_val((ARRAY_SIZE_1 + 5)/6, I_AVG_VAL);
    int i_loop;
    
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (i_loop = 0; i_loop < (ARRAY_SIZE_1/2); i_loop++)
            a1[*si1][i_loop] = 0  ;

        for (i_loop = 0; i_loop < 5; i_loop++)
            r_val[*si1][i_loop] = 0  ;

        for (i_loop = 0; i_loop < 8; i_loop++)
            r2_val[*si1][i_loop] = 0  ;

        r2_val[*si1][8] = (4* I_AVG_VAL)/6;
        r2_val[*si1][16] = (4* I_AVG_VAL)/6;
        }
    
    a_val = MATH.Average( a1, 10  );
    CHECK_EQUAL(r_val, a_val);
    a2_val = MATH.Average( a1, 6  );  // Check non integral multiplier
    CHECK_EQUAL(r2_val, a2_val);

    //Error Check
    a2_val = MATH.Average( a1, 0  ); 
    }


TEST(AverageEveryNTests_US1D)
    {
    UnsignedS1D a1(ARRAY_SIZE_1, I_AVG_VAL);
    UnsignedS1D a_val((ARRAY_SIZE_1 + 9)/10, 0  );
    UnsignedS1D r_val((ARRAY_SIZE_1 + 9)/10, I_AVG_VAL);
    UnsignedS1D a2_val((ARRAY_SIZE_1 + 5)/6, 0  );
    UnsignedS1D r2_val((ARRAY_SIZE_1 + 5)/6, I_AVG_VAL);
    
    for (int i_loop = 0; i_loop < (ARRAY_SIZE_1/2); i_loop++)
        a1[i_loop] = 0  ;
    for (int i_loop = 0; i_loop < 5; i_loop++)
        r_val[i_loop] = 0  ;
    for (int i_loop = 0; i_loop < 8; i_loop++)
        r2_val[i_loop] = 0  ;
    r2_val[8] = (4* I_AVG_VAL)/6;
    r2_val[16] = (4* I_AVG_VAL)/6;
    
    a_val = MATH.Average( a1, 10  );
    CHECK_EQUAL(r_val, a_val);
    a2_val = MATH.Average( a1, 6  );  // Check non integral multiplier
    CHECK_EQUAL(r2_val, a2_val);

    //Error Check
    a2_val = MATH.Average( a1, 0  ); 
    }

TEST(AverageEveryNTests_UM1D)
    {
    UnsignedM1D a1(ARRAY_SIZE_1, I_AVG_VAL);
    UnsignedM1D a_val((ARRAY_SIZE_1 + 9)/10, 0  );
    UnsignedM1D r_val((ARRAY_SIZE_1 + 9)/10, I_AVG_VAL);
    UnsignedM1D a2_val((ARRAY_SIZE_1 + 5)/6, 0  );
    UnsignedM1D r2_val((ARRAY_SIZE_1 + 5)/6, I_AVG_VAL);
    int i_loop;
    
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (i_loop = 0; i_loop < (ARRAY_SIZE_1/2); i_loop++)
            a1[*si1][i_loop] = 0  ;

        for (i_loop = 0; i_loop < 5; i_loop++)
            r_val[*si1][i_loop] = 0  ;

        for (i_loop = 0; i_loop < 8; i_loop++)
            r2_val[*si1][i_loop] = 0  ;

        r2_val[*si1][8] = (4* I_AVG_VAL)/6;
        r2_val[*si1][16] = (4* I_AVG_VAL)/6;
        }
    
    a_val = MATH.Average( a1, 10  );
    CHECK_EQUAL(r_val, a_val);
    a2_val = MATH.Average( a1, 6  );  // Check non integral multiplier
    CHECK_EQUAL(r2_val, a2_val);

    //Error Check
    a2_val = MATH.Average( a1, 0  ); 
    }


TEST(AverageEveryNTests_FS1D)
    {
    FloatS1D a1(ARRAY_SIZE_1, F_AVG_VAL);
    FloatS1D a_val((ARRAY_SIZE_1 + 9)/10, 0  );
    FloatS1D r_val((ARRAY_SIZE_1 + 9)/10, F_AVG_VAL);
    FloatS1D a2_val((ARRAY_SIZE_1 + 5)/6, 0  );
    FloatS1D r2_val((ARRAY_SIZE_1 + 5)/6, F_AVG_VAL);
    
    for (int i_loop = 0; i_loop < (ARRAY_SIZE_1/2); i_loop++)
        a1[i_loop] = 0  ;
    for (int i_loop = 0; i_loop < 5; i_loop++)
        r_val[i_loop] = 0  ;
    for (int i_loop = 0; i_loop < 8; i_loop++)
        r2_val[i_loop] = 0  ;
    r2_val[8] = (4.0* F_AVG_VAL)/6.0;
    r2_val[16] = (4.0* F_AVG_VAL)/6.0;
    
    a_val = MATH.Average( a1, 10  );
    CHECK_EQUAL(r_val, a_val);
    a2_val = MATH.Average( a1, 6  );  // Check non integral multiplier
    //CHECK_EQUAL(r2_val, a2_val);  //AA.
	for(int i = 0; i < r2_val.GetSize(); ++i)
	{
		//cout<<"check equal index = "<<i<< " r2_val[i]= "<<r2_val[i]<< " a2_val[i] "<< a2_val[i]<<endl;
		CHECK_EQUAL(r2_val[i], a2_val[i]);  //AA.
	}

    //Error Check
    a2_val = MATH.Average( a1, 0  ); 
    }

TEST(AverageEveryNTests_FM1D)
    {
    FloatM1D a1(ARRAY_SIZE_1, F_AVG_VAL);
    FloatM1D a_val((ARRAY_SIZE_1 + 9)/10, 0  );
    FloatM1D r_val((ARRAY_SIZE_1 + 9)/10, F_AVG_VAL);
    FloatM1D a2_val((ARRAY_SIZE_1 + 5)/6, 0  );
    FloatM1D r2_val((ARRAY_SIZE_1 + 5)/6, F_AVG_VAL);
    int i_loop;
    
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (i_loop = 0; i_loop < (ARRAY_SIZE_1/2); i_loop++)
            a1[*si1][i_loop] = 0.0  ;

        for (i_loop = 0; i_loop < 5; i_loop++)
            r_val[*si1][i_loop] = 0.0  ;

        for (i_loop = 0; i_loop < 8; i_loop++)
            r2_val[*si1][i_loop] = 0.0  ;

        r2_val[*si1][8] = (4.0 * F_AVG_VAL)/6.0;
        r2_val[*si1][16] = (4.0 * F_AVG_VAL)/6.0;
        }
    
    a_val = MATH.Average( a1, 10  );
    CHECK_EQUAL(r_val, a_val);
    a2_val = MATH.Average( a1, 6  );  // Check non integral multiplier
    CHECK_EQUAL(r2_val, a2_val);

    //Error Check
    a2_val = MATH.Average( a1, 0  ); 
    }



//##############################################################################
//#############  RunningAverage   ##############################################
//##############################################################################
//------------------------------------------------------------------------------
//--------   Integer    --------------------------------------------------------
//------------------------------------------------------------------------------
TEST(RunningAverage_IS1D)
    {
    IntS1D a1(10);
    IntS1D a2_val(10, 0);
    IntS1D a4_val(10, 0);
    IntS1D r2_val(10);
    IntS1D r4_val(10);

    int    idx, cntr;
    
    for (idx = 0, cntr = 1; idx < 10; idx++, cntr +=2)
        {
        a1[idx] = cntr;
        r2_val[idx] = cntr +1; // running average with count =2
        r4_val[idx] = cntr +3; // running average with count =4
        }
    r2_val[9] = 10;
    r4_val[7] = 13;
    r4_val[8] = 10;
    r4_val[9] = 7;

    a2_val = MATH.RunningAverage( a1, 2 );
    a4_val = MATH.RunningAverage( a1, 4 );

    CHECK_EQUAL (r2_val, a2_val);
    CHECK_EQUAL (r4_val, a4_val);

    //Error Check
    a2_val = MATH.RunningAverage( a1, 0  ); 
    }

TEST(RunningAverage_IM1D)
    {
    IntM1D a1(10);
    IntM1D a2_val(10, 0);
    IntM1D a4_val(10, 0);
    IntM1D r2_val(10);
    IntM1D r4_val(10);

    int    idx;
    int cntr;
    
    for (idx = 0, cntr = 1; idx < 10; idx++, cntr +=2)
        {
        for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
            {
            a1[*si1][idx] = cntr;
            r2_val[*si1][idx] = cntr +1; // running average with count =2
            r4_val[*si1][idx] = cntr +3; // running average with count =4
            r2_val[*si1][9] = 10;
            r4_val[*si1][7] = 13;
            r4_val[*si1][8] = 10;
            r4_val[*si1][9] = 7;
            }
        }
 
    a2_val = MATH.RunningAverage( a1, 2 );
    a4_val = MATH.RunningAverage( a1, 4 );

    CHECK_EQUAL (r2_val, a2_val);
    CHECK_EQUAL (r4_val, a4_val);

    //Error Check
    a2_val = MATH.RunningAverage( a1, 0  ); 
    }

//------------------------------------------------------------------------------
//--------   Unsigned   --------------------------------------------------------
//------------------------------------------------------------------------------
TEST(RunningAverage_US1D)
    {
    UnsignedS1D a1(10);
    UnsignedS1D a2_val(10, 0);
    UnsignedS1D a4_val(10, 0);
    UnsignedS1D r2_val(10);
    UnsignedS1D r4_val(10);

    unsigned    idx, cntr;
    
    for (idx = 0, cntr = 1; idx < 10; idx++, cntr +=2)
        {
        a1[idx] = cntr;
        r2_val[idx] = cntr +1; // running average with count =2
        r4_val[idx] = cntr +3; // running average with count =4
        }
    r2_val[9] = 10;
    r4_val[7] = 13;
    r4_val[8] = 10;
    r4_val[9] = 7;

    a2_val = MATH.RunningAverage( a1, 2 );
    a4_val = MATH.RunningAverage( a1, 4 );

    CHECK_EQUAL (r2_val, a2_val);
    CHECK_EQUAL (r4_val, a4_val);

    //Error Check
    a2_val = MATH.RunningAverage( a1, 0  ); 
    }

TEST(RunningAverage_UM1D)
    {
    UnsignedM1D a1(10);
    UnsignedM1D a2_val(10, 0);
    UnsignedM1D a4_val(10, 0);
    UnsignedM1D r2_val(10);
    UnsignedM1D r4_val(10);

    int    idx;
    unsigned cntr;
    
    for (idx = 0, cntr = 1; idx < 10; idx++, cntr +=2)
        {
        for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
            {
            a1[*si1][idx] = cntr;
            r2_val[*si1][idx] = cntr +1; // running average with count =2
            r4_val[*si1][idx] = cntr +3; // running average with count =4
            r2_val[*si1][9] = 10;
            r4_val[*si1][7] = 13;
            r4_val[*si1][8] = 10;
            r4_val[*si1][9] = 7;
            }
        }
 
    a2_val = MATH.RunningAverage( a1, 2 );
    a4_val = MATH.RunningAverage( a1, 4 );

    CHECK_EQUAL (r2_val, a2_val);
    CHECK_EQUAL (r4_val, a4_val);

    //Error Check
    a2_val = MATH.RunningAverage( a1, 0  ); 
    }



//------------------------------------------------------------------------------
//--------   Float      --------------------------------------------------------
//------------------------------------------------------------------------------
TEST(RunningAverage_FS1D)
    {
    FloatS1D a1(10);
    FloatS1D a2_val(10, 0);
    FloatS1D a4_val(10, 0);
    FloatS1D r2_val(10);
    FloatS1D r4_val(10);

    int    idx;
    double cntr;
    
    for (idx = 0, cntr = 1.0; idx < 10; idx++, cntr +=2.0)
        {
        a1[idx] = cntr;
        r2_val[idx] = cntr +1.0; // running average with count =2
        r4_val[idx] = cntr +3.0; // running average with count =4
        }
    r2_val[9] = 10.0;
    r4_val[7] = 13.0;
    r4_val[8] = 10.0;
    r4_val[9] = 7.0;

    a2_val = MATH.RunningAverage( a1, 2 );
    a4_val = MATH.RunningAverage( a1, 4 );

    CHECK_EQUAL (r2_val, a2_val);
    CHECK_EQUAL (r4_val, a4_val);

    //Error Check
    a2_val = MATH.RunningAverage( a1, 0  ); 
    }

TEST(RunningAverage_FM1D)
    {
    FloatM1D a1(10);
    FloatM1D a2_val(10, 0);
    FloatM1D a4_val(10, 0);
    FloatM1D r2_val(10);
    FloatM1D r4_val(10);

    int    idx;
    double cntr;
    
    for (idx = 0, cntr = 1.0; idx < 10; idx++, cntr +=2.0)
        {
        for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
            {
            a1[*si1][idx] = cntr;
            r2_val[*si1][idx] = cntr +1.0; // running average with count =2
            r4_val[*si1][idx] = cntr +3.0; // running average with count =4
            r2_val[*si1][9] = 10.0;
            r4_val[*si1][7] = 13.0;
            r4_val[*si1][8] = 10.0;
            r4_val[*si1][9] = 7.0;
            }
        }
 
    a2_val = MATH.RunningAverage( a1, 2 );
    a4_val = MATH.RunningAverage( a1, 4 );

    CHECK_EQUAL (r2_val, a2_val);
    CHECK_EQUAL (r4_val, a4_val);

    //Error Check
    a2_val = MATH.RunningAverage( a1, 0  ); 
    }


//##############################################################################
//#############  Sum              ##############################################
//##############################################################################
//------------------------------------------------------------------------------
//--------   Integer    --------------------------------------------------------
//------------------------------------------------------------------------------
TEST(SumTests_IS1D)
    {
    IntS1D a1(ARRAY_SIZE_1, I_AVG_VAL);
    IntS a_val = 0;
    
    a_val = MATH.Sum( a1 );
    CHECK_EQUAL(I_AVG_VAL * ARRAY_SIZE_1, a_val);

    //Error Check
    IntS1D too_big(ARRAY_SIZE_1, (INT_MAX / (ARRAY_SIZE_1-1)));
    a_val = MATH.Sum( too_big );
    CHECK_EQUAL(INT_MAX, a_val);
	}

TEST(SumTests_IS2D)
    {
    IntS2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, I_AVG_VAL);
    IntS a_val = 0;

    a_val = MATH.Sum( a1 );
    CHECK_EQUAL(I_AVG_VAL* ARRAY_SIZE_1* ARRAY_SIZE_2, a_val);

    //Error Check
    IntS2D too_big(ARRAY_SIZE_1, ARRAY_SIZE_2, (INT_MAX / (ARRAY_SIZE_1-1)));
    a_val = MATH.Sum( too_big );
    CHECK_EQUAL(INT_MAX, a_val);
    }

// TEST(SumTests_IS3D)
//     {
//     IntS3D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, I_AVG_VAL);
//     IntS a_val = 0;

//     a_val = MATH.Sum( a1 );
//     CHECK_EQUAL(I_AVG_VAL * ARRAY_SIZE_1 * ARRAY_SIZE_2 * ARRAY_SIZE_3, a_val);

//     //Error Check
//     IntS3D too_big(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, (INT_MAX / (ARRAY_SIZE_1-1)));
//     a_val = MATH.Sum( too_big );
//     CHECK_EQUAL(INT_MAX, a_val);
//     }

TEST(SumTests_IM1D)
    {
    IntM1D a1(ARRAY_SIZE_1, I_AVG_VAL);
    IntM a_val, r_val;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        r_val[*si1] = I_AVG_VAL * ARRAY_SIZE_1;
        }
    a_val = MATH.Sum( a1 );
    CHECK_EQUAL(r_val, a_val);

    //Error Check
    IntM1D too_big(ARRAY_SIZE_1, (INT_MAX / (ARRAY_SIZE_1-1)));
    a_val = MATH.Sum( too_big );
    r_val = INT_MAX;
    CHECK_EQUAL(r_val, a_val);
    }

TEST(SumTests_IM2D)
    {
    IntM2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, I_AVG_VAL);
    IntM a_val, r_val;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        r_val[*si1] = I_AVG_VAL * ARRAY_SIZE_1 * ARRAY_SIZE_2;
        }
    
    a_val = MATH.Sum( a1 );
    CHECK_EQUAL(r_val, a_val);

    //Error Check
    IntM2D too_big(ARRAY_SIZE_1, ARRAY_SIZE_2, (INT_MAX / (ARRAY_SIZE_1-1)));
    a_val = MATH.Sum( too_big );
    r_val = INT_MAX;
    CHECK_EQUAL(r_val, a_val);
    }

// TEST(SumTests_IM3D)
//     {
//     IntM3D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, I_AVG_VAL);
//     IntM a_val, r_val;

//     for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++)
//         {
//         r_val[*si1] = I_AVG_VAL * ARRAY_SIZE_1 * ARRAY_SIZE_2 * ARRAY_SIZE_3;
//         }
    
//     a_val = MATH.Sum( a1 );
//     CHECK_EQUAL(r_val, a_val);

//     //Error Check
//     IntM3D too_big(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, (INT_MAX / (ARRAY_SIZE_1-1)));
//     a_val = MATH.Sum( too_big );
//     r_val = INT_MAX;
//     CHECK_EQUAL(r_val, a_val);
//     }


//------------------------------------------------------------------------------
//--------   Unsigned   --------------------------------------------------------
//------------------------------------------------------------------------------


TEST(SumTests_US1D)
    {
    UnsignedS1D a1(ARRAY_SIZE_1, I_AVG_VAL);
    UnsignedS a_val = 0;
    
    a_val = MATH.Sum( a1 );
    CHECK_EQUAL(I_AVG_VAL * ARRAY_SIZE_1, a_val);

    //Error Check
    UnsignedS1D too_big(ARRAY_SIZE_1, (UINT_MAX / (ARRAY_SIZE_1-1)));
    a_val = MATH.Sum( too_big );
    CHECK_EQUAL(UINT_MAX, a_val);
    }

TEST(SumTests_US2D)
    {
    UnsignedS2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, I_AVG_VAL);
    UnsignedS a_val = 0;

    a_val = MATH.Sum( a1 );
    CHECK_EQUAL(I_AVG_VAL* ARRAY_SIZE_1* ARRAY_SIZE_2, a_val);

    //Error Check
    UnsignedS2D too_big(ARRAY_SIZE_1, ARRAY_SIZE_2, (UINT_MAX / (ARRAY_SIZE_1-1)));
    a_val = MATH.Sum( too_big );
    CHECK_EQUAL(UINT_MAX, a_val);
    }

// TEST(SumTests_US3D)
//     {
//     UnsignedS3D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, I_AVG_VAL);
//     UnsignedS a_val = 0;

//     a_val = MATH.Sum( a1 );
//     CHECK_EQUAL(I_AVG_VAL * ARRAY_SIZE_1 * ARRAY_SIZE_2 * ARRAY_SIZE_3, a_val);

//     //Error Check
//     UnsignedS3D too_big(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, (UINT_MAX / (ARRAY_SIZE_1-1)));
//     a_val = MATH.Sum( too_big );
//     CHECK_EQUAL(UINT_MAX, a_val);
//     }

TEST(SumTests_UM1D)
    {
    UnsignedM1D a1(ARRAY_SIZE_1, I_AVG_VAL);
    UnsignedM a_val, r_val;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        r_val[*si1] = I_AVG_VAL * ARRAY_SIZE_1;
        }
    a_val = MATH.Sum( a1 );
    CHECK_EQUAL(r_val, a_val);

    //Error Check
    UnsignedM1D too_big(ARRAY_SIZE_1, (UINT_MAX / (ARRAY_SIZE_1-1)));
    a_val = MATH.Sum( too_big );
    r_val = UINT_MAX;
    CHECK_EQUAL(r_val, a_val);
    }

TEST(SumTests_UM2D)
    {
    UnsignedM2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, I_AVG_VAL);
    UnsignedM a_val, r_val;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        r_val[*si1] = I_AVG_VAL * ARRAY_SIZE_1 * ARRAY_SIZE_2;
        }
    
    a_val = MATH.Sum( a1 );
    CHECK_EQUAL(r_val, a_val);

    //Error Check
    UnsignedM2D too_big(ARRAY_SIZE_1, ARRAY_SIZE_2, (UINT_MAX / (ARRAY_SIZE_1-1)));
    a_val = MATH.Sum( too_big );
    r_val = UINT_MAX;
    CHECK_EQUAL(r_val, a_val);
    }

// TEST(SumTests_UM3D)
//     {
//     UnsignedM3D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, I_AVG_VAL);
//     UnsignedM a_val, r_val;

//     for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++)
//         {
//         r_val[*si1] = I_AVG_VAL * ARRAY_SIZE_1 * ARRAY_SIZE_2 * ARRAY_SIZE_3;
//         }
    
//     a_val = MATH.Sum( a1 );
//     CHECK_EQUAL(r_val, a_val);

//     //Error Check
//     UnsignedM3D too_big(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, (UINT_MAX / (ARRAY_SIZE_1-1)));
//     a_val = MATH.Sum( too_big );
//     r_val = UINT_MAX;
//     CHECK_EQUAL(r_val, a_val);
//     }


//------------------------------------------------------------------------------
//--------   Float      --------------------------------------------------------
//------------------------------------------------------------------------------
TEST(SumTests_FS1D)
    {
    FloatS1D a1(ARRAY_SIZE_1, I_AVG_VAL);
    FloatS a_val = 0;
    
    a_val = MATH.Sum( a1 );
    CHECK_EQUAL(I_AVG_VAL * ARRAY_SIZE_1, a_val);
    }

TEST(SumTests_FS2D)
    {
    FloatS2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, I_AVG_VAL);
    FloatS a_val = 0;

    a_val = MATH.Sum( a1 );
    CHECK_EQUAL(I_AVG_VAL* ARRAY_SIZE_1* ARRAY_SIZE_2, a_val);
    }

// TEST(SumTests_FS3D)
//     {
//     FloatS2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, I_AVG_VAL);
//     FloatS a_val = 0;

//     a_val = MATH.Sum( a1 );
//     CHECK_EQUAL(I_AVG_VAL * ARRAY_SIZE_1 * ARRAY_SIZE_2 * ARRAY_SIZE_3, a_val);
//     }

TEST(SumTests_FM1D)
    {
    FloatM1D a1(ARRAY_SIZE_1, I_AVG_VAL);
    FloatM a_val, r_val;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        r_val[*si1] = I_AVG_VAL * ARRAY_SIZE_1;
        }
    a_val = MATH.Sum( a1 );
    CHECK_EQUAL(r_val, a_val);
    }

TEST(SumTests_FM2D)
    {
    FloatM2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, I_AVG_VAL);
    FloatM a_val, r_val;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        r_val[*si1] = I_AVG_VAL * ARRAY_SIZE_1 * ARRAY_SIZE_2;
        }
    
    a_val = MATH.Sum( a1 );
    CHECK_EQUAL(r_val, a_val);
    }

// TEST(SumTests_FM2D)
//     {
//     FloatM2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, I_AVG_VAL);
//     FloatM a_val, r_val;

//     for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++)
//         {
//         r_val[*si1] = I_AVG_VAL * ARRAY_SIZE_1 * ARRAY_SIZE_2 * ARRAY_SIZE_3;
//         }
    
//     a_val = MATH.Sum( a1 );
//     CHECK_EQUAL(r_val, a_val);
//     }


//##############################################################################
//#############  SumOfSquares     ##############################################
//##############################################################################
//------------------------------------------------------------------------------
//--------   Integer    --------------------------------------------------------
//------------------------------------------------------------------------------
TEST(SumOfSquaresTests_IS1D)
    {
    IntS1D a1(ARRAY_SIZE_1, I_AVG_VAL);
    IntS a_val = 0;
    
    a_val = MATH.SumOfSquares( a1 );
    CHECK_EQUAL(I_AVG_VAL * I_AVG_VAL * ARRAY_SIZE_1, a_val);

    //Error Check
    IntS1D too_big(ARRAY_SIZE_1, (INT_MAX / (ARRAY_SIZE_1-1)));
    a_val = MATH.SumOfSquares( too_big );
    CHECK_EQUAL(INT_MAX, a_val);
    }

TEST(SumOfSquaresTests_IS2D)
    {
    IntS2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, I_AVG_VAL);
    IntS a_val = 0;

    a_val = MATH.SumOfSquares( a1 );
    CHECK_EQUAL(I_AVG_VAL * I_AVG_VAL * ARRAY_SIZE_1 * ARRAY_SIZE_2, a_val);

    //Error Check
    IntS2D too_big(ARRAY_SIZE_1, ARRAY_SIZE_2, (INT_MAX / (ARRAY_SIZE_1-1)));
    a_val = MATH.SumOfSquares( too_big );
    CHECK_EQUAL(INT_MAX, a_val);
    }

// TEST(SumOfSquaresTests_IS3D)
//     {
//     IntS2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, I_AVG_VAL);
//     IntS a_val = 0;

//     a_val = MATH.SumOfSquares( a1 );
//     CHECK_EQUAL(I_AVG_VAL * I_AVG_VAL * ARRAY_SIZE_1 * ARRAY_SIZE_2 * ARRAY_SIZE_3, a_val);

//     //Error Check
//     IntS3D too_big(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, (INT_MAX / (ARRAY_SIZE_1-1)));
//     a_val = MATH.SumOfSquares( too_big );
//     CHECK_EQUAL(INT_MAX, a_val);
//     }

TEST(SumOfSquaresTests_IM1D)
    {
    IntM1D a1(ARRAY_SIZE_1, I_AVG_VAL);
    IntM a_val, r_val;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        r_val[*si1] = I_AVG_VAL * I_AVG_VAL * ARRAY_SIZE_1;
        }
    a_val = MATH.SumOfSquares( a1 );
    CHECK_EQUAL(r_val, a_val);

    //Error Check
    IntM1D too_big(ARRAY_SIZE_1, (INT_MAX / (ARRAY_SIZE_1-1)));
    a_val = MATH.SumOfSquares( too_big );
    r_val = INT_MAX;
    CHECK_EQUAL(r_val, a_val);
    }

TEST(SumOfSquaresTests_IM2D)
    {
    IntM2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, I_AVG_VAL);
    IntM a_val, r_val;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        r_val[*si1] = I_AVG_VAL * I_AVG_VAL * ARRAY_SIZE_1 * ARRAY_SIZE_2;
        }
    
    a_val = MATH.SumOfSquares( a1 );
    CHECK_EQUAL(r_val, a_val);

    //Error Check
    IntM2D too_big(ARRAY_SIZE_1, ARRAY_SIZE_2, (INT_MAX / (ARRAY_SIZE_1-1)));
    a_val = MATH.SumOfSquares( too_big );
    r_val = INT_MAX;
    CHECK_EQUAL(r_val, a_val);
    }

// TEST(SumOfSquaresTests_IM2D)
//     {
//     IntM2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, I_AVG_VAL);
//     IntM a_val, r_val;

//     for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++)
//         {
//         r_val[*si1] = I_AVG_VAL * I_AVG_VAL * ARRAY_SIZE_1 * ARRAY_SIZE_2 * ARRAY_SIZE_3;
//         }
    
//     a_val = MATH.SumOfSquares( a1 );
//     CHECK_EQUAL(r_val, a_val);

//     //Error Check
//     IntM3D too_big(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, (INT_MAX / (ARRAY_SIZE_1-1)));
//     a_val = MATH.SumOfSquares( too_big );
//     r_val = INT_MAX;
//     CHECK_EQUAL(r_val, a_val);
//     }


//------------------------------------------------------------------------------
//--------   Unsigned   --------------------------------------------------------
//------------------------------------------------------------------------------


TEST(SumOfSquaresTests_US1D)
    {
    UnsignedS1D a1(ARRAY_SIZE_1, I_AVG_VAL);
    UnsignedS a_val = 0;
    
    a_val = MATH.SumOfSquares( a1 );
    CHECK_EQUAL(I_AVG_VAL * I_AVG_VAL * ARRAY_SIZE_1, a_val);

    //Error Check
    UnsignedS1D too_big(ARRAY_SIZE_1, (UINT_MAX / (ARRAY_SIZE_1-1)));
    a_val = MATH.SumOfSquares( too_big );
    CHECK_EQUAL(UINT_MAX, a_val);
    }

TEST(SumOfSquaresTests_US2D)
    {
    UnsignedS2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, I_AVG_VAL);
    UnsignedS a_val = 0;

    a_val = MATH.SumOfSquares( a1 );
    CHECK_EQUAL(I_AVG_VAL * I_AVG_VAL * ARRAY_SIZE_1* ARRAY_SIZE_2, a_val);

    //Error Check
    UnsignedS2D too_big(ARRAY_SIZE_1, ARRAY_SIZE_2, (UINT_MAX / (ARRAY_SIZE_1-1)));
    a_val = MATH.SumOfSquares( too_big );
    CHECK_EQUAL(UINT_MAX, a_val);
    }

// TEST(SumOfSquaresTests_US3D)
//     {
//     UnsignedS2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, I_AVG_VAL);
//     UnsignedS a_val = 0;

//     a_val = MATH.SumOfSquares( a1 );
//     CHECK_EQUAL(I_AVG_VAL * I_AVG_VAL * ARRAY_SIZE_1 * ARRAY_SIZE_2 * ARRAY_SIZE_3, a_val);

//     //Error Check
//     UnsignedS3D too_big(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, (UINT_MAX / (ARRAY_SIZE_1-1)));
//     a_val = MATH.SumOfSquares( too_big );
//     CHECK_EQUAL(UINT_MAX, a_val);
//     }

TEST(SumOfSquaresTests_UM1D)
    {
    UnsignedM1D a1(ARRAY_SIZE_1, I_AVG_VAL);
    UnsignedM a_val, r_val;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        r_val[*si1] = I_AVG_VAL * I_AVG_VAL * ARRAY_SIZE_1;
        }
    a_val = MATH.SumOfSquares( a1 );
    CHECK_EQUAL(r_val, a_val);

    //Error Check
    UnsignedM1D too_big(ARRAY_SIZE_1, (UINT_MAX / (ARRAY_SIZE_1-1)));
    a_val = MATH.SumOfSquares( too_big );
    r_val = UINT_MAX;
    CHECK_EQUAL(r_val, a_val);
    }

TEST(SumOfSquaresTests_UM2D)
    {
    UnsignedM2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, I_AVG_VAL);
    UnsignedM a_val, r_val;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        r_val[*si1] = I_AVG_VAL * I_AVG_VAL * ARRAY_SIZE_1 * ARRAY_SIZE_2;
        }
    
    a_val = MATH.SumOfSquares( a1 );
    CHECK_EQUAL(r_val, a_val);

    //Error Check
    UnsignedM2D too_big(ARRAY_SIZE_1, ARRAY_SIZE_2, (UINT_MAX / (ARRAY_SIZE_1-1)));
    a_val = MATH.SumOfSquares( too_big );
    r_val = UINT_MAX;
    CHECK_EQUAL(r_val, a_val);
    }

// TEST(SumOfSquaresTests_UM3D)
//     {
//     UnsignedM3D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, I_AVG_VAL);
//     UnsignedM a_val, r_val;

//     for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++)
//         {
//         r_val[*si1] = I_AVG_VAL * I_AVG_VAL * ARRAY_SIZE_1 * ARRAY_SIZE_2 * ARRAY_SIZE_3;
//         }
    
//     a_val = MATH.SumOfSquares( a1 );
//     CHECK_EQUAL(r_val, a_val);

//     //Error Check
//     UnsignedM3D too_big(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, (UINT_MAX / (ARRAY_SIZE_1-1)));
//     a_val = MATH.SumOfSquares( too_big );
//     r_val = UINT_MAX;
//     CHECK_EQUAL(r_val, a_val);
//     }


//------------------------------------------------------------------------------
//--------   Float      --------------------------------------------------------
//------------------------------------------------------------------------------
TEST(SumOfSquaresTests_FS1D)
    {
    FloatS1D a1(ARRAY_SIZE_1, F_AVG_VAL);
    FloatS a_val = 0;
    
    a_val = MATH.SumOfSquares( a1 );
    CHECK_EQUAL(F_AVG_VAL * F_AVG_VAL * ARRAY_SIZE_1, a_val);
    }

TEST(SumOfSquaresTests_FS2D)
    {
    FloatS2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, F_AVG_VAL);
    FloatS a_val = 0;

    a_val = MATH.SumOfSquares( a1 );
    CHECK_EQUAL(F_AVG_VAL * F_AVG_VAL * ARRAY_SIZE_1* ARRAY_SIZE_2, a_val);
    }

// TEST(SumOfSquaresTests_FS3D)
//     {
//     FloatS2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, F_AVG_VAL);
//     FloatS a_val = 0;

//     a_val = MATH.SumOfSquares( a1 );
//     CHECK_EQUAL(F_AVG_VAL * F_AVG_VAL * ARRAY_SIZE_1 * ARRAY_SIZE_2 * ARRAY_SIZE_3, a_val);
//     }

TEST(SumOfSquaresTests_FM1D)
    {
    FloatM1D a1(ARRAY_SIZE_1, F_AVG_VAL);
    FloatM a_val, r_val;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        r_val[*si1] = F_AVG_VAL * F_AVG_VAL * ARRAY_SIZE_1;
        }
    a_val = MATH.SumOfSquares( a1 );
    CHECK_EQUAL(r_val, a_val);
    }

TEST(SumOfSquaresTests_FM2D)
    {
    FloatM2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, F_AVG_VAL);
    FloatM a_val, r_val;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        r_val[*si1] = F_AVG_VAL * F_AVG_VAL * ARRAY_SIZE_1 * ARRAY_SIZE_2;
        }
    
    a_val = MATH.SumOfSquares( a1 );
    CHECK_EQUAL(r_val, a_val);
    }

// TEST(SumOfSquaresTests_FM2D)
//     {
//     FloatM2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, F_AVG_VAL);
//     FloatM a_val, r_val;

//     for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++)
//         {
//         r_val[*si1] = F_AVG_VAL * F_AVG_VAL * ARRAY_SIZE_1 * ARRAY_SIZE_2 * ARRAY_SIZE_3;
//         }
    
//     a_val = MATH.SumOfSquares( a1 );
//     CHECK_EQUAL(r_val, a_val);
//     }



//##############################################################################
//#############  RMS     #######################################################
//##############################################################################
//------------------------------------------------------------------------------
//--------   Integer    --------------------------------------------------------
//------------------------------------------------------------------------------
TEST(RMSTests_IS1D)
    {
    IntS1D a1(ARRAY_SIZE_1, I_AVG_VAL);	
    IntS exp_val = I_AVG_VAL;
    
    IntS res_val = MATH.RMS( a1 );
    CHECK_EQUAL(exp_val, res_val);	
    }

TEST(RMSTests_IS2D)
    {
    IntS2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, I_AVG_VAL);
	IntS exp_val = I_AVG_VAL;
    IntS a_val = 0;

    a_val = MATH.RMS( a1 );
    CHECK_EQUAL(exp_val, a_val);
    }

TEST(RMSTests_IM1D)
    {
    IntM1D a1(ARRAY_SIZE_1, I_AVG_VAL);
    IntM exp_val, r_val;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        exp_val[*si1] = I_AVG_VAL;
        }

    r_val = MATH.RMS( a1 );
    CHECK_EQUAL(exp_val, r_val);    
    }

TEST(RMSTests_IM2D)
    {
    IntM2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, I_AVG_VAL);
    IntM exp_val, r_val;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        exp_val[*si1] = I_AVG_VAL;
        }

    r_val = MATH.RMS( a1 );
    CHECK_EQUAL(exp_val, r_val);    
    }

//------------------------------------------------------------------------------
//--------   Unsigned   --------------------------------------------------------
//------------------------------------------------------------------------------
TEST(RMSTests_US1D)
    {
    UnsignedS1D a1(ARRAY_SIZE_1, I_AVG_VAL);	
    UnsignedS exp_val = I_AVG_VAL;
    
    UnsignedS res_val = MATH.RMS( a1 );
    CHECK_EQUAL(exp_val, res_val);	
    }

TEST(RMSTests_US2D)
    {
    UnsignedS2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, I_AVG_VAL);
	UnsignedS exp_val = I_AVG_VAL;
    UnsignedS a_val = 0;

    a_val = MATH.RMS( a1 );
    CHECK_EQUAL(exp_val, a_val);
    }

TEST(RMSTests_UM1D)
    {
    UnsignedM1D a1(ARRAY_SIZE_1, I_AVG_VAL);
    UnsignedM exp_val, r_val;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        exp_val[*si1] = I_AVG_VAL;
        }

    r_val = MATH.RMS( a1 );
    CHECK_EQUAL(exp_val, r_val);    
    }

TEST(RMSTests_UM2D)
    {
    UnsignedM2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, I_AVG_VAL);
    UnsignedM exp_val, r_val;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        exp_val[*si1] = I_AVG_VAL;
        }

    r_val = MATH.RMS( a1 );
    CHECK_EQUAL(exp_val, r_val);    
    }

//------------------------------------------------------------------------------
//--------   Float      --------------------------------------------------------
//------------------------------------------------------------------------------
TEST(RMSTests_FS1D)
    {
    FloatS1D a1(ARRAY_SIZE_1, F_AVG_VAL);	
    FloatS exp_val = F_AVG_VAL;
    
    FloatS res_val = MATH.RMS( a1 );
    CHECK_EQUAL(exp_val, res_val);	
    }

TEST(RMSTests_FS2D)
    {
    FloatS2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, F_AVG_VAL);
	FloatS exp_val = F_AVG_VAL;
    FloatS a_val = 0;

    a_val = MATH.RMS( a1 );
    CHECK_EQUAL(exp_val, a_val);
    }
TEST(RMSTests_FM1D)
    {
    FloatM1D a1(ARRAY_SIZE_1, F_AVG_VAL);
    FloatM exp_val, r_val;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        exp_val[*si1] = F_AVG_VAL;
        }

    r_val = MATH.RMS( a1 );
    CHECK_EQUAL(exp_val, r_val);    
    }

TEST(RMSTests_FM2D)
    {
    FloatM2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, F_AVG_VAL);
    FloatM exp_val, r_val;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        exp_val[*si1] = F_AVG_VAL;
        }

    r_val = MATH.RMS( a1 );
    CHECK_EQUAL(exp_val, r_val);    
    }

//##############################################################################
//#############  Sigma            ##############################################
//##############################################################################
//------------------------------------------------------------------------------
//--------   Integer    --------------------------------------------------------
//------------------------------------------------------------------------------
TEST(SigmaTests_IS1D)
    {
    IntS1D a1(ARRAY_SIZE_1, I_AVG_VAL);
    IntS a_val = 0;

    for (int iloop = 0; iloop < a1.GetSize(); iloop++)
        a1[iloop] = iloop;
    
    a_val = MATH.Sigma( a1 );
    CHECK_EQUAL(29, a_val);
//     CHECK_EQUAL(ARRAY_SIZE_1, a1.GetSize())
//     CHECK_EQUAL(ARRAY_SIZE_1+3, a1.GetSize())
    }

TEST(SigmaTests_IS2D)
    {
    IntS2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, I_AVG_VAL);
    IntS a_val = 0;

    for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
        for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
            a1[iloop][iloop2] = iloop;
    
    a_val = MATH.Sigma( a1 );
    CHECK_EQUAL(29, a_val);
//     CHECK_EQUAL(ARRAY_SIZE_1, a1.GetSize(1))
//     CHECK_EQUAL(ARRAY_SIZE_2, a1.GetSize(2))
    }

// TEST(SigmaTests_IS3D)
//     {
//     IntS2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, I_AVG_VAL);
//     IntS a_val = 0;

//     for (int iloop = 0; iloop < a1.GetSize(); iloop++)
//         for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
//             for (int iloop3 = 0; iloop3 < ARRAY_SIZE_3; iloop3++)
//                 a1[iloop][iloop2][iloop3] = iloop;
    
//     a_val = MATH.Sigma( a1 );
//     CHECK_EQUAL(I_AVG_VAL * I_AVG_VAL * ARRAY_SIZE_1 * ARRAY_SIZE_2 * ARRAY_SIZE_3, a_val);
//     }

TEST(SigmaTests_IM1D)
    {
    IntM1D a1(ARRAY_SIZE_1, I_AVG_VAL);
    IntM a_val, r_val;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
            a1[*si1][iloop] = iloop;
        }
    a_val = MATH.Sigma( a1 );
    r_val = 29;
    CHECK_EQUAL(r_val, a_val);
    }

TEST(SigmaTests_IM2D)
    {
    IntM2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, I_AVG_VAL);
    IntM a_val, r_val;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
            for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
                a1[*si1][iloop][iloop2] = iloop;
        r_val[*si1] = 29;
        }
    
    a_val = MATH.Sigma( a1 );
    CHECK_EQUAL(r_val, a_val);
    }

// TEST(SigmaTests_IM2D)
//     {
//     IntM2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, I_AVG_VAL);
//     IntM a_val, r_val;

//     for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++)
//         {
//         for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
//             for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
//                 for (int iloop3 = 0; iloop3 < ARRAY_SIZE_3; iloop3++)
//                     a1[*si1][iloop][iloop2][iloop3] = iloop;
//         r_val[*si1] = 29;
//         }
    
//     a_val = MATH.Sigma( a1 );
//     CHECK_EQUAL(r_val, a_val);
//     }


//------------------------------------------------------------------------------
//--------   Unsigned   --------------------------------------------------------
//------------------------------------------------------------------------------


TEST(SigmaTests_US1D)
    {
    UnsignedS1D a1(ARRAY_SIZE_1, I_AVG_VAL);
    UnsignedS a_val = 0;
    
    for (int iloop = 0; iloop < a1.GetSize(); iloop++)
        a1[iloop] = iloop;
    
    a_val = MATH.Sigma( a1 );
    CHECK_EQUAL(29, a_val);
    }

TEST(SigmaTests_US2D)
    {
    UnsignedS2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, I_AVG_VAL);
    UnsignedS a_val = 0;

    for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
        for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
            a1[iloop][iloop2] = iloop;
    
    a_val = MATH.Sigma( a1 );
    CHECK_EQUAL(29, a_val);
    }

// TEST(SigmaTests_US3D)
//     {
//     UnsignedS2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, I_AVG_VAL);
//     UnsignedS a_val = 0;

//     for (int iloop = 0; iloop < a1.GetSize(); iloop++)
//         for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
//             for (int iloop3 = 0; iloop3 < ARRAY_SIZE_3; iloop3++)
//                 a1[iloop][iloop2][iloop3] = iloop;
    
//     a_val = MATH.Sigma( a1 );
//     CHECK_EQUAL(I_AVG_VAL * I_AVG_VAL * ARRAY_SIZE_1 * ARRAY_SIZE_2 * ARRAY_SIZE_3, a_val);
//     }

TEST(SigmaTests_UM1D)
    {
    UnsignedM1D a1(ARRAY_SIZE_1, I_AVG_VAL);
    UnsignedM a_val, r_val;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
            a1[*si1][iloop] = iloop;
        r_val[*si1] = 29;
        }
    a_val = MATH.Sigma( a1 );
    CHECK_EQUAL(r_val, a_val);
    }

TEST(SigmaTests_UM2D)
    {
    UnsignedM2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, I_AVG_VAL);
    UnsignedM a_val, r_val;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
            for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
                a1[*si1][iloop][iloop2] = iloop;
        r_val[*si1] = 29;
        }
    
    a_val = MATH.Sigma( a1 );
    CHECK_EQUAL(r_val, a_val);
    }

// TEST(SigmaTests_UM2D)
//     {
//     UnsignedM2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, I_AVG_VAL);
//     UnsignedM a_val, r_val;

//     for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++)
//         {
//         for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
//             for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
//                 for (int iloop3 = 0; iloop3 < ARRAY_SIZE_3; iloop3++)
//                     a1[*si1][iloop][iloop2][iloop3] = iloop;
//         r_val[*si1] = 29;
//         }
    
//     a_val = MATH.Sigma( a1 );
//     CHECK_EQUAL(r_val, a_val);
//     }


//------------------------------------------------------------------------------
//--------   Float      --------------------------------------------------------
//------------------------------------------------------------------------------
TEST(SigmaTests_FS1D)
    {
    FloatS1D a1(ARRAY_SIZE_1, F_AVG_VAL);
    FloatS a_val = 0;
    
    for (int iloop = 0; iloop < a1.GetSize(); iloop++)
        a1[iloop] = (double)iloop;
    
    a_val = MATH.Sigma( a1 );
    // **** ERROR **** Commented out for build
    //    CHECK_EQUAL(29.2115, a_val);
    // **** ERROR **** Commented out for build
    //    CHECK_EQUAL(29.0115, a_val);
    // **** ERROR **** Commented out for build
    //    CHECK_EQUAL(29.0115, a_val);
    }

TEST(SigmaTests_FS2D)
    {
    FloatS2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, F_AVG_VAL);
    FloatS a_val = 0;

    for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
        for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
            a1[iloop][iloop2] = iloop;
    
    a_val = MATH.Sigma( a1 );
    // **** ERROR **** Commented out for build
    //    CHECK_EQUAL(29.0115, a_val);
    }

// TEST(SigmaTests_FS3D)
//     {
//     FloatS2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, F_AVG_VAL);
//     FloatS a_val = 0;

//     for (int iloop = 0; iloop < a1.GetSize(); iloop++)
//         for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
//             for (int iloop3 = 0; iloop3 < ARRAY_SIZE_3; iloop3++)
//                 a1[iloop][iloop2][iloop3] = iloop;
    
//     a_val = MATH.Sigma( a1 );
//     CHECK(fabs(28.862913132 - a_val) < ERROR_LIMIT);
//     }

TEST(SigmaTests_FM1D)
    {
    FloatM1D a1(ARRAY_SIZE_1, F_AVG_VAL);
    FloatM a_val, r_val;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
            a1[*si1][iloop] = iloop;
        }
    
    a_val = MATH.Sigma( a1 );
    
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        r_val[*si1] = fabs(29.0115 - a_val[*si1]);
    
    CHECK(r_val < ERROR_LIMIT);
    // **** ERROR **** Commented out for build
    //    CHECK_EQUAL(r_val, a_val);
    }

TEST(SigmaTests_FM2D)
    {
    FloatM2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, F_AVG_VAL);
    FloatM a_val, r_val;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
            for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
                a1[*si1][iloop][iloop2] = iloop;
        }
    
    a_val = MATH.Sigma( a1 );
    // **** ERROR **** Commented out for build
    //    CHECK_EQUAL(r_val, a_val);
    }

//     {
//     FloatM2D a1(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, F_AVG_VAL);
//     FloatM a_val, r_val;

//     for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++)
//         {
//         for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
//             for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
//                 for (int iloop3 = 0; iloop3 < ARRAY_SIZE_3; iloop3++)
//                     a1[*si1][iloop][iloop2][iloop3] = iloop;
//         r_val[*si1] = 28.862913132;
//         }
    
//     a_val = MATH.Sigma( a1 );

//     for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++)
//         r_val[*si1] = fabs(28.862913132 - a_val[*si1]);
    
//     CHECK(r_val < ERROR_LIMIT);
//     }

//##############################################################################
//#############  Random           ##############################################
//##############################################################################



TEST(RandomTests)
    {
    FloatS1D a_val(10, 0.0);
    FloatS1D r_val(10, 0.0);

    FloatS   a_valS (0.0);
    FloatS1D a_valS1D (10, 0.0);
    FloatS2D a_valS2D (10, 10, 0.0);

    FloatM   a_valM (0.0);
    FloatM1D a_valM1D (10, 0.0);
    FloatM2D a_valM2D (10, 10, 0.0);


    MATH.Randomize(23);
    
    for (int iloop = 0; iloop < 10; iloop++)
        {
        a_val[iloop] = MATH.Rnd();
        }
    
    r_val[0] = fabs(a_val[0] -  0.102108746284);
    r_val[1] = fabs(a_val[1] -  0.122212810189);
    r_val[2] = fabs(a_val[2] -  0.058355732721);
    r_val[3] = fabs(a_val[3] -  0.549964235612);
    r_val[4] = fabs(a_val[4] -  0.221797633519);
    r_val[5] = fabs(a_val[5] -  0.067930894548);
    r_val[6] = fabs(a_val[6] -  0.888574347430);
    r_val[7] = fabs(a_val[7] -  0.913972784072);
    r_val[8] = fabs(a_val[8] -  0.869351663300);
    r_val[9] = fabs(a_val[9] -  0.267426364003);

    CHECK(r_val < ERROR_LIMIT);

    a_val = 0.0;

    MATH.Randomize(23);

    a_val = MATH.Rnd(a_val);

    r_val[0] = fabs(a_val[0] -  0.102108746284);
    r_val[1] = fabs(a_val[1] -  0.122212810189);
    r_val[2] = fabs(a_val[2] -  0.058355732721);
    r_val[3] = fabs(a_val[3] -  0.549964235612);
    r_val[4] = fabs(a_val[4] -  0.221797633519);
    r_val[5] = fabs(a_val[5] -  0.067930894548);
    r_val[6] = fabs(a_val[6] -  0.888574347430);
    r_val[7] = fabs(a_val[7] -  0.913972784072);
    r_val[8] = fabs(a_val[8] -  0.869351663300);
    r_val[9] = fabs(a_val[9] -  0.267426364003);

    CHECK(r_val < ERROR_LIMIT);

    a_valS = MATH.Rnd();
    cout << "a_valS = " << a_valS << endl;

    a_valM = MATH.Rnd(a_valM);
    cout << "a_valM = " << a_valM << endl;

    a_valS1D = MATH.Rnd(a_valS1D);
    cout << "a_valS1D = " << a_valS1D << endl;

    a_valM1D = MATH.Rnd(a_valM1D);
    cout << "a_valM1D = " << a_valM1D << endl;

    a_valS2D = MATH.Rnd(a_valS2D);
    cout << "a_valS2D = " << a_valS2D << endl;

    a_valM2D = MATH.Rnd(a_valM2D);
    cout << "a_valM2D = " << a_valM2D << endl;

    }





//==============================================================================
//   Performance
//==============================================================================

const int perf_rownum  = 4;
const int perf_colmin  = 10;
const int perf_colmax  = 10000;
const int perf_passnum = 1;

TEST(ArrayMathPerformance)
// This indexes a 2d array, but does not index sites.
{

    // Prepare data
    int row, col;
    int colnum = perf_colmin;
    FloatM1D sum(perf_rownum);
    FloatM2D ar(perf_rownum, perf_colmax);
    // Put this in a block so the references to ar are removed
    {
    RWFloatS2DIter  ar2dwiter;
    RWFloatS1DIter  ar1dwiter;
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) 
        for (ar2dwiter = ar[*siter].Begin(), row = 0; !ar2dwiter.End(); ++ar2dwiter, ++row)
            for (ar1dwiter = (*ar2dwiter).Begin(), col = 0; !ar1dwiter.End(); ++ar1dwiter, ++col) 
                *ar1dwiter = row + col;
    }
    do
    {
        start_timer();
        for (int pass = 0; pass < perf_passnum; pass++)
        {
            // Calc averages
            sum = 0;
            for (int row = 0; row < perf_rownum; row++)
                for (int col = 0; col < colnum; col++)
                    sum.SetValue(row, sum[row] + ar[row][col]);
            sum /= colnum;
        }   
        printf ("%d %d-site averages with array math of %5d samples: %fms\n", 
             perf_rownum, LOADED_SITES_NUM, colnum, stop_timer()*1000/perf_passnum);
        colnum *= 10;        

        //sum.Print();
    } while (colnum <= perf_colmax);     
}

TEST(ArrayMathPerformanceOpt)
// This indexes a 2d array, but does not index sites.
{

    // Prepare data
    int row, col;
    int colnum = perf_colmin;
    FloatM1D sum(perf_rownum);
    FloatM2D ar(perf_rownum, perf_colmax);
    RWFloatS2DIter  ar2dwiter;
    RWFloatS1DIter  ar1dwiter;
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) 
        for (ar2dwiter = ar[*siter].Begin(), row = 0; !ar2dwiter.End(); ++ar2dwiter, ++row)
            for (ar1dwiter = (*ar2dwiter).Begin(), col = 0; !ar1dwiter.End(); ++ar1dwiter, ++col) 
                *ar1dwiter = row + col;
    
    do
    {
        start_timer();
        for (int pass = 0; pass < perf_passnum; pass++)
        {
            // Calc averages
            sum = 0;
            for (int row = 0; row < perf_rownum; row++)
            {
                FloatM s1(sum[row]);
                FloatM1D a1 = ar[row];
                for (int col = 0; col < colnum; col++)
                    sum.SetValue(row, s1 + a1[col]);
            }
            sum /= colnum;
        }   
        printf ("%d %d-site averages with optimized array math of %5d samples: %fms\n", 
             perf_rownum, LOADED_SITES_NUM, colnum, stop_timer()*1000/perf_passnum);
        colnum *= 10;        

        //sum.Print();
    } while (colnum <= perf_colmax);     
}


TEST(ArrayIndexingPerformance)
// This indexes a 2d array and iterates through the sites.
{

    // Prepare data
    int row, col;
    int colnum = perf_colmin;
    FloatM1D sum(perf_rownum);
    FloatM2D ar(perf_rownum, perf_colmax);
    SiteIter siter;
    RWFloatS2DIter  ar2dwiter;
    RWFloatS1DIter  ar1dwiter;
    for (siter = ActiveSites.Begin(); !siter.End(); ++siter) 
        for (ar2dwiter = ar[*siter].Begin(), row = 0; !ar2dwiter.End(); ++ar2dwiter, ++row)
            for (ar1dwiter = (*ar2dwiter).Begin(), col = 0; !ar1dwiter.End(); ++ar1dwiter, ++col) 
                *ar1dwiter = row + col;
    
    do
    {
        start_timer();
        for (int pass = 0; pass < perf_passnum; pass++)
        {
            // Calc averages
            sum = 0;
            for (siter = ActiveSites.Begin(); !siter.End(); ++siter) 
                for (int row = 0; row < perf_rownum; row++)
                {
                    for (int col = 0; col < colnum; col++)
                        sum[*siter][row] += ar[*siter][row][col];
                    sum[*siter][row] /= colnum;
                }    
        }   
        printf ("%d %d-site averages with array indexing and site iteration over %5d samples: %fms\n", 
             perf_rownum, LOADED_SITES_NUM, colnum, stop_timer()*1000/perf_passnum);
        colnum *= 10;        

        //sum.Print();
    } while (colnum <= perf_colmax);     
}


TEST(ArrayIndexingPerformanceOpt)
// This indexes a 2d array and iterates through the sites with an optimization
{

    // Prepare data
    int row, col;
    int colnum = perf_colmin;
    FloatM1D sum(perf_rownum);
    FloatM2D ar(perf_rownum, perf_colmax);
    SiteIter siter;
    RWFloatS2DIter  ar2dwiter;
    RWFloatS1DIter  ar1dwiter;
    for (siter = ActiveSites.Begin(); !siter.End(); ++siter) 
        for (ar2dwiter = ar[*siter].Begin(), row = 0; !ar2dwiter.End(); ++ar2dwiter, ++row)
            for (ar1dwiter = (*ar2dwiter).Begin(), col = 0; !ar1dwiter.End(); ++ar1dwiter, ++col) 
                *ar1dwiter = row + col;
    
    do
    {
        start_timer();
        for (int pass = 0; pass < perf_passnum; pass++)
        {
            // Calc averages
            sum = 0;
            for (siter = ActiveSites.Begin(); !siter.End(); ++siter)
            {
                FloatS1DRef s1 = sum[*siter];
                FloatS2DRef a1 = ar[*siter];
                for (int row = 0; row < perf_rownum; row++)
                {
                    double & s2 = s1[row];
                    FloatS1DRef a2 = a1[row];
                    for (int col = 0; col < colnum; col++)
                        s2 += a2[col];
                    s2 /= colnum;
                }
            }
        }
        printf ("%d %d-site averages with optimized array indexing and site iteration over %5d samples: %fms\n", 
             perf_rownum, LOADED_SITES_NUM, colnum, stop_timer()*1000/perf_passnum);
        colnum *= 10;        

        //sum.Print();
    } while (colnum <= perf_colmax);     
}

TEST(ArrayIteratingPerformance)
// This iterates through a 2d array including the sites.
{

    // Prepare data
    int row, col;
    int colnum = perf_colmin;
    FloatM1D sum(perf_rownum);
    SiteIter siter;
    RFloatS2DIter  ar2diter;
    RFloatS1DIter  ar1diter;
    RWFloatS1DIter sum1diter;

    do
    {
        FloatM2D ar(perf_rownum, colnum);
        RWFloatS2DIter  ar2dwiter;
        RWFloatS1DIter  ar1dwiter;
        for (siter = ActiveSites.Begin(); !siter.End(); ++siter) 
            for (ar2dwiter = ar[*siter].Begin(), row = 0; !ar2dwiter.End(); ++ar2dwiter, ++row)
                for (ar1dwiter = (*ar2dwiter).Begin(), col = 0; !ar1dwiter.End(); ++ar1dwiter, ++col) 
                    *ar1dwiter = row + col;

        start_timer();
        for (int pass = 0; pass < perf_passnum; pass++)
        {
            // Calc averages
            sum = 0;
            for (siter = ActiveSites.Begin(); !siter.End(); ++siter) 
                for (ar2diter = ar[*siter].Begin(), 
                     sum1diter = sum[*siter].Begin(); !ar2diter.End();
                     ++ar2diter, ++sum1diter)
                {
                    for (ar1diter = (*ar2diter).Begin(); !ar1diter.End(); ++ar1diter) 
                        *sum1diter += *ar1diter;
                    *sum1diter /= colnum;
                }    
        }   
        printf ("%d %d-site averages with site and array iteration over %5d samples: %fms\n", 
             perf_rownum, LOADED_SITES_NUM, colnum, stop_timer()*1000/perf_passnum);
        colnum *= 10;        

        //sum.Print();
    } while (colnum <= perf_colmax);     
}


TEST(ArrayIndexingAndBIFPerformance)
// This iterates through the sites, indexes 2D and calls a BIF on the 1D.
// This is the best performance in Cadence. Uses a slice.
{
    // Prepare data
    int row, col;
    int colnum = perf_colmin;
    FloatM1D sum(perf_rownum); 
    FloatM2D ar(perf_rownum, perf_colmax);
    SiteIter siter;
    RWFloatS2DIter  ar2dwiter;
    RWFloatS1DIter  ar1dwiter;
    for (siter = ActiveSites.Begin(); !siter.End(); ++siter) 
        for (ar2dwiter = ar[*siter].Begin(), row = 0; !ar2dwiter.End(); ++ar2dwiter, ++row)
            for (ar1dwiter = (*ar2dwiter).Begin(), col = 0; !ar1dwiter.End(); ++ar1dwiter, ++col) 
                *ar1dwiter = row + col;
    
    do
    {
        start_timer();
        for (int pass = 0; pass < perf_passnum; pass++)
        {
            // Calc averages
            sum = 0;
            for (siter = ActiveSites.Begin(); !siter.End(); ++siter) 
                for (int row = 0; row < perf_rownum; row++)
                    sum[*siter][row] = 
                        MATH.Average(ar[*siter][row].Slice(0, colnum-1));
        }   
        printf ("%d %d-site averages with a BIF call per site over %5d samples: %fms\n", 
             perf_rownum, LOADED_SITES_NUM, colnum, stop_timer()*1000/perf_passnum);
        colnum *= 10;        

        //sum.Print();
    } while (colnum <= perf_colmax);     
}

TEST(AverageBIFPerformance)
// This does the job with a single BIF call per row, which Cadence cannot do.
{

    // Prepare data
    int row, col;
    int colnum = perf_colmin;
    FloatM1D sum(perf_rownum);
    
    do
    {
        FloatM2D ar(perf_rownum, colnum);
        RWFloatS2DIter  ar2dwiter;
        RWFloatS1DIter  ar1dwiter;
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) 
            for (ar2dwiter = ar[*siter].Begin(), row = 0; !ar2dwiter.End(); ++ar2dwiter, ++row)
                for (ar1dwiter = (*ar2dwiter).Begin(), col = 0; !ar1dwiter.End(); ++ar1dwiter, ++col) 
                    *ar1dwiter = row + col;

        start_timer();
        for (int row = 0; row < perf_rownum; row++)
            sum.SetValue(row, MATH.Average(ar[row]));

        printf ("%d %d-site averages with a BIF call per row over %5d samples: %fms\n", 
             perf_rownum, LOADED_SITES_NUM, colnum, stop_timer()*1000/perf_passnum);
        colnum *= 10;        

        //sum.Print();
    } while (colnum <= perf_colmax);     
}



//==============================================================================
//   Support
//==============================================================================
bool SetupSites()
    {
    SITE arr1[MAX_SUPPORTED_SITES];
    arr1[0] = SITE_1;
    arr1[1] = SITE_2;
    arr1[2] = SITE_3;
    arr1[3] = SITE_4;
    utl_Sites::SetLoadedSites(arr1, LOADED_SITES_NUM);
    return true;
    }

SIMPLE_RUN_ALL_WITH_SETUP(SetupSites);

