//******************************************************************************
//
//  Module : FailBlockCount.cxx
//  Purpose: Source file for FailBlockCount
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "FailBlockCount.hxx"
#include "FailBlockCount.mid"
#include <TestProg.hxx>
#include <RunTimeData.hxx>

#define BUFFER_DATA_SIZE 1024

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

void GetDevId( FILE* out_file ) 
{
   EVO_Parameter* devlot_param     = ( EVO_Parameter* ) TR_FindSymbol( "devlot", EV_PARAM )  ;
   EVO_Parameter* devwaf_param     = ( EVO_Parameter* ) TR_FindSymbol( "devwaf", EV_PARAM )  ;
   EVO_Parameter* devx_param     = ( EVO_Parameter* ) TR_FindSymbol( "devx", EV_PARAM )  ;
   EVO_Parameter* devy_param     = ( EVO_Parameter* ) TR_FindSymbol( "devy", EV_PARAM )  ;
   
   if( devlot_param != NULL ){
     Expr* devlot_expr  =  devlot_param -> GetExpr(EVO_Parameter::SELECTED);
     if( devlot_expr != NULL ){
       int32 devlot_value = devlot_expr->GetValue();
       if( devlot_value != 2147483647 )
         fprintf( out_file,"\n\nDie ID Lot   : %d", devlot_value );
       else 
         fprintf( out_file,"\n\nDie ID Lot   : %s", "???" );
     }
     else
       fprintf( out_file,"\n\nDie ID Lot   : %s", "???" );
   }
   else
       fprintf( out_file,"\n\nDie ID Lot   : %s", "???" );
   
   if( devwaf_param != NULL ){
     Expr* devwaf_expr  =  devwaf_param -> GetExpr(EVO_Parameter::SELECTED);
     if( devwaf_expr != NULL ){
       int32 devwaf_value = devwaf_expr->GetValue();
       if( devwaf_value != 2147483647 )
         fprintf( out_file,"\nWafer No     : %d", devwaf_value );
       else
         fprintf( out_file,"\nWafer No     : %s", "???" );
     }
     else
       fprintf( out_file,"\nWafer No     : %s", "???" );
   }
   else
       fprintf( out_file,"\nWafer No     : %s", "???" );
   
   if( devx_param != NULL ){
     Expr* devx_expr  =  devx_param -> GetExpr( EVO_Parameter::SELECTED );
     if( devx_expr != NULL ){
       int32 devx_value = devx_expr->GetValue();
       if( devx_value != 2147483647 )
         fprintf( out_file,"\nDie ID x     : %d", devx_value );
       else
         fprintf( out_file,"\nDie ID x     : %s", "???" );
     }
     else
       fprintf( out_file,"\nDie ID x     : %s", "???" );
   }
   else
       fprintf( out_file,"\nDie ID x     : %s", "???" );
   
   if( devy_param != NULL ){
     Expr* devy_expr  =  devy_param -> GetExpr(EVO_Parameter::SELECTED);
     if( devy_expr != NULL ){
       int32 devy_value = devy_expr->GetValue();
       if( devy_value != 2147483647 )
         fprintf( out_file,"\nDie ID y     : %d", devy_value );
       else
         fprintf( out_file,"\nDie ID y     : %s", "???" );
     }
     else
       fprintf( out_file,"\nDie ID y     : %s", "???" );
   }
   else
       fprintf( out_file,"\nDie ID y     : %s", "???" );
   
   return;
   
} 

//------------------------------------------------------------------------------
boolean FailBlockCount::Execute()
{
   
   boolean failblock = FALSE;
   int failblockcounter = EV_CURTP -> GetCounter ( 0 );

   VIntArray storage, failpids;

   int num_rows = evc_RunTime:: GetExecutionRecord( storage, 1 );
   ev_ThreadConfig* Info = ( ev_ThreadConfig* ) storage.GetArray ();
   
   int nfails = evc_RunTime::GetFailingPatterns ( failpids, 1 );
   
   char PatName[200];
   PatName[0] = '\0';
   int *pids = failpids.GetArray ();
   
   int block = 0;
   for( int jj = 0; jj < num_rows; jj++ ) { 
      const char* PatName1 = evc_RunTime::GetPatternName ( Info[jj].Pid );
      if( ( PatName1 != NULL ) && ( Info[jj].Stat == FAIL ) ){ 
         for( int ii = 0; ii < nfails; ii++ ) {
            if ( Info[jj].Pid == pids[ii] ) { 
              strcpy( PatName, PatName1 );
              if( failblock == FALSE ) {
                failblockcounter++;
                failblock = TRUE;
              }
              break;
            }
   	 }
      }	
      if( Info[jj].EBlock ) {
        failblock = FALSE;
        block++;
      }
   }

   
   EV_CURTP -> SetCounter ( 0, failblockcounter );
   if( log_enable == TRUE ){
     FILE* out_file;
     out_file = EVt_open_out_file( "FailBlockCounts", __FILE__, __LINE__ ); // output file for log
     GetDevId( out_file );
     fprintf( out_file,"\nTotal Number of Fail Blocks = %d", EV_CURTP -> GetCounter (0) );
     EV_CURTP -> SetCounter ( 0,0 );
     fclose( out_file );
     
   }  
   
   return( TRUE ); // default return.  Need to be replaced by programmer
} // FailBlockCount::Execute */

//------------------------------------------------------------------------------
void FailBlockCount::ProgramLoad( void )
{
} // FailBlockCount::ProgramLoad */

//------------------------------------------------------------------------------
void FailBlockCount::ProgramUnLoad( void )
{
} // FailBlockCount::ProgramUnLoad */

//------------------------------------------------------------------------------
void FailBlockCount::ProcessStart( void )
{
} // FailBlockCount::ProcessStart */

//------------------------------------------------------------------------------
void FailBlockCount::ProcessEnd( void )
{
} // FailBlockCount::ProcessEnd */

//------------------------------------------------------------------------------
void FailBlockCount::ResetRecover( void )
{
} // FailBlockCount::ResetRecover */

//------------------------------------------------------------------------------
const char* FailBlockCount::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // FailBlockCount::CompileDate */

