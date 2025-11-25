
//*****************************************************************************
//
// Revision Information
//
// $Revision: 4 $
// $Date: 3/03/04 2:25p $
// $Author: Kladwig $
//
//*****************************************************************************
//
// $Workfile: CBaseRegstersDataDiag.cpp $
//
//_____________________________________________________________________________
//
// Copyright(c) Credence Systems Inc. , 2004
//
// Version:    1.0
//
// Date:      Mar, 1, 2004
//
// Author:        KLadwig
//
// Description:   This module actually contains the register R/W diags. This
//             is a generic test engine that will work for "basic" board
//             register testing of multiple board types. 
//
//
//_____________________________________________________________________________
//
// CBaseRegstersDataDiag.cpp
// 03/10/04 kladwig created
//
///////////////////////////////////////////////////////////////////////////////


#include <iostream>
#include <cstring>              
#include <stdlib.h>
#include <sstream>
#include "CDiagDisplayUtil2.h"
#include "CDP96DiagUtil.h"

#include "CBaseRegistersDataDiag.h"
///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>



#ifdef DIAMOND_LINUX
   #include <unistd.h>
#endif


using namespace std;
using namespace csc;
using LTXC::Cosmos::MicroSecDelay;

csc::UINT32 regPatternArray[12] = {
                0xFFFFFFFF,// 0
                0xAAAAAAAA,// 1
                0x55555555,// 2
                0xCCCCCCCC,// 3
                0x33333333,// 4
                0xF0F0F0F0,// 5
                0x0F0F0F0F,// 6
                0xFF00FF00,// 7
                0x00FF00FF,// 8
                0x0000FFFF,// 9
                0xFFFF0000,// 10
                0x00000000 // 11
                 };///  - add more patterns??

//##ModelId=405B4631000B
void CSCBaseRegistersDataDiag::registerTest()
{
   //setup paramiters here
 /*
      setTestTarget(wxT("Dpin96"));
      setTargetPinList(wxT("False")); //??
      setCategory(wxT("Default"));
      setTestType(cdmSpeTest::TestTypeDiagnostic);
      setTestName(wxT("Base_Registers_Diag")); 
      setSerialNumber(wxT("100100"));
      setSerialNumber(wxT("100100"));
      setRevNumber(wxT("1"));
      setReleaseStatus(cdmSpeTest::StatusRelease);
      setRevNumber(wxT("-001"));
      setDescription(wxT("Base_Registers_Data_Diag"));
  */
}


 //CONSTRUCTOR
CSCBaseRegistersDataDiag::CSCBaseRegistersDataDiag(int slot, CTaskBase *ptrDCInterface)

{
   string  str = " "; 
   p_slot   = slot;
   m_DCInterface = ptrDCInterface;
   //*  
   p_MsgIf = CSCMessageDriverInterface::getInstance();  
   

   //load services level object*  (not used for regs test
   p_srv = new CSCDPIN96CardImp ( p_MsgIf->getInstInfoObj(p_slot), p_slot, str );
   

}


//DESTRUCTOR
//##ModelId=405B46310001
CSCBaseRegistersDataDiag::~CSCBaseRegistersDataDiag()
{

   if (p_srv){
      delete p_srv;
      p_srv = 0;
   }
           /////////////////////////// 
}


////////////////////////////////////////////////////////////////////////////////
//
// registerDataDiag::runTest( )
//
// Description: This is the register data test.
//
//
//
// Arguments:
//    INPUT:   
//
//
//    OUTPUT:  NA
//
//
// Return Value:  
//
// Comments:
//
////////////////////////////////////////////////////////////////////////////////


//##ModelId=405B4631001F
int CSCBaseRegistersDataDiag::runTest( )
{

   bool         continue_flag = true; // flag to stop test
   int   brdResult = CSC::Diag::keCalDiagPass; //set for initial PASS
   int result    = CSC::Diag::keCalDiagPass;

   csc::UINT32  expect_data  = 0;
   int          last_pat_num;
   //int          fail_cntr    = 0;
   int          pat;
   int          hdrflag = 0;
   string       brdType;
   string       btype;
   string       testLevel;
   char         slot[5];
   string       regName;
   stringstream sout;
   DPDIAGREGLIST  reg_list;
   DPDIAGREGLIST::iterator boardRegIndex;
   DPBOARDREGLIST::iterator regIndex;
   csc::UINT32  page =  dpin96::Page_IC_0;
   /***/
   int id_gap;


   //********* set test detail here -STANDARD,EXHAUSTIVE,QUICK ************/
   


//   testLevel =  getStringVaue("TestLevel");
   testLevel = "Standard";
//    testLevel = "Quick";

   if(testLevel == "Quick"){
      last_pat_num = 1;
	  id_gap = 15;
   }
   
   if(testLevel == "Standard"){
      last_pat_num = 7;
	  id_gap = 10;
   }
   
   if(testLevel == "Exhaustive"){
      last_pat_num = 11;
	  id_gap = 5;
   }
   
   /*sout<<endl<<" ==Base Register Data Integrity Diag"<<endl;
   m_DCInterface->LogMessage(1,sout);*/

               /*** write data to test register ***/
   /***** LOOP THRU BOARD LIST ****************/
   brdResult = CSC::Diag::keCalDiagPass;
   result = CSC::Diag::keCalDiagPass;
   hdrflag = 0;

/*      
   numberOfIterations = getIntagerValue("Number of Iterations");

   startReport(wxT("BaseRegistersDataDiag"));
   setTitle(wxT("BaseRegistersDataDiag"));

   ////
   if( dPin96 == getTestTarget() ){
      brdTypeReg = DP96_REGS;
   }
   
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
   //  if( "DP96" = getTestTarget("brd_type")
   //  if( "all data" = getTestTarget("display level")
   // BLA BLA BLA

   CSCTHConfigMap *pTHConfig            = CSCTHConfigMap::getInstance();
   csc::teOnlineMode thOnLineMode       = pTHConfig->get_THConfigMode();
   btype = " DP96  ";//dpin128 must use memtest.cpp
   reg_list = CSCDiagController::createDpRegisterList( p_srv, DP96_BASE_REGS ); //pass in board_list
   //build register board information
   sprintf(slot,   "s%-3u", CSCBaseRegistersDataDiag::p_slot);//32_to_64_porting
   //brdType = btype + slot;   //build name
   brdType = "";
   
   /*sout<<"     Testing "<<btype<<" in slot "<<slot<<"..."<<endl;
   m_DCInterface->LogMessage(1,sout);*/
   /// above is unique to board types
   
   /***** LOOP THRU PATTERN LIST ****************/
   int id_inc = 0;
   for(pat = 0; pat<=last_pat_num && continue_flag; pat++){
    continue_flag = true;//reset flag
    //fail_cntr = 0; //reset to 0 for each pattern

    page =  dpin96::Page_IC_0; //page 4

    for(boardRegIndex = reg_list.begin(); boardRegIndex != reg_list.end();
                                                          ++boardRegIndex){
              /***** LOOP THRU REGISTER LIST ****************/
       for(regIndex = boardRegIndex->begin(); regIndex != boardRegIndex->end();
                                                                ++regIndex){
          result = CSC::Diag::keCalDiagPass; //reset result status
          continue_flag = true;//reset flag
          //fail_cntr = 0; //reset to 0 for each pattern

          //check for addr flag to change page
          if ((regIndex->m_adr == A_VMC_VLD_PTR)          ||
              (regIndex->m_adr == A_MC_DM_ADD_START_MAIN))
          {//use as flag to change page
             page =  dpin96::Page_MemCtrl_0;    //page 8
          }

	  csc::UINT32  write_data   = 0;

	  if( pat == last_pat_num ){
	      write_data = regIndex->m_defaultValue;
	  }else{ 
	      write_data = regPatternArray[pat];
	  }

          expect_data = write_data & regIndex->m_mask;
          regName = brdType + regIndex->m_name;

          /////// need to set PAGE for different registers //////////
          /// look for "flag" in register list then change page?
          p_srv->writePageDPIN96Reg( page, regIndex->m_adr, write_data );       
          MicroSecDelay::wait(20);

                /*** read data from test register ***/
	  csc::UINT32  read_data    = 0;
          p_srv->readPageDPIN96Reg( page, regIndex->m_adr, read_data );

                         //outputbuffer contains read data
          read_data &= regIndex->m_mask; //mask unwanted bits
          ///// COMPARE ACTUAL DATA & DISPLAY 
          result = CSCDiagDisplayUtil2::compareDPRegData(id_gap * id_inc++,
                                                         ( *regIndex ),
                                                          regName,
                                                          write_data,
                                                          expect_data,
                                                          read_data,
                                                          hdrflag,
                                                          m_DCInterface);


/*         int ret = m_DCInterface->ReportMsrmntResult((CSC::Diag::keCalDiagPass == result)
						     ? keTR_PASSED : keTR_FAILED);
         if (ret == keCMD_REPEAT_MEASUREMENT) {
             // Repeat last measurement ("Repeat" on "Pause on pass/fail" 
             // or "Loop on pass/fail")
             --regIndex;
             m_DCInterface->Trace("Repeating the measurement\n", keDCTRACE_TERSE);

             continue;
         }
         else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
             string str = m_DCInterface->GetName();
             str += " Interrupted by User\n";
             m_DCInterface->Trace( str.c_str(), keDCTRACE_ALL);

             // Put the tester in a safe state and...
             brdResult = CSC::Diag::keCalDiagFail;
             p_srv->init( 0 ); //resetup VRAM
	     p_srv->setDriveModeHiZ( dpin96::SIG_SysAll );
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
			m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());

             return keTR_ABORTED;
         }
         
         /****** KEEP TRACK OF FAILS *****/
         if(result || thOnLineMode != csc::keOnline ){
             brdResult = CSC::Diag::keCalDiagFail;
         }
       }

      }//boardRegIndex
   }  //for(pat------next pattern
   p_srv->init( 0 ); //resetup VRAM
   p_srv->setDriveModeHiZ( dpin96::SIG_SysAll );
   CSCDP96DiagUtil::dp96DiagReset( IC_RST_GLB, p_srv );
   //CSCDiagDisplayUtil2::printDiagSummery( brdResult, brdType, m_DCInterface );

   return(brdResult);
}  //RegisterDataDiag



