// ***************************************************************************** 
// XS_BurstLoader.cpp
// PatternBurst pattern load executive for XS digital.
// ***************************************************************************** 

#include <vector>

// ---------------------------------------------------------------------------
// Legacy enVision include files
// ---------------------------------------------------------------------------

#ifndef PATTERN_LOAD_H
#endif

#ifndef RTTS_STUBS_H
#include <rtts_stubs.h>
#endif

// ---------------------------------------------------------------------------
// Unison include files
// ---------------------------------------------------------------------------
#include "XS_DSPSend.h"

#include "XS_BurstLoader.h"


#include "VirtualSegmentAllocator.hxx"

#ifndef PIN_SUPPORT_H
#endif

#include "XS_WFCompiler.h"

#undef TC
#include <boost/foreach.hpp>
#include <sstream>
#include <iomanip>
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// External reference declaration
extern boolean IsDVMExecMode (EVP_ExecutionMode);

extern int GetNumUserCycles (EVP_ExecutionMode);

int XSGetLoaderPatType (UTLPatternType pat_type)
{
    switch (pat_type.GetPatternContent()) {
      case XS_DPM_PAT:          return EVr_DPM;
      case XS_CPM_PAT:		return EVr_CPM;
        
      case UTL_KAP_PAT:		return EVr_KAP;
        
      case UTL_END_PATTERN_CONTENT_TYPES:	return -1;
    }
    return -1;		/*Added for Insure++ */
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

using namespace UTL;

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

static bool xs_HasXSPins()
{
    int activeDigitalId = UTLTestProgSupport::GetActiveDigitalID();
    XS::WFCompiler *active_wfc = XS::WFCompilerManager::instance() -> GetWFCompiler(activeDigitalId, false);
    return (active_wfc != NULL) ? active_wfc -> HasXSPins() : true;
}

// ---------------------------------------------------------------------------
// Definition for Class XS_BurstLoaderManager
// ---------------------------------------------------------------------------

// Static singleton pointer
XS_BurstLoaderManager *XS_BurstLoaderManager::m_instance = 0;

// ---------------------------------------------------------------------------

XS_BurstLoaderManager::XS_BurstLoaderManager (void) :
    m_burstLoaderArray ()
{
    // Intentionally kept blank
} // XS_BurstLoaderManager::XS_BurstLoaderManager ()

// ---------------------------------------------------------------------------

// Destructor of XS_BurstLoaderManager object
XS_BurstLoaderManager::~XS_BurstLoaderManager (void)
{
    for (std::vector<XS_BurstLoader*>::iterator iter(m_burstLoaderArray.begin ()); iter != m_burstLoaderArray.end (); ++iter) {
        if (*iter) {
            delete (*iter);
        } // if (*iter)
    } // for (std::vector<XS_BurstLoader*>::iterator iter(m_burstLoaderArray.begin ()); ...)
    m_burstLoaderArray.clear ();
} // XS_BurstLoaderManager::~XS_BurstLoaderManager ()

// ---------------------------------------------------------------------------

// Returns singleton instance of XS_BurstLoaderManager object
XS_BurstLoaderManager *
XS_BurstLoaderManager::Instance (void)
{
    if (m_instance == 0) {
        m_instance = new XS_BurstLoaderManager ();
    } // if (m_instance == 0)
    return (m_instance);
} // XS_BurstLoaderManager::Instance ()

// ---------------------------------------------------------------------------

// Get XS_BurstLoader instance for given id (if found), or create one (if not found)
XS_BurstLoader *
XS_BurstLoaderManager::GetBurstLoader (unsigned int id)
{
    XS_BurstLoader *return_loader = NULL;
    if (id >= 0) {
        // if id is beyond the array bounds, resize the array
        if (id >= m_burstLoaderArray.size ()) {
            m_burstLoaderArray.resize (id + 8);  // 8 is arbitary to allocate large enough, so we do not have to resize often
        } // if (id >= m_burstLoaderArray.size ())
        return_loader = m_burstLoaderArray[id];
        // if needed, create an instance of XS_BurstLoaderExec
        if (return_loader == NULL) {
            return_loader = new XS_BurstLoader (id);
            m_burstLoaderArray[id] = return_loader;
        } // if (m_burstLoaderArray[id] == NULL)
    } // if (id >= 0)
    return (return_loader);
} // XS_BurstLoaderManager::GetBurstLoader ()

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Definition for Class XS_BurstLoader
// ---------------------------------------------------------------------------

XS_BurstLoader::XS_BurstLoader (unsigned int id) :
    ID (id),
    XS_PatternLVIdArray (),
    LoaderStatus (XS_DBL_VIRGIN)
{
    TR_DEBUG1 (PSEQ_SUPPORT, BIT_28, FALSE, "XS_BurstLoader::XS_BurstLoader (%d) called", id);
    // Intentionally kept blank
} // XS_BurstLoader::XS_BurstLoader ()

// ---------------------------------------------------------------------------

XS_BurstLoader::XS_BurstLoader (const XS_BurstLoader &other) :
    ID (other.ID),
    XS_PatternLVIdArray (other.XS_PatternLVIdArray),
    LoaderStatus (other.LoaderStatus)
{
    TR_DEBUG0 (PSEQ_SUPPORT, BIT_28, FALSE, "XS_BurstLoader::XS_BurstLoader (other) called");
    // Intentionally kept blank
} // // XS_BurstLoader::XS_BurstLoader ()

// ---------------------------------------------------------------------------

XS_BurstLoader::~XS_BurstLoader (void)
{
    TR_DEBUG1 (PSEQ_SUPPORT, BIT_28, FALSE, "XS_BurstLoader::~XS_BurstLoader (), for ID = %d called", ID);
    ID = 0;
    XS_PatternLVIdArray.clear ();
    LoaderStatus = XS_DBL_VIRGIN;
} // XS_BurstLoader::~XS_BurstLoader ()

// ---------------------------------------------------------------------------

XS_BurstLoader &
XS_BurstLoader::operator= (const XS_BurstLoader &other)
{
    ID = other.ID;
    XS_PatternLVIdArray = other.XS_PatternLVIdArray;
    LoaderStatus = other.LoaderStatus;
    return (*this);
} // XS_BurstLoader::operator= ()

// ---------------------------------------------------------------------------

unsigned int
XS_BurstLoader::GetID (void) const
{
    return (ID);
} // XS_BurstLoader::GetID ()

//
// overlay this burst's CPM patterns, load the KA transition vector, etc.
void XS_BurstLoader::PrepareForBurstExecution(XS_PatternLV* )
{
    UTLBurstLoaderSupport LdrSupport (GetID ());

    // Make sure all the CPM patterns required for current thread are in memory
    PatternManagement::EnsureThreadInMemory (GetID());

    // update physical load addresses for CPM patterns
    UpdateCPMPhysicalAddr();

    //
    // See if this burst includes a CPM pattern requiring KeepAlive modifications
    UTL::Pattern kapPattern = UTLBurstExecSupport::GetActiveKAP();
    UTLPatternSupport kapPatternSupport;
    if (kapPattern.Valid()) 
        kapPatternSupport = UTLPatternSupport(kapPattern.GetIdentifier());
    int numPatterns = LdrSupport.GetNumPatterns();
    bool cpmOverlayNeedsUpdate = false;
    for (int patternIdx = 0; patternIdx < numPatterns; patternIdx++)
    {
        UTLPatternSupport patSupport = LdrSupport.GetPattern(patternIdx);
        UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
        // Iterate digital slices
        for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
            XS_PatternLV* patternLV = XS_PatternLVManager::Instance()->GetPatternLV (patSupport, XS_CPM_PAT, *dsIter);
            // If this is a CPM pattern and it has STOP_KA and it has not
            // already been modified to work with this keep alive pattern then
            // we need to update it. This should only happen in the last executable
            // pattern of the burst. We are relying on upstairs validation to ensure that.
            if (patternLV && patternLV->HasStopKA())
            {
                XS_PatternLV *kap_pat = NULL;
                if (kapPatternSupport.Valid())
                {
                    static unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("FX");
                    UTLPatternType kpatType(UTL_KAP_PAT, digital_typeid, (*dsIter).GetDataRatio());
                    UTLInstrPatVarSupport kpat_translv = 
                        kapPatternSupport.GetTranslatedPatternVar(*dsIter, kpatType); 
                    kap_pat = XS_PatternLVManager::Instance()->GetPatternLV(kpat_translv.GetID());
                }
                // We only need to update this CPM pattern if it's not currently paired
                // with the selected keep alive pattern.
                if (patternLV->KeepAliveHasChanged(kap_pat))
                {
                    XS::SliceSegContext scxt(*dsIter);	// This will setup SEGEN to the correct values
                    // StartOfPatternLoad begins the CPM overlay save process
                    if (cpmOverlayNeedsUpdate == false)
                    {
                        StartOfPatternLoad(false);
                        cpmOverlayNeedsUpdate = true;
                    }
                    // this function will copy the first vector of the keep alive
                    // pattern onto the last vector of the CPM pattern. It should
                    // flag CPM overlay dirty.
                    patternLV->LoadMsdiKATransitionVector (kap_pat);
                }
            }
            XS_PatternLV* dpmPatternLV = XS_PatternLVManager::Instance()->GetPatternLV (patSupport, XS_DPM_PAT, *dsIter);
            //
            // If this is a scan pattern, write the scan configuration registers to configure the muxes for this pattern
            if (dpmPatternLV)
                dpmPatternLV->LoadScanSetup();
        }
    }
    // EndOfPatternLoad will cause CPM overlay to copy the CPM pattern memory to DPM
    if (cpmOverlayNeedsUpdate)
        EndOfPatternLoad();
}

// ---------------------------------------------------------------------------
static std::vector<pair<int, int> > GetPatternLVIds (UTLPatternSupport utlpat)
{
    static unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("FX");
    std::vector<pair<int, int> > rval;
    std::vector<int> patContentVector = { XS_DPM_PAT, XS_CPM_PAT, UTL_KAP_PAT };

    UTLDigitalSliceIter dsIter = utlpat.GetDigitalSliceIter();
    // Iterate digital slices
    for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
        // Get the PatternLVs for the pattern types
        for (auto itr(patContentVector.begin()), etr(patContentVector.end()); itr != etr; ++itr)
        {
            UTLPatternType patType(*itr, digital_typeid, (*dsIter).GetDataRatio());
            UTLInstrPatVarSupport utl_pat = utlpat.GetTranslatedPatternVar((*dsIter), patType);
            if (utl_pat.Valid())
                rval.push_back (make_pair (utl_pat.GetID(), (int)(*dsIter)));
        }
    } // for
    return rval;
}

bool
XS_BurstLoader::ExecuteEvent (int event, int data)
{
    bool rval = true;
    TR_DEBUG2 (PSEQ_SUPPORT, BIT_28, FALSE, "Enter XS_BurstLoader::ExecuteEvent (event = %d) for ID = %d", event, GetID ());
    switch (event) {
    case UTL_BL_EVALUATE:            
        Evaluate (); 
        break;
    case UTL_BL_ALLOCATE:            
        AllocateBurst (); 
        break;
    case UTL_BL_START_PATTERN_LOAD:  
        StartOfPatternLoad(data == 1); 
        break;
    case UTL_BL_END_PATTERN_LOAD:    
        EndOfPatternLoad(); 
        break;
    case UTL_BL_DEALLOC_PID:   
        {
            UTLPatternSupport patSupport(data); // data = TIPatternId
            std::vector<pair<int,int> > lvids = GetPatternLVIds (patSupport);
            for (std::vector<pair<int,int> >::const_iterator lvidsIter = lvids.begin(); 
                  lvidsIter != lvids.end(); lvidsIter++)
            {
                XS_PatternLV *lv = XS_PatternLVManager::Instance()->GetPatternLV(lvidsIter->first);
                int pid = (lv) ? lv->GetPID() : EVe_PT_BAD_ID;
                if (pid != EVe_PT_BAD_ID)
                    ev_PT_dealloc (pid);
            }
        }
        break;
    case UTL_BL_DEALLOC_PMID:  /* Not Supported */ 
        break;
    case UTL_BL_QUERY_CONTIG:  
        rval = NeedsContigLoading(data); 
        break;
    case UTL_BL_DEBUG_DUMP:    
        DebugDump (stdout, data);  // data = indent
        break;
    case UTL_BL_SUBMIT_PATTERN_INFO:
        SubmitPatternInfo();
        break;
    case UTL_BL_SUBMIT_PATTERN_TYPE_SUMMARY:
        SubmitPatternTypeSummary(data); // data = patSetupId
        break;
    case UTL_BL_SUBMIT_PATTERN_RES_SUMMARY:
        SubmitPatternResourceSummary(data); // data = patSetupId
        break;
    case UTL_BL_SUBMIT_BURST_TYPE_SUMMARY:
        SubmitPatternBurstTypeSummary();
        break;
    case UTL_BL_SUBMIT_BURST_RES_SUMMARY:
        SubmitPatternBurstResourceSummary();
        break;
    case UTL_BL_SUBMIT_FREE_USAGE_INFO:
        SubmitPatternFreeInfo();
        break;
    default: /* Unknown event. Not supported */ 
        break;
    } // switch
    TR_DEBUG2 (PSEQ_SUPPORT, BIT_29, FALSE, "Exit  XS_BurstLoader::ExecuteEvent (event = %d) for ID = %d", event, GetID ());
    return rval;
} // XS_BurstLoader::ExecuteEvent ()

//
// Read the physical load addresses for CPM pattern segments. This can change at burst exec time due to CPM overlay
void XS_BurstLoader::
UpdateCPMPhysicalAddr()
{
    for (vector<pair<int,int> >::iterator XS_PatternLVIdArrayIter = XS_PatternLVIdArray.begin(); 
          XS_PatternLVIdArrayIter != XS_PatternLVIdArray.end(); XS_PatternLVIdArrayIter++)
    {
        XS_PatternLV *xs_patternlv_ptr = XS_PatternLVManager::Instance () -> GetPatternLV (XS_PatternLVIdArrayIter->first);
        if (!xs_patternlv_ptr)
            continue;
        if (xs_patternlv_ptr -> GetPatternType ().GetPatternContent () == XS_CPM_PAT) {
            int pid = xs_patternlv_ptr -> GetPID();
            int address = ev_PT_size (TPA_0, EVr_BASE_ADDRESS, pid, NULL, NULL);
            if (address > EVe_RTTS_ERRORS)
              address = -1;
            xs_patternlv_ptr -> SetPhysicalAddr (address);
        }
    }
}

//
// Trigger the memory allocation of patterns in the thread. Notify each pattern to update its physical address
// Note: do we need to do something like this per burst for CPM overlay?
void
XS_BurstLoader::StartOfPatternLoad(bool firstPatternLoadFlag)
{
    // before loading any patterns, we need to do a global allocation
    if (firstPatternLoadFlag)
        VirtualSegmentAllocator::ComputeAndNotifyPidAddress();
    ev_PT_alloc (TPA_0, EVr_CPM, GetID(), EVr_PT_OVERLAY_PAT_LOAD, (int32) EVr_LOAD_PATTERNS, EVP_END_EXECUTE_MODE);
    UpdateCPMPhysicalAddr();
}

void
XS_BurstLoader::EndOfPatternLoad()
{
    ev_PT_alloc (TPA_0, EVr_CPM, -1, EVr_PT_OVERLAY_PAT_LOAD, (int32) EVr_LOAD_PATTERNS, EVP_END_EXECUTE_MODE);
}

//
// On X-Series, patterns need to be loaded contiguously if they are strict DPM pattern below a certain size
bool
XS_BurstLoader::NeedsContigLoading(int pattern)
{
    static unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("FX");
    UTLBurstLoaderSupport LdrSupport(GetID());
    UTLPatternSupport patSupport(LdrSupport.GetPattern(pattern));
    UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
    // Iterate digital slices
    for (dsIter.Begin(); !dsIter.End(); ++dsIter)
    {
        //
        // get the CPM portion of the pattern
        UTLPatternType cpatType(XS_CPM_PAT, digital_typeid, (*dsIter).GetDataRatio());
        UTLInstrPatVarSupport utl_cpm_pat = patSupport.GetTranslatedPatternVar(*dsIter, cpatType);
        if (utl_cpm_pat.Valid() == false)
        {
            // No CPM, see if there is DPM
            UTLPatternType dpatType(XS_DPM_PAT, digital_typeid, (*dsIter).GetDataRatio());
            UTLInstrPatVarSupport utl_dpm_pat = patSupport.GetTranslatedPatternVar(*dsIter, dpatType);
            XS_PatternLV *dpm_patlv = NULL;
            if (utl_dpm_pat.Valid())
            {
                // We have a DPM component, now check the size
                dpm_patlv = XS_PatternLVManager::Instance()->GetPatternLV(utl_dpm_pat.GetID());
                int num_vectors = (dpm_patlv) ? dpm_patlv->GetPatternSize() : 0;
                if (num_vectors > 0 && num_vectors < 16)
                    return (true);
            }
        }
    }
    return (false);
}

// ---------------------------------------------------------------------------

void
XS_BurstLoader::SetLoaderStatus (XS_BurstLoader_status_t status_bits)
{
    LoaderStatus = (XS_BurstLoader_status_t)(LoaderStatus | status_bits);
} // XS_BurstLoader::SetLoaderStatus ()

// ---------------------------------------------------------------------------

void
XS_BurstLoader::ResetLoaderStatus (XS_BurstLoader_status_t status_bits)
{
    LoaderStatus = (XS_BurstLoader_status_t)(LoaderStatus & ~status_bits);
} // XS_BurstLoader::ResetLoaderStatus ()


// ---------------------------------------------------------------------------

bool
XS_BurstLoader::HasStatusBits (XS_BurstLoader_status_t status_bits) const
{
    return (((LoaderStatus & status_bits) != XS_DBL_VIRGIN) ? true : false);
} // XS_BurstLoader::HasStatusBits ()

// ---------------------------------------------------------------------------
#define XS_DIGITAL_PATTERN_TYPE "FX"

void
XS_BurstLoader::Evaluate (void)
{
    TR_DEBUG1 (PSEQ_SUPPORT, BIT_28, FALSE, "Enter XS_BurstLoader::Evaluate () for ID = %d", GetID ());
    static unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId(XS_DIGITAL_PATTERN_TYPE);

    // Step 1 : Build-up / Update the XS_PatternLVIdArray
    vector<pair<int,int> >::iterator it;
    vector<pair<int,int> > temp_XS_PatternLVIdArray;
    UTLBurstLoaderSupport LdrSupport (GetID ());
    //
    // Iterate over patterns in the burst
    int NumPats = LdrSupport.GetNumPatterns();
    for (int ii = 0; ii < NumPats; ii++) {
        UTLPatternSupport patSupport = LdrSupport.GetPattern(ii);
        std::vector<pair <int,int> > patternLVids = GetPatternLVIds (patSupport);
        temp_XS_PatternLVIdArray.insert (temp_XS_PatternLVIdArray.end(), patternLVids.begin(), patternLVids.end());
    }
    //
    // Get the transaction counters for the patterns
    std::map<XS_PatternLV*,uint64_t> temp_patternLVToTCMap;
    for (vector<pair<int,int> >::iterator it = temp_XS_PatternLVIdArray.begin(); 
          it != temp_XS_PatternLVIdArray.end(); it++)
    {
        XS_PatternLV *xs_patternlv_ptr = XS_PatternLVManager::Instance () -> GetPatternLV (it->first);
        temp_patternLVToTCMap.insert(make_pair(xs_patternlv_ptr, xs_patternlv_ptr->GetTCValue()));
    }

    // Compare the temp_XS_PatternLVIdArray with XS_PatternLVIdArray
    if (XS_PatternLVIdArray != temp_XS_PatternLVIdArray || patternLVToTCMap != temp_patternLVToTCMap) {
        TR_DEBUG0 (PSEQ_SUPPORT, BIT_29, FALSE, "  Inside XS_BurstLoader::Evaluate () - Change detected in XS_PatternLVIdArray");
        // Mark the loader dirty for allocation, validation, loading
        XS_PatternLVIdArray = temp_XS_PatternLVIdArray;
        patternLVToTCMap = temp_patternLVToTCMap;

        // Mark the Loader dirty for next stages
        SetLoaderStatus ((XS_BurstLoader_status_t)(XS_DBL_NEEDS_VALIDATION | XS_DBL_NEEDS_ALLOCATION | XS_DBL_NEEDS_LOAD));
    } // if (XS_PatternLVIdArray != temp_XS_PatternLVIdArray)

    // Step 2 : Validation stage
    if (HasStatusBits (XS_DBL_NEEDS_VALIDATION) == true) {
        bool validation_status = true;
        // Step 2a: Validate - LC, LCR Micro-instruction usage
        ResetLoaderStatus ((XS_BurstLoader_status_t)(XS_DBL_CONTAINS_LC_MICRO | XS_DBL_CONTAINS_LCR_MICRO));
        EV_String pattern_using_lc_lcr;
        bool combined_lc_micro = false, combined_lcr_micro = false;
        for (it = XS_PatternLVIdArray.begin (); it < XS_PatternLVIdArray.end (); it++) {
            bool lc_micro = false, lcr_micro = false;
            XS_PatternLV *xs_patternlv_ptr = XS_PatternLVManager::Instance () -> GetPatternLV (it->first);
            if (xs_patternlv_ptr != NULL) {
                xs_patternlv_ptr -> CheckForLCn_LCRn_MicroInstr (lc_micro, lcr_micro);
                combined_lc_micro |= lc_micro;
                combined_lcr_micro |= lcr_micro;
                if ((lc_micro == true) && (lcr_micro == true)) {
                    pattern_using_lc_lcr.concatSprintf ("Pattern %s contains LC and LCR\n", EV_NS(xs_patternlv_ptr -> GetName ()));
                }
                else if (lc_micro == true) {
                    pattern_using_lc_lcr.concatSprintf ("Pattern %s contains LC\n", EV_NS(xs_patternlv_ptr -> GetName ()));
                }
                else if (lcr_micro == true) {
                    pattern_using_lc_lcr.concatSprintf ("Pattern %s contains LCR\n", EV_NS(xs_patternlv_ptr -> GetName ()));
                }
            } // if (xs_patternlv_ptr != NULL)
        } // for (it = XS_PatternLVIdArray.begin (); ...)
        TR_DEBUG2 (PSEQ_SUPPORT, BIT_29, FALSE, "  Inside XS_BurstLoader::Evaluate () - combined_lc_micro = %d, combined_lcr_micro = %d", combined_lc_micro, combined_lcr_micro);
        if (combined_lc_micro == true) {
            SetLoaderStatus (XS_DBL_CONTAINS_LC_MICRO);
        } // if (combined_lc_micro == true)
        if (combined_lcr_micro == true) {
            SetLoaderStatus (XS_DBL_CONTAINS_LCR_MICRO);
        } // if (combined_lcr_micro == true)
        if ((combined_lc_micro == true) && (combined_lcr_micro == true)) {
            EV_String errMsg;
            errMsg.sprintf ("Pattern Burst %s: Pattern evaluation error. Detected usage of both LC and LCR micro-instructions as part pattern burst. Only one is supported per pattern burst.\n%s", (const char *)LdrSupport.GetParentName (), pattern_using_lc_lcr.getString ());
            LdrSupport.DisplayError (0, UTLBaseWrapper::Warning, errMsg.getString ());
            validation_status = false;
            LdrSupport.SetErrorStatus (UTL_BL_ERROR_EVALUATE);
        } // if ((combined_lc_micro == true) && ...)
        //
        // Validate - Scan setup compatibility
        UTLDigitalSliceIter dsIter = LdrSupport.GetDigitalSliceIter();
        // Validate scan setup per digital slice
        for (dsIter.Begin(); !dsIter.End(); ++dsIter)
        {
            const XS_PatternLV *referencePatlv = NULL;
            for (it = XS_PatternLVIdArray.begin(); it < XS_PatternLVIdArray.end(); it++)
            {
                XS_PatternLV *xs_patternlv_ptr = XS_PatternLVManager::Instance()->GetPatternLV(it->first);
                if (xs_patternlv_ptr != NULL && it->second == (int)*dsIter)
                {
                    if (xs_patternlv_ptr->HasScanConfiguration())
                    {
                        if (referencePatlv == NULL)
                            referencePatlv = xs_patternlv_ptr;
                        else if (!xs_patternlv_ptr->HasCompatibleScanConfiguration(referencePatlv))
                        {
                            EV_String errMsg;
                            errMsg.sprintf("Pattern Burst %s: Pattern evaluation error. Detected mismatch of scan configuration between burst patterns. Pattern %s has the scan pins:%s, while pattern %s has the scan pins %s.",
                                           (const char *)LdrSupport.GetParentName(),
                                           EV_NS(referencePatlv->GetName()),
                                           EV_NS((const char *)referencePatlv->GetScanPins().GetName()),
                                           EV_NS(xs_patternlv_ptr->GetName()),
                                           EV_NS((const char *)xs_patternlv_ptr->GetScanPins().GetName()));
                            LdrSupport.DisplayError(0, UTLBaseWrapper::Warning, errMsg.getString());
                            validation_status = false;
                            LdrSupport.SetErrorStatus(UTL_BL_ERROR_EVALUATE);
                        }
                    }
                }
            }
        }

        // Step 2c: Validate - ExecMode compatibility
        //int loader_exec_mode = -1;
        int overall_data_ratio = -1;
        for (it = XS_PatternLVIdArray.begin (); it < XS_PatternLVIdArray.end (); it++) {
            XS_PatternLV *xs_patternlv_ptr = XS_PatternLVManager::Instance () -> GetPatternLV (it->first);
            if (xs_patternlv_ptr != NULL) {
                int pattern_data_ratio = xs_patternlv_ptr -> GetPatternType ().GetDataRatio ();
                if (pattern_data_ratio != overall_data_ratio && overall_data_ratio != -1) {
                    EV_String errMsg;
                    errMsg.sprintf ("Pattern Burst %s: Pattern evaluation error. Detected mismatch of execution modes between burst patterns. Burst DataRatio = %d, where as pattern '%s' DataRatio = %d.", (const char *)LdrSupport.GetParentName (), xs_patternlv_ptr -> GetDataRatio(), EV_NS(xs_patternlv_ptr -> GetName ()), xs_patternlv_ptr->GetPatternType().GetDataRatio ());
                    LdrSupport.DisplayError (0, UTLBaseWrapper::Warning, errMsg.getString ());
                    validation_status = false;
                    LdrSupport.SetErrorStatus (UTL_BL_ERROR_EVALUATE);
                } // if (xs_patternlv_ptr -> GetPatternExecMode () != loader_exec_mode)
                else if (overall_data_ratio == -1)
                {
                    overall_data_ratio = pattern_data_ratio;
                    //loader_exec_mode = xs_patternlv_ptr -> GetDataRatio();
                }
            } // if (xs_patternlv_ptr != NULL)
            else {
                EV_String errMsg;
                errMsg.sprintf ("Pattern Burst %s: Pattern evaluation error. Missing tester specific pattern load variation for pattern id %d.", (const char *)LdrSupport.GetParentName (), (it->first));
                LdrSupport.DisplayError (0, UTLBaseWrapper::Warning, errMsg.getString ());
                validation_status = false;
                LdrSupport.SetErrorStatus (UTL_BL_ERROR_EVALUATE);
            } // else part of (xs_patternlv_ptr != NULL)
        } // for (it = XS_PatternLVIdArray.begin (); ...)
        // Step 2d: Validate - No Keep Alive reference in reference patterns
        // HELP, Niraj - Pending. How to find whether given pattern is reference pattern or composite pattern
        // Step 2e: Validate - DSP Send pattern conflicting with DPM patterns
        bool contains_dsp_send_pat = false, contains_dpm_pat = false;
        for (it = XS_PatternLVIdArray.begin (); it < XS_PatternLVIdArray.end (); it++) {
            XS_PatternLV *xs_patternlv_ptr = XS_PatternLVManager::Instance () -> GetPatternLV (it->first);
            if (xs_patternlv_ptr != NULL) {
                if (xs_patternlv_ptr -> GetPatternType ().GetPatternContent () == XS_CPM_PAT) {
                    contains_dsp_send_pat |= xs_patternlv_ptr -> ContainsDspSendMicroInstr ();
                } // if (xs_patternlv_ptr -> GetPatternType ().GetPatternContent () == XS_CPM_PAT)
                else if (xs_patternlv_ptr -> GetPatternType ().GetPatternContent () == XS_DPM_PAT) {
                    contains_dpm_pat = true;
                } // else if (xs_patternlv_ptr -> GetPatternType ().GetPatternContent () == XS_DPM_PAT)
            } // if (xs_patternlv_ptr != NULL)
        } // for (it = XS_PatternLVIdArray.begin (); ...)
        TR_DEBUG2 (PSEQ_SUPPORT, BIT_29, FALSE, "  Inside XS_BurstLoader::Evaluate () - contains_dsp_send_pat = %d, contains_dpm_pat = %d", contains_dsp_send_pat, contains_dpm_pat);
        if ((contains_dsp_send_pat == true) && (contains_dpm_pat == true)) {
            EV_String errMsg;
            errMsg.sprintf ("Pattern Burst %s: Pattern evaluation error. Detected usage of both DSP Send and DPM. Only one is supported per pattern burst.", (const char *)LdrSupport.GetParentName ());
            LdrSupport.DisplayError (0, UTLBaseWrapper::Warning, errMsg.getString ());
            validation_status = false;
            LdrSupport.SetErrorStatus (UTL_BL_ERROR_EVALUATE);
        } // if ((contains_dsp_send_pat == true) && ...)
        if (contains_dsp_send_pat == true) {
            SetLoaderStatus (XS_DBL_CONTAINS_DSP_SEND);
        } // if (contains_dsp_send_pat == true)
        else {
            ResetLoaderStatus (XS_DBL_CONTAINS_DSP_SEND);
        } // else part of if (contains_dsp_send_pat == true)
        // If no validation error, clear the validation dirty flag
        if (validation_status == true) {
            ResetLoaderStatus (XS_DBL_NEEDS_VALIDATION);
        } // if (validation_status == true)
    } // if (HasStatusBits (XS_DBL_NEEDS_VALIDATION) == true)
    TR_DEBUG1 (PSEQ_SUPPORT, BIT_29, FALSE, "Exit  XS_BurstLoader::Evaluate () for ID = %d", GetID ());
} // XS_BurstLoader::Evaluate ()

// ---------------------------------------------------------------------------

// The AllocateBurst method is called as the Loader Allocate method. The software expects that the pattern 
// memory is properly allocated given the contiguous rules and any incremental changes in allocation result in
// properly marking of patterns for reload. Upon a pattern allocation it is expected that a physical address
// is reported back to the Pattern object through the BurstLoader. In the case of an array of contiguous patterns
// it is also expected that the vector offset into the array is reported to the Pattern object through the
// BurstLoader.
// For the XS pattern allocation the software will use legacy ev_PT_alloc () driver.
void
XS_BurstLoader::AllocateBurst (void)
{
    TR_DEBUG1 (PSEQ_SUPPORT, BIT_28, FALSE, "Enter XS_BurstLoader::AllocateBurst () for ID = %d", GetID ());
    if ((HasStatusBits (XS_DBL_NEEDS_ALLOCATION) == true) && xs_HasXSPins()) {
        bool allocation_status = true;
        UTLBurstLoaderSupport LdrSupport (GetID ());
        ev_PT_alloc (TPA_0, EVr_CPM, -1, EVr_PT_OVERLAY_PAT_LOAD, (int32) EVr_LOAD_PATTERNS, EVP_END_EXECUTE_MODE);
        boolean need_mod8_allocation = ev_conf.GetSystemTestChAttr ().IsAttrFlagSet (evAttr_MD32CH);
        bool need_allocation = false, needs_cpm_global_manager_update = false;
        //
        // Do the scan setup calculation. We need this so that GetPatternSize will accurately reflect the size
        // for scan patterns.
        for (vector<pair<int,int> >::iterator it = XS_PatternLVIdArray.begin (); it < XS_PatternLVIdArray.end (); it++) {
            bool lc_micro = false, lcr_micro = false;
            XS_PatternLV *xs_patternlv_ptr = XS_PatternLVManager::Instance () -> GetPatternLV (it->first);
            if (xs_patternlv_ptr != NULL) {
                xs_patternlv_ptr -> ScanSetup();
            }
        }
        // Step 1 : Find out whether there is any need do allocation
        for (vector<pair<int,int> >::iterator it = XS_PatternLVIdArray.begin (); it < XS_PatternLVIdArray.end (); it++) {
            XS_PatternLV *xs_patternlv_ptr = XS_PatternLVManager::Instance () -> GetPatternLV (it->first);
            if (xs_patternlv_ptr != NULL) {
		int pid_new_NumVecs = xs_patternlv_ptr->GetPatternSize ();
                int memory_pat_type = XSGetLoaderPatType (xs_patternlv_ptr -> GetPatternType ());
                EVP_ExecutionMode loader_exec_mode = xs_patternlv_ptr -> GetDataRatio();
                int pid = xs_patternlv_ptr -> GetPID ();
                if (pid > 0) {
                    int pid_old_NumVecs = ev_PT_size (TPA_0, EVr_PID, pid, NULL, NULL);
                    if (pid_old_NumVecs == EVe_PT_BAD_ID)
                    {
                        EV_String errMsg;
                        errMsg.sprintf ("Pattern Burst %s: Pattern allocation error. Pattern %s has pre-exising bad pid.", xs_patternlv_ptr -> GetName());
                        LdrSupport.DisplayError (0, UTLBaseWrapper::Warning, errMsg.getString ());
                        LdrSupport.SetErrorStatus (UTL_BL_ERROR_ALLOCATE);
                        return;
                    }
		    if (memory_pat_type == EVr_DPM) {
			if (pid_new_NumVecs > pid_old_NumVecs || ((need_mod8_allocation == true) && (xs_patternlv_ptr -> GetPhysicalAddr () % 8))) {
                            TR_DEBUG4 (PSEQ_SUPPORT, BIT_29, FALSE, "  Inside XS_BurstLoader::AllocateBurst () - Need to deallocate pattern %s, pid = %d because new_NumVecs = %d, and old_NumVecs = %d", EV_NS(xs_patternlv_ptr -> GetName ()), pid, pid_new_NumVecs, pid_old_NumVecs);
                            // Deallocate and reset the pid of the PatternLV
                            ev_PT_dealloc(pid);
                            xs_patternlv_ptr -> SetPID (0);
			    xs_patternlv_ptr -> SetLoaderStatus (XS_PatternStale | XS_InitialLoad);
                            need_allocation = true;
                        } // if (pid_new_NumVecs > pid_old_NumVecs || ...
		    } // if (memory_pat_type == EVr_DPM)
		    else if (memory_pat_type == EVr_CPM) {

			/*
			if (pid_new_NumVecs > pid_old_NumVecs) {
                            // No need to deallocate the CPM pattern pid, instead simply let the global manager know of the change
                            VirtualSegmentAllocator::ClearPatternIdUsage (pid);
                            TR_DEBUG2 (PSEQ_SUPPORT, BIT_29, 0, "  Inside XS_BurstLoader::AllocateBurst () : Clearing CPM pid = %d (%s), from CPM GlobalManager", pid, EV_NS(xs_patternlv_ptr -> GetName ()));
                            need_allocation = true;
                            needs_cpm_global_manager_update = true;
			} // if (pid_new_NumVecs > pid_old_NumVecs)
			else {
                            needs_cpm_global_manager_update = true;
                            if (IsDVMExecMode (loader_exec_mode) == TRUE) {
                                // Check whether the underlying overlay needs reallocation
                                // Note: Under DVM mode the amount of storage for CPM Overlay is different
                                //       for PEC-HS, PEC-HD operating under 32 TCH mode.
                                ev_PT_cpm_overlay_size_check (pid);
                            } // if (IsDVMExecMode (loader_exec_mode) == TRUE)
			*/

			needs_cpm_global_manager_update = true;
			if (pid_new_NumVecs != pid_old_NumVecs) {
                            // No need to deallocate the CPM pattern pid, instead simply let the global manager know of the change
			    // VirtualSegmentAllocator::ClearPatternIdUsage (pid);
                            TR_DEBUG2 (PSEQ_SUPPORT, BIT_29, 0, "  Inside XS_BurstLoader::AllocateBurst () : Clearing CPM pid = %d (%s), from CPM GlobalManager", pid, EV_NS(xs_patternlv_ptr -> GetName ()));
                            need_allocation = true;
                            int newpid = ev_PT_alloc(pid, memory_pat_type, pid_new_NumVecs, EVr_PT_CPM_MEM_ADDR, EVr_LOAD_PATTERNS, loader_exec_mode);
			}
			else if (pid_new_NumVecs <= pid_old_NumVecs) {
			    if (IsDVMExecMode (loader_exec_mode) == TRUE) {
				// Check whether the underlying overlay needs reallocation
				// Note: Under DVM mode the amount of storage for CPM Overlay is different
				//       for PEC-HS, PEC-HD operating under 32 TCH mode.
				ev_PT_cpm_overlay_size_check (pid);
			    } // if (IsDVMExecMode (loader_exec_mode) == TRUE)
			}
		    } // if (memory_pat_type == EVr_CPM)
                } // if (pid > 0)
                else {
                    need_allocation = true;
                } // else part of if (pid > 0)
            } // if (xs_patternlv_ptr != NULL)
        } // for (vector<int>::iterator it = XS_PatternLVIdArray.begin (); ...)
        TR_DEBUG1 (PSEQ_SUPPORT, BIT_29, FALSE, "  Inside XS_BurstLoader::AllocateBurst () - need_allocation = %s", EV_NS(need_allocation ? "True" : "False"));
        // Step 2 : Do the allocation of memory (if needed)
        if (need_allocation == true) {
            for (vector<pair<int,int> >::iterator it = XS_PatternLVIdArray.begin (); it < XS_PatternLVIdArray.end (); it++) {
                XS_PatternLV *xs_patternlv_ptr = XS_PatternLVManager::Instance () -> GetPatternLV (it->first);
                if (xs_patternlv_ptr != NULL) {
		    int pid_new_NumVecs = xs_patternlv_ptr->GetPatternSize ();
                    int memory_pat_type = XSGetLoaderPatType (xs_patternlv_ptr -> GetPatternType ());
                    EVP_ExecutionMode loader_exec_mode = xs_patternlv_ptr->GetDataRatio();
                    int pid = xs_patternlv_ptr -> GetPID ();
                    if (pid == 0) { 
                        int pmid = xs_patternlv_ptr -> GetPmid ();
                        if ((memory_pat_type == EVr_DPM) && (xs_patternlv_ptr != NULL) && (xs_patternlv_ptr -> GetLoaderStatus () & XS_DiagLocationSet))
                            pid = ev_PT_alloc(it->second, xs_patternlv_ptr->GetPhysicalAddr (), pid_new_NumVecs, EVr_PT_DPM_MEM_ADDR, EVr_LOAD_PATTERNS, loader_exec_mode);
                        else
                            pid = ev_PT_alloc(it->second, memory_pat_type, pid_new_NumVecs, pmid, EVr_LOAD_PATTERNS, loader_exec_mode);

                        TR_DEBUG6 (PSEQ_SUPPORT, BIT_29, FALSE, "  Inside XS_BurstLoader::AllocateBurst () : ev_pt_alloc (mem_type = %d, num_vecs = %d, exec_mode = %d, pattern = %s of type %s) - pid = %d", memory_pat_type, pid_new_NumVecs, loader_exec_mode, EV_NS(xs_patternlv_ptr -> GetName ()), EV_NS(xs_patternlv_ptr -> GetPatternType ().GetName ()), pid);
                        if (pid >= EVe_RTTS_ERRORS) {
			    EV_String errMsg;
                            errMsg.sprintf ("Pattern Burst %s: Pattern allocation error. Failed to allocate '%d' vectors in %s memory for pattern '%s'.", (const char *)LdrSupport.GetParentName (), pid_new_NumVecs, ((memory_pat_type == EVr_CPM) ? "CPM" : "DPM"), EV_NS(xs_patternlv_ptr -> GetName ()));
                            LdrSupport.DisplayError (0, UTLBaseWrapper::Warning, errMsg.getString ());
                            LdrSupport.SetErrorStatus (UTL_BL_ERROR_EVALUATE);
                            allocation_status = false;
                        } // if (pid >= EVe_RTTS_ERRORS)
                        else {
                            // If its CPM pattern, we need to submit the pattern with size as pid_new_NumVecs
                            if (memory_pat_type == EVr_CPM) {
                                needs_cpm_global_manager_update = true;
                            } // if (memory_pat_type == EVr_CPM)
                            xs_patternlv_ptr -> SetPID (pid);
                            TR_DEBUG3 (PSEQ_SUPPORT, BIT_29, 0, "  Inside XS_BurstLoader::AllocateBurst () : Pattern %s is allocated at %d of memory_pat_type %d", EV_NS(xs_patternlv_ptr -> GetName ()), ev_PT_size (TPA_0, EVr_BASE_ADDRESS, xs_patternlv_ptr -> GetPID (), NULL, NULL), memory_pat_type);
                        } // else part of if (pid >= EVe_RTTS_ERRORS)
                    } // if (pid == 0)
                } // if (xs_patternlv_ptr != NULL)
            } // for (vector<int>::iterator it = XS_PatternLVIdArray.begin (); ...)
        } // if (need_allocation == true)
        // Step 3 : Now ensure CPM GlobalManager is up-to-date
        if ((allocation_status == true) && (needs_cpm_global_manager_update == true)) {
            
            int threadReloadId = LdrSupport.GetID();
            // If allocation was done for any pattern, clear the thread usage and re-submit all patterns
            if (need_allocation == true)
            {
                // Mark all the usage of patterns with threadReloadId invalid. Logic below
                // would submit new information for the current thread.
            VirtualSegmentAllocator::ClearThreadIdUsage (threadReloadId);
                TR_DEBUG1(PSEQ_SUPPORT, BIT_29, 0, "  Inside XS_BurstLoader::AllocateBurst () : Clearing CPM GlobalManager for threadReloadId = %d", threadReloadId);
            } // if (need_allocation == true)

            // Submit all the CPM pattern information to the GlobalManager
            for (vector<pair<int,int> >::iterator it = XS_PatternLVIdArray.begin(); it < XS_PatternLVIdArray.end(); it++)
            {
                XS_PatternLV *xs_patternlv_ptr = XS_PatternLVManager::Instance()->GetPatternLV(it->first);
                if (xs_patternlv_ptr != NULL)
                {
                    int memory_pat_type = XSGetLoaderPatType(xs_patternlv_ptr->GetPatternType());
                    if (memory_pat_type == EVr_CPM)
                    {
                        int pid_new_NumVecs = xs_patternlv_ptr->GetPatternSize();
                        int pid = xs_patternlv_ptr->GetPID();
                        int seg_id = it->second;
                        if ((xs_patternlv_ptr->GetFromPattern() == NULL) && (xs_patternlv_ptr->GetToPattern() == NULL) && ((pid > 0) && (pid < EVe_RTTS_ERRORS)))
                        {
                            VirtualSegmentAllocator::SubmitPatternInfo (threadReloadId, pid, (xs_patternlv_ptr->GetPatternLVId()), pid_new_NumVecs, seg_id);
                            TR_DEBUG4(PSEQ_SUPPORT, BIT_29, 0, "  Inside XS_BurstLoader::AllocateBurst () : Submit to CPM GlobalManager (threadReloadId = %d, pid = %d, Pat = %s, NumVecs = %d)", threadReloadId, pid, EV_NS(xs_patternlv_ptr->GetName()), pid_new_NumVecs);
                        } // if ((xs_patternlv_ptr -> GetFromPattern () == NULL) && ...)
                    } // if (memory_pat_type == EVr_CPM)
                } // if (xs_patternlv_ptr != NULL)
            } // for (vector<int>::iterator it = XS_PatternLVIdArray.begin (); ...)
        } // if ((allocation_status == true) && ...)
        if (allocation_status == true)
        {
            ResetLoaderStatus(XS_DBL_NEEDS_ALLOCATION);
        } // if (allocation_status == true)
    } // if (HasStatusBits (XS_DBL_NEEDS_ALLOCATION) == true)
    TR_DEBUG1(PSEQ_SUPPORT, BIT_29, FALSE, "Exit  XS_BurstLoader::AllocateBurst () for ID = %d", GetID());
} // XS_BurstLoader::AllocateBurst ()

// ---------------------------------------------------------------------------

bool
XS_BurstLoader::HasLC_MicroInstr (void) const
{
    return (HasStatusBits (XS_DBL_CONTAINS_LC_MICRO));
} // XS_BurstLoader::HasLC_MicroInstr ()

// ---------------------------------------------------------------------------

bool
XS_BurstLoader::HasLCR_MicroInstr (void) const
{
    return (HasStatusBits (XS_DBL_CONTAINS_LCR_MICRO));
} // XS_BurstLoader::HasLCR_MicroInstr ()

// ---------------------------------------------------------------------------

bool
XS_BurstLoader::ContainsDspSend (void) const
{
    return (HasStatusBits (XS_DBL_CONTAINS_DSP_SEND));
} // XS_BurstLoader::ContainsDspSend ()

// ---------------------------------------------------------------------------

bool
XS_BurstLoader::LoadDspSendLLA (void)
{
    TR_DEBUG1 (PSEQ_SUPPORT, BIT_28, FALSE, "Enter XS_BurstLoader::LoadDspSendLLA () for ID = %d", GetID ());
    bool status = true;

    XS_DSPSendMgr *sendMgr = XS_DSPSendMgr::getInstance();
    std::vector<int> *pSegmentSel = &(sendMgr->GetDspSendSelSegments());

    int        numSelects = pSegmentSel->size();
    int        Vsegid = 0;

    for (vector<pair<int, int> >::const_iterator it = XS_PatternLVIdArray.begin (); it < XS_PatternLVIdArray.end (); it++) {
        XS_PatternLV *xs_patternlv_ptr = XS_PatternLVManager::Instance () -> GetPatternLV (it->first);
        if (xs_patternlv_ptr != NULL) {
	    int memory_pat_type = XSGetLoaderPatType(xs_patternlv_ptr->GetPatternType());
	    if (memory_pat_type == EVr_CPM) {
		int cpm_pid =-1;
		int sendPins = -1;
		std::vector<XSDspSelectInfo> selectInfo = xs_patternlv_ptr->GetSelectInfo(cpm_pid, sendPins);
		for (vector<XSDspSelectInfo>::iterator it = selectInfo.begin(); it != selectInfo.end(); it++) {
		    int offset = it->selectLoc;
 		    int selectId = it->selectValue;
		    
		    if ((selectId >= 0) && (selectId < numSelects)) {
			int dpmPid = pSegmentSel->at(selectId);
			if (dpmPid < 0) 
			    dpmPid = -1;
			PatternManagement::CacheDSPSendSelect (Vsegid, sendPins, cpm_pid, offset, dpmPid);
		    }
		}
	    }
	}
    }

    TR_DEBUG1 (PSEQ_SUPPORT, BIT_29, FALSE, "Exit  XS_BurstLoader::LoadDspSendLLA () - status = %d", status);
    return (status);
} // XS_BurstLoader::LoadDspSendLLA ()

// ---------------------------------------------------------------------------

void
XS_BurstLoader::DebugDump (FILE *fout, int indent) const
{
    indent = indent < 0 ? 0 : indent;
    fflush (fout); // Ensure all previous dump is flushed out before starting to dump tester specific data
    fprintf (fout, "%sDebugDump of XS_BurstLoader\n", ev_Indent (indent));
    fprintf (fout, "%sID = %d\n", ev_Indent (indent + 1), GetID ());
    fprintf (fout, "%sLoaderStatus = 0x%08x\n", ev_Indent (indent + 1), LoaderStatus);
    int patternlvidarray_size = XS_PatternLVIdArray.size ();
    fprintf (fout, "%sNumPatterns = %d\n", ev_Indent (indent + 1), patternlvidarray_size);
    for (vector<pair<int, int> >::const_iterator it = XS_PatternLVIdArray.begin (); it < XS_PatternLVIdArray.end (); it++) {
        XS_PatternLV *xs_patternlv_ptr = XS_PatternLVManager::Instance () -> GetPatternLV (it->first);
        if (xs_patternlv_ptr != NULL) {
            fprintf (fout, "%s[%ld] = %s of type %s (Pid: %d, PhysicalAddr: %d)\n", ev_Indent (indent + 1), (it - XS_PatternLVIdArray.begin ()), EV_NS(xs_patternlv_ptr -> GetName ()), EV_NS(xs_patternlv_ptr -> GetPatternType ().GetName ()), xs_patternlv_ptr -> GetPID (), xs_patternlv_ptr -> GetPhysicalAddr ());
        } // if (xs_patternlv_ptr != NULL)
    } // for (vector<int>::iterator it = XS_PatternLVIdArray.begin (); ...)
    fflush (fout); //  // Ensure all new tester specific dump is flushed out before returning
} // XS_BurstLoader::DebugDump ()

// ---------------------------------------------------------------------------
void XS_BurstLoader::SubmitPatternInfo() const
{
    UTLBurstLoaderSupport Ldr(ID);
    if ( !Ldr.Valid() )
        return;

    UTLBurstLoaderSupport::UTLPatternInfoStruct patternInfo;
    patternInfo.BurstLoaderId = ID;
    patternInfo.DigitalType   = "FX";

    for (auto itr(XS_PatternLVIdArray.begin()), etr(XS_PatternLVIdArray.end()); itr != etr; ++itr) {
        XS_PatternLV *patLV = XS_PatternLVManager::Instance()->GetPatternLV(itr->first);
        if (patLV == NULL)
            continue;

        UTLDigitalSlice slice(itr->second);
        patternInfo.Slice = slice;

        UTLPatternSupport patSupport = patLV->GetPatternSupport();
        UTLSrcPatVarSupport srcPatVarSupport = patSupport.GetSourcePatternVar(slice);

        bool isCpm(patLV->IsCpmPatternType());
        bool isDpm(patLV->IsDpmPatternType());
        bool isKap(patLV->IsKapPatternType());
        bool isScn(patLV->IsScanPatternType());

        std::ostringstream patternType;
        if(isKap)      patternType << "Kap";
        else if(isScn) patternType << "Scan (Broadside)";
        else           patternType << "Logic";

        std::ostringstream comments;
        if(isDpm || isKap || isScn) comments << "Dpm";
        else if(isCpm) comments << "Cpm";

        patternInfo.PatternType     = patternType.str();
        patternInfo.UserVectorCount = srcPatVarSupport.GetPatternSize();
        patternInfo.NumLocations    = patLV->GetPatternFileSize();
        patternInfo.Comments        = comments.str();
        patternInfo.SortOrder       = isCpm ? 1 : isDpm ? 2 : isKap ? 3 : isScn ? 4 : 5;
        Ldr.SubmitPatternInfo(patternInfo);

        if ( isScn ) {
            int numScanChainLocations = patLV->GetPatternSize()- patLV->GetPatternFileSize();
            if(numScanChainLocations > 0) {
                patternInfo.PatternType     = "Scan (Chain)";
                patternInfo.UserVectorCount = srcPatVarSupport.GetPatternSize(UTL_ScanBlk);
                patternInfo.NumLocations    = numScanChainLocations;
                patternInfo.Comments        = comments.str();
                patternInfo.SortOrder       = 4;
                Ldr.SubmitPatternInfo(patternInfo);
            }
        }
    }
}

namespace {

    // ---------------------------------------------------------------------------
    // Helpers for SubmitPatternTypeSummary
    // ---------------------------------------------------------------------------

    typedef std::vector<UTLBurstLoaderSupport::UTLPatternTypeSummaryStruct> PatternTypeSummaryVector;

    // -------------------------------------------------------------------------
    void AddPatternTypeSummary(PatternTypeSummaryVector &patternTypeSummaryVector,
                               const UTLBurstLoaderSupport::UTLPatternTypeSummaryStruct& patternTypeSummary,
                               bool sumUserVectorCount = true)
    {
        for(int i(0); i < patternTypeSummaryVector.size(); ++i) {
            if( patternTypeSummaryVector[i].Slice       == patternTypeSummary.Slice &&
                patternTypeSummaryVector[i].DigitalType == patternTypeSummary.DigitalType &&
                patternTypeSummaryVector[i].PatternType == patternTypeSummary.PatternType) 
                {
                    if(sumUserVectorCount)
                        patternTypeSummaryVector[i].UserVectorCount += patternTypeSummary.UserVectorCount;
                    else
                        patternTypeSummaryVector[i].UserVectorCount = patternTypeSummary.UserVectorCount;
                    patternTypeSummaryVector[i].NumLocations += patternTypeSummary.NumLocations;
                    return;
                }
        }
        patternTypeSummaryVector.push_back(patternTypeSummary); 
    }

}; // end namespace

void XS_BurstLoader::SubmitPatternTypeSummary(unsigned int patSetupId) // static API
{
    UTLDigitalSetupSupport digitalSetupSupport(patSetupId);
    if(!digitalSetupSupport.Valid())
        return;

    UTLBurstLoaderSupport::UTLPatternTypeSummaryStruct patternTypeSummary;
    patternTypeSummary.DigitalType = "FX";

    std::map<int, int> sliceLogicUserCountMap;
    int numPatterns(digitalSetupSupport.GetNumPatterns());

    // Get Logic user counts first
    for(int patNum(0); patNum < numPatterns; ++patNum) {
        UTLBurstLoaderSupport Ldr(digitalSetupSupport.GetPatternLoader(patNum));
        if ( !Ldr.Valid() )
            continue;
        XS_BurstLoader *xsBurstLoader = XS_BurstLoaderManager::Instance()->GetBurstLoader(Ldr.GetID());
        if ( xsBurstLoader == NULL )
            continue;

        for (auto itr(xsBurstLoader->XS_PatternLVIdArray.begin()), etr(xsBurstLoader->XS_PatternLVIdArray.end()); itr != etr; ++itr) {
            UTLDigitalSlice slice(itr->second);
            XS_PatternLV *patLV = XS_PatternLVManager::Instance()->GetPatternLV(itr->first);
            if (patLV == NULL)
                continue;

            patternTypeSummary.Slice = slice;

            UTLPatternSupport patSupport = patLV->GetPatternSupport();
            UTLSrcPatVarSupport srcPatVarSupport = patSupport.GetSourcePatternVar(slice);
            bool isKap(patLV->IsKapPatternType());
            bool isScn(patLV->IsScanPatternType());

            if(isKap || isScn)
                continue; // we only want Logic

            int userCount(srcPatVarSupport.GetPatternSize());
            auto itrMap = sliceLogicUserCountMap.find(slice);
            if(itrMap == sliceLogicUserCountMap.end()) {
                sliceLogicUserCountMap.insert(std::make_pair(slice, userCount));
            }
            else {
                itrMap->second += userCount;
            }
            break; // go to the next pattern
        }
    }

    PatternTypeSummaryVector patternTypeSummaryVectorLogicCpm;
    PatternTypeSummaryVector patternTypeSummaryVectorLogicDpm;
    PatternTypeSummaryVector patternTypeSummaryVectorKap;
    PatternTypeSummaryVector patternTypeSummaryVectorScanBroadside;
    PatternTypeSummaryVector patternTypeSummaryVectorScanChain;

    // Get summaries
    for(int patNum(0); patNum < numPatterns; ++patNum) {
        UTLBurstLoaderSupport Ldr(digitalSetupSupport.GetPatternLoader(patNum));
        if ( !Ldr.Valid() )
            continue;
        XS_BurstLoader *xsBurstLoader = XS_BurstLoaderManager::Instance()->GetBurstLoader(Ldr.GetID());
        if ( xsBurstLoader == NULL )
            continue;

        for (auto itr(xsBurstLoader->XS_PatternLVIdArray.begin()), etr(xsBurstLoader->XS_PatternLVIdArray.end()); itr != etr; ++itr) {
            UTLDigitalSlice slice(itr->second);
            XS_PatternLV *patLV = XS_PatternLVManager::Instance()->GetPatternLV(itr->first);
            if (patLV == NULL)
                continue;

            patternTypeSummary.Slice = slice;

            int logicUserCount(0);
            auto itrMap = sliceLogicUserCountMap.find(slice);
            if(itrMap != sliceLogicUserCountMap.end())
                logicUserCount = itrMap->second;

            UTLPatternSupport patSupport = patLV->GetPatternSupport();
            UTLSrcPatVarSupport srcPatVarSupport = patSupport.GetSourcePatternVar(slice);
            bool isCpm(patLV->IsCpmPatternType());
            bool isDpm(patLV->IsDpmPatternType());
            bool isKap(patLV->IsKapPatternType());
            bool isScn(patLV->IsScanPatternType());

            unsigned int CpmUserCount(0),       CpmNumLocs(0);
            unsigned int DpmUserCount(0),       DpmNumLocs(0);
            unsigned int KapUserCount(0),       KapNumLocs(0);
            unsigned int ScanBroadUserCount(0), ScanBroadNumLocs(0);
            unsigned int ScanChainUserCount(0), ScanChainNumLocs(0);

            if (isScn) {
                ScanBroadUserCount = srcPatVarSupport.GetPatternSize();
                ScanBroadNumLocs   = patLV->GetPatternFileSize();
                ScanChainUserCount = srcPatVarSupport.GetPatternSize(UTL_ScanBlk);
                ScanChainNumLocs   = patLV->GetPatternSize()- patLV->GetPatternFileSize();
            }
            else if(isKap) {
                KapUserCount = srcPatVarSupport.GetPatternSize();
                KapNumLocs   = patLV->GetPatternFileSize();
            }
            else if(isCpm) {
                CpmNumLocs   = patLV->GetPatternFileSize();
            }
            else if(isDpm) {
                DpmNumLocs   = patLV->GetPatternFileSize();
            }

            if(CpmNumLocs > 0) {
                patternTypeSummary.PatternType     = "Logic";
                patternTypeSummary.UserVectorCount = logicUserCount;
                patternTypeSummary.NumLocations    = CpmNumLocs;
                patternTypeSummary.Comments        = "Cpm";
                patternTypeSummary.SortOrder       = UTLBurstLoaderSupport::UTL_PatTypeOrder_Logic;
                AddPatternTypeSummary(patternTypeSummaryVectorLogicCpm, patternTypeSummary, false); // false == don't sum UserVectorCount
            }

            if(DpmNumLocs > 0) {
                patternTypeSummary.PatternType     = "Logic";
                patternTypeSummary.UserVectorCount = logicUserCount;
                patternTypeSummary.NumLocations    = DpmNumLocs;
                patternTypeSummary.Comments        = "Dpm";
                patternTypeSummary.SortOrder       = UTLBurstLoaderSupport::UTL_PatTypeOrder_Logic;
                AddPatternTypeSummary(patternTypeSummaryVectorLogicDpm, patternTypeSummary, false); // false == don't sum UserVectorCount
            }

            if(KapNumLocs > 0) {
                patternTypeSummary.PatternType     = "Kap";
                patternTypeSummary.UserVectorCount = KapUserCount;
                patternTypeSummary.NumLocations    = KapNumLocs;
                patternTypeSummary.Comments        = "Dpm";
                patternTypeSummary.SortOrder       = UTLBurstLoaderSupport::UTL_PatTypeOrder_Kap;
                AddPatternTypeSummary(patternTypeSummaryVectorKap, patternTypeSummary);
            }

            if(ScanBroadNumLocs> 0) {
                patternTypeSummary.PatternType     = "Scan (Broadside)";
                patternTypeSummary.UserVectorCount = ScanBroadUserCount;
                patternTypeSummary.NumLocations    = ScanBroadNumLocs;
                patternTypeSummary.Comments        = "Dpm";
                patternTypeSummary.SortOrder       = UTLBurstLoaderSupport::UTL_PatTypeOrder_Scan;
                AddPatternTypeSummary(patternTypeSummaryVectorScanBroadside, patternTypeSummary);
            }

            if(ScanChainNumLocs> 0) {
                patternTypeSummary.PatternType     = "Scan (Chain)";
                patternTypeSummary.UserVectorCount = ScanChainUserCount;
                patternTypeSummary.NumLocations    = ScanChainNumLocs;
                patternTypeSummary.Comments        = "Dpm";
                patternTypeSummary.SortOrder       = UTLBurstLoaderSupport::UTL_PatTypeOrder_Scan;
                AddPatternTypeSummary(patternTypeSummaryVectorScanChain, patternTypeSummary);
            }
        }
    }

    for(auto itr(patternTypeSummaryVectorLogicCpm.begin()), etr(patternTypeSummaryVectorLogicCpm.end()); itr != etr; ++itr)
        UTLBurstLoaderSupport::SubmitPatternTypeSummary(*itr);

    for(auto itr(patternTypeSummaryVectorLogicDpm.begin()), etr(patternTypeSummaryVectorLogicDpm.end()); itr != etr; ++itr)
        UTLBurstLoaderSupport::SubmitPatternTypeSummary(*itr);

    for(auto itr(patternTypeSummaryVectorKap.begin()), etr(patternTypeSummaryVectorKap.end()); itr != etr; ++itr)
        UTLBurstLoaderSupport::SubmitPatternTypeSummary(*itr);

    for(auto itr(patternTypeSummaryVectorScanBroadside.begin()), etr(patternTypeSummaryVectorScanBroadside.end()); itr != etr; ++itr)
        UTLBurstLoaderSupport::SubmitPatternTypeSummary(*itr);

    for(auto itr(patternTypeSummaryVectorScanChain.begin()), etr(patternTypeSummaryVectorScanChain.end()); itr != etr; ++itr)
        UTLBurstLoaderSupport::SubmitPatternTypeSummary(*itr);
}

namespace {

    // ---------------------------------------------------------------------------
    // Helpers for SubmitPatternResourceSummary
    // ---------------------------------------------------------------------------

    typedef std::vector<UTLBurstLoaderSupport::UTLPatternResourceSummaryStruct> PatternResourceSummaryVector;

    // -------------------------------------------------------------------------
    void AddPatternResourceSummarySum(PatternResourceSummaryVector &patternResourceSummaryVector,
                                      const UTLBurstLoaderSupport::UTLPatternResourceSummaryStruct& patternResourceSummary)
    { 
        for(int i(0); i < patternResourceSummaryVector.size(); ++i) {
            if( patternResourceSummaryVector[i].Slice       == patternResourceSummary.Slice &&
                patternResourceSummaryVector[i].Comments    == patternResourceSummary.Comments) 
                {
                    patternResourceSummaryVector[i].NumLocations += patternResourceSummary.NumLocations;
                    return;
                }
        }
        patternResourceSummaryVector.push_back(patternResourceSummary); 
    }

}; // namespace

void XS_BurstLoader::SubmitPatternResourceSummary(unsigned int patSetupId) // static API
{
    UTLDigitalSetupSupport digitalSetupSupport(patSetupId);
    if(!digitalSetupSupport.Valid())
        return;

    UTLBurstLoaderSupport::UTLPatternResourceSummaryStruct patternResourceSummary;
    patternResourceSummary.DigitalType = "FX";

    PatternResourceSummaryVector patternResourceSummaryVector;

    int numPatterns(digitalSetupSupport.GetNumPatterns());
    for(int patNum(0); patNum < numPatterns; ++patNum) {
        UTLBurstLoaderSupport Ldr(digitalSetupSupport.GetPatternLoader(patNum));
        if ( !Ldr.Valid() )
            continue;
        XS_BurstLoader *xsBurstLoader = XS_BurstLoaderManager::Instance()->GetBurstLoader(Ldr.GetID());
        if ( xsBurstLoader == NULL )
            continue;

        for (auto itr(xsBurstLoader->XS_PatternLVIdArray.begin()), etr(xsBurstLoader->XS_PatternLVIdArray.end()); itr != etr; ++itr) {
            XS_PatternLV *patLV = XS_PatternLVManager::Instance()->GetPatternLV(itr->first);
            if (patLV == NULL)
                continue;
            
            UTLDigitalSlice slice(itr->second);
            patternResourceSummary.Slice = slice;

            UTLPatternSupport patSupport = patLV->GetPatternSupport();
            UTLSrcPatVarSupport srcPatVarSupport = patSupport.GetSourcePatternVar(slice);

            bool isCpm(patLV->IsCpmPatternType());
            bool isDpm(patLV->IsDpmPatternType());
            bool isKap(patLV->IsKapPatternType());
            bool isScn(patLV->IsScanPatternType());

            unsigned int CpmNumLocs(0);
            unsigned int DpmNumLocs(0);
            unsigned int KapNumLocs(0);
            unsigned int ScanBroadNumLocs(0);
            unsigned int ScanChainNumLocs(0);
 
            if (isScn) {
                ScanBroadNumLocs = patLV->GetPatternFileSize();
                ScanChainNumLocs = patLV->GetPatternSize()- patLV->GetPatternFileSize();
            }
            else if(isKap) {
                KapNumLocs = patLV->GetPatternFileSize();
            }
            else if(isCpm) {
                CpmNumLocs = patLV->GetPatternFileSize();
            }
            else if(isDpm) {
                DpmNumLocs = patLV->GetPatternFileSize();
            }
        
            DpmNumLocs = DpmNumLocs + ScanBroadNumLocs + ScanChainNumLocs + KapNumLocs;

            if(CpmNumLocs > 0) {
                patternResourceSummary.NumLocations = CpmNumLocs;
                patternResourceSummary.Comments     = "Cpm";
                patternResourceSummary.SortOrder    = 1;
                AddPatternResourceSummarySum(patternResourceSummaryVector, patternResourceSummary);
            }

            if(DpmNumLocs > 0) {
                patternResourceSummary.NumLocations = DpmNumLocs;
                patternResourceSummary.Comments     = "Dpm";
                patternResourceSummary.SortOrder    = 2;
                AddPatternResourceSummarySum(patternResourceSummaryVector, patternResourceSummary);
            }
        }
    }

    for(auto itr(patternResourceSummaryVector.begin()), etr(patternResourceSummaryVector.end()); itr != etr; ++itr)
        UTLBurstLoaderSupport::SubmitPatternResourceSummary(*itr);
}

namespace {

    // ---------------------------------------------------------------------------
    // Helpers for SubmitPatternBurstTypeSummary
    // ---------------------------------------------------------------------------

    typedef std::vector<UTLBurstLoaderSupport::UTLPatternBurstTypeSummaryStruct> PatternBurstTypeSummaryVector;

    // ---------------------------------------------------------------------------
    void AddPatternBurstTypeSummary(PatternBurstTypeSummaryVector &patternBurstTypeSummaryVector,
                                    const UTLBurstLoaderSupport::UTLPatternBurstTypeSummaryStruct& patternBurstTypeSummary)
    { 
        for(int i(0); i < patternBurstTypeSummaryVector.size(); ++i) {
            if( patternBurstTypeSummaryVector[i].Slice       == patternBurstTypeSummary.Slice &&
                patternBurstTypeSummaryVector[i].PatternType == patternBurstTypeSummary.PatternType &&
                patternBurstTypeSummaryVector[i].Comments    == patternBurstTypeSummary.Comments)
                {
                    patternBurstTypeSummaryVector[i].UserVectorCount += patternBurstTypeSummary.UserVectorCount;
                    patternBurstTypeSummaryVector[i].NumLocations    += patternBurstTypeSummary.NumLocations;
                    return;
                }
        }
        patternBurstTypeSummaryVector.push_back(patternBurstTypeSummary); 
    }

}; // end namespace

void XS_BurstLoader::SubmitPatternBurstTypeSummary() const
{
    UTLBurstLoaderSupport Ldr(ID);
    if ( !Ldr.Valid() )
        return;

    UTLBurstLoaderSupport::UTLPatternBurstTypeSummaryStruct patternBurstTypeSummary;
    patternBurstTypeSummary.DigitalType = "FX";

    PatternBurstTypeSummaryVector patternBurstTypeSummaryVector;

    std::set<int> submittedPatLVs;
    for (auto itr(XS_PatternLVIdArray.begin()), etr(XS_PatternLVIdArray.end()); itr != etr; ++itr) {
        XS_PatternLV *patLV = XS_PatternLVManager::Instance()->GetPatternLV(itr->first);
        if ( patLV == NULL )
            continue;

        auto itrSet(submittedPatLVs.find(itr->first)); // only submit pattern once
        if(itrSet != submittedPatLVs.end())
            continue;
        submittedPatLVs.insert(itr->first);

        UTLDigitalSlice slice(itr->second);
        patternBurstTypeSummary.Slice = slice;

        UTLPatternSupport patSupport = patLV->GetPatternSupport();
        UTLSrcPatVarSupport srcPatVarSupport = patSupport.GetSourcePatternVar(slice);

        bool isCpm(patLV->IsCpmPatternType());
        bool isDpm(patLV->IsDpmPatternType());
        bool isKap(patLV->IsKapPatternType());
        bool isScn(patLV->IsScanPatternType());

        unsigned int CpmUserCount(0),       CpmNumLocs(0);
        unsigned int DpmUserCount(0),       DpmNumLocs(0);
        unsigned int KapUserCount(0),       KapNumLocs(0);
        unsigned int ScanBroadUserCount(0), ScanBroadNumLocs(0);
        unsigned int ScanChainUserCount(0), ScanChainNumLocs(0);

        if (isScn) {
            ScanBroadUserCount = srcPatVarSupport.GetPatternSize();
            ScanBroadNumLocs   = patLV->GetPatternFileSize();
            ScanChainUserCount = srcPatVarSupport.GetPatternSize(UTL_ScanBlk);
            ScanChainNumLocs   = patLV->GetPatternSize()- patLV->GetPatternFileSize();
        }
        else if(isKap) {
            KapUserCount = srcPatVarSupport.GetPatternSize();
            KapNumLocs   = patLV->GetPatternFileSize();
        }
        else if(isCpm) {
            CpmUserCount = srcPatVarSupport.GetPatternSize();
            CpmNumLocs   = patLV->GetPatternFileSize();
        }
        else if(isDpm) {
            DpmUserCount = srcPatVarSupport.GetPatternSize();
            DpmNumLocs   = patLV->GetPatternFileSize();
        }

        if(CpmNumLocs > 0) {
            patternBurstTypeSummary.PatternType     = "Logic";
            patternBurstTypeSummary.UserVectorCount = CpmUserCount;
            patternBurstTypeSummary.NumLocations    = CpmNumLocs;
            patternBurstTypeSummary.Comments        = "Cpm";
            patternBurstTypeSummary.SortOrder       = UTLBurstLoaderSupport::UTL_PatTypeOrder_Logic;
            AddPatternBurstTypeSummary(patternBurstTypeSummaryVector, patternBurstTypeSummary);
        }

        if(DpmNumLocs > 0) {
            patternBurstTypeSummary.PatternType     = "Logic";
            patternBurstTypeSummary.UserVectorCount = DpmUserCount;
            patternBurstTypeSummary.NumLocations    = DpmNumLocs;
            patternBurstTypeSummary.Comments        = "Dpm";
            patternBurstTypeSummary.SortOrder       = UTLBurstLoaderSupport::UTL_PatTypeOrder_Logic;
            AddPatternBurstTypeSummary(patternBurstTypeSummaryVector, patternBurstTypeSummary);
        }

        if(KapNumLocs > 0) {
            patternBurstTypeSummary.PatternType     = "Kap";
            patternBurstTypeSummary.UserVectorCount = KapUserCount;
            patternBurstTypeSummary.NumLocations    = KapNumLocs;
            patternBurstTypeSummary.Comments        = "Dpm";
            patternBurstTypeSummary.SortOrder       = UTLBurstLoaderSupport::UTL_PatTypeOrder_Kap;
            AddPatternBurstTypeSummary(patternBurstTypeSummaryVector, patternBurstTypeSummary);
        }

        if(ScanBroadNumLocs> 0) {
            patternBurstTypeSummary.PatternType     = "Scan (Broadside)";
            patternBurstTypeSummary.UserVectorCount = ScanBroadUserCount;
            patternBurstTypeSummary.NumLocations    = ScanBroadNumLocs;
            patternBurstTypeSummary.Comments        = "Dpm";
            patternBurstTypeSummary.SortOrder       = UTLBurstLoaderSupport::UTL_PatTypeOrder_Scan;
            AddPatternBurstTypeSummary(patternBurstTypeSummaryVector, patternBurstTypeSummary);
        }

        if(ScanChainNumLocs> 0) {
            patternBurstTypeSummary.PatternType     = "Scan (Chain)";
            patternBurstTypeSummary.UserVectorCount = ScanChainUserCount;
            patternBurstTypeSummary.NumLocations    = ScanChainNumLocs;
            patternBurstTypeSummary.Comments        = "Dpm";
            patternBurstTypeSummary.SortOrder       = UTLBurstLoaderSupport::UTL_PatTypeOrder_Scan;
            AddPatternBurstTypeSummary(patternBurstTypeSummaryVector, patternBurstTypeSummary);
        }
    }

    for(auto itr(patternBurstTypeSummaryVector.begin()), etr(patternBurstTypeSummaryVector.end()); itr != etr; ++itr)
        Ldr.SubmitPatternBurstTypeSummary(*itr);
}

namespace {

    // ---------------------------------------------------------------------------
    // Helpers for SubmitPatternBurstResourceSummary
    // ---------------------------------------------------------------------------

    typedef std::vector<UTLBurstLoaderSupport::UTLPatternBurstResourceSummaryStruct> PatternBurstResourceSummaryVector;

    // ---------------------------------------------------------------------------
    void AddPatternBurstResourceSummarySum(PatternBurstResourceSummaryVector &patternBurstResourceSummaryVector,
                                           const UTLBurstLoaderSupport::UTLPatternBurstResourceSummaryStruct& patternBurstResourceSummary)
    { 
        for(int i(0); i < patternBurstResourceSummaryVector.size(); ++i) {
            if (( patternBurstResourceSummaryVector[i].Slice    == patternBurstResourceSummary.Slice) &&
                ( patternBurstResourceSummaryVector[i].Comments == patternBurstResourceSummary.Comments))
            {
                patternBurstResourceSummaryVector[i].NumLocations += patternBurstResourceSummary.NumLocations; // sum them
                return;
            }
        }
        patternBurstResourceSummaryVector.push_back(patternBurstResourceSummary);
    }

}; // end namespace

void XS_BurstLoader::SubmitPatternBurstResourceSummary() const
{
    UTLBurstLoaderSupport Ldr(ID);
    if ( !Ldr.Valid() )
        return;

    UTLBurstLoaderSupport::UTLPatternBurstResourceSummaryStruct patternBurstResourceSummary;
    patternBurstResourceSummary.DigitalType = "FX";

    PatternBurstResourceSummaryVector patternBurstResourceSummaryVector;

    std::set<int> submittedPatLVs;
    for (auto itr(XS_PatternLVIdArray.begin()), etr(XS_PatternLVIdArray.end()); itr != etr; ++itr) {
        XS_PatternLV *patLV = XS_PatternLVManager::Instance()->GetPatternLV(itr->first);
        if ( patLV == NULL )
            continue;
            
        auto itrSet(submittedPatLVs.find(itr->first)); // only submit pattern once
        if(itrSet != submittedPatLVs.end())
            continue;
        submittedPatLVs.insert(itr->first);

        UTLDigitalSlice slice(itr->second);
        patternBurstResourceSummary.Slice = slice;

        bool isCpm(patLV->IsCpmPatternType());
        bool isDpm(patLV->IsDpmPatternType());
        bool isKap(patLV->IsKapPatternType());
        bool isScn(patLV->IsScanPatternType());

        unsigned int CpmNumLocs(0);
        unsigned int DpmNumLocs(0);
        unsigned int KapNumLocs(0);
        unsigned int ScanBroadNumLocs(0);
        unsigned int ScanChainNumLocs(0);

        if (isScn) {
            ScanBroadNumLocs = patLV->GetPatternFileSize();
            ScanChainNumLocs = patLV->GetPatternSize()- patLV->GetPatternFileSize();
        }
        else if(isKap) {
            KapNumLocs = patLV->GetPatternFileSize();
        }
        else if(isCpm) {
            CpmNumLocs = patLV->GetPatternFileSize();
        }
        else if(isDpm) {
            DpmNumLocs = patLV->GetPatternFileSize();
        }

        if(CpmNumLocs > 0) {
            patternBurstResourceSummary.NumLocations = CpmNumLocs;
            patternBurstResourceSummary.Comments     = "Cpm";
            patternBurstResourceSummary.SortOrder    = 1;
            AddPatternBurstResourceSummarySum(patternBurstResourceSummaryVector, patternBurstResourceSummary);
        }

        if(DpmNumLocs > 0) {
            patternBurstResourceSummary.NumLocations = DpmNumLocs;
            patternBurstResourceSummary.Comments     = "Dpm";
            patternBurstResourceSummary.SortOrder    = 2;
            AddPatternBurstResourceSummarySum(patternBurstResourceSummaryVector, patternBurstResourceSummary);
        }

        if(KapNumLocs > 0) {
            patternBurstResourceSummary.NumLocations = KapNumLocs;
            patternBurstResourceSummary.Comments     = "Dpm";
            patternBurstResourceSummary.SortOrder    = 3;
            AddPatternBurstResourceSummarySum(patternBurstResourceSummaryVector, patternBurstResourceSummary);
        }

        if(ScanBroadNumLocs> 0) {
            patternBurstResourceSummary.NumLocations = ScanBroadNumLocs;
            patternBurstResourceSummary.Comments     = "Dpm";
            patternBurstResourceSummary.SortOrder    = 4;
            AddPatternBurstResourceSummarySum(patternBurstResourceSummaryVector, patternBurstResourceSummary);
        }

        if(ScanChainNumLocs> 0) {
            patternBurstResourceSummary.NumLocations = ScanChainNumLocs;
            patternBurstResourceSummary.Comments     = "Dpm";
            patternBurstResourceSummary.SortOrder    = 4;
            AddPatternBurstResourceSummarySum(patternBurstResourceSummaryVector, patternBurstResourceSummary);
        }
    }

    for(auto itr(patternBurstResourceSummaryVector.begin()), etr(patternBurstResourceSummaryVector.end()); itr != etr; ++itr)
        Ldr.SubmitPatternBurstResourceSummary(*itr);
}

void XS_BurstLoader::SubmitPatternFreeInfo() const
{
    UTLBurstLoaderSupport Ldr(ID);
    if ( !Ldr.Valid() )
        return;

    UTLBurstLoaderSupport::UTLPatternFreeInfoStruct patternFreeInfo;
    patternFreeInfo.DigitalType = "FX";

    UTLDigitalSliceIter dsIter = Ldr.GetDigitalSliceIter();
    for ( dsIter.Begin(); !dsIter.End(); dsIter++ ) {
        UTLDigitalSlice slice(*dsIter);
        patternFreeInfo.Slice = slice;

        // We only report available DPM memory
        uint64_t numLocations(ev_PT_size ((int)slice, EVr_LARGEST_CONTIG, EVr_DPM, NULL, NULL));
        uint64_t userVectorCount(numLocations/slice.GetDataRatio());

        patternFreeInfo.PatternType     = "Logic, Kap, Scan (Broadside)";
        patternFreeInfo.UserVectorCount = userVectorCount;
        patternFreeInfo.NumLocations    = numLocations;
        patternFreeInfo.Comments        = "Largest single contiguous block";
        patternFreeInfo.SortOrder       = 1;
        Ldr.SubmitPatternFreeInfo(patternFreeInfo);

        patternFreeInfo.PatternType     = "Scan (Chain)";
        patternFreeInfo.UserVectorCount = userVectorCount*48;
        patternFreeInfo.NumLocations    = numLocations;
        patternFreeInfo.Comments        = "For a single scan pin";
        patternFreeInfo.SortOrder       = 2;
        Ldr.SubmitPatternFreeInfo(patternFreeInfo);
    }
}
