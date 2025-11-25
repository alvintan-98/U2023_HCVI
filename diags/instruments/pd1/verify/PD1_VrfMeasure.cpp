
/*************************************************************************
* (c) Copyright 2014-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: PD1_VrfMeasure.h
//
// Purpose: 
//
// History:
//          11/04/2014 Anthony Thongkham  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////
#include <math.h>
#include "utl_PinML.h"               // for utl_IPinML
#include "config/phx_pd1/PD1CalData.h"
#include "dev/PinGroupFilter.h"
#include "manager/ThreadInfo.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "PD1_VrfMeasure.h"
#include "instruments/pd1/common/PD1_DiagUtil.h"
#include "PD1_Verify_TestID_Registry.h"    // for PD_vrf_Registry
#include "testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"  //MP1 register defs
#include "UnisonDlog.h"
#include "UTLDelayManager.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::PHX_PD1::SEG1;
using namespace LTXC::PHX_PD1::SEG1::PDIG;
using LTXC::Cosmos::MicroSecDelay;

static UTL_DELAY_MANAGER*  viDelayManager = UTL_DELAY_MANAGER::GetDelayManager();

bool PD_ContinuityDacVrf::VrfContinuityDac(const utl_IPinML& iPins)
{
    bool status(true);
    double spec(0.0);
    double specLo(0.0);
    double specHi(0.0);
    double testPointLo(0.0);
    double testPointHi(0.0);
    double meterResolution(1e-5);
    int numTestPoints(2);
    int meterSamples(1);

    DiagSupportLib::GetTaskLimits("WideDacLimit", spec, specLo, specHi, 0.0, 0.0, 0.0);
    DiagSupportLib::GetCharParameter("FvTestPointLo", testPointLo);
    DiagSupportLib::GetCharParameter("FvTestPointHi", testPointHi);
    DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);
    DiagSupportLib::GetCharParameter("MeterSamples", meterSamples);
    DiagSupportLib::GetCharParameter("MeterResolution", meterResolution);

    PDDcvUtil *dcvUtil(PDDcvUtil::getInstance());
    utl_IPinMLIter pinItr;

    double const testPointStep((testPointHi - testPointLo) / (numTestPoints-1));
    std::vector<int> dlogIncrements;
    for (int testPointIdx = 0; testPointIdx < numTestPoints; ++testPointIdx) {
        dlogIncrements.push_back((testPointIdx+1) * 10);
    }

    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());

    SetupMeter();
    ConfigMeterVolt(PD_VRANGE_10V, meterResolution);

    // iterate per cage. S2S aligns the slots within a cage to each others.
    PinGroupFilter filtGrpBy1(iPins, 1 );
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
  
    CageIPinMLMap::iterator cageItr;
    for (cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++)
    {
        const utl_IPinML ThisCagePinML =((*cageItr).second); // this contains all the pins for this cage

        // get per slot PinML 
        // use pin filter to get one pin per slot for testing. 
        PinGroupFilter filtOnePinPerSlot(ThisCagePinML, PDDcvUtil::PD_MAX_PINS_PER_SLOT);
        utl_IPinML pinGrpOnePinPerSlot(filtOnePinPerSlot.PinMLGroup());

        SlotIPinMLMap slotPinGrpBySlotMap(filtOnePinPerSlot.SlotPinMLGroupMap());
        SlotIPinMLMap::iterator slotItr;
        utl_IPinML onePinPerSlot;

        int const firstSlot((*((*slotPinGrpBySlotMap.begin()).second).Begin()).GetBoardSlot());
        ConnectMeter(firstSlot);

        // Iterate over slots
        for (slotItr = slotPinGrpBySlotMap.begin(); slotItr!= slotPinGrpBySlotMap.end(); slotItr++ )
        {
            onePinPerSlot =((*slotItr).second); // this contains all the pins for this slot 
            pinItr = onePinPerSlot.Begin();
            int const slot((*pinItr).GetBoardSlot());
            int const chan((*pinItr).GetBoardChannel());

            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
            PD::PDCalData &calData(PD::PDCalData::reference(instr->getInstrInfo()));

            Cosmos::BitMask useDefaultsSave(calData.useDefaults);
            calData.useDefaults = (0 << PD::PDCalData::PPMU_FV); // use cal data but not default

            status &= dcvUtil->connectDactoCalBus(onePinPerSlot, PDDcvUtil::DAC_DISCONNECT);
            status &= dcvUtil->connectCalBusToBackplane(onePinPerSlot, PDDcvUtil::CAL_BUS_CONNECT);
            status &= dcvUtil->connectDactoCalBus(onePinPerSlot, PDDcvUtil::CONTINUITY_DAC_CONNECT);

            PinML pins = UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid());
            VI.SetSource(pins, VI_SOURCE_LOAD_CONTINUITY);

            for (int testPointIdx = 0; testPointIdx < numTestPoints; ++testPointIdx) {
                double const testPoint(testPointLo + testPointIdx * testPointStep);
                double limitLo = testPoint + specLo;
                double limitHi = testPoint + specHi;
                char testPointStr[80];
                sprintf(testPointStr, "%4.4f V", testPoint);
                std::stringstream comment;
                comment << DCVAPI::DiagSupportAPI::GetExternalName()
                    << " @ " << (testPointStr);

                VI.ForceV(pins, testPoint);
                hwc.usDelay().wait(); // status poller DAC_BUSY
                viDelayManager->WaitForSystem(); // wait for settling delay queued by the idrivers

                double measValueSum(0.0);
                for (int measIdx = 0; measIdx < meterSamples; ++measIdx)
                    measValueSum += MeasureMeterVolt(testPoint);
                double measValue = measValueSum / meterSamples;

                status &= dlog->DLog(
                    /* testID   */ dlogIncrements[testPointIdx],
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ measValue,
                    /* expected */ testPoint,
                    /* loLim    */ limitLo,
                    /* hiLim    */ limitHi,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ comment.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
            }
            VI.ForceV(pins, 0.0);
            status &= dcvUtil->connectDactoCalBus(onePinPerSlot, PDDcvUtil::DAC_DISCONNECT);
            status &= dcvUtil->connectCalBusToBackplane(onePinPerSlot, PDDcvUtil::CAL_BUS_DISCONNECT);

            calData.useDefaults = useDefaultsSave;
        }
        DisconnectMeter(firstSlot);
    }

    return status;
}

bool PD_LeakageDacVrf::VrfLeakageDac(const utl_IPinML& iPins)
{
    bool status(true);
    double spec(0.0);
    double specLo(0.0);
    double specHi(0.0);
    double testPointLo(0.0);
    double testPointHi(0.0);
    double meterResolution(1e-5);
    int numTestPoints(3);
    int meterSamples(1);

    DiagSupportLib::GetTaskLimits("WideDacLimit", spec, specLo, specHi, 0.0, 0.0, 0.0);
    DiagSupportLib::GetCharParameter("FvTestPointLo", testPointLo);
    DiagSupportLib::GetCharParameter("FvTestPointHi", testPointHi);
    DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);
    DiagSupportLib::GetCharParameter("MeterSamples", meterSamples);
    DiagSupportLib::GetCharParameter("MeterResolution", meterResolution);

    PDDcvUtil *dcvUtil(PDDcvUtil::getInstance());
    utl_IPinMLIter pinItr;

    double const testPointStep((testPointHi - testPointLo) / (numTestPoints-1));
    std::vector<int> dlogIncrements;
    for (int testPointIdx = 0; testPointIdx < numTestPoints; ++testPointIdx) {
        dlogIncrements.push_back((testPointIdx+1) * 10);
    }

    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());

    SetupMeter();
    ConfigMeterVolt(PD_VRANGE_10V, meterResolution);

    // iterate per cage. S2S aligns the slots within a cage to each others.
    PinGroupFilter filtGrpBy1(iPins, 1 );
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
  
    CageIPinMLMap::iterator cageItr;
    for (cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++)
    {
        const utl_IPinML ThisCagePinML =((*cageItr).second); // this contains all the pins for this cage

        // get per slot PinML 
        // use pin filter to get one pin per slot for testing. 
        PinGroupFilter filtOnePinPerSlot(ThisCagePinML, PDDcvUtil::PD_MAX_PINS_PER_SLOT);
        utl_IPinML pinGrpOnePinPerSlot(filtOnePinPerSlot.PinMLGroup());

        SlotIPinMLMap slotPinGrpBySlotMap(filtOnePinPerSlot.SlotPinMLGroupMap());
        SlotIPinMLMap::iterator slotItr;
        utl_IPinML onePinPerSlot;

        int const firstSlot((*((*slotPinGrpBySlotMap.begin()).second).Begin()).GetBoardSlot());
        ConnectMeter(firstSlot);

        // Iterate over slots
        for (slotItr = slotPinGrpBySlotMap.begin(); slotItr!= slotPinGrpBySlotMap.end(); slotItr++ )
        {
            onePinPerSlot =((*slotItr).second); // this contains all the pins for this slot 
            pinItr = onePinPerSlot.Begin();
            int const slot((*pinItr).GetBoardSlot());
            int const chan((*pinItr).GetBoardChannel());

            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
            PD::PDCalData &calData(PD::PDCalData::reference(instr->getInstrInfo()));

            Cosmos::BitMask useDefaultsSave(calData.useDefaults);

            calData.useDefaults = (0 << PD::PDCalData::PPMU_FV); // use DAC cal data but not default 

            status &= dcvUtil->connectDactoCalBus(onePinPerSlot, PDDcvUtil::DAC_DISCONNECT);
            status &= dcvUtil->connectCalBusToBackplane(onePinPerSlot, PDDcvUtil::CAL_BUS_CONNECT);
            status &= dcvUtil->connectDactoCalBus(onePinPerSlot, PDDcvUtil::LEAKAGE_DAC_CONNECT);

            PinML pins = UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid());
            VI.SetSource(pins, VI_SOURCE_LOAD_LEAKAGE);

            for (int testPointIdx = 0; testPointIdx < numTestPoints; ++testPointIdx) {
                double const testPoint(testPointLo + testPointIdx * testPointStep);
                double limitLo = testPoint + specLo;
                double limitHi = testPoint + specHi;
                char testPointStr[80];
                sprintf(testPointStr, "%4.4f V", testPoint);
                std::stringstream comment;
                comment << DCVAPI::DiagSupportAPI::GetExternalName()
                   << " @ " << (testPointStr);

                VI.ForceV(pins, testPoint);
                hwc.usDelay().wait(); // status poller DAC_BUSY
                viDelayManager->WaitForSystem(); // wait for settling delay queued by the idrivers

                double measValueSum(0.0);
                for (int measIdx = 0; measIdx < meterSamples; ++measIdx)
                    measValueSum += MeasureMeterVolt(testPoint);
                double measValue = measValueSum / meterSamples;

                status &= dlog->DLog(
                    /* testID   */ dlogIncrements[testPointIdx],
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ measValue,
                    /* expected */ testPoint,
                    /* loLim    */ limitLo,
                    /* hiLim    */ limitHi,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ comment.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
            }
            VI.ForceV(pins, 0.0);
            status &= dcvUtil->connectDactoCalBus(onePinPerSlot, PDDcvUtil::DAC_DISCONNECT);
            status &= dcvUtil->connectCalBusToBackplane(onePinPerSlot, PDDcvUtil::CAL_BUS_DISCONNECT);

            calData.useDefaults = useDefaultsSave;
        }
        DisconnectMeter(firstSlot);
    }

    return status;
}

bool PD_HighVoltageDacVrf::VrfHighVoltageDac(const utl_IPinML& iPins)
{
    bool status(true);
    double tightSpec(0.0);
    double tightSpecLo(0.0);
    double tightSpecHi(0.0);
    double wideSpec(0.0);
    double wideSpecLo(0.0);
    double wideSpecHi(0.0);
    double testPointLo(0.0);
    double testPointHi(0.0);
    double settlingDelay(0.0);
    double meterResolution(1e-5);
    int numTestPoints(3);
    int meterSamples(1);

    DiagSupportLib::GetTaskLimits("TightDacLimit", tightSpec, tightSpecLo, tightSpecHi, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("WideDacLimit", wideSpec, wideSpecLo, wideSpecHi, 0.0, 0.0, 0.0);
    DiagSupportLib::GetCharParameter("FvTestPointLo", testPointLo);
    DiagSupportLib::GetCharParameter("FvTestPointHi", testPointHi);
    DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);
    DiagSupportLib::GetCharParameter("SettlingDelay", settlingDelay);
    DiagSupportLib::GetCharParameter("MeterSamples", meterSamples);
    DiagSupportLib::GetCharParameter("MeterResolution", meterResolution);

    double spec(wideSpec);
    double specLo(wideSpecLo);
    double specHi(wideSpecHi);
    Core::Resource systemDmm("SYSTEM_DMM");
    Core::Resource allDmm3458("DMM3458A");
    if (allDmm3458.any() && allDmm3458.fullyContains(systemDmm)) {
      spec = tightSpec;
      specLo = tightSpecLo;
      specHi = tightSpecHi;
    }

    PDDcvUtil *dcvUtil(PDDcvUtil::getInstance());
    utl_IPinMLIter pinItr;

    double const testPointStep((testPointHi - testPointLo) / (numTestPoints-1));
    std::vector<int> dlogIncrements;
    for (int testPointIdx = 0; testPointIdx < numTestPoints; ++testPointIdx) {
        dlogIncrements.push_back((testPointIdx+1) * 10);
    }

    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());

    SetupMeter();
    ConfigMeterVolt(PD_VRANGE_20V, meterResolution);

    // iterate per cage. S2S aligns the slots within a cage to each others.
    PinGroupFilter filtGrpBy1(iPins, 1 );
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
  
    CageIPinMLMap::iterator cageItr;
    for (cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++)
    {
        const utl_IPinML ThisCagePinML =((*cageItr).second); // this contains all the pins for this cage

        // get per slot PinML 
        // use pin filter to get one pin per slot for testing. 
        PinGroupFilter filtOnePinPerSlot(ThisCagePinML, PDDcvUtil::PD_MAX_PINS_PER_SLOT);

        SlotIPinMLMap slotPinGrpBySlotMap(filtOnePinPerSlot.SlotPinMLGroupMap());
        SlotIPinMLMap::iterator slotItr;
        utl_IPinML onePinPerSlot;

        // get all pins per slot
        PinGroupFilter filtPinsPerSlot(ThisCagePinML, 1);
        SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());

        int const firstSlot((*((*slotPinGrpBySlotMap.begin()).second).Begin()).GetBoardSlot());
        ConnectMeter(firstSlot);

        // Iterate over slots
        SlotIPinMLMap::iterator allPinsSlotItr(slotPinsGrpBySlotMap.begin());
        for (slotItr = slotPinGrpBySlotMap.begin();
            slotItr != slotPinGrpBySlotMap.end() && allPinsSlotItr != slotPinsGrpBySlotMap.end();
            ++slotItr, ++allPinsSlotItr)
        {
            onePinPerSlot =((*slotItr).second);
            utl_IPinML allPinsPerSlot(((*allPinsSlotItr).second));
            pinItr = onePinPerSlot.Begin();
            int const slot((*pinItr).GetBoardSlot());
            int const chan((*pinItr).GetBoardChannel());

            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
            PD::PDCalData &calData(PD::PDCalData::reference(instr->getInstrInfo()));

            Cosmos::BitMask useDefaultsSave(calData.useDefaults);
            calData.useDefaults = (0 << PD::PDCalData::PPMU_FV); // use DAC cal data but not default 

            status &= dcvUtil->connectHvDactoCalBus(onePinPerSlot, PDDcvUtil::HV_DAC_DISCONNECT);
            status &= dcvUtil->connectCalBusToBackplane(onePinPerSlot, PDDcvUtil::CAL_BUS_CONNECT);
            status &= dcvUtil->connectHvDactoCalBus(onePinPerSlot, PDDcvUtil::CONTINUITY_HV_DAC_CONNECT);

            PinML pins = UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid());
            VI.SetSource(pins, VI_SOURCE_LOAD_CONTINUITY);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
            hwc.usDelay().wait(); // status poller SWITCH_BUSY
            PDDcvUtil::ConnectCpswChsw(allPinsPerSlot, true);

            for (int testPointIdx = 0; testPointIdx < numTestPoints; ++testPointIdx) {
                double const testPoint(testPointLo + testPointIdx * testPointStep);
                double limitLo = testPoint + specLo;
                double limitHi = testPoint + specHi;
                char testPointStr[80];
                sprintf(testPointStr, "%4.4f V", testPoint);
                std::stringstream comment;
                comment << DCVAPI::DiagSupportAPI::GetExternalName()
                    << " @ " << (testPointStr);

                VI.ForceV(pins, testPoint, PD_VRANGE_20V);
                hwc.usDelay().wait(); // status poller DAC_BUSY
                viDelayManager->WaitForSystem(); // wait for settling delay queued by the idrivers
                MicroSecDelay::wait(settlingDelay * 1e6);

                double measValueSum(0.0);
                for (int measIdx = 0; measIdx < meterSamples; ++measIdx)
                    measValueSum += MeasureMeterVolt(testPoint);
                double measValue = measValueSum / meterSamples;

                status &= dlog->DLog(
                    /* testID   */ dlogIncrements[testPointIdx],
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ measValue,
                    /* expected */ testPoint,
                    /* loLim    */ limitLo,
                    /* hiLim    */ limitHi,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ comment.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
            }
            VI.ForceV(pins, 0.0, PD_VRANGE_20V); // force 0V on HV DAC
            VI.ForceV(pins, 0.0, PD_VRANGE_10V); // restore default vforce range
            PDDcvUtil::ConnectCpswChsw(allPinsPerSlot, false);
            VI.Disconnect(pins);
            hwc.usDelay().wait(); // status poller SWITCH_BUSY
            status &= dcvUtil->connectHvDactoCalBus(onePinPerSlot, PDDcvUtil::HV_DAC_DISCONNECT);
            status &= dcvUtil->connectCalBusToBackplane(onePinPerSlot, PDDcvUtil::CAL_BUS_DISCONNECT);

            calData.useDefaults = useDefaultsSave;
        }
        DisconnectMeter(firstSlot);
    }
    return status;
}

bool PD_AdcVrf::VrfAdc(const utl_IPinML& iPins)
{
    bool status (true);
    double tightSpec(0.0);
    double tightSpecLo(0.0);
    double tightSpecHi(0.0);
    double wideSpec(0.0);
    double wideSpecLo(0.0);
    double wideSpecHi(0.0);
    double leakSpec(0.0);
    double leakSpecLo(0.0);
    double leakSpecHi(0.0);
    double testPointLo(0.0);
    double testPointHi(0.0);
    double leakTestPointLo(0.0);
    double leakTestPointHi(0.0);
    double measDelay(10e-6);
    double settlingDelay(0.0);
    int numTestPoints(2);
    int leakNumTestPoints(2);
    int measSamples(1);
    bool isHighVoltage(false);
    bool isUserPath(false);

    DiagSupportLib::GetTaskLimits("TightAdcLimit", tightSpec, tightSpecLo, tightSpecHi, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("WideAdcLimit", wideSpec, wideSpecLo, wideSpecHi, 0.0, 0.0, 0.0);
    DiagSupportLib::GetCharParameter("MvTestPointLo", testPointLo);
    DiagSupportLib::GetCharParameter("MvTestPointHi", testPointHi);
    DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);
    DiagSupportLib::GetCharParameter("MeasSamples", measSamples);
    DiagSupportLib::GetCharParameter("MeasDelay", measDelay);
    DiagSupportLib::GetCharParameter("SettlingDelay", settlingDelay);
    DiagSupportLib::GetCharParameter("IsHighVoltage", isHighVoltage);
    DiagSupportLib::GetCharParameter("IsUserPath", isUserPath);

    if (isUserPath) {
        DiagSupportLib::GetTaskLimits("LeakageLimit", leakSpec, leakSpecLo, leakSpecHi, 0.0, 0.0, 0.0);
        DiagSupportLib::GetCharParameter("LeakageTestPointLo", leakTestPointLo);
        DiagSupportLib::GetCharParameter("LeakageTestPointHi", leakTestPointHi);
        DiagSupportLib::GetCharParameter("LeakageNumTestPoints", leakNumTestPoints);
    }

    double spec(wideSpec);
    double specLo(wideSpecLo);
    double specHi(wideSpecHi);
    Core::Resource systemDmm("SYSTEM_DMM");
    Core::Resource allDmm3458("DMM3458A");
    if (allDmm3458.any() && allDmm3458.fullyContains(systemDmm)) {
      spec = tightSpec;
      specLo = tightSpecLo;
      specHi = tightSpecHi;
    }

    PinGroupFilter filtOnePinPerSlot(iPins, PDDcvUtil::PD_MAX_PINS_PER_SLOT);
    utl_IPinML iPinPerSlot(filtOnePinPerSlot.PinMLGroup());

    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    double testPointStep((testPointHi - testPointLo) / (numTestPoints-1));
    std::vector<int> dlogIncrements;
    for (int testPointIdx = 0; testPointIdx < numTestPoints; ++testPointIdx) {
        dlogIncrements.push_back((testPointIdx+1) * 10);
    }

    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());

    SlotIPinMLMap slotPinGrpBySlotMap(filtOnePinPerSlot.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;
    utl_IPinML onePinPerSlot;
    std::map<int, Cosmos::BitMask> useDefaultsSave;
    for (slotItr = slotPinGrpBySlotMap.begin(); slotItr!= slotPinGrpBySlotMap.end(); ++slotItr ) {
        onePinPerSlot =((*slotItr).second); // this contains all the pins for this slot 
        int slot = onePinPerSlot.Begin()->GetBoardSlot();

        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        PD::PDCalData &calData(PD::PDCalData::reference(instr->getInstrInfo()));
        useDefaultsSave[slot] = calData.useDefaults; // save the previous default value
        // use cal data but not default
        calData.useDefaults = (0 << PD::PDCalData::PPMU_FV) | (0 << PD::PDCalData::PPMU_MV);
    }

    double const vrange(isHighVoltage ? PD_VRANGE_20V : PD_VRANGE_10V);

    int const maxLoops(isUserPath ? 2 : 1);
    for (int loopIdx = 0; loopIdx < maxLoops; ++ loopIdx) {

        if (loopIdx == 0) {
            VI.SetSource(pins, VI_SOURCE_LOAD_CONTINUITY);
        } else {
            VI.SetSource(pins, VI_SOURCE_LOAD_LEAKAGE);
            spec = leakSpec;
            specLo = leakSpecLo;
            specHi = leakSpecHi;
            testPointLo = leakTestPointLo;
            testPointHi = leakTestPointHi;
            numTestPoints = leakNumTestPoints;
            testPointStep = (testPointHi - testPointLo) / (numTestPoints-1);
        }
        VI.ForceV(pins, 0.0, vrange);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        hwc.usDelay().wait(); // status poller SWITCH_BUSY
        if (isHighVoltage && !isUserPath)
            PDDcvUtil::ConnectAdcVrf(iPins,  true);
        VI.SetMeasureSamples(pins, measSamples);
        VI.SetMeasureDelay(pins, measDelay);
        VI.SetMeasureVRange(pins, vrange);

        for (int testPointIdx = 0; testPointIdx < numTestPoints; ++testPointIdx) {
            double const testPoint(testPointLo + testPointIdx * testPointStep);
            FloatM1D utlSimM1D(pins.GetNumPins());
            FloatM1D Results;
            utlSimM1D = testPoint;
            double limitLo = testPoint + specLo;
            double limitHi = testPoint + specHi;
            if (isHighVoltage && isUserPath) {
                limitLo -= fabs(testPoint) * 0.001; // 0.1 % of the setting
                limitHi += fabs(testPoint) * 0.001; // 0.1 % of the setting
            }
            char testPointStr[80];
            sprintf(testPointStr, "%4.4f V", testPoint);
            std::stringstream comment;
            if (isUserPath) {
                if (loopIdx == 0)
                    comment << "Continuity ";
                else
                    comment << "Leakage ";
            }
            comment << DCVAPI::DiagSupportAPI::GetExternalName()
                << " @ " << (testPointStr);

            VI.ForceV(pins, testPoint, vrange);
            hwc.usDelay().wait(); // status poller DAC_BUSY
            viDelayManager->WaitForSystem(); // wait for settling delay queued by the idrivers
            MicroSecDelay::wait(settlingDelay * 1e6);

            VI.MeasureVAverage(pins, Results, utlSimM1D);

            status &= UnisonDlog::DLog(
                /* testID    */ dlogIncrements[testPointIdx],
                /* utl_IPinML*/ iPins,
                /* FloatS1D  */ Results[SITE_1],
                /* expected  */ testPoint,
                /* loLim     */ limitLo,
                /* hiLim     */ limitHi,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ comment.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);
        }
        VI.ForceV(pins, 0.0, vrange); // force 0V
        if (vrange > PD_VRANGE_10V)
            VI.ForceV(pins, 0.0, PD_VRANGE_10V); // restore default vforce range
        if (isHighVoltage && !isUserPath)
            PDDcvUtil::ConnectAdcVrf(iPins,  false);
        VI.SetSource(pins, VI_SOURCE_LOAD_CONTINUITY);
        VI.Disconnect(pins);
        hwc.usDelay().wait(); // status poller SWITCH_BUSY
        VI.SetMeasureVRange(pins, PD_VRANGE_10V);
    }

    for (slotItr = slotPinGrpBySlotMap.begin(); slotItr!= slotPinGrpBySlotMap.end(); ++slotItr ) {
        onePinPerSlot =((*slotItr).second); // this contains all the pins for this slot 
        int slot = onePinPerSlot.Begin()->GetBoardSlot();
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        PD::PDCalData &calData(PD::PDCalData::reference(instr->getInstrInfo()));
        calData.useDefaults = useDefaultsSave[slot];
    }
    return status;
}

bool PD_AdcErrorVrf::VrfAdcError(const utl_IPinML& iPins)
{
    bool status(true);
    double dacSpec(0.0);
    double dacSpecLo(0.0);
    double dacSpecHi(0.0);
    double adcSpec(0.0);
    double adcSpecLo(0.0);
    double adcSpecHi(0.0);
    double errSpec(0.0);
    double errSpecLo(0.0);
    double errSpecHi(0.0);
    double testPointLo(0.0);
    double testPointHi(0.0);
    int numTestPoints(5);
    double measDelay(10e-6);
    double settlingDelay(0.0);
    double meterResolution(1e-5);
    int measSamples(1);
    int meterSamples(1);
    bool isHighVoltage(false);

    DiagSupportLib::GetTaskLimits("DacLimit", dacSpec, dacSpecLo, dacSpecHi, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("AdcLimit", adcSpec, adcSpecLo, adcSpecHi, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("ErrLimit", errSpec, errSpecLo, errSpecHi, 0.0, 0.0, 0.0);
    DiagSupportLib::GetCharParameter("MvTestPointLo", testPointLo);
    DiagSupportLib::GetCharParameter("MvTestPointHi", testPointHi);
    DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);
    DiagSupportLib::GetCharParameter("MeasSamples", measSamples);
    DiagSupportLib::GetCharParameter("MeterSamples", meterSamples);
    DiagSupportLib::GetCharParameter("MeterResolution", meterResolution);
    DiagSupportLib::GetCharParameter("MeasDelay", measDelay);
    DiagSupportLib::GetCharParameter("SettlingDelay", settlingDelay);
    DiagSupportLib::GetCharParameter("IsHighVoltage", isHighVoltage);

    PDDcvUtil *dcvUtil(PDDcvUtil::getInstance());

    // filter one pin per slot
    PinGroupFilter filtOnePinPerSlot(iPins, PDDcvUtil::PD_MAX_PINS_PER_SLOT);
    SlotIPinMLMap slotPinGrpBySlotMap(filtOnePinPerSlot.SlotPinMLGroupMap());

    // filter all pins per slot
    PinGroupFilter filtPinsPerSlot(iPins, 1);
    SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());

    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    SlotIPinMLMap::iterator slotItr;
    // map <slot, status>
    std::map <int, bool> statusMap;

    double const testPointStep((testPointHi - testPointLo) / (numTestPoints-1));
    std::vector<int> dacDlogIncrements;
    for (int testPointIdx = 0; testPointIdx < numTestPoints; ++testPointIdx) {
        dacDlogIncrements.push_back(testPointIdx+1);
    }
    std::vector<int> adcDlogIncrements;
    for (int testPointIdx = 0; testPointIdx < numTestPoints; ++testPointIdx) {
        adcDlogIncrements.push_back((testPointIdx+101));
    }
    std::vector<int> errDlogIncrements;
    for (int testPointIdx = 0; testPointIdx < numTestPoints; ++testPointIdx) {
        errDlogIncrements.push_back((testPointIdx+1001));
    }
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());

    SetupMeter();
    ConfigMeterVolt(isHighVoltage ? PD_VRANGE_20V : PD_VRANGE_10V, meterResolution);

    VI.SetSource(pins, VI_SOURCE_LOAD_CONTINUITY);

    // force 0V and set the force range correctly before connect
    double const vrange(isHighVoltage ? PD_VRANGE_20V : PD_VRANGE_10V);
    VI.ForceV(pins, 0.0, vrange);
    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
    hwc.usDelay().wait(); // status poller SWITCH_BUSY
    VI.SetMeasureSamples(pins, measSamples);
    VI.SetMeasureDelay(pins, measDelay);
    VI.SetMeasureVRange(pins, vrange);

    // disconnect adc call for all pins
    PDDcvUtil::ConnectAdcCal(iPins, isHighVoltage, false);
    // disconnect cal bus for all pins
    dcvUtil->connectCalBusToBackplane(iPins, PDDcvUtil::CAL_BUS_DISCONNECT);

    // iterate per cage. S2S aligns the slots within a cage to each others.
    PinGroupFilter filtGrpBy1(iPins, 1 );
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
  
    CageIPinMLMap::iterator cageItr;
    int slotIdx = 0;
    for (cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++)
    {
        const utl_IPinML ThisCagePinML =((*cageItr).second); // this contains all the pins for this cage
        // filter all pins per slot
        PinGroupFilter filtPinsPerSlot(ThisCagePinML, 1);
        SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());

        int const firstSlot((*((*slotPinsGrpBySlotMap.begin()).second).Begin()).GetBoardSlot());
        ConnectMeter(firstSlot);

        // Iterate over slots
        for (slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); slotItr++, ++slotIdx)
        {
            utl_IPinML iPinsPerSlot =((*slotItr).second); // this contains all the pins for this slot 
            int slot = (*iPinsPerSlot.Begin()).GetBoardSlot();
            int firstChan = (*iPinsPerSlot.Begin()).GetBoardChannel();

            // connect cal bus for these pins per slot
            dcvUtil->connectCalBusToBackplane(iPinsPerSlot, PDDcvUtil::CAL_BUS_CONNECT);

            // connect adc call for these pins per slot
            PDDcvUtil::ConnectAdcCal(iPinsPerSlot, isHighVoltage, true);

            PinML pinsPerSlot = UTL_GetPinMLFromPgid(iPinsPerSlot.GetPgid());
            int const numPinsPerSlot(pinsPerSlot.GetNumPins());

            VI.SetSource(pinsPerSlot, VI_SOURCE_LOAD_CONTINUITY);
            VI.ForceV(pinsPerSlot, 0.0, vrange); // set the force range to 10V or 20V before connect
            hwc.usDelay().wait(); // status poller SWITCH_BUSY

            for (int testPointIdx = 0; testPointIdx < numTestPoints; ++testPointIdx)
            {
                double const testPoint(testPointLo + testPointIdx * testPointStep);
                double dacLimitLo = testPoint + dacSpecLo;
                double dacLimitHi = testPoint + dacSpecHi;
                double adcLimitLo = testPoint + adcSpecLo;
                double adcLimitHi = testPoint + adcSpecHi;
                double errLimitLo = testPoint + errSpecLo;
                double errLimitHi = testPoint + errSpecHi;
                char testPointStr[80];
                sprintf(testPointStr, "%4.4f V", testPoint);
                std::stringstream dacComment;
                dacComment << "DAC Measure"
                    << " @ " << (testPointStr);
                std::stringstream adcComment;
                adcComment << "ADC Measure"
                    << " @ " << (testPointStr);
                std::stringstream errComment;
                errComment << DCVAPI::DiagSupportAPI::GetExternalName()
                    << " @ " << (testPointStr);

                FloatM1D adcMeasM1D;
                FloatM1D utlSimM1D(numPinsPerSlot);
                utlSimM1D = testPoint + testPoint * 0.00002; // simulate 0.002 % off

                VI.ForceV(pinsPerSlot, testPoint, vrange);
                hwc.usDelay().wait(); // status poller DAC_BUSY
                viDelayManager->WaitForSystem(); // wait for settling delay queued by the idrivers
                MicroSecDelay::wait(settlingDelay * 1e6);

                double dacMeasSum(0.0);
                for (int measIdx = 0; measIdx < meterSamples; ++measIdx)
                    dacMeasSum += MeasureMeterVolt(testPoint);
                double dacMeas = dacMeasSum / meterSamples;

                if (TesterBusIf::isSimMode())
                    dacMeas = testPoint + testPoint * 0.00001; // simulate 0.001% off

                statusMap[slot] &= dlog->DLog(
                    /* testID   */ dacDlogIncrements[testPointIdx],
                    /* slot     */ slot,
                    /* chan     */ firstChan,
                    /* value    */ dacMeas,
                    /* expected */ testPoint,
                    /* loLim    */ dacLimitLo,
                    /* hiLim    */ dacLimitHi,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ dacComment.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);

                VI.MeasureVAverage(pinsPerSlot, adcMeasM1D, utlSimM1D);

                int measIdx(0);
                int pinIdx(0);
                for (utl_IPinMLIter pinItr = iPinsPerSlot.Begin(); !pinItr.End(); ++measIdx, ++pinItr, ++pinIdx) {
                    int const chan(pinItr->GetBoardChannel());
                    double adcMeas(adcMeasM1D[SITE_1][measIdx]);

                     statusMap[slot] &= dlog->DLog(
                        /* testID   */ adcDlogIncrements[testPointIdx],
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ adcMeas,
                        /* expected */ testPoint,
                        /* loLim    */ adcLimitLo,
                        /* hiLim    */ adcLimitHi,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ adcComment.str().c_str(),
                        /* numDigits*/ DCV::DlogDefaultPrecision,
                        /*          */ DCV::STDF_RATIO_LINEAR);

                     statusMap[slot] &= dlog->DLog(
                        /* testID   */ errDlogIncrements[testPointIdx],
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ testPoint + (adcMeas - dacMeas),
                        /* expected */ testPoint,
                        /* loLim    */ errLimitLo,
                        /* hiLim    */ errLimitHi,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ errComment.str().c_str(),
                        /* numDigits*/ DCV::DlogDefaultPrecision,
                        /*          */ DCV::STDF_RATIO_LINEAR);
                } // for (utl_IPinMLIter pinItr
            } // for (int testPointIdx = 0; testPointIdx

            VI.ForceV(pinsPerSlot, 0.0, vrange);
            VI.Disconnect(pinsPerSlot);
            hwc.usDelay().wait(); // status poller SWITCH_BUSY
            PDDcvUtil::ConnectAdcCal(iPinsPerSlot, isHighVoltage, false);
            dcvUtil->connectCalBusToBackplane(iPinsPerSlot, PDDcvUtil::CAL_BUS_DISCONNECT);
        } // for (slotItr = slotPinGrpBySlotMap.begin()

        DisconnectMeter(firstSlot);
    } // for (cageItr = cagePinGrpBy1Map

    VI.ForceV(pins, 0.0, PD_VRANGE_10V); // restore the default range
    VI.Disconnect(pins);
    hwc.usDelay().wait(); // status poller SWITCH_BUSY
    VI.SetMeasureVRange(pins, PD_VRANGE_10V);

    return status;
}

bool PD_LeakageContinuityDacVrf::VrfLeakageContinuityDac(const utl_IPinML& iPins, int numTestPoints)
{
    bool status (true);
    double specTp1(0.0);
    double specTp1Lo(0.0);
    double specTp1Hi(0.0);
    double specTp2(0.0);
    double specTp2Lo(0.0);
    double specTp2Hi(0.0);
    double specTp3(0.0);
    double specTp3Lo(0.0);
    double specTp3Hi(0.0);
    double testPoint1(0.0);
    double testPoint2(0.0);
    double testPoint3(0.0);
    double measDelay(10e-6);
    double settlingDelay(0.0);
    int measSamples(1);

    double const leakRes(499e3); // leakage resistor: 499 KOhms
    double const contRes(1e3);   // continuity resistor: 1 KOhm

    DiagSupportLib::GetTaskLimits("DacLimitTp1", specTp1, specTp1Lo, specTp1Hi, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("DacLimitTp2", specTp2, specTp2Lo, specTp2Hi, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("DacLimitTp3", specTp3, specTp3Lo, specTp3Hi, 0.0, 0.0, 0.0);
    DiagSupportLib::GetCharParameter("TestPoint1", testPoint1);
    DiagSupportLib::GetCharParameter("TestPoint2", testPoint2);
    DiagSupportLib::GetCharParameter("TestPoint3", testPoint3);
    DiagSupportLib::GetCharParameter("MeasSamples", measSamples);
    DiagSupportLib::GetCharParameter("MeasDelay", measDelay);
    DiagSupportLib::GetCharParameter("SettlingDelay", settlingDelay);

    std::vector<int> dlogIncrements;
    for (int tpIdx = 0; tpIdx < numTestPoints; ++tpIdx) {
        dlogIncrements.push_back((tpIdx+1) * 10);
    }
    std::vector<double> testPoints;
    testPoints.push_back(testPoint1);
    testPoints.push_back(testPoint2);
    std::vector<double> specs;
    specs.push_back(specTp1);
    specs.push_back(specTp2);
    std::vector<double> specsLo;
    specsLo.push_back(specTp1Lo);
    specsLo.push_back(specTp2Lo);
    std::vector<double> specsHi;
    specsHi.push_back(specTp1Hi);
    specsHi.push_back(specTp2Hi);
    std::vector<double> vranges;
    vranges.push_back(PD_VRANGE_10V);
    vranges.push_back(PD_VRANGE_10V);

    if (numTestPoints == 3) {
        testPoints.push_back(testPoint3);
        specs.push_back(specTp3);
        specsLo.push_back(specTp3Lo);
        specsHi.push_back(specTp3Hi);
        vranges.push_back(PD_VRANGE_20V);
    }

    PinGroupFilter filtOnePinPerSlot(iPins, PDDcvUtil::PD_MAX_PINS_PER_SLOT);
    utl_IPinML iPinPerSlot(filtOnePinPerSlot.PinMLGroup());
    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    SlotIPinMLMap slotPinGrpBySlotMap(filtOnePinPerSlot.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;
    utl_IPinML onePinPerSlot;
    std::map<int, Cosmos::BitMask> useDefaultsSave;
    for (slotItr = slotPinGrpBySlotMap.begin(); slotItr!= slotPinGrpBySlotMap.end(); ++slotItr ) {
        onePinPerSlot =((*slotItr).second); // this contains all the pins for this slot 
        int slot = onePinPerSlot.Begin()->GetBoardSlot();

        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        PD::PDCalData &calData(PD::PDCalData::reference(instr->getInstrInfo()));
        useDefaultsSave[slot] = calData.useDefaults; // save the previous default value
        // use cal data but not default
        calData.useDefaults = (0 << PD::PDCalData::PPMU_FV) | (0 << PD::PDCalData::PPMU_MV);
    }
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());

    // initialize
    VI.SetSource(pins, VI_SOURCE_LOAD_CONTINUITY);
    VI.ForceV(pins, 0.0, PD_VRANGE_10V);
    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
    hwc.usDelay().wait(); // status poller SWITCH_BUSY
    VI.SetMeasureSamples(pins, measSamples);
    VI.SetMeasureDelay(pins, measDelay);

    for (int tpIdx = 0; tpIdx < numTestPoints; ++tpIdx) {
        double const testPoint(testPoints[tpIdx]);
        double const spec(specs[tpIdx]);
        double const specLo(specsLo[tpIdx]);
        double const specHi(specsHi[tpIdx]);
        double const vrange(vranges[tpIdx]);
        
        FloatM1D utlSimM1D(pins.GetNumPins());
        FloatM1D meas1M1D;
        FloatM1D meas2M1D;
        utlSimM1D = testPoint;
        char testPointStr[80];
        sprintf(testPointStr, "%4.4f V", testPoint);
        std::stringstream comment;
        comment << DCVAPI::DiagSupportAPI::GetExternalName()
            << " @ " << (testPointStr);

        VI.SetSource(pins, VI_SOURCE_LOAD_LEAKAGE);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        hwc.usDelay().wait(); // status poller SWITCH_BUSY
        VI.SetMeasureVRange(pins, vrange);
        VI.ForceV(pins, testPoint, vrange);
        hwc.usDelay().wait(); // status poller DAC_BUSY
        viDelayManager->WaitForSystem(); // wait for settling delay queued by the idrivers
        MicroSecDelay::wait(settlingDelay * 1e6);

        VI.MeasureVAverage(pins, meas1M1D, utlSimM1D);

        VI.SetSource(pins, VI_SOURCE_LOAD_CONTINUITY);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        hwc.usDelay().wait(); // status poller SWITCH_BUSY
        VI.SetMeasureVRange(pins, vrange);
        VI.ForceV(pins, testPoint, vrange);
        hwc.usDelay().wait(); // status poller DAC_BUSY
        viDelayManager->WaitForSystem(); // wait for settling delay queued by the idrivers
        MicroSecDelay::wait(settlingDelay * 1e6);

        VI.MeasureVAverage(pins, meas2M1D, utlSimM1D);

        int measIdx(0);
        for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); ++measIdx, ++pinItr) {
            int const slot(pinItr->GetBoardSlot());
            int const chan(pinItr->GetBoardChannel());
            double const meas1(meas1M1D[SITE_1][measIdx]);
            double const meas2(meas2M1D[SITE_1][measIdx]);

            status &= dlog->DLog(
                /* testID   */ dlogIncrements[tpIdx],
                /* slot     */ slot,
                /* chan     */ chan,
                /* value    */ ((meas2 - meas1) / (leakRes - contRes)),
                /* expected */ spec,
                /* loLim    */ specLo,
                /* hiLim    */ specHi,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_AMP,
                /* comment  */ comment.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);

        } // for (utl_IPinMLIter pinItr
        VI.ForceV(pins, 0.0, vrange); // force 0V
    }
    VI.ForceV(pins, 0.0, PD_VRANGE_10V); // restore default vforce range
    VI.Disconnect(pins);
    hwc.usDelay().wait(); // status poller SWITCH_BUSY
    VI.SetMeasureVRange(pins, PD_VRANGE_10V);

    for (slotItr = slotPinGrpBySlotMap.begin(); slotItr!= slotPinGrpBySlotMap.end(); ++slotItr ) {
        onePinPerSlot =((*slotItr).second); // this contains all the pins for this slot 
        int slot = onePinPerSlot.Begin()->GetBoardSlot();
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        PD::PDCalData &calData(PD::PDCalData::reference(instr->getInstrInfo()));
        calData.useDefaults = useDefaultsSave[slot];
    }
    return status;
}

/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************
******************************************************************************
Execute method for the ADC measure called by SMC+ PD ADC measure Diag.
test points : -0.5V,2.75V 
1.Force voltage on cal bus through THCTL
2. Measure voltage on cal bus using DMM
3.Mesure voltage on Vrf Bus with ADC. 
4.Disconnect
	 testPoints	(-0.5 V, 2.75 V, 0.0 V
Use DiagUtil methods to acquire data from the 
ADC- All 7 ADC's per board and all boards are measured in parallel by the DiagUtil 

LTXC::DCVAPI::DiagStatus PD_ContinuityDacVrf::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/
LTXC::DCVAPI::DiagStatus PD_ContinuityDacVrf::Execute(const utl_IPinML& iPins)
{
	// Log test title
	dlog->useRegistry(PD_vrf_Registry);
	dlog->DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

	// call internal VrfContinuityDac method
	status = VrfContinuityDac(iPins);   // pass the full pin list
	
	return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

LTXC::DCVAPI::DiagStatus PD_LeakageDacVrf::Execute(const utl_IPinML& iPins)
{
	// Log test title
	dlog->useRegistry(PD_vrf_Registry);
	dlog->DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

	// call internal VrfLeakageDac method
	status = VrfLeakageDac(iPins);   // pass the full pin list
	
	return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

LTXC::DCVAPI::DiagStatus PD_HighVoltageDacVrf::Execute(const utl_IPinML& iPins)
{
	// Log test title
	dlog->useRegistry(PD_vrf_Registry);
	dlog->DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

	// call internal VrfHighVoltageDac method
	status = VrfHighVoltageDac(iPins);   // pass the full pin list
	
	return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

LTXC::DCVAPI::DiagStatus PD_AdcVrf::Execute(const utl_IPinML& iPins)
{
	// Log test title
	dlog->useRegistry(PD_vrf_Registry);
	dlog->DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

	// call internal VrfAdc method
	status = VrfAdc(iPins);   // pass the full pin list
	
	return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

LTXC::DCVAPI::DiagStatus PD_AdcErrorVrf::Execute(const utl_IPinML& iPins)
{
	// Log test title
	dlog->useRegistry(PD_vrf_Registry);
	dlog->DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

	// call internal VrfAdcError method
	status = VrfAdcError(iPins);   // pass the full pin list
	
	return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

LTXC::DCVAPI::DiagStatus PD_LeakageContinuityDacVrf::Execute(const utl_IPinML& iPins)
{
	// Log test title
	dlog->useRegistry(PD_vrf_Registry);
	dlog->DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

        UTL::PinML pd1Pins;
        UTL::PinML pd2Pins;
        PDDcvUtil::GetPinMLFromIPinMLForPdx(iPins, pd1Pins, pd2Pins);
        utl_IPinML pd1IPins = UTL_GetInternalPinML(pd1Pins);
        utl_IPinML pd2IPins = UTL_GetInternalPinML(pd2Pins);

	// call internal VrfLeakageContinuityDac method
        if (pd1IPins.GetNumPins())
	    status &= VrfLeakageContinuityDac(pd1IPins, 2);   // pass the full pin list for PD
        if (pd2IPins.GetNumPins())
            status &= VrfLeakageContinuityDac(pd2IPins, 3);   // pass the full pin list for PD2
	
	return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
