//******************************************************************************
//
//  Module : GetDevId.cxx
//  Purpose: Source file for GetDevId
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "GetDevId.hxx"
#include "GetDevId.mid"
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

//------------------------------------------------------------------------------
boolean GetDevId::Execute( void )
{
   FILE* out_file;
   if(( Filename.isEmpty() != 0 ) || ( Filename.locate(' ') != -1 ))  { //other than -1 means found
     EVm_error( "Please specify valid filename for DevId datalogging.", __FILE__, __LINE__ );
     return( (boolean)FALSE );
   }
   else
     out_file = EVt_open_out_file( Filename, __FILE__, __LINE__ ); // output file for log
  
   if( out_file == NULL )
     return ( ( boolean )FALSE );

   EVO_Parameter* devlot_param     = ( EVO_Parameter* ) TR_FindSymbol( "devlot", EV_PARAM )  ;
   EVO_Parameter* devwaf_param     = ( EVO_Parameter* ) TR_FindSymbol( "devwaf", EV_PARAM )  ;
   EVO_Parameter* devx_param     = ( EVO_Parameter* ) TR_FindSymbol( "devx", EV_PARAM )  ;
   EVO_Parameter* devy_param     = ( EVO_Parameter* ) TR_FindSymbol( "devy", EV_PARAM )  ;
   
   if( devlot_param != NULL ){
     Expr* devlot_expr  =  devlot_param -> GetExpr(EVO_Parameter::SELECTED);
     if( devlot_expr != NULL ){
       int32 devlot_value = devlot_expr->GetValue();
       if( devlot_value != 2147483647 )
         fprintf( out_file,"\n\nWAF ID       : %d", devlot_value );
       else 
         fprintf( out_file,"\n\nWAF ID       : %s", "???" );
     }
     else
       fprintf( out_file,"\n\nWAF ID       : %s", "???" );
   }
   else
       fprintf( out_file,"\n\nWAF ID       : %s", "???" );
   
   fprintf( out_file,"%s", "-" );

   if( devwaf_param != NULL ){
     Expr* devwaf_expr  =  devwaf_param -> GetExpr(EVO_Parameter::SELECTED);
     if( devwaf_expr != NULL ){
       int32 devwaf_value = devwaf_expr->GetValue();
       if( devwaf_value != 2147483647 )
         fprintf( out_file,"%d", devwaf_value );
       else
         fprintf( out_file,"%s", "???" );
     }
     else
       fprintf( out_file,"%s", "???" );
   }
   else
       fprintf( out_file,"%s", "???" );
   
   fprintf( out_file,"%s", "-" );

   if( devx_param != NULL ){
     Expr* devx_expr  =  devx_param -> GetExpr(EVO_Parameter::SELECTED);
     if( devx_expr != NULL ){
       int32 devx_value = devx_expr->GetValue();
       if( devx_value != 2147483647 )
         fprintf( out_file,"%d", devx_value );
       else
         fprintf( out_file,"%s", "???" );
     }
     else
       fprintf( out_file,"%s", "???" );
   }
   else
       fprintf( out_file,"%s", "???" );

   fprintf( out_file,"%s", "-" );

   if( devy_param != NULL ){
     Expr* devy_expr  =  devy_param -> GetExpr(EVO_Parameter::SELECTED);
     if( devy_expr != NULL ){
       int32 devy_value = devy_expr->GetValue();
       if( devy_value != 2147483647 )
         fprintf( out_file,"%d", devy_value );
       else
         fprintf( out_file,"%s", "???" );
     }
     else
       fprintf( out_file,"%s", "???" );
   }
   else
       fprintf( out_file,"%s", "???" );

   fclose( out_file );
   return(( boolean )TRUE ); // default return.  Need to be replaced by programmer
} // GetDevId::Execute */

//------------------------------------------------------------------------------
void GetDevId::ProgramLoad( void )
{
} // GetDevId::ProgramLoad */

//------------------------------------------------------------------------------
void GetDevId::ProgramUnLoad( void )
{
} // GetDevId::ProgramUnLoad */

//------------------------------------------------------------------------------
void GetDevId::ProcessStart( void )
{
} // GetDevId::ProcessStart */

//------------------------------------------------------------------------------
void GetDevId::ProcessEnd( void )
{
} // GetDevId::ProcessEnd */

//------------------------------------------------------------------------------
void GetDevId::ResetRecover( void )
{
} // GetDevId::ResetRecover */

//------------------------------------------------------------------------------
const char* GetDevId::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // GetDevId::CompileDate */

