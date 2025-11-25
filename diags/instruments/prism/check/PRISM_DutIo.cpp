/**************************************************************************\
* (c) Copyright 2018-2019, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: PRISM_DutIo.cpp
//
// Purpose:
// This test will utilize a unique fingerboard designed for PRISM.
// The fingerboard shall consist of a resistor network setup as a series
// of voltage dividers. PRISM’s DACs will be used to force a voltage
// through one or more of the I/O relays, and through the resistor network
// on the fingerboard into an equivalent PRISM DIG channel and use the measured
// voltage to determine functionality of the devices.  By observing the delta
// in the measured voltage from the divider network as the I/O relays are
// closed/opened, the user will be able to determine which relays are functional.
// See http://pdeng.ltx.com/projects/Mockingbird/Phase_3_-_Design/PRISM_Connect_Check_Finger_Board_PPS.docx
// for detailed description.
//
// History:
//          11/08/2018 Sukhjot Bassi Rev. 1.0 Created
//
//////////////////////////////////////////////////////////////////////////

#include "PRISM_DutIo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "XDB/Phoenix/derived/registers/PHX_PRISM.h"
#include "PRISM_Check_TestID_Registry.h"
#include "../common/PRISM_DiagUtil.h"
#include "support_lib/prism/config/prismChannelIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "UDSDiagSupport.h"
#include <iomanip>
#include "UnisonDiag.h"
#include "DCVDatalog/genericDlog.h"
#include "DcvPmu.h"
#include "libdiags/phx_DcvUtil/phx_thctl.h"
#include "libdiags/thc_DcvPmu/thc_DcvPmu.h"

using namespace LTXC;
using namespace PHX_PRISM;
using namespace LTXC::PHX_PRISM::SEG1::PRISM;

// ---------------------------------------------------------------------------

bool PRISM_DutIo::ExecutePerSlot(const utl_IPinML& iPins)
{
    using namespace LTXC::PHX_PRISM::SEG0::CPIN;  // for CALBUS
    using namespace LTXC::PHX_PRISM::SEG1::CPIN;  // for GPIO
    using namespace std;
    // Create resource and pin groups
    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());

    // Verify correct fingerboard is installed
    if (! PRISMDcvUtil::checkFingerBoard(iPins, PRISMDcvUtil::dutIoFb))
        return false;

    PinML srcPins;
    PinML digPins;
    PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPins);
    //PinML allPins = UTL_GetPinMLFromPgid(iPins.GetPgid());
    utl_IPinML srciPins = UTL_GetInternalPinML(srcPins);
    utl_IPinML digiPins = UTL_GetInternalPinML(digPins);

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setResource(digiPins.GetFilteredTesterBusResource());

    bool testPassed = true;
    int testID = 0;
    int verbose = 0;
    int nSamples = 4096;
    double sampleRate = 400e6;
    FloatM2D digData = UTL_VOID;
    FloatM2D simData(digPins.GetNumPins(), nSamples, 0);
    // Open all relays except for MB_VCM and VCM_DAC;
    unsigned int openAll = DBG_DUT_CONNECT_1_DUT_AP_WE |
        DBG_DUT_CONNECT_1_DUT_BP_WE | DBG_DUT_CONNECT_1_MB_P_WE |
        DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_DUT_ALT_P_WE |
        DBG_DUT_CONNECT_1_DUT_AN_WE | DBG_DUT_CONNECT_1_DUT_BN_WE |
        DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_LOOP_N_WE |
        DBG_DUT_CONNECT_1_DUT_ALT_N_WE | DBG_DUT_CONNECT_1_DUT_VCM_1_WE |
        DBG_DUT_CONNECT_1_DUT_VCM_2_WE | DBG_DUT_CONNECT_1_DUT_VCM_ALT_WE;

    double vexpect = 0.0;
    double loLim  = 0.0;
    double hiLim  = 0.0;

    DiagSupportLib::GetCharParameter("nSamples", nSamples);
    DiagSupportLib::GetCharParameter("sampleRate", sampleRate);
    DiagSupportLib::GetCharParameter("Verbose", verbose);

    // Open all loopback and cal bus switches
    PRISMDcvUtil::disconnectAll(iPins);
    // need to wait for queued delay
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);
    hwc.usDelay() |= reg.getTag(settleTime).get(); // 1 msec delay
    hwc.usDelay().wait();

    /*************************************************** DIG Offset Test ******************************************************/

    DCV::GenericDlog::DLogSubtitle("Offset");
    DiagSupportLib::GetTaskLimits("OffsetLimits", vexpect, loLim, hiLim, 0.0, 0.0, 0.0); // Wide limits for the offset measurement
    PRISMDcvUtil::connectDigVcm(digiPins, PRISMDcvUtil::digVcmConnect); // Close DIG VCM Dac and Term Bal Switches
    PRISMDcvUtil::setTermination(digiPins, PRISMDcvUtil::LoZ); // Close Term switches

    // Open all DUT Connect Relays
    for (Core::SegmentRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
        reg.setResource(*sItr);
        reg.write(DBG_DUT_CONNECT_1, openAll);
    }

    reg.setResource(digiPins.GetFilteredTesterBusResource());
    // Force 0V from DIG_VCM_DAC
    DSP.SetOffsetMode(digPins, DSP_OFFSET_INTERNAL);
    DSP.SetCommonModeOffset(digPins, 1.0);
    Cosmos::MicroSecDelay::wait(settleTime);//1ms delay    

    //Starting DIG Capture..
    StringS name = "DIGCapture";
    DSP.DefineWaveform(name, digPins);
    DSP.SetSampleRate(name, sampleRate);
    DSP.SetRange(name, 2.0);
    DSP.SetPoints(name, nSamples);
    DSP.Select(name, digPins);   // associate waveform with pins
    DSP.Prepare();
    DSP.Start(digPins);
    DSP.Wait(digPins);
    DSP.Stop(digPins);
    DSP.ReadWaveform(name, digPins, digData, simData[SITE_1]);

    // Avg measured results to calculate DIG Offset
    FloatS1D offset(digPins.GetNumPins());
    for (int idx = 0; idx < digPins.GetNumPins(); ++idx) {
        offset[idx] = PRISMDcvUtil::average(digData[SITE_1][idx], nSamples);
    }
    testPassed &= PRISMDcvUtil::DLog(
            /* testID    */ ++testID,
            /* utl_IPinML*/ digiPins,
            /* FloatS1D  */ offset,
            /* expected  */ vexpect,
            /* loLim     */ loLim,
            /* hiLim     */ hiLim,
            /* scaling   */ DCV::DLOG_SCALE_AUTO,
            /* units     */ DCV::DLOG_UNIT_VOLT,
            /* comment   */ "Offset",
            /* numDigits */ DCV::DlogDefaultPrecision,
            /*           */ DCV::STDF_RATIO_LINEAR
            );
    DSP.SetCommonModeOffset(digPins, 0.0);
    Cosmos::MicroSecDelay::wait(settleTime);    

    /*************************************************** GND POGO Tests ******************************************************/

    DCV::GenericDlog::DLogSubtitle("GND POGO Tests");
        FloatM2D simDataGnd(digPins.GetNumPins(), nSamples, vexpect);
        PRISMDcvUtil::connectAwgVcm(srciPins, PRISMDcvUtil::awgVcmDacOnly); // Close AWG VCM Dac
        PRISMDcvUtil::connectDigVcm(digiPins, PRISMDcvUtil::digVcmConnect); // Close DIG VCM Dac and Term Bal Switches
        PRISMDcvUtil::setTermination(digiPins, PRISMDcvUtil::LoZ); // Close Term switches//bhe

        Core::SlotRsrcIter sItr(iPins.GetFilteredTesterBusResource());
        int slot = sItr.getSlotId();
        unsigned int state = 0;
        g_pmu->init(slot);  // one time

        state =
            (CALBUS_HF_WE) | (CALBUS_HF) |
            (CALBUS_HS_WE) | (CALBUS_HS) |
            (CALBUS_LF_WE) | (CALBUS_LF) |
            (CALBUS_LS_WE) | (CALBUS_LS);
        PRISMDcvUtil::connectCalBusToBackplane(*sItr, CALBUS, state);

        // 6 GND Tests
        // Test 1: AWG VCM GND POGO Test
        // Test 2: DIG VCM GND POGO Test
        // Test 3: BP Loopback GND POGO Test
        // Test 4: BN Loopback GND POGO Test
        // Test 5: AP Loopback GND POGO Test
        // Test 6: AN Loopback GND POGO Test
        // Test 7: AP Internal Loopback GND MEMs Test
        // Test 8: AN Internal Loopback GND MEMs Test
        for (int test = 0; test < 8; ++test)
        {
            unsigned int data=0;
            unsigned int srcdata=0;
            unsigned int caldata=0;
            unsigned int term=0;
            std::string limits;
            std::string comment;
            std::string comment2;
            switch (test) {
                case 0:
                    // Close MB_DIG_DUT_ALT_P and MB_DIG_P
                    // Open DUT_VCM_1
                    //Cal Path Setup//bhe
                    state  = PRISMDcvUtil::GPIO_DISCONNECT;
                    state |= PRISMDcvUtil::KLF_GND_CONNECT;
                    state |= PRISMDcvUtil::KHF_PLF_CONNECT;
                    PRISMDcvUtil::connectCalBusToBackplane(*sItr, GPIO, state);
                    caldata = (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) |
                                  (CAL_REL_CAL_HI_WE | 0);
                    // setup the Relay path
                    term = PRISMDcvUtil::termPlus;//bhe
                    data =  DBG_DUT_CONNECT_1_DUT_ALT_P_WE | DBG_DUT_CONNECT_1_DUT_ALT_P
                        | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P
                        | DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_LOOP_N //bhe
                        | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N        //bhe
                        | DBG_DUT_CONNECT_1_DUT_VCM_1_WE ;
                    srcdata =  DBG_DUT_CONNECT_1_DUT_VCM_1_WE ;
                    comment = "Awg Vcm Gnd Pogo Test";
                    limits = "GndLimitsPos0";
                    break;
                case 1:
                    // Close DIG_DUT_ALT_N and MB_DIG_N
                    //Cal Path Setup//bhe
                    state  = PRISMDcvUtil::GPIO_DISCONNECT;
                    state |= PRISMDcvUtil::KLF_GND_CONNECT;
                    state |= PRISMDcvUtil::KHF_PHF_CONNECT;
                    PRISMDcvUtil::connectCalBusToBackplane(*sItr, GPIO, state);
                    caldata = (CAL_REL_CAL_LO_WE | 0) |
                          (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI);
                    term = PRISMDcvUtil::termMinus;//bhe
                    data = DBG_DUT_CONNECT_1_DUT_ALT_N_WE | DBG_DUT_CONNECT_1_DUT_ALT_N
                        | DBG_DUT_CONNECT_1_MB_N_WE       | DBG_DUT_CONNECT_1_MB_N
                        | DBG_DUT_CONNECT_1_LOOP_P_WE     | DBG_DUT_CONNECT_1_LOOP_P //bhe
                        | DBG_DUT_CONNECT_1_MB_P_WE       | DBG_DUT_CONNECT_1_MB_P;        //bhe
                    comment = "Dig Vcm Gnd Pogo Test";
                    limits = "GndLimitsNeg1";
                    break;
                case 2:
                    // Close DIG_BP and MB_DIG_P
                    //Cal Path Setup//bhe
                    state  = PRISMDcvUtil::GPIO_DISCONNECT;
                    state |= PRISMDcvUtil::KLF_GND_CONNECT;
                    state |= PRISMDcvUtil::KHF_PLF_CONNECT;
                    PRISMDcvUtil::connectCalBusToBackplane(*sItr, GPIO, state);
                    caldata = (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) |
                          (CAL_REL_CAL_HI_WE | 0);
                    // setup the Relay path
                    term = PRISMDcvUtil::termPlus;//bhe
                    data = DBG_DUT_CONNECT_1_DUT_BP_WE | DBG_DUT_CONNECT_1_DUT_BP
                        | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P
                        | DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_LOOP_N //bhe
                        | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N;       //bhe
                    comment = "BP Loopback Gnd Pogo Test";
                    comment2 = "BP Loopback Gnd Pogo MEMs Resistance";
                    limits = "GndLimitsPos2";
                    break;
                case 3:
                    // Close DIG_BN and MB_DIG_N
                    //Cal Path Setup//bhe
                    state  = PRISMDcvUtil::GPIO_DISCONNECT;
                    state |= PRISMDcvUtil::KLF_GND_CONNECT;
                    state |= PRISMDcvUtil::KHF_PHF_CONNECT;
                    PRISMDcvUtil::connectCalBusToBackplane(*sItr, GPIO, state);
                    caldata = (CAL_REL_CAL_LO_WE | 0) |
                          (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI);
                    // setup the Relay path
                    term = PRISMDcvUtil::termMinus;//bhe
                    data = DBG_DUT_CONNECT_1_DUT_BN_WE | DBG_DUT_CONNECT_1_DUT_BN
                        | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N
                        | DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_LOOP_P//bhe
                        | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P;        //bhe
                    comment = "BN Loopback Gnd Pogo Test";
                    comment2 = "BN Loopback Gnd Pogo MEMs Resistance";
                    limits = "GndLimitsNeg3";
                    break;
                case 4:
                    // Close DIG_AP and MB_DIG_P
                    //Cal Path Setup//bhe
                    state  = PRISMDcvUtil::GPIO_DISCONNECT;
                    state |= PRISMDcvUtil::KLF_GND_CONNECT;
                    state |= PRISMDcvUtil::KHF_PLF_CONNECT;
                    PRISMDcvUtil::connectCalBusToBackplane(*sItr, GPIO, state);
                    caldata = (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) |
                          (CAL_REL_CAL_HI_WE | 0);
                    // setup the Relay path
                    term = PRISMDcvUtil::termPlus;//bhe
                    data = DBG_DUT_CONNECT_1_DUT_AP_WE | DBG_DUT_CONNECT_1_DUT_AP
                        | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P
                        | DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_LOOP_N //bhe
                        | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N;       //bhe
                    comment = "AP Loopback Gnd Pogo Test";
                    comment2 = "AP Loopback Gnd Pogo MEMs Resistance";
                    limits = "GndLimitsPos4";
                    break;
                case 5:
                    // Close DIG_AN and MB_DIG_N
                    //Cal Path Setup//bhe
                    state  = PRISMDcvUtil::GPIO_DISCONNECT;
                    state |= PRISMDcvUtil::KLF_GND_CONNECT;
                    state |= PRISMDcvUtil::KHF_PHF_CONNECT;
                    PRISMDcvUtil::connectCalBusToBackplane(*sItr, GPIO, state);
                    caldata = (CAL_REL_CAL_LO_WE | 0) |
                          (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI);
                    // setup the Relay path
                    term = PRISMDcvUtil::termMinus;//bhe
                    data = DBG_DUT_CONNECT_1_DUT_AN_WE | DBG_DUT_CONNECT_1_DUT_AN
                        | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N
                        | DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_LOOP_P //bhe
                        | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P        //bhe
                        | DBG_DUT_CONNECT_1_MB_VCM_WE
                        | DBG_DUT_CONNECT_1_DUT_VCM_ALT_WE ;
                    comment = "AN Loopback Gnd Pogo Test";
                    comment2 = "AN Loopback Gnd Pogo MEMs Resistance";
                    limits = "GndLimitsNeg5";
                    break;
                case 6:
                    // Loopback through MEMs switch to AWG
                    //Cal Path Setup//bhe
                    state  = PRISMDcvUtil::GPIO_DISCONNECT;
                    state |= PRISMDcvUtil::KLF_GND_CONNECT;
                    state |= PRISMDcvUtil::KHF_PLF_CONNECT;
                    PRISMDcvUtil::connectCalBusToBackplane(*sItr, GPIO, state);
                    caldata = (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) |
                      (CAL_REL_CAL_HI_WE | 0);
                    // setup the Relay path
                    term = PRISMDcvUtil::termPlus;//bhe
                    data = 
                       DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_LOOP_P                       
                      | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P
                      | DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_LOOP_N
                      | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N;
                    srcdata = 
                       DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_LOOP_P //bhe                        
                      | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P;
                    comment = "AP Internal Loopback Gnd MEMs Test";
                    comment2 = "AP Internal Loopback Gnd MEMs Resistance";
                    limits = "GndLimitsPos6";
                    break;
                 case 7:
                    // Loopback through MEMs switch to AWG
                    //Cal Path Setup//bhe
                    state  = PRISMDcvUtil::GPIO_DISCONNECT;
                    state |= PRISMDcvUtil::KLF_GND_CONNECT;
                    state |= PRISMDcvUtil::KHF_PHF_CONNECT;
                    PRISMDcvUtil::connectCalBusToBackplane(*sItr, GPIO, state);
                    caldata = (CAL_REL_CAL_LO_WE | 0) |
                          (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI);
                    // setup the Relay path
                    term = PRISMDcvUtil::termMinus;//bhe
                    data = 
                      DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_LOOP_P                       
                      | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P
                      | DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_LOOP_N
                      | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N;
                    srcdata = 
                      DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_LOOP_N //bhe                        
                      | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N;

                    comment = "AN Internal Loopback Gnd MEMs Test";
                    comment2 = "AN Internal Loopback Gnd MEMs Resistance";
                    limits = "GndLimitsNeg7";
            }
            // Set AWG (SRC) switches
        for (Core::SegmentRsrcIter awgItr(srciPins.GetFilteredTesterBusResource()); !awgItr.atEnd(); ++awgItr)
            {
                reg.setResource(*awgItr);
                reg.write(DBG_DUT_CONNECT_1, srcdata);
            }
            // Close Dig switches and CAL relay
        for (Core::SegmentRsrcIter digItr(digiPins.GetFilteredTesterBusResource()); !digItr.atEnd(); ++digItr)
            {
                reg.setResource(*digItr);
                reg.write(DBG_DUT_CONNECT_1, data);
                reg.write(CAL_REL, caldata);//Close Cal Bus relay //bhe
            }


            //force voltage from THCTL
            // Glitch seen here on DIG_N and DIG_LOOP_N.  Should be okay,
            // because MEMS are already closed.
            g_pmu->force(slot, 1, 0.0 /*vforce*/, 5.0, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
            g_pmu->close_relay_cal_bus(slot, 1);
            Cosmos::MicroSecDelay::wait(3000);//3ms delay    
            g_pmu->gate_on(slot, 1);
            Cosmos::MicroSecDelay::wait(3000);//3ms delay 

            // Close Term switches//bhe
            PRISMDcvUtil::setTermination(digiPins,static_cast<PRISMDcvUtil::terminationType>(term));
            //hwc.usDelay().wait(reg.getTag(settleTime).get());
            Cosmos::MicroSecDelay::wait(settleTime);    

            g_pmu->force(slot, 1, 0.4 /*vforce*/, 5.0, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
            Cosmos::MicroSecDelay::wait(1000);//1ms delay    

            // Force 1V from AWG_VCM_DAC and DIG_VCM_DAC
            if (test < 6)
              DSP.SetOffsetMode(srcPins, DSP_OFFSET_INTERNAL);
            else 
              DSP.SetOffsetMode(srcPins, DSP_OFFSET_GROUND);
            DSP.SetOffsetMode(digPins, DSP_OFFSET_INTERNAL);
            DSP.SetCommonModeOffset(srcPins, 1.0);
            DSP.SetCommonModeOffset(digPins, 1.0);
            Cosmos::MicroSecDelay::wait(settleTime);    

            //Starting DIG Capture..
            DSP.DefineWaveform(name, digPins);
            DSP.SetSampleRate(name, sampleRate);
            DSP.SetPoints(name, nSamples);
            DSP.Select(name, digPins);   // associate waveform with pins
            DSP.Prepare();
            DSP.Start(digPins);
            DSP.Wait(digPins);
            DSP.Stop(digPins);
            DSP.ReadWaveform(name, digPins, digData, simDataGnd[SITE_1]);

            // Avg measured results to calculate DIG Offset
            FloatS1D digAvg(digPins.GetNumPins());
            for (int idx = 0; idx < digPins.GetNumPins(); ++idx) {
                digAvg[idx] = PRISMDcvUtil::average(digData[SITE_1][idx], nSamples) - offset[idx];
            }
            DiagSupportLib::GetTaskLimits(limits.c_str(), vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
            testPassed &= PRISMDcvUtil::DLog(
                    /* testID    */ ++testID,
                    /* utl_IPinML*/ digiPins,
                    /* FloatS1D  */ digAvg,
                    /* expected  */ vexpect,
                    /* loLim     */ loLim,
                    /* hiLim     */ hiLim,
                    /* scaling   */ DCV::DLOG_SCALE_AUTO,
                    /* units     */ DCV::DLOG_UNIT_VOLT,
                    /* comment   */ comment.c_str(),
                    /* numDigits */ DCV::DlogDefaultPrecision,
                    /*           */ DCV::STDF_RATIO_LINEAR
                    );

            if (test >= 2 && test <= 7) { // AP/AN Internal Loopback Gnd MEMs Test
              // Dlog path resistance to find potentially compromised MEMs switches
              FloatS1D rMems(digPins.GetNumPins());
              rMems = (-(MATH.Abs(digAvg) + 0.4) / (MATH.Abs(digAvg) - (1 - 0.4)) * 49.87511 - 49.9);

              if (test == 6 || test == 7)
                rMems = rMems / 4.0;
              else
                rMems = rMems / 2.0;
              
              DiagSupportLib::GetTaskLimits("MEMsResistance", vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
              testPassed &= PRISMDcvUtil::DLog(
                  /* testID    */ testID+1000,
                  /* utl_IPinML*/ digiPins,
                  /* FloatS1D  */ rMems,
                  /* expected  */ vexpect,
                  /* loLim     */ loLim,
                  /* hiLim     */ hiLim,
                  /* scaling   */ DCV::DLOG_SCALE_AUTO,
                  /* units     */ DCV::DLOG_UNIT_OHM,
                  /* comment   */ comment2.c_str(),
                  /* numDigits */ DCV::DlogDefaultPrecision,
                  /*           */ DCV::STDF_RATIO_LINEAR
                  );

            }


            // cleanup THCTL //bhe
            g_pmu->force(slot, 1, 0.0 /*vforce*/, 5.0, 0.000, 10.0e-3, DcvPmu::ForceVoltage);

            // Force 0V to avoid hot-switching
            DSP.SetCommonModeOffset(digPins+srcPins, 0.0);
            Cosmos::MicroSecDelay::wait(1000);//1ms delay    

            // Reset Term switches//bhe
            PRISMDcvUtil::setTermination(digiPins, PRISMDcvUtil::LoZ);
            Cosmos::MicroSecDelay::wait(1000);//1ms delay 
            
            g_pmu->gate_off(slot, 1);
            g_pmu->open_relay_cal_bus(slot, 1);  // force first, then gate off!
            Cosmos::MicroSecDelay::wait(1000);//1ms delay    

            //Reset GPIO switches//bhe
            state  = PRISMDcvUtil::GPIO_DISCONNECT;
                state |= PRISMDcvUtil::KLF_GND_CONNECT;
                PRISMDcvUtil::connectCalBusToBackplane(*sItr, GPIO, state);
            Cosmos::MicroSecDelay::wait(1000);//1ms delay    

            // Open all DUT Connect Relays
            PRISMDcvUtil::shortHfToLf(digiPins);
            Cosmos::MicroSecDelay::wait(settleTime);//1ms delay    
            for (Core::SegmentRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
                reg.setResource(*sItr);
                unsigned calrel = (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) |
                      (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI);
                reg.write(CAL_REL, calrel);
                Cosmos::MicroSecDelay::wait(settleTime);//1ms delay    
                reg.write(DBG_DUT_CONNECT_1, openAll);
            }
            Cosmos::MicroSecDelay::wait(settleTime);//1ms delay    
            PRISMDcvUtil::openHfToLf(digiPins);
            Cosmos::MicroSecDelay::wait(settleTime);//1ms delay    
        } // for test

        // Disconnect //bhe
        state =
            (CALBUS_HF_WE) | (0) |
            (CALBUS_HS_WE) | (0) |
            (CALBUS_LF_WE) | (0) |
            (CALBUS_LS_WE) | (0);
        PRISMDcvUtil::connectCalBusToBackplane(*sItr, CALBUS, state);
        Cosmos::MicroSecDelay::wait(settleTime);//1ms delay    

        state  = PRISMDcvUtil::GPIO_DISCONNECT;
                PRISMDcvUtil::connectCalBusToBackplane(*sItr, GPIO, state);
        Cosmos::MicroSecDelay::wait(settleTime);//1ms delay    

        // Open all loopback and cal bus switches
        PRISMDcvUtil::disconnectAll(iPins);
        // need to wait for queued delay
        hwc.usDelay() |= reg.getTag(settleTime).get(); // 1 msec delay
        hwc.usDelay().wait();
        Cosmos::MicroSecDelay::wait(settleTime);//1ms delay    

    /***************************************************AWG VCM Test******************************************************/
    DCV::GenericDlog::DLogSubtitle("AWG VCM Test");
    PRISMDcvUtil::connectAwgVcm(srciPins, PRISMDcvUtil::awgVcmConnectBoth); // Close AWG VCM Dac
    PRISMDcvUtil::connectDigVcm(digiPins, PRISMDcvUtil::digVcmConnect); // Close DIG VCM Dac and Term Bal Switches
    PRISMDcvUtil::setTermination(digiPins, PRISMDcvUtil::LoZ); // Close Term switches

    for (Core::SegmentRsrcIter digItr(digiPins.GetFilteredTesterBusResource()); !digItr.atEnd(); ++digItr)
    {
        reg.setResource(*digItr);
        // Close MB_DIG_DUT_ALT_P and MB_DIG_P
        reg.write(DBG_DUT_CONNECT_1, DBG_DUT_CONNECT_1_DUT_ALT_P_WE | DBG_DUT_CONNECT_1_DUT_ALT_P
                | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P
                | DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_LOOP_N //bhe
                | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N);   //bhe
        Cosmos::MicroSecDelay::wait(settleTime); // 1ms delay    
        //Close Cal relay //bhe
        reg.write(CAL_REL,(CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) | (CAL_REL_CAL_HI_WE | 0) );
        Cosmos::MicroSecDelay::wait(settleTime); // 1ms delay    
    }
    // set the GPIO relay //bhe
    state  = PRISMDcvUtil::GPIO_DISCONNECT;
    state |= PRISMDcvUtil::KLF_GND_CONNECT;
    state |= PRISMDcvUtil::KLF_PLF_CONNECT;
    PRISMDcvUtil::connectCalBusToBackplane(*sItr, GPIO, state);
    Cosmos::MicroSecDelay::wait(settleTime); // 1ms delay    

    // Iteration 0: Close AWG_DUT_VCM_1, Expect -523mV
    // Iteration 1: Close AWG_DUT_VCM_2, Expect -594mV
    for (int itr = 0; itr < 2; ++itr)
    {
        unsigned int data=0;
        unsigned int digdata=0;
        std::string comment;
        switch (itr) {
            case 0:
                // Close AWG_DUT_VCM_1
                data = DBG_DUT_CONNECT_1_DUT_VCM_1_WE | DBG_DUT_CONNECT_1_DUT_VCM_1 |
                       DBG_DUT_CONNECT_1_MB_VCM_WE | DBG_DUT_CONNECT_1_MB_VCM;
                digdata = DBG_DUT_CONNECT_1_DUT_VCM_1_WE ;
                DiagSupportLib::GetTaskLimits("Limits_0_Pos", vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
                comment = "Awg Vcm Relay Test 1 (AWG_DUT_VCM_1, MB_AWG_VCM, MB_DIG_DUT_ALT_P Closed)";
                break;
            case 1:
                // Open AWG_DUT_VCM_1 and Close AWG_DUT_VCM_2
                data = DBG_DUT_CONNECT_1_DUT_VCM_1_WE | DBG_DUT_CONNECT_1_DUT_VCM_2_WE | DBG_DUT_CONNECT_1_DUT_VCM_2;
                DiagSupportLib::GetTaskLimits("Limits_0_Pos", vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
                comment = "Awg Vcm Relay Test 2 (AWG_DUT_VCM_2, MB_AWG_VCM, MB_DIG_DUT_ALT_P Closed)";
                break;
        }
        // Close Awg switches
        for (Core::SegmentRsrcIter awgItr(srciPins.GetFilteredTesterBusResource()); !awgItr.atEnd(); ++awgItr)
        {
            reg.setResource(*awgItr);
            reg.write(DBG_DUT_CONNECT_1, data);
        }
        // Set Dig switches
        for (Core::SegmentRsrcIter digItr(digiPins.GetFilteredTesterBusResource()); !digItr.atEnd(); ++digItr)
        {
            reg.setResource(*digItr);
            reg.write(DBG_DUT_CONNECT_1, digdata);
        }
        Cosmos::MicroSecDelay::wait(settleTime); // 1ms delay    

        PRISMDcvUtil::setTermination(digiPins, PRISMDcvUtil::HiZ); // Close Term switches//bhe
        Cosmos::MicroSecDelay::wait(settleTime); // 1ms delay    

        // Force 1 V from AWG_VCM_DAC and DIG_VCM_DAC
        DSP.SetCommonModeOffset(digPins+srcPins, 1.0);
        Cosmos::MicroSecDelay::wait(settleTime); // 1ms delay    

        FloatM2D simDataAwgVcm(digPins.GetNumPins(), nSamples, vexpect);
        //Starting DIG Capture..
        DSP.DefineWaveform(name, digPins);
        DSP.SetSampleRate(name, sampleRate);
        DSP.SetRange(name, 2.0);
        DSP.SetPoints(name, nSamples);
        DSP.Select(name, digPins);   // associate waveform with pins
        DSP.Prepare();
        DSP.Start(digPins);
        DSP.Wait(digPins);
        DSP.Stop(digPins);
        DSP.ReadWaveform(name, digPins, digData, simDataAwgVcm[SITE_1]);

        // Avg measured results
        FloatS1D digAvg(digPins.GetNumPins());
        for (int idx = 0; idx < digPins.GetNumPins(); ++idx) {
            digAvg[idx] = PRISMDcvUtil::average(digData[SITE_1][idx], nSamples) - offset[idx];
        }

        testPassed &= PRISMDcvUtil::DLog(
                /* testID    */ ++testID,
                /* utl_IPinML*/ digiPins,
                /* FloatS1D  */ digAvg,
                /* expected  */ vexpect,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ comment.c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR
                );

        // Force 0 V from AWG_VCM_DAC and DIG_VCM_DAC
        DSP.SetCommonModeOffset(digPins+srcPins, 0.0);
        Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  

        // Force 0V to avoid hot-switching
        PRISMDcvUtil::setTermination(digiPins, PRISMDcvUtil::LoZ); // Close Term switches //bhe
        Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  
    }

    //Open all GPIO relay //bhe
    state  = PRISMDcvUtil::GPIO_DISCONNECT;
    PRISMDcvUtil::connectCalBusToBackplane(*sItr, GPIO, state);
    Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  

    // Open all loopback and cal bus switches
    PRISMDcvUtil::disconnectAll(iPins);
    // need to wait for queued delay
    hwc.usDelay() |= reg.getTag(settleTime).get(); // 1 msec delay
    hwc.usDelay().wait();
    Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  

    /***************************************************DIG VCM Test******************************************************/
    DCV::GenericDlog::DLogSubtitle("DIG VCM Test");
    PRISMDcvUtil::connectAwgVcm(srciPins, PRISMDcvUtil::awgVcmConnectBoth); // Close AWG VCM Dac
    PRISMDcvUtil::connectDigVcm(digiPins, PRISMDcvUtil::digVcmConnect); // Close DIG VCM Dac and Term Bal Switches
    PRISMDcvUtil::setTermination(digiPins, PRISMDcvUtil::LoZ); // Close Term switches

    for (Core::SegmentRsrcIter digItr(digiPins.GetFilteredTesterBusResource()); !digItr.atEnd(); ++digItr)
    {
        reg.setResource(*digItr);
        //Close Cal relay //bhe
        reg.write(CAL_REL,(CAL_REL_CAL_LO_WE | 0) | (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI) );
        Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  
    }
    // set the GPIO relay //bhe
    state  = PRISMDcvUtil::GPIO_DISCONNECT;
    state |= PRISMDcvUtil::KLF_GND_CONNECT;
    state |= PRISMDcvUtil::KLF_PHF_CONNECT;
    PRISMDcvUtil::connectCalBusToBackplane(*sItr, GPIO, state);
    Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  

    // Iteration 0: Close DIG_DUT_VCM_1, Expect 523mV
    // Iteration 1: Close DIG_DUT_VCM_2, Expect 594mV
    for (int itr = 0; itr < 2; ++itr)
    {
        unsigned int data=0;
        unsigned int srcdata=0;
        std::string comment;
        switch (itr) {
            case 0:
                // Close MB_DIG_N, MB_DIG_DUT_ALT_N and DIG_DUT_VCM_1, MB_DIG_VCM
                data = DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N
                    | DBG_DUT_CONNECT_1_DUT_ALT_N_WE | DBG_DUT_CONNECT_1_DUT_ALT_N
                    | DBG_DUT_CONNECT_1_DUT_VCM_1_WE | DBG_DUT_CONNECT_1_DUT_VCM_1
                    | DBG_DUT_CONNECT_1_MB_VCM_WE | DBG_DUT_CONNECT_1_MB_VCM
                    | DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_LOOP_P //bhe
                    | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P;    //bhe
                srcdata = DBG_DUT_CONNECT_1_DUT_VCM_1_WE ;
                DiagSupportLib::GetTaskLimits("Limits_0_Neg", vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
                comment = "Dig Vcm Relay Test 1 (DIG_DUT_VCM_1, MB_DIG_VCM, MB_DIG_DUT_ALT_N Closed)";
                break;
            case 1:
                // Close MB_DIG_N, MB_DIG_DUT_ALT_N and DIG_DUT_VCM_2, MB_DIG_VCM
                data = DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N
                    | DBG_DUT_CONNECT_1_DUT_ALT_N_WE | DBG_DUT_CONNECT_1_DUT_ALT_N
                    | DBG_DUT_CONNECT_1_DUT_VCM_2_WE | DBG_DUT_CONNECT_1_DUT_VCM_2
                    | DBG_DUT_CONNECT_1_MB_VCM_WE | DBG_DUT_CONNECT_1_MB_VCM
                    | DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_LOOP_P //bhe
                    | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P;    //bhe
                DiagSupportLib::GetTaskLimits("Limits_0_Neg", vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
                comment = "Dig Vcm Relay Test 2 (DIG_DUT_VCM_2, MB_DIG_VCM, MB_DIG_DUT_ALT_N Closed)";
                break;
        }
        // Close Dig switches
        for (Core::SegmentRsrcIter digItr(digiPins.GetFilteredTesterBusResource()); !digItr.atEnd(); ++digItr)
        {
          reg.setResource(*digItr);
          reg.write(DBG_DUT_CONNECT_1, data);
          Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  
        }
        // Set Awg switches
        for (Core::SegmentRsrcIter awgItr(srciPins.GetFilteredTesterBusResource()); !awgItr.atEnd(); ++awgItr)
        {
          reg.setResource(*awgItr);
          reg.write(DBG_DUT_CONNECT_1, srcdata);
          Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  
        }

        PRISMDcvUtil::setTermination(digiPins, PRISMDcvUtil::HiZ); // Close Term switches//bhe
        Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  

        // Force 1 V from AWG_VCM_DAC and DIG_VCM_DAC
        DSP.SetCommonModeOffset(digPins+srcPins, 1.0);
        Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  

        FloatM2D simDataDigVcm(digPins.GetNumPins(), nSamples, vexpect);
        //Starting DIG Capture..
        DSP.DefineWaveform(name, digPins);
        DSP.SetSampleRate(name, sampleRate);
        DSP.SetRange(name, 2.0);
        DSP.SetPoints(name, nSamples);
        DSP.Select(name, digPins);   // associate waveform with pins
        DSP.Prepare();
        DSP.Start(digPins);
        DSP.Wait(digPins);
        DSP.Stop(digPins);
        DSP.ReadWaveform(name, digPins, digData, simDataDigVcm[SITE_1]);

        // Avg measured results
        FloatS1D digAvg(digPins.GetNumPins());
        for (int idx = 0; idx < digPins.GetNumPins(); ++idx) {
            digAvg[idx] = PRISMDcvUtil::average(digData[SITE_1][idx], nSamples) - offset[idx];
        }

        testPassed &= PRISMDcvUtil::DLog(
                /* testID    */ ++testID,
                /* utl_IPinML*/ digiPins,
                /* FloatS1D  */ digAvg,
                /* expected  */ vexpect,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ comment.c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR
                );

         // Force 0 V from AWG_VCM_DAC and DIG_VCM_DAC
        DSP.SetCommonModeOffset(digPins+srcPins, 0.0);
        //hwc.usDelay().wait(reg.getTag(settleTime).get());
        Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  

       // Force 0V to avoid hot-switching
        PRISMDcvUtil::setTermination(digiPins, PRISMDcvUtil::LoZ); // Close Term switches//bhe
        Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  

       // Open all DUT Connect Relays
        for (Core::SegmentRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
            reg.setResource(*sItr);
            reg.write(DBG_DUT_CONNECT_1, openAll);
        }
        Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  
    }

    //Open all GPIO relay //bhe
    state  = PRISMDcvUtil::GPIO_DISCONNECT;
    PRISMDcvUtil::connectCalBusToBackplane(*sItr, GPIO, state);
    Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  

    // Open all loopback and cal bus switches
    PRISMDcvUtil::disconnectAll(iPins);
    // need to wait for queued delay
    hwc.usDelay() |= reg.getTag(settleTime).get(); // 1 msec delay
    hwc.usDelay().wait();
    Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  

    /*************************************************** AWG/DIG Loopback Tests ******************************************************/
    DCV::GenericDlog::DLogSubtitle("AWG/DIG Loopback Tests");
    PRISMDcvUtil::connectAwgVcm(srciPins, PRISMDcvUtil::awgVcmDacOnly); // Close AWG VCM Dac
    PRISMDcvUtil::connectDigVcm(digiPins, PRISMDcvUtil::digVcmConnect); // Close DIG VCM Dac and Term Bal Switches
    PRISMDcvUtil::setTermination(digiPins, PRISMDcvUtil::LoZ); // Close Term switches

    // 4 Loopback Tests
    // Test 0: BP Loopback Test
    // Test 1: BN Loopback Test
    // Test 2: AP Loopback Test
    // Test 3: AN Loopback Test
    for (int itr = 0; itr < 8; ++itr)
    {
        unsigned int dataSrc=0;
        unsigned int dataDig=0;
        unsigned int dataCal=0;
        std::string comment;
        //bool writeSrc(true);
        switch (itr) {
            case 0:
                // Close  MB_DIG_P, DIG_BP and MB_AWG_P, AWG_BP,
                //Cal Path Setup//bhe
                state  = PRISMDcvUtil::GPIO_DISCONNECT;
                state |= PRISMDcvUtil::KLF_GND_CONNECT;
                state |= PRISMDcvUtil::KLF_PLF_CONNECT;
                PRISMDcvUtil::connectCalBusToBackplane(*sItr, GPIO, state);
                dataCal = (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) |
                          (CAL_REL_CAL_HI_WE | 0);
                // setup the Relay path
                dataSrc =  DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P
                        | DBG_DUT_CONNECT_1_DUT_BP_WE | DBG_DUT_CONNECT_1_DUT_BP
                        | DBG_DUT_CONNECT_1_DUT_VCM_1_WE ;
                dataDig =  DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P
                        | DBG_DUT_CONNECT_1_DUT_BP_WE | DBG_DUT_CONNECT_1_DUT_BP
                        | DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_LOOP_N //bhe
                        | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N        //bhe
                        | DBG_DUT_CONNECT_1_DUT_VCM_1_WE ;
                comment = "BP Loopback Test 1";
                DiagSupportLib::GetTaskLimits("Limits_1_Pos0", vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
                break;
            case 1:
                // Close  MB_DIG_P, DIG_BP and MB_AWG_P, AWG_DUT_ALT_P
                //Cal Path Setup//bhe
                state  = PRISMDcvUtil::GPIO_DISCONNECT;
                state |= PRISMDcvUtil::KLF_GND_CONNECT;
                state |= PRISMDcvUtil::KLF_PLF_CONNECT;
                PRISMDcvUtil::connectCalBusToBackplane(*sItr, GPIO, state);
                dataCal = (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) |
                          (CAL_REL_CAL_HI_WE | 0);
                // setup the Relay path
                dataSrc =  DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P
                        | DBG_DUT_CONNECT_1_DUT_ALT_P_WE | DBG_DUT_CONNECT_1_DUT_ALT_P;
                dataDig =  DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P
                        | DBG_DUT_CONNECT_1_DUT_BP_WE | DBG_DUT_CONNECT_1_DUT_BP
                        | DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_LOOP_N //bhe
                        | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N;        //bhe
                comment = "BP Loopback Test 2";
                DiagSupportLib::GetTaskLimits("Limits_1_Pos1", vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
                break;
            case 2:
                // Close MB_DIG_N, DIG_BN and MB_AWG_N, AWG_BN
                //Cal Path Setup//bhe
                state  = PRISMDcvUtil::GPIO_DISCONNECT;
                state |= PRISMDcvUtil::KLF_GND_CONNECT;
                state |= PRISMDcvUtil::KLF_PHF_CONNECT;
                PRISMDcvUtil::connectCalBusToBackplane(*sItr, GPIO, state);
                dataCal = (CAL_REL_CAL_LO_WE | 0) |
                          (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI);
                // setup the Relay path
                dataSrc = DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N
                    | DBG_DUT_CONNECT_1_DUT_BN_WE | DBG_DUT_CONNECT_1_DUT_BN;
                dataDig = DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N
                    | DBG_DUT_CONNECT_1_DUT_BN_WE | DBG_DUT_CONNECT_1_DUT_BN
                    | DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_LOOP_P //bhe
                    | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P;    //bhe
                comment = "BN Loopback Test 1";
                DiagSupportLib::GetTaskLimits("Limits_1_Neg2", vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
                break;
            case 3:
                // Close MB_DIG_N, DIG_BN and MB_AWG_N, AWG_DUT_ALT_N
                //Cal Path Setup//bhe
                state  = PRISMDcvUtil::GPIO_DISCONNECT;
                state |= PRISMDcvUtil::KLF_GND_CONNECT;
                state |= PRISMDcvUtil::KLF_PHF_CONNECT;
                        PRISMDcvUtil::connectCalBusToBackplane(*sItr, GPIO, state);
                dataCal = (CAL_REL_CAL_LO_WE | 0) |
                          (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI);
                // setup the Relay path
                dataSrc = DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N
                    | DBG_DUT_CONNECT_1_DUT_ALT_N_WE | DBG_DUT_CONNECT_1_DUT_ALT_N;
                dataDig = DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N
                    | DBG_DUT_CONNECT_1_DUT_BN_WE | DBG_DUT_CONNECT_1_DUT_BN
                    | DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_LOOP_P //bhe
                    | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P;    //bhe
                comment = "BN Loopback Test 2";
                DiagSupportLib::GetTaskLimits("Limits_1_Neg3", vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
                break;
            case 4:
                // Close MB_DIG_P, DIG_AP and MB_AWG_P, AWG_AP
                //Cal Path Setup//bhe
                state  = PRISMDcvUtil::GPIO_DISCONNECT;
                state |= PRISMDcvUtil::KLF_GND_CONNECT;
                state |= PRISMDcvUtil::KLF_PLF_CONNECT;
                PRISMDcvUtil::connectCalBusToBackplane(*sItr, GPIO, state);
                dataCal = (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) |
                          (CAL_REL_CAL_HI_WE | 0);
                // setup the Relay path
                dataSrc = DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P
                    | DBG_DUT_CONNECT_1_DUT_AP_WE | DBG_DUT_CONNECT_1_DUT_AP;
                dataDig = DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P
                    | DBG_DUT_CONNECT_1_DUT_AP_WE | DBG_DUT_CONNECT_1_DUT_AP
                    | DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_LOOP_N //bhe
                    | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N;        //bhe
                comment = "AP Loopback Test 1";
                DiagSupportLib::GetTaskLimits("Limits_1_Pos4", vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
                break;
            case 5:
                // Close MB_DIG_P, DIG_AP and AWG_DUT_VCM_ALT, MB_AWG_VCM
                //Cal Path Setup//bhe
                state  = PRISMDcvUtil::GPIO_DISCONNECT;
                state |= PRISMDcvUtil::KLF_GND_CONNECT;
                state |= PRISMDcvUtil::KLF_PLF_CONNECT;
                PRISMDcvUtil::connectCalBusToBackplane(*sItr, GPIO, state);
                dataCal = (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) |
                          (CAL_REL_CAL_HI_WE | 0);
                // setup the Relay path
                dataSrc = DBG_DUT_CONNECT_1_MB_VCM_WE | DBG_DUT_CONNECT_1_MB_VCM
                    | DBG_DUT_CONNECT_1_DUT_VCM_ALT_WE | DBG_DUT_CONNECT_1_DUT_VCM_ALT;
                dataDig = DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P
                    | DBG_DUT_CONNECT_1_DUT_AP_WE | DBG_DUT_CONNECT_1_DUT_AP
                    | DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_LOOP_N //bhe
                    | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N;        //bhe
                comment = "AP Loopback Test 2";
                DiagSupportLib::GetTaskLimits("Limits_1_Pos5", vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
                break;
            case 6:
                // Close MB_DIG_N, DIG_AN, MB_DIG_VCM and MB_AWG_N, AWG_AN
                //Cal Path Setup//bhe
                state  = PRISMDcvUtil::GPIO_DISCONNECT;
                state |= PRISMDcvUtil::KLF_GND_CONNECT;
                state |= PRISMDcvUtil::KLF_PHF_CONNECT;
                PRISMDcvUtil::connectCalBusToBackplane(*sItr, GPIO, state);
                dataCal = (CAL_REL_CAL_LO_WE | 0) |
                          (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI);
                // setup the Relay path
                dataSrc = DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N
                    | DBG_DUT_CONNECT_1_DUT_AN_WE | DBG_DUT_CONNECT_1_DUT_AN
                    | DBG_DUT_CONNECT_1_MB_VCM_WE;
                dataDig = DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N
                    | DBG_DUT_CONNECT_1_DUT_AN_WE | DBG_DUT_CONNECT_1_DUT_AN
                    | DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_LOOP_P //bhe
                    | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P;    //bhe
                comment = "AN Loopback Test 1";
                DiagSupportLib::GetTaskLimits("Limits_1_Neg6", vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
                break;
            case 7:
                // Close MB_DIG_N, DIG_AN, DIG_DUT_VCM_ALT, MB_DIG_VCM
                //Cal Path Setup//bhe
                state  = PRISMDcvUtil::GPIO_DISCONNECT;
                state |= PRISMDcvUtil::KLF_GND_CONNECT;
                state |= PRISMDcvUtil::KLF_PHF_CONNECT;
                PRISMDcvUtil::connectCalBusToBackplane(*sItr, GPIO, state);
                dataCal = (CAL_REL_CAL_LO_WE | 0) |
                          (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI);
                // setup the Relay path
                dataSrc = DBG_DUT_CONNECT_1_MB_VCM_WE;
                dataDig = DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N
                    | DBG_DUT_CONNECT_1_DUT_AN_WE | DBG_DUT_CONNECT_1_DUT_AN
                    | DBG_DUT_CONNECT_1_MB_VCM_WE | DBG_DUT_CONNECT_1_MB_VCM
                    | DBG_DUT_CONNECT_1_DUT_VCM_ALT_WE | DBG_DUT_CONNECT_1_DUT_VCM_ALT
                    | DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_LOOP_P //bhe
                    | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P;    //bhe
                comment = "AN Loopback Test 2";
                DiagSupportLib::GetTaskLimits("Limits_1_Neg7", vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
                break;
        }

        if(itr != 7) // Avoid unnecessary writes
        {
            // Close Awg switches
            for (Core::SegmentRsrcIter awgItr(srciPins.GetFilteredTesterBusResource()); !awgItr.atEnd(); ++awgItr)
            {
                reg.setResource(*awgItr);
                reg.write(DBG_DUT_CONNECT_1, dataSrc);
                Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  
           }
        }
        // Close Dig switches
        for (Core::SegmentRsrcIter digItr(digiPins.GetFilteredTesterBusResource()); !digItr.atEnd(); ++digItr)
        {
            reg.setResource(*digItr);
            reg.write(DBG_DUT_CONNECT_1, dataDig);
            reg.write(CAL_REL, dataCal);//Close Cal Bus relay //bhe
            Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  
        }

        PRISMDcvUtil::setTermination(digiPins, PRISMDcvUtil::HiZ); // Close Term switches//bhe
        Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  

        // Force 1V from AWG_VCM_DAC and DIG_VCM_DAC
        //DSP.SetOffsetMode(digPins+srcPins, DSP_OFFSET_INTERNAL);
        DSP.SetCommonModeOffset(digPins+srcPins, 1.0);
        Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  

        FloatM2D simDataLoopback(digPins.GetNumPins(), nSamples, vexpect);
        //Starting DIG Capture..
        DSP.DefineWaveform(name, digPins);
        DSP.SetSampleRate(name, sampleRate);
        DSP.SetRange(name, 2.0);
        DSP.SetPoints(name, nSamples);
        DSP.Select(name, digPins);   // associate waveform with pins
        DSP.Prepare();
        DSP.Start(digPins);
        DSP.Wait(digPins);
        DSP.Stop(digPins);
        DSP.ReadWaveform(name, digPins, digData, simDataLoopback[SITE_1]);

        // Avg measured results to calculate DIG Offset
        FloatS1D digAvg(digPins.GetNumPins());
        for (int idx = 0; idx < digPins.GetNumPins(); ++idx) {
            digAvg[idx] = PRISMDcvUtil::average(digData[SITE_1][idx], nSamples) - offset[idx];
        }

        testPassed &= PRISMDcvUtil::DLog(
                /* testID    */ ++testID,
                /* utl_IPinML*/ digiPins,
                /* FloatS1D  */ digAvg,
                /* expected  */ vexpect,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ comment.c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR
                );

        DSP.SetCommonModeOffset(digPins+srcPins, 0.0);
        //hwc.usDelay().wait(reg.getTag(settleTime).get());
        Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  

        // Force 0V to avoid hot-switching
        PRISMDcvUtil::setTermination(digiPins, PRISMDcvUtil::LoZ); // Close Term switches//bhe
        Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  

        //Reset GPIO switches//bhe
        state  = PRISMDcvUtil::GPIO_DISCONNECT;
        state |= PRISMDcvUtil::KLF_GND_CONNECT;
        PRISMDcvUtil::connectCalBusToBackplane(*sItr, GPIO, state);
        Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  

        PRISMDcvUtil::shortHfToLf(digiPins);
        Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  
        // Open all DUT Connect Relays
        for (Core::SegmentRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
            reg.setResource(*sItr);
            unsigned calrel = (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) |
                  (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI);
            reg.write(CAL_REL, calrel);
            Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  
            reg.write(DBG_DUT_CONNECT_1, openAll);
        }
        Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  
        PRISMDcvUtil::openHfToLf(digiPins);
        hwc.usDelay() |= reg.getTag(settleTime).get(); // 1 msec delay
        hwc.usDelay().wait();
        Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  
    } // for test

    //Open all GPIO relay //bhe
    state  = PRISMDcvUtil::GPIO_DISCONNECT;
    PRISMDcvUtil::connectCalBusToBackplane(*sItr, GPIO, state);
    Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  

    // Open all loopback and cal bus switches
    PRISMDcvUtil::disconnectAll(iPins);
    // need to wait for queued delay
    hwc.usDelay() |= reg.getTag(settleTime).get(); // 1 msec delay
    hwc.usDelay().wait();
    Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  

    return testPassed;
}

LTXC::DCVAPI::DiagStatus PRISM_DutIo::Execute(const utl_IPinML& iPins)
{
    DCV::GenericDlog::useRegistry(PRISM_ck_Registry);
    DCV::GenericDlog::DLogTestTitle("DutIo Chk");

    bool testPassed = true;
    Core::SlotRsrcIter sItr(iPins.GetFilteredTesterBusResource());
    for ( ; !sItr.atEnd(); ++sItr) {
        UTL::PinML srcPins;
        UTL::PinML digPins;
        utl_IPinML srciPins;
        utl_IPinML digiPins;
        Core::Resource  awgPinsRsrc("AWGPRISM");
        Core::Resource  digPinsRsrc("DIGPRISM");
        awgPinsRsrc &= (*sItr);
        digPinsRsrc &= (*sItr);

        // Build the slot-specific PinML for source (AWG) and digitizer pins.
        for (Core::RsrcItemIter rItr(awgPinsRsrc); !rItr.atEnd(); ++rItr) {
            int pgid = (utl_PinSRec::Lookup((*rItr).getFirstResourceItem())).GetPgid();
            UTL::PinML tmpPinML = UTL_GetPinMLFromPgid(pgid);
            srcPins += tmpPinML;
        }
        for (Core::RsrcItemIter rItr(digPinsRsrc); !rItr.atEnd(); ++rItr) {
            int pgid = (utl_PinSRec::Lookup((*rItr).getFirstResourceItem())).GetPgid();
            UTL::PinML tmpPinML = UTL_GetPinMLFromPgid(pgid);
            digPins += tmpPinML;
        }
        UTL::PinML slotPins(srcPins + digPins);
        utl_IPinML slotiPins = UTL_GetInternalPinML(slotPins);

        testPassed &= PRISM_DutIo::ExecutePerSlot(slotiPins);

    }
    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void PRISM_DutIo::TaskCleanup(const utl_IPinML& iPins)
{
    // Open all loopback and cal bus switches
    PRISMDcvUtil::disconnectAll(iPins);
    Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  
}

// ---------------------------------------------------------------------------
