 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TICaptureFails.cxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:40
        PREVIOUS DELTA  : 05/14/10 11:56:02
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TICaptureFails.cxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/


/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TICaptureFails.cxx               ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     05/14/10    First release of TICaptureFails      ***/
/***                            support serial data capture only.    ***/
/***********************************************************************/


//******************************************************************************
//
//  Author : Hong Ho 
//  Purpose: Custom Method to capture the responselog data 
//  History:
//	05/14/10  -HH-	First release of TICaptureFails
//	               	support serial data capture only.
//******************************************************************************

#include "TICaptureFails.hxx"
#include "TICaptureFails.mid"
#include "tm_globals.hxx"
#include <etic/EVe_CaptureFails.hxx>

#define BUFFER_DATA_SIZE 1024


//############################EVt_open_out_file##############################
//#                                                                         #
//#  This function opens the output file in absolute/relative path entered  #
//#  by user. Creates backup of the earlier log file if existed.            #
//#                                                                         #
//###########################################################################


static FILE* EVt_open_out_file( const char* Filename, const char* file, const int line ) {
   FILE* log_file = ( FILE * )NULL;
   char  pathname [BUFFER_DATA_SIZE] = "";
   if( Filename[0] == '/' ) { //Absolute path
     if( Filename[strlen( Filename ) - 1] == '/' ) { // Absolute Path only
       sprintf( EVt_msg, "File name(%s) is not complete.\n It is required to log results", Filename );
       EVm_error( EVt_msg,__FILE__, __LINE__ );
       return( NULL );
     }
     else
       ( void )sprintf( pathname, "%s", Filename );
   }
   else { //relative path
     char dir[BUFFER_DATA_SIZE] = "";
     strcpy( dir, EV_CURTP->GetDir() );
     int ii;
     for(  ii = strlen( dir ); ii > 0; ii-- )
       if( dir[ii] == '/' )
	 break;
     dir[ii + 1] = '\0'; // Remove file name
     if ( Filename[strlen( Filename ) - 1] == '/' ) { // Relative Path only
        sprintf( EVt_msg, "File name(%s) is not complete.\n It is required to log results",Filename );
        EVm_error( EVt_msg,__FILE__, __LINE__ );
        return( NULL );
     }
     else  // Relative Path and file name
      ( void )sprintf( pathname, "%s%s", dir, Filename );
   }
   if( (log_file = fopen( pathname, "a+" ) ) == ( FILE* )NULL ) {  // Open file in append mode
     ( void )sprintf( EVt_msg, "Unable to open log file '%s'.", EV_NS( pathname ) );
     EVm_error( EVt_msg, file, line );
     return( NULL );
   }
   return( log_file );
} // End of EVt_open_out_file


static void PrintToHexStr(EV_String& str, int32 numbits, int32 *Word) {

  int32 tmpword = 0;
  int ii;
  int jj;
  
  if (numbits > 0) {
    str = "";
    for (ii=0; ii<numbits; tmpword=0) {
      for (jj=0; jj<32; jj++, ii++) { 
        if (ii < numbits) 
            tmpword |= (Word[ii] & 0x00000001) << (31-jj);
      }
      str.concatSprintf("%x-", tmpword);
    }
    //Remove the trailing '-' and add a '\n'
    int pos = str.locate('-', 0, 1);
    if(pos >= 0) str.truncate(pos);
  }
}

//################################################################# Execute
//#                                                                       #
//#  This is the actual main MicroFlowMethod function.                    #
//#                                                                       #
//#########################################################################

ev_multi_int32 TICaptureFails::Execute(void) {

//############## Run common initialization routine:
if (!EVt_MF_initialization((evm_BaseMFMethod*)this, TM_FUNCTIONAL, "TICaptureFails"))
   return(PARAM_FAIL);

   boolean serial_scan = (boolean)(ReadPins.NumPins() == 1);

   if (EVt_PARAM_CHECK_ON) {
     if (EVt_NUMBER_OF_PATTERN_STOPS == 0) {
       EVm_error("Pattern Sequence entry object is not specified.\n\tIt is required to perform this test.", __FILE__, __LINE__);
       return(PARAM_FAIL);
     }
     //----- Check pattern indexes://Parameter check needs to be done after MF initialization 
     if ( EVm_invalid_pattern_index(FirstThrd, TRUE,__FILE__,__LINE__)
	     || !serial_scan && EVm_invalid_pattern_index(StartCycle_SecondThrd, TRUE,__FILE__,__LINE__)
	     || !serial_scan && EVm_invalid_pattern_index(ThirdThrd, TRUE,__FILE__,__LINE__)
	     || !serial_scan && EVm_invalid_pattern_index(FourthThrd, TRUE,__FILE__,__LINE__))
           return( PARAM_FAIL ); 

     //----- Check additional errors, if enabled:
     if (serial_scan && (StartCycle_SecondThrd == TR_NO_INT )) {
       EVm_error("Starting cycle is not specified.\n\tIt is required to perform this test.", __FILE__, __LINE__);
       return(PARAM_FAIL);
     }

     //----- Check limit pairs:
     if (!(ReadPins.Valid())) {
       EVm_error("No ReadPins specified.  They are required.", __FILE__, __LINE__);
       return(PARAM_FAIL);
     }

   } //end run-time param-check


   FILE* out_file;
   if ( Filename.isEmpty() == 0 )
         out_file = EVt_open_out_file( Filename, __FILE__, __LINE__ ); // output file for log
   else  out_file = NULL;


   //############## Start the actual execution...
   ev_multi_int32   MF_result = (ev_multi_int32)PASS;
   ev_SiteIterator  EVs_ActiveIter(&EVs_ACTIVE_SITES);
   ev_SiteInfo      present_sites = EVs_ACTIVE_SITES;
   ev_SiteNumber    EVs_site;


   (void)IntArrayReg.SetNumPoints(NumCycles); 
   int32 *WordStr = new int32[NumCycles];
   int NumThread = 0;       
   int MaxNumThread = 4;
   int Thread = 0;
   int32 numexecs = 1;
   EVe_CaptureFails::CFailPacking pack = EVe_CaptureFails::ByPin;
   ev_ArrayId MyData;
   ev_multi_int32 nfails = 0;


   while (NumThread < MaxNumThread && EVt_CONNECTED_TO_TESTER) {
   
      switch (NumThread){
          case 0: Thread = FirstThrd; break;
          case 1: Thread = StartCycle_SecondThrd; break;
          case 2: Thread = ThirdThrd; break;
          case 3: Thread = FourthThrd; break;
      } // end of switch


      if (serial_scan) {

         evc_Pgid OutPin = EVt_next_pin(ReadPins, 0);
         EV_Pgid MyOutPin(OutPin);
         
         // Initial execution to load pattern into hardware memory.
         execute_patterns(Thread, TRUE, "Step to failing vector", __FILE__, __LINE__);

         //---- Read responselog memory for fails:
         if (capture_all_cycles(MyOutPin, FirstThrd, numexecs, pack, 
                                StartCycle_SecondThrd, NumCycles, nfails, &MyData) < 0) {
            EVm_error("Call to capture_all_cycles etic failed.\n", __FILE__, __LINE__);
            return(FAIL);
         }
 
         for (EVs_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); EVs_site = EVs_ActiveIter.Next()) {

           int len = ( &MyData != NULL) ? MyData.GetNumPoints () : 0; 
           ev_ArrayInt *data = ( &MyData!= NULL) ? MyData.GetIntArray (EVs_site) : NULL;

           if (len = 0 || data == NULL) {
              EVm_error("Error with data array.\n", __FILE__, __LINE__);
              return(FAIL);
           }
         
           for (int32 Pin = 0; Pin < MyOutPin.NumPins(); Pin++) {
              int32 NumWordsPerPin = (NumCycles+31)>>5;
              for (int32 Word = 0; Word < NumWordsPerPin; Word++) {
                 for (int32 bit_cntr = 0; (bit_cntr < 32) && (((Word<<5)+bit_cntr) < NumCycles ); bit_cntr++) {
                    int32 value = data[(Pin*NumWordsPerPin) + Word];
                    int32 index = bit_cntr + (Word * 32);
                    if (value & (0x80000000>>bit_cntr)) 
                         IntArrayReg.SetIntValue(1, index, EVs_site);
                    else IntArrayReg.SetIntValue(0, index, EVs_site);
                 } 
              }
           }

         } //for site

         // Only runs the pattern once. Breaks the while loop.
         break;  
            
      } // end if (serial_scan)
      else { // if parallel_read 

         EV_Pgid MyOutPin(ReadPins);
         int32 startcyc = TR_NO_INT;  //if TR_NO_INT passed in for the startcyc, capture_all_cycles will use
         int32 numcyc  = 1;           //the last cycle in the pattern, and numcyc will be ignored

         // Initial execution to load patterns into hardware memory.
         execute_patterns(FirstThrd, TRUE, "Step to failing vector", __FILE__, __LINE__);
         execute_patterns(StartCycle_SecondThrd, TRUE, "Step to failing vector", __FILE__, __LINE__);
         execute_patterns(ThirdThrd, TRUE, "Step to failing vector", __FILE__, __LINE__);
         execute_patterns(FourthThrd, TRUE, "Step to failing vector", __FILE__, __LINE__);

         if (capture_all_cycles(MyOutPin, Thread, numexecs, pack, startcyc, NumCycles, nfails, &MyData) < 0) {
            EVm_error("Call to capture_all_cycles etic failed.\n", __FILE__, __LINE__);
            return(FAIL);
         }

         for (EVs_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); EVs_site = EVs_ActiveIter.Next()) {
 
           //Parse through the Data Returned by capture_all_cycles
           int len = ( &MyData != NULL) ? MyData.GetNumPoints () : 0; 
           ev_ArrayInt *data = ( &MyData!= NULL) ? MyData.GetIntArray (EVs_site) : NULL;
           if (len = 0 || data == NULL) {
              EVm_error("Data array came back empty.\n", __FILE__, __LINE__);
              return(FAIL);
           }
 
           for (int32 Pin = 0; Pin < MyOutPin.NumPins(); Pin++) {
             int32 NumWordsPerPin = (numcyc+31)>>5;
             for (int32 Word = 0; Word < NumWordsPerPin; Word++) {
               for (int32 bit_cntr = 0; (bit_cntr < 32) && (((Word<<5)+bit_cntr) < numcyc ); bit_cntr++) {
                   int32 value = data[(Pin*NumWordsPerPin) + Word];
                   int32 index = Pin + NumThread * (NumCycles / MaxNumThread);
                 if (value & (0x80000000>>bit_cntr))
                       IntArrayReg.SetIntValue(1, index, EVs_site);
     	         else  IntArrayReg.SetIntValue(0, index, EVs_site);
               }
             }
           }

         } // for EVs_site

         // runs the pattern four times. While loop continues. 
         NumThread++;

      } // end parallel_read

   } // End of while.


   char *objectname = new char[40];
   objectname[0] = '\0';
   EVO_MicroFlow* MicroFlowObj = (EVO_MicroFlow*) EV_CURTP -> GetActiveMicroFlow();
   int row = evc_RunTime:: GetActiveMicroFlowRow();
   sprintf (objectname, "%s",EV_NS(MicroFlowObj -> GetName()));

 
   char  start_date_stamp[25] = "";
   time_t start_time = time( ( time_t * )0 );
   struct tm *sts = localtime( &start_time );
   strftime( start_date_stamp, sizeof( start_date_stamp ), "%a %b %d %T %Y", sts );

   if (Datalog){
      fprintf(stdout,"\n*********************************StringReg data***********************\n");
      fprintf(stdout,"Efuse Chain Microflow object name   : %s\n",EV_NS(objectname));
      fprintf(stdout,"Microflow Row no                    : %d\n", row);
      fprintf(stdout,"**************************************************************************\n");
   }
   if (out_file != NULL) {
      fprintf(out_file,"\n*********************************StringReg data***********************\n");
      fprintf(out_file,"Efuse Chain Microflow object name   : %s\n",EV_NS(objectname));
      fprintf(out_file,"Microflow Row no                    : %d\n", row);
      fprintf(out_file,"Operator time                       : %s\n", start_date_stamp);
      fprintf(out_file,"***************************************************************************\n");
   }

   EV_String HexStr("");
    
   for ( EVs_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); EVs_site = EVs_ActiveIter.Next()) {
      set_active_sites(EVs_site, __FILE__, __LINE__, "TICaptureFails");

      if (Datalog) {
         fflush(stdout);
         fprintf(stdout,"Site %d: ", EVs_site);
      }
      if(out_file != NULL) {
         fflush(stdout);      
         fprintf(out_file,"Site %d: ", EVs_site);
      }

      if (!EVt_CONNECTED_TO_TESTER) { // simulation mode   
         StringReg[EVs_site] = "10101011110011011110111100000000";
         HexReg[EVs_site] = "0xABCD-EF00";
      }
      else { // EVt_CONNECTED_TO_TESTER 

         HexReg[EVs_site] = "0x";
         StringReg[EVs_site] = "";
         char temp_reg_str[2] = "";
         int32 dbit = 0;
        
         for (int32 bit_cntr = 0; bit_cntr < NumCycles; bit_cntr++) {
            strcpy(temp_reg_str, "");
            dbit = (int)IntArrayReg.GetFloatValue(bit_cntr, EVs_site);
            if (( dbit == 0 ) || ( dbit == 1 )) {
               WordStr[bit_cntr] = dbit;
               sprintf(temp_reg_str, "%d", dbit);
            } 
            else {
               printf("dbit is too big...<%d\t%x>\n",dbit,dbit);
               dbit = 0;
               WordStr[bit_cntr] = dbit;
               sprintf(temp_reg_str, "%d", dbit);
            }
            StringReg[EVs_site] += temp_reg_str;
         }

         PrintToHexStr(HexStr, NumCycles, WordStr);
         HexReg[EVs_site] += HexStr.getSafeString();
       
      } // EVt_CONNECTED_TO_TESTER 
     
      printf("%s\n", HexReg[EVs_site].getSafeString());
          
      for (int32 bit_cntr = 0; bit_cntr < NumCycles; bit_cntr++) {
         if (Datalog) {
            fprintf(stdout,"%c", StringReg[EVs_site][bit_cntr]); 
            if (NumCycles == (bit_cntr +1)) fprintf(stdout, "\n");
         }
         if (out_file != NULL) {
            fprintf(out_file,"%c", StringReg[EVs_site][bit_cntr]); 
            if (NumCycles == (bit_cntr +1)) fprintf(out_file, "\n");
         }
      } // end for loop

   } // end Site loop

   delete [] WordStr;              
   set_active_sites(present_sites, __FILE__, __LINE__, "TICaptureFails");	 
   if( out_file != ( FILE* )NULL ) { fclose( out_file ); }
   if(objectname != NULL)  delete objectname;
    
    
   //----- Successful completion:
   EVm_MF_conclusion();
   return(MF_result);

} // TICaptureFails::Execute

//############################################################## ParamCheck
//#                                                                       #
//#  Parameter check function, to check integrity of user inputs.         #
//#                                                                       #
//#########################################################################
boolean TICaptureFails::ParamCheck(void) {
    
      if (NumCycles == TR_NO_INT ) {
          EVm_error("Efuse chain length is not specified.\n\tIt is required to perform this test.", __FILE__, __LINE__);
          return(PARAM_FAIL); 
      }
      return(TRUE);
} // TICaptureFails::ParamCheck

//############################################################# CompileDate
//#                                                                       #
//#  The compile time stamp routine.  This function SHOULD not me modfied.#
//#                                                                       #
//#########################################################################
const char* TICaptureFails::CompileDate(void) {

    return( __DATE__ " " __TIME__ );
} // TICaptureFails::CompileDate

