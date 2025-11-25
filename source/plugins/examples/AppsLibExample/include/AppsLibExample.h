/************************************************************************************************************************************/
/*  (c) Copyright 2014, LTX-Credence Corporation.                                                                                              */
/*  This computer program includes Confidential, Proprietary Information and is a trade secret of LTX-Credence.          */
/*  You are free to use this example code in your own programs however you wish.  This code must not be disclosed  */
/*  outside your company unless with other LTX-Credence customers for legitimate business or educational purposes. */  
/*  All Rights Reserved.                                                                                                                                    */
/************************************************************************************************************************************/

#pragma once

/** @file
    @brief Application Library Example */

#include <Unison.h>

/// A name space to differentiate between vendors
namespace LTXC
{
    /// An example BIF API set
    class MyMath
    {
    public:      
        /// An example BIF using built-in functions in its implementation
        /** It calculates the average of an array of samples. */
        static FloatM Average (const FloatM1D& Samples);
    };

    /// Global MyMath instance
    extern MyMath MYMATH;

    /// An example driver API set
    class MyDrv
    {
    public:      
        /// An example driver API using built-in drivers in its implementation
        /** It forces voltage and measures voltage on the given VI pins. */
        static FloatM1D FVMV(const PinML& Pins, const FloatM& ForceVoltage, const FloatM& SimValue);
    };

    /// Global MyDrv instance
    extern MyDrv MYDRV;
}
