
// CSCDtsTdrTrial.cpp
// Kurt Bunce Aug 11, 2008
// 
// A simple SMC task to try out the TDR engine
// 

#include "CSCDtsTdrTrial.h"
#include "CSCDPIN96LoggingTdrEngine.h"
#include "CSCAbortTestException.h"
#define SPE_CONTROLLER_REV2
#include "cd_pg.h"
#include <set>
#include <vector>
#include <map>
///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>
#include "TestIDRegistry_chk.h"

using namespace CSC::Diag;
// using namespace CSC::Diag::Dpin96;
using namespace Dpin96;

teDiagResult CSCDtsTdrTrial::Test ()
{
	teDiagResult result = keCalDiagNone;
    try {
	    initForAlltestRuns(false); 
        pDPIN96->loadAcCal();
        result = TryIt();
	    getParams();
	    if ( datalogFileP ) 
            { fclose(datalogFileP); datalogFileP = NULL ; }
    } 
    catch ( Diag::MaxFailAbortTestException e ) {
	;
    } 
    catch ( Diag::AbortTestException e ) {
	cleanup ( );
	return keCalDiagAborted;
    } 
    cleanup ( );
   /* m_strStrm << endl << " CSCDtsTdrTrial " 
	      << ( result == keCalDiagPass ? " Passed " : " Failed " )
	      << endl;
    m_displayUtil->logOutPut ( m_strStrm );*/
    return result;
}

int CSCDtsTdrTrial::runTask()
{
   ::teDiagResult result(keCalDiagPass);
   
   // Get Slot of the board being tested
   std::vector<int> vSlot;
   int iSlot;
   DiagSupportLib::GetTargetLocation(vSlot);

   if(vSlot.size() < 1)
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
       m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dlog->useRegistry(localRegistry);
   const char* taskName = "TDR Engine Test";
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
   if ((result == keCalDiagPass))  {
      return(keTR_PASSED);
   }
   else {
      return(keTR_FAILED);
   }
}

void CSCDtsTdrTrial::registerTask()
{
    // Register("TDR Engine Test",
          // keTSKTYPE_DIAGNOSTICS,
          // ((std::string(__FILE__) + std::string(__func__)).c_str()),
          // "REV000",
          // // description:
          // "Verify Operaation of the TDR Engine");
    // DeclareTargetType(csc::keInstrumentType_DPin96);
} 
teDiagResult CSCDtsTdrTrial::TryIt(void)
{
	const int id_gap = 10;
    CSCDPIN96LoggingTdrEngine engine (pDPIN96, this, -5e-9, 5e-9, const_cast<char *> ("Trial"));
    CSCLimitCheckingLogger 
        fwd(this, -10e-9, 0, const_cast<char *> ("nSec")),
        ref(this, -2e-9, 8e-9, const_cast<char *> ("nSec"));
    REAL val[96], vih = 2.0;
	engine.m_currentLevel = CSCDPIN96TdrEngine::TdrForwardEdge;

    engine.measure_both
        (cd_vplist.get(), val, CSCDPIN96TdrEngine::TdrForwardEdge, vih);
    teDiagResult result = engine.result();
    fwd.log(0, "Fwd\t\t\tAvg", cd_vplist.get(), val);
	engine.m_currentLevel = CSCDPIN96TdrEngine::TdrReflectedEdge;

    engine.measure_both
        (NULL, val, CSCDPIN96TdrEngine::TdrReflectedEdge, vih);
    ref.log(1000, "Reflect\t\t\tAvg", cd_vplist.get(), val);
    return fwd.result(ref.result(engine.result(result)));
}
CSCDtsTdrTrial::CSCDtsTdrTrial(void)
{
}
CSCDtsTdrTrial::~CSCDtsTdrTrial(void)
{
}
