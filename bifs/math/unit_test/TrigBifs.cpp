// ****************************** Unison ***************************************
// svars_test.cpp
// Unit test code for structured variables
// ****************************** Unison ***************************************

#include <BaseObjSupport.h>
#include <Unison.h>		// global definitions 
#include <cmath>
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
#define ERROR_LIMIT  0.01

//##############################################################################
//#############  Cos              ##############################################
//##############################################################################

TEST(CosTests)
{
    // Single value
    
    FloatS angles(M_PI);
    FloatS answers;

    answers = MATH.Cos(angles);
    CHECK_EQUAL(-1.0, answers);

    angles = 2.0*M_PI;
    answers = MATH.Cos(angles);
    CHECK_EQUAL(1.0, answers);

    double dAngles = M_PI;
    double dAnswers;

    dAnswers = MATH.Cos(dAngles);
    CHECK_EQUAL(-1.0, dAnswers);

    dAngles = 2.0*M_PI;
    dAnswers = MATH.Cos(dAngles);
    CHECK_EQUAL(1.0, dAnswers);

    // One dimensional array
    
    FloatS1D answers1d(ARRAY_SIZE_1, 1.0);
    FloatS1D angles1d(ARRAY_SIZE_1, M_PI);
    answers1d = MATH.Cos(angles1d);
    CHECK_EQUAL (-1.0, answers1d);

    // Two dimensional array
    
    FloatS2D answers2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 1.0);
    FloatS2D angles2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , M_PI);
    answers2d = MATH.Cos(angles2d);
    CHECK_EQUAL(-1.0, answers2d);

    // Three dimensional array
    
//     FloatS3D answers3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.0);
//     FloatS3D angles3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, M_PI);
//     answers = MATH.Cos(angles3d);
//     CHECK_EQUAL(0.0, answers3d);

    // Single multisite value
    
    FloatM anglem(M_PI);
    FloatM answerm;

    answerm = MATH.Cos(anglem);
    CHECK_EQUAL(-1.0, answerm);

    anglem = 2.0*M_PI;
    answerm = MATH.Cos(anglem);
    CHECK_EQUAL(1.0, answerm);
    
    // One dimensional multisite array
    
    FloatM1D answerm1d(ARRAY_SIZE_1, 1.0);
    FloatM1D anglem1d(ARRAY_SIZE_1, M_PI);
    answerm1d = MATH.Cos(anglem1d);
    CHECK_EQUAL(-1.0, answerm1d);

    // Two dimensional multisite array
    
    FloatM2D answerm2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 1.0);
    FloatM2D anglem2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , M_PI);
    answerm2d = MATH.Cos(anglem2d);
    CHECK_EQUAL(-1.0, answerm2d);

    // Three dimensional multisite array
    
//     FloatM3D answerm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.0);
//     FloatM3D anglem3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, M_PI);
//     answerm3d = MATH.Cos(anglem3d);
//     CHECK_EQUAL(0.0, answerm3d);

}



//##############################################################################
//#############  ACos              ##############################################
//##############################################################################

TEST(ACosTests)
{
    // Single value
    
    FloatS cosines(-1.0);
    FloatS answers;

    answers = MATH.ACos(cosines);
    CHECK_EQUAL(M_PI, answers);

    cosines = 1.0;
    answers = MATH.ACos(cosines);
    CHECK_EQUAL(0.0, answers);
    
    // Error check
    cosines = 2.0;
    answers = MATH.ACos(cosines);
    
    double dCosines = -1.0;
    double dAnswers;

    dAnswers = MATH.ACos(dCosines);
    CHECK_EQUAL(M_PI, dAnswers);

    dCosines = 1.0;
    dAnswers = MATH.ACos(dCosines);
    CHECK_EQUAL(0.0, dAnswers);

    // One dimensional array
    
    FloatS1D answers1d(ARRAY_SIZE_1, 1.0);
    FloatS1D cosines1d(ARRAY_SIZE_1, -1.0);
    answers1d = MATH.ACos(cosines1d);
    CHECK_EQUAL(M_PI, answers1d);

    // Error check
    cosines1d[2] = 2.0;
    answers1d = MATH.ACos(cosines1d);
    
    // Two dimensional array
    
    FloatS2D answers2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 1.0);
    FloatS2D cosines2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , -1.0);
    answers2d = MATH.ACos(cosines2d);
    CHECK_EQUAL(M_PI, answers2d);

    // Error check
    cosines2d[2][2] = 2.0;
    answers2d = MATH.ACos(cosines2d);
    
    // Three dimensional array
    
//     FloatS3D answers3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.0);
//     FloatS3D cosines3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, M_PI);
//     answers3d = MATH.ACos(cosines3d);
//     CHECK_EQUAL(0.0, answers3d);

//     // Error check
//     cosines3d[2][2] = 2.0;
//     answers3d = MATH.ACos(cosines3d);
    
    // Single multisite value
    
    FloatM cosinem(-1.0);
    FloatM answerm;

    answerm = MATH.ACos(cosinem);
    CHECK_EQUAL(M_PI, answerm);

    cosinem = 1.0;
    answerm = MATH.ACos(cosinem);
    CHECK_EQUAL(0.0, answerm);
    
    // Error check
    cosinem[*(ActiveSites.Begin())] = 2.0;
    answerm = MATH.ACos(cosinem);
    
    // One dimensional multisite array
    
    FloatM1D answerm1d(ARRAY_SIZE_1, 1.0);
    FloatM1D cosinem1d(ARRAY_SIZE_1, -1.0);
    answerm1d = MATH.ACos(cosinem1d);
    CHECK_EQUAL(M_PI, answerm1d);

    // Error check
    cosinem1d[*(ActiveSites.Begin())][2] = 2.0;
    answerm1d = MATH.ACos(cosinem1d);
    
    // Two dimensional multisite array
    
    FloatM2D answerm2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 1.0);
    FloatM2D cosinem2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , -1.0);
    answerm2d = MATH.ACos(cosinem2d);
    CHECK_EQUAL(M_PI, answerm2d);

    // Error check
    cosinem2d[*(ActiveSites.Begin())][2][2] = 2.0;
    answerm2d = MATH.ACos(cosinem2d);
    
    // Three dimensional multisite array
    
//     FloatM3D answerm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.0);
//     FloatM3D cosinem3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, M_PI);
//     answerm3d = MATH.ACos(cosinem3d);
//     CHECK_EQUAL(0.0, answerm3d);

//     // Error check
//     cosinem3d[*(ActiveSites.Begin())][2][2][2] = 2.0;
//     answerm3d = MATH.ACos(cosinem3d);
    
}


//##############################################################################
//#############  Sin              ##############################################
//##############################################################################

TEST(SinTests)
    {
    // Single value

    FloatS angles(M_PI);
    FloatS answers;

    answers = MATH.Sin(angles);
    CHECK(fabs(answers) < ERROR_LIMIT);

    angles = 2.0*M_PI;
    answers = MATH.Sin(angles);
    CHECK(fabs(answers) < ERROR_LIMIT);

    double dAngles = M_PI;
    double dAnswers;

    dAnswers = MATH.Sin(dAngles);
    CHECK(fabs(dAnswers) < ERROR_LIMIT);

    dAngles = 2.0*M_PI;
    dAnswers = MATH.Sin(dAngles);
    CHECK(fabs(dAnswers) < ERROR_LIMIT);
    
    // One dimensional array
    
    FloatS1D answers1d(ARRAY_SIZE_1, 1.0);
    FloatS1D angles1d(ARRAY_SIZE_1, M_PI);
    FloatS1D rslts1d(ARRAY_SIZE_1, 100.0);
    answers1d = MATH.Sin(angles1d);
    
    for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
        rslts1d[iloop] = fabs(answers1d[iloop]);

    CHECK(rslts1d < ERROR_LIMIT);

    // Two dimensional array
    
    FloatS2D answers2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 1.0);
    FloatS2D angles2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , M_PI);
    FloatS2D rslts2d(ARRAY_SIZE_1, ARRAY_SIZE_2, 100.0);
    answers2d = MATH.Sin(angles2d);
    for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
        for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
            rslts2d[iloop][iloop2] = fabs(answers2d[iloop][iloop2]);

    CHECK(rslts2d  < ERROR_LIMIT);

    // Three dimensional array
    
//     FloatS3D answers3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.0);
//     FloatS3D angles3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, M_PI);
//     FloatS3D rslts3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.60943791);
//     answers = MATH.Sin(angles3d);
//     for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
//         for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
//             for (int iloop3 = 0; iloop3 < ARRAY_SIZE_3; iloop3++)
//                 rslts3d[iloop][iloop2][iloop3] = fabs(answers3d[iloop][iloop2][iloop3]);

//     CHECK(rslts3d < ERROR_LIMIT);

    // Single multisite value
    
    FloatM anglem(M_PI);
    FloatM answerm(1.0);
    FloatM rsltm(100.0);

    answerm = MATH.Sin(anglem);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        rsltm[*si1] = fabs(answerm[*si1]);

    CHECK(rsltm < ERROR_LIMIT);

    anglem = 2.0*M_PI;
    answerm = MATH.Sin(anglem);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        rsltm[*si1] = fabs(answerm[*si1]);
    
    CHECK(rsltm < ERROR_LIMIT);
    
    // One dimensional multisite array
    
    FloatM1D answerm1d(ARRAY_SIZE_1, 1.0);
    FloatM1D anglem1d(ARRAY_SIZE_1, M_PI);
    FloatM1D rsltm1d(ARRAY_SIZE_1, 100.0);
    answerm1d = MATH.Sin(anglem1d);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
            rsltm1d[*si1][iloop] = fabs(answerm1d[*si1][iloop]);

    CHECK(rsltm1d < ERROR_LIMIT);

    // Two dimensional multisite array
    
    FloatM2D answerm2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 1.0);
    FloatM2D anglem2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , M_PI);
    FloatM2D rsltm2d(ARRAY_SIZE_1, ARRAY_SIZE_2, 100.0);
    answerm2d = MATH.Sin(anglem2d);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
            for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
                rsltm2d[*si1][iloop][iloop2] = fabs(answerm2d[*si1][iloop][iloop2]);

    CHECK(rsltm2d < ERROR_LIMIT);

    // Three dimensional multisite array
    
//     FloatM3D answerm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.0);
//     FloatM3D anglem3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, M_PI);
//     FloatM3D rsltm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 100.0);
//     answerm3d = MATH.Sin(anglem3d);
//     for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++)
//         for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
//             for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
//                 for (int iloop3 = 0; iloop3 < ARRAY_SIZE_3; iloop3++)
//                     rsltm3d[*si1][iloop][iloop2][iloop3] = fabs(answerm3d[*si1][iloop][iloop2][iloop3]);
//     CHECK(rsltm3d < ERROR_LIMIT);

    }



//##############################################################################
//#############  ASin              ##############################################
//##############################################################################

TEST(ASinTests)
    {
    // Single value
    
    FloatS sines(0.0);
    FloatS answers;

    answers = MATH.ASin(sines);
    CHECK(abs(answers) < ERROR_LIMIT);

    sines = 1.0;
    answers = MATH.ASin(sines);
    CHECK(abs((M_PI/2.0)- answers) < ERROR_LIMIT);
    
//     // Error check
     sines = 2.0;
     answers = MATH.ASin(sines);

     double dSines = 0.0;
     double dAnswers;

     dAnswers = MATH.ASin(dSines);
     CHECK(abs(dAnswers) < ERROR_LIMIT);

     dSines = 1.0;
     dAnswers = MATH.ASin(dSines);
     CHECK(abs((M_PI/2.0)- dAnswers) < ERROR_LIMIT);

    // One dimensional array
    
    FloatS1D answers1d(ARRAY_SIZE_1, 1.0);
    FloatS1D sines1d(ARRAY_SIZE_1, 0.0);
    FloatS1D rslts1d(ARRAY_SIZE_1, 100.0);
    
    answers1d = MATH.ASin(sines1d);
    
    for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
        rslts1d[iloop] = fabs(answers1d[iloop]);

    CHECK(rslts1d < ERROR_LIMIT);

    // Error check
    sines1d[2] = 2.0;
    answers1d = MATH.ASin(sines1d);
    
    // Two dimensional array
    
    FloatS2D answers2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 1.0);
    FloatS2D sines2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 0.0);
    FloatS2D rslts2d(ARRAY_SIZE_1, ARRAY_SIZE_2, 100.0);

    answers2d = MATH.ASin(sines2d);

    for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
        for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
            rslts2d[iloop][iloop2] = fabs(answers2d[iloop][iloop2]);

    CHECK(rslts2d < ERROR_LIMIT);

    // Error check
    sines2d[2][2] = 2.0;
    answers2d = MATH.ASin(sines2d);
    
    // Three dimensional array
    
//     FloatS3D answers3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.0);
//     FloatS3D sines3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, M_PI);
//     FloatS3D rslts3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.60943791);

//     answers3d = MATH.ASin(sines3d);
//     for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
//         for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
//             for (int iloop3 = 0; iloop3 < ARRAY_SIZE_3; iloop3++)
//                 rslts3d[iloop][iloop2][iloop3] = fabs(answers3d[iloop][iloop2][iloop3]);

//     CHECK(rslts3d < ERROR_LIMIT);

//     // Error check
//     sines3d[2][2][2] = 2.0;
//     answers3d = MATH.ASin(sines3d);

    // Single multisite value
    
    FloatM sinem(0.0);
    FloatM answerm;
    FloatM rsltm(100.0);
    
    answerm = MATH.ASin(sinem);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        rsltm[*si1] = fabs(answerm[*si1]);

    CHECK(rsltm < ERROR_LIMIT);

    sinem = 1.0;
    answerm = MATH.ASin(sinem);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        rsltm[*si1] = fabs(answerm[*si1] - 1.57079633);
    
    CHECK(rsltm < ERROR_LIMIT);
    
    // Error check
    sinem[*(ActiveSites.Begin())] = 2.0;
    answerm = MATH.ASin(sinem);
    
    // One dimensional multisite array
    
    FloatM1D answerm1d(ARRAY_SIZE_1, 1.0);
    FloatM1D sinem1d(ARRAY_SIZE_1, 0.0);
    FloatM1D rsltm1d(ARRAY_SIZE_1, 100.0);
    answerm1d = MATH.ASin(sinem1d);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
            rsltm1d[*si1][iloop] = fabs(answerm1d[*si1][iloop]);

    CHECK(rsltm1d < ERROR_LIMIT);

    // Error check
    sinem1d[*(ActiveSites.Begin())][2] = 2.0;
    answerm1d = MATH.ASin(sinem1d);
    
    // Two dimensional multisite array
    
    FloatM2D answerm2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 1.0);
    FloatM2D sinem2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 0.0);
    FloatM2D rsltm2d(ARRAY_SIZE_1, ARRAY_SIZE_2, 100.0);
    answerm2d = MATH.ASin(sinem2d);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
            for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
                rsltm2d[*si1][iloop][iloop2] = fabs(answerm2d[*si1][iloop][iloop2]);

    CHECK(rsltm2d < ERROR_LIMIT);

    // Error check
    sinem2d[*(ActiveSites.Begin())][2][2] = 2.0;
    answerm2d = MATH.ASin(sinem2d);
    
    // Three dimensional multisite array
    
//     FloatM3D answerm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.0);
//     FloatM3D sinem3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, M_PI);
//     answerm3d = MATH.ASin(sinem3d);
//     for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++)
//         for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
//             for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
//                 for (int iloop3 = 0; iloop3 < ARRAY_SIZE_3; iloop3++)
//                     rsltm3d[*si1][iloop][iloop2][iloop3] = fabs(answerm3d[*si1][iloop][iloop2][iloop3]);
//     CHECK(rsltm3d < ERROR_LIMIT);

//     // Error check
//     sinem3d[*(ActiveSites.Begin())][2][2][2] = 2.0;
//     answerm3d = MATH.ASin(sinem3d);
    }

//##############################################################################
//#############  Tan              ##############################################
//##############################################################################

TEST(TanTests)
    {
    // Tangle value

    FloatS angles(M_PI);
    FloatS answers;

    answers = MATH.Tan(angles);
    CHECK(fabs(answers) < ERROR_LIMIT);

    angles = 2.0*M_PI;
    answers = MATH.Tan(angles);
    CHECK(fabs(answers) < ERROR_LIMIT);

    double dAngles = M_PI;
    double dAnswers;

    dAnswers = MATH.Tan(dAngles);
    CHECK(fabs(dAnswers) < ERROR_LIMIT);

    dAngles = 2.0*M_PI;
    dAnswers = MATH.Tan(dAngles);
    CHECK(fabs(dAnswers) < ERROR_LIMIT);
    
    // One dimensional array
    
    FloatS1D answers1d(ARRAY_SIZE_1, 1.0);
    FloatS1D angles1d(ARRAY_SIZE_1, M_PI);
    FloatS1D rslts1d(ARRAY_SIZE_1, 100.0);
    answers1d = MATH.Tan(angles1d);
    for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
        rslts1d[iloop] = fabs(answers1d[iloop]);

    CHECK(rslts1d < ERROR_LIMIT);
 

    // Two dimensional array
    
    FloatS2D answers2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 1.0);
    FloatS2D angles2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , M_PI);
    FloatS2D rslts2d(ARRAY_SIZE_1, ARRAY_SIZE_2, 100.0);
    answers2d = MATH.Tan(angles2d);
    for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
        for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
            rslts2d[iloop][iloop2] = fabs(answers2d[iloop][iloop2]);

    CHECK(rslts2d  < ERROR_LIMIT);

    // Three dimensional array
    
//     FloatS3D answers3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.0);
//     FloatS3D angles3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, M_PI);
//     FloatS3D rslts3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.60943791);
//     answers = MATH.Tan(angles3d);
//     for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
//         for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
//             for (int iloop3 = 0; iloop3 < ARRAY_SIZE_3; iloop3++)
//                 rslts3d[iloop][iloop2][iloop3] = fabs(answers3d[iloop][iloop2][iloop3]);

//     CHECK(rslts3d < ERROR_LIMIT);

    // Tangle multisite value
    
    FloatM anglem(M_PI);
    FloatM answerm(1.0);
    FloatM rsltm(100.0);

    answerm = MATH.Tan(anglem);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        rsltm[*si1] = fabs(answerm[*si1]);

    CHECK(rsltm < ERROR_LIMIT);

    anglem = 2.0*M_PI;
    answerm = MATH.Tan(anglem);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        rsltm[*si1] = fabs(answerm[*si1]);

    CHECK(rsltm < ERROR_LIMIT);
    
    // One dimensional multisite array
    
    FloatM1D answerm1d(ARRAY_SIZE_1, 1.0);
    FloatM1D anglem1d(ARRAY_SIZE_1, M_PI);
    FloatM1D rsltm1d(ARRAY_SIZE_1, 100.0);
    answerm1d = MATH.Tan(anglem1d);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
            rsltm1d[*si1][iloop] = fabs(answerm1d[*si1][iloop]);

    CHECK(rsltm1d < ERROR_LIMIT);

    // Two dimensional multisite array
    
    FloatM2D answerm2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 1.0);
    FloatM2D anglem2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , M_PI);
    FloatM2D rsltm2d(ARRAY_SIZE_1, ARRAY_SIZE_2, 100.0);
    answerm2d = MATH.Tan(anglem2d);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
            for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
                rsltm2d[*si1][iloop][iloop2] = fabs(answerm2d[*si1][iloop][iloop2]);

    CHECK(rsltm2d < ERROR_LIMIT);

    // Three dimensional multisite array
    
//     FloatM3D answerm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.0);
//     FloatM3D anglem3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, M_PI);
//     FloatM3D rsltm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 100.0);
//     answerm3d = MATH.Tan(anglem3d);
//     for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++)
//         for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
//             for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
//                 for (int iloop3 = 0; iloop3 < ARRAY_SIZE_3; iloop3++)
//                     rsltm3d[*si1][iloop][iloop2][iloop3] = fabs(answerm3d[*si1][iloop][iloop2][iloop3]);
//     CHECK(rsltm3d < ERROR_LIMIT);

    }



//##############################################################################
//#############  ATan              ##############################################
//##############################################################################

TEST(ATanTests)
    {
    // Tangle value

    FloatS tans(0.0);
    FloatS answers;

    answers = MATH.ATan(tans);
    CHECK(abs(answers) < ERROR_LIMIT);

    tans = M_PI;
    answers = MATH.ATan(tans);
    CHECK(abs(1.26262726 - answers) < ERROR_LIMIT);

    double dTans = 0.0;
    double dAnswers;

    dAnswers = MATH.ATan(dTans);
    CHECK(abs(dAnswers) < ERROR_LIMIT);

    dTans = M_PI;
    dAnswers = MATH.ATan(dTans);
    CHECK(abs(1.26262726 - dAnswers) < ERROR_LIMIT);
    
    // One dimensional array
    
    FloatS1D answers1d(ARRAY_SIZE_1, 1.0);
    FloatS1D tans1d(ARRAY_SIZE_1, 0.0);
    FloatS1D rslts1d(ARRAY_SIZE_1, 100.0);
    answers1d = MATH.ATan(tans1d);
    for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
        rslts1d[iloop] = fabs(answers1d[iloop]);

    CHECK(rslts1d < ERROR_LIMIT);

    // Two dimensional array
    
    FloatS2D answers2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 1.0);
    FloatS2D tans2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 0.0);
    FloatS2D rslts2d(ARRAY_SIZE_1, ARRAY_SIZE_2, 100.0);
    answers2d = MATH.ATan(tans2d);
    for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
        for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
            rslts2d[iloop][iloop2] = fabs(answers2d[iloop][iloop2]);

    CHECK(rslts2d  < ERROR_LIMIT);

    // Three dimensional array
    
//     FloatS3D answers3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.0);
//     FloatS3D tans3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, M_PI);
//     FloatS3D rslts3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.60943791);
//     answers3d = MATH.ATan(tans3d);
//     for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
//         for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
//             for (int iloop3 = 0; iloop3 < ARRAY_SIZE_3; iloop3++)
//                 rslts3d[iloop][iloop2][iloop3] = fabs(answers3d[iloop][iloop2][iloop3] - 148.413159);

//     CHECK(rslts3d < ERROR_LIMIT);

    // Tangle multisite value
    
    FloatM tanm(0.0);
    FloatM answerm;
    FloatM rsltm(100.0);
    
    answerm = MATH.ATan(tanm);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        rsltm[*si1] = fabs(answerm[*si1]);

    CHECK((rsltm - answerm) < ERROR_LIMIT);

    tanm = 1.0;
    answerm = MATH.ATan(tanm);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        rsltm[*si1] = fabs(answerm[*si1] - 0.78539814);

    CHECK((rsltm - answerm) < ERROR_LIMIT);
    
    // One dimensional multisite array
    
    FloatM1D answerm1d(ARRAY_SIZE_1, 1.0);
    FloatM1D tanm1d(ARRAY_SIZE_1, 0.0);
    FloatM1D rsltm1d(ARRAY_SIZE_1, 100.0);
    answerm1d = MATH.ATan(tanm1d);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
            rsltm1d[*si1][iloop] = fabs(answerm1d[*si1][iloop]);

    CHECK(rsltm1d < ERROR_LIMIT);

    // Two dimensional multisite array
    
    FloatM2D answerm2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 1.0);
    FloatM2D tanm2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 0.0);
    FloatM2D rsltm2d(ARRAY_SIZE_1, ARRAY_SIZE_2, 100.0);
    answerm2d = MATH.ATan(tanm2d);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
            for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
                rsltm2d[*si1][iloop][iloop2] = fabs(answerm2d[*si1][iloop][iloop2]);

    CHECK(rsltm2d < ERROR_LIMIT);

    // Three dimensional multisite array
    
//     FloatM3D answerm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.0);
//     FloatM3D tanm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, M_PI);
//     FloatM3D rsltm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 100.0);
//     answerm3d = MATH.ATan(tanm3d);
//     for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++)
//         for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
//             for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
//                 for (int iloop3 = 0; iloop3 < ARRAY_SIZE_3; iloop3++)
//                     rsltm3d[*si1][iloop][iloop2][iloop3] = fabs(answerm3d[*si1][iloop][iloop2][iloop3]);
//     CHECK(rsltm3d < ERROR_LIMIT);

    }

//##############################################################################
//#############  ATan2              ##############################################
//##############################################################################

TEST(ATan2Tests)
    {
    // Single value
    
    FloatS tanx(0.0);
    FloatS tany(0.0);
    FloatS answers;

    answers = MATH.ATan2(tany, tanx);
    CHECK(fabs(answers) < ERROR_LIMIT);

    tanx = -10.0;
    tany = 10.0;
    answers = MATH.ATan2(tany, tanx);
    CHECK(fabs(2.35619414 - answers) < ERROR_LIMIT);
    
    // One dimensional array
    
    FloatS1D answers1d(ARRAY_SIZE_1, 1.0);
    FloatS1D tanx1d(ARRAY_SIZE_1, 0.0);
    FloatS1D tany1d(ARRAY_SIZE_1, 0.0);
    FloatS1D rslts1d(ARRAY_SIZE_1, 100.0);
    answers1d = MATH.ATan2(tany1d, tanx1d);
    for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
        rslts1d[iloop] = fabs(answers1d[iloop]);

    CHECK(rslts1d < ERROR_LIMIT);

    // Error Check
    FloatS1D tany1d_err(ARRAY_SIZE_1+5, 0.0);
    answers1d = MATH.ATan2(tany1d_err, tanx1d);

    // Two dimensional array
    
    FloatS2D answers2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 1.0);
    FloatS2D tanx2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 0.0);
    FloatS2D tany2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 0.0);
    FloatS2D rslts2d(ARRAY_SIZE_1, ARRAY_SIZE_2, 100.0);
    answers2d = MATH.ATan2(tany2d, tanx2d);
    for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
        for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
            rslts2d[iloop][iloop2] = fabs(answers2d[iloop][iloop2]);

    CHECK(rslts2d  < ERROR_LIMIT);

    // Error Check
    FloatS2D tany2d_err(ARRAY_SIZE_1, ARRAY_SIZE_2+6 , 0.0);
    answers2d = MATH.ATan2(tany2d_err, tanx2d);

    
//     // Three dimensional array
    
//     FloatS3D answers3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.0);
//     FloatS3D tanx3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, M_PI);
//     FloatS3D tany3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, M_PI);
//     FloatS3D rslts3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.60943791);
//     answers3d = MATH.ATan2(tany3d, tanx3d);
//     for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
//         for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
//             for (int iloop3 = 0; iloop3 < ARRAY_SIZE_3; iloop3++)
//                 rslts3d[iloop][iloop2][iloop3] = fabs(answers3d[iloop][iloop2][iloop3]);

//     CHECK(rslts3d < ERROR_LIMIT);

//     // Error Check
//     FloatS3D tany3d_err(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3+12, M_PI);
//     answers3d = MATH.ATan3(tany3d_err, tanx3d);


    // Tangle multisite value
    
    FloatM tanxm(0.0);
    FloatM tanym(0.0);
    FloatM answerm;
    FloatM rsltm(100.0);
    
    answerm = MATH.ATan2(tanym, tanxm);
    CHECK_EQUAL(0.0 , answerm);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        rsltm[*si1] = fabs(answerm[*si1]);

    CHECK(rsltm < ERROR_LIMIT);

    tanxm = -1.0;
    tanym = 1.0;
    answerm = MATH.ATan2(tanym, tanxm);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        rsltm[*si1] = fabs(answerm[*si1] - 2.35619414);

    CHECK(rsltm < ERROR_LIMIT);
    
    // One dimensional multisite array
    
    FloatM1D answerm1d(ARRAY_SIZE_1, 1.0);
    FloatM1D tanxm1d(ARRAY_SIZE_1, 0.0);
    FloatM1D tanym1d(ARRAY_SIZE_1, 0.0);
    FloatM1D rsltm1d(ARRAY_SIZE_1, 100.0);
    answerm1d = MATH.ATan2(tanym1d, tanxm1d);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
            rsltm1d[*si1][iloop] = fabs(answerm1d[*si1][iloop]);

    CHECK(rsltm1d < ERROR_LIMIT);

    // Error Check
    FloatM1D tanym1d_err(ARRAY_SIZE_1+3, 0.0);
    answerm1d = MATH.ATan2(tanym1d_err, tanxm1d);


    // Two dimensional multisite array
    
    FloatM2D answerm2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 1.0);
    FloatM2D tanxm2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 0.0);
    FloatM2D tanym2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 0.0);
    FloatM2D rsltm2d(ARRAY_SIZE_1, ARRAY_SIZE_2, 100.0);
    answerm2d = MATH.ATan2(tanym2d, tanxm2d);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
            for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
                rsltm2d[*si1][iloop][iloop2] = fabs(answerm2d[*si1][iloop][iloop2]);

    CHECK(rsltm2d < ERROR_LIMIT);

    // Error Check
    FloatM2D tanym2d_err(ARRAY_SIZE_1+1, ARRAY_SIZE_2 +1, 0.0);
    answerm2d = MATH.ATan2(tanym2d_err, tanxm2d);


//     // Three dimensional multisite array
    
//     FloatM3D answerm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.0);
//     FloatM3D tanxm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, M_PI);
//     FloatM3D tanym3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, M_PI);
//     FloatM3D rsltm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 100.0);
//     answerm3d = MATH.ATan2(tanym3d, tanxm3d);
//     for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++)
//         for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
//             for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
//                 for (int iloop3 = 0; iloop3 < ARRAY_SIZE_3; iloop3++)
//                     rsltm3d[*si1][iloop][iloop2][iloop3] = fabs(answerm3d[*si1][iloop][iloop2][iloop3]);
//     CHECK(rsltm3d < ERROR_LIMIT);

//     // Error Check
//     FloatM3D tanym3d_err(ARRAY_SIZE_1, ARRAY_SIZE_2+2, ARRAY_SIZE_3-1, M_PI);
//     answerm3d = MATH.ATan3(tanym3d_err, tanxm3d);
    }


//##############################################################################
//#############  Deg              ##############################################
//##############################################################################

TEST(DegTests)
    {
    // Single value

    FloatS angles(M_PI);
    FloatS answers;
    FloatS rslts(180.0);

    answers = MATH.Deg(angles);
    CHECK(abs(rslts - answers) < ERROR_LIMIT);
                 
    angles = 0.0;
    answers = MATH.Deg(angles);
    CHECK(abs(answers) < ERROR_LIMIT);

    double dAngles = M_PI;
    double dAnswers;
    double dRslts = 180.0;

    dAnswers = MATH.Deg(dAngles);
    CHECK(abs(dRslts - dAnswers) < ERROR_LIMIT);

    dAngles = 0.0;
    dAnswers = MATH.Deg(dAngles);
    CHECK(abs(dAnswers) < ERROR_LIMIT);
    
    // One dimensional array
    
    FloatS1D answers1d(ARRAY_SIZE_1, 1.0);
    FloatS1D angles1d(ARRAY_SIZE_1, M_PI);
    FloatS1D rslts1d(ARRAY_SIZE_1, 100.0);
    answers1d = MATH.Deg(angles1d);
    for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
        rslts1d[iloop] = fabs(answers1d[iloop] - 180.0);

    CHECK(rslts1d < ERROR_LIMIT);

    // Two dimensional array
    
    FloatS2D answers2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 1.0);
    FloatS2D angles2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , M_PI);
    FloatS2D rslts2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 100.0);
    answers2d = MATH.Deg(angles2d);
    for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
        for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
            rslts2d[iloop][iloop2] = fabs(answers2d[iloop][iloop2] - 180.0);

    CHECK(rslts2d  < ERROR_LIMIT);

    // Three dimensional array
    
//     FloatS3D answers3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.0);
//     FloatS3D angles3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, M_PI);
//     FloatS3D rslts3d(ARRAY_SIZE_1, 100.0);
//     FloatS3D rslts3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.60943791);
//     answers3d = MATH.Deg(angles3d);
//     for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
//         for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
//             for (int iloop3 = 0; iloop3 < ARRAY_SIZE_3; iloop3++)
//                 rslts3d[iloop][iloop2][iloop3] = fabs(answers3d[iloop][iloop2][iloop3] - 180.0);

//     CHECK(rslts3d < ERROR_LIMIT);

    // Single multisite value
    
    FloatM anglem(M_PI);
    FloatM answerm(1.0);
    FloatM rsltm(10.0);

    answerm = MATH.Deg(anglem);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        rsltm[*si1] = fabs(answerm[*si1] - 180.0);

    CHECK(rsltm < ERROR_LIMIT);

    anglem = 0.0;
    answerm = MATH.Deg(anglem);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        rsltm[*si1] = fabs(answerm[*si1]);

    CHECK(rsltm < ERROR_LIMIT);
    
    // One dimensional multisite array
    
    FloatM1D answerm1d(ARRAY_SIZE_1, 1.0);
    FloatM1D anglem1d(ARRAY_SIZE_1, M_PI);
    FloatM1D rsltm1d(ARRAY_SIZE_1, 10.0);
    answerm1d = MATH.Deg(anglem1d);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
            rsltm1d[*si1][iloop] = fabs(answerm1d[*si1][iloop] - 180.0);

    CHECK(rsltm1d < ERROR_LIMIT);

    // Two dimensional multisite array
    
    FloatM2D answerm2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 1.0);
    FloatM2D anglem2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , M_PI);
    FloatM2D rsltm2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 10.0);
    answerm2d = MATH.Deg(anglem2d);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
            for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
                rsltm2d[*si1][iloop][iloop2] = fabs(answerm2d[*si1][iloop][iloop2] - 180.0);

    CHECK(rsltm2d < ERROR_LIMIT);

    // Three dimensional multisite array
    
//     FloatM3D answerm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.0);
//     FloatM3D anglem3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, M_PI);
//     FloatM3D rsltm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 10.0);
//     answerm3d = MATH.Deg(anglem3d);
//     for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++)
//         for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
//             for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
//                 for (int iloop3 = 0; iloop3 < ARRAY_SIZE_3; iloop3++)
//                     rsltm3d[*si1][iloop][iloop2][iloop3] = fabs(answerm3d[*si1][iloop][iloop2][iloop3] - 180.0);
//     CHECK(rsltm3d < ERROR_LIMIT);

    }

//##############################################################################
//#############  Rad              ##############################################
//##############################################################################

TEST(RadTests)
    {
    // Single value

    FloatS angles(180.0);
    FloatS answers;
    FloatS rslts(0.0);

    answers = MATH.Rad(angles);
    CHECK(fabs(M_PI - answers) < ERROR_LIMIT);
                 
    angles = 0.0;
    answers = MATH.Rad(angles);
    CHECK(fabs(answers) < ERROR_LIMIT);

    double dAngles = 180.0;
    double dAnswers;

    dAnswers = MATH.Rad(dAngles);
    CHECK(fabs(M_PI - dAnswers) < ERROR_LIMIT);

    dAngles = 0.0;
    dAnswers = MATH.Rad(dAngles);
    CHECK(fabs(dAnswers) < ERROR_LIMIT);
    
    // One dimensional array
    
    FloatS1D answers1d(ARRAY_SIZE_1, 1.0);
    FloatS1D angles1d(ARRAY_SIZE_1, 180.0);
    FloatS1D rslts1d(ARRAY_SIZE_1, 0.0);
    answers1d = MATH.Rad(angles1d);
    for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
        rslts1d[iloop] = fabs(answers1d[iloop] - M_PI);

    CHECK(rslts1d < ERROR_LIMIT);

    // Two dimensional array
    
    FloatS2D answers2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 1.0);
    FloatS2D angles2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 180.0);
    FloatS2D rslts2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 100.0);
    answers2d = MATH.Rad(angles2d);
    for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
        for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
            rslts2d[iloop][iloop2] = fabs(answers2d[iloop][iloop2] - M_PI);

    CHECK(rslts2d  < ERROR_LIMIT);

    // Three dimensional array
    
//     FloatS3D answers3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.0);
//     FloatS3D angles3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 180.0);
//     FloatS3D rslts3d(ARRAY_SIZE_1, 0.0);
//     answers3d = MATH.Rad(angles3d);
//     for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
//         for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
//             for (int iloop3 = 0; iloop3 < ARRAY_SIZE_3; iloop3++)
//                 rslts3d[iloop][iloop2][iloop3] = fabs(answers3d[iloop][iloop2][iloop3] - M_PI);

//     CHECK(rslts3d < ERROR_LIMIT);

    // Single multisite value
    
    FloatM anglem(180.0);
    FloatM answerm(1.0);
    FloatM rsltm(0.0);

    answerm = MATH.Rad(anglem);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        rsltm[*si1] = fabs(answerm[*si1] - M_PI);

    CHECK(rsltm < ERROR_LIMIT);

    anglem = 0.0;
    answerm = MATH.Rad(anglem);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        rsltm[*si1] = fabs(answerm[*si1]);

    CHECK(rsltm < ERROR_LIMIT);
    
    // One dimensional multisite array
    
    FloatM1D answerm1d(ARRAY_SIZE_1, 1.0);
    FloatM1D anglem1d(ARRAY_SIZE_1, 180.0);
    FloatM1D rsltm1d(ARRAY_SIZE_1, 0.0);
    answerm1d = MATH.Rad(anglem1d);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
            rsltm1d[*si1][iloop] = fabs(answerm1d[*si1][iloop] - M_PI);

    CHECK(rsltm1d < ERROR_LIMIT);

    // Two dimensional multisite array
    
    FloatM2D answerm2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 1.0);
    FloatM2D anglem2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 180.0);
    FloatM2D rsltm2d(ARRAY_SIZE_1, ARRAY_SIZE_2 , 0.0);
    answerm2d = MATH.Rad(anglem2d);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
            for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
                rsltm2d[*si1][iloop][iloop2] = fabs(answerm2d[*si1][iloop][iloop2] - M_PI);

    CHECK(rsltm2d < ERROR_LIMIT);

    // Three dimensional multisite array
    
//     FloatM3D answerm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 1.0);
//     FloatM3D anglem3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 180.0);
//     FloatM3D rsltm3d(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3, 0.0);
//     answerm3d = MATH.Rad(anglem3d);
//     for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++)
//         for (int iloop = 0; iloop < ARRAY_SIZE_1; iloop++)
//             for (int iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
//                 for (int iloop3 = 0; iloop3 < ARRAY_SIZE_3; iloop3++)
//                     rsltm3d[*si1][iloop][iloop2][iloop3] = fabs(answerm3d[*si1][iloop][iloop2][iloop3] - M_PI);
//     CHECK(rsltm3d < ERROR_LIMIT);

    }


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







