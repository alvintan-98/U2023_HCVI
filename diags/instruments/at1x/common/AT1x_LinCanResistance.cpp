
/*************************************************************************
* (c) Copyright 2017-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: AT1x_LinCanResistance.cpp
//
// Purpose: 
//
// History:
//          03/15/2017 Anthony Thongkham  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////
#include <math.h>
#include "support_lib/at1x_config_support/cal_data/AT1xCalData.h"
#include "manager/ThreadInfo.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "AT1x_LinCanResistance.h"
#include "check/AT1x_Check_TestID_Registry.h"
#include "common/AT1x_Cal_Vrf_TestID_Registry.h"    // for AT1x_Cal_Vrf Registry
#include "testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "UnisonDlog.h"
#include "UTLDelayManager.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::AT1x;
using namespace LTXC::PHX_AT1x;
using LTXC::Cosmos::MicroSecDelay;

static UTL_DELAY_MANAGER*  viDelayManager = UTL_DELAY_MANAGER::GetDelayManager();

AT1x_LinCanResistance::AT1x_LinCanResistance()
{
  AT1xDcvUtil::getInstance()->getPerBoardRsrcMap(perBoardRsrcMap);
}

bool AT1x_LinCanResistance::runtest(const utl_IPinML& iPins, DcvMode dcvMode)
{
  bool status(true);
  bool logStatus(true);

  std::vector<double> testPoints;
  std::vector<DIGITAL_DRV_MODE> drvModes;
  std::vector<int> linTermBits;
  std::vector<double> linVopenExpects;
  std::vector<double> linVopenLoLimits;
  std::vector<double> linVopenHiLimits;
  std::vector<double> linVloadExpects;
  std::vector<double> linVloadLoLimits;
  std::vector<double> linVloadHiLimits;
  std::vector<double> linIloadExpects;
  std::vector<double> linIloadLoLimits;
  std::vector<double> linIloadHiLimits;
  std::vector<double> linResExpects;
  std::vector<double> linResLoLimits;
  std::vector<double> linResHiLimits;

  int verbose(0);
  double linDrvVhigh(0.0);
  double linDrvVlow(0.0);
  int wfmsAvgCount(1);
  int slmsAvgCount(1);
  int numTestPoints(4);
  double vopenBaseLimit(0.0);
  double vopenPctLimit(0.0);
  double vloadBaseLimit(0.0);
  double vloadPctLimit(0.0);
  double linIloadVhighExpect(0.0);
  double linIloadVlowExpect(0.0);
  double iloadBaseLimit(0.0);
  double iloadPctLimit(0.0);
  double linRes500Expect(0.0);
  double linRes1000Expect(0.0);
  double resPctLimit(0.0);
  double canVloadR60OddExpect(0.0);
  double canVloadR60EvenExpect(0.0);
  double canVloadR45OddExpect(0.0);
  double canVloadR45EvenExpect(0.0);
  double canRes60Expect(0.0);
  double canRes45Expect(0.0);

  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("LinDrvVhigh", linDrvVhigh);
  DiagSupportLib::GetCharParameter("LinDrvVlow", linDrvVlow);
  DiagSupportLib::GetCharParameter("WfmsAvgCount", wfmsAvgCount);
  DiagSupportLib::GetCharParameter("SlmsAvgCount", slmsAvgCount);
  DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);
  DiagSupportLib::GetCharParameter("VopenBaseLimit", vopenBaseLimit);
  DiagSupportLib::GetCharParameter("VopenPctLimit", vopenPctLimit);
  DiagSupportLib::GetCharParameter("VloadBaseLimit", vloadBaseLimit);
  DiagSupportLib::GetCharParameter("VloadPctLimit", vloadPctLimit);
  DiagSupportLib::GetCharParameter("LinIloadVhighExpect", linIloadVhighExpect);
  DiagSupportLib::GetCharParameter("LinIloadVlowExpect", linIloadVlowExpect);
  DiagSupportLib::GetCharParameter("IloadBaseLimit", iloadBaseLimit);
  DiagSupportLib::GetCharParameter("IloadPctLimit", iloadPctLimit);
  DiagSupportLib::GetCharParameter("LinRes500Expect", linRes500Expect);
  DiagSupportLib::GetCharParameter("LinRes1000Expect", linRes1000Expect);
  DiagSupportLib::GetCharParameter("ResPctLimit", resPctLimit);
  DiagSupportLib::GetCharParameter("CanVloadR60OddExpect", canVloadR60OddExpect);
  DiagSupportLib::GetCharParameter("CanVloadR60EvenExpect", canVloadR60EvenExpect);
  DiagSupportLib::GetCharParameter("CanVloadR45OddExpect", canVloadR45OddExpect);
  DiagSupportLib::GetCharParameter("CanVloadR45EvenExpect", canVloadR45EvenExpect);
  DiagSupportLib::GetCharParameter("CanRes60Expect", canRes60Expect);
  DiagSupportLib::GetCharParameter("CanRes45Expect", canRes45Expect);

  drvModes.push_back(DIGITAL_DRV_MODE_HIGH);
  drvModes.push_back(DIGITAL_DRV_MODE_HIGH);
  drvModes.push_back(DIGITAL_DRV_MODE_LOW);
  drvModes.push_back(DIGITAL_DRV_MODE_LOW);

  linTermBits.push_back(CHSW_HV_TERM | CHSW_HV_TERM_500);
  linTermBits.push_back(CHSW_HV_TERM);
  linTermBits.push_back(CHSW_HV_TERM | CHSW_HV_TERM_500);
  linTermBits.push_back(CHSW_HV_TERM);

  linVopenExpects.push_back(linDrvVhigh);
  linVopenExpects.push_back(linDrvVhigh);
  linVopenExpects.push_back(linDrvVlow);
  linVopenExpects.push_back(linDrvVlow);

  linIloadExpects.push_back(linIloadVhighExpect);
  linIloadExpects.push_back(linIloadVhighExpect);
  linIloadExpects.push_back(linIloadVlowExpect);
  linIloadExpects.push_back(linIloadVlowExpect);

  linResExpects.push_back(linRes500Expect);
  linResExpects.push_back(linRes1000Expect);
  linResExpects.push_back(linRes500Expect);
  linResExpects.push_back(linRes1000Expect);

  std::string tpBaseStr("Tp");
  for (int tpIdx = 0; tpIdx < numTestPoints; ++tpIdx) {
    std::stringstream tpNumStr;
    tpNumStr << (tpIdx+1);
    std::string tpStr(tpBaseStr);
    tpStr += tpNumStr.str();
    double tp(0.0);
    DiagSupportLib::GetCharParameter(tpStr.c_str(), tp);
    testPoints.push_back(tp);

    double const linVopenExpect(linVopenExpects[tpIdx]);
    double const linVopenLimit(vopenBaseLimit + linVopenExpect * vopenPctLimit);
    linVopenLoLimits.push_back(linVopenExpect - linVopenLimit);
    linVopenHiLimits.push_back(linVopenExpect + linVopenLimit);

    double const linVloadLimit(vloadBaseLimit + tp * vloadPctLimit);
    linVloadExpects.push_back(tp);
    linVloadLoLimits.push_back(tp - linVloadLimit);
    linVloadHiLimits.push_back(tp + linVloadLimit);

    double const linIloadExpect(linIloadExpects[tpIdx]);
    double const linIloadLimit(iloadBaseLimit + fabs(linIloadExpect) * iloadPctLimit);
    linIloadLoLimits.push_back(linIloadExpect - linIloadLimit);
    linIloadHiLimits.push_back(linIloadExpect + linIloadLimit);

    double const linResExpect(linResExpects[tpIdx]);
    double const linResLimit(linResExpect * resPctLimit);
    linResLoLimits.push_back(linResExpect - linResLimit);
    linResHiLimits.push_back(linResExpect + linResLimit);
  }

  int const canNumTestPoints(3);

  double const canVopenOddExpect(linDrvVhigh);
  double const canVopenOddLimit(vopenBaseLimit + canVopenOddExpect * vopenPctLimit);
  double const canVopenOddLoLimit(canVopenOddExpect - canVopenOddLimit);
  double const canVopenOddHiLimit(canVopenOddExpect + canVopenOddLimit);

  double const canVopenEvenExpect(linDrvVlow);
  double const canVopenEvenLimit(vopenBaseLimit + canVopenEvenExpect * vopenPctLimit);
  double const canVopenEvenLoLimit(canVopenEvenExpect - canVopenEvenLimit);
  double const canVopenEvenHiLimit(canVopenEvenExpect + canVopenEvenLimit);

  double const canVloadR60OddLimit(vloadBaseLimit + canVloadR60OddExpect * vloadPctLimit);
  double const canVloadR60OddLoLimit(canVloadR60OddExpect - canVloadR60OddLimit);
  double const canVloadR60OddHiLimit(canVloadR60OddExpect + canVloadR60OddLimit);

  double const canVloadR60EvenLimit(vloadBaseLimit + canVloadR60EvenExpect * vloadPctLimit);
  double const canVloadR60EvenLoLimit(canVloadR60EvenExpect - canVloadR60EvenLimit);
  double const canVloadR60EvenHiLimit(canVloadR60EvenExpect + canVloadR60EvenLimit);

  double const canVloadR45OddLimit(vloadBaseLimit + canVloadR45OddExpect * vloadPctLimit);
  double const canVloadR45OddLoLimit(canVloadR45OddExpect - canVloadR45OddLimit);
  double const canVloadR45OddHiLimit(canVloadR45OddExpect + canVloadR45OddLimit);

  double const canVloadR45EvenLimit(vloadBaseLimit + canVloadR45EvenExpect * vloadPctLimit);
  double const canVloadR45EvenLoLimit(canVloadR45EvenExpect - canVloadR45EvenLimit);
  double const canVloadR45EvenHiLimit(canVloadR45EvenExpect + canVloadR45EvenLimit);

  double const canRes60Limit(canRes60Expect * resPctLimit);
  double const canRes60LoLimit(canRes60Expect - canRes60Limit);
  double const canRes60HiLimit(canRes60Expect + canRes60Limit);

  double const canRes45Limit(canRes45Expect * resPctLimit);
  double const canRes45LoLimit(canRes45Expect - canRes45Limit);
  double const canRes45HiLimit(canRes45Expect + canRes45Limit);

  int const canVopenEvenDlogId(1000);
  int const canVopenOddDlogId(canVopenEvenDlogId + 10);
  int const canVloadR60EvenDlogId(canVopenOddDlogId + 10);
  int const canVloadR60OddDlogId(canVloadR60EvenDlogId + 10);
  int const canVloadR45EvenDlogId(canVloadR60OddDlogId + 10);
  int const canVloadR45OddDlogId(canVloadR45EvenDlogId + 10);
  int const canRes60DlogId(canVloadR45OddDlogId + 10);
  int const canRes45DlogId(canRes60DlogId + 10);

  std::string const canVopenEvenDbgDlogStr   (", CAN even ch, Vopen dbg");
  std::string const canVopenEvenDlogStr      (", CAN even ch, Vopen");
  std::string const canVopenOddDbgDlogStr    (", CAN odd ch, Vopen dbg");
  std::string const canVopenOddDlogStr       (", CAN odd ch, Vopen");

  std::string const canVloadR60EvenDbgDlogStr(", CAN R60 even ch, Vloaded dbg");
  std::string const canVloadR60EvenDlogStr   (", CAN R60 even ch, Vloaded");
  std::string const canVloadR60OddDbgDlogStr (", CAN R60 odd ch, Vloaded dbg");
  std::string const canVloadR60OddDlogStr    (", CAN R60 odd ch, Vloaded");

  std::string const canVloadR45EvenDbgDlogStr(", CAN R45 even ch, Vloaded dbg");
  std::string const canVloadR45EvenDlogStr   (", CAN R45 even ch, Vloaded");
  std::string const canVloadR45OddDbgDlogStr (", CAN R45 odd ch, Vloaded dbg");
  std::string const canVloadR45OddDlogStr    (", CAN R45 odd ch, Vloaded");

  std::stringstream canRes60DlogMsg;
  canRes60DlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", CAN R60, R";
  std::stringstream canRes45DlogMsg;
  canRes45DlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", CAN R45, R";

  std::map <int, std::vector <double>> canVmeasExpects;
  std::map <int, std::vector <double>> canVmeasLoLimits;
  std::map <int, std::vector <double>> canVmeasHiLimits;
  std::map <int, std::vector <double>> canVmeasDlogIds;
  std::map <int, std::vector <std::string>> canVmeasDlogDbgStrs;
  std::map <int, std::vector <std::string>> canVmeasDlogStrs;

  canVmeasExpects[0].push_back(canVopenOddExpect);
  canVmeasExpects[0].push_back(canVloadR60OddExpect);
  canVmeasExpects[0].push_back(canVloadR45OddExpect);
  canVmeasExpects[1].push_back(canVopenEvenExpect);
  canVmeasExpects[1].push_back(canVloadR60EvenExpect);
  canVmeasExpects[1].push_back(canVloadR45EvenExpect);

  canVmeasLoLimits[0].push_back(canVopenOddLoLimit);
  canVmeasLoLimits[0].push_back(canVloadR60OddLoLimit);
  canVmeasLoLimits[0].push_back(canVloadR45OddLoLimit);
  canVmeasLoLimits[1].push_back(canVopenEvenLoLimit);
  canVmeasLoLimits[1].push_back(canVloadR60EvenLoLimit);
  canVmeasLoLimits[1].push_back(canVloadR45EvenLoLimit);

  canVmeasHiLimits[0].push_back(canVopenOddHiLimit);
  canVmeasHiLimits[0].push_back(canVloadR60OddHiLimit);
  canVmeasHiLimits[0].push_back(canVloadR45OddHiLimit);
  canVmeasHiLimits[1].push_back(canVopenEvenHiLimit);
  canVmeasHiLimits[1].push_back(canVloadR60EvenHiLimit);
  canVmeasHiLimits[1].push_back(canVloadR45EvenHiLimit);

  canVmeasDlogIds[0].push_back(canVopenOddDlogId);
  canVmeasDlogIds[0].push_back(canVloadR60OddDlogId);
  canVmeasDlogIds[0].push_back(canVloadR45OddDlogId);
  canVmeasDlogIds[1].push_back(canVopenEvenDlogId);
  canVmeasDlogIds[1].push_back(canVloadR60EvenDlogId);
  canVmeasDlogIds[1].push_back(canVloadR45EvenDlogId);

  canVmeasDlogDbgStrs[0].push_back(canVopenOddDbgDlogStr);
  canVmeasDlogDbgStrs[0].push_back(canVloadR60OddDbgDlogStr);
  canVmeasDlogDbgStrs[0].push_back(canVloadR45OddDbgDlogStr);
  canVmeasDlogDbgStrs[1].push_back(canVopenEvenDbgDlogStr);
  canVmeasDlogDbgStrs[1].push_back(canVloadR60EvenDbgDlogStr);
  canVmeasDlogDbgStrs[1].push_back(canVloadR45EvenDbgDlogStr);

  canVmeasDlogStrs[0].push_back(canVopenOddDlogStr);
  canVmeasDlogStrs[0].push_back(canVloadR60OddDlogStr);
  canVmeasDlogStrs[0].push_back(canVloadR45OddDlogStr);
  canVmeasDlogStrs[1].push_back(canVopenEvenDlogStr);
  canVmeasDlogStrs[1].push_back(canVloadR60EvenDlogStr);
  canVmeasDlogStrs[1].push_back(canVloadR45EvenDlogStr);

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().enableLog();

  PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

  AT1xDcvUtil *dcvUtil(AT1xDcvUtil::getInstance());

  utl_IPinMLIter pinItr;
  std::vector<PinInfoStatusData> pinInfoStatusData1D;// holds all pin data
  pinInfoStatusData1D.assign(iPins.GetNumPins(), PinInfoStatusData());

  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  // iterate per cage. S2S aligns the slots within a cage to each others.
  PinGroupFilter filtGrpBy1(iPins, 1 );
  CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
  
  CageIPinMLMap::iterator cageItr;
  int slotIdx = 0;
  for (cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
    int const cageNum((*cageItr).first);
    const utl_IPinML ThisCagePinML =((*cageItr).second); // this contains all the pins for this cage

    // get per slot PinML 
    PinGroupFilter filtPinsPerSlot(ThisCagePinML, 1); // use pin filter to get all pins per slot for testing.

    SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;

    // Iterate over slots
    for (slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr, ++slotIdx) {
      utl_IPinML iPinML((*slotItr).second);
      int const slot((*iPinML.Begin()).GetBoardSlot());
      utl_IPinML iPinsPerSlot;
      PinML pinsPerSlot;
      dcvUtil->ensureOddEvenPinPairs(iPinML, perBoardRsrcMap[slot], slot, iPinsPerSlot, pinsPerSlot, "CAN");
      int const firstChan((*iPinsPerSlot.Begin()).GetBoardChannel());
      int const numPinsPerSlot(pinsPerSlot.GetNumPins());
      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
      const unsigned int segment(2);  // THC FPGA is in bus seg 2
      Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment));

      dcvUtil->disconnectAll(iPinsPerSlot);

      // initialize SLMS PPMU
      if (verbose & AVG_DATA_SAMPLES)
        VI.SetMeasureSamples(pinsPerSlot, 1);
      else
        VI.SetMeasureSamples(pinsPerSlot, slmsAvgCount);
      VI.SetMeasureIRange(pinsPerSlot, 0.0127);

      DIGITAL.SetRlv(pinsPerSlot, 1000.0); // 1000 ohms
      DIGITAL.SetClv(pinsPerSlot, 1e-9);
      DIGITAL.SetLoadMode(pinsPerSlot, DIGITAL_LD_MODE_RCLOAD);
      // Vrf:
      // S3.  Set LIN Drive Vhigh=28V and Vlow=0V (wait 1ms before step 7)
      DIGITAL.SetVih(pinsPerSlot, linDrvVhigh);
      DIGITAL.SetVil(pinsPerSlot, linDrvVlow);
      // Vrf:
      // S5.  Set LIN driver mode to Force High (wait 0.65ms before step 7)
      DIGITAL.SetDriveMode(pinsPerSlot, DIGITAL_DRV_MODE_HIGH);

      // LIN tests start here

      std::map <int, utl_IPinML> iPinsAcrossSlmsMap;
      std::map <int, PinML> pinsAcrosSlmsMap;
      dcvUtil->getPinsAcrossSlmsMap(iPinsPerSlot, iPinsAcrossSlmsMap, pinsAcrosSlmsMap);

      // save the LIN resistance for the 500 Ohms
      // map <chanId, resistance>
      std::map <int, double> linRes500Map;

      for (int tpIdx = 0; tpIdx < numTestPoints; ++tpIdx) {
        double const testPoint(testPoints[tpIdx]);
        DIGITAL_DRV_MODE const drvMode(drvModes[tpIdx]);
        int const linTermBit(linTermBits[tpIdx]);

        double const linVopenExpect(linVopenExpects[tpIdx]);
        double const linVopenLoLimit(linVopenLoLimits[tpIdx]);
        double const linVopenHiLimit(linVopenHiLimits[tpIdx]);

        double const linVloadExpect(linVloadExpects[tpIdx]);
        double const linVloadLoLimit(linVloadLoLimits[tpIdx]);
        double const linVloadHiLimit(linVloadHiLimits[tpIdx]);

        double const linIloadExpect(linIloadExpects[tpIdx]);
        double const linIloadLoLimit(linIloadLoLimits[tpIdx]);
        double const linIloadHiLimit(linIloadHiLimits[tpIdx]);

        double const linResExpect(linResExpects[tpIdx]);
        double const linResLoLimit(linResLoLimits[tpIdx]);
        double const linResHiLimit(linResHiLimits[tpIdx]);

        int const linVopenDlogId((tpIdx+1) + 0 );
        int const linVloadDlogId((tpIdx+1) + 20);
        int const linIloadDlogId((tpIdx+1) + 40);
        int const linResDlogId  ((tpIdx+1) + 60);

        char tpStr[80];
        sprintf(tpStr, "%g V", (drvMode == DIGITAL_DRV_MODE_HIGH ? 28.0 : 0.0));
        std::string const resStr((linTermBit & CHSW_HV_TERM_500) == CHSW_HV_TERM_500 ? ", LIN 500-ohm " : ", LIN 1k-ohm ");
        std::stringstream linVopenDbgDlogMsg;
        linVopenDbgDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << resStr << tpStr << ", Vopen dbg";
        std::stringstream linVopenDlogMsg;
        linVopenDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << resStr << tpStr << ", Vopen";
        std::stringstream linVloadDbgDlogMsg;
        linVloadDbgDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << resStr << tpStr << ", Vloaded dbg";
        std::stringstream linVloadDlogMsg;
        linVloadDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << resStr << tpStr << ", Vloaded";
        std::stringstream linIloadDbgDlogMsg;
        linIloadDbgDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << resStr << tpStr << ", Iload dbg";
        std::stringstream linIloadDlogMsg;
        linIloadDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << resStr << tpStr << ", Iload";
        std::stringstream linResDlogMsg;
        linResDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << resStr << tpStr << ", R";

        for (std::map < int, utl_IPinML >::iterator itr(iPinsAcrossSlmsMap.begin()); itr != iPinsAcrossSlmsMap.end(); ++itr) {
          utl_IPinML iPinsAcrossSlms((*itr).second);
          PinML pinsAcrossSlms(pinsAcrosSlmsMap[(*itr).first]);
          
          // connect VI for measure current
          VI.Connect(pinsAcrossSlms, VI_TO_DUT, VI_MODE_LOCAL);
          reg.setRegisterBus( regBus );
          hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());

          // Since VI.Connect connect SLMS_LV and SLMS, need to undo it here
          dcvUtil->connectSlmsRly(iPinsAcrossSlms, SLMS_LV, DISCONNECT);
          reg.setRegisterBus( regBus );
          hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());

          // Vrf:
          // S1.  Connect K_AC for all channels (K_AC) (wait 0.65ms before step 5)
          if (!dcvUtil->connectMechaRly(iPinsAcrossSlms, 
            CHSW_K_AC,
            CONNECT, true))
            return false;
          reg.setRegisterBus( regBus );
          hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

          // Vrf:
          // S4.  Connect LIN to WFMS (HV_Term, HV_Term_500, WFMS) (wait 0.65ms before step 7)
          // S13. change to 1K-ohm termination (disconnect HV_Term_500) (wait 0.65ms before step 14)
          // connect channels (across SLMS) from LIN drive and WFMS to Central Cal
          dcvUtil->connectPhotoRly(iPinsAcrossSlms,
            linTermBit                 |
            CHSW_WFMS, 
            CONNECT);

          DIGITAL.SetDriveMode(pinsAcrossSlms, drvMode);

          // Vrf:
          // S2.  Set SLMS FV=10mV for positive range (wait 2.3ms before step 7)
          VI.ForceV(pinsAcrossSlms, 0.0);
          reg.setRegisterBus( regBus );
          hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_RANGE_DELAY * 1e6)).get());

          VI.SetRailsV(pinsAcrossSlms, UTL_VOID, UTL_VOID, VI_RAILS_POSITIVE);
          reg.setRegisterBus( regBus );
          hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_RANGE_DELAY * 1e6)).get());

          // Vrf:
          // S6.  Set SLMS FV=26V for all channels (wait 0.16ms before step 8)
          VI.ForceV(pinsAcrossSlms, testPoint);
          reg.setRegisterBus( regBus );
          hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get()); 

          if (verbose & SWITCH_STATE_INFO)
            dcvUtil->displayAllRly(iPinsAcrossSlms, "LinCanTermResistance: before linVopen");

          std::vector <double> linVopenVec;
          std::vector <double> linVloadVec;
          std::vector <double> linIloadVec;

          // Vrf:
          // S7.  use WFMS MV to measure Vopen for all channels (avg=32, log in verbose)
          MeasDataMap linVopenMap;
          dcvUtil->MeasureVSamples(
            iPinsAcrossSlms,
            linVopenMap,
            linVopenExpect,
            wfmsAvgCount);
  
          int pinIdx(0);
          for (utl_IPinMLIter pinItr = iPinsAcrossSlms.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
            int const chan(pinItr->GetBoardChannel());
            MeasData & linVopens(linVopenMap[pinIdx]);

            double linVopenSum(0.0);
            for (int measIdx(0); measIdx < wfmsAvgCount; ++measIdx) {
              double linVopen(linVopens[measIdx]);
              if (TesterBusIf::isSimMode())
                linVopen = linVopenExpect;
              linVopenSum += linVopen;
              if (verbose & AVG_DATA_SAMPLES) {
                logStatus = GenericDlog::DLog(
                /* testID   */ linVopenDlogId,
                /* slot     */ slot,
                /* chan     */ chan+1,
                /* value    */ linVopen,
                /* expected */ linVopenExpect,
                /* loLim    */ linVopenLoLimit,
                /* hiLim    */ linVopenHiLimit,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_VOLT,
                /* comment  */ linVopenDbgDlogMsg.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);
              }
            }
            double const linVopenAvg(linVopenSum / wfmsAvgCount);
            linVopenVec.push_back(linVopenAvg);
            if (verbose & SUPPORT_INFO) {
              logStatus = GenericDlog::DLog(
                /* testID   */ linVopenDlogId,
                /* slot     */ slot,
                /* chan     */ chan+1,
                /* value    */ linVopenAvg,
                /* expected */ linVopenExpect,
                /* loLim    */ linVopenLoLimit,
                /* hiLim    */ linVopenHiLimit,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_VOLT,
                /* comment  */ linVopenDlogMsg.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);
              status &= logStatus;
            }
          }

          // Vrf:
          // S8.  connect SLMS load to LIN Driver for channels 1-4, 16-19, 32-35, and 48-51 (SLMS)
          //      (wait 0.65ms before step 9)
          // connect all channels from SLMS to central cal to add a load
          dcvUtil->connectSlmsRly(iPinsAcrossSlms, SLMS_HV, CONNECT);
          reg.setRegisterBus( regBus );
          hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());

          if (verbose & SWITCH_STATE_INFO)
            dcvUtil->displayAllRly(iPinsAcrossSlms, "LinCanTermResistance: before linVload");

          // Vrf:
          // S9.  use WFMS MV to measure Vload for these channels (avg=32, log in verbose)
          MeasDataMap linVloadMap;
          dcvUtil->MeasureVSamples(
            iPinsAcrossSlms,
            linVloadMap,
            linVopenExpect,
            wfmsAvgCount);
  
          pinIdx = 0;
          for (utl_IPinMLIter pinItr = iPinsAcrossSlms.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
            int const chan(pinItr->GetBoardChannel());
            MeasData & linVloads(linVloadMap[pinIdx]);

            double linVloadSum(0.0);
            for (int measIdx(0); measIdx < wfmsAvgCount; ++measIdx) {
              double linVload(linVloads[measIdx]);
              if (TesterBusIf::isSimMode())
                linVload = linVloadExpect;
              linVloadSum += linVload;
              if (verbose & AVG_DATA_SAMPLES) {
                logStatus = GenericDlog::DLog(
                /* testID   */ linVloadDlogId,
                /* slot     */ slot,
                /* chan     */ chan+1,
                /* value    */ linVload,
                /* expected */ linVloadExpect,
                /* loLim    */ linVloadLoLimit,
                /* hiLim    */ linVloadHiLimit,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_VOLT,
                /* comment  */ linVloadDbgDlogMsg.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);
              }
            }
            double const linVloadAvg(linVloadSum / wfmsAvgCount);
            linVloadVec.push_back(linVloadAvg);
            if (verbose & SUPPORT_INFO) {
              logStatus = GenericDlog::DLog(
                /* testID   */ linVloadDlogId,
                /* slot     */ slot,
                /* chan     */ chan+1,
                /* value    */ linVloadAvg,
                /* expected */ linVloadExpect,
                /* loLim    */ linVloadLoLimit,
                /* hiLim    */ linVloadHiLimit,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_VOLT,
                /* comment  */ linVloadDlogMsg.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);
              status &= logStatus;
            }
          }

          if (verbose & SWITCH_STATE_INFO)
            dcvUtil->displayAllRly(iPinsAcrossSlms, "LinCanTermResistance: before linIload");

          // Vrf:
          // S10. use SLMS MI to measure Iload for these channels (avg=32, need to wait 20us between
          //      samples, log in verbose)
          FloatM1D utlVoidM1D(iPinsAcrossSlms.GetNumPins());
          utlVoidM1D = UTL_VOID;
          FloatM1D linIloadM1D(iPinsAcrossSlms.GetNumPins());
          if (verbose & AVG_DATA_SAMPLES) {
            FloatM1D iMeasSumM1D(iPinsAcrossSlms.GetNumPins());
            for (int measIdx(0); measIdx < slmsAvgCount; ++measIdx) {
              // wait 20 us between two measure samples
              reg.setRegisterBus( regBus );
              hwc.usDelay().wait(reg.getTag((int)(MI_MEAS_SAMPLE_DELAY)).get());

              FloatM1D iMeasM1D;
              VI.MeasureIAverage(pinsAcrossSlms, iMeasM1D, utlVoidM1D);

              pinIdx = 0;
              for (utl_IPinMLIter pinItr = iPinsAcrossSlms.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
                int const chan(pinItr->GetBoardChannel());
                double iMeas(iMeasM1D[SITE_1][pinIdx]);
                if (TesterBusIf::isSimMode())
                  iMeas = linIloadExpect;
                iMeasSumM1D[SITE_1][pinIdx] += iMeas;
                logStatus = GenericDlog::DLog(
                  /* testID   */ linIloadDlogId,
                  /* slot     */ slot,
                  /* chan     */ chan+1,
                  /* value    */ iMeas,
                  /* expected */ linIloadExpect,
                  /* loLim    */ linIloadLoLimit,
                  /* hiLim    */ linIloadHiLimit,
                  /* scaling  */ DCV::DLOG_SCALE_AUTO,
                  /* units    */ DCV::DLOG_UNIT_AMP,
                  /* comment  */ linIloadDbgDlogMsg.str().c_str(),
                  /* numDigits*/ DCV::DlogDefaultPrecision,
                  /*          */ DCV::STDF_RATIO_LINEAR);
                status &= logStatus;
              }
            }
            pinIdx = 0;
            for (utl_IPinMLIter pinItr = iPinsAcrossSlms.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
              double const iMeasAvg(iMeasSumM1D[SITE_1][pinIdx] / slmsAvgCount);
              linIloadM1D[SITE_1][pinIdx] = iMeasAvg;
            }
          } else {
            VI.MeasureIAverage(pinsAcrossSlms, linIloadM1D, utlVoidM1D);
          }
          VI.ForceV(pinsAcrossSlms, 0.0);

          pinIdx = 0;
          for (utl_IPinMLIter pinItr = iPinsAcrossSlms.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
            int const chan(pinItr->GetBoardChannel());
            double linIload(linIloadM1D[SITE_1][pinIdx]);
            if (TesterBusIf::isSimMode())
              linIload = linIloadExpect;
            linIloadVec.push_back(linIload);
            if (verbose & SUPPORT_INFO) {
              logStatus = GenericDlog::DLog(
                /* testID   */ linIloadDlogId,
                /* slot     */ slot,
                /* chan     */ chan+1,
                /* value    */ linIload,
                /* expected */ linIloadExpect,
                /* loLim    */ linIloadLoLimit,
                /* hiLim    */ linIloadHiLimit,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_AMP,
                /* comment  */ linIloadDlogMsg.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);
              status &= logStatus;
            }
          }

          // Vrf:
          // S11. calc R=abs((Vopen-Vload)/Iload)
          pinIdx = 0;
          for (utl_IPinMLIter pinItr = iPinsAcrossSlms.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
            int const chan(pinItr->GetBoardChannel());
            double const linVopen(linVopenVec[pinIdx]);
            double const linVload(linVloadVec[pinIdx]); 
            double const linIload(linIloadVec[pinIdx]);
            double const linRes(fabs((linVopen-linVload)/linIload));
            if (tpIdx == 0) // save the LIN resistance 500 Ohms for CAN tests
              linRes500Map[chan] = linRes;
            logStatus = GenericDlog::DLog(
              /* testID   */ linResDlogId,
              /* slot     */ slot,
              /* chan     */ chan+1,
              /* value    */ linRes,
              /* expected */ linResExpect,
              /* loLim    */ linResLoLimit,
              /* hiLim    */ linResHiLimit,
              /* scaling  */ DCV::DLOG_SCALE_AUTO,
              /* units    */ DCV::DLOG_UNIT_OHM,
              /* comment  */ linResDlogMsg.str().c_str(),
              /* numDigits*/ DCV::DlogDefaultPrecision,
              /*          */ DCV::STDF_RATIO_LINEAR);
            status &= logStatus;
          }

          dcvUtil->connectSlmsRly(iPinsAcrossSlms, SLMS_LV, DISCONNECT);
          dcvUtil->connectPhotoRly(iPinsAcrossSlms,
            linTermBit                 |
            CHSW_WFMS,
            DISCONNECT);
          reg.setRegisterBus( regBus );
          hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());

          // Vrf:
          // S26. open K_AC (wait 0.65ms before exiting).
          if (!dcvUtil->connectMechaRly(iPinsAcrossSlms, 
            CHSW_K_AC,
            DISCONNECT, true))
            return false;
          reg.setRegisterBus( regBus );
          hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

          // disconect before going to the next segment
          VI.Disconnect(pinsAcrossSlms);
          reg.setRegisterBus( regBus );
          hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());

          // Vrf:
          // S12. repeat steps 7 to 10 for the other 3 channel groups
        } // for (std::map 
        // Vrf:
        // S14. repeat steps 5 to 9 except with SLMS FV=24V
        // S15. repeat steps 4 to 11 except with LIN driver mode = Force Low and SLMS FV=1.5V for
        //      500-ohm and 3V for 1K-ohm.
      } // for (int tpIdx

      // CAN tests start here

      PinGroupFilter filtByEvenPins(iPinsPerSlot, 2, 0);
      PinGroupFilter filtByOddPins(iPinsPerSlot, 2, 1);
      utl_IPinML iOddPins(filtByEvenPins.PinMLGroup());
      utl_IPinML iEvenPins(filtByOddPins.PinMLGroup());
      PinML oddPins(UTL_GetPinMLFromPgid(iOddPins.GetPgid()));
      PinML evenPins(UTL_GetPinMLFromPgid(iEvenPins.GetPgid()));

      // Vrf:
      // S16. Open SLMS and close HV_Term_500 (wait 0.65ms before step 18)
      dcvUtil->connectPhotoRly(iPinsPerSlot,
        CHSW_HV_TERM     |
        CHSW_HV_TERM_500 |
        CHSW_WFMS,
        CONNECT);

      // Vrf:
      // S17. Set odd channel LIN driver mode to Force High and even channel to Force Low
      //      (wait 0.65ms before step 18)
      DIGITAL.SetDriveMode(oddPins, DIGITAL_DRV_MODE_HIGH);
      DIGITAL.SetDriveMode(evenPins, DIGITAL_DRV_MODE_LOW);
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

      std::map <int, double> canVopenMap;
      std::map <int, double> canVloadR60Map;
      std::map <int, double> canVloadR45Map;

      for (int tpIdx = 0; tpIdx < canNumTestPoints; ++tpIdx) {
        // Vrf:
        // S19. connect 60? CAN term (60R_DIFF, wait 0.65ms before step 6)
        // S22. connect other CAN term to make 45? CAN term (180R_DIFF, wait 0.65ms before step 23)
        if (tpIdx == 0) {
          // set up for Vopen
          dcvUtil->connectPhotoRly(iPinsPerSlot,
            CHSW_60R_DIFF | CHSW_180R_DIFF,
            DISCONNECT);
        } else if (tpIdx == 1) {
          // set up for Vload R60
          dcvUtil->connectPhotoRly(iPinsPerSlot,
            CHSW_60R_DIFF,
            CONNECT);
        } else {
          // set up for Vload R45
          dcvUtil->connectPhotoRly(iPinsPerSlot,
            CHSW_60R_DIFF | CHSW_180R_DIFF,
            CONNECT);
        }
        reg.setRegisterBus( regBus );
        hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

        if (verbose & SWITCH_STATE_INFO)
          dcvUtil->displayAllRly(iPinsPerSlot, "LinCanTermResistance: before canVmeas");

        // Vrf:
        // S18. use WFMS MV to measure Vopen for all channels (avg=32, log in verbose)
        // S20. use WFMS MV to measure Vload for all channels (avg=32, log in verbose)
        // S23. use WFMS MV to measure Vload for all channels (avg=32, log in verbose)
        MeasDataMap canVmeasMap;
        dcvUtil->MeasureVSamples(
          iPinsPerSlot,
          canVmeasMap,
          0.0, // not used
          wfmsAvgCount);
  
        // Vrf:
        // S21. calc R60 = RLINodd500*(Vload_odd - Vload_even)/(Vopen_odd - Vload_odd)
        // S24. calc R45 = RLINodd500*(Vload_odd - Vload_even)/(Vopen_odd - Vload_odd)
        int pinIdx(0);
        for (utl_IPinMLIter pinItr = iPinsPerSlot.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
          int const chan(pinItr->GetBoardChannel());
          bool const isEven((chan + 1) % 2 == 0); // odd/even in user term
          MeasData & canVmeass(canVmeasMap[pinIdx]);

          double canVmeasSum(0.0);
          double const canVmeasExpect(canVmeasExpects[isEven][tpIdx]);
          double const canVmeasLoLimit(canVmeasLoLimits[isEven][tpIdx]);
          double const canVmeasHiLimit(canVmeasHiLimits[isEven][tpIdx]);
          int const canVmeasDlogId(canVmeasDlogIds[isEven][tpIdx]);
          std::stringstream canVmeasDbgDlogMsg;
          canVmeasDbgDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << canVmeasDlogDbgStrs[isEven][tpIdx].c_str();
          std::stringstream canVmeasDlogMsg;
          canVmeasDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << canVmeasDlogStrs[isEven][tpIdx].c_str();
          
          for (int measIdx(0); measIdx < wfmsAvgCount; ++measIdx) {
            double canVmeas(canVmeass[measIdx]);
            if (TesterBusIf::isSimMode())
              canVmeas = canVmeasExpect;
            canVmeasSum += canVmeas;
            if (verbose & AVG_DATA_SAMPLES) {
              logStatus = GenericDlog::DLog(
                /* testID   */ canVmeasDlogId,
                /* slot     */ slot,
                /* chan     */ chan+1,
                /* value    */ canVmeas,
                /* expected */ canVmeasExpect,
                /* loLim    */ canVmeasLoLimit,
                /* hiLim    */ canVmeasHiLimit,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_VOLT,
                /* comment  */ canVmeasDbgDlogMsg.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);
            }
          }
          double canVmeasAvg(canVmeasSum / wfmsAvgCount);
          if (tpIdx == 0)
            canVopenMap[chan] = canVmeasAvg;
          else if (tpIdx == 1)
            canVloadR60Map[chan] = canVmeasAvg;
          else
            canVloadR45Map[chan] = canVmeasAvg;
          if (verbose & SUPPORT_INFO) {
            logStatus = GenericDlog::DLog(
              /* testID   */ canVmeasDlogId,
              /* slot     */ slot,
              /* chan     */ chan+1,
              /* value    */ canVmeasAvg,
              /* expected */ canVmeasExpect,
              /* loLim    */ canVmeasLoLimit,
              /* hiLim    */ canVmeasHiLimit,
              /* scaling  */ DCV::DLOG_SCALE_AUTO,
              /* units    */ DCV::DLOG_UNIT_VOLT,
              /* comment  */ canVmeasDlogMsg.str().c_str(),
              /* numDigits*/ DCV::DlogDefaultPrecision,
              /*          */ DCV::STDF_RATIO_LINEAR);
            status &= logStatus;
          }
        }
        dcvUtil->connectPhotoRly(iPinsPerSlot,
          CHSW_60R_DIFF | CHSW_180R_DIFF,
          DISCONNECT);
        reg.setRegisterBus( regBus );
        hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());
      } // end of CAN test points 

      // Vrf:
      // Clean up:
      // S25. open photo relays (HV_Term, HV_Term_500, WFMS, 60R_DIFF, 180R_DIFF) (wait 0.65ms before step 26).
      // S26. open K_AC (wait 0.65ms before exiting). This was done previously
      dcvUtil->connectPhotoRly(iPinsPerSlot,
        CHSW_HV_TERM     |
        CHSW_HV_TERM_500 |
        CHSW_WFMS,
        DISCONNECT);

      // process to data to calculate the 60 Ohms and 45 Ohms
      for (utl_IPinMLIter pinItr = iPinsPerSlot.Begin(); !pinItr.End(); ++pinItr) {
        int const chan(pinItr->GetBoardChannel());
        bool const isEven((chan + 1) % 2 == 0); // odd/even in user term
        if (isEven) // only calculate the resistance on the old channels
          continue;
        double const linRes500(linRes500Map[chan]);
        double const canVopenOdd(canVopenMap[chan]);
        double const canVloadR60Odd(canVloadR60Map[chan]);
        double const canVloadR60Even(canVloadR60Map[chan+1]);
        double const canVloadR45Odd(canVloadR45Map[chan]);
        double const canVloadR45Even(canVloadR45Map[chan+1]);

        double const canRes60(linRes500 * (canVloadR60Odd - canVloadR60Even) / (canVopenOdd - canVloadR60Odd));
        logStatus = GenericDlog::DLog(
          /* testID   */ canRes60DlogId,
          /* slot     */ slot,
          /* chan     */ chan+1,
          /* value    */ canRes60,
          /* expected */ canRes60Expect,
          /* loLim    */ canRes60LoLimit,
          /* hiLim    */ canRes60HiLimit,
          /* scaling  */ DCV::DLOG_SCALE_AUTO,
          /* units    */ DCV::DLOG_UNIT_OHM,
          /* comment  */ canRes60DlogMsg.str().c_str(),
          /* numDigits*/ DCV::DlogDefaultPrecision,
          /*          */ DCV::STDF_RATIO_LINEAR);
        status &= logStatus;

        double const canRes45(linRes500 * (canVloadR45Odd - canVloadR45Even) / (canVopenOdd - canVloadR45Odd));
        logStatus = GenericDlog::DLog(
          /* testID   */ canRes45DlogId,
          /* slot     */ slot,
          /* chan     */ chan+1,
          /* value    */ canRes45,
          /* expected */ canRes45Expect,
          /* loLim    */ canRes45LoLimit,
          /* hiLim    */ canRes45HiLimit,
          /* scaling  */ DCV::DLOG_SCALE_AUTO,
          /* units    */ DCV::DLOG_UNIT_OHM,
          /* comment  */ canRes45DlogMsg.str().c_str(),
          /* numDigits*/ DCV::DlogDefaultPrecision,
          /*          */ DCV::STDF_RATIO_LINEAR);
        status &= logStatus;
      }
      // make sure to force voltage to 0V for all pins
      DIGITAL.SetVih(pinsPerSlot, 0.0);
      DIGITAL.SetVil(pinsPerSlot, 0.0);

      dcvUtil->disconnectAll(iPinsPerSlot);
    } // for (slotItr = slotPinGrpBySlotMap.begin
  } // for (cageItr = cagePinGrpBy1Map


  if (verbose & SIM_TRACE)
    Core::TesterBusIf().disableLog();

  return status;
}

/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************
******************************************************************************
Execute method for LIN/CAN Term Resistance verify:
This uses SLMS to load the LIN Driver to determine the LIN termination resistance.
The SLMS MI is used to measure the load current, and the WFMS MV is used to measure
the voltage for the resistance calculation. All channels can be done in parallel
for Vopen measurement but for Vload and MI need to be measured in 4-channel groups
for each segment  (e.g. channels 1-4, 16-19, 32-35, and 48-51 can be measured
in parallel). There would need to be a total of 4 measurements for Vload and MI.

CAN resistance verify is made part of this test because it needs to know the LIN
resistance in order to measure the CAN resistance. It uses LIN of a channel pair
to measure the differential CAN termination resistance for that channel pair.
All channel pairs can be done in parallel.

    ------------- LIN -------------------
1.  Connect K_AC for all channels (K_AC) (wait 0.65ms before step 5)
2.  Set SLMS FV=10mV for positive range (wait 2.3ms before step 7)
3.  Set LIN Drive Vhigh=28V and Vlow=0V (wait 1ms before step 7)
4.  Connect LIN to WFMS (HV_Term, HV_Term_500, WFMS) (wait 0.65ms before step 7)
5.  Set LIN driver mode to Force High (wait 0.65ms before step 7)
6.  Set SLMS FV=26V for all channels (wait 0.16ms before step 8)
7.  use WFMS MV to measure Vopen for all channels (avg=32, log in verbose)
8.  connect SLMS load to LIN Driver for channels 1-4, 16-19, 32-35, and 48-51 (SLMS)
    (wait 0.65ms before step 9)
9.  use WFMS MV to measure Vload for these channels (avg=32, log in verbose)
10. use SLMS MI to measure Iload for these channels (avg=32, need to wait 20us between
    samples, log in verbose)
11. calc R=abs((Vopen-Vload)/Iload)
12. repeat steps 7 to 10 for the other 3 channel groups
13. change to 1K-ohm termination (disconnect HV_Term_500) (wait 0.65ms before step 14)
14. repeat steps 5 to 9 except with SLMS FV=24V
15. repeat steps 4 to 11 except with LIN driver mode = Force Low and SLMS FV=1.5V for
    500-ohm and 3V for 1K-ohm.
    ------------- CAN -------------------
16. Open SLMS and close HV_Term_500 (wait 0.65ms before step 18)
17. Set odd channel LIN driver mode to Force High and even channel to Force Low
    (wait 0.65ms before step 18)
18. use WFMS MV to measure Vopen for all channels (avg=32, log in verbose)
19. connect 60? CAN term (60R_DIFF, wait 0.65ms before step 6)
20. use WFMS MV to measure Vload for all channels (avg=32, log in verbose)
21. calc R60 = RLINodd500*(Vload_odd - Vload_even)/(Vopen_odd - Vload_odd)
22. connect other CAN term to make 45? CAN term (180R_DIFF, wait 0.65ms before step 23)
23. use WFMS MV to measure Vload for all channels (avg=32, log in verbose)
24. calc R45 = RLINodd500*(Vload_odd - Vload_even)/(Vopen_odd - Vload_odd)
Clean up:
25. open photo relays (HV_Term, HV_Term_500, WFMS, 60R_DIFF, 180R_DIFF) (wait 0.65ms before step 26).
26. open K_AC (wait 0.65ms before exiting).

LTXC::DCVAPI::DiagStatus AT1x_LinCanResistance::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/
LTXC::DCVAPI::DiagStatus AT1x_LinCanResistance::Execute(const utl_IPinML& iPins)
{
  int dcvModeInt(0);
  DiagSupportLib::GetTaskParameter("DcvMode", dcvModeInt, 0 /*default*/);
  DcvMode dcvMode((DcvMode)dcvModeInt);
  switch (dcvMode) {
  case verify:
    GenericDlog::useRegistry(AT1x_cal_vrf_Registry);
    break;
  }

  GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  runtest(iPins, dcvMode);   // pass the full pin list
	
  // Return status does not really matter:  the DCV datalogger controls the
  // status displayed in the diag summary, and stored in the PDB.
  return DCVAPI::DIAGSTATUS_PASS;
}

void AT1x_LinCanResistance::TaskCleanup(const utl_IPinML& iPins)
{
  AT1xDcvUtil *dcvUtil(AT1xDcvUtil::getInstance());
  PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));

  // iterate per cage. S2S aligns the slots within a cage to each others.
  PinGroupFilter filtGrpBy1(iPins, 1 );
  CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
  
  CageIPinMLMap::iterator cageItr;
  int slotIdx = 0;
  for (cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
    int const cageNum((*cageItr).first);
    const utl_IPinML ThisCagePinML =((*cageItr).second); // this contains all the pins for this cage

    // get per slot PinML 
    PinGroupFilter filtPinsPerSlot(ThisCagePinML, 1); // use pin filter to get all pins per slot for testing.

    SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;

    // Iterate over slots
    for (slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr, ++slotIdx) {
      utl_IPinML iPinML((*slotItr).second);
      int const slot((*iPinML.Begin()).GetBoardSlot());
      utl_IPinML iPinsPerSlot;
      PinML pinsPerSlot;
      dcvUtil->ensureOddEvenPinPairs(iPinML, perBoardRsrcMap[slot], slot, iPinsPerSlot, pinsPerSlot, "CAN", false);

      std::map <int, utl_IPinML> iPinsAcrossSlmsMap;
      std::map <int, PinML> pinsAcrosSlmsMap;
      dcvUtil->getPinsAcrossSlmsMap(iPinsPerSlot, iPinsAcrossSlmsMap, pinsAcrosSlmsMap);

      dcvUtil->disconnectAll(iPinsPerSlot);

      for (std::map < int, utl_IPinML >::iterator itr(iPinsAcrossSlmsMap.begin()); itr != iPinsAcrossSlmsMap.end(); ++itr) {
        PinML pinsAcrossSlms(pinsAcrosSlmsMap[(*itr).first]);
        VI.Disconnect(pinsAcrossSlms);
      }
    }
  }
}
