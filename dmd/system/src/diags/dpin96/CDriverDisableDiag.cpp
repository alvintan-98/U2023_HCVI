//*****************************************************************************
//
// Revision Information
//
// $Revision: 5 $
// $Date: 3/03/03 2:24p $
// $Author: Kladwig $
//
//*****************************************************************************
//
// $Workfile: CDriverDisableDiag.cpp $
//
//_____________________________________________________________________________
//
// Copyright(c) Credence Systems Inc. , 2003
//
// Version:    1.0
//
// Date:       Feb, 19, 2003
//
// Author:        KLadwig
//
// Description:   This module contains functional verificstion of Driver Enable
//                and Disable.
//_____________________________________________________________________________
//
//
// 03/10/04 kladwig created
//
///////////////////////////////////////////////////////////////////////////////


#include <iostream>
#include <iomanip>
#include <string>
#include <cstring>
#include <stdlib.h>
#include <unistd.h>
#include "CDriverDisableDiag.h"
#include "CDCCalCommon.h"
#include "CDP96DiagUtil.h"
#include "CDiagUtil2.h"
#include "UtilImpl.h"
///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>



using namespace std;
using namespace dpin96;


//##ModelId=4096C4190163
void CSCDriverDisableDiag::registerTest()
{
   //setup paramiters here
}





 //CONSTRUCTOR
CSCDriverDisableDiag::CSCDriverDisableDiag(unsigned int slot, CTaskBase *ptrDCInterface)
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
   m_diagDisplayUtil = new CSC::Diag::DiagDisplayUtil ( ptrDCInterface );
}


//DESTRUCTOR
//##ModelId=4096C4190159
CSCDriverDisableDiag::~CSCDriverDisableDiag()
{

   if (p_srv){
      delete p_srv;
      p_srv = 0;
   }

   delete m_diagDisplayUtil;

}



////////////////////////////////////////////////////////////////////////////////
//
// CSCDriverDisableDiag::runTest( )
//
// Description:   This Diag walks voltages thu the Driver reference DACs while
//                measuring the results with the ADC. The Driver and Comparators
//                reference has been separated because the setups are different.
//                The point of measuement is the monitor bus which is internal
//                to the PATE.
//
//
// Arguments:
//    INPUT:   void
//
//    OUTPUT:
//
//
// Return Value;  void
//
// Comments:
//
////////////////////////////////////////////////////////////////////////////////


//##ModelId=4096C4190177
int CSCDriverDisableDiag::runTest()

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

   bool  continue_flag = true; // flag to stop test
   //double   incSize;
   double   rvoltage;
   int      result = CSC::Diag::keCalDiagPass;
   teTaskResult  brdResult = keTR_PASSED; //set for initial PASS
   //int      hdrflag = 0;
   int      vRefNum = 0; //just VIH
   double   measValue = 0;
   double   expectData;
   double   range;
//   double   highGB    = DP96_GUARD_BAND_HIGH; //tempory!!!!!!!!!!!!!!!!!!!!!!!
//   double   lowGB     = DP96_GUARD_BAND_LOW;
   double   offsetAdj = DP96_PMU_V_LIMIT_RNG1_OFFSET;   //this just supported for range 1 - 8V
   double   rngError  = DP96_PMU_V_LIMIT_RNG1_ACC;
   CSC::Diag::teUseCalValues      calValues;
   string   regName;
   char     vRefNameArr[2][7] = {"Vih", "Vil"};
   STI_UNITS unit = U_V;
   string   btype = "";
   string   testLevel;
   char     buf2[50];
   string   brdType = "";
   char     slot[5];
   double guardBandHigh = 100.0;
   double guardBandLow  = 100.0;
   const int id_gap = 10;

   /***/

   //** determine testLevel - voltage increment size

//   testLevel =  getStringVaue("TestLevel");
   testLevel = "Standard";

   /*if(testLevel == "Quick"){
      incSize = 6.0;
   }

   if(testLevel == "Standard"){
      incSize = 1.0;
   }

   if(testLevel == "Exhaustive"){
      incSize = .100;   }*/






   brdResult = keTR_PASSED; //reset status flag
   //hdrflag = 0;  // reset header flag


   //build board information


   //*** reset HARDWARE
   CSCDP96DiagUtil::dp96DiagReset( IC_RST_GLB, p_srv );

   p_srv->init( m_boardOffset );
   p_srv->setDriveModeHiZ( dpin96::SIG_SysAll );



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
      cout<<" ** This board is not DC calibrated. ** "<<endl;
      cout<<" ****** Using DEFAULT NO-Cal Values. ***** "<<endl;
      cout<<" ****** Using Expanded NO-Cal Limits.***** "<<endl;

   }else if(0/*chk_run_no_cal()*/){ //if controler forces NO_CAL

             //this will be added after diag controller is working
      //load default cal values
      cout<<" ****** Using DEFAULT NO-Cal Values. *****"<<endl;
      cout<<" ****** Using Expanded NO-Cal Limits.***** "<<endl;
      p_srv->getNvm()->setDefaults();
      p_srv->loadCalDataToHW();  //update HW

   }else{
      calValues = 1; //set flag for future monitor
      cout<<" Using DC Calibrated Values. "<<endl;

   }
#endif


   //btype = "       ";

   //cout<<endl<<" ==Driver Enable/Disable Diag"<<endl;
   sprintf(slot,   "s%-3u", CSCDriverDisableDiag::p_slot); // 32_to_64_porting 
   //brdType = btype + slot;   //build name
   //cout<<"     Testing "<<btype<<" in slot "<<slot<<"..."<<endl;

   /*if( getenv("VERBOSE") != 0){
      cout<<endl<<" +++ The Driver Disable diag sets up the driver to force 5V then measures"<<endl
          <<" +++ the voltage (per channel) at the PMU bus with the ADC."<<endl
          <<" +++ The driver is then DISABLED and the output is verified to be 0V."<<endl
          <<" "<<endl<<endl;
   }*/

   int fail_cntr = 0;
   //close ADC input to calF
   CSCDP96DiagUtil::dp96SetAdcMuxSelect( CAL_FH_TO_ADCIN, p_srv);//connect ADC to cal bus

   continue_flag = true;//reset flag
   //*** for(pin- first to last pin) must walk 1 thru pin group0
   //for( csc::UINT32 testPin = 0; testPin < DP96_MAX_PINS && continue_flag; testPin++){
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
         //0xC00184 - set current range
      p_srv->loadPateDataByPin( testPin, A_PE_PPMU_IR, PPMU_I_RANGE_WMASK | PPMU_I_RANGE_7 );

          //0x180 -
      p_srv->loadPateDataByBrdAll( A_PE_PPMU_CFG,
                                 PATE_PPMU_CLAMP_DISABLE |   //0x800
                                 PATE_LOOP_TIGHT |
                                 PATE_PPMU_DISABLE );          //0x30


      // close PMU cal bus/monitor relays- each relay connects 24 channels
      CSCDP96DiagUtil::dp96ClosePMUGroupRelay( testPin, p_srv );


       //setup all CPU mode stuff
      CSCDP96DiagUtil::connectDrvToBusCpuMode( testPin, p_srv );
/*         //0x800054 -  connect  load resistor
         p_srv->writeDPIN96Reg( Page_IC_0,
                                A_ANS_ADC_CAL_RLY_CNTL,
                                CAL_BUS_F_TO_4K );
 */
      //0x800054 - connect  load resistor
      CSCDP96DiagUtil::dp96ConnectLoadResToCalBus( CAL_BUS_FORCE_TO_4K, p_srv );


      //0xC001C4 - FORCE DRIVE HIGH & ENABLE
      p_srv->loadPateDataByPin( testPin,
                                A_PE_CPU_FORCE,
                                PATE_CPU_D0_FORCE_HIGH |
                                PATE_CPU_EN_0_ENABLE );



         /*** write drive references for VIH, VIL,(setup for driver stuff only)*/
            rvoltage = 5.0;
            range = 8.0; //can be Vrng or Irng
            expectData = rvoltage;

	    if ( testPin < 10 ){
		//brdType =  brdType + "0";
	        sprintf(buf2, "%-3u", testPin );  // 32_to_64_porting 
	       }else{
	        sprintf(buf2, "%-3u ", testPin ); // 32_to_64_porting 
	    }
            //regName = brdType + buf2 + " " + vRefNameArr[vRefNum];
		    regName = vRefNameArr[vRefNum];
            //*** setDACLevel ***
            //probram DAC val range
            CSCDP96DiagUtil::dp96SetDAC( vRefNum,
                                         pinGroup,
                                         rvoltage,
                                         range,
                                         p_srv );

            CSCUtilImpl::DMD_wait(0.010);

                //*** ADCMeas
            //returns a voltage value

            p_srv->startADCConversion();
            CSCUtilImpl::DMD_wait(20.0E-06);
            p_srv->getADCMeasResult( measValue );


            int testID = 0;
            if (calValues == CSC::Diag::keUseCalYes){
                testID = id_gap%2;
            }else{
                testID = id_gap%2 + 2;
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

	    //brdType = btype + slot;
/*            int ret = m_DCInterface->ReportMsrmntResult((CSC::Diag::keCalDiagPass == result)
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
                p_srv->loadPateDataByPin( testPin,
                             A_PE_CPU_FORCE, PATE_CPU_EN_0_DISABLE );
                CSCDP96DiagUtil::disableMonitorAllChan( p_srv );
                p_srv->loadPateDataByPin(testPin, A_PE_PPMU_EXT_F_S,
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
            if(result == CSC::Diag::keCalDiagFail){
               //keep track of fails
                if(0){
               //if(CSCDiagController::check_fail_limit(++fail_cntr) == FAIL_LIMIT_REACHED){
                  continue_flag = false;//set flag to discontinue
                  m_DCInterface->m_dlog->DLogTestMessage(1,  "MAX FAIL LIMIT REACHED!");
               }
               brdResult = keTR_FAILED;
               //ch_pass = false;


               //*** check pause action
               ////////////////////////////////////////////////////////////////////

            ////////////////////////////////////////////////////////////////////
            }

            /////////// now disable driver & verify 0V


            p_srv->loadPateDataByPin( testPin,
                                      A_PE_CPU_FORCE,
                                      PATE_CPU_EN_0_DISABLE );

            CSCUtilImpl::DMD_wait(200.0E-06);

            expectData = 0.0;
	    /*if ( testPin < 10 ){
		//brdType =  brdType + "0";
	        //sprintf(buf2, "Ch %-3lu disable", testPin );
	       }else{
            //sprintf(buf2, "Ch %-3lu disable", testPin );
	    }*/
            sprintf(buf2, "Ch %-3u disable", testPin ); // 32_to_64_porting 
            regName = buf2;
            p_srv->startADCConversion();
            CSCUtilImpl::DMD_wait(20.0E-06);
            p_srv->getADCMeasResult( measValue );
            CSCUtilImpl::DMD_wait(200.0E-06);

	    //*** compare result/Display
            result = m_diagDisplayUtil->compareDcData2( -id_gap,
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
	    //brdType = btype + slot;
            // Indicate progress
            //m_DCInterface->SetProgressState(100 * iPinCounter / (double)NMB_OF_SELECTED_DPIN96_CHNLS);

/*            ret = m_DCInterface->ReportMsrmntResult((CSC::Diag::keCalDiagPass == result)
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
                p_srv->loadPateDataByPin( testPin,
                             A_PE_CPU_FORCE, PATE_CPU_EN_0_DISABLE );
                CSCDP96DiagUtil::disableMonitorAllChan( p_srv );
                p_srv->loadPateDataByPin(testPin, A_PE_PPMU_EXT_F_S,
                      (PPMU_EN_EXT_FORCE_DISABLE | PPMU_EN_EXT_SENSE_DISABLE));
                CSCDP96DiagUtil::dp96DiagReset( IC_RST_GLB, p_srv );
                m_diagDisplayUtil->printDiagSummery2( brdResult, brdType );
                return keTR_ABORTED;
            }
*/
			reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
			if (reset_pushed)
			{
				string str ( DiagSupportLib::GetExternalName() );   // base class member func
				str += " Interrupted by User\n";
				m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());
				return keTR_ABORTED;
			}
            //update fail info
            if(result == CSC::Diag::keCalDiagFail){
               //keep track of fails
               if(CSCDiagController::check_fail_limit(++fail_cntr) == FAIL_LIMIT_REACHED){
                  continue_flag = false;//set flag to discontinue
                  m_DCInterface->m_dlog->DLogTestMessage(1,  "MAX FAIL LIMIT REACHED!");
               }
               brdResult = keTR_FAILED;
               //ch_pass = false;


               //*** check pause action
          ////////////////////////////////////////////////////////////////////

            }

       CSCDP96DiagUtil::disableMonitorAllChan( p_srv );

       //continue_flag = true;
              p_srv->loadPateDataByPin(testPin, A_PE_PPMU_EXT_F_S, (PPMU_EN_EXT_FORCE_DISABLE | PPMU_EN_EXT_SENSE_DISABLE));

      //m_DCInterface->SetChannelResult(ch_pass?keTR_PASSED:keTR_FAILED, testPin);

    }//testPin
    END_FOR_EACH_DPIN96_CHAN

    CSCDP96DiagUtil::dp96DiagReset( IC_RST_GLB, p_srv );

   return(brdResult);
}//DriverDisableDiag



