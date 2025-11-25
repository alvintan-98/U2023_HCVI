/*  
   Copyright(C) LTX 2006
                 ALL RIGHTS RESERVED
  
   Module:       EVe_MSDDebugSupport.cxx
   Created:      Ravi Kant - Jun 29, 2006
   
   History:
*/

#include <etic/EVe_MSDDebugSupport.hxx>

// *****************************************************************************
#if !defined(TPA)
#include <etic/EVe_MSDIPatternBurst.hxx>
#include <RunTimeData.hxx>
#include <PatternDebug.hxx>
#include <TestProg_Stage3.hxx>
#include <EVm_PatternInterface.hxx>
#include "UTLErrorHandler.hxx"


#include <UTL_ModelInterface.h>

class UTL_UnisonMsdiDebugExec {
    public:
	UTL_UnisonMsdiDebugExec(boolean collect_only = FALSE);
	~UTL_UnisonMsdiDebugExec();

    boolean Execute(const EV_Pgid &pgid, int segid, int site, UTL_DebugToolCmd cmd, EVD_FailData *fail_rec, EVD_ExecStatus *exec_rec, volatile boolean *abort_flag);
    private:
	boolean CollectOnly;
	boolean Res;

	UTL_UnisonMsdiDebugExec(const UTL_UnisonMsdiDebugExec &);
	UTL_UnisonMsdiDebugExec &operator = (const UTL_UnisonMsdiDebugExec &);
};

UTL_UnisonMsdiDebugExec::
UTL_UnisonMsdiDebugExec(boolean collect_only) : Res(FALSE), CollectOnly(collect_only)
{
}

UTL_UnisonMsdiDebugExec::
~UTL_UnisonMsdiDebugExec()
{
}

//---------------------------------------------------------------------------------------------------
// Execute for PatternDebug to collect pattern data and fails data from the hardware.
//---------------------------------------------------------------------------------------------------
boolean UTL_UnisonMsdiDebugExec::
Execute(const EV_Pgid &pgid, int segid, int site, UTL_DebugToolCmd cmd, EVD_FailData *fail_rec, EVD_ExecStatus *exec_rec, volatile boolean *abort_flag)
{
   Res = false;
    return Res;
}



#endif			/* #if !defined(TPA) */




