//*****************************************************************************
//
// Revision Information
//
// $Revision: 5 $
// $Date: 5/08/06 2:24p $
// $Author: Kanyi $
//
//*****************************************************************************
//
// $Workfile: CDriverLeakageDiag.cpp $
//
//_____________________________________________________________________________
//
// Copyright(c) Credence Systems Inc.2006
//
// Version:    1.0
//
// Date:       May, 18, 2006
//
// Author:        Kanyi
//
// Description:   This module contains functional verification of Driver Current
//                Leakage Test
//_____________________________________________________________________________
//
//
//
///////////////////////////////////////////////////////////////////////////////


#include <iostream>
#include <iomanip>
#include <string>
#include <cstring>
#include <stdlib.h>
#include <unistd.h>
//#include "cscmndef.h"
#include "CDCDriverLeakageTest.h"
#include "CDP96DiagUtil.h"
#include "UtilImpl.h"

///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>



using namespace std;
using namespace dpin96;
using namespace pate;

//#define  DRIVER_LEAKAGE_EXHAUSTIVE  1
#undef  DRIVER_LEAKAGE_EXHAUSTIVE

//##ModelId=4096C4190163
void CSCDCDriverLeakageTest::registerTest()
{
  //setup paramiters here
}





 //CONSTRUCTOR
CSCDCDriverLeakageTest::CSCDCDriverLeakageTest(unsigned int slot, CTaskBase *ptrDCInterface )
    : m_diagDisplayUtil ( 0 )
{
  string  str = " ";
  p_slot   = slot;
  m_DCInterface = ptrDCInterface;
//*
  p_MsgIf = CSCMessageDriverInterface::getInstance();
  m_boardOffset = p_MsgIf->getSlotConfig(p_slot).get_m_sequence();

  //load services level object*  (not used for ADC test
  p_srv = new CSCDPIN96CardImp( p_MsgIf->getInstInfoObj(p_slot), p_slot, str );
  if ( p_srv->getFeature()->getisGoodADC() == 0 ){
    m_DCInterface->m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(),  "\n Invalid Part Number or FPGA Revision\n");
  }
  m_diagDisplayUtil = new CSC::Diag::DiagDisplayUtil ( ptrDCInterface ) ;
}


//DESTRUCTOR
//##ModelId=4096C4190159
CSCDCDriverLeakageTest::~CSCDCDriverLeakageTest()
{

  if (p_srv){
  delete p_srv;
  p_srv = 0;
  }

  delete m_diagDisplayUtil;

}



////////////////////////////////////////////////////////////////////////////////
//
// CSCDCDriverLeakageTest::runTest2( )
//
// Description:   This Diag puts the Driver in HIZ state, forces a voltage with
//                the PPMU and measures the leakage current with the PPMU.
//                The Diag also disconnects the PPMU and measures the current
//                on the Monitor Bus.
//                The Test uses calibrated facors and assumes that the PPMU FV
//                and MI calibration and verify have passed
//
// Arguments:
//    INPUT:
//       lowLimit, highLimit - pass/fail limits, units = Amperes
//       runDifferential     - flag indicating whether to run the differential
//                             leakage test.
//
//    OUTPUT:
//
//
// Return Value;  void
//
// Comments:
//
////////////////////////////////////////////////////////////////////////////////


int CSCDCDriverLeakageTest::runTest2(double limit,
      const bool runDifferential)

{

  stringstream sout;
  //double   incSize;
  int      result = CSC::Diag::keCalDiagPass;
  teTaskResult  brdResult = keTR_PASSED; //set for initial PASS
  //int      hdrflag = 0;
  double   measValue = 0;
  double   expectData = 0;
//  double   highGB    = DP96_GUARD_BAND_HIGH;
//  double   lowGB     = DP96_GUARD_BAND_LOW;
  double guardBandHigh = 100.0;
  double guardBandLow  = 100.0;
  double   rngError[8] = { DP96_PMU_I_LIMIT_RNG0_ACC,     //GAIN
                           DP96_PMU_I_LIMIT_RNG1_ACC,
                           DP96_PMU_I_LIMIT_RNG2_ACC,
                           DP96_PMU_I_LIMIT_RNG3_ACC,
                           DP96_PMU_I_LIMIT_RNG4_ACC,
                           DP96_PMU_I_LIMIT_RNG5_ACC,
                           DP96_PMU_I_LIMIT_RNG6_ACC,
                           DP96_PMU_I_LIMIT_RNG7_ACC };

  enum teTestType {
     keFirstTest,  // don't move this -- it's needed for loop indexing

     keLeakTest5V = keFirstTest,
     keLeakTest0V,
     keLeakTestneg1V,
     keLeakTestDifferential,
     keLeakTestPmuDis,

     keLastTest = keLeakTestPmuDis,  // don't move -- needed for loop indexing
  };

  CSC::Diag::teUseCalValues      calValues;
  string   regName;
  STI_UNITS iunit = U_A;
  string   brdtype;
  string   btype;
  string   testLevel;
  string   brdType;
  char     slot[5];
  int      fVRngArr[2] = { PATE_FV_VR1, PATE_FV_VR2 };
  double   pmuVRngArr[2] = { 8.0, 16.0 };
  int      forceVoltage = 7;
#if defined(DRIVER_LEAKAGE_EXHAUSTIVE)
  double   voltage[] = {-1.0, 0, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0};
  string   VRngDisp[] = { "-1V", "0V", "1V", "2V", "3V", "4V", "5V", "6V", "7V" };
#else
  string   VRngDisp[] = { "+5V", " 0V", "-1V" };  //mk
#endif
  double   vval = 0;
  double   measIValue;
  double   iRngArr[8][2] = { { 2.0e-6,   -2.0e-6 },      //IR0 min-max
                             {   8.0e-6,   -8.0e-6 },      //IR1 min-max
                             {  32.0e-6,  -32.0e-6 },      //IR2 min-max
                             { 128.0e-6, -128.0e-6 },      //IR3 min-max
                             { 512.0e-6, -512.0e-6 },      //IR4 min-max
                             {   2.0e-3,   -2.0e-3 },      //IR5 min-max
                             {   8.0e-3,   -8.0e-3 },      //IR6 min-max
                             {  32.0e-3,  -32.0e-3 } };    //IR7 min-max
  string   buf1;
  char     buf2[20];
  string   buf3;
  int tstcnt = 0;
  float  imeas5V[DP96_MAX_PINS], imeas0V[DP96_MAX_PINS]/*, imeasneg1V[DP96_MAX_PINS]*/;

  int id_gap, id_inc;

  // initalize imeas0V
  for(int i = 0 ; i < DP96_MAX_PINS ; ++i)
	  imeas0V[i] = 0.0;  
  
  testLevel = "Standard";
  if(testLevel == "Quick"){
    //incSize = 6.0;
	id_gap = 20;
  }

  if(testLevel == "Standard"){
    //incSize = 1.0;
	id_gap = 10;
  }

  if(testLevel == "Exhaustive"){
    //incSize = .100;
	id_gap = 1;
  }

  brdResult = keTR_PASSED; //reset status flag
  //hdrflag = 0;  // reset header flag

  //*** reset HARDWARE
  CSCDP96DiagUtil::dp96DiagReset( IC_RST_GLB, p_srv );

  p_srv->init( m_boardOffset );
  p_srv->setDriveModeHiZ( dpin96::SIG_SysAll );

  //USE CALIBRATED VALUES
  calValues = CSC::Diag::keUseCalYes;
  btype = "      ";
  /*
  sout<<endl<<" ==Driver Current Leakage Diag"<<endl;
  sprintf(slot,   "s%-3lu", CSCDCDriverLeakageTest::p_slot);
  brdType = btype + slot;   //build name
  sout<<"     Testing "<<btype<<" in slot "<<slot<<"..."<<endl;
  m_DCInterface->LogMessage(1,sout);
 */
  if( getenv("VERBOSE") != 0){
    sout<<endl<<" +++ The Driver Current Leakage diag sets up the driver to force 5V then measures"<<endl
    <<" +++ the voltage (per channel) at the PMU bus with the ADC."<<endl
    <<" +++ The driver is then DISABLED and the output is verified to be 0V."<<endl
    <<" "<<endl<<endl;
    m_DCInterface->LogMessage(1,sout);
    }

  for(tstcnt = keFirstTest; tstcnt <= keLastTest; tstcnt++)
  {

    if ((tstcnt == keLeakTestPmuDis)) {
       // skip this test
       continue;
    }
    if ((tstcnt == keLeakTestDifferential) && (runDifferential == false)) {
       // skip this test
       continue;
    }
	string buff;
    switch (tstcnt) {
    case keLeakTest5V:
       buff = " Driver Leakage Test with PPMU FV=5.0";
       break;
    case keLeakTest0V:
		buff = " Driver Leakage Test with PPMU FV=0.0";
       break;
    case keLeakTestneg1V:
		buff = " Driver Leakage Test with PPMU FV=-1.0";
       break;
    case keLeakTestDifferential:
		buff = " Driver Differential Leakage Test";
       break;
    case keLeakTestPmuDis:
		buff = " Driver Leakage Test with PPMU Disabled";
       break;
    default:
		buff = "*** Unknown Test Attempted!! ***";
       break;
    }
   // m_DCInterface->LogMessage(1,sout);

    //close ADC input to calF
    CSCDP96DiagUtil::dp96SetAdcMuxSelect( CAL_FH_TO_ADCIN, p_srv);//connect ADC to cal bus


    p_srv->loadPateDataByBrdAll( A_PE_PPMU_CFG,
                                 PATE_PPMU_FORCE_VOLTAGE |
                                 PATE_PPMU_MEAS_CURRENT  |
                                 PATE_PPMU_CLAMP_DISABLE |
                                 PATE_PPMU_DISABLE       |
                                 PATE_LOOP_SENSE );

    //0xC000188 - wrt 0x80 select DAC inputs ALL PINS
    p_srv->loadPateDataByBrdAll( A_PE_PPMU_EXT_F_S, PPMU_SEL_EXT_DAC );
    CSCUtilImpl::DMD_wait(10.0E-06);

    // Condition all 'other' channels to be in the correct state:
    // driver enabled, driving 0V (if the channel under test is driving 5V).
    for( csc::UINT32 testPin =0; testPin < DP96_MAX_PINS; testPin++)
    //for( csc::UINT32 testPin =0; testPin < 5; testPin++)
    {
       // enable driver
       p_srv->loadPateDataByPin(testPin, A_PE_CPU_FORCE, PATE_CPU_EN_0_ENABLE);

       // Set driver Voltage to be the _opposite_ of the voltage on the channel
       // under test.
       switch (tstcnt) {
       case keLeakTest5V:
       case keLeakTestneg1V:
          vval =  0.0;
          break;
       case keLeakTest0V:
          vval =  5.0;
          break;
       case keLeakTestPmuDis:
       case keLeakTestDifferential:
          vval =  0.0;   // don't care
          break;
       default:
          sout<<endl<<"*** Unknown Test Attempted!! ***"<<endl;
          break;
       }
       csc::UINT32 pinGroup = testPin + (m_boardOffset * 96);
       CSCDP96DiagUtil::dp96SetDAC( 0,   // select level VIH
                                   pinGroup,
                                   vval,
                                   pmuVRngArr[0],//use lower V range
                                   p_srv );
       CSCDP96DiagUtil::dp96SetDAC( 1,   // select level VIL
                                   pinGroup,
                                   vval,
                                   pmuVRngArr[0],//use lower V range
                                   p_srv );
    }

    for( csc::UINT32 testPin =0; testPin < DP96_MAX_PINS; testPin++)
    //for( csc::UINT32 testPin =0; testPin < 5; testPin++)
    {
      csc::UINT32 pinGroup = testPin + (m_boardOffset * 96);

      //setup all CPU mode stuff
      CSCDP96DiagUtil::connectDrvToBusCpuMode( testPin, p_srv );

      //turn driver off--tristate
      p_srv->loadPateDataByPin( testPin, A_PE_CPU_FORCE, PATE_CPU_EN_0_DISABLE );
      CSCUtilImpl::DMD_wait(10.0E-06);

      // close PMU cal bus/monitor relays- each relay connects 16 channels
      CSCDP96DiagUtil::dp96ClosePMUGroupRelay( testPin, p_srv );

      //0xC000108 - 0x1C4 - CLOSE SV relay
      CSCDP96DiagUtil::dp96CloseCpuSvRelay( testPin,  p_srv );

      //0xC000184 - set current range (2uA)
      p_srv->loadPateDataByPin( testPin,A_PE_PPMU_IR, 0x101 );

#if defined(DRIVER_LEAKAGE_EXHAUSTIVE)
      const unsigned numSteps = (sizeof(voltage) / sizeof(voltage[0]));
      for (unsigned vv=0; vv < numSteps; vv++)  {
      vval =  voltage[vv];
	  id_inc =  vv +  tstcnt * numSteps ;

#else
      switch (tstcnt) {
      case keLeakTest5V:
          vval =  5.0;
          break;
      case keLeakTest0V:
          vval =  0.0;
          break;
      case keLeakTestneg1V:
          vval =  -1.0;
          break;
      case keLeakTestPmuDis:
          vval =  0.0;   // don't care
          break;
      default:
          sout<<endl<<"*** Unknown Test Attempted!! ***"<<endl;
          break;
      }
	  id_inc = tstcnt;
#endif

      //connect pin(x) to monitor bus to remove leave for diagnostics
      CSCDP96DiagUtil::connectMeasVtoMonitor( testPin, p_srv );
      CSCUtilImpl::DMD_wait(10.0E-06);

      //this is for mv only to remove with debug
      CSCDP96DiagUtil::dp96PPmuSetExtForce( testPin, PPMU_EN_EXT_FORCE_ENABLE, p_srv );

      //set PPMU FV range
      p_srv->loadPateDataByPin( testPin, A_PE_PPMU_VR, fVRngArr[0] );//use lower range

      //0xC000180 Enable PMU
      if(tstcnt == keLeakTestPmuDis) {
        p_srv->loadPateDataByPin(testPin, A_PE_PPMU_CFG, PATE_PPMU_DISABLE );
      }
      else  {//for ppmu enable
        p_srv->loadPateDataByPin(testPin, A_PE_PPMU_CFG, PATE_PPMU_ENABLE );
      }
      CSCUtilImpl::DMD_wait(10.0E-06);

      //set PMU Voltage
      CSCDP96DiagUtil::dp96SetDAC( forceVoltage,
                                   pinGroup,
                                   vval,
                                   pmuVRngArr[0],//use lower V range
                                   p_srv );

      // Due to the performance of PC, the time delay is needed for Phoenix system.
      CSCUtilImpl::DMD_wait(400.0E-06);
	  // For first channel, it requires longer time delay to let voltage to settle down
      if (testPin == 0)
      {
          CSCUtilImpl::DMD_wait(2000.0E-06);
      }

      // MEASURE CURRENT
      expectData = 0;
      p_srv->loadPateDataByPin( testPin, A_PE_PPMU_CFG,PATE_PPMU_MEAS_CURRENT );

      //connect cal bus to ADC
      CSCDP96DiagUtil::dp96SetAdcMuxSelect( DP96_MONITOR, p_srv );
      CSCDP96DiagUtil::dp96PPmuSetExtForce( testPin, PPMU_EN_EXT_FORCE_DISABLE, p_srv );

      switch (tstcnt) {
      case keLeakTestDifferential:
          break;
      default:
          CSCUtilImpl::DMD_wait(150.0E-6);
          measValue = p_srv->cd_adcMeasVolt(5 /* # samples */);
          break;
      }

      //calculate actual current value from voltage/range +/-1v FS (2x)
      measIValue =   measValue * ( iRngArr[0][0]);//using 2uA range

      // Apply cal correction for measure current.    BJW, 2006-JUL-10
      // Do so only if the pass/fail limits are < 80nA, so the diag can also
      // be used on an uncalibrated board.
      if (limit < 80.0E-09) {
         double Vmid = 0.0;
         CSCSDPIN96Nvm  *nvm = p_srv->getNvm();
         double imeas_cal = ( (measIValue) *
            (nvm->getPpmuMIGainCor(testPin, IRangeSelect_IR0)) +
             nvm->getPpmuMIOffsetCor(testPin, IRangeSelect_IR0) + Vmid);
         measIValue = imeas_cal;
      }

      // Do the computations for the differential leakage test here.  During
      // the 5V and 0V tests, record the measured current value.  During the
      // differential test, compute (and display) the difference.
      switch (tstcnt) {
      case keLeakTest5V:
          imeas5V[testPin] = measIValue;
          break;
      case keLeakTest0V:
          imeas0V[testPin] = measIValue;
          break;
      case keLeakTestneg1V:
          //imeasneg1V[testPin] = measIValue;
          break;
      case keLeakTestPmuDis:
          break;
      case keLeakTestDifferential:
          measIValue = imeas5V[testPin] - imeas0V[testPin];
          break;
      default:
          sout<<endl<<"*** Unknown Test Attempted!! ***"<<endl;
          break;
      }

      /*if ( testPin < 10 ){
	 buf1 =  brdType + " 0";
	 sprintf(buf2, "%-2lu", testPin );
      }else{
         buf1 =  brdType + " ";
	 sprintf(buf2, "%-2lu ", testPin );
      }
      //buf3 = buf1 + buf2;
	  buf3 = "";
      */
	  int i = 0;
      if(tstcnt == keLeakTestPmuDis) {
        regName = "DIS    ";
      }
      else
      {

#if defined(DRIVER_LEAKAGE_EXHAUSTIVE)
        regName = "MI@ " + buff;
#else
      switch (tstcnt) {
      case keLeakTest5V:
      case keLeakTest0V:
      case keLeakTestneg1V:
          regName = "MI@ " + buff;
		  i = 100;
          break;
      case keLeakTestPmuDis:
          regName = "DIS    " + buff;
		  i = 200;
          break;
      case keLeakTestDifferential:
		  i = 300;
          regName = "DIFF   " + buff;
          measIValue = imeas5V[testPin] - imeas0V[testPin];
          // Fail limit for differential leak test = 30 nA.
          limit = 30.0E-09;
          break;
      default:
          sout<<endl<<"*** Unknown Test Attempted!! ***"<<endl;
          break;
      }
#endif
      }

      result = m_diagDisplayUtil->compareIData2( id_gap * id_inc + i,
						 DiagSupportLib::GetSlotNumber(),
						 testPin,
						 regName,
						 iunit,
						 expectData,
						 measIValue,
						 guardBandHigh,
						 guardBandLow,
						 limit,
						 rngError[0],//using 2uA range
						 calValues );

/*      ret = m_DCInterface->ReportMsrmntResult((CSC::Diag::keCalDiagPass == result)
					      ? keTR_PASSED : keTR_FAILED);
      if (ret == keCMD_REPEAT_MEASUREMENT) {
        // Repeat last measurement ("Repeat" on "Pause on pass/fail"
	// or "Loop on pass/fail")
        testPin--;
        m_DCInterface->Trace("Repeating the measurement\n", keDCTRACE_TERSE);
        continue;
      }
      else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
        string str = m_DCInterface->GetName();
        str += " Interrupted by User\n";
        m_DCInterface->Trace( str.c_str(), keDCTRACE_ALL);

        // Put the tester in a safe state and...
        p_srv->loadPateDataByPin( testPin, A_PE_CPU_FORCE, PATE_CPU_EN_0_DISABLE );
        CSCDP96DiagUtil::disableMonitorAllChan( p_srv );
        p_srv->loadPateDataByPin( testPin, A_PE_PPMU_EXT_F_S,
                                 (PPMU_EN_EXT_FORCE_DISABLE | PPMU_EN_EXT_SENSE_DISABLE));
        CSCDP96DiagUtil::dp96DiagReset( IC_RST_GLB, p_srv );
        m_diagDisplayUtil->printDiagSummery2( brdResult, brdType );
        return keTR_ABORTED;
      }
*/
		bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
		if (reset_pushed)
		{
			string str ( DiagSupportLib::GetExternalName() );   // base class member func
			str += " Interrupted by User\n";
			m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());

        return keTR_ABORTED;
      }
      //update fail info
      if(CSC::Diag::keCalDiagFail == result){
        brdResult = keTR_FAILED;
      }

      // Re-enable the driver
      p_srv->loadPateDataByPin(testPin, A_PE_CPU_FORCE, PATE_CPU_EN_0_ENABLE);

      //Disable PPMU
      p_srv->loadPateDataByPin( testPin, A_PE_PPMU_CFG, PATE_PPMU_DISABLE );

      //DISABLE MONITOR
      p_srv->loadPateDataByPin( testPin, A_PE_CENT_MNTR, PATE_MONITOR_OE_DISABLE );
      CSCDP96DiagUtil::dp96PPmuSetExtForce( testPin, PPMU_EN_EXT_FORCE_DISABLE, p_srv );
#if defined(DRIVER_LEAKAGE_EXHAUSTIVE)
    }  // for (vv)
#endif
    }//testPin

    p_srv->loadPateDataByBrdAll( A_PE_CPU_FORCE,
                                 PATE_CPU_EN_0_DISABLE  );
    //DISABLE PMU
    p_srv->loadPateDataByBrdAll( A_PE_PPMU_CFG, PATE_PPMU_DISABLE );
    //DISABLE MONITOR
    p_srv->loadPateDataByBrdAll( A_PE_CENT_MNTR, PATE_MONITOR_OE_DISABLE );
  }

  CSCDP96DiagUtil::dp96DiagReset( IC_RST_GLB, p_srv );
  //m_diagDisplayUtil->printDiagSummery2( brdResult, brdType );

  return(brdResult);
}//CDCDriverLeakageTest



