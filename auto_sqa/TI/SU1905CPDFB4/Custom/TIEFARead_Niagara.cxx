//***********************************************************************
//                         SCCS    INFO
//
//         MODULE          : %M%
//         VERSION NO.     : %I%
//         FILE CREATED    : %H% %T%
//         PREVIOUS DELTA  : %G% %U%
//         SCCS FILE       : %P%
//         copyright         Texas Instruments, Inc.
//
// ************************************************************************
// end SCCS header
//  Module : TIEFARead_Niagara.cxx
//  Purpose: Source file for TIEFARead_Niagara
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "TIEFARead_Niagara.hxx"
#include "TIEFARead_Niagara.mid"
#include <tm_globals.hxx>
#include <etic/EVe_TestPatterns.hxx>
#include <etic/EVe_PinTypeMix.hxx>
#include <etic/EVe_VoltagePs.hxx>
#include <MFMid.hxx>
#include "RedundancySupport.hxx"
#include <etic/EVe_ExecutePatterns.hxx>

#define BUFSIZE  256
#define TOKENS                  " |'`\n\r\t,."
#define EFAROWSIZE 64
#define LOAD_REF_VEC 0
#define EFACOLSIZE 32
#define DEBUG 0
#define DEBUG2 0

extern boolean EVe_GetLabelInfo( int32 ThreadNum, int32 RowInThread, const char *& PatternName,
                          int32 &PatternAddress, int32 &PatternSize, int32 &PatternCount);
extern boolean EVe_ResponseDataReceive(int32 thread, int32 StartCycle, int32 NumCycles, evc_Pgid Pins, evc_ArrayId &Data,
                          int32 &CyclesCollected);

boolean TIEFARead_Niagara:: 
RunPat(int32 Pattern_index, boolean Override_fails, int32 Ignore_fail_count) {
  //----- Check that A pattern sequence is specified
  if (EVt_NUMBER_OF_PATTERN_STOPS == 0) {
     EVm_error("PatternSeq entry object is not specified.\n\tYou need to put the TIDieIDPAtternSeq Pattern Sequence in the entry object", __FILE__, __LINE__);
     return(FALSE);
  }
  //----- Check pattern indexes:
  if (EVm_invalid_pattern_index((int32) Pattern_index, TRUE, __FILE__, __LINE__)) {
     EVm_error("This pattern index is not specified.\n", __FILE__, __LINE__);
     return(FALSE);
  }
  if(!Override_fails){
     ev_multi_boolean  EVt_test_result = test_patterns((int32) Pattern_index, EV_PATT_NORM, EV_EX_PASS, Ignore_fail_count, TR_NO_FLOAT, evc_RunTime::GetActiveMicroFlowRow(), __FILE__, __LINE__);
     
  } else {
     execute_patterns((int32)Pattern_index, TRUE, "Execute", __FILE__, __LINE__);
  }

  return(TRUE);
}
	
void TIEFARead_Niagara:: 
split4vecs(int32 *vec, int32 &tmpint) {
   for (int ii = 0; ii < 4; ii++){
      vec[ii] = (tmpint >> ((3-ii)*8)) & 0x000000ff;
   }
}

void TIEFARead_Niagara::
join4vecs(int32 *vec, int32 &tmpint) {
   tmpint = 0;
   for (int ii = 0; ii < 4; ii++) tmpint |= (vec[ii] &0x000000ff) << ((3-ii)*8);
}
void TIEFARead_Niagara::
join2vecs(int32 *vec, int32 &tmpint) {
   tmpint = 0;
   for (int ii = 4; ii < 8; ii++){
      tmpint |= (vec[ii] &0x0000000f) << ((7-ii)*8);
      // printf("\n JOIN2VEC vec[%d] >>>  %d , tmpint = %d ((7-ii)*8) = %d \n ", ii, vec[ii], tmpint, ((7-ii)*8) );
   }
}

void TIEFARead_Niagara::
split8vecs(int32 *vec, int32 &tmpint) {
   for (int ii = 0; ii < 8; ii++) vec[ii] = (tmpint >> (ii*4)) & 0x0000000f;
}

int32 TIEFARead_Niagara::
Offsetvalue(int Instance, int ThreadToUpdate ){

#if defined (VX4)


  //Get needed info about the pattern
  char LocalErrStr[2048];
  int RowInThread = 0;
  int32 MyPatternOffset, PatternSize, PatternCount;
  int32 labelAddrInPattern,labelCountInPattern,labelCountInThread;

  const char * PatternName = NULL;

  EVe_GetLabelInfo(ThreadToUpdate, RowInThread, PatternName, MyPatternOffset,
		   PatternSize, PatternCount );
  
  // EVe_GetLabelInfo(ThreadToUpdate, RowInThread, StartLabel, PatternName, MyPatternOffset,
  //                  PatternSize, PatternCount, labelAddrInPattern,
  //                  labelCountInPattern, labelCountInThread );
  
  
  if (PatternName == NULL) {
    sprintf(LocalErrStr,"Couldn't find a pattern in row number %d \n"
	    "of thread %d in the current pattern Sequence", RowInThread, ThreadToUpdate);
    EVm_error(LocalErrStr, __FILE__, __LINE__);
    return FALSE;
  }
  
  
#else
  int32 *error_flag = NULL;
  
  boolean result = RunPat(ThreadToUpdate,TRUE,0);
  
  if (!result) {
    EVm_error("TIEfuseRepair_Panther::ERROR - Running the Efuse Pattern\n", __FILE__, __LINE__);
    return (tm_rslt)FAIL;
  }
  //Read the Pattern Offset to thread
  int32 MyPatternOffset = tr_read_int(TPA_0, IGSTART, ~Instance, error_flag);
  
  if (error_flag != NULL) {
    EVm_error("TIEfuseRepair_Panther::ERROR - Reading Pattern Offset", __FILE__, __LINE__);
    return (tm_rslt)FAIL;
  }
  
#endif
  return (MyPatternOffset);
}

boolean TIEFARead_Niagara::
UpdateVectors(FuseImage &Image, int32 Instance, int32 ThreadToUpdate, int ReferenceVector, int FirstLabel, int32 PatternOffset, EV_Pgid row_pins, int32 selected_vec, int32 Wordcnt ) {
  
  int32 *error_flag = NULL;
  int32 PatternPointer;
  int32 tmpint1, tmpint2;
  int32 vec[8];
  for (int32 i =0; i<8; i++) {
    vec[i]=0;
  } 
  int32 ones_vec, zeros_vec;
  if ((FirstLabel%4) || (ReferenceVector%4)) {
    EVm_error("TIEFARead_Niagara::ERROR - FirstLabel and ReferenceVector need to be evenly divisible by four!\n", __FILE__, __LINE__);
    return FALSE;
  }
  
  //Calculate and write the CPM Pointer to point to Reference vectors 
  tmpint1 = PatternOffset + ((ReferenceVector  / 4) * 4);
  
#if defined (VX4)
  
  
  // Since CPM patterns are reloaded, this is required before update the vector memory kkim 4/30/04
  setup_execute_patterns(ThreadToUpdate, ev_MinorId::NIL, __FILE__ , __LINE__); //Do everything but run pattern
  
  write_int(CPMPTR, row_pins, tmpint1);
  //Read it back and make sure we set it properly
  tmpint2 = tr_read_int(TPA_0, CPMPTR, ~Instance, error_flag);
  if (error_flag != NULL || tmpint2 != tmpint1) {
    EVm_error("TIEFARead_Niagara::ERROR - Writing Address for Reference Vector", __FILE__, __LINE__);
    return FALSE;
  }
  
  //Now read the four reference vectors and save LTSA for later
  tmpint1 = tr_read_int(TPA_0, FACPM, ~Instance, error_flag);
  //ev_multi_int    tmp_resplog = read_int((reg_names)FACPM, row_pins, "Read RLM", __FILE__, __LINE__);  // 8 chann
  
  if ((error_flag != NULL || tmpint1 < 0 ) ) {
    EVm_error("TIEFARead_Niagara::ERROR - Reading reference Vector", __FILE__, __LINE__);
    return FALSE;
  }
  split4vecs(vec,tmpint1);
  zeros_vec = vec[0]; ones_vec = vec[2];
  
  //Calculate and write the CPM Pointer to point to First Input vectors 
  tmpint1 = PatternOffset + ((FirstLabel /4)*4);
  write_int(CPMPTR, row_pins, tmpint1);
  
  //Read it back and make sure we set it properly.  If it's good, save it.
  PatternPointer = tr_read_int(TPA_0, CPMPTR, ~Instance, error_flag);
  if (error_flag != NULL || PatternPointer != tmpint1) {
    EVm_error("TIEFARead_Niagara::ERROR - Writing Address for First Four Input Vector", __FILE__, __LINE__);          return FALSE;
  }
 
  int32 ImageToWritePtr =0;
  int32 sec_vec = 0;
  if (DEBUG2) printf("Variable dump PatternPointer = %d tmpint1= %d tmpint2 = %d Instance = %d FirstLabel =%d PatternOffset =%d, Selected_vec = %d  \n", PatternPointer, tmpint1, tmpint2, Instance, FirstLabel, PatternOffset, selected_vec);
  for (int32 imgword = 0  ; imgword < Wordcnt  ; imgword++) { 
    int32 ImageToWrite = zeros_vec;
    if (selected_vec ==0) {
      if (Image.Word[0] & (0x1 << ImageToWritePtr )) {
	// ImageToWrite = ones_vec;
	if (DEBUG2) printf("\n Image.Word[0] = %d ImageToWritePtr =%d \n", Image.Word[0], ImageToWritePtr);
      }
      int32 tmp = (Image.Word[0] >> imgword) & 0x00000001;
      if (DEBUG2) printf("\n THE value of tmp =%d ImageToWritePtr = %d \n", tmp, ImageToWritePtr);
      
      if(tmp) {
	vec[ImageToWritePtr] = ones_vec;
      }
      else
	{
	  vec[ImageToWritePtr] = zeros_vec;
	}
      
      if (sec_vec == 2 ) {
	vec[6] =zeros_vec;
	vec[7] =zeros_vec;
	join2vecs(vec,tmpint1);
	if (DEBUG2) printf("\n JOIN2VECS Routine in Effect for Pattern %d  vec[%d] = %d  tmpint1 = %d  PatternPointer = %d \n\n", PatternOffset, ImageToWritePtr, vec[ImageToWritePtr], tmpint1, PatternPointer );
      }
      else {
	join4vecs(vec,tmpint1);
	if (DEBUG2) printf("\n JOIN4VECS Routine in Effect for Pattern %d  \n\n", PatternOffset);
      }
      
      ImageToWritePtr++;
      //set the current CPM pointer write the data, and Increment the CPM Pointer
      if (DEBUG2) printf("Variable dump PatternPointer2 = %d tmpint1= %d \n", PatternPointer, tmpint1);
      write_int(CPMPTR, row_pins, PatternPointer);
      write_int(FACPM, row_pins, tmpint1);
      if ((ImageToWritePtr > 3) && (sec_vec == 0)) {
	PatternPointer +=4;
	sec_vec = 2;
      }
      if (DEBUG2) printf("Variable dump PatternPointer3 = %d tmpint1= %d \n", PatternPointer, tmpint1);
    } // if selected_vec =0 which means row update
    else  {
      if (Image.Word[0] & (0x1 << ImageToWritePtr )) {
	// ImageToWrite = ones_vec;
	if (DEBUG2) printf("\n Image.Word[0] = %d ImageToWritePtr =%d \n", Image.Word[0], ImageToWritePtr);
      }
      int32 tmp = (Image.Word[0] >> imgword) & 0x00000001;
      if (DEBUG2) printf("\n THE value of tmp =%d ImageToWritePtr = %d \n", tmp, ImageToWritePtr);
      
      // printf("\n Variable dump PatternPointer4 = %d tmpint1= %d \n", PatternPointer, tmpint1);
      for (int ii = 0 ; ii< 4  ; ii++) { 
	vec[ii] = zeros_vec;
      }
      if(tmp) {
	// vec[ImageToWritePtr%4] = ones_vec;
	vec[0] = ones_vec;
	if (DEBUG2) printf(" \n Within the Loop vec[0] = %d \n", vec[0]);
      }
      
      if (DEBUG2) printf(" \n vec[0] = %d \n", vec[0]);
      
      join4vecs(vec,tmpint1);
      ImageToWritePtr++;
      //set the current CPM pointer write the data, and Increment the CPM Pointer
      write_int(CPMPTR, row_pins, PatternPointer);
      write_int(FACPM, row_pins, tmpint1);
      if (DEBUG2) printf("\n Variable dump PatternPointer5 = %d tmpint1= %d \n", PatternPointer, tmpint1);
      // PatternPointer += 24;
      PatternPointer += 16;
    } // if selected_vec ==2 
  }
  
#else

  write_int(FACPMA, row_pins, tmpint1);
  //Read it back and make sure we set it properly
  tmpint2 = tr_read_int(TPA_0, FACPMA, ~Instance, error_flag);
  if (error_flag != NULL || tmpint2 != tmpint1) {
    EVm_error("TIEFARead_Niagara::ERROR - Writing Address for Reference Vector", __FILE__, __LINE__);
    return FALSE;
  }
  
  //Now read the four reference vectors and save LTSA for later
  tmpint1 = tr_read_int(TPA_0, FACPM, ~Instance, error_flag);
  if ((error_flag != NULL || tmpint1 < 0 ) ) {
    EVm_error("TIEFARead_Niagara::ERROR - Reading reference Vector", __FILE__, __LINE__);
    return FALSE;
  }
  split4vecs(vec,tmpint1);
  zeros_vec = vec[0]; ones_vec = vec[2];
  //Calculate and write the CPM Pointer to point to First Input vectors 
  tmpint1 = PatternOffset + ((FirstLabel /4)*4);
  write_int(FACPMA, row_pins, tmpint1);
  
  //Read it back and make sure we set it properly.  If it's good, save it.
  PatternPointer = tr_read_int(TPA_0, FACPMA, ~Instance, error_flag);
  if (error_flag != NULL || PatternPointer != tmpint1) {
    EVm_error("TIEFARead_Niagara::ERROR - Writing Address for First Four Input Vector", __FILE__, __LINE__);          return FALSE;
  }
  int32 ImageToWritePtr =0;
  int32 sec_vec = 0;
  if (DEBUG2) printf("Variable dump PatternPointer = %d tmpint1= %d tmpint2 = %d Instance = %d FirstLabel =%d PatternOffset =%d, Selected_vec = %d  \n", PatternPointer, tmpint1, tmpint2, Instance, FirstLabel, PatternOffset, selected_vec);
  for (int32 imgword = 0  ; imgword < Wordcnt  ; imgword++) { 
    int32 ImageToWrite = zeros_vec;
    if (selected_vec ==0) {
      if (Image.Word[0] & (0x1 << ImageToWritePtr )) {
	// ImageToWrite = ones_vec;
	if (DEBUG2) printf("\n Image.Word[0] = %d ImageToWritePtr =%d \n", Image.Word[0], ImageToWritePtr);
      }
      int32 tmp = (Image.Word[0] >> imgword) & 0x00000001;
      if (DEBUG2) printf("\n THE value of tmp =%d ImageToWritePtr = %d \n", tmp, ImageToWritePtr);
      
      if(tmp) {
	vec[ImageToWritePtr] = ones_vec;
      }
      else
	{
	  vec[ImageToWritePtr] = zeros_vec;
	}
      
      if (sec_vec == 2 ) {
	vec[6] =zeros_vec;
	vec[7] =zeros_vec;
	join2vecs(vec,tmpint1);
	if (DEBUG2) printf("\n JOIN2VECS Routine in Effect for Pattern %d  vec[%d] = %d  tmpint1 = %d  PatternPointer = %d \n\n", PatternOffset, ImageToWritePtr, vec[ImageToWritePtr], tmpint1, PatternPointer );
      }
      else {
	join4vecs(vec,tmpint1);
	if (DEBUG2) printf("\n JOIN4VECS Routine in Effect for Pattern %d  \n\n", PatternOffset);
      }
      
      ImageToWritePtr++;
      //set the current CPM pointer write the data, and Increment the CPM Pointer
      if (DEBUG2) printf("Variable dump PatternPointer2 = %d tmpint1= %d \n", PatternPointer, tmpint1);
      write_int(FACPMA, row_pins, PatternPointer);
      write_int(FACPM, row_pins, tmpint1);
      if ((ImageToWritePtr > 3) && (sec_vec == 0)) {
	PatternPointer +=4;
	sec_vec = 2;
      }
      if (DEBUG2) printf("Variable dump PatternPointer3 = %d tmpint1= %d \n", PatternPointer, tmpint1);
    } // if selected_vec =0 which means row update
    else  {
      if (Image.Word[0] & (0x1 << ImageToWritePtr )) {
	// ImageToWrite = ones_vec;
	if (DEBUG2) printf("\n Image.Word[0] = %d ImageToWritePtr =%d \n", Image.Word[0], ImageToWritePtr);
      }
      int32 tmp = (Image.Word[0] >> imgword) & 0x00000001;
      if (DEBUG2) printf("\n THE value of tmp =%d ImageToWritePtr = %d \n", tmp, ImageToWritePtr);
      
      // printf("\n Variable dump PatternPointer4 = %d tmpint1= %d \n", PatternPointer, tmpint1);
      for (int ii = 0 ; ii< 4  ; ii++) { 
	vec[ii] = zeros_vec;
      }
      if(tmp) {
	// vec[ImageToWritePtr%4] = ones_vec;
	vec[0] = ones_vec;
	if (DEBUG2) printf(" \n Within the Loop vec[0] = %d \n", vec[0]);
      }
      
      if (DEBUG2) printf(" \n vec[0] = %d \n", vec[0]);
      
      join4vecs(vec,tmpint1);
      ImageToWritePtr++;
      //set the current CPM pointer write the data, and Increment the CPM Pointer
      write_int(FACPMA, row_pins, PatternPointer);
      write_int(FACPM, row_pins, tmpint1);
      if (DEBUG2) printf("\n Variable dump PatternPointer5 = %d tmpint1= %d \n", PatternPointer, tmpint1);
      // PatternPointer += 24;
      PatternPointer += 16;
    } // if selected_vec ==2 
  } 
#endif
}
/*
boolean TIEFARead_Niagara::
UpdateVectors(FuseImage &Image, int32 Instance, int32 ThreadToUpdate, int ReferenceVector, int FirstLabel, int32 PatternOffset, EV_Pgid row_pins, int32 selected_vec, int32 Wordcnt ) {
  
  int32 *error_flag = NULL;
  int32 PatternPointer;
  int32 tmpint1, tmpint2;
  int32 vec[8];
  for (int32 i =0; i<8; i++) {
    vec[i]=0;
  } 
  int32 ones_vec, zeros_vec;
  if ((FirstLabel%4) || (ReferenceVector%4)) {
    EVm_error("TIEFARead_Niagara::ERROR - FirstLabel and ReferenceVector need to be evenly divisible by four!\n", __FILE__, __LINE__);
    return FALSE;
  }
  
  //Calculate and write the CPM Pointer to point to Reference vectors 
  tmpint1 = PatternOffset + ((ReferenceVector  / 4) * 4);
  
  
#if defined (VX4)
  
  
  // Since CPM patterns are reloaded, this is required before update the vector memory kkim 4/30/04
  setup_execute_patterns(ThreadToUpdate, ev_MinorId::NIL, __FILE__ , __LINE__); //Do everything but run pattern
  
  write_int(CPMPTR, row_pins, tmpint1);
  //Read it back and make sure we set it properly
  tmpint2 = tr_read_int(TPA_0, CPMPTR, ~Instance, error_flag);
  if (error_flag != NULL || tmpint2 != tmpint1) {
    EVm_error("TIEFARead_Niagara::ERROR - Writing Address for Reference Vector", __FILE__, __LINE__);
    return FALSE;
  }
  
  //Now read the four reference vectors and save LTSA for later
  tmpint1 = tr_read_int(TPA_0, FACPM, ~Instance, error_flag);
  //ev_multi_int    tmp_resplog = read_int((reg_names)FACPM, row_pins, "Read RLM", __FILE__, __LINE__);  // 8 chann
  
  if ((error_flag != NULL || tmpint1 < 0 ) ) {
    EVm_error("TIEFARead_Niagara::ERROR - Reading reference Vector", __FILE__, __LINE__);
    return FALSE;
  }
  split4vecs(vec,tmpint1);
  zeros_vec = vec[0]; ones_vec = vec[2];
  
  //Calculate and write the CPM Pointer to point to First Input vectors 
  tmpint1 = PatternOffset + ((FirstLabel /4)*4);
  write_int(CPMPTR, row_pins, tmpint1);
  
  //Read it back and make sure we set it properly.  If it's good, save it.
  PatternPointer = tr_read_int(TPA_0, CPMPTR, ~Instance, error_flag);
  if (error_flag != NULL || PatternPointer != tmpint1) {
    EVm_error("TIEFARead_Niagara::ERROR - Writing Address for First Four Input Vector", __FILE__, __LINE__);          return FALSE;
  }
  
  int32 ImageToWritePtr =0;
  if (DEBUG) printf("Variable dump PatternPointer = %d tmpint1= %d tmpint2 = %d Instance = %d FirstLabel =%d PatternOffset =%d  vec(0) = %d vec(2) = %d \n", PatternPointer, tmpint1, tmpint2, Instance, FirstLabel, PatternOffset, vec[0], vec[2]);
  for (int32 imgword = 0  ; imgword < Wordcnt  ; imgword++) { 
    int32 ImageToWrite = zeros_vec; 
    int32 kkim1; int32 kkm2;
    if (Image.Word[0] & (0x1 << ImageToWritePtr++ )) ImageToWrite = ones_vec;
    if(selected_vec < 4) {
      for (int ii = 0 ; ii< 4  ; ii++) { 
	vec[ii] = zeros_vec;
      }
      vec[selected_vec] = ImageToWrite;
    }
    else
      {
	for (int ij = 0 ; ij< 4  ; ij++) { 
	  vec[ij] = ImageToWrite;
	}
      }
    
    join4vecs(vec,tmpint1);
    //set the current CPM pointer write the data, and Increment the CPM Pointer
    write_int(CPMPTR, row_pins, PatternPointer);
    // kkim1 = tr_read_int(TPA_0, CPMPTR, ~Instance, error_flag);
    write_int(FACPM, row_pins, tmpint1);
    // kkm2 = tr_read_int(TPA_0, FACPM, ~Instance, error_flag);
    // printf("\n CPMPTR =%d  FACPM = %d tmpint1 = %d \n", kkim1, kkm2, tmpint1);
    PatternPointer += 4;
  }
#else

  write_int(FACPMA, row_pins, tmpint1);
  //Read it back and make sure we set it properly
  tmpint2 = tr_read_int(TPA_0, FACPMA, ~Instance, error_flag);
  if (error_flag != NULL || tmpint2 != tmpint1) {
    EVm_error("TIEFARead_Niagara::ERROR - Writing Address for Reference Vector", __FILE__, __LINE__);
    return FALSE;
  }
  
  //Now read the four reference vectors and save LTSA for later
  tmpint1 = tr_read_int(TPA_0, FACPM, ~Instance, error_flag);
  if ((error_flag != NULL || tmpint1 < 0 ) ) {
    EVm_error("TIEFARead_Niagara::ERROR - Reading reference Vector", __FILE__, __LINE__);
    return FALSE;
  }
  split4vecs(vec,tmpint1);
  zeros_vec = vec[0]; ones_vec = vec[2];
  //Calculate and write the CPM Pointer to point to First Input vectors 
  tmpint1 = PatternOffset + ((FirstLabel /4)*4);
  write_int(FACPMA, row_pins, tmpint1);
  
  //Read it back and make sure we set it properly.  If it's good, save it.
  PatternPointer = tr_read_int(TPA_0, FACPMA, ~Instance, error_flag);
  if (error_flag != NULL || PatternPointer != tmpint1) {
    EVm_error("TIEFARead_Niagara::ERROR - Writing Address for First Four Input Vector", __FILE__, __LINE__);          return FALSE;
  }
  int32 ImageToWritePtr =0;
  int32 sec_vec = 0;
  if (DEBUG2) printf("Variable dump PatternPointer = %d tmpint1= %d tmpint2 = %d Instance = %d FirstLabel =%d PatternOffset =%d, Selected_vec = %d  \n", PatternPointer, tmpint1, tmpint2, Instance, FirstLabel, PatternOffset, selected_vec);
  for (int32 imgword = 0  ; imgword < Wordcnt  ; imgword++) { 
    int32 ImageToWrite = zeros_vec;
    if (selected_vec ==0) {
      if (Image.Word[0] & (0x1 << ImageToWritePtr )) {
	// ImageToWrite = ones_vec;
	if (DEBUG2) printf("\n Image.Word[0] = %d ImageToWritePtr =%d \n", Image.Word[0], ImageToWritePtr);
      }
      int32 tmp = (Image.Word[0] >> imgword) & 0x00000001;
      if (DEBUG2) printf("\n THE value of tmp =%d ImageToWritePtr = %d \n", tmp, ImageToWritePtr);
      
      if(tmp) {
	vec[ImageToWritePtr] = ones_vec;
      }
      else
	{
	  vec[ImageToWritePtr] = zeros_vec;
	}
      
      if (sec_vec == 2 ) {
	vec[6] =zeros_vec;
	vec[7] =zeros_vec;
	join2vecs(vec,tmpint1);
	if (DEBUG2) printf("\n JOIN2VECS Routine in Effect for Pattern %d  vec[%d] = %d  tmpint1 = %d  PatternPointer = %d \n\n", PatternOffset, ImageToWritePtr, vec[ImageToWritePtr], tmpint1, PatternPointer );
      }
      else {
	join4vecs(vec,tmpint1);
	if (DEBUG2) printf("\n JOIN4VECS Routine in Effect for Pattern %d  \n\n", PatternOffset);
      }
      
      ImageToWritePtr++;
      //set the current CPM pointer write the data, and Increment the CPM Pointer
      if (DEBUG2) printf("Variable dump PatternPointer2 = %d tmpint1= %d \n", PatternPointer, tmpint1);
      write_int(FACPMA, row_pins, PatternPointer);
      write_int(FACPM, row_pins, tmpint1);
      if ((ImageToWritePtr > 3) && (sec_vec == 0)) {
	PatternPointer +=4;
	sec_vec = 2;
      }
      if (DEBUG2) printf("Variable dump PatternPointer3 = %d tmpint1= %d \n", PatternPointer, tmpint1);
    } // if selected_vec =0 which means row update
    else  {
      if (Image.Word[0] & (0x1 << ImageToWritePtr )) {
	// ImageToWrite = ones_vec;
	if (DEBUG2) printf("\n Image.Word[0] = %d ImageToWritePtr =%d \n", Image.Word[0], ImageToWritePtr);
      }
      int32 tmp = (Image.Word[0] >> imgword) & 0x00000001;
      if (DEBUG2) printf("\n THE value of tmp =%d ImageToWritePtr = %d \n", tmp, ImageToWritePtr);
      
      // printf("\n Variable dump PatternPointer4 = %d tmpint1= %d \n", PatternPointer, tmpint1);
      for (int ii = 0 ; ii< 4  ; ii++) { 
	vec[ii] = zeros_vec;
      }
      if(tmp) {
	// vec[ImageToWritePtr%4] = ones_vec;
	vec[0] = ones_vec;
	if (DEBUG2) printf(" \n Within the Loop vec[0] = %d \n", vec[0]);
      }
      
      if (DEBUG2) printf(" \n vec[0] = %d \n", vec[0]);
      
      join4vecs(vec,tmpint1);
      ImageToWritePtr++;
      //set the current CPM pointer write the data, and Increment the CPM Pointer
      write_int(FACPMA, row_pins, PatternPointer);
      write_int(FACPM, row_pins, tmpint1);
      if (DEBUG2) printf("\n Variable dump PatternPointer5 = %d tmpint1= %d \n", PatternPointer, tmpint1);
      // PatternPointer += 24;
      PatternPointer += 16;
    } // if selected_vec ==2 
  } 
#endif
}*/

static boolean FuseFarmGet (int32 ThreadNum, int32 FirstCycle, FuseImage &Image , evc_Pgid Pin, int32 Site = 1 ) 
{
  if ((&Image == NULL) || (ThreadNum < 0) || (ThreadNum > EVt_NUMBER_OF_PATTERN_STOPS)) 
     return FALSE;

 if ((FirstCycle == TR_NO_INT) || (FirstCycle < 0))
     return FALSE;

  int32 NumBitsInChain = 32;
  int32 ii = 0;

  //Call the etic
  evc_ArrayId  MyData; int32 CyclesCollected = -1;
  
  EVe_ResponseDataReceive(ThreadNum, FirstCycle -1, NumBitsInChain, Pin, MyData,  CyclesCollected);


  int32 numsites = EV_CURTP->GetActiveSites().NumberOfSites();
  if (CyclesCollected != NumBitsInChain*Pin.NumPins()*numsites) {
    EVm_error("FuseFarmGet() didn't get the right amount of data.\n", __FILE__, __LINE__);
    return FALSE;
  }

  //Image.Set(0); // Sets all words of Image to zero

  int len = ( &MyData != NULL) ? MyData.GetNumPoints () : 0; 
  ev_ArrayInt *data = ( &MyData!= NULL) ? MyData.GetIntArray (Site) : NULL;
  if (len == 0 || data == NULL) {
    EVm_error("FuseFarmGet()- Error with data array.\n", __FILE__, __LINE__);
    return FALSE;
  }
  Image.Clear();
 
 for (int32 pin = 0 ; pin <  Pin.NumPins();  pin++) {
    int32 Word;
    for (Word = 0; Word < MAXWORDS; Word++) 
      Image.Word[(pin*MAXWORDS)+Word] = data[(pin*MAXWORDS)+Word];
 }      

 return TRUE;
}


boolean TIEFARead_Niagara::
ReadDieId(FuseImage &Image, EfuseThreads ReadThread, int FirstVector, evc_Pgid out_pins, int32 Array_loc) {
   int32 *error_flag = NULL;
   char ErrString[BUFSIZE];
   int32 PatternPointer;
   int32 vec[8];
   int32 numofpins=out_pins.NumPins();
         
   for (int32 i =0; i<8; i++) {
      vec[i]=0;
   } 

#if defined (VX4)

   /**************************** Imported code from TIEfuseSupport ******************************************/

   int32 NumBitsInChain= 1; //added by kk 4/27/04
   int32 site = 1;           //added by kk 4/27/04
   int vec_number = 1;
   int32 WordToReadPtr = 0;
   

   //Check Args
   if ((&Image == NULL) || (ReadThread < 0) || (ReadThread > EVt_NUMBER_OF_PATTERN_STOPS))
     return FALSE;
   if ((FirstVector == TR_NO_INT) || (FirstVector < 0))
     return FALSE;
   // if ( !(out_pins.Valid())  || !(out_pins.IsPin()) )
   // return FALSE;
   
   evc_ArrayId MyData;
   int32 NumCyclesCollected = 0;
   
   //Call EVe_ResponseDataReceive etic
   if (FALSE == EVe_ResponseDataReceive(ReadThread, (FirstVector), vec_number, out_pins, MyData, NumCyclesCollected)) {
     EVm_error("ReadChain:: Call to EVe_ResponseDataReceive failed.\n", __FILE__, __LINE__);
     return FALSE;
   }
   
   //Verify valid data returned.
   int32 numsites = EV_CURTP->GetActiveSites().NumberOfSites();
   if (NumCyclesCollected != vec_number*out_pins.NumPins()*numsites) {
     EVm_error("ReadChain:: EVe_ResponseDataReceive didn't return the right amount of data.\n", __FILE__, __LINE__);
     return FALSE;
   }
   
   //Image.Set(0); // Sets all words of Image to zero
   
   int len = ( &MyData != NULL) ? MyData.GetNumPoints () : 0;
   ev_ArrayInt *data = ( &MyData!= NULL) ? MyData.GetIntArray (site) : NULL;
   if (len == 0 || data == NULL) {
     EVm_error("ReadChain:: Error with data array returned by EVe_ResponseDataReceive.\n", __FILE__, __LINE__);
     return FALSE;
   }
   
   //Copy the data into Image
   Image.Clear(); // Sets all words of Image to zero
   for (int32 pin = 0 ; pin <  out_pins.NumPins();  pin++)
     // Image.Word[0] |= (data[pin] & 0x80000000) >> pin; //kk 4/27/04
     Image.Word[0] |= (data[pin] & 0x80000000) >> (out_pins.NumPins() - 1 - pin); //kk 4/27/04
   return TRUE;
   
#else
   //Run the Thread that reads DieId pattern once, so that we can start Pulling fails.
   //Set the IgnoreFailcount so that we don't run out of fail-log memory before we get to FirstVector.
   // PUT THIS IN MAIN LOOP SO THAT WE DON't RUN the PATTERN Excessively....john

   ///  MJF NOTE
   ///  This line with Ignorefailcnt is completely meaningless
   ///  As when RunPat is executed with second parameter true, you fall into an else statement that never uses
   ///  IgnoreFailCount
   ///  MJF NOTE
   
   //        int32 Ignorefailcnt = (FirstVector/8);
   int32 Ignorefailcnt = 666;
   boolean result = RunPat(ReadThread,TRUE,Ignorefailcnt);
   if (!result) {
     EVm_error("TIEFARead_Niagara::ERROR - Running the Efuse Pattern\n", __FILE__, __LINE__);
     return FALSE;
   }
   
   //******************************************************************************************
   //Now we start pulling the fail info eight vectors at a time.
   //******************************************************************************************
   Image.Clear();   
   // int32 WordToReadPtr = 0;
   int32 WordToReadPtr = 31;
   // int vec_number = 1;   
   FuseImage ErrorImage;  //A couple of new images. Cleared at Declaration
   EV_Pgid DataOutPin = out_pins.GetPin(0);
   int32 Instance = DataOutPin.GetTCNum(1);
   for (int32 loop4t=0; loop4t < 4; loop4t++) {
     // int vec_pointer = (FirstVector-1)%1024 + loop4t*8 + 89;  
     // MJF               int vec_pointer = (FirstVector-1)/1024 + loop4t*8 + 89;  
     
     int vec_pointer = (FirstVector - 1) % 1024 + loop4t*8;
     
     if (DEBUG) printf("\n  vec_pointer = %d   \n ", vec_pointer);
     write_int(FALOGP, DataOutPin, vec_pointer);
     
     //Read it back and make sure we set it properly.  If it's good, save it.
     PatternPointer = tr_read_int(TPA_0, FALOGP, ~Instance, error_flag);
     if (DEBUG) printf("\n  PatternPointer = %d   vec_pointer = %d   \n ", PatternPointer,vec_pointer);
     
     if (error_flag != NULL || PatternPointer != vec_pointer) {
       EVm_error("TIEFARead_Niagara::ERROR - Writing Address Start of FALOG info", __FILE__, __LINE__);
       return FALSE;
     }
     int32 tmp1= tr_read_int(TPA_0, FALOGD, ~Instance, error_flag);
     
     if (DEBUG) printf("\n  tmp1 = %d   \n ", tmp1);
     split8vecs(vec,tmp1);
     for (int32 vec_number= 0; vec_number < 8; vec_number++){
       if (vec[vec_number] & 0x00000002) {
	 if(DEBUG) printf("\n IN VEC vec[%d] = %d \n", vec_number,vec[vec_number]);
	 Image.Word[0] |= (0x1 << WordToReadPtr--); 
	 if(DEBUG) printf("\n IN VEC WordToReadPtr = %d \n", WordToReadPtr);
       }
       else {
	 if (DEBUG) printf("\n WordToReadPtr = %d \n", WordToReadPtr);
	 Image.Word[0] |= (0x0 << WordToReadPtr--); 
       }
     }
   }   
   
#endif
   if (DEBUG) {
     printf("\n in the readDieId routine Image[%d] =  ", Array_loc);  Image.Print(); 
   }
}   //  End of ReadDieId 

boolean TIEFARead_Niagara::
UpdateGlobSpec(char * Spec, char * value) {
   double result;
   char ExprToSend[BUFSIZE];
   char ExprToRecieve[BUFSIZE];

   sprintf(ExprToSend, "%s->%s",value,Spec);
   if (DEBUG) fprintf(stderr, "UpdateSpec: Attempting to set %s = %s\n",Spec,value);

   if (InstantExpr((const char *)Spec, EXPR_ANY, result,  ExprToRecieve, BUFSIZE)) {
       if (InstantExpr((const char *)ExprToSend,EXPR_ANY,result,ExprToRecieve,BUFSIZE)) {

         // printf("Set Spec:  %s\n\n",ExprToSend);
          return TRUE;
       }
   } else {
       if (DEBUG) printf("****WARNING:following spec is not declared: %s\n",Spec);
   }
  return FALSE;
}
boolean UpdateGlobSpec_string(char * Spec, char * value) {
   double result;
   char ExprToSend[BUFSIZE];
   char ExprToRecieve[BUFSIZE];

   sprintf(ExprToSend, "'%s'->%s",value,Spec);
   if (DEBUG) fprintf(stderr, "UpdateSpec: Attempting to set %s = %s\n",Spec,value);

   if (InstantExpr((const char *)Spec, EXPR_ANY, result,  ExprToRecieve, BUFSIZE)) {
       if (InstantExpr((const char *)ExprToSend,EXPR_ANY,result,ExprToRecieve,BUFSIZE)) {

         // printf("Set Spec:  %s\n\n",ExprToSend);
          return TRUE;
       }
   } else {
       if (DEBUG) printf("****WARNING:following spec is not declared: %s\n",Spec);
   }
  return FALSE;
}


int32 TIEFARead_Niagara::
ParseImage(FuseImage &Image, int start_bit, int num_bits) {

  if (num_bits <= 0) { printf("\nError: num_bits cannot be zero or less in call to ParseImage\n"); return (-1);}
  if (start_bit+num_bits > 32) { printf("\nError: start_bit+num_bits cannot be 32 or more in call to ParseImage... start_bit = %d, num_bits = %d.\n", start_bit, num_bits); return (-1);}

  return (int32)(Image.Word[0] >> start_bit) & ((1 << num_bits)-1);
}

void TIEFARead_Niagara::
GetCacheInfo(FuseImage &Image) {

  char *CacheType;
  char strmjf[BUFSIZE];

  int32 parity = ParseImage(Image, 28, 1);
  int32 cache = ParseImage(Image, 22, 6);
  int32 solution = 0;
  int32 section = 0;
  int32 row = 0;
  int32 colum = 0;
  int32 odd_even = 0;
  int32 ValidBits ;

// printf("\n THE Value of cache = %d \n", cache );
// printf("\n THE Value of parity = %d \n", parity );
  switch (cache)
  {                                                                
     case 0 : CacheType = "Icache_0";
              solution = ParseImage(Image, 1, 16);
              section  = ParseImage(Image, 13, 1);
              if (section) {
                        row 	= 999;
              		colum   = ParseImage(Image, 1, 8);
                        }
               else {
              		row      = ParseImage(Image, 1, 8);
              		colum    = 999;
                    }
      //        printf("\t Cache=%s\t P=%d\t  Col=%d\t Row=%d\t Sol=%d",
      //                  CacheType, parity, colum,   row,    solution);
              break;
     case 1 : CacheType = "Icache_1";
              solution = ParseImage(Image, 1, 16);
              section  = ParseImage(Image, 13, 1);
              if (section) {
                        row 	= 999;
              		colum   = ParseImage(Image, 1, 8);
                        }
               else {
              		row      = ParseImage(Image, 1, 8);
              		colum    = 999;
                    }
     //         printf("\tCache=%s\t P=%d\t  Col=%d\t Row=%d\t Sol=%d",
     //                   CacheType, parity, colum,   row,    solution);
              break;
     case 2 : CacheType = "Icache_2";
              solution = ParseImage(Image, 1, 16);
              section  = ParseImage(Image, 13, 1);
              if (section) {
                        row 	= 999;
              		colum   = ParseImage(Image, 1, 8);
                        }
               else {
              		row      = ParseImage(Image, 1, 8);
              		colum    = 999;
                    }
       //       printf("\tCache=%s\t P=%d\t  Col=%d\t Row=%d\t Sol=%d",
       //                 CacheType, parity, colum,   row,    solution);
              break;
     case 3 : CacheType = "Icache_3";
              solution = ParseImage(Image, 1, 16);
              section  = ParseImage(Image, 13, 1);
              if (section) {
                        row 	= 999;
              		colum   = ParseImage(Image, 1, 8);
                        }
               else {
              		row      = ParseImage(Image, 1, 8);
              		colum    = 999;
                    }
      //        printf("\tCache=%s\t P=%d\t  Col=%d\t Row=%d\t Sol=%d",
      //                  CacheType, parity, colum,   row,    solution);
              break;
     case 4 : CacheType = "Icache_4";
              solution = ParseImage(Image, 1, 16);
              section  = ParseImage(Image, 13, 1);
              if (section) {
                        row 	= 999;
              		colum   = ParseImage(Image, 1, 8);
                        }
               else {
              		row      = ParseImage(Image, 1, 8);
              		colum    = 999;
                    }
      //        printf("\tCache=%s\t P=%d\t  Col=%d\t Row=%d\t Sol=%d",
      //                 CacheType, parity, colum,   row,    solution);
              break;
     case 5 : CacheType = "Icache_5";
              solution = ParseImage(Image, 1, 16);
              section  = ParseImage(Image, 13, 1);
              if (section) {
                        row 	= 999;
              		colum   = ParseImage(Image, 1, 8);
                        }
               else {
              		row      = ParseImage(Image, 1, 8);
              		colum    = 999;
                    }
      //       printf("\tCache=%s\t P=%d\t  Col=%d\t Row=%d\t Sol=%d",
      //                CacheType, parity, colum,   row,    solution);
              break;
     case 6 : CacheType = "Icache_6";
              solution = ParseImage(Image, 1, 16);
              section  = ParseImage(Image, 13, 1);
              if (section) {
                        row 	= 999;
              		colum   = ParseImage(Image, 1, 8);
                        }
               else {
              		row      = ParseImage(Image, 1, 8);
              		colum    = 999;
                    }
     //         printf("\tCache=%s\t P=%d\t  Col=%d\t Row=%d\t Sol=%d",
     //                  CacheType, parity, colum,   row,    solution);
              break;
     case 7 : CacheType = "Icache_7";
              solution = ParseImage(Image, 1, 16);
              section  = ParseImage(Image, 13, 1);
              if (section) {
                        row 	= 999;
              		colum   = ParseImage(Image, 1, 8);
                        }
               else {
              		row      = ParseImage(Image, 1, 8);
              		colum    = 999;
                    }
     //         printf("\tCache=%s\t P=%d\t  Col=%d\t Row=%d\t Sol=%d",
     //                  CacheType, parity, colum,   row,    solution);
              break;
     case 8 : CacheType = "Dcache_0";
              solution = ParseImage(Image, 1, 16);
              section  = ParseImage(Image, 13, 1);
              if (section) {
                        row 	= 999;
              		colum   = ParseImage(Image, 1, 8);
                        }
               else {
              		row      = ParseImage(Image, 1, 8);
              		colum    = 999;
                    }
      //        printf("\tCache=%s\t P=%d\t  Col=%d\t Row=%d\t Sol=%d",
      //                 CacheType, parity, colum,   row,    solution);
              break;
     case 9 : CacheType = "Dcache_1";
              solution = ParseImage(Image, 1, 16);
              section  = ParseImage(Image, 13, 1);
              if (section) {
                        row 	= 999;
              		colum   = ParseImage(Image, 1, 8);
                        }
               else {
              		row      = ParseImage(Image, 1, 8);
              		colum    = 999;
                    }
      //        printf("\tCache=%s\t P=%d\t  Col=%d\t Row=%d\t Sol=%d",
      //                 CacheType, parity, colum,   row,    solution);
              break;
     case 10 : CacheType = "Dcache_2";
              solution = ParseImage(Image, 1, 16);
              section  = ParseImage(Image, 13, 1);
              if (section) {
                        row 	= 999;
              		colum   = ParseImage(Image, 1, 8);
                        }
               else {
              		row      = ParseImage(Image, 1, 8);
              		colum    = 999;
                    }
      //        printf("\tCache=%s\t P=%d\t  Col=%d\t Row=%d\t Sol=%d",
      //                 CacheType, parity, colum,   row,    solution);
              break;
     case 11 : CacheType = "Dcache_3";
              solution = ParseImage(Image, 1, 16);
              section  = ParseImage(Image, 13, 1);
              if (section) {
                        row 	= 999;
              		colum   = ParseImage(Image, 1, 8);
                        }
               else {
              		row      = ParseImage(Image, 1, 8);
              		colum    = 999;
                    }
       //       printf("\tCache=%s\t P=%d\t  Col=%d\t Row=%d\t Sol=%d",
       //                CacheType, parity, colum,   row,    solution);
              break;
     case 12 : CacheType = "Dcache_4";
              solution = ParseImage(Image, 1, 16);
              section  = ParseImage(Image, 13, 1);
              if (section) {
                        row 	= 999;
              		colum   = ParseImage(Image, 1, 8);
                        }
               else {
              		row      = ParseImage(Image, 1, 8);
              		colum    = 999;
                    }
       //       printf("\tCache=%s\t P=%d\t  Col=%d\t Row=%d\t Sol=%d",
       //                CacheType, parity, colum,   row,    solution);
              break;
     case 13 : CacheType = "Dcache_5";
              solution = ParseImage(Image, 1, 16);
              section  = ParseImage(Image, 13, 1);
              if (section) {
                        row 	= 999;
              		colum   = ParseImage(Image, 1, 8);
                        }
               else {
              		row      = ParseImage(Image, 1, 8);
              		colum    = 999;
                    }
       //       printf("\tCache=%s\t P=%d\t  Col=%d\t Row=%d\t Sol=%d",
       //                CacheType, parity, colum,   row,    solution);
              break;
     case 14 : CacheType = "Dcache_6";
              solution = ParseImage(Image, 1, 16);
              section  = ParseImage(Image, 13, 1);
              if (section) {
                        row 	= 999;
              		colum   = ParseImage(Image, 1, 8);
                        }
               else {
              		row      = ParseImage(Image, 1, 8);
              		colum    = 999;
                    }
      //        printf("\tCache=%s\t P=%d\t  Col=%d\t Row=%d\t Sol=%d",
     //                  CacheType, parity, colum,   row,    solution);
              break;
     case 15 : CacheType = "Dcache_7";
              solution = ParseImage(Image, 1, 16);
              section  = ParseImage(Image, 13, 1);
              if (section) {
                        row 	= 999;
              		colum   = ParseImage(Image, 1, 8);
                        }
               else {
              		row      = ParseImage(Image, 1, 8);
              		colum    = 999;
                    }
     //         printf("\tCache=%s\t P=%d\t  Col=%d\t Row=%d\t Sol=%d",
     //                  CacheType, parity, colum,   row,    solution);
              break;
     case 16 : CacheType = "L2TagRoutine_0";
              solution = ParseImage(Image, 1, 18);
              section  = ParseImage(Image, 13, 1);
              if (section) {
                        row 	= 999;
              		colum   = ParseImage(Image, 1, 8);
                        }
               else {
              		row      = ParseImage(Image, 1, 8);
              		colum    = 999;
                    }
      //        printf("\tCache=%s\t P=%d\t  Col=%d\t Row=%d\t Sol=%d",
      //                 CacheType, parity, colum,   row,    solution);
              break;
     case 17 : CacheType = "L2TagRoutine_1";
              solution = ParseImage(Image, 1, 18);
              section  = ParseImage(Image, 13, 1);
              if (section) {
                        row 	= 999;
              		colum   = ParseImage(Image, 1, 8);
                        }
               else {
              		row      = ParseImage(Image, 1, 8);
              		colum    = 999;
                    }
       //       printf("\tCache=%s\t P=%d\t  Col=%d\t Row=%d\t Sol=%d",
      //                  CacheType, parity, colum,   row,    solution);
              break;
     case 18 : CacheType = "L2TagRoutine_2";
              solution = ParseImage(Image, 1, 18);
              section  = ParseImage(Image, 13, 1);
              if (section) {
                        row 	= 999;
              		colum   = ParseImage(Image, 1, 8);
                        }
               else {
              		row      = ParseImage(Image, 1, 8);
              		colum    = 999;
                    }
     //         printf("\tCache=%s\t P=%d\t  Col=%d\t Row=%d\t Sol=%d",
     //                  CacheType, parity, colum,   row,    solution);
              break;
     case 19 : CacheType = "L2TagRoutine_3";
              solution = ParseImage(Image, 1, 18);
              section  = ParseImage(Image, 13, 1);
              if (section) {
                        row 	= 999;
              		colum   = ParseImage(Image, 1, 8);
                        }
               else {
              		row      = ParseImage(Image, 1, 8);
              		colum    = 999;
                    }
      //        printf("\tCache=%s\t P=%d\t  Col=%d\t Row=%d\t Sol=%d",
      //                 CacheType, parity, colum,   row,    solution);
              break;
     case 20 : CacheType = "L2DataRoutine_0";
              solution = ParseImage(Image, 1, 20);
              section  = ParseImage(Image, 12, 3);
              if ((section==0) || (section == 2)) {
                        row 	= 999;
              		colum   = ParseImage(Image, 1, 7);
                        }
               else {
              		row      = ParseImage(Image, 1, 7);
              		colum    = 999;
                    }
      //        printf("\tCache=%s\t P=%d\t  Col=%d\t Row=%d\t Sol=%d",
      //                 CacheType, parity, colum,   row,    solution);
              break;
     case 21 : CacheType = "L2DataRoutine_1";
              solution = ParseImage(Image, 1, 20);
              section  = ParseImage(Image, 12, 3);
              if ((section==0) || (section == 2)) {
                        row 	= 999;
              		colum   = ParseImage(Image, 1, 7);
                        }
               else {
              		row      = ParseImage(Image, 1, 7);
              		colum    = 999;
                    }
      //        printf("\tCache=%s\t P=%d\t  Col=%d\t Row=%d\t Sol=%d",
      //                 CacheType, parity, colum,   row,    solution);
              break;
     case 22 : CacheType = "L2DataRoutine_2";
              solution = ParseImage(Image, 1, 20);
              section  = ParseImage(Image, 12, 3);
              if ((section==0) || (section == 2)) {
                        row 	= 999;
              		colum   = ParseImage(Image, 1, 7);
                        }
               else {
              		row      = ParseImage(Image, 1, 7);
              		colum    = 999;
                    }
       //       printf("\tCache=%s\t P=%d\t  Col=%d\t Row=%d\t Sol=%d",
       //                CacheType, parity, colum,   row,    solution);
              break;
     case 23 : CacheType = "L2DataRoutine_3";
              solution = ParseImage(Image, 1, 20);
              section  = ParseImage(Image, 12, 3);
              if ((section==0) || (section == 2)) {
                        row 	= 999;
              		colum   = ParseImage(Image, 1, 7);
                        }
               else {
              		row      = ParseImage(Image, 1, 7);
              		colum    = 999;
                    }
      //        printf("\tCache=%s\t P=%d\t  Col=%d\t Row=%d\t Sol=%d",
      //                 CacheType, parity, colum,   row,    solution);
              break;
      case 24 : CacheType = "Core_Available";
       char avail[BUFSIZE];           
        // core_avail valid blockid

       sprintf(avail, "%u", ParseImage(Image, 0, 8));
       UpdateGlobSpec("efa_core_avail", avail);


                break;



     case 32 :
       char lot[BUFSIZE];
       //tr prevent dieid decode if valid <>7 or 6 or 5
       ValidBits = ParseImage(Image, 29, 3); // printf("\n ValidBits = %d", ValidBits);
       if (ValidBits == 7 || ValidBits == 6 || ValidBits == 5 ){
       sprintf(lot, "%u", ParseImage(Image, 0,22));       
       UpdateGlobSpec("lot_low_efa", lot);
       }
       break;
     case 33 :
       char strtmp[BUFSIZE];
       //tr prevent dieid decode if valid <>7 or 6 or 5
       ValidBits = ParseImage(Image, 29, 3);// printf("\n ValidBits = %d", ValidBits);
       if (ValidBits == 7 || ValidBits == 6 || ValidBits == 5 ){
       sprintf(strtmp, "%u", ParseImage(Image, 0, 2));
       UpdateGlobSpec("lot_high_efa", strtmp);

       sprintf(strtmp, "%u", ParseImage(Image, 2, 5));
       UpdateGlobSpec("wafer_efa", strtmp);

       sprintf(strtmp, "%u", ParseImage(Image, 7, 6));
       // x/y swapped. tr UpdateGlobSpec("devy_efa", strtmp);
       UpdateGlobSpec("devx_efa", strtmp);
       
       sprintf(strtmp, "%u", ParseImage(Image, 13,6));
       // x/y swapped. tr UpdateGlobSpec("devx_efa", strtmp);
       UpdateGlobSpec("devy_efa", strtmp);
       }

       break;
    case 34 :
       char deltavdd[BUFSIZE];
        // Delta Vdd read

       sprintf(deltavdd, "%u", ParseImage(Image, 0, 22));
       UpdateGlobSpec("efa_del_vdd", deltavdd);
 
       break;
    default:  printf("\nWarning: No Valid BlockId....in READEFA Routine");
       break;
  }

}

/*************  Execute *******************************************/
   
int TIEFARead_Niagara::Execute( void ){

   int ValidErrs = 0;
   int ParityErrs = 0;

   //############## Run common initialization routine:
    
   if(!EVt_MF_initialization((evm_BaseMFMethod*)this, TM_FUNCTIONAL, "TIEFARead_Niagara"))
     return((tm_rslt)PARAM_FAIL);
   
   //############# Check additional errors, if enabled:
    
   if(EVt_PARAM_CHECK_ON){
     if(EVt_NUMBER_OF_PATTERN_STOPS == 0) {
       EVm_error( "PatternSeq entry object is not specified.\n\tIt is required to perform this test.", __FILE__, __LINE__ );
       return((tm_rslt)PARAM_FAIL);
     }
     if(!(RowAddrPins.Valid())){
       EVm_error("RowAddrPins is not specified in microflow.\n\tIt is required to perform this test.", __FILE__, __LINE__);
       return((tm_rslt)PARAM_FAIL);
     }
     if(!(OutPins.Valid())){
       EVm_error("OutPins are not specified in microflow.\n\tThey are required to perform this test.", __FILE__, __LINE__);
       return((tm_rslt)PARAM_FAIL);
     }
     if(ReadPattern_Index == TR_NO_INT) {
       EVm_error("ReadPattern_Index is not specified in microflow.\n\tIt is required to perform this test.", __FILE__, __LINE__);
       return((tm_rslt)PARAM_FAIL); 
     }
     if(Read_Cycle == TR_NO_INT) {
       EVm_error("Read_Cycle is not specified in microflow.\n\tIt is required to perform this test.", __FILE__, __LINE__);
       return((tm_rslt)PARAM_FAIL); 
     }
     if(RowAddr_Vec == TR_NO_INT) {
       EVm_error("RowAddr_Vec is not specified in microflow.\n\tIt is required to perform this test.", __FILE__, __LINE__);
       return((tm_rslt)PARAM_FAIL); 
     }
     if(EFA_RowToRead == NULL) {
       EVm_error("EFA_RowToRead is not specified in microflow.\n\tIt is required to perform this test.", __FILE__, __LINE__);
       return((tm_rslt)PARAM_FAIL); 
     }

   }

   char buff[4096];
   int32 row_addr[EFAROWSIZE]; 
   int32 EfaRow_addr=0;
   boolean REadFile = FALSE;
   int32 validcheck = 0;
   char * ReadDieID_file = "./ReadValidbit_sim_file";
   FuseImage ImageFromRead[64], Image_one, Image_zero;
   char buf[BUFSIZE];
   char *tmp = NULL;
   char specdata[BUFSIZE];
   char specdatastr[BUFSIZE];
   
   if(DataLog == TR_NO_INT)
      DataLog = FALSE;

   ev_SiteIterator Iter (&EV_CURTP -> GetActiveSites());

   for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {

      int32 Instance =0; 
      EV_Pgid DataOut = OutPins.GetPin(0); 
      int32 Instance_DataOut = DataOut.GetTCNum(1);
      int32 patofs = Offsetvalue( Instance_DataOut, ReadPattern_Index);
      // int32 patofs = 0; 
      int32 numpins = RowAddrPins.NumPins();
      Image_one.Word[0]  = 0xffffffff;
      Image_zero.Word[0] = 0x0;
   
      int32 row_start = 0; 
      int32 row_end   = EFAROWSIZE; 
      int32 valid_fail =0;
      int32 row_index = 0;         
      int32 start_row = 0;
      int32 end_row = 0;
      int32 selected_vec = 0;
      int32 WordCount = 8;

      strcpy(buf, EFA_RowToRead );

      if(REadFile) {
          int32 lineno = 0;
	  FILE *file = fopen(ReadDieID_file,"r");
	  fgets(buff, sizeof(buff), file);
	  while (!feof(file)){
	        ImageFromRead[lineno].Word[0] = atoi(buff);
	        lineno++;
	        fgets(buff, sizeof(buff), file);
	  }
          fclose(file);
      }

      if (strstr(buf,",") || strstr(buf,"")) { // This is for reading a single array
        tmp = strtok(buf,","); 
        while (tmp != NULL)
        {
           row_addr[row_index] = atoi(tmp);
           tmp = strtok (NULL, TOKENS);
           row_index++;
        }
      }
      if (strstr(buf,".")) { // This is for reading multi-arrays
        row_index = 0;
        tmp = strtok(buf,"."); 
        while (tmp != NULL)
        {
           row_addr[row_index] = atoi(tmp);
           tmp = strtok (NULL, TOKENS);
           row_index++; 
        }
       start_row = row_addr[0];
       end_row = row_addr[1];
       row_index = end_row - start_row + 1;
       for(int32 i = 0; i< row_index; i++){
         row_addr[i] = start_row + i;
       }
      }
     
      // bug out EFA_RowToRead is too big.
      if(row_index > EFAROWSIZE || (row_index + start_row) > EFAROWSIZE){
         printf("\nERROR: Number of EFA_RowToRead is bigger than EFA size[%d]", EFAROWSIZE);
         return ((int) 1);   
      }
         
          if (DEBUG) printf("\n JOHN Debug At This Point row_index = [%d]", row_index);
      validcheck = 0;
      for(int32 i2= 0 ; i2 < row_index; i2++) {
     
         EfaRow_addr = row_addr[i2];
         /* Update the EFA row address */

           EV_Pgid Pin = RowAddrPins.GetPin(0);
           int32 Instance = Pin.GetTCNum(1);
           // Image_one.Word[0]  = EfaRow_addr; 
           Image_one.Word[0] = 0;
           for (int mjf=0; mjf < 6; mjf++) Image_one.Word[0] |= (((EfaRow_addr >> (5-mjf)) & 1) << mjf);

          if (DEBUG) printf("\n JOHN Debug At This Point EfaRow_addr = [%d]", EfaRow_addr);
             UpdateVectors(Image_one, Instance, ReadPattern_Index, LOAD_REF_VEC,RowAddr_Vec, patofs, Pin,selected_vec,WordCount);

         FuseFarmGet ( ReadPattern_Index, Read_Cycle, ImageFromRead[EfaRow_addr], OutPins, site );
         //ReadDieId(ImageFromRead[EfaRow_addr], (EfuseThreads)ReadPattern_Index, Read_Cycle, OutPins, EfaRow_addr);
         boolean result = RunPat(ReadPattern_Index,TRUE,0);

//------- Added this for updating Global Spec for EFA_pre_row<0-63> and EFA_post_row<0-63> on 01-21-2004 --------------
         char str11[BUFSIZE]="";
         char efastr[BUFSIZE]="";
         int var2;
         int var3;

	if (PreRead) { 
         if(DataLog) printf("\nEFA_pre_Row[%2d]  =  ", EfaRow_addr);  ImageFromRead[EfaRow_addr].Print(); 
         var2 = sprintf(str11,"%u", ImageFromRead[EfaRow_addr].Word[0]); 
         sprintf(specdata,"EFA_pre_row%d",EfaRow_addr); 
         UpdateGlobSpec(specdata,str11); 
         
         // added tr 04/25/05
         ImageFromRead[EfaRow_addr].PrintToStr(efastr); 
         sprintf(specdatastr,"EFA_pre_str_row%d",EfaRow_addr); 
     /*    printf("\n specdatastr efastr  %s %s \n\n",specdatastr,efastr); */
         UpdateGlobSpec_string(specdatastr,efastr);


         
	}
	if (PreRead_1A) { 
         if(DataLog) printf("\nEFA_pre_1A_Row[%2d]  =  ", EfaRow_addr);  ImageFromRead[EfaRow_addr].Print(); 
         var2 = sprintf(str11,"%u", ImageFromRead[EfaRow_addr].Word[0]); 
         sprintf(specdata,"EFA_pre_1A_row%d",EfaRow_addr); 
         UpdateGlobSpec(specdata,str11); 
         
         ImageFromRead[EfaRow_addr].PrintToStr(efastr); 
         sprintf(specdatastr,"EFA_pre_1A_str_row%d",EfaRow_addr); 
     /*    printf("\n specdatastr efastr  %s %s \n\n",specdatastr,efastr); */
         UpdateGlobSpec_string(specdatastr,efastr);

	}
	if (PreRead_1B) { 
         if(DataLog) printf("\nEFA_pre_1B_Row[%2d]  =  ", EfaRow_addr);  ImageFromRead[EfaRow_addr].Print(); 
         var2 = sprintf(str11,"%u", ImageFromRead[EfaRow_addr].Word[0]); 
         sprintf(specdata,"EFA_pre_1B_row%d",EfaRow_addr); 
         UpdateGlobSpec(specdata,str11); 

         ImageFromRead[EfaRow_addr].PrintToStr(efastr); 
         sprintf(specdatastr,"EFA_pre_1B_str_row%d",EfaRow_addr); 
     /*    printf("\n specdatastr efastr  %s %s \n\n",specdatastr,efastr); */
         UpdateGlobSpec_string(specdatastr,efastr);
         
	}
	if (PreRead_0) { 
         if(DataLog) printf("\nEFA_pre_0_Row[%2d]  =  ", EfaRow_addr);  ImageFromRead[EfaRow_addr].Print(); 
         var2 = sprintf(str11,"%u", ImageFromRead[EfaRow_addr].Word[0]); 
         sprintf(specdata,"EFA_pre_0_row%d",EfaRow_addr); 
         UpdateGlobSpec(specdata,str11); 

         ImageFromRead[EfaRow_addr].PrintToStr(efastr); 
         sprintf(specdatastr,"EFA_pre_0_str_row%d",EfaRow_addr); 
     /*    printf("\n specdatastr efastr  %s %s \n\n",specdatastr,efastr); */
         UpdateGlobSpec_string(specdatastr,efastr);
         
	}
    
    
    
    
    
    
	if (PostRead) { 
         if(DataLog) printf("\nEFA_post_Row[%2d]  =  ", EfaRow_addr);  ImageFromRead[EfaRow_addr].Print(); 
         var2 = sprintf(str11,"%u", ImageFromRead[EfaRow_addr].Word[0]); 
         sprintf(specdata,"EFA_post_row%d",EfaRow_addr); 
         UpdateGlobSpec(specdata,str11);

         ImageFromRead[EfaRow_addr].PrintToStr(efastr); 
         sprintf(specdatastr,"EFA_post_str_row%d",EfaRow_addr); 
     /*    printf("\n specdatastr efastr  %s %s \n\n",specdatastr,efastr); */
         UpdateGlobSpec_string(specdatastr,efastr);
         
	}
        
	if (PostRead_1A) { 
         if(DataLog) printf("\nEFA_post_1A_Row[%2d]  =  ", EfaRow_addr);  ImageFromRead[EfaRow_addr].Print(); 
         var2 = sprintf(str11,"%u", ImageFromRead[EfaRow_addr].Word[0]); 
         sprintf(specdata,"EFA_post_1A_row%d",EfaRow_addr); 
         UpdateGlobSpec(specdata,str11); 

         ImageFromRead[EfaRow_addr].PrintToStr(efastr); 
         sprintf(specdatastr,"EFA_post_1A_str_row%d",EfaRow_addr); 
   /*      printf("\n specdatastr efastr  %s %s \n\n",specdatastr,efastr);  */
         UpdateGlobSpec_string(specdatastr,efastr);

	}
	if (PostRead_1B) { 
         if(DataLog) printf("\nEFA_post_1B_Row[%2d]  =  ", EfaRow_addr);  ImageFromRead[EfaRow_addr].Print(); 
         var2 = sprintf(str11,"%u", ImageFromRead[EfaRow_addr].Word[0]); 
         sprintf(specdata,"EFA_post_1B_row%d",EfaRow_addr); 
         UpdateGlobSpec(specdata,str11); 

         ImageFromRead[EfaRow_addr].PrintToStr(efastr); 
         sprintf(specdatastr,"EFA_post_1B_str_row%d",EfaRow_addr); 
   /*      printf("\n specdatastr efastr  %s %s \n\n",specdatastr,efastr); */
         UpdateGlobSpec_string(specdatastr,efastr);

	}
	if (PostRead_1N) { 
         if(DataLog) printf("\nEFA_post_1N_Row[%2d]  =  ", EfaRow_addr);  ImageFromRead[EfaRow_addr].Print(); 
         var2 = sprintf(str11,"%u", ImageFromRead[EfaRow_addr].Word[0]); 
         sprintf(specdata,"EFA_post_1N_row%d",EfaRow_addr); 
         UpdateGlobSpec(specdata,str11); 

         ImageFromRead[EfaRow_addr].PrintToStr(efastr); 
         sprintf(specdatastr,"EFA_post_1N_str_row%d",EfaRow_addr); 
     /*    printf("\n specdatastr efastr  %s %s \n\n",specdatastr,efastr); */
         UpdateGlobSpec_string(specdatastr,efastr);

	}

	if (PostRead_0) { 
         if(DataLog) printf("\nEFA_post_0_Row[%2d]  =  ", EfaRow_addr);  ImageFromRead[EfaRow_addr].Print(); 
         var2 = sprintf(str11,"%u", ImageFromRead[EfaRow_addr].Word[0]); 
         sprintf(specdata,"EFA_post_0_row%d",EfaRow_addr); 
         UpdateGlobSpec(specdata,str11); 

         ImageFromRead[EfaRow_addr].PrintToStr(efastr); 
         sprintf(specdatastr,"EFA_post_0_str_row%d",EfaRow_addr); 
     /*    printf("\n specdatastr efastr  %s %s \n\n",specdatastr,efastr); */
         UpdateGlobSpec_string(specdatastr,efastr);

	}

	if (ReadAttempt_1) { 
         if(DataLog) printf("\nEFA_readattempt_1_Row[%2d]  =  ", EfaRow_addr);  ImageFromRead[EfaRow_addr].Print(); 
         var2 = sprintf(str11,"%u", ImageFromRead[EfaRow_addr].Word[0]); 
         sprintf(specdata,"EFA_readattempt_1_row%d",EfaRow_addr); 
         UpdateGlobSpec(specdata,str11); 

         ImageFromRead[EfaRow_addr].PrintToStr(efastr); 
         sprintf(specdatastr,"EFA_readattempt_1_str_row%d",EfaRow_addr); 
     /*    printf("\n specdatastr efastr  %s %s \n\n",specdatastr,efastr); */
         UpdateGlobSpec_string(specdatastr,efastr);

	}

	if (ReadAttempt_2) { 
         if(DataLog) printf("\nEFA_readattempt_2_Row[%2d]  =  ", EfaRow_addr);  ImageFromRead[EfaRow_addr].Print(); 
         var2 = sprintf(str11,"%u", ImageFromRead[EfaRow_addr].Word[0]); 
         sprintf(specdata,"EFA_readattempt_2_row%d",EfaRow_addr); 
         UpdateGlobSpec(specdata,str11); 

         ImageFromRead[EfaRow_addr].PrintToStr(efastr); 
         sprintf(specdatastr,"EFA_readattempt_2_str_row%d",EfaRow_addr); 
     /*    printf("\n specdatastr efastr  %s %s \n\n",specdatastr,efastr); */
         UpdateGlobSpec_string(specdatastr,efastr);

	}

	if (ReadAttempt_3) { 
         if(DataLog) printf("\nEFA_readattempt_3_Row[%2d]  =  ", EfaRow_addr);  ImageFromRead[EfaRow_addr].Print(); 
         var2 = sprintf(str11,"%u", ImageFromRead[EfaRow_addr].Word[0]); 
         sprintf(specdata,"EFA_readattempt_3_row%d",EfaRow_addr); 
         UpdateGlobSpec(specdata,str11); 

         ImageFromRead[EfaRow_addr].PrintToStr(efastr); 
         sprintf(specdatastr,"EFA_readattempt_3_str_row%d",EfaRow_addr); 
     /*    printf("\n specdatastr efastr  %s %s \n\n",specdatastr,efastr); */
         UpdateGlobSpec_string(specdatastr,efastr);

	}

	if (ReadAttempt_4) { 
         if(DataLog) printf("\nEFA_readattempt_4_Row[%2d]  =  ", EfaRow_addr);  ImageFromRead[EfaRow_addr].Print(); 
         var2 = sprintf(str11,"%u", ImageFromRead[EfaRow_addr].Word[0]); 
         sprintf(specdata,"EFA_readattempt_4_row%d",EfaRow_addr); 
         UpdateGlobSpec(specdata,str11); 

         ImageFromRead[EfaRow_addr].PrintToStr(efastr); 
         sprintf(specdatastr,"EFA_readattempt_4_str_row%d",EfaRow_addr); 
     /*    printf("\n specdatastr efastr  %s %s \n\n",specdatastr,efastr); */
         UpdateGlobSpec_string(specdatastr,efastr);

	}

	if (ReadAttempt_5) { 
         if(DataLog) printf("\nEFA_readattempt_5_Row[%2d]  =  ", EfaRow_addr);  ImageFromRead[EfaRow_addr].Print(); 
         var2 = sprintf(str11,"%u", ImageFromRead[EfaRow_addr].Word[0]); 
         sprintf(specdata,"EFA_readattempt_5_row%d",EfaRow_addr); 
         UpdateGlobSpec(specdata,str11); 

         ImageFromRead[EfaRow_addr].PrintToStr(efastr); 
         sprintf(specdatastr,"EFA_readattempt_5_str_row%d",EfaRow_addr); 
     /*    printf("\n specdatastr efastr  %s %s \n\n",specdatastr,efastr); */
         UpdateGlobSpec_string(specdatastr,efastr);

	}















        	if (DataLog) GetCacheInfo(ImageFromRead[EfaRow_addr]);

        int32 ValidBits = ParseImage(ImageFromRead[EfaRow_addr], 29, 3);

        if ((ValidBits == 1) || (ValidBits == 2) || (ValidBits == 4)) {  // valid error if only one valid bit blown!
            printf("\t\t VALID ERROR ON ROW %d\n", EfaRow_addr);
            ValidErrs++;
        }
        else if (ValidBits != 0) {  // not =0, and more than 1 bit, so is a valid row!
           int numones = 0;
           for (int qmjf=0; qmjf < 29; qmjf++) 
              numones += ((ImageFromRead[EfaRow_addr].Word[0] >> qmjf) % 2);
	   if (numones < 0) 
 	      numones = -numones;
           if (numones % 2) {   /// PARITY ERROR!!!
          //   printf("\t\t PARITY ERROR ON ROW %d... %d total ones, including parity\n", EfaRow_addr, numones);
             printf("  PARITY ERROR ON ROW %d... %d total ones, including parity", EfaRow_addr, numones);
             ParityErrs++;
           }
        }



         }  // For Each Row  row_index 
//---------------------------------------------------------------------------------------------------------------------	 
         /*** Check for valid bits. If valid bits fail bug out ***/

         printf("\n\n"); //end of array line buffer

   }  //Site
   
   EVm_MF_conclusion();

   if ((ValidErrs != 0) || (ParityErrs != 0)) {
       return (ValidErrs+ParityErrs);   // no need to put this in an if statement, but leaving it here
                                        // so I can do other stuff in this block if I want.
   }
   else return ((int) 0);

} // TIEFARead_Niagara::esExecute */


void TIEFARead_Niagara::StartUp( void )
{
} // TIEFARead_Niagara::StartUp */

//------------------------------------------------------------------------------
boolean TIEFARead_Niagara::ParamCheck( void )
{
      return ((boolean) TRUE);
} // TIEFARead_Niagara::ParamCheck */

//------------------------------------------------------------------------------
void TIEFARead_Niagara::Reset( void )
{
} // TIEFARead_Niagara::Reset */

//------------------------------------------------------------------------------
const char* TIEFARead_Niagara::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TIEFARead_Niagara::CompileDate */

