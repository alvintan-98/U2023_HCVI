
/*************************************************************************\
* (c) Copyright 2012, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: MPT_RefClockTest.cpp
//
// Purpose: Contains MP1 Ref Clock Test definition.
//
// History:
//          10/25/2012 Ming Fu.  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include <math.h>
#include "MPT_RefClockTest.h"  //class definition.
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"  //MP1 register defs
#include "utl_PinML.h"               // for utl_IPinML
#include "dev/PinGroupFilter.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"                 // for TesterBusIf
#include "core/testerbus/manager/InstrumentTable.h"             // for InstrumentTable
#include "core/testerbus/resource/RsrcItemIter.h"
#include "core/instrument_generic/generic/Instrument.h"         // for Instrument
#include "genericDlog.h"                  // for GenericDlog::
#include "MPT_Check_TestID_Registry.h"    // for MPT_ck_Registry
#include "SYSTEMDiag.h"  //for UTL_SYSTEMDIAG access

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;  //for DLOG
using namespace LTXC::PHX_MP1::SEG1::PAT;
using namespace UTL;

/*
** Setup and measure the freq in MPAT
*/
static bool setupAndMeasureFreq(Core::Register & reg, int slot, 
                        double freq, int verbose)
{
    bool status=true, simMode=false;
    char dlogMsg[128];
    int  regAddr, readData, writeData, cnt_rb;
    double deltaFreq = freq*0.001; // 0.1% limits to catch RefClock errors
    double seqPeriod, seqFreq, windowTime;

    // defines a window of time in which to allow the Sequencer CLK cntr to
    // count in # of CLK100 clocks (100MHz)
    int SEQ_CLK_CSR_WINDOW_TIME = 0xFA0;  //count=4000 (40us),    

    // Get test mode
    simMode = UTL_SYSTEMDIAG::IsSimulationMode();

    // Program the window open time
    regAddr = SEQ_CLK_CSR;
    writeData = SEQ_CLK_CSR_WINDOW_WE | (SEQ_CLK_CSR_WINDOW_TIME<<1);
    reg.write(regAddr, writeData); 
    if (verbose) {
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %d: reg 0x%04X, write = "
                "0x%08X", slot, regAddr, writeData);
        DCV::GenericDlog::DLogTestMessage(1, dlogMsg); 
    }

    // Start to count the number of Sequencer CLK cycles 
    writeData = SEQ_CLK_CSR_CNT_EN;
    reg.write(regAddr, writeData);
    if (verbose) {
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %d: reg 0x%04X, write = "
                "0x%08X", slot, regAddr, writeData);
        DCV::GenericDlog::DLogTestMessage(1, dlogMsg); 
    }

    // Delay to allow counter to finish
    TIME.Wait(1000e-6);

    // Read the number of cycles counted in the open window
    readData = reg.read(regAddr);
    if (verbose) {
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %d: reg 0x%04X, read  = "
                "0x%08X", slot, regAddr, readData);
        DCV::GenericDlog::DLogTestMessage(1, dlogMsg); 
    }

    // Measure the sequencer clk frequency
    if (simMode) {
        seqFreq = freq;
    } else {
        cnt_rb = (readData & SEQ_CLK_CSR_CNT_RB) >> 15;
        windowTime = (double)SEQ_CLK_CSR_WINDOW_TIME / 100;  //usec
        seqPeriod = (windowTime * 1000) / (double)cnt_rb;    //nsec
        seqFreq = (1 / seqPeriod) * 1.0e9;                   //Hz

        if (verbose) { 
            snprintf(dlogMsg, sizeof(dlogMsg), "Slot %d: cnt_rb=0x%08X, "
                    "windowTime=%fus, seqPeriod=%fns, seqFreq=%fHz", slot,
                    cnt_rb, windowTime, seqPeriod, seqFreq);
            DCV::GenericDlog::DLogTestMessage(1, dlogMsg);
        }
    }

    DCV::GenericDlog::DLog(-1, "RefClock", seqFreq, freq-deltaFreq, 
            freq+deltaFreq, U_MHz, NULL, slot, 0);

    return status;
}

/*
** Set Ref Clock in DDS
*/
static bool setRefClock(Core::Register & reg, double refClk, int verbose)
{
    char dlogMsg[128];
    int  inst = 0x06; // instruction FTW0
    int  dataLSB, dataMSB;
    double timePeriod, refClkWord;

    refClk = refClk * 1.0e-6; //refClk in MHz
    timePeriod = (1.0/refClk) * 1000;  //refClk in MHz and period in ns
    refClkWord = (pow(2.0, 48.0) * timePeriod) / (2 * 80);

    dataLSB = (unsigned long long)refClkWord & 0xffffffff;         //32 LSB
    dataMSB = ((unsigned long long)refClkWord >> 32) & 0xffffffff; //32 MSB

    if (verbose) {
        snprintf(dlogMsg, sizeof(dlogMsg), "FTW0 = 0x%08X 0x%08X", 
                dataMSB, dataLSB);
        DCV::GenericDlog::DLogTestMessage(1, dlogMsg); 
    }

    reg.write(DDS_DATA_L, dataLSB);
    reg.write(DDS_DATA_U, dataMSB);
    reg.write(DDS_INST, inst);

    return true;
}

/*
** Execute is intended for testing Ref Clock
*/
LTXC::DCVAPI::DiagStatus MPT_RefClockTest::Execute(const utl_IPinML& iPins)
{
    bool status=true, isPass=true;
    int  slot, verbose=0, freq;
    int  segNum=1;
    double freqStart=66.0e6, freqStop=133.0e6, freqStep=3.0e6;   
    double freqToSet = 0.0;
    char   dlogMsg[128];

    GenericDlog::useRegistry(MPT_ck_Registry);
    GenericDlog::DLogTestTitle("Clock Frequency");

    // Filter pins by group
    PinGroupFilter filtGrpBy0(iPins, 0);
    utl_IPinML pinInfoGrpBy0(filtGrpBy0.PinMLGroup());

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo()
                                            .getHWContext());
    Core::Register &reg(hwc.getRegister());
    const Core::Resource rsrcBy0(pinInfoGrpBy0.GetFilteredTesterBusResource());

    // Get parameters from SMC+
    if (!DiagSupportLib::GetCharParameter("FreqStart", freqStart) ||
        !DiagSupportLib::GetCharParameter("FreqStop",  freqStop)  ||
        !DiagSupportLib::GetCharParameter("FreqStep",  freqStep)  ||
        !DiagSupportLib::GetCharParameter("Verbose", verbose)) 
    { 
        // use default values
    }

    // Get freq length
    int freqToTestLen = (int) ((freqStop - freqStart) / freqStep) + 1;

    //loop on all resources.
    for(Core::RsrcItemIter rItr(rsrcBy0); !rItr.atEnd(); ++rItr) {
        slot =rItr.getSlotId();

        // regFmt = 0: it is bus register. set the right segment
        Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
        Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segNum));
        reg.setRegisterBus(regBus);   

        // Loop on Freq
        for (freq=freqToTestLen-1; freq>=0; freq--) 
        {
            // freq to set
            freqToSet = freqStart + (freqStep*freq);

            // set Ref Clock in DDS
            isPass = setRefClock(reg, freqToSet, verbose);
            if (!isPass) {
                snprintf(dlogMsg, sizeof(dlogMsg), "ERROR: failed to set "
                        "freq %3.6fMHz.", freqToSet/1.0e6);
                DCV::GenericDlog::DLogFailMessage(slot,0,0,dlogMsg,"");
                return DCVAPI::DIAGSTATUS_FAIL;
            }
            if (verbose) {
                snprintf(dlogMsg, sizeof(dlogMsg), "Slot %d: Set RefClock "
                        "%3.6fMHz.", slot, freqToSet/1.0e6);
                DCV::GenericDlog::DLogTestMessage(1, dlogMsg);
            }

            // delay 10000us
            TIME.Wait(10000e-6);
            
            // measure the freq in MPAT
            status&=setupAndMeasureFreq(reg, slot, freqToSet, verbose);
        }
    }
     
    if (status == true) {
        return DCVAPI::DIAGSTATUS_PASS;
    } else {
        return DCVAPI::DIAGSTATUS_FAIL;
    }
}


