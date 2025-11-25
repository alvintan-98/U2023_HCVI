/****************************************************************************\
* (c) Copyright 2020, Cohu, Inc.                                             *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of Cohu. Unless otherwise agreed to in writing         *
*   by Cohu, you have no license to use or exploit this program, and         *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of Cohu. All Rights Reserved.                   *
\****************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: WDSP_SysrefAlignmentTest.cpp
//
// Purpose: Checks ADC and FPGA sysref alignment to validate if sysref
//          was trained properly during cmiService runtime. 
//
// History:
//          01/22/2020 Eric Lau  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include <cmath>
#include "WDSP_SysrefAlignmentTest.h"
#include "support_lib/wdsp_dig/ADCRegisters.h"
#include "support_lib/wdsp_dig/HMCRegisters.h"
#include "support_lib/wdsp_dig/WDSPConfigSupport.h"
#include "support_lib/wdsp_dig/WDSPDDSSupport.h"
#include "support_lib/wdsp_dig/WDSPJESDSupport.h"
#include "dev/PinGroupFilter.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "UDSDiagSupport.h"                                       // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                          // for GenericDlog::
#include "XDB/Phoenix/derived/registers/WDSP_DIG.h"                   // WDSP registers
#include "WDSP_Check_TestID_Registry.h"                           // for WDSP_ck_Registry
#include "../common/WDSP_DiagUtil.h"
#include "include/dev/UnisonDriver.h"
#include "instrument_generic/generic/Instrument.h"

using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace DCVAPI;
using namespace WDSP_DIG;
using namespace WDSP_DIG::SEG1::SAIL;

namespace
{
    bool isAdcSysref(false);
    // return true if on simulator
    bool isSim()
    {
        static bool isSim = Core::TesterBusIf::isSimMode();
        return isSim;
    }

    std::map<int,int> sysrefSetup = { {0x00, -27}, {0x01, -26}, {0x02, -25}, {0x03, -24},
                                      {0x04, -23}, {0x05, -22}, {0x06, -21}, {0x07, -20},
                                      {0x08, -12}, {0x18, -11}, {0x28, -10}, {0x38,  -9},
                                      {0x48,  -8}, {0x58,  -7}, {0x68,  -6}, {0x78,  -5},
                                      {0x88,  -4}, {0x89,  -3}, {0x8a,  -2}, {0x8b,  -1},
                                      {0x8c,   0}, {0x8d,   1}, {0x8e,   2}, {0x8f,   3},
                                      {0x80,  11}, {0x90,  20}, {0xa0,  21}, {0xb0,  22},
                                      {0xc0,  23}, {0xd0,  24}, {0xe0,  25}, {0xf0,  26}  };

    std::map<double,std::string> converterRateString = { {1.8e+9, "1.8GHz"}, {1.9e+9, "1.9GHz"},
                                                    {2.0e+9, "2.0GHz"}, {2.1e+9, "2.1GHz"},
                                                    {2.2e+9, "2.2GHz"}, {2.3e+9, "2.3GHz"},
                                                    {2.4e+9, "2.4GHz"}, {2.5e+9, "2.5GHz"},
                                                    {2.6e+9, "2.6GHz"}, {2.7e+9, "2.7GHz"}  };

    int getSysrefScore(int setupHoldRead)
    {
        int sysrefScore = -50;
        if (sysrefSetup.find(setupHoldRead) == sysrefSetup.end()) {
          sysrefScore = -50;
        } else {
          sysrefScore = sysrefSetup[setupHoldRead];
        }
        return sysrefScore;
    }

    std::string getConverterRateString(double converterRate)
    {
        std::string retString = "N/A";
        if (converterRateString.find(converterRate) == converterRateString.end()) {
          retString = "N/A";
        } else {
          retString = converterRateString[converterRate];
        }
        return retString;
    }
}

LTXC::DCVAPI::DiagStatus WDSP_SysrefAlignmentTest::Execute(const utl_IPinML& iPins)
{
    bool testPassed = true;
    int testID = 0;

    DCV::GenericDlog::useRegistry(WDSP_ck_Registry);
    std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();
    DCV::GenericDlog::DLogTestTitle(taskName.c_str());
    if(taskName.compare("ADC Sysref Alignment Chk") == 0)
    {
        isAdcSysref=true;
    }
    else
    {
        isAdcSysref=false;
    }
    
    UTL_DRIVER_MANAGER *dspMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    UTL_PROPERTY_MANAGER *dspPM = dspMgr->GetDriver(UTL_DRIVER_NAME_WDSP_DIG)->GetPropertyManager();    
    UTL_DELAY_MANAGER *delayMgr = UTL_DELAY_MANAGER::GetDelayManager();
    utl_IPinML digAiPins;
    utl_IPinML digEvenAiPins;
    utl_IPinML digASeg1iPins;
    utl_IPinML digASeg2iPins;
    PinML digAPins;
    PinML digEvenAPins;
    PinML digASegPins;
    PinML digASeg1Pins;
    PinML digASeg2Pins;
    WDSPDcvUtil::getDigASegPins(iPins, digASeg1Pins, digASeg2Pins, digASeg1iPins, digASeg2iPins);
    WDSPDcvUtil::getDigAPins(iPins, digAPins, digAiPins);
    const Core::Resource gRsrc(digAiPins.GetFilteredTesterBusResource());    
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register &reg(hwc.getRegister());
    const WDSPJESDSupport &jesdRef(WDSPJESDSupport::reference());
    static double ddsMin = WDSPDDSSupport::digDdsMin; // 1.8Ghz
    static double ddsMax = WDSPDDSSupport::digDdsMax; // 2.7Ghz
    int testNum = -1;
    const int seg1ClkDelayAddr = SEG_1_CLK_DELAY;   // 0x108
    const int seg1DataDelayAddr = SEG_1_DATA_DELAY; // 0x112
    const int seg2ClkDelayAddr = SEG_2_CLK_DELAY;   // 0x0F4
    const int seg2DataDelayAddr = SEG_2_DATA_DELAY; // 0x0FE

    if (isAdcSysref)
    {
    // ADC Sysref Alignment Test
        for(Core::SlotRsrcIter slotItr(gRsrc);!slotItr.atEnd();++slotItr)
        {
            HWContext::ResourcePusher pushit(hwc, *slotItr);
            int decimation = 3;
            // step through frequencies 1.8GHz to 2.7Ghz in 100MHz steps
            for (double converterRate = ddsMin; converterRate <= ddsMax; converterRate+=100e+6)
            {
                ++testNum;
                for (SegmentRsrcIter segItr(*slotItr); !segItr.atEnd(); ++segItr)
                {
                    Core::Instrument &instr(segItr.getInstrument());
                    const Resource &rsrc(*segItr);
                    int slot = segItr.getSlotId();
                    int chan = rsrc.getFirstResourceItem().getInstrRelativeId();
                    int relId((*segItr).getFirstResourceItem().getInstrRelativeId());
                    int seg = (relId / MAX_RESOURCES_PER_SEGMENT) + 1; // segment number is one-based
                    int sysrefInitRead = 0;
                    int sysrefAddr = 0;
                    int sysrefWriteVal = 0;
                    int setupHoldRead = 0;
                    int sysrefScore = 0;
                    int sysrefScoreInitVal = 0;
                    int posCount = 0;
                    int negCount = 0;
                    int sysrefCount = 0;
                    int sysrefDlogCount = 0;
                    PinML digAPins;
                    StringS wave;

                    for(Core::RsrcItemIter rsrcItr(*segItr); !rsrcItr.atEnd(); ++rsrcItr)
                    {
                        Core::ResourceItem const &rsrcItem(rsrcItr.getFirstResourceItem());
                        utl_PinSRec const & pinRec = utl_PinSRec::Lookup((rsrcItem));
                        int pgid = pinRec.GetPgid();
                        UTL::PinML const & pinML = UTL_GetPinMLFromPgid(pgid);
                        digAPins += pinML;
                    }
                    int numPinsSeg1(digAPins.GetNumPins());

                    wave = "__RF32_" + digAPins.GetName();
                    
                    UTL_WAVEFORM_MANAGER *wfMgr = UTL_WAVEFORM_MANAGER::GetDSPInstance();
                    UTL_DSP_ARBITRARY_WAVEFORM *waveform;
                    waveform = new UTL_DSP_ARBITRARY_WAVEFORM(wave, digAPins, UTL_REAL); 

                    wfMgr->Add(waveform); // needed for wf mgr to be aware of the waveform (filled in container)
                    waveform->SetPoints(1024);
                    waveform->SetSampleRate(converterRate/decimation);
                    waveform->SetDecimationRatio(decimation);
                    waveform->SetUTPAverages(1);
                    waveform->SetLoopCount(1);
                    waveform->SetRange(1.0);
                    waveform->SetRedundantButAverages(false);
                    waveform->SetSelection(0, 0);

                    // Write the Pattern name
                    dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, digAPins, StringM1D(numPinsSeg1, wave));

                    // write prepare
                    dspPM->WriteProperty(UTL_DSP_PR_PREPARE, digAPins, 2); // value is 2 when called by RF. Is required by WDSP_DIG

                    delayMgr->WaitForSystem(); // Wait for all backgrounded tasks, including JESD clock programming.
                    reg.setRegisterBus(instr.getRegisterBusByName("DigClkBus")); // Set the Clock register bus from the instrument
                    if (seg == 1)
                        sysrefAddr = SEG_1_ADC_FINE_DELAY; // sysref delay setting for seg 1
                    else
                        sysrefAddr = SEG_2_ADC_FINE_DELAY; // sysref delay setting for seg 2

                    sysrefInitRead = (isSim() ? 12 : (reg.read(sysrefAddr))); // sysref delay setting for seg 1

                    std::string adcRsrcName, adcRegbusName;
                    WDSPConfigSupport::getAdcRsrcStrFromRelId(segItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
                    Core::Resource adcRsrc(adcRsrcName);
                    reg.setResource(adcRsrc);
                    setupHoldRead = reg.read(SYSREF_SETUP_HOLD_ADR);
                    sysrefScoreInitVal = (getSysrefScore(setupHoldRead));
                    sysrefScoreInitVal = abs(getSysrefScore(setupHoldRead));

                    sysrefScore = sysrefScoreInitVal;
                    sysrefWriteVal = sysrefInitRead;

                    // find robustness of sysref setup/hold on positive end
                    while ((sysrefScore <= 12) && (sysrefWriteVal < 24))
                    {
                        ++posCount;
                        ++sysrefWriteVal;
                        reg.setRegisterBus(instr.getRegisterBusByName("DigClkBus")); // Set the Clock register bus from the instrument
                        reg.write(sysrefAddr, sysrefWriteVal);
                        if (!jesdRef.SyncJesd(hwc))
                        {
                            std::cout << "**WDSPJESDSupport::SyncJesd failed!" << std::endl;
                            sysrefScore = 50;
                        }
                        else
                        {
                            reg.setResource(adcRsrc);
                            setupHoldRead = reg.read(SYSREF_SETUP_HOLD_ADR);
                            sysrefScore = abs(getSysrefScore(setupHoldRead));
                        }
                    }
                    if (sysrefScore >= 20) // reached bad sysref score
                    {
                        sysrefWriteVal = sysrefWriteVal - 1;
                        posCount = posCount - 1;
                    }
                    sysrefCount = (isSim() ? 3 : (posCount));
                    sysrefDlogCount = (isSim() ? 15 : sysrefWriteVal);

                    std::string converterRateString = getConverterRateString(converterRate);
                    std::stringstream posMessage;
                    posMessage << "Pos Sysref Delay; Last Good: " << sysrefDlogCount << " (" << converterRateString << ", Init Val: " << sysrefInitRead << ")";
                    testPassed &= GenericDlog::DLog(testID+(1000*seg)+(20*testNum), slot, WDSPConfigSupport::getDspRelChannelId(chan), /*actual*/sysrefCount, /*expect*/TR_NO_FLOAT, /*low limit*/3, /*high limit*/TR_NO_FLOAT, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, posMessage.str().c_str() );

                    sysrefScore = sysrefScoreInitVal;
                    sysrefWriteVal = sysrefInitRead;

                    // find robustness of sysref setup/hold on negative end
                    while ((sysrefScore <= 12) && (sysrefWriteVal > 0))
                    {
                        ++negCount;
                        --sysrefWriteVal;
//                        std::cout << "++negCount = " << negCount << "  sysrefWriteVal: " << sysrefWriteVal << std::endl;
                        reg.setRegisterBus(instr.getRegisterBusByName("DigClkBus")); // Set the Clock register bus from the instrument
                        reg.write(sysrefAddr, sysrefWriteVal);
                        if (!jesdRef.SyncJesd(hwc))
                        {
                            std::cout << "**WDSPJESDSupport::SyncJesd failed!" << std::endl;
                            sysrefScore = 50;
                        }
                        else
                        {
                            reg.setResource(adcRsrc);
                            setupHoldRead = reg.read(SYSREF_SETUP_HOLD_ADR);
                            sysrefScore = abs(getSysrefScore(setupHoldRead));
                        }
                    }
                    if (sysrefScore >= 20) // reached bad sysref score
                    {
                        sysrefWriteVal = sysrefWriteVal + 1;
                        negCount = negCount - 1;
                    }
                    sysrefCount = (isSim() ? 3 : (negCount));
                    sysrefDlogCount = (isSim() ? 9 : sysrefWriteVal);

                    std::stringstream negMessage;
                    negMessage << "Neg Sysref Delay; Last Good: " << sysrefDlogCount << " (" << converterRateString << ", Init Val: " << sysrefInitRead << ")";
                    testPassed &= GenericDlog::DLog(testID+(1000*seg)+(20*testNum)+10, slot, WDSPConfigSupport::getDspRelChannelId(chan), /*actual*/sysrefCount, /*expect*/TR_NO_FLOAT, /*low limit*/3, /*high limit*/TR_NO_FLOAT, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, negMessage.str().c_str() );

                    // Restore to sysref delay setting to initialized value
                    reg.setRegisterBus(instr.getRegisterBusByName("DigClkBus")); // Set the Clock register bus from the instrument
                    reg.write(sysrefAddr, sysrefInitRead);
                    if (!jesdRef.SyncJesd(hwc))
                    {
                        std::cout << "**WDSPJESDSupport::SyncJesd failed!" << std::endl;
                    }

                }
            }

            // Cleanup: put board back to converter rate 1.9GHz, decimation 1
            for (SegmentRsrcIter segItr(*slotItr); !segItr.atEnd(); ++segItr)
            {
                double converterRate = 1.9e9;
                decimation = 1;
                PinML digAPins;
                StringS wave;

                for(Core::RsrcItemIter rsrcItr(*segItr); !rsrcItr.atEnd(); ++rsrcItr)
                {
                    Core::ResourceItem const &rsrcItem(rsrcItr.getFirstResourceItem());
                    utl_PinSRec const & pinRec = utl_PinSRec::Lookup((rsrcItem));
                    int pgid = pinRec.GetPgid();
                    UTL::PinML const & pinML = UTL_GetPinMLFromPgid(pgid);
                    digAPins += pinML;
                }
                int numPinsSeg1(digAPins.GetNumPins());
                wave = "__RF32_" + digAPins.GetName();
                
                UTL_WAVEFORM_MANAGER *wfMgr = UTL_WAVEFORM_MANAGER::GetDSPInstance();
                UTL_DSP_ARBITRARY_WAVEFORM *waveform;
                waveform = new UTL_DSP_ARBITRARY_WAVEFORM(wave, digAPins, UTL_REAL); 

                wfMgr->Add(waveform); // needed for wf mgr to be aware of the waveform (filled in container)
                waveform->SetPoints(1024);
                waveform->SetSampleRate(converterRate/decimation);
                waveform->SetDecimationRatio(decimation);
                waveform->SetUTPAverages(1);
                waveform->SetLoopCount(1);
                waveform->SetRange(1.0);
                waveform->SetRedundantButAverages(false);
                waveform->SetSelection(0, 0);

                // Write the Pattern name
                dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, digAPins, StringM1D(numPinsSeg1, wave));

                // write prepare
                dspPM->WriteProperty(UTL_DSP_PR_PREPARE, digAPins, 2); // value is 2 when called by RF. Is required by WDSP_DIG
            }
        }
    }
    else
    {
    // FPGA Sysref Alignment Test

        bool enableFineDelay = false;
        DiagSupportLib::GetCharParameter("EnableFineDelay", enableFineDelay);
        bool dumpData = false;
        DiagSupportLib::GetCharParameter("DumpData", dumpData);
        double converterRate = 2.7e+9; // 2.7GHz
        DiagSupportLib::GetCharParameter("ConverterRate", converterRate);
        int decimation = 3;
        DiagSupportLib::GetCharParameter("Decimation", decimation);
        double sampleRate = converterRate/decimation; // 2.7GHz/3
        // Setup all channels to converter rate 2.7GHz with decimation 3
        for(Core::SlotRsrcIter slotItr(gRsrc);!slotItr.atEnd();++slotItr)
        {
            for (SegmentRsrcIter segItr(*slotItr); !segItr.atEnd(); ++segItr)
            {
                PinML digAPins;
                StringS wave;

                for(Core::RsrcItemIter rsrcItr(*segItr); !rsrcItr.atEnd(); ++rsrcItr)
                {
                    Core::ResourceItem const &rsrcItem(rsrcItr.getFirstResourceItem());
                    utl_PinSRec const & pinRec = utl_PinSRec::Lookup((rsrcItem));
                    int pgid = pinRec.GetPgid();
                    UTL::PinML const & pinML = UTL_GetPinMLFromPgid(pgid);
                    digAPins += pinML;
                }
                int numPinsSeg1(digAPins.GetNumPins());
                wave = "__RF32_" + digAPins.GetName();
                
                UTL_WAVEFORM_MANAGER *wfMgr = UTL_WAVEFORM_MANAGER::GetDSPInstance();
                UTL_DSP_ARBITRARY_WAVEFORM *waveform;
                waveform = new UTL_DSP_ARBITRARY_WAVEFORM(wave, digAPins, UTL_REAL); 

                wfMgr->Add(waveform); // needed for wf mgr to be aware of the waveform (filled in container)
                waveform->SetPoints(1024);
                waveform->SetSampleRate(converterRate/decimation);
                waveform->SetDecimationRatio(decimation);
                waveform->SetUTPAverages(1);
                waveform->SetLoopCount(1);
                waveform->SetRange(1.0);
                waveform->SetRedundantButAverages(false);
                waveform->SetSelection(0, 0);

                // Write the Pattern name
                dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, digAPins, StringM1D(numPinsSeg1, wave));

                // write prepare
                dspPM->WriteProperty(UTL_DSP_PR_PREPARE, digAPins, 2); // value is 2 when called by RF. Is required by WDSP_DIG
            }
        }

        delayMgr->WaitForSystem(); // Wait for all backgrounded tasks, including JESD clock programming.
        WDSPDcvUtil::getDigEvenAPins(iPins, digEvenAPins, digEvenAiPins); // 100MHz sinewave only available on channel 2 and 4
        int numPins(digEvenAPins.GetNumPins());
        const Core::Resource rsrc(digEvenAiPins.GetFilteredTesterBusResource());    

        for(Core::SlotRsrcIter slotItr(rsrc);!slotItr.atEnd();++slotItr)
        {
            int slot = slotItr.getSlotId();
            double capturePhaseSeg1 = 0;
            double capturePhaseSeg2 = 0;
            int seg1ClkDelay = 0;
            int seg1DataDelay = 0;
            int seg2ClkDelay = 0;
            int seg2DataDelay = 0;
            int clkDelayInit = 0;
            int dataDelayInit = 0;
            int clkDelayWrite = 0;
            int dataDelayWrite = 0;
            double timePerDeg = 10e-9/360; // .000000000027778 27.8ps
            double phaseDiff = 0;
            double baselinePhaseDiff = 0;

            Core::Instrument &instr(slotItr.getInstrument());
            HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
            Register &reg(hwc.getRegister());
            Core::HWContext::ResourcePusher pushit(hwc, *slotItr);

            reg.setRegisterBus(instr.getRegisterBusByName("DigClkBus")); // Set the Clock register bus from the instrument
            seg1ClkDelay = reg.read(seg1ClkDelayAddr);
            seg1DataDelay = reg.read(seg1DataDelayAddr);
            seg2ClkDelay = reg.read(seg2ClkDelayAddr);
            seg2DataDelay = reg.read(seg2DataDelayAddr);
            if(enableFineDelay)
            {
                reg.write(0x0F7, 0x1); // seg 2 clk fine delay enable
                reg.write(0x101, 0x1); // seg 2 data fine delay enable
                reg.write(0x10B, 0x1); // seg 1 clk fine delay enable
                reg.write(0x115, 0x1); // seg 1 data fine delay enable
            }

            int samples = 256;
            FloatS2D data(numPins, samples, -999.0);
            WDSPDcvUtil::SysrefSineCapture(digEvenAiPins, samples, data);

            for(utl_IPinMLIter pItr = digEvenAiPins.Begin(); !pItr.End(); pItr++) 
            {
                const Core::Resource rsrc((*pItr).GetTesterBusResourceItem());    
                int pin_index((*pItr).GetPinIndex());
                int relId((rsrc).getFirstResourceItem().getInstrRelativeId());
                int seg = (relId / MAX_RESOURCES_PER_SEGMENT) + 1; // segment number is one-based

                FloatS1D results = MATH.BestFitSine(data[pin_index], FloatS(100e6), FloatS(sampleRate), UnsignedS(data.GetSize(1)));
                if (seg == 1)
                {
                    capturePhaseSeg1 = results[1];
                    // Convert from Radians to Degrees
                    capturePhaseSeg1 = MATH.Deg(capturePhaseSeg1);
                }
                else
                {
                    capturePhaseSeg2 = results[1];
                    // Convert from Radians to Degrees
                    capturePhaseSeg2 = MATH.Deg(capturePhaseSeg2);
                }
            }
            baselinePhaseDiff = (capturePhaseSeg1 - capturePhaseSeg2);
            if (baselinePhaseDiff < 0)
                baselinePhaseDiff = baselinePhaseDiff + 360;

            for(utl_IPinMLIter pItrSeg = digEvenAiPins.Begin(); !pItrSeg.End(); pItrSeg++)
            {
                int clkDelayAddr(0);
                int dataDelayAddr(0);
                int clkDelayCount(0);
                int dataDelayCount(0);
                int sysrefCount = 0;
                int sysrefDlogCount = 0;
                int clkFineDelayAddr(0);
                int dataFineDelayAddr(0);
                int clkFineDelayWrite(0);
                int dataFineDelayWrite(0);
                const Core::Resource rsrc((*pItrSeg).GetTesterBusResourceItem());    
                int chan = rsrc.getFirstResourceItem().getInstrRelativeId();
                int relId((rsrc).getFirstResourceItem().getInstrRelativeId());
                int seg = (relId / MAX_RESOURCES_PER_SEGMENT) + 1; // segment number is one-based
                Core::Instrument &instr(rsrc.getInstrument());
                double phaseDiffToBaseline = 0;

                if (seg == 1)
                {
                    clkDelayAddr = seg1ClkDelayAddr;   // 0x108 course delay
                    dataDelayAddr = seg1DataDelayAddr; // 0x112 course delay
                    clkFineDelayAddr = 0x107; // fine delay
                    dataFineDelayAddr = 0x111; // fine delay
                    clkDelayWrite = seg1ClkDelay;
                    dataDelayWrite = seg1DataDelay;
                    clkDelayInit = seg1ClkDelay;
                    dataDelayInit = seg1DataDelay;
                    clkFineDelayWrite = 0;
                    dataFineDelayWrite = 0;
                }
                else
                {
                    clkDelayAddr = seg2ClkDelayAddr;   // 0x0F4 course delay
                    dataDelayAddr = seg2DataDelayAddr; // 0x0FE course delay
                    clkFineDelayAddr = 0x0F3; // fine delay
                    dataFineDelayAddr = 0x0FD; // fine delay
                    clkDelayWrite = seg2ClkDelay;
                    dataDelayWrite = seg2DataDelay;
                    clkDelayInit = seg2ClkDelay;
                    dataDelayInit = seg2DataDelay;
                    clkFineDelayWrite = 0;
                    dataFineDelayWrite = 0;
                }
                phaseDiff = baselinePhaseDiff;

                FloatS2D arrayS2D(numPins, samples, -999.0);
                phaseDiffToBaseline = (phaseDiff - baselinePhaseDiff);

                std::ofstream myFileClk;
                if(dumpData)
                {
                    std::string myFileClkName = "/tmp/fpgaSysrefClkSlot" + std::to_string(slot) + "Seg" + std::to_string(seg) + ".csv";
                    myFileClk.open(myFileClkName);
                }
                while((clkDelayWrite < 18)) // Phase Diff is less than 1ns, continue
                {
                    reg.setRegisterBus(instr.getRegisterBusByName("DigClkBus")); // Set the Clock register bus from the instrument
                    reg.write(clkDelayAddr, clkDelayWrite);
                    while((clkFineDelayWrite < 25))
                    {
                        if(enableFineDelay)
                        {
                            reg.setRegisterBus(instr.getRegisterBusByName("DigClkBus")); // Set the Clock register bus from the instrument
                            reg.write(clkFineDelayAddr, clkFineDelayWrite);
                        }
                        delayMgr->Wait(1000e-6); // TODO: FIXME
                        if (!jesdRef.SyncJesd(hwc))
                        {
                            std::cout << "**WDSPJESDSupport::SyncJesd failed!" << std::endl;
                            phaseDiffToBaseline = 1e-9; 
                        }
                        else
                        {
                            WDSPDcvUtil::SysrefSineCapture(digEvenAiPins, samples, arrayS2D);

                            for(utl_IPinMLIter pItr = digEvenAiPins.Begin(); !pItr.End(); pItr++)
                            {
                                const Core::Resource rsrc((*pItr).GetTesterBusResourceItem());    
                                int pin_index((*pItr).GetPinIndex());
                                int relId((rsrc).getFirstResourceItem().getInstrRelativeId());
                                int seg = (relId / MAX_RESOURCES_PER_SEGMENT) + 1; // segment number is one-based
                                FloatS1D results = MATH.BestFitSine(arrayS2D[pin_index], FloatS(100e6), FloatS(sampleRate), UnsignedS(arrayS2D.GetSize(1)));
                                if (seg == 1)
                                {
                                    capturePhaseSeg1 = results[1];
                                    capturePhaseSeg1 = MATH.Deg(capturePhaseSeg1);
                                }
                                else
                                {
                                    capturePhaseSeg2 = results[1];
                                    capturePhaseSeg2 = MATH.Deg(capturePhaseSeg2);
                                }
                            }
                            phaseDiff = (capturePhaseSeg1 - capturePhaseSeg2);
                            if (phaseDiff < 0)
                                phaseDiff = phaseDiff + 360;

                            phaseDiffToBaseline = (phaseDiff - baselinePhaseDiff);
                            double modPhaseDiffToBaseline = std::fmod(phaseDiffToBaseline,360.0);
                            phaseDiffToBaseline = phaseDiffToBaseline * timePerDeg;
                            modPhaseDiffToBaseline = modPhaseDiffToBaseline * timePerDeg;

                            if (phaseDiffToBaseline < 0)
                                phaseDiffToBaseline = phaseDiffToBaseline * -1;
                            if(dumpData)
                            {
                                myFileClk << phaseDiffToBaseline << ",";
                            }

                        }
                        if(enableFineDelay)
                        {
                            ++clkFineDelayWrite;
                        }
                        else
                        {
                            break;
                        }
                    }
                    if(dumpData)
                    {
                        myFileClk << std::endl;
                    }
                    if(enableFineDelay)
                    {
                        clkFineDelayWrite = 0;
                        reg.write(clkFineDelayAddr, clkFineDelayWrite);
                    }

                    ++clkDelayCount;
                    ++clkDelayWrite;
                }
                std::stringstream clkMessage;
                sysrefCount = (isSim() ? 1 : (clkDelayCount-1));
                sysrefDlogCount = (isSim() ? 1 : (clkDelayWrite-1));
                clkMessage << "Clk Delay Segment " << seg << "; Last Good: " << sysrefDlogCount << " (Init Val: " << clkDelayInit << ")";
                testPassed &= GenericDlog::DLog(testID+100000+(1000*seg)+(20*(seg-1)), slot, WDSPConfigSupport::getDspRelChannelId(chan), /*actual*/sysrefCount, /*expect*/TR_NO_FLOAT, /*low limit*/1, /*high limit*/TR_NO_FLOAT, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, clkMessage.str().c_str() );

                // Restore back Clk Delay to original value
                if (seg == 1)
                    clkDelayWrite = seg1ClkDelay;
                else
                    clkDelayWrite = seg2ClkDelay;
                reg.setRegisterBus(instr.getRegisterBusByName("DigClkBus")); // Set the Clock register bus from the instrument
                reg.write(clkDelayAddr, clkDelayWrite);
                delayMgr->Wait(500e-6); // TODO: FIXME
                if (!jesdRef.SyncJesd(hwc))
                {
                    std::cout << "**WDSPJESDSupport::SyncJesd failed!" << std::endl;
                }
                if(dumpData)
                {
                    myFileClk.close();
                }

                phaseDiff = baselinePhaseDiff;

                phaseDiffToBaseline = (phaseDiff - baselinePhaseDiff);

                std::ofstream myFileData;
                if(dumpData)
                {
                    std::string myFileDataName = "/tmp/fpgaSysrefDataSlot" + std::to_string(slot) + "Seg" + std::to_string(seg) + ".csv";
                    myFileData.open(myFileDataName);
                }
                while((dataDelayWrite < 18)) // Phase Diff is less than 1ns, continue
                {
                    reg.setRegisterBus(instr.getRegisterBusByName("DigClkBus")); // Set the Clock register bus from the instrument
                    reg.write(dataDelayAddr, dataDelayWrite);
                    while((dataFineDelayWrite < 25))
                    {
                        if(enableFineDelay)
                        {
                            reg.setRegisterBus(instr.getRegisterBusByName("DigClkBus")); // Set the Clock register bus from the instrument
                            reg.write(dataFineDelayAddr, dataFineDelayWrite);
                        }
                        delayMgr->Wait(1000e-6); // TODO: FIXME
                        if (!jesdRef.SyncJesd(hwc))
                        {
                            std::cout << "**WDSPJESDSupport::SyncJesd failed!" << std::endl;
                            phaseDiffToBaseline = 1e-9; 
                        }
                        else
                        {
                            WDSPDcvUtil::SysrefSineCapture(digEvenAiPins, samples, arrayS2D);
                            for(utl_IPinMLIter pItr = digEvenAiPins.Begin(); !pItr.End(); pItr++)
                            {
                                const Core::Resource rsrc((*pItr).GetTesterBusResourceItem());    
                                int pin_index((*pItr).GetPinIndex());
                                int relId((rsrc).getFirstResourceItem().getInstrRelativeId());
                                int seg = (relId / MAX_RESOURCES_PER_SEGMENT) + 1; // segment number is one-based
                                FloatS1D results = MATH.BestFitSine(arrayS2D[pin_index], FloatS(100e6), FloatS(sampleRate), UnsignedS(arrayS2D.GetSize(1)));
                                if (seg == 1)
                                {
                                    capturePhaseSeg1 = results[1];
                                    capturePhaseSeg1 = MATH.Deg(capturePhaseSeg1);
                                }
                                else
                                {
                                    capturePhaseSeg2 = results[1];
                                    capturePhaseSeg2 = MATH.Deg(capturePhaseSeg2);
                                }
                            }
                            hwc.usDelay().wait(reg.getTag(settleTime*2).get()); // wait 1 ms

                            phaseDiff = (capturePhaseSeg1 - capturePhaseSeg2);
                            if (phaseDiff < 0)
                                phaseDiff = phaseDiff + 360;
                            phaseDiffToBaseline = (phaseDiff - baselinePhaseDiff);

                            double modPhaseDiffToBaseline = std::fmod(phaseDiffToBaseline,360.0);
                            phaseDiffToBaseline = phaseDiffToBaseline * timePerDeg;
                            modPhaseDiffToBaseline = modPhaseDiffToBaseline * timePerDeg;

                            if (phaseDiffToBaseline < 0)
                                phaseDiffToBaseline = phaseDiffToBaseline * -1;
                            if(dumpData)
                            {
                                myFileData << phaseDiffToBaseline << ",";
                            }
                        }
                        if(enableFineDelay)
                        {
                        ++dataFineDelayWrite;
                        }
                        else
                        {
                            break;
                        }
                    }
                    if(dumpData)
                    {
                        myFileData << std::endl;
                    }
                    if(enableFineDelay)
                    {
                        dataFineDelayWrite = 0;
                        reg.write(dataFineDelayAddr, dataFineDelayWrite);
                    }

                    ++dataDelayCount;
                    ++dataDelayWrite;
                }
                std::stringstream dataMessage;
                sysrefCount = (isSim() ? 1 : (dataDelayCount-1));
                sysrefDlogCount = (isSim() ? 1 : (dataDelayWrite-1));
                dataMessage << "Data Delay Segment " << seg << "; Last Good: " << sysrefDlogCount << " (Init Val: " << dataDelayInit << ")";
                testPassed &= GenericDlog::DLog(testID+100000+(100*seg)+(20*(seg-1))+10, slot, WDSPConfigSupport::getDspRelChannelId(chan), /*actual*/sysrefCount, /*expect*/TR_NO_FLOAT, /*low limit*/1, /*high limit*/TR_NO_FLOAT, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, dataMessage.str().c_str() );
                // Restore back Clk Delay to original value
                if (seg == 1)
                    dataDelayWrite = seg1DataDelay;
                else
                    dataDelayWrite = seg2DataDelay;
                reg.setRegisterBus(instr.getRegisterBusByName("DigClkBus")); // Set the Clock register bus from the instrument
                reg.write(dataDelayAddr, dataDelayWrite);
                delayMgr->Wait(500e-6); // TODO: FIXME
                if (!jesdRef.SyncJesd(hwc))
                {
                    std::cout << "**WDSPJESDSupport::SyncJesd failed!" << std::endl;
                }
                if(dumpData)
                {
                    myFileData.close();
                }
                phaseDiff = baselinePhaseDiff;
            }

            // cleanup - turning off Fine Delays at end of test
            if(enableFineDelay)
            {
                reg.write(0x0F7, 0x0); // seg 2 clk fine delay enable
                reg.write(0x101, 0x0); // seg 2 data fine delay enable
                reg.write(0x10B, 0x0); // seg 1 clk fine delay enable
                reg.write(0x115, 0x0); // seg 1 data fine delay enable
            }

        }

        converterRate = 1.9e9;
        decimation = 1;
        // Cleanup to setup all channels to default converter rate 1.9 GHz with decimation 1
        for(Core::SlotRsrcIter slotItr(gRsrc);!slotItr.atEnd();++slotItr)
        {
            for (SegmentRsrcIter segItr(*slotItr); !segItr.atEnd(); ++segItr)
            {
                PinML digAPins;
                StringS wave;

                for(Core::RsrcItemIter rsrcItr(*segItr); !rsrcItr.atEnd(); ++rsrcItr)
                {
                    Core::ResourceItem const &rsrcItem(rsrcItr.getFirstResourceItem());
                    utl_PinSRec const & pinRec = utl_PinSRec::Lookup((rsrcItem));
                    int pgid = pinRec.GetPgid();
                    UTL::PinML const & pinML = UTL_GetPinMLFromPgid(pgid);
                    digAPins += pinML;
                }
                int numPinsSeg1(digAPins.GetNumPins());
                wave = "__RF32_" + digAPins.GetName();
                
                UTL_WAVEFORM_MANAGER *wfMgr = UTL_WAVEFORM_MANAGER::GetDSPInstance();
                UTL_DSP_ARBITRARY_WAVEFORM *waveform;
                waveform = new UTL_DSP_ARBITRARY_WAVEFORM(wave, digAPins, UTL_REAL); 

                wfMgr->Add(waveform); // needed for wf mgr to be aware of the waveform (filled in container)
                waveform->SetPoints(1024);
                waveform->SetSampleRate(converterRate/decimation);
                waveform->SetDecimationRatio(decimation);
                waveform->SetUTPAverages(1);
                waveform->SetLoopCount(1);
                waveform->SetRange(1.0);
                waveform->SetRedundantButAverages(false);
                waveform->SetSelection(0, 0);

                // Write the Pattern name
                dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, digAPins, StringM1D(numPinsSeg1, wave));

                // write prepare
                dspPM->WriteProperty(UTL_DSP_PR_PREPARE, digAPins, 2); // value is 2 when called by RF. Is required by WDSP_DIG
            }
        }
    }

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

void WDSP_SysrefAlignmentTest::TaskCleanup(const utl_IPinML& iPins)
{
    UTL_DRIVER_MANAGER *dspMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    UTL_PROPERTY_MANAGER *dspPM = dspMgr->GetDriver(UTL_DRIVER_NAME_WDSP_DIG)->GetPropertyManager();    
    utl_IPinML digAiPins;
    utl_IPinML digASeg1iPins;
    utl_IPinML digASeg2iPins;
    PinML digAPins;
    PinML digASegPins;
    PinML digASeg1Pins;
    PinML digASeg2Pins;
    WDSPDcvUtil::getDigASegPins(iPins, digASeg1Pins, digASeg2Pins, digASeg1iPins, digASeg2iPins);
    WDSPDcvUtil::getDigAPins(iPins, digAPins, digAiPins);
    const Core::Resource rsrc(digAiPins.GetFilteredTesterBusResource());    
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());

    for(Core::SlotRsrcIter slotItr(rsrc);!slotItr.atEnd();++slotItr)
    {
        HWContext::ResourcePusher pushit(hwc, *slotItr);

        if (!isAdcSysref)
        {
            Register &reg(hwc.getRegister());
            const int seg1ClkDelayAddr = SEG_1_CLK_DELAY;   // 0x108
            const int seg1DataDelayAddr = SEG_1_DATA_DELAY; // 0x112
            const int seg2ClkDelayAddr = SEG_2_CLK_DELAY;   // 0x0F4
            const int seg2DataDelayAddr = SEG_2_DATA_DELAY; // 0x0FE
            int clkDelayWrite = 0;
            int dataDelayWrite = 0;
            const WDSPJESDSupport &jesdRef(WDSPJESDSupport::reference());

            Core::Instrument &instr(slotItr.getInstrument());

            reg.setRegisterBus(instr.getRegisterBusByName("DigClkBus")); // Set the Clock register bus from the instrument
            reg.write(seg1ClkDelayAddr, clkDelayWrite);
            reg.write(seg1DataDelayAddr, dataDelayWrite);
            reg.write(seg2ClkDelayAddr, clkDelayWrite);
            reg.write(seg2DataDelayAddr, dataDelayWrite);
            if (!jesdRef.SyncJesd(hwc))
            {
                std::cout << "**WDSPJESDSupport::SyncJesd failed!" << std::endl;
            }
        }

        // Cleanup: put board back to converter rate 1.9GHz, decimation 1
        for (SegmentRsrcIter segItr(*slotItr); !segItr.atEnd(); ++segItr)
        {
            double converterRate = 1.9e9;
            int decimation = 1;
            StringS wave;
            PinML digAPins;

            for(Core::RsrcItemIter rsrcItr(*segItr); !rsrcItr.atEnd(); ++rsrcItr)
            {
                Core::ResourceItem const &rsrcItem(rsrcItr.getFirstResourceItem());
                utl_PinSRec const & pinRec = utl_PinSRec::Lookup((rsrcItem));
                int pgid = pinRec.GetPgid();
                UTL::PinML const & pinML = UTL_GetPinMLFromPgid(pgid);
                digAPins += pinML;
            }
            int numPinsSeg1(digAPins.GetNumPins());
            wave = "__RF32_" + digAPins.GetName();
            
            UTL_WAVEFORM_MANAGER *wfMgr = UTL_WAVEFORM_MANAGER::GetDSPInstance();
            UTL_DSP_ARBITRARY_WAVEFORM *waveform;
            waveform = new UTL_DSP_ARBITRARY_WAVEFORM(wave, digAPins, UTL_REAL); 

            wfMgr->Add(waveform); // needed for wf mgr to be aware of the waveform (filled in container)
            waveform->SetPoints(1024);
            waveform->SetSampleRate(converterRate/decimation);
            waveform->SetDecimationRatio(decimation);
            waveform->SetUTPAverages(1);
            waveform->SetLoopCount(1);
            waveform->SetRange(1.0);
            waveform->SetRedundantButAverages(false);
            waveform->SetSelection(0, 0);

            // Write the Pattern name
            dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, digAPins, StringM1D(numPinsSeg1, wave));

            // write prepare
            dspPM->WriteProperty(UTL_DSP_PR_PREPARE, digASegPins, 2); // value is 2 when called by RF. Is required by WDSP_DIG
        }
        
    }

}


