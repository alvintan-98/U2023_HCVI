/*************************************************************************\
 * (c) Copyright 2021, Cohu, Inc.                                          *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: PSM5_GX1StabilizeTemperature.cpp
//
// Purpose: Waiting task until the PE temperature is stabled.
//
// History:
//    09/03/2021
//         Created
//
//////////////////////////////////////////////////////////////////////////

#include "PSM_TestID_Registry.h"
#include "PSM5_CLIPONTemperatureSensor.h"               // class definition.
#include "UDSDiagSupport.h"
#include "SYSTEMDiag.h"                      // for UTL_SYSTEMDIAG
#include "UnisonDlog.h"
#include "dev/Clipon_DcvUtil.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace UTL;

// We are not able to use the common test to perform the temperature test here,
// because the Tuxedo board has one temperature sensor.
LTXC::DCVAPI::DiagStatus PSM5_CLIPONTemperatureSensor::Execute(const utl_IPinML& pinsToTest)
{
    int testID = 0;

    DCV::GenericDlog::useRegistry(PSM_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    double expected_out_data(35.0);
    double lo_out_limit(15.0);
    double hi_out_limit(55.0);

    DiagSupportLib::GetTaskLimits("OUTLET_LIM", expected_out_data, lo_out_limit, hi_out_limit,
                                  expected_out_data, lo_out_limit, hi_out_limit);

    std::set <int >slotsToTest;
    utl_IPinML clipon_iPins = utl_IPinML::NullIPinML();
    Clipon_DcvUtil::getCliponTestPins(pinsToTest, clipon_iPins);
    for (utl_IPinMLIter iPinsIter = clipon_iPins.Begin(); !iPinsIter.End(); iPinsIter++)
    {
        int slotNum = (*iPinsIter).GetBoardSlot();
        slotsToTest.insert(slotNum); // Ok to insert the same slot more than once
    }

    std::set <int > ::iterator slot_iter;
    for (slot_iter = slotsToTest.begin(); slot_iter != slotsToTest.end(); )
    {
        int slot = (*slot_iter++);

        FloatS temperature;

        std::ostringstream dlogComment;
        dlogComment << "Temperature sensor ";

        temperature = UTL_SYSTEMDIAG::GetTempSensor(slot, 1, expected_out_data);
        DCV::GenericDlog::DLog(testID, slot, 0, temperature,
                               expected_out_data, lo_out_limit, hi_out_limit, DCV::DLOG_SCALE_NONE,
                               DCV::DLOG_UNIT_DEGREE, dlogComment.str().c_str(), 1);

    } // slot loop

    return DIAGSTATUS_DONE;
};

