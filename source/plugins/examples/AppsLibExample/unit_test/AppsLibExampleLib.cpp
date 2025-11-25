/************************************************************************************************************************************/
/*  (c) Copyright 2014, LTX-Credence Corporation.                                                                                              */
/*  This computer program includes Confidential, Proprietary Information and is a trade secret of LTX-Credence.          */
/*  You are free to use this example code in your own programs however you wish.  This code must not be disclosed  */
/*  outside your company unless with other LTX-Credence customers for legitimate business or educational purposes. */  
/*  All Rights Reserved.                                                                                                                                    */
/************************************************************************************************************************************/

#include "Unison.h"
#include "../include/AppsLibExample.h"
#include "unit_test/LtxUtso.h"

using namespace LTXC;

TEST(MYMATHTest)
{
        FloatM1D Array(2);
        Array.SetValue (0, 1.0);
        Array.SetValue (1, 2.0);
        CHECK_EQUAL (FloatM((2+1)/2.0), MYMATH.Average (Array));
}

TEST(MYDRVTest)
{
        FloatM1D Results;
        CHECK_CLOSE (2, MYDRV.FVMV ("allpins", 2, 2), 0.5);
} 
