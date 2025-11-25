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
// Module: WDSP_DigJesdLaneClockTest.cpp
//
// Purpose: Tests the frequency counter of the DIG using the internal counter. 
//
// History:
//          04/10/2019 Eric Lau  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "WDSP_DigJesdLaneClockTest.h"
#include "config/icpi_wdsp/WDSPGlobals.h"                         // for MAX_CHANNELS_PER_SEGMENT
#include "support_lib/wdsp_dig/WDSPConfigSupport.h"
#include "support_lib/wdsp_dig/WDSPDDSSupport.h"
#include "support_lib/wdsp_dig/WDSPSupport.h"
#include "instrument_generic/generic/Instrument.h"
#include "dev/PinGroupFilter.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "DcvDlogControl.h"                                       // for DcvDlogControl::SetStdfEnable
#include "UDSDiagSupport.h"                                       // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                          // for GenericDlog::
#include "XDB/Phoenix/derived/registers/WDSP_DIG.h"                   // WDSP registers
#include "WDSP_Check_TestID_Registry.h"                           // for WDSP_ck_Registry
#include "../common/WDSP_DiagUtil.h"
#include "include/dev/UnisonDriver.h"
#include "include/dev/UTLDriver.h"
#include "include/dev/UTLDriverManager.h"
#include "include/unit_test/LtxUtso.h"

using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace DCVAPI;
using namespace WDSP_DIG;
using namespace WDSP_DIG::SEG1::SAIL;

namespace
{
    // return true if on simulator
    bool isSim()
    {
        static bool isSim = Core::TesterBusIf::isSimMode();
        return isSim;
    }

    int getChannelToLog(int instrumentRelativeId)
    {
        return (WDSPConfigSupport::getDspRelChannelId(instrumentRelativeId));
    }

}

LTXC::DCVAPI::DiagStatus WDSP_DigJesdLaneClockTest::Execute(const utl_IPinML& iPins)
{
    UTL_DRIVER_MANAGER *dspMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    UTL_PROPERTY_MANAGER *dspPM = dspMgr->GetDriver(UTL_DRIVER_NAME_WDSP_DIG)->GetPropertyManager();    
    UTL_DELAY_MANAGER *delayMgr = UTL_DELAY_MANAGER::GetDelayManager();
    utl_IPinML digAiPins;
    PinML digAPins;
    bool testPassed = true;
    char    message[128];
    unsigned int windowSize(0), measSamples(0);
    DcvDlogControl::SetStdfEnable(false);
    double expectMin(0), lowMin(0), highMin(0), expectMax(0), lowMax(0), highMax(0), measFreq(0);
    double windowLSB = 640.0e-9;
    DiagSupportLib::GetTaskLimits("FreqMin", expectMin, lowMin, highMin, 225.0e6, 224.888e6, 225.112e6);
    DiagSupportLib::GetTaskLimits("FreqMax", expectMax, lowMax, highMax, 312.5e6, 312.344e6, 312.656e6);
    WDSPDcvUtil::getDigAPins(iPins, digAPins, digAiPins);
    int numPins(digAPins.GetNumPins());

    struct freqCount
    {
        UTL::StringS name;
        int testID;
        double ddsClk;
        double expectFreq;
        double lowLimit;
        double highLimit;
        unsigned int expectSample;
        unsigned int windowSize;
    }
    freqCount [] =
    {
        {  "Low", 100, WDSPDDSSupport::digDdsMin, expectMin, lowMin, highMin, 0, 56 }, // 1.8 GHz
        { "High", 200, WDSPDDSSupport::digDds2500M, expectMax, lowMax, highMax, 0, 40 }, // 2.5 GHz
    };
    int freqCountSize = sizeof(freqCount)/sizeof(freqCount[0]);

    DCV::GenericDlog::useRegistry(WDSP_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Pick one resource per segment
    PinGroupFilter oneRsrcPerSeg(iPins, MAX_RESOURCES_PER_SEGMENT);
    utl_IPinML iPinsPerSeg(oneRsrcPerSeg.PinMLGroup());

    const Core::Resource gRsrc(iPinsPerSeg.GetFilteredTesterBusResource());
    const WDSPDDSSupport &ddsSuppRef(WDSPDDSSupport::reference());
    const WDSPSupport &suppRef(WDSPSupport::reference());

    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());

    for(int index = 0; index < freqCountSize; ++index)
    {
        // Update as needed. From HUT - /vobs/idrivers/rf/wdsp/unit_test/hut/dspWdspSWGXsHUTLIB.cpp
        // TODO: Write the sample rate. Revisit in Sprint 4, Sprint 5 as the property behavior evolves.
        for (SegmentRsrcIter segItr(gRsrc); !segItr.atEnd(); ++segItr)
        {
            int slot = segItr.getSlotId();
            int chan = (*segItr).getFirstResourceItem().getInstrRelativeId();
            Core::HWContext::ResourcePusher push(hwc, *segItr);
            double converterRate = freqCount[index].ddsClk;

            // Create Waveform
            StringS wave("__RF32_" + digAPins.GetName());

            UTL_WAVEFORM_MANAGER *wfMgr = UTL_WAVEFORM_MANAGER::GetDSPInstance();
            UTL_DSP_ARBITRARY_WAVEFORM *waveform;
            waveform = new UTL_DSP_ARBITRARY_WAVEFORM(wave, digAPins, UTL_REAL); 
            wfMgr->Add(waveform); // needed for wf mgr to be aware of the waveform (filled in container)
            waveform->SetPoints(1024);
            waveform->SetSampleRate(converterRate);
            waveform->SetDecimationRatio(1);
            waveform->SetUTPAverages(1);
            waveform->SetLoopCount(1);
            waveform->SetRange(1.0);
            waveform->SetRedundantButAverages(false);
            waveform->SetSelection(0, 0);

            // Write the Pattern name
            dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, digAPins, StringM1D(numPins, wave));

            // write prepare
            dspPM->WriteProperty(UTL_DSP_PR_PREPARE, digAPins, 2); // value is 2 when called by RF. Is required by WDSP_DIG
            
            std::stringstream errMessage;
            
            windowSize = freqCount[index].windowSize;

            delayMgr->WaitForSystem(); // Wait for all backgrounded tasks, including JESD clock programming.
            WDSPDDSSupport::wdspDDSErr status(ddsSuppRef.measFreqCounter(hwc, WDSPDDSSupport::digDDS, windowSize, measSamples));
            switch (status) {
                case WDSPDDSSupport::ddsSuccess: 
                    if (isSim())
                    {
                        measFreq = freqCount[index].expectFreq;
                        measSamples = freqCount[index].expectSample;
                    }
                    else
                    {
                        measFreq = (measSamples/(windowSize*windowLSB)); // expectFreq = SampleCount/(GateSetting*GateTime);
                    }

                    strcpy(message, "Frequency Counter ");
                    strcat(message, freqCount[index].name);
                    strcat(message, " - Sample Count: ");
                    strcat(message, std::to_string(measSamples).c_str());
                    testPassed &= GenericDlog::DLog(freqCount[index].testID, slot, getChannelToLog(chan), /*actual val*/ measFreq, /*expected val*/ freqCount[index].expectFreq, /*lower limit*/ freqCount[index].lowLimit, /*upper limit*/ freqCount[index].highLimit, DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_HZ, message);
                    break;
                case WDSPDDSSupport::ddsTimeout:
                    errMessage << "Timed out on hardware";
                    GenericDlog::DLogFailMessage(slot, getChannelToLog(chan), freqCount[index].testID+10, "", errMessage.str().c_str()); 
                    testPassed = false;
                    break;
                case WDSPDDSSupport::ddsRange:
                    errMessage << "Invalid window or frequency selected";
                    GenericDlog::DLogFailMessage(slot, getChannelToLog(chan), freqCount[index].testID+20, "", errMessage.str().c_str()); 
                    testPassed = false;
                    break;
                case WDSPDDSSupport::ddsUnsupp:
                    errMessage << "Unsupported DDS";
                    GenericDlog::DLogFailMessage(slot, getChannelToLog(chan), freqCount[index].testID+30, "", errMessage.str().c_str()); 
                    testPassed = false;
                    break;
                case WDSPDDSSupport::ddsOverflow:
                    errMessage << "JESD frequency counter overflowed";
                    GenericDlog::DLogFailMessage(slot, getChannelToLog(chan), freqCount[index].testID+40, "", errMessage.str().c_str()); 
                    testPassed = false;
                    break;
                default: // Should never get here.
                    break;
            }
        }

    } // for(int index = 0; index < freqCountSize; ++index)

    // InitClockSubsystem per slot
    const Core::Resource allPinRsrc(iPins.GetFilteredTesterBusResource());
    for(Core::SlotRsrcIter slotItr(allPinRsrc);!slotItr.atEnd();++slotItr)
    {
        Core::HWContext::ResourcePusher push(hwc, *slotItr);
        suppRef.InitClockSubsystem(hwc);
    }

    DcvDlogControl::SetStdfEnable(true);
    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

void WDSP_DigJesdLaneClockTest::TaskCleanup(const utl_IPinML& iPins)
{
    DcvDlogControl::SetStdfEnable(true);
}

