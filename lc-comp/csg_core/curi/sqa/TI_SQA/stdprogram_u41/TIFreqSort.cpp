/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIFreqSort.cpp                   ***/
/***                    Description:  TIFreqSort source file         ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/
#include <Unison.h>
#include <ev_ns.hxx>
#include <math.h>

#define BUFFER_DATA_SIZE 1024
char EVt_msg[512] = "";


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
   va_start( arg_pointer, format );
   vsprintf( buffer, format, arg_pointer );
   va_end( arg_pointer );
   fprintf( stdout, buffer );
   fflush( stdout );
   if( out_file != ( FILE* )NULL ) {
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

//############################EVt_return_float_string########################
//#                                                                         #
//#  This function returns string equivalent of float number and unit       #
//#                                                                         #
//#                                                                         #
//###########################################################################

static char* EVt_return_float_string( const char*  msg_arg,
                           const float  value,
                           const char*  unit )
{
//############## Local data area:
   char         prefix = '\0';
   static char  temp_msg[16] = "";
   float        printing_value;

   char Units[32] = "";
   strcpy( Units, unit );
   Units[3] = '\0'; // Truncate units to three characters maximum.
   short unit_len = strlen( Units );
   
    if( !strcmp( Units, "V" ) ) {
      ( void )sprintf( temp_msg, "%9.3f%s", value, EV_NS( Units ) );
       return(temp_msg);
    }
    if( !strcmp( Units, "" ) ) {
      ( void )sprintf( temp_msg, "%9.3f%s", value, EV_NS( Units ) );
       return(temp_msg);
    }
//----- Check for percent unit:
    if ( strcmp( Units, "%" ) == 0 )
        printing_value = value * 100;
//----- Adjust value to best unit prefix:
    else if ( fabs( value ) > 0.999e6 ) {
        prefix = 'M';
        printing_value = value / 1e6;
    }
    else if ( fabs( value ) > 0.999e3 ) {
        prefix = 'K';
        printing_value = value / 1e3;
    }
    else if ( fabs( value ) < 0.999e-9 ) {
        prefix = 'p';
        printing_value = value * 1e12;
    }
    else if ( fabs( value ) < 0.999e-6 ) {
        prefix = 'n';
        printing_value = value * 1e9;
    }
    else if ( fabs( value ) < 0.999e-3 ) {
        prefix = 'u';
        printing_value = value * 1e6;
    }
    else if ( fabs( value ) < 0.999 ) {
        prefix = 'm';
        printing_value = value * 1e3;
    }
    else printing_value = value;

//----- Return the value:
    char Msg[4] = "";
    if ( msg_arg[0] != 'Z' )
        strcpy( Msg, msg_arg );
	
    if ( unit[0] == '\0' || unit[0] == ' ' ) {
        if ( prefix == '\0' )
             (void)sprintf( temp_msg, "%s%10f%s", Msg[0] ? " " : "", printing_value, EV_NS( Msg ) );
        else (void)sprintf( temp_msg, "%s%9f%c%s", Msg[0] ? " " : "", printing_value, prefix, EV_NS( Msg ) );
    }
    else {
        if ( prefix == '\0' ) {
            if ( unit_len == 3 )
                 (void)sprintf( temp_msg, "%s%7.3f%s%s", Msg[0] ? " " : "", printing_value, EV_NS( Units ), EV_NS( Msg ) );
            else if ( unit_len == 2 )
                 (void)sprintf( temp_msg, "%s%8.3f%s%s", Msg[0] ? " " : "", printing_value, EV_NS( Units ), EV_NS( Msg ) );
            else (void)sprintf( temp_msg, "%s%9.3f%s%s", Msg[0] ? " " : "", printing_value, EV_NS( Units ), EV_NS( Msg ) );
        }
        else {
            if ( unit_len == 3 )
                 (void)sprintf( temp_msg, "%s%6.3f%c%s%s", Msg[0] ? " " : "", printing_value, prefix, EV_NS( Units ), EV_NS( Msg ) );
            else if ( unit_len == 2 && prefix == 'M' )
                 (void)sprintf( temp_msg, "%s%7.1f%c%s%s", Msg[0] ? " " : "", printing_value, prefix, EV_NS( Units ), EV_NS( Msg ) );
            else if ( unit_len == 2 )
                 (void)sprintf( temp_msg, "%s%7.3f%c%s%s", Msg[0] ? " " : "", printing_value, prefix, EV_NS( Units ), EV_NS( Msg ) );
            else (void)sprintf( temp_msg, "%s%8.3f%c%s%s", Msg[0] ? " " : "", printing_value, prefix, EV_NS( Units ), EV_NS( Msg ) );
        }
    }
    return( temp_msg );
}  // End of EVt_return_float_string

//##########################displaypins####################################                                                                     
//#                                                                       #
//# Displays pinbuff in separate lines depending on the length            #
//#                                                                       #
//#########################################################################

static void displaypins( const char* pinbuff, FILE* out_file )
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

static void EVt_getpatname( int pat_num, SITE site, StringS& PatName1 )
{
   PatternBurst burst = (RunTime.GetActivePatternSetup()).GetActivePatternBurst(); 
   //int num_blocks = burst.GetNumberOfBlocks();
  // if( num_blocks > 1 )
   //{
   //     for ( int ii = 1; ii < num_blocks; ii++ ) {
//	  if( ii == pat_num )
//	    PatName1 = burst.GetBlockName(ii);
 //       }
 //  }
 //  else
        PatName1 = (burst.GetPattern(pat_num)).GetName();
}

//##########################StuffFailingPins#########################################################                                                                     
//#                                                                                                 #
//# Stores fail information in a structure if last result was fail for Default or OffsetsOnly format#
//#                                                                                                 #
//###################################################################################################

static void StuffFailingPins( DigitalPatternInfoStruct& PatternInfo, DigitalPatternPinStruct& PinInfo, PinML& test_pins, char* PinBuff, SITE site  ) 
{
   char tempbuff[16384];
   tempbuff[0] = '\0';
   //int NumCycles = PatternInfo.NumRecords[site];
   //fprintf(stdout, "\nNumCycles: %d\n", NumCycles);    
   int current_size = 0;
   int NumPins = PinInfo.Pins.GetNumPins();
 
   // Go through the log and print the failing pins:
   
   for(int pin_index = 0; pin_index < NumPins; pin_index++) {
      if(!PinInfo.PinStatus[site][0][pin_index]) {
        const char *pin_name = PinInfo.Pins[pin_index].GetName();
        if(pin_name != NULL) {
          int len = strlen ( pin_name );
          if(( len + current_size + 1 ) < 16384) {
            if(current_size > 0) {
              strcat ( tempbuff, " " );
              current_size++;
            }
            strcat ( tempbuff, pin_name );
            current_size += len;
          }
          else
   	    break;

   	}
      }
   }
   strcpy( PinBuff, tempbuff );
   return ;
}

//##########################EVt_getbusratios###############################                                                                     
//#                                                                       #
//# Gets the system and interface bus ratios from the diagname            #
//#                                                                       #
//#########################################################################

static void EVt_getbusratios( StringS patname, int& systemratio , int& interfaceratio, bool& validratio, StringS& modestr, StringS& sysfooter, StringS& memfooter, bool firstmodestring = true )
{
   if(RunTime.ResetPressed()) 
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
   
   strcpy( tempbuff, patname );
   validratio = false;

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
               validratio = true;
            else if( modestr.operator != (this_modestr) )
               validratio = false;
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
            validratio = true;
          }
          if( ( nexttoken[ii+4] == 'S' ) && ( nexttoken[ii+7] == 'E' ) ){
            sysfooter = "SAFARI";
            memfooter = "ECACHE";
            validratio = true;
          }
          if( ( nexttoken[ii+4] == 'C' ) && ( nexttoken[ii+7] == 'S' ) ){
            sysfooter = "SAFARI";
            memfooter = "ECACHE";
            validratio = true;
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
               validratio = true;
            else if( modestr.operator != (this_modestr) )
               validratio = false;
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
            validratio = true;
          }
          if( ( nexttoken[ii+4] == 'S' ) && ( nexttoken[ii+6] == 'E' ) ){
            sysfooter = "SAFARI";
            memfooter = "ECACHE";
            validratio = true;
          }
          if( ( nexttoken[ii+4] == 'C' ) && ( nexttoken[ii+6] == 'S' ) ){
            sysfooter = "SAFARI";
            memfooter = "ECACHE";
            validratio = true;
          }
          
          break;
       }
       
      
     }while( ( nexttoken = strstr( tempbuff, "_M" ) )!= NULL );
   }
   
   if ( validratio == false ) //no need to do further processing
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


FloatS EVt_run_freqsort( PinML test_pins, PatternBurst thread, int active_thread, int start_row, int stop_row, int terminate_after, bool Fail_flag, FILE* out_file, int serial_start_point, double start_val, double stop_val, double resolution, int num_points, StringS &var_unit, StringS &rev_unit, Search& Search_param, FloatS Multiplier, bool checkmodestring, bool validratio,int systemratio,int interfaceratio, bool Fail_log, SITE site )
{ 
    
  FloatS  ret_val = 0.0;
  int nfails = 0;  // keep track of number of fail freuencies
  int lognum = 0; //  keep track of number of patterns logged
  double pass_val = 0.0;
  double slowest_val = 0.0;
  char disp_unit1[10], disp_unit2[10];
  char PinBuff[16384];
  DigitalPatternInfoStruct PatternInfo;
  DigitalPatternPinStruct PinInfo;
  DigitalBurstModes BurstMode;
  BurstMode.ExecMode = DIGITAL_EXEC_STOP_ON_FAIL;
  BurstMode.CollectMode = DIGITAL_COLLECT_PIN_FAILS; //OR DIGITAL_COLLECT_ALL_PINS 
  BurstMode.CollectSize = 1;

  int* fail_offset = new int[stop_row + 1];
  int* fail_count = new int[stop_row + 1];
  int* fail_pid = new int[stop_row + 1];
  bool* PatTransition = new bool[stop_row+1];
  bool* FirstFail = new bool[stop_row+1];
  bool* Initial_status = new bool[stop_row+1];
  bool* Point_status = new bool[stop_row+1];
  
  
  for(int kk = 0; kk < stop_row + 1; kk++) {
    fail_offset[kk] = 0;
    fail_count[kk] = 0;
    fail_pid[0] = 0;
    PatTransition[kk] = false;
    FirstFail[kk] = false;
    Initial_status[kk] = true;
    Point_status[kk] = true;
  }
  
  disp_unit1[0] = '\0';
  disp_unit2[0] = '\0';
  strcpy( disp_unit1, (const char*)var_unit );
  strcpy( disp_unit2, (const char*)rev_unit );

  StringS1D fail_pins( stop_row+1 ); //character strings object for fail pins per pattern 
  StringS1D source_file( stop_row+1 );
  
  for( int serial_count = serial_start_point; serial_count <= num_points; serial_count++ ) { // search loop 
    if( RunTime.ResetPressed() ) 
          break;
    
    if( Fail_flag && ( nfails == terminate_after ) )
      break;
    if( lognum > stop_row)
      break;
    bool FirstFailPoint = false; // Its used to count no of fail frequencies 
    SearchErrorsS search_status = Search_param.ExecuteStep(serial_count);
    if( search_status == SEARCH_NO_ERRORS ) {
      int pat_num;
      for( pat_num = start_row; pat_num <= stop_row; pat_num++ ) { //Pattern loop
        if( RunTime.ResetPressed() ) 
          break;
        if( PatTransition[pat_num] == true ) //No need to execute this pattern as its already logged
	  continue;
        thread.SetBlockNumber(pat_num);
	TMResultM Res = DIGITAL.TestPattern(thread.GetName(), BurstMode, false);
	
	if( serial_count == serial_start_point ) {
	  Initial_status[pat_num] = ( Res[site] == TM_PASS )? true : false;
	  Point_status[pat_num] = Initial_status[pat_num];
	}
	else
	  Point_status[pat_num] = ( Res[site] == TM_PASS ) ? true : false;
	
	if ( ( Point_status[pat_num] == false ) && ( FirstFail[pat_num]== false ) ) { //First fail point for the current pattern
          PatternInfo = DIGITAL.GetPatternInfo();
          PinInfo = DIGITAL.GetPatternPinInfo();
	  fail_offset[pat_num] = PatternInfo.VecOffset[site][0];
	  fail_count[pat_num] = PatternInfo.Count[site][0];
	  source_file[pat_num] = PatternInfo.SourceFile[site][0];
          PinBuff[0] = '\0';
	  StuffFailingPins( PatternInfo, PinInfo, test_pins, PinBuff, site  ); 
          fail_pins[pat_num] = PinBuff ;
	  FirstFail[pat_num] = true;
        }
	if( !FirstFailPoint && !Point_status[pat_num] ) { // If current pattern is fail and FirstFailPoint is still false
	  nfails++;  //Increment no of fail frequencies
	  FirstFailPoint = true; //To avoid entering this if block for other failing patterns at this point
	}
	if( Point_status[pat_num] != Initial_status[pat_num] ) { //Pattern pass/fail transition 
	  PatTransition[pat_num] = true;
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
            StringS PatName;
            EVt_getpatname( pat_num, site, PatName ); 	
            cprintf ( out_file, "%-s\n", (const char*) PatName );
            if( Fail_log ) {
	      StringS PatOffStr;
	      IO.Print(PatOffStr, "%s+%d", source_file[pat_num], (IntS)fail_offset[pat_num]);
	      cprintf( out_file,"First Fail:%-s\n", (const char*)PatOffStr );
	      cprintf( out_file,"Fail Count:%d\n", fail_count[pat_num] ); 
	      displaypins( fail_pins[pat_num], out_file );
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
           StringS PatName;
           EVt_getpatname( pat_num, site, PatName ); 	
           cprintf ( out_file, "%-s\n", (const char*)PatName );
           if( Fail_log ) {
	     StringS PatOffStr;
	     IO.Print(PatOffStr, "%s+%d", source_file[pat_num], (IntS)fail_offset[pat_num]);
	     cprintf( out_file,"First Fail:%-s\n", (const char*)PatOffStr );
	     cprintf( out_file,"Fail Count:%d\n", fail_count[pat_num] );
	     displaypins( fail_pins[pat_num], out_file );
           }
	   	   
	 } //End of else (Initial_status..
	}//End of If block(Point_Status...
	else { //No pass/fail transition
	  if( serial_count == num_points ) { //Last point of search loop
	    if( ( Initial_status[pat_num] ) && ( PatTransition[pat_num] == false ) && ( FirstFail[pat_num]== false ) ) {  //Pattern passed over whole range  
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
              StringS PatName;
              EVt_getpatname( pat_num, site, PatName ); 	
              cprintf ( out_file, "%-s\n", (const char*)PatName );
              slowest_val = resolution > 0 ? stop_val : start_val; 
	      
	    }
		 
	   if( ( !Initial_status[pat_num] ) && ( PatTransition[pat_num] == false ) ) { // Pattern failed over whole range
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
              StringS PatName;
              EVt_getpatname( pat_num, site, PatName ); 	
              cprintf ( out_file, "%-s\n", (const char*)PatName );
	      if( Fail_log ) {
	        StringS PatOffStr;
	        IO.Print(PatOffStr, "%s+%d", source_file[pat_num], (IntS)fail_offset[pat_num]);
	        cprintf( out_file,"First Fail:%-s\n", (const char*)PatOffStr );
	        cprintf( out_file,"Fail Count:%d\n", fail_count[pat_num] ); 
		displaypins( fail_pins[pat_num], out_file );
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
	    if( PatTransition[pat_num] == true )
	       continue;
	    if( ( Initial_status[pat_num] ) && ( PatTransition[pat_num] == false ) && ( FirstFail[pat_num]== false ) ) 
	         continue; //If pattern passed till terminate_after no need to log as it could have failed later
	    if( ( !Initial_status[pat_num] ) && ( PatTransition[pat_num] == false ) ) {//If Pattern failed till terminate_after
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
               StringS PatName;
               EVt_getpatname( pat_num, site, PatName ); 	
               cprintf ( out_file, "%-s\n", (const char*)PatName );
               if( Fail_log ) {
	         StringS PatOffStr;
	         IO.Print(PatOffStr, "%s+%d", source_file[pat_num], (IntS)fail_offset[pat_num]);
	         cprintf( out_file,"First Fail:%-s\n", (const char*)PatOffStr );
	         cprintf( out_file,"Fail Count:%d\n", fail_count[pat_num] ); 
		 displaypins( fail_pins[pat_num], out_file );
               }
               slowest_val = resolution > 0 ? start_val + ( serial_count ) * resolution : start_val;
            }
	 } 
	 cprintf( out_file,"\n%-23s\n",buf );
	 break;
      }//End of Patterns failed till terminate after
    }// End of Search error loop
  } //End of Serial count loop

  if( RunTime.ResetPressed() == false ){
    if( checkmodestring && validratio ) 
      slowest_val = slowest_val/systemratio;
    else
      slowest_val = slowest_val/Multiplier;
  }

  Search_param.Restore(false);
  thread.SetBlockNumber(-1); // SPR
  delete [] fail_offset; 
  delete [] fail_count;   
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

  
FloatS TIFreqSortEngine( PinML test_pins, Axis meas_axis, PatternBurst thread, int active_thread, int start_row, int stop_row, int terminate_after, bool Fail_flag, FloatS Multiplier, FloatS Voltage, FloatS Temperature, BoolS Coarse_search, BoolS Fail_log, FILE* out_file, SITE site )
{
  FloatS  ret_val = 0.0;
  if( RunTime.ResetPressed() )
    return ( ret_val );
    
  PatternSetup Pattern_setup = RunTime.GetActivePatternSetup();

  double slowest_val = 0.0;

  char testbuffer[256] = ""; 
  sprintf( testbuffer, "%s/%s", EV_NS((const char*)RunTime.GetActiveTest().GetName()),EV_NS((const char*)RunTime.GetActiveTestBlockName()));

  char threadbuffer[256] = "";
  sprintf( threadbuffer, "%s/%s", EV_NS( (const char*)Pattern_setup.GetName() ), EV_NS( (const char*)Pattern_setup.GetActivePatternBurst().GetName() )  );
 
  const char* testname = NULL;
  char levelsname[256] = ""; 
  
  Test testobj = RunTime.GetActiveTest();
  int numentries = testobj.GetNumberOfEntryObjects();
  for( int jj = 0; jj < numentries ; jj++ ) {
     Object entryobj =  testobj.GetEntryObject(jj);
     if( entryobj != UTL_VOID && entryobj.GetType() == OBJ_LEVELS )
        strcpy(levelsname,EV_NS( (const char*)entryobj.GetName() ));
  }
      
  char specbuffer[256] = "";
  char specname[256] = "";
  char catname[256] = "";
  char maskname[256] = "";
  char paramname[256] = "";

  Parameter paramobj = meas_axis.GetParameter(0,0);
  if( paramobj != UTL_VOID ){
    Spec specobj = paramobj.GetSpec();
    if( specobj != UTL_VOID ) {
      strcpy( specname, EV_NS( (const char*)specobj.GetName() ) ) ;	  
      SpecCategoryInfo cat_info = specobj.GetActiveCategory();
      strcpy( catname , EV_NS( (const char*) cat_info.Name ) );       
      Mask maskobj = specobj.GetActiveMask();
      strcpy( maskname , EV_NS( (const char*)maskobj.GetName() ));	 
    }
  }   
  sprintf( specbuffer, "%s/%s/%s", specname, catname, maskname );


  StringS var_unit  = meas_axis.GetUnits(0);         // parameter variance unit 
  StringS rev_unit  = "Hz";
  int num_points = meas_axis.GetNumberOfSteps();
  
  
  FloatM start_val      = meas_axis.GetStartValue(0);            // start value
  FloatM stop_val       = meas_axis.GetStopValue(0);             // stop value
  double pass_val       = 0.0;
  FloatM resolution     = num_points ? ( stop_val - start_val )/num_points : ( stop_val - start_val );
  
    
        
  cprintf( out_file, "\n******Frequency Sort Patterns with the following parameters:\n\n" );
    
  cprintf( out_file, " Start value            :" "%-23s\n", EV_NS( EVt_return_float_string("", start_val[site], var_unit) ) );    
  cprintf( out_file, " Stop value             :" "%-23s\n", EV_NS( EVt_return_float_string("", stop_val[site], var_unit) ) );
  cprintf( out_file, " Resolution             :" "%-23s\n", EV_NS( EVt_return_float_string("", fabs(resolution[site]), var_unit) ) );
  cprintf( out_file, " Axis Specs             :" "  %-s\n", EV_NS( specbuffer ) );
  cprintf( out_file, " Test/Column            :" "  %-s\n",  EV_NS( testbuffer ) );
  cprintf( out_file, " PatternSequence/Thread :" "  %-s\n",  EV_NS( threadbuffer ) );
  cprintf( out_file, " Levels                 :" "  %-s\n",  EV_NS( levelsname ) );
  if( Fail_flag )
    cprintf( out_file, " Terminate_after        :" "   %d\n", terminate_after );
  else
    cprintf( out_file, " Terminate_after        :\n");
	
  if( Voltage != UTL_VOID )
    cprintf( out_file, " Voltage                :" "%-s\n", EV_NS( EVt_return_float_string("", Voltage, "V") ) );
  else
    cprintf( out_file, " Voltage                :\n");
	
  if( Temperature != UTL_VOID )
    cprintf( out_file, " Temperature            :" "%-s\n", EV_NS( EVt_return_float_string("", Temperature, "C") ) );		
  else
    cprintf( out_file, " Temperature            :\n");
	
  cprintf( out_file, " Test Site              :" "   %d\n\n", site);
  
  char  start_date_stamp[25] = "";
  time_t start_time = time((time_t *)0);
  struct tm *sts = localtime(&start_time);
  strftime(start_date_stamp, sizeof(start_date_stamp), "%a %b %d %T %Y", sts);  
  cprintf( out_file, "Start Time:%s\n\n",start_date_stamp );

  bool checkmodestring = false;
  if( Multiplier == UTL_VOID ) {
     checkmodestring = true;
     Multiplier = 1;
  }                                           
  
  if( Coarse_search == UTL_VOID )
    Coarse_search = false;     //By default it's false 
  
  if( Fail_log == UTL_VOID )
    Fail_log = false;     //By default it's false
 
    
  Search Search_param = Search::Create();  // this creates the local_search object and uses
                                         // the Search object creation service to initialize it.
  if (Search_param.Valid()) 
    Search_param.SetAxis(meas_axis);

        
  int serial_start_point = 0;
  int coarse_start_point = 0;
  int fine_start_point = 0;
  int coarse_step = num_points/6;
  int fine_step = 1;
  
  bool TransitionFound = false;
  bool CoarseTransition = false;
  bool FineTransition = false;
  bool Initial_status = true;
  bool Point_status = true;
  int search_start_point = coarse_start_point;
  int search_step = coarse_step;
  
      
  Pattern_setup.SetActivePins(test_pins);  
     
           
  for( int search_count = search_start_point; search_count <= num_points; search_count+=search_step ) {
    if( Coarse_search == false )
      break;
    if( search_step <= 0 )
      break;
    if( TransitionFound == true ) {
      search_count = search_start_point;
      TransitionFound = false;
    }
    SearchErrorsS search_status = Search_param.ExecuteStep(search_count);
    TMResultM Res = DIGITAL.TestPattern(thread.GetName());
    if( search_status == SEARCH_NO_ERRORS ) {
      
      if( search_count == search_start_point ) {
        Initial_status =   Res[site] == TM_PASS ? true : false;
	Point_status = Initial_status;
      }
      else
        Point_status =   Res[site] == TM_PASS ? true : false;
      if( Point_status != Initial_status ) {
	TransitionFound = true;
	if( CoarseTransition == false ) {    
	  CoarseTransition = true;
	  fine_start_point = (int)(search_count - ( 1.5*coarse_step ));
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
        if( FineTransition == false ) {
	  FineTransition = true;
	  serial_start_point = search_count - 4; // Gives point to execute patterns serially 
	  if( serial_start_point < 0 )
	    serial_start_point = 0;
	  break;
        }   
      }//if Point_status block
    }//if search_status block
    if ( search_count + search_step > num_points ) // just to ensure it does nt skip last point
      search_step = num_points - search_count;
    if ( RunTime.ResetPressed() ) {
      Search_param.Restore(false);
      return ( 0.0 );
    }

  }  //End of search loop

  int systemratio = 1;
  int interfaceratio = 1;
  bool validratio = false; 
  bool firstmodestring = true;
  StringS modestr;
  StringS sysfooter;
  StringS memfooter;

  if( checkmodestring ){
    for( int pat_num = start_row; pat_num <= stop_row; pat_num++ ) {
       if( RunTime.ResetPressed() ) 
          break;
       if( pat_num != start_row )
         firstmodestring = false;
       StringS thispatname;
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
    cprintf( out_file,"%-6s""%-15s""%-10s""%-2s""%-8s""%-2s""%-13s""%-6s""%-s\n","S.No", "Pass Period" , "CPU","  ",(const char*) sysfooter,"  ", (const char*) memfooter, "Block", "Pattern Name" );
    cprintf( out_file,"%-6s""%-15s""%-35s""%-6s""%-s\n","----", "-----------", "------------------------------", "-----","------------" );
  }
  else if( checkmodestring && !validratio ){
    cprintf( out_file,"%-6s""%-15s""%-6s""%-s\n","S.No", "Pass Period" , "Block","Pattern Name" );
    cprintf( out_file,"%-6s""%-15s""%-6s""%-s\n","----", "-----------",  "-----","------------" );
  }
  
    
  slowest_val   = resolution[site] > 0 ? stop_val[site] : start_val[site];


   
  if( Coarse_search == true && TransitionFound == false && Initial_status ) {
    for ( int pat_num = start_row; pat_num <= stop_row; pat_num++ ) {
      if( RunTime.ResetPressed()  ) 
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
      StringS PatName;
      EVt_getpatname( pat_num, site, PatName ); 	
      cprintf ( out_file, "%-s\n", EV_NS( (const char*)PatName ) );
 
    }
    if( RunTime.ResetPressed() == false ){
      if( checkmodestring && validratio ) 
        slowest_val = slowest_val/systemratio;
      else
        slowest_val = slowest_val/Multiplier;
      ret_val = slowest_val;
    }
    
    Search_param.Restore(false);
  }    
  else 
    ret_val = EVt_run_freqsort( test_pins, thread, active_thread, start_row, stop_row, terminate_after, Fail_flag, out_file, serial_start_point, start_val[site], stop_val[site], resolution[site], num_points, var_unit, rev_unit, Search_param, Multiplier, checkmodestring, validratio, systemratio, interfaceratio, Fail_log, site );
  
  
  if( RunTime.ResetPressed()  )
     return( 0.0 );	  
  
  return( 1/ret_val );

}//End of TIFreqSortEngine


  

//#########################################################################
//#                                                                       #
//#  This is the actual main Unison function.                             #
//#                                                                       #
//#########################################################################

FloatM TIFreqSort( PinML TestPins, Axis Axis_setup, IntS Start_patrow, IntS End_patrow, IntS Terminate_after, FloatS Multiplier, FloatS Voltage, FloatS Temperature, BoolS Coarse_search, BoolS Fail_log, StringS Filename)
{
  PatternSetup pattern_setup = RunTime.GetActivePatternSetup();

  if (!pattern_setup.Valid()) 
  {
    sprintf(EVt_msg," PatternSetup entry object is not specified.\n\tIt is required to perform this test.\n");
    ERR.ReportError(ERR_INVALID_PARAMETER, EVt_msg, UTL_VOID, NO_SITES, UTL_VOID);
    return(false);
  }
  if (!(TestPins.Valid())) 
  {
    sprintf(EVt_msg," No Pins specified. They are required.");
    ERR.ReportError(ERR_INVALID_PARAMETER, EVt_msg, UTL_VOID, NO_SITES, UTL_VOID);
    return(false);
  }

  if( Axis_setup == UTL_VOID ) {
    sprintf(EVt_msg, "No axis object specified for X_axis_setup argument.");
    ERR.ReportError(ERR_INVALID_PARAMETER, EVt_msg, UTL_VOID, NO_SITES, UTL_VOID);
    return(false);
  }
  //#######  Setup local parameters to pass into search engine

  FloatM          ret_freq = 0.0;                                 // max frequency to be returned 
  int             active_thread ;                                 // active pattern index
  int             num_pat_rows = 1;                               // number of pattern rows in the active thread
  char*           pseq_name = NULL ;                              // pattern sequence name
  FILE*           out_file;                                       // output file handle for FreqSort_to_Log mode

 //####### Get and check the axis information  
  
  StringS var_unit  =  Axis_setup.GetUnits(0);;
  
  if( strcmp( var_unit, "s" ) ) {
    ERR.ReportError(ERR_INVALID_PARAMETER, "Axis parameter should be of type seconds(s) to perform this test.", UTL_VOID, NO_SITES, UTL_VOID);
    return( UTL_VOID );
  }
  
  //#######  Get the Pattern index . 

  PatternBurst thread = pattern_setup.GetActivePatternBurst();
  num_pat_rows = thread.GetNumberOfRows();
  
  //#######  Get and Check the Start / End pattern rows. See if only a subset of the thread is to be run.

  if( Start_patrow == UTL_VOID ) 
    Start_patrow = 0;					       // default value for start pattern row 
 
  else if( ( Start_patrow < 0 ) || ( Start_patrow > num_pat_rows - 1 ) ) {
    sprintf( EVt_msg,"Starting Pattern Row (%d) is out of Range\nMust be 0 or smaller than total number of rows(%d) .",(int)Start_patrow, num_pat_rows );
    ERR.ReportError(ERR_INVALID_PARAMETER, EVt_msg, UTL_VOID, NO_SITES, UTL_VOID);
    return( UTL_VOID );
  }
 	  
  if( End_patrow == UTL_VOID )	      
    End_patrow = num_pat_rows - 1;			       // default value for stop pattern row
  
  else if( ( End_patrow < Start_patrow ) || ( End_patrow > num_pat_rows - 1 ) ) {
    sprintf( EVt_msg,"Ending Pattern Row (%d )is out of Range. Must be smaller than total\nnumber of rows (%d )and greater then Starting Pattern Row(%d).", (int)End_patrow, num_pat_rows, (int)Start_patrow );
    ERR.ReportError(ERR_INVALID_PARAMETER, EVt_msg, UTL_VOID, NO_SITES, UTL_VOID);
    return( UTL_VOID );
  } 

 //#######  Get and Check the Terminate_after 
 

  bool Fail_flag = Terminate_after == UTL_VOID ? false : true;
  
  if( Fail_flag && Terminate_after <= 0 ) {
    sprintf( EVt_msg," Terminate_after (%d )is out of Range.\n Must be greater than 0. ", (int)Terminate_after );
    ERR.ReportError(ERR_INVALID_PARAMETER, EVt_msg, UTL_VOID, NO_SITES, UTL_VOID);
    return( UTL_VOID );
  }

  //----- Guarantee that pattern is not in continuous mode:
   
   DigitalPatternStatusM status;
   DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
   if( status == DIGITAL_PATTERN_RUNNING ) {
     sprintf( EVt_msg,"Cannot search with pattern in continuous mode.");
     ERR.ReportError(ERR_GENERIC_CRITICAL, EVt_msg, UTL_VOID, NO_SITES, UTL_VOID);
     return( UTL_VOID );
   }

  //#######  Checking to see if we need to open a file

  if ((Filename != "") && (Filename != UTL_VOID))
    out_file = EVt_open_out_file( Filename, __FILE__, __LINE__ ); // output file for log
  else
    out_file = NULL;
    
  //#######  Done setting up local variables  

  SiteIter site_iter = ActiveSites.Begin();
  Sites present_sites = ActiveSites;
  SITE EVs_Search_site;
  
  for (site_iter.Begin(); !site_iter.End(); site_iter++) 
  {
    if( RunTime.ResetPressed() )
       return ( false );
     EVs_Search_site = site_iter.GetValue();
     RunTime.SetActiveSites(EVs_Search_site);
     ret_freq[EVs_Search_site] = TIFreqSortEngine( TestPins, Axis_setup, thread, active_thread, Start_patrow, End_patrow,Terminate_after, Fail_flag, Multiplier, Voltage, Temperature, Coarse_search, Fail_log, out_file, EVs_Search_site ); 
     char  stop_date_stamp[25] = "";
     time_t start_time = time((time_t *)0);
     struct tm *sts = localtime(&start_time);
     strftime( stop_date_stamp, sizeof(stop_date_stamp), "%a %b %d %T %Y", sts );
     cprintf( out_file, "\nStop Time:%s\n",stop_date_stamp );

  }
  RunTime.SetActiveSites(present_sites); 

  if( out_file != ( FILE* )NULL ) {
    cprintf( out_file,"\n -----> Data output to file and closed.\n" );
    fclose( out_file );
  }
  else
    cprintf( out_file,"\n -----> No File to open.\n" );

  return( ret_freq ); 
}

