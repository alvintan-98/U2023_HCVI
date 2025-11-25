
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

#include "UnisonDiag.h"
#include "include/utl_PinML.h"
#include "PSM5_GX1StabilizeTemperature.h"                       // class definition.
#include "dev/PinGroupFilter.h"                                 // PinGroupFilter
#include "testerbus/manager/ThreadInfo.h"                       // for getHWContext()
#include "testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "libdiags/DcvUtils/DcvUtils.h"                         // for DmaRead
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // DCV::GenericDlog::
#include "DcvDlogControl.h"
#include "dev/UTLDriverManager.h"
#include "PSM_TestID_Registry.h"
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"

#include <math.h>
#include <map>                                                  // for std::map
#include "PSM5_DiagUtil.h"

#define DATALOG_TEMP_CHANGE 0

#define DISPLAY_EXECUTION_TIME 0

static const int TEMPERATURE_DIFF_ALLOWANCE = 1.0;

using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace DCVAPI;
using namespace UTL;
using namespace LTXC::PHX_GX1::SEG1::PE;
using namespace LTXC::PHX_GX1::SEG1::STG;
using LTXC::Cosmos::MicroSecDelay;

namespace
{
    const unsigned int MAX_ADC_SAMPLES = 1024;
  
}

bool readADCVoltageMeasure(
    const utl_IPinML &iPins,
    unsigned          numSamples,
    UTL::FloatS1D&    results,
    double            simValue
    )
{
    bool ret_val = true;
    unsigned int totalPins = iPins.GetNumSRecs();
    results.Resize(totalPins, SV_CONTENT_LOSE);

#if (DISPLAY_EXECUTION_TIME)
    Cosmos::CpuTickTime exec_time;
#endif
    const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    
    // Define HWContext and register once, before writing to registers.
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    
    if (numSamples > MAX_ADC_SAMPLES) {
        // TODO: support large samples sizes with multiple requests
        numSamples = MAX_ADC_SAMPLES;
    }
    
    // If running in sim, copy the caller-supplied simulated value to the
    // results. (does not start the ADC or poll for busy).
    if (Core::TesterBusIf::isSimMode()) {
        results = simValue;
        return true;
    }
    
    // In this loop:
    // a) Start all of the ADC measurements, on all segments
    // b) Add polling tags for each segment, into the hwc.usDelay(), but don't wait for them.
    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
    {
        Core::HWContext::ResourcePusher pushit(hwc, *segItr);
        reg.setResource(hwc.getResource());
        
        reg.write(ADC_MEAS_STIME, 0x2710); // Wait for 100uS
        // reg.write(ADC_MEAS_STIME, 0x4E20); // Wait for 200uS
        // reg.write(ADC_MEAS_STIME, 0xFFFF); // Wait for MAX
        
        // Clear trigger bit
        reg.write(PMU_ADC, PMU_ADC_TRIGGERED);

#if (DISPLAY_EXECUTION_TIME)
    {
        double my_time(Cosmos::CpuTickTime().time(exec_time));
        std::cout<<"Before ADC trigger " <<" Execution time since exec_time is: "<< Cosmos::SecondsValue(my_time)<<std::endl;
    }
#endif
        // Set the number of ADC samples and start the ADC sampler (ie "CSR_GO")
        unsigned int data = (PMU_ADC_CSR_SMPL_WE | (((numSamples-1) << PMU_ADC_CSR_SMPL_OFFSET) & PMU_ADC_CSR_SMPL) | PMU_ADC_CSR_GO);
        reg.write(PMU_ADC_CSR, data);
        
        // Generate a segment-specific tag, after the last register write, with zero delay.
        // (the delay starts at the end of the write).
        // This is used by the hwc.usDelay().wait() which occurs outside the end of the segment loop.
        // There is no need to add 11 uSec per sample, which is accomplished by polling for ADC_BUSY.
        Core::HwStatus::TagPtr tag = reg.getTag(0 /*delay*/);
        
        // Append a status polling event for ADC_BUSY, specific to this segment's tag.
        // Polling will start at the end of the delay.
        unsigned int timeout = 46000; // in microseconds
        Core::HwStatus::ItemPtr status_ADC_BUSY = reg.getStatusItem("ADC_BUSY");
        tag->append(Core::HwStatus::Event(status_ADC_BUSY, Core::HwStatus::IsClear), timeout);
        
        // Add the tag for this segment into the delay accumulator.
        hwc.usDelay() |= tag.get();

    }
#if (DISPLAY_EXECUTION_TIME)
    {
        double my_time(Cosmos::CpuTickTime().time(exec_time));
        std::cout<<"Before ADC wait for done " <<" Execution time since exec_time is: "<< Cosmos::SecondsValue(my_time)<<std::endl;
    }
#endif

    // Call wait() once; it waits for the last tags, of all segments.
    // Also includes the embedded polling events.
    hwc.usDelay().wait();
#if (DISPLAY_EXECUTION_TIME)
    {
        double my_time(Cosmos::CpuTickTime().time(exec_time));
        std::cout<<"After ADC Done " <<" Execution time since exec_time is: "<< Cosmos::SecondsValue(my_time)<<std::endl;
    }
#endif
    //***************************************************************
       // CWLEE_TEST MicroSecDelay::wait(50000); // 50mS delay for debug, should not be here.
       // MicroSecDelay::wait(5000); // 5mS delay for debug
    //***************************************************************
    UnsignedS1D adcRawData(totalPins, 0);
    
    if (totalPins < 4)
    {
        DcvUtils::RegRead(iPins, PMU_ADC, adcRawData, 0);
    }
    else
    {
        DcvUtils::DmaRead(iPins, PMU_ADC, adcRawData);
    }
    
#if (DISPLAY_EXECUTION_TIME)
    {
        double my_time(Cosmos::CpuTickTime().time(exec_time));
        std::cout<<"After ADC Read " <<" Execution time since exec_time is: "<< Cosmos::SecondsValue(my_time)<<std::endl;
    }
#endif
    int idx = 0;
    for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
    {
        if ((adcRawData[idx] & PMU_ADC_TRIGGERED) == 0)
        {
            printf("ADC failed to be triggered, index=%d\n", idx);
            ret_val = false;
        }
        idx++;
    }
    
    int sign_bit = PMU_ADC_ADC ^ (PMU_ADC_ADC >> 1);
    
    idx = 0;
    for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
    {
        int data = (adcRawData[idx] & PMU_ADC_ADC);
        if (data & sign_bit)
        {
            data |= (~PMU_ADC_ADC); // sign-extend
        }
        results[idx] = data * PMU_ADC_ADC_LSB;
        idx++;
    }
#if (DISPLAY_EXECUTION_TIME)
    {
        double my_time(Cosmos::CpuTickTime().time(exec_time));
        std::cout<<"After ADC Cal " <<" Execution time since exec_time is: "<< Cosmos::SecondsValue(my_time)<<std::endl;
    }
#endif

    return ret_val;
}

void measureTemp(utl_IPinML& pin, FloatS1D& temperature)
{
    int pin_count = pin.GetNumPins();

    FloatS1D meas0(pin_count, 5000.0);
    FloatS1D meas1(pin_count, 5000.0);

    PSM5_GX1StabilizeTemperature::selectAdcMeasTarget(pin, PpmuToAdc, PMU_MH_GND_REF, PpmuToAdc, PMU_GND_REF);
    MicroSecDelay::wait(500);
    readADCVoltageMeasure(pin, 100, meas0, 0);
    
    PSM5_GX1StabilizeTemperature::selectAdcMeasTarget(pin,  DriverToAdc, 4, // Drive Temp_Vb
                        DriverToAdc, 4); // Drive Temp_Va;
    MicroSecDelay::wait(500);
    readADCVoltageMeasure(pin, 100, meas1, 0);
    
    temperature = (meas1 - meas0) * 1987 - 273;
}

//****************************************************************************************
//*
//****************************************************************************************
static double measureAndAverageTemp(utl_IPinML& pin, IntS1D& valid, FloatS1D &temperature)
{
    int pin_count = pin.GetNumPins();
    
    FloatS1D meas0(pin_count, 5000.0);
    FloatS1D meas1(pin_count, 5000.0);
    
    PSM5_GX1StabilizeTemperature::selectAdcMeasTarget(pin, PpmuToAdc, PMU_MH_GND_REF, PpmuToAdc, PMU_GND_REF);
    MicroSecDelay::wait(500);
    readADCVoltageMeasure(pin, 100, meas0, 0);
    
    PSM5_GX1StabilizeTemperature::selectAdcMeasTarget(pin,  DriverToAdc, 4, // Drive Temp_Vb
                        DriverToAdc, 4); // Drive Temp_Va;
    MicroSecDelay::wait(500);
    readADCVoltageMeasure(pin, 100, meas1, 0);
    
    temperature = (meas1 - meas0) * 1987 - 273;
    
    const Core::Resource rsrc(pin.GetFilteredTesterBusResource());
    
    double average = 0.0;
    double sum = 0.0;
    int index = 0;
    int counter = 0;
    
    for (RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
    {
        if (valid[index] == 1)
        {
            sum += temperature[index];
            counter++;
        }
        index++;
    }
    average = sum / counter;
    
    return(average);
}

//**************************************************************************************
// Set the mode of ADC measurement
// mode = 0   ==> Measure voltage
//        1   ==> Measure current
//***************************************************************************************
bool PSM5_GX1StabilizeTemperature::setMvMi(const utl_IPinML &iPins, unsigned int mode)
{
    const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

    // Define HWContext and register once, before writing to registers.
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    
    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
    {
        Core::HWContext::ResourcePusher pushit(hwc, *segItr);
        reg.setResource(hwc.getResource());
        
        reg.write(PMU_CFGN, PMU_CFGN_MI_MV_WE | mode << PMU_CFGN_MI_MV_OFFSET);
    }
    
    return true;
}

//**************************************************************************************
// Connect/Disconnect PE internal cal bus sense lines to ADC
//
// The switch C is used in this routine to connect board MH and ML to ADC bus
//**************************************************************************************
bool PSM5_GX1StabilizeTemperature::connectPeCalBusSenseToAdc(const utl_IPinML &pins, bool connect)
{
    const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
    
    // Define HWContext and register once, before writing to registers.
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    
    // Loop through all selected PPMU's.
    for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
    {
        // Push resource into the hardware context for access.
        Core::HWContext::ResourcePusher pushit(hwc, *rItr);
        
        reg.setResource(hwc.getResource());
        
        int ch = rItr->getInstrRelativeId();
        unsigned int reg_data = reg.read(ADCBUS_XCTRL);
        unsigned short ml = 0x01 << (ADCBUS_XCTRL_MXL_ENA_OFFSET + (ch % 2));
        unsigned short mh = 0x01 << (ADCBUS_XCTRL_MXH_ENA_OFFSET + (ch % 2));
        if (connect)
        {
            if (!(reg_data & ml) || !(reg_data & mh))
            {
                reg_data = reg_data | ADCBUS_XCTRL_MXL_ENA_WE | ADCBUS_XCTRL_MXH_ENA_WE | ml | mh;
                reg.write(ADCBUS_XCTRL, reg_data);
            }
        }
        else
        {
            if ((reg_data & ml) || (reg_data & mh))
            {
                reg_data = (reg_data & (~ml) & (~mh)) | ADCBUS_XCTRL_MXL_ENA_WE | ADCBUS_XCTRL_MXH_ENA_WE ;
                reg.write(ADCBUS_XCTRL, reg_data);
            }
        }
    };  // for rItr
    
    return true;
}

//***************************************************************************************
// Connect/Disconnect PPMU sense lines to PE internal cal bus sense lines
//
// The switch B is used in this routine to connect channel to MH and ML bus in the
// internal of PE
// type = 0  ==> connect both MH and ML
//        1  ==> connect ML only
//        2  ==> connect MH only
//***************************************************************************************
bool PSM5_GX1StabilizeTemperature::connectPpmuToPeCalBusSense(const utl_IPinML &pins, bool connect)
{
    const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
    
    // Define HWContext and register once, before writing to registers.
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    
    // Loop through all selected PPMU's.
    for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
    {
        // Push resource into the hardware context for access.
        Core::HWContext::ResourcePusher pushit(hwc, *rItr);
        
        reg.setResource(hwc.getResource());
        
        int ch = rItr->getInstrRelativeId();
        unsigned int reg_data = reg.read(ADCBUS_SEL);
        unsigned short mask;
        
        mask = 0x0101 << (ch % 8);
        
        if (connect)
        {
            reg_data = reg_data | mask;     // Connect MH and ML
        }
        else
        {
            reg_data = reg_data & ~mask;    // Disconnect MH and ML
        }
        reg.write(ADCBUS_SEL, reg_data);
    };  // for rItr
    
    return true;
}

//*****************************************************************************
// Select the source of ADC measured signals
//*****************************************************************************
bool PSM5_GX1StabilizeTemperature::selectAdcMeasTarget(const utl_IPinML &pins, AdcConnectGroup MhGroup, int MhSelect,
                                                             AdcConnectGroup MlGroup, int MlSelect)
{
    const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
    
    // Define HWContext and register once, before writing to registers.
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    
    // Loop through all selected PPMU's.
    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
    {
        // Push resource into the hardware context for access.
        Core::HWContext::ResourcePusher pushit(hwc, *segItr);
        reg.setResource(hwc.getResource());
        
        reg.write(CHAN_BUS, CHAN_BUS_MH_SEL_WE | (MhGroup << 13) | (MhSelect << 8) |
                  CHAN_BUS_ML_SEL_WE | (MlGroup << 5)  | (MlSelect));
    }
    return true;
}


//=======================================================================
// PSM5_GX1StabilizeTemperature::runtest()
//=======================================================================
bool PSM5_GX1StabilizeTemperature::runtest(const utl_IPinML& allGx1Ipins)
{
    PinML allGx1Pins(UTL_GetPinMLFromPgid(allGx1Ipins.GetPgid()));

    int test_id = 0;
    int verbose = 0;
    
    bool is_sim(false);
    bool skipStabilizeTemp(false);
       
    PinGroupFilter filtGrpBy4_0(allGx1Ipins, 4); // Grab the channels 0, 4, 8, 12, ...
    utl_IPinML pin4(filtGrpBy4_0.PinMLGroup());
    int pin4_count = pin4.GetNumPins();
    
    IntS1D valid(pin4_count, 1);
    
    FloatS1D meas0(pin4_count, 5000.0);
    FloatS1D meas1(pin4_count, 5000.0);
    FloatS1D temp0(pin4_count, 5000.0);
    
    const Core::Resource rsrc(pin4.GetFilteredTesterBusResource());
    
    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    is_sim = dvrMgr->isSimulator();
    if (is_sim)
    {
        // Set the SMC+ test status of each selected slot
        for (RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
        {
            int slot = rItr.getSlotId();
    
            DCV::GenericDlog::DLogPassMessage(slot, 0, 0, NULL, NULL);
        }

        return true;
    }
    
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("SkipStabilizeTemp", skipStabilizeTemp);
    
    if (skipStabilizeTemp)
    {
        DCV::GenericDlog::DLogTestMessage (1, "Warming up process is skipped.");
    
           // Set the SMC+ test status of each selected slot
        for (RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
        {
            int slot = rItr.getSlotId();
    
            DCV::GenericDlog::DLogPassMessage(slot, -1, 0, NULL, NULL);
        }
        return DCVAPI::DIAGSTATUS_PASS;
    }
    
    // Warming up system to stableize the board temperature before chk/cal/vrf
    DIGITAL.SetInstrumentMode(allGx1Pins, "GX1:PWRMODE:HISPEED");
    DIGITAL.SetDriveMode(allGx1Pins, DIGITAL_DRV_MODE_HIGH);
    DIGITAL.SetVih(allGx1Pins, 0.0);
    VI.SetBandwidthV(allGx1Pins, VI_COMP_MIN_OVERSHOOT, 100.0e-12);
    VI.ForceV(allGx1Pins, 1.0);
    VI.SetMeasureIRange(allGx1Pins, 50.0e-3);
    VI.Connect(allGx1Pins, VI_TO_DUT, VI_MODE_LOCAL);
    DIGITAL.Connect(allGx1Pins, DIGITAL_DCL_TO_DUT);
    
//    setMvMi(pin4, 0); // MV
    
    // Disconnect from cal bus
    connectPeCalBusSenseToAdc(pin4,  false);
    connectPpmuToPeCalBusSense(pin4, false);
    
    // Check CPI temperature sensors
    // testPassed &= CheckBoardTemp(allGx1Ipins);
    
    // Set driver off
    // DIGITAL.SetDriveMode(allGx1Pins, DIGITAL_DRV_MODE_OFF);
    
    measureTemp(pin4, temp0);
    
    float sum = 0.0;
    int index = 0;
    int counter = 0;
    
    for (utl_IPinMLIter  pinItr = pin4.Begin(); !pinItr.End(); ++pinItr) 
    {
        if ((temp0[index] >= 160.0) || (temp0[index] <= 0.0))
        {
            if (verbose)
            {
        
                int chan = (*pinItr).GetBoardChannel();
                int slot = (*pinItr).GetBoardSlot();
        
                printf("Slot=%d Chan=%d : Temperature sensor is out, temp=%f\n", slot, chan, temp0[index]);
            }
            valid[index] = 0;
        }
        else 
        {
            sum += temp0[index];
            counter++;
        }
        
        index++;
    }
    float average = sum / counter;
    
    // Drop any temperature offset greater than 20 degree, and recalcuate average
    sum = 0.0;
    index = 0;
    counter = 0;
    
    for (utl_IPinMLIter  pinItr = pin4.Begin(); !pinItr.End(); ++pinItr) 
    {
        if (valid[index] == 1)
        {
            if (fabs(average - temp0[index]) >= 20.0)
            {
                if (verbose)
                {
    
                    int chan = (*pinItr).GetBoardChannel();
                    int slot = (*pinItr).GetBoardSlot();
    
                    printf("Slot=%d Chan=%d : Sensor reading is too high against average,diff=%f\n", slot, chan, fabs(average - temp0[index]));
                }
                valid[index] = 0;
            }
            else
            {
                sum += temp0[index];
                counter++;
            }
        }
        index++;
    }
    
    DcvDlogControl::SetStdfEnable(false);
    
    average = sum / counter;
    
    GenericDlog::DLog(test_id + 0, "Average temperature of selected channels", average, 10.0, 130.0, U_deg_C, "", TR_NO_INT, TR_NO_INT);
    
    double temp_averages[6];
    FloatS1D a0(pin4_count, 0.0);
    FloatS1D a1(pin4_count, 0.0);
    FloatS1D a2(pin4_count, 0.0);
    FloatS1D a3(pin4_count, 0.0);
    FloatS1D a4(pin4_count, 0.0);
    FloatS1D a5(pin4_count, 0.0);
    FloatS1D temp_readings[6] = {a0, a1, a2, a3, a4, a5};
    
    int new_index = 0;
    int old_index = 0;
    bool timeout = true;
    
#if (!DATALOG_TEMP_CHANGE)
    printf("Warming up ");
#endif
    for (int n = 0; n < 60; n++)
    {
        if (tr_sp->reset_flag!= EVs_RUN_MODE)
        {
            DCV::GenericDlog::DLogTestMessage (1, "Warming up process is interrupted.");
            break;
        }
        
        new_index = n % 6;
        
        Cosmos::MicroSecDelay::wait(3000000); // Wait for 3 seconds
        temp_averages[new_index] = measureAndAverageTemp(pin4, valid, temp_readings[new_index]);
#if (DATALOG_TEMP_CHANGE)
        {
            int idx = 0;
    
            for (utl_IPinMLIter  pinItr = pin4.Begin(); !pinItr.End(); ++pinItr) 
            {
                int chan = (*pinItr).GetBoardChannel();
                int slot = (*pinItr).GetBoardSlot();
    
                GenericDlog::DLog(test_id + 10 + n, "Temperature readings", temp_readings[new_index][idx], 10.0, 130.0, U_deg_C, "", slot, chan);
                idx++;
            }
        }
#endif // DATALOG_TEMP_CHANGE
    
        // The first 15 seconds will not check the temperature differences.
        if (n >= 5)
        {
            old_index = (new_index + 1) % 6;
            
            if ((temp_averages[new_index] - temp_averages[old_index]) <= TEMPERATURE_DIFF_ALLOWANCE)
            {
                break;
            }
        }
        
#if (!DATALOG_TEMP_CHANGE)
        printf(".");
#endif
    }
#if (!DATALOG_TEMP_CHANGE)
    printf("\n");
#endif
    
#if (!DATALOG_TEMP_CHANGE)
    // Datalog last three temperature readings
    int idx0;
    int idx1;
    int idx2;
    
    idx2 = new_index;
    
    if (idx2 >= 2)
    {
        idx1 = idx2 - 1;
        idx0 = idx2 - 2;
    }
    else if (idx2 == 1)
    {
        idx1 = idx2 - 1;
        idx0 = 5;
    }
    else
    {
        idx1 = 5;
        idx0 = 4;
    }
    
    index = 0;
    for (utl_IPinMLIter  pinItr = pin4.Begin(); !pinItr.End(); ++pinItr) 
    {
        int chan = (*pinItr).GetBoardChannel();
        int slot = (*pinItr).GetBoardSlot();
        int cage = slot/FIRST_THCTL_SLOT;
        
        statusPSM5Cage[cage] &= GenericDlog::DLog(test_id + 1, "T - 2 Temperature", temp_readings[idx0][index], 10.0, 130.0, U_deg_C, "", slot, chan);
        statusPSM5Cage[cage] &= GenericDlog::DLog(test_id + 2, "T - 1 Temperature", temp_readings[idx1][index], 10.0, 130.0, U_deg_C, "", slot, chan);
        statusPSM5Cage[cage] &= GenericDlog::DLog(test_id + 3, "T - 0 Temperature", temp_readings[idx2][index], 10.0, 130.0, U_deg_C, "", slot, chan);
        
        index++;
    }
#endif  // DATALOG_TEMP_CHANGE
    
    DcvDlogControl::SetStdfEnable(true);
    
    // Stop the warming up process
    DIGITAL.SetDriveMode(allGx1Pins, DIGITAL_DRV_MODE_OFF);
    VI.ForceV(allGx1Pins, 0);
    VI.Disconnect(allGx1Pins);
    DIGITAL.Disconnect(allGx1Pins, DIGITAL_DCL_TO_DUT);
    selectAdcMeasTarget(allGx1Ipins, PpmuToAdc, NO_CONNECTION, PpmuToAdc, NO_CONNECTION);

    return (statusPSM5Cage[0] & statusPSM5Cage[1]);
}

//=======================================================================
// PSM5_GX1StabilizeTemperature::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus PSM5_GX1StabilizeTemperature::Execute(const utl_IPinML& iPins)
{
    statusPSM5Cage[0] = true;
    statusPSM5Cage[1] = true;

    DCV::GenericDlog::useRegistry(PSM_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    skipPsm5Check = false;
    DiagSupportLib::GetCharParameter("SkipPsm5Check", skipPsm5Check);

    PinML allGx1Pins;
    if (skipPsm5Check) {
        validSlots.clear(); // skip slot validation since iPins contain the pins of this instrument

        // filter out unused channels
        const PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));
        Psm5DiagUtil::GetValidViPinML(iPins, pins, Psm5DiagUtil::Gx1, validSlots, allGx1Pins, skipPsm5Check);
    } else {
        const char *pinList;
        DCVAPI::DiagSupportAPI::GetCharParameter("PinList", pinList);
        // Due to a bug in GetCharParameter, must copy the string to a temp buffer
        // before calling GetCharParameter again.
        pinListBuff = std::string(pinList);

        const char *slotList;
        DCVAPI::DiagSupportAPI::GetCharParameter("SlotList", slotList);
        std::string const slotListBuff(slotList);
        Psm5DiagUtil::getSlotSet(slotListBuff, validSlots);

        PinML pinListPins(pinListBuff.c_str());
        Psm5DiagUtil::GetValidViPinML(iPins, pinListPins, Psm5DiagUtil::Gx1, validSlots, allGx1Pins, skipPsm5Check);
    }

    if (allGx1Pins.GetNumPins() > 0) {
        utl_IPinML allGx1Ipins(UTL_GetInternalPinML(allGx1Pins));
        runtest(allGx1Ipins);
    } else {
        statusPSM5Cage[0] = statusPSM5Cage[1] = false;
    }

    if (!skipPsm5Check) {
        //Datalog PSM5 for status
        const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
        for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr) 
        {
            int slotNum(slotItr.getSlotId());
            int cage = slotNum/FIRST_THCTL_SLOT;

            if (statusPSM5Cage[cage])
                GenericDlog::DLogPassMessage(slotNum, 0, 0, "", "");
            else
                GenericDlog::DLogFailMessage(slotNum, 0, 0, "", "");
        }
    }

    return DCVAPI::DIAGSTATUS_PASS;
}

void PSM5_GX1StabilizeTemperature::TaskCleanup(const utl_IPinML& iPins)
{
    PinML pinListPins(skipPsm5Check ? UTL_GetPinMLFromPgid(iPins.GetPgid()) : pinListBuff.c_str());
    PinML allGx1Pins;
    Psm5DiagUtil::GetValidViPinML(iPins, pinListPins, Psm5DiagUtil::Gx1, validSlots, allGx1Pins, skipPsm5Check);

    if (allGx1Pins.GetNumPins() > 0) {
        utl_IPinML allGx1Ipins(UTL_GetInternalPinML(allGx1Pins));

        DcvDlogControl::SetStdfEnable(true);

        // Stop the warming up process
        DIGITAL.SetDriveMode(allGx1Pins, DIGITAL_DRV_MODE_OFF);
        VI.ForceV(allGx1Pins, 0);
        VI.Disconnect(allGx1Pins);
        DIGITAL.Disconnect(allGx1Pins, DIGITAL_DCL_TO_DUT);
        selectAdcMeasTarget(allGx1Ipins, PpmuToAdc, NO_CONNECTION, PpmuToAdc, NO_CONNECTION);
    }
    
    return;
}

