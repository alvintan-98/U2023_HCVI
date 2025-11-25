//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2017 by Xcerra, Milpitas, California.                               //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: SD1_BasicTests.cpp
// Created: March 14, 2017
// Description:
//             Implementation for SD1 basic test functions.
//
//////////////////////////////////////////////////////////////////////////////////////

#include "SD1_Check_TestID_Registry.h"    // for SD1_ck_Registry
#include "SD1_BasicTests.h"
#include "UDSDiagSupport.h"
#include "PinSupport.h"

#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SlotRsrcIter.h"     //for SlotRsrcIter
#include "testerbus/resource/RsrcItemIter.h"     //for RsrcItemIter 

#include "SYSTEMDiag.h"                      // for UTL_SYSTEMDIAG
#include "UnisonDlog.h"
#include "dev/DcvPowerMonitor.h"
#include "dev/PinGroupFilter.h"
#include "XDB/Phoenix/derived/registers/PHX_HSI1X.h"
#include "XDB/Phoenix/derived/registers/CPIN_ONLY.h"
#include "tailor/config/infrastructure/TailorInstrument.h"
#include "EventBusTest.h"

#include "config/phx_hsi1x/SV3D_RegDefinition.h"

#include "support_lib/helios_sv3/helios.h"
#include "support_lib/hsix/resource_converter/sv3dResourceConverter.h"


#include "../common/SD1_DiagUtil.h"
#include "../common/SD_PpmuUtil.h"

using namespace UTL;
using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;    // for DLOG
using namespace Core;
using namespace LTXC::PHX_HSI1X::SEG1;
using namespace LTXC::HELIOS::SV3D;
using Helios::SV3DResourceConverter;

namespace LTXC
{
    namespace Core
    {
        class Register;
    };
};

namespace
{
    // return true is on simulator
    bool isSim()
    {
        static bool isSim = TesterBusIf::isSimMode();
        return isSim;
    }

#if SD1_DEBUG
    int showDebug(1);
#else
    int showDebug(0);
#endif

    int verbose = 0;        // verbosity level for debugging
};

/************************************************************************
 * Get HELIOS Revision
 ************************************************************************/
static bool GetFpgaRev(const utl_IPinML& iPins) 
{
    bool status = true;

    int  readRev  = 0x0, regAddr = 0x0;
    int  sd1LoRev = 0x1, sd1HiRev = 0xfe;
    int  sd1Rev  = 0x0;
    char dlogMsg[256];

    // Get resources
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register  &reg(hwc.getRegister());

    //loop on all resources: regFmt=0, bus register, set the right segment
    for (SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
    {
        int slot = rItr.getSlotId();  
        int segNum = 1;

        Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
        RegisterBus &regBus(instr->getRegisterBusByIndex(segNum));
        reg.setRegisterBus(regBus);  

        // Get SD1 FPGA Revision
        regAddr = PHX_HSI1X::SEG1::HELIOS::FPGA_REV;
        readRev = reg.read(regAddr);

        if (isSim())
        { readRev = sd1LoRev; }

        if (readRev == static_cast<int> (0xdeadbad1))
        {
            status = false;
            snprintf(dlogMsg, sizeof(dlogMsg), "ERROR: SD1 Rev=0xdeadbad1");
            DCV::GenericDlog::DLogFailMessage(slot,0,0,dlogMsg,"");
        }
        else
        { sd1Rev = readRev & PHX_HSI1X::SEG1::HELIOS::FPGA_REV_REV; }

        // dlog
        status &= DCV::GenericDlog::DLog(10, "SD1 Rev",
                                         sd1Rev, sd1LoRev, sd1HiRev,
                                         U_HEX16, "", slot, 0);
    }

    return status;
}

/************************************************************************
 * TestChipId()
 ************************************************************************/
static bool TestChipId(const utl_IPinML& iPins)
{
    bool status=true;

    // Get PDIG FPGA revisions
    status &= GetFpgaRev(iPins);

    return status;
}

//=======================================================================
// SD1_ChipIdTest::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus SD1_ChipIdTest::Execute(const utl_IPinML& iPins)
{
    bool status = true;

    // Log test title
    GenericDlog::useRegistry(SD1_ck_Registry);
    GenericDlog::DLogTestTitle("Board ID Chk"); 

    // Get task parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    //BasicTest.verbose = verbose;

    // Get resource
    PinGroupFilter filtGrpPerSlot(iPins, 1); // 1 pin per slot
    utl_IPinML pinGrpPerSlot(filtGrpPerSlot.PinMLGroup());

    SlotIPinMLMap slotPinGrpPerSlotMap(filtGrpPerSlot.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;

    // Loop through all slots
    for (slotItr  = slotPinGrpPerSlotMap.begin(); 
         slotItr != slotPinGrpPerSlotMap.end();
         slotItr++ ) 
    {
        utl_IPinML ThisSlotPinMl = ((*slotItr).second);

        // Start the test
        status &= TestChipId(ThisSlotPinMl);    
    }

    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}  //SD1_ChipIdTest::Execute

// ================================================================

//----------------------------------------------------------
// On CLIPON, skip channel 0, 1, 2, and 3 of MAX16046. They are unused.
//----------------------------------------------------------

namespace /*unnamed*/ {
    // CLIPON only has one monitor

    // The limit values in this structure are initialized to at compile time.
    // The XML limits are filled in during Execute()
    dcvPwrMonChInfo monChannels[] =
    {       /* channel        name        expected  loLim    hiLim     */ 
            /* =======       =======      ========  =====    ======    */
        {        4,          "P5V0",         5.00,   4.50,   5.50      },
        {        5,          "P3V3",         3.30,   2.97,   3.63      },
        {        6,          "P2V5" ,        2.50,   2.25,   2.75      },
        {        7,          "P1V8",         1.80,   1.62,   1.98      },
        {        8,          "P1V5",         1.50,   1.35,   1.65      },
        {        9,          "P1V1",         1.10,   0.99,   1.21      },
        {        10,         "P1V0",         1.00,   0.90,   1.10      },
        {        11,         "P0V9",         0.90,   0.81,   0.99      },

    };

    size_t sizeof_mon = sizeof(monChannels) / sizeof(monChannels[0]);

    dcvPwrMonInfo pwrMonInfo = {
        /* partName      */ "MAX16046",
        /* busName       */ "CpiID",    
        /* devAddr       */ 0xA4,
        /* numOfChToTest */ sizeof_mon,
        /* channels      */ monChannels
    };

    // HSI2x has two monitors and use ADM1266
    dcvPwrMonChInfo monMainBoardChannels[] =
    {       /* channel        name        expected  loLim    hiLim     */ 
            /* =======       =======      ========  =====    ======    */
        {        3,  /*VH4*/ "P5V",          5.00,   4.50,   5.50      },
        {        4,  /*VP1*/ "P0V9",         0.90,   0.81,   0.99      },
        {        5,  /*VP2*/ "P1V1",         1.10,   0.99,   1.21      },
        {        6,  /*VP3*/ "P1V2",         1.20,   1.08,   1.32      },
        {        7,  /*VP4*/ "P1V5",         1.50,   1.35,   1.65      },
        {        8,  /*VP5*/ "P1V8",         1.80,   1.62,   1.98      },
        {        9,  /*VP6*/ "P2V5",         2.50,   0.81,   0.99      },
        {        10, /*VP7*/ "P3V3",         3.30,   2.97,   3.63      },
        {        11, /*VP8*/ "P3V3_ADC",     3.30,   2.97,   3.63      },
        {        12, /*VP9*/ "N2V",          2.00,   1.80,   2.20      },
        {        13, /*VP10*/"N5V",          5.00,   4.50,   5.50      },

    };

    dcvPwrMonChInfo monPMUBoardChannels[] =
    {       /* channel        name        expected  loLim    hiLim     */ 
            /* =======       =======      ========  =====    ======    */
        {        2,  /*VH3*/ "PM_P5V",       5.00,   4.50,   5.50      },
        {        3,  /*VH4*/ "PM_P_RAIL",    4.75,   4.28,   5.23      },
        {        4,  /*VP1*/ "PM_N_RAIL",    2.25,   2.03,   2.48      },
        {        5,  /*VP2*/ "PM_P1V8",      1.80,   1.62,   1.98      },
        {        6,  /*VP3*/ "PM_P3V3",      3.30,   2.97,   3.63      },

    };

    // HSI2x has one power supply to SV3D
    dcvPwrMonChInfo monSERDESModuleChannels[] =
    {       /* channel        name        expected  loLim    hiLim     */ 
            /* =======       =======      ========  =====    ======    */
        {        2,          "P12V",         12.0,   10.8,   13.2      },

    };

    size_t sizeof_monMain = sizeof(monMainBoardChannels) / sizeof(monMainBoardChannels[0]);
    size_t sizeof_monPMU = sizeof(monPMUBoardChannels) / sizeof(monPMUBoardChannels[0]);
    size_t sizeof_monSERDES = sizeof(monSERDESModuleChannels) / sizeof(monSERDESModuleChannels[0]);

    dcvPwrMonInfo pwrMonMainBoardInfo = {
        /* partName      */ "ADM1266",
        /* busName       */ "CpiB2",    
        /* devAddr       */ 0x80,
        /* numOfChToTest */ sizeof_monMain,
        /* channels      */ monMainBoardChannels
    };

    dcvPwrMonInfo pwrMonPMUBoardInfo = {
        /* partName      */ "ADM1266",
        /* busName       */ "CpiB2",    
        /* devAddr       */ 0x82,
        /* numOfChToTest */ sizeof_monPMU,
        /* channels      */ monPMUBoardChannels
    };

    dcvPwrMonInfo pwrMonSERDESModuleInfo = {
        /* partName      */ "ADM1266",
        /* busName       */ "CpiB2",    
        /* devAddr       */ 0x80,
        /* numOfChToTest */ sizeof_monSERDES,
        /* channels      */ monSERDESModuleChannels
    };

};

//Tuxedo
LTXC::DCVAPI::DiagStatus SD1_BaseboardPowerTest::Execute(const utl_IPinML& iPins)
{
    DCV::GenericDlog::useRegistry(SD1_ck_Registry);

    bool pmuMonitor;
    bool serdesMonitor;
    bool boardMonitor;

    if(!DiagSupportLib::GetCharParameter("BaseboardMonitor", boardMonitor))
        boardMonitor = false;
    if(!DiagSupportLib::GetCharParameter("PMUmonitor", pmuMonitor))
        pmuMonitor = false;
    if(!DiagSupportLib::GetCharParameter("SerDesMonitor", serdesMonitor))
        serdesMonitor = false;


    if(boardMonitor)
        DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    if(pmuMonitor)
        DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    if(serdesMonitor)
        DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    bool testPassed(true);

    PinML hsi1xPins;
    PinML hsi2xPins;
    SD1DcvUtil::getPinMLFromIPinMLForHsix(iPins, hsi1xPins, hsi2xPins);

    utl_IPinML hsi1xIPins(UTL_GetInternalPinML(hsi1xPins));
    utl_IPinML hsi2xIPins(UTL_GetInternalPinML(hsi2xPins));

    if(boardMonitor){
        if(hsi1xPins.GetNumPins() > 0)
            testPassed &= DcvPowerMonitor::doPowerMonitorTest(pwrMonInfo, hsi1xIPins);

        if(hsi2xPins.GetNumPins() > 0)
            testPassed &= DcvPowerMonitor::doPowerMonitorTest(pwrMonMainBoardInfo, hsi2xIPins);
    }

    if(pmuMonitor){
        if(hsi2xPins.GetNumPins() > 0)
            testPassed &= DcvPowerMonitor::doPowerMonitorTest(pwrMonPMUBoardInfo, hsi2xIPins);
    }

    if(serdesMonitor){
        if(hsi2xPins.GetNumPins() > 0)
            testPassed &= DcvPowerMonitor::doPowerMonitorTest(pwrMonSERDESModuleInfo, hsi2xIPins);
    }

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
};

// ================================================================

//----------------------------------------------------------
// On CLIPON, skip channel 5 of ADC 156-4754-00 since it is unused.
//----------------------------------------------------------

namespace /*unnamed*/ {

        // CLIPON only has one monitor

        // The limit values in this structure are initialized to at compile time.
        // The XML limits are filled in during Execute()
    dcvPwrMonChInfo bowtieMonChannels[] =
    {       /* channel        name             expected  loLim    hiLim     */ 
            /* =======       =======           ========  =====    ======    */
        {        0,          "P24V0_BT_MON",   24.0,     21.6,    26.4      },
        {        1,          "P9V6_BT_MON",    9.60,     8.64,    10.56     },
        {        2,          "P24V0_BT" ,      24.0,     21.6,    26.4      },
        {        3,          "P9V6_BT",        9.60,     8.64,    10.56     },
        {        4,          "P5V0_USB1",      5.00,     4.50,    5.50      },
        {        6,          "BT_TH_ID_3V3",   3.30,     2.97,    3.63      },

    };

    int const sizeofBowtieMon(sizeof(bowtieMonChannels) / sizeof(bowtieMonChannels[0]));
};

LTXC::DCVAPI::DiagStatus SD1_ModulePowerTest::Execute(const utl_IPinML& iPins)
{
    DCV::GenericDlog::useRegistry(SD1_ck_Registry);
    DCV::GenericDlog::DLogTestTitle("Module Power Chk");

    bool status=true;
    double voltage=0.0;

    bool testPassed(true);

    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

    // loop on all resources (one resource per slot)
    for(Core::SlotRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
    {
        int const slot(rItr.getSlotId());
        HWContext::ResourcePusher pushit(hwc,*rItr );
        Core::Resource slotRsrc(hwc.getResource());

        int chNum = 0;
        const dcvPwrMonChInfo * it = 0;

        // loop on all the channels in the vector 
        int idx;
        for (it = bowtieMonChannels, idx = 0; idx < sizeofBowtieMon; ++it, ++idx)
        {
            chNum = it->channelNum;

            double expected(it->voltageExpt);
            double loLim   (it->volLowLimit);
            double hiLim   (it->volHighLimit);

            DiagSupportLib::GetTaskLimits(it->voltageName.c_str(), 
                                          expected, loLim, hiLim,
                                          it->voltageExpt, it->volLowLimit, it->volHighLimit);

            Tailor::TailorInstrument &inst(dynamic_cast<Tailor::TailorInstrument &>(Core::SlotRsrcIter(slotRsrc).getInstrument()));
            Tailor::TailorHwInterface &itf(inst.getTailorHwInterface());
            voltage = itf.adcPowerMeas(hwc, it->voltageName );
            //Additional measurement to avoid 24.0V reading too soon
            if (idx == 0)
            {
                voltage = itf.adcPowerMeas(hwc, it->voltageName );
            }

            if (isSim())
                voltage = expected;

            status &= DCV::GenericDlog::DLog(
                                             /* testID   */ (chNum + 1) * 100,
                                             /* slot     */ slot,
                                             /* chan     */ 0,
                                             /* value    */ voltage,
                                             /* expected */ expected,
                                             /* loLim    */ loLim,
                                             /* hiLim    */ hiLim,
                                             /* scaling  */ DCV::DLOG_SCALE_NONE,
                                             /* units    */ DCV::DLOG_UNIT_VOLT,
                                             /* comment  */ it->voltageName.c_str(),
                                             /* digits   */ 3);
        }
    }

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
};

// ================================================================

// We are not able to use the common test to perform the temperature test here,
// because the Tuxedo board has one temperature sensor.
DiagStatus SD1_BaseboardTempTest::Execute(const utl_IPinML& pinsToTest)
{
    int    testID = 0;

    DCV::GenericDlog::useRegistry(SD1_ck_Registry);
    DCV::GenericDlog::DLogTestTitle("Baseboard Temperature Chk");

    double expected_out_data(35.0);
    double lo_out_limit(15.0);
    double hi_out_limit(55.0);

    DiagSupportLib::GetTaskLimits("OUTLET_LIM", expected_out_data, lo_out_limit, hi_out_limit,
                                  expected_out_data, lo_out_limit, hi_out_limit);

    std::set <int >slotsToTest;
    for (utl_IPinMLIter iPinsIter = pinsToTest.Begin(); !iPinsIter.End(); iPinsIter++)
    {
        int slotNum = (*iPinsIter).GetBoardSlot();
        slotsToTest.insert(slotNum); // Ok to insert the same slot more than once
    }

    std::set <int > ::iterator slot_iter;
    for (slot_iter = slotsToTest.begin(); slot_iter != slotsToTest.end(); )
    {
        int slot = (*slot_iter++);

        FloatS  temperature;

        std::ostringstream dlogComment;
        dlogComment << "Baseboard Temperature ";

        temperature = UTL_SYSTEMDIAG::GetTempSensor(slot, 1, expected_out_data);

        DCV::GenericDlog::DLog(testID, slot, 0,
                               temperature, expected_out_data, lo_out_limit, hi_out_limit,
                               DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DEGREE, dlogComment.str().c_str(), 2);
    } // slot loop

    return DIAGSTATUS_DONE;
}

DiagStatus SD1_ModuleTempTest::Execute(const utl_IPinML& testPins)
{
    DCV::GenericDlog::useRegistry(SD1_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    Core::HWContext &hwc=Core::TesterBusIf().getThreadInfo().getHWContext();
    Core::Register &reg(hwc.getRegister());  //Used for register access
    const SV3DResourceConverter allLanes(testPins.GetFilteredTesterBusResource());

    int slotNum(0);

    for(Core::SlotRsrcIter slotLaneItr(allLanes); !slotLaneItr.atEnd(); ++slotLaneItr)
    {
        slotNum = slotLaneItr.getSlotId();
        reg.setResource(*slotLaneItr);

        unsigned long long temperature = reg.read64(GBL_TEMP);  //UTL_SYSTEMDIAG::GetTempSensor(slot, 1, expected_out_data);
        unsigned long modTempInt = isSim() ? 35 : static_cast<unsigned long> (temperature >> 32);
        double modTemp = isSim() ? (modTempInt + (slotNum * 0.01)) : modTempInt;


        DCV::GenericDlog::DLog(0, slotNum, 0,
                               modTemp, 35.0, 0.0, 70.0,
                               DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DEGREE, "SVD3 Module Board Temperature", 2);

    }  //slot loop

    return DIAGSTATUS_DONE;
}

// ================================================================

LTXC::DCVAPI::DiagStatus SD1_EventBusTest::Execute(const utl_IPinML& iPins)
{
    bool status = true;
    int  slot = 0;
    TriggerReg_t trigReg;

    DCV::GenericDlog::useRegistry(SD1_ck_Registry);
    DCV::GenericDlog::DLogTestTitle("Event Bus Chk");

    // Filter pins to obtain a single pin representing each board.
    PinGroupFilter filtGrpBy0(iPins, 0);
    utl_IPinML pinGrpBy0(filtGrpBy0.PinMLGroup());

    // Get pin resource
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register &reg(hwc.getRegister());
    Resource rsrcBy0(pinGrpBy0.GetFilteredTesterBusResource());

    //loop on all resources (regFmt=0).
    for(RsrcItemIter rItr(rsrcBy0); !rItr.atEnd(); ++rItr)
    {
        slot =rItr.getSlotId();

        // CPIN -> HELIOS
        trigReg.srcName       = "CPIN";
        trigReg.srcSegNum     = 0;        
        trigReg.srcAddr       = CPIN_ONLY::SEG0::CPIN::EV1DBG;
        trigReg.srcXdatOffset = CPIN_ONLY::SEG0::CPIN::EV1DBG_XDAT_OFFSET;        
        trigReg.srcFrcWe      = CPIN_ONLY::SEG0::CPIN::EV1DBG_FRC_WE;
        trigReg.srcFrc        = CPIN_ONLY::SEG0::CPIN::EV1DBG_FRC;        

        trigReg.desName       = "HELIOS";
        trigReg.desSegNum     = 1;        
        trigReg.desAddr       = PHX_HSI1X::SEG1::HELIOS::EVRDBG;
        trigReg.desXdatOffset = PHX_HSI1X::SEG1::HELIOS::EVRDBG_XDAT_OFFSET;
        status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

        // HELIOS -> CPIN
        trigReg.srcName       = "HELIOS";
        trigReg.srcSegNum     = 1;        
        trigReg.srcAddr       = PHX_HSI1X::SEG1::HELIOS::EVRDBG;
        trigReg.srcXdatOffset = PHX_HSI1X::SEG1::HELIOS::EVRDBG_XDAT_OFFSET; 
        trigReg.srcFrcWe      = PHX_HSI1X::SEG1::HELIOS::EVRDBG_FRC_WE;
        trigReg.srcFrc        = PHX_HSI1X::SEG1::HELIOS::EVRDBG_FRC;

        trigReg.desName       = "CPIN";
        trigReg.desSegNum     = 0;        
        trigReg.desAddr       = CPIN_ONLY::SEG0::CPIN::EV1DBG;
        trigReg.desXdatOffset = CPIN_ONLY::SEG0::CPIN::EV1DBG_XDAT_OFFSET;
        status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);
    }

    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ================================================================

LTXC::DCVAPI::DiagStatus SD1_Cleanup::Execute(const utl_IPinML& iPins)
{
    int dcvModeInt(0);
    bool status=true;
    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    PinML hsi1xPins;
    PinML hsi2xPins;
    SD1DcvUtil::getPinMLFromIPinMLForHsix(iPins, hsi1xPins, hsi2xPins);

    utl_IPinML hsi2xIPins(UTL_GetInternalPinML(hsi2xPins));

    // Log test title
    GenericDlog::useRegistry(SD1_ck_Registry);

    GenericDlog::DLogTestTitle("Cleanup");

    // Get task parameters
    DiagSupportLib::GetTaskParameter("DcvMode", dcvModeInt, 0);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    //BasicTest.verbose = verbose;

	DcvMode dcvMode((DcvMode)dcvModeInt);

    SD1DcvUtil::setBaseFreq(iPins, 500);
    FloatM1D value(iPins.GetNumPins(), 500 * 1.0e6);
    
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    Core::Resource allHsi1xRsrc(Helios::UTL_PHX_BOARD_NAME_HSI1x);
    allHsi1xRsrc &= rsrc;
    if (allHsi1xRsrc.any()) {
        HELIOS_DRIVER *hsi1xDvr(HeliosDriverMrg::getInstance()->getHeliosDriver(allHsi1xRsrc));
        hsi1xDvr->SetDataRate(iPins, value); // This call will update the info in the cache memory
    }

    Core::Resource allHsi2xRsrc(Helios::UTL_PHX_BOARD_NAME_HSI2x);
    allHsi2xRsrc &= rsrc;
    if (allHsi2xRsrc.any()) {
        PpmuDcvUtil::getInstance()->setDutsafe(hsi2xIPins, false); //set DUT_SAFE to disconnect for HSI2x at end of tasks
        HELIOS_DRIVER *hsi2xDvr(HeliosDriverMrg::getInstance()->getHeliosDriver(allHsi2xRsrc));
        hsi2xDvr->SetDataRate(iPins, value); // This call will update the info in the cache memory
        if (dcvMode != CHECKER)
            SERDES.SetInstrumentMode(hsi2xPins, "HSI2:EXT_PIN:DIFF");
        SERDES.SetCommonMode(hsi2xPins, SERDES_COM_MODE_OFF);

        SERDES.SetEmphasis(hsi2xPins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP),   0.0);
        SERDES.SetEmphasis(hsi2xPins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), 0.0);
        SERDES.SetEmphasis(hsi2xPins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), 0.0);
    }

    SERDES.SetJitterAmplitude(pins, 0);
    SERDES.SetRandomJitterAmplitude(pins, 0);    // test high limit
    SERDES.SetJitterFrequency(pins, 100);        // 100Hz Freq
    SERDES.SetJitterMode(pins, SERDES_JT_MODE_OFF);

    SERDES.SetVswing(pins, 0.8);   // VSwing  = 800mV

    SERDES.SetVod (pins, 0.00);    // VThresh = 0.0V
    SERDES.Disconnect(pins, SERDES_DCL_TO_DUT);

    SERDES.SetEqualization(pins, 0, 1);

    SERDES.DeleteAllWaveforms();
    SERDES.DeleteAllSequences();

    PinGroupFilter filtGrp(iPins, 1);
    SlotIPinMLMap slotPinGrpMap(filtGrp.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;

	for (slotItr = slotPinGrpMap.begin(); slotItr!= slotPinGrpMap.end(); slotItr++ )
	{
        int         slot        = (*slotItr).first;

        DCV::GenericDlog::DLogPassMessage(slot, 0, 0, NULL, NULL);
    }

    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ================================================================

LTXC::DCVAPI::DiagStatus SD_CphyLoadboardCheck::Execute(const utl_IPinML& iPins)
{
    bool status = true;
    bool skipLoadboardPrompt = false;
    bool installLB = true;

    DCVAPI::DiagSupportAPI::GetCharParameter("SkipLoadboardPrompt", skipLoadboardPrompt);
    DCVAPI::DiagSupportAPI::GetCharParameter("InstallLB", installLB);

    bool isSim = TesterBusIf::isSimMode();

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    if (!isSim && !skipLoadboardPrompt && SD1DcvUtil::isCphyExecutionFlow()) {
        if (installLB)
            ERR.ReportError(ERR_GENERIC_OK_DIALOG, "Install C-PHY loadboard/frame for HSI2x", UTL_VOID, NO_SITES, UTL_VOID);
        else
            ERR.ReportError(ERR_GENERIC_OK_DIALOG, "Remove HSI2x C-PHY loadboard/frame. Install Mainstreet to continue running the loadboard tests", UTL_VOID, NO_SITES, UTL_VOID);
    }

    hwc.usDelay().wait(reg.getTag(1000000).get()); // wait 1sec

    PinGroupFilter filtGrp(iPins, 1);
    SlotIPinMLMap slotPinGrpMap(filtGrp.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;

    for (slotItr = slotPinGrpMap.begin(); slotItr != slotPinGrpMap.end(); ++slotItr) {
        int slot = (*slotItr).first;

        DCV::GenericDlog::DLogPassMessage(slot, 0, 0, "", "");  //For SMC+ status
    }

    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
