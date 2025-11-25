/************************************************************************************************************************************/
/*  (c) Copyright 2014, LTX-Credence Corporation.                                                                                              */
/*  This computer program includes Confidential, Proprietary Information and is a trade secret of LTX-Credence.          */
/*  You are free to use this example code in your own programs however you wish.  This code must not be disclosed  */
/*  outside your company unless with other LTX-Credence customers for legitimate business or educational purposes. */  
/*  All Rights Reserved.                                                                                                                                    */
/************************************************************************************************************************************/

#include "include/AppsLibExample.h"

using namespace LTXC;

MyMath MYMATH;
MyDrv  MYDRV;

FloatM MyMath::Average (const FloatM1D& Samples)
{
    return MATH.Sum(Samples) / Samples.GetSize();
}

FloatM1D MyDrv::FVMV(const PinML& Pins, const FloatM& ForceVoltage, const FloatM& SimValue)
{
    VI.ForceV (Pins, ForceVoltage);
    FloatM1D results;  
    VI.MeasureVAverage (Pins, results, SimValue);
    return results;
}

 
