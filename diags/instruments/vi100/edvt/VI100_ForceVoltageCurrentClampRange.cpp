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
// Module: VI100_ForceVoltageCurrentClampRange.cpp
//
// Purpose:
// Force Voltage Current Clamp Range check for EDVT.
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "dev/PinGroupFilter.h"
#include "VI100_ForceVoltageCurrentClampRange.h"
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
#include "support_lib/vi100/config/vi100CommonUtil.h"


using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace std;
using namespace DCV;
using namespace DCVAPI;
using namespace LTXC::PHX_VI100::SEG1::VIC;
using LTXC::VI100_SUP_LIB::ClampsI;

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_ForceVoltageCurrentClampRange::Execute(const utl_IPinML& iPins)
{
    struct iClampStruct
    {
        double resistor;
        double iRange;
        int iRangeIdx;
        double vRange;
        double vForce;
        double lsbError;
        double overhead;
        
        // Constructor
        iClampStruct(
            double resistor,
            double iRange,
            int iRangeIdx,
            double vRange,
            double vForce,
            double lsbError,
            double overhead) :
        resistor(resistor),
        iRange(iRange),
        iRangeIdx(iRangeIdx),
        vRange(vRange),
        vForce(vForce),
        lsbError(lsbError),
        overhead(overhead)
        {} 
    };
    
    std::vector<iClampStruct> iClampStructs = {
        //resistor            iRange           iRangeIdx          vRange          vForce  lsbError  overhead
        //---------     --------------------   ---------   --------------------   ------  --------  --------
        {     1e6,     VI100_DcvUtil::r500nA,         0,   VI100_DcvUtil::r2p5V,    0.625,        0,        33 },
        {   100e3,       VI100_DcvUtil::r5uA,         1,   VI100_DcvUtil::r2p5V,    0.625,        0,        33 },
        {    10e3,      VI100_DcvUtil::r50uA,         2,   VI100_DcvUtil::r2p5V,    0.625,        0,        33 },
        {     1e3,     VI100_DcvUtil::r500uA,         3,   VI100_DcvUtil::r2p5V,    0.625,        0,        33 },
        {     100,       VI100_DcvUtil::r5mA,         4,   VI100_DcvUtil::r2p5V,    0.625,        0,        33 },
        {      10,      VI100_DcvUtil::r50mA,         5,   VI100_DcvUtil::r2p5V,    0.625,        0,        33 },
        {       1,     VI100_DcvUtil::r500mA,         6,   VI100_DcvUtil::r2p5V,    0.450,        0,        33 },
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
    int samples = 0;
    double selectIRange = 0.0;
    double selectBWRange = 5000;

    DiagSupportLib::GetCharParameter("SelectIRange", selectIRange);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("SelectBWRange", selectBWRange);
    
    // Dump measure data to csv file
    auto dataPath = "/tmp";
    std::stringstream filePath;
    filePath << dataPath << "/ForceVoltageCurrentClampRange.csv";
    std::ofstream myFile;
    // Map to csv file column: DMM (HF) (floating point) | Iclamp (floating point)
    //std::vector<double> dmmHfIsinkVec, iClampIsinkVec, dmmHfIsourceVec, iClampIsourceVec;
    std::vector<double> dmmPosVec, iClampPosVec, rsensePosVec, lsbCalcPosVec, lsbSvmPosVec, errorPosVec, overheadPosVec;
    std::vector<string> iRangePosVec;
    std::vector<int> samplesPosVec;
    
    std::vector<double> dmmNegVec, iClampNegVec, rsenseNegVec, lsbCalcNegVec, lsbSvmNegVec, errorNegVec, overheadNegVec;
    std::vector<string> iRangeNegVec;
    std::vector<int> samplesNegVec;

    myFile.open(filePath.str());
    //myFile << "DMM (HF) (floating point), Samples (integer), Iclamp (floating point)" << std::endl;
    myFile << "Current Clamp range, Rsense (ohms), DMM (MeasV/Rload) (A), Samples, IClamp(MI A) (From API), LSB Calc., LSB SVM, %Error, %OverHead" << std::endl;
    myFile.close();

    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    //Initialize the VI100
    VI.Initialize(viAPins);
    g_dcv_meter->meter_reset();
    g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_1_V, DcvMeter::DCVM_SLOW_RATE, 1E-4);
    g_dcv_meter->SetInputResistance(10.0E+9);    
    VI.SetBandwidth(viAPins, selectBWRange);
    VI.SetMeasureSamples(viAPins, samples);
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
        
        for(auto tp : iClampStructs) {
          unsigned int dacCode = 0x3BFF;
          if ( tp.iRange == VI100_DcvUtil::r500mA)
            dacCode = 0x2B33;
          int iClampSnk = ICL_REF_SNK_WE | ((dacCode << ICL_REF_SNK_OFFSET) & ICL_REF_SNK);
          int iClampSrc = ICL_REF_SRC_WE | ((dacCode << ICL_REF_SRC_OFFSET) & ICL_REF_SRC);

            if((selectIRange != 0) && (tp.iRange != selectIRange))
                continue;
        
            VI100_DcvUtil::getAPins(thisCageiPinML, viAPins, viAiPins);
    
            for(utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel() + 1;
                PinML msrPin = UTL_GetPinMLFromPgid((*pinItr).GetPgid());
    
                utl_IPinML msriPin(UTL_GetInternalPinML(msrPin));
                
                if(msrPin.GetNumPins() == 0)
                    continue;
                    
                VI100_DcvUtil::SafeMode(msrPin);
                
                
                g_dcv_meter->ConnectDVMVoltage(slot);
                
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N",  true);
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N",  true);
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_DHF",  false);
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLF_DLF",  false);
                VI100_DcvUtil::ConnectCalBusToBackplane(msriPin, VI100_DcvUtil::HS | VI100_DcvUtil::LS, VI100_DcvUtil::CONNECT);
                VI100_DcvUtil::ConnectSegmentCalSwitches(msriPin, VI100_DcvUtil::SW_HS_LS, VI100_DcvUtil::CONNECT);
                VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
                VI100_DcvUtil::ConnectVI100CalResistor(msriPin, tp.resistor, VI100_DcvUtil::CONNECT);
                
                double meterMeasure(0.0);
                FloatM1D measureI(msriPin.GetNumPins());
                FloatM simM = (float) tp.iRange;
                double loLim  = 0.0;
                double hiLim  = 0.0;
                double dummyVar(0.0);
                double miTolerance(0.0);
                DiagSupportLib::GetTaskLimits("MiTolerance", dummyVar, dummyVar, miTolerance, 0.0, 0.0, 0.0);
            
                double iClamp(0.0);
                double expectVal(0.0);
                iClamp = tp.iRange;
                int iclRefRead(0);
    
                double posClamp = ClampsI::GetUnadjustedClampImax(iClamp, tp.iRange);
                double negClamp = ClampsI::GetUnadjustedClampImin(-iClamp, tp.iRange);          
                VI.Force(msrPin, VI_FORCE_V, -tp.vForce, tp.vRange, tp.iRange, posClamp, negClamp, UTL_VOID);  
                reg.setResource(msriPin.GetFilteredTesterBusResource());
                reg.write(ICL_REF, iClampSnk | iClampSrc);
                iclRefRead = reg.read(ICL_REF);
                int iClampSrcHex = (iclRefRead & ICL_REF_SRC) >> ICL_REF_SRC_OFFSET;
                int iClampSnkHex = (iclRefRead & ICL_REF_SNK) >> ICL_REF_SNK_OFFSET;
                iClamp = dacCode * ICL_REF_SRC_LSB_arr[tp.iRangeIdx];       
                VI.Gate(msrPin, VI_GATE_ON);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(3000);//3ms delay
#endif
                g_dcv_meter->make_meter_measurement(meterMeasure);
                VI.MeasureIAverage(msrPin, measureI, simM);
                
                if(VI100_DcvUtil::isSim()) {
                    meterMeasure = -iClamp * tp.resistor;
                    measureI[SITE_1] = -iClamp;
                }
                //iClampIsinkVec.push_back(measureI[SITE_1][0]);
                iClampNegVec.push_back(measureI[SITE_1][0]);
                std::stringstream DlogMsg;
                DlogMsg << "IClamp " << std::setprecision(2) << Cosmos::AmperageValue(-iClamp) << std::hex << " 0x" << iClampSnkHex << ": Force " 
                << -tp.vForce << "V DMM (DMM/Rload)";
    
                loLim = -iClamp - (iClamp* miTolerance);
                hiLim = -iClamp + (iClamp * miTolerance);
                expectVal = -iClamp;
                int measureIDlogId(tp.iRangeIdx * 10000 + 10000 + 10);
                double meterCalcIsink = meterMeasure / tp.resistor;
                //dmmHfIsinkVec.push_back(meterCalcIsink);
                dmmNegVec.push_back(meterCalcIsink);
                rsenseNegVec.push_back(tp.resistor);
                lsbSvmNegVec.push_back(ICL_REF_SNK_LSB_arr[tp.iRangeIdx]);
                std::stringstream strRange;
                strRange <<  std::setprecision(2) << Cosmos::AmperageValue(-tp.iRange);
                iRangeNegVec.push_back(strRange.str().c_str());
                samplesNegVec.push_back(samples);
                double lsbCalc(meterCalcIsink / (dacCode));
                lsbCalcNegVec.push_back(lsbCalc);
                double error((lsbCalc - ICL_REF_SNK_LSB_arr[tp.iRangeIdx]) / ICL_REF_SNK_LSB_arr[tp.iRangeIdx]);
                errorNegVec.push_back(error);
                double overhead(fabs(((meterCalcIsink + (16384 - dacCode) * lsbCalc) / tp.iRange) + 1) * 100);
                overheadNegVec.push_back(overhead);
                
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureIDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ meterCalcIsink,
                    /* expected */ expectVal,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_AMP,
                    /* comment  */ DlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                DlogMsg.str("");
                DlogMsg << "IClamp " << std::setprecision(2) << Cosmos::AmperageValue(-iClamp) << std::hex << " 0x" << iClampSnkHex << ": Force " 
                << -tp.vForce << "V MI " << std::setprecision(2) << Cosmos::AmperageValue(tp.iRange) << " Range";
                measureIDlogId += 10;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureIDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ measureI[SITE_1][0],
                    /* expected */ expectVal,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_AMP,
                    /* comment  */ DlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);

                // Calculated LSB
                DlogMsg.str("");
                DlogMsg << "Calculated LSB";
                loLim = ICL_REF_SNK_LSB_arr[tp.iRangeIdx] + (ICL_REF_SNK_LSB_arr[tp.iRangeIdx] * 0.05);
                hiLim = ICL_REF_SNK_LSB_arr[tp.iRangeIdx] - (ICL_REF_SNK_LSB_arr[tp.iRangeIdx] * 0.05);
                measureIDlogId += 10;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureIDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ lsbCalc,
                    /* expected */ ICL_REF_SNK_LSB_arr[tp.iRangeIdx],
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_AMP,
                    /* comment  */ DlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
    
                //Error % in LSB from expected
                DlogMsg.str("");
                DlogMsg << "Error % in LSB from expected";
                loLim = tp.lsbError - 1;
                hiLim = tp.lsbError + 1;
                measureIDlogId += 10;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureIDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ error,
                    /* expected */ tp.lsbError,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_PERCENT,
                    /* comment  */ DlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
    
                //Overhead
                DlogMsg.str("");
                DlogMsg << "Overhead";
                loLim = tp.overhead - (tp.overhead * 0.2);
                hiLim = tp.overhead + (tp.overhead * 0.2);
                measureIDlogId += 10;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureIDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ overhead,
                    /* expected */ tp.overhead,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_PERCENT,
                    /* comment  */ DlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
            
                VI.ForceV(msrPin, tp.vForce, tp.vRange);
                reg.setResource(msriPin.GetFilteredTesterBusResource());
                reg.write(ICL_REF, iClampSnk | iClampSrc);
                iclRefRead = reg.read(ICL_REF);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(3000);//3ms delay
#endif
                g_dcv_meter->make_meter_measurement(meterMeasure);
                VI.MeasureIAverage(msrPin, measureI, simM);
                
                if(VI100_DcvUtil::isSim()) {
                    meterMeasure = iClamp * tp.resistor;
                    measureI[SITE_1] = iClamp;
                }
                //iClampIsourceVec.push_back(measureI[SITE_1][0]);
                iClampPosVec.push_back(measureI[SITE_1][0]);
                DlogMsg.str("");
                DlogMsg << "IClamp " << std::setprecision(2) << Cosmos::AmperageValue(iClamp) << std::hex << " 0x" << iClampSrcHex << ": Force " 
                << tp.vForce << "V DMM (DMM/Rload)";
    
                loLim = iClamp - (iClamp* miTolerance);
                hiLim = iClamp + (iClamp * miTolerance);
                expectVal = iClamp;
                measureIDlogId += 10;
                double meterCalcIsource = meterMeasure / tp.resistor;
                //dmmHfIsourceVec.push_back(meterCalcIsource);
                dmmPosVec.push_back(meterCalcIsource);
                rsensePosVec.push_back(tp.resistor);
                lsbSvmPosVec.push_back(ICL_REF_SRC_LSB_arr[tp.iRangeIdx]);
                strRange.str("");
                strRange <<  std::setprecision(2) << Cosmos::AmperageValue(tp.iRange);
                iRangePosVec.push_back(strRange.str().c_str());
                samplesPosVec.push_back(samples);
                lsbCalc = meterCalcIsource / (dacCode);
                lsbCalcPosVec.push_back(lsbCalc);
                error = (lsbCalc - ICL_REF_SRC_LSB_arr[tp.iRangeIdx]) / ICL_REF_SRC_LSB_arr[tp.iRangeIdx];
                errorPosVec.push_back(error);
                overhead = fabs(((meterCalcIsource + (16384 - dacCode) * lsbCalc) / tp.iRange) - 1) * 100;
                overheadPosVec.push_back(overhead);
                
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureIDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ meterCalcIsource,
                    /* expected */ expectVal,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_AMP,
                    /* comment  */ DlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                
                DlogMsg.str("");
                DlogMsg << "IClamp " << std::setprecision(2) << Cosmos::AmperageValue(iClamp) << std::hex << " 0x" << iClampSrcHex << ": Force " 
                << tp.vForce << "V MI " << std::setprecision(2) << Cosmos::AmperageValue(tp.iRange) << " Range";
                measureIDlogId += 10;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureIDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ measureI[SITE_1][0],
                    /* expected */ expectVal,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_AMP,
                    /* comment  */ DlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);

                // Calculated LSB
                DlogMsg.str("");
                DlogMsg << "Calculated LSB";
                loLim = ICL_REF_SRC_LSB_arr[tp.iRangeIdx] - (ICL_REF_SRC_LSB_arr[tp.iRangeIdx] * 0.05);
                hiLim = ICL_REF_SRC_LSB_arr[tp.iRangeIdx] + (ICL_REF_SRC_LSB_arr[tp.iRangeIdx] * 0.05);
                measureIDlogId += 10;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureIDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ lsbCalc,
                    /* expected */ ICL_REF_SRC_LSB_arr[tp.iRangeIdx],
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_AMP,
                    /* comment  */ DlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
    
                //Error % in LSB from expected
                DlogMsg.str("");
                DlogMsg << "Error % in LSB from expected";
                loLim = tp.lsbError - 1;
                hiLim = tp.lsbError + 1;
                measureIDlogId += 10;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureIDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ error,
                    /* expected */ tp.lsbError,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_PERCENT,
                    /* comment  */ DlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
    
                //Overhead
                DlogMsg.str("");
                DlogMsg << "Overhead";
                loLim = tp.overhead - (tp.overhead * 0.2);
                hiLim = tp.overhead + (tp.overhead * 0.2);
                measureIDlogId += 10;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureIDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ overhead,
                    /* expected */ tp.overhead,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_PERCENT,
                    /* comment  */ DlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                
                VI.ForceV(msrPin, 0.0, tp.vRange);
                VI100_DcvUtil::SafeMode(msriPin);
                VI.Gate(msrPin, VI_GATE_OFF_LOZ);
                VI100_DcvUtil::ConnectVI100CalResistor(msriPin, tp.resistor, VI100_DcvUtil::DISCONNECT);
                VI100_DcvUtil::ConnectCalBusToBackplane(msriPin, VI100_DcvUtil::CALBUS_ALL, VI100_DcvUtil::DISCONNECT);
                VI100_DcvUtil::ConnectSegmentCalSwitches(msriPin, VI100_DcvUtil::SW_HS_LS | VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::DISCONNECT);
                VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
                // Disconnect DMM
                g_dcv_meter->DisconnectDVM(slot);
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N",  false);
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N",  false);
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_DHF",  false);
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLF_DLF",  false);
            }
        }
    }
    // Initialize the DMM
    g_dcv_meter->meter_reset();
    VI.Initialize(viAPins);
    VI.EnableAutomaticRails(viAPins);

    // Dump measure data to csv file 
    myFile.open(filePath.str(), fstream::app);
    for (unsigned int index = 0; index < iRangePosVec.size(); ++index) {
        //myFile << dmmHfIsinkVec[index] << "," << samples << "," << iClampIsinkVec[index] << std::endl
        //<< dmmHfIsourceVec[index] << "," << samples << "," << iClampIsourceVec[index] << std::endl;
        myFile << iRangePosVec[index] << "," << rsensePosVec[index] << "," << dmmPosVec[index] << "," << samplesPosVec[index] << ","  << iClampPosVec[index]
        << "," << lsbCalcPosVec[index] << "," << lsbSvmPosVec[index] << "," << errorPosVec[index] << "," << overheadPosVec[index] << std::endl;
    }
    for (unsigned int index = 0; index < iRangeNegVec.size(); ++index) {
        //myFile << dmmHfIsinkVec[index] << "," << samples << "," << iClampIsinkVec[index] << std::endl
        //<< dmmHfIsourceVec[index] << "," << samples << "," << iClampIsourceVec[index] << std::endl;
        myFile << iRangeNegVec[index] << "," << rsenseNegVec[index] << "," << dmmNegVec[index] << "," << samplesNegVec[index] << ","  << iClampNegVec[index]
        << "," << lsbCalcNegVec[index] << "," << lsbSvmNegVec[index] << "," << errorNegVec[index] << "," << overheadNegVec[index] << std::endl;
    }
    myFile.close();

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_ForceVoltageCurrentClampRange::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}

// ---------------------------------------------------------------------------
