#include <iostream>
#include <stdlib.h>
#include <vector>
#include <string>
#include <math.h>


#include <map>
#include <set>
#include <time.h>
#include <unistd.h>
#include <sys/time.h>
#include <cstring>



#include "temp_datalog2.h"
#include "CrashSMC.h"
#include "CSCDibuDiagBaseClass.h"
#include <fstream>                           //    file stream
#include <sstream>
#define SPE_CONTROLLER_REV2
//#include "/vobs/dmd/system/include/diags/dpin96/temp_datalog.h"
///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>



//------------------------------------------------------------------------------
//
using namespace csc;
using namespace std;
using namespace CSC::Services;
using namespace CSC::DMD;
using namespace CSC::Diag;
using namespace Dpin96 ;
using namespace csc_rt ;
using namespace CSC::Services::Dibu;
using namespace CSC::Diag::Dibu;

// static double Period = 800e-9;
//------------------------------------------------------------------------------
//
//static unsigned int MdataOne[] = {
//   //[0:31] [32:63]     [64:95] [96:127]    [128:159]   [160:191]   [192:223]
//   //fset,tset  parameter   FP bits      w3          w4          w5          w6
//   //STIL TAG           Opcode
//    0x00000000, 0x00000000, 0xFFFF0000, 0xFFFFFFFF, 0x00000000, 0x00000000, 0x00000000,
//      //this does incr and brings '1' to M port for all chans
//};


//------------------------------------------------------------------------------
//
CrashSMC::CrashSMC  ( )
{

}

CrashSMC::~CrashSMC ( )
{

}


//int
//CSCDTSDriveDeSkew::loadTestVectors( unsigned int vmcStartAdrs )
//{
//    // set where we are loading the vector memory
//    setVectorMemoryStartAddress ( SigAllChannel, vmcStartAdrs );
//    // create the vector mmemory data
//    vector<unsigned long> vmcData( MdataOne[ 0 ], MdataOne[ 7 ] );
//    // load the data
//    for ( int i = 0 ; i < 20; ++i ) {
//    loadVectorMemory ( SigAllChannel, vmcData );
//    }
//    return 1;
//}

#define DIS_EDGE ((RtTgFmt)0x40)










teDiagResult 
CrashSMC::Test ()
{
	bool testPassed = true;
    try {
	    initForAlltestRuns(); 
	    if ( datalogFileP ) 
            { fclose(datalogFileP); datalogFileP = NULL ; }
    } catch ( Diag::MaxFailAbortTestException e ) {
	;
    } catch ( Diag::AbortTestException e ) {
	cleanup ( );
	return keCalDiagAborted;
    } 
    cleanup ( );
    m_strStrm << endl << " CSCDTSDriveDeSkew " 
	      << ( testPassed ? " Passed " : " Failed " )
	      << endl;
    m_displayUtil->logOutPut ( m_strStrm );
    return testPassed ? keCalDiagPass : keCalDiagFail;
}

int CrashSMC::runTask()
{
   ::teDiagResult result(keCalDiagPass);
   if(!GetTargetLocation(&iSlot))
   {
	   // React on missing slot information (theoretically, this cannot happen)
	   m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
	   m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   const char* taskName = "Crash Linux";
   m_dlog->DLogTestTitle(taskName);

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

void CrashSMC::registerTask()
{
    // Register("Crash Linux",
          // keTSKTYPE_DIAGNOSTICS,
          // ((std::string(__FILE__) + std::string(__func__)).c_str()),
          // "REV000",
          // // description:
          // "Running this on two DPIN's crashes Linux");
    // DeclareTargetType(keInstrumentType_DPin96);
} 

