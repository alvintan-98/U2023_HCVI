//*****************************************************************************
//
// $Workfile: CPmuBusLeakageTest.cpp $
//
//_____________________________________________________________________________
//
// Copyright(c) Credence Systems Inc. , 2007
//
// Version:    1.0
//
// Date:       June 13, 2007
//
// Author:     Cheng-Wei Lee  
//
// Description:   Test PMU bus leakage from Dout to Ext-Sense.
//
//_____________________________________________________________________________
//
// *********** WARNING *************
// This code is screwed up.  there is a more detailed warning below.
// KRB 7/26/2011

#include <iostream>
#include <cstring>
#include <stdlib.h>
#include <iomanip>
#include <string>
#include <unistd.h>
#include <math.h>

#include "CDiagDisplayUtil2.h"
#include "CDPin96BoardDiag.h"
#include "CDP96DiagUtil.h"
#include "PateDiag.h"
#include "CPmuBusLeakageTest.h"
#include "UtilImpl.h"

///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>
#include "TestIDRegistry_chk.h"

using namespace std;
using namespace dpin96;
using namespace csc;
using namespace pate;




 //CONSTRUCTOR
CSCPmuBusLeakageTest::CSCPmuBusLeakageTest(void)
{
    // Assume all resistor relays are disconnected to begin with.
    m_swRESstate = 0;

    p_srv = 0;
    
}

void CSCPmuBusLeakageTest::init(unsigned int slot)
{
   p_slot   = slot;

   if (p_srv) {
      delete p_srv;
   }

   p_MsgIf       = CSCMessageDriverInterface::getInstance();
   m_boardOffset = p_MsgIf->getSlotConfig(p_slot).get_m_sequence();

   //load services level object*  (not used for ADC test
   p_srv         = new CSCDPIN96CardImp(p_MsgIf->getInstInfoObj(p_slot), p_slot, " ");
}


//DESTRUCTOR
CSCPmuBusLeakageTest::~CSCPmuBusLeakageTest()
{

   if (p_srv){
      delete p_srv;
      p_srv = 0;
   }

}


void CSCPmuBusLeakageTest::registerTask()
{
    // Register("PMU Bus Leakage Test",
          // keTSKTYPE_DIAGNOSTICS,
          // ((std::string(__FILE__) + std::string(__func__)).c_str()),
          // "REV000",
          // // description:
          // "Find out the current leakage between Dout and Ext_Sense.");
    // DeclareTargetType(csc::keInstrumentType_DPin96);

}

int CSCPmuBusLeakageTest::runTask()
{
	unsigned int resultPass = 0;
   unsigned int resultFail = 0;

   int result1;
   // Get Slot of the board being tested
   std::vector<int> vSlot;

  DiagSupportLib::GetTargetLocation(vSlot);

   if(vSlot.size() < 1)
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
       m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dlog->useRegistry(localRegistry);
   m_dlog->DLogTestTitle("PMU Bus Leakage Test");
      for (int i = 0; i < vSlot.size();++ i) {
	   int iSlot = vSlot[i];
	   DiagSupportLib::SetSlotNumber(iSlot);

		   try {
			  this->init(iSlot);
			  result1 = this->runTest();
			  if (result1 == keTR_PASSED)
				  ++resultPass;
			  if (result1 == keTR_FAILED)
				++resultFail;


		   }   // try
		   catch (CSCErrorException  &e)  {
			 cerr << e.getMessage().c_str();
			 cerr << e.getInternalMessage().c_str();
		   }
		   catch (exception  &e)  {
			 cerr << e.what() << endl;
		   }
	  }
		if ((resultFail + resultPass) != vSlot.size())
		  return keTR_ABORTED;
	  if (resultFail)
		  return keTR_FAILED;
	  else
		  return keTR_PASSED;

}


////////////////////////////////////////////////////////////////////////////////
//
// CSCPmuBusLeakageTest::runTest()
//
// Arguments:
//    INPUT:
//
//    OUTPUT:
//
// Return Value;
//
// Comments:
//
////////////////////////////////////////////////////////////////////////////////

int CSCPmuBusLeakageTest::runTest()
{
   const unsigned int NUM_ADC_SAMPLES = 10;

   int      brdResult = keTR_PASSED;    //set for initial PASS
   double   Vmeas;                      // measured voltage
   string   brdType;
   string   btype;
   char     slot[5];

   unsigned int allPinGrp = dpin96::SIG_SysAll;

  /* btype = "    ";
   sprintf(slot,   "s%-3lu", CSCPmuBusLeakageTest::p_slot);
   brdType = btype + slot;   //build name
   sout<< "Testing PPMU bus leakage" << " in slot "<< slot << "..."<< endl << endl;
   LogMessage(1,sout);
*/
  // sout << "Chan      Leakage      Pass/Fail" << endl;
   //sout << "====  ===============  =========" << endl;

   //
   // *****************************************************
   // 
   // *****************   Screwed up code!!!!!
   // *************** WARNING ******************
   // 
   // In order to test leakage, the driver needs to be disabled.  The line 
   // before this comment does that.  However, something inside the cleanup
   // function that is about to be called enables the driver again.
   // 
   // If you are about to fix this problem, you should also change the code
   // to test for leakage in both the force line and the sense line.
   // 
   // KRB 7/26/2011
   // 
   cleanup();

   p_srv->getpPate()->driverDisable(allPinGrp); //disable driver of all pins
   p_srv->setPPmuBankRelays(true, 0xFF);
   p_srv->setADCRelays(true, ANALOG_GND_TO_ADCIN);
   CSCUtilImpl::DMD_wait(0.1);
   p_srv->setPPmuBankRelays(false, 0xFF);
   p_srv->setADCRelays(false, ANALOG_GND_TO_ADCIN);
   CSCUtilImpl::DMD_wait(0.01);

   this->setCalResRelays(true, CAL_RES_1M_TO_SH);
   p_srv->setADCRelays(true, CAL_SH_TO_ADCIN);

   for (csc::UINT32 ch = 0; ch < DP96_MAX_PINS; ch++) {
       csc::UINT32      n;

       n = ch / 24;
       p_srv->setPPmuBankRelays(true, (1 << n));

       p_srv->loadPateDataByPin(ch, A_PE_PPMU_EXT_F_S, En_Ext_Force_Off |
                                                       En_Ext_Sense_On);

       CSCUtilImpl::DMD_wait(0.5);
       Vmeas = p_srv->cd_adcMeasVolt(NUM_ADC_SAMPLES);
       Vmeas /= 1.0e+6;
/*
       if (fabs(Vmeas) < 1.0E-8) {       // 10.0 nA
		   sout << "Leakage  " ;
           sout << " " << setw(2) << ch << "   ";
           if (Vmeas < 0.0) sout << "-";
           else             sout << " ";
		   sout << fabs(Vmeas);
           sout << setiosflags(ios_base::scientific) << setw(9)
                << fabs(Vmeas) << " A    PASS" << endl;
			LogMessage(1,sout);
		   
      }
       else {
           sout << " " << setw(2) << ch << "   ";
           if (Vmeas < 0.0) sout << "-";
           else             sout << " ";
           sout << setiosflags(ios_base::scientific) << setw(9)
                << fabs(Vmeas) << " A    FAIL" << endl;
		   LogFail(CSCPmuBusLeakageTest::p_slot, ch, 0, DiagSupportLib::GetExternalName(), sout);           
           brdResult = keTR_FAILED;
       }
	   */
       m_dlog->DLog(0, sout.str().c_str(), Vmeas , -1.0E-8,1.0E-8, U_A, "", DiagSupportLib::GetSlotNumber(), (int)ch);			   
			sout.clear();
			sout.str("");
       p_srv->loadPateDataByPin(ch, A_PE_PPMU_EXT_F_S, En_Ext_Force_Off |
                                                       En_Ext_Sense_Off);
       p_srv->setPPmuBankRelays(false, (1 << n));

   }

   this->setCalResRelays(false, CAL_RES_1M_TO_SH);
   p_srv->setADCRelays(false, CAL_SH_TO_ADCIN);

   cleanup();

   p_srv->getpPate()->driverEnable(allPinGrp);
  /* if (brdResult==keTR_PASSED) {
       sout << "Testing PPMU bus leakage" << " in slot "<< slot << "... Pass" << endl;
   }
   else {
       sout << "Testing PPMU bus leakage" << " in slot "<< slot << "... Fail" << endl;
   }
   LogMessage(1,sout);
*/
   return(brdResult);
}


void CSCPmuBusLeakageTest::cleanup(void)
{
   p_srv->init( m_boardOffset );
   CSCDP96DiagUtil::dp96DiagReset( IC_RST_GLB, p_srv );

   // Open the PATE Force and Sense switches
   p_srv->loadPateDataByBrdAll( A_PE_PPMU_EXT_F_S,
                                PPMU_EN_EXT_FORCE_DISABLE  |
                                PPMU_EN_EXT_SENSE_DISABLE  |
                                PPMU_SEL_EXT_SENSE_DISABLE |
                                PPMU_SEL_EXT_DAC );

   // Open all load resistors
   this->setCalResRelays(false, 0xFFFF);

   // Disable the PMU Monitor output (Hi-Z).
   p_srv->loadPateDataByBrdAll( A_PE_CENT_MNTR, PATE_MONITOR_OE_DISABLE);

   p_srv->loadPateDataByBrdAll( A_PE_PPMU_CFG, PATE_PPMU_DISABLE );

   // Disconnect all ADC mux inputs.
   p_srv->setADCRelays(false, 0xFFFFFFFF);
}

// The CSCDPIN96CardImp::setCalResRelays() function won't work in this
// diagnostic, because it automatically closes both force and sense
// relays to the resistor.  We need to control the relays individually.
bool CSCPmuBusLeakageTest::setCalResRelays(const bool state,
                                        csc::UINT32 whichResistors)
{
   csc::UINT32 whichRelays = 0x0;

   whichResistors &= 0xFFFF; // 16 available relays
   whichRelays     = whichResistors;
   m_swRESstate    = state ? (m_swRESstate | whichRelays) :
                             (m_swRESstate & ~whichRelays);
   p_srv->hardware_Busy(dpin96::HardwareBusy_CAL_R_CNTL);    
   p_srv->writePageDPIN96Reg(dpin96::Page_IC_0, A_ANS_ADC_CAL_RLY_CNTL,
                                                m_swRESstate);
   p_srv->hardware_Busy(dpin96::HardwareBusy_CAL_R_CNTL);    

   return true;
}
