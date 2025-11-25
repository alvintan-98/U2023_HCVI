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
// Module: VI100_ForceVoltageMeasureVoltage.cpp
//
// Purpose:
// Force Voltage Measure Voltage calibration. 
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "dev/PinGroupFilter.h"
#include "VI100_ForceVoltageMeasureVoltage.h"
#include "config/phx_vi100/VI100Globals.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "testerbus/manager/InstrumentTable.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // for GenericDlog::
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"            // VI100 registers
#include "VI100_Cal_Vrf_TestID_Registry.h"                      // for VI100_ck_Registry
#include "../check/VI100_Check_TestID_Registry.h"
#include "../common/VI100_DiagUtil.h"
#include "support_lib/vi100/config/vi100CalData.h"
#include "DcvMeter.h"
#include "UnisonDiag.h"
#include "include/DCVBase.h"
#include "cosmlib/numeric/EngValue.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"


using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace std;
using namespace DCV;
using namespace DCVAPI;
using namespace LTXC::PHX_VI100::SEG1::VIC;

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_ForceVoltageMeasureVoltage::Execute(const utl_IPinML& iPins)
{
    UTL::PinML viAPinsInit;
    utl_IPinML viAiPinsInit;
    
    double const calPoints[7][3] = {
        { 0.00, 1.125, -1.125 },
        { 0.00, 2.250, -2.250 },
        { 0.00, 4.500, -4.500 },
        { 0.00, 9.000, -9.000 },
        { 0.00, 22.50, -22.50 },
        { 0.00, 45.00, -40.50 },
        { 0.00, 90.00, -40.50 },
    };
//    double const vrfPoints[7][9] = {
//        { -1.250, -0.9375, -0.625, -0.3125, 0.0, 0.3125, 0.625, 0.9375, 1.250  },
//        { -2.500, -1.8750, -1.250, -0.6250, 0.0, 0.6250, 1.250, 1.8750, 2.500  },
//        { -5.000, -3.7500, -2.500, -1.2500, 0.0, 1.2500, 2.500, 3.7500, 5.000  },
//        { -10.00, -7.5000, -5.000, -2.5000, 0.0, 2.5000, 5.000, 7.5000, 10.00  },
//        { -25.00, -18.750, -12.50, -6.2500, 0.0, 6.2500, 12.50, 18.750, 25.00  },
//        { -45.00, -33.750, -22.50, -11.250, 0.0, 12.500, 25.00, 37.500, 50.00  },
//        { -45.00, -33.750, -22.50, -11.250, 0.0, 25.500, 50.00, 75.000, 100.0  },
//    };
    
    double const vrfPoints[7][5] = {
        { -1.250, -0.625, 0.0, 0.625, 1.250  },
        { -2.500, -1.250, 0.0, 1.250, 2.500  },
        { -5.000, -2.500, 0.0, 2.500, 5.000  },
        { -10.00, -5.000, 0.0, 5.000, 10.00  },
        { -25.00, -12.50, 0.0, 12.50, 25.00  },
        { -45.00, -22.50, 0.0, 25.00, 50.00  },
        { -45.00, -22.50, 0.0, 50.00, 100.0  },
    };
    
    VI100_DcvUtil::getAPins(iPins, viAPinsInit, viAiPinsInit);

    Core::Resource allPinsRsrc(viAiPinsInit.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);
#if 1 // TODO: Is this really needed
    int wData(0);
    for (Core::SegmentRsrcIter segItr(allPinsRsrc); !segItr.atEnd(); ++segItr) {
      reg.setResource(*segItr);
      wData = XADC_CSR_DBG_AMUX_WE | XADC_CSR_DBG_AMUX_EN | (4 << XADC_CSR_DBG_AMUX_OFFSET);
      reg.write(XADC_CSR, wData);
    }
#endif

    bool testPassed = true;
    int verbose = 0;
    int dcvMode = 0;
    int samples = 0;
    double selectRange = 0.0;
    double selectBWRange = 20000;
    int numTestPoints(5);    
    bool doPlots(false);    
    bool useStartMeasure(true);
    int nplc(10);
    int meterType(1);
    int calInterval(0);
    std::string limName;

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    DiagSupportLib::GetCharParameter("SelectRange", selectRange);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("SelectBWRange", selectBWRange);
    DiagSupportLib::GetCharParameter("ParallelCapture", useStartMeasure);
    DiagSupportLib::GetCharParameter("DmmNPLC", nplc);
    if (dcvMode == DCV::verify) {
      DiagSupportLib::GetCharParameter("PlotData", doPlots);
      DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);// numTestPoints default is 5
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
      DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    else
      DCV::GenericDlog::useRegistry(VI100_cal_vrf_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    if (dcvMode == DCV::checker)
      doPlots = false;

    // On the -04 boards, this will disconnect all 3 LS switches. 
    // On the -03 and older boards, there is a 3-8 mux where all connections
    // cannot be disconnected and the 0.5ohm gnd is left connected
    VI100_DcvUtil::ConnectVI100CalResistor(viAiPinsInit, 0.5, VI100_DcvUtil::DISCONNECT);
 
    // Determine first and last VI100 slot, first and second cage presence, and
    // initialize all cal values to default.
    if (dcvMode == DCV::calibrate) {
        for (Core::SlotRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
            int const slot = sItr.getSlotId();
            //std::cout << "Loading Defaults for Slot: " << std::dec << slot << std::endl;
    
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
            if (instr) {
                VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
                Core::HWContext::ResourcePusher push(hwc, (*sItr));
                calData.dac.fv.writeDefaultsToHw(hwc);
                calData.adc.mv.writeDefaultsToHw(hwc);
            }
        }
    }
    //Initialize the VI100 and DMM
    VI.Initialize(viAPinsInit);
    if (dcvMode != DCV::checker)
        g_dcv_meter->meter_reset();
        
    VI100_DcvUtil::SafeMode(viAiPinsInit);
    // Connect kelvin switch, execute per segment
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPinsInit, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);//all channel
    
    PinGroupFilter filtGrpBy1(viAiPinsInit, 1);
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());	
    CageIPinMLMap::iterator cageItr;
    for (cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
        int thisCage = (*cageItr).first;//use cage # to know what thctl to control
        const utl_IPinML viAiPins = ((*cageItr).second);//this contains all the pins for this cage
        UTL::PinML viAPins = UTL_GetPinMLFromPgid(viAiPins.GetPgid());
        int thcSlotNum(FIRST_THCTL_SLOT);
        if(thisCage == 1)
            thcSlotNum = SECOND_THCTL_SLOT;
        
        //std::cout << "viAPins: " << viAPins << " viAiPins: " << viAiPins << std::endl;
        // Bowtie plot arrays
        // Plot Arrays are laid out as such:
        // fvErrorPlot[Vrange][Chan+3][FVVal]
        // First index of middle dimension is the X-Axis values i.e.  FV Vals
        // Second and Third index of middle dimension is the LoLim and HiLim respectively
        // Fourth index and above are the channel data
        int numOfPins = viAPins.GetNumPins();                        
        FloatS3D fvErrorPlot(7, numOfPins+3, numTestPoints);                
        FloatS3D mvErrorPlot(7, numOfPins+3, numTestPoints);                
        FloatS3D adcPlot(7, numOfPins+3, numTestPoints);  

        int pinCount(0);
        for(utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr, ++pinCount) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel() + 1;
            PinML msrPins = UTL_GetPinMLFromPgid((*pinItr).GetPgid());

            utl_IPinML msriPins(UTL_GetInternalPinML(msrPins)); //used later for calculation/dlog iteration
            
            g_dcv_meter->ConnectDVMVoltage(slot);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N",  true);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N",  true);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHS_BHF",  true);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLS_BLF",  true);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_DHF",  false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLF_DLF",  false);
            
            // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
            VI.SetClampsI(msrPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
            VI.SetMeasureIRange(msrPins, VI100_DcvUtil::r500nA);

            // Connect CalBusToBackplane switch, execute per slot
            VI100_DcvUtil::ConnectCalBusToBackplane(msriPins, VI100_DcvUtil::CALBUS_ALL, VI100_DcvUtil::CONNECT);
            // Connect segment switch, execute per segment
            VI100_DcvUtil::ConnectSegmentCalSwitches(msriPins, VI100_DcvUtil::SW_HS_LS | VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::CONNECT);
            // Connect channel switch, execute per segment
            VI100_DcvUtil::ConnectChannelSwitches(msriPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
            
            // return back to default IRange/IClamps
            VI.SetMeasureIRange(msrPins, VI100_DcvUtil::r5mA);
            VI.SetClampsI(msrPins, VI100_DcvUtil::r5mA, -VI100_DcvUtil::r5mA);

            //VI.SetRailsV(msrPins, 100.0, -45.0);
            if(dcvMode == DCV::calibrate) {
                std::vector<double> coeffs1D;
                //std::cout << "Fetching calData Singlton for Slot: " << slot << std::endl;
                Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
                VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
                for(unsigned int vRng = 0; vRng < PHX_VI100::MAX_MV_RANGES; ++vRng) {
                    if((selectRange != 0) && (VI100_DcvUtil::MVRanges[vRng] != selectRange))
                        continue;
                    double meterMeasure1 = 0.0;
                    double meterMeasure2 = 0.0;

                    double const vForce1 = calPoints[vRng][1];
                    double const vForce2 = calPoints[vRng][2];
                    
                    FloatM1D measureV1M1D(msrPins.GetNumPins());
                    FloatM1D measureV2M1D(msrPins.GetNumPins());
                    FloatM1D measureOffsetM1D(msrPins.GetNumPins());
                    FloatM resultM;
                    FloatM simM = (float) vForce1;
    
                    // Configure DMM MV mode
                    if(VI100_DcvUtil::MVRanges[vRng] <= 10) {
                      if (nplc == 1)
                        g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_SLOW_RATE, 1E-3); // NPLC = 1
                      else
                        g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_SLOW_RATE, 1E-4); // NPLC = 10
                    }
                    else {
                      if (nplc == 1)
                        g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_100_V, DcvMeter::DCVM_SLOW_RATE, 1E-2); // NPLC = 1
                      else
                        g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_100_V, DcvMeter::DCVM_NULL_RATE, 1E-4); // NPLC = 10
                    }
                        
                    VI.Gate(msrPins, VI_GATE_OFF_LOZ);
                    double vClampMax = VI100_DcvUtil::MVRanges[vRng];
                    double vClampMin = -VI100_DcvUtil::MVRanges[vRng];
                    if(VI100_DcvUtil::MVRanges[vRng] > 45.0)
                        vClampMin = -45;
                    VI.SetClampsV(msrPins, vClampMax, vClampMin); // StartMeasure will check VClamp value
                    //positive side voltage(V1)
                    VI.Force(msrPins, VI_FORCE_V, vForce1, VI100_DcvUtil::MVRanges[vRng], VI100_DcvUtil::r5mA, -VI100_DcvUtil::r5mA);
                    VI.SetMeasureVRange(msrPins, VI100_DcvUtil::MVRanges[vRng]);
                    VI.SetBandwidth(msrPins, selectBWRange);
                    VI.SetMeasureSamples(msrPins, samples);
                    VI.Gate(msrPins, VI_GATE_ON);
                    VI.Wait(msrPins);
#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif
                    // Start the ADC Capture, then the DMM capture
                    // immediately to run the aquisitions in parallel
                    // StartMeasure is non-blocking until ReadMeasureAverage()
                    // make_meter_measurement is blocking
                    if (useStartMeasure){
                      VI.ClearMeasurements(msrPins);
                      VI.StartMeasure(msrPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, VI100_DcvUtil::MVRanges[vRng], samples, UTL_VOID, 1);
                    }
                    else 
                      VI.MeasureVAverage(msrPins, measureV1M1D, simM);
                    
                    g_dcv_meter->make_meter_measurement(meterMeasure1);
                    
                    if (useStartMeasure)
                      VI.ReadMeasureAverage(msrPins, measureV1M1D, simM);
                    
                    stringstream limitName;
                    double loLim(0.0);
                    double hiLim(0.0);
                    double dummyVar(0.0);
                    std::stringstream measureDlogMsg;
                    
                    double fvGainSpec(0);
                    double fvOffsetSpec(0);
                    double mvGainSpec(0);
                    double mvOffsetSpec(0);
                    stringstream fvGainLim, fvOffsetLim, mvGainLim, mvOffsetLim;
                    fvGainLim << "FvGainSpec";
                    if(VI100_DcvUtil::MVRanges[vRng] == VI100_DcvUtil::r1p25V)
                        fvOffsetLim << "FvOffsetSpec_" << VI100_DcvUtil::FVRanges[0] << "V";
                    else
                        fvOffsetLim << "FvOffsetSpec_" << VI100_DcvUtil::FVRanges[vRng - 1] << "V";
                    mvGainLim << "MvGainSpec";
                    mvOffsetLim << "MvOffsetSpec_" << VI100_DcvUtil::MVRanges[vRng] << "V";
                    DiagSupportLib::GetTaskLimits(fvGainLim.str().c_str(), fvGainSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);
                    DiagSupportLib::GetTaskLimits(fvOffsetLim.str().c_str(), fvOffsetSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);
                    DiagSupportLib::GetTaskLimits(mvGainLim.str().c_str(), mvGainSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);
                    DiagSupportLib::GetTaskLimits(mvOffsetLim.str().c_str(), mvOffsetSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);

                    loLim = vForce1 - (fabs(vForce1) * fvGainSpec + fvOffsetSpec);
                    hiLim = vForce1 + (fabs(vForce1) * fvGainSpec + fvOffsetSpec);
                    measureDlogMsg.str("");
                    measureDlogMsg << "Force " << vForce1 << "V DMM Measure " << VI100_DcvUtil::MVRanges[vRng] << "V Range";
                    if(VI100_DcvUtil::isSim()) {
                        meterMeasure1 = vForce1;
                        measureV1M1D[SITE_1] = vForce1;
                    }
                    int measureDlogId(vRng * 1000 + 1000);
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ measureDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ meterMeasure1,
                        /* expected */ vForce1,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_NONE,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ measureDlogMsg.str().c_str(),
                        /* numDigits*/ DCV::DlogDefaultPrecision,
                        /*          */ DCV::STDF_RATIO_LINEAR);
                                        
                    loLim = vForce1 - (fabs(vForce1) * mvGainSpec + mvOffsetSpec) - (fabs(vForce1) * fvGainSpec + fvOffsetSpec);
                    hiLim = vForce1 + (fabs(vForce1) * mvGainSpec + mvOffsetSpec) + (fabs(vForce1) * fvGainSpec + fvOffsetSpec);
                    
                    measureDlogMsg.str("");
                    measureDlogMsg << "Force " << vForce1 << "V ADC Measure " << VI100_DcvUtil::MVRanges[vRng] << "V Range";
    
                    measureDlogId += 10; 
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ measureDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ measureV1M1D[SITE_1][0],
                        /* expected */ vForce1,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_NONE,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ measureDlogMsg.str().c_str(),
                        /* numDigits*/ DCV::DlogDefaultPrecision,
                        /*          */ DCV::STDF_RATIO_LINEAR);
    
                    
                    //negative side voltage(V2)
                    VI.Force(msrPins, VI_FORCE_V, vForce2, VI100_DcvUtil::MVRanges[vRng], 0.005, -0.005);
                    VI.SetMeasureVRange(msrPins, VI100_DcvUtil::MVRanges[vRng]);
#ifdef DEBUG_DELAY
                    Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif

                    if (useStartMeasure) {
                      VI.ClearMeasurements(msrPins);
                      VI.StartMeasure(msrPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, VI100_DcvUtil::MVRanges[vRng], samples, UTL_VOID, 1);
                    }
                    else 
                      VI.MeasureVAverage(msrPins, measureV2M1D, simM);

                    g_dcv_meter->make_meter_measurement(meterMeasure2);
                    
                    if (useStartMeasure)
                      VI.ReadMeasureAverage(msrPins, measureV2M1D, simM);

                    //measureV2 = resultM1D[SITE_1][pinIdx];
                    
                    loLim = vForce2 - (fabs(vForce2) * fvGainSpec + fvOffsetSpec);
                    hiLim = vForce2 + (fabs(vForce2) * fvGainSpec + fvOffsetSpec);
                    measureDlogMsg.str("");
                    measureDlogMsg << "Force " << vForce2 << "V DMM Measure " << VI100_DcvUtil::MVRanges[vRng] << "V Range";
                    if(VI100_DcvUtil::isSim()) {
                        meterMeasure2 = vForce2;
                        measureV2M1D[SITE_1] = vForce2;
                    }
                    measureDlogId += 10; 
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ measureDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ meterMeasure2,
                        /* expected */ vForce2,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_NONE,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ measureDlogMsg.str().c_str(),
                        /* numDigits*/ DCV::DlogDefaultPrecision,
                        /*          */ DCV::STDF_RATIO_LINEAR);
                    
                    loLim = vForce2 - (fabs(vForce2) * mvGainSpec + mvOffsetSpec) - (fabs(vForce2) * fvGainSpec + fvOffsetSpec);
                    hiLim = vForce2 + (fabs(vForce2) * mvGainSpec + mvOffsetSpec) + (fabs(vForce2) * fvGainSpec + fvOffsetSpec);
                    measureDlogMsg.str("");
                    measureDlogMsg << "Force " << vForce2 << "V ADC Measure " << VI100_DcvUtil::MVRanges[vRng] << "V Range";
    
                    measureDlogId += 10; 
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ measureDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ measureV2M1D[SITE_1][0],
                        /* expected */ vForce2,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_NONE,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ measureDlogMsg.str().c_str(),
                        /* numDigits*/ DCV::DlogDefaultPrecision,
                        /*          */ DCV::STDF_RATIO_LINEAR);
                        
                    int pinIdx(0);
                    bool fvTestPassed = true;
                    bool mvTestPassed = true;
                    
                    //calculate gain and offset
                    double fvGain = (vForce1 - vForce2) / (meterMeasure1 - meterMeasure2);
                    double fvOffset = vForce1 - fvGain * meterMeasure1;
                    fvOffset = fvOffset * -1;//Need to invert FV Offset

                    double mvGain = (meterMeasure1 - meterMeasure2) / (measureV1M1D[SITE_1][pinIdx] - measureV2M1D[SITE_1][pinIdx]);
                    double mvOffset = meterMeasure1 - mvGain * measureV1M1D[SITE_1][pinIdx];
                    
                    std::stringstream offsetDlogMsg;
                    offsetDlogMsg << "FV Offset " << VI100_DcvUtil::MVRanges[vRng] << "V Range";
                    std::stringstream gainDlogMsg;
                    gainDlogMsg << "FV Gain " << VI100_DcvUtil::MVRanges[vRng] << "V Range";
                    double vexpect = 0.0;
                    loLim = -fvOffsetSpec;
                    hiLim =  fvOffsetSpec;
                    
                    int const fvOffsetDlogId(vRng * 100000 + 100000);
                    int const fvGainDlogId(fvOffsetDlogId + 100);
                    int const mvOffsetDlogId(fvGainDlogId + 100);
                    int const mvGainDlogId(mvOffsetDlogId + 100);
                    
                    if (VI100_DcvUtil::MVRanges[vRng] != 1.25) {//FV has not a 1.25 range, So it does not show information in FV 1.25V range.
                        //FV Offset
                        fvTestPassed &= GenericDlog::DLog(
                            /* testID   */ fvOffsetDlogId,
                            /* slot     */ slot,
                            /* chan     */ chan,
                            /* value    */ fvOffset,
                            /* expected */ vexpect,
                            /* loLim    */ loLim,
                            /* hiLim    */ hiLim,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_VOLT,
                            /* comment  */ offsetDlogMsg.str().c_str(),
                            /* numDigits*/ DCV::DlogDefaultPrecision,
                            /*          */ DCV::STDF_RATIO_LINEAR);
                        

                        vexpect = 1.0;
                        loLim = vexpect - (vexpect * fvGainSpec);
                        hiLim = vexpect + (vexpect * fvGainSpec);
                        
                        //FV Gain
                        fvTestPassed &= GenericDlog::DLog(
                            /* testID   */ fvGainDlogId,
                            /* slot     */ slot,
                            /* chan     */ chan,
                            /* value    */ fvGain,
                            /* expected */ vexpect,
                            /* loLim    */ loLim,
                            /* hiLim    */ hiLim,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_GAIN,
                            /* comment  */ gainDlogMsg.str().c_str(),
                            /* numDigits*/ DCV::DlogDefaultPrecision,
                            /*          */ DCV::STDF_RATIO_LINEAR);
                    }
                          
                    offsetDlogMsg.str("");
                    offsetDlogMsg << "MV Offset " << VI100_DcvUtil::MVRanges[vRng] << "V Range";
                    gainDlogMsg.str("");
                    gainDlogMsg << "MV Gain " << VI100_DcvUtil::MVRanges[vRng] << "V Range";
                    
                    vexpect = 0.0;
                    loLim = -mvOffsetSpec;
                    hiLim =  mvOffsetSpec;
                        
                    //MV Offset
                    mvTestPassed &= GenericDlog::DLog(
                        /* testID   */ mvOffsetDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ mvOffset,
                        /* expected */ vexpect,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ offsetDlogMsg.str().c_str(),
                        /* numDigits*/ DCV::DlogDefaultPrecision,
                        /*          */ DCV::STDF_RATIO_LINEAR);
                    
                    vexpect = 1.0;
                    loLim = vexpect - (vexpect * mvGainSpec);
                    hiLim = vexpect + (vexpect * mvGainSpec);
                    
                    //MV Gain
                    mvTestPassed &= GenericDlog::DLog(
                        /* testID   */ mvGainDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ mvGain,
                        /* expected */ vexpect,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_GAIN,
                        /* comment  */ gainDlogMsg.str().c_str(),
                        /* numDigits*/ DCV::DlogDefaultPrecision,
                        /*          */ DCV::STDF_RATIO_LINEAR);
                        
                    coeffs1D.clear();
                    coeffs1D.push_back((fvOffset));
                    coeffs1D.push_back((fvGain));
                    coeffs1D.push_back((0));//C2
                    coeffs1D.push_back((0));//C3
                    
                    Cosmos::ConstArrayOfDouble fvCoeffs(&coeffs1D[0], coeffs1D.size(), false);
                    
                    //write gain and offset into register     
                    if(fvTestPassed && VI100_DcvUtil::MVRanges[vRng] != 1.25)
                        calData.dac.fv.accessElement()[vRng-1][chan-1].setDArray(fvCoeffs);
                    coeffs1D.clear();
                    testPassed &= fvTestPassed;
                    
                    coeffs1D.clear();
                    coeffs1D.push_back((mvOffset));
                    coeffs1D.push_back((mvGain));
                    coeffs1D.push_back((0));//C2
                    coeffs1D.push_back((0));//C3
                    
                    Cosmos::ConstArrayOfDouble mvCoeffs(&coeffs1D[0], coeffs1D.size(), false);
                    
                    //write gain and offset into register     
                    if(mvTestPassed)
                        calData.adc.mv.accessElement()[vRng][chan-1].setDArray(mvCoeffs);
                    coeffs1D.clear();
                    testPassed &= mvTestPassed;
                    VI.Gate(msrPins, VI_GATE_OFF_LOZ);
                    VI100_DcvUtil::SafeMode(msrPins);                    
                }
            }// calibrate
            else if (dcvMode == DCV::verify) {
                for(unsigned int vRng = 0; vRng < PHX_VI100::MAX_MV_RANGES; ++vRng) {
                    if((selectRange != 0) && (VI100_DcvUtil::MVRanges[vRng] != selectRange))
                        continue;
                    double meterMeasure = 0.0;
                    double vForce = 0.0;
                    double fvError = 0.0;
                    FloatM1D measureVM1D(msrPins.GetNumPins());
                    FloatM simM = (float) vForce;

                    // Configure DMM MV mode
                    if(VI100_DcvUtil::MVRanges[vRng] <= 10) {
                      if (nplc == 1)
                        g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_SLOW_RATE, 1E-3); // NPLC = 1
                      else
                        g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_SLOW_RATE, 1E-4); // NPLC = 10
                    }
                    else {
                      if (nplc == 1)
                        g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_100_V, DcvMeter::DCVM_SLOW_RATE, 1E-2); // NPLC = 1
                      else
                        g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_100_V, DcvMeter::DCVM_NULL_RATE, 1E-4); // NPLC = 10
                    }
                        
                    double vClampMax = VI100_DcvUtil::MVRanges[vRng];
                    double vClampMin = -VI100_DcvUtil::MVRanges[vRng];
                    if(VI100_DcvUtil::MVRanges[vRng] > 45.0)
                        vClampMin = -45;
                    VI.SetClampsV(msrPins, vClampMax, vClampMin); // StartMeasure will check VClamp value
                    VI.Gate(msrPins, VI_GATE_OFF_LOZ);
                    VI.SetBandwidth(msrPins, selectBWRange);
                    VI.SetMeasureSamples(msrPins, samples);
                    stringstream limitName;
                    double fvOffsetSpec = 0.0;
                    double fvGainSpec = 0.0;
                    double mvOffsetSpec = 0.0;
                    double mvGainSpec = 0.0;
                    double dummyVar(0.0);
                    std::stringstream measureDlogMsg;
                    limitName.str("");
                    if(VI100_DcvUtil::MVRanges[vRng] == VI100_DcvUtil::r1p25V)
                        limitName << "FvOffsetSpec_" << VI100_DcvUtil::FVRanges[0] << "V" << limName;
                    else
                        limitName << "FvOffsetSpec_" << VI100_DcvUtil::FVRanges[vRng - 1] << "V" << limName;
                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fvOffsetSpec, 0.0, 0.0, 0.0);

                    limitName.str("");
                    limitName << "FvGainSpec" << limName;
                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fvGainSpec, 0.0, 0.0, 0.0);
                    
                    limitName.str("");
                    limitName << "MvOffsetSpec_" << VI100_DcvUtil::MVRanges[vRng] << "V" << limName;
                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, mvOffsetSpec, 0.0, 0.0, 0.0);

                    limitName.str("");
                    limitName << "MvGainSpec" << limName; 
                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, mvGainSpec, 0.0, 0.0, 0.0);
                    
                    for (int testPoint = 0; testPoint < numTestPoints; ++testPoint) {
                        if(numTestPoints == 5)
                            vForce = vrfPoints[vRng][testPoint];
                        else 
                            vForce = vrfPoints[vRng][0] + testPoint * ((vrfPoints[vRng][4] - vrfPoints[vRng][0]) / (numTestPoints - 1));
                         
                        VI.Force(msrPins, VI_FORCE_V, vForce, VI100_DcvUtil::MVRanges[vRng], 0.005, -0.005);
                        VI.SetMeasureVRange(msrPins, VI100_DcvUtil::MVRanges[vRng]);
                        VI.Gate(msrPins, VI_GATE_ON);
#ifdef DEBUG_DELAY
                        Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif

                        // Start the ADC Capture, then the DMM capture
                        // immediately to run the aquisitions in parallel
                        // StartMeasure is non-blocking until ReadMeasureAverage()
                        // make_meter_measurement is blocking
                        // MeasureVAverage is blocking
                        if (useStartMeasure){
                          VI.ClearMeasurements(msrPins);
                          VI.StartMeasure(msrPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, VI100_DcvUtil::MVRanges[vRng], samples, UTL_VOID, 1);
                        }
                        else 
                          VI.MeasureVAverage(msrPins, measureVM1D, simM);

                        g_dcv_meter->make_meter_measurement(meterMeasure);

                        if (useStartMeasure)
                          VI.ReadMeasureAverage(msrPins, measureVM1D, simM);

                        fvError = vForce - meterMeasure;
                        
                        double loLim = vForce - (fabs(vForce) * fvGainSpec + fvOffsetSpec);
                        double hiLim = vForce + (fabs(vForce) * fvGainSpec + fvOffsetSpec);
                        
                        if (doPlots) {
                          fvErrorPlot[vRng][1][testPoint] = vForce - loLim;
                          fvErrorPlot[vRng][2][testPoint] = vForce - hiLim ;
                          fvErrorPlot[vRng][pinCount+3][testPoint] = fvError;
                          if (pinCount == 0) {
                            // Program X-Axis
                            fvErrorPlot[vRng][0][testPoint] = vForce;
                            mvErrorPlot[vRng][0][testPoint] = vForce;
                            adcPlot[vRng][0][testPoint] = vForce;
                          }
                        }

                        measureDlogMsg.str("");
                        measureDlogMsg << "Force " << vForce << "V " << "DMM Measure " << VI100_DcvUtil::MVRanges[vRng] << "V Range";
                        if(VI100_DcvUtil::isSim()) {
                            meterMeasure = vForce;
                            measureVM1D[SITE_1] = vForce;
                        }
                        int measureDlogId = vRng * 10000 + 10000 + testPoint * 100; 
                        testPassed &= GenericDlog::DLog(
                            /* testID   */ measureDlogId,
                            /* slot     */ slot,
                            /* chan     */ chan,
                            /* value    */ meterMeasure,
                            /* expected */ vForce,
                            /* loLim    */ loLim,
                            /* hiLim    */ hiLim,
                            /* scaling  */ DCV::DLOG_SCALE_NONE,
                            /* units    */ DCV::DLOG_UNIT_VOLT,
                            /* comment  */ measureDlogMsg.str().c_str(),
                            /* numDigits*/ DCV::DlogDefaultPrecision,
                            /*          */ DCV::STDF_RATIO_LINEAR);
                        
                        loLim = vForce - (fabs(vForce) * mvGainSpec + mvOffsetSpec) - (fabs(vForce) * fvGainSpec + fvOffsetSpec);
                        hiLim = vForce + (fabs(vForce) * mvGainSpec + mvOffsetSpec) + (fabs(vForce) * fvGainSpec + fvOffsetSpec);
                        if (doPlots) {
                          adcPlot[vRng][1][testPoint] = vForce - loLim;
                          adcPlot[vRng][2][testPoint] = vForce - hiLim;
                          adcPlot[vRng][pinCount+3][testPoint] = vForce - measureVM1D[SITE_1][0];
                        }

                        measureDlogMsg.str("");
                        measureDlogMsg << "Force " << vForce << "V " << "ADC Measure " << VI100_DcvUtil::MVRanges[vRng] << "V Range";
        
                        measureDlogId += 10; 
                        testPassed &= GenericDlog::DLog(
                            /* testID   */ measureDlogId,
                            /* slot     */ slot,
                            /* chan     */ chan,
                            /* value    */ measureVM1D[SITE_1][0],
                            /* expected */ vForce,
                            /* loLim    */ loLim,
                            /* hiLim    */ hiLim,
                            /* scaling  */ DCV::DLOG_SCALE_NONE,
                            /* units    */ DCV::DLOG_UNIT_VOLT,
                            /* comment  */ measureDlogMsg.str().c_str(),
                            /* numDigits*/ DCV::DlogDefaultPrecision,
                            /*          */ DCV::STDF_RATIO_LINEAR);

                        double measureVM1DAdj = measureVM1D[SITE_1][0] + fvError;
                        if(VI100_DcvUtil::isSim())
                            measureVM1DAdj = vForce;
                        loLim = vForce - (fabs(vForce) * mvGainSpec + mvOffsetSpec);
                        hiLim = vForce + (fabs(vForce) * mvGainSpec + mvOffsetSpec);

                        if (doPlots) {
                          mvErrorPlot[vRng][1][testPoint] = vForce - loLim;
                          mvErrorPlot[vRng][2][testPoint] = vForce - hiLim;
                          //mvErrorPlot[vRng][pinCount+3][testPoint] = (vForce - measureVM1DAdj)*-1;
                          mvErrorPlot[vRng][pinCount+3][testPoint] = measureVM1D[SITE_1][0] - meterMeasure;
                        }

                        measureDlogId += 10;
                        measureDlogMsg.str("");
                        measureDlogMsg << "Force " << vForce << "V " << "ADC Measure Error Adjusted " << VI100_DcvUtil::MVRanges[vRng] << "V Range";
                        testPassed &= GenericDlog::DLog(
                            /* testID   */ measureDlogId,
                            /* slot     */ slot,
                            /* chan     */ chan,
                            /* value    */ measureVM1DAdj,
                            /* expected */ vForce,
                            /* loLim    */ loLim,
                            /* hiLim    */ hiLim,
                            /* scaling  */ DCV::DLOG_SCALE_NONE,
                            /* units    */ DCV::DLOG_UNIT_VOLT,
                            /* comment  */ measureDlogMsg.str().c_str(),
                            /* numDigits*/ DCV::DlogDefaultPrecision,
                            /*          */ DCV::STDF_RATIO_LINEAR);
                    }
                }
            }// verify
            VI100_DcvUtil::SafeMode(msriPins);
            // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
            VI.SetClampsI(msrPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
            VI.SetMeasureIRange(msrPins, VI100_DcvUtil::r500nA);
            
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_BLF",  false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N",  false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N",  false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHS_BHF",  false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLS_BLF",  false);
            // Connect CalBusToBackplane switch, execute per slot
            VI100_DcvUtil::ConnectCalBusToBackplane(msriPins, VI100_DcvUtil::CALBUS_ALL, VI100_DcvUtil::DISCONNECT);
            // Connect segment switch, execute per segment
            VI100_DcvUtil::ConnectSegmentCalSwitches(msriPins, VI100_DcvUtil::SW_HS_LS | VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::DISCONNECT);
            // Connect channel switch, execute per segment
            VI100_DcvUtil::ConnectChannelSwitches(msriPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);//C1-32
            // return back to default IRange/IClamps
            VI.SetMeasureIRange(msrPins, VI100_DcvUtil::r5mA);
            VI.SetClampsI(msrPins, VI100_DcvUtil::r5mA, -VI100_DcvUtil::r5mA);
            // Disconnect DMM
            g_dcv_meter->DisconnectDVM(slot);
        } // pin iter

        if (doPlots) {
          const Core::Resource gRsrc(viAiPins.GetFilteredTesterBusResource());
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

          for (int vRng(0); vRng < 7; ++vRng) {
            if((selectRange != 0) && (VI100_DcvUtil::MVRanges[vRng] != selectRange))
              continue;

            std::stringstream outFileName;
            std::string chanNum;                
            outFileName << "/tmp/" << "/FV_Error" << "_" << VI100_DcvUtil::MVRanges[vRng] << "V_Range";
            StringS1D headers(numOfPins+3);
            headers[0] = "FV (V)";
            headers[1] = "LoLim";
            headers[2] = "HiLim";

            int chanOffset(3);
            for (Core::RsrcItemIter rItr(gRsrc); !rItr.atEnd(); ++rItr, ++chanOffset) {
              int chan = (rItr.getInstrRelativeId() / NUM_RESOURCES_PER_CHANNEL) + 1;
              chanNum = "Slot"+std::to_string(slot)+"_Ch"+std::to_string(chan);                    
              headers[chanOffset] = chanNum.c_str();
            }

            // Plot FV Error
            VI100_DcvUtil::WriteSVArray(fvErrorPlot[vRng], headers, outFileName.str(), "\t");                
            std::string cmd = VI100_DcvUtil::composePlotCmd(fvErrorPlot[vRng], outFileName.str(), 0 /*lines*/, headers);
            std::ostringstream buff;
            buff << "FV Error " << VI100_DcvUtil::MVRanges[vRng] << "V Range";
            VI100_DcvUtil::xyPlot(cmd.c_str(),
                outFileName.str().c_str(),
                "FV (V)",          // x-axis label
                "FV - (DMM)",               // y-axis label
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

            // Plot MV Error
            outFileName.str("");
            outFileName << "/tmp/" << "/MV_Error" << "_" << VI100_DcvUtil::MVRanges[vRng] << "V_Range";
            VI100_DcvUtil::WriteSVArray(mvErrorPlot[vRng], headers, outFileName.str(), "\t");                
            cmd.clear();
            cmd = VI100_DcvUtil::composePlotCmd(mvErrorPlot[vRng], outFileName.str(), 0 /*lines*/, headers);
            buff.str("");                    
            buff << "MV Error " << VI100_DcvUtil::MVRanges[vRng] << "V Range";
            VI100_DcvUtil::xyPlot(cmd.c_str(),
                outFileName.str().c_str(),
                "FV (V)",          // x-axis label
                "ADC - DMM", // y-axis label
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
            outFileName << "/tmp/" << "/ADC" << "_" << VI100_DcvUtil::MVRanges[vRng] << "V_Range";
            VI100_DcvUtil::WriteSVArray(adcPlot[vRng], headers, outFileName.str(), "\t");                
            cmd.clear();
            cmd = VI100_DcvUtil::composePlotCmd(adcPlot[vRng], outFileName.str(), 0 /*lines*/, headers);
            buff.str("");                    
            buff << "ADC MV " << VI100_DcvUtil::MVRanges[vRng] << "V Range";
            VI100_DcvUtil::xyPlot(cmd.c_str(),
                outFileName.str().c_str(),
                "FV (V)",          // x-axis label
                "FV - ADC",         // y-axis label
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
          } // for vRng loop
        } // if doPlots

        if (dcvMode == DCV::calibrate){
            // Write calData to Hw
          Core::Resource allCagePinsRsrc(viAiPins.GetFilteredTesterBusResource());
            for (Core::SlotRsrcIter sItr(allCagePinsRsrc); !sItr.atEnd(); ++sItr) {
                int const slot = sItr.getSlotId();
                //std::cout << "Updating Calstruct for Slot: " << slot << std::endl;
                Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
                if (instr) {
                    VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
                    Core::HWContext::ResourcePusher push(hwc, (*sItr));
                    calData.dac.fv.writeDataToHw(hwc);
                    calData.adc.mv.writeDataToHw(hwc);
                }
            }
        }
        int slotStore(0);
        int bankStore(0);
        for(utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr) {
            int slot = (*pinItr).GetBoardSlot();
            //int chan = (*pinItr).GetBoardChannel() + 1;
            int bank = (*pinItr).GetBoardChannel()/4;
            PinML msrPins = UTL_GetPinMLFromPgid((*pinItr).GetPgid());
            if(bank != bankStore || slot != slotStore) {
                slotStore = slot;
                bankStore = bank;
                VI.SetRailsV(msrPins, 1.5, -1.5);
                //std::cout << "Pin:" << (*pinItr).GetBoardChannel() + 1 << std::endl;
            }
        }
    }
#if 1 // TODO: Is this really needed
    for (Core::SegmentRsrcIter segItr(allPinsRsrc); !segItr.atEnd(); ++segItr) {
      reg.setResource(*segItr);
      wData = XADC_CSR_DBG_AMUX_WE;
      reg.write(XADC_CSR, wData);
    }
#endif

    //VI.EnableAutomaticRails(viAPins);
    // Initialize the DMM
    if (dcvMode != DCV::checker)
        g_dcv_meter->meter_reset();

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_ForceVoltageMeasureVoltage::TaskCleanup(const utl_IPinML& iPins)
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
  }
}

// ---------------------------------------------------------------------------
