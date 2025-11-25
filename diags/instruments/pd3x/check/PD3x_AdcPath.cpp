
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
// Module: PD3x_AdcPath.cpp
//
// Purpose: Test for unwanted connections between ADC channels.
//
// History:
//          03/20/2020 Hossein Moghadam  Rev. 1.0  Created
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
#include "PD3x_AdcPath.h"


using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::PHX_PD3x;


bool PD3x_AdcPath::runtest(const utl_IPinML& iPins)
{
    bool status(true);
    bool isSim(TesterBusIf::isSimMode());
    int verbose(0);
    int measSamples(1);
    double vrange(6.0);
    bool connectAdctoDut(true);
    bool connectPmutoDut(true);
    int connectDut(0x0);

    double tp0ChVExpect(0.0);
    double tp0ChVLoLimit(0.0);
    double tp0ChVHiLimit(0.0);
    int tp0ChVDlogId(10000);

    double tp1ChVExpect(0.0);
    double tp1ChVLoLimit(0.0);
    double tp1ChVHiLimit(0.0);
    int tp1ChVDlogId(20000);

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("MeasSamples", measSamples);
    DiagSupportLib::GetCharParameter("Vrange", vrange);
    DiagSupportLib::GetCharParameter("ConnectAdctoDut", connectAdctoDut);
    DiagSupportLib::GetCharParameter("ConnectPmutoDut", connectPmutoDut);

    DiagSupportLib::GetTaskLimits("Tp0ChV", tp0ChVExpect, tp0ChVLoLimit, tp0ChVHiLimit, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("Tp1ChV", tp1ChVExpect, tp1ChVLoLimit, tp1ChVHiLimit, 0.0, 0.0, 0.0);


    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().enableLog();

    //1. Set PMUs and ADCs to Default state.
    //2. Set PMU output to HiZ.
    VI.InitializeMeasure(pins);
    VI.Disconnect(pins);

    //Set ADC for MV
    VI.SetMeasureSamples(pins, measSamples);
    VI.SetMeasureVRange(pins, vrange);

    //3. Close K_PMU and K_ADC for all channels (this is done to check that there are not shorts between PMU output to ADC input).
    connectDut = (connectAdctoDut) ? K_ADC : 0;
    connectDut |= (connectPmutoDut) ? K_PMU : 0;

    VI.Connect(pins, VI_TO_DUT, VI_MODE_VM);
    PD3xDcvUtil::connectChannelSwitch(iPins, connectDut, CONNECT);

    //4. Close MON-OE for all PMU channels.
    PD3xDcvUtil::setPmuMonVoutEnaShiftScale(iPins, PMU_PARALLEL, PMU_MON_OE_WE, 0x1, 0x0, 0x0);

    //5. Set DGS ADC input to GND (done by API).
    //6. Set all PMU channels mon input to Ground (Vpos 0V; Vneg 0V; 000b).
    PD3xDcvUtil::setPmuMonVoutSrc(iPins, PMU_PARALLEL, PMU_SEL_VPOS_WE | PMU_SEL_VNEG_WE, 0x0, 0x0, 0x0);

    //10. Repeat 7 to 9 with even and odd channels setting reversed.
    for (int tpIdx = 0; tpIdx < 2; ++tpIdx) {

        int chTp1Sel = (tpIdx == 0) ? 1 : 0;

        PinGroupFilter filtGrpTp0Ch(iPins, 2, tpIdx);
        utl_IPinML iPinTp0Ch(filtGrpTp0Ch.PinMLGroup());
        PinML pinTp0Ch = UTL_GetPinMLFromPgid(iPinTp0Ch.GetPgid());
        FloatM1D tp0ChM1D(pinTp0Ch.GetNumPins(), 0.0);

        std::string tp0ChDlogMsg = "ADC path @ 0 V ";

        PinGroupFilter filtGrpTp1Ch(iPins, 2, chTp1Sel);
        utl_IPinML iPinTp1Ch(filtGrpTp1Ch.PinMLGroup());
        PinML pinTp1Ch = UTL_GetPinMLFromPgid(iPinTp1Ch.GetPgid());
        FloatM1D tp1ChM1D(pinTp1Ch.GetNumPins(), 0.0);

        std::string tp1ChDlogMsg = "ADC path @ 2.5 V ";

        //7. Set PMU even channels to mon shift to 0V (MON-Shift 1010b) and scale gain 1 (MON-Scale 100b).
        PD3xDcvUtil::setPmuMonVoutEnaShiftScale(iPinTp0Ch, PMU_SEQUENTIAL, PMU_MON_SHIFT_WE | PMU_MON_SCALE_WE, 0x0, PMU_MON_SHIFT_0V, 0x4);

        //8. Set PMU odd channels to mon shift to 2.5V (MON-Shift 1010b) and scale gain 1 (MON-Scale 100b).
        PD3xDcvUtil::setPmuMonVoutEnaShiftScale(iPinTp1Ch, PMU_SEQUENTIAL, PMU_MON_SHIFT_WE | PMU_MON_SCALE_WE, 0x0, 0xA, 0x4);

        //9. MV with ADC on all pins.
        utl_IPinMLIter pinItr;

        VI.ClearMeasurements(pinTp0Ch);//Clear measurement buffer/fifo 
        VI.StartMeasure(pinTp0Ch, VI_MEASURE_V, VI_MEASURE_AVERAGE);
        VI.ReadMeasureAverage(pinTp0Ch, tp0ChM1D, 0.0);

        utl_IRWFloatM1DIter tp0ChM1DIter(tp0ChM1D, pinItr);

        for (pinItr = iPinTp0Ch.Begin(); !pinItr.End(); ++pinItr) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel();

            double tp0ChV(*tp0ChM1DIter);

            if(isSim)
                tp0ChV = tp0ChVExpect;

            status &= GenericDlog::DLog(
                    /* testID   */ tp0ChVDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan+1,
                    /* value    */ tp0ChV,
                    /* expected */ tp0ChVExpect,
                    /* loLim    */ tp0ChVLoLimit,
                    /* hiLim    */ tp0ChVHiLimit,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ tp0ChDlogMsg.c_str());
        }

        VI.ClearMeasurements(pinTp1Ch);//Clear measurement buffer/fifo 
        VI.StartMeasure(pinTp1Ch, VI_MEASURE_V, VI_MEASURE_AVERAGE);
        VI.ReadMeasureAverage(pinTp1Ch, tp1ChM1D, 0.0);

        utl_IRWFloatM1DIter tp1ChM1DIter(tp1ChM1D, pinItr);

        for (pinItr = iPinTp1Ch.Begin(); !pinItr.End(); ++pinItr) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel();

            double tp1ChV(*tp1ChM1DIter);

            if(isSim)
                tp1ChV = tp1ChVExpect;

            status &= GenericDlog::DLog(
                    /* testID   */ tp1ChVDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan+1,
                    /* value    */ tp1ChV,
                    /* expected */ tp1ChVExpect,
                    /* loLim    */ tp1ChVLoLimit,
                    /* hiLim    */ tp1ChVHiLimit,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ tp1ChDlogMsg.c_str());
        }
    }

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().disableLog();

    return status;
}


LTXC::DCVAPI::DiagStatus PD3x_AdcPath::Execute(const utl_IPinML& iPins)
{
    GenericDlog::useRegistry(PD3x_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    runtest(iPins);   // pass the full pin list

    // Return status does not really matter:  the DCV datalogger controls the
    // status displayed in the diag summary, and stored in the PDB.
    return DCVAPI::DIAGSTATUS_PASS;
}


void PD3x_AdcPath::TaskCleanup(const utl_IPinML& iPins)
{
    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    //11. Set PMU even channels to mon shift to 0V (MON-Shift 1010b).
    //12. Open MON-OE for all PMU channels.
    PD3xDcvUtil::setPmuMonVoutEnaShiftScale(iPins, PMU_PARALLEL, PMU_MON_OE_WE | PMU_MON_SHIFT_WE, 0x0, PMU_MON_SHIFT_DEFAULT, 0x0);

    //13. Set DGS ADC input to DGS.
    //14. Open K_PMU and K_ADC for all channels.
    PD3xDcvUtil::connectChannelSwitch(iPins, K_ADC | K_PMU, DISCONNECT);

    //15. Set PMUs and ADCs to Default state.
    PD3xDcvUtil::setPmuMonVoutSrc(iPins, PMU_PARALLEL, PMU_SEL_VPOS_WE | PMU_SEL_VNEG_WE, 0x0, PMU_SEL_VPOS_DEFAULT, PMU_SEL_VNEG_DEFAULT);

    VI.InitializeMeasure(pins);
    VI.Disconnect(pins);
}
