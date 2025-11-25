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
// $Workfile: CHiSpeedCmpSwitchDiag.cpp $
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
// Description:   This module contains the basic Planet ATE PMU functional diags.
//                Each PMU is checked for it ability to FORCE VOLTAGE, MEASURE 
//                VOLTAGE.
//                                        
//             
//_____________________________________________________________________________
//
//

#include <iostream>
#include <cstring>
#include <stdlib.h>
#include <iomanip>
#include <sstream>
#include "UtilImpl.h"

#include "CHiSpeedCmpSwitchDiag.h"
#include "CDP96DiagUtil.h"

///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>



#ifdef DIAMOND_LINUX
   #include <unistd.h>
#endif

using namespace std;
using namespace dpin96;
using namespace csc;
using namespace pate;

stringstream sout;

//##ModelId=40A8FA140003
void CSCHiSpeedCmpSwitchDiag::registerTest()
{


}


 //CONSTRUCTOR
CSCHiSpeedCmpSwitchDiag::CSCHiSpeedCmpSwitchDiag(unsigned int slot, CTaskBase *DCInterface)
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
   
   m_diagDisplayUtil = new CSC::Diag::DiagDisplayUtil ( DCInterface );

}


//DESTRUCTOR
//##ModelId=40A8FA1303D7
CSCHiSpeedCmpSwitchDiag::~CSCHiSpeedCmpSwitchDiag()
{

   if (p_srv){
      delete p_srv;
      p_srv = 0;
   }
     
   delete m_diagDisplayUtil;
}



////////////////////////////////////////////////////////////////////////////////
// 
// CHiSpeedCmpSwitchDiag::runTest()
//
// Description: This diaglet will verify the high speed comparators are able 
//              to toggle from one state to another.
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

//##ModelId=40A8FA140017
int CSCHiSpeedCmpSwitchDiag::runTest()
{

   //teTaskResult  result = keTR_PASSED; //set for initial PASS
   teTaskResult  brdResult = keTR_PASSED; //set for initial PASS
   //double   expectData = 0;
   //int      hdrflag    = 0;
   int      forceVoltage = 7;
   string   refName = "";
   string   btype = "";
   string   unit = "V";
   string   buf1 = "";
   string   testLevel;
   string   buf3 = "";
   string   brdType = "";
   string   str_out;
   char     slot[5];
   double   vrng1 = 8.0;
   double value = 0.0;
   double cmpOut[96];
  

   string refNameArry[4] = { "VOH     ","VOL     ", "VOH_PPMU", "VOL_PPMU"};

   pate::Level_Type levelType;
   /***/ 

   //setup broadcast items

   


        //ALL card objects must have DISABLE START 
   

   //*** RESET HARDWARE

   CSCDP96DiagUtil::dp96DiagReset( IC_RST_GLB, p_srv );

   CSCDP96DiagUtil::resetFiFo( p_srv );

   p_srv->init( m_boardOffset );
   if( p_srv->init( 0 )== false ){
       sout << "error in call to CSCDPIN96CardImp::init() " << endl;
       m_DCInterface->LogMessage(1,sout);
   }    


   /*{
      sout<<endl<<" +++ The High Speed Comparator diag uses the PMU as a common constant voltage 2.5V for the"<<endl
        <<" +++ pos input of the high speed comparators. The output of the comparators are read internally from"<<endl
        <<" +++ the Omni."<<endl
        <<" +++ Set VOH and VOL to 0V, read the Omni, then set for 5V & read the Omni."<<endl
        <<" +++ The Omni should detect a toggle of the comparator outputs between the 2 voltage setttings."<<endl<<endl;
      m_DCInterface->LogMessage(1,sout);
   }*/

   //sout<<endl<<" ==High Speed Comparator Toggle Diag"<<endl;
   //m_DCInterface->LogMessage(1,sout);
   //build board information
   //if( boardInfoIndex->m_brdType == CSCBoardInfo::sdcBoardType)
   btype = " DP96 ";
   sprintf(slot,   "s%-3u", CSCHiSpeedCmpSwitchDiag::p_slot);//32_to_64_porting
   brdType = btype + slot;   //build name
   //sout<<"     Testing "<<btype<<" in slot "<<slot<<endl;
   //m_DCInterface->LogMessage(1,sout);

   //m_diagDisplayUtil->printDCMeasureHdr();
   //hdrflag = 1;//set so header doesn't get printed for each fail

   //sout<<" Pass = ."<<endl;
   //sout<<" Fail = F"<<endl;
   //m_DCInterface->LogMessage(1,sout);
   //m_diagDisplayUtil->printCmpOutHdr();

   // This sets the number of comparator read samples, and must
   // be called before calling getCmpOuts().
   p_srv->cd_setCmpReadParams(10);

   //0xC000188 - wrt 0x80 select DAC inputs ALL PINS
   p_srv->loadPateDataByBrdAll( A_PE_PPMU_EXT_F_S, PPMU_SEL_EXT_DAC );
   //0xC00184 current range
   p_srv->loadPateDataByBrdAll( A_PE_PPMU_IR, PPMU_I_RANGE_WMASK | PPMU_I_RANGE_7 ); 

   //0x180 - PMU Configuration 
   p_srv->loadPateDataByBrdAll( A_PE_PPMU_CFG,
                                PATE_PPMU_FORCE_VOLTAGE |   //0x2
                                PATE_PPMU_MEAS_VOLTAGE  |   //0x8
                                PATE_PPMU_CLAMP_DISABLE |   //0x800
                                PATE_PPMU_ENABLE        |   //0x3000
                                PATE_SEL_MV0            |   //0x200
                                PATE_LOOP_SENSE );          //0x30
                         
   // Do not remove these lines, we have to disable the driver before we 
   // start the test.  -- CWLEE 100364
   unsigned int allPinGrp = dpin96::SIG_SysAll;
   p_srv->getpPate()->driverDisable(allPinGrp);

   CSCDP96DiagUtil::disableMonitorAllChan( p_srv );

   /////////////////////////set PMU 2.5V all channels ///////////////////////////////////////////
   int channel;
   for(channel = 0; channel < 96; channel++){
      csc::UINT32 pinGroup = channel + (m_boardOffset * 96);
      //set PMU Fvoltage (fixed)
      CSCDP96DiagUtil::dp96SetDAC( forceVoltage,
                                   pinGroup,
                                   2.5,
                                   8.0,
                                   p_srv );
      CSCUtilImpl::DMD_wait(300.0E-06);

      CSCDP96DiagUtil::connectMeasVtoMonitor(channel, p_srv);
      CSCUtilImpl::DMD_wait(30.0E-06);
      CSCDP96DiagUtil::dp96CloseCpuSvRelay( channel, p_srv );
   } //96 channel

   //0xC000140 - wrt 0x6 select mux for VOH/VOL
   p_srv->loadPateDataByBrdAll( A_PE_COMP_CFG, 
                                0x4 | 0x80 | 0x20 ); //sel MU-A0&B0, sel CPU-C0 

   //////////////compare reference loop voh,vol,voh_pmu,vol_pmu /////////////////////////
   // ref 0 = VOH
   // ref 1 = VOL
   // ref 2 = PPMU VOH
   // ref 3 = PPMU VOL
   
   int dlogIndex = 0;
   
   for (int ref = 0; ref < 4; ref++){
      levelType = Level_VOH;

      if(ref %2){
         levelType = Level_VOL;
      }

      if(ref==2){  //switch to PPMU compare
         //0xC000140 - wrt 0x6 select mux for PPMU comparators
         p_srv->loadPateDataByBrdAll( A_PE_COMP_CFG,0x7);                               
      }
      //signals go through delay muxes same as Venus1
      p_srv->loadPateDataByBrdAll( A_PE_COMP_CFG,0x1000);


      //////////////////////////////////////////////////////////////////////////
		////////////SET REF HIGH
      /////////////////////////////////////////////////////////////////////////
      value = 5.0;
      CSCDP96DiagUtil::dp96SetAllDAC( ref+3, value,  vrng1,  p_srv );
      CSCUtilImpl::DMD_wait(300.0E-06);
      //expectData = 0;
      refName = brdType + refNameArry[ref];
      //teTaskResult  lineResult = keTR_PASSED;
      //sout<<" Expect 0"<<endl; //++++++++++++++++++++++++++++++++++++++++++++++
      //m_DCInterface->LogMessage(1,sout);
      //sout<<refName;

      //READ OMNI-------returns all 96 pins
   	p_srv->getCmpOuts( cmpOut, levelType);
      double num;
      //sout<<"  ";
      for(int i=0;i<96;i++){
         num = cmpOut[i];
         if ((num > 0.01) && (num < 0.99)) {
            //sout << "Warning:  Comparator output instability on chan "
            //     << i << ",  n = " << num << endl;
            //m_DCInterface->LogMessage(1,sout);
         }
      }

      for(int i=0;i<96;i++){
         num = cmpOut[i];		 
		 bool ret = m_DCInterface->m_dlog->DLog(
			 dlogIndex,
			 refNameArry[ref],
			 num<0.5,
			 true,
			 true,			 
			 U_INT,
			 "Expect 0",
			 DiagSupportLib::GetSlotNumber(),
			 i);
         //sout<<""<<((int)(num<0.5) ? ".": "F");
         //if(num>0.5){
		 if(!ret){
            //result=keTR_FAILED;  //set fail flag
            //lineResult = keTR_FAILED;
            brdResult = keTR_FAILED; //set summary FAIL
         }
         /*else {
            result=keTR_PASSED;
         }*/
      }
	  
	  dlogIndex += 10;
	  
      //sout<<endl;
      //m_DCInterface->LogMessage(1,sout);

      /////////////////////////////////////////////////////////////////////////////
      //////////// SET REF LOW
      /////////////////////////////////////////////////////////////////////////////
		value = 0.0;
      CSCDP96DiagUtil::dp96SetAllDAC( ref + 3, value,  vrng1,  p_srv );
      CSCUtilImpl::DMD_wait(300.0E-06);
      //expectData = 1;
      refName = brdType + refNameArry[ref];
      //lineResult = keTR_PASSED;
      //sout<<" Expect 1"<<endl;   //++++++++++++++++++++++++++++++++++++++++++++++++
      //sout<<refName;

      //READ OMNI-------returns all 96 pins
   	p_srv->getCmpOuts( cmpOut, levelType);
      ///display results
      //sout<<"  ";
      for(int i=0;i<96;i++){
         num = cmpOut[i];
         if ((num > 0.01) && (num < 0.99)) {
            //sout << "Warning:  Comparator output instability on chan "
            //     << i << ",  n = " << num << endl;
            //m_DCInterface->LogMessage(1,sout);
         }
      }

      for(int i=0;i<96;i++){
         num = cmpOut[i];
         //sout<<((int)(num>0.5) ?  ".": "F");
		 bool ret = m_DCInterface->m_dlog->DLog(
			 dlogIndex,
			 refNameArry[ref],
			 num>0.5,
			 true,
			 true,
			 U_INT,
			 "Expect 1",
			 DiagSupportLib::GetSlotNumber(),
			 i);
         if(!ret){
            //result=keTR_FAILED;
            //lineResult = keTR_FAILED;
            brdResult = keTR_FAILED; //set summary FAIL
         }
         /*else {
            result=keTR_PASSED;
         }*/
      }
	  
	  dlogIndex += 10;
	  
      //sout<<endl;
      //m_DCInterface->LogMessage(1,sout);

/*     int ret = m_DCInterface->ReportMsrmntResult((result));
      if (ret == keCMD_REPEAT_MEASUREMENT) {
          // Repeat last measurement ("Repeat" on "Pause on pass/fail" 
          // or "Loop on pass/fail")
          ref--;
          m_DCInterface->Trace("Repeating the measurement\n", keDCTRACE_TERSE);

          continue;
      }
      else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
          string str = m_DCInterface->GetName();
          str += " Interrupted by User\n";
          m_DCInterface->Trace( str.c_str(), keDCTRACE_ALL);

          // Put the tester in a safe state and...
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
   }//end ref loop

   //RESET
    CSCDP96DiagUtil::dp96DiagReset( IC_RST_GLB, p_srv );

   // Restore the driver back to force low condition. -- CWLEE 100364
   p_srv->getpPate()->driverEnable(allPinGrp);
   p_srv->getpPate()->setForceLo(allPinGrp);

   return(brdResult);
}
