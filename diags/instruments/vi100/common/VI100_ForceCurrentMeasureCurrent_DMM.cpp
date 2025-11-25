/*************************************************************************\
* (c) Copyright 2021-2025, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_ForceCurrentMeasureCurrent_DMM.cpp
//
// Purpose:
// Force Current Measure Current calibration. 
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "dev/PinGroupFilter.h"
#include "VI100_ForceCurrentMeasureCurrent_DMM.h"
#include "config/phx_vi100/VI100Globals.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "testerbus/manager/InstrumentTable.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // for GenericDlog::
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"            // VI100 registers
#include "VI100_Cal_Vrf_TestID_Registry.h"                      // for VI100_ck_Registry
#include "../check/VI100_Check_TestID_Registry.h"
#include "../common/VI100_DiagUtil.h"
#include "dev/PinSupport.h"
#include "support_lib/vi100/config/vi100CalData.h"
#include <cfloat>                                               // DBL_MAX
#include "DcvPmu.h"
#include "DcvMeter.h"
#include <math.h>
#include <iomanip>
#include "cosmlib/numeric/EngValue.h"
#include "UnisonDiag.h"
#include "include/DCVBase.h"

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace std;
using namespace DCV;
using namespace DCVAPI;
using namespace LTXC::PHX_VI100::SEG1::VIC;

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_ForceCurrentMeasureCurrent_DMM::Execute(const utl_IPinML& iPins)
{
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    bool skipActSettle(false);
    DiagSupportLib::GetCharParameter("SkipActiveSettle", skipActSettle);
    
    struct fiStruct
    {
        double resistor;
        int iRangeIdx;
        int vRangeIdx;
        
        // Constructor
        fiStruct(
            double resistor,
            int iRangeIdx,
            int vRangeIdx) :
        resistor(resistor),
        iRangeIdx(iRangeIdx),
        vRangeIdx(vRangeIdx)
        {} 
    };
    
    std::vector<fiStruct> fiStructs = {
        // resistor   iRangeIdx vRangeIdx
        //---------- ---------- ---------
        {       1e6,         0,        0},
        {     100e3,         1,        0},
        {      10e3,         2,        0},
        {       1e3,         3,        0},
        {       100,         4,        0},
        {        10,         5,        0},
        {         1,         6,        0},
    };
    
    double const calPoints[7][2] = {
        { 450e-9, -450e-9 },
        { 4.5e-6, -4.5e-6 },
        {  45e-6,  -45e-6 },
        { 450e-6, -450e-6 },
        { 4.5e-3, -4.5e-3 },
        {  45e-3,  -45e-3 },
        { 450e-3, -450e-3 },
    };
    
    double const vrfPoints[7][2] = {
        { 500e-9, -500e-9 },
        { 5.0e-6, -5.0e-6 },
        {  50e-6,  -50e-6 },
        { 500e-6, -500e-6 },
        { 5.0e-3, -5.0e-3 },
        {  50e-3,  -50e-3 },
        { 500e-3, -500e-3 },
    };

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);
#if 1 // TODO: Is this really needed
    Core::Register &reg(hwc.getRegister());    
    int wData(0);
    for (Core::SegmentRsrcIter segItr(allPinsRsrc); !segItr.atEnd(); ++segItr) {
      reg.setResource(*segItr);
      wData = XADC_CSR_DBG_AMUX_WE | XADC_CSR_DBG_AMUX_EN | (4 << XADC_CSR_DBG_AMUX_OFFSET);
      reg.write(XADC_CSR, wData);
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
      if(skipActSettle)
        reg.write(ACT_SETTLE, ACT_SETTLE_VAL_WE);
#endif
    }
#endif
    
    bool testPassed = true;
    int dcvMode = 0;
    int samples = 0;
    double selectRange = 0.0;
    double selectBw = 80e3;
    int verbose = 0;
    double forceMultiplier = 0.0;
    bool doPlots(true);
    bool useStartMeasure(false);
    int nplc(10);
    int meterType(1);
    int calInterval(0);
    std::string limName;    
    
    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("SelectRange", selectRange);
    DiagSupportLib::GetCharParameter("SelectBw", selectBw);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("ForceMultiplier", forceMultiplier);
    if (dcvMode != DCV::checker) {
      DiagSupportLib::GetCharParameter("ParallelCapture", useStartMeasure);
      DiagSupportLib::GetCharParameter("DmmNPLC", nplc);
    }
    if (dcvMode == DCV::verify) {
      DiagSupportLib::GetCharParameter("PlotData", doPlots);
      DiagSupportLib::GetTaskParameter("MeterType", meterType, 1 /*default*/);
      DiagSupportLib::GetTaskParameter("CalInterval", calInterval, 0 /*default*/);
      std::string dmmType("");
      std::string calInt("");
      if (meterType == 3458)
        dmmType = "_3458";
      else if (meterType == 34401)
        dmmType = "_34401";
      if (calInterval == 0)
        calInt = "_6months";
      else if (calInterval == 1)
        calInt = "_30days";
      else if (calInterval == 2)
        calInt = "_24hr";
      limName = calInt + dmmType;
      //std::cout << "limName = " << limName << std::endl;      
    }

    if (dcvMode == DCV::checker)
      doPlots = false;
    
    if (dcvMode == DCV::checker)
        DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    else
        DCV::GenericDlog::useRegistry(VI100_cal_vrf_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    
    // Determine first and last VI100 slot, first and second cage presence, and
    // initialize all cal values to default.
    if (dcvMode == DCV::calibrate) {
        for (Core::SlotRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
            int const slot = sItr.getSlotId();
    
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
            if (instr) {
                VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
                Core::HWContext::ResourcePusher push(hwc, (*sItr));
                calData.dac.fi.writeDefaultsToHw(hwc);
                calData.adc.mi.writeDefaultsToHw(hwc);
            }
        }
    }
    
    //Initialize the VI100 and DMM
    VI.Initialize(viAPins);
    if (dcvMode == DCV::calibrate || dcvMode == DCV::verify) {
        g_dcv_meter->meter_reset();
        // Configure DMM MV mode
        if (nplc == 1)
          g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_1_V, DcvMeter::DCVM_SLOW_RATE, 1E-4);//fast (10 NPLC)
        else // nplc=10
          g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_1_V, DcvMeter::DCVM_NULL_RATE, 1E-6);//fast (10 NPLC)
        
        // Program DMM input resistance to 10 GOhms
        g_dcv_meter->SetInputResistance(10.0E+09);
    }
    VI.SetBandwidth(viAPins, selectBw);
    VI.SetMeasureSamples(viAPins, samples);
    VI.SetClampsV(viAPins, 0.7, -0.7);
    VI100_DcvUtil::SafeMode(viAPins);
    VI.Gate(viAPins, VI_GATE_OFF_LOZ);
    
    PinGroupFilter filtGrpBy1(viAiPins, 1 );
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());	
    CageIPinMLMap::iterator cageItr;
    int cageFlag = 0; //for checker
    int slotFlag = 0; //for checker
    for (cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++, cageFlag++) {
        int thisCage = (*cageItr).first;//use cage # to know what thctl to control
        const utl_IPinML thisCageiPinML = ((*cageItr).second);//this contains all the pins for this cage
        int thcSlotNum(FIRST_THCTL_SLOT);
        if (thisCage == 1)
          thcSlotNum = SECOND_THCTL_SLOT;
        
        PinGroupFilter filtGrpBy1(thisCageiPinML, 1);
        SlotIPinMLMap slotPinGrpBy1Map(filtGrpBy1.SlotPinMLGroupMap());
        
        for(SlotIPinMLMap::iterator slotItr = slotPinGrpBy1Map.begin(); slotItr!=slotPinGrpBy1Map.end(); slotItr++, slotFlag++) {
            utl_IPinML thisSlotiPinML = ((*slotItr).second);//contains all the pins for this slot
            int slotFromCage = (*slotItr).first;//first slot for this cage
            UTL::PinML viASegPins;
            utl_IPinML viAiSegPins;
            VI100_DcvUtil::getOnePinPerSegment(thisSlotiPinML, viASegPins, viAiSegPins);
        
            VI100_DcvUtil::SafeMode(viAPins);
            //VI100_DcvUtil::ConnectKelvinSwitches(thisSlotiPinML, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
            VI100_DcvUtil::ConnectKelvinSwitches(thisSlotiPinML, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);            
            if (dcvMode == DCV::calibrate || dcvMode == DCV::verify) {
              // Connect CalBusToBackplane switch, execute per slot
              VI100_DcvUtil::ConnectCalBusToBackplane(thisSlotiPinML, VI100_DcvUtil::HS | VI100_DcvUtil::LS, VI100_DcvUtil::CONNECT);
              
                // Connect DMM in MV mode
                g_dcv_meter->ConnectDVMVoltage(slotFromCage);
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N",  true);
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N",  true);
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_DHF", false);
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLF_DLF", false);
            }
            
            if(dcvMode == DCV::calibrate) {
                int slotStore(-1);
                int segStore(-1);
                utl_IPinML srciPinStore;
                int pinCount(0);
                
                Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotFromCage));
                VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
                
                for(utl_IPinMLIter pinItr = thisSlotiPinML.Begin(); !pinItr.End(); ++pinItr, ++pinCount) {
                    int slot = (*pinItr).GetBoardSlot();
                    int chan = (*pinItr).GetBoardChannel() + 1;
                    int segIdx = (chan - 1) / MAX_CHANNELS_PER_SEGMENT;
                    PinM srcPin = UTL_GetPinMFromPgid((*pinItr).GetPgid());
                    utl_IPinML srciPin(UTL_GetInternalPinML(srcPin));
                    VI100_DcvUtil::SafeMode(viAPins);
                    
                    // TODO: Oscillation timeout that is caused by the neg rail
                    // Need to set to -40V and then reset to autorails
                    VI.SetRailsV(srcPin, 1.5, -40.5);
                    Cosmos::MicroSecDelay::wait(3000);//3ms delay
                    VI.SetRailsV(srcPin, 1.5, -1.5);
                    VI.EnableAutomaticRails(srcPin);
                    
                    // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
                    VI.SetClampsI(srcPin, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                    VI.SetMeasureIRange(srcPin, VI100_DcvUtil::r500nA);
                    
                    if(segIdx != segStore || slot != slotStore) {
                        if(pinCount != 0)
                            VI100_DcvUtil::ConnectSegmentCalSwitches(srciPinStore, VI100_DcvUtil::SW_CAL_ALL, VI100_DcvUtil::DISCONNECT);
                        VI100_DcvUtil::ConnectSegmentCalSwitches(srciPin, VI100_DcvUtil::SW_HS_LS, VI100_DcvUtil::CONNECT);
                        srciPinStore = srciPin;
                    }

                    VI100_DcvUtil::ConnectChannelSwitches(srciPin, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
                    for(auto tp : fiStructs) {
                        if((selectRange != 0) && (VI100_DcvUtil::FIRanges[tp.iRangeIdx] != selectRange))
                            continue;
                        double meterMeasureV1(0.0);
                        double meterMeasureV2(0.0);
                        FloatM measureI1(0.0);
                        FloatM measureI2(0.0);
                        FloatM simM = (float) calPoints[tp.iRangeIdx][0];
                        VI100_DcvUtil::ConnectVI100CalResistor(srciPin, tp.resistor, VI100_DcvUtil::CONNECT);
                        VI100_DcvUtil::ConnectKelvinSwitches(srciPin, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
                        VI.SetMeasureSamples(srcPin, samples);
        
                        //Force I = +90% Range
                        VI.SetMeasureVRange(srcPin, 1.25);// work-around
                        VI.ForceI(srcPin, calPoints[tp.iRangeIdx][0], VI100_DcvUtil::FIRanges[tp.iRangeIdx]);
#if 0
                        for (Core::SegmentRsrcIter segItr(srciPin.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
                          reg.setResource(*segItr);
                          reg.write(SETTLE_CTL, SETTLE_CTL_CAPTURE_EN_WE | SETTLE_CTL_CAPTURE_EN);
                        }
                        VI.ClearMeasurements(srcPin);
#endif

                        VI.Gate(srcPin, VI_GATE_ON);
                        BoolM timedOut;
                        timedOut = VI.Wait(srcPin);

#if 0
                        if (timedOut == true){
                          DCV::GenericDlog::DLogFailMessage(0, 0, 0, "Timed Out in Wait()", "");
                        }
                        //GenericDlog::DLogPassMessage(0, 0, 0, "After Acvtive Settle Dump", "");
                        for (Core::SegmentRsrcIter segItr(srciPin.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
                          reg.setResource(*segItr);
                          reg.write(SETTLE_CTL, SETTLE_CTL_CAPTURE_EN_WE);
                        }
#endif

#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(3000);//3ms delay
#endif
                        if (useStartMeasure){
                          VI.ClearMeasurements(srcPin);
                          VI.StartMeasure(srcPin, VI_MEASURE_I, VI_MEASURE_AVERAGE, VI100_DcvUtil::FIRanges[tp.iRangeIdx], samples, UTL_VOID, 1);
                        }
                        else 
                          VI.MeasureIAverage(srcPin, measureI1, simM);

                        g_dcv_meter->make_meter_measurement(meterMeasureV1);

                        if (useStartMeasure)
                          VI.ReadMeasureAverage(srcPin, measureI1, simM);
                        
                        int measureDlogId(tp.iRangeIdx * 10000 + 10000);
                        double loLim(0.0);
                        double hiLim(0.0);
                        double expectValue(0.0);
                        std::stringstream measureDlogMsg;
                        measureDlogMsg << "Force " << std::setprecision(2) << Cosmos::AmperageValue(calPoints[tp.iRangeIdx][0]) << " DMM Measure Voltage " 
                                       << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) << " Range"; 
                        expectValue = calPoints[tp.iRangeIdx][0] * tp.resistor;
                        
                        double dummyVar(0.0);
                        double miTol(0);
                        double mvTol(0);
                        DiagSupportLib::GetTaskLimits("MiTolerance", dummyVar, dummyVar, miTol, 0.0, 0.0, 0.0);
                        DiagSupportLib::GetTaskLimits("MvTolerance", dummyVar, dummyVar, mvTol, 0.0, 0.0, 0.0);
                
                        double fiGainSpec(0);
                        double fiOffsetSpec(0);
                        double miGainSpec(0);
                        double miOffsetSpec(0);
                        stringstream fiGainLim, fiOffsetLim, miGainLim, miOffsetLim;
                        fiGainLim << "FiGainSpec";
                        fiOffsetLim << "FiOffsetSpec_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::FIRanges[tp.iRangeIdx]);
                        miGainLim << "MiGainSpec";
                        miOffsetLim << "MiOffsetSpec_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]);
                        DiagSupportLib::GetTaskLimits(fiGainLim.str().c_str(), fiGainSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);
                        DiagSupportLib::GetTaskLimits(fiOffsetLim.str().c_str(), fiOffsetSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);
                        DiagSupportLib::GetTaskLimits(miGainLim.str().c_str(), miGainSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);
                        DiagSupportLib::GetTaskLimits(miOffsetLim.str().c_str(), miOffsetSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);

                        loLim = expectValue - ((fabs(calPoints[tp.iRangeIdx][0]) * fiGainSpec + fiOffsetSpec) * tp.resistor);
                        hiLim = expectValue + ((fabs(calPoints[tp.iRangeIdx][0]) * fiGainSpec + fiOffsetSpec) * tp.resistor);
                        if(VI100_DcvUtil::isSim())
                            meterMeasureV1 = expectValue;
                        
                        testPassed &= GenericDlog::DLog(
                            /* testID   */ measureDlogId,
                            /* slot     */ slot,
                            /* chan     */ chan,
                            /* value    */ meterMeasureV1,
                            /* expected */ expectValue,
                            /* loLim    */ loLim,
                            /* hiLim    */ hiLim,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_VOLT,
                            /* comment  */ measureDlogMsg.str().c_str(),
                            /* numDigits*/ DCV::DlogDefaultPrecision,
                            /*          */ DCV::STDF_RATIO_LINEAR);
                        
                        if (verbose) {
                          //Measure V +90% Range
                          FloatM measureV1(0.0);                        
                          VI.MeasureVAverage(srcPin, measureV1, simM);
                          expectValue = calPoints[tp.iRangeIdx][0] * tp.resistor;
                          if(VI100_DcvUtil::isSim()) {
                            measureV1[SITE_1] = expectValue;
                          }
                          
                          double mvGainSpec(0);
                          double mvOffsetSpec(0);
                          stringstream mvGainLim, mvOffsetLim;
                          mvGainLim << "MvGainSpec";
                          mvOffsetLim << "MvOffsetSpec_1.25V";
                          DiagSupportLib::GetTaskLimits(mvGainLim.str().c_str(), mvGainSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);
                          DiagSupportLib::GetTaskLimits(mvOffsetLim.str().c_str(), mvOffsetSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);
                          loLim = expectValue - ((fabs(calPoints[tp.iRangeIdx][0]) * fiGainSpec + fiOffsetSpec) * tp.resistor) - (fabs(expectValue) * mvGainSpec + mvOffsetSpec);
                          hiLim = expectValue + ((fabs(calPoints[tp.iRangeIdx][0]) * fiGainSpec + fiOffsetSpec) * tp.resistor) - (fabs(expectValue) * mvGainSpec + mvOffsetSpec);

                          loLim = expectValue - (VI100_DcvUtil::MVRanges[tp.vRangeIdx] * mvTol);
                          hiLim = expectValue + (VI100_DcvUtil::MVRanges[tp.vRangeIdx] * mvTol);
                          measureDlogMsg.str("");
                          measureDlogMsg << "Force " << std::setprecision(2) << Cosmos::AmperageValue(calPoints[tp.iRangeIdx][0])
                            << " ADC Measure Voltage " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) << " Range";
                          int verboseDlog = measureDlogId + 1;
                          testPassed &= GenericDlog::DLog(
                              /* testID   */ verboseDlog,
                              /* slot     */ slot,
                              /* chan     */ chan,
                              /* value    */ measureV1[SITE_1],
                              /* expected */ expectValue,
                              /* loLim    */ loLim,
                              /* hiLim    */ hiLim,
                              /* scaling  */ DCV::DLOG_SCALE_AUTO,
                              /* units    */ DCV::DLOG_UNIT_VOLT,
                              /* comment  */ measureDlogMsg.str().c_str(),
                              /* numDigits*/ DCV::DlogDefaultPrecision,
                              /*          */ DCV::STDF_RATIO_LINEAR);
                        } // if verbose
                        
                        expectValue = calPoints[tp.iRangeIdx][0];
                        if(VI100_DcvUtil::isSim()) {
                            measureI1[SITE_1] = expectValue;
                        }
                         loLim = expectValue - (fabs(expectValue) * (miGainSpec+fiGainSpec) + (miOffsetSpec+fiOffsetSpec));
                         hiLim = expectValue + (fabs(expectValue) * (miGainSpec+fiGainSpec) + (miOffsetSpec+fiOffsetSpec));
                        measureDlogMsg.str("");
                        measureDlogMsg << "Force " << std::setprecision(2) << Cosmos::AmperageValue(calPoints[tp.iRangeIdx][0])
                        << " ADC Measure Current " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) << " Range";
                        measureDlogId += 10;
                        testPassed &= GenericDlog::DLog(
                            /* testID   */ measureDlogId,
                            /* slot     */ slot,
                            /* chan     */ chan,
                            /* value    */ measureI1[SITE_1],
                            /* expected */ expectValue,
                            /* loLim    */ loLim,
                            /* hiLim    */ hiLim,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_AMP,
                            /* comment  */ measureDlogMsg.str().c_str(),
                            /* numDigits*/ DCV::DlogDefaultPrecision,
                            /*          */ DCV::STDF_RATIO_LINEAR);
                        
                        //Force I = -90% Range
                        VI.ForceI(srcPin, calPoints[tp.iRangeIdx][1], VI100_DcvUtil::FIRanges[tp.iRangeIdx]);
                        //VI.Gate(srcPin, VI_GATE_ON);
#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(3000);//3ms delay
#endif
                        if (useStartMeasure){
                          VI.ClearMeasurements(srcPin);
                          VI.StartMeasure(srcPin, VI_MEASURE_I, VI_MEASURE_AVERAGE, VI100_DcvUtil::FIRanges[tp.iRangeIdx], samples, UTL_VOID, 1);
                        }
                        else 
                          VI.MeasureIAverage(srcPin, measureI2, simM);

                        g_dcv_meter->make_meter_measurement(meterMeasureV2);

                        if (useStartMeasure)
                          VI.ReadMeasureAverage(srcPin, measureI2, simM);

                        measureDlogMsg.str("");
                        measureDlogMsg << "Force " << std::setprecision(2) << Cosmos::AmperageValue(calPoints[tp.iRangeIdx][1]) << " DMM Measure Voltage " 
                                       << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) << " Range";
                        expectValue = calPoints[tp.iRangeIdx][1] * tp.resistor;
                        
                        loLim = expectValue - ((fabs(calPoints[tp.iRangeIdx][1]) * fiGainSpec + fiOffsetSpec) * tp.resistor);
                        hiLim = expectValue + ((fabs(calPoints[tp.iRangeIdx][1]) * fiGainSpec + fiOffsetSpec) * tp.resistor);
                        if(VI100_DcvUtil::isSim())
                            meterMeasureV2 = expectValue;
                            
                        measureDlogId += 10;
                        testPassed &= GenericDlog::DLog(
                            /* testID   */ measureDlogId,
                            /* slot     */ slot,
                            /* chan     */ chan,
                            /* value    */ meterMeasureV2,
                            /* expected */ expectValue,
                            /* loLim    */ loLim,
                            /* hiLim    */ hiLim,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_VOLT,
                            /* comment  */ measureDlogMsg.str().c_str(),
                            /* numDigits*/ DCV::DlogDefaultPrecision,
                            /*          */ DCV::STDF_RATIO_LINEAR);
                        
                        if (verbose) {
                          //Measure V -90% Range
                          FloatM measureV2(0.0);                        
                          VI.MeasureVAverage(srcPin, measureV2, simM);
                          expectValue = calPoints[tp.iRangeIdx][1] * tp.resistor;
                          if(VI100_DcvUtil::isSim()) {
                            measureV2[SITE_1] = expectValue;
                          }
                          double mvGainSpec(0);
                          double mvOffsetSpec(0);
                          stringstream mvGainLim, mvOffsetLim;
                          mvGainLim << "MvGainSpec";
                          mvOffsetLim << "MvOffsetSpec_1.25V";
                          DiagSupportLib::GetTaskLimits(mvGainLim.str().c_str(), mvGainSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);
                          DiagSupportLib::GetTaskLimits(mvOffsetLim.str().c_str(), mvOffsetSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);
                          loLim = expectValue - ((fabs(calPoints[tp.iRangeIdx][0]) * fiGainSpec + fiOffsetSpec) * tp.resistor) - (fabs(expectValue) * mvGainSpec + mvOffsetSpec);
                          hiLim = expectValue + ((fabs(calPoints[tp.iRangeIdx][0]) * fiGainSpec + fiOffsetSpec) * tp.resistor) - (fabs(expectValue) * mvGainSpec + mvOffsetSpec);

                          measureDlogMsg.str("");
                          measureDlogMsg << "Force " << std::setprecision(2) << Cosmos::AmperageValue(calPoints[tp.iRangeIdx][1])
                            << " ADC Measure Voltage " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) << " Range";
                          int verboseDlog = measureDlogId + 1;
                          testPassed &= GenericDlog::DLog(
                              /* testID   */ verboseDlog,
                              /* slot     */ slot,
                              /* chan     */ chan,
                              /* value    */ measureV2[SITE_1],
                              /* expected */ expectValue,
                              /* loLim    */ loLim,
                              /* hiLim    */ hiLim,
                              /* scaling  */ DCV::DLOG_SCALE_AUTO,
                              /* units    */ DCV::DLOG_UNIT_VOLT,
                              /* comment  */ measureDlogMsg.str().c_str(),
                              /* numDigits*/ DCV::DlogDefaultPrecision,
                              /*          */ DCV::STDF_RATIO_LINEAR);
                        }
                            
                        expectValue = calPoints[tp.iRangeIdx][1];
                        if(VI100_DcvUtil::isSim()) {
                            measureI2[SITE_1] = expectValue;
                        }
                        loLim = expectValue - (fabs(expectValue) * (miGainSpec+fiGainSpec) + (miOffsetSpec+fiOffsetSpec));
                        hiLim = expectValue + (fabs(expectValue) * (miGainSpec+fiGainSpec) + (miOffsetSpec+fiOffsetSpec));
                        measureDlogMsg.str("");
                        measureDlogMsg << "Force " << std::setprecision(2) << Cosmos::AmperageValue(calPoints[tp.iRangeIdx][1])
                        << " ADC Measure Current" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) << " Range";
                        measureDlogId += 10;
                        testPassed &= GenericDlog::DLog(
                            /* testID   */ measureDlogId,
                            /* slot     */ slot,
                            /* chan     */ chan,
                            /* value    */ measureI2[SITE_1],
                            /* expected */ expectValue,
                            /* loLim    */ loLim,
                            /* hiLim    */ hiLim,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_AMP,
                            /* comment  */ measureDlogMsg.str().c_str(),
                            /* numDigits*/ DCV::DlogDefaultPrecision,
                            /*          */ DCV::STDF_RATIO_LINEAR);

                        // For debug: Check FI=0 point
                        if (verbose) {
                          VI.ForceI(srcPin, 0, VI100_DcvUtil::FIRanges[tp.iRangeIdx]);
#ifdef DEBUG_DELAY
                          Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif
                          double realRes1 = calData.resistor.accessElement()[tp.iRangeIdx].getD(segIdx);
                          FloatM1D measureV3M1D(srciPin.GetNumPins());
                          FloatM1D measureI3M1D(srciPin.GetNumPins());
                          FloatM1D measureI3Calculation(srciPin.GetNumPins());                

                          double meterMeasureV3(0.0);
                          g_dcv_meter->make_meter_measurement(meterMeasureV3);

                          measureDlogMsg.str("");
                          measureDlogMsg << "Force " << std::setprecision(2) << Cosmos::AmperageValue(0) << " DMM Measure Voltage " 
                                       << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) << " Range";
                          expectValue = 0;

                          loLim = expectValue - ((0.0 * fiGainSpec + fiOffsetSpec) * tp.resistor);
                          hiLim = expectValue + ((0.0 * fiGainSpec + fiOffsetSpec) * tp.resistor);
                          if(VI100_DcvUtil::isSim())
                            meterMeasureV3 = expectValue;

                          int verboseDlog = measureDlogId + 1;
                          testPassed &= GenericDlog::DLog(
                              /* testID   */ verboseDlog,
                              /* slot     */ slot,
                              /* chan     */ chan,
                              /* value    */ meterMeasureV3,
                              /* expected */ expectValue,
                              /* loLim    */ loLim,
                              /* hiLim    */ hiLim,
                              /* scaling  */ DCV::DLOG_SCALE_AUTO,
                              /* units    */ DCV::DLOG_UNIT_VOLT,
                              /* comment  */ measureDlogMsg.str().c_str(),
                              /* numDigits*/ DCV::DlogDefaultPrecision,
                              /*          */ DCV::STDF_RATIO_LINEAR);

                          measureDlogMsg.str("");
                          measureDlogMsg << "Force " << std::setprecision(2) << Cosmos::AmperageValue(0) << " DMM/Res "
                                       << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) << " Range";
                          loLim = expectValue - (VI100_DcvUtil::MIRanges[tp.iRangeIdx] * miTol);
                          hiLim = expectValue + (VI100_DcvUtil::MIRanges[tp.iRangeIdx] * miTol);

                          double dmmMI = meterMeasureV3 / realRes1;

                          testPassed &= GenericDlog::DLog(
                              /* testID   */ verboseDlog+2,
                              /* slot     */ slot,
                              /* chan     */ chan,
                              /* value    */ dmmMI,
                              /* expected */ 0,
                              /* loLim    */ loLim,
                              /* hiLim    */ hiLim,
                              /* scaling  */ DCV::DLOG_SCALE_AUTO,
                              /* units    */ DCV::DLOG_UNIT_AMP,
                              /* comment  */ measureDlogMsg.str().c_str(),
                              /* numDigits*/ DCV::DlogDefaultPrecision,
                              /*          */ DCV::STDF_RATIO_LINEAR);

                          //Measure V, Measure I, Force current -90%
                          VI.MeasureVAverage(srcPin, measureV3M1D, simM);
                          VI.MeasureIAverage(srcPin, measureI3M1D, simM);
#if 1
                          measureDlogMsg.str("");
                          measureDlogMsg << "Force " << std::setprecision(1) << Cosmos::AmperageValue(0) << " ADC Measure Voltage " 
                            << VI100_DcvUtil::MVRanges[tp.vRangeIdx] << "V Range";
                          expectValue = 0 * tp.resistor;

                          double mvGainSpec(0);
                          double mvOffsetSpec(0);
                          stringstream mvGainLim, mvOffsetLim;
                          mvGainLim << "MvGainSpec";
                          mvOffsetLim << "MvOffsetSpec_1.25V";
                          DiagSupportLib::GetTaskLimits(mvGainLim.str().c_str(), mvGainSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);
                          DiagSupportLib::GetTaskLimits(mvOffsetLim.str().c_str(), mvOffsetSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);
                          loLim = expectValue - ((0 * fiGainSpec + fiOffsetSpec) * tp.resistor) + (fabs(expectValue) * mvGainSpec + mvOffsetSpec);
                          hiLim = expectValue + ((0 * fiGainSpec + fiOffsetSpec) * tp.resistor) + (fabs(expectValue) * mvGainSpec + mvOffsetSpec);

                          if(VI100_DcvUtil::isSim())
                            measureV3M1D = expectValue;

                          testPassed &= VI100_DcvUtil::DLog(
                              /* testID    */ verboseDlog+3,
                              /* utl_IPinML*/ srciPin,
                              /* FloatS1D  */ measureV3M1D[SITE_1],
                              /* expected  */ expectValue,
                              /* loLim     */ loLim,
                              /* hiLim     */ hiLim,
                              /* scaling   */ DCV::DLOG_SCALE_AUTO,
                              /* units     */ DCV::DLOG_UNIT_VOLT,
                              /* comment   */ measureDlogMsg.str().c_str(),
                              /* numDigits */ DCV::DlogDefaultPrecision,
                              /*           */ DCV::STDF_RATIO_LINEAR
                              );
#endif
                          //Measure I Dlog, Force current 0A
                          expectValue = 0.0;                
                          if(VI100_DcvUtil::isSim()) {
                            measureI3M1D[SITE_1] = expectValue;
                          }
                          
                          loLim = expectValue - ((0 * fiGainSpec + fiOffsetSpec) * tp.resistor) + (fabs(expectValue) * mvGainSpec + mvOffsetSpec);
                          hiLim = expectValue + ((0 * fiGainSpec + fiOffsetSpec) * tp.resistor) + (fabs(expectValue) * mvGainSpec + mvOffsetSpec);

                          measureDlogMsg.str("");
                          measureDlogMsg << "Force " << std::setprecision(1) << Cosmos::AmperageValue(0)
                            << " ADC Measure Current " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) << " Range";
                          pinCount = 0;
                          testPassed &= VI100_DcvUtil::DLog(
                              /* testID    */ verboseDlog+4,
                              /* utl_IPinML*/ srciPin,
                              /* FloatS1D  */ measureI3M1D[SITE_1],
                              /* expected  */ expectValue,
                              /* loLim     */ loLim,
                              /* hiLim     */ hiLim,
                              /* scaling   */ DCV::DLOG_SCALE_AUTO,
                              /* units     */ DCV::DLOG_UNIT_AMP,
                              /* comment   */ measureDlogMsg.str().c_str(),
                              /* numDigits */ DCV::DlogDefaultPrecision,
                              /*           */ DCV::STDF_RATIO_LINEAR
                              );
                        } // if verbose
                        
                        bool fiTestPassed = true;
                        bool miTestPassed = true;
                        double realRes = calData.resistor.accessElement()[tp.iRangeIdx].getD(segIdx);
                        if (verbose > 1) std::cout << "Resistor: " << realRes << std::endl;
                        double deltaIDmm = (meterMeasureV1 - meterMeasureV2) / realRes;
                        
                        double deltaIMI = (measureI1[SITE_1] - measureI2[SITE_1]);
                        double miGain = deltaIDmm/deltaIMI;
                        double miOffset = (meterMeasureV1 / realRes) - miGain * measureI1[SITE_1];
                        
                        expectValue = 0.0;
                        loLim = -miOffsetSpec;
                        hiLim = miOffsetSpec;
                        std::stringstream offsetDlogMsg;
                        offsetDlogMsg << "MI Offset " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) << " Range";
                        //MI Offset
                        int calDataDlogId = measureDlogId + 10;
                        miTestPassed &= GenericDlog::DLog(
                            /* testID   */ calDataDlogId,
                            /* slot     */ slot,
                            /* chan     */ chan,
                            /* value    */ miOffset,
                            /* expected */ expectValue,
                            /* loLim    */ loLim,
                            /* hiLim    */ hiLim,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_AMP,
                            /* comment  */ offsetDlogMsg.str().c_str(),
                            /* numDigits*/ DCV::DlogDefaultPrecision,
                            /*          */ DCV::STDF_RATIO_LINEAR);
                        
                        expectValue = 1.0;
                        loLim = expectValue - (expectValue * miGainSpec);
                        hiLim = expectValue + (expectValue * miGainSpec);
                        std::stringstream gainDlogMsg;
                        gainDlogMsg << "MI Gain " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) << " Range";
                        calDataDlogId += 10;
                        //MI Gain
                        miTestPassed &= GenericDlog::DLog(
                            /* testID   */ calDataDlogId,
                            /* slot     */ slot,
                            /* chan     */ chan,
                            /* value    */ miGain,
                            /* expected */ expectValue,
                            /* loLim    */ loLim,
                            /* hiLim    */ hiLim,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_GAIN,
                            /* comment  */ gainDlogMsg.str().c_str(),
                            /* numDigits*/ DCV::DlogDefaultPrecision,
                            /*          */ DCV::STDF_RATIO_LINEAR);
                        
                        double fiGain = (calPoints[tp.iRangeIdx][0] - calPoints[tp.iRangeIdx][1]) / deltaIDmm;
                        double fiOffset = calPoints[tp.iRangeIdx][0] - (meterMeasureV1/ realRes) * fiGain;
                        fiOffset = fiOffset * -1;

                        expectValue = 0.0;
                        loLim = -fiOffsetSpec;
                        hiLim = fiOffsetSpec;
                        
                        offsetDlogMsg.str("");
                        offsetDlogMsg << "FI Offset " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::FIRanges[tp.iRangeIdx]) << " Range";
                        gainDlogMsg.str("");
                        gainDlogMsg << "FI Gain " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::FIRanges[tp.iRangeIdx]) << " Range";
                        calDataDlogId += 10;

                        //FI Offset
                        fiTestPassed &= GenericDlog::DLog(
                            /* testID   */ calDataDlogId,
                            /* slot     */ slot,
                            /* chan     */ chan,
                            /* value    */ fiOffset,
                            /* expected */ expectValue,
                            /* loLim    */ loLim,
                            /* hiLim    */ hiLim,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_AMP,
                            /* comment  */ offsetDlogMsg.str().c_str(),
                            /* numDigits*/ DCV::DlogDefaultPrecision,
                            /*          */ DCV::STDF_RATIO_LINEAR);
                        
                        expectValue = 1.0;
                        loLim = expectValue - (expectValue * fiGainSpec);
                        hiLim = expectValue + (expectValue * fiGainSpec);
                        calDataDlogId += 10;
                        
                        //FI Gain
                        fiTestPassed &= GenericDlog::DLog(
                            /* testID   */ calDataDlogId,
                            /* slot     */ slot,
                            /* chan     */ chan,
                            /* value    */ fiGain,
                            /* expected */ expectValue,
                            /* loLim    */ loLim,
                            /* hiLim    */ hiLim,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_GAIN,
                            /* comment  */ gainDlogMsg.str().c_str(),
                            /* numDigits*/ DCV::DlogDefaultPrecision,
                            /*          */ DCV::STDF_RATIO_LINEAR);
        
                        std::vector<double> coeffs1D;
                        coeffs1D.clear();
                        coeffs1D.push_back((fiOffset));
                        coeffs1D.push_back((fiGain));
                        coeffs1D.push_back((0));//C2
                        coeffs1D.push_back((0));//C3
                        
                        Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false);
                        //write gain and offset into register     
                        if(fiTestPassed)
                            calData.dac.fi.accessElement()[tp.iRangeIdx][chan-1].setDArray(coeffs);
                        
                        coeffs1D.clear();
                        coeffs1D.push_back((miOffset));
                        coeffs1D.push_back((miGain));
                        coeffs1D.push_back((0));//C2
                        coeffs1D.push_back((0));//C3
                        
                        if(miTestPassed)
                            calData.adc.mi.accessElement()[tp.iRangeIdx][chan-1].setDArray(coeffs);
                        coeffs1D.clear();

                        // Clean-up
                        VI.SetClampsI(srcPin, 500e-9, -500e-9);
                        // Need to change the FI Range in FI Mode
                        VI.ForceI(srcPin, 0.0, VI100_DcvUtil::FIRanges[tp.iRangeIdx]);
                        Cosmos::MicroSecDelay::wait(3000);
                        VI.ForceI(srcPin, 0.0, 500e-9);
                        VI.ForceV(srcPin, 0);
                        VI.Gate(srcPin, VI_GATE_OFF_LOZ);
                        //VI100_DcvUtil::SafeMode(viAPins);
                        VI100_DcvUtil::ConnectKelvinSwitches(srciPin, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
                        VI100_DcvUtil::ConnectVI100CalResistor(srciPin, tp.resistor, VI100_DcvUtil::DISCONNECT);
                        testPassed &= (fiTestPassed & miTestPassed);
                        
                        if(verbose > 1) {
                            double miOffset = calData.adc.mi.accessElement()[tp.iRangeIdx][chan-1].getD(0);
                            std::cout << "Positive side DMM:" << std::setw(7) << meterMeasureV1 << "V" << std::endl;
                            std::cout << "Negative side DMM:" << std::setw(7) << meterMeasureV2 << "V" << std::endl;
                            std::cout << "Real Resistor:" << Cosmos::RealValue(realRes) << " Ohm" << std::endl;
                            std::cout << "Range:" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) 
                            << " Offset:" << miOffset << std::endl;
                            std::cout << "Positive side MI:" << std::setw(10) << Cosmos::AmperageValue(measureI1[SITE_1]) << " DMM/Res = " 
                            << std::setw(10) << Cosmos::AmperageValue(meterMeasureV1/realRes) << std::endl;
                            std::cout << "MI offset - DMM/Res = " << Cosmos::AmperageValue(measureI1[SITE_1] - meterMeasureV1/realRes) << std::endl;
                            std::cout << "Negative side MI:" << std::setw(10) << Cosmos::AmperageValue(measureI2[SITE_1]) << " DMM/Res = " 
                            << std::setw(10) << Cosmos::AmperageValue(meterMeasureV2/realRes) << std::endl;
                            std::cout << "MI offset - DMM/Res = " << Cosmos::AmperageValue(measureI2[SITE_1] - meterMeasureV2/realRes) << std::endl;
                        }
                    }
                    if((thisSlotiPinML.GetNumPins() - 1) == pinCount)
                        VI100_DcvUtil::ConnectSegmentCalSwitches(srciPin, VI100_DcvUtil::SW_CAL_ALL, VI100_DcvUtil::DISCONNECT);
                    // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
                    VI.SetClampsI(srcPin, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                    VI.SetMeasureIRange(srcPin, VI100_DcvUtil::r500nA);
                    VI100_DcvUtil::ConnectChannelSwitches(srciPin, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
                    segStore = segIdx;
                    slotStore = slot;
                }
            }
            if(dcvMode == DCV::verify || dcvMode == DCV::checker) {
                int numTestPoints(5);
                if(dcvMode == DCV::verify)
                    DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);// numTestPoints default is 5
                else
                    numTestPoints = 3; // checker should check min, 0, and max.
               
                int slotStore(-1);
                int segStore(-1);
                utl_IPinML srciPinStore;
                int pinCount(0);
                PinML thisSlotPinML = UTL_GetPinMLFromPgid(thisSlotiPinML.GetPgid());
                int numOfPins = thisSlotPinML.GetNumPins();                
                // Plot Arrays are laid out as such:
                // fiErrorPlot[Irange][Chan+3][FIVal]
                // First index of middle dimension is the X-Axis values i.e.  FI Vals
                // Second and Third index of middle dimension is the LoLim and HiLim respectively
                // Fourth index and above are the channel data
                FloatS3D fiErrorPlot(7, numOfPins+3, numTestPoints);                
                FloatS3D miErrorPlot(7, numOfPins+3, numTestPoints);                
                FloatS3D adcPlot(7, numOfPins+3, numTestPoints);                
                
                if(dcvMode == DCV::verify) {
                    for(utl_IPinMLIter pinItr = thisSlotiPinML.Begin(); !pinItr.End(); ++pinItr, ++pinCount) {
                        int slot = (*pinItr).GetBoardSlot();
                        int chan = (*pinItr).GetBoardChannel() + 1;
                        int segIdx = (chan - 1) / MAX_CHANNELS_PER_SEGMENT;
                        PinM srcPin = UTL_GetPinMFromPgid((*pinItr).GetPgid());
                        utl_IPinML srciPin(UTL_GetInternalPinML(srcPin));
                        
                        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
                        VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
            
                        VI100_DcvUtil::SafeMode(srciPin);

                        // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
                        VI.SetClampsI(srcPin, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                        VI.SetMeasureIRange(srcPin, VI100_DcvUtil::r500nA);

                        if(segIdx != segStore || slot != slotStore) {
                            if(pinCount != 0)
                                VI100_DcvUtil::ConnectSegmentCalSwitches(srciPinStore, VI100_DcvUtil::SW_CAL_ALL, VI100_DcvUtil::DISCONNECT);
                            VI100_DcvUtil::ConnectSegmentCalSwitches(srciPin, VI100_DcvUtil::SW_HS_LS, VI100_DcvUtil::CONNECT);
                            srciPinStore = srciPin;
                        }
                        VI100_DcvUtil::ConnectChannelSwitches(srciPin, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
                        
                        for(auto tp : fiStructs) {
                            if((selectRange != 0) && (VI100_DcvUtil::FIRanges[tp.iRangeIdx] != selectRange))
                                continue;
                            double meterMeasureV(0.0);
                            double realRes(0.0);
                            double fiError(0.0);
    
                            if(dcvMode == DCV::verify)
                                realRes = calData.resistor.accessElement()[tp.iRangeIdx].getD(segIdx);
                            else
                                realRes = tp.resistor;
                            //double cme(0.0);
                            FloatM measureI(0.0);
                            FloatM simM = (float) vrfPoints[tp.iRangeIdx][0];
                            if(dcvMode == DCV::checker)
                                simM = (float) vrfPoints[tp.iRangeIdx][0] * forceMultiplier;
                            VI100_DcvUtil::SafeMode(srciPin);
                            // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
                            VI.SetClampsI(srcPin, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                            VI.SetMeasureIRange(srcPin, VI100_DcvUtil::r500nA);
                            VI100_DcvUtil::ConnectVI100CalResistor(srciPin, tp.resistor, VI100_DcvUtil::CONNECT);
                            
                            VI.SetMeasureSamples(srcPin, samples);
                            for(int testpoint = 0; testpoint < numTestPoints; ++testpoint) {
                                double forceI = (vrfPoints[tp.iRangeIdx][0] - testpoint * ((vrfPoints[tp.iRangeIdx][0] - vrfPoints[tp.iRangeIdx][1]) / (numTestPoints - 1)));
                                if(dcvMode == DCV::checker)
                                    forceI = (vrfPoints[tp.iRangeIdx][0] - testpoint * ((vrfPoints[tp.iRangeIdx][0] - vrfPoints[tp.iRangeIdx][1]) / (numTestPoints - 1))) * forceMultiplier;
    
                                // Protect against rounding errors
                                if (forceI < -VI100_DcvUtil::FIRanges[tp.iRangeIdx]) {
                                  forceI = -VI100_DcvUtil::FIRanges[tp.iRangeIdx];
                                }
                                if (forceI > VI100_DcvUtil::FIRanges[tp.iRangeIdx]) {
                                  forceI = VI100_DcvUtil::FIRanges[tp.iRangeIdx];
                                }
                                
                                VI.ForceI(srcPin, forceI, VI100_DcvUtil::FIRanges[tp.iRangeIdx]);
                                VI.SetMeasureIRange(srcPin, VI100_DcvUtil::MIRanges[tp.iRangeIdx]);
                                VI.SetMeasureVRange(srcPin, 1.25);                            
                                VI.Gate(srcPin, VI_GATE_ON);
    #ifdef DEBUG_DELAY
        Cosmos::MicroSecDelay::wait(3000);//3ms delay
    #endif
                                if (useStartMeasure){
                                  VI.ClearMeasurements(srcPin);
                                  VI.StartMeasure(srcPin, VI_MEASURE_I, VI_MEASURE_AVERAGE, VI100_DcvUtil::FIRanges[tp.iRangeIdx], samples, UTL_VOID, 1);
                                }
                                else 
                                  VI.MeasureIAverage(srcPin, measureI, simM);
                                
                                if(dcvMode == DCV::verify)
                                  g_dcv_meter->make_meter_measurement(meterMeasureV);
    
                                if (useStartMeasure)
                                  VI.ReadMeasureAverage(srcPin, measureI, simM);
    
                                std::stringstream measureDlogMsg;
                                if (verbose) {
                                  double loLim(0);
                                  double hiLim(0);
                                  double expectValue(0);
                                  if (dcvMode == DCV::verify) {
                                    measureDlogMsg.str("");
                                    measureDlogMsg << "Force " << std::setprecision(2) << Cosmos::AmperageValue(forceI) << " DMM Measure Voltage " 
                                       << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) << " Range";
                                    expectValue = forceI * tp.resistor;
    
                                    loLim = expectValue - (VI100_DcvUtil::MVRanges[tp.vRangeIdx] * .1);
                                    hiLim = expectValue + (VI100_DcvUtil::MVRanges[tp.vRangeIdx] * .1);
                                    if(VI100_DcvUtil::isSim())
                                      meterMeasureV = expectValue;
    
                                    testPassed &= GenericDlog::DLog(
                                        /* testID   */ 999,
                                        /* slot     */ slot,
                                        /* chan     */ chan,
                                        /* value    */ meterMeasureV,
                                        /* expected */ expectValue,
                                        /* loLim    */ loLim,
                                        /* hiLim    */ hiLim,
                                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                        /* units    */ DCV::DLOG_UNIT_VOLT,
                                        /* comment  */ measureDlogMsg.str().c_str(),
                                        /* numDigits*/ DCV::DlogDefaultPrecision,
                                        /*          */ DCV::STDF_RATIO_LINEAR);
                                    measureDlogMsg.str("");    
                                  }
                                }
    
                                double actualValue = meterMeasureV / realRes;
                                fiError = forceI - actualValue;
                                
                                int measureDlogId(tp.iRangeIdx * 10000 + 10000 + testpoint * 100 + 100);
                                measureDlogMsg << "TP " << Cosmos::AmperageValue(forceI) << " DMM/Res " 
                                << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::FIRanges[tp.iRangeIdx]) << " Range";
                                
                                double dummyVar(0.0);
                                double fiOffsetSpec(0.0);
                                double fiGainSpec(0.0);
                                double miOffsetSpec(0.0);
                                double miGainSpec(0.0);
                                
                                stringstream limitName;
                                limitName << "FIGainSpec" << limName;
                                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fiGainSpec, 0.0, 0.0, 0.0);
                                limitName.str("");
                                limitName << "FIOffsetSpec_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::FIRanges[tp.iRangeIdx]) << limName;
                                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fiOffsetSpec, 0.0, 0.0, 0.0);
                                limitName.str("");
                                limitName << "MIGainSpec" << limName;
                                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miGainSpec, 0.0, 0.0, 0.0);
                                limitName.str("");
                                limitName << "MIOffsetSpec_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) << limName;
                                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miOffsetSpec, 0.0, 0.0, 0.0);
                                
                                double tpFIRangeExpect(forceI);
                                double tpFIRangeLoLim = forceI - ((fabs(forceI) * fiGainSpec + fiOffsetSpec));
                                double tpFIRangeHiLim = forceI + ((fabs(forceI) * fiGainSpec + fiOffsetSpec));
                                
                                double tpMIRangeExpect(forceI);
                                double tpMIRangeLoLim = forceI - (fabs(forceI) * (miGainSpec+fiGainSpec) + (miOffsetSpec+fiOffsetSpec));
                                double tpMIRangeHiLim = forceI + (fabs(forceI) * (miGainSpec+fiGainSpec) + (miOffsetSpec+fiOffsetSpec));
    
                                if (dcvMode == DCV::checker) {
                                  double miTol(0);
                                  DiagSupportLib::GetTaskLimits("MiTolerance", dummyVar, dummyVar, miTol, 0.0, 0.0, 0.0);
                                  tpMIRangeLoLim = tpMIRangeExpect - (VI100_DcvUtil::MIRanges[tp.iRangeIdx] * miTol);
                                  tpMIRangeHiLim = tpMIRangeExpect + (VI100_DcvUtil::MIRanges[tp.iRangeIdx] * miTol);
                                }
                                
                                double tpMIRangeAdjExpect(forceI);
                                double tpMIRangeAdjLoLim = forceI - ((fabs(forceI) * miGainSpec + miOffsetSpec));
                                double tpMIRangeAdjHiLim = forceI + ((fabs(forceI) * miGainSpec + miOffsetSpec));
                                
                                if (doPlots) {
                                  fiErrorPlot[tp.iRangeIdx][1][testpoint] = forceI - tpFIRangeLoLim;
                                  fiErrorPlot[tp.iRangeIdx][2][testpoint] = forceI - tpFIRangeHiLim;
                                  miErrorPlot[tp.iRangeIdx][1][testpoint] = - ((fabs(forceI) * miGainSpec + miOffsetSpec));
                                  miErrorPlot[tp.iRangeIdx][2][testpoint] = ((fabs(forceI) * miGainSpec + miOffsetSpec));
                                  adcPlot[tp.iRangeIdx][1][testpoint] = - (fabs(forceI) * (miGainSpec+fiGainSpec) + (miOffsetSpec+fiOffsetSpec));
                                  adcPlot[tp.iRangeIdx][2][testpoint] = (fabs(forceI) * (miGainSpec+fiGainSpec) + (miOffsetSpec+fiOffsetSpec));
                                }
    
                                if(dcvMode == DCV::verify) {
                                    if(VI100_DcvUtil::isSim())
                                        actualValue = tpFIRangeExpect;
                                    
                                    testPassed &= GenericDlog::DLog(
                                        /* testID   */ measureDlogId,
                                        /* slot     */ slot,
                                        /* chan     */ chan,
                                        /* value    */ actualValue,
                                        /* expected */ tpFIRangeExpect,
                                        /* loLim    */ tpFIRangeLoLim,
                                        /* hiLim    */ tpFIRangeHiLim,
                                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                        /* units    */ DCV::DLOG_UNIT_AMP,
                                        /* comment  */ measureDlogMsg.str().c_str(),
                                        /* numDigits*/ DCV::DlogDefaultPrecision,
                                        /*          */ DCV::STDF_RATIO_LINEAR);
                                }
                                
                                std::stringstream measureDlogMsgFV;
                                measureDlogMsgFV << "TP " << Cosmos::AmperageValue(forceI) << " FI " 
                                  << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::FIRanges[tp.iRangeIdx]) << " Range";
                                measureDlogMsg << " FI Error";                                        
    
                                if (verbose) {
                                  FloatM measureV(0.0);                            
                                  VI.MeasureVAverage(srcPin, measureV, simM);
                                  if(VI100_DcvUtil::isSim())
                                    measureV[SITE_1] = tpMIRangeExpect;
    
                                  measureDlogMsg.str("");
                                  measureDlogMsg << "TP " << Cosmos::AmperageValue(forceI)
                                    << " ADC MV " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) << " Range";
                                  measureDlogId += 10;
                                  testPassed &= GenericDlog::DLog(
                                      /* testID   */ measureDlogId,
                                      /* slot     */ slot,
                                      /* chan     */ chan,
                                      /* value    */ measureV[SITE_1],
                                      /* expected */ tpMIRangeExpect*tp.resistor,
                                      /* loLim    */ tpMIRangeLoLim*tp.resistor,
                                      /* hiLim    */ tpMIRangeHiLim*tp.resistor,
                                      /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                      /* units    */ DCV::DLOG_UNIT_VOLT,
                                      /* comment  */ measureDlogMsg.str().c_str(),
                                      /* numDigits*/ DCV::DlogDefaultPrecision,
                                      /*          */ DCV::STDF_RATIO_LINEAR);
                                }
    
                                if(VI100_DcvUtil::isSim())
                                    measureI[SITE_1] = tpMIRangeExpect;
                                    
                                measureDlogMsg.str("");
                                measureDlogMsg << "TP " << Cosmos::AmperageValue(forceI)
                                << " ADC MI " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) << " Range";
                                measureDlogId += 10;
                                testPassed &= GenericDlog::DLog(
                                    /* testID   */ measureDlogId,
                                    /* slot     */ slot,
                                    /* chan     */ chan,
                                    /* value    */ measureI[SITE_1],
                                    /* expected */ tpMIRangeExpect,
                                    /* loLim    */ tpMIRangeLoLim,
                                    /* hiLim    */ tpMIRangeHiLim,
                                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                    /* units    */ DCV::DLOG_UNIT_AMP,
                                    /* comment  */ measureDlogMsg.str().c_str(),
                                    /* numDigits*/ DCV::DlogDefaultPrecision,
                                    /*          */ DCV::STDF_RATIO_LINEAR);
                                
                                double tpMIRangeAdj = measureI[SITE_1] + fiError;                            
                                if(dcvMode == DCV::verify) {
                                    if(VI100_DcvUtil::isSim())
                                        tpMIRangeAdj = tpMIRangeAdjExpect;
                                        
                                    measureDlogMsg.str("");
                                    measureDlogMsg << "TP " << Cosmos::AmperageValue(forceI)
                                    << " ADC MI Error Adjusted (ADC + FI Error) " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) << " Range";
                                    measureDlogId += 10;
                                    testPassed &= GenericDlog::DLog(
                                        /* testID   */ measureDlogId,
                                        /* slot     */ slot,
                                        /* chan     */ chan,
                                        /* value    */ tpMIRangeAdj,
                                        /* expected */ tpMIRangeAdjExpect,
                                        /* loLim    */ tpMIRangeAdjLoLim,
                                        /* hiLim    */ tpMIRangeAdjHiLim,
                                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                        /* units    */ DCV::DLOG_UNIT_AMP,
                                        /* comment  */ measureDlogMsg.str().c_str(),
                                        /* numDigits*/ DCV::DlogDefaultPrecision,
                                        /*          */ DCV::STDF_RATIO_LINEAR);
                                }
    
                                VI.ForceI(srcPin, 0.0, VI100_DcvUtil::FIRanges[tp.iRangeIdx]);
                                if (doPlots) {
                                  fiErrorPlot[tp.iRangeIdx][pinCount+3][testpoint] = fiError;
                                  miErrorPlot[tp.iRangeIdx][pinCount+3][testpoint] = forceI - tpMIRangeAdj;
                                  adcPlot[tp.iRangeIdx][pinCount+3][testpoint] = forceI - measureI[SITE_1];
                                  if (pinCount == 0) {
                                    // Program X-Axis
                                    fiErrorPlot[tp.iRangeIdx][0][testpoint] = forceI;
                                    miErrorPlot[tp.iRangeIdx][0][testpoint] = forceI;
                                    adcPlot[tp.iRangeIdx][0][testpoint] = forceI;
                                  }
                                } // if doPlots
                            }
    
                            VI.SetClampsI(srcPin, 500e-9, -500e-9);
                            // Need to change the FI Range in FI Mode
                            VI.ForceI(srcPin, 0.0, 500e-9);
                            VI.ForceV(srcPin, 0);
                            Cosmos::MicroSecDelay::wait(3000);//3ms delay
                            VI.Gate(srcPin, VI_GATE_OFF_LOZ);
                            VI100_DcvUtil::ConnectVI100CalResistor(srciPin, tp.resistor, VI100_DcvUtil::DISCONNECT);
                        } // TP Loop

                        // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
                        VI.SetClampsI(srcPin, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                        VI.SetMeasureIRange(srcPin, VI100_DcvUtil::r500nA);

                        if((thisSlotiPinML.GetNumPins() - 1) == pinCount)
                            VI100_DcvUtil::ConnectSegmentCalSwitches(srciPin, VI100_DcvUtil::SW_CAL_ALL, VI100_DcvUtil::DISCONNECT);
                        VI100_DcvUtil::ConnectChannelSwitches(srciPin, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
                        segStore = segIdx;
                        slotStore = slot;
                    } // Pin Loop
                }
                else if(dcvMode == DCV::checker && cageFlag ==0 && slotFlag == 0) {
                    for(int pin = 0; pin < PHX_VI100::MAX_CHANNELS_PER_SEGMENT; ++pin) {
                        PinML srcPin;
                        utl_IPinML srciPin;
                        VI100_DcvUtil::GetOneSpecificPinPerSegment(viAiPins, srcPin, srciPin, pin);
                        if(srcPin.GetNumPins() == 0)
                            continue;
            
                        VI100_DcvUtil::SafeMode(srciPin);
                        // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
                        VI.SetClampsI(srcPin, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                        VI.SetMeasureIRange(srcPin, VI100_DcvUtil::r500nA);

                        VI100_DcvUtil::ConnectChannelSwitches(srciPin, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
                        
                        for(auto tp : fiStructs) {
                            if((selectRange != 0) && (VI100_DcvUtil::FIRanges[tp.iRangeIdx] != selectRange))
                                continue;
                            FloatM1D measureI(srciPin.GetNumPins());
                            FloatM simM = (float) vrfPoints[tp.iRangeIdx][0];
                            simM = (float) vrfPoints[tp.iRangeIdx][0] * forceMultiplier;
                            VI100_DcvUtil::SafeMode(srciPin);
                            // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
                            VI.SetClampsI(srcPin, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                            VI.SetMeasureIRange(srcPin, VI100_DcvUtil::r500nA);
                            VI100_DcvUtil::ConnectVI100CalResistor(srciPin, tp.resistor, VI100_DcvUtil::CONNECT);
                            VI.SetMeasureSamples(srcPin, samples);
                            for(int testpoint = 0; testpoint < numTestPoints; ++testpoint) {
                                double forceI = (vrfPoints[tp.iRangeIdx][0] - testpoint * ((vrfPoints[tp.iRangeIdx][0] - vrfPoints[tp.iRangeIdx][1]) / (numTestPoints - 1)));
                                forceI = (vrfPoints[tp.iRangeIdx][0] - testpoint * ((vrfPoints[tp.iRangeIdx][0] - vrfPoints[tp.iRangeIdx][1]) / (numTestPoints - 1))) * forceMultiplier;
    
                                // Protect against rounding errors
                                if (forceI < -VI100_DcvUtil::FIRanges[tp.iRangeIdx]) {
                                  forceI = -VI100_DcvUtil::FIRanges[tp.iRangeIdx];
                                }
                                if (forceI > VI100_DcvUtil::FIRanges[tp.iRangeIdx]) {
                                  forceI = VI100_DcvUtil::FIRanges[tp.iRangeIdx];
                                }
                                
                                VI.ForceI(srcPin, forceI, VI100_DcvUtil::FIRanges[tp.iRangeIdx]);
                                VI.SetMeasureIRange(srcPin, VI100_DcvUtil::MIRanges[tp.iRangeIdx]);
                                VI.SetMeasureVRange(srcPin, 1.25);                            
                                VI.Gate(srcPin, VI_GATE_ON);
#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(3000);//3ms delay
#endif
                                if (useStartMeasure){
                                  VI.ClearMeasurements(srcPin);
                                  VI.StartMeasure(srcPin, VI_MEASURE_I, VI_MEASURE_AVERAGE, VI100_DcvUtil::FIRanges[tp.iRangeIdx], samples, UTL_VOID, 1);
                                }
                                else 
                                  VI.MeasureIAverage(srcPin, measureI, simM);
    
                                if (useStartMeasure)
                                  VI.ReadMeasureAverage(srcPin, measureI, simM);
    
                                std::stringstream measureDlogMsg;
                                int measureDlogId(tp.iRangeIdx * 10000 + 10000 + testpoint * 100 + 100);
                                measureDlogMsg << "TP " << Cosmos::AmperageValue(forceI) << " DMM/Res " 
                                << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::FIRanges[tp.iRangeIdx]) << " Range";
                                
                                double dummyVar(0.0);
                                double fiOffsetSpec(0.0);
                                double fiGainSpec(0.0);
                                double miOffsetSpec(0.0);
                                double miGainSpec(0.0);
                                
                                stringstream limitName;
                                limitName << "FIGainSpec";
                                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fiGainSpec, 0.0, 0.0, 0.0);
                                limitName.str("");
                                limitName << "FIOffsetSpec_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::FIRanges[tp.iRangeIdx]);
                                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fiOffsetSpec, 0.0, 0.0, 0.0);
                                limitName.str("");
                                limitName << "MIGainSpec";
                                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miGainSpec, 0.0, 0.0, 0.0);
                                limitName.str("");
                                limitName << "MIOffsetSpec_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]);
                                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miOffsetSpec, 0.0, 0.0, 0.0);
                                
                                double tpMIRangeExpect(forceI);
                                double tpMIRangeLoLim = forceI - (fabs(forceI) * (miGainSpec+fiGainSpec) + (miOffsetSpec+fiOffsetSpec));
                                double tpMIRangeHiLim = forceI + (fabs(forceI) * (miGainSpec+fiGainSpec) + (miOffsetSpec+fiOffsetSpec));
    
                                double miTol(0);
                                DiagSupportLib::GetTaskLimits("MiTolerance", dummyVar, dummyVar, miTol, 0.0, 0.0, 0.0);
                                tpMIRangeLoLim = tpMIRangeExpect - (VI100_DcvUtil::MIRanges[tp.iRangeIdx] * miTol);
                                tpMIRangeHiLim = tpMIRangeExpect + (VI100_DcvUtil::MIRanges[tp.iRangeIdx] * miTol);
                                
                                std::stringstream measureDlogMsgFV;
                                measureDlogMsgFV << "TP " << Cosmos::AmperageValue(forceI) << " FI " 
                                  << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::FIRanges[tp.iRangeIdx]) << " Range";
                                measureDlogMsg << " FI Error";                                        
    
                                if (verbose) {
                                  FloatM1D measureV(srcPin.GetNumPins());                            
                                  VI.MeasureVAverage(srcPin, measureV, simM);
                                  if(VI100_DcvUtil::isSim())
                                    measureV[SITE_1] = tpMIRangeExpect*tp.resistor;
    
                                  measureDlogMsg.str("");
                                  measureDlogMsg << "TP " << Cosmos::AmperageValue(forceI)
                                    << " ADC MV " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) << " Range";
                                  measureDlogId += 10;
                                  testPassed &= VI100_DcvUtil::DLog(
                                      /* testID    */ measureDlogId,
                                      /* utl_IPinML*/ srciPin,
                                      /* FloatS1D  */ measureV[SITE_1],
                                      /* expected  */ tpMIRangeExpect*tp.resistor,
                                      /* loLim     */ tpMIRangeLoLim*tp.resistor,
                                      /* hiLim     */ tpMIRangeHiLim*tp.resistor,
                                      /* scaling   */ DCV::DLOG_SCALE_AUTO,
                                      /* units     */ DCV::DLOG_UNIT_VOLT,
                                      /* comment   */ measureDlogMsg.str().c_str(),
                                      /* numDigits */ DCV::DlogDefaultPrecision,
                                      /*           */ DCV::STDF_RATIO_LINEAR);
                                }
    
                                if(VI100_DcvUtil::isSim())
                                    measureI[SITE_1] = tpMIRangeExpect;
                                    
                                measureDlogMsg.str("");
                                measureDlogMsg << "TP " << Cosmos::AmperageValue(forceI)
                                << " ADC MI " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) << " Range";
                                measureDlogId += 10;
                                testPassed &= VI100_DcvUtil::DLog(
                                    /* testID    */ measureDlogId,
                                    /* utl_IPinML*/ srciPin,
                                    /* FloatS1D  */ measureI[SITE_1],
                                    /* expected  */ tpMIRangeExpect,
                                    /* loLim     */ tpMIRangeLoLim,
                                    /* hiLim     */ tpMIRangeHiLim,
                                    /* scaling   */ DCV::DLOG_SCALE_AUTO,
                                    /* units     */ DCV::DLOG_UNIT_AMP,
                                    /* comment   */ measureDlogMsg.str().c_str(),
                                    /* numDigits */ DCV::DlogDefaultPrecision,
                                    /*           */ DCV::STDF_RATIO_LINEAR);
                                
                                VI.ForceI(srcPin, 0.0, VI100_DcvUtil::FIRanges[tp.iRangeIdx]);
                            }
    
                            Cosmos::MicroSecDelay::wait(3000);//3ms delay
                            VI.SetClampsI(srcPin, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                            // Need to change the FI Range in FI Mode
                            VI.ForceI(srcPin, 0.0, VI100_DcvUtil::r500nA);
                            VI.ForceV(srcPin, 0);
                            VI.Gate(srcPin, VI_GATE_OFF_LOZ);
                            VI100_DcvUtil::ConnectVI100CalResistor(srciPin, tp.resistor, VI100_DcvUtil::DISCONNECT);

                        } // TP Loop
                        VI100_DcvUtil::ConnectChannelSwitches(srciPin, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
                    } // Pin Loop
                } // checker
                
                if (doPlots) {
                  const Core::Resource gRsrc(thisSlotiPinML.GetFilteredTesterBusResource());
                  int slot = gRsrc.getFirstResourceItem().getSlotId();                  
#if 0
                  // Get VI100 SN
                  Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
                  if (instr) {
                    if (verbose) std::cout << "VI100 Info: " << (*instr) << std::endl;
                  }
                  else {
                    std::cout << "Error: VI100 Not Found on slot " << slot 
                      << ". The correct SN will not be appended to the filenames" << std::endl;
                  }
#endif

                  for (int iRng(0); iRng < 7; ++iRng) {
                    if((selectRange != 0) && (VI100_DcvUtil::FIRanges[iRng] != selectRange))
                      continue;
                    
                    std::stringstream outFileName;
                    std::string chanNum;                
                    outFileName << "/tmp/" << "/FI_Error" << "_" << VI100_DcvUtil::FIRanges[iRng] << "A_Range";
                    StringS1D headers(numOfPins+3);
                    headers[0] = "FI (A)";
                    headers[1] = "LoLim";
                    headers[2] = "HiLim";
                    
                    int chanOffset(3);
                    for (Core::RsrcItemIter rItr(gRsrc); !rItr.atEnd(); ++rItr, ++chanOffset) {
                      int chan = (rItr.getInstrRelativeId() / NUM_RESOURCES_PER_CHANNEL) + 1;
                      chanNum = "Slot"+std::to_string(slot)+"_Ch"+std::to_string(chan);                    
                      headers[chanOffset] = chanNum.c_str();
                    }

                    // Plot FI Error
                    VI100_DcvUtil::WriteSVArray(fiErrorPlot[iRng], headers, outFileName.str(), "\t");                
                    std::string cmd = VI100_DcvUtil::composePlotCmd(fiErrorPlot[iRng], outFileName.str(), 0 /*lines*/, headers);
                    std::ostringstream buff;
                    buff << "FI Error " << VI100_DcvUtil::FIRanges[iRng] << "A Range";
                    VI100_DcvUtil::xyPlot(cmd.c_str(),
                        outFileName.str().c_str(),
                        "FI (A)",          // x-axis label
                        "FI - (DMM/Res)",               // y-axis label
                        buff.str().c_str(),  // title
                        false,            // logarithmic scale for X
                        false,           // logarithmic scale for Y
                        0,        // X-min
                        0,    // X-max
                        0,      // Y-min
                        0,      // Y-Max
                        "",             // Y2 label
                        false,          // noPersist
                        0,             // Y2-min
                        0,             // Y2-max
                        true,          //Autoscale X
                        true);         // Autoscale Y

                    // Plot MI Error
                    outFileName.str("");
                    outFileName << "/tmp/" << "/MI_Error" << "_" << VI100_DcvUtil::FIRanges[iRng] << "A_Range";
                    VI100_DcvUtil::WriteSVArray(miErrorPlot[iRng], headers, outFileName.str(), "\t");                
                    cmd.clear();
                    cmd = VI100_DcvUtil::composePlotCmd(miErrorPlot[iRng], outFileName.str(), 0 /*lines*/, headers);
                    buff.str("");                    
                    buff << "MI Error " << VI100_DcvUtil::FIRanges[iRng] << "A Range";
                    VI100_DcvUtil::xyPlot(cmd.c_str(),
                        outFileName.str().c_str(),
                        "FI (A)",          // x-axis label
                        "FI - ADC - FI Error",         // y-axis label
                        buff.str().c_str(),  // title
                        false,            // logarithmic scale for X
                        false,           // logarithmic scale for Y
                        0,        // X-min
                        0,    // X-max
                        0,      // Y-min
                        0,      // Y-Max
                        "",             // Y2 label
                        false,          // noPersist
                        0,             // Y2-min
                        0,             // Y2-max
                        true,          //Autoscale X
                        true);         // Autoscale Y

                    // Plot ADC Measurements
                    outFileName.str("");
                    outFileName << "/tmp/" << "/ADC" << "_" << VI100_DcvUtil::FIRanges[iRng] << "A_Range";
                    VI100_DcvUtil::WriteSVArray(adcPlot[iRng], headers, outFileName.str(), "\t");                
                    cmd.clear();
                    cmd = VI100_DcvUtil::composePlotCmd(adcPlot[iRng], outFileName.str(), 0 /*lines*/, headers);
                    buff.str("");                    
                    buff << "ADC MI " << VI100_DcvUtil::FIRanges[iRng] << "A Range";
                    VI100_DcvUtil::xyPlot(cmd.c_str(),
                        outFileName.str().c_str(),
                        "FI (A)",          // x-axis label
                        "FI - ADC",         // y-axis label
                        buff.str().c_str(),  // title
                        false,            // logarithmic scale for X
                        false,           // logarithmic scale for Y
                        0,        // X-min
                        0,    // X-max
                        0,      // Y-min
                        0,      // Y-Max
                        "",             // Y2 label
                        false,          // noPersist
                        0,             // Y2-min
                        0,             // Y2-max
                        true,          //Autoscale X
                        true);         // Autoscale Y
                  } // for iRng loop
                } // if doPlots
            } // if chk/ver

            // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
            VI.SetClampsI(viASegPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
            VI.SetMeasureIRange(viASegPins, VI100_DcvUtil::r500nA);
            // Connect CalBusToBackplane switch, execute per slot
            VI100_DcvUtil::ConnectCalBusToBackplane(thisSlotiPinML, VI100_DcvUtil::HS | VI100_DcvUtil::LS, VI100_DcvUtil::DISCONNECT);
            // Connect segment switch, execute per segment
            VI100_DcvUtil::ConnectSegmentCalSwitches(viAiSegPins, VI100_DcvUtil::SW_CAL_ALL, VI100_DcvUtil::DISCONNECT);
            // Connect channel switch, execute per segment
            VI100_DcvUtil::ConnectChannelSwitches(viAiSegPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
            if (dcvMode == DCV::calibrate || dcvMode == DCV::verify) {
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N",  false);
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N",  false);
                // Disconnect DMM
                g_dcv_meter->DisconnectDVM(slotFromCage);
            }
        }
    }
    if (dcvMode == DCV::calibrate){
        // Write calData to Hw
        for (Core::SlotRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
            int const slot = sItr.getSlotId();
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
            if (instr) {
                VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
                Core::HWContext::ResourcePusher push(hwc, (*sItr));
                calData.dac.fi.writeDataToHw(hwc);
                calData.adc.mi.writeDataToHw(hwc);
            }
        }
    }
#if 1 // TODO: Is this really needed
    for (Core::SegmentRsrcIter segItr(allPinsRsrc); !segItr.atEnd(); ++segItr) {
      reg.setResource(*segItr);
      wData = XADC_CSR_DBG_AMUX_WE;
      reg.write(XADC_CSR, wData);
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
      if(skipActSettle)
        reg.write(ACT_SETTLE, ACT_SETTLE_VAL_WE | (ACT_SETTLE_VAL_RESET << ACT_SETTLE_VAL_OFFSET));
#endif
    }
#endif
    VI.Initialize(viAPins);
    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_ForceCurrentMeasureCurrent_DMM::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;
  Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  for (Core::SegmentRsrcIter segItr(allPinsRsrc); !segItr.atEnd(); ++segItr) {
    reg.setResource(*segItr);
    unsigned wData = XADC_CSR_DBG_AMUX_WE;
    reg.write(XADC_CSR, wData);
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
    reg.write(ACT_SETTLE, ACT_SETTLE_VAL_WE | (ACT_SETTLE_VAL_RESET << ACT_SETTLE_VAL_OFFSET));
#endif
  }
}

// ---------------------------------------------------------------------------
