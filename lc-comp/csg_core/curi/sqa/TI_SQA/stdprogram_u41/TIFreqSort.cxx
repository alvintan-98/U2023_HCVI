/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIFreqSort.cxx                
        VERSION NO.     : 1.10
        FILE CREATED    : 11/29/12 14:31:32
        PREVIOUS DELTA  : 07/01/10 09:23:34
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIFreqSort.cxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIFreqSort.cxx                   ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     08/13/02    First release of TIFreqSort          ***/
/***        1.2     03/27/03    Added active PatSeq Level and Spec in***/
/***                            Header                               ***/
/***        1.3     04/21/03    Change EVO_Test to EVO_OldTest to    ***/
/***                            comply with R11.0.VX4.D1 OS release. ***/
/***        1.4     11/18/03    Add the capability to extract        ***/
/***                            multiplier from the diag. name.      ***/
/***  dvo   1.5     03/29/04    Fixes for R6 compiler. Included a    ***/
/***                            lot of changes to indirect addresses ***/
/***  dvo   1.6     04/01/04    Change loop variable decs to maintain***/
/***                            R6 and pre-R6 compatibility          ***/
/***  dvo   1.7     04/02/04    More work on compatibility           ***/
/***  dvo   1.8     04/15/06    Update for linux                     ***/
/***  dvo   1.9     09/04/08    Changes for R15.2 compatibility      ***/
/***  dua   1.10    07/01/10    Add fail count to output             ***/
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//  Author : John Morrison/Mahesh Dua, 2002-06-05
//  Module : TIFreqSort.cxx
//  Purpose: Source file for TIFreqSort
//  Revision History:
//      06-25-2002   Ramana  Changed Acquision method of failing pins and pattern offsets
//                           by using ev_TestPatternControl and BaseEtic objects
//      10-14-2002   Mahesh  Added  active PatternSequence, Levels and Specs in the header
//                           Turned enVision standard datalog off during FreqSort 
//                           by using ev_TestPatternControl and BaseEtic objects
//******************************************************************************

/***********************************************************************/
/***                Documentation                                    ***/
/***                    TIFreqSort (Microflow Method)


Functionality
-------------
The TIFreqSort microflow method is a custom TI method. It is used to sort
multiple patterns by frequency. Patterns will be sorted in the order defined by
the search axis. It is recommended that this order be from slowest to fastest
and must be defined in a time basis not frequency. A header section will be printed
out containing the test information and starting time.

The sorting algorithm by default is a linear search with Coarse_search set as FALSE .
Here the patterns are executed in serial manner along the search axis with step size 
as defined by user. As a failing pattern is found, the pattern and frequency are reported. 
The other search algorithm is binary-linear which works when Coarse_search is set as TRUE. 
Here the binary portion of the search will take the starting and stopping points from the 
supplied axis and divide the differnce by 6. Once the coarse step size has been calculated,
the search will start as defined and move in the coarse step increment until a fail is found. 
Once a fail is found the search will then move back 1 1/2 of the coarse step size. The search 
then will start in a linear fashion running the entire thread until a fail is encountered. 
After the fail has been found the algorithm will move the starting point back 4 steps. From
this starting point the patterns will be executed in a serial manner. Thereafter as 
each failing pattern is found the pattern and frequency is reported. Once a pattern 
has failed in serial execution it is not run again. This will stop once either all
patterns have failed or the Terminate_after count has been satisfied.



Parameters
----------

Axis_setup (Input argument, Single value Axis object type):
-----------------------------------------------------------
    The Axis object name, as defined in the Axis Tool, to be used as the argument 
    definition to the Standard search calls. This axis must be defined in time and 
    not frequency. 

    This is a required entry, and provides information for the search performed by 
    this MicroFlow Method. 

    Refer to the Axis Tool for details about an Axis object. 

    Examples: 

        Data_bus_setup 
        Prop_delay 

Start_patrow (Input argument, Single value of Integer type): 
------------------------------------------------------------     
    This field is optional. If left blank a starting PatRow of 0 is assumed. 
    An entry in this field will be used if only a subset of the pattern rows 
    are to be executed. 
     
    The PatRow number refers to the patrow field in the Pattern Sequence Tool. 
    This entry will deal with Single pattern executions or Pattern Block executions. 
     
    Examples: 
        
        0 
        1234 

End_patrow (Input argument, Single value of Integer type): 
----------------------------------------------------------        
    This field is optional. If left blank a ending PatRow equal to the 
    total patrows in the thread is assumed. 
    An entry in this field will be used if only a subset of the pattern rows 
    are to be executed. 
     
    The PatRow number refers to the patrow field in the Pattern Sequence Tool. 
    This entry will deal with Single pattern executions or Pattern Block executions. 
     
    Examples:     
        10 
        1234 


Terminate_after (Input argument, Single value of Integer type): 
---------------------------------------------------------------     
    This field is optional. If left blank all patterns in the thread will be executed. 
     
    It is used to terminate the operation after the specified number of failing 
    frequencies have been found and returned. If left blank,it won't affect 
    normal execution. 
    Examples: 
        10 
        30 

Multiplier (Input argument, Single value of Integer type): 
----------------------------------------------------------     
    This field is optional. If left blank the default is 1. 
     
    This entry is used to calculate that actual speed of the device if the 
    patterns are coded. Such as with Cheetah the pattern are in a 8x format. 
    The value of the timing value searched is then multiplied by this argument to 
    display the proper frequency. 
    Examples: 
        8 
        12 

Voltage (Input argument, Single value Voltage type): 
----------------------------------------------------     
    This field is optional. If left blank NULL is defaulted and nothing 
    is output to the header. 
     
    It is also only used for the display header information. 
    There are no functions performed with it and it is not 
    retreived from the hardware. 
     
    Examples 
        3.35V 

Temperature (Input argument, Single value of Float type): 
-------------------------------------------------------     
    This field is optional. If left blank NULL is defaulted and nothing 
    is output to the header. 
     
    It is also only used for the display header information. 
    There are no functions performed with it and it is not 
    retreived from the hardware.Only the numeric portion is needed to be 
    entered. A unit of 'C' for celsius is appended to the entered value. 
     
    Examples 
        25 

Coarse Search (Input argument, Single value Boolean type): 
----------------------------------------------------------     
    This field defaults to FALSE. This means that the search will be a 
    linear method which will give better coverage for unstable patterns.
    By setting this TRUE will cause the search to be binary to linear method.
    It will start out with a larger step size to find the beginning of the 
    care region then switch to a linear method of searching. The benefit of
    this is it takes less time to perform the sort. 

Fail_log (Input argument, Single value Boolean type):
-------------------------------------------------------
   This field defaults to FALSE. This means that First Fail and
   Fail Pins will be ignored and not displayed to output. In case of
   TRUE, these are logged and displayed.
		
Filename (Input argument, Single value String type): 
----------------------------------------------------     
    This field is optional. If used output is sent to a file. 
     
    Example 
        'PART1_Sortdata'    
        
*********************************************************************************/



// IMPORT LIBRARIES ************************************************************

#include "TIFreqSort.hxx"
#include "TIFreqSort.mid"
#include <TIPattern.hxx>
#include <PSeq.hxx>
#include <GenericExec.hxx>
#include <Axis.hxx>
#include <EVO_Variance.hxx>
#include <TMMid.hxx>
#include <etic/BaseEtic.hxx>
#include <etic/EVe_PWTSupport.hxx>
#include <evc_TestPatternControl.hxx>
#include <time.h>


#define BUFFER_DATA_SIZE 1024

static int search_id = 0;


//##################################cprintf##################################
//#                                                                         #
//#  This function outputs the results to dataviewer and also logs to file  #
//#  if it exists.                                                          #
//#                                                                         #
//###########################################################################


static void cprintf( FILE* out_file, const char* format, ... )
{
  va_list arg_pointer;
  char    buffer[BUFFER_DATA_SIZE];
// Get the variable argument list and send it off to sprintf to create our output line.
  va_start( arg_pointer,format );
  vsprintf( buffer, format,arg_pointer );
  va_end( arg_pointer );
  fprintf( stdout, buffer );
  fflush( stdout );
  if( out_file != (FILE* )NULL ) {
    fprintf( out_file, buffer );
    fflush( out_file );
  }
} //End of cprintf 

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
  if( Filename[0] == '/' ) { //Absolute path
    if( Filename[strlen( Filename ) - 1] == '/' ) { // Absolute Path only
      sprintf( EVt_msg,"File name(%s) is not complete.\n It is required to log results",Filename );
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
    for ( ii = strlen(dir); ii > 0; ii-- )
      if ( dir[ii] == '/' )
	break;
    dir[ii + 1] = '\0'; // Remove file name
    if ( Filename[strlen( Filename ) - 1] == '/' ) { // Relative Path only
        sprintf( EVt_msg,"File name(%s) is not complete.\n It is required to log results",Filename );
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


//############################EVt_return_float_string########################
//#                                                                         #
//#  This function returns string equivalent of float number and unit       #
//#                                                                         #
//#                                                                         #
//###########################################################################

static char* EVt_return_float_string(const char*  msg_arg,
                           const float  value,
                           const char*  unit)
{
//############## Local data area:
   char         prefix = '\0';
   static char  temp_msg[16] = "";
   float        printing_value;

   char Units[32] = "";
   strcpy( Units, unit );
   Units[3] = '\0'; // Truncate units to three characters maximum.
   short unit_len = strlen( Units );
       
//----- Check for percent unit:
    if (strcmp(Units, "%") == 0)
        printing_value = value * 100;
//----- Adjust value to best unit prefix:
    else if (fabs(value) > 0.999e6) {
        prefix = 'M';
        printing_value = value / 1e6;
    }
    else if (fabs(value) > 0.999e3) {
        prefix = 'K';
        printing_value = value / 1e3;
    }
    else if (fabs(value) < 0.999e-9) {
        prefix = 'p';
        printing_value = value * 1e12;
    }
    else if (fabs(value) < 0.999e-6) {
        prefix = 'n';
        printing_value = value * 1e9;
    }
    else if (fabs(value) < 0.999e-3) {
        prefix = 'u';
        printing_value = value * 1e6;
    }
    else if (fabs(value) < 0.999) {
        prefix = 'm';
        printing_value = value * 1e3;
    }
    else printing_value = value;

//----- Return the value:
    char Msg[4] = "";
    if (msg_arg[0] != 'Z')
        strcpy(Msg, msg_arg);
    if (value == TR_NO_FLOAT)
        (void)sprintf(temp_msg, "%s   (None)  %s", Msg[0] ? " " : "", EV_NS(Msg));
    else if (unit[0] == '\0' || unit[0] == ' ') {
        if (prefix == '\0')
             (void)sprintf(temp_msg, "%s%10f%s", Msg[0] ? " " : "", printing_value, EV_NS(Msg));
        else (void)sprintf(temp_msg, "%s%9f%c%s", Msg[0] ? " " : "", printing_value, prefix, EV_NS(Msg));
    }
    else {
        if (prefix == '\0') {
            if (unit_len == 3)
                 (void)sprintf(temp_msg, "%s%7.3f%s%s", Msg[0] ? " " : "", printing_value, EV_NS(Units), EV_NS(Msg));
            else if (unit_len == 2)
                 (void)sprintf(temp_msg, "%s%8.3f%s%s", Msg[0] ? " " : "", printing_value, EV_NS(Units), EV_NS(Msg));
            else (void)sprintf(temp_msg, "%s%9.3f%s%s", Msg[0] ? " " : "", printing_value, EV_NS(Units), EV_NS(Msg));
        }
        else {
            if (unit_len == 3)
                 (void)sprintf(temp_msg, "%s%6.3f%c%s%s", Msg[0] ? " " : "", printing_value, prefix, EV_NS(Units), EV_NS(Msg));
            else if (unit_len == 2 && prefix == 'M')
                 (void)sprintf(temp_msg, "%s%7.1f%c%s%s", Msg[0] ? " " : "", printing_value, prefix, EV_NS(Units), EV_NS(Msg));
            else if (unit_len == 2)
                 (void)sprintf(temp_msg, "%s%7.3f%c%s%s", Msg[0] ? " " : "", printing_value, prefix, EV_NS(Units), EV_NS(Msg));
            else (void)sprintf(temp_msg, "%s%8.3f%c%s%s", Msg[0] ? " " : "", printing_value, prefix, EV_NS(Units), EV_NS(Msg));
        }
    }
    return(temp_msg);
}  // End of EVt_return_float_string

//##########################displaypins####################################                                                                     
//#                                                                       #
//# Displays pinbuff in separate lines depending on the length            #
//#                                                                       #
//#########################################################################

static void displaypins( char* pinbuff, FILE* out_file )
{
   char tempbuff[16384] = "";
   strcpy( tempbuff, pinbuff );
   int buflen = strlen( tempbuff ) ;
   for( int ii = 0; ii < buflen; ii++)
   {
   	if( tempbuff[ii] == ',' )
   	  tempbuff[ii] = ' ';
   }
   cprintf ( out_file, "Fail Pins: ");
   char* nexttoken = NULL;
   int totallen = 11;
   if( ( nexttoken = strtok( tempbuff, " ") )!= NULL ) {
     do {
       totallen += strlen( nexttoken );
       if( totallen <= 80 ) {
         cprintf( out_file, "%s ", nexttoken );
         totallen++;
       }
       else {
         cprintf( out_file, "\n%s ", nexttoken );
         totallen = strlen( nexttoken ) + 1;
       }
       
     }while( ( nexttoken = strtok( NULL, " " ) )!= NULL );
   }
   
   cprintf( out_file, "\n\n" );
   return;
}

//############################EVt_getpatname##################################
//#                                                                         #
//#  This function returns end pattern name within current block.           #
//#                                                                         #
//###########################################################################


static void EVt_getpatname( int pat_num, ev_SiteNumber site, EV_String& PatName1 )
{
   VIntArray storage;
   int num_rows = evc_RunTime:: GetExecutionRecord( storage, site );
   int block = 0;
   ev_ThreadConfig* Info = ( ev_ThreadConfig* ) storage.GetArray ();
   for( int ii = 0; ii < num_rows; ii++ ) {
      const char* PatName = evc_RunTime::GetPatternName ( Info[ii].Pid );
      if( ( PatName != NULL ) && ( Info[ii].EBlock ) && ( block == pat_num ) ){ 
        PatName1 = PatName;
   	break;
      }	
   if( Info[ii].EBlock ) block++;
   }
}

//############################EVt_getfailinfo################################
//#                                                                         #
//#  This function returns fail pattern's  pid & offset.                    #
//#                                                                         #
//###########################################################################


static int EVt_getfailinfo( EVO_Thread* thread, int& FAILPid, int CPMPid, int DPMPid, ev_SiteNumber site )
{
  
  int Offset = 0;
  int count = EVe_BaseEtic::PatternCount( TEST_COUNT, site );
  EVO_GenericLoader &Ldr = thread->GetLoader();
  EV_PWTBase* active_pat = NULL;
  int NumPats = Ldr.GetNumPats();
  
  for( int jj = 0; jj < NumPats; jj++ ) {
    PatternLV *Pat = Ldr.GetPattern ( jj );
    if( Pat != NULL ) {
      int Pid = Pat->GetPID ();
      int StartLoc = Pat->GetPhysicalAddr();
      int NextPat = StartLoc + Pat->NumVectors();
      if( Pid == DPMPid ) {
	  Offset = EVe_BaseEtic::PatternOffs( DATA_PATTERN, site );
	  FAILPid = DPMPid;
	  break;
      }
      else if( Pid == CPMPid ) {
	  Offset = EVe_BaseEtic::PatternOffs(CONTROL_PATTERN, site );
	  FAILPid = CPMPid;
      }
    }
  }
	
return( Offset );       
}

//##########################EVt_getbusratios###############################                                                                     
//#                                                                       #
//# Gets the system and interface bus ratios from the diagname            #
//#                                                                       #
//#########################################################################

static void EVt_getbusratios( EV_String &patname, int& systemratio , int& interfaceratio, boolean& validratio, EV_String& modestr, EV_String& sysfooter, EV_String& memfooter, boolean firstmodestring = TRUE )
{
   if( tr_sp->reset_flag != EVs_RUN_MODE ) 
      return;
   char tempbuff[512];tempbuff[0] = '\0';
   char systemstr[24];systemstr[0] = '\0';
   char interfacestr[24];interfacestr[0] = '\0';
   char interfacestr_eff[24];interfacestr_eff[0] = '\0';
   char this_modestr[24]; this_modestr[0] = '\0';
   char* nexttoken = NULL;
   int this_interfaceratio = 1;
   int this_systemratio = 1;
   int ii = 0;
   int jj = 0;
   
   strcpy( tempbuff, patname.getSafeString() );
   validratio = FALSE;

   if( ( nexttoken = strstr( tempbuff, "_M" ) )!= NULL ) {
     do {
       if(!( isdigit( nexttoken[ii+2] ) )|| !( isdigit( nexttoken[ii+3] ) ) || !( isalpha( nexttoken[ii+4] ) ) ) {//_M10J
          strcpy( tempbuff, &nexttoken[ii+2] );  
          continue;
       }
       if( isdigit( nexttoken[ii+5] )&& isdigit(nexttoken[ii+6] ) && isalpha( nexttoken[ii+7] ) ){ //_M10J06S09A
          strcpy( this_modestr, &nexttoken[ii+4]);
          for( jj = 4; jj < strlen( this_modestr ); jj++ ){ //get  the mode string J06S09
             if( isdigit( this_modestr[jj] ))
               continue;
             else
               this_modestr[jj] = '\0';
          }
          if( !firstmodestring ) {
            if( modestr.operator == (this_modestr) )
               validratio = TRUE;
            else if( modestr.operator != (this_modestr) )
               validratio = FALSE;
            return;
          }
          modestr = this_modestr;
          systemstr[0] = nexttoken[ii+5];
          systemstr[1] = nexttoken[ii+6];
          systemstr[2] = '\0';
          strcpy( interfacestr, &nexttoken[ii+8] );//get the left over string
          for( jj = 0; jj < strlen( interfacestr ); jj++ ){ //get only the interface bus ratio digits
             if( isdigit( interfacestr[jj] ))
               continue;
             else
               interfacestr[jj] = '\0';
          }
             
          if( ( nexttoken[ii+4] == 'J' ) && ( nexttoken[ii+7] == 'S' ) ){
            sysfooter = "JBUS";
            memfooter = "SDRAM";
            validratio = TRUE;
          }
          if( ( nexttoken[ii+4] == 'S' ) && ( nexttoken[ii+7] == 'E' ) ){
            sysfooter = "SAFARI";
            memfooter = "ECACHE";
            validratio = TRUE;
          }
          if( ( nexttoken[ii+4] == 'C' ) && ( nexttoken[ii+7] == 'S' ) ){
            sysfooter = "SAFARI";
            memfooter = "ECACHE";
            validratio = TRUE;
          }
          
          break;
       }
       if( isdigit( nexttoken[ii+5] ) && isalpha( nexttoken[ii+6] ) ){ //_M21C8S444A
          strcpy( this_modestr, &nexttoken[ii+4] );
          for( jj = 3; jj < strlen( this_modestr ); jj++ ){ //get  the mode string M21C8S444
             if( isdigit( this_modestr[jj] ))
               continue;
             else
               this_modestr[jj] = '\0';
          }
          if( !firstmodestring ) {
            if( modestr.operator == (this_modestr) )
               validratio = TRUE;
            else if( modestr.operator != (this_modestr) )
               validratio = FALSE;
            return;
          }
          modestr = this_modestr;
          systemstr[0] = nexttoken[ii+5];
          systemstr[1] = '\0';
          strcpy( interfacestr, &nexttoken[ii+7] ); //get the left over string
          for( jj = 0; jj < strlen( interfacestr ); jj++ ){ //get only the interface bus ratio digits
             if(isdigit( interfacestr[jj] ))
               continue;
             else
               interfacestr[jj] = '\0';
          }

          
          if( ( nexttoken[ii+4] == 'J' ) && ( nexttoken[ii+6] == 'S' ) ){
            sysfooter = "JBUS";
            memfooter = "SDRAM";
            validratio = TRUE;
          }
          if( ( nexttoken[ii+4] == 'S' ) && ( nexttoken[ii+6] == 'E' ) ){
            sysfooter = "SAFARI";
            memfooter = "ECACHE";
            validratio = TRUE;
          }
          if( ( nexttoken[ii+4] == 'C' ) && ( nexttoken[ii+6] == 'S' ) ){
            sysfooter = "SAFARI";
            memfooter = "ECACHE";
            validratio = TRUE;
          }
          
          break;
       }
       
      
     }while( ( nexttoken = strstr( tempbuff, "_M" ) )!= NULL );
   }
   
   if ( validratio == FALSE ) //no need to do further processing
      return;

   switch( strlen( interfacestr ) ) {

         case 6:  interfacestr_eff[0] = interfacestr[2];
                  interfacestr_eff[1] = interfacestr[3];
                  interfacestr_eff[2] = '\0';
                  break;
         case 3:  interfacestr_eff[0] = interfacestr[1];
                  interfacestr_eff[1] = '\0';
                  break;
         case 2:  interfacestr_eff[0] = interfacestr[0];
                  interfacestr_eff[1] = interfacestr[1];
                  interfacestr_eff[2] = '\0';
                  break;
   }
     
   this_interfaceratio = atoi( interfacestr_eff );
   this_systemratio = atoi( systemstr );

   systemratio = this_systemratio;
   interfaceratio = this_interfaceratio;
   

   return;
}      


//############################EVt_run_freqsort###############################
//#                                                                         #
//#  This function performs search along the axis from transition point     #
//#  obtained from TIFreqSortEngine . Executes the patterns serially at each #
//#  point. Displays to output the pattern name, min pass period, max pass  #
//#  frequency,first fail location in tablular format. Reports fail pins if #
//#  output is logged to file.                                              #
//#                                                                         #
//###########################################################################


tr_float_t EVt_run_freqsort( EVO_Thread* thread, int active_thread, int start_row, int stop_row, int terminate_after, boolean Fail_flag, FILE* out_file, int serial_start_point, double start_val, double stop_val, double resolution, int num_points, EV_String &var_unit, EV_String &rev_unit, evc_Search& Search_param,tr_float_t Multiplier, boolean checkmodestring, boolean validratio,int systemratio,int interfaceratio, boolean Fail_log, ev_SiteNumber site )
{ 
    
  tr_float_t  ret_val = 0.0;
  int nfails = 0;  // keep track of number of fail freuencies
  int lognum = 0; //  keep track of number of patterns logged
  double pass_val = 0.0;
  double slowest_val = 0.0;
  char disp_unit1[10], disp_unit2[10];
  char PinBuff[16384];

  int* fail_offset = new int[stop_row + 1];
  int* fail_pid = new int[stop_row + 1];
  boolean* PatTransition = new boolean[stop_row+1];
  boolean* FirstFail = new boolean[stop_row+1];
  boolean* Initial_status = new boolean[stop_row+1];
  boolean* Point_status = new boolean[stop_row+1];
  
  for(int kk = 0; kk < stop_row + 1; kk++) {
    fail_offset[kk] = 0;
    fail_pid[0] = 0;
    PatTransition[kk] = FALSE;
    FirstFail[kk] = FALSE;
    Initial_status[kk] = TRUE;
    Point_status[kk] = TRUE;
  }
  
  disp_unit1[0] = '\0';
  disp_unit2[0] = '\0';
  strcpy( disp_unit1, var_unit.getSafeString() );
  strcpy( disp_unit2, rev_unit.getSafeString() );

  char_list fail_pins( stop_row+1, 16384 ); //character strings object for fail pins per pattern 
  
  
  EV_Pgid test_pins = ev_RunTime.GetTMPins ();
     
  for( int serial_count = serial_start_point; serial_count <= num_points; serial_count++ ) { // search loop 
    if( tr_sp->reset_flag != EVs_RUN_MODE ) 
      break;
    
    if( Fail_flag && ( nfails == terminate_after ) )
      break;
    if( lognum > stop_row)
      break;
    boolean FirstFailPoint = FALSE; // Its used to count no of fail frequencies 
    evS_search_errors  search_status = EVS_NO_ERRORS;
    Search_param.Setup( serial_count, search_status );
    if( search_status == EVS_NO_ERRORS ) {
      int pat_num;
      for( pat_num = start_row; pat_num <= stop_row; pat_num++ ) { //Pattern loop
	if( tr_sp->reset_flag != EVs_RUN_MODE )
	  break;
        if( PatTransition[pat_num] == TRUE ) //No need to execute this pattern as its already logged
	  continue;
        thread->SetPatRow( pat_num );
	evc_TestPatternControl TP( active_thread );
	TP.SetSiteNumber ( site );
	TP.Execute();

	if( serial_count == serial_start_point ) {
	  Initial_status[pat_num] = TP.GetLastResult(); 
	  Point_status[pat_num] = Initial_status[pat_num];
	}
	else
	  Point_status[pat_num] = TP.GetLastResult();
	
	if ( ( Point_status[pat_num] == FALSE ) && ( FirstFail[pat_num]== FALSE ) ) { //First fail point for the current pattern
	  int CPMPid = EVe_BaseEtic::PatternPid( CONTROL_PATTERN, site );
	  int DPMPid = EVe_BaseEtic::PatternPid( DATA_PATTERN, site );
	  fail_offset[pat_num]= EVt_getfailinfo( thread, fail_pid[pat_num], CPMPid, DPMPid, site );
          PinBuff[0] = '\0';
	  TP.StuffFailingPins ( test_pins, PinBuff, 16384 );
          fail_pins.set_entry( pat_num, PinBuff );
	  FirstFail[pat_num] = TRUE;
        }
	if( !FirstFailPoint && !Point_status[pat_num] ) { // If current pattern is fail and FirstFailPoint is still FALSE
	  nfails++;  //Increment no of fail frequencies
	  FirstFailPoint = TRUE; //To avoid entering this if block for other failing patterns at this point
	}
	if( Point_status[pat_num] != Initial_status[pat_num] ) { //Pattern pass/fail transition 
	  PatTransition[pat_num] = TRUE;
	  if( Initial_status[pat_num] ) { // Initial status was pass
	    pass_val =  start_val + ( serial_count - 1 ) * resolution; //Min pass period for "PPPF..." with resolution < 0
	    slowest_val = pass_val > slowest_val ? pass_val : slowest_val;
	    
            cprintf( out_file,"%-6d", lognum++ );
	    cprintf( out_file,"%-15s", EV_NS( EVt_return_float_string( "", pass_val, disp_unit1 ) ) );
            if( !checkmodestring )
              cprintf( out_file,"%-15s", EV_NS( EVt_return_float_string( "", ( 1/pass_val ) * Multiplier, disp_unit2 ) ) );
            else if( validratio ){
              cprintf( out_file,"%-10s", EV_NS( EVt_return_float_string( "", 1/( pass_val/systemratio ), disp_unit2 ) ) ); 
              cprintf( out_file,"%-10s", EV_NS( EVt_return_float_string("", 1/pass_val, disp_unit2 ) ));
              cprintf( out_file,"%-15s", EV_NS( EVt_return_float_string( "", 1/( ( pass_val/systemratio )*interfaceratio ) , disp_unit2 ) ) );
            } 
	    cprintf( out_file,"%-6d", pat_num ); 
            EV_String PatName;
            EVt_getpatname( pat_num, site, PatName ); 	
            cprintf ( out_file, "%-s\n", EV_NS( PatName.getSafeString() ) );
            if( Fail_log ) {
	      cprintf( out_file,"First Fail:%-s\n",EV_NS ( evc_RunTime::IDPatternVector( fail_pid[pat_num], fail_offset[pat_num] ) )  );
	      cprintf( out_file,"Fail Count:%d\n", EVe_BaseEtic::PatternCount( TEST_COUNT, site ) ); 
	      displaypins( fail_pins.get_entry( pat_num ), out_file );
            }
	    	    				
	 }
	 else { // Initial status was fail
           pass_val = start_val + ( serial_count ) * resolution; //Min Pass per for "FP" will be current point with resolution > 0
	   slowest_val = pass_val > slowest_val ? pass_val : slowest_val; 
	  
	   cprintf( out_file,"%-6d", lognum++ );
	   cprintf( out_file,"%-15s", EV_NS( EVt_return_float_string("", pass_val, disp_unit1 ) ) );
           if( !checkmodestring )
             cprintf( out_file,"%-15s", EV_NS( EVt_return_float_string( "", ( 1/pass_val ) * Multiplier, disp_unit2 ) ) );
           else if( validratio ){
             cprintf( out_file,"%-10s", EV_NS( EVt_return_float_string( "", 1/( pass_val/systemratio ), disp_unit2 ) ) ); 
             cprintf( out_file,"%-10s", EV_NS( EVt_return_float_string("", 1/pass_val, disp_unit2 ) ));
             cprintf( out_file,"%-15s", EV_NS( EVt_return_float_string( "", 1/( ( pass_val/systemratio )*interfaceratio ) , disp_unit2 ) ) );
           } 
	   
	   cprintf( out_file,"%-6d", pat_num ); 
           EV_String PatName;
           EVt_getpatname( pat_num, site, PatName ); 	
           cprintf ( out_file, "%-s\n", EV_NS( PatName.getSafeString() ) );
           if( Fail_log ) {
	     cprintf( out_file,"First Fail:%-s\n",EV_NS ( evc_RunTime::IDPatternVector( fail_pid[pat_num], fail_offset[pat_num] ) )  );
	     cprintf( out_file,"Fail Count:%d\n", EVe_BaseEtic::PatternCount( TEST_COUNT, site ) );
	     displaypins( fail_pins.get_entry( pat_num ), out_file );
           }
	   	   
	 } //End of else (Initial_status..
	}//End of If block(Point_Status...
	else { //No pass/fail transition
	  if( serial_count == num_points ) { //Last point of search loop
	    if( ( Initial_status[pat_num] ) && ( PatTransition[pat_num] == FALSE ) && ( FirstFail[pat_num]== FALSE ) ) {  //Pattern passed over whole range  
	      cprintf( out_file,"%-6d", lognum++ );
              cprintf( out_file,"%-15s", "   PASS  " );
              if( !checkmodestring )
                cprintf( out_file,"%-15s", "   PASS  " );
              else if( validratio ){
                cprintf( out_file,"%-10s", "  PASS   " ); 
                cprintf( out_file,"%-10s", "  PASS   " );
                cprintf( out_file,"%-15s", "  PASS   " );
              } 
              cprintf( out_file,"%-6d", pat_num ); 	
              EV_String PatName;
              EVt_getpatname( pat_num, site, PatName ); 	
              cprintf ( out_file, "%-s\n", EV_NS( PatName.getSafeString() ) );
              slowest_val = resolution > 0 ? stop_val : start_val; 
	      
	    }
		 
	   if( ( !Initial_status[pat_num] ) && ( PatTransition[pat_num] == FALSE ) ) { // Pattern failed over whole range
	      cprintf( out_file,"%-6d", lognum++ );
              cprintf( out_file,"%-15s", "   FAIL  " );
              if( !checkmodestring )
                cprintf( out_file,"%-15s", "   FAIL  " );
              else if( validratio ){
                cprintf( out_file,"%-10s", "  FAIL   " ); 
                cprintf( out_file,"%-10s", "  FAIL   " );
                cprintf( out_file,"%-15s", "  FAIL   " );
              } 
	      
	      cprintf( out_file,"%-6d", pat_num ); 
              EV_String PatName;
              EVt_getpatname( pat_num, site, PatName ); 	
              cprintf ( out_file, "%-s\n", EV_NS( PatName.getSafeString() ) );
	      if( Fail_log ) {
                cprintf( out_file,"First Fail:%-s\n",EV_NS ( evc_RunTime::IDPatternVector( fail_pid[pat_num], fail_offset[pat_num] ) )  );
	        cprintf( out_file,"Fail Count:%d\n", EVe_BaseEtic::PatternCount( TEST_COUNT, site ) ); 
		displaypins( fail_pins.get_entry( pat_num ), out_file );
              }
              slowest_val = resolution > 0 ? stop_val : start_val;

	   }
	  } //End of If block serial_count..
	} // end of else No Pass/Fail           	
      }//End of Pattern loop
      if( Fail_flag && ( nfails == terminate_after ) ) { //Fail frequencies equal to terminate_after
	 char buf[100] = "";
	 sprintf( buf, "Execution stopped after %d fail frequencies...", terminate_after);
	 if( lognum > stop_row){ //All patterns are logged already
	   cprintf( out_file,"\n%-23s\n",buf );
	   break;
	 }
	 for( pat_num = start_row; pat_num <= stop_row; pat_num++ ) {
	    if( PatTransition[pat_num] == TRUE )
	       continue;
	    if( ( Initial_status[pat_num] ) && ( PatTransition[pat_num] == FALSE ) && ( FirstFail[pat_num]== FALSE ) ) 
	         continue; //If pattern passed till terminate_after no need to log as it could have failed later
	    if( ( !Initial_status[pat_num] ) && ( PatTransition[pat_num] == FALSE ) ) {//If Pattern failed till terminate_after
	       cprintf( out_file,"%-6d", lognum++ );
               cprintf( out_file,"%-15s","   FAIL  " );
               if( !checkmodestring )
                 cprintf( out_file,"%-15s","   FAIL  " );
               else if( validratio ){
                 cprintf( out_file,"%-10s", "  FAIL   " ); 
                 cprintf( out_file,"%-10s", "  FAIL   " );
                 cprintf( out_file,"%-15s", "  FAIL   " );
               } 
	       cprintf( out_file,"%-6d", pat_num ); 
               EV_String PatName;
               EVt_getpatname( pat_num, site, PatName ); 	
               cprintf ( out_file, "%-s\n", EV_NS( PatName.getSafeString() ) );
               if( Fail_log ) {
                 cprintf( out_file,"First Fail:%-s\n",EV_NS ( evc_RunTime::IDPatternVector( fail_pid[pat_num], fail_offset[pat_num] ) )  );
	         cprintf( out_file,"Fail Count:%d\n", EVe_BaseEtic::PatternCount( TEST_COUNT, site ) ); 
		 displaypins( fail_pins.get_entry( pat_num ), out_file );
               }
               slowest_val = resolution > 0 ? start_val + ( serial_count ) * resolution : start_val;
            }
	 } 
	 cprintf( out_file,"\n%-23s\n",buf );
	 break;
      }//End of Patterns failed till terminate after
    }// End of Search error loop
  } //End of Serial count loop

  if( tr_sp->reset_flag == EVs_RUN_MODE ){
    if( checkmodestring && validratio ) 
      slowest_val = slowest_val/systemratio;
    else
      slowest_val = slowest_val/Multiplier;
  }

  Search_param.RestoreParameters (); 
  thread -> SetPatRow( -1 );
  delete [] fail_offset;    
  delete [] fail_pid;
  delete [] PatTransition;
  delete [] FirstFail;
  delete [] Initial_status;
  delete [] Point_status;
  
  return( slowest_val );                               

}//End of EVt_run_freqsort


//############################TIFreqSortEngine################################
//#                                                                         #
//#  This function performs search along frequency/period axis in coarse    #
//#  and fine steps until exact transition point is obtained.Calls function #
//#  EVt_run_freqsort to execute patterns serially from transition point.   #
//#  Displays output if there is no fail point along search axis.           #
//#                                                                         #
//###########################################################################

  
tr_float_t TIFreqSortEngine( EVO_Axis* meas_axis, EVO_Thread* thread, int active_thread, int start_row, int stop_row, int terminate_after, boolean Fail_flag, tr_float_t Multiplier,tr_float_t Voltage, tr_float_t Temperature, boolean Coarse_search, boolean Fail_log, FILE* out_file, ev_SiteNumber site )
{
  tr_float_t  ret_val = 0.0;
  if ( tr_sp->reset_flag != EVs_RUN_MODE )
    return ( ret_val );
  
  EV_FifoSwitch switch_fifo( __FILE__, __LINE__ );

  double slowest_val = 0.0;

  char testbuffer[256] = ""; 
  int col = ev_RunTime.GetTMColumn();
  sprintf( testbuffer, "%s/%s", EV_NS( evc_RunTime::GetTestObjectName () ),EV_NS( evc_RunTime::GetTestColTitle( col ) ) ); 

  char threadbuffer[256] = "";
  sprintf( threadbuffer, "%s/%s", EV_NS( evc_RunTime::GetPatternSequenceName() ), EV_NS( evc_RunTime::GetThreadName() )  );
 
  const char* testname = NULL;
  const char* levelsname = NULL; 
  
  testname =  EV_NS( evc_RunTime::GetTestObjectName () );
  EVO_OldTest* testobj = ( EVO_OldTest* ) TR_FindSymbol( testname, EV_TEST );
  
  if( testobj != NULL ) {
     BaseSymbol* argobj = testobj -> GetArrayArgObjPtr( 3, col ); // levels is in 4th row i.e 3rd index
     if( argobj != NULL && argobj -> GetType() == EV_LEVELS ) 
        levelsname = EV_NS( argobj -> GetName() );
     if( levelsname == NULL ) {	  
       int numentries = testobj -> GetNumOfSetupObjects( EVT_ON_ENTRY );
       for( int jj = 0; jj < numentries ; jj++) {
          BaseSymbol* entryobj =  testobj -> GetSetupObject( EVT_ON_ENTRY, jj );
          if( entryobj != NULL && entryobj -> GetType() == EV_LEVELS )
      	    levelsname = EV_NS( entryobj -> GetName() );
       }	 
     }
  }
  char specbuffer[256] = "";
  const char* specname = NULL;
  const char* catname = NULL;
  const char* maskname = NULL;
  const char* paramname = NULL;
  const char* paramx_name = NULL;

  paramname = EV_NS( ( *meas_axis ).GetSendTo( 0, 0 ) );
  EVO_Parameter* paramobj     = ( EVO_Parameter* ) TR_FindSymbol( paramname, EV_PARAM );
  if( paramobj == NULL ) {
     Expr* xexpr = BaseSymbol::ExprLookup(( *meas_axis ).GetSendTo(0, 0));
     if( xexpr != NULL ) {
       int numxdesc = xexpr -> NumberDirectDescendents() ;
       for( int i = 0; i < numxdesc ; i++ ){
          Expr* descxexpr = xexpr -> GetDirectDescendent(i);
          if( descxexpr != NULL ) {
            BaseSymbol* descxsymb = descxexpr -> GetBaseSymbol();
            if( descxsymb != NULL && descxsymb -> GetType() == EV_PARAM ){
              paramx_name = EV_NS( descxsymb -> GetName() );
              paramobj = ( EVO_Parameter* ) TR_FindSymbol( paramx_name, EV_PARAM )  ;
              break;
            }
          }
       }
     }
  }

  if( paramobj != NULL ) {
   EVO_Spec* specobj = paramobj -> GetParentSpec();
   if( specobj!= NULL ) {
      specname = EV_NS( specobj -> GetName() ) ;
      int catnum = specobj -> GetActiveCategory();
      catname = specobj -> GetCategoryName( catnum );
      const EVO_Mask* maskobj = specobj -> GetActiveMask();
      maskname = maskobj != NULL ? EV_NS( maskobj -> GetName() ) : NULL;
   }
	 
  } 
  if( paramx_name == NULL )   
    sprintf( specbuffer, "%s/%s/%s/%s", EV_NS( specname ), EV_NS( catname ), EV_NS( maskname ), EV_NS( paramname ) );
  else
    sprintf( specbuffer, "%s/%s/%s/%s", EV_NS( specname ), EV_NS( catname ), EV_NS( maskname ), EV_NS( paramx_name ) );
  
  

  EV_String var_unit  = meas_axis -> GetVarianceUnit( 0 );         // parameter variance unit 
  EV_String rev_unit  = "Hz";
  int num_points = meas_axis -> GetNumOfDataPoints();
  
  
  double start_val      = meas_axis -> GetStartValue(0);            // start value
  double stop_val       = meas_axis -> GetStopValue(0);             // stop value
  double pass_val       = 0.0;
  double resolution     = num_points ? ( stop_val - start_val )/num_points : ( stop_val - start_val );
  
    
        
  cprintf( out_file, "\n******Frequency Sort Patterns with the following parameters:\n\n" );
    
  cprintf( out_file, " Start value            :" "%-23s\n", EV_NS( EVt_return_float_string("", start_val, var_unit) ) );    
  cprintf( out_file, " Stop value             :" "%-23s\n", EV_NS( EVt_return_float_string("", stop_val, var_unit) ) );
  cprintf( out_file, " Resolution             :" "%-23s\n", EV_NS( EVt_return_float_string("", fabs(resolution), var_unit) ) );
  cprintf( out_file, " Axis Specs             :" "  %-s\n", EV_NS( specbuffer ) );
  cprintf( out_file, " Test/Column            :" "  %-s\n",  EV_NS( testbuffer ) );
  cprintf( out_file, " PatternSequence/Thread :" "  %-s\n",  EV_NS( threadbuffer ) );
  cprintf( out_file, " Levels                 :" "  %-s\n",  EV_NS( levelsname ) );
  if( Fail_flag )
    cprintf( out_file, " Terminate_after        :" "   %d\n", terminate_after );
  else
    cprintf( out_file, " Terminate_after        :\n");
	
  if( Voltage != TR_NO_FLOAT)
    cprintf( out_file, " Voltage                :" "%-23s\n", EV_NS( EVt_return_float_string("", Voltage, "V") ) );
  else
    cprintf( out_file, " Voltage                :\n");
	
  if( Temperature != TR_NO_FLOAT)
    cprintf( out_file, " Temperature            :" "%-23s\n", EV_NS( EVt_return_float_string("", Temperature, "C") ) );		
  else
    cprintf( out_file, " Temperature            :\n");
	
  cprintf( out_file, " Test Site              :" "   %d\n\n", site);
  
  char  start_date_stamp[25] = "";
  time_t start_time = time((time_t *)0);
  struct tm *sts = localtime(&start_time);
  strftime(start_date_stamp, sizeof(start_date_stamp), "%a %b %d %T %Y", sts);  
  cprintf( out_file, "Start Time:%s\n\n",start_date_stamp );

  boolean checkmodestring = FALSE;
  if( Multiplier == TR_NO_FLOAT ) {
     checkmodestring = TRUE;
     Multiplier = 1;
  }                                           
  
  if( Coarse_search == TR_NO_INT )
    Coarse_search = FALSE;     //By default it's false 
  
  if( Fail_log == TR_NO_INT )
    Fail_log = FALSE;     //By default it's false
 
    
  sprintf( EVt_msg, "TIFreqSort_%s_", EV_NS( EVt_MAJOR_ID ) );
  evc_Search   Search_param( EVt_msg, meas_axis, search_id++ );
  evS_search_errors  search_status = EVS_NO_ERRORS;
        
  int serial_start_point = 0;
  int coarse_start_point = 0;
  int fine_start_point = 0;
  int coarse_step = num_points/6;
  int fine_step = 1;
  
  boolean TransitionFound = FALSE;
  boolean CoarseTransition = FALSE;
  boolean FineTransition = FALSE;
  boolean Initial_status = TRUE;
  boolean Point_status = TRUE ;
  int search_start_point = coarse_start_point;
  int search_step = coarse_step;
  
      
  EV_Pgid test_pins = ev_RunTime.GetTMPins ();
  evc_Pgid evc_test_pins = evc_Pgid(test_pins);
  if( test_pins.Valid() ) 
      evc_RunTime::MaskUntestedPins( evc_test_pins );
     
           
  for( int search_count = search_start_point; search_count <= num_points; search_count+=search_step ) {
    if( Coarse_search == FALSE )
      break;
    if( search_step <= 0 )
      break;
    if( TransitionFound == TRUE ) {
      search_count = search_start_point;
      TransitionFound = FALSE;
    }

    Search_param.Setup ( search_count, search_status );
    evc_TestPatternControl TP ( active_thread );
    TP.SetSiteNumber ( site ); 
    TP.Execute();
    if( search_status == EVS_NO_ERRORS ) {
      
      if( search_count == search_start_point ) {
        Initial_status =   TP.GetLastResult();
	Point_status = Initial_status;
      }
      else
        Point_status =   TP.GetLastResult() ; 
      if( Point_status != Initial_status ) {
	TransitionFound = TRUE;
	if( CoarseTransition == FALSE ) {    
	  CoarseTransition = TRUE;
	  fine_start_point = (int32)(search_count - ( 1.5*coarse_step ));
          if( fine_start_point >= 0 ) {
	    search_start_point = fine_start_point;
	    search_count = search_start_point;
            search_step = fine_step;
            continue;
          }
          else {
	    search_count = search_start_point = 0;
	    search_step = fine_step;
	    continue;
	  }			    
        }
        if( FineTransition == FALSE ) {
	  FineTransition = TRUE;
	  serial_start_point = search_count - 4; // Gives point to execute patterns serially 
	  if( serial_start_point < 0 )
	    serial_start_point = 0;
	  break;
        }   
      }//if Point_status block
    }//if search_status block
    if ( search_count + search_step > num_points ) // just to ensure it does nt skip last point
      search_step = num_points - search_count;
    if ( tr_sp->reset_flag != EVs_RUN_MODE ) {
      Search_param.RestoreParameters ();
      return ( 0.0 );
    }

  }  //End of search loop

  int systemratio = 1;
  int interfaceratio = 1;
  boolean validratio = FALSE; 
  boolean firstmodestring = TRUE;
  EV_String modestr;
  EV_String sysfooter;
  EV_String memfooter;

  if( checkmodestring ){
    for( int pat_num = start_row; pat_num <= stop_row; pat_num++ ) {
       if( tr_sp->reset_flag != EVs_RUN_MODE ) 
          break;
       if( pat_num != start_row )
         firstmodestring = FALSE;
       EV_String thispatname;
       EVt_getpatname( pat_num, site, thispatname );
       EVt_getbusratios( thispatname, systemratio , interfaceratio, validratio, modestr, sysfooter, memfooter, firstmodestring );
       if( !validratio )
         break;
    }
  }
  if( !checkmodestring ) {
    cprintf( out_file,"%-6s""%-15s""%-15s""%-6s""%-s\n","S.No", "Pass Period" ,"Frequency" ,"Block","Pattern Name" );
    cprintf( out_file,"%-6s""%-15s""%-15s""%-6s""%-s\n","----", "-----------", "---------", "-----","------------" );
  }
  else if( checkmodestring && validratio ){
    cprintf( out_file,"%-6s""%-15s""%-10s""%-2s""%-8s""%-2s""%-13s""%-6s""%-s\n","S.No", "Pass Period" , "  CPU","  ",sysfooter.getSafeString(),"  ", memfooter.getSafeString(), "Block", "Pattern Name" );
    cprintf( out_file,"%-6s""%-15s""%-35s""%-6s""%-s\n","----", "-----------", "------------------------------", "-----","------------" );
  }
  else if( checkmodestring && !validratio ){
    cprintf( out_file,"%-6s""%-15s""%-6s""%-s\n","S.No", "Pass Period" , "Block","Pattern Name" );
    cprintf( out_file,"%-6s""%-15s""%-6s""%-s\n","----", "-----------",  "-----","------------" );
  }
  
    
  slowest_val   = resolution > 0 ? stop_val : start_val;


   
  if( Coarse_search == TRUE && TransitionFound == FALSE && Initial_status ) {
    for ( int pat_num = start_row; pat_num <= stop_row; pat_num++ ) {
      if( tr_sp->reset_flag != EVs_RUN_MODE ) 
          break;
      cprintf( out_file,"%-6d", pat_num );  //pat_num here also represents S.No.
      cprintf( out_file,"%-15s","   PASS  " );
      if( !checkmodestring )
        cprintf( out_file,"%-15s", "   PASS  " );
      else if( validratio ){
        cprintf( out_file,"%-10s", "  PASS   " ); 
        cprintf( out_file,"%-10s", "  PASS   " );
        cprintf( out_file,"%-15s", "  PASS   " );
      }
      cprintf( out_file,"%-6d", pat_num );
      EV_String PatName;
      EVt_getpatname( pat_num, site, PatName ); 	
      cprintf ( out_file, "%-s\n", EV_NS( PatName.getSafeString() ) );
 
    }
    if( tr_sp->reset_flag == EVs_RUN_MODE ){
      if( checkmodestring && validratio ) 
        slowest_val = slowest_val/systemratio;
      else
        slowest_val = slowest_val/Multiplier;
      ret_val = slowest_val;
    }
    
    Search_param.RestoreParameters ();
  }    
  else 
    ret_val = EVt_run_freqsort( thread, active_thread, start_row, stop_row, terminate_after, Fail_flag, out_file, serial_start_point, start_val, stop_val, resolution, num_points, var_unit, rev_unit, Search_param, Multiplier, checkmodestring, validratio, systemratio, interfaceratio, Fail_log, site );
  
  
  if( tr_sp->reset_flag != EVs_RUN_MODE )
     return( 0.0 );	  
  
  return( 1/ret_val );

}//End of TIFreqSortEngine


  
//#########################################################################
//#                                                                       #
//#  This is the actual main MicroFlowMethod function.                    #
//#                                                                       #
//#########################################################################

ev_multi_float TIFreqSort::Execute( void )
{
//############## Run common initialization routine:
    
  if( !EVt_MF_initialization( (evm_BaseMFMethod*)this, TM_FUNCTIONAL, "TIFreqSort" ) )
    return( TR_NO_FLOAT );

//############# Check additional errors, if enabled:
    
  if( EVt_PARAM_CHECK_ON ) {
    if( EVt_NUMBER_OF_PATTERN_STOPS == 0 ) {
        //----- Entry objects:
      EVm_error( "PatternSeq entry object is not specified.\n\tIt is required to perform this test.", __FILE__, __LINE__ );
      return( TR_NO_FLOAT );
    }
    if( Axis_setup == NULL ) {
      EVm_error( "No Axis object specified for Axis_setup argument.", __FILE__, __LINE__ );
      return( TR_NO_FLOAT );
    }
  }

//#######  Setup local parameters to pass into search engine

  EVO_Axis*       meas_axis;
  EVO_PSeq*       pseq;
  EVO_Thread*     thread;
  ev_multi_float  ret_freq = 0.0;                                 // max frequency to be returned 
  int             active_thread ;                                 // active pattern index
  int             num_pat_rows = 1;                               // number of pattern rows in the active thread
  char*           pseq_name = NULL ;                              // pattern sequence name
  FILE*           out_file;                                       // output file handle for FreqSort_to_Log mode

   
//####### Get and check the axis information
  
  meas_axis = ( EVO_Axis* )Axis_setup;                             // enVision++ axis object
  const char* var_unit  =  meas_axis ->GetVarianceUnit( 0 );
  
  if( strcmp( var_unit, "s" ) ) {
    EVm_error( "Axis parameter should be of type seconds(s) to perform this test.", __FILE__, __LINE__ );
    return( TR_NO_FLOAT );
  }
            
//#######  Get and Check the Pattern index . See if local Pattern index is used or Global.
    
  pseq_name = ( char* )evc_RunTime::GetPatternSequenceName();      // active pattern sequence name 
  pseq      = ( EVO_PSeq* ) TR_FindSymbol( pseq_name, EV_PAT_SEQ ); // enVision++ pattern sequence object 
    
  
  active_thread = pseq->GetActiveThreadIndex();                // pattern index from test / pattern sequence
  
        
//#######  Get the number of rows in the active thread object 
   
    
  thread   = pseq->GetThread( active_thread );                     // enVision++ active thread object
  EVO_GenericExec & Gen_exec = thread->GetExec ();
  num_pat_rows = Gen_exec.GetNumPatRows ();// number of pattern rows
  
          
//#######  Get and Check the Start / End pattern rows. See if only a subset of the thread is to be run.

  if( Start_patrow == TR_NO_INT )  
    Start_patrow = 0;                                           // default value for start pattern row 
  
  else if(( Start_patrow < 0 ) || ( Start_patrow > num_pat_rows - 1 )) {
        sprintf( EVt_msg,"Starting Pattern Row (%d) is out of Range\nMust be 0 or smaller than total number of rows(%d) .",Start_patrow, num_pat_rows );
        EVm_error( EVt_msg,__FILE__, __LINE__ );
        return( TR_NO_FLOAT );
  }
            
  if( End_patrow == TR_NO_INT )         
    End_patrow = num_pat_rows - 1;                              // default value for stop pattern row
    
  else if(( End_patrow < Start_patrow ) || ( End_patrow > num_pat_rows - 1 )) {
        sprintf( EVt_msg,"Ending Pattern Row (%d )is out of Range. Must be smaller than total\nnumber of rows (%d )and greater then Starting Pattern Row (%d).", End_patrow, num_pat_rows, Start_patrow );
        EVm_error( EVt_msg, __FILE__, __LINE__ );
        return( TR_NO_FLOAT );
  }
    
 
 //#######  Get and Check the Terminate_after 
 

  boolean Fail_flag = Terminate_after == TR_NO_INT ? FALSE : TRUE;
  
  if( Fail_flag && Terminate_after <= 0 ) {
    sprintf( EVt_msg," Terminate_after (%d )is out of Range.\n Must be greater than 0. ", Terminate_after );
    EVm_error( EVt_msg, __FILE__, __LINE__ );
    return( TR_NO_FLOAT );
  }

//#######  Checking to see if we need to open a file

  if( Filename.isEmpty() == 0 )
    out_file = EVt_open_out_file( Filename, __FILE__, __LINE__ ); // output file for log
  else
    out_file = NULL;
        
     

//----- Guarantee that pattern is not in continuous mode:
  if( EVt_pattern_in_continuous_mode() ) {
    EVm_error( "Cannot search with pattern in continuous mode.", __FILE__, __LINE__ );
    return( TR_NO_FLOAT );
  }

//####### Turn off Datalog if its on

  const int maxdlogs = 10;
  boolean changed_dlogstr = FALSE;
  boolean changed_GlobalDlog = FALSE;
  EV_FILTER_TYPE GlobalDlog;

 
  if( evc_RunTime::GetDatalogState() != EVC_DATALOG_OFF ) {

    if( ( EV_CURTP -> GetDlogFilter() ) != EV_FILTER_OFF ) {
      GlobalDlog = EV_CURTP -> GetDlogFilter();
      EV_CURTP -> SetDlogFilter ( EV_FILTER_OFF );
      changed_GlobalDlog = TRUE;
    }
     
    EVO_DLMid1d *immed = EV_CURTP -> GetImmediateArray();
    EVO_DLMid1d *buff = EV_CURTP -> GetBufferedArray();
    for ( int dlogN = 0; dlogN < maxdlogs ; dlogN++ ) {
       if( immed != NULL ) { 
	 if( ( EV_CURTP -> GetDLogFilterValue ( dlogN ) )!= EV_FILTER_OFF ) {
	    EV_CURTP -> ModifyDlogFilter ( dlogN, EV_FILTER_OFF );
	    changed_dlogstr = TRUE;	     	 
	 }
       }
       if( buff != NULL ) { 
	 if( ( EV_CURTP -> GetDLogFilterValue ( dlogN ) )!= EV_FILTER_OFF ) {
	   EV_CURTP -> ModifyDlogFilter ( dlogN, EV_FILTER_OFF );
	   changed_dlogstr = TRUE;
	 }
       }
    }
  }
  
  //#######  Done setting up local variables  

  ev_SiteInfo      present_sites = EVs_ACTIVE_SITES;
  ev_SiteIterator  EVs_ActiveIter( &EVs_ACTIVE_SITES );
  

  for( ev_SiteNumber EVs_Search_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); EVs_Search_site = EVs_ActiveIter.Next() ) {  
     
     if( tr_sp->reset_flag != EVs_RUN_MODE )
        break;
     set_active_sites( EVs_Search_site, __FILE__, __LINE__, "TIFreqSort" );           
     ret_freq[EVs_Search_site] = TIFreqSortEngine( meas_axis, thread, active_thread, Start_patrow, End_patrow,Terminate_after, Fail_flag, Multiplier, Voltage, Temperature, Coarse_search, Fail_log, out_file, EVs_Search_site ); 
     char  stop_date_stamp[25] = "";
     time_t start_time = time((time_t *)0);
     struct tm *sts = localtime(&start_time);
     strftime( stop_date_stamp, sizeof(stop_date_stamp), "%a %b %d %T %Y", sts );
     cprintf( out_file, "\nStop Time:%s\n",stop_date_stamp );
  
  }

  set_active_sites( present_sites, __FILE__, __LINE__, "TIFreqSort" );
  
  //#######  Turn Datalog back to original state

  if( changed_dlogstr == TRUE )
     EV_CURTP -> CheckAndUnjamDlogFilters ();

  if( changed_GlobalDlog == TRUE )
     EV_CURTP -> SetDlogFilter ( GlobalDlog );

    
  if ( out_file != ( FILE* )NULL ) {
    cprintf( out_file,"\n -----> Data output to file and closed.\n" );
    fclose( out_file );
  }
  else
    cprintf( out_file,"\n -----> No File to open.\n" );
  
  EVm_MF_conclusion();    
  return( ret_freq ); 
                                 
} // End of TIFreqSort::Execute 

//######################################

void TIFreqSort::StartUp( void )
{
    ( void ) TIFreqSort::ParamCheck( );
    
    
} //End of TIFreqSort::StartUp 

//######################################

boolean TIFreqSort::ParamCheck( void )
{
//----- Verify Axis_setup is of type Axis.
  if( EVt_invalid_axis_object( ( EVO_Axis* )Axis_setup, -1, __FILE__, __LINE__) ) 
    return( FALSE );
//----- No errors:
  return( TRUE );
} // End of TIFreqSort::ParamCheck */

//######################################

void TIFreqSort::Reset( void )
{
} // TIFreqSort::Reset */

//######################################

const char* TIFreqSort::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // End of TIFreqSort::CompileDate */

//######################################
