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
// $Workfile: CDcRefDiagController.cpp $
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
// Description:   This module contains the Basic DC Reference
//                functional Diags. These diags are intended to check
//                the basic funtionality of the ADC measuring capability
//                of the SDC card and the ability to program the reference
//                DACs.
//_____________________________________________________________________________
//
//
// 03/10/04 kladwig created
//
///////////////////////////////////////////////////////////////////////////////


#include <iostream>
#include <cstring>
#include <stdlib.h>
#include <iomanip>
#include <string>
#include <unistd.h>
#include <sstream>

#include "CDcRefDriverDiag.h"
#include "CDiagDisplayUtil2.h"
#include "UtilImpl.h"

#include "CDCCalCommon.h"
#include "CDP96DiagUtil.h"
///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>



using namespace std;
using namespace dpin96;
using namespace csc;

const unsigned int NUM_SAMPLES = 10;

/////////////////////////////////////////////////////////////////////////


void CSCDcRefDriverDiag::registerTest()
{
   //setup paramiters here
}





 //CONSTRUCTOR
//##ModelId=405B4632021F
CSCDcRefDriverDiag::CSCDcRefDriverDiag(string &slot, CTaskBase *ptrDCInterface) : CSCDiagBaseClass ()

{
   string  str = " ";
   //cout<<" CSCDcRefDriverDiag Constructor for slot "<<slot<<endl; //just for debug

   p_slot   = atoi(  slot.c_str());
   m_DCInterface = ptrDCInterface;
   //*
   p_MsgIf = CSCMessageDriverInterface::getInstance();
   m_boardOffset = p_MsgIf->getSlotConfig(p_slot).get_m_sequence();

   //load services level object*  (not used for ADC test
   p_srv = new CSCDPIN96CardImp( p_MsgIf->getInstInfoObj(p_slot), p_slot, str );
   if ( p_srv->getFeature()->getisGoodADC() == 0 ){
     m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(),  "\n Invalid Part Number or FPGA Revision\n");
   }
   p_srv->cd_setAdcParams(10,  // # samples
        20,        // inter-sample delay (usec)
        20);       // pre-sampling delay (usec)

}


//DESTRUCTOR
//##ModelId=405B4632023D
CSCDcRefDriverDiag::~CSCDcRefDriverDiag()
{

   if (p_srv){
      delete p_srv;
      p_srv = 0;
   }

}



////////////////////////////////////////////////////////////////////////////////
//
// CSCDcRefDriverDiag::runTest( )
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

//##ModelId=405B4632025B
int CSCDcRefDriverDiag::runTest()

{
    csc::UINT32 num_ch = DP96_MAX_PINS;
     //check channels
   /*if (  m_DCInterface->GetLastSelectedChannelID()>= static_cast<int>(num_ch))
   {
      char szRange[32]= {0};
      sprintf(szRange, "[0..%u] \n",static_cast<unsigned int>(num_ch)-1);
      string msg("Selected channels are out of instrument channels range ");
      msg+=szRange;

      m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(),  msg.c_str());
      return keTR_FAILED;
   }*/


   bool  continue_flag = true; // flag to stop test
   double   incSize;
   double   firstVoltage = 6.0;
   double   lastVoltage = -1.0;
   double   rvoltage;
   int      result = CSC::Diag::keCalDiagPass;
   int      brdResult = CSC::Diag::keCalDiagPass;
   int      hdrflag = 0;
   int      MaxDrvVref = 3;
   double   measValue = 0;
   double   expectData;
   double   range;
//   double   highGB    = DP96_GUARD_BAND_HIGH ; //tempory!!!!!!!!!!!!!!!!!!!!!!!
//   double   lowGB     = DP96_GUARD_BAND_LOW ;  //get real GB values from DIAG CONTROLLER settings
   double   offsetAdj = DP96_PMU_V_LIMIT_RNG1_OFFSET;   //this just supported for range 1 - 8V
   double   rngError  = DP96_PMU_V_LIMIT_RNG1_ACC;
   CSC::Diag::teUseCalValues useCalValues = CSC::Diag::keUseCalNo;//default
   string   regName;
   char     vRefNameArr[3][8] = {" Vih   ", " Vil   ", " Vihh  "};
   STI_UNITS   unit = U_V;
   string   brdtype = "";
   string   btype = "";
   string   testLevel;
   char     buf2[12];
   string   brdType = "";
   char     slot[5];
   double guardBandHigh = 100.0;
   double guardBandLow  = 100.0;
//   const unsigned NUM_MEAS;
   stringstream  sout;

   int id_gap;

   /***/

   /*

   // getTargetPinList();

   // getCatagoryName();

   // getCatagory();

   // getTestName();

   // getTestType();

   // getTestTypeName();

   // getSerialNumber();

   // getRevNumber();

   // getReleaseStatus();

   // getReleaseStatusName();

   // getDescription();

      // getSchedule();
*/
     //** determine testLevel - voltage increment size

//   testLevel =  getStringVaue("TestLevel");
   testLevel = "Standard";

   if(testLevel == "Quick"){
      incSize = 6.0;
	  id_gap = 20;
   }

   if(testLevel == "Standard"){
      incSize = 1.0;
	  id_gap = 10;
   }

   if(testLevel == "Exhaustive"){
      incSize = .100;   }
	  id_gap = 1;






   brdResult = CSC::Diag::keCalDiagPass; //reset status flag
   hdrflag = 0;  // reset header flag

   //build board information


   //*** reset HARDWARE
   CSCDP96DiagUtil::dp96DiagReset( IC_RST_GLB, p_srv );
   //initialize board
   //this also loads VPM defaults
   //getBrdOffset();????
   // This will load cal values, too.
   p_srv->init( m_boardOffset );
   p_srv->setDriveModeHiZ( dpin96::SIG_SysAll );
   btype = "       ";

   //removed check for calibrated values until the spec is defined as per Jim Atkinson -mk
#if 0
   ////////////////////////////////////////////////////////////////////////////////////////
   ////// Determine if CalDiag or NO_CalDiag  should be run
   ////// The default is to run-with-cal values  (gaurdband = 100%)
   ///////////////////////////////////////////////////////////////////////////////////////


   /// Check diag controller if "RUN_NO_CAL VALUES" is set in controller
   //  chk_run_no_cal();

   // get bool to se if cal values are loarded

   if((p_srv->getNvm()->isDefaultValues()==TRUE)){ //NOT-calibrated

      useCalValues = CSC::Diag::keUseCalNo;
      sout<<" ** This board is not DC calibrated. ** "<<endl;
      sout<<" ****** Using DEFAULT NO-Cal Values. ***** "<<endl;
      sout<<" ****** Using Expanded NO-Cal Limits.***** "<<endl;

   }else{

      useCalValues = CSC::Diag::keUseCalYes;
      sout<<" Using DC Calibrated Values. "<<endl;
      offsetAdj = 20e-3;
   }
#endif

   //sout<<endl<<" ==Driver Voltage Reference Diag"<<endl;
   //m_DCInterface->LogMessage(1,sout);
   sprintf(slot,   "s%-3u", CSCDcRefDriverDiag::p_slot);//32_to_64_porting
   //brdType = btype + slot;   //build name
   //sout<<"     Testing "<<btype<<" in slot "<<slot<<"..."<<endl;
   //m_DCInterface->LogMessage(1,sout);


   /*{
      sout<<endl<<" +++ The Driver Reference diag walks a voltage thru each of the drive DACs"<<endl
          <<" +++ (per channel) and measures each voltage with the ADC via PMU bus."<<endl
          <<" +++ Only the 8V range is supported for the drivers. The DACs checked are: VIH, VIL, VIHH. "<<endl
          <<" "<<endl<<endl;
      m_DCInterface->LogMessage(1,sout);
   }*/

//  CSCDiagDisplayUtil::printDCMeasureHdr();
//   hdrflag = 1;//set so header doesn't get printed for each fail
   //close ADC input to calF
   CSCDP96DiagUtil::dp96SetAdcMuxSelect( CAL_FH_TO_ADCIN, p_srv );//connect ADC to cal bus

   continue_flag = true;//reset flag

      //0x800054 - connect  load resistor
#if 0
   // This is causing a problem when running with tight limits, due to
   // the on resistance of the switches inside the PATE V100.
   p_srv->writeDPIN96Reg( Page_IC_0,
                          A_ANS_ADC_CAL_RLY_CNTL,
                          CAL_BUS_FORCE_TO_4K );
#endif


   //*** for(pin- first to last pin) must walk 1 thru pin group0
 //  for( csc::UINT32 testPin = 0; testPin < DP96_MAX_PINS && continue_flag; testPin++)

//   int ch;
   //bool ch_pass;

//   int selChnls = m_DCInterface->GetNumberOfSelectedChannels();
//   if(selChnl == 0)
//       selChnls = 96;

//   int* chnl = (int)malloc(selChnl);
//   int idChannel = m_DCInterface->GetFirstSelectedChannelID();;
//   while(idChannel >= 0  &&  idChannel < 96)
//   {

   int iPinCounter = -1;

   //m_DCInterface->SetProgressText("Procesing channels:");
   //m_DCInterface->SetProgressState(0.0);
   CSCUtilImpl::DMD_wait(100.0E-06);  // 100 usec for settling

//   FOR_EACH_SEL_CH{
   BEGIN_FOR_EACH_DPIN96_CHAN
   {
      if(!continue_flag)
        break;

      iPinCounter++;

      //ch_pass = true;
      csc::UINT32 testPin = CURRENT_DPIN96_CHAN;   //ch;
      csc::UINT32 pinGroup = testPin + (m_boardOffset * 96);





      // close PMU cal bus/monitor relays- each relay connects 16 channels - sets page reg
      CSCDP96DiagUtil::dp96ClosePMUGroupRelay( testPin, p_srv );

       //setup all CPU mode stuff
      CSCDP96DiagUtil::connectDrvToBusCpuMode( testPin, p_srv );



      int id_index = 0;//increment id for both vrefNum and rvoltage
      for( int vRefNum = 0; (vRefNum < MaxDrvVref) && continue_flag; vRefNum++){

         if(vRefNum == 0){   //VIH
            //0xC001C4 - FORCE DRIVE HIGH & ENABLE
            p_srv->loadPateDataByPin( testPin,
                                      A_PE_CPU_FORCE,
                                      PATE_CPU_D0_FORCE_HIGH |
                                      PATE_CPU_EN_0_ENABLE );


         }else if( vRefNum == 1){   //VIL
               //FORCE DRIVE LOW & ENABLE
            //0xC001C4 - FORCE DRIVE HIGH & ENABLE
            p_srv->loadPateDataByPin( testPin,
                                      A_PE_CPU_FORCE,
                                      PATE_CPU_D0_FORCE_LOW |
                                      PATE_CPU_EN_0_ENABLE );
         }else if( vRefNum == 2){   //VIHH
            //FORCE DRIVE LOW & ENABLE
            //0xC001C4 - FORCE DRIVE LOW|HIGH & DISABLE
            p_srv->loadPateDataByPin( testPin,
                                      A_PE_CPU_FORCE,
                                      PATE_CPU_D0_FORCE_LOW |
                                      PATE_CPU_EN_0_DISABLE );

            p_srv->loadPateDataByPin( testPin,
                                      A_PE_DRV_CNTL,
                                      PATE_DR_MODE_1_1 );
         }

         /*** write drive references for VIH, VIL,(setup for driver stuff only)*/
         for( rvoltage = firstVoltage; rvoltage >= lastVoltage && continue_flag;
                                                           rvoltage-=incSize){
            range = 8.0; //can be Vrng or Irng
            expectData = rvoltage;

	    if ( testPin < 10 ){
	       brdType =  brdType + "0";
	       sprintf(buf2, "%-3u", testPin );//32_to_64_porting
	    }else{
	       sprintf(buf2, "%-3u ", testPin );//32_to_64_porting
	    }
	    //regName = brdType + buf2 + " " + vRefNameArr[vRefNum];
		regName = vRefNameArr[vRefNum];

            //*** setDACLevel ***
            //program DAC val range
            CSCDP96DiagUtil::dp96SetDAC( vRefNum,
                                         pinGroup,
                                         rvoltage,
                                         range,
                                         p_srv );

                //*** ADCMeas
            //returns a voltage value - multiple meas
//4Emil            measValue = p_srv->cd_adcMeasVolt(meas_cnt);


#if 0
            p_srv->startADCConversion();
            CSCUtilImpl::DMD_wait(10.0E-06);  // 10 usec
            p_srv->getADCMeasResult( measValue ); //just get one measurement
#else
            measValue = p_srv->cd_adcMeasVolt(NUM_SAMPLES);
#endif

               //*** compare result/Display
            result = CSCDiagDisplayUtil2::compareDcData2( id_gap * id_index++,
                                                          testPin,
                                                          regName,
                                                          unit,
                                                          expectData,
                                                          measValue,
                                                          guardBandHigh,
                                                          guardBandLow,
                                                          offsetAdj,
                                                          rngError,
                                                          hdrflag,
                                                          useCalValues,
                                                          m_DCInterface);

	    brdType = btype + slot;
            // Indicate progress

            //m_DCInterface->SetProgressState(100 * iPinCounter / (double)NMB_OF_SELECTED_DPIN96_CHNLS);

/*            int ret = m_DCInterface->ReportMsrmntResult((CSC::Diag::keCalDiagPass == result)
							? keTR_PASSED : keTR_FAILED);
            if (ret == keCMD_REPEAT_MEASUREMENT) {
                // Repeat last measurement ("Repeat" on "Pause on pass/fail"
                // or "Loop on pass/fail")
                rvoltage += incSize;
                m_dlog->DLogTestMessage(1, "Repeating the measurement\n");

                continue;
            }
            else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
                string str = m_DCInterface->GetName();
                str += " Interrupted by User\n";
                m_dlog->DLogTestMessage(1,  str.c_str());

                // TODO: Put the tester in a safe state and...
                CSCDP96DiagUtil::disConnectDrvToBusCpuMode( testPin, p_srv );
                CSCDP96DiagUtil::dp96DiagReset( IC_RST_GLB, p_srv );
                CSCDiagDisplayUtil2::printDiagSummery( brdResult, brdType,
                   m_DCInterface );
                return keTR_ABORTED;
            }
*/
			bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
			if (reset_pushed)
			{
				string str ( DiagSupportLib::GetExternalName() );   // base class member func
				str += " Interrupted by User\n";
				m_dlog->DLogTestMessage(1,  str.c_str());

				return keTR_ABORTED;
			}

            //update fail info
            if(result){
               //keep track of fails
               //if(CSCDiagController::check_fail_limit(++fail_cntr) == FAIL_LIMIT_REACHED){}
               if (0) {
                  continue_flag = false;//set flag to discontinue
                  sout<<"  MAX FAIL LIMIT REACHED!"<<endl;
                  m_DCInterface->LogMessage(1,sout);
               }
               brdResult = CSC::Diag::keCalDiagFail;
               //ch_pass = false;

               //*** check pause action
               ////////////////////////////////////////////////////////////////////

            }
         }//for voltage
      }//for vrefnum

      CSCDP96DiagUtil::disConnectDrvToBusCpuMode( testPin, p_srv );

      //m_DCInterface->SetChannelResult(ch_pass?keTR_PASSED:keTR_FAILED, testPin);

   }//testPin
   END_FOR_EACH_DPIN96_CHAN

   CSCDP96DiagUtil::dp96DiagReset( IC_RST_GLB, p_srv );

   //CSCDiagDisplayUtil2::printDiagSummery( brdResult, brdType, m_DCInterface );

   return(brdResult);
}//vRefDvrDiag




