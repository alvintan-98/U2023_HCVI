/****************************************************************************\
* (c) Copyright 2019-2020, Cohu, Inc.                                        *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of Cohu. Unless otherwise agreed to in writing         *
*   by Cohu, you have no license to use or exploit this program, and         *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of Cohu. All Rights Reserved.                   *
\****************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: WDSP_PowerMonitorTest.cpp
//
// Purpose: Tests differeint power voltages using the power sequencer.
//
// History:
//          02/07/2019 Eric Lau  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "WDSP_Check_TestID_Registry.h"    // for WDSP_ck_Registry
#include "WDSP_PowerMonitorTest.h"
#include "UDSDiagSupport.h"
#include "testerbus/manager/TesterBusIf.h"        // for Core::TesterBusIf
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"  //for SegmentRsrcIter
#include "testerbus/resource/RsrcItemIter.h"     //for RsrcItemIter 
#include "instrument_generic/generic/Instrument.h" // Resource::Instrument
#include "SYSTEMDiag.h"                      // for UTL_SYSTEMDIAG
#include "UnisonDlog.h"
#include "dev/DcvPowerMonitor.h"
#include "dev/PinGroupFilter.h"
#include "XDB/Phoenix/derived/registers/WDSP_DIG.h"
#include "XDB/Phoenix/derived/registers/CPIN_ONLY.h"
#include "EventBusTest.h"

using namespace UTL;
using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;    // for DLOG
using namespace Core;
using namespace LTXC::WDSP_DIG::SEG0;

namespace LTXC
{
    namespace Core
    {
        class Register;
    };
};

// ================================================================

namespace {
    // The limit values in this structure are initialized to at compile time.
    // The XML limits are filled in during Execute()

    // WDSP uses ADM1266
    // PM1 on WDSP
    dcvPwrMonChInfo wdspPM1BoardChannels[] =
    {       /* channel        name                        expected        loLim        hiLim     */ 
            /* =======       =======                      ========        =====        =====     */
        {        0,  /*VH1*/  "P9V6 @ VH1",                  9.60,        8.40,       11.52      },
        {        4,  /*VP1*/  "P0V9 @ VP1",                  0.90,        0.81,        0.99      },
        {        5,  /*VP2*/  "P1V1 @ VP2",                  1.10,        0.99,        1.21      },
        {        6,  /*VP3*/  "P1V2 @ VP3",                  1.20,        1.08,        1.32      },
        {        7,  /*VP4*/  "P1V5 @ VP4",                  1.50,        1.35,        1.65      },
        {        8,  /*VP5*/  "P1V8 @ VP5",                  1.80,        1.62,        1.98      },
        {        9,  /*VP6*/  "P2V5 @ VP6",                  2.50,        2.25,        2.75      },
        {        10, /*VP7*/  "P3V3 @ VP7",                  3.30,        2.97,        3.63      },
        {        11, /*VP8*/  "P3V3_HMCDIG @ VP8",           3.30,        2.97,        3.63      },
        {        12, /*VP9*/  "N4V0 @ VP9",                  4.00,        3.60,        4.40      },
        {        13, /*VP10*/ "P2V4A @ VP10",                2.40,        2.16,        2.64      },
        {        14, /*VP11*/ "P4V0A @ VP11",                4.00,        3.60,        4.40      },
        {        15, /*VP12*/ "P0V85 @ VP12",                0.85,       0.765,       0.935      },

    };

    // WDSP uses ADM1266
    // PM2 on WDSP
    dcvPwrMonChInfo wdspPM2BoardChannels[] =
    {       /* channel        name                          expected        loLim       hiLim       */ 
            /* =======       =======                        ========        =====       =====       */
        {        4,  /*VP1*/  "P1V8AS_1 @ VP1",                1.80,        1.62,        1.98       },
        {        5,  /*VP2*/  "P1V8AS_2 @ VP2",                1.80,        1.62,        1.98       },
        {        6,  /*VP3*/  "P2V5_AVDD3_1 @ VP3",            2.50,        2.25,        2.75       },
        {        7,  /*VP4*/  "P1V9_AVDD2_1 @ VP4",            1.90,        1.71,        2.09       },
        {        8,  /*VP5*/  "P0V975_AVDD1_1 @ VP5",         0.975,       0.877,       1.073       },
        {        9,  /*VP6*/  "P0V975_DVDD_1 @ VP6",          0.975,       0.877,       1.073       },
        {        10, /*VP7*/  "P0V9_MGTAVCC_1 @ VP7",          0.90,        0.81,        0.99       },
        {        11, /*VP8*/  "P2V5_AVDD3_2 @ VP8",            2.50,        2.25,        2.75       },
        {        12, /*VP9*/  "P1V9_AVDD2_2 @ VP9",            1.90,        1.71,        2.09       },
        {        13, /*VP10*/ "P0V975_AVDD1_2 @ VP10",        0.975,       0.877,       1.073       },
        {        14, /*VP11*/ "P0V975_DVDD_2 @ VP11",         0.975,       0.877,       1.073       },
        {        15, /*VP12*/ "P0V9_MGTAVCC_2 @ VP12",         0.90,        0.81,        0.99       },
        {        16, /*VP13*/ "N2V5A @ VP13",                  2.50,        2.25,        2.75       },

    };

    // WDSP uses ADM1266
    // PM3 on WDSP
    dcvPwrMonChInfo wdspPM3BoardChannels[] =
    {       /* channel        name                        expected        loLim       hiLim       */ 
            /* =======       =======                      ========        =====       =====       */
        {        4,  /*VP1*/  "P3V3A_1 @ VP1",               3.30,        2.97,        3.63       },
        {        5,  /*VP2*/  "P3V3A_2 @ VP2",               3.30,        2.97,        3.63       },
        {        6,  /*VP3*/  "P3V3A_10MHz @ VP3",           3.30,        2.97,        3.63       },
        {        7,  /*VP4*/  "N3V3A_1 @ VP4",               3.30,        2.97,        3.63       },
        {        8,  /*VP5*/  "N3V3A_2 @ VP5",               3.30,        2.97,        3.63       },
        {        9,  /*VP6*/  "P3V3A_BP @ VP6",              3.30,        2.97,        3.63       },
        {        10, /*VP7*/  "P1V2_MGTAVTT_1 @ VP7",        1.20,        1.08,        1.32       },
        {        11, /*VP8*/  "P1V2_MGTAVTT_2 @ VP8",        1.20,        1.08,        1.32       },

    };

    size_t sizeof_wdspPM1 = sizeof(wdspPM1BoardChannels) / sizeof(wdspPM1BoardChannels[0]);
    size_t sizeof_wdspPM2 = sizeof(wdspPM2BoardChannels) / sizeof(wdspPM2BoardChannels[0]);
    size_t sizeof_wdspPM3 = sizeof(wdspPM3BoardChannels) / sizeof(wdspPM3BoardChannels[0]);

    // PM1 on WDSP
    dcvPwrMonInfo wdspPM1BoardInfo = {
        /* partName      */ "ADM1266",
        /* busName       */ "CpiB2",    
        /* devAddr       */ 0x80,
        /* numOfChToTest */ sizeof_wdspPM1,
        /* channels      */ wdspPM1BoardChannels
    };

    // PM2 on WDSP
    dcvPwrMonInfo wdspPM2BoardInfo = {
        /* partName      */ "ADM1266",
        /* busName       */ "CpiB2",    
        /* devAddr       */ 0x82,
        /* numOfChToTest */ sizeof_wdspPM2,
        /* channels      */ wdspPM2BoardChannels
    };

    // PM3 on WDSP
    dcvPwrMonInfo wdspPM3BoardInfo = {
        /* partName      */ "ADM1266",
        /* busName       */ "CpiB2",    
        /* devAddr       */ 0x84,
        /* numOfChToTest */ sizeof_wdspPM3,
        /* channels      */ wdspPM3BoardChannels
    };

};

LTXC::DCVAPI::DiagStatus WDSP_PowerMonitorTest::Execute(const utl_IPinML& iPins)
{
    DCV::GenericDlog::useRegistry(WDSP_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    bool testPassed(true);

    const LTXC::Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    for (LTXC::Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) {
	int slot = slotItr.getSlotId();
	BoolS SlotValid(false);
	BoardInfoStruct SlotInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, slot, SlotValid);
	if ((SlotInfo.PartNumber == 1801) & (SlotInfo.Variation == 0)) { // PartNumber 1801 Rev00 will be deprecated. Will return test passed without testing.
	    std::cout << "WDSP Rev00 detected. Skipping Power Monitor Test." << std::endl;
	    char    message[128];
	    sprintf(message, "WDSP Rev00 detected. Skipping Power Monitor Test.");
	    GenericDlog::DLog(0, slot, 0, 0, 0, 0, 0, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, message );
	    return DCVAPI::DIAGSTATUS_PASS;
	}
    }

    if(iPins.GetNumPins() > 0) {
	GenericDlog::DLogSubtitle("Power Seq/Mon #1 @ Address 0x80");
	testPassed &= DcvPowerMonitor::doPowerMonitorTest(wdspPM1BoardInfo, iPins);
	GenericDlog::DLogSubtitle("Power Seq/Mon #2 @ Address 0x82");
	testPassed &= DcvPowerMonitor::doPowerMonitorTest(wdspPM2BoardInfo, iPins);
	GenericDlog::DLogSubtitle("Power Seq/Mon #3 @ Address 0x84");
	testPassed &= DcvPowerMonitor::doPowerMonitorTest(wdspPM3BoardInfo, iPins);
    }

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
};

