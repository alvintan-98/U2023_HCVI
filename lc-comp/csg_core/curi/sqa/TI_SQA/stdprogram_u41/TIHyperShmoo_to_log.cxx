/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIHyperShmoo_to_log.cxx                
        VERSION NO.     : 1.3
        FILE CREATED    : 11/29/12 14:31:41
        PREVIOUS DELTA  : 04/01/04 22:36:32
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIHyperShmoo_to_log.cxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIHyperShmoo_to_log.cxx          ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     08/13/02    First release of TIHyperShmoo_to_log ***/
/***        1.2     03/30/04    Fixes for R6 compiler                ***/
/***  dvo   1.3     04/01/04    Change loop variable decs to maintain***/
/***                            R6 and pre-R6 compatibility          ***/
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//  Author : Mahesh Dua, 2002-06-05
//  Module : TIHyperShmoo_to_log.cxx
//  Purpose: Source file for TIHyperShmoo_to_log
//  Revision History:
//      06-25-2002   Ramana  Changed Acquision method of failing pins and pattern offsets
//                           by using ev_TestPatternControl and BaseEtic objects
//******************************************************************************

/***********************************************************************/
/***                Documentation                                    ***/
/***                    TIHyperShmoo_to_log (Microflow Method)

Hyper Shmoo to Log (Microflow Method)

Functionality
-------------

Hyper Shmoo to Log is a custom microflow event designed for TI. It is intended
to mimic the tool from the Polaris. Hyper shmoo will generate output to both the
dataviewer and a disk file. TIHyperShmoo_to_log will perform a 2 dimensional search
at every point. The algorithm used is to run all patterns in the thread serially at
each point before stepping to next point. The fails that are found at each step for
each pattern are stored into an array with a unique alpha character representing the
failing vector and pins. Once all patterns are executed for each step the pass/fail
information is AND'd together and the result is output. A (*) for a pass or a (.)
for a fail. Once all steps have been run and the composite shmoo is complete a shmoo
for each pattern is then output with the stored alpha characters and failing pin
information.


Parameters
----------

X_Axis_setup (Input argument, Single value Axis object type): 
------------------------------------------------------------- 
    The Axis object name, as defined in the Axis Tool, to be used as the argument 
    definition to the Standard search calls. 
 
    This is a required entry, and provides information for the search performed by 
    this MicroFlow Method. 
 
    Refer to the Axis Tool for details about an Axis object. 
 
    Examples: 
 
        Data_bus_setup 
        Prop_delay 

Y_Axis_setup (Input argument, Single value Axis object type): 
------------------------------------------------------------- 
     
    The Axis object name, as defined in the Axis Tool, to be used as the argument 
    definition to the Standard search calls. 
     
    This is a required entry, and provides information for the search performed by 
    this MicroFlow Method. 
     
    Refer to the Axis Tool for details about an Axis object. 
     
    Examples: 
     
        Data_bus_setup 
        Prop_delay 

Start_patrow (Input argument, Single value of Integer type): 
------------------------------------------------------------     
    This field is optional. If left blank a starting PatRow of 0 is assumed. 
    An entry in this field will be used only if a subset of the pattern rows 
    are to be executed. 
     
    The PatRow number refers to the patrow field in the Pattern Sequence Tool. 
    This entry will deal with Single pattern executions or Pattern Block executions. 
     
    Examples: 
        0 
        1234 

End_patrow (Input argument, Single value of Integer type): 
----------------------------------------------------------    
    This field is optional. If left blank a ending PatRow equal to the 
    total patrpws in the thread is assumed. 
    An entry in this field will be used only if a subset of the pattern rows 
    are to be executed. 
     
    The PatRow number refers to the patrow field in the Pattern Sequence Tool. 
    This entry will deal with Single pattern executions or Pattern Block executions. 
     
    Examples: 
        10 
        1234 

Filename (Input argument, Single value String type): 
 ---------------------------------------------------   
    This field is optional. If used output is sent to a file. 
     
    Example 
        'PART1_Sortdata' 
        
*********************************************************************************/


// IMPORT LIBRARIES ***********************************************************

#include "TIHyperShmoo_to_log.hxx"
#include "TIHyperShmoo_to_log.mid"
#include <TIPattern.hxx>
#include <PSeq.hxx>
#include <GenericExec.hxx>
#include <evc_TestPatternControl.hxx>


#define BUFFER_DATA_SIZE 1024

const char *evH_get_response_log_token (ev_RTLS_func_results);
boolean evH_get_response_log_status (char);


#define EVt_MAX_PAT_LOCS    ('z' - 'A'+ 1)
typedef struct{
    int CpmPid;
    int CpmOff;
    int DpmPid;
    int DpmOff;
    int Count;
    int NumHits;
    char PinBuff[MAX_TESTER_PINS];
}ev_PatLocTable;



//##################################cprintf##################################
//#                                                                         #
//#  This function outputs the results to dataviewer and also logs to file  #
//#  if it exists.                                                          #
//#                                                                         #
//###########################################################################


void cprintf( FILE* out_file, char* format, ... )
{
  va_list arg_pointer;
  char    buffer[BUFFER_DATA_SIZE];
// Get the variable argument list and send it off to sprintf to create our output line.
  va_start( arg_pointer, format );
  vsprintf( buffer, format, arg_pointer );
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


FILE* EVt_open_out_file( const char* Filename, char* file, const int line )
{
  FILE* log_file = ( FILE * )NULL;
  char  pathname [BUFFER_DATA_SIZE];
  char  errmsg[256];
  if( Filename[0] == '/' ) { //Absolute path
    if( Filename[strlen( Filename ) - 1] == '/' ) { // Absolute Path only
      sprintf( errmsg,"File name(%s) is not complete.\n It is required to log results",Filename );
      EVm_error( errmsg,__FILE__, __LINE__ );
      return( NULL );
    }
    else
     ( void )sprintf( pathname, "%s", Filename );
  }
  else { //relative path
    char dir[BUFFER_DATA_SIZE];
    strcpy( dir, EV_CURTP->GetDir() );
    int ii;
    for ( ii = strlen(dir); ii > 0; ii-- )
      if ( dir[ii] == '/' )
	break;
    dir[ii + 1] = '\0'; // Remove file name
    if ( Filename[strlen( Filename ) - 1] == '/' ) { // Relative Path only
     sprintf( errmsg,"File name(%s) is not complete.\n It is required to log results",Filename );
        EVm_error( errmsg,__FILE__, __LINE__ );
        return( NULL );
    }
    else  // Relative Path and file name
      ( void )sprintf( pathname, "%s%s", dir, Filename );
  }
  if ( ( log_file = fopen( pathname, "r" ) ) != ( FILE* )NULL ) { // File exists already
    fclose( log_file );
    ( void )sprintf( EVt_msg, "\\mv %s %s.bak", pathname, pathname );
    system( EVt_msg );
  }
  if ( (log_file = fopen( pathname, "w+" ) ) == (FILE* )NULL ) { // Open file in write mode
    ( void )sprintf( EVt_msg, "Unable to create log file '%s'.", EV_NS( pathname ) );
    EVm_error( EVt_msg, file, line );
    return( NULL );
  }
  return( log_file );
} // End of EVt_open_out_file


//############################EVt_getpatname##################################
//#                                                                         #
//#  This function returns end pattern name within current block.           #
//#                                                                         #
//###########################################################################


const char* EVt_getpatname( int pat_num, ev_SiteNumber site)
{
 VIntArray storage;
 int num_rows = evc_RunTime:: GetExecutionRecord( storage, site);
 int block = 0;
 char PatName1[200];
 PatName1[0] = '\0';
 ev_ThreadConfig* Info = ( ev_ThreadConfig* ) storage.GetArray ();
 for( int ii = 0; ii < num_rows; ii++ ) {
   const char* PatName = evc_RunTime::GetPatternName ( Info[ii].Pid );
   if( ( PatName != NULL ) && ( Info[ii].EBlock ) && ( block == pat_num ) ){ 
   	strcpy(PatName1, PatName);
	break;
   }	
   if( Info[ii].EBlock ) block++;
 }
 return( PatName1 );
}



//##########################EVt_getfailinfo################################                                                                     
//#                                                                       #
//# Returns fail pattern's pid,offset and DPM/CPM type                    #
//#                                                                       #
//#########################################################################

int EVt_getfailinfo(ev_PatLocTable &Loc, char& PatChar, int& FAILPid)
{
    int Offset = 0;
    EVO_PSeq* Seq = ev_RunTime.GetPSeq(0);
    EVO_Thread* Thread = Seq->GetThread(Seq->GetActiveThreadIndex());
    EVP_ExecutionMode Mode = Seq->SequenceType();
    EVO_GenericLoader &Ldr = Thread->GetLoader();
    EV_PWTBase* active_pat = NULL;
    int NumPats = Ldr.GetNumPats();
    for (int ii = 0; ii < NumPats; ii++) {
      PatternLV *Pat = Ldr.GetPattern (ii);
      if (Pat != NULL) {
        int Pid = Pat->GetPID ();
        int StartLoc = Pat->GetPhysicalAddr();
        int NextPat = StartLoc + Pat->NumVectors();
	if( Pid == Loc.DpmPid ) {
	    active_pat = Pat -> GetParentObj ();
	    Offset = Loc.DpmOff;
	    FAILPid = Loc.DpmPid;
	    PatChar = 'D';
	    break;
        }
	else if( Pid == Loc.CpmPid ) {
	   active_pat = Pat -> GetParentObj ();
	   Offset = Loc.CpmOff;
	   FAILPid = Loc.CpmPid;
	   PatChar = 'C';
	}
     }
   }
 return( Offset );
}

//##########################ev_ProcessPatLoc###############################                                                                     
//#                                                                       #
//# Stores fail information in a structure if last result was fail        #
//#                                                                       #
//#########################################################################

static char ev_ProcessPatLoc (evc_TestPatternControl &tp,int site, ev_PatLocTable *Table, int &NumLoc, EV_Pgid& test_pins) {
    EV_FifoSwitch switch_fifo( __FILE__, __LINE__ );
    tr_assert(Table != NULL);
    int count = EVe_BaseEtic::PatternCount(TEST_COUNT, site);
    for (int ii = 0; ii < NumLoc; ii++) {
        if (Table[ii].Count == count) {
            Table[ii].NumHits++;
            return 'A' + ii;
        }
    }

    if (NumLoc < (EVt_MAX_PAT_LOCS - 1)) {
    	Table[NumLoc].Count = count;
        Table[NumLoc].CpmPid = EVe_BaseEtic::PatternPid (CONTROL_PATTERN, site);
        Table[NumLoc].CpmOff = EVe_BaseEtic::PatternOffs (CONTROL_PATTERN, site);
        Table[NumLoc].DpmPid = EVe_BaseEtic::PatternPid (DATA_PATTERN, site);
        Table[NumLoc].DpmOff = EVe_BaseEtic::PatternOffs(DATA_PATTERN, site);
        Table[NumLoc].NumHits = 1;
	tp.StuffFailingPins( test_pins, Table[NumLoc].PinBuff, MAX_TESTER_PINS);
        NumLoc++;
        return 'A' + NumLoc - 1;        // Compensate for increment
    }
    return '.';
}

//##########################print_pattern_shmoos###########################                                                                     
//#                                                                       #
//# Prints individual pattern shmoos from the information gathered by     #
//#  EVt_run_TIHyperShmoo_to_log                                           #
//#                                                                       #
//#########################################################################


void print_pattern_shmoos( char** point_char, int start_row, int stop_row, EVO_Axis* x_axis, int num_xpoints,int
num_xmarkers, double increment_xblock, double start_xval, double resolution_x,  char* dispx_unit, EVO_Axis* y_axis, int num_ypoints, double start_yval, double
resolution_y,  char* dispy_unit, EV_Pgid& test_pins, ev_PatLocTable** PatLoc, int* NumPatLoc, FILE* out_file, ev_SiteNumber site)
{
EV_FifoSwitch switch_fifo( __FILE__, __LINE__ );

if( tr_sp->reset_flag != EVs_RUN_MODE )
      return;

/*char dispx_unit[10], dispy_unit[10];
dispx_unit[0] = '\0';
dispy_unit[0] = '\0';
strcpy( dispx_unit, x_unit );
strcpy( dispy_unit, y_unit );*/

for ( int pat_num = start_row; pat_num <= stop_row; pat_num++ ) {
   if( tr_sp->reset_flag != EVs_RUN_MODE )
      return ;
   int xypoint = 0;
   const char* PatName = EVt_getpatname( pat_num, site );
   cprintf( out_file, "\n   Plot number %d.  Pattern object:  %-s\n", pat_num + 1, EV_NS( PatName ) );
   if ( test_pins.Valid() )
      cprintf( out_file, "\n   Pins:  %-s\n", EV_NS( test_pins.GetExprString() ));
   cprintf( out_file, "   Parameter:  %-s\n", EV_NS(( *x_axis ).GetSendTo( 0, 0 )));
    
   cprintf(out_file, "%s", "              " );
   int search_xcounter;
   for (search_xcounter = 0; search_xcounter <= num_xmarkers; search_xcounter++)
      cprintf( out_file, "%s ", EV_NS( EVt_get_float_string("", ( start_xval + increment_xblock *search_xcounter ), dispx_unit ) ) );
   cprintf( out_file, "(Resolution = %s )\n", EV_NS( EVt_get_float_string("", fabs(resolution_x), dispx_unit ) ) );
   cprintf( out_file, "%s", "                 |" );
   for (search_xcounter = 0; search_xcounter < num_xmarkers; search_xcounter++)
        cprintf(out_file, "v---------");
   cprintf( out_file, "v\n"); 

   int search_ycounter;
   for ( search_ycounter = 0; search_ycounter <= num_ypoints; search_ycounter++) { 
     if( tr_sp->reset_flag != EVs_RUN_MODE )
       return ;
     cprintf( out_file, "    "); 
     cprintf( out_file,"%s", EV_NS( EVt_get_float_string("  |",( start_yval + resolution_y * search_ycounter ), dispy_unit ) ) ); 
     for (search_xcounter = 0; search_xcounter <= num_xpoints; search_xcounter++ ) {
      if( tr_sp->reset_flag != EVs_RUN_MODE )
        return;
      cprintf( out_file, "%c", point_char[pat_num][xypoint++]);
     }
     cprintf( out_file, "\n"); 
   } 
   cprintf( out_file, "%s    ^ (Resolution = %s )\n","    ", EV_NS( EVt_get_float_string("", fabs(resolution_y), dispy_unit ) ) ); 
   cprintf( out_file, "%s    `---- %-32s\n\n","    " , EV_NS((*y_axis).GetSendTo(0, 0)));
    if ( NumPatLoc[pat_num] > 0 ){
    	cprintf( out_file, "%s" "%-3s  ""%-6s  ""%-8s  ""%-4s  ""%-60s""%s\n","    ","Loc","Points","Count","Type","Offset","Fail Pins");
        cprintf( out_file, "%s" "%-3s  ""%-6s  ""%-8s  ""%-4s  ""%-60s""%s\n","    ","---","------","-----","----","------","---------");
	for (int ii = 0; ii < NumPatLoc[pat_num]; ii++) {
            int offset = 0;
            char pat_char = ' ';
            int  fail_pid = 0;
            offset = EVt_getfailinfo( PatLoc[pat_num][ii], pat_char, fail_pid);
            cprintf ( out_file,"%s""%c    ""%-6d  ""%-8d  ""%cPM   ""%-60s""%s\n","    ",'A' + ii, PatLoc[pat_num][ii].NumHits,
            PatLoc[pat_num][ii].Count, pat_char, EV_NS( evc_RunTime::IDPatternVector( fail_pid, offset ) ), PatLoc[pat_num][ii].PinBuff );
	}
        cprintf ( out_file, "\n" );
   }
}

return;    
    
}
//##########################EVt_run_TIHyperShmoo_to_log#####################                                                                     
//#                                                                       #
//# Runs thread composite shmoo plot for all patterns at each point of    #
//#  X-axis & stores results in structures maintained for each pattern    #
//#                                                                       #
//#########################################################################
void EVt_run_TIHyperShmoo_to_log( char** point_char, EVO_Thread* thread, int active_thread, int start_row, int stop_row, EVO_Axis* x_axis,int num_xpoints,int
num_xmarkers, double increment_xblock, double start_xval, double resolution_x, const char* x_unit, EVO_Axis* y_axis, int num_ypoints, double start_yval, double
resolution_y, const char* y_unit, evc_Search& Search_param, evc_Search& Setup_param,
ev_PatLocTable** PatLoc, EV_Pgid& test_pins, FILE* out_file, ev_SiteNumber site )
{
EV_FifoSwitch switch_fifo( __FILE__, __LINE__ );

if( tr_sp->reset_flag != EVs_RUN_MODE )
      return;

evS_search_errors  search_status = EVS_NO_ERRORS;

int* NumPatLoc = new int[stop_row + 1];
for ( int i = 0; i < stop_row + 1; i++ ) 
 NumPatLoc[i] = 0;
 
int xypoint = 0;


char dispx_unit[10], dispy_unit[10];
dispx_unit[0] = '\0';
dispy_unit[0] = '\0';
strcpy( dispx_unit, x_unit );
strcpy( dispy_unit, y_unit );

cprintf(out_file, "\n   Thread composite shmoo data for all pattern thread rows:\n\n");
cprintf(out_file, "%s", "              " );
int search_xcounter;
for (search_xcounter = 0; search_xcounter <= num_xmarkers; search_xcounter++)
   cprintf( out_file, "%s ", EV_NS( EVt_get_float_string("", ( start_xval + increment_xblock *search_xcounter ), dispx_unit ) ) );
cprintf( out_file, "(Resolution = %s )\n", EV_NS( EVt_get_float_string("", fabs(resolution_x), dispx_unit ) ) );
cprintf( out_file, "%s", "                 |" );
for (search_xcounter = 0; search_xcounter < num_xmarkers; search_xcounter++)
        cprintf(out_file, "v---------");
cprintf( out_file, "v\n"); 

for (int search_ycounter = 0; search_ycounter <= num_ypoints; search_ycounter++) { 
   if( tr_sp->reset_flag != EVs_RUN_MODE )
      return ;
   cprintf( out_file, "    "); 
   cprintf( out_file,"%s", EV_NS( EVt_get_float_string("  |",( start_yval + resolution_y * search_ycounter ), dispy_unit ) ) ); 
   Setup_param.Setup( search_ycounter, search_status);
   if ( test_pins.Valid() )
        (*x_axis).ChangeFilter( 0, (char *)test_pins.GetName() );
   for ( search_xcounter = 0; search_xcounter <= num_xpoints; search_xcounter++ ) {
      Search_param.Setup( search_xcounter, search_status);
      if( tr_sp->reset_flag != EVs_RUN_MODE )
        return;
      boolean PassFlag = TRUE;
      for ( int pat_num = start_row; pat_num <= stop_row; pat_num++ ) {
         if( tr_sp->reset_flag != EVs_RUN_MODE )
            return ;
         thread->SetPatRow( pat_num );
         evc_TestPatternControl TP( active_thread );
         TP.SetSiteNumber ( site );
         TP.Execute();     
         if ( TP.GetLastResult() ) {
          point_char[pat_num][xypoint] = '*'; 
         }
         else {
            PassFlag = FALSE;
	    point_char[pat_num][xypoint] = ev_ProcessPatLoc(TP, site, PatLoc[pat_num], NumPatLoc[pat_num], test_pins );
           
         }
      }
      xypoint++;
      if ( PassFlag )
        cprintf( out_file, "*");
      else 
        cprintf( out_file, ".");
  
   } 
   cprintf( out_file, "\n");
}
for ( int pat_num = start_row; pat_num <= stop_row; pat_num++ ) 
 point_char[pat_num][xypoint] = '\0';
 
cprintf( out_file, "%s    ^ (Resolution = %s )\n","    ", EV_NS( EVt_get_float_string("", fabs(resolution_y), dispy_unit ) ) ); 
cprintf( out_file, "%s    `---- %-32s\n\n","    " , EV_NS((*y_axis).GetSendTo(0, 0))); 

print_pattern_shmoos( point_char, start_row, stop_row, x_axis, num_xpoints, num_xmarkers, increment_xblock, start_xval, resolution_x,
dispx_unit, y_axis, num_ypoints, start_yval,resolution_y, dispy_unit, test_pins, PatLoc, NumPatLoc, out_file, site  );    

Search_param.RestoreParameters(); 
Setup_param.RestoreParameters();
  
return;    
    
}


//##########################TIHyperShmoo_to_log_engine########################### 
//#                                                                            #
//# This function resolves all parameters and calls EVt_run_TIHyperShmoo_to_log #
//# to run shmoo plot for each pattern .                                       #
//#                                                                            #
//##############################################################################

boolean TIHyperShmoo_to_log_engine( EVO_Axis* x_axis, EVO_Axis* y_axis, EVO_Thread* thread, int active_thread, int start_row,
int stop_row, FILE* out_file, ev_SiteNumber site )
{
  if( tr_sp->reset_flag != EVs_RUN_MODE )
      return ( FALSE );
  
  EV_FifoSwitch switch_fifo( __FILE__, __LINE__ );
  
  const char* x_unit= x_axis ->GetVarianceUnit( 0 );         // parameter variance unit 
  const char* y_unit= y_axis ->GetVarianceUnit( 0 );         // parameter variance unit
  
  int num_xpoints = x_axis->GetNumOfDataPoints();
  int num_ypoints = y_axis->GetNumOfDataPoints();
  
  double start_xval      = x_axis->GetStartValue( 0 );            // start value
  double start_yval      = y_axis->GetStartValue( 0 );            // start value
  
  double stop_xval       = x_axis->GetStopValue( 0 );             // stop value
  double stop_yval       = y_axis->GetStopValue( 0 );             // stop value
  
  double resolution_x     = num_xpoints ? (stop_xval - start_xval )/num_xpoints : stop_xval - start_xval;
  double resolution_y     = num_ypoints ? ( stop_yval - start_yval )/num_ypoints : stop_yval - start_yval;
  
  int num_xmarkers = int( ( num_xpoints -1 )/10 ) + 1;
  double increment_xblock = ( num_xpoints ? ( stop_xval - start_xval )/num_xpoints : 0.0 ) * 10;
  
  cprintf( out_file, "\n******TIHyperShmoo_to_log with the following parameters:\n\n" );
    
  cprintf( out_file, "   X-axis Start value     :" "%-23s\n", EV_NS( EVt_get_float_string( "", start_xval, x_unit ) ) );    
  cprintf( out_file, "   X-axis Stop value      :" "%-23s\n", EV_NS( EVt_get_float_string( "", stop_xval, x_unit ) ) );
  cprintf( out_file, "   X-axis Resolution      :" "%-23s\n", EV_NS( EVt_get_float_string( "", fabs( resolution_x ), x_unit ) ) );
  
  cprintf( out_file, "   Y-axis Start value     :" "%-23s\n", EV_NS( EVt_get_float_string( "", start_yval, y_unit ) ) );    
  cprintf( out_file, "   Y-axis Stop value      :" "%-23s\n", EV_NS( EVt_get_float_string( "", stop_yval, y_unit ) ) );
  cprintf( out_file, "   Y-axis Resolution      :" "%-23s\n", EV_NS( EVt_get_float_string( "", fabs( resolution_y ), y_unit ) ) );
  
  
  cprintf( out_file, "   Test Object            :" "  %-23s\n", EV_NS( evc_RunTime::GetTestObjectName () ) );
  cprintf( out_file, "   Thread Name            :" "  %-23s\n", EV_NS( evc_RunTime::GetThreadName() ) );
  cprintf( out_file, "   Pattern index          :" "  %d\n", active_thread );
  cprintf( out_file, "   Test Site              :" "  %d\n\n", site );
  
  
  
  EV_Pgid test_pins = ev_RunTime.GetTMPins ();
  if( test_pins.Valid() )
      evc_RunTime::MaskUntestedPins( evc_Pgid(test_pins) ); 
      
  sprintf( EVt_msg, "TIHyperShmoo_to_log_%s_", EV_NS( EVt_MAJOR_ID ) );
  evc_Search   Search_param( EVt_msg, x_axis, MF_minor_id++ );
  
  sprintf( EVt_msg, "TIHyperShmoo_to_log_%s_", EV_NS( EVt_MAJOR_ID ) );
  evc_Search   Setup_param( EVt_msg, y_axis, MF_minor_id++ );
  int num_xypoints = ( num_ypoints + 1 ) * ( num_xpoints + 1);
  
  static char **point_char = NULL;
  point_char = new char* [stop_row + 1];
  int i;
  for ( i = 0; i < stop_row + 1; i++ ) {
    point_char[i] = new char[num_xypoints + 1]; 
    memset( point_char[i], 0 , num_xypoints + 1);
  }
  static ev_PatLocTable** PatLoc = NULL;
  PatLoc = new ev_PatLocTable* [stop_row + 1];
  for ( i=0; i < stop_row + 1; i++ )
    PatLoc[i] = new ev_PatLocTable[EVt_MAX_PAT_LOCS]; 
    
 EVt_run_TIHyperShmoo_to_log( point_char, thread, active_thread, start_row, stop_row, x_axis, num_xpoints, num_xmarkers, increment_xblock,
 start_xval, resolution_x, x_unit, y_axis, num_ypoints, start_yval, resolution_y, y_unit,
 Search_param, Setup_param, PatLoc, test_pins, out_file, site );
 
 
  
   
  
  if(point_char != NULL) {    
     for (  int ii = 0; ii < stop_row + 1; ii++ ){
        if ( point_char[ii]  != NULL )
        {
	  delete point_char[ii];
          point_char[ii] =NULL;
        }
     }
  }
  delete[] point_char;
  point_char = NULL;
  
  if(PatLoc != NULL) {    
     for ( int  ii = 0; ii < stop_row + 1; ii++ ){
        if ( PatLoc[ii]  != NULL )
        {
	  delete PatLoc[ii];
          PatLoc[ii] =NULL;
        }
     }
  }
  delete[] PatLoc;
  PatLoc = NULL;
  return( TRUE );
}

  
//#########################Execute#########################################
//#                                                                       #
//#  This is the actual main MicroFlowMethod function.                    #
//#                                                                       #
//#########################################################################

ev_multi_boolean TIHyperShmoo_to_log::Execute( void )
{
  //############## Run common initialization routine:
    
  if( !EVt_MF_initialization( (evm_BaseMFMethod*)this, TM_FUNCTIONAL, "TIHyperShmoo_to_log" ) )
    return( ( ev_multi_boolean)FALSE );
  
  //############# Check additional errors, if enabled:
    
  if( EVt_PARAM_CHECK_ON ) {
    if( EVt_NUMBER_OF_PATTERN_STOPS == 0 ) {
      EVm_error( "PatternSeq entry object is not specified.\n\tIt is required to perform this test.", __FILE__, __LINE__ );
      return( ( ev_multi_boolean)FALSE );
    }
    if( X_axis_setup == NULL ) {
      EVm_error( "No axis object specified for X_axis_setup argument.", __FILE__, __LINE__ );
      return( ( ev_multi_boolean)FALSE );
    }
    if( Y_axis_setup == NULL ) {
      EVm_error( "No axis object specified for Y_axis_setup argument.", __FILE__, __LINE__ );
      return( ( ev_multi_boolean)FALSE );
    }
  }
  
  
//#######  Setup the local parameters 

  EVO_Axis*       x_axis;
  EVO_Axis*       y_axis;
  EVO_PSeq*       pseq;
  EVO_Thread*     thread;
  int             active_thread ;                                 // active pattern index
  int             num_pat_rows = 1;                               // number of pattern rows in the active thread
  char*           pseq_name = NULL ;                              // pattern sequence name
  char            errmsg[256];                                    // error message buffer
  FILE*           out_file;                                       // output file handle for FreqSort_to_Log mode
  ev_multi_boolean result = (ev_multi_boolean) TRUE;
  
 //####### Get and check the axis information

  x_axis = ( EVO_Axis* )X_axis_setup;                             // enVision++ axis object
  y_axis = ( EVO_Axis* )Y_axis_setup;
            
 //#######  Get and Check the Pattern index . See if local Pattern index is used or Global.
    
  pseq_name = ( char* )evc_RunTime::GetPatternSequenceName();      // active pattern sequence name 
  pseq      = ( EVO_PSeq* ) TR_FindSymbol( pseq_name, EV_PAT_SEQ ); // enVision++ pattern sequence object 
    
  
  active_thread = pseq->GetActiveThreadIndex();                // pattern index from test / pattern sequence
  
        
 //#######  Get the number of rows in the active thread object 
   
    
  thread   = pseq->GetThread( active_thread );                     // enVision++ active thread object
  EVO_GenericExec & Gen_exec = thread->GetExec ();
  num_pat_rows = Gen_exec.GetNumPatRows ();                       // number of pattern rows
  
  //#######  Get and Check the Start / End pattern rows. See if only a subset of the thread is to be run.

  if( Start_patrow == TR_NO_INT )  
    Start_patrow = 0;                                           // default value for start pattern row 
  
  else if(( Start_patrow < 0 ) || ( Start_patrow > num_pat_rows - 1 )) {
        sprintf( errmsg,"Starting Pattern Row (%d) is out of Range\nMust be 0 or smaller than total number of rows(%d) .",Start_patrow, num_pat_rows );
        EVm_error( errmsg,__FILE__, __LINE__ );
        return( ( ev_multi_boolean)FALSE );
  }
            
  if( End_patrow == TR_NO_INT )         
    End_patrow = num_pat_rows - 1;                              // default value for stop pattern row
    
  else if(( End_patrow < Start_patrow ) || ( End_patrow > num_pat_rows - 1 )) {
        sprintf( errmsg,"Ending Pattern Row (%d )is out of Range. Must be smaller than total\nnumber of rows (%d )and greater then Starting Pattern Row (%d).", End_patrow, num_pat_rows, Start_patrow );
        EVm_error( errmsg, __FILE__, __LINE__ );
        return( ( ev_multi_boolean)FALSE );
  } 
  //###### Open output file
  
  if( Filename != NULL )
    out_file = EVt_open_out_file( Filename, __FILE__, __LINE__ ); // output file for log
  else
    out_file = NULL;
  
  
  //#######  Done setting up local variables       

  //----- Guarantee that pattern is not in continuous mode:
  
  if( EVt_pattern_in_continuous_mode() ) {
    EVm_error( "Cannot search with pattern in continuous mode.", __FILE__, __LINE__ );
    return( ( ev_multi_boolean)FALSE );
  }
  
  ev_SiteInfo      present_sites = EVs_ACTIVE_SITES;
  ev_SiteIterator  EVs_ActiveIter( &EVs_ACTIVE_SITES );
  
  for ( ev_SiteNumber EVs_Search_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); EVs_Search_site = EVs_ActiveIter.Next() ) {  
   
  set_active_sites( EVs_Search_site, __FILE__, __LINE__, "TIHyperShmoo_to_log" );           
  
  result = TIHyperShmoo_to_log_engine( x_axis, y_axis, thread, active_thread, Start_patrow, End_patrow, out_file, EVs_Search_site ); 
  
  }
  set_active_sites( present_sites, __FILE__, __LINE__, "TIHyperShmoo_to_log" );
  
  if ( out_file != ( FILE* )NULL ) {
    cprintf( out_file,"\n -----> Data output to file and closed.\n" );
    fclose( out_file );
  }
  else
    cprintf( out_file,"\n -----> No File to open.\n" );   
   
    
  return( result ); 
} // TIHyperShmoo_to_log::Execute */

//------------------------------------------------------------------------------
void TIHyperShmoo_to_log::StartUp( void )
{
} // TIHyperShmoo_to_log::StartUp */

//------------------------------------------------------------------------------
boolean TIHyperShmoo_to_log::ParamCheck( void )
{
   if( EVt_invalid_axis_object( ( EVO_Axis* )X_axis_setup, -1, __FILE__, __LINE__) ) 
    return( FALSE );
   if( EVt_invalid_axis_object( ( EVO_Axis* )Y_axis_setup, -1, __FILE__, __LINE__) ) 
    return( FALSE );
    
   return(( boolean )TRUE );  
} // TIHyperShmoo_to_log::ParamCheck */

//------------------------------------------------------------------------------
void TIHyperShmoo_to_log::Reset( void )
{
} // TIHyperShmoo_to_log::Reset */

//------------------------------------------------------------------------------
const char* TIHyperShmoo_to_log::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TIHyperShmoo_to_log::CompileDate */

