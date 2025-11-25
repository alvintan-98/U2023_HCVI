/*  
   Copyright(C) LTX 2003
                 ALL RIGHTS RESERVED
  
   Module:       EVe_DebugSupport.cxx
   Created:      Oct 30, 2000
  
   History:
*/

#include <etic/EVe_DebugSupport.hxx>
#include <tpa.h>


// *****************************************************************************
#if !defined(TPA)

#include <UTL_ModelInterface.h>
#include <PatternDebug.hxx>
#include <TestProg_Stage3.hxx>
#include <RunTimeData.hxx>

class UTL_UnisonDebugExec {
    public:
	UTL_UnisonDebugExec(boolean collect_only = FALSE);
	~UTL_UnisonDebugExec();

	boolean Execute(const EV_Pgid &pgid, EVD_FailData *fail_rec, EVD_ExecStatus *exec_rec, volatile boolean *abort_flag);
    private:
	boolean CollectOnly;
	boolean Res;

	UTL_UnisonDebugExec(const UTL_UnisonDebugExec &);
	UTL_UnisonDebugExec &operator = (const UTL_UnisonDebugExec &);
};

UTL_UnisonDebugExec::
UTL_UnisonDebugExec(boolean collect_only) : Res(FALSE), CollectOnly(collect_only)
{
}

UTL_UnisonDebugExec::
~UTL_UnisonDebugExec()
{
}

boolean UTL_UnisonDebugExec::
Execute(const EV_Pgid &pgid, EVD_FailData *fail_rec, EVD_ExecStatus *exec_rec, volatile boolean *abort_flag)
{
    Res = false;
    if ((fail_rec != NULL) && (exec_rec != NULL)) {
	unsigned nfails = 0;

	int exec_limit            = exec_rec -> ReadyExecution(nfails);
        unsigned int ignore_count = exec_rec -> GetIgnoreCount();
        unsigned int stop_count   = exec_rec -> GetStopCount(); // FIXME need to add run-time DIGITAL driver statement override feature
        int pattern_row           = exec_rec -> GetPatternRow(); // FIXME need to add run-time DIGITAL driver statement override feature

	fail_rec -> Reset();
	EVO_PatSetup *pat_setup = ev_RunTime.GetPatSetup(0);
	const char* thread_name = NULL;
	{
	  if (pat_setup != NULL) {
	    fail_rec -> SetContext(pat_setup);
	    thread_name = pat_setup->GetActiveBurstExec();
	  }
	}

	if (thread_name != NULL) {
	    UTL_PDFailsStruct FS;
	    Res = TRUE;
	    int npins = 0;
	    int *pins = pgid.GetPinList(npins);
	    EV_VSegData SData;
            fail_rec->IncrementExecs();
            exec_rec->IncrementExecs(FALSE);
            if (UTL_PatDebugFails((int)pgid, EV_CURTP->GetDisplayableSite(), thread_name, exec_limit, false, 1, nfails, FS, ignore_count) == false)
                Res = FALSE;
            else {
                int offs = 0;
                for (int ii = 0; ii < FS.FailLen[0]; ii++) {
                    boolean good_time = FALSE;
                    good_time = pat_setup->GetSegmentInfo((int)FS.FailCycles[0][ii], SData);

                    int64 tm = (good_time) ? SData.StartTic : 0;
                    for (int pw = 0; pw < FS.WordSize[0]; pw++) {
                        if (FS.Data[0][offs] != 0) {
                            for (int pi = 0; pi < 32; pi++) {
                                if (FS.Data[0][offs] & (0x80000000 >> pi)) {
                                    int pindex = pw * 32 + pi;
                                    if (good_time && (pindex < npins)) {
                                        EV_Pgid pgid(pins[pindex]);
                                        fail_rec -> AddFail(tm, pins[pindex]);
                                    }
                                }
                            }
                        }
                        offs++;
                    }
                }
            }
        }
    }
    return Res;
}

boolean ev_debug_execution (const EV_Pgid &pgid, EVD_FailData *fail_rec, 
                        EVD_ExecStatus *exec_rec, volatile boolean *abort_flag)
{
    EV_Pgid Pgid = pgid;
    if (Pgid.Valid() == FALSE) {
	{
	  EVO_PatSetup *pat_setup = ev_RunTime.GetPatSetup(0);
	  if (pat_setup != NULL)
	    Pgid = pat_setup->GetPatSetupPgid ();
	}
    }
    if (Pgid.Valid())
	EVe_VerifyPinGroup(Pgid);

    if ((EV_CURTP -> getSessionType() == EVX_UNISON_SESSION_TYPE) && UTL_GetDigitalBurstSelfSufficiency()) {
	UTL_UnisonDebugExec utl_exec(FALSE);
	return utl_exec.Execute(Pgid, fail_rec, exec_rec, abort_flag);
    }

    return FALSE;
}

boolean ev_debug_collectfails (const EV_Pgid &pgid, EVD_FailData *fail_rec,
                        EVD_ExecStatus *exec_rec, volatile boolean *abort_flag)
{
    EV_Pgid Pgid = pgid;
    if (Pgid.Valid() == FALSE) {
	{
	   EVO_PatSetup *pat_setup = ev_RunTime.GetPatSetup(0);
	   if (pat_setup != NULL)
	     Pgid = pat_setup->GetPatSetupPgid ();
	}
    }
    if (Pgid.Valid())
	EVe_VerifyPinGroup(Pgid);

    if ((EV_CURTP -> getSessionType() == EVX_UNISON_SESSION_TYPE) && UTL_GetDigitalBurstSelfSufficiency()) {
	UTL_UnisonDebugExec utl_exec(TRUE);
	return utl_exec.Execute(Pgid, fail_rec, exec_rec, abort_flag);
    }
    return FALSE;
}

#endif			/* #if !defined(TPA) */










