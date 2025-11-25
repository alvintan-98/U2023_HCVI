//*****************************************************************************
//
// $Workfile: CPmuForceMeasureVoltage.cpp $
//
//_____________________________________________________________________________
//
// Copyright(c) Credence Systems Inc. , 2005
//
// Version:    1.0
//
// Date:       Sep 22, 2005
//
// Author:        B. White
//
// Description:   Test PMU bank relays and PATE PMU internal switches for
//                leakage current.  Algorithm description:  see bottom
//                of this source file.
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

#include "CPmuRelayLeakageTest.h"
#include "CDiagDisplayUtil2.h"
#include "CDPin96BoardDiag.h"
#include "CDP96DiagUtil.h"
#include "PateDiag.h"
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




 //CONSTRUCTOR
CSCPmuRelayLeakageTest::CSCPmuRelayLeakageTest(void)
{
    // Assume all resistor relays are disconnected to begin with.
    m_swRESstate = 0;

    p_srv = 0;
    
}

void CSCPmuRelayLeakageTest::init(unsigned int slot)
{
   p_slot   = slot;

   // I don't know which global variables may be impacted by following calls
   // that's why lets delete p_srv befor that. There is no necessity to reset it to 0 here.
   if(p_srv)
      delete p_srv;

   p_MsgIf = CSCMessageDriverInterface::getInstance();
   m_boardOffset = p_MsgIf->getSlotConfig(p_slot).get_m_sequence();

   //load services level object*  (not used for ADC test
   p_srv = new CSCDPIN96CardImp ( p_MsgIf->getInstInfoObj(p_slot), p_slot, " " );
   if ( p_srv->getFeature()->getisGoodADC() == 0 ){
	   m_dlog->DLogFailMessage( p_slot, 0, 0, DiagSupportLib::GetExternalName(), "Invalid Part Number or FPGA Revision\n" );
   }
}


//DESTRUCTOR
CSCPmuRelayLeakageTest::~CSCPmuRelayLeakageTest()
{

   if (p_srv){
      delete p_srv;
      p_srv = 0;
   }

}


void CSCPmuRelayLeakageTest::registerTask()
{
    // Register("PMU Relay Leakage Test",
          // keTSKTYPE_DIAGNOSTICS,
          // ((std::string(__FILE__) + std::string(__func__)).c_str()),
          // "REV000",
          // // description:
          // "Opens all PATE PMU internal switches, and closes one set of PMU bank relays at a time.  The PMU bank relay is connected to the ADC first through FH, then through SH, and ADC measurements are made.  Then, the 1M load resistor is connected to the PMU bus, and the measurements are repeated.");
    // DeclareTargetType(csc::keInstrumentType_DPin96);

}

int CSCPmuRelayLeakageTest::runTask()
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
   const char* taskName = "PMU Relay Leakage Test";
   m_dlog->DLogTestTitle(taskName);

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
// CSCPmuRelayLeakageTest::runTest()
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

int CSCPmuRelayLeakageTest::runTest()
{
   const unsigned int NUM_ADC_SAMPLES = 5;
   int      result = CSC::Diag::keCalDiagPass; //set for initial PASS
   int      brdResult = keTR_PASSED; //set for initial PASS
   unsigned int bankNum;
   double   Vmeas;   // measured voltage
   double   Vexpect;
   double   offsetErr;
   double   gainErr;
   //   double   highGB    = DP96_GUARD_BAND_HIGH ; //tempory!!!!!!!!!!!!!!!!!!!!!!!
   //   double   lowGB     = DP96_GUARD_BAND_LOW ;  //get real GB values from DIAG CONTROLLER settings
   int      hdrflag    = 0;
   //CSC::Diag::teUseCalValues      calValues;
   string   regName;
   string   btype;
   STI_UNITS unit = U_V;
   string   buf1;
   char     buf2[20];
   string   buf3;
   string   brdType;
   char     slot[5];
   string   busString;
   double guardBandHigh = 100.0;
   double guardBandLow  = 100.0;
   CSCDPIN96PlanetATE  diagPate;
   const int id_gap = 10;

   /***/


   ///////////////////////////////////////////////////////////////////
   ////// Determine if CalDiag or NO_CalDiag  should be run
   ////// The default is to run-with-cal values  (guardband = 100%)
   ////////////////////////////////////////////////////////////////////

   CSCDiagUtil3 util;
   /*calValues =*/ util.checkCalValues(p_srv, this);


   // Setup has much in common with cleanup, so we will setup by
   // calling the "cleanup" utility function.
   cleanup();

   // Discharge the cal bus -- momentarily short all PMU bank relays to Gnd.
   // Then, leave the gnd connection open.
   p_srv->setPPmuBankRelays(true, 0xFF);
   p_srv->setADCRelays(true, ANALOG_GND_TO_ADCIN);
   CSCUtilImpl::DMD_wait(0.1);
   p_srv->setPPmuBankRelays(false, 0xFF);
   p_srv->setADCRelays(false, ANALOG_GND_TO_ADCIN);
   CSCUtilImpl::DMD_wait(0.01);

   //build board information
  // sout<<endl<<" ==PMU Relay Leakage Diag"<<endl;
   btype = "      ";
   sprintf(slot,   "s%-3u", CSCPmuRelayLeakageTest::p_slot);//32_to_64_porting
   brdType = btype + slot;   //build name
   //sout<<"     Testing "<<btype<<" in slot "<<slot<<"..."<<endl;

   // Test first without, and then with, a 1M ohm load resistor.
   // Disable the no-load test, CSC00097630.    2006-09-18, BJW.
   for (unsigned int load=1; load<2; load++)  {

      if (load==0)  {
         this->setCalResRelays(false, 0xFFFF);
         sout << "No load resistors." << endl;
         // Empirical data show that the "float-to" voltage with no load
         // is about 2V, with a very wide deviation.
         Vexpect = 0.0;
         offsetErr = 4.0;   // +/- 1V
         gainErr   = 0.5;   // +/- 50%
      }
      else if (load==1)  {
         //this->setCalResRelays(true, 0x01);
         //sout << "Connecting 1M resistor to " << endl;
         // 1M resistor provides a Hi-R path to gnd, so Vexpect = 0.
         Vexpect = 0.0;
         // offsetErr = 0.1;    // +/- 0.1V    CR240982 requests to move error from 0.01 V to 0.1 V.
         gainErr   = 0.05;   // +/- 5%
      }
      CSCUtilImpl::DMD_wait(0.01);
   //   LogMessage(1,sout);

      // Test the cal Force High bus signal, then the cal Sense High bus sig.
	  // SPR 145417: Monitor bus leakage test is useless, remove it.
      for (unsigned int bus=0; bus<2 ; bus++)  {

         if (bus==0)  {
            // Connect PMU Force bus to ADC input.
            offsetErr = 20e-3; 
            busString = "FH";
            p_srv->setADCRelays(true, CAL_FH_TO_ADCIN);
            sout << "Measuring leakage thru PMUF bus" << endl;
            if (load==1)  {
               this->setCalResRelays(true, CAL_RES_1M_TO_FH);
               sout << "Connecting 1M resistor to FH." << endl;
            }
         }
         else if (bus==1)  {
            offsetErr = 20e-3; 
            busString = "SH";
            // Connect PMU Sense bus to ADC input.
            p_srv->setADCRelays(true, CAL_SH_TO_ADCIN);
            sout << "Measuring leakage thru PMUS bus" << endl;
            if (load==1)  {
               this->setCalResRelays(true, CAL_RES_1M_TO_SH);
               sout << "Connecting 1M resistor to SH." << endl;
            }
         }
         //LogMessage(1,sout);

         // 4 banks of PMU / Cal bus relays
         int bankCount = 4;
         for (bankNum=0; bankNum<bankCount; bankNum++)  {

            // Connect PMU relay bank 1 (chan 0...23) to Cal bus.
            // 1 = bank1, 2 = bank2, 4 = bank3, 8 = bank4
            p_srv->setPPmuBankRelays(true, (1 << bankNum));

            // Wait for charge to build up, then make ADC measurement.
            CSCUtilImpl::DMD_wait(0.5);
            Vmeas = p_srv->cd_adcMeasVolt(NUM_ADC_SAMPLES);

            buf1 =  "Bank";   //build name
            sprintf(buf2, "%-3u", bankNum);
            buf3 = buf1  + " ";

            if( 1 ) {
            regName = buf3 + busString;

               //*** compare result/Display
            result = CSCDiagDisplayUtil2::compareDcData2( bus ,
							  bankNum * 24,
							  regName,
							  unit,
							  Vexpect,
							  Vmeas,
							  guardBandHigh,
							  guardBandLow,
							  offsetErr,
							  gainErr,
							  hdrflag,
							  CSC::Diag::keUseCalYes, //calValues,
							  this );
	    
            //update fail info
            if (result != CSC::Diag::keCalDiagPass)
            {
               brdResult = keTR_FAILED;
            }
/*            int ret = ReportMsrmntResult((CSC::Diag::keCalDiagPass == result)
					 ? keTR_PASSED : keTR_FAILED);
            if (ret == keCMD_REPEAT_MEASUREMENT) {
                // Repeat last measurement ("Repeat" on "Pause on pass/fail"
                // or "Loop on pass/fail")
                bankNum--;
                Trace("Repeating the measurement\n", keDCTRACE_TERSE);

                continue;
            }
            else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
               string str = GetName();
               str += " Interrupted by User\n";
               Trace( str.c_str(), keDCTRACE_ALL);

               // Put the tester in a safe state and...
               brdResult = keTR_FAILED;
               CSCDiagDisplayUtil2::printDiagSummery(
                  (brdResult==keTR_PASSED) ? CSC::Diag::keCalDiagPass 
		  : CSC::Diag::keCalDiagFail, brdType, this );
               cleanup();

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
            } //if (1)

            // Open PMU bank relay(s).
            p_srv->setPPmuBankRelays(false, 0xFF);
         }    // for bankNum

         p_srv->setADCRelays(false, 0xFFFFFFFF);
         // Disconnect all load resistor(s).
         this->setCalResRelays(false, 0xFFFF);
      }    // for bus

      // Disconnect all load resistor(s).
      this->setCalResRelays(false, 0xFFFF);
   }    // for load

   cleanup();
  // CSCDiagDisplayUtil2::printDiagSummery(
    //  (brdResult==keTR_PASSED) ? CSC::Diag::keCalDiagPass : CSC::Diag::keCalDiagFail, brdType, this );

   return(brdResult);
}


void CSCPmuRelayLeakageTest::cleanup(void)
{
   p_srv->init( m_boardOffset );
   p_srv->setDriveModeHiZ( dpin96::SIG_SysAll );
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
   p_srv->loadPateDataByBrdAll( A_PE_CENT_MNTR,
     PATE_MONITOR_OE_DISABLE);

   p_srv->loadPateDataByBrdAll( A_PE_PPMU_CFG,
                                PATE_PPMU_DISABLE );

   // Disconnect all ADC mux inputs.
   p_srv->setADCRelays(false, 0xFFFFFFFF);
}

// The CSCDPIN96CardImp::setCalResRelays() function won't work in this
// diagnostic, because it automatically closes both force and sense
// relays to the resistor.  We need to control the relays individually.
bool CSCPmuRelayLeakageTest::setCalResRelays(const bool state,
   csc::UINT32 whichResistors)
{
   csc::UINT32 whichRelays = 0x0;
   whichResistors &= 0xFFFF; // 16 available relays
   #if 0
   for (unsigned int i=0; i<16; i++) {
      if (whichResistors & (1<<i))    whichRelays |= (0x1 << (i<<1));    
   }
   #endif
   whichRelays = whichResistors;
   m_swRESstate = state ? (m_swRESstate | whichRelays) : (m_swRESstate & ~whichRelays);
   p_srv->hardware_Busy(dpin96::HardwareBusy_CAL_R_CNTL);    
   p_srv->writePageDPIN96Reg(dpin96::Page_IC_0, A_ANS_ADC_CAL_RLY_CNTL, m_swRESstate);
   p_srv->hardware_Busy(dpin96::HardwareBusy_CAL_R_CNTL);    
   return true;
}



/*
High-level algorithm for the DPIN96 PMU bank relay leakage test.
  As of 2005-09-23

   1. Open the PMU extern force and sense switches for all channels
   2. Disable the PMU monitor output for all channels
   3. Open all 8 load resistor relays
      (be sure to add a 10 msec delay when opening / closing any relay).
   3.5  Momentarily connect the ADC Mux input to GND, to discharge the
        cal bus (wait perhaps 0.1 seconds).
   4. Connect the cal FH bus to the ADC input (and no other ADC inputs)
   5. Close PMU bank relay 1 (channels 0..23).  This connects the PMUF,
      PMUS, and MON lines.
      Delay for at least 0.5 seconds when opening / closing any of the
      PMU bank relays, to allow the leakage charge to build up.
   6. At this point, 24 channels (12 PATE devices) are connected to the
      ADC input, but all of the PMU circuits are disconnected internally.
   7. Make an ADC measurement.  The expect value is 0x4000, or 0.5V.
      I'm still not sure why.
   8. Open PMU bank relay 1, and close bank relay 2.
   9. Make an ADC measurement.  Again, the expect value is 0x4000.
  10. Repeat steps 8 and 9 for PMU bank relays 3 and 4.
  11. Connect the cal SH bus to the ADC input (and no other ADC inputs).
  12. Repeat steps 5 through 10.
  13. Connect the 1M resistor to cal FH (but not to cal SH).
  14. Connect cal FH to the ADC input.
  15. Repeat steps 5 through 10.
  16. Connect the 1M resistor to cal SH (but not to cal FH).
  17. Connect cal SH to the ADC input.
  18. Repeat steps 5 through 10.


I believe this test checks for leaky PMU bank relays and leaky PATE
internal switches, although it cannot identify the specific failing PATE
device.

Would it make sense to add an additional step to the test, where
an ADC measurement is made with all of the bank relays open?  Yes.


*/
