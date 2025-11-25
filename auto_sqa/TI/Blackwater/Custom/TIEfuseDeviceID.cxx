//  Module : TIEfuseDeviceID.cxx
//  Purpose: Source file for TIEfuseDeviceID
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "TIEfuseDeviceID.hxx"
#include "TIEfuseDeviceID.mid"
#include "RedundancySupport.hxx"
#include <tm_globals.hxx>
#include <etic/EVe_TestPatterns.hxx>
#include <etic/EVe_PinTypeMix.hxx>
#include <etic/EVe_VoltagePs.hxx>
#include <etic/EVe_ExecutePatterns.hxx>



#define DEBUG 0
#define BUFSIZE  256
#define BIGBUFSIZE 4096
#define TRUTH(A,B)
#define EFUSE_DEBUG 0

#define LOAD_REF_VEC 0

//Set FF from bit 64 to 48
#define DUMMY 0  
#define UNUSED 0  

enum FuseIDThreads {
  MREAD_REG = 0,
  NREAD_REG = 1,
  LOAD_REG = 2,
  PROG_REG = 3
};

// int32 NumOfDieIDBlown[NUM_ATTEMPTS];
int32 NumOfDieIDBlown[100];
int32 NumOfDieIDToBlow = 0;

char DieIDGoldenImage[BIGBUFSIZE];
char DieIDInitialImage[BIGBUFSIZE];
char DieIDFinalImage[BIGBUFSIZE];

//extern evS_RedundancyContainer RedundancyInfo;

//-----------------------Local Functions----------------------------------------

boolean Wait(float delay_value) {
    if (delay_value > 1e-6)  // 1uS or less is less than overhead.
        EVt_delay(delay_value, "", __FILE__, __LINE__);

    // dummy read to force a wait for time delay on the TPA server
    //float time_delay_value = read_float(TTDLY, "YYY", __FILE__, __LINE__);

    return(TRUE);
}

boolean TIEfuseSetSupply(evc_Pgid Pin, float value) {

    ev_pintype_states_t types_used;

    (void)pin_type_mix(Pin, types_used,  "Voltage_read_types", __FILE__, __LINE__);
    //ev_multi_float progvalue = value;

    if (types_used.Power) {
        voltage_ps(Pin, (ev_multi_float)value, (tr_float_t)TR_NO_FLOAT, (tr_float_t)TR_NO_FLOAT, OO_NC, (tr_float_t)TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__);
    } else {
	printf("TIEfuseSetSupply: ERROR - Need to supply a power pin for 'VddPin' and 'VppPin' arguments\n"); 
	return FALSE;
    }
    return TRUE;

}

boolean TIEfuseUpdateSpec(char * Spec, char * value) {
   double result;
   char ExprToSend[BUFSIZE];
   char ExprToRecieve[BUFSIZE];
   char ErrorMessage[BIGBUFSIZE];

   sprintf(ExprToSend, "%s->%s",value,Spec);
   if (DEBUG) fprintf(stderr, "TIEfuseUpdateSpec: Attempting to set %s = %s\n",Spec,value);

   if (InstantExpr((const char *)Spec, EXPR_ANY, result,  ExprToRecieve, BUFSIZE)) {
       if (InstantExpr((const char *)ExprToSend,EXPR_ANY,result,ExprToRecieve,BUFSIZE)) {
          printf("Set Spec:  %s\n\n",ExprToSend);
          return TRUE;
       }
   } else {

       sprintf(ErrorMessage, "For TIEfuseDeviceID to work, you must define AND set the\n");
       strcat(ErrorMessage,  "Following global specs in your test program:\n\tTIFABCODE\n\t");
       strcat(ErrorMessage,  "TISCRIBELOTNUMBER\n\tTIWAFERNUMBER\n\tTIXCOORD\n\tTIYCOORD\n.");
       strcat(ErrorMessage,  "Once defined, You can use the TIEfuseReadProber microflow event\n");
       strcat(ErrorMessage,  "to update these specs if you like.  Or, set the spec values \n");
       strcat(ErrorMessage,  "yourself.\n\n");
       
       EV_WARNING2(1,"TIEfuseDeviceID:: WARNING:following spec is not declared: %s\n%s",Spec,ErrorMessage);
   }
  return FALSE;
}

boolean RunPat(FuseIDThreads Pattern_index, boolean Override_fails = TRUE, int32 Ignore_fail_count = 0) {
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


void split4vecs(int32 *vec, int32 &tmpint) {
	//for (int ii = 0; ii < 4; ii++) vec[ii] = (tmpint >> ((3-ii)*8)) & 0x000000ff;
	for (int ii = 0; ii < 4; ii++) vec[ii] = (tmpint >> ((3-ii)*8)) & 0x000000ff;
}

void join4vecs(int32 *vec, int32 &tmpint) {
	tmpint = 0;
	for (int ii = 0; ii < 4; ii++) tmpint |= (vec[ii] &0x000000ff) << ((3-ii)*8);
}
void split8vecs(int32 *vec, int32 &tmpint) {
	for (int ii = 0; ii < 8; ii++) vec[ii] = (tmpint >> (ii*4)) & 0x0000000f;
}
void join8vecs(int32 *vec, int32 &tmpint) {
	tmpint = 0;
	for (int ii = 0; ii < 8; ii++) tmpint |= (vec[ii] &0x0000000f) << (ii*4);
}



void  CompareImages(DieIDImage &Image_golden, DieIDImage &Image, int32 &result) {
   int32 cmp_result[MAXWORDS];
   result = 0;

	int32 imgword = 0;
	for (imgword = 0  ; imgword < MAXWORDS  ; imgword++) { 
              if ((Image_golden.Word[imgword] ^ Image.Word[imgword]) == 0){ cmp_result[imgword] = 0;}
              else {cmp_result[imgword] = 1; }
	      }
	for (imgword = 0; imgword < MAXWORDS; imgword++) result |= (cmp_result[imgword] &0x00000001) << (imgword);
}
 

void UpdateWriteImage(DieIDImage &Image_golden, DieIDImage &Image_read, DieIDImage &Image_write) {
  int result[32],gold[32],read[32];

        DieIDImage NewImage_to_write; //new Image cleared as declared
     //   Image_golden.Print();
     //   Image_write.Print();
     //   NewImage_to_write.Print();

        for (int32 imgword = 0; imgword < MAXWORDS; imgword++){
              for (int ii= 0; ii < 32; ii++){
                result[ii] = ((Image_golden.Word[imgword]>> (31-ii) & 0x00000001) && !(Image_read.Word[imgword] >> (31-ii) & 0x00000001)? 1:0);
                NewImage_to_write.Word[imgword] |= (result[ii] & 0x00000001) <<(31- ii);

             if(EFUSE_DEBUG){
                gold[ii] = Image_golden.Word[imgword] >> (31-ii) & 0x00000001;
                read[ii] = Image_read.Word[imgword] >> (31-ii) & 0x000000001;
                printf("gold:%d, read:%d, result[%d] =%d\n",gold[ii], read[ii], ii, result[ii]);
                }
              } 
           Image_write.Word[imgword] = NewImage_to_write.Word[imgword]; // update the new words to write to efuse
       } 

}

boolean  ReadDieId(DieIDImage &Image, FuseIDThreads ReadThread, int32 FirstVector, evc_Pgid OutPin) {
   int32 *error_flag = NULL;
   char ErrString[BUFSIZE];
   int32 PatternPointer;
   int32 tmpint1;
   int32 vec[8];

	//******************************************************************************************
 	//Check to see if FirstVector is divisible by eight.  FALOG memory is read eight vectors 
	//At a time.  
	//******************************************************************************************
        if(Image.Word[0]){};
        int32 Instance = OutPin.GetTCNum(1);    

	//******************************************************************************************
	//The ThreadToDump corresponds to a pattern index in the Efuse PatternSeq.
	//See the FuseIDThreads enum above.
	//******************************************************************************************

	//Run the Thread that reads DieId pattern once, so that we can start Pulling fails.
	//Set the IgnoreFailcount so that we don't run out of fail-log memory before we get to FirstVector.
	int32 Ignorefailcnt = (FirstVector/8);

	boolean result = RunPat(ReadThread, TRUE, Ignorefailcnt);

        if (!result) {
	  EVm_error("TIEfuseDeviceID::ERROR - Running the Efuse Pattern\n", __FILE__, __LINE__);
	  return FALSE;
	}

	//******************************************************************************************
        //Now we start pulling the fail info eight vectors at a time.
	//******************************************************************************************

	//Do we start at 0 or FirstVector?

	tmpint1 = (FirstVector /8)*8;
	write_int(FALOGP, OutPin, tmpint1);
	//tr_write_int(FALOGP, ~Instance, 0, 0);

	//Read it back and make sure we set it properly.  If it's good, save it.
        PatternPointer = tr_read_int(TPA_0, FALOGP, ~Instance, error_flag);

        if (error_flag != NULL || PatternPointer != tmpint1) {
	   EVm_error("TIEfuseDeviceID::ERROR - Writing Address Start of FALOG info", __FILE__, __LINE__);
          return FALSE;
        }


	DieIDImage ErrorImage;  //A couple of new images. Cleared at Declaration
	for (int32 imgword = 0  ; imgword < MAXWORDS  ; imgword++) { 
	   int32 WordToReadPtr = 0;
	   for (int32 byte = 0 ; (byte < 4) ; byte++) {
              tmpint1 = tr_read_int(TPA_0, FALOGD, ~Instance, error_flag);
              if(DEBUG) { printf("TIEfuseDeviceID:: Reading address %d - data came back %x\n", PatternPointer, tmpint1);}
              if (error_flag != NULL) {
		 sprintf(ErrString, "TIEfuseDeviceID::ERROR - Reading address %d - data came back %x",
			PatternPointer, tmpint1);  
	         EVm_error(ErrString, __FILE__, __LINE__);          
	         return FALSE;
              }
     	      split8vecs(vec,tmpint1);
	      for (int ii = 0 ; (ii< 8) ; ii++) { 
	         if  (vec[ii] & 0x00000002) Image.Word[imgword] |= (0x80000000 >> WordToReadPtr++); 
	         else WordToReadPtr++; //Defaults to zero.
	      }

              //Increment the CPM Pointer, set the new CPM pointer 
              PatternPointer+=8;
	      write_int(FALOGP, OutPin, PatternPointer);
	   }
	}
	
        //Image.Print();
	//ErrorImage.Print();
	return TRUE;
}
boolean  DumpVectors(DieIDImage &Image, FuseIDThreads ThreadToDump, int32 ReferenceVector, int32 FirstVector, evc_Pgid InPin) {
   int32 *error_flag = NULL;
   char ErrString[BUFSIZE];
   int32 PatternPointer;
   int32 tmpint1, tmpint2;
   int32 ones_vec, zeros_vec;

	//******************************************************************************************
 	//Check to see if FirstVector is divisible by four.  CPM memory is read four vectors 
	//At a time.  Currently This routine does NOT support cases where FirstVector is NOT a 
	//Multiple of 4 from the Start of the pattern.  This is a mess to support.  If your 
	//FirstVector is NOT naturally a multiple of four, you need to add dummy vectors in
	// your vectors so that FirstVector is divisible by four.  
	//******************************************************************************************
        if(Image.Word[0]){};
	if ((FirstVector%4) || (ReferenceVector%4)) {
	  EVm_error("TIEfuseDeviceID::ERROR - FirstVector and ReferenceVector need to be evenly divisible by four!\n", __FILE__, __LINE__);
	  return FALSE;
	}
        int32 Instance = InPin.GetTCNum(1);

	//******************************************************************************************
	//The ThreadToDump corresponds to a pattern index in the Efuse PatternSeq.
	//See the FuseIDThreads enum above.
	//******************************************************************************************

	//Run the Write_reg pattern once, so that we can get the Pattern offset from CPM.
	boolean result = RunPat(ThreadToDump);

	//Read the Pattern Offset to thread  
        int32 PatternOffset = tr_read_int(TPA_0, IGSTART, ~Instance, error_flag);
        if (DEBUG) printf("VectorDump() - Pattern Offset = %d", PatternOffset);

        if (error_flag != NULL) {
	  EVm_error("TIEfuseDeviceID::ERROR - Reading Pattern Offset", __FILE__, __LINE__);
	  return FALSE;
	}

	//******************************************************************************************
        //We're going to use four hand placed reference vectors to specify 
	//the zero and one LTSAs The first two ref vectors should have InPin 
	//to drive low state, and Second two should have InPin to drive high state. 	
	//******************************************************************************************

	//Calculate and write the CPM Pointer to point to Refernce vectors 

	tmpint2 = PatternOffset + ((ReferenceVector  / 4)*4);
	write_int(FACPMA, InPin, tmpint2);

     	//Read inback and see if we wrote it correctly.  
        PatternPointer = tr_read_int(TPA_0, FACPMA, ~Instance, error_flag);

        if (error_flag != NULL || PatternPointer != tmpint2) {
	   EVm_error("TIEfuseDeviceID::ERROR - Writing Address for First Four Input Vector", __FILE__, __LINE__);          return FALSE;
        }

	//Now read the four reference vectors and save LTSA for later
        tmpint1 = tr_read_int(TPA_0, FACPM, ~Instance, error_flag);

//******************************************************************************************
// Modified 08/05/02 SivaP
// Need to seperate VX500 and VX250 way of doing things.
// VX250 stores four vectors in CPM at a time, eight bits each.
// VX500 stores one vector at a time in CPM, 12 bits each. The bottom eight
//       bits are still the most useful... The upper four are the MTO instruction,
//       which is not used here.  These four bits can be used in the four reference
//       vectors, but when we update CPM, they should always be 0 (NOP).
//******************************************************************************************

#ifdef VX250

        int32 vec[4];
        //Now read the four reference vectors and save LTSA for later
        //On VX250, all four are read at once (convenient).
        if(DEBUG) {printf("TIEfuseDeviceID::Entered into some VX250 specific code: msg011 \n");}

        if ((error_flag != NULL || tmpint1 < 1 ) ) {
        //if ((error_flag != NULL || tmpint1 < 0 ) ) {
	   EVm_error("TIEfuseDeviceID::ERROR - Reading reference Vector", __FILE__, __LINE__);
          return FALSE;
        }
	split4vecs(vec,tmpint1);
	zeros_vec = vec[0]; ones_vec = vec[2];
#endif
#ifdef VX500

        //Now read the four reference vectors and save LTSA for later
        //Read only one vector at a time on VX500, so we'll only read vector 1 and vector 3...

        if(DEBUG) {printf("TIEfuseDeviceID::Entered into some VX500 specific code: msg012 \n");}
        tmpint1 = tr_read_int(TPA_0, FACPM, ~Instance, error_flag);
        if ((error_flag != NULL || tmpint1 < 1 ) ) {
        //if ((error_flag != NULL || tmpint1 < 0 ) ) {
           EVm_error("TIEfuseDeviceID::ERROR - Reading reference Vector", __FILE__, __LINE__);
          return FALSE;
        }
        //Force the upper four bits of the 12 bit vector to a NOP
        zeros_vec = tmpint1 & 0x00ff0000;

        //PatternPointer should still have our address, we'll just add two to it.
        write_int(FACPMA, InPin, PatternPointer+2);
                tmpint1 = tr_read_int(TPA_0, FACPM, ~Instance, error_flag);
        if ((error_flag != NULL || tmpint1 < 1 ) ) {
        //if ((error_flag != NULL || tmpint1 < 0 ) ) {
           EVm_error("TIEfuseDeviceID::ERROR - Reading reference Vector", __FILE__, __LINE__);
          return FALSE;
        }
        //Force the upper four bits of the 12 bit vector to a NOP
        ones_vec = tmpint1 & 0x00ff0000;
#endif


	//******************************************************************************************
	// Now check and set the Pattern Pointer to the first Vectors to Dump
	//******************************************************************************************
	//Calculate and write the CPM Pointer to point to First Input vectors 
	tmpint1 = PatternOffset + ((FirstVector /4)*4);    

	write_int(FACPMA, InPin, tmpint1);

	//Read it back and make sure we set it properly.  If it's good, save it.
        PatternPointer = tr_read_int(TPA_0, FACPMA, ~Instance, error_flag);
        if (error_flag != NULL || PatternPointer != tmpint1) {
	   EVm_error("TIEfuseDeviceID::ERROR - Writing Address for First Four Input Vector", __FILE__, __LINE__);          return FALSE;
        }


	DieIDImage ReadImage, ErrorImage;  //A couple of new images. Cleared at Declaration

#ifdef VX250
        if(DEBUG) {printf("TIEfuseDeviceID::Entered into some VX250 specific code: msg013 \n");}

	for (int32 imgword = 0  ; imgword < MAXWORDS  ; imgword++) { 
	   int32 WordToReadPtr = 0;
	   for (int32 nibble = 0 ; nibble < 8 ; nibble++) {
              tmpint1 = tr_read_int(TPA_0, FACPM, ~Instance, error_flag);
              if (error_flag != NULL) {
		 sprintf(ErrString, "TIEfuseDeviceID::ERROR - Reading address %d - data came back %x",
			PatternPointer, tmpint1);  
	         EVm_error(ErrString, __FILE__, __LINE__);          
	         return FALSE;
              }
     	      split4vecs(vec,tmpint1);

	      //Remember, we need to mask out the MTO bits (top four) before we do any compares
	      for (int ii = 0 ; ii< 4  ; ii++) { 
	         if  (vec[ii]  == ones_vec) ReadImage.Word[imgword] |= (0x80000000 >> WordToReadPtr++);
	         else if  (vec[ii] == zeros_vec) WordToReadPtr++; //Defaults to zero. Don't write anything
	         else ErrorImage.Word[imgword] |= (0x80000000 >> WordToReadPtr++); 
	      }

              //Increment the CPM Pointer, set the new CPM pointer 
              PatternPointer += 4;
	      write_int(FACPMA, InPin, PatternPointer);
	   }
	}
	
#endif
#ifdef VX500
        if(DEBUG) {printf("TIEfuseDeviceID::Entered into some VX500 specific code: msg014 \n");}


	for (int32 imgword = 0  ; imgword < MAXWORDS  ; imgword++) { 
	   for (int32 ii  = 0 ; ii < 32 ; ii++) {

              tmpint1 = tr_read_int(TPA_0, FACPM, ~Instance, error_flag);
              if (error_flag != NULL) {
		 sprintf(ErrString, "TIEfuseDeviceID::ERROR - Reading address %d - data came back %x",
			PatternPointer, tmpint1);  
	         EVm_error(ErrString, __FILE__, __LINE__);          
	         return FALSE;
              }

	      //Remember, we need to mask out the MTO bits (top four) before we do any compares
	      tmpint1 &= 0x00ff0000;

	      if  (tmpint1 == ones_vec) ReadImage.Word[imgword] |= (0x80000000 >> ii);
	      else if  (tmpint1 == zeros_vec)  continue; //Defaults to zero. Don't write anything
	      else ErrorImage.Word[imgword] |= (0x80000000 >> ii); 

              //Increment the CPM Pointer, set the new CPM pointer 
              PatternPointer += 1;
	      write_int(FACPMA, InPin, PatternPointer);
	   }
	}
#endif
	ReadImage.Print();
	ErrorImage.Print();
	return TRUE;
}

boolean  UpdateVectors(DieIDImage &Image, FuseIDThreads ThreadToUpdate, int32 ReferenceVector, int32 FirstVector, evc_Pgid InPin) {

   int32 *error_flag = NULL;
   int32 PatternPointer;
   int32 tmpint1, tmpint2;
   int32 ones_vec, zeros_vec;

	//******************************************************************************************
 	//Check to see if FirstVector is divisible by four.  CPM memory is read four vectors 
	//At a time.  Currently This routine does NOT support cases where FirstVector is NOT a 
	//Multiple of 4 from the Start of the pattern.  This is a mess to support.  If your 
	//FirstVector is NOT naturally a multiple of four, you need to add dummy vectors in
	// your vectors so that FirstVector is divisible by four.  
	//******************************************************************************************

	if ((FirstVector%4) || (ReferenceVector%4)) {
	  EVm_error("TIEfuseDeviceID::ERROR - FirstVector and ReferenceVector need to be evenly divisible by four!\n", __FILE__, __LINE__);
	  return FALSE;
	}
		

        //Use the Input pin for Loading the data into shift register for blowing
        int32 Instance = InPin.GetTCNum(1);


	//******************************************************************************************
        // Added 08/05/02 SivaP
	//Make sure we are in SingleVector Mode only
	//******************************************************************************************
	
        tmpint1 = tr_read_int(TPA_0, EXECMODE, ~Instance, error_flag);
        if ((error_flag!=NULL) || (tmpint1 & 0x00000001)) {
          EVm_error("TIEfuseDeviceID::ERROR - TIEfuseDeviceID doesn't support DVM mode!\n", __FILE__, __LINE__);
          return FALSE;
        }

        //Run the Write_reg pattern once, so that we can get the Pattern offset from CPM.
         boolean result = RunPat(ThreadToUpdate,TRUE);
         if (!result) {
                EVm_error("TIEfuseDeviceID::ERROR - Running the Efuse Pattern\n", __FILE__, __LINE__);
               return (tm_rslt)FAIL;
             }
        //Read the Pattern Offset to thread
         int32 PatternOffset = tr_read_int(TPA_0, IGSTART, ~Instance, error_flag);
         if(0) {printf("PatternOffset = %d\n",PatternOffset);}

         if (error_flag != NULL) {
               EVm_error("TIEfuseDeviceID::ERROR - Reading Pattern Offset", __FILE__, __LINE__);
               return (tm_rslt)FAIL;
          }


	//******************************************************************************************
        //We're going to use four hand placed reference vectors to specify 
	//the zero and one LTSAs The first two ref vectors should have InPin 
	//to drive low state, and Second two should have InPin to drive high state. 	
	//******************************************************************************************

	//Calculate and write the CPM Pointer to point to Refernce vectors 
	tmpint1 = PatternOffset + ((ReferenceVector  / 4) * 4);
	write_int(FACPMA, InPin, tmpint1);

	//Read it back and make sure we set it properly
        tmpint2 = tr_read_int(TPA_0, FACPMA, ~Instance, error_flag);
        if(DEBUG) {printf("TIEfuseDeviceID::Address for reference vectors: tmpint1 = %d\ntmpint2= %d\n",tmpint1,tmpint2);}
        if (error_flag != NULL || tmpint2 != tmpint1) {
	   EVm_error("TIEfuseDeviceID::ERROR - Writing Address for Reference Vector", __FILE__, __LINE__);
	  return FALSE;
	}

//******************************************************************************************
// Modified 08/05/02 SivaP
// Need to seperate VX500 and VX250 way of doing things.  
// VX250 stores four vectors in CPM at a time, eight bits each.
// VX500 stores one vector at a time in CPM, 12 bits each. The bottom eight
//       bits are still the most useful... The upper four are the MTO instruction,
//       which is not used here.  These four bits can be used in the four reference 
//       vectors, but when we update CPM, they should always be 0 (NOP). 
//******************************************************************************************

#ifdef VX250

        int32 vec[4];
	//Now read the four reference vectors and save LTSA for later
	//On VX250, all four are read at once (convenient).

        if(DEBUG) {printf("TIEfuseDeviceID::Entered into some VX250 specific code: msg001 \n");}
        tmpint1 = tr_read_int(TPA_0, FACPM, ~Instance, error_flag);
        if ((error_flag != NULL || tmpint1 < 1 ) ) {
        //if ((error_flag != NULL || tmpint1 < 0 ) ) {
	   EVm_error("TIEfuseDeviceID::ERROR - Reading reference Vector", __FILE__, __LINE__);
          return FALSE;
        }
	split4vecs(vec,tmpint1);
	zeros_vec = vec[0]; ones_vec = vec[2];
#endif
#ifdef VX500
	//Now read the four reference vectors and save LTSA for later
        //Read only one vector at a time on VX500, so we'll only read vector 1 and vector 3...

        if(DEBUG) {printf("TIEfuseDeviceID::Entered into some VX500 specific code: msg002 \n");}
        tmpint1 = tr_read_int(TPA_0, FACPM, ~Instance, error_flag);
        if ((error_flag != NULL || tmpint1 < 1 ) ) {
        //if ((error_flag != NULL || tmpint1 < 0 ) ) {
           EVm_error("TIEfuseDeviceID::ERROR - Reading reference Vector", __FILE__, __LINE__);
          return FALSE;
        }
        //Force the upper four bits of the 12 bit vector to a NOP
        zeros_vec = tmpint1 & 0x00ff0000;

        //tempint2 should still have our address, we'll just add two to it.
        write_int(FACPMA, InPin, tmpint2+2);
                tmpint1 = tr_read_int(TPA_0, FACPM, ~Instance, error_flag);
        if ((error_flag != NULL || tmpint1 < 1 ) ) {
        //if ((error_flag != NULL || tmpint1 < 0 ) ) {
           EVm_error("TIEfuseDeviceID::ERROR - Reading reference Vector", __FILE__, __LINE__);
          return FALSE;
        }
        //Force the upper four bits of the 12 bit vector to a NOP
        ones_vec = tmpint1 & 0x00ff0000;
#endif

	//******************************************************************************************
	//This is where we start updating the actual vectors to be updated.
	//Calculate and write the CPM Pointer to point to First Input vectors 
	tmpint1 = PatternOffset + ((FirstVector /4)*4);
	write_int(FACPMA, InPin, tmpint1);

	//Read it back and make sure we set it properly.  If it's good, save it.
        PatternPointer = tr_read_int(TPA_0, FACPMA, ~Instance, error_flag);
        if (error_flag != NULL || PatternPointer != tmpint1) {
	   EVm_error("TIEfuseDeviceID::ERROR - Writing Address for First Four Input Vector", __FILE__, __LINE__);          return FALSE;
        }

//******************************************************************************************
// Modified 08/05/02 SivaP
// Although we don't need it for the VX500, we're still going to require user to guarantee StartVector
// is divisible by four.  This is only for backward compatibility to VX250.
//******************************************************************************************


#ifdef VX250
	
	//******************************************************************************************
	//Now we Upload the Image data to CPM.  Since we guarantee our StartVector is divisible 
	//by four, and Since any pattern is going to be loaded into a valid byfour CPM boundary,
	//We can do this with a nested loop.  A LOT easier than if you allow the StartVector to
	//Be anything you want and try to adjust as you go.  Trust me, I wasted a day trying...
	//******************************************************************************************

        if(DEBUG) {printf("TIEfuseDeviceID::Entered into some VX250 SPecific code: msg003 \n");}
	for (int32 imgword = 0  ; imgword < MAXWORDS  ; imgword++) { 
	   int32 WordToWritePtr = 0;
	   for (int32 nibble = 0 ; nibble < 8 ; nibble++) {
	      for (int ii = 0 ; ii< 4  ; ii++) { 
	         if (Image.Word[imgword] & (0x80000000 >> WordToWritePtr++)) vec[ii] = ones_vec;
	         else vec[ii] = zeros_vec;
	      }
     	      join4vecs(vec,tmpint1);

              //set the current CPM pointer write the data, and Increment the CPM Pointer
	      write_int(FACPMA, InPin, PatternPointer);
	      write_int(FACPM, InPin, tmpint1);
	      PatternPointer += 4;
	   }
	}
#endif
#ifdef VX500

	//******************************************************************************************
	//Now we Upload the Image data to CPM.  One vector per register write means that we change
	//have to update the address register for every bit in the Image, instead of every four (as
	//in the case of VX250). REMEMBER, that we set the top four bits of zeroes_vec and ones_vec 
	//to a zero, indicating a NOP.  If there were MTO instructions in this section of code, there
	//ain't now... 
	//******************************************************************************************

        if(DEBUG) {printf("TIEfuseDeviceID::Entered into some VX500 SPecific code: msg004 \n");}

        for (int32 imgword = 0  ; imgword < MAXWORDS  ; imgword++) {
              for (int32 ii = 0 ; ii< 32  ; ii++) {
                 if (Image.Word[imgword] & (0x80000000 >> ii)) tmpint1 = ones_vec;
                 else tmpint1 = zeros_vec;

                 //set the current CPM pointer write the data, and Increment the CPM Pointer
                 write_int(FACPMA, InPin, PatternPointer);
                 write_int(FACPM, InPin, tmpint1);
	         PatternPointer += 1;
              }
        }
#endif
	return TRUE;
}



//-------------------End Local Functions----------------------------------------
//------------------------------------------------------------------------------
tm_rslt TIEfuseDeviceID::Execute( void ){

   int32 comp_result;
   int32 *error_flag = NULL;
   DieIDImage ImageToWrite, ImageToWrite_golden, ImageFromRead, tmpImage1, tmpImage2;
   DieIDImage ZeroImage;

   //This section builds the data passed to the method (presumably from prober) 
   //into ImageToWrite.  This image represents what we *want* to blow in the DieID 
   //register. We are writing by fields here (see the DieIDImage union declaration).
   char FabCode[2]="Z";
   char LotNum[8]="0";
   char Wafer[3]="0";
   char Chksum[3]="0";
   char buf[BUFSIZE];

   strcpy(buf, WaferId); 

   if (strstr(buf,"-")) {
        strcpy(FabCode,strtok(buf,"-")); //Get pointers
        strcpy(LotNum , strtok(NULL,"-"));
        strcpy(Wafer , strtok(NULL,"-"));
       // strcpy(Chksum , strtok(NULL,"-"));
        if (DEBUG) cout << "\nFabcode =" << FabCode << "\nLotNum = " << LotNum << "\nWaferNum = " << Wafer << endl;
    } else cout << "\nESDAFormat::ERROR didn't get a valid Wafer Scribe ID\n" << endl;

   ev_SiteIterator Iter (&EV_CURTP -> GetActiveSites ());
   for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {

   /* Get the Bitmap ID from the Bitmap Container, and use it to index the right solutions */
   int mem_unrepairable = 0;
   int mem_repairable = 0;
    
  /* enable to set repairable bit 53, 54 result from repair analysis
   int num_mem = RedundancyInfo.LargestDefined();
   for (int BID =1; BID < num_mem; BID++) {

      evS_VMRedContArray &RDC = RedundancyInfo[BID];
      evS_VMRedContSite &SiteRedunInfo = RDC[site -1];
      EV_RepResult result = SiteRedunInfo.GetResult();
      switch(result) {
                    case EV_Error:                        break;
                    case EV_NonRepairable:		  mem_unrepairable = 1; 
                                                	  break;
                    case EV_Repairable:         	  mem_repairable = 1;
                                                	  break;
                    case EV_Nominal:            	  break; 
     }
   if (mem_unrepairable) mem_repairable = 0;
 }// for BId loop
 */                

   //Send 16bits of dummy number
   ImageToWrite.DieID.SetDummyNumber(DUMMY);
   //Send Memory repairable 
   ImageToWrite.DieID.SetRepairableMem(mem_repairable);
   //Send Memory not_repairable 
   ImageToWrite.DieID.SetNotRepairableMem(mem_unrepairable);
   //Send Unused Bits 
   ImageToWrite.DieID.SetDesignRev(UNUSED);
   //Send first character of fabcode string 
   ImageToWrite.DieID.SetFabcode(FabCode[0]);
   //Send lot number 
   ImageToWrite.DieID.SetLotNumber(atoi(LotNum));
   //Send wafer number 
   ImageToWrite.DieID.SetWafNumber(atoi(Wafer));
   //Send Ycoordinate 
   ImageToWrite.DieID.SetYcoord(Probe_Y);
   //Send xcoordinate  
   ImageToWrite.DieID.SetXcoord(Probe_X);
   //Calculate and set the Checksum
   int32 CheckSum = ImageToWrite.CalcChecksum();
   ImageToWrite.DieID.AddChecksum(CheckSum);

   // Create the golden Image to write
   //ImageToWrite.Word[0] = atoi(LotNumber);
   //ImageToWrite.Word[1] = atoi(Wafer);
   //ImageToWrite.Flip();
   
   // Set memory repairable flags
   /*
   char Value[BUFSIZE];
   if (mem_repairable)
      TIEfuseUpdateSpec("MemRepairable","TRUE");
   else 
      TIEfuseUpdateSpec("MemRepairable","FALSE");

   if (mem_unrepairable)
      TIEfuseUpdateSpec("MemUnRepairable","TRUE");
   else 
      TIEfuseUpdateSpec("MemUnRepairable","FALSE");

   if(EFUSE_DEBUG){ ImageToWrite.Set(0Xffffffff);}
   */

   int imgword = 0;
   for (imgword = 0; imgword < MAXWORDS; imgword++){
        ImageToWrite_golden.Word[imgword] = ImageToWrite.Word[imgword];
   }

   NumOfDieIDToBlow = ImageToWrite_golden.NumberOfFuse();

   //Save Golden Image for later sending to testware
   //char StrToSend[BIGBUFSIZE];
   //ImageToWrite_golden.PrintToStr(StrToSend);
   //TIEfuseUpdateSpec("DieIDGoldenImage",StrToSend);

   ImageToWrite_golden.PrintToHexStr(DieIDGoldenImage);

   if(Read_Only){
      ReadDieId( ImageFromRead, NREAD_REG, READ_ST_VEC, OutPin); 

     // need to set these variables so that testware would not hang
     // ImageFromRead.PrintToStr(StrToSend);
     // TIEfuseUpdateSpec("DieIDInitialImage",StrToSend);
     // TIEfuseUpdateSpec("DieIDFinalImage",StrToSend);

     ImageFromRead.PrintToHexStr(DieIDInitialImage);
     ImageFromRead.PrintToHexStr(DieIDFinalImage);

     if(Data_Log){
          printf("\n*************************************** Image Read From Fuses **********************\n");
          ImageFromRead.Print();
          printf("\n****************************** Golden Image calculated from solution ***************\n");
          ImageToWrite_golden.Print();
      }
      return (tm_rslt)PASS;
    }


   // Create an image with all zeroes
   for (imgword = 0; imgword < MAXWORDS; imgword++){
              ZeroImage.Word[imgword] = 0;
   }
  
   CompareImages(ZeroImage, ImageToWrite_golden, comp_result);
   if (!comp_result) {
       printf("\nWARNING: DieID contains no information to program !!!!" );
       printf("ImageToWrite:\n");ImageToWrite_golden.Print();
       return (tm_rslt)FAIL;
   }

   //Should Read Zeroes
   ReadDieId( ImageFromRead, NREAD_REG, READ_ST_VEC, OutPin); 


   //Initial Comparison of Die ID with Golden Image
   int32 efuse_program = 1;

   CompareImages(ZeroImage, ImageFromRead, comp_result);
   if (comp_result) {
       printf("\n\nWARNING: Some bits have already been programmed on this Die !!!!\n" );
       printf("ImageFromRead:\n");ImageFromRead.Print();
       return (tm_rslt)FAIL;
   }

   printf("\n\nDie ID Image to program:\n");ImageToWrite_golden.Print();
   printf("\n\nID read from Die before programing:\n");ImageFromRead.Print();

   do{

          UpdateWriteImage( ImageToWrite_golden, ImageFromRead, ImageToWrite);

          UpdateVectors( ImageToWrite, LOAD_REG , LOAD_REF_VEC, LOAD_ST_VEC, InPin);
          // Getting number of Fuses Blown 
          NumOfDieIDBlown[efuse_program] = ImageFromRead.NumberOfFuse();

          if(Data_Log){
             printf("\n********************** #of Efuse Try: %d  *************************\n",efuse_program);
             printf("ImageToWrite_golden:\n");ImageToWrite_golden.Print();
             printf("ImageFromRead:\n");ImageFromRead.Print();
             printf("ImageToWrite:\n");ImageToWrite.Print();
             printf("%d of %d Fuses are programmed!!\n", 
                    NumOfDieIDBlown[efuse_program], NumOfDieIDToBlow);
          } else {printf("\nProgramming DIe ID... Try %d ",efuse_program);}

          // Set the VDD and VPP to 2.5v
	  if(!TIEfuseSetSupply(VddPin, LoadVdd)) return (tm_rslt)FAIL;
	  if(!TIEfuseSetSupply(VppPin, LoadVpp)) return (tm_rslt)FAIL;
          Wait(PS_delay);  //200ms delay

	  boolean result = RunPat(LOAD_REG,TRUE);
            if (!result) {
	      EVm_error("TIEfuseDeviceID::ERROR - Running the Efuse Pattern\n", __FILE__, __LINE__);
              return (tm_rslt)FAIL;
          }

          if(!(LoadVdd==ProgVdd && LoadVpp == ProgVpp)) {
             //Before ProgramEfuse cell, need to set the VPP to program volatge (3.0V)
	     if(!TIEfuseSetSupply(VddPin, ProgVdd)) return (tm_rslt)FAIL;
	     if(!TIEfuseSetSupply(VppPin, ProgVpp)) return (tm_rslt)FAIL;
             Wait(PS_delay);   //200ms delay
          }
          
	  result = RunPat(PROG_REG,TRUE);
            if (!result) {
	      EVm_error("TIEfuseDeviceID::ERROR - Running the Efuse Pattern\n", __FILE__, __LINE__);
              return (tm_rslt)FAIL;
          }

          //BEfore Read the DieID, need to set the VDD and VPP to normal (1.5V)
	  if(!TIEfuseSetSupply(VddPin, MReadV)) return (tm_rslt)FAIL;
	  if(!TIEfuseSetSupply(VppPin, MReadV)) return (tm_rslt)FAIL;
          Wait(PS_delay);   //100ms delay

          ReadDieId( ImageFromRead, MREAD_REG,READ_ST_VEC, OutPin); 

          CompareImages(ImageToWrite_golden, ImageFromRead, comp_result);
          efuse_program++;


     }while(efuse_program < NUM_ATTEMPTS && comp_result != 0 );
    
     // Normal read low
     if(!TIEfuseSetSupply(VddPin, NReadVLow)) return (tm_rslt)FAIL;
     if(!TIEfuseSetSupply(VppPin, NReadVLow)) return (tm_rslt)FAIL;
     Wait(PS_delay);   //100ms delay

     ReadDieId( ImageFromRead, NREAD_REG,READ_ST_VEC, OutPin); 
     CompareImages(ImageToWrite_golden, ImageFromRead, comp_result);
     if (comp_result) {
        
          printf("\n\n*********** FAIL: Programming Efuse DieID FAILED!!! **************\n");
          return (tm_rslt)FAIL;
     }
     else {

          // Normal read high
          if(!TIEfuseSetSupply(VddPin, NReadVHigh)) return (tm_rslt)FAIL;
          if(!TIEfuseSetSupply(VppPin, NReadVHigh)) return (tm_rslt)FAIL;
          Wait(PS_delay);   //100ms delay

          ReadDieId( ImageFromRead, NREAD_REG,READ_ST_VEC, OutPin); 
          CompareImages(ImageToWrite_golden, ImageFromRead, comp_result);
          if (comp_result) {
              printf("\n\n*********** FAIL: Programming Efuse DieID FAILED!!! **************\n");
              return (tm_rslt)FAIL;
          } 
          else{
             if(Data_Log){
                printf("********************* #of Efuse Try: %d **************************\n",efuse_program);
                printf("ImageToWrite_golden:\n");ImageToWrite_golden.Print();
                printf("ImageFromRead:\n");ImageFromRead.Print();
             }
          printf("\n\n********** PASS: DieID Efuse is pogramed sucessfully!! ************\n");
          return (tm_rslt)PASS;
          }
     }
  } // For each site
} // TIEfuseDeviceID::Execut */

//------------------------------------------------------------------------------
void TIEfuseDeviceID::StartUp( void )
{
} // TIEfuseDeviceID::StartUp */

//------------------------------------------------------------------------------
boolean TIEfuseDeviceID::ParamCheck( void )
{
    //Check that we have one and only one inpin, and one and and only one outpin.
    if ((InPin.NumPins() < 1) || (OutPin.NumPins() < 1))
    EV_ASSERT0(1, "TIEfuseDeviceID::ERROR - Need to specify a pin for InPin and OutPin\n");
    if ((InPin.NumPins() > 1) || (OutPin.NumPins() > 1))
    EV_ASSERT0(1, "TIEfuseDeviceID::ERROR - Currently only Serial Efuse circuits are supported.\n Please supply only one pin for InPin and only one pin for OutPin\n");

          /************************************************
         *      DieID Register Format:  Q63-Q0          *
         *                                              *
         *      Name          Q       i    # Values     *
         *      ------------- ----- ----- -- ---------- *
         *      tc            53:49        5 0-31       *
         *      Fab           48:46        3 0-7        *
         *      Lot Number    45:22       24 0-16777215 *
         *      Wafer Number  21:16        6 0-63       *
         *      Y-Coordinate  15:8         8 0-255      *
         *      X-Coordinate   7:0         8 0-255      *
         ************************************************/

   //if Lot is not from DMOS5, KFAB, or DMOS4 respectively
   if (!(strstr(WaferId,"C") || strstr(WaferId,"D") || strstr(WaferId,"E"))) 
   {
     EV_ASSERT1(1,"TIEfuseDeviceID::ERROR -  Received following invalid fabcode %s. Please pass a Valid one character Fabcode -  C=DMOS5, D=KFAB, E=DMOS4", WaferId);
     return(( boolean )FALSE );  
   }


   //Make sure lot number is Positive and smaller enough to cover in 14 fuses
   //if ((LotNumber < 0) || LotNumber > 9999999)
   

   //8 bits allowed for xcoord
   if ((Probe_X < 1) || (Probe_X > 255))
   {
     EV_ASSERT1(1,"TIEfuseDeviceID::ERROR -  Received invalid X-Coordinate: %d. Please pass a wafer number from 1 to 24",Probe_X);
     return(( boolean )FALSE );  
   }

   //8 bits allowed for ycoord
   if ((Probe_Y < 1) || (Probe_Y > 255))
   {
     EV_ASSERT1(1,"TIEfuseDeviceID::ERROR -  Received invalid Y-Coordinate: %d. Please pass a wafer number from 1 to 24",Probe_Y);
     return(( boolean )FALSE );  
   }
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // TIEfuseDeviceID::ParamCheck */

//------------------------------------------------------------------------------
void TIEfuseDeviceID::Reset( void )
{
} // TIEfuseDeviceID::Reset */

//------------------------------------------------------------------------------
const char* TIEfuseDeviceID::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TIEfuseDeviceID::CompileDate */

