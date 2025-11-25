/************************************************************************************************************************************/
/*  (c) Copyright 2014, LTX-Credence Corporation.                                                                                              */
/*  This computer program includes Confidential, Proprietary Information and is a trade secret of LTX-Credence.          */
/*  You are free to use this example code in your own programs however you wish.  This code must not be disclosed  */
/*  outside your company unless with other LTX-Credence customers for legitimate business or educational purposes. */  
/*  All Rights Reserved.                                                                                                                                    */
/************************************************************************************************************************************/

#include <Unison.h>
#include <AppsLibExample.h>

using namespace LTXC;

IntS TestFunc(const PinML& Pins)
{
    FloatM1D MyArray(2);
    MyArray.SetValue(0, 1.0);
    MyArray.SetValue(1, 2.0);
	FloatM MyAvg = MYMATH.Average (MyArray);
    IO.Print (IO.Stdout, "\nAverage: %f\n", MyAvg);
    
	FloatM1D MyResults = MYDRV.FVMV (Pins, 2V, 2V);
    IO.Print (IO.Stdout, "VI Measure: %f\n\n", MyResults);
    
	return 0;
}

