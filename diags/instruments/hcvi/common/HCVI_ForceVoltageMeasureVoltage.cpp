/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: HCVI_ForceVoltageMeasureVoltage.cpp
//
// Purpose: Calibrates the force and measure voltages’s 7 ranges (100mV, 1V, 2.5V, 5V, 10V, 25V, 60V).
//
//////////////////////////////////////////////////////////////////////////
#include "HCVI_ForceVoltageMeasureVoltage.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "cosmlib/numeric/EngValue.h"
#include "DcvPmu.h"
#include "DcvMeter.h"
#include "dev/PinGroupFilter.h"
#include "genericDlog.h"                 // for GenericDlog
#include "HCVI_CalVrfTestIdRegistry.h"
#include "HCVI_DiagUtil.h"
#include "include/DCVBase.h"
#include "libdiags/DcvUtils/PlotUtils.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "UDSDiagSupport.h"              // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "vi/support/hcvi/config/hcviCalData.h"
#include "vi/support/hcvi/idriver/calConnect.h"
#include <iomanip>
#include <math.h>

using namespace UTL;
using namespace LTXC;
using namespace LTXC::PHX_HCVI;
using namespace DCV;
using namespace std;
using namespace DCVAPI;

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus HCVI_ForceVoltageMeasureVoltage::Execute(const utl_IPinML& iPins)
{
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    HCVI_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

    bool testPassed = true;
    int verbose = 0;
    int dcvMode = 0;
    int samples = 0;
    double selectRange = 0.0;
    double selectBWRange = 20000;
    int numTestPoints(5);    
    bool plotData(false);
    bool dumpData(false);
    bool plotBowtie(false);
    bool useStartMeasure(true);
    int nplc(1);
    unsigned int maxFvRanges = PHX_HCVI::MAX_FV_RANGES;
    unsigned int maxMvRanges = PHX_HCVI::MAX_MV_RANGES;

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    DiagSupportLib::GetCharParameter("SelectRange", selectRange);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("SelectBWRange", selectBWRange);
    DiagSupportLib::GetCharParameter("UseStartMeasure", useStartMeasure);
    DiagSupportLib::GetCharParameter("DmmNPLC", nplc);
    DiagSupportLib::GetCharParameter("PlotData", plotData);
    DiagSupportLib::GetCharParameter("DumpData", dumpData);

    if (dcvMode == DCV::verify) {
        DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints); // numTestPoints default is 5
        DiagSupportLib::GetCharParameter("PlotBowTie", plotBowtie);
    }

    // For Bow-tie Plots
    std::vector<std::string> names;
    FloatS2D xAxisDataPlot(maxMvRanges, numTestPoints);
    FloatS2D fvErrorLowLimPlot(maxFvRanges, numTestPoints);
    FloatS2D fvErrorHighLimPlot(maxFvRanges, numTestPoints);
    FloatS2D mvErrorLowLimPlot(maxMvRanges, numTestPoints);
    FloatS2D mvErrorHighLimPlot(maxMvRanges, numTestPoints);
    FloatS2D adcLowLimPlot(maxMvRanges, numTestPoints);
    FloatS2D adcHighLimPlot(maxMvRanges, numTestPoints);
    int numOfPins = viAPins.GetNumPins();
    FloatS3D fvErrorPlot(maxFvRanges, numOfPins, numTestPoints);
    FloatS3D mvErrorPlot(maxMvRanges, numOfPins, numTestPoints);
    FloatS3D adcPlot(maxMvRanges, numOfPins, numTestPoints);


    DCV::GenericDlog::useRegistry(HCVI_cal_vrf_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // TODO: Disconnect system-wide relays
 
    // initialize all FV/MV cal values to default.
    if (dcvMode == DCV::calibrate) {
        for (Core::SlotRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
            int const slot = sItr.getSlotId();
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
            if (instr) {
                HCVICalData &calData(HCVICalData::reference(instr->getInstrInfo()));
                Core::HWContext::ResourcePusher push(hwc, (*sItr));
                calData.adc.mv.writeDefaultsToHw(hwc); // HW Cal
                calData.useDefaults = (1 << HCVICalData::HCVI_FV); // SW Cal
            }
        }
    }
    //Initialize the HCVI and DMM
    VI.Initialize(viAPins);
    g_dcv_meter->meter_reset();
            
    PinGroupFilter filtGrpBy1(viAiPins, 1);
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());	
    CageIPinMLMap::iterator cageItr;
    for (cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
        int thisCage = (*cageItr).first;//use cage # to know what thctl to control
        const utl_IPinML cageiPins = ((*cageItr).second);//this contains all the pins for this cage
        UTL::PinML cagePins = UTL_GetPinMLFromPgid(cageiPins.GetPgid());
        int thcSlotNum(FIRST_THCTL_SLOT);
        if(thisCage == 1)
            thcSlotNum = SECOND_THCTL_SLOT;

        int slotFromCage = (*cageItr).first; // first slot for this cage
        g_dcv_meter->ConnectDVMVoltage(slotFromCage);
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N", true);
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N", true);
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHS_BHF", true);
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLS_BLF", true);
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_DHF", false);
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLF_DLF", false);

        int pinIdx(0);
        for (utl_IPinMLIter pinItr = cageiPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx)
        {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel();
            PinM testPin = UTL_GetPinMFromPgid((*pinItr).GetPgid());
            utl_IPinML testiPin(UTL_GetInternalPinML(testPin));
            if (plotBowtie) {
                std::string chanNum = "Slot " + std::to_string(slot) + " Ch " + std::to_string(chan);
                names.push_back(chanNum);
            }
            
            // Set IClamps and IRange to 5uA to avoid triggering hot-switches on the connect to calbus
            VI.SetClampsI(testPin, HCVI_DcvUtil::r5uA, -HCVI_DcvUtil::r5uA);
            VI.SetMeasureIRange(testPin, HCVI_DcvUtil::r5uA);

            CalConnect::disconnectChanHsLsRelays(testiPin, CalConnect::GND_COMM);
            CalConnect::disconnectBoardGndCalRelay(testiPin);
            CalConnect::connectChanHsLsRelays(testiPin, CalConnect::HS_CAL | CalConnect::LS_CAL);
            CalConnect::connectChanHfLfRelays(testiPin, CalConnect::HF_CAL | CalConnect::LF_CAL);
            CalConnect::disconnectChanHsLsRelays(testiPin, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS);
            CalConnect::connectBoardCalBusToBackplane(testiPin, CalConnect::CAL_ALL);

            // return back to default IRange/IClamps
            VI.SetMeasureIRange(testPin, HCVI_DcvUtil::r5mA);
            VI.SetClampsI(testPin, HCVI_DcvUtil::r5mA, -HCVI_DcvUtil::r5mA);

            if(dcvMode == DCV::calibrate) {
                std::vector<double> coeffs1D;
                //std::cout << "Fetching calData Singlton for Slot: " << slot << std::endl;
                for(unsigned int vRng = 0; vRng < maxMvRanges; ++vRng) {
                    if((selectRange != 0) && (HCVI_DcvUtil::MVRanges[vRng] != selectRange))
                        continue;
                    double meterMeasure1 = 0.0;
                    double meterMeasure2 = 0.0;
                    double const vForce1 = HCVI_DcvUtil::MVRanges[vRng] * 0.90; // 90% of the range
                    double const vForce2 = HCVI_DcvUtil::MVRanges[vRng] * -0.90; // -90% of the range

                    FloatM1D measureSamplesV1(samples);
                    FloatM1D measureSamplesV2(samples);
                    FloatM measureAverageV1(0.0);
                    FloatM measureAverageV2(0.0);
                    FloatM resultM;
                    FloatM simM = (float) vForce1;
    
                    // Configure DMM MV mode
                    if(HCVI_DcvUtil::MVRanges[vRng] <= 10) {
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

                    VI.Gate(testPin, VI_GATE_OFF_LOZ);
                    double vClampMax = HCVI_DcvUtil::MVRanges[vRng];
                    double vClampMin = -HCVI_DcvUtil::MVRanges[vRng];
                    VI.SetClampsV(testPin, vClampMax, vClampMin); // StartMeasure will check VClamp value
                    
                    // positive side voltage(V1)
                    // pins,ForceMode,forceVal,FvRange,IRange,posClamp,negClamp,forceControl
#ifdef USE_FPVI_POWERBOX
                    if (vForce1 > 25)
                        HCVI_DcvUtil::setRailsV(testPin, 60, 0);
                    else if (vForce1 < -25)
                        HCVI_DcvUtil::setRailsV(testPin, 0, -60);
                    else
                        HCVI_DcvUtil::setRailsV(testPin, 25, -25);
#endif
                    VI.Force(testPin, VI_FORCE_V, vForce1, HCVI_DcvUtil::MVRanges[vRng], HCVI_DcvUtil::r5mA, HCVI_DcvUtil::r5mA, -HCVI_DcvUtil::r5mA, UTL_VOID);

                    VI.SetMeasureVRange(testPin, HCVI_DcvUtil::MVRanges[vRng]);
                    VI.SetBandwidth(testPin, selectBWRange);
                    VI.SetMeasureSamples(testPin, samples);
                    VI.Gate(testPin, VI_GATE_ON);
                    VI.Wait(testPin);
                    Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay);//3ms delay

                    // Start the ADC Capture, then the DMM capture
                    // immediately to run the aquisitions in parallel
                    // StartMeasure is non-blocking until ReadMeasureAverage()
                    // make_meter_measurement is blocking
                    if (useStartMeasure){
                        VI.ClearMeasurements(testPin);
                        VI.StartMeasure(testPin, VI_MEASURE_V, VI_MEASURE_SAMPLES, HCVI_DcvUtil::MVRanges[vRng], samples, UTL_VOID, 1);
                    }
                    else
                        VI.MeasureVAverage(testPin, measureAverageV1, simM);

                    g_dcv_meter->make_meter_measurement(meterMeasure1);
                    
                    if (useStartMeasure) {
                        VI.ReadMeasureSamples(testPin, measureSamplesV1, simM);
                        // measureAverageV1 = MATH.Average(measureSamplesV1);
                        VI.ReadMeasureAverage(testPin, measureAverageV1, simM);
                        if (dumpData)
                        {
                            std::stringstream dataPath;
                            dataPath << "/tmp/mvPosData_Range" << HCVI_DcvUtil::MVRanges[vRng] << "_Ch" << chan << ".csv";
                            HCVI_DcvUtil::dumpCapture(measureSamplesV1[SITE_1], dataPath.str().c_str());
                        }
                        if (plotData)
                        {
                            std::stringstream plotName;
                            std::stringstream plotTitle;
                            plotName << "/tmp/MVPosData_Range" << HCVI_DcvUtil::MVRanges[vRng] << "_Ch" << chan << ".csv";
                            plotTitle << "MV Pos Data Range " <<  HCVI_DcvUtil::MVRanges[vRng]  <<  "V Channel " << chan;
                            std::string xAxisLabel = "Sample";
                            std::string yAxisLabel = "Voltage (V)";
                            std::string seriesName = "Channel " + std::to_string(chan);
                            DCV::DcvPlotUtils::plotData(plotTitle.str(), xAxisLabel, yAxisLabel, seriesName, measureSamplesV1[SITE_1], plotName.str());
                        }
                    }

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
                    if (HCVI_DcvUtil::MVRanges[vRng] == HCVI_DcvUtil::r0p1V || HCVI_DcvUtil::MVRanges[vRng] == HCVI_DcvUtil::r1V)
                        fvOffsetLim << "FvOffsetSpec_" << HCVI_DcvUtil::FVRanges[0] << "V";
                    else
                        fvOffsetLim << "FvOffsetSpec_" << HCVI_DcvUtil::FVRanges[vRng - 2] << "V";
                    mvGainLim << "MvGainSpec";
                    mvOffsetLim << "MvOffsetSpec_" << HCVI_DcvUtil::MVRanges[vRng] << "V";
                    if (verbose > 1) {
                        std::cout << "FvGainLim: " << fvGainLim.str() << std::endl;
                        std::cout << "FvOffsetLim: " << fvOffsetLim.str() << std::endl;
                        std::cout << "MvGainLim: " << mvGainLim.str() << std::endl;
                        std::cout << "MvOffsetLim: " << mvOffsetLim.str() << std::endl;
                    }
                    DiagSupportLib::GetTaskLimits(fvGainLim.str().c_str(), fvGainSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);
                    DiagSupportLib::GetTaskLimits(fvOffsetLim.str().c_str(), fvOffsetSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);
                    DiagSupportLib::GetTaskLimits(mvGainLim.str().c_str(), mvGainSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);
                    DiagSupportLib::GetTaskLimits(mvOffsetLim.str().c_str(), mvOffsetSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);

                    loLim = vForce1 - (fabs(vForce1) * fvGainSpec + fvOffsetSpec);
                    hiLim = vForce1 + (fabs(vForce1) * fvGainSpec + fvOffsetSpec);
                    measureDlogMsg.str("");
                    measureDlogMsg << "Force " << vForce1 << "V DMM Measure " << HCVI_DcvUtil::MVRanges[vRng] << "V Range";
                    if (HCVI_DcvUtil::isSim())
                    {
                        meterMeasure1 = vForce1;
                        measureAverageV1[SITE_1] = vForce1;
                    }
                    int measureDlogId(vRng * 1000);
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
                    measureDlogMsg << "Force " << vForce1 << "V ADC Measure " << HCVI_DcvUtil::MVRanges[vRng] << "V Range";

                    measureDlogId += 10;
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ measureDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ measureAverageV1[SITE_1],
                        /* expected */ vForce1,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_NONE,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ measureDlogMsg.str().c_str(),
                        /* numDigits*/ DCV::DlogDefaultPrecision,
                        /*          */ DCV::STDF_RATIO_LINEAR);

                    //negative side voltage(V2)
#ifdef USE_FPVI_POWERBOX
                    if (vForce2 > 25)
                        HCVI_DcvUtil::setRailsV(testPin, 60, 0);
                    else if (vForce2 < -25)
                        HCVI_DcvUtil::setRailsV(testPin, 0, -60);
                    else
                        HCVI_DcvUtil::setRailsV(testPin, 25, -25);
#endif
                    VI.Force(testPin, VI_FORCE_V, vForce2, HCVI_DcvUtil::MVRanges[vRng], HCVI_DcvUtil::r5mA, HCVI_DcvUtil::r5mA, -HCVI_DcvUtil::r5mA, UTL_VOID);
                    VI.SetMeasureVRange(testPin, HCVI_DcvUtil::MVRanges[vRng]);
                    Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay

                    if (useStartMeasure) {
                        VI.ClearMeasurements(testPin);
                        VI.StartMeasure(testPin, VI_MEASURE_V, VI_MEASURE_SAMPLES, HCVI_DcvUtil::MVRanges[vRng], samples, UTL_VOID, 1);
                    }
                    else
                        VI.MeasureVAverage(testPin, measureAverageV2, simM);

                    g_dcv_meter->make_meter_measurement(meterMeasure2);
                    
                    if (useStartMeasure) {
                        VI.ReadMeasureSamples(testPin, measureSamplesV2, simM);
                        // measureAverageV1 = MATH.Average(measureSamplesV2);
                        VI.ReadMeasureAverage(testPin, measureAverageV2, simM);
                        if (dumpData)
                        {
                            std::stringstream dataPath;
                            dataPath << "/tmp/mvNegData_Range" << HCVI_DcvUtil::MVRanges[vRng] << "_Ch" << chan << ".csv";
                            HCVI_DcvUtil::dumpCapture(measureSamplesV2[SITE_1], dataPath.str().c_str());
                        }
                        if (plotData)
                        {
                            std::stringstream plotName;
                            std::stringstream plotTitle;
                            plotName << "/tmp/MVNegData_Range" << HCVI_DcvUtil::MVRanges[vRng] << "_Ch" << chan << ".csv";
                            plotTitle << "MV Neg Data Range " <<  HCVI_DcvUtil::MVRanges[vRng]  <<  "V Channel " << chan;
                            std::string xAxisLabel = "Sample";
                            std::string yAxisLabel = "Voltage (V)";
                            std::string seriesName = "Channel " + std::to_string(chan);
                            DCV::DcvPlotUtils::plotData(plotTitle.str(), xAxisLabel, yAxisLabel, seriesName, measureSamplesV2[SITE_1], plotName.str());
                        }
                    }

                    loLim = vForce2 - (fabs(vForce2) * fvGainSpec + fvOffsetSpec);
                    hiLim = vForce2 + (fabs(vForce2) * fvGainSpec + fvOffsetSpec);
                    measureDlogMsg.str("");
                    measureDlogMsg << "Force " << vForce2 << "V DMM Measure " << HCVI_DcvUtil::MVRanges[vRng] << "V Range";
                    if (HCVI_DcvUtil::isSim())
                    {
                        meterMeasure2 = vForce2;
                        measureAverageV2[SITE_1] = vForce2;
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
                    measureDlogMsg << "Force " << vForce2 << "V ADC Measure " << HCVI_DcvUtil::MVRanges[vRng] << "V Range";

                    measureDlogId += 10;
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ measureDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ measureAverageV2[SITE_1],
                        /* expected */ vForce2,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_NONE,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ measureDlogMsg.str().c_str(),
                        /* numDigits*/ DCV::DlogDefaultPrecision,
                        /*          */ DCV::STDF_RATIO_LINEAR);

                    bool fvTestPassed = true;
                    bool mvTestPassed = true;
                    
                    //calculate gain and offset
                    double fvGain = (vForce1 - vForce2) / (meterMeasure1 - meterMeasure2);
                    double fvOffset = vForce1 - fvGain * meterMeasure1;
                    // fvOffset = fvOffset * -1; //Need to invert FV Offset TODO: Verify polarity

                    double mvGain = (meterMeasure1 - meterMeasure2) / (measureAverageV1[SITE_1] - measureAverageV2[SITE_1]);
                    double mvOffset = meterMeasure1 - mvGain * measureAverageV1[SITE_1];

                    std::stringstream offsetDlogMsg;
                    offsetDlogMsg << "FV Offset " << HCVI_DcvUtil::MVRanges[vRng] << "V Range";
                    std::stringstream gainDlogMsg;
                    gainDlogMsg << "FV Gain " << HCVI_DcvUtil::MVRanges[vRng] << "V Range";
                    double vexpect = 0.0;
                    loLim = -fvOffsetSpec;
                    hiLim =  fvOffsetSpec;
                    
                    int const fvOffsetDlogId(vRng * 100000 + 100000);
                    int const fvGainDlogId(fvOffsetDlogId + 100);
                    int const mvOffsetDlogId(fvGainDlogId + 100);
                    int const mvGainDlogId(mvOffsetDlogId + 100);

                    if (HCVI_DcvUtil::MVRanges[vRng] != HCVI_DcvUtil::r0p1V && HCVI_DcvUtil::MVRanges[vRng] != HCVI_DcvUtil::r1V)  // 100mV and 1V are not supported FV ranges
                    {
                        // FV Offset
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
                    offsetDlogMsg << "MV Offset " << HCVI_DcvUtil::MVRanges[vRng] << "V Range";
                    gainDlogMsg.str("");
                    gainDlogMsg << "MV Gain " << HCVI_DcvUtil::MVRanges[vRng] << "V Range";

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

                    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
                    HCVICalData &calData(HCVICalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
                    coeffs1D.clear();
                    coeffs1D.push_back((fvOffset));
                    coeffs1D.push_back((fvGain));
                    coeffs1D.push_back((0));//C2
                    coeffs1D.push_back((0));//C3
                    Cosmos::ConstArrayOfDouble fvCoeffs(&coeffs1D[0], coeffs1D.size(), false);
                    
                    //write gain and offset into register
                    if (fvTestPassed && HCVI_DcvUtil::MVRanges[vRng] != HCVI_DcvUtil::r0p1V && HCVI_DcvUtil::MVRanges[vRng] != HCVI_DcvUtil::r1V) { // 100mV and 1V are not supported FV ranges
                        calData.dac.fv.accessElement()[vRng-2][chan-1].setDArray(fvCoeffs);
                        if (verbose > 0) std::cout << "FV: " << HCVI_DcvUtil::FVRanges[vRng - 2] << "V Ch " << chan << " Offset: " << fvOffset << " Gain: " << fvGain << std::endl;
                    }
                    coeffs1D.clear();
                    testPassed &= fvTestPassed;
                    if (verbose > 0) std::cout << "MV: " << HCVI_DcvUtil::MVRanges[vRng] << "V Ch " << chan << " Offset: " << mvOffset << " Gain: " << mvGain << std::endl;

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
                    
                    VI.Gate(testPin, VI_GATE_OFF_LOZ);
                }
            } // calibrate
            else if (dcvMode == DCV::verify) {
                for(unsigned int vRng = 0; vRng < maxMvRanges; ++vRng) {
                    if((selectRange != 0) && (HCVI_DcvUtil::MVRanges[vRng] != selectRange))
                        continue;
                    double meterMeasure = 0.0;
                    double vForce = 0.0;
                    double fvError = 0.0;
                    FloatM1D measureSamples(samples);
                    FloatM measureAverage(0.0);
                    FloatM simM = (float) vForce;

                    // Configure DMM MV mode
                    if(HCVI_DcvUtil::MVRanges[vRng] <= 10) {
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
                        
                    double vClampMax = HCVI_DcvUtil::MVRanges[vRng];
                    double vClampMin = -HCVI_DcvUtil::MVRanges[vRng];
                    VI.SetClampsV(testPin, vClampMax, vClampMin); // StartMeasure will check VClamp value
                    VI.Gate(testPin, VI_GATE_OFF_LOZ);
                    VI.SetBandwidth(testPin, selectBWRange);
                    VI.SetMeasureSamples(testPin, samples);
                    double fvOffsetSpec = 0.0;
                    double fvGainSpec = 0.0;
                    double mvOffsetSpec = 0.0;
                    double mvGainSpec = 0.0;
                    double dummyVar(0.0);
                    std::stringstream measureDlogMsg;

                    std::stringstream fvGainLim, fvOffsetLim, mvGainLim, mvOffsetLim;

                    if (HCVI_DcvUtil::MVRanges[vRng] == HCVI_DcvUtil::r0p1V || HCVI_DcvUtil::MVRanges[vRng] == HCVI_DcvUtil::r1V)
                        fvOffsetLim << "FvOffsetSpec_" << HCVI_DcvUtil::FVRanges[0] << "V";
                    else
                        fvOffsetLim << "FvOffsetSpec_" << HCVI_DcvUtil::FVRanges[vRng - 2] << "V";
                    DiagSupportLib::GetTaskLimits(fvOffsetLim.str().c_str(), dummyVar, dummyVar, fvOffsetSpec, 0.0, 0.0, 0.0);

                    fvGainLim << "FvGainSpec";
                    DiagSupportLib::GetTaskLimits(fvGainLim.str().c_str(), dummyVar, dummyVar, fvGainSpec, 0.0, 0.0, 0.0);

                    mvOffsetLim << "MvOffsetSpec_" << HCVI_DcvUtil::MVRanges[vRng] << "V";
                    DiagSupportLib::GetTaskLimits(mvOffsetLim.str().c_str(), dummyVar, dummyVar, mvOffsetSpec, 0.0, 0.0, 0.0);

                    mvGainLim << "MvGainSpec";
                    DiagSupportLib::GetTaskLimits(mvGainLim.str().c_str(), dummyVar, dummyVar, mvGainSpec, 0.0, 0.0, 0.0);

                    if (verbose > 1) {
                        std::cout << "FvGainLim: " << fvGainLim.str() << ": " << fvGainSpec << std::endl;
                        std::cout << "FvOffsetLim: " << fvOffsetLim.str() << ": " << fvOffsetSpec << std::endl;
                        std::cout << "MvGainLim: " << mvGainLim.str() << ": " << mvGainSpec << std::endl;
                        std::cout << "MvOffsetLim: " << mvOffsetLim.str() << ": " << mvOffsetSpec << std::endl;
                    }
                    
                    for (int testPoint = 0; testPoint < numTestPoints; ++testPoint) {

                        vForce = -HCVI_DcvUtil::MVRanges[vRng] + testPoint * ((HCVI_DcvUtil::MVRanges[vRng] - (-HCVI_DcvUtil::MVRanges[vRng])) / (numTestPoints - 1));
                        
                        if (plotBowtie && pinIdx == 0)
                            xAxisDataPlot[vRng][testPoint] = vForce;
#ifdef USE_FPVI_POWERBOX
                        if (vForce > 25)
                            HCVI_DcvUtil::setRailsV(testPin, 60, 0);
                        else if (vForce < -25)
                            HCVI_DcvUtil::setRailsV(testPin, 0, -60);
                        else
                            HCVI_DcvUtil::setRailsV(testPin, 25, -25);
#endif
                        VI.Force(testPin, VI_FORCE_V, vForce, HCVI_DcvUtil::MVRanges[vRng], HCVI_DcvUtil::r5mA, -HCVI_DcvUtil::r5mA);
                        VI.SetMeasureVRange(testPin, HCVI_DcvUtil::MVRanges[vRng]);
                        VI.Gate(testPin, VI_GATE_ON);
                        Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay);//3ms delay

                        // Start the ADC Capture, then the DMM capture
                        // immediately to run the aquisitions in parallel
                        // StartMeasure is non-blocking until ReadMeasureAverage()
                        // make_meter_measurement is blocking
                        // MeasureVAverage is blocking
                        if (useStartMeasure){
                          VI.ClearMeasurements(testPin);
                          VI.StartMeasure(testPin, VI_MEASURE_V, VI_MEASURE_SAMPLES, HCVI_DcvUtil::MVRanges[vRng], samples, UTL_VOID, 1);
                        }
                        else 
                          VI.MeasureVAverage(testPin, measureAverage, simM);

                        g_dcv_meter->make_meter_measurement(meterMeasure);

                        if (useStartMeasure) {
                            VI.ReadMeasureSamples(testPin, measureSamples, simM);
                            // measureAverage = MATH.Average(measureAverage);
                            VI.ReadMeasureAverage(testPin, measureAverage, simM);
                            if (dumpData)
                            {
                                std::stringstream dataPath;
                                dataPath << "/tmp/FvMvVrf_Range" << HCVI_DcvUtil::MVRanges[vRng] << "_Ch" << chan << "_vForce" << vForce << "V.csv";
                                HCVI_DcvUtil::dumpCapture(measureSamples[SITE_1], dataPath.str().c_str());
                            }
                            if (plotData)
                            {
                                std::stringstream dataPath;
                                std::stringstream plotTitle;
                                dataPath << "/tmp/FvMvVrf_Range" << HCVI_DcvUtil::MVRanges[vRng] << "_Ch" << chan << "_vForce" << vForce << "V_Plot.csv";
                                plotTitle << "MV Range " <<  HCVI_DcvUtil::MVRanges[vRng]  <<  "V Channel " << chan << " Force " << vForce << "V";
                                std::string xAxisLabel = "Sample";
                                std::string yAxisLabel = "Voltage (V)";
                                std::string seriesName = "Channel " + std::to_string(chan);
                                DCV::DcvPlotUtils::plotData(plotTitle.str(), xAxisLabel, yAxisLabel, seriesName, measureSamples[SITE_1], dataPath.str());
                            }
                        }
                        
                        fvError = meterMeasure - vForce;
                        
                        double loLim = vForce - (fabs(vForce) * fvGainSpec + fvOffsetSpec);
                        double hiLim = vForce + (fabs(vForce) * fvGainSpec + fvOffsetSpec);

                        if(plotBowtie && vRng > 1) { // skip 100mV and 1V ranges for FV
                            fvErrorLowLimPlot[vRng - 2][testPoint] = vForce - loLim;
                            fvErrorHighLimPlot[vRng - 2][testPoint] = vForce - hiLim;
                            fvErrorPlot[vRng - 2][pinIdx][testPoint] = fvError;
                        }

                        measureDlogMsg.str("");
                        measureDlogMsg << "Force " << vForce << "V " << "DMM Measure " << HCVI_DcvUtil::MVRanges[vRng] << "V Range (FV Spec)";
                        if(HCVI_DcvUtil::isSim()) {
                            meterMeasure = vForce;
                            measureAverage[SITE_1] = vForce;
                        }
                        int measureDlogId = (vRng * 10000) + (testPoint * 100); 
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

                        if(plotBowtie) {
                            adcLowLimPlot[vRng][testPoint] = vForce - loLim;
                            adcHighLimPlot[vRng][testPoint] = vForce - hiLim;
                            adcPlot[vRng][pinIdx][testPoint] = measureAverage[SITE_1] - vForce;
                        }

                        measureDlogMsg.str("");
                        measureDlogMsg << "Force " << vForce << "V " << "ADC Measure " << HCVI_DcvUtil::MVRanges[vRng] << "V Range (FV + MV Spec)";
        
                        measureDlogId += 10; 
                        testPassed &= GenericDlog::DLog(
                            /* testID   */ measureDlogId,
                            /* slot     */ slot,
                            /* chan     */ chan,
                            /* value    */ measureAverage[SITE_1],
                            /* expected */ vForce,
                            /* loLim    */ loLim,
                            /* hiLim    */ hiLim,
                            /* scaling  */ DCV::DLOG_SCALE_NONE,
                            /* units    */ DCV::DLOG_UNIT_VOLT,
                            /* comment  */ measureDlogMsg.str().c_str(),
                            /* numDigits*/ DCV::DlogDefaultPrecision,
                            /*          */ DCV::STDF_RATIO_LINEAR);

                        double measureVM1DAdj = measureAverage[SITE_1] - fvError;
                        if(HCVI_DcvUtil::isSim())
                            measureVM1DAdj = vForce;
                        loLim = vForce - (fabs(vForce) * mvGainSpec + mvOffsetSpec);
                        hiLim = vForce + (fabs(vForce) * mvGainSpec + mvOffsetSpec);

                        if (plotBowtie) {
                            mvErrorLowLimPlot[vRng][testPoint] = vForce - loLim;
                            mvErrorHighLimPlot[vRng][testPoint] = vForce - hiLim;
                            mvErrorPlot[vRng][pinIdx][testPoint] = measureVM1DAdj - vForce;
                        }

                        measureDlogId += 10;
                        measureDlogMsg.str("");
                        measureDlogMsg << "Force " << vForce << "V " << "ADC Measure Error Adjusted (ADC - FV Error) " << HCVI_DcvUtil::MVRanges[vRng] << "V Range (MV Spec)";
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
                } //vRng loop
            }// verify

            // Set IClamps and IRange to 5uA to avoid triggering hot-switches on the connect to calbus
            VI.SetClampsI(testPin, HCVI_DcvUtil::r5uA, -HCVI_DcvUtil::r5uA);
            VI.SetMeasureIRange(testPin, HCVI_DcvUtil::r5uA);

            CalConnect::connectChanHsLsRelays(testiPin, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS);
            CalConnect::connectBoardGndCalRelay(testiPin);
            CalConnect::disconnectChanHfLfRelays(testiPin, CalConnect::HF_CAL | CalConnect::LF_CAL);
            CalConnect::disconnectChanHsLsRelays(testiPin, CalConnect::HS_CAL | CalConnect::LS_CAL);
            CalConnect::connectBoardCalBusToBackplane(testiPin, CalConnect::CAL_ALL);

            // return back to default IRange/IClamps
            VI.SetMeasureIRange(testPin, HCVI_DcvUtil::r5mA);
            VI.SetClampsI(testPin, HCVI_DcvUtil::r5mA, -HCVI_DcvUtil::r5mA);

            // Disconnect DMM
            g_dcv_meter->DisconnectDVM(slot);
        } // pin iter

        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_BLF", false);
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N", false);
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N", false);
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHS_BHF", false);
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLS_BLF", false);

        if (dcvMode == DCV::calibrate){
            // Write calData to Hw
          Core::Resource allCagePinsRsrc(cageiPins.GetFilteredTesterBusResource());
            for (Core::SlotRsrcIter sItr(allCagePinsRsrc); !sItr.atEnd(); ++sItr) {
                int const slot = sItr.getSlotId();
                //std::cout << "Updating Calstruct for Slot: " << slot << std::endl;
                Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
                if (instr) {
                    HCVICalData &calData(HCVICalData::reference(instr->getInstrInfo()));
                    Core::HWContext::ResourcePusher push(hwc, (*sItr));
                    calData.adc.mv.writeDataToHw(hwc);
                    calData.useDefaults = (0 << HCVICalData::HCVI_FV);
                }
            }
        }
    } // cage iter

    if (dcvMode == DCV::verify && plotBowtie) {
        for(unsigned int vRng = 0; vRng < maxMvRanges; ++vRng) {
        if((selectRange != 0) && (HCVI_DcvUtil::MVRanges[vRng] != selectRange))
            continue;
        // FV Error
        std::stringstream title;
        std::ostringstream path;
        std::string xlabel;
        std::string ylabel;
        if (vRng > 1)
        { // Skip 100mV and 1V ranges
            title << "FVMV Verify " << HCVI_DcvUtil::MVRanges[vRng] << "V Range FV Error";
            path << "/tmp/FVMV_Vrf_Range_" << HCVI_DcvUtil::MVRanges[vRng] << "V_FVError.csv";
            xlabel = "FV (V)";
            ylabel = "FV - DMM (V)";
            DCV::DcvPlotUtils::plotBowTie(title.str(), xlabel, ylabel, names, xAxisDataPlot[vRng], fvErrorLowLimPlot[vRng-2], fvErrorHighLimPlot[vRng-2], fvErrorPlot[vRng-2], path.str());
        }
        // MI Error
        title.str("");
        title << "FVMV Verify " << HCVI_DcvUtil::MVRanges[vRng] << "V Range MV Error";
        path.str("");
        path << "/tmp/FVMV_Vrf_Range_" << HCVI_DcvUtil::MVRanges[vRng] << "V_MVError.csv";
        ylabel.clear();
        ylabel = "FV - ADC - FI Error (A)";
        DCV::DcvPlotUtils::plotBowTie(title.str(), xlabel, ylabel, names, xAxisDataPlot[vRng], mvErrorLowLimPlot[vRng], mvErrorHighLimPlot[vRng], mvErrorPlot[vRng], path.str());
        // ADC Error
        title.str("");
        title << "FVMV Verify " << HCVI_DcvUtil::MVRanges[vRng] << "V Range ADC Error";
        path.str("");
        path << "/tmp/FVMV_Vrf_Range_" << HCVI_DcvUtil::MVRanges[vRng] << "V_ADCError.csv";
        ylabel.clear();
        ylabel = "FV - ADC (A)";
        DCV::DcvPlotUtils::plotBowTie(title.str(), xlabel, ylabel, names, xAxisDataPlot[vRng], adcLowLimPlot[vRng], adcHighLimPlot[vRng], adcPlot[vRng], path.str());
        }
    }

    // Initialize the DMM
    g_dcv_meter->meter_reset();

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
