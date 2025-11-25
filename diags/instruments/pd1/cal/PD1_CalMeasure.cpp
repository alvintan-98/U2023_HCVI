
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
// Module: PD1_CalMeasure.h
//
// Purpose: 
//
// History:
//          10/28/2014 Anthony Thongkham  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////
#include <math.h>
#include "utl_PinML.h"               // for utl_IPinML
#include "config/phx_pd1/PD1CalData.h"
#include "libdiags/polyFitCal/polyFitCal.h"
#include "dev/PinGroupFilter.h"
#include "manager/ThreadInfo.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "PD1_CalMeasure.h"
#include "PD1_Cal_TestID_Registry.h"    // for PD_cal_Registry
#include "testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"  //MP1 register defs
#include "UTLDelayManager.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::PHX_PD1::SEG1;
using namespace LTXC::PHX_PD1::SEG1::PDIG;
using LTXC::Cosmos::MicroSecDelay;

int const COEFF_C0 = 0;
int const COEFF_C1 = 1;
int const COEFF_C2 = 2;
int const COEFF_C3 = 3;
int const CALFACTOR_OFFSET_INDEX(COEFF_C0);
int const CALFACTOR_GAIN_INDEX(COEFF_C1);

static UTL_DELAY_MANAGER*  viDelayManager = UTL_DELAY_MANAGER::GetDelayManager();

// Copy constructor
PinInfoStatusData::PinInfoStatusData(const PinInfoStatusData &from)
{
    slot = from.slot;
    chNum = from.chNum;
    meas1D = from.meas1D;
    expect1D = from.expect1D;
    isPass = from.isPass;
}

PinInfoStatusData& PinInfoStatusData::operator=(const PinInfoStatusData &rhs)
{
    if (this != &rhs) {
        slot = rhs.slot;
        chNum = rhs.chNum;
        meas1D = rhs.meas1D;
        expect1D = rhs.expect1D;
        isPass = rhs.isPass;
    }
    return *this;
}

bool PD_ContinuityDacCal::CalContinuityDac(const utl_IPinML& iPins)
{
    bool status(true);
    double spec(0.0);
    double specLo(0.0);
    double specHi(0.0);
    double testPointLo(0.0);
    double testPointHi(0.0);
    double meterResolution(1e-5);
    int numTestPoints(5);
    int meterSamples(1);

    DiagSupportLib::GetTaskLimits("WideDacLimit", spec, specLo, specHi, 0.0, 0.0, 0.0);
    DiagSupportLib::GetCharParameter("FvTestPointLo", testPointLo);
    DiagSupportLib::GetCharParameter("FvTestPointHi", testPointHi);
    DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);
    DiagSupportLib::GetCharParameter("MeterSamples", meterSamples);
    DiagSupportLib::GetCharParameter("MeterResolution", meterResolution);

    PDDcvUtil *dcvUtil(PDDcvUtil::getInstance());

    // get per slot PinML 
    PinGroupFilter filtPerSlot(iPins, PDDcvUtil::PD_MAX_PINS_PER_SLOT); // use pin filter to get one pin per slot for testing.
    utl_IPinML pinsOfAllSlots(filtPerSlot.PinMLGroup());

    utl_IPinMLIter pinItr;
    std::vector<PinInfoStatusData> pinInfoStatusData1D;// holds all pin data
    pinInfoStatusData1D.assign(pinsOfAllSlots.GetNumPins(), PinInfoStatusData());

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
  
    int dataIdx(0);
    CageIPinMLMap::iterator cageItr;
    for (cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++)
    {
        const utl_IPinML ThisCagePinML =((*cageItr).second); // this contains all the pins for this cage

        // get per slot PinML 
        PinGroupFilter filtOnePinPerSlot(ThisCagePinML, PDDcvUtil::PD_MAX_PINS_PER_SLOT); // use pin filter to get one pin per slot for testing.
        utl_IPinML pinGrpOnePinPerSlot(filtOnePinPerSlot.PinMLGroup());

        SlotIPinMLMap slotPinGrpBySlotMap(filtOnePinPerSlot.SlotPinMLGroupMap());
        SlotIPinMLMap::iterator slotItr;
        utl_IPinML onePinPerSlot;

        int const firstSlot((*((*slotPinGrpBySlotMap.begin()).second).Begin()).GetBoardSlot());
        ConnectMeter(firstSlot);

        // Iterate over slots
        // since only one pin per slot, the dataIdx is the same as the slotIdx
        for (slotItr = slotPinGrpBySlotMap.begin(); slotItr!= slotPinGrpBySlotMap.end(); slotItr++, ++dataIdx)
        {
            onePinPerSlot =((*slotItr).second); // this contains all the pins for this slot 
            pinItr = onePinPerSlot.Begin();
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel();

            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
            PD::PDCalData &calData(PD::PDCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));

            Cosmos::BitMask useDefaultsSave(calData.useDefaults);
            calData.useDefaults = (1 << PD::PDCalData::PPMU_FV);

            status &= dcvUtil->connectDactoCalBus(onePinPerSlot, PDDcvUtil::DAC_DISCONNECT);
            status &= dcvUtil->connectCalBusToBackplane(onePinPerSlot, PDDcvUtil::CAL_BUS_CONNECT);

            status &= dcvUtil->connectDactoCalBus(onePinPerSlot, PDDcvUtil::CONTINUITY_DAC_CONNECT);

            PinML pins = UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid());
            VI.SetSource(pins, VI_SOURCE_LOAD_CONTINUITY);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
            hwc.usDelay().wait(); // status poller SWITCH_BUSY

            for (int testPointIdx = 0; testPointIdx < numTestPoints; ++testPointIdx)
            {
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

                if (TesterBusIf::isSimMode())
                    measValue += measValue * 0.02; // simulate 2% off

                pinInfoStatusData1D[dataIdx].slot = slot;
                pinInfoStatusData1D[dataIdx].chNum = chan;
                pinInfoStatusData1D[dataIdx].expect1D.push_back(testPoint);
                pinInfoStatusData1D[dataIdx].meas1D.push_back(measValue);

                bool logStatus = dlog->DLog(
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
                if (!logStatus)
                    pinInfoStatusData1D[dataIdx].isPass = false;
                status &= logStatus;

            } // for (int testPointIdx

            VI.ForceV(pins, 0.0);
            VI.Disconnect(pins);
            hwc.usDelay().wait(); // status poller SWITCH_BUSY
            status &= dcvUtil->connectDactoCalBus(onePinPerSlot, PDDcvUtil::DAC_DISCONNECT);
            status &= dcvUtil->connectCalBusToBackplane(onePinPerSlot, PDDcvUtil::CAL_BUS_DISCONNECT);

            calData.useDefaults = useDefaultsSave;
        } // for (slotItr = slotPinGrpBySlotMap.begin

        DisconnectMeter(firstSlot);
    } // for (cageItr = cagePinGrpBy1Map

    // save the cal value
    std::vector<double> coeffs1D;
 
    //iterate through each pin stored in vector 
    for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it){
        if ((*it).isPass) { //if pin passed then calculate coefficients 
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((*it).slot));
            PD::PDCalData &calData(PD::PDCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
            //calculate 3rd order polynomial calfactors
            if( !CalculatePolyCoef((*it).expect1D, (*it).meas1D, coeffs1D) )
                return false;
            Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
            calData.ppmu.fv.accessElement()[PD::LOAD_CONTINUITY].setDArray(coeffs);
        }
    }
    return status;
}

bool PD_LeakageDacCal::CalLeakageDac(const utl_IPinML& iPins)
{
    bool status(true);
    double spec(0.0);
    double specLo(0.0);
    double specHi(0.0);
    double testPointLo(0.0);
    double testPointHi(0.0);
    double meterResolution(1e-5);
    int numTestPoints(5);
    int meterSamples(1);

    DiagSupportLib::GetTaskLimits("WideDacLimit", spec, specLo, specHi, 0.0, 0.0, 0.0);
    DiagSupportLib::GetCharParameter("FvTestPointLo", testPointLo);
    DiagSupportLib::GetCharParameter("FvTestPointHi", testPointHi);
    DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);
    DiagSupportLib::GetCharParameter("MeterSamples", meterSamples);
    DiagSupportLib::GetCharParameter("MeterResolution", meterResolution);

    PDDcvUtil *dcvUtil(PDDcvUtil::getInstance());

    // get per slot PinML 
    PinGroupFilter filtPerSlot(iPins, PDDcvUtil::PD_MAX_PINS_PER_SLOT); // use pin filter to get one pin per slot for testing.
    utl_IPinML pinsOfAllSlots(filtPerSlot.PinMLGroup());

    utl_IPinMLIter pinItr;
    std::vector<PinInfoStatusData> pinInfoStatusData1D;// holds all pin data
    pinInfoStatusData1D.assign(pinsOfAllSlots.GetNumPins(), PinInfoStatusData());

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
  
    int dataIdx(0);
    CageIPinMLMap::iterator cageItr;
    for (cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++)
    {
        const utl_IPinML ThisCagePinML =((*cageItr).second); // this contains all the pins for this cage

        // get per slot PinML 
        PinGroupFilter filtOnePinPerSlot(ThisCagePinML, PDDcvUtil::PD_MAX_PINS_PER_SLOT); // use pin filter to get one pin per slot for testing.
        utl_IPinML pinGrpOnePinPerSlot(filtOnePinPerSlot.PinMLGroup());

        SlotIPinMLMap slotPinGrpBySlotMap(filtOnePinPerSlot.SlotPinMLGroupMap());
        SlotIPinMLMap::iterator slotItr;
        utl_IPinML onePinPerSlot;

        int const firstSlot((*((*slotPinGrpBySlotMap.begin()).second).Begin()).GetBoardSlot());
        ConnectMeter(firstSlot);

        // Iterate over slots
        // since only one pin per slot, the dataIdx is the same as the slotIdx
        for (slotItr = slotPinGrpBySlotMap.begin(); slotItr!= slotPinGrpBySlotMap.end(); slotItr++, ++dataIdx)
        {
            onePinPerSlot =((*slotItr).second); // this contains all the pins for this slot 
            pinItr = onePinPerSlot.Begin();
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel();

            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
            PD::PDCalData &calData(PD::PDCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));

            Cosmos::BitMask useDefaultsSave(calData.useDefaults);

            calData.useDefaults = (1 << PD::PDCalData::PPMU_FV);

            status &= dcvUtil->connectDactoCalBus(onePinPerSlot, PDDcvUtil::DAC_DISCONNECT);
            status &= dcvUtil->connectCalBusToBackplane(onePinPerSlot, PDDcvUtil::CAL_BUS_CONNECT);

            status &= dcvUtil->connectDactoCalBus(onePinPerSlot, PDDcvUtil::LEAKAGE_DAC_CONNECT);

            PinML pins = UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid());
            VI.SetSource(pins, VI_SOURCE_LOAD_LEAKAGE);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
            hwc.usDelay().wait(); // status poller SWITCH_BUSY

            for (int testPointIdx = 0; testPointIdx < numTestPoints; ++testPointIdx)
            {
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

                if (TesterBusIf::isSimMode())
                    measValue += measValue * 0.02; // simulate 2% off

                pinInfoStatusData1D[dataIdx].slot = slot;
                pinInfoStatusData1D[dataIdx].chNum = chan;
                pinInfoStatusData1D[dataIdx].expect1D.push_back(testPoint);
                pinInfoStatusData1D[dataIdx].meas1D.push_back(measValue);

                bool logStatus = dlog->DLog(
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
                if (!logStatus)
                    pinInfoStatusData1D[dataIdx].isPass = false;
                status &= logStatus;
            } // for (int testPointIdx

            VI.ForceV(pins, 0.0);
            VI.Disconnect(pins);
            hwc.usDelay().wait(); // status poller SWITCH_BUSY
            status &= dcvUtil->connectDactoCalBus(onePinPerSlot, PDDcvUtil::DAC_DISCONNECT);
            status &= dcvUtil->connectCalBusToBackplane(onePinPerSlot, PDDcvUtil::CAL_BUS_DISCONNECT);

            calData.useDefaults = useDefaultsSave;
        } // for (slotItr = slotPinGrpBySlotMap.begin

        DisconnectMeter(firstSlot);
    } // for (cageItr = cagePinGrpBy1Map 

    // save the cal value
    std::vector<double> coeffs1D;
 
    //iterate through each pin stored in vector 
    for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it){
        if ((*it).isPass) { //if pin passed then calculate coefficients 
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((*it).slot));
            PD::PDCalData &calData(PD::PDCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
            //calculate 3rd order polynomial calfactors
            if( !CalculatePolyCoef((*it).expect1D, (*it).meas1D, coeffs1D) )
                return false;
            Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
            calData.ppmu.fv.accessElement()[PD::LOAD_LEAKAGE].setDArray(coeffs);
        }
    }
    return status;
}

bool PD_HighVoltageDacCal::CalHighVoltageDac(const utl_IPinML& iPins)
{
    bool status(true);
    double spec(0.0);
    double specLo(0.0);
    double specHi(0.0);
    double testPointLo(0.0);
    double testPointHi(0.0);
    double settlingDelay(0.0);
    double meterResolution(1e-5);
    int numTestPoints(0);
    int meterSamples(1);
    std::vector <double> testPoints;

    DiagSupportLib::GetTaskLimits("WideDacLimit", spec, specLo, specHi, 0.0, 0.0, 0.0);
    DiagSupportLib::GetCharParameter("FvTestPointLo", testPointLo);
    DiagSupportLib::GetCharParameter("FvTestPointHi", testPointHi);
    DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);
    DiagSupportLib::GetCharParameter("SettlingDelay", settlingDelay);
    DiagSupportLib::GetCharParameter("MeterSamples", meterSamples);
    DiagSupportLib::GetCharParameter("MeterResolution", meterResolution);

    PDDcvUtil *dcvUtil(PDDcvUtil::getInstance());

    // get per slot PinML 
    PinGroupFilter filtPerSlot(iPins, PDDcvUtil::PD_MAX_PINS_PER_SLOT); // use pin filter to get one pin per slot for testing.
    utl_IPinML pinsOfAllSlots(filtPerSlot.PinMLGroup());

    utl_IPinMLIter pinItr;
    std::vector<PinInfoStatusData> pinInfoStatusData1D;// holds all pin data
    pinInfoStatusData1D.assign(pinsOfAllSlots.GetNumPins(), PinInfoStatusData());

    double const testPointStep((testPointHi - testPointLo) / (numTestPoints-1));

    std::vector<int> dlogIncrements;
    for (int testPointIdx = 0; testPointIdx < numTestPoints; ++testPointIdx) {
        dlogIncrements.push_back((testPointIdx+1) * 10);
        testPoints.push_back(testPointLo + testPointIdx * testPointStep);
    }

    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());

    SetupMeter();
    ConfigMeterVolt(PD_VRANGE_20V, meterResolution);

    // iterate per cage. S2S aligns the slots within a cage to each others.
    PinGroupFilter filtGrpBy1(iPins, 1 );
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
  
    int dataIdx(0);
    CageIPinMLMap::iterator cageItr;
    for (cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++)
    {
        const utl_IPinML ThisCagePinML =((*cageItr).second); // this contains all the pins for this cage

        // get per slot PinML 
        PinGroupFilter filtOnePinPerSlot(ThisCagePinML, PDDcvUtil::PD_MAX_PINS_PER_SLOT); // use pin filter to get one pin per slot for testing.

        SlotIPinMLMap slotPinGrpBySlotMap(filtOnePinPerSlot.SlotPinMLGroupMap());
        SlotIPinMLMap::iterator slotItr;
        utl_IPinML onePinPerSlot;

        // get all pins per slot to be used to set the additional CPSW and CHSW switches
        PinGroupFilter filtPinsPerSlot(ThisCagePinML, 1);
        SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());

        int const firstSlot((*((*slotPinGrpBySlotMap.begin()).second).Begin()).GetBoardSlot());
        ConnectMeter(firstSlot);

        // Iterate over slots:
        // Need to use one pin per slot for the original setup and 
        // all pins per slot to set the CPSW and CHSW switches by calling ConnectCpswChsw
        SlotIPinMLMap::iterator allPinsSlotItr(slotPinsGrpBySlotMap.begin());
        for (slotItr = slotPinGrpBySlotMap.begin();
            slotItr != slotPinGrpBySlotMap.end() && allPinsSlotItr != slotPinsGrpBySlotMap.end();
            ++slotItr, ++allPinsSlotItr, ++dataIdx)
        {
            onePinPerSlot =((*slotItr).second);
            utl_IPinML allPinsPerSlot(((*allPinsSlotItr).second)); 
            pinItr = onePinPerSlot.Begin();
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel();

            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
            PD::PDCalData &calData(PD::PDCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));

            Cosmos::BitMask useDefaultsSave(calData.useDefaults);

            calData.useDefaults = (1 << PD::PDCalData::PPMU_FV);

            status &= dcvUtil->connectHvDactoCalBus(onePinPerSlot, PDDcvUtil::HV_DAC_DISCONNECT);
            status &= dcvUtil->connectCalBusToBackplane(onePinPerSlot, PDDcvUtil::CAL_BUS_CONNECT);
            status &= dcvUtil->connectHvDactoCalBus(onePinPerSlot, PDDcvUtil::CONTINUITY_HV_DAC_CONNECT);

            PinML pins = UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid());

            VI.SetSource(pins, VI_SOURCE_LOAD_CONTINUITY);
            VI.ForceV(pins, 0.0, PD_VRANGE_20V); // set the force range to 20V before connect
            VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
            hwc.usDelay().wait(); // status poller SWITCH_BUSY

            PDDcvUtil::ConnectCpswChsw(allPinsPerSlot, true);

            for (int testPointIdx = 0; testPointIdx < numTestPoints; ++testPointIdx)
            {
                double const testPoint(testPoints[testPointIdx]);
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

                if (TesterBusIf::isSimMode())
                    measValue = testPoint + testPoint * 0.02; // simulate 2% off

                pinInfoStatusData1D[dataIdx].slot = slot;
                pinInfoStatusData1D[dataIdx].chNum = chan;
                pinInfoStatusData1D[dataIdx].expect1D.push_back(testPoint);
                pinInfoStatusData1D[dataIdx].meas1D.push_back(measValue);

                bool logStatus = dlog->DLog(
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
                if (!logStatus)
                    pinInfoStatusData1D[dataIdx].isPass = false;
                status &= logStatus;
            } // for (int testPointIdx
            VI.ForceV(pins, 0.0, PD_VRANGE_20V);
            PDDcvUtil::ConnectCpswChsw(allPinsPerSlot, false);
            VI.Disconnect(pins);
            hwc.usDelay().wait(); // status poller SWITCH_BUSY
            status &= dcvUtil->connectHvDactoCalBus(onePinPerSlot, PDDcvUtil::HV_DAC_DISCONNECT);
            status &= dcvUtil->connectCalBusToBackplane(onePinPerSlot, PDDcvUtil::CAL_BUS_DISCONNECT);

            calData.useDefaults = useDefaultsSave;
        } // for (slotItr = slotPinGrpBySlotMap.begin

        DisconnectMeter(firstSlot);
    } // for (cageItr = cagePinGrpBy1Map

    // save the cal value
    std::vector<double> coeffs1D;
 
    //iterate through each pin stored in vector 
    for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it){
        if ((*it).isPass) { //if pin passed then calculate coefficients 
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((*it).slot));
            PD::PDCalData &calData(PD::PDCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
            //calculate 3rd order polynomial calfactors
            if( !CalculatePolyCoef((*it).expect1D, (*it).meas1D, coeffs1D) )
                return false;
            Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
            calData.ppmu.fvHv.accessElement()[PD::LOAD_CONTINUITY].setDArray(coeffs);
        }
    }

    return status;
}

bool PD_AdcCal::CalAdc(const utl_IPinML& iPins)
{
    bool status(true);
    double spec(0.0);
    double specLo(0.0);
    double specHi(0.0);
    double testPointLo(0.0);
    double testPointHi(0.0);
    int numTestPoints(5);
    double measDelay(10e-6);
    double settlingDelay(0.0);
    double meterResolution(1e-5);
    int measSamples(1);
    int meterSamples(1);
    bool isHighVoltage(false);

    DiagSupportLib::GetTaskLimits("WideAdcLimit", spec, specLo, specHi, 0.0, 0.0, 0.0);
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
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());

    // filter one pin per slot
    PinGroupFilter filtOnePinPerSlot(iPins, PDDcvUtil::PD_MAX_PINS_PER_SLOT);
    SlotIPinMLMap slotPinGrpBySlotMap(filtOnePinPerSlot.SlotPinMLGroupMap());

    // filter all pins per slot
    PinGroupFilter filtPinsPerSlot(iPins, 1);
    SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());

    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    SlotIPinMLMap::iterator slotItr;
    utl_IPinML iPinPerSlot;
    std::map<int, Cosmos::BitMask> useDefaultsSave;
    // map <slot, status>
    std::map <int, bool> statusMap;
    for (slotItr = slotPinGrpBySlotMap.begin(); slotItr!= slotPinGrpBySlotMap.end(); ++slotItr ) {
        iPinPerSlot =((*slotItr).second); // this contains all the pins for this slot 
        int slot = iPinPerSlot.Begin()->GetBoardSlot();
        statusMap[slot] = true; // initialize the status per slot
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        PD::PDCalData &calData(PD::PDCalData::reference(instr->getInstrInfo()));
        useDefaultsSave[slot] = calData.useDefaults; // save the previous default value
        calData.useDefaults = (1 << PD::PDCalData::PPMU_MV);
    }

    std::vector<PinInfoStatusData> pinInfoStatusData1D;// holds all pin data
    pinInfoStatusData1D.assign(iPins.GetNumPins(), PinInfoStatusData());
    double const testPointStep((testPointHi - testPointLo) / (numTestPoints-1));
    std::vector<int> dvmDlogIncrements;
    for (int testPointIdx = 0; testPointIdx < numTestPoints; ++testPointIdx) {
        dvmDlogIncrements.push_back(testPointIdx+1);
    }
    std::vector<int> adcDlogIncrements;
    for (int testPointIdx = 0; testPointIdx < numTestPoints; ++testPointIdx) {
        adcDlogIncrements.push_back((testPointIdx+1) * 20);
    }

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
                double limitLo = testPoint + specLo;
                double limitHi = testPoint + specHi;
                char testPointStr[80];
                sprintf(testPointStr, "%4.4f V", testPoint);
                std::stringstream dvmComment;
                dvmComment << "DVM Measure"
                    << " @ " << (testPointStr);
                std::stringstream adcComment;
                adcComment << DCVAPI::DiagSupportAPI::GetExternalName()
                    << " @ " << (testPointStr);

                FloatM1D adcMeasM1D;
                FloatM1D utlSimM1D(numPinsPerSlot);
                utlSimM1D = testPoint + testPoint * 0.01; // simulate 1 % off

                VI.ForceV(pinsPerSlot, testPoint, vrange);
                hwc.usDelay().wait(); // status poller DAC_BUSY
                viDelayManager->WaitForSystem(); // wait for settling delay queued by the idrivers
                MicroSecDelay::wait(settlingDelay * 1e6);

                double dvmMeasSum(0.0);
                for (int measIdx = 0; measIdx < meterSamples; ++measIdx)
                    dvmMeasSum += MeasureMeterVolt(testPoint);
                double dvmMeas = dvmMeasSum / meterSamples;

                if (TesterBusIf::isSimMode())
                    dvmMeas = testPoint + testPoint * 0.02; // simulate 2% off

                statusMap[slot] &= dlog->DLog(
                    /* testID   */ dvmDlogIncrements[testPointIdx],
                    /* slot     */ slot,
                    /* chan     */ firstChan,
                    /* value    */ dvmMeas,
                    /* expected */ testPoint,
                    /* loLim    */ limitLo,
                    /* hiLim    */ limitHi,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ dvmComment.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);

                VI.MeasureVAverage(pinsPerSlot, adcMeasM1D, utlSimM1D);

                int measIdx(0);
                int pinIdx(0);
                for (utl_IPinMLIter pinItr = iPinsPerSlot.Begin(); !pinItr.End(); ++measIdx, ++pinItr, ++pinIdx) {
                    int const chan(pinItr->GetBoardChannel());
                    double adcMeas(adcMeasM1D[SITE_1][measIdx]);
                    int const dataIdx(slotIdx * numPinsPerSlot + pinIdx);
                    pinInfoStatusData1D[dataIdx].slot = slot;
                    pinInfoStatusData1D[dataIdx].chNum = chan;
                    pinInfoStatusData1D[dataIdx].expect1D.push_back(dvmMeas);
                    pinInfoStatusData1D[dataIdx].meas1D.push_back(adcMeas);

                    bool logStatus = dlog->DLog(
                        /* testID   */ adcDlogIncrements[testPointIdx],
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ adcMeas, // + dvmShift,
                        /* expected */ testPoint,
                        /* loLim    */ limitLo,
                        /* hiLim    */ limitHi,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ adcComment.str().c_str(),
                        /* numDigits*/ DCV::DlogDefaultPrecision,
                        /*          */ DCV::STDF_RATIO_LINEAR);
                    if (!logStatus)
                        pinInfoStatusData1D[dataIdx].isPass = false;
                    statusMap[slot] &= logStatus;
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
    VI.SetMeasureVRange(pins, PD_VRANGE_10V);

    // save the cal value
    std::vector<double> coeffs1D;
    int const calRangeIdx(isHighVoltage ? PD::RANGEV_20V : PD::RANGEV_10V);
 
    //iterate through each pin stored in vector 
    for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it){
        if ((*it).isPass) { //if pin passed then calculate coefficients 
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((*it).slot));
            PD::PDCalData &calData(PD::PDCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
            //calculate 3rd order polynomial calfactors
            if( !CalculatePolyCoef((*it).expect1D, (*it).meas1D, coeffs1D) )
                return false;
            Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
            calData.ppmu.mv.accessElement()[calRangeIdx][(*it).chNum].setDArray(coeffs);
        }
    }

    for (slotItr = slotPinGrpBySlotMap.begin(); slotItr!= slotPinGrpBySlotMap.end(); ++slotItr ) {
        iPinPerSlot =((*slotItr).second); // this contains all the pins for this slot 
        int slot = iPinPerSlot.Begin()->GetBoardSlot();
        status &= statusMap[slot];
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
2.Measure voltage on cal bus using DMM
3.Mesure voltage on Cal Bus with ADC. 
4.Disconnect
	 testPoints	(-0.5 V, 2.75 V, 0.0 V
Use DiagUtil methods to acquire data from the 
ADC- All 7 ADC's per board and all boards are measured in parallel by the DiagUtil 

LTXC::DCVAPI::DiagStatus PD_ContinuityDacCal::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/
LTXC::DCVAPI::DiagStatus PD_ContinuityDacCal::Execute(const utl_IPinML& iPins)
{
	// Log test title
	dlog->useRegistry(PD_cal_Registry);
	dlog->DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

	// call internal CalContinuityDac method
	status = CalContinuityDac(iPins);   // pass the full pin list
	
	return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

LTXC::DCVAPI::DiagStatus PD_LeakageDacCal::Execute(const utl_IPinML& iPins)
{
	// Log test title
	dlog->useRegistry(PD_cal_Registry);
	dlog->DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

	// call internal CalLeakageDac method
	status = CalLeakageDac(iPins);   // pass the full pin list
	
	return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

LTXC::DCVAPI::DiagStatus PD_HighVoltageDacCal::Execute(const utl_IPinML& iPins)
{
	// Log test title
	dlog->useRegistry(PD_cal_Registry);
	dlog->DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

	// call internal CalHighVoltageDac method
	status = CalHighVoltageDac(iPins);   // pass the full pin list
	
	return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

LTXC::DCVAPI::DiagStatus PD_AdcCal::Execute(const utl_IPinML& iPins)
{
	// Log test title
	dlog->useRegistry(PD_cal_Registry);
	dlog->DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

	// call internal CalAdc method
	status = CalAdc(iPins);   // pass the full pin list
	
	return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

