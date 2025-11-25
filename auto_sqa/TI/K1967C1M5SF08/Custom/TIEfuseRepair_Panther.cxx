//  Module : TIEfuseRepair_Panther.cxx
//  Purpose: Source file for TIEfuseRepair_Panther
//  Explanation :      The TIEfuseRepair_Panther Microflow will contain 11 fields.  These are as follows:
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
//      The TIEfuseRepair_Panther will also return some integer values:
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

#include "TIEfuseRepair_Panther.hxx"
#include "TIEfuseRepair_Panther.mid"
#include <tm_globals.hxx>
#include <etic/EVe_TestPatterns.hxx>
#include <etic/EVe_PinTypeMix.hxx>
#include <etic/EVe_VoltagePs.hxx>
#include <MFMid.hxx>
#include "TIRedundancySupport.hxx"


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
#define PrintData1 1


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


enum EfuseThreads {
   LOAD_REG = 0,
   PROG_REG = 1,
   READ_REG = 2,
   READ_REG2 = 23       // 1A=22  1B=23  NR=24 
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
		 fprintf(stdout,"%1.1x", ((Word[ii] >> (31-jj)) & 0x0000000000000001));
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
	
// 	     char buff[BUFSIZE];     /* defined but not used */
   	     char ExprToSend[BUFSIZE];
	     char ExprToRecieve[BUFSIZE];
   	     double result;
	     
	     
	     fprintf(stdout,"\tValue to store in Global Spec: %d", (Word[Serial_Row] & 0x007fffff));
	     
             //**************************** If Serial ID Passes *****************************************
   	     if ( Serial_type == 2 && Status == 0 ) {
		sprintf(ExprToSend, "'%d' -> Lot_SID",   (Word[Serial_Row] & 0x007fffff ) );
   		if (InstantExpr(ExprToSend, EXPR_ANY, result,  ExprToRecieve, BUFSIZE)) 
		   {
       			if (InstantExpr((const char *)ExprToSend,EXPR_ANY,result,ExprToRecieve,BUFSIZE)) 	
			   {
         		          printf("TA Set Spec:  %s\n\n",ExprToSend);
       			   }
   	           } 
	        else {}
		
	     }
   	     if ( Serial_type == 3 && Status == 0 ) {
	        for (int ii=0;ii<MAXWORDS;ii++) 
		    {
		        sprintf(ExprToSend, "'%d' -> Wafer_SID",  ((Word[ii] >> 1) & 0x0000001f));
   		        if (InstantExpr(ExprToSend, EXPR_ANY, result,  ExprToRecieve, BUFSIZE)) 
			   {
       			          if (InstantExpr((const char *)ExprToSend,EXPR_ANY,result,ExprToRecieve,BUFSIZE)) 	
				     {
         		                    printf("TA Set Spec:  %s\n\n",ExprToSend);
       				     }
   			   } 
			else {}
                    }
		    
		for (int jj=0;jj<MAXWORDS;jj++) 
		    {
		        sprintf(ExprToSend, "'%d' -> Col_SID",  ((Word[jj] >> 12 ) & 0x0000003f ) );
   		        if (InstantExpr(ExprToSend, EXPR_ANY, result,  ExprToRecieve, BUFSIZE)) 
			   {
       			          if (InstantExpr((const char *)ExprToSend,EXPR_ANY,result,ExprToRecieve,BUFSIZE)) 	
				     {
         		                    printf("TA Set Spec:  %s\n\n",ExprToSend);
       			             }
   			   } 
			else {}
		    }
		    
	        for (int kk=0;kk<MAXWORDS;kk++) 
		    {
		        sprintf(ExprToSend, "'%d' -> Row_SID",  ((Word[kk] >> 6 ) & 0x0000003f)  );			
   		        if (InstantExpr(ExprToSend, EXPR_ANY, result,  ExprToRecieve, BUFSIZE)) 
		           {
       			          if (InstantExpr((const char *)ExprToSend,EXPR_ANY,result,ExprToRecieve,BUFSIZE)) 	
				     {
         		                    printf("TA Set Spec:  %s\n\n",ExprToSend);
       				     }
   		           } 
		        else {}
		    }
			  
		for (int ll=0;ll<MAXWORDS;ll++) 
		    {
	                sprintf(ExprToSend, "'%d' -> REPAIR_SID",  ((Word[ll] >> 18 ) & 0x00000001)  );
			if (InstantExpr(ExprToSend, EXPR_ANY, result,  ExprToRecieve, BUFSIZE)) 
			   {
			          if (InstantExpr((const char *)ExprToSend,EXPR_ANY,result,ExprToRecieve,BUFSIZE))        
				     {
		                            printf("TA Set Spec:  %s\n\n",ExprToSend);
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
		                            printf("TA Set Spec:  %s\n\n",ExprToSend);
			             }
			   } 
		        else {}
		    }
			  
             }       
	  
   	     if ( Serial_type == 4 && Status == 0 ) {
  		
             }
	  
              //**************************** If Serial ID Fails *****************************************
	 
   	     if ( Serial_type == 2 && Status == 1 ) {
		sprintf(ExprToSend, "'8888888' -> Lot_SID" );
   		if (InstantExpr(ExprToSend, EXPR_ANY, result,  ExprToRecieve, BUFSIZE)) 
		   {
       			if (InstantExpr((const char *)ExprToSend,EXPR_ANY,result,ExprToRecieve,BUFSIZE)) 	
			   {
         		        printf("TA Set Spec:  %s\n\n",ExprToSend);
       			   }
   		   } 
		else {}
		
              }
   	      if ( Serial_type == 3 && Status == 1 ) {
	         for (int ii=0;ii<MAXWORDS;ii++) 
		     {
		          sprintf(ExprToSend, "'88' -> Wafer_SID" );
   		          if (InstantExpr(ExprToSend, EXPR_ANY, result,  ExprToRecieve, BUFSIZE)) 
			     {
       			          if (InstantExpr((const char *)ExprToSend,EXPR_ANY,result,ExprToRecieve,BUFSIZE)) 	
				     {
         		                  printf("TA Set Spec:  %s\n\n",ExprToSend);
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
         		                  printf("TA Set Spec:  %s\n\n",ExprToSend);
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
         		                  printf("TA Set Spec:  %s\n\n",ExprToSend);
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
		                          printf("TA Set Spec:  %s\n\n",ExprToSend);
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
		                          printf("TA Set Spec:  %s\n\n",ExprToSend);
				     }
			     } 
		          else {}
		     }
			  
	      }       
   	      if ( Serial_type == 4 && Status == 1 ) {
  		
              }	  

	}
	
//	void DecTW_Store( int32 Serial_Row) {
//	
//	     char buff[BUFSIZE];
//   	     char ExprToSend[BUFSIZE];
//	     char ExprToRecieve[BUFSIZE];
//   	     double result;
//	     
//	     
//		fprintf(stdout,"\tValue to store in Global Spec: %d", (Word[Serial_Row] & 0x007fffff));
//		
//   		if ( Serial_Row == 0 ) {
//		sprintf(ExprToSend, "'%d' -> Lot_SID",   (Word[Serial_Row] & 0x007fffff ) );
//   		if (InstantExpr(ExprToSend, EXPR_ANY, result,  ExprToRecieve, BUFSIZE)) 
//				{
//       			if (InstantExpr((const char *)ExprToSend,EXPR_ANY,result,ExprToRecieve,BUFSIZE)) 	
//					{
//         		 printf("TA Set Spec:  %s\n\n",ExprToSend);
//       					}
//   				} 
//			else {}
//		
//		}// Serial ID row 0
//   		if ( Serial_Row == 1 ) {
//			   for (int ii=0;ii<MAXWORDS;ii++) 
//			   {
//		sprintf(ExprToSend, "'%d' -> Wafer_SID",  ((Word[ii] >> 1 ) & 0x0000001f ) );
//				
//				
//   		if (InstantExpr(ExprToSend, EXPR_ANY, result,  ExprToRecieve, BUFSIZE)) 
//				{
//       			if (InstantExpr((const char *)ExprToSend,EXPR_ANY,result,ExprToRecieve,BUFSIZE)) 	
//					{
//         		 printf("TA Set Spec:  %s\n\n",ExprToSend);
//       					}
//   				} 
//			else {}
//			  }
//			
//			   for (int jj=0;jj<MAXWORDS;jj++) 
//			   {
//			
//		sprintf(ExprToSend, "'%d' -> Col_SID",  ((Word[jj] >> 12 ) & 0x0000003f ) );
//  		if (InstantExpr(ExprToSend, EXPR_ANY, result,  ExprToRecieve, BUFSIZE)) 
//				{
//       			if (InstantExpr((const char *)ExprToSend,EXPR_ANY,result,ExprToRecieve,BUFSIZE)) 	
//					{
//         		 printf("TA Set Spec:  %s\n\n",ExprToSend);
//       					}
//   				} 
//			else {}
//			}
//			
//			   for (int kk=0;kk<MAXWORDS;kk++) 
//			   {
//		sprintf(ExprToSend, "'%d' -> Row_SID",  ((Word[kk] >> 6 ) & 0x0000003f)  );
//				
//				
//   		if (InstantExpr(ExprToSend, EXPR_ANY, result,  ExprToRecieve, BUFSIZE)) 
//				{
//       			if (InstantExpr((const char *)ExprToSend,EXPR_ANY,result,ExprToRecieve,BUFSIZE)) 	
//					{
//         		 printf("TA Set Spec:  %s\n\n",ExprToSend);
//       					}
//   				} 
//			else {}
//			  }
//			  
//			   for (int ll=0;ll<MAXWORDS;ll++) 
//			   {
//		sprintf(ExprToSend, "'%d' -> REPAIR_SID",  ((Word[ll] >> 18 ) & 0x00000001)  );
//				
//				
//   		if (InstantExpr(ExprToSend, EXPR_ANY, result,  ExprToRecieve, BUFSIZE)) 
//				{
//       			if (InstantExpr((const char *)ExprToSend,EXPR_ANY,result,ExprToRecieve,BUFSIZE)) 	
//					{
//         		 printf("TA Set Spec:  %s\n\n",ExprToSend);
//       					}
//   				} 
//			else {}
//			  }
//			  
//			   for (int mm=0;mm<MAXWORDS;mm++) 
//			   {
//		sprintf(ExprToSend, "'%d' -> FAB_PROC_SID",  ((Word[mm] >> 19 ) & 0x0000000f)  );
//				
//				
//   		if (InstantExpr(ExprToSend, EXPR_ANY, result,  ExprToRecieve, BUFSIZE)) 
//				{
//       			if (InstantExpr((const char *)ExprToSend,EXPR_ANY,result,ExprToRecieve,BUFSIZE)) 	
//					{
//         		 printf("TA Set Spec:  %s\n\n",ExprToSend);
//       					}
//   				} 
//			else {}
//			  }
//			  
//	  } // Serial ID row 1
//	  
//   		if ( Serial_Row == 2 ) {
//		
//		}// Serial ID row 2
//	  
//	}
		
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
       int ii;
       
	   for (ii=0;ii<MAXWORDS;ii++) {
	   other[MAXWORDS-ii-1]=0;
	     for (int jj=0;jj<32;jj++) 
		other[MAXWORDS-ii-1] |= (((Word[ii] >> jj) & 0x00000001) << (31-jj));
	   }
	   for (ii=0;ii<MAXWORDS;ii++)
             Word[ii]=other[ii];
	}
};
     
extern evS_RedundancyContainer RedundancyInfo;
//------------------------------------------------------------------------------

boolean UpdateGlobSpec(char * Spec, int value) {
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

int32 ReadGlobSpec(char * Flag, int value) {
   char ExprToRecieve[BUFSIZE];
//   char tempstorage[BUFSIZE];    /* defined but not used */
   double result;
   value;    /* defined but not used */

   if (InstantExpr((const char *)Flag, EXPR_INTEGER, result,  ExprToRecieve, BUFSIZE)) {
       //  strcpy (value, ExprToRecieve);
        return result;
   }
   else return -1.0;
}
  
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
	for (int ii = 0; ii < 4; ii++) tmpint |= (vec[ii] &0x000000ff) << ((3-ii)*8);
}
void split8vecs(int32 *vec, int32 &tmpint) {
	for (int ii = 0; ii < 8; ii++) vec[ii] = (tmpint >> (ii*4)) & 0x0000000f;
}
void join8vecs(int32 *vec, int32 &tmpint) {
	tmpint = 0;
	for (int ii = 0; ii < 8; ii++) tmpint |= (vec[ii] &0x0000000f) << (ii*4);
}



int32 Offsetvalue(int Instance, EfuseThreads ThreadToUpdate ){

        Instance; 
        
#if defined (VX4)

	
        //Get needed info about the pattern
        char LocalErrStr[2048];  
        int RowInThread = 0;
	int32 MyPatternOffset, PatternSize, PatternCount;
//	int32 labelAddrInPattern,labelCountInPattern,labelCountInThread;  /* defined but not used */
	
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

/* alternative way of getting cpm offset address by read SQS register

        int32 *error_flag = NULL;

	boolean result = RunPat(ThreadToUpdate,TRUE,0);

	if (!result) {
	EVm_error("TIEfuseRepair_Panther::ERROR - Running the Efuse Pattern\n", __FILE__, __LINE__);
	return (tm_rslt)FAIL;
	}
       //Read the Pattern Offset to thread
	int32 MyPatternOffset;


	unsigned32 CacheSQST = evReg.Read (SQST, 0); //Sequnce table start.
	unsigned32 CacheSQSTOP = evReg.Read (SQSTOP, 0); //Sequence table end

	//Parse User's Sequence Table. Find the Starting and stopping address of the first CPM 
	//Pattern in the table.
	boolean ReachedEndofSeqT = FALSE; 
	unsigned32 CPMStartAddr = 0; 
	unsigned32 CPMStopAddr = 0; 
	for ( int addr = CacheSQST; ((addr <= CacheSQSTOP) || ReachedEndofSeqT); addr++) {

	      //Point to an entry in the current sequence table, and get the entry type
	      evReg.Write(DPASTR, 0, addr); //DPM Pointer
	      unsigned32 SQSOData = evReg.Read (SQSO, 0); //Contains Entry Type + DPM Stop address
	      unsigned32 SQSOType = SQSOData & EVP_SEQ_TYPE_MASK ; // Filter out only Entry Type

	      //If the pattern is a CPM pattern, get the start and stop address of the pattern
	      if (SQSOType == EVP_SEQ_CPM_PAT) ) { 
	           CPMStartAddr = (evReg.Read (SQCN, 0) & EVP_SEQ_CPM_MASK); 
	           CPMStopAddr = ((evReg.Read (SQCN, 0) >> 16 )& EVP_SEQ_CPM_MASK);
	           ReachedEndofSeqT = TRUE; 
	      }
	} //Parsing through User's Sequence Table for KAL and Logfail Pattern. 
*/

	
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

	return(MyPatternOffset);
}



void UpdateWriteImage(FuseImage &Image_golden, FuseImage &Image_read, FuseImage &Image_write) {
// int result[32],gold[32],read[32];   /* gold and read defined but not used */
int result[32];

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
int32 mask = (int32)((pow((float)2,(float)(End_val-Start_val))-1));
int32 imgword;

     for (imgword = 0  ; imgword < MAXWORDS  ; imgword++) {
         if (((Image_golden.Word[imgword]&mask) ^ (Image.Word[imgword]&mask)) == 0){ 
		 cmp_result[imgword] = 0;
	 }
         else {
		 cmp_result[imgword] = 1; 
	      }
      }
      for (imgword = 0; imgword < MAXWORDS; imgword++) result |= (cmp_result[imgword] &0x00000001) << (imgword);
}


boolean  UpdateVectors(FuseImage &Image, int32 Instance, EfuseThreads ThreadToUpdate, int ReferenceVector, 
                       int FirstLabel, int32 PatternOffset, EV_Pgid row_pins, int32 selected_vec, int32 Wordcnt ) {

   int32 *error_flag = NULL;
   int32 PatternPointer;
   int32 tmpint1, tmpint2;
   int32 vec[4];
   int32 ones_vec, zeros_vec;
   ThreadToUpdate;
   PatternPointer;
   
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
	   EVm_error("TIEfuseRepair_Panther::ERROR - Writing Address for First Four Input Vector", __FILE__, __LINE__);          return FALSE;
         }

        int32 ImageToWritePtr =0;
        if (DEBUG) printf("Variable dump PatternPointer = %d tmpint1= %d tmpint2 = %d Instance = %d FirstLabel =%d PatternOffset =%d  vec(0) = %d vec(2) = %d \n", PatternPointer, tmpint1, tmpint2, Instance, FirstLabel, PatternOffset, vec[0], vec[2]);
	for (int32 imgword = 0  ; imgword < Wordcnt  ; imgword++) { 
	   int32 ImageToWrite = zeros_vec; 
//           int32 kkim1; int32 kkm2;    /* defined but not used */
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
	   EVm_error("TIEfuseRepair_Panther::ERROR - Writing Address for First Four Input Vector", __FILE__, __LINE__);          return FALSE;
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


boolean ReadDieId(FuseImage &Image, EfuseThreads ReadThread, int FirstVector, evc_Pgid out_pins, int32 Array_loc) {
   int32 *error_flag = NULL;
//   char ErrString[BUFSIZE];  /* defined but not used */
   int32 PatternPointer;
   int32 vec[8];
   int32 numofpins=out_pins.NumPins();
   Array_loc;
   vec;
   PatternPointer;   /* defined but not used in VX4 */
         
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
						    

//**************************************************************************
//**************************************************************************


void L2TagRoutine(int32 L2TagBlockid, int32 L2TagSoln, EV_RedunSolType L2TagType, int32 L2TagSolnvalue, int32 NumberCols, int32 NumberRows, FuseImage &L2TagImage, boolean L2TagDEB){

//  According to Panther Row Repair Document for L2Tag
//  Bit Assignment                      |       Description of Data Bits
//  19,18,7                             |       Select 1 of 8 registers
//  17                                  |       row repair =0, Col repair =1
//  16:15				|	Way0 00    
// 					|	Way1 01
// 					|	Way2 10
// 					|	Way3 11
//  14:12				| 	Not used
//  11                                  |       Large Block (TOP=0 / BOT=1)
//  10:9                                |       Sub-block 0   00
//                                      |       sub-block 1   01
//                                      |       sub-block 2   10
//                                      |       sub-block 3   11
//  8                                   |       Not used
//  6:0					|	Defective World line

//  According to Panther Col Repair Document for L2Tag
//  Bit Assignment                      |       Description of Data Bits
//  19,18                               |       Not used
//  17                                  |       row repair =0, Col repair =1
//  16:15				|	Way0 00    
// 					|	Way1 01
// 					|	Way2 10
// 					|	Way3 11
//  14:12				| 	Not used
//  11                                  |       Large Block (TOP=0 / BOT=1)
//  10:9                                |       Sub-block 0   00
//                                      |       sub-block 1   01
//                                      |       sub-block 2   10
//                                      |       sub-block 3   11
//  8                                   |       Left array = 0 , Right array = 1
//  7                                   |       Even col = 0 , Odd col = 1
//  6                                   |       0= replace either left or right based on bit#8
//                                      |       1= replace the same row on both left and right
//  5:2					|	Defective World line
//  1:0                                 |       defective column with LSB deleted (which moved to bit#7)

             int32 bitpos = 0;
             int32 L2TagValue =0;
             int32 L2TagRowCol = 0;
	     int32 L2TagBlk = 0;
             int32 L2TagWay = 0;
             int32 L2TagLargeBlock_TB = 0;
             int32 L2TagSubBlk = 0;
             int32 L2TagAddress = 0;
             int32 tmp = 0;
             int32 tmp_bit19 = 0;
             int32 tmp_bit18 = 0;
             int32 tmp_bit17 = 0;
             int32 tmp_bit16 = 0;
             int32 tmp_bit15 = 0;
             int32 tmp_bit10 = 0;
             int32 tmp_bit9 = 0;
             int32 tmp_bit8 = 0;
             int32 tmp_bit7 = 0;
             int32 tmp_bit6 = 0;
             int32 tmp_bit5_2 = 0;
             int32 tmp_bit1 = 0;
             int32 tmp_bit0 = 0;
 	     int32 tmp_reverse = 0;
 	     int32 tmp_col = 0;
             int32 sub_tmp_blk = 0;
             int32 sub_tmp_col = 0;
	     
	     
   	     char Bank_TB_String[BUFSIZE];
   	     char Way_String[BUFSIZE];
   	        double result;
   	        char ExprToSend[BUFSIZE];
	        char ExprToRecieve[BUFSIZE];
//	        char buff[BUFSIZE];      /* defined but not used */
	        char spec[BUFSIZE];
	        int32 value;     	  
	        int bit;
	     

             switch(L2TagType){
                case EVM_RowSoln:		

                          L2TagRowCol=0;                                       // Bit 17

                          L2TagBlk =  (L2TagSolnvalue / NumberRows);
                          if ((L2TagBlk == 0) || (L2TagBlk == 4) || (L2TagBlk == 8) || (L2TagBlk == 12) || (L2TagBlk == 16) || (L2TagBlk == 20) || (L2TagBlk ==24) || (L2TagBlk == 28)) {
	                       tmp_bit16 = 1 ;                                   // Bit 16
		               tmp_bit15 = 1 ;                                   // Bit 15
		               L2TagWay = 3 ;
	                  }
	                  if ((L2TagBlk == 1) || (L2TagBlk == 5) || (L2TagBlk == 9) || (L2TagBlk == 13) || (L2TagBlk == 17) || (L2TagBlk == 21) || (L2TagBlk ==25) || (L2TagBlk == 29)) {
		               tmp_bit16 = 1 ;                                   // Bit 16
		               tmp_bit15 = 0 ;                                   // Bit 15
		               L2TagWay = 2 ;
	                  }
	                  if ((L2TagBlk == 2) || (L2TagBlk == 6) || (L2TagBlk == 10) || (L2TagBlk == 14) || (L2TagBlk == 18) || (L2TagBlk == 22) || (L2TagBlk ==26) || (L2TagBlk == 30)) {
		               tmp_bit16 = 0 ;                                   // Bit 16
		               tmp_bit15 = 0 ;                                   // Bit 15
		               L2TagWay = 0 ;
	                  }
	                  if ((L2TagBlk == 3) || (L2TagBlk == 7) || (L2TagBlk == 11) || (L2TagBlk == 15) || (L2TagBlk == 19) || (L2TagBlk == 23) || (L2TagBlk ==27) || (L2TagBlk == 31)) {
	                       tmp_bit16 = 0 ;                                   // Bit 16
	                       tmp_bit15 = 1 ;                                   // Bit 15
		               L2TagWay = 1 ;
	                  }
		     
 	                  if ((L2TagBlk >=  0) && (L2TagBlk <= 15))   L2TagLargeBlock_TB = 0 ;     // Bit 11
	                  if ((L2TagBlk >= 16) && (L2TagBlk <= 31))   L2TagLargeBlock_TB = 1 ;     // Bit 11
	     
                          if (((L2TagBlk >= 0) && (L2TagBlk <= 3))   || ((L2TagBlk >= 16) && (L2TagBlk <= 19))) {
	                       tmp_bit10 = 0 ;                                   // Bit 10
		               tmp_bit9 = 0 ;                                    // Bit 9
		               L2TagSubBlk = 0 ;
	                  }	     
                          if (((L2TagBlk >= 4) && (L2TagBlk <= 7))   || ((L2TagBlk >= 20) && (L2TagBlk <= 23))) {
	                       tmp_bit10 = 0 ;                                   // Bit 10
		               tmp_bit9 = 1 ;                                    // Bit 9
		               L2TagSubBlk = 1 ;
	                  }
                          if (((L2TagBlk >= 8) && (L2TagBlk <= 11))  || ((L2TagBlk >= 24) && (L2TagBlk <= 27))) {
	                       tmp_bit10 = 1 ;                                   // Bit 10
		               tmp_bit9 = 0 ;                                    // Bit 9
		               L2TagSubBlk = 2 ;
	                  }
                          if (((L2TagBlk >= 12) && (L2TagBlk <= 15)) || ((L2TagBlk >= 28) && (L2TagBlk <= 31))) {
	                       tmp_bit10 = 1 ;                                   // Bit 10
		               tmp_bit9 = 1 ;                                    // Bit 9
		               L2TagSubBlk = 3 ;
	                  }
 			  
                          if ( ((L2TagBlk >= 0) && (L2TagBlk <= 3)) || ((L2TagBlk >=  8) && (L2TagBlk <= 11)) || ((L2TagBlk >= 16) && (L2TagBlk <= 19)) || ((L2TagBlk >= 24) && (L2TagBlk <= 27)) ) {	
			         tmp_reverse = (L2TagSolnvalue % NumberRows) ;
 			         L2TagValue =  ((tmp_reverse & 0x7F) ^ 0x7F);  // Bit 6:0
		          }
			  
                          if ( ((L2TagBlk >= 4) && (L2TagBlk <= 7)) || ((L2TagBlk >= 12) && (L2TagBlk <= 15)) || ((L2TagBlk >= 20) && (L2TagBlk <= 23)) || ((L2TagBlk >= 28) && (L2TagBlk <= 31)) ) {	
			         tmp_reverse = (L2TagSolnvalue % NumberRows) ;
 			         L2TagValue =  (tmp_reverse & 0x7F);          // Bit 6:0
		          }

 
		//###########################################################
		//                  L2Tag Reg Address (1 of 8)
		//###########################################################

 

		if ( L2TagLargeBlock_TB == 0) { sprintf(Bank_TB_String, "T" ); }
		if ( L2TagLargeBlock_TB == 1) { sprintf(Bank_TB_String, "B" ); }
		if ( L2TagWay == 0) { sprintf(Way_String, "0" ); }
		if ( L2TagWay == 1) { sprintf(Way_String, "1" ); }
		if ( L2TagWay == 2) { sprintf(Way_String, "2" ); }
		if ( L2TagWay == 3) { sprintf(Way_String, "3" ); }



   		sprintf(spec, "L2Tag_Way%d_%s_Reg",L2TagWay,Bank_TB_String);
   
     		if (InstantExpr((const char *)spec, EXPR_INTEGER, result,  ExprToRecieve, BUFSIZE)) 
 		printf("hai Spec Array:  %d ",result);
		result++;
		value = result;
   		sprintf(ExprToSend, "%d->%s",value,spec);

   		if (L2TagDEB) fprintf(stderr, "UpdateSpec: Attempting to set %s = %d\n",spec,value);

   		if (InstantExpr((const char *)spec, EXPR_INTEGER, result,  ExprToRecieve, BUFSIZE)) {
       			if (InstantExpr((const char *)ExprToSend,EXPR_INTEGER,result,ExprToRecieve,BUFSIZE)) {
       
          		      printf("Set Spec:  %s\n\n",ExprToSend);
       			}
   		} else {
       			if (L2TagDEB) printf("****WARNING:following spec is not declared: %s\n",result);
  		}
		//###########################################################
		//                  END
		//###########################################################
		 
		 
				tmp_bit19 = ( value & 0x04 ) ;	// Bit 19
				tmp_bit18 = ( value & 0x02 );	// Bit 18
				tmp_bit7  = ( value & 0x01 );	// Bit 7

                          if (L2TagAddress > -1) {  //Minus one indicates no data to program,
                          	for (bit=0  ; bit < 7 ; bit++) {
                           	   	tmp = (L2TagValue >> bit) & 0x00000001;
          				if (tmp) L2TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
      		          	}
              		  	bitpos = 7;
                          	for (bit=0  ; bit < 1 ; bit++) {
                          	   	tmp = tmp_bit7;
          				if (tmp) L2TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
      		          	}
               		  	bitpos = 9;
      			  	for (bit=0 ; bit < 2; bit ++){
                           	   	tmp = (L2TagSubBlk >> bit) & 0x00000001;
          				if (tmp) L2TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
               		  	bitpos = 11;
      			  	for (bit=0 ; bit < 1; bit ++){
         				tmp = L2TagLargeBlock_TB;
         				if (tmp) L2TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
               		  	bitpos = 15;
      			  	for (bit=0 ; bit < 2; bit ++){
         				tmp = (L2TagWay >> bit) & 0x00000001;
         				if (tmp) L2TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
               		  	bitpos = 17;
      			  	for (bit=0 ; bit < 1; bit ++){
         				tmp = L2TagRowCol;
         				if (tmp) L2TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
				
               		  	bitpos = 18;
      			  	for (bit=0 ; bit < 1; bit ++){
         				tmp = tmp_bit18;
         				if (tmp) L2TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
               		  	bitpos = 19;
      			  	for (bit=0 ; bit < 1; bit ++){
         				tmp = tmp_bit19;
         				if (tmp) L2TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
  	      	         	bitpos = 23;
      			 	for (bit=0 ; bit < 5; bit ++){
             				tmp = (L2TagBlockid >> bit) & 0x00000001;
         				if (tmp) L2TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32); 
         				bitpos++;
			 	}
                          }  // Valid Data
  
                          if (L2TagDEB) {
                               printf("DEBUG L2Tag  : SolnNumber  RowCol      Way       LargeBlk_Top_Bot   SubBlock      Solution    %s \n",spec);
                               printf("DEBUG L2Tag  :   %d           %d         %d             %d                %d             %d          %d \n", L2TagSoln, L2TagRowCol, L2TagWay, L2TagLargeBlock_TB, L2TagSubBlk, L2TagValue, value);
		          }
 
       			  break;
                case EVM_ColSoln:
                          L2TagRowCol=1;                                       // Bit 17
			  
                          L2TagBlk =  (L2TagSolnvalue / NumberCols); // L2TagBlk is range 0 - 31			  
			  
                          if ((L2TagBlk == 0) || (L2TagBlk == 4) || (L2TagBlk == 8) || (L2TagBlk == 12) || (L2TagBlk == 16) || (L2TagBlk == 20) || (L2TagBlk ==24) || (L2TagBlk == 28)) {
	                       tmp_bit16 = 1 ;                                   // Bit 16
		               tmp_bit15 = 1 ;                                   // Bit 15
		               L2TagWay = 3 ;
	                  }
	                  if ((L2TagBlk == 1) || (L2TagBlk == 5) || (L2TagBlk == 9) || (L2TagBlk == 13) || (L2TagBlk == 17) || (L2TagBlk == 21) || (L2TagBlk ==25) || (L2TagBlk == 29)) {
		               tmp_bit16 = 1 ;                                   // Bit 16
		               tmp_bit15 = 0 ;                                   // Bit 15
		               L2TagWay = 2 ;
	                  }
	                  if ((L2TagBlk == 2) || (L2TagBlk == 6) || (L2TagBlk == 10) || (L2TagBlk == 14) || (L2TagBlk == 18) || (L2TagBlk == 22) || (L2TagBlk ==26) || (L2TagBlk == 30)) {
		               tmp_bit16 = 0 ;                                   // Bit 16
		               tmp_bit15 = 0 ;                                   // Bit 15
		               L2TagWay = 0 ;
	                  }
	                  if ((L2TagBlk == 3) || (L2TagBlk == 7) || (L2TagBlk == 11) || (L2TagBlk == 15) || (L2TagBlk == 19) || (L2TagBlk == 23) || (L2TagBlk ==27) || (L2TagBlk == 31)) {
	                       tmp_bit16 = 0 ;                                   // Bit 16
	                       tmp_bit15 = 1 ;                                   // Bit 15
		               L2TagWay = 1 ;
	                  }

	                  if ((L2TagBlk >=  0) && (L2TagBlk <= 15))   L2TagLargeBlock_TB = 0 ;     // Bit 11
	                  if ((L2TagBlk >= 16) && (L2TagBlk <= 31))   L2TagLargeBlock_TB = 1 ;     // Bit 11
			  
			  
                          if (((L2TagBlk >= 0) && (L2TagBlk <= 3))   || ((L2TagBlk >= 16) && (L2TagBlk <= 19))) {
	                       tmp_bit10 = 0 ;                                   // Bit 10
		               tmp_bit9 = 0 ;                                    // Bit 9
		               L2TagSubBlk = 0 ;
	                  }	     
                          if (((L2TagBlk >= 4) && (L2TagBlk <= 7))   || ((L2TagBlk >= 20) && (L2TagBlk <= 23))) {
	                       tmp_bit10 = 0 ;                                   // Bit 10
		               tmp_bit9 = 1 ;                                    // Bit 9
		               L2TagSubBlk = 1 ;
	                  }
                          if (((L2TagBlk >= 8) && (L2TagBlk <= 11))  || ((L2TagBlk >= 24) && (L2TagBlk <= 27))) {
	                       tmp_bit10 = 1 ;                                   // Bit 10
		               tmp_bit9 = 0 ;                                    // Bit 9
		               L2TagSubBlk = 2 ;
	                  }
                          if (((L2TagBlk >= 12) && (L2TagBlk <= 15)) || ((L2TagBlk >= 28) && (L2TagBlk <= 31))) {
	                       tmp_bit10 = 1 ;                                   // Bit 10
		               tmp_bit9 = 1 ;                                    // Bit 9
		               L2TagSubBlk = 3 ;
	                  }
 
                          tmp_col =  (L2TagSolnvalue % NumberCols);   // tmp_col is ranging between 0 - 239
                          sub_tmp_blk = (tmp_col / 8)	;              // sub_tmp_blk is range 0 - 29
                          sub_tmp_col = (tmp_col % 8) ;              // sub_tmp_col is range 0 - 7
 
                          if ((L2TagWay == 2) || (L2TagWay ==3))  {
			      if (tmp_col >= 0   && tmp_col <= 119)  tmp_bit8 = 0 ;    // Bit 8
			      if (tmp_col >= 120 && tmp_col <= 239)  tmp_bit8 = 1 ;
   	                  }
			  
                          if ((L2TagWay == 0) || (L2TagWay ==1))  {
			      if (tmp_col >= 0   && tmp_col <= 119)  tmp_bit8 = 1 ;    // Bit 8
			      if (tmp_col >= 120 && tmp_col <= 239)  tmp_bit8 = 0 ;
 	                  }
			  
  			  if (sub_tmp_blk >= 0  && sub_tmp_blk <= 14) {
			      if (((sub_tmp_col & 0x7) ^ 0x7) % 2)  tmp_bit7 = 1 ;      // Bit 7
			      else                                   tmp_bit7 = 0 ;
			      tmp_bit1 = ((((sub_tmp_col & 0x7) ^ 0x7) & 0x4)>>2) ;     // Bit 1	
			      tmp_bit0 = ((((sub_tmp_col & 0x7) ^ 0x7) & 0x2)>>1) ;     // Bit 0		
  			  }

			  if (sub_tmp_blk >= 15 && sub_tmp_blk <= 29) {
			      if (sub_tmp_col % 2)  tmp_bit7 = 1 ;                      // Bit 7
		              else                   tmp_bit7 = 0 ;
			      tmp_bit1 = ((sub_tmp_col & 0x4)>>2) ;                     // Bit 1		
			      tmp_bit0 = ((sub_tmp_col & 0x2)>>1) ; 			  // Bit 0      
			  }

                          tmp_bit6 = 0 ;                                                 // Bit 6
 
 			  if (sub_tmp_blk == 14 || sub_tmp_blk == 15)   tmp_bit5_2 = 0  ;   // Bit 5:2
			  if (sub_tmp_blk == 13 || sub_tmp_blk == 16)   tmp_bit5_2 = 1  ;   // Bit 5:2
			  if (sub_tmp_blk == 12 || sub_tmp_blk == 17)   tmp_bit5_2 = 2  ;   // Bit 5:2
			  if (sub_tmp_blk == 11 || sub_tmp_blk == 18)   tmp_bit5_2 = 3  ;   // Bit 5:2
			  if (sub_tmp_blk == 10 || sub_tmp_blk == 19)   tmp_bit5_2 = 4  ;   // Bit 5:2
			  if (sub_tmp_blk ==  9 || sub_tmp_blk == 20)   tmp_bit5_2 = 5  ;   // Bit 5:2
			  if (sub_tmp_blk ==  8 || sub_tmp_blk == 21)   tmp_bit5_2 = 6  ;   // Bit 5:2
			  if (sub_tmp_blk ==  7 || sub_tmp_blk == 22)   tmp_bit5_2 = 7  ;   // Bit 5:2
			  if (sub_tmp_blk ==  6 || sub_tmp_blk == 23)   tmp_bit5_2 = 8  ;   // Bit 5:2
			  if (sub_tmp_blk ==  5 || sub_tmp_blk == 24)   tmp_bit5_2 = 9  ;   // Bit 5:2
			  if (sub_tmp_blk ==  4 || sub_tmp_blk == 25)   tmp_bit5_2 = 10 ;   // Bit 5:2
			  if (sub_tmp_blk ==  3 || sub_tmp_blk == 26)   tmp_bit5_2 = 11 ;   // Bit 5:2
			  if (sub_tmp_blk ==  2 || sub_tmp_blk == 27)   tmp_bit5_2 = 12 ;   // Bit 5:2
			  if (sub_tmp_blk ==  1 || sub_tmp_blk == 28)   tmp_bit5_2 = 13 ;   // Bit 5:2
			  if (sub_tmp_blk ==  0 || sub_tmp_blk == 29)   tmp_bit5_2 = 14 ;   // Bit 5:2
 			  
			  L2TagValue = ((tmp_bit5_2 * 4) + (tmp_bit1 * 2) + (tmp_bit0 * 1)) ; // Combined bit 5:0

                          if (L2TagAddress > -1) {  //Minus one indicates no data to program,
                          	for (bit=0  ; bit < 6 ; bit++) {
                           	   	tmp = (L2TagValue >> bit) & 0x00000001;
          				if (tmp) L2TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
      		          	}
              		  	bitpos = 6;
                          	for (bit=0  ; bit < 1 ; bit++) {
                          	   	tmp = tmp_bit6;
          				if (tmp) L2TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
      		          	}
              		  	bitpos = 7;
      			  	for (bit=0 ; bit < 1; bit ++){
         				tmp = tmp_bit7;
         				if (tmp) L2TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
              		  	bitpos = 8;
      			  	for (bit=0 ; bit < 1; bit ++){
         				tmp = tmp_bit8;
         				if (tmp) L2TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
              		  	bitpos = 9;
      			  	for (bit=0 ; bit < 2; bit ++){
         				tmp = (L2TagSubBlk >> bit) & 0x00000001;
         				if (tmp) L2TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
              		  	bitpos = 11;
      			  	for (bit=0 ; bit < 1; bit ++){
         				tmp = L2TagLargeBlock_TB;
         				if (tmp) L2TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
               		  	bitpos = 15;
      			  	for (bit=0 ; bit < 2; bit ++){
         				tmp = (L2TagWay >> bit) & 0x00000001;
         				if (tmp) L2TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
               		  	bitpos = 17;
      			  	for (bit=0 ; bit < 1; bit ++){
         				tmp = L2TagRowCol;
         				if (tmp) L2TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
 	      	         	bitpos = 23;
      			 	for (bit=0 ; bit < 5; bit ++){
             				tmp = (L2TagBlockid >> bit) & 0x00000001;
         				if (tmp) L2TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32); 
         				bitpos++;
			 	}
                          }  // Valid Data
  
                          if (L2TagDEB) {
                               printf("DEBUG L2Tag  : SolnNumber  RowCol   Way     LargeBlk_TB   SubBlock   SubBlock_LR   All_col_replace   Solution   Current_Register \n");
                               printf("DEBUG L2Tag  :   %d         %d         %d           %d          %d          %d            %d                 %d           \n", L2TagSoln, L2TagRowCol, L2TagWay, L2TagLargeBlock_TB, L2TagSubBlk, tmp_bit8, tmp_bit6 , L2TagValue);
		          }
       			  break;
             }
 
}   // L2TagSol Image Create

//**************************************************************************
//**************************************************************************
//**************************************************************************


void SerialRoutine(int32 id_abc, FuseImage &SerialImage){

char buffer[BUFSIZE];
char WaferID[BUFSIZE];
int32 bitpos =0;
int32 tmp;
int xcoord;
int ycoord;
int xcoord_mod;
int ycoord_mod;
static char *Fabcode, *LotNum, *Wafer;        // , *Chksum; 
// int fablot,wafer,x,y,FabProcess,fabcode;   /* variables x, y are defined but not used */
int fablot,wafer,FabProcess,fabcode;


/* added the EVt_Connected so that the program will not crash - JOHN 10/21/04 */ 


if (EVt_CONNECTED_TO_TESTER) {
  if (EV_CURTP->GetWaferId() != NULL )  {
               strcpy(WaferID, EV_CURTP->GetWaferId());
               printf("\n the value of Getwafer ID == : %s \n", WaferID);
  } else {
            strcpy(WaferID,"D-88888888-88-F8");
            printf("\n PROBER IS NOT CONNECTED or Communicating: SET DEFAULT VALUES\n");
 }
}
else {
   
	 strcpy(WaferID,"D-9999999-99-F9");
}

	 strstr(WaferID, "-");
         strcpy(buffer, WaferID);
	 Fabcode = strtok(buffer,"-"); //Get pointers 
	 LotNum = strtok(NULL,"-");
	 Wafer = strtok(NULL,"-");
	 // Chksum = strtok(NULL,"-");
         fabcode = atoi(Fabcode);
         fablot = atoi(LotNum);
         fabcode = 0;  //   Aug 22 2005 Hai added for DMOS6 fadid equal 6 and for KFAB fabid equal 0
	 wafer = atoi(Wafer);
	 FabProcess =0;                      // atoi(Chksum);
	 int32 repair=1;
	 int32 Validbit=1;
   	 xcoord = EV_CURTP->GetWaferXCoord();
   	 ycoord = EV_CURTP->GetWaferYCoord();

printf("\n Fabcode = %d\n LotNum = %d\n Wafer = %d\n Bin= %d\n Repair= %d\n Wafer Row= %d\n Wafer Col = %d\n",fabcode,fablot,wafer,FabProcess,repair,xcoord,ycoord); 

   if ( xcoord == 10 && ycoord == 7 ) { xcoord_mod = 7; ycoord_mod = 1 ;}
   if ( xcoord == 10 && ycoord == 6 ) { xcoord_mod = 6; ycoord_mod = 1 ;}
   if ( xcoord == 10 && ycoord == 5 ) { xcoord_mod = 5; ycoord_mod = 1 ;}
   if ( xcoord == 10 && ycoord == 4 ) { xcoord_mod = 4; ycoord_mod = 1 ;}
   if ( xcoord == 10 && ycoord == 3 ) { xcoord_mod = 3; ycoord_mod = 1 ;}
   
   if ( xcoord == 9 && ycoord == 2 ) { xcoord_mod = 2; ycoord_mod = 2 ;}
   if ( xcoord == 9 && ycoord == 3 ) { xcoord_mod = 3; ycoord_mod = 2 ;}
   if ( xcoord == 9 && ycoord == 4 ) { xcoord_mod = 4; ycoord_mod = 2 ;}
   if ( xcoord == 9 && ycoord == 5 ) { xcoord_mod = 5; ycoord_mod = 2 ;}
   if ( xcoord == 9 && ycoord == 6 ) { xcoord_mod = 6; ycoord_mod = 2 ;}
   if ( xcoord == 9 && ycoord == 7 ) { xcoord_mod = 7; ycoord_mod = 2 ;}
   if ( xcoord == 9 && ycoord == 8 ) { xcoord_mod = 8; ycoord_mod = 2 ;}
   
   if ( xcoord == 8 && ycoord == 8 ) { xcoord_mod = 8; ycoord_mod = 3 ;}
   if ( xcoord == 8 && ycoord == 7 ) { xcoord_mod = 7; ycoord_mod = 3 ;}
   if ( xcoord == 8 && ycoord == 6 ) { xcoord_mod = 6; ycoord_mod = 3 ;}
   if ( xcoord == 8 && ycoord == 5 ) { xcoord_mod = 5; ycoord_mod = 3 ;}
   if ( xcoord == 8 && ycoord == 4 ) { xcoord_mod = 4; ycoord_mod = 3 ;}
   if ( xcoord == 8 && ycoord == 3 ) { xcoord_mod = 3; ycoord_mod = 3 ;}
   if ( xcoord == 8 && ycoord == 2 ) { xcoord_mod = 2; ycoord_mod = 3 ;}
   
   if ( xcoord == 7 && ycoord == 1 ) { xcoord_mod = 1; ycoord_mod = 4 ;}
   if ( xcoord == 7 && ycoord == 2 ) { xcoord_mod = 2; ycoord_mod = 4 ;}
   if ( xcoord == 7 && ycoord == 3 ) { xcoord_mod = 3; ycoord_mod = 4 ;}
   if ( xcoord == 7 && ycoord == 4 ) { xcoord_mod = 4; ycoord_mod = 4 ;}
   if ( xcoord == 7 && ycoord == 5 ) { xcoord_mod = 5; ycoord_mod = 4 ;}
   if ( xcoord == 7 && ycoord == 6 ) { xcoord_mod = 6; ycoord_mod = 4 ;}
   if ( xcoord == 7 && ycoord == 7 ) { xcoord_mod = 7; ycoord_mod = 4 ;}
   if ( xcoord == 7 && ycoord == 8 ) { xcoord_mod = 8; ycoord_mod = 4 ;}
   
   if ( xcoord == 6 && ycoord == 9 ) { xcoord_mod = 9; ycoord_mod = 5 ;}
   if ( xcoord == 6 && ycoord == 8 ) { xcoord_mod = 8; ycoord_mod = 5 ;}
   if ( xcoord == 6 && ycoord == 7 ) { xcoord_mod = 7; ycoord_mod = 5 ;}
   if ( xcoord == 6 && ycoord == 6 ) { xcoord_mod = 6; ycoord_mod = 5 ;}
   if ( xcoord == 6 && ycoord == 5 ) { xcoord_mod = 5; ycoord_mod = 5 ;}
   if ( xcoord == 6 && ycoord == 4 ) { xcoord_mod = 4; ycoord_mod = 5 ;}
   if ( xcoord == 6 && ycoord == 3 ) { xcoord_mod = 3; ycoord_mod = 5 ;}
   if ( xcoord == 6 && ycoord == 2 ) { xcoord_mod = 2; ycoord_mod = 5 ;}
   if ( xcoord == 6 && ycoord == 1 ) { xcoord_mod = 1; ycoord_mod = 5 ;}
   
   if ( xcoord == 5 && ycoord == 1 ) { xcoord_mod = 1; ycoord_mod = 6 ;}
   if ( xcoord == 5 && ycoord == 2 ) { xcoord_mod = 2; ycoord_mod = 6 ;}
   if ( xcoord == 5 && ycoord == 3 ) { xcoord_mod = 3; ycoord_mod = 6 ;}
   if ( xcoord == 5 && ycoord == 4 ) { xcoord_mod = 4; ycoord_mod = 6 ;}
   if ( xcoord == 5 && ycoord == 5 ) { xcoord_mod = 5; ycoord_mod = 6 ;}
   if ( xcoord == 5 && ycoord == 6 ) { xcoord_mod = 6; ycoord_mod = 6 ;}
   if ( xcoord == 5 && ycoord == 7 ) { xcoord_mod = 7; ycoord_mod = 6 ;}
   if ( xcoord == 5 && ycoord == 8 ) { xcoord_mod = 8; ycoord_mod = 6 ;}
   if ( xcoord == 5 && ycoord == 9 ) { xcoord_mod = 9; ycoord_mod = 6 ;}
   
   if ( xcoord == 4 && ycoord == 8 ) { xcoord_mod = 8; ycoord_mod = 7 ;}
   if ( xcoord == 4 && ycoord == 7 ) { xcoord_mod = 7; ycoord_mod = 7 ;}
   if ( xcoord == 4 && ycoord == 6 ) { xcoord_mod = 6; ycoord_mod = 7 ;}
   if ( xcoord == 4 && ycoord == 5 ) { xcoord_mod = 5; ycoord_mod = 7 ;}
   if ( xcoord == 4 && ycoord == 4 ) { xcoord_mod = 4; ycoord_mod = 7 ;}
   if ( xcoord == 4 && ycoord == 3 ) { xcoord_mod = 3; ycoord_mod = 7 ;}
   if ( xcoord == 4 && ycoord == 2 ) { xcoord_mod = 2; ycoord_mod = 7 ;}
   
   if ( xcoord == 3 && ycoord == 2 ) { xcoord_mod = 2; ycoord_mod = 8 ;}
   if ( xcoord == 3 && ycoord == 3 ) { xcoord_mod = 3; ycoord_mod = 8 ;}
   if ( xcoord == 3 && ycoord == 4 ) { xcoord_mod = 4; ycoord_mod = 8 ;}
   if ( xcoord == 3 && ycoord == 5 ) { xcoord_mod = 5; ycoord_mod = 8 ;}
   if ( xcoord == 3 && ycoord == 6 ) { xcoord_mod = 6; ycoord_mod = 8 ;}
   if ( xcoord == 3 && ycoord == 7 ) { xcoord_mod = 7; ycoord_mod = 8 ;}
   if ( xcoord == 3 && ycoord == 8 ) { xcoord_mod = 8; ycoord_mod = 8 ;}
   
   if ( xcoord == 2 && ycoord == 7 ) { xcoord_mod = 7; ycoord_mod = 9 ;}
   if ( xcoord == 2 && ycoord == 6 ) { xcoord_mod = 6; ycoord_mod = 9 ;}
   if ( xcoord == 2 && ycoord == 5 ) { xcoord_mod = 5; ycoord_mod = 9 ;}
   if ( xcoord == 2 && ycoord == 4 ) { xcoord_mod = 4; ycoord_mod = 9 ;}
   if ( xcoord == 2 && ycoord == 3 ) { xcoord_mod = 3; ycoord_mod = 9 ;}
   
   if ( xcoord == 1 && ycoord == 4 ) { xcoord_mod = 4; ycoord_mod = 10 ;}
   if ( xcoord == 1 && ycoord == 5 ) { xcoord_mod = 5; ycoord_mod = 10 ;}
   if ( xcoord == 1 && ycoord == 6 ) { xcoord_mod = 6; ycoord_mod = 10 ;}

// Just added these 4 lines and defined these 4 names in SPEC tool as SCALAR.
// Now we can keep track of lot,wafer,x,y in the microflow 
   UpdateGlobSpec("CurrentLot",fablot);
   UpdateGlobSpec("CurrentWafer",wafer); 
   UpdateGlobSpec("CurrentXcoord",xcoord_mod); 
   UpdateGlobSpec("CurrentYcoord",ycoord_mod); 
// UpdateGlobSpec("CurrentFabCode",ycoord_mod); 

	if (DEBUG) {
		 printf("\n Fabcode = %d\n LotNum = %d\n Wafer = %d\n Bin= %d\n Repair= %d\n Wafer Row= %d\n Wafer Col = %d\n Wafer Row After= %d\n Wafer Col After= %d\n",fabcode,fablot,wafer,FabProcess,repair,xcoord,ycoord,xcoord_mod,ycoord_mod ); 
	 }

        if (id_abc ==2){
      	    for (int bit=0  ; bit < 23; bit++) {
         	tmp = (fablot >> bit) & 0x00000001;
         	if (tmp) SerialImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32); 
         		bitpos++;
	    }	// for bit 0-22
	 }	// for serial_id A 
			
	if (id_abc ==3) {
        int bit;
      	    for (bit=0  ; bit < 1; bit++) {
	        tmp = ((fablot & 0x0800000) >> (bit+23)) & 0x00000001;
		if (tmp) SerialImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
			bitpos++;
	    }	// for bit 0 
	    bitpos =1;
      	    for (bit=0  ; bit < 6; bit++) {
	        tmp = (wafer >> bit) & 0x00000001;
		if (tmp) SerialImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
			bitpos++;
	    }	// for bit 1-5 
	    bitpos =6;
      	    for (bit=0  ; bit < 6; bit++) {
		tmp = (xcoord_mod >> bit) & 0x00000001;
		if (tmp) SerialImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
		         bitpos++;
	    }	// for bit 6-11 
	    bitpos =12;
      	    for (bit=0  ; bit < 6; bit++) {
		tmp = (ycoord_mod >> bit) & 0x00000001;
		if (tmp) SerialImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
			bitpos++;
	    }	// for bit 12-17 
	    bitpos =18;
      	    for (bit=0  ; bit < 1; bit++) {
		tmp = (repair >> bit) & 0x00000001;
		if (tmp) SerialImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
			bitpos++;
	    }	// for bit 17
	    bitpos =19;
      	    for (bit=0  ; bit < 4; bit++) {
		tmp = (fabcode >> bit) & 0x00000001;
		if (tmp) SerialImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
			bitpos++;
            }	// for bit 19-22
	}  // for serial_id B 
		
	if (id_abc ==4) {
        int bit;
      	    for (bit=0  ; bit < 2; bit++) {
	        tmp = ((FabProcess & 0x0000030) >> (bit+4)) & 0x00000001;
		if (tmp) SerialImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
			bitpos++;
	    }	// for bit 0-1 
	    bitpos =17;
      	    for (bit=0  ; bit < 1; bit++) {
		tmp = (Validbit >> bit) & 0x00000001;
		if (tmp) SerialImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
			bitpos++;
	    }	// for bit 17 
       }  // for serial_id C
	

        bitpos=23;
      	for (int bit=0 ; bit < 5; bit ++){
            tmp = (id_abc >> bit) & 0x00000001;
         	if (tmp) SerialImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32); 
         	bitpos++;
	}  // for block id A , B , C loop

} // SerialRoutine

void IcacheRoutine(int32 IcacheBlockid, int32 IcacheSoln, EV_RedunSolType IcacheType, int32 IcacheSolnvalue, int32 NumberCols, int32 NumberRows, FuseImage &IcacheImage, boolean IcacheDEB){

//  According to Panther Repair Document for I$
//  Bit Assignment                      |       Description of Data Bits
//  19                                  |       Column(1) or Row(0)
//  18                                  |       Left Array(0) or Right Array(1)
// 
//  For Row repair
//  17                                  |       Not Used
//  16:14                               |       16 15 14
//                                      |        0  0  0  T     0,3,6,10,13,16,19,22,26,29,32,35,37,40
//                                      |        0  0  1  B     0,3,6,10,13,16,19,22,26,29,32,35,37,40
//                                      |        0  1  0  T     1,4,7,11,14,17,20,23,27,30,33,36,38,41 (9,25) Left
//                                      |        0  1  1  B     1,4,7,11,14,17,20,23,27,30,33,36,38,41 (9,25) Left
//                                      |        1  0  0  T     2,5,8,12,15,18,21,24,28,31,34,39,42, (9,25) Right
//                                      |        1  0  1  B     2,5,8,12,15,18,21,24,28,31,34,39,42, (9,25) Right
//  13                                  |        Even(0) or Odd(1) for Row
//  12:6                                |       Not Used
//  5:0                                 |       Address of Row shifted by one
// 
//  For Column Repair
//  17                                  |       Left(0) 3.5 Slice I/O 0-9,16-25
//                                      |       Right(1) 4 Slice  I/O 26-42, 10-15
//  16:14                               |       Same as Row
//  13                                  |       Even(0) or Odd(1) for Column (LSB)
//  12:7                                |       Not Used
//  6:0                                 |       6  5   Ctype
//                                      |       0  0   I/O   12:10,28:26
//                                      |       0  1   I/O   15:13,31:29
//                                      |       1  0   I/O   34:32,39:37
//                                      |       1  1   I/O   36:35,42:40

	     int32 bitpos =0;
             int32 IcacheValue =0;
             int32 IcacheAddress =0;
             int32 IcacheOdd_Even=0;
             int32 IcacheLR_array = 0;
             int32 IcacheTMB = 0;
             int32 IcacheNotUsed = 0;
             int32 IcacheRowCol = 0;
             int32 IcacheSliceInfo =0;
             int32 IcacheColtype =0;
             int32 IcacheLocation =0;
             int32 tmp =0;
             int bit;


             switch(IcacheType){
                case EVM_RowSoln:
                          IcacheRowCol = 0;                                                         // Bit 19 			  

                           if ((IcacheSolnvalue/128)%2) {                                      
                                     if (IcacheBlockid==24) IcacheLR_array =1;                       // Bit 18 core 1 
                                     if (IcacheBlockid==8)  IcacheLR_array =0;                       // Bit 18 core 0
                           }
  			   else {
                                     if (IcacheBlockid==24) IcacheLR_array =0; 
                                     if (IcacheBlockid==8) IcacheLR_array =1; 
                           }
			                            
                          if (IcacheSolnvalue  < 256)                               IcacheTMB = 0;  // Bit 16:14
                          if ((IcacheSolnvalue < 512) && (IcacheSolnvalue > 255))   IcacheTMB = 1;
                          if ((IcacheSolnvalue < 768) && (IcacheSolnvalue > 511))   IcacheTMB = 2;
                          if ((IcacheSolnvalue < 1024) && (IcacheSolnvalue > 767))  IcacheTMB = 3;
                          if ((IcacheSolnvalue < 1280) && (IcacheSolnvalue > 1023)) IcacheTMB = 4;
                          if ((IcacheSolnvalue < 1536) && (IcacheSolnvalue > 1279)) IcacheTMB = 5;
 			  
                          IcacheValue =  (IcacheSolnvalue % NumberRows);
                          
                          if (!(IcacheTMB % 2))  IcacheValue = (IcacheValue & 0x7F) ^ 0x7F ;         // Bit 5:0  Flip for IcacheTMB = 0,2,4
                          if (IcacheValue%2) IcacheOdd_Even=1;                                       // Bit 13
 			  

                          if (IcacheAddress > -1) {  //Minus one indicates no data to program,
                          	for (bit=0  ; bit < 6 ; bit++) {
                          	   	tmp = (IcacheValue >> bit+1) & 0x00000001;
          				if (tmp) IcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
      		          	}
              		  	bitpos = 6;
      			  	for (bit=0 ; bit < 8; bit ++){
         				tmp = (IcacheNotUsed >> bit) & 0x00000001;
         				if (tmp) IcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
              		  	bitpos = 13;
      			  	for (bit=0 ; bit < 1; bit ++){
         				tmp = (IcacheOdd_Even >> bit) & 0x00000001;
         				if (tmp) IcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
              		  	bitpos = 14;
      			  	for (bit=0 ; bit < 3; bit ++){
         				tmp = (IcacheTMB >> bit) & 0x00000001;
         				if (tmp) IcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
              		  	bitpos = 17;
      			  	for (bit=0 ; bit < 1; bit ++){
         				tmp = (IcacheNotUsed >> bit) & 0x00000001;
         				if (tmp) IcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
              		  	bitpos = 18;
      			  	for (bit=0 ; bit < 1; bit ++){
         				tmp = (IcacheLR_array >> bit) & 0x00000001;
         				if (tmp) IcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
              		  	bitpos = 19;
      			  	for (bit=0 ; bit < 1; bit ++){
         				tmp = (IcacheRowCol >> bit) & 0x00000001;
         				if (tmp) IcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
	      	         	bitpos = 23;
      			 	for (bit=0 ; bit < 5; bit ++){
             				tmp = (IcacheBlockid >> bit) & 0x00000001;
         				if (tmp) IcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32); 
         				bitpos++;
			 	}

                                if (IcacheDEB) {
                                        printf("DEBUG Icache  : IcacheSoln   IcacheRowCol      IcacheLR_array      IcacheTMB  IcacheOdd_Even   IcacheValue \n ");
                                        printf("DEBUG Icache  :     %d            %d                %d                 %d            %d             %d           \n ",IcacheSoln,IcacheRowCol,IcacheLR_array,IcacheTMB,IcacheOdd_Even,( (IcacheValue>>1) & 0x3F) );
                                }

                         }   // Valid data
     			break;
                case EVM_ColSoln:
                          IcacheRowCol=1;                                                                      // Bit 19
			  
                          int ClassC0[12]={4,20,36,52,68,84,11,27,43,59,75,91};       // These are block # which is defined by (RowSoluntion / 128)
                          int ClassC1[12]={5,21,37,53,69,85,10,26,42,58,74,90};       // or (ColSoluntion / 64)
                          int ClassC2[12]={6,22,38,54,70,86,9,25,41,57,73,89};
                          int ClassC3[12]={7,23,39,55,71,87,8,24,40,56,72,88};
			  
                          int ClassA0[12]={3,19,35,51,12,28,44,60};  
                          int ClassA1[12]={2,18,34,50,13,29,45,61};
                          int ClassA2[12]={1,17,33,49,14,30,46,62};
                          int ClassA3[12]={0,16,32,48,15,31,47,63};
			  
                          int ClassB0[12]={67,83,76,92};
                          int ClassB1[12]={66,82,77,93};
                          int ClassB2[12]={65,81,78,94};
                          int ClassB3[12]={64,80,79,95};
			  
                          int ColSliceInfo[12]={1,2,5,6,9,10,13,14,17,18,21,22};
                          int S_bit0, S_bit1, S_bit2, S_bit3, S_bit4, S_bit5, S_bit6 ;
                          int FinalValue ;
			  
                          IcacheLocation=IcacheSolnvalue/64;       // will be 0 - 95 for block number
			  
   			  if ((IcacheSolnvalue/512)%2) {
                                    if (IcacheBlockid==24) IcacheLR_array =1;                                  // Bit 18   core 1
                                    if (IcacheBlockid==8) IcacheLR_array =0;                                   // Bit 18   core 0
                          }
  			  else {
                                    if (IcacheBlockid==24) IcacheLR_array =0; 
                                    if (IcacheBlockid==8) IcacheLR_array =1; 
                          }
                          for (int bit17=0; bit17<12; bit17++){
  			            if ((IcacheSolnvalue/256)==ColSliceInfo[bit17]) IcacheSliceInfo =1;        // Bit 17
                          }
                          IcacheTMB = (IcacheSolnvalue/1024);                                                  // Bit 16:14 (will be 000 -> 101)
 			  			  
                          IcacheValue = ((IcacheSolnvalue % NumberCols) & 0xFF) ;
                          if (!((IcacheSolnvalue / 256) % 2))  IcacheValue = (IcacheValue & 0xFF) ^ 0xFF ;     // Flip address based on IO
 			  
                          if (IcacheValue%2) IcacheOdd_Even=1;                                                 // Bit 13
			  
                          for (int ar1=0; ar1<12; ar1++){
			  
			           // ----- C type array ----------------------------------------
                                   if ((ClassC0[ar1]==IcacheLocation) || (ClassC1[ar1]==IcacheLocation) || (ClassC2[ar1]==IcacheLocation) || (ClassC3[ar1]==IcacheLocation))  {
				      S_bit6 = ((IcacheValue & 0x80)>>1) ;                                     // Bit 6:0
				      S_bit5 = ((IcacheValue & 0x40)>>1) ;
 				      S_bit4 = ((IcacheValue & 0x20)>>1) ;
				      S_bit3 = ((IcacheValue & 0x10)>>1) ;
				      S_bit2 = ((IcacheValue & 0x08)>>1) ;
				      S_bit1 = ((IcacheValue & 0x04)>>1) ;
				      S_bit0 = ((IcacheValue & 0x02)>>1) ;
                                      FinalValue = (S_bit6 | S_bit5 | S_bit4 | S_bit3 | S_bit2 | S_bit1 | S_bit0) ;
 				   }
				   
			           // ----- B type array ----------------------------------------
                                   if ((ClassB0[ar1]==IcacheLocation))  {
				      S_bit6 = ((IcacheValue & 0x80)>>1) ;                                           
				      S_bit5 = ((IcacheValue & 0x40)>>1) ;
  				      S_bit4 = ((IcacheValue & 0x20)>>1) ;
				      S_bit3 = ((IcacheValue & 0x10)>>1) ;
				      S_bit2 = ((IcacheValue & 0x08)>>1) ;
				      S_bit1 = ((IcacheValue & 0x04)>>1) ;
				      S_bit0 = ((IcacheValue & 0x02)>>1) ;
                                      FinalValue = (S_bit6 | S_bit5 | S_bit4 | S_bit3 | S_bit2 | S_bit1 | S_bit0) ;
   				   }

                                   if ((ClassB1[ar1]==IcacheLocation) || (ClassB2[ar1]==IcacheLocation) || (ClassB3[ar1]==IcacheLocation))  {
				      S_bit6 = (((IcacheValue-32) & 0x80)>>1) ;
				      S_bit5 = (((IcacheValue-32) & 0x40)>>1) ;
  				      S_bit4 = (((IcacheValue-32) & 0x20)>>1) ;
				      S_bit3 = (((IcacheValue-32) & 0x10)>>1) ;
				      S_bit2 = (((IcacheValue-32) & 0x08)>>1) ;
				      S_bit1 = (((IcacheValue-32) & 0x04)>>1) ;
				      S_bit0 = (((IcacheValue-32) & 0x02)>>1) ;
                                      FinalValue = (S_bit6 | S_bit5 | S_bit4 | S_bit3 | S_bit2 | S_bit1 | S_bit0) ;
   				   }
 
			           // ----- A type array ----------------------------------------
                                   if (ClassA0[ar1]==IcacheLocation)  {
				      S_bit6 = ((IcacheValue & 0x80)>>1) ;
				      S_bit5 = ((IcacheValue & 0x40)>>1) ;
  				      S_bit4 = ((IcacheValue & 0x20)>>1) ;
				      S_bit3 = ((IcacheValue & 0x10)>>1) ;
				      S_bit2 = ((IcacheValue & 0x08)>>1) ;
				      S_bit1 = ((IcacheValue & 0x04)>>1) ;
				      S_bit0 = ((IcacheValue & 0x02)>>1) ;
                                      FinalValue = (S_bit6 | S_bit5 | S_bit4 | S_bit3 | S_bit2 | S_bit1 | S_bit0) ;
  				   }
                                   if ((ClassA1[ar1]==IcacheLocation) || (ClassA2[ar1]==IcacheLocation) || (ClassA3[ar1]==IcacheLocation))   {
				      S_bit6 = (((IcacheValue-32) & 0x80)>>1) ;
				      S_bit5 = (((IcacheValue-32) & 0x40)>>1) ;
  				      S_bit4 = (((IcacheValue-32) & 0x20)>>1) ;
				      S_bit3 = (((IcacheValue-32) & 0x10)>>1) ;
				      S_bit2 = (((IcacheValue-32) & 0x08)>>1) ;
				      S_bit1 = (((IcacheValue-32) & 0x04)>>1) ;
				      S_bit0 = (((IcacheValue-32) & 0x02)>>1) ;
                                      FinalValue = (S_bit6 | S_bit5 | S_bit4 | S_bit3 | S_bit2 | S_bit1 | S_bit0) ;
  				   }
   			      
                          }
 			
                          IcacheValue = FinalValue ;
                          
                          if (IcacheAddress > -1) {  //Minus one indicates no data to program,
                          	for (bit=0  ; bit < 7 ; bit++) {
                          	   	tmp = (IcacheValue >> (bit)) & 0x00000001;
          				if (tmp) IcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
      		          	}
             		  	bitpos = 7;
      			  	for (bit=0 ; bit < 6; bit ++){
         				tmp = (IcacheNotUsed >> bit) & 0x00000001;
         				if (tmp) IcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
              		  	bitpos = 13;
      			  	for (bit=0 ; bit < 1; bit ++){
         				tmp = (IcacheOdd_Even >> bit) & 0x00000001;
         				if (tmp) IcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
              		  	bitpos = 14;
      			  	for (bit=0 ; bit < 3; bit ++){
         				tmp = (IcacheTMB >> bit) & 0x00000001;
         				if (tmp) IcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
              		  	bitpos = 17;
      			  	for (bit=0 ; bit < 1; bit ++){
         				tmp = (IcacheSliceInfo >> bit) & 0x00000001;
         				if (tmp) IcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
              		  	bitpos = 18;
      			  	for (bit=0 ; bit < 1; bit ++){
         				tmp = (IcacheLR_array >> bit) & 0x00000001;
         				if (tmp) IcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
              		  	bitpos = 19;
      			  	for (bit=0 ; bit < 1; bit ++){
         				tmp = (IcacheRowCol >> bit) & 0x00000001;
         				if (tmp) IcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
	      	         	bitpos = 23;
      			 	for (bit=0 ; bit < 5; bit ++){
             				tmp = (IcacheBlockid >> bit) & 0x00000001;
         				if (tmp) IcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32); 
         				bitpos++;
			 	}

                                if (IcacheDEB) {
                                        printf("DEBUG Icache  : IcacheSoln   IcacheRowCol      IcacheLR_array   IcacheSliceInfo    IcacheTMB  IcacheOdd_Even   IcacheValue \n ");
                                        printf("DEBUG Icache  :     %d            %d                %d             %d                  %d            %d             %d           \n ", IcacheSoln,IcacheRowCol,IcacheLR_array,IcacheSliceInfo,IcacheTMB,IcacheOdd_Even,IcacheValue);
                                }

                        }  // Valid Data
     			break;
                   } // Switch                          
                             
}
 
void DcacheRoutine(int32 DcacheBlockid, int32 DcacheSoln, EV_RedunSolType DcacheType, int32 DcacheSolnvalue, int32 NumberCols, int32 NumberRows, FuseImage &DcacheImage, boolean DcacheDEB){


//  According to Panther Repair Document for D$
//  Bit Assignment                      |       Description of Data Bits
//  19                                  |       Column(1) or Row(0)
//  18                                  |       Quad1&2 =0, Quad3&4 =1
//  17					|	Top(1), Bottom(0)
//  16:15				|	Arr0 00    
// 					|	Arr1 01
// 					|	Arr2 10
// 					|	Arr3 11
//  14					| 	Left(0), Right(1)
//  Row Repair
//  0:7					|	Bit 6 is not Used
//					|	Row Addr   X6 X5 X4 X3 X2 X1 X0
//					|	conversion  5  4  3  2  1  0  7
//  Col Repair
//  0:7					|	
//					|	Row Addr   X6 X5 X4 X3 X2 X1 X0
//					|	conversion  

 		
	     int32 bitpos =0;
             int32 DcacheValue =0;
             int32 DcacheAddress =0;
             int32 DcacheTop_Bot=1;
             int32 DcacheLR_array = 0;
             int32 DcacheQuad = 0;
             int32 DcacheNotUsed = 0;
             int32 DcacheRowCol = 0;
             int32 DcacheArray =0;
             int32 tmp =0;
             int32 arrytb =0;
             int bit;
             


             switch(DcacheType){
                case EVM_RowSoln:
                          DcacheRowCol=0;                                       // Bit 19

			  // next three lines fixed on 31 january 2004
    			  if ((DcacheBlockid == 7) && (!((DcacheSolnvalue/128)%2))) DcacheQuad=1;       // Bit 18_core0			  
  			  if ((DcacheBlockid == 23) && ((DcacheSolnvalue/128)%2))   DcacheQuad=1;       // Bit 18_core1
                          if ((DcacheSolnvalue/1024)%2) DcacheTop_Bot=0;        // Bit 17

                          arrytb = DcacheSolnvalue/256;  /// changed from 512 on 31/01/04
                          if ((arrytb==0) || (arrytb==4)) DcacheArray=0;        // Bit 16:15
                          if ((arrytb==1) || (arrytb==5)) DcacheArray=1;        // Bit 16:15
                          if ((arrytb==2) || (arrytb==6)) DcacheArray=2;        // Bit 16:15
                          if ((arrytb==3) || (arrytb==7)) DcacheArray=3;        // Bit 16:15

                          //if ((DcacheBlockid ==7) && (!((DcacheSolnvalue/128)%2))) DcacheLR_array=1;     // Bit 14_core0
                          //if ((DcacheBlockid ==23) && ((DcacheSolnvalue/128)%2)) DcacheLR_array=1;       // Bit 14_core1
                          DcacheLR_array = 0;   // bit 14 is don't care for Row repair (change 31/01/04(

                          DcacheValue =  (DcacheSolnvalue % NumberRows);
                          if (!(arrytb % 2)) DcacheValue = (DcacheValue & 0x7F) ^ 0x7F ;                 // Bit 6:0  (Flip row for array 0,2,4,6)
                          
                          if (DcacheAddress > -1) {  //Minus one indicates no data to program,
                                for(bit=0; bit<8; bit ++) {
                                        if (bit<6)  tmp = (DcacheValue >> (bit+1)) & 0x00000001;
                                        if (bit==6) tmp = 0;
                                        if (bit==7) tmp = (DcacheValue) & 0x00000001; 
                                        if (tmp) DcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
                                        bitpos++;
                                }
              		  	bitpos = 8;
                          	for (bit=0  ; bit < 7 ; bit++) {
                          	   	tmp = (DcacheNotUsed >> bit) & 0x00000001;
          				if (tmp) DcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
      		          	}
              		  	bitpos = 14;
      			  	for (bit=0 ; bit < 1; bit ++){
         				tmp = (DcacheLR_array >> bit) & 0x00000001;
         				if (tmp) DcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
              		  	bitpos = 15;
      			  	for (bit=0 ; bit < 2; bit ++){
         				tmp = (DcacheArray >> bit) & 0x00000001;
         				if (tmp) DcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
              		  	bitpos = 17;
      			  	for (bit=0 ; bit < 1; bit ++){
         				tmp = (DcacheTop_Bot >> bit) & 0x00000001;
         				if (tmp) DcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
              		  	bitpos = 18;
      			  	for (bit=0 ; bit < 1; bit ++){
         				tmp = (DcacheQuad >> bit) & 0x00000001;
         				if (tmp) DcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
              		  	bitpos = 19;
      			  	for (bit=0 ; bit < 1; bit ++){
         				tmp = (DcacheRowCol >> bit) & 0x00000001;
         				if (tmp) DcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
	      	         	bitpos = 23;
      			 	for (bit=0 ; bit < 5; bit ++){
             				tmp = (DcacheBlockid >> bit) & 0x00000001;
         				if (tmp) DcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32); 
         				bitpos++;
			 	}
                          }  // Valid Data
     			  break;
                case EVM_ColSoln:
                          DcacheRowCol=1;                                       // Bit 19

   			  if ((DcacheBlockid == 7) && (!((DcacheSolnvalue/288)%2))) DcacheQuad=1;       // Bit 18_core0
   			  if ((DcacheBlockid == 23) && ((DcacheSolnvalue/288)%2)) DcacheQuad=1;         // Bit 18_core1

                          if ((DcacheSolnvalue/2304)%2) DcacheTop_Bot=0;        // Bit 17
                          arrytb = DcacheSolnvalue/576;
                          if ((arrytb==0) || (arrytb==4)) DcacheArray=0;        // Bit 16:15
                          if ((arrytb==1) || (arrytb==5)) DcacheArray=1;        // Bit 16:15
                          if ((arrytb==2) || (arrytb==6)) DcacheArray=2;        // Bit 16:15
                          if ((arrytb==3) || (arrytb==7)) DcacheArray=3;        // Bit 16:15

                          if ((DcacheBlockid ==7) && (!((DcacheSolnvalue/144)%2)))  DcacheLR_array=1;       // Bit 14_core0
                          if ((DcacheBlockid ==23) && ((DcacheSolnvalue/144)%2))    DcacheLR_array=1;       // Bit 14_core1



//                          DcacheValue =  (DcacheSolnvalue % NumberCols) % 144;  // you think you get 0-143 (and you don't because NumberCols = 288))
                          DcacheValue =  (DcacheSolnvalue % NumberCols) % 144;    // so now we have 0-143, and we're oK cause we already have DcacheLR_array.  fixed 07 feb 04
                          if ((DcacheBlockid == 7) && ((DcacheLR_array))) DcacheValue = (143 - DcacheValue) ;  // Bit 7:0  (Flip column for Left / Right)    // fixed this (DcacheLR_array, not !DcacheLR_array) also on 7 feb 04
			  if ((DcacheBlockid == 23) && (!(DcacheLR_array))) DcacheValue = (143 - DcacheValue) ;  // Bit 7:0  (Flip column for Left / Right)  // added this line on 7 feb 04

                          if (DcacheAddress > -1) {  //Minus one indicates no data to program,
                          
                          	for (bit=0  ; bit < 8 ; bit++) {
                                        if (bit<7)  tmp = (DcacheValue >> (bit+1)) & 0x00000001;
                                        if (bit==7) tmp = (DcacheValue) & 0x00000001; 
           				if (tmp) DcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
      		          	}
              		  	bitpos = 8;
                          	for (bit=0  ; bit < 7 ; bit++) {
                          	   	tmp = (DcacheNotUsed >> bit) & 0x00000001;
          				if (tmp) DcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
      		          	}
              		  	bitpos = 14;
      			  	for (bit=0 ; bit < 1; bit ++){
         				tmp = (DcacheLR_array >> bit) & 0x00000001;
         				if (tmp) DcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
              		  	bitpos = 15;
      			  	for (bit=0 ; bit < 2; bit ++){
         				tmp = (DcacheArray >> bit) & 0x00000001;
         				if (tmp) DcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
              		  	bitpos = 17;
      			  	for (bit=0 ; bit < 1; bit ++){
         				tmp = (DcacheTop_Bot >> bit) & 0x00000001;
         				if (tmp) DcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
              		  	bitpos = 18;
      			  	for (bit=0 ; bit < 1; bit ++){
         				tmp = (DcacheQuad >> bit) & 0x00000001;
         				if (tmp) DcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
              		  	bitpos = 19;
      			  	for (bit=0 ; bit < 1; bit ++){
         				tmp = (DcacheRowCol >> bit) & 0x00000001;
         				if (tmp) DcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
	      	         	bitpos = 23;
      			 	for (bit=0 ; bit < 5; bit ++){
             				tmp = (DcacheBlockid >> bit) & 0x00000001;
         				if (tmp) DcacheImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32); 
         				bitpos++;
			 	}
                          }  // Valid Data
     			  break;
             }
 
             if (DcacheDEB) {
                      printf("DEBUG Dcache  : SolnNumber  RowCol   GrpQuad   Top_Bot   Array   Left_Right    Solution \n");
                      printf("DEBUG Dcache  :   %d         %d         %d          %d         %d          %d         %d  \n", DcacheSoln, DcacheRowCol, DcacheQuad, DcacheTop_Bot, DcacheArray, DcacheLR_array, DcacheValue);
		 }

}   // DcacheSol Image Create

void T512_Routine(int32 T512_Blockid, int32 T512_Soln, EV_RedunSolType T512_Type, int32 T512_Solnvalue, int32 NumberCols, int32 NumberRows, FuseImage &T512Image, boolean T512_DEB){

//  According to Panther Repair Document for T512 
//  Bit Assignment                      |       Description of Data Bits
//  COLUMN SOLUTION  
//  19:9                                |       Un-used
//  8                                   |       Bottom array (1) or Top array (0)
//  7					|	Even(0), Odd(1)  
//  6:0					|	Address of Defective Column (ignored the LSB because it is for ODD/EVEN)//                                      |
//                                      |
//                                      |
//  ROW SOLUTION                        |        NO ROW REPAIR

             int32 bitpos = 0;
             int32 T512Address =0;
             int32 T512Value =0;
             int32 T512_TB = 0;
             int32 T512_EVEN_ODD = 0;
	         int32 tmp = 0;
             int bit;
             NumberCols;   /* defined but not used */
             NumberRows;   /* defined but not used */
	     
 
             switch(T512_Type){
                case EVM_RowSoln:		

                          printf("DEBUG T512  : Error !!! There is a Row Solution in this %s  array (NO ROW REPAIR ALLOWED) \n",T512_Blockid);
  
       			  break;
                case EVM_ColSoln:
 
                          T512_TB = (T512_Solnvalue / 200) ;                                       // Bit 8

                          T512Value = (T512_Solnvalue % 200);                                      // Bit 6:0     ranging 0-199 either on TOP or BOTTOM array
//                          if ((T512_Blockid == 13) || (T512_Blockid == 21) || (T512_Blockid == 22))   T512Value = (199-T512Value) ;  // reversed for T512_21 / T512_22 / T512_13  // line before change made on 6 feb 04
                          if ((T512_Blockid == 11) || (T512_Blockid == 25) || (T512_Blockid == 26))   T512Value = (199-T512Value) ;  // reversed for T512_21 / T512_22 / T512_13


                          if (T512Value % 2)  T512_EVEN_ODD = 1 ;                                  // Bit 7
 
                          if (T512Address > -1) {  //Minus one indicates no data to program,
                            
                          	for (bit=0  ; bit < 7 ; bit++) {
                           	   	tmp = (T512Value >> (bit+1)) & 0x00000001;
          				if (tmp) T512Image.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
      		          	}
              		  	bitpos = 7;
                          	for (bit=0  ; bit < 1 ; bit++) {
                          	   	tmp = T512_EVEN_ODD;
          				if (tmp) T512Image.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
      		          	}
              		  	bitpos = 8;
      			  	for (bit=0 ; bit < 1; bit ++){
         				tmp = T512_TB;
         				if (tmp) T512Image.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
  	      	         	bitpos = 23;
      			 	for (bit=0 ; bit < 5; bit ++){
             				tmp = (T512_Blockid >> bit) & 0x00000001;
         				if (tmp) T512Image.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32); 
         				bitpos++;
			 	}
                          }  // Valid Data
  
                          if (T512_DEB) {
                               printf("DEBUG T512  : SolnNumber   BlockID     Array_TB     Even_Odd      Solution  \n");
                               printf("DEBUG T512  :   %d          %d            %d            %d            %d       \n", T512_Soln, T512_Blockid, T512_TB, T512_EVEN_ODD, T512Value);
		          }
       			  break;
             }
 
}

void L2_DataRoutine(int32 L2_DataBlockid, int32 L2_DataSoln, EV_RedunSolType L2_Datasolntype, int32 L2_DataSolnvalue, int32 NumberCols, int32 NumberRows, FuseImage &L2_DataImage, boolean L2_DataDEB){
		

//  According to Panther Repair Document for L2_Data Core0 
//  Bit Assignment                      |       Description of Data Bits
//  COLUMN SOLUTION  
//  18                                  |       Chunk(0)=Top, Chunk(1)=Bottom 
//  17                                  |       Column(1) or Row(0)
//  16:14                               |       16 15 14
//                                      |        0  0  0      Bank 0 
//                                      |        0  0  1      Bank 1 
//                                      |        0  1  0      Bank 2 
//                                      |        0  1  1      Bank 3 
//                                      |        1  0  0      Bank 4 
//                                      |        1  0  1      Bank 5 
//                                      |        1  1  0      Bank 6 
//                                      |        1  1  1      Bank 7 
//  13					|        Should be set to 0, if 1 then all 4 columns are 1
//  12:11				|        12  11
//					|	  1   1       Large Block 3   ----------
//					|	  1   0       Large Block 2  		|  - Chunk 0 
//					|	  0   1       Large Block 1  		| 
//					|	  0   0       Large Block 0   ----------
//					|	  0   0       Large Block 0   ----------
//					|	  0   1       Large Block 1 		|  - Chunk 1 
//					|	  1   0       Large Block 2  		| 
//					|	  1   1       Large Block 3   ----------
//  10:9				|        10  9
//					|         1  1        Sublock 3  ---------------
//					|         1  0        Sublock 2 		| - LargeBlock3 
//					|         0  1        Sublock 1			| 
//					|         0  0        Sublock 0  ---------------
//					|         0  0        Sublock 0  ---------------
//					|         0  1        Sublock 1 		| 
//					|         1  0        Sublock 2 		| - LargeBlock2 
//					|         1  1        Sublock 3  ---------------
//  8					|	 Left(0), Right(1)  
//  7					|	 Even(0), Odd(1)  
//  6:0					|	 6 5 4 3
//					|	 0 0 0 0   I/O  56, 48, 40, 32, 24, 16, 8, 0 
//					|	 0 0 0 1   I/O  57, 49, 41, 33, 25, 17, 9, 1 
//					|	 0 0 1 0   I/O  58, 50, 42, 34, 26, 18, 10, 2 
//					|	 0 0 1 1   I/O  59, 51, 43, 35, 27, 19, 11, 3 
//					|	 0 1 0 0   I/O  60, 52, 44, 36, 28, 20, 12, 4 
//					|	 0 1 0 1   I/O  61, 53, 45, 37, 29, 21, 13, 5 
//					|	 0 1 1 0   I/O  62, 54, 46, 38, 30, 22, 14, 6 
//					|	 0 1 1 1   I/O  63, 55, 47, 39, 31, 23, 15, 7
//					|	 1 0 0 0   I/O  Ecc Bits 
//              			|
//					|        2 1 0     use the MSB and truncate the LSB(this is actually bit 7) 
//  ROW SOLUTION
//  19,8:7				|       19 8 7    8 repair rows available per SubBlock 
// 					|	 0 0 0    use row 0
// 					|	 0 0 1    use row 1
// 					|	 0 1 0    use row 2
// 					|	 0 1 1    use row 3
// 					|	 1 0 0    use row 4
// 					|	 1 0 1    use row 5
// 					|	 1 1 0    use row 6
// 					|	 1 1 1    use row 7
//  18:9                                |        Same as Column, bit13 not used
//  6:0					|        Row Solution


	     int32 bitpos =0;
             int32 L2_DataValue =0;
             int32 L2_DataAddress =0;
             int32 L2_DataOdd_Even=0;
             int32 L2_DataLR_array = 0;
             int32 L2_DataChunk = 0;
             int32 L2_DataBank = 0;
             int32 L2_DataEccBit =0;
             int32 L2_DataLargeBlock = 0;
             int32 L2_DataSubBlock = 0;
             int32 L2_DataNotUsed = 0;
             int32 L2_DataRowCol = 0;
             int32 L2_DataLSBRow = 0;
             int32 L2_DataMSBRow = 0;
             int32 tmp =0;
             int32 tmp_bit19 = 0;
             int32 tmp_bit8_7 = 0; 

             char Bank_TB_String[BUFSIZE];
   	     char Way_String[BUFSIZE];
   	     char Core_String[BUFSIZE];
   	     double result;
   	     char ExprToSend[BUFSIZE];
	     char ExprToRecieve[BUFSIZE];
//	     char buff[BUFSIZE];      /* defined but not used */
	     char spec[BUFSIZE];
	     int32 value;     
         int bit;	  
	     

             switch(L2_Datasolntype){
                case EVM_RowSoln:
                          L2_DataRowCol = 0;
                          L2_DataValue =  (L2_DataSolnvalue % NumberRows);
                          if (L2_DataBlockid == 13) L2_DataBank = 7 - ((L2_DataSolnvalue/128) % 8);   // Core 0
                          if (L2_DataBlockid == 14) L2_DataBank = ((L2_DataSolnvalue/128) % 8);       // Core 1
                          if (L2_DataSolnvalue > 16383) L2_DataChunk =1;
                          if (L2_DataChunk==0)  {
                                     L2_DataLargeBlock = ((L2_DataSolnvalue/4096) & 0x03) ^ 0x03;
                                     L2_DataNotUsed=L2_DataSolnvalue;
                                     if ( L2_DataLargeBlock == 3) {
                                                 if (L2_DataNotUsed < 1024) L2_DataSubBlock=3;
                                                 if ((L2_DataNotUsed < 2048) && (L2_DataNotUsed >1023)) L2_DataSubBlock=2;
                                                 if ((L2_DataNotUsed < 3072) && (L2_DataNotUsed >2047)) L2_DataSubBlock=1;
                                                 if ((L2_DataNotUsed < 4096) && (L2_DataNotUsed >3071)) L2_DataSubBlock=0;
                                                 if ((L2_DataSubBlock==3) || (L2_DataSubBlock==1)) L2_DataValue=((L2_DataValue&0x7F)^0x7F);
                                     }
                                     if ( L2_DataLargeBlock == 2) {
                                                 if ((L2_DataNotUsed < 5120) && (L2_DataNotUsed > 4095 )) L2_DataSubBlock=0;
                                                 if ((L2_DataNotUsed < 6144) && (L2_DataNotUsed > 5119 )) L2_DataSubBlock=1;
                                                 if ((L2_DataNotUsed < 7168) && (L2_DataNotUsed > 6143 )) L2_DataSubBlock=2;
                                                 if ((L2_DataNotUsed < 8192) && (L2_DataNotUsed > 7167 )) L2_DataSubBlock=3;
                                                 if ((L2_DataSubBlock==0) || (L2_DataSubBlock==2)) L2_DataValue=((L2_DataValue&0x7F)^0x7F);
                                     }
                                     if ( L2_DataLargeBlock == 1) {
                                                 if ((L2_DataNotUsed < 9216)  && (L2_DataNotUsed > 8191 )) L2_DataSubBlock=3;
                                                 if ((L2_DataNotUsed < 10240) && (L2_DataNotUsed > 9215 )) L2_DataSubBlock=2;
                                                 if ((L2_DataNotUsed < 11264) && (L2_DataNotUsed > 10239 )) L2_DataSubBlock=1;
                                                 if ((L2_DataNotUsed < 12288) && (L2_DataNotUsed > 11263 )) L2_DataSubBlock=0;
                                                 if ((L2_DataSubBlock==3) || (L2_DataSubBlock==1)) L2_DataValue=((L2_DataValue&0x7F)^0x7F);
                                     }
                                     if ( L2_DataLargeBlock == 0) {
                                                 if ((L2_DataNotUsed < 13312) && (L2_DataNotUsed > 12287 )) L2_DataSubBlock=0;
                                                 if ((L2_DataNotUsed < 14336) && (L2_DataNotUsed > 13311 )) L2_DataSubBlock=1;
                                                 if ((L2_DataNotUsed < 15360) && (L2_DataNotUsed > 14335 )) L2_DataSubBlock=2;
                                                 if ((L2_DataNotUsed < 16384) && (L2_DataNotUsed > 15359 )) L2_DataSubBlock=3;
                                                 if ((L2_DataSubBlock==0) || (L2_DataSubBlock==2)) L2_DataValue=((L2_DataValue&0x7F)^0x7F);
                                     }
                                     L2_DataNotUsed=0;
                          }  // Datachunk = 0
                         if (L2_DataChunk==1)  {
                                     L2_DataLargeBlock = ((L2_DataSolnvalue/4096) - 4);
                                     L2_DataNotUsed=L2_DataSolnvalue-16384;
                                     if ( L2_DataLargeBlock == 0) {
                                                 if (L2_DataNotUsed < 1024) L2_DataSubBlock=3;
                                                 if ((L2_DataNotUsed < 2048) && (L2_DataNotUsed >1023)) L2_DataSubBlock=2;
                                                 if ((L2_DataNotUsed < 3072) && (L2_DataNotUsed >2047)) L2_DataSubBlock=1;
                                                 if ((L2_DataNotUsed < 4096) && (L2_DataNotUsed >3071)) L2_DataSubBlock=0;
                                                 if ((L2_DataSubBlock==3) || (L2_DataSubBlock==1)) L2_DataValue=((L2_DataValue&0x7F)^0x7F);
                                     }
                                     if ( L2_DataLargeBlock == 1) {
                                                 if ((L2_DataNotUsed < 5120) && (L2_DataNotUsed > 4095 )) L2_DataSubBlock=0;
                                                 if ((L2_DataNotUsed < 6144) && (L2_DataNotUsed > 5119 )) L2_DataSubBlock=1;
                                                 if ((L2_DataNotUsed < 7168) && (L2_DataNotUsed > 6143 )) L2_DataSubBlock=2;
                                                 if ((L2_DataNotUsed < 8192) && (L2_DataNotUsed > 7167 )) L2_DataSubBlock=3;
                                                 if ((L2_DataSubBlock==0) || (L2_DataSubBlock==2)) L2_DataValue=((L2_DataValue&0x7F)^0x7F);
                                     }
                                     if ( L2_DataLargeBlock == 2) {
                                                 if ((L2_DataNotUsed < 9216)  && (L2_DataNotUsed > 8191 )) L2_DataSubBlock=3;
                                                 if ((L2_DataNotUsed < 10240) && (L2_DataNotUsed > 9215 )) L2_DataSubBlock=2;
                                                 if ((L2_DataNotUsed < 11264) && (L2_DataNotUsed > 10239 )) L2_DataSubBlock=1;
                                                 if ((L2_DataNotUsed < 12288) && (L2_DataNotUsed > 11263 )) L2_DataSubBlock=0;
                                                 if ((L2_DataSubBlock==3) || (L2_DataSubBlock==1)) L2_DataValue=((L2_DataValue&0x7F)^0x7F);
                                     }
                                     if ( L2_DataLargeBlock == 3) {
                                                 if ((L2_DataNotUsed < 13312) && (L2_DataNotUsed > 12287 )) L2_DataSubBlock=0;
                                                 if ((L2_DataNotUsed < 14336) && (L2_DataNotUsed > 13311 )) L2_DataSubBlock=1;
                                                 if ((L2_DataNotUsed < 15360) && (L2_DataNotUsed > 14335 )) L2_DataSubBlock=2;
                                                 if ((L2_DataNotUsed < 16384) && (L2_DataNotUsed > 15359 )) L2_DataSubBlock=3;
                                                 if ((L2_DataSubBlock==0) || (L2_DataSubBlock==2)) L2_DataValue=((L2_DataValue&0x7F)^0x7F);
                                     }
                                     L2_DataNotUsed=0;
                          }  // Datachunk = 1
			
                	//###########################################################
			//                  L2_Data Reg Address (1 of 8)
			//###########################################################
 
 
                        if (L2_DataBlockid == 13) { sprintf(Core_String, "0" ); } 
                        if (L2_DataBlockid == 14) { sprintf(Core_String, "1" ); } 

			if ( L2_DataChunk == 0) { sprintf(Bank_TB_String, "T" ); }
			if ( L2_DataChunk == 1) { sprintf(Bank_TB_String, "B" ); }
			if ( L2_DataBank == 0) { sprintf(Way_String, "0" ); }
			if ( L2_DataBank == 1) { sprintf(Way_String, "1" ); }
			if ( L2_DataBank == 2) { sprintf(Way_String, "2" ); }
			if ( L2_DataBank == 3) { sprintf(Way_String, "3" ); }
			if ( L2_DataBank == 4) { sprintf(Way_String, "4" ); }
			if ( L2_DataBank == 5) { sprintf(Way_String, "5" ); }
			if ( L2_DataBank == 6) { sprintf(Way_String, "6" ); }
			if ( L2_DataBank == 7) { sprintf(Way_String, "7" ); }
	


   			sprintf(spec, "L2Data_Core%s_Bank%s_Chunk%s_Reg",Core_String,Way_String,Bank_TB_String);
   
     			if (InstantExpr((const char *)spec, EXPR_INTEGER, result,  ExprToRecieve, BUFSIZE)) 
 			printf("hai Spec Array:  %d ",result);
			result++;
			value = result;
   			sprintf(ExprToSend, "%d->%s",value,spec);
	
   			if (L2_DataDEB) fprintf(stderr, "UpdateSpec: Attempting to set %s = %d\n",spec,value);
	
   			if (InstantExpr((const char *)spec, EXPR_INTEGER, result,  ExprToRecieve, BUFSIZE)) {
       				if (InstantExpr((const char *)ExprToSend,EXPR_INTEGER,result,ExprToRecieve,BUFSIZE)) {
          		      		printf("Set Spec:  %s\n\n",ExprToSend);
       				}
   			} 
                        else {
       				if (L2_DataDEB) printf("****WARNING:following spec is not declared: %s\n",result);
  			}
			//###########################################################
			//                  END
			//###########################################################
		 
 
			tmp_bit19 = ( value & 0x04 ) ;	// Bit 19
			tmp_bit8_7 = ( value & 0x03 );	// Bit 8:7 



                          if (L2_DataAddress > -1) {  //Minus one indicates no data to program,
                            
                          	for (bit=0  ; bit < 7 ; bit++) {
                          	   	tmp = (L2_DataValue >> bit) & 0x00000001;
          				if (tmp) L2_DataImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
      		          	}
              		  	bitpos = 7;
                          	for (bit=0  ; bit < 2 ; bit++) {
                          	   	tmp = (tmp_bit8_7 >> bit) & 0x00000001;
          				if (tmp) L2_DataImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
      		          	}
              		  	bitpos = 9;
      			  	for (bit=0 ; bit < 2; bit ++){
         				tmp = (L2_DataSubBlock >> bit) & 0x00000001;
         				if (tmp) L2_DataImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
              		  	bitpos = 11;
      			  	for (bit=0 ; bit < 2; bit ++){
         				tmp = (L2_DataLargeBlock >> bit) & 0x00000001;
         				if (tmp) L2_DataImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
              		  	bitpos = 13;
      			  	for (bit=0 ; bit < 1; bit ++){
         				tmp = ( L2_DataNotUsed >> bit) & 0x00000001;
         				if (tmp) L2_DataImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
              		  	bitpos = 14;
      			  	for (bit=0 ; bit < 3; bit ++){
         				tmp = ( L2_DataBank >> bit) & 0x00000001;
         				if (tmp) L2_DataImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
              		  	bitpos = 17;
      			  	for (bit=0 ; bit < 1; bit ++){
         				tmp = ( L2_DataRowCol >> bit) & 0x00000001;
         				if (tmp) L2_DataImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
              		  	bitpos = 18;
      			  	for (bit=0 ; bit < 1; bit ++){
         				tmp = ( L2_DataChunk >> bit) & 0x00000001;
         				if (tmp) L2_DataImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
              		  	bitpos = 19;
      			  	for (bit=0 ; bit < 1; bit ++){
         				tmp = ( tmp_bit19 >> bit) & 0x00000001;
         				if (tmp) L2_DataImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
	      	         	bitpos = 23;
      			 	for (bit=0 ; bit < 5; bit ++){
             				tmp = (L2_DataBlockid >> bit) & 0x00000001;
         				if (tmp) L2_DataImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32); 
         				bitpos++;
			 	}
				
 				
				
                          }  // For Valid Address 
             if (L2_DataDEB) {
             printf("DEBUG L2Data  : SolnNumber  Chunk      RowCol       Bank       LargeBlock    SubBlock   tmp_bit19  tmp_bit8_7   Solution \n");
             printf("DEBUG L2Data  :   %d         %d              %d          %d             %d            %d         %d        %d          %d \n", 
                                             L2_DataSoln, L2_DataChunk, L2_DataRowCol, L2_DataBank, L2_DataLargeBlock, L2_DataSubBlock, tmp_bit19, tmp_bit8_7, L2_DataValue );
                 }
                          break;
                case EVM_ColSoln:
                          L2_DataRowCol = 1;
                          L2_DataValue =  (L2_DataSolnvalue % NumberCols);
                          if (L2_DataBlockid == 13)  L2_DataBank = 7 - ((L2_DataSolnvalue/288) % 8);    // Core 0
                          if (L2_DataBlockid == 14)  L2_DataBank = ((L2_DataSolnvalue/288) % 8);        // Core 1
                          if (L2_DataSolnvalue > 36864) L2_DataChunk =1;
                          if (L2_DataChunk==0)  {
                                     L2_DataLargeBlock = ((L2_DataSolnvalue/9216) & 0x03) ^ 0x03;
                                     L2_DataNotUsed=L2_DataSolnvalue;
                                     if ( L2_DataLargeBlock == 3) {
                                                 if (L2_DataNotUsed < 2304)                             L2_DataSubBlock=3;
                                                 if ((L2_DataNotUsed < 4608) && (L2_DataNotUsed >2303)) L2_DataSubBlock=2;
                                                 if ((L2_DataNotUsed < 6912) && (L2_DataNotUsed >4607)) L2_DataSubBlock=1;
                                                 if ((L2_DataNotUsed < 9216) && (L2_DataNotUsed >6911)) L2_DataSubBlock=0;
                                     }
                                     if ( L2_DataLargeBlock == 2) {
                                                 if ((L2_DataNotUsed < 11520) && (L2_DataNotUsed >9215))  L2_DataSubBlock=0;
                                                 if ((L2_DataNotUsed < 13824) && (L2_DataNotUsed >11519)) L2_DataSubBlock=1;
                                                 if ((L2_DataNotUsed < 16128) && (L2_DataNotUsed >13823)) L2_DataSubBlock=2;
                                                 if ((L2_DataNotUsed < 18432) && (L2_DataNotUsed >12127)) L2_DataSubBlock=3;
                                     }
                                     if ( L2_DataLargeBlock == 1) {
                                                 if ((L2_DataNotUsed < 20736) && (L2_DataNotUsed >18431)) L2_DataSubBlock=3;
                                                 if ((L2_DataNotUsed < 23040) && (L2_DataNotUsed >20735)) L2_DataSubBlock=2;
                                                 if ((L2_DataNotUsed < 25344) && (L2_DataNotUsed >23039)) L2_DataSubBlock=1;
                                                 if ((L2_DataNotUsed < 27648) && (L2_DataNotUsed >25343)) L2_DataSubBlock=0;
                                     }
                                     if ( L2_DataLargeBlock == 0) {
                                                 if ((L2_DataNotUsed < 29952) && (L2_DataNotUsed >27647)) L2_DataSubBlock=0;
                                                 if ((L2_DataNotUsed < 32256) && (L2_DataNotUsed >29951)) L2_DataSubBlock=1;
                                                 if ((L2_DataNotUsed < 34560) && (L2_DataNotUsed >32255)) L2_DataSubBlock=2;
                                                 if ((L2_DataNotUsed < 36864) && (L2_DataNotUsed >34559)) L2_DataSubBlock=3;
                                     }
                                     L2_DataNotUsed=0;
                          }  // Datachunk = 0
                         if (L2_DataChunk==1)  {
                                     L2_DataLargeBlock = ((L2_DataSolnvalue/9216) - 4);
                                     L2_DataNotUsed=L2_DataSolnvalue-36864;
                                     if ( L2_DataLargeBlock == 0) {
                                                 if (L2_DataNotUsed < 2304)                             L2_DataSubBlock=3;
                                                 if ((L2_DataNotUsed < 4608) && (L2_DataNotUsed >2303)) L2_DataSubBlock=2;
                                                 if ((L2_DataNotUsed < 6912) && (L2_DataNotUsed >4607)) L2_DataSubBlock=1;
                                                 if ((L2_DataNotUsed < 9216) && (L2_DataNotUsed >6911)) L2_DataSubBlock=0;
                                     }
                                     if ( L2_DataLargeBlock == 1) {
                                                 if ((L2_DataNotUsed < 11520) && (L2_DataNotUsed >9215))  L2_DataSubBlock=0;
                                                 if ((L2_DataNotUsed < 13824) && (L2_DataNotUsed >11519)) L2_DataSubBlock=1;
                                                 if ((L2_DataNotUsed < 16128) && (L2_DataNotUsed >13823)) L2_DataSubBlock=2;
                                                 if ((L2_DataNotUsed < 18432) && (L2_DataNotUsed >12127)) L2_DataSubBlock=3;
                                     }
                                     if ( L2_DataLargeBlock == 2) {
                                                 if ((L2_DataNotUsed < 20736) && (L2_DataNotUsed >18431)) L2_DataSubBlock=3;
                                                 if ((L2_DataNotUsed < 23040) && (L2_DataNotUsed >20735)) L2_DataSubBlock=2;
                                                 if ((L2_DataNotUsed < 25344) && (L2_DataNotUsed >23039)) L2_DataSubBlock=1;
                                                 if ((L2_DataNotUsed < 27648) && (L2_DataNotUsed >25343)) L2_DataSubBlock=0;
                                     }
                                     if ( L2_DataLargeBlock == 3) {
                                                 if ((L2_DataNotUsed < 29952) && (L2_DataNotUsed >27647)) L2_DataSubBlock=0;
                                                 if ((L2_DataNotUsed < 32256) && (L2_DataNotUsed >29951)) L2_DataSubBlock=1;
                                                 if ((L2_DataNotUsed < 34560) && (L2_DataNotUsed >32255)) L2_DataSubBlock=2;
                                                 if ((L2_DataNotUsed < 36864) && (L2_DataNotUsed >34559)) L2_DataSubBlock=3;
                                     }
                                     L2_DataNotUsed=0;
                          }  // Datachunk = 1

                          if ((L2_DataBlockid == 13) && ((L2_DataSolnvalue/144)%2))        L2_DataLR_array =1;     // Core 0
                          if ((L2_DataBlockid == 14) && (1 - (L2_DataSolnvalue/144)%2))    L2_DataLR_array =1;     // Core 1

                          // Core 0
                          if (L2_DataBlockid == 13) {
                               if (L2_DataLR_array == 0){
                                       L2_DataValue=(143 - (L2_DataValue%16));
				       if (L2_DataValue%2) L2_DataOdd_Even = 1;
                                } 
                                if (L2_DataLR_array == 1){
                                       if (L2_DataValue%2) L2_DataOdd_Even = 1;
                                } 
			  }
			  
                          // Core 1
                          if (L2_DataBlockid == 14) {
                               if (L2_DataLR_array == 1){
                                       L2_DataValue=(143 - (L2_DataValue%16));
				       if (L2_DataValue%2) L2_DataOdd_Even = 1;
                                } 
                                if (L2_DataLR_array == 0){
                                       if (L2_DataValue%2) L2_DataOdd_Even = 1;
                                } 
			  }


//  6:0					|	 6 5 4 3
//					|	 0 0 0 0   I/O  56, 48, 40, 32, 24, 16, 8, 0 
//					|	 0 0 0 1   I/O  57, 49, 41, 33, 25, 17, 9, 1 
//					|	 0 0 1 0   I/O  58, 50, 42, 34, 26, 18, 10, 2 
//					|	 0 0 1 1   I/O  59, 51, 43, 35, 27, 19, 11, 3 
//					|	 0 1 0 0   I/O  60, 52, 44, 36, 28, 20, 12, 4 
//					|	 0 1 0 1   I/O  61, 53, 45, 37, 29, 21, 13, 5 
//					|	 0 1 1 0   I/O  62, 54, 46, 38, 30, 22, 14, 6 
//					|	 0 1 1 1   I/O  63, 55, 47, 39, 31, 23, 15, 7
//					|	 1 0 0 0   I/O  Ecc Bits 
//                                Core 0                     Core 1                          
                        if (((L2_DataValue/16)==8) || ((L2_DataValue/16)==9)) L2_DataEccBit =0;
                        if (((L2_DataValue/16)==7) || ((L2_DataValue/16)==10)) L2_DataEccBit =1;
                        if (((L2_DataValue/16)==6) || ((L2_DataValue/16)==11)) L2_DataEccBit =2;
                        if (((L2_DataValue/16)==5) || ((L2_DataValue/16)==12)) L2_DataEccBit =3;
                        if (((L2_DataValue/16)==4) || ((L2_DataValue/16)==13)) L2_DataEccBit =4;
                        if (((L2_DataValue/16)==3) || ((L2_DataValue/16)==14)) L2_DataEccBit =5;
                        if (((L2_DataValue/16)==2) || ((L2_DataValue/16)==15)) L2_DataEccBit =6;
                        if (((L2_DataValue/16)==1) || ((L2_DataValue/16)==16)) L2_DataEccBit =7;
                        if (((L2_DataValue/16)==0) || ((L2_DataValue/16)==17)) L2_DataEccBit =8;
			
                        L2_DataValue=(L2_DataValue%16);

      			if (L2_DataAddress > -1) {  //Minus one indicates no data to program,
                     
                          	for (bit=0  ; bit < 3 ; bit++) {
                          	   	tmp = (L2_DataValue >> (bit+1)) & 0x00000001;
          				if (tmp) L2_DataImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
      		          	}
              		  	bitpos = 3;
                          	for (bit=0  ; bit < 4 ; bit++) {
                          	   	tmp = (L2_DataEccBit >> bit) & 0x00000001;
          				if (tmp) L2_DataImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
      		          	}
              		  	bitpos = 7;
                          	for (bit=0  ; bit < 1 ; bit++) {
                          	   	tmp = (L2_DataOdd_Even >> bit) & 0x00000001;
          				if (tmp) L2_DataImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
      		          	}
              		  	bitpos = 8;
                          	for (bit=0  ; bit < 1 ; bit++) {
                          	   	tmp = (L2_DataLR_array >> bit) & 0x00000001;
          				if (tmp) L2_DataImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
      		          	}
              		  	bitpos = 9;
      			  	for (bit=0 ; bit < 2; bit ++){
         				tmp = (L2_DataSubBlock >> bit) & 0x00000001;
         				if (tmp) L2_DataImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
              		  	bitpos = 11;
      			  	for (bit=0 ; bit < 2; bit ++){
         				tmp = (L2_DataLargeBlock >> bit) & 0x00000001;
         				if (tmp) L2_DataImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
              		  	bitpos = 13;
      			  	for (bit=0 ; bit < 1; bit ++){
         				tmp = ( L2_DataNotUsed >> bit) & 0x00000001;
         				if (tmp) L2_DataImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
              		  	bitpos = 14;
      			  	for (bit=0 ; bit < 3; bit ++){
         				tmp = ( L2_DataBank >> bit) & 0x00000001;
         				if (tmp) L2_DataImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
              		  	bitpos = 17;
      			  	for (bit=0 ; bit < 1; bit ++){
         				tmp = ( L2_DataRowCol >> bit) & 0x00000001;
         				if (tmp) L2_DataImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
              		  	bitpos = 18;
      			  	for (bit=0 ; bit < 1; bit ++){
         				tmp = ( L2_DataChunk >> bit) & 0x00000001;
         				if (tmp) L2_DataImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
         				bitpos++;
        		 	}
	      	         	bitpos = 23;
      			 	for (bit=0 ; bit < 5; bit ++){
             				tmp = (L2_DataBlockid >> bit) & 0x00000001;
         				if (tmp) L2_DataImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32); 
         				bitpos++;
			 	}
                          }  // For Valid Address 
             if (L2_DataDEB) {
             printf("DEBUG L2Data  : SolnNumber  Chunk      RowCol       Bank       LargeBlock    SubBlock   LeftRight   Odd_Even  EccBit   Solution \n");
             printf("DEBUG L2Data  :   %d         %d              %d          %d             %d            %d         %d        %d           %d        %d \n", 
                                             L2_DataSoln, L2_DataChunk, L2_DataRowCol, L2_DataBank, L2_DataLargeBlock, L2_DataSubBlock, L2_DataLR_array, L2_DataOdd_Even, L2_DataEccBit, L2_DataValue );
                 }
             break;
	     }  // For the Switch


}

void L3TagRoutine(int32 L3TagBlockid, int32 L3TagSoln, EV_RedunSolType L3TagType, int32 L3TagSolnvalue, int32 NumberCols, int32 NumberRows, FuseImage &L3TagImage, boolean L3TagDEB){

	     int32 bitpos =0;
             int32 tmp;
		//###########################################################
		//                  Row and Column Reapir Variables 
		//###########################################################
	     
	     int32 L3Tag_Way = 0;
             int32 L3Tag_LR = 0;                    
             int32 L3Tag_TB = 0;                    
	     int32 L3Tag_RowCol_Sel = 0;                 
	     int32 L3Tag_Bank_Temp = 0;                  
             int32 L3Tag_Bank = 0; 
             int32 L3Tag_Col_Array_Sel = 0; 
	     int32 L3Tag_Row_Large_Block_Temp = 0;    	
	     int32 L3Tag_Row_Large_Block = 0;  
	     int32 L3Tag_Row_Sub_Block_Temp = 0;    	
	     int32 L3Tag_Row_Sub_Block = 0;    	
             int32 L3Tag_Bank_LR = 0; 
             int32 L3Tag_Bank_LR_Temp = 0;                    
             int32 L3Tag_Bank_TB = 0;                    
             int32 L3Tag_Row_Temp = 0;                   
             int32 L3Tag_Row = 0;                        
             int32 L3Tag_Reg_Addr = 0; 
	     int32 Bit_19_18_7 = 0;
	     int32 Bit_17 = 0;
	     int32 Bit_16_15 = 0;
	     int32 Bit_14_13_12 = 0;
	     int32 Bit_11 = 0;
	     int32 Bit_10_9 = 0;
	     int32 Bit_6_to_0 = 0;
	     int32 Bit_14_13;
	     int32 Bit_12;
	     int32 Max_Row_Reg = 8;
//	     int32 bank_switch;     /*  defined but not used */
	     int32 Bit_19_18 = 0;
	     int32 Bit_7 = 0;
             int32 L3Tag_Col_SubArray_LR = 0;   
             int32 L3Tag_Col_SubArray_LR_Temp = 0;     
             int32 L3Tag_Def_Col = 0;     
             int32 L3Tag_4_Col_Replace_Sel = 0;     
             int32 L3Tag_Even_Odd_Col_Sel = 0; 
             int32 L3Tag_Even_Odd_Col_Sel_Temp = 0; 
             int32 L3Tag_Col_index = 0;     
	     
   	     double result2;
   	     double result;
   	     char ExprToSend[BUFSIZE];
	     char ExprToRecieve[BUFSIZE];
//	     char buff[BUFSIZE];    /* defined but not used */
	     char spec[BUFSIZE];
	     int32 value = -1 ;     	  
         int bit;
		 L3TagSoln;  /* defined but not used */
         NumberCols; /* defined but not used */
         NumberRows; /* defined but not used */
		   
		//###########################################################
		//                   Column Address Repair Table Array
		//###########################################################
	     int col_addr[4][52] =
	     			   {{ 8,7,6,2,1,0,43,42,41,40,39,38,37,36,35,34,33,32,31,30,29,28,27,26,25,24,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,0,1,2,6,7,8},
	     			    { 11,10,9,2,1,0,43,42,41,40,39,38,37,36,35,34,33,32,31,30,29,28,27,26,25,24,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,0,1,2,9,10,11},
	     			    { 14,13,12,2,1,0,43,42,41,40,39,38,37,36,35,34,33,32,31,30,29,28,27,26,25,24,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,0,1,2,12,13,14},
	     			    { 5,4,3,2,1,0,43,42,41,40,39,38,37,36,35,34,33,32,31,30,29,28,27,26,25,24,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,0,1,2,3,4,5}};
					
					
	     
//   	     char Way_String[BUFSIZE];  /* defined but not used */
   	     char Bank_String[BUFSIZE];
   	     char Bank_LR_String[BUFSIZE];
	     
	     // int32 TRUE = 1;
	     int32 Max_Reg_Flag;
             int32 TEMP62_DEF_COL = 0;
             int32 TEMP10_DEF_COL = 0;
             int32 TEMP_FLIP = 0;
             int32 TEMP_AAA = 0;
	     
    switch (L3TagType) {
        case EVM_RowSoln:
	

		//###########################################################
		//                  L3Tag Row/Col Selector 
		//###########################################################
		
		L3Tag_RowCol_Sel = 0;		//Row = 0 & Col = 1
		    
		Bit_17 = L3Tag_RowCol_Sel;                                               // Bit 17
		    
		//###########################################################
		//                  L3Tag Equations 
		//###########################################################
		
		L3Tag_LR = ( (L3TagSolnvalue % 2048)/ 1024 );			// 1 = Right  &  0 = Left
		L3Tag_TB = ( L3TagSolnvalue / 16383 );				// 1 = Bottom  &  0 = Top
		L3Tag_Row_Large_Block_Temp =  ( L3TagSolnvalue / 8192 );    	// 0 or 1  <---- comment error should be 0 to 3
		L3Tag_Row_Sub_Block_Temp =  ( (L3TagSolnvalue % 8192)/ 2048 );	// 0 to 3
		L3Tag_Bank_Temp =  ( (L3TagSolnvalue % 1024)/ 256 );		// 0 to 3
		
		//###########################################################
		//            		L3Tag Way
		//###########################################################
		
		if (( L3Tag_LR == 0 ) &&  ( L3Tag_TB == 0 )) { L3Tag_Way = 0 ;}
		if (( L3Tag_LR == 0 ) &&  ( L3Tag_TB == 1 )) { L3Tag_Way = 1 ;}
		if (( L3Tag_LR == 1 ) &&  ( L3Tag_TB == 0 )) { L3Tag_Way = 2 ;}
		if (( L3Tag_LR == 1 ) &&  ( L3Tag_TB == 1 )) { L3Tag_Way = 3 ;}
		Bit_16_15 = L3Tag_Way;                                                  // Bit 16:15
		
		//###########################################################
		//                  L3Tag Row Large Sub Block 
		//###########################################################
		if ( L3Tag_Row_Large_Block_Temp == 0 ){ L3Tag_Row_Large_Block = 0 ;}
		if ( L3Tag_Row_Large_Block_Temp == 1 ){ L3Tag_Row_Large_Block = 1 ;}
		if ( L3Tag_Row_Large_Block_Temp == 2 ){ L3Tag_Row_Large_Block = 1 ;}
		if ( L3Tag_Row_Large_Block_Temp == 3 ){ L3Tag_Row_Large_Block = 0 ;}
		
		Bit_11 = L3Tag_Row_Large_Block;                                         // Bit 11
		
		//###########################################################
		//                  L3Tag Bank 
		//###########################################################
//		if ( L3Tag_LR == 0 ) {
//		   if (( L3Tag_Bank_Temp == 0 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 6 ; L3Tag_Col_Array_Sel =  3;}
//		   if (( L3Tag_Bank_Temp == 0 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 7 ; L3Tag_Col_Array_Sel =  3;}
//		   if (( L3Tag_Bank_Temp == 1 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 4 ; L3Tag_Col_Array_Sel =  2;}
//		   if (( L3Tag_Bank_Temp == 1 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 5 ; L3Tag_Col_Array_Sel =  2;}
//		   if (( L3Tag_Bank_Temp == 2 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 2 ; L3Tag_Col_Array_Sel =  1;}
//		   if (( L3Tag_Bank_Temp == 2 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 3 ; L3Tag_Col_Array_Sel =  1;}
//		   if (( L3Tag_Bank_Temp == 3 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 0 ; L3Tag_Col_Array_Sel =  0;}
//		   if (( L3Tag_Bank_Temp == 3 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 1 ; L3Tag_Col_Array_Sel =  0;}
//		}
//		
//		if ( L3Tag_LR == 1 ) {
//		   if (( L3Tag_Bank_Temp == 0 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 0 ; L3Tag_Col_Array_Sel =  0;}
//		   if (( L3Tag_Bank_Temp == 0 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 1 ; L3Tag_Col_Array_Sel =  0;}
//		   if (( L3Tag_Bank_Temp == 1 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 2 ; L3Tag_Col_Array_Sel =  1;}
//		   if (( L3Tag_Bank_Temp == 1 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 3 ; L3Tag_Col_Array_Sel =  1;}
//		   if (( L3Tag_Bank_Temp == 2 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 4 ; L3Tag_Col_Array_Sel =  2;}
//		   if (( L3Tag_Bank_Temp == 2 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 5 ; L3Tag_Col_Array_Sel =  2;}
//		   if (( L3Tag_Bank_Temp == 3 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 6 ; L3Tag_Col_Array_Sel =  3;}
//		   if (( L3Tag_Bank_Temp == 3 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 7 ; L3Tag_Col_Array_Sel =  3;}
//		}

		if ( L3Tag_Way == 0 ) { 
		   if (( L3Tag_Bank_Temp == 0 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 6 ; L3Tag_Col_Array_Sel =  3;}
		   if (( L3Tag_Bank_Temp == 0 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 7 ; L3Tag_Col_Array_Sel =  3;}
		   if (( L3Tag_Bank_Temp == 1 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 4 ; L3Tag_Col_Array_Sel =  2;}
		   if (( L3Tag_Bank_Temp == 1 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 5 ; L3Tag_Col_Array_Sel =  2;}
		   if (( L3Tag_Bank_Temp == 2 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 2 ; L3Tag_Col_Array_Sel =  1;}
		   if (( L3Tag_Bank_Temp == 2 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 3 ; L3Tag_Col_Array_Sel =  1;}
		   if (( L3Tag_Bank_Temp == 3 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 0 ; L3Tag_Col_Array_Sel =  0;}
		   if (( L3Tag_Bank_Temp == 3 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 1 ; L3Tag_Col_Array_Sel =  0;}
                }		
		if ( L3Tag_Way == 1 ) {
		   if (( L3Tag_Bank_Temp == 0 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 6 ; L3Tag_Col_Array_Sel =  3;}
		   if (( L3Tag_Bank_Temp == 0 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 7 ; L3Tag_Col_Array_Sel =  3;}
		   if (( L3Tag_Bank_Temp == 1 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 4 ; L3Tag_Col_Array_Sel =  2;}
		   if (( L3Tag_Bank_Temp == 1 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 5 ; L3Tag_Col_Array_Sel =  2;}
		   if (( L3Tag_Bank_Temp == 2 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 2 ; L3Tag_Col_Array_Sel =  1;}
		   if (( L3Tag_Bank_Temp == 2 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 3 ; L3Tag_Col_Array_Sel =  1;}
		   if (( L3Tag_Bank_Temp == 3 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 0 ; L3Tag_Col_Array_Sel =  0;}
		   if (( L3Tag_Bank_Temp == 3 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 1 ; L3Tag_Col_Array_Sel =  0;}
		}
		if ( L3Tag_Way == 2 ) {		
		   if (( L3Tag_Bank_Temp == 0 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 0 ; L3Tag_Col_Array_Sel =  0;}
		   if (( L3Tag_Bank_Temp == 0 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 1 ; L3Tag_Col_Array_Sel =  0;}
		   if (( L3Tag_Bank_Temp == 1 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 2 ; L3Tag_Col_Array_Sel =  1;}
		   if (( L3Tag_Bank_Temp == 1 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 3 ; L3Tag_Col_Array_Sel =  1;}
		   if (( L3Tag_Bank_Temp == 2 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 4 ; L3Tag_Col_Array_Sel =  2;}
		   if (( L3Tag_Bank_Temp == 2 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 5 ; L3Tag_Col_Array_Sel =  2;}
		   if (( L3Tag_Bank_Temp == 3 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 6 ; L3Tag_Col_Array_Sel =  3;}
		   if (( L3Tag_Bank_Temp == 3 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 7 ; L3Tag_Col_Array_Sel =  3;}
		}
		if ( L3Tag_Way == 3 ) {		
		   if (( L3Tag_Bank_Temp == 0 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 0 ; L3Tag_Col_Array_Sel =  0;}
		   if (( L3Tag_Bank_Temp == 0 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 1 ; L3Tag_Col_Array_Sel =  0;}
		   if (( L3Tag_Bank_Temp == 1 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 2 ; L3Tag_Col_Array_Sel =  1;}
		   if (( L3Tag_Bank_Temp == 1 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 3 ; L3Tag_Col_Array_Sel =  1;}
		   if (( L3Tag_Bank_Temp == 2 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 4 ; L3Tag_Col_Array_Sel =  2;}
		   if (( L3Tag_Bank_Temp == 2 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 5 ; L3Tag_Col_Array_Sel =  2;}
		   if (( L3Tag_Bank_Temp == 3 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 6 ; L3Tag_Col_Array_Sel =  3;}
		   if (( L3Tag_Bank_Temp == 3 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 7 ; L3Tag_Col_Array_Sel =  3;}
		}
				
		Bit_14_13 = L3Tag_Col_Array_Sel;                                        // Bit 14:13
		
		// ---- Hai added this for P1.1 fix row repair on April 19 2004 ----------
		if ( L3Tag_Col_Array_Sel == 0 ) Bit_14_13 =  1;
		if ( L3Tag_Col_Array_Sel == 1 ) Bit_14_13 =  0;
		if ( L3Tag_Col_Array_Sel == 2 ) Bit_14_13 =  3;
		if ( L3Tag_Col_Array_Sel == 3 ) Bit_14_13 =  2;
                // ----------------------------------------------------------------------- 		
		
		//###########################################################
		//                  L3Tag Left or Right of Bank 
		//###########################################################
		L3Tag_Bank_LR_Temp = ( (L3TagSolnvalue % 256)/ 128 );

		if ( L3Tag_LR == 0 ) {
		    L3Tag_Bank_LR = L3Tag_Bank_LR_Temp;			
		}

		if ( L3Tag_LR == 1 ) {
		    L3Tag_Bank_LR = 1 - L3Tag_Bank_LR_Temp;			
		}
		 		
		Bit_12 = L3Tag_Bank_LR;                                                 // Bit 12
		
		//###########################################################
		//                  L3Tag Row Sub Block 
		//###########################################################
		
		L3Tag_Row_Sub_Block_Temp = ( (L3TagSolnvalue % 8192)/ 2048 );
					
		if (L3Tag_TB == 0 ) {
			if (L3Tag_Row_Large_Block == 0 ){
        			switch(L3Tag_Row_Sub_Block_Temp) {
	   				case 0:   L3Tag_Row_Sub_Block = 3;
	             			break;
	   				case 1:   L3Tag_Row_Sub_Block = 2;
	             			break;
	   				case 2:   L3Tag_Row_Sub_Block = 1;
	             			break;
	   				case 3:   L3Tag_Row_Sub_Block = 0;
	             			break;
					default:  printf("\nWarning: No Row Sub Block....");
        							}
							}		
			if (L3Tag_Row_Large_Block == 1 ){
        			switch(L3Tag_Row_Sub_Block_Temp) {
	   				case 0:   L3Tag_Row_Sub_Block = 0;
	             			break;
	   				case 1:   L3Tag_Row_Sub_Block = 1;
	             			break;
	   				case 2:   L3Tag_Row_Sub_Block = 2;
	             			break;
	   				case 3:   L3Tag_Row_Sub_Block = 3;
	             			break;
					default:  printf("\nWarning: No Row Sub Block....");
        							}
							}		
				} // L3Tag Top/Bottom		
		if (L3Tag_TB == 1 ) {
			if (L3Tag_Row_Large_Block == 1 ){
        			switch(L3Tag_Row_Sub_Block_Temp) {
	   				case 0:   L3Tag_Row_Sub_Block = 3;
	             			break;
	   				case 1:   L3Tag_Row_Sub_Block = 2;
	             			break;
	   				case 2:   L3Tag_Row_Sub_Block = 1;
	             			break;
	   				case 3:   L3Tag_Row_Sub_Block = 0;
	             			break;
					default:  printf("\nWarning: No Row Sub Block....");
        							} // Row Sub Block
							} // Row Large Block
			if (L3Tag_Row_Large_Block == 0 ){
        			switch(L3Tag_Row_Sub_Block_Temp) {
	   				case 0:   L3Tag_Row_Sub_Block = 0;
	             			break;
	   				case 1:   L3Tag_Row_Sub_Block = 1;
	             			break;
	   				case 2:   L3Tag_Row_Sub_Block = 2;
	             			break;
	   				case 3:   L3Tag_Row_Sub_Block = 3;
	             			break;
					default:  printf("\nWarning: No Row Sub Block....");
        							} // Row Sub Block
							} // Row Large Block
				} // L3Tag Top/Bottom	
		
		Bit_10_9 = L3Tag_Row_Sub_Block ;                                                    // Bit 10:9
		
		//###########################################################
		//                  L3Tag Defective Row Address 
		//###########################################################
		L3Tag_Row_Temp = L3TagSolnvalue % 128 ;
		
        			switch(L3Tag_Row_Sub_Block_Temp) {
	   				case 0:   L3Tag_Row = 127 - L3Tag_Row_Temp ;
	             			break;
	   				case 1:   L3Tag_Row = L3Tag_Row_Temp ;
	             			break;
	   				case 2:   L3Tag_Row = 127 - L3Tag_Row_Temp ;
	             			break;
	   				case 3:   L3Tag_Row = L3Tag_Row_Temp ;
	             			break;
					default:  printf("\nWarning: No Row Addess....");
        							} 
		
		Bit_6_to_0 = L3Tag_Row ;                                                            // Bit 6:0
		
		//###########################################################
		//                  L3Tag Reg Address (1 of 8)
		//###########################################################
		
		
		if ( L3Tag_Bank == 0 ) { sprintf( Bank_String, "01" ); }
		if ( L3Tag_Bank == 1 ) { sprintf( Bank_String, "01" ); }
		if ( L3Tag_Bank == 2 ) { sprintf( Bank_String, "23" ); }
		if ( L3Tag_Bank == 3 ) { sprintf( Bank_String, "23" ); }
		if ( L3Tag_Bank == 4 ) { sprintf( Bank_String, "45" ); }
		if ( L3Tag_Bank == 5 ) { sprintf( Bank_String, "45" ); }
		if ( L3Tag_Bank == 6 ) { sprintf( Bank_String, "67" ); }
		if ( L3Tag_Bank == 7 ) { sprintf( Bank_String, "67" ); }
		if ( L3Tag_Bank_LR_Temp == 0) { sprintf(Bank_LR_String, "L" ); }
		if ( L3Tag_Bank_LR_Temp == 1) { sprintf(Bank_LR_String, "R" ); }
		
		
		
   		sprintf(spec, "Way%d_Bank_%s_%s",L3Tag_Way,Bank_String,Bank_LR_String);
		//printf("TA Spec to recieve string:  %sd ",spec);
   
     		if (InstantExpr((const char *)spec, EXPR_INTEGER, result,  ExprToRecieve, BUFSIZE)) 
       		 //strcpy (value, ExprToRecieve);
		//printf("TA Spec Array:  %d ",result);
		
		//printf("TA Spec Array:  %d ",result);
		result++;
		value = result;
                sprintf(ExprToSend, "%d->%s",value,spec);

                if (L3TagDEB) fprintf(stderr, "UpdateSpec: Attempting to set %s = %d\n",spec,value);

                if (InstantExpr((const char *)spec, EXPR_INTEGER, result,  ExprToRecieve, BUFSIZE)) {
                if (InstantExpr((const char *)ExprToSend,EXPR_INTEGER,result,ExprToRecieve,BUFSIZE))
		   {
                       printf("Set Spec:  %s\n\n",ExprToSend);
                   }
                } else {
                   if (L3TagDEB) printf("****WARNING:following spec is not declared: %s\n",result2);
                }

		
		if ( value >= Max_Row_Reg ) { Max_Reg_Flag = 1 ; }

		L3Tag_Reg_Addr = value ;
		
		//###########################################################
		//                  L3Tag Reg Address MSB and LSB  Extract
		//###########################################################
			
				Bit_19_18 = ( L3Tag_Reg_Addr & 0x06 ) ;
				Bit_7 =( L3Tag_Reg_Addr & 0x01 );
		
		
	
	      if (L3TagDEB) {
//            printf("DEBUG1  :     L3Tag_Row    ----- L3Tag_Row_Sub_Block  	 L3Tag_Row_Large_Block     L3Tag_Bank_LR	 Bit_14_13     L3Tag_Way 	%s\n",spec);
//            printf("DEBUG1  : 	   %d		   %d		                  %d		          %d		         %d  	             %d	               %d\n\n", L3Tag_Row,L3Tag_Row_Sub_Block,L3Tag_Row_Large_Block,L3Tag_Bank_LR, Bit_14_13, L3Tag_Way,L3Tag_Reg_Addr);       

	      printf("DEBUG1  :     %s    L3Tag_Way     L3Tag_Col_Array_Sel       L3Tag_Bank_LR      L3Tag_Row_Large_Block       L3Tag_Row_Sub_Block      L3Tag_Row  \n",spec);
              printf("DEBUG1  : 	   %d		   %d		                  %d		          %d		         %d  	             %d	               %d\n\n", L3Tag_Reg_Addr,L3Tag_Way,Bit_14_13,L3Tag_Bank_LR,L3Tag_Row_Large_Block,L3Tag_Row_Sub_Block,L3Tag_Row);
			      }
     		      if (L3Tag_Row > -1) {  //Minus one indicates no data to program,
                  
     		      for (bit=0  ; bit < 7 ; bit++) {		   // Row Index of Defective row for repair
     		      tmp = (L3Tag_Row >> bit) & 0x00000001;
     		      if (tmp) L3TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
     		      bitpos++;
     		      }
	
     		      bitpos = 7;
     		      for (bit=0 ; bit < 1; bit ++){			  // Row Reg Upper LSB bits 7
     		      tmp = ( Bit_7 >> bit) & 0x00000001;
     		      if (tmp) L3TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
     		      bitpos++;
     		      }
	
	
     		      bitpos = 9;
     		      for (bit=0 ; bit < 2; bit ++){			  // Row Sub Block 0-3
     		      tmp = ( L3Tag_Row_Sub_Block >> bit) & 0x00000001;
     		      if (tmp) L3TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
     		      bitpos++;
     		      }
	
     		      bitpos = 11;
     		      for (bit=0 ; bit < 1; bit ++){			  // Row Large Block 0-1
     		      tmp = ( L3Tag_Row_Large_Block >> bit) & 0x00000001;
     		      if (tmp) L3TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
     		      bitpos++;
     		      }
	  
	  
     		      bitpos = 12;
     		      for (bit=0 ; bit < 1; bit ++){			  // Bit 12 of Col Selector for L/R of Bank
     		      tmp = ( L3Tag_Bank_LR >> bit) & 0x00000001;
     		      if (tmp) L3TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
     		      bitpos++;
     		      }
	  
     		      bitpos = 13;
     		      for (bit=0 ; bit < 2; bit ++){			  // Bit 13 & 14 of Col Selector
     		      tmp = ( Bit_14_13 >> bit) & 0x00000001;
     		      if (tmp) L3TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
     		      bitpos++;
     		      }
	  
     		      bitpos = 15;
     		      for (bit=0 ; bit < 2; bit ++){			  // Way Selector
     		      tmp = ( L3Tag_Way >> bit) & 0x00000001;
     		      if (tmp) L3TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
     		      bitpos++;
     		      }
	  
     		      bitpos = 17;
     		      for (bit=0 ; bit < 1; bit ++){			  // Bit 12 of Col Selector for L/R of Bank
     		      tmp = ( L3Tag_RowCol_Sel >> bit) & 0x00000001;
     		      if (tmp) L3TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
     		      bitpos++;
     		      }
	
     		      bitpos = 18;
     		      for (bit=0 ; bit < 2; bit ++){			  // Row Reg Upper MSB bits bit 18 & 19
     		      tmp = ( Bit_19_18 >> bit) & 0x00000001;
     		      if (tmp) L3TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
     		      bitpos++;
     		      }
	    
  	      	      bitpos = 23;
      		      for (bit=0 ; bit < 5; bit ++){
             	      tmp = (L3TagBlockid >> bit) & 0x00000001;
         	      if (tmp) L3TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32); 
         	      bitpos++;
		      }
 
      		      }   // Valid data
     		      break;
		     
        case EVM_ColSoln:

		//###########################################################
		//                  L3Tag Row/Col Selector 
		//###########################################################
		
		L3Tag_RowCol_Sel = 1;		//Row = 0 & Col = 1
		    
		Bit_17 = L3Tag_RowCol_Sel;                                                                             // Bit 17
		    
		//###########################################################
		//                  L3Tag Equations 
		//###########################################################
		
		L3Tag_LR = ( (L3TagSolnvalue % 6656)/ 3328 );			// 1 = Right  &  0 = Left
		L3Tag_TB = ( L3TagSolnvalue / 53248 );				// 1 = Bottom  &  0 = Top
		L3Tag_Row_Large_Block_Temp =  ( L3TagSolnvalue / 26624 );  	// 0 to 3
		L3Tag_Row_Sub_Block_Temp =  ( (L3TagSolnvalue % 26624)/ 6656 );	// 0 to 3
		L3Tag_Bank_Temp =  ( (L3TagSolnvalue % 3328)/ 832 );		// 0 to 3
		
		//###########################################################
		//            		L3Tag Way
		//###########################################################
		
		if (( L3Tag_LR == 0 ) &&  ( L3Tag_TB == 0 )) { L3Tag_Way = 0 ;}
		if (( L3Tag_LR == 0 ) &&  ( L3Tag_TB == 1 )) { L3Tag_Way = 1 ;}
		if (( L3Tag_LR == 1 ) &&  ( L3Tag_TB == 0 )) { L3Tag_Way = 2 ;}
		if (( L3Tag_LR == 1 ) &&  ( L3Tag_TB == 1 )) { L3Tag_Way = 3 ;}
                printf("L3Tag_LR :%d	L3Tag_TB :%d	L3Tag_Way :%d L3Tag_Row_Large_Block_Temp :%d	L3Tag_Row_Sub_Block_Temp :%d	L3Tag_Bank_Temp :%d\n\n", L3Tag_LR,L3Tag_TB,L3Tag_Way,L3Tag_Row_Large_Block_Temp,L3Tag_Row_Sub_Block_Temp, L3Tag_Bank_Temp);       

		Bit_16_15 = L3Tag_Way;                                                                                 // Bit 16:15
		
		//###########################################################
		//                  L3Tag Row Large Sub Block 
		//###########################################################
 
		if ( L3Tag_Row_Large_Block_Temp == 0 ){ L3Tag_Row_Large_Block = 0 ;}
		if ( L3Tag_Row_Large_Block_Temp == 1 ){ L3Tag_Row_Large_Block = 1 ;}
		if ( L3Tag_Row_Large_Block_Temp == 2 ){ L3Tag_Row_Large_Block = 1 ;}
		if ( L3Tag_Row_Large_Block_Temp == 3 ){ L3Tag_Row_Large_Block = 0 ;}
 
		Bit_11 = L3Tag_Row_Large_Block;                                                                       // Bit 11
		
		//###########################################################
		//                  L3Tag Bank 
		//###########################################################
//		if ( L3Tag_LR == 0 ) {		
//		   if (( L3Tag_Bank_Temp == 0 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 6 ; L3Tag_Col_Array_Sel =  3;}
//		   if (( L3Tag_Bank_Temp == 0 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 7 ; L3Tag_Col_Array_Sel =  3;}
//		   if (( L3Tag_Bank_Temp == 1 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 4 ; L3Tag_Col_Array_Sel =  2;}
//		   if (( L3Tag_Bank_Temp == 1 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 5 ; L3Tag_Col_Array_Sel =  2;}
//		   if (( L3Tag_Bank_Temp == 2 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 2 ; L3Tag_Col_Array_Sel =  1;}
//		   if (( L3Tag_Bank_Temp == 2 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 3 ; L3Tag_Col_Array_Sel =  1;}
//		   if (( L3Tag_Bank_Temp == 3 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 0 ; L3Tag_Col_Array_Sel =  0;}
//		   if (( L3Tag_Bank_Temp == 3 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 1 ; L3Tag_Col_Array_Sel =  0;}
//		}
//		
//		if ( L3Tag_LR == 1 ) {
//		   if (( L3Tag_Bank_Temp == 0 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 0 ; L3Tag_Col_Array_Sel =  0;}
//		   if (( L3Tag_Bank_Temp == 0 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 1 ; L3Tag_Col_Array_Sel =  0;}
//		   if (( L3Tag_Bank_Temp == 1 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 2 ; L3Tag_Col_Array_Sel =  1;}
//		   if (( L3Tag_Bank_Temp == 1 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 3 ; L3Tag_Col_Array_Sel =  1;}
//		   if (( L3Tag_Bank_Temp == 2 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 4 ; L3Tag_Col_Array_Sel =  2;}
//		   if (( L3Tag_Bank_Temp == 2 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 5 ; L3Tag_Col_Array_Sel =  2;}
//		   if (( L3Tag_Bank_Temp == 3 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 6 ; L3Tag_Col_Array_Sel =  3;}
//		   if (( L3Tag_Bank_Temp == 3 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 7 ; L3Tag_Col_Array_Sel =  3;}
//		}

		if ( L3Tag_Way == 0 ) { 
		   if (( L3Tag_Bank_Temp == 0 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 6 ; L3Tag_Col_Array_Sel =  3;}
		   if (( L3Tag_Bank_Temp == 0 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 7 ; L3Tag_Col_Array_Sel =  3;}
		   if (( L3Tag_Bank_Temp == 1 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 4 ; L3Tag_Col_Array_Sel =  2;}
		   if (( L3Tag_Bank_Temp == 1 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 5 ; L3Tag_Col_Array_Sel =  2;}
		   if (( L3Tag_Bank_Temp == 2 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 2 ; L3Tag_Col_Array_Sel =  1;}
		   if (( L3Tag_Bank_Temp == 2 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 3 ; L3Tag_Col_Array_Sel =  1;}
		   if (( L3Tag_Bank_Temp == 3 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 0 ; L3Tag_Col_Array_Sel =  0;}
		   if (( L3Tag_Bank_Temp == 3 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 1 ; L3Tag_Col_Array_Sel =  0;}
                }		
		if ( L3Tag_Way == 1 ) {
		   if (( L3Tag_Bank_Temp == 0 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 6 ; L3Tag_Col_Array_Sel =  3;}
		   if (( L3Tag_Bank_Temp == 0 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 7 ; L3Tag_Col_Array_Sel =  3;}
		   if (( L3Tag_Bank_Temp == 1 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 4 ; L3Tag_Col_Array_Sel =  2;}
		   if (( L3Tag_Bank_Temp == 1 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 5 ; L3Tag_Col_Array_Sel =  2;}
		   if (( L3Tag_Bank_Temp == 2 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 2 ; L3Tag_Col_Array_Sel =  1;}
		   if (( L3Tag_Bank_Temp == 2 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 3 ; L3Tag_Col_Array_Sel =  1;}
		   if (( L3Tag_Bank_Temp == 3 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 0 ; L3Tag_Col_Array_Sel =  0;}
		   if (( L3Tag_Bank_Temp == 3 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 1 ; L3Tag_Col_Array_Sel =  0;}
		}
		if ( L3Tag_Way == 2 ) {		
		   if (( L3Tag_Bank_Temp == 0 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 0 ; L3Tag_Col_Array_Sel =  0;}
		   if (( L3Tag_Bank_Temp == 0 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 1 ; L3Tag_Col_Array_Sel =  0;}
		   if (( L3Tag_Bank_Temp == 1 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 2 ; L3Tag_Col_Array_Sel =  1;}
		   if (( L3Tag_Bank_Temp == 1 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 3 ; L3Tag_Col_Array_Sel =  1;}
		   if (( L3Tag_Bank_Temp == 2 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 4 ; L3Tag_Col_Array_Sel =  2;}
		   if (( L3Tag_Bank_Temp == 2 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 5 ; L3Tag_Col_Array_Sel =  2;}
		   if (( L3Tag_Bank_Temp == 3 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 6 ; L3Tag_Col_Array_Sel =  3;}
		   if (( L3Tag_Bank_Temp == 3 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 7 ; L3Tag_Col_Array_Sel =  3;}
		}
		if ( L3Tag_Way == 3 ) {		
		   if (( L3Tag_Bank_Temp == 0 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 0 ; L3Tag_Col_Array_Sel =  0;}
		   if (( L3Tag_Bank_Temp == 0 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 1 ; L3Tag_Col_Array_Sel =  0;}
		   if (( L3Tag_Bank_Temp == 1 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 2 ; L3Tag_Col_Array_Sel =  1;}
		   if (( L3Tag_Bank_Temp == 1 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 3 ; L3Tag_Col_Array_Sel =  1;}
		   if (( L3Tag_Bank_Temp == 2 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 4 ; L3Tag_Col_Array_Sel =  2;}
		   if (( L3Tag_Bank_Temp == 2 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 5 ; L3Tag_Col_Array_Sel =  2;}
		   if (( L3Tag_Bank_Temp == 3 ) && ( L3Tag_Row_Large_Block == 0 )) { L3Tag_Bank = 6 ; L3Tag_Col_Array_Sel =  3;}
		   if (( L3Tag_Bank_Temp == 3 ) && ( L3Tag_Row_Large_Block == 1 )) { L3Tag_Bank = 7 ; L3Tag_Col_Array_Sel =  3;}
		}
 
 		Bit_14_13 = L3Tag_Col_Array_Sel;                                                                      // Bit 14:13           
		
		//###########################################################
		//                  L3Tag Left or Right of Bank 
		//###########################################################
		L3Tag_Bank_LR_Temp = ( (L3TagSolnvalue % 832)/ 416 );   // 0 or 1

		if ( L3Tag_LR == 0 ) {
		    L3Tag_Bank_LR = L3Tag_Bank_LR_Temp;			
		}

		if ( L3Tag_LR == 1 ) {
		    L3Tag_Bank_LR = 1 - L3Tag_Bank_LR_Temp;			
		}
		
		Bit_12 = L3Tag_Bank_LR;                                                                               // Bit 12
		
		//###########################################################
		//                  L3Tag Row Sub Block 
		//###########################################################
		
		L3Tag_Row_Sub_Block_Temp =  ( (L3TagSolnvalue % 26624)/ 6656 );	// 0 to 3
		
		if (L3Tag_TB == 0 ) {
			if (L3Tag_Row_Large_Block == 0 ){
        			switch(L3Tag_Row_Sub_Block_Temp) {
	   				case 0:   L3Tag_Row_Sub_Block = 3;
	             			break;
	   				case 1:   L3Tag_Row_Sub_Block = 2;
	             			break;
	   				case 2:   L3Tag_Row_Sub_Block = 1;
	             			break;
	   				case 3:   L3Tag_Row_Sub_Block = 0;
	             			break;
					default:  printf("\nWarning: No Row Sub Block....");
        							}
							}		
			if (L3Tag_Row_Large_Block == 1 ){
        			switch(L3Tag_Row_Sub_Block_Temp) {
	   				case 0:   L3Tag_Row_Sub_Block = 0;
	             			break;
	   				case 1:   L3Tag_Row_Sub_Block = 1;
	             			break;
	   				case 2:   L3Tag_Row_Sub_Block = 2;
	             			break;
	   				case 3:   L3Tag_Row_Sub_Block = 3;
	             			break;
					default:  printf("\nWarning: No Row Sub Block....");
        							}
							}		
				} // L3Tag Top/Bottom		
		if (L3Tag_TB == 1 ) {
			if (L3Tag_Row_Large_Block == 1 ){
        			switch(L3Tag_Row_Sub_Block_Temp) {
	   				case 0:   L3Tag_Row_Sub_Block = 3;
	             			break;
	   				case 1:   L3Tag_Row_Sub_Block = 2;
	             			break;
	   				case 2:   L3Tag_Row_Sub_Block = 1;
	             			break;
	   				case 3:   L3Tag_Row_Sub_Block = 0;
	             			break;
					default:  printf("\nWarning: No Row Sub Block....");
        							} // Row Sub Block
							} // Row Large Block
			if (L3Tag_Row_Large_Block == 0 ){
        			switch(L3Tag_Row_Sub_Block_Temp) {
	   				case 0:   L3Tag_Row_Sub_Block = 0;
	             			break;
	   				case 1:   L3Tag_Row_Sub_Block = 1;
	             			break;
	   				case 2:   L3Tag_Row_Sub_Block = 2;
	             			break;
	   				case 3:   L3Tag_Row_Sub_Block = 3;
	             			break;
					default:  printf("\nWarning: No Row Sub Block....");
        							} // Row Sub Block
							} // Row Large Block
				} // L3Tag Top/Bottom	
		
		Bit_10_9 = L3Tag_Row_Sub_Block ;                                                                          // Bit 10:9

		//###########################################################
		//                  L3Tag Col Right or Left Sub Array
		//###########################################################
		
		L3Tag_Col_SubArray_LR_Temp = ( (L3TagSolnvalue % 416)/ 208 );

                if ( L3Tag_LR == 0 ) { L3Tag_Col_SubArray_LR = L3Tag_Col_SubArray_LR_Temp    ; }
		if ( L3Tag_LR == 1 ) { L3Tag_Col_SubArray_LR = 1- L3Tag_Col_SubArray_LR_Temp ; }                          // Bit 8

		L3Tag_4_Col_Replace_Sel = 0;
		Bit_7 = L3Tag_4_Col_Replace_Sel;                                                                          // Bit 7 = 0 all time
		
		//###########################################################
		//                  L3Tag Defective Col Address 
		//###########################################################
 		
		L3Tag_Col_index = ( (L3TagSolnvalue % 416)/ 8 );			// from 0 to 51		
		L3Tag_Def_Col = col_addr[ L3Tag_Way ][ L3Tag_Col_index ] ;		

                if ( L3Tag_Def_Col == 24 ) { TEMP62_DEF_COL = 0x00    ; }                                                 // Bit 6:2
                if ( L3Tag_Def_Col == 25 ) { TEMP62_DEF_COL = 0x01    ; }
                if ( L3Tag_Def_Col == 26 ) { TEMP62_DEF_COL = 0x02    ; }
                if ( L3Tag_Def_Col == 27 ) { TEMP62_DEF_COL = 0x03    ; }
                if ( L3Tag_Def_Col == 28 ) { TEMP62_DEF_COL = 0x04    ; }
                if ( L3Tag_Def_Col == 29 ) { TEMP62_DEF_COL = 0x05    ; }
                if ( L3Tag_Def_Col == 30 ) { TEMP62_DEF_COL = 0x06    ; }
                if ( L3Tag_Def_Col == 31 ) { TEMP62_DEF_COL = 0x07    ; }
                if ( L3Tag_Def_Col == 32 ) { TEMP62_DEF_COL = 0x08    ; }
                if ( L3Tag_Def_Col == 33 ) { TEMP62_DEF_COL = 0x09    ; }
                if ( L3Tag_Def_Col == 34 ) { TEMP62_DEF_COL = 0x0A    ; }
                if ( L3Tag_Def_Col == 35 ) { TEMP62_DEF_COL = 0x0B    ; }
                if ( L3Tag_Def_Col == 36 ) { TEMP62_DEF_COL = 0x0C    ; }
                if ( L3Tag_Def_Col == 37 ) { TEMP62_DEF_COL = 0x0D    ; }
                if ( L3Tag_Def_Col == 38 ) { TEMP62_DEF_COL = 0x0E    ; }
                if ( L3Tag_Def_Col == 39 ) { TEMP62_DEF_COL = 0x0F    ; }	
                if ( L3Tag_Def_Col == 40 ) { TEMP62_DEF_COL = 0x10    ; }
                if ( L3Tag_Def_Col == 41 ) { TEMP62_DEF_COL = 0x11    ; }
                if ( L3Tag_Def_Col == 42 ) { TEMP62_DEF_COL = 0x12    ; }
                if ( L3Tag_Def_Col == 43 ) { TEMP62_DEF_COL = 0x13    ; }
		
                if ( L3Tag_Def_Col == 0  ) { TEMP62_DEF_COL = 0x14    ; }
                if ( L3Tag_Def_Col == 1  ) { TEMP62_DEF_COL = 0x15    ; }
                if ( L3Tag_Def_Col == 2  ) { TEMP62_DEF_COL = 0x16    ; }

                if ( L3Tag_Def_Col == 3  ) { TEMP62_DEF_COL = 0x17    ; }  // all the same
                if ( L3Tag_Def_Col == 6  ) { TEMP62_DEF_COL = 0x17    ; }
                if ( L3Tag_Def_Col == 9  ) { TEMP62_DEF_COL = 0x17    ; }
                if ( L3Tag_Def_Col == 12 ) { TEMP62_DEF_COL = 0x17    ; }
		
                if ( L3Tag_Def_Col == 4  ) { TEMP62_DEF_COL = 0x18    ; }  // all the same
                if ( L3Tag_Def_Col == 7  ) { TEMP62_DEF_COL = 0x18    ; }
                if ( L3Tag_Def_Col == 10 ) { TEMP62_DEF_COL = 0x18    ; }
                if ( L3Tag_Def_Col == 13 ) { TEMP62_DEF_COL = 0x18    ; }

                if ( L3Tag_Def_Col == 5  ) { TEMP62_DEF_COL = 0x19    ; }  // all the same
                if ( L3Tag_Def_Col == 8  ) { TEMP62_DEF_COL = 0x19    ; }
                if ( L3Tag_Def_Col == 11 ) { TEMP62_DEF_COL = 0x19    ; }
                if ( L3Tag_Def_Col == 14 ) { TEMP62_DEF_COL = 0x19    ; }


                TEMP_AAA = (L3TagSolnvalue % 8) & 0x7 ;            // from 0 to 7
 
                if ( L3Tag_LR == 0 ) {
                    if ( L3Tag_Col_SubArray_LR == 0 ) {
		        TEMP_FLIP = (TEMP_AAA & 0x7) ^ 0x7     ;   // reverse from 7 to 0
		        TEMP10_DEF_COL = (TEMP_FLIP >> 1) & 0x3 ;                                                          // Bit 1:0		    
		    }	
                    if ( L3Tag_Col_SubArray_LR == 1 ) {
		        TEMP10_DEF_COL = (TEMP_AAA >> 1) & 0x3 ;
		    }	
 		}

                if ( L3Tag_LR == 1 ) {
                    if ( L3Tag_Col_SubArray_LR == 0 ) {
 		        TEMP10_DEF_COL = (TEMP_AAA >> 1) & 0x3 ;
  		    }	
                    if ( L3Tag_Col_SubArray_LR == 1 ) {
		        TEMP_FLIP = (TEMP_AAA & 0x7) ^ 0x7     ;   // reverse from 7 to 0
		        TEMP10_DEF_COL = (TEMP_FLIP >> 1) & 0x3 ;		    
		    }	
 		}
				
 		//###########################################################
		//                  L3Tag Col Odd or Even Col Selector
		//###########################################################
		
		L3Tag_Even_Odd_Col_Sel_Temp = ( L3TagSolnvalue % 2 );

                if ( L3Tag_LR == 0 ) { 		
                     if(  ( L3Tag_Col_SubArray_LR_Temp == 0 ) ) { L3Tag_Even_Odd_Col_Sel = 1 - L3Tag_Even_Odd_Col_Sel_Temp ; }    // Bit 18
		     if(  ( L3Tag_Col_SubArray_LR_Temp == 1 ) ) { L3Tag_Even_Odd_Col_Sel = L3Tag_Even_Odd_Col_Sel_Temp     ; }
		}
                if ( L3Tag_LR == 1 ) { 		
                     if(  ( L3Tag_Col_SubArray_LR_Temp == 0 ) ) { L3Tag_Even_Odd_Col_Sel = 1 - L3Tag_Even_Odd_Col_Sel_Temp ; } 
		     if(  ( L3Tag_Col_SubArray_LR_Temp == 1 ) ) { L3Tag_Even_Odd_Col_Sel = L3Tag_Even_Odd_Col_Sel_Temp     ; }
		}
				
		
if (L3TagDEB) {
// printf("DEBUG1  :     L3Tag_Def_Col     L3Tag_Row_Sub_Block  	 L3Tag_Row_Large_Block     L3Tag_Bank_LR	 L3Tag_Col_Array_Sel     L3Tag_Way 	L3Tag_Even_Odd_Col_Sel\n");
// printf("DEBUG1  : 	   %d		   %d		                  %d		          %d		         %d  	             %d	               %d\n\n", L3Tag_Def_Col,L3Tag_Row_Sub_Block,L3Tag_Row_Large_Block,L3Tag_Bank_LR, L3Tag_Col_Array_Sel, L3Tag_Way,L3Tag_Even_Odd_Col_Sel);       

   printf("DEBUG1  :     L3Tag_even_odd_col      L3Tag_row_col_sel    L3Tag_Way     L3Tag_Col_Array_Sel      L3Tag_Bank_LR      L3Tag_Row_Large_Block       L3Tag_Row_Sub_Block   L3Tag_LR_Sub_Array      BIT_7       BIT_6_2     BIT_1_0     \n");
   printf("DEBUG1  : 	   %d		       		%d            %d		      %d		                  %d  	                  %d	                     %d                 %d             %d            %d           %d\n\n", L3Tag_Even_Odd_Col_Sel , L3Tag_RowCol_Sel, L3Tag_Way, L3Tag_Col_Array_Sel, L3Tag_Bank_LR, L3Tag_Row_Large_Block, L3Tag_Row_Sub_Block, L3Tag_Col_SubArray_LR, Bit_7, TEMP62_DEF_COL, TEMP10_DEF_COL);       
 
}
 

     		if (L3Tag_Row > -1) {                                      // Minus one indicates no data to program,
                  
     		      for (bit=0  ; bit < 2 ; bit++) {		   // Row Index of Defective row for repair
     		      tmp = (TEMP10_DEF_COL >> bit) & 0x00000001;
     		      if (tmp) L3TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
     		      bitpos++;
     		      }

     		      bitpos = 2;
     		      for (bit=0  ; bit < 5 ; bit++) {		   // Row Index of Defective row for repair
     		      tmp = (TEMP62_DEF_COL >> bit) & 0x00000001;
     		      if (tmp) L3TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
     		      bitpos++;
     		      }
	
     		      bitpos = 7;
     		      for (bit=0 ; bit < 1; bit ++){			  // Row Reg Upper LSB bits 7
     		      tmp = ( Bit_7 >> bit) & 0x00000001;
     		      if (tmp) L3TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
     		      bitpos++;
     		      }
	
     		      bitpos = 8;
     		      for (bit=0 ; bit < 1; bit ++){			  // Row Reg Upper LSB bits 7
     		      tmp = ( L3Tag_Col_SubArray_LR >> bit) & 0x00000001;
     		      if (tmp) L3TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
     		      bitpos++;
     		      }

     		      bitpos = 9;
     		      for (bit=0 ; bit < 2; bit ++){			  // Row Sub Block 0-3
     		      tmp = ( L3Tag_Row_Sub_Block >> bit) & 0x00000001;
     		      if (tmp) L3TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
     		      bitpos++;
     		      }
	
     		      bitpos = 11;
     		      for (bit=0 ; bit < 1; bit ++){			  // Row Large Block 0-1
     		      tmp = ( L3Tag_Row_Large_Block >> bit) & 0x00000001;
     		      if (tmp) L3TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
     		      bitpos++;
     		      }
	  
	  
     		      bitpos = 12;
     		      for (bit=0 ; bit < 1; bit ++){			  // Bit 12 of Col Selector for L/R of Bank
     		      tmp = ( L3Tag_Bank_LR >> bit) & 0x00000001;
     		      if (tmp) L3TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
     		      bitpos++;
     		      }
	  
     		      bitpos = 13;
     		      for (bit=0 ; bit < 2; bit ++){			  // Bit 13 & 14 of Col Selector
     		      tmp = ( L3Tag_Col_Array_Sel >> bit) & 0x00000001;
     		      if (tmp) L3TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
     		      bitpos++;
     		      }
	  
     		      bitpos = 15;
     		      for (bit=0 ; bit < 2; bit ++){			  // Way Selector
     		      tmp = ( L3Tag_Way >> bit) & 0x00000001;
     		      if (tmp) L3TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
     		      bitpos++;
     		      }
	  
     		      bitpos = 17;
     		      for (bit=0 ; bit < 1; bit ++){			  // Bit 12 of Col Selector for L/R of Bank
     		      tmp = ( L3Tag_RowCol_Sel >> bit) & 0x00000001;
     		      if (tmp) L3TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
     		      bitpos++;
     		      }
	
     		      bitpos = 18;
     		      for (bit=0 ; bit < 1; bit ++){			  // Row Reg Upper MSB bits bit 18 & 19
     		      tmp = ( L3Tag_Even_Odd_Col_Sel >> bit) & 0x00000001;
     		      if (tmp) L3TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32);
     		      bitpos++;
     		      }
	    
			
  	      	      bitpos = 23;
      		      for (bit=0 ; bit < 5; bit ++){
             	      tmp = (L3TagBlockid >> bit) & 0x00000001;
         	      if (tmp) L3TagImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32); 
         	      bitpos++;
		      }

     		      }   // Valid data
		
     		      break;
		      
    		}// End of Switch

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

          printf("Set Spec in EFASpec:  %s\n\n",ExprToSend);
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
   int bit;
   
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
     int32 bitpos = 28;
      for (bit=0 ; bit < 1; bit ++){
         if (oneparity%2) ParityImage.Word[MAXWORDS-1-(bitpos/32)] |= 1 << (bitpos%32); 
         bitpos++;
	}
      bitpos = 29;
      for (bit=0 ; bit < 3; bit ++){
         tmp = (validbit >> bit) & 0x00000001;
         if (tmp) ParityImage.Word[MAXWORDS-1-(bitpos/32)] |= tmp << (bitpos%32); 
         bitpos++;
	}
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
      ZeroImage.Word[0]=0;
      OneImage.Word[0]=0xffffffff;
      int numpins = RowAddressPins.NumPins();
      for ( int i=0; i < numpins; i++){
	 EV_Pgid Pin = RowAddressPins.GetPin(i);
         int32 Instance = Pin.GetTCNum(1);
           
	 if (RowAddress >> i & 0x1){ 
            UpdateVectors( OneImage, Instance, patthrd , LOAD_REF_VEC, start_vec, offset, Pin,selected_vec,WordCount);
         } else { 
            UpdateVectors( ZeroImage, Instance, patthrd , LOAD_REF_VEC, start_vec, offset, Pin,selected_vec,WordCount);
         } //for the number of pins
     } 
}

void Clear_Cpm(evc_Pgid RowAddressPins, EV_Pgid DataIn, EfuseThreads patthrd, int32 offset, int32 start_vec)  {

      FuseImage ZeroImage ;
      int32 Wordcount=32;
      ZeroImage.Word[0]=0;
      if ((patthrd==READ_REG) || (patthrd==READ_REG2)) Wordcount=1;
      int numpins = RowAddressPins.NumPins();
      for (int clearcpm=0; clearcpm < numpins; clearcpm++ ){
            EV_Pgid Pin = RowAddressPins.GetPin(clearcpm);
            int32 Instance = Pin.GetTCNum(1);
            UpdateVectors( ZeroImage, Instance, patthrd , LOAD_REF_VEC, start_vec, offset, Pin,5,Wordcount);
      } 
      int32 Instance_DataIn = DataIn.GetTCNum(1);
      UpdateVectors( ZeroImage, Instance_DataIn, patthrd ,LOAD_REF_VEC,
                     start_vec, offset, DataIn, 2, Wordcount);
}

/******************** Start of Execute Routine ****************************************/


boolean TIEfuseRepair_Panther::Execute( void ){

double start_time =ev_GetTime();

   //############## Run common initialization routine:
    
   if(!EVt_MF_initialization((evm_BaseMFMethod*)this, TM_FUNCTIONAL, "TIEfuseRepair_Panther"))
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
    int32 Progbit29_31 = LOAD_ST_VEC + (29*4);                // 29 puts it in the 29th bit and 4 is the difference 
    FuseImage ZeroImage;                                      // Image_zero =0, used to compare and read all 0s 
    FuseImage ValidImage;                                     // ValidImage=7, for bit 29-31 
    FuseImage ImageToWrite[64];                               // ImageToWrite = Created from each Solution 
    FuseImage ImageToWrite_golden[64];                        // Golden Image for each Solution 
    FuseImage ImageFromRead[64];                              // Image Read in from Read routine
    FuseImage ImageFromRd_sim[64][10];                        // 2D array from the ReadDieId_file
    char buff[4096];                                          // used to seperate tokens 
    int specvalue = 0;                                        // Passes value to GlobCounter, 0 as default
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
    
    if (Blockid > 4) BId = BMC -> MemoryId ();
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
      int32 patoffvalue4  = Offsetvalue( Instance_Row, READ_REG2 );                 // Determine the offset of the Read routine
      int32 patoffvalue2 = Offsetvalue( Instance_DataIn, PROG_REG );              // Determine the offset of the Prog Routine

      int32 NumSolns = 0; 
      int32 Numcols  = 0; 
      int32 Numrows  = 0; 
      int32 NumXslice= 0; 
      int32 NumYslice= 0; 
      int32 PF_Status= 0;

      EV_RedunSolType solntype; 
//      int32 solnvalue, Instance =0, returntype =0, ret;  /* variable ret defined but not used */
      int32 solnvalue, Instance =0, returntype =0;
       
      evS_VMRedContSite &SiteRedunInfo = RDC[site -1];     
      
      NumSolns = SiteRedunInfo.Largest_assigned();
      Numcols  = SiteRedunInfo.GetRow();
      Numrows  = SiteRedunInfo.GetCol();
      NumXslice= SiteRedunInfo.Getnumxslices();
      NumYslice= SiteRedunInfo.Getnumyslices();
       	  
      if(DieId)  NumSolns = 1;
	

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
    int ii;
	for (ii=0;ii<MAXWORDS;ii++) ImageToWrite[soln].Word[ii]=0; 
          
        switch(Blockid) {
	   case 0:   ImageToWrite[soln].Word[0] = 0; /* No data */
	             break;
	   case 1:   ImageToWrite[soln].Word[0] = 0; /* No data */
	             break;
	   case 2:   SerialRoutine(2,ImageToWrite[soln]);                                                          /* Serial ID A */
	             break;
	   case 3:   SerialRoutine(3,ImageToWrite[soln]);                                                          /* Serial ID B */
	             break;
	   case 4:   SerialRoutine(4,ImageToWrite[soln]);                                                          /* Serial ID C */
	             break;
	   case 5:   ImageToWrite[soln].Word[0] = 0;                                                               /* Speed Data */
	             break;
	   case 6:   ImageToWrite[soln].Word[0] = 0;                                                               /* Program Version */
	             break;
	   case 7:   DcacheRoutine(7,soln,solntype, solnvalue,Numcols, Numrows, ImageToWrite[soln], Data_log);     /* Dcache Core 0 */
	             break;
	   case 8:   IcacheRoutine(8,soln,solntype, solnvalue,Numcols, Numrows, ImageToWrite[soln], Data_log);	   /* Icache Core 0 */
	             break;
 	   case 9:   T512_Routine(9,soln,solntype, solnvalue,Numcols, Numrows, ImageToWrite[soln], Data_log);      /* T512_11 */
	             break;
	   case 10:  T512_Routine(10,soln,solntype, solnvalue,Numcols, Numrows, ImageToWrite[soln], Data_log);      /* T512_12 */
	             break;
	   case 11:  T512_Routine(11,soln,solntype, solnvalue,Numcols, Numrows, ImageToWrite[soln], Data_log);      /* T512_13 */
	             break;
 	   case 12:  L2TagRoutine(12,soln,solntype, solnvalue,Numcols, Numrows, ImageToWrite[soln], Data_log);	    /* L2Tag */ 
 	             break;
           case 13:  L2_DataRoutine(13,soln,solntype, solnvalue,Numcols, Numrows, ImageToWrite[soln], Data_log);    /* L2Data Core 0 */
	             break;
           case 14:  L2_DataRoutine(14,soln,solntype, solnvalue,Numcols, Numrows, ImageToWrite[soln], Data_log);    /* L2Data Core 1 */
	             break;
  	   case 15:  L3TagRoutine(15,soln,solntype, solnvalue,Numcols, Numrows, ImageToWrite[soln], Data_log);	    /* L3Tag */   
 	             break;
 	   case 23:  DcacheRoutine(23,soln,solntype, solnvalue,Numcols, Numrows, ImageToWrite[soln], Data_log);     /* Dcache Core 1 */
	             break;
	   case 24:  IcacheRoutine(24,soln,solntype, solnvalue,Numcols, Numrows, ImageToWrite[soln], Data_log);	    /* Icache Core 1 */
	             break;
	   case 25:  T512_Routine(25,soln,solntype, solnvalue,Numcols, Numrows, ImageToWrite[soln], Data_log);      /* T512_21 */
	             break;
	   case 26:  T512_Routine(26,soln,solntype, solnvalue,Numcols, Numrows, ImageToWrite[soln], Data_log);      /* T512_22 */
	             break;
	   case 27:  T512_Routine(27,soln,solntype, solnvalue,Numcols, Numrows, ImageToWrite[soln], Data_log);      /* T512_23 */
	             break;
           default:  printf("\nWarning: No Valid BlockId....");
                     return ((int32) 7);
        }
        int32 Validbit1 =0;
        if (TIEFAsoft_FLAG)  Validbit1 =0; 
        if (SimulateRead)  Validbit1 =3; 
        ParityRoutine(ImageToWrite[soln],Validbit1);
     
       
        for (ii=0;ii<MAXWORDS;ii++) {
          ImageToWrite_golden[soln].Word[ii] = ImageToWrite[soln].Word[ii];
        }
 	

//      char specdata[BUFSIZE];  /* defined twice */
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
         
        if (DEBUG) printf("\nThe first value of Row_count = %d \n",GlobCounter);
	   

            if(GlobCounter == EFAROWSIZE){ 
            	printf("\nFAIL: Reached Maximum EFA ARRAYS [%d]\n", GlobCounter);
	    	return ((int32) 4);
            }
       
       
	/** Make Sure ImageToWrite has good solution **/ 
	int32 valid_imagetowrite = 0;
        /** Changed 31 to 32 to catch all 32 bits from this Routine - John 10/20/04 */
        CompareImages(ZeroImage, ImageToWrite_golden[soln], valid_imagetowrite, 0, 32);
            
	if (valid_imagetowrite) {

	  int32 validones = 0;
          int32 goodrows  = 0;
       
          while ((GlobCounter < EFAROWSIZE) && !(Do_Next_Sol)) {
	

            /** Update EFA Row Address to Prog Pattern **/
            UpdateRowAdrress(GlobCounter, Row_Address, READ_REG, patoffvalue, 40, 0, 1);                       // Update the CPM of the row of READ_REG to make sure it is zero
         
        
	    ReadDieId(ImageFromRead[GlobCounter], READ_REG, READ_ST_CYCLE, 
	              OutPin,GlobCounter);
      
	      boolean result = RunPat(READ_REG,TRUE,0);
            
            if (SimulateRead){
                ImageFromRead[GlobCounter]=ImageFromRd_sim[GlobCounter][0];
            }
      

            if (DEBUG) printf("\nRead Row %d in the EFA and see if all bits are equal to zero.",
	                       GlobCounter);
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
           /** Changed 31 to 32 to catch all 32 bits from this Routine - John 10/20/04 */
            CompareImages(ZeroImage, ImageFromRead[GlobCounter], bad_array,0, 32);


            /************************************/
	    /**   Start programming EFA Array  **/
	    /**   If EFA Array is empty        **/
	    /************************************/
	    if(!bad_array){
	    
               /** Update EFA Row Address to Prog Pattern **/
               UpdateRowAdrress(GlobCounter, Row_Address, PROG_REG, patoffvalue2, LOAD_ST_VEC, 5, 32);           // Update the CPM of the row of the PROG_REG
               
	       int32 numattemps = 0;

	       do {


                   if (numattemps==0) {

			UpdateVectors( ImageToWrite_golden[soln], Instance_DataIn, PROG_REG , 
			LOAD_REF_VEC, LOAD_ST_VEC, patoffvalue2,DataIn, 2, 32);                                   // Update the CPM of the PROG_ENABLE of the PRO_REG
			  if (PrintData1) {
				printf("\n ImagetoWriteG [%d]:\t", GlobCounter); 
				ImageToWrite_golden[soln].Print();
				if (SimulateRead) ImageToWrite_golden[soln].DecPrint();
			  } 
		   }
		   else {
// if defined (VX4)  ---- take out 07-05-2005 this VX250 bug
                        UpdateRowAdrress(GlobCounter, Row_Address, PROG_REG, patoffvalue2, LOAD_ST_VEC, 5, 32);
// endif

                  	UpdateVectors( ImageToWrite[soln], Instance_DataIn, PROG_REG , 
		                 LOAD_REF_VEC, LOAD_ST_VEC, patoffvalue2,DataIn, 2, 32);
                  
		    	if (PrintData1) {
                          printf("\n ImagetoWrite [%d]:\t", GlobCounter); 
	                  ImageToWrite[soln].Print();
	                  if (SimulateRead) ImageToWrite[soln].DecPrint();
                    	} 
                  } 
	          

                  result = RunPat(PROG_REG,TRUE,0);                                                         // Actual blow the efuse
         
	          if (!result) {
                     EVm_error("TIEfuseRepair_Panther::ERROR - Running the Efuse Pattern\n", 
		                __FILE__, __LINE__);
                     return (tm_rslt)FAIL;
                  }
     
                   UpdateRowAdrress(GlobCounter, Row_Address, READ_REG2, patoffvalue4, 40, 0, 1);                   // Updated the CPM of the row of READ_REG2

                  ReadDieId(ImageFromRead[GlobCounter], READ_REG2, READ_ST_CYCLE, 
		            OutPin,GlobCounter); 
	          RunPat(READ_REG2,TRUE,0);
                  for (int32 johnny=0;johnny<MAXWORDS;johnny++) {
                           if (numattemps ==5) ImageFromRead[GlobCounter].Word[johnny] = 0xfffffff;
                  } 
	          if (SimulateRead)ImageFromRead[GlobCounter]=ImageFromRd_sim[GlobCounter][numattemps];
                    if (PrintData1) {
                          printf("\nActual ImageFromRead[%d]:\t",GlobCounter);ImageFromRead[GlobCounter].Print();
                            if (SimulateRead) ImageFromRead[GlobCounter].DecPrint();
                                printf("\nActual  Bits  BLOWN  == : %d \n",NumFusesRead); // Fuse Success logging
        			// if(DieId) {    // Added for logging FUSEID to Testware - TA 
	   			// if (PrintData1) ImageFromRead[GlobCounter].DecTW_Store(GlobCounter);
        			//	}
                       }
                  /** Changed 28 to 29 to catch all 29 bits to include Parity bit - John 10/20/04 */
                  CompareImages(ImageFromRead[GlobCounter], ImageToWrite_golden[soln],
		                comp_result, 0, 29);
				
                  if (comp_result) {
                     if (SimulateRead) {
                            UpdateWriteImage( ImageToWrite_golden[soln], ImageFromRd_sim[GlobCounter][numattemps], 
		                       ImageToWrite[soln]);
                     } else {
                            UpdateWriteImage( ImageToWrite_golden[soln], ImageFromRead[GlobCounter], 
		                       ImageToWrite[soln]);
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
                     do {
                        if (!SimulateRead) { 
//  if VX4 then we have to update the CPM Address each time, if Vx250, then the address stays same -john 05/05/04
// if defined (VX4) ---  take out 07-05-2005 this is VX250 bug

//  Added next 4 lines to clear CPM for fixing VX250 bug
                           Clear_Cpm(Row_Address, Pin, READ_REG, patoffvalue, READ_ST_VEC);
                           Clear_Cpm(Row_Address, Pin, READ_REG2, patoffvalue4, READ_ST_VEC);
                           Clear_Cpm(Row_Address, Pin, PROG_REG, patoffvalue2, LOAD_ST_VEC);
                           Clear_Cpm(EnablePin, DataIn, PROG_REG, patoffvalue2, LOAD_ST_VEC);

                           UpdateRowAdrress(GlobCounter, Row_Address, PROG_REG, patoffvalue2, LOAD_ST_VEC, 5, 32);
// endif
                           UpdateVectors( ValidImage, Instance_DataIn, PROG_REG , 
		                  LOAD_REF_VEC,Progbit29_31, patoffvalue2,DataIn, 2, 3);
	                    // Progvalidbit = CountBits(ImageFromRead[GlobCounter],29,3);
                             // if (numattemps ==5) Progvalidbit = 3; 
                            result = RunPat(PROG_REG,TRUE,0);
	                   if (DEBUG) printf("\nValid Bit Prog\n");

                            UpdateRowAdrress(GlobCounter, Row_Address, READ_REG2, patoffvalue4, 40, 0, 1);
			    
                            ReadDieId(ImageFromRead[GlobCounter], READ_REG2, READ_ST_CYCLE, 
		                               OutPin,GlobCounter); 
	                   RunPat(READ_REG2,TRUE,0);
	                   Progvalidbit = CountBits(ImageFromRead[GlobCounter],29,3);
                           Validcounter++;
                        }
                        else {
                           UpdateVectors( ValidImage, Instance_DataIn, PROG_REG , 
		                 LOAD_REF_VEC,Progbit29_31, patoffvalue2,DataIn, 2, 3);
	                   Progvalidbit = CountBits(ImageFromRd_sim[GlobCounter][numattemps],29,3);
                           result = RunPat(PROG_REG,TRUE,0);
	                   if (DEBUG) printf("\nValid Bit Prog\n");
                           Validcounter++;
                        }
	                if (PrintData1) {
                               printf("\n\n FInal ImageFromRead after Valid \n");
                               printf("\nImageFromRead[%d]:\t",GlobCounter);ImageFromRead[GlobCounter].Print();
                               if (SimulateRead) ImageFromRead[GlobCounter].DecPrint();
                        }
                     } while(Validcounter < MaxNumAttempts && Progvalidbit <3);  // Aug 05 2004 Hai changed to 3 instead of 2
                       
		   
		     if (Progvalidbit<2){
	               printf(" \nWARNING :: Discard Chip  The number of Valid Bits Read = %d \n ",
		               Progvalidbit );
	               printf(" \nWARNING :: Discard Chip  The number of Attempts for Program Validbit= %d \n ",
		              Validcounter);

                       Clear_Cpm(Row_Address, Pin, READ_REG2, patoffvalue4, READ_ST_VEC );
                       Clear_Cpm(Row_Address, Pin, PROG_REG, patoffvalue2, LOAD_ST_VEC);
                       Clear_Cpm(EnablePin, DataIn, PROG_REG, patoffvalue2, LOAD_ST_VEC);
                       return ((int32) 5);
	             }  
	             else{
	               printf("\nThe number of Valid Bits Read = %d \n ", Progvalidbit);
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
	           UpdateGlobSpec("Row_Count", GlobCounter);
                     Clear_Cpm(Row_Address, Pin, READ_REG, patoffvalue, READ_ST_VEC);
                     Clear_Cpm(Row_Address, Pin, READ_REG2, patoffvalue4, READ_ST_VEC);
                     Clear_Cpm(Row_Address, Pin, PROG_REG, patoffvalue2, LOAD_ST_VEC);
                     Clear_Cpm(EnablePin, DataIn, PROG_REG, patoffvalue2, LOAD_ST_VEC);
 			BitCounter= BitCounter + CountBits(ImageToWrite_golden[soln],0,32);
                        if (PrintData1) printf("\n The Value of  Golden BitCounter is as FOLLOWS::: %d \n", BitCounter);
                        UpdateGlobSpec("GoldenFuseToBlow", BitCounter);
                        NumFusesRead = NumFusesRead + CountBits(ImageFromRead[GlobCounter],0,32);
                        UpdateGlobSpec("ActualFuseBlown", NumFusesRead);

		     double endtime =ev_GetTime();
		     double totaltime = endtime -start_time;
		     printf ("You have taken %f seconds to get to this Point.\n", fabs(totaltime));
	             return ((int32) 0);

		   }else {
		     printf("\nPASS: ROW[%d] programmed successfully!!\n", GlobCounter);
                     Do_Next_Sol = 1; 
		     program_bad = 0;
                     Clear_Cpm(Row_Address, Pin, READ_REG, patoffvalue, READ_ST_VEC );
                     Clear_Cpm(Row_Address, Pin, READ_REG2, patoffvalue4, READ_ST_VEC );
                     Clear_Cpm(Row_Address, Pin, PROG_REG, patoffvalue2, LOAD_ST_VEC);
                     Clear_Cpm(EnablePin, DataIn, PROG_REG, patoffvalue2, LOAD_ST_VEC);
                   }
		} else {
		   if(DieId){
	             printf("\nFAIL: Failed to program Serial_ID BlockID[%d]!!\n", Blockid);
		     
		     // Added for logging FUSEID to Testware - TA 
		     PF_Status = 1;
		     if (PrintData1) ImageFromRead[GlobCounter].DecTW_Store2(GlobCounter,Blockid,PF_Status);
		     
                     Clear_Cpm(Row_Address, Pin, READ_REG, patoffvalue, READ_ST_VEC );
                     Clear_Cpm(Row_Address, Pin, READ_REG2, patoffvalue4, READ_ST_VEC );
                     Clear_Cpm(Row_Address, Pin, PROG_REG, patoffvalue2, LOAD_ST_VEC);
                     Clear_Cpm(EnablePin, DataIn, PROG_REG, patoffvalue2, LOAD_ST_VEC);
   			
			// counter for fuses blown in DieID
                        BitCounter= BitCounter + CountBits(ImageToWrite_golden[soln],0,32);
 			if (PrintData1) printf("\n The Value of  Golden BitCounter is as FOLLOWS::: %d \n", BitCounter);
                        UpdateGlobSpec("GoldenFuseToBlow", BitCounter);
                        NumFusesRead = NumFusesRead + CountBits(ImageFromRead[GlobCounter],0,32);
                        UpdateGlobSpec("ActualFuseBlown", NumFusesRead);

		     double endtime =ev_GetTime();
		     double totaltime = endtime -start_time;
		     printf ("You have taken %f seconds to get to this Point.\n", fabs(totaltime));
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
                // dummyvar = sprintf(wordimagecreate,"%u", (ImageToWrite_golden[soln].Word[0] & 0x1fffffff));
		   dummyvar = sprintf(wordimagecreate,"%u", (ImageToWrite_golden[soln].Word[0] | 0xe0000000)); // "0xe0000000" for include valid bits  
                   sprintf(specdata,"EFA_desire_row%d",GlobCounter);
	           UpdateEFASpec(specdata, wordimagecreate);
                   GlobCounter++;
	           UpdateGlobSpec("Row_Count", GlobCounter);
                   // comeback to control counter
                   // if(GlobCounter == 64) return ((int32) 12);
		   // if(GlobCounter == 48) return ((int32) 12);    // changed for DOE to allow repairing only EFA row 0..47 by John 10/27/04.   This is the only place
		   if(GlobCounter > 39) return ((int32) 12);    // Hai changed on Jul 06 2005 limit the adaptive repair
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
            }  
  

           } //while (GlobCounter < EFAROWSIZE) 	     
	  
	  if((GlobCounter > EFAROWSIZE) && (soln< NumSolns)){
            Clear_Cpm(Row_Address, Pin, READ_REG, patoffvalue, READ_ST_VEC);
            Clear_Cpm(Row_Address, Pin, READ_REG2, patoffvalue4, READ_ST_VEC);
            Clear_Cpm(Row_Address, Pin, PROG_REG, patoffvalue2, LOAD_ST_VEC);
            Clear_Cpm(EnablePin, DataIn, PROG_REG, patoffvalue2, LOAD_ST_VEC);
	    printf("\nFAIL: Reached Maximum EFA ARRAYS [%d]\n", GlobCounter);
	    return ((int32) 4);
	  }
	  
	} //if (valid_imagetowrite) 
        else {
	  printf("\nWARNING: Bad Solution[%d] to program\n", GlobCounter) ;
          //   check with HAI to see if this should be exit condition
          // Clear_Cpm(Row_Address, Pin, READ_REG, patoffvalue, READ_ST_VEC);
          // Clear_Cpm(Row_Address, Pin, PROG_REG, patoffvalue2, LOAD_ST_VEC);
          // Clear_Cpm(EnablePin, DataIn, PROG_REG, patoffvalue2, LOAD_ST_VEC);
	  // return ((int32) 6);
	}
      } // else TIEFAsoftRepair

    } //for (soln = 0 ; soln< NumSolns ; soln++) 
         
      if (program_bad) {
	  printf("\nFAIL: EFA Programming failed!!");
	  printf("\nWARNING: Bad Solution[%d] to program\n", GlobCounter) ;
          Clear_Cpm(Row_Address, Pin, READ_REG, patoffvalue, READ_ST_VEC);
          Clear_Cpm(Row_Address, Pin, READ_REG2, patoffvalue4, READ_ST_VEC);
          Clear_Cpm(Row_Address, Pin, PROG_REG, patoffvalue2, LOAD_ST_VEC);
          Clear_Cpm(EnablePin, DataIn, PROG_REG, patoffvalue2, LOAD_ST_VEC);
          return ((int32) 1);
      }
     if (soln ==NumSolns) { 
		     double endtime =ev_GetTime();
		     double totaltime = endtime -start_time;
		     printf ("You have taken %f seconds to get to this Point.\n", fabs(totaltime));
	             return ((int32) 0);
      }

    } //for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) 

  EVm_MF_conclusion();

  return ((int32) 8);
} // TIEfuseRepair_Panther::esExecute */


/************** End of Execute Routune ****************************************/


void TIEfuseRepair_Panther::StartUp( void )
{
} // TIEfuseRepair_Panther::StartUp */

//------------------------------------------------------------------------------
boolean TIEfuseRepair_Panther::ParamCheck( void )
{
      return ((boolean) TRUE);
} // TIEfuseRepair_Panther::ParamCheck */

//------------------------------------------------------------------------------
void TIEfuseRepair_Panther::Reset( void )
{
} // TIEfuseRepair_Panther::Reset */

//------------------------------------------------------------------------------
const char* TIEfuseRepair_Panther::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TIEfuseRepair_Panther::CompileDate */
