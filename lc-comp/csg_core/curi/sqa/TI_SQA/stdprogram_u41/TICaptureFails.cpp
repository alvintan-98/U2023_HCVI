/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TICaptureFails.cpp               ***/
/***                    Description:  TICaptureFails source file     ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/

#include <Unison.h>
#include <ev_ns.hxx>

#define BUFFER_DATA_SIZE 1024
char EVt_msg[512] = "";


//############################EVt_open_out_file##############################
//#                                                                         #
//#  This function opens the output file in absolute/relative path entered  #
//#  by user. Creates backup of the earlier log file if existed.            #
//#                                                                         #
//###########################################################################

static FILE* EVt_open_out_file( const char* Filename, const char* file, const int line ) 
{
  FILE* log_file = ( FILE * )NULL;
  char  pathname [BUFFER_DATA_SIZE] = "";
  if (Filename[0] == '/') 
  { //Absolute path
    if (Filename[strlen( Filename ) - 1] == '/') { // Absolute Path only
      sprintf(EVt_msg, "File name(%s) is not complete.\n It is required to log results", Filename);
      ERR.ReportError(ERR_INVALID_PARAMETER, EVt_msg, UTL_VOID, NO_SITES, UTL_VOID);
      return(NULL);
    }
    else
      (void)sprintf(pathname, "%s", Filename);
  }
  else { //relative path
    char dir[BUFFER_DATA_SIZE] = "";
    strcpy(dir, TestProg.GetDirectory());
    int ii;
    for (ii = strlen( dir ); ii > 0; ii--)
      if (dir[ii] == '/')
        break;
    dir[ii + 1] = '\0'; // Remove file name
    if (Filename[strlen( Filename ) - 1] == '/') { // Relative Path only
       sprintf(EVt_msg, "File name(%s) is not complete.\n It is required to log results",Filename);
       ERR.ReportError(ERR_INVALID_PARAMETER, EVt_msg, UTL_VOID, NO_SITES, UTL_VOID);
       return(NULL);
    }
    else  // Relative Path and file name
      (void)sprintf(pathname, "%s%s", dir, Filename);
  }
  if ((log_file = fopen( pathname, "a+" ) ) == ( FILE* )NULL) {  // Open file in append mode
       sprintf(EVt_msg, "Unable to open log file '%s'.", EV_NS( pathname ));
       ERR.ReportError(ERR_INVALID_PARAMETER, EVt_msg, UTL_VOID, NO_SITES, UTL_VOID);
       return(NULL);
  }
  return(log_file);

} // End of EVt_open_out_file

static void PrintToHexStr(StringS& str, int numbits, int *Word) {

  IntS tmpword = 0;
  int ii;
  int jj;
  StringS buff;
  
  if (numbits > 0) {
    str = "";
    for (ii=0; ii < numbits; tmpword=0) {
      for (jj=0; jj < 32; jj++, ii++) { 
        if (ii < numbits) 
            tmpword |= (Word[ii] & 0x00000001) << (31-jj);
      }
      IO.Print( buff, "%x-", tmpword);
      str += buff;
    }
    //Remove the trailing '-' and add a '\n'
    int pos = str.RFind("-");
    if(pos >= 0) str.Erase(pos, (str.Length() - pos));
  }
}

//########################TICaptureFails###################################
//#                                                                       #
//#  This is the main Unison function.                                    #
//#                                                                       #
//#########################################################################


TMResultM TICaptureFails(PinML ReadPins, IntS NumCycles, IntS FirstThrd, IntS StartCycle_SecondThrd, IntS ThirdThrd, IntS FourthThrd, BoolS Datalog, StringS Filename, IntM1D &IntArrayReg, StringM &StringReg, StringM &HexReg, IntS StartCyc_Parallel )
{

  PatternSetup pattern_setup = RunTime.GetActivePatternSetup();

  if (!pattern_setup.Valid()) 
  {
    sprintf(EVt_msg," PatternSetup entry object is not specified.\n\tIt is required to perform this test.\n");
    ERR.ReportError(ERR_INVALID_PARAMETER, EVt_msg, UTL_VOID, NO_SITES, UTL_VOID);
    return(TM_PARAM_FAIL);
  }
  
  if (!(ReadPins.Valid())) 
  {
    sprintf(EVt_msg," No ReadPins specified. They are required.");
    ERR.ReportError(ERR_INVALID_PARAMETER, EVt_msg, UTL_VOID, NO_SITES, UTL_VOID);
    return(TM_PARAM_FAIL);
  }

  bool serial_scan = (bool)(ReadPins.GetNumPins() == 1);    
 
  
  if ((FirstThrd == UTL_VOID || !pattern_setup.GetPatternBurst(FirstThrd).Valid()) 
      || (!serial_scan && (StartCycle_SecondThrd == UTL_VOID || !pattern_setup.GetPatternBurst(StartCycle_SecondThrd).Valid()))
      || (!serial_scan && (ThirdThrd == UTL_VOID || !pattern_setup.GetPatternBurst(ThirdThrd).Valid()))
      || (!serial_scan && (FourthThrd == UTL_VOID || !pattern_setup.GetPatternBurst(FourthThrd).Valid()))) 
  {
    sprintf(EVt_msg," Empty or Invalid Pattern index specified.\n\tPlease specify a correct Pattern index.");
    ERR.ReportError(ERR_INVALID_PARAMETER, EVt_msg, UTL_VOID, NO_SITES, UTL_VOID);
    return(TM_PARAM_FAIL);
  }
  

  if (serial_scan && (StartCycle_SecondThrd == UTL_VOID)) 
  {
    sprintf(EVt_msg," Starting cycle is not specified.\n\tPlease specify start cycle in StartCycle_SecondThrd.");
    ERR.ReportError(ERR_INVALID_PARAMETER, EVt_msg, UTL_VOID, NO_SITES, UTL_VOID);
    return(TM_PARAM_FAIL);
  }
       
  if (!serial_scan && (StartCyc_Parallel == UTL_VOID )) 
  {
    sprintf(EVt_msg," Starting cycle is not specified.\n\tPlease specify start cycle in StartCyc_Parallel.\n");
    ERR.ReportError(ERR_INVALID_PARAMETER, EVt_msg, UTL_VOID, NO_SITES, UTL_VOID);
    return(TM_PARAM_FAIL);
  }
  
  
  if (NumCycles == UTL_VOID ) {
      sprintf(EVt_msg," Efuse chain length is not specified.\n\tIt is required to perform this test.");
      ERR.ReportError(ERR_INVALID_PARAMETER, EVt_msg, UTL_VOID, NO_SITES, UTL_VOID);
      return(TM_PARAM_FAIL);
  }

  FILE* out_file;
  if ((Filename != "") && (Filename != UTL_VOID))
         out_file = EVt_open_out_file( Filename, __FILE__, __LINE__ ); // output file for log
  else  out_file = NULL;

  //############## Start the actual execution...

  TMResultM  MF_result = TM_PASS;
  SiteIter site_iter = ActiveSites.Begin();
  Sites present_sites = ActiveSites;
  SITE EVs_site;
  
  int *WordStr = new int[NumCycles];
  int NumThread = 0;	   
  int MaxNumThread = 4;
  int Thread = 0;
  UnsignedS numexecs = 1;
  IntM1D temp_IntArrayReg(NumCycles);
  
  while (NumThread < MaxNumThread && RunTime.ConnectedToTester()) 
  {
    switch (NumThread)
    {
      case 0: Thread = FirstThrd; break;
      case 1: Thread = StartCycle_SecondThrd; break;
      case 2: Thread = ThirdThrd; break;
      case 3: Thread = FourthThrd; break;
    } // end of switch
     
    if (serial_scan) 
    {    
      // Initial execution to load pattern into hardware memory.
      DIGITAL.ExecutePattern(pattern_setup.GetPatternBurst(Thread).GetName());

      DigitalPackedFailsStruct MyData = DIGITAL.CaptureAllCycles(ReadPins,pattern_setup.GetPatternBurst(FirstThrd).GetName(),numexecs,DIGITAL_PACK_BY_PINS, StartCycle_SecondThrd, NumCycles);
      UnsignedM len = MyData.CycleCount;
      UnsignedM1D data = MyData.Data;
      
      for (site_iter.Begin(); !site_iter.End(); site_iter++) 
      { 
	EVs_site = site_iter.GetValue();
        if (len[EVs_site] == 0) 
	{
	  sprintf(EVt_msg,"Data array came back empty.\n");
	  ERR.ReportError(ERR_GENERIC_CRITICAL, EVt_msg, UTL_VOID, EVs_site, UTL_VOID);
          return(TM_FAIL);
        }
	         
        for (int Pin = 0; Pin < ReadPins.GetNumPins(); Pin++) 
	{
          int NumWordsPerPin = (NumCycles+31)>>5;
          for (int Word = 0; Word < NumWordsPerPin; Word++) 
	  {
            for (int bit_cntr = 0; (bit_cntr < 32) && (((Word<<5)+bit_cntr) < NumCycles ); bit_cntr++) 
	    {
              int value = data[EVs_site][(Pin*NumWordsPerPin) + Word];
              int index = bit_cntr + (Word * 32);
              if (value & (0x80000000>>bit_cntr))
	        temp_IntArrayReg[EVs_site][index] = 1;
              else temp_IntArrayReg[EVs_site][index] = 0;
            } 
          }
        }
      }//for site
      
      // Only runs the pattern once. Breaks the while loop.
      break;  

    }// end if (serial_scan)
    else 
    {  // if parallel_read 
      IntS startcyc = StartCyc_Parallel;  //if TR_NO_INT passed in for the startcyc, capture_all_cycles will use
      IntS numcyc  = 1;           //the last cycle in the pattern, and numcyc will be ignored
      // Initial execution to load patterns into hardware memory.

      DIGITAL.ExecutePattern(pattern_setup.GetPatternBurst(FirstThrd).GetName());
      DIGITAL.ExecutePattern(pattern_setup.GetPatternBurst(StartCycle_SecondThrd).GetName());
      DIGITAL.ExecutePattern(pattern_setup.GetPatternBurst(ThirdThrd).GetName());
      DIGITAL.ExecutePattern(pattern_setup.GetPatternBurst(FourthThrd).GetName());

      DigitalPackedFailsStruct MyData = DIGITAL.CaptureAllCycles(ReadPins,pattern_setup.GetPatternBurst(Thread).GetName(),numexecs,DIGITAL_PACK_BY_PINS,startcyc, numcyc);
      UnsignedM1D  data = MyData.Data; 
      UnsignedM len = MyData.CycleCount;
      
      for( site_iter.Begin(); !site_iter.End(); site_iter++ ) 
      { 
        EVs_site = site_iter.GetValue();
        if (len[EVs_site] == 0 ) 
	{
          sprintf(EVt_msg,"Data array came back empty.\n");
	  ERR.ReportError(ERR_GENERIC_CRITICAL, EVt_msg, UTL_VOID, EVs_site, UTL_VOID);
          return(TM_FAIL);
        }
	
	for (int Pin = 0; Pin < ReadPins.GetNumPins(); Pin++) 
	{
          int NumWordsPerPin = (numcyc+31)>>5;
          for (int Word = 0; Word < NumWordsPerPin; Word++) 
	  {
            for (int bit_cntr = 0; (bit_cntr < 32) && (((Word<<5)+bit_cntr) < numcyc ); bit_cntr++) 
	    {
              int value = data[EVs_site][(Pin*NumWordsPerPin) + Word];
              int index = Pin + NumThread * (NumCycles / MaxNumThread);
              if (value & (0x80000000>>bit_cntr))
          	    temp_IntArrayReg[EVs_site][index] = 1;
     	      else  temp_IntArrayReg[EVs_site][index] = 0;
            }
          }
        }

	
      }// for EVs_site

      // runs the pattern four times. While loop continues. 
      NumThread++;

    } // end parallel_read
    
  } // End of while.


  StringS objectname = "";
  FunctionCall fcall = RunTime.GetActiveFunctionCall();
  if(fcall.Valid())
     objectname = fcall.GetName();
  else
     objectname = RunTime.GetActiveTestBlockName();

  char  start_date_stamp[25] = "";
  time_t start_time = time( ( time_t * )0 );
  struct tm *sts = localtime( &start_time );
  strftime( start_date_stamp, sizeof( start_date_stamp ), "%a %b %d %T %Y", sts );

  if (Datalog){
     fprintf(stdout,"\n*********************************StringReg data***********************\n");
     fprintf(stdout,"TICaptureFails object name   : %s\n", (const char*)(objectname));
     fprintf(stdout,"**************************************************************************\n");
  }
  if (out_file != NULL) {
     fprintf(out_file,"\n*********************************StringReg data***********************\n");
     fprintf(out_file,"TICaptureFails object name   : %s\n", (const char*)(objectname));
     fprintf(out_file,"Operator time		    : %s\n", start_date_stamp);
     fprintf(out_file,"***************************************************************************\n");
  }
  
  IntArrayReg = temp_IntArrayReg;
  StringS HexStr("");
  for (site_iter.Begin(); !site_iter.End(); site_iter++) 
  {
    EVs_site = site_iter.GetValue();
    RunTime.SetActiveSites(EVs_site);
    
    if (Datalog) {
       fflush(stdout);
       fprintf(stdout,"Site %d: ", EVs_site);
    }
    if(out_file != NULL) {
       fflush(stdout);      
       fprintf(out_file,"Site %d: ", EVs_site);
    }
    if (!RunTime.ConnectedToTester()) { // simulation mode   
       StringReg[EVs_site] = "10101011110011011110111100000000";
       HexReg[EVs_site] = "0xABCD-EF00";
    }
    else { // EVt_CONNECTED_TO_TESTER 

       HexReg[EVs_site] = "0x";
       StringReg[EVs_site] = "";
       char temp_reg_str[2] = "";
       int dbit = 0;
      
       for (int bit_cntr = 0; bit_cntr < NumCycles; bit_cntr++) {
    	  strcpy(temp_reg_str, "");
    	  dbit = (int)IntArrayReg[EVs_site][bit_cntr];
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
       HexReg[EVs_site] += HexStr;
     
    } // EVt_CONNECTED_TO_TESTER 
    
    printf("%s\n", (const char*)HexReg[EVs_site]);
    	
    for (int bit_cntr = 0; bit_cntr < NumCycles; bit_cntr++) {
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
  RunTime.SetActiveSites(present_sites); 
  
  if( out_file != ( FILE* )NULL ) { fclose( out_file ); }
  
  
  //----- Successful completion:
  return(MF_result);
}
