/*
  Confidential and Proprietary.  Copyright 2007 by LTX, San Jose, California.
  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States.
  All Rights Reserved.

  LTX reserves all rights, title and interest with respect to copying,
  modification or the distribution of such software programs and associated
  documentation.

  Description:  This file contains the tester specific implementation for the PatternSetup class.
  Created:      06/20/07 Niraj Rangwala
  Header:       /vobs/src/include/PatSetup.hxx

*/

#include <UTL_TimingResolver.h>
#include <UTL_GenBurstExec.h>

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#ifndef RTTS_STUBS_H
#endif

#ifndef TEST_PROG_STAGE3_HXX
#endif

#ifndef EVO_SYNCREFERENCE_HXX
#endif

#ifndef RTUS_STUBS_H
#endif

#ifndef TIPATTERN_HXX
#include <TIPattern.hxx>
#endif

#ifndef TESTER_STRUCT_H
#endif

#include <PatternMap.hxx>
#include "PatternGroup.hxx"
#include <Profiler/Region_Timer.hxx>

#if defined (PHASE_EXEC_LIB)
#include <UTL_ModelInterface.h>
#include <UTLProgramSection.h>
#include <PWTResolver.h>
#include "dev/UTLProgramSectionSupport.h"
#include "dev/UTLDigitalSupport.h"
#endif
#include <UTLErrorHandler.hxx>
#include <sstream>
#include <stdexcept>
#undef TC
#include <boost/assign/list_of.hpp>
using namespace boost::assign;

using namespace std;
using namespace UTL;

extern int ev_i_am_utlrt;
extern bool LtxUnitTestProgram;

#if defined (PHASE_EXEC_LIB)
//------------------------------------------------------------------------------------------------------------------

/* We have the stored stated engine call back this routine to initialize the reduced
   cell list. If nothing else is contributed to the rcell_list during the stored state
   reduction, these will be cleared out. */
static int evPSInitRCellList(ev_HwCellList &rcell_list)
{
    rcell_list.AddHwCell (NULL, NULL, (int) SWABORTPAT, 0);
    return 1;
}
#endif // PHASE_EXEC_LIB


/* *************************************************************************************************************** */
EVO_PatSetup::
~EVO_PatSetup()
{
    if (!PatternMap.IsNull())
        GetPatternMap()->DelAncestor(this);

    // remove pattern lists & bursts which inherit from me
    RemoveFromDependents();

    // remove pattern lists & bursts
    int num = PatternBursts.LargestDefined() + 1;
    for (int ii = 0; ii < num; ii++)
    {
        EV_PatternBurst *burst = PatternBursts[ii].dref();
        delete burst;
    }
    PatternBursts.Zap();
    PatternList.Rows.Zap();

    // Remove the MasterCellList linkage from SSMcl child list (before its destruct is called)
    SSMcl.DelChild (MasterCellList);
    ev_PG_Deallocate (PatSetupPgid);	// Deallocate the PatSetup Pgid
				// Unregister with PatternGroup
    EVP_PatternGroup* pg = Cpgid.GetPatternGroup();
    if (pg != NULL)
	pg -> UnregisterPatSetup(this);

#if defined (PHASE_EXEC_LIB)
    // PAR help - if EVO_PatSetup is destroyed by a process other than
    // utlrt, this memory will not be freed.
    delete m_pwtResolverTT;
    if (reducedMclMap)
    {
        typedef pair<const pair<Expr*, int>, EV_Mcl*> ReducedMclMapIter;
        for(ReducedMclMapIter& iter : *reducedMclMap)
        {
            iter.second->Zap(); // wipe out Mcl contents
            delete iter.second; // delete Mcl
        }
        delete reducedMclMap;
    }
    delete TimingResolver;
#endif
}


LTXC::TransactionTracker *EVO_PatSetup::
GetPWTResolverTransactionTracker()
{
#if defined (PHASE_EXEC_LIB)
    if (!m_pwtResolverTT)
    {
        m_pwtResolverTT = new LTXC::TransactionTracker(PWTResolver::Instance()->GetPWTResolverTC());
    }
    return m_pwtResolverTT;
#endif
    UTL_ReportError (UTL_ERR_INTERNAL, "EVO_PatSetup::GetPWTResolverTransactionTracker () called from outside utlrt", NULL, __FILE__, __LINE__);
    return NULL;
}

//-------------------------------------------------------------------------------------------------------------------
// GetTimingResolver returns a pointer to the TimingResolver container object.
//-------------------------------------------------------------------------------------------------------------------
UTL_TimingResolver *EVO_PatSetup::
GetTimingResolver ()
{
    // the TimingResolver is not a shared memory object, it can only be accessed from utlrt
    if (!ev_i_am_utlrt && !LtxUnitTestProgram)
        UTL_ReportError (UTL_ERR_INTERNAL, "EVO_PatSetup::GetTimingResolver () attempt to access TimingResolver from outside utlrt", NULL, __FILE__, __LINE__);
    else if (TimingResolver == NULL)
    {
#if defined (PHASE_EXEC_LIB)
        TimingResolver = new UTL_TimingResolver (this);
#endif
    }
    return(TimingResolver);
}

//-------------------------------------------------------------------------------------------------------------------
// GetTimingResolver returns a const pointer to the TimingResolver container object.
//-------------------------------------------------------------------------------------------------------------------
const UTL_TimingResolver *EVO_PatSetup::
GetTimingResolver () const
{
    // the TimingResolver is not a shared memory object, it can only be accessed from utlrt
    if (!ev_i_am_utlrt && !LtxUnitTestProgram)
        UTL_ReportError (UTL_ERR_INTERNAL, "EVO_PatSetup::GetTimingResolver () attempt to access TimingResolver from outside utlrt", NULL, __FILE__, __LINE__);
    else if (TimingResolver == NULL)
    {
#if defined (PHASE_EXEC_LIB)
        const_cast<EVO_PatSetup*>(this)->TimingResolver = new UTL_TimingResolver (this);
#endif
    }
    return (TimingResolver);
}


bool EVO_PatSetup::
TimingResolverHasErrors() 
{
    bool hasErrors = false;
#if defined (PHASE_EXEC_LIB)
    if (GetTimingResolver() != NULL) {
    if (GetTimingResolver()->IsStatusBitSet (UTL_TRS_HAS_ERRORS) == true) 
	hasErrors = true;
    }
#endif
    return hasErrors;
}

// entry point for the start of PWTResolve
void EVO_PatSetup::
InitializePWTResolve()
{
    // The PWTResolver transaction count is bumped at the start of PWTResolve. By
    // updating the tracker here, we mark this pattern setup object as being part of
    // the current PWTResolve.
    GetPWTResolverTransactionTracker()->MakeCurrent();
    // If this pattern setup failed a previous waveform compile, flag the object dirty
    // so that the waveform compile will run again and the user will see the error
    // messages again.
    if (TimingResolverHasErrors())
        m_ExecPrep_Stage1TC++;
}

//------------------------------------------------------------------------------------------------------------------

void EVO_PatSetup::
LoadTiming ()
{
#if defined (PHASE_EXEC_LIB)
    ProfilerTimer pt( "Execute Timing Setup", __FILE__, __LINE__, this );
    if (!m_ExecPrep_Stage1TT.IsCurrent())
    {
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, "void EVO_PatSetup::LoadTiming() error. Attempt to call LoadTiming when Stage1 is dirty.", 0, __FILE__, __LINE__);
    }
    if (!m_ExecPrep_Stage2TT.IsCurrent())
    {
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, "void EVO_PatSetup::LoadTiming() error. Attempt to call LoadTiming when Stage2 is dirty.", 0, __FILE__, __LINE__);
    }
    if ((EV_CURTP -> Stage2() -> GetControlFlags() & EVt_DisableParallelSS) == 0) {
	if (GetTimingResolver()->IsStatusBitNotSet (UTL_TRS_HAS_ERRORS) == true) {
            //
            // If the pat setup object or the context have changed.
            int contextId = GetTimingResolver()->GetCurrentFlowNodeContext();
	    if (GetTimingResolver()->ContextHasChanged(contextId)) {
                //
                // context has changed
                ExecutePatSetupMCL (false, true, contextId); // load the timing for this pat_setup
		// Clear out RegSend/Cap 32-bit DVM error check RunTime system as the current patsetup is not the prev one.
		ev_RunTime.ClearAllRegSendEnable ();
		ev_RunTime.ClearAllRegCapEnable ();
	    } // if if ((ev_RunTime.GetLastPatSetup () != this) || ...)
            //
            // if the pat_setup and context are the same...
	    else {
                // execute the RCellList for current context id.
                // The pattern will be stop (unless its in KeepAliveMode) by execution of RCellList which has SWABORTPAT as part of it.
                ExecutePatSetupMCL (false, false, contextId); // load the timing for this pat_setup
	    } // else part of if ((ev_RunTime.GetLastPatSetup () != this) || ...)
	} // if (TimingResolver.IsStatusBitNotSet (UTL_TRS_HAS_ERRORS) == true)
    } // if ((EV_CURTP -> Stage2() -> GetControlFlags() & EVt_DisableParallelSS) == 0)
#endif // of #if defined (PHASE_EXEC_LIB)
} // EVO_PatSetup::LoadTiming ()

//------------------------------------------------------------------------------------------------------------------

boolean EVO_PatSetup::
NeedLoadTiming ()
{
    if ((EV_CURTP -> Stage2() -> GetControlFlags() & EVt_DisableParallelSS) == 0) {
	return SSMcl.NeedToRun();
    }
    return FALSE;
}

//------------------------------------------------------------------------------------------------------------------

boolean EVO_PatSetup::
IsTimingSetupDirty ()
{
    if ((EV_CURTP -> Stage2() -> GetControlFlags() & EVt_DisableParallelSS) == 0) {
	return SSMcl.GetHStatus().IsStatusSet(EV_MclHStatus::IsDirty);
    }
    return FALSE;
}


//-------------------------------------------------------------------------------------------------------------------
// Resolve the SyncRef requirements for its Threads (pattern list)
//-------------------------------------------------------------------------------------------------------------------
void EVO_PatSetup::
ResolveThreadSyncRefs ()
{
#if defined (PHASE_EXEC_LIB)
    const EVO_SyncReference *syncTablePtr = ev_RunTime.GetSyncRef();
    PatternList.ResolveThreadSyncRefs (syncTablePtr);
    int numBursts = GetNumPatternBursts ();
    for (int ii = 0; ii < numBursts; ii++)
        GetPatternBurst (ii)->ResolveThreadSyncRefs(syncTablePtr);
#endif
} // EVO_PatSetup::ResolveThreadSyncRefs ()


//-------------------------------------------------------------------------------------------------------------------
// configs the board and vsegids, and conveys it to the TPA
// PAR UDIG - this may need some work for phase 3
//-------------------------------------------------------------------------------------------------------------------
void EVO_PatSetup::
SetupSegmentConfig ()
{
    SetHWMSFlag(); 
#if defined (PHASE_EXEC_LIB)
    if (ObjStatus & EV_PS_SegmentOutOfDate) {
        UTLProgramSection DigitalProgSec(GetProgramSectionId());
        if (DigitalProgSec.Valid() == false)
        {
            DigitalProgSec.AllocId();
            DigitalProgSec.AddAdditionalUsage();
            DigitalProgSec.SetType(UTLProgramSection::PST_DigitalSetup);
            SetProgramSectionId(DigitalProgSec.GetId());
        } // if (DigitalProgSec.Valid () == false)
        DigitalProgSec.SetIParam("DigitalDomainId", GetDigitalId());
        ResetStatus (EV_PS_SegmentOutOfDate);

#if 0
	/* Setup the vsegment to board assignment */
 	int *channels = new int[EV_MAX_POSSIBLE_TESTER_PINS];
 	tr_assert (channels != NULL);
	ev_SiteInfo &LoadedSites = EV_CURTP -> GetLoadedSites ();
	ev_SiteIterator Iter (LoadedSites);
	int vsegid = EVr_PT_SINGLE_SEGMENT_VSEGID;
	int num_sites = (LoadedSites.GetMaxSite () + 1);
	ConfigArray.PreSize (num_sites);
	ev_SegmentConfig &AllSiteSegConfig = (ev_SegmentConfig &) ConfigArray[0];	// index 0 contains information for all loaded sites
	AllSiteSegConfig.Clear ();
	// For PatSetup (VSegId = 0), use PatSetup PinSet to fill the configs
	EV_Pgid pgid = GetPatSetupPgid ();
	if (pgid.Valid ()) {

  	    // initialize the SegmentConfig objects with the vsegid and site number, passing
	    // NULL for the channel list and 0, for the number of pins. This is used only
            // to initialize the site and vsegid.
	    for (int ssite = 0; ssite <  num_sites; ssite++)  {
		ev_SegmentConfig &SiteSegConfig = (ev_SegmentConfig &) ConfigArray[ssite];
		SiteSegConfig.Clear ();
		SiteSegConfig.SetData (NULL, 0, vsegid, ssite);
 	    }

	    int NumPins = 0;
	    int *pin_list = pgid.GetPinList (NumPins);
	    for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
		ev_SegmentConfig &SiteSegConfig = (ev_SegmentConfig &) ConfigArray[site];
		memset (channels, (char) 0xFF, sizeof (int) * EV_MAX_POSSIBLE_TESTER_PINS);
		int index = 0;
		for (int pin = 0; pin < NumPins; pin++) {
		    int32 skip_null_pin_flag = EV_CURTP -> GetPinFlag (pin_list[pin]);
		    if ((skip_null_pin_flag != 0) && ((skip_null_pin_flag & PT_NULL) == 0)) {
#if 0
                        int32 TCNum = EV_Pgid (pin_list[pin]).GetTCNum (site);
#else
						int32 TCNum = EV_Pgid (pin_list[pin]).GetTCInstance (site);
#endif                 
			channels[index++] = TCNum;
		    } // if ((skip_null_pin_flag != 0) && ...)
		} // for (int pin = 0; ...)
		SiteSegConfig.SetData (channels, index, vsegid, site);
		AllSiteSegConfig |= SiteSegConfig;
	    } // for (int site = Iter.Start (); ...)
	    // Ensure the pins are not in conflict across sites (if under Hardware Multisite usage)
	    CheckForPinsConflict ();
	} // if (pgid.Valid ())

	if (TR_DEBUG (PSEQ_SUPPORT, BIT_2, 0)) {
	    fprintf (stdout, "\nPatSetup::SetupSegmentConfig [AllSite] : %s\n", EV_NS(GetName()));
	    AllSiteSegConfig.DebugDump (stdout, 1);
	    for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
		fprintf (stdout, "\nPatSetup::SetupSegmentConfig [site = %d] :\n", site);
		ev_SegmentConfig &SiteSegConfig = (ev_SegmentConfig &) ConfigArray[site];
		SiteSegConfig.DebugDump (stdout, 2);
	    } // for (int site = Iter.Start (); ...)
	} // if (TR_DEBUG (PSEQ_SUPPORT, BIT_2, 0))

	/* send board config data to the TPA */
	int tpa_num = 0, spare1 = 0, spare2 = 0, spare3 = 0;
        // PAR UDIG - FX1 specific, needs update for UDIG
        ev_PT_load_bytes_h (tpa_num, EV_BOARD_CONFIG, GetDigitalId (), spare2, spare3, (void *)ConfigArray.GetArray (), ((LoadedSites.GetMaxSite () + 1) * sizeof (ev_SegmentConfig)));
	delete []channels;
	/* Setup the Segment Context for this Pattern Sequence */
	ev_VSegmentInfo_struct pseq_context;
        // PAR UDIG TBD - FX1 specific, needs update for UDIG
         pseq_context.Clear ();
         pseq_context.SetSegment (vsegid);
         pseq_context.SetHardwareMultisite ((HasStatus (EV_PS_HardwareMultisite) == true) ? true : false);
         ev_PT_load_bytes_h (tpa_num, EV_DOMAIN_CONTEXT, GetDigitalId (), spare2, spare3, (void*)&pseq_context, sizeof (ev_VSegmentInfo_struct));

	SetupPatSetupBoardConfig ();
#endif
	
         UTL_ProgramSectionPropertyEvent (UTL_PROGRAM_SECTION_CONFIG_CONTEXT_EVENT, DigitalProgSec.GetId ());
    } // if (ObjStatus & EV_PS_SegmentOutOfDate)
#endif
}

//-------------------------------------------------------------------------------------------------------------------
// configs the board per site, and conveys it to the TPA
//-------------------------------------------------------------------------------------------------------------------
void EVO_PatSetup::
SetupPatSetupBoardConfig ()
{
#if defined (PHASE_EXEC_LIB)
#if 0
    if ((ObjStatus & EV_PS_SegmentOutOfDate) == 0) {
	int num_tpins = 0;
	/* Setup the vsegment to board assignment */
	// Find out total number of loaded sites
	int num_loaded_sites = 0;
	ev_SiteIterator Iter (EV_CURTP -> GetLoadedSites ());
        int site = 0;
	for (site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
	    num_loaded_sites++;
	}
	int32 NumPSeqBoardsRecord = num_loaded_sites;
	// Allocate PSeqBoardsPerSiteSegment for each sites (Note : Default constructor will initialize the object)
	PSeqBoardsPerSiteSegment *PSeqBoards = new PSeqBoardsPerSiteSegment[NumPSeqBoardsRecord];
	int vsegid = EVr_PT_SINGLE_SEGMENT_VSEGID;
	int compressed_site_index = 0;
	for (site = Iter.Start (), compressed_site_index = 0; ((!Iter.Done ()) && (compressed_site_index < num_loaded_sites)); site = Iter.Next (), compressed_site_index++) {
	    PSeqBoards[compressed_site_index].Init (GetDigitalId (), site, vsegid);
	}

	int32 flmyres = EV_CURTP -> GetFLMYResource();
	int32 flmybd = (flmyres >= 0) ? flmyres / PINS_PER_PE : -1;
	// For PatSetup (VSegId = 0), use PatSetup PinSet to fill the configs
	EV_Pgid pgid = GetPatSetupPgid ();
	if (pgid.Valid ()) {
	    int index = 0, NumPins = 0;
	    int *pin_list = pgid.GetPinList (NumPins);
	    for (site = Iter.Start (), compressed_site_index = 0; ((!Iter.Done ()) && (compressed_site_index < num_loaded_sites)); site = Iter.Next (), compressed_site_index++) {
		boolean flmy_found = FALSE;
	    	for (int pin=0; pin<NumPins; pin++) {
#if 0
		    int32 TCNum = EV_Pgid (pin_list[pin]).GetTCNum (site);
#else
		    int32 TCNum = EV_Pgid (pin_list[pin]).GetTCInstance (site);
#endif
		    PSeqBoards[compressed_site_index].SetBoardUsedForTCh (TCNum);
		}
		if ((flmybd >= 0) && (PSeqBoards[compressed_site_index].IsBoardUsed(flmybd) == FALSE))
		    PSeqBoards[compressed_site_index].SetBoardUsedForTCh (flmyres);
	    }
	}

	if (TR_DEBUG (PSEQ_SUPPORT, BIT_2, 0)) {
	    fprintf (stdout, "\nPatSetup::SetupPatSetupBoardConfig : %s\n", EV_NS(GetName()));
	    for (site = Iter.Start (), compressed_site_index = 0; ((!Iter.Done ()) && (compressed_site_index < num_loaded_sites)); site = Iter.Next (), compressed_site_index++) {
		PSeqBoards[compressed_site_index].DebugDump (stdout, 1);
	    }
	}

	/* send pseq boards config per segment/site to the TPA */
	int tpa_num = 0, spare1 = 0, spare2 = 0, spare3 = 0;
        // PAR UDIG TBD - FX1 specific, needs update for UDIG
        ev_PT_load_bytes_h (tpa_num, EV_BOARD_CONFIG_PER_SITE_SEGMENT, spare1, spare2, spare3, (void *)PSeqBoards, NumPSeqBoardsRecord * sizeof (PSeqBoardsPerSiteSegment));

        delete []PSeqBoards;
    }
#endif
#endif
}

//------------------------------------------------------------------------------

void EVO_PatSetup::
RegisterPatSetup ()
{
#if defined (PHASE_EXEC_LIB)
    ev_RunTime.RegisterPatSetup (this);		/* Report myself to run-time system */
    UTL_BurstManager::instance()->SetActive(GetPatSetupId());
#endif   // defined (PHASE_EXEC_LIB)
}

//------------------------------------------------------------------------------

boolean EVO_PatSetup::
SetDigitalContext__vtl ()
{
#if defined (PHASE_EXEC_LIB)
    if (ObjStatus & EV_PS_SegmentOutOfDate) {
	SetupSegmentConfig ();			// Download the new segment context
    }
    if (ObjStatus & (EV_PS_SegmentOutOfDate | EV_PS_HWMSPinsConflict)) {	// Still not cleared, means error with segment config or PinsConflict
	return FALSE;
    }
    EnableSegmentConfig ();
#endif
    return TRUE;
}

//------------------------------------------------------------------------------

void EVO_PatSetup::
EnableSegmentConfig ()
{
#if defined (PHASE_EXEC_LIB)
    // Enable the segment context for current MSD object.
    UTL_SegmentContextEvent (UTL_ENABLE_DOMAIN_SEGMENT_CXT_EVENT, GetPatSetupId ());
#endif
}

//-------------------------------------------------------------------------------------------------------------------
// The following wrappers are used to restore the patsetup pin mode and timing section
//-------------------------------------------------------------------------------------------------------------------
bool EVO_PatSetup::
RestorePatSetupPinMode ()
{
    bool status = false;
#if defined (PHASE_EXEC_LIB)
    if (GetTimingResolver()->IsStatusBitSet(UTL_TRS_HAS_ERRORS) == false) {    // TimingResolver has no errors
        // reload the pin modes
	status = GetTimingResolver()->LoadPinModes ();
    } // if (TimingResolver.IsStatusBitSet(UTL_TRS_HAS_ERRORS) == false)
#endif
    return status;
}

//
// Undo any timing / pin-mode exceptions that the user might have programmatically added
bool EVO_PatSetup::
Restore ()
{
    bool rval = false;
#if defined (PHASE_EXEC_LIB)
    const EVO_PatSetup* active_pat_setup = static_cast<EVO_PatSetup*>(EV_CURTP -> GetActiveDigital ());
    if (active_pat_setup != this)
    {
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, "PatSetup::Restore() can only be invoked on the active PatSetup object.");
    }
    else
    {
        rval = ExecutePatSetupMCL (false, true); // reload original timing and reset the exceptions
        rval &= RestorePatSetupPinMode ();           // reload original pin modes
    }
#endif
    return true;
}

//
// Execute the SSMcl. Either reload any exceptions or do not reload them and
// wipe the exceptions cache.
bool EVO_PatSetup::
ExecutePatSetupMCL (bool restore_exceptions, // redo any exceptions after executing the MCL if true
                    bool exec_ss,            // execute stored state if true, else just update RTVs
                    int contextId)           // use this context Id if available, recalculate if -1
{
    bool status = false;
#if defined (PHASE_EXEC_LIB)
    if (GetTimingResolver()->IsStatusBitSet(UTL_TRS_HAS_ERRORS) == false) {    // TimingResolver has no errors
	status = true;
        // if -1 was passed in as the context Id, get the correct context Id from the Timing Resolver
        if (contextId == -1)
            contextId = GetTimingResolver()->GetCurrentFlowNodeContext(); 
        GetTimingResolver()->SetLastLoadedContext(contextId); // update the loaded context to the current context
	(void)SSMcl.SSReady(contextId, evPSInitRCellList);
	SSMcl.Exec(contextId, TRUE, exec_ss ? TRUE : FALSE);
        //
        // If the user had some programmed exceptions, either replay them or wipe them out
        if (restore_exceptions)
            TimingExceptionsTable::Instance()->ReplayExceptions(); // restore the exceptions
        else
            TimingExceptionsTable::Instance()->ResetExceptions(); // reset the timing exceptions cache
    } // if (TimingResolver.IsStatusBitSet(UTL_TRS_HAS_ERRORS) == false)
#endif
    return status;
}
// ---------------------------------------------------------------------------
// This method creates internal expressions for the PatSetup object
// ---------------------------------------------------------------------------
void EVO_PatSetup::
CreateLocalExprs ()
{
    const UTL_MasterClockValues &MC = EV_CURTP -> GetMasterClock();
    if (MC.IsVariableClockUsed()) {                                     // insert MasterClock into MCL
	const EV_Clocking *clockingObj = GetClockingControl ();
	if (clockingObj != NULL) {
	    Expr *ee = ((EV_Clocking *)clockingObj) -> ObtainActualBasePerExpr ();	// HELP! This needs to be switched to ResolvedBasePerExpr in UXD3
            if (ee != NULL)
            	MasterCellList.AddHwCell (ee, NULL, (int) EVp_MASTER_CLOCK, ev_HWCELL_USE_DOUBLE);
	}
    }
    if (MasterCellList.GetDomainId () != GetPatSetupId ()) {
	// Set the DomainId on the MCL, as it manages the DomainId for PatSetup and its child MCLs.
	MasterCellList.SetDomainId (GetPatSetupId ());
    } // if (MasterCellList.GetDomainId () != GetPatSetupId ())
} // EVO_PatSetup::CreateLocalExprs ()

/* ***************************************************************************** */

void EVO_PatSetup::
CustomAction__vtl(ev_ObjectDataTransport &obdt)
{
#if defined (PHASE_EXEC_LIB)
    EVO_FlowNode* curr_flow;
    // Make sure we have a good context
    if (( ( curr_flow = EV_CURTP->GetActiveEVOFlowNode() ) == NULL ) && (obdt.GetAction() != CA_NotifyPWTTask)) {
        EV_WARNING0( FALSE, "No active flow node found, can't continue with operation without a proper context." );
        return;
    }

    switch ( obdt.GetAction() ) {
    case CA_TimingValidate:
        {
            TimingValidateTransport &tdata = (TimingValidateTransport&) obdt;

            // Call Timing Validate
            tdata.result = TimingValidate((EVW_TValOutputMode)tdata.mode, tdata.header_type);
        }
        break;
    case CA_GetCompileInfo:
        {
            GetCompileInfoTransport &tdata = (GetCompileInfoTransport&) obdt;

            // Call the Compiler Report
            tdata.result = GetCompileInfo( EV_Pgid(tdata.pgid));
        }
        break;
    case CA_NotifyPWTTask:
        {
	    NotifyPWTTask(obdt.GetArbData());
        }
        break;
    default:
        EV_ASSERT1(FALSE, "Transport of unknown action ID %d.", obdt.GetAction() );
        break;
    }
#endif
}

boolean EVO_PatSetup::
TimingValidate(EVW_TValOutputMode mode, EVC_HeaderType hdr_type, unsigned int indent)
{
#if defined (PHASE_EXEC_LIB)
	return GetTimingResolver()->TimingValidate(mode, hdr_type, indent);
#elif defined (PHASE_EV_LIB)
	// Temporary storage for the return value
	boolean return_val = FALSE;

	// Setup transport object and stuff the data to be sent
	TimingValidateTransport *trans_obj = new(BASE_SYMBOL_SHMINFO) TimingValidateTransport( EV_PAT_SETUP, (BaseSymbol*) this );
	trans_obj->mode = mode;
	trans_obj->header_type = hdr_type;
	trans_obj->result = FALSE;

	// Save the current FlowNode context
	EVO_FlowNode* curr_flow = EV_CURTP->GetActiveEVOFlowNode();

	// Send the request and get the return value
	if( trans_obj->ExecuteSync() == FALSE ) {
	    return_val = FALSE;
	} else {
	    return_val = trans_obj->result;
	}

	// Restore the FlowNode context
	EV_CURTP->SetActiveEVOFlowNode(curr_flow);

	// Delete the object and return the returned value
	delete trans_obj;
	return return_val;
#endif
}



//-------------------------------------------------------------------------------------------------------------------
// Returns true if PatSetup is used for Serdes
//-------------------------------------------------------------------------------------------------------------------
bool EVO_PatSetup::isSerdesPatSetup()
{
    return (GetNumPatternListRows() == 0 && GetNumPatternBursts() == 0 && GetNumInstrumentRows() > 0);
}

//-------------------------------------------------------------------------------------------------------------------
// Adda Serdes Seqeuence name, this is used for Tester Resource Reports on Serdes PatSetup objects.
//-------------------------------------------------------------------------------------------------------------------
void EVO_PatSetup::
SubmitSerdesSequence(StringS sequenceName)
{
    // add a serdes sequence name to the PatSetup object. This is used to do the TesterResourceReport
    // First verify this PatSetup is used for Serdes
    if (isSerdesPatSetup()) {
        // check existing sequence names
        int numSeqNames = serdesSequenceNames.size();
        bool found = false;
        for (int index = 0; index < numSeqNames && found == false; index++) {
            if (serdesSequenceNames[index] == sequenceName)
                found = true;
        }
        if (found == false) {
            serdesSequenceNames.push_back(sequenceName);
        }
    }
}


boolean EVO_PatSetup::
GetCompileInfo(const EV_Pgid & pgid)
{
#if defined(PHASE_EXEC_LIB)
    bool status = true;
    //
    // Generate timing report
    status = GetTimingResolver()->GetCompileInfo(pgid);

    // Generate pattern report
    status &= GetPatternCompileInfo();

    return status;

#elif defined(PHASE_EV_LIB)

	// Temporary storage for the return value
	boolean return_val = FALSE;

	// Setup transport object and stuff the data to be sent
	GetCompileInfoTransport *trans_obj = new(BASE_SYMBOL_SHMINFO) GetCompileInfoTransport( EV_PAT_SETUP, (BaseSymbol*) this );
	trans_obj->pgid = pgid;

	// Save the current FlowNode context
	EVO_FlowNode* curr_flow = EV_CURTP->GetActiveEVOFlowNode();

	// Send the request and get the return value
	if( trans_obj->ExecuteSync() == FALSE ) {
	    return_val = FALSE;
	} else {
	    return_val = trans_obj->result;
        }

	// Restore the FlowNode context
	EV_CURTP->SetActiveEVOFlowNode(curr_flow);

	return return_val;
#else
    return FALSE;
#endif
}

boolean EVO_PatSetup::
GetPatternCompileInfo()
{
#if defined(PHASE_EXEC_LIB)
    bool status = true;

    UTLPatternUsageCache &usageCache = UTLPatternUsageCache::instance();
    usageCache.Clear();
    status &= usageCache.CreateSliceDisplayLookup(GetCpgid());

    // Generate pattern usage reports and summaries
    UTL_BurstLoader *firstBurstLoader(NULL);
    if (isSerdesPatSetup()) {
        for (std::vector<UTL::StringS>::iterator viter = serdesSequenceNames.begin(); viter != serdesSequenceNames.end(); viter++) {
            const char* burstName = (const char*)*viter;
            EV_PatternBurst burstObj(burstName, this);
            UTL_BurstLoader* burstLoader = (UTL_BurstLoader *)burstObj.GetLoader();
            if ( burstLoader ) {
                usageCache.PrintSerdesBurstHeader(burstName);
                status &= burstLoader->SubmitSerdesInfo();
                usageCache.PrintSerdesBurstInfo(burstLoader->GetLoaderId());
                status &= burstLoader->SubmitSerdesSummary();
                usageCache.PrintSerdesBurstSummary(burstLoader->GetLoaderId());

            }
            usageCache.Clear();
        }
    }
    else {

        int numRows = PatternList.GetNumRows();
        if ( numRows > 0 ) {
            usageCache.PrintPatternInfoHeader(GetName());
            for ( int ii = 0; ii < numRows; ii++ ) {
                EV_PatternListRow *patRow = PatternList.GetPatternListRow(ii, false);
                if ( patRow != NULL ) {
                    UTL_BurstLoader *burstLoader = patRow->GetLoader();
                    if ( burstLoader ) {
                        const BaseSymbol *object = GetPatternListRowObject(ii);
                        const EVO_TIPattern *tiPat = (object && object->GetType() == EV_TI_PATTERN) ? static_cast<const EVO_TIPattern *>(object) : NULL;
                        if ( tiPat != NULL ) {
                            if (firstBurstLoader == NULL)
                                firstBurstLoader = burstLoader;
                            status &= burstLoader->SubmitPatternInfo();
                            usageCache.PrintPatternInfo(burstLoader->GetLoaderId());
                        }
                    }
                }
            }
            
            if (firstBurstLoader != NULL) {
                status &= firstBurstLoader->SubmitPatternTypeSummary(GetPatSetupId());
                usageCache.PrintPatternTypeSummary();
                status &= firstBurstLoader->SubmitPatternResourceSummary(GetPatSetupId());
                usageCache.PrintPatternResourceSummary();
            }
        }
        
        // Generate burst usage reports and summaries
        int numBursts(PatternBursts.LargestDefined()+1);
        if ( numBursts > 0 ) {
            for (int ii = 0; ii < numBursts; ++ii) {
                const EV_PatternBurst* burst = PatternBursts[ii].dref();
                if ( burst ) {
                    unsigned int utl_pattern_burst_exec_global_id(0);
                    UTL_BurstManager *bman = UTL_BurstManager::instance();
                    if (bman != NULL) {
                        UTL_PSBurstManager *bm_setup = bman -> GetPatSetup(GetPatSetupId() & 0xFFFF);
                        if (bm_setup != NULL) {
                            UTL_PatternBurstExec *burst_exec = bm_setup -> GetExec(burst->GetName());
                            if (burst_exec != NULL) {
                                utl_pattern_burst_exec_global_id = burst_exec->GetGlobalID();
                            }
                        }
                    }
                    
                    UTL_BurstLoader* burstLoader = (UTL_BurstLoader *)burst->GetLoader();
                    if ( burstLoader ) {
                        usageCache.PrintPatternBurstTypeSummaryHeader(burstLoader->GetName());
                        usageCache.PrintPatternBurstPatternInfo(burstLoader->GetLoaderId());
                        
                        status &= burstLoader->SubmitPatternBurstTypeSummary(utl_pattern_burst_exec_global_id);
                        usageCache.PrintPatternBurstTypeSummary();
                        
                        status &= burstLoader->SubmitPatternBurstResourceSummary(utl_pattern_burst_exec_global_id);
                        usageCache.PrintPatternBurstResourceSummary();
                    }
                }
            }
        }
        
        // Generate pattern free usage info report
        if ( numRows > 0 ) {
            for ( int ii = 0; ii < numRows; ii++ ) {
                EV_PatternListRow *patRow = PatternList.GetPatternListRow(ii, false);
                if ( patRow != NULL ) {
                    UTL_BurstLoader *burstLoader = patRow->GetLoader();
                    if ( burstLoader ) {
                        status &= burstLoader->SubmitPatternFreeInfo();
                        usageCache.PrintPatternFreeInfoHeader(GetName());
                        usageCache.PrintPatternFreeInfo();
                        break; // only need to submit for one pattern
                    }
                }
            }
        }
    }
    usageCache.Clear();
    return status;
#elif defined(PHASE_EV_LIB)
    return FALSE;
#else
    return FALSE;
#endif
}

//-------------------------------------------------------------------------------------------------------------------
// Use for processing PWT task. Calls physical driver to perform specific opeartion (e.g., DebugDump on global PWT objects).
//-------------------------------------------------------------------------------------------------------------------
void EVO_PatSetup::
NotifyPWTTask(int task) const
{
#if defined(PHASE_EXEC_LIB)
    if (ev_i_am_utlrt) {
        switch (task) {
        case EVO_PatSetup::DumpPatternAllocator: // Call Pattern Allocator dump
            UTL_BurstLoaderEvent(UTL_BL_DEBUG_DUMP, -1, 0);
            break;
        default:
            break;
        }
    }
    else {
        ev_ObjectDataTransport *trans_obj = new(BASE_SYMBOL_SHMINFO) ev_ObjectDataTransport(EV_PAT_SETUP, (BaseSymbol*)this, CA_NotifyPWTTask);
        trans_obj->SetArbData(task);
        // Send the request and get the return value
        trans_obj->ExecuteSync();
        delete trans_obj;
    }
#else
    ev_ObjectDataTransport *trans_obj = new(BASE_SYMBOL_SHMINFO) ev_ObjectDataTransport(EV_PAT_SETUP, (BaseSymbol*)this, CA_NotifyPWTTask);
    trans_obj->SetArbData(task);
    // Send the request and get the return value
    trans_obj->ExecuteSync();
    delete trans_obj;
#endif
}

/* *************************************************************************************************************** */
void EVO_PatSetup::
DebugDump__vtl (FILE* fout, unsigned int indent, const char*) const
{
    EV_DigitalBase::DebugDump__vtl (fout, indent);
    fprintf (fout, "%sEVO_PatSetup::DebugDump__vtl()\n", EV_NS(Indent (indent)));
    fprintf (fout, "%sObjStatus = 0x%08x\n", EV_NS(Indent (indent + 1)), ObjStatus);
    fprintf (fout, "%sCpgid = %d\n", EV_NS(Indent (indent + 1)), (int) Cpgid);
    fprintf (fout, "%sGetPatSetupPgid () = %d\n", EV_NS(Indent (indent + 1)), (int) GetPatSetupPgid ());
    fprintf (fout, "%sHardwareMultisiteFlag = %s\n", EV_NS(Indent (indent + 1)), (HasStatus (EV_PS_HardwareMultisite) ? "TRUE" : "FALSE"));
    PatternList.DebugDump (fout, indent+1);
#if PHASE_EXEC_LIB
    fprintf (fout, "%sActive Pattern Execution:\n", EV_NS(Indent (indent + 1)));
    UTL_BurstManager::instance() -> DumpActiveBurst(fout, indent + 2);
#endif
    for (int ii = 0; ii < PatternBursts.LargestDefined()+1; ii++)
    {
        const EV_PatternBurst* burst = PatternBursts[ii].dref();
        if (burst)
            burst->DebugDump(fout, indent+1);
    }
    PinModes.DebugDump (fout, indent+1);
    Clocking.DebugDump (fout, indent+1);
    GetPatternMap()->DebugDump(fout, indent+1);

    fprintf (fout, "%swftids used in this PatSetup object: \n", EV_NS(Indent(indent+1)));
    ((EVO_PatSetup*)(this))->Wftids.DebugDump(fout, indent+1);
    fprintf (fout, "\n");

    const ev_SegmentConfig &AllSiteSegConfig = GetSegmentConfig (ev_AllSites);
    fprintf (fout, "%sAllSiteSegConfig:\n", EV_NS(Indent(indent+1)));
    AllSiteSegConfig.DebugDump (fout, indent+2);
    ev_SiteIterator Iter (EV_CURTP -> GetLoadedSites ());
    for (ev_SiteNumber site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
	const ev_SegmentConfig &SiteSegConfig = GetSegmentConfig (site);
	fprintf (fout, "%sSegConfig[site = %d]:\n", EV_NS(Indent(indent+2)), site);
	SiteSegConfig.DebugDump (fout, indent+3);
    } // for (int site = Iter.Start (); ...)

    // Print the DSP references if there are any
    fprintf (fout, "%sDSP references used in this PatSetup object: \n", EV_NS(Indent(indent+1)));
    EV_CURTP->Stage2()->DumpDebugControlRefs(fout, indent+1, Cpgid);

    if (TR_DEBUG(TIMING_RESOLVER, BIT_18, 0)) {
	fprintf (fout, "%sSSMcl: (skipped, unset TIMING_RESOLVER, BIT_18 if needed)\n", EV_NS(Indent (indent + 1)));
    } // if (TR_DEBUG(TIMING_RESOLVER, BIT_18, 0))
    else {
	fprintf (fout, "\n\n");
	SSMcl.DebugDump (fout, indent+1);
    } // else part of if (TR_DEBUG(TIMING_RESOLVER, BIT_18, 0))
#if defined (PHASE_EXEC_LIB)
    if (ev_i_am_utlrt || LtxUnitTestProgram)
        GetTimingResolver()->DebugDump (fout, indent+1); // dump timing resolver only if debug dump is running in utlrt
#endif
    if (TR_DEBUG(PAT_SETUP, BIT_31, 0)) {
        ConstCharPtrArray syncRefTriggerNames(8, 8);
        GetSyncRefTriggerNames( syncRefTriggerNames);
        int loopCount = syncRefTriggerNames.LargestDefined() + 1;
	fprintf (fout, "%sSyncTriggerRefNames[%d]: \n", EV_NS(Indent (indent + 1)), loopCount);
        for (int jj = 0; jj <  loopCount; jj++) 
            fprintf (fout, "%s\t%d: %s\n", 
                           EV_NS(Indent (indent + 1)), jj,EV_NS(syncRefTriggerNames[jj])); 
    } // if (TR_DEBUG(PAT_SETUP, BIT_31, 0))

#if defined (PHASE_EXEC_LIB)
    if ((ev_i_am_utlrt || LtxUnitTestProgram) && pinFilterMap)
    {   // delete pin group expressions
        fprintf (fout, "%sCached pin group expressions for timing exceptions: \n", EV_NS(Indent (indent + 1)));
        typedef pair<const int,EVO_PinGroupExpr*> PinFilterMapIter;
        for(PinFilterMapIter &iter : *pinFilterMap)
        {
                fprintf (fout, "%sPgid=%d PinGroupExpr:", EV_NS(Indent (indent + 1)), iter.first);
                iter.second->DebugDump (fout, indent+1);
                fprintf (fout, "\n");
        }
    }
    if ((ev_i_am_utlrt || LtxUnitTestProgram) && reducedMclMap)
    {
        typedef pair<const pair<Expr*, int>, EV_Mcl*> ReducedMclMapIter;
        for(ReducedMclMapIter & iter : *reducedMclMap)
        {
            fprintf(fout, "%sPgid=%d Expr=%s", EV_NS(Indent(indent + 1)), iter.first.second, EV_NS(iter.first.first->GetName()));
            iter.second->DebugDump(fout, indent + 1);
            fprintf(fout, "\n");
        }
    }
#endif
}

//------------------------------------------------------------------------------------------------------------------
// Virtual method for doing setup of PatSetup object.
//------------------------------------------------------------------------------------------------------------------
boolean EVO_PatSetup::
ExecPrep__vtl ()
{
    //
    // Only unit tests should need this, PWT resolver should handle everyone else
    if (LtxUnitTestProgram && !m_ExecPrep_Stage1TT.IsCurrent())
        ResolveWFTiming_Stage1();
    if (LtxUnitTestProgram && m_ExecPrep_Stage1TT.IsCurrent() && !m_ExecPrep_Stage1bTT.IsCurrent())
        ResolveWFTiming_Stage1b();	
    if (LtxUnitTestProgram && m_ExecPrep_Stage1bTT.IsCurrent() && !m_ExecPrep_Stage2TT.IsCurrent())
        ResolveWFTiming_Stage2();

    return (m_ExecPrep_Stage2TT.IsCurrent() ? TRUE : FALSE);
}

//------------------------------------------------------------------------------------------------------------------
// Virtual method for doing execution of PatSetup object.
//------------------------------------------------------------------------------------------------------------------
boolean EVO_PatSetup::
Execute__vtl ()
{
    ProfilerTimer pt( "Execute PinMode Setup", __FILE__, __LINE__, this );
    Region_Timer rt( __PRETTY_FUNCTION__, __FILE__, __LINE__, this );
   boolean status = TRUE;

   // Check for whether Segments are properly setup, if not do not continue.
    status = SetDigitalContext ();
    RegisterPatSetup (); // Register pattern setup with ev_RunTime

#if defined (PHASE_EXEC_LIB)
    //
    // if this transaction count is not up to date, then this pattern setup was not included in the most recent PWT resolve.
    // This probably means that it is not part of the active flow.
    if (!LtxUnitTestProgram && (GetPWTResolverTransactionTracker()->IsCurrent() == false))
    {
        ostringstream errMsg;
        errMsg << "Attempted to execute PatSetup: " << GetPatSetup()->GetName() << " which is not part of the current active flow.";
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(), NULL, __FILE__, __LINE__);
        status = FALSE;
    }
    
    ExecPrep(); // For unit tests only, do the PWTResolve if needed

    if (!m_ExecPrep_Stage2TT.IsCurrent())
        status = FALSE;

    if ((status == TRUE) && GetTimingResolver()->Execute () == false) {
	    status = FALSE;
    }
#endif
    return (status);
}

void EVO_PatSetup::
ForceReload (bool force_timing_resolve)
{
#if defined (PHASE_EXEC_LIB)
    GetMcl ().SetNeedsEval ();
    if (force_timing_resolve == true) {
        SetStatus (EV_PS_SegmentOutOfDate);
        m_ExecPrep_Stage1TC++;
        TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s incrementing %s", GetName(), __PRETTY_FUNCTION__, "m_ExecPrep_Stage1TC");
        m_ExecPrep_Stage1bTC++;
        TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s incrementing %s", GetName(), __PRETTY_FUNCTION__, "m_ExecPrep_Stage1bTC");	
        m_ExecPrep_Stage2TC++;
        TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s incrementing %s", GetName(), __PRETTY_FUNCTION__, "m_ExecPrep_Stage2TC");
        m_ClockingTC++;
        TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s incrementing %s", GetName(), __PRETTY_FUNCTION__, "m_ClockingTC");
        m_WFTRefsTC++;  // Need to mark this dirty so UpdateWFTids() happens due to AdapterBoard change, which updates Clocking Slices
        TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s incrementing %s", GetName(), __PRETTY_FUNCTION__, "m_WFTRefsTC");
    } // if (force_timing_resolve == true)
#endif
}

void EVO_PatSetup::
ResolveWFTiming_Stage2()
{
    Region_Timer rt( __PRETTY_FUNCTION__, __FILE__, __LINE__, this );
#if defined (PHASE_EXEC_LIB)
    //
    // Stage 1b should be up to date at this point unless it failed.
    if (m_ExecPrep_Stage1bTT.IsCurrent())
    {   // Call stage 2 even if it's not dirty, this is so that it can pass
        // a signal on to the drivers.
        if (GetTimingResolver()->ExecPrep ())
        {
            m_ExecPrep_Stage2TT.MakeCurrent();
            TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s updating %s", GetName(), __PRETTY_FUNCTION__, "m_ExecPrep_Stage2TT");
        }
    }
#endif
}

void EVO_PatSetup::
ResolveWFTiming_Stage1()
{
    Region_Timer rt( __PRETTY_FUNCTION__, __FILE__, __LINE__, this );

    bool displayError = true;
#if defined (PHASE_EXEC_LIB)
    //
    // call stage 1 unconditionally so that it can pass a signal to the drivers. They should be called
    // even if the particular stage 1 for each PatSetup is not dirty.
    SyncPatSetup();
    if (GetTimingResolver()->ExecPrep_Stage1 (displayError) && !m_ExecPrep_Stage1TT.IsCurrent())
    {
        m_ExecPrep_Stage1TT.MakeCurrent();
        TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s incrementing %s", GetName(), __PRETTY_FUNCTION__, "m_ExecPrep_Stage1bTC");
        m_ExecPrep_Stage1bTC++;
        TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s updating %s", GetName(), __PRETTY_FUNCTION__, "m_ExecPrep_Stage1TT");
    }
#endif
}

void EVO_PatSetup::
ResolveWFTiming_Stage1b()
{
    Region_Timer rt( __PRETTY_FUNCTION__, __FILE__, __LINE__, this );
    
    bool displayError = true;
#if defined (PHASE_EXEC_LIB)
    //
    // Stage 1 should be up to date at this point unless it failed.
    if (m_ExecPrep_Stage1TT.IsCurrent())
    {   // Call stage 1b even if it's not dirty, this is so that it can pass
        // a signal on to the drivers.
        if (GetTimingResolver()->ExecPrep_Stage1b (displayError))
        {
            m_ExecPrep_Stage1bTT.MakeCurrent();
            TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s incrementing %s", GetName(), __PRETTY_FUNCTION__, "m_ExecPrep_Stage2TC");
            m_ExecPrep_Stage2TC++;
            TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s updating %s", GetName(), __PRETTY_FUNCTION__, "m_ExecPrep_Stage1bTT");
        }
    }
#endif
}

bool EVO_PatSetup::
MaskUntestedPins (int32 pins_under_test)
{
    bool rval = true;
#if defined (PHASE_EXEC_LIB)
    rval = GetTimingResolver()->MaskUntestedPins (pins_under_test);
#endif
    return rval;
}

boolean EVO_PatSetup::
LoadDspReferences()
{
    return PatternList.LoadDspReferences();
}

void EVO_PatSetup::
LoadPatterns__vtl ()
{
    Region_Timer rt( __PRETTY_FUNCTION__, __FILE__, __LINE__, this );

#if defined (PHASE_EXEC_LIB)
    ExecPrep(); // Resolve timing if needed, should only happen during unit tests

    if (!m_ExecPrep_Stage1TT.IsCurrent() || !m_ExecPrep_Stage1bTT.IsCurrent() || !m_ExecPrep_Stage2TT.IsCurrent())
        return; // Timing Resolve must have failed

    // Save the old ActivePatSetup. Set the current ActivePatSetup to this one
    // and reset it to NULL or old_seq after it.
    EV_DigitalBase *saved_active_digital = EV_CURTP -> GetActiveDigital ();
    EV_CURTP -> SetActiveDigital (this);

    SetDigitalContext ();
    PatternList.LoadPatterns ();

    EV_CURTP -> SetActiveDigital (saved_active_digital);
    m_LoadPatternsTT.MakeCurrent();
#endif
}


void EVO_PatSetup::
ForcePatternReload()
{
#if defined (PHASE_EXEC_LIB)
    EVP_PatternGroup *pg = GetCpgid().GetPatternGroup();
    if (pg != NULL)
        pg->InitLTSAValues();

    // Force msdi pattern reload.
    EV_PatternList *pat_list_ptr = GetPatternList();
    if (pat_list_ptr != NULL)
    {
        int num_pat_rows = GetNumPatternListRows();
        for (int pat_row_index = 0; pat_row_index < num_pat_rows; pat_row_index++)
        {
            EV_PatternListRow *pat_list_row_ptr = pat_list_ptr->GetPatternListRow(pat_row_index, false);
            UTL_BurstLoader *loader = pat_list_row_ptr ? pat_list_row_ptr->GetLoader() : NULL;
            if (loader)
            {
                // Needed to set global flag to evaluate/allocate all since allocation is marked dirty
                EV_CURTP->SetChangeFlags(EVG_CHECK_LICENSE);
                loader->ForcePatternLoad(UNS_loader_status_t(UNS_VectorsDirty | UNS_UInstDirty | UNS_UInstRefDirty | UNS_WFRefDirty));
            }
        }
    }
    m_PatternLoadTC++;
#endif
}

// ---------------------------------------------------------------------------

void EVO_PatSetup::
CheckAndLoadPatterns__vtl (int label_plid)
{
#if defined (PHASE_EXEC_LIB)
    if (m_LoadPatternsTT.IsCurrent())
         return;

    // Given the Plid, get the TIPattern which contains that label.
    // Check on that pattern, if it needs loading.
    // If yes, load all patterns of the PatternSetup.
    EV_Plid labelId (label_plid);
    EV_PatternLabelData *labelPLData = (labelId.Valid ()) ? labelId.GetPLData () : NULL;
    EVO_TIPattern *labelTIPattern = labelPLData ? labelPLData -> GetPattern () : NULL;
    if (labelTIPattern && labelTIPattern -> GetLoaderStatus () & EVP_PatternStale)
        LoadPatterns ();
#endif
} // EVO_PatSetup::CheckAndLoadPatterns__vtl ()


bool EVO_PatSetup::
GetTimingInfoPerGCell (EV_Pgid pin, const VIntArray &pin_gcells, EVw_TimesetArray &pin_timesets)
{
    bool rval = true;
#if defined (PHASE_EXEC_LIB)
    TimingExceptionsTable::Instance()->JamMarkerExceptions(UTL_GetPinMFromPgid(pin));
    rval = GetTimingResolver()->GetTimingInfoPerGCell (pin, pin_gcells, pin_timesets);
    TimingExceptionsTable::Instance()->UnJamMarkerExceptions(UTL_GetPinMFromPgid(pin));
#endif
    return rval;
}

/* *************************************************************************************************************** */
EV_PatternListRow::
~EV_PatternListRow ()
{
//    delete Exec.dref();
#if defined (PHASE_EXEC_LIB)
    delete m_ldr;
#endif
    Zap();
    int n_execs = m_ExecIDs.GetSize();
    for (int ii = 0; ii < n_execs; ii++)
    	if (m_ExecIDs[ii] >= 0)
	    GetParent()->GetParent()->ClearExecID(m_ExecIDs[ii]);
}


UTL_BurstLoader* EV_PatternListRow::
GetLoader ()
{
    // the TimingResolver is not a shared memory object, it can only be accessed from utlrt
    if (!ev_i_am_utlrt && !LtxUnitTestProgram)
        UTL_ReportError (UTL_ERR_INTERNAL, "EV_PatternListRow::GetLoader () attempt to access Loader from outside utlrt", NULL, __FILE__, __LINE__);
#if defined (PHASE_EXEC_LIB)
    else if (m_ldr == NULL)
    {
        m_ldr = new UTL_BurstLoader(this);
    }
    if (m_ldr && m_loaderDirty)
        m_loaderDirty = false;
#endif
    return UTL_FaultIfNull(m_ldr, __FILE__, __LINE__);
}

const UTL_BurstLoader* EV_PatternListRow::
GetLoader () const
{
    // the TimingResolver is not a shared memory object, it can only be accessed from utlrt
    if (!ev_i_am_utlrt && !LtxUnitTestProgram)
        UTL_ReportError (UTL_ERR_INTERNAL, "EV_PatternListRow::GetLoader () attempt to access Loader from outside utlrt", NULL, __FILE__, __LINE__);
    return UTL_FaultIfNull(m_ldr, __FILE__, __LINE__);
}

evLicenseState EV_PatternListRow::
ValidateLicense ()
{
    evLicenseState rval = evLicenseError;
#if defined (PHASE_EXEC_LIB)
    rval = (evLicenseState)GetLoader()->ValidateLicense();
#endif
    return rval;
}


void EV_PatternListRow::
ClearPatterns ()
{
#if defined (PHASE_EXEC_LIB)
    if (GetLoader () -> SetupPatternLoad () == -1)
    {
        ostringstream errMsg;
        errMsg << "PatSetup: " << GetPatSetup()->GetName() << " failed ClearPatterns on Pattern: " << EV_NS(GetObjectName());
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), NULL, __FILE__, __LINE__);
    }
#endif
}

void EV_PatternListRow::
ResyncPatterns ()
{
}

void EV_PatternListRow::
LoadPatterns ()
{
#if defined (PHASE_EXEC_LIB)
   if (GetLoader() -> LoadPatterns() == -1)
    {
        ostringstream errMsg;
        errMsg << "PatSetup: " << GetPatSetup()->GetName() << " failed LoadPatterns on Pattern: " << EV_NS(GetObjectName());
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), NULL, __FILE__, __LINE__);
    }
#endif
}

void EV_PatternListRow::
EvaluatePatterns ()
{
#if defined (PHASE_EXEC_LIB)
    if (GetLoader () -> Evaluate () == -1)
    {
        ostringstream errMsg;
        errMsg << "PatSetup: " << GetPatSetup()->GetName() << " failed EvaluatePatterns on Pattern: " << EV_NS(GetObjectName());
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), NULL, __FILE__, __LINE__);
    }
#endif
}

void EV_PatternListRow::
AllocatePatterns ()
{
#if defined (PHASE_EXEC_LIB)
    if (GetLoader ()-> Allocate () == -1)
    {
        ostringstream errMsg;
        errMsg << "PatSetup: " << GetPatSetup()->GetName() << " failed on AllocatePatterns on Pattern: " << EV_NS(GetObjectName());
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), NULL, __FILE__, __LINE__);
    }
#endif
}

UNS_loader_status_t EV_PatternListRow::
GetLoaderStatus ()
{
#if defined (PHASE_EXEC_LIB)
    return GetLoader () -> GetStatus ();
#endif
    return UNS_LoaderUpToDate;
}

void EV_PatternListRow::
DebugDump(FILE *file, int indent) const
{
    fprintf(file, "RowIndex: %d, ObjStatus: 0x%08x\n", RowIndex, GetStatus());
    BaseSymbol *symb = Objects.dref();
    if (symb != NULL)
        fprintf(file, "%s  Object: ObjsReloadStatus: %s, HardwareMultisiteFlag: %s, %s\n", EV_NS(Indent(indent)),
            (((EVO_TIPattern *)symb)->GetMsdiPatternRemapFlag() == true ? "TRUE" : "FALSE"),
            (GetHardwareMultisiteFlag() ? "TRUE" : "FALSE"),
            EV_NS(symb->Id()));
    else if (IsInherited())
        fprintf(file, "%s  Inherit: %s.%s\n", EV_NS(Indent(indent)),
                EV_NS(GetInheritedParent()), m_parentPattern.GetStringSafe());
    else
        fprintf(file, "\n");

#if defined (PHASE_EXEC_LIB)
    GetLoader() -> DebugDump (file, indent+1);
#endif
}

//-------------------------------------------------------------------------------------------------------------------
// Returns the combined TrigReferenceSet for all the rows in the pattern list. This is used
// to get the list of syncref names so the Clocking panel can have a list synced to the patterns.
//-------------------------------------------------------------------------------------------------------------------
void EV_PatternList:: 
GetTriggerRefSet(std::vector<int32_t> &combined_trigrefs )
{
   combined_trigrefs.clear();
#if defined (PHASE_EXEC_LIB)
   std::set<int> combined_set; // use a set to filter out duplicates.
    int num_rows = GetNumRows();
    for (int row=0; row<num_rows; row++) {
        EV_PatternListRow *patlist_row = GetPatternListRow (row, FALSE);
        if (patlist_row != NULL)
        {
            std::vector<pair<int, int> > thread_trigrefs = patlist_row -> GetLoader() -> GetSyncReferences ();
            typedef pair<int,int> pair_type;
            for(const pair_type & patternSyncIdPair : thread_trigrefs)
                combined_set.insert(patternSyncIdPair.second);
        }
    }
    combined_trigrefs.assign(combined_set.begin(), combined_set.end());
#endif
}

//-------------------------------------------------------------------------------------------------------------------
// Resolves the SyncRef requirements for each DmsdThreads in the pattern list.
//-------------------------------------------------------------------------------------------------------------------
void EV_PatternList::
ResolveThreadSyncRefs (const EVO_SyncReference *syncTablePtr)
{
#if defined (PHASE_EXEC_LIB)
   int num_rows = GetNumRows ();
    for (int row_index = 0; row_index < num_rows; row_index++) {
        EV_PatternListRow *patlist_row = GetPatternListRow (row_index, FALSE);
        if (patlist_row != NULL)
            patlist_row -> GetLoader() -> ResolveSyncRefs (syncTablePtr);
    }
#endif
} 

// Destructor
EV_PatternBurst::~EV_PatternBurst ()                                                         
{
    m_loaderDirty = false;
#if defined (PHASE_EXEC_LIB)
    delete m_ldr; 
    m_ldr = NULL;
#endif
    m_loaderRowMap.Zap();
    m_executableRowMap.Zap();
    if (m_ExecID >= 0) {
	GetParent()->ClearExecID(m_ExecID);
	m_ExecID = -1;
    }
    Expr* ignoreCountExpr = m_ignoreCount.dref();
    if (ignoreCountExpr != NULL) {
	delete ignoreCountExpr; ignoreCountExpr = NULL; m_ignoreCount.Zap();
    }
    Expr* stopCountExpr = m_stopCount.dref();
    if (stopCountExpr != NULL) {
	delete stopCountExpr; stopCountExpr = NULL; m_stopCount.Zap();
    }
    Expr* singleRowExecutionExpr = m_singleRowExecution.dref();
    if (singleRowExecutionExpr != NULL) {
	delete singleRowExecutionExpr; singleRowExecutionExpr = NULL; m_singleRowExecution.Zap();
    }
    Expr* numberOfRowsExpr = m_numberOfRows.dref();
    if (numberOfRowsExpr != NULL) {
	delete numberOfRowsExpr; numberOfRowsExpr = NULL; m_numberOfRows.Zap();
    }
    m_rows.Zap();
    m_parentBurst.free();
    m_parentPatSetup.free();
    m_name.free();
    // delete named expressions
    if (!const_cast<EVO_PatSetup*>(GetParent())->PatternMap.IsNull())
        const_cast<EVO_PatSetup*>(GetParent())->GetPatternMap()->UnregisterPatternBurst(this);
    m_parent.Zap();
}

UTL_BurstLoader* EV_PatternBurst::
GetLoader ()
{
   if (!ev_i_am_utlrt && !LtxUnitTestProgram)
        UTL_ReportError (UTL_ERR_INTERNAL, "EV_PatternBurst::GetLoader () attempt to access Loader from outside utlrt", NULL, __FILE__, __LINE__);

#if defined (PHASE_EXEC_LIB)
    if (m_ldr == NULL)
    {
        m_ldr = new UTL_BurstLoader(this);
    }
    if (m_ldr && m_loaderDirty)
         m_loaderDirty = false;
#endif
    return m_ldr;
}

const UTL_BurstLoader* EV_PatternBurst::
GetLoader () const
{
   if (!ev_i_am_utlrt && !LtxUnitTestProgram)
         UTL_ReportError (UTL_ERR_INTERNAL, "EV_PatternBurst::GetLoader () attempt to access Loader from outside utlrt", NULL, __FILE__, __LINE__);
    return m_ldr;
}

UNS_loader_status_t EV_PatternBurst::
GetLoaderStatus()
{
#if defined (PHASE_EXEC_LIB)
    return GetLoader () -> GetStatus ();
#endif
    return UNS_LoaderUpToDate;
}

void EV_PatternBurst::
ClearPatterns ()
{
#if defined (PHASE_EXEC_LIB)
    if (GetLoader () -> SetupPatternLoad () == -1)
    {
        ostringstream errMsg;
        errMsg << "PatSetup: " << GetParent()->GetName() << " failed ClearPatterns on Burst: " << EV_NS(GetName());
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), NULL, __FILE__, __LINE__);
    }
#endif
}

void EV_PatternBurst::
ResolveThreadSyncRefs (const EVO_SyncReference *syncTablePtr)
{
 #if defined (PHASE_EXEC_LIB)
   GetLoader() -> ResolveSyncRefs (syncTablePtr);
#endif
} 

// ---------------------------------------------------------------------------

void EV_PatternBurst::
EvaluatePatterns ()
{
#if defined (PHASE_EXEC_LIB)
    if (GetLoader () -> Evaluate () == -1)
    {
        ostringstream errMsg;
        errMsg << "PatSetup: " << GetParent()->GetName() << " failed EvaluatePatterns on Burst: " << EV_NS(GetName());
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), NULL, __FILE__, __LINE__);
    }

// ---------------------------------------------------------------------------

    const EVO_PatSetup *patSetup = GetParent();
    if ((patSetup != NULL) && (UTL_BurstManager::instance() -> EvaluateBurst(*patSetup, GetName()) == false)) {
        ostringstream errMsg;
        errMsg << "PatSetup: " << GetParent()->GetName() << " failed to Evaluate Burst: " << EV_NS(GetName()) << "." << endl;
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), NULL, __FILE__, __LINE__);
    }
#endif
}

void EVO_PatSetup::
EvaluatePatternExecs__vtl()
{
    // Save the old ActivePatSetup. Set the current ActivePatSetup to this one
    // and reset it to NULL or old_seq after it.
    EV_DigitalBase *saved_active_digital = EV_CURTP->GetActiveDigital();
    EV_CURTP->SetActiveDigital(this);

    SetDigitalContext();

#if PHASE_EXEC_LIB
    int nburst = GetNumPatternBursts();
    for (int ii = 0; ii < nburst; ii++)
    {
        const char *burst_name = GetPatternBurstName(ii);
        if ((burst_name != NULL) && (strlen(burst_name) > 0))
            UTL_BurstManager::instance()->PrepareBurst(*this, burst_name);
    }
#endif
    EV_CURTP->SetActiveDigital(saved_active_digital);
}

void EV_PatternBurst::DebugDump(FILE *fout, int indent)	const
{
    fprintf(fout, "%sEV_PatternBurst: ", EV_NS(Indent(indent)));
    if (IsInherited())
        fprintf(fout, "Inherit: %s.%s, ",
                EV_NS(GetInheritedParent()), m_parentBurst.GetStringSafe());
    else
        fprintf(fout, "%s, ", EV_NS(GetName()));

    fprintf(fout, "m_numberOfRows: %s, m_singleRowExecution: %s, m_stopCount: %s, m_ignoreCount: %s, HardwareMultisiteFlag: %s\n",
             EV_NS(GetNumberOfRows(ev_ShowValue)), EV_NS(GetSingleRowExecution(ev_ShowValue)), EV_NS(GetStopCount(ev_ShowValue)), EV_NS(GetIgnoreCount(ev_ShowValue)), (GetHardwareMultisiteFlag() ? "true" : "false"));
    fprintf (fout, "%sm_statusFlags: 0x%08X, m_transactionCount: %d, m_isDirty: %s, m_noErrors: %s, m_ExecID: %d\n",
	     EV_NS(Indent (indent+1)), m_statusFlags, m_transactionCount, (m_isDirty ? "true" : "false"), (m_noErrors ? "true" : "false"), m_ExecID);
    for (int ii = 0; ii < m_rows.LargestDefined()+1; ii++)
    {
        try
        {
            GetRow(ii)->DebugDump(fout, indent + 1);
        }
        catch (...)
        {}
    }
#if PHASE_EXEC_LIB
    fprintf(fout, "%sm_ldr: 0x%0*tX, m_loaderDirty: %s\n", EV_NS(Indent(indent + 1)), int(sizeof(uintptr_t)<<1), (uintptr_t)m_ldr, (m_loaderDirty ? "true" : "false"));//32_to_64 porting
    const UTL_BurstLoader *burstLoader = GetLoader();
    if (burstLoader != NULL)
        burstLoader->DebugDump(fout, indent + 2);

    const EVO_PatSetup *patSetup = GetParent();
    if (patSetup != NULL)
        UTL_BurstManager::instance()->DumpBurst(*patSetup, GetName(), fout, indent);
#endif
}

void EV_PatternBurst::
AllocatePatterns ()
{
#if defined (PHASE_EXEC_LIB)
    if (GetLoader () -> Allocate () == -1)
    {
        ostringstream errMsg;
        errMsg << "PatSetup: " << GetParent()->GetName() << " failed AllocatePatterns on Burst: " << EV_NS(GetName());
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), NULL, __FILE__, __LINE__);
    }
    const EVO_PatSetup *patSetup = GetParent();
    if ((patSetup != NULL) && (UTL_BurstManager::instance() -> AllocateBurst(*patSetup, GetName()) == false)) {
        ostringstream errMsg;
        errMsg << "PatSetup: " << GetParent()->GetName() << " failed AllocateBurst on Burst: " << EV_NS(GetName()) << "." << endl;
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), NULL, __FILE__, __LINE__);
    }
#endif
}

// ---------------------------------------------------------------------------


#include <bitset>

#if !defined(TESTER_CONFIG_H)
#endif

#ifndef TR_HSIO_TYPEDEFS
#endif

#ifndef EVITERATOR_HXX
#endif
