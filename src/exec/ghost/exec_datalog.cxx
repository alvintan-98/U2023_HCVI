/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

        Module: exec_datalog.cxx

        Created: Ivy Chow   Jul.8, 1992

        History:
      6-25-93  vas  Added test_current_ppmu and test_voltage_ppmu
      1-29-97  DHJ  LTXtr09197:  Update Final only if "Update Final After Output" is selected.
      6-16-97  DHJ  LTXtr08015:  Use Loaded sites for summary tool instead of Selected sites.
     10-31-97  jfa  Added test_linearity and test_frequency
        1-6-98  DHJ  LTXtr10201: change SetBinNumber to SetSoftBinNumber &
                     SetHardBinNumber for ev_end_test_dlog.
       6-16-97  DHJ  LTXtr08015:  Use Loaded sites for summary tool
                                  instead of Selected sites.
        1-6-98  DHJ  LTXtr10201: change SetBinNumber to SetSoftBinNumber &
                     SetHardBinNumber for ev_end_test_dlog.
      5-19-99  vas  Deleted EV_CurrentPPMUDlog and EV_VoltagePPMUDlog
                    Added EV_CapacitanceDlog (SPR LTXun02291)
    08-20-99  RST  change exec_fp[xx] to get_execfp( xx ) because of possible
                   NULL pointer.
    10-09-00  duan add code to ensure non NULL pointer used for ev_install_dlmid() for robustness ii

 ***************************************************************************/

#include <stdio.h>
#include <ev_datalog.hxx>
#include <WaferDescriptor.hxx>
#include <UtlDatalogMethod.h>
#include <UtlDatalogData.h>
#include <mtplib/nicif_client.hxx>
#include "UTL_ModelInterface.h"
#include <BasicVarInterface.h>
#include "Profiler/Region_Timer.hxx"
#include "ProgramEvents.h"

using namespace UTL;
using namespace LTXC;

struct lot_trans {
    EV_LOT_TEST test;
    const char * name;
} lot_trans_table[] = {
    { EV_NEW_TEST, "NEW TEST" },
    { EV_RETEST, "RETEST"},
    { EV_UNKNOWN_TEST, "UNKNOWN"}
};

struct lot_burn {
    EV_LOT_BURN burn;
    const char *name;
} lot_burn_table []= {
    { EV_PRE_BURN, "PRE BURN"},
    { EV_POST_BURN, "POST BURN"},
    { EV_UNKNOWN_BURN, "UNKNOWN" }
};

extern boolean evtc_is_resetting; // Ghost.cxx
extern bool LtxUnitTestProgram;

void ev_summary_event(ev_summary_param1 summary_opt, bool unload);
void ev_start_of_wafer_event(); // forward declaration.
void ev_set_end_of_wafer_event_flag(bool flag); // forward declaration
void ev_update_start_of_lot(bool is_start);     // forward declaration
void ev_program_load_event(bool doModeCheck, bool isLoad = false, bool isStart = false); // forward declaration

// Variable it indicate whether ev_end_test_event get called.
static bool endOfTestEventHappened = false;
static bool startOfWaferEventHappened = false;
static int64_t partTextTCInit = 01ll;
int64_t utl_partTextTransactionCount = partTextTCInit;
static bool peRunStartHappened = false;
extern MT_SOCK_IPC *nicif_sock_ptr;

// Variable to indicate if ProgramEvent is needed
// We can't use the StartOfLotNeeded inside ev_update_start_of_lot
// because it is getting set by partial (wafer) summaries
static bool peLotStartNeeded = true;

void reset_endOfTestEventHappened()
{
    endOfTestEventHappened = false;
    ev_RunTime.SetTestInExecution(false);
}

static void utl_ClearDlogRecs(evm_MethodPtrRecArray &Arr)
{
    int len = Arr.LargestDefined() + 1;
    for (int ii = 0; ii < len; ii++) {
        evm_MethodPtrRec *rec = Arr[ii].dref();
        if (rec != NULL)
            rec -> DeleteMethodPtr();
    }
}

void checkModeChange()
{
    // If we're running from a software unit test,
    // we don't have nicif running, so skip MTP calls
    if(LtxUnitTestProgram)
        return;
    
    static EVX_OPERATION_MODE prevOpMode = EVX_PRODUCTION_MODE;
    EVX_OPERATION_MODE op_mode;
    STS sts;

    NICIF_CLIENT nic_client(nicif_sock_ptr, EV_CURTP->GetHead()+1, sts);
    nicif_sock_ptr->lock();
    nic_client.get_operation_mode(op_mode, sts);   // To support hiding led in prod
    nicif_sock_ptr->unlock();

    if(prevOpMode != op_mode) {
        prevOpMode = op_mode;
        EV_CURTP->setUserMode(op_mode);
        LTXC::Uxi::testerOsProgramEvent();
    }
}

void ev_program_load_event(bool doModeCheck, bool isLoad, bool isStart)
{
    if(doModeCheck)
        checkModeChange();

    Uxi::testProgramLoadEvent(isLoad, isStart);
}

void ev_uninstall_dlmid( void )
{
    utl_ClearDlogRecs(EV_CURTP -> GetUTLDlogImmediateRecs());
    utl_ClearDlogRecs(EV_CURTP -> GetUTLDlogBufferedRecs());
} // ev_uninstall_dlmid */

static evm_BaseMethod1dArray* DLImmedMethodPtrArray = NULL;
static evm_BaseMethod1dArray* DLBufferMethodPtrArray = NULL;

void InitDLMethodPtrArray( void )
{
   DLImmedMethodPtrArray  = NULL;
   DLBufferMethodPtrArray = NULL;
}

void DeleteDLMethodPtrArray( void )
{
   if( DLImmedMethodPtrArray )  delete DLImmedMethodPtrArray;
   if( DLBufferMethodPtrArray ) delete DLBufferMethodPtrArray;
   DLImmedMethodPtrArray  = NULL;
   DLBufferMethodPtrArray = NULL;
}

static void utl_SyncDlogRecs(UTL_DLMethod1D &Arr, evm_MethodPtrRecArray &Recs, bool immediate_mode = true, bool load_method = true)
{
    int alen = Arr.LargestDefined() + 1;
    Recs.PreSize(alen);

    for (int ii = 0; ii < alen; ii++) {
        UTL_DatalogMethod *method = Arr[ii].dref();
        evm_MethodPtrRec *rec = Recs[ii].dref();
        if (rec == NULL) {
            rec = new(BASE_SHARED_SHMINFO) evm_MethodPtrRec();
            Recs[ii] = *rec;
        }
        if (method != NULL) {
            if (rec -> GetUtlDatalogMethodPtr() != Arr[ii])
                rec -> PutUtlDatalogPtr(*method);
            DatalogMethod *vmethod = rec -> GetUtlDatalogPtr();         // forces instantiation of VM method
            if (vmethod != NULL)
                UTLDatalogMethod::InstallDatalogMethod(ii, (EV_CURTP -> GetUTLDlogFormatNames())[ii].dref(), *vmethod, immediate_mode, load_method, EV_CURTP -> IsDlogTypeInlineQA(ii));
        }
        else 
            rec -> DeleteMethodPtr();
    }
}

void ev_connect_dlmid()
{
    utl_SyncDlogRecs(EV_CURTP -> GetUTLDlogImmediate(), EV_CURTP -> GetUTLDlogImmediateRecs(), true, false);
    utl_SyncDlogRecs(EV_CURTP -> GetUTLDlogBuffered(), EV_CURTP -> GetUTLDlogBufferedRecs(), false, false);
}

void ev_remove_datalog(int dlog_index)
{
    UTLDatalogMethod::UninstallMethod(dlog_index);
}

void utl_install_dlmid()
{
    UTLDatalogMethod::UninstallMethods();
    utl_SyncDlogRecs(EV_CURTP -> GetUTLDlogImmediate(), EV_CURTP -> GetUTLDlogImmediateRecs(), true, true);
    utl_SyncDlogRecs(EV_CURTP -> GetUTLDlogBuffered(), EV_CURTP -> GetUTLDlogBufferedRecs(), false, true);
}

void
ev_install_dlmid()
{
    utl_install_dlmid();
}

// Pass in doRunStart so we don't have to check all the conditions again
void doTemsStartOfLotAndWafer(bool doRunStart)
{
    if (peLotStartNeeded)
    {
        checkModeChange();
        Uxi::configurationEvent();
        Uxi::lotStartProgramEvent();
        peLotStartNeeded = false;
        peRunStartHappened = true;
    }
    // runStart is only sent if we have wafer/strip
    if (doRunStart) {
        Uxi::runStartProgramEvent();
        peRunStartHappened = true;
    }
}

/* *****************************************************************
   EV_TEST_DLOG event : begining of a test
 * ****************************************************************/
extern void UTL_ResyncCachedPinGroupInfo();  // Defined in /vobs/objects/datalog/DatalogData.cpp
void ev_test_event(const char *name)
{
    utl_OutputRefCache.ResetCache();
    ev_RunTime.SetTestInExecution(true);
    ev_RunTime.StartOfTest();
    DlogTestInfo::Initialize();

    UTLDatalogMethod::SetupDatalogEnables();
    ev_update_start_of_lot(true);
    // call the start of wafer event if it hasn't been called yet and we have an active wafer map.
    // the waferMap conditions are the same as in DatalogMethod.cpp
    if ((startOfWaferEventHappened == false) &&
        (EV_CURTP->GetActiveWaferMap() != NULL) && (EV_CURTP->GetWaferId()) && (EV_CURTP->GetWaferId()[0] != '\0')) {
        ev_start_of_wafer_event();
    }

    Expr &ee = EV_CURTP->GetPartTextExpr();
    int64_t TC = ee.GetTransactionCount().GetInt64();
    if ((TC == utl_partTextTransactionCount) && (utl_partTextTransactionCount != partTextTCInit))           // If the expression has changed since last being set and not the first time
        ee.JamString("", EV_CURTP->GetActiveSites());

    UTL_ResyncCachedPinGroupInfo();     // This resyncs the Datalog PinGroup cache for temporary PinML objects
    UTLDatalogMethod::DoStartOfTest();
    endOfTestEventHappened = false;

    void UTL_ResetDlogNumTestsExecuted();
    UTL_ResetDlogNumTestsExecuted();
}


// ev_tems_test_event is a separate method because the first time it is called
// it needs to be within the WholeProgramProfilerWrapper in Ghost.cxx
void 
ev_tems_test_event(const char *name)
{
    // Gat the call to doTemsStartOfLotAndWafer with the inverse of the gate in ev_test_event.
    // The call use to be the else case of the gate in ev_test_event.

    if (!((startOfWaferEventHappened == false) &&
	  (EV_CURTP->GetActiveWaferMap() != NULL) && (EV_CURTP->GetWaferId()) && (EV_CURTP->GetWaferId()[0] != '\0'))) {
	doTemsStartOfLotAndWafer(false);
    }

    // The Tcs will block on startOfTestProgramEvent until the programEvent queue is empty.
    // The function will return once the queue has emptied.
    // This is the time we want to capture including the queue emptying time.

    {
	ProfilerTimer pt ("TEMSFlushEvents", __FILE__, __LINE__, 0);
	Uxi::startOfTestProgramEvent();
    }
}

void
ev_end_test_event(const char *name)
{
    if ((endOfTestEventHappened == true) || (tr_sp->reset_flag != EVs_RUN_MODE))
        return;

    UTLDatalogMethod::DoEndOfTest();
    ev_RunTime.SetTestInExecution(false);
    endOfTestEventHappened = true;
    Expr &ee = EV_CURTP->GetPartTextExpr();
    utl_partTextTransactionCount = ee.GetTransactionCount().GetInt64();
}

void
ev_reset_event()
{
    UTLDatalogMethod::DoCollection("ProgramReset");
}

static const char *EVg_SMPassBin = "PASS";
static const char *EVg_SMFailBin = "FAIL";
static const char *EVg_SMNopBin = "    ";
static const char *EVg_SMBypassBin = "BYPASS";
static const char *EVg_SMStopBin = "STOP";


namespace
{
    struct QARunningContext
    {
        bool saved;
        QARunningContext()
        {
            saved = IsILQARunning;
            IsILQARunning = true;
        }
        ~QARunningContext()
        {
            // Maintain the context in which we began
            IsILQARunning = saved;
        }
    };
}

static void utl_UpdateBinCounts()
{
    BaseSymbol *obj_list[16384];
    memset( obj_list, 0, sizeof( obj_list ));
    int NumBins =  EV_GetObjectPtrList (obj_list, 16384, EV_BIN);
    tr_assert (NumBins < 16384);
    
    ev_SiteIterator Iter (EV_CURTP->GetLoadedSites());

    EV_CURTP->SetTotalPassFinal(EV_CURTP->GetTotalPassFinal() + EV_CURTP->GetTotalPass());
    EV_CURTP->SetTotalFailFinal(EV_CURTP->GetTotalFailFinal() + EV_CURTP->GetTotalFail());

    for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
        EV_CURTP -> SetTotalPassFinal (EV_CURTP -> GetTotalPassFinal (site) + EV_CURTP -> GetTotalPass (site), site);
        EV_CURTP -> SetTotalFailFinal (EV_CURTP -> GetTotalFailFinal (site) + EV_CURTP -> GetTotalFail (site), site);
    }

    for (int bin = 0; bin < NumBins; bin ++) {
        EVO_Bin *BinPtr = (EVO_Bin *) obj_list[bin];
        // NULLBINs are not editable and we don't want to log them.
        if (BinPtr != NULL && BinPtr->GetEditable() == true)
            BinPtr -> GetFinalCount(TRUE); // Pre-calculate bin counts for all sites
    }               
    QARunningContext qaContext;
    for (int bin = 0; bin < NumBins; bin ++) {
        EVO_Bin *BinPtr = (EVO_Bin *) obj_list[bin];
        // NULLBINs are not editable and we don't want to log them.
        if (BinPtr != NULL && BinPtr->GetEditable() == true)
            BinPtr -> GetFinalCount(TRUE); // Pre-calculate bin counts for all sites
    }
}


void
ev_execute_summary (ev_summary_param1 &summary_opt, int op_command, boolean unload)
{
    TR_DEBUG0 (GHOST, BIT_22, FALSE, "Enter ev_execute_summary()");

    BaseSymbol *obj_list[4096];
    int NumBins = 0;
    int CPartial = EV_CURTP->GetClearPartial();

    //
    //  Clear Partial Report
    //
   if ((summary_opt == EV_CLEAR_PARTIAL) || (summary_opt == EV_CLEAR_FINAL) || CPartial) {
        if (NumBins == 0) {
            NumBins =  EV_GetObjectPtrList (obj_list, 4096, EV_BIN);
            tr_assert (NumBins < 4096);
        }
        for (int bin = 0; (bin < NumBins); bin++)
        {
            ((EVO_Bin *) obj_list[bin]) -> ResetCounts ();
            {
                // Reset for QA as well
                QARunningContext ctx;
                ((EVO_Bin *) obj_list[bin]) -> ResetCounts ();
            }
        }
        EV_CURTP->SetTotalPass(0);
        EV_CURTP->SetTotalFail(0);
        //
        //  Clear the loaded sites
        //
        ev_SiteIterator Iter (&EV_CURTP -> GetLoadedSites ());
        for (ev_SiteNumber site = Iter.Start (); Iter.Done () == FALSE; site = Iter.Next ()) {
             EV_CURTP -> SetTotalPass (0, site);
             EV_CURTP -> SetTotalFail (0, site);
        }
    }
    //
    //  Clear Final Report
    //
    if ((summary_opt == EV_CLEAR_FINAL) || ((summary_opt == EV_OUTPUT_FINAL) && (EV_CURTP -> GetClearFinal ()))) {
        if (NumBins == 0) {
            NumBins =  EV_GetObjectPtrList (obj_list, 4096, EV_BIN);
            tr_assert (NumBins < 4096);
        }
        for (int bin = 0; (bin < NumBins); bin++)
        {
            ((EVO_Bin *) obj_list[bin]) -> ResetFinalCounts ();
            {
                // Reset for QA as well
                QARunningContext ctx;
                ((EVO_Bin *) obj_list[bin]) -> ResetFinalCounts ();
            }
        }
        EV_CURTP->SetTotalPassFinal(0);
        EV_CURTP->SetTotalFailFinal(0);

        // clear TSR summary
        UTLTsrDatabase::GetTSR().Reset();
        {
            // Reset for QA as well
            QARunningContext ctx;
            UTLTsrDatabase::GetTSR().Reset();
        }

        //
        //  Clear the loaded sites
        //
        ev_SiteIterator Iter (&EV_CURTP -> GetLoadedSites ());
        for (ev_SiteNumber site = Iter.Start (); Iter.Done () == FALSE; site = Iter.Next ()) {
             EV_CURTP -> SetTotalPassFinal (0, site);
             EV_CURTP -> SetTotalFailFinal (0, site);
        }
    }

    EV_CURTP->SummaryNotify ( summary_opt ); // 105275 notify tools of summary
    TR_DEBUG0 (GHOST, BIT_22, FALSE, "Exit ev_execute_summary()");
}

extern void UTL_ResyncUnisonSites();
class SetAllSitesLoaded
{
public:
    SetAllSitesLoaded() : 
        SaveOverallSelected(EV_CURTP -> GetOverallSelectedSites()),
        SaveSelected(EV_CURTP -> GetSelectedSites()),
        SaveEnabled(EV_CURTP -> GetEnabledSites()),
        SaveActive(EV_CURTP -> GetActiveSites())
    {
        EV_CURTP -> GetOverallSelectedSites() = EV_CURTP -> GetOverallLoadedSites();
        EV_CURTP -> GetSelectedSites() = EV_CURTP -> GetLoadedSites();
        EV_CURTP -> GetEnabledSites() = EV_CURTP -> GetLoadedSites();
        EV_CURTP -> GetActiveSites() = EV_CURTP -> GetLoadedSites();

        UTL_ResyncUnisonSites();
    }
    ~SetAllSitesLoaded()
    {    
        EV_CURTP -> GetOverallSelectedSites() = SaveOverallSelected;
        EV_CURTP -> GetSelectedSites() = SaveSelected;
        EV_CURTP -> GetEnabledSites() = SaveEnabled;
        EV_CURTP -> GetActiveSites() = SaveActive;

        UTL_ResyncUnisonSites();
    }
private:
    ev_SiteInfo SaveOverallSelected, SaveSelected, SaveEnabled, SaveActive;
};


void
ev_summary_event (ev_summary_param1 summary_opt, bool unload)
{
    SetAllSitesLoaded ctx;

    // Final if Final set and summart type is partial or final.
    bool DoFinalUpdate = EV_CURTP->GetUpdateFinal() && (summary_opt == EV_OUTPUT_PARTIAL || summary_opt == EV_OUTPUT_FINAL);
    if (DoFinalUpdate == TRUE) {
        utl_UpdateBinCounts();
        if (peRunStartHappened) {
            Uxi::runSummaryProgramEvent(); // full run summary (remember, run - not lot - summary here)
            peRunStartHappened = false;
        }
        ev_update_start_of_lot(false);
        // ProgramEvent lot start needed can't be set in ev_end_of_lot_event (like you might think) because
        // it is only called by UTL_DLOG::EndOfLotEvent...and no where else - and that's a customer user-code function!
        // Strangely enough, our internal code doesn't use ev_end_of_lot_event
        if (summary_opt == EV_OUTPUT_FINAL) {
            peLotStartNeeded = true;
        } 
    }
    // check if this is a non-final summary (ie a partial run summary as a FinalUpdate, EV_OUTPUT_PARTIAL is actually a full run summary)
    else if (summary_opt == EV_OUTPUT_PARTIAL || summary_opt == EV_OUTPUT_FINAL)
    {
        Uxi::runSummaryProgramEvent(); // partial run summary (ie not FinalUpdate)
    }

   
    UTLDatalogMethod::SetUnloadFlag(unload);
    UTLDatalogMethod::FlushBuffers();
    UTLDatalogMethod::DoSummary((summary_opt == EV_OUTPUT_FINAL) ? false : true, unload);
    UTLDatalogMethod::FlushBuffers();

    ev_execute_summary(summary_opt,0,unload);

    //Check if we need to reset the serial number.  Should be done for FINAL Sumary
    if ((summary_opt == EV_OUTPUT_FINAL) && (EV_CURTP->GetUpdateFinal() == true))
        EV_CURTP->SetNextSerial(1);
}

void 
ev_end_of_lot_event()
{
    TR_DEBUG0 (GHOST, BIT_22, FALSE, "Enter ev_end_of_lot_event()");
    EV_CURTP->EndOfLot();

    // Set the summary switches...
    EV_CURTP->SetClearFinal(TRUE);   // ...clear lot counters
    EV_CURTP->SetUpdateFinal(TRUE);  // ...add Sublot totals to Lot counts
    EV_CURTP->SetClearPartial(TRUE); // ...and clear Sublot counts
    ev_summary_event (EV_OUTPUT_FINAL, false);

    UTLDatalogMethod::DoCollection("EndOfLot");
    EV_CURTP -> SetLotRetest(false);		// reset for next Lot
}

void
ev_set_end_of_wafer_event_flag(bool flag)
{
    startOfWaferEventHappened = flag;
}

void 
ev_start_of_wafer_event()
{
    TR_DEBUG0 (GHOST, BIT_22, FALSE, "Enter ev_start_of_wafer_event()");
    EVO_WaferDescriptor *WaferDes = (EVO_WaferDescriptor *) EV_CURTP -> GetActiveWaferMap ();
    if (WaferDes != NULL)
        WaferDes -> ResetPoints ();
    EV_CURTP->StartOfWafer();  // Moved after the wafer/points are reset,
                               // so the tool can find out. 108279 VG
    EV_CURTP->UpdateWaferId(); // use NextWaferId as WaferId.
    if ((EV_CURTP->GetActiveWaferMap() != NULL) && (EV_CURTP->GetWaferId()) && (EV_CURTP->GetWaferId()[0] != '\0')) {
        UTLDatalogMethod::DoStartOfWafer();
        doTemsStartOfLotAndWafer(true);
    }
    startOfWaferEventHappened = true;
    EV_CURTP->EVXStateNotification(EVX_PROGRAM_WAFER_START, "Start Of Wafer Complete"); 
}

void 
ev_update_start_of_lot(bool is_start)
{
    static bool StartOfLotNeeded = true;
    if (is_start) {
        if (StartOfLotNeeded) {
            UTL_ProcessEvent(UTL_START_LOT_EVENT);
        }
        StartOfLotNeeded = false;
    }
    else
        StartOfLotNeeded = true;
}

void 
ev_end_of_wafer_event()
{
    TR_DEBUG0 (GHOST, BIT_22, FALSE, "Enter ev_end_of_wafer_event()");
    EV_CURTP->EndOfWafer();

    EVO_WaferDescriptor *WaferDes = (EVO_WaferDescriptor *) EV_CURTP -> GetActiveWaferMap ();
    if (WaferDes != NULL) 
    {
        if(get_execfp( IO_WMAP ) != NULL)
            UTLDatalogMethod::DoCollection("EndOfWafer");
    }

    // Automatic Sublot Summary has to come AFTER EndOfWafer dlog
    // event for STDF datalog records to be in the proper order...

    // First set the summary switches...
    EV_CURTP->SetClearFinal(FALSE);  // Don't clear lot counters...
    EV_CURTP->SetUpdateFinal(TRUE);  // ...add Sublot totals to Lot counts...
    EV_CURTP->SetClearPartial(TRUE); // ...and clear Sublot counts.

    // Set flag so Summary dlog event will close the dlog file if the file frequency
    // is set to one file per wafer...
    UTLDatalogMethod::SetEndOfWaferFlag(true);

    // Now generate the actual summary...
    ev_summary_event (EV_OUTPUT_PARTIAL, false);

    // get ready for next wafer...
    EV_CURTP->IncrementNextWaferId ();

    UTLDatalogMethod::SetEndOfWaferFlag(false);
    startOfWaferEventHappened = false;
}

