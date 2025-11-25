//  Module : TIEfuseRepair.cxx
//  Purpose: Source file for TIEfuseRepair
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "TIEfuseRepair.hxx"
#include "TIEfuseRepair.mid"
#include <sys/stat.h>
#include <tm_globals.hxx>




#include <tm_globals.hxx>
#include <etic/EVe_TestPatterns.hxx>
#include <etic/EVe_PinTypeMix.hxx>
#include <etic/EVe_VoltagePs.hxx>
#include <etic/EVe_ExecutePatterns.hxx>
#include <PSeq.hxx>



#define DEBUG 0
#define EFUSE_DEBUG 0
#define BUFSIZE  256
#define BIGBUFSIZE 4096
#define TRUTH(A,B)
#define TOKENS                  " |'`\n\r\t,"



//Number of times we should try programming before giving up
#define NUM_ATTEMPTS 10
//Set FF from bit 64 to 48
#define DUMMY 65535  
//Needed for outdated ParseImageStr() func
#define CHAINCHARS	3
#define BLOCKCHARS	3
#define CHAINCHARSTART 4
#define BLOCKCHARSTART 1
#define LOAD_REF_VEC 0

const float MAXVDD = 3.3;
const float MINVDD = 0.0;
const float MAXVPP = 4.0;
const float MINVPP = 0.0;

char EfuseGoldenImage[BIGBUFSIZE];
char EfuseInitialImage[BIGBUFSIZE];
char EfuseReadImage[NUM_ATTEMPTS][BIGBUFSIZE];
int32 NumOfFusesBlown[NUM_ATTEMPTS];
int32 NumOfFuseToBlow = 0;

//Here's how we get our repair info. This Container is filled during redundancy 
//Executions, and read here.  We will use this info to feed the chain.          
extern evS_RedundancyContainer RedundancyInfo;

//-----------------------Local Functions----------------------------------------

boolean TIEfuseRepair::
Wait(float delay_value) {
    if (delay_value > 1e-6)  // 1uS or less is less than overhead.
        EVt_delay(delay_value, "", __FILE__, __LINE__);

    // dummy read to force a wait for time delay on the TPA server
    //float time_delay_value = read_float(TTDLY, "YYY", __FILE__, __LINE__);

    return(TRUE);
}

boolean TIEfuseRepair:: 
SetSupply(evc_Pgid Pin, float value) {

    ev_pintype_states_t types_used;

    (void)pin_type_mix(Pin, types_used,  "Voltage_read_types", __FILE__, __LINE__);
    //ev_multi_float progvalue = value;

    if (types_used.Power) {
        voltage_ps(Pin, (ev_multi_float)value, (tr_float_t)TR_NO_FLOAT, (tr_float_t)TR_NO_FLOAT, OO_NC, (tr_float_t)TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__);
    } else {
	printf("SetSupply: ERROR - Need to supply a power pin for 'VddPin' and 'VppPin' arguments\n"); 
	return FALSE;
    }
    return TRUE;

}

boolean TIEfuseRepair::
UpdateSpec(char * Spec, char * value) {
   double result;
   char ExprToSend[BUFSIZE];
   char ExprToRecieve[BUFSIZE];
   char ErrorMessage[BIGBUFSIZE];

   sprintf(ExprToSend, "%s->%s",value,Spec);
   if (DEBUG) fprintf(stderr, "UpdateSpec: Attempting to set %s = %s\n",Spec,value);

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
       
       EV_ASSERT2(1,"TIEfuseDeviceID:: WARNING:following spec is not declared: %s\n%s",Spec,ErrorMessage);
   }
  return FALSE;
}

boolean TIEfuseRepair:: 
RunPat(EfuseThreads Pattern_index, boolean Override_fails, int32 Ignore_fail_count) {
//----- Check that A pattern sequence is specified 
        if (EVt_NUMBER_OF_PATTERN_STOPS == 0) {
            EVm_error("PatternSeq entry object is not specified.\n\tYou need to put a valid Pattern Sequence in the entry object", __FILE__, __LINE__);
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

void TIEfuseRepair::
split4vecs(int32 *vec, int32 &tmpint) {
	//for (int ii = 0; ii < 4; ii++) vec[ii] = (tmpint >> ((3-ii)*8)) & 0x000000ff;
	for (int ii = 0; ii < 4; ii++) vec[ii] = (tmpint >> ((3-ii)*8)) & 0x000000ff;
}

void TIEfuseRepair::
join4vecs(int32 *vec, int32 &tmpint) {
	tmpint = 0;
	for (int ii = 0; ii < 4; ii++) tmpint |= (vec[ii] &0x000000ff) << ((3-ii)*8);
}
void TIEfuseRepair::
split8vecs(int32 *vec, int32 &tmpint) {
	for (int ii = 0; ii < 8; ii++) vec[ii] = (tmpint >> (ii*4)) & 0x0000000f;
}
void TIEfuseRepair::
join8vecs(int32 *vec, int32 &tmpint) {
	tmpint = 0;
	for (int ii = 0; ii < 8; ii++) tmpint |= (vec[ii] &0x0000000f) << (ii*4);
}



void TIEfuseRepair::
CompareImages(FuseImage &Image_golden, FuseImage &Image, int32 &result) {
   int32 cmp_result[MAXWORDS];
   result = 0;

	int32 imgword = 0;
	for (imgword = 0  ; imgword < MAXWORDS  ; imgword++) { 
              if ((Image_golden.Word[imgword] ^ Image.Word[imgword]) == 0){ cmp_result[imgword] = 0;}
              else {cmp_result[imgword] = 1; }
	      }
	for (imgword = 0; imgword < MAXWORDS; imgword++) result |= (cmp_result[imgword] &0x00000001) << (imgword);
}
 

void TIEfuseRepair::
UpdateWriteImage(FuseImage &Image_golden, FuseImage &Image_read, FuseImage &Image_write) {
  int result[32],gold[32],read[32];

        FuseImage NewImage_to_write; //new Image cleared as declared
     //   Image_golden.Print();
     //   Image_write.Print();
     //   NewImage_to_write.Print();

        for (int32 imgword = 0; imgword < MAXWORDS; imgword++){
              for (int ii= 0; ii < 32; ii++){
                result[ii] = ((Image_golden.Word[imgword]>> (31-ii) & 0x00000001) && !(Image_read.Word[imgword] >> (31-ii) & 0x00000001)? 1:0);
                NewImage_to_write.Word[imgword] |= (result[ii] & 0x00000001) <<(31- ii);

             if(DEBUG){
                gold[ii] = Image_golden.Word[imgword] >> (31-ii) & 0x00000001;
                read[ii] = Image_read.Word[imgword] >> (31-ii) & 0x000000001;
                printf("gold:%d, read:%d, result[%d] =%d\n",gold[ii], read[ii], ii, result[ii]);
                }
              } 
           Image_write.Word[imgword] = NewImage_to_write.Word[imgword]; // update the new words to write to efuse
       } 

}

boolean  TIEfuseRepair::
ReadChain(FuseImage &Image, EfuseThreads ReadThread, int32 FirstVector, int32 bitstoswizzle) {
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

        Image.Clear();

	//******************************************************************************************
	//The ThreadToDump corresponds to a pattern index in the Efuse PatternSeq.
	//See the EfuseThreads enum above.
	//******************************************************************************************

	//Run the Thread that reads Chain pattern once, so that we can start Pulling fails.
	//Set the IgnoreFailcount so that we don't run out of fail-log memory before we get to FirstVector.
	int32 Ignorefailcnt = (FirstVector/8);
	boolean result = RunPat(ReadThread,TRUE,Ignorefailcnt);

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


	FuseImage ErrorImage;  //A couple of new images. Cleared at Declaration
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
   	if(EFUSE_DEBUG){ 
 	  printf("\nRead Image BEFORE swizzle:\n");	
          Image.Print();
          Image.Swizzle(bitstoswizzle);
 	  printf("\nRead Image After swizzle:\n");	
          Image.Print();
        } else {
          Image.Swizzle(bitstoswizzle);
	}
	return TRUE;
	  
}
boolean TIEfuseRepair::
DumpVectors(FuseImage &Image, EfuseThreads ThreadToDump, int32 ReferenceVector, int32 FirstVector) {
   int32 *error_flag = NULL;
   char ErrString[BUFSIZE];
   int32 PatternPointer;
   int32 tmpint1;
   int32 vec[4];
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
	//See the EfuseThreads enum above.
	//******************************************************************************************

	//Run the Write_reg pattern once, so that we can get the Pattern offset from CPM.
	boolean result = RunPat(ThreadToDump);
        //if (!result) {
	 // EVm_error("TIEfuseDeviceID::ERROR - Running the Efuse Pattern\n", __FILE__, __LINE__);
	 // return FALSE;
       //	}

	//Read the Pattern Offset to thread  
        int32 PatternOffset = tr_read_int(TPA_0, IGSTART, ~Instance, error_flag);
        //printf("Pattern Offset = %d", PatternOffset);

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

	tmpint1 = PatternOffset + ((ReferenceVector  / 4)*4);
	write_int(FACPMA, InPin, tmpint1);

     	//Read inback and see if we wrote it correctly.  
        PatternPointer = tr_read_int(TPA_0, FACPMA, ~Instance, error_flag);

        if (error_flag != NULL || PatternPointer != tmpint1) {
	   EVm_error("TIEfuseDeviceID::ERROR - Writing Address for First Four Input Vector", __FILE__, __LINE__);          return FALSE;
        }

	//Now read the four reference vectors and save LTSA for later
        tmpint1 = tr_read_int(TPA_0, FACPM, ~Instance, error_flag);

        if ((error_flag != NULL || tmpint1 < 1 ) ) {
	   EVm_error("TIEfuseDeviceID::ERROR - Reading reference Vector", __FILE__, __LINE__);
          return FALSE;
        }
	split4vecs(vec,tmpint1);
	zeros_vec = vec[0]; ones_vec = vec[2];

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


	FuseImage ReadImage, ErrorImage;  //A couple of new images. Cleared at Declaration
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
	      for (int ii = 0 ; ii< 4  ; ii++) { 
	         if  (vec[ii] == ones_vec) ReadImage.Word[imgword] |= (0x80000000 >> WordToReadPtr++);
	         else if  (vec[ii] == zeros_vec) WordToReadPtr++; //Defaults to zero.
	         else ErrorImage.Word[imgword] |= (0x80000000 >> WordToReadPtr++); 
	      }

              //Increment the CPM Pointer, set the new CPM pointer 
              PatternPointer += 4;
	      write_int(FACPMA, InPin, PatternPointer);
	   }
	}
	
	ReadImage.Print();
	ErrorImage.Print();
	return TRUE;
}

boolean  TIEfuseRepair::
UpdateVectors(FuseImage &Image, EfuseThreads ThreadToUpdate, int32 ReferenceVector, int32 FirstVector) {

   int32 *error_flag = NULL;
   int32 PatternPointer;
   int32 tmpint1, tmpint2;
   int32 vec[4];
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
		
        //******************************************************************************************
        //******************************************************************************************
        //******************************************************************************************
        //The ThreadToUpdate corresponds to a pattern index in the Efuse PatternSeq.
        //See the FuseIDThreads enum above.
        //******************************************************************************************

        //Use the Input pin for Loading the data into shift register for blowing
        int32 Instance = InPin.GetTCNum(1);

        //Run the Write_reg pattern once, so that we can get the Pattern offset from CPM.
         boolean result = RunPat(ThreadToUpdate);
         if (!result) {
                EVm_error("TIEfuseDeviceID::ERROR - Running the Efuse Pattern\n", __FILE__, __LINE__);
               return (tm_rslt)FAIL;
             }
        //Read the Pattern Offset to thread
         int32 PatternOffset = tr_read_int(TPA_0, IGSTART, ~Instance, error_flag);
         if(DEBUG) {printf("PatternOffset = %d\n",PatternOffset);}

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
        if(DEBUG) {printf("tmpint1 = %d\ntmpint2= %d\n",tmpint1,tmpint2);}
        if (error_flag != NULL || tmpint2 != tmpint1) {
	   EVm_error("TIEfuseDeviceID::ERROR - Writing Address for Reference Vector", __FILE__, __LINE__);
	  return FALSE;
	}

	//Now read the four reference vectors and save LTSA for later
        tmpint1 = tr_read_int(TPA_0, FACPM, ~Instance, error_flag);
        if ((error_flag != NULL || tmpint1 < 1 ) ) {
	   EVm_error("TIEfuseDeviceID::ERROR - Reading reference Vector", __FILE__, __LINE__);
          return FALSE;
        }
	split4vecs(vec,tmpint1);
	zeros_vec = vec[0]; ones_vec = vec[2];

	//Calculate and write the CPM Pointer to point to First Input vectors 
	tmpint1 = PatternOffset + ((FirstVector /4)*4);
	write_int(FACPMA, InPin, tmpint1);

	//Read it back and make sure we set it properly.  If it's good, save it.
        PatternPointer = tr_read_int(TPA_0, FACPMA, ~Instance, error_flag);
        if (error_flag != NULL || PatternPointer != tmpint1) {
	   EVm_error("TIEfuseDeviceID::ERROR - Writing Address for First Four Input Vector", __FILE__, __LINE__);          return FALSE;
        }

	//******************************************************************************************
	//Now we Upload the Image data to CPM.  Since we guarantee our StartVector is divisible 
	//by four, and Since any pattern is going to be loaded into a valid byfour CPM boundary,
	//We can do this with a nested loop.  A LOT easier than if you allow the StartVector to
	//Be anything you want and try to adjust as you go.  Trust me, I wasted a day trying...
	//******************************************************************************************
	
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
	return TRUE;
}

int32 TIEfuseRepair::
CheckForChange () const
{
        if ((TimeStamp >= 0) && (strlen (FullPath) > 0)) {
                struct stat rec;
                if (stat (FullPath, &rec) == 0) {
                        if (TimeStamp < rec.st_mtim.tv_sec)
                                return TRUE;
                }
        }
        return FALSE;
}

int32 TIEfuseRepair::
FindBitMapId (const char *name) 
{
    if ((name != NULL) && (strlen (name) > 0)) {
        EV_BitMapContainer *BMC = (EV_BitMapContainer *) TR_FindSymbol (name, EV_MEMORY_BITMAP);
        if (BMC != NULL)
            return BMC -> MemoryId ();
    }
    fprintf (stdout, "ERROR: Unable to find BitMap %s in shared memory\n", name);
    return -1;
};

int32 TIEfuseRepair::
ReadFuseChainConfigFile() {
    char buff[sizeof (FullPath)];
    char bmname[sizeof (FullPath)];
    int totalbits = 0;

    //Pretend we're csh and resolve the user's file name into a full path.
    if ((strlen(FullPath) == 0) && (FuseChainConfigFile != NULL) && (strlen (FuseChainConfigFile) > 0)) {
        if ((FuseChainConfigFile[0] != '\0') && (FuseChainConfigFile[0] != '/') && (FuseChainConfigFile[0] != '~')){
           strcpy (buff, EV_CURTP -> GetDir ());
           char *ptr = strrchr (buff, '/');
           if (ptr != NULL)
             *(ptr + 1) = '\0';
           else
             buff[0] = '\0';
           strcat (buff, FuseChainConfigFile);
        }
        else 
	   sprintf (buff, "%s", FuseChainConfigFile);
	strcpy (FullPath, buff);
    }

    //Check to see if the timestamp on the file has been changed before we load it.
    if ( CheckForChange() || DEBUG )  { 
        NumElems=0;
        char *tok, *chrptr;
	int32 lineno = 0;
        FILE *fuseinfo = fopen(FullPath,"r");
	fgets(buff,sizeof(buff),fuseinfo); lineno++;
	while (!feof(fuseinfo)) {

	
	 if (buff[0] != '#')  { //line in not a comment

	   //****Determine whether it's a Row or Col elemement*/
	   tok = strtok(buff,TOKENS);
	   if (tok == NULL)  {
	      EV_WARNING2(0,"TIEfuseRepair::ReadFuseChainConfigFile() - Error Couldn't parse \
		\nline %d of file %s\n",lineno, FullPath);
	      return -1;
	   }
           for (chrptr = tok; *chrptr != '\0'; chrptr++) *chrptr = toupper(*chrptr);
	   if (strstr (tok, "ROW")) 
	      ElementInfo[NumElems].type = EVM_RowSoln;
	   else if (strstr (tok, "COL"))
              ElementInfo[NumElems].type = EVM_ColSoln;
	   else {
              EV_WARNING3(0,"TIEfuseRepair::ReadFuseChainConfigFile() - Error  near %s Couldn't determine whether this. \
              \nline is supposed to represent a COL or ROW element.  line %d of file %s\n", tok ,lineno, FullPath);
	      return -1;
	   }

	   //****Get the bmid*/
	   tok = strtok(NULL,TOKENS);
	   if (tok == NULL)  {
	      EV_WARNING2(0,"TIEfuseRepair::ReadFuseChainConfigFile() - Error Couldn't parse \
		\nline %d of file %s\n",lineno, FullPath);
	      return -1;
	   }
	   int bmid  = FindBitMapId ((const char *) tok);
	   if (bmid == -1) {
	      EV_WARNING3(0,"TIEfuseRepair::ReadFuseChainConfigFile() - Error Couldn't find the bitmap %s. \
		\nline %d of file %s\n",tok,lineno, FullPath);
	      return -1;
	   }
   	   ElementInfo[NumElems].bmid = bmid;	
	   strcpy(bmname,tok); //Save the name for later
	   

	   //****Get the block number*/
	   tok = strtok(NULL,TOKENS);
	   if (tok == NULL)  {
	      EV_WARNING2(0,"TIEfuseRepair::ReadFuseChainConfigFile() - Error Couldn't parse \
		\nline %d of file %s\n",lineno, FullPath);
	      return -1;
	   }
	   int32 block = atoi(tok);
	   if ((tok[0] < '0') || (tok[0] > '9'))  { //atio() returns zero if error... which is a valid block number.
	      EV_WARNING3(0,"TIEfuseRepair::ReadFuseChainConfigFile() - Error invalid block number near %s. \
		\nline %d of file %s\n",tok,lineno, FullPath);
	      return -1;
	   }
   	   ElementInfo[NumElems].block = block;	

	   
	   //****Get the number of bits for this element*/
	   //****WARNING... This Number does NOT include enable bit	*/
	   tok = strtok(NULL,TOKENS);
	   if (tok == NULL)  {
	      EV_WARNING2(0,"TIEfuseRepair::ReadFuseChainConfigFile() - Error Couldn't parse \
		\nline %d of file %s\n",lineno, FullPath);
	      return -1;
	   }
	   int32 bits = atoi(tok);
	   if ((tok[0] < '0') || (tok[0] > '9'))  { //atio() returns zero if error... which is a valid block number.
	      EV_WARNING3(0,"TIEfuseRepair::ReadFuseChainConfigFile() - Error invalid number of bits near %s. \
		\nline %d of file %s\n",tok,lineno, FullPath);
	      return -1;
	   }
   	   ElementInfo[NumElems].bits = bits ; //Don't Subtract one for the enable bit	
   	   ElementInfo[NumElems].bits = bits - 1; //Subtract one for the enable bit	

	   //****Determin whether enable is LSB or MBS*/
	   tok = strtok(NULL,TOKENS);
	   if (tok == NULL)  {
	      EV_WARNING2(0,"TIEfuseRepair::ReadFuseChainConfigFile() - Error Couldn't parse \
		\nline %d of file %s\n",lineno, FullPath);
	      return -1;
	   }
           for (chrptr = tok; *chrptr != '\0'; chrptr++) *chrptr = toupper(*chrptr);
	   if (strstr(tok,"LSB")) 
		ElementInfo[NumElems].orderofenable = 0;
	   else if (strstr(tok,"MSB")) 
		ElementInfo[NumElems].orderofenable = 1;
	   else  { 
	      EV_WARNING3(0,"TIEfuseRepair::ReadFuseChainConfigFile() - Couldn't figure out where to put the enable \
		\nbit for this element.  The entry %s should read either MSB or LSB.\n",tok,lineno, FullPath);
	      return -1;
	   }

	   //OK done parsing the line.  Skip the rest of line, and Take care of accounting
	   //totalbits += bits +1; //Add one for enable bit
	   totalbits += bits; //Don't add one for enable bit

	   if (DEBUG) {
		printf("\n%s:Line %d, ", FullPath, lineno);
		printf("Added element %d - bmid=%d, bmname = %s, ", NumElems, ElementInfo[NumElems].bmid, bmname);
		printf("block=%d, bits=%d, ", ElementInfo[NumElems].block, ElementInfo[NumElems].bits);
		printf("type=%s, ", (ElementInfo[NumElems].type == EVM_RowSoln) ? "EVM_RowSoln" : "EVM_ColSoln"); 
		printf("totalbits = %d", totalbits);
	   }

           NumElems++;  //If we got this far, successfully added an element.
         } //Line is Not a comment

	 fgets(buff,sizeof(buff),fuseinfo); lineno++;
	} //While

 	fclose (fuseinfo);	
    	struct stat rec;
	stat (FullPath, &rec);
	TimeStamp = rec.st_mtim.tv_sec;

        if (totalbits != NumberOfBitsInChain) {
          EV_WARNING2(0,"TIEfuseRepair::ReadFuseChainConfigFile() - ERROR.  The Total number of bits \
	    \ncalculated from the fuse chaininfofile (%d) didn't match the number NumberOfBitsInChain \
	    \nargument (%d) that was passed in.", totalbits, NumberOfBitsInChain);
	  return -1;
        }

	printf ("\n\nTIEfuseRepair: Loaded FuseChainConfigFile - %s.",FullPath);
	printf ("\nTIEfuseRepair: NumElems = %d, NumberNumberOfBitsInChain = %d\n\n",NumElems, totalbits);
    } //CheckforChange
    return NumElems;
}

int32 TIEfuseRepair::
ParseFuseImageStr() {
    char buff[BIGBUFSIZE]; 
    char tmp[CHAINCHARS+2]; //need space for string termination char
    char tmp1[BLOCKCHARS+2]; //need space for string termination char 
    char * tok;
    NumElems=0;
    int32 totalbits = 0;

    strcpy(buff,ImageStr);
    tok = strtok(buff,TOKENS);

    /* While there's a string left to parse, bits left to assign, and unused elements */
    /* Under normal conditions, we expect to bug out of this while loop when there's  */
    /* no string left to parse.  The other two are error conditions.                  */
    while ((tok != NULL) && (totalbits < MAXNUMBITS)) {
  	//memset(tmp,'\0',sizeof(tmp)); //following copy won't put string temination chars
  	//memset(tmp1,'\0',sizeof(tmp1)); //following copy won't put string temination chars

        int jj = 0; int kk = 0;	
	int ii = 0;
 	for (ii = BLOCKCHARSTART ; ii< (BLOCKCHARSTART + BLOCKCHARS) ; ii++) 
		tmp[jj++] = tok[ii];
 	for (ii = CHAINCHARSTART ; ii< (CHAINCHARSTART + CHAINCHARS) ; ii++) 
		tmp1[kk++] = tok[ii];
	tmp[jj] = '\0'; tmp1[kk] = '\0';

	int block = atoi(tmp);
	int bits = atoi(tmp1);
        if (tok[0]=='C') {
	  ElementInfo[NumElems].type = EVM_ColSoln;
	  ElementInfo[NumElems].block = block;
	  ElementInfo[NumElems].bits = bits;
	}
	else if (tok[0]=='R') { 	
	  ElementInfo[NumElems].type = EVM_RowSoln;
	  ElementInfo[NumElems].block = block;
	  ElementInfo[NumElems].bits = bits;
	} else {
	  printf("TIEfuseRepair::ParseFuseImageStr() - ERROR Invalid FuseImageStr");
	  return -1;
        }

        tok = strtok(NULL,TOKENS);
        NumElems++;
	totalbits += bits +1; //Add one for enable bit
    }

    if (totalbits != NumberOfBitsInChain) {
        printf("TIEfuseRepair::ParseFuseImageStr() - ERROR ");
	printf("number of bits in FuseImageStr (%d) doesn't match NumberOfBitsInChain(%d)\n",
	      totalbits, NumberOfBitsInChain);
	return -1;
    }

    return NumElems;
}

boolean TIEfuseRepair::
ParamCheckPatterns() {
    //Get the Current Pattern Sequence Object and check that all patterns exist.
    EVO_TIPattern* pat_LV = NULL ;
    EVO_Thread*    thread;
    EVO_PSeq*      PSeq ;

    //char * pseq;
    //pseq = evc_RunTime::GetPatternSequenceName();
    //PSeq = (EVO_PSeq*) TR_FindSymbol(pseq,EV_PAT_SEQ);
    PSeq = EV_CURTP->GetActivePSeq();
    if (PSeq==NULL) {
           EV_WARNING0(0,"TIEfuseRepair::ERROR - Couldn't find a Default pattern sequence object\n");
	   return ((boolean)FALSE);
    }

    //Check PatternForRead
    thread = PSeq->GetThread(PatternForRead);
    if (thread == NULL) {
           EV_WARNING0(0,"TIEfuseRepair::ERROR - Couldn't find the thread that you specified for normal read\n");
	   return ((boolean)FALSE);
    }
    int32 numrows = thread->NumRows(EVS_InternalMode);
    if (numrows != 1) {
           EV_WARNING0(0,"TIEfuseRepair::ERROR - You must have one pattern (row) in the normal read thread \n");
	   return ((boolean)FALSE);
    }
	

    //Check PatternForMarginRead
    thread = PSeq->GetThread(PatternForMarginRead);
    if (thread == NULL) {
           EV_WARNING0(0,"TIEfuseRepair::ERROR - Couldn't find the thread that you specified for margin read\n");
	   return ((boolean)FALSE);
    }
    numrows= thread->NumRows(EVS_InternalMode);
    if (numrows != 1) {
           EV_WARNING0(0,"TIEfuseRepair::ERROR - You must have one pattern (row) in the margin read thread \n");
	   return ((boolean)FALSE);
    }
		
    //Check PatternForLoad
    thread = PSeq->GetThread(PatternForLoad);
    if (thread == NULL) {
           EV_WARNING0(0,"TIEfuseRepair::ERROR - Couldn't find the thread that you specified for load\n");
	   return ((boolean)FALSE);
    }
    numrows= thread->NumRows(EVS_InternalMode);
    if (numrows != 1) {
           EV_WARNING0(0,"TIEfuseRepair::ERROR - You must have one pattern (row) in the load thread \n");
	   return ((boolean)FALSE);
    }
	
	
    //Check PatternForProg
    thread = PSeq->GetThread(PatternForProg);
    if (thread == NULL) {
           EV_WARNING0(0,"TIEfuseRepair::ERROR - Couldn't find the thread that you specified for program\n");
	   return ((boolean)FALSE);
    }
    numrows= thread->NumRows(EVS_InternalMode);
    if (numrows != 1) {
           EV_WARNING0(0,"TIEfuseRepair::ERROR - You must have one pattern (row) in the load program \n");
	   return ((boolean)FALSE);
    }

return((boolean)TRUE);
}

boolean TIEfuseRepair::
AssignRepairElememts(int32 site) {

 /* Reset the solutions assigned from the previous iteration*/
 int32 elem=0;
 for (elem=0  ; elem< NumElems; elem++) {
    ElementInfo[elem].ClearSoln();
 }
 /* Get the number of Bitmaps We ran redundancy on.  */
 /* NOTE:  There is a minor issue here.  Whether we  */
 /* ran TIRedundancy microflow method zero times, or */
 /* one, we get a zero for largest defined.          */
 /* That's why we do the bit about makeig sure that  */
 /* That the solution info is valid befor continuing */
 int32 NumBid = RedundancyInfo.LargestDefined();
 
 for (int bid = 0 ; bid  <= NumBid ; bid++) { //if NumBid=0 is unclear.  Could mean one or no bitmaps...
  evS_VMRedContArray &RDC = RedundancyInfo[bid]; //Warning, will create a RedundancyInfo if there isn't one yet
  evS_VMRedContSite &SiteRedunInfo = RDC[site -1]; 
  // Since NumBid =0 is unclear (see above) we need to check for validity 
  if ((SiteRedunInfo.GetNumSlices()) && (SiteRedunInfo.GetBMId() > -1)) { 
      //Get the BID from the solution container.  
      BId = SiteRedunInfo.GetBMId();

   //Note:  These are dummy variables for the call below to GetRedunInfo.  The variables we really want 
   //       (slicecoldim, slicerowdim, colspercolrep, rowsperrowrep) are defined globally to the class.
   int32 numslices, reprowsperslice, repcolsperslice, reprowsize, repcolsize, reprowmod,
          repcolmod, rowdomains, coldomains;

   SiteRedunInfo.GetRedunInfo(numslices, slicecoldim, slicerowdim, reprowsperslice, repcolsperslice, reprowsize, 
	  repcolsize, reprowmod, repcolmod, rowdomains, coldomains, colspercolrep, rowsperrowrep);


   Mem_Repairable = TRUE;
   EV_RepResult reslt = SiteRedunInfo.GetResult();

   /* Continue to tne next BId quickly and quietly, if this BId */
   /* If repairable get the solution and assign to the proper */
   /* repair element. is Nominal. */	
   /* If it is Not Repairable set some flags and Continue on, */
   /* so that we can repair the repairable BIds anyhow. This */
   /* is done for more Repair success statistics (the die is */
   /* officially not repairable).  Bug out completely */	
   /* if there is an error in the redundancy solution.*/
   if (DEBUG) printf("Pulled info for bitmap number %d : ",BId); 
   switch (reslt) {
	case EV_Nominal :
	  if (DEBUG) printf ("NOMINAL\n");
	  continue;
	  // break;
	case EV_Repairable :
	  if (DEBUG) printf ("REPAIRABLE\n");
	  break;
	case EV_NonRepairable :
          Mem_Repairable = FALSE;
          Mem_Unrepairable = TRUE;
	  if (DEBUG) printf ("REPAIRABLE\n");
	  continue;
	  // break;
	default :
	   if (DEBUG) printf ("ERROR\n");
	   EV_WARNING2(0,"TIEfuseRepair: Error, Redundancy for BId %d Site %d\
	     \nreturned an Unknown or error state.\n",BId,site-1);
	   continue;
	  // break;
   }     

   EV_RedunSolType solntype; int32 solnvalue; int32 soln;

   /* For each valid solution... */ 

   int32 NumSolns = SiteRedunInfo.Largest_assigned();
   for (soln = 0 ; soln< NumSolns ; soln++) {
    SiteRedunInfo.GetSoln(soln,solntype,solnvalue);  
    if (solnvalue > -1) {
     /* ...check each valid solution to each avalilable element, to see */
     /* if there's a match and if the element hasn't been used already. */
     /* If so, remove the block info from the solution, calculate       */
     /* the group number to blow (first group number must be a one),    */
     /* and store the result with the element.  		        */
     for (elem =0  ; elem < NumElems; elem++) {
      if  ((ElementInfo[elem].type == solntype)  && (ElementInfo[elem].value == -1)) {  //Match up solution types.
       if ( (ElementInfo[elem].bmid) == BId ) { //Make sure we have info from the right BId 
	 int32 block = (ElementInfo[elem].block); //Match up the right block
         if (solntype==EVM_RowSoln) {
	  if ((solnvalue >= slicecoldim*block) && (solnvalue < slicecoldim*(block+1))) {
	     ElementInfo[elem].value = ((solnvalue % slicecoldim) / rowsperrowrep);
	     if (DEBUG) printf ("Assigning ROW element %d, BId = %d, block = %d value = %d\n",
		elem, ElementInfo[elem].bmid, ElementInfo[elem].block, ElementInfo[elem].value);
	  }
         } else if (solntype==EVM_ColSoln) {
	  if ((solnvalue >= slicerowdim*block) && (solnvalue < slicerowdim*(block+1))) {
	     ElementInfo[elem].value = ((solnvalue % slicerowdim) / colspercolrep);
	     if (DEBUG) printf ("Assigning COL element %d, BId = %d, block = %d value = %d\n",
		elem, ElementInfo[elem].bmid, ElementInfo[elem].block, ElementInfo[elem].value);
	  }
         } //else
       } // Matching BId  
      } //If soln type (row/col) matches and is not taken
     } //For each repair element
    } //If valid soln 
   } //For all solns
  } //If valid redundancy
 } //For all BIds
return TRUE;
}
		    
boolean TIEfuseRepair::
BuildImage(FuseImage &Image) {

 int32 bitpos=0; int32 tmp;
 for (int ii=0;ii<MAXWORDS;ii++) Image.Word[ii]=0;

  for ( int32 elem =0  ; elem < NumElems; elem++) {

    int32 value = ElementInfo[elem].value;
    if (value > -1) {  //Minus one indicates no data to program, 
      /* hit the enable bit if it's LSB */
      if (ElementInfo[elem].orderofenable == 0) {
         Image.Word[MAXWORDS-1-(bitpos/32)] |= 0x00000001 << (bitpos%32);
         bitpos++;
      }
      for (int bit=0  ; bit < ElementInfo[elem].bits ; bit++) {
         /* build the image bit by bit.*/
         tmp = (value >> bit) & 0x00000001;
         if (tmp) Image.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32); 
         /* Increment absolute bitposition in image */ 
         bitpos++;
      }
      /* hit the enable bit if it's MSB*/
      if (ElementInfo[elem].orderofenable == 1) {
        Image.Word[MAXWORDS-1-(bitpos/32)] |= 0x00000001 << (bitpos%32); 
        bitpos++;
      }
      /* Now that we've extracted the solution info, */
      /* clear the element for re-use */ 
      ElementInfo[elem].ClearSoln();
    } else {
      /*Skip the proper number of bits in image*/
      bitpos += ElementInfo[elem].bits + 1;  
    }
  } // For each element
 return ((boolean)TRUE);
}

//-------------------End Local Functions----------------------------------------
//------------------------------------------------------------------------------
tm_rslt TIEfuseRepair::Execute( void ){

 
 int32 comp_result, zero_comp_result;
 int32 *error_flag = NULL;
 FuseImage ImageToWrite, ImageToWrite_golden, ImageFromRead, tmpImage1, tmpImage2;
 FuseImage ZeroImage;


   /* These flase are for DeviceID , bit 53 and 54*/
   Mem_Repairable = FALSE; 
   Mem_Unrepairable = FALSE;

   /* Finish Parameter checking.  Patterns can only be checked at run time */
    if (ParamCheckPatterns() == FALSE) {
      printf("ParamCheckPatterns Failed\n");
      return (tm_rslt)PARAM_FAIL;
    }

   /* Parse the Image file and configure ElementInfo Array */ 
   /* With Available Element information and where each element */ 
   /* maps into the Fuse Chain                                  */ 
    if (ReadFuseChainConfigFile() == -1) {
	printf("ReadFuseChainConfigFile Failed\n");
	return (tm_rslt)PARAM_FAIL; 
    }


   /* Since each site has it's own efuse controller*/
   /* and (hence it's own input and output pins)  */
   /* this method will have to be executed once   */
   /* per site With the site passed in as an arg. */

   int32 site = 1;
   /* Assign the proper repairs to the proper repair elements */
   if (AssignRepairElememts(site) == FALSE) {
        //Method executed fine.  Just that this die is not-repairable, or it's nominal
	return (tm_rslt)PASS; 
   }

   /* Build the image to write from the assigned elements above*/
   if (BuildImage(ImageToWrite) == FALSE) {
	//If we couldn't build and image, then we failed.
	return (tm_rslt)FAIL;
   }

   if(EFUSE_DEBUG){ ImageToWrite.Set(0XFFFFFFFF);}

   //ImageToWrite.Print();

   // Create the golden Image to write
   int imgword = 0;
   for (imgword = 0; imgword < MAXWORDS; imgword++){
        ImageToWrite_golden.Word[imgword] = ImageToWrite.Word[imgword];
   }

   /* count the number of fuses to blow */
   NumOfFuseToBlow = ImageToWrite_golden.NumberOfFuse();
  
   //Save Golden Image for later sending to testware
   ImageToWrite_golden.PrintToHexStr(EfuseGoldenImage);
   printf("\nRepair ImageToWrite = %s", EfuseGoldenImage);
  
   //Save Golden Image for later sending to testware
   //char StrToSend[BIGBUFSIZE];
   //ImageToWrite_golden.PrintToStr(EfuseGoldenImage);

   // Create an image with all zeroes
   for (imgword = 0; imgword < MAXWORDS; imgword++){
              ZeroImage.Word[imgword] = 0;
   }

   ReadChain( ImageFromRead, PatternForRead, StartVectorForRead, (MAXNUMBITS - NumberOfBitsInChain));

   //Save Read Images for later sending to testware
   ImageFromRead.PrintToHexStr(EfuseInitialImage);
   printf("\nRepair ImageFromRead = %s\n", EfuseInitialImage);

   if(Read_Only){
 
      // Set these variables so that testware would not hang   
      for(int i=1; i< NUM_ATTEMPTS; i++){
        ImageFromRead.PrintToHexStr(EfuseReadImage[i]);
      }

      if(Data_Log){ 
         printf("\n*************************************** Image Read From Fuses **********************");
         ImageFromRead.Print();
         printf("\n****************************** Golden Image calculated from solution ***************");
         ImageToWrite_golden.Print();
      }
      return (tm_rslt)PASS;
    }   


   CompareImages(ZeroImage, ImageFromRead, comp_result);
// comp_result = 0;  // for debug
   if (comp_result) {
       printf("\nWARNING: Some bits have already been programmed on this Die !!!!\n" );
       //if(Data_Log){ printf("ImageFromRead:\n");ImageFromRead.Print();}
       printf("ImageFromRead:\n");ImageFromRead.Print();
       return((tm_rslt)PASS ); 
   }

   CompareImages(ZeroImage, ImageToWrite_golden, zero_comp_result);
   if (!zero_comp_result) {
       printf("\nWARNING: There is no information to program.\n"); 
       printf("Must be a Nominal Die!!!!\n" );
       //if(Data_Log) {printf("ImageToWrite:\n");ImageToWrite_golden.Print();}
       printf("ImageToWrite:\n");ImageToWrite_golden.Print();
       return (tm_rslt)PASS;
   }

   int32 efuse_program = 1;



   if(Data_Log) {printf("\n\nFuse Image read before programing:");ImageFromRead.Print();}

   do{
          UpdateWriteImage( ImageToWrite_golden, ImageFromRead, ImageToWrite);

          UpdateVectors( ImageToWrite, PatternForLoad , LOAD_REF_VEC, StartVectorForLoad);
               
          NumOfFusesBlown[efuse_program] = ImageFromRead.NumberOfFuse();
          //printf("\nNumber Of Fuses Blown[%d]: %d", efuse_program,NumOfFusesBlown[efuse_program]);

          //Save Read Images for later sending to testware
          ImageFromRead.PrintToHexStr(EfuseReadImage[efuse_program]);
          printf("\nImageFromRead[%d] = %s",efuse_program, EfuseReadImage[efuse_program]);

          if(Data_Log){
             printf("\n************************************** #of Efuse Try: %d ****************************",efuse_program);
             printf("\nImageToWrite_golden:");ImageToWrite_golden.Print();
             printf("\nImageFromRead:");ImageFromRead.Print();
             printf("\nImageToWrite:");ImageToWrite.Print();
          } else {printf("\nProgramming Efuses... Try %d ",efuse_program);}

          // Set the VDD and VPP to 2.5v
         if(!SetSupply(VddPin, LoadVdd)) return((tm_rslt)FAIL );
         if(!SetSupply(VppPin, LoadVpp)) return((tm_rslt)FAIL );
         Wait(0.2);  //100ms delay

         boolean result = RunPat(PatternForLoad);
            if (!result) {
         EVm_error("TIEfuseRepair::ERROR - Running the Efuse Pattern\n", __FILE__, __LINE__);
         return (tm_rslt)FAIL;
          }

          //Before ProgramEfuse cell, need to set the VPP to program volatge (3.0V)
	  if(!SetSupply(VddPin, ProgVdd)) return((tm_rslt)FAIL);
	  if(!SetSupply(VppPin, ProgVpp)) return((tm_rslt)FAIL);
          Wait(0.5);   //100ms delay

	  result = RunPat(PatternForProg);
          if (!result) {
	        EVm_error("TIEfuseRepair::ERROR - Running the Efuse Pattern\n", __FILE__, __LINE__);
	        return (tm_rslt)FAIL;
           }

           //BEfore Read the Repair Chain, need to set the VDD and VPP to normal (1.5V)
	   if(!SetSupply(VppPin, MReadVpp)) return((tm_rslt)FAIL );
	   if(!SetSupply(VddPin, MReadVdd)) return((tm_rslt)FAIL );
           Wait(0.1);   //100ms delay

           ReadChain( ImageFromRead, PatternForRead, StartVectorForRead, (MAXNUMBITS - NumberOfBitsInChain));

           CompareImages(ImageToWrite_golden, ImageFromRead, comp_result);
           efuse_program++;

    }while(efuse_program < NUM_ATTEMPTS && comp_result != 0 );

    // Non-margin Reading
    if(!SetSupply(VppPin, ReadVpp)) return((tm_rslt)FAIL );
    if(!SetSupply(VddPin, ReadVdd)) return((tm_rslt)FAIL );
    Wait(0.1);   //100ms delay
    ReadChain( ImageFromRead, PatternForRead, StartVectorForRead, (MAXNUMBITS - NumberOfBitsInChain));

    if(Data_Log){
       printf("\n************************************** #of Efuse Try: %d ***************************",efuse_program);
       printf("\nImageToWrite_golden:");ImageToWrite_golden.Print();
       printf("\nImageFromRead:");ImageFromRead.Print();
    }

    CompareImages(ImageToWrite_golden, ImageFromRead, comp_result);
    if (comp_result) {
       printf("\n\n********************** FAIL: Programming Efuses !!!! ********************************\n");
       return (tm_rslt)FAIL;
    }
    else {
    
       printf("\n\n********************** PASS: Efuse Pogramed sucessfully!! ***************************\n");
       return((tm_rslt)PASS );
    }



    //Save Final Image for later sending to testware
    //ImageFromRead.PrintToStr(EfuseFinalImage);

    //if(efuse_program < NUM_ATTEMPTS){
    //   NumOfFusesBlown[efuse_program] = ImageFromRead.NumberOfFuse();
    //   //printf("\nNumber Of Fuses Blown[%d]: %d", efuse_program,NumOfFusesBlown[efuse_program]);

       //Save Read Images for later sending to testware
    //   ImageFromRead.PrintToHexStr(EfuseReadImage[efuse_program]);
    //   printf("\nImageFromRead[%d] = %s",efuse_program, EfuseReadImage[efuse_program]);

     //  if(Data_Log){
     //            printf("\n************************************** #of Efuse Try: %d ***************************",efuse_program);
      //     printf("\nImageToWrite_golden:");ImageToWrite_golden.Print();
      //    printf("\nImageFromRead:");ImageFromRead.Print();
      // }
      // printf("\n\n********************** PASS: Efuse Pogramed sucessfully!! ***************************\n");
      // return((tm_rslt)PASS );
     //}
    //else {
       //NumOfFusesBlown[efuse_program] = ImageFromRead.NumberOfFuse();
       //printf("\nNumber Of Fuses Blown[%d]: %d", efuse_program,NumOfFusesBlown[efuse_program]);

       //Save Read Images for later sending to testware
       //ImageFromRead.PrintToHexStr(EfuseReadImage[efuse_program]);
       //printf("\nImageFromRead[%d] = %s",efuse_program, EfuseReadImage[efuse_program]);

       //if(Data_Log){
       //          printf("\n************************************** #of Efuse Try: %d ***************************",efuse_program);
       //    printf("\nImageToWrite_golden:");ImageToWrite_golden.Print();
       //    printf("\nImageFromRead:");ImageFromRead.Print();
       //}
       //printf("\n\n********************** FAIL: Programming Efuses !!!! ********************************\n");
       //return((tm_rslt)FAIL ); 
     //}

} // TIEfuseRepair::Execute */

void TIEfuseRepair::StartUp( void )
{
   NumElems = 0;
   TimeStamp = 0;
   memset (FullPath, char (0), sizeof (FullPath));
} // TIEfuseRepair::StartUp */

//------------------------------------------------------------------------------
boolean TIEfuseRepair::ParamCheck( void )
{
   NumElems = 0;
   TimeStamp = 0;
   memset (FullPath, char (0), sizeof (FullPath));

    //Check that we have one and only one inpin, and one and and only one outpin.
    if ((InPin.NumPins() < 1) || (OutPin.NumPins() < 1)) {
    	EV_WARNING0(0,"TIEfuseRepair::ERROR - Need to specify a pin for InPin and OutPin\n");
	return ((boolean)FALSE);
    }
    if ((InPin.NumPins() > 1) || (OutPin.NumPins() > 1)) {
        EV_WARNING0(0,"TIEfuseRepair::ERROR - Currently only Serial Efuse circuits are supported.\
	\n Please supply only one pin for InPin and only one pin for OutPin\n");
	return ((boolean)FALSE);
    }

    //Check that Start Vectors/Cycles are divisible by eight.
    if ((StartVectorForRead%8) || (StartVectorForMarginRead%8)) {
        EV_WARNING0(0,"TIEfuseRepair::ERROR - StartVectorForRead and StartVectorForMarginRead must\
	\nbe divisible by eight.  Don't forget to pad your pattern appropriately.\n");
	return ((boolean)FALSE);
    }
    if (StartVectorForLoad%8) {
        EV_WARNING0(0,"TIEfuseRepair::ERROR - StartVectorForLoad must be divisible by eight.\
	\nDon't forget to pad your pattern appropriately.\n");
	return ((boolean)FALSE);
    }
    //Currently compiled for 512 bits or less.
    if (NumberOfBitsInChain > 512) {
        EV_WARNING0(0,"TIEfuseRepair::ERROR - This method currently only supports up to 512 bit  \
	\nfuse chains.  If you need more, please contact your friendly memory test apps. engineer\n");
	return ((boolean)FALSE);
    }

    //Check Voltages
    if ((MReadVdd > MAXVDD) || (MReadVdd < MINVDD) || (ReadVdd > MAXVDD) || (ReadVdd < MINVDD) || (LoadVdd > MAXVDD) || (LoadVdd < MINVDD) || (ProgVdd > MAXVDD) || (ProgVdd < MINVDD))  {
           EV_WARNING2(0,"TIEfuseRepair::ERROR - Vdd can only be programmed from %f V to %f ",
	   MINVDD, MAXVDD);
	   return ((boolean)FALSE);
    }
    if ((MReadVpp > MAXVPP) || (MReadVpp < MINVPP) || (ReadVpp > MAXVPP) || (ReadVpp < MINVPP) || (LoadVpp > MAXVPP) || (LoadVpp < MINVPP) || (ProgVpp > MAXVPP) || (ProgVpp < MINVPP))  {
           EV_WARNING2(0,"TIEfuseRepair::ERROR - Vpp can only be programmed from %f V to %f ",
	   MINVPP, MAXVPP);
	   return ((boolean)FALSE);
    }

   //If we made it this far...
   return(( boolean )TRUE );  

} // TIEfuseRepair::ParamCheck */

//------------------------------------------------------------------------------
void TIEfuseRepair::Reset( void )
{
} // TIEfuseRepair::Reset */

//------------------------------------------------------------------------------
const char* TIEfuseRepair::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TIEfuseRepair::CompileDate */

