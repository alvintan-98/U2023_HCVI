/**********************************************************************
 * Module:  CSCCheckBI.cpp
 *                                                                    
 * Author:  Ben White
 *          Copyright 2005, Credence Systems Corporation              
 *                                                                    
 * Purpose: DPIN96 BI health checker
 *                                                                    
 * Notes:
 *
 **********************************************************************/  
   
#define SPE_CONTROLLER_REV2

#include <iostream>
#include <sstream>
#include "chk_regm_test.h"
#include <stdio.h>
#include <stdlib.h>
#include "cd_pg.h"
   
#include "CSCCheckBI.h"

#include "PhxUtils.h"

///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>

using namespace std;
using namespace LTXC;

CSC::Diag::teDiagResult
CSCCheckBI::runTask(int slot, Core::InstrumentInfo const * instInfo)
{
   csc::UINT32 mcRev;
   CSC::Diag::teDiagResult result = CSC::Diag::keCalDiagPass;
   CSC::Diag::teDiagResult result1;
   CSC::Diag::teDiagResult result2;
   CSC::Diag::teDiagResult result3;

   // initialize temp_datalog.cpp functions.
   setDCInterface(m_DCInterface);

   // if (chk_pg_file_open() == ERROR)  {
   //    result = CSC::Diag::keCalDiagFail;
   //    return result;
   // }
   
      
      // Which instrument (device) to test?  Loop through all boards
      // in the testhead, and test those which are Dpin96 type.
   {
      {

	 pDPIN96 = new CSCDPIN96CardImp(instInfo, slot, "");
	 setSlot(slot);
	 //cout << "Running BI Health Checker for DPIN96 (slot) (" << slot << ")" << endl;
	 //m_DCInterface->spe_dlg_hdr(HDR1, "BI0 Registers");
	 pDPIN96->readPageDPIN96Reg(dpin96::Page_MemCtrl_0, A_MC_REV, mcRev);

	 PhxUtils::DmdBus_waitMicroSecDly(slot, 3000); //just in case for the instrument to come out of init 
	 
         //m_DCInterface->spe_dlg_hdr(HDR1, "--     BI0");
    unsigned int testID = 0;
	 result1 = check_bi0_central(IC0, testID);
	 PhxUtils::DmdBus_waitMicroSecDly(slot, 3000); //just in case for the instrument to come out of init 
	 result2 = check_bi0_alarm(testID);
	 result3 = check_bi0_psmon(testID);

         if ((result1 == CSC::Diag::keCalDiagFail) ||
             (result2 == CSC::Diag::keCalDiagFail) ||
             (result3 == CSC::Diag::keCalDiagFail))  {
             result = CSC::Diag::keCalDiagFail;
         }
	 
         delete pDPIN96;
	 pDPIN96 = 0;
      }
   } 
   // chk_pg_file_close();
   return result;
}

CSC::Diag::teDiagResult
CSCCheckBI::check_bi0_central(unsigned int chipID, unsigned int &testID) 
{
   //chk_regm_cent(chipID, R_BI_PAGE, testID);
   chk_regm_cent(chipID, R_BI_TRG_ADD, testID);
   return(CSC::Diag::keCalDiagPass);
}


CSC::Diag::teDiagResult
CSCCheckBI::check_bi0_alarm(unsigned int &testID) 
{
   CSC::Diag::teDiagResult result = CSC::Diag::keCalDiagPass;
   stringstream sout;

   switch ( pDPIN96->getFeature()->getNumPowerSupplies() ) {
   case 13:
      result = check_bi0_alarm_rev3(testID);
      break;
   case 16:
      result = check_bi0_alarm_rev2(testID);
      break;
   default:
	  m_DCInterface->m_dlog->DLogTestMessage(1,"Unknown Power Supply Configuration");
      result = CSC::Diag::keCalDiagFail;
      break;
   }

   return(result);
}

// The BI_ALRM bits are real-time fault flags (they can reset
// themselves if the fault goes away).
// This version for use with DPIN96-2 boards & BI firmware 3.x.x.
CSC::Diag::teDiagResult
CSCCheckBI::check_bi0_alarm_rev2(unsigned int &testID) 
{
   CSC::Diag::teDiagResult result = CSC::Diag::keCalDiagPass;   
   stringstream sout;

   csc::UINT32 alarm;
   const int P13V = 0x0001;
   const int P9V = 0x0002;
   const int P7V = 0x0004;
   const int P3_3V = 0x0008;
   const int P2_5V = 0x0010;
   const int P2_0V = 0x0020;
   const int P1_8OHV = 0x0040;
   const int P1_8OLV = 0x0080;
   const int P1_5V = 0x0100;
   const int N3V = 0x0200;
   const int N12V = 0x0400;
   const int PS_FAULT_ENA = 0x0800;
   const int PS_FAULT_DIS = 0x1000;
   const int PS_FAULT_CLEAR = PS_FAULT_DIS;
   //const int PS_FAULT_FORCE = 0x2000;
   const int TEMP_SENSE1 = 0x00010000;
   const int TEMP_SENSE2 = 0x00020000;
   const int TEMP_SENSE3 = 0x00040000;
   const int TEMP_SENSE4 = 0x00080000;
   const int TEMP_FAULT_ENA = 0x00100000;
   const int TEMP_FAULT_DIS = 0x00200000;
   const int TEMP_FAULT_CLEAR = TEMP_FAULT_DIS;
   //const int TEMP_FAULT_FORCE = 0x00400000;

   //DCVLib::Trace(" Check Real-time Power Supply Fault bits (Rev 2).",
      //keDCTRACE_MODERATE);
      // Any page will get you to BI0.
      pDPIN96->readPageDPIN96Reg(dpin96::Page_MemCtrl_0, A_BI_ALRM, alarm);
   //sout << endl << "BI_ALRM data" << endl;
   //m_DCInterface->m_dlog->DLogTestMessage(1,"BI_ALRM data");
   
#  if (0)
   if ((alarm & PS_FAULT_ENA) != 0) {
	   m_DCInterface->m_dlog->DLogTestMessage(1,"BI_ALRM power faults are enabled.");
   }
   if ((alarm & TEMP_FAULT_ENA) != 0) {
	   m_DCInterface->m_dlog->DLogTestMessage(1,"BI_ALRM temp faults are enabled.");
   }
#  endif
   
   bool res = true;
   m_DCInterface->m_dlog->setTestID(testID + 1);
   res &= m_DCInterface->m_dlog->DLog(-1, "BI_ALRM", (alarm & P13V) == 0,
					   false, false, U_INT, "Real-time Power Supply Fault Bit +13V Power(Rev 2)",
					   DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   
   res &= m_DCInterface->m_dlog->DLog(-1, "BI_ALRM", (alarm & P9V) == 0,
					   false, false, U_INT, "Real-time Power Supply Fault Bit +9V Power(Rev 2)",
					   DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   
   res &= m_DCInterface->m_dlog->DLog(-1, "BI_ALRM", (alarm & P7V) == 0,
					   false, false, U_INT, "Real-time Power Supply Fault Bit +7V Power(Rev 2)",
					   DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   
   res &= m_DCInterface->m_dlog->DLog(-1, "BI_ALRM", (alarm & P3_3V) == 0,
					   false, false, U_INT, "Real-time Power Supply Fault Bit +3.3V Power(Rev 2)",
					   DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   
   res &= m_DCInterface->m_dlog->DLog(-1, "BI_ALRM", (alarm & P2_5V) == 0,
					   false, false, U_INT, "Real-time Power Supply Fault Bit +2.5V Power(Rev 2)",
					   DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   
   res &= m_DCInterface->m_dlog->DLog(-1, "BI_ALRM", (alarm & P2_0V) == 0,
					   false, false, U_INT, "Real-time Power Supply Fault Bit +2V Power(Rev 2)",
					   DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   
   res &= m_DCInterface->m_dlog->DLog(-1, "BI_ALRM", (alarm & P1_8OHV) == 0,
					   false, false, U_INT, "Real-time Power Supply Fault Bit +1.8HV Power(Rev 2)",
					   DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   
   res &= m_DCInterface->m_dlog->DLog(-1, "BI_ALRM", (alarm & P1_8OLV) == 0,
					   false, false, U_INT, "Real-time Power Supply Fault Bit +1_8LV Power(Rev 2)",
					   DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   
   res &= m_DCInterface->m_dlog->DLog(-1, "BI_ALRM", (alarm & P1_5V) == 0,
					   false, false, U_INT, "Real-time Power Supply Fault Bit +1.5V Power(Rev 2)",
					   DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   
   res &= m_DCInterface->m_dlog->DLog(-1, "BI_ALRM", (alarm & N3V) == 0,
					   false, false, U_INT, "Real-time Power Supply Fault Bit -3V Power(Rev 2)",
					   DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   
   res &= m_DCInterface->m_dlog->DLog(-1, "BI_ALRM", (alarm & N12V) == 0,
					   false, false, U_INT, "Real-time Power Supply Fault Bit -12V Power(Rev 2)",
					   DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   
   res &= m_DCInterface->m_dlog->DLog(-1, "BI_ALRM", (alarm & TEMP_SENSE1) != 0,
					   false, false, U_INT, "Real-time Power Supply Fault Bit Temperature Sensor 1(Rev 2)",
					   DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   
   res &= m_DCInterface->m_dlog->DLog(-1, "BI_ALRM", (alarm & TEMP_SENSE2) != 0,
					   false, false, U_INT, "Real-time Power Supply Fault Bit Temperature Sensor 2(Rev 2)",
					   DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   
   res &= m_DCInterface->m_dlog->DLog(-1, "BI_ALRM", (alarm & TEMP_SENSE3) != 0,
					   false, false, U_INT, "Real-time Power Supply Fault Bit Temperature Sensor 3(Rev 2)",
					   DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   
   res &= m_DCInterface->m_dlog->DLog(-1, "BI_ALRM", (alarm & TEMP_SENSE4) != 0,
					   false, false, U_INT, "Real-time Power Supply Fault Bit Temperature Sensor 4(Rev 2)",
					   DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   
   res ? : result = CSC::Diag::keCalDiagFail;

   testID = m_DCInterface->m_dlog->getTestID() - 1;
   /*if ((alarm & P13V) == 0) {
      sout << getSlotStr() << " BI reports +13V Power Fault." << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((alarm & P9V) == 0) {
      sout << getSlotStr() << " BI reports +9V Power Fault." << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((alarm & P7V) == 0) {
      sout << getSlotStr() << " BI reports +7V Power Fault." << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((alarm & P3_3V) == 0) {
      sout << getSlotStr() << " BI reports +3.3V Power Fault." << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((alarm & P2_5V) == 0) {
      sout << getSlotStr() << " BI reports +2.5V Power Fault." << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((alarm & P2_0V) == 0) {
      sout << getSlotStr() << " BI reports +2.0V Power Fault." << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((alarm & P1_8OHV) == 0) {
      sout << getSlotStr() << " BI reports +1.8OHV Power Fault." << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((alarm & P1_8OLV) == 0) {
      sout << getSlotStr() << " BI reports +1.8OLV Power Fault." << " *FAIL * " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((alarm & P1_5V) == 0) {
      sout << getSlotStr() << " BI reports +1.5V Power Fault." << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((alarm & N3V) == 0) {
      sout << getSlotStr() << " BI reports -3V Power Fault." << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((alarm & N12V) == 0) {
      sout << getSlotStr() << " BI reports -12V Power Fault." << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((alarm & TEMP_SENSE1) != 0) {
      sout << getSlotStr() << " BI reports Temperature Fault - Sensor 1."
	 << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((alarm & TEMP_SENSE2) != 0) {
      sout << getSlotStr() << " BI reports Temperature Fault - Sensor 2."
	 << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((alarm & TEMP_SENSE3) != 0) {
      sout << getSlotStr() << " BI reports Temperature Fault - Sensor 3."
	 << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((alarm & TEMP_SENSE4) != 0) {
      sout << getSlotStr() << " BI reports Temperature Fault - Sensor 4."
	 << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }*/
   //sout << getSlotStr() << " Clearing BI power fault flags." << endl;
   pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_0, A_BI_ALRM,
			    PS_FAULT_CLEAR);
   //sout << getSlotStr() << " Clearing BI temp fault flags." << endl;
   pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_0, A_BI_ALRM,
			    TEMP_FAULT_CLEAR);

   /*DCVLib::LogMessage(sout.str().c_str(),
      (result==CSC::Diag::keCalDiagPass) ? keDCLOG_PASS : keDCLOG_FAIL );
   sout.str("");*/
   //m_DCInterface->LogMessage(1,sout);
   return(result);
}

// The BI_ALRM bits are real-time fault flags (they can reset
// themselves if the fault goes away).
// This version for use with DPIN96-3 boards & BI firmware 4.x.x.
CSC::Diag::teDiagResult
CSCCheckBI::check_bi0_alarm_rev3(unsigned int &testID) 
{
   CSC::Diag::teDiagResult result = CSC::Diag::keCalDiagPass;
   stringstream sout;

   csc::UINT32 alarm;
   const int P13V   = 0x0001;
   const int P10_5V = 0x0002;
   const int P7V    = 0x0004;
   const int P3_3V  = 0x0008;
   const int P1_8V  = 0x0010;
   const int P1_2V  = 0x0020;
   const int N3V    = 0x0040;
   const int N9V    = 0x0080;
   const int PS_FAULT_ENA = 0x0800;
   const int PS_FAULT_DIS = 0x1000;
   const int PS_FAULT_CLEAR = PS_FAULT_DIS;
   //const int PS_FAULT_FORCE = 0x2000;
   const int TEMP_SENSE1 = 0x00010000;
   const int TEMP_SENSE2 = 0x00020000;
   const int TEMP_SENSE3 = 0x00040000;
   const int TEMP_SENSE4 = 0x00080000;
   const int TEMP_FAULT_ENA = 0x00100000;
   const int TEMP_FAULT_DIS = 0x00200000;
   const int TEMP_FAULT_CLEAR = TEMP_FAULT_DIS;
   //const int TEMP_FAULT_FORCE = 0x00400000;

      // Any page will get you to BI0.
      pDPIN96->readPageDPIN96Reg(dpin96::Page_MemCtrl_0, A_BI_ALRM, alarm);
	  //sout << endl << "BI_ALRM data" << endl;
	  //m_DCInterface->m_dlog->DLogTestMessage(1,"BI_ALRM data");
	  
#if (0)
   if ((alarm & PS_FAULT_ENA) != 0) {
	   m_DCInterface->m_dlog->DLogTestMessage(1,"BI_ALRM power faults are enabled.");
   }
   if ((alarm & TEMP_FAULT_ENA) != 0) {
	   m_DCInterface->m_dlog->DLogTestMessage(1,"BI_ALRM temp faults are enabled.");
   }
#endif
   
   bool res = true;
   m_DCInterface->m_dlog->setTestID(testID + 1);
   res &= m_DCInterface->m_dlog->DLog(-1, "BI_ALRM", (alarm & P13V) == 0,
					   				  false, false, U_INT, "Real-time Power Supply Fault Bit +13V Power(Rev 3)",
									  DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   
   res &= m_DCInterface->m_dlog->DLog(-1, "BI_ALRM", (alarm & P10_5V) == 0,
									  false, false, U_INT, "Real-time Power Supply Fault Bit +10.5V Power(Rev 3)",
									  DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   
   res &= m_DCInterface->m_dlog->DLog(-1, "BI_ALRM", (alarm & P7V) == 0,
									  false, false, U_INT, "Real-time Power Supply Fault Bit +7V Power(Rev 3)",
									  DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   
   res &= m_DCInterface->m_dlog->DLog(-1, "BI_ALRM", (alarm & P3_3V) == 0,
									  false, false, U_INT, "Real-time Power Supply Fault Bit +3.3V Power(Rev 3)",
									  DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   
   res &= m_DCInterface->m_dlog->DLog(-1, "BI_ALRM", (alarm & P1_8V) == 0,
									  false, false, U_INT, "Real-time Power Supply Fault Bit +1.8V Power(Rev 3)",
									  DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   
   res &= m_DCInterface->m_dlog->DLog(-1, "BI_ALRM", (alarm & P1_2V) == 0,
									  false, false, U_INT, "Real-time Power Supply Fault Bit +1.2V Power(Rev 3)",
									  DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   
   res &= m_DCInterface->m_dlog->DLog(-1, "BI_ALRM", (alarm & N3V) == 0,
									  false, false, U_INT, "Real-time Power Supply Fault Bit -3V Power(Rev 3)",
									  DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   
   res &= m_DCInterface->m_dlog->DLog(-1, "BI_ALRM", (alarm & N9V) == 0,
									  false, false, U_INT, "Real-time Power Supply Fault Bit -9V Power(Rev 3)",
									  DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   
   res &= m_DCInterface->m_dlog->DLog(-1, "BI_ALRM", (alarm & TEMP_SENSE1) != 0,
									  false, false, U_INT, "Real-time Power Supply Fault Bit Temperature Sensor 1(Rev 3)",
									  DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   
   res &= m_DCInterface->m_dlog->DLog(-1, "BI_ALRM", (alarm & TEMP_SENSE2) != 0,
									  false, false, U_INT, "Real-time Power Supply Fault Bit Temperature Sensor 2(Rev 3)",
									  DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   
   res &= m_DCInterface->m_dlog->DLog(-1, "BI_ALRM", (alarm & TEMP_SENSE3) != 0,
									  false, false, U_INT, "Real-time Power Supply Fault Bit Temperature Sensor 3(Rev 3)",
									  DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   
   res &= m_DCInterface->m_dlog->DLog(-1, "BI_ALRM", (alarm & TEMP_SENSE4) != 0,
									  false, false, U_INT, "Real-time Power Supply Fault Bit Temperature Sensor 4(Rev 3)",
									  DiagSupportLib::GetSlotNumber(), TR_NO_INT);

   testID = m_DCInterface->m_dlog->getTestID() - 1;
   
   res ? : result = CSC::Diag::keCalDiagFail;
   
   /*if ((alarm & P13V) == 0) {
      sout << getSlotStr() << " BI reports +13V Power Fault." << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((alarm & P10_5V) == 0) {
      sout << getSlotStr() << " BI reports +10.5V Power Fault." << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((alarm & P7V) == 0) {
      sout << getSlotStr() << " BI reports +7V Power Fault." << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((alarm & P3_3V) == 0) {
      sout << getSlotStr() << " BI reports +3.3V Power Fault." << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((alarm & P1_8V) == 0) {
      sout << getSlotStr() << " BI reports +1.8V Power Fault." << " *FAIL * " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((alarm & P1_2V) == 0) {
      sout << getSlotStr() << " BI reports +1.2V Power Fault." << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((alarm & N3V) == 0) {
      sout << getSlotStr() << " BI reports -3V Power Fault." << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((alarm & N9V) == 0) {
      sout << getSlotStr() << " BI reports -9V Power Fault." << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((alarm & TEMP_SENSE1) != 0) {
      sout << getSlotStr() << " BI reports Temperature Fault - Sensor 1."
	 << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((alarm & TEMP_SENSE2) != 0) {
      sout << getSlotStr() << " BI reports Temperature Fault - Sensor 2."
	 << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((alarm & TEMP_SENSE3) != 0) {
      sout << getSlotStr() << " BI reports Temperature Fault - Sensor 3."
	 << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((alarm & TEMP_SENSE4) != 0) {
      sout << getSlotStr() << " BI reports Temperature Fault - Sensor 4."
	 << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }*/
   
   //sout << getSlotStr() << " Clearing BI power fault flags." << endl;
   pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_0, A_BI_ALRM,
			    PS_FAULT_CLEAR);
   //sout << getSlotStr() << " Clearing BI temp fault flags." << endl;
   pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_0, A_BI_ALRM,
			    TEMP_FAULT_CLEAR);

   /*DCVLib::LogMessage(sout.str().c_str(),
      (result==CSC::Diag::keCalDiagPass) ? keDCLOG_PASS : keDCLOG_FAIL );
   sout.str("");*/
   //m_DCInterface->LogMessage(1,sout);
   return(result);
}


CSC::Diag::teDiagResult
CSCCheckBI::check_bi0_psmon(unsigned int &testID) 
{
   CSC::Diag::teDiagResult result = CSC::Diag::keCalDiagPass;
   stringstream sout;

   switch ( pDPIN96->getFeature()->getNumPowerSupplies() ) {
   case 13:
      result = check_bi0_psmon_rev3(testID);
      break;
   case 16:
      result = check_bi0_psmon_rev2(testID);
      break;
   default:
      m_DCInterface->LogMessage("Unknown Power Supply Configuration\n",
         keDCLOG_FAIL );
      result = CSC::Diag::keCalDiagFail;
      break;
   }

   return(result);
}

// Read the power supply fault bits in BI_LB_CHK_LATCH.
// Any bit == 0 means a fault was detected (latched).
// Writing any data to the register clears all fault flags.
// Once set, the BI_LB_CHK_LATCH flags stay set until cleared
// by the CPU.
// This version for use with DPIN96-2 boards & BI firmware 3.x.x.
CSC::Diag::teDiagResult
CSCCheckBI::check_bi0_psmon_rev2(unsigned int &testID) 
{
   CSC::Diag::teDiagResult result = CSC::Diag::keCalDiagPass;
   stringstream sout;

   csc::UINT32 fault;
   const unsigned int P13V = 0x0001;
   const unsigned int P9V = 0x0002;
   const unsigned int P7V = 0x0004;
   const unsigned int P3_3V = 0x0008;
   const unsigned int P2_5V = 0x0010;
   const unsigned int P2_0V = 0x0020;
   const unsigned int P1_8OHV = 0x0040;
   const unsigned int P1_8OLV = 0x0080;
   const unsigned int P1_5V = 0x0100;
   const unsigned int N3V = 0x0200;
   const unsigned int N12V = 0x0400;

   //DCVLib::Trace(" Check Latched Power Supply Fault bits (Rev 2).",
      //keDCTRACE_MODERATE);   
   
      // Any page will get you to BI0.
      pDPIN96->readPageDPIN96Reg(dpin96::Page_MemCtrl_0, A_BI_LB_CHK_LTCH, fault);
      // Logic sense of fault bits is inverted.  Only 11 LSB's matter.
      fault = fault & 0x07FF;
      fault = ~fault;
   //sout << endl << "A_BI_LB_CHK_LTCH data" << endl;
	  
	  bool res = true;
	  m_DCInterface->m_dlog->setTestID(testID + 1);
	  res &= m_DCInterface->m_dlog->DLog(-1, "A_BI_LB_CHK_LTCH", (fault & P13V) == P13V,
										 false, false, U_INT, "Latched Power Supply Fault Bit +13V Power(Rev 2)",
										 DiagSupportLib::GetSlotNumber(), TR_NO_INT);
	  
	  res &= m_DCInterface->m_dlog->DLog(-1, "A_BI_LB_CHK_LTCH", (fault & P9V) == P9V,
										 false, false, U_INT, "Latched Power Supply Fault Bit +9V Power(Rev 2)",
										 DiagSupportLib::GetSlotNumber(), TR_NO_INT);
	  
	  res &= m_DCInterface->m_dlog->DLog(-1, "A_BI_LB_CHK_LTCH", (fault & P7V) == P7V,
										 false, false, U_INT, "Latched Power Supply Fault Bit +7V Power(Rev 2)",
										 DiagSupportLib::GetSlotNumber(), TR_NO_INT);
	  
	  res &= m_DCInterface->m_dlog->DLog(-1, "A_BI_LB_CHK_LTCH", (fault & P3_3V) == P3_3V,
										 false, false, U_INT, "Latched Power Supply Fault Bit +3.3V Power(Rev 2)",
										 DiagSupportLib::GetSlotNumber(), TR_NO_INT);
	  
	  res &= m_DCInterface->m_dlog->DLog(-1, "A_BI_LB_CHK_LTCH", (fault & P2_5V) == P2_5V,
										 false, false, U_INT, "Latched Power Supply Fault Bit +2.5V Power(Rev 2)",
										 DiagSupportLib::GetSlotNumber(), TR_NO_INT);
	  
	  res &= m_DCInterface->m_dlog->DLog(-1, "A_BI_LB_CHK_LTCH", (fault & P2_0V) == P2_0V,
										 false, false, U_INT, "Latched Power Supply Fault Bit +2.0V Power(Rev 2)",
										 DiagSupportLib::GetSlotNumber(), TR_NO_INT);
	  
	  res &= m_DCInterface->m_dlog->DLog(-1, "A_BI_LB_CHK_LTCH", (fault & P1_8OHV) == P1_8OHV,
										 false, false, U_INT, "Latched Power Supply Fault Bit +1.80HV Power(Rev 2)",
										 DiagSupportLib::GetSlotNumber(), TR_NO_INT);
	  
	  res &= m_DCInterface->m_dlog->DLog(-1, "A_BI_LB_CHK_LTCH", (fault & P1_8OLV) == P1_8OLV,
										 false, false, U_INT, "Latched Power Supply Fault Bit +1.80LV Power(Rev 2)",
										 DiagSupportLib::GetSlotNumber(), TR_NO_INT);
	  
	  res &= m_DCInterface->m_dlog->DLog(-1, "A_BI_LB_CHK_LTCH", (fault & P1_5V) == P1_5V,
										 false, false, U_INT, "Latched Power Supply Fault Bit +1.5V Power(Rev 2)",
										 DiagSupportLib::GetSlotNumber(), TR_NO_INT);
	  
	  res &= m_DCInterface->m_dlog->DLog(-1, "A_BI_LB_CHK_LTCH", (fault & N3V) == N3V,
										 false, false, U_INT, "Latched Power Supply Fault Bit -3V Power(Rev 2)",
										 DiagSupportLib::GetSlotNumber(), TR_NO_INT);
	  
	  res &= m_DCInterface->m_dlog->DLog(-1, "A_BI_LB_CHK_LTCH", (fault & N12V) == N12V,
										 false, false, U_INT, "Latched Power Supply Fault Bit -12V Power(Rev 2)",
										 DiagSupportLib::GetSlotNumber(), TR_NO_INT);
	  
	  res ? : result = CSC::Diag::keCalDiagFail;

   testID = m_DCInterface->m_dlog->getTestID() - 1;
	  
   /*if ((fault & P13V) == P13V) {
      sout << getSlotStr() << " BI reports +13V Power Fault." << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((fault & P9V) == P9V) {
      sout << getSlotStr() << " BI reports +9V Power Fault." << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((fault & P7V) == P7V) {
      sout << getSlotStr() << " BI reports +7V Power Fault." << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((fault & P3_3V) == P3_3V) {
      sout << getSlotStr() << " BI reports +3.3V Power Fault." << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((fault & P2_5V) == P2_5V) {
      sout << getSlotStr() << " BI reports +2.5V Power Fault." << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((fault & P2_0V) == P2_0V) {
      sout << getSlotStr() << " BI reports +2.0V Power Fault." << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((fault & P1_8OHV) == P1_8OHV) {
      sout << getSlotStr() << " BI reports +1.8OHV Power Fault." << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((fault & P1_8OLV) == P1_8OLV) {
      sout << getSlotStr() << " BI reports +1.8OLV Power Fault." << " *FAIL * " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((fault & P1_5V) == P1_5V) {
      sout << getSlotStr() << " BI reports +1.5V Power Fault." << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((fault & N3V) == N3V) {
      sout << getSlotStr() << " BI reports -3V Power Fault." << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((fault & N12V) == N12V) {
      sout << getSlotStr() << " BI reports -12V Power Fault." << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }*/

   /*DCVLib::LogMessage(sout.str().c_str(),
      (result==CSC::Diag::keCalDiagPass) ? keDCLOG_PASS : keDCLOG_FAIL );
   sout.str("");*/
   //m_DCInterface->LogMessage(1,sout);

   //DCVLib::Trace(" Clearing BI_LB_CHK_LTCH power fault flags.",
      //keDCTRACE_MODERATE);
   pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_0, A_BI_LB_CHK_LTCH, 1);

   return(result);
}


// Read the power supply fault bits in BI_LB_CHK_LATCH.
// Any bit == 0 means a fault was detected (latched).
// Writing any data to the register clears all fault flags.
// Once set, the BI_LB_CHK_LATCH flags stay set until cleared
// by the CPU.
// This version for use with DPIN96-3 boards & BI firmware 4.x.x.
CSC::Diag::teDiagResult
CSCCheckBI::check_bi0_psmon_rev3(unsigned int &testID) 
{
   CSC::Diag::teDiagResult result = CSC::Diag::keCalDiagPass;
   stringstream sout;

   csc::UINT32 fault;
   const unsigned int P13V   = 0x0001;
   const unsigned int P10_5V = 0x0002;
   const unsigned int P7V    = 0x0004;
   const unsigned int P3_3V  = 0x0008;
   const unsigned int P1_8V  = 0x0010;
   const unsigned int P1_2V  = 0x0020;
   const unsigned int N3V    = 0x0040;
   const unsigned int N9V    = 0x0080;

      // Any page will get you to BI0.
      pDPIN96->readPageDPIN96Reg(dpin96::Page_MemCtrl_0, A_BI_LB_CHK_LTCH, fault);
      // Logic sense of fault bits is inverted.  Only 11 LSB's matter.
      fault = fault & 0x07FF;
      fault = ~fault;
   //sout << endl << "A_BI_LB_CHK_LTCH data" << endl;
   
   bool res = true;
   m_DCInterface->m_dlog->setTestID(testID + 1);
   res &= m_DCInterface->m_dlog->DLog(-1, "A_BI_LB_CHK_LTCH", (fault & P13V) == P13V,
									  false, false, U_INT, "Latched Power Supply Fault Bit +13V Power(Rev 3)",
									  DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   
   res &= m_DCInterface->m_dlog->DLog(-1, "A_BI_LB_CHK_LTCH", (fault & P10_5V) == P10_5V,
									  false, false, U_INT, "Latched Power Supply Fault Bit +10.5V Power(Rev 3)",
									  DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   
   res &= m_DCInterface->m_dlog->DLog(-1, "A_BI_LB_CHK_LTCH", (fault & P7V) == P7V,
									  false, false, U_INT, "Latched Power Supply Fault Bit +7V Power(Rev 3)",
									  DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   
   res &= m_DCInterface->m_dlog->DLog(-1, "A_BI_LB_CHK_LTCH", (fault & P3_3V) == P3_3V,
									  false, false, U_INT, "Latched Power Supply Fault Bit +3.3V Power(Rev 3)",
									  DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   
   res &= m_DCInterface->m_dlog->DLog(-1, "A_BI_LB_CHK_LTCH", (fault & P1_8V) == P1_8V,
									  false, false, U_INT, "Latched Power Supply Fault Bit +1.8V Power(Rev 3)",
									  DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   
   res &= m_DCInterface->m_dlog->DLog(-1, "A_BI_LB_CHK_LTCH", (fault & P1_2V) == P1_2V,
									  false, false, U_INT, "Latched Power Supply Fault Bit +1.2V Power(Rev 3)",
									  DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   
   res &= m_DCInterface->m_dlog->DLog(-1, "A_BI_LB_CHK_LTCH", (fault & N3V) == N3V,
									  false, false, U_INT, "Latched Power Supply Fault Bit -3V Power(Rev 3)",
									  DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   
   res &= m_DCInterface->m_dlog->DLog(-1, "A_BI_LB_CHK_LTCH", (fault & N9V) == N9V,
									  false, false, U_INT, "Latched Power Supply Faulyt Bit -9V Power(Rev 3)",
									  DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   
   res ? : result = CSC::Diag::keCalDiagFail;

   testID = m_DCInterface->m_dlog->getTestID() - 1;
   
   /*if ((fault & P13V) == P13V) {
      sout << getSlotStr() << " BI reports +13V Power Fault." << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((fault & P10_5V) == P10_5V) {
      sout << getSlotStr() << " BI reports +10.5V Power Fault." << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((fault & P7V) == P7V) {
      sout << getSlotStr() << " BI reports +7V Power Fault." << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((fault & P3_3V) == P3_3V) {
      sout << getSlotStr() << " BI reports +3.3V Power Fault." << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((fault & P1_8V) == P1_8V) {
      sout << getSlotStr() << " BI reports +1.8V Power Fault." << " *FAIL * " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((fault & P1_2V) == P1_2V) {
      sout << getSlotStr() << " BI reports +1.2V Power Fault." << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((fault & N3V) == N3V) {
      sout << getSlotStr() << " BI reports -3V Power Fault." << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }
   if ((fault & N9V) == N9V) {
      sout << getSlotStr() << " BI reports -9V Power Fault." << " *FAIL* " << endl;
      result = CSC::Diag::keCalDiagFail;
   }*/

   /*DCVLib::LogMessage(sout.str().c_str(),
      (result==CSC::Diag::keCalDiagPass) ? keDCLOG_PASS : keDCLOG_FAIL );
   sout.str("");*/
   //m_DCInterface->LogMessage(1,sout);

   //DCVLib::Trace(" Clearing BI_LB_CHK_LTCH power fault flags.",
      //keDCTRACE_MODERATE);
   pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_0, A_BI_LB_CHK_LTCH, 1);

   return(result);
}


