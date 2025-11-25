/***********************************************************************   
                        SCCS    INFO                                    
    
        MODULE          : TIFuseFarmSupport.cxx                   
        VERSION NO.     : 1.15   
        FILE CREATED    : 09/07/04 00:34:37   
        PREVIOUS DELTA  : 09/07/04 00:34:37   
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIFuseFarmSupport.cxx   
        copyright         Texas Instruments, Inc.   
    
 ***********************************************************************/   
         
/***********************************************************************/   
/***                    TI Standard Program Template                 ***/   
/***                                                                 ***/   
/***                    File Name:  TIFuseFarmSupport.cxx            ***/   
/***                                                                 ***/   
/***                 Revision History:                               ***/   
/***  hho   1.1     03/08/04    First release of Efuse and FuseFarm  ***/   
/***                            stand-alone tester independent       ***/   
/***                            support functions.                   ***/   
/***  hho   1.2     03/09/04    Remove StartCycle = StartCycle - 1 to***/    
/***                            the local efuse test method so C035  ***/   
/***                            and C027 test methods can be         ***/   
/***                            consistent.                          ***/   
/***  hho   1.3     03/10/04    Update the UpdateFinalString &       ***/   
/***                            UpdateZeroString functions.          ***/   
/***  dvo   1.4     03/29/04    Corrections for R6 compiler          ***/   
/***  dvo   1.5     04/01/04    Change loop variable decs to maintain***/   
/***                            R6 and pre-R6 compatibility          ***/   
/***  hho   1.6     04/06/04    Add verbose msg in the               ***/   
/***                            EVe_ResponseDataReceive function.    ***/   
/***                            Add BitOrder argument to             ***/   
/***                            UpdateFinalString & UpdateZeroString ***/   
/***                            functions.                           ***/                
/***  hho   1.7     04/15/04    Add verbose msg in the               ***/   
/***                            EVe_ResponseDataReceive function of  ***/   
/***                            VX250 and VX500 section.             ***/   
/***  hho   1.8     04/30/04    Updated EVe_ResponseDataReceive func.***/   
/***                            to remove the mod 1024 of StartCycle ***/   
/***                            and delete the check for the match of***/   
/***                            PatternPointer[Site] to falog_ptr    ***/   
/***                            which is set to StartCycle.          ***/   
/***  hho   1.9     05/03/04    Change the fail strobe for           ***/    
/***                            SetIntArrValue in VX250/VX500        ***/   
/***                            ResponseDataReceive section from     ***/   
/***                            0x00000002 (checks for CT2 strobes   ***/   
/***                            for most cases) to 0x00000003 (checks***/   
/***                            for CT1 and CT2 strobes in window    ***/   
/***                            strobes.                             ***/   
/***  hho   1.10    06/04/04    Correct %s in the DVM thread sprintf ***/    
/***                            statement to %d.                     ***/   
/***  hho   1.11    06/10/04    Updated BuildRowBlockAddr function.  ***/    
/***  hho   1.12    06/11/04    Enable the C027 parity bits reading. ***/    
/***  hho   1.13    06/18/04    Update the check for SVM pattern in  ***/   
/***                            EVe_UpdateVectors.                   ***/   
/***  hho   1.14    07/27/04    Remove the BitOrder from             ***/   
/***                            UpdateFinalString & UpdateZeroString ***/   
/***                            functions.                           ***/   
/***                            Added EV_NS around string variables. ***/   
/***  hho   1.15    09/07/04    Add multisite FuseFarmRowImage,      ***/   
/***                            FuseFarmBlockImage & FuseFarmGet func.**/   
/***                            to enable the multisite testing in   ***/   
/***                            parallel.                            ***/   
/***********************************************************************/   
   
   
// ****************************************************************************   
// * This routine is supported by enVision R11.1.x OS and later   
// * Developed by Siva Paramanandam, LTX software engineer   
// * Module : TIFuseFarmSupport.cxx   
// * Purpose: Efuse and FuseFarm stand-alone tester independent support functions.   
// * TESTER MODEL: LTX FUSION VX250/VX500/VX4    
// *   
// * Revision History before release to Fusion stdprogram:   
// *   
// * HongHo     03/08/04       First release of Efuse and FuseFarm stand-alone    
// *                           tester independent support functions.   
// * HongHo     03/09/04       Remove StartCycle = StartCycle - 1 to the    
// *                           local efuse test method so C035 and C027 test    
// *                           methods can be consistent.   
// * HongHo     03/10/04       Update the UpdateFinalString & UpdateZeroString functions.    
// * HongHo     03/29/04       Corrections for R6 compiler   
// * HongHo     04/01/04       Change loop variable decs to maintain R6    
// *                           and pre-R6 compatibility   
// * HongHo     04/06/04       Add verbose msg in the EVe_ResponseDataReceive function.   
// *                           Add BitOrder argument to UpdateFinalString    
// *                           & UpdateZeroString functions.    
// * HongHo     04/15/04       Add verbose msg in the EVe_ResponseDataReceive function of    
// *                           VX250 and VX500 section.     
// * HongHo     04/30/04       Updated EVe_ResponseDataReceive func. to remove the mod 1024    
// *                           of StartCycle.  Will depend on the register gets the correct   
// *                           falog_ptr.  Delete the check for match of PatternPointer[Site]    
// *                           to falog_ptr which is set to StartCycle.    
// * HongHo     05/03/04       Change the fail strobe for SetIntArrValue in VX250/VX500    
// *                           ResponseDataReceive section from 0x00000002 (checks for CT2 strobes    
// *                           for most cases) to 0x00000003 (checks for CT1 and CT2 strobes    
// *                           in window strobes.    
// * HongHo     06/04/04       Correct %s in the DVM sprintf statement to %d.    
// * HongHo     06/10/04       Update the BuildRowBlockAddr function.    
// * HongHo     06/11/04       Enable the C027 parity bits (Read, Write, Parity) reading.    
// * HongHo     06/18/04       Update the check for SVM pattern in EVe_UpdateVectors.    
// * HongHo     07/27/04       Remove the BitOrder from UpdateFinalString & UpdateZeroString    
// *                           functions.                              
// *                           String variables maybe NULL. Added EV_NS around string variables.   
// * HongHo     09/07/04       Add multisite FuseFarmRowImage, FuseFarmBlockImage   
// *                           and FuseFarmGet functions to enable the multisite   
// *                           testing in parallel.    
// ******************************************************************************   
   
#include "TIFuseFarmSupport.hxx"   
   
//Strings used for passing string image data among FuseFarmMethods, and to testware.   
char FuseFarmGoldenString[FROMBLOCKSIZE];   
int32 FuseFarmGoldenStartRow = 0;   
   
//Big String used for prepping error messages.    
static char TIFuseFarmErrStr[BIGBUFSIZE] = "";   
   
// BEGIN STANDALONE FUNCTIONS   *************************************************   
   
//This function only valid in this file.   
static boolean SetIntArrValue(int32 Site, evc_ArrayId &Data, int32 pin_counter, int32 bit_counter, int32 NumCycles, int32 value) {   
   
  if ((Site < 0) || (pin_counter < 0) || (bit_counter < 0) || (NumCycles < 0))    
    return FALSE;   
   
  if (value) {   
    int32 NumWordsPerPin = (NumCycles + 31) >> 5 ;   
    int32 len = Data.GetNumPoints() ;    
    ev_ArrayInt *int_arr = Data.GetIntArray (Site);   
    if ((len < (NumWordsPerPin * (pin_counter+1)))  ||  (int_arr == NULL))    
     return FALSE;   
    int_arr[(pin_counter*NumWordsPerPin) + (bit_counter>>5)] |= (0x80000000 >> (bit_counter & 0x1f));   
    return TRUE;   
  }   
   
  return TRUE;   
}   
     
//This function only valid in this file.   
static boolean ZapData(int32 Site, evc_ArrayId &Data, int32 numints) {   
  int32 len = Data.GetNumPoints() ;    
  ev_ArrayInt *int_arr = Data.GetIntArray (Site);   
  if (len < numints || int_arr == NULL)    
    return FALSE;   
  for (int32 ii = 0; ii < len ; ii++)    
    int_arr[ii] = 0;   
  return TRUE;   
}   
   
   
static boolean PresizeData(evc_ArrayId &Data, int32 numints) {   
  //Warning, this deallocates first. All data will be lost   
  Data.Allocate(TRUE); //the TRUE arg enables multisite.    
  Data.SetNumDimensions(1); //Only need a 1 dimensional array   
  Data.SetNumPoints(numints);   
  Data.SetDataType(EXPR_INTEGER);   
  Data.SetIndexType(EXPR_INTEGER);   
  int32 len = Data.GetNumPoints() ; //Gets dimension 0   
  ev_ArrayInt *int_arr = Data.GetIntArray (); //Defaults to site 1   
  if (len < numints || int_arr == NULL)    
     return FALSE;   
  return TRUE;   
}   
   
static void join4vecs(int32 *vec, int32 &tmpint) {   
  tmpint = 0;   
  for (int ii = 0; ii < 4; ii++) tmpint |= (vec[ii] &0x000000ff) << ((3-ii)*8);   
}   
static void split8vecs(int32 *vec, int32 &tmpint) {   
  for (int ii = 0; ii < 8; ii++) vec[ii] = (tmpint >> (ii*4)) & 0x0000000f;   
}   
static void join8vecs(int32 *vec, int32 &tmpint) {   
  tmpint = 0;   
  for (int ii = 0; ii < 8; ii++) tmpint |= (vec[ii] &0x0000000f) << (ii*4);   
}   
   
boolean EVe_GetLabelInfo( int32 ThreadNum, int32 RowInThread, const char *& PatternName,    
      int32 &PatternAddress, int32 &PatternSize, int32 &PatternCount) {   
   
  char LocalErrStr[2048];     
     
  if (ThreadNum > EVt_NUMBER_OF_PATTERN_STOPS ) {   
    EVm_error("EVe_GetLabelInfo() - Invalid ThreadNum passed.   \n", __FILE__, __LINE__);   
    return FALSE;   
  }   
   
  if (RowInThread < 0) {   
    EVm_error("EVe_GetLabelInfo() - Invalid RowInThread passed.   \n", __FILE__, __LINE__);   
    return FALSE;   
  }   
   
  PatternAddress = PatternSize = PatternCount = -1;   
  EVO_TIPattern* pat_LV = NULL ;   
  EVO_PSeq*      PSeq ;   
  const char * buff;   
   
  //setup_execute_patterns(ThreadNum, ev_MinorId::NIL, __FILE__ , __LINE__);    
   
  PSeq = EV_CURTP->GetActivePSeq();   
  if (PSeq!=NULL) {   
    buff = PSeq->GetThreadName(ThreadNum);   
    evc_Thread  thrd(EV_NS(buff));   
    if (&thrd != NULL) {   
      if (thrd.InDVMMode()){   
        sprintf(LocalErrStr,"EVe_GetLabelInfo() - thread %d, but it is in DVM mode.\n",ThreadNum);   
        EVm_error(LocalErrStr, __FILE__, __LINE__);   
        return FALSE;   
      }   
      if (RowInThread > thrd.GetNumExecPatterns()) {   
        sprintf(LocalErrStr,"EVe_GetLabelInfo() - thread %d, doesn't contain a pattern at RowInThread %d.\n",ThreadNum, RowInThread);   
        EVm_error(LocalErrStr, __FILE__, __LINE__);   
        return FALSE;   
      }   
      PatternName = thrd.GetExecPatName(RowInThread); //get the name of pattern in requested row.   
      EVO_TIPattern *MyTIPat = (EVO_TIPattern *) TR_FindSymbol(EV_NS(PatternName), EV_TI_PATTERN);     
      if (MyTIPat != NULL)  {     
        PatternLV* LVPat = MyTIPat->GetLoadVariation ();  //Gets currently active Load variation   
        if (LVPat != NULL) {   
           PatternAddress = LVPat->GetPhysicalAddr();   
	   PatternSize = LVPat->GetPatternSize();   
	   PatternCount = LVPat->GetPatternCount();   
        } else {   
          sprintf(LocalErrStr, "EVe_GetLabelInfo() - Couldn't get Pattern Load Variation for %s.\n", EV_NS(PatternName));   
          EVm_error( LocalErrStr, __FILE__, __LINE__);   
          return FALSE;   
        } //LVPat = NULL   
      } else {    
          sprintf(LocalErrStr,"EVe_GetLabelInfo() Couldn't find the pattern: %s \n"   
          "in shared memory.\n", EV_NS(buff));   
          EVm_error(LocalErrStr, __FILE__, __LINE__);   
          return FALSE;   
      } //MyTIPat == NULL   
    } //if thrd   
  } //if PSeq   
    
  return (TRUE);//get the name of pattern in requested row.   
}   
   
boolean EVe_GetLabelInfo( int32 ThreadNum, int32 RowInThread, const char * StartLabel,  const char *& PatternName,    
      int32 &PatternAddress, int32 &PatternSize, int32 &PatternCount, int32 &labelAddrInPattern,    
      int32 &labelCountInPattern, int32 &labelCountInThread ) {    
   
  char LocalErrStr[2048];     
     
  if (ThreadNum > EVt_NUMBER_OF_PATTERN_STOPS ) {   
    EVm_error("EVe_GetLabelInfo() - Invalid ThreadNum passed.   \n", __FILE__, __LINE__);   
    return FALSE;   
  }   
  if (StartLabel == NULL || strlen(StartLabel) < 1 ) {   
    EVm_error("EVe_GetLabelInfo() - Invalid StartLabel passed.   \n", __FILE__, __LINE__);   
    return FALSE;   
  }   
   
   
  PatternAddress = PatternSize = PatternCount = -1;   
  labelCountInPattern = labelCountInPattern = labelCountInThread = -1;   
  EVO_TIPattern* pat_LV = NULL ;   
  EVO_PSeq*      PSeq ;   
  char  buff[BUFSIZE];   
     
  //setup_execute_patterns(ThreadNum, ev_MinorId::NIL, __FILE__ , __LINE__);    
   
  PSeq = EV_CURTP->GetActivePSeq();   
  if (PSeq!=NULL) {   
    strcpy(buff,EV_NS(PSeq->GetThreadName(ThreadNum)));   
    evc_Thread  thrd(buff);   
    if (&thrd != NULL) {   
      if (thrd.InDVMMode()){   
        sprintf(LocalErrStr,"EVe_GetLabelInfo() - found thread %d, but it is in DVM mode.\n",ThreadNum);   
        EVm_error(LocalErrStr, __FILE__, __LINE__);   
        return FALSE;   
      }   
      if (RowInThread > thrd.GetNumExecPatterns()) {   
        sprintf(LocalErrStr,"EVe_GetLabelInfo() - found thread %d, but it doesn't contain pattern at row %d.\n",ThreadNum, RowInThread);   
        EVm_error(LocalErrStr, __FILE__, __LINE__);   
        return FALSE;   
      }   
      PatternName = thrd.GetExecPatName(RowInThread); //get the name of pattern in requested row.   
      EVO_TIPattern *MyTIPat = (EVO_TIPattern *) TR_FindSymbol(EV_NS(PatternName), EV_TI_PATTERN);     
      if (MyTIPat != NULL)  {     
        PatternLV* LVPat = MyTIPat->GetLoadVariation ();  //Gets currently active Load variation   
        if (LVPat != NULL) {   
           PatternAddress = LVPat->GetPhysicalAddr();   
	   PatternSize = LVPat->GetPatternSize();   
	   PatternCount = LVPat->GetPatternCount();   
           int32  end_addr,end_count,lstats;  //temporary local vars   
           if ( LVPat->GetLabelInfo (StartLabel,labelAddrInPattern,labelCountInPattern, end_addr,end_count,lstats) < 0){   
             sprintf(LocalErrStr,"EVe_GetLabelInfo() - Couldn't find Label: %s in thread %d of "   
               "active patternSequence.\n", EV_NS(StartLabel), ThreadNum);   
             EVm_error(LocalErrStr, __FILE__, __LINE__);   
             return FALSE;   
           }    
        } else {   
          sprintf(LocalErrStr, "EVe_GetLabelInfo() - Couldn't get Pattern Load Variation for %s.\n", EV_NS(PatternName));   
          EVm_error( LocalErrStr, __FILE__, __LINE__);   
          return FALSE;   
        } //LVPat = NULL   
      } else {    
          sprintf(LocalErrStr,"EVe_GetLabelInfo() Couldn't find the pattern: %s "   
          "in shared memory.\n", EV_NS(buff));   
          EVm_error(LocalErrStr, __FILE__, __LINE__);   
          return FALSE;   
      } //MyTIPat == NULL   
   
      //Now Try to calculate labelCountInThread   
      labelCountInThread = 0;   
      int32 numRowsInThread = thrd.GetNumExecPatterns();   
      for (int ii = 0; ii < numRowsInThread && ii < RowInThread; ii++) {   
        strcpy(buff,EV_NS(thrd.GetExecPatName(ii)));//get the name of pattern in requested row.   
        MyTIPat = (EVO_TIPattern *) TR_FindSymbol(buff, EV_TI_PATTERN);     
        if (MyTIPat == NULL) {      
          labelCountInThread = -1;   
          return TRUE;   
        }   
        PatternLV* LVPat = MyTIPat->GetLoadVariation ();             
        if (LVPat == NULL) {      
          labelCountInThread = -1;   
          return TRUE;   
        }   
        labelCountInThread +=  LVPat->GetPatternCount();   
      }   
                                          
      labelCountInThread+=labelCountInPattern;   
   
    } //if thrd   
  } //if PSeq   
    
  return (TRUE);//get the name of pattern in requested row.   
}   
   
//This function only valid in this file.   
boolean EVe_ResponseDataReceive(int32 thread, int32 StartCycle, int32 NumCycles, evc_Pgid Pins, evc_ArrayId &Data, int32 &BitsCollected) {   
   
  char TIerrmsg[2048];   
  BitsCollected = 0;   
   
  //if (!tr_sp->hwp_to_hw) //In simulator   
  //    return TRUE;   
   
  if (&Data == NULL || !Data.IsValid()) {   
    EVm_error("Invalid data array passed.   \n", __FILE__, __LINE__);   
    return FALSE;   
  }   
   
  if ( EVm_invalid_pattern_index((const int)thread, TRUE,__FILE__,__LINE__)) {  //These funcs from tm_globals.h   
    sprintf(TIerrmsg, "Invalid pattern thread ( %d ) passed\n",   thread);   
    EVm_error( TIerrmsg, __FILE__, __LINE__);   
    return FALSE;   
  }   
     
  if ((Pins.NumPins() < 1)) {   
    EVm_error("Improper Pin Group was passed in.  Couldn't find any pins in group.\n" , __FILE__, __LINE__);   
    return FALSE;   
  }   
   
  //Feature: If StartCycle is TR_NO_INT, Assume last cycle in pattern and only the last cycle.   
  if (StartCycle == TR_NO_INT) NumCycles = 1;    
   
  //Make sure the storage data array is big enough. It's also sized for number of enabled sites.   
  int32 numints = (Pins.NumPins() * ((NumCycles + 31) >> 5));    
  if(PresizeData(Data, numints) == FALSE) {   
    EVm_error("Couldn't allocate the Data array.\n" , __FILE__, __LINE__);   
    return FALSE;   
  }   
     
  // etic_test_patterns will print pattern failure to dataviewer - not recommended.   
  execute_patterns(thread, TRUE, "Step to failing vector", __FILE__, __LINE__);   
   
  //execute pattern sets these values.  cache them for resetting before leaving.   
#if defined (VX4)   
  int32 cached_segenable = read_int((reg_names)SEGEN, "Read Enabled Segments", __FILE__, __LINE__);   
#endif   
  ev_SiteInfo  cached_sites = EVs_ACTIVE_SITES;    
   
  //For each site...   
  ev_SiteIterator EVs_ActiveIter(&EVs_ACTIVE_SITES);    
  for (ev_SiteNumber Site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); Site = EVs_ActiveIter.Next()) {   
    set_active_sites(Site, __FILE__, __LINE__, "Site_setup");   
     
    ZapData(Site, Data, numints); //Clear Data Array.     
   
    //For each pin...   
    for (int pinnumber = 0; pinnumber < Pins.NumPins(); pinnumber++) {   
      evc_Pgid pin = EVt_next_pin(Pins, pinnumber);  //read_int for pin level registers requires evc_Pgid.     
	   
#if defined (VX4)   
        
      // SKPY ask MARK....  affects global register reads, pin/board reads? both?   
      //Get the Pin's SEGID, set the SEGEN for this SEGID, so that all further register reads corresond to this segment   
      ev_multi_int seg = read_int((reg_names)SEGID, pin, "Read SegmentID for PEC", __FILE__, __LINE__);   
      write_int((reg_names)SEGEN, (0x10000 | (0x1<<seg[Site])), "Write SegmentID for PEC", __FILE__, __LINE__);   
   
    
      //Get the log mode and fault onany logmode other that LOGA or LOGD   
      int32 LogModeReg = read_int((reg_names)PMDG, "Read log mode", __FILE__, __LINE__);   
      int32 LogMode = (0x1f00 & LogModeReg);  //Filter out only logmode   
      if ( ! (LogMode == EVr_DNT_DLOGA || LogMode ==  EVr_DNT_DLOGD) ) {    
         sprintf(TIerrmsg, "Pattern thread ( %d ) put the tester in an unsupported Log mode.\n"   
           "Dpro modes, per-pin flmy modes, DVM, and High Frequency modes are not Supported.\n",   thread);   
         EVm_error( TIerrmsg, __FILE__, __LINE__);   
         return(PARAM_FAIL);   
      }   
   
      //Fault on DVM and HFM modes   
      if ( LogModeReg & 0x40 ) {    
         sprintf(TIerrmsg, "Fail Pin ( %d ) was run in a segment that is set to "   
           "a high frequency or DVM mode\n",   thread);   
         EVm_error( TIerrmsg, __FILE__, __LINE__);   
         return(PARAM_FAIL);   
      }   
   
      //Get the number of cycles in the last thread run. use TSTCA because There may be multiple    
      //patterns in thread.  Fault if on tester and request exceeds cyles in pat.   
      int32 numcyclesinpat =  read_int((reg_names)TSTCA, "Read test count", __FILE__, __LINE__);   
      if (StartCycle == TR_NO_INT) StartCycle = numcyclesinpat-1;    
      if ((EVt_CONNECTED_TO_TESTER) && (StartCycle + (NumCycles-1)) > numcyclesinpat) {   
         sprintf(TIerrmsg, "Request for fails goes beyond the end of pattern.\n"   
         "User requested %d Cycles of failing information starting at Cycle %d,\n"     
         "and ending at Cycle %d.  Current pattern thread (%d) has %d cycles in it.\n"     
         "WARNING:  Setting breakpoint and debugging this pattern can throw off the\n"    
         "Cycles count.  When debugging is complete, re-run without breakpoint.\n" ,    
         NumCycles, StartCycle, (StartCycle + (NumCycles-1)), thread,  numcyclesinpat);   
         EVm_error( TIerrmsg, __FILE__, __LINE__);   
         return FALSE;   
      }   
   
      if (!(EVt_CONNECTED_TO_TESTER))   //BitsCollected needs to be set properly.  Don't risk register reads if in sim.   
	     for (int cycle = 0; cycle < NumCycles; cycle++, BitsCollected++) ;   
      else if ( !(LogModeReg & EVr_DNT_FAIL_ONLY_MODE) && !(LogModeReg & EVr_DNT_LOG_WRAP_OFF)) {    
   
	    for (int cycle = 0; cycle < NumCycles; cycle++, BitsCollected++) {   
	        write_int((reg_names)LGPTR, (StartCycle+cycle), "Set Log pointer", __FILE__, __LINE__);   
	        ev_multi_int DataWord  = read_int((reg_names)FAILSD8, pin, "Read Log, 8 channels", __FILE__, __LINE__);     
            int32 shiftval = (pin.GetTCNum(Site) & 0x7) << 2;  // eight channels per DataWord.  Starting at chan div eight at right.    
	        int32 fail = (DataWord[Site] >> shiftval) & 0x0f;   // Independent of LOGA, or LOGD mode, at least one of these 4 bits will be set   
   
	        SetIntArrValue(Site, Data, pinnumber, cycle, NumCycles, (fail) ? 1 : 0);   
        }   
   
      } else if (LogModeReg & EVr_DNT_FAIL_ONLY_MODE) {   
   
        int32 logpointer = 0;   
        ev_multi_int MaxFail = read_int((reg_names)BFCNT, pin, "Read board fail count", __FILE__, __LINE__);   
        write_int((reg_names)LGPTR, logpointer, "Set Log pointer", __FILE__, __LINE__); //Set pointer to first fail   
        ev_multi_int failcycle  = read_int((reg_names)FCNTLD, pin, "Read Fail cycle at Log pointer", __FILE__, __LINE__);     
           
            
        for (int cycle = 0;  (cycle < NumCycles) && (logpointer<=MaxFail[Site]); cycle++, BitsCollected++) {   
          if (failcycle[Site] == (StartCycle + cycle + 1))  {   
            //Could have been any of 16 pins on this board that set the fail on this cycle.  Have to cross check with FAILSD8   
            ev_multi_int DataWord  = read_int((reg_names)FAILSD8, pin, "Read Log, 8 channels", __FILE__, __LINE__);     
            int32 shiftval = (pin.GetTCNum(Site) & 0x7) << 2;  // eight channels per DataWord.  Starting at chan div eight at right.   
            int32 fail = (DataWord[Site] >> shiftval) & 0x0f;   //Independent of LOGA, or LOGD mode, at least one of these 4 bits will be set    
   
	        SetIntArrValue(Site, Data, pinnumber, cycle, NumCycles, (fail) ? 1 : 0);   
   
            write_int((reg_names)LGPTR, ++logpointer, "Set Log pointer", __FILE__, __LINE__); //Set pointer to next fail   
            failcycle  = read_int((reg_names)FCNTLD, pin, "Read Fail cycle at Log pointer", __FILE__, __LINE__);     
          }   
        } //for cycle   
      } //fail_only mode           
   
#endif   
#if defined(VX250) || defined(VX500)   
   
   
      //Fault on DVM modes   
      int32 execute_mode =  read_int((reg_names)EXECMODE, "Read execute mode", __FILE__, __LINE__);   
      if (execute_mode & 0x00000001) {   
        sprintf(TIerrmsg, "Pattern thread ( %d ) put the tester in an unsupported Log mode.\n"   
           "DVM modes are not Supported.\n",   thread);   
        EVm_error( TIerrmsg, __FILE__, __LINE__);   
        return FALSE;   
      }   
   
      //Get the number of cycles in the last pattern run. Fault if on tester and request exceeds ccyles in pat   
      int32 numcyclesinpat =  read_int((reg_names)TSTCA, "Read test count", __FILE__, __LINE__);   
      if (StartCycle == TR_NO_INT) StartCycle = numcyclesinpat-1;    
      if ((EVt_CONNECTED_TO_TESTER) && (StartCycle + (NumCycles-1)) > numcyclesinpat) {   
         sprintf(TIerrmsg, "Request for fails goes beyond the end of pattern.\n"   
         "User requested %d Cycles of failing information starting at Cycle %d,\n"     
         "and ending at Cycle %d.  Current pattern thread (%d) has %d cycles in it.\n"     
         "WARNING:  Setting breakpoint and debugging this pattern can throw off the\n"    
         "Cycles count.  When debugging is complete, re-run without breakpoint.\n" ,    
         NumCycles, StartCycle, (StartCycle + (NumCycles-1)), thread,  numcyclesinpat);   
         EVm_error( TIerrmsg, __FILE__, __LINE__);   
        return FALSE;   
      }   
   
      //Write log pointer, Read it back and make sure we set it properly.  If it's good, save it.   
      write_int((reg_names)FALOGP, pin, StartCycle , "Write Fail Log pointer", __FILE__, __LINE__);    
      ev_multi_int PatternPointer = read_int((reg_names)FALOGP, pin, "Read Fail Log Pointer", __FILE__, __LINE__);   
      
      if (!(EVt_CONNECTED_TO_TESTER))   //BitsCollected needs to be set properly.  Don't risk register reads if in sim.   
	   for (int cycle = 0; cycle < NumCycles; cycle++, BitsCollected++) ;   
       else {   
        int32 vec[8], bit, ii;   
        for (bit = 0 , ii = StartCycle ; bit < NumCycles ; bit++, ii++, BitsCollected++) {    
          if(bit == 0 || (ii & 0x7) == 0 ) { //Eight bits of data are read at a time   
            write_int((reg_names)FALOGP, pin, PatternPointer[Site] , "Write Fail Log pointer", __FILE__, __LINE__);    
            ev_multi_int PinData = read_int((reg_names)FALOGD, pin, "Read Fail Log", __FILE__, __LINE__);   
            PatternPointer[Site] += 8;   
            split8vecs(vec,PinData[Site]);   
          }   
   
          // 0x00000002 checks for CT2 strobes for most cases;    
          // 0x00000003 checks for CT1 and CT2 strobes in window strobes.    
          int32 fail = (vec[ii&0x7] & 0x00000003);     
          SetIntArrValue(Site, Data, pinnumber, bit, NumCycles, (fail) ? 1 : 0);   
        } // for cycle   
      } //else   
	      
#endif   
    } //for pinnumber    
  } //for site   
   
    //Reset to cached values before leaving    
#if defined (VX4)   
    write_int((reg_names)SEGEN, (0x10000 | cached_segenable), "Set RLM pointer", __FILE__, __LINE__);   
#endif   
    set_active_sites(cached_sites, __FILE__, __LINE__, "Site_setup"); 
return TRUE;  
}   
   
   
//Returns pin's position in the signalheader.     
int32 FindPinInSHeader(EV_HeaderId HId, evc_Pgid pin, char * SingleVec)    
{     
     
  if ((!pin.Valid()) || (!pin.IsPin()) || (!HId.Valid()) )    
    return -1;   
   
  int32 sig,charac;    
  const char * PinName = pin.GetName();    
  if ((PinName != NULL) && (strlen(PinName) > 0)) {   
    const EVO_SignalHeader * SH =  HId.GetHeader();    
    if  (SH != NULL) {   
      int32 NumSig = SH->GetNumSignals();    
      int32 length = strlen(SingleVec);   
      for (sig = 0 , charac = 0; (sig < NumSig) && (charac < length); sig++, charac++) {   
        while (SingleVec[charac] == ' ') charac++;   
        const char * pinname = SH->GetSignalName(sig);    
        if ((pinname != NULL) && (strlen(pinname) > 0))    
          if (strcmp(PinName, pinname) == 0)   
            return charac;   
      } //for sig   
    } //if SH   
  } //if PinName   
 return -1;    
}   
   
//Returns TRUE if the AliasChar is valid for pin   
boolean (ValidAliasCharacter(char ** WFTRef, char AliasChar, evc_Pgid pin))    
{   
   if (WFTRef != NULL) {     
     printf(" Alias %c exists in pin %s\n", AliasChar, pin.GetName());   
     return TRUE;   
   }   
   return FALSE;   
}   
   
   
   
/*      
Data Format: EV_string = single-site array of chars   
 <-NumPins->    
"0101000LHLL  <--StartVector    
 0101111LHLL   
 0101001LLLL      //One long, continuous string of 0,1,L,H   
 0101001LHHH   
 0101110LHHL   
 0101001LHLH" <--EndVector   
*/   
   
// WARNING: This is intended to go into an etic.    The methodologies used in this function   
// Are ONLY intended to be used inside of enVIsion.  They can and will change without notice.   
   
boolean EVe_UpdateVectors( const char * PatName, int32 StartVector, int32 NumVectors, evc_Pgid Pins,     
    EV_String &Data, int32 &BitsUpdated , int32 ReferenceVector  )    
{   
   
  char TIerrmsg[2048];   
  BitsUpdated = -1;   
   
  //if (!tr_sp->hwp_to_hw) //In simulator   
    //return TRUE;   
   
  if (&Data == NULL || Data.isEmpty()) {   
    EVm_error("Invalid data array passed.   \n", __FILE__, __LINE__);   
    return FALSE;   
  }   
   
  EVO_TIPattern *tiPat = (EVO_TIPattern *)TR_FindSymbol (EV_NS(PatName), EV_TI_PATTERN);   
  if (tiPat == NULL) {   
    sprintf(TIerrmsg, "Invalid pattern name (%s) passed.\n", EV_NS(PatName));   
    EVm_error( TIerrmsg, __FILE__, __LINE__);   
    return FALSE;   
  }   
   
#if defined (VX4)   
  if (tiPat->GetNumSegments() != 1) {   
    sprintf(TIerrmsg, "Sorry Efuse pattern %s may not have more than one segment.\n", EV_NS(PatName));   
    EVm_error( TIerrmsg, __FILE__, __LINE__);   
    return FALSE;   
  }   
   
#endif   
   
  int32 segid = 0; //verified single segment on VX4 (IE segid=0).  No segments in VX250/VX500 (IE segid=0)   
  unsigned32 ExecuteModes = tiPat->GetExecModesUsed(segid);   
  if ((ExecuteModes & 0x1) != 1) { //ExecModesUsed() returns a bit for all the DVM and HFM modes used.   
    sprintf(TIerrmsg, "Sorry Efuse pattern %s did not have a SVM pattern compiled.\n", EV_NS(PatName));   
    EVm_error( TIerrmsg, __FILE__, __LINE__);   
    return FALSE;   
  }   
   
  PatternLV* LVPat = tiPat->GetLoadVariation();   
  if (LVPat == NULL) {   
    sprintf(TIerrmsg, "Couldn't get Pattern Load Variation for %s.\n", EV_NS(PatName));   
    EVm_error( TIerrmsg, __FILE__, __LINE__);   
    return FALSE;   
  }   
   
  //Check StartVector.  If ((StartVector + NumVectors) > LVPat->GetPatternSize()),    
  //we will simply will write to end of the pattern and stop.    
  if (StartVector == TR_NO_INT) {     
     StartVector = LVPat->GetPatternSize();   
     NumVectors = 1;   
  } else if ((StartVector < 0) || (StartVector > LVPat->GetPatternSize())) {    
    sprintf(TIerrmsg, "Invalid StartVector ( %d ) passed in.  Pattern %s has %d Vectors.\n",   
        StartVector, EV_NS(PatName), LVPat->GetPatternSize() );   
    EVm_error( TIerrmsg, __FILE__, __LINE__);   
    return FALSE;   
  }    
   
  //Check Reference Vector   
  if (ReferenceVector == TR_NO_INT)    
    ReferenceVector = 0;   
  else if ((ReferenceVector < 0) || ((ReferenceVector + 2)> LVPat->GetPatternSize())) {   
    sprintf(TIerrmsg, "Invalid ReferenceVector ( %d ) passed in.  Pattern %s has %d Vectors.\n",   
        ReferenceVector, EV_NS(PatName), LVPat->GetPatternSize() );   
    EVm_error( TIerrmsg, __FILE__, __LINE__);   
    return FALSE;   
  }   
   
  //Check the validity of the data.     
  if (Data.length() != Pins.NumPins() * NumVectors) {   
    sprintf(TIerrmsg, " Data passed should be a string of ( %d ) chars, equal "   
       "to NumPins * NumVectors.  The one passed in has ( %d ) chars.\n",  Pins.NumPins() * NumVectors, Data.length());   
    EVm_error( TIerrmsg, __FILE__, __LINE__);   
    return FALSE;   
  }   
   
  /**** Before we modify anything, we need to verify that the Data Passed in can safely be applied to the vectors.***/   
  /**** We need to verify that the data consists of allowed alias characters.  Then we need to check that every   ***/   
  /**** pin in 'Pins' is actually in the pattern.  Then we need to get the alias character for ones and zeros     ***/   
  /**** From the reference verctor.  This guarantees that the aliases exist in the WFT.                           ***/   
   
  //Check Data string for default alias chars   
  const char *data = Data.getSafeString();   
  if ( strcspn(data, ALLOWED_TOKENS) != 0) {    
    sprintf(TIerrmsg, " Data passed should have only the following characters: %s.\n", ALLOWED_TOKENS);   
    EVm_error( TIerrmsg, __FILE__, __LINE__);   
    return FALSE;   
  }   
   
   
  char VecBuff[BIGBUFSIZE], ColorBuff[BIGBUFSIZE];   
  char OnesVecBuff[BIGBUFSIZE], ZerosVecBuff[BIGBUFSIZE];   
  char **WFTRef = NULL; EV_HeaderId HId;   
   
  //Cache the Vector used to indicate Zeros aliases.    
  if ((LVPat->GetVectorData(ReferenceVector, ZerosVecBuff, BIGBUFSIZE,    
       (const char **)&WFTRef, HId, ColorBuff)) != 0) {   
    sprintf(TIerrmsg, "Couldn't get vector data for first Reference vector (vector %d in pattern %s).\n",    
            ReferenceVector, EV_NS(PatName));   
    EVm_error( TIerrmsg, __FILE__, __LINE__);   
    return FALSE;   
  }   
  //Cache the Vector used to indicate Ones aliases.    
  if ((LVPat->GetVectorData(ReferenceVector + 2, OnesVecBuff, BIGBUFSIZE,   
       (const char **)&WFTRef, HId, ColorBuff)) != 0) {   
    sprintf(TIerrmsg, "Couldn't get vector data for second Reference vector (vector %d in pattern %s).\n",    
            ReferenceVector + 2, EV_NS(PatName));   
    EVm_error( TIerrmsg, __FILE__, __LINE__);   
    return FALSE;   
  }   
   
  //Cache the column locations of the pins in Pins   
  int32 NumPins = Pins.NumPins() ;   
  VIntArray PinInfo(-1,1,NumPins);   
      
  for (int pinnum= 0; pinnum< NumPins; pinnum++) {   
    evc_Pgid pin = EVt_next_pin(Pins, pinnum);     
    PinInfo[pinnum] = FindPinInSHeader(HId, pin, ZerosVecBuff); //Retuns -1 if pin is not found   
    if (PinInfo[pinnum] < 0)  {   
      sprintf(TIerrmsg, "Could't find pin %s in the Signal header for pattern %s.\n", EV_NS(pin.GetName()), EV_NS(PatName));   
      EVm_error( TIerrmsg, __FILE__, __LINE__);   
      return FALSE;   
    }   
  }   
   
  //Start editing the pattern   
  LVPat -> OpenSession ();   
   
  BitsUpdated = 0; //Need to initialize to zero here for counting.   
  //For each vector, For each pin...   
  for (int32 vector = 0  ; (vector < NumVectors) &&  ((vector+StartVector) < LVPat->GetPatternSize()); vector ++) {   
    if (LVPat->GetVectorData(StartVector+vector, VecBuff,BIGBUFSIZE , (const char **)&WFTRef, HId, ColorBuff) == 0) {   
      int pinnumber = 0;   
      for (pinnumber = 0; pinnumber < Pins.NumPins(); pinnumber++) {   
        int vindex = PinInfo[pinnumber];   
        int dindex = (vector*NumPins)+pinnumber;   
        if (data[dindex] == '1' || data[dindex] == 'H')    
          VecBuff[vindex] = OnesVecBuff[vindex];   
        else    
          VecBuff[vindex] = ZerosVecBuff[vindex];   
      } //for pinnumber   
      if (LVPat->ChangeVectorData(StartVector+vector, VecBuff, HId) == 0)    
        BitsUpdated+= pinnumber;   
    } //if valid vector   
  } //for vector   
      
  //Stop editing the pattern   
  LVPat -> VectorOperationsComplete ();   
   
  return TRUE;   
}   
   
//Overloaded function, resolves StartLabel into StartVector and Thread/PatternInThread to pattern name   
boolean EVe_UpdateVectors( int32 ThreadNum, int32 PatternInThread, const char * StartLabel, int32 NumVectors, evc_Pgid Pins, EV_String &Data,    
        int32 &BitsUpdated, int32 ReferenceVector) {   
   
  char PattName[BUFSIZE];   
  const char * PatternName = NULL;   
  int32 PatternAddress, PatternSize, PatternCount;    
  int32 label_addr, label_count, label_count_in_thread;    
   
  EVe_GetLabelInfo(ThreadNum, PatternInThread, StartLabel, PatternName, PatternAddress, PatternSize,    
                             PatternCount, label_addr, label_count, label_count_in_thread);    
  if (PatternName == NULL)    
    return FALSE;  //GetLabelInfo prints enough errors   
    
  strncpy(PattName, PatternName, BUFSIZE);   
   
  if (EVe_UpdateVectors(PattName, label_addr, NumVectors, Pins, Data, BitsUpdated, ReferenceVector) == FALSE)   
    return FALSE; //EVe_UpdateVectors prints enough errors   
   
  return TRUE;  //If we got this far....   
}   
   
   
// END STANDALONE FUNCTIONS   *********************************************   
   
   
// BEGIN CLASS DEFINITIONS     ********************************************   
   
// class FuseFarmRowImage *************************************************   
   
//Constructor  - clears itself   
FuseFarmRowImage::   
FuseFarmRowImage() : ReadProtect(FALSE),WriteProtect(FALSE),Parity(0), RowNum(-1)   
{ for (int ii=0;ii<MAXWORDS;ii++) Word[ii]=0;    
}   
   
//Construct with row number    
FuseFarmRowImage::   
FuseFarmRowImage(int32 row) : ReadProtect(FALSE),WriteProtect(FALSE),Parity(0), RowNum(-1)   
{ for (int ii=0;ii<MAXWORDS;ii++) Word[ii]=0;    
  SetRowNum(row);   
}   
   
//overload the [] operator to return a safe element.   
unsigned32 &FuseFarmRowImage::   
operator [] (int word)    
{   
  //Return a safe value;   
  if (word < 0)   
    return Word[0];   
  if (word > MAXWORDS)   
    return Word[MAXWORDS-1];   
  return Word[word];   
}   
   
//overload the = operator to copy.   
FuseFarmRowImage &FuseFarmRowImage::   
operator = (const FuseFarmRowImage &other)    
{   
  if (&other != NULL) {   
    for (int ii=0;ii<MAXWORDS;ii++)    
      Word[ii]=other.Word[ii];    
    ReadProtect = other.ReadProtect;   
    WriteProtect = other.WriteProtect;   
    Parity = other.Parity;   
    RowNum = other.RowNum;   
  }   
  return *this;   
}   
   
//Calculate number of fuses to be blown.   
int32 FuseFarmRowImage::   
NumberOfFuse(boolean incPBits) {   
  int32 NumberOfFusesProgramed =0;   
  int ii;   
  for ( ii=0;ii<MAXWORDS;ii++) {   
    for (int jj= 0; jj < 32; jj++)   
      if(Word[ii] >> (31-jj) & 0x00000001 == 1) {NumberOfFusesProgramed++;}   
  }   
  if (incPBits) {    
    NumberOfFusesProgramed+= (int)ReadProtect + (int)WriteProtect;   
    for (int jj= 0; jj < NUMPARITYBITS ; jj++)   
      if(Word[ii] >> (31-jj) & 0x00000001 == 1) {NumberOfFusesProgramed++;}   
  }   
    
  return NumberOfFusesProgramed;   
   
}   
   
//Write to image with intarray   
void FuseFarmRowImage::   
Write(unsigned32 *intarray, unsigned32 numwords) {   
  if (numwords <= MAXWORDS)   
   for (int ii=0;ii<numwords;ii++)   
     Word[ii]=intarray[ii];   
}   
   
//Read image to intarray   
void FuseFarmRowImage::   
Read(unsigned32 *intarray, unsigned32 numwords) {   
  if (numwords <= MAXWORDS)   
   for (int ii=0;ii<numwords;ii++)   
     intarray[ii]=Word[ii];   
}   
   
//Set all words of image to int   
void FuseFarmRowImage::   
Set(unsigned32 intval) {   
  for (int ii=0;ii<MAXWORDS;ii++)   
    Word[ii]=intval;   
}   
   
//Flip the bitorder of the image   
void FuseFarmRowImage::   
Flip() {   
  int32 other[MAXWORDS];   
  int ii=0;   
  for (ii=0;ii<MAXWORDS;ii++) {   
    other[MAXWORDS-ii-1]=0;   
    for (int jj=0;jj<32;jj++)   
      other[MAXWORDS-ii-1] |= ((Word[ii] & (0x80000000 >> jj)) << (31-jj));   
  }   
  for (ii=0;ii<MAXWORDS;ii++)   
    Word[ii]=other[ii];   
}   
   
void FuseFarmRowImage::   
FlipString (char * str) {   
  if (str == NULL)    
    return ;   
  int32 len = strlen(str);   
  char *tmpstr = new char[len+2];   
  int32 ii;   
  for (ii = 0; ii < len; ii++)   
    tmpstr[ii] = str[len-ii-1]; //Careful not include null terminate   
  tmpstr[ii] = '\0'; //Null terminate string   
  strcpy(str,tmpstr); //copy it back   
  delete[] tmpstr;    
  return ;   
}   
   
//Get Non-data bits   
void FuseFarmRowImage::   
GetProtectBits(boolean& RP_bit,boolean& WP_bit,int& parity) {   
  RP_bit = ReadProtect;   
  WP_bit = WriteProtect;   
  parity = Parity;   
}     
   
//Set Non-data bits   
void FuseFarmRowImage::   
SetProtectBits(boolean RP_bit, boolean WP_bit, int32 parity) {   
  ReadProtect = RP_bit;    
  WriteProtect = WP_bit;   
  if (Parity > -1)   
    Parity=parity;   
}		                
    
//Set the FROM row that this image represents.   
void FuseFarmRowImage::   
SetRowNum(int32 row) {    
  RowNum = (row<0) ? 0:row;                
  RowNum = (RowNum>MAXROWSINBLOCK) ? MAXROWSINBLOCK:RowNum;    
}   
   
//Print Image in hex to screen W/ header   
//Result =  'Header: LSB -> MSB'    
void FuseFarmRowImage::   
Print(const char * hdr) {   
  if (hdr != NULL)    
     fprintf(stdout,"%s:\t", hdr);   
  for (int ii=0;ii<MAXWORDS;ii++) {   
    for (int jj=0;jj<32;jj++)    
      fprintf(stdout,"%1x", ((Word[ii] >> (31-jj)) & 0x0000000000000001));   
    fprintf(stdout,"-");   
  }   
  fprintf(stdout,"\n");   
}   
   
//Print Image in hex to screen W/ header   
//Result 'MSB->LSB'   
void FuseFarmRowImage::   
PrintToHexStr(char * str, const char * hdr) {   
  char buff[10];   
  sprintf(buff,"%x", Word[MAXWORDS-1]);   
   
  //Start it properly   
  if (hdr != NULL)     
    sprintf(str,"%s: %s", hdr, buff);      
  else    
    strcpy(str, buff);   
     
  for (int ii=1;ii<MAXWORDS;ii++) {   
    strcat(str,"-");   
    sprintf(buff,"%x", Word[MAXWORDS-1-ii]);   
    strcat(str,buff);   
  }   
}   
   
//Print Image in hex to screen W/ header   
//Result =  'Header: LSB -> MSB'    
void FuseFarmRowImage::   
PrintToStr(char * str, const char * hdr) {   
   if (str== NULL ) return;   
   char buff[4];   
   
   if (hdr != NULL)   
     sprintf(str,"\'%s: ", hdr);   
   else    
     sprintf(str,"\'");   
         
   for (int ii=0;ii<MAXWORDS;ii++) {   
     for (int jj=0;jj<32;jj++) {   
	sprintf(buff,"%1x", ((Word[ii] >> (31-jj)) & 0x0000000000000001));   
	strcat(str,buff);  //NOTE - By nature of strcat, we're inverting bit order   
     }   
     strcat(str,"-");   
   }   
   strcat(str,"\'");   
}   
   
//Print Image in binary to str using ZeroChar and OneChar   
//Result =  'LSB -> MSB'    
int FuseFarmRowImage::   
PrintToVecStr(char * str, const char * ZeroChar, const char * OneChar, boolean incPBits ){   
      
   if (str == NULL || ZeroChar == NULL || OneChar == NULL)   
     return -1;   
   if (strlen(ZeroChar)!=1 || strlen(OneChar)!=1)   
     return -1;   
   
   strcpy(str,"");   
   int ii;   
   for ( ii=0;ii<MAXWORDS;ii++) {   
     for (int jj=0;jj<32;jj++) {   
       if ((Word[ii] >> (31-jj)) & 0x0000000000000001)   
         strcat(str, OneChar);     
       else    
         strcat(str, ZeroChar);     
     }   
   }   
   if (incPBits) {    
     for ( ii = 0; ii < NUMPARITYBITS; ii++) {   
       if ((0x00000001 << ii) & Parity)    
         strcat( str, OneChar);    
       else    
         strcat( str, ZeroChar);    
     }       
     if (ReadProtect)    
       strcat( str, OneChar);    
     else    
       strcat( str, ZeroChar);    
   
     if (WriteProtect)    
       strcat( str, OneChar);    
     else    
       strcat( str, ZeroChar);    
   }   
   return 0;   
}   
   
int FuseFarmRowImage::   
PrintToFFarmVecStr(char * str, const char * ZeroChar, const char * OneChar, boolean incPBits ){   
      
   if (str == NULL || ZeroChar == NULL || OneChar == NULL)   
     return -1;   
   if (strlen(ZeroChar)!=1 || strlen(OneChar)!=1)   
     return -1;   
   
   strcpy(str,"");   
   int ii;   
   for ( ii=0;ii<NUMBITSINROW;ii++) {   
     if ((Word[ii/32] >> ii%32) & 0x00000001)   
       strcat(str, OneChar);     
     else    
       strcat(str, ZeroChar);     
   }   
   if (incPBits) {    
     for ( ii = 0; ii < NUMPARITYBITS; ii++) {   
       if ((0x00000001 << ii) & Parity)    
         strcat( str, OneChar);    
       else    
         strcat( str, ZeroChar);    
     }       
     if (ReadProtect)    
       strcat( str, OneChar);    
     else    
       strcat( str, ZeroChar);    
   
     if (WriteProtect)    
       strcat( str, OneChar);    
     else    
       strcat( str, ZeroChar);    
   }   
   return 0;   
}   
//Print num_bits of value to a Vector string using ZeroChar and OneChar   
//Result =  'LSB -> MSB'    
int32 FuseFarmRowImage::   
BuildVecStr(char * str, int32 value, int32 num_bits, const char * ZeroChar,    
const char * OneChar, boolean incPBits ) {   
   
   if (str == NULL || ZeroChar == NULL || OneChar == NULL    
       || value < 0 || num_bits < 1) return -1;   
   if (strlen(ZeroChar)!=1 || strlen(OneChar)!=1)   
     return -1;   
   
   strcpy(str,"");   
   int ii;   
   for ( ii=0;ii<MAXWORDS;ii++) {   
     for (int jj=0;jj<num_bits;jj++) {   
	if ((0x0000000000000001 << (jj)) & value )   
	  strcat(str, OneChar);     
        else    
	  strcat(str, ZeroChar);     
     }   
   }   
   if (incPBits) {    
     for (ii = 0; ii < NUMPARITYBITS; ii++) {   
       if ((0x00000001 << ii) & Parity)    
         strcat( str, OneChar);    
       else    
         strcat( str,ZeroChar);    
     }       
     if (ReadProtect)    
       strcat( str, OneChar);    
     else    
       strcat( str,ZeroChar);    
   
     if (WriteProtect)    
       strcat( str, OneChar);    
     else    
       strcat( str,ZeroChar);    
   }   
   return 0;   
}   
   
int32 FuseFarmRowImage::   
CompareImages(FuseFarmRowImage Image_golden, FuseFarmRowImage Image, boolean Debug) {   
  unsigned32 mask = 0;   
  int32 imagesnotequal = 0;   
  int32 bit_not_correct = 0;   
  char buff[BUFSIZE];   
   
  if (Debug) {   
    sprintf(buff, "Comparing images\n  Reference_Image - Row %d", Image_golden.GetRowNum());   
    Image_golden.Print((const char*)buff);   
    sprintf(buff, "  Image_from_read - Row %d", Image.GetRowNum());   
    Image.Print((const char*)buff);   
  }   
   
  int32 imgword;   
  for (imgword = 0  ; imgword < MAXWORDS  ; imgword++) {    
    if (Image_golden[imgword] ^ Image[imgword]) {   
        imagesnotequal++;   
        break; //breaks for loop to save time   
    }   
  }   
     
  if (imagesnotequal == 0)    
    return 0;  //If they are equal, GREAT! no need to proceeed.     
   
  for (imgword = 0  ; imgword < MAXWORDS  ; imgword++) {    
    for (int ii= 0; ii < 32; ii++){   
      mask = 0x00000001<<ii;   
      if ((Image_golden[imgword] & mask) == 0 && (Image[imgword] & mask) == 1) {   
        bit_not_correct = 1;    
        return -1;   
      }     
    }    
  }   
   
  //if we got here, images are not identical, and there is    
  //a possibility Image can be reblown   
  return 1;   
}   
    
   
int32 FuseFarmRowImage::   
UpdateWriteImage(FuseFarmRowImage Image_golden, FuseFarmRowImage Image_read ) {   
  int result[32],gold[32],read[32];   
   
  FuseFarmRowImage NewImage_to_write; //new Image cleared as declared   
  for (int32 imgword = 0; imgword < MAXWORDS; imgword++){   
    for (int ii= 0; ii < 32; ii++){   
      result[ii] = ((Image_golden[imgword]>> (31-ii) & 0x00000001) && !(Image_read[imgword] >> (31-ii) & 0x00000001)? 1:0);   
      NewImage_to_write[imgword] |= (result[ii] & 0x00000001) <<(31- ii);   
   
      if(EFUSE_DEBUG){   
        gold[ii] = Image_golden[imgword] >> (31-ii) & 0x00000001;   
        read[ii] = Image_read[imgword] >> (31-ii) & 0x000000001;   
        printf("gold:%d, read:%d, result[%d] =%d\n",gold[ii], read[ii], ii, result[ii]);   
      }   
    }    
    Word[imgword] = NewImage_to_write[imgword]; // update the new words to write to efuse   
  }    
  return 0;   
}   
   
// class MultiSiteFuseFarmRowImage *************************************************   
   
//Keep this out of hxx so that it only affects this file   
//Only sites 1 through MAX_NUM_SITES-1 are used.   
#define MAX_NUM_SITES 32     
   
//Constructor  - allocate FuseFarmRows, one per Active site.   
MultiSiteFuseFarmRowImage::   
MultiSiteFuseFarmRowImage ()    
{   
   //Allocate and initialize array of pointers.   
   SiteArr = (FuseFarmRowImage **) new int32[MAX_NUM_SITES+1];   
   memset (SiteArr, (char) 0, (sizeof (int32) * (MAX_NUM_SITES+1)));   
   
   //Allocate a FusFarmRow per active site and add it's pointer to the array.   
   ev_SiteIterator iter (EV_CURTP->GetActiveSites());   
   for (ev_SiteNumber site = iter.Start (); !iter.Done (); site = iter.Next ()) {   
     if ( ((site > MAX_NUM_SITES) || (site < 1))) {    
       sprintf(TIFuseFarmErrStr, "FuseFarmRowImage:: site %d not allowed.  please update\n"   
             "MAX_NUM_SITES in TIFuseFarmSupport.cxx.\n", site);   
       EVm_error(TIFuseFarmErrStr, __FILE__, __LINE__);   
       continue; //Continue the site loop without allocating this site.   
     }    
     SiteArr[site] = new FuseFarmRowImage();   
   }   
}   
//Copy Constructor - Construct and copy info from other.   
MultiSiteFuseFarmRowImage::   
MultiSiteFuseFarmRowImage (const MultiSiteFuseFarmRowImage &other)    
{   
   //Allocate and initialize array of pointers.   
   SiteArr = (FuseFarmRowImage **) new int32[MAX_NUM_SITES+1];   
   memset (SiteArr, (char) 0, (sizeof (int32) * (MAX_NUM_SITES+1)));   
   
   
   //Allocate and copy site info from other.  Don't copy Site 0.   
   for (int site = 1; site <= MAX_NUM_SITES; site++) {   
     if (other.SiteArr[site] != NULL) {   
       SiteArr[site] = new FuseFarmRowImage();   
       *SiteArr[site] = *other.SiteArr[site];//Call 'operator =' on FuseFarmRow   
     }   
   }   
}   
   
//Destructor - release and clear all allocated memory   
MultiSiteFuseFarmRowImage::   
~MultiSiteFuseFarmRowImage ()   
{   
   //Clear out all sites   
   for (int site = 0; site <= MAX_NUM_SITES; site++) {   
     if (SiteArr[site] != NULL) {   
       delete SiteArr[site];   
       SiteArr[site] = NULL;   
     }   
   }   
   //DeAllocate Array of pointers        
   delete SiteArr;   
   SiteArr = NULL;   
}   
   
//Overload = operator.  Same as Copy constructor without construction.   
MultiSiteFuseFarmRowImage &MultiSiteFuseFarmRowImage::   
operator = (const MultiSiteFuseFarmRowImage &other)   
{   
   if (&other != NULL) {   
     for (int site = 1; site <= MAX_NUM_SITES; site++) {   
       //If it exists already, release and clear.   
       if (SiteArr[site] != NULL) {   
         delete SiteArr[site];   
         SiteArr[site] = NULL;   
       }   
       //Allocate and copy site info from other   
       if (other.SiteArr[site] != NULL) {   
         SiteArr[site] = new FuseFarmRowImage();   
         *SiteArr[site] = *other.SiteArr[site]; //Call 'operator =' on FuseFarmRow   
       }   
     }   
   }   
   return *this;   
}   
   
FuseFarmRowImage &MultiSiteFuseFarmRowImage::   
operator [] (int site) const   
{   
   if ( ((site > MAX_NUM_SITES) || (site < 1))) {    
     sprintf(TIFuseFarmErrStr, "FuseFarmRowImage::site %d not allowed.  please update\n"   
            "MAX_NUM_SITES in TIFuseFarmSupport.cxx.\n", site);   
     EVm_error(TIFuseFarmErrStr, __FILE__, __LINE__);   
     site = 0; //index zero reserved to make sure we don't return NULL   
   }   
   if (SiteArr[site] == NULL)    
     SiteArr[site] = new FuseFarmRowImage();   
   return *(SiteArr[site]);   
}   
   
   
// ***** class FuseFarmBlockImage  *************************************************   
   
//Constructor     
FuseFarmBlockImage::   
FuseFarmBlockImage() : BlockNum(0), StartRow(0) {   
  FuseFarmInitialString = new char[FROMBLOCKSIZE]; //Largest they'll need to be   
  FuseFarmFinalString = new char[FROMBLOCKSIZE];   
  FuseFarmZeroString = new char[FROMBLOCKSIZE];   
  strcpy(FuseFarmInitialString,"");   
  strcpy(FuseFarmFinalString,"");   
  strcpy(FuseFarmZeroString,"");   
}   
   
//Constructor with args    
FuseFarmBlockImage::   
FuseFarmBlockImage(const char * str, int32 BlkNum ) : BlockNum(BlkNum), StartRow(0) {   
  FuseFarmInitialString = new char[FROMBLOCKSIZE+1]; //Largest they'll need to bei +1 for EOS char    
  FuseFarmFinalString = new char[FROMBLOCKSIZE+1];   
  FuseFarmZeroString = new char[FROMBLOCKSIZE+1];   
  strcpy(FuseFarmInitialString,"");   
  strcpy(FuseFarmFinalString,"");   
  strcpy(FuseFarmZeroString,"");   
  if (str != NULL && strlen(str) < FROMBLOCKSIZE)   
    strcpy(FuseFarmInitialString, str);   
}   
   
//Destructor     
FuseFarmBlockImage::   
~FuseFarmBlockImage() {   
  if (FuseFarmInitialString!=NULL) {   
    delete[] FuseFarmInitialString;   
    FuseFarmInitialString = NULL;   
  }   
  if (FuseFarmFinalString!=NULL) {   
    delete[] FuseFarmFinalString;   
    FuseFarmFinalString = NULL;   
  }   
  if (FuseFarmZeroString!=NULL) {   
    delete[] FuseFarmZeroString;   
    FuseFarmZeroString = NULL;   
  }   
}   
   
//overload the = operator to copy.   
FuseFarmBlockImage &FuseFarmBlockImage::   
operator = (const FuseFarmBlockImage &other)    
{   
  if (&other != NULL) {   
    if (FuseFarmInitialString!=NULL)    
      strcpy(FuseFarmInitialString, EV_NS(other.FuseFarmInitialString));   
    if (FuseFarmFinalString!=NULL)    
      strcpy(FuseFarmFinalString, EV_NS(other.FuseFarmFinalString));   
    if (FuseFarmZeroString!=NULL)     
      strcpy(FuseFarmZeroString, EV_NS(other.FuseFarmZeroString));   
    BlockNum = other.BlockNum;   
    StartRow = other.StartRow;   
  }   
  return *this;   
}   
   
int32 FuseFarmBlockImage::   
SetInitString (const char * Instring, boolean flip) {   
  if (Instring != NULL)   
    if (strlen(Instring) <= FROMBLOCKSIZE) {   
       strcpy (FuseFarmInitialString, Instring);   
       if (flip) FlipString(FuseFarmInitialString);   
       return strlen(FuseFarmInitialString);   
    }   
  return -1;   
}   
   
const char * FuseFarmBlockImage::   
GetInitString () {   
  return  (const char *)FuseFarmInitialString;    
}   
   
int32 FuseFarmBlockImage::   
SetFinalString (const char * Instring, boolean flip) {   
  if (Instring != NULL)   
    if (strlen(Instring) <= FROMBLOCKSIZE) {   
       strcpy (FuseFarmFinalString, Instring);   
       if (flip) FlipString(FuseFarmFinalString);   
       return strlen(FuseFarmFinalString);   
    }   
  return -1;   
}   
   
const char * FuseFarmBlockImage::   
GetFinalString () {   
  return  (const char *)FuseFarmFinalString;    
}   
   
int32 FuseFarmBlockImage::   
SetZeroString (const char * Instring, boolean flip) {   
  if (Instring != NULL)   
    if (strlen(Instring) <= FROMBLOCKSIZE) {   
       strcpy (FuseFarmZeroString, Instring);   
       if (flip) FlipString(FuseFarmZeroString);   
       return strlen(FuseFarmZeroString);   
    }   
  return -1;   
}   
   
const char * FuseFarmBlockImage::   
GetZeroString () {   
  return  (const char *)FuseFarmZeroString;    
}   
   
int32 FuseFarmBlockImage::   
GetStartRow () {   
  return  StartRow;    
}   
   
void FuseFarmBlockImage::   
SetStartRow (int32  value) {   
  if (value <0 || value>MAXROWSINBLOCK)   
     return;   
  StartRow = value;    
}   
   
int32 FuseFarmBlockImage::   
CutRowString(int32 N, char * ReturnStr) {   
  if (N>MAXROWSINBLOCK || N<0 || ReturnStr == NULL)   
    return -1;   
  if (sizeof(ReturnStr) < NUMBITSINROW + 1)   
    return -1;   
  if (strlen(FuseFarmInitialString) < 1)   
    return -1;   
     
  //This code relies on us storing FuseFarmInitialString LSB->MSB   
  if ((N*NUMBITSINROW) > (strlen(FuseFarmInitialString)-1))   
    return TR_NO_INT; //Nth word is beyond length of string   
   
  int len = strlen(FuseFarmInitialString);   
  int32 ii;   
  for (ii = (N*NUMBITSINROW) ; ii<((N+1)*NUMBITSINROW); ii++) {   
    if (ii <= len)    
      ReturnStr[ii%NUMBITSINROW]=FuseFarmInitialString[ii];   
    else    
      ReturnStr[ii%NUMBITSINROW]='0';   
  }   
  ReturnStr[NUMBITSINROW+1];   
  FlipString(ReturnStr);   
  return N;   
}   
     
int32 FuseFarmBlockImage::   
CutRowImage(int32 rownum,FuseFarmRowImage& ReturnImage) {   
    
  int32 N = rownum - StartRow;    
  if (N>MAXROWSINBLOCK || N<0 )   
    return 0;   
  if (strlen(FuseFarmInitialString) < 1)   
    return 0;   
     
  for  (int jj = 0 ; jj < MAXWORDS ; jj++)   
    ReturnImage[jj] = 0;   
     
  //Make sure there's data left in the string for this row (even if its just one bit).   
  if ((N*NUMBITSINROW) > (strlen(FuseFarmInitialString)-1))   
    return 0; //Not enough data left in FuseFarmInitialString.    
   
  int len = strlen(FuseFarmInitialString);   
  int offset = ((N+1)*NUMBITSINROW) ; //offset variable Prevents overstepping of ReturnImage as N   
                                  //increases, but still allows for multi-word images in future   
  for (int ii = offset ; (ii>= N*NUMBITSINROW && ii<=len && ii>-1); ii--)    
      if (FuseFarmInitialString[ii-1]=='1') ReturnImage[(offset-ii)/32] |= (0x00000001<<((offset-ii)%32));   
   
  ReturnImage.SetRowNum(rownum);   
   
  return 1;   
   
}   
   
int FuseFarmBlockImage::   
FlipString (char * str) {   
  if (str == NULL)    
    return -1;   
  int32 len = strlen(str);   
  char *tmpstr = new char[len+2];   
  int32 ii;   
  for (ii = 0; ii < len; ii++)   
    tmpstr[ii] = str[len-ii-1]; //Careful not include null terminate   
  tmpstr[ii] = '\0'; //Null terminate string   
  strcpy(str,tmpstr); //copy it back   
  delete[] tmpstr;    
  return 1;   
}   
   
void FuseFarmBlockImage::   
UpdateFinalString(FuseFarmRowImage Image, boolean Debug) {   
  char buff[FROMBLOCKSIZE+1];   
  Image.PrintToVecStr(buff);   
  strcat(FuseFarmFinalString, buff);    
  if (Debug) printf ("FinalString Updated to: \n%s\n", EV_NS(FuseFarmFinalString));   
}   
   
void FuseFarmBlockImage::   
UpdateZeroString(FuseFarmRowImage Image, boolean Debug) {   
  char buff[FROMBLOCKSIZE+1];   
  Image.PrintToVecStr(buff);   
  strcat(FuseFarmZeroString, buff);   
  if (Debug) printf ("ZeroString Updated to: \n%s\n", EV_NS(FuseFarmZeroString));   
}   
   
void FuseFarmBlockImage::   
CleanupBeforeExit(EV_String &ReturnString) {   
  //very important to clear these global values and set the outputs before leaving.     
  //To make sure this previous data is not around to accidentally be used for next   
  //Call to this method.   
  if (strlen(FuseFarmFinalString)) ReturnString.copy(FuseFarmFinalString);   
  else ReturnString.copy(FuseFarmZeroString);   
    
  strcpy(FuseFarmGoldenString, "");    
  FuseFarmGoldenStartRow = 0;   
}   
   
void FuseFarmBlockImage::   
CleanupBeforeExit() {   
  //very important to clear these global values and set the outputs before leaving.     
  //To make sure this previous data is not around to accidentally be used for next   
  //Call to this method.   
  strcpy(FuseFarmGoldenString, "");    
  FuseFarmGoldenStartRow = 0;   
}   
// ***** class MultiSiteFuseFarmBlockImage  *************************************************   
   
//Constructor  - allocate FuseFarmBlocks, one per Active site.   
MultiSiteFuseFarmBlockImage::   
MultiSiteFuseFarmBlockImage ()    
{   
   //Allocate and initialize array of pointers.   
   SiteArr = (FuseFarmBlockImage **) new int32[MAX_NUM_SITES+1];   
   memset (SiteArr, (char) 0, (sizeof (int32) * (MAX_NUM_SITES+1)));   
   
   //Allocate a FusFarmBlock per active site and add it's pointer to the array.   
   ev_SiteIterator iter (EV_CURTP->GetActiveSites());   
   for (ev_SiteNumber site = iter.Start (); !iter.Done (); site = iter.Next ()) {   
     if ( ((site > MAX_NUM_SITES) || (site < 1))) {    
       sprintf(TIFuseFarmErrStr, "FuseFarmBlockImage::site %d not allowed.  please update\n"   
             "MAX_NUM_SITES in TIFuseFarmSupport.cxx.\n", site);   
       EVm_error(TIFuseFarmErrStr, __FILE__, __LINE__);   
       continue; //Continue the site loop without allocating this site.   
     }    
     SiteArr[site] = new FuseFarmBlockImage();   
   }   
}   
   
//Copy Constructor - Construct and copy info from other.   
MultiSiteFuseFarmBlockImage::   
MultiSiteFuseFarmBlockImage (const MultiSiteFuseFarmBlockImage &other)    
{   
   //Allocate and initialize array of pointers.   
   SiteArr = (FuseFarmBlockImage **) new int32[MAX_NUM_SITES+1];   
   memset (SiteArr, (char) 0, (sizeof (int32) * (MAX_NUM_SITES+1)));   
   
   
   //Allocate and copy site info from other   
   for (int site = 1; site <= MAX_NUM_SITES; site++) {   
     if (other.SiteArr[site] != NULL) {   
       SiteArr[site] = new FuseFarmBlockImage();   
       *SiteArr[site] = *other.SiteArr[site]; //Call 'operator =' on FuseFarmBlock   
     }   
   }   
}   
   
//Destructor - release and clear all allocated memory   
MultiSiteFuseFarmBlockImage::   
~MultiSiteFuseFarmBlockImage ()   
{   
   //Clear out all sites   
   for (int site = 0; site <= MAX_NUM_SITES; site++) {   
     if (SiteArr[site] != NULL) {   
       delete SiteArr[site];   
       SiteArr[site] = NULL;   
     }   
   }   
   //DeAllocate Array of pointers        
   delete SiteArr;   
   SiteArr = NULL;   
}   
   
//Overload = operator.  Same as Copy constructor without construction.   
MultiSiteFuseFarmBlockImage &MultiSiteFuseFarmBlockImage::   
operator = (const MultiSiteFuseFarmBlockImage &other)   
{   
   if (&other != NULL) {   
     for (int site = 1; site <= MAX_NUM_SITES; site++) {   
       //If it exists already, release and clear.   
       if (SiteArr[site] != NULL) {   
         delete SiteArr[site];   
         SiteArr[site] = NULL;   
       }   
       //Allocate and copy site info from other   
       if (other.SiteArr[site] != NULL) {   
         SiteArr[site] = new FuseFarmBlockImage();   
         *SiteArr[site] = *other.SiteArr[site];//Call 'operator =' on FuseFarmBlock   
       }   
     }   
   }   
   return *this;   
}   
   
FuseFarmBlockImage &MultiSiteFuseFarmBlockImage::   
operator [] (int site) const   
{   
   if ( ((site > MAX_NUM_SITES) || (site < 1))) {    
     sprintf(TIFuseFarmErrStr, "FuseFarmBlockImage::site %d not allowed.  please update\n"   
            "MAX_NUM_SITES in TIFuseFarmSupport.cxx.\n", site);   
     EVm_error(TIFuseFarmErrStr, __FILE__, __LINE__);   
     site = 0; //index zero is reserved to make sure we don't return NULL   
   }   
   if (SiteArr[site] == NULL)    
     SiteArr[site] = new FuseFarmBlockImage();   
   return *(SiteArr[site]);   
}   
   
void MultiSiteFuseFarmBlockImage::   
CleanupBeforeExit() {   
  for (int site = 0; site <= MAX_NUM_SITES; site++)    
    if (SiteArr[site] != NULL)    
      SiteArr[site] -> CleanupBeforeExit();   
}   
   
   
// ***** class FuseFarmVectorOps  *************************************************   
   
//Constructor     
FuseFarmVectorOps::   
FuseFarmVectorOps() {   
  strcpy(RowBlockAddr,"");   
  strcpy(ProgData,"");   
  strcpy(ReadModeData,"");   
  strcpy(WriteModeData,"");   
}   
   
   
void FuseFarmVectorOps::   
split4vecs(int32 *vec, int32 &tmpint) {   
  for (int ii = 0; ii < 4; ii++) vec[ii] = (tmpint >> ((3-ii)*8)) & 0x000000ff;   
}   
   
void FuseFarmVectorOps::   
join4vecs(int32 *vec, int32 &tmpint) {   
  tmpint = 0;   
  for (int ii = 0; ii < 4; ii++) tmpint |= (vec[ii] &0x000000ff) << ((3-ii)*8);   
}   
void FuseFarmVectorOps::   
split8vecs(int32 *vec, int32 &tmpint) {   
  for (int ii = 0; ii < 8; ii++) vec[ii] = (tmpint >> (ii*4)) & 0x0000000f;   
}   
void FuseFarmVectorOps::   
join8vecs(int32 *vec, int32 &tmpint) {   
  tmpint = 0;   
  for (int ii = 0; ii < 8; ii++) tmpint |= (vec[ii] &0x0000000f) << (ii*4);   
}   
   
int32 FuseFarmVectorOps::   
GetLabelInfo( int32 ThreadNum, int32 RowInThread, const char * start_label, int32 &PatternOffset,    
      int32 &PatternSize, int32 &label_start_addr, int32 &label_start_count) {    
     
  if (strlen(start_label) < 1 )    
    return -1;   
  if (ThreadNum > EVt_NUMBER_OF_PATTERN_STOPS )   
    return -1;   
   
  PatternOffset = PatternSize = -1;   
  label_start_addr = label_start_count = -1;   
  EVO_TIPattern* pat_LV = NULL ;   
  EVO_PSeq*      PSeq ;   
  const char * buff;   
     
  PSeq = EV_CURTP->GetActivePSeq();   
  if (PSeq!=NULL) {   
    buff = PSeq->GetThreadName(ThreadNum);   
    evc_Thread  thrd(EV_NS(buff));   
    if (&thrd != NULL) {   
      if (thrd.InDVMMode() || RowInThread > thrd.GetNumExecPatterns()) {   
        sprintf(TIFuseFarmErrStr,"TIEfuseData::ERROR - found thread %d, but it is in DVM mode, or "   
        "does not contain a pattern at row %d.\n",ThreadNum, RowInThread);   
        EVm_error(TIFuseFarmErrStr, __FILE__, __LINE__);   
        return -1;   
      }   
      buff = thrd.GetExecPatName(RowInThread); //get the name of pattern in requested row.   
      EVO_TIPattern *MyTIPat = (EVO_TIPattern *) TR_FindSymbol(EV_NS(buff), EV_TI_PATTERN);     
      if (MyTIPat != NULL)  {     
        PatternLV* LVPat = MyTIPat->GetLoadVariation ();  //Gets currently active Load variation   
        if (LVPat != NULL) {   
           PatternOffset = LVPat->GetPhysicalAddr();   
	   PatternSize = LVPat->GetPatternSize();   
	   int32 numlabels = LVPat->GetNumLabels();   
           int ii; //initialize outside loop, because we'll use it after loop   
           for (ii = 0; ii < numlabels; ii++) {   
	     const char * LabelName = LVPat->GetLabelName(ii);   
             if (strstr(LabelName, start_label)) {   
               int32  end_addr,end_count,lstats;  //temporary local vars   
               LVPat->GetLabelInfo (LabelName,label_start_addr,label_start_count, end_addr,end_count,lstats);   
               break;   
             }   
           }   
           if (ii == numlabels) {   
             sprintf(TIFuseFarmErrStr,"TIEfuseData::ERROR - Couldn't find label %s in thread \n"   
               "number %d in the Current active pattern sequence.\n"   
               "Please make sure these patterns were generated\n"   
               "With the FuseFarmTDLgen perl script, and that the\n"   
               "required labels were carried through from TDL to evo\n"   
               "conversion.\n", EV_NS(start_label), ThreadNum);   
             EVm_error(TIFuseFarmErrStr, __FILE__, __LINE__);   
             return -1;   
           }   
        }    
      } else {    
          sprintf(TIFuseFarmErrStr,"TIEfuseData::ERROR - Couldn't find the pattern: %s "   
          "in shared memory.\n", EV_NS(buff));   
          EVm_error(TIFuseFarmErrStr, __FILE__, __LINE__);   
          return -1;   
      }   
    } else {   
       sprintf(TIFuseFarmErrStr,"TIEfuseData::ERROR - Could not find Thread %s "   
       "in shared memory.\n", EV_NS(buff));   
       EVm_error(TIFuseFarmErrStr, __FILE__, __LINE__);   
       return -1;   
    }   
  }   
     
  return 0;   
}   
   
int32 FuseFarmVectorOps::   
FuseFarmSet (int32 ThreadNum, const char* start_label, const char* data , evc_Pgid Pin) {   
   
  if (Pin.NumPins() != 1)    
    return -1;   
  if (strlen(start_label) < 1 || strlen(data) < 1 )    
    return -1;   
  //strspn returns the length of string data that is made    
  //up of 0 and 1 (should be the whole thing)   
  if (strspn(data,"01") != strlen(data))     
    return -1;   
   
  //Get needed info about the pattern and the label      
  const char * PatternName = NULL;   
  int32 PatternAddress, PatternSize, PatternCount;    
  int32 label_addr, label_count, label_count_in_thread;    
   
  EVe_GetLabelInfo(ThreadNum, DefRowInThread, start_label, PatternName, PatternAddress, PatternSize,    
                             PatternCount, label_addr, label_count, label_count_in_thread);    
  if (PatternName == NULL) {   
    sprintf(TIFuseFarmErrStr,"FuseFarmSet::ERROR - Couldn't find label %s in row %d \n"   
               "of thread %d in the Current active pattern sequence.\nPlease make sure these patterns were generated "   
               "With the FuseFarmTDLgen perl script, and that the required labels were carried through from TDL to evo "   
               "conversion\n", EV_NS(start_label), DefRowInThread, ThreadNum);   
    EVm_error(TIFuseFarmErrStr, __FILE__, __LINE__);   
    return -1;  //GetLabelInfo prints enough error message   
  }   
  char PattName[BUFSIZE];   
  strncpy(PattName, PatternName, BUFSIZE);   
   
  //Call the Etic   
  int32 BitsUpdated = -1;   
  EV_String StringData(data);  //For FuseFarm, data is for one pin, so string length = NumVectors   
  if (EVe_UpdateVectors(PattName, label_addr, StringData.length(), Pin, StringData, BitsUpdated) == FALSE)   
    return -1;   
   
  if ( BitsUpdated != StringData.length() ) {   
    sprintf(TIFuseFarmErrStr,"FuseFarmSet::ERROR - EVe_UpdateVectors modified %d bits "   
         "in pattern %s. This should be equal to length of data input %d.\n"   
         "Data input was %s\n", BitsUpdated, EV_NS(PatternName), StringData.length(), EV_NS(data));    
    EVm_error(TIFuseFarmErrStr, __FILE__, __LINE__);   
    return -1;   
  }   
       
  return 1;    
}   
   
int32 FuseFarmVectorOps::   
FuseFarmGet (int32 ThreadNum, const char* start_label, FuseFarmRowImage &Image , evc_Pgid Pin, int32 rowaddr, int32 Site) {   
   
  if (Pin.NumPins() != 1)    
    return -1;   
  if (strlen(start_label) < 1 )    
    return -1;   
   
  //Get needed info about the pattern and the label      
  const char * PatternName = NULL;   
  int32 PatternAddress, PatternSize, PatternCount, label_addr, label_count, label_count_in_thread ;    
  EVe_GetLabelInfo(ThreadNum, DefRowInThread, start_label, PatternName, PatternAddress, PatternSize,    
                             PatternCount, label_addr, label_count, label_count_in_thread);    
  if (PatternName == NULL) {   
    sprintf(TIFuseFarmErrStr,"TIEfuseData::ERROR - Couldn't find label %s in row %d \n"   
               "of thread %d in the Current active pattern sequence.\nPlease make sure these patterns were generated\n"   
               "With the FuseFarmTDLgen perl script, and that the\nrequired labels were carried through from TDL to evo\n"   
               "conversion\n", EV_NS(start_label), DefRowInThread, ThreadNum);   
    EVm_error(TIFuseFarmErrStr, __FILE__, __LINE__);   
    return -1;  //GetLabelInfo prints enough error message   
  }   
     
  //Call the etic   
  evc_ArrayId  MyData; int32 CyclesCollected = -1;   
  EVe_ResponseDataReceive(ThreadNum, label_count_in_thread, (NUMBITSINROW+3), Pin, MyData,  CyclesCollected);   
   
  Image.Set(0); // Sets all words of Image to zero   
  if (CyclesCollected != (NUMBITSINROW+3)*Pin.NumPins()*EVs_ACTIVE_SITES.NumberOfSites()) {   
    EVm_error("FuseFarmVectorOpsResponse::FuseFarmGet() didn't get the right amount of data.\n", __FILE__, __LINE__);   
    return(-1);   
  }   
   
  int len = ( &MyData != NULL) ? MyData.GetNumPoints () : 0;    
  ev_ArrayInt *data = ( &MyData!= NULL) ? MyData.GetIntArray (Site) : NULL;   
  if (len == 0 || data == NULL) {   
    EVm_error("Error with data array.\n", __FILE__, __LINE__);   
    return(-1);   
  }   
   
  //Copy the data into an FFRowImage          
  for (int32 pin = 0 ; pin <  Pin.NumPins();  pin++) {   
    int32 Word;   
    for (Word = 0; Word < MAXWORDS; Word++)    
      Image[(pin*MAXWORDS)+Word] = data[(pin*MAXWORDS)+Word];   
    int32 PWord = data[(pin*MAXWORDS)+Word];   
    Image.SetProtectBits(PWord & 0x2, PWord & 0x4, PWord & 0x1);     
  }   
     
  //Set the rownumn into the image    
  Image.SetRowNum(rowaddr);   
  return 1;   
}   
   
int32 FuseFarmVectorOps::   
FuseFarmGet (int32 ThreadNum, const char* start_label, MultiSiteFuseFarmRowImage &MultiSiteImage , evc_Pgid Pin, int32 rowaddr) {   
   
  if (Pin.NumPins() != 1)    
    return -1;   
  if (strlen(start_label) < 1 )    
    return -1;   
   
  //Get needed info about the pattern and the label      
  const char * PatternName = NULL;   
  int32 PatternAddress, PatternSize, PatternCount, label_addr, label_count, label_count_in_thread ;    
  EVe_GetLabelInfo(ThreadNum, DefRowInThread, start_label, PatternName, PatternAddress, PatternSize,    
                             PatternCount, label_addr, label_count, label_count_in_thread);    
  if (PatternName == NULL) {   
    sprintf(TIFuseFarmErrStr,"TIEfuseData::ERROR - Couldn't find label %s in row %d \n"   
               "of thread %d in the Current active pattern sequence.\nPlease make sure these patterns were generated\n"   
               "With the FuseFarmTDLgen perl script, and that the\nrequired labels were carried through from TDL to evo\n"   
               "conversion\n", EV_NS(start_label), DefRowInThread, ThreadNum);   
    EVm_error(TIFuseFarmErrStr, __FILE__, __LINE__);   
    return -1;  //GetLabelInfo prints enough error message   
  }   
     
  //Call the etic   
  evc_ArrayId  MyData; int32 CyclesCollected = -1;   
  EVe_ResponseDataReceive(ThreadNum, label_count_in_thread, (NUMBITSINROW+3), Pin, MyData,  CyclesCollected);   
   
  if (CyclesCollected != (NUMBITSINROW+3)*Pin.NumPins()*EVs_ACTIVE_SITES.NumberOfSites()) {   
    EVm_error("FuseFarmVectorOpsResponse::FuseFarmGet() didn't get the right amount of data.\n", __FILE__, __LINE__);   
    return(-1);   
  }   
    
  int len = ( &MyData != NULL) ? MyData.GetNumPoints () : 0;    
  ev_SiteIterator iter(&EVs_ACTIVE_SITES);    
  for (ev_SiteNumber Site = iter.Start(); !iter.Done(); Site = iter.Next()) {   
    ev_ArrayInt *data = ( &MyData!= NULL) ? MyData.GetIntArray (Site) : NULL;   
    if (len == 0 || data == NULL) {   
      EVm_error("Error with data array.\n", __FILE__, __LINE__);   
      return(-1);   
    }   
    FuseFarmRowImage &Image = MultiSiteImage[Site];   
    if (&Image == NULL) {   
      EVm_error("Error with multisite image.\n", __FILE__, __LINE__);   
      return(-1);   
    }   
    Image.Set(0); // Sets all words of Image to zero   
   
    //Copy the data into an FFRowImage          
    for (int32 pin = 0 ; pin <  Pin.NumPins();  pin++) {   
      int32 Word;   
      for (Word = 0; Word < MAXWORDS; Word++)    
        Image[(pin*MAXWORDS)+Word] = data[(pin*MAXWORDS)+Word];   
      int32 PWord = data[(pin*MAXWORDS)+Word];   
      Image.SetProtectBits(PWord & 0x2, PWord & 0x4, PWord & 0x1);     
    }   
     
    //Set the rownumn into the image    
    Image.SetRowNum(rowaddr);   
  }   
  return 1;   
}   
   
boolean FuseFarmVectorOps::   
RunPat(int Pattern_index, boolean Override_fails, int32 Ignore_fail_count) {   
   
  ev_multi_boolean  EVt_test_result = TRUE;   
   
  if(!Override_fails){   
    EVt_test_result = test_patterns((int32) Pattern_index, EV_PATT_NORM, EV_EX_PASS, Ignore_fail_count,    
       TR_NO_FLOAT, evc_RunTime::GetActiveMicroFlowRow(), __FILE__, __LINE__);   
  } else {   
    execute_patterns((int32)Pattern_index, TRUE, "Execute", __FILE__, __LINE__);   
  }   
   
  return(EVt_test_result);   
}   
   
boolean FuseFarmVectorOps::   
Wait(float delay_value) {   
  if (delay_value > 1e-6)  // 1uS or less is less than overhead.   
     EVt_delay(delay_value, "", __FILE__, __LINE__);   
  return(TRUE);   
}   
   
boolean FuseFarmVectorOps::   
SetSupply(evc_Pgid Pin, float value) {   
   
  ev_pintype_states_t types_used;   
   
  (void)pin_type_mix(Pin, types_used,  "Voltage_read_types", __FILE__, __LINE__);   
  //ev_multi_float progvalue = value;   
   
  if (types_used.Power) {   
     voltage_ps(Pin, (ev_multi_float)value, (tr_float_t)TR_NO_FLOAT, (tr_float_t)TR_NO_FLOAT, OO_NC, (tr_float_t)TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__);   
  } else {   
     printf("TIFuseFarmProg::SetSupply: ERROR - Need to supply a power pin for 'VddPin' and 'VppPin' arguments\n");    
     return FALSE;   
  }   
  return TRUE;   
}   
   
void FuseFarmVectorOps::   
BuildRowBlockAddr(int32 Block, int32 Row) {   
   char str[NUMBITSINROW+1] = "";   
   int32 pad = (NUMBITSINROW - NUMROWADDRBITS - NUMBLKADDRBITS);   
   if (pad < 0) return;   
   
   //str ends up LSB->MSB   
   int32 index =  0;   
   int ii;   
   
   for ( ii = 0; ii < NUMROWADDRBITS; ii++)   
     str[index++] = ((0x00000001 << ii) & Row) ? '1' : '0';   
   for ( ii = 0; ii < NUMBLKADDRBITS; ii++)    
     str[index++] = ((0x00000001 << ii) & Block) ? '1' : '0';   
   for ( ii = 0; ii < pad; ii++)    
     str[index++] = '0';   
   str[index] = '\0'; //Null terminate the string   
   
   if (strlen(str) == NUMBITSINROW) {   
     strcpy( RowBlockAddr, str);   
     if (DEBUG) printf("\nRowBlockAddr: %s",EV_NS(RowBlockAddr));       
   }   
   return;   
}   
   
   
void FuseFarmVectorOps::   
BuildProgData(FuseFarmRowImage Image) {   
   char datastr[NUMBITSINROW+1];   
      
   Image.PrintToFFarmVecStr(datastr); //Does not include Protect bits   
   //Image.PrintToVecStr(datastr,"0","1",TRUE); //Includes Protect bits   
   //Image.FlipString(datastr);   
   strcpy(ProgData, datastr);   
}   
     
void FuseFarmVectorOps::   
FlipString (char * str) {   
  if (str == NULL)    
    return ;   
  int32 len = strlen(str);   
  char *tmpstr = new char[len+2];   
  int32 ii;   
  for (ii = 0; ii < len; ii++)   
    tmpstr[ii] = str[len-ii-1]; //Careful not include null terminate   
  tmpstr[ii] = '\0'; //Null terminate string   
  strcpy(str,tmpstr); //copy it back   
  delete[] tmpstr;    
  return ;   
}   
   
int32 FuseFarmVectorOps::   
BuildC027RepImage(FuseFarmRowImage &Image, int32 rowtorepair, boolean loadscanchain,    
  boolean RP_bit, boolean WP_bit, int32 parity) {   
   
  //This function deals with C027 technologes.  Add more functions if needed for other technologies.   
  //For C027, bits[0:5] = address of roe to repair, bit[6] redundancy enable, bit[31] LoadFuseScanChain Disable.   
   
   
  unsigned32 tmpint = 0;    
  if (rowtorepair <1 || rowtorepair > MAXROWSINBLOCK )   
     return -1;   
  Image.Set(0); //Clear entire image   
  tmpint = rowtorepair & 0x0000003f; //Grab the bottom six bits of current row num.   
  tmpint |= 0x00000040; //Add the Redundancy enable bit   
  if (loadscanchain)   
    tmpint |= 0x80000000; //Add the LoadFuseScanChain disable bit   
  Image[0] = tmpint;    
  Image.SetProtectBits(RP_bit, WP_bit, parity);   
  Image.SetRowNum(0);   
  return 0;   
}   
   
// END CLASS DEFINITIONS     ********************************************   
