

//******************************************************************************
//  
//  Module : TISearchParameter.cxx
//  Purpose: Source file for TISearchParameter
//  
//******************************************************************************



// IMPORT LIBRARIES ************************************************************

#include "TISearchParameter.hxx"
#include "TISearchParameter.mid"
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
#define BUFSIZE 512

typedef struct{
    double search_val;
    int fail_offset;
    int fail_pid;
    boolean PatTransition;
    boolean FirstFail;
    boolean Initial_status ;
    boolean Point_status;
    boolean allpass;
    boolean allfail;
    char* FailPinBuff;
    EV_String PatName;
       
}ev_PatDataTable;



//##################################cprintf##################################
//#                                                                         #
//#  This function outputs the results to dataviewer and also logs to file  #
//#  if it exists.                                                          #
//#                                                                         #
//###########################################################################


static void cprintf( FILE* out_file, char* format, ... )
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


static FILE* EVt_open_out_file( const char* Filename, char* file, const int line )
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
    int ii = 0;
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
//############################EVt_search_parameter_default###################
//#                                                                         #
//#  This function performs search along the axis from transition point     #
//#  obtained from TISearchParameterEngine. Displays to output the search   #
//#  value of active thread                                                 #
//#                                                                         #
//###########################################################################


boolean EVt_search_parameter_default( EVO_Thread* thread, int active_thread, tr_float_t Multiplier, FILE* out_file, int serial_start_point, double start_val, double resolution, int num_points, EV_String var_unit, evc_Search& Search_param, boolean Fail_log, EV_multi_Float &Search_Value, ev_SiteNumber site )
{ 
  ev_PatDataTable* PatData = NULL;
  PatData = new ev_PatDataTable;

  double pass_val = 0.0;
  char disp_unit1[10];
  disp_unit1[0] = '\0';
  char tempbuff[16384];
  tempbuff[0] = '\0';
 
  double result;
  char ExprToSendBlockName[BUFSIZE] = "";
  char ExprToReceiveBlockName[BUFSIZE] = "";
 
  char testcolname[256] = ""; 
  int column = ev_RunTime.GetTMColumn();
  strncpy( testcolname,EV_NS( evc_RunTime::GetTestColTitle( column ) ),27);//V_testcolname should be < 30
  testcolname[27] = '\0';

  int pat_num = 0;

  PatData->search_val = 0.0;
  PatData->fail_offset = 0;
  PatData->fail_pid = 0;
  PatData->allpass = FALSE;
  PatData->allfail = FALSE;
  PatData->PatName = EV_NS( evc_RunTime::GetThreadName() );
  PatData->PatTransition = FALSE;
  PatData->FirstFail = FALSE;
  PatData->Initial_status = TRUE;
  PatData->Point_status = TRUE;
  PatData->FailPinBuff = NULL;
  
  strcpy( disp_unit1, var_unit.getSafeString() );
  Search_Value.SetUnit(disp_unit1);
  EV_Pgid test_pins = ev_RunTime.GetTMPins ();
     
  for( int serial_count = serial_start_point; serial_count <= num_points; serial_count++ ) { // search loop 
    if( tr_sp->reset_flag != EVs_RUN_MODE ) 
      break;
    if( PatData->PatTransition == TRUE ) //No need to execute this thread any more 
      break;

    evS_search_errors  search_status = EVS_NO_ERRORS;
    Search_param.Setup( serial_count, search_status );
    if( search_status == EVS_NO_ERRORS ) {
	if( tr_sp->reset_flag != EVs_RUN_MODE )
	  break;
	evc_TestPatternControl TP( active_thread );
	TP.SetSiteNumber ( site );
	TP.Execute();

	if( serial_count == serial_start_point ) {
	  PatData->Initial_status = TP.GetLastResult(); 
	  PatData->Point_status = PatData[pat_num].Initial_status;
	}
	else
	  PatData->Point_status = TP.GetLastResult();
	
	if ( ( PatData->Point_status == FALSE ) && ( PatData->FirstFail == FALSE ) ) { //First fail point for the current thread
	  int CPMPid = EVe_BaseEtic::PatternPid( CONTROL_PATTERN, site );
	  int DPMPid = EVe_BaseEtic::PatternPid( DATA_PATTERN, site );
	  PatData->fail_offset = EVt_getfailinfo( thread, PatData->fail_pid, CPMPid, DPMPid, site );
          TP.StuffFailingPins ( test_pins, tempbuff, 16384 );
          int buflen = strlen( tempbuff );
          PatData->FailPinBuff = new char[buflen+1];
          strcpy( PatData->FailPinBuff, tempbuff );
	  PatData->FirstFail = TRUE;
        }
	if( PatData->Point_status != PatData->Initial_status ) { //thread pass/fail transition 
	  PatData->PatTransition = TRUE;
	  if( PatData->Initial_status ){ // Initial status was pass
	    PatData->search_val =  start_val + ( serial_count - 1 ) * resolution; //Search Value for "PPPF..." 
          }
          else {  
            PatData->search_val = start_val + ( serial_count ) * resolution; //Search Value for "FFFP" 
          }
	}
	else { //No pass/fail transition
	  if( serial_count == num_points ) { //Last point of search loop
	    if( ( PatData->Initial_status ) && ( PatData->PatTransition == FALSE ) && ( PatData->FirstFail == FALSE ) ){ //thread passed over whole range  
              PatData->allpass = TRUE;
            }
	    if( ( !(PatData->Initial_status) ) && ( PatData->PatTransition == FALSE ) ) { // thread failed over whole range
             PatData->allfail = TRUE;
            }
          } 
	}            	
    }// End of Search error loop
  } //End of Serial count loop
  
  int serial_no = 0; // It will be always one thread 

  cprintf( out_file,"%-6d", serial_no );
  if( PatData->allpass ){
    Search_Value[site] = 0.0;
    if( strcmp(var_unit.getSafeString(),"V") == 0 ){
      cprintf( out_file,"%-15s", "   PASS  " );
      sprintf(ExprToSendBlockName,"TWPDLDataLogRealVariable('V_%s','V',%f, TWDataType:TWMinimumData)",testcolname,0.0);
      if ( InstantExpr((const char*)ExprToSendBlockName,EXPR_ANY,result,ExprToReceiveBlockName,BUFSIZE)){}
      else{
      }
    }
    else if( strcmp(var_unit.getSafeString(),"s") == 0 ) {
      if( Multiplier == TR_NO_FLOAT ){
        cprintf( out_file,"%-15s", "   PASS  " );
        sprintf(ExprToSendBlockName,"TWPDLDataLogRealVariable('P_%s','nS',%f, TWDataType:TWMinimumData)",testcolname,0.0);
        if ( InstantExpr((const char*)ExprToSendBlockName,EXPR_ANY,result,ExprToReceiveBlockName,BUFSIZE)){}
        else{
        }
      }
      else if( Multiplier != TR_NO_FLOAT ){
        cprintf( out_file,"%-15s", "   PASS  " );
        cprintf( out_file,"%-15s", "   PASS  " );
        sprintf(ExprToSendBlockName,"TWPDLDataLogRealVariable('P_%s','nS',%f, TWDataType:TWMinimumData)",testcolname,0.0);
        if ( InstantExpr((const char*)ExprToSendBlockName,EXPR_ANY,result,ExprToReceiveBlockName,BUFSIZE)){}
        else{
        }
        sprintf(ExprToSendBlockName,"TWPDLDataLogRealVariable('F_%s','MHz',%f, TWDataType:TWMinimumData)",testcolname,0.0);
        if ( InstantExpr((const char*)ExprToSendBlockName,EXPR_ANY,result,ExprToReceiveBlockName,BUFSIZE)){}
        else{
        }
      }
    }
  }
  else if ( PatData->allfail ){
    Search_Value[site] = 0.0;
    if( strcmp(var_unit.getSafeString(),"V") == 0 ){
      cprintf( out_file,"%-15s", "   FAIL  " );
      sprintf(ExprToSendBlockName,"TWPDLDataLogRealVariable('V_%s','V',%f, TWDataType:TWMinimumData)",testcolname,0.0);
      if ( InstantExpr((const char*)ExprToSendBlockName,EXPR_ANY,result,ExprToReceiveBlockName,BUFSIZE)){}
      else{
      }
    }
    else if ( strcmp(var_unit.getSafeString(),"s") == 0 ) {
      if( Multiplier == TR_NO_FLOAT ){
        cprintf( out_file,"%-15s", "   FAIL  " );
        sprintf(ExprToSendBlockName,"TWPDLDataLogRealVariable('P_%s','nS',%f, TWDataType:TWMinimumData)",testcolname,0.0);
        if ( InstantExpr((const char*)ExprToSendBlockName,EXPR_ANY,result,ExprToReceiveBlockName,BUFSIZE)){}
        else{
        }
      }
      else if( Multiplier != TR_NO_FLOAT ){
        cprintf( out_file,"%-15s", "   FAIL  " );
        cprintf( out_file,"%-15s", "   FAIL  " );
        sprintf(ExprToSendBlockName,"TWPDLDataLogRealVariable('P_%s','nS',%f, TWDataType:TWMinimumData)",testcolname,0.0);
        if ( InstantExpr((const char*)ExprToSendBlockName,EXPR_ANY,result,ExprToReceiveBlockName,BUFSIZE)){}
        else{
        }
        sprintf(ExprToSendBlockName,"TWPDLDataLogRealVariable('F_%s','MHz',%f, TWDataType:TWMinimumData)",testcolname,0.0);
        if ( InstantExpr((const char*)ExprToSendBlockName,EXPR_ANY,result,ExprToReceiveBlockName,BUFSIZE)){}
        else{
        }

      }
    }
  }
  else{
    Search_Value[site] = PatData->search_val;
    if( strcmp(var_unit.getSafeString(),"V") == 0 ){
      cprintf( out_file,"%-15s", EV_NS( EVt_return_float_string( "", PatData->search_val, disp_unit1 ) ) );
      sprintf(ExprToSendBlockName,"TWPDLDataLogRealVariable('V_%s','V',%f, TWDataType:TWMinimumData)",testcolname,PatData->search_val);
      if ( InstantExpr((const char*)ExprToSendBlockName,EXPR_ANY,result,ExprToReceiveBlockName,BUFSIZE)){}
      else{
      }
    }
    else if( strcmp(var_unit.getSafeString(),"s") == 0 ) {
      if( Multiplier == TR_NO_FLOAT ){
    	cprintf( out_file,"%-15s", EV_NS( EVt_return_float_string( "", PatData->search_val, disp_unit1 ) ) );
    	sprintf(ExprToSendBlockName,"TWPDLDataLogRealVariable('P_%s','nS',%f, TWDataType:TWMinimumData)",testcolname,(PatData->search_val)*1e9);
    	if ( InstantExpr((const char*)ExprToSendBlockName,EXPR_ANY,result,ExprToReceiveBlockName,BUFSIZE)){}
    	else{
    	}
       }
       else if( Multiplier != TR_NO_FLOAT ){
    	 cprintf( out_file,"%-15s", EV_NS( EVt_return_float_string( "", PatData->search_val, disp_unit1 ) ) );
    	 cprintf( out_file,"%-15s", EV_NS( EVt_return_float_string( "", (1/PatData->search_val)*Multiplier, "Hz" ) ) );
    	 sprintf(ExprToSendBlockName,"TWPDLDataLogRealVariable('P_%s','nS',%f, TWDataType:TWMinimumData)",testcolname, (PatData->search_val)*1e9);

    	 if ( InstantExpr((const char*)ExprToSendBlockName,EXPR_ANY,result,ExprToReceiveBlockName,BUFSIZE)){}
    	 else{
    	 }
    	 sprintf(ExprToSendBlockName,"TWPDLDataLogRealVariable('F_%s','MHz',%f, TWDataType:TWMinimumData)",testcolname, (1/PatData->search_val)*Multiplier*1e-6);
    	 if ( InstantExpr((const char*)ExprToSendBlockName,EXPR_ANY,result,ExprToReceiveBlockName,BUFSIZE)){}
    	 else{
    	 }

       }
    }
  }

  cprintf( out_file,"%-7d", active_thread ); 
  cprintf ( out_file, "%-s\n", EV_NS( PatData->PatName.getSafeString() ) );
  if( Fail_log && !PatData[pat_num].allpass) {
    cprintf( out_file,"First Fail:%-s\n",EV_NS ( evc_RunTime::IDPatternVector( PatData->fail_pid, PatData->fail_offset ) )  );
    displaypins( PatData->FailPinBuff, out_file );
  }


  Search_param.RestoreParameters (); 
  if( PatData != NULL ) {    
    if( ( PatData->FailPinBuff ) != NULL  ){
        delete PatData->FailPinBuff ;
        PatData->FailPinBuff = NULL;
    }
  }
  delete PatData;
  PatData = NULL;
  if( tr_sp->reset_flag != EVs_RUN_MODE )
    return( FALSE );
  else
    return( TRUE );                               

}//End of EVt_search_parameter_default


//############################EVt_search_parameter_serial####################
//#                                                                         #
//#  This function performs search along the axis from transition point     #
//#  obtained from TISearchParameterEngine . Executes the patterns serially #
//#  at each point. Displays to output the search value for each pattern    #
//###########################################################################


boolean EVt_search_parameter_serial( EVO_Thread* thread, int active_thread, int start_row, int stop_row, tr_float_t Multiplier, FILE* out_file, int serial_start_point, double start_val, double resolution, int num_points, EV_String var_unit, evc_Search& Search_param, boolean Fail_log, ev_SiteNumber site )
{ 
  ev_PatDataTable* PatData = NULL;
  PatData = new ev_PatDataTable[stop_row + 1];

  int nfails = 0;  // keep track of number of fail freuencies
  int lognum = 0; //  keep track of number of patterns logged
  double pass_val = 0.0;
  char logmsg[100] = "";
  char disp_unit1[10];
  disp_unit1[0] = '\0';
  char tempbuff[16384];
  tempbuff[0] = '\0';
 
  double result;
  char ExprToSendBlockName[BUFSIZE] = "";
  char ExprToReceiveBlockName[BUFSIZE] = "";
 
  char testcolname[256] = ""; 
  int column = ev_RunTime.GetTMColumn();
  strncpy( testcolname,EV_NS( evc_RunTime::GetTestColTitle( column ) ),25);//V_testcolname_blockno should be < 30
  testcolname[25] = '\0';

  int pat_num = 0;
  for(pat_num = 0; pat_num <= stop_row ; pat_num++) {
    PatData[pat_num].search_val = 0.0;
    PatData[pat_num].fail_offset = 0;
    PatData[pat_num].fail_pid = 0;
    PatData[pat_num].allpass = FALSE;
    PatData[pat_num].allfail = FALSE;
    EVt_getpatname( pat_num, site , PatData[pat_num].PatName);
    PatData[pat_num].PatTransition = FALSE;
    PatData[pat_num].FirstFail = FALSE;
    PatData[pat_num].Initial_status = TRUE;
    PatData[pat_num].Point_status = TRUE;
    PatData[pat_num].FailPinBuff = NULL;
  }
  
  strcpy( disp_unit1, var_unit.getSafeString() );

  EV_Pgid test_pins = ev_RunTime.GetTMPins ();
     
  for( int serial_count = serial_start_point; serial_count <= num_points; serial_count++ ) { // search loop 
    if( tr_sp->reset_flag != EVs_RUN_MODE ) 
      break;
    if( lognum > stop_row)
      break;

    evS_search_errors  search_status = EVS_NO_ERRORS;
    Search_param.Setup( serial_count, search_status );
    if( search_status == EVS_NO_ERRORS ) {
      for( pat_num = start_row; pat_num <= stop_row; pat_num++ ) { //Pattern loop
	if( tr_sp->reset_flag != EVs_RUN_MODE )
	  break;
        if( PatData[pat_num].PatTransition == TRUE ) //No need to execute this pattern as its already logged
	  continue;
        thread->SetPatRow( pat_num );
	evc_TestPatternControl TP( active_thread );
	TP.SetSiteNumber ( site );
	TP.Execute();

	if( serial_count == serial_start_point ) {
	  PatData[pat_num].Initial_status = TP.GetLastResult(); 
	  PatData[pat_num].Point_status = PatData[pat_num].Initial_status;
	}
	else
	  PatData[pat_num].Point_status = TP.GetLastResult();
	
	if ( ( PatData[pat_num].Point_status == FALSE ) && ( PatData[pat_num].FirstFail == FALSE ) ) { //First fail point for the current pattern
	  int CPMPid = EVe_BaseEtic::PatternPid( CONTROL_PATTERN, site );
	  int DPMPid = EVe_BaseEtic::PatternPid( DATA_PATTERN, site );
	  PatData[pat_num].fail_offset = EVt_getfailinfo( thread, PatData[pat_num].fail_pid, CPMPid, DPMPid, site );
          TP.StuffFailingPins ( test_pins, tempbuff, 16384 );
          int buflen = strlen( tempbuff );
          PatData[pat_num].FailPinBuff = new char[buflen+1];
          strcpy( PatData[pat_num].FailPinBuff, tempbuff );
	  PatData[pat_num].FirstFail = TRUE;
        }
	if( PatData[pat_num].Point_status != PatData[pat_num].Initial_status ) { //Pattern pass/fail transition 
	  PatData[pat_num].PatTransition = TRUE;
	  if( PatData[pat_num].Initial_status ){ // Initial status was pass
	    PatData[pat_num].search_val =  start_val + ( serial_count - 1 ) * resolution; //Min pass period for "PPPF..." with resolution < 0
            lognum++;
          }
          else {  
            PatData[pat_num].search_val = start_val + ( serial_count ) * resolution; //Min Pass per for "FP" will be current point with resolution > 0
            lognum++;
          }
	}
	else { //No pass/fail transition
	  if( serial_count == num_points ) { //Last point of search loop
	    if( ( PatData[pat_num].Initial_status ) && ( PatData[pat_num].PatTransition == FALSE ) && ( PatData[pat_num].FirstFail == FALSE ) ){ //Pattern passed over whole range  
              PatData[pat_num].allpass = TRUE;
              lognum++;
            }
	    if( ( !PatData[pat_num].Initial_status ) && ( PatData[pat_num].PatTransition == FALSE ) ) { // Pattern failed over whole range
             PatData[pat_num].allfail = TRUE;
             lognum++;
            }
          } 
	}            	
      }//End of Pattern loop
    }// End of Search error loop
  } //End of Serial count loop
  
  for( pat_num = start_row; pat_num <= stop_row; pat_num++ ) { //Display results to output
     if( tr_sp->reset_flag != EVs_RUN_MODE )
       break;
     cprintf( out_file,"%-6d", pat_num );
     if( PatData[pat_num].allpass ){
       if( strcmp(var_unit.getSafeString(),"V") == 0 ){
         cprintf( out_file,"%-15s", "   PASS  " );
         sprintf(ExprToSendBlockName,"TWPDLDataLogRealVariable('V_%s_%d','V',%f, TWDataType:TWMinimumData)",testcolname,pat_num,0.0);
         if ( InstantExpr((const char*)ExprToSendBlockName,EXPR_ANY,result,ExprToReceiveBlockName,BUFSIZE)){}
         else{
         }
       }
       else if( strcmp(var_unit.getSafeString(),"s") == 0 ) {
         if( Multiplier == TR_NO_FLOAT ){
           cprintf( out_file,"%-15s", "   PASS  " );
           sprintf(ExprToSendBlockName,"TWPDLDataLogRealVariable('P_%s_%d','nS',%f, TWDataType:TWMinimumData)",testcolname,pat_num,0.0);
           if ( InstantExpr((const char*)ExprToSendBlockName,EXPR_ANY,result,ExprToReceiveBlockName,BUFSIZE)){}
           else{
           }
         }
         else if( Multiplier != TR_NO_FLOAT ){
           cprintf( out_file,"%-15s", "   PASS  " );
           cprintf( out_file,"%-15s", "   PASS  " );
           sprintf(ExprToSendBlockName,"TWPDLDataLogRealVariable('P_%s_%d','nS',%f, TWDataType:TWMinimumData)",testcolname,pat_num,0.0);
           if ( InstantExpr((const char*)ExprToSendBlockName,EXPR_ANY,result,ExprToReceiveBlockName,BUFSIZE)){}
           else{
           }
           sprintf(ExprToSendBlockName,"TWPDLDataLogRealVariable('F_%s_%d','MHz',%f, TWDataType:TWMinimumData)",testcolname,pat_num,0.0);
           if ( InstantExpr((const char*)ExprToSendBlockName,EXPR_ANY,result,ExprToReceiveBlockName,BUFSIZE)){}
           else{
           }

         }
       }

     }
     else if ( PatData[pat_num].allfail ){
       if( strcmp(var_unit.getSafeString(),"V") == 0 ){
         cprintf( out_file,"%-15s", "   FAIL  " );
         sprintf(ExprToSendBlockName,"TWPDLDataLogRealVariable('V_%s_%d','V',%f, TWDataType:TWMinimumData)",testcolname,pat_num,0.0);
         if ( InstantExpr((const char*)ExprToSendBlockName,EXPR_ANY,result,ExprToReceiveBlockName,BUFSIZE)){}
         else{
         }
        }
        else if( strcmp(var_unit.getSafeString(),"s") == 0 ) {
         if( Multiplier == TR_NO_FLOAT ){
           cprintf( out_file,"%-15s", "   FAIL  " );
           sprintf(ExprToSendBlockName,"TWPDLDataLogRealVariable('P_%s_%d','nS',%f, TWDataType:TWMinimumData)",testcolname,pat_num,0.0);
           if ( InstantExpr((const char*)ExprToSendBlockName,EXPR_ANY,result,ExprToReceiveBlockName,BUFSIZE)){}
           else{
           }
         }
         else if( Multiplier != TR_NO_FLOAT ){
           cprintf( out_file,"%-15s", "   FAIL  " );
           cprintf( out_file,"%-15s", "   FAIL  " );
           sprintf(ExprToSendBlockName,"TWPDLDataLogRealVariable('P_%s_%d','nS',%f, TWDataType:TWMinimumData)",testcolname,pat_num,0.0);
           if ( InstantExpr((const char*)ExprToSendBlockName,EXPR_ANY,result,ExprToReceiveBlockName,BUFSIZE)){}
           else{
           }
           sprintf(ExprToSendBlockName,"TWPDLDataLogRealVariable('F_%s_%d','MHz',%f, TWDataType:TWMinimumData)",testcolname,pat_num,0.0);
           if ( InstantExpr((const char*)ExprToSendBlockName,EXPR_ANY,result,ExprToReceiveBlockName,BUFSIZE)){}
           else{
           }

         }
        }
     }
     else{
       if( strcmp(var_unit.getSafeString(),"V") == 0 ){
         cprintf( out_file,"%-15s", EV_NS( EVt_return_float_string( "", PatData[pat_num].search_val, disp_unit1 ) ) );
         sprintf(ExprToSendBlockName,"TWPDLDataLogRealVariable('V_%s_%d','V',%f, TWDataType:TWMinimumData)",testcolname,pat_num,PatData[pat_num].search_val);
         if ( InstantExpr((const char*)ExprToSendBlockName,EXPR_ANY,result,ExprToReceiveBlockName,BUFSIZE)){}
         else{
         }
       }
       else if( strcmp(var_unit.getSafeString(),"s") == 0 ) {
         if( Multiplier == TR_NO_FLOAT ){
           cprintf( out_file,"%-15s", EV_NS( EVt_return_float_string( "", PatData[pat_num].search_val, disp_unit1 ) ) );
           sprintf(ExprToSendBlockName,"TWPDLDataLogRealVariable('P_%s_%d','nS',%f, TWDataType:TWMinimumData)",testcolname,pat_num,(PatData[pat_num].search_val)*1e9);
           if ( InstantExpr((const char*)ExprToSendBlockName,EXPR_ANY,result,ExprToReceiveBlockName,BUFSIZE)){}
           else{
           }
          }
          else if( Multiplier != TR_NO_FLOAT ){
            cprintf( out_file,"%-15s", EV_NS( EVt_return_float_string( "", PatData[pat_num].search_val, disp_unit1 ) ) );
            cprintf( out_file,"%-15s", EV_NS( EVt_return_float_string( "", (1/PatData[pat_num].search_val)*Multiplier, "Hz" ) ) );
            sprintf(ExprToSendBlockName,"TWPDLDataLogRealVariable('P_%s_%d','nS',%f, TWDataType:TWMinimumData)",testcolname,pat_num,(PatData[pat_num].search_val)*1e9);
            if ( InstantExpr((const char*)ExprToSendBlockName,EXPR_ANY,result,ExprToReceiveBlockName,BUFSIZE)){}
            else{
            }
            sprintf(ExprToSendBlockName,"TWPDLDataLogRealVariable('F_%s_%d','MHz',%f,TWDataType:TWMinimumData)",testcolname,pat_num,(1/PatData[pat_num].search_val)*Multiplier*1e-6);
            if ( InstantExpr((const char*)ExprToSendBlockName,EXPR_ANY,result,ExprToReceiveBlockName,BUFSIZE)){}
            else{
            }

          }
       }

     }
     cprintf( out_file,"%-6d", pat_num ); 
     cprintf ( out_file, "%-s\n", EV_NS( PatData[pat_num].PatName.getSafeString() ) );
     if( Fail_log && !PatData[pat_num].allpass) {
       cprintf( out_file,"First Fail:%-s\n",EV_NS ( evc_RunTime::IDPatternVector( PatData[pat_num].fail_pid, PatData[pat_num].fail_offset ) )  );
       displaypins( PatData[pat_num].FailPinBuff, out_file );
     }
  }

  Search_param.RestoreParameters (); 
  thread -> SetPatRow( -1 );
  if( PatData != NULL ) {    
     for(  int ii = 0; ii < stop_row + 1; ii++ ){
        if( ( PatData[ii].FailPinBuff ) != NULL  ){
            delete[] PatData[ii].FailPinBuff ;// Delete PinBuff of each structure
            PatData[ii].FailPinBuff = NULL;
        }
    }
  }
  delete[] PatData;
  PatData = NULL;
  if( tr_sp->reset_flag != EVs_RUN_MODE )
    return( FALSE );
  else
    return( TRUE );                               

}//End of EVt_search_parameter_serial





//############################TISearchParameterEngine########################
//#                                                                         #
//#  This function performs search along frequency/period axis in coarse    #
//#  and fine steps until exact transition point is obtained.Calls function #
//#  EVt_run_freqsort to execute patterns serially from transition point.   #
//#  Displays output if there is no fail point along search axis.           #
//#                                                                         #
//###########################################################################

  
boolean TISearchParameterEngine( EVO_Axis* meas_axis, EVO_Thread* thread, int active_thread, int start_row, int stop_row, tr_float_t Multiplier, tr_float_t Voltage, tr_float_t Temperature, boolean Coarse_search, boolean Fail_log, boolean Serial_Pattern_Execution, EV_multi_Float& Search_Value, FILE* out_file, ev_SiteNumber site )
{
  boolean  ret_status = FALSE;
  if ( tr_sp->reset_flag != EVs_RUN_MODE )
    return ( FALSE );
  
  EV_FifoSwitch switch_fifo( __FILE__, __LINE__ );

  char testbuffer[256] = ""; 
  int col = ev_RunTime.GetTMColumn();
  sprintf( testbuffer, "%s/%s", EV_NS( evc_RunTime::GetTestObjectName () ),EV_NS( evc_RunTime::GetTestColTitle( col ) ) ); 

  char threadbuffer[256] = "";
  sprintf( threadbuffer, "%s/%s", EV_NS( evc_RunTime::GetPatternSequenceName() ), EV_NS( evc_RunTime::GetThreadName() )  );
 
  char* testname = NULL;
  char* levelsname = NULL; 
  
  testname =  EV_NS( evc_RunTime::GetTestObjectName () );
  EVO_OldTest* testobj = ( EVO_OldTest* ) TR_FindSymbol( testname, EV_TEST );
  if( testobj != NULL ) {
    BaseSymbol* argobj = testobj -> GetArrayArgObjPtr( 3, col ); // levels is in 4th row i.e 3rd index
    if ( argobj != NULL && argobj -> GetType() == EV_LEVELS ) 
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
  int num_points = meas_axis -> GetNumOfDataPoints();
  
  
  double start_val      = meas_axis -> GetStartValue(0);            // start value
  double stop_val       = meas_axis -> GetStopValue(0);             // stop value
  double pass_val       = 0.0;
  double resolution     = num_points ? ( stop_val - start_val )/num_points : ( stop_val - start_val );
  
    
        
//  cprintf( out_file, "\n******TISearchParameter with the following parameters:\n\n" );
//    
//  cprintf( out_file, " Start value            :" "%-23s\n", EV_NS( EVt_get_float_string("", start_val, var_unit) ) );    
//  cprintf( out_file, " Stop value             :" "%-23s\n", EV_NS( EVt_get_float_string("", stop_val, var_unit) ) );
//  cprintf( out_file, " Resolution             :" "%-23s\n", EV_NS( EVt_get_float_string("", fabs(resolution), var_unit) ) );
//  cprintf( out_file, " Axis Specs             :" "  %-s\n", EV_NS( specbuffer ) );
//  cprintf( out_file, " Test/Column            :" "  %-s\n",  EV_NS( testbuffer ) );
//  cprintf( out_file, " PatternSequence/Thread :" "  %-s\n",  EV_NS( threadbuffer ) );
//  cprintf( out_file, " Levels                 :" "  %-s\n",  EV_NS( levelsname ) );
	
//  if( Voltage != TR_NO_FLOAT)
//    cprintf( out_file, " Voltage                :" "%-23s\n", EV_NS( EVt_get_float_string( "", Voltage, "V" ) ) );
//  else
//    cprintf( out_file, " Voltage                :\n");
//	
//  if( Temperature != TR_NO_FLOAT)
//    cprintf( out_file, " Temperature            :" "%-23s\n", EV_NS( EVt_get_float_string("", Temperature, "C") ) );		
//  else
//    cprintf( out_file, " Temperature            :\n");
//	
//  cprintf( out_file, " Test Site              :" "   %d\n\n", site);
//  
//  char  start_date_stamp[25] = "";
//  time_t start_time = time((time_t *)0);
//  struct tm *sts = localtime(&start_time);
//  strftime(start_date_stamp, sizeof(start_date_stamp), "%a %b %d %T %Y", sts);  
//  cprintf( out_file, "Start Time:%s\n\n",start_date_stamp );
  
  if( Coarse_search == TR_NO_INT )
    Coarse_search = FALSE;     //By default it's false 
  
  if( Fail_log == TR_NO_INT )
    Fail_log = FALSE;     //By default it's false
 
  if( Serial_Pattern_Execution == TR_NO_INT )
    Serial_Pattern_Execution = FALSE;     //By default it's false
    
  sprintf( EVt_msg, "TISearchParameter_%s_%s_%d_", EV_NS(evc_RunTime::GetMicroFlowName()), EV_NS(EV_CURTP->GetMajorId()), evc_RunTime::GetActiveMicroFlowRow() + 1 );
  evc_Search   Search_param( EVt_msg, meas_axis, MF_minor_id );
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
  if( test_pins.Valid() ) 
      evc_RunTime::MaskUntestedPins( *((evc_Pgid *)&test_pins) ); 
     
           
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
	  fine_start_point = search_count - ( 1.5*coarse_step );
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
      return ( FALSE );
    }

  }  //End of search loop
//   if( Serial_Pattern_Execution == TRUE ) {
//
//     if( strcmp(var_unit.getSafeString(),"V") == 0 ){
//       cprintf( out_file,"%-6s""%-15s""%-6s""%-s\n","S.No", "Pass Value" , "Block","Pattern Name" );
//       cprintf( out_file,"%-6s""%-15s""%-6s""%-s\n","----", "-----------", "-----","------------" );
//     }
//     else if( strcmp(var_unit.getSafeString(),"s") == 0 ) {
//       if( Multiplier != TR_NO_FLOAT ){
//         cprintf( out_file,"%-6s""%-15s""%-15s""%-6s""%-s\n","S.No", "Pass Value" ,  "Frequency", "Block","Pattern Name" );
//         cprintf( out_file,"%-6s""%-15s""%-15s""%-6s""%-s\n","----", "-----------",  "---------", "-----","------------" );
//       }
//       else if( Multiplier == TR_NO_FLOAT ){
//         cprintf( out_file,"%-6s""%-15s""%-6s""%-s\n","S.No", "Pass Value" , "Block","Pattern Name" );
//         cprintf( out_file,"%-6s""%-15s""%-6s""%-s\n","----", "-----------", "-----","------------" );
//       }
//     }
//
//   }
//   else {
//     if( strcmp(var_unit.getSafeString(),"V") == 0 ){
//       cprintf( out_file,"%-6s""%-15s""%-7s""%-s\n","S.No", "Pass Value" , "Thread","Thread Name" );
//       cprintf( out_file,"%-6s""%-15s""%-7s""%-s\n","----", "-----------", "------","-----------" );
//     }
//     else if( strcmp(var_unit.getSafeString(),"s") == 0 ) {
//       if( Multiplier != TR_NO_FLOAT ){
//         cprintf( out_file,"%-6s""%-15s""%-15s""%-7s""%-s\n","S.No", "Pass Value" ,  "Frequency", "Thread","Thread Name" );
//         cprintf( out_file,"%-6s""%-15s""%-15s""%-7s""%-s\n","----", "-----------",  "---------", "------","-----------" );
//       }
//       else if( Multiplier == TR_NO_FLOAT ){
//         cprintf( out_file,"%-6s""%-15s""%-7s""%-s\n","S.No", "Pass Value" , "Thread","Thread Name" );
//         cprintf( out_file,"%-6s""%-15s""%-7s""%-s\n","----", "-----------", "------","-----------" );
//         }
//       }

//  }
  
  double result;
  char ExprToSendBlockName[BUFSIZE] = "";
  char ExprToReceiveBlockName[BUFSIZE] = "";

  char testcolbuff[256] = ""; 
  sprintf( testcolbuff, "%s", EV_NS( evc_RunTime::GetTestColTitle( col ) ) ); 
  
   
  if( Coarse_search == TRUE && TransitionFound == FALSE && Initial_status ) {
    for ( int pat_num = start_row; pat_num <= stop_row; pat_num++ ) {
      if( tr_sp->reset_flag != EVs_RUN_MODE ) 
          break;
      cprintf( out_file,"%-6d", pat_num );  //pat_num here also represents S.No.
      cprintf( out_file,"%-15s", "   PASS  " );
      cprintf( out_file,"%-6d", pat_num );  //block number
      EV_String PatName; 
      EVt_getpatname( pat_num, site, PatName); 	
      cprintf ( out_file, "%-s\n", EV_NS( PatName.getSafeString() ) );
      sprintf(ExprToSendBlockName,"TWPDLDataLogRealVariable('V_%s_%d','V',%f, TWDataType:TWMinimumData)",testcolbuff,pat_num,0.0);
      if ( InstantExpr((const char*)ExprToSendBlockName,EXPR_ANY,result,ExprToReceiveBlockName,BUFSIZE)){}
      else{
      }

    }
    
    Search_param.RestoreParameters ();
    ret_status = TRUE;
  }    
  else{
     if( Serial_Pattern_Execution == TRUE )
       ret_status = EVt_search_parameter_serial( thread, active_thread, start_row, stop_row, Multiplier, out_file, serial_start_point, start_val, resolution, num_points, var_unit, Search_param, Fail_log, site );
     else 
       ret_status = EVt_search_parameter_default( thread, active_thread, Multiplier, out_file, serial_start_point, start_val, resolution, num_points, var_unit, Search_param, Fail_log, Search_Value, site );

  }
  if( tr_sp->reset_flag != EVs_RUN_MODE )
     return( FALSE );	  
  else
    return( ret_status );                               

}//End of TISearchParameterEngine


  
//#########################################################################
//#                                                                       #
//#  This is the actual main MicroFlowMethod function.                    #
//#                                                                       #
//#########################################################################

ev_multi_boolean TISearchParameter::Execute( void )
{
//############## Run common initialization routine:
    
  if( !EVt_MF_initialization( (evm_BaseMFMethod*)this, TM_FUNCTIONAL, "TISearchParameter" ) )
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
  ev_multi_boolean  status = FALSE;                                  
  int             active_thread ;                                 // active pattern index
  int             num_pat_rows = 1;                               // number of pattern rows in the active thread
  char*           pseq_name = NULL ;                              // pattern sequence name
  FILE*           out_file;                                       // output file handle for FreqSort_to_Log mode

   
//####### Get and check the axis information
  
  meas_axis = ( EVO_Axis* )Axis_setup;                             // enVision++ axis object
  
            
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
     set_active_sites( EVs_Search_site, __FILE__, __LINE__, "TISearchParameter" );           
     status[EVs_Search_site] = TISearchParameterEngine( meas_axis, thread, active_thread, Start_patrow, End_patrow, Multiplier, Voltage, Temperature, Coarse_search, Fail_log, Serial_Pattern_Execution, Search_Value, out_file, EVs_Search_site ); 
//     char  stop_date_stamp[25] = "";
//     time_t start_time = time((time_t *)0);
//     struct tm *sts = localtime(&start_time);
//     strftime( stop_date_stamp, sizeof(stop_date_stamp), "%a %b %d %T %Y", sts );
//     cprintf( out_file, "\nStop Time:%s\n",stop_date_stamp );
  
  }

  set_active_sites( present_sites, __FILE__, __LINE__, "TISearchParameter" );
  
  //#######  Turn Datalog back to original state

  if( changed_dlogstr == TRUE )
     EV_CURTP -> CheckAndUnjamDlogFilters ();

  if( changed_GlobalDlog == TRUE )
     EV_CURTP -> SetDlogFilter ( GlobalDlog );

    
  if ( out_file != ( FILE* )NULL ) {
//    cprintf( out_file,"\n -----> Data output to file and closed.\n" );
    fclose( out_file );
  }
  else
//    cprintf( out_file,"\n -----> No File to open.\n" );
  
  EVm_MF_conclusion(); 
  return( status ); 
                                 
} // End of TISearchParameter::Execute 

//######################################

void TISearchParameter::StartUp( void )
{
    ( void ) TISearchParameter::ParamCheck( );
    
    
} //End of TISearchParameter::StartUp 

//######################################

boolean TISearchParameter::ParamCheck( void )
{
//----- Verify Axis_setup is of type Axis.
  if( EVt_invalid_axis_object( ( EVO_Axis* )Axis_setup, -1, __FILE__, __LINE__) ) 
    return( FALSE );
//----- No errors:
  return( TRUE );
} // End of TISearchParameter::ParamCheck */

//######################################

void TISearchParameter::Reset( void )
{
} // TISearchParameter::Reset */

//######################################

const char* TISearchParameter::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // End of TISearchParameter::CompileDate */

//######################################
