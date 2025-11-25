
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
// Module: PSM5_PD2xPathCapacitance.cpp
//
// Purpose: Measures the capacitance of instrument's path connection cables. 
//
// History:
//          07/26/2021 Hossein Moghadam  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////


#include <math.h>
#include "dev/PinGroupFilter.h"
#include "dev/DcvApiGenericDlog.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter
#include "genericDlog.h"
#include "DcvApiDiagSupport.h"
#include "PSM_TestID_Registry.h"
#include "config/phx_pd1/PD1Globals.h"
#include "PSM5_DiagUtil.h"
#include "PSM5_PD2xPathCapacitance.h"
#include "PSM5_Dlog.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;


bool PSM5_PD2xPathCapacitance::runtest(const utl_IPinML& iPins)
{
    bool isSim(TesterBusIf::isSimMode());
    int measSamples(1);
    int measFinalStateSamples(1);
    int verbose(0);
    double mvRangeVoltage(0.0);
    double measDelay(8.2e-6);
    double continuityDacFV(0.0);
    double continuityDacFVRange(0.0);
    double leakageDacFV(0.0);
    double leakageDacFVRange(0.0);
    bool noPSM5Limits(false);

    double pathCapacitanceExpect(0.0);
    double pathCapacitanceLoLimit(0.0);
    double pathCapacitanceHiLimit(0.0);
    int pathCapacitanceDlogId(10000);


    DiagSupportLib::GetTaskParameter("MeasSamples", measSamples, 0);
    DiagSupportLib::GetTaskParameter("MeasFinalStateSamples", measFinalStateSamples, 0);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("MVRangeVoltage", mvRangeVoltage);
    DiagSupportLib::GetCharParameter("MeasDelay", measDelay);
    DiagSupportLib::GetCharParameter("ContinuityDacFV", continuityDacFV);
    DiagSupportLib::GetCharParameter("ContinuityDacFVRange", continuityDacFVRange);
    DiagSupportLib::GetCharParameter("LeakageDacFV", leakageDacFV);
    DiagSupportLib::GetCharParameter("LeakageDacFVRange", leakageDacFVRange);
    DiagSupportLib::GetCharParameter("NoPSM5Limits", noPSM5Limits);

    if (noPSM5Limits)
        DiagSupportLib::GetTaskLimits("NoPSM5PathCapacitance", pathCapacitanceExpect, pathCapacitanceLoLimit, pathCapacitanceHiLimit, 0.0, 0.0, 0.0);
    else
        DiagSupportLib::GetTaskLimits("PathCapacitance", pathCapacitanceExpect, pathCapacitanceLoLimit, pathCapacitanceHiLimit, 0.0, 0.0, 0.0);

    double const leakRes(499e3); // leakage resistor: 499 KOhms

    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().enableLog();


    //1. Set boards to default state.
    VI.InitializeMeasure(pins);
    VI.Disconnect(pins);

    //2. Set all channels to FV 10V at 10V range using Leakage DAC.
    VI.SetSource(pins, VI_SOURCE_LOAD_LEAKAGE);
    VI.ForceV(pins, leakageDacFV, leakageDacFVRange);

    //3. Set all channels to FV 0V at 10V range using Continuity DAC.
    VI.SetSource(pins, VI_SOURCE_LOAD_CONTINUITY);
    VI.ForceV(pins, continuityDacFV, continuityDacFVRange);

    //4. Configure all channels to MV 10V range, 8.2us sampling interval, and 256 samples.
    VI.SetMeasureVRange(pins, mvRangeVoltage);
    VI.SetMeasureSamples(pins, measSamples);
    VI.SetMeasureDelay(pins, measDelay);

    //5. Connect all channels to DUT.
    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

    //9. Repeat steps 4-8 for all channels.
    for (int chIdx = 0; chIdx < MAX_VI_CHANNELS_PER_BOARD_PD1; ++chIdx) {

        PinGroupFilter filtGrpTestCh(iPins, MAX_VI_CHANNELS_PER_BOARD_PD1, chIdx);
        utl_IPinML iPinsTestCh = filtGrpTestCh.PinMLGroup();
        PinML pinMLTestCh(UTL_GetPinMLFromPgid(iPinsTestCh.GetPgid()));

        //Skip if test pin or measure voltage pins are not present
        if (iPinsTestCh.GetNumPins() <= 0)
            continue;

        //6. Start MV and immediately switch testpin’s DUT connection from Continuity DAC to Leakage DAC.
        VI.SetSource(pinMLTestCh, VI_SOURCE_LOAD_LEAKAGE);

        VI.ClearMeasurements(pinMLTestCh);//Clear measurement buffer/fifo 

        SEQ.DeleteAll();
        SEQ.BeginRecording("StartMVCloseLkSw");

        VI.StartMeasure(pinMLTestCh, VI_MEASURE_V, VI_MEASURE_SAMPLES);

        VI.Connect(pinMLTestCh, VI_TO_DUT, VI_MODE_LOCAL);

        SEQ.EndRecording();

        SEQ.SetTimeout(50.0e-3);
        SEQ.Start("StartMVCloseLkSw");

        if (SEQ.Wait())
            SEQ.Stop();

        //7. Read measurements back and search for voltage points close to 10% and 90% of the step to get time constant and then get the capacitance and datalog.
        FloatM2D resultsMVM2D(pinMLTestCh.GetNumPins(), measSamples, -123.4e6);
        VI.ReadMeasureSamples(pinMLTestCh, resultsMVM2D, 0.0);


        utl_IPinMLIter pinItr;
        int pinIdx(0);

        ///utl_IRWFloatM2DIter resultsMVM2DIter(resultsMVM2D, pinItr);

        int measFinalStart = measSamples - measFinalStateSamples;
        double idealInitVolt = continuityDacFV;
        double idealFinalVolt = leakageDacFV;
        double idealStep = idealFinalVolt - idealInitVolt;
        double idealInitPerc = idealInitVolt + idealStep*0.1;
        double idealFinalPerc = idealInitVolt + idealStep*0.9;

        double upperBound = idealInitVolt + idealStep;
        double lowerBound = idealInitPerc;

        if (idealStep < 0) {
            upperBound = idealInitPerc;
            lowerBound = idealInitVolt + idealStep;
        }

        for (pinItr = iPinsTestCh.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel()+1;
            int cage = slot/FIRST_THCTL_SLOT;

            double pathCapacitance(0.0);

            if(isSim) {
                pathCapacitance = pathCapacitanceExpect;
            } else {

                double measFinalVolt = 0.0;
                int locInit = 0;
                int locFinal = 0;
                double locInitVolt = resultsMVM2D[SITE_1][pinIdx][0];
                double locFinalVolt = resultsMVM2D[SITE_1][pinIdx][0];
                double prevAbsDiffInit = fabs(idealStep);
                double prevAbsDiffFinal = fabs(idealStep);

                for (int sampleIdx = 1; sampleIdx < measSamples; ++sampleIdx) {
                    double const meas(resultsMVM2D[SITE_1][pinIdx][sampleIdx]);

                    if (verbose & SUPPORT_INFO)
                        std::cout << "Slot: " << slot << " Chan: " << chan << " Sample" << sampleIdx << ": " << meas << std::endl;

                    if (measFinalStart <= sampleIdx)
                        measFinalVolt += meas;

                    //Ignore samples that are between these voltage values to prevent bad data from being used.
                    if ((meas < lowerBound) || (meas > upperBound))
                        continue;

                    double absDiffInit = fabs(idealInitPerc - meas);
                    double absDiffFinal = fabs(idealFinalPerc - meas);

                    if (absDiffInit < prevAbsDiffInit) {
                        prevAbsDiffInit = absDiffInit;
                        locInit = sampleIdx;
                        locInitVolt = meas;
                    }

                    if (absDiffFinal < prevAbsDiffFinal) {
                        prevAbsDiffFinal = absDiffFinal;
                        locFinal = sampleIdx;
                        locFinalVolt = meas;
                    }
                }

                measFinalVolt = measFinalVolt/measFinalStateSamples;

                double valueRC = ((locFinal - locInit)*measDelay)/log((locInitVolt - measFinalVolt)/(locFinalVolt - measFinalVolt));
                pathCapacitance = valueRC/leakRes;


                if (verbose & SUPPORT_INFO) {
                    std::cout << "Slot: " << slot << " Chan: " << chan << " Final Voltage Value: " << measFinalVolt << std::endl
                        << "Closest 10% (" << idealInitPerc << " V) Voltage point @ Sample" << locInit << ": " << locInitVolt << " V" << std::endl
                        << "Closest 90% (" << idealFinalPerc << " V)Voltage point @ Sample" << locFinal << ": " << locFinalVolt << " V" << std::endl
                        << " RC time constant: " << valueRC << std::endl;
                }
            }

            statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                    /* testID   */ pathCapacitanceDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ pathCapacitance,
                    /* expected */ pathCapacitanceExpect,
                    /* loLim    */ pathCapacitanceLoLimit,
                    /* hiLim    */ pathCapacitanceHiLimit,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DLOG_UNIT_FARAD,
                    /* comment  */ "Measured path capacitance");


        }

        //8. Set the testpin to FV 0V using Continuity DAC.
        VI.SetSource(pinMLTestCh, VI_SOURCE_LOAD_CONTINUITY);
        VI.Connect(pinMLTestCh, VI_TO_DUT, VI_MODE_LOCAL);

    }

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().disableLog();

    return (statusPSM5Cage[0]&statusPSM5Cage[1]);
}


LTXC::DCVAPI::DiagStatus PSM5_PD2xPathCapacitance::Execute(const utl_IPinML& iPins)
{
    statusPSM5Cage[0] = true;
    statusPSM5Cage[1] = true;

    DCV::GenericDlog::useRegistry(PSM_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    skipPsm5Check = false;
    DiagSupportLib::GetCharParameter("SkipPsm5Check", skipPsm5Check);
    PSM5_Dlog::Reference().setup(skipPsm5Check, false); // false is for no loadboard

    PinML validPD2xPins;
    if (skipPsm5Check) {
        validSlots.clear(); // skip slot validation since iPins contain the pins of this instrument

        // filter out unused channels
        const PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));
        Psm5DiagUtil::GetValidPD2xPinML(iPins, pins, validSlots, validPD2xPins, skipPsm5Check);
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

        PinML allPD2xPins(pinListBuff.c_str());
        Psm5DiagUtil::GetValidPD2xPinML(iPins, allPD2xPins, validSlots, validPD2xPins, skipPsm5Check);
    }

    if (validPD2xPins.GetNumPins() > 0) {
        utl_IPinML validPD2xIPins = UTL_GetInternalPinML(validPD2xPins);
        runtest(validPD2xIPins);   // pass the full pin list
    } else {
        statusPSM5Cage[0] = statusPSM5Cage[1] = false;
    }

    if (!skipPsm5Check) {
        //Datalog PSM5 for status
        const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
        for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr) {
            int slotNum(slotItr.getSlotId());
            int cage = slotNum/FIRST_THCTL_SLOT;

            //For SMC+ status
            if (statusPSM5Cage[cage])
                GenericDlog::DLogPassMessage(slotNum, 0, 0, "", "");
            else
                GenericDlog::DLogFailMessage(slotNum, 0, 0, "", "");
        }
    }

    // Return status does not really matter:  the DCV datalogger controls the
    // status displayed in the diag summary, and stored in the PDB.
    return DCVAPI::DIAGSTATUS_PASS;
}


void PSM5_PD2xPathCapacitance::TaskCleanup(const utl_IPinML& iPins)
{
    //10. Disconnect all channels from DUT.
    PinML validPD2xPins;
    if (skipPsm5Check) {
        const PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));
        Psm5DiagUtil::GetValidPD2xPinML(iPins, pins, validSlots, validPD2xPins, skipPsm5Check);
    } else {
        PinML allPD2xPins(pinListBuff.c_str());
        Psm5DiagUtil::GetValidPD2xPinML(iPins, allPD2xPins, validSlots, validPD2xPins, skipPsm5Check);
    }
    if (validPD2xPins.GetNumPins() > 0) {
        VI.SetSource(validPD2xPins, VI_SOURCE_LOAD_LEAKAGE);
        VI.ForceV(validPD2xPins, 0.0, 9.9);

        VI.SetSource(validPD2xPins, VI_SOURCE_LOAD_CONTINUITY);
        VI.ForceV(validPD2xPins, 0.0, 9.9);

        VI.InitializeMeasure(validPD2xPins);
        VI.Disconnect(validPD2xPins);
    }
}
