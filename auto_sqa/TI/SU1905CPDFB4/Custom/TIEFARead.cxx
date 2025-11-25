//  Module : TIEFARead.cxx
//  Purpose: Source file for TIEFARead
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "TIEFARead.hxx"
#include "TIEFARead.mid"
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

boolean TIEFARead:: 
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
	 ev_multi_boolean  EVt_test_result = test_patterns((int32) Pattern_index, EV_PATT_NORM, EV_EX_PASS,
																		Ignore_fail_count, TR_NO_FLOAT, evc_RunTime::GetActiveMicroFlowRow(), __FILE__, __LINE__);
	 
  } else {
	 execute_patterns((int32)Pattern_index, TRUE, "Execute", __FILE__, __LINE__);
  }
  
  return(TRUE);
}

void TIEFARead:: 
split4vecs(int32 *vec, int32 &tmpint) {
  for (int ii = 0; ii < 4; ii++){
	 vec[ii] = (tmpint >> ((3-ii)*8)) & 0x000000ff;
  }
}

void TIEFARead::
join4vecs(int32 *vec, int32 &tmpint) {
  tmpint = 0;
  for (int ii = 0; ii < 4; ii++) tmpint |= (vec[ii] &0x000000ff) << ((3-ii)*8);
}

void TIEFARead::
split8vecs(int32 *vec, int32 &tmpint) {
  for (int ii = 0; ii < 8; ii++) vec[ii] = (tmpint >> (ii*4)) & 0x0000000f;
}

int32 TIEFARead::
Offsetvalue(int Instance, int ThreadToUpdate ){
  int32 *error_flag = NULL;
  boolean result = RunPat(ThreadToUpdate,TRUE,0);
  
  if (!result) {
	 EVm_error("TIEfuseDeviceID::ERROR - Running the Efuse Pattern\n", __FILE__, __LINE__);
	 return (tm_rslt)FAIL;
  }
  //Read the Pattern Offset to thread
  int32 MyPatternOffset = tr_read_int(TPA_0, IGSTART, ~Instance, error_flag);
  
  if (error_flag != NULL) {
	 EVm_error("TIEfuseDeviceID::ERROR - Reading Pattern Offset", __FILE__, __LINE__);
	 return (tm_rslt)FAIL;
  }
  return(MyPatternOffset);
}

boolean TIEFARead::
UpdateVectors(FuseImage &Image, int32 Instance, int ThreadToUpdate, int ReferenceVector, int FirstLabel, int32 PatternOffset, EV_Pgid row_pins, int32 selected_vec, int32 Wordcnt ) {
  
  
  int32 *error_flag = NULL;
  int32 PatternPointer;
  int32 tmpint1, tmpint2;
  int32 vec[4];
  int32 ones_vec, zeros_vec;
  if ((FirstLabel%4) || (ReferenceVector%4)) {
	 EVm_error("TIEfuseRepair::ERROR - FirstLabel and ReferenceVector need to be evenly divisible by four!\n", __FILE__, __LINE__);
	 return FALSE;
  }
  
  //Calculate and write the CPM Pointer to point to Reference vectors
  tmpint1 = PatternOffset + ((ReferenceVector  / 4) * 4);
  write_int(FACPMA, row_pins, tmpint1);
  //Read it back and make sure we set it properly
  tmpint2 = tr_read_int(TPA_0, FACPMA, ~Instance, error_flag);
  if (error_flag != NULL || tmpint2 != tmpint1) {
	 EVm_error("TIEfuseRepair::ERROR - Writing Address for Reference Vector", __FILE__, __LINE__);
	 return FALSE;
  }
  
  //Now read the four reference vectors and save LTSA for later
  tmpint1 = tr_read_int(TPA_0, FACPM, ~Instance, error_flag);
  if ((error_flag != NULL || tmpint1 < 0 ) ) {
	 EVm_error("TIEfuseRepair::ERROR - Reading reference Vector", __FILE__, __LINE__);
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
	 EVm_error("TIEfuseRepair::ERROR - Writing Address for First Four Input Vector", __FILE__, __LINE__);          return FALSE;
  }
  
  int32 ImageToWritePtr =0;
  // printf("Variable dump PatternPointer = %d tmpint1= %d tmpint2 = %d Instance = %d FirstLabel =%d PatternOffset =%d \n", PatternPointer, tmpint1, tmpint2, Instance, FirstLabel, PatternOffset);
  for (int32 imgword = 0  ; imgword < Wordcnt  ; imgword++) {
	 int32 ImageToWrite = zeros_vec;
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
	 write_int(FACPMA, row_pins, PatternPointer);
	 write_int(FACPM, row_pins, tmpint1);
	 PatternPointer += 4;
  }
}


boolean TIEFARead::
ReadDieId(FuseImage &Image, int ReadThread, int FirstVector, EV_Pgid out_pins, int32 Array_loc) {
  int32 *error_flag = NULL;
  char ErrString[BUFSIZE];
  int32 PatternPointer;
  int32 vec[8];
  int32 numofpins=out_pins.NumPins();
  // printf("JOHN this is being passed in from the main PROG FirstVector = %d , Array_loc =%d \n ", FirstVector, Array_loc);
  // printf("JOHN this is being passed in from the main PROG ReadThread = %d  \n ", ReadThread);
  //Run the Thread that reads DieId pattern once, so that we can start Pulling fails.
  //Set the IgnoreFailcount so that we don't run out of fail-log memory before we get to FirstVector.
  int32 Ignorefailcnt = (FirstVector/8);
  // printf("JOHN the value of Ignorefailcnt = %d  \n ", Ignorefailcnt);
  boolean result = RunPat(ReadThread,TRUE,Ignorefailcnt);
  
  // if (!result) {
  // EVm_error("TIEfuseDeviceID::ERROR - Running the Efuse Pattern\n", __FILE__, __LINE__);
  // return FALSE;
  // }
  
  //******************************************************************************************
  //Now we start pulling the fail info eight vectors at a time.
  //******************************************************************************************
  Image.Clear();   
  int32 WordToReadPtr = 0;
  // int vec_pointer = (((FirstVector-1)+ (Array_loc*20/8)*8))%1024;  // 20 is the number of cycles to next read
  // int vec_pointer = (((FirstVector-1)+ (Array_loc/8)*8))%1024;  
  int vec_pointer = (FirstVector-1)%1024;  
  // int vec_number = ((FirstVector-1)+ (Array_loc*10))%8;
  //  int vec_number = ((FirstVector)+ Array_loc)%8;
  int vec_number = 1;                        // Always read the second Vec  
  // printf("\n JOHN DEBUG The value of vec_pointer = %d  \n", vec_pointer);	
  // printf("\n JOHN DEBUG The value of vec_number = %d  \n", vec_number);	
  FuseImage ErrorImage;  //A couple of new images. Cleared at Declaration
  for (int32 pin_bits=0; pin_bits < numofpins; pin_bits++) {
	 
	 EV_Pgid DataOutPin = out_pins.GetPin(pin_bits);
	 int32 Instance = DataOutPin.GetTCNum(1);
	 
	 // printf("\n JOHN DEBUG The value of Instance = %d  \n", Instance);	
	 write_int(FALOGP, DataOutPin, vec_pointer);
	 
	 //Read it back and make sure we set it properly.  If it's good, save it.
	 PatternPointer = tr_read_int(TPA_0, FALOGP, ~Instance, error_flag);
	 
	 if (error_flag != NULL || PatternPointer != vec_pointer) {
		EVm_error("TIEfuseDeviceID::ERROR - Writing Address Start of FALOG info", __FILE__, __LINE__);
		return FALSE;
	 }
	 int32 tmp1= tr_read_int(TPA_0, FALOGD, ~Instance, error_flag);
	 split8vecs(vec,tmp1);
	 // printf("\n JOHN DEBUG The value of tmp1 = %d \n", tmp1);	
	 // printf("\n JOHN DEBUG The value of vec[%d] = %d \n", vec_number, vec[vec_number]);	
	 // printf("\n JOHN DEBUG The value of Array[%d]Pin[%d] = %d \n", Array_loc,pin_bits, vec[vec_number]);	
	 if (vec[vec_number] & 0x00000002) Image.Word[0] |= (0x1 << WordToReadPtr++); 
	 else WordToReadPtr++; //Defaults to zero.
	 // printf("\n JOHN DEBUG The value of WordToReadPtr = %d  ", WordToReadPtr);	
  }   
  
  // printf("\n JOHN DEBUG The value of vec_pointer = %d  ", vec_pointer);	
  // printf("\t JOHN DEBUG The value of vec_number = %d  ", vec_number);	
  
  // printf("\n in the readDieId routine Image[%d] =  ", Array_loc);  Image.Print(); 
}   //  End of ReadDieId 

boolean TIEFARead::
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


int32 TIEFARead::
ParseImage(FuseImage &Image, int start_bit, int num_bits) {
  
  int32 value = 0;
  if((start_bit + num_bits) < EFACOLSIZE) {
	 for (int ii = num_bits ; ii> 0  ; ii--) { 
		value |= (((Image.Word[0] >> (start_bit + ii)) & 0x1) << (ii-1));
      // printf("\n JOHN Debug num_bits: %d\tcount:%d\tvalue:%d",num_bits, ii, value);
	 }
  } 
  else
	 {
		printf("\nError: Bit fileds are bigger than an Efuse chain size %d.", EFACOLSIZE);
		value = 0;
	 }
  return value; 
}

/*************  Execute *******************************************/

boolean TIEFARead::Execute( void ){
  
  //############## Run common initialization routine:
  
  if(!EVt_MF_initialization((evm_BaseMFMethod*)this, TM_FUNCTIONAL, "TIEFARead"))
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
  //char* ReadDieID_file = "/home/mdua/Efuse_work/Serrano/Custom/ReadValidbit_sim_file";
  FuseImage ImageFromRead[64], Image_one, Image_zero;
  char buf[BUFSIZE];
  char *tmp = NULL;
  char specdata[BUFSIZE];
  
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
	 int32 WordCount = 4;
	 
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
	 
	 // printf("\n JOHN Debug At This Point row_index = [%d]", row_index);
	 validcheck = 0;
	 for(int32 i2= 0 ; i2 < row_index; i2++) {
		
		EfaRow_addr = row_addr[i2];
		/* Update the EFA row address */
		
		for ( int i3=0; i3 < numpins; i3++){
		  EV_Pgid Pin = RowAddrPins.GetPin(i3);
		  int32 Instance = Pin.GetTCNum(1);
		  
		  // printf("\n JOHN Debug At This Point EfaRow_addr = [%d]", EfaRow_addr);
		  if (EfaRow_addr >> i3 & 0x1){
			 UpdateVectors(Image_one, Instance, ReadPattern_Index, LOAD_REF_VEC,RowAddr_Vec, patofs, Pin,selected_vec,WordCount);
		  }
		  else{ 
			 UpdateVectors(Image_zero, Instance, ReadPattern_Index, LOAD_REF_VEC,RowAddr_Vec, patofs, Pin,selected_vec,WordCount);
		  }
		}
		
		
		// printf("\n JOHN Debug Before the ReadDieId EfaRow_addr = [%d]", EfaRow_addr);
		ReadDieId(ImageFromRead[EfaRow_addr], ReadPattern_Index, Read_Cycle, OutPins, EfaRow_addr);
		boolean result = RunPat(ReadPattern_Index,TRUE,0);
		
		
		// johnn int32 ValidBits = ParseImage(ImageFromRead[EfaRow_addr], 28, 3);
		
		//------- Added this for updating Global Spec for EFA_pre_row<0-63> and EFA_post_row<0-63> on 01-21-2004 --------------
		char str11[BUFSIZE];
		int var2;
		
		if (PreRead) { 
		  // ImageFromRead[EfaRow_addr].Word[0] = 4292902696;
		  if(DataLog) printf("\nEFA_pre_Row[%2d]  =  ", EfaRow_addr);  ImageFromRead[EfaRow_addr].Print(); 
		  var2 = sprintf(str11,"%u", ImageFromRead[EfaRow_addr].Word[0]); 
		  // printf("\n THE VALUE of STR11 = %s \n", str11);
		  sprintf(specdata,"EFA_pre_row%d",EfaRow_addr); 
		  UpdateGlobSpec(specdata,str11); 
		}
		else{
		  // ImageFromRead[EfaRow_addr].Word[0] = 4392900606;
		  if(DataLog) printf("\nEFA_post_Row[%2d]  =  ", EfaRow_addr);  ImageFromRead[EfaRow_addr].Print(); 
		  var2 = sprintf(str11,"%u", ImageFromRead[EfaRow_addr].Word[0]); 
		  sprintf(specdata,"EFA_post_row%d",EfaRow_addr); 
		  UpdateGlobSpec(specdata,str11); 
		} 
		
		
		//---------------------------------------------------------------------------------------------------------------------	 
		/*** Check for valid bits. If valid bits fail bug out ***/
      // johnn   if(ValidBits)  validcheck++;
	 }
  }  //Site
  
  EVm_MF_conclusion();
  if(validcheck) {
	 printf("\nFAIL: Efuse Valid bit check failed!!"); 
	 return ((int) 2);   
  }
  else return ((int) 0);
} // TIEFARead::esExecute */


void TIEFARead::StartUp( void )
{
} // TIEFARead::StartUp */

//------------------------------------------------------------------------------
boolean TIEFARead::ParamCheck( void )
{
  return ((boolean) TRUE);
} // TIEFARead::ParamCheck */

//------------------------------------------------------------------------------
void TIEFARead::Reset( void )
{
} // TIEFARead::Reset */

//------------------------------------------------------------------------------
const char* TIEFARead::CompileDate( void )
{
  return( __DATE__ " " __TIME__ );
} // TIEFARead::CompileDate */

