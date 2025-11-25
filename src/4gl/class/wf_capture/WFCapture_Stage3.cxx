/*************************************************************************\
* (c) Copyright 2002-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "WFCapture.hxx"
#include "thread_exception.hxx"
#include "TestProg_Stage3.hxx"
#include <stdexcept>
#undef TC
#include <boost/foreach.hpp>
#include "UTL_LevelsSupport.h"

extern bool LtxUnitTestProgram;

double WFCTicksToTime(int64 val) { return EV_CURTP->Stage3()->TicksToTime(val); }
int64 WFCTimeToTicks(double val) { return EV_CURTP->Stage3()->TimeToTicks(val); }

// keep these in memory so that their pgids don't get deallocated
// they can't be in shared memory, so they are static locals here.
static UTL::PinML scopePinML;
static UTL::PinML responseLogPinML;
//
// wrappers for model interface, so I can call them from PHASE_EV_COM
// eventually I would like to move everything to libobjects since it only executes from utlrt,
// but that would require redesigning the WFCapture into a shared memory piece and a runtime
// piece and I'm not ready to do that.
bool WFCPatDebugFails(int pgid_arg, int site, const char *thread, unsigned nfails, UTL_PDFailsStruct &info, unsigned start)
{
    bool rval = false;
    int max_execs = 4096;   // based on a capture memory size of 16K it taks 4096 executions fo get 64M
    unsigned int ignore_count = 0;
    bool pin_pack = false;
#if PHASE_EXEC_LIB
    rval = UTL_PatDebugFails(pgid_arg, site, thread, max_execs, pin_pack, start, nfails, info, ignore_count);
#endif
    return rval;
}

bool WFCGetPinModes(int pgid, int site, UTL_DRV_MODE &drv_mode, UTL_CMP_MODE &cmp_mode, UTL_DIFF_MODE &diff_mode, UTL_MUX_MODE &mux_mode)
{
    bool rval = false;
#if PHASE_EXEC_LIB
    rval = UTL_GetPinModes(pgid, site, drv_mode, cmp_mode, diff_mode, mux_mode);
#endif
    return rval;
}

bool WFCGetMuxPartnerPins(UTL::PinM pin, UTL::SITE site, std::vector<UTL::PinM>& partnerPinsVector, UTL::PinM& masterPin)
{
    bool rval = false;
#if PHASE_EXEC_LIB
    rval = UTL_GetMuxPartnerPins(pin, site, partnerPinsVector, masterPin);
#endif
    return rval;
}

bool WFCCTestIsPinInContext (int pinId)
{
    bool rval = false;
#if PHASE_EXEC_LIB
    rval = UTL_CTestIsPinInContext(pinId);
#endif
    return rval;
}

class WFCaptureSaveRestore
{

    int m_globalPgid;
    int m_captureId;

public:
    WFCaptureSaveRestore(int GlobalPgid, int CaptureID) : m_globalPgid(GlobalPgid), m_captureId(CaptureID)
    {
        UTL_WFCaptureSave((int)GlobalPgid, CaptureID);
    }
    ~WFCaptureSaveRestore()
    {
        UTL_WFCaptureRestore(m_captureId);
    }

};
/* ****************************************************************************** */
#if PHASE_EXEC_LIB

boolean EVW_WFCapture::
Execute__vtl ()
{
    bool Continue = true;
    double start_time = ev_GetTime();
    try
    {
        tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);

        TR_DEBUG2(WF_CAPTURE, BIT_0, FALSE, "Entering EVW_WFCapture::Exec() - this = %X %s", this, Id());
        LocPatSetup = EV_CURTP->GetActivePatSetup();
        if (!LocPatSetup)
        {
            char error_string[1024];
            sprintf(error_string, "Unable to execute Waveform Capture. No active pattern setup is found.");
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, error_string);
            return FALSE;
        }
        else if (!LocPatSetup->GetActiveBurstExec())
        {
            char error_string[1024];
 sprintf(error_string, "Unable to execute Waveform Capture. No active pattern burst is found in current pattern setup %s.", LocPatSetup->GetName());
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, error_string);
            return FALSE;
        }
    Halt(false); // reset capture halt flag
    ExecState = EVW_BUSY_WITH_CAPTURE;

        CacheGlobal.Reset();
        Progress.Reset();

    ev_SiteNumber site = EV_CURTP->GetDisplayableSite();

        Continue &= ExpandPins(site);    // process pin params

        IsSim = ((tr_sp->execute_mode != EVx_USING_HW) && !TR_DEBUG_PROD(FLOW_SUPPORT, BIT_31, FALSE));
        Continue &= CacheGlobal.CopyParams (Global);
        if ((LocDL = GetResultDatalog()) == NULL) // should never happen
            throw runtime_error("Failed to create LocDL.");

        Continue &= CheckRowParams(); // error check row parameters
        LocDL->ResetCache(); /* make sure we're not using old pointers */
			LocDL -> Reset ();
        LocDL->SetDigCtrl(ev_Dig_PatSetup);
        Continue &= SortPins();   /* sort pins and allocate rows */
        //
        // Now do the actual capture

        // PatternLog waveform
        if (!HaltFlag() && Continue)
            Continue &= ExecGlobalInfo();    /* get the global and Pattern log information */

        if (!IsSim || LtxUnitTestProgram)
        {
            if (!HaltFlag() && Continue)
            {
                EV_Pgid GlobalPgid = GetWFCapturePins();
                WFCaptureSaveRestore saveRestore((int)GlobalPgid, CaptureID);
                if (!HaltFlag() && Continue)
                    Continue &= UTL_WFCalcProgress((int)GlobalPgid, CaptureID);
                if (!HaltFlag() && Continue)
                    Continue &= ExecRLInfo(); /* get the response log info */
                if (!HaltFlag() && Continue)
                    Continue &= ExecScopeInfo(); /* get the scope info and create the analog waveform */
            }
        }
        LocDL->ProcessVMStreamErrors();
        LocDL->ResetVMEventArrays();
    }
    catch (std::exception& e)
    {
        if (dynamic_cast<LTXC::Exception::ResetExecution *>(&e))
        {
            tr_error_handler(ERR_ADVISORY, WF_CAPTURE, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, e.what());
        }
        else
        {
            std::string msg("Waveform Capture Abort!");
            tr_error_handler(ERR_EVERROR, WF_CAPTURE, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, msg.c_str());
            Continue = false;
        }
    }
    catch (...)
    {
        std::string msg("Unknown exception! Waveform Capture Abort!");
        tr_error_handler(ERR_EVERROR, WF_CAPTURE, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, msg.c_str());
        Continue = false;
    }
    
    if (Continue)
	ExecState = EVW_READY_FOR_CAPTURE;
    else
	ExecState = EVW_LAST_CAPTURE_FAILED;

    TR_DEBUG1(WF_CAPTURE, BIT_21, FALSE, "Time taken for Waveform Capture : %sSec\n", feng(ev_GetTime() - start_time));
    TR_DEBUG0(WF_CAPTURE, BIT_0, FALSE, "Exiting EVW_WFCapture::Exec()");
    return (Continue ? TRUE : FALSE);
}


EVw_WFCProgress &
EVW_WFCapture::GetProgressObj()
{
    return Progress;
}



/* ***************************************************************************** */

boolean EVW_WFCapture::
ExecRLInfo ()
{
    boolean return_status = TRUE;
    if (HaltFlag()) return TRUE; // handle reset

    responseLogPinML.Erase();
    int num_rows = NumRows ();
    for (int row = 0; row < num_rows; row++) {
        if (GetRowEnable (row) && GetResponseEnable (row)) {
            Expr *ee = GetPins(row);
            if (ee)
                ExpandPinsFor(ee, LocDL, responseLogPinML); 
        }
    }
    if (!responseLogPinML.ValidGroup())
        return (return_status);
    
    responseLogPgid = UTL_GetPgidFromPinML(responseLogPinML);
    UTL_WFCaptureExecResponse(responseLogPgid, CaptureID);

    ClearResponseWaveforms();
    return (return_status);
}

void removeSerdesPins(UTL::PinML& scopePins)
   
{
    // get the list of serdes pins
    std::vector<int> serdesPgids;
    utl_IPinML ipins = UTL_GetInternalPinML(scopePins);
    for (utl_IPinMLIter pinItr = ipins.Begin(UTL::NO_SITES); !pinItr.End(); pinItr++ ) {
        const utl_PinSRec& pinRec = (*pinItr);
        int pgid = pinRec.GetPgid();
        UTLPinType pinType(pinRec.GetPinTypeID());
        UTLSerdesPinType serdesPinType = pinType.GetSerdesPinType();
        if (serdesPinType.Valid())
            serdesPgids.push_back(pgid);
    } 

    for (std::vector<int>::iterator pIter = serdesPgids.begin(); pIter != serdesPgids.end(); pIter++) {
        int pgid = *pIter;
        UTL::PinML pin = UTL_GetPinMLFromPgid(pgid);
        scopePins -= pin;
    }

}


boolean EVW_WFCapture::
ExecScopeInfo ()
{
    boolean return_status = TRUE;
    if (HaltFlag()) return TRUE; // handle reset

    scopePinML.Erase();
    int num_rows = NumRows ();
    for (int row = 0; row < num_rows; row++) {
        if (GetRowEnable (row) && GetScopeEnable (row)) {
            Expr *ee = GetPins(row);
            if (ee)
                ExpandPinsFor(ee, LocDL, scopePinML); 
        }
    }
    if (!scopePinML.ValidGroup())
        return (return_status);
    
    removeSerdesPins(scopePinML);

    scopePgid = UTL_GetPgidFromPinML(scopePinML);
    UTL_WFCaptureExecScope(scopePgid, CaptureID);

    ClearScopeWaveforms();

    return (return_status);
}

EVW_WFC_Waveform *
EVW_WFCapture::GetResponseWFByPgid(int pgid)
{
    EVW_WFC_Waveform* rval = NULL;
    std::map<int, EVW_WFC_Waveform *>::iterator iter;
    if ((iter = GetWFCHolder().find(pgid)) != GetWFCHolder().end()) {
        rval = iter->second;
    }
    else
    {
        rval = new EVW_WFC_Waveform (pgid);
        GetWFCHolder().insert (make_pair(pgid, rval));
    }
    return rval;
}

EVW_WFC_Waveform *
EVW_WFCapture::GetScopeWFByPgid(int pgid)
{
    EVW_WFC_Waveform* rval = NULL;
    std::map<int, EVW_WFC_Waveform*>::iterator iter;
    if ((iter = GetAnalogWFCHolder().find(pgid)) != GetAnalogWFCHolder().end()) {
        rval = iter->second;
    }
    else
    {
        rval = new EVW_WFC_Waveform (pgid);
        GetAnalogWFCHolder().insert (make_pair(pgid, rval));
    }
    return rval;
}

#endif

void EVW_WFCapture::
ClearResponseWaveforms()
{
#if PHASE_EXEC_LIB
    for (std::map<int, EVW_WFC_Waveform *>::iterator holderIter = GetWFCHolder().begin(); holderIter != GetWFCHolder().end(); holderIter++)
        delete holderIter->second;
    GetWFCHolder().clear();
#endif
}

void EVW_WFCapture::
ClearScopeWaveforms()
{
#if PHASE_EXEC_LIB
    for (std::map<int, EVW_WFC_Waveform *>::iterator holderIter = GetAnalogWFCHolder().begin(); holderIter != GetAnalogWFCHolder().end(); holderIter++)
        delete holderIter->second;
    GetAnalogWFCHolder().clear();
#endif
}



