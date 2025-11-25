/*******************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                *
*   This computer program includes Confidential, Proprietary       *
*   Information and is a trade secret of LTX-Credence.             *
*   LTX-Credence grants you a license to modify, copy, and use the *
*   code for your internal purposes only.  All other use,          *
*   exploitation, disclosure, and/or reproduction is prohibited    *
*   unless authorized in writing by an officer of LTX-Credence.    *
*   All Rights Reserved.                                           *
*   LTX-Credence Corporation provides no warranty and assumes no   *
*   liability for any defects that may be included in this code,   *
*   your use of the code, or the results of your use of this code, *
*   either direct or indirect.  In no event will LTX-Credence be   *
*   liable to you for any loss, claim, or damages arising out of   *
*   or relating in any way to your use of the code.                *
\*******************************************************************/


/////////////////////////////////////////////////////////////////////////////////////
/// \file     vis72_vi_cal_resistors.cpp
/// \brief    VIS72 VI Calibration Resistors
/// 
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <sstream>
#include "vis72_vi_cal.h"
#include "vi/support/pmvi/idriver/vis72_vi_cal_support.h"   // for cal support functions

// These header files include various API's useful for diagnostics.
#include <stdarg.h>
#include <stdexcept>

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_VIS72;

LTXC::DCVAPI::DiagStatus VIS72_VI_cal::Calibrate_Resistors()
{
    PinML pins;
    LTXC::DCVAPI::DiagStatus calstatus = DIAGSTATUS_PASS;
    
    DLOG::DLogTestTitle("PMVI Resistor Calibration", m_Param_TN_START, m_Param_TN_END);
    
    // Measure all the resistors
    MeasureResistors();

    DCVSelectMode(SELECT_PER_CALSEGMENT);
    DCVSelectFirstPins(pins);   
    
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    for(utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
    {
        const int slotnr = (*pinIter).GetBoardSlot();
        const int channr = (*pinIter).GetBoardChannel();
        int calbus = int(channr / 24.0);

        LTXC::Cosmos::ArrayOfDouble res_arr;
        GetMeasuredResValuesByCalSeg(slotnr, calbus, res_arr);
        
        for(int rid = 0; rid < VIS72::CAL::CAL_NUM_RANGES_RESISTORS; ++rid)
        {
            double expected = VIS72::CAL::CAL_RESISTORS_Defaultl[rid];
            double measured = res_arr[rid];

            std::ostringstream tname;
            tname << "Calibrate Resistor " << expected << " Ohm";

            // Datalog MV0 gain
            if(!DLOG::DLog(
                    TN_OFFSET_RES + rid, 
                    slotnr, 
                    channr, 
                    measured, 
                    expected,
                    expected * 0.98, // 2% 
                    expected * 1.02, // 2%
                    DLOG::DLOG_SCALE_AUTO, 
                    DLOG::DLOG_UNIT_OHM, 
                    tname.str().c_str()))
            {
                // set default value back as result on failed result
                res_arr[rid] = expected;
                // set fail for this slot
                SetResistor_Fail(slotnr);
                calstatus = DIAGSTATUS_FAIL;
            }
        }

        VIS72_VI_CAL_SUPPORT::AccessCalValues(
                slotnr,
                0,
                VIS72::CAL::CAL_STRUCT_RESISTORS,
                (VIS72::CAL::CAL_RANGE_INDEX)calbus,
                res_arr,
                true);
    }
    
    return calstatus;
}


