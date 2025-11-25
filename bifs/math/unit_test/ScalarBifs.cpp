// ****************************** Unison ***************************************
// ScalarBifs.cpp
// Unit test code for Scalar Bifs.
// ****************************** Unison ***************************************

#include <BaseObjSupport.h>
#include <Unison.h>		// global definitions 
#include <math.h>
#include <unit_test/LtxSutMacros.h>

//#define CHECK_UNIMPLEMENTED

// ***************************************************************************** 
#include <sys/time.h>

double ev_GetTime ()
{
    struct timeval value;
    double Ret = 0.0;
    if (gettimeofday(&value, NULL) == 0)  
    {
        Ret = ((double) value.tv_sec + ((double) value.tv_usec * 1e-6));
    }
    return Ret;
}

// ***************************************************************************** 

#define ARRAY_SIZE_1    100
#define ARRAY_SIZE_1_COUNT  10  // ARRAY_SIZE_1 should be the multiple of these 2
#define ARRAY_SIZE_1_RSLT   10
#define ARRAY_SIZE_2    20
#define ARRAY_SIZE_3    10
#define F_VAL       0.0
#define ERROR_LIMIT      1e-11

#define RESULT_EXP_5   148.41315910257660342103710302034
#define RESULT_EXP_4   54.598150033144239078087165136988
#define RESULT_LN_5    1.6094379124341003746007593332262
#define RESULT_LN_4    1.3862943611198906188344642429164
#define RESULT_LOG_5   0.69897000433601880478626110527551
#define RESULT_LOG_4   0.60205999132796239042747778944899

//##############################################################################
//#############  Pow              ##############################################
//##############################################################################

TEST(PowTestS)
{
    // Single value
    
    FloatS val_xs(2.0);
    FloatS val_ys(3.0);
    FloatS answers;

    answers = MATH.Pow(val_xs, val_ys);
    CHECK_CLOSE(8.0, answers, ERROR_LIMIT);

    val_xs = 4.0;
    answers = MATH.Pow(val_xs, val_ys);
    CHECK_CLOSE(64.0, answers, ERROR_LIMIT);

    val_xs = -3.0;
    val_ys = 2.0;
    answers = MATH.Pow(val_xs, val_ys);
    CHECK_CLOSE(9.0, answers, ERROR_LIMIT);
    
    //Error Check
    val_ys = 2.2;
    answers = MATH.Pow(val_xs, val_ys);
    CHECK_CLOSE(0.0, answers, ERROR_LIMIT);
}


TEST(PowTestS1D)
{
    // One dimensional array
    
    FloatS1D answers1d(ARRAY_SIZE_1, 0.0);
    FloatS1D val_xs1d(ARRAY_SIZE_1, 2.0);
    FloatS1D val_ys1d(ARRAY_SIZE_1, 3.0);
    
    answers1d = MATH.Pow(val_xs1d, val_ys1d);
    CHECK_CLOSE (8.0, answers1d, ERROR_LIMIT);

    //Error Check
    val_xs1d = -3.0;
    val_ys1d[2] = 2.2;
    answers1d = MATH.Pow(val_xs1d, val_ys1d);
    CHECK_CLOSE(0.0, answers1d[2], ERROR_LIMIT);
    
    //Error Check
    FloatS1D val_xs1d_err(ARRAY_SIZE_1+5, 2.0);
    answers1d = MATH.Pow(val_xs1d_err, val_ys1d);
    CHECK_CLOSE(0.0, answers1d, ERROR_LIMIT);
    
}


TEST(PowTestS2D)
{
    // Two dimensional array
    
    FloatS2D answers2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 1.0);
    FloatS2D val_xs2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 2.0);
    FloatS2D val_ys2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 3.0);
    
    answers2d = MATH.Pow(val_xs2d, val_ys2d);
    CHECK_CLOSE(8.0, answers2d, ERROR_LIMIT);

    //Error Check
    val_xs2d = -3.0;
    val_ys2d[2][2] = 2.2;
    answers2d = MATH.Pow(val_xs2d, val_ys2d);
    CHECK_CLOSE(0.0, answers2d[2][2], ERROR_LIMIT);
    
    //Error Check
    FloatS2D val_xs2d_err(ARRAY_SIZE_1+5, ARRAY_SIZE_2-1, 2.0);
    answers2d = MATH.Pow(val_xs2d_err, val_ys2d);
    CHECK_CLOSE(0.0, answers2d, ERROR_LIMIT);
}

#ifdef ENABLE_3D
TEST(PowTestS3D)
{
    // Three dimensional array
    
    FloatS3D answers3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.0);
    FloatS3D val_xs3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 2.0);
    FloatS3D val_ys3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 3.0);
    
    answers = MATH.Pow(val_xs3d, val_ys3d);
    CHECK_CLOSE(8.0, answers3d, ERROR_LIMIT);

    //Error Check
    val_xs3d = -3.0;
    val_ys3d[2][2][2] = 2.2;
    answers3d = MATH.Pow(val_xs3d, val_ys3d);
    CHECK_CLOSE(0.0, answers3d[2][2][2], ERROR_LIMIT);
    
    //Error Check
    FloatS3D val_xs3d_err(ARRAY_SIZE_1+5, ARRAY_SIZE_2-1, ARRAY_SIZE_3, 2.0);
    answers3d = MATH.Pow(val_xs3d_err, val_ys3d);
    CHECK_CLOSE(0.0, answers3d, ERROR_LIMIT);
    
}
#endif

TEST(PowTestM)
{
    // Three dimensional array
    // Single multisite value
    
    FloatM val_xm(2.0);
    FloatM val_ym(3.0);
    FloatM answerm;

    answerm = MATH.Pow(val_xm, val_ym);
    CHECK_CLOSE(8.0, answerm, ERROR_LIMIT);

    val_xm = 4.0;
    answerm = MATH.Pow(val_xm, val_ym);
    CHECK_CLOSE(64.0, answerm, ERROR_LIMIT);

    //Error Check
    val_xm = -3.0;
    val_ym[*(ActiveSites.Begin())] = 2.2;
    answerm = MATH.Pow(val_xm, val_ym);
    CHECK_CLOSE(0.0, answerm[*(ActiveSites.Begin())], ERROR_LIMIT);
}
    
TEST(PowTestM1D)
{
    // One dimensional multisite array
    
    FloatM1D answerm1d(ARRAY_SIZE_1, 1.0);
    FloatM1D val_xm1d(ARRAY_SIZE_1, 2.0);
    FloatM1D val_ym1d(ARRAY_SIZE_1, 3.0);
    
    answerm1d = MATH.Pow(val_xm1d, val_ym1d);
    CHECK_CLOSE(8.0, answerm1d, ERROR_LIMIT);

    //Error Check
    val_xm1d = -3.0;
    val_ym1d[*(ActiveSites.Begin())][2] = 2.2;
    answerm1d = MATH.Pow(val_xm1d, val_ym1d);
    CHECK_CLOSE(0.0, answerm1d[*(ActiveSites.Begin())][2], ERROR_LIMIT);
    
    //Error Check
    FloatM1D val_xm1d_err(ARRAY_SIZE_1+5, 2.0);
    answerm1d = MATH.Pow(val_xm1d_err, val_ym1d);
    CHECK_CLOSE(0.0, answerm1d, ERROR_LIMIT);
}
    
TEST(PowTestM2D)
{
    // Two dimensional multisite array
    
    FloatM2D answerm2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 1.0);
    FloatM2D val_xm2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 2.0);
    FloatM2D val_ym2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 3.0);
    
    answerm2d = MATH.Pow(val_xm2d, val_ym2d);
    CHECK_CLOSE(8.0, answerm2d, ERROR_LIMIT);

    //Error Check
    val_xm2d = -3.0;
    val_ym2d[*(ActiveSites.Begin())][2][2] = 2.2;
    answerm2d = MATH.Pow(val_xm2d, val_ym2d);
    CHECK_CLOSE(0.0, answerm2d[*(ActiveSites.Begin())][2][2], ERROR_LIMIT);
    
    //Error Check
    FloatM2D val_xm2d_err(ARRAY_SIZE_1+5, ARRAY_SIZE_2 , 2.0);
    answerm2d = MATH.Pow(val_xm2d_err, val_ym2d);
    CHECK_CLOSE(0.0, answerm2d, ERROR_LIMIT);
}

#ifdef ENABLE_3D    
TEST(PowTestM3D)
{
    // Three dimensional multisite array
    
    FloatM3D answerm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.0);
    FloatM3D val_xm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 2.0);
    FloatM3D val_ym3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 2.0);
    
    answerm3d = MATH.Pow(val_xm3d, val_ym3d);
    CHECK_CLOSE(8.0, answerm3d, ERROR_LIMIT);

    //Error Check
    val_xm3d = -3.0;
    val_ym3d[*(ActiveSites.Begin())][2][2][2] = 2.2;
    answerm3d = MATH.Pow(val_xm3d, val_ym3d);
    CHECK_CLOSE(0.0, answerm3d[*(ActiveSites.Begin())][2][2][2], ERROR_LIMIT);
    
    //Error Check
    FloatM3D val_xm3d_err(ARRAY_SIZE_1+5, ARRAY_SIZE_2, ARRAY_SIZE_3-1, 2.0);
    answerm3d = MATH.Pow(val_xm3d_err, val_ym3d);
    CHECK_CLOSE(0.0, answerm3d, ERROR_LIMIT);
}
#endif

//##############################################################################
//#############  Exp              ##############################################
//##############################################################################

TEST(ExpTestS)
{
    // Single value

    FloatS val_xs(5.0);
    FloatS answers;

    answers = MATH.Exp(val_xs);
    CHECK_CLOSE(RESULT_EXP_5, answers, ERROR_LIMIT);


    val_xs = 4.0;
    answers = MATH.Exp(val_xs);
    CHECK_CLOSE(RESULT_EXP_4, answers, ERROR_LIMIT);

    double val_xd = 5.0;
    double answerd;

    answerd = MATH.Exp(val_xd);
    CHECK_CLOSE(RESULT_EXP_5, answerd, ERROR_LIMIT);


    val_xd = 4.0;
    answerd = MATH.Exp(val_xd);
    CHECK_CLOSE(RESULT_EXP_4, answerd, ERROR_LIMIT);
}

TEST(ExpTestS1D)
{
    // One dimensional array
    
    FloatS1D answers1d(ARRAY_SIZE_1, 0.0);
    FloatS1D val_xs1d(ARRAY_SIZE_1, 5.0);

    answers1d = MATH.Exp(val_xs1d);
    CHECK_CLOSE(RESULT_EXP_5, answers1d, ERROR_LIMIT);
}

TEST(ExpTestS2D)
{
    // Two dimensional array
    
    FloatS2D answers2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 1.0);
    FloatS2D val_xs2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 5.0);

    answers2d = MATH.Exp(val_xs2d);
    CHECK_CLOSE(RESULT_EXP_5, answers2d, ERROR_LIMIT);
}

#ifdef ENABLE_3D
TEST(ExpTestS3D)
{
    // Three dimensional array
    
    FloatS3D answers3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.0);
    FloatS3D val_xs3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 5.0);
    
    answers3d = MATH.Exp(val_xs3d);
    CHECK_CLOSE(RESULT_EXP_5, answers3d, ERROR_LIMIT);
}
#endif

TEST(ExpTestM)
{
    // Single multisite value
    
    FloatM val_xm(5.0);
    FloatM answerm;

    answerm = MATH.Exp(val_xm);
    CHECK_CLOSE(RESULT_EXP_5, answerm, ERROR_LIMIT);        

    val_xm = 4.0;
    answerm = MATH.Exp(val_xm);
    CHECK_CLOSE(RESULT_EXP_4, answerm, ERROR_LIMIT);
}

TEST(ExpTestM1D)
{
    // One dimensional multisite array
    
    FloatM1D answerm1d(ARRAY_SIZE_1, 1.0);
    FloatM1D val_xm1d(ARRAY_SIZE_1, 5.0);
    
    answerm1d = MATH.Exp(val_xm1d);
    CHECK_CLOSE(RESULT_EXP_5, answerm1d, ERROR_LIMIT); 
}

TEST(ExpTestM2D)
{
    // Two dimensional multisite array
    
    FloatM2D answerm2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 1.0);
    FloatM2D val_xm2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 5.0);

    answerm2d = MATH.Exp(val_xm2d);
    CHECK_CLOSE(RESULT_EXP_5, answerm2d, ERROR_LIMIT);
}

#ifdef ENABLE_3D
TEST(ExpTestM3D)
{
    // Three dimensional multisite array
    
    FloatM3D answerm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.0);
    FloatM3D val_xm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 2.0);
    
    answerm3d = MATH.Exp(val_xm3d);
    CHECK_CLOSE(RESULT_EXP_5, answerm3d, ERROR_LIMIT);
}
#endif

//##############################################################################
//#############  Ln              ##############################################
//##############################################################################

TEST(LnTestS)
{
    // Single value

    FloatS val_xs(5.0);
    FloatS answers(0.0);

    answers = MATH.Ln(val_xs);
    CHECK_CLOSE(RESULT_LN_5, answers, ERROR_LIMIT);

    val_xs = 4.0;
    answers = MATH.Ln(val_xs);
    CHECK_CLOSE(RESULT_LN_4, answers, ERROR_LIMIT);

    double val_xd = 5.0;
    double answerd = 0.0;

    answerd = MATH.Ln(val_xd);
    CHECK_CLOSE(RESULT_LN_5, answerd, ERROR_LIMIT);

    val_xd = 4.0;
    answerd = MATH.Ln(val_xd);
    CHECK_CLOSE(RESULT_LN_4, answerd, ERROR_LIMIT);
    
    //Error Check
    val_xs = -4.0;
    answers = MATH.Ln(val_xs);
    CHECK_CLOSE(0.0, answers, ERROR_LIMIT);
}

TEST(LnTestS1D)
{
    // One dimensional array
    
    FloatS1D answers1d(ARRAY_SIZE_1, 0.0);
    FloatS1D val_xs1d(ARRAY_SIZE_1, 5.0);
    
    answers1d = MATH.Ln(val_xs1d);
    CHECK_CLOSE(RESULT_LN_5, answers1d, ERROR_LIMIT);

    //Error Check
    val_xs1d[2] = -4.0;
    answers1d = MATH.Ln(val_xs1d);
    CHECK_CLOSE(0.0, answers1d[2], ERROR_LIMIT);
}

TEST(LnTestS2D)
{
    // Two dimensional array
    
    FloatS2D answers2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 1.0);
    FloatS2D val_xs2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 5.0);
    
    answers2d = MATH.Ln(val_xs2d);
    CHECK_CLOSE(RESULT_LN_5, answers2d, ERROR_LIMIT);
    
    //Error Check
    val_xs2d[2][2] = -4.0;
    answers2d = MATH.Ln(val_xs2d);
    CHECK_CLOSE(0.0, answers2d[2][2], ERROR_LIMIT);
}

#ifdef ENABLE_3D
TEST(LnTestS3D)
{
    // Three dimensional array
    
    FloatS3D answers3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.0);
    FloatS3D val_xs3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 5.0);

    answers3d = MATH.Ln(val_xs3d);
    CHECK_CLOSE(RESULT_LN_5, answers3d, ERROR_LIMIT);
    
    //Error Check
    val_xs3d[2][2][2] = -4.0;
    answers3d = MATH.Ln(val_xs3d);
    CHECK_CLOSE(0.0, answers3d[2][2][2], ERROR_LIMIT);
}
#endif

TEST(LnTestM)
{
    // Single multisite value
    
    FloatM val_xm(5.0);
    FloatM answerm(0.0);

    answerm = MATH.Ln(val_xm);
    CHECK_CLOSE(RESULT_LN_5, answerm, ERROR_LIMIT);    

    val_xm = 4.0;
    answerm = MATH.Ln(val_xm);
    CHECK_CLOSE(RESULT_LN_4, answerm, ERROR_LIMIT);        

    //Error Check
    val_xm[*(ActiveSites.Begin())] = -4.0;
    answerm = MATH.Ln(val_xm);
    CHECK_CLOSE(0.0, answerm[*(ActiveSites.Begin())], ERROR_LIMIT);
}

TEST(LnTestM1D)
{
    // One dimensional multisite array
    
    FloatM1D answerm1d(ARRAY_SIZE_1, 1.0);
    FloatM1D val_xm1d(ARRAY_SIZE_1, 5.0);

    answerm1d = MATH.Ln(val_xm1d);
    CHECK_CLOSE(RESULT_LN_5, answerm1d, ERROR_LIMIT);    

    //Error Check
    val_xm1d[*(ActiveSites.Begin())][2] = -4.0;
    answerm1d = MATH.Ln(val_xm1d);
    CHECK_CLOSE(0.0, answerm1d[*(ActiveSites.Begin())][2], ERROR_LIMIT);
}

TEST(LnTestM2D)
{
    // Two dimensional multisite array
    
    FloatM2D answerm2d(ARRAY_SIZE_1, ARRAY_SIZE_2, 1.0);
    FloatM2D val_xm2d(ARRAY_SIZE_1, ARRAY_SIZE_2, 5.0);

    answerm2d = MATH.Ln(val_xm2d);
    CHECK_CLOSE(RESULT_LN_5, answerm2d, ERROR_LIMIT);    
    
    //Error Check
    val_xm2d[*(ActiveSites.Begin())][2][2] = -4.0;
    answerm2d = MATH.Ln(val_xm2d);
    CHECK_CLOSE(0.0, answerm2d[*(ActiveSites.Begin())][2][2], ERROR_LIMIT);
}

#ifdef ENABLE_3D
TEST(LnTestM3D)
{
    // Three dimensional multisite array
    
    FloatM3D answerm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.0);
    FloatM3D val_xm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 5.0);
    
    answerm3d = MATH.Ln(val_xm3d);
    CHECK_CLOSE(RESULT_LN_5, answerm2d, ERROR_LIMIT);    

    //Error Check
    val_xm3d[*(ActiveSites.Begin())][2][2][2] = -4.0;
    answerm3d = MATH.Ln(val_xm3d);
    CHECK_CLOSE(0.0, answerm3d[*(ActiveSites.Begin())][2][2][2], ERROR_LIMIT);
}
#endif

//##############################################################################
//#############  Log              ##############################################
//##############################################################################

TEST(LogTestS)
{
    // Single value

    FloatS val_xs(5.0);
    FloatS answers(0.0);

    answers = MATH.Log(val_xs);
    CHECK_CLOSE(RESULT_LOG_5, answers, ERROR_LIMIT);    

    val_xs = 4.0;
    answers = MATH.Log(val_xs);
    CHECK_CLOSE(RESULT_LOG_4, answers, ERROR_LIMIT);    
    
    //Error Check
    val_xs = -5.5;
    answers = MATH.Log(val_xs);
    CHECK_CLOSE(0.0, answers, ERROR_LIMIT);

    double val_xd = 5.0;
    double answerd = 0.0;

    answerd = MATH.Log(val_xd);
    CHECK_CLOSE(RESULT_LOG_5, answerd, ERROR_LIMIT);

    val_xd = 4.0;
    answerd = MATH.Log(val_xd);
    CHECK_CLOSE(RESULT_LOG_4, answerd, ERROR_LIMIT);
}

TEST(LogTestS1D)
{
    // One dimensional array
    
    FloatS1D answers1d(ARRAY_SIZE_1, 0.0);
    FloatS1D val_xs1d(ARRAY_SIZE_1, 5.0);

    answers1d = MATH.Log(val_xs1d);
    CHECK_CLOSE(RESULT_LOG_5, answers1d, ERROR_LIMIT);    
    
    //Error Check
    val_xs1d[2] = -5.5;
    answers1d = MATH.Log(val_xs1d);
    CHECK_CLOSE(0.0, answers1d[2], ERROR_LIMIT);
}

TEST(LogTestS2D)
{
    // Two dimensional array
    
    FloatS2D answers2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 1.0);
    FloatS2D val_xs2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 5.0);

    answers2d = MATH.Log(val_xs2d);
    CHECK_CLOSE(RESULT_LOG_5, answers2d, ERROR_LIMIT);

    //Error Check
    val_xs2d[2][2] = -5.5;
    answers2d = MATH.Log(val_xs2d);
    CHECK_CLOSE(0.0, answers2d[2][2], ERROR_LIMIT);
}

#ifdef ENABLE_3D
TEST(LogTestS3D)
{
    // Three dimensional array
    
    FloatS3D answers3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.0);
    FloatS3D val_xs3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 5.0);

    answers3d = MATH.Log(val_xs3d);
    CHECK_CLOSE(RESULT_LOG_5, answers3d, ERROR_LIMIT);
        
    //Error Check
    val_xs3d[2][2][2] = -5.5;
    answers3d = MATH.Log(val_xs3d);
    CHECK_CLOSE(0.0, answers3d[2][2][2], ERROR_LIMIT);
}
#endif

TEST(LogTestM)
{
    // Single multisite value
    
    FloatM val_xm(5.0);
    FloatM answerm(0.0);

    answerm = MATH.Log(val_xm);
    CHECK_CLOSE(RESULT_LOG_5, answerm, ERROR_LIMIT);    

    val_xm = 4.0;
    answerm = MATH.Log(val_xm);
    CHECK_CLOSE(RESULT_LOG_4, answerm, ERROR_LIMIT);    
        
    //Error Check
    val_xm[*(ActiveSites.Begin())] = -5.5;
    answerm = MATH.Log(val_xm);
    CHECK_CLOSE(0.0, answerm[*(ActiveSites.Begin())], ERROR_LIMIT);
}

TEST(LogTestM1D)
{
    // One dimensional multisite array
    
    FloatM1D answerm1d(ARRAY_SIZE_1, 1.0);
    FloatM1D val_xm1d(ARRAY_SIZE_1, 5.0);
    
    answerm1d = MATH.Log(val_xm1d);
    CHECK_CLOSE(RESULT_LOG_5, answerm1d, ERROR_LIMIT);        

    //Error Check
    val_xm1d[*(ActiveSites.Begin())][2] = -5.5;
    answerm1d = MATH.Log(val_xm1d);
    CHECK_CLOSE(0.0, answerm1d[*(ActiveSites.Begin())][2], ERROR_LIMIT);
}

TEST(LogTestM2D)
{
    // Two dimensional multisite array
    
    FloatM2D answerm2d(ARRAY_SIZE_1, ARRAY_SIZE_2, 1.0);
    FloatM2D val_xm2d(ARRAY_SIZE_1, ARRAY_SIZE_2, 5.0);
    
    answerm2d = MATH.Log(val_xm2d);
    CHECK_CLOSE(RESULT_LOG_5, answerm2d, ERROR_LIMIT);
    
    //Error Check
    val_xm2d[*(ActiveSites.Begin())][2][2] = -5.5;
    answerm2d = MATH.Log(val_xm2d);
    CHECK_CLOSE(0.0, answerm2d[*(ActiveSites.Begin())][2][2], ERROR_LIMIT);
}

#ifdef ENABLE_3D
TEST(LogTestM3D)
{
    // Three dimensional multisite array
    
    FloatM3D answerm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.0);
    FloatM3D val_xm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 5.0);

    answerm3d = MATH.Log(val_xm3d);
    CHECK_CLOSE(RESULT_LOG_5, answerm3d, ERROR_LIMIT);
    
    //Error Check
    val_xm3d[*(ActiveSites.Begin())][2][2][2] = -5.5;
    answerm3d = MATH.Log(val_xm3d);
    CHECK_CLOSE(0.0, answerm3d[*(ActiveSites.Begin())][2][2][2], ERROR_LIMIT);
}
#endif

//##############################################################################
//#############  Sqrt              ##############################################
//##############################################################################

TEST(SqrtTestS)
{
    // Single value

    FloatS val_xs(25.0);
    FloatS answers(0.0);

    answers = MATH.Sqrt(val_xs);
    CHECK_CLOSE(5.0, answers, ERROR_LIMIT);

    val_xs = 64.0;
    answers = MATH.Sqrt(val_xs);
    CHECK_CLOSE(8.0, answers, ERROR_LIMIT);
    
    //Error Check
    val_xs = -6.6;
    answers = MATH.Sqrt(val_xs);
    CHECK_CLOSE(0.0, answers, ERROR_LIMIT);

    double val_xd = 25.0;
    double answerd = 0.0;

    answerd = MATH.Sqrt(val_xd);
    CHECK_CLOSE(5.0, answerd, ERROR_LIMIT);

    val_xd = 64.0;
    answerd = MATH.Sqrt(val_xd);
    CHECK_CLOSE(8.0, answerd, ERROR_LIMIT);
}

TEST(SqrtTestS1D)
{
    // One dimensional array
    
    FloatS1D answers1d(ARRAY_SIZE_1, 0.0);
    FloatS1D val_xs1d(ARRAY_SIZE_1, 25.0);
    
    answers1d = MATH.Sqrt(val_xs1d);
    CHECK_CLOSE(5.0, answers1d, ERROR_LIMIT);

    //Error Check
    val_xs1d[2] = -6.6;
    answers1d = MATH.Sqrt(val_xs1d);
    CHECK_CLOSE(0.0, answers1d[2], ERROR_LIMIT);
}

TEST(SqrtTestS2D)
{
    // Two dimensional array
    
    FloatS2D answers2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 1.0);
    FloatS2D val_xs2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 25.0);
    
    answers2d = MATH.Sqrt(val_xs2d);
    CHECK_CLOSE(5.0, answers2d, ERROR_LIMIT);

    //Error Check
    val_xs2d[2][2] = -6.6;
    answers2d = MATH.Sqrt(val_xs2d);
    CHECK_CLOSE(0.0, answers2d[2][2], ERROR_LIMIT);
}

#ifdef ENABLE_3D
TEST(SqrtTestS3D)
{
    // Three dimensional array
    
    FloatS3D answers3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.0);
    FloatS3D val_xs3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 25.0);
    
    answers3d = MATH.Sqrt(val_xs3d);
    CHECK_CLOSE(5.0, answers3d, ERROR_LIMIT);

    //Error Check
    val_xs3d[2][2][2] = -6.6;
    answers3d = MATH.Sqrt(val_xs3d);
    CHECK_CLOSE(0.0, answers3d[2][2][2], ERROR_LIMIT);
}
#endif

TEST(SqrtTestM)
{
    // Single multisite value
    
    FloatM val_xm(25.0);
    FloatM answerm(0.0);

    answerm = MATH.Sqrt(val_xm);
    CHECK_CLOSE(5.0, answerm, ERROR_LIMIT);

    val_xm = 64.0;
    answerm = MATH.Sqrt(val_xm);
    CHECK_CLOSE(8.0, answerm, ERROR_LIMIT);
    
    //Error Check
    val_xm[*(ActiveSites.Begin())] = -6.6;
    answerm = MATH.Sqrt(val_xm);
    CHECK_CLOSE(0.0, answerm[*(ActiveSites.Begin())], ERROR_LIMIT);
}

TEST(SqrtTestM1D)
{
    // One dimensional multisite array
    
    FloatM1D answerm1d(ARRAY_SIZE_1, 1.0);
    FloatM1D val_xm1d(ARRAY_SIZE_1, 25.0);
    
    answerm1d = MATH.Sqrt(val_xm1d);
    CHECK_CLOSE(5.0, answerm1d, ERROR_LIMIT);

    //Error Check
    val_xm1d[*(ActiveSites.Begin())][2] = -6.6;
    answerm1d = MATH.Sqrt(val_xm1d);
    CHECK_CLOSE(0.0, answerm1d[*(ActiveSites.Begin())][2], ERROR_LIMIT);
}

TEST(SqrtTestM2D)
{
    // Two dimensional multisite array
    
    FloatM2D answerm2d(ARRAY_SIZE_1, ARRAY_SIZE_2, 1.0);
    FloatM2D val_xm2d(ARRAY_SIZE_1, ARRAY_SIZE_2, 25.0);
    
    answerm2d = MATH.Sqrt(val_xm2d);
    CHECK_CLOSE(5.0, answerm2d, ERROR_LIMIT);

    //Error Check
    val_xm2d[*(ActiveSites.Begin())][2][2] = -6.6;
    answerm2d = MATH.Sqrt(val_xm2d);
    CHECK_CLOSE(0.0, answerm2d[*(ActiveSites.Begin())][2][2], ERROR_LIMIT);
}

#ifdef ENABLE_3D
TEST(SqrtTestM3D)
{
    // Three dimensional multisite array
    
    FloatM3D answerm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.0);
    FloatM3D val_xm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 25.0);
    
    answerm3d = MATH.Sqrt(val_xm3d);
    CHECK_CLOSE(5.0, answerm3d, ERROR_LIMIT);

    //Error Check
    val_xm3d[*(ActiveSites.Begin())][2][2][2] = -6.6;
    answerm3d = MATH.Sqrt(val_xm3d);
    CHECK_CLOSE(0.0, answerm3d[*(ActiveSites.Begin())][2][2][2], ERROR_LIMIT);
}
#endif

//##############################################################################
//#############  Abs              ##############################################
//##############################################################################

TEST(AbsTestIntS)
{
    // Single value
    
    IntS val_xs(-25);
    IntS answers(0);

    answers = MATH.Abs(val_xs);
    CHECK_EQUAL(25, answers);

    val_xs = 64;
    answers = MATH.Abs(val_xs);
    CHECK_EQUAL(64, answers);

    int val_xi  = -64;
    int answersi;
    answersi = MATH.Abs(val_xi);
    CHECK_EQUAL(64, answersi);

    answers = MATH.Abs(val_xi);
    CHECK_EQUAL(64, answers);

    answersi = MATH.Abs(val_xs);
    CHECK_EQUAL(64, answersi);
}

TEST(AbsTestIntS1D)
{
    // One dimensional array
    
    IntS1D answers1d(ARRAY_SIZE_1, 0);
    IntS1D val_xs1d(ARRAY_SIZE_1, -25);
    
    answers1d = MATH.Abs(val_xs1d);
    CHECK_EQUAL(25, answers1d);
}

TEST(AbsTestIntS2D)
{
    // Two dimensional array
    
    IntS2D answers2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 1);
    IntS2D val_xs2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , -25);
    
    answers2d = MATH.Abs(val_xs2d);
    CHECK_EQUAL(25, answers2d);
}

#ifdef ENABLE_3D
TEST(AbsTestIntS3D)
{
    // Three dimensional array
    
    IntS3D answers3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1);
    IntS3D val_xs3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, -25);
    
    answers = MATH.Abs(val_xs3d);
    CHECK_EQUAL(25, answers3d);
}
#endif

TEST(AbsTestIntM)
{
    // Single multisite value
    
    IntM val_xm(-25);
    IntM answerm(0);

    answerm = MATH.Abs(val_xm);
    CHECK_EQUAL(25, answerm);

    val_xm = 64;
    answerm = MATH.Abs(val_xm);
    CHECK_EQUAL(64, answerm);

    int val_xi = -25;
    answerm = MATH.Abs(val_xi);
    CHECK_EQUAL(25, answerm);
}

TEST(AbsTestIntM1D)
{
    // One dimensional multisite array
    
    IntM1D answerm1d(ARRAY_SIZE_1, 1);
    IntM1D val_xm1d(ARRAY_SIZE_1, -25);
    
    answerm1d = MATH.Abs(val_xm1d);
    CHECK_EQUAL(25, answerm1d);

    IntS answerxi  = MATH.Abs(val_xm1d[SITE_1][0]);
    CHECK_EQUAL(25, answerxi);
}

TEST(AbsTestIntM2D)
{
    // Two dimensional multisite array
    
    IntM2D answerm2d(ARRAY_SIZE_1, ARRAY_SIZE_2, 1);
    IntM2D val_xm2d(ARRAY_SIZE_1, ARRAY_SIZE_2, -25);
    
    answerm2d = MATH.Abs(val_xm2d);
    CHECK_EQUAL(25, answerm2d);
}

#ifdef ENABLE_3D
TEST(AbsTestIntM3D)
{
    // Three dimensional multisite array
    
    IntM3D answerm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1);
    IntM3D val_xm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, -25);
    
    answerm3d = MATH.Abs(val_xm3d);
    CHECK_EQUAL(25, answerm3d);
}
#endif

TEST(AbsTestFloatS)
{
    // Single value
    
    FloatS val_xs(-25.3);
    FloatS answers(0.0);

    answers = MATH.Abs(val_xs);
    CHECK_CLOSE(25.3, answers, ERROR_LIMIT);

    val_xs = 64.4;
    answers = MATH.Abs(val_xs);
    CHECK_CLOSE(64.4, answers, ERROR_LIMIT);

    double val_xd = -64.4;
    double answersd;
    answersd = MATH.Abs(val_xd);
    CHECK_CLOSE(64.4, answersd, ERROR_LIMIT);
    answers = MATH.Abs(val_xd);
    CHECK_CLOSE(64.4, answers, ERROR_LIMIT);
}

TEST(AbsTestFloatS1D)
{
    // One dimensional array
    
    FloatS1D answers1d(ARRAY_SIZE_1, 0.0);
    FloatS1D val_xs1d(ARRAY_SIZE_1, -25.3);
    
    answers1d = MATH.Abs(val_xs1d);
    CHECK_CLOSE(25.3, answers1d, ERROR_LIMIT);

    FloatS answerd = MATH.Abs(val_xs1d[0]);
    CHECK_CLOSE(25.3, answerd, ERROR_LIMIT);
}

TEST(AbsTestFloatS2D)
{
    // Two dimensional array
    
    FloatS2D answers2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 1.0);
    FloatS2D val_xs2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , -25.3);
    
    answers2d = MATH.Abs(val_xs2d);
    CHECK_CLOSE(25.3, answers2d, ERROR_LIMIT);
}

#ifdef ENABLE_3D
TEST(AbsTestFloatS3D)
{
    // Three dimensional array
    
    FloatS3D answers3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.0);
    FloatS3D val_xs3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, -25.3);
    
    answers = MATH.Abs(val_xs3d);
    CHECK_CLOSE(25.3, answers3d, ERROR_LIMIT);
}
#endif

TEST(AbsTestFloatM)
{
    // Single multisite value
    
    FloatM val_xm(-25.3);
    FloatM answerm(0.0);

    answerm = MATH.Abs(val_xm);
    CHECK_CLOSE(25.3, answerm, ERROR_LIMIT);

    val_xm = 64.4;
    answerm = MATH.Abs(val_xm);
    CHECK_CLOSE(64.4, answerm, ERROR_LIMIT);
}

TEST(AbsTestFloatM1D)
{
    // One dimensional multisite array
    
    FloatM1D answerm1d(ARRAY_SIZE_1, 1.0);
    FloatM1D val_xm1d(ARRAY_SIZE_1, -25.3);
    
    answerm1d = MATH.Abs(val_xm1d);
    CHECK_CLOSE(25.3, answerm1d, ERROR_LIMIT);

    FloatS answerxd  = MATH.Abs(val_xm1d[SITE_1][0]);
    CHECK_CLOSE(25.3, answerxd,ERROR_LIMIT);
}

TEST(AbsTestFloatM2D)
{
    // Two dimensional multisite array
    
    FloatM2D answerm2d(ARRAY_SIZE_1, ARRAY_SIZE_2, 1.0);
    FloatM2D val_xm2d(ARRAY_SIZE_1, ARRAY_SIZE_2, -25.3);
    
    answerm2d = MATH.Abs(val_xm2d);
    CHECK_CLOSE(25.3, answerm2d, ERROR_LIMIT);
}
    
#ifdef ENABLE_3D
TEST(AbsTestFloatM3D)
{
    // Three dimensional multisite array
    
    FloatM3D answerm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.0);
    FloatM3D val_xm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, -25.3);
    
    answerm3d = MATH.Abs(val_xm3d);
    CHECK_CLOSE(25.3, answerm3d, ERROR_LIMIT);
}
#endif

//##############################################################################
//#############  Sign              ##############################################
//##############################################################################

TEST(SignTestIntS)
{
    // Single value

    IntS val_xs(-25);
    IntS answers(5);

    answers = MATH.Sign(val_xs);
    CHECK_EQUAL(-1, answers);

    val_xs = 64;
    answers = MATH.Sign(val_xs);
    CHECK_EQUAL(1, answers);

    int val_xi = -25;
    int answeri = 5;

    answeri = MATH.Sign(val_xi);
    CHECK_EQUAL(-1, answeri);

    val_xi = 64;
    answeri = MATH.Sign(val_xi);
    CHECK_EQUAL(1, answeri);
}

TEST(SignTestIntS1D)
{
    // One dimensional array
    IntS1D answers1d(ARRAY_SIZE_1, 50);
    IntS1D val_xs1d(ARRAY_SIZE_1, 3);
    
    answers1d = MATH.Sign(val_xs1d);
    CHECK_EQUAL(1, answers1d);
}

TEST(SignTestIntS2D)
{
    // Two dimensional array
    
    IntS2D answers2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 5);
    IntS2D val_xs2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 0);
    
    answers2d = MATH.Sign(val_xs2d);
    CHECK_EQUAL(0, answers2d);
}
    
#ifdef ENABLE_3D
TEST(SignTestIntS3D)
{
    // Three dimensional array
    
    IntS3D answers3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1);
    IntS3D val_xs3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, -25);
    
    answers = MATH.Sign(val_xs3d);
    CHECK_EQUAL(-1, answers3d);
}
#endif

TEST(SignTestIntM)
{
    // Single multisite value
    
    IntM val_xm(-25);
    IntM answerm(0);

    answerm = MATH.Sign(val_xm);
    CHECK_EQUAL(-1, answerm);

    val_xm = 64;
    answerm = MATH.Sign(val_xm);
    CHECK_EQUAL(1, answerm);
}

TEST(SignTestIntM1D)
{
    // One dimensional multisite array
    
    IntM1D answerm1d(ARRAY_SIZE_1, 1);
    IntM1D val_xm1d(ARRAY_SIZE_1, -25);
    
    answerm1d = MATH.Sign(val_xm1d);
    CHECK_EQUAL(-1, answerm1d);
}

TEST(SignTestIntM2D)
{
    // Two dimensional multisite array
    
    IntM2D answerm2d(ARRAY_SIZE_1, ARRAY_SIZE_2, 1);
    IntM2D val_xm2d(ARRAY_SIZE_1, ARRAY_SIZE_2, -25);
    
    answerm2d = MATH.Sign(val_xm2d);
    CHECK_EQUAL(-1, answerm2d);
}
    
#ifdef ENABLE_3D
TEST(SignTestIntM3D)
{
    // Three dimensional multisite array
    
    IntM3D answerm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1);
    IntM3D val_xm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, -25);
    
    answerm3d = MATH.Sign(val_xm3d);
    CHECK_EQUAL(-1, answerm3d);
}
#endif

TEST(SignTestFloatS)
{
    // Single value

    FloatS val_xs(-25.0);
    FloatS answers(5.0);

    answers = MATH.Sign(val_xs);
    CHECK_CLOSE(-1.0, answers, ERROR_LIMIT);

    val_xs = 64.0;
    answers = MATH.Sign(val_xs);
    CHECK_CLOSE(1.0, answers, ERROR_LIMIT);

    double val_xd = -25.0;
    double answerd = 5.0;

    answerd = MATH.Sign(val_xd);
    CHECK_CLOSE(-1.0, answerd, ERROR_LIMIT);

    val_xd = 64.0;
    answerd = MATH.Sign(val_xd);
    CHECK_CLOSE(1.0, answerd, ERROR_LIMIT);
}

TEST(SignTestFloatS1D)
{
    // One dimensional array
    FloatS1D answers1d(ARRAY_SIZE_1, 50.0);
    FloatS1D val_xs1d(ARRAY_SIZE_1, 3.0);
    
    answers1d = MATH.Sign(val_xs1d);
    CHECK_CLOSE(1.0, answers1d, ERROR_LIMIT);
}

TEST(SignTestFloatS2D)
{
    // Two dimensional array
    
    FloatS2D answers2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 5.0);
    FloatS2D val_xs2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 0.0);
    
    answers2d = MATH.Sign(val_xs2d);
    CHECK_CLOSE(0.0, answers2d, ERROR_LIMIT);
}
    
#ifdef ENABLE_3D
TEST(SignTestFloatS3D)
{
    // Three dimensional array
    
    FloatS3D answers3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.0);
    FloatS3D val_xs3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, -25.0);
    
    answers = MATH.Sign(val_xs3d);
    CHECK_CLOSE(-1.0, answers3d, ERROR_LIMIT);
}
#endif

TEST(SignTestFloatM)
{
    // Single multisite value
    
    FloatM val_xm(-25.0);
    FloatM answerm(0.0);

    answerm = MATH.Sign(val_xm);
    CHECK_CLOSE(-1.0, answerm, ERROR_LIMIT);

    val_xm = 64.0;
    answerm = MATH.Sign(val_xm);
    CHECK_CLOSE(1.0, answerm, ERROR_LIMIT);
}

TEST(SignTestFloatM1D)
{
    // One dimensional multisite array
    
    FloatM1D answerm1d(ARRAY_SIZE_1, 1.0);
    FloatM1D val_xm1d(ARRAY_SIZE_1, -25.0);
    
    answerm1d = MATH.Sign(val_xm1d);
    CHECK_CLOSE(-1.0, answerm1d, ERROR_LIMIT);
}

TEST(SignTestFloatM2D)
{
    // Two dimensional multisite array
    
    FloatM2D answerm2d(ARRAY_SIZE_1, ARRAY_SIZE_2, 1.0);
    FloatM2D val_xm2d(ARRAY_SIZE_1, ARRAY_SIZE_2, -25.0);
    
    answerm2d = MATH.Sign(val_xm2d);
    CHECK_CLOSE(-1.0, answerm2d, ERROR_LIMIT);
}

#ifdef ENABLE_3D
TEST(SignTestFloatM3D)
{
    // Three dimensional multisite array
    
    FloatM3D answerm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.0);
    FloatM3D val_xm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, -25.0);
    
    answerm3d = MATH.Sign(val_xm3d);
    CHECK_CLOSE(-1.0, answerm3d, ERROR_LIMIT);
}
#endif

//##############################################################################
//#############  Round              ##############################################
//##############################################################################

TEST(RoundTestS)
{
    // Single value

    FloatS val_xs(-25.2);
    FloatS answers(0.0);

    answers = MATH.Round(val_xs);
    CHECK_CLOSE(-25.0, answers, ERROR_LIMIT);

    val_xs = -25.7;
    answers = MATH.Round(val_xs);
    CHECK_CLOSE(-26.0, answers, ERROR_LIMIT);
    
    val_xs = -24.5;
    answers = MATH.Round(val_xs);
    CHECK_CLOSE(-24.0, answers, ERROR_LIMIT);

    double val_xd = -25.2;
    double answerd = 0.0;

    answerd = MATH.Round(val_xd);
    CHECK_CLOSE(-25.0, answerd, ERROR_LIMIT);

    val_xd = -25.7;
    answerd = MATH.Round(val_xd);
    CHECK_CLOSE(-26.0, answerd, ERROR_LIMIT);

    val_xd = -24.5;
    answerd = MATH.Round(val_xd);
    CHECK_CLOSE(-24.0, answerd, ERROR_LIMIT);
}

TEST(RoundTestS1D)
{
    // One dimensional array
    
    FloatS1D answers1d(ARRAY_SIZE_1, 0.0);
    FloatS1D val_xs1d(ARRAY_SIZE_1, -25.5);
    
    answers1d = MATH.Round(val_xs1d);
    CHECK_CLOSE(-26.0, answers1d, ERROR_LIMIT);
}

TEST(RoundTestS2D)
{
    // Two dimensional array
    
    FloatS2D answers2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 1.0);
    FloatS2D val_xs2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 25.5);
    
    answers2d = MATH.Round(val_xs2d);
    CHECK_CLOSE(26.0, answers2d, ERROR_LIMIT);
}

#ifdef ENABLE_3D
TEST(RoundTestS3D)
{
    // Three dimensional array
    
    FloatS3D answers3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.0);
    FloatS3D val_xs3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 24.5);
    
    answers = MATH.Round(val_xs3d);
    CHECK_CLOSE(24.0, answers3d, ERROR_LIMIT);
}
#endif

TEST(RoundTestM)
{
    // Single multisite value
    
    FloatM val_xm(-25.5);
    FloatM answerm(0.0);

    answerm = MATH.Round(val_xm);
    CHECK_CLOSE(-26.0, answerm, ERROR_LIMIT);

    val_xm = -25.2;
    answerm = MATH.Round(val_xm);
    CHECK_CLOSE(-25.0, answerm, ERROR_LIMIT);

    val_xm = -25.7;
    answerm = MATH.Round(val_xm);
    CHECK_CLOSE(-26.0, answerm, ERROR_LIMIT);

    val_xm = 25.2;
    answerm = MATH.Round(val_xm);
    CHECK_CLOSE(25.0, answerm, ERROR_LIMIT);
    
    val_xm = 25.5;
    answerm = MATH.Round(val_xm);
    CHECK_CLOSE(26.0, answerm, ERROR_LIMIT);

    val_xm = 24.5;
    answerm = MATH.Round(val_xm);
    CHECK_CLOSE(24.0, answerm, ERROR_LIMIT);

    val_xm = 25.7;
    answerm = MATH.Round(val_xm);
    CHECK_CLOSE(26.0, answerm, ERROR_LIMIT);
}

TEST(RoundTestM1D)
{
    // One dimensional multisite array
    
    FloatM1D answerm1d(ARRAY_SIZE_1, 1.0);
    FloatM1D val_xm1d(ARRAY_SIZE_1, -25.5);
    
    answerm1d = MATH.Round(val_xm1d);
    CHECK_CLOSE(-26.0, answerm1d, ERROR_LIMIT);
}

TEST(RoundTestM2D)
{
    // Two dimensional multisite array
    
    FloatM2D answerm2d(ARRAY_SIZE_1, ARRAY_SIZE_2, 1.0);
    FloatM2D val_xm2d(ARRAY_SIZE_1, ARRAY_SIZE_2, -25.2);
    
    answerm2d = MATH.Round(val_xm2d);
    CHECK_CLOSE(-25.0, answerm2d, ERROR_LIMIT);
}

#ifdef ENABLE_3D
TEST(RoundTestM3D)
{
    // Three dimensional multisite array
    
    FloatM3D answerm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.0);
    FloatM3D val_xm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, -25.7);
    
    answerm3d = MATH.Round(val_xm3d);
    CHECK_CLOSE(-26.0, answerm3d, ERROR_LIMIT);
}
#endif

//##############################################################################
//#############  LegacyRound      ##############################################
//##############################################################################

TEST(LegacyRoundTestS)
{
    // Single value

    FloatS val_xs(-25.2);
    FloatS answers(-25.0);

    answers = MATH.LegacyRound(val_xs);
    CHECK_CLOSE(-25.0, answers, ERROR_LIMIT);

    val_xs = -25.7;
    answers = MATH.LegacyRound(val_xs);
    CHECK_CLOSE(-26.0, answers, ERROR_LIMIT);
    
    val_xs = -24.5;
    answers = MATH.LegacyRound(val_xs);
    CHECK_CLOSE(-25.0, answers, ERROR_LIMIT);

    double val_xd = -25.2;
    double answerd = -25.0;

    answerd = MATH.LegacyRound(val_xd);
    CHECK_CLOSE(-25.0, answerd, ERROR_LIMIT);

    val_xd = -25.7;
    answerd = MATH.LegacyRound(val_xd);
    CHECK_CLOSE(-26.0, answerd, ERROR_LIMIT);

    val_xd = -24.5;
    answerd = MATH.LegacyRound(val_xd);
    CHECK_CLOSE(-25.0, answerd, ERROR_LIMIT);
}

TEST(LegacyRoundTestS1D)
{
    // One dimensional array
    
    FloatS1D answers1d(ARRAY_SIZE_1, 0.0);
    FloatS1D val_xs1d(ARRAY_SIZE_1, -25.5);
    
    answers1d = MATH.LegacyRound(val_xs1d);
    CHECK_CLOSE(-26.0, answers1d, ERROR_LIMIT);
}

TEST(LegacyRoundTestS2D)
{
    // Two dimensional array
    
    FloatS2D answers2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 1.0);
    FloatS2D val_xs2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 25.5);
    
    answers2d = MATH.LegacyRound(val_xs2d);
    CHECK_CLOSE(26.0, answers2d, ERROR_LIMIT);
}

#ifdef ENABLE_3D
TEST(LegacyRoundTestS3D)
{
    // Three dimensional array
    
    FloatS3D answers3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.0);
    FloatS3D val_xs3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 24.5);
    
    answers = MATH.LegacyRound(val_xs3d);
    CHECK_CLOSE(24.0, answers3d, ERROR_LIMIT);
}
#endif

TEST(LegacyRoundTestM)
{
    // Single multisite value
    
    FloatM val_xm(-25.5);
    FloatM answerm(0.0);

    answerm = MATH.LegacyRound(val_xm);
    CHECK_CLOSE(-26.0, answerm, ERROR_LIMIT);

    val_xm = -25.2;
    answerm = MATH.LegacyRound(val_xm);
    CHECK_CLOSE(-25.0, answerm, ERROR_LIMIT);

    val_xm = -25.7;
    answerm = MATH.LegacyRound(val_xm);
    CHECK_CLOSE(-26.0, answerm, ERROR_LIMIT);

    val_xm = 25.2;
    answerm = MATH.LegacyRound(val_xm);
    CHECK_CLOSE(25.0, answerm, ERROR_LIMIT);
    
    val_xm = 25.5;
    answerm = MATH.LegacyRound(val_xm);
    CHECK_CLOSE(26.0, answerm, ERROR_LIMIT);

    val_xm = 24.5;
    answerm = MATH.LegacyRound(val_xm);
    CHECK_CLOSE(25.0, answerm, ERROR_LIMIT);

    val_xm = 25.7;
    answerm = MATH.LegacyRound(val_xm);
    CHECK_CLOSE(26.0, answerm, ERROR_LIMIT);
}

TEST(LegacyRoundTestM1D)
{
    // One dimensional multisite array
    
    FloatM1D answerm1d(ARRAY_SIZE_1, 1.0);
    FloatM1D val_xm1d(ARRAY_SIZE_1, -25.5);
    
    answerm1d = MATH.LegacyRound(val_xm1d);
    CHECK_CLOSE(-26.0, answerm1d, ERROR_LIMIT);
}

TEST(LegacyRoundTestM2D)
{
    // Two dimensional multisite array
    
    FloatM2D answerm2d(ARRAY_SIZE_1, ARRAY_SIZE_2, 1.0);
    FloatM2D val_xm2d(ARRAY_SIZE_1, ARRAY_SIZE_2, -25.2);
    
    answerm2d = MATH.LegacyRound(val_xm2d);
    CHECK_CLOSE(-25.0, answerm2d, ERROR_LIMIT);
}

#ifdef ENABLE_3D
TEST(LegacyRoundTestM3D)
{
    // Three dimensional multisite array
    
    FloatM3D answerm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.0);
    FloatM3D val_xm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, -25.7);
    
    answerm3d = MATH.LegacyRound(val_xm3d);
    CHECK_CLOSE(-26.0, answerm3d, ERROR_LIMIT);
}
#endif

//##############################################################################
//#############  Truncate         ##############################################
//##############################################################################

TEST(TruncateTestS)
{
    // Single value

    FloatS val_xs(25.4);
    FloatS answers(0.0);

    answers = MATH.Truncate(val_xs);
    CHECK_CLOSE(25.0, answers, ERROR_LIMIT);

    val_xs = -64.6;
    answers = MATH.Truncate(val_xs);
    CHECK_CLOSE(-64.0, answers, ERROR_LIMIT);

    double val_xd = 25.4;
    double answerd = 0.0;

    answerd = MATH.Truncate(val_xd);
    CHECK_CLOSE(25.0, answerd, ERROR_LIMIT);

    val_xd = -64.6;
    answerd = MATH.Truncate(val_xd);
    CHECK_CLOSE(-64.0, answerd, ERROR_LIMIT);
}

TEST(TruncateTestS1D)
{
    // One dimensional array
    
    FloatS1D answers1d(ARRAY_SIZE_1, 0.0);
    FloatS1D val_xs1d(ARRAY_SIZE_1, 25.3);
    
    answers1d = MATH.Truncate(val_xs1d);
    CHECK_CLOSE(25.0, answers1d, ERROR_LIMIT);
}

TEST(TruncateTestS2D)
{
    // Two dimensional array
    
    FloatS2D answers2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 1.0);
    FloatS2D val_xs2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , -25.7);
    
    answers2d = MATH.Truncate(val_xs2d);
    CHECK_CLOSE(-25.0, answers2d, ERROR_LIMIT);
}
    
#ifdef ENABLE_3D
TEST(TruncateTestS3D)
{
    // Three dimensional array
    
    FloatS3D answers3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.0);
    FloatS3D val_xs3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, -25.2);
    
    answers = MATH.Truncate(val_xs3d);
    CHECK_CLOSE(-25.0, answers3d, ERROR_LIMIT);
}
#endif

TEST(TruncateTestM)
{
    // Single multisite value
    
    FloatM val_xm(25.5);
    FloatM answerm(0.0);

    answerm = MATH.Truncate(val_xm);
    CHECK_CLOSE(25.0, answerm, ERROR_LIMIT);

    val_xm = 64.4;
    answerm = MATH.Truncate(val_xm);
    CHECK_CLOSE(64.0, answerm, ERROR_LIMIT);
    
    val_xm = -64.4;
    answerm = MATH.Truncate(val_xm);
    CHECK_CLOSE(-64.0, answerm, ERROR_LIMIT);
    
    val_xm = -64.8;
    answerm = MATH.Truncate(val_xm);
    CHECK_CLOSE(-64.0, answerm, ERROR_LIMIT);
    
    val_xm = 0.0;
    answerm = MATH.Truncate(val_xm);
    CHECK_CLOSE(0.0, answerm, ERROR_LIMIT);
}

TEST(TruncateTestM1D)
{
    // One dimensional multisite array
    
    FloatM1D answerm1d(ARRAY_SIZE_1, 1.0);
    FloatM1D val_xm1d(ARRAY_SIZE_1, 25.3);
    
    answerm1d = MATH.Truncate(val_xm1d);
    CHECK_CLOSE(25.0, answerm1d, ERROR_LIMIT);
}

TEST(TruncateTestM2D)
{
    // Two dimensional multisite array
    
    FloatM2D answerm2d(ARRAY_SIZE_1, ARRAY_SIZE_2, 1.0);
    FloatM2D val_xm2d(ARRAY_SIZE_1, ARRAY_SIZE_2, 25.3);
    
    answerm2d = MATH.Truncate(val_xm2d);
    CHECK_CLOSE(25.0, answerm2d, ERROR_LIMIT);
}

#ifdef ENABLE_3D
TEST(TruncateTestM3D)
{
    // Three dimensional multisite array
    
    FloatM3D answerm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.0);
    FloatM3D val_xm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 25.3);
    
    answerm3d = MATH.Truncate(val_xm3d);
    CHECK_CLOSE(25.0, answerm3d, ERROR_LIMIT);
}
#endif

//==============================================================================
//   Support
//==============================================================================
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
