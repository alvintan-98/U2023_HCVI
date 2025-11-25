/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIFuseFarmSupport.cxx                
        VERSION NO.     : 1.36
        FILE CREATED    : 11/29/12 14:31:34
        PREVIOUS DELTA  : 07/10/12 13:44:47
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
/***  hho   1.16    12/03/04    Remove the '-' from PrintToStr func. ***/ 
/***  hho   1.17    12/09/04    Add return(TRUE); to the end of      ***/
/***                            EVe_ResponseDataReceive func.        ***/ 
/***  hho   1.18    04/01/05    Use EVP_ExecuteNormal to check for   ***/
/***                            DVM pattern instead of InDVMMode.    ***/
/***                            Invert the Word in function          ***/ 
/***                            PrintToFFarmVecStr.                  ***/
/***  hho   1.19    04/21/05    Update the SetProtectBits in the     ***/
/***                            FuseFarmGet function to correctly    ***/
/***                            read out the WP:RP:PBit bits.        ***/ 
/***                            Reverse the order of WP & RP arguments**/ 
/***                            in SetProtectBits, GetProtectBits    ***/
/***                            and BuildC027RepImage functions.     ***/ 
/***                            Add ParityChk, WP, RP and PBit       ***/ 
/***                            arguments to the BuildProgData func. ***/ 
/***  hho   1.20    09/21/05    This version is supported by         ***/
/***                            R12.2.x OS and later only.           ***/
/***                            Add & initialize NUMPLIDS &          ***/
/***                            MyPLIDArray variables.               ***/ 
/***                            Add GetPLID function.                ***/ 
/***                            Update CompareImages function.       ***/ 
/***                            Delete EVe_UpdateVectors func.       ***/ 
/***                            Update FuseFarmSet func. to use      ***/ 
/***                            ev_update_vectors etic.              ***/ 
/***                            Check for LH input data in FuseFarmSet.*/ 
/***                            Add the use of capture_all_cycles etic**/
/***                            for VX4 and VX6 in FuseFarmGet funcs.***/ 
/***                            Use LH instead of 01 as input data for**/
/***                            ev_update_vectors etic.              ***/
/***                            Delete ParityChk argument & update   ***/
/***                            BuildProgData function.              ***/
/***  hho   1.21    05/18/06    Correct the FusefarmSet & FuseFarmGet***/
/***                            return values.                       ***/
/***                            Add CaptureData function.            ***/
/***  dvo   1.22    05/30/06    Update for Linux                     ***/
/***  dvo   1.23    05/30/06    Fix typo in ev_multi_int32           ***/
/***  hho   1.24    11/10/06    Remove CaptureData function          ***/
/***  hho   1.25    02/20/07    Add standalone FlipString function   ***/
/***  hho   1.26    03/01/07    Remove functions: EVe_GetLabelInfo,  ***/
/***                            GetLabelInfo &EVe_ResponseDataReceive***/
/***                            Use capture_all_cycles for all tester***/
/***                            types.                               ***/
/***                            This version support R14 OS & later. ***/
/***  hho   1.27    04/13/07    Add error messages when expected     ***/ 
/***                            label is missing from test pattern in***/ 
/***                            FuseFarmGet functions.               ***/ 
/***  hho   1.28    08/17/07    Correct the Flip function.           ***/ 
/***                            Flip the image in BuildC027RepImage  ***/ 
/***                            function.                            ***/ 
/***  hho   1.29    08/17/07    Update Flip function.                ***/ 
/***  hho   1.30    11/08/07    Add custom funcs: EVe_GetLabelInfo,  ***/
/***                            GetLabelInfo, EVe_ResponseDataReceive***/
/***                            and FuseFarmGetDieID.                ***/
/***                            Use custom etic to capture DieID data***/
/***                            for all tester types except VX6 or EX***/
/***  hho   1.31    03/24/08    Update FuseFarmSet func. to properly ***/
/***                            handle single/multi sites.           ***/
/***  hho   1.32    09/10/09    Increase NUMPLIDS from 64 to 512.    ***/
/***  hho   1.33    02/08/10    Remove functions: EVe_GetLabelInfo,  ***/
/***                            GetLabelInfo &EVe_ResponseDataReceive***/
/***                            Use capture_all_cycles for all tester***/
/***                            types.                               ***/
/***  hho   1.34    05/04/10    Updated functions: BuildProgData and ***/
/***                            GetProtectBits to support            ***/
/***                            C014p technology.                    ***/
/**   law   1.35    02/11/11    Add Mask function and accessor funcs ***/
/**   dua   1.36    07/10/12    Modify delete SiteArr in MultiSite   ***/
/***                            FuseFarmRowImage and MultiSiteFuse   ***/
/***                            BlockImage to delete []SiteArr       ***/
/***********************************************************************/


// ****************************************************************************
// * This routine is supported by enVision R14.x.x OS and later
// * Developed by Siva Paramanandam, LTX software engineer
// * Module : TIFuseFarmSupport.cxx
// * Purpose: Efuse and FuseFarm stand-alone tester independent support functions.
// * TESTER MODEL: LTX FUSION VX250/VX500/VX4/EX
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
// * HongHo     12/03/04       Remove the '-' from the PrintToStr func.
// * HongHo     12/09/04       Add return(TRUE); to the end of EVe_ResponseDataReceive func.
// * HongHo     04/01/05       Use EVP_ExecuteNormal to check for DVM pattern instead of InDVMMode.
// *                           Invert the Word in function PrintToFFarmVecStr.
// * HongHo     04/21/05       Update the SetProtectBits in the FuseFarmGet function to correctly   
// *                           read out the WP:RP:Parity bits. 
// *                           Reverse the order of WP & RP arguments in SetProtectBits, 
// *                           GetProtectBits and BuildC027RepImage functions. 
// *                           Add ParityChk, WP, RP and Parity arguments to the BuildProgData func. 
// * HongHo     09/21/05       This version is supported by R12.2.x OS and later only.  
// *                           Add & initialize NUMPLIDS & MyPLIDArray variables.  
// *                           Add GetPLID function.
// *                           Update CompareImages function.
// *                           Delete EVe_UpdateVectors func. 
// *                           Update FuseFarmSet func. to use ev_update_vectors etic.  
// *                           Check for LH input data in FuseFarmSet.
// *                           Add the use of capture_all_cycles etic for VX4 and VX6 
// *                           in FuseFarmGet funcs.
// *                           Use LH instead of 01 as input data for ev_update_vectors etic.  
// *                           Delete ParityChk argument & update BuildProgData function. 
// * HongHo     05/18/06       Correct the FusefarmSet & FuseFarmGet return values.                       
// *                           Add CaptureData function.
// * HongHo     11/10/06       Remove CaptureData function.                       
// * HongHo     02/20/07       Add standalone FlipString function.                       
// * HongHo     03/01/07       Remove functions: EVe_GetLabelInfo, GetLabelInfo & 
// *                           EVe_ResponseDataReceive.
// *                           Use capture_all_cycles for all tester types.
// *                           This version support R14 OS & later.
// * HongHo     04/13/07       Add error messages when expected label is missing 
// *                           from test pattern in FuseFarmGet functions.
// * HongHo     08/17/07       Correct the Flip function. 
// *                           Flip the image in BuildC027RepImage function.
// * HongHo     08/17/07       Update Flip function. 
// * HongHo     11/08/07       Add custom funcs: EVe_GetLabelInfo, GetLabelInfo, 
// *                           EVe_ResponseDataReceive & FuseFarmGetDieID.  Use custom etic 
// *                           to capture DieID data for all tester types except VX6 or EX.
// * HongHo     03/24/08       Update FuseFarmSet func. to properly handle single/multi sites.            
// * HongHo     09/10/09       Increase NUMPLIDS from 64 to 512.            
// * HongHo     02/08/10       Remove functions: EVe_GetLabelInfo, GetLabelInfo & 
// *                           EVe_ResponseDataReceive.
// *                           Use capture_all_cycles for all tester types.
// * HongHo     05/04/10       Updated functions: BuildProgData & GetProtectBits 
// *                           to support C014p technology.
// * LanceW     02/11/11       Add Mask function and accessor functions
//*******************************************************************************

#include "TIFuseFarmSupport.hxx"

//Strings used for passing string image data among FuseFarmMethods, and to testware.
char FuseFarmGoldenString[FROMBLOCKSIZE];
int32 FuseFarmGoldenStartRow = 0;

//Big String used for prepping error messages. 
char TIFuseFarmErrStr[BIGBUFSIZE] = "";
static const int NUMPLIDS = 512;  
static EV_Plid MyPLIDArray[NUMPLIDS]; 


// BEGIN STANDALONE FUNCTIONS   *************************************************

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

void FlipString (char * str) {
  if (str == NULL) return;
  int32 len = strlen(str);
  char *tmpstr = new char[len+2];
  int32 ii;
  for (ii = 0; ii < len; ii++)
    tmpstr[ii] = str[len-ii-1]; //Careful not include null terminate
  tmpstr[ii] = '\0'; //Null terminate string
  strcpy(str,tmpstr); //copy it back
  delete[] tmpstr; 
  return;
}


// END STANDALONE FUNCTIONS   *********************************************


// BEGIN CLASS DEFINITIONS     ********************************************

// class FuseFarmRowImage *************************************************

//Constructor  - clears itself
FuseFarmRowImage::
FuseFarmRowImage() : Bit32(0), Bit33(FALSE), Bit34(FALSE), RowNum(-1)
{ for (int ii=0; ii<MAXWORDS;ii++) Word[ii]=0; }

//Construct with row number 
FuseFarmRowImage::
FuseFarmRowImage(int32 row) : Bit32(0), Bit33(FALSE), Bit34(FALSE), RowNum(-1)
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
    Bit32 = other.Bit32;
    Bit33 = other.Bit33;
    Bit34 = other.Bit34;
    RowNum = other.RowNum;
  }
  return *this;
}

//Calculate number of fuses to be blown.
int32 FuseFarmRowImage::
NumberOfFuse(boolean incPBits) {
  int32 NumberOfFusesProgrammed =0;
  int ii;
  for ( ii=0;ii<MAXWORDS;ii++) {
    for (int jj= 0; jj < 32; jj++)
      if(Word[ii] >> (31-jj) & 0x00000001 == 1) {NumberOfFusesProgrammed++;}
  }
  if (incPBits) { 
    NumberOfFusesProgrammed+= (int)Bit33 + (int)Bit34;
    for (int jj= 0; jj < NUMPARITYBITS ; jj++)
      if(Word[ii] >> (31-jj) & 0x00000001 == 1) {NumberOfFusesProgrammed++;}
  }
 
  return NumberOfFusesProgrammed;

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

//Mask image - used for ASIC alert #820
//prevent multiple blowing of fuses on Technology 6 and 7
void FuseFarmRowImage::
Mask(unsigned32 *intarray, unsigned32 *mask, unsigned32 numwords) {
    if(numwords <= MAXWORDS)
        for(int ii=0;ii<numwords;ii++) {
            if(mask[ii] == 0) //ones complement of 0 is 0 need to handle this
                Word[ii] = intarray[ii];// same as intarray[ii] &= 0xFFFFFFFF;
            else
                Word[ii] = intarray[ii] & ~mask[ii];
        }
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
  unsigned32 other[MAXWORDS];
  int ii = 0;
  for (ii = 0; ii < MAXWORDS; ii++) {
    other[MAXWORDS-ii-1] = 0;
    for (int jj=0; jj < 32; jj++)
      other[MAXWORDS-ii-1] |= ((Word[ii] & (0x80000000 >> jj)) << (jj - (31 - jj)));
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
GetProtectBits(int Technology, EV_String &str) {
  str = ""; 
  if (Technology == 8) 
   str.concatSprintf("%d%d", Bit33, Bit32);  
  else 
   str.concatSprintf("%d%d%d", Bit34, Bit33, Bit32);  
}  

//Set Non-data bits
void FuseFarmRowImage::
SetProtectBits(boolean bit34, boolean bit33, int32 bit32) {
  if (Bit32 > -1)
    Bit32 = bit32;
  Bit33 = bit33; 
  Bit34 = bit34;
}		             

//accessor functions for bits 32, 33, 34
boolean FuseFarmRowImage::GetBit34() 
{
    return Bit34;
}
boolean FuseFarmRowImage::GetBit33()
{
    return Bit33;
}
int32 FuseFarmRowImage::GetBit32() 
{
    return Bit32;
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
     sprintf(str,"%s: ", hdr);
      
   for (int ii=0;ii<MAXWORDS;ii++) {
     for (int jj=0;jj<32;jj++) {
	    sprintf(buff,"%1x", ((Word[ii] >> (31-jj)) & 0x0000000000000001));
	    strcat(str,buff);  //NOTE - By nature of strcat, we're inverting bit order
     }
   }
}

//Print Image in binary to str using ZeroChar and OneChar
//Result =  'LSB -> MSB' 
int FuseFarmRowImage::
PrintToVecStr(char * str, const char * ZeroChar, const char * OneChar, boolean incPBits ) {
   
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
       if ((0x00000001 << ii) & Bit32) 
         strcat( str, OneChar); 
       else 
         strcat( str, ZeroChar); 
     }    
     if (Bit33) 
       strcat( str, OneChar); 
     else 
       strcat( str, ZeroChar); 

     if (Bit34) 
       strcat( str, OneChar); 
     else 
       strcat( str, ZeroChar); 
   }
   return 0;
}

int FuseFarmRowImage::
PrintToFFarmVecStr(char * str, const char * ZeroChar, const char * OneChar, boolean incPBits ) {
   
   if (str == NULL || ZeroChar == NULL || OneChar == NULL)
     return -1;
   if (strlen(ZeroChar)!=1 || strlen(OneChar)!=1)
     return -1;

   strcpy(str,"");
   int ii;
   for ( ii=0;ii<NUMBITSINROW;ii++) {
     if ((Word[ii/32] >> (31 - ii%32)) & 0x00000001)
       strcat(str, OneChar);  
     else 
       strcat(str, ZeroChar);  
   }
   if (incPBits) { 
     for ( ii = 0; ii < NUMPARITYBITS; ii++) {
       if ((0x00000001 << ii) & Bit32) 
         strcat( str, OneChar); 
       else 
         strcat( str, ZeroChar); 
     }    
     if (Bit33) 
       strcat( str, OneChar); 
     else 
       strcat( str, ZeroChar); 

     if (Bit34) 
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
       if ((0x00000001 << ii) & Bit32) 
         strcat( str, OneChar); 
       else 
         strcat( str,ZeroChar); 
     }    
     if (Bit33) 
       strcat( str, OneChar); 
     else 
       strcat( str,ZeroChar); 

     if (Bit34) 
       strcat( str, OneChar); 
     else 
       strcat( str,ZeroChar); 
   }
   return 0;
}

int32 FuseFarmRowImage::
CompareImages(FuseFarmRowImage Image_golden, FuseFarmRowImage Image, boolean Debug) {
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
    return 0;  //If they are equal, GREAT! no need to proceed.  

  // Check for the programmed bit "1" when the bit from the golden image is "0"     
  for (imgword = 0  ; imgword < MAXWORDS  ; imgword++) { 
    for (int ii= 0; ii < 32; ii++){
        if( ((Image_golden.Word[imgword] >> (31-ii) & 0x00000001)==0) && ((Image.Word[imgword] >> (31-ii) & 0x00000001)==1) ) {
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
      result[ii] = ((Image_golden[imgword] >> (31-ii) & 0x00000001) && !(Image_read[imgword] >> (31-ii) & 0x00000001)? 1:0);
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
       sprintf(TIFuseFarmErrStr, "FuseFarmRowImage:: site %d not allowed.  Please update\n"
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
   delete []SiteArr;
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
     sprintf(TIFuseFarmErrStr, "FuseFarmRowImage::site %d not allowed.  Please update\n"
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
  if (Debug) printf ("\nFinalString Updated to: \n%s\n", EV_NS(FuseFarmFinalString));
}

void FuseFarmBlockImage::
UpdateZeroString(FuseFarmRowImage Image, boolean Debug) {
  char buff[FROMBLOCKSIZE+1];
  Image.PrintToVecStr(buff);
  strcat(FuseFarmZeroString, buff);
  if (Debug) printf ("\nZeroString Updated to: \n%s\n", EV_NS(FuseFarmZeroString));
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
       sprintf(TIFuseFarmErrStr, "FuseFarmBlockImage::site %d not allowed.  Please update\n"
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
   delete []SiteArr;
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
     sprintf(TIFuseFarmErrStr, "FuseFarmBlockImage::site %d not allowed.  Please update\n"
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

ev_multi_boolean FuseFarmVectorOps::
FuseFarmSet (int32 ThreadNum, const char* start_label, ev_multi_str ms_data, evc_Pgid Pin) {

  ev_multi_boolean retval = FALSE;

  if (Pin.NumPins() != 1) 
    return retval;
  if (strlen(start_label) < 1 ) 
    return retval;

  ev_SiteIterator Iter (EV_CURTP -> GetActiveSites ());
  ev_SiteNumber site;
  
  for (site = Iter.Start (); !Iter.Done () ; site = Iter.Next ())  {
    if ((ms_data[site].isEmpty()) || (strspn(ms_data[site],"LH") != strlen(ms_data[site]))) {
      sprintf(TIFuseFarmErrStr, "FuseFarmSet::ERROR - Data is empty \n\tor \n" 
                                "# of 01 / LH characters does not match the data length.");
      EVm_error(TIFuseFarmErrStr, __FILE__, __LINE__);
      return retval;
    }
  }


  EV_String PatternName;
  EV_String LabelName(start_label);
  EV_Plid PLID = GetPLID (ThreadNum, DefRowInThread, LabelName, PatternName);
  if (!(PLID.Valid())) {
    sprintf(TIFuseFarmErrStr, "FuseFarmSet::ERROR - Couldn't find label %s in the pattern %s, "
                              "on row %d of thread %d in the current active pattern sequence.\n", 
                              EV_NS(start_label), PatternName.getSafeString(), DefRowInThread, ThreadNum);
    EVm_error(TIFuseFarmErrStr, __FILE__, __LINE__);
    return retval;  
  }
  if (PatternName.isEmpty()) {
    sprintf(TIFuseFarmErrStr, "FuseFarmSet::ERROR - Couldn't find pattern on row %d of thread %d "
                              "in the current active pattern sequence.\n", DefRowInThread, ThreadNum);
    EVm_error(TIFuseFarmErrStr, __FILE__, __LINE__);
    return retval; 
  }

  //Call the Etic
  ev_multi_int BitsUpdated = -1;
  retval = ev_update_vectors(ThreadNum, ms_data, PLID, Pin, BitsUpdated);
  for (site = Iter.Start (); !Iter.Done () ; site = Iter.Next ())  {
    if (EVt_CONNECTED_TO_TESTER) {
       if (BitsUpdated[site] != ms_data[site].length() || (retval[site] == FALSE) ) { 
        sprintf(TIFuseFarmErrStr, "FuseFarmSet::ERROR - ev_update_vectors modified %d bits "
                                  "in pattern %s. This should be equal to length of data input %d.\n"
                                  "Data input was %s\n", BitsUpdated[site], PatternName.getSafeString(), 
                                  ms_data[site].length(), ms_data[site].getSafeString()); 
        EVm_error(TIFuseFarmErrStr, __FILE__, __LINE__);
        return retval;
      }
    }
  }
    
  return TRUE;
}

boolean FuseFarmVectorOps::
FuseFarmSet (int32 ThreadNum, const char* start_label, const char* data , evc_Pgid Pin) {

  boolean retval = FALSE;

  if (Pin.NumPins() != 1) 
    return retval;
  if (strlen(start_label) < 1 || strlen(data) < 1 ) 
    return retval;
  //strspn returns the length of string data that is made 
  //up of L and H (should be the whole thing)
  if (strspn(data,"LH") != strlen(data)) {
    sprintf(TIFuseFarmErrStr, "FuseFarmSet::ERROR - # of 01/LH characters does not match the data length.");
    EVm_error(TIFuseFarmErrStr, __FILE__, __LINE__);
    return retval;
  }


  EV_String PatternName;
  EV_String LabelName(start_label);
  EV_Plid PLID = GetPLID (ThreadNum, DefRowInThread, LabelName, PatternName);
  if (!(PLID.Valid())) {
    sprintf(TIFuseFarmErrStr, "FuseFarmSet::ERROR - Couldn't find label %s in the pattern %s, "
                              "on row %d of thread %d in the current active pattern sequence.\n", 
                              EV_NS(start_label), PatternName.getSafeString(), DefRowInThread, ThreadNum);
    EVm_error(TIFuseFarmErrStr, __FILE__, __LINE__);
    return retval;  
  }
  if (PatternName.isEmpty()) {
    sprintf(TIFuseFarmErrStr, "FuseFarmSet::ERROR - Couldn't find pattern on row %d of thread %d "
                              "in the current active pattern sequence.\n", DefRowInThread, ThreadNum);
    EVm_error(TIFuseFarmErrStr, __FILE__, __LINE__);
    return retval;  
  }

  int BitsUpdated = -1;
  EV_String StringData(data);
  
  //Call the Etic
  boolean update_vectors_retval = ev_update_vectors(ThreadNum, StringData, PLID, Pin, BitsUpdated);
  if (EVt_CONNECTED_TO_TESTER) {
    if (BitsUpdated != StringData.length() || (update_vectors_retval == FALSE) ) { 
      sprintf(TIFuseFarmErrStr, "FuseFarmSet::ERROR - ev_update_vectors modified %d bits "
                                "in pattern %s. This should be equal to length of data input %d.\n"
                                "Data input was %s\n", BitsUpdated, PatternName.getSafeString(), 
                                StringData.length(), StringData.getSafeString()); 
      EVm_error(TIFuseFarmErrStr, __FILE__, __LINE__);
      return retval;

    }
  }

  return TRUE;

}


boolean FuseFarmVectorOps::
FuseFarmGet (int32 ThreadNum, const char* start_label, FuseFarmRowImage &Image , evc_Pgid Pin, int32 rowaddr, ev_SiteNumber Site) {

  if (Pin.NumPins() != 1) 
    return FALSE;
  if (strlen(start_label) < 1 ) 
    return FALSE;


  EV_Pgid MyOutPin(Pin);
  ev_ArrayId MyData;
  int32 numexecs = 1;
  ev_multi_int32 nfails = 0;
  EV_String PatternName;
  EV_String LabelName(start_label);
  EVe_CaptureFails::CFailPacking pack = EVe_CaptureFails::ByPin;
  int result = -1;


  EV_Plid PLID = GetPLID (ThreadNum, DefRowInThread, LabelName, PatternName);
  if (!(PLID.Valid())) {
      sprintf(TIFuseFarmErrStr, "FuseFarmGet::ERROR - Couldn't find label %s in the pattern %s, "
                                "on row %d of thread %d in the current active pattern sequence.\n", 
                                EV_NS(start_label), PatternName.getSafeString(), DefRowInThread, ThreadNum);
      EVm_error(TIFuseFarmErrStr, __FILE__, __LINE__);
      return FALSE;  
  }
  if (PatternName.isEmpty()) {
      sprintf(TIFuseFarmErrStr, "FuseFarmGet::ERROR - Couldn't find pattern on row %d of thread %d "
                                "in the current active pattern sequence.\n", DefRowInThread, ThreadNum);
      EVm_error(TIFuseFarmErrStr, __FILE__, __LINE__);
      return FALSE;  
  }

  int32 startcycle = PLID.Cycles();

  //Call the etic
  result = capture_all_cycles(MyOutPin, ThreadNum, numexecs, pack, startcycle, (NUMBITSINROW+3), nfails, &MyData);
  
  if (result < 0) {
      EVm_error("FuseFarmGet::Call to capture_all_cycles etic failed.\n", __FILE__, __LINE__);
      return(FALSE);
  }

  Image.Set(0); // Sets all words of Image to zero

  int len = ( &MyData != NULL) ? MyData.GetNumPoints () : 0; 
  ev_ArrayInt *data = ( &MyData!= NULL) ? MyData.GetIntArray (Site) : NULL;
  if (len == 0 || data == NULL) {
      EVm_error("FuseFarmGet::Length of returned data OR the returned data is empty.\n", __FILE__, __LINE__);
      return(FALSE);
  }

  //Copy the data into an FFRowImage       
  for (int32 pin = 0 ; pin <  Pin.NumPins();  pin++) {
    int32 Word;
    for (Word = 0; Word < MAXWORDS; Word++) 
      Image[(pin*MAXWORDS)+Word] = data[(pin*MAXWORDS)+Word];
    int32 PWord = data[(pin*MAXWORDS)+Word];
    Image.SetProtectBits((PWord & 0x20000000)>>29, (PWord & 0x40000000)>>30, (PWord & 0x80000000)>>31);  
  }

  //Set the rownumn into the image 
  Image.SetRowNum(rowaddr);
  
  return TRUE;
} 

ev_multi_boolean FuseFarmVectorOps::
FuseFarmGet (int32 ThreadNum, const char* start_label, MultiSiteFuseFarmRowImage &MultiSiteImage, evc_Pgid Pin, int32 rowaddr) {

  if (Pin.NumPins() != 1) 
    return FALSE;
  if (strlen(start_label) < 1) 
    return FALSE;


  EV_Pgid MyOutPin(Pin);
  ev_multi_evc_ArrayId MyData;
  int32 numexecs = 1;
  ev_multi_int32 nfails = 0;
  EV_String PatternName;
  EV_String LabelName(start_label);
  EVe_CaptureFails::CFailPacking pack = EVe_CaptureFails::ByPin;  
  int result = -1;


  EV_Plid PLID = GetPLID (ThreadNum, DefRowInThread, LabelName, PatternName);
  if (!(PLID.Valid())) {
      sprintf(TIFuseFarmErrStr, "FuseFarmGet::ERROR - Couldn't find label %s in the pattern %s, "
                                "on row %d of thread %d in the current active pattern sequence.\n", 
                                EV_NS(start_label), PatternName.getSafeString(), DefRowInThread, ThreadNum);
      EVm_error(TIFuseFarmErrStr, __FILE__, __LINE__);
      return FALSE;  
  }
  if (PatternName.isEmpty()) {
      sprintf(TIFuseFarmErrStr, "FuseFarmGet::ERROR - Couldn't find pattern on row %d of thread %d "
                                "in the current active pattern sequence.\n", DefRowInThread, ThreadNum);
      EVm_error(TIFuseFarmErrStr, __FILE__, __LINE__);
      return FALSE;  
  }

  int32 startcycle = PLID.Cycles();

  //Call the etic
  result = capture_all_cycles(MyOutPin, ThreadNum, numexecs, pack, startcycle, (NUMBITSINROW+3), nfails, &MyData);
  
  if (result < 0) {
      EVm_error("FuseFarmGet:: Call to capture_all_cycles etic failed.\n", __FILE__, __LINE__);
      return(FALSE);
  }
  
  int len = ( &MyData != NULL) ? MyData.GetNumPoints () : 0; 
  ev_SiteIterator iter(&EVs_ACTIVE_SITES); 
  for (ev_SiteNumber Site = iter.Start(); !iter.Done(); Site = iter.Next()) {
      ev_ArrayInt *data = ( &MyData!= NULL) ? MyData.GetIntArray (Site) : NULL;
      if (len == 0 || data == NULL) {
         EVm_error("FuseFarmGet:: Length of returned data OR the returned data is empty.\n", __FILE__, __LINE__);
         return(FALSE);
      }
      FuseFarmRowImage &Image = MultiSiteImage[Site];
      if (&Image == NULL) {
         EVm_error("Error with multi-site image.\n", __FILE__, __LINE__);
         return(FALSE);
      }

      Image.Set(0); // Sets all words of Image to zero

      //Copy the data into an FFRowImage       
      for (int32 pin = 0 ; pin <  Pin.NumPins();  pin++) {
         int32 Word;
         for (Word = 0; Word < MAXWORDS; Word++) 
            Image[(pin*MAXWORDS)+Word] = data[(pin*MAXWORDS)+Word];
            int32 PWord = data[(pin*MAXWORDS)+Word];
            Image.SetProtectBits((PWord & 0x20000000)>>29, (PWord & 0x40000000)>>30, (PWord & 0x80000000)>>31);  
      }

      //Set the rownum into the image 
      Image.SetRowNum(rowaddr);
  }

  return TRUE;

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

  (void)pin_type_mix(Pin, types_used, "Voltage_read_types", __FILE__, __LINE__);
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
     str[index++] = ((0x00000001 << ii) & Row) ? 'H' : 'L';
   for ( ii = 0; ii < NUMBLKADDRBITS; ii++) 
     str[index++] = ((0x00000001 << ii) & Block) ? 'H' : 'L';
   for ( ii = 0; ii < pad; ii++) 
     str[index++] = 'L';
   str[index] = '\0'; //Null terminate the string

   if (strlen(str) == NUMBITSINROW) {
     strcpy( RowBlockAddr, str);
     if (DEBUG) printf("\nRowBlockAddr: %s",EV_NS(RowBlockAddr));    
   }
   return;
}


void FuseFarmVectorOps::
BuildProgData(FuseFarmRowImage Image, EV_String paritystr) {

     char datastr[NUMBITSINROW+4];
     Image.PrintToFFarmVecStr(datastr); //Does not include Protect bits
     
     int i = 0;
     int paritylen = 0;
     paritylen = paritystr.length();
   
     if (paritylen > 0) {
       for (i = (paritylen-1); i >= 0; i--) {
         if (paritystr[i] == '1') 
              strcat(datastr, "H"); 
         else strcat(datastr, "L");
       }
     }
       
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
                  boolean bit34, boolean bit33, int32 bit32) {

  //This function deals with C027 technologies.  Add more functions if needed for other technologies.
  //For C027, bits[0:5] = address of row to repair, bit[6] redundancy enable, bit[31] LoadFuseScanChain Disable.


  unsigned32 tmpint = 0; 
  if (rowtorepair <1 || rowtorepair > MAXROWSINBLOCK )
     return -1;
  Image.Set(0); //Clear entire image
  tmpint = rowtorepair & 0x0000003f; //Grab the bottom six bits of current row num.
  tmpint |= 0x00000040; //Add the Redundancy enable bit
  if (loadscanchain)
    tmpint |= 0x80000000; //Add the LoadFuseScanChain disable bit
  Image[0] = tmpint; 
  Image.SetProtectBits(bit34, bit33, bit32);
  Image.SetRowNum(0);
  Image.Flip();
  return 0;
}

// END CLASS DEFINITIONS     ********************************************

