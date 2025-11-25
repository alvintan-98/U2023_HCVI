/**********************************************************************
 * Module:	CSCAcCalDefault2Eeprom.cpp                                              
 *                                                                    
 * Author:	Ovi Chitayat 
 *		Copyright 2007, Credence Systems Corporation              
 *                                                                    
 * Purpose:	Debug Aid 
 *                                                                     
 * Notes:	
 *		
 **********************************************************************/

#include <iostream>
#include <math.h>


#include "temp_datalog2.h"
#include <string>
#include <map>
#define SPE_CONTROLLER_REV2
#include "CSCAbortTestException.h"
#include "map"
#include "CSCAcCalDefault2Eeprom.h"
// #include "LoadBoardAccalEeprom.h"
///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>


#include "TestIDRegistry_chk.h"

using namespace csc;
using namespace std;
using namespace CSC::Diag;
using namespace dpin96 ;
using namespace csc_rt ;

CSCAcCalDefault2Eeprom::CSCAcCalDefault2Eeprom()
{
}
CSCAcCalDefault2Eeprom::~CSCAcCalDefault2Eeprom()
{
}
static RtAddress addrs[] = {
	R_TG_CAL_RAM0,
	R_TG_CAL_RAM1,
	R_TG_CAL_RAM2,
	R_TG_CAL_RAM3
};

void CSCAcCalDefault2Eeprom::UpdateCharParams()
{
	///--- Default values are given from the "dcParams.xml" file
	///<SPR_128061> m_Drv value given in fail case does not equal to its default value
	if( !DiagSupportLib::GetCharParameter( "DrvInitCalRam", m_Drv ) )
		m_Drv = 0x400;
	///</SPR_128061>
	if( !DiagSupportLib::GetCharParameter( "ExpInitCalRam", m_Exp ) )
		m_Exp = 0x800;
	if( !DiagSupportLib::GetCharParameter( "HizInitCalRam", m_Hiz ) )
		m_Hiz = 975;
}

void
CSCAcCalDefault2Eeprom::setCalRam()
{
	pRT->w_rt_vp_set_vp(RT_VP_SYS_CH);
	for (int i = 0 ; i < 4 ; i++ )
	{
		pRT->w_K2writeOffset(OMNI, addrs[i], RT_FMT_DL, m_Drv);
		pRT->w_K2writeOffset(OMNI, addrs[i], RT_FMT_DL+64, m_Drv);
		pRT->w_K2writeOffset(OMNI, addrs[i], RT_FMT_DH, m_Drv);
		pRT->w_K2writeOffset(OMNI, addrs[i], RT_FMT_DH+64, m_Drv);
		pRT->w_K2writeOffset(OMNI, addrs[i], 0x3f & RT_FMT_EL, m_Exp);
		pRT->w_K2writeOffset(OMNI, addrs[i], 0x3f & RT_FMT_EL+64, m_Exp);
		pRT->w_K2writeOffset(OMNI, addrs[i], 0x3f & RT_FMT_EH, m_Exp);
		pRT->w_K2writeOffset(OMNI, addrs[i], 0x3f & RT_FMT_EH+64, m_Exp);
		pRT->w_K2writeOffset(OMNI, addrs[i], 0x3f & RT_FMT_OW, m_Exp);
		pRT->w_K2writeOffset(OMNI, addrs[i], 0x3f & RT_FMT_OW+64, m_Exp);
		pRT->w_K2writeOffset(OMNI, addrs[i], RT_FMT_DZ, m_Hiz);
		pRT->w_K2writeOffset(OMNI, addrs[i], RT_FMT_DZ+64, m_Hiz);
	}
}
bool
CSCAcCalDefault2Eeprom::do_set_defaults()
{

	bool status = true ;
	initForAlltestRuns();
	allPins = pDPIN96->getVPM()->getBoardAll();
	setCalRam(); //writes to HW
	save_deskew(RT_FMT_DH); //reads from HW to prime data structs 
	save_deskew(RT_FMT_DL);
	save_deskew(RT_FMT_EH);
	save_deskew(RT_FMT_EL);
	save_deskew(RT_FMT_OW);
	save_deskew(RT_FMT_DZ); // this has to stay last, DZ call triggers
				//computation of other composite cal value
	CSC::DMD::VenusDieId dieID = pDPIN96->getVenusType ( 0 );
	pDPIN96->setAcCalVenusType ( dieID. getDieId ( ) );
	pDPIN96->setAcCalibratedState ( true );
	pDPIN96->saveAcCalibrationData();
	writeCalDataToDisk();
        return status ;
}

teDiagResult 
CSCAcCalDefault2Eeprom::Test ()
{
	bool testPassed = true;
    try {
	   testPassed = do_set_defaults();
    } catch ( Diag::MaxFailAbortTestException e ) {
	;
    } catch ( Diag::AbortTestException e ) {
	cleanup ( );
	return keCalDiagAborted;
    } 
    cleanup ( );
    /*m_strStrm << endl << " CSCAcCalDefault2Eeprom " 
	      << ( testPassed ? " Passed " : " Failed " )
	      << endl;
    m_displayUtil->logOutPut ( m_strStrm );*/
	
    return testPassed ? keCalDiagPass : keCalDiagFail;
}

int CSCAcCalDefault2Eeprom::runTask()
{
   ::teDiagResult result(keCalDiagPass);
   // Get Slot of the board being tested
   std::vector<int> vSlot;
   int iSlot;
   DiagSupportLib::GetTargetLocation(vSlot);
   UpdateCharParams();
   if(vSlot.size() < 1)
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
       m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dlog->useRegistry(localRegistry);
   const char* taskName = "Write Default AC Cal Values to Eeprom";
   m_dlog->DLogTestTitle(taskName);

   // TODO: this onliy visits the first slot. Need to iterate over all
   // user-selected slots. 
   iSlot = vSlot[0];
   DiagSupportLib::SetSlotNumber(iSlot);

   setDCInterface(this) ;
   try {
      Dpin96_init(iSlot, 0);   // gets a board handle for slot:mod and hooks
      result = Test();
      Diag_cleanup();
   } 
   catch (CSCErrorException  &e)  {
     cerr << e.getMessage().c_str();
     cerr << e.getInternalMessage().c_str();
   }
   m_dlog->DLog(0, "", result, keCalDiagPass, keCalDiagPass , U_NULL, "", DiagSupportLib::GetSlotNumber(), -1); 
   if ((result == keCalDiagPass))  {
      return(keTR_PASSED);
   }
   else {
      return(keTR_FAILED);
   }
}

void CSCAcCalDefault2Eeprom::registerTask()
{
//    Register("Write Default AC Cal Values to Eeprom",
//          keTSKTYPE_DIAGNOSTICS,
//          ((std::string(__FILE__) + std::string(__func__)).c_str()),
//          "REV000",
//          // description:
//          "Sets Ac Cal Values in Eeprom to default for debug");
//    DeclareTargetType(keInstrumentType_DPin96);
}
