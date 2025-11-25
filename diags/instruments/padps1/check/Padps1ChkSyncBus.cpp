// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: Anthony T.
// Date: August 22, 2016
// File: Padps1ChkSyncBus.cpp
// Description: Padps1ChkSyncBus DCV source file
//

#include "Padps1ChkSyncBus.h"
#include "Padps1ChkIDRegistry.h"      // for localRegistry[]
#include "common/PADPS1_DiagUtil.h"

#include <stdio.h> // for sprintf


#include "UnisonDiagnosticDrivers.h"
#include "utl_PinML.h"  // utl_IPinMLIter
#include "Sba/Sba.h"
#include "InitTester.h"               // For GetIDriverPointer()

#include "vector"
#include "string"
#include "DcvApiDiagSupport.h"

using namespace DCV;

//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void Padps1ChkSyncBus::InitParams(const utl_IPinML& pins)
{
   DCV_TRACE_BEGIN("InitParams")

   DCV_TRACE_END("InitParams")
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void Padps1ChkSyncBus::TaskSetup(const utl_IPinML&)
{
   DCV_TRACE_BEGIN("Setup")

   DCV_TRACE_END("Setup")
}

//-----------------------------------------------------------------------------
// This method is where the task is performed.
DiagStatus Padps1ChkSyncBus::Execute(const utl_IPinML& ipins)
{
    GenericDlog::useRegistry(PADPS1_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    double const vrange(8.0);
    double const iclamp(200e-3);
    double const imrange(100e-3);
    double const defaultMeasDelay(5.04e-6);
    int const defaultSamples(1);
    int const samples(5);
    int const numTestPoints(8);

    const PinML pins(UTL_GetPinMLFromPgid(ipins.GetPgid()));
    VI.Disconnect(pins); 
    VI.Force(pins, VI_FORCE_V, 0.0, vrange, iclamp, -iclamp);

    StiSba *sba((StiSba*) GetIDriverPointer(TH_SLOT_SBA));

    for (utl_IPinMLIter pinIter (ipins.Begin()); !pinIter.End(); ++pinIter)
    {
        int const slot((*pinIter).GetBoardSlot());
        int const chan((*pinIter).GetTesterBusResourceItem().getInstrRelativeId()+1);
        PinM const pin(UTL_GetPinMFromPgid((*pinIter).GetPgid()));

        UINT const sbaSlot(SbaSlotForCageSlot(slot));
        sba->BoardInit(sbaSlot);

        PADPS1_DiagUtil::setCompensation(
            pin,
            PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0,
            PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5,
            PADPS1_DiagUtil::PADPS1_COMP_TIME_50US,
            false);
        VI.Gate(pin, VI_GATE_ON);
        VI.SetMeasureIRange(pin, imrange);

        int tpIdx(0);
        double tpVal(0.0);
        // test sync bus using the start strigger and measure average setup
        for (tpIdx = 1, tpVal = -2.0; tpIdx <= numTestPoints; ++tpIdx, tpVal += 1.4)
        {
            int const idNum(tpIdx);
            VI.Force(pin, VI_FORCE_V, tpVal, vrange, iclamp, -iclamp);
            Cosmos::MicroSecDelay::wait(3000);
            VIDIAG.StartMeasureSync(
                pin,
                VI_MEASURE_V,
                VI_MEASURE_AVERAGE,
                vrange,
                defaultSamples,
                defaultMeasDelay,
                VI_TRIGGER_START,
                CONNECT_ON,
                tpIdx-1);
            sba->SyncBusCPUTrigger(sbaSlot, (SYNCBUS_LINE) (tpIdx-1));
            Cosmos::MicroSecDelay::wait(100);
            FloatM measV;
            VI.ReadMeasureAverage(pin, measV, tpVal);

            char testPointStr[80];
            sprintf(testPointStr, "%4.4f V", tpVal);
            std::stringstream comment;
            comment << DCVAPI::DiagSupportAPI::GetExternalName()
                << " mode 2"
                << " @ " << (testPointStr);

            GenericDlog::DLog(
                idNum,
                slot,
                chan,
                measV[SITE_1],
                tpVal,
                tpVal-0.5,
                tpVal+0.5,
                DCV::DLOG_SCALE_NONE,
                DCV::DLOG_UNIT_VOLT,
                comment.str().c_str(),
                4);
        }
        // test sync bus using the step trigger and the measure samples setup
        for (tpIdx = 1, tpVal = -2.0; tpIdx <= numTestPoints; ++tpIdx, tpVal += 1.4)
        {
            int const idNum(tpIdx+100);
            VI.Force(pin, VI_FORCE_V, tpVal, vrange, iclamp, -iclamp);
            Cosmos::MicroSecDelay::wait(3000);
            VIDIAG.StartMeasureSync(
                pin,
                VI_MEASURE_V,
                VI_MEASURE_SAMPLES,
                vrange,
                samples,
                defaultMeasDelay,
                VI_TRIGGER_STEP,
                CONNECT_ON,
                tpIdx-1);

            // pulse appropriate CPU trigger register bit
            for (int sIdx = 1; sIdx <= samples; ++sIdx) 
            {
                sba->SyncBusCPUTrigger(sbaSlot, (SYNCBUS_LINE) (tpIdx-1));
                Cosmos::MicroSecDelay::wait(100);
            }
            FloatM1D measV;
            VI.ReadMeasureSamples(pin, measV, tpVal);

            char testPointStr[80];
            sprintf(testPointStr, "%4.4f V", tpVal);
            std::stringstream comment;
            comment << DCVAPI::DiagSupportAPI::GetExternalName()
                << " mode 3"
                << " @ " << (testPointStr);

            for (int sIdx = 0; sIdx < samples; ++sIdx)
                GenericDlog::DLog(
                    idNum,
                    slot,
                    chan,
                    measV[SITE_1][sIdx],
                    tpVal,
                    tpVal-0.5,
                    tpVal+0.5,
                    DCV::DLOG_SCALE_NONE,
                    DCV::DLOG_UNIT_VOLT,
                    comment.str().c_str(),
                    4);
        }
        VI.Force(pin, VI_FORCE_V, 0.0, vrange, iclamp, -iclamp);
        VI.Gate(pin, VI_GATE_OFF_LOZ);
        sba->BoardInit(sbaSlot);
    }
 return DCVAPI::DIAGSTATUS_PASS;
}

//-----------------------------------------------------------------------------
// This method is where Hardware cleanup is done (also called when user presses reset).
void Padps1ChkSyncBus::TaskCleanup(const utl_IPinML& iPins)
{
   DCV_TRACE_BEGIN("Cleanup")

   DCV_TRACE_END("Cleanup")
}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void Padps1ChkSyncBus::UpdateCharParams(const utl_IPinML& iPins)
{
   DCV_TRACE_BEGIN("UpdateCharParams")

   DCV_TRACE_END("UpdateCharParams")
}






