/****************************************************************************
  
   Created:   Dinesh Kumar
   
   Module:    FX1_EVe_MemBist.cxx

   Description:

   History:
    
******************************************************************************/
#include <etic/EVe_MemBist.hxx>

#include <tpa.h>
#include <pattern_load.h>
#include <etic/EVe_Utilities.hxx>
#include "UTLErrorHandler.hxx"


#define MAX_SOC 0xfffffff
#define BIST_DONE_MASK 0x1
#define BIST_FAIL_MASK 0x2
#define ABORT_INFO_MASK 0x4
#define TEST_COUNT_MASK 0xffffffff

//################################################################

#include <tpa_context.h>
#include <tpa.h>
#include <rtts_stubs.h>
#include <StoredState.hxx>

double ev_GetTime ();
static int NumTimesThru = 0;
//VX4
static unsigned32 CachePMDG = 0;
static unsigned32 CacheCPASOC = 0;
static unsigned32 CacheCPATM1 = 0;
static unsigned32 CacheTSSOF = 0;
static unsigned32 CacheTSSMODE = 0;
static unsigned32 CacheSEGEN = 0;
static unsigned32 CacheSQST = 0;
static unsigned32 CacheSQSTOP = 0;
static VIntArray CacheFAFMTMD (-1,8,8); //Per pin
//VX250/VX500
static unsigned32 CacheFATGMD = 0;
static unsigned32 CacheIGSTART = 0;
static unsigned32 CacheTSTMD = 0;
static unsigned32 CacheTSTFOM = 0;
static VIntArray CacheFAMODE (-1,8,8); //Per pin

static int32 evM_CreatedLogFailSeqT = 0;

boolean evM_SyncToTC(volatile int &WPtr, volatile int &RPtr, volatile boolean &Abort, int NumDataWords)
{
        //If Abort = FALSE, we need to check that we are not EVe_BufferSize ahead of TC
	while ( (Abort == FALSE) && ((WPtr + NumDataWords) > (RPtr + EVe_BufferSize)) ) {
		if (ev_tpa_pause_flag) { /* Hard reset was hit */
			return TRUE;
		}
	}
	return FALSE;
}

static int evM_BuildDebugMsg(int32 * volatile buff, volatile int &WPtr, volatile int &RPtr, volatile boolean &Abort, int32 site, 
           boolean MbistDone, boolean MbistFail, unsigned32 numslogs, unsigned32 tstcntA,  unsigned32 /*tstcntB*/) {

       VIntArray DbMsg(0,1,1);   
       int  num_debug_words = 1;           

       //Set first word
       unsigned32 word = 0;
       if ( MbistDone ) word |= BIST_DONE_MASK;
       if ( MbistFail ) word |= BIST_FAIL_MASK;
       if ( Abort ) word |= ABORT_INFO_MASK;
       DbMsg[num_debug_words++] = word;

       //Set second word
       DbMsg[num_debug_words++] = tstcntA & TEST_COUNT_MASK;
       
       //Set third word
       DbMsg[num_debug_words++] = numslogs & TEST_COUNT_MASK;

       //Go back and Set the marker word
       evM_SiteRecord DbRec(evM_DebugMarker);
       DbRec.Set(1, num_debug_words-1, site);
       DbMsg[0] = DbRec.Word;

       boolean returnval = evM_SyncToTC(WPtr, RPtr, Abort, num_debug_words);
       for (word = 0 ; word < num_debug_words ; word++) 
         buff[(WPtr+word) & (EVe_BufferSize - 1)] = DbMsg[word];
       WPtr += num_debug_words; //Update buff first, and then increment WritePtr.

       return  num_debug_words;     
}

static int evM_AccumFailsFromLog (int32 FChan, evM_SlogInfo &SlogRecs, VIntArray &Dmsg, boolean x2mode, boolean MSBfirst)
{
  if ((FChan < 0) || (FChan > PINS_PER_TPA))
    return -1;
  if (&Dmsg == NULL || &SlogRecs == NULL)
    return -1;

  VIntArray LocalData(0,8,8);  //Local Version has zeroes for Default Value.
  int32 MaxRecs = SlogRecs.GetNumEntries(); 
  int32 logpointer = 0;
  int32 NumWords = (MaxRecs + 31) >> 5; 

  //Check that FChan had Fails
  if (evReg.Read (PFCNT, FChan) <= 0) 
    return -1; 

  //Prepare some Variables
  int32 MLRecNum = 0;

  if (x2mode) {
    

    //In X2 mode BFCNT returns half the Number of Fails
    unsigned32 BdFailCnt = evReg.Read (BFCNT, FChan) << 1; 

    //Write the Log pointer and pull the first fail
    int32 PreviousCycleCount = -1;
    unsigned32 FCycle, FPhase;
    FCycle = FPhase = 0; 
    //The approach here, is to walk through the SlogRecs and combing through for fails in the Logs
    //That match.  While loop keeps FCycles from the log in sync with the  MLRec->Cycle.
    for (MLRecNum = 0 ; (MLRecNum < MaxRecs) && (logpointer<BdFailCnt); MLRecNum++) {
      const evM_SlogRec *MLRec = SlogRecs[MLRecNum];
      //In x2mode, only two possible phases (0 and 1).  
      while (   (((FCycle<<1) | (FPhase & 1)) < (((MLRec->Cycle)<<1) | ((MLRec->Phase) & 1))) 
              && (logpointer<BdFailCnt)) { //catch Log counts up to MLRec->Cycle
        evReg.Write(LGPTR, 0, logpointer++); 
        FCycle = evReg.Read(FCNTLD, FChan);
        if (FCycle == PreviousCycleCount)  FPhase++;
        else {
          FPhase = 0;
          PreviousCycleCount = FCycle;
        }
      }
      //If details of this fail in the log match with this MLRec, Cross reference it with 
      //FAILSD8 to make sure fail belongs to this board.
      if ((FCycle == MLRec->Cycle) && (FPhase == MLRec->Phase)) {
        unsigned32  DataWord = evReg.Read(FAILSD8, FChan) & (0x0F << ((FChan & 0x7) << 2));
        if (DataWord) { 
          if (MSBfirst) {
            int32 word = (NumWords-1) - ((MLRec->Bitpos)>>5);
            LocalData[word] |= (0x00000001 << ((MLRec->Bitpos) & 0x3F)); 
          } else {
            int32 word = ((MLRec->Bitpos)>>5);
            LocalData[word] |= (0x80000000 >> ((MLRec->Bitpos) & 0x3F)); 
          }
        } //If fail is on this board
      } //If This fail matches with MLRec
    } //for each MLRec

  } else { //NOT in X2 mode

    unsigned32 BdFailCnt = evReg.Read (BFCNT, FChan); 

    int32 Fphase = 0; int32 PreviousCycleCount =-1;
    evReg.Write(LGPTR, 0, logpointer); 
    unsigned32 FCycle = evReg.Read(FCNTLD, FChan);

    for (MLRecNum = 0 ; (MLRecNum < MaxRecs) && (logpointer<BdFailCnt); MLRecNum++) {
      const evM_SlogRec *MLRec = SlogRecs[MLRecNum];
      while ((FCycle < MLRec->Cycle) && (logpointer<BdFailCnt))  {
        evReg.Write(LGPTR, 0, ++logpointer); 
        FCycle = evReg.Read(FCNTLD, FChan);
      }
      if (FCycle == MLRec->Cycle) {
        unsigned32  DataWord = evReg.Read(FAILSD8, FChan) & (0x0F << ((FChan & 0x7) << 2));
        if (DataWord) { 
          if (MSBfirst) {
            int32 word = (NumWords-1) - ((MLRec->Bitpos)>>5);
            LocalData[word] |= (0x00000001 << ((MLRec->Bitpos) & 0x3F)); 
          } else {
            int32 word = ((MLRec->Bitpos)>>5);
            LocalData[word] |= (0x80000000 >> ((MLRec->Bitpos) & 0x3F)); 
          }
        } //If fail is on this board
      } //If This fail matches with MLRec
    } //for each MLRec
  }  //else NOT X2 mode

  //Copy NumWords of data from LocalData into Dmsg.  Return Dmsg, and NumWords
  int32 StartWord = Dmsg.GetSize();
  for (int word = 0; word < NumWords; word++) {
    TR_DEBUG2 (TR_APG_SELECT, BIT_30, 0, "  TPA Adding Data Word %3.3d: 0x%8.8x", 
      word, LocalData[word]);
    Dmsg[word+StartWord] = LocalData[word];
  }
  return NumWords;
}

static int evM_LearnSlogs(int32 FailInjChan, boolean x2mode, evM_SlogInfo &SlogRecs) 
{
  if ((FailInjChan < 0) || (FailInjChan > PINS_PER_TPA))
    return -1;
  if (&SlogRecs == NULL)
    return -1;
  SlogRecs.Zap();  //Return SlogRecs to construction state

  int32 BitsCollected = 0;
  unsigned32 PrevCycleCount = 0xffffffff;
  int32 MaxLogSize = EV_MAX_LOG_SIZE; 

  if (evReg.Read (PFCNT, FailInjChan) <= 0) {
    TR_DEBUG1 (TR_APG_SELECT, BIT_3 , 0, "ev_execute_mbist tpa - No Fails found on MemLog channel (%d) after\n"
              "first pattern execution\n", FailInjChan);
    return -1; 
  }

  if (x2mode) {
    //In X2 mode BFCNT returns half the Number of fails 
    unsigned32 BdFailCnt = evReg.Read (BFCNT, FailInjChan) << 1; 

    //Write the Log pointer and pull the first fail
    int32 FPhase = 0; int32 PreviousCycleCount =-1;
    for (int logpointer = 0; (logpointer<BdFailCnt); logpointer++) {
      evReg.Write(LGPTR, 0, logpointer); 
      //Figure out FCycle and FPhase
      unsigned32 FCycle = evReg.Read(FCNTLD, FailInjChan);
      if (FCycle == PreviousCycleCount)  FPhase++;
      else {
        FPhase = 0;
        PreviousCycleCount = FCycle;
      }
      //Use FAILSD8 to see if the fail cam from FailInjChan
      unsigned32  DataWord = evReg.Read(FAILSD8, FailInjChan) & (0x0F << ((FailInjChan & 0x7) << 2));
      if ((DataWord) &&  (BitsCollected < MaxLogSize) ) 
        SlogRecs.AddEntry(FCycle, FPhase, BitsCollected++);
    }
    
  } else {
    //Get the number of fails on logged on the board with this FailInjChan
    unsigned32 BdFailCnt = evReg.Read (BFCNT, FailInjChan); 
    
    int32 FPhase = 0; 
    for (int logpointer = 0; (logpointer<BdFailCnt); logpointer++) {
      evReg.Write(LGPTR, 0, logpointer); 
      //Figure out FCycle and Use FAILSD8 to see if the fail cam from FailInjChan
      unsigned32 FCycle = evReg.Read(FCNTLD, FailInjChan);
      unsigned32 DataWord = evReg.Read(FAILSD8, FailInjChan) & (0x0F << ((FailInjChan & 0x7) << 2));
      if ((DataWord) &&  (BitsCollected < MaxLogSize) ) 
        SlogRecs.AddEntry(FCycle, FPhase, BitsCollected++);
    }

  }
  return  BitsCollected;
}

//Execute Thread from beginning the first time, then from entry_label all other times.
static int evM_SetPatternReentry (int32 EntryPID, int32 PatternOffset, int32 ReentryAddr, boolean dvm_mode )
{

  if (ReentryAddr <=0 || PatternOffset<=0)
    return -1;
 
  if ( ReentryAddr < PatternOffset)
    return -1;

//Our VX4 approach: First time through, run the user's thread.  After the pattern has 
//run, SQST and SQSTOP should be set to current thread.  We can use them to learn the
//Customer's pattern and react to it.  

//We will allocate our own sequence table, and fabricate it using info from the user's 
//table. Our LogFailSeqT will contain the capability to do KAL, but only use it if 
//Customer's pattern needs it (so We can react to user's incremental implementation of KAL)  
 
//The Reentry plid passed in here: a) Gives us the re-entry start_address for our logfail pat
//b) tells us which entry in the user's Sequence table is the logfail pattern (IE last CPM 
//with the re-entry start address in it), so that we can get the stop address. We'll 
//build our LogFailSeqT with this data.

   if (dvm_mode) 
       ReentryAddr = ReentryAddr >> 1;  // divide address by 2 for DVM

    if (EntryPID < 0) 
       return -1;//Should have been allocated by TC just before constructing etic.

    int32 LogFailSeqTStartAddr = PatternManagement::GetPidAddr (EntryPID);
    int32 LogFailSeqTSize = PatternManagement::GetPidSize (EntryPID);
    if ( ( LogFailSeqTStartAddr & 0x3) || (evM_NumLogFailPatVecs & 0x3) || (evM_NumLogFailKALVecs & 0x3) 
            || LogFailSeqTSize == 0 ) {
      TR_DEBUG0 (TR_APG_SELECT, BIT_3 , 0, "ev_execute_mbist tpa - Couldn't Find the system built Sequence Table.\n");
      return -1;//All DPM Addresses should be divisible by four.
    }

    TR_DEBUG2 (TR_APG_SELECT, BIT_0, 0, "Incoming Pattern SequenceTable LogFailSeqTStartAddr: %d LogFailSeqTSize: %d",
       LogFailSeqTStartAddr, LogFailSeqTSize );

    //Cache current sequence table. From here on out, we'll use our own LogFailSeqT
    CacheSQST =  evReg.Read (SQST, 0); //Sequnce table start.
    CacheSQSTOP =  evReg.Read (SQSTOP, 0); //Sequence table end


    //Parse User's Sequence Table. Start at the end and work backwards. 
    //Looking for user's logfail pattern, and if they use KAL.
    boolean DoKAL = FALSE; boolean ReachedEndofSeqT = FALSE;
    unsigned32 CPMStartAddr = 0; unsigned32 CPMStopAddr = 0; 
    for ( int addr = CacheSQSTOP; ((addr >= CacheSQST) || ReachedEndofSeqT); addr--) {

      evReg.Write(DPASTR, 0, addr);  
      unsigned32 SQSOData = evReg.Read (SQSO, 0); //Contains Entry Type + DPM Stop address
      unsigned32 SQSOType = SQSOData & EVP_SEQ_TYPE_MASK ; // Filter out only Entry Type

      if (SQSOType == EVP_SEQ_KAP_PAT) //The user has a KAL pattern, we need to implement ours. 
          DoKAL = TRUE;

      //Found user's logfail pattern.  It's the last CPM pattern in the thread (SeqTable)
      if ((SQSOType == EVP_SEQ_CPM_PAT) || (SQSOType == EVP_SEQ_CPMK_PAT) ) {  
        CPMStartAddr = (evReg.Read (SQCN, 0) & EVP_SEQ_CPM_MASK);             
        CPMStopAddr = ((evReg.Read (SQCN, 0) >> 16 )& EVP_SEQ_CPM_MASK);      
        if ( (ReentryAddr >= CPMStartAddr) && (ReentryAddr <= CPMStopAddr ) )
          break; 
      }
    } //Parsing through User's Sequence Table for KAL and Logfail Pattern.      
   
    //Error - Didn't find user's logfail pattern 
    if ( (CPMStartAddr == 0) || (CPMStopAddr == 0))
      return -1; //Logfail pattern is unlikely to start and end at CPM address 0...
 
    unsigned int KALStartAddr = ((LogFailSeqTStartAddr + evM_NumLogFailPatVecs) & EVP_SEQ_DPM_MASK);
    unsigned int KALStopAddr = ((LogFailSeqTStartAddr + evM_NumLogFailPatVecs + 
                          (evM_NumLogFailKALVecs-1)) & EVP_SEQ_DPM_MASK);

    //If first time, Create KAL vectors.  We may or may not need them... 
    if (evM_CreatedLogFailSeqT == 0) {
      evReg.Write(CBALL, 0, 0x3);  //Write the following to All Pins.
      for (int32 addr =  KALStartAddr ; addr < KALStopAddr; addr += 4) {
        evReg.Write(DPASTR, 0, addr);  
        //KAL data, six bits at a time.  Bottom 4 bits enable (not mask) 4 TGs.
        //Top two tell which of the bottom four Waveforms to cache the markers from. 
        //Cache them from Waveform 60 in this case. 
        evReg.Write(FADPM, 0, 0x0F0F0F0F); 
        //SKPY - Doesn't seem right to me.... Should we assume Time set Zero For *all* pins?
        //I understand that it doesn't matter for SyncClock pin (uses first KAL cycle's timeset).
        evReg.Write(TSDLTSA, 0, 0); //Write Period Time set to zero. 
        evReg.Write(DPAIM0, 0, 0); //Write to the Rpt count (Lower six bits)
        evReg.Write(DPAIM1, 0, 0); //Write to the Rpt count (Upper six bits)
	evReg.Write(DPREC, 0, 0); //Write to the Scope sync memory
      } //For addr
      evReg.Write(CBALL, 0, 0x2);  //Disable All Pins Write.
      evM_CreatedLogFailSeqT++; 
    }

    if (DoKAL) {
      //First entry in our LogFailSeqT 
      evReg.Write(DPASTR, 0, LogFailSeqTStartAddr);  //Set DPM address pointer
      evReg.Write(SQSO, 0, (EVP_SEQ_CPMK_PAT | KALStopAddr)); //Call CPM pat with KAL prefetch
      evReg.Write(SQSA, 0, (KALStartAddr)); //Set the Start address of KAL 
      unsigned32 t_val = ((CPMStopAddr << 16) | (ReentryAddr & EVP_SEQ_CPM_MASK));
      evReg.Write(SQCN, 0, t_val); //Start and end of CPM patttern 

      //Second and final entry in our LogFailSeqT and Last Entry
      evReg.Write(DPASTR, 0, LogFailSeqTStartAddr + 4);  //DPM address pointer increments by 4
      evReg.Write(SQSO, 0, (EVP_SEQ_KAP_PAT | KALStopAddr)); //Call KAL
      evReg.Write(SQSA, 0, (KALStartAddr)); //Set KAL start and make this final SeqT entry.  
      evReg.Write(SQCN, 0, (evM_NumLogFailKALVecs)); //Number of KAL Vectors

      //We've already Cached SQST and SQSTOP
      evReg.Write(SQST, 0, (LogFailSeqTStartAddr)); 
      evReg.Write(SQSTOP, 0, (LogFailSeqTStartAddr+4)); 
        
    } else {
      //First and last entry in our LogFailSeqT 
      evReg.Write(DPASTR, 0, LogFailSeqTStartAddr);  //Set DPM address pointer
      evReg.Write(SQSO, 0, (EVP_SEQ_CPM_PAT)); //Call CPM pat with NO KAL prefetch
      evReg.Write(SQSA, 0, (EVP_SEQ_END_BIT)); //Set KAL start and make this final SeqT entry.  
      unsigned32 t_val = ((CPMStopAddr << 16) | (ReentryAddr & EVP_SEQ_CPM_MASK));
      evReg.Write(SQCN, 0, t_val); //Start and end of CPM patttern 

      //We've already Cached SQST and SQSTOP
      evReg.Write(SQST, 0, (LogFailSeqTStartAddr)); 
      evReg.Write(SQSTOP, 0, (LogFailSeqTStartAddr)); 
    }
    
  return ReentryAddr;
}

//Enables and Disables Hardware based on Enabled Sites. Also maintains an Updated 
//LastActiveSites.  EnabledSites is initially set upon construction of etic to 
//EV_CURTP->ActiveSites.  Etic is constructed each time it's called (in TPA FIFO).
boolean EVe_MemBist::
CheckSites()
{
    UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, " This function has not been updated for UDIG.", NULL, __FILE__, __LINE__);
    ev_PackedSiteInfo &LastActiveSites = GlobalSectionInfo.GetActiveSectionLastActiveSites();  /* Get LastActiveSites for the active section (AS) */
    if ((EnabledSites != LastActiveSites) && (EnabledSites.NumberOfSites () > 0)) {
	ev_PackedSiteInfo TotalSites = EnabledSites | LastActiveSites;
	ev_PackedSiteIterator ASIter (TotalSites);
	ev_PT_section_ssid& AS_ssid = GlobalSectionInfo.GetActiveSectionSSID(); /* Operate on the ssids for active section */
	int32 *EV_PT_cmp_ssids = AS_ssid.EV_PT_cmp_ssids;
	int32 *EV_PT_cmp_off_ssids = AS_ssid.EV_PT_cmp_off_ssids;
	for (ev_SiteNumber site = ASIter.Start (); !ASIter.Done (); site = ASIter.Next ()) {
	    if (EnabledSites.IsSiteSet (site) && LastActiveSites.IsSiteSet (site)) {
		TR_DEBUG1 (TR_APG_SELECT, BIT_1, 0, "Updating Sites: site %d not changing", site);
	    }
	    else if (EnabledSites.IsSiteSet (site)) {
	     	if (EV_PT_cmp_ssids[site] != EV_SS_ID_INVALID) {
		  if (tr_sp -> hwp_to_hw)
		    ev_ss_execute (EV_PT_cmp_ssids[site]);

			TR_DEBUG2 (TR_APG_SELECT, BIT_1, 0, "Updating Sites: site %d enabled using ssid %d", site, EV_PT_cmp_ssids[site]);
	    	}
	    }
	    else if (LastActiveSites.IsSiteSet (site)) {
	    	if (EV_PT_cmp_off_ssids[site] != EV_SS_ID_INVALID) {
		  if (tr_sp -> hwp_to_hw)
		    ev_ss_execute (EV_PT_cmp_off_ssids[site]);

		    TR_DEBUG2 (TR_APG_SELECT, BIT_1, 0, "Updating Sites: disabling site %d using ssid %d", site, EV_PT_cmp_off_ssids[site]);
	    	}
	    }
	    ev_PT_UserMask_update ();
	}
	LastActiveSites = EnabledSites;
	return TRUE;
    }
    if (ev_PT_UserMask_Dirty ()) 	/* Might have been changed by Test_pins argument */
	ev_PT_UserMask_update ();

    return FALSE;
}

void EVe_MemBist::
EntrySetup ()
{
      
    Region_Timer rt( "EVe_MemBist::EntrySetup", __FILE__, __LINE__, this );
    TR_DEBUG0 (TR_APG_SELECT, BIT_0, 0, "Entered Entry Setup.");

//Cache current HW state before calling ExecPrep on the thread.  

//SIVAP Need to take these out one by one once everything is working, and see 
//what doesn't need to be cached. 
    
    //Now cache incoming state for restoration in Exit Service
    CacheTSSOF = ((evReg.Read (TSSOF, 0)) & 0xFFFF); 
    CacheTSSMODE = evReg.Read (TSSMODE, 0); //typically 0x01000000
    CachePMDG =  evReg.Read (PMDG, 0); //typically 0x60000300... No Wrap, LOGDD, NFOM
    CacheCPASOC =  evReg.Read (CPASOC, 0); 
    CacheCPATM1 =  evReg.Read (CPATM1, 0); 

    CheckSites ();
    ExecObj.ExecPrep ();

//Prepare HW for first execution. - All testers

    int FailInjChan = cxt -> FLMYRes;
    if (FailInjChan >= 0) {

                /* Insure the compare pins are inverted */
      evReg.Write (PECVH, FailInjChan, 0); //Set FailInjChan comparator VOH to 0V.
      evReg.Write (PECVL, FailInjChan, 0x1000); //Set MSB of DAC.  Close to max V of PinCard.
      if (ev_conf.FXSlot32ModeChanMap[(FailInjChan / PINS_PER_CPM) & FX1_32PEC_MASK]) {
                /* FailInjChan is in 32 pin mode on FX2 card */
        //evReg.Write (SETUP, FailInjChan, 0x10000000);         /* D2R2 mode */
                /* Timeset 0 should be a passing condition */
        evReg.Write (FATSPTR, FailInjChan, EVr_FATSPTR_WP | 0x0);
        evReg.Write (TGR12EV, FailInjChan, 0x00A000A0);
                /* Timeset 1 should be a failing condition */
        evReg.Write (FATSPTR, FailInjChan, EVr_FATSPTR_WP | 0x1);
        evReg.Write (TGR12EV, FailInjChan, 0x00A000A0 | EVr_DNT_TGEV_ES2_FLOAT);
        evReg.Write (TGR3, FailInjChan, 0x100);          /* get it off of zero */
      }
      else {
                /* Timeset 0 should be a passing condition */
        evReg.Write (FATSPTR, FailInjChan, 0x80 | 0); //Point to timeset 0
        evReg.Write (TGR12EV, FailInjChan, 0x88000008); //'OR' of bits for all three tester types
        evReg.Write (TGR34EV, FailInjChan, 0xA00000A0); //Hope future testers fit nicely enough to 'OR' them...
                /* Timeset 1 should be a failing condition */
        evReg.Write (FATSPTR, FailInjChan, 0x80 | 1); //Point to timeset 1
        evReg.Write (TGR12EV, FailInjChan, 0x88000008);
        evReg.Write (TGR34EV, FailInjChan, 0xA00000A0 | EVr_DNT_TGEV_ES2_FLOAT);
        evReg.Write (TGR3, FailInjChan, 0x100); //All edges are set to zero unless moved.         
      }
    }

//Prepare HW for first execution. - testers specific
      
    //SIVAP Segen used to be set here.

    //Turn wrap off (logging is stopped, not pattern), Low speed DLOGD, and Log only fails.  
    evReg.Write (PMDG, 0, (EVr_DNT_LOG_WRAP_OFF | EVr_DNT_DLOG_WP | EVr_DNT_DLOGD | EVr_DNT_FAIL_ONLY_MODE));

    //The TSSOF register is read into the Fail count register at init or kal.  The register decrements
    //each time there is a fail.  When it hits zero, the pattern is Stopped.  
    //SKPY - When pattern 'stops', will it go into next step in pattern seq table (IE KAL)?
    evReg.Write (TSSOF, 0, EV_MAX_LOG_SIZE); 

    //SKPY - I'm not sure if this is buying me anything.  Prevents fails from being 'processed'.
    //IE not condensed by DWBFNT boards into TSINT. Since we don't touch TSINT logs, does this 
    //help me reduce number of fails logged for channels I don't care about(Log Space is precious,
    //and I don't want to lose fail info on the Logout pin, because I stored uneccessary info).
    //This is linked with enabling only Fail pins (see FAPFMSK in pin loop below).  
    //SKPY experiment with FAFTMD.  May cut the logging of fails completely for these pins. 
    //... which is what we want.
    evReg.Write (CBALL, 0, 0x3 ); //Enable Gloabal Write to all pins
    evReg.Write (FAPFM, 0, 0xFFFFFFFF ); //Disable all pins
    evReg.Write (CBALL, 0, 0x2 ); //Disable Gloabal Write to all pins
       /* Enable output to global fail */
    evReg.Write (FAPFMSK, FailInjChan, 0x0);

    //Set the StopOnCount value.  We use this to stop the pattern if MbistFail condition
    //Is not met for all sites.  This number should represent the number of cycles that it takes 
    //Mbist to complete on a given controller (IE number of cycles for the controller to complete
    //Testing the device if there were no fails.   If user doesn't pass in, set it to large value
    //to avoid inifinite loop.
    evReg.Write (CPATM1, 0, (EVr_AC_TCISO_ON | EVr_AC_STPCNT_ON)); 
    if (StopOnCount == TR_NO_INT) 
      StopOnCount = MAX_SOC;
           
    if (ExecObj.X2Mode ()) 
       evReg.Write (CPASOC, 0, StopOnCount>>1);
    else 
       evReg.Write (CPASOC, 0, StopOnCount);
      
    
    //Deal with DVM pattern mode
    if (ExecObj.X2Mode ()) {
      	    evReg.Write (PMDG, 0, 0xC0); 			/* Put TG in HFM mode */
    }

    int n= 0;
    evPin t_pin; int32 t_chan, pin;
    EV_Pgid LocPins; 
    ev_SiteIterator Iter (cxt -> ActiveSites);
    for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
      for (int32 pgroup = 1 ; pgroup & 0xf ; pgroup<<=1 ) {
        if (pgroup & 0x1) LocPins = FailPins;
        else if (pgroup & 0x2) LocPins = DonePins;
        else if (pgroup & 0x4) LocPins = DataPins;
        TPAPinIterator pins (LocPins);
        while ((pin = pins.Next ()) != TR_NULL_PIN) {
          t_pin.Set (pin);
          t_chan = t_pin.MapToTestCh(site); 

          //enable only the fail pins SKPY - See the comment for FAPFM above
          evReg.Write (FAPFMSK, t_chan, 0x0);

          //Cal sometimes leaves pins in a ForcePass mode.
          CacheFAFMTMD[n] =  evReg.Read (FAFMTMD, t_chan); //typically 0x00004000 Pin is currently low.
          unsigned32 temp_val = (CacheFAFMTMD[n] | 0x200000);
          evReg.Write (FAFMTMD, t_chan, (temp_val & 0xFFEFFFFF));
     
          n++;
        } //While pins 
      } //for each pgroup.
    } //for each site.

    TR_DEBUG0 (TR_APG_SELECT, BIT_0, 0, "Entry setup completed.");
}


void EVe_MemBist::
ExitService ()
{  
 
    //We're leaving, so tell Ev_exec when data stops. Also restore key 
    //registers to thier state upon etic entry. 
    TR_DEBUG0 (TR_APG_SELECT, BIT_0, 0, "Entered Exit Service.");
    LastWritePtr = WritePtr;

    if (TR_DEBUG (TR_APG_SELECT, BIT_13, 0)) {
     fprintf (stdout, "TPA Bypassing ExitService()\n");
     return;
    }

    //Restore Global Registers
    evReg.Write(TSSOF, 0, CacheTSSOF); 
    evReg.Write(TSSMODE, 0, CacheTSSMODE); // DOn't write any KAP bits or busy bits
    evReg.Write(PMDG, 0, CachePMDG | 0x8554a0aa); //0x8554a0aa = all write enables
    evReg.Write(SEGEN, 0, CacheSEGEN | 0x10000);  //0x10000 = write enable
    evReg.Write(SQST, 0, CacheSQST);  //restore the user's Sequence table
    evReg.Write(SQSP, 0, CacheSQSTOP);  
    evReg.Write(CPASOC, 0, CacheCPASOC);  
    evReg.Write(CPATM1, 0, CacheCPATM1 | 0x28a88088);  

    //Restore Pin Level and Board Level Registers.
    int n = 0;
    evPin t_pin; int32 t_chan, pin;
    EV_Pgid LocPins; 
    ev_SiteIterator Iter (cxt -> ActiveSites);
    for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
      for (int32 pgroup = 1 ; pgroup & 0xf ; pgroup<<=1 ) {
        if (pgroup & 0x1) LocPins = FailPins;
        else if (pgroup & 0x2) LocPins = DonePins;
        else if (pgroup & 0x4) LocPins = DataPins;
        TPAPinIterator pins (LocPins);
        while ((pin = pins.Next ()) != TR_NULL_PIN) {
          t_pin.Set (pin);
          t_chan = t_pin.MapToTestCh(site); 

          evReg.Write(FAFMTMD, t_chan, CacheFAFMTMD[n] | 0x00200a20);

          n++;
        } //While pins 
      } //for each pgroup 
    } //for each site.
          
    TR_DEBUG0 (TR_APG_SELECT, BIT_0, 0, "Exit Service Completed.");
}

// LDA count is used for debug purpose
static unsigned32 SavedLDACount;  // file scope

static void SaveLDACount(int32 PatAddr)
{
    if (PatAddr < 0) return;

    //Set CPM pointer to LDA address as passed in
    unsigned32 saveCPMPTR = evReg.Read (CPMPTR, 0); 
    evReg.Write(CPMPTR, 0, PatAddr);
    //Read current LDA microrinstr, break into components, and increment LDA pointer.
    unsigned32 data    = evReg.Read (DPACM, 0); 
    unsigned32 LDAAdd  = (data & 0x0fffffff);
    unsigned32 LDAInst = (data & 0xe0000000);
    if (LDAInst == 0x80000000) { //Make sure there's an LDA here
	SavedLDACount = LDAAdd;
    }
    evReg.Write(CPMPTR, 0, saveCPMPTR);
}

static void RestoreLDACount(int32 PatAddr)
{
    if (PatAddr < 0) return;

    //Set CPM pointer to LDA address as passed in
    unsigned32 saveCPMPTR = evReg.Read (CPMPTR, 0); 
    evReg.Write(CPMPTR, 0, PatAddr);
    //Read current LDA microrinstr, break into components, and increment LDA pointer.
    unsigned32 data = evReg.Read (DPACM, 0); 
    unsigned32 LDAInst = (data & 0xe0000000);
    if (LDAInst == 0x80000000) { //Make sure there's an LDA here
	evReg.Write(DPACM, 0, (LDAInst | SavedLDACount));
    }
    evReg.Write(CPMPTR, 0, saveCPMPTR);
}

static void UpdateLDACount(int32 Incrval, int32 PatOffset, int32 PatAddr) 
{   

  if ((Incrval < 1) || (PatOffset < 0) || (PatAddr < 0))
      return;

  //Set CPM pointer to LDA address as passed in
  unsigned32 saveCPMPTR = evReg.Read (CPMPTR, 0); 
  evReg.Write(CPMPTR, 0, PatAddr);
  //Read current LDA microrinstr, break into components, and increment LDA pointer.
  unsigned32 data = evReg.Read (DPACM, 0); 
  unsigned32  LDAAdd = (((data & 0x0fffffff) + Incrval) & 0x0fffffff);
  unsigned32  LDAInst = (data & 0xe0000000);
  if (LDAInst == 0x80000000) { //Make sure there's an LDA here
    //Combine components, and write the new LDA microinstr
    evReg.Write(DPACM, 0, (LDAInst | LDAAdd));
  }
  evReg.Write(CPMPTR, 0, saveCPMPTR);
}


void EVe_MemBist::
Execute()
{
    UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, " This function has not been updated for UDIG.", NULL, __FILE__, __LINE__);
   TR_DEBUG0 (TR_APG_SELECT, BIT_0, 0, "Entered tpa Execute().");
   int dummy;
   boolean evM_check = FALSE;   // evM_LearnSlogs executed once after re-entry resolved.
   evM_SlogInfo SlogRecs; 

   ExecObj.ResetResults (cxt -> ActiveSites, dummy);
   if (ExecObj.ForcedFail()) 
     return;

   double Start = 0.0;
   if (TR_DEBUG (TR_APG_SELECT, BIT_8, 0))
     Start = ev_GetTime ();

   EntrySetup ();

   int SaveFFLGS = 0;
   CheckSites ();		/* A site might have been removed */

   TR_DEBUG0 (TR_APG_SELECT, BIT_1, 0, "tpa executing pattern (first time).");
   //Execute Thread once
   //   (void) ExecObj.ExecuteFOM (EVP_TS_ExecPF, &Returns, FALSE);

   int32 FailInjChan = cxt -> FLMYRes;
   int32 NumSlogsFound = 0;
   boolean Cache_Abort = Abort;  //Save it to make P/F decision later

   if ( !tr_sp->hwp_to_reg_sim) {
     if ( FailInjChan < 0) 
       Cache_Abort = TRUE; //Tells TC to Abort. 
     else {
       //returns -1 if no fails found on FailInjChan
       if ((NumSlogsFound = evM_LearnSlogs(FailInjChan, ExecObj.X2Mode (), SlogRecs)) < 0) 
	 Cache_Abort = TRUE; //Tells TC to Abort.  
   
       if (NumSlogsFound != NumFailBits) {
	 TR_DEBUG2 (TR_APG_SELECT, BIT_3 , 0, "ev_execute_mbist tpa - Number of SLOG u-instructions \n"
                     "found in mbist pattern (%d) Doesn't match the number_of_fails\n"
                     "the user requested (%d).\n", NumSlogsFound, NumFailBits );
       }

       if (evM_SetPatternReentry(EntryPID, EntryOffs, EntryVec, (ExecObj.X2Mode () ? TRUE : FALSE)) < 0)
	 Cache_Abort = TRUE; //Tells TC to Abort. 
     } 

     if (TR_DEBUG (TR_APG_SELECT, BIT_12, 0)) SaveLDACount (EntryVec); // for debug
   }

   if ((GetEticStatus () & DuringLastTest) == 0) { 

     //Check how things went during first pass.  Make sure each fail pin was run in the correct mode. 
     //SKPY - All sites for a given pin are in the same segment...?
     TPAPinIterator fpins (FailPins);
     evPin t_pin;  int32 FailChan, pin;
     CacheSEGEN = evReg.Read (SEGEN, 0);
     while ((pin = fpins.Next ()) != TR_NULL_PIN) {
       int32 site = 1;
       t_pin.Set (pin);
       FailChan = t_pin.MapToTestCh(site);  
       unsigned32 segenval= (0x01 << (evReg.Read (SEGID, FailChan))); 
       evReg.Write (SEGEN, 0, (0x10000 | segenval));//0x10000 = write enable

       //let's verify the pattern ran through to completion and in the right modes.
       unsigned32 CurrPMDG = evReg.Read (PMDG, 0); //Should be 0x60080310
       unsigned32 logmode =  CurrPMDG & 0x1f00;

       //DlogA is HFM, DlogD is SVM.  We set these modes in EntrySetup()
       if ((logmode != EVr_DNT_DLOGD && logmode !=  EVr_DNT_DLOGA)) 
         Cache_Abort = TRUE;
     
       //We only support FOM. We set this in EntrySetup() 
       if ( !(CurrPMDG & EVr_DNT_FAIL_ONLY_MODE) || !(CurrPMDG & EVr_DNT_LOG_WRAP_OFF))      
         Cache_Abort = TRUE;

     } //while pins in FailPins

     //If we are in an infinite loop, end it.  
     unsigned32 KB = 0x2000000;   // Keep Alive Busy Bit
     unsigned32 CurrTSSMODE = evReg.Read (TSSMODE, 0);
     if ((CurrTSSMODE & 0x1) && ((CurrTSSMODE & KB) != KB)) { 
       CurrTSSMODE &= 0xfffffffc;
       evReg.Write (TSSMODE, 0, (CurrTSSMODE | 0x2));
     }

     //Done Error checking first pass.  If needed remove all sites.
     if (Cache_Abort == TRUE) {
       ev_SiteIterator Iter (EnabledSites);
       for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
         //Send DebugData
         if (DebugEnable) {
           unsigned32 tcntA =  evReg.Read (TSTCA, 0);
           unsigned32 tcntB =  evReg.Read (TSTCB, 0);
           evM_BuildDebugMsg((int * volatile) Buff, WritePtr, ReadPtr, Cache_Abort, site, 
                         0, 0, NumSlogsFound, tcntA, tcntB);
         }
         EnabledSites.RemoveSite (site); //Remove the site.
       }
       Abort = Cache_Abort; //Now we can send Abort signal to TC and rest of TPA
     }
     //If we disable EnableSites in real time, TC may early term and miss last word of data
     ev_PackedSiteInfo tempSites = EnabledSites;

     //Big while loop.  Don't even enter loop if First pass didn't go well (Abort = TRUE)
     boolean BistDone = FALSE; boolean BistFail = FALSE; NumTimesThru = 0; boolean AllSitesDone = FALSE;
     while ((Abort == FALSE ) && (AllSitesDone == FALSE)) {
       VIntArray DMsg(0,1,1);  //So that we can use DMsg.GetSize() instead of LargestDefined(). 
       ev_SiteIterator Iter (tempSites);
       for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
         evPin t_pin1;
         int32 t_chan, pin1;
         unsigned32 t_val;

         //Start with the assumption of FALSE
         BistFail = FALSE; 
         //If any pin in FailPins 'fails' the pattern execution set BistFail
         TPAPinIterator fpins1 (FailPins);
	 while ((pin1 = fpins1.Next ()) != TR_NULL_PIN) {
           t_pin1.Set (pin1);
     	   t_chan = t_pin1.MapToTestCh(site); 
           t_val = evReg.Read (PFCNT, t_chan); //for Debug... 
           if (t_val > 0) {
             BistFail = TRUE;
             break;//breaks while loop 
           }
         } 
           
         //Start with the assumption of TRUE
         BistDone = TRUE; 
         //If any pin in DonePins did NOT 'fail',  reset BistDone to FALSE
         TPAPinIterator dpins (DonePins);
	 while ((pin1 = dpins.Next ()) != TR_NULL_PIN) {
           t_pin1.Set (pin1);
     	   t_chan = t_pin1.MapToTestCh(site); 
           t_val = evReg.Read (PFCNT, t_chan); //for Debug... 
           if (!(t_val>0)) {
             BistDone = FALSE;
             break; //Breaks while loop 
           }
         }

         //Send DebugData
         if (DebugEnable) {
           unsigned32 tcntA =  evReg.Read (TSTCA, 0);
           unsigned32 tcntB =  evReg.Read (TSTCB, 0);
           evM_BuildDebugMsg((int * volatile) Buff, WritePtr, ReadPtr, Abort, site, 
                   BistDone, BistFail, NumSlogsFound, tcntA, tcntB);
           TR_DEBUG6 (TR_APG_SELECT, BIT_1, 0, "tpa finished executing pattern: Site = %d Abort = %1.1d, BistFail = %1.1d,"
                  "BistDone = %1.1d, tstcntA = %d, tstcntB = %d", site, Abort, BistFail, BistDone, tcntA, tcntB);
         }

         if (TR_DEBUG (TR_APG_SELECT, BIT_8, 0)) {
           double Stop = ev_GetTime ();
           fprintf (stdout, "EVe_MemBist: TPA - Pass(%d) Site (%d) - After Checking Status = %sS\n", 
              NumTimesThru+1, site, feng (Stop - Start, 0));
         }

         //Independent of BistDone, if BistFail, pull fail from logs and Return them in Dmsg 
         if (BistFail) {  
           int32 NumPins = 0; int32 NumWords = 0;

           //Add empty SiteRecord now, to save a spot.  Update it once we have data. 
           evM_SiteRecord SRec;
           int32 DMsgPtr = DMsg.GetSize();
           if (DMsgPtr == 1) DMsgPtr--; //Dmsg gets constructed with first word.
           DMsg[DMsgPtr] = SRec.Word;
           
           TPAPinIterator dpins1 (DataPins);
	   while ((pin1 = dpins1.Next ()) != TR_NULL_PIN) {
             t_pin1.Set (pin1);
      	     int32 DataChan = t_pin1.MapToTestCh(site); 
             NumWords = evM_AccumFailsFromLog (DataChan, SlogRecs, DMsg, ExecObj.X2Mode (), MSBFirst);
             if (NumWords < 0) {
               NumPins = NumWords = 0;
               Abort = TRUE;
               break; //Pin loop
             }
             NumPins++;
           } 

           //Update SRec for this site.
           SRec.Set(NumPins, NumWords, site);
           DMsg[DMsgPtr] = SRec.Word;  

           TR_DEBUG3 (TR_APG_SELECT, BIT_30, 0, "TPA Preparing Data Packet: SiteNum %2.2d, "
             "NumPins = %4.4d, WordsPerPin = %4.4d", site,   SRec.Info.NumPins, SRec.Info.WordsPerPin);

           if (TR_DEBUG (TR_APG_SELECT, BIT_8, 0)) {
             double Stop = ev_GetTime ();
             fprintf (stdout, "EVe_MemBist: TPA - Pass(%d) Site (%d) - After Processing Log Data = %sS\n", 
              NumTimesThru+1, site, feng (Stop - Start, 0));
           }
         } 

         //Independent of BistFail, if BistDone, disable site from EnableSites
         if (BistDone || (!BistFail && !BistDone)) {
           tempSites.RemoveSite (site); //Remove the site.
         }
  
         if (Abort == TRUE) {
	   DMsg.Zap(); //Sets all values to default_val.  Keeps Allocated memory.
           break; //break site loop
         }

       } //for sites

       //make sure WritePtr is at least one NumWords ahead of the ReadPtr
       int32 NumWords = DMsg.GetSize();
       boolean returnval = evM_SyncToTC(WritePtr, ReadPtr, Abort, NumWords);

       //Last chance to Abort without writing data to Buff. 
       if (returnval == TRUE)
         Abort = TRUE;

       if (Abort == TRUE)  {
         TR_DEBUG1 (TR_APG_SELECT, BIT_3 , 0, "ev_execute_mbist tpa - tpa Aborted after %d pattern\n"
                    "executions just before sending data to TC.\n", NumTimesThru+1);
         continue;        
       }
 
       //Now it's OK Send DataMessage to TC. 
       for (int word = 0 ; word < NumWords ; word++) 
         Buff[(WritePtr+word) & (EVe_BufferSize - 1)] = DMsg[word];
       WritePtr += NumWords; //Update buff first, and then increment WritePtr.

       EnabledSites = tempSites; 
       CheckSites();  //Update HW to EnabledSites
       if (EnabledSites.NumberOfSites () < 1)  {//No more sites
         AllSitesDone = TRUE; /* tpa sets LastWritePtr and exits.  TC catches up to LastWritePtr and exits */
         continue; //Don't run any more tests
       }


       TR_DEBUG1 (TR_APG_SELECT, BIT_1, 0, "tpa executing pattern (Iteration = %d).",NumTimesThru+1);

       if (TR_DEBUG (TR_APG_SELECT, BIT_12, 0)) {
          UpdateLDACount(NumFailBits, EntryOffs, EntryVec);
       }

       //       (void) ExecObj.ExecuteFOM (EVP_TS_ExecPF, &Returns, FALSE);

       //If it's the second ExecuteFOM, need to re-learn MLog pin. We may have started pattern 
       //from re-entry label, so the counts will be different. This evM_LeanSlogs has to be executed once.
       if (evM_check == FALSE) {
	   if ((evM_LearnSlogs(FailInjChan, ExecObj.X2Mode (), SlogRecs)) < 0) 
	       AllSitesDone = TRUE; /* tpa sets LastWritePtr and exits.  TC catches up to LastWritePtr and exits */
	   evM_check = TRUE;
       }

       if (TR_DEBUG (TR_APG_SELECT, BIT_8, 0)) {
         double Stop = ev_GetTime ();
         fprintf (stdout, "EVe_MemBist: TPA - Completed Pass (%d) = %sS\n", 
         NumTimesThru+1, feng (Stop - Start, 0));
       }

       NumTimesThru++;
     } //big while
   } //GetEticStatus

   ExitService (); //Puts hardware back and sends done message to TC (Sets LastWritePtr)
   if (TR_DEBUG (TR_APG_SELECT, BIT_8, 0)) {
     double Stop = ev_GetTime ();
     fprintf (stdout, "EVe_MemBist: Tpa Execution Time = %sS\n", feng (Stop - Start, 0));
   }

   if (TR_DEBUG (TR_APG_SELECT, BIT_12, 0)) RestoreLDACount (EntryVec); // for debug

   TR_DEBUG0 (TR_APG_SELECT, BIT_0, 0, "Leaving tpa Execute().");

}

//*** Member Functions of class evM_SlogInfo  ****

int32 evM_SlogInfo::
AddEntry(int32 Cycle, int32 Phase, int32 Bitpos) //Add a record
{
  if ((Cycle<0) || (Phase <0) || (Bitpos<0))
   return -1;

  int num = Arr.LargestDefined()+1;
  Arr.PreSize(num+1);  //Always do any PreSize() before GetArray()
  /* get a pointer to the array of pointers... */
  evM_SlogRec **vmr = (evM_SlogRec **) Arr.GetArray ();
  /* Allocate new evM_SlogRec on the heap and store pointer*/
  vmr[num] = new evM_SlogRec();
  /* configure new evM_SlogRec */
  vmr[num]->Phase = Phase;
  vmr[num]->Cycle = Cycle;
  vmr[num]->Bitpos = Bitpos;
  /* Update NumEntries and return*/
  NumEntries =  Arr.LargestDefined()+1;
  return NumEntries;
}

int32 evM_SlogInfo::
GetNumEntries() //Return number of records 
{
  return NumEntries;
}

const evM_SlogRec* evM_SlogInfo::
operator [] (int num) {
  //Always return an SlogRec (0 through NumEntries-1)
  if (num < 0) 
    num = 0;
  if (num >= NumEntries)
    num = NumEntries-1;
  /* get a pointer to the array of pointers... */
  evM_SlogRec **vmr = (evM_SlogRec **) Arr.GetArray ();
  return (vmr[num]); 
}

int32 evM_SlogInfo::
Zap() //Delete all records and return to construction state.
{
  int num = Arr.LargestDefined()+1;
  /* get a pointer to the array of pointers... */
  evM_SlogRec **vmr = (evM_SlogRec **) Arr.GetArray ();
  /* free valid evM_VMRedContSite(s) from heap and NULL the pointer */
  for (int ii = 0; ii < num; ii++) {
    if (vmr[ii] != NULL) {
      delete (vmr[ii]);
      vmr[ii] = NULL;
    }
  }
  NumEntries =  Arr.LargestDefined()+1; //Should be 0
  return NumEntries;
}


/* ***************************************************************************** */
