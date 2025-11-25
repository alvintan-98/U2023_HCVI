//******************************************************************************
//
//  Module : FailBlockNumber.cxx
//  Purpose: Source file for FailBlockNumber
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "FailBlockNumber.hxx"
#include "FailBlockNumber.mid"
#include "RunTimeData.hxx"
#define BUFFER_DATA_SIZE 1024
#define BUFSIZE 512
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
     int ii = 0;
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

static const char* GetBlockName( int pat_num, ev_SiteNumber site)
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
   	strcpy( PatName1, PatName );
	break;
      }	
   if( Info[ii].EBlock ) block++;
   }
   return( PatName1 );
}
//------------------------------------------------------------------------------
boolean FailBlockNumber::Execute( void )
{
   FILE* out_file;
   if(( FileName.isEmpty() != 0 ) || ( FileName.locate(' ') != -1 ))  {
     EVm_error( "Please specify valid filename for FailBlockNumber datalogging.", __FILE__, __LINE__ );
     return( (boolean)FALSE );
   }
   else
     out_file = EVt_open_out_file( FileName, __FILE__, __LINE__ ); // output file for log

   if( out_file == NULL )
     return ( ( boolean )FALSE );
   
   VIntArray storage, failpids;

   int num_rows = evc_RunTime:: GetExecutionRecord( storage, 1 );
   ev_ThreadConfig* Info = ( ev_ThreadConfig* ) storage.GetArray ();
   
   int nfails = evc_RunTime::GetFailingPatterns ( failpids, 1 );

   char testbuffer[256] = "";
   int col = ev_RunTime.GetTMColumn(); 
   sprintf( testbuffer, "%s/%s", EV_NS( evc_RunTime::GetTestObjectName () ),EV_NS( evc_RunTime::GetTestColTitle( col ) ) );
  
   char threadbuffer[256] = "";
   sprintf( threadbuffer, "%s/%s", EV_NS( evc_RunTime::GetPatternSequenceName() ), EV_NS( evc_RunTime::GetThreadName() )  );

   fprintf( out_file, "\nTest/Column            :" "  %-s", EV_NS( testbuffer ) );
   fflush( out_file );

   fprintf( out_file, "\nPatternSequence/Thread :" "  %-s", EV_NS( threadbuffer ) );
   fflush( out_file );

   char PatName[200], BlockName[200];
   PatName[0] = '\0';
   BlockName[0] = '\0';
   int *pids = failpids.GetArray ();
   boolean nofails = TRUE;
   int block = 0;
   int32 passcount =0;
   int32 failcount =0;
   double result;
   char ExprToSendBlockName[BUFSIZE];
   char ExprToReceiveBlockName[BUFSIZE];
   char ExprToSendPassCount[BUFSIZE];
   char ExprToSendFailCount[BUFSIZE];
   char ExprToReceivePassCount[BUFSIZE];
   char ExprToReceiveFailCount[BUFSIZE];
   char testcolname[256] = ""; 
   sprintf( testcolname, "%s", EV_NS( evc_RunTime::GetTestColTitle( col ) ) ); 

   for( int jj = 0; jj < num_rows; jj++ ) { 
      const char* PatName1 = evc_RunTime::GetPatternName ( Info[jj].Pid );
      if( ( PatName1 != NULL ) && ( Info[jj].Stat == PASS ) ){ 
         if(nofails && Info[jj].EBlock){
           strncpy( BlockName,GetBlockName(block,1),29);
           BlockName[29] = '\0';
           fprintf( out_file,"\nPassBlockNo = %d  PassBlockName = %c%s%c",block ,'\"',BlockName,'\"');
           fflush( out_file );
           sprintf(ExprToSendBlockName,"TWPDLDataLogVariable('%s_%d',%d, TWDataType:TWMinimumData)",testcolname, block, 1);
           if ( InstantExpr((const char*)ExprToSendBlockName,EXPR_ANY,result,ExprToReceiveBlockName,BUFSIZE)){}
           else{
           }
           passcount++;
         }
      }
      if( ( PatName1 != NULL ) && ( Info[jj].Stat == FAIL ) ){
         nofails = FALSE; 
         for( int ii = 0; ii < nfails; ii++ ) {
            if ( Info[jj].Pid == pids[ii] ) { 
              strcpy( PatName, PatName1 );
              strncpy( BlockName,GetBlockName(block,1),29);
              BlockName[29] = '\0';
              fprintf( out_file,"\nFailBlockNo = %d  FailBlockName = %c%s%c  FailPatternName = %c%s%c",block ,'\"',BlockName,'\"','\"',PatName,'\"');
              fflush( out_file );
              sprintf(ExprToSendBlockName,"TWPDLDataLogVariable('%s_%d',%d, TWDataType:TWMinimumData)", testcolname, block, 0);
              if ( InstantExpr((const char*)ExprToSendBlockName,EXPR_ANY,result,ExprToReceiveBlockName,BUFSIZE)){}
              else{
              }
              failcount++;
              break;
            }
   	 }
      }	
      if( Info[jj].EBlock ){
         block++;
         nofails = TRUE;
      }
   }
   fprintf( out_file,"\nTotal Pass Diags : %d",passcount);
   fflush( out_file );
   fprintf( out_file,"\nTotal Fail Diags : %d",failcount);
   fflush( out_file );

   sprintf(ExprToSendPassCount,"TWPDLDataLogVariable('Total_Func_Pass',%d, TWDataType:TWMinimumData)",passcount );
   sprintf(ExprToSendFailCount,"TWPDLDataLogVariable('Total_Func_Fail',%d, TWDataType:TWMinimumData)",failcount );
   if ( InstantExpr((const char*)ExprToSendPassCount,EXPR_ANY,result,ExprToReceivePassCount,BUFSIZE)){}
   else{
   }
   if ( InstantExpr((const char*)ExprToSendFailCount,EXPR_ANY,result,ExprToReceiveFailCount,BUFSIZE)){}
   else{
   }
   fclose( out_file );
   return(( boolean )TRUE ); 
} // FailBlockNumber::Execute */

//------------------------------------------------------------------------------
void FailBlockNumber::ProgramLoad( void )
{
} // FailBlockNumber::ProgramLoad */

//------------------------------------------------------------------------------
void FailBlockNumber::ProgramUnLoad( void )
{
} // FailBlockNumber::ProgramUnLoad */

//------------------------------------------------------------------------------
void FailBlockNumber::ProcessStart( void )
{
} // FailBlockNumber::ProcessStart */

//------------------------------------------------------------------------------
void FailBlockNumber::ProcessEnd( void )
{
} // FailBlockNumber::ProcessEnd */

//------------------------------------------------------------------------------
void FailBlockNumber::ResetRecover( void )
{
} // FailBlockNumber::ResetRecover */

//------------------------------------------------------------------------------
const char* FailBlockNumber::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // FailBlockNumber::CompileDate */

