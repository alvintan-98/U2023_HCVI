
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
// Module: VI100_TemperatureMonitor.cpp
//
// Purpose: This test check the components on the instrument
//          are within the acceptable temperature range
// History:
//          06/08/2021  -Wayne Wang  -Rev. 1.0  Created
//          09/14/2021                          Added Temp sensor(Read by i2c)
//
//////////////////////////////////////////////////////////////////////////

#include "VI100_TemperatureMonitor.h"
#include "VI100_Check_TestID_Registry.h"
#include "../common/VI100_DiagUtil.h"
#include "../common/VI100_Cal_Vrf_TestID_Registry.h"
#include "UDSDiagSupport.h"                          // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "DCVBase.h"
#include "config/phx_vi100/VI100Globals.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"  // VI100 register defs
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "support_lib/vi100/config/vi100CalData.h"
#include "support_lib/vi100/config/vi100ConfigSupport.h"

using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace LTXC::PHX_VI100;
using namespace LTXC::PHX_VI100::SEG1::VIC;
using namespace LTXC::VI100_SUP_LIB;

// ============================================================================
// Temperature
// Log the temperatures of the PA164 (1 per chan),  Force Dacs (1 per bank (4 chans)), and the VIC Fpga.
// 1. Iterate through each segment (use SegmentRsrcIter)
// 2. Enable update of the temperature readings for all channels by writing all 1s (0xffff) to bits [0:15] of XADC_CSR.
// 3. Write 0 to XADC_READ_P to set the address pointer to the first memory location
// 4. Read back temperatures of each channel PA164, each Bank Force Dac temperature,
//    and the VIC Fpga temperature and datalog each value
//    a. Need to multiply by the appropriate LSB and offset
//
// 5. Disable the continuous update of the temperature readings by clearing the XADC_CSR Enable field.
// Note: For the 8-Chan prototype board, only channels 1-8, and banks 1-2 will be valid.
// ============================================================================

LTXC::DCVAPI::DiagStatus VI100_TemperatureMonitor::Execute(const utl_IPinML& iPins)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter segItr(iPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
        reg.setResource(*segItr);
        int muxSel = XADC_CSR_DBG_AMUX_WE;
        reg.write(XADC_CSR, muxSel);
        Cosmos::MicroSecDelay::wait(1000);
    }

    // Temperature sensor. Read by XADC_CSR.
    const double PA164_LSB_VALUE     = XADC_READ_VAL_LSB_arr[0];
    const double FORCE_DAC_LSB_VALUE = XADC_READ_VAL_LSB_arr[3];
    const double VIC_LSB_VALUE       = XADC_READ_VAL_LSB_arr[4];
    
    bool testTempI2C  = false;
    bool testTempXADC = false;
    bool testDeltaTempPA164 = false;
    int verbose = 0;    
    int dcvMode = 0;    
    double forceV(0.0);
    int loop(0);
    double delayTime(0.0);
    bool enableMIDlog(false);
    DiagSupportLib::GetTaskParameter("TestDeltaTempPA164", testDeltaTempPA164, false /*default*/);
    if(testDeltaTempPA164 != true) {
        DiagSupportLib::GetCharParameter("TestTempI2C", testTempI2C);
        DiagSupportLib::GetCharParameter("TestTempXADC", testTempXADC);
    }
    else {
        DiagSupportLib::GetCharParameter("ForceV", forceV);
        DiagSupportLib::GetCharParameter("Loop", loop);
        DiagSupportLib::GetCharParameter("DelayTime", delayTime);
        DiagSupportLib::GetCharParameter("EnableMIDlog", enableMIDlog);
    }
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    

    if (dcvMode == DCV::checker)
        DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    else
        DCV::GenericDlog::useRegistry(VI100_cal_vrf_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Translate utl_IPinML to Core::Resource
    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());

    int  testId(0);
    bool testPassed(true);
    double expValue(0.0), loLim(0.0), hiLim(0.0);
    std::stringstream dLogMsg;
    dLogMsg.str("");

    // Read Temp sensor(I2C). Slot serial.
    if (testTempI2C == true) {
        for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr) {
            Core::HWContext::ResourcePusher push(hwc, *slotItr);
            Core::SensorMgr const &sensorMgr((*slotItr).getInstrument().getBus().getSensorMgr());
            Cosmos::ArrayOfDouble temps;
            Cosmos::ArrayOfInt calIdxs;
            Cosmos::ArrayOfString names;
            sensorMgr.blockRead(hwc, temps);
            sensorMgr.ids(calIdxs, names);
            // temps and calIdxs, names should be the same size
            for (int idx(0), len(temps.size()); idx < len; ++idx) {
                std::string const &name(names[idx]);
                DiagSupportLib::GetTaskLimits(name.c_str(), expValue, loLim, hiLim, 0.0, 0.0, 0.0);
                dLogMsg.str("");
                dLogMsg << name << " Temperature";

                int const calIdx(calIdxs[idx]);
                int testIdTemp(calIdx * 100);
                bool const isInletRidercard(calIdx == PHX_VI100::Inlet_Ridercard);
                if (isInletRidercard)
                    testIdTemp -= 90;
                else if (calIdx > PHX_VI100::Inlet_Ridercard)
                    testIdTemp -= 100;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ testId + testIdTemp,
                    /* slot     */ slotItr->getSlotId(),
                    /* chan     */ (isInletRidercard) ? 17 : 0, // Read Temp sensor per slot, therefore set chan=0.
                    /* value    */ (VI100_DcvUtil::isSim()) ? expValue : temps[idx],
                    /* expected */ expValue,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_NONE,
                    /* units    */ DCV::DLOG_UNIT_DEGREE,
                    /* comment  */ dLogMsg.str().c_str());
            }
        }
    }

    int segIdx(0);
    int addressCnt(0);
    int chanInfo(0);
    double lsbValue(0.0);
    double offsetValue(0.0);
    const int ADDRESS_PTR[] = { 0,  1,  2,  3,  4,  5,  6,  7, 8, 9, 10, 11, 12, 13, 14, 15, // PA164 Ch1-16
                                28, 29, 30, 31, // Force DAC Bank1-4
                                32 };           // VIC
    int PA164_BEGIN_CHANNEL(0);
    int FORCE_DAC_BEGIN_CHANNEL(0);
    int FORCE_DAC_END_CHANNEL(0);
    int VIC_CHANNEL(0);
    int boardType(0);//NGVI8 = 1, VI100_16 = 2, VI100_32 =2
    // Iterate through each segment
    if (testTempXADC == true) {
        for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {
    
            int slot = (*segItr).getSlotId();
            {
                PA164_BEGIN_CHANNEL     = 0;
                FORCE_DAC_BEGIN_CHANNEL = 28;
                FORCE_DAC_END_CHANNEL   = 31;
                VIC_CHANNEL             = 32;
                boardType = 2;
            }
            // get the segment index
            const Resource &rsrc(*segItr);
            int chan = (rsrc.getFirstResourceItem().getInstrRelativeId() / NUM_RESOURCES_PER_CHANNEL) + 1;
            segIdx   = chan / MAX_CHANNELS_PER_SEGMENT;
    
            Core::Register &reg(hwc.getRegister());
            reg.setResource(*segItr);
            // TODO: Revert after integration FS 0.36 and corresponding FW
            reg.write(XADC_CSR, XADC_CSR_STIME_WE || (3 << XADC_CSR_STIME_OFFSET));
    
            for (const auto &addressPtr : ADDRESS_PTR) {
                if (boardType == 1 && ((addressPtr > 7 && addressPtr < 16) || addressPtr == 30 || addressPtr == 31))
                    continue;
                if (addressPtr == PA164_BEGIN_CHANNEL) {
                    // Write 0 to XADC_READ_P to set the address pointer to the first memory location
                    reg.write(XADC_READ_P, PA164_BEGIN_CHANNEL);
                    DiagSupportLib::GetTaskLimits("PA164Temperature", expValue, loLim, hiLim, 0.0, 0.0, 0.0);
                    addressCnt  = 0;
                    lsbValue    = PA164_LSB_VALUE;
                    offsetValue = VI100_DcvUtil::PA164_OFFSET_VALUE;
                    testId      = 500;
                    dLogMsg.str("");
                    dLogMsg << "PA164 Temperature";
                }
                else if (addressPtr == FORCE_DAC_BEGIN_CHANNEL) {
                    reg.write(XADC_READ_P, FORCE_DAC_BEGIN_CHANNEL);
                    DiagSupportLib::GetTaskLimits("ForceDacTemperature", expValue, loLim, hiLim, 0.0, 0.0, 0.0);
                    addressCnt  = 0;
                    lsbValue    = FORCE_DAC_LSB_VALUE;
                    offsetValue = VI100_DcvUtil::FORCE_DAC_OFFSET_VALUE;
                    testId      = 600;
                    dLogMsg.str("");
                    dLogMsg << "Force Dac Bank Temperature";
                }
                else if (addressPtr == VIC_CHANNEL) {
                    reg.write(XADC_READ_P, VIC_CHANNEL);
                    DiagSupportLib::GetTaskLimits("VicTemperature", expValue, loLim, hiLim, 0.0, 0.0, 0.0);
                    addressCnt  = 0;
                    lsbValue    = VIC_LSB_VALUE;
                    offsetValue = VI100_DcvUtil::VIC_OFFSET_VALUE;
                    testId      = 700;
                    dLogMsg.str("");
                    dLogMsg << "VIC Temperature";
                }
    
                // Read back temperatures of each channel PA164, each Bank Force Dac temperature,
                // and the VIC Fpga temperature and datalog each value
                //   a. Need to multiply by the appropriate LSB and offset
                Cosmos::MicroSecDelay::wait(5000); // 5ms delay                
                double valXdacRead(-1);
                valXdacRead = (reg.read(XADC_READ) & 0x0FFF); //TODO
                if (verbose)
                  std::cout << "XADC_READ: " << valXdacRead << std::endl;
                valXdacRead = valXdacRead * lsbValue + offsetValue; 
                
                if (VI100_DcvUtil::isSim())
                    valXdacRead = expValue;
    
                // calculate the channel of hydrant address
                if (addressPtr >= FORCE_DAC_BEGIN_CHANNEL && addressPtr <= FORCE_DAC_END_CHANNEL) { // for ForceADC bank
                    chanInfo = addressCnt*4 + (segIdx * MAX_CHANNELS_PER_SEGMENT) + 1;
                    testId = 600 + chanInfo;
                }
                else // for PA164 , VIC
                    chanInfo = addressCnt + (segIdx * MAX_CHANNELS_PER_SEGMENT) + 1;
                
                testPassed &= GenericDlog::DLog(
                    /* testID   */ testId,
                    /* slot     */ slot,
                    /* chan     */ chanInfo,
                    /* value    */ valXdacRead,
                    /* expected */ expValue,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_NONE,
                    /* units    */ DCV::DLOG_UNIT_DEGREE, // for temperature
                    /* comment  */ dLogMsg.str().c_str());
    
                ++addressCnt;
            } // ADDRESS_PTR
        } // SegmentRsrcIter
    }

    UTL::PinML viOnePerSlotPins;
    utl_IPinML viOnePerSlotiPins;
    VI100_DcvUtil::GetOnePinPerSlot(iPins, viOnePerSlotPins, viOnePerSlotiPins, -1);
    if (testDeltaTempPA164 == true) {
        // Dump measure data to csv file
        auto dataPath = "/tmp";
        std::stringstream filePath;
        filePath << dataPath << "/ExtendedTeamperatureMonitor.csv";
        std::ofstream myFile;
    
        myFile.open(filePath.str());
        myFile << "Slot, Chan, Sec, Temperature" << std::endl;
        myFile.close();
        
        std::vector<double> tempDataVec;
        std::vector<int> slotVec;
        std::vector<int> chanVec;
        std::vector<int> delayTimeVec;
        
        std::vector<double> perChTempDataVec;
        std::vector<int> perChSlotVec;
        std::vector<int> perChSlotChanVec;
        UTL::PinML viAPins;
        utl_IPinML viAiPins;
        VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
        VI.SetRailsV(viAPins, 20, -1.5);
        VI100_DcvUtil::SafeMode(viAiPins);
        VI100_DcvUtil::ConnectVI100CalResistor(viAiPins, 0.5, VI100_DcvUtil::CONNECT);
        VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
        VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
        VI.SetMeasureIRange(viAPins, VI100_DcvUtil::r50mA);
        VI.SetClampsI(viAPins, VI100_DcvUtil::r50mA, -VI100_DcvUtil::r50mA);
        VI.ForceV(viAPins, forceV);
        VI.Gate(viAPins, VI_GATE_ON);
        VI.Wait(viAPins);
        for(int looping=0; looping<=loop; ++looping) {
            if(looping != 0)
                Cosmos::MicroSecDelay::wait(delayTime*1e6);
            if(enableMIDlog) {
                FloatM1D measureI(viAiPins.GetNumPins());
                FloatM simM = 0.0;
                int measureDlogId = 100;
                double expectdValue = 0.05;
                double loLim = expectdValue - expectdValue * 0.05;
                double hiLim = expectdValue + expectdValue * 0.05;
                std::stringstream measureDlogMsg;
                measureDlogMsg << "ADC MI";
                VI.MeasureIAverage(viAPins, measureI, simM);
                testPassed &= VI100_DcvUtil::DLog(
                    /* testID    */ measureDlogId,
                    /* utl_IPinML*/ viAiPins,
                    /* FloatS1D  */ measureI[SITE_1],
                    /* expected  */ expectdValue,
                    /* loLim     */ loLim,
                    /* hiLim     */ hiLim,
                    /* scaling   */ DCV::DLOG_SCALE_AUTO,
                    /* units     */ DCV::DLOG_UNIT_AMP,
                    /* comment   */ measureDlogMsg.str().c_str(),
                    /* numDigits */ DCV::DlogDefaultPrecision,
                    /*           */ DCV::STDF_RATIO_LINEAR
                    );
            }
            for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {
                int slot = (*segItr).getSlotId();
                {
                    PA164_BEGIN_CHANNEL     = 0;
                    FORCE_DAC_BEGIN_CHANNEL = 28;
                    FORCE_DAC_END_CHANNEL   = 31;
                    VIC_CHANNEL             = 32;
                    boardType = 2;
                }
                // get the segment index
                const Resource &rsrc(*segItr);
                int chan = (rsrc.getFirstResourceItem().getInstrRelativeId() / NUM_RESOURCES_PER_CHANNEL) + 1;
                segIdx   = chan / MAX_CHANNELS_PER_SEGMENT;
                
                Core::Register &reg(hwc.getRegister());
                reg.setResource(*segItr);
                reg.write(XADC_CSR, XADC_CSR_STIME_WE || (3 << XADC_CSR_STIME_OFFSET));
        
                for (const auto &addressPtr : ADDRESS_PTR) {
                    if (boardType == 1 && ((addressPtr > 7 && addressPtr < 16) || addressPtr == 30 || addressPtr == 31))
                        continue;
                    if (addressPtr > 16)
                        continue;
                    if (addressPtr == PA164_BEGIN_CHANNEL) {
                        // Write 0 to XADC_READ_P to set the address pointer to the first memory location
                        reg.write(XADC_READ_P, PA164_BEGIN_CHANNEL);
                        DiagSupportLib::GetTaskLimits("PA164Temperature", expValue, loLim, hiLim, 0.0, 0.0, 0.0);
                        addressCnt  = 0;
                        lsbValue    = PA164_LSB_VALUE;
                        offsetValue = VI100_DcvUtil::PA164_OFFSET_VALUE;
                        testId      = 200;
                        dLogMsg.str("");
                        dLogMsg << "PA164 Temperature";
                    }
        
                    // Read back temperatures of each channel PA164, each Bank Force Dac temperature,
                    // and the VIC Fpga temperature and datalog each value
                    //   a. Need to multiply by the appropriate LSB and offset
                    //Cosmos::MicroSecDelay::wait(5000); // 5ms delay
                    double valXdacRead(-1);
                    valXdacRead = (reg.read(XADC_READ) & 0x0FFF); //TODO
                    if (verbose)
                      std::cout << "XADC_READ: " << valXdacRead << std::endl;
                    valXdacRead = valXdacRead * lsbValue + offsetValue;
                    
                    if (VI100_DcvUtil::isSim())
                        valXdacRead = expValue;
        
                    // caluculate the chaanel of hydrant address
                    chanInfo = addressCnt + (segIdx * MAX_CHANNELS_PER_SEGMENT) + 1;
                    
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ testId,
                        /* slot     */ slot,
                        /* chan     */ chanInfo,
                        /* value    */ valXdacRead,
                        /* expected */ expValue,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_NONE,
                        /* units    */ DCV::DLOG_UNIT_DEGREE, // for temperature
                        /* comment  */ dLogMsg.str().c_str());
                    tempDataVec.push_back(valXdacRead);
                    slotVec.push_back(slot);
                    chanVec.push_back(chanInfo);
                    delayTimeVec.push_back(looping*delayTime);
                    ++addressCnt;
                } // ADDRESS_PTR
            } // SegmentRsrcIter
            
            for(utl_IPinMLIter slotItr = viOnePerSlotiPins.Begin(); !slotItr.End(); ++slotItr) {
                std::vector<double> perSlotTempDataVec;
                std::vector<int> perSlotSlotVec;
                std::vector<int> perSlotChanVec;
                int slot = (*slotItr).GetBoardSlot();
                double sum(0.0), max(0.0), min(0.0), avg(0.0);
                for(unsigned int idx=0; idx<tempDataVec.size();++idx) {
                    if(slotVec[idx] == slot) {
                        perSlotTempDataVec.push_back(tempDataVec[idx]);
                        perSlotSlotVec.push_back(slotVec[idx]);
                        perSlotChanVec.push_back(chanVec[idx]);
                    }
                }
                for(unsigned int idx=0; idx<perSlotTempDataVec.size();++idx)
                    sum += perSlotTempDataVec[idx];
                min = *min_element(perSlotTempDataVec.begin(), perSlotTempDataVec.end());
                max = *max_element(perSlotTempDataVec.begin(), perSlotTempDataVec.end());
                avg = (sum - max -min) / (perSlotTempDataVec.size() - 2);
                auto minIdx = find(perSlotTempDataVec.begin(), perSlotTempDataVec.end(), min);
                int indexMin = minIdx - perSlotTempDataVec.begin();
                auto maxIdx = find(perSlotTempDataVec.begin(), perSlotTempDataVec.end(), max);
                int indexMax = maxIdx - perSlotTempDataVec.begin();
                
                //mean
                dLogMsg.str("");
                dLogMsg << "Mean Temperature / Force " << forceV << "V / Delay Time " << delayTime*looping << "sec";
                testPassed &= GenericDlog::DLog(
                    /* testID   */ 300,
                    /* slot     */ slot,
                    /* chan     */ 0,
                    /* value    */ avg,
                    /* expected */ expValue,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_NONE,
                    /* units    */ DCV::DLOG_UNIT_DEGREE, // for temperature
                    /* comment  */ dLogMsg.str().c_str());
                //lowest temperature channel
                dLogMsg.str("");
                dLogMsg << "Lowest Temperature Channel / Force " << forceV << "V / Delay Time " << delayTime*looping << "sec";
                testPassed &= GenericDlog::DLog(
                    /* testID   */ 400,
                    /* slot     */ perSlotSlotVec[indexMin],
                    /* chan     */ perSlotChanVec[indexMin],
                    /* value    */ perSlotTempDataVec[indexMin],
                    /* expected */ expValue,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_NONE,
                    /* units    */ DCV::DLOG_UNIT_DEGREE, // for temperature
                    /* comment  */ dLogMsg.str().c_str());
                
                //highest temperature channel    
                dLogMsg.str("");
                dLogMsg << "Highest Temperature Channel / Force " << forceV << "V / Delay Time " << delayTime*looping << "sec";
                testPassed &= GenericDlog::DLog(
                    /* testID   */ 500,
                    /* slot     */ perSlotSlotVec[indexMax],
                    /* chan     */ perSlotChanVec[indexMax],
                    /* value    */ perSlotTempDataVec[indexMax],
                    /* expected */ expValue,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_NONE,
                    /* units    */ DCV::DLOG_UNIT_DEGREE, // for temperature
                    /* comment  */ dLogMsg.str().c_str());
                    
                perSlotTempDataVec.clear();
                perSlotSlotVec.clear();
                perSlotChanVec.clear();
            }
            if(looping > 0) {
                for(utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr) {
                    int slot = (*pinItr).GetBoardSlot();
                    int chan = (*pinItr).GetBoardChannel() + 1;
                    double perChDeltaTemp(0.0);
                    for(unsigned int idx=0; idx<tempDataVec.size();++idx) {
                        if(slotVec[idx] == slot && chanVec[idx] == chan && delayTimeVec[idx] == 0) {
                            perChTempDataVec.push_back(tempDataVec[idx]);
                            perChSlotVec.push_back(slotVec[idx]);
                            perChSlotChanVec.push_back(chanVec[idx]);
                        }
                        if(slotVec[idx] == slot && chanVec[idx] == chan && delayTimeVec[idx] == looping*delayTime) {
                            perChDeltaTemp = tempDataVec[idx] - perChTempDataVec[0];
                            
                            if (VI100_DcvUtil::isSim())
                                perChDeltaTemp = 0;
                            dLogMsg.str("");
                            dLogMsg << "PA164 Delta Temperature / Force " << forceV << "V / Delay Time " << delayTime*(looping) << "sec";
                            testPassed &= GenericDlog::DLog(
                                /* testID   */ 600,
                                /* slot     */ perChSlotVec[0],
                                /* chan     */ perChSlotChanVec[0],
                                /* value    */ perChDeltaTemp,
                                /* expected */ 0,
                                /* loLim    */ -10,
                                /* hiLim    */ 10,
                                /* scaling  */ DCV::DLOG_SCALE_NONE,
                                /* units    */ DCV::DLOG_UNIT_DEGREE, // for temperature
                                /* comment  */ dLogMsg.str().c_str());
                            perChTempDataVec.clear();
                            perChSlotVec.clear();
                            perChSlotChanVec.clear();
                        }
                    }
                }
            }
        }
        VI.ForceV(viAPins, 0);
        VI.Gate(viAPins, VI_GATE_OFF_LOZ);
        VI100_DcvUtil::SafeMode(viAiPins);
        VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
        VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
        VI100_DcvUtil::ConnectVI100CalResistor(viAiPins, 0.5, VI100_DcvUtil::DISCONNECT);
        VI.Initialize(viAPins);
        VI.EnableAutomaticRails(viAPins);
        
        // Dump measure data to csv file
        myFile.open(filePath.str(), fstream::app);
        for (unsigned int index = 0; index < tempDataVec.size(); ++index) {
            myFile << std::dec << slotVec[index]
            << "," << std::dec << chanVec[index]
            << "," << std::dec << delayTimeVec[index]
            << "," << std::dec << tempDataVec[index] << std::endl;
    }
    myFile.close();
    }
    
    return DCVAPI::DIAGSTATUS_PASS;
}

