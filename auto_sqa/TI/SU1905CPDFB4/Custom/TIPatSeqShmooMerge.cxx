//******************************************************************************
//
//  Module : TIPatSeqShmooMerge.cxx
//  Purpose: Source file for TIPatSeqShmooMerge
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "TIPatSeqShmooMerge.hxx"
#include "TIPatSeqShmooMerge.mid"


#define BUFFER_DATA_SIZE 1024
FILE *file1,*file2,*file3;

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

//############################EVt_open_out_file##############################
//#                                                                         #
//#  This function opens the output file in absolute/relative path entered  #
//#  by user. Creates backup of the earlier log file if existed.            #
//#                                                                         #
//###########################################################################


static FILE* EVt_open_out_file( const char* Filename, boolean readmode, char* file, const int line )
{
   FILE* log_file = ( FILE * )NULL;
   char  pathname [BUFFER_DATA_SIZE] = "";
   if( Filename[0] == '/' ) { //Absolute path
     if( Filename[strlen( Filename ) - 1] == '/' ) { // Absolute Path only
       sprintf( EVt_msg, "File name(%s) is not complete. Please correct the file name", Filename );
       EVm_error( EVt_msg,__FILE__, __LINE__ );
       return( NULL );
     }
     else
       ( void )sprintf( pathname, "%s", Filename );
   }
   else { //relative path
     char dir[BUFFER_DATA_SIZE] = "";
     strcpy( dir, EV_CURTP->GetDir() );
     int ii=0;
     for(  ii = strlen( dir ); ii > 0; ii-- )
       if( dir[ii] == '/' )
	 break;
     dir[ii + 1] = '\0'; // Remove file name
     if ( Filename[strlen( Filename ) - 1] == '/' ) { // Relative Path only
        sprintf( EVt_msg, "File name(%s) is not complete. Please correct the file name.",Filename );
        EVm_error( EVt_msg,__FILE__, __LINE__ );
        return( NULL );
     }
     else  // Relative Path and file name
      ( void )sprintf( pathname, "%s%s", dir, Filename );
   }
   if( !readmode ){
     if( ( log_file = fopen( pathname, "a+" ) ) == ( FILE* )NULL ) {  // Open file in append mode
     ( void )sprintf( EVt_msg, "Unable to open output file '%s'.", EV_NS( pathname ) );
     EVm_error( EVt_msg, file, line );
     return( NULL );
     }
   }
   else{
     if( ( log_file = fopen( pathname, "rt" ) ) == ( FILE* )NULL ) {  // Open file in read mode
     ( void )sprintf( EVt_msg, "Unable to open input file '%s'.", EV_NS( pathname ) );
     EVm_error( EVt_msg, file, line );
     return( NULL );
     }
   }
   
   return( log_file );
} // End of EVt_open_out_file

//############################header1########################################
//#                                                                         #
//#  This function reads and displays header information from PatSeq A file #
//#                                                                         #
//###########################################################################


static void header1(char *buf1)
{
  do{
    fgets(buf1,BUFFER_DATA_SIZE,file1);
    cprintf( file3, "%s", buf1 );

  } while(strstr(buf1,"Start Time:")==NULL );
  cprintf ( file3, "\n" );
  cprintf ( file3, "\n" );

}
//############################header2########################################
//#                                                                         #
//#  This function reads and displays header information from PatSeq B file #
//#                                                                         #
//###########################################################################

static void header2(char *buf2)
{
  do{
   fgets(buf2,BUFFER_DATA_SIZE,file2);
   cprintf( file3, "%s", buf2 );
  }while(strstr(buf2,"Start Time:")==NULL );
}

//############################ProcessShmooChars##############################
//#                                                                         #
//#  This function interprets shmoo chars of PatSeq A and PatSeq B. Displays #
//#  the merged output in the output file                                   #
//#                                                                         #
//###########################################################################

static void ProcessShmooChars (char *buf1,char *buf2)
{
  char  data1 = '*';
  char  data2 = '*';
  int pos=1;
  cprintf( file3, "%c", ' ' );

  while(data1!=' ')
  {
   if( tr_sp->reset_flag != EVs_RUN_MODE )
     return;
    data1 = *(buf1+pos);
    data2 = *(buf2+pos);
    if(data1==' ')
      break;
    if( data1 == data2 ){
     if((data1 == '*') && ( data2 == '*'))
       cprintf( file3, "%c", '*' );
     else if((data1 == '.') && ( data2 == '.'))
       cprintf( file3, "%c", '.' );
     else
       cprintf( file3, "%c", '.' );
    }
    else if( data1 != data2 ){
      if((data1=='*') && (data2 == '.'))
        cprintf( file3, "%c", '.' );
      else if((data1=='.')&& (data2 == '*'))
        cprintf( file3, "%c", '.' );
      else
        cprintf( file3, "%c", '.' );
    }
    pos++;

  }
  while(data1!='\n'){
     if( tr_sp->reset_flag != EVs_RUN_MODE )
     return;
     data1 = *(buf1+pos);
     cprintf( file3, "%c", data1 );
     pos++;
  }

}
//############################MergeLastPatSeqShmoo############################
//#                                                                         #
//#  This function merges the two shmoo files and Displays                  #
//#  the merged output in the output file                                   #
//#                                                                         #
//###########################################################################

static void MergeLastPatSeqShmoo()
{
  char *buf1,*buf2;
  long startp1, startp2,tempfp1,tempfp2;
  buf1= (char *)calloc(BUFFER_DATA_SIZE,sizeof(char));
  buf2 = (char *) calloc(BUFFER_DATA_SIZE,sizeof(char));
  if (ftell(file1)==SEEK_SET){
    while(!feof(file1)){
      if( tr_sp->reset_flag != EVs_RUN_MODE )
         return;
      tempfp1 =  ftell(file1);
      fgets(buf1,BUFFER_DATA_SIZE,file1);
      if (strstr(buf1,"TIHyperShmootalog")!=NULL){
       startp1 = tempfp1;
      }
    }
  }
  if (ftell(file2)==SEEK_SET ){
    while(!feof(file2)){
      if( tr_sp->reset_flag != EVs_RUN_MODE )
         return;
      tempfp2 =  ftell(file2);
      fgets(buf2,BUFFER_DATA_SIZE,file2);
      if (strstr(buf2,"TIHyperShmootalog")!=NULL){
       startp2 = tempfp2;

      }
    }
  }

  fseek(file1,startp1,SEEK_SET);
  fseek(file2,startp2,SEEK_SET);
  while(!feof(file1)){
    if( tr_sp->reset_flag != EVs_RUN_MODE )
        return;
    while(1){
      if( tr_sp->reset_flag != EVs_RUN_MODE )
        return;
      if( feof(file1) || feof(file2) )
        break;
      fgets(buf1,BUFFER_DATA_SIZE,file1);
      fgets(buf2,BUFFER_DATA_SIZE,file2);
    
      if (strcmp(buf1,buf2)==0 && strstr(buf1,"\n")!=NULL && strlen(buf1) <= 1){
  	cprintf( file3, "%s", buf1 );
      }
      else if (strcmp(buf1,buf2)==0 && strstr(buf1,"TIHyperShmootalog")!=NULL){
        cprintf( file3, "%s", buf1 );
        header1(buf1);
        header2(buf2);
      }
      else if( strcmp(buf1,buf2)==0 && strstr(buf1,"Thread composite shmoo")!=NULL){
        cprintf( file3, "%s", buf1 );

      }
      else if( strcmp(buf1,buf2)==0 && strstr(buf1,"Parameter:")!=NULL){
  	cprintf( file3, "%s", buf1 );
  	do{
  	  fgets(buf1,BUFFER_DATA_SIZE,file1);
  	  fgets(buf2,BUFFER_DATA_SIZE,file2);
  	  cprintf( file3, "%s", buf1 );
  	}while(strstr(buf1,"Parameter:")==NULL);
      }
      else if (strcmp(buf1,buf2)==0 && strstr(buf1,"CPU")!=NULL){
  	cprintf( file3, "%s", buf1 );
      }
      else if (strstr(buf1,"Shmootalog Plot")!=NULL || strstr(buf1,"Shmoo Plot")!=NULL ){
        break;
      }
      else if ( strcmp(buf1,buf2)==0 && strstr(buf2,"Data output to file and closed")!=NULL ){
  	cprintf( file3, "%s", buf1 );
      }

      else if ( strstr(buf1,"Plot number")!=NULL ){
        break;
      }
      else
        ProcessShmooChars(buf1,buf2);

    }
    if( feof(file1) || feof(file2) )
        break;

    cprintf( file3, "%s", buf1 );
  
    while(1){
      fgets(buf1,BUFFER_DATA_SIZE,file1);
      if( feof(file1) || feof(file2) )
        break;
      if ( strstr(buf1,"Stop Time:")!=NULL ){
         break;
      }
      cprintf( file3, "%s", buf1 );
    
    }

    cprintf( file3, "%s", "\n Plots of Add-on PatternSequence:\n\n" );

    cprintf( file3, "%s", buf2 );

    while(1){
      fgets(buf2,BUFFER_DATA_SIZE,file2);
      if( feof(file1) || feof(file2) )
        break;
      cprintf( file3, "%s", buf2 );
      if ( strstr(buf2,"Stop Time:")!=NULL ){
         break;
      }
    }
  }
  fclose(file1);
  fclose(file2);
  fclose(file3);

  free(buf1);
  free(buf2);
  return;

}
static void MergeAllFilePatSeqShmoo()
{
  char *buf1,*buf2;
  buf1= (char *)calloc(BUFFER_DATA_SIZE,sizeof(char));
  buf2 = (char *) calloc(BUFFER_DATA_SIZE,sizeof(char));
  if (ftell(file1)==SEEK_SET && ftell(file2)==SEEK_SET ){
    while(!feof(file1)){
      if( tr_sp->reset_flag != EVs_RUN_MODE )
        return;
      while(1){
        if( tr_sp->reset_flag != EVs_RUN_MODE )
          return;
        if( feof(file1) || feof(file2) )
          break;

        fgets(buf1,BUFFER_DATA_SIZE,file1);
        fgets(buf2,BUFFER_DATA_SIZE,file2);
       
       if (strcmp(buf1,buf2)==0 && strstr(buf1,"\n")!=NULL && strlen(buf1) <= 1){
  	  cprintf( file3, "%s", buf1 );
       }
       else if (strcmp(buf1,buf2)==0 && strstr(buf1,"WAF ID")!=NULL){
  	cprintf( file3, "%s", buf1 );
       }
       else if (strcmp(buf1,buf2)==0 && strstr(buf1,"TIHyperShmootalog")!=NULL){
         cprintf( file3, "%s", buf1 );
         header1(buf1);
         header2(buf2);
       }
       else if( strcmp(buf1,buf2)==0 && strstr(buf1,"Thread composite shmoo")!=NULL){
         cprintf( file3, "%s", buf1 );
       }
       else if( strcmp(buf1,buf2)==0 && strstr(buf1,"Parameter:")!=NULL){
  	 cprintf( file3, "%s", buf1 );
  	 do{
  	   fgets(buf1,BUFFER_DATA_SIZE,file1);
  	   fgets(buf2,BUFFER_DATA_SIZE,file2);
  	   cprintf( file3, "%s", buf1 );
  	 }while(strstr(buf1,"Parameter:")==NULL);
       }
       else if (strcmp(buf1,buf2)==0 && strstr(buf1,"CPU")!=NULL){
  	 cprintf( file3, "%s", buf1 );
       }
       else if (strstr(buf1,"Shmootalog Plot")!=NULL || strstr(buf1,"Shmoo Plot")!=NULL ){
         break;
       }
       else if ( strcmp(buf1,buf2)==0 && strstr(buf2,"Data output to file and closed")!=NULL ){
  	 cprintf( file3, "%s", buf1 );
       }
       else if ( strstr(buf1,"Plot number")!=NULL ){
         break;
       }
       else
         ProcessShmooChars(buf1,buf2);
      }
      if( feof(file1) || feof(file2) )
         break;

      cprintf( file3, "%s", buf1 );
  
      while(1){
        fgets(buf1,BUFFER_DATA_SIZE,file1);
        if( feof(file1) || feof(file2) )
          break;
        if ( strstr(buf1,"Stop Time:")!=NULL ){
          break;
        }
        cprintf( file3, "%s", buf1 );
      }

      cprintf( file3, "%s", "\n Plots of Add-on PatternSequence:\n\n" );
      cprintf( file3, "%s", buf2 );

      while(1){
        fgets(buf2,BUFFER_DATA_SIZE,file2);
        if( feof(file1) || feof(file2) )
          break;
        cprintf( file3, "%s", buf2 );
        if ( strstr(buf2,"Stop Time:")!=NULL ){
           break;
        }
      }
    }
  }

  fclose(file1);
  fclose(file2);
  fclose(file3);

  free(buf1);
  free(buf2);

  return;
}

static void MergeLastDevicePatSeqShmoo()
{  
  char *buf1,*buf2;
  long startp1, startp2,tempfp1,tempfp2;
  boolean WAFID_FILE1 = FALSE;
  boolean WAFID_FILE2 = FALSE;
  
  buf1= (char *)calloc(BUFFER_DATA_SIZE,sizeof(char));
  buf2 = (char *) calloc(BUFFER_DATA_SIZE,sizeof(char));
  if (ftell(file1)==SEEK_SET){
    while(!feof(file1)){
      if( tr_sp->reset_flag != EVs_RUN_MODE )
         return;
      tempfp1 =  ftell(file1);
      fgets(buf1,BUFFER_DATA_SIZE,file1);
      if (strstr(buf1,"WAF ID")!=NULL){
       startp1 = tempfp1;
       WAFID_FILE1 = TRUE;
      }
    }
  }
  if( WAFID_FILE1 == FALSE ){
     EVm_error( "Could not find a valid WAF ID in PatSeqA_ShmooFile .", __FILE__, __LINE__ );
     fclose(file1);
     fclose(file2);
     fclose(file3);
     free(buf1);
     free(buf2);
     return;

  }
  
  if (ftell(file2)==SEEK_SET ){
    while(!feof(file2)){
      if( tr_sp->reset_flag != EVs_RUN_MODE )
         return;
      tempfp2 =  ftell(file2);
      fgets(buf2,BUFFER_DATA_SIZE,file2);
      if (strstr(buf2,"WAF ID")!=NULL){
       startp2 = tempfp2;
       WAFID_FILE2 = TRUE;
      }
    }
  }
  if( WAFID_FILE2 == FALSE ){
     EVm_error( "Could not find a valid WAF ID in PatSeqB_ShmooFile .", __FILE__, __LINE__ );
     fclose(file1);
     fclose(file2);
     fclose(file3);
     free(buf1);
     free(buf2);
     return;
  }

  fseek(file1,startp1,SEEK_SET);
  fseek(file2,startp2,SEEK_SET);

  while(!feof(file1)){
    if( tr_sp->reset_flag != EVs_RUN_MODE )
        return;
    while(1){
      if( tr_sp->reset_flag != EVs_RUN_MODE )
        return;
      if( feof(file1) || feof(file2) )
        break;
      fgets(buf1,BUFFER_DATA_SIZE,file1);
      fgets(buf2,BUFFER_DATA_SIZE,file2);
    
      if (strcmp(buf1,buf2)==0 && strstr(buf1,"\n")!=NULL && strlen(buf1) <= 1){
  	cprintf( file3, "%s", buf1 );
      }
      else if (strcmp(buf1,buf2)==0 && strstr(buf1,"WAF ID")!=NULL){
  	cprintf( file3, "%s", buf1 );
      }
      else if (strcmp(buf1,buf2)==0 && strstr(buf1,"TIHyperShmootalog")!=NULL){
        cprintf( file3, "%s", buf1 );
        header1(buf1);
        header2(buf2);
      }
      else if( strcmp(buf1,buf2)==0 && strstr(buf1,"Thread composite shmoo")!=NULL){
        cprintf( file3, "%s", buf1 );

      }
      else if( strcmp(buf1,buf2)==0 && strstr(buf1,"Parameter:")!=NULL){
  	cprintf( file3, "%s", buf1 );
  	do{
  	  fgets(buf1,BUFFER_DATA_SIZE,file1);
  	  fgets(buf2,BUFFER_DATA_SIZE,file2);
  	  cprintf( file3, "%s", buf1 );
  	}while(strstr(buf1,"Parameter:")==NULL);
      }
      else if (strcmp(buf1,buf2)==0 && strstr(buf1,"CPU")!=NULL){
  	cprintf( file3, "%s", buf1 );
      }
      else if (strstr(buf1,"Shmootalog Plot")!=NULL || strstr(buf1,"Shmoo Plot")!=NULL ){
        break;
      }
      else if ( strcmp(buf1,buf2)==0 && strstr(buf2,"Data output to file and closed")!=NULL ){
  	cprintf( file3, "%s", buf1 );
      }

      else if ( strstr(buf1,"Plot number")!=NULL ){
        break;
      }
      else
        ProcessShmooChars(buf1,buf2);

    }
    if( feof(file1) || feof(file2) )
        break;

    cprintf( file3, "%s", buf1 );
  
    while(1){
      fgets(buf1,BUFFER_DATA_SIZE,file1);
      if( feof(file1) || feof(file2) )
        break;
      if ( strstr(buf1,"Stop Time:")!=NULL ){
         break;
      }
      cprintf( file3, "%s", buf1 );
    
    }

    cprintf( file3, "%s", "\n Plots of Add-on PatternSequence:\n\n" );

    cprintf( file3, "%s", buf2 );

    while(1){
      fgets(buf2,BUFFER_DATA_SIZE,file2);
      if( feof(file1) || feof(file2) )
        break;
      cprintf( file3, "%s", buf2 );
      if ( strstr(buf2,"Stop Time:")!=NULL ){
         break;
      }
    }
  }
  fclose(file1);
  fclose(file2);
  fclose(file3);

  free(buf1);
  free(buf2);
  return;

}
boolean TIPatSeqShmooMerge::Execute( void )
{  

  //############## Run common initialization routine:
    
  if( !EVt_MF_initialization( (evm_BaseMFMethod*)this, TM_FUNCTIONAL, "TIPatSeqShmooMerge" ) )
     return( ( ev_multi_boolean)FALSE );
  
 //############# Check user errors 
  
  if(( PatSeqA_ShmooFile.isEmpty() != 0 ) || ( PatSeqA_ShmooFile.locate(' ') != -1 ))  { //other than -1 means found
     EVm_error( "Please specify a valid Shmoo filename in PatSeqA_ShmooFile field.", __FILE__, __LINE__ );
     return( (boolean)FALSE );
  }

   
  if(( PatSeqB_ShmooFile.isEmpty() != 0 ) || ( PatSeqB_ShmooFile.locate(' ') != -1 ))  { 
     EVm_error( "Please specify a valid Shmoo filename in PatSeqB_ShmooFile field.", __FILE__, __LINE__ );
     return( (boolean)FALSE );
  }

  if(( Merged_ShmooFile.isEmpty() != 0 ) || ( Merged_ShmooFile.locate(' ') != -1 ))  { 
     EVm_error( "Please specify a valid Merged Shmoo filename.", __FILE__, __LINE__ );
     return( (boolean)FALSE );
  }

 //############# Open input and output files
  
  file1 = EVt_open_out_file( PatSeqA_ShmooFile, TRUE,  __FILE__, __LINE__ ); 
   
  if( file1 == NULL )
     return ( ( boolean )FALSE );
  
  file2 = EVt_open_out_file( PatSeqB_ShmooFile, TRUE, __FILE__, __LINE__ ); 

  if( file2 == NULL )
     return ( ( boolean )FALSE );
  
  file3 = EVt_open_out_file( Merged_ShmooFile, FALSE, __FILE__, __LINE__ ); 
  if( file3 == NULL )
     return ( ( boolean )FALSE );

 //Run the Merge
  switch( MergeMode ) {
        case 0 : MergeLastPatSeqShmoo();
		 break;
	case 1 : MergeLastDevicePatSeqShmoo();
		 break;
	case 2 : MergeAllFilePatSeqShmoo();
	         break;
  }

  EVm_MF_conclusion();
  if( tr_sp->reset_flag != EVs_RUN_MODE ) 
      return ( FALSE );
  else 
      return( TRUE ); // default return.  Need to be replaced by programmer
} // TIPatSeqShmooMerge::Execute */

//------------------------------------------------------------------------------
void TIPatSeqShmooMerge::StartUp( void )
{
} // TIPatSeqShmooMerge::StartUp */

//------------------------------------------------------------------------------
boolean TIPatSeqShmooMerge::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // TIPatSeqShmooMerge::ParamCheck */

//------------------------------------------------------------------------------
void TIPatSeqShmooMerge::Reset( void )
{
} // TIPatSeqShmooMerge::Reset */

//------------------------------------------------------------------------------
const char* TIPatSeqShmooMerge::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TIPatSeqShmooMerge::CompileDate */

