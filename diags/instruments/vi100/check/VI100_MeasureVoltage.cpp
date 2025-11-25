/*************************************************************************\
* (c) Copyright 2021-2022, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_MeasureVoltage.cpp
//
// Purpose:
// Measure Voltage Checker 
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "dev/PinGroupFilter.h"
#include "VI100_MeasureVoltage.h"
#include "config/phx_vi100/VI100Globals.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // for GenericDlog::
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"            // VI100 registers
#include "../check/VI100_Check_TestID_Registry.h"
#include "../common/VI100_DiagUtil.h"
#include "dev/PinSupport.h"
#include "support_lib/vi100/config/vi100CalData.h"
#include <cfloat> 
#include <math.h>
#include <iomanip>
#include "UnisonDiag.h"
#include "include/DCVBase.h"


using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace std;
using namespace DCV;
using namespace DCVAPI;

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_MeasureVoltage::Execute(const utl_IPinML& iPins)
{
    UTL::PinML msrPins;
    utl_IPinML msriPins;
    
    UTL::PinML srcPins; // one pin per seg
    utl_IPinML srciPins;
    
    int numTestPoints(3);
    double const chkPoints[7][3] = {
        { -1.250, 0.0, 1.250  },
        { -2.500, 0.0, 2.500  },
        { -5.000, 0.0, 5.000  },
        { -10.00, 0.0, 10.00  },
        { -25.00, 0.0, 25.00  },
        { -45.00, 0.0, 50.00  },
        { -45.00, 0.0, 100.0  },
    };
    
    
    VI100_DcvUtil::getAPins(iPins, msrPins, msriPins);
    VI100_DcvUtil::getOnePinPerSegment(msriPins, srcPins, srciPins);

    PinML msrOnlyPins(msrPins-srcPins);
    utl_IPinML msrOnlyiPins(UTL_GetInternalPinML(msrOnlyPins));
    
    bool testPassed = true;
    int verbose = 0;
    int samples = 0;
    double selectRange = 0.0;
    double clamps = 0.005;
    double selectBWRange = 20000;
    
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("SelectRange", selectRange);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("Clamps", clamps);
    DiagSupportLib::GetCharParameter("SelectBWRange", selectBWRange);
    
    
    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    VI.Initialize(msrPins);
    VI.SetClampsV(msrOnlyPins, 1.25, -1.25);    
    
    // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
    VI.SetClampsI(msrPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
    VI.SetMeasureIRange(msrPins, VI100_DcvUtil::r500nA);
    VI100_DcvUtil::ConnectVI100CalResistor(msriPins, 0.5, VI100_DcvUtil::DISCONNECT, VI100_DcvUtil::HS_CAL_RLOAD);
    VI100_DcvUtil::ConnectKelvinSwitches(srciPins, VI100_DcvUtil::HS_LS, VI100_DcvUtil::DISCONNECT);
    VI100_DcvUtil::ConnectKelvinSwitches(srciPins , VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
    VI100_DcvUtil::ConnectChannelSwitches(srciPins,  VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL | VI100_DcvUtil::HF_CAL, VI100_DcvUtil::CONNECT);//C1
    
    VI.Gate(msrOnlyPins, VI_GATE_OFF_HIZ);
    if (msrOnlyiPins.GetNumPins() != 0) {                   
      VI100_DcvUtil::ConnectChannelSwitches(msrOnlyiPins, VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL | VI100_DcvUtil::HF_CAL, VI100_DcvUtil::CONNECT);//C2-32
      VI100_DcvUtil::ConnectKelvinSwitches(msrOnlyiPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);//C2-32
    }
    
    for(unsigned int vrng = 0; vrng < PHX_VI100::MAX_MV_RANGES; ++vrng) {
      if((selectRange != 0) && (VI100_DcvUtil::MVRanges[vrng] != selectRange))
        continue;

      double vforce(0.0);
      FloatM1D measureM1D(msrPins.GetNumPins());
      FloatM simM = (float) vforce;
 
      VI.SetMeasureSamples(msrPins, samples);
      VI.SetBandwidth(msrOnlyPins, 80e3);
      VI.SetMeasureVRange(msrOnlyPins, VI100_DcvUtil::MVRanges[vrng]);
      double vClampMax = VI100_DcvUtil::MVRanges[vrng];
      double vClampMin = -VI100_DcvUtil::MVRanges[vrng];
      if(vClampMin <= -45)
          vClampMin = -45;
      VI.Force(msrOnlyPins, VI_FORCE_I, 0.0, VI100_DcvUtil::r50uA, VI100_DcvUtil::MVRanges[vrng], vClampMax, vClampMin, UTL_VOID);                   

      VI.SetMeasureIRange(srcPins, 5_mA);
      VI.SetClampsI(srcPins, clamps, -clamps);
      VI.SetBandwidth(srcPins, selectBWRange);
      VI.Gate(msrPins, VI_GATE_ON);

      stringstream limitName;
      double dummyVar(0.0);
      double tolerance(0.0);

      DiagSupportLib::GetTaskLimits("Tolerance", dummyVar, dummyVar, tolerance, 0.0, 0.0, 0.0);

      for(int tp = 0; tp < numTestPoints; tp++) {
        vforce = chkPoints[vrng][tp];
        VI.ForceV(srcPins, vforce);
#ifdef DEBUG_DELAY
        Cosmos::MicroSecDelay::wait(3000);//3ms delay
#endif
        VI.MeasureVAverage(msrPins, measureM1D, simM);

        double tpMVRangeExpect(vforce);
        double tpMVRangeLoLim(0);
        double tpMVRangeHiLim(0);
        tpMVRangeLoLim = vforce - (VI100_DcvUtil::MVRanges[vrng] * tolerance);
        tpMVRangeHiLim = vforce + (VI100_DcvUtil::MVRanges[vrng] * tolerance);

        std::stringstream tpMVRangeDlogMsg;
        tpMVRangeDlogMsg << "TP " << vforce << "V " << "ADC MV " << VI100_DcvUtil::MVRanges[vrng] << "V Range";
        int tpLogId(vrng * 1000 + 1000000 + tp * 10);
        
        if(VI100_DcvUtil::isSim())
            measureM1D[SITE_1] = tpMVRangeExpect;

        // dlog
        testPassed &= VI100_DcvUtil::DLog(
            /* testID    */ tpLogId,
            /* utl_IPinML*/ msriPins,
            /* FloatS1D  */ measureM1D[SITE_1],
            /* expected  */ tpMVRangeExpect,
            /* loLim     */ tpMVRangeLoLim,
            /* hiLim     */ tpMVRangeHiLim,
            /* scaling   */ DCV::DLOG_SCALE_NONE,
            /* units     */ DCV::DLOG_UNIT_VOLT,
            /* comment   */ tpMVRangeDlogMsg.str().c_str(),
            /* numDigits */ DCV::DlogDefaultPrecision,
            /*           */ DCV::STDF_RATIO_LINEAR);

       } // for tp loop
    } // for mv loop

    // Disconnect Switches
    VI.Gate(srcPins, VI_GATE_OFF_LOZ);
    // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
    VI.SetClampsI(msrPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
    VI.SetMeasureIRange(msrPins, VI100_DcvUtil::r500nA);

    if (msrOnlyiPins.GetNumPins() != 0) {                   
        VI100_DcvUtil::ConnectKelvinSwitches(msrOnlyiPins, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);//C2-32
        VI100_DcvUtil::ConnectChannelSwitches(msrOnlyiPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);//C2-32
        VI.Gate(msrOnlyPins, VI_GATE_OFF_HIZ);
        Cosmos::MicroSecDelay::wait(3000);//3ms delay
    }
    VI100_DcvUtil::ConnectChannelSwitches(srciPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);//C1
    VI.Gate(msrPins, VI_GATE_OFF_LOZ);
           
    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_MeasureVoltage::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}

// ---------------------------------------------------------------------------
