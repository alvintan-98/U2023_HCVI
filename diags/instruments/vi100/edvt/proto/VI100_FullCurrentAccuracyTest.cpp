
/*************************************************************************\
 * (c) Copyright 2023, Cohu, Inc.                                          *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_FullCurrentAccuracyTest.cpp
//
// Purpose:
//
// Description:
//
// History:
//
//////////////////////////////////////////////////////////////////////////

#include "VI100_FullCurrentAccuracyTest.h"
#include "config/phx_vi100/VI100Globals.h"
#include "UDSDiagSupport.h"
#include "genericDlog.h"
#include "support_lib/vi100/config/vi100CalData.h"
#include "support_lib/vi100/config/vi100CommonUtil.h"
#include "support_lib/vi100/config/vi100ConfigSupport.h"
#include "../../common/VI100_DiagUtil.h"
#include "../../check/VI100_Check_TestID_Registry.h"
#include "include/DCVBase.h"
#include "cosmlib/numeric/EngValue.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "system/diag/SYSTEMDiag.h"
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"
#include <string.h>
#include <ctime>
#include "UnisonDiag.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "cosmlib/time/CpuTickTime.h"

#include "instrument_generic/i2c/I2cTempLM75.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "support_lib/vi100/sharkfin/vi100Sharkfin.h"
#include "DcvMeter.h"
#include "dev/PinGroupFilter.h"

using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace UTL;
using namespace DCVAPI;
using namespace LTXC::PHX_VI100;
using namespace LTXC::PHX_VI100::SEG1::VIC;
using namespace LTXC::VI100_SUP_LIB;
using namespace VI100SHARKFIN;

void getPosRailVal1(utl_IPinML &iPins, FloatM1D &railVal, int verbose){
  // TODO: Update and fetch from FS
  double posRailLsb = VI100_DcvUtil::posRailLsb;
  double posRailOffset = VI100_DcvUtil::posRailOffset;
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
  int pinIdx(0);
  for (Core::RsrcItemIter rItr(groupRsrc); !rItr.atEnd(); ++rItr, ++pinIdx)
  {

    int chan = (rItr.getInstrRelativeId() / NUM_RESOURCES_PER_CHANNEL);
    reg.setResource(*rItr);

    // Set Averages to 256
    reg.write(XADC_CSR, XADC_CSR_AVG_WE | XADC_CSR_AVG);
    // Cosmos::MicroSecDelay::wait(5000); // 5ms delay

    int modChan = chan % 16;
    if (modChan == 0)
      modChan = 16;
    int muxSel = XADC_CSR_DBG_AMUX_WE | XADC_CSR_DBG_AMUX_EN | (((modChan - 1) / 4) << XADC_CSR_DBG_AMUX_OFFSET);
    if (verbose > 1)
      std::cout << "Chan: " << chan << " modChan: " << modChan << " muxSel: " << std::hex << muxSel << std::dec << std::endl;
    if (verbose)
      std::cout << "Pos Rail Select: " << std::hex << muxSel << std::dec << std::endl;
    reg.write(XADC_CSR, muxSel); // Select Pos Rail Readback
    Cosmos::MicroSecDelay::wait(1000);

    // Write XADC_READ_P to set the address pointer for the read location
    reg.write(SEG1::VIC::XADC_READ_P, (chan / 4) + 16); // positive rail
    Cosmos::MicroSecDelay::wait(5000);

    // 2. Measure Positive Rail
    int xAdcRead = reg.read(XADC_READ);
    if (verbose > 0)
      std::cout << "railmX: 0x" << std::hex << xAdcRead << std::dec << " (" << xAdcRead << ")\n";
    railVal[SITE_1][pinIdx] = ((xAdcRead & XADC_READ_VAL) * posRailLsb) + posRailOffset;
    
    // Reset Mux override
    muxSel = XADC_CSR_DBG_AMUX_WE;
    reg.write(XADC_CSR, muxSel); 
    Cosmos::MicroSecDelay::wait(1000); // 1ms delay

  }
}

void getNegRailVal1(utl_IPinML &iPins, FloatM1D &railVal, int verbose)
{
  // TODO: Update and fetch from FS
  double negRailLsb = VI100_DcvUtil::negRailLsb;
  double negRailOffset = VI100_DcvUtil::negRailOffset;
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
  int pinIdx(0);
  for (Core::RsrcItemIter rItr(groupRsrc); !rItr.atEnd(); ++rItr, ++pinIdx)
  {

    int chan = (rItr.getInstrRelativeId() / NUM_RESOURCES_PER_CHANNEL);
    reg.setResource(*rItr);

    // Set Averages to 256
    reg.write(XADC_CSR, XADC_CSR_AVG_WE | XADC_CSR_AVG);
    // Cosmos::MicroSecDelay::wait(5000); // 5ms delay

    int modChan = chan % 16;
    if (modChan == 0)
      modChan = 16;
    int muxSel = XADC_CSR_DBG_AMUX_WE | XADC_CSR_DBG_AMUX_EN | (((modChan - 1) / 4 + 24) << XADC_CSR_DBG_AMUX_OFFSET);
    if (verbose)
      std::cout << "Neg Rail Select: " << std::hex << muxSel << std::dec << std::endl;
    reg.write(XADC_CSR, muxSel); // Select Neg Rail Readback
    Cosmos::MicroSecDelay::wait(1000);

    // Write XADC_READ_P to set the address pointer for the read location
    reg.write(SEG1::VIC::XADC_READ_P, (chan / 4) + 24); // neg rail
    Cosmos::MicroSecDelay::wait(5000);

    // 2. Measure Negative Rail
    int xAdcRead = reg.read(XADC_READ);
    if (verbose > 0)
      std::cout << "railmX: 0x" << std::hex << xAdcRead << std::dec << " (" << xAdcRead << ")\n";
    railVal[SITE_1][pinIdx] = ((xAdcRead & XADC_READ_VAL) * negRailLsb) + negRailOffset;
    // Reset Mux override
    muxSel = XADC_CSR_DBG_AMUX_WE;
    reg.write(XADC_CSR, muxSel); 
    Cosmos::MicroSecDelay::wait(1000); // 1ms delay
  }
}

LTXC::DCVAPI::DiagStatus VI100_FullCurrentAccuracyTest::Execute(const utl_IPinML& iPins)
{
    int  verbose (0);
    bool LowPowerMode (true);
    bool HighPowerModeNChannel (true);
    bool HighPowerModePChannel (true);
    DiagSupportLib::GetCharParameter("Verbose",                   verbose);
    DiagSupportLib::GetCharParameter("TestLowPowerMode",          LowPowerMode);
    DiagSupportLib::GetCharParameter("TestHighPowerModeNChannel", HighPowerModeNChannel);
    DiagSupportLib::GetCharParameter("TestHighPowerModePChannel", HighPowerModePChannel);
    bool totalTestPasssed (true);

    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    
    g_dcv_meter->meter_reset();
    
    // Sharkfin setup ===
    constexpr int sharkfinDutPwrDly = 1e+6;
    constexpr int sharkfinRlyDly    = 3000;

    PinGroupFilter filtGrpBy1(iPins, 1 );
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
        int thisCage = (*cageItr).first;//use cage # to know what thctl to control
        const utl_IPinML thisCageiPinML = ((*cageItr).second);//this contains all the pins for this cage
    
        StringS relayName = "K21,K23,K25,K7,K11,K17,K37,K39";//,K8,K15,U8,U12,U16,U20,K10_1,K10_2,K10_3,K10_4";
        VI100Sharkfin sharkfinObj;
        bool enableSharkfinTrace {false};
        if (verbose >= 1)
            enableSharkfinTrace = true;
    
        if (thisCage == 0) {
            sharkfinObj.SharkfinI2CConfig(enableSharkfinTrace);
            sharkfinObj.SharkfinDutPowerEnable();
        }
        else {
            sharkfinObj.SharkfinI2CConfig(enableSharkfinTrace, 32);
            sharkfinObj.SharkfinDutPowerEnable(32);
        }
        Cosmos::MicroSecDelay::wait(sharkfinDutPwrDly);
        sharkfinObj.SharkfinReset();
        
        // Sharkfin: Close HS, HF, and 1-ohm load relay for channel 1
        sharkfinObj.SharkfinRelayClearAll();
        StringS sharkfinChRly("ChRly");
        sharkfinObj.SharkfinGroupAdd(sharkfinChRly);
        sharkfinObj.SharkfinGroupSet(sharkfinChRly);
        // Add to the active group
        sharkfinObj.SharkfinRelay(sharkfinChRly, relayName, RLY_CLOSE);
        Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
        relayName = "K12,K18,K8,K15,U8,U12,U16,U20";
        sharkfinObj.SharkfinRelay(sharkfinChRly, relayName, RLY_CLOSE);
        Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
        relayName = "K10_1,K10_2,K10_3,K10_4";
        sharkfinObj.SharkfinRelay(sharkfinChRly, relayName, RLY_CLOSE);
        sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
        Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
        if (verbose) {
          sharkfinObj.SharkfinRelayRead(sharkfinChRly);
          Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
        }
        if (LowPowerMode == true) {
            DCV::GenericDlog::DLogSubtitle("Low Power Mode");
            totalTestPasssed &= LowPowerModeTask(thisCageiPinML);
        }
        if (HighPowerModeNChannel == true) {
            DCV::GenericDlog::DLogSubtitle("High Power Mode N-Channel");
            totalTestPasssed &= HighPowerModeTask(thisCageiPinML, true);
        }
        if (HighPowerModePChannel == true) {
          DCV::GenericDlog::DLogSubtitle("High Power Mode P-Channel");
          totalTestPasssed &= HighPowerModeTask(thisCageiPinML, false);
        }
        // Reset rLoad relay (Set as open)
        sharkfinObj.SharkfinRelaySet(RLY_OPEN);
        sharkfinObj.SharkfinReset();
        if (thisCage == 0)
            sharkfinObj.SharkfinDutPowerDisable();
        else
            sharkfinObj.SharkfinDutPowerDisable(32);
        Cosmos::MicroSecDelay::wait(sharkfinDutPwrDly);
    } // cageItr


    return (totalTestPasssed == true) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ----------------------------------------------------------------------------

bool VI100_FullCurrentAccuracyTest::LowPowerModeTask(const utl_IPinML& iPins)
{

    int    verbose    (0);
    int    sampleSize (2048);

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("Samples", sampleSize);
    
    int meterType(1);
    int calInterval(0);
    std::string limName;
    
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

    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    
    UTL::PinML viOnePerSlotPins;
    utl_IPinML viOnePerSlotiPins;
    
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    VI100_DcvUtil::GetOnePinPerSlot(viAiPins, viOnePerSlotPins, viOnePerSlotiPins, 1);
    
    PinML localPins = viOnePerSlotPins; //ch1
    PinML remotePins = viAPins - viOnePerSlotPins; //ch2-ch32
    utl_IPinML localiPins = UTL_GetInternalPinML(localPins);
    utl_IPinML remoteiPins = UTL_GetInternalPinML(remotePins);

    bool testPassed = true;
    int slot(0);
    int chan(0);
    int thcSlotNum(0);
    for(utl_IPinMLIter slotItr = localiPins.Begin(); !slotItr.End(); ++slotItr) {
        slot = (*slotItr).GetBoardSlot();
        chan = (*slotItr).GetBoardChannel() + 1;
        if(slot < 20)
            thcSlotNum = FIRST_THCTL_SLOT;
        else
            thcSlotNum = SECOND_THCTL_SLOT;
    }
    VI100_DcvUtil::SafeMode(viAiPins);
    g_dcv_meter->ConnectDVMVoltage(slot);
#if 0
    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N", true);
    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N", true);
    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_DHF", false);
    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLF_DLF", false);
    VI100_DcvUtil::ConnectCalBusToBackplane(localiPins, VI100_DcvUtil::HS | VI100_DcvUtil::LS, VI100_DcvUtil::CONNECT);
    VI100_DcvUtil::ConnectSegmentCalSwitches(localiPins, VI100_DcvUtil::SW_HS_LS, VI100_DcvUtil::CONNECT);
    VI100_DcvUtil::ConnectChannelSwitches(localiPins, VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
    VI100_DcvUtil::ConnectKelvinSwitches(localiPins, VI100_DcvUtil::LS_GND, VI100_DcvUtil::DISCONNECT);
#else
    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N", true);
    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N", true);
    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N", true);
    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N", true);
    VI100_DcvUtil::ConnectCalBusToBackplane(localiPins, VI100_DcvUtil::HS | VI100_DcvUtil::LS | VI100_DcvUtil::HF | VI100_DcvUtil::LF, VI100_DcvUtil::CONNECT);
    VI100_DcvUtil::ConnectSegmentCalSwitches(localiPins, VI100_DcvUtil::SW_HS_LS | VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::CONNECT);
    VI100_DcvUtil::ConnectChannelSwitches(localiPins, VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL | VI100_DcvUtil::HF_CAL, VI100_DcvUtil::CONNECT);
    VI100_DcvUtil::ConnectKelvinSwitches(localiPins, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::DISCONNECT);
#endif
//    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N",  true);
//    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N",  true);
//    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHS_BHF",  true);
//    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLS_BLF",  true);
//    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_DHF",  false);
//    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLF_DLF",  false);
//    VI100_DcvUtil::ConnectCalBusToBackplane(localiPins, VI100_DcvUtil::CALBUS_ALL, VI100_DcvUtil::CONNECT);
//    VI100_DcvUtil::ConnectSegmentCalSwitches(localiPins, VI100_DcvUtil::SW_HS_LS | VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::CONNECT);
//    VI100_DcvUtil::ConnectChannelSwitches(localiPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
    VI100_DcvUtil::ConnectChannelSwitches(remoteiPins, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
    VI100_DcvUtil::ConnectKelvinSwitches(remoteiPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
    
    double vForce(1.0);
    double vRange(2.5);
    double expectVal(0.0);
    double meterMeasureV(0.0);
    FloatM1D measureVCh1(localiPins.GetNumPins(), 0.0);
    g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_SLOW_RATE, 1E-3);
    
    double dummyVar(0.0);
    double fvOffsetSpec(0.0);
    double fvGainSpec(0.0);
    double mvOffsetSpec(0.0);
    double mvGainSpec(0.0);
    stringstream limitName;
    limitName.str("");
    limitName << "FvGainSpec" << limName;
    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fvGainSpec, 0.0, 0.0, 0.0);
    limitName.str("");
    limitName << "FvOffsetSpec_" << vRange << "V" << limName;
    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fvOffsetSpec, 0.0, 0.0, 0.0);
    limitName.str("");
    limitName << "MvGainSpec" << limName;
    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, mvGainSpec, 0.0, 0.0, 0.0);
    limitName.str("");
    limitName << "MvOffsetSpec_" << vRange << "V" << limName;
    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, mvOffsetSpec, 0.0, 0.0, 0.0);
    VI.SetSamplesAverageCount(viAPins, sampleSize);
    //ch2-ch32
    VI.SetBandwidth(remotePins, VI100_DcvUtil::BW5k);
    VI.SetMeasureIRange(remotePins, VI100_DcvUtil::r5mA);
    VI.SetClampsI(remotePins, 1e-3, -1e-3);
    VI.ForceV(remotePins, vForce, vRange);
                                  
    //ch1
    VI.SetBandwidth(localPins, VI100_DcvUtil::BW5k);
    VI.SetMeasureIRange(localPins, VI100_DcvUtil::r5mA);
    VI.SetClampsI(localPins, 5e-3, -5e-3);
    VI.ForceV(localPins, vForce, vRange);
                                 
    VI.Gate(remotePins, VI_GATE_ON);
    VI.Gate(localPins, VI_GATE_ON);
    VI.Wait(localPins+remotePins);

    Cosmos::MicroSecDelay::wait(50000); //default is 2ms
    
    g_dcv_meter->make_meter_measurement(meterMeasureV);
    VI.MeasureVAverage(localPins, measureVCh1, expectVal);
    //g_dcv_meter->make_meter_measurement(meterMeasureV);
    
    stringstream dLogMsg;
    int measureDlogId = 100;
    dLogMsg.str("");
    dLogMsg << "FV = " << vForce << "V / Local Kelvin / DMM MV" << std::endl;
    if (VI100_DcvUtil::isSim())
        meterMeasureV = 1.0;
    
    double fvExpect(vForce);
    double fvLoLim = vForce - (fabs(vForce) * fvGainSpec + fvOffsetSpec);
    double fvHiLim = vForce + (fabs(vForce) * fvGainSpec + fvOffsetSpec);
    
    double fvMvExpect(vForce);
    double fvMvLoLim = fvLoLim - (fabs(vForce) * mvGainSpec + mvOffsetSpec);
    double fVMvHiLim = fvHiLim + (fabs(vForce) * mvGainSpec + mvOffsetSpec);
    
    double mvExpect(0.0);
    double mvLoLim = -mvOffsetSpec;
    double mvHiLim = mvOffsetSpec;
    
    testPassed &= GenericDlog::DLog(
        /* testID   */ measureDlogId,
        /* slot     */ slot,
        /* chan     */ chan,
        /* value    */ meterMeasureV,
        /* expected */ fvExpect,
        /* loLim    */ fvLoLim,
        /* hiLim    */ fvHiLim,
        /* scaling  */ DCV::DLOG_SCALE_AUTO,
        /* units    */ DCV::DLOG_UNIT_VOLT,
        /* comment  */ dLogMsg.str().c_str(),
        /* numDigits*/ DCV::DlogDefaultPrecision,
        /*          */ DCV::STDF_RATIO_LINEAR);
    
    dLogMsg.str("");
    dLogMsg << "FV = " << vForce << "V / Local Kelvin / ADC MV" << std::endl;
    measureDlogId += 10;
    if (VI100_DcvUtil::isSim())
        measureVCh1[SITE_1][0] = fvMvExpect;
    
    testPassed &= GenericDlog::DLog(
        /* testID   */ measureDlogId,
        /* slot     */ slot,
        /* chan     */ chan,
        /* value    */ measureVCh1[SITE_1][0],
        /* expected */ fvMvExpect,
        /* loLim    */ fvMvLoLim,
        /* hiLim    */ fVMvHiLim,
        /* scaling  */ DCV::DLOG_SCALE_AUTO,
        /* units    */ DCV::DLOG_UNIT_VOLT,
        /* comment  */ dLogMsg.str().c_str(),
        /* numDigits*/ DCV::DlogDefaultPrecision,
        /*          */ DCV::STDF_RATIO_LINEAR);
        
    double diffV = measureVCh1[SITE_1][0] - meterMeasureV;
    dLogMsg.str("");
    dLogMsg << "FV = " << vForce << "V / Local Kelvin / ADC MV - DMM" << std::endl;
    measureDlogId += 10;
    if (VI100_DcvUtil::isSim())
        diffV = measureVCh1[SITE_1][0] - meterMeasureV;
    
    testPassed &= GenericDlog::DLog(
        /* testID   */ measureDlogId,
        /* slot     */ slot,
        /* chan     */ chan,
        /* value    */ diffV,
        /* expected */ mvExpect,
        /* loLim    */ mvLoLim,
        /* hiLim    */ mvHiLim,
        /* scaling  */ DCV::DLOG_SCALE_AUTO,
        /* units    */ DCV::DLOG_UNIT_VOLT,
        /* comment  */ dLogMsg.str().c_str(),
        /* numDigits*/ DCV::DlogDefaultPrecision,
        /*          */ DCV::STDF_RATIO_LINEAR);
    
    VI.ForceV(viAPins, 0.0);    
    VI.Gate(viAPins, VI_GATE_OFF_LOZ);
    VI.Initialize(viAPins);
    VI100_DcvUtil::SafeMode(viAiPins);
    g_dcv_meter->DisconnectDVM(slot);
    g_dcv_meter->meter_reset();
    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N", false);
    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N", false);
    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N", false);
    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N", false);
    VI100_DcvUtil::ConnectCalBusToBackplane(localiPins,  VI100_DcvUtil::HS | VI100_DcvUtil::LS | VI100_DcvUtil::HF | VI100_DcvUtil::LF, VI100_DcvUtil::DISCONNECT);
    VI100_DcvUtil::ConnectSegmentCalSwitches(localiPins, VI100_DcvUtil::SW_HS_LS | VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::DISCONNECT);
    VI100_DcvUtil::ConnectChannelSwitches(localiPins, VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL | VI100_DcvUtil::HS_CAL, VI100_DcvUtil::DISCONNECT);
    VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::DISCONNECT);
//    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N",  false);
//    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N",  false);
//    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHS_BHF",  false);
//    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLS_BLF",  false);
//    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_DHF",  false);
//    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLF_DLF",  false);
//    VI100_DcvUtil::ConnectCalBusToBackplane(localiPins, VI100_DcvUtil::CALBUS_ALL, VI100_DcvUtil::DISCONNECT);
//    VI100_DcvUtil::ConnectSegmentCalSwitches(localiPins, VI100_DcvUtil::SW_HS_LS | VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::DISCONNECT);
//    VI100_DcvUtil::ConnectChannelSwitches(localiPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::LS_GND | VI100_DcvUtil::HS_LCL, VI100_DcvUtil::CONNECT);
    return testPassed; //TODO
}

// ---------------------------------------------------------------------------

bool VI100_FullCurrentAccuracyTest::HighPowerModeTask(const utl_IPinML& iPins, bool isNChan)
{

    int    verbose    (0);
    int    sampleSize (2048);

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("Samples", sampleSize);
    
    int meterType(1);
    int calInterval(0);
    std::string limName;
    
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

    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    
    UTL::PinML viOnePerSlotPins;
    utl_IPinML viOnePerSlotiPins;
    
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    VI100_DcvUtil::GetOnePinPerSlot(viAiPins, viOnePerSlotPins, viOnePerSlotiPins, 1);
    
    PinML localPins = viOnePerSlotPins; //ch1
    PinML remotePins = viAPins - viOnePerSlotPins; //ch2-ch32
    utl_IPinML localiPins = UTL_GetInternalPinML(localPins);
    utl_IPinML remoteiPins = UTL_GetInternalPinML(remotePins);
    
    bool testPassed = true;
    int slot(0);
    int chan(0);
    int thcSlotNum(0);
    for(utl_IPinMLIter slotItr = localiPins.Begin(); !slotItr.End(); ++slotItr) {
        slot = (*slotItr).GetBoardSlot();
        chan = (*slotItr).GetBoardChannel() + 1;
        if(slot < 20)
            thcSlotNum = FIRST_THCTL_SLOT;
        else
            thcSlotNum = SECOND_THCTL_SLOT;
    }
    VI100_DcvUtil::SafeMode(viAiPins);
    g_dcv_meter->ConnectDVMVoltage(slot);
#if 0
    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N", true);
    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N", true);
    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_DHF", false);
    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLF_DLF", false);
    VI100_DcvUtil::ConnectCalBusToBackplane(localiPins, VI100_DcvUtil::HS | VI100_DcvUtil::LS, VI100_DcvUtil::CONNECT);
    VI100_DcvUtil::ConnectSegmentCalSwitches(localiPins, VI100_DcvUtil::SW_HS_LS, VI100_DcvUtil::CONNECT);
    VI100_DcvUtil::ConnectChannelSwitches(localiPins, VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
#else
    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N", true);
    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N", true);
    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N", true);
    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N", true);
    VI100_DcvUtil::ConnectCalBusToBackplane(localiPins, VI100_DcvUtil::HS | VI100_DcvUtil::LS | VI100_DcvUtil::HF | VI100_DcvUtil::LF, VI100_DcvUtil::CONNECT);
    VI100_DcvUtil::ConnectSegmentCalSwitches(localiPins, VI100_DcvUtil::SW_HS_LS | VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::CONNECT);
    VI100_DcvUtil::ConnectChannelSwitches(localiPins, VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL | VI100_DcvUtil::HF_CAL, VI100_DcvUtil::CONNECT);
    VI100_DcvUtil::ConnectKelvinSwitches(localiPins, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::DISCONNECT);
#endif
    
    VI100_DcvUtil::ConnectChannelSwitches(remoteiPins, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
    VI100_DcvUtil::ConnectKelvinSwitches(remoteiPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
//    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N",  true);
//    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N",  true);
//    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHS_BHF",  true);
//    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLS_BLF",  true);
//    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_DHF",  false);
//    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLF_DLF",  false);
//    VI100_DcvUtil::ConnectCalBusToBackplane(localiPins, VI100_DcvUtil::CALBUS_ALL, VI100_DcvUtil::CONNECT);
//    VI100_DcvUtil::ConnectSegmentCalSwitches(localiPins, VI100_DcvUtil::SW_HS_LS | VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::CONNECT);
//    VI100_DcvUtil::ConnectChannelSwitches(localiPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
//    VI100_DcvUtil::ConnectKelvinSwitches(localiPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);    
    VI100_DcvUtil::ConnectChannelSwitches(remoteiPins, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
    VI100_DcvUtil::ConnectKelvinSwitches(remoteiPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);

    VI.EnableAutomaticRails(viAPins);
    double expectedMI(0);
    double expectedMV(0);
    double expectedRails(0);
    int testIdDiff(0);
    double lowLim(0.9);
    double highLim(1.1);
    double vForce(1.0);
    std::string pnName("");
    if (isNChan) // N
    {
      expectedMI = 0.5033;
      expectedMV = 0.3;
      expectedRails = 5.5;
      testIdDiff = 10000;
      vForce = 1;
      pnName = "N";
    }
    else // P
    {
      expectedMI = -0.5033;
      expectedMV = -0.3;
      expectedRails = -4.8;
      testIdDiff = 20000;
      lowLim = 1.1;
      highLim = 0.9;
      vForce = -1;
      pnName = "P";
    }
    
    double vRange(2.5);
    double expectVal(0.0);
    double meterMeasureV(0.0);
    FloatM1D measureVCh1(localiPins.GetNumPins(), 0.0);
    g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_SLOW_RATE, 1E-3);
    
    double dummyVar(0.0);
    double fvOffsetSpec(0.0);
    double fvGainSpec(0.0);
    double mvOffsetSpec(0.0);
    double mvGainSpec(0.0);
    double miOffset5mASpec(0.0);
    double miOffset500mASpec(0.0);
    double miGainSpec(0.0);
    double iClampGain(0.01);
    double iClampOffset(0.005);
    stringstream limitName;
    limitName.str("");
    limitName << "FvGainSpec" << limName;
    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fvGainSpec, 0.0, 0.0, 0.0);
    limitName.str("");
    limitName << "FvOffsetSpec_" << vRange << "V" << limName;
    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fvOffsetSpec, 0.0, 0.0, 0.0);
    limitName.str("");
    limitName << "MvOffsetSpec" << limName;
    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, mvGainSpec, 0.0, 0.0, 0.0);
    limitName.str("");
    limitName << "MvOffsetSpec_" << vRange << "V" << limName;
    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, mvOffsetSpec, 0.0, 0.0, 0.0);
    limitName.str("");
    limitName << "MIGainSpec" << limName;
    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miGainSpec, 0.0, 0.0, 0.0);
    limitName.str("");
    limitName << "MIOffsetSpec_5mA" << limName;
    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miOffset5mASpec, 0.0, 0.0, 0.0);
    limitName.str("");
    limitName << "MIOffsetSpec_500mA" << limName;
    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miOffset500mASpec, 0.0, 0.0, 0.0);
    
    VI.SetSamplesAverageCount(viAPins, sampleSize);
    //ch2-ch32
    VI.SetBandwidth(remotePins, VI100_DcvUtil::BW5k);
    VI.SetMeasureIRange(remotePins, VI100_DcvUtil::r500mA);
    VI.SetClampsI(remotePins, 500e-3, -500e-3);
    VI.ForceV(remotePins, vForce, vRange);
                                  
    //ch1
    VI.SetBandwidth(localPins, VI100_DcvUtil::BW5k);
    VI.SetMeasureIRange(localPins, VI100_DcvUtil::r5mA);
    VI.SetClampsI(localPins, 5e-3, -5e-3);
    VI.ForceV(localPins, vForce, vRange);
                                 
    VI.Gate(remotePins, VI_GATE_ON);
    VI.Gate(localPins, VI_GATE_ON);
    VI.Wait(localPins+remotePins);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(10000);//3ms delay
#endif

    // d.	Datalog measure current all channels (Im): expect 0.5033A (Iclamp + MI Verify Limits) except Ch1, expect 0A.
    FloatM1D measureILocal(localPins.GetNumPins(), 0.0);
    FloatM1D measureIRemote(remotePins.GetNumPins(), 0.0);
    VI.MeasureIAverage(localPins, measureILocal, expectedMI);
    VI.MeasureIAverage(remotePins, measureIRemote, expectedMI);

    
    stringstream dLogMsg;
    dLogMsg.str("");
    dLogMsg << "High Power Mode " << pnName << " Channel Measure I" << std::endl;
    constexpr int testIdMi (800);
    if(VI100_DcvUtil::isSim())
        measureILocal[SITE_1] = 0.0;
    testPassed &= VI100_DcvUtil::DLog(
        /* testID    */ testIdMi + testIdDiff,
        /* utl_IPinML*/ localiPins,
        /* FloatS1D  */ measureILocal[SITE_1],
        /* expected  */ 0.0,
        /* loLim     */ -miOffset5mASpec,
        /* hiLim     */ miOffset5mASpec,
        /* scaling   */ DCV::DLOG_SCALE_NONE,
        /* units     */ DCV::DLOG_UNIT_AMP,
        /* comment   */ dLogMsg.str().c_str(),
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR);
        
    dLogMsg.str("");
    dLogMsg << "High Power Mode " << pnName << " Channel Measure I" << std::endl;
    if(VI100_DcvUtil::isSim())
        measureIRemote[SITE_1] = expectedMI;
    testPassed &= VI100_DcvUtil::DLog(
        /* testID    */ testIdMi + testIdDiff,
        /* utl_IPinML*/ remoteiPins,
        /* FloatS1D  */ measureIRemote[SITE_1],
        /* expected  */ expectedMI,
        /* loLim     */ expectedMI - (abs(expectedMI) * iClampGain + iClampOffset) - (abs(expectedMI) * miGainSpec + miOffset500mASpec),
        /* hiLim     */ expectedMI + (abs(expectedMI) * iClampGain + iClampOffset) + (abs(expectedMI) * miGainSpec + miOffset500mASpec),
        /* scaling   */ DCV::DLOG_SCALE_NONE,
        /* units     */ DCV::DLOG_UNIT_AMP,
        /* comment   */ dLogMsg.str().c_str(),
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR);

    // e.	Datalog measure voltage all channels (Vm): expect 0V, except Ch1, expect 1V (ch1 use Verify limits FV + MV)
    FloatM1D measureVLocal(localPins.GetNumPins(), 0.0);
    FloatM1D measureVRemote(remotePins.GetNumPins(), 0.0);
    VI.MeasureVAverage(localPins, measureVLocal, expectedMV);
    VI.MeasureVAverage(remotePins, measureVRemote, expectedMV);

    dLogMsg.str("");
    dLogMsg << "High Power Mode " << pnName << " Channel Measure V" << std::endl;
    constexpr int testIdMv (900);
    if(VI100_DcvUtil::isSim())
        measureVLocal[SITE_1] = vForce;
    testPassed &= VI100_DcvUtil::DLog(
        /* testID    */ testIdMv + testIdDiff,
        /* utl_IPinML*/ localiPins,
        /* FloatS1D  */ measureVLocal[SITE_1],
        /* expected  */ vForce,
        /* loLim     */ vForce - (fabs(vForce) * fvGainSpec + fvOffsetSpec) - (fabs(vForce) * mvGainSpec + mvOffsetSpec),
        /* hiLim     */ vForce + (fabs(vForce) * fvGainSpec + fvOffsetSpec) + (fabs(vForce) * mvGainSpec + mvOffsetSpec),
        /* scaling   */ DCV::DLOG_SCALE_NONE,
        /* units     */ DCV::DLOG_UNIT_VOLT,
        /* comment   */ dLogMsg.str().c_str(),
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR);
    
    dLogMsg.str("");
    dLogMsg << "High Power Mode " << pnName << " Channel Measure V" << std::endl;
    if(VI100_DcvUtil::isSim())
        measureVRemote[SITE_1] = expectedMV;
    testPassed &= VI100_DcvUtil::DLog(
        /* testID    */ testIdMv + testIdDiff,
        /* utl_IPinML*/ remoteiPins,
        /* FloatS1D  */ measureVRemote[SITE_1],
        /* expected  */ expectedMV,
        /* loLim     */ expectedMV - 0.100,
        /* hiLim     */ expectedMV + 0.100,
        /* scaling   */ DCV::DLOG_SCALE_NONE,
        /* units     */ DCV::DLOG_UNIT_VOLT,
        /* comment   */ dLogMsg.str().c_str(),
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR);

    // f.	Datalog positive rail voltage all banks (Vrp)
    //FloatM1D getRailVmax = VI.GetRailVmax(viAPins);
    FloatM1D railVal(viAPins.GetNumPins(), 0.0);
    if (isNChan)
      getPosRailVal1(viAiPins, railVal, verbose);
    else
      getNegRailVal1(viAiPins, railVal, verbose);

    if(VI100_DcvUtil::isSim())
      railVal = expectedRails;

    dLogMsg.str("");
    dLogMsg << "High Power Mode " << pnName << " Channel Get Max Rail" << std::endl;
    constexpr int testIdMeasRail (1000);
    testPassed &= VI100_DcvUtil::DLog(
        /* testID    */ testIdMeasRail + testIdDiff,
        /* utl_IPinML*/ viAiPins,
        /* FloatS1D  */ railVal[SITE_1],
        /* expected  */ expectedRails,
        /* loLim     */ expectedRails * lowLim,
        /* hiLim     */ expectedRails * highLim,
        /* scaling   */ DCV::DLOG_SCALE_NONE,
        /* units     */ DCV::DLOG_UNIT_VOLT,
        /* comment   */ dLogMsg.str().c_str(),
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR);
    
    double expectCalChPwr(0.0);
    if (isNChan) // N, Datalog power all channels: calculate: (Vrp – 0.7 – Im * 1.68 - Vm)*Im + 0.144W
        expectCalChPwr = (expectedRails - 0.7 - 0.0*1.68 - 1.0) * 0.0 + 0.144;
    else  // P, Datalog power all channels: calculate: (Vrp – Im * 1.68 - Vm)*Im + 0.144W
        expectCalChPwr = (expectedRails - 0.0*1.68 - 1.0) * 0.0 + 0.144;
    FloatM1D calChPwrLocal(localPins.GetNumPins(), expectCalChPwr);
    FloatM1D calChPwrRemote(remotePins.GetNumPins(), expectCalChPwr);
    int pinIdx (0);
    for(utl_IPinMLIter pinItr = localiPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
        if (isNChan) // N
            calChPwrLocal[SITE_1][pinIdx] = (railVal[SITE_1][pinIdx] - 0.7 - measureILocal[SITE_1][pinIdx]*1.68 - measureVLocal[SITE_1][pinIdx]) * measureILocal[SITE_1][pinIdx] + 0.144;
        else // P
            calChPwrLocal[SITE_1][pinIdx] = (railVal[SITE_1][pinIdx] - measureILocal[SITE_1][pinIdx]*1.68 - measureVLocal[SITE_1][pinIdx]) * measureILocal[SITE_1][pinIdx] + 0.144;
    }
    dLogMsg.str("");
    dLogMsg << "High Power Mode " << pnName << " Channel Calculate Channel Power" << std::endl;
    constexpr int testIdCalChPwr (1100);
    if(VI100_DcvUtil::isSim())
        calChPwrLocal[SITE_1] = expectCalChPwr;
    testPassed &= VI100_DcvUtil::DLog(
        /* testID    */ testIdCalChPwr + testIdDiff,
        /* utl_IPinML*/ localiPins,
        /* FloatS1D  */ calChPwrLocal[SITE_1],
        /* expected  */ expectCalChPwr,
        /* loLim     */ expectCalChPwr * 0.9,
        /* hiLim     */ expectCalChPwr * 1.1,
        /* scaling   */ DCV::DLOG_SCALE_NONE,
        /* units     */ DCV::DLOG_UNIT_WATT,
        /* comment   */ dLogMsg.str().c_str(),
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR);
    if (isNChan) // N, Datalog power all channels: calculate: (Vrp – 0.7 – Im * 1.68 - Vm)*Im + 0.144W
        expectCalChPwr = (expectedRails - 0.7 - expectedMI*1.68 - expectedMV) * expectedMI + 0.144;
    else // P, Datalog power all channels: calculate: (Vrp – Im * 1.68 - Vm)*Im + 0.144W
        expectCalChPwr = (expectedRails - expectedMI*1.68 - expectedMV) * expectedMI + 0.144;
    pinIdx = 0;
    for(utl_IPinMLIter pinItr = remoteiPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
        if (isNChan) // N
            calChPwrRemote[SITE_1][pinIdx] = (railVal[SITE_1][pinIdx] - 0.7 - measureIRemote[SITE_1][pinIdx]*1.68 - measureVRemote[SITE_1][pinIdx]) * measureIRemote[SITE_1][pinIdx] + 0.144;
        else // P
            calChPwrRemote[SITE_1][pinIdx] = (railVal[SITE_1][pinIdx] - measureIRemote[SITE_1][pinIdx]*1.68 - measureVRemote[SITE_1][pinIdx]) * measureIRemote[SITE_1][pinIdx] + 0.144;
    }
    dLogMsg.str("");
    dLogMsg << "High Power Mode " << pnName << " Channel Calculate Channel Power" << std::endl;
    if(VI100_DcvUtil::isSim())
        calChPwrRemote[SITE_1] = expectCalChPwr;
    testPassed &= VI100_DcvUtil::DLog(
        /* testID    */ testIdCalChPwr + testIdDiff,
        /* utl_IPinML*/ remoteiPins,
        /* FloatS1D  */ calChPwrRemote[SITE_1],
        /* expected  */ expectCalChPwr,
        /* loLim     */ expectCalChPwr * 0.9,
        /* hiLim     */ expectCalChPwr * 1.1,
        /* scaling   */ DCV::DLOG_SCALE_NONE,
        /* units     */ DCV::DLOG_UNIT_WATT,
        /* comment   */ dLogMsg.str().c_str(),
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR);

    Cosmos::MicroSecDelay::wait(2000); //default is 2ms
    
    VI.MeasureVAverage(localPins, measureVCh1, expectVal);
    g_dcv_meter->make_meter_measurement(meterMeasureV);
    
    int measureDlogId = 100;
    dLogMsg.str("");
    dLogMsg << "FV = " << vForce << "V / Local Kelvin / DMM MV" << std::endl;
    
    double fvExpect(vForce);
    double fvLoLim = vForce - (fabs(vForce) * fvGainSpec + fvOffsetSpec);
    double fvHiLim = vForce + (fabs(vForce) * fvGainSpec + fvOffsetSpec);
    
    double fvMvExpect(vForce);
    double fvMvLoLim = fvLoLim - (fabs(vForce) * mvGainSpec + mvOffsetSpec);
    double fVMvHiLim = fvHiLim + (fabs(vForce) * mvGainSpec + mvOffsetSpec);
    
    double mvExpect(0.0);
    double mvLoLim = -mvOffsetSpec;
    double mvHiLim = mvOffsetSpec;
    
    if (VI100_DcvUtil::isSim())
        meterMeasureV = fvExpect;
    
    testPassed &= GenericDlog::DLog(
        /* testID   */ measureDlogId,
        /* slot     */ slot,
        /* chan     */ chan,
        /* value    */ meterMeasureV,
        /* expected */ fvExpect,
        /* loLim    */ fvLoLim,
        /* hiLim    */ fvHiLim,
        /* scaling  */ DCV::DLOG_SCALE_AUTO,
        /* units    */ DCV::DLOG_UNIT_VOLT,
        /* comment  */ dLogMsg.str().c_str(),
        /* numDigits*/ DCV::DlogDefaultPrecision,
        /*          */ DCV::STDF_RATIO_LINEAR);
    
    dLogMsg.str("");
    dLogMsg << "FV = " << vForce << "V / Local Kelvin / ADC MV" << std::endl;
    measureDlogId += 10;
    if (VI100_DcvUtil::isSim())
        measureVCh1[SITE_1][0] = fvMvExpect;
    
    testPassed &= GenericDlog::DLog(
        /* testID   */ measureDlogId,
        /* slot     */ slot,
        /* chan     */ chan,
        /* value    */ measureVCh1[SITE_1][0],
        /* expected */ fvMvExpect,
        /* loLim    */ fvMvLoLim,
        /* hiLim    */ fVMvHiLim,
        /* scaling  */ DCV::DLOG_SCALE_AUTO,
        /* units    */ DCV::DLOG_UNIT_VOLT,
        /* comment  */ dLogMsg.str().c_str(),
        /* numDigits*/ DCV::DlogDefaultPrecision,
        /*          */ DCV::STDF_RATIO_LINEAR);
        
    double diffV = measureVCh1[SITE_1][0] - meterMeasureV;
    dLogMsg.str("");
    dLogMsg << "FV = " << vForce << "V / Local Kelvin / ADC MV - DMM" << std::endl;
    measureDlogId += 10;
    if (VI100_DcvUtil::isSim())
        diffV = measureVCh1[SITE_1][0] - meterMeasureV;
    
    testPassed &= GenericDlog::DLog(
        /* testID   */ measureDlogId,
        /* slot     */ slot,
        /* chan     */ chan,
        /* value    */ diffV,
        /* expected */ mvExpect,
        /* loLim    */ mvLoLim,
        /* hiLim    */ mvHiLim,
        /* scaling  */ DCV::DLOG_SCALE_AUTO,
        /* units    */ DCV::DLOG_UNIT_VOLT,
        /* comment  */ dLogMsg.str().c_str(),
        /* numDigits*/ DCV::DlogDefaultPrecision,
        /*          */ DCV::STDF_RATIO_LINEAR);

    VI.ForceV(viAPins, 0.0, VI100_DcvUtil::r25V);    
    VI.Gate(viAPins, VI_GATE_OFF_LOZ);
    VI.Initialize(viAPins);
    VI100_DcvUtil::SafeMode(viAiPins);
    g_dcv_meter->DisconnectDVM(slot);
    g_dcv_meter->meter_reset();
    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N", false);
    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N", false);
    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_DHF", false);
    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLF_DLF", false);
    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N", false);
    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N", false);

    VI100_DcvUtil::ConnectCalBusToBackplane(localiPins, VI100_DcvUtil::HS | VI100_DcvUtil::LS | VI100_DcvUtil::HF | VI100_DcvUtil::LF, VI100_DcvUtil::DISCONNECT);
    VI100_DcvUtil::ConnectSegmentCalSwitches(localiPins, VI100_DcvUtil::SW_HS_LS | VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::DISCONNECT);
    VI100_DcvUtil::ConnectChannelSwitches(localiPins, VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL | VI100_DcvUtil::HS_CAL, VI100_DcvUtil::DISCONNECT);
    VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::DISCONNECT);
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::LS_GND | VI100_DcvUtil::HS_LCL, VI100_DcvUtil::CONNECT);
//    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N",  false);
//    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N",  false);
//    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHS_BHF",  false);
//    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLS_BLF",  false);
//    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_DHF",  false);
//    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLF_DLF",  false);
//    VI100_DcvUtil::ConnectCalBusToBackplane(localiPins, VI100_DcvUtil::CALBUS_ALL, VI100_DcvUtil::DISCONNECT);
//    VI100_DcvUtil::ConnectSegmentCalSwitches(localiPins, VI100_DcvUtil::SW_HS_LS | VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::DISCONNECT);
//    VI100_DcvUtil::ConnectChannelSwitches(localiPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
//    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::LS_GND | VI100_DcvUtil::HS_LCL, VI100_DcvUtil::CONNECT);

    return testPassed;
}



// ---------------------------------------------------------------------------

void VI100_FullCurrentAccuracyTest::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}
