//******************************************************************************
//
//  Module : DevIdCheck.cxx
//  Purpose: Source file for DevIdCheck
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "DevIdCheck.hxx"
#include "DevIdCheck.mid"
#define BUFFER_DATA_SIZE 1024


static void Getfiledata( char* rdline, int32* filereaddata )
{
   char tempbuff[1024] ;
   tempbuff[0] = '\0';
   strcpy( tempbuff, rdline );
   for( int ii = 0; ii < 4 ; ii++ )
      filereaddata[ii] = 2147483647;
   char* nexttoken = NULL;
   int linelen = strlen( rdline );
   int i = 0;
     if( ( nexttoken = strtok( tempbuff, ",") )!= NULL ) {
     do {
       *( filereaddata + i ) = atoi( nexttoken );
       i++;
       }while( ( nexttoken = strtok( NULL, "," ) )!= NULL );
     }
   
    return;
}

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
     int ii =0;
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
   if( (log_file = fopen( pathname, "r" ) ) == ( FILE* )NULL ) {  // Open file in read mode
     ( void )sprintf( EVt_msg, "Unable to open log file '%s'.", EV_NS( pathname ) );
     EVm_error( EVt_msg, file, line );
     return( NULL );
   }
   return( log_file );
} // End of EVt_open_out_file

void GetDevId( int32* specreaddata ) 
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
         specreaddata[0] = devlot_value;
       else 
         specreaddata[0] = 2147483647;
     }
     else
       specreaddata[0] = 2147483647;
   }
   else
      specreaddata[0] = 2147483647; 
   
   if( devwaf_param != NULL ){
     Expr* devwaf_expr  =  devwaf_param -> GetExpr(EVO_Parameter::SELECTED);
     if( devwaf_expr != NULL ){
       int32 devwaf_value = devwaf_expr->GetValue();
       if( devwaf_value != 2147483647 )
         specreaddata[1] = devwaf_value;
       else
         specreaddata[1] = 2147483647;
     }
     else
       specreaddata[1] = 2147483647;
       
   }
   else
       specreaddata[1] = 2147483647;;
   
   if( devx_param != NULL ){
     Expr* devx_expr  =  devx_param -> GetExpr(EVO_Parameter::SELECTED);
     if( devx_expr != NULL ){
       int32 devx_value = devx_expr->GetValue();
       if( devx_value != 2147483647 )
         specreaddata[2] = devx_value;
       else
         specreaddata[2] = 2147483647;
         
     }
     else
       specreaddata[2] = 2147483647;
       
   }
   else
     specreaddata[2] = 2147483647;
      
   
   if( devy_param != NULL ){
     Expr* devy_expr  =  devy_param -> GetExpr(EVO_Parameter::SELECTED);
     if( devy_expr != NULL ){
       int32 devy_value = devy_expr->GetValue();
       if( devy_value != 2147483647 )
         specreaddata[3] = devy_value;
       else
         specreaddata[3] = 2147483647;
         
     }
     else
       specreaddata[3] = 2147483647;
       
   }
   else
      specreaddata[3] = 2147483647;
       
   
   return;
   
} 

//------------------------------------------------------------------------------
boolean DevIdCheck::Execute( void )
{
   FILE* out_file;
   if(( Filename.isEmpty() != 0 ) || ( Filename.locate(' ') != -1 ))  { //other than -1 means found
     EVm_error( "Please specify a valid filename for DevIdCheck.", __FILE__, __LINE__ );
     return( (boolean)FALSE );
   }
   else
     out_file = EVt_open_out_file( Filename, __FILE__, __LINE__ ); // output file for log

   if( out_file == NULL )
     return ( ( boolean )FALSE );
   
   int32 filereaddata[4], specreaddata[4];
   char rdline[1024];
   rdline[0] = '\0';

   GetDevId( &specreaddata[0] );
   
   boolean DevIdFound = FALSE;
   while (1) {
        if (fgets(rdline,1024-1 ,out_file) == NULL) break;  // EOF
        if ( strstr( rdline, "," ) == NULL )
          continue;
        Getfiledata( rdline, &filereaddata[0] );
        if( (specreaddata[0] == filereaddata[0] ) && ( specreaddata[1] == filereaddata[1] ) && ( specreaddata[2] == filereaddata[2] ) && ( specreaddata[3] ==filereaddata[3] ) ) {
           DevIdFound = TRUE;
           break;
        }
        else
           DevIdFound = FALSE;
   }
   
   fclose( out_file );
   if( DevIdFound )
      return(( boolean )TRUE ); 
   else
      return(( boolean )FALSE ); 
} // DevIdCheck::Execute */

//------------------------------------------------------------------------------
void DevIdCheck::StartUp( void )
{
} // DevIdCheck::StartUp */

//------------------------------------------------------------------------------
boolean DevIdCheck::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // DevIdCheck::ParamCheck */

//------------------------------------------------------------------------------
void DevIdCheck::Reset( void )
{
} // DevIdCheck::Reset */

//------------------------------------------------------------------------------
const char* DevIdCheck::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // DevIdCheck::CompileDate */

