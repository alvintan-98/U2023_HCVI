//*****************************************************************************
//
// Revision Information
//
// $Revision: 3 $
// $Date: 3/28/04 4:33p $
// $Author: Kladwig $
//
//*****************************************************************************
//
// $Workfile: CPmuClampDiag.cpp $
//
//_____________________________________________________________________________
//
// Copyright(c) Credence Systems Inc. , 2004
//
// Version:    1.0
//
// Date:       Mar, 19, 2004
//
// Author:        KLadwig
//
// Description:   This module contains the basic Planet ATE PMU functional
//                clamp diags.
//
//
//_____________________________________________________________________________
//
//

#include <iostream>
#include <cstring>
#include <stdlib.h>
#include <iomanip>
#include <string>
#include <unistd.h>
#include "CPmuClampDiag.h"

#include "CDCCalCommon.h"
#include "CDP96DiagUtil.h"
#include "CDiagUtil2.h"

#include "PhxUtils.h"

///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>



using namespace std;
using namespace dpin96;
using namespace CSC::DMD;

const unsigned int NUM_SAMPLES = 10;


//##ModelId=40BE65880259
void CSCPmuClampDiag::registerTest()
{
}


 //CONSTRUCTOR
CSCPmuClampDiag::CSCPmuClampDiag(unsigned int slot, CTaskBase *DCInterface )
    : m_diagDisplayUtil ( 0 )
{
   string str = " ";
   p_slot   = slot;
   m_DCInterface = DCInterface;
   //*
   p_MsgIf = CSCMessageDriverInterface::getInstance();
   m_boardOffset = p_MsgIf->getSlotConfig(p_slot).get_m_sequence();


   //load services level object*  (not used for ADC test
   p_srv = new CSCDPIN96CardImp ( p_MsgIf->getInstInfoObj(p_slot), p_slot, str );
   if ( p_srv->getFeature()->getisGoodADC() == 0 ){
       m_DCInterface->m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(),  "\n Invalid Part Number or FPGA Revision\n");
   }
   p_srv->cd_setAdcParams(10,  // # samples
        20,        // inter-sample delay (usec)
        20);       // pre-sampling delay (usec)

   m_diagDisplayUtil = new CSC::Diag::DiagDisplayUtil ( DCInterface );
}


//DESTRUCTOR

//##ModelId=40BE6588024F
CSCPmuClampDiag::~CSCPmuClampDiag()
{


   if (p_srv){
      delete p_srv;
      p_srv = 0;
   }

   delete m_diagDisplayUtil;
}


////////////////////////////////////////////////////////////////////////////////
//
// CSCPmuClampDiag::runTest()
//
// Description: This diaglet will verify the functionality of the PMU Clamps
//
//
//
// Arguments:
//    INPUT:
//
//    OUTPUT:
//
//
// Return Value;
//
// Comments:
//
////////////////////////////////////////////////////////////////////////////////


//##ModelId=40BE6588025B
int CSCPmuClampDiag::runTest()
{
  csc::UINT32 num_ch = DP96_MAX_PINS;
  //check channels
  if (  m_DCInterface->GetLastSelectedChannelID()>= static_cast<int>(num_ch))
  {
    char szRange[32]= {0};
    sprintf(szRange, "[0..%u] \n",static_cast<unsigned int>(num_ch)-1);
    string msg("Selected channels are out of instrument channels range ");
    msg+=szRange;

    m_DCInterface->m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(),  msg.c_str());
    return keTR_FAILED;
  }

   int      result = CSC::DMD::PASS; //set for initial PASS
   teTaskResult  brdResult = keTR_PASSED; //set for initial PASS
   bool     continue_flag = true; // flag to stop test
   double   incSize;
   double   measValue   = 0;
   double   firstVoltage = 0;
   double   lastVoltage  = 0;
   double   expectData;
   double   voltage;
   double   otherVoltage;
//   double   highGB    = DP96_GUARD_BAND_HIGH; //tempory!!!!!!!!!!!!!!!!!!!!!!!
//   double   lowGB     = DP96_GUARD_BAND_LOW;
   double   offsetAdj = DP96_PMU_V_LIMIT_RNG1_OFFSET;   //this just supported for range 1 - 8V
   double   rngError  = DP96_PMU_V_LIMIT_RNG1_ACC;
   //int      fail_cntr   = 0;
   int      forceCurrent = 8;
   string   regName = "";
   STI_UNITS unit = U_V;
   string   buf1;
   char     buf2[20];
   string   buf3 = "";
   string   brdType = "";
   string   btype = "";
   string   testLevel;
   char     slot[5];
   //double   pmuVRngArr[2] = { 8.0, 16.0 };

   int whichClamp;  //=ClampHi
   int otherClamp;
  double    pmuVRng1 = 8.0;
  double guardBandHigh = 100.0;
  double guardBandLow  = 100.0;

  const int id_gap = 10;
   //double    pmuVRng2 = 16.0;
#if 0
                                 // MAX pos I      MAX neg I
   double   iRngArr[8][2] =    { {   2.0e-6,   -2.0e-6 },      //IR0 min-max
                                 {   8.0e-6,   -8.0e-6 },      //IR1 min-max
                                 {  32.0e-6,  -32.0e-6 },      //IR2 min-max
                                 { 128.0e-6, -128.0e-6 },      //IR3 min-max
                                 { 512.0e-6, -512.0e-6 },      //IR4 min-max
                                 {   2.0e-3,   -2.0e-3 },      //IR5 min-max
                                 {   8.0e-3,   -8.0e-3 },      //IR6 min-max
                                 {  32.0e-3,  -32.0e-3 } };    //IR7 min-max
#endif

                                 //Create multiplication factor for range scaleing
                                 //to convert ADC voltage measuement to current
   CSC::Diag::teUseCalValues      calValues;
#if 0
   double   iRngFactor[8] =    {   1.0e-6,     //IR0
                                   4.0e-6,     //IR1
                                  16.0e-6,     //IR2
                                  64.0e-6,     //IR3
                                 256.0e-6,     //IR4
                                   1.0e-3,     //IR5
                                   4.0e-3,     //IR6
                                  16.0e-3 };   //IR7
#endif
   double   maxPosRail    = 6.5;
   double   minRail       = -1.5;
   double   vRngArr[2][2] =    {{  3.5, -1.0 },      //VR1 min-max
                             {  13.0, -2.0 } };    //VR2 min-max, can't check to 14v
   //csc:: UINT32 grpNumber = 0;
   CSCDPIN96PlanetATE  diagPate;

   /***/

   //setup broadcast items

   //**** set test detail here -STANDARD,EXHAUSTIVE,QUICK *******/
 // testLevel =  getStringVaue("TestLevel");
//   testLevel = "Quick";
//   testLevel = "Standard";
   testLevel = "Quick";


   if(testLevel == "Quick"){
      incSize = 4.5;
   }

   if(testLevel == "Standard"){
      incSize = 1.0;
   }

   if(testLevel == "Exhaustive"){
      incSize = 0.100;
   }


//ALL cards  must  DISABLE START


   //*** RESET HARDWARE
   CSCDP96DiagUtil::dp96DiagReset( IC_RST_GLB, p_srv );
   p_srv->init( m_boardOffset );
   p_srv->setDriveModeHiZ( dpin96::SIG_SysAll );

   //preset Pin Group for walk one pattern ( walk 1 pin per group across 128 chan/group)

   ////////////////////////////////////////////////////////////////////////////////////////
   ////// Determine if CalDiag or NO_CalDiag  should be run
   ////// The default is to run-with-cal values  (gaurdband = 100%)
   ///////////////////////////////////////////////////////////////////////////////////////


   CSCDiagUtil2 util;
   calValues = util.checkCalValues(m_DCInterface, p_srv);

#if 0
   /// Check diag controller if "RUN_NO_CAL VALUES" is set in controller
   //  chk_run_no_cal();

   // get bool to se if cal values are loarded


   if( p_srv->getNvm()->isDefaultValues()==TRUE){ //NOT-calibrated
   //if( 0){ } //NOT-calibrated
      cout<<" ** This board is not DC calibrated. ** "<<endl
          <<" ****** Using DEFAULT NO-Cal Values. ***** "<<endl
          <<" ****** Using Expanded NO-Cal Limits.***** "<<endl;

   }else if(0/*chk_run_no_cal()*/){ //if controler forces NO_CAL

             //this will be added after diag controller is working
      //load default cal values
      cout<<" ****** Using DEFAULT NO-Cal Values. *****"<<endl
          <<" ****** Using Expanded NO-Cal Limits.***** "<<endl;
      p_srv->getNvm()->setDefaults();
      p_srv->loadCalDataToHW();  //update HW

   }else{
      calValues = 1; //set flag for future monitor
      cout<<" Using DC Calibrated Values. "<<endl;

   }
#endif

   /*if( getenv("VERBOSE") != 0){  // USE VERBOSE SETTING WITH THE CONTROLLER
      cout<<endl<<" +++ The PMU is set to force +10ma (ClHi), or -10ma (ClLo) of current to an open load"<<endl
          <<" +++ This will cause the PMU voltage to go to the pos (or neg) voltage rail."<<endl
          <<" +++ Clamp voltages are set, then measured with the ADC via monitor bus."<<endl
          <<" "<<endl<<endl;
   }*/

   //cout<<endl<<" ==PMU Clamp Diag"<<endl;
   //build board information
   //if( boardInfoIndex->m_brdType == CSCBoardInfo::sdcBoardType)
   //btype = "      ";//always SDC here anyway
   sprintf(slot,   "s%-3u", CSCPmuClampDiag::p_slot);//32_to_64_porting
   //brdType = btype + slot;   //build name
   //cout<<"     Testing "<<btype<<" in slot "<<slot<<"..."<<endl;


   //0x180 pmu config
   p_srv->loadPateDataByBrdAll( A_PE_PPMU_CFG,
                                PATE_PPMU_FORCE_CURRENT |   //0x3
                                PATE_PPMU_MEAS_VOLTAGE  |   //0x
                                PATE_PPMU_CLAMP_DISABLE |   //0x800
                                PATE_PPMU_ENABLE        |   //0x2000
                                PATE_LOOP_SENSE );          //0x30


   //0xC000188 - wrt 0x80 select DAC inputs ALL PINS
   p_srv->loadPateDataByBrdAll( A_PE_PPMU_EXT_F_S,PPMU_SEL_EXT_DAC );

   //connect a load
   CSCDP96DiagUtil::dp96ConnectLoadResToCalBus(
      (CAL_BUS_S_TO_1MEG | CAL_BUS_F_TO_1MEG), p_srv );

   //for pin# loop
   continue_flag = true;//reset flag
   //fail_cntr = 0;       //reset


   //p_src->connectADC(pin) to monitor;
   CSCDP96DiagUtil::dp96SetAdcMuxSelect( DP96_MONITOR, p_srv );

   //for( csc::UINT32 testPin = 0; testPin < DP96_MAX_PINS && continue_flag ;testPin++){
//   int selChnls = m_DCInterface->GetNumberOfSelectedChannels();
//   int ch;
   //bool ch_pass;

   int iPinCounter = -1;

   //m_DCInterface->SetProgressText("Procesing channels:");
   //m_DCInterface->SetProgressState(0.0);

//   FOR_EACH_SEL_CH{
   BEGIN_FOR_EACH_DPIN96_CHAN
   {
      iPinCounter++;

     if(!continue_flag)
       break;

     //ch_pass = true;
     csc::UINT32 testPin = CURRENT_DPIN96_CHAN; //ch;

     csc::UINT32 pinGroup = testPin + (m_boardOffset * 96);
     //0x188 - connect pin(x) to external force (relay) bus ->(grpNum)
      CSCDP96DiagUtil::dp96PPmuSetExtForce( testPin, PPMU_EN_EXT_FORCE_ENABLE, p_srv ); ///////DEBUG ONLY!!!!
      p_srv->loadPateDataByPin( testPin, A_PE_PPMU_CFG, PATE_PPMU_ENABLE );
      //grpNumber = testPin + 1 << 16;
      continue_flag = true;//reset flag

      // close PMU cal bus/monitor relays- each relay connects 24 channels
      CSCDP96DiagUtil::dp96ClosePMUGroupRelay( testPin, p_srv );

      //0x108 - 0x1C4 - CLOSE SV relay
      CSCDP96DiagUtil::dp96CloseCpuSvRelay( testPin,  p_srv );

      CSCDP96DiagUtil::connectMeasVtoMonitor( testPin, p_srv );

      // Disable the driver   BJW, 2006-JUN-21
      p_srv->loadPateDataByPin( testPin, A_PE_DRV_CNTL, PATE_DR_MODE_0_0);
      p_srv->loadPateDataByPin( testPin, A_PE_CPU_FORCE, PATE_CPU_EN_0_DISABLE);

      if ( testPin < 10 ){
	 buf1 =  brdType + "0";
	 sprintf(buf2, "%-3u", testPin );//32_to_64_porting
      }else{
         buf1 =  brdType;
	 sprintf(buf2, "%-3u ", testPin );//32_to_64_porting
      }

      firstVoltage = vRngArr[0][0];    //3.5v
      lastVoltage = vRngArr[0][1];     //-1.0v
 //     firstVoltage = vRngArr[1][0];    //13.0v
//      lastVoltage = vRngArr[1][1];     //-2.0v
//
      int id_index = 0;
      for( int clmpType = 0; clmpType<2; clmpType++){
         if( clmpType == 0){
           whichClamp = CLAMPHI;
           otherClamp = CLAMPLO;
           otherVoltage = -1.0;
           //regName = buf1 + buf2 + " VClHi ";
		   regName = " VClHi ";
                      //FORCE PMU positive Current
           CSCDP96DiagUtil::dp96SetDAC( forceCurrent,
                                        pinGroup,
                                        10e-3,   //force 10ma
                                        32e-3, //32ma range
                                        p_srv );

         }else{
           whichClamp = CLAMPLO;
           otherClamp = CLAMPHI;
           otherVoltage = 6.5;
           //regName = buf1 + buf2 + " VClLo ";
		   regName = " VClLo ";

           //FORCE PMU negative Current
           CSCDP96DiagUtil::dp96SetDAC( forceCurrent,
                                        pinGroup,
                                        -(10e-3),   //force 10ma
                                        32e-3, //32ma range
                                        p_srv );

         }

         //set both clamps out of the way of each other
         CSCDP96DiagUtil::dp96SetDAC( CLAMPHI,
                                         pinGroup,
                                         maxPosRail, //set out of way
                                         pmuVRng1,
                                         p_srv );

         CSCDP96DiagUtil::dp96SetDAC( CLAMPLO,
                                         pinGroup,
                                         minRail, //set out of way
                                         pmuVRng1,
                                         p_srv );

         p_srv->loadPateDataByPin( testPin, A_PE_PPMU_CFG, PATE_PPMU_CLAMP_ENABLE );

         //**VOLTAGE FORCE********************************

/*         if(clmpType==1){
            firstVoltage = 2;
         }
*/
         //for clamp voltage loop
//         for( voltage = firstVoltage; voltage >= 0 && continue_flag;
//                                                            voltage-=incSize){ }

            for( voltage = firstVoltage; voltage >= lastVoltage && continue_flag;
                                                               voltage-=incSize){



            expectData = voltage;

            //set Clamp voltage (fixed)
            CSCDP96DiagUtil::dp96SetDAC( whichClamp,
                                            pinGroup,
                                            voltage,
                                            pmuVRng1,
                                            p_srv );
            CSCDP96DiagUtil::dp96SetDAC( otherClamp,
                                            pinGroup,
                                            otherVoltage,
                                            pmuVRng1,
                                            p_srv );



   //          CSCDP96DiagUtil::dp96GetRngAccuracy( iRange, rngError, offsetAdj );

#if 0
            p_srv->startADCConversion();
	    PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 20.0E-06);

            //returns a voltage value
            p_srv->getADCMeasResult( measValue );
#else
            // need settling delay to fix the intermittent failure on PMU Clamp Chk.
	    PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 200.0E-06);
            measValue = p_srv->cd_adcMeasVolt(NUM_SAMPLES);
#endif


           int testID = id_gap * id_index++;
           if (calValues != CSC::Diag::keUseCalYes){
               testID += 1;
           }
           //*** compare result/Display
           result = m_diagDisplayUtil->compareDcData2( testID,
							DiagSupportLib::GetSlotNumber(),
							testPin,
                                                       regName,
							unit,
							expectData,
							measValue,
							guardBandHigh,
							guardBandLow,
							offsetAdj,
							rngError,
							calValues );

            // Indicate progress
            //m_DCInterface->SetProgressState(100 * iPinCounter / (double)NMB_OF_SELECTED_DPIN96_CHNLS);

/*            int ret = m_DCInterface->ReportMsrmntResult((CSC::Diag::keCalDiagPass == result)
							? keTR_PASSED : keTR_FAILED);
            if (ret == keCMD_REPEAT_MEASUREMENT) {
                // Repeat last measurement ("Repeat" on "Pause on pass/fail"
                // or "Loop on pass/fail")
                voltage += incSize;
                m_DCInterface->Trace("Repeating the measurement\n", keDCTRACE_TERSE);

                continue;
            }
            else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
                string str = m_DCInterface->GetName();
                str += " Interrupted by User\n";
                m_DCInterface->Trace( str.c_str(), keDCTRACE_ALL);

                // Put the tester in a safe state and...
                p_srv->loadPateDataByBrdAll( A_PE_CENT_MNTR,
                                                     PATE_MONITOR_OE_DISABLE );
                p_srv->loadPateDataByBrdAll( A_PE_PPMU_CFG, DP96_CLAMP_DISABLE );
                p_srv->loadPateDataByPin( testPin, A_PE_PPMU_CFG,
                   PATE_PPMU_DISABLE );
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
            if(CSC::Diag::keCalDiagFail == result)
            {
               //keep track of fails
               if(0)
               //if(CSCDiagController::check_fail_limit(++fail_cntr) == FAIL_LIMIT_REACHED)
               {
                  continue_flag = false;//set flag to discontinue
                  m_DCInterface->m_dlog->DLogTestMessage(1, "MAX FAIL LIMIT REACHED!");
               }
               brdResult = keTR_FAILED;
               //ch_pass = false;

               //*** check pause action
               ////////////////////////////////////////////////////////////////////

            }
         }//voltage
      }//for pos/neg clamps
      voltage=lastVoltage;
      //DISABLE MONITOR
      p_srv->loadPateDataByBrdAll( A_PE_CENT_MNTR,
                                            PATE_MONITOR_OE_DISABLE );

         //disable all clamps every pin cycle
         p_srv->loadPateDataByBrdAll( A_PE_PPMU_CFG, DP96_CLAMP_DISABLE );
         p_srv->loadPateDataByPin( testPin, A_PE_PPMU_CFG, PATE_PPMU_DISABLE );
  //       CSCDP96DiagUtil::disableMonitorAllChan( p_srv );
         //m_DCInterface->SetChannelResult(ch_pass?keTR_PASSED:keTR_FAILED, testPin);
      }//for testPin
      END_FOR_EACH_DPIN96_CHAN


   //RESET
   CSCDP96DiagUtil::dp96DiagReset( IC_RST_GLB, p_srv );

   return(brdResult);

}
