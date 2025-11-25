//
// Copyright (C) LTX-Credence 2010
//               ALL RIGHTS RESERVED
//
// Module: XS_CaptureFails.cpp
// Created: Dev 20, 2010
// Description: This file contains definition for class XS_CaptureFails, which
//              is responsible for collecting various fails from X-Series digital.
//
//              Code here is based on EVe_CaptureFails ETIC driver from legacy enVision.
//


#ifndef pattern_exec_hxx
#endif

#ifndef XS_CAPTURE_FAILS_H
#include <XS_CaptureFails.h>
#endif

#ifndef XS_UTILITIES_HXX
#include <XS_Utilities.h>
#endif

#ifndef TPA_TEST_CONTEXT_H
#include <tpa_test_context.h>
#endif

#ifndef UTL_BURST_SUPPORT_H
#endif

#ifndef XS_PATTERNLV_H
#endif

#ifndef XS_PATTERN_EXEC_H
#endif

#ifndef XS_EXECSUPPORT_H
#include <XS_ExecSupport.h>
#endif

#include "XS_WFCompiler.h"

// Const identifying the number of bits used to pack cycle/pin information together (1-bit to represent it).
const int XS_NUM_BITS_PER_INT = 32;

// extern declarations
inline bool xs_InDVMMode(EVP_ExecutionMode mode)
{
    return (mode >= EVP_Execute_evX2) ? true : false;
}

using namespace std;
// ---------------------------------------------------------------------------


//+ std::ostream &
//+ operator<< (std::ostream &dout, const xs_SortedFailsArray &obj)
//+ {
//+     dout << "xs_SortedFailsArray {" << std::endl;
//+     dout << ev_Indent (xs_SortedFailsArray::Indent + 1) << "MaxNFails = " << obj.MaxNFails << std::endl;
//+     dout << ev_Indent (xs_SortedFailsArray::Indent + 1) << "NPins = " << obj.NPins << std::endl;
//+     dout << ev_Indent (xs_SortedFailsArray::Indent + 1) << "NFails = " << obj.NFails << std::endl;
//+     int num_fcounts = obj.FCounts.LargestDefined () + 1;
//+     dout << ev_Indent (xs_SortedFailsArray::Indent + 1) << "FCounts[" << num_fcounts << "] = { ";
//+     for (int ii = 0; ii < num_fcounts; ii++) {
//+         if (ii > 0)
//+             dout << ", ";
//+         dout << obj.FCounts[ii];
//+     } // for (int ii = 0; ...)
//+     dout << " }" << std::endl;
//+     int num_ii = obj.FFlags.LargestDefined () + 1;
//+     for (int ii = 0; ii < num_ii; ii++) {
//+         const VIntArray &ii_FFlags = obj.FFlags[ii];
//+         int num_jj = ii_FFlags.LargestDefined () + 1;
//+         if (num_jj > 0) {
//+             dout << ev_Indent (xs_SortedFailsArray::Indent + 1) << "FFlags[" << ii << "][" << num_jj << "] = { " << std::hex;
//+             for (int jj = 0; jj < num_jj; jj++) {
//+                 if (jj > 0)
//+                     dout << ", ";
//+                 dout << "0x" << ii_FFlags[jj];
//+             } // for (int jj = 0; ...)
//+             dout << std::dec << " }" << std::endl;
//+         } // if (num_jj > 0)
//+     } // for (int ii = 0; ...)
//+     dout << ev_Indent (xs_SortedFailsArray::Indent) << "}" << std::endl;
//+     return (dout);
//+ } // operator<< ()

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Definition of Class : XS_CaptureFails
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

//+ void
//+ XS_CaptureFails::Print (int indent) const
//+ {
//+     XS_CaptureFails::Indent = indent;
//+     std::cout << (*this) << std::endl;
//+ } // XS_CaptureFails::Print ()

// ---------------------------------------------------------------------------

//+ std::ostream &
//+ operator<< (std::ostream &dout, const XS_CaptureFails &obj)
//+ {
//+     dout << ev_Indent (XS_CaptureFails::Indent) << "XS_CaptureFails {" << std::endl;
//+     dout << ev_Indent (XS_CaptureFails::Indent + 1) << "FType = " << ((obj.FType == XS_CaptureFails::Cycles) ? "Cycles" : ((obj.FType == XS_CaptureFails::Fails) ? "Fails" : "Unknown")) << std::endl;
//+     dout << ev_Indent (XS_CaptureFails::Indent + 1) << "Pgid = " << obj.Pgid << std::endl;
//+     dout << ev_Indent (XS_CaptureFails::Indent + 1) << "NumCycles = " << obj.NumCycles << std::endl;
//+     dout << ev_Indent (XS_CaptureFails::Indent + 1) << "ActExecs = " << obj.ActExecs << std::endl;
//+     dout << ev_Indent (XS_CaptureFails::Indent + 1) << "Stat = 0x" << std::hex << obj.Stat << std::dec << std::endl;
//+     dout << ev_Indent (XS_CaptureFails::Indent + 1) << "NumPins = " << obj.NumPins << std::endl;
//+     for (int ii = 0; ii < MAX_SUPPORTED_SITES; ii++) {
//+         xs_SortedFailsArray *ii_SortedFailsPtr = obj.SortedFailsPtrArray[ii];
//+         if (ii_SortedFailsPtr != NULL) {
//+             xs_SortedFailsArray::Indent = XS_CaptureFails::Indent + 1;
//+             dout << ev_Indent (XS_CaptureFails::Indent + 1) << "SortedFailsPtrArray[" << ii << "] = " << (*ii_SortedFailsPtr);
//+         } // if (ii_SortedFailsPtr != NULL)
//+     } // for (int ii = 0; ...)
//+     dout << ev_Indent (XS_CaptureFails::Indent) << "}" << std::endl;
//+     return (dout);
//+ } // operator<< ()

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

extern "C" int cyclecompare (const void *p1, const void *p2)
{
    int  i = *((int *)p1);
    int  j = *((int *)p2);

    if (i > j)
        return (1);
    if (i < j)
        return (-1);
    return (0);
}

static int
evStuffPins (int pgid, VIntArray &Pins)
{
    int ret = 0;
    Pins.PreSize (MAX_TESTER_PINS);
    int *pins = Pins.GetArray ();
    int pin = 0;
    evTestCh TestPin;
    TPAPinIterator PinLoop (pgid);
    int pin_index = 0;
    // Store the mapping of pin number (for given Pgid) for channel number
    while ((pin = PinLoop.Next ()) != TR_NULL_PIN) {
        TPASinglePinIterator SLoop (pin);
        while ((TestPin = SLoop.Next()) != TR_NULL_PIN) {
            int chan = TestPin.Get ();
            if ((chan >= 0) && (chan < MAX_TESTER_PINS)) {
                pins[chan] = pin_index;
                ret++;
            }
        }
        pin_index++;
    }
    return (ret);
} // evStuffPins ()

static VIntArray evBackup (-1);
static bool evBackupDone = false;
static std::vector<unsigned int> SaveFAPFM;

static void
evCheckBackup (unsigned int *arr, int num)
{
    if ((arr == NULL) || (num < 1))
        return;
    int SeqId = cxt -> GetSegmentContextId ();
    ev_VSegmentInfo_struct *seg_cxt = cxt -> GetSegmentContext (SeqId);
    int NSegs = (seg_cxt != NULL) ? seg_cxt -> NumVSegmentIds () : 1;
    if (evBackupDone == false)
        evBackup.Zap ();
    evBackup.PreSize (NSegs * 2);
    for (int seg_n = 0; seg_n < NSegs; seg_n++) {
        unsigned int ifcval = (num > seg_n) ? arr[seg_n] : arr[0];
        if (ifcval > 0) {
            int sliceid = (seg_cxt != NULL) ? (*seg_cxt)[seg_n] : 0x10000;
            UTLDigitalSlice slice(sliceid);
            XS::SliceSegContext scxt(slice);
            if (slice.GetDataRatio() == 2)
                ifcval /= 2;
            int TM1 = evReg.Read (CPATM1, 0);
            int IFC = evReg.Read (CPAIFC, 0);
            if (((TM1 & 0x70) != 0x20) || (IFC < ifcval)) {
                int seg_n_ifc_index = seg_n << 1;
                int seg_n_tm1_index = seg_n_ifc_index + 1;
                if (evBackup[seg_n_ifc_index] < 1) {
                    evBackup[seg_n_ifc_index] = IFC;
                    evBackup[seg_n_tm1_index] = TM1;
                    evReg.Write (CPATM1, 0, EVr_AC_IGNCNT_ON);
                    evBackupDone = true;
                }
                evReg.Write (CPAIFC, 0, ifcval);
            }
        }
    }
}

// ---------------------------------------------------------------------------

static void
evRestoreBackup ()
{
    int SeqId = cxt -> GetSegmentContextId ();
    ev_VSegmentInfo_struct *seg_cxt = cxt -> GetSegmentContext (SeqId);
    int NSegs = (seg_cxt != NULL) ? seg_cxt -> NumVSegmentIds () : 1;
    for (int seg_n = 0; seg_n < NSegs; seg_n++) {
        int seg_n_ifc_index = seg_n << 1;
        int seg_n_tm1_index = seg_n_ifc_index + 1;
        if (evBackup[seg_n_ifc_index] > 0) {
            int sliceid = (seg_cxt != NULL) ? (*seg_cxt)[seg_n] : 0;
            XS::SliceSegContext scxt { UTLDigitalSlice(sliceid) };
            evReg.Write (CPATM1, 0, (evBackup[seg_n_tm1_index] & 0x70) | EVr_AC_IGNCNT_OFF);
            evReg.Write (CPAIFC, 0, evBackup[seg_n_ifc_index]);
        } // if (evBackup[seg_n << 1] > 0)
    } // for (int seg_n = 0; ...)
    evBackupDone = false;
} // evRestoreBackup ()

// ---------------------------------------------------------------------------

//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
//UDIGX CaptureFails ---------------------------------

XS_CaptureFails::XS_CaptureFails (UTL_CaptureFailsStruct &setupData) :
    SetupData (setupData)
{
    // Initialize working members of the class from the SetupData object
    MExecObjPtr = NULL;
    // 1. Update the FType based on the SetupData.Task
    switch (SetupData.Task) {
        case UTLDigitalFailsCache::FailCycles:
            FType = Fails;
            break;
        case UTLDigitalFailsCache::AllCycles:
            FType = Cycles;
            break;
        default:
            FType = Fails; // defaults to collect failing cycles
            break;
    } // switch (SetupData.Task)
    
    
    // 2. Update the Pgid based on SetupData.Pins
    XS_VerifyPinGroup (SetupData.Pins);    // Ensure the Pins are up-to-date for XS drivers
    utl_IPinML iPins = UTL_GetInternalPinML (SetupData.Pins);
    Pgid = iPins.GetPgid ();
    NumPins = iPins.GetNumPins ();
    
    // 3. Update NumCycles from SetupData.MaxFails
    NumCycles = SetupData.MaxFails;
    
    // 4. Update / Clear Stat, ActExecs
    Stat = NoErrors;
    ActExecs = 0;
    
    // 5. Update the MExecObjPtr
    //bool status = false;
    
    int burstId = SetupData.BurstId;
    
    if (burstId != -1) {
        XS_FX_PatternExec* patExec = XS_PatternExecMgr::Instance()->GetPatternExec(burstId);
        if (patExec != NULL) {
            UTLBurstExecSupport BurstSupport_new(burstId);
            MExecObjPtr = new XS_FX_PatternBurstStruct();
            if (patExec->ExecPrep () == false){		
                Stat = HasError;
                return;
            }
            patExec -> Execute (XS_TS_ExecFullCONT, *MExecObjPtr, XS_EXEC_ALL_PHASES, true);
            //status = true;
        } // if (dmsdExec != NULL)
    } // if (burstId != -1)

    if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {		// check for Mux usage
        iPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        std::set<int> pin_set;
        for (utl_IPinMLIter it1 = iPins.Begin(); !it1.End(); ++it1)
            pin_set.insert((*it1).GetPgid());
        int activeDigitalId = UTLTestProgSupport::GetActiveDigitalID();
        XS::WFCompiler *wfc = XS::WFCompilerManager::instance() -> GetWFCompiler(activeDigitalId, false);
        if (wfc != NULL) {	// Only way this is NULL is if we're out of context
            const std::vector<int> &mux_partners = wfc -> GetMuxPartners();
            for (auto it2 = pin_set.begin(); it2 != pin_set.end(); ++it2) {
                int pin = *it2;
                if ((pin >= 0) && (pin < mux_partners.size())) {
                    int partner = mux_partners[pin];
                    if ((partner >= 0) && (partner <= mux_partners.size()) && (pin_set.find(partner) == pin_set.end())) {
                        char buff[1024];
                        sprintf(buff, "DIGITAL.%s(%s) called on pin %s which is configured in Mux Mode but mux partner %s was not specified.",
                            (FType == Cycles) ? "CaptureAllCycles" : "CaptureFailCycles",
                            (SetupData.Pack == DIGITAL_PACK_BY_CYCLE) ? "PackByCycle" : "PackByPin",
                            (const char *)UTL_GetPinMFromPgid(pin).GetName(), (const char *)UTL_GetPinMFromPgid(partner).GetName());
                        UTL_ReportExtValidationWarning(buff);
                    }
                }
            }
        }
    }
}

XS_CaptureFails::~XS_CaptureFails ()
{
    if (MExecObjPtr != NULL) {
        delete MExecObjPtr;
        MExecObjPtr = NULL;
    } // if (MExecObjPtr != NULL)
    RemoveFails();
}

bool
XS_CaptureFails::Execute(UTL_DTCaptureFailsStruct& Data)
{
    if(Stat & HasError)
        return false;

//---------------------------------------------------------------
    // Do the entry setup before collecting fails
    EntrySetup();

//---------------------------------------------------------------
    // Do actual collection of fails
    UTL_DRIVER* driver = UTL_DRIVER_MANAGER::GetDriverManager() -> GetDriver("global_xs_digital");
    
    std::map<UTL_DRIVER*, UTL_DTCaptureFailsResStruct> &resmap = Data.GetResultStructMap();
    UTL_DTCaptureFailsResStruct &res = resmap[driver];
    
    int nslices = Data.ValidSlice.size();
    
    (*res.Fails).clear();
    (*res.Fails).resize(nslices);

    unsigned nPins = res.Pins.GetNumPins();

    RemoveFails();
    CollectFails(res, nslices);
    SetCurrentFails(res);    
    
//---------------------------------------------------------------
    // Do the exit setup after collecting fails
    ExitSetup();
    
//---------------------------------------------------------------
    return true;
}

static int xs_GetXSBoardType(int channel)
{
    if ((channel >= 0) && (channel < PINS_PER_TPA)) {
        int bd_type = ev_ts -> UserConfig.FX_BoardChan_Map[channel];
        switch(bd_type) {
            case EVb_PECFX:     return 1;
            case EVb_PECFX2:    return 2;
            case EVb_PECFXHV:   return 1;
            case EVb_PECHS:     return 1;
            default:
                break;
        }
    }
    return 0;
}

void
XS_CaptureFails::EntrySetup ()
{
    // Setup the hardware for pattern burst to collect fails
    MExecObjPtr -> ExecPrep ();

    XS_SyncToActiveSites ();
    evBackupDone = false;

    if ((FType == Cycles) || (FType == Fails)) {                        /* ignore up to starting conditions */
        unsigned int ifc = SetupData.StartCycle - 1;
        evCheckBackup (&ifc, 1);
    }
    utl_IPinML iPins = UTL_GetInternalPinML (SetupData.Pins);
    iPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
    std::set<int> bds;
    static std::vector<unsigned int> BdMask;
    if (BdMask.empty()) {
        BdMask.resize(PINS_PER_TPA/PINS_PER_PE, 0);
        for (int ii = 0; ii < (512/PINS_PER_PE); ii++) {
            int btype = xs_GetXSBoardType(ii * PINS_PER_PE);
            if (btype >= 1)
                BdMask[ii] = 0xFFFFFFFF;
            if ((btype == 2) && (ev_ts -> UserConfig.FXSlot32ModeChanMap[ii]))
                BdMask[ii + (512/PINS_PER_PE)] = 0xFFFFFFFF;
        }
    }
    std::vector<unsigned int> fapfm(BdMask);
    for (utl_IPinMLIter it1 = iPins.Begin(); !it1.End(); ++it1) {
        int t_pin = (*it1).GetInstance();
        if ((t_pin >= 0) && (t_pin < PINS_PER_TPA))
            fapfm[t_pin / PINS_PER_PE] &= ~(1 << ((t_pin % PINS_PER_PE) * 2));
    }
    SaveFAPFM.clear();
    SaveFAPFM.resize(PINS_PER_TPA / PINS_PER_PE, 0);
    for (int ii = 0; ii < fapfm.size(); ii++) {
        if (BdMask[ii] != 0) {
            SaveFAPFM[ii] = evReg.Read(FAPFM, ii * PINS_PER_PE);
            evReg.Write(FAPFM, ii * PINS_PER_PE, (fapfm[ii] | SaveFAPFM[ii]));
        }
    }
}


void
XS_CaptureFails::ExitSetup ()
{
    if (evBackupDone == TRUE) {
        evRestoreBackup ();
        for (int ii = 0; ii < SaveFAPFM.size(); ii++)
            evReg.Write(FAPFM, ii * PINS_PER_PE, SaveFAPFM[ii] | 0xAAAAAAAA);
    }
}


bool
XS_CaptureFails::CollectFails (UTL_DTCaptureFailsResStruct &res, int num_slices)
{
    int SeqId = cxt -> GetSegmentContextId ();
    ev_VSegmentInfo_struct *seg_cxt = cxt -> GetSegmentContext (SeqId);
    //int NSegs = (seg_cxt != NULL) ? seg_cxt -> NumVSegmentIds() : 1;
    int NSegs = num_slices;
    VIntArray Pins (-1);
    evStuffPins (Pgid, Pins);
    bool pat_finished = false;
    ActExecs = 0;
    int seg_n = 0, ii = 0;
    ev_ExecInfoData Info;
    unsigned pmdg_value = EVr_DNT_FAIL_ONLY_MODE | EVr_DNT_LOG_WRAP_OFF;
    unsigned tssmode_value = EVr_RST_IGN_ALL_FAIL | EVr_RST_IGN_FAIL_TO_SHUTDOWN;
    ev_PackedSiteInfo Sites = cxt -> GetActiveSites ();

    // Make sure timeout is reset so we wait until pattern is finished
    ev_CachedExecSetup& ev_ExecCache = GlobalSectionInfo.GetActiveSectionCachedExecSetup (); 
    ev_ExecCache.ResetTimeout (); // reset timeout value to be sure no value is left over

    // Step 1: Actual fail collection
    int ncycles = NumCycles;
    int nselcycles = NumCycles;
    //int PatternBurstTestCount = 0;
    int sel_offset = 0;
    VInt2dArray counts (-1);
    counts.PreSize (Sites.GetMaxSite (), MAX_CPM_BOARDS * 2);
    while (pat_finished == false) {
        VIntArray filter (-1);
        int fVSeg = (seg_cxt != NULL) ? (*seg_cxt)[0] : 0;
        EVP_ExecutionMode fExecMode = cxt -> GetVSegmentExecMode (fVSeg);
        int logSize = xs_InDVMMode( fExecMode ) ? EV_MAX_LOG_SIZE_VALID / 2 : EV_MAX_LOG_SIZE_VALID;
        XS_ExecutePatterns (pmdg_value, logSize, tssmode_value);
        XS_ResolveBusyLoop ();
        boolean done = TRUE;
        boolean AllDone = TRUE;
        /* collect the fails */
        ev_SiteIterator Iter (Sites);
        int site = 0;
        for (site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
            int *EndCounts = counts[site].GetArray ();
            for (seg_n = 0; seg_n < NSegs; seg_n++) {
                int VSeg = (seg_cxt != NULL) ? (*seg_cxt)[seg_n] : 0;
                EVP_ExecutionMode VSegExecMode = cxt -> GetVSegmentExecMode (VSeg);
                Info.Init (VSegExecMode, site, VSeg, SeqId);
                ev_ExecStatusPolicy policy = XS_GetExecInfo (Info);
                VIntArray fails (0, -16);
                unsigned nrecs = XS_CollectFails (Info, ncycles, Pins, counts[site], fails, done);
                /*PatternBurstTestCount =*/ xs_InDVMMode( fExecMode ) ?
                                        evReg.Read(TSTCA, 0) * 2 : 
                                        evReg.Read(TSTCA, 0);
                if (done == FALSE)
                    AllDone = FALSE;
                if (Info.EStatus)
                    nrecs = 0;

                int ret = ReportData (seg_n, site, fails, nrecs, res);
                if (ret < 0) {
                    return (false);
                }
            }
        }
        ActExecs++;
        if (AllDone == FALSE) {
            if (ActExecs >= SetupData.MaxExec) {
                ActExecs = 0; //+ MissingData;
                pat_finished = true;
            }
            else {              /* Check for backup */
                unsigned int SegIF[ev_MaxSegment];
                memset (SegIF, char(0), sizeof(SegIF));
                ev_SiteIterator Iter1 (Sites);
                for (seg_n = 0; seg_n < NSegs; seg_n++) {
                    int vseg = (seg_cxt != NULL) ? (*seg_cxt)[seg_n] : 0;
                    int MinCount = 0;
                    for (site = Iter1.Start(); !Iter1.Done(); site = Iter1.Next()) {
                        PSeqBoardsPerSiteSegment *BdRec = cxt -> GetPSeqBoards (SeqId, site, vseg);
                        if (BdRec != NULL) {
                            int *EndCounts = counts[site].GetArray ();
                            int Bd = -1;
                            while ((Bd = BdRec -> NextUsedNonDproBd (Bd)) != -1) {
                                if (EndCounts[Bd << 1] > 0) {
                                    if (MinCount < 1)
                                        MinCount = EndCounts[Bd << 1];
                                    else if (MinCount > EndCounts[Bd << 1])
                                        MinCount = EndCounts[Bd << 1];
                                }
                            }
                        }
                    }
                    SegIF[seg_n] = MinCount;
                }
                evCheckBackup (SegIF, NSegs);
            }
        }
        else
            pat_finished = true;
    }

    return (true);
}

// ---------------------------------------------------------------------------
// Note: ReportData () method is called for FType = { Fails, Cycles }
// ---------------------------------------------------------------------------
int
XS_CaptureFails::ReportData (int slice, int site, VIntArray &fail_rec, int nfails, UTL_DTCaptureFailsResStruct &res)
{
    if (nfails <= 0)
        return 0;

    int *fails = fail_rec.GetArray ();
    int EndCycle = SetupData.StartCycle + NumCycles;
    
    if (FType == Fails) {
        // The fails_rec has fails sorted per board, need to sort them for all pins
        // so as to find the first 'NumCycles' fails correctly. Update EndCycles based on NumFailCycles.
        qsort ((void *)fails, nfails, sizeof(int) * 2, cyclecompare); // *2 -> sort only cycle count
        // Find the End cycle count
        int prev_count = -1;
        int ufails = 0; // unique cycle fails
        for (int cycl_idx = 0; cycl_idx < nfails; cycl_idx++) {
            if ((fails[cycl_idx << 1] >= SetupData.StartCycle) && (prev_count != fails[cycl_idx << 1])) {
                prev_count = fails[cycl_idx << 1];
                ++ufails;
                if (ufails == NumCycles) {
                    break;
                }
            }
        }
        if (prev_count > 0) {
            EndCycle = prev_count + 1;
        }
    } // if (FType == Fails)

    //bool bFailFound = false;
    for (int ii = 0; ii < nfails; ii++) {
        int actual_fail_count = fails[ii << 1];
        if ((actual_fail_count >= SetupData.StartCycle) && (actual_fail_count < EndCycle)) {
            int ralative_fail_count = actual_fail_count - SetupData.StartCycle;
            int failing_pin_index = fails[(ii << 1) + 1];
            bool valid_fail_to_add = false;
            if ((failing_pin_index >= 0) && (failing_pin_index < NumPins) && (site > 0) && (site <= ev_MaxSite)) {
                if (FType == Fails) {
                    valid_fail_to_add = true;
                } // if (FType == Fails)
                else if ((FType == Cycles) && (ralative_fail_count < NumCycles)) {
                    valid_fail_to_add = true;
                } // else if ((FType == Cycles) && ...)
                if (valid_fail_to_add == true) {
                    // NumCycles is the user requested number of fail cycles.
                    int fpin = failing_pin_index;
                    int fcount = actual_fail_count;
                    
                    AddFail(slice, site, fcount, fpin);
                    //bFailFound = true;
                    
                } // if (valid_fail_to_add == true)
            } // if ((failing_pin_index >= 0) && ...)
        } // if ((actual_fail_count >= SetupData.StartCycle) && ...)
    } // for (int ii = 0; ...)
    
//    if( !bFailFound )
//        AddFail(slice, site, -1, -1); //no fail
    
    return (0);
} // XS_CaptureFails::ReportData ()

void XS_CaptureFails::AddFail(int slice, int site, int cycle, int pin)
{
    unsigned slsi = ((slice & 0xffff) << 16) | (site & 0xffff);
    
    if( (cycle > -1) && (pin > -1) )
        errSliceSiteCycle[slsi][cycle].push_back(pin);
    else //no fail
        errSliceSiteCycle[slsi].clear();
}
    
void XS_CaptureFails::SetCurrentFails(UTL_DTCaptureFailsResStruct &res)
{
    unsigned nPins = res.Pins.GetNumPins();
    int size0 = errSliceSiteCycle.size();
    int currentSlice = -1;
    int SeqId = cxt -> GetSegmentContextId();
    ev_VSegmentInfo_struct *seg_cxt = cxt -> GetSegmentContext(SeqId);
    int NSegs = (seg_cxt != NULL) ? seg_cxt -> NumVSegmentIds() : 1;
    for(_sliceSiteCycleIter it = errSliceSiteCycle.begin(); it != errSliceSiteCycle.end(); it++) {
        _sliceSite slsi_read = it->first;
        int slice_index = slsi_read >> 16;
        int site = slsi_read & 0xffff;
        int nfails = errSliceSiteCycle[slsi_read].size();
        int sliceid = (seg_cxt != NULL) ? (*seg_cxt)[slice_index] : 0x10000;
        UTLDigitalSlice slice(sliceid);
        
        if(currentSlice != slice_index) { // do this for the same slice only once
            currentSlice = slice_index;
            int cycle_count = evReg.Read(TSTCA, 0) * slice.GetDataRatio();
            res.TotalCycles[slice_index] = cycle_count;		// need to report back the acutual number of executed cycles
            (*res.Fails)[slice_index].resize(ActiveSites.GetLargestSite() + 1); // the structure needs to be allocated for processFails() to use even there is no fails.
        }
        if(nfails > 0)
            (*res.Fails)[slice_index][(SITE)site].resize(nfails);
        else
            continue; //no fails for current slice/site
        //----
        _cyclesRef cl = it->second;
        int failIdx = 0;
        for(_cyclesIter it_cl = cl.begin(); it_cl != cl.end(); it_cl++) {
            _cycle cycle_read = it_cl->first;
            UTL_DigitalFailRecord &rec = (*res.Fails)[slice_index][(SITE)site][failIdx];
            failIdx++;
            rec.SetFail(cycle_read, nPins);
            int nfailpins = errSliceSiteCycle[slsi_read][cycle_read].size();
            _pinsRef pin = it_cl->second;
            for(_pinsIter it_pn = pin.begin(); it_pn != pin.end(); it_pn++) {
                _pin pin_read = *it_pn;
                rec.SetPinFail(pin_read);
            }
        }
    }
}

void XS_CaptureFails::RemoveFails()
{
    for(_sliceSiteCycleIter it = errSliceSiteCycle.begin(); it != errSliceSiteCycle.end(); it++)
    {
        _cyclesRef cl = it->second;
        for(_cyclesIter it_cl = cl.begin(); it_cl != cl.end(); it_cl++)
        {
            _pinsRef pin = it_cl->second;
            pin.clear();
        }
        cl.clear();
    }
    errSliceSiteCycle.clear();
}

//--------------------------------------------------------
//--------------------------------------------------------

XS_ScanDatalogFails::
XS_ScanDatalogFails() : BurstId(UTLBaseWrapper::InvalidID), Pins(UTL_VOID), NumCycleFails(0), UseRL(false), RC(NULL), Slices()
{
    unsigned int burst_id = UTLBurstExecSupport::GetActiveBurstId();
    unsigned int nfails = UTLBurstExecSupport::GetActiveDatalogSize();
    UTLBurstExecSupport burst(burst_id);
    if (burst.Valid() && (nfails >= 1) && (UTLBurstExecSupport::GetActiveDatalogMode() == DIGITAL_COLLECT_SCAN)) {
        int activeDigitalId = UTLTestProgSupport::GetActiveDigitalID();
        XS::WFCompiler *xs_wfcomp = XS::WFCompilerManager::instance() -> GetWFCompiler(activeDigitalId, false);
        if (xs_wfcomp != NULL) {
            UTLWFCompilerSupport wfcomp = xs_wfcomp -> GetGenericCompiler();
            if (wfcomp.Valid()) {
                Pins = wfcomp.GetCachedTestPins();
                if (Pins.GetNumPins() == 0)
                    Pins = burst.GetPins();
                if (Pins.GetNumPins() > 0) {
                    BurstId = burst_id;
                    NumCycleFails = nfails;
                    UseRL = /* false */ true;			// This needs to be updated when RegCap is ready
                    UTLDigitalSliceIter slice_iter = burst.GetDigitalSliceIter();
                    for (slice_iter.Begin(); !slice_iter.End(); ++slice_iter) {
                        Slices.push_back(*slice_iter);
                        if ((*slice_iter).GetDataRatio() > 1)
                            UseRL = true;			// This should not happen with scan but it may be possible in MTD
                    }
                    if (UseRL == false) {
                        if (RC == NULL)
                            RC = new XS_RegCaptureFails();
                        utl_IPinML ipins = UTL_GetInternalPinML(Pins);
                        ipins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
                        RC -> SetInput(ipins, NumCycleFails);
                    }
                }
            }
        }
    }
}

XS_ScanDatalogFails::
~XS_ScanDatalogFails()
{
    if (RC != NULL) {
        delete RC;
        RC = NULL;
    }
}

bool XS_ScanDatalogFails::
Setup()
{
    if (BurstId != UTLBaseWrapper::InvalidID) {
        if (RC != NULL)
            RC -> Setup();
        return true;
    }
    return false;
}

bool XS_ScanDatalogFails::
Execute()
{
    if (Pins.GetNumPins() > 0) {
        if ((UseRL == false) && (RC != NULL))
            return ExecuteRC();
        return ExecuteRL();
    }
    return false;
}

// execute with response log
bool XS_ScanDatalogFails::
ExecuteRL()
{
    int SeqId = cxt -> GetSegmentContextId();
    ev_VSegmentInfo_struct *seg_cxt = cxt -> GetSegmentContext(SeqId);
    ev_PackedSiteInfo Sites = cxt -> GetActiveSites();
    VInt2dArray counts(-1);
    counts.PreSize(Sites.GetMaxSite(), MAX_CPM_BOARDS * 2);
    VIntArray pin_lu(-1, PINS_PER_TPA);
    utl_IPinML ipins = UTL_GetInternalPinML(Pins);
    ipins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
    std::vector<std::map<int, unsigned int> > pin_fails(Sites.GetMaxSite() + 1);
    for (utl_IPinMLIter it1 = ipins.Begin(); !it1.End(); ++it1) {
        int t_pin = (*it1).GetInstance();
        int pgid = (*it1).GetPgid();
        pin_lu[t_pin] = pgid;
        pin_fails[(*it1).GetSite()][pgid] += evReg.Read(PFCNT, t_pin);
    }
    bool pat_finished = false;
    UTLDigitalScanFailCache *scan_fails = UTLDigitalScanFailCache::instance();
    ev_ExecInfoData Info;
    std::vector<unsigned int> ifails(Slices.size(), 0), prev_fails(Slices.size(), 0);
    bool is_passing = true, backup_done = false;
    std::vector<int> sites;
    std::vector<bool> total_fails_done(Slices.size(), false);
    ev_SiteIterator Iter(Sites);
    int site = 0;
    for (site = Iter.Start(); !Iter.Done(); site = Iter.Next())
        sites.push_back(site);
    std::vector<bool> site_done(sites.size(), false), no_more_fails(sites.size(), false);
    int fVSeg = (seg_cxt != NULL) ? (*seg_cxt)[0] : 0;
    EVP_ExecutionMode fExecMode = cxt -> GetVSegmentExecMode (fVSeg);
    int logSize = xs_InDVMMode( fExecMode ) ? EV_MAX_LOG_SIZE_VALID / 2 : EV_MAX_LOG_SIZE_VALID;
    while ((pat_finished == false) && (scan_fails != NULL)) {
        VIntArray filter(-1);
        boolean done;
        bool AllDone = true;
        /* collect the fails */
        for (int seg_n = 0; seg_n < Slices.size(); seg_n++) {
            UTLDigitalScanFailSliceCache *scan_slice = scan_fails -> GetDriverCache(XS::WFCompilerManager::GetHardwareType(), Slices[seg_n]);
            if (scan_slice != NULL) {
                prev_fails[seg_n] = ifails[seg_n];
                ifails[seg_n] = 0xFFFFFFFF;
                int VSeg = (int)Slices[seg_n];
                EVP_ExecutionMode VSegExecMode = cxt -> GetVSegmentExecMode(VSeg);
                scan_slice -> SetHWTypes(XS::WFCompilerManager::GetHardwareTypes());
                bool do_total_fails = (total_fails_done[seg_n] == false) ? true : false;
                std::vector<std::map<unsigned int, std::set<int> > > lfails(sites.size());
                int si = 0;
                for (si = 0; si < sites.size(); si++) {
                    if (site_done[si])
                        continue;
                    site = sites[si];
                    Info.Init(VSegExecMode, site, VSeg, SeqId);
                    VIntArray fails(0, -16);
                    unsigned nrecs = XS_CollectFails(Info, logSize * 32, pin_lu, counts[site], fails, done);
                    if (done)
                        no_more_fails[si] = true;
                    std::set<int> pgids;
                    for (int ii = 0; ii < nrecs; ii++) {
                        unsigned int cycle = fails[ii << 1];
                        int pgid = fails[(ii << 1) + 1];
                        lfails[si][cycle].insert(pgid);
                        pgids.insert(pgid);
                        is_passing = false;
                        if ((ii == (nrecs - 1)) && (cycle < ifails[seg_n]))
                            ifails[seg_n] = cycle;
                    }
                    if (do_total_fails) {
                        unsigned int total_fails = 0;
                        for (auto itp = pgids.begin(); itp != pgids.end(); ++itp)
                            if (pin_fails[site].find(*itp) != pin_fails[site].end())
                                total_fails += pin_fails[site][*itp];
                        scan_slice -> AddTotalFails(UTL::SITE(site), total_fails);
                    }
                }
                for (si = 0; si < sites.size(); si++) {
                    if (site_done[si])
                        continue;
                    for (auto it1 = lfails[si].begin(); it1 != lfails[si].end(); ++it1) {
                        if ((it1 -> first > prev_fails[seg_n]) && (it1 -> first <= ifails[seg_n])) {
                            for (auto it2 = it1 -> second.begin(); it2 != it1 -> second.end(); ++it2) {
                                if (scan_slice -> AddFail(UTL::SITE(sites[si]), it1 -> first, *it2) == false) {
                                    site_done[si] = true;
                                    break;
                                }
                            }
                            if (site_done[si])
                                break;
                        }
                    }
                    if (no_more_fails[si])
                        site_done[si] = true;
                    if (site_done[si] == false) {
                        AllDone = false;
                    }
                }
                total_fails_done[seg_n] = true;
            }
        }
        if (AllDone == FALSE) {
            evCheckBackup(&ifails.at(0), ifails.size());
            unsigned pmdg_value = EVr_DNT_FAIL_ONLY_MODE | EVr_DNT_LOG_WRAP_OFF;
            unsigned tssmode_value = EVr_RST_IGN_ALL_FAIL | EVr_RST_IGN_FAIL_TO_SHUTDOWN;
            XS_ExecutePatterns (pmdg_value, logSize, tssmode_value);
            XS_ResolveBusyLoop ();
            backup_done = true;
        }
        else
            pat_finished = TRUE;		// for now we do not attempt to re-execute
    }
    if (backup_done)
        evRestoreBackup();
    return is_passing;
}

// execute with reg_cap
bool XS_ScanDatalogFails::
ExecuteRC()
{
    return false;
}

//--------------------------------------------------------

XS_RegCaptureFails::
XS_RegCaptureFails() : IPins(), NFails(0)
{
}

XS_RegCaptureFails::
~XS_RegCaptureFails()
{
}

void XS_RegCaptureFails::
SetInput(const utl_IPinML &pins, unsigned int ncycles)
{
    IPins = pins;
    NFails = ncycles;
}

void XS_RegCaptureFails::
Setup(unsigned int ignore_fails)
{
}

