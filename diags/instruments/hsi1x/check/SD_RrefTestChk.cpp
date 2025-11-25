
//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2018 by Xcerra, Milpitas, California.                               //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    Xcerra reserves all rights, title and interest with respect to copying,       //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: SD_RrefTestChk.cpp
// Description:
//   Implementation of check that tests instrument cal resistor Force/Sense switch connections.
//
//////////////////////////////////////////////////////////////////////////////////////


#include "SD_RrefTestChk.h"
#include "dev/TaskFactory.h"
#include "UDSTask.h"
#include "SD1_Check_TestID_Registry.h"

#include "genericDlog.h"                             // for GenericDlog
#include "XDB/Phoenix/derived/registers/PHX_HSI2x.h"
#include "testerbus/manager/ThreadInfo.h"            // for getHWContext()
#include "testerbus/manager/InstrumentTable.h"       // for InstrumentTable
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter
#include "instrument_generic/generic/Instrument.h"   // for LTXC::Core::Resource
#include "testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "dev/PinGroupFilter.h"

#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "instrument_generic/generic/IdEeprom.h"
#include "XDB/Phoenix/derived/registers/CPIN_ONLY.h"
#include "testerbus/hwaccess/HWContext.h"

#include "config/phx_hsi1x/SV3D_RegDefinition.h"

#include "cosmlib/numeric/EngValue.h"
#include "config/phx_hsi1x/HeliosGlobals.h"
#include "support_lib/helios_sv3/helios.h"
#include "support_lib/hsix/resource_converter/sv3dResourceConverter.h"

#include "dev/UTLDriver.h"
#include "dev/UTLDriverManager.h"

#include "dev/DcvApiDiagSupport.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter

#include "cosmlib/time/CpuTickTime.h"
#include "../common/SD1_DiagUtil.h"
#include "common/SD_PpmuUtil.h"

using namespace LTXC;
using namespace LTXC::Core;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;
using namespace LTXC::PHX_HSI2x::SEG1::HS2;

namespace{

}//end of namespace

//Generic initialize standard datalog parameters
SD_RrefTestChk::SD_RrefTestChk()
{
  PMU_0VDlogId = 0;
  if1ref_RDlogId = 1000;
  if1_0V8_RrawDlogId = 2000;
  vs2_0V8RrawDlogId = 3000;
  if1_0V8_RDlogId = 4000;
  vs2_0V8RDlogId = 5000;
  vf1_0V8_RrawDlogId = 6000;
  vf1_0V8_RDlogId = 7000;
  rf1_0V8RDlogId = 8000;
  iopen1_EF_F_RrawDlogId = 9000;
  iopen1_EF_F_RDlogId = 10000;
  iopen1_RrawSDlogId = 11000;
  iopen1_RDlogId = 12000;

  PMU_0VDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", 0V reference voltage ";
  if1ref_RDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", 0A reference current ";
  if1_0V8_RrawDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", PMU1 raw MI ";
  vs2_0V8RrawDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", PMU2 raw MV ";
  if1_0V8_RDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", PMU1 MI ";
  vs2_0V8RDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", PMU2 MV ";
  vf1_0V8_RrawDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", PMU1 raw MV at DUT ";
  vf1_0V8_RDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", PMU1 MV at DUT ";
  rf1_0V8RDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", switch impedance";
  iopen1_EF_F_RrawDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", PMU1 raw MI open EF1 ";
  iopen1_EF_F_RDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", PMU1 MI open EF1 ";
  iopen1_RrawSDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", PMU1 raw MI resistor switch open: ";
  iopen1_RDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", PMU1 MI resistor switch open: ";
}

bool SD_RrefTestChk::runtest(const utl_IPinML& iPins, int dcvMode)
{
  bool status(true);
  double percentLim(0.25);
  double voltageLim(0.3);
  double rawVoltageLim(0.5);
  double rswOffsetLim(10.0);
  double rawPctIRangeLim(0.1);
  double pctIRangeLim(0.025);
  int avgCount(1);
  std::vector<double> rswOffsetLims;

  isSim = LTXC::Core::TesterBusIf().isSimMode();
  PpmuDcvUtil *DCV_AdcMeasUtil = PpmuDcvUtil::getInstance();

  // generic parameters
  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("PercentLim", percentLim);
  DiagSupportLib::GetCharParameter("VoltageLim", voltageLim);
  DiagSupportLib::GetCharParameter("RawPctIRangeLim", rawPctIRangeLim);
  DiagSupportLib::GetCharParameter("PctIRangeLim", pctIRangeLim);
  DiagSupportLib::GetCharParameter("RawVoltageLim", rawVoltageLim);
  DiagSupportLib::GetCharParameter("RswOffsetLim24p9Ohm", rswOffsetLim);
  rswOffsetLims.push_back(rswOffsetLim);
  DiagSupportLib::GetCharParameter("RswOffsetLim100Ohm", rswOffsetLim);
  rswOffsetLims.push_back(rswOffsetLim);
  DiagSupportLib::GetCharParameter("RswOffsetLim499Ohm", rswOffsetLim);
  rswOffsetLims.push_back(rswOffsetLim);
  DiagSupportLib::GetCharParameter("RswOffsetLim2p37KOhm", rswOffsetLim);
  rswOffsetLims.push_back(rswOffsetLim);
  DiagSupportLib::GetCharParameter("RswOffsetLim10p2KOhm", rswOffsetLim);
  rswOffsetLims.push_back(rswOffsetLim);
  DiagSupportLib::GetCharParameter("RswOffsetLim47p5KOhm", rswOffsetLim);
  rswOffsetLims.push_back(rswOffsetLim);
  DiagSupportLib::GetCharParameter("RswOffsetLim200KOhm", rswOffsetLim);
  rswOffsetLims.push_back(rswOffsetLim);
  DiagSupportLib::GetCharParameter("RswOffsetLim953KOhm", rswOffsetLim);
  rswOffsetLims.push_back(rswOffsetLim);
  DiagSupportLib::GetCharParameter("AvgCount", avgCount);

  double ResistorValues [] = {24.9, 100.0, 499.0, 2370.0, 10200.0, 47500.0, 200000.0, 953000.0};
  std::string ResistorNames [] = {"24.9 Ohm", "100 Ohm", "499 Ohm", "2.37K Ohm", "10.2K Ohm", "47.5K Ohm", "200k Ohm", "953k Ohm"};
  double hwIrangeValues [] = {40.0e-3, 40.0e-3, 4.0e-3 ,4.0e-3 ,400.0e-6 ,40e-6 ,40e-6 ,4.0e-6 }; // hardware MI ranges
  double IrangeValues [] = {25.0e-3, 25.0e-3, 4.0e-3 ,4.0e-3 ,400.0e-6 ,40e-6 ,40e-6 ,4.0e-6 };
  PpmuDcvUtil::PpmuIRanges MIrange[] = {
    PpmuDcvUtil::IRANGE0_25mA,  PpmuDcvUtil::IRANGE0_25mA, PpmuDcvUtil::IRANGE0_4mA,  PpmuDcvUtil::IRANGE0_4mA,
    PpmuDcvUtil::IRANGE0_400uA, PpmuDcvUtil::IRANGE0_40uA, PpmuDcvUtil::IRANGE0_40uA, PpmuDcvUtil::IRANGE0_4uA};
  double settlingDelays[] = {
    50e-6, 50e-6,   50e-6,   50e-6,
    25e-6, 2500e-6, 2500e-6, 25000e-6};
  int ResistorSwitch [] = {R24P9, R100, R499, R2K37, R10K2, R47K5, R200K, R953K};
  std::string switchType [] = {"FORCE", "SENSE"};
  double calFvOffset = 0.0;

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().enableLog();

  PinGroupFilter filtGrpBy1(iPins, 1 );
  CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
  for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++ ) {
    const utl_IPinML ThisCagePinML = ((*cageItr).second); // this contains all the selected pins for this cage
    // get per slot PinML 
    PinGroupFilter filtPinsPerSlot(ThisCagePinML, 1); // use pin filter to get all pins per slot for testing.

    SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());

    for (SlotIPinMLMap::iterator slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr) {
      utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot 
      int const slot((*iPinsPerSlot.Begin()).GetBoardSlot());

      PinGroupFilter filtPerSlotPmu1Ch1(iPinsPerSlot, 128, 0);
      utl_IPinML iPinsPerSlotPmu1Ch1 = filtPerSlotPmu1Ch1.PinMLGroup();
      PinML pinMLPmu1Ch1(UTL_GetPinMLFromPgid(iPinsPerSlotPmu1Ch1.GetPgid()));

      PinGroupFilter filtPerSlotPmu2Ch1(iPinsPerSlot, 128, 6); // use pin filter to get all pins per slot for testing.
      utl_IPinML iPinsPerSlotPmu2Ch1 = filtPerSlotPmu2Ch1.PinMLGroup();
      PinML pinMLPmu2Ch1(UTL_GetPinMLFromPgid(iPinsPerSlotPmu2Ch1.GetPgid()));

      //if a PMU per pin is not present skip to the next EF switch 
      if(pinMLPmu1Ch1.GetNumPins() < 1 || pinMLPmu2Ch1.GetNumPins() < 1){
        GenericDlog::DLogFailMessage(slot, 0, 0, "Not enough PMU pins to perform this test.", "");
        continue;
      }

      FloatS1D PMU1_0VS1D(pinMLPmu1Ch1.GetNumPins(), 0.0);
      FloatS1D PMU1_0FVS1D(pinMLPmu1Ch1.GetNumPins(), 0.0);
      FloatS1D PMU2_0VS1D(pinMLPmu2Ch1.GetNumPins(), 0.0);
      FloatS1D simPMU_0VS1D(pinMLPmu1Ch1.GetNumPins(), 0.0);

      VI.Initialize ((pinMLPmu1Ch1+pinMLPmu2Ch1));//set the deault configuration 

      // set first pmu channel to driver aux-mon
      int writePeCenMonCtl = PE_CEN_MON_CTL_CON_INT_EF_EF_WE | PE_CEN_MON_CTL_CON_INT_EF_EF |
                             PE_CEN_MON_CTL_CON_INT_ES_ES_WE | PE_CEN_MON_CTL_CON_INT_ES_ES;
      // connect int-ES and int-EF to ES and EF
      int writePeChDiag = PE_CH_DIAG_CON_PMU_INT_EF_WE | 0;
      // Aux mon P and N to int-ES and int-EF
      int writePeChMonCtl = PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (0x6 << PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET) |
                            PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (0x6 << PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET);

      // 0.1. Close VLOW_GND and open VLOW_2V375 and VLOW_NEG1V125 switches.
      SD1DcvUtil::connectSwitchtoCalbus( iPinsPerSlotPmu1Ch1, VLOW_GND, OTHER_TYPE, CONNECT);
      SD1DcvUtil::connectSwitchtoCalbus( iPinsPerSlotPmu1Ch1, VLOW_2V375 | VLOW_NEG1V125, OTHER_TYPE, DISCONNECT);

      bool PMUrefDone = false;
      //Iterate over all available Resistors
      for(int RIdx = 0; RIdx < 8 ; RIdx++){
        double resistorValue = ResistorValues[RIdx];
        double IrangeValue = IrangeValues[RIdx];
        double hwIrangeValue = hwIrangeValues[RIdx];
        int resistorSw = ResistorSwitch[RIdx];
        rswOffsetLim = rswOffsetLims[RIdx];

        //Iterate over switch type fsIdx ==  0       /*****R_FORCE****/      fsIdx ==  1       /*****R_SENSE****/ 
        for (int fsIdx = 0; fsIdx < 2; fsIdx++) {

          // 0.2. Set PMU1 ch1 for FV=0.8V 25mA range and PMU2 ch1 to MV at Int-EF/Int-ES (reg PE_CH_MON_CTL),
          //   and connect Int-EF and Int-ES to EF and ES ports (reg PE_CH_DIAG) on both PMUs.

          const int testIDoffset = 1000000*fsIdx + 100000*RIdx;
          int testID = 0;
          std::string currentRsw = ResistorNames[RIdx] + " " + switchType[fsIdx] + " switch ";
          double switchPathImp = ((fsIdx == 0) ? 9.7 : 51.5);
          double forceVoltage = ((RIdx == 0 && fsIdx == 0) ? 0.8 : 1.0);
          double rawIrangeOffset = hwIrangeValue*rawPctIRangeLim;
          double IrangeOffset = hwIrangeValue*pctIRangeLim;

          VI.SetMeasureIRange (pinMLPmu1Ch1, 25.0e-3);
          VI.ForceV(pinMLPmu1Ch1, 0.0);

          //Int-EF/Int-ES connect at MV time
          //Int-EF/Int-ES to EF & ES at MV time
          // 1.1. Close R24P9_F (reg CAL_RLY_CAL_0) and R24P9_S (reg CAL_RLY_CAL_1B) switches.
          SD1DcvUtil::connectSwitchtoCalbus(iPinsPerSlotPmu1Ch1, resistorSw, FORCE | SENSE, CONNECT);

          if(fsIdx == 0){
            // 1.3. Close EF1_F (reg CAL_RLY_CAL_0), and EF2_S (reg CAL_RLY_CAL_1A) switches.
            SD1DcvUtil::connectSwitchtoCalbus(iPinsPerSlotPmu1Ch1, EF1, FORCE, CONNECT);
            SD1DcvUtil::connectSwitchtoCalbus(iPinsPerSlotPmu1Ch1, EF2, SENSE, CONNECT);
          }

          if(PMUrefDone == false){
            // 1.4. MV on both PMUs ch1 at Int-EF/Int-ES and save as PMU1_0V and PMU2_0V.    

            DCV_AdcMeasUtil->readADCVoltageMeasure(
              iPinsPerSlotPmu1Ch1, //pgid containing max 1 pin per ADC
              avgCount, //number of samples averaged
              PMU1_0VS1D, //returned ADC measurements
              simPMU_0VS1D,
              settlingDelays[RIdx],
              true,
              writePeCenMonCtl,
              writePeChDiag,
              writePeChMonCtl,
              false);

            DCV_AdcMeasUtil->readADCVoltageMeasure(
              iPinsPerSlotPmu2Ch1, //pgid containing max 1 pin per ADC
              avgCount, //number of samples averaged
              PMU2_0VS1D, //returned ADC measurements
              simPMU_0VS1D,
              settlingDelays[RIdx],
              true,
              writePeCenMonCtl,
              writePeChDiag,
              writePeChMonCtl,
              false);

            //FV offset cal to improve MI measurements
            writePeChDiag = PE_CH_DIAG_CON_PMU_INT_EF_WE | PE_CH_DIAG_CON_PMU_INT_EF;

            writePeChMonCtl = PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (0x6 << PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET) |
                              PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (0x6 << PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET);

            DCV_AdcMeasUtil->readADCVoltageMeasure(
              iPinsPerSlotPmu1Ch1, //pgid containing max 1 pin per ADC
              avgCount, //number of samples averaged
              PMU1_0FVS1D, //returned ADC measurements
              simPMU_0VS1D,
              settlingDelays[RIdx],
              true,
              writePeCenMonCtl,
              writePeChDiag,
              writePeChMonCtl,
              false);

            calFvOffset = PMU1_0FVS1D[0];

            if (verbose & SUPPORT_INFO) {
              PMU_0VExpect = 0.0;
              PMU_0VLoLimit = -rawVoltageLim;
              PMU_0VHiLimit = rawVoltageLim;
              testID = PMU_0VDlogId + testIDoffset;
              std::stringstream PMU1_0VDlogMsg;
              std::stringstream PMU1_0FVDlogMsg;
              std::stringstream PMU2_0VDlogMsg;
              PMU1_0VDlogMsg << PMU_0VDlogMsg.str() << " PMU1 MV";
              PMU1_0FVDlogMsg << PMU_0VDlogMsg.str() << " PMU1 FV";
              PMU2_0VDlogMsg << PMU_0VDlogMsg.str() << " PMU2 MV";

              status &= SD1DcvUtil::datalogMeasurements(
                iPinsPerSlotPmu1Ch1,
                testID,
                PMU1_0VS1D,
                PMU_0VExpect,
                PMU_0VLoLimit,
                PMU_0VHiLimit,
                DCV::DLOG_UNIT_VOLT,
                PMU1_0VDlogMsg,
                isSim);
              status &= SD1DcvUtil::datalogMeasurements(
                iPinsPerSlotPmu1Ch1,
                testID+300,
                PMU1_0FVS1D,
                PMU_0VExpect,
                PMU_0VLoLimit,
                PMU_0VHiLimit,
                DCV::DLOG_UNIT_VOLT,
                PMU1_0FVDlogMsg,
                isSim);
              status &= SD1DcvUtil::datalogMeasurements(
                iPinsPerSlotPmu2Ch1,
                testID+500,
                PMU2_0VS1D,
                PMU_0VExpect,
                PMU_0VLoLimit,
                PMU_0VHiLimit,
                DCV::DLOG_UNIT_VOLT,
                PMU2_0VDlogMsg,
                isSim);
            }
            PMUrefDone = true;
          }
          // 1.5. Set PMU1 ch1 to FV=0.8V (25mA range)
          // 2.1. Set PMU1 ch1 FV=1V (25mA range).
          VI.SetMeasureIRange(pinMLPmu1Ch1, IrangeValue);
          VI.ForceV(pinMLPmu1Ch1, forceVoltage - calFvOffset);

          if (fsIdx != 0) { // for the sense switch
            // 2.2. Close EF1_S and EF2_F.  Switch roles between force and sense so that we can check the sense switches.
            SD1DcvUtil::connectSwitchtoCalbus(iPinsPerSlotPmu1Ch1, EF1, SENSE, CONNECT);
            SD1DcvUtil::connectSwitchtoCalbus(iPinsPerSlotPmu1Ch1, EF2, FORCE, CONNECT);
          }

          // 1.6. MI on PMU1 ch1 and save as If1ref_R24.9_25mA.
          // 2.3. MI on PMU1 ch1 and save as Is1ref_R24.9_25mA.
          FloatS1D If1ref_RS1D(pinMLPmu1Ch1.GetNumPins(), 0.0);
          FloatS1D simIf1ref_RS1D(pinMLPmu1Ch1.GetNumPins(), 0.0);

          writePeChDiag = PE_CH_DIAG_CON_PMU_INT_EF_WE | 0;

          // Aux mon P and N to MIraw
          writePeChMonCtl = PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (0x3 << PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET) |
                            PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (0x3 << PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET);

          DCV_AdcMeasUtil->readADCCurrentMeasure(
            iPinsPerSlotPmu1Ch1, //pgid containing max 1 pin per ADC
            avgCount, //number of samples averaged
            If1ref_RS1D, //returned ADC measurements
            simIf1ref_RS1D,
            MIrange[RIdx],
            settlingDelays[RIdx],
            writePeCenMonCtl,
            writePeChDiag,
            writePeChMonCtl,
            false);

          if (verbose & SUPPORT_INFO) {
            if1ref_RExpect = 0.0;
            if1ref_RLoLimit = -rawIrangeOffset;
            if1ref_RHiLimit = rawIrangeOffset;
            testID = if1ref_RDlogId + testIDoffset;
            std::stringstream if1ref_RDlogMsg2;
            if1ref_RDlogMsg2 << if1ref_RDlogMsg.str() << currentRsw;

            status &= SD1DcvUtil::datalogMeasurements(
              iPinsPerSlotPmu1Ch1,
              testID,
              If1ref_RS1D,
              if1ref_RExpect,
              if1ref_RLoLimit,
              if1ref_RHiLimit,
              DCV::DLOG_UNIT_AMP,
              if1ref_RDlogMsg2,
              isSim);
          }

          // 1.7. Connect PMU1 ch1 (to DUT).
          // 2.4. Connect PMU1 ch1 (to DUT).      
          VIDIAG.ConnectDCV (pinMLPmu1Ch1, VI_TO_DUT, VI_MODE_LOCAL);

          // 1.8. MI on PMU1 ch1 and MV on PMU2 ch1 and save as If1_0V8_R24.9raw and Vs2_0V8_R24.9raw,
          //   and calculate If1_0V8_R24.9 and Vs2_0V8_R24.9 by subtracting their references.
          //   Also calculate Imf1_0V8_R24.9 = Vs2_0V8_R24.9/24.9.
          // 2.5. MI on PMU1 ch1 and MV PMU2 ch1 and save as Is1_1V_R24.9raw and Vf2_1V_R24.9raw,
          //   and calculate Is1_1V_R24.9 and Vf2_1V_R24.9 by subtracting their references. Also calculate
          //   Ims1_1V_R24.9 = Vf2_1V_R24.9/24.9

          FloatS1D If1_0V8_RrawS1D(pinMLPmu1Ch1.GetNumPins(), 0.0);
          FloatS1D Vs2_0V8RrawS1D(pinMLPmu2Ch1.GetNumPins(), 0.0);
          FloatS1D simIf1_0V8_RrawS1D(pinMLPmu1Ch1.GetNumPins(), 23.1e-3);
          FloatS1D simVs2_0V8RrawS1D(pinMLPmu2Ch1.GetNumPins(), .576);

          // connect int-ES and int-EF to ES and EF
          writePeChDiag = PE_CH_DIAG_CON_PMU_INT_EF_WE | PE_CH_DIAG_CON_PMU_INT_EF;
          // Aux mon P and N to MIraw
          writePeChMonCtl = PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (0x3 << PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET) |
                            PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (0x3 << PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET);

          DCV_AdcMeasUtil->readADCCurrentMeasure(
            iPinsPerSlotPmu1Ch1, //pgid containing max 1 pin per ADC
            avgCount, //number of samples averaged
            If1_0V8_RrawS1D, //returned ADC measurements
            simIf1_0V8_RrawS1D,
            MIrange[RIdx],
            settlingDelays[RIdx], 
            writePeCenMonCtl,
            writePeChDiag,
            writePeChMonCtl,
            false);

          //Aux mon P and N to int-ES and int-EF
          writePeChMonCtl = PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (0x6 << PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET) |
                            PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (0x6 << PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET);

          DCV_AdcMeasUtil->readADCVoltageMeasure(
            iPinsPerSlotPmu2Ch1, //pgid containing max 1 pin per ADC
            avgCount, //number of samples averaged
            Vs2_0V8RrawS1D, //returned ADC measurements
            simVs2_0V8RrawS1D,
            settlingDelays[RIdx],
            true,
            writePeCenMonCtl,
            -1,
            writePeChMonCtl,
            false);

          FloatS1D If1_0V8_RS1D = If1_0V8_RrawS1D - If1ref_RS1D;
          FloatS1D Vs2_0V8RS1D = Vs2_0V8RrawS1D - PMU2_0VS1D;
          FloatS1D Imf11_0V8_RS1D = Vs2_0V8RS1D/resistorValue;//the denominator is the resistor value for this test

          if (verbose & SUPPORT_INFO) {
            if1_0V8_RrawExpect = (forceVoltage/(resistorValue+switchPathImp));
            if1_0V8_RrawLoLimit = if1_0V8_RrawExpect - (if1_0V8_RrawExpect*percentLim + rawIrangeOffset);
            if1_0V8_RrawHiLimit = if1_0V8_RrawExpect + (if1_0V8_RrawExpect*percentLim + rawIrangeOffset);
            testID = if1_0V8_RrawDlogId + testIDoffset;
            std::stringstream if1_0V8_RrawDlogMsg2;
            if1_0V8_RrawDlogMsg2 << if1_0V8_RrawDlogMsg.str() << currentRsw;

            status &= SD1DcvUtil::datalogMeasurements(
              iPinsPerSlotPmu1Ch1,
              testID,
              If1_0V8_RrawS1D,
              if1_0V8_RrawExpect,
              if1_0V8_RrawLoLimit,
              if1_0V8_RrawHiLimit,
              DCV::DLOG_UNIT_AMP,
              if1_0V8_RrawDlogMsg2,
              isSim);

            vs2_0V8RrawExpect = (forceVoltage*resistorValue/(resistorValue+switchPathImp));
            vs2_0V8RrawLoLimit = vs2_0V8RrawExpect - rawVoltageLim;
            vs2_0V8RrawHiLimit = vs2_0V8RrawExpect + rawVoltageLim;
            testID = vs2_0V8RrawDlogId + testIDoffset;
            std::stringstream vs2_0V8RrawDlogMsg2;
            vs2_0V8RrawDlogMsg2 << vs2_0V8RrawDlogMsg.str() << currentRsw;

            status &= SD1DcvUtil::datalogMeasurements(
              iPinsPerSlotPmu2Ch1,
              testID,
              Vs2_0V8RrawS1D,
              vs2_0V8RrawExpect,
              vs2_0V8RrawLoLimit,
              vs2_0V8RrawHiLimit,
              DCV::DLOG_UNIT_VOLT,
              vs2_0V8RrawDlogMsg2,
              isSim);
          }

          if1_0V8_RExpect = (forceVoltage/(resistorValue+switchPathImp));
          if1_0V8_RLoLimit = if1_0V8_RExpect - (if1_0V8_RExpect*percentLim + IrangeOffset);
          if1_0V8_RHiLimit = if1_0V8_RExpect + (if1_0V8_RExpect*percentLim + IrangeOffset);
          testID = if1_0V8_RDlogId + testIDoffset;
          std::stringstream if1_0V8_RDlogMsg2;
          if1_0V8_RDlogMsg2 << if1_0V8_RDlogMsg.str() << currentRsw;

          status &= SD1DcvUtil::datalogMeasurements(
            iPinsPerSlotPmu1Ch1,
            testID,
            If1_0V8_RS1D,
            if1_0V8_RExpect,
            if1_0V8_RLoLimit,
            if1_0V8_RHiLimit,
            DCV::DLOG_UNIT_AMP,
            if1_0V8_RDlogMsg2,
            isSim);

          vs2_0V8RExpect = (forceVoltage*resistorValue/(resistorValue+switchPathImp));
          vs2_0V8RLoLimit = vs2_0V8RExpect - voltageLim;
          vs2_0V8RHiLimit = vs2_0V8RExpect + voltageLim;
          testID = vs2_0V8RDlogId + testIDoffset;
          std::stringstream vs2_0V8RDlogMsg2;
          vs2_0V8RDlogMsg2 << vs2_0V8RDlogMsg.str() << currentRsw;

          status &= SD1DcvUtil::datalogMeasurements(
            iPinsPerSlotPmu2Ch1,
            testID,
            Vs2_0V8RS1D,
            vs2_0V8RExpect,
            vs2_0V8RLoLimit,
            vs2_0V8RHiLimit,
            DCV::DLOG_UNIT_VOLT,
            vs2_0V8RDlogMsg2,
            isSim);

          // datalog here 

          // 1.9. MV on PMU1 ch1 DUT/Int-ES, save as Vf1_0V8_R24.9raw, can calculate
          //   Vf1_0V8_R24.9 = Vf1_0V8_R24.9raw - PMU1_0V and
          //   Rf1_0V8_R24.9 = (Vf1_0V8_R24.9-Vs2_0V8_R24.9) / Imf1_0V8_R24.9
          // 2.6. MV on PMU1 ch1 DUT/Int-ES, save as Vs1_1V_R24.9raw, can calculate
          //   Vs1_1V_R24.9 = Vs1_1V_R24.9raw - PMU1_0V and
          //   Rs1_1V_R24.9 = (Vf1_1V_R24.9-Vs2_1V_R24.9) / Ims1_1V_R24.9

          FloatS1D Vf1_0V8_RrawS1D(pinMLPmu2Ch1.GetNumPins(), 0.0);
          FloatS1D simVf1_0V8_RrawS1D(pinMLPmu1Ch1.GetNumPins(), 0.8);

          // Aux mon P and N to DUT and Int-ES
          writePeChMonCtl = PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (0x0 << PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET) |
                            PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (0x6 << PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET);

          DCV_AdcMeasUtil->readADCVoltageMeasure(
            iPinsPerSlotPmu1Ch1, //pgid containing max 1 pin per ADC
            avgCount, //number of samples averaged
            Vf1_0V8_RrawS1D, //returned ADC measurements
            simVf1_0V8_RrawS1D,
            settlingDelays[RIdx],
            true,
            writePeCenMonCtl,
            writePeChDiag,
            writePeChMonCtl,
            false);

          FloatS1D Vf1_0V8_RS1D = Vf1_0V8_RrawS1D - PMU1_0VS1D;
          FloatS1D Rf1_0V8RS1D = (Vf1_0V8_RS1D-Vs2_0V8RS1D)/Imf11_0V8_RS1D;//the denominator is the resistor value for this test
          if (verbose & SUPPORT_INFO){
            vf1_0V8_RrawExpect = forceVoltage;
            vf1_0V8_RrawLoLimit = vf1_0V8_RrawExpect - rawVoltageLim;
            vf1_0V8_RrawHiLimit = vf1_0V8_RrawExpect + rawVoltageLim;
            testID = vf1_0V8_RrawDlogId + testIDoffset;
            std::stringstream vf1_0V8_RrawDlogMsg2;
            vf1_0V8_RrawDlogMsg2 << vf1_0V8_RrawDlogMsg.str() << currentRsw;

            status &= SD1DcvUtil::datalogMeasurements(
              iPinsPerSlotPmu1Ch1,
              testID,
              Vf1_0V8_RrawS1D,
              vf1_0V8_RrawExpect,
              vf1_0V8_RrawLoLimit,
              vf1_0V8_RrawHiLimit,
              DCV::DLOG_UNIT_VOLT,
              vf1_0V8_RrawDlogMsg2,
              isSim);

            vf1_0V8_RExpect = forceVoltage;
            vf1_0V8_RLoLimit = vf1_0V8_RExpect - voltageLim;
            vf1_0V8_RHiLimit = vf1_0V8_RExpect + voltageLim;
            testID = vf1_0V8_RDlogId + testIDoffset;
            std::stringstream vf1_0V8_RDlogMsg2;
            vf1_0V8_RDlogMsg2 << vf1_0V8_RDlogMsg.str() << currentRsw;

            status &= SD1DcvUtil::datalogMeasurements(
              iPinsPerSlotPmu1Ch1,
              testID,
              Vf1_0V8_RS1D,
              vf1_0V8_RExpect,
              vf1_0V8_RLoLimit,
              vf1_0V8_RHiLimit,
              DCV::DLOG_UNIT_VOLT,
              vf1_0V8_RDlogMsg2,
              isSim);

            rf1_0V8RExpect = switchPathImp;
            rf1_0V8RLoLimit = rf1_0V8RExpect - rswOffsetLim;
            rf1_0V8RHiLimit = rf1_0V8RExpect + rswOffsetLim;
            testID = rf1_0V8RDlogId + testIDoffset;
            std::stringstream rf1_0V8RDlogMsg2;
            rf1_0V8RDlogMsg2 << rf1_0V8RDlogMsg.str() << currentRsw;

            status &= SD1DcvUtil::datalogMeasurements(
              iPinsPerSlotPmu1Ch1,
              testID,
              Rf1_0V8RS1D,
              rf1_0V8RExpect,
              rf1_0V8RLoLimit,
              rf1_0V8RHiLimit,
              DCV::DLOG_UNIT_OHM,
              rf1_0V8RDlogMsg2,
              isSim);
          }

          if(fsIdx == 0){
            // 1.10. Open EF1_F.
            SD1DcvUtil::connectSwitchtoCalbus( iPinsPerSlotPmu1Ch1, EF1, FORCE, DISCONNECT);
          } else{
            // 2.7. Open EF1_S.
            SD1DcvUtil::connectSwitchtoCalbus( iPinsPerSlotPmu1Ch1, EF1, SENSE, DISCONNECT);
          }

          // 1.11. MI at PMU1 ch1, save as Iopen1_EF_F_R24.9raw and
          //   calculate Iopen1_EF_F_R24.9= Iopen1_ EF_F_R24.9raw-If1ref_R24.9_25mA.
          // 2.8. MI at PMU1 ch1, save as Iopen1_EF_S_R24.9raw and
          //   calculate Iopen1_EF_S_R24.9= Iopen1_ EF_S_R24.9raw-If1ref_R24.9_25mA.

          FloatS1D Iopen1_EF_F_RrawS1D(pinMLPmu1Ch1.GetNumPins(), 0.0);
          FloatS1D simIopen1_EF_F_RrawS1D(pinMLPmu1Ch1.GetNumPins(), 0.0);

          // Aux mon P and N to MIraw
          writePeChMonCtl = PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (0x3 << PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET) |
                            PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (0x3 << PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET);

          DCV_AdcMeasUtil->readADCCurrentMeasure(
            iPinsPerSlotPmu1Ch1, //pgid containing max 1 pin per ADC
            avgCount, //number of samples averaged
            Iopen1_EF_F_RrawS1D, //returned ADC measurements
            simIopen1_EF_F_RrawS1D,
            MIrange[RIdx],
            settlingDelays[RIdx],
            writePeCenMonCtl,
            writePeChDiag,
            writePeChMonCtl,
            false);

          FloatS1D Iopen1_EF_F_RS1D = Iopen1_EF_F_RrawS1D - If1ref_RS1D;

          if (verbose & SUPPORT_INFO){ 
            iopen1_EF_F_RrawExpect = 0.0;
            iopen1_EF_F_RrawLoLimit = iopen1_EF_F_RrawExpect - rawIrangeOffset;
            iopen1_EF_F_RrawHiLimit = iopen1_EF_F_RrawExpect + rawIrangeOffset;
            testID = iopen1_EF_F_RrawDlogId + testIDoffset;
            std::stringstream iopen1_EF_F_RrawDlogMsg2;
            iopen1_EF_F_RrawDlogMsg2 << iopen1_EF_F_RrawDlogMsg.str() << ((fsIdx == 0) ? "Force " : "Sense ") << currentRsw;

            status &= SD1DcvUtil::datalogMeasurements(
              iPinsPerSlotPmu1Ch1,
              testID,
              Iopen1_EF_F_RrawS1D,
              iopen1_EF_F_RrawExpect,
              iopen1_EF_F_RrawLoLimit,
              iopen1_EF_F_RrawHiLimit,
              DCV::DLOG_UNIT_AMP,
              iopen1_EF_F_RrawDlogMsg2,
              isSim);
          }

          iopen1_EF_F_RExpect = 0.0;
          iopen1_EF_F_RLoLimit = iopen1_EF_F_RExpect - IrangeOffset;
          iopen1_EF_F_RHiLimit = iopen1_EF_F_RExpect + IrangeOffset;
          testID = iopen1_EF_F_RDlogId + testIDoffset;
          std::stringstream iopen1_EF_F_RDlogMsg2;
          iopen1_EF_F_RDlogMsg2 << iopen1_EF_F_RDlogMsg.str() << ((fsIdx == 0) ? "Force " : "Sense ") << currentRsw;

          status &= SD1DcvUtil::datalogMeasurements(
            iPinsPerSlotPmu1Ch1,
            testID,
            Iopen1_EF_F_RS1D,
            iopen1_EF_F_RExpect,
            iopen1_EF_F_RLoLimit,
            iopen1_EF_F_RHiLimit,
            DCV::DLOG_UNIT_AMP,
            iopen1_EF_F_RDlogMsg2,
            isSim);

          if(fsIdx == 0){
            // 1.12. Close EF1_F and open R24.9_F.
            SD1DcvUtil::connectSwitchtoCalbus( iPinsPerSlotPmu1Ch1, EF1, FORCE, CONNECT);
            SD1DcvUtil::connectSwitchtoCalbus( iPinsPerSlotPmu1Ch1, resistorSw, FORCE, DISCONNECT);
          } else{
            // 2.9. Close EF1_S and open R24.9_S.
            SD1DcvUtil::connectSwitchtoCalbus( iPinsPerSlotPmu1Ch1, EF1, SENSE, CONNECT);
            SD1DcvUtil::connectSwitchtoCalbus( iPinsPerSlotPmu1Ch1, resistorSw, SENSE, DISCONNECT);
          }

          // 1.13. MI at PMU1, save as Iopen1_ R24.9_Fraw and
          //   calculate Iopen1_ R24.9_F= Iopen1_ R24.9_Fraw-If1ref_R24.9_25mA.
          // 2.10. MI at PMU1, save as Iopen1_ R24.9_Sraw and
          //   calculate Iopen1_ R24.9_S= Iopen1_ R24.9_Sraw-If1ref_R24.9_25mA.
          FloatS1D Iopen1_RrawS1D(pinMLPmu1Ch1.GetNumPins(), 0.0);
          FloatS1D simIopen1_RrawS1D(pinMLPmu1Ch1.GetNumPins(), 0.0);

          // Aux mon P and N to MIraw
          writePeChMonCtl = PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (0x3 << PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET) |
                            PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (0x3 << PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET);

          DCV_AdcMeasUtil->readADCCurrentMeasure(
            iPinsPerSlotPmu1Ch1, //pgid containing max 1 pin per ADC
            avgCount, //number of samples averaged
            Iopen1_RrawS1D, //returned ADC measurements
            simIopen1_RrawS1D,
            MIrange[RIdx],
            settlingDelays[RIdx],
            writePeCenMonCtl,
            writePeChDiag,
            writePeChMonCtl,
            false);

          FloatS1D Iopen1_RS1D = Iopen1_RrawS1D - If1ref_RS1D;

          if (verbose & SUPPORT_INFO){  
            iopen1_RrawSExpect = 0.0;
            iopen1_RrawSLoLimit = iopen1_RrawSExpect - rawIrangeOffset;
            iopen1_RrawSHiLimit = iopen1_RrawSExpect + rawIrangeOffset;
            testID = iopen1_RrawSDlogId + testIDoffset;
            std::stringstream iopen1_RrawSDlogMsg2;
            iopen1_RrawSDlogMsg2 << iopen1_RrawSDlogMsg.str() << currentRsw;

            status &= SD1DcvUtil::datalogMeasurements(
              iPinsPerSlotPmu1Ch1,
              testID,
              Iopen1_RrawS1D,
              iopen1_RrawSExpect,
              iopen1_RrawSLoLimit,
              iopen1_RrawSHiLimit,
              DCV::DLOG_UNIT_AMP,
              iopen1_RrawSDlogMsg2,
              isSim);
          }

          iopen1_RExpect = 0.0;
          iopen1_RLoLimit = iopen1_RExpect - IrangeOffset;
          iopen1_RHiLimit = iopen1_RExpect + IrangeOffset;
          testID = iopen1_RDlogId + testIDoffset;
          std::stringstream iopen1_RDlogMsg2;
          iopen1_RDlogMsg2 << iopen1_RDlogMsg.str() << currentRsw;

          status &= SD1DcvUtil::datalogMeasurements(
            iPinsPerSlotPmu1Ch1,
            testID,
            Iopen1_RS1D,
            iopen1_RExpect,
            iopen1_RLoLimit,
            iopen1_RHiLimit,
            DCV::DLOG_UNIT_AMP,
            iopen1_RDlogMsg2,
            isSim);

          // datalog here

          if(fsIdx == 0){
            // 1.14. Open EF1_F and EF2_S, close R24.9_F, and disconnect PMU1 ch1.

            SD1DcvUtil::connectSwitchtoCalbus( iPinsPerSlotPmu1Ch1, EF1, FORCE, DISCONNECT);
            SD1DcvUtil::connectSwitchtoCalbus( iPinsPerSlotPmu1Ch1, EF2, SENSE, DISCONNECT);
            SD1DcvUtil::connectSwitchtoCalbus( iPinsPerSlotPmu1Ch1, resistorSw, FORCE, CONNECT);
            VIDIAG.DisconnectDCV (pinMLPmu1Ch1);
            writePeChDiag = PE_CH_DIAG_CON_PMU_INT_EF_WE | 0;
          } else{
            // 2.11. Open EF1_S and EF2_F.

            SD1DcvUtil::connectSwitchtoCalbus( iPinsPerSlotPmu1Ch1, EF1, SENSE, DISCONNECT);
            SD1DcvUtil::connectSwitchtoCalbus( iPinsPerSlotPmu1Ch1, EF2, FORCE, DISCONNECT);

            // 2.12. Open R24P9_F and R24P9_S switches, and disconnect PMU1 ch1.

            SD1DcvUtil::connectSwitchtoCalbus( iPinsPerSlotPmu1Ch1, resistorSw, FORCE | SENSE, DISCONNECT);
            VIDIAG.DisconnectDCV (pinMLPmu1Ch1);
            writePeChDiag = PE_CH_DIAG_CON_PMU_INT_EF_WE | 0;
          }
          // 2.13. Repeat steps 3 to 27 for R100, use FV=1V, 4mA range for sense path, and skip step 5.
          // 2.14. Repeat steps 3 to 27 for R100, use FV=1V, and skip step 5.
          // 2.15. Repeat steps 3 to 27 for R499, use FV=1V, 4mA range, and skip step 5.
          // 2.16. Repeat steps 3 to 27 for R2K37, use FV=1V, 4mA range, and skip step 5.
          // 2.17. Repeat steps 3 to 27 for R10K2, use FV=1V, 400uA range, and skip step 5.
          // 2.18. Repeat steps 3 to 27 for R47K5, use FV=1V, 40uA range, and skip step 5.
          // 2.19. Repeat steps 3 to 27 for R200K, use FV=1V, 40uA range, and skip step 5.
          // 2.20. Repeat steps 3 to 27 for R953K, use FV=1V, 4uA range, and skip step 5.
        }
      }
    } //for slotItr 
  } //for cageItr

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().disableLog();

  return status;
}

void SD_RrefTestChk::TaskSetup(const utl_IPinML& iPins)
{
  PpmuDcvUtil::getInstance()->setDutsafe(iPins, false);
  //PpmuDcvUtil::getInstance()->outputDutsafe(iPins, "SD_RrefTestChk::TaskSetup");
}

LTXC::DCVAPI::DiagStatus SD_RrefTestChk::Execute(const utl_IPinML& iPins)
{
  int dcvModeInt(0);
  DiagSupportLib::GetTaskParameter("DcvMode", dcvModeInt, 0 /*default*/);
  DcvMode dcvMode((DcvMode)dcvModeInt);
  switch (dcvMode) {
    case CHECKER:
      DCV::GenericDlog::useRegistry(SD1_ck_Registry);
      break;
  default:
    break;
  }

  GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  runtest(iPins, dcvMode);   // pass the full pin list

  // Return status does not really matter:  the DCV datalogger controls the
  // status displayed in the diag summary, and stored in the PDB.
  return DCVAPI::DIAGSTATUS_PASS;
}

void SD_RrefTestChk::TaskCleanup(const utl_IPinML& iPins)
{
  SD1DcvUtil::safeDisconnect(iPins);
  SD1DcvUtil::connectSwitchtoCalbus( iPins, 0xFFFFFFFF, FORCE | SENSE, DISCONNECT); //disconnect all force/sense EF and Rref switches

  PpmuDcvUtil::getInstance()->setDutsafe(iPins, true);
  //PpmuDcvUtil::getInstance()->outputDutsafe(iPins, "SD_RrefTestChk::TaskCleanup");
}

