// ****************************** Unison ***************************************
// TestMethod.cpp
// Unit test code for test methods
// ****************************** Unison ***************************************

#include <unit_test/LtxUtso.h>
#include <Unison.h>		// global definitions 
#include <BaseObjSupport.h>
#include <ArrSupport.h>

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
#include "../FuncTest.h"

FuncTest MyFuncTest;

TEST(FuncTest)
{
    CHECK_EQUAL(TM_PASS, MyFuncTest.Execute() );
    CHECK_EQUAL(TM_NOTEST, MyFuncTest.FuncTestCallBack() );
    CHECK_EQUAL(true, MyFuncTest.ParamCheck() );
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

