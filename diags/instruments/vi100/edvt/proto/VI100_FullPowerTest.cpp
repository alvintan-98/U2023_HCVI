/*************************************************************************\
 * (c) Copyright 2022-2025, Cohu, Inc.                                     *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_FullPowerTest.cpp
//
// Purpose:
//
// Description:
//
// History:
//
//////////////////////////////////////////////////////////////////////////

#include "VI100_FullPowerTest.h"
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

#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "support_lib/vi100/sharkfin/vi100Sharkfin.h"
#include "dev/DcvPowerMonitor.h"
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

bool dlogAllTempMons(utl_IPinML& iPins, int uniqueTestId, int verbose){
  bool testTempI2C  (true);
  bool testTempXADC (true);

  // Temperature sensor. Read by XADC_CSR.
  const double PA164_LSB_VALUE     = XADC_READ_VAL_LSB_arr[0];
  const double FORCE_DAC_LSB_VALUE = XADC_READ_VAL_LSB_arr[3];
  const double VIC_LSB_VALUE       = XADC_READ_VAL_LSB_arr[4];

  // Translate utl_IPinML to Core::Resource
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());

  bool testPassed(true);
  int testId(0);
  double expValue(0.0), loLim(0.0), hiLim(0.0);
  std::stringstream dLogMsg;
  dLogMsg.str("");

  utl_IPinMLIter pinItr = iPins.Begin();
  int slot = (*pinItr).GetBoardSlot();
  // Read Temp sensor(I2C). Slot serial.
  if (testTempI2C == true) {
    Core::SensorMgr const &sensorMgr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot)->getBus().getSensorMgr());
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
          /* testID   */ uniqueTestId + testId + testIdTemp,
          /* slot     */ slot,
          /* chan     */ (isInletRidercard) ? 17 : 0, // Read Temp sensor per slot, therefore set chan=0.
          /* value    */ (VI100_DcvUtil::isSim()) ? expValue : temps[idx],
          /* expected */ expValue,
          /* loLim    */ loLim,
          /* hiLim    */ hiLim,
          /* scaling  */ DCV::DLOG_SCALE_NONE,
          /* units    */ DCV::DLOG_UNIT_DEGREE,
          /* comment  */ dLogMsg.str().c_str());
    }
  } // if (testTempI2C == true)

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
  // Iterate through each segment
  if (testTempXADC == true) {
    for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {
      PA164_BEGIN_CHANNEL     = 0;
      FORCE_DAC_BEGIN_CHANNEL = 28;
      FORCE_DAC_END_CHANNEL   = 31;
      VIC_CHANNEL             = 32;
      // get the segment index
      const Resource &rsrc(*segItr);
      int chan = (rsrc.getFirstResourceItem().getInstrRelativeId() / NUM_RESOURCES_PER_CHANNEL) + 1;
      segIdx   = chan / MAX_CHANNELS_PER_SEGMENT;

      Core::Register &reg(hwc.getRegister());
      reg.setResource(*segItr);
      // TODO: Revert after integration FS 0.36 and corresponding FW
      reg.write(XADC_CSR, XADC_CSR_STIME_WE || (3 << XADC_CSR_STIME_OFFSET));

      // Enable update of the temperature readings for all channels by writing all 1s (0xffff) to bits [0:15] of XADC_CSR.
      //int writeRegData = XADC_CSR_EN_WE | (XADC_CSR_EN & 0xFFFF);
      //reg.write(XADC_CSR, writeRegData);

      for (const auto &addressPtr : ADDRESS_PTR) {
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

        // caluculate the chaanel of hydrant address
        if (addressPtr >= FORCE_DAC_BEGIN_CHANNEL && addressPtr <= FORCE_DAC_END_CHANNEL) // for ForceADC bank
          chanInfo = addressCnt*4 + (segIdx * MAX_CHANNELS_PER_SEGMENT) + 1;
        else // for PA164 , VIC
          chanInfo = addressCnt + (segIdx * MAX_CHANNELS_PER_SEGMENT) + 1;

        testPassed &= GenericDlog::DLog(
            /* testID   */ testId + uniqueTestId,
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

      // Disable the continuous update of the temperature readings by clearing the XADC_CSR Enable field.
      //writeRegData = XADC_CSR_EN_WE;
      //reg.write(XADC_CSR, writeRegData);
    } // SegmentRsrcIter
  }
  return testPassed;
}

bool dlogAllPowerMons(utl_IPinML& iPins){
    // Note: Limits shown below are only for reference. Actual limits are
    // parsed from the XML file
    dcvPwrMonChInfo mon1Channels[] =
    { /*  channel     name                      expected      loLim      hiLim  */
      /*  -------     ----                      --------      -----      -----  */
        {     2,     "P12V_MON_0X80_VH3",        12,           11,        13    },
        {     3,     "P110V_MON_0X80_VH4",       11.88,        10.69,     13.07 },
        {     4,     "P0V9_MON_0X80_VP1",        0.9,          0.7,       1.1   },
        {     5,     "P1V0_MON_0X80_VP2",        1,            0.8,       1.2   },
        {     6,     "P1V1_MON_0X80_VP3",        1.1,          0.9,       1.3   },
        {     7,     "P1V5_MON_0X80_VP4",        1.5,          1.3,       1.7   },
        {     8,     "P1V8_MON_0X80_VP5",        1.8,          1.6,       2     },
        {     9,     "P2V5_MON_0X80_VP6",        2.5,          2.3,       2.7   },
        {     10,    "P3V3_MON_0X80_VP7",        3.3,          3.1,       3.5   }
    };
    
    dcvPwrMonChInfo mon2Channels[] =
    { /*  channel     name                      expected      loLim      hiLim  */
      /*  -------     ----                      --------      -----      -----  */
        {     2,     "P55V_MON_0X82_VH3",        11.83,         10,       13.1  },
        {     4,     "P5V5_MON_0X82_VP1",        5.5,          5.0,       6.0   },
        {     5,     "N5V5_MON_0X82_VP2",        5.5,          5.0,       6.0   },
        {     6,     "P15V5_MON_0X82_VP3",       15,           13,        17    },
        {     7,     "N15V5_MON_0X82_VP4",       15,           13,        17    },
        {     8,     "48V_I_SENSE_0X82_VP5",     0,            0.2,       0.42  },
        {     9,     "P5V_MON_0X82_VP6",         5,            4.5,       5.5   },
        {    10,     "N5V_MON_0X82_VP7",         5,            4.5,       5.5   },
        {    11,     "P15V_MON_0X82_VP8",        15,           13,        17    },
        {    12,     "N15V_MON_0X82_VP9",        15,           13,        17    },
    };

    dcvPwrMonChInfo mon3Channels[] =
    { /*  channel     name                      expected      loLim      hiLim  */
      /*  -------     ----                      --------      -----      -----  */
        {     6,    "P15V5_MEZZ_MON_0X84_VP3",   15.5,        13.5,        17.5  },
        {     7,    "N15V5_MEZZ_MON_0X84_VP4",   15.5,        13.5,        17.5  },
        {     9,    "P5V_MEZZ_MON_0X84_VP6",        5,         4.5,        5.5   },
        {    10,    "N5V_MEZZ_MON_0X84_VP7",        5,         4.5,        5.5   },
        {    11,    "P15V_MEZZ_MON_0X84_VP8",      15,          13,        17    },
        {    12,    "N15V_MEZZ_MON_0X84_VP9",      15,          13,        17    },
    };


    size_t sizeof_mon1 = sizeof(mon1Channels) / sizeof(mon1Channels[0]);
    size_t sizeof_mon2 = sizeof(mon2Channels) / sizeof(mon2Channels[0]);
    size_t sizeof_mon3 = sizeof(mon3Channels) / sizeof(mon3Channels[0]);

    dcvPwrMonInfo pwrMonInfo1 = {
        /* partName      */ "ADM1266",
        /* busName       */ "CpiB2",
        /* devAddr       */  0x80,
        /* numOfChToTest */  sizeof_mon1,
        /* channels      */  mon1Channels
    };

    dcvPwrMonInfo pwrMonInfo2 = {
        /* partName      */ "ADM1266",
        /* busName       */ "CpiB2",
        /* devAddr       */  0x82,
        /* numOfChToTest */  sizeof_mon2,
        /* channels      */  mon2Channels
    };
    
    dcvPwrMonInfo pwrMonInfo3 = {
        /* partName      */ "ADM1266",
        /* busName       */ "CpiB2",
        /* devAddr       */  0x84,
        /* numOfChToTest */  sizeof_mon3,
        /* channels      */  mon3Channels
    };

    bool testPassed(true);
    UTL::PinML viOnePerSlotPins;
    utl_IPinML viOnePerSlotiPins;
    VI100_DcvUtil::GetOnePinPerSlot(iPins, viOnePerSlotPins, viOnePerSlotiPins, -1);

    // Display Power Mon Voltages
    for(utl_IPinMLIter slotItr = viOnePerSlotiPins.Begin(); !slotItr.End(); ++slotItr) {
        UTL::PinML monPins;
        int slot = (*slotItr).GetBoardSlot();
        monPins = UTL_GetPinMLFromPgid((*slotItr).GetPgid());
        utl_IPinML moniPins(UTL_GetInternalPinML(monPins));
        
        // Read task limits from XML file.
        for (unsigned i=0; i < sizeof_mon1; ++i) {
            ostringstream buff;
            buff << mon1Channels[i].voltageName.c_str();
            DiagSupportLib::GetTaskLimits(buff.str().c_str(),
                mon1Channels[i].voltageExpt,
                mon1Channels[i].volLowLimit,
                mon1Channels[i].volHighLimit,
                0.0, 0.0, 0.0);
        }
        for (unsigned i=0; i < sizeof_mon2; ++i) {
            ostringstream buff;
            buff << mon2Channels[i].voltageName.c_str();
            DiagSupportLib::GetTaskLimits(buff.str().c_str(),
                mon2Channels[i].voltageExpt,
                mon2Channels[i].volLowLimit,
                mon2Channels[i].volHighLimit,
                0.0, 0.0, 0.0);
        }
        testPassed &= DcvPowerMonitor::doPowerMonitorTest(pwrMonInfo1, moniPins);
        testPassed &= DcvPowerMonitor::doPowerMonitorTest(pwrMonInfo2, moniPins);
        if (VI100ConfigSupport::getBoardTypeBySlotId(slot) == BoardType::VI100_32_BOARD) {
            for (unsigned i=0; i < sizeof_mon3; ++i) {
                ostringstream buff;
                buff << mon3Channels[i].voltageName.c_str();
                DiagSupportLib::GetTaskLimits(buff.str().c_str(),
                    mon3Channels[i].voltageExpt,
                    mon3Channels[i].volLowLimit,
                    mon3Channels[i].volHighLimit,
                    0.0, 0.0, 0.0);
            }
            testPassed &= DcvPowerMonitor::doPowerMonitorTest(pwrMonInfo3, moniPins);
        }
    }
    return testPassed;
}

void getPosRailVal(utl_IPinML &iPins, FloatM1D &railVal, int verbose){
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

void getNegRailVal(utl_IPinML &iPins, FloatM1D &railVal, int verbose)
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

LTXC::DCVAPI::DiagStatus VI100_FullPowerTest::Execute(const utl_IPinML& iPins)
{
    int  verbose (0);
    bool LowPowerMode (true);
    bool HighPowerModeNChannelOnPA164 (true);
    bool HighPowerModePChannelOnPA164 (true);
    bool HighPowerModeNChannelFromBP (true);
    bool HighPowerModePChannelFromBP (true);
    bool skipSharkfin (false);
    DiagSupportLib::GetCharParameter("Verbose",                   verbose);
    DiagSupportLib::GetCharParameter("TestLowPowerMode",          LowPowerMode);
    DiagSupportLib::GetCharParameter("TestHighPowerModeNChannelOnPA164", HighPowerModeNChannelOnPA164);
    DiagSupportLib::GetCharParameter("TestHighPowerModePChannelOnPA164", HighPowerModePChannelOnPA164);
    DiagSupportLib::GetCharParameter("TestHighPowerModeNChannelFromBP", HighPowerModeNChannelFromBP);
    DiagSupportLib::GetCharParameter("TestHighPowerModePChannelFromBP", HighPowerModePChannelFromBP);
    DiagSupportLib::GetCharParameter("SkipSharkfin",              skipSharkfin);
    bool totalTestPasssed (true);

    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Sharkfin setup ===
    constexpr int sharkfinDutPwrDly = 1e+6;
    constexpr int sharkfinRlyDly    = 3e+6;

    UTL::PinML viPins = UTL_GetPinMLFromPgid(iPins.GetPgid());
    VI.Initialize(viPins);

    PinGroupFilter filtGrpBy1(iPins, 1 );
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
      int thisCage = (*cageItr).first;//use cage # to know what thctl to control
      const utl_IPinML thisCageiPinML = ((*cageItr).second);//this contains all the pins for this cage
    
      //StringS relayName = "K21,K23,K12,U8,K10_1";
      StringS relayName = "K21,K23,K25,K7,K11,K17,K37,K39,K12";//,K18,K8,K15,U8,U12,U16,U20,K10_1,K10_2,K10_3,K10_4";
      VI100Sharkfin sharkfinObj;
      bool enableSharkfinTrace {false};
      if (verbose >= 1)
          enableSharkfinTrace = true;
  
      if(!skipSharkfin) {
        sharkfinObj.SharkfinI2CConfig(enableSharkfinTrace);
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
        //relayName = "K18,K8,K15,U8,U12,U16,U20,K10_1,K10_2";
        relayName = "K18,K8,K15,K10_1,K10_2,K10_3,K10_4";
        sharkfinObj.SharkfinRelay(sharkfinChRly, relayName, RLY_CLOSE);
        //relayName = "K10_3,K10_4";
        //sharkfinObj.SharkfinRelay(sharkfinChRly, relayName, RLY_CLOSE);
        relayName = "U7,U11,U15,U19,U34,U33,U35,U36";
        sharkfinObj.SharkfinRelay(sharkfinChRly, relayName, RLY_CLOSE);
        sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
        Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
        if (verbose) {
          sharkfinObj.SharkfinRelayRead(sharkfinChRly);
          Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
        }
      }
      if (LowPowerMode == true) {
        DCV::GenericDlog::DLogSubtitle("Low Power Mode");
        totalTestPasssed &= LowPowerModeTask(thisCageiPinML);
      }
      if (HighPowerModeNChannelOnPA164 == true) {
        DCV::GenericDlog::DLogSubtitle("High Power Mode N-Channel On PA164");
        totalTestPasssed &= HighPowerModeTask(thisCageiPinML, true, 0);
      }
      if (HighPowerModePChannelOnPA164 == true) {
        DCV::GenericDlog::DLogSubtitle("High Power Mode P-Channel On PA164");
        totalTestPasssed &= HighPowerModeTask(thisCageiPinML, false, 0);
      }
      if (HighPowerModeNChannelFromBP == true) {
        DCV::GenericDlog::DLogSubtitle("High Power Mode N-Channel From BP");
        totalTestPasssed &= HighPowerModeTask(thisCageiPinML, true, 1);
      }
      if (HighPowerModePChannelFromBP == true) {
        DCV::GenericDlog::DLogSubtitle("High Power Mode P-Channel From BP");
        totalTestPasssed &= HighPowerModeTask(thisCageiPinML, false, 1);
      }
      if(!skipSharkfin) {
        // Reset rLoad relay (Set as open)
        sharkfinObj.SharkfinRelaySet(RLY_OPEN);
        sharkfinObj.SharkfinReset();
        if (thisCage == 0)
          sharkfinObj.SharkfinDutPowerDisable();
        else
          sharkfinObj.SharkfinDutPowerDisable(32);
        Cosmos::MicroSecDelay::wait(sharkfinDutPwrDly);
      }
    } // cageItr

    return (totalTestPasssed == true) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ----------------------------------------------------------------------------

// 3.  Low Power Mode: Program the setup with standard APIs for the VI100
// a.  Connect HS_A, HF_A, LS on all Channels to the DUT board,
// b.  Program all channels remote kelvin, FV=0, 500mA range, Iclamp = +/-100mA
// c.  Trap to wait (for up to 15-20minutes)
// d.  Datalog all temperature sensors on the board (PA164, DAC, inlet, outlet, etc)

bool VI100_FullPowerTest::LowPowerModeTask(const utl_IPinML& iPins)
{

    int    verbose    (0);
    int    sampleSize (2048);
    int    lowPowerWaitTime(0);

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("Samples", sampleSize);
    DiagSupportLib::GetCharParameter("LowPowerWaitTime", lowPowerWaitTime);

    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    // a.  Connect HS_A, HF_A, LS on all Channels to the DUT board,
    VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);

    // b.  Program all channels remote kelvin, FV=0, 500mA range, Iclamp = +/-100mA
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
    VI.SetMeasureIRange(viAPins, VI100_DcvUtil::r500mA);
    VI.SetClampsI(viAPins, 100e-3, -100e-3);
    VI.ForceV(viAPins, 0.0);

    // c.  Trap to wait (for up to 15-20minutes)
    //DCV::GenericDlog::DLogPassMessage(0, 0, 0, "At Breakpoint in Low Power Mode", "Trap to Wait");
    Cosmos::MicroSecDelay::wait(lowPowerWaitTime); //default is 10ms

    // d.  Datalog all temperature sensors on the board (PA164, DAC, inlet, outlet, etc)
    bool testPassed = dlogAllTempMons(viAiPins, 1000, verbose);
    VI.Initialize(viAPins);
    VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::DISCONNECT);
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::LS_GND | VI100_DcvUtil::HS_LCL, VI100_DcvUtil::CONNECT);
    return testPassed; //TODO
}

// ---------------------------------------------------------------------------

// 4.	High Power Mode – N-Channel transistor
// a.	Program on all channels Irng = 500mA, Vrng = 25V, Auto Rails, FV=22.1V, Iclamp = +/-122mA, (this value may need to adjust slightly if it violates SW power limit)
// b.	Datalog all temperature sensors on the board (PA164, DAC, inlet, outlet, etc)
// c.	Gate:on (Power in output stage: 3.17W)
// d.	Datalog measure current all channels (Im): expect 0.124A
// e.	Datalog measure voltage all channels (Vm): expect 0V
// f.	Datalog positive rail voltage all banks (Vrp): expect 26.1V
// g.	Datalog power all channels : calculate: (Vrp – 0.6 – Im * 1.68 - Vm)*Im + 0.2395W: expect 3.38W
// h.	Wait 1 min (this wait time needs to be a char parameter for engineering adjustment)
// i.	Datalog all temperature sensors on the board (PA164, DAC, inlet, outlet, etc)
// j.	Datalog all power monitor measurements
// k.	Gate:off all channels

bool VI100_FullPowerTest::HighPowerModeTask(const utl_IPinML& iPins, bool isNChan, int testPosition)
{

    int    verbose    (0);
    int    sampleSize (2048);
    int    highPowerWaitTime(0);
    int    coolDownWaitTime(0);

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("Samples", sampleSize);
    DiagSupportLib::GetCharParameter("HighPowerWaitTime", highPowerWaitTime);
    DiagSupportLib::GetCharParameter("CoolDownWaitTime", coolDownWaitTime);

    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    
    // Connect HS_A, HF_A, LS on all Channels to the DUT board,
    VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);

    // b.  Datalog all temperature sensors on the board (PA164, DAC, inlet, outlet, etc)
    bool testPassed = dlogAllTempMons(viAiPins, 2, verbose);
    double forceV(0);
    double forceVRange(0);
    double expectedMI(0);
    double expectedMV(0);
    double expectedRails(0);
    int testIdDiff(0);
    double lowLim(0.9);
    double highLim(1.1);
    double iClamp(0.0);
    double watt(0.0);
    double expectCalChPwr(0.0);
    std::string pnName("");
    if (isNChan) {
      if(testPosition == 0) {
        forceV = 22.1;
        forceVRange = 25;
        expectedMI = 0.124;
        expectedMV = 0.0;
        expectedRails = 26.1;
        testIdDiff = 10000;
        pnName = "N";
        iClamp = 0.122;
        watt = 0.2395;
        expectCalChPwr = 3.38;
      }
      else {
        forceV = 3.15;
        forceVRange = 5;
        expectedMI = 0.503;
        expectedMV = 0.0;
        expectedRails = 7.15;
        testIdDiff = 30000;
        pnName = "N";
        iClamp = 0.5;
        watt = 0.1448;
        expectCalChPwr = 2.96;
      }
    }
    else {
      if(testPosition == 0) {
        forceV = -22.1;
        forceVRange = 25;
        expectedMI = -0.124;
        expectedMV = 0.0;
        expectedRails = -25.4;
        testIdDiff = 20000;
        lowLim = 1.1;
        highLim = 0.9;
        pnName = "P";
        iClamp = 0.122;
        watt = 0.2395;
        expectCalChPwr = 3.37;
      }
      else {
        forceV = -3.15;
        forceVRange = 5;
        expectedMI = -0.503;
        expectedMV = 0.0;
        expectedRails = -6.45;
        testIdDiff = 40000;
        lowLim = 1.1;
        highLim = 0.9;
        pnName = "P";
        iClamp = 0.5;
        watt = 0.1148;
        expectCalChPwr = 2.93;
      }
    }

    // a.	Program on all channels Irng = 500mA, Vrng = 25V, Auto Rails, FV=22.1V, Iclamp = +/-122mA
    VI.EnableAutomaticRails(viAPins);
    VI.SetMeasureIRange(viAPins, VI100_DcvUtil::r500mA);
    VI.SetClampsI(viAPins, iClamp, -iClamp);
    VI.ForceV(viAPins, forceV, forceVRange);
    
    // c.	Gate:on (Power in output stage: 3.17W)
    VI.Gate(viAPins, VI_GATE_ON);
    VI.Wait(viAPins);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif

    // d.	Datalog measure current all channels (Im): expect 0.124A
    FloatM1D measureI(viAPins.GetNumPins(), 0.0);
    VI.MeasureIAverage(viAPins, measureI, expectedMI);

    stringstream dLogMsg;
    dLogMsg.str("");
    dLogMsg << "High Power Mode " << pnName << " Channel Measure I" << std::endl;
    constexpr int testIdMi (800);
    testPassed &= VI100_DcvUtil::DLog(
        /* testID    */ testIdMi + testIdDiff,
        /* utl_IPinML*/ viAiPins,
        /* FloatS1D  */ measureI[SITE_1],
        /* expected  */ expectedMI,
        /* loLim     */ expectedMI * lowLim,
        /* hiLim     */ expectedMI * highLim,
        /* scaling   */ DCV::DLOG_SCALE_NONE,
        /* units     */ DCV::DLOG_UNIT_AMP,
        /* comment   */ dLogMsg.str().c_str(),
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR);

    // e.	Datalog measure voltage all channels (Vm): expect 0V
    FloatM1D measureV(viAPins.GetNumPins(), 0.0);
    VI.MeasureVAverage(viAPins, measureV, expectedMV);

    dLogMsg.str("");
    dLogMsg << "High Power Mode " << pnName << " Channel Measure V" << std::endl;
    constexpr int testIdMv (900);
    testPassed &= VI100_DcvUtil::DLog(
        /* testID    */ testIdMv + testIdDiff,
        /* utl_IPinML*/ viAiPins,
        /* FloatS1D  */ measureV[SITE_1],
        /* expected  */ expectedMV,
        /* loLim     */ expectedMV - 0.100,
        /* hiLim     */ expectedMV + 0.100,
        /* scaling   */ DCV::DLOG_SCALE_NONE,
        /* units     */ DCV::DLOG_UNIT_VOLT,
        /* comment   */ dLogMsg.str().c_str(),
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR);

    // f.	Datalog positive rail voltage all banks (Vrp): expect 26.1V
    //FloatM1D getRailVmax = VI.GetRailVmax(viAPins);
    FloatM1D railVal(viAPins.GetNumPins(), 0.0);
    if (isNChan)
      getPosRailVal(viAiPins, railVal, verbose);
    else
      getNegRailVal(viAiPins, railVal, verbose);

    if (VI100_DcvUtil::isSim())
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

    // g.	Datalog power all channels : calculate: (Vrp – 0.7 – Im * 1.68 - Vm)*Im + 0.2395W: expect 3.38W
    FloatM1D calChPwr(viAPins.GetNumPins(), expectCalChPwr);
    int pinIdx (0);
    for(utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
        if(isNChan) // N
          calChPwr[SITE_1][pinIdx] = (railVal[SITE_1][pinIdx] - 0.7 - measureI[SITE_1][pinIdx]*1.68 - measureV[SITE_1][pinIdx])* measureI[SITE_1][pinIdx] + watt;
        else // P
          calChPwr[SITE_1][pinIdx] = (railVal[SITE_1][pinIdx] - measureI[SITE_1][pinIdx]*1.68 - measureV[SITE_1][pinIdx])* measureI[SITE_1][pinIdx] + watt;
    }
    dLogMsg.str("");
    dLogMsg << "High Power Mode " << pnName << " Channel Calculate Channel Power" << std::endl;
    constexpr int testIdCalChPwr (1100);
    testPassed &= VI100_DcvUtil::DLog(
        /* testID    */ testIdCalChPwr + testIdDiff,
        /* utl_IPinML*/ viAiPins,
        /* FloatS1D  */ calChPwr[SITE_1],
        /* expected  */ expectCalChPwr,
        /* loLim     */ expectCalChPwr * 0.9,
        /* hiLim     */ expectCalChPwr * 1.1,
        /* scaling   */ DCV::DLOG_SCALE_NONE,
        /* units     */ DCV::DLOG_UNIT_WATT,
        /* comment   */ dLogMsg.str().c_str(),
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR);

    // c.  Trap to wait (for up to 15-20minutes)
    //DCV::GenericDlog::DLogPassMessage(0, 0, 0, "At Breakpoint in High Power Mode", "Trap to wait");
    Cosmos::MicroSecDelay::wait(highPowerWaitTime); //default is 1 min
    // i.	Datalog all temperature sensors on the board (PA164, DAC, inlet, outlet, etc)
    testPassed = dlogAllTempMons(viAiPins, 2, verbose);
    // j.	Datalog all power monitor measurements
    testPassed = dlogAllPowerMons(viAiPins);
    VI.ForceV(viAPins, 0.0, forceVRange);    
    VI.Gate(viAPins, VI_GATE_OFF_LOZ);
    VI.Initialize(viAPins);
    VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::DISCONNECT);
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::LS_GND | VI100_DcvUtil::HS_LCL, VI100_DcvUtil::CONNECT);
    if (!VI100_DcvUtil::isSim())
      Cosmos::MicroSecDelay::wait(coolDownWaitTime); //cool down, default is 1 min

    return testPassed;
}



// ---------------------------------------------------------------------------

void VI100_FullPowerTest::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}
