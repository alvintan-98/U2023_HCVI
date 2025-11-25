//  Module : TIEfuseRepair_Niagara.cxx
//  Purpose: Source file for TIEfuseRepair_Niagara
//  Explanation :      The TIEfuseRepair_Niagara Microflow will contain 11 fields.  These are as follows:
// 
//         Name            |   Data_Type    |   	Description
//      ----------------------------------------------------------------------------------------------------- 
//      Memory_Bitmap:     | MemoryBitMap   |   This is the Redundancy Bitmap for each Array  
//  	Cache_type:        | Caches:        |   This is a user enum, with values assigned for each array
//  	Data_log:          | Boolean        |   Enable this to TRUE to view ImageID parsed out
//  	EnablePin:         | Pin            |   This is the PROG_EN pin for the Serrano 
//  	Row_address:       | Pin            |   This is ram_addr_5:ram_addr_10 for 64 rows
// 	Outpin:            | Pin            |   This is the data0:data31 to read data
// 	PROG_START_VEC:    | Integer        |   First Program location  : Vector(sn_efa_fuseprog.EFA_program_bit0)
// 	Read_START_VEC:    | Integer        |   First Read location  : Vector(sn_efa_fuseread.EFA_read_row)
// 	MaxNumAttempts:    | Integer        |   Default to 5, this is the maximum number of attempts per Row
// 	Read_Start_CYCLE:  | Integer        |   First Read cycle count : Cycles(sn_efa_fuseread.EFA_read_row)
// 	SimulateRead:      | Boolean        |   TRUE will read a simulated file instead of Device
//
//      The explanation for each of these fields are also described in the the Comments of the MicrFlow. 
//      The TIEfuseRepair_Niagara will also return some integer values:
//
//      Conditions         |  Return Value  |          Description
//      ----------------------------------------------------------------------------------------------------
//      PASS EFA Program   |  	0	    |   Sucessful Program of the current Array
//      FAIL EFA Program   |    1	    |   Number of Attempts > MaximumAttempts
//      FAIL DieID         |    2           |   Reached Maximum attemps or ProgValid failed
//      Badrow for DieID   |    3           |   DieID row was pre programed
//      GlobalCounter > 64 |    4           |   Reached Maximum number of Rows 
//      FAIL ProgValid     |    5           |   Could not program 2 out of the 3 bits
//      BlockId not Valid  |    6           |   User Input for Block ID was incorrect
//      Field is Empty     |    7           |   An Error will display for each field that is empty
//      Abnormal exit      |    8           |   Any exit condition which is not defined i.e) Redundancy error
//      EFAsoftRepair 	   |    30          |   EFAsoftRepair Mode Enabled
// 

//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "TIEfuseRepair_Niagara.hxx"
#include "TIEfuseRepair_Niagara.mid"
#include <tm_globals.hxx>
#include <etic/EVe_TestPatterns.hxx>
#include <etic/EVe_PinTypeMix.hxx>
#include <etic/EVe_VoltagePs.hxx>
#include <MFMid.hxx>
#include "RedundancySupport.hxx"


#include <etic/EVe_ExecutePatterns.hxx>
#include <evxa/ProgramControl.hxx>
#include <ev_datalog.hxx>
#include <MemoryBitMap.hxx>
#include <VirtArray.hxx>
#include <ev_ns.hxx>
#include <time.h>
#include <sys/timeb.h>
#include <sys/stat.h>
#include <stdio.h>
#include <iostream.h>
#include <string.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>

#define EFAROWSIZE 64
#define EFACOLSIZE 32
#define BUFSIZE  256
#define TOKENS                  " |'`\n\r\t,"
#define LOAD_REF_VEC 0
#define MAXNUMBITS 32 //Change if NOT 64 bit Die ID register; Also change class TI
#define MAXWORDS MAXNUMBITS/32
#define MAXBLOCKS 4
#define DEBUG 0
#define DEBUG2 0                     // UpdateVec Check
#define DEBUG3 0                      // Main Prog Check
#define PrintData1 1

//#define MAXROWS 52   // added tr 102704 leave 12 rows just in case
#define MAXROWS 48   // added tr 121305 leave 5 rows for core_avail char tracking (row53)

/******* added by kkim 4/27/04 ********************************/


extern boolean EVe_ResponseDataReceive(int32 thread, int32 StartCycle, int32 NumCycles, evc_Pgid Pins, evc_ArrayId &Data,
                          int32 &CyclesCollected);
extern boolean EVe_UpdateVectors( const char * PatName, int32 StartVector, int32 NumVectors, evc_Pgid Pins,  EV_String &Data,
                          int32 &BitsUpdated , int32 ReferenceVector = TR_NO_INT);
extern boolean EVe_GetLabelInfo (int32 ThreadNum, int32 RowInThread, const char * start_label, const char * &PatternName,
                          int32 &PatternAddress, int32 &PatternSize, int32 &PatternCount, int32 &labelAddrInPattern,
                          int32 &labelCountInPattern, int32 &labelCountInThread);
extern boolean EVe_GetLabelInfo( int32 ThreadNum, int32 RowInThread, const char *& PatternName,
                          int32 &PatternAddress, int32 &PatternSize, int32 &PatternCount);


/*enum EfuseThreads {
   LOAD_REG = 0,
   PROG_REG = 1,
   READ_REG = 2
};*/
enum EfuseThreads {
   PROG_REG = 0,
   LOAD_REG = 1,
   READ_REG = 4
};


struct FuseImage {

	//this union Allows access to our FuseImage either by fields 
	//(TIDieIDfields),or bulk - by reading and writing whole 32 bit words.

	int32 Word[MAXWORDS];

        //Methods to get data into and out of a FuseImage 
	//in Bulk (using complete words, not by fields)

        //Constructor  - clears itself
	FuseImage () {
	  for (int ii=0;ii<MAXWORDS;ii++) Word[ii]=0;
	}
       

	void Write(int32 *intarray, int32 numwords) {
	  if (numwords <= MAXWORDS)
	   for (int ii=0;ii<numwords;ii++)
	     Word[ii]=intarray[ii];
	}
	void Read(int32 *intarray, int32 numwords) {
	  if (numwords <= MAXWORDS)
	   for (int ii=0;ii<numwords;ii++)
	     intarray[ii]=Word[ii];
	}
	void Print() {
	   for (int ii=0;ii<MAXWORDS;ii++) {
	      for (int jj=0;jj<32;jj++) 
		 fprintf(stdout,"%1.1x", ((Word[ii] >> (31-jj)) & 0x00000001));
	     //fprintf(stdout,"\n ");
	   }
	   // fprintf(stdout,"\n");
	}
        
	void DecPrint() {
	   for (int ii=0;ii<MAXWORDS;ii++) {
		fprintf(stdout,"\tDEC Value: %d", (Word[ii]));
	    // fprintf(stdout,"\n ");
	   }
	   //fprintf(stdout,"\n");
	}

	void DecTW_Store2( int32 Serial_Row, int32 Serial_type, int32 Status) {
	
	     char buff[BUFSIZE];
   	     char ExprToSend[BUFSIZE];
	     char ExprToRecieve[BUFSIZE];
   	     double result;
	     
	     
	     fprintf(stdout,"\tValue to store in Global Spec: %d", (Word[Serial_Row] & 0x007fffff));
	     
             //**************************** If Serial ID Passes *****************************************
   	     if ( Serial_type == 32 && Status == 0 ) {
		sprintf(ExprToSend, "'%d' -> Lot_SID",   (Word[Serial_Row] & 0x007fffff ) );
   		if (InstantExpr(ExprToSend, EXPR_ANY, result,  ExprToRecieve, BUFSIZE)) 
		   {
       			if (InstantExpr((const char *)ExprToSend,EXPR_ANY,result,ExprToRecieve,BUFSIZE)) 	
			   {
         		    //tr      printf("TA Set Spec:  %s\n\n",ExprToSend);
       			   }
   	           } 
	        else {}
		
	     }
   	     if ( Serial_type == 33 && Status == 0 ) {
	     
		sprintf(ExprToSend, "'%d' -> Lot_SID2",   (Word[Serial_Row] & 0x00000003 ) );
   		if (InstantExpr(ExprToSend, EXPR_ANY, result,  ExprToRecieve, BUFSIZE)) 
		   {
       			if (InstantExpr((const char *)ExprToSend,EXPR_ANY,result,ExprToRecieve,BUFSIZE)) 	
			   {
         		     //tr     printf("TA Set Spec:  %s\n\n",ExprToSend);
       			   }
   	           } 
	        else {}
	     
	        for (int ii=0;ii<MAXWORDS;ii++) 
		    {
		        sprintf(ExprToSend, "'%d' -> Wafer_SID",  ((Word[ii] >> 2) & 0x0000001f));
   		        if (InstantExpr(ExprToSend, EXPR_ANY, result,  ExprToRecieve, BUFSIZE)) 
			   {
       			          if (InstantExpr((const char *)ExprToSend,EXPR_ANY,result,ExprToRecieve,BUFSIZE)) 	
				     {
         		                 //tr   printf("TA Set Spec:  %s\n\n",ExprToSend);
       				     }
   			   } 
			else {}
                    }
		    
		for (int jj=0;jj<MAXWORDS;jj++) 
		    {
		        sprintf(ExprToSend, "'%d' -> Col_SID",  ((Word[jj] >> 13 ) & 0x0000003f ) );
   		        if (InstantExpr(ExprToSend, EXPR_ANY, result,  ExprToRecieve, BUFSIZE)) 
			   {
       			          if (InstantExpr((const char *)ExprToSend,EXPR_ANY,result,ExprToRecieve,BUFSIZE)) 	
				     {
         		              //tr      printf("TA Set Spec:  %s\n\n",ExprToSend);
       			             }
   			   } 
			else {}
		    }
		    
	        for (int kk=0;kk<MAXWORDS;kk++) 
		    {
		        sprintf(ExprToSend, "'%d' -> Row_SID",  ((Word[kk] >> 7 ) & 0x0000003f)  );			
   		        if (InstantExpr(ExprToSend, EXPR_ANY, result,  ExprToRecieve, BUFSIZE)) 
		           {
       			          if (InstantExpr((const char *)ExprToSend,EXPR_ANY,result,ExprToRecieve,BUFSIZE)) 	
				     {
         		              //tr      printf("TA Set Spec:  %s\n\n",ExprToSend);
       				     }
   		           } 
		        else {}
		    }
			  
		for (int ll=0;ll<MAXWORDS;ll++) 
		    {
	                sprintf(ExprToSend, "'%d' -> REPAIR_SID",  ((Word[ll] >> 19 ) & 0x00000001)  );
			if (InstantExpr(ExprToSend, EXPR_ANY, result,  ExprToRecieve, BUFSIZE)) 
			   {
			          if (InstantExpr((const char *)ExprToSend,EXPR_ANY,result,ExprToRecieve,BUFSIZE))        
				     {
		                   //tr         printf("TA Set Spec:  %s\n\n",ExprToSend);
				     }
			   } 
		        else {}
		    }
			
		for (int mm=0;mm<MAXWORDS;mm++) 
		    {
	                sprintf(ExprToSend, "'%d' -> FAB_PROC_SID",  ((Word[mm] >> 19 ) & 0x0000000f)  );
			if (InstantExpr(ExprToSend, EXPR_ANY, result,  ExprToRecieve, BUFSIZE)) 
			   {
			          if (InstantExpr((const char *)ExprToSend,EXPR_ANY,result,ExprToRecieve,BUFSIZE))        
				     {
		                    //tr        printf("TA Set Spec:  %s\n\n",ExprToSend);
			             }
			   } 
		        else {}
		    }
			  
             }       
	  
   	     if ( Serial_type == 34 && Status == 0 ) {
  		
             }
	  
              //**************************** If Serial ID Fails *****************************************
	 
   	     if ( Serial_type == 32 && Status == 1 ) {
		sprintf(ExprToSend, "'8888888' -> Lot_SID" );
   		if (InstantExpr(ExprToSend, EXPR_ANY, result,  ExprToRecieve, BUFSIZE)) 
		   {
       			if (InstantExpr((const char *)ExprToSend,EXPR_ANY,result,ExprToRecieve,BUFSIZE)) 	
			   {
         		  //tr      printf("TA Set Spec:  %s\n\n",ExprToSend);
       			   }
   		   } 
		else {}
		
              }
   	      if ( Serial_type == 33 && Status == 1 ) {
	      
		sprintf(ExprToSend, "'8' -> Lot_SID2" );
   		if (InstantExpr(ExprToSend, EXPR_ANY, result,  ExprToRecieve, BUFSIZE)) 
		   {
       			if (InstantExpr((const char *)ExprToSend,EXPR_ANY,result,ExprToRecieve,BUFSIZE)) 	
			   {
         		 //tr       printf("TA Set Spec:  %s\n\n",ExprToSend);
       			   }
   		   } 
		else {}
		
	         for (int ii=0;ii<MAXWORDS;ii++) 
		     {
		          sprintf(ExprToSend, "'88' -> Wafer_SID" );
   		          if (InstantExpr(ExprToSend, EXPR_ANY, result,  ExprToRecieve, BUFSIZE)) 
			     {
       			          if (InstantExpr((const char *)ExprToSend,EXPR_ANY,result,ExprToRecieve,BUFSIZE)) 	
				     {
         		     //tr             printf("TA Set Spec:  %s\n\n",ExprToSend);
       				     }
   			     } 
			  else {}
		     }
		 for (int jj=0;jj<MAXWORDS;jj++) 
		     {
		          sprintf(ExprToSend, "'88' -> Col_SID" );
   		          if (InstantExpr(ExprToSend, EXPR_ANY, result,  ExprToRecieve, BUFSIZE)) 
			     {
       			          if (InstantExpr((const char *)ExprToSend,EXPR_ANY,result,ExprToRecieve,BUFSIZE)) 	
				     {
         		           //tr       printf("TA Set Spec:  %s\n\n",ExprToSend);
       			             }
   			     } 
			  else {}
		     }
		 for (int kk=0;kk<MAXWORDS;kk++) 
		     {
		          sprintf(ExprToSend, "'88' -> Row_SID" );
		          if (InstantExpr(ExprToSend, EXPR_ANY, result,  ExprToRecieve, BUFSIZE)) 
			     {
       			          if (InstantExpr((const char *)ExprToSend,EXPR_ANY,result,ExprToRecieve,BUFSIZE)) 	
				     {
         		      //tr            printf("TA Set Spec:  %s\n\n",ExprToSend);
       				     }
   			     } 
			  else {}
		     }
		 for (int ll=0;ll<MAXWORDS;ll++) 
		     {
	                  sprintf(ExprToSend, "'88' -> REPAIR_SID" );
			  if (InstantExpr(ExprToSend, EXPR_ANY, result,  ExprToRecieve, BUFSIZE)) 
			     {
			          if (InstantExpr((const char *)ExprToSend,EXPR_ANY,result,ExprToRecieve,BUFSIZE))        
				     {
		                //tr          printf("TA Set Spec:  %s\n\n",ExprToSend);
				     }
			     } 
		          else {}
		     }
		 for (int mm=0;mm<MAXWORDS;mm++) 
		     {
	                  sprintf(ExprToSend, "'88' -> FAB_PROC_SID" );
			  if (InstantExpr(ExprToSend, EXPR_ANY, result,  ExprToRecieve, BUFSIZE)) 
			     {
			          if (InstantExpr((const char *)ExprToSend,EXPR_ANY,result,ExprToRecieve,BUFSIZE))        
				     {
		              //tr            printf("TA Set Spec:  %s\n\n",ExprToSend);
				     }
			     } 
		          else {}
		     }
			  
	      }       
   	      if ( Serial_type == 34 && Status == 1 ) {
  		
              }	  

	}
	
	void Clear() {
	  for (int ii=0;ii<MAXWORDS;ii++) Word[ii]=0;
	}
	void Swizzle() {
	   int32 other[MAXWORDS];
           other[0] = Word[1];
           other[1] = Word[0];
           int32 tmp = ((other[1] >> 2) & 0x3fffffff);
	   other[1] = tmp;
	   for (int ii=0;ii<MAXWORDS;ii++)
             Word[ii]=other[ii];
	}
	void Flip() {
	   int32 other[MAXWORDS];
       
	   for (int ii=0;ii<MAXWORDS;ii++) {
	   other[MAXWORDS-ii-1]=0;
	     for (int jj=0;jj<32;jj++) 
		other[MAXWORDS-ii-1] |= (((Word[ii] >> jj) & 0x00000001) << (31-jj));
	   }
	   for (int ii=0;ii<MAXWORDS;ii++)
             Word[ii]=other[ii];
	}
};
     
extern evS_RedundancyContainer RedundancyInfo;
//------------------------------------------------------------------------------


boolean RunPat(EfuseThreads Pattern_index, boolean Override_fails, int32 Ignore_fail_count) {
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



	
void split4vecs(int32 *vec, int32 &tmpint) {
	for (int ii = 0; ii < 4; ii++){
		vec[ii] = (tmpint >> ((3-ii)*8)) & 0x000000ff;
	        }
}

void join4vecs(int32 *vec, int32 &tmpint) {
 tmpint = 0;
		 for (int ii = 0; ii < 4; ii++) {
                          //  printf("\n before vec[%d] >>> %d 11111 \n ", ii, vec[ii]);
                          tmpint |= (vec[ii] &0x000000ff) << ((3-ii)*8);
                          //  printf("\n vec[%d] = %d , tmpint = %d ((3-ii)*8) = %d \n ", ii, vec[ii], tmpint, ((3-ii)*8) );
                    }
}
// void join4vecs(int32 *vec, int32 &tmpint) {
// 	tmpint = 0;
// 		for (int ii = 0; ii < 4; ii++) tmpint |= (vec[ii] &0x0000000f) << ((3-ii)*8);
// }
void split8vecs(int32 *vec, int32 &tmpint) {
	 for (int ii = 0; ii < 8; ii++) {
             vec[ii] = (tmpint >> (ii*4)) & 0x0000000f;
             if (DEBUG) printf("\n SPLIT 8 vec[%d] = %d , tmpint = %d  \n ", ii, vec[ii], tmpint);
         }
}
void join8vecs(int32 *vec, int32 &tmpint) {
	tmpint = 0;
	for (int ii = 0; ii < 8; ii++) tmpint |= (vec[ii] &0x0000000f) << (ii*4);
}

void join2vecs(int32 *vec, int32 &tmpint) {
	tmpint = 0;
		 for (int ii = 4; ii < 8; ii++){
                           // printf("\n before vec[%d] >>> %d 22222 \n ", ii, vec[ii]);
                       	tmpint |= (vec[ii] &0x0000000f) << ((7-ii)*8);
                          // printf("\n JOIN2VEC vec[%d] >>>  %d , tmpint = %d ((7-ii)*8) = %d \n ", ii, vec[ii], tmpint, ((7-ii)*8) );
                 }
}


int32 Offsetvalue(int Instance, EfuseThreads ThreadToUpdate ){


        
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
	EVm_error("TIEfuseRepair_Niagara::ERROR - Running the Efuse Pattern\n", __FILE__, __LINE__);
	return (tm_rslt)FAIL;
	}
       //Read the Pattern Offset to thread
	int32 MyPatternOffset = tr_read_int(TPA_0, IGSTART, ~Instance, error_flag);

	if (error_flag != NULL) {
	EVm_error("TIEfuseRepair_Niagara::ERROR - Reading Pattern Offset", __FILE__, __LINE__);
	return (tm_rslt)FAIL;
	}

#endif

	return(MyPatternOffset);
}



void UpdateWriteImage(FuseImage &Image_golden, FuseImage &Image_read, FuseImage &Image_write) {
int result[32],gold[32],read[32];

	 FuseImage NewImage_to_write; //new Image cleared as declared
	 // Image_golden.Print();
	 // Image_write.Print();
         // NewImage_to_write.Print();
         for (int32 imgword = 0; imgword < MAXWORDS; imgword++){
		       for (int ii= 0; ii < 32; ii++){
		           result[ii] = ((Image_golden.Word[imgword]>> (31-ii) & 0x00000001) && !(Image_read.Word[imgword] >> (31-ii) & 0x00000001)? 1:0);
		       NewImage_to_write.Word[imgword] |= (result[ii] & 0x00000001) <<(31- ii);
                       }
      Image_write.Word[imgword] = NewImage_to_write.Word[imgword]; // update the new words to write to efuse
         }
}
void CompareImages(FuseImage &Image_golden, FuseImage &Image, int32 &result, int32 Start_val, int32 End_val) {
int32 cmp_result[MAXWORDS];
result = 0;

// MJF this doesn't make any sense at all... if you pass in 0, 29, you get the wrong thing (bit 28 is a 0 when you want it to be a 1)
// MJF                                       if you pass in 5, 10, it's even worse

//int32 mask = (int32)((pow((float)2,(float)(End_val-Start_val))-1));

/// MJF HACK!!! I hate this code!!!!  But it will work

   int32 mask = (int32)((pow((float)2,(float)(End_val-Start_val+1))-1));

     for (int32 imgword = 0  ; imgword < MAXWORDS  ; imgword++) {
         if (((Image_golden.Word[imgword]&mask) ^ (Image.Word[imgword]&mask)) == 0){ 
		 cmp_result[imgword] = 0;
	 }
         else {
		 cmp_result[imgword] = 1; 
	      }
      }
      for (int32 imgword = 0; imgword < MAXWORDS; imgword++) result |= (cmp_result[imgword] &0x00000001) << (imgword);
}

boolean UpdateVectors(FuseImage &Image, int32 Instance, int32 ThreadToUpdate, int ReferenceVector, int FirstLabel, int32 PatternOffset, EV_Pgid row_pins, int32 selected_vec, int32 Wordcnt ) {
  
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
 

void SerialRoutine(int32 id_abc, FuseImage &SerialImage, int32 delvdd){

char buffer[BUFSIZE];
char WaferID[BUFSIZE];
int32 bitpos =0;
int32 tmp;
int xcoord;
int ycoord;
static char *Fabcode, *LotNum, *Wafer, *Chksum;
int fablot,wafer,x,y,FabProcess,fabcode;

// printf("\n Enter SerialRoutine delvdd is %d and id_abc is %d\n", delvdd, id_abc); //PK debug
/*
 if (EV_CURTP->GetWaferId()) strcpy(WaferID, EV_CURTP->GetWaferId());
// printf("\n the value of Getwafer ID == : %s \n", WaferID);
	 strstr(WaferID, "-");
//	 strcpy(WaferID,"D-2267641-05-F0");
         strcpy(buffer, WaferID);
	 Fabcode = strtok(buffer,"-"); //Get pointers 
	 LotNum = strtok(NULL,"-");
	 Wafer = strtok(NULL,"-");
	 Chksum = strtok(NULL,"-");
//         fabcode = atoi(Fabcode);
         fabcode = 0;
         fablot = atoi(LotNum);
	 wafer = atoi(Wafer);
//	 FabProcess =atoi(Chksum);
	 FabProcess = 0;
*/
	 int32 repair=1;
	 int32 Validbit=1;
/*
   xcoord = EV_CURTP->GetWaferXCoord();
   ycoord = EV_CURTP->GetWaferYCoord();

	if (DEBUG) {
		 printf("\n Fabcode = %d\n LotNum = %d\n Wafer = %d\n Bin= %d\n Repair= %d\n Wafer Row= %d\n Wafer Col = %d\n Wafer Row After= %d\n Wafer Col After= %d\n",fabcode,fablot,wafer,FabProcess,repair,xcoord,ycoord,xcoord,ycoord ); 
	 }
// PK debug
*/
        if (id_abc ==32){
      	    for (int bit=0  ; bit < 22; bit++) {
         	tmp = (fablot >> bit) & 0x00000001;
         	if (tmp) SerialImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32); 
         		bitpos++;
	    }	// for bit 0-21
	 }	// for serial_id A 
			
	if (id_abc ==33) {
      	    for (int bit=0  ; bit < 2; bit++) {
	        tmp = ((fablot & 0x0C00000) >> (bit+22)) & 0x00000001;
		if (tmp) SerialImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
			bitpos++;
	    }	// for bit 0-1 
	    bitpos =2;
      	    for (int bit=0  ; bit < 5; bit++) {
	        tmp = (wafer >> bit) & 0x00000001;
		if (tmp) SerialImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
			bitpos++;
	    }	// for bit 2-6 
	    bitpos =7;
      	    for (int bit=0  ; bit < 6; bit++) {
		tmp = (xcoord >> bit) & 0x00000001;
		if (tmp) SerialImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
		         bitpos++;
	    }	// for bit 7-12 
	    bitpos =13;
      	    for (int bit=0  ; bit < 6; bit++) {
		tmp = (ycoord >> bit) & 0x00000001;
		if (tmp) SerialImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
			bitpos++;
	    }	// for bit 13-18 
	    bitpos =19;
      	    for (int bit=0  ; bit < 1; bit++) {
		tmp = (repair >> bit) & 0x00000001;
		if (tmp) SerialImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
			bitpos++;
	    }	// for bit 19
	    bitpos =20;
      	    for (int bit=0  ; bit < 2; bit++) {
		tmp = (FabProcess >> bit) & 0x00000001;
		if (tmp) SerialImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
			bitpos++;
            }	// for bit 20-21
	}  // for serial_id B 
		
	if (id_abc ==34) {
            printf("\n inside id_abc34 \n");
      	    for (int bit=0  ; bit < 22; bit++) {
	        tmp = (delvdd >> bit) & 0x00000001;
		if (tmp) SerialImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
			bitpos++;
	    }	// for bit 0-21 
       }  // for serial_id C used for Delta Vdd
	

        bitpos=22;
      	for (int bit=0 ; bit < 6; bit ++){
            tmp = (id_abc >> bit) & 0x00000001;
         	if (tmp) SerialImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32); 
         	bitpos++;
	}  // for block id A , B , C loop

} // SerialRoutine

void CoreAvailRoutine(int32 id_abc, FuseImage &SerialImage, int32 coreavail){

FuseImage ImageToWrite[64];                               // ImageToWrite = Created from each Solution
int32 soln=0;                                             // Declared for each solution from Redundancy


char buffer[BUFSIZE];
char WaferID[BUFSIZE];
int32 bitpos =0;
int32 tmp;
int xcoord;
int ycoord;
int32 repair=1;
//int32 coreavail=1;
int32 specvalue=1;

static char *Fabcode, *LotNum, *Wafer, *Chksum;
int fablot,wafer,x,y,FabProcess,fabcode;


        printf ("CoreAvail routine coreavail: %d \n", coreavail);

        if (id_abc ==24){
      	    for (int bit=0  ; bit < 22; bit++) {
         	tmp = (coreavail >> bit) & 0x00000001;
         	if (tmp) SerialImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32); 
         		bitpos++;
	    }	// for bit 0-21
	 }	// for coreavail   

        bitpos=22;
      	for (int bit=0 ; bit < 6; bit ++){
            tmp = (id_abc >> bit) & 0x00000001;
         	if (tmp) SerialImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32); 
         	bitpos++;
	}  // for block id A , B , C loop


        printf("Coreavail soln ");
        ImageToWrite[soln].Print();
        printf("  \n");

} // CoreAvailRoutine


void SparcDcacheRoutine(int32 DcacheCoreID, int32 DcacheSoln, EV_RedunSolType DcacheType, int32 DcacheSolnvalue, int32 NumberCols, int32 NumberRows, FuseImage &DcacheImage, int32 MirrorType, boolean DcacheDEB){

		int32 bitpos = 0 ;
		int32 tmp ;

		int32 Row_Init = 0;
		int32 Row_Value = 0;
		int32 Row_EvenOdd = 0;
		int32 RID0 = 0;
		int32 RID1 = 0;
		int32 RID2 = 0;
		int32 RID210 = 0;
		int32 Row_Repair = 0;
		int32 Col_Init = 0;
		int32 Col_Value = 0;
		int32 Col_EvenOdd = 0;
		int32 Col_Repair = 0;
		int32 EN0= 1;
		int32 EN1 = 1;
		int32 BlockID = 0;
		
		//###########################################################
		//                       Sparc Core
		//###########################################################
		BlockID = DcacheCoreID ;
 switch ( DcacheType ) {
        case EVM_RowSoln:


		//###########################################################
		//                       Enable Bits
		//###########################################################
		EN0 = 1 ;
		EN1 = 1 ;
		RID1 = 0 ; // Row Repair


		//###########################################################
		//                          Row Value
		//###########################################################
		if ( MirrorType == 1 ){
		Row_Init = ( DcacheSolnvalue % 128 ) ;
		if ( DcacheSolnvalue < 128 ) { Row_Value = 127 - Row_Init ; RID2 = 4 ; }
		else{ Row_Value = Row_Init ; RID2 = 0 ; }
		} // Mirror 1
		
		if ( MirrorType == 2 ){
		Row_Init = ( DcacheSolnvalue % 128 ) ;
		if ( DcacheSolnvalue < 128 ) { Row_Value = 127 - Row_Init ; RID2 = 0 ; }
		else{ Row_Value = Row_Init ; RID2 = 4 ; }
		} // Mirror 2
		
		if ( MirrorType == 3 ){
		Row_Init = ( DcacheSolnvalue % 128 ) ;
		if ( DcacheSolnvalue < 128 ) { Row_Value = 127 - Row_Init ; RID2 = 4 ; }
		else{ Row_Value = Row_Init ; RID2 = 0 ; }
		} // Mirror 3
		
		if ( MirrorType == 4 ){
		Row_Init = ( DcacheSolnvalue % 128 ) ;
		if ( DcacheSolnvalue < 128 ) { Row_Value = 127 - Row_Init ; RID2 = 0 ; }
		else{ Row_Value = Row_Init ; RID2 = 4 ; }
		} // Mirror 4

		//###########################################################
		//                          Row Even/Odd
		//###########################################################
		Row_EvenOdd =  Row_Value % 2 ;
		RID0 = Row_EvenOdd ;
 
		//###########################################################
		//                          Row Repair
		//###########################################################
		Row_Repair = floor( double(Row_Value / 2 )) ;

		RID210 = RID2 + RID1 +RID0 ;


             if (DcacheDEB) {
                              printf("DEBUG Dcache  : DcacheBlockID   Dcache_RID2:0   Dcache_Row_Address   Dcache_Row_Repair \n ");
                              printf("DEBUG Dcache  :     %d              %d               %d            %d           \n \n",BlockID,RID210,Row_Value,Row_Repair);
                }
      if ( Row_Value > -1) {  //Minus one indicates no data to program,

	      bitpos = 0;
          for (int bit=0  ; bit < 1 ; bit++) {
              tmp = ( EN0>> bit) & 0x00000001;
          if (tmp) DcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
      }
	      bitpos = 1;
          for ( int bit=0  ; bit < 8 ; bit++) {
              tmp = (Row_Repair >> bit) & 0x00000001;
          if (tmp) DcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
      }

	      bitpos = 11;
          for ( int bit=0  ; bit < 1 ; bit++) {
              tmp = ( EN1>> bit) & 0x00000001;
          if (tmp) DcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
      }

              bitpos = 12;
      for (int bit=0 ; bit < 3; bit ++){
         tmp = ( RID210 >> bit) & 0x00000001;
         if (tmp) DcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
        }
              bitpos = 22;
      for (int bit=0 ; bit < 6; bit ++){
         tmp = ( BlockID >> bit) & 0x00000001;
         if (tmp) DcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
        }
      }   // Valid data
     		      break;
		     
        case EVM_ColSoln:

		//###########################################################
		//                       Enable Bits
		//###########################################################
		EN0 = 1 ;
		EN1 = 1 ;
		RID1 = 2 ; // Col Repair

		//###########################################################
		//                          Col Value
		//###########################################################
		
		if ( MirrorType == 1 ){
		Col_Init = ( DcacheSolnvalue % 288  ) ;
		if ( DcacheSolnvalue < 288 ) { Col_Value = 287 - Col_Init ; RID2 = 4 ; }
		else{ Col_Value = 287 - Col_Init  ; RID2 = 0 ; }
		} // Mirror 1

		if ( MirrorType == 2 ){
		Col_Init = ( DcacheSolnvalue % 288  ) ;
		if ( DcacheSolnvalue < 288 ) { Col_Value = 287 - Col_Init ; RID2 = 0 ; }
		else{ Col_Value = 287 - Col_Init  ; RID2 = 4 ; }
		} // Mirror 2

		if ( MirrorType == 3 ){
		Col_Init = ( DcacheSolnvalue % 287  ) ;
		if ( DcacheSolnvalue < 288 ) { Col_Value = Col_Init ; RID2 = 4 ; }
		else{ Col_Value = Col_Init  ; RID2 = 0 ; }
		} // Mirror 1

		if ( MirrorType == 4 ){
		Col_Init = ( DcacheSolnvalue % 288  ) ;
		if ( DcacheSolnvalue < 288 ) { Col_Value =Col_Init ; RID2 = 0 ; }
		else{ Col_Value =Col_Init  ; RID2 = 4 ; }
		} // Mirror 2

		//###########################################################
		//                          Col Even/Odd
		//###########################################################
		Col_EvenOdd =  Col_Value % 2 ;
		RID0 = Col_EvenOdd ;
		//###########################################################
		//                          Col Repair
		//###########################################################

		Col_Repair = floor( double(Col_Value / 2 )) ;

		RID210 = RID2 + RID1 +RID0 ;
		
             if (DcacheDEB) {
                              printf("DEBUG Dcache  : DcacheBlockID   Dcache_RID2:0   Dcache_Col_Address   Dcache_Col_Repair \n ");
                              printf("DEBUG Dcache  :     %d              %d               %d            %d           \n \n",BlockID,RID210,Col_Value,Col_Repair);
                }
      if ( Col_Value > -1) {  //Minus one indicates no data to program,

	      bitpos = 0;
          for (int bit=0  ; bit < 1 ; bit++) {
              tmp = ( EN0>> bit) & 0x00000001;
          if (tmp) DcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
      }
	      bitpos = 1;
          for ( int bit=0  ; bit < 8 ; bit++) {
              tmp = (Col_Repair >> bit) & 0x00000001;
          if (tmp) DcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
      }

	      bitpos = 11;
          for ( int bit=0  ; bit < 1 ; bit++) {
              tmp = ( EN1>> bit) & 0x00000001;
          if (tmp) DcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
      }

              bitpos = 12;
      for (int bit=0 ; bit < 3; bit ++){
         tmp = ( RID210 >> bit) & 0x00000001;
         if (tmp) DcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
        }
              bitpos = 22;
      for (int bit=0 ; bit < 6; bit ++){
         tmp = ( BlockID >> bit) & 0x00000001;
         if (tmp) DcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
        }
      }   // Valid data
     		      break;
	      
    			}// End of Switch
}   // DcacheSol Image Create

void SparcIcacheRoutine(int32 IcacheCoreID, int32 IcacheSoln, EV_RedunSolType IcacheType, int32 IcacheSolnvalue, int32 NumberCols, int32 NumberRows, FuseImage &IcacheImage, int32 MirrorType, boolean IcacheDEB){

		int32 bitpos = 0 ;
		int32 tmp ;
		int32 Row_Init = 0;
		int32 Row_Value = 0;
		int32 Row_EvenOdd = 0;
		int32 RID0 = 0;
		int32 RID1 = 0;
		int32 RID10 = 0;
		int32 RID32 = 0;
		int32 Row_Repair = 0;
		int32 Col_Init = 0;
		int32 Col_Value = 0;
		int32 Col_EvenOdd = 0;
		int32 Col_Repair = 0;
		int32 EN0= 1;
		int32 EN1 = 1;
		int32 BlockID = 0;
		int32 Way_Init = 0;
		
		//###########################################################
		//                       Sparc Core
		//###########################################################
		BlockID = IcacheCoreID ;
 switch ( IcacheType ) {
        case EVM_RowSoln:


		//###########################################################
		//                       Enable Bits
		//###########################################################
		EN0 = 1 ;
		EN1 = 1 ;
		RID1 = 0 ; // Row Repair

		//###########################################################
		//                          Row Value
		//###########################################################
		if ( MirrorType == 1 ){
		Row_Init = ( IcacheSolnvalue % 128 ) ;
		Row_Value = 127 - Row_Init ; 
		Way_Init = floor ( double(IcacheSolnvalue / 128 )) ;
		if ( Way_Init == 0 ) {  RID32 = 0 ;  }
		if ( Way_Init == 1 ) {  RID32 = 1 ;  }
		if ( Way_Init == 2 ) {  RID32 = 2 ;  }
		if ( Way_Init == 3 ) {  RID32 = 3 ;  }
		} // Mirror 1
		
		if ( MirrorType == 2 ){
		Row_Init = ( IcacheSolnvalue % 128 ) ;
		Row_Value = Row_Init ;  
		Way_Init = floor ( double(IcacheSolnvalue / 128 )) ;
		if ( Way_Init == 0 ) {  RID32 = 3 ;  }
		if ( Way_Init == 1 ) {  RID32 = 2 ;  }
		if ( Way_Init == 2 ) {  RID32 = 1 ;  }
		if ( Way_Init == 3 ) {  RID32 = 0 ;  }
		} // Mirror 2
		
		if ( MirrorType == 3 ){
		Row_Init = ( IcacheSolnvalue % 128 ) ;
		Row_Value = 127 - Row_Init ; 
		Way_Init = floor ( double(IcacheSolnvalue / 128 )) ;
		if ( Way_Init == 0 ) {  RID32 = 0 ;  }
		if ( Way_Init == 1 ) {  RID32 = 1 ;  }
		if ( Way_Init == 2 ) {  RID32 = 2 ;  }
		if ( Way_Init == 3 ) {  RID32 = 3 ;  }
		} // Mirror 3
		
		if ( MirrorType == 4 ){
		Row_Init = ( IcacheSolnvalue % 128 ) ;
		Row_Value = Row_Init ;  
		Way_Init = floor ( double(IcacheSolnvalue / 128 )) ;
		if ( Way_Init == 0 ) {  RID32 = 3 ;  }
		if ( Way_Init == 1 ) {  RID32 = 2 ;  }
		if ( Way_Init == 2 ) {  RID32 = 1 ;  }
		if ( Way_Init == 3 ) {  RID32 = 0 ;  }
		} // Mirror 4
		
		
		//###########################################################
		//                          Row Even/Odd
		//###########################################################
		Row_EvenOdd =  Row_Value % 2 ;
		RID0 = Row_EvenOdd ;
 
		//###########################################################
		//                          Row Repair
		//###########################################################
		if ( Row_EvenOdd == 0 ){ Row_Repair = floor( double(Row_Value / 2 )) ; }
		if ( Row_EvenOdd == 1 ){ Row_Repair = floor( double(( Row_Value - 1 ) / 2 )) ; }
		
		RID10 = RID1 + RID0 ;

             if (IcacheDEB) {
                              printf("DEBUG Icache  : IcacheBlockID   Icache_RID3:2 Icache_RID1:0   Icache_Row_Address   Icache_Row_Repair \n ");
                              printf("DEBUG Icache  :     %d              %d               %d            %d            %d           \n \n",BlockID,RID32,RID10,Row_Value,Row_Repair);
                }
      if ( Row_Value > -1) {  //Minus one indicates no data to program,

	      bitpos = 0;
          for (int bit=0  ; bit < 1 ; bit++) {
              tmp = ( EN0>> bit) & 0x00000001;
          if (tmp) IcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
      }
	      bitpos = 1;
          for ( int bit=0  ; bit < 8 ; bit++) {
              tmp = (Row_Repair >> bit) & 0x00000001;
          if (tmp) IcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
      }

	      bitpos = 11;
          for ( int bit=0  ; bit < 1 ; bit++) {
              tmp = ( EN1>> bit) & 0x00000001;
          if (tmp) IcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
      }

              bitpos = 12;
      for (int bit=0 ; bit < 2; bit ++){
         tmp = ( RID10 >> bit) & 0x00000001;
         if (tmp) IcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
        }
              bitpos = 14;
      for (int bit=0 ; bit < 2; bit ++){
         tmp = ( RID32 >> bit) & 0x00000001;
         if (tmp) IcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
        }
	
              bitpos = 22;
      for (int bit=0 ; bit < 6; bit ++){
         tmp = ( BlockID >> bit) & 0x00000001;
         if (tmp) IcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
        }
      }   // Valid data
     		      break;
		     
        case EVM_ColSoln:

		//###########################################################
		//                       Enable Bits
		//###########################################################
		EN0 = 1 ;
		EN1 = 1 ;
		RID1 = 2 ; // Col Repair

		//###########################################################
		//                          Col Value
		//###########################################################
		
		if ( MirrorType == 1 ){
		Col_Init = ( IcacheSolnvalue % 272 ) ;
		Col_Value = Col_Init ;  
		Way_Init = floor ( double(IcacheSolnvalue / 272 )) ;
		if ( Way_Init == 0 ) {  RID32 = 0 ;  }
		if ( Way_Init == 1 ) {  RID32 = 1 ;  }
		if ( Way_Init == 2 ) {  RID32 = 2 ;  }
		if ( Way_Init == 3 ) {  RID32 = 3 ;  }
		} // Mirror 1
		
		if ( MirrorType == 2 ){
		Col_Init = ( IcacheSolnvalue % 272 ) ;
		Col_Value = Col_Init ;  
		Way_Init = floor ( double(IcacheSolnvalue / 272 )) ;
		if ( Way_Init == 0 ) {  RID32 = 3 ;  }
		if ( Way_Init == 1 ) {  RID32 = 2 ;  }
		if ( Way_Init == 2 ) {  RID32 = 1 ;  }
		if ( Way_Init == 3 ) {  RID32 = 0 ;  }
		} // Mirror 2
		
		if ( MirrorType == 3 ){
		Col_Init = ( IcacheSolnvalue % 272 ) ;
		Col_Value = 271 - Col_Init ; 
		Way_Init = floor ( double(IcacheSolnvalue / 272 )) ;
		if ( Way_Init == 0 ) {  RID32 = 0 ;  }
		if ( Way_Init == 1 ) {  RID32 = 1 ;  }
		if ( Way_Init == 2 ) {  RID32 = 2 ;  }
		if ( Way_Init == 3 ) {  RID32 = 3 ;  }
		} // Mirror 3
		
		if ( MirrorType == 4 ){
		Col_Init = ( IcacheSolnvalue % 272 ) ;
		Col_Value = 271 - Col_Init ; 
		Way_Init = floor ( double(IcacheSolnvalue / 272 )) ;
		if ( Way_Init == 0 ) {  RID32 = 3 ;  }
		if ( Way_Init == 1 ) {  RID32 = 2 ;  }
		if ( Way_Init == 2 ) {  RID32 = 1 ;  }
		if ( Way_Init == 3 ) {  RID32 = 0 ;  }
		} // Mirror 4
		

		//###########################################################
		//                          Col Even/Odd
		//###########################################################
		Col_EvenOdd =  Col_Value % 2 ;
		RID0 = Col_EvenOdd ;
 
		//###########################################################
		//                          Col Repair
		//###########################################################
		if ( Col_EvenOdd == 0 ){ Col_Repair = floor( double(Col_Value / 2 )) ; }
		if ( Col_EvenOdd == 1 ){ Col_Repair = floor( double(( Col_Value - 1 ) / 2 )) ; }
		
		RID10 = RID1 + RID0 ;
		
             if (IcacheDEB) {
                              printf("DEBUG Icache  : IcacheBlockID   Icache_RID3:2 Icache_RID1:0   Icache_Col_Address   Icache_Col_Repair \n ");
                              printf("DEBUG Icache  :     %d              %d               %d            %d            %d           \n \n",BlockID,RID32,RID10,Col_Value,Col_Repair);
                }
      if ( Col_Value > -1) {  //Minus one indicates no data to program,

	      bitpos = 0;
          for (int bit=0  ; bit < 1 ; bit++) {
              tmp = ( EN0>> bit) & 0x00000001;
          if (tmp) IcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
      }
	      bitpos = 1;
          for ( int bit=0  ; bit < 8 ; bit++) {
              tmp = (Col_Repair >> bit) & 0x00000001;
          if (tmp) IcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
      }

	      bitpos = 11;
          for ( int bit=0  ; bit < 1 ; bit++) {
              tmp = ( EN1>> bit) & 0x00000001;
          if (tmp) IcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
      }

              bitpos = 12;
      for (int bit=0 ; bit < 2; bit ++){
         tmp = ( RID10 >> bit) & 0x00000001;
         if (tmp) IcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
        }
              bitpos = 14;
      for (int bit=0 ; bit < 2; bit ++){
         tmp = ( RID32 >> bit) & 0x00000001;
         if (tmp) IcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
        }
	
              bitpos = 22;
      for (int bit=0 ; bit < 6; bit ++){
         tmp = ( BlockID >> bit) & 0x00000001;
         if (tmp) IcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
        }
      }   // Valid data
     		      break;
	      
    			}// End of Switch


}

void L2DataRoutine(int32 L2DataCoreID, int32 L2DataSoln, EV_RedunSolType L2DataSolnType, int32 L2DataSolnvalue, int32 NumberCols, int32 NumberRows, FuseImage &L2DataImage, int32 MirrorType, boolean L2DataDEB){


		int32 bitpos = 0 ;
		int32 tmp ;
		int32 SubBank = 0;
		int32 Row_Init = 0;
		int32 Row_Value = 0;
		int32 Row_EvenOdd = 0;
		int32 Row_TopBot = 0;
		int32 Col_Value = 0;
		int32 Col_Final = 0;
		int32 Col_EvenOdd = 0;
		
		int32 EN0= 1;
		int32 EN1 = 1;
		int32 BlockID = 0;
		int32 Way_Init = 0;
		int32 Way_Final = 0;
		int32 Scdata3 = 4;
		int32 Scdata2 = 3;
		int32 Scdata1 = 2;
		int32 Scdata0 = 1;
		//###########################################################
		int32 RID20 = 0;
		int32 RID20_Init = 0;
		int32 RID53 = 0;
		int32 RID53_Init = 0;
		int32 RID76 = 0;
		int32 RID76_Init = 0;
		int32 Row_Repair = 0;
		int32 Col_Repair = 0;
		int32 Column_Soln = 0;
		int32 SB_TopBot = 0;
		int32 Col_Init = 0;
		//###########################################################

		//###########################################################
		//                       SCDATA NO#
		//###########################################################
		BlockID = L2DataCoreID ;

 switch ( L2DataSolnType ) {
        case EVM_RowSoln:


		//###########################################################
		//                     Enable Bits
		//###########################################################
		EN0 = 1 ;
		EN1 = 1 ;
		//######################################################################################################################
		//                                                      SCDATA 2/3 
		//######################################################################################################################
		if ( ( MirrorType == Scdata3 ) || ( MirrorType == Scdata2 ) ){
		
		if ( L2DataSolnvalue  < 6144 ) { 
		Row_Init = ( L2DataSolnvalue % 1024 ) ;
		//###########################################################
		//                      SubBank Value
		//###########################################################
		if  ( MirrorType == Scdata3 ) {
		  if ( Row_Init < 512 ) {  SubBank = 3 ; }
		  else {  SubBank = 1 ; }
		  }
		if  ( MirrorType == Scdata2 ) {
		  if ( Row_Init < 512 ) {  SubBank = 2 ; }
		  else {  SubBank = 0 ; }
		   }
		  }
		if ( L2DataSolnvalue  > 6143 ) { 
		
		Row_Init = ( L2DataSolnvalue % 6144 ) ;
		Row_Init = ( Row_Init % 1024 ) ;
		//###########################################################
		//                      SubBank Value
		//###########################################################
		if  ( MirrorType == Scdata3 ) {
		  if ( Row_Init < 512 ) {  SubBank = 2 ; }
		  else {  SubBank = 0 ; }
		  }
		if  ( MirrorType == Scdata2 ) {
		  if ( Row_Init < 512 ) {  SubBank = 3 ; }
		  else {  SubBank = 1 ; }
		   }
		  }
		} // Scdata3 & Scdata2
		
		//######################################################################################################################
		//                                                      SCDATA 0/1 
		//######################################################################################################################
		if ( ( MirrorType == Scdata0 ) || ( MirrorType == Scdata1 ) ){
		
		if ( L2DataSolnvalue  < 6144 ) { 
		Row_Init = ( L2DataSolnvalue % 1024 ) ;
		//###########################################################
		//                      SubBank Value
		//###########################################################
		if  ( MirrorType == Scdata1 ) {
		  if ( Row_Init < 512 ) {  SubBank = 1 ; }
		  else {  SubBank = 3 ; }
		  }
		if  ( MirrorType == Scdata0 ) {
		  if ( Row_Init < 512 ) {  SubBank = 0 ; }
		  else {  SubBank = 2 ; }
		   }
		  }
		if ( L2DataSolnvalue  > 6143 ) { 
		
		Row_Init = ( L2DataSolnvalue % 6144 ) ;
		Row_Init = ( Row_Init % 1024 ) ;
		//###########################################################
		//                      SubBank Value
		//###########################################################
		if  ( MirrorType == Scdata1 ) {
		  if ( Row_Init < 512 ) {  SubBank = 0 ; }
		  else {  SubBank = 2 ; }
		  }
		if  ( MirrorType == Scdata0 ) {
		  if ( Row_Init < 512 ) {  SubBank = 1 ; }
		  else {  SubBank = 3 ; }
		   }
		  }
		} // Scdata0 & Scdata1
		
		//###########################################################
		//                      RID 7,6 Value
		//###########################################################
		RID76 = SubBank ;
		//###########################################################
		//                      RID 5,4,3  Value
		//###########################################################
		if ( L2DataSolnvalue  < 6144 ) { 
		RID53_Init = floor( double(L2DataSolnvalue/1024 )) ;
		RID53 = RID53_Init ;
		Row_Init = ( L2DataSolnvalue%512 ) ;
		  if ( Row_Init < 256 ) {  Way_Init = RID53_Init * 2 ; Row_TopBot = 1 ; }
		  else {  Way_Init = ( RID53_Init * 2 ) + 1 ; Row_TopBot = 0 ; }
		  }
		if ( L2DataSolnvalue  > 6143 ) { 
		RID53_Init = ( L2DataSolnvalue % 6144 ) ;
		RID53_Init = floor( double(RID53_Init/1024 )) ;
		
		RID53 = 5 - RID53_Init ;
		Row_Init = ( L2DataSolnvalue%512 ) ;
		  if ( Row_Init < 256 ) {  Way_Init = ( RID53 * 2 ) + 1 ; Row_TopBot = 0 ; }
		  else {  Way_Init = RID53 * 2 ; Row_TopBot = 1 ; }
		  
		  }
		  
		//###########################################################
		//                      Row Value
		//###########################################################
		if ( L2DataSolnvalue  < 6144 ) { 
		  if( Row_TopBot == 1 ) {   Row_Value = 255 - (  Row_Init%256 ) ;   }
		  if( Row_TopBot == 0 ) {   Row_Value =  (  Row_Init%256 ) ;   }
		  }
		if ( L2DataSolnvalue  > 6143 ) {
		  if( Row_TopBot == 0 ) {   Row_Value = 255 - (  Row_Init%256 ) ;   }
		  if( Row_TopBot == 1 ) {   Row_Value =  (  Row_Init%256 ) ;   }
		  }
		  
		//###########################################################
		//                      Row Repair
		//###########################################################
		  Row_Repair = floor( double(Row_Value/2 )) ;
		  Row_EvenOdd = Row_Value%2 ;
		//###########################################################
		//                      RID 2,1,0  Value
		//###########################################################
		  if( Row_TopBot == 1 ) { 
		    if( Row_EvenOdd == 0 ) { RID20 = 1 ; }
		    if( Row_EvenOdd == 1 ) { RID20 = 4 ; }
		    }
		  if( Row_TopBot == 0 ) { 
		    if( Row_EvenOdd == 0 ) { RID20 = 3 ; }
		    if( Row_EvenOdd == 1 ) { RID20 = 5 ; }
		    }
		
		//########################################################################################################
		
		

             if (L2DataDEB) {
                              printf("DEBUG L2Data  : L2DataBlockID   L2Data_RID7:6 L2Data_RID5:3    L2Data_RID2:0  L2Data_Row_Address   L2Data_Row_Repair \n ");
                              printf("DEBUG L2Data  :     %d              %d               %d            %d            %d            %d            \n \n",BlockID,RID76,RID53,RID20,Row_Value,Row_Repair);
                }
      if ( Row_Value > -1) {  //Minus one indicates no data to program,

	      bitpos = 0;
          for (int bit=0  ; bit < 1 ; bit++) {
              tmp = ( EN0>> bit) & 0x00000001;
          if (tmp) L2DataImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
      }
	      bitpos = 1;
          for ( int bit=0  ; bit < 7 ; bit++) {
              tmp = (Row_Repair >> bit) & 0x00000001;
          if (tmp) L2DataImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
      }

	      bitpos = 8;
          for ( int bit=0  ; bit < 1 ; bit++) {
              tmp = ( EN1>> bit) & 0x00000001;
          if (tmp) L2DataImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
      }

              bitpos = 12;
      for (int bit=0 ; bit < 3; bit ++){
         tmp = ( RID20 >> bit) & 0x00000001;
         if (tmp) L2DataImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
        }
	
              bitpos = 15;
      for (int bit=0 ; bit < 3; bit ++){
         tmp = ( RID53 >> bit) & 0x00000001;
         if (tmp) L2DataImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
        }
	
              bitpos = 18;
      for (int bit=0 ; bit < 2; bit ++){
         tmp = ( RID76 >> bit) & 0x00000001;
         if (tmp) L2DataImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
        }
              bitpos = 22;
      for (int bit=0 ; bit < 6; bit ++){
         tmp = ( BlockID >> bit) & 0x00000001;
         if (tmp) L2DataImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
        }
      }   // Valid data
     		      break;
		     
        case EVM_ColSoln:

		//###########################################################
		//                       Enable Bits
		//###########################################################
		EN0 = 1 ;
		EN1 = 1 ;
		//######################################################################################################################
		//                                                      SCDATA 3 
		//######################################################################################################################
		
		if ( L2DataSolnvalue  < 7488 ) { Column_Soln = L2DataSolnvalue ; SB_TopBot = 1 ;}
		else { Column_Soln = L2DataSolnvalue ; SB_TopBot = 0 ;}
		
		
		Col_Init = ( Column_Soln % 1248 ) ;
		//###########################################################
		//                      SubBank Value
		//###########################################################
		if ( MirrorType == Scdata3 ){
		  if (( Col_Init < 624 ) &&  ( SB_TopBot == 1 )) {  SubBank = 3 ; }
		  if (( Col_Init > 623 ) &&  ( SB_TopBot == 1 )) {  SubBank = 1 ; }
		  if (( Col_Init < 624 ) &&  ( SB_TopBot == 0 )) {  SubBank = 2 ; }
		  if (( Col_Init > 623 ) &&  ( SB_TopBot == 0 )) {  SubBank = 0 ; }
		  } // Scdata3
		if ( MirrorType == Scdata2 ){
		  if (( Col_Init < 624 ) &&  ( SB_TopBot == 1 )) {  SubBank = 2 ; }
		  if (( Col_Init > 623 ) &&  ( SB_TopBot == 1 )) {  SubBank = 0 ; }
		  if (( Col_Init < 624 ) &&  ( SB_TopBot == 0 )) {  SubBank = 3 ; }
		  if (( Col_Init > 623 ) &&  ( SB_TopBot == 0 )) {  SubBank = 1 ; }
		  } // Scdata2
		if ( MirrorType == Scdata1 ){
		  if (( Col_Init < 624 ) &&  ( SB_TopBot == 1 )) {  SubBank = 1 ; }
		  if (( Col_Init > 623 ) &&  ( SB_TopBot == 1 )) {  SubBank = 3 ; }
		  if (( Col_Init < 624 ) &&  ( SB_TopBot == 0 )) {  SubBank = 0 ; }
		  if (( Col_Init > 623 ) &&  ( SB_TopBot == 0 )) {  SubBank = 2 ; }
		  } // Scdata1
		if ( MirrorType == Scdata0 ){
		  if (( Col_Init < 624 ) &&  ( SB_TopBot == 1 )) {  SubBank = 0 ; }
		  if (( Col_Init > 623 ) &&  ( SB_TopBot == 1 )) {  SubBank = 2 ; }
		  if (( Col_Init < 624 ) &&  ( SB_TopBot == 0 )) {  SubBank = 1 ; }
		  if (( Col_Init > 623 ) &&  ( SB_TopBot == 0 )) {  SubBank = 3 ; }
		  } // Scdata0
		  
		//###########################################################
		//                      RID 7,6 Value
		//###########################################################
		RID76 = SubBank ;
		//###########################################################
		//                      RID 5,4,3  Value
		//###########################################################
		
		if ( MirrorType == Scdata3 ){
		  if (  SubBank == 3 ) { RID53 = floor ( double(Column_Soln/1248 )) ; }
		  if (  SubBank == 1 ) { RID53 = floor ( double(Column_Soln/1248 )) ; }
		  if (  SubBank == 2 ) { RID53 = 5 - ( floor ( double(( Column_Soln%7488 )/1248 ))) ; }
		  if (  SubBank == 0 ) { RID53 = 5 - ( floor ( double(( Column_Soln%7488 )/1248 ))) ; }
		  }
		if ( MirrorType == Scdata2 ){
		  if (  SubBank == 3 ) { RID53 = 5 - ( floor ( double(( Column_Soln%7488 )/1248 ))) ; }
		  if (  SubBank == 1 ) { RID53 = 5 - ( floor ( double(( Column_Soln%7488 )/1248 ))) ; }
		  if (  SubBank == 2 ) { RID53 = floor ( double(Column_Soln/1248 )) ; }
		  if (  SubBank == 0 ) { RID53 = floor ( double(Column_Soln/1248 )) ; }
		  }
		if ( MirrorType == Scdata1 ){
		  if (  SubBank == 3 ) { RID53 = floor ( double(Column_Soln/1248 )) ; }
		  if (  SubBank == 1 ) { RID53 = floor ( double(Column_Soln/1248 )) ; }
		  if (  SubBank == 2 ) { RID53 = 5 - ( floor ( double(( Column_Soln%7488 )/1248 ))) ; }
		  if (  SubBank == 0 ) { RID53 = 5 - ( floor ( double(( Column_Soln%7488 )/1248 ))) ; }
		  }
		if ( MirrorType == Scdata0 ){
		  if (  SubBank == 3 ) { RID53 = 5 - ( floor ( double(( Column_Soln%7488 )/1248 ))) ; }
		  if (  SubBank == 1 ) { RID53 = 5 - ( floor ( double(( Column_Soln%7488 )/1248 ))) ; }
		  if (  SubBank == 2 ) { RID53 = floor ( double(Column_Soln/1248 )) ; }
		  if (  SubBank == 0 ) { RID53 = floor ( double(Column_Soln/1248 )) ; }
		  }
		  
		//###########################################################
		//                      Col Value
		//###########################################################
		if ( MirrorType == Scdata3 ){
		   if (  ( Col_Init%624 ) < 312 ){ Col_Value =  311 - ( Col_Init%624 ) ; RID20 = 0; }
		   else { Col_Value =  Col_Init%624 ; RID20 = 2 ; }
		   }
		if ( MirrorType == Scdata2 ){
		   if (  ( Col_Init%624 ) < 312 ){ Col_Value =  311 - ( Col_Init%624 ) ; RID20 = 0; }
		   else { Col_Value =  Col_Init%624 ; RID20 = 2 ; }
		 }
		if ( MirrorType == Scdata1 ){
		   if (  ( Col_Init%624 ) < 312 ){ Col_Value =  311 - ( Col_Init%624 ) ; RID20 = 2; }
		   else { Col_Value =  Col_Init%624 ; RID20 = 0 ; }
		 }
		if ( MirrorType == Scdata0 ){
		   if (  ( Col_Init%624 ) < 312 ){ Col_Value =  311 - ( Col_Init%624 ) ; RID20 = 2; }
		   else { Col_Value =  Col_Init%624 ; RID20 = 0 ; }
		 }
		  
		//###########################################################
		//                      Col Repair
		//###########################################################
		  if ( Col_Value > 311 ) { Col_Value = Col_Value - 312 ; }
		  Col_Repair = ( floor (double(Col_Value/4) - 77 )) ;
		  if ( Col_Repair < 0 ) { Col_Repair = ( -1 * Col_Repair ) ; }
		  
		
		//########################################################################################################		
		
             if (L2DataDEB) {
                              printf("DEBUG L2Data  : L2DataBlockID   L2Data_RID7:6 L2Data_RID5:3    L2Data_RID2:0  L2Data_Col_Address   L2Data_Col_Repair \n ");
                              printf("DEBUG L2Data  :     %d              %d               %d            %d            %d            %d           \n \n",BlockID,RID76,RID53,RID20,Col_Value,Col_Repair);
                }
      if ( Col_Value > -1) {  //Minus one indicates no data to program,

	      bitpos = 0;
          for (int bit=0  ; bit < 1 ; bit++) {
              tmp = ( EN0>> bit) & 0x00000001;
          if (tmp) L2DataImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
      }
	      bitpos = 1;
          for ( int bit=0  ; bit < 7 ; bit++) {
              tmp = (Col_Repair >> bit) & 0x00000001;
          if (tmp) L2DataImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
      }

	      bitpos = 8;
          for ( int bit=0  ; bit < 1 ; bit++) {
              tmp = ( EN1>> bit) & 0x00000001;
          if (tmp) L2DataImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
      }

              bitpos = 12;
      for (int bit=0 ; bit < 3; bit ++){
         tmp = ( RID20 >> bit) & 0x00000001;
         if (tmp) L2DataImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
        }
	
              bitpos = 15;
      for (int bit=0 ; bit < 3; bit ++){
         tmp = ( RID53 >> bit) & 0x00000001;
         if (tmp) L2DataImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
        }
	
              bitpos = 18;
      for (int bit=0 ; bit < 2; bit ++){
         tmp = ( RID76 >> bit) & 0x00000001;
         if (tmp) L2DataImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
        }
              bitpos = 22;
      for (int bit=0 ; bit < 6; bit ++){
         tmp = ( BlockID >> bit) & 0x00000001;
         if (tmp) L2DataImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
        }
      }   // Valid data
     		      break;
	      
    			}// End of Switch

}

void L2TagRoutine(int32 L2TagCoreID, int32 L2TagSoln, EV_RedunSolType L2TagSolnType, int32 L2TagSolnvalue, int32 NumberCols, int32 NumberRows, FuseImage &L2TagImage, int32 MirrorType, boolean L2TagDEB){

		int32 bitpos = 0 ;
		int32 tmp ;
		int32 SubBank = 0;
		int32 Row_Init = 0;
		int32 Row_Value = 0;
		int32 Row_EvenOdd = 0;
		int32 Row_TopBot = 0;
		int32 Col_Value = 0;
		int32 Col_Final = 0;
		int32 Col_EvenOdd = 0;
		
		int32 EN0= 1;
		int32 EN1 = 1;
		int32 BlockID = 0;
		int32 Way_Init = 0;
		int32 Way_Final = 0;
		int32 Sctag3 = 4;
		int32 Sctag2 = 3;
		int32 Sctag1 = 2;
		int32 Sctag0 = 1;
		//###########################################################
		int32 RID10 = 0;
		int32 RID10_Init = 0;
		int32 RID52 = 0;
		int32 RID52_Init = 0;
		int32 RID76 = 0;
		int32 RID76_Init = 0;
		int32 Row_Repair = 0;
		int32 Col_Repair = 0;
		int32 Column_Soln = 0;
		int32 LR_SB = 0;
		int32 Temp_Value = 0;
		int32 SubBank_Init = 0;
		int32 Row_Direction = 0;
		
		int32 RID20 = 0;
		int32 RID53 = 0;
		int32 Col_Init = 0;
		int32 Col_Direction = 0;
		//###########################################################

		//###########################################################
		//                       SCTAG NO#
		//###########################################################
		BlockID = L2TagCoreID ;

 switch ( L2TagSolnType ) {
        case EVM_RowSoln:


		//###########################################################
		//                     Enable Bits
		//###########################################################
		EN0 = 1 ;
		EN1 = 1 ;
		Temp_Value = L2TagSolnvalue % 256 ;
		if ( Temp_Value > 127 ){ LR_SB = 1; }
		else { LR_SB = 0; }
		Temp_Value = floor( double(L2TagSolnvalue/256 )) ;
		//###########################################################
		//                      SubBank Value
		//###########################################################
			//########################
			//        SCTAG 3 
			//########################
		SubBank_Init = Temp_Value + ( LR_SB * 6 ) ;
		SubBank = SubBank_Init ;
			//########################
			//        SCTAG 1 
			//########################
		if ( MirrorType == Sctag1 ){
		    if ( SubBank_Init == 0 )  { SubBank = 6 ; }
		    if ( SubBank_Init == 6 )  { SubBank = 0 ; }
		    if ( SubBank_Init == 1 )  { SubBank = 7 ; }
		    if ( SubBank_Init == 7 )  { SubBank = 1 ; }
		    if ( SubBank_Init == 2 )  { SubBank = 8 ; }
		    if ( SubBank_Init == 8 )  { SubBank = 2 ; }
		    if ( SubBank_Init == 3 )  { SubBank = 9 ; }
		    if ( SubBank_Init == 9 )  { SubBank = 3 ; }
		    if ( SubBank_Init == 4 )  { SubBank = 10 ; }
		    if ( SubBank_Init == 10 ) { SubBank = 4 ; }
		    if ( SubBank_Init == 5 )  { SubBank = 11 ; }
		    if ( SubBank_Init == 11 ) { SubBank = 5 ; }
		}
			//########################
			//        SCTAG 2 
			//########################
		if ( MirrorType == Sctag2 ){
		    if ( SubBank_Init == 0 )  { SubBank = 5 ; }
		    if ( SubBank_Init == 6 )  { SubBank = 11 ; }
		    if ( SubBank_Init == 1 )  { SubBank = 4 ; }
		    if ( SubBank_Init == 7 )  { SubBank = 10 ; }
		    if ( SubBank_Init == 2 )  { SubBank = 3 ; }
		    if ( SubBank_Init == 8 )  { SubBank = 9 ; }
		    if ( SubBank_Init == 3 )  { SubBank = 2 ; }
		    if ( SubBank_Init == 9 )  { SubBank = 8 ; }
		    if ( SubBank_Init == 4 )  { SubBank = 1 ; }
		    if ( SubBank_Init == 10 ) { SubBank = 7 ; }
		    if ( SubBank_Init == 5 )  { SubBank = 0 ; }
		    if ( SubBank_Init == 11 ) { SubBank = 6 ; }
		}
			//########################
			//        SCTAG 0 
			//########################
		if ( MirrorType == Sctag0 ){
		    if ( SubBank_Init == 0 )  { SubBank = 11 ; }
		    if ( SubBank_Init == 6 )  { SubBank = 5 ; }
		    if ( SubBank_Init == 1 )  { SubBank = 10 ; }
		    if ( SubBank_Init == 7 )  { SubBank = 4 ; }
		    if ( SubBank_Init == 2 )  { SubBank = 9 ; }
		    if ( SubBank_Init == 8 )  { SubBank = 3 ; }
		    if ( SubBank_Init == 3 )  { SubBank = 8 ; }
		    if ( SubBank_Init == 9 )  { SubBank = 2 ; }
		    if ( SubBank_Init == 4 )  { SubBank = 7 ; }
		    if ( SubBank_Init == 10 ) { SubBank = 1 ; }
		    if ( SubBank_Init == 5 )  { SubBank = 6 ; }
		    if ( SubBank_Init == 11 ) { SubBank = 0 ; }
		}
		
		RID52 = SubBank ;
		
		//###########################################################
		//                      RID 1,0 Value
		//###########################################################
		Row_Init = ( L2TagSolnvalue%128 ) ;
		Row_Direction = SubBank%2 ;
			//########################
			//        SCTAG 3 
			//########################
		if ( MirrorType == Sctag3 ){
		    if ( Row_Direction == 0 ) {  Row_Value =   127 - Row_Init ; }
		    else {  Row_Value =  Row_Init ; }
		}
			//########################
			//        SCTAG 1 
			//########################
		if ( MirrorType == Sctag1 ){
		    if ( Row_Direction == 0 ) {  Row_Value =   127 - Row_Init ; }
		    else {  Row_Value =  Row_Init ; }
		}
			//########################
			//        SCTAG 2 
			//########################
		if ( MirrorType == Sctag2 ){
		    if ( Row_Direction == 0 ) {  Row_Value =  Row_Init ; }
		    else {  Row_Value =   127 - Row_Init ; }
		}
			//########################
			//        SCTAG 0 
			//########################
		if ( MirrorType == Sctag0 ){
		    if ( Row_Direction == 0 ) {  Row_Value =  Row_Init ; }
		    else {  Row_Value =   127 - Row_Init ; }
		}
		
		  Row_EvenOdd = Row_Value%2 ;
		    if( Row_EvenOdd == 0 ) { RID10 = 0 ; }
		    if( Row_EvenOdd == 1 ) { RID10 = 1 ; }
		
		//###########################################################
		//                      Row Repair
		//###########################################################
		  Row_Repair = floor( double(Row_Value/2 )) ;
		    
		//######################################################################################################################

             if (L2TagDEB) {
                              printf("DEBUG L2Tag  : L2TagBlockID   L2Tag_RID5:2 L2Tag_RID1:0      L2Tag_Row_Address   L2Tag_Row_Repair \n ");
                              printf("DEBUG L2Tag  :     %d              %d               %d                  %d            %d            \n \n",BlockID,RID52,RID10,Row_Value,Row_Repair);
                }
      if ( Row_Value > -1) {  //Minus one indicates no data to program,

	      bitpos = 0;
          for (int bit=0  ; bit < 1 ; bit++) {
              tmp = ( EN0>> bit) & 0x00000001;
          if (tmp) L2TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
      }
	      bitpos = 1;
          for ( int bit=0  ; bit < 7 ; bit++) {
              tmp = (Row_Repair >> bit) & 0x00000001;
          if (tmp) L2TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
      }

	      bitpos = 11;
          for ( int bit=0  ; bit < 1 ; bit++) {
              tmp = ( EN1>> bit) & 0x00000001;
          if (tmp) L2TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
      }

              bitpos = 12;
      for (int bit=0 ; bit < 2; bit ++){
         tmp = ( RID10 >> bit) & 0x00000001;
         if (tmp) L2TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
        }
	
              bitpos = 14;
      for (int bit=0 ; bit < 4; bit ++){
         tmp = ( RID52 >> bit) & 0x00000001;
         if (tmp) L2TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
        }
	
              bitpos = 22;
      for (int bit=0 ; bit < 6; bit ++){
         tmp = ( BlockID >> bit) & 0x00000001;
         if (tmp) L2TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
        }
      }   // Valid data
     		      break;
		     
        case EVM_ColSoln:


		//###########################################################
		//                     Enable Bits
		//###########################################################
		EN0 = 1 ;
		EN1 = 1 ;
		Temp_Value = L2TagSolnvalue % 448 ;
		if ( Temp_Value > 223 ){ LR_SB = 1; }
		else { LR_SB = 0; }
		Temp_Value = floor( double(L2TagSolnvalue/448 )) ;
		//###########################################################
		//                      SubBank Value
		//###########################################################
			//########################
			//        SCTAG 3 
			//########################
		SubBank_Init = Temp_Value + ( LR_SB * 6 ) ;
		SubBank = SubBank_Init ;
			//########################
			//        SCTAG 1 
			//########################
		if ( MirrorType == Sctag1 ){
		    if ( SubBank_Init == 0 )  { SubBank = 6 ; }
		    if ( SubBank_Init == 6 )  { SubBank = 0 ; }
		    if ( SubBank_Init == 1 )  { SubBank = 7 ; }
		    if ( SubBank_Init == 7 )  { SubBank = 1 ; }
		    if ( SubBank_Init == 2 )  { SubBank = 8 ; }
		    if ( SubBank_Init == 8 )  { SubBank = 2 ; }
		    if ( SubBank_Init == 3 )  { SubBank = 9 ; }
		    if ( SubBank_Init == 9 )  { SubBank = 3 ; }
		    if ( SubBank_Init == 4 )  { SubBank = 10 ; }
		    if ( SubBank_Init == 10 ) { SubBank = 4 ; }
		    if ( SubBank_Init == 5 )  { SubBank = 11 ; }
		    if ( SubBank_Init == 11 ) { SubBank = 5 ; }
		}
			//########################
			//        SCTAG 2 
			//########################
		if ( MirrorType == Sctag2 ){
		    if ( SubBank_Init == 0 )  { SubBank = 5 ; }
		    if ( SubBank_Init == 6 )  { SubBank = 11 ; }
		    if ( SubBank_Init == 1 )  { SubBank = 4 ; }
		    if ( SubBank_Init == 7 )  { SubBank = 10 ; }
		    if ( SubBank_Init == 2 )  { SubBank = 3 ; }
		    if ( SubBank_Init == 8 )  { SubBank = 9 ; }
		    if ( SubBank_Init == 3 )  { SubBank = 2 ; }
		    if ( SubBank_Init == 9 )  { SubBank = 8 ; }
		    if ( SubBank_Init == 4 )  { SubBank = 1 ; }
		    if ( SubBank_Init == 10 ) { SubBank = 7 ; }
		    if ( SubBank_Init == 5 )  { SubBank = 0 ; }
		    if ( SubBank_Init == 11 ) { SubBank = 6 ; }
		}
			//########################
			//        SCTAG 0 
			//########################
		if ( MirrorType == Sctag0 ){
		    if ( SubBank_Init == 0 )  { SubBank = 11 ; }
		    if ( SubBank_Init == 6 )  { SubBank = 5 ; }
		    if ( SubBank_Init == 1 )  { SubBank = 10 ; }
		    if ( SubBank_Init == 7 )  { SubBank = 4 ; }
		    if ( SubBank_Init == 2 )  { SubBank = 9 ; }
		    if ( SubBank_Init == 8 )  { SubBank = 3 ; }
		    if ( SubBank_Init == 3 )  { SubBank = 8 ; }
		    if ( SubBank_Init == 9 )  { SubBank = 2 ; }
		    if ( SubBank_Init == 4 )  { SubBank = 7 ; }
		    if ( SubBank_Init == 10 ) { SubBank = 1 ; }
		    if ( SubBank_Init == 5 )  { SubBank = 6 ; }
		    if ( SubBank_Init == 11 ) { SubBank = 0 ; }
		}
		
		RID52 = SubBank ;
		
		//###########################################################
		//                      RID 1,0 Value
		//###########################################################
		Col_Init = ( L2TagSolnvalue%224 ) ;
		Col_Direction = LR_SB ;
			//########################
			//        SCTAG 3 
			//########################
		if ( MirrorType == Sctag3 ){
		    if ( Col_Direction == 0 ) {  Col_Value =   223 - Col_Init ; }
		    else {  Col_Value =  Col_Init ; }
		}
			//########################
			//        SCTAG 1 
			//########################
		if ( MirrorType == Sctag1 ){
		    if ( Col_Direction == 0 ) {  Col_Value =   223 - Col_Init ; }
		    else {  Col_Value =  Col_Init ; }
		}
			//########################
			//        SCTAG 2 
			//########################
		if ( MirrorType == Sctag2 ){
		    if ( Col_Direction == 0 ) {  Col_Value =   223 - Col_Init ; }
		    else {  Col_Value =  Col_Init ; }
		}
			//########################
			//        SCTAG 0 
			//########################
		if ( MirrorType == Sctag0 ){
		    if ( Col_Direction == 0 ) {  Col_Value =   223 - Col_Init ; }
		    else {  Col_Value =  Col_Init ; }
		}
		
		  Col_EvenOdd = Col_Value%2 ;
		    if( Col_EvenOdd == 0 ) { RID10 = 2 ; }
		    if( Col_EvenOdd == 1 ) { RID10 = 3 ; }
		
		//###########################################################
		//                      Row Repair
		//###########################################################
		  Col_Repair = floor( double(Col_Value/2 )) ;
		
             if (L2TagDEB) {
	     
                              printf("DEBUG L2Tag  : L2TagBlockID   L2Tag_RID5:2 L2Tag_RID1:0      L2Tag_Col_Address   L2Tag_Col_Repair \n ");
                              printf("DEBUG L2Tag  :     %d              %d               %d                  %d            %d            \n \n",BlockID,RID52,RID10,Col_Value,Col_Repair);
			      
                }
      if ( Col_Value > -1) {  //Minus one indicates no data to program,

	      bitpos = 0;
          for (int bit=0  ; bit < 1 ; bit++) {
              tmp = ( EN0>> bit) & 0x00000001;
          if (tmp) L2TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
      }
	      bitpos = 1;
          for ( int bit=0  ; bit < 7 ; bit++) {
              tmp = (Col_Repair >> bit) & 0x00000001;
          if (tmp) L2TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
      }

	      bitpos = 11;
          for ( int bit=0  ; bit < 1 ; bit++) {
              tmp = ( EN1>> bit) & 0x00000001;
          if (tmp) L2TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
      }

              bitpos = 12;
      for (int bit=0 ; bit < 2; bit ++){
         tmp = ( RID10 >> bit) & 0x00000001;
         if (tmp) L2TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
        }
	
              bitpos = 14;
      for (int bit=0 ; bit < 4; bit ++){
         tmp = ( RID52 >> bit) & 0x00000001;
         if (tmp) L2TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
        }
	
              bitpos = 22;
      for (int bit=0 ; bit < 6; bit ++){
         tmp = ( BlockID >> bit) & 0x00000001;
         if (tmp) L2TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         bitpos++;
        }
      }   // Valid data
     		      break;
	      
    			}// End of Switch

}


boolean UpdateGlobSpec(char * Spec, int value) {
   double result;
   char ExprToSend[BUFSIZE];
   char ExprToRecieve[BUFSIZE];

   sprintf(ExprToSend, "%d->%s",value,Spec);
   if (DEBUG) fprintf(stderr, "  UpdateSpec: Attempting to set %s = %d\n",Spec,value);

   if (InstantExpr((const char *)Spec, EXPR_INTEGER, result,  ExprToRecieve, BUFSIZE)) {
       if (InstantExpr((const char *)ExprToSend,EXPR_INTEGER,result,ExprToRecieve,BUFSIZE)) {
       
      //tr    printf("Set Spec:  %s\n\n",ExprToSend);
          return TRUE;
       }
   } else {
       if (DEBUG) printf("****WARNING:following spec is not declared: %s\n",Spec);
   }
  return FALSE;
}

boolean UpdateEFASpec(char * Spec, char * value) {
   double result;
   char ExprToSend[BUFSIZE];
   char ExprToRecieve[BUFSIZE];

   sprintf(ExprToSend, "%s->%s",value,Spec);
    // printf("UpdateSpec: Attempting to set %s = %s\n",Spec,value);
   if (DEBUG) fprintf(stderr, "UpdateSpec: Attempting to set %s = %s\n",Spec,value);

   if (InstantExpr((const char *)Spec, EXPR_ANY, result,  ExprToRecieve, BUFSIZE)) {
       if (InstantExpr((const char *)ExprToSend,EXPR_ANY,result,ExprToRecieve,BUFSIZE)) {

    //tr      printf("Set Spec in EFASpec:  %s\n\n",ExprToSend);
          return TRUE;
       }
   } else {
       if (DEBUG) printf("****WARNING:following spec is not declared: %s\n",Spec);
   }
  return FALSE;
}


void ParityRoutine(FuseImage &ParityImage, int validbit){

   int32 oneparity =0;
   int32 zeroparity=0;
   int tmp;
   // the following should read each bit from 0-27 and determine if it is odd or even parity
    for (int parity=0; parity < 28; parity++){
	    tmp=(ParityImage.Word[MAXWORDS-1-(parity/32)] >> parity) & 0x00000001;
	    if (tmp)  {
		     oneparity = oneparity+1;
	     }
	     else {
		     zeroparity =zeroparity+1;
	     }
    }
//    printf("\n Within parityroutine oneparity %d and zeroparity %d \n", oneparity, zeroparity); //PK debug

     int32 bitpos = 28;
      for (int bit=0 ; bit < 1; bit ++){
         if (oneparity%2) ParityImage.Word[MAXWORDS-1-(bitpos/32)] |= 1 << (bitpos%32); 
         bitpos++;
	}
      bitpos = 29;
      for (int bit=0 ; bit < 3; bit ++){
         tmp = (validbit >> bit) & 0x00000001;
         if (tmp) ParityImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32); 
         bitpos++;
	}
}

int32 ReadGlobSpec(char * Flag, int value) {
   char ExprToRecieve[BUFSIZE];
   char tempstorage[BUFSIZE];
   double result;

   if (InstantExpr((const char *)Flag, EXPR_INTEGER, result,  ExprToRecieve, BUFSIZE)) {
       //  strcpy (value, ExprToRecieve);
        return result;
   }
   else return -1.0;
}
  
  
int32 CountBits(FuseImage &Image, int start_bit, int num_bits) {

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

void UpdateRowAdrress(int32 RowAddress, evc_Pgid RowAddressPins, EfuseThreads patthrd, int32 offset,
                      int32 start_vec, int32 selected_vec, int32 WordCount)  
{
      FuseImage ZeroImage, OneImage ;
      EV_Pgid Pin = RowAddressPins.GetPin(0);
      int32 Instance = Pin.GetTCNum(1);
      if (DEBUG) printf(" \n  UPDATING ROW ADDRESS on %d \n ", offset);
      for (int mjf=0; mjf < 6; mjf++) OneImage.Word[0] |= ((RowAddress >> (5-mjf)) & 1) << mjf;
      UpdateVectors( OneImage, Instance, patthrd , LOAD_REF_VEC, start_vec, offset, Pin,0,6);
}

void Clear_Cpm(evc_Pgid RowAddressPins, EV_Pgid DataIn, EfuseThreads patthrd, int32 offset, int32 start_vec, int32 whattoclear)  {

      FuseImage ZeroImage ;
      int32 Wordcount=6;
      int32 Selected_vec=0;
      ZeroImage.Word[0]=0;
      if (patthrd==READ_REG) {
                    Wordcount=6;
      		    Selected_vec=0;
                    if (DEBUG3) printf("\n Should be Clearing the TDI pin 6x1 vectors appart in the READ_REG \n");
      }
      if (patthrd==PROG_REG) {
                   if (whattoclear == 2) {

                                            Wordcount=32;
      		    		            Selected_vec=1;
                       			    start_vec = 16;
                                            if (DEBUG3) printf("\n Should be Clearing the PROG_EN pin 32x 16 vectors appart\n");
                   }
                   else if (whattoclear == 3) {

                                            Wordcount=29;
      		    		            Selected_vec=1;
                       			    start_vec = 16;
                                            if (DEBUG3) printf("\n Should be Clearing the PROG_EN pin 29x 16 vectors appart\n");
                   }
                   else {
                    		Wordcount=6;
      		    		Selected_vec=0;
                                if (DEBUG3) printf("\n Should be Clearing the TDI pin 6x1 vectors appart in the PROG\n");
                   }
      }
      int32 Instance_DataIn = DataIn.GetTCNum(1);
      UpdateVectors( ZeroImage, Instance_DataIn, patthrd ,LOAD_REF_VEC, start_vec, offset, DataIn, Selected_vec, Wordcount);
}

/******************** Start of Execute Routine ****************************************/


boolean TIEfuseRepair_Niagara::Execute( void ){

double start_time =ev_GetTime();

   //############## Run common initialization routine:
    
   if(!EVt_MF_initialization((evm_BaseMFMethod*)this, TM_FUNCTIONAL, "TIEfuseRepair_Niagara"))
     return((tm_rslt)PARAM_FAIL);
   
   //############# Check additional errors, if enabled:
    
   if(EVt_PARAM_CHECK_ON){
     if( EVt_NUMBER_OF_PATTERN_STOPS == 0 ) {
       EVm_error( "PatternSeq entry object is not specified.\n\tIt is required to perform this test.", __FILE__, __LINE__ );
       return((tm_rslt)PARAM_FAIL);
     }
     if(Cache_type == TR_NO_INT) {
       EVm_error("Cache_type is not specified in microflow.\n\tIt is required to perform this test.", __FILE__, __LINE__);
       return((tm_rslt)PARAM_FAIL); 
     }
     if(!(EnablePin.Valid())){
       EVm_error("EnablePin is not specified in microflow.\n\tIt is required to perform this test.", __FILE__, __LINE__);
       return((tm_rslt)PARAM_FAIL);
     }
     if(!(Row_Address.Valid())){
       EVm_error("Row_Address pins are not specified in microflow.\n\tThey are required to perform this test.", __FILE__, __LINE__);
       return((tm_rslt)PARAM_FAIL);
     }
     if(!(OutPin.Valid())){
       EVm_error("OutPin is not specified in microflow.\n\tIt is required to perform this test.", __FILE__, __LINE__);
       return((tm_rslt)PARAM_FAIL);
     }
     if(PROG_START_VEC == TR_NO_INT) {
       EVm_error("PROG_START_VEC is not specified in microflow.\n\tIt is required to perform this test.", __FILE__, __LINE__);
       return((tm_rslt)PARAM_FAIL); 
     }
     if(Read_START_VEC == TR_NO_INT) {
       EVm_error("Read_START_VEC is not specified in microflow.\n\tIt is required to perform this test.", __FILE__, __LINE__);
       return((tm_rslt)PARAM_FAIL); 
     }
     if(Read_Start_CYCLE == TR_NO_INT) {
       EVm_error("Read_Start_CYCLE is not specified in microflow.\n\tIt is required to perform this test.", __FILE__, __LINE__);
       return((tm_rslt)PARAM_FAIL); 
     }
     if((Cache_type > 4 ) && (Memory_Bitmap == NULL)){
       EVm_error("Memory_Bitmap is not specified in microflow.\n\tIt is required to perform this test.", __FILE__, __LINE__);
       return((tm_rslt)PARAM_FAIL); 
     }


   }

   //#######  Setup the local parameters 

    int32 comp_result;                                        // This will return a 0 if ImageToWrite=ImageFromRead
    int32 *error_flag = NULL;
    int32 LOAD_ST_VEC = PROG_START_VEC;                       // Vector of Bit 0 in the Prog Routine
    int32 READ_ST_CYCLE = Read_Start_CYCLE;                   // Cycle Number of Read Routine
    int32 READ_ST_VEC = Read_START_VEC;                       // Vector Number of Microflow from Read Routine
    // int32 Progbit29_31 = (LOAD_ST_VEC+48) + (29*24);          // 29 puts it in the 29th bit and 24 is the difference 
    int32 Progbit29_31 = (16) + (29*16);          // 29 puts it in the 29th bit and 24 is the difference 
    FuseImage ZeroImage;                                      // Image_zero =0, used to compare and read all 0s 
    FuseImage ValidImage;                                     // ValidImage=7, for bit 29-31 
    FuseImage ImageToWrite[64];                               // ImageToWrite = Created from each Solution 
    FuseImage ImageToWrite_golden[64];                        // Golden Image for each Solution 
    FuseImage ImageFromRead[64];                              // Image Read in from Read routine
    FuseImage ImageFromRd_sim[64][10];                        // 2D array from the ReadDieId_file
    char buff[4096];                                          // used to seperate tokens 
    int specvalue = 0;                                        // Passes value to GlobCounter, 0 as default
    int coreavail = 0;                                        // glob Core_Avail from specs                
    int32 delvdd = 0;                                           // glob Del_Vdd from specs
    int32 BId;                                                // BId = Bitmapid, 0 if it is DieID
    int32 BitCounter=0;                                       // Used to determine the golden fuseblown sucess
    int32 NumFusesRead=0;                                     // Used to determine the Actual fuseblown sucess
    int32 GlobCounter=0;                                      // Used to Track Row Number on the EFA
    char *Readval_sim;                                        // Only used for Reading sim file values
    int32 columnnum =0;                                       // Reads the column info from the ReadDieId_file
    ZeroImage.Word[0]=0;
    ValidImage.Word[0]=0x7;
    int32 Progvalidbit=0;                                     // Initially set to 0, should be atleast 2 for Valid 
    int32 Blockid;                                            // Blockid is determined from Cache type
    int32 soln=0;                                             // Declared for each solution from Redundancy
    int32 DieId=0;                                            // Used to control if DieID 
    int32 program_bad =0;                                     // Will be equal to 1 only if numattempt > MaxNumAttempts
    Blockid=Cache_type;                                       // Value Read in from the Microflow
    char wordimagecreate[BUFSIZE];
    if(MaxNumAttempts == TR_NO_INT) 
      MaxNumAttempts = 5;
    if(SimulateRead == TR_NO_INT)
      SimulateRead = TRUE;
    if(Data_log == TR_NO_INT)
      Data_log = FALSE;
    
    //  This is to read the file from a directory we specify for simulation
    // char * ReadDieID_file = "/home/ktest/jmathew/Jeff/Trial4/Serrano/Custom/ReadDieID_sim_file";
    char * ReadDieID_file = "./ReadDieID_sim_file";
if (SimulateRead) {
    int32 lineno = 0;
    FILE *file = fopen(ReadDieID_file,"r");
    fgets(buff, sizeof(buff), file);
    while (!feof(file)){
       Readval_sim = strtok(buff,",");
       columnnum =0 ;
       while (Readval_sim != NULL)
       {
          ImageFromRd_sim[lineno][columnnum].Word[0] =atoi(Readval_sim);
          Readval_sim = strtok (NULL, ",");
          //##printf(" ImageFromRd_sim[%d][%d]= ",lineno, columnnum );ImageFromRd_sim[lineno][columnnum].Print();
          columnnum++;
       }
       lineno++; 
       fgets(buff, sizeof(buff), file);
    }
    fclose(file);
}

    /* Get the Bitmap ID from the Bitmap Container, and use it to index the right solutions */
    EV_BitMapContainer *BMC = (EV_BitMapContainer *) Memory_Bitmap;
    
    if (Blockid < 31) BId = BMC -> MemoryId ();
    else {
	 BId = 0;
	 DieId= 1;
    }

    
    /* Bug out quickly and quietly, if the device is not repairable */	
    evS_VMRedContArray &RDC = RedundancyInfo[BId];

    ev_SiteIterator Iter (&EV_CURTP -> GetActiveSites());

    for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {

      EV_Pgid DataIn = EnablePin.GetPin(0);                      
      EV_Pgid Pin = Row_Address.GetPin(0);
      int32 Instance_Row = Pin.GetTCNum(1);
      int32 Instance_DataIn = DataIn.GetTCNum(1);

      int32 patoffvalue  = Offsetvalue( Instance_Row, READ_REG );                 // Determine the offset of the Read routine
      int32 patoffvalue2 = Offsetvalue( Instance_DataIn, PROG_REG );              // Determine the offset of the Prog Routine
      int32 patoffvalue3 = Offsetvalue( Instance_Row, PROG_REG );              // Determine the offset of the Prog Routine

      int32 NumSolns = 0; 
      int32 Numcols  = 0; 
      int32 Numrows  = 0; 
      int32 NumXslice= 0; 
      int32 NumYslice= 0; 
      int32 PF_Status= 0;

      EV_RedunSolType solntype; 
      int32 solnvalue, Instance =0, returntype =0, ret;
       
      evS_VMRedContSite &SiteRedunInfo = RDC[site -1];     
      
      NumSolns = SiteRedunInfo.Largest_assigned();
      Numcols  = SiteRedunInfo.GetRow();
      Numrows  = SiteRedunInfo.GetCol();
      NumXslice= SiteRedunInfo.Getnumxslices();
      NumYslice= SiteRedunInfo.Getnumyslices();
       	  
      if(DieId)  NumSolns = 1;
	
	coreavail=ReadGlobSpec("Core_Avail", specvalue); // how many cores are good
        printf ("coreavail: %d \n", coreavail);

        delvdd=ReadGlobSpec("Del_Vdd", specvalue); // Delta Vdd for per part Vdd
        printf ("delvdd: %d \n", delvdd);

       printf("TIEfuse_NI   NumSol %d \n",NumSolns);

 

     if(Blockid == 24)  NumSolns = 1;


       printf ("BlockID: %d   NumSolns: %d \n", Blockid, NumSolns);



      char specdata[BUFSIZE];
	if (TIEFAsoft_FLAG) {
	        UpdateGlobSpec("SolnPerArray",NumSolns);
	}
      for (soln = 0 ; soln< NumSolns ; soln++) {
        int32 Do_Next_Sol = 0;

	GlobCounter=ReadGlobSpec("Row_Count", specvalue);
	// GlobCounter=6;
	   



        if(!DieId) SiteRedunInfo.GetSoln(soln,solntype,solnvalue);  
	/** Reset the ImageToWrite **/ 
	for (int ii=0;ii<MAXWORDS;ii++) ImageToWrite[soln].Word[ii]=0;

       printf ("\n BlockID: %d before switch to routine \n", Blockid); 
          
        switch(Blockid) {
	   case 0:   SparcIcacheRoutine(0,soln,solntype, solnvalue,Numcols, Numrows, ImageToWrite[soln],1, Data_log);     /* Icache Sparc 0 */
	             break;
	   case 1:   SparcDcacheRoutine(1,soln,solntype, solnvalue,Numcols, Numrows, ImageToWrite[soln],1, Data_log);     /* Dcache Sparc 0 */
	             break;
	   case 2:   SparcIcacheRoutine(2,soln,solntype, solnvalue,Numcols, Numrows, ImageToWrite[soln],2, Data_log);     /* Icache Sparc 1 */
	             break;
	   case 3:   SparcDcacheRoutine(3,soln,solntype, solnvalue,Numcols, Numrows, ImageToWrite[soln],2, Data_log);     /* Dcache Sparc 1 */
	             break;
	   case 4:   SparcIcacheRoutine(4,soln,solntype, solnvalue,Numcols, Numrows, ImageToWrite[soln],3, Data_log);     /* Icache Sparc 2 */
	             break;
	   case 5:   SparcDcacheRoutine(5,soln,solntype, solnvalue,Numcols, Numrows, ImageToWrite[soln],3, Data_log);     /* Dcache Sparc 2 */
	             break;
	   case 6:   SparcIcacheRoutine(6,soln,solntype, solnvalue,Numcols, Numrows, ImageToWrite[soln],4, Data_log);     /* Icache Sparc 3 */
	             break;
	   case 7:   SparcDcacheRoutine(7,soln,solntype, solnvalue,Numcols, Numrows, ImageToWrite[soln],4, Data_log);     /* Dcache Sparc 3 */
	             break;
	   case 8:   SparcIcacheRoutine(8,soln,solntype, solnvalue,Numcols, Numrows, ImageToWrite[soln],1, Data_log);     /* Icache Sparc 4 */
	             break;
	   case 9:   SparcDcacheRoutine(9,soln,solntype, solnvalue,Numcols, Numrows, ImageToWrite[soln],1, Data_log);     /* Dcache Sparc 4 */
	             break;
	   case 10:   SparcIcacheRoutine(10,soln,solntype, solnvalue,Numcols, Numrows, ImageToWrite[soln],2, Data_log);     /* Icache Sparc 5 */
	             break;
	   case 11:   SparcDcacheRoutine(11,soln,solntype, solnvalue,Numcols, Numrows, ImageToWrite[soln],2, Data_log);     /* Dcache Sparc 5 */
	             break;
	   case 12:   SparcIcacheRoutine(12,soln,solntype, solnvalue,Numcols, Numrows, ImageToWrite[soln],3, Data_log);     /* Icache Sparc 6 */
	             break;
	   case 13:   SparcDcacheRoutine(13,soln,solntype, solnvalue,Numcols, Numrows, ImageToWrite[soln],3, Data_log);     /* Dcache Sparc 6 */
	             break;
	   case 14:   SparcIcacheRoutine(14,soln,solntype, solnvalue,Numcols, Numrows, ImageToWrite[soln],4, Data_log);     /* Icache Sparc 7 */
	             break;
	   case 15:   SparcDcacheRoutine(15,soln,solntype, solnvalue,Numcols, Numrows, ImageToWrite[soln],4, Data_log);     /* Dcache Sparc 7 */
	             break;
	   case 16:   L2TagRoutine(16,soln,solntype, solnvalue,Numcols, Numrows, ImageToWrite[soln],1, Data_log);     /* Sctag 0*/
	             break;
	   case 17:   L2TagRoutine(17,soln,solntype, solnvalue,Numcols, Numrows, ImageToWrite[soln],2, Data_log);     /* Sctag 1*/
	             break;
	   case 18:   L2TagRoutine(18,soln,solntype, solnvalue,Numcols, Numrows, ImageToWrite[soln],3, Data_log);     /* Sctag 2*/
	             break;
	   case 19:   L2TagRoutine(19,soln,solntype, solnvalue,Numcols, Numrows, ImageToWrite[soln],4, Data_log);     /* Sctag 3*/
	             break;
	   case 20:   L2DataRoutine(20,soln,solntype, solnvalue,Numcols, Numrows, ImageToWrite[soln],1, Data_log);     /* Scdata 0 */
	             break;
	   case 21:   L2DataRoutine(21,soln,solntype, solnvalue,Numcols, Numrows, ImageToWrite[soln],2, Data_log);     /* Scdata 1 */
	             break;
	   case 22:   L2DataRoutine(22,soln,solntype, solnvalue,Numcols, Numrows, ImageToWrite[soln],3, Data_log);     /* Scdata 2 */
                     break;
	   case 23:   L2DataRoutine(23,soln,solntype, solnvalue,Numcols, Numrows, ImageToWrite[soln],4, Data_log);     /* Scdata 3 */
                     break;
	   case 24:  CoreAvailRoutine(24, ImageToWrite[soln], coreavail);   /* Core Available */
                     break;
	   case 32:   SerialRoutine(32, ImageToWrite[soln], delvdd);     /* Serial ID 0*/
                     break;
	   case 33:   SerialRoutine(33, ImageToWrite[soln], delvdd);     /* Serial ID 1*/
                     break;
	   case 34:   SerialRoutine(34, ImageToWrite[soln], delvdd);     /* Serial ID 2 with Delta Vdd for per part Vdd*/
                     break;
           default:  //printf("\nWarning: No Valid BlockId....");
                     return ((int32) 7);
        }

        int32 Validbit1 =0;
        if (TIEFAsoft_FLAG)  Validbit1 =0; 
        if (SimulateRead)  Validbit1 =3;
//        printf("\n Before parityroutine call Validbit = %d \n", Validbit1); //PK debug
        ParityRoutine(ImageToWrite[soln],Validbit1);

//        printf("\n After parityroutine PrintData = %d DieId = %d\n", PrintData1, DieId); //PK debug

        for (int ii=0;ii<MAXWORDS;ii++) {
          ImageToWrite_golden[soln].Word[ii] = ImageToWrite[soln].Word[ii];
        }

      char specdata[BUFSIZE];
	if (TIEFAsoft_FLAG) {
                ImageToWrite[soln].Print();
   		sprintf(specdata,"RRdata%d",soln);
	        UpdateGlobSpec(specdata, ImageToWrite[soln].Word[0]);
                if ((soln+1)==EFAROWSIZE) {
			printf(" REACHED MAX EFAROWSIZE \n");
                        return ((int32) 30);
                } 
                if ((soln+1)==NumSolns) {
                        printf("Next Soln %d \n", soln+1);
                        return ((int32) 30);
                }
	} else {
	
        if(DieId) { 
           if (PrintData1) printf("\nSerial_ID BlockID[%d] to program:\t",Blockid); 
           if (PrintData1) ImageToWrite[soln].Print();
        }
        else {
            if (PrintData1) printf("\nSolution[%d] to program:\t",soln); 
            if (PrintData1) ImageToWrite[soln].Print();
        } // This is the Print for the Valid Solution

	  if (PrintData1) ImageToWrite[soln].DecPrint();
         
        if (DEBUG) printf("\nThe first value of Row_count = %d \n",GlobCounter); //PK debug
	   

            if((GlobCounter == EFAROWSIZE) || ((!DieId) && (coreavail == 0) && (GlobCounter >= MAXROWS))){ 
            	printf("\nFAIL: Reached Maximum EFA ARRAYS [%d]\n", GlobCounter);
	    	return ((int32) 4);
            }
       
       
	/** Make Sure ImageToWrite has good solution **/ 
	int32 valid_imagetowrite = 0;
        CompareImages(ZeroImage, ImageToWrite_golden[soln], valid_imagetowrite, 0, 31);
//        printf("\n valid imagetowrite is %d \n", valid_imagetowrite); //PK debug
 
	if (valid_imagetowrite) {

	  int32 validones = 0;
          int32 goodrows  = 0;
       
          while ((GlobCounter < EFAROWSIZE) && !(Do_Next_Sol)) {
	

            /** Update EFA Row Address to Read Pattern **/

           UpdateRowAdrress(GlobCounter, Row_Address, READ_REG, patoffvalue, READ_ST_VEC, 0, 8);   //added by MJF to replace line above
           FuseFarmGet ( READ_REG, READ_ST_CYCLE, ImageFromRead[GlobCounter], OutPin, site );
       
            if (SimulateRead){
                ImageFromRead[GlobCounter]=ImageFromRd_sim[GlobCounter][0];
            }
      

            if (DEBUG) printf("\nRead Row %d in the EFA and see if all bits are equal to zero.",
	                       GlobCounter);

//            printf("\nRead Row %d in the EFA and see if all bits are equal to zero.", GlobCounter); //PK debug
              if (PrintData1) printf("\nZeroRead ImageFromRead[%d]:\t",GlobCounter);
              if (PrintData1) ImageFromRead[GlobCounter].Print();
        			// if(DieId) {    // Added for logging FUSEID to Testware - TA 
	   			// if (PrintData1) ImageFromRead[GlobCounter].DecTW_Store(GlobCounter);
        			//	}
      
            if (SimulateRead) {
	         if (PrintData1) ImageFromRead[GlobCounter].DecPrint();
            }
 
            // if (DEBUG) printf("\n Goodrow = %d\tSoln= %d\n",goodrows,soln); 
      
            // Check for EFA Row Array is clear
	    int32  bad_array = 0;
            CompareImages(ZeroImage, ImageFromRead[GlobCounter], bad_array,0, 31);


            /************************************/
	    /**   Start programming EFA Array  **/
	    /**   If EFA Array is empty        **/
	    /************************************/
	    if(!bad_array){
	    
               /** Update EFA Row Address to Prog Pattern **/
               UpdateRowAdrress(GlobCounter, Row_Address, PROG_REG ,patoffvalue3, LOAD_ST_VEC, 0, 8);
               
	       int32 numattemps = 0;

	       do {
                   if (numattemps==0) {

                        if (DEBUG) printf(" \n  UPDATING PROG_EN  on %d \n ",  patoffvalue3);
			UpdateVectors( ImageToWrite_golden[soln], Instance_DataIn, PROG_REG , LOAD_REF_VEC, 16, patoffvalue3,DataIn, 1, 29);
			if (PrintData1) {
			      printf("\n ImagetoWriteG [%d]:\t", GlobCounter); 
			      ImageToWrite_golden[soln].Print();
			      if (SimulateRead) ImageToWrite_golden[soln].DecPrint();
			} 
		   }
		   else {
// #if defined (VX4)
                        UpdateRowAdrress(GlobCounter, Row_Address, PROG_REG ,patoffvalue3, LOAD_ST_VEC, 0, 8);
// #endif
                        if (DEBUG3) printf(" \n  UPDATING PROG_EN  on %d \n ",  patoffvalue3);
               	        UpdateVectors( ImageToWrite[soln], Instance_DataIn, PROG_REG , LOAD_REF_VEC, 16, patoffvalue3,DataIn, 1, 29);
                  
		    	if (PrintData1) {
                          printf("\n ImagetoWrite [%d]:\t", GlobCounter); 
	                  ImageToWrite[soln].Print();
	                  if (SimulateRead) ImageToWrite[soln].DecPrint();
                    	} 
                   } 
	          

                   boolean result = RunPat(PROG_REG,TRUE,0);
         
	           if (!result) {
                     EVm_error("TIEfuseRepair_Niagara::ERROR - Running the Efuse Pattern\n", 
		                __FILE__, __LINE__);
                     return (tm_rslt)FAIL;
                   }
                
// #if defined (VX4)
                  UpdateRowAdrress(GlobCounter, Row_Address, READ_REG, patoffvalue, READ_ST_VEC, 0, 8);
// #endif
                  FuseFarmGet ( READ_REG, READ_ST_CYCLE, ImageFromRead[GlobCounter], OutPin, site );
                	printf("\nActual ImageFromRead[%d]:\t",GlobCounter);ImageFromRead[GlobCounter].Print();



		  // added multiple reads tr
		  // added multiple reads tr


                  for (int32 johnny=0;johnny<MAXWORDS;johnny++) {
                           if (numattemps == MaxNumAttempts) ImageFromRead[GlobCounter].Word[johnny] = 0xfffffff;
                  } 
	          if (SimulateRead)ImageFromRead[GlobCounter]=ImageFromRd_sim[GlobCounter][numattemps];
                  if (PrintData1) {
                  	printf("\nActual ImageFromRead[%d]:\t",GlobCounter);ImageFromRead[GlobCounter].Print();
                  	  if (SimulateRead) ImageFromRead[GlobCounter].DecPrint();
                  	      printf("\nActual  Bits  BLOWN  == : %d \n",NumFusesRead); // Fuse Success logging
        	              // if(DieId) {	// Added for logging FUSEID to Testware - TA 
	   	              // if (PrintData1) ImageFromRead[GlobCounter].DecTW_Store(GlobCounter);
        	              //      }
                  }
                  CompareImages(ImageFromRead[GlobCounter], ImageToWrite_golden[soln], comp_result, 0, 28);
				
                  if (comp_result) {
                     if (SimulateRead) {
                            UpdateWriteImage( ImageToWrite_golden[soln], ImageFromRd_sim[GlobCounter][numattemps], ImageToWrite[soln]);
                     } else {
                            UpdateWriteImage( ImageToWrite_golden[soln], ImageFromRead[GlobCounter],ImageToWrite[soln]);
                     }
		      
                    numattemps++;
		    if (PrintData1) {
	                  printf("\nCreated a newImageToWrite and Increase the Number of Attempts to %d \n",
		                         numattemps);
                          // printf("\n ImagetoWrite [%d]:\t", GlobCounter); 
	                  // ImageToWrite[soln].Print();
	                  // if (SimulateRead) ImageToWrite[soln].DecPrint();
                    } 
                  } else  {
	                if (PrintData1) {
                               printf("\nProgram Valid Bits & Verify.");
                               printf("\nVALID Image read from Array[%d]:",GlobCounter);
                               printf("\nImageFromRead[%d]:\t",GlobCounter);ImageFromRead[GlobCounter].Print();
                               if (SimulateRead) ImageFromRead[GlobCounter].DecPrint();
                        }
		     int32 Validcounter=0; 
                     // Clear_Cpm(EnablePin, DataIn, PROG_REG, patoffvalue3, LOAD_ST_VEC+48,3); //Clear CPM for first 29 bits 
                     
                     do {
                        if (!SimulateRead) {                         
 
                       Clear_Cpm(Row_Address, Pin, READ_REG, patoffvalue, READ_ST_VEC,0 );
                       Clear_Cpm(Row_Address, Pin, PROG_REG, patoffvalue3, LOAD_ST_VEC,1);
                       Clear_Cpm(EnablePin, DataIn, PROG_REG, patoffvalue3, LOAD_ST_VEC+48,2);
			
//  if VX4 then we have to update the CPM Address each time, if Vx250, then the address stays same -john 05/05/04
// #if defined (VX4)
                           UpdateRowAdrress(GlobCounter, Row_Address, PROG_REG ,patoffvalue3, LOAD_ST_VEC, 0, 8);
// #endif
                           UpdateVectors( ValidImage, Instance_DataIn, PROG_REG , LOAD_REF_VEC,Progbit29_31, patoffvalue3,DataIn, 2, 3);
	                    // Progvalidbit = CountBits(ImageFromRead[GlobCounter],29,3);
                             // if (numattemps ==5) Progvalidbit = 3; 
                           boolean result = RunPat(PROG_REG,TRUE,0);
	                   if (DEBUG3) printf("\nValid Bit Prog\n");
// #if defined (VX4)
                           UpdateRowAdrress(GlobCounter, Row_Address, READ_REG, patoffvalue, READ_ST_VEC, 0, 8);
// #endif
                           FuseFarmGet ( READ_REG, READ_ST_CYCLE, ImageFromRead[GlobCounter], OutPin, site );
	                   Progvalidbit = CountBits(ImageFromRead[GlobCounter],29,3);
                           Validcounter++;
                        }
                        else {
                           UpdateVectors( ValidImage, Instance_DataIn, PROG_REG ,LOAD_REF_VEC,Progbit29_31, patoffvalue3,DataIn, 2, 3);
	                   Progvalidbit = CountBits(ImageFromRd_sim[GlobCounter][numattemps],29,3);
                           boolean result = RunPat(PROG_REG,TRUE,0);
	                   if (DEBUG3) printf("\nValid Bit Prog in SIMULATE MODE \n");
                           Validcounter++;
                        }
	                if (PrintData1) {
                               printf("\n\n FInal ImageFromRead after Valid \n");
                               printf("\nImageFromRead[%d]:\t",GlobCounter);ImageFromRead[GlobCounter].Print();
                               if (SimulateRead) ImageFromRead[GlobCounter].DecPrint();
                        }
                     } while(Validcounter < MaxNumAttempts && Progvalidbit <2);
                       
		   
		     if (Progvalidbit<2){
	               printf(" \nWARNING :: Discard Chip  The number of Valid Bits Read = %d \n ",
		               Progvalidbit );
	               printf(" \nWARNING :: Discard Chip  The number of Attempts for Program Validbit= %d \n ",
		              Validcounter);

                       Clear_Cpm(Row_Address, Pin, READ_REG, patoffvalue, READ_ST_VEC,0 );
                       Clear_Cpm(Row_Address, Pin, PROG_REG, patoffvalue3, LOAD_ST_VEC,1);
                       Clear_Cpm(EnablePin, DataIn, PROG_REG, patoffvalue3, LOAD_ST_VEC+48,2);
                       return ((int32) 5);
	             }  
	             else{
//tr	               printf("\nThe number of Valid Bits Read = %d \n ", Progvalidbit);
	               goodrows++;
	             }
                  } 
                  
		} while(numattemps < MaxNumAttempts  && comp_result !=0);
  

       		if(numattemps < MaxNumAttempts){
		   if(DieId){
	             printf("\nPASS: Serial_ID BlockID[%d] programmed successfully!!\n", Blockid);
		     
		     // Added for logging FUSEID to Testware - TA 
		     PF_Status = 0;
		     if (PrintData1) ImageFromRead[GlobCounter].DecTW_Store2(GlobCounter,Blockid,PF_Status);
		   int var2;  
		   var2 = sprintf(wordimagecreate,"%u", (ImageToWrite_golden[soln].Word[0] | 0xe0000000)); // "0xe0000000" for include valid bits  
                   sprintf(specdata,"EFA_desire_row%d",GlobCounter);
	           UpdateEFASpec(specdata, wordimagecreate);
                   GlobCounter++;
                     Clear_Cpm(Row_Address, Pin, READ_REG, patoffvalue, READ_ST_VEC,0);
                     Clear_Cpm(Row_Address, Pin, PROG_REG, patoffvalue3, LOAD_ST_VEC,1);
                     Clear_Cpm(EnablePin, DataIn, PROG_REG, patoffvalue3, LOAD_ST_VEC+48,2);
 			BitCounter= BitCounter + CountBits(ImageToWrite_golden[soln],0,32);
                        if (PrintData1) printf("\n The Value of  Golden BitCounter is as FOLLOWS::: %d \n", BitCounter);
                        UpdateGlobSpec("GoldenFuseToBlow", BitCounter);
                        NumFusesRead = NumFusesRead + CountBits(ImageFromRead[GlobCounter],0,32);
                        UpdateGlobSpec("ActualFuseBlown", NumFusesRead);

		     double endtime =ev_GetTime();
		     double totaltime = endtime -start_time;
//tr		     printf ("You have taken %f seconds to get to this Point.\n", fabs(totaltime));
	             return ((int32) 0);

		   }else {
		     printf("\nPASS: ROW[%d] programmed successfully!!\n", GlobCounter);
                     Do_Next_Sol = 1; 
		     program_bad = 0;
                     Clear_Cpm(Row_Address, Pin, READ_REG, patoffvalue, READ_ST_VEC,0);
                     Clear_Cpm(Row_Address, Pin, PROG_REG, patoffvalue3, LOAD_ST_VEC,1);
                     Clear_Cpm(EnablePin, DataIn, PROG_REG, patoffvalue3, LOAD_ST_VEC+48,2);
                   }
		} else {
		   if(DieId){
	             printf("\nFAIL: Failed to program Serial_ID BlockID[%d]!!\n", Blockid);
		     
		     // Added for logging FUSEID to Testware - TA 
		     PF_Status = 1;
		     if (PrintData1) ImageFromRead[GlobCounter].DecTW_Store2(GlobCounter,Blockid,PF_Status);
		     
                     Clear_Cpm(Row_Address, Pin, READ_REG, patoffvalue, READ_ST_VEC,0 );
                     Clear_Cpm(Row_Address, Pin, PROG_REG, patoffvalue3, LOAD_ST_VEC,1);
                     Clear_Cpm(EnablePin, DataIn, PROG_REG, patoffvalue3, LOAD_ST_VEC+48,2);
   			
			// counter for fuses blown in DieID
                        BitCounter= BitCounter + CountBits(ImageToWrite_golden[soln],0,32);
 			if (PrintData1) printf("\n The Value of  Golden BitCounter is as FOLLOWS::: %d \n", BitCounter);
                        UpdateGlobSpec("GoldenFuseToBlow", BitCounter);
                        NumFusesRead = NumFusesRead + CountBits(ImageFromRead[GlobCounter],0,32);
                        UpdateGlobSpec("ActualFuseBlown", NumFusesRead);

		     double endtime =ev_GetTime();
		     double totaltime = endtime -start_time;
//tr		     printf ("You have taken %f seconds to get to this Point.\n", fabs(totaltime));
	             // return ((int32) 2);
		     program_bad = 1;
                     Do_Next_Sol = 0;

		   }else {
		     program_bad = 1;
                     Do_Next_Sol = 0;
		   }
		}       	                        

	    }//if(!bad_array)
	    
         int dummyvar; 
	 
            if(!DieId) {
                if(!bad_array){
                         BitCounter= BitCounter + CountBits(ImageToWrite_golden[soln],0,32);
                         if (PrintData1) printf("\n The Value of  Golden BitCounter is as FOLLOWS::: %d \n", BitCounter);
                         UpdateGlobSpec("GoldenFuseToBlow", BitCounter);
                         NumFusesRead = NumFusesRead + CountBits(ImageFromRead[GlobCounter],0,32);
                         UpdateGlobSpec("ActualFuseBlown", NumFusesRead);
                  }
		   dummyvar = sprintf(wordimagecreate,"%u", (ImageToWrite_golden[soln].Word[0] | 0xe0000000)); // "0xe0000000" for include valid bits  
                   sprintf(specdata,"EFA_desire_row%d",GlobCounter);
	           UpdateEFASpec(specdata, wordimagecreate);
                   GlobCounter++;
	           UpdateGlobSpec("Row_Count", GlobCounter);
                   // comeback to control counter
		   // if(GlobCounter == 64) return ((int32) 12);
                   if((coreavail == 0) && (GlobCounter >= MAXROWS)) { UpdateGlobSpec("EFA_Rows_Exceeded", 1 ); return ((int32) 12);}
            } 
            else {
                  // printf("\nFAIL: FAILED Serial ID for ROW[%d]\n", GlobCounter);
                  // return ((int32) 3);
		   dummyvar = sprintf(wordimagecreate,"%u", (ImageToWrite_golden[soln].Word[0] | 0xe0000000)); // "0xe0000000" for include valid bits  
                   sprintf(specdata,"EFA_desire_row%d",GlobCounter);
	           UpdateEFASpec(specdata, wordimagecreate);
                   GlobCounter++;
	           UpdateGlobSpec("Row_Count", GlobCounter);
                   // comeback to control counter
                   // if(GlobCounter == 3) return ((int32) 12);
		   //                   if(GlobCounter == 64) return ((int32) 12);
                   if((!DieId) && (GlobCounter == MAXROWS)) { UpdateGlobSpec("EFA_Rows_Exceeded", 1 ); return ((int32) 12);}
            }  
  

           } //while (GlobCounter < EFAROWSIZE) 	     
	  
	  if((GlobCounter > EFAROWSIZE) && (soln< NumSolns)){
            Clear_Cpm(Row_Address, Pin, READ_REG, patoffvalue, READ_ST_VEC,0);
            Clear_Cpm(Row_Address, Pin, PROG_REG, patoffvalue3, LOAD_ST_VEC,1);
            Clear_Cpm(EnablePin, DataIn, PROG_REG, patoffvalue3, LOAD_ST_VEC+48,2);
	    printf("\nFAIL: Reached Maximum EFA ARRAYS [%d]\n", GlobCounter);
	    return ((int32) 4);
	  }
	  
	} //if (valid_imagetowrite) 
        else {
	  printf("\nWARNING: Bad Solution[%d] to program\n", GlobCounter) ;
          //   check with HAI to see if this should be exit condition
          // Clear_Cpm(Row_Address, Pin, READ_REG, patoffvalue, READ_ST_VEC);
          // Clear_Cpm(Row_Address, Pin, PROG_REG, patoffvalue3, LOAD_ST_VEC);
          // Clear_Cpm(EnablePin, DataIn, PROG_REG, patoffvalue3, LOAD_ST_VEC+48);
	  // return ((int32) 6);
	}
      } // else TIEFAsoftRepair

    } //for (soln = 0 ; soln< NumSolns ; soln++) 
         
      if (program_bad) {
	  printf("\nFAIL: EFA Programming failed!!");
	  printf("\nWARNING: Bad Solution[%d] to program\n", GlobCounter) ;
          Clear_Cpm(Row_Address, Pin, READ_REG, patoffvalue, READ_ST_VEC,0);
          Clear_Cpm(Row_Address, Pin, PROG_REG, patoffvalue3, LOAD_ST_VEC,1);
          Clear_Cpm(EnablePin, DataIn, PROG_REG, patoffvalue3, LOAD_ST_VEC+48,2);
          return ((int32) 1);
      }
     if (soln ==NumSolns) { 
		     double endtime =ev_GetTime();
		     double totaltime = endtime -start_time;
//tr		     printf ("You have taken %f seconds to get to this Point.\n", fabs(totaltime));
	             return ((int32) 0);
      }

    } //for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) 

  EVm_MF_conclusion();

  return ((int32) 8);
} // TIEfuseRepair_Niagara::esExecute */


/************** End of Execute Routune ****************************************/


void TIEfuseRepair_Niagara::StartUp( void )
{
} // TIEfuseRepair_Niagara::StartUp */

//------------------------------------------------------------------------------
boolean TIEfuseRepair_Niagara::ParamCheck( void )
{
      return ((boolean) TRUE);
} // TIEfuseRepair_Niagara::ParamCheck */

//------------------------------------------------------------------------------
void TIEfuseRepair_Niagara::Reset( void )
{
} // TIEfuseRepair_Niagara::Reset */

//------------------------------------------------------------------------------
const char* TIEfuseRepair_Niagara::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TIEfuseRepair_Niagara::CompileDate */
