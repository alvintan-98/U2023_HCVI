/*************************************************************************\
* (c) Copyright 2022-2024, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_ForceCurrentMeasureCurrentRangingAndFullScaleLevel.cpp
//
// Purpose:
// Force Current Measure Current Ranging And Full Scale check for EDVT.
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "dev/PinGroupFilter.h"
#include "VI100_ForceCurrentMeasureCurrentRangingAndFullScaleLevel.h"
#include "config/phx_vi100/VI100Globals.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "testerbus/manager/InstrumentTable.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // for GenericDlog::
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"            // VI100 registers
#include "../check/VI100_Check_TestID_Registry.h"
#include "../common/VI100_DiagUtil.h"
#include "support_lib/vi100/config/vi100CalData.h"
#include "DcvMeter.h"
#include "UnisonDiag.h"
#include "include/DCVBase.h"
#include "cosmlib/numeric/EngValue.h"
#include "dev/UTLPropertyManager.h"
#include "support_lib/vi100/config/vi100ConfigSupport.h"


using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace std;
using namespace DCV;
using namespace DCVAPI;
using namespace LTXC::PHX_VI100::SEG1::VIC;
using namespace LTXC::VI100_SUP_LIB;

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_ForceCurrentMeasureCurrentRangingAndFullScaleLevel::Execute(const utl_IPinML& iPins)
{
    struct fimiStruct
    {
        int testID;
        double iForce;
        double preIForce;
        int resIdx;
        double iForceRange;
        double iForceLsb;
        double iMeasureRange;
        double iMeasureLsb;
        double overhead;
        
        // Constructor
        fimiStruct(
            int testID,
            double iForce,
            double preIForce,
            int resIdx,
            double iForceRange,
            double iForceLsb,
            double iMeasureRange,
            double iMeasureLsb,
            double overhead) :
        testID(testID),
        iForce(iForce),
        preIForce(preIForce),
        resIdx(resIdx),
        iForceRange(iForceRange),
        iForceLsb(iForceLsb),
        iMeasureRange(iMeasureRange),
        iMeasureLsb(iMeasureLsb),
        overhead(overhead)
        {} 
    };
    
    std::vector<fimiStruct> fimiStructs = {
        // testID  iForce    preIForce  resIdx     iForceRange               iForceLsb               iMeasureRange             iMeasureLsb            overhead
        // ------ ---------  ---------  ------  ---------------------  -------------------------   --------------------  ----------------------------   --------
        {      1,  250e-3,        64,    6,    VI100_DcvUtil::r500mA,  FI_REF_SET_VAL_LSB_arr[6],  VI100_DcvUtil::r500mA, DIG_MI_DATA_DATA_LSB_arr[6],     27.59},
        {      2,   25e-3,        64,    5,     VI100_DcvUtil::r50mA,  FI_REF_SET_VAL_LSB_arr[5],   VI100_DcvUtil::r50mA, DIG_MI_DATA_DATA_LSB_arr[5],     27.59},
        {      3,  2.5e-3,        32,    4,      VI100_DcvUtil::r5mA,  FI_REF_SET_VAL_LSB_arr[4],    VI100_DcvUtil::r5mA, DIG_MI_DATA_DATA_LSB_arr[4],     27.59},
        {      4,  250e-6,      12.5,    3,    VI100_DcvUtil::r500uA,  FI_REF_SET_VAL_LSB_arr[3],  VI100_DcvUtil::r500uA, DIG_MI_DATA_DATA_LSB_arr[3],     27.59},
        {      5,   25e-6,       6.4,    2,     VI100_DcvUtil::r50uA,  FI_REF_SET_VAL_LSB_arr[2],   VI100_DcvUtil::r50uA, DIG_MI_DATA_DATA_LSB_arr[2],     27.59},
        {      6,  2.5e-6,       3.2,    1,      VI100_DcvUtil::r5uA,  FI_REF_SET_VAL_LSB_arr[1],    VI100_DcvUtil::r5uA, DIG_MI_DATA_DATA_LSB_arr[1],     27.59},
        {      7,  250e-9,       1.6,    0,    VI100_DcvUtil::r500nA,  FI_REF_SET_VAL_LSB_arr[0],  VI100_DcvUtil::r500nA, DIG_MI_DATA_DATA_LSB_arr[0],     27.59},
        {      8, -250e-3,       -48,    6,    VI100_DcvUtil::r500mA,  FI_REF_SET_VAL_LSB_arr[6],  VI100_DcvUtil::r500mA, DIG_MI_DATA_DATA_LSB_arr[6],     27.59},
        {      9,  -25e-3,       -32,    5,     VI100_DcvUtil::r50mA,  FI_REF_SET_VAL_LSB_arr[5],   VI100_DcvUtil::r50mA, DIG_MI_DATA_DATA_LSB_arr[5],     27.59},
        {     10, -2.5e-3,     -12.5,    4,      VI100_DcvUtil::r5mA,  FI_REF_SET_VAL_LSB_arr[4],    VI100_DcvUtil::r5mA, DIG_MI_DATA_DATA_LSB_arr[4],     27.59},
        {     11, -250e-6,      -6.4,    3,    VI100_DcvUtil::r500uA,  FI_REF_SET_VAL_LSB_arr[3],  VI100_DcvUtil::r500uA, DIG_MI_DATA_DATA_LSB_arr[3],     27.59},
        {     12,  -25e-6,      -3.2,    2,     VI100_DcvUtil::r50uA,  FI_REF_SET_VAL_LSB_arr[2],   VI100_DcvUtil::r50uA, DIG_MI_DATA_DATA_LSB_arr[2],     27.59},
        {     13, -2.5e-6,      -1.6,    1,      VI100_DcvUtil::r5uA,  FI_REF_SET_VAL_LSB_arr[1],    VI100_DcvUtil::r5uA, DIG_MI_DATA_DATA_LSB_arr[1],     27.59},
        {     14, -250e-9,      -1.6,    0,    VI100_DcvUtil::r500nA,  FI_REF_SET_VAL_LSB_arr[0],  VI100_DcvUtil::r500nA, DIG_MI_DATA_DATA_LSB_arr[0],     27.59},
    };
    
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    VI.EnableAutomaticRails(viAPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
#if 1 // Turn off Active Settle
    for (Core::SegmentRsrcIter segItr(allPinsRsrc); !segItr.atEnd(); ++segItr) {
      reg.setResource(*segItr);
      reg.write(ACT_SETTLE, ACT_SETTLE_VAL_WE);
    }
#endif
#endif

    bool testPassed = true;
    int verbose = 0;
    int samples = 0;
    double selectRange = 0.0;
    double selectBWRange = 5000;

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("SelectRange", selectRange);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("SelectBWRange", selectBWRange);
    
    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Dump measure data to csv file
    auto dataPath = "/tmp";
    std::stringstream filePath;
    filePath << dataPath << "/ForceCurrentMeasureCurrentRangingAndFullScaleLevel.csv";
    std::ofstream myFile;
    // Map to csv file column: MIcode_FS1 (hex) | MIcode_FS2 (hex)
    std::vector<int> miFS1DataHexVec, miFS2DataHexVec;
    // Map to csv file column: calibratedResistorVal | Ipos_fs1 (floating point) | Ipos_fs2 (floating point)
    std::vector<double> calResistorVal, iPosFS1Vec, iPosFS2Vec;

    myFile.open(filePath.str());
    myFile << "Calibrated Resistor Value, Ipos_fs1 (floating point), Ipos_fs2 (floating point), MIcode_FS1 (dec), MIcode_FS2 (dec)" << std::endl;
    myFile.close();
    
    //Initialize the VI100 and DMM
    VI.Initialize(viAPins);
    g_dcv_meter->meter_reset();
        
    VI100_DcvUtil::SafeMode(viAiPins);
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);//all channel
    
    PinGroupFilter filtGrpBy1(viAiPins, 1);
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());	
    CageIPinMLMap::iterator cageItr;
    for (cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
        int thisCage = (*cageItr).first;//use cage # to know what thctl to control
        const utl_IPinML thisCageiPinML = ((*cageItr).second);//this contains all the pins for this cage
        int thcSlotNum(FIRST_THCTL_SLOT);
        if(thisCage == 1)
            thcSlotNum = SECOND_THCTL_SLOT;
        
        VI100_DcvUtil::getAPins(thisCageiPinML, viAPins, viAiPins);

        for(utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel() + 1;
            int segIdx = (chan - 1) / MAX_CHANNELS_PER_SEGMENT;
            PinML msrPins = UTL_GetPinMLFromPgid((*pinItr).GetPgid());

            utl_IPinML msriPins(UTL_GetInternalPinML(msrPins)); //used later for calculation/dlog iteration
            
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
            VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
            
            g_dcv_meter->ConnectDVMVoltage(slot);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N",  true);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N",  true);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_DHF",  false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLF_DLF",  false);
            VI100_DcvUtil::ConnectCalBusToBackplane(msriPins, VI100_DcvUtil::HS | VI100_DcvUtil::LS, VI100_DcvUtil::CONNECT);
            VI100_DcvUtil::ConnectSegmentCalSwitches(msriPins, VI100_DcvUtil::SW_HS_LS, VI100_DcvUtil::CONNECT);
            VI100_DcvUtil::ConnectChannelSwitches(msriPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);

            for(auto tp : fimiStructs) {
                if((selectRange != 0) && (tp.iForceRange != selectRange))
                    continue;
                double meterMeasure1 = 0.0;
                double meterMeasure2 = 0.0;
                double iForce = 0.0;

                g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_1_V, DcvMeter::DCVM_SLOW_RATE, 1E-5);
                    
                // Program DMM input resistance to 10 GOhms
                g_dcv_meter->SetInputResistance(10.0E+09);
                VI100_DcvUtil::ConnectVI100CalResistor(msriPins, VI100_DcvUtil::CALResistor[tp.resIdx], VI100_DcvUtil::CONNECT);
                double realRes = calData.resistor.getElement()[tp.resIdx].getD(segIdx);
                calResistorVal.push_back(realRes);
                VI.Gate(msrPins, VI_GATE_OFF_LOZ);
                VI.SetBandwidth(msrPins, selectBWRange);
                VI.SetMeasureSamples(msrPins, samples);
                VI.SetClampsI(msrPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
                VI.SetMeasureIRange(msrPins, tp.iMeasureRange);
                Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
                VI.SetClampsI(msrPins, tp.iMeasureRange, -tp.iMeasureRange);
                VI.SetMeasureVRange(msrPins, VI100_DcvUtil::r1p25V);
                double fiTol = 0.0;
                double dummyVar(0.0);
                std::stringstream measureDlogMsg;
                DiagSupportLib::GetTaskLimits("FiTolerance", dummyVar, dummyVar, fiTol, 0.0, 0.0, 0.0);
                
                FloatM1D measureI1M1D(msrPins.GetNumPins());
                FloatM1D measureI2M1D(msrPins.GetNumPins());
                FloatM1D measureI3M1D(msrPins.GetNumPins());
                FloatM simM = (float) tp.iForce;
                
                VI.Force(msrPins, VI_FORCE_I, 0, tp.iForceRange, 0.7, -0.7);
                //VI.SetMeasureVRange(msrPins, tp.vMeasureRange);
                int fiData1(0);
                fiData1 = tp.iForce / tp.iForceLsb;
                iForce = tp.iForce;
                reg.setResource(msriPins.GetFilteredTesterBusResource());
                reg.write(FI_REF, fiData1);
                VI.Gate(msrPins, VI_GATE_ON);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif
                g_dcv_meter->make_meter_measurement(meterMeasure1);
                VI.MeasureIAverage(msrPins, measureI1M1D, simM);
                if(verbose == 2)
                    std::cout << measureI1M1D[SITE_1][0] << std::endl;
                int digMiDataRead1(0);
                reg.setResource(msriPins.GetFilteredTesterBusResource());
                digMiDataRead1 = reg.read(DIG_MI_DATA);
                if(digMiDataRead1 & 0x40000000) {
                    measureI1M1D[SITE_1][0] = (((~digMiDataRead1 & 0x7fffffff)+1) * tp.iMeasureLsb) / (samples) * (-1);
                    digMiDataRead1 = (0x7fffffff - ((~digMiDataRead1 & 0x7fffffff)+1) / samples);
                }
                else {
                    measureI1M1D[SITE_1][0] = ((digMiDataRead1 & 0x7fffffff) * tp.iMeasureLsb) / (samples);
                    digMiDataRead1 = digMiDataRead1 / samples;
                }
                miFS1DataHexVec.push_back(digMiDataRead1);
                double loLim = (iForce - (tp.iForceRange * fiTol)) * VI100_DcvUtil::CALResistor[tp.resIdx];
                double hiLim = (iForce + (tp.iForceRange * fiTol)) * VI100_DcvUtil::CALResistor[tp.resIdx];
                double expectdValue(0.0);
                measureDlogMsg.str("");
                //measureDlogMsg << "Force " << iForce << std::hex << "A 0x" << (fiData1 & 0xFFFF) << " DMM Measure";
                measureDlogMsg << "Force " << std::setprecision(3) << Cosmos::AmperageValue(iForce) << std::hex 
                << " 0x" << (fiData1 & 0xFFFF) << " FI Range " << std::setprecision(1) << Cosmos::AmperageValue(tp.iForceRange) 
                << " Rload " << realRes << " Ohm DMM";
                if(VI100_DcvUtil::isSim()) {
                    meterMeasure1 = iForce * realRes;
                    measureI1M1D[SITE_1] = iForce;
                }
                expectdValue = iForce * VI100_DcvUtil::CALResistor[tp.resIdx];
                int measureDlogId = 10000 * tp.testID; 
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ meterMeasure1,
                    /* expected */ expectdValue,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ measureDlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                    
                iPosFS1Vec.push_back(meterMeasure1/realRes);
                    
                loLim = iForce - (tp.iForceRange * fiTol);
                hiLim = iForce + (tp.iForceRange * fiTol);
                expectdValue = iForce;
                measureDlogMsg.str("");
                measureDlogMsg << "Force " << std::setprecision(3) << Cosmos::AmperageValue(iForce) << std::hex 
                << " 0x" << (fiData1 & 0xFFFF) << " ADC Measure" << std::hex << " 0x" << (digMiDataRead1 & 0xFFFF);
                measureDlogId += 10;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ measureI1M1D[SITE_1][0],
                    /* expected */ expectdValue,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_AMP,
                    /* comment  */ measureDlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                
                int fiData2(0);
                fiData2 = tp.iForce * 1.1 / tp.iForceLsb;
                iForce = tp.iForce * 1.1;
                
                reg.setResource(msriPins.GetFilteredTesterBusResource());
                reg.write(FI_REF, fiData2);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif
                g_dcv_meter->make_meter_measurement(meterMeasure2);
                VI.MeasureIAverage(msrPins, measureI2M1D, simM);
                if(verbose == 2)
                    std::cout << measureI2M1D[SITE_1][0] << std::endl;
                int digMiDataRead2(0);
                reg.setResource(msriPins.GetFilteredTesterBusResource());
                digMiDataRead2 = reg.read(DIG_MI_DATA);
                if(digMiDataRead2 & 0x40000000) {
                    measureI2M1D[SITE_1][0] = (((~digMiDataRead2 & 0x7fffffff)+1) * tp.iMeasureLsb) / (samples) * (-1);
                    digMiDataRead2 = (0x7fffffff - ((~digMiDataRead2 & 0x7fffffff)+1) / samples);
                }
                else {
                    measureI2M1D[SITE_1][0] = ((digMiDataRead2 & 0x7fffffff) * tp.iMeasureLsb) / (samples);
                    digMiDataRead2 = digMiDataRead2 / samples;
                }
                miFS2DataHexVec.push_back(digMiDataRead2);
                loLim = (iForce - (tp.iForceRange * fiTol)) * VI100_DcvUtil::CALResistor[tp.resIdx];
                hiLim = (iForce + (tp.iForceRange * fiTol)) * VI100_DcvUtil::CALResistor[tp.resIdx];
                
                measureDlogMsg.str("");
                //measureDlogMsg << "Force " << iForce << std::hex << "A 0x" << (fiData2 & 0xFFFF) << " DMM Measure";
                measureDlogMsg << "Force " << std::setprecision(3) << Cosmos::AmperageValue(iForce) << std::hex 
                << " 0x" << (fiData2 & 0xFFFF) << " FI Range " << std::setprecision(1) << Cosmos::AmperageValue(tp.iForceRange) 
                << " Rload " << realRes << " Ohm DMM";
                if(VI100_DcvUtil::isSim()) {
                    meterMeasure2 = iForce * realRes;
                    measureI2M1D[SITE_1] = iForce;
                }
                expectdValue = iForce * VI100_DcvUtil::CALResistor[tp.resIdx];
                measureDlogId += 10;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ meterMeasure2,
                    /* expected */ expectdValue,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ measureDlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                    
                iPosFS2Vec.push_back(meterMeasure2/realRes);
                
                loLim = iForce - (tp.iForceRange * fiTol);
                hiLim = iForce + (tp.iForceRange * fiTol);
                expectdValue = iForce;
                measureDlogMsg.str("");
                measureDlogMsg << "Force " << std::setprecision(3) << Cosmos::AmperageValue(iForce) << std::hex 
                << " 0x" << (fiData2 & 0xFFFF) << " ADC Measure" << std::hex << " 0x" << (digMiDataRead2 & 0xFFFF);
                measureDlogId += 10;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ measureI2M1D[SITE_1][0],
                    /* expected */ expectdValue,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_AMP,
                    /* comment  */ measureDlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                
                double miLsb = ((meterMeasure1 - meterMeasure2) / realRes) / ((digMiDataRead1 - digMiDataRead2));
                double fiLsb(0.0);
                double intercept(0.0);
                if(tp.iForce > 0) {
                    fiLsb = ((meterMeasure2 - meterMeasure1) / realRes) / ((fiData2 - fiData1));
                    intercept = (meterMeasure2 / realRes) - miLsb * digMiDataRead2;
                }
                else {
                    fiLsb = ((meterMeasure2 - meterMeasure1) / realRes) / ((fiData2 - fiData1));
                    intercept = (meterMeasure2 / realRes) - miLsb * (-1 * ((~digMiDataRead2 & 0x7fffffff)+1));
                }
                int code = (((((pow(2,16) - 1 -10) * miLsb + intercept) / miLsb - pow(2, 16 - 1)) * miLsb)) / tp.iForceLsb;
                int miFsr = code * tp.iForceLsb / miLsb;
                double inteceptPercent = (miFsr * miLsb / tp.iMeasureRange - 1) * 100; 
                double overhead = (code * tp.iForceLsb / tp.iForceRange - 1) * 100;
                if(verbose) {
                    std::cout << "realRes:" << realRes << std::endl;
                    std::cout << "miLsb:" << miLsb << std::endl;
                    std::cout << "fiLsb:" << fiLsb << std::endl;
                    std::cout << "intercept:" << intercept << std::endl;
                    std::cout << "code:" << std::hex << code << std::endl;
                    std::cout << "miFsr:" << std::hex << miFsr << std::endl;
                    std::cout << "inteceptPercent:" << inteceptPercent << "%" << std::endl;
                    std::cout << "overhead:" << overhead << "%" << std::endl;
                }
                //Cal MI LSB
                loLim = tp.iMeasureLsb - (tp.iMeasureLsb * 0.05);
                hiLim = tp.iMeasureLsb + (tp.iMeasureLsb * 0.05);
                
                measureDlogMsg.str("");
                measureDlogMsg << "Cal MI LSB";
                if(VI100_DcvUtil::isSim()) {
                    miLsb = tp.iMeasureLsb;
                }
                measureDlogId += 10;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ miLsb,
                    /* expected */ tp.iMeasureLsb,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_AMP,
                    /* comment  */ measureDlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                    
                //Cal FI LSB
                loLim = tp.iForceLsb - (tp.iForceLsb * 0.05);
                hiLim = tp.iForceLsb + (tp.iForceLsb * 0.05);
                
                measureDlogMsg.str("");
                measureDlogMsg << "Cal FI LSB";
                if(VI100_DcvUtil::isSim()) {
                    fiLsb = tp.iForceLsb;
                }
                measureDlogId += 10;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ fiLsb,
                    /* expected */ tp.iForceLsb,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_AMP,
                    /* comment  */ measureDlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                    
                //intercept percent
                loLim = tp.overhead - (tp.overhead * 0.1);
                hiLim = tp.overhead + (tp.overhead * 0.1);
                
                measureDlogMsg.str("");
                measureDlogMsg << "Intercept";
                if(VI100_DcvUtil::isSim()) {
                    inteceptPercent = tp.overhead;
                    overhead = tp.overhead;
                }
                measureDlogId += 10;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ inteceptPercent,
                    /* expected */ tp.overhead,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_AMP,
                    /* comment  */ measureDlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                
                //Overhead
                loLim = tp.overhead - (tp.overhead * 0.1);
                hiLim = tp.overhead + (tp.overhead * 0.1);
                
                measureDlogMsg.str("");
                measureDlogMsg << "Overhead";
                if(VI100_DcvUtil::isSim()) {
                    overhead = tp.overhead;
                }
                measureDlogId += 10;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ overhead,
                    /* expected */ tp.overhead,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_PERCENT,
                    /* comment  */ measureDlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                //Predicted FV_REF
                //if(tp.preIForce > 0)
                //    fiData = code;
                //else
                //    fiData = (0x7FFFFFFF - code) & 0x7FFFFFFF;
                int fiData3(0);
                if(tp.iForce > 0) {
                    fiData3 = 0x7fff;
                    iForce = fiData3 * tp.iForceLsb;
                }
                else {
                    fiData3 = 0x8000;
                    // Full-Scale current causes an overpower at 500mA
                    if (tp.iForceRange == VI100_DcvUtil::r500mA)
                      fiData3= 0x8001;
                    iForce = -1 * (fiData3 - 1) * tp.iForceLsb;
                }
                //std::cout << std::hex << "fiData3:" << fiData3 << std::endl;
                reg.setResource(msriPins.GetFilteredTesterBusResource());
                reg.write(FI_REF, fiData3);
                double meterMeasure3(0.0);
                g_dcv_meter->make_meter_measurement(meterMeasure3);
                VI.MeasureIAverage(msrPins, measureI3M1D, simM);
                if(verbose == 2)
                    std::cout << measureI3M1D[SITE_1][0] << std::endl;
                int digMiDataRead3(0);
                reg.setResource(msriPins.GetFilteredTesterBusResource());
                digMiDataRead3 = reg.read(DIG_MI_DATA);
                if(digMiDataRead3 & 0x40000000) {
                    measureI2M1D[SITE_1][0] = (((~digMiDataRead3 & 0x7fffffff)+1) * tp.iMeasureLsb) / (samples) * (-1);
                    digMiDataRead3 = (0x7fffffff - ((~digMiDataRead3 & 0x7fffffff)+1) / samples);
                }
                else {
                    measureI2M1D[SITE_1][0] = ((digMiDataRead3 & 0x7fffffff) * tp.iMeasureLsb) / (samples);
                    digMiDataRead3 = digMiDataRead3 / samples;
                }
                if(verbose == 2) {
                    std::cout << "FI_REF register data:" << fiData3 << std::endl;
                    std::cout << "DIG_MI_DATA:" << digMiDataRead3 << std::endl;
                }
                //iForce = fiData * tp.iForceLsb;
                loLim = (iForce - (tp.iForceRange * fiTol)) * VI100_DcvUtil::CALResistor[tp.resIdx];
                hiLim = (iForce + (tp.iForceRange * fiTol)) * VI100_DcvUtil::CALResistor[tp.resIdx];
                
                measureDlogMsg.str("");
                //measureDlogMsg << "Force " << iForce << std::hex << "A 0x" << (fiData3 & 0xFFFF) << " (FS-10LSBs) DMM Measure";
                measureDlogMsg << "Force " << std::setprecision(3) << Cosmos::AmperageValue(iForce) << std::hex 
                << " 0x" << (fiData3 & 0xFFFF) << " FI Range " << std::setprecision(1) << Cosmos::AmperageValue(tp.iForceRange) 
                << " Rload " << realRes << " Ohm (FS-10LSBs) DMM";
                if(VI100_DcvUtil::isSim()) {
                    meterMeasure3 = iForce * realRes;
                    measureI3M1D[SITE_1] = iForce;
                }
                expectdValue = iForce * VI100_DcvUtil::CALResistor[tp.resIdx];
                measureDlogId += 10;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ meterMeasure3,
                    /* expected */ expectdValue,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ measureDlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                loLim = iForce - (tp.iForceRange * fiTol);
                hiLim = iForce + (tp.iForceRange * fiTol);
                expectdValue = iForce;
                measureDlogMsg.str("");
                //measureDlogMsg << "Force " << iForce << std::hex << "A 0x" << (fiData3 & 0xFFFF) << " ADC Measure" << std::hex << " 0x" << (digMiDataRead3 & 0xFFFF);
                measureDlogMsg << "Force " << std::setprecision(3) << Cosmos::AmperageValue(iForce) << std::hex 
                << " 0x" << (fiData3 & 0xFFFF) << " ADC Measure" << std::hex << " 0x" << (digMiDataRead3 & 0xFFFF);
                measureDlogId += 10;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ measureI3M1D[SITE_1][0],
                    /* expected */ expectdValue,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_AMP,
                    /* comment  */ measureDlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                
                VI100_DcvUtil::SafeMode(msriPins);
                VI.Gate(msrPins, VI_GATE_OFF_LOZ);
                VI100_DcvUtil::ConnectVI100CalResistor(msriPins, VI100_DcvUtil::CALResistor[tp.resIdx], VI100_DcvUtil::DISCONNECT);
                std::cout << std::endl;
            }// verify
            VI100_DcvUtil::SafeMode(msriPins);
            VI.Gate(msrPins, VI_GATE_OFF_LOZ);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N",  false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N",  false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHS_BHF",  false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLS_BLF",  false);
            VI100_DcvUtil::ConnectCalBusToBackplane(msriPins, VI100_DcvUtil::CALBUS_ALL, VI100_DcvUtil::DISCONNECT);
            VI100_DcvUtil::ConnectSegmentCalSwitches(msriPins, VI100_DcvUtil::SW_HS_LS, VI100_DcvUtil::DISCONNECT);
            VI100_DcvUtil::ConnectChannelSwitches(msriPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);//C1-32
            // Disconnect DMM
            g_dcv_meter->DisconnectDVM(slot);
        }
    }
    // Initialize the DMM
    g_dcv_meter->meter_reset();
    VI.Initialize(viAPins);
    VI.EnableAutomaticRails(viAPins);
    
    // Dump measure data to csv file
    myFile.open(filePath.str(), fstream::app);
    for (unsigned int index = 0; index < miFS1DataHexVec.size(); ++index) {
        myFile << std::dec << calResistorVal[index]
        << "," << std::dec << iPosFS1Vec[index] << "," << iPosFS2Vec[index]
        << "," << std::dec << miFS1DataHexVec[index] << "," << miFS2DataHexVec[index]
        << std::endl;
    }
    myFile.close();

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_ForceCurrentMeasureCurrentRangingAndFullScaleLevel::TaskCleanup(const utl_IPinML& iPins)
{
  //if (showDebug)
  //    cout << __PRETTY_FUNCTION__ << endl;
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
  Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  for (Core::SegmentRsrcIter segItr(allPinsRsrc); !segItr.atEnd(); ++segItr) {
    reg.setResource(*segItr);
    reg.write(ACT_SETTLE, ACT_SETTLE_VAL_WE | (ACT_SETTLE_VAL_RESET << ACT_SETTLE_VAL_OFFSET));
  }
#endif
}
// ---------------------------------------------------------------------------
