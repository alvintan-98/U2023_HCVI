/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIHyperShmootalog.cpp            ***/
/***                    Description:  TIHyperShmootalog source file  ***/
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
#define EVt_MAX_PAT_LOCS   88
char EVt_msg[512] = "";

enum Shmoo_mode { Shmoo = 0,
		  Shmootalog = 1,
		  HyperShmoo = 2,
		  HyperShmootalog = 3
}; // enum Shmoo_mode
enum Output_format { Default = 0,
		     Pins_only = 1,
		     Offset_only = 2
}; // enum Output_format

typedef struct{
    int Offset;
    int Count;
    int SourceLine;
    int ScanVec;
    int ScanBit;
    int NumHits;
    bool FoundBadChannel;
    StringS SourceFile;
    char* PinBuff;
    char* BadPinBuff; 
}ev_PatLocTable;

char fail_chars[EVt_MAX_PAT_LOCS] = { 'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i','j', 'k','l','m','n','o','p','q','r','s','t','u','v','w',
				      'x','y','z', 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I','J', 'K','L','M','N','O','P','Q','R','S','T',
				      'U','V','W','X','Y','Z','2','3', '4','5','6','7','8','9','!','@','#','$','^','&',')','=',']','+',
                                      '}','`','"',':','<','>','?','/','-','_','~','\'',';',',','\\','(','[','{'};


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
       strcpy( tempbuff, &nexttoken[ii+2] );  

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


//##########################Reformatbuffer#################################                                                                     
//#                                                                       #
//# Reformats the pin buffer replacing , & . with space                   #
//#                                                                       #
//#########################################################################

static void Reformatbuffer( char* PinBuff )
{
   int buflen = strlen( PinBuff ) ;
   for( int ii = 0; ii < buflen; ii++ ) {
      if( PinBuff[ii] == ',' )
        PinBuff[ii] = ' ';
   }
}

//##########################displaypins####################################                                                                     
//#                                                                       #
//# Displays pinbuff in separate lines depending on the length            #
//#                                                                       #
//#########################################################################

static void displaypins( char* pinbuff, FILE* out_file, bool badchannel = false )
{
   char tempbuff[16384] = "";
   strcpy( tempbuff, pinbuff );
   
   char* nexttoken = NULL;
   int totallen = 0;

   if( badchannel ) {
     cprintf ( out_file, " Bad Pins(?): " );
     totallen = 13;
   }
   else {
     cprintf ( out_file, " Pins: ");
     totallen = 6;
   }
   
   if( ( nexttoken = strtok( tempbuff, " ") )!= NULL ) {
     do {
       totallen += strlen( nexttoken );
       if( totallen <= 80 ) {
         cprintf( out_file, "%s ", nexttoken );
         totallen++;
       }
       else {
         cprintf( out_file, "\n %s ", nexttoken );
         totallen = strlen( nexttoken ) + 1;
       }
       
     }while( ( nexttoken = strtok( NULL, " " ) )!= NULL );
   }
   
   cprintf( out_file, "\n" );
   return;
}

static void EVt_getpatname( int pat_num, SITE site, StringS& PatName1 )
{
   PatternBurst burst = (RunTime.GetActivePatternSetup()).GetActivePatternBurst();
   //Debug for blocking 
   //int num_blocks = burst.GetNumberOfBlocks();
   //fprintf(stdout, "Num blocks : %d\n", num_blocks);
   
   //if( num_blocks > 1 )
   //{
   //     for ( int ii = 0; ii < num_blocks; ii++ ) {
//	  if( ii == pat_num ){
//	    fprintf(stdout, "Found : %s\n", (const char*)burst.GetBlockName(ii));
//	    PatName1 = burst.GetBlockName(ii);
//	  }
 //       }
//   }
//   else
        PatName1 = (burst.GetPattern(pat_num)).GetName();
}

//##########################ev_ProcessPatLoc#########################################################                                                                     
//#                                                                                                 #
//# Stores fail information in a structure if last result was fail for Default or OffsetsOnly format#
//#                                                                                                 #
//###################################################################################################

static char ev_ProcessPatLoc( DigitalPatternInfoStruct& PatternInfo, DigitalPatternPinStruct& PinInfo, SITE site, ev_PatLocTable *Table, int &NumLoc, PinML& test_pins ) 
{
   char tempbuff[16384];
   tempbuff[0] = '\0';
   int NumCycles = PatternInfo.NumRecords[site];
	//fprintf(stdout, "\nNumCycles: %d\n", NumCycles);
   int count = PatternInfo.Count[site][0];

   for( int ii = 0; ii < NumLoc; ii++ ) {
      if( Table[ii].Count == count ) {
        Table[ii].NumHits++;
        return ( fail_chars[ii] );
      }
   }
   if( NumLoc < EVt_MAX_PAT_LOCS ) {
     Table[NumLoc].Count = PatternInfo.Count[site][0];
     Table[NumLoc].Offset = PatternInfo.VecOffset[site][0];
     Table[NumLoc].SourceLine = PatternInfo.SourceLine[site][0];
     Table[NumLoc].SourceFile = PatternInfo.SourceFile[site][0];
     Table[NumLoc].ScanVec = PatternInfo.ScanRegister[site][0];
     Table[NumLoc].ScanBit = PatternInfo.ScanBit[site][0];
     Table[NumLoc].NumHits = 1;
     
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
     int buflen = strlen( tempbuff );
     Table[NumLoc].PinBuff = new char[buflen+1];
     strcpy( Table[NumLoc].PinBuff, tempbuff );


     tempbuff[0] = '\0';
     current_size = 0;
     Table[NumLoc].BadPinBuff = NULL;
     Table[NumLoc].FoundBadChannel = false;

     for(int pin_index = 0; pin_index < NumPins; pin_index++) {
     	if(PinInfo.DatalogChar[site][0][pin_index] == '?') {
	  Table[NumLoc].FoundBadChannel = true;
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
     if(Table[NumLoc].FoundBadChannel == true){
        buflen = strlen( tempbuff );
        Table[NumLoc].BadPinBuff = new char[buflen+1]; 
        strcpy( Table[NumLoc].BadPinBuff, tempbuff );        
     }

     NumLoc++;
     return ( fail_chars[NumLoc - 1] );        // Compensate for increment
   }
   return '.';
}

//##########################ev_ProcessPatLoc_PinsOnly##################################                                                                     
//#                                                                                   #
//# Stores fail information in a structure if last result was fail for PinsOnly format#
//#                                                                                   #
//#####################################################################################

static char ev_ProcessPatLoc_PinsOnly ( DigitalPatternInfoStruct& PatternInfo, DigitalPatternPinStruct& PinInfo, SITE site, ev_PatLocTable *Table, int &NumLoc, PinML& test_pins ) 
{
   char tempbuff[16384];
   tempbuff[0] = '\0';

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

   
   for( int ii = 0; ii < NumLoc; ii++ ) {
      if( !strcmp( Table[ii].PinBuff, tempbuff ) ) {
        Table[ii].NumHits++;
        return ( fail_chars[ii] );
      }
   }
   if( NumLoc < EVt_MAX_PAT_LOCS ) {
      Table[NumLoc].Count = PatternInfo.Count[site][0];
      Table[NumLoc].Offset = PatternInfo.VecOffset[site][0];
      Table[NumLoc].SourceLine = PatternInfo.SourceLine[site][0];
      Table[NumLoc].SourceFile = PatternInfo.SourceFile[site][0];
      Table[NumLoc].ScanVec = PatternInfo.ScanRegister[site][0];
      Table[NumLoc].ScanBit = PatternInfo.ScanBit[site][0];
      Table[NumLoc].NumHits = 1;
      int buflen = strlen( tempbuff );
      Table[NumLoc].PinBuff = new char[buflen+1];
      strcpy( Table[NumLoc].PinBuff, tempbuff );
      
     
      current_size = 0;
      tempbuff[0] = '\0';
      Table[NumLoc].FoundBadChannel = false;
      Table[NumLoc].BadPinBuff = NULL;
      
      for(int pin_index = 0; pin_index < NumPins; pin_index++) {
     	if(PinInfo.DatalogChar[site][0][pin_index] == '?') {
	  Table[NumLoc].FoundBadChannel = true;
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
      if(Table[NumLoc].FoundBadChannel == true){
         buflen = strlen( tempbuff );
         Table[NumLoc].BadPinBuff = new char[buflen+1]; 
         strcpy( Table[NumLoc].BadPinBuff, tempbuff );      
      
      }
      NumLoc++;
      return ( fail_chars[NumLoc - 1] );        // Compensate for increment
   }
   return '.';
}
        	 
//##########################print_pattern_hypershmoos######################                                                                     
//#                                                                       #
//# Prints individual pattern shmoos from information gathered by         #
//#  EVt_run_TIHyperShmoo                                                 #
//#                                                                       #
//#########################################################################

void print_pattern_hypershmoos( char** point_char, char** vol_char, int start_row, int stop_row, int num_xpoints, int num_ypoints, double
start_yval, double resolution_y, char* dispx_unit, char* dispy_unit, char* xparambuf, char* yparambuf, PinML& test_pins, FILE* out_file,
float Multiplier, bool checkmodestring, bool validratio, int systemratio, int interfaceratio, StringS& sysfooter, StringS& memfooter, SITE site)
{
   if( RunTime.ResetPressed() ) 
      return;
   double spec_yval = 0.0;
   const char* revy_unit  =  strcmp( dispy_unit, "s" ) ? "s" : "Hz";

   for( int pat_num = start_row; pat_num <= stop_row; pat_num++ ) {
      if(RunTime.ResetPressed()) 
         return;
      int xypoint = 0;
      StringS PatName;
      EVt_getpatname( pat_num, site, PatName );
      cprintf( out_file, "\n Plot number %d.  Pattern object:%-s\n", pat_num + 1, EV_NS( (const char*)PatName ) );
      StringS pinname_txt = test_pins.GetText();
      IntS pos = pinname_txt.Find("=");
      StringS pinname = pinname_txt.Substring( pos+1, pinname_txt.Length() - pos );
   
      if( test_pins.Valid() ){
       cprintf( out_file, " Pins:%-s\n\n", (const char*)pinname );
      }
      bool xflag = false;
      
      char *empty_string = new char[num_xpoints + 2];
      memset( empty_string, ' ' , num_xpoints + 1);
      empty_string[num_xpoints + 1] = '\0';

      for( int jj = 0; jj < 10; jj++) {
         if( strspn( vol_char[jj]," ") != num_xpoints + 1 ) {
           cprintf( out_file, " " );
           cprintf( out_file, "%s", vol_char[jj] );
           if( !xflag ){
             cprintf( out_file, " %s", EV_NS( xparambuf ) );
             xflag = true;
           }
           if( ( jj == 8 ) && !strcmp( dispx_unit, "" ) ) {
             cprintf( out_file,"\n" );
             break;
           }
           cprintf( out_file,"\n" );
         }
         else
           continue;
      }
   
      cprintf( out_file, " %s"" %s\n", EV_NS( empty_string ), EV_NS( yparambuf ) );


      for( int search_ycounter = 0; search_ycounter <= num_ypoints; search_ycounter++ ) { 
         if( RunTime.ResetPressed() ) 
            return;
         cprintf( out_file, " " ); 
         for( int search_xcounter = 0; search_xcounter <= num_xpoints; search_xcounter++ ) {
            if( RunTime.ResetPressed() ) 
               return;
            cprintf( out_file, "%c", point_char[pat_num][xypoint++] );
         }
         if( RunTime.ResetPressed() ) 
            return;
         spec_yval = start_yval + resolution_y * search_ycounter;
         if( !strcmp( dispy_unit, "s" ) ) {
           cprintf( out_file,"%s", EV_NS( EVt_return_float_string( "", spec_yval , dispy_unit ) ) );
           if( !checkmodestring )
             cprintf( out_file,"%s""%13s","(", EV_NS( EVt_return_float_string( " )", (1/spec_yval) * Multiplier, revy_unit ) ) );
           else if( validratio ){
             cprintf( out_file,"%10s", EV_NS( EVt_return_float_string( "", 1/(spec_yval/systemratio), revy_unit ) ) ); 
             cprintf( out_file,"%10s", EV_NS( EVt_return_float_string("", 1/spec_yval, revy_unit ) ));
             cprintf( out_file,"%10s", EV_NS( EVt_return_float_string( "", 1/( (spec_yval/systemratio)*interfaceratio ) , revy_unit ) ) );
           }
         }
         else 
           cprintf( out_file,"%s", EV_NS( EVt_return_float_string( "", spec_yval , dispy_unit ) ) );
         cprintf( out_file, "\n" ); 
      }
      if( checkmodestring && validratio && ( RunTime.ResetPressed() == false ) )
        cprintf( out_file, " %s""%s""%s""%-8s""%s""%-8s""%s""%-8s\n", EV_NS( empty_string ), "          ","  ", "CPU","  ", (const char*)sysfooter, "  ", (const char*)memfooter  );

      cprintf ( out_file, "\n" );

      delete[] empty_string;
      empty_string = NULL;

   }
   return;
}

//##########################print_pattern_hypershmootalogs#################                                                                     
//#                                                                       #
//# Prints individual pattern shmoos from information gathered by         #
//#  EVt_run_TIHyperShmootalog                                            #
//#                                                                       #
//#########################################################################


void print_pattern_hypershmootalogs( char** point_char, char** vol_char, int start_row, int stop_row, int num_xpoints, int num_ypoints, double
start_yval, double resolution_y,  char* dispx_unit, char* dispy_unit, char* xparambuf, char* yparambuf, PinML& test_pins, ev_PatLocTable**
PatLoc, int* NumPatLoc, FILE* out_file, EnumS<Output_format> Outputformat, float Multiplier, bool checkmodestring, bool
validratio, int systemratio, int interfaceratio, StringS& sysfooter, StringS& memfooter, SITE site)
{
   if( RunTime.ResetPressed() ) 
      return;
   double spec_yval = 0.0;
   const char* revy_unit  =  strcmp( dispy_unit, "s" ) ? "s" : "Hz";
   for( int pat_num = start_row; pat_num <= stop_row; pat_num++ ) {
      if( RunTime.ResetPressed() ) 
         return;
      int xypoint = 0;
      StringS PatName;
      EVt_getpatname( pat_num, site, PatName );
      cprintf( out_file, "\n Plot number %d.  Pattern object:%-s\n", pat_num + 1, EV_NS( (const char*)PatName ) );
      StringS pinname_txt = test_pins.GetText();
      IntS pos = pinname_txt.Find("=");
      StringS pinname = pinname_txt.Substring( pos+1, pinname_txt.Length() - pos );
   
      if( test_pins.Valid() ){
        cprintf( out_file, " Pins:%-s\n\n", (const char*)pinname );
      }
      bool xflag = false;

      char *empty_string = new char[num_xpoints + 2];
      memset( empty_string, ' ' , num_xpoints + 1 );
      empty_string[num_xpoints + 1] = '\0';

      for( int jj = 0; jj < 10; jj++ ) {
         if( strspn( vol_char[jj]," " ) != num_xpoints + 1 ) {
           cprintf( out_file, " " );
           cprintf( out_file, "%s", vol_char[jj] );
           if( !xflag ){
             cprintf( out_file, " %s", EV_NS( xparambuf ) );
             xflag = true;
           }
           if( ( jj == 8 ) && !strcmp( dispx_unit, "" ) ) {
             cprintf( out_file, "\n" );
             break;
           }
           cprintf( out_file, "\n" );
         }
         else
           continue;
      }
   
      cprintf( out_file, " %s"" %s\n", EV_NS( empty_string ), EV_NS( yparambuf ) );

           
      for( int search_ycounter = 0; search_ycounter <= num_ypoints; search_ycounter++ ) { 
         if( RunTime.ResetPressed() ) 
            return;
         cprintf( out_file, " "); 
         for( int search_xcounter = 0; search_xcounter <= num_xpoints; search_xcounter++ ) {
            if(RunTime.ResetPressed()) 
               return;
            cprintf( out_file, "%c", point_char[pat_num][xypoint++] );
         }
         if( RunTime.ResetPressed() ) 
            return;
         spec_yval = start_yval + resolution_y * search_ycounter;
         if( !strcmp( dispy_unit, "s" ) ) {
           cprintf( out_file,"%s", EV_NS( EVt_return_float_string( "", spec_yval , dispy_unit ) ) );
           if( !checkmodestring )
             cprintf( out_file,"%s""%13s","(", EV_NS( EVt_return_float_string( " )", (1/spec_yval) * Multiplier, revy_unit ) ) );
           else if( validratio ){
             cprintf( out_file,"%10s", EV_NS( EVt_return_float_string( "", 1/(spec_yval/systemratio), revy_unit ) ) ); 
             cprintf( out_file,"%10s", EV_NS( EVt_return_float_string("", 1/spec_yval, revy_unit ) ));
             cprintf( out_file,"%10s", EV_NS( EVt_return_float_string( "", 1/( (spec_yval/systemratio)*interfaceratio ) , revy_unit ) ) );
           }
         }
         else 
           cprintf( out_file,"%s", EV_NS( EVt_return_float_string( "", spec_yval , dispy_unit ) ) );
         cprintf( out_file, "\n"); 
      }
      if( checkmodestring && validratio && ( RunTime.ResetPressed() == false ) )
        cprintf( out_file, " %s""%s""%s""%-8s""%s""%-8s""%s""%-8s\n", EV_NS( empty_string ), "          ","  ", "CPU","  ", (const char*)sysfooter, "  ", (const char*)memfooter  );
 
      cprintf ( out_file, "\n" );
 
      delete[] empty_string;
      empty_string = NULL;
      
      if( NumPatLoc[pat_num] > 0 ){
        if( Outputformat == 0 || Outputformat == 2 ) {
    	  cprintf( out_file, "%s" "%-3s  ""%-6s  ""%-8s  ""%-60s\n"," ","Loc","Points","Count","Offset" );
          cprintf( out_file, "%s" "%-3s  ""%-6s  ""%-8s  ""%-60s\n"," ","---","------","-----","------" );
	  for ( int ii = 0; ii < NumPatLoc[pat_num]; ii++ ) {
             if( RunTime.ResetPressed() )
                break ;
	     StringS PatOffStr;
	     IO.Print(PatOffStr, "%s+%d", PatLoc[pat_num][ii].SourceFile, (IntS)PatLoc[pat_num][ii].Offset);
	     cprintf ( out_file,"%s""%c%c%c  ""%-6d  ""%-8d  ""%c%-s%c\n"," ",'\'', fail_chars[ii], '\'', PatLoc[pat_num][ii].NumHits, PatLoc[pat_num][ii].Count,  '\"', (const char*)PatOffStr, '\"' );
	     if( Outputformat == 0 ) {
	       displaypins( PatLoc[pat_num][ii].PinBuff, out_file );
               if( PatLoc[pat_num][ii].FoundBadChannel == true )
                 displaypins( PatLoc[pat_num][ii].BadPinBuff, out_file, PatLoc[pat_num][ii].FoundBadChannel );
             }
             cprintf( out_file, "\n" );
	  }
	  cprintf ( out_file, "\n" );
	}
	else {
	  cprintf( out_file, "%s" "%-3s  ""%-6s\n"," ","Loc","Points" );
          cprintf( out_file, "%s" "%-3s  ""%-6s\n"," ","---","------" );
	  for ( int ii = 0; ii < NumPatLoc[pat_num]; ii++ ) {
             if( RunTime.ResetPressed() )
                break ;
	     cprintf ( out_file,"%s""%c%c%c  ""%-6d\n  "," ", '\'', fail_chars[ii] , '\'', PatLoc[pat_num][ii].NumHits );
	     displaypins( PatLoc[pat_num][ii].PinBuff, out_file );
             if( PatLoc[pat_num][ii].FoundBadChannel == true )
               displaypins( PatLoc[pat_num][ii].BadPinBuff, out_file, PatLoc[pat_num][ii].FoundBadChannel );
             cprintf( out_file, "\n" );
	  }
	  cprintf ( out_file, "\n" );
	}
      }
   }

   return;    
    
}
//##########################EVt_run_TIHyperShmootalog#################################                                                                     
//#                                                                                  #
//# Runs thread composite shmoo plot for all patterns at each point of               #
//#  X-axis & Y-axis and stores results in structures maintained for each pattern    #
//#                                                                                  #
//####################################################################################

void EVt_run_TIHyperShmootalog( char** point_char, char** vol_char, PatternBurst thread, int active_thread, int start_row, int stop_row, Axis x_axis,int num_xpoints, StringS& x_unit, Axis y_axis, int num_ypoints, FloatS start_yval, FloatS resolution_y, StringS& y_unit, Search& Search_param, Search& Setup_param, PinML& test_pins, FILE* out_file, EnumS<Output_format> Outputformat, FloatS Multiplier, bool checkmodestring, SITE site )
{
   if( RunTime.ResetPressed() )
     return;
   
   ev_PatLocTable** PatLoc = NULL;
   PatLoc = new ev_PatLocTable* [stop_row + 1];
   int i;
   for( i = 0; i < stop_row + 1; i++ )
      PatLoc[i] = new ev_PatLocTable[EVt_MAX_PAT_LOCS]; //Allocate an array of 88 structures for each pattern

   int* NumPatLoc = new int[stop_row + 1]; //Allocate an array of integers
   for( i = 0; i < stop_row + 1; i++ ) 
      NumPatLoc[i] = 0;
 
   int xypoint = 0;
   double spec_yval = 0.0;

   int systemratio = 1;
   int interfaceratio = 1;
   bool validratio = false; 
   bool firstmodestring = true;
   StringS modestr;
   StringS sysfooter;
   StringS memfooter;
   DigitalBurstModes BurstMode;
   BurstMode.ExecMode = DIGITAL_EXEC_STOP_ON_FAIL;
   BurstMode.CollectMode = DIGITAL_COLLECT_PIN_FAILS; //OR DIGITAL_COLLECT_ALL_PINS 
   BurstMode.CollectSize = 1;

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

   char dispx_unit[10], dispy_unit[10];
   dispx_unit[0] = '\0';
   dispy_unit[0] = '\0';
   strcpy( dispx_unit, x_unit );
   strcpy( dispy_unit, y_unit );
   const char* revy_unit  =  strcmp( dispy_unit, "s" ) ? "s": "Hz";

   char xparambuf[256] = "";
   char yparambuf[256] = "";

   char xparamname[256] = "";
   char yparamname[256] = "";
   
   strcpy( xparamname , EV_NS((x_axis.GetParameter(0,0)).GetName()) );
   strcpy( yparamname , EV_NS((y_axis.GetParameter(0,0)).GetName()) );

   sprintf( xparambuf, "Parameter:%s%s%s ", "\"", xparamname, "\"" );
   sprintf( yparambuf, "Parameter:%s%s%s ", "\"", yparamname, "\"" );
   
   char *empty_string = new char[num_xpoints + 2];
   memset( empty_string, ' ' , num_xpoints + 1 );
   empty_string[num_xpoints+1] = '\0';

   cprintf( out_file, "\n Thread composite shmoo data for all pattern rows:\n\n" );


   bool xflag = false;

   for( int jj = 0; jj < 10; jj++ ) {
      if( strspn( vol_char[jj]," ") != num_xpoints + 1 ) {
      cprintf( out_file, " " );
      cprintf( out_file, "%s", vol_char[jj] );
      if( !xflag ){
        cprintf( out_file, " %s", EV_NS( xparambuf ) );
        xflag = true;
      }
      if( (jj == 8) && !strcmp( dispx_unit, "" ) ) {
        cprintf( out_file,"\n" );
        break;
      }
      
      cprintf( out_file,"\n" );
      }
      else
        continue;
   }
   
   cprintf( out_file, " %s"" %s\n", EV_NS( empty_string ), EV_NS( yparambuf ) );
   
   for( int search_ycounter = 0; search_ycounter <= num_ypoints; search_ycounter++ ) { 
      cprintf( out_file, " " ); 
      Setup_param.ExecuteStep(search_ycounter);
      for( int search_xcounter = 0; search_xcounter <= num_xpoints; search_xcounter++ ) {
         Search_param.ExecuteStep(search_xcounter);
         bool PassFlag = true;
         for( int pat_num = start_row; pat_num <= stop_row; pat_num++ ) {
            if( RunTime.ResetPressed() )
              break ;
	    thread.SetBlockNumber(pat_num);
	    TMResultM Res = DIGITAL.TestPattern(thread.GetName(), BurstMode, false);
	    if (Res[site] == TM_PASS){ 
              point_char[pat_num][xypoint] = '*'; 
            }
            else {
              PassFlag = false;
              DigitalPatternInfoStruct PatternInfo = DIGITAL.GetPatternInfo();
              DigitalPatternPinStruct PinInfo = DIGITAL.GetPatternPinInfo();
	      if( Outputformat == 0 || Outputformat == 2 )
	        point_char[pat_num][xypoint] = ev_ProcessPatLoc( PatternInfo, PinInfo, site, PatLoc[pat_num], NumPatLoc[pat_num], test_pins );	      
	      else 
	        point_char[pat_num][xypoint] = ev_ProcessPatLoc_PinsOnly( PatternInfo, PinInfo, site, PatLoc[pat_num], NumPatLoc[pat_num], test_pins );	      
           
            }
         }
         if( RunTime.ResetPressed() )
           break;
         xypoint++;
         if( PassFlag )
           cprintf( out_file, "*" );
         else 
           cprintf( out_file, "." );
           
      } 
      Search_param.Restore(false);
      if( RunTime.ResetPressed() )
          break ;
      spec_yval = start_yval + resolution_y * search_ycounter;
      if( !strcmp( dispy_unit, "s" ) ) {
        cprintf( out_file,"%s", EV_NS( EVt_return_float_string( "", spec_yval , dispy_unit ) ) );
        if( !checkmodestring )
          cprintf( out_file,"%s""%13s","(", EV_NS( EVt_return_float_string( " )", (1/spec_yval) * Multiplier, revy_unit ) ) );
        else if( validratio ){
          cprintf( out_file,"%10s", EV_NS( EVt_return_float_string( "", 1/(spec_yval/systemratio), revy_unit ) ) ); 
          cprintf( out_file,"%10s", EV_NS( EVt_return_float_string("", 1/spec_yval, revy_unit ) ));
          cprintf( out_file,"%10s", EV_NS( EVt_return_float_string( "", 1/( (spec_yval/systemratio)*interfaceratio ) , revy_unit ) ) );
        }
      }
      else 
        cprintf( out_file,"%s", EV_NS( EVt_return_float_string( "", spec_yval , dispy_unit ) ) );
   
      cprintf( out_file, "\n" );
   }
   if( checkmodestring && validratio  && ( RunTime.ResetPressed() == false ) )
     cprintf( out_file, " %s""%s""%s""%-8s""%s""%-8s""%s""%-8s\n", EV_NS( empty_string ), "          ","  ", "CPU","  ", (const char*)sysfooter, "  ", (const char*)memfooter  );
   
   Setup_param.Restore(false);
   thread.SetBlockNumber(-1); //SPR
   for( int pat_num = start_row; pat_num <= stop_row; pat_num++ ) 
      point_char[pat_num][xypoint] = '\0';

   print_pattern_hypershmootalogs( point_char, vol_char, start_row, stop_row, num_xpoints, num_ypoints, start_yval,resolution_y, dispx_unit, dispy_unit, xparambuf, yparambuf, test_pins, PatLoc, NumPatLoc, out_file, Outputformat, Multiplier, checkmodestring, validratio, systemratio, interfaceratio, sysfooter, memfooter, site  );    

   

   if( PatLoc != NULL ) {    
     for(  int ii = 0; ii < stop_row + 1; ii++ ){
       for( int kk = 0; kk < NumPatLoc[ii] ; kk++ ) { 
          if( ( PatLoc[ii][kk].PinBuff ) != NULL  ){
            delete[] PatLoc[ii][kk].PinBuff ;// Delete PinBuff of each structure
            PatLoc[ii][kk].PinBuff = NULL;
          }
          if( ( PatLoc[ii][kk].BadPinBuff ) != NULL  ){
            delete[] PatLoc[ii][kk].BadPinBuff ;// Delete BadPinBuff of each structure
            PatLoc[ii][kk].BadPinBuff = NULL;
          }

       }
       if( PatLoc[ii]  != NULL ){
	 delete[] PatLoc[ii]; //An array of structures for each pattern
         PatLoc[ii] = NULL;
       }
     }
   }
   delete[] PatLoc;
   PatLoc = NULL;
   
   delete[] NumPatLoc;
   NumPatLoc = NULL;
   
   delete[] empty_string;
   empty_string = NULL;
   
   
   return;    
}


//##########################EVt_run_TIHyperShmoo###########################                                                                    
//#                                                                       #
//# Runs shmoo plot for all selected patterns at each point of            #
//#  X-axis & Y -axis and displays to the output                          #
//#                                                                       #
//#########################################################################

void EVt_run_TIHyperShmoo( char** point_char, char** vol_char, PatternBurst thread, int active_thread, int start_row, int stop_row, Axis x_axis, int num_xpoints,
StringS& x_unit, Axis y_axis, int num_ypoints, FloatS start_yval, FloatS resolution_y, StringS& y_unit, Search& Search_param, Search& Setup_param,  PinML& test_pins, FILE* out_file, FloatS Multiplier, bool checkmodestring, SITE site )
{ 
   if( RunTime.ResetPressed() )
     return;

   int xypoint = 0;
   double spec_yval = 0.0;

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

   char dispx_unit[10], dispy_unit[10];
   dispx_unit[0] = '\0';
   dispy_unit[0] = '\0';
   strcpy( dispx_unit, x_unit );
   strcpy( dispy_unit, y_unit );
   const char* revy_unit  =  strcmp( dispy_unit, "s" ) ? "s": "Hz";

   char xparambuf[256] = "";
   char yparambuf[256] = "";

   char xparamname[256] = "";
   char yparamname[256] = "";
   
   strcpy( xparamname , EV_NS((x_axis.GetParameter(0,0)).GetName()) );
   strcpy( yparamname , EV_NS((y_axis.GetParameter(0,0)).GetName()) );

   sprintf( xparambuf, "Parameter:%s%s%s ", "\"", xparamname, "\"" );   
   sprintf( yparambuf, "Parameter:%s%s%s ", "\"", yparamname, "\"" );

   char *empty_string = new char[num_xpoints + 2];
   memset( empty_string, ' ' , num_xpoints + 1 );
   empty_string[num_xpoints + 1] = '\0';
  
   cprintf( out_file, "\n Thread composite shmoo data for all pattern rows:\n\n" );
   bool xflag = false;
   
   for( int jj = 0; jj < 10; jj++ ) {
      if( strspn( vol_char[jj]," " ) != num_xpoints + 1 ) {
      cprintf( out_file, " " );
      cprintf( out_file, "%s", vol_char[jj] );
      if( !xflag ){
        cprintf( out_file, " %s", EV_NS( xparambuf ) );
        xflag = true;
      }
      if( ( jj == 8 ) && !strcmp( dispx_unit, "" ) ) {
        cprintf( out_file,"\n" );
        break;
      }
      
      cprintf( out_file,"\n" );
      }
      else
        continue;
   }
   
   cprintf( out_file, " %s"" %s\n", EV_NS( empty_string ), EV_NS( yparambuf ) );

   for( int search_ycounter = 0; search_ycounter <= num_ypoints; search_ycounter++ ) { 
      cprintf( out_file, " " ); 
      Setup_param.ExecuteStep(search_ycounter);
      for( int search_xcounter = 0; search_xcounter <= num_xpoints; search_xcounter++ ) {
         Search_param.ExecuteStep(search_xcounter);
         bool PassFlag = true;
         for( int pat_num = start_row; pat_num <= stop_row; pat_num++ ) {
            if( RunTime.ResetPressed() )
               break ;
	    thread.SetBlockNumber(pat_num);
	    TMResultM Res = DIGITAL.TestPattern(thread.GetName());
	    if (Res[site] == TM_PASS){  
	      point_char[pat_num][xypoint] = '*'; 
            }
            else {
               PassFlag = false;
               point_char[pat_num][xypoint] = '.';
            }
	 }
         if( RunTime.ResetPressed() )
           break;
         xypoint++;
         if( PassFlag )
           cprintf( out_file, "*" );
         else 
           cprintf( out_file, "." );
      }
      Search_param.Restore(false);
      if( RunTime.ResetPressed() )
         break ;
      spec_yval = start_yval + resolution_y * search_ycounter;
      if( !strcmp( dispy_unit, "s" ) ) {
        cprintf( out_file,"%s", EV_NS( EVt_return_float_string( "", spec_yval , dispy_unit ) ) );
        if( !checkmodestring )
          cprintf( out_file,"%s""%13s","(", EV_NS( EVt_return_float_string( " )", (1/spec_yval) * Multiplier, revy_unit ) ) );
        else if( validratio ){
          cprintf( out_file,"%10s", EV_NS( EVt_return_float_string( "", 1/(spec_yval/systemratio), revy_unit ) ) ); 
          cprintf( out_file,"%10s", EV_NS( EVt_return_float_string("", 1/spec_yval, revy_unit ) ));
          cprintf( out_file,"%10s", EV_NS( EVt_return_float_string( "", 1/( (spec_yval/systemratio)*interfaceratio ) , revy_unit ) ) );
        }
      }
      else 
        cprintf( out_file,"%s", EV_NS( EVt_return_float_string( "", spec_yval , dispy_unit ) ) );
      cprintf( out_file, "\n" );
   }
   if( checkmodestring && validratio && ( RunTime.ResetPressed() == false) )
     cprintf( out_file, " %s""%s""%s""%-8s""%s""%-8s""%s""%-8s\n", EV_NS( empty_string ), "          ","  ", "CPU","  ", (const char*)sysfooter, "  ", (const char*)memfooter  );

   Setup_param.Restore(false);
   thread.SetBlockNumber(-1); //SPR
   for( int pat_num = start_row; pat_num <= stop_row; pat_num++ ) 
      point_char[pat_num][xypoint] = '\0';
     
   print_pattern_hypershmoos( point_char, vol_char, start_row, stop_row, num_xpoints, num_ypoints, start_yval,resolution_y, dispx_unit, dispy_unit, xparambuf, yparambuf, test_pins, out_file, Multiplier, checkmodestring, validratio, systemratio, interfaceratio, sysfooter, memfooter, site  );
   
   delete[] empty_string;
   empty_string = NULL;

   return; 
 
}

//##########################EVt_run_TIShmootalog_thread####################                                                                    
//#                                                                       #
//# Runs shmootalog plot for entire thread  at each point of              #
//#  X-axis & Y-axis and displays to the output                           #
//#                                                                       #
//#########################################################################

void EVt_run_TIShmootalog_thread( char** vol_char, PatternBurst thread, int active_thread, int start_row, int stop_row, Axis x_axis,int num_xpoints, StringS& x_unit, Axis y_axis, int num_ypoints, FloatS start_yval, FloatS resolution_y, StringS& y_unit, Search& Search_param, Search& Setup_param, PinML& test_pins, FILE* out_file, EnumS<Output_format> Outputformat, FloatS Multiplier, bool checkmodestring, SITE site )
{
   if( RunTime.ResetPressed() )
       return;
   ev_PatLocTable* PatLoc = NULL;
   PatLoc = new ev_PatLocTable[EVt_MAX_PAT_LOCS]; //Allocate an array of 88 structures

   int NumPatLoc = 0;
   int xypoint = 0;
   double spec_yval = 0.0;

   int systemratio = 1;
   int interfaceratio = 1;
   bool validratio = false; 
   bool firstmodestring = true;
   StringS modestr;
   StringS sysfooter;
   StringS memfooter;
   DigitalBurstModes BurstMode;
   BurstMode.ExecMode = DIGITAL_EXEC_STOP_ON_FAIL;
   BurstMode.CollectMode = DIGITAL_COLLECT_PIN_FAILS; //OR DIGITAL_COLLECT_ALL_PINS 
   BurstMode.CollectSize = 1;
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

   char dispx_unit[10], dispy_unit[10];
   dispx_unit[0] = '\0';
   dispy_unit[0] = '\0';
   strcpy( dispx_unit, x_unit );
   strcpy( dispy_unit, y_unit );
   const char* revy_unit  =  strcmp( dispy_unit, "s" ) ? "s": "Hz";
   
   char xparambuf[256] = "";
   char yparambuf[256] = "";

   char xparamname[256] = "";
   char yparamname[256] = "";
   
   strcpy( xparamname , EV_NS((x_axis.GetParameter(0,0)).GetName()) );
   strcpy( yparamname , EV_NS((y_axis.GetParameter(0,0)).GetName()) );

   sprintf( xparambuf, "Parameter:%s%s%s ", "\"", xparamname , "\"" );   
   sprintf( yparambuf, "Parameter:%s%s%s ", "\"", yparamname , "\"" );
   
   char *empty_string = new char[num_xpoints + 2];
   memset( empty_string, ' ' , num_xpoints + 1);
   empty_string[num_xpoints + 1] = '\0'; 

   cprintf( out_file, "\n Shmootalog Plot for Thread Object:%-s\n", EV_NS( (const char*)thread.GetName() ) );
  
   StringS pinname_txt = test_pins.GetText();
   IntS pos = pinname_txt.Find("=");
   StringS pinname = pinname_txt.Substring( pos+1, pinname_txt.Length() - pos );
   
   if( test_pins.Valid() ){
     cprintf( out_file, " Pins:%-s\n\n", (const char*)pinname );
   }

   bool xflag = false;
   
   for( int jj = 0; jj < 10; jj++ ) {
      if( strspn( vol_char[jj]," " ) != num_xpoints + 1 ) {
      cprintf( out_file, " " );
      cprintf( out_file, "%s", vol_char[jj] );
      if( !xflag ){
        cprintf( out_file, " %s", EV_NS( xparambuf ) );
        xflag = true;
      }
      if( ( jj == 8 ) && !strcmp( dispx_unit, "" ) ) {
        cprintf( out_file,"\n" );
        break;
      }
      
      cprintf( out_file,"\n" );
      }
      else
        continue;
   }
   
   cprintf( out_file, " %s"" %s\n", EV_NS( empty_string ), EV_NS( yparambuf ) );

   for( int search_ycounter = 0; search_ycounter <= num_ypoints; search_ycounter++ ) { 
      cprintf( out_file, " " ); 
      Setup_param.ExecuteStep( search_ycounter);
      for( int search_xcounter = 0; search_xcounter <= num_xpoints; search_xcounter++ ) {
         Search_param.ExecuteStep(search_xcounter);
	 TMResultM Res = DIGITAL.TestPattern(thread.GetName(), BurstMode, false);
	 if (Res[site] == TM_PASS){  
           cprintf( out_file, "*" ); 
         }        
         else {
           DigitalPatternInfoStruct PatternInfo = DIGITAL.GetPatternInfo();
           DigitalPatternPinStruct PinInfo = DIGITAL.GetPatternPinInfo();
           if( Outputformat == 0 || Outputformat == 2 ) 
	     cprintf( out_file, "%c", ev_ProcessPatLoc( PatternInfo, PinInfo, site, PatLoc, NumPatLoc, test_pins ) );
	   else
	     cprintf( out_file, "%c", ev_ProcessPatLoc_PinsOnly( PatternInfo, PinInfo, site, PatLoc, NumPatLoc, test_pins ) );
         }
         if( RunTime.ResetPressed() )
           break;
      }
      Search_param.Restore(false); 
      if( RunTime.ResetPressed() )
          break;
      spec_yval = start_yval + resolution_y * search_ycounter;
      if( !strcmp( dispy_unit, "s" ) ) {
        cprintf( out_file,"%s", EV_NS( EVt_return_float_string( "", spec_yval , dispy_unit ) ) );
        if( !checkmodestring )
          cprintf( out_file,"%s""%13s","(", EV_NS( EVt_return_float_string( " )", (1/spec_yval) * Multiplier, revy_unit ) ) );
        else if( validratio ){
          cprintf( out_file,"%10s", EV_NS( EVt_return_float_string( "", 1/(spec_yval/systemratio), revy_unit ) ) ); 
          cprintf( out_file,"%10s", EV_NS( EVt_return_float_string("", 1/spec_yval, revy_unit ) ));
          cprintf( out_file,"%10s", EV_NS( EVt_return_float_string( "", 1/( (spec_yval/systemratio)*interfaceratio ) , revy_unit ) ) );
        }
      }
      else 
        cprintf( out_file,"%s", EV_NS( EVt_return_float_string( "", spec_yval , dispy_unit ) ) );
      cprintf( out_file, "\n" );
   }
   if( checkmodestring && validratio && ( RunTime.ResetPressed() == false ) )
     cprintf( out_file, " %s""%s""%s""%-8s""%s""%-8s""%s""%-8s\n", EV_NS( empty_string ), "          ","  ", "CPU","  ", (const char*)sysfooter, "  ", (const char*)memfooter  );

   cprintf ( out_file, "\n" );
   Setup_param.Restore(false);

   if( ( RunTime.ResetPressed() == false ) && NumPatLoc > 0 ){
     if( Outputformat == 0 || Outputformat == 2 ) {
       cprintf( out_file, "%s" "%-3s  ""%-6s  ""%-8s  ""%-60s\n"," ","Loc","Points","Count","Offset");
       cprintf( out_file, "%s" "%-3s  ""%-6s  ""%-8s  ""%-60s\n"," ","---","------","-----","------");
       for( int ii = 0; ii < NumPatLoc; ii++ ) {
          if( RunTime.ResetPressed() )
            break;
	  StringS PatOffStr;
	  IO.Print(PatOffStr, "%s+%d", PatLoc[ii].SourceFile, (IntS)PatLoc[ii].Offset); 
	  cprintf ( out_file,"%s""%c%c%c  ""%-6d  ""%-8d  ""%c%-s%c\n"," ", '\'', fail_chars[ii] , '\'', PatLoc[ii].NumHits, PatLoc[ii].Count, '\"',  (const char*)PatOffStr , '\"' );
	  if( Outputformat == 0 ) {
	    displaypins( PatLoc[ii].PinBuff, out_file );
            if( PatLoc[ii].FoundBadChannel == true )
               displaypins( PatLoc[ii].BadPinBuff, out_file, PatLoc[ii].FoundBadChannel );
          }
          cprintf( out_file, "\n" );
       }
       cprintf ( out_file, "\n" );
     }
     else {
       cprintf( out_file, "%s" "%-3s  ""%-6s\n"," ","Loc","Points" );
       cprintf( out_file, "%s" "%-3s  ""%-6s\n"," ","---","------" );
       for( int ii = 0; ii < NumPatLoc; ii++ ) {
          if( RunTime.ResetPressed() )
            break;
	  cprintf ( out_file,"%s""%c%c%c  ""%-6d\n"," ", '\'', fail_chars[ii] , '\'', PatLoc[ii].NumHits );
	  displaypins( PatLoc[ii].PinBuff, out_file );
          if( PatLoc[ii].FoundBadChannel == true )
            displaypins( PatLoc[ii].BadPinBuff, out_file, PatLoc[ii].FoundBadChannel );
          cprintf( out_file, "\n" );
       }
       cprintf ( out_file, "\n" );
     }
   }
   if( PatLoc != NULL ){    
       for( int kk = 0; kk < NumPatLoc ; kk++ ) { 
          if( ( PatLoc[kk].PinBuff ) != NULL  ){
            delete[] PatLoc[kk].PinBuff ;// Delete PinBuff of each structure
            PatLoc[kk].PinBuff = NULL;
          }
          if( ( PatLoc[kk].BadPinBuff ) != NULL  ){
            delete[] PatLoc[kk].BadPinBuff ;// Delete BadPinBuff of each structure
            PatLoc[kk].BadPinBuff = NULL;
          }

       }
       delete[] PatLoc; //An array of structures for thread
       PatLoc = NULL;
   }
   
   delete[] empty_string;
   empty_string = NULL;
   
   return;    
     
}

//##########################EVt_run_TIShmootalog###########################                                                                    
//#                                                                       #
//# Runs shmootalog  plot for the selected pattern row at each point of   #
//#  X-axis & Y-axis   and displays to output                             #
//#                                                                       #
//#########################################################################

void EVt_run_TIShmootalog( char** vol_char, PatternBurst thread, int active_thread, int start_row, Axis x_axis,int num_xpoints, StringS& x_unit, Axis y_axis, int num_ypoints, FloatS start_yval, FloatS resolution_y, StringS& y_unit, Search& Search_param, Search& Setup_param, PinML& test_pins, FILE* out_file, EnumS<Output_format> Outputformat, FloatS Multiplier, bool checkmodestring, SITE site )
{
   if( RunTime.ResetPressed() )
     return;
   ev_PatLocTable* PatLoc = NULL;
   PatLoc = new ev_PatLocTable[EVt_MAX_PAT_LOCS]; //Allocate an array of 88 structures
      
   int NumPatLoc = 0;
   int xypoint = 0;
   double spec_yval = 0.0;
   int pat_num = start_row;
   char dispx_unit[10], dispy_unit[10];
   dispx_unit[0] = '\0';
   dispy_unit[0] = '\0';
   strcpy( dispx_unit, x_unit );
   strcpy( dispy_unit, y_unit );
   const char* revy_unit  =  strcmp( dispy_unit, "s" ) ? "s": "Hz";

   char xparambuf[256] = "";
   char yparambuf[256] = "";

   char xparamname[256] = "";
   char yparamname[256] = "";
   
   strcpy( xparamname , EV_NS((x_axis.GetParameter(0,0)).GetName()) );
   strcpy( yparamname , EV_NS((y_axis.GetParameter(0,0)).GetName()) );

   int systemratio = 1; 
   int interfaceratio = 1;
   bool validratio = false;
   StringS modestr;
   StringS sysfooter;
   StringS memfooter;
   DigitalBurstModes BurstMode;
   BurstMode.ExecMode = DIGITAL_EXEC_STOP_ON_FAIL;
   BurstMode.CollectMode = DIGITAL_COLLECT_PIN_FAILS; //OR DIGITAL_COLLECT_ALL_PINS 
   BurstMode.CollectSize = 1;

   sprintf( xparambuf, "Parameter:%s%s%s ", "\"", xparamname , "\"" );   
   sprintf( yparambuf, "Parameter:%s%s%s ", "\"", yparamname , "\"" );
   
   StringS PatName;
   EVt_getpatname( pat_num, site, PatName );
   if( checkmodestring )
     EVt_getbusratios( PatName, systemratio , interfaceratio, validratio, modestr, sysfooter, memfooter );
   
   char *empty_string = new char[num_xpoints + 2];
   memset( empty_string, ' ' , num_xpoints + 1);
   empty_string[num_xpoints + 1] = '\0';

   cprintf( out_file, "\n Shmootalog Plot for Pattern Object:%-s\n", EV_NS( (const char*)PatName ) );

   StringS pinname_txt = test_pins.GetText();
   IntS pos = pinname_txt.Find("=");
   StringS pinname = pinname_txt.Substring( pos+1, pinname_txt.Length() - pos );
   
   if( test_pins.Valid() ){
     cprintf( out_file, " Pins:%-s\n\n", (const char*)pinname );
   }
   bool xflag = false;

   for( int jj = 0; jj < 10; jj++ ) {
      if( strspn( vol_char[jj]," " ) != num_xpoints + 1 ) {
      cprintf( out_file, " " );
      cprintf( out_file, "%s", vol_char[jj] );
      if( !xflag ){
        cprintf( out_file, " %s", EV_NS( xparambuf ) );
        xflag = true;
      }
      if( ( jj == 8 ) && !strcmp( dispx_unit, "" ) ) {
        cprintf( out_file,"\n" );
        break;
      }
      
      cprintf( out_file,"\n" );
      }
      else
        continue;
   }
   
   cprintf( out_file, " %s"" %s\n", EV_NS( empty_string ), EV_NS( yparambuf ) );
   
   for( int search_ycounter = 0; search_ycounter <= num_ypoints; search_ycounter++ ) { 
      cprintf( out_file, " " ); 
      Setup_param.ExecuteStep(search_ycounter);
      for( int search_xcounter = 0; search_xcounter <= num_xpoints; search_xcounter++ ) {
         Search_param.ExecuteStep(search_xcounter);
	 thread.SetBlockNumber(pat_num); // was pat_num
	 TMResultM Res = DIGITAL.TestPattern(thread.GetName(), BurstMode, false);
	 if (Res[site] == TM_PASS){ 
           cprintf( out_file, "*" ); 
         }        
         else {
           DigitalPatternInfoStruct PatternInfo = DIGITAL.GetPatternInfo();
           DigitalPatternPinStruct PinInfo = DIGITAL.GetPatternPinInfo();
           if( Outputformat == 0 || Outputformat == 2 ) 
	     cprintf( out_file, "%c", ev_ProcessPatLoc( PatternInfo, PinInfo, site, PatLoc, NumPatLoc, test_pins ) );
	   else
	     cprintf( out_file, "%c", ev_ProcessPatLoc_PinsOnly( PatternInfo, PinInfo, site, PatLoc, NumPatLoc, test_pins ) );
         }
         if( RunTime.ResetPressed() )
           break;
      }
      Search_param.Restore(false);
      if( RunTime.ResetPressed() )
          break;
      spec_yval = start_yval + resolution_y * search_ycounter;
      if( !strcmp( dispy_unit, "s" ) ) {
        cprintf( out_file,"%s", EV_NS( EVt_return_float_string( "", spec_yval , dispy_unit ) ) );
        if( !checkmodestring )
          cprintf( out_file,"%s""%13s","(", EV_NS( EVt_return_float_string( " )", (1/spec_yval) * Multiplier, revy_unit ) ) );
        else if( validratio ){
          cprintf( out_file,"%10s", EV_NS( EVt_return_float_string( "", 1/(spec_yval/systemratio), revy_unit ) ) ); 
          cprintf( out_file,"%10s", EV_NS( EVt_return_float_string("", 1/spec_yval, revy_unit ) ));
          cprintf( out_file,"%10s", EV_NS( EVt_return_float_string( "", 1/( (spec_yval/systemratio)*interfaceratio ) , revy_unit ) ) );
        }
      }
      else 
        cprintf( out_file,"%s", EV_NS( EVt_return_float_string( "", spec_yval , dispy_unit ) ) );
      cprintf( out_file, "\n" );
   }
   if( checkmodestring && validratio && ( RunTime.ResetPressed() == false ) )
     cprintf( out_file, " %s""%s""%s""%-8s""%s""%-8s""%s""%-8s\n", EV_NS( empty_string ), "          ","  ", "CPU","  ", (const char*)sysfooter, "  ", (const char*)memfooter  );

   cprintf ( out_file, "\n" );
   Setup_param.Restore(false);
   thread.SetBlockNumber(-1); //SPR
   if( ( RunTime.ResetPressed() == false ) && NumPatLoc > 0 ){
     if( Outputformat == 0 || Outputformat == 2 ) {
       cprintf( out_file, "%s" "%-3s  ""%-6s  ""%-8s  ""%-60s\n"," ","Loc","Points","Count","Offset" );
       cprintf( out_file, "%s" "%-3s  ""%-6s  ""%-8s  ""%-60s\n"," ","---","------","-----","------" );
       for( int ii = 0; ii < NumPatLoc; ii++ ) {
          if( RunTime.ResetPressed() )
            break;
	  StringS PatOffStr;
	  IO.Print(PatOffStr, "%s+%d", PatLoc[ii].SourceFile, (IntS)PatLoc[ii].Offset); 
	  cprintf( out_file,"%s""%c%c%c  ""%-6d  ""%-8d  ""%c%-s%c\n"," ", '\'', fail_chars[ii] ,'\'', PatLoc[ii].NumHits, PatLoc[ii].Count,  '\"', (const char*)PatOffStr, '\"');
	  if( Outputformat == 0 ) {
	    displaypins( PatLoc[ii].PinBuff, out_file );
            if( PatLoc[ii].FoundBadChannel == true )
               displaypins( PatLoc[ii].BadPinBuff, out_file, PatLoc[ii].FoundBadChannel );
            
          }
          cprintf( out_file, "\n" );
       }
       cprintf ( out_file, "\n" );
     }
     else {
       cprintf( out_file, "%s" "%-3s  ""%-6s\n"," ","Loc","Points" );
       cprintf( out_file, "%s" "%-3s  ""%-6s\n"," ","---","------" );
       for( int ii = 0; ii < NumPatLoc; ii++ ) {
          if( RunTime.ResetPressed() )
            break;
	  cprintf ( out_file,"%s""%c%c%c  ""%-6d\n"," ", '\'', fail_chars[ii] , '\'', PatLoc[ii].NumHits);
	  displaypins( PatLoc[ii].PinBuff, out_file );
          if( PatLoc[ii].FoundBadChannel == true )
            displaypins( PatLoc[ii].BadPinBuff, out_file, PatLoc[ii].FoundBadChannel );
          cprintf( out_file, "\n" );
       }
       cprintf ( out_file, "\n" );
     }
   }

   if( PatLoc != NULL ){    
       for( int kk = 0; kk < NumPatLoc ; kk++ ) { 
          if( ( PatLoc[kk].PinBuff ) != NULL  ){
            delete[] PatLoc[kk].PinBuff ;// Delete PinBuff of each structure
            PatLoc[kk].PinBuff = NULL;
          }
          if( ( PatLoc[kk].BadPinBuff ) != NULL  ){
            delete[] PatLoc[kk].BadPinBuff ;// Delete PinBuff of each structure
            PatLoc[kk].BadPinBuff = NULL;
          }

       }
       delete[] PatLoc; //An array of structures for Pattern
       PatLoc = NULL;
   }

   delete[] empty_string;
   empty_string = NULL;
   
   return;    
 
}

//##########################EVt_run_TIShmoo_thread#########################                                                                     
//#                                                                       #
//# Runs shmoo plot for entire thread at each point of                    #
//#  X-axis & Y-axis  and displays to the output                          #
//#                                                                       #
//#########################################################################

void EVt_run_TIShmoo_thread ( char** vol_char, PatternBurst thread, int active_thread, int start_row, int stop_row, Axis x_axis,int num_xpoints, StringS& x_unit,
Axis y_axis, int num_ypoints, FloatS start_yval, FloatS resolution_y, StringS& y_unit, Search& Search_param, Search& Setup_param,  PinML& test_pins, FILE* out_file, FloatS Multiplier, bool checkmodestring, SITE site )
{
   if( RunTime.ResetPressed() )
     return;

   double spec_yval = 0.0;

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

   char dispx_unit[10], dispy_unit[10];
   dispx_unit[0] = '\0';
   dispy_unit[0] = '\0';
   strcpy( dispx_unit, (const char*)x_unit);
   strcpy( dispy_unit, (const char*)y_unit);
   const char* revy_unit  =  strcmp( dispy_unit, "s" ) ? "s": "Hz";

   char xparambuf[256] = "";
   char yparambuf[256] = "";
   char xparamname[256] = "";
   char yparamname[256] = "";
   
   strcpy( xparamname , EV_NS((x_axis.GetParameter(0,0)).GetName()) );
   strcpy( yparamname , EV_NS((y_axis.GetParameter(0,0)).GetName()) );
   
   sprintf( xparambuf, "Parameter:%s%s%s ", "\"", xparamname , "\"" );
   sprintf( yparambuf, "Parameter:%s%s%s ", "\"", yparamname , "\"" );
   
   char *empty_string = new char[num_xpoints + 2];
   memset( empty_string, ' ' , num_xpoints + 1 );
   empty_string[num_xpoints + 1] = '\0';

   cprintf( out_file, "\n Shmoo Plot for Thread Object:%-s\n", EV_NS( (const char*)thread.GetName() ) );
   
   StringS pinname_txt = test_pins.GetText();
   IntS pos = pinname_txt.Find("=");
   StringS pinname = pinname_txt.Substring( pos+1, pinname_txt.Length() - pos );
   
   if( test_pins.Valid() ){
     cprintf( out_file, " Pins:%-s\n\n", (const char*)pinname );
   }
  
   bool xflag = false;

   for( int jj = 0; jj < 10; jj++ ) {
      if( strspn( vol_char[jj]," ") != num_xpoints + 1 ) {
      cprintf( out_file, " " );
      cprintf( out_file, "%s", vol_char[jj] );
      if( !xflag ){
        cprintf( out_file, " %s", EV_NS( xparambuf ) );
        xflag = true;
      }
      if( ( jj == 8 ) && !strcmp( dispx_unit, "" ) ) {
        cprintf( out_file,"\n" );
        break;
      }
      
      cprintf( out_file,"\n" );
      }
      else
        continue;
   }
   
   cprintf( out_file, " %s"" %s\n", EV_NS( empty_string ), EV_NS( yparambuf ) );
   
   for( int search_ycounter = 0; search_ycounter <= num_ypoints; search_ycounter++ ) { 
      cprintf( out_file, " " ); 
      Setup_param.ExecuteStep(search_ycounter);
      for( int search_xcounter = 0; search_xcounter <= num_xpoints; search_xcounter++ ) {
         Search_param.ExecuteStep(search_xcounter);
	 TMResultM Res = DIGITAL.TestPattern(thread.GetName());
	 if (Res[site] == TM_PASS)  
             cprintf( out_file, "*" );         
         else 
	     cprintf( out_file, "." );
         if( RunTime.ResetPressed() )
           break;
      }
      Search_param.Restore(false);
      if( RunTime.ResetPressed() )
           break; 
      spec_yval = start_yval + resolution_y * search_ycounter;
      if( !strcmp( dispy_unit, "s" ) ) {
        cprintf( out_file,"%s", EV_NS( EVt_return_float_string( "", spec_yval , dispy_unit ) ) );
        if( !checkmodestring )
          cprintf( out_file,"%s""%13s","(", EV_NS( EVt_return_float_string( " )", (1/spec_yval) * Multiplier, revy_unit ) ) );
        else if( validratio ){
          cprintf( out_file,"%10s", EV_NS( EVt_return_float_string( "", 1/(spec_yval/systemratio), revy_unit ) ) ); 
          cprintf( out_file,"%10s", EV_NS( EVt_return_float_string("", 1/spec_yval, revy_unit ) ));
          cprintf( out_file,"%10s", EV_NS( EVt_return_float_string( "", 1/( (spec_yval/systemratio)*interfaceratio ) , revy_unit ) ) );
        }
      }
      else 
        cprintf( out_file,"%s", EV_NS( EVt_return_float_string( "", spec_yval , dispy_unit ) ) );
      cprintf( out_file, "\n" );
   }
   if( checkmodestring && validratio && ( RunTime.ResetPressed() == false ) )
     cprintf( out_file, " %s""%s""%s""%-8s""%s""%-8s""%s""%-8s\n", EV_NS( empty_string ), "          ","  ", "CPU","  ", (const char*)sysfooter, "  ", (const char*)memfooter  );

   Setup_param.Restore(false);
   
   delete[] empty_string;
   empty_string = NULL;

   return;
  
}


//##########################EVt_run_TIShmoo################################                                                                     
//#                                                                       #
//# Runs shmoo plot for the selected  pattern row at each point of        #
//#  X-axis & Y-axis and displays to the output                           #
//#                                                                       #
//#########################################################################

void EVt_run_TIShmoo( char** vol_char, PatternBurst thread, int active_thread, int start_row, Axis x_axis,int num_xpoints, StringS& x_unit, Axis y_axis, int num_ypoints, FloatS start_yval, FloatS resolution_y, StringS& y_unit, Search& Search_param, Search& Setup_param,  PinML& test_pins, FILE* out_file, FloatS Multiplier, bool checkmodestring, SITE site )
{
   if( RunTime.ResetPressed() )
       return ;

   double spec_yval = 0.0;
  
   int systemratio = 1;
   int interfaceratio = 1;
   bool validratio = false;
   StringS modestr;
   StringS sysfooter;
   StringS memfooter;
   
   char dispx_unit[10], dispy_unit[10];
   dispx_unit[0] = '\0';
   dispy_unit[0] = '\0';
   strcpy( dispx_unit, (const char*)x_unit );
   strcpy( dispy_unit, (const char*)y_unit );
   const char* revy_unit  =  strcmp( dispy_unit, "s" ) ? "s": "Hz";

   char xparambuf[256] = "";
   char yparambuf[256] = "";

   char xparamname[256] = "";
   char yparamname[256] = "";
   
   strcpy( xparamname , EV_NS((x_axis.GetParameter(0,0)).GetName()) );
   strcpy( yparamname , EV_NS((y_axis.GetParameter(0,0)).GetName()) );

   sprintf( xparambuf, "Parameter:%s%s%s ", "\"", xparamname , "\"" );   
   sprintf( yparambuf, "Parameter:%s%s%s ", "\"", yparamname , "\"" );
   
   StringS PatName;
   EVt_getpatname( start_row, site, PatName );
   if( checkmodestring )
     EVt_getbusratios( PatName, systemratio , interfaceratio, validratio, modestr, sysfooter, memfooter );
   
   char *empty_string = new char[num_xpoints + 2];
   memset( empty_string, ' ' , num_xpoints + 1 );
   empty_string[num_xpoints + 1] = '\0';

   cprintf( out_file, "\n Shmoo Plot for Pattern Object:%-s\n", EV_NS( (const char*)PatName ) );

   StringS pinname_txt = test_pins.GetText();
   IntS pos = pinname_txt.Find("=");
   StringS pinname = pinname_txt.Substring( pos+1, pinname_txt.Length() - pos );
   
   if( test_pins.Valid() ){
     cprintf( out_file, " Pins:%-s\n\n", (const char*)pinname );
   }
  
   bool xflag = false;

   for( int jj = 0; jj < 10; jj++ ) {
      if( strspn( vol_char[jj]," ") != num_xpoints + 1 ) {
      cprintf( out_file, " " );
      cprintf( out_file, "%s", vol_char[jj] );
      if( !xflag ){
        cprintf( out_file, " %s", EV_NS( xparambuf ) );
        xflag = true;
      }
      if( ( jj == 8 ) && !strcmp( dispx_unit, "" ) ) {
        cprintf( out_file,"\n" );
        break;
      }
      
      cprintf( out_file,"\n" );
      }
      else
        continue;
   }
   
   cprintf( out_file, " %s"" %s\n", EV_NS( empty_string ), EV_NS( yparambuf ) );
   
   for( int search_ycounter = 0; search_ycounter <= num_ypoints; search_ycounter++ ) { 
      cprintf( out_file, " " ); 
      Setup_param.ExecuteStep(search_ycounter);
      for( int search_xcounter = 0; search_xcounter <= num_xpoints; search_xcounter++ ) {
         Search_param.ExecuteStep(search_xcounter);
	 thread.SetBlockNumber(start_row);//was start_row
	 TMResultM Res = DIGITAL.TestPattern(thread.GetName());
	 if (Res[site] == TM_PASS)  
	   cprintf( out_file, "*" );
         else 
	   cprintf( out_file, "." );
         if( RunTime.ResetPressed() )
           break;
      }
      Search_param.Restore(false);
      if( RunTime.ResetPressed() )
        break;
      spec_yval = start_yval + resolution_y * search_ycounter;
      if( !strcmp( dispy_unit, "s" ) ) {
        cprintf( out_file,"%s", EV_NS( EVt_return_float_string( "", spec_yval , dispy_unit ) ) );
        if( !checkmodestring )
          cprintf( out_file,"%s""%13s","(", EV_NS( EVt_return_float_string( " )", (1/spec_yval) * Multiplier, revy_unit ) ) );
        else if( validratio ){
          cprintf( out_file,"%10s", EV_NS( EVt_return_float_string( "", 1/(spec_yval/systemratio), revy_unit ) ) ); 
          cprintf( out_file,"%10s", EV_NS( EVt_return_float_string("", 1/spec_yval, revy_unit ) ));
          cprintf( out_file,"%10s", EV_NS( EVt_return_float_string( "", 1/( (spec_yval/systemratio)*interfaceratio ) , revy_unit ) ) );
        }
      }
      else 
        cprintf( out_file,"%s", EV_NS( EVt_return_float_string( "", spec_yval , dispy_unit ) ) );
      cprintf( out_file, "\n" );
   }
   if( checkmodestring && validratio && ( RunTime.ResetPressed() == false ) )
     cprintf( out_file, " %s""%s""%s""%-8s""%s""%-8s""%s""%-8s\n", EV_NS( empty_string ), "          ","  ", "CPU","  ", (const char*)sysfooter, "  ", (const char*)memfooter);
   Setup_param.Restore(false);
   thread.SetBlockNumber(-1); //SPR
   delete[] empty_string;
   empty_string = NULL;

   return;
}

//##########################TIHyperShmootalog_engine########################### 
//#                                                                            #
//# This function resolves all parameters and calls appropriate Shmoo routine  #
//# to run the shmoo/shmootalog/HyperShmoo/HyperShmootalog plot                #
//#                                                                            #
//##############################################################################

bool TIHyperShmootalog_engine( PinML test_pins, Axis x_axis, Axis y_axis, PatternBurst thread, int active_thread, int start_row, int stop_row, FILE* out_file, EnumS<Shmoo_mode> Shmoomode, EnumS<Output_format> Outputformat, bool Shmoothread, bool Shmootalogthread, FloatS Multiplier, SITE site )
{
   if( RunTime.ResetPressed() )
     return ( false );
   
   StringS x_unit = x_axis.GetUnits(0);         // parameter variance unit 
   StringS y_unit = y_axis.GetUnits(0);          // parameter variance unit
   int num_xpoints = x_axis.GetNumberOfSteps(); 
   int num_ypoints = y_axis.GetNumberOfSteps(); 
  
   FloatM start_xval      =  x_axis.GetStartValue( 0 );            // start value
   FloatM start_yval      =  y_axis.GetStartValue( 0 );            // start value
  
   FloatM stop_xval       = x_axis.GetStopValue( 0 );             // stop value
   FloatM stop_yval       = y_axis.GetStopValue( 0 );             // stop value
  
   FloatM resolution_x     = num_xpoints ? ( stop_xval - start_xval )/num_xpoints : stop_xval - start_xval;
   FloatM resolution_y     = num_ypoints ? ( stop_yval - start_yval )/num_ypoints : stop_yval - start_yval;
  
  
  
   PatternSetup Pattern_setup = RunTime.GetActivePatternSetup();
   
   char testbuffer[256] = "";
   sprintf( testbuffer, "%s/%s", EV_NS((const char*)RunTime.GetActiveTest().GetName()),EV_NS((const char*)RunTime.GetActiveTestBlockName()));
  
   char threadbuffer[256] = "";
   sprintf( threadbuffer, "%s/%s", EV_NS( (const char*)Pattern_setup.GetName() ), EV_NS( (const char*)Pattern_setup.GetActivePatternBurst().GetName() )  );
  
   char levelsname[256] = ""; 
  
   Test testobj = RunTime.GetActiveTest();
   int numentries = testobj.GetNumberOfEntryObjects();
   for( int jj = 0; jj < numentries ; jj++ ) {
      Object entryobj =  testobj.GetEntryObject(jj);
      if( entryobj != UTL_VOID && entryobj.GetType() == OBJ_LEVELS )
	 strcpy(levelsname,EV_NS( (const char*)entryobj.GetName() ));
   }   

   char xspecbuffer[256] = "";
   char yspecbuffer[256] = "";
   char xspecname[256] = "";
   char yspecname[256] = "";
   char xparamname[256] = "";
   char yparamname[256] = "";
   char xcatname[256] = "";
   char ycatname[256] = "";
   char xmaskname[256] = "";
   char ymaskname[256] = "";

   Parameter xparamobj = x_axis.GetParameter(0,0);
   if( xparamobj != UTL_VOID ){
     Spec xspecobj = xparamobj.GetSpec();
     if( xspecobj != UTL_VOID ) {
       strcpy( xspecname, EV_NS( (const char*)xspecobj.GetName() ) ) ;       
       SpecCategoryInfo xcat_info = xspecobj.GetActiveCategory();
       strcpy( xcatname , EV_NS( (const char*) xcat_info.Name ) );       
       Mask xmaskobj = xspecobj.GetActiveMask();
       strcpy( xmaskname , EV_NS( (const char*)xmaskobj.GetName() ));       
     }
   }   
   sprintf( xspecbuffer, "%s/%s/%s", xspecname, xcatname, xmaskname );
   
   Parameter yparamobj = y_axis.GetParameter(0,0);
   if( yparamobj != UTL_VOID ){
     Spec yspecobj = yparamobj.GetSpec();
     if( yspecobj != UTL_VOID ) {
       strcpy( yspecname, EV_NS( (const char*)yspecobj.GetName() ) ) ;       
       SpecCategoryInfo ycat_info = yspecobj.GetActiveCategory();
       strcpy( ycatname, EV_NS( (const char*) ycat_info.Name ) );       
       Mask ymaskobj = yspecobj.GetActiveMask();
       strcpy( ymaskname , EV_NS( (const char*)ymaskobj.GetName() ) );       
     }
   }   
   sprintf( yspecbuffer, "%s/%s/%s", yspecname, ycatname, ymaskname );
   
   cprintf( out_file, "\n******TIHyperShmootalog with the following parameters:\n\n" );
   
   cprintf( out_file, " X-axis Start value     :" "%-23s\n", EV_NS( EVt_return_float_string( "", start_xval[site], x_unit ) ) );    
   cprintf( out_file, " X-axis Stop value      :" "%-23s\n", EV_NS( EVt_return_float_string( "", stop_xval[site], x_unit ) ) );
   cprintf( out_file, " X-axis Resolution      :" "%-23s\n", EV_NS( EVt_return_float_string( "", fabs( resolution_x[site] ), x_unit ) ) );
   cprintf( out_file, " X-axis Specs           :" "  %-s\n", EV_NS( xspecbuffer ) );

   cprintf( out_file, " Y-axis Start value     :" "%-23s\n", EV_NS( EVt_return_float_string( "", start_yval[site], y_unit ) ) );    
   cprintf( out_file, " Y-axis Stop value      :" "%-23s\n", EV_NS( EVt_return_float_string( "", stop_yval[site], y_unit ) ) );
   cprintf( out_file, " Y-axis Resolution      :" "%-23s\n", EV_NS( EVt_return_float_string( "", fabs( resolution_y[site] ), y_unit ) ) );
   cprintf( out_file, " Y-axis Specs           :" "  %-s\n", EV_NS( yspecbuffer ) );
  
   cprintf( out_file, " Test/Column            :" "  %-s\n", EV_NS( testbuffer ) );
   cprintf( out_file, " PatternSequence/Thread :" "  %-s\n", EV_NS( threadbuffer ) );
   cprintf( out_file, " Levels                 :" "  %-s\n", EV_NS( levelsname ) );
  
   cprintf( out_file, " Test Site              :" "  %d\n\n", site );
  
   char  start_date_stamp[25] = "";
   time_t start_time = time( ( time_t * )0 );
   struct tm *sts = localtime( &start_time );
   strftime( start_date_stamp, sizeof( start_date_stamp ), "%a %b %d %T %Y", sts );
   cprintf( out_file, " Start Time:%s\n\n",start_date_stamp );
   
   bool checkmodestring = false;
   if( Multiplier == UTL_VOID ) {
     checkmodestring = true;
     Multiplier = 1;
   }                      
   
   
   
   Pattern_setup.SetActivePins(test_pins);  
  
   Search Search_param = Search::Create();  // this creates the local_search object and uses
                                         // the Search object creation service to initialize it.
   if (Search_param.Valid()) 
    Search_param.SetAxis(x_axis);

   Search Setup_param = Search::Create();  // this creates the local_search object and uses
                                         // the Search object creation service to initialize it.
   if (Setup_param.Valid()) 
    Setup_param.SetAxis(y_axis);
  
   int num_xypoints = ( num_ypoints + 1 ) * ( num_xpoints + 1 );
  
   char **vol_char = NULL; // Two dimensional array for X-axis header
   vol_char = new char* [10];    // Assumed x axis values wont take more than 9 characters
   int i;
   for( i = 0; i < 10; i++ ) {
      vol_char[i] = new char[num_xpoints + 2]; 
      memset( vol_char[i], 0 , num_xpoints + 2 );
   }
  
   char **point_char = NULL; // Two dimensional array for shmoo characters
   point_char = new char* [stop_row + 1];
   for( i = 0; i < stop_row + 1; i++ ) {
    point_char[i] = new char[num_xypoints + 1]; 
    memset( point_char[i], 0 , num_xypoints + 1 );
   }
 
   char vol_string[11] = "";
   
   for( int search_xcounter = 0; search_xcounter <= num_xpoints; search_xcounter++ ){

      strcpy( vol_string, EVt_return_float_string( "", start_xval[site] + resolution_x[site]*search_xcounter , x_unit ) ); 
      for( i = 0; i < 10; i++)
         vol_char[i][search_xcounter] = vol_string[i]; //copy each x axis point value to X-axis header 2D array
      
   } 
   
   
   switch( Shmoomode ) {
        case 0 : if( !Shmoothread )
		   EVt_run_TIShmoo( vol_char, thread, active_thread, start_row, x_axis, num_xpoints, x_unit, y_axis, num_ypoints, start_yval[site], resolution_y[site], y_unit, Search_param, Setup_param, test_pins, out_file, Multiplier,checkmodestring, site );
		 else
	           EVt_run_TIShmoo_thread( vol_char, thread, active_thread, start_row, stop_row, x_axis, num_xpoints, x_unit, y_axis, num_ypoints, start_yval[site], resolution_y[site], y_unit, Search_param, Setup_param, test_pins, out_file, Multiplier, checkmodestring, site );
		 break;
	case 1 : if( !Shmootalogthread )
                   EVt_run_TIShmootalog( vol_char, thread, active_thread, start_row, x_axis, num_xpoints, x_unit, y_axis, num_ypoints, start_yval[site], resolution_y[site], y_unit, Search_param, Setup_param, test_pins, out_file, Outputformat, Multiplier, checkmodestring, site );
		 else
	           EVt_run_TIShmootalog_thread( vol_char, thread, active_thread, start_row, stop_row, x_axis, num_xpoints, x_unit, y_axis, num_ypoints, start_yval[site], resolution_y[site], y_unit,Search_param, Setup_param, test_pins, out_file, Outputformat, Multiplier, checkmodestring, site );
		 break;
	case 2 : EVt_run_TIHyperShmoo( point_char, vol_char, thread, active_thread, start_row, stop_row, x_axis, num_xpoints, x_unit, y_axis, num_ypoints, start_yval[site], resolution_y[site], y_unit, Search_param, Setup_param, test_pins, out_file, Multiplier, checkmodestring, site );
	         break;
	case 3 : EVt_run_TIHyperShmootalog( point_char, vol_char,thread, active_thread, start_row, stop_row, x_axis, num_xpoints, x_unit, y_axis, num_ypoints, start_yval[site], resolution_y[site], y_unit, Search_param, Setup_param, test_pins, out_file, Outputformat, Multiplier, checkmodestring, site );
		 break;
   }
  
  
   if( point_char != NULL ) {    
     for( int  ii = 0; ii < stop_row + 1; ii++ ){
        if( point_char[ii]  != NULL ){
	  delete[] point_char[ii];
          point_char[ii] = NULL;
        }
     }
   }
   delete[] point_char;
   point_char = NULL;
  
   if( vol_char != NULL ) {    
     for( int  ii = 0; ii < 10; ii++ ){
        if( vol_char[ii]  != NULL ){
	  delete[] vol_char[ii];
          vol_char[ii] = NULL;
        }
     }
   }
   delete[] vol_char;
   vol_char = NULL;
  
   if( RunTime.ResetPressed() ) 
      return ( false );
   
   return( true );
  
}

BoolM TIHyperShmootalog( PinML TestPins, Axis X_axis_setup, Axis Y_axis_setup, IntS Start_patrow, IntS End_patrow, FloatS Multiplier, EnumS<Shmoo_mode> Shmoomode , EnumS<Output_format> Outputformat, StringS Filename )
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
  if( X_axis_setup == UTL_VOID ) {
    sprintf(EVt_msg, "No axis object specified for X_axis_setup argument.");
    ERR.ReportError(ERR_INVALID_PARAMETER, EVt_msg, UTL_VOID, NO_SITES, UTL_VOID);
    return(false);
  }
  if( Y_axis_setup == UTL_VOID ) {
    sprintf(EVt_msg, "No axis object specified for Y_axis_setup argument.");
    ERR.ReportError(ERR_INVALID_PARAMETER, EVt_msg, UTL_VOID, NO_SITES, UTL_VOID);
    return(false);
  }

//#######  Setup the local parameters 

   int        active_thread ;				      // active pattern index
   int        num_pat_rows = 1; 			      // number of pattern rows in the active thread
   FILE*      out_file; 				      // output file handle for FreqSort_to_Log mode
   bool       Shmoothread = false;
   bool       Shmootalogthread = false;
   BoolM result = false;
   
   PatternBurst thread = pattern_setup.GetActivePatternBurst(); //original which caused restriction to use flow_at_end in enVision
   num_pat_rows = thread.GetNumberOfBlocks();
   
   if( Shmoomode == UTL_VOID )
      Shmoomode = Shmoo;
   
   if( (Start_patrow == UTL_VOID || thread.GetNumberOfBlocks() == 0 )&& Shmoomode == 0 )
     Shmoothread = true;
   else if ( (Start_patrow == UTL_VOID || thread.GetNumberOfBlocks() == 0 ) && Shmoomode == 1 )
     Shmootalogthread = true;
   else if ( (thread.GetNumberOfBlocks() == 0 ) && Shmoomode == 2 ){
     Shmoothread = true;
     Shmoomode = Shmoo;
   }
   else if ( (thread.GetNumberOfBlocks() == 0 ) && Shmoomode == 3 ){
     Shmootalogthread = true;
     Shmoomode = Shmootalog;
   }
   
   
   if( Outputformat == UTL_VOID )
      Outputformat = Default;
      
  //#######  Get and Check the Start / End pattern rows. See if only a subset of the thread is to be run.

   if( Start_patrow == UTL_VOID ) 
     Start_patrow = 0;                                           // default value for start pattern row
     
   if( Start_patrow < 0 ) {
     sprintf( EVt_msg,"Starting Pattern Row (%d) is out of Range\nMust be 0 or smaller than total number of rows .",(int)Start_patrow);
     ERR.ReportError(ERR_INVALID_PARAMETER, EVt_msg, UTL_VOID, NO_SITES, UTL_VOID);
     return(false);
   }
   else if( ( Shmoothread == false && Shmoomode == 0  ) && (Start_patrow >  num_pat_rows - 1 ) ) {
     sprintf( EVt_msg,"Starting Pattern Row (%d) is out of Range\nMust be 0 or smaller than total number of rows(%d) .",(int)Start_patrow, num_pat_rows );
     ERR.ReportError(ERR_INVALID_PARAMETER, EVt_msg, UTL_VOID, NO_SITES, UTL_VOID);
     return(false);
   }
   else if( ( Shmootalogthread == false && Shmoomode == 1  ) && ( Start_patrow > num_pat_rows - 1 ) ) {
     sprintf( EVt_msg,"Starting Pattern Row (%d) is out of Range\nMust be 0 or smaller than total number of rows(%d) .",(int)Start_patrow, num_pat_rows );
     ERR.ReportError(ERR_INVALID_PARAMETER, EVt_msg, UTL_VOID, NO_SITES, UTL_VOID);
     return(false);
   }
   else if( ( Shmootalogthread == true || Shmoothread == true  ) && ( Start_patrow > num_pat_rows ) ) {
     sprintf( EVt_msg,"Starting Pattern Row (%d) is out of Range\nMust be 0 or smaller than total number of rows .",(int)Start_patrow );
     ERR.ReportError(ERR_INVALID_PARAMETER, EVt_msg, UTL_VOID, NO_SITES, UTL_VOID);
     return(false);
   }
            
   if( (End_patrow == UTL_VOID) && (num_pat_rows > 1))         
     End_patrow = num_pat_rows - 1;                              // default value for stop pattern row
   else if( (End_patrow == UTL_VOID) && (num_pat_rows == 0))
     End_patrow = num_pat_rows;
         
   
   if( End_patrow < Start_patrow ) {
     sprintf( EVt_msg,"Ending Pattern Row (%d )is out of Range. Must be smaller than total\nnumber of rows and greater then Starting Pattern Row(%d).", (int)End_patrow, (int)Start_patrow );
     ERR.ReportError(ERR_INVALID_PARAMETER, EVt_msg, UTL_VOID, NO_SITES, UTL_VOID);
     return(false);
   }    
   else if( ( Shmoothread == false && Shmoomode == 0  ) && ( End_patrow > num_pat_rows - 1 ) ) {
     sprintf( EVt_msg,"Ending Pattern Row (%d )is out of Range. Must be smaller than total\nnumber of rows (%d )and greater then Starting Pattern Row(%d).", (int)End_patrow, num_pat_rows, (int)Start_patrow );
     ERR.ReportError(ERR_INVALID_PARAMETER, EVt_msg, UTL_VOID, NO_SITES, UTL_VOID);
     return(false);
   } 
   else if( ( Shmootalogthread == false && Shmoomode == 1  ) && ( End_patrow > num_pat_rows - 1 ) ) {
     sprintf( EVt_msg,"Ending Pattern Row (%d )is out of Range. Must be smaller than total\nnumber of rows (%d )and greater then Starting Pattern Row(%d).", (int)End_patrow, num_pat_rows, (int)Start_patrow );
     ERR.ReportError(ERR_INVALID_PARAMETER, EVt_msg, UTL_VOID, NO_SITES, UTL_VOID);
     return(false);
   } 


  //----- Guarantee that pattern is not in continuous mode:
   
   DigitalPatternStatusM status;
   DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
   if( status == DIGITAL_PATTERN_RUNNING ) {
     sprintf( EVt_msg,"Cannot search with pattern in continuous mode.");
     ERR.ReportError(ERR_GENERIC_CRITICAL, EVt_msg, UTL_VOID, NO_SITES, UTL_VOID);
     return(false);
   }
  
    
  //###### Open output file
  
   if ((Filename != "") && (Filename != UTL_VOID))
     out_file = EVt_open_out_file( Filename, __FILE__, __LINE__ ); // output file for log
   else
     out_file = NULL;

  //#######  Done setting up local variables  
  
   //cprintf( out_file, "Debug : GetNumberofRows : %d\n", thread.GetNumberOfRows());
   //cprintf( out_file, "Debug : GetNumberofBlocks : %d\n", thread.GetNumberOfBlocks());     
   //cprintf( out_file, "Debug : GetNumberofPatterns : %d\n", thread.GetNumberOfPatterns ());
    

   SiteIter site_iter = ActiveSites.Begin();
   Sites present_sites = ActiveSites;
   SITE EVs_Search_site;
  
   for (site_iter.Begin(); !site_iter.End(); site_iter++) 
   {
     if( RunTime.ResetPressed() )
       return ( false );
     EVs_Search_site = site_iter.GetValue();
     RunTime.SetActiveSites(EVs_Search_site);
     result[EVs_Search_site] = TIHyperShmootalog_engine( TestPins, X_axis_setup, Y_axis_setup, thread, active_thread, Start_patrow, End_patrow, out_file, Shmoomode, Outputformat, Shmoothread, Shmootalogthread, Multiplier, EVs_Search_site  ); 
     char  stop_date_stamp[25] = "";
     time_t stop_time = time( ( time_t * )0 );
     struct tm *sts = localtime( &stop_time );
     strftime( stop_date_stamp, sizeof( stop_date_stamp ), "%a %b %d %T %Y", sts );
     cprintf( out_file, "\n Stop Time:%s\n",stop_date_stamp );
   }
   RunTime.SetActiveSites(present_sites); 
  
   if( out_file != ( FILE* )NULL ) {
     cprintf( out_file,"\n -----> Data output to file and closed.\n" );
     fclose( out_file );
   }
   else
     cprintf( out_file,"\n -----> No File to open.\n" );

   
   return( result );
}
