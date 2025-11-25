
/*************************************************************************\
 * (c) Copyright 2020, Cohu, Inc.                                          *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: PD3x_TemperatureTests.cpp
//
// Purpose: Check the temperature of the PMU ICs.
//
// History:
//          06/20/2020 Hossein Moghadam  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////


#include <math.h>
#include "dev/PinGroupFilter.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "PD3x_Chk_TestID_Registry.h"
#include "testerbus/manager/TesterBusIf.h"
#include "genericDlog.h"
#include "config/phx_pd3x/PD3xGlobals.h"
#include "../common/PD3x_DiagUtil.h"
#include "PD3x_TemperatureTests.h"


using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::PHX_PD3x;


bool PD3x_TemperatureTests::runtest(const utl_IPinML& iPins)
{
    bool status(true);
    bool isSim(TesterBusIf::isSimMode());
    int verbose(0);
    int measSamples(1);
    double mvRangeVoltage(6.0);
    int outputChannel(0);

    double tempPmuExpect(0.0);
    double tempPmuLoLimit(0.0);
    double tempPmuHiLimit(0.0);
    int tempPmuDlogId(0);

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("MeasSamples", measSamples);
    DiagSupportLib::GetCharParameter("MVRangeVoltage", mvRangeVoltage);
    DiagSupportLib::GetCharParameter("OutputChannel", outputChannel);

    DiagSupportLib::GetTaskLimits("TempPmu", tempPmuExpect, tempPmuLoLimit, tempPmuHiLimit, 0.0, 0.0, 0.0);

    PinGroupFilter filtGrpTempPmu(iPins, 8, outputChannel);
    utl_IPinML iPinTempPmu(filtGrpTempPmu.PinMLGroup());
    PinML pinTempPmu = UTL_GetPinMLFromPgid(iPinTempPmu.GetPgid());
    FloatM1D tempPmuM1D(pinTempPmu.GetNumPins(), 0.0);

    tempPmuDlogId = 10000*outputChannel;

    std::string tempPmulogMsg = "PEIC Temperature";

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().enableLog();

    //1. Set PMUs and ADCs to Default state.
    //2. Set PMU output to HiZ.
    VI.InitializeMeasure(pinTempPmu);
    VI.Disconnect(pinTempPmu);

    //3. Set ADC for MV
    VI.SetMeasureSamples(pinTempPmu, measSamples);
    VI.SetMeasureVRange(pinTempPmu, mvRangeVoltage);

    //4. Open K_ADC and K_PMU switches.
    VI.Connect(pinTempPmu, VI_TO_DUT, VI_MODE_VM);
    PD3xDcvUtil::connectChannelSwitch(iPinTempPmu, K_ADC | K_PMU, DISCONNECT);

    //5. Close MON-OE for all PMU temperature channel.
    PD3xDcvUtil::setPmuMonVoutEnaShiftScale(iPinTempPmu, PMU_SEQUENTIAL, PMU_MON_OE_WE, 0x1, 0x0, 0x0);

    //6. Set all PMU monitor to Vpos to Diag, Vneg to GND, and Diag to Central-Diag (Vpos 010b; Vneg 000b; Diag 011b).
    PD3xDcvUtil::setPmuMonVoutSrc(iPinTempPmu, PMU_SEQUENTIAL, PMU_SEL_DIAG_WE | PMU_SEL_VPOS_WE | PMU_SEL_VNEG_WE, 0x3, 0x2, 0x0);

    //7. Set PMU channels to mon shift to 0V (MON-Shift 1010b) and scale gain 1 (MON-Scale 100b).
    PD3xDcvUtil::setPmuMonVoutEnaShiftScale(iPinTempPmu, PMU_SEQUENTIAL, PMU_MON_SHIFT_WE | PMU_MON_SCALE_WE, 0x0, PMU_MON_SHIFT_0V, 0x4);

    //9. MV with ADC on all pins.
    utl_IPinMLIter pinItr;

    VI.ClearMeasurements(pinTempPmu);//Clear measurement buffer/fifo 
    VI.StartMeasure(pinTempPmu, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage(pinTempPmu, tempPmuM1D, 0.0);

    utl_IRWFloatM1DIter tempPmuM1DIter(tempPmuM1D, pinItr);

    for (pinItr = iPinTempPmu.Begin(); !pinItr.End(); ++pinItr) {
        int slot = (*pinItr).GetBoardSlot();
        int chan = (*pinItr).GetBoardChannel();

        double tempPmuV(*tempPmuM1DIter);
        double tempPmu = tempPmuV*118-113; //translate voltage into temperature

        if(isSim)
            tempPmu = tempPmuExpect;

        status &= GenericDlog::DLog(
                /* testID   */ tempPmuDlogId,
                /* slot     */ slot,
                /* chan     */ chan+1,
                /* value    */ tempPmu,
                /* expected */ tempPmuExpect,
                /* loLim    */ tempPmuLoLimit,
                /* hiLim    */ tempPmuHiLimit,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_DEGREE,
                /* comment  */ tempPmulogMsg.c_str());

        if (verbose & SUPPORT_INFO) {
            status &= GenericDlog::DLog(
                    /* testID   */ tempPmuDlogId+1000,
                    /* slot     */ slot,
                    /* chan     */ chan+1,
                    /* value    */ tempPmuV,
                    /* expected */ TR_NO_FLOAT,
                    /* loLim    */ TR_NO_FLOAT,
                    /* hiLim    */ TR_NO_FLOAT,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ "VERBOSE Monitor Output Voltage");
        }
    }


    if (verbose & SIM_TRACE)
        Core::TesterBusIf().disableLog();

    return status;
}


LTXC::DCVAPI::DiagStatus PD3x_TemperatureTests::Execute(const utl_IPinML& iPins)
{
    GenericDlog::useRegistry(PD3x_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    runtest(iPins);   // pass the full pin list

    // Return status does not really matter:  the DCV datalogger controls the
    // status displayed in the diag summary, and stored in the PDB.
    return DCVAPI::DIAGSTATUS_PASS;
}


void PD3x_TemperatureTests::TaskCleanup(const utl_IPinML& iPins)
{
    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    //11. Set PMU channels to mon shift to 0V (MON-Shift 1010b).
    //12. Open MON-OE for all PMU channels.
    PD3xDcvUtil::setPmuMonVoutEnaShiftScale(iPins, PMU_PARALLEL, PMU_MON_OE_WE | PMU_MON_SHIFT_WE, 0x0, PMU_MON_SHIFT_DEFAULT, 0x0);

    //13. Set all PMU monitor to Vpos and Vneg to Default.
    PD3xDcvUtil::setPmuMonVoutSrc(iPins, PMU_PARALLEL, PMU_SEL_VPOS_WE | PMU_SEL_VNEG_WE, 0x0, PMU_SEL_VPOS_DEFAULT, PMU_SEL_VNEG_DEFAULT);

    //14. Set PMUs and ADCs to Default state.
    VI.InitializeMeasure(pins);
    VI.Disconnect(pins);
}

