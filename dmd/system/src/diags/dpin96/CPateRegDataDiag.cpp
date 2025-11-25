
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
// $Workfile: CPateRegDataDiag.cpp $
//
//_____________________________________________________________________________
//
// Copyright(c) Credence Systems Inc. , 2004
//
// Version:    1.0
//
// Date:       Mar, 1, 2004
//
// Author:        KLadwig
//
// Description:   This module  contains
//             specific register device testing for the PlanetATE.
//
//
//_____________________________________________________________________________
//
// CPateRegDataDiag.cpp
// 03/10/04 kladwig created
//
///////////////////////////////////////////////////////////////////////////////


#include <iostream>
#include <cstring>              
#include <stdlib.h>
#include <signal.h>
#include <sstream>
#include "CPateRegDataDiag.h"
#include "CDiagDisplayUtil2.h"
#include "CDP96DiagUtil.h"
#include "UtilImpl.h"

///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>




using namespace std;
using namespace csc;


//##ModelId=405B46350183
void CSCPateRegDataDiag::registerTest()
{
   //setup paramiters here
}





 //CONSTRUCTOR
CSCPateRegDataDiag::CSCPateRegDataDiag(int slot, CTaskBase *ptrDCInterface)
{
   string  str = " "; 
   p_slot   = slot;
   m_DCInterface = ptrDCInterface;
   //*  
   p_MsgIf = CSCMessageDriverInterface::getInstance();  
   

   //load services level object*  (not used for ADC test
   p_srv = new CSCDPIN96CardImp(p_MsgIf->getInstInfoObj(p_slot), p_slot, str);


}


//DESTRUCTOR
//##ModelId=405B4635016F
CSCPateRegDataDiag::~CSCPateRegDataDiag()
{

   if (p_srv){
      delete p_srv;
      p_srv = 0;
   }

     
}


 ////////////////////////////////////////////////////////////////////////////////
//
// pAteRegisterDataDiag::runTest( )
//
// Description: This is the register data test for the Planet ATE. 
//
//
//
// Arguments:
//    INPUT:   void
//             
//
//
//    OUTPUT:  void
//
//
// Return Value:  
//
// Comments:
//
////////////////////////////////////////////////////////////////////////////////

//##ModelId=405B4635018D
int CSCPateRegDataDiag::runTest( )//need to add test level options
{
   int          result = CSC::Diag::keCalDiagPass;   //set for initial PASS
   int          brdResult = CSC::Diag::keCalDiagPass;
   DPDIAGREGLIST  reg_list;
   csc::UINT32  write_data =0;
   csc::UINT32  write_enable =0;
   csc::UINT16  read_data =0;
   csc::UINT32  expect_data =0;
   int          last_pat_num = 12;
   int          pat;
   int          hdrflag = 0;
   csc::UINT32  chan;
   string       brdType;
   string       btype;
   char         slot[5];
   string       regName = "";
   string       testLevel;
   char         channel[10];
   DPDIAGREGLIST::iterator boardRegIndex;
   DPBOARDREGLIST::iterator regIndex;
   csc::UINT32  offset = 0;
   stringstream sout;

   int id_gap;

   RegisterDescriptor cpu_force_reg( "PE_CPU_FORCE",
      A_PE_CPU_FORCE, M_PE_CPU_FORCE, S_PE_CPU_FORCE );


   /***/


   //********* set test detail here -STANDARD,EXHAUSTIVE,QUICK ************/

//   testLevel =  getStringVaue("TestLevel");
//  testLevel = "Standard";
    testLevel = "Quick";

   if(testLevel == "Quick"){
      last_pat_num = 2;
	  id_gap = 15;
   }
   
   if(testLevel == "Standard"){
      last_pat_num = 8;
	  id_gap = 10;
   }
   
   if(testLevel == "Exhaustive"){
      last_pat_num = 12;
	  id_gap = 5;
   }
   

   CSCTHConfigMap *pTHConfig            = CSCTHConfigMap::getInstance();
   csc::teOnlineMode thOnLineMode       = pTHConfig->get_THConfigMode();
   //********* set test detail here -STANDARD,EXHAUSTIVE,QUICK ************/
   
   //must setup program groups
   //will set for program groups 0-127 as a walking 1 pattern
   //aka: group 0 only contains channel 0
   //group 1 only contains channel 1 etc.... up to group 127
   /*setup pin group members to be able to access PATE one at a time.
    * This means loading a walking 1 pattern for group 0-127
    */

   //*** now test PATE PE's ***/
   //this also loads VPM defaults
   p_srv->init( offset ); ///NEED TO DETERMINE OFFSET!!!!!!!!!?
   p_srv->setDriveModeHiZ( dpin96::SIG_SysAll );
   CSCDP96DiagUtil::resetFiFo( p_srv );
   result = CSC::Diag::keCalDiagPass; //reset status flag
   
   btype = " DP96  ";
   reg_list = CSCDiagController::createDpRegisterList( p_srv, PATE_REGS );
   //build register board information
   sprintf(slot,   "s%-3u", CSCPateRegDataDiag::p_slot); // 32_to_64_porting 
   brdType = "";
   //brdType = btype + slot;   //build name

   //sout<<endl<<" ==Planet ATE Register Data Integrity Diag"<<endl;
   //m_DCInterface->LogMessage(1,sout);
   //sout<<"     Testing "<<btype<<" in slot "<<slot<<"..."<<endl;
   //m_DCInterface->LogMessage(1,sout);
    
    
    /***** LOOP THRU REGISTER LIST ****************/
    int id_index = 0;
    for(boardRegIndex = reg_list.begin(); boardRegIndex != reg_list.end(); boardRegIndex++){
            /***** LOOP THRU PATTERN LIST ****************/
       for(pat = 0; pat < last_pat_num ; pat++){ //can't write patterns-no wrt mask
           //fail_cntr = 0;  //reset fail counter to 0 for each pattern
          write_data = regPatternArray[pat];
         

         /***** LOOP THRU REGISTER LIST ****************/
          for(regIndex = boardRegIndex->begin(); regIndex != boardRegIndex->end(); regIndex++){
             expect_data = write_data & regIndex->m_mask;

			 id_index++;
             
             // Write data out to each channel / register.
             for(chan = 0;
                chan < static_cast<unsigned int>(DP96_MAX_PINS) ; chan++){
               p_srv->loadPateDataByPin( chan, regIndex->m_adr, write_data );
               CSCUtilImpl::DMD_wait(20.0E-06);   // wait 20 microsec
             }

             // Read data back and check it.
             for(chan = 0;
                chan < static_cast<unsigned int>(DP96_MAX_PINS) ; chan++){

               p_srv->getPateDataFromHWByPin( chan, regIndex->m_adr, read_data );
			   sprintf(channel, "%s", ""); // 32_to_64_porting
               // sprintf(channel,"Ch%-2u ", chan); // 32_to_64_porting 
			   //sprintf(channel,   "Ch%-2ld ", chan);
               //regName = brdType + channel + regIndex->m_name;
               regName.clear();
               regName.append(channel);
               regName.append(regIndex->m_name);
               read_data = read_data & regIndex->m_mask; //mask unwanted bits
               /***** COMPARE ACTUAL DATA & DISPLAY *********/
               result = CSCDiagDisplayUtil2::compareDPRegData( id_gap * id_index,
                                                                ( *regIndex ),
                                                                regName,
                                                                write_data,
                                                                expect_data,
                                                                read_data,
                                                                hdrflag,
                                                                m_DCInterface,
																chan);


/*               int ret = m_DCInterface->ReportMsrmntResult((CSC::Diag::keCalDiagPass == result)
							   ? keTR_PASSED : keTR_FAILED);
               if (ret == keCMD_REPEAT_MEASUREMENT) {
                   // Repeat last measurement ("Repeat" on "Pause on pass/fail" 
                   // or "Loop on pass/fail")
                   chan--;
                   m_DCInterface->Trace("Repeating the measurement\n", keDCTRACE_TERSE);

                   continue;
               }
               else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
                   string str = m_DCInterface->GetName();
                   str += " Interrupted by User\n";
                   m_DCInterface->Trace( str.c_str(), keDCTRACE_ALL);

                   // Put the tester in a safe state and...
                   brdResult = CSC::Diag::keCalDiagFail;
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
               if((result != CSC::Diag::keCalDiagPass) || (thOnLineMode != csc::keOnline)){
                     //keep track of fails

                  brdResult = CSC::Diag::keCalDiagFail;

                  /**** PROCESS PAUSE ACTION HERE ****/
               }//result
             }
          }//regindex

          // Test one 'special' register:  PE_CPU_FORCE.  This register has
          // some "special" bits (i.e. write-enable bits).
          /*sout << endl << " Now testing PE_CPU_FORCE reg integrity:  this will "
             << endl
             << "modify one register at a time, and hold all other registers "
             << endl
             << "at zero.  This verifies proper address remapping and "
             << endl
             << "bit-shifting in the IC FPGA."  << endl;
          m_DCInterface->LogMessage(1,sout);*/

          hdrflag = 0;
          write_data   = 0x0015;   // includes write-enable bits.
          write_enable = 0x002A;   // includes write-enable bits.
          expect_data = write_data & 0x0015;
          unsigned int chanUnderTest;      // channel under test
          for (chanUnderTest  = 0; chanUnderTest  < (DP96_MAX_PINS) ; chanUnderTest ++) {
             for (chan = 0; chan < (DP96_MAX_PINS) ; chan++) {
                // Write the test pattern to the channel under test.  Write
                // zeroes to all other channels.
                if (chan == chanUnderTest)  {
                   p_srv->loadPateDataByPin( chan, A_PE_CPU_FORCE,
                      (write_enable | write_data) );
                }
                else  {
                   p_srv->loadPateDataByPin( chan, A_PE_CPU_FORCE,
                      (write_enable | 0) );
                }
                CSCUtilImpl::DMD_wait(20.0E-06);   // wait 80 microsec
             }

             // Read back
             for (chan = 0; chan < (DP96_MAX_PINS) ; chan++) {
                p_srv->getPateDataFromHWByPin( chan, A_PE_CPU_FORCE, read_data );
                brdType = "";
                /*brdType = brdType + slot;
                brdType = brdType + "      ";*/
                sprintf(channel,   "Ch%-2u-%-2d ", chanUnderTest, chan);  // 32_to_64_porting 
				string cpu_force_reg_name = cpu_force_reg.m_name;
				regName.clear();
                regName = brdType;
				regName = regName + channel;
				regName = regName + cpu_force_reg_name;
                read_data = read_data & 0x003F; //mask unwanted bits				

                if (chan == chanUnderTest)  {
                   result = CSCDiagDisplayUtil2::compareDPRegData( -id_gap,
                               cpu_force_reg,
                               regName, write_data,
                               expect_data, read_data,
                               hdrflag, m_DCInterface,
							   chan);
                }
                else  {
					result = CSCDiagDisplayUtil2::compareDPRegData( -id_gap,
                               cpu_force_reg,
                               regName, 0,
                               0, read_data,
                               hdrflag, m_DCInterface,
							   chan);
                }
				
				id_index++;

/*		int ret = m_DCInterface->ReportMsrmntResult((CSC::Diag::keCalDiagPass == result)
							    ? keTR_PASSED : keTR_FAILED);
            if (ret == keCMD_REPEAT_MEASUREMENT) {
                // Repeat last measurement ("Repeat" on "Pause on pass/fail" 
                // or "Loop on pass/fail")
                chan--;
                m_DCInterface->Trace("Repeating the measurement\n", keDCTRACE_TERSE);

                continue;
            }
            else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
                string str = m_DCInterface->GetName();
                str += " Interrupted by User\n";
                m_DCInterface->Trace( str.c_str(), keDCTRACE_ALL);

                // Put the tester in a safe state and...
                brdResult = CSC::Diag::keCalDiagFail;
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
            if((result != CSC::Diag::keCalDiagPass) || (thOnLineMode != csc::keOnline)){
                  //keep track of fails

               brdResult = CSC::Diag::keCalDiagFail;

               /**** PROCESS PAUSE ACTION HERE ****/
            }//result

          }  // for (chan)
          }  // for (chanUnderTest)




       }//pattern
    } //for boardregindx

    CSCDP96DiagUtil::dp96DiagReset( IC_RST_GLB, p_srv );
    //CSCDiagDisplayUtil2::printDiagSummery( brdResult, brdType, m_DCInterface );
          
   return(brdResult);
}  //CPeRegisterDataDiag

