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
// Module: VI100_ForceCurrentVoltageClampRange.cpp
//
// Purpose:
// Force Current Voltage Clamp Range check for EDVT.
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "dev/PinGroupFilter.h"
#include "VI100_ForceCurrentVoltageClampRange.h"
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
#include "testerbus/resource/RsrcItemIter.h"


using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace std;
using namespace DCV;
using namespace DCVAPI;
using namespace LTXC::PHX_VI100::SEG1::VIC;
using LTXC::VI100_SUP_LIB::ClampsV;

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_ForceCurrentVoltageClampRange::Execute(const utl_IPinML& iPins)
{
    struct vClampStruct
    {
        double iForce;
        double iRange;
        double pVClamp;
        double nVClamp;
        double vRange;
        double resistor;
        double lsbCalcPos;
        double lsbCalcNeg;
        double lsbError;
        double overhead;

        //Constructor
        vClampStruct(
            double iForce,
            double iRange,
            double pVClamp,
            double nVClamp,
            double vRange,
            double resistor,
            double lsbCalcPos,
            double lsbCalcNeg,
            double lsbError,
            double overhead) :
        iForce(iForce),
        iRange(iRange),
        pVClamp(pVClamp),
        nVClamp(nVClamp),
        vRange(vRange),
        resistor(resistor),
        lsbCalcPos(lsbCalcPos),
        lsbCalcNeg(lsbCalcNeg),
        lsbError(lsbError),
        overhead(overhead)
        {}
    };

    UTL::PinML viAPins;
    utl_IPinML viAiPins;

    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    VI.EnableAutomaticRails(viAPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);
    Core::Register &reg(hwc.getRegister());

    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    bool testPassed = true;
    int samples = 0;
    double selectBWRange = 5000;
    int clampDacPos = 0x3FD7;
    int clampDacNeg = 0x1C93;
    int setVClampMax = (VCL_REF_HI_WE | ((clampDacPos << VCL_REF_HI_OFFSET) & VCL_REF_HI)); //Set 105V to max voltage clamp
    int setVClampMin = (VCL_REF_LO_WE | ((clampDacNeg << VCL_REF_LO_OFFSET) & VCL_REF_LO)); //Set -47 to min vlotage clamp

    vClampStruct tp = {
        /*.iForce =*/ 200e-6,
        /*.iRange =*/ VI100_DcvUtil::r500uA,
        /*.pVClamp =*/ 105.0,
        /*.nVClamp =*/ -47.0,
        /*.vRange =*/ 100.0,
        /*.resistor =*/ 1e6,
        /*.lsbCalcPos =*/ VCL_REF_HI_LSB,
        /*.lsbCalcNeg =*/ VCL_REF_LO_LSB,
        /*.lsbError =*/ 0,
        /*.overhead =*/ 5
     };

    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("SelectBWRange", selectBWRange);

    // Dump measure data to csv file
    auto dataPath = "/tmp";
    std::stringstream filePath;
    filePath << dataPath << "/ForceCurrentVoltageClampRange.csv";
    std::ofstream myFile;
    // Map to csv file column: ADC (hex)
    //std::vector<int> mvAdcISinkHexVec, mvAdcISourceHexVec;
    std::vector<int> samplesPosVec, adcHexPosVec, clampDacHexPosVec;
    std::vector<int> samplesNegVec, adcHexNegVec, clampDacHexNegVec;
    // Map to csv file column: DMM (floating point) | ADC (volts) (floating point)
    //std::vector<double> mvDmmISinkVec, mvAdcISinkVec, mvDmmISourceVec, mvAdcISourceVec;
    std::vector<double> iForcePosVec, dmmPosVec, actualLsbPosVec, adcPosVec, lsbSvmPosVec, lsbCalcPosVec, errorPosVec, overheadPosVec;
    std::vector<double> iForceNegVec, dmmNegVec, actualLsbNegVec, adcNegVec, lsbSvmNegVec, lsbCalcNegVec, errorNegVec, overheadNegVec;

    myFile.open(filePath.str());
    //myFile << "Force Current (floating point), DMM (floating point), V/LSB (floating point), Samples, ADC (hex), ADC (volts) (floating point)" << std::endl;
    myFile << "Force Current, DMM, V/LSB, Samples, ADC (raw hex), ADC (volts), Clamp Dac Code, LSB from SVM, Calc. LSB, %Error, %OverHead" << std::endl;
    myFile.close();

    //Initialize the VI100
    VI.Initialize(viAPins);
    g_dcv_meter->meter_reset();
    g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_100_V, DcvMeter::DCVM_NULL_RATE, 1E-4);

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

        VI100_DcvUtil::getAPins(thisCageiPinML, viAPins, viAiPins);
    
        for(utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel() + 1;
            PinML msrPin = UTL_GetPinMLFromPgid((*pinItr).GetPgid());

            utl_IPinML msriPin(UTL_GetInternalPinML(msrPin));
                
            if (msrPin.GetNumPins() == 0)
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
            VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::HS_LCL, VI100_DcvUtil::CONNECT);
            VI100_DcvUtil::ConnectVI100CalResistor(msriPin, 0.5, VI100_DcvUtil::CONNECT, VI100_DcvUtil::HS_LS_MUX);

            double meterMeasure(0.0);
            FloatM1D measV(msriPin.GetNumPins());
            FloatM simM = (float)tp.vRange;
            double loLim  = 0.0;
            double hiLim  = 0.0;
            double dummyVar(0.0);
            double mVTolerance(0.0);
            double expectVal(0.0);
            double maxClampV = ClampsV::GetUnadjustedClampVmax(tp.pVClamp);
            double minClampV = ClampsV::GetUnadjustedClampVmin(tp.nVClamp);

            DiagSupportLib::GetTaskLimits("MvTolerance", dummyVar, dummyVar, mVTolerance, 0.0, 0.0, 0.0);
    
            maxClampV = (maxClampV > 100.0) ? 100.0 : maxClampV;
            minClampV = (minClampV < -45.0) ? -45.0 : minClampV;
            VI.Force(msrPin, VI_FORCE_I, -tp.iForce, tp.iRange, tp.vRange, maxClampV, minClampV, UTL_VOID);
            reg.setResource(msriPin.GetFilteredTesterBusResource());
            reg.write(VCL_REF, setVClampMax | setVClampMin);
    
            VI.Gate(msrPin, VI_GATE_ON);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif
            g_dcv_meter->make_meter_measurement(meterMeasure);
            VI.MeasureVAverage(msrPin, measV, simM);
    
            if(VI100_DcvUtil::isSim()) {
                meterMeasure = tp.nVClamp;
                measV[SITE_1] = tp.nVClamp;
            }
            //mvDmmISinkVec.push_back(meterMeasure);
            //mvAdcISinkVec.push_back(measV[SITE_1][0]);
            dmmNegVec.push_back(meterMeasure);
            adcNegVec.push_back(measV[SITE_1][0]);
            // Read the digital mv data
            reg.setResource(msriPin.GetFilteredTesterBusResource());
            int digMvDataRead(0);
            digMvDataRead = reg.read(DIG_MV_DATA);
            //std::cout << "digMvDataRead:" << digMvDataRead << std::endl;
            if(digMvDataRead & 0x40000000)
                digMvDataRead = (0x7fffffff - ((~digMvDataRead & 0x7fffffff)+1) / samples);
            else
                digMvDataRead = digMvDataRead / samples;
            
            //mvAdcISinkHexVec.push_back(digMvDataRead);
            adcHexNegVec.push_back(digMvDataRead);
            iForceNegVec.push_back(-tp.iForce);
            samplesNegVec.push_back(samples);
            adcNegVec.push_back(measV[SITE_1][0]);
            clampDacHexNegVec.push_back(clampDacNeg);
            lsbSvmNegVec.push_back(VCL_REF_LO_LSB);
            double lsbCalc(meterMeasure / clampDacNeg);
            lsbCalcNegVec.push_back(lsbCalc);
            double error((lsbCalc - VCL_REF_LO_LSB) / VCL_REF_LO_LSB);
            errorNegVec.push_back(error);
            double overhead(fabs((meterMeasure / 45) + 1) * 100);
            overheadNegVec.push_back(overhead);
            double actualLsb(VCL_REF_LO_LSB / (100000/4750));
            actualLsbNegVec.push_back(actualLsb);

            std::stringstream DlogMsg;
            DlogMsg << "VClamp " << std::setprecision(1) << Cosmos::VoltageValue(tp.nVClamp) << ": Force " << std::setprecision(1)
            << Cosmos::AmperageValue(-tp.iForce) << " DMM 100V Range";
    
            loLim = tp.nVClamp + (tp.nVClamp * mVTolerance);
            hiLim = tp.nVClamp - (tp.nVClamp * mVTolerance);
    
            expectVal = tp.nVClamp;
            int measureIDlogId(10000 + 10);
            
            testPassed &= GenericDlog::DLog(
                /* testID   */ measureIDlogId,
                /* slot     */ slot,
                /* chan     */ chan,
                /* value    */ meterMeasure,
                /* expected */ expectVal,
                /* loLim    */ loLim,
                /* hiLim    */ hiLim,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_VOLT,
                /* comment  */ DlogMsg.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);
    
            DlogMsg.str("");
            DlogMsg << "VClamp " << std::setprecision(1) << Cosmos::VoltageValue(tp.nVClamp) << ": Force " << std::setprecision(1)
            << Cosmos::AmperageValue(-tp.iForce) << " MV " << std::setprecision(2) << Cosmos::VoltageValue(tp.vRange) << " Range";
            loLim = tp.nVClamp + (tp.nVClamp * mVTolerance);
            hiLim = tp.nVClamp - (tp.nVClamp * mVTolerance);
            measureIDlogId += 10;
            testPassed &= GenericDlog::DLog(
                /* testID   */ measureIDlogId,
                /* slot     */ slot,
                /* chan     */ chan,
                /* value    */ measV[SITE_1][0],
                /* expected */ expectVal,
                /* loLim    */ loLim,
                /* hiLim    */ hiLim,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_VOLT,
                /* comment  */ DlogMsg.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);

            // Calculated LSB
            DlogMsg.str("");
            DlogMsg << "Calculated LSB";
            loLim = tp.lsbCalcNeg + (tp.lsbCalcNeg * 0.05);
            hiLim = tp.lsbCalcNeg - (tp.lsbCalcNeg * 0.05);
            measureIDlogId += 10;
            testPassed &= GenericDlog::DLog(
                /* testID   */ measureIDlogId,
                /* slot     */ slot,
                /* chan     */ chan,
                /* value    */ lsbCalc,
                /* expected */ tp.lsbCalcNeg,
                /* loLim    */ loLim,
                /* hiLim    */ hiLim,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_VOLT,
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
                
            VI.ForceI(msrPin, tp.iForce, tp.iRange);
            reg.setResource(msriPin.GetFilteredTesterBusResource());
            reg.write(VCL_REF, setVClampMax | setVClampMin);
    
            Cosmos::MicroSecDelay::wait(80000); //HW delay, wait for FI -200uA change to FI 200uA
            g_dcv_meter->make_meter_measurement(meterMeasure);
            VI.MeasureVAverage(msrPin, measV, simM);
    
            if(VI100_DcvUtil::isSim()) {
                meterMeasure = tp.pVClamp;
                measV[SITE_1] = tp.pVClamp;
            }
            //mvDmmISourceVec.push_back(meterMeasure);
            //mvAdcISourceVec.push_back(measV[SITE_1][0]);
            dmmPosVec.push_back(meterMeasure);
            adcPosVec.push_back(measV[SITE_1][0]);
            // Read the digital mv data
            reg.setResource(msriPin.GetFilteredTesterBusResource());
            digMvDataRead = reg.read(DIG_MV_DATA);
            //std::cout << "digMvDataRead:" << digMvDataRead << std::endl;
            if(digMvDataRead & 0x40000000)
                digMvDataRead = (0x7fffffff - ((~digMvDataRead & 0x7fffffff)+1) / samples);
            else
                digMvDataRead = digMvDataRead / samples;
            
            //mvAdcISourceHexVec.push_back(digMvDataRead);
            adcHexPosVec.push_back(digMvDataRead);
            iForcePosVec.push_back(tp.iForce);
            samplesPosVec.push_back(samples);
            adcPosVec.push_back(measV[SITE_1][0]);
            clampDacHexPosVec.push_back(clampDacPos);
            lsbSvmPosVec.push_back(VCL_REF_HI_LSB);
            lsbCalc = meterMeasure / clampDacPos;
            lsbCalcPosVec.push_back(lsbCalc);
            error = (lsbCalc - VCL_REF_HI_LSB) / VCL_REF_HI_LSB;
            errorPosVec.push_back(error);
            overhead = ((meterMeasure / 100) - 1) * 100;
            overheadPosVec.push_back(overhead);
            actualLsb = VCL_REF_HI_LSB / (100000/4750);
            actualLsbPosVec.push_back(actualLsb);

            DlogMsg.str("");
            DlogMsg << "VClamp " << std::setprecision(1) << Cosmos::VoltageValue(tp.pVClamp) << ": Force " << std::setprecision(1)
            << Cosmos::AmperageValue(tp.iForce) << " DMM 100V Range";
    
            loLim = tp.pVClamp - (tp.pVClamp * mVTolerance);
            hiLim = tp.pVClamp + (tp.pVClamp * mVTolerance);
            expectVal = tp.pVClamp;
            measureIDlogId += 10;
            testPassed &= GenericDlog::DLog(
                /* testID   */ measureIDlogId,
                /* slot     */ slot,
                /* chan     */ chan,
                /* value    */ meterMeasure,
                /* expected */ expectVal,
                /* loLim    */ loLim,
                /* hiLim    */ hiLim,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_VOLT,
                /* comment  */ DlogMsg.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);
            
            DlogMsg.str("");
            DlogMsg << "VClamp " << std::setprecision(1) << Cosmos::VoltageValue(tp.pVClamp) << ": Force " << std::setprecision(1)
            << Cosmos::AmperageValue(tp.iForce) << " MV " << std::setprecision(2) << Cosmos::VoltageValue(tp.vRange) << " Range";
            measureIDlogId += 10;
            testPassed &= VI100_DcvUtil::DLog(
                /* testID    */ measureIDlogId,
                /* utl_IPinML*/ msriPin,
                /* FloatS1D  */ measV[SITE_1],
                /* expected  */ expectVal,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ DlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR
            );

            // Calculated LSB
            DlogMsg.str("");
            DlogMsg << "Calculated LSB";
            loLim = tp.lsbCalcPos - (tp.lsbCalcPos * 0.05);
            hiLim = tp.lsbCalcPos + (tp.lsbCalcPos * 0.05);
            measureIDlogId += 10;
            testPassed &= GenericDlog::DLog(
                /* testID   */ measureIDlogId,
                /* slot     */ slot,
                /* chan     */ chan,
                /* value    */ lsbCalc,
                /* expected */ tp.lsbCalcPos,
                /* loLim    */ loLim,
                /* hiLim    */ hiLim,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_VOLT,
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
    
            VI100_DcvUtil::SafeMode(msriPin);
            VI.Gate(msrPin, VI_GATE_OFF_LOZ);
            VI100_DcvUtil::ConnectCalBusToBackplane(msriPin, VI100_DcvUtil::CALBUS_ALL, VI100_DcvUtil::DISCONNECT);
            VI100_DcvUtil::ConnectSegmentCalSwitches(msriPin, VI100_DcvUtil::SW_HS_LS | VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::DISCONNECT);
            VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
            VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::HS_LCL, VI100_DcvUtil::DISCONNECT);
            // Disconnect DMM
            g_dcv_meter->DisconnectDVM(slot);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N",  false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N",  false);
        }
    }
    
    // Initialize the DMM
    g_dcv_meter->meter_reset();
    VI.Initialize(viAPins);
    VI.EnableAutomaticRails(viAPins);
    
    // Dump measure data to csv file
    myFile.open(filePath.str(), fstream::app);
    for (unsigned int index = 0; index < dmmNegVec.size(); ++index) {
        myFile << iForceNegVec[index] << "," << dmmNegVec[index] << "," << actualLsbNegVec[index] << "," << samplesNegVec[index] << "," << std::hex << adcHexNegVec[index] << "," 
        << std::dec << adcNegVec[index] << "," << std::hex << clampDacHexNegVec[index] << "," << std::dec << lsbSvmNegVec[index] << "," 
        << lsbCalcNegVec[index] << "," << errorNegVec[index] << "," << overheadNegVec[index] << std::endl;
    }
    for (unsigned int index = 0; index < dmmPosVec.size(); ++index) {
        myFile << iForcePosVec[index] << "," << dmmPosVec[index] << "," << actualLsbPosVec[index] << "," << samplesPosVec[index] << "," << std::hex << adcHexPosVec[index] << "," 
        << std::dec << adcPosVec[index] << "," << std::hex << clampDacHexPosVec[index] << "," << std::dec << lsbSvmPosVec[index] << "," 
        << lsbCalcPosVec[index] << "," << errorPosVec[index] << "," << overheadPosVec[index] << std::endl;
    }
    myFile.close();

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_ForceCurrentVoltageClampRange::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}

