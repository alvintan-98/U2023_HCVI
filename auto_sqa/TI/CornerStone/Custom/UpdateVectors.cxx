//******************************************************************************
//
//  Module : UpdateVectors.cxx
//  Purpose: Source file for UpdateVectors
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "UpdateVectors.hxx"
#include "UpdateVectors.mid"
#include <etic/EVe_UpdateVectors.hxx>
#include <etic/EVe_CaptureFails.hxx>
#include <PatternLabels.hxx>
#include <TIFuseFarmSupport.hxx>

static const int NUMPLIDS = 64;  
static EV_Plid MyPLIDArray[NUMPLIDS]; 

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
    if (PSeq->SequenceType() != EVP_ExecuteNormal) {
       sprintf(LocalErrStr,"EVe_GetLabelInfo() - thread %d, but it is not in SVM mode.\n",ThreadNum);
       EVm_error(LocalErrStr, __FILE__, __LINE__);
       return FALSE;
    }
    evc_Thread  thrd(EV_NS(buff));
    if (&thrd != NULL) {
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

boolean EVe_UpdateVectors( const char* PatName, int32 StartVector, int32 NumVectors, evc_Pgid Pins, EV_String Data, int32 BitsUpdated , int32 ReferenceVector  ) 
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

EV_Plid GetPLID (int32 thread_index, int32 row_in_thread, EV_String start_label, EV_String &PatternName) 
{
    int32 PatLV_LabelID = -1; 
    BaseSymbol* TIPatPtr = NULL; 
    EV_Plid MyPLID; 

    //Get the Pattern Name and Gather the Data to Create an EV_Plid, if needed.
    EVO_PSeq *PSeq = EV_CURTP->GetActivePSeq();
    if ((PSeq!=NULL) && (thread_index <= PSeq->NumThreads())) { 
        EVO_Thread *thrd =  PSeq->GetThread(thread_index);
        if ((thrd != NULL) && (row_in_thread <= thrd->NumRows(EVS_InternalMode))) {
            if (row_in_thread == -1) //if -1 passed in, use the last pat in thread
                row_in_thread = thrd->NumRows(EVS_InternalMode);  
            EVO_GenericExec &Exec = thrd->GetExec();
            PatternLV *PatLV = Exec.GetPatternObject(row_in_thread);
            if (PatLV != NULL) {
                PatternName.copy(PatLV->GetName());
                PatLV_LabelID = PatLV->GetLabelId(start_label.getSafeString());
                TIPatPtr = (BaseSymbol*)PatLV->GetParentObj();
            }
        }
    }

    //EV_Plid constructor doesn't check if the Plid already exists before 
    //allocating a new one. So, we Manage PLID's locally
    int ii;
    for (ii=0; ii< NUMPLIDS ; ii++)  {
      MyPLID = MyPLIDArray[ii]; 
      if (MyPLID.Valid()) { //If Valid Label
        if (!strcmp(start_label.getSafeString(), MyPLID.LabelName()))   //If start_label is the same as the one in PLID 
          if (!strcmp(PatternName.getSafeString(), MyPLID.PatObjName()))   //If pattern is the same as the one in PLID 
            return MyPLID;
      } else break; //No more stored PLIDs
    }

    //Create an EV_Plid, if we have all needed pieces. 
    if ((TIPatPtr == NULL) || (PatLV_LabelID <0) || (ii == NUMPLIDS))
      return  MyPLID;

    //Allocate an EV_Plid in shared memory. Store PLID
    MyPLID = EV_Plid::Alloc(TIPatPtr, PatLV_LabelID);
    MyPLIDArray[ii] = MyPLID; 
    
    return MyPLID;
    
}

//------------------------------------------------------------------------------
ev_multi_boolean UpdateVectors::Execute( void )
{
  ev_multi_boolean retval = FALSE; 
  char LocalErrStr[2048];

  int32 PatternAddress,PatternSize,PatternCount;
  const char * PatternName = NULL;
  EVe_GetLabelInfo(ThreadNum,PatternNum,PatternName, PatternAddress,PatternSize,PatternCount);
  if (PatternName == NULL) {
    sprintf(LocalErrStr,"Couldn't find a pattern in row number %d \n"
            "of thread %d in the current pattern Sequence", PatternNum, ThreadNum);
    EVm_error(LocalErrStr, __FILE__, __LINE__);
    return retval; 
  }

  int32 BitsUpdated = -1;
  int32 StrLen = DataString.length();
  if (FALSE == EVe_UpdateVectors(PatternName, StartVec, StrLen, Pin2Update, DataString, -1 , 0)){
    EVm_error("Call to EVe_UpdateVectors etic returned an error", __FILE__, __LINE__);
    return retval; 
  }

  //Check that Etic worked.  
  //  if ( BitsUpdated != DataString.length() ) {
  //    sprintf(LocalErrStr,"Call to EVe_UpdateVectors modified %d bits.\n"
  //            "in pattern %s. This should be equal to length \n"
  //            "of data input %d.  The data input was %s\n", BitsUpdated, 
  //            EV_NS(PatternName), DataString.length(), DataString.getSafeString());
  //    EVm_error(LocalErrStr, __FILE__, __LINE__);
  //    return retval; 
  //  }
  return retval; 

} // UpdateVectors::Execute */

//------------------------------------------------------------------------------
void UpdateVectors::StartUp( void )
{
} // UpdateVectors::StartUp */

//------------------------------------------------------------------------------
boolean UpdateVectors::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // UpdateVectors::ParamCheck */

//------------------------------------------------------------------------------
void UpdateVectors::Reset( void )
{
} // UpdateVectors::Reset */

//------------------------------------------------------------------------------
const char* UpdateVectors::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // UpdateVectors::CompileDate */

