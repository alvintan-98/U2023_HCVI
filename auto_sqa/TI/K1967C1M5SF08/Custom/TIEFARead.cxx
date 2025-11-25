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
#include "TIRedundancySupport.hxx"
#include <etic/EVe_ExecutePatterns.hxx>

#define BUFSIZE  256
#define TOKENS                  " |'`\n\r\t,."
#define EFAROWSIZE 64
#define LOAD_REF_VEC 0
#define EFACOLSIZE 32
#define DEBUG 0

extern boolean EVe_GetLabelInfo( int32 ThreadNum, int32 RowInThread, const char *& PatternName,
                          int32 &PatternAddress, int32 &PatternSize, int32 &PatternCount);
extern boolean EVe_ResponseDataReceive(int32 thread, int32 StartCycle, int32 NumCycles, evc_Pgid Pins, evc_ArrayId &Data,
                          int32 &CyclesCollected);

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

        Instance;

#if defined (VX4)


        //Get needed info about the pattern
        char LocalErrStr[2048];
        int RowInThread = 0;
        int32 MyPatternOffset, PatternSize, PatternCount;
//         int32 labelAddrInPattern,labelCountInPattern,labelCountInThread;  /* declared but no used */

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

boolean TIEFARead::
UpdateVectors(FuseImage &Image, int32 Instance, int ThreadToUpdate, int ReferenceVector, int FirstLabel, 
              int32 PatternOffset, EV_Pgid row_pins, int32 selected_vec, int32 Wordcnt ) {

   int32 *error_flag = NULL;
   int32 PatternPointer;
   int32 tmpint1, tmpint2;
   int32 vec[4];
   int32 ones_vec, zeros_vec;
   ThreadToUpdate;
   vec;
   
        if ((FirstLabel%4) || (ReferenceVector%4)) {
          EVm_error("TIEfuseRepair_Panther::ERROR - FirstLabel and ReferenceVector need to be evenly divisible by four!\n", __FILE__, __LINE__);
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
           EVm_error("TIEfuseRepair_Panther::ERROR - Writing Address for Reference Vector", __FILE__, __LINE__);
          return FALSE;
        }

        //Now read the four reference vectors and save LTSA for later
        tmpint1 = tr_read_int(TPA_0, FACPM, ~Instance, error_flag);
        //ev_multi_int    tmp_resplog = read_int((reg_names)FACPM, row_pins, "Read RLM", __FILE__, __LINE__);  // 8 chann

        if ((error_flag != NULL || tmpint1 < 0 ) ) {
           EVm_error("TIEfuseRepair_Panther::ERROR - Reading reference Vector", __FILE__, __LINE__);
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
           EVm_error("TIEfuseRepair_Panther::ERROR - Writing Address for First Four Input Vector", __FILE__, __LINE__);          return FALSE
;
         }

        int32 ImageToWritePtr =0;
        if (DEBUG) printf("Variable dump PatternPointer = %d tmpint1= %d tmpint2 = %d Instance = %d FirstLabel =%d PatternOffset =%d  vec(0) = %d vec(2)= %d \n", PatternPointer, tmpint1, tmpint2, Instance, FirstLabel, PatternOffset, vec[0], vec[2]);
        for (int32 imgword = 0  ; imgword < Wordcnt  ; imgword++) {
           int32 ImageToWrite = zeros_vec;
//           int32 kkim1; int32 kkm2;   /* unused variables */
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
           EVm_error("TIEfuseRepair_Panther::ERROR - Writing Address for Reference Vector", __FILE__, __LINE__);
          return FALSE;
        }

        //Now read the four reference vectors and save LTSA for later
        tmpint1 = tr_read_int(TPA_0, FACPM, ~Instance, error_flag);
        if ((error_flag != NULL || tmpint1 < 0 ) ) {
           EVm_error("TIEfuseRepair_Panther::ERROR - Reading reference Vector", __FILE__, __LINE__);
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
           EVm_error("TIEfuseRepair_Panther::ERROR - Writing Address for First Four Input Vector", __FILE__, __LINE__);          return FALSE
;
         }
        int32 ImageToWritePtr =0;
        if (DEBUG) printf("Variable dump PatternPointer = %d tmpint1= %d tmpint2 = %d Instance = %d FirstLabel =%d PatternOffset =%d \n", PatternPointer, tmpint1, tmpint2, Instance, FirstLabel, PatternOffset);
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
#endif
return TRUE;
}
						    

boolean TIEFARead::
ReadDieId(FuseImage &Image, EfuseThreads ReadThread, int FirstVector, evc_Pgid out_pins, int32 Array_loc) {
   int32 *error_flag = NULL;
//   char ErrString[BUFSIZE];   /* defined but not used */
   int32 PatternPointer;
   int32 vec[8];
   int32 numofpins=out_pins.NumPins();
   Array_loc;   /* defined but not processed */
   vec;  /* defined but not processed */ 
   PatternPointer;  /* defined but not used in VX4 */
         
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

/**************************** End of Imported code from TIEfuseSupport ************************************/






/*
              int vec_pointer = (FirstVector)%2048;  

	       write_int(LGPTR, DataOutPin, vec_pointer);

	       //Read it back and make sure we set it properly.  If it's good, save it.
               PatternPointer = tr_read_int(TPA_0, LGPTR, ~Instance, error_flag);

               if (error_flag != NULL || PatternPointer != vec_pointer) {
	           EVm_error("TIEfuseRepair_Panther::ERROR - Writing Address Start of LGPR info", __FILE__, __LINE__);
                   return FALSE;
               }
               int32 tmp1= tr_read_int(TPA_0, FAILSD8, ~Instance, error_flag);
A
*/
	
#else
	//Run the Thread that reads DieId pattern once, so that we can start Pulling fails.
	//Set the IgnoreFailcount so that we don't run out of fail-log memory before we get to FirstVector.
	int32 Ignorefailcnt = (FirstVector/8);
        boolean result = RunPat(ReadThread,TRUE,Ignorefailcnt);

        if (!result) {
	 EVm_error("TIEfuseRepair_Panther::ERROR - Running the Efuse Pattern\n", __FILE__, __LINE__);
	 return FALSE;
	}

	//******************************************************************************************
        //Now we start pulling the fail info eight vectors at a time.
	//******************************************************************************************
        Image.Clear();   
	int32 WordToReadPtr = 0;
        int vec_number = 1;   
	FuseImage ErrorImage;  //A couple of new images. Cleared at Declaration
        for (int32 pin_bits=0; pin_bits < numofpins; pin_bits++) {
               
               EV_Pgid DataOutPin = out_pins.GetPin(pin_bits);
               int32 Instance = DataOutPin.GetTCNum(1);
              int vec_pointer = (FirstVector-1)%1024;  
	       write_int(FALOGP, DataOutPin, vec_pointer);

	       //Read it back and make sure we set it properly.  If it's good, save it.
               PatternPointer = tr_read_int(TPA_0, FALOGP, ~Instance, error_flag);

               if (error_flag != NULL || PatternPointer != vec_pointer) {
	           EVm_error("TIEfuseRepair_Panther::ERROR - Writing Address Start of FALOG info", __FILE__, __LINE__);
                   return FALSE;
               }
               int32 tmp1= tr_read_int(TPA_0, FALOGD, ~Instance, error_flag);
	
     	       split8vecs(vec,tmp1);
               if (vec[vec_number] & 0x00000002) Image.Word[0] |= (0x1 << WordToReadPtr++); 
               else WordToReadPtr++; //Defaults to zero.
               
//        return TRUE;
        }   
        return TRUE;
        
#endif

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

boolean TIEFARead::
UpdateGlobSpecForScalar(char * Spec, int value) {
   double result;
   char ExprToSend[BUFSIZE];
   char ExprToRecieve[BUFSIZE];

   sprintf(ExprToSend, "%d->%s",value,Spec);
   if (DEBUG) fprintf(stderr, "  UpdateSpec: Attempting to set %s = %d\n",Spec,value);

   if (InstantExpr((const char *)Spec, EXPR_INTEGER, result,  ExprToRecieve, BUFSIZE)) {
       if (InstantExpr((const char *)ExprToSend,EXPR_INTEGER,result,ExprToRecieve,BUFSIZE)) {
       
          printf("Set Spec:  %s\n\n",ExprToSend);
          return TRUE;
       }
   } else {
       if (DEBUG) printf("****WARNING:following spec is not declared: %s\n",Spec);
   }
  return FALSE;
}

int32 TIEFARead::
CountBits(FuseImage &Image, int start_bit, int num_bits) {

  int32 bitcount = 0;
  if((start_bit + num_bits) < EFACOLSIZE+1) {

     for (int ii = 0 ; ii < num_bits  ; ii++) {

        if (((Image.Word[0] >> (start_bit + ii)) & 0x1) ==1) { bitcount++; }
       
     }

  }
  else
  {
     printf("\nError: Bit fileds are bigger than an Efuse chain size %d.", EFACOLSIZE);
     bitcount = 0;
  }
return bitcount;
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

void TIEFARead::
GetCacheInfo(FuseImage &Image) {

  char *CacheType;
  int32 parity = ParseImage(Image, 27, 1);
  int32 cache = ParseImage(Image, 22, 5);
  int32 solution = 0;
  int32 section = 0;
  int32 row = 0;
  int32 colum = 0;
  int32 odd_even = 0;
  int32 SMSlot = 0;
  int32 SMSwafer = 0;
  int32 SMSx = 0;
  int32 SMSy = 0;
  int32 Rep_yn = 0;
  int32 SMSFabProcess = 0;
  int temp_1 = 0;
  int temp_2 = 0;
  int temp_3 = 0;
  int temp_4 = 0;
  int temp_5 = 0;
  int temp_6 = 0;
  int temp_7 = 0;
  int temp_8 = 0;
  int temp_9 = 0;
  int temp_10 = 0;
  int temp_11 = 0;
  int temp_12 = 0;
  
// printf("\n THE Value of cache = %d \n", cache );
// printf("\n THE Value of parity = %d \n", parity );
  switch (cache)
  { 
     case 0 : printf("\t Un-used row "); 
              solution = ParseImage(Image, 0, 31);
              if (solution) {
                 printf("\t Bad row ");
              }
              else {
              	 printf("\t Un-used row ");
              }     
              break;
     case 2 : printf("\t Serial ID A "); 
              temp_1 = ParseImage(Image, 0, 22);  // bit 22-1
              temp_2 = ParseImage(Image, -1, 1);  // bit 0
	      SMSlot = ((temp_1 << 1) | temp_2);
              printf("\tLot=%d", SMSlot);
              break;
     case 3 : printf("\t Serial ID B "); 
              SMSFabProcess = ParseImage(Image, 18, 4);
              Rep_yn = ParseImage(Image, 17, 1);
              SMSy = ParseImage(Image, 11, 6);
              SMSx = ParseImage(Image, 5, 6);
              SMSwafer = ParseImage(Image, 0, 5);
	      temp_1 = ParseImage(Image, -1, 1);
              printf("\tFab Process=%d \tRepair=%d \tY=%d \tX=%d \tWafer=%d \tFabLot_bit23=%d", SMSFabProcess, Rep_yn, SMSy, SMSx, SMSwafer, temp_1);     
              // Hai added Oct 12 for updating FabCodeID in global spec
              //UpdateGlobSpecForScalar("FabCodeID",SMSFabProcess); 
              break;
     case 4 : printf("\t Serial ID C "); 
     	      temp_1 = ParseImage(Image, 16, 1);
	      temp_2 = ParseImage(Image, 0, 1);
	      temp_3 = ParseImage(Image, -1, 1);	      
              printf("\tValid=%d \tFabLot_bit5=%d \tFabLot_bit4=%d", temp_1, temp_2, temp_3);     
              break;
     case 5 : printf("\t Speed Data  ");
     	      temp_1 = ParseImage(Image, 10, 12);
	      temp_2 = ParseImage(Image, 0, 7);
	      temp_3 = ParseImage(Image, -1, 1);
	      temp_4 = ((temp_2 << 1) | temp_3);     
              printf("\tReference Voltage for charge pump=%d \tSpeed Data=%d", temp_1, temp_4);     
              break;
     case 6 : printf("\t Program Version  "); 
	      temp_1 = ParseImage(Image, 0, 7);
	      temp_2 = ParseImage(Image, -1, 1);
	      temp_3 = ((temp_1 << 1) | temp_2);     
              printf("\tProgram Revision=%d", temp_3);     
              break;
     case 7 : CacheType = "Dcache_0";
              temp_1 = ParseImage(Image, 18, 1);
              temp_2 = ParseImage(Image, 17, 1);
              temp_3 = ParseImage(Image, 16, 1);
              temp_4 = ParseImage(Image, 14, 2);
              temp_5 = ParseImage(Image, 13, 1);
              temp_6 = ParseImage(Image, 0, 7);
              temp_7 = ParseImage(Image, -1, 1);
	      temp_8 = ((temp_6 << 1) | temp_7);           
              printf("\tRepair_Col_or_row=%d\t Quadrant=%d\t  TB=%d\t Array=%d\t LR=%d\t BA_7_to_0=%d", temp_1, temp_2, temp_3, temp_4, temp_5, temp_8);
              break;
     case 23: CacheType = "Dcache_1";
              temp_1 = ParseImage(Image, 18, 1);
              temp_2 = ParseImage(Image, 17, 1);
              temp_3 = ParseImage(Image, 16, 1);
              temp_4 = ParseImage(Image, 14, 2);
              temp_5 = ParseImage(Image, 13, 1);
              temp_6 = ParseImage(Image, 0, 7);
              temp_7 = ParseImage(Image, 0, 0);
	      temp_8 = ((temp_6 << 1) | temp_7);           	      
              printf("\tRepair_Col_or_row=%d\t Quadrant=%d\t  TB=%d\t Array=%d\t LR=%d\t BA_7_to_0=%d", temp_1, temp_2, temp_3, temp_4, temp_5, temp_8);
              break;
     case 8 : CacheType = "Icache_0";
              temp_1 = ParseImage(Image, 18, 1);
              temp_2 = ParseImage(Image, 17, 1);	      
              temp_3 = ParseImage(Image, 16, 1);      
              temp_4 = ParseImage(Image, 13, 3);
              temp_5 = ParseImage(Image, 12, 1);
              temp_6 = ParseImage(Image, 0, 6);
              temp_7 = ParseImage(Image, -1, 1);
	      temp_8 = ((temp_6 << 1) | temp_7);           	      	      
              printf("\tRepair_Col_or_row=%d\t LR_array=%d\t LR_IO=%d\t Sub_array_pair=%d\t Even_Odd=%d\t BA_6_to_0=%d",temp_1,temp_2,temp_3,temp_4,temp_5,temp_8);
              break;
     case 24: CacheType = "Icache_1";
              temp_1 = ParseImage(Image, 18, 1);
              temp_2 = ParseImage(Image, 17, 1);	      
              temp_3 = ParseImage(Image, 16, 1);      
              temp_4 = ParseImage(Image, 13, 3);
              temp_5 = ParseImage(Image, 12, 1);
              temp_6 = ParseImage(Image, 0, 6);
              temp_7 = ParseImage(Image, -1, 1);
	      temp_8 = ((temp_6 << 1) | temp_7);           	      	      	      
              printf("\tRepair_Col_or_row=%d\t LR_array=%d\t LR_IO=%d\t Sub_array_pair=%d\t Even_Odd=%d\t BA_6_to_0=%d",temp_1,temp_2,temp_3,temp_4,temp_5,temp_8);
              break;
     case 9 : printf("\t T512_11 "); 
              temp_1 = ParseImage(Image, 7, 1);
              temp_2 = ParseImage(Image, 6, 1);
              temp_3 = ParseImage(Image, 0, 6);
              temp_4 = ParseImage(Image, -1, 1);
	      temp_5 = ((temp_3 << 1) | temp_4);           	      	      	      
              printf("\tTB=d%\t LR_array=%d\t Even_Odd=%d\t BA_6_to_0=%d",temp_1,temp_2,temp_5);
              break;
     case 10: printf("\t T512_12 "); 
              temp_1 = ParseImage(Image, 7, 1);
              temp_2 = ParseImage(Image, 6, 1);
              temp_3 = ParseImage(Image, 0, 6);
              temp_4 = ParseImage(Image, -1, 1);
	      temp_5 = ((temp_3 << 1) | temp_4);           	      	      	      	      
              printf("\tTB=d%\t LR_array=%d\t Even_Odd=%d\t BA_6_to_0=%d",temp_1,temp_2,temp_5);
              break;
     case 11: printf("\t T512_13 "); 
              temp_1 = ParseImage(Image, 7, 1);
              temp_2 = ParseImage(Image, 6, 1);
              temp_3 = ParseImage(Image, 0, 6);
              temp_4 = ParseImage(Image, -1, 1);
	      temp_5 = ((temp_3 << 1) | temp_4);           	      	      	          
              printf("\tTB=d%\t LR_array=%d\t Even_Odd=%d\t BA_6_to_0=%d",temp_1,temp_2,temp_5);
              break;
     case 25: printf("\t T512_21 "); 
              temp_1 = ParseImage(Image, 7, 1);
              temp_2 = ParseImage(Image, 6, 1);
              temp_3 = ParseImage(Image, 0, 6);
              temp_4 = ParseImage(Image, -1, 1);
	      temp_5 = ((temp_3 << 1) | temp_4);           	      	      	            
              printf("\tTB=d%\t LR_array=%d\t Even_Odd=%d\t BA_6_to_0=%d",temp_1,temp_2,temp_5);
              break;
     case 26: printf("\t T512_22 "); 
              temp_1 = ParseImage(Image, 7, 1);
              temp_2 = ParseImage(Image, 6, 1);
              temp_3 = ParseImage(Image, 0, 6);
              temp_4 = ParseImage(Image, -1, 1);
	      temp_5 = ((temp_3 << 1) | temp_4);           	      	      	      
              printf("\tTB=d%\t LR_array=%d\t Even_Odd=%d\t BA_6_to_0=%d",temp_1,temp_2,temp_5);
              break;
     case 27: printf("\t T512_23 "); 
              temp_1 = ParseImage(Image, 7, 1);
              temp_2 = ParseImage(Image, 6, 1);
              temp_3 = ParseImage(Image, 0, 6);
              temp_4 = ParseImage(Image, -1, 1);
	      temp_5 = ((temp_3 << 1) | temp_4);           	      	      	      
              printf("\tTB=d%\t LR_array=%d\t Even_Odd=%d\t BA_6_to_0=%d",temp_1,temp_2,temp_5);
              break;
     case 12: printf("\t L2 Tag "); 
              temp_1 = ParseImage(Image, 16, 1);
	      
              if (temp_1) {
                 temp_2 = ParseImage(Image, 14, 2);
                 temp_3 = ParseImage(Image, 10, 1);
                 temp_4 = ParseImage(Image, 8, 2);
                 temp_5 = ParseImage(Image, 7, 1);	 
                 temp_6 = ParseImage(Image, 6, 1);
                 temp_7 = ParseImage(Image, 5, 1);
                 temp_8 = ParseImage(Image, 0, 5);
                 temp_9 = ParseImage(Image, -1, 1);
	         temp_10 = ((temp_8 << 1) | temp_9);           	      	      	      		 
                 printf("\tRepair_Col_or_row=%d\t WAY=%d\t Row_LargeBlock=%d\t SubBlock_selector=%d\t LR_Subarray=%d Even_Odd_Col=%d Replace_both_Col=%d BA_5_to_0=%d",temp_1,temp_2,temp_3,temp_4,temp_5,temp_6,temp_7,temp_10);
              }
              else {
                 temp_2 = ParseImage(Image, 17, 2);
                 temp_3 = ParseImage(Image, 6, 1);
                 temp_4 = ((temp_2 << 1) + temp_3);
                 temp_5 = ParseImage(Image, 14, 2);
                 temp_6 = ParseImage(Image, 10, 1);
                 temp_7 = ParseImage(Image, 8, 2);
                 temp_8 = ParseImage(Image, 0, 6);
                 temp_9 = ParseImage(Image, -1, 1);
	         temp_10 = ((temp_8 << 1) | temp_9);           	      	      	      		 
                 printf("\tRegister=%d\t Repair_Col_or_row=%d\t WAY=%d\t Row_LargeBlock=%d\t SubBlock_selector=%d\t BA_6_to_0=%d",temp_4,temp_1,temp_5,temp_6,temp_7,temp_10);
              }     
              break;
     case 13: printf("\t L2 Data_0 "); 
              temp_1 = ParseImage(Image, 16, 1);
     
              if (temp_1) {		 
                 temp_2 = ParseImage(Image, 17, 1);
                 temp_3 = ParseImage(Image, 13, 3);
                 temp_4 = ParseImage(Image, 12, 1);
                 temp_5 = ParseImage(Image, 10, 2);
                 temp_6 = ParseImage(Image, 8, 2);
                 temp_7 = ParseImage(Image, 7, 1);
                 temp_8 = ParseImage(Image, 6, 1);
                 temp_9 = ParseImage(Image, 0, 6);
                 temp_10 = ParseImage(Image, -1, 1);
	         temp_11 = ((temp_9 << 1) | temp_10);           	      	      	      		 
                 printf("\tChunk=%d\t Repair_Col_or_row=%d\t Column_Array_Select=%d\t All_Column_replace=%d\t LargeBlock_Select=%d\t SubBlock_Select=%d\t LR_Subarray=%d\t Even_Odd_Col=%d\t BA_6_to_0=%d",temp_2,temp_1,temp_3,temp_4,temp_5,temp_6,temp_7,temp_8,temp_11);
              }
              else {
                 temp_2 = ParseImage(Image, 18, 1);
                 temp_3 = ParseImage(Image, 7, 1);		 
                 temp_4 = ParseImage(Image, 6, 1);
                 temp_5 = ((temp_3 << 1) + temp_4);		 
                 temp_6 = ParseImage(Image, 17, 1);
                 temp_7 = ParseImage(Image, 13, 3); 		 
                 temp_8 = ParseImage(Image, 10, 2);		 
                 temp_9 = ParseImage(Image, 8, 2);		 
                 temp_10 = ParseImage(Image, 0, 6);
                 temp_11 = ParseImage(Image, -1, 1);
	         temp_12 = ((temp_10 << 1) | temp_11);           	      	      	      		 
                 printf("\tRegister=%d\t Chunk=%d\t Repair_Col_or_row=%d\t Column_Array_Select=%d\t LargeBlock_Select=%d\t SubBlock_Select=%d\t BA_6_to_0=%d",temp_5,temp_6,temp_1,temp_7,temp_8,temp_9,temp_12);
              }     
              break;
     case 14: printf("\t L2 Data_1 "); 
              temp_1 = ParseImage(Image, 16, 1);
     
              if (temp_1) {		 
                 temp_2 = ParseImage(Image, 17, 1);
                 temp_3 = ParseImage(Image, 13, 3);
                 temp_4 = ParseImage(Image, 12, 1);
                 temp_5 = ParseImage(Image, 10, 2);
                 temp_6 = ParseImage(Image, 8, 2);
                 temp_7 = ParseImage(Image, 7, 1);
                 temp_8 = ParseImage(Image, 6, 1);
                 temp_9 = ParseImage(Image, 0, 6);
                 temp_10 = ParseImage(Image, -1, 1);
	         temp_11 = ((temp_9 << 1) | temp_10);           	      	      	      		 
                 printf("\tChunk=%d\t Repair_Col_or_row=%d\t Column_Array_Select=%d\t All_Column_replace=%d\t LargeBlock_Select=%d\t SubBlock_Select=%d\t LR_Subarray=%d\t Even_Odd_Col=%d\t BA_6_to_0=%d",temp_2,temp_1,temp_3,temp_4,temp_5,temp_6,temp_7,temp_8,temp_11);
              }
              else {
                 temp_2 = ParseImage(Image, 18, 1);
                 temp_3 = ParseImage(Image, 7, 1);		 
                 temp_4 = ParseImage(Image, 6, 1);
                 temp_5 = ((temp_3 << 1) + temp_4);		 
                 temp_6 = ParseImage(Image, 17, 1);
                 temp_7 = ParseImage(Image, 13, 3); 		 
                 temp_8 = ParseImage(Image, 10, 2);		 
                 temp_9 = ParseImage(Image, 8, 2);		 
                 temp_10 = ParseImage(Image, 0, 6);
                 temp_11 = ParseImage(Image, -1, 1);
	         temp_12 = ((temp_10 << 1) | temp_11);           	      	      	      		 
                 printf("\tRegister=%d\t Chunk=%d\t Repair_Col_or_row=%d\t Column_Array_Select=%d\t LargeBlock_Select=%d\t SubBlock_Select=%d\t BA_6_to_0=%d",temp_5,temp_6,temp_1,temp_7,temp_8,temp_9,temp_12);
              }
              break;
     case 15: printf("\t L3 Tag "); 
              temp_1 = ParseImage(Image, 16, 1);
	      
              if (temp_1) {
                 temp_2 = ParseImage(Image, 17, 1);
                 temp_3 = ParseImage(Image, 14, 2);
                 temp_4 = ParseImage(Image, 11, 3);	 
                 temp_5 = ParseImage(Image, 10, 1);		 
                 temp_6 = ParseImage(Image, 8, 2);
                 temp_7 = ParseImage(Image, 7, 1);
                 temp_8 = ParseImage(Image, 6, 1);
                 temp_9 = ParseImage(Image, 0, 6);
                 temp_10 = ParseImage(Image, -1, 1);
	         temp_11 = ((temp_9 << 1) | temp_10);           	      	      	      		 
                 printf("\tEven_Odd_Col=%d\t Repair_Col_or_row=%d\t WAY=%d\t Column_Array=%d\t Row_LargeBlock=%d\t Row_SubBlock=%d\t LR_Subarray=%d\t All_4_replace=%d\t  BA_6_to_0=%d",temp_2,temp_1,temp_3,temp_4,temp_5,temp_6,temp_7,temp_8,temp_11);
              }
              else {
                 temp_2 = ParseImage(Image, 17, 2);
                 temp_3 = ParseImage(Image, 6, 1);
                 temp_4 = ((temp_2 << 1) + temp_3);
                 temp_5 = ParseImage(Image, 14, 2);
                 temp_6 = ParseImage(Image, 11, 3);
                 temp_7 = ParseImage(Image, 10, 1);
                 temp_8 = ParseImage(Image, 8, 2);
                 temp_9 = ParseImage(Image, 0, 6);
                 temp_10 = ParseImage(Image, -1, 1);
	         temp_11 = ((temp_9 << 1) | temp_10);           	      	      	      		 
                 printf("\tRegister=%d\t Repair_Col_or_row=%d\t WAY=%d\t Column_Array=%d\t Row_LargeBlock=%d\t Row_SubBlock=%d\t BA_6_to_0=%d",temp_4,temp_1,temp_5,temp_6,temp_7,temp_8,temp_11);
              }     
              break;
     default: printf("\tWarning: No Valid BlockId....in READEFA Routine");
	      break;
  }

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
   boolean REadFile = TRUE;
   int32 validcheck = 0;
   char * ReadDieID_file = "./ReadValidbit_sim_file";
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
      int32 WordCount = 1;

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
           Instance = Pin.GetTCNum(1);
       
          // printf("\n JOHN Debug At This Point EfaRow_addr = [%d]", EfaRow_addr);
           if (EfaRow_addr >> i3 & 0x1){
             UpdateVectors(Image_one, Instance, ReadPattern_Index, LOAD_REF_VEC,RowAddr_Vec, patofs, Pin,selected_vec,WordCount);
           }
           else{ 
             UpdateVectors(Image_zero, Instance, ReadPattern_Index, LOAD_REF_VEC,RowAddr_Vec, patofs, Pin,selected_vec,WordCount);
           }
         }


          // printf("\n JOHN Debug Before the ReadDieId EfaRow_addr = [%d]", EfaRow_addr);
         ReadDieId(ImageFromRead[EfaRow_addr], (EfuseThreads) ReadPattern_Index, Read_Cycle, OutPins, EfaRow_addr);
         boolean result = RunPat(ReadPattern_Index,TRUE,0);

int32 GoldenParity = 0;
int32 DetermineParity = 0;
int32 ActualParity = 0;
char str11[BUFSIZE];
int var2;
int var3;
int sendvalue = 1;
        int32 ValidBits = ParseImage(ImageFromRead[EfaRow_addr], 28, 3);
	
//---------------------- For Parity check after blown -----------------------------------------------------------------

	if (PostRead_1B) { 
	
             if (ValidBits > 1) {
	     
                DetermineParity = CountBits(ImageFromRead[EfaRow_addr], 0, 28);
        	ActualParity = ParseImage(ImageFromRead[EfaRow_addr], 27, 1);
        	if (DetermineParity%2) GoldenParity = 1;
        	if (DEBUG) printf("\n For 1B ActualParity =%d GoldenParity =%d  DetermineParity =%d \n", ActualParity, GoldenParity, DetermineParity);
        	if (ActualParity != GoldenParity) {
                      var3 = sprintf(str11,"%d", sendvalue); 
                      sprintf(specdata,"ParityError_row%d",EfaRow_addr);
                      UpdateGlobSpec(specdata,str11);
 		      //
		      // Hai added below 3 lines on Jan 25 2005 for setting PARITY_FAIL_DIE
		      //
                      var3 = sprintf(str11,"TRUE"); 
                      sprintf(specdata,"PARITY_FAIL_DIE");
                      UpdateGlobSpec(specdata,str11);		      
               	}
		
              } 
	 }
	if (PostRead_1A) { 
	
             if (ValidBits > 1) {
	     
                DetermineParity = CountBits(ImageFromRead[EfaRow_addr], 0, 28);
        	ActualParity = ParseImage(ImageFromRead[EfaRow_addr], 27, 1);
        	if (DetermineParity%2) GoldenParity = 1;
        	if (DEBUG) printf("\n For 1A ActualParity =%d GoldenParity =%d  DetermineParity =%d \n", ActualParity, GoldenParity, DetermineParity);
        	if (ActualParity != GoldenParity) {
  		      //
		      // June 09 2005 for setting PARITY_FAIL_DIE_1A
		      //
                      var3 = sprintf(str11,"TRUE"); 
                      sprintf(specdata,"PARITY_FAIL_DIE_1A");
                      UpdateGlobSpec(specdata,str11);		      
               	}
		
              } 
	 }
	if (PostRead) { 
	
             if (ValidBits > 1) {
	     
                DetermineParity = CountBits(ImageFromRead[EfaRow_addr], 0, 28);
        	ActualParity = ParseImage(ImageFromRead[EfaRow_addr], 27, 1);
        	if (DetermineParity%2) GoldenParity = 1;
        	if (DEBUG) printf("\n For NR ActualParity =%d GoldenParity =%d  DetermineParity =%d \n", ActualParity, GoldenParity, DetermineParity);
        	if (ActualParity != GoldenParity) {
  		      //
		      // June 09 2005 for setting PARITY_FAIL_DIE_NR
		      //
                      var3 = sprintf(str11,"TRUE"); 
                      sprintf(specdata,"PARITY_FAIL_DIE_NR");
                      UpdateGlobSpec(specdata,str11);		      
               	}
		
              } 
	 }
         	 
//------- Added this for updating Global Spec for EFA_pre_row<0-63> and EFA_post_row<0-63> on 01-21-2004 --------------
 
	if (PreRead) { 
         if(DataLog) {
            printf("\nEFA_pre_Row[%2d]  =  ", EfaRow_addr);
            ImageFromRead[EfaRow_addr].Print(); 
         }
         var2 = sprintf(str11,"%u", ImageFromRead[EfaRow_addr].Word[0]); 
         sprintf(specdata,"EFA_pre_row%d",EfaRow_addr); 
         UpdateGlobSpec(specdata,str11); 
	}
	if (PreRead_1A) { 
         if(DataLog) {
            printf("\nEFA_pre_1A_Row[%2d]  =  ", EfaRow_addr);
            ImageFromRead[EfaRow_addr].Print(); 
         }
         var2 = sprintf(str11,"%u", ImageFromRead[EfaRow_addr].Word[0]); 
         sprintf(specdata,"EFA_pre_1A_row%d",EfaRow_addr); 
         UpdateGlobSpec(specdata,str11); 
	}
	if (PreRead_1B) { 
         if(DataLog) {
            printf("\nEFA_pre_1B_Row[%2d]  =  ", EfaRow_addr);
            ImageFromRead[EfaRow_addr].Print(); 
         }
         var2 = sprintf(str11,"%u", ImageFromRead[EfaRow_addr].Word[0]); 
         sprintf(specdata,"EFA_pre_1B_row%d",EfaRow_addr); 
         UpdateGlobSpec(specdata,str11); 
	}
	if (PostRead) { 
         if(DataLog) {
            printf("\nEFA_post_Row[%2d]  =  ", EfaRow_addr);
            ImageFromRead[EfaRow_addr].Print(); 
         }
         var2 = sprintf(str11,"%u", ImageFromRead[EfaRow_addr].Word[0]); 
         sprintf(specdata,"EFA_post_row%d",EfaRow_addr); 
         UpdateGlobSpec(specdata,str11); 
	}
        
	if (PostRead_1A) { 
         if(DataLog) {
            printf("\nEFA_post_1A_Row[%2d]  =  ", EfaRow_addr);
            ImageFromRead[EfaRow_addr].Print(); 
         }
         var2 = sprintf(str11,"%u", ImageFromRead[EfaRow_addr].Word[0]); 
         sprintf(specdata,"EFA_post_1A_row%d",EfaRow_addr); 
         UpdateGlobSpec(specdata,str11); 
	}
	if (PostRead_1B) { 
         if(DataLog) {
            printf("\nEFA_post_1B_Row[%2d]  =  ", EfaRow_addr);
            ImageFromRead[EfaRow_addr].Print(); 
         }
         var2 = sprintf(str11,"%u", ImageFromRead[EfaRow_addr].Word[0]); 
         sprintf(specdata,"EFA_post_1B_row%d",EfaRow_addr); 
         UpdateGlobSpec(specdata,str11); 
	}
            if (DataLog) GetCacheInfo(ImageFromRead[EfaRow_addr]);
            if (ParseImage(ImageFromRead[EfaRow_addr], 22, 5) == 3) {
                    int FabCodeGenerate = ParseImage(ImageFromRead[EfaRow_addr], 18, 4);
                    printf("\nFabCodeGenerate = %d\n ",FabCodeGenerate );
                    UpdateGlobSpecForScalar("FabCodeID",FabCodeGenerate);
            }
             
//---------------------------------------------------------------------------------------------------------------------	 
         /*** Check for valid bits. If valid bits fail bug out ***/
      // johnn   if(ValidBits)  validcheck++;
      }    // For Each Row  row_index 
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

