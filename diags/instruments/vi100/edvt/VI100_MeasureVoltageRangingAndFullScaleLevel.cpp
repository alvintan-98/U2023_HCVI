/*************************************************************************\
* (c) Copyright 2022-2022, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_MeasureVoltageRangingAndFullScaleLevel.cpp
//
// Purpose:
// Measure Voltage Ranging And Full Scale check for EDVT.
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "dev/PinGroupFilter.h"
#include "VI100_MeasureVoltageRangingAndFullScaleLevel.h"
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

LTXC::DCVAPI::DiagStatus VI100_MeasureVoltageRangingAndFullScaleLevel::Execute(const utl_IPinML& iPins)
{
    struct fvmvStruct
    {
        int testID;
        double vForce;
        double preVForce;
        double vForceRange;
        double vForceLsb;
        double vMeasureRange;
        double vMeasureLsb;
        double overhead;
        
        // Constructor
        fvmvStruct(
            int testID,
            double vForce,
            double preVForce,
            double vForceRange,
            double vForceLsb,
            double vMeasureRange,
            double vMeasureLsb,
            double overhead) :
        testID(testID),
        vForce(vForce),
        preVForce(preVForce),
        vForceRange(vForceRange),
        vForceLsb(vForceLsb),
        vMeasureRange(vMeasureRange),
        vMeasureLsb(vMeasureLsb),
        overhead(overhead)
        {} 
    };
    
    std::vector<fvmvStruct> fvmvStructs = {
        // testID  vForce    preVForce       vForceRange               vForceLsb               vMeasureRange             vMeasureLsb            overhead
        // ------ ---------  ---------  ---------------------  -------------------------   --------------------  ----------------------------   --------
        //{      1,     100,        64,    VI100_DcvUtil::r100V,  FV_REF_SET_VAL_LSB_arr[5],   VI100_DcvUtil::r100V, DIG_MV_DATA_DATA_LSB_arr[6],     27.59},
        {      2,      50,        64,    VI100_DcvUtil::r100V,  FV_REF_SET_VAL_LSB_arr[5],    VI100_DcvUtil::r50V, DIG_MV_DATA_DATA_LSB_arr[5],     27.59},
        {      3,      25,        32,     VI100_DcvUtil::r50V,  FV_REF_SET_VAL_LSB_arr[4],    VI100_DcvUtil::r25V, DIG_MV_DATA_DATA_LSB_arr[4],     27.59},
        {      4,      10,      12.5,     VI100_DcvUtil::r25V,  FV_REF_SET_VAL_LSB_arr[3],    VI100_DcvUtil::r10V, DIG_MV_DATA_DATA_LSB_arr[3],     27.59},
        {      5,       5,       6.4,     VI100_DcvUtil::r10V,  FV_REF_SET_VAL_LSB_arr[2],     VI100_DcvUtil::r5V, DIG_MV_DATA_DATA_LSB_arr[2],     27.59},
        {      6,     2.5,       3.2,      VI100_DcvUtil::r5V,  FV_REF_SET_VAL_LSB_arr[1],   VI100_DcvUtil::r2p5V, DIG_MV_DATA_DATA_LSB_arr[1],     27.59},
        {      7,    1.25,       1.6,    VI100_DcvUtil::r2p5V,  FV_REF_SET_VAL_LSB_arr[0],  VI100_DcvUtil::r1p25V, DIG_MV_DATA_DATA_LSB_arr[0],     27.59},
        {      8,     -45,       -48,    VI100_DcvUtil::r100V,  FV_REF_SET_VAL_LSB_arr[5],    VI100_DcvUtil::r50V, DIG_MV_DATA_DATA_LSB_arr[5],     27.59},
        {      9,     -25,       -32,     VI100_DcvUtil::r50V,  FV_REF_SET_VAL_LSB_arr[4],    VI100_DcvUtil::r25V, DIG_MV_DATA_DATA_LSB_arr[4],     27.59},
        {     10,     -10,     -12.5,     VI100_DcvUtil::r25V,  FV_REF_SET_VAL_LSB_arr[3],    VI100_DcvUtil::r10V, DIG_MV_DATA_DATA_LSB_arr[3],     27.59},
        {     11,      -5,      -6.4,     VI100_DcvUtil::r10V,  FV_REF_SET_VAL_LSB_arr[2],     VI100_DcvUtil::r5V, DIG_MV_DATA_DATA_LSB_arr[2],     27.59},
        {     12,    -2.5,      -3.2,      VI100_DcvUtil::r5V,  FV_REF_SET_VAL_LSB_arr[1],   VI100_DcvUtil::r2p5V, DIG_MV_DATA_DATA_LSB_arr[1],     27.59},
        {     13,   -1.25,      -1.6,    VI100_DcvUtil::r2p5V,  FV_REF_SET_VAL_LSB_arr[0],  VI100_DcvUtil::r1p25V, DIG_MV_DATA_DATA_LSB_arr[0],     27.59},
    };
    
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    VI.EnableAutomaticRails(viAPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

    bool testPassed = true;
    int verbose = 0;
    int samples = 0;
    double selectRange = 0.0;
    double selectBWRange = 5000;

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("SelectRange", selectRange);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("SelectBWRange", selectBWRange);
    
    // Dump measure data to csv file
    auto dataPath = "/tmp";
    std::stringstream filePath;
    filePath << dataPath << "/MeasureVoltageRangeAndFullScaleLevel.csv";
    std::ofstream myFile;
    // Map to csv file column: Code (Hex) | Code (Hex+10%) | Predicted (FS - 10LSBs) | MVcode_FS1 (hex) | MVcode_FS2 (hex) | Measured MV FSR
    std::vector<int>    fvDataVec, fvDataPlusVec, fvDataFSRminusVec, mvDataFS1Vec, mvDataFS2Vec, mvDataFSRvec;
    // Map to csv file column: Vpos_fs1 (floating point) | Vpos_fs2 (floating point) | Calc. MV LSB (floating point) | Intercept (floating point)  | % Overhead
    std::vector<double> vPosFS1Vec, vPosFS2Vec, mvLsbCalcVec, interceptVec, overheadVec;

    myFile.open(filePath.str());
    myFile << "Code (Hex), Code (Hex+10%), Vpos_fs1 (floating point), Vpos_fs2 (floating point), MVcode_FS1 (hex), MVcode_FS2 (hex), Calc. MV LSB (floating point), Intercept (floating point), Predicted (FS - 10LSBs), Measured MV FSR, % Overhead" << std::endl;
    myFile.close();

    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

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
            PinML msrPin = UTL_GetPinMLFromPgid((*pinItr).GetPgid());

            utl_IPinML msriPin(UTL_GetInternalPinML(msrPin)); //used later for calculation/dlog iteration
            
            g_dcv_meter->ConnectDVMVoltage(slot);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N",  true);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N",  true);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHS_BHF",  true);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLS_BLF",  true);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_DHF",  false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLF_DLF",  false);
            VI100_DcvUtil::ConnectCalBusToBackplane(msriPin, VI100_DcvUtil::CALBUS_ALL, VI100_DcvUtil::CONNECT);
            VI100_DcvUtil::ConnectSegmentCalSwitches(msriPin, VI100_DcvUtil::SW_HS_LS | VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::CONNECT);
            VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);

            for(auto tp : fvmvStructs) {
                if((selectRange != 0) && (tp.vForceRange != selectRange))
                    continue;
                double meterMeasure1 = 0.0;
                double meterMeasure2 = 0.0;
                double meterMeasure3(0.0);
                double vForce = 0.0;

                // Configure DMM MV mode
                if(tp.vForceRange <= 10)
                    g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_SLOW_RATE, 1E-4);
                else
                    g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_100_V, DcvMeter::DCVM_NULL_RATE, 1E-4);
                    
                VI.Gate(msrPin, VI_GATE_OFF_LOZ);
                VI.SetBandwidth(msrPin, selectBWRange);
                VI.SetMeasureSamples(msrPin, samples);
                VI.SetMeasureVRange(msrPin, tp.vMeasureRange);
                double fvTol = 0.0;
                double dummyVar(0.0);
                std::stringstream measureDlogMsg;
                DiagSupportLib::GetTaskLimits("FvTolerance", dummyVar, dummyVar, fvTol, 0.0, 0.0, 0.0);
                
                FloatM1D measureV1M1D(msrPin.GetNumPins());
                FloatM1D measureV2M1D(msrPin.GetNumPins());
                FloatM1D measureV3M1D(msrPin.GetNumPins());
                FloatM simM = (float) tp.vForce;
                if(tp.vForce < 0)
                    VI.SetRailsV(msrPin, 1.5, -45);
                else if(tp.vForce > 0)
                    VI.SetRailsV(msrPin, 100, -1.5);
                
                VI.Force(msrPin, VI_FORCE_V, 0, tp.vForceRange, VI100_DcvUtil::r5mA, -VI100_DcvUtil::r5mA);
                VI.SetMeasureVRange(msrPin, tp.vMeasureRange);
                int fvData(0);
                fvData = tp.vForce / tp.vForceLsb;
                fvDataVec.push_back(fvData);
                vForce = tp.vForce;
                reg.setResource(msriPin.GetFilteredTesterBusResource());
                reg.write(FV_REF, fvData);
                VI.Gate(msrPin, VI_GATE_ON);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif
                g_dcv_meter->make_meter_measurement(meterMeasure1);
                vPosFS1Vec.push_back(meterMeasure1);
                VI.MeasureVAverage(msrPin, measureV1M1D, simM);
                int digMvDataRead1(0);
                reg.setResource(msriPin.GetFilteredTesterBusResource());
                digMvDataRead1 = reg.read(DIG_MV_DATA);
                //std::cout << "digMvDataRead1:" << digMvDataRead1 << std::endl;
                if(digMvDataRead1 & 0x40000000) {
                    measureV1M1D[SITE_1][0] = (((~digMvDataRead1 & 0x7fffffff)+1) * tp.vMeasureLsb) / (samples) * (-1);
                    digMvDataRead1 = (0x7fffffff - ((~digMvDataRead1 & 0x7fffffff)+1) / samples);
                }
                else {
                    measureV1M1D[SITE_1][0] = ((digMvDataRead1 & 0x7fffffff) * tp.vMeasureLsb) / (samples);
                    digMvDataRead1 = digMvDataRead1 / samples;
                }
                mvDataFS1Vec.push_back(digMvDataRead1);

                //int fvRefRead(0);
                //fvRefRead = reg.read(FV_REF);
                double loLim = vForce - (tp.vForceRange * fvTol);
                double hiLim = vForce + (tp.vForceRange * fvTol);
                measureDlogMsg.str("");
                measureDlogMsg << "Force " << vForce << std::hex << "V 0x" << (fvData & 0xFFFF) << " DMM Measure";
                if(VI100_DcvUtil::isSim()) {
                    meterMeasure1 = vForce;
                    measureV1M1D[SITE_1] = vForce;
                }
                int measureDlogId = 10000 * tp.testID; 
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ meterMeasure1,
                    /* expected */ vForce,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_NONE,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ measureDlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                    
                measureDlogMsg.str("");
                measureDlogMsg << "Force " << vForce << std::hex << "V 0x" << (fvData & 0xFFFF) << " ADC Measure" << std::hex << " 0x" << (digMvDataRead1 & 0xFFFF);
                measureDlogId += 10;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ measureV1M1D[SITE_1][0],
                    /* expected */ vForce,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_NONE,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ measureDlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                
                fvData = tp.vForce * 1.1 / tp.vForceLsb;
                fvDataPlusVec.push_back(fvData);
                vForce = tp.vForce * 1.1;
                
                reg.setResource(msriPin.GetFilteredTesterBusResource());
                reg.write(FV_REF, fvData);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif
                g_dcv_meter->make_meter_measurement(meterMeasure2);
                vPosFS2Vec.push_back(meterMeasure2);
                VI.MeasureVAverage(msrPin, measureV2M1D, simM);
                int digMvDataRead2(0);
                reg.setResource(msriPin.GetFilteredTesterBusResource());
                digMvDataRead2 = reg.read(DIG_MV_DATA);
                //std::cout << "digMvDataRead2:" << digMvDataRead2 << std::endl;
                if(digMvDataRead2 & 0x40000000) {
                    measureV2M1D[SITE_1][0] = (((~digMvDataRead2 & 0x7fffffff)+1) * tp.vMeasureLsb) / (samples) * (-1);
                    digMvDataRead2 = (0x7fffffff - ((~digMvDataRead2 & 0x7fffffff)+1) / samples);
                }
                else {
                    measureV2M1D[SITE_1][0] = ((digMvDataRead2 & 0x7fffffff) * tp.vMeasureLsb) / (samples);
                    digMvDataRead2 = digMvDataRead2 / samples;
                }
                mvDataFS2Vec.push_back(digMvDataRead2);
                loLim = vForce - (tp.vForceRange * fvTol);
                hiLim = vForce + (tp.vForceRange * fvTol);
                
                measureDlogMsg.str("");
                measureDlogMsg << "Force " << vForce << std::hex << "V 0x" << (fvData & 0xFFFF) << " DMM Measure";
                if(VI100_DcvUtil::isSim()) {
                    meterMeasure2 = vForce;
                    measureV2M1D[SITE_1] = vForce;
                }
                measureDlogId += 10;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ meterMeasure2,
                    /* expected */ vForce,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_NONE,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ measureDlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                
                measureDlogMsg.str("");
                measureDlogMsg << "Force " << vForce << std::hex << "V 0x" << (fvData & 0xFFFF) << " ADC Measure" << std::hex << " 0x" << (digMvDataRead2 & 0xFFFF);
                measureDlogId += 10;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ measureV2M1D[SITE_1][0],
                    /* expected */ vForce,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_NONE,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ measureDlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                
                double mvLsb = (meterMeasure1 - meterMeasure2) / ((digMvDataRead1 - digMvDataRead2));
                double intercept(0.0);
                if(tp.vForce > 0)
                    intercept = meterMeasure2 - mvLsb * digMvDataRead2;
                else
                    intercept = meterMeasure2 - mvLsb * (-1 * ((~digMvDataRead2 & 0x7fffffff)+1));
                interceptVec.push_back(intercept);
                int code = (((((pow(2,16) - 1 -10) * mvLsb + intercept) / mvLsb - pow(2, 16 - 1)) * mvLsb)) / tp.vForceLsb;
                int mvFsr = code * tp.vForceLsb / mvLsb;
                double overhead = (mvFsr * mvLsb / tp.vMeasureRange - 1) * 100;
                mvLsbCalcVec.push_back(mvLsb);
                if(verbose) {
                    std::cout << "mvLsb:" << mvLsb << std::endl;
                    std::cout << "intercept:" << intercept << std::endl;
                    std::cout << "code:" << std::hex << code << std::endl;
                    std::cout << "mvFsr:" << std::hex << mvFsr << std::endl;
                    std::cout << "overhead:" << overhead << "%" << std::endl;
                }
                //Cal MV LSB
                loLim = tp.vMeasureLsb - (tp.vMeasureLsb * 0.05);
                hiLim = tp.vMeasureLsb + (tp.vMeasureLsb * 0.05);
                
                measureDlogMsg.str("");
                measureDlogMsg << "Cal MV LSB";
                if(VI100_DcvUtil::isSim()) {
                    mvLsb = tp.vMeasureLsb;
                }
                measureDlogId += 10;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ mvLsb,
                    /* expected */ tp.vMeasureLsb,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_MICRO,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ measureDlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                //Overhead
                loLim = tp.overhead - (tp.overhead * 0.05);
                hiLim = tp.overhead + (tp.overhead * 0.05);
                
                measureDlogMsg.str("");
                measureDlogMsg << "Force Voltage " << tp.vForce << "V Overhead";
                if(VI100_DcvUtil::isSim()) {
                    overhead = tp.overhead;
                }
                overheadVec.push_back(overhead);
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
                if(tp.preVForce > 0)
                    fvData = code;
                else
                    fvData = (0x7FFFFFFF - code) & 0x7FFFFFFF;
                fvDataFSRminusVec.push_back(fvData);
                reg.setResource(msriPin.GetFilteredTesterBusResource());
                reg.write(FV_REF, fvData);
                g_dcv_meter->make_meter_measurement(meterMeasure3);
                VI.MeasureVAverage(msrPin, measureV3M1D, simM);
                int digMvDataRead3(0);
                reg.setResource(msriPin.GetFilteredTesterBusResource());
                digMvDataRead3 = reg.read(DIG_MV_DATA);
                //std::cout << "digMvDataRead3:" << digMvDataRead3 << std::endl;
                if(digMvDataRead3 & 0x40000000) {
                    measureV3M1D[SITE_1][0] = (((~digMvDataRead3 & 0x7fffffff)+1) * tp.vMeasureLsb) / (samples) * (-1);
                    digMvDataRead3 = (0x7fffffff - ((~digMvDataRead3 & 0x7fffffff)+1) / samples);
                }
                else {
                    measureV3M1D[SITE_1][0] = ((digMvDataRead3 & 0x7fffffff) * tp.vMeasureLsb) / (samples);
                    digMvDataRead3 = digMvDataRead3 / samples;
                }
                mvDataFSRvec.push_back(digMvDataRead3);
                vForce = tp.preVForce;
                loLim = vForce - (tp.vForceRange * fvTol);
                hiLim = vForce + (tp.vForceRange * fvTol);
                
                measureDlogMsg.str("");
                measureDlogMsg << "Force " << vForce << std::hex << "V 0x" << (fvData & 0xFFFF) << " (FS-10LSBs) DMM Measure";
                if(VI100_DcvUtil::isSim()) {
                    meterMeasure3 = vForce;
                    measureV3M1D[SITE_1][0] = vForce;
                }
                measureDlogId += 10;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ meterMeasure3,
                    /* expected */ vForce,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_NONE,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ measureDlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                    
                measureDlogMsg.str("");
                measureDlogMsg << "Force " << vForce << std::hex << "V 0x" << (fvData & 0xFFFF) << " (FS-10LSBs) ADC Measure" << std::hex << " 0x" << (digMvDataRead3 & 0xFFFF);
                measureDlogId += 10;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ measureV3M1D[SITE_1][0],
                    /* expected */ vForce,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_NONE,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ measureDlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
            }// verify
            VI.SetRailsV(msrPin, 1.5, -1.5);
            VI100_DcvUtil::SafeMode(msriPin);
            VI.Gate(msrPin, VI_GATE_OFF_LOZ);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_BLF",  false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N",  false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N",  false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHS_BHF",  false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLS_BLF",  false);
            VI100_DcvUtil::ConnectCalBusToBackplane(msriPin, VI100_DcvUtil::CALBUS_ALL, VI100_DcvUtil::DISCONNECT);
            VI100_DcvUtil::ConnectSegmentCalSwitches(msriPin, VI100_DcvUtil::SW_HS_LS | VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::DISCONNECT);
            VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);//C1-32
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
    for (unsigned int index = 0; index < fvDataVec.size(); ++index) {
        myFile << std::hex << "0x" << (fvDataVec[index] & 0xFFFF) << "," << "0x" << (fvDataPlusVec[index] & 0xFFFF)
        << "," << std::dec << vPosFS1Vec[index] << "," << vPosFS2Vec[index]
        << "," << std::hex << "0x" << (mvDataFS1Vec[index] & 0xFFFF) << "," << "0x" << (mvDataFS2Vec[index] & 0xFFFF)
        << "," << std::dec << mvLsbCalcVec[index] << "," << interceptVec[index]
        << "," << std::hex << "0x" << (fvDataFSRminusVec[index] & 0xFFFF) << "," << "0x" << (mvDataFSRvec[index] & 0xFFFF)
        << "," << std::dec << overheadVec[index] << std::endl;
    }
    myFile.close();

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_MeasureVoltageRangingAndFullScaleLevel::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}

// ---------------------------------------------------------------------------
