/*
**  dsp_rcv_capture.cxx
**
**  Copyright 6/2001   LTX Corp
**
**  Created by Bryon Daly
**
*/

#if defined(TMS) && !defined(TMS_SIM)
#include <vxLib.h>
#include "VxWorks/ppc603/target/mcp750.dpro/evBoardStuff.hxx"
#endif

#include <stdio.h>
#include <target_name.h>

#include <tms/DPRO_FunctionPackets.hxx>
#include <tms/TMSContext.hxx>
#include "DPROGlue.hxx"
#include "DPRO_lite.hxx"
#include "DPROPattern.hxx"

#define CBANKSEL_BANKS 8

//#define DEBUG_PREP_MSG

#include <tms/dsp_supp_compiler.h>
#include "dsp_rcv_capture.hxx"
#include <tms/dpro_compiler.h>
#include "dsp_rcv_hw.hxx"
#include <stddef.h>
#include <mtplib/evx_typedefs.hxx>
#include <tms/TMSPacket.hxx>

#define PREP_SUCCESS 1  // success
#define PREP_UNSUCC  0  // unsuccessful, but no error generated
#define PREP_ERR    -1  // failure return status generated


VOID DumpCPMData(unsigned long addr, int len);  // proto from DPROPattern.cxx
VOID resetCurState(void);
int SetupCaptureHW(evRegCache &regcache, WORD settype, PtrCaptObj pCapt, LWORD *pChans, int numchans, evt_TMSActionPacket &rplyPkt);
int SetCaptureInfo(PtrDproPG pPG, WORD site, ev_DPRO_MeasureMode measMode, PtrCaptObj pCapt, evt_TMSActionPacket &rplyPkt);
boolean SetSiteState(PtrDproPG pPG, WORD site, WORD settype, WORD &numsetsites, WORD *setsites, 
                     PtrDproPG &pChanPG, evt_TMSActionPacket &rplyPkt);
int AllocateChanSetToSite(PtrDproPG pPG, WORD site, ev_DPRO_MeasureMode measMode, evt_TMSActionPacket &rplyPkt);
int SetCaptureCalcBusy(PtrCaptObj pCapt, evt_TMSActionPacket &rplyPkt);
int newAppendSetupCacheEntry(evRegCache &Cache, int SetupStrInst, PtrCaptObj pCapt, 
                             LWORD *pChans, int numChans, evt_TMSActionPacket &rplyPkt);


// GLobal list of current capture state for all hardware
PREPARED_STATE cur_state = {FALSE, FALSE, NULL, NULL, NULL, DPRO_UNALLOCATED_CHAN, 
                            0, {0, 0},  0, {0, 0},  0, {0, 0},  0, {0, 0}, {0, (CPM_KEY *)NULL}};

/*
** This is the bank number of which dpro we are, DPROMain sets this to proper value.
*/
WORD dpro_bank = 0;

boolean needSetupCaptureHW = FALSE;  /* set if we need to set up any captures in prepare */ 

LWORD CPMLocs[CPM_MEM_SIZE];
INT CPMData[CPM_MEM_SIZE];
ev_DPRO_CPMControl CPMCtrl[CPM_MEM_SIZE];
LWORD CPMLocs_in_use[CPM_MEM_SIZE];
LWORD Total_CPMLocs_in_use;


/*-h- boolean PrepareThreadCaptures(ThreadPinGroupCapt *pThrdCaptures, evt_TMSActionPacket &rplyPkt)
**
*/
boolean PrepareThreadCaptures(ThreadPinGroupCapt *pThrdCaptures, evt_TMSActionPacket &rplyPkt, boolean strict_setup)
    {
    char replyBuff[256];
    int capind;
    int numcaps = pThrdCaptures->numCaptures;
    int Used_CPMLoc = 0;
    boolean this_dpro_bank_enabled = FALSE;  // track if we've got to do any captures on this board

#ifdef DEBUG_PREP_MSG
    printf("\n*********************\n");
    printf("PrepareThreadCaptures for DPRO Bank %d: %08x :\n", dpro_bank, pThrdCaptures );
    printf("\tSeqID: %#010x    ThrdID: %#010x    # of Captures %d\n", 
           pThrdCaptures->seq_id, pThrdCaptures->thrd_id, pThrdCaptures->numCaptures);
    printf("\tactive_sites = %#010x\n", GetActiveSitesWr());
    printf("\tstrict_setup = %s\n", (strict_setup) ? "TRUE" : "FALSE");
#endif /* DEBUG_PREP_MSG */

    /*
    ** first, we need to reset everything
    ** do fast reset here, since we need to do this every time and it's too slow to
    ** clear the whole CPM every time we do a capture
    */
    resetPrepState(FAST_RESET);

    // reset StrbsPrepped bool for all pin groups
    PtrDproTH  pDproTH = GetCurrDproTHPtr();
    PtrDproPG  pTmp;
    if (pDproTH == (PtrDproTH)NULL)
        {
        // Error: abort prepare
        sprintf(replyBuff, "ERROR: No TH exists (currDproTH = NULL)!!   (dpro%d)\n", dpro_bank);
        printf("\t===> %s", replyBuff);
        ReturnStatus(rplyPkt, DSP_Rcv_prepare_thread , EV_DSP_RCV_BAD_PGID, replyBuff);
        return FALSE;
        }
    // loop through all pin groups, clearing assorted prepare flags
    pTmp = pDproTH->pPinGroups;
    for (; pTmp != NULL; pTmp = pTmp->pNext)
        {
        pTmp->StrbsPrepped = FALSE;
        pTmp->pg_chans = DPRO_UNALLOCATED_CHAN;
        pTmp->pg_sets = DPRO_UNALLOCATED_SET;
        // we could go through each site in the pg here and clear out
        // the site's chan info as well, but I don't think that's necessary for now
        }

    if (numcaps < 1)
        {
        // Error: abort prepare
        sprintf(replyBuff, "ERROR : No captures selected for preparation.   (dpro%d)\n", dpro_bank);
        printf("\t===> %s", replyBuff);
        ReturnStatus(rplyPkt, DSP_Rcv_prepare_thread, EV_DSP_RCV_EMPTY_SELECTION, replyBuff);
        return FALSE;
        }

    /*
    ** go through every pingroup allocating dpro chans/sets to pingroup sites
    */
    for (capind = 0; capind < numcaps; capind++)
        {
        /*
        ** look up pin group
        */
        PtrDproPG pCurrPG = GetDproPinGroup(pThrdCaptures->pinGrpCapt[capind].pinGroup);
        if (pCurrPG == (PtrDproPG)NULL)
            { 
            // Error: abort prepare
            sprintf(replyBuff, "ERROR: Pin Group '%s' does not exist !!   (dpro%d)\n",
                    pThrdCaptures->pinGrpCapt[capind].pinGroup, dpro_bank);
            printf("\t===> %s", replyBuff);
            ReturnStatus(rplyPkt, DSP_Rcv_prepare_thread, EV_DSP_RCV_BAD_PGID, replyBuff);
            resetPrepState(FULL_RESET);
            return FALSE;
            }
        ev_DPRO_MeasureMode measMode = pThrdCaptures->pinGrpCapt[capind].measMode;
        DBG_PREP(printf("---> processing channel allocation for PG: '%s'\n", pThrdCaptures->pinGrpCapt[capind].pinGroup));
        DBG_PREP(printf("     Measure mode ==> %s\n", measMode ? "DVM/Mux" : "Standard" ));

        /*
        ** if pingroup not already allocated (from a previous iteration here), allocate
        ** a chan and set for all active sites on this board
        */
        if (pCurrPG->pg_chans == DPRO_UNALLOCATED_CHAN)  // if cur pg isn't already added
            {

            DBG_PREP(printf( "    ----> Meas mode %d  :  allocated chans %x\n", measMode, cur_state.allocated_chans ));

            // must have both channels available if in DVM/Mux mode
            if ( (measMode == DPRO_DVM_Mux) && (cur_state.allocated_chans & DPRO_BOTH_CHANS) )
                {                               // if using DVM/Mux mode
                // Error: abort prepare
                sprintf(replyBuff, "ERROR: Unable to allocate A & B channels for pin group '%s': "
                        "A, B or both are already allocated   (dpro%d)\n",
                        pThrdCaptures->pinGrpCapt[capind].pinGroup, dpro_bank);
                printf("\t===> %s", replyBuff);
                ReturnStatus(rplyPkt, DSP_Rcv_prepare_thread, EV_DSP_RCV_OVERCONSTRAINED, replyBuff);
                resetPrepState(FULL_RESET);
                return FALSE;
                }
            // check if we have a free dpro chan still if not in DVM/Mux mode
            else if (cur_state.allocated_chans == DPRO_BOTH_CHANS) // if no free channels left to allocate for this pg
                {
                // Error: abort prepare
                sprintf(replyBuff, "ERROR: Unable to allocate a channel for pin group '%s': "
                        "all channels already allocated   (dpro%d)\n",
                        pThrdCaptures->pinGrpCapt[capind].pinGroup, dpro_bank);
                printf("\t===> %s", replyBuff);
                ReturnStatus(rplyPkt, DSP_Rcv_prepare_thread, EV_DSP_RCV_OVERCONSTRAINED, replyBuff);
                resetPrepState(FULL_RESET);
                return FALSE;
                }

            // for each active site on this board, alloc a dpro chan/set per site
            LWORD active_sites = GetActiveSitesWr();
            for (INT sitemask=1, sitect=0; sitect < MAX_SITES; sitect++, sitemask<<=1)
                {
                if ( sitemask & active_sites )  // active sites only
                    {
                    DBG_PREP(printf("\tpCurrPG->pgSites[%d].sitebank = %d   dpro_bank = %d <%x/%x>\n",
                                    sitect, pCurrPG->pgSites[sitect].sitebank, dpro_bank, sitemask, active_sites));
                    // if active site and site is on this board
                    if (pCurrPG->pgSites[sitect].sitebank == dpro_bank)
                        {
                        DBG_PREP(printf("---> allocating channel for capture for site: %d  bank: %d  "
                                        "pin set: %s  (%d)\n",
                                        sitect, pCurrPG->pgSites[sitect].sitebank,
                                        ((pCurrPG->pgSites[sitect].sitesetrng == 0) ? "0-63" : "64-127"),
                                        pCurrPG->pgSites[sitect].sitesetrng));

                        // try to allocate hw for this PG/site
                        int alloc_status = AllocateChanSetToSite(pCurrPG, sitect, measMode, rplyPkt);
                        if (alloc_status == PREP_UNSUCC)
                            {
                            // Error: abort prepare
                            sprintf(replyBuff, "ERROR: Unable to allocate a channel for pin "
                                    "group '%s' site %ld   (dpro%d)\n",
                                    pThrdCaptures->pinGrpCapt[capind].pinGroup, sitect, dpro_bank);
                            printf("\t===> %s", replyBuff);
                            ReturnStatus(rplyPkt, DSP_Rcv_prepare_thread, EV_DSP_RCV_OVERCONSTRAINED,
                                         replyBuff);
                            resetPrepState(FULL_RESET);
                            return FALSE;
                            }
                        else if (alloc_status == PREP_ERR)
                            {
                            // Error: abort prepare
                            return FALSE;  // error status returned by AllocateChanSetToSite
                            }

                        // mark that this dpro board has at least one capture to prepare for
                        this_dpro_bank_enabled = TRUE;

                        // mark that we have at least one allocated site in this PG on this dpro bank
                        pCurrPG->bank_enabled = TRUE;  // pin group is active in this dpro bank
                        }
                    else
                        {
                        DBG_PREP(printf("   site not located on this board\n"));
                        }
                    }
                else
                    {
                    //DBG_PREP(printf("   site not active\n"));
                    }
                }
            }
        else  // we've already done this pin group; no need to repeat doing it
            {
            DBG_PREP(printf("Pin group '%s' already has channel allocation\n", 
                            pThrdCaptures->pinGrpCapt[capind].pinGroup));
            }
        }

    // if we haven't encountered any (active) sites on this board, quietly exit
    // the prepare (this is not error condition)
    if (!this_dpro_bank_enabled)
        {
        DBG_PREP(printf("No selected pingroups with (active) sites on this DPRO board   (dpro%d)\n", dpro_bank));
        resetCurState();
        return TRUE;
        }

    /*
    ** go through every pingroup/capture element, setting up CPM, hw, etc
    */
    for (capind = 0; capind < numcaps; capind++)
        {
        /*
        ** look up pin group
        */
        PtrDproPG pCurrPG = GetDproPinGroup(pThrdCaptures->pinGrpCapt[capind].pinGroup);
        if (pCurrPG == (PtrDproPG)NULL)
            { 
            // Error: abort prepare
            sprintf(replyBuff, "ERROR: Pin Group '%s' does not exist !!   (dpro%d)\n",
                    pThrdCaptures->pinGrpCapt[capind].pinGroup, dpro_bank);
            printf("\t===> %s", replyBuff);
            ReturnStatus(rplyPkt, DSP_Rcv_prepare_thread, EV_DSP_RCV_BAD_PGID, replyBuff);
            resetPrepState(FULL_RESET);
            return FALSE;
            }
        ev_DPRO_MeasureMode measMode = pThrdCaptures->pinGrpCapt[capind].measMode;

        // if the PG is enabled, add strobes and bs/el's
        if (pCurrPG->bank_enabled)
            {
#ifdef DEBUG_PREP_MSG
            printf("--> processing CPM for PG: '%s'    Capture: '%s'   DPRO Bank %d\n",
                   pThrdCaptures->pinGrpCapt[capind].pinGroup,
                   pThrdCaptures->pinGrpCapt[capind].captName, dpro_bank );

            printf("\t\tpgid = %d       : ", pCurrPG->pgid);
            printf("    numSites = %d : ", pCurrPG->numSites);
            printf("    numPins = %d\n", pCurrPG->numPins);
            printf("\t\tnumStrbList    = %d : ", pCurrPG->numStrbList);
            printf("    pStrbList    = %#010x\n", pCurrPG->pStrbList);
            printf("\t\tnumCaptMemList = %d : ", pCurrPG->numCaptMemList);
            printf("    pCaptMemList = %#010x\n", pCurrPG->pCaptMemList);
#endif /* DEBUG_PREP_MSG */

            /*
            ** add pin group's stobes to CPM if not already there
            */
            if (!pCurrPG->StrbsPrepped)
                {
                DBG_PREP(printf("--> adding strobes for Pin Group '%s'\n", pCurrPG->name));

                // set CPM bits for which sets to strobe on for this pg
                LWORD strobe_bits =
                    ((pCurrPG->pg_sets & DPRO_SET_A_LOW) ? ShiftA0 : NoAction) |
                    ((pCurrPG->pg_sets & DPRO_SET_A_HIGH) ? ShiftA1 : NoAction) |
                    ((pCurrPG->pg_sets & DPRO_SET_B_LOW) ? ShiftB0 : NoAction) |
                    ((pCurrPG->pg_sets & DPRO_SET_B_HIGH) ? ShiftB1 : NoAction);

                DBG_PREP(printf("\t\tstrobe_bits = %#010x for pg_sets %#06x\n", strobe_bits, pCurrPG->pg_sets ));

                // loop through all strobes in pin group
                PtrDspRcvLoc pStrb = pCurrPG->pStrbList;
                if (pStrb == (PtrDspRcvLoc)NULL)
                    {
                    DBG_PREP(printf("\n ===> Empty pStrb list\n\n"));
                    }
                while (pStrb != (PtrDspRcvLoc)NULL)
                    {
                    DBG_PREP(printf("\t\tstrobe seq: %#010x  strobe thrd: %#010x   locType: %d    dvm/mux? %c\n",
                                    pStrb->loc->sequenceId, pStrb->loc->threadId, pStrb->locType,
                                    pStrb->loc->dvmMuxAble ? 'Y' : 'N' ));
                    if ( (measMode == DPRO_DVM_Mux) && ( ! pStrb->loc->dvmMuxAble ) ) 
                        {                               // if using DVM/Mux mode
                        // Error: abort prepare
                        sprintf(replyBuff, "ERROR: DvmMuxMode was selected for Capture '%s'\n",
                                pThrdCaptures->pinGrpCapt[capind].captName );
                        printf("\t===> %s", replyBuff);
                        ReturnStatus(rplyPkt, DSP_Rcv_prepare_thread, EV_DSP_RCV_NO_DVM_MUX_MODE, replyBuff);
                        resetPrepState(FULL_RESET);
                        return FALSE;
                        }
                    // only add strobes for our sequence/thread
                    if ((pStrb->loc->sequenceId == pThrdCaptures->seq_id) &&
                        (pStrb->loc->threadId == pThrdCaptures->thrd_id))
                        {
                        LWORD cpmct = 0;
                        DBG_PREP(printf("--> matching Strobe DspRcvLoc found. %d locations\n", 
                                        pStrb->loc->numLoc ));
                        for (INT i=0; i < pStrb->loc->numLoc; i++)
                            { 
                            DBG_PREP(printf("\t\tCPM addr: %#010x <%10u>\n", 
                                            pStrb->loc->physAddr[i], pStrb->loc->physAddr[i]));

                            // add strobe address to our CPM
                            CPMLocs[cpmct] = pStrb->loc->physAddr[i];
                            CPMLocs_in_use[Total_CPMLocs_in_use++] = pStrb->loc->physAddr[i];
                            CPMData[cpmct] = NoChange;   // strobes don't use data field; leave data alone
                            CPMCtrl[cpmct++] = ev_DPRO_CPMControl(strobe_bits);
                            }
                        MergePattern(CPMLocs, cpmct, CPMCtrl, CPMData);
                        }
                    else
                        {
                        DBG_PREP(printf(" ==> non matching DspRcvLoc found\n"));
                        }
                    pStrb = pStrb->pNextLoc;
                    }
                pCurrPG->StrbsPrepped = TRUE;
                }
            else
                {
                DBG_PREP(printf("===> Already added strobes for Pin Group '%s'\n", pCurrPG->name));
                }
        
            /*
            ** add any matching EL's and BS's on the PG for specified captures
            */
            DBG_PREP(printf("--> adding BS's and EL's for Pin Group '%s'\n", pCurrPG->name));

            // Set CPM bits for which chans to capture on for this pg
            LWORD chan_bits = StrobePPC |
                ((pCurrPG->pg_chans & DPRO_CHAN_A) ? CompleteA : NoAction) |
                ((pCurrPG->pg_chans & DPRO_CHAN_B) ? CompleteB : NoAction);

            DBG_PREP(printf("\t\tchan_bits = %#010x for pg_chans %#06x\n", chan_bits, pCurrPG->pg_chans ));

            PtrCaptMemEntry pCMList = pCurrPG->pCaptMemList;
            if (pCMList == (PtrCaptMemEntry)NULL)
                {
                DBG_PREP(printf("\n ===> Empty pCMList list\n\n"));
                }
            while (pCMList != (PtrCaptMemEntry)NULL)  // for all capture mem list entries
                {
                if (strcmp(pCMList->name, pThrdCaptures->pinGrpCapt[capind].captName) == 0)
                    {
                    DBG_PREP(printf("  --> adding locations for Capture: '%s'\n", pCMList->name));
                    ///////////////////////////
                    // loop though all End Locations
                    ///////////////////////////
                    PtrDspRcvLoc pCMem =  pCMList->pEndCaptLocs;
                    if (pCMem == (PtrDspRcvLoc)NULL)
                        {
                        DBG_PREP(printf("\n ===> Empty EL pCMem list\n\n"));
                        }
                    while (pCMem != (PtrDspRcvLoc)NULL)  // for all end capture loc structs
                        {
                        // only add EL's for our sequence/thread
                        if ((pCMem->loc->sequenceId == pThrdCaptures->seq_id) &&
                            (pCMem->loc->threadId == pThrdCaptures->thrd_id))
                            {
                            LWORD cpmct = 0;
                            DBG_PREP(printf("--> matching End Loc DspRcvLoc found. %d locations\n", 
                                            pCMem->loc->numLoc ));
                            for (INT i=0; i < pCMem->loc->numLoc; i++)
                                {
                                DBG_PREP(printf("\t\tCPM addr: %#010x <%10u> : ", 
                                                pCMem->loc->physAddr[i], pCMem->loc->physAddr[i]));

                                // add EL addresses to our CPM
                                CPMLocs[cpmct] = pCMem->loc->physAddr[i];
                                CPMLocs_in_use[Total_CPMLocs_in_use++] = pCMem->loc->physAddr[i];
                                CPMData[cpmct] = pCMem->loc->physAddr[i];  // EL's and BS's use their CPM loc as their key
                                CPMCtrl[cpmct++] = ev_DPRO_CPMControl(chan_bits);

                                // for all active sites, add EL addr key to CPMKEYS
                                LWORD active_sites = GetActiveSitesWr();
                                for (INT sitemask=1, sitect=0; sitect < MAX_SITES; sitect++, sitemask<<=1)
                                    {
                                    // if active site and site is on this board
                                    if ((sitemask & active_sites) &&
                                        (pCurrPG->pgSites[sitect].sitebank == dpro_bank))
                                        {
                                        dpro_current_site = sitect;
                                        PtrCaptObj pCapt = (PtrCaptObj)GetDproModObj(NULL, O_CAPTURE,
                                                                                     pCMList->name);
                                        if (pCapt == (PtrCaptObj)NULL)
                                            {
                                            // Error: abort prepare
                                            printf(replyBuff, "==> ERROR: Capture '%s' does not exist !!   (dpro%d)\n",
                                                   pCMList->name, dpro_bank);
                                            printf("%s", replyBuff);
                                            ReturnStatus(rplyPkt, DSP_Rcv_prepare_thread,
                                                         EV_DSP_RCV_BAD_CAPTURE, replyBuff);
                                            resetPrepState(FULL_RESET);
                                            return FALSE;
                                            }

                                        if (SetCaptureInfo(pCurrPG, sitect, measMode, pCapt, rplyPkt) != PREP_SUCCESS)
                                            {
                                            // Error: abort prepare
                                            return FALSE;
                                            }

                                        // add EL key to CPMKEY list
                                        if (!addCPMKey(pCMem->loc->physAddr[i], L_END_CAP, pCapt, rplyPkt))
                                            {
                                            // Error: abort prepare
                                            return FALSE;
                                            }
                                        DBG_PREP(printf("\t\t\tcapture '%s'  site %d added to "
                                                        "CPM_KEY_List  (EL CPM addr: %#04x)\n",
                                                        pCMList->name, sitect, pCMem->loc->physAddr[i]));
                                        }
                                    }
                                }
                            MergePattern(CPMLocs, cpmct, CPMCtrl, CPMData);
                            }
                        else
                            {
                            DBG_PREP(printf(" ==> non matching EL DspRcvLoc found\n"));
                            }
                        pCMem = pCMem->pNextLoc;
                        }
                    ///////////////////////////
                    // loop though all BS locs
                    ///////////////////////////
                    pCMem = pCMList->pBnkSwtchLocs;
                    if (pCMem == (PtrDspRcvLoc)NULL)
                        {
                        DBG_PREP(printf("\n ===> Empty BS pCMem list\n\n"));
                        }
                    while (pCMem != (PtrDspRcvLoc)NULL)  // for all bank switch loc structs
                        {
                        // only add BS's for our sequence/thread
                        if ((pCMem->loc->sequenceId == pThrdCaptures->seq_id) &&
                            (pCMem->loc->threadId == pThrdCaptures->thrd_id))
                            {
                            LWORD cpmct = 0;
                            DBG_PREP(printf("--> matching Bank Switch DspRcvLoc found\n"));
                            for (INT i=0; i < pCMem->loc->numLoc; i++)
                                { 
                                DBG_PREP(printf("\t\tCPM addr: %#010x <%10u\n", 
                                                pCMem->loc->physAddr[i], pCMem->loc->physAddr[i]));

                                // add BS addresses to our CPM
                                CPMLocs[cpmct] = pCMem->loc->physAddr[i];
                                CPMLocs_in_use[Total_CPMLocs_in_use++] = pCMem->loc->physAddr[i];
                                CPMData[cpmct] = pCMem->loc->physAddr[i];  // EL's and BS's use their CPM loc as their key
                                CPMCtrl[cpmct++] = ev_DPRO_CPMControl(chan_bits);

                                // for all active sites, add BS addr key to CPMKEYS
                                LWORD active_sites = GetActiveSitesWr();
                                for (INT sitemask=1, sitect=0; sitect < MAX_SITES; sitect++, sitemask<<=1)
                                    {
                                // if active site and site is on this board
                                    if ((sitemask & active_sites) &&
                                        (pCurrPG->pgSites[sitect].sitebank == dpro_bank))
                                        {
                                        dpro_current_site = sitect;
                                        PtrCaptObj pCapt = (PtrCaptObj)GetDproModObj(NULL, O_CAPTURE,
                                                                                     pCMList->name);
                                        if (pCapt == (PtrCaptObj)NULL)
                                            {
                                            // Error: abort prepare
                                            printf(replyBuff, "==> ERROR: Capture '%s' does not exist !!   (dpro%d)\n",
                                                   pCMList->name, dpro_bank);
                                            printf("%s", replyBuff);
                                            ReturnStatus(rplyPkt, DSP_Rcv_prepare_thread,
                                                         EV_DSP_RCV_BAD_CAPTURE, replyBuff);
                                            resetPrepState(FULL_RESET);
                                            return FALSE;
                                            }

                                        if (SetCaptureInfo(pCurrPG, sitect, measMode, pCapt, rplyPkt) != PREP_SUCCESS)
                                            {
                                            // Error: abort prepare
                                            return FALSE;
                                            }

                                        // add BS key to CPMKEY list
                                        if (!addCPMKey(pCMem->loc->physAddr[i], L_BANK_SW, pCapt, rplyPkt))
                                            {
                                            // Error: abort prepare
                                            return FALSE;
                                            }
                                        DBG_PREP(printf("\t\tcapture '%s'  site %d added to "
                                                        "CPM_KEY_List  (BS CPM addr: %#04x)\n",
                                                        pCMList->name, sitect, pCMem->loc->physAddr[i]));
                                        }
                                    }
                                }
                            MergePattern(CPMLocs, cpmct, CPMCtrl, CPMData);
                            }
                        else
                            {
                            DBG_PREP(printf(" ==> non matching BS DspRcvLoc found\n"));
                            }
                        pCMem = pCMem->pNextLoc;
                        }
                    }
                else
                    {
                    DBG_PREP(printf(" ===> Capture: '%s' not matched, skipping\n", pCMList->name));
                    }
                pCMList = pCMList->pNextCaptMem;
                }
            } 
        else  // if !bank_enabled
            {
#ifdef DEBUG_PREP_MSG
            printf("===> PG '%s' not enabled (no channels allocated for it on this board)\n",
                   pThrdCaptures->pinGrpCapt[capind].pinGroup);
#endif /* DEBUG_PREP_MSG */
            }
        }  // end of capind loop


#if 0
    printf("Dumping CPM data\n");
    DumpCPMData(0, 50);
#endif

    int i;
    evRegCache PrepCache;
    if (needSetupCaptureHW)
        {
        DBG_PREP(printf(" ---> Setting up all hardware for DPRO Bank %d now\n", dpro_bank ));
        PtrDproPG pCurrPG = cur_state.pChanAPG;
        if ( pCurrPG )
            {
            WORD numpins = pCurrPG->numPins;
            DBG_PREP(printf("\tChannel A : numPins = %d\n", pCurrPG->numPins));

            // DPRO_SET_A_LOW
            for (i = 0; i < cur_state.numLowASites; i++)
                {
                WORD site = cur_state.LowASites[i];
                PtrCaptObj pCapt = pCurrPG->pgSites[site].prepped_capture;
                LWORD *pChans = &(pCurrPG->pPinList[numpins * site]);
#ifdef DEBUG_PREP_MSG
                if (pCapt != (PtrCaptObj)NULL)
                    {
                    printf(" --> Setting up pg '%s' site %d on DPRO_SET_A_LOW using capture '%s'\n",
                           pCurrPG->name, site, pCapt->name);
                    }
                else
                    {
                    printf(" ===> NULL pCapt on pg '%s' site %d on DPRO_SET_A_LOW\n", pCurrPG->name, site);
                    }
#endif
                if (pChans == (LWORD *)NULL)
                    {
                    // pChans is not currently valid.  This sometimes happens when ev_exec is slow
                    // sending us the actual pin list for the pin group, which might be sent down
                    // later.  So we only "enforce" this error if the strict_setup bool is set,
                    // else we just set the NeedRePrepare flag, which causes a strict prepare to
                    // be done at run_seq_thread time, by which point we must then have all the
                    // necessary the capture info.
                    if (strict_setup)
                        {
                        // Error: abort prepare
                        sprintf(replyBuff, "INTERNAL ERROR: NULL channel list on pingroup.   (dpro%d)\n", dpro_bank);
                        printf("\t===> %s", replyBuff);
                        ReturnStatus(rplyPkt, DSP_Rcv_prepare_thread, EV_DSP_RCV_INTERNAL_ERR, replyBuff);
                        resetPrepState(FULL_RESET);
                        return FALSE;
                        }
                    else
                        {
                        // We're missing some necessary info which might come later - bail out for now,
                        // but remember that we've aready gotten a prepare and set the reprepare flag
                        // so we'll redo this prepare just before pattern execution
                        printf(" ==> pChans is NULL, not faulting due to non-strict flag\n");
                        cur_state.PrepareDone = TRUE;
                        cur_state.NeedRePrepare = TRUE;
                        return TRUE;
                        }
                    }
                else if (SetupCaptureHW(PrepCache, DPRO_SET_A_LOW, pCapt, pChans, numpins, rplyPkt) == PREP_ERR)
                    {
                    // Error: abort prepare
                    return FALSE;
                    }
                }

            // DPRO_SET_A_HIGH
            for (i = 0; i < cur_state.numHighASites; i++)
                {
                WORD site = cur_state.HighASites[i];
                PtrCaptObj pCapt = pCurrPG->pgSites[site].prepped_capture;
                LWORD *pChans = &(pCurrPG->pPinList[numpins * site]);
#ifdef DEBUG_PREP_MSG
                if (pCapt != (PtrCaptObj)NULL)
                    {
                    printf(" --> Setting up pg '%s' site %d on DPRO_SET_A_HIGH using capture '%s'\n",
                           pCurrPG->name, site, pCapt->name);
                    }
                else
                    {
                    printf(" ===> NULL pCapt on pg '%s' site %d on DPRO_SET_A_HIGH\n", pCurrPG->name, site);
                    }
#endif
                if (pChans == (LWORD *)NULL)
                    {
                    // pChans is not currently valid.  This sometimes happens when ev_exec is slow
                    // sending us the actual pin list for the pin group, which might be sent down
                    // later.  So we only "enforce" this error if the strict_setup bool is set,
                    // else we just set the NeedRePrepare flag, which causes a strict prepare to
                    // be done at run_seq_thread time, by which point we must then have all the
                    // necessary the capture info.
                    if (strict_setup)
                        {
                        // Error: abort prepare
                        sprintf(replyBuff, "INTERNAL ERROR: NULL channel list on pingroup.   (dpro%d)\n", dpro_bank);
                        printf("\t===> %s", replyBuff);
                        ReturnStatus(rplyPkt, DSP_Rcv_prepare_thread, EV_DSP_RCV_INTERNAL_ERR, replyBuff);
                        resetPrepState(FULL_RESET);
                        return FALSE;
                        }
                    else
                        {
                        // We're missing some necessary info which might come later - bail out for now,
                        // but remember that we've aready gotten a prepare and set the reprepare flag
                        // so we'll redo this prepare just before pattern execution
                        printf(" ==> pChans is NULL, not faulting due to non-strict flag\n");
                        cur_state.PrepareDone = TRUE;
                        cur_state.NeedRePrepare = TRUE;
                        return TRUE;
                        }
                    }
                else if (SetupCaptureHW(PrepCache, DPRO_SET_A_HIGH, pCapt, pChans, numpins, rplyPkt) == PREP_ERR)
                    {
                    // Error: abort prepare
                    return FALSE;
                    }
                }
            }

        pCurrPG = cur_state.pChanBPG;
        if (pCurrPG)
            {
            WORD numpins = pCurrPG->numPins;
            DBG_PREP(printf("\tChannel B : numPins = %d\n", pCurrPG->numPins));

            // DPRO_SET_B_LOW
            for (i = 0; i < cur_state.numLowBSites; i++)
                {
                WORD site = cur_state.LowBSites[i];
                PtrCaptObj pCapt = pCurrPG->pgSites[site].prepped_capture;
                LWORD *pChans = &(pCurrPG->pPinList[numpins * site]);
#ifdef DEBUG_PREP_MSG
                if (pCapt != (PtrCaptObj)NULL)
                    {
                    printf(" --> Setting up pg '%s' site %d on DPRO_SET_B_LOW using capture '%s'\n",
                           pCurrPG->name, site, pCapt->name);
                    }
                else
                    {
                    printf(" ==> NULL pCapt on pg '%s' site %d on DPRO_SET_B_LOW\n", pCurrPG->name, site);
                    }
#endif
                if (pChans == (LWORD *)NULL)
                    {
                    // pChans is not currently valid.  This sometimes happens when ev_exec is slow
                    // sending us the actual pin list for the pin group, which might be sent down
                    // later.  So we only "enforce" this error if the strict_setup bool is set,
                    // else we just set the NeedRePrepare flag, which causes a strict prepare to
                    // be done at run_seq_thread time, by which point we must then have all the
                    // necessary the capture info.
                    if (strict_setup)
                        {
                        // Error: abort prepare
                        sprintf(replyBuff, "INTERNAL ERROR: NULL channel list on pingroup.   (dpro%d)\n", dpro_bank);
                        printf("\t===> %s", replyBuff);
                        ReturnStatus(rplyPkt, DSP_Rcv_prepare_thread, EV_DSP_RCV_INTERNAL_ERR, replyBuff);
                        resetPrepState(FULL_RESET);
                        return FALSE;
                        }
                    else
                        {
                        // We're missing some necessary info which might come later - bail out for now,
                        // but remember that we've aready gotten a prepare and set the reprepare flag
                        // so we'll redo this prepare just before pattern execution
                        printf(" ==> pChans is NULL, not faulting due to non-strict flag\n");
                        cur_state.PrepareDone = TRUE;
                        cur_state.NeedRePrepare = TRUE;
                        return TRUE;
                        }
                    }
                else if (SetupCaptureHW(PrepCache, DPRO_SET_B_LOW, pCapt, pChans, numpins, rplyPkt) == PREP_ERR)
                    {
                    // Error: abort prepare
                    return FALSE;
                    }
                }

            // DPRO_SET_B_HIGH
            for (i = 0; i < cur_state.numHighBSites; i++)
                {
                WORD site = cur_state.HighBSites[i];
                PtrCaptObj pCapt = pCurrPG->pgSites[site].prepped_capture;
                LWORD *pChans = &(pCurrPG->pPinList[numpins * site]);
#ifdef DEBUG_PREP_MSG
                if (pCapt != (PtrCaptObj)NULL)
                    {
                    printf(" --> Setting up pg '%s' site %d on DPRO_SET_B_HIGH using capture '%s'\n",
                           pCurrPG->name, site, pCapt->name);
                    }
                else
                    {
                    printf(" ==> NULL pCapt on pg '%s' site %d on DPRO_SET_B_HIGH\n", pCurrPG->name, site);
                    }
#endif
                if (pChans == (LWORD *)NULL)
                    {
                    // pChans is not currently valid.  This sometimes happens when ev_exec is slow
                    // sending us the actual pin list for the pin group, which might be sent down
                    // later.  So we only "enforce" this error if the strict_setup bool is set,
                    // else we just set the NeedRePrepare flag, which causes a strict prepare to
                    // be done at run_seq_thread time, by which point we must then have all the
                    // necessary the capture info.
                    if (strict_setup)
                        {
                        // Error: abort prepare
                        sprintf(replyBuff, "INTERNAL ERROR: NULL channel list on pingroup.   (dpro%d)\n", dpro_bank);
                        printf("\t===> %s", replyBuff);
                        ReturnStatus(rplyPkt, DSP_Rcv_prepare_thread, EV_DSP_RCV_INTERNAL_ERR, replyBuff);
                        resetPrepState(FULL_RESET);
                        return FALSE;
                        }
                    else
                        {
                        // We're missing some necessary info which might come later - bail out for now,
                        // but remember that we've aready gotten a prepare and set the reprepare flag
                        // so we'll redo this prepare just before pattern execution
                        printf(" ==> pChans is NULL, not faulting due to non-strict flag\n");
                        cur_state.PrepareDone = TRUE;
                        cur_state.NeedRePrepare = TRUE;
                        return TRUE;
                        }
                    }
                else if (SetupCaptureHW(PrepCache, DPRO_SET_B_HIGH, pCapt, pChans, numpins, rplyPkt) == PREP_ERR)
                    {
                    // Error: abort prepare
                    return FALSE;
                    }
                }
            }
    
        // Show the cache entry  (very verbose)
        //PrepCache.Dump(); 

        DBG_PREP(printf("---> executing PrepCache for DPRO Bank %d\n", dpro_bank ));
        PrepCache.Execute();

        DBG_PREP(printf("\tDPRO Bank %d CPM Key List:\n", dpro_bank ); dumpCPMKeyList() );
        }
    else  // needSetupCaptureHW == false
        {
        // if we've gotten here, that means we never found any CPM EL's/BS's, so we will
        // never actually be able to capture anything.  Sometimes the pattern compiler
        // doesn't send this info down to us until the thread is run, though, so the CPM
        // info might be missing at prepare time.  So we only "enforce" this error if
        // the strict_setup bool is set, else we just set the NeedRePrepare flag, which
        // causes a strict prepare to be done at run_seq_thread time, by which point we
        // must then have all the necessary capture info.
        if (strict_setup)
            {
            // Error: abort prepare
            sprintf(replyBuff, "ERROR: No end locations found for specified captures.   (dpro%d)\n", dpro_bank);
            printf("\t===> %s", replyBuff);
            dumpCPMKeyList();
            ReturnStatus(rplyPkt, DSP_Rcv_prepare_thread, EV_DSP_RCV_BAD_CAPTURE, replyBuff);
            resetPrepState(FULL_RESET);
            return FALSE;
            }
        else
            {
            // We're missing some necessary info which might come later - bail out for now,
            // but remember that we've aready gotten a prepare and set the reprepare flag
            // so we'll redo this prepare just before pattern execution
            printf(" ==> WARNING: No end locations found for specified captures, "
                   "strict_setup is false, just setting NeedRePrepare flag\n");
            printf("\tCPM Key List dump:\n");
            dumpCPMKeyList();
            cur_state.PrepareDone = TRUE;
            cur_state.NeedRePrepare = TRUE;
            return TRUE;
            }
        }

    cur_state.PrepareDone = TRUE;
    cur_state.NeedRePrepare = FALSE;

    DBG_PREP(printf("\t===> PrepareThreadCaptures for DPRO Bank %d is done <===\n", dpro_bank ) );

    return TRUE;
    }


/*-h- boolean SetupCaptureHW(evRegCache &regcache, WORD settype, PtrCaptObj pCapt, LWORD *pChans, int numchans, evt_TMSActionPacket &rplyPkt)
**
** Computes the instance number and calls the low-level HW setup routine for this capture site
*/
int SetupCaptureHW(evRegCache &regcache, WORD settype, PtrCaptObj pCapt, LWORD *pChans, int numchans, evt_TMSActionPacket &rplyPkt)
    {
    char replyBuff[256];
    ev_DSP_Rcv_status err = EV_DSP_RCV_SUCCESS;

    if ((pCapt != (PtrCaptObj)NULL) && (pChans != (LWORD *)NULL))
        {
        LWORD instance;
        int  address_cont;
        int  data_cont;

        switch ( settype )
            {
            case DPRO_SET_A_LOW:
                address_cont = DPRO_ADRC_A;     // A side
                data_cont    = DPRO_DATAC_LOW;      // DataC0
                break;
            case DPRO_SET_A_HIGH:
                address_cont = DPRO_ADRC_A;     // A side
                data_cont    = DPRO_DATAC_HIGH;     // DataC1
                break;
            case DPRO_SET_B_LOW:
                address_cont = DPRO_ADRC_B;     // B side
                data_cont    = DPRO_DATAC_LOW;      // DataC0
                break;
            case DPRO_SET_B_HIGH:
                address_cont = DPRO_ADRC_B;     // B side
                data_cont    = DPRO_DATAC_HIGH;     // DataC1
                break;
            default:
                // we should never get here 
                sprintf(replyBuff, "INTERNAL ERROR: Invalid capture setup type (NULL capture)   (dpro%d)\n", settype, dpro_bank);
                err = EV_DSP_RCV_INTERNAL_ERR;
                break;
            }

        if ( err == 0 )
            {
            instance = ((address_cont * 4) & 8) + ((data_cont * 4) & 4) + (pCapt->mempos & 3);
            DBG_PREP( printf( "   ++++++++>>>>  Instance %d : address_cont %d  : data_cont %d  : mempos %d\n", 
                              instance, address_cont, data_cont, pCapt->mempos ));
            return newAppendSetupCacheEntry(regcache, instance, pCapt, pChans, numchans, rplyPkt);
            }
        }
    else
        {
        // Error: abort prepare
        if (pCapt == (PtrCaptObj)NULL)
            {
            // we should never get here since we check pCapt in many places
            sprintf(replyBuff, "INTERNAL ERROR: Invalid capture setup selected (NULL capture)   (dpro%d)\n", dpro_bank);
            err = EV_DSP_RCV_INTERNAL_ERR;
            }
        else
            {
            // we should never get here since we check pChans in the routine above this one
            sprintf(replyBuff, "INTERNAL ERROR: Invalid pin list on capture: '%s'  site: %ld   (dpro%d)\n",
                    pCapt->name, pCapt->site, dpro_bank);
            err = EV_DSP_RCV_INTERNAL_ERR;
            }
        }
    printf("\t===> %s", replyBuff);
    ReturnStatus(rplyPkt, DSP_Rcv_prepare_thread, err, replyBuff);
    resetPrepState(FULL_RESET);
    return PREP_ERR;
    }


/*-h- int SetCaptureInfo(PtrDproPG pPG, WORD site, ev_DPRO_MeasureMode measMode, PtrCaptObj pCapt, evt_TMSActionPacket &rplyPkt)
**
** Does some consistency checks on capture struct for this site, then sets assorted hw setup info
** and capture status for this capture site
*/
int SetCaptureInfo(PtrDproPG pPG, WORD site, ev_DPRO_MeasureMode measMode, PtrCaptObj pCapt, evt_TMSActionPacket &rplyPkt)
    {
    char replyBuff[256];

    if (!pCapt)  // internal consistency check
        {
        // Error: abort prepare
        sprintf(replyBuff, "INTERNAL ERROR: NULL capture passed into SetCaptureInfo()   (dpro%d)\n", dpro_bank);
        printf("\t===> %s", replyBuff);
        ReturnStatus(rplyPkt, DSP_Rcv_prepare_thread, EV_DSP_RCV_INTERNAL_ERR, replyBuff);
        resetPrepState(FULL_RESET);
        return PREP_ERR;
        }
    if (site != pCapt->site)  // internal consistency check
        {
        // Error: abort prepare
        sprintf(replyBuff, "INTERNAL ERROR: site mismatch between setup site number and "
                "capture struct site number   (dpro%d)\n", dpro_bank);
        printf("\t===> %s", replyBuff);
        ReturnStatus(rplyPkt, DSP_Rcv_prepare_thread, EV_DSP_RCV_INTERNAL_ERR, replyBuff);
        resetPrepState(FULL_RESET);
        return PREP_ERR;
        }

    needSetupCaptureHW = TRUE;

    /*
    ** set a pointer to this capture in the site structure, so we
    ** can later have a quick reference to a prepared capture without having to
    ** search for selected capture names on each site capture list.
    ** Since all prepared captures on the same site MUST have the same setup
    ** info, we can use any of them, so we can reassign this for every capture
    ** we process.
    */
    pPG->pgSites[site].prepped_capture = pCapt;

    // set running and datacollected flags
    pCapt->running = TRUE;
    pCapt->dataCollected = FALSE;

    // clear assorted other status tracking flags
    pCapt->histogram_complete = FALSE;
    pCapt->alt_bank           = FALSE;
    pCapt->read_size          = 0;
    pCapt->cur_total_samples  = 0;

    // add chan info to capture struct
    pCapt->captchan = pPG->pgSites[site].sitechan;

    // need to set these 4 things here for now, since pin info doesn't come before set capture yet
    pCapt->captbank   = pPG->pgSites[site].sitebank;  // use site structs settings
    pCapt->captsetrng = pPG->pgSites[site].sitesetrng; // use site structs settings
    if (pPG->numPins > 1)  // parallel capture
        {   
        pCapt->captmode = DPRO_Parallel;
        // the setup routine's "LSB" is actually MSB for our parallel capture pin order
        pCapt->bitorder = DPRO_LSB_First;  
        }
    else  // serial capture
        {
        pCapt->captmode = DPRO_Serial;
        pCapt->bitorder = (pCapt->orientation) ? DPRO_LSB_First: DPRO_MSB_First;
        }

    pCapt->address_cont = ((pCapt->captchan & DPRO_CHAN_A) ? DPRO_ADRC_A : DPRO_ADRC_B);
    pCapt->data_cont    = ((pCapt->captsetrng & DPRO_HIGH_SET_RANGE) ? DPRO_DATAC_HIGH : DPRO_DATAC_LOW);
    pCapt->mempos       = pPG->pgSites[site].sitemempos;
    pCapt->measMode     = measMode;

    /*
    ** mem_offset is used to offset into the capture mem for a second serial capture on the same bank
    ** The mempos field indicates whether we should calculate the offset for the lower or upper half
    ** of the bank.  For the lower half, the offset is zero, for the upper half, it should be the halfway point.
    ** We need to calculate a byte offset here, and so we want to calculate half the number of elements in
    ** the memory and then multiply by the size per element.
    ** MMEM.MemorySize() returns double the actual capture memory size in elements (256K instead of 128K),
    ** (or maybe it's returning half the memory size in bytes; either way it's odd),
    ** most likely because of the planned dpro_heavy.  I don't want to change that code because of
    ** back-compatibility concerns with the non-3gl code, so I just deal with it here by dividing it by
    ** two first.
    ** So the actual formula is: (pCapt->mempos) ? MMEM.MemorySize()/2/2*sizeof(LWORD) : 0
    ** but the /2/2*sizeof(LWORD) cancels out as we're just dividing by 4 then multiplying by 4, and
    ** since mempos is either just 0 or 1, we can simplify things down to the following:
    */
    LWORD mem_offset = pCapt->mempos * MMEM.MemorySize();  // div by 4, mult by 4 cancel each other out
    //printf("SetCaptureInfo: capt '%s' site %d: mempos: %d   mem_offset: 0x%lx\n   memsize: 0x%lx   memsize/4: 0x%lx\n",
    //       pCapt->name, site, pCapt->mempos, mem_offset, MMEM.MemorySize(), (MMEM.MemorySize()/4));

    // Set associated calc to busy as well
    if (SetCaptureCalcBusy(pCapt, rplyPkt) != PREP_SUCCESS)
        {
        // Error: abort prepare
        return PREP_ERR;
        }

#if defined(TMS) && !defined(TMS_SIM)
    // set up mem addr for main mem bank
    pCapt->memory_address[0] = (LWORD)evMMEMADDR(pCapt->address_cont, pCapt->data_cont, mem_offset);
    // set up mem addr for alt mem bank
    pCapt->memory_address[1] = (LWORD)evMMEMADDR((pCapt->address_cont+1), pCapt->data_cont, mem_offset);
#else  /* #if defined(TMS) && !defined(TMS_SIM) */
    // set up mem addr for main mem bank
    pCapt->memory_address[0] = (( mem_offset & 0x000FFFFFul) + 
                                (0x28000000 + (((pCapt->address_cont  * 2) + pCapt->data_cont) * 0x1000000)));
    // set up mem addr for alt mem bank
    pCapt->memory_address[1] = (( mem_offset & 0x000FFFFFul) + 
                                (0x28000000 + ((( (pCapt->address_cont + 1)  * 2) + pCapt->data_cont) * 0x1000000)));
#endif  /* #if defined(TMS) && !defined(TMS_SIM) */

#ifdef DEBUG_PREP_MSG
    printf( "\t---> Capture Info   : '%s'\n", pCapt->name );
    printf( "\t     samples        : %d\n", pCapt->samples );
    printf( "\t     wordSize       : %d\n", pCapt->wordSize );
    printf( "\t     orientation    : %d\n", pCapt->orientation );
    printf( "\t     histogram      : %d\n", pCapt->histogram );
    printf( "\t     captbank       : %d\n", pCapt->captbank );
    printf( "\t     captchan       : %d\n", pCapt->captchan );
    printf( "\t     captsetrng     : %d\n", pCapt->captsetrng );
    printf( "\t     address_cont   : %d\n", pCapt->address_cont );
    printf( "\t     data_cont      : %d\n", pCapt->data_cont );
    printf( "\t     mempos         : %d\n", pCapt->mempos );
    printf( "\t     download_lgth  : %d\n", pCapt->download_length );
    printf( "\t     alt_bank       : %d\n", pCapt->alt_bank );
    printf( "\t     captmode       : %d\n", pCapt->captmode );
    printf( "\t     bitorder       : %d\n", pCapt->bitorder );
    printf( "\t     execmode       : %d\n", pCapt->execmode );
    printf( "\t     measMode       : %d\n", pCapt->measMode );
    printf( "\t     memory_address : %08x / %08x\n", pCapt->memory_address[0], pCapt->memory_address[1] );
    if ( pCapt->measMode)
        {
        printf( "\t                    : %08x / %08x\n", pCapt->memory_address[0] | 0x4000000, pCapt->memory_address[1] | 0x4000000 );
        }
#endif

    return PREP_SUCCESS;
    }


/*-h- int SetSiteState(PtrDproPG pPG, WORD site, WORD settype, WORD &numsetsites, WORD *setsites, PtrDproPG &pChanPG, evt_TMSActionPacket &rplyPkt)
**
*/
int SetSiteState(PtrDproPG pPG, WORD site, WORD settype, WORD &numsetsites, WORD *setsites, PtrDproPG &pChanPG, evt_TMSActionPacket &rplyPkt)
    {
    const char *setstr;
    const char *chanstr;
    WORD chan;
    if (settype == DPRO_SET_A_LOW)
        {
        setstr = "DPRO_SET_A_LOW";
        chanstr = "DPRO_CHAN_A";
        chan = DPRO_CHAN_A;
        }
    else if (settype == DPRO_SET_A_HIGH)
        {
        setstr = "DPRO_SET_A_HIGH";
        chanstr = "DPRO_CHAN_A";
        chan = DPRO_CHAN_A;
        }
    else if (settype == DPRO_SET_B_LOW)
        {
        setstr = "DPRO_SET_B_LOW";
        chanstr = "DPRO_CHAN_B";
        chan = DPRO_CHAN_B;
        }
    else if (settype == DPRO_SET_B_HIGH)
        {
        setstr = "DPRO_SET_B_HIGH";
        chanstr = "DPRO_CHAN_B";
        chan = DPRO_CHAN_B;
        }
    else
        {
        char replyBuff[256];
        // Error: abort prepare
        sprintf(replyBuff, "INTERNAL ERROR: invalid setttype: %d   (dpro%d)\n", settype, dpro_bank);
        printf("\t===> %s", replyBuff);
        ReturnStatus(rplyPkt, DSP_Rcv_prepare_thread, EV_DSP_RCV_INTERNAL_ERR, replyBuff);
        resetPrepState(FULL_RESET);
        return PREP_ERR;
        }

    DBG_PREP(printf("\tSetSiteState:\n"));
    DBG_PREP(printf("\t\tpPG: '%s'   site: %d   chan: '%s'  set: '%s'\n", pPG->name, site, chanstr, setstr));
    DBG_PREP(printf("\t\tnumsetsites: %d   [%d, %d]", numsetsites, setsites[0], setsites[1]));

    WORD fullset = (pPG->numPins == 1) ? 2 : 1;  // serial captures allow 2 sites per set range
    DBG_PREP(printf("      sites per set = %d\n", fullset));

    // if chan is unallocated or is already allocated to this pg, try that first
    if (!(cur_state.allocated_chans & chan) || (pPG == pChanPG))
        {
        if (numsetsites < fullset)
            {
            // add this site to set 
            setsites[numsetsites++] = site;
            if (numsetsites == 2)  // if this is the second serial capture on this set
                pPG->pgSites[site].sitemempos = DPRO_UPPER_HALF_CMEM;  // use upper half of cap mem
            else
                pPG->pgSites[site].sitemempos = DPRO_LOWER_HALF_CMEM;  // use start of capture mem
            // mark this channel as allocated to this pg
            cur_state.allocated_chans |= chan;
            pChanPG = pPG;
            // mark channel in pg struct also
            pPG->pg_chans |= chan;  // OR it in here, since pg can use both chans
            // mark pg as using this set
            pPG->pg_sets |= settype; // OR it in here, since pg can use multiple sets
            // mark channel in site struct
            pPG->pgSites[site].sitechan |= chan;  // each site uses a single set on a chan unless using DVM/Mux mode
            DBG_PREP(printf("\t\tchan allocated for site %d = %s  settype %s", site, chanstr, setstr));
            DBG_PREP(printf("  numsetsites: %d [%d, %d]\n", numsetsites, setsites[0], setsites[1]));
            return PREP_SUCCESS;
            }
        else  // The low set on this channel is already allocated, so try other channel
            {
            DBG_PREP(printf("\t---> chan already allocated (numsites = %d)  site %d  chan %s  settype %s\n",
                            numsetsites, site, chanstr, setstr));
            return PREP_UNSUCC;
            }
        }
    else  // The channel is allocated to another pin group
        {
        DBG_PREP(printf("\t---> Chan allocated to another pin group: '%s' (ptr %#08x)\n",
                        (pChanPG) ? pChanPG->name : "", pChanPG));
        return PREP_UNSUCC;
        }
    }


/*-h- boolean AllocateChanSetToSite(PtrDproPG pPG, WORD site, ev_DPRO_MeasureMode measMode, evt_TMSActionPacket &rplyPkt)
**
*/
int AllocateChanSetToSite(PtrDproPG pPG, WORD site, ev_DPRO_MeasureMode measMode, evt_TMSActionPacket &rplyPkt)
    {
    switch (pPG->pgSites[site].sitesetrng)  // is this site in the upper or lower pin range?
        {
        case (DPRO_LOW_SET_RANGE):  // this site's pins are in 0-63 range
            {
            // first try Chan A
            DBG_PREP( if ( measMode != DPRO_DVM_Mux )
                      printf("\t\t--> Trying to allocate DPRO_SET_A_LOW for site %d\n", site));
            int setsite_status = SetSiteState(pPG, site, DPRO_SET_A_LOW, 
                                              cur_state.numLowASites, cur_state.LowASites, cur_state.pChanAPG, rplyPkt);
            if (setsite_status == PREP_SUCCESS)
                {
                if ( measMode != DPRO_DVM_Mux ) // not done yet
                    return PREP_SUCCESS;
                }
            else if (setsite_status == PREP_ERR)
                {
                // Error: abort prepare
                return setsite_status;  // some error condition; bail out
                }

            // unsuccessful on A, now try B
            DBG_PREP( if ( measMode != DPRO_DVM_Mux )
                      printf("===>  unable to allocate on channel A, trying channel B\n"));
            setsite_status = SetSiteState(pPG, site, DPRO_SET_B_LOW, 
                                          cur_state.numLowBSites, cur_state.LowBSites, cur_state.pChanBPG, rplyPkt);
            if (setsite_status == PREP_SUCCESS)
                {
                return PREP_SUCCESS;
                }
            else if (setsite_status == PREP_ERR)
                {
                // Error: abort prepare
                return setsite_status;  // some error condition; bail out
                }
                                
            printf("===> ERROR: Unable to allocate a channel set for pin group '%s'  site %d\n", pPG->name, site);
            return PREP_UNSUCC;
            }
        case (DPRO_HIGH_SET_RANGE):  // this site's pins are in 64-127 range
            {
            // first try Chan A
            DBG_PREP(printf("\t\t-->Trying to allocate DPRO_SET_A_HIGH for site %d\n", site));
            int setsite_status = SetSiteState(pPG, site, DPRO_SET_A_HIGH, 
                                              cur_state.numHighASites, cur_state.HighASites, cur_state.pChanAPG, rplyPkt);
            if (setsite_status == PREP_SUCCESS)
                {
                if ( measMode != DPRO_DVM_Mux ) // not done yet
                    return PREP_SUCCESS;
                }
            else if (setsite_status == PREP_ERR)
                {
                // Error: abort prepare
                return setsite_status;  // some error condition; bail out
                }

            // unsuccessful on A, now try B
            DBG_PREP( if ( measMode != DPRO_DVM_Mux )
                      printf("===>  unable to allocate on channel A, trying channel B\n"));
            setsite_status = SetSiteState(pPG, site, DPRO_SET_B_HIGH, 
                                          cur_state.numHighBSites, cur_state.HighBSites, cur_state.pChanBPG, rplyPkt);
            if (setsite_status == PREP_SUCCESS)
                {
                return PREP_SUCCESS;
                }
            else if (setsite_status == PREP_ERR)
                {
                // Error: abort prepare
                return setsite_status;  // some error condition; bail out
                }
                                
            printf("===> ERROR: Unable to allocate a channel set for pin group '%s'  site %d\n",
                   pPG->name, site);
            return PREP_UNSUCC;
            }
        default:  // we shouldn't ever get here
            {
            char replyBuff[256];
            // Error: abort prepare
            sprintf(replyBuff, "INTERNAL ERROR: Invalid site set range: %d   (dpro%d)\n",
                    pPG->pgSites[site].sitesetrng, dpro_bank);
            printf("\t===> %s", replyBuff);
            ReturnStatus(rplyPkt, DSP_Rcv_prepare_thread, EV_DSP_RCV_INTERNAL_ERR, replyBuff);
            resetPrepState(FULL_RESET);
            return PREP_ERR;
            }
        }
    }


/*-h- int SetCaptureCalcBusy(PtrCaptObj pCapt, evt_TMSActionPacket &rplyPkt)
**
*/
int SetCaptureCalcBusy(PtrCaptObj pCapt, evt_TMSActionPacket &rplyPkt)
    {
    char replyBuff[256];

    if ((pCapt->calcName != (char *)NULL) && (*pCapt->calcName != '\0'))
        {
        DBG_PREP(printf("Capture '%s', calc_name = '%s'\n",
                        pCapt->name, pCapt->calcName));
        PtrCalcObj pCalc = GetDproCalcByName(pCapt->calcName);
        if (pCalc !=  NULL)
            {
            pCalc->inProgress = TRUE;
            pCalc->complete = FALSE;
            }
        else
            {
            // Error: abort prepare
            sprintf(replyBuff, "ERROR: invalid calc name '%s' in capture '%s'   (dpro%d)\n",
                    pCapt->calcName, pCapt->name, dpro_bank);
            printf("\t===> %s", replyBuff);
            ReturnStatus(rplyPkt, DSP_Rcv_prepare_thread, EV_DSP_RCV_BAD_CALC, replyBuff);
            resetPrepState(FULL_RESET);
            return PREP_ERR;
            }
        }
    else if (pCapt->pCalc != (PtrCalcObj)NULL)
        {
        DBG_PREP(printf("Capture '%s', calc_name = '%s'\n",
                        pCapt->name, pCapt->pCalc->name));
        pCapt->pCalc->inProgress = TRUE;
        pCapt->pCalc->complete = FALSE;
        }
    else
        {
        DBG_PREP(printf("Capture '%s' has NO calc\n", pCapt->name));
        }

    return PREP_SUCCESS;
    }


/*-h- VOID clearCPM(VOID)
**
*/
VOID clearCPM(VOID)
    {
    LWORD end = CPMEXT.MemorySize();
    //printf("clearCPM: mem size = %ld\n", CPMEXT.MemorySize());
    for (LWORD addr = 1; addr <= end; addr++)
        {
        WriteCPM(addr, NoAction, 0);
        }
    }


/*-h- CPM_KEY *addCPMKey(LWORD newkey, DspRcvLocType keytype, PtrCaptObj pCapt, evt_TMSActionPacket &rplyPkt)
**
*/
CPM_KEY *addCPMKey(LWORD newkey, DspRcvLocType keytype, PtrCaptObj pCapt, evt_TMSActionPacket &rplyPkt)
    {
    CPM_KEY *pKey;
    CAPTURE_SITE *pCap;
    char replyBuff[256];

    pKey = findCPMKey(newkey, cur_state.PreparedKeys.KeyHead);

    if (pKey == (CPM_KEY *)NULL)  // key not found - allocate a CPM_KEY
        {
        pKey = (CPM_KEY *)malloc(sizeof(CPM_KEY));
        if (pKey == (CPM_KEY *)NULL)
            {
            // Error: abort prepare
            sprintf(replyBuff, "INTERNAL ERROR: unable to allocate memory for a CPM_KEY   (dpro%d)\n", dpro_bank);
            printf("\t===> %s", replyBuff);
            ReturnStatus(rplyPkt, DSP_Rcv_prepare_thread, EV_DSP_RCV_BAD_MEMORY, replyBuff);
            resetPrepState(FULL_RESET);
            return (CPM_KEY *)NULL;
            }

        pCap = (CAPTURE_SITE *)malloc(sizeof(CAPTURE_SITE));
        if (pCap == (CAPTURE_SITE *)NULL)
            {
            // Error: abort prepare
            sprintf(replyBuff, "INTERNAL ERROR: unable to allocate memory for a CAPTURE_SITE   (dpro%d)\n", dpro_bank);
            printf("\t===> %s", replyBuff);
            ReturnStatus(rplyPkt, DSP_Rcv_prepare_thread, EV_DSP_RCV_BAD_MEMORY, replyBuff);
            free (pKey);  // free the pKey we just allocated above
            resetPrepState(FULL_RESET);
            return (CPM_KEY *)NULL;
            }

        pCap->pCapture = pCapt;
        pCap->pNextCapSite = (CAPTURE_SITE *)NULL;

        pKey->Key = newkey;
        pKey->KeyType = keytype;
        pKey->numCapSites = 1;
        pKey->CapSiteHead = pCap;
        pKey->pNextCapKey = (CPM_KEY *)NULL;

        if (cur_state.PreparedKeys.KeyHead == (CPM_KEY *)NULL)
            {
            // KeyHead was empty, add new key to beginning
            cur_state.PreparedKeys.numKeys = 1;
            cur_state.PreparedKeys.KeyHead = pKey;
            }
        else
            {
            // Find end of key list and add new key there
            CPM_KEY *ptmp = cur_state.PreparedKeys.KeyHead;
            while (ptmp->pNextCapKey != (CPM_KEY *)NULL)
                {
                ptmp = ptmp->pNextCapKey;
                }
            ptmp->pNextCapKey = pKey;

            cur_state.PreparedKeys.numKeys++;
            }

        return (pKey);
        }
    else  // found key, now need to add capture to list
        {
        // first check to make sure capture site is not already on list
        pCap = findCaptureSite(pCapt, pKey->CapSiteHead);

        if (pCap == (CAPTURE_SITE *)NULL)  // not found, we must add the cap site
            {
            pCap = (CAPTURE_SITE *)malloc(sizeof(CAPTURE_SITE));
            if (pCap == (CAPTURE_SITE *)NULL)
                {
                // Error: abort prepare
                sprintf(replyBuff, "INTERNAL ERROR: unable to allocate memory for a CAPTURE_SITE   (dpro%d)\n",
                        dpro_bank);
                printf("\t===> %s", replyBuff);
                ReturnStatus(rplyPkt, DSP_Rcv_prepare_thread, EV_DSP_RCV_BAD_MEMORY, replyBuff);
                resetPrepState(FULL_RESET);
                return (CPM_KEY *)NULL;
                }

            pCap->pCapture = pCapt;
            pCap->pNextCapSite = (CAPTURE_SITE *)NULL;

            if (pKey->CapSiteHead == (CAPTURE_SITE *)NULL)
                {
                // CapSiteHead was empty, add new cap site to beginning
                pKey->numCapSites = 1;
                pKey->CapSiteHead = pCap;
                }
            else
                {
                // Find end of cap list and add new cap there
                CAPTURE_SITE *ptmp = pKey->CapSiteHead;
                while (ptmp->pNextCapSite != (CAPTURE_SITE *)NULL)
                    {
                    ptmp = ptmp->pNextCapSite;
                    }
                ptmp->pNextCapSite = pCap;

                pKey->numCapSites++;
                }

            return (pKey);
            }
        else  // capture site already on list
            {
            // in this case there's nothing to do but return the cpm_key ptr
            return (pKey);  
            }
        }
    }


/*-h- void removeCPMKeyList(void)
**
*/
void removeCPMKeyList(void)
    {
    CPM_KEY *pCPMKey = cur_state.PreparedKeys.KeyHead;

    while (pCPMKey != (CPM_KEY *)NULL)
        {
        CAPTURE_SITE *pCap = pCPMKey->CapSiteHead;
        CPM_KEY *ptmpCPMKey = pCPMKey;

        while (pCap != (CAPTURE_SITE *)NULL)
            {
            CAPTURE_SITE *ptmp = pCap;

            pCap->pCapture->running = FALSE;

            pCap = pCap->pNextCapSite;
            free(ptmp);
            }
        
        pCPMKey = pCPMKey->pNextCapKey;
        free(ptmpCPMKey);
        }
    
    cur_state.PreparedKeys.numKeys = 0;
    cur_state.PreparedKeys.KeyHead = (CPM_KEY *)NULL;
    }


/*-h- CPM_KEY *findCPMKey(LWORD tgtKey, CPM_KEY *keylist)
**
*/
CPM_KEY *findCPMKey(LWORD tgtKey, CPM_KEY *keylist)
    {
    CPM_KEY *pCPMKey = keylist;

    while ((pCPMKey != (CPM_KEY *)NULL) && (pCPMKey->Key != tgtKey))
        {
        pCPMKey = pCPMKey->pNextCapKey;
        }

    return pCPMKey;
    }


/*-h- CAPTURE_SITE *findCaptureSite(PtrCaptObj tgtCapt, CAPTURE_SITE *caplist)
**
*/
CAPTURE_SITE *findCaptureSite(PtrCaptObj tgtCapt, CAPTURE_SITE *caplist)
    {
    CAPTURE_SITE *pCap = caplist;

    while ((pCap != (CAPTURE_SITE *)NULL) && (pCap->pCapture != tgtCapt))
        {
        pCap = pCap->pNextCapSite;
        }

    return pCap;
    }


/*-h- void dumpCPMKeyList(void)
**
*/
void dumpCPMKeyList(void)
    {
    CPM_KEY *pCPMKey = cur_state.PreparedKeys.KeyHead;
    int i = 1;
    boolean keysfound = FALSE;

    printf("---> List of all prepared keys and captures (%d total keys):\n",  cur_state.PreparedKeys.numKeys);
    while (pCPMKey != (CPM_KEY *)NULL)
        {
        int j = 1;
        printf("\t\tKey %d: %ld (type %d)  (%d captures on this key)\n", i++, pCPMKey->Key,
               (int)pCPMKey->KeyType ,pCPMKey->numCapSites);
        keysfound = TRUE;
        CAPTURE_SITE *pCap = pCPMKey->CapSiteHead;
        while (pCap != (CAPTURE_SITE *)NULL)
            {
            printf("\t\t\tCapture %d: %s  Site: %d\n",  j++, pCap->pCapture->name, pCap->pCapture->site);
            pCap = pCap->pNextCapSite;
            }
        pCPMKey = pCPMKey->pNextCapKey;
        }
    if (!keysfound)
        {
        printf(" ==> No CPM keys found!\n");
        }
    }


/*-h- void resetCurState(void)
**
*/
void resetCurState(void)
    {
    // clear out list of CPM keys and their associated captures
    DBG_PREP(printf("---> clearing CPMKEY list\n"));
    removeCPMKeyList();

    cur_state.PrepareDone = FALSE;   
    cur_state.NeedRePrepare = FALSE; 
    cur_state.pChanAPG = (PtrDproPG)NULL;
    cur_state.pChanBPG = (PtrDproPG)NULL;
    cur_state.allocated_chans = DPRO_UNALLOCATED_CHAN;
    cur_state.numLowASites = 0;
    cur_state.numHighASites = 0;
    cur_state.numLowBSites = 0;
    cur_state.numHighBSites = 0;
    for (int i=0; i<2; i++)
        {
        cur_state.LowASites[i] = 0xFFFF;
        cur_state.HighASites[i] = 0xFFFF;
        cur_state.LowBSites[i] = 0xFFFF;
        cur_state.HighBSites[i] = 0xFFFF;
        }
    }


/*-h- void resetSelections(void)
**
** clears out any currently selected captures
*/
void resetSelections(void)
    {
    if (cur_state.PrepareCapList != (ThreadPinGroupCapt *)NULL)
        {
        ReleaseMem((void **)(&cur_state.PrepareCapList));
        }
    }


/*-h- void resetPrepState(boolean full_reset)
**
*/
void resetPrepState(boolean full_reset)
    {
    resetCurState();
    needSetupCaptureHW = FALSE;

    // quickly zero out used CPM
    DBG_PREP(printf("---> clearing CPM (%s)\n", (full_reset) ? "all" : "quick"));

    resetCPM(full_reset);
    }


/*-h- void resetCPM(boolean full_reset)
**
** We need to clear out the CPM before every prepare, but it's too slow
** to always zero out all locations, so we now track which CPM is used
** and only clear those locations when we are preparing.  But in the
** case of an error, we will still do a full reset, since we're faulting
** it won't be time-sensitive, and this helps keeps us more sane in the
** face of that error by clearing the entire memory, just in case.
*/
void resetCPM(boolean full_reset)
    {
    int Used_CPMLoc;

    if (full_reset)
        {
        // clear out every CPM location
        clearCPM();
        }
    else  // FAST_RESET
        {
        // clear out only those locations we used
        for (Used_CPMLoc=0; Used_CPMLoc < Total_CPMLocs_in_use; Used_CPMLoc++)
            {
            WriteCPM(CPMLocs_in_use[Used_CPMLoc], NoAction, 0);
            }
        }
    
    Total_CPMLocs_in_use = 0;  // reset this to 0 for both cases
    }



/*-h- int newAppendSetupCacheEntry(evRegCache &Cache, int SetupStrInst, PtrCaptObj pCapt,
**                  LWORD *pChans, int numChans, evt_TMSActionPacket &rplyPkt)
**
*/
int newAppendSetupCacheEntry(evRegCache &Cache, int SetupStrInst,
                             PtrCaptObj pCapt, LWORD *pChans, int numChans, evt_TMSActionPacket &rplyPkt)
    {
    char replyBuff[256];
    //printf("newAppendSetupCacheEntry() called\n");
    //printf(" entry SetupStrInst = %d\n", SetupStrInst);
    // Rule for pingpong mode (Instances 0-15 program A0-A1/B0-B1 banks)
    if( SetupStrInst < 32 )
        {
        int Inst = SetupStrInst + ( SetupStrInst < 8 ? 32 : 40 );
        //printf("recursive Inst = %d\n", Inst);
        if ((newAppendSetupCacheEntry(Cache, Inst, pCapt, pChans, numChans, rplyPkt) == PREP_SUCCESS) &&
            (newAppendSetupCacheEntry(Cache, Inst + 8, pCapt, pChans, numChans, rplyPkt) == PREP_SUCCESS))
            {
            return PREP_SUCCESS;
            }

        return PREP_ERR;
        }
    ev_DPRO_CaptureMode   SetupCapMode  = (pCapt->measMode != DPRO_DVM_Mux) ? pCapt->captmode : DPRO_Parallel;
    ev_DPRO_CollectMode   SetupColMode  = pCapt->bitorder;
    ev_DPRO_CaptureSpeed  SetupCapSpeed = pCapt->execmode;
    ev_DPRO_MeasureMode   measMode      = pCapt->measMode;
    int   SetupWordSize = pCapt->wordSize;

    int   bank = ( SetupStrInst - 32 ) / 4;
    
    DBG_PREP(printf("\t\tSetupStrInst  = %#06x  SetupCapMode  = %s   SetupColMode = %sSB First\n"
                    "\t\tSetupCapSpeed = %s   SetupWordSize = %d\n"  
                    "\t\t     numChans = %5d   pChans[0] = %d  pChans[1] = %d\n"
                    "\t\t         bank = %5d     DXPT.Instances() = %d\n",
                    SetupStrInst, 
                    (SetupCapMode == DPRO_Serial) ? "  Serial" : (SetupCapMode == DPRO_Parallel) ? "Parallel" : " UNKNOWN", 
                    (SetupColMode == DPRO_LSB_First) ? "L" : "M", (SetupCapSpeed == DPRO_VX250) ? "VX250" : "VX125", 
                    SetupWordSize, numChans, pChans[0], (numChans > 1) ? pChans[1] : (LWORD)(-1), bank, DXPT.Instances()) );


    //for (int i = 0; i < numChans; i++)
    //    {
    //    printf("pChans[%d] = %ld\n", i, pChans[i]);
    //    }

    // Add cache entries for the setup
    switch (SetupCapMode)
        {
        case DPRO_Serial:
            {
            // don't panic. In DPRO_DVM_Mux mode, serial captures are actually
            // 2 bit parallel captures. So we fall through the serial setup and 
            // right into the parallel stuff

            // NOTE: save data is 2 bits per memory word. Need to take bits from 
            // wordSize memory words to create 2 data samples
            // Vague enough for here. Look at interrupt handler to see the way
            // data gets extracted. (It will have comments too.)

            DBG_PREP( printf("\tWorking on DPRO_Serial setup\n" ) );

            if (SetupWordSize < 2 || SetupWordSize > 18)
                {
                sprintf(replyBuff, "ERROR: serial mode only supports 2-18 bits.(SetupWordSize == %ld)\n",
                        SetupWordSize);
                printf("\t===> %s", replyBuff);
                ReturnStatus(rplyPkt, DSP_Rcv_prepare_thread, EV_DSP_RCV_INTERNAL_ERR, replyBuff);
                resetPrepState(FULL_RESET);
                return PREP_ERR;
                }
         
            // Set the bank
            Cache.Append( CBANKSEL, 0, bank );

            Cache.Append( DMODESEL2, 0,
                          DMODESEL2_MODESEL_Set( DMODESEL2_MODESEL_SER_DSP ) |// Set Serial DSP Mode
                          DMODESEL2_NSITES_Set( DMODESEL2_NSITES_FOUR ) );

            Cache.Append( DCAPWIDTH, 0,
                          DCAPWIDTH_WIDTH_Set( DCAPWIDTH_WIDTH_SER1B ) );     // Set the capture width accordingly

            // Fill out the crosspoint
            for ( int iter2 = 0; iter2 < DXPT.Instances() / 4; iter2++)
                {
                Cache.Append(DXPT, (SetupStrInst & 0x3) * 4 + iter2,// Set the crosspoints based on pins
                             pChans[0] & 0x3F );                    // Bring this channel into the right range
                DBG_PREP(printf("  +++ Append(DXPT, ((%d & 0x3) * 4 + %d) = %3d, (%3d & 0x3F) = %d)\n",
                                (int)SetupStrInst, iter2, ((SetupStrInst & 0x3) * 4 + iter2),
                                pChans[0], (pChans[0] & 0x3F)));
                }

            // Fill out the data controller
            Cache.Append( APACNT, 0,
                          APACNT_PACNT_Set( SetupWordSize-1 ) |               // Set the Pack Counter to 0
                          APACNT_PACNTMSK_Set( APACNT_PACNTMSK_SER1 ) |       // Set the mask to serial
                          APACNT_PACNTUPDN_Set( !SetupColMode ) );            // Set it to increase

            Cache.Append( ARACNT, 0,
                          ARACNT_ADDR_Set( 0 ) |                              // Set the beginning address to 0
                          ARACNT_DEPTH_Set( ARACNT_DEPTH_PING_PONG ) );       // Set the depth expansion to start with block 0
            Cache.Append( ARACNTMSK, 0,
                          ARACNTMSK_ADDR_Set( 0x0FFFF ) );                    // Wrap at 64k

            break;
            }

            // intentional fall through for measMode = DPRO_DVM_Mux (see above comment)

        case DPRO_Parallel:
            {
            DBG_PREP( printf("\tWorking on DPRO_Parallel setup\n" ) );

            if ((SetupStrInst & 0x3) >= 1)
                {
                sprintf(replyBuff, "ERROR: instance out of range for bit size\n");
                printf("\t===> %s", replyBuff);
                ReturnStatus(rplyPkt, DSP_Rcv_prepare_thread, EV_DSP_RCV_INTERNAL_ERR, replyBuff);
                resetPrepState(FULL_RESET);
                return PREP_ERR;
                }

            // Set the bank
            Cache.Append( CBANKSEL, 0, bank );
            Cache.Append( DMODESEL2, 0,
                          DMODESEL2_MODESEL_Set( DMODESEL2_MODESEL_PARA_DSP ) |// Set Parallel DSP Mode
                          DMODESEL2_NSITES_Set( DMODESEL2_NSITES_ONE ) );     // Set it to use one site
            // Set the capture width accordingly
            // for DVM / Mux mode, the width gets doubled
            Cache.Append( DCAPWIDTH, 0,
                          DCAPWIDTH_WIDTH_Set( DCAPWIDTH_WIDTH_PAR ) );       

            // Fill out the crosspoint
            int pinIdx;
            int chanIdx;
            for ( pinIdx = 0; pinIdx < numChans; pinIdx++)
                {
                // Set the crosspoints based on pins
                // Bring this channel into the right range
                chanIdx = ( SetupColMode == DPRO_LSB_First ) ? ( numChans - 1 - pinIdx ) : pinIdx;
                Cache.Append( DXPT, pinIdx, pChans[chanIdx] & 0x3F );              
                DBG_PREP(printf("  +++ Append(DXPT, %3d, (%3d & 0x3F) = %3d)",
                                pinIdx, pChans[chanIdx], (pChans[chanIdx] & 0x3F)));
                if ( measMode == DPRO_DVM_Mux )
                    {
                    Cache.Append( DXPT, pinIdx + numChans, ( pChans[chanIdx] + 1 ) & 0x3F );              
                    DBG_PREP(printf("    +++ Append(DXPT, %3d, (%3d & 0x3F) = %3d)",
                                    pinIdx + numChans, (pChans[chanIdx] + 1), ((pChans[chanIdx] + 1) & 0x3F)));
                    }
                DBG_PREP(printf("\n"));
                }

            // Fill out the data controller
            Cache.Append( APACNT, 0,
                          APACNT_PACNT_Set( 0 ) |                             // Set the Pack Counter to 0
                          APACNT_PACNTMSK_Set( APACNT_PACNTMSK_PAR ) |        // Set the mask to parallel
                          APACNT_PACNTUPDN_Set( 0 ) );                        // Set it to increase
            Cache.Append( ARACNT, 0,
                          ARACNT_ADDR_Set( 0 ) |                              // Set the beginning address to 0
                          ARACNT_DEPTH_Set( ARACNT_DEPTH_PING_PONG ) );       // Set the depth expansion to start with block 0
            Cache.Append( ARACNTMSK, 0,
                          ARACNTMSK_ADDR_Set( 0x3FFFF ) );                    // Wrap at 256k

            break;
            }
        default:
            sprintf(replyBuff, "ERROR: Unknown setup mode\n");
            printf("\t===> %s", replyBuff);
            ReturnStatus(rplyPkt, DSP_Rcv_prepare_thread, EV_DSP_RCV_INTERNAL_ERR, replyBuff);
            resetPrepState(FULL_RESET);
            return PREP_ERR;
        }

    return PREP_SUCCESS;
    }


