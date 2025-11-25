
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
// Module: SD_EFSwitchTest.cpp
// Description:
//   Implementation of check that tests Ppmu EF Force/Sense switch connections.
//
//////////////////////////////////////////////////////////////////////////////////////


#include "SD_EFSwitchTest.h"
#include "dev/TaskFactory.h"
#include "UDSTask.h"
#include "SD1_Check_TestID_Registry.h"

#include "genericDlog.h"                             // for GenericDlog
#include "XDB/Phoenix/derived/registers/PHX_HSI2x.h"
///#include "testerbus/manager/TesterBusIf.h"           // for getThreadInfo()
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
SD_EFSwitchTest::SD_EFSwitchTest()
{
  PMUx_VrefDlogId = 0;
  PMUx_IrefDlogId = 1000;
  If1_2V_RrawDlogId = 2000;
  Vs2_2V_RrawDlogId = 3000;
  If1_2V_RDlogId = 4000;
  Vs2_2V_RDlogId = 5000;
  Vf1_2V_RrawDlogId = 6000;
  Vf1_2V_RDlogId = 7000;
  Rf1_2V_RDlogId = 8000;
  Iopen1_EFrawDlogId = 9000;
  Iopen1_EFDlogId = 10000;

  PMUx_VrefDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", PMU 0V reference voltage ";
  PMUx_IrefDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", 0A reference current ";
  If1_2V_RrawDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", PMU1 raw MI ";
  Vs2_2V_RrawDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", PMU2 raw MV  ";
  If1_2V_RDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", PMU1 MI ";
  Vs2_2V_RDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", PMU2 MV ";
  Vf1_2V_RrawDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", PMU1 MV at DUT ";
  Vf1_2V_RDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", PMU1 MV at DUT ";
  Rf1_2V_RDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", switch impedance ";
  Iopen1_EFrawDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", PMU1 raw MI open ";
  Iopen1_EFDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", PMU1 MI open ";
}

bool SD_EFSwitchTest::runtest(const utl_IPinML& iPins, int dcvMode)
{
  bool status(true);
  double percentLim(0.25);
  double voltageLim(0.3);
  double rawVoltageLim(0.5);
  double rswOffsetLim(10.0);
  double rawPctIRangeLim(0.1);
  double pctIRangeLim(0.025);
  int avgCount(1);

  isSim = LTXC::Core::TesterBusIf().isSimMode();
  PpmuDcvUtil *DCV_AdcMeasUtil = PpmuDcvUtil::getInstance();

  // generic parameters
  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("PercentLim", percentLim);
  DiagSupportLib::GetCharParameter("VoltageLim", voltageLim);
  DiagSupportLib::GetCharParameter("RawPctIRangeLim", rawPctIRangeLim);
  DiagSupportLib::GetCharParameter("PctIRangeLim", pctIRangeLim);
  DiagSupportLib::GetCharParameter("RawVoltageLim", rawVoltageLim);
  DiagSupportLib::GetCharParameter("RswOffsetLim", rswOffsetLim);
  DiagSupportLib::GetCharParameter("AvgCount", avgCount);

  DiagSupportLib::GetTaskLimits("PMUx_Vref", PMUx_VrefExpect, PMUx_VrefLoLimit, PMUx_VrefHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("PMUx_Iref", PMUx_IrefExpect, PMUx_IrefLoLimit, PMUx_IrefHiLimit, 0.0, 0.0, 0.0);

  //First channel # of each PMU chip
  int PMUFirstChan [] = {0,6,12,18,24,30,32,40,48,56};//1,2,3,4,5,6,7,8,9,10
  std::string switchNameEFlist[] = {"EF1" , "EF2", "EF3", "EF4", "EF5", "EF6", "EF7", "EF8", "EF9", "EF10"};
  int switchEFlist[] = {EF1, EF2, EF3, EF4, EF5, EF6, EF7, EF8, EF9, EF10};
  std::string switchType [] = {"FORCE", "SENSE"};

  double hwIrangeValue = 40.0e-3;
  double IrangeValue = 25.0e-3;
  double settlingDelay(50e-6); // use delay (50 usec) for 40 mA range
  double refResistor = 100.0;
  double forceVoltage = 2.0;
  double rawIrangeOffset = hwIrangeValue*rawPctIRangeLim;
  double IrangeOffset = hwIrangeValue*pctIRangeLim;

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().enableLog();

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  PinGroupFilter filtGrpBy1(iPins, 1 );
  CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
  for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++ ) {
    const utl_IPinML ThisCagePinML = ((*cageItr).second); // this contains all the selected pins for this cage
    // get per slot PinML 
    PinGroupFilter filtPinsPerSlot(ThisCagePinML, 1); // use pin filter to get all pins per slot for testing.

    SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());

    for (SlotIPinMLMap::iterator slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr) {
      utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot 
      Core::Resource rsrc(iPinsPerSlot.GetFilteredTesterBusResource());

      std::map<int,FloatS1D>mapPMUx_VrefS1D;
      std::map<int,FloatS1D>mapPMUx_IrefS1D;
      std::map<int,FloatS1D>mapPMUx_IrefOpenS1D;

      // set first pmu channel to driver aux-mon
      int writePeCenMonCtl = PE_CEN_MON_CTL_CON_INT_EF_EF_WE | PE_CEN_MON_CTL_CON_INT_EF_EF |
                             PE_CEN_MON_CTL_CON_INT_ES_ES_WE | PE_CEN_MON_CTL_CON_INT_ES_ES;
      // connect int-ES and int-EF to ES and EF
      int writePeChDiag = PE_CH_DIAG_CON_PMU_INT_EF_WE | 0; 
      // Aux mon P and N to int-ES and int-EF
      int writePeChMonCtl = PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (0x6 << PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET) |
                            PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (0x6 << PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET);

      // 1. Close VLOW_GND and open VLOW_2V375 and VLOW_NEG1V125 switches (reg CAL_RLY_CAL_1B).
      //   (wait 1us before step )  This should be default.

      SD1DcvUtil::connectSwitchtoCalbus( iPinsPerSlot, VLOW_2V375 | VLOW_NEG1V125, OTHER_TYPE, DISCONNECT);
      SD1DcvUtil::connectSwitchtoCalbus( iPinsPerSlot, VLOW_GND, OTHER_TYPE, CONNECT);

      // 3. Close R100_F (reg CAL_RLY_CAL_0) and R100_S (reg CAL_RLY_CAL_1B) switches.

      SD1DcvUtil::connectSwitchtoCalbus( iPinsPerSlot, R100, FORCE | SENSE, CONNECT);

      // Open All EF switches

      SD1DcvUtil::connectSwitchtoCalbus( iPinsPerSlot, EF1 | EF2 | EF3 | EF4 | EF5 | EF6 | EF7 | EF8 | EF9 | EF10, FORCE | SENSE, DISCONNECT);

      for(int EFIdx = 0; EFIdx < 10 ; EFIdx++){
        PinGroupFilter filtPerSlotPmuVIref(iPinsPerSlot, 128, PMUFirstChan[EFIdx]);
        utl_IPinML iPinsPerSlotPmuVIref = filtPerSlotPmuVIref.PinMLGroup();
        PinML pinMLPmuVIref(UTL_GetPinMLFromPgid(iPinsPerSlotPmuVIref.GetPgid()));

        //if a PMU per pin is not present skip to the next EF switch 
        if(pinMLPmuVIref.GetNumPins() < 1){
          std::cout << "PMU pin is missing for this test, skipping EF" << EFIdx+1 << " PMU VI ref " << std::endl;
          continue;
        }

        FloatS1D VrefS1D(pinMLPmuVIref.GetNumPins(), 0.0);
        FloatS1D IrefS1D(pinMLPmuVIref.GetNumPins(), 0.0);
        FloatS1D IrefOpenS1D(pinMLPmuVIref.GetNumPins(), 0.0);
        FloatS1D simVrefS1D(pinMLPmuVIref.GetNumPins(), 0.0);

        // 4. Close EF1_F to EF10_F (reg CAL_RLY_CAL_0) and EF1_S to EF10_S (reg CAL_RLY_CAL_1A) switches.

        SD1DcvUtil::connectSwitchtoCalbus( iPinsPerSlot, switchEFlist[EFIdx], FORCE | SENSE, CONNECT);

        // 2. Set all PMU's ch1 to FV=2V 25mA range, MV at Int-EF/Int-ES (reg PE_CH_MON_CTL),
        //   and connect Int-EF and Int-ES to EF and ES ports (reg PE_CH_DIAG).

        VI.Initialize (pinMLPmuVIref);//set the deault configuration 
        VI.SetMeasureIRange (pinMLPmuVIref, IrangeValue);
        VI.ForceV(pinMLPmuVIref, 0.0); //set to 0.0 to do FV MI offset cal instead of 2V
        //Int-EF/Int-ES connect at MV time
        //Int-EF/Int-ES to EF & ES at MV time

        // connect int-ES and int-EF to ES and EF
        int writePeChDiag = PE_CH_DIAG_CON_PMU_INT_EF_WE | PE_CH_DIAG_CON_PMU_INT_EF;
        // Aux mon P and N to int-ES and int-EF
        int writePeChMonCtl = PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (0x6 << PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET) |
                              PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (0x6 << PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET);

        // 5. MV on all PMUs (ch1 at Int-EF/Int-ES) and save as PMUx_ref.  Voltage offset.
        DCV_AdcMeasUtil->readADCVoltageMeasure(
          iPinsPerSlotPmuVIref, //pgid containing max 1 pin per ADC
          avgCount, //number of samples averaged
          VrefS1D, //returned ADC measurements
          simVrefS1D,
          settlingDelay,
          true,
          writePeCenMonCtl,
          writePeChDiag,
          writePeChMonCtl,
          false);

        // 6. MI on all PMUs (ch1) and save as Ifxref_ 25mA.  Current offset.

        writePeChMonCtl = PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (0x3 << PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET) |
                          PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (0x3 << PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET);

        DCV_AdcMeasUtil->readADCCurrentMeasure(
          iPinsPerSlotPmuVIref, //pgid containing max 1 pin per ADC
          avgCount, //number of samples averaged
          IrefS1D, //returned ADC measurements
          simVrefS1D,
          PpmuDcvUtil::IRANGE0_25mA,
          settlingDelay,
          writePeCenMonCtl,
          writePeChDiag,
          writePeChMonCtl,
          false);

        SD1DcvUtil::connectSwitchtoCalbus( iPinsPerSlot, switchEFlist[EFIdx], FORCE | SENSE, DISCONNECT);

        DCV_AdcMeasUtil->readADCCurrentMeasure(
          iPinsPerSlotPmuVIref, //pgid containing max 1 pin per ADC
          avgCount, //number of samples averaged
          IrefOpenS1D, //returned ADC measurements
          simVrefS1D,
          PpmuDcvUtil::IRANGE0_25mA,
          settlingDelay,
          writePeCenMonCtl,
          writePeChDiag,
          writePeChMonCtl,
          false);

        mapPMUx_VrefS1D[EFIdx]=VrefS1D;
        mapPMUx_IrefS1D[EFIdx]=IrefS1D;
        mapPMUx_IrefOpenS1D[EFIdx]=IrefOpenS1D;

        if (verbose & SUPPORT_INFO){
          status &= SD1DcvUtil::datalogMeasurements(
            iPinsPerSlotPmuVIref,
            PMUx_VrefDlogId,
            mapPMUx_VrefS1D[EFIdx],
            PMUx_VrefExpect,
            PMUx_VrefLoLimit,
            PMUx_VrefHiLimit,
            DCV::DLOG_UNIT_VOLT,
            PMUx_VrefDlogMsg,
            isSim);

          status &= SD1DcvUtil::datalogMeasurements(
            iPinsPerSlotPmuVIref,
            PMUx_IrefDlogId,
            mapPMUx_IrefS1D[EFIdx],
            PMUx_IrefExpect,
            PMUx_IrefLoLimit,
            PMUx_IrefHiLimit,
            DCV::DLOG_UNIT_AMP,
            PMUx_IrefDlogMsg,
            isSim);

        }
      }

      // 7. Disconnect all EF_F and EF_S switches.
      reg.setResource(rsrc);
      reg.write(PE_CH_DIAG, PE_CH_DIAG_CON_PMU_INT_EF_WE | 0);

      SD1DcvUtil::connectSwitchtoCalbus(iPinsPerSlot, EF1 | EF2 | EF3 | EF4 | EF5 | EF6 | EF7 | EF8 | EF9 | EF10, FORCE | SENSE, DISCONNECT);

      // Iterate over all EF switches
      for (int EFIdx = 0; EFIdx < 10 ; EFIdx++) {
        int EFIdx2 = ((EFIdx%2 == 0) ? EFIdx+1 : EFIdx-1); // determine secondary EFswitch position in list
        int EFSwitch1 = switchEFlist[EFIdx];
        int EFSwitch2 = ((EFIdx%2 == 0) ? switchEFlist[EFIdx2] : switchEFlist[EFIdx2]); // (EFIdx%2 == 0) if odd # Pmu chip

        PinGroupFilter filtPerSlotPmu1(iPinsPerSlot, 128, PMUFirstChan[EFIdx]);
        utl_IPinML iPinsPerSlotPmu1 = filtPerSlotPmu1.PinMLGroup();
        PinML pinMLPmu1(UTL_GetPinMLFromPgid(iPinsPerSlotPmu1.GetPgid()));

        PinGroupFilter filtPerSlotPmu2(iPinsPerSlot, 128, PMUFirstChan[EFIdx2]);
        utl_IPinML iPinsPerSlotPmu2 = filtPerSlotPmu2.PinMLGroup();
        PinML pinMLPmu2(UTL_GetPinMLFromPgid(iPinsPerSlotPmu2.GetPgid()));

        VI.ForceV(pinMLPmu1, forceVoltage);
        VI.ForceV(pinMLPmu2, forceVoltage);

        // Iterate over switch type fsIdx ==  0       /*****FORCE****/      fsIdx ==  1       /*****SENSE****/ 
        for (int fsIdx = 0; fsIdx < 2; fsIdx++) {
          const int testIDoffset = 1000000*fsIdx + 100000*EFIdx;
          int testID = 0;
          std::string currentEFsw = switchNameEFlist[EFIdx] + " " + switchType[fsIdx] + " switch ";
          double switchPathImp = ((fsIdx == 0) ? 9.7 : 51.5);

          // if a PMU per pin is not present skip to the next EF switch 
          if(pinMLPmu1.GetNumPins() < 1 || pinMLPmu2.GetNumPins() < 1){
            std::cout << "Not enough PMU pins to perform this subtest, skipping " << currentEFsw << std::endl;
            continue;
          }

          if(fsIdx == 0){
            // 8. Close EF1_F and EF2_S.  PMU1 force and PMU2 sense.
            SD1DcvUtil::connectSwitchtoCalbus( iPinsPerSlotPmu1, EFSwitch1, FORCE, CONNECT);
            SD1DcvUtil::connectSwitchtoCalbus( iPinsPerSlotPmu2, EFSwitch2, SENSE, CONNECT);
          } else{
            // 15. Close EF1_S and EF2_F.  Switch roles between force and sense so that we can check the sense switches.
            SD1DcvUtil::connectSwitchtoCalbus( iPinsPerSlotPmu1, EFSwitch1, SENSE, CONNECT);
            SD1DcvUtil::connectSwitchtoCalbus( iPinsPerSlotPmu2, EFSwitch2, FORCE, CONNECT);
          }

          // 9. Connect PMU1 ch1 (to DUT).
          if(fsIdx == 0){
            VIDIAG.ConnectDCV (pinMLPmu1, VI_TO_DUT, VI_MODE_LOCAL);
          }

          // 10.  MI on PMU1 ch1 and MV on PMU2 ch1 and save as If1_2V_R100raw and Vs2_2V_R100raw,
          //   and calculate If1_2V_R100 and Vs2_2V_R100 by subtracting their references.  Also calculate
          //   Imf1_2V_R100 = Vs2_2V_R100/100.
          // 16.  MI on PMU1 ch1 and PMU2 ch1 and save as Is1_2V_R100raw and Vf2_2V_R100raw,
          //   and calculate Is1_2V_R100 and Vf2_2V_R100 by subtracting their references.  Also calculate
          //   Ims1_2V_R100 = Vf2_2V_R100/100

          FloatS1D If1_2V_RrawS1D(pinMLPmu1.GetNumPins(), 0.0);
          FloatS1D Vs2_2V_RrawS1D(pinMLPmu2.GetNumPins(), 0.0);
          FloatS1D simIf1_2V_RrawS1D(pinMLPmu1.GetNumPins(), 0.0);
          FloatS1D simVs2_2V_RrawS1D(pinMLPmu2.GetNumPins(), 0.0);

          // connect int-ES and int-EF to ES and EF
          writePeChDiag = PE_CH_DIAG_CON_PMU_INT_EF_WE | PE_CH_DIAG_CON_PMU_INT_EF;
          // Aux mon P and N to MIraw
          writePeChMonCtl = PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (0x3 << PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET) |
                            PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (0x3 << PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET);

          DCV_AdcMeasUtil->readADCCurrentMeasure(
            iPinsPerSlotPmu1, //pgid containing max 1 pin per ADC
            avgCount, //number of samples averaged
            If1_2V_RrawS1D, //returned ADC measurements
            simIf1_2V_RrawS1D,
            PpmuDcvUtil::IRANGE0_25mA,
            settlingDelay,
            writePeCenMonCtl,
            writePeChDiag,
            writePeChMonCtl,
            false);

          writePeChDiag = PE_CH_DIAG_CON_PMU_INT_EF_WE;
          // Aux mon P and N to int-ES and int-EF
          writePeChMonCtl = PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (0x6 << PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET) |
                            PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (0x6 << PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET);

          DCV_AdcMeasUtil->readADCVoltageMeasure(
            iPinsPerSlotPmu2, //pgid containing max 1 pin per ADC
            avgCount, //number of samples averaged
            Vs2_2V_RrawS1D, //returned ADC measurements
            simVs2_2V_RrawS1D,
            settlingDelay,
            true,
            writePeCenMonCtl,
            writePeChDiag,
            writePeChMonCtl,
            false);

          FloatS1D If1_2V_RS1D = If1_2V_RrawS1D - mapPMUx_IrefS1D[EFIdx];
          FloatS1D Vs2_2V_RS1D = Vs2_2V_RrawS1D - mapPMUx_VrefS1D[EFIdx2];
          FloatS1D Imf1_2V_RS1D = Vs2_2V_RS1D/refResistor;

          if (verbose & SUPPORT_INFO){
            If1_2V_RrawExpect = (forceVoltage/(refResistor+switchPathImp));
            If1_2V_RrawLoLimit = If1_2V_RrawExpect - (If1_2V_RrawExpect*percentLim + rawIrangeOffset);
            If1_2V_RrawHiLimit = If1_2V_RrawExpect + (If1_2V_RrawExpect*percentLim + rawIrangeOffset);
            testID = If1_2V_RrawDlogId + testIDoffset;
            std::stringstream If1_2V_RrawDlogMsg2;
            If1_2V_RrawDlogMsg2 << If1_2V_RrawDlogMsg.str() << currentEFsw;

            status &= SD1DcvUtil::datalogMeasurements(
              iPinsPerSlotPmu1,
              testID,
              If1_2V_RrawS1D,
              If1_2V_RrawExpect,
              If1_2V_RrawLoLimit,
              If1_2V_RrawHiLimit,
              DCV::DLOG_UNIT_AMP,
              If1_2V_RrawDlogMsg2,
              isSim);

            Vs2_2V_RrawExpect = (forceVoltage*refResistor/(refResistor+switchPathImp));
            Vs2_2V_RrawLoLimit = Vs2_2V_RrawExpect - rawVoltageLim;
            Vs2_2V_RrawHiLimit = Vs2_2V_RrawExpect + rawVoltageLim;
            testID = Vs2_2V_RrawDlogId + testIDoffset;
            std::stringstream Vs2_2V_RrawDlogMsg2;
            Vs2_2V_RrawDlogMsg2 << Vs2_2V_RrawDlogMsg.str() << currentEFsw;

            status &= SD1DcvUtil::datalogMeasurements(
              iPinsPerSlotPmu2,
              testID,
              Vs2_2V_RrawS1D,
              Vs2_2V_RrawExpect,
              Vs2_2V_RrawLoLimit,
              Vs2_2V_RrawHiLimit,
              DCV::DLOG_UNIT_VOLT,
              Vs2_2V_RrawDlogMsg2,
              isSim);
          }

          If1_2V_RExpect = (forceVoltage/(refResistor+switchPathImp));
          If1_2V_RLoLimit = If1_2V_RExpect - (If1_2V_RExpect*percentLim + IrangeOffset);
          If1_2V_RHiLimit = If1_2V_RExpect + (If1_2V_RExpect*percentLim + IrangeOffset);
          testID = If1_2V_RDlogId + testIDoffset;
          std::stringstream If1_2V_RDlogMsg2;
          If1_2V_RDlogMsg2 << If1_2V_RDlogMsg.str() << currentEFsw;

          status &= SD1DcvUtil::datalogMeasurements(
            iPinsPerSlotPmu1,
            testID,
            If1_2V_RS1D,
            If1_2V_RExpect,
            If1_2V_RLoLimit,
            If1_2V_RHiLimit,
            DCV::DLOG_UNIT_AMP,
            If1_2V_RDlogMsg2,
            isSim);

          Vs2_2V_RExpect = (forceVoltage*refResistor/(refResistor+switchPathImp));
          Vs2_2V_RLoLimit = Vs2_2V_RExpect - voltageLim;
          Vs2_2V_RHiLimit = Vs2_2V_RExpect + voltageLim;
          testID = Vs2_2V_RDlogId + testIDoffset;
          std::stringstream Vs2_2V_RDlogMsg2;
          Vs2_2V_RDlogMsg2 << Vs2_2V_RDlogMsg.str() << currentEFsw;

          status &= SD1DcvUtil::datalogMeasurements(
            iPinsPerSlotPmu2,
            testID,
            Vs2_2V_RS1D,
            Vs2_2V_RExpect,
            Vs2_2V_RLoLimit,
            Vs2_2V_RHiLimit,
            DCV::DLOG_UNIT_VOLT,
            Vs2_2V_RDlogMsg2,
            isSim);

          // 11. MV on PMU1 ch1 DUT/Int-ES, save as Vf1_2V_R100raw, can calculate
          //   Vf1_2V_R100 = Vf1_2V_R100raw - PMU1_0Vref and
          //   Rf1_2V_R100 = (Vf1_2V_R100-Vs2_2V_R100) / Imf1_2V_R100
          // 17. MV on PMU1 ch1 DUT/Int-ES, save as Vs1_2V_R100raw, can calculate
          //   Vs1_2V_R100 = Vs1_2V_R100raw - PMU1_0Vref and
          //   Rs1_2V_R100 = (Vf1_2V_R100-Vs2_2V_R100) / Ims1_2V_R100

          FloatS1D Vf1_2V_RrawS1D(pinMLPmu1.GetNumPins(), 0.0);
          FloatS1D simVf1_2V_RrawS1D(pinMLPmu1.GetNumPins(), 0.0);

          //Aux mon P and N to DUT and Int-ES
          writePeChMonCtl = PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (0x0 << PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET) |
                            PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (0x6 << PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET);

          DCV_AdcMeasUtil->readADCVoltageMeasure(
            iPinsPerSlotPmu1, //pgid containing max 1 pin per ADC
            avgCount, //number of samples averaged
            Vf1_2V_RrawS1D, //returned ADC measurements
            simVf1_2V_RrawS1D,
            settlingDelay,
            true,
            writePeCenMonCtl,
            writePeChDiag,
            writePeChMonCtl,
            false);

          FloatS1D Vf1_2V_RS1D = Vf1_2V_RrawS1D - mapPMUx_VrefS1D[EFIdx];
          FloatS1D Rf1_2V_RS1D = (Vf1_2V_RS1D-Vs2_2V_RS1D)/Imf1_2V_RS1D; // the denominator is the resistor value for this test

          if (verbose & SUPPORT_INFO){
            Vf1_2V_RrawExpect = forceVoltage;
            Vf1_2V_RrawLoLimit = Vf1_2V_RrawExpect - rawVoltageLim;
            Vf1_2V_RrawHiLimit = Vf1_2V_RrawExpect + rawVoltageLim;
            testID = Vf1_2V_RrawDlogId + testIDoffset;
            std::stringstream Vf1_2V_RrawDlogMsg2;
            Vf1_2V_RrawDlogMsg2 << Vf1_2V_RrawDlogMsg.str() << currentEFsw;

            status &= SD1DcvUtil::datalogMeasurements(
              iPinsPerSlotPmu1,
              testID,
              Vf1_2V_RrawS1D,
              Vf1_2V_RrawExpect,
              Vf1_2V_RrawLoLimit,
              Vf1_2V_RrawHiLimit,
              DCV::DLOG_UNIT_VOLT,
              Vf1_2V_RrawDlogMsg2,
              isSim);

            Vf1_2V_RExpect = forceVoltage;
            Vf1_2V_RLoLimit = Vf1_2V_RExpect - voltageLim;
            Vf1_2V_RHiLimit = Vf1_2V_RExpect + voltageLim;
            testID = Vf1_2V_RDlogId + testIDoffset;
            std::stringstream Vf1_2V_RDlogMsg2;
            Vf1_2V_RDlogMsg2 << Vf1_2V_RDlogMsg.str() << currentEFsw;

            status &= SD1DcvUtil::datalogMeasurements(
              iPinsPerSlotPmu1,
              testID,
              Vf1_2V_RS1D,
              Vf1_2V_RExpect,
              Vf1_2V_RLoLimit,
              Vf1_2V_RHiLimit,
              DCV::DLOG_UNIT_VOLT,
              Vf1_2V_RDlogMsg2,
              isSim);

            Rf1_2V_RExpect = switchPathImp;
            Rf1_2V_RLoLimit = Rf1_2V_RExpect - rswOffsetLim;
            Rf1_2V_RHiLimit = Rf1_2V_RExpect + rswOffsetLim;
            testID = Rf1_2V_RDlogId + testIDoffset;
            std::stringstream Rf1_2V_RDlogMsg2;
            Rf1_2V_RDlogMsg2 << Rf1_2V_RDlogMsg.str() << currentEFsw;

            status &= SD1DcvUtil::datalogMeasurements(
              iPinsPerSlotPmu1,
              testID,
              Rf1_2V_RS1D,
              Rf1_2V_RExpect,
              Rf1_2V_RLoLimit,
              Rf1_2V_RHiLimit,
              DCV::DLOG_UNIT_OHM,
              Rf1_2V_RDlogMsg2,
              isSim);
          }

          if(fsIdx == 0){
            // 12. Open EF1_F.
            SD1DcvUtil::connectSwitchtoCalbus( iPinsPerSlotPmu1, EFSwitch1, FORCE, DISCONNECT);
          } else{
            // 18. Open EF1_S.
            SD1DcvUtil::connectSwitchtoCalbus( iPinsPerSlotPmu1, EFSwitch1, SENSE, DISCONNECT);
          }

          // 13. MI at PMU1 ch1, save as Iopen_EF_F1raw and calculate Iopen_EF_F1= Iopen_ EF_F1raw-If1ref_25mA.
          // 19. MI at PMU1 ch1, save as Iopen_EF_S1raw and calculate Iopen_EF_S1= Iopen_ EF_S1raw-If1ref_25mA.

          FloatS1D Iopen1_EFrawS1D(pinMLPmu1.GetNumPins(), 0.0);
          FloatS1D simIopen1_EFrawS1D(pinMLPmu1.GetNumPins(), 0.0);

          // Aux mon P and N to MIraw
          writePeChMonCtl = PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (0x3 << PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET) |
                            PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (0x3 << PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET);

          DCV_AdcMeasUtil->readADCCurrentMeasure(
            iPinsPerSlotPmu1, //pgid containing max 1 pin per ADC
            avgCount, //number of samples averaged
            Iopen1_EFrawS1D, //returned ADC measurements
            simIopen1_EFrawS1D,
            PpmuDcvUtil::IRANGE0_25mA,
            settlingDelay,
            writePeCenMonCtl,
            writePeChDiag,
            writePeChMonCtl,
            false);

          FloatS1D Iopen1_EFS1D = Iopen1_EFrawS1D - mapPMUx_IrefOpenS1D[EFIdx];

          if (verbose & SUPPORT_INFO){ 
            Iopen1_EFrawExpect = 0.0;
            Iopen1_EFrawLoLimit = Iopen1_EFrawExpect - rawIrangeOffset;
            Iopen1_EFrawHiLimit = Iopen1_EFrawExpect + rawIrangeOffset;
            testID = Iopen1_EFrawDlogId + testIDoffset;
            std::stringstream Iopen1_EFrawDlogMsg2;
            Iopen1_EFrawDlogMsg2 << Iopen1_EFrawDlogMsg.str() << currentEFsw;

            status &= SD1DcvUtil::datalogMeasurements(
              iPinsPerSlotPmu1,
              testID,
              Iopen1_EFrawS1D,
              Iopen1_EFrawExpect,
              Iopen1_EFrawLoLimit,
              Iopen1_EFrawHiLimit,
              DCV::DLOG_UNIT_AMP,
              Iopen1_EFrawDlogMsg2,
              isSim);
          }

          Iopen1_EFExpect = 0.0;
          Iopen1_EFLoLimit = Iopen1_EFExpect - IrangeOffset;
          Iopen1_EFHiLimit = Iopen1_EFExpect + IrangeOffset;
          testID = Iopen1_EFDlogId + testIDoffset;
          std::stringstream Iopen1_EFDlogMsg2;
          Iopen1_EFDlogMsg2 << Iopen1_EFDlogMsg.str() << currentEFsw;

          status &= SD1DcvUtil::datalogMeasurements(
            iPinsPerSlotPmu1,
            testID,
            Iopen1_EFS1D,
            Iopen1_EFExpect,
            Iopen1_EFLoLimit,
            Iopen1_EFHiLimit,
            DCV::DLOG_UNIT_AMP,
            Iopen1_EFDlogMsg2,
            isSim);

          if(fsIdx == 0){
            // 14. Open EF1_F and EF2_S.
            SD1DcvUtil::connectSwitchtoCalbus( iPinsPerSlotPmu1, EFSwitch1, FORCE, DISCONNECT);
            SD1DcvUtil::connectSwitchtoCalbus( iPinsPerSlotPmu2, EFSwitch2, SENSE, DISCONNECT);
          } else{
            // 20. Open EF1_S and EF2_F, and disconnect PMU1 ch1.
            SD1DcvUtil::connectSwitchtoCalbus( iPinsPerSlotPmu1, EFSwitch1, SENSE, DISCONNECT);
            SD1DcvUtil::connectSwitchtoCalbus( iPinsPerSlotPmu2, EFSwitch2, FORCE, DISCONNECT);
          }
          // 21. Repeat steps 8 to 20 for EF2_F and EF2_S.
          // 22. Repeat steps 8 to 20 for EF3_F and EF3_S.
          // 23. Repeat steps 8 to 20 for EF4_F and EF4_S.
          // 24. Repeat steps 8 to 20 for EF5_F and EF5_S.
          // 25. Repeat steps 8 to 20 for EF6_F and EF6_S.
          // 26. Repeat steps 8 to 20 for EF7_F and EF7_S.
          // 27. Repeat steps 8 to 20 for EF8_F and EF8_S.
          // 28. Repeat steps 8 to 20 for EF9_F and EF9_S.
          // 29. Repeat steps 8 to 20 for EF10_F and EF10_S.
        }
      }
    } //for slotItr 
  } //for cageItr

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().disableLog();

  return status;
}

LTXC::DCVAPI::DiagStatus SD_EFSwitchTest::Execute(const utl_IPinML& iPins)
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

void SD_EFSwitchTest::TaskSetup(const utl_IPinML& iPins)
{
  PpmuDcvUtil::getInstance()->setDutsafe(iPins, false);

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    Core::HWContext::ResourcePusher pushit(hwc, *sItr);
    reg.setResource(hwc.getResource());

    reg.write(PE_CH_DIAG, PE_CH_DIAG_CON_PMU_INT_EF_WE | PE_CH_DIAG_CON_PMU_INT_ES_WE);
  }
}

void SD_EFSwitchTest::TaskCleanup(const utl_IPinML& iPins)
{
  SD1DcvUtil::safeDisconnect(iPins);
  SD1DcvUtil::connectSwitchtoCalbus( iPins, 0xFFFFFFFF, FORCE | SENSE, DISCONNECT); //disconnect all force/sense EF and Rref switches

  PpmuDcvUtil::getInstance()->setDutsafe(iPins, true);
}
