/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIHyperShmootalogAP.hxx            ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     04/02/03    First release of TIHyperShmootalogAP   ***/
/***  hho   1.2     04/21/03    Change EVO_Test to EVO_OldTest to    ***/
/***                            comply with R11.0.VX4.D1 OS release. ***/
/***  hho   1.3     08/08/03    Add the capabilty to extract         ***/
/***                            multiplier from diag name.           ***/
/***  msh   1.4     15/01/04    Add scope qualifier to Output_format ***/
/***                            & Shmoo_mode to comply with C++      ***/
/***                            standard (compile fails SC5.0 even in***/
/***                            4.x compatibility mode).             ***/
/***  dvo   1.5     03/29/04    Fixes for R6 compiler                ***/
/***  dvo   1.6     04/01/04    Change loop variable decs to maintain***/
/***                            R6 and pre-R6 compatibility          ***/
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//  Authors : John Morrison / Mahesh Dua, 2002-06-05
//  Module  : TIHyperShmootalogAP.cxx
//  Purpose : Source file for TIHyperShmootalogAP
//  Revision History:
//      06-25-2002   Ramana  Changed Acquision method of failing pins and pattern offsets
//                           by using ev_TestPatternControl and BaseEtic objects
//      10-01-2002   Mahesh  a)Added functionality for Shmoo, Shmoo_thread, Shmootalog,
//                           Shmootalog_thread and HyperShmoo modes 
//                           b)Added output format modes for Pins_Only and Offset_Only in
//                           addition to existing default mode
//                           c)Added Multiplier field and improved output format for fails
//******************************************************************************

/***********************************************************************/
/***                Documentation                                    ***/
/***                    TIHyperShmootalogAP (Microflow Method)

TIHyperShmootalogAP ( Microflow Method )

Functionality
-------------

TIHyperShmootalogAP is a custom microflow event designed for TI. It is intended
to mimic the tool from the Polaris. It generates output to both the dataviewer 
and a disk file. TIHyperShmootalogAP will perform a 2 dimensional search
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

Multiplier (Input argument, Single value of Integer type):
----------------------------------------------------------
    This field is optional. If left blank the default is 1.
    This entry is used to calculate that actual speed of the device if the
    patterns are in coded. Such as with Cheetah the patterns are in a 8x format.
    The value of the timing value searched is then multiplied by this argument to
    display the proper frequency.
    Examples:
	8
	12
		
Shmoomode(Input argument, Single value Shmoo_mode type):
-------------------------------------------------------
    An enumeration list that gives the user a selection of available
    Shmoo modes. This is a required entry, with following options:
		
        Shmoo          : Output in form of * and . for one pattern.
	Shmootalog     : Output as decided by Outputformat for one pattern. 
	HyperShmoo     : Same as Shmoo but for multiple patterns.
	HyperShmootalog: Same as Shmootalog but for multiple patterns.
		
    In the condition of blank Start_patrow, the options Shmoo and
    Shmootalog execute as Shmoo_thread and Shmootalog_thread i.e.
    the plot executes the complete active thread instead of one pattern.
    For HyperShmoo and HyperShmootalog a blank entry in Start_patrow 
    is assumed as 0th pattern row:\n"   
		
    Examples:
        Shmoo_mode:Shmoo
	Shmoo_mode:Shmootalog

Outputformat(Input argument, Single value Output_format type):
-------------------------------------------------------------
    An enumeration list that gives the user a selection of available
    Output formats. These formats have significance in Shmootalog and
    HyperShmootalog modes. Following options are available:
		
        Default     : Each fail offset maps to a different character and
	              fail pins at each location are also displayed.
        Pins_only   : Each set of fail pins maps to a different character
		      without caring of fail offsets.
        Offset_only : Is same as Default except that fail pins aren't part
		      of the output.
    Examples:
	Output_format:Default
	Output_format:Offset_only
		
Filename (Input argument, Single value String type): 
 ---------------------------------------------------   
    This field is optional. If used output is sent to a file. 
     
    Example 
        'PART1_Sortdata' 
       
*********************************************************************************/


// IMPORT LIBRARIES ***********************************************************

#include "TIHyperShmootalogAP.hxx"
#include "TIHyperShmootalogAP.mid"
#include <TIPattern.hxx>
#include <PSeq.hxx>
#include <GenericExec.hxx>
#include <evc_TestPatternControl.hxx>

#define BUFFER_DATA_SIZE 1024
#define EVt_MAX_PAT_LOCS   88

typedef struct{
    int CpmPid;
    int CpmOff;
    int DpmPid;
    int DpmOff;
    int Count;
    int NumHits;
    boolean FoundBadChannel;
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


static void cprintf( FILE* out_file, char* format, ... )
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

static void EVt_getbusratios( EV_String& patname, int& systemratio , int& interfaceratio, boolean& validratio, EV_String& modestr, EV_String& sysfooter, EV_String& memfooter, boolean firstmodestring = TRUE )
{
   if( tr_sp->reset_flag != EVs_RUN_MODE ) 
      return;
   char tempbuff[512];tempbuff[0] = '\0';
   char *systemstr = new char[24];
   memset(systemstr,0,24);

   char *clockstr = new char[24];
   memset(clockstr,0,24);

   char *interfacestr = new char[24];
   memset(interfacestr,0,24);
   
   char interfacestr_eff[24];interfacestr_eff[0] = '\0';
   char this_modestr[24]; this_modestr[0] = '\0';
   char* nexttoken = NULL;
   int this_interfaceratio = 1;
   int this_systemratio = 1;
   int this_clockratio = 1;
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
       if( ( nexttoken[ii+4] == 'C' ) && ( nexttoken[ii+6] == 'J' ) &&( nexttoken[ii+9] == 'D' ) ){//_M10C4J16D16
         strcpy( this_modestr, &nexttoken[ii+4]); //C4J16D16
         this_modestr[8] = '\0';//C4J16D16
         if( !firstmodestring ) {
           if( modestr == EV_String(this_modestr) )
               validratio = TRUE;
            else if( modestr != EV_String(this_modestr) )
               validratio = FALSE;
            delete[] clockstr;
            delete[] systemstr;
            delete[] interfacestr;
            return;
         }
         modestr = this_modestr;
         clockstr[0] = nexttoken[ii+5];
         clockstr[1] = '\0';
         systemstr[0] = nexttoken[ii+7];
         systemstr[1] = nexttoken[ii+8];
         systemstr[2] = '\0';
         strncpy( interfacestr,&nexttoken[ii+10],10 );//get the left over string
         interfacestr[10] = '\0'; //Total 10 chars are more than enough
         for( jj = 0; jj < strlen( interfacestr ); jj++ ){ //get only the interface bus ratio digits
             if( isdigit( interfacestr[jj] ))
               continue;
             else
               interfacestr[jj] = '\0';
         }
         this_interfaceratio = atoi( interfacestr );
         this_systemratio = atoi( systemstr );
         this_clockratio  = atoi( clockstr );

         systemratio = this_systemratio/this_clockratio;
         interfaceratio = this_interfaceratio/this_clockratio;

         sysfooter = "JBUS";
         memfooter = "SDRAM";
         validratio = TRUE;
         delete[] clockstr;
         delete[] systemstr;
         delete[] interfacestr;
         clockstr = NULL;
         systemstr = NULL;
         interfacestr = NULL;
         return;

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
            if( modestr == EV_String(this_modestr) )
               validratio = TRUE;
            else if( modestr != EV_String(this_modestr) )
               validratio = FALSE;
            delete[] systemstr;
            delete[] interfacestr;
            systemstr = NULL;
            interfacestr = NULL;
            return;
          }
          modestr = this_modestr;
          systemstr[0] = nexttoken[ii+5];
          systemstr[1] = nexttoken[ii+6];
          systemstr[2] = '\0';
          strncpy( interfacestr,&nexttoken[ii+8],10 );//get the left over string
          interfacestr[10] = '\0'; //Total 10 chars are more than enough

          //strcpy( interfacestr, &nexttoken[ii+8] );//get the left over string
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
            if( modestr == EV_String(this_modestr) )
               validratio = TRUE;
            else if( modestr != EV_String(this_modestr) )
               validratio = FALSE;
            delete[] systemstr;
            delete[] interfacestr;
            systemstr = NULL;
            interfacestr = NULL;
            return;
          }
          modestr = this_modestr;
          systemstr[0] = nexttoken[ii+5];
          systemstr[1] = '\0';
          strncpy( interfacestr,&nexttoken[ii+7],10 );//get the left over string
          interfacestr[10] = '\0'; //Total 10 chars are more than enough
         // strcpy( interfacestr, &nexttoken[ii+7] ); //get the left over string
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
   
   if ( validratio == FALSE ) {//no need to do further processing
     delete[] systemstr;
     delete[] interfacestr;
     systemstr = NULL;
     interfacestr = NULL;
     return;
   }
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

   delete[] systemstr;
   delete[] interfacestr;
   systemstr = NULL;
   interfacestr = NULL;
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
    if ( value == TR_NO_FLOAT )
        (void)sprintf( temp_msg, "%s   (None)  %s", Msg[0] ? " " : "", EV_NS( Msg ) );
    else if ( unit[0] == '\0' || unit[0] == ' ' ) {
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


static FILE* EVt_open_out_file( const char* Filename, char* file, const int line )
{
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
     for( ii = strlen( dir ); ii > 0; ii-- )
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
   if( ( log_file = fopen( pathname, "a+" ) ) == ( FILE* )NULL ) {  // Open file in append mode
     ( void )sprintf( EVt_msg, "Unable to open log file '%s'.", EV_NS( pathname ) );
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


static void EVt_getpatname( int pat_num, ev_SiteNumber site, EV_String& PatName1 )

{
   VIntArray storage;
   int num_rows = evc_RunTime:: GetExecutionRecord( storage, site );
   int block = 0;
   int ii;
   ev_ThreadConfig* Info = ( ev_ThreadConfig* ) storage.GetArray ();
   for( ii = 0; ii < num_rows; ii++ ) {
      const char* PatName = evc_RunTime::GetPatternName ( Info[ii].Pid );
      if( ( PatName != NULL ) && ( Info[ii].EBlock ) && ( block == pat_num ) ){ 
        PatName1 = PatName;
   	break;
      }	
   if( Info[ii].EBlock ) block++;
   }
}



//##########################EVt_getfailinfo################################                                                                     
//#                                                                       #
//# Returns fail pattern's pid,offset and DPM/CPM type                    #
//#                                                                       #
//#########################################################################

static int EVt_getfailinfo( ev_PatLocTable &Loc, char& PatChar, int& FAILPid )

{
   int Offset = 0;
   int ii;
   EVO_PSeq* Seq = ev_RunTime.GetPSeq(0);
   EVO_Thread* Thread = Seq->GetThread( Seq -> GetActiveThreadIndex() );
   EVP_ExecutionMode Mode = Seq->SequenceType();
   EVO_GenericLoader &Ldr = Thread->GetLoader();
   EV_PWTBase* active_pat = NULL;
   int NumPats = Ldr.GetNumPats();
   for( ii = 0; ii < NumPats; ii++ ) {
      PatternLV *Pat = Ldr.GetPattern ( ii );
      if( Pat != NULL ) {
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

//##########################Reformatbuffer#################################                                                                     
//#                                                                       #
//# Reformats the pin buffer replacing , & . with space                   #
//#                                                                       #
//#########################################################################

static void Reformatbuffer( char* PinBuff )

{
   int ii;
   int buflen = strlen( PinBuff ) ;
   for( ii = 0; ii < buflen; ii++ ) {
      if( PinBuff[ii] == ',' )
        PinBuff[ii] = ' ';
   }
}

//##########################displaypins####################################                                                                     
//#                                                                       #
//# Displays pinbuff in separate lines depending on the length            #
//#                                                                       #
//#########################################################################


static void displaypins( char* pinbuff, FILE* out_file, boolean badchannel = FALSE )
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

//##########################ev_ProcessPatLoc#########################################################                                                                     
//#                                                                                                 #
//# Stores fail information in a structure if last result was fail for Default or OffsetsOnly format#
//#                                                                                                 #
//###################################################################################################

static char ev_ProcessPatLoc( evc_TestPatternControl &tp, int site, ev_PatLocTable *Table, int &NumLoc, EV_Pgid& test_pins ) 
{
   char tempbuff[16384], dlogbuff[MAX_TESTER_PINS];
   tempbuff[0] = '\0';
   dlogbuff[0] = '\0';
   int count = EVe_BaseEtic::PatternCount( TEST_COUNT, site );
   int ii;
   for( ii = 0; ii < NumLoc; ii++ ) {
      if( Table[ii].Count == count ) {
        Table[ii].NumHits++;
        return ( fail_chars[ii] );
      }
   }
   if( NumLoc < EVt_MAX_PAT_LOCS ) {
     Table[NumLoc].Count = count;
     Table[NumLoc].CpmPid = EVe_BaseEtic::PatternPid ( CONTROL_PATTERN, site );
     Table[NumLoc].CpmOff = EVe_BaseEtic::PatternOffs ( CONTROL_PATTERN, site );
     Table[NumLoc].DpmPid = EVe_BaseEtic::PatternPid ( DATA_PATTERN, site );
     Table[NumLoc].DpmOff = EVe_BaseEtic::PatternOffs( DATA_PATTERN, site );
     Table[NumLoc].NumHits = 1;
     tp.StuffFailingPins( test_pins, tempbuff, 16384 );
     int buflen = strlen( tempbuff );
     Table[NumLoc].PinBuff = new char[buflen+1];
     strcpy( Table[NumLoc].PinBuff, tempbuff );
     Reformatbuffer( Table[NumLoc].PinBuff );
     

     int num_pins = 0;
     int* pins = test_pins.GetPinList ( num_pins );
     tp.StuffDatalog( test_pins, dlogbuff, num_pins + 1 );
     
     int current_size = 0;
     int jj;
     tempbuff[0] = '\0';
     Table[NumLoc].BadPinBuff = NULL;
     Table[NumLoc].FoundBadChannel = FALSE;
     if( strstr( dlogbuff, "?" ) != NULL ) {
       for( jj = 0; jj < strlen( dlogbuff ); jj++ ) {
         if( dlogbuff[jj] == '?' ) {
           const char *pin_name = EV_Pgid ( pins[jj] ).GetName ();
           if( pin_name != NULL ) {
	     int len = strlen ( pin_name );
	     if ( ( len + current_size + 1 ) < 16384 ) {
	       if ( current_size > 0 ) {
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
       buflen = strlen( tempbuff );
       Table[NumLoc].BadPinBuff = new char[buflen+1]; 
       strcpy( Table[NumLoc].BadPinBuff, tempbuff );
       Table[NumLoc].FoundBadChannel = TRUE;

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

static char ev_ProcessPatLoc_PinsOnly ( evc_TestPatternControl &tp, int site, ev_PatLocTable *Table, int &NumLoc, EV_Pgid& test_pins ) 
{
   char tempbuff[16384], dlogbuff[MAX_TESTER_PINS];
   tempbuff[0] = '\0';
   dlogbuff[0] = '\0';
   int ii;
   tp.StuffFailingPins( test_pins, tempbuff, 16384 );
   Reformatbuffer( tempbuff );
   for( ii = 0; ii < NumLoc; ii++ ) {
      if( !strcmp( Table[ii].PinBuff, tempbuff ) ) {
        Table[ii].NumHits++;
        return ( fail_chars[ii] );
      }
   }
   if( NumLoc < EVt_MAX_PAT_LOCS ) {
      Table[NumLoc].Count =  EVe_BaseEtic::PatternCount( TEST_COUNT, site );
      Table[NumLoc].CpmPid = EVe_BaseEtic::PatternPid ( CONTROL_PATTERN, site );
      Table[NumLoc].CpmOff = EVe_BaseEtic::PatternOffs ( CONTROL_PATTERN, site );
      Table[NumLoc].DpmPid = EVe_BaseEtic::PatternPid ( DATA_PATTERN, site );
      Table[NumLoc].DpmOff = EVe_BaseEtic::PatternOffs( DATA_PATTERN, site );
      Table[NumLoc].NumHits = 1;
      int buflen = strlen( tempbuff );
      Table[NumLoc].PinBuff = new char[buflen+1];
      strcpy( Table[NumLoc].PinBuff, tempbuff );
      
      int num_pins = 0;
      int *pins = test_pins.GetPinList ( num_pins );
      tp.StuffDatalog( test_pins, dlogbuff, num_pins + 1 );
     
      int current_size = 0;
      tempbuff[0] = '\0';
      int jj;
      Table[NumLoc].FoundBadChannel = FALSE;
      Table[NumLoc].BadPinBuff = NULL;
      if( strstr( dlogbuff, "?" ) != NULL ) {
        for( jj = 0; jj < strlen( dlogbuff ); jj++ ) {
          if( dlogbuff[jj] == '?' ) {
            const char *pin_name = EV_Pgid ( pins[jj] ).GetName ();
            if( pin_name != NULL ) {
	      int len = strlen ( pin_name );
	      if ( ( len + current_size + 1 ) < 16384 ) {
	        if ( current_size > 0 ) {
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
        buflen = strlen( tempbuff );
        Table[NumLoc].BadPinBuff = new char[buflen+1]; 
        strcpy( Table[NumLoc].BadPinBuff, tempbuff );
        Table[NumLoc].FoundBadChannel = TRUE;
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

void print_pattern_hypershmoos( char** point_char, char** vol_char, int start_row, int stop_row, int num_xpoints, int num_ypoints, double start_yval, double resolution_y, char* dispx_unit, char* dispy_unit, char* xparambuf, char* yparambuf, EV_Pgid& test_pins, FILE* out_file, tr_float_t Multiplier, boolean checkmodestring, boolean validratio, int systemratio, int interfaceratio, EV_String& sysfooter, EV_String& memfooter, ev_SiteNumber site)
{
   if( tr_sp->reset_flag != EVs_RUN_MODE )
     return;
   double spec_yval = 0.0;
   const char* revy_unit  =  strcmp( dispy_unit, "s" ) ? "s" : "Hz";
   int pat_num;
   for( pat_num = start_row; pat_num <= stop_row; pat_num++ ) {
      if( tr_sp->reset_flag != EVs_RUN_MODE )
        return ;
      int xypoint = 0;
      EV_String PatName;
      EVt_getpatname( pat_num, site, PatName );
      cprintf( out_file, "\n Plot number %d.  Pattern object:%-s\n", pat_num + 1, EV_NS( PatName.getSafeString() ) );
      if( test_pins.Valid() )
        cprintf( out_file, " Pins:%-s\n\n", EV_NS( test_pins.GetExprString() ) );
      boolean xflag = FALSE;
      
      char *empty_string = new char[num_xpoints + 2];
      memset( empty_string, ' ' , num_xpoints + 1);
      empty_string[num_xpoints + 1] = '\0';
      int jj;
      int search_ycounter;
      int search_xcounter; 
      for( jj = 0; jj < 10; jj++) {
         if( strspn( vol_char[jj]," ") != num_xpoints + 1 ) {
           cprintf( out_file, " " );
           cprintf( out_file, "%s", vol_char[jj] );
           if( !xflag ){
             cprintf( out_file, " %s", EV_NS( xparambuf ) );
             xflag = TRUE;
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


      for( search_ycounter = 0; search_ycounter <= num_ypoints; search_ycounter++ ) { 
         if( tr_sp->reset_flag != EVs_RUN_MODE )
           return ;
         cprintf( out_file, " " ); 
         for( search_xcounter = 0; search_xcounter <= num_xpoints; search_xcounter++ ) {
            if( tr_sp->reset_flag != EVs_RUN_MODE )
              return;
            cprintf( out_file, "%c", point_char[pat_num][xypoint++] );
         }
         if( tr_sp->reset_flag != EVs_RUN_MODE )
           return ;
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
      if( checkmodestring && validratio && ( tr_sp->reset_flag == EVs_RUN_MODE ) )
        cprintf( out_file, " %s""%s""%s""%-8s""%s""%-8s""%s""%-8s\n", EV_NS( empty_string ), "          ","  ", "CPU","  ", sysfooter.getSafeString(), "  ", memfooter.getSafeString()  );

      cprintf ( out_file, "\n" );

      delete[] empty_string;
      empty_string = NULL;

   }
   return;
}
//##########################print_pattern_hypershmootalogs#################                                                                     
//#                                                                       #
//# Prints individual pattern shmoos from information gathered by         #
//#  EVt_run_TIHyperShmootalogAP                                            #
//#                                                                       #
//#########################################################################


void print_pattern_hypershmootalogs( char** point_char, char** vol_char, int start_row, int stop_row, int num_xpoints, int num_ypoints, double start_yval, double resolution_y,  char* dispx_unit, char* dispy_unit, char* xparambuf, char* yparambuf, EV_Pgid& test_pins, ev_PatLocTable** PatLoc, int* NumPatLoc, FILE* out_file, TIHyperShmootalogAP::Output_format Outputformat, tr_float_t Multiplier, boolean checkmodestring, boolean validratio, int systemratio, int interfaceratio, EV_String& sysfooter, EV_String& memfooter, ev_SiteNumber site)
{
   if( tr_sp->reset_flag != EVs_RUN_MODE )
     return;
   double spec_yval = 0.0;
   const char* revy_unit  =  strcmp( dispy_unit, "s" ) ? "s" : "Hz";
   int pat_num; 
   for( pat_num = start_row; pat_num <= stop_row; pat_num++ ) {
      if( tr_sp->reset_flag != EVs_RUN_MODE )
        return ;
      int xypoint = 0;
      EV_String PatName;
      EVt_getpatname( pat_num, site, PatName );
      cprintf( out_file, "\n Plot number %d.  Pattern object:%-s\n", pat_num + 1, EV_NS( PatName.getSafeString() ) );
      if( test_pins.Valid() )
        cprintf( out_file, " Pins:%-s\n\n", EV_NS( test_pins.GetExprString() ) );
      boolean xflag = FALSE;
      int jj;
      char *empty_string = new char[num_xpoints + 2];
      memset( empty_string, ' ' , num_xpoints + 1 );
      empty_string[num_xpoints + 1] = '\0';
      int search_ycounter;
      int search_xcounter;
      
      for( jj = 0; jj < 10; jj++ ) {
         if( strspn( vol_char[jj]," " ) != num_xpoints + 1 ) {
           cprintf( out_file, " " );
           cprintf( out_file, "%s", vol_char[jj] );
           if( !xflag ){
             cprintf( out_file, " %s", EV_NS( xparambuf ) );
             xflag = TRUE;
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

           
      for( search_ycounter = 0; search_ycounter <= num_ypoints; search_ycounter++ ) { 
         if( tr_sp->reset_flag != EVs_RUN_MODE )
           return ;
         cprintf( out_file, " "); 
         for( search_xcounter = 0; search_xcounter <= num_xpoints; search_xcounter++ ) {
            if( tr_sp->reset_flag != EVs_RUN_MODE )
              return;
            cprintf( out_file, "%c", point_char[pat_num][xypoint++] );
         }
         if( tr_sp->reset_flag != EVs_RUN_MODE )
           return ;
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
      if( checkmodestring && validratio && ( tr_sp->reset_flag == EVs_RUN_MODE ) )
        cprintf( out_file, " %s""%s""%s""%-8s""%s""%-8s""%s""%-8s\n", EV_NS( empty_string ), "          ","  ", "CPU","  ", sysfooter.getSafeString(), "  ", memfooter.getSafeString()  );
 
      cprintf ( out_file, "\n" );
 
      delete[] empty_string;
      empty_string = NULL;
      int ii; 
      if( NumPatLoc[pat_num] > 0 ){
        if( Outputformat == 0 || Outputformat == 2 ) {
    	  cprintf( out_file, "%s" "%-3s  ""%-6s  ""%-8s  ""%-4s  ""%-60s\n"," ","Loc","Points","Count","Type","Offset" );
          cprintf( out_file, "%s" "%-3s  ""%-6s  ""%-8s  ""%-4s  ""%-60s\n"," ","---","------","-----","----","------" );
	  for ( ii = 0; ii < NumPatLoc[pat_num]; ii++ ) {
             if( tr_sp->reset_flag != EVs_RUN_MODE )
                break ;
             int offset = 0;
             char pat_char = ' ';
             int  fail_pid = 0;
             offset = EVt_getfailinfo( PatLoc[pat_num][ii], pat_char, fail_pid );
	     cprintf ( out_file,"%s""%c%c%c  ""%-6d  ""%-8d  ""%cPM   ""%c%-s%c\n"," ",'\'', fail_chars[ii], '\'', PatLoc[pat_num][ii].NumHits, PatLoc[pat_num][ii].Count, pat_char, '\"', EV_NS( evc_RunTime::IDPatternVector( fail_pid, offset ) ), '\"' );
	     if( Outputformat == 0 ) {
	       displaypins( PatLoc[pat_num][ii].PinBuff, out_file );
               if( PatLoc[pat_num][ii].FoundBadChannel == TRUE )
                 displaypins( PatLoc[pat_num][ii].BadPinBuff, out_file, PatLoc[pat_num][ii].FoundBadChannel );
             }
             cprintf( out_file, "\n" );
	  }
	  cprintf ( out_file, "\n" );
	}
	else {
	  cprintf( out_file, "%s" "%-3s  ""%-6s  ""%-4s\n"," ","Loc","Points","Type" );
          cprintf( out_file, "%s" "%-3s  ""%-6s  ""%-4s\n"," ","---","------","----" );
	  for ( ii = 0; ii < NumPatLoc[pat_num]; ii++ ) {
             if( tr_sp->reset_flag != EVs_RUN_MODE )
                break ;
             int offset = 0;
             char pat_char = ' ';
             int  fail_pid = 0;
             offset = EVt_getfailinfo( PatLoc[pat_num][ii], pat_char, fail_pid );
	     cprintf ( out_file,"%s""%c%c%c  ""%-6d  ""%cPM\n"," ", '\'', fail_chars[ii] , '\'', PatLoc[pat_num][ii].NumHits, pat_char );
	     displaypins( PatLoc[pat_num][ii].PinBuff, out_file );
             if( PatLoc[pat_num][ii].FoundBadChannel == TRUE )
               displaypins( PatLoc[pat_num][ii].BadPinBuff, out_file, PatLoc[pat_num][ii].FoundBadChannel );
             cprintf( out_file, "\n" );
	  }
	  cprintf ( out_file, "\n" );
	}
      }
   }

   return;    
    
}
//##########################EVt_run_TIHyperShmootalogAP#################################                                                                     
//#                                                                                  #
//# Runs thread composite shmoo plot for all patterns at each point of               #
//#  X-axis & Y-axis and stores results in structures maintained for each pattern    #
//#                                                                                  #
//####################################################################################

void EVt_run_TIHyperShmootalogAP( char** point_char, char** vol_char, EVO_Thread* thread, int active_thread, int start_row, int stop_row, EVO_Axis* x_axis,int num_xpoints, EV_String& x_unit, EVO_Axis* y_axis, int num_ypoints, double start_yval, double
resolution_y, EV_String& y_unit, EVO_MicroFlow* Uflow, evc_Search& Search_param, evc_Search& Setup_param, EV_Pgid& test_pins, FILE* out_file, TIHyperShmootalogAP::Output_format Outputformat, tr_float_t Multiplier, boolean checkmodestring, ev_SiteNumber site )
{
   if( tr_sp->reset_flag != EVs_RUN_MODE )
     return;
   evS_search_errors  search_status = EVS_NO_ERRORS;
   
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
   boolean validratio = FALSE; 
   boolean firstmodestring = TRUE;
   EV_String modestr;
   EV_String sysfooter;
   EV_String memfooter;
   int pat_num;
   if( checkmodestring ){
     for( pat_num = start_row; pat_num <= stop_row; pat_num++ ) {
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

   char dispx_unit[10], dispy_unit[10];
   dispx_unit[0] = '\0';
   dispy_unit[0] = '\0';
   strcpy( dispx_unit, x_unit.getSafeString() );
   strcpy( dispy_unit, y_unit.getSafeString() );
   const char* revy_unit  =  strcmp( dispy_unit, "s" ) ? "s": "Hz";

   char xparambuf[256] = "";
   char yparambuf[256] = "";

   const char* xparamname = NULL;
   const char* yparamname = NULL;

   xparamname = EV_NS( ( *x_axis ).GetSendTo( 0, 0 ) );
   sprintf( xparambuf, "Parameter:%s%s%s ", "\"", EV_NS(xparamname), "\"" );
   
   yparamname = EV_NS( ( *y_axis ).GetSendTo( 0, 0 ) );
   sprintf( yparambuf, "Parameter:%s%s%s ", "\"", EV_NS(yparamname), "\"" );
   
   char *empty_string = new char[num_xpoints + 2];
   memset( empty_string, ' ' , num_xpoints + 1 );
   empty_string[num_xpoints+1] = '\0';

   cprintf( out_file, "\n Thread composite shmoo data for all pattern rows:\n\n" );


   boolean xflag = FALSE;
   int jj;
   int search_ycounter;
   int search_xcounter;
     for( jj = 0; jj < 10; jj++ ) {
      if( strspn( vol_char[jj]," ") != num_xpoints + 1 ) {
      cprintf( out_file, " " );
      cprintf( out_file, "%s", vol_char[jj] );
      if( !xflag ){
        cprintf( out_file, " %s", EV_NS( xparambuf ) );
        xflag = TRUE;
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
   
   for( search_ycounter = 0; search_ycounter <= num_ypoints; search_ycounter++ ) { 
      cprintf( out_file, " " ); 
      Setup_param.Setup( search_ycounter, search_status );
      for( search_xcounter = 0; search_xcounter <= num_xpoints; search_xcounter++ ) {
         Search_param.Setup( search_xcounter, search_status );
         if( Uflow != NULL ){
           Uflow->Execute();
         }
         boolean PassFlag = TRUE;
         for( pat_num = start_row; pat_num <= stop_row; pat_num++ ) {
            if( tr_sp->reset_flag != EVs_RUN_MODE )
              break ;
            thread->SetPatRow( pat_num );
            evc_TestPatternControl TP( active_thread );
            TP.SetSiteNumber ( site );
            TP.Execute();     
            if( TP.GetLastResult() ) {
              point_char[pat_num][xypoint] = '*'; 
            }
            else {
              PassFlag = FALSE;
	      if( Outputformat == 0 || Outputformat == 2 ) 
	        point_char[pat_num][xypoint] = ev_ProcessPatLoc( TP, site, PatLoc[pat_num], NumPatLoc[pat_num], test_pins );
	      else
	        point_char[pat_num][xypoint] = ev_ProcessPatLoc_PinsOnly( TP, site, PatLoc[pat_num], NumPatLoc[pat_num], test_pins );
           
            }
         }
         if( tr_sp->reset_flag != EVs_RUN_MODE )
           break;
         xypoint++;
         if( PassFlag )
           cprintf( out_file, "*" );
         else 
           cprintf( out_file, "." );
           
      } 
      Search_param.RestoreParameters();
      if( tr_sp->reset_flag != EVs_RUN_MODE )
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
   if( checkmodestring && validratio  && ( tr_sp->reset_flag == EVs_RUN_MODE ) )
     cprintf( out_file, " %s""%s""%s""%-8s""%s""%-8s""%s""%-8s\n", EV_NS( empty_string ), "          ","  ", "CPU","  ", sysfooter.getSafeString(), "  ", memfooter.getSafeString()  );
   
   Setup_param.RestoreParameters();
   thread -> SetPatRow(-1);
   for( pat_num = start_row; pat_num <= stop_row; pat_num++ ) 
      point_char[pat_num][xypoint] = '\0';

   print_pattern_hypershmootalogs( point_char, vol_char, start_row, stop_row, num_xpoints, num_ypoints, start_yval,resolution_y, dispx_unit, dispy_unit, xparambuf, yparambuf, test_pins, PatLoc, NumPatLoc, out_file, Outputformat, Multiplier, checkmodestring, validratio, systemratio, interfaceratio, sysfooter, memfooter, site  );    

   
   int ii;
   int kk;
   if( PatLoc != NULL ) {    
     for(  ii = 0; ii < stop_row + 1; ii++ ){
       for( kk = 0; kk < NumPatLoc[ii] ; kk++ ) { 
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

void EVt_run_TIHyperShmoo( char** point_char, char** vol_char, EVO_Thread* thread, int active_thread, int start_row, int stop_row, EVO_Axis* x_axis, int num_xpoints, EV_String& x_unit, EVO_Axis* y_axis, int num_ypoints, double start_yval, double
resolution_y, EV_String& y_unit, EVO_MicroFlow* Uflow, evc_Search& Search_param, evc_Search& Setup_param,  EV_Pgid& test_pins, FILE* out_file, tr_float_t Multiplier, boolean checkmodestring, ev_SiteNumber site )
{ 
   if( tr_sp->reset_flag != EVs_RUN_MODE )
     return;

   evS_search_errors  search_status = EVS_NO_ERRORS;
   int xypoint = 0;
   double spec_yval = 0.0;

   int systemratio = 1;
   int interfaceratio = 1;
   boolean validratio = FALSE; 
   boolean firstmodestring = TRUE;
   EV_String modestr;
   EV_String sysfooter;
   EV_String memfooter;
   int pat_num;
   if( checkmodestring ){
     for( pat_num = start_row; pat_num <= stop_row; pat_num++ ) {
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

   char dispx_unit[10], dispy_unit[10];
   dispx_unit[0] = '\0';
   dispy_unit[0] = '\0';
   strcpy( dispx_unit, x_unit );
   strcpy( dispy_unit, y_unit );
   const char* revy_unit  =  strcmp( dispy_unit, "s" ) ? "s": "Hz";

   char xparambuf[256] = "";
   char yparambuf[256] = "";

   const char* xparamname = NULL;
   const char* yparamname = NULL;

   xparamname = EV_NS( ( *x_axis ).GetSendTo( 0, 0 ) );
   sprintf( xparambuf, "Parameter:%s%s%s ", "\"", EV_NS(xparamname), "\"" );
   
   yparamname = EV_NS( ( *y_axis ).GetSendTo( 0, 0 ) );
   sprintf( yparambuf, "Parameter:%s%s%s ", "\"", EV_NS(yparamname), "\"" );

   char *empty_string = new char[num_xpoints + 2];
   memset( empty_string, ' ' , num_xpoints + 1 );
   empty_string[num_xpoints + 1] = '\0';
  
   cprintf( out_file, "\n Thread composite shmoo data for all pattern rows:\n\n" );
   boolean xflag = FALSE;
   int jj; 
   int search_ycounter;
   int search_xcounter;

   for( jj = 0; jj < 10; jj++ ) {
      if( strspn( vol_char[jj]," " ) != num_xpoints + 1 ) {
      cprintf( out_file, " " );
      cprintf( out_file, "%s", vol_char[jj] );
      if( !xflag ){
        cprintf( out_file, " %s", EV_NS( xparambuf ) );
        xflag = TRUE;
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

   for( search_ycounter = 0; search_ycounter <= num_ypoints; search_ycounter++ ) { 
      cprintf( out_file, " " ); 
      Setup_param.Setup( search_ycounter, search_status );
      for( search_xcounter = 0; search_xcounter <= num_xpoints; search_xcounter++ ) {
         Search_param.Setup( search_xcounter, search_status );
         if( Uflow != NULL ){
           Uflow->Execute();
         }
         boolean PassFlag = TRUE;
         for( pat_num = start_row; pat_num <= stop_row; pat_num++ ) {
            if( tr_sp->reset_flag != EVs_RUN_MODE )
               break ;
            thread->SetPatRow( pat_num ); // pattern row selected  for shmoo
            evc_TestPatternControl TP( active_thread );
            TP.SetSiteNumber ( site );
            TP.Execute();     
            if( TP.GetLastResult() ) { 
	      point_char[pat_num][xypoint] = '*'; 
            }
            else {
               PassFlag = FALSE;
               point_char[pat_num][xypoint] = '.';
            }
	 }
         if( tr_sp->reset_flag != EVs_RUN_MODE )
           break;
         xypoint++;
         if( PassFlag )
           cprintf( out_file, "*" );
         else 
           cprintf( out_file, "." );
      }
      Search_param.RestoreParameters();
      if( tr_sp->reset_flag != EVs_RUN_MODE )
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
   if( checkmodestring && validratio && ( tr_sp->reset_flag == EVs_RUN_MODE ) )
     cprintf( out_file, " %s""%s""%s""%-8s""%s""%-8s""%s""%-8s\n", EV_NS( empty_string ), "          ","  ", "CPU","  ", sysfooter.getSafeString(), "  ", memfooter.getSafeString()  );

   Setup_param.RestoreParameters();
   thread -> SetPatRow(-1);
   for( pat_num = start_row; pat_num <= stop_row; pat_num++ ) 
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

void EVt_run_TIShmootalog_thread( char** vol_char, int active_thread, int start_row, int stop_row, EVO_Axis* x_axis,int num_xpoints, EV_String& x_unit, EVO_Axis* y_axis, int num_ypoints, double start_yval, double
resolution_y, EV_String& y_unit, EVO_MicroFlow* Uflow, evc_Search& Search_param, evc_Search& Setup_param, EV_Pgid& test_pins, FILE* out_file, TIHyperShmootalogAP::Output_format Outputformat, tr_float_t Multiplier, boolean checkmodestring, ev_SiteNumber site )
{
   if( tr_sp->reset_flag != EVs_RUN_MODE )
     return;
   ev_PatLocTable* PatLoc = NULL;
   PatLoc = new ev_PatLocTable[EVt_MAX_PAT_LOCS]; //Allocate an array of 88 structures

   evS_search_errors  search_status = EVS_NO_ERRORS;
   int NumPatLoc = 0;
   int xypoint = 0;
   double spec_yval = 0.0;

   int systemratio = 1;
   int interfaceratio = 1;
   boolean validratio = FALSE; 
   boolean firstmodestring = TRUE;
   EV_String modestr;
   EV_String sysfooter;
   EV_String memfooter;
   int pat_num;
   if( checkmodestring ){
     for( pat_num = start_row; pat_num <= stop_row; pat_num++ ) {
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

   char dispx_unit[10], dispy_unit[10];
   dispx_unit[0] = '\0';
   dispy_unit[0] = '\0';
   strcpy( dispx_unit, x_unit.getSafeString() );
   strcpy( dispy_unit, y_unit.getSafeString() );
   const char* revy_unit  =  strcmp( dispy_unit, "s" ) ? "s": "Hz";
   
   char xparambuf[256] = "";
   char yparambuf[256] = "";

   const char* xparamname = NULL;
   const char* yparamname = NULL;

   xparamname = EV_NS( ( *x_axis ).GetSendTo( 0, 0 ) );
   sprintf( xparambuf, "Parameter:%s%s%s ", "\"", EV_NS( xparamname ), "\"" );
   
   yparamname = EV_NS( ( *y_axis ).GetSendTo( 0, 0 ) );
   sprintf( yparambuf, "Parameter:%s%s%s ", "\"", EV_NS( yparamname ), "\"" );
   
   char *empty_string = new char[num_xpoints + 2];
   memset( empty_string, ' ' , num_xpoints + 1);
   empty_string[num_xpoints + 1] = '\0'; 

   cprintf( out_file, "\n Shmootalog Plot for Thread Object:%-s\n", EV_NS( evc_RunTime::GetThreadName() ) );
  
   if( test_pins.Valid() )
     cprintf( out_file, " Pins:%-s\n\n", EV_NS( test_pins.GetExprString() ) );

   boolean xflag = FALSE;
   int jj; 
   int search_xcounter;
   int search_ycounter;
   for( jj = 0; jj < 10; jj++ ) {
      if( strspn( vol_char[jj]," " ) != num_xpoints + 1 ) {
      cprintf( out_file, " " );
      cprintf( out_file, "%s", vol_char[jj] );
      if( !xflag ){
        cprintf( out_file, " %s", EV_NS( xparambuf ) );
        xflag = TRUE;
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

   for( search_ycounter = 0; search_ycounter <= num_ypoints; search_ycounter++ ) { 
      cprintf( out_file, " " ); 
      Setup_param.Setup( search_ycounter, search_status );
      for( search_xcounter = 0; search_xcounter <= num_xpoints; search_xcounter++ ) {
         Search_param.Setup( search_xcounter, search_status );
         if( Uflow != NULL ){
           Uflow->Execute();
         }
         evc_TestPatternControl TP( active_thread );
         TP.SetSiteNumber ( site );
         TP.Execute();     
         if( TP.GetLastResult() ) {
           cprintf( out_file, "*" ); 
         }        
         else {
           if( Outputformat == 0 || Outputformat == 2 ) 
	     cprintf( out_file, "%c", ev_ProcessPatLoc( TP, site, PatLoc, NumPatLoc, test_pins ) );
	   else
	     cprintf( out_file, "%c", ev_ProcessPatLoc_PinsOnly( TP, site, PatLoc, NumPatLoc, test_pins ) );
         }
         if( tr_sp->reset_flag != EVs_RUN_MODE )
           break;
      }
      Search_param.RestoreParameters(); 
      if( tr_sp->reset_flag != EVs_RUN_MODE )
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
   if( checkmodestring && validratio && ( tr_sp->reset_flag == EVs_RUN_MODE ) )
     cprintf( out_file, " %s""%s""%s""%-8s""%s""%-8s""%s""%-8s\n", EV_NS( empty_string ), "          ","  ", "CPU","  ", sysfooter.getSafeString(), "  ", memfooter.getSafeString()  );

   cprintf ( out_file, "\n" );
   Setup_param.RestoreParameters();
   int ii;
   if( ( tr_sp->reset_flag == EVs_RUN_MODE ) && NumPatLoc > 0 ){
     if( Outputformat == 0 || Outputformat == 2 ) {
       cprintf( out_file, "%s" "%-3s  ""%-6s  ""%-8s  ""%-4s  ""%-60s\n"," ","Loc","Points","Count","Type","Offset" );
       cprintf( out_file, "%s" "%-3s  ""%-6s  ""%-8s  ""%-4s  ""%-60s\n"," ","---","------","-----","----","------" );
       for( ii = 0; ii < NumPatLoc; ii++ ) {
          if( tr_sp->reset_flag != EVs_RUN_MODE )
            break;
          int offset = 0;
          char pat_char = ' ';
          int  fail_pid = 0;
          offset = EVt_getfailinfo( PatLoc[ii], pat_char, fail_pid );
	  cprintf ( out_file,"%s""%c%c%c  ""%-6d  ""%-8d  ""%cPM   ""%c%-s%c\n"," ", '\'', fail_chars[ii] , '\'', PatLoc[ii].NumHits, PatLoc[ii].Count,pat_char, '\"', EV_NS( evc_RunTime::IDPatternVector( fail_pid, offset ) ) , '\"' );
	  if( Outputformat == 0 ) {
	    displaypins( PatLoc[ii].PinBuff, out_file );
            if( PatLoc[ii].FoundBadChannel == TRUE )
               displaypins( PatLoc[ii].BadPinBuff, out_file, PatLoc[ii].FoundBadChannel );
          }
          cprintf( out_file, "\n" );
       }
       cprintf ( out_file, "\n" );
     }
     else {
       cprintf( out_file, "%s" "%-3s  ""%-6s  ""%-4s\n"," ","Loc","Points","Type" );
       cprintf( out_file, "%s" "%-3s  ""%-6s  ""%-4s\n"," ","---","------","----" );
       for( ii = 0; ii < NumPatLoc; ii++ ) {
          if( tr_sp->reset_flag != EVs_RUN_MODE )
            break;
          int offset = 0;
          char pat_char = ' ';
          int  fail_pid = 0;
          offset = EVt_getfailinfo( PatLoc[ii], pat_char, fail_pid );
	  cprintf ( out_file,"%s""%c%c%c  ""%-6d  ""%cPM\n"," ", '\'', fail_chars[ii] , '\'', PatLoc[ii].NumHits, pat_char );
	  displaypins( PatLoc[ii].PinBuff, out_file );
          if( PatLoc[ii].FoundBadChannel == TRUE )
            displaypins( PatLoc[ii].BadPinBuff, out_file, PatLoc[ii].FoundBadChannel );
          cprintf( out_file, "\n" );
       }
       cprintf ( out_file, "\n" );
     }
   }
   int kk;
   if( PatLoc != NULL ){    
       for( kk = 0; kk < NumPatLoc ; kk++ ) { 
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

void EVt_run_TIShmootalog( char** vol_char, EVO_Thread* thread, int active_thread, int start_row, EVO_Axis* x_axis,int num_xpoints, EV_String& x_unit, EVO_Axis* y_axis, int num_ypoints, double start_yval, double
resolution_y, EV_String& y_unit, EVO_MicroFlow* Uflow, evc_Search& Search_param, evc_Search& Setup_param, EV_Pgid& test_pins, FILE* out_file, TIHyperShmootalogAP::Output_format Outputformat, tr_float_t Multiplier, boolean checkmodestring, ev_SiteNumber site )
{
   if( tr_sp->reset_flag != EVs_RUN_MODE )
     return;
   ev_PatLocTable* PatLoc = NULL;
   PatLoc = new ev_PatLocTable[EVt_MAX_PAT_LOCS]; //Allocate an array of 88 structures
      
   evS_search_errors  search_status = EVS_NO_ERRORS;
   int NumPatLoc = 0;
   int xypoint = 0;
   double spec_yval = 0.0;
   int pat_num = start_row;
   char dispx_unit[10], dispy_unit[10];
   dispx_unit[0] = '\0';
   dispy_unit[0] = '\0';
   strcpy( dispx_unit, x_unit.getSafeString() );
   strcpy( dispy_unit, y_unit.getSafeString() );
   const char* revy_unit  =  strcmp( dispy_unit, "s" ) ? "s": "Hz";

   char xparambuf[256] = "";
   char yparambuf[256] = "";

   const char* xparamname = NULL;
   const char* yparamname = NULL;

   int systemratio = 1; 
   int interfaceratio = 1;
   boolean validratio = FALSE;
   EV_String modestr;
   EV_String sysfooter;
   EV_String memfooter;

   xparamname = EV_NS( ( *x_axis ).GetSendTo( 0, 0 ) );
   sprintf( xparambuf, "Parameter:%s%s%s ", "\"", EV_NS( xparamname ), "\"" );
   
   yparamname = EV_NS( ( *y_axis ).GetSendTo( 0, 0 ) );
   sprintf( yparambuf, "Parameter:%s%s%s ", "\"", EV_NS( yparamname ), "\"" );
   
   EV_String PatName;
   EVt_getpatname( pat_num, site, PatName );
   if( checkmodestring )
     EVt_getbusratios( PatName, systemratio , interfaceratio, validratio, modestr, sysfooter, memfooter );
   
   char *empty_string = new char[num_xpoints + 2];
   memset( empty_string, ' ' , num_xpoints + 1);
   empty_string[num_xpoints + 1] = '\0';

   cprintf( out_file, "\n Shmootalog Plot for Pattern Object:%-s\n", EV_NS( PatName.getSafeString() ) );

   if( test_pins.Valid() )
     cprintf( out_file, " Pins:%-s\n\n", EV_NS( test_pins.GetExprString() ) );
   boolean xflag = FALSE;
   int jj;
   int search_ycounter;
   int search_xcounter;
   for( jj = 0; jj < 10; jj++ ) {
      if( strspn( vol_char[jj]," " ) != num_xpoints + 1 ) {
      cprintf( out_file, " " );
      cprintf( out_file, "%s", vol_char[jj] );
      if( !xflag ){
        cprintf( out_file, " %s", EV_NS( xparambuf ) );
        xflag = TRUE;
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
   
   for( search_ycounter = 0; search_ycounter <= num_ypoints; search_ycounter++ ) { 
      cprintf( out_file, " " ); 
      Setup_param.Setup( search_ycounter, search_status );
      for( search_xcounter = 0; search_xcounter <= num_xpoints; search_xcounter++ ) {
         Search_param.Setup( search_xcounter, search_status );
         if( Uflow != NULL ){
           Uflow->Execute();
         }
         thread->SetPatRow( pat_num );
         evc_TestPatternControl TP( active_thread );
         TP.SetSiteNumber ( site );
         TP.Execute();     
         if( TP.GetLastResult() ) {
           cprintf( out_file, "*" ); 
         }        
         else {
           if( Outputformat == 0 || Outputformat == 2 ) 
	     cprintf( out_file, "%c", ev_ProcessPatLoc( TP, site, PatLoc, NumPatLoc, test_pins ) );
	   else
	     cprintf( out_file, "%c", ev_ProcessPatLoc_PinsOnly( TP, site, PatLoc, NumPatLoc, test_pins ) );
         }
         if( tr_sp->reset_flag != EVs_RUN_MODE )
           break;
      }
      Search_param.RestoreParameters();
      if( tr_sp->reset_flag != EVs_RUN_MODE )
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
   if( checkmodestring && validratio && ( tr_sp->reset_flag == EVs_RUN_MODE ) )
     cprintf( out_file, " %s""%s""%s""%-8s""%s""%-8s""%s""%-8s\n", EV_NS( empty_string ), "          ","  ", "CPU","  ", sysfooter.getSafeString(), "  ", memfooter.getSafeString()  );

   cprintf ( out_file, "\n" );
   Setup_param.RestoreParameters();
   thread -> SetPatRow(-1);
   int ii; 
   if( ( tr_sp->reset_flag == EVs_RUN_MODE ) && NumPatLoc > 0 ){
     if( Outputformat == 0 || Outputformat == 2 ) {
       cprintf( out_file, "%s" "%-3s  ""%-6s  ""%-8s  ""%-4s  ""%-60s\n"," ","Loc","Points","Count","Type","Offset" );
       cprintf( out_file, "%s" "%-3s  ""%-6s  ""%-8s  ""%-4s  ""%-60s\n"," ","---","------","-----","----","------" );
       for( ii = 0; ii < NumPatLoc; ii++ ) {
          if( tr_sp->reset_flag != EVs_RUN_MODE )
            break;
          int offset = 0;
          char pat_char = ' ';
          int  fail_pid = 0;
          offset = EVt_getfailinfo( PatLoc[ii], pat_char, fail_pid );
	  cprintf( out_file,"%s""%c%c%c  ""%-6d  ""%-8d  ""%cPM   ""%c%-s%c\n"," ", '\'', fail_chars[ii] ,'\'', PatLoc[ii].NumHits, PatLoc[ii].Count, pat_char, '\"', EV_NS( evc_RunTime::IDPatternVector( fail_pid, offset ) ), '\"');
	  if( Outputformat == 0 ) {
	    displaypins( PatLoc[ii].PinBuff, out_file );
            if( PatLoc[ii].FoundBadChannel == TRUE )
               displaypins( PatLoc[ii].BadPinBuff, out_file, PatLoc[ii].FoundBadChannel );
            
          }
          cprintf( out_file, "\n" );
       }
       cprintf ( out_file, "\n" );
     }
     else {
       cprintf( out_file, "%s" "%-3s  ""%-6s  ""%-4s\n"," ","Loc","Points","Type" );
       cprintf( out_file, "%s" "%-3s  ""%-6s  ""%-4s\n"," ","---","------","----" );
       for( ii = 0; ii < NumPatLoc; ii++ ) {
          if( tr_sp->reset_flag != EVs_RUN_MODE )
            break;
          int offset = 0;
          char pat_char = ' ';
          int  fail_pid = 0;
          offset = EVt_getfailinfo( PatLoc[ii], pat_char, fail_pid );
	  cprintf ( out_file,"%s""%c%c%c  ""%-6d  ""%cPM\n"," ", '\'', fail_chars[ii] , '\'', PatLoc[ii].NumHits, pat_char );
	  displaypins( PatLoc[ii].PinBuff, out_file );
          if( PatLoc[ii].FoundBadChannel == TRUE )
            displaypins( PatLoc[ii].BadPinBuff, out_file, PatLoc[ii].FoundBadChannel );
          cprintf( out_file, "\n" );
       }
       cprintf ( out_file, "\n" );
     }
   }
   int kk;
   if( PatLoc != NULL ){    
       for(  kk = 0; kk < NumPatLoc ; kk++ ) { 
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

void EVt_run_TIShmoo_thread ( char** vol_char, int active_thread, int start_row, int stop_row, EVO_Axis* x_axis,int num_xpoints, EV_String& x_unit, EVO_Axis* y_axis, int num_ypoints, double start_yval, double
resolution_y, EV_String& y_unit, EVO_MicroFlow* Uflow, evc_Search& Search_param, evc_Search& Setup_param,  EV_Pgid& test_pins, FILE* out_file, tr_float_t Multiplier, boolean checkmodestring, ev_SiteNumber site )
{
   if( tr_sp->reset_flag != EVs_RUN_MODE )
     return;

   evS_search_errors  search_status = EVS_NO_ERRORS;
   double spec_yval = 0.0;

   int systemratio = 1;
   int interfaceratio = 1;
   boolean validratio = FALSE; 
   boolean firstmodestring = TRUE;
   EV_String modestr;
   EV_String sysfooter;
   EV_String memfooter;
   int pat_num;
   if( checkmodestring ){
     for( pat_num = start_row; pat_num <= stop_row; pat_num++ ) {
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

   char dispx_unit[10], dispy_unit[10];
   dispx_unit[0] = '\0';
   dispy_unit[0] = '\0';
   strcpy( dispx_unit, x_unit.getSafeString() );
   strcpy( dispy_unit, y_unit.getSafeString() );
   const char* revy_unit  =  strcmp( dispy_unit, "s" ) ? "s": "Hz";

   char xparambuf[256] = "";
   char yparambuf[256] = "";

   const char* xparamname = NULL;
   const char* yparamname = NULL;

   xparamname = EV_NS( ( *x_axis ).GetSendTo( 0, 0 ) );
   sprintf( xparambuf, "Parameter:%s%s%s ", "\"", EV_NS( xparamname ), "\"" );
   
   yparamname = EV_NS( ( *y_axis ).GetSendTo( 0, 0 ) );
   sprintf( yparambuf, "Parameter:%s%s%s ", "\"", EV_NS( yparamname ), "\"" );
   
   char *empty_string = new char[num_xpoints + 2];
   memset( empty_string, ' ' , num_xpoints + 1 );
   empty_string[num_xpoints + 1] = '\0';

   cprintf( out_file, "\n Shmoo Plot for Thread Object:%-s\n", EV_NS( evc_RunTime::GetThreadName() ) );
   if( test_pins.Valid() )
     cprintf( out_file, " Pins:%-s\n\n", EV_NS( test_pins.GetExprString() ) );
  
   boolean xflag = FALSE;
   int jj;
   int search_ycounter;
   int search_xcounter;
   for(  jj = 0; jj < 10; jj++ ) {
      if( strspn( vol_char[jj]," ") != num_xpoints + 1 ) {
      cprintf( out_file, " " );
      cprintf( out_file, "%s", vol_char[jj] );
      if( !xflag ){
        cprintf( out_file, " %s", EV_NS( xparambuf ) );
        xflag = TRUE;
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
   
   for( search_ycounter = 0; search_ycounter <= num_ypoints; search_ycounter++ ) { 
      cprintf( out_file, " " ); 
      Setup_param.Setup( search_ycounter, search_status );
      for( search_xcounter = 0; search_xcounter <= num_xpoints; search_xcounter++ ) {
         Search_param.Setup( search_xcounter, search_status );
         if( Uflow != NULL ){
           Uflow->Execute();
         }
         evc_TestPatternControl TP( active_thread );
         TP.SetSiteNumber ( site );
         TP.Execute();     
         if( TP.GetLastResult() ) 
	   cprintf( out_file, "*" );
         else 
	   cprintf( out_file, "." );
         if( tr_sp->reset_flag != EVs_RUN_MODE )
           break;
      }
      Search_param.RestoreParameters();
      if( tr_sp->reset_flag != EVs_RUN_MODE )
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
   if( checkmodestring && validratio && ( tr_sp->reset_flag == EVs_RUN_MODE ) )
     cprintf( out_file, " %s""%s""%s""%-8s""%s""%-8s""%s""%-8s\n", EV_NS( empty_string ), "          ","  ", "CPU","  ", sysfooter.getSafeString(), "  ", memfooter.getSafeString()  );

   Setup_param.RestoreParameters();
   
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

void EVt_run_TIShmoo( char** vol_char, EVO_Thread* thread, int active_thread, int start_row, EVO_Axis* x_axis,int num_xpoints, EV_String& x_unit, EVO_Axis* y_axis, int num_ypoints, double start_yval, double
resolution_y, EV_String& y_unit, EVO_MicroFlow* Uflow, evc_Search& Search_param, evc_Search& Setup_param,  EV_Pgid& test_pins, FILE* out_file, tr_float_t Multiplier, boolean checkmodestring, ev_SiteNumber site )
{
   if( tr_sp->reset_flag != EVs_RUN_MODE )
     return;

   evS_search_errors  search_status = EVS_NO_ERRORS;

   double spec_yval = 0.0;
  
   int systemratio = 1;
   int interfaceratio = 1;
   boolean validratio = FALSE;
   EV_String modestr;
   EV_String sysfooter;
   EV_String memfooter;
   
   char dispx_unit[10], dispy_unit[10];
   dispx_unit[0] = '\0';
   dispy_unit[0] = '\0';
   strcpy( dispx_unit, x_unit.getSafeString() );
   strcpy( dispy_unit, y_unit.getSafeString() );
   const char* revy_unit  =  strcmp( dispy_unit, "s" ) ? "s": "Hz";

   char xparambuf[256] = "";
   char yparambuf[256] = "";

   const char* xparamname = NULL;
   const char* yparamname = NULL;

   xparamname = EV_NS( ( *x_axis ).GetSendTo( 0, 0 ) );
   sprintf( xparambuf, "Parameter:%s%s%s ", "\"", EV_NS( xparamname ), "\"" );
   
   yparamname = EV_NS( ( *y_axis ).GetSendTo( 0, 0 ) );
   sprintf( yparambuf, "Parameter:%s%s%s ", "\"", EV_NS( yparamname ), "\"" );
   
   EV_String PatName;
   EVt_getpatname( start_row, site, PatName );
   if( checkmodestring )
     EVt_getbusratios( PatName, systemratio , interfaceratio, validratio, modestr, sysfooter, memfooter );
   
   char *empty_string = new char[num_xpoints + 2];
   memset( empty_string, ' ' , num_xpoints + 1 );
   empty_string[num_xpoints + 1] = '\0';

   cprintf( out_file, "\n Shmoo Plot for Pattern Object:%-s\n", EV_NS( PatName.getSafeString() ) );

   if( test_pins.Valid() )
     cprintf( out_file, " Pins:%-s\n\n", EV_NS( test_pins.GetExprString() ) );
  
   boolean xflag = FALSE;
   int jj;
   int search_ycounter;
   int search_xcounter;
   for(  jj = 0; jj < 10; jj++ ) {
      if( strspn( vol_char[jj]," ") != num_xpoints + 1 ) {
      cprintf( out_file, " " );
      cprintf( out_file, "%s", vol_char[jj] );
      if( !xflag ){
        cprintf( out_file, " %s", EV_NS( xparambuf ) );
        xflag = TRUE;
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
   
   for( search_ycounter = 0; search_ycounter <= num_ypoints; search_ycounter++ ) { 
      cprintf( out_file, " " ); 
      Setup_param.Setup( search_ycounter, search_status );
      for( search_xcounter = 0; search_xcounter <= num_xpoints; search_xcounter++ ) {
         Search_param.Setup( search_xcounter, search_status );
         if( Uflow != NULL ){
           Uflow->Execute();
         }
         thread->SetPatRow( start_row ); // pattern row selected  for shmoo
         evc_TestPatternControl TP( active_thread );
         TP.SetSiteNumber ( site );
         TP.Execute();     
         if( TP.GetLastResult() ) 
	   cprintf( out_file, "*" );
         else 
	   cprintf( out_file, "." );
         if( tr_sp->reset_flag != EVs_RUN_MODE )
           break;
      }
      Search_param.RestoreParameters();
      if( tr_sp->reset_flag != EVs_RUN_MODE )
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
   if( checkmodestring && validratio && ( tr_sp->reset_flag == EVs_RUN_MODE ) )
     cprintf( out_file, " %s""%s""%s""%-8s""%s""%-8s""%s""%-8s\n", EV_NS( empty_string ), "          ","  ", "CPU","  ", sysfooter.getSafeString(), "  ", memfooter.getSafeString()  );
   Setup_param.RestoreParameters();
   thread -> SetPatRow(-1);

   delete[] empty_string;
   empty_string = NULL;

   return;
}

//##########################TIHyperShmootalogAP_engine########################### 
//#                                                                            #
//# This function resolves all parameters and calls appropriate Shmoo routine  #
//# to run the shmoo/shmootalog/HyperShmoo/HyperShmootalog plot                #
//#                                                                            #
//##############################################################################

boolean TIHyperShmootalogAP_engine( EVO_Axis* x_axis, EVO_Axis* y_axis, EVO_MicroFlow* Uflow, EVO_Thread* thread, int active_thread, int start_row,
int stop_row, FILE* out_file, TIHyperShmootalogAP::Shmoo_mode Shmoomode, TIHyperShmootalogAP::Output_format Outputformat, boolean Shmoothread, boolean Shmootalogthread, tr_float_t Multiplier, ev_SiteNumber site )
{
   if( tr_sp->reset_flag != EVs_RUN_MODE )
     return ( FALSE );
   /* Commented out to help prevent hangups on resetting shmoos -- 050621 */
   //   EV_FifoSwitch switch_fifo( __FILE__, __LINE__ );//Added 1217 
   
   EV_String x_unit = x_axis -> GetVarianceUnit( 0 );         // parameter variance unit 
   EV_String y_unit = y_axis -> GetVarianceUnit( 0 );         // parameter variance unit
  
   int num_xpoints = x_axis -> GetNumOfDataPoints();
   int num_ypoints = y_axis -> GetNumOfDataPoints();
  
   double start_xval      =  x_axis -> GetStartValue( 0 );            // start value
   double start_yval      =  y_axis -> GetStartValue( 0 );            // start value
  
   double stop_xval       = x_axis -> GetStopValue( 0 );             // stop value
   double stop_yval       = y_axis -> GetStopValue( 0 );             // stop value
  
   double resolution_x     = num_xpoints ? ( stop_xval - start_xval )/num_xpoints : stop_xval - start_xval;
   double resolution_y     = num_ypoints ? ( stop_yval - start_yval )/num_ypoints : stop_yval - start_yval;
  
  
  
  
   char testbuffer[256] = "";
   int col = ev_RunTime.GetTMColumn(); 
   sprintf( testbuffer, "%s/%s", EV_NS( evc_RunTime::GetTestObjectName () ),EV_NS( evc_RunTime::GetTestColTitle( col ) ) );
  
   char threadbuffer[256] = "";
   sprintf( threadbuffer, "%s/%s", EV_NS( evc_RunTime::GetPatternSequenceName() ), EV_NS( evc_RunTime::GetThreadName() )  );
  
   char* testname = NULL;
   char* levelsname = NULL; 
   const char* maskname = NULL;
   const char* catname = NULL;
   int jj; 
   testname =  EV_NS( evc_RunTime::GetTestObjectName () );
   EVO_OldTest* testobj     = ( EVO_OldTest* ) TR_FindSymbol( testname, EV_TEST );
  
   BaseSymbol * argobj = testobj -> GetArrayArgObjPtr( 3, col ); // levels is in 4th row i.e 3rd index
   if( argobj != NULL && argobj -> GetType() == EV_LEVELS ) 
     levelsname = EV_NS( argobj -> GetName() );
  	  
  
   if( levelsname == NULL ) {	  
     int numentries = testobj -> GetNumOfSetupObjects( EVT_ON_ENTRY );
     for( jj = 0; jj < numentries ; jj++ ) {
        BaseSymbol* entryobj =  testobj -> GetSetupObject( EVT_ON_ENTRY, jj );
        if( entryobj != NULL && entryobj -> GetType() == EV_LEVELS )
      	  levelsname = EV_NS( entryobj -> GetName() );
     }	 
   }
  
       
   char xspecbuffer[256] = "";
   char yspecbuffer[256] = "";
   const char* xspecname = NULL;
   const char* yspecname = NULL;
   const char* xparamname = NULL;
   const char* yparamname = NULL;
   const char* xcatname = NULL;
   const char* ycatname = NULL;
   const char* xmaskname = NULL;
   const char* ymaskname = NULL;
   int i;
   xparamname = EV_NS( ( *x_axis ).GetSendTo( 0, 0 ) );
   EVO_Parameter* xparamobj     = ( EVO_Parameter* ) TR_FindSymbol( xparamname, EV_PARAM )  ;
   if( xparamobj == NULL ) {
     Expr* xexpr = BaseSymbol::ExprLookup( ( *x_axis ).GetSendTo(0, 0) );
     if( xexpr != NULL ) {
       int numxdesc = xexpr -> NumberDirectDescendents() ;
       for( i = 0; i < numxdesc ; i++ ){
          Expr* descxexpr = xexpr -> GetDirectDescendent( i );
          if( descxexpr != NULL ) {
            BaseSymbol* descxsymb = descxexpr -> GetBaseSymbol();
            if( descxsymb != NULL && descxsymb -> GetType() == EV_PARAM ){
              const char* paramx_name = EV_NS( descxsymb -> GetName() );
              xparamobj = ( EVO_Parameter* ) TR_FindSymbol( paramx_name, EV_PARAM )  ;
              break;
            }
          }
       }
     }
   }
   if( xparamobj != NULL ){
     EVO_Spec* xspecobj = xparamobj -> GetParentSpec();
     if( xspecobj != NULL ) {
       xspecname = EV_NS( xspecobj -> GetName() ) ;
       int xcatnum = xspecobj -> GetActiveCategory();
       xcatname = xspecobj -> GetCategoryName( xcatnum );
       const EVO_Mask* xmaskobj = xspecobj -> GetActiveMask();
       xmaskname = xmaskobj != NULL ? EV_NS( xmaskobj -> GetName() ) : NULL;
     }
   }   
   sprintf( xspecbuffer, "%s/%s/%s", EV_NS( xspecname ), EV_NS( xcatname ), EV_NS( xmaskname ) );
   
   yparamname = EV_NS( ( *y_axis ).GetSendTo( 0, 0 ) );
   EVO_Parameter* yparamobj     = ( EVO_Parameter* ) TR_FindSymbol( yparamname, EV_PARAM );
   if( yparamobj == NULL ) {
     Expr* yexpr = BaseSymbol::ExprLookup( ( *y_axis ).GetSendTo(0, 0) );
     if( yexpr != NULL ) {
       int numydesc = yexpr -> NumberDirectDescendents() ;
       for( i = 0; i < numydesc ; i++ ){
          Expr* descyexpr = yexpr -> GetDirectDescendent( i );
          if( descyexpr != NULL ) {
            BaseSymbol* descysymb = descyexpr -> GetBaseSymbol();
            if( descysymb != NULL && descysymb -> GetType() == EV_PARAM ){
              const char* paramy_name = EV_NS( descysymb -> GetName() );
              yparamobj = ( EVO_Parameter* ) TR_FindSymbol( paramy_name, EV_PARAM )  ;
              break;
            }
          }
       }
     }
   }
   if( yparamobj != NULL) {
     EVO_Spec* yspecobj = yparamobj -> GetParentSpec();
     if( yspecobj!= NULL) {
       yspecname = EV_NS( yspecobj -> GetName());
       int ycatnum = yspecobj -> GetActiveCategory();
       ycatname = yspecobj -> GetCategoryName( ycatnum );
       const EVO_Mask* ymaskobj = yspecobj -> GetActiveMask();
       ymaskname = ymaskobj != NULL ? EV_NS( ymaskobj -> GetName() ) : NULL;
     }
   }   
   sprintf( yspecbuffer, "%s/%s/%s", EV_NS( yspecname ), EV_NS( ycatname ), EV_NS( ymaskname ) );

  
   cprintf( out_file, "\n******TIHyperShmootalogAP with the following parameters:\n\n" );
   
   if( x_unit.isEmpty() ) {
     cprintf( out_file, " X-axis Start value     :" "%-23s\n", EV_NS( EVt_return_float_string( "", start_xval, x_unit ) ) );    
     cprintf( out_file, " X-axis Stop value      :" "%-23s\n", EV_NS( EVt_return_float_string( "", stop_xval, x_unit ) ) );
     cprintf( out_file, " X-axis Resolution      :" "%-23s\n", EV_NS( EVt_return_float_string( "", fabs( resolution_x ), x_unit ) ) );
   }
   else {
     cprintf( out_file, " X-axis Start value     :" "%-23s\n", EV_NS( EVt_get_float_string( "", start_xval, x_unit ) ) );    
     cprintf( out_file, " X-axis Stop value      :" "%-23s\n", EV_NS( EVt_get_float_string( "", stop_xval, x_unit ) ) );
     cprintf( out_file, " X-axis Resolution      :" "%-23s\n", EV_NS( EVt_get_float_string( "", fabs( resolution_x ), x_unit ) ) );
   }
   cprintf( out_file, " X-axis Specs           :" "  %-s\n", EV_NS( xspecbuffer ) );
   
   if( y_unit.isEmpty() ) {
     cprintf( out_file, " Y-axis Start value     :" "%-23s\n", EV_NS( EVt_return_float_string( "", start_yval, y_unit ) ) );    
     cprintf( out_file, " Y-axis Stop value      :" "%-23s\n", EV_NS( EVt_return_float_string( "", stop_yval, y_unit ) ) );
     cprintf( out_file, " Y-axis Resolution      :" "%-23s\n", EV_NS( EVt_return_float_string( "", fabs( resolution_y ), y_unit ) ) );
   }
   else {
     cprintf( out_file, " Y-axis Start value     :" "%-23s\n", EV_NS( EVt_get_float_string( "", start_yval, y_unit ) ) );    
     cprintf( out_file, " Y-axis Stop value      :" "%-23s\n", EV_NS( EVt_get_float_string( "", stop_yval, y_unit ) ) );
     cprintf( out_file, " Y-axis Resolution      :" "%-23s\n", EV_NS( EVt_get_float_string( "", fabs( resolution_y ), y_unit ) ) );
   }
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
   
   boolean checkmodestring = FALSE;
   if( Multiplier == TR_NO_FLOAT ) {
     checkmodestring = TRUE;
     Multiplier = 1;
   }                                           
   
   EV_Pgid test_pins = ev_RunTime.GetTMPins ();
   evc_Pgid evc_test_pins( test_pins );
   if( test_pins.Valid() )
     evc_RunTime::MaskUntestedPins( evc_test_pins ); 
  
      
   sprintf( EVt_msg, "TIHyperShmootalogAP_dep_%s_%s_%d_", EV_NS(evc_RunTime::GetMicroFlowName()), EV_NS(EV_CURTP->GetMajorId()), evc_RunTime::GetActiveMicroFlowRow() + 1 );
   evc_Search   Search_param( EVt_msg, x_axis, MF_minor_id );
   

   sprintf( EVt_msg, "TIHyperShmootalogAP_indep_%s_%s_%d_", EV_NS(evc_RunTime::GetMicroFlowName()), EV_NS(EV_CURTP->GetMajorId()), evc_RunTime::GetActiveMicroFlowRow() + 1 );
   evc_Search   Setup_param( EVt_msg, y_axis, MF_minor_id );
   
   int num_xypoints = ( num_ypoints + 1 ) * ( num_xpoints + 1 );
  
   char **vol_char = NULL; // Two dimensional array for X-axis header
   vol_char = new char* [10];    // Assumed x axis values wont take more than 9 characters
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
   int search_xcounter;
  // int search_ycounter;  
   for( search_xcounter = 0; search_xcounter <= num_xpoints; search_xcounter++ ){

      strcpy( vol_string, EVt_return_float_string( "", start_xval + resolution_x*search_xcounter , x_unit ) ); 
      for( i = 0; i < 10; i++)
         vol_char[i][search_xcounter] = vol_string[i]; //copy each x axis point value to X-axis header 2D array
      
   } 
   
   
   switch( Shmoomode ) {
        case 0 : if( !Shmoothread )
		   EVt_run_TIShmoo( vol_char, thread, active_thread, start_row, x_axis, num_xpoints, x_unit, y_axis, num_ypoints, start_yval, resolution_y, y_unit, Uflow, Search_param, Setup_param, test_pins, out_file, Multiplier,checkmodestring, site );
		 else
	           EVt_run_TIShmoo_thread( vol_char, active_thread, start_row, stop_row, x_axis, num_xpoints, x_unit, y_axis, num_ypoints, start_yval, resolution_y, y_unit, Uflow, Search_param, Setup_param, test_pins, out_file, Multiplier, checkmodestring, site );
		 break;
	case 1 : if( !Shmootalogthread )
                   EVt_run_TIShmootalog( vol_char, thread, active_thread, start_row, x_axis, num_xpoints, x_unit, y_axis, num_ypoints, start_yval, resolution_y, y_unit, Uflow, Search_param, Setup_param, test_pins, out_file, Outputformat, Multiplier, checkmodestring, site );
		 else
	           EVt_run_TIShmootalog_thread( vol_char, active_thread, start_row, stop_row, x_axis, num_xpoints, x_unit, y_axis, num_ypoints, start_yval, resolution_y, y_unit, Uflow, Search_param, Setup_param, test_pins, out_file, Outputformat, Multiplier, checkmodestring, site );
		 break;
	case 2 : EVt_run_TIHyperShmoo( point_char, vol_char, thread, active_thread, start_row, stop_row, x_axis, num_xpoints, x_unit, y_axis, num_ypoints, start_yval, resolution_y, y_unit, Uflow, Search_param, Setup_param, test_pins, out_file, Multiplier, checkmodestring, site );
	         break;
	case 3 : EVt_run_TIHyperShmootalogAP( point_char, vol_char,thread, active_thread, start_row, stop_row, x_axis, num_xpoints, x_unit, y_axis, num_ypoints, start_yval, resolution_y, y_unit, Uflow, Search_param, Setup_param, test_pins, out_file, Outputformat, Multiplier, checkmodestring, site );
		 break;
   }
  
   int ii; 
   if( point_char != NULL ) {    
     for( ii = 0; ii < stop_row + 1; ii++ ){
        if( point_char[ii]  != NULL ){
	  delete[] point_char[ii];
          point_char[ii] = NULL;
        }
     }
   }
   delete[] point_char;
   point_char = NULL;
  
   if( vol_char != NULL ) {    
     for( ii = 0; ii < 10; ii++ ){
        if( vol_char[ii]  != NULL ){
	  delete[] vol_char[ii];
          vol_char[ii] = NULL;
        }
     }
   }
   delete[] vol_char;
   vol_char = NULL;
  
   if( tr_sp->reset_flag != EVs_RUN_MODE ) 
      return ( FALSE );
   
   return( TRUE );
  
}

  
//#########################Execute#########################################
//#                                                                       #
//#  This is the actual main MicroFlowMethod function.                    #
//#                                                                       #
//#########################################################################

ev_multi_boolean TIHyperShmootalogAP::Execute( void )
{
   //############## Run common initialization routine:
    
   if( !EVt_MF_initialization( (evm_BaseMFMethod*)this, TM_FUNCTIONAL, "TIHyperShmootalogAP" ) )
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
   EVO_MicroFlow*  Uflow = NULL;
   EVO_PSeq*       pseq;
   EVO_Thread*     thread;
   int             active_thread ;                                 // active pattern index
   int             num_pat_rows = 1;                               // number of pattern rows in the active thread
   char*           pseq_name = NULL ;                              // pattern sequence name
   FILE*           out_file;                                       // output file handle for FreqSort_to_Log mode
   boolean         Shmoothread = FALSE;
   boolean         Shmootalogthread = FALSE;
   ev_multi_boolean result = ( ev_multi_boolean ) FALSE;
  
 //####### Get and check the axis information

   x_axis = ( EVO_Axis* )X_axis_setup;                             // enVision++ axis object
   y_axis = ( EVO_Axis* )Y_axis_setup;
   if( Microflow_setup != NULL ) {
      Uflow = ( EVO_MicroFlow* )Microflow_setup;
   }

            
 //#######  Get and Check the Pattern index . See if local Pattern index is used or Global.
    
   pseq_name = ( char* )evc_RunTime::GetPatternSequenceName();      // active pattern sequence name 
   pseq      = ( EVO_PSeq* ) TR_FindSymbol( pseq_name, EV_PAT_SEQ ); // enVision++ pattern sequence object 
    
  
   active_thread = pseq->GetActiveThreadIndex();                // pattern index from test / pattern sequence
  
        
 //#######  Get the number of rows in the active thread object 
   
    
   thread   = pseq->GetThread( active_thread );                     // enVision++ active thread object
   EVO_GenericExec & Gen_exec = thread -> GetExec ();
   num_pat_rows = Gen_exec.GetNumPatRows ();                       // number of pattern rows
 
 
   if( Start_patrow == TR_NO_INT && Shmoomode == 0 )
     Shmoothread = TRUE;
   else if ( Start_patrow == TR_NO_INT && Shmoomode == 1 )
     Shmootalogthread = TRUE;

  //#######  Get and Check the Start / End pattern rows. See if only a subset of the thread is to be run.

   if( Start_patrow == TR_NO_INT  ) 
     Start_patrow = 0;                                           // default value for start pattern row 
  
   else if( ( Start_patrow < 0 ) || ( Start_patrow > num_pat_rows - 1 ) ) {
     sprintf( EVt_msg,"Starting Pattern Row (%d) is out of Range\nMust be 0 or smaller than total number of rows(%d) .",Start_patrow, num_pat_rows );
     EVm_error( EVt_msg,__FILE__, __LINE__ );
     return( ( ev_multi_boolean)FALSE );
   }
            
   if( End_patrow == TR_NO_INT )         
     End_patrow = num_pat_rows - 1;                              // default value for stop pattern row
    
   else if( ( End_patrow < Start_patrow ) || ( End_patrow > num_pat_rows - 1 ) ) {
     sprintf( EVt_msg,"Ending Pattern Row (%d )is out of Range. Must be smaller than total\nnumber of rows (%d )and greater then Starting Pattern Row (%d).", End_patrow, num_pat_rows, Start_patrow );
     EVm_error( EVt_msg, __FILE__, __LINE__ );
     return( ( ev_multi_boolean)FALSE );
   } 
  
  //----- Guarantee that pattern is not in continuous mode:
  
   if( EVt_pattern_in_continuous_mode() ) {
     EVm_error( "Cannot search with pattern in continuous mode.", __FILE__, __LINE__ );
     return( ( ev_multi_boolean)FALSE );
   }
  
    
  //###### Open output file
  
   if( Filename != NULL )
     out_file = EVt_open_out_file( Filename, __FILE__, __LINE__ ); // output file for log
   else
     out_file = NULL;
  
  //####### Turn off Datalog if its on

   const int maxdlogs = 10;
   boolean changed_dlogstr = FALSE;
   boolean changed_GlobalDlog = FALSE;
   EV_FILTER_TYPE GlobalDlog;
   int dlogN;
 
   if( evc_RunTime::GetDatalogState() != EVC_DATALOG_OFF ) {
     if( ( EV_CURTP -> GetDlogFilter() ) != EV_FILTER_OFF ) {
       GlobalDlog = EV_CURTP -> GetDlogFilter();
       EV_CURTP -> SetDlogFilter ( EV_FILTER_OFF );
       changed_GlobalDlog = TRUE;
     }
     
     EVO_DLMid1d *immed = EV_CURTP -> GetImmediateArray();
     EVO_DLMid1d *buff = EV_CURTP -> GetBufferedArray();
     for( dlogN = 0; dlogN < maxdlogs ; dlogN++ ) {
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
      set_active_sites( EVs_Search_site, __FILE__, __LINE__, "TIHyperShmootalogAP" );
      result[EVs_Search_site] = TIHyperShmootalogAP_engine( x_axis, y_axis, Uflow, thread, active_thread, Start_patrow, End_patrow, out_file, Shmoomode, Outputformat, Shmoothread, Shmootalogthread, Multiplier, EVs_Search_site  ); 
      char  stop_date_stamp[25] = "";
      time_t stop_time = time( ( time_t * )0 );
      struct tm *sts = localtime( &stop_time );
      strftime( stop_date_stamp, sizeof( stop_date_stamp ), "%a %b %d %T %Y", sts );
      cprintf( out_file, "\n Stop Time:%s\n",stop_date_stamp );
   }
   set_active_sites( present_sites, __FILE__, __LINE__, "TIHyperShmootalogAP" );
  
//#######  Turn Datalog back to original state

   if( changed_dlogstr == TRUE )
     EV_CURTP -> CheckAndUnjamDlogFilters ();

   if( changed_GlobalDlog == TRUE )
     EV_CURTP -> SetDlogFilter ( GlobalDlog );
  
   if( out_file != ( FILE* )NULL ) {
     cprintf( out_file,"\n -----> Data output to file and closed.\n" );
     fclose( out_file );
   }
   else
     cprintf( out_file,"\n -----> No File to open.\n" );
  
   return( result ); 
  
} // TIHyperShmootalogAP::Execute */

//------------------------------------------------------------------------------
void TIHyperShmootalogAP::StartUp( void )
{
} // TIHyperShmootalogAP::StartUp */

//------------------------------------------------------------------------------
boolean TIHyperShmootalogAP::ParamCheck( void )
{
   if( EVt_invalid_axis_object( ( EVO_Axis* )X_axis_setup, -1, __FILE__, __LINE__) ) 
     return( FALSE );
   if( EVt_invalid_axis_object( ( EVO_Axis* )Y_axis_setup, -1, __FILE__, __LINE__) ) 
     return( FALSE );
   return(( boolean )TRUE );  
} // TIHyperShmootalogAP::ParamCheck */

//------------------------------------------------------------------------------
void TIHyperShmootalogAP::Reset( void )
{
} // TIHyperShmootalogAP::Reset */

//------------------------------------------------------------------------------
const char* TIHyperShmootalogAP::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TIHyperShmootalogAP::CompileDate */

