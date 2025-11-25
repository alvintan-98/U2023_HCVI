//*****************************************************************************
//
// $Workfile: CPEdieTest.cpp $
//
//_____________________________________________________________________________
//
// Copyright(c) Credence Systems Inc. , 2005
//
// Version:    1.0
//
// Date:       Oct 14, 2005
//
// Author:        B. White
//
// Description:   Check to see that all Planet ATE Pin Electronics chips
//                on the DPIN96 board are of the same type.  In other
//                words, all Venus1, or all Venus2.  It's called the
//                "die test," because it checks the value of the Venus
//                die ID register.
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

#include "VenusType.h"
#include "system/include/services/DPIN96CardImp.h"
#include "CPEdieTest.h"
#include "CDiagDisplayUtil2.h"
#include "CDPin96BoardDiag.h"         // DP96_MAX_PINS

///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>


#include "TestIDRegistry_chk.h"
//#include "DMDSetDcvDlog.h"

using namespace std;
using namespace dpin96;
using namespace csc;




 //CONSTRUCTOR
CSCPEdieTest::CSCPEdieTest(void)
{
    p_srv = 0;
}

void CSCPEdieTest::init(unsigned int slot)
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


}


//DESTRUCTOR
CSCPEdieTest::~CSCPEdieTest()
{

   if (p_srv){
      delete p_srv;
      p_srv = 0;
   }

}


void CSCPEdieTest::registerTask()
{
    // Register("PATE PE Type Test",
          // keTSKTYPE_DIAGNOSTICS,
          // ((std::string(__FILE__) + std::string(__func__)).c_str()),
          // "REV000",
          // // description:
          // "Check all 48 PATE Pin Electronics chips on the board, and make sure all are of the same type:  all Venus 1, or all Venus 2.  This diag does not check across multiple boards.");
    // DeclareTargetType(csc::keInstrumentType_DPin96);

}

int CSCPEdieTest::runTask()
{
   int result1;
   int resultPass = 0;
   int resultFail = 0;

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
   const char* taskName =  "PATE PE Type Test";
   m_dlog->DLogTestTitle( taskName ); 

   for (int i = 0; i < vSlot.size(); ++ i) {
       int iSlot = vSlot[i];

		DiagSupportLib::SetSlotNumber(iSlot);
   		try {

			this->init(iSlot);
			result1 = this->runTest();
			if (result1 == keTR_PASSED)
				++resultPass;
			else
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



int CSCPEdieTest::runTest()
{
   int                   brdResult = keTR_PASSED; //set for initial PASS
   bool                  pass;
   CSC::DMD::teVenusType venusType;
   CSC::DMD::teVenusType previousVenusType;
   string                regName;
   string                unit = "V";
   string                buf1;
   string                buf3;
   string                brdType;
   char                  slot[5];
   string                busString;
   CSCDPIN96PlanetATE    diagPate;
   unsigned int          chan;

   /***/





   // Discharge the cal bus -- momentarily short all PMU bank relays to Gnd.
   // Then, leave the gnd connection open.

   //build board information
   //sout<<endl<<" ==PATE PE Type Test";
   sprintf(slot,   "s%-3u", CSCPEdieTest::p_slot);//32_to_64_porting
   brdType = (string) slot;   //build name
   //sprintf(brdType, "s%lu", CSCPEdieTest::p_slot);
   //sout<<" for (slot) ("<<slot<<")."<<endl;
   //LogMessage(1,sout);
   
   int testID = 0;

   // Test first without, and then with, a 1M ohm load resistor.
   {

      // We choose channel 0 as the reference channel, against which
      // all the other channels are compared.
      venusType = p_srv->getVenusType(0).getType ( );
      /*sout << slot << " ch " << 0 ;
      sout << " Venus type = " 
      << CSC::DMD::VenusDieId::venusTypeToStr ( venusType ) << "   PASS ";
      sout << endl;
      LogMessage(1,sout);*/

      // Test the cal Force High bus signal, then the cal Sense High bus sig.
      {


         // Skip the first (reference) channel
         for (chan=1; chan<DP96_MAX_PINS; chan++)  {

            previousVenusType = venusType;
            venusType = p_srv->getVenusType(chan).getType ( );
            
			//sout << slot << " ch " << chan ;
            sout << " Venus type = " <<  CSC::DMD::VenusDieId::venusTypeToStr ( venusType ) << " ";
			char strChan[20];
			sprintf(strChan," ch-%d",chan);
			
			pass = 	m_dlog->DLog(testID,//Test ID
                                 sout.str().c_str(),	//Comment
                                 (venusType == previousVenusType),	//Value
                                 true,			//MinVal
                                 true,			//MaxVal
                                 U_INT,			//Unit
                                 strChan,			//Comment2
                                 DiagSupportLib::GetSlotNumber(),	//Slot
                                 chan);			//Chan

			if(!pass){
				brdResult = keTR_FAILED;
			}
			
			testID += 10;
			
			sout.str("");

            /*int ret = ReportMsrmntResult((pass == true) ? keTR_PASSED : keTR_FAILED);
            if (ret == keCMD_REPEAT_MEASUREMENT) {
                // Repeat last measurement ("Repeat" on "Pause on pass/fail"
                // or "Loop on pass/fail")
                chan--;
                Trace("Repeating the measurement\n", keDCTRACE_TERSE);

                continue;
            }
            else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
               string str = GetName();
               str += " Interrupted by User\n";
               Trace( str.c_str(), keDCTRACE_ALL);

               return keTR_ABORTED;
            }*/

			bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
			if (reset_pushed)
			{
				string str ( DiagSupportLib::GetExternalName() );
				str += " Interrupted by User\n";
                m_dlog->DLogFailMessage( CSCPEdieTest::p_slot, chan, 0, DiagSupportLib::GetExternalName(), 
											str.c_str() );

				return keTR_ABORTED;
			}

         }    // for chan

      }    // for bus

   }    // for load

   return(brdResult);
}



