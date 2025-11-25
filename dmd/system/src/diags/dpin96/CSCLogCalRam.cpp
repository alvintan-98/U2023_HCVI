//
// CSCLogCalRam.cpp
// Kurt Bunce
// October 31, 2008
// 
// WE just want to dump the contents of Cal ram do a data log file
// so that we can compare calibration logs in Excel and make sure the data 
// makes it through the process.
// 

#include "CSCLogCalRam.h"
#include "CSCAbortTestException.h"
#define SPE_CONTROLLER_REV2
#include "cd_pg.h"
// #include "dcInterfaceDef.h"
///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>



using namespace CSC::Diag;
using namespace Dpin96;

CSCLogCalRam::CSCLogCalRam(void)
{
}
CSCLogCalRam::~CSCLogCalRam (void)
{
}


teDiagResult CSCLogCalRam::Test ()
{
	bool testPassed = true;
    try {
	    initForAlltestRuns(); 
        pDPIN96->loadAcCal();
        log_format("DH\t", RT_FMT_DH);
        log_format("DL\t", RT_FMT_DL);
        log_format("EH\t", RT_FMT_EH);
        log_format("EL\t", RT_FMT_EL);
	    // if ( datalogFileP )
        //     { fclose(datalogFileP); datalogFileP = NULL ; }
    } catch ( Diag::MaxFailAbortTestException e ) {
	;
    } catch ( Diag::AbortTestException e ) {
	cleanup ( );
	return keCalDiagAborted;
    } 
    cleanup ( );
    m_strStrm << endl << " CSCLogCalRam " 
	      << ( testPassed ? " Passed " : " Failed " )
	      << endl;
    m_displayUtil->logOutPut ( m_strStrm );
    return testPassed ? keCalDiagPass : keCalDiagFail;
}

int CSCLogCalRam::runTask()
{
   ::teDiagResult result(keCalDiagPass);
   if(!GetTargetLocation(&iSlot)) {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
       m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   const char* taskName = "Log Cal Ram";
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

void CSCLogCalRam::registerTask()
{
    // Register("Log Cal Ram",
          // keTSKTYPE_DIAGNOSTICS,
          // ((std::string(__FILE__) + std::string(__func__)).c_str()),
          // "REV000",
          // // description:
          // "Loads and DataLogs the contents of calibration RAM");
    // DeclareTargetType(csc::keInstrumentType_DPin96);
} 
void CSCLogCalRam::log_format (const char *fname, U32 fmt)
{
    log_edge (fname, "T1\t", fmt, T1);
    log_edge (fname, "T2\t", fmt, T2);
    log_edge (fname, "T3\t", fmt, T3);
    log_edge (fname, "T4\t", fmt, T4);
}
void CSCLogCalRam::log_edge (const char *fname, const char *ename, U32 fmt, RtTgEdge edge)
{
    RtAddress addr = edge2addr(edge);
    for (U32 j = 1; j <= smc_vplist[0]; ++j)
    {
        U32 chan = smc_vplist[j];
        pRT->w_rt_vp_set_vp(chan);
        REAL time =  pRT->w_K2readOffset (OMNI, addr, fmt & 0x3f ) / 51.2;
        std::stringstream os;
        os << fname << ename << chan << '\t' << time << "\tnSec\n";
        m_dlog->DLogTestMessage(1, os.str().c_str());
    }
}
