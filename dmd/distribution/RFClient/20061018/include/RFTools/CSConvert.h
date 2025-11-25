
#ifndef Convert_H
#define Convert_H

/*======================================================================*
 |                                                                      |
 | Copyright (C) 2004, Credence Systems Corp.                           |
 | 7899 Lexington Drive, Suite 201                                      |
 | Colorado Springs, CO 80920                                           |
 |                                                                      |
 | All rights reserved.                                                 |
 | The source code contained in this file is a proprietary trade secret |
 | of Credence Systems Corp. No part of this program may be copied,     |
 | transmitted, or duplicated by any means without prior written        |
 | approval of Credence Systems Corp.                                   |
 |                                                                      |
 *======================================================================*/

static const CSFloat32 RAD_PER_DEG = 0.0174532925f;
static const CSFloat32 DEG_PER_RAD = 57.2957795130f;
static const CSFloat32 ONE_OVER_SQRT_2_FLOAT = 0.70710678f;
static const CSFloat32 SQRT_2_FLOAT = 1.414213f;
static const CSFloat64 SQRT_2_DOUBLE = 1.414213562373095;

 /*======================================================================*
  | Purpose:
  |     Set of unit conversion functions
  |
  *======================================================================*/

#include "CSTypes.h"
#include <math.h>




/*======================================================================*
    Scalar conversion from linear units to dB
    Returns: power in dBW
 *======================================================================*/
inline CSFloat32 LinearTodB
(
    CSFloat32 linearUnits
)
{
    if (linearUnits < 1e-30)
    {
        return -300;
    }
    return static_cast<CSFloat32>(10.0*log10(linearUnits));
}



/*======================================================================*
    Scalar conversion from linear units to dB
    Returns: power in dBW
 *======================================================================*/
inline CSFloat32 LinearTodB
(
    CSFloat64 linearUnits
)
{
    if (linearUnits < 1e-30)
    {
        return -300;
    }
    return static_cast<CSFloat32>(10.0*log10(linearUnits));
}



/*======================================================================*
    Vector conversion from linear units to dB
 *======================================================================*/
inline void LinearTodB
(
    CSUInt32         nElements,     // number of elements (vector length)
    const CSFloat32* pLinearIn,     // [in] pointer to volts vector
    CSFloat32*       pdBOut         // [out] pointer to results (can be same as input)
)
{
    for (CSUInt32 i=0; i<nElements; i++)
    {
        *pdBOut++ = LinearTodB(*pLinearIn++);
    }
}



/*======================================================================*
    Scalar conversion from linear units to dB
    Returns: power in dBW
 *======================================================================*/
inline CSFloat32 dBToLinear
(
    CSFloat32 dB
)
{
    return static_cast<CSFloat32>(pow(10.0, dB/10.0));
}



/*======================================================================*
    Vector conversion from Watts to dBW
 *======================================================================*/
inline void dBToLinear
(
    CSUInt32         nElements,     // number of elements (vector length)
    const CSFloat32* pdBIn,      // [in] pointer to volts vector
    CSFloat32*       pLinearOut        // [out] pointer to results (can be same as input)
)
{
    for (CSUInt32 i=0; i<nElements; i++)
    {
        *pLinearOut++ = dBToLinear(*pdBIn++);
    }
}



/*======================================================================*
    From sinusoidal peak volts to RMS volts
 *======================================================================*/
inline CSFloat32 PeakToRMS
(
    CSFloat32 peakVolts
)
{
    return peakVolts * ONE_OVER_SQRT_2_FLOAT;
}



/*======================================================================*
    From sinusoidal RMS volts to peak volts
 *======================================================================*/
inline CSFloat32 RMSToPeak
(
    CSFloat32 RMSVolts
)
{
    return RMSVolts * SQRT_2_FLOAT;
}



/*======================================================================*
    DegToRad
 *======================================================================*/
inline CSFloat32 DegToRad
(
    CSFloat32 valueDeg
)
{
    return valueDeg * RAD_PER_DEG;
}



/*======================================================================*
    RadToDeg
 *======================================================================*/
inline CSFloat32 RadToDeg
(
    CSFloat32 valueRad
)
{
    return valueRad * DEG_PER_RAD;
}



/*======================================================================*
    Hz to KHz
 *======================================================================*/
inline CSFloat64 HzToKHz
(
    CSFloat64 valueHz
)
{
    return valueHz * 1e-3;
}



/*======================================================================*
    Hz to MHz
 *======================================================================*/
inline CSFloat64 HzToMHz
(
    CSFloat64 valueHz
)
{
    return valueHz * 1e-6;
}



/*======================================================================*
    Hz to GHz
 *======================================================================*/
inline CSFloat64 HzToGHz
(
    CSFloat64 valueHz
)
{
    return valueHz * 1e-9;
}



/*======================================================================*
    KHz to Hz
 *======================================================================*/
inline CSFloat64 KHzToHz
(
    CSFloat64 valueKHz
)
{
    return valueKHz * 1e3;
}



/*======================================================================*
    KHz to Hz
 *======================================================================*/
inline CSFloat64 KHzToMHz
(
    CSFloat64 valueKHz
)
{
    return valueKHz * 1e-3;
}



/*======================================================================*
    KHz to GHz
 *======================================================================*/
inline CSFloat64 KHzToGHz
(
    CSFloat64 valueKHz
)
{
    return valueKHz * 1e-6;
}



/*======================================================================*
    MHz to Hz
 *======================================================================*/
inline CSFloat64 MHzToHz
(
    CSFloat64 valueMHz
)
{
    return valueMHz * 1e6;
}



/*======================================================================*
    MHz to KHz
 *======================================================================*/
inline CSFloat64 MHzToKHz
(
    CSFloat64 valueMHz
)
{
    return valueMHz * 1e3;
}



/*======================================================================*
    MHz to GHz
 *======================================================================*/
inline CSFloat64 MHzToGHz
(
    CSFloat64 valueMHz
)
{
    return valueMHz * 1e-3;
}



/*======================================================================*
    GHz to Hz
 *======================================================================*/
inline CSFloat64 GHzToHz
(
    CSFloat64 valueGHz
)
{
    return valueGHz * 1e9;
}



/*======================================================================*
    GHz to KHz
 *======================================================================*/
inline CSFloat64 GHzToKHz
(
    CSFloat64 valueGHz
)
{
    return valueGHz * 1e6;
}



/*======================================================================*
    GHz to MHz
 *======================================================================*/
inline CSFloat64 GHzToMHz
(
    CSFloat64 valueGHz
)
{
    return valueGHz * 1e3;
}



/*======================================================================*
    Sec to mS
 *======================================================================*/
inline CSFloat64 SecToMs
(
    CSFloat64 valueSec
)
{
    return valueSec * 1e3;
}



/*======================================================================*
    Sec to uS
 *======================================================================*/
inline CSFloat64 SecToUs
(
    CSFloat64 valueSec
)
{
    return valueSec * 1e6;
}



/*======================================================================*
    Sec to nS
 *======================================================================*/
inline CSFloat64 SecToNs
(
    CSFloat64 valueSec
)
{
    return valueSec * 1e9;
}



/*======================================================================*
    Sec to pS
 *======================================================================*/
inline CSFloat64 SecToPs
(
    CSFloat64 valueSec
)
{
    return valueSec * 1e12;
}



/*======================================================================*
    mS to Sec
 *======================================================================*/
inline CSFloat64 MsToSec
(
    CSFloat64 valueMs
)
{
    return valueMs * 1e-3;
}



/*======================================================================*
    mS to uS
 *======================================================================*/
inline CSFloat64 MsToUs
(
    CSFloat64 valueMs
)
{
    return valueMs * 1e3;
}



/*======================================================================*
    mS to nS
 *======================================================================*/
inline CSFloat64 MsToNs
(
    CSFloat64 valueMs
)
{
    return valueMs * 1e6;
}



/*======================================================================*
    mS to pS
 *======================================================================*/
inline CSFloat64 MsToPs
(
    CSFloat64 valueMs
)
{
    return valueMs * 1e9;
}



/*======================================================================*
    uS to Sec
 *======================================================================*/
inline CSFloat64 UsToSec
(
    CSFloat64 valueUs
)
{
    return valueUs * 1e-6;
}



/*======================================================================*
    uS to mS
 *======================================================================*/
inline CSFloat64 UsToMs
(
    CSFloat64 valueUs
)
{
    return valueUs * 1e-3;
}



/*======================================================================*
    uS to nS
 *======================================================================*/
inline CSFloat64 UsToNs
(
    CSFloat64 valueUs
)
{
    return valueUs * 1e3;
}



/*======================================================================*
    uS to pS
 *======================================================================*/
inline CSFloat64 UsToPs
(
    CSFloat64 valueUs
)
{
    return valueUs * 1e6;
}



/*======================================================================*
    nS to Sec
 *======================================================================*/
inline CSFloat64 NsToSec
(
    CSFloat64 valueNs
)
{
    return valueNs * 1e-9;
}



/*======================================================================*
    nS to mS
 *======================================================================*/
inline CSFloat64 NsToMs
(
    CSFloat64 valueNs
)
{
    return valueNs * 1e-6;
}



/*======================================================================*
    nS to uS
 *======================================================================*/
inline CSFloat64 NsToUs
(
    CSFloat64 valueNs
)
{
    return valueNs * 1e-3;
}



/*======================================================================*
    nS to pS
 *======================================================================*/
inline CSFloat64 NsToPs
(
    CSFloat64 valueNs
)
{
    return valueNs * 1e3;
}



/*======================================================================*
    pS to Sec
 *======================================================================*/
inline CSFloat64 PsToSec
(
    CSFloat64 valuePs
)
{
    return valuePs * 1e-12;
}



/*======================================================================*
    pS to mS
 *======================================================================*/
inline CSFloat64 PsToMs
(
    CSFloat64 valuePs
)
{
    return valuePs * 1e-9;
}



/*======================================================================*
    pS to uS
 *======================================================================*/
inline CSFloat64 PsToUs
(
    CSFloat64 valuePs
)
{
    return valuePs * 1e-6;
}



/*======================================================================*
    pS to nS
 *======================================================================*/
inline CSFloat64 PsToNs
(
    CSFloat64 valuePs
)
{
    return valuePs * 1e-3;
}



/*======================================================================*
    Scalar conversion from Watts to dBm
    Returns: power in dBm
 *======================================================================*/
inline CSFloat32 WattsTodBm
(
    CSFloat32 watts
)
{
// convert watts to milliwatts, convert linear to db
    return LinearTodB(1000.0f * watts);
}



/*======================================================================*
    Vector conversion from Watts to dBm
 *======================================================================*/
inline void WattsTodBm
(
    CSUInt32         nElements,     // number of elements (vector length)
    const CSFloat32* pWattsIn,      // [in] pointer to watts vector
    CSFloat32*       pdBmOut        // [out] pointer to results (can be same as input)
)
{
    for (CSUInt32 i=0; i<nElements; i++)
    {
        *pdBmOut++ = WattsTodBm(*pWattsIn++);
    }
}



/*======================================================================*
    Scalar conversion from Watts to Volts taking impedance into account
    WARNING: the volts returned are RMS volts.
    WARNING: the volts returned are RMS volts.
    WARNING: the volts returned are RMS volts.
    Returns: Volts RMS
 *======================================================================*/
inline CSFloat32 WattsToVolts
(
    CSFloat32 watts,
    CSFloat32 ohms
)
{
// watts = volts * volts / ohms
    return (CSFloat32)(sqrt(watts * ohms));
}



/*======================================================================*
    Scalar conversion from Volts to Watts assuming a 1 ohm impedance
    WARNING: the volts returned are RMS volts.
    WARNING: the volts returned are RMS volts.
    WARNING: the volts returned are RMS volts.
    Returns: Volts RMS
 *======================================================================*/
inline CSFloat32 WattsToVolts
(
    CSFloat32 watts                 // [in] volts
)
{
    return WattsToVolts(watts, 1);
}



/*======================================================================*
    Scalar conversion from Volts to Watts taking impedance into account
    WARNING: the volts are assumed to be RMS volts!
    WARNING: the volts are assumed to be RMS volts!
    WARNING: the volts are assumed to be RMS volts!
    Returns: power in Watts
 *======================================================================*/
inline CSFloat32 VoltsToWatts
(
    CSFloat32 voltsRMS,
    CSFloat32 ohms
)
{
// watts = volts * volts / ohms
    return voltsRMS * voltsRMS / ohms;
}



/*======================================================================*
    Scalar conversion from Volts to Watts assuming a 1 ohm impedance
    WARNING: the volts are assumed to be RMS volts!
    WARNING: the volts are assumed to be RMS volts!
    WARNING: the volts are assumed to be RMS volts!
    Returns: power in Watts
 *======================================================================*/
inline CSFloat32 VoltsToWatts
(
    CSFloat32 voltsRMS
)
{
    return VoltsToWatts(voltsRMS, 1);
}



/*======================================================================*
    Vector conversion from Volts to Watts taking impedance into account
    WARNING: for sinusoids, the volts are assumed to be RMS volts!
    WARNING: for sinusoids, the volts are assumed to be RMS volts!
    WARNING: for sinusoids, the volts are assumed to be RMS volts!
 *======================================================================*/
inline void VoltsToWatts
(
    CSUInt32         nElements,     // number of elements (vector length)
    const CSFloat32* pVoltsRMSIn,   // [in] pointer to volts RMS vector
    CSFloat32*       pWattsOut,     // [out] pointer to results (can be same as input)
    CSFloat32        ohms
)
{
    for (CSUInt32 i=0; i<nElements; i++)
    {
        *pWattsOut++ = VoltsToWatts(*pVoltsRMSIn++, ohms);
    }
}



/*======================================================================*
    Vector conversion from Volts to Watts assuming a 1 ohm impedance
    WARNING: for sinusoids, the volts are assumed to be RMS volts!
    WARNING: for sinusoids, the volts are assumed to be RMS volts!
    WARNING: for sinusoids, the volts are assumed to be RMS volts!
 *======================================================================*/
inline void VoltsToWatts
(
    CSUInt32         nElements,     // number of elements (vector length)
    const CSFloat32* pVoltsRMSIn,   // [in] pointer to volts RMS vector
    CSFloat32*       pWattsOut      // [out] pointer to results (can be same as input)
)
{
    VoltsToWatts(nElements, pVoltsRMSIn, pWattsOut, 1);
}



/*======================================================================*
    Scalar conversion from Volts to dBW taking impedance into account
    WARNING: for sinusoids, the volts are assumed to be RMS volts!
    WARNING: for sinusoids, the volts are assumed to be RMS volts!
    WARNING: for sinusoids, the volts are assumed to be RMS volts!
    Returns: power in dBW
 *======================================================================*/
inline CSFloat32 VoltsTodBW
(
    CSFloat32 voltsRMS,
    CSFloat32 ohms
)
{
// convert volts to watts, convert linear to db
    return LinearTodB(VoltsToWatts(voltsRMS, ohms));
}



/*======================================================================*
    Scalar conversion from Volts to dBW assuming a 1 ohm impedance
    WARNING: for sinusoids, the volts are assumed to be RMS volts!
    WARNING: for sinusoids, the volts are assumed to be RMS volts!
    WARNING: for sinusoids, the volts are assumed to be RMS volts!
    Returns: power in dBW
 *======================================================================*/
inline CSFloat32 VoltsTodBW
(
    CSFloat32 voltsRMS
)
{
    return VoltsTodBW(voltsRMS, 1);
}



/*======================================================================*
    Vector conversion from Volts to dBW taking impedance into account
    WARNING: for sinusoids, the volts are assumed to be RMS volts!
    WARNING: for sinusoids, the volts are assumed to be RMS volts!
    WARNING: for sinusoids, the volts are assumed to be RMS volts!
 *======================================================================*/
inline void VoltsTodBW
(
    CSUInt32         nElements,     // number of elements (vector length)
    const CSFloat32* pVoltsRMSIn,   // [in] pointer to volts RMS vector
    CSFloat32*       pdBWOut,       // [out] pointer to results (can be same as input)
    CSFloat32        ohms
)
{
    for (CSUInt32 i=0; i<nElements; i++)
    {
        *pdBWOut++ = VoltsTodBW(*pVoltsRMSIn++, ohms);
    }
}



/*======================================================================*
    Vector conversion from Volts to dBW assuming a 1 ohm impedance
    WARNING: for sinusoids, the volts are assumed to be RMS volts!
    WARNING: for sinusoids, the volts are assumed to be RMS volts!
    WARNING: for sinusoids, the volts are assumed to be RMS volts!
 *======================================================================*/
inline void VoltsTodBW
(
    CSUInt32         nElements,     // number of elements (vector length)
    const CSFloat32* pVoltsRMSIn,   // [in] pointer to volts RMS vector
    CSFloat32*       pdBWOut        // [out] pointer to results (can be same as input)
)
{
    VoltsTodBW(nElements, pVoltsRMSIn, pdBWOut, 1);
}



/*======================================================================*
    Scalar conversion from Volts to dBm taking impedance into account
    WARNING: for sinusoids, the volts are assumed to be RMS volts!
    WARNING: for sinusoids, the volts are assumed to be RMS volts!
    WARNING: for sinusoids, the volts are assumed to be RMS volts!
    Returns: power in dBm
 *======================================================================*/
inline CSFloat32 VoltsTodBm
(
    CSFloat32 voltsRMS,
    CSFloat32 ohms
)
{
// convert volts to watts, convert watts to dbm
    return WattsTodBm(VoltsToWatts(voltsRMS, ohms));
}



/*======================================================================*
    Scalar conversion from Volts to dBm assuming a 1 ohm impedance
    WARNING: for sinusoids, the volts are assumed to be RMS volts!
    WARNING: for sinusoids, the volts are assumed to be RMS volts!
    WARNING: for sinusoids, the volts are assumed to be RMS volts!
    Returns: power in dBm
 *======================================================================*/
inline CSFloat32 VoltsTodBm
(
    CSFloat32 voltsRMS
)
{
    return VoltsTodBm(voltsRMS, 1);
}



/*======================================================================*
    Vector conversion from Volts to dBm taking impedance into account
    WARNING: for sinusoids, the volts are assumed to be RMS volts!
    WARNING: for sinusoids, the volts are assumed to be RMS volts!
    WARNING: for sinusoids, the volts are assumed to be RMS volts!
 *======================================================================*/
inline void VoltsTodBm
(
    CSUInt32         nElements,     // number of elements (vector length)
    const CSFloat32* pVoltsRMSIn,   // [in] pointer to volts vector
    CSFloat32*       pdBmOut,       // [out] pointer to results (can be same as input)
    CSFloat32        ohms
)
{
    for (CSUInt32 i=0; i<nElements; i++)
    {
        *pdBmOut++ = VoltsTodBm(*pVoltsRMSIn++, ohms);
    }
}



/*======================================================================*
    Vector conversion from Volts to dBm assuming a 1 ohm impedance
    WARNING: for sinusoids, the volts are assumed to be RMS volts!
    WARNING: for sinusoids, the volts are assumed to be RMS volts!
    WARNING: for sinusoids, the volts are assumed to be RMS volts!
 *======================================================================*/
inline void VoltsTodBm
(
    CSUInt32         nElements,     // number of elements (vector length)
    const CSFloat32* pVoltsRMSIn,   // [in] pointer to volts RMS vector
    CSFloat32*       pdBmOut        // [out] pointer to results (can be same as input)
)
{
    VoltsTodBm(nElements, pVoltsRMSIn, pdBmOut, 1);
}



/*======================================================================*
    Scalar conversion from Watts to dBW
    Returns: power in dBW
 *======================================================================*/
inline CSFloat32 WattsTodBW
(
    CSFloat32 watts
)
{
    return LinearTodB(watts);
}



/*======================================================================*
    Vector conversion from Watts to dBW
 *======================================================================*/
inline void WattsTodBW
(
    CSUInt32         nElements,     // number of elements (vector length)
    const CSFloat32* pWattsIn,      // [in] pointer to volts vector
    CSFloat32*       pdBWOut        // [out] pointer to results (can be same as input)
)
{
    for (CSUInt32 i=0; i<nElements; i++)
    {
        *pdBWOut++ = WattsTodBW(*pWattsIn++);
    }
}



/*======================================================================*
    Scalar conversion from dBm to Watts
    Returns: power in Watts
 *======================================================================*/
inline CSFloat32 dBmToWatts
(
    CSFloat32 dBm
)
{
// convert dbm to linear (milliwatts), convert milliWatts to watts
    return dBToLinear(dBm) / 1000.0f;
}




/*======================================================================*
    Conversion from Volts to dBV.
 *======================================================================*/
inline CSFloat32 VoltsTodBV
(
    CSFloat32 volts
)
{
// dBV = 10 * log(volts * volts) = 20 * log(volts)
    return 2.0f * LinearTodB((CSFloat32)fabs(volts));
}



/*======================================================================*
    Conversion from dBV to Volts.
 *======================================================================*/
inline CSFloat32 dBVToVolts
(
    CSFloat32 dBV
)
{
// dBV = 10 * log(volts * volts) = 20 * log(volts)
// volts = 10 ^ (dBV/20)
    return dBToLinear(dBV/2.0f);
}




/*======================================================================*
    Conversion from Volts-squared to dBV.
 *======================================================================*/
inline CSFloat32 VoltsSquaredTodBV
(
    CSFloat32 voltsSquared
)
{
// dBV = 10 * log(volts * volts) = 10 * log(voltsSquared)
    return LinearTodB((CSFloat32)fabs(voltsSquared));
}





// ==================================================================================
// ==================================================================================
// ==================================================================================
// ==================================================================================
// ================= test code  =====================================================
// ==================================================================================
// ==================================================================================
// ==================================================================================



// #define TEST_TEST_TEST_THIS_THANG
#ifdef TEST_TEST_TEST_THIS_THANG

static void CSConvertTest()
{
    CSFloat32 volts, ohms, watts, dbm, wattss[3], dbms[3];


    watts = (float)1e-3;
    dbm = WattsTodBm(watts); // should be 0


    wattss[0] = (float)1e-4;
    wattss[1] = (float)1e-3;
    wattss[2] = (float)1e-2;
    /*======================================================================*
        Vector conversion from Watts to dBm
     *======================================================================*/
    WattsTodBm(3, wattss, dbms);

    dbm = dbms[0]; // -10
    dbm = dbms[1]; //  0
    dbm = dbms[2]; // +10



    dbm = 0;
    watts = dBmToWatts(dbm); // 1e-3



    ohms = 2;
    watts = 2;
    volts = WattsToVolts(watts, ohms); // 2.0
    volts = WattsToVolts(watts); // 1.414

    ohms = 2;
    volts = 2;
    watts = VoltsToWatts(volts, ohms); // 2.0
    watts = VoltsToWatts(volts); // 4.0



    dbms[0] = 1;
    dbms[1] = 2;
    dbms[2] = 4;
    ohms = 2;
    VoltsToWatts(3, dbms, wattss, ohms);
    watts = wattss[0]; // 0.5
    watts = wattss[1]; // 2.0
    watts = wattss[2]; // 8.0


    VoltsToWatts(3, dbms, wattss);
    watts = wattss[0]; // 1.0
    watts = wattss[1]; // 4.0
    watts = wattss[2]; // 16.0

    volts = 2;
    ohms = 2;
    dbm = VoltsTodBW(volts, ohms); // should be 3.01
    dbm = VoltsTodBW(volts);       // should be 6.02


    wattss[0] = 1;
    wattss[1] = 2;
    wattss[2] = 4;
    ohms = 2;
    VoltsTodBW(3, wattss, dbms, ohms);
    dbm = dbms[0]; // -3.01
    dbm = dbms[1]; //  3.01
    dbm = dbms[2]; //  9.03

    VoltsTodBW(3, wattss, dbms);
    dbm = dbms[0]; // 0.0
    dbm = dbms[1]; // 6.02
    dbm = dbms[2]; // 12.04





    watts = 2;
    dbm = WattsTodBW(watts); // 3.01

    wattss[0] = 1;
    wattss[1] = 2;
    wattss[2] = 4;
    WattsTodBW(3, wattss, dbms);
    dbm = dbms[0]; // 0.0
    dbm = dbms[1]; // 3.01
    dbm = dbms[2]; // 6.02



    volts = 1;
    ohms = 2;
    dbm = VoltsTodBm(volts, ohms); // 26.9
    dbm = VoltsTodBm(volts);       // 30.0


    wattss[0] = 1;
    wattss[1] = 2;
    wattss[2] = 4;
    ohms = 2;
    VoltsTodBm(3, wattss, dbms, ohms);
    dbm = dbms[0]; // 23.9
    dbm = dbms[1]; // 33.01
    dbm = dbms[2]; // 39.03



    VoltsTodBm(3, wattss, dbms);
    dbm = dbms[0]; // 30.0
    dbm = dbms[1]; // 36.02
    dbm = dbms[2]; // 42.04

} // CSConvertTest

#endif // TEST_TEST_TEST_THIS_THANG






#endif   // ifndef Convert_H

