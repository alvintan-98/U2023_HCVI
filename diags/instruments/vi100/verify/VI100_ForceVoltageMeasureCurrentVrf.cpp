/*************************************************************************\
* (c) Copyright 2024-2024, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_ForceVoltageMeasureCurrentVrf.cpp
//
// Purpose:
// Force Voltage Measure Current verify. 
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "dev/PinGroupFilter.h"
#include "VI100_ForceVoltageMeasureCurrentVrf.h"
#include "config/phx_vi100/VI100Globals.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "testerbus/manager/InstrumentTable.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // for GenericDlog::
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"            // VI100 registers
#include "../common/VI100_Cal_Vrf_TestID_Registry.h"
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

LTXC::DCVAPI::DiagStatus VI100_ForceVoltageMeasureCurrentVrf::Execute(const utl_IPinML& iPins)
{
    struct fvmiStruct
    {
        double iRange;
        double resistor;
        double iClamp;
        double forceV;
        int iRangeIdx;
        int tpIndex;
        
        // Constructor
        fvmiStruct(
            double iRange,
            double resistor,
            double iClamp,
            double forceV,
            int iRangeIdx,
            int tpIndex) :
        iRange(iRange),
        resistor(resistor),
        iClamp(iClamp),
        forceV(forceV),
        iRangeIdx(iRangeIdx),
        tpIndex(tpIndex)
        {} 
    };
    
    std::vector<fvmiStruct> fvmiStructs = {
        // iRange  resistor   iClamp   forceV    iRangeIdx  tpIndex
        // ------  --------  -------- ---------  ---------  -------
        {   5e-6,    100e3,   5.0e-6,     0.50,         1,        1 }, // 5uA
        {   5e-6,    100e3,   5.5e-6,     0.55,         1,        2 }, // 5uA
    };

    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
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
    double selectBWRange = 40000;
    int numTestPoints(3);
    bool doPlots(false);
    bool dumpData(false);
    int nplc(10);
    int meterType(1);
    int calInterval(0);
    std::string limName;

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    DiagSupportLib::GetCharParameter("SelectRange", selectRange);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("SelectBWRange", selectBWRange);
    DiagSupportLib::GetCharParameter("DmmNPLC", nplc);
    DiagSupportLib::GetCharParameter("PlotData", doPlots);
    DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);// numTestPoints default is 5
    DiagSupportLib::GetCharParameter("DumpData", dumpData);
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
    DCV::GenericDlog::useRegistry(VI100_cal_vrf_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    //Initialize the VI100 and DMM
    VI.Initialize(viAPins);
    g_dcv_meter->meter_reset();
    if (nplc == 1)
        g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_1_V, DcvMeter::DCVM_SLOW_RATE, 1E-4);
    else // nplc=10
        g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_1_V, DcvMeter::DCVM_NULL_RATE, 1E-6);
    g_dcv_meter->SetInputResistance(10.0E+09);
        
    VI100_DcvUtil::SafeMode(viAiPins);
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);//all channel
    
    PinGroupFilter filtGrpBy1(viAiPins, 1 );
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    CageIPinMLMap::iterator cageItr;
    for (cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
        int thisCage = (*cageItr).first;//use cage # to know what thctl to control
        const utl_IPinML thisCageiPinML = ((*cageItr).second);//this contains all the pins for this cage
        int thcSlotNum(FIRST_THCTL_SLOT);
        if (thisCage == 1)
            thcSlotNum = SECOND_THCTL_SLOT;
        PinML thisCagePinML = UTL_GetPinMLFromPgid(thisCageiPinML.GetPgid());
        
        PinGroupFilter filtGrpBy1(thisCageiPinML, 1);
        SlotIPinMLMap slotPinGrpBy1Map(filtGrpBy1.SlotPinMLGroupMap());
        int numOfPins = thisCagePinML.GetNumPins();
        int structSize = fvmiStructs.size();
        //std::cout << "structSize: " << structSize << std::endl;
        FloatS3D miPlot(structSize, numOfPins+3, numTestPoints);
        FloatS3D dmmResPlot(structSize, numOfPins+3, numTestPoints);
        FloatS3D miErrorPlot(structSize, numOfPins+3, numTestPoints);
        FloatS3D mvResPlot(structSize, numOfPins+3, numTestPoints);
        std::vector<int> slotVec, chanVec;
        
        for(SlotIPinMLMap::iterator slotItr = slotPinGrpBy1Map.begin(); slotItr!=slotPinGrpBy1Map.end(); slotItr++) {
            utl_IPinML thisSlotiPinML = ((*slotItr).second);//contains all the pins for this slot
            int slotFromCage = (*slotItr).first;
        
            VI100_DcvUtil::SafeMode(thisSlotiPinML);
            // Connect DMM in MV mode
            g_dcv_meter->ConnectDVMVoltage(slotFromCage);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N", true);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N", true);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_DHF", false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLF_DLF", false);
            VI100_DcvUtil::ConnectCalBusToBackplane(thisSlotiPinML, VI100_DcvUtil::HS | VI100_DcvUtil::LS, VI100_DcvUtil::CONNECT);

            int pinCount(0);
            for(utl_IPinMLIter pinItr = thisSlotiPinML.Begin(); !pinItr.End(); ++pinItr, ++pinCount) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel() + 1;
                int seg = (chan - 1) / MAX_CHANNELS_PER_SEGMENT;
                PinML msrPins = UTL_GetPinMLFromPgid((*pinItr).GetPgid());
                utl_IPinML msriPins(UTL_GetInternalPinML(msrPins)); //used later for calculation/dlog iteration

                slotVec.push_back(slot);
                chanVec.push_back(chan);

                Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
                VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));

                // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
                VI.SetClampsI(msrPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                VI.SetMeasureIRange(msrPins, VI100_DcvUtil::r500nA);

                VI100_DcvUtil::ConnectSegmentCalSwitches(msriPins, VI100_DcvUtil::SW_HS_LS, VI100_DcvUtil::CONNECT);
                VI100_DcvUtil::ConnectChannelSwitches(msriPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
                for(auto tp : fvmiStructs) {
                    if((selectRange != 0) && (tp.iRange != selectRange))
                        continue;
                    double meterMeasure = 0.0;
                    double vForce = 0.0;
                    FloatM2D measureVIM2D(msrPins.GetNumPins(), samples*2);
                    FloatM2D iMeasASample(msrPins.GetNumPins(), samples);
                    FloatM2D vMeasASample(msrPins.GetNumPins(), samples);
                    FloatM simM = (float) vForce;
                    double actRes = calData.resistor.accessElement()[tp.iRangeIdx].getD(seg);
                    if(VI100_DcvUtil::isSim())
                        actRes = tp.resistor;

                    VI100_DcvUtil::ConnectVI100CalResistor(msriPins, tp.resistor, VI100_DcvUtil::CONNECT);
                    VI.SetBandwidth(msrPins, selectBWRange);
                    VI.SetMeasureSamples(msrPins, samples);
                    VI.SetTimeout(samples * 5e-6 * 1.25);
                    stringstream limitName;
                    double fvOffsetSpec = 0.0;
                    double fvGainSpec = 0.0;
                    double miOffsetSpec = 0.0;
                    double miGainSpec = 0.0;
                    double mvOffsetSpec = 0.0;
                    double mvGainSpec = 0.0;
                    double dummyVar(0.0);
                    std::stringstream measureDlogMsg;
                    limitName.str("");
                    limitName << "FvOffsetSpec_" << VI100_DcvUtil::FVRanges[0] << "V" << limName;
                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fvOffsetSpec, 0.0, 0.0, 0.0);
                    limitName.str("");
                    limitName << "FvGainSpec" << limName;
                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fvGainSpec, 0.0, 0.0, 0.0);
                    limitName.str("");
                    limitName << "MIOffsetSpec_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) << limName;
                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miOffsetSpec, 0.0, 0.0, 0.0);
                    limitName.str("");
                    limitName << "MIGainSpec" << limName; 
                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miGainSpec, 0.0, 0.0, 0.0);
                    limitName.str("");
                    limitName << "MvOffsetSpec_1.25V" << limName;
                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, mvOffsetSpec, 0.0, 0.0, 0.0);
                    limitName.str("");
                    limitName << "MvGainSpec" << limName; 
                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, mvGainSpec, 0.0, 0.0, 0.0);
                    
                    for(int testPoint = 0; testPoint < numTestPoints; ++testPoint) {
                        vForce = -tp.forceV + testPoint * (tp.forceV * 2 / (numTestPoints - 1));
                        // Adjust the vForce based on the calibrated load resistor
                        double vForceAdj = vForce * actRes / tp.resistor;

                        VI.Force(msrPins, VI_FORCE_V, vForceAdj, VI100_DcvUtil::r2p5V, tp.iRange, tp.iClamp, -tp.iClamp, UTL_VOID);
                        VI.SetMeasureVRange(msrPins, 1.25);                                                    
                        VI.Gate(msrPins, VI_GATE_ON);
#ifdef DEBUG_DELAY
                        Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif
                        VI.ClearMeasurements(msrPins);
                        g_dcv_meter->make_meter_measurement(meterMeasure);
                        VI.StartMeasure(msrPins, VI_MEASURE_V_I, VI_MEASURE_SAMPLES, VI100_DcvUtil::r1p25V, samples, UTL_VOID, 1);
                        VI.Wait(msrPins);
                        VI.ReadMeasureSamples(msrPins, measureVIM2D, simM);
                        VP.Pick(measureVIM2D[SITE_1][0], 0, 2, vMeasASample[SITE_1][0], 0, 1, samples);
                        VP.Pick(measureVIM2D[SITE_1][0], 1, 2, iMeasASample[SITE_1][0], 0, 1, samples);
                        if(dumpData) {
                            std::stringstream dumpDataPath;
                            dumpDataPath << "/tmp/MIData_" << tp.tpIndex << "_" << testPoint << ".csv"; 
                            VI100_DcvUtil::DumpCapture(iMeasASample[SITE_1][0], dumpDataPath.str().c_str());
                            dumpDataPath.str("");
                            dumpDataPath << "/tmp/MVData_" << tp.tpIndex << "_" << testPoint << ".csv"; 
                            VI100_DcvUtil::DumpCapture(vMeasASample[SITE_1][0], dumpDataPath.str().c_str());
                        }
                        double measVAvg = MATH.Average(vMeasASample[SITE_1][0]);
                        double measIAvg = MATH.Average(iMeasASample[SITE_1][0]);

                        double actualValue = meterMeasure / actRes;
                        double miError = actualValue - measIAvg;
                        double miValue = measVAvg / actRes;

                        if(verbose) {
                            std::cout << "vForceAdj: " << vForceAdj << std::endl;
                            std::cout << "meterMeasure: " << meterMeasure << std::endl;
                            std::cout << "actRes: " << actRes << std::endl;
                            std::cout << "actualValue = meterMeasure / actRes: " << actualValue << std::endl;
                            std::cout << "measIAvg: " << measIAvg << std::endl;
                            std::cout << "miError = actualValue - measIAvg: " << miError << std::endl;
                            std::cout << "measVAvg: " << measVAvg << std::endl;
                            std::cout << "miValue = measVAvg / actRes: " << miValue << std::endl;
                        }
                        
                        double loLim = vForce / tp.resistor - (fabs(vForce) * fvGainSpec + fvOffsetSpec) / tp.resistor - (fabs(vForce / tp.resistor) * miGainSpec + miOffsetSpec);
                        double hiLim = vForce / tp.resistor + (fabs(vForce) * fvGainSpec + fvOffsetSpec) / tp.resistor + (fabs(vForce / tp.resistor) * miGainSpec + miOffsetSpec);
                        double expectedValue(0.0);
                        expectedValue = vForce / tp.resistor;
                        int measureDlogId = tp.tpIndex * 100 + 100 + testPoint * 10 + 10;
                        measureDlogMsg.str("");
                        measureDlogMsg << "Force " << vForce << "V / ADC MI / " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) << " Range";
                        if(VI100_DcvUtil::isSim())
                            measIAvg = expectedValue;
                        testPassed &= GenericDlog::DLog(
                            /* testID   */ measureDlogId,
                            /* slot     */ slot,
                            /* chan     */ chan,
                            /* value    */ measIAvg,
                            /* expected */ expectedValue,
                            /* loLim    */ loLim,
                            /* hiLim    */ hiLim,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_AMP,
                            /* comment  */ measureDlogMsg.str().c_str(),
                            /* numDigits*/ DCV::DlogDefaultPrecision,
                            /*          */ DCV::STDF_RATIO_LINEAR);

                        if (doPlots) {
                            miPlot[tp.tpIndex - 1][1][testPoint] = expectedValue - loLim;
                            miPlot[tp.tpIndex - 1][2][testPoint] = expectedValue - hiLim;
                            miPlot[tp.tpIndex - 1][3+pinCount][testPoint] = vForce / tp.resistor - measIAvg;
                            if (pinCount == 0) {
                                miPlot[tp.tpIndex - 1][0][testPoint] = vForce;
                                dmmResPlot[tp.tpIndex - 1][0][testPoint] = vForce;
                                miErrorPlot[tp.tpIndex - 1][0][testPoint] = vForce;
                                mvResPlot[tp.tpIndex - 1][0][testPoint] = vForce;
                            }
                        }
                        expectedValue = vForce / tp.resistor;
                        measureDlogMsg.str("");
                        measureDlogMsg << "Force " << vForce << "V / " << "DMM/Res / " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) << " Range";
                        if(VI100_DcvUtil::isSim())
                            actualValue = expectedValue;
                        loLim = (vForce / tp.resistor) - ((fabs(vForce) * fvGainSpec + fvOffsetSpec) / tp.resistor);
                        hiLim = (vForce / tp.resistor) + ((fabs(vForce) * fvGainSpec + fvOffsetSpec) / tp.resistor);
                        measureDlogId += 1;
                        testPassed &= GenericDlog::DLog(
                            /* testID   */ measureDlogId,
                            /* slot     */ slot,
                            /* chan     */ chan,
                            /* value    */ actualValue,
                            /* expected */ expectedValue,
                            /* loLim    */ loLim,
                            /* hiLim    */ hiLim,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_AMP,
                            /* comment  */ measureDlogMsg.str().c_str(),
                            /* numDigits*/ DCV::DlogDefaultPrecision,
                            /*          */ DCV::STDF_RATIO_LINEAR);
                        
                        if (doPlots) {
                            dmmResPlot[tp.tpIndex - 1][1][testPoint] = expectedValue - loLim;
                            dmmResPlot[tp.tpIndex - 1][2][testPoint] = expectedValue - hiLim;
                            dmmResPlot[tp.tpIndex - 1][3+pinCount][testPoint] = vForce / tp.resistor - actualValue;
                        }

                        expectedValue = 0.0;
                        measureDlogMsg.str("");
                        measureDlogMsg << "Force " << vForce << "V / " << "ADC MI Error Adjusted (DMM - ADC) / " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) << " Range";
                        if(VI100_DcvUtil::isSim())
                            miError = expectedValue;
                        loLim = - (fabs(vForce / tp.resistor) * miGainSpec + miOffsetSpec);
                        hiLim = (fabs(vForce / tp.resistor) * miGainSpec + miOffsetSpec);
                        measureDlogId += 1;
                        testPassed &= GenericDlog::DLog(
                            /* testID   */ measureDlogId,
                            /* slot     */ slot,
                            /* chan     */ chan,
                            /* value    */ miError,
                            /* expected */ expectedValue,
                            /* loLim    */ loLim,
                            /* hiLim    */ hiLim,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_AMP,
                            /* comment  */ measureDlogMsg.str().c_str(),
                            /* numDigits*/ DCV::DlogDefaultPrecision,
                            /*          */ DCV::STDF_RATIO_LINEAR);
                        
                        if (doPlots) {
                            miErrorPlot[tp.tpIndex - 1][1][testPoint] = expectedValue - loLim;
                            miErrorPlot[tp.tpIndex - 1][2][testPoint] = expectedValue - hiLim;
                            miErrorPlot[tp.tpIndex - 1][3+pinCount][testPoint] = miError;
                        }
                        expectedValue = vForce / tp.resistor;
                        measureDlogMsg.str("");
                        measureDlogMsg << "Force " << vForce << "V / " << "ADC MV/Res / " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) << " Range";
                        if(VI100_DcvUtil::isSim())
                            miValue = expectedValue;
                        loLim = vForce / tp.resistor - (fabs(vForce) * fvGainSpec + fvOffsetSpec) / tp.resistor - (fabs(vForce) * mvGainSpec + mvOffsetSpec) / tp.resistor;
                        hiLim = vForce / tp.resistor + (fabs(vForce) * fvGainSpec + fvOffsetSpec) / tp.resistor + (fabs(vForce) * mvGainSpec + mvOffsetSpec) / tp.resistor;
                        measureDlogId += 1;
                        testPassed &= GenericDlog::DLog(
                            /* testID   */ measureDlogId,
                            /* slot     */ slot,
                            /* chan     */ chan,
                            /* value    */ miValue,
                            /* expected */ expectedValue,
                            /* loLim    */ loLim,
                            /* hiLim    */ hiLim,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_AMP,
                            /* comment  */ measureDlogMsg.str().c_str(),
                            /* numDigits*/ DCV::DlogDefaultPrecision,
                            /*          */ DCV::STDF_RATIO_LINEAR);

                        if (doPlots) {
                            mvResPlot[tp.tpIndex - 1][1][testPoint] = expectedValue - loLim;
                            mvResPlot[tp.tpIndex - 1][2][testPoint] = expectedValue - hiLim;
                            mvResPlot[tp.tpIndex - 1][3+pinCount][testPoint] = vForce / tp.resistor - miValue;
                        }
                        VI.ForceV(msrPins, 0.0);
                    }
                    VI.Gate(msrPins, VI_GATE_OFF_LOZ);
                    // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
                    VI.SetClampsI(msrPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                    VI.SetMeasureIRange(msrPins, VI100_DcvUtil::r500nA);
                    VI100_DcvUtil::ConnectVI100CalResistor(msriPins, tp.resistor, VI100_DcvUtil::DISCONNECT);
                }
                VI100_DcvUtil::ConnectChannelSwitches(msriPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
                VI100_DcvUtil::ConnectSegmentCalSwitches(msriPins, VI100_DcvUtil::SW_HS_LS, VI100_DcvUtil::DISCONNECT);
            } // pinItr
            VI100_DcvUtil::SafeMode(thisSlotiPinML);
            VI100_DcvUtil::ConnectKelvinSwitches(thisSlotiPinML, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
            VI100_DcvUtil::ConnectCalBusToBackplane(thisSlotiPinML, VI100_DcvUtil::HS | VI100_DcvUtil::LS, VI100_DcvUtil::DISCONNECT);
            // Disconnect DMM
            g_dcv_meter->DisconnectDVM(slotFromCage);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_BLF", false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N", false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N", false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHS_BHF", false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLS_BLF", false);
        } // slotItr
        if (doPlots) {
            for(auto tp : fvmiStructs) {
                //mi
                std::stringstream outFileName;
                std::string chanNum;
                outFileName << "/tmp/FVMI_Vrf_MI_" << std::setprecision(1) << Cosmos::AmperageValue(tp.iClamp);
                StringS1D headers(numOfPins+3);
                headers[0] = "MI (A)";
                headers[1] = "LoLim";
                headers[2] = "HiLim";

                int chanOffset(3);
                for (unsigned int index = 0; index < slotVec.size(); ++index, ++chanOffset) {
                    chanNum = "Slot"+std::to_string(slotVec[index])+"_Ch"+std::to_string(chanVec[index]);
                    headers[chanOffset] = chanNum.c_str();
                }
                VI100_DcvUtil::WriteSVArray(miPlot[tp.tpIndex - 1], headers, outFileName.str(), "\t");
                std::string cmd = VI100_DcvUtil::composePlotCmd(miPlot[tp.tpIndex - 1], outFileName.str(), 0 /*lines*/, headers);
                std::ostringstream buff;
                buff << "FVMI Vrf FV " << tp.forceV << "V MI " << std::setprecision(2) << Cosmos::AmperageValue(tp.iClamp);
                VI100_DcvUtil::xyPlot(cmd.c_str(),
                    outFileName.str().c_str(),
                    "FV (V)",            // x-axis label
                    "MI (A)",            // y-axis label
                    buff.str().c_str(),  // title
                    false,               // logarithmic scale for X
                    false,               // logarithmic scale for Y
                    0,                   // X-min
                    0,                   // X-max
                    0,                   // Y-min
                    0,                   // Y-Max
                    "",                  // Y2 label
                    false,               // noPersist
                    0,                   // Y2-min
                    0,                   // Y2-max
                    true,                //Autoscale X
                    true);               // Autoscale Y

                //dmm
                outFileName.str("");
                outFileName << "/tmp/FVMI_Vrf_Dmm_" << std::setprecision(1) << Cosmos::AmperageValue(tp.iClamp);
                headers[0] = "DMM/CalRes (A)";
                headers[1] = "LoLim";
                headers[2] = "HiLim";

                VI100_DcvUtil::WriteSVArray(dmmResPlot[tp.tpIndex - 1], headers, outFileName.str(), "\t");
                cmd.clear();
                cmd = VI100_DcvUtil::composePlotCmd(dmmResPlot[tp.tpIndex - 1], outFileName.str(), 0 /*lines*/, headers);
                buff.str("");
                buff << "FVMI Vrf FV " << tp.forceV << "V DMM/CalRes " << std::setprecision(2) << Cosmos::AmperageValue(tp.iClamp);
                VI100_DcvUtil::xyPlot(cmd.c_str(),
                    outFileName.str().c_str(),
                    "FV (V)",            // x-axis label
                    "DMM/CalRes (A)",    // y-axis label
                    buff.str().c_str(),  // title
                    false,               // logarithmic scale for X
                    false,               // logarithmic scale for Y
                    0,                   // X-min
                    0,                   // X-max
                    0,                   // Y-min
                    0,                   // Y-Max
                    "",                  // Y2 label
                    false,               // noPersist
                    0,                   // Y2-min
                    0,                   // Y2-max
                    true,                //Autoscale X
                    true);               // Autoscale Y
                
                //mi error(DMM/CalRes - MI)
                outFileName.str("");
                outFileName << "/tmp/FVMI_Vrf_Error_" << std::setprecision(1) << Cosmos::AmperageValue(tp.iClamp);
                headers[0] = "DMM/CalRes - MI (A)";
                headers[1] = "LoLim";
                headers[2] = "HiLim";

                VI100_DcvUtil::WriteSVArray(miErrorPlot[tp.tpIndex - 1], headers, outFileName.str(), "\t");
                cmd.clear();
                cmd = VI100_DcvUtil::composePlotCmd(miErrorPlot[tp.tpIndex - 1], outFileName.str(), 0 /*lines*/, headers);
                buff.str("");
                buff << "FVMI Vrf FV " << tp.forceV << "V DMM/CalRes - MI " << std::setprecision(2) << Cosmos::AmperageValue(tp.iClamp);
                VI100_DcvUtil::xyPlot(cmd.c_str(),
                    outFileName.str().c_str(),
                    "FV (V)",            // x-axis label
                    "DMM/CalRes - MI (A)",    // y-axis label
                    buff.str().c_str(),  // title
                    false,               // logarithmic scale for X
                    false,               // logarithmic scale for Y
                    0,                   // X-min
                    0,                   // X-max
                    0,                   // Y-min
                    0,                   // Y-Max
                    "",                  // Y2 label
                    false,               // noPersist
                    0,                   // Y2-min
                    0,                   // Y2-max
                    true,                //Autoscale X
                    true);               // Autoscale Y

                //mv/Res
                outFileName.str("");
                outFileName << "/tmp/FVMI_Vrf_MV_" << std::setprecision(1) << Cosmos::AmperageValue(tp.iClamp);
                headers[0] = "MV/CalRes (A)";
                headers[1] = "LoLim";
                headers[2] = "HiLim";

                VI100_DcvUtil::WriteSVArray(mvResPlot[tp.tpIndex - 1], headers, outFileName.str(), "\t");
                cmd.clear();
                cmd = VI100_DcvUtil::composePlotCmd(mvResPlot[tp.tpIndex - 1], outFileName.str(), 0 /*lines*/, headers);
                buff.str("");
                buff << "FVMI Vrf FV " << tp.forceV << "V MV/CalRes " << std::setprecision(2) << Cosmos::AmperageValue(tp.iClamp);
                VI100_DcvUtil::xyPlot(cmd.c_str(),
                    outFileName.str().c_str(),
                    "FV (V)",            // x-axis label
                    "MV/CalRes (A)",     // y-axis label
                    buff.str().c_str(),  // title
                    false,               // logarithmic scale for X
                    false,               // logarithmic scale for Y
                    0,                   // X-min
                    0,                   // X-max
                    0,                   // Y-min
                    0,                   // Y-Max
                    "",                  // Y2 label
                    false,               // noPersist
                    0,                   // Y2-min
                    0,                   // Y2-max
                    true,                //Autoscale X
                    true);               // Autoscale Y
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

    // Initialize the DMM
    VI.Initialize(viAPins);
    g_dcv_meter->meter_reset();

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_ForceVoltageMeasureCurrentVrf::TaskCleanup(const utl_IPinML& iPins)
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
