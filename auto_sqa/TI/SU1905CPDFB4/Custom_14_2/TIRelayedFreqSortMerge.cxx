//******************************************************************************
//
//  Module : TIRelayedFreqSortMerge.cxx
//  Purpose: Source file for TIRelayedFreqSortMerge
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "TIRelayedFreqSortMerge.hxx"
#include "TIRelayedFreqSortMerge.mid"
#include<stdio.h>
#include<string.h>

#define BUFFER_DATA_SIZE 1024
FILE *file1,*file2,*file3;

typedef struct
{
   char *ppd;
   char *freq;
   char *blk;
   char *ptrn;
   char *unit;
}data;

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
     int ii;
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
//#  This function reads and displays header information from Relay A file  #
//#                                                                         #
//###########################################################################

static void header1(char *buf1) 
{
   do{
     fgets(buf1,BUFFER_DATA_SIZE,file1);
     if( strstr(buf1,"S.No")==NULL )
      cprintf( file3, "%s", buf1 );
   } while(strstr(buf1,"S.No")==NULL );
}

//############################header2########################################
//#                                                                         #
//#  This function reads and displays header information from Relay B file  #
//#                                                                         #
//###########################################################################

static void header2(char *buf2)
{
   do{
     fgets(buf2,BUFFER_DATA_SIZE,file2);
     cprintf( file3, "%s", buf2 );

   }
   while(strstr(buf2,"S.No")==NULL );
}

//############################swap###########################################
//#                                                                         #
//#  This function swaps data1 and data2 as needed during sort              #
//#                                                                         #
//###########################################################################

static void swap(data& mgdata1,data& mgdata2)
{
  if( tr_sp->reset_flag != EVs_RUN_MODE )
     return;

  data tmp;

  tmp.ppd= new char[20];
  tmp.freq=new char[20];
  tmp.blk=new char[20];
  tmp.ptrn=new char[100];
  tmp.unit=new char[5];

  strcpy(tmp.ppd, mgdata2.ppd);
  strcpy(mgdata2.ppd ,mgdata1.ppd);
  strcpy(mgdata1.ppd ,tmp.ppd);
  strcpy(tmp.freq, mgdata2.freq);
  strcpy(mgdata2.freq ,mgdata1.freq);
  strcpy(mgdata1.freq ,tmp.freq);
  strcpy(tmp.blk, mgdata2.blk);
  strcpy(mgdata2.blk ,mgdata1.blk);
  strcpy(mgdata1.blk ,tmp.blk);
  strcpy(tmp.ptrn, mgdata2.ptrn);
  strcpy(mgdata2.ptrn ,mgdata1.ptrn);
  strcpy(mgdata1.ptrn ,tmp.ptrn);
  strcpy(tmp.unit, mgdata2.unit);
  strcpy(mgdata2.unit ,mgdata1.unit);
  strcpy(mgdata1.unit ,tmp.unit);

  delete[] tmp.ppd;
  tmp.ppd = NULL;
 
  delete[] tmp.freq;
  tmp.freq = NULL;

  delete[] tmp.blk;
  tmp.blk = NULL;

  delete[] tmp.ptrn;
  tmp.ptrn = NULL;

  delete[] tmp.unit;
  tmp.unit = NULL;


}
//############################sort###########################################
//#                                                                         #
//#  This function sorts the merged list                                    #
//#                                                                         #
//###########################################################################

static void sort(int sno,data *mgdata)
{
  if( tr_sp->reset_flag != EVs_RUN_MODE )
     return;
  
  int i=0,j=0;
  for (i = 0; i < sno; i++)
     for (j = 0; j < sno -1; j++){
       if(strcmp(mgdata[j].ppd, mgdata[j+1].ppd)==0)
	 continue;
       if(strcmp(mgdata[j].ppd,"PASS")==0){
         swap(mgdata[j],mgdata[j+1]);
         continue;
       }
       if(strcmp(mgdata[j+1].ppd,"PASS")==0)
	 continue;
       if(strcmp(mgdata[j].ppd,"FAIL")==0)
	 continue;
       if(strcmp(mgdata[j+1].ppd,"FAIL")==0){
         swap(mgdata[j],mgdata[j+1]);
         continue;
       }
       if (atof(mgdata[j].ppd)<atof(mgdata[j+1].ppd))//descend
       {
         swap(mgdata[j],mgdata[j+1]);
       }
     }
  

  for(i=0;i<sno;i++)
  {
   if( tr_sp->reset_flag != EVs_RUN_MODE )
     return;
   strcat(mgdata[i].ppd,mgdata[i].unit);
   cprintf(file3,"%-6d",i);
   cprintf(file3,"%-15s",mgdata[i].ppd);
   cprintf(file3,"%-15s",mgdata[i].freq);
   cprintf(file3,"%-6s",mgdata[i].blk);
   cprintf(file3,"%-s\n",mgdata[i].ptrn);

  }
 }

//############################getdata########################################
//#                                                                         #
//#  This function gets pass period,frequency,block and pattern name        #
//#                                                                         #
//###########################################################################

static void getdata(char *buf, data& data1)
{
   if( tr_sp->reset_flag != EVs_RUN_MODE )
     return;

   int i=0;
   int j=0;
   int pos=5;


   while(*(buf+pos)==' ')
     pos++;
   while(*(buf+pos)!=' ')
   {
     if (*(buf+pos)==' ')
     break;

     if(isalpha(*(buf+pos))&& ((*(buf+pos)=='n')||(*(buf+pos)=='m')||(*(buf+pos)=='s'))){
      *(data1.unit+j)=*(buf+pos);
      pos++;
      j++;
      continue;
     }

     *(data1.ppd+i)=*(buf+pos);
     pos++;
     i++;
   }
   *(data1.ppd+i)='\0';
   *(data1.unit+j)='\0';

    i=0;
    while(*(buf+pos)==' ')
     pos++;
   while(*(buf+pos)!=' ')
   {
     if (*(buf+pos)==' ')
     break;
     *(data1.freq+i)=*(buf+pos);
     pos++;
     i++;
   }
  *(data1.freq+i)='\0';

    i=0;
    while(*(buf+pos)==' ')
     pos++;
   while(*(buf+pos)!=' ')
   {
     if (*(buf+pos)==' ')
     break;

     *(data1.blk+i)=*(buf+pos);
     pos++;
     i++;
   }
   *(data1.blk+i)='\0';

   i=0;
   while(*(buf+pos)==' ')
     pos++;
   while(*(buf+pos)!='\n')
   {
     if (*(buf+pos)=='\n')
     break;

     *(data1.ptrn+i)=*(buf+pos);
     pos++;
     i++;
   }
   *(data1.ptrn+i)='\0';

   return;

 }

static void mergedata(data& data1, data& data2, char* buf2)
{

    while(strstr(buf2,"Stop")==NULL){
      if( tr_sp->reset_flag != EVs_RUN_MODE )
        return;
      getdata(buf2,data2 );
      if (strcmp(data1.blk,data2.blk)==0){
       if(strcmp(data1.ppd, data2.ppd)==0)
	 return;
       if(strcmp(data1.ppd,"PASS")==0){
	 strcpy(data1.ppd,data2.ppd);
	 strcpy(data1.unit,data2.unit);
	 return;
       }
       if(strcmp(data2.ppd,"PASS")==0)
	return;
       if(strcmp(data1.ppd,"FAIL")==0)
	 return;
       if(strcmp(data2.ppd,"FAIL")==0){
	 strcpy(data1.ppd,data2.ppd);
	 strcpy(data1.unit,data2.unit);
	 return;
       }
       if(atof(data1.ppd)<atof(data2.ppd)){
	     strcpy(data1.ppd,data2.ppd);
	     strcpy(data1.freq,data2.freq);
       }
       return;
      }
      else {
	fgets(buf2,1000,file2);
      }

    }
    return;
}
//------------------------------------------------------------------------------
boolean TIRelayedFreqSortMerge::Execute( void )
{
  //############## Run common initialization routine:
    
  if( !EVt_MF_initialization( (evm_BaseMFMethod*)this, TM_FUNCTIONAL, "TIRelayedFreqSortMerge" ) )
     return( ( ev_multi_boolean)FALSE );

 //############# Check user errors 
  
  if(( RelayA_FreqSortFile.isEmpty() != 0 ) || ( RelayA_FreqSortFile.locate(' ') != -1 ))  { //other than -1 means found
     EVm_error( "Please specify a valid RelayA FreqSort filename.", __FILE__, __LINE__ );
     return( (boolean)FALSE );
  }

   
  if(( RelayB_FreqSortFile.isEmpty() != 0 ) || ( RelayB_FreqSortFile.locate(' ') != -1 ))  { 
     EVm_error( "Please specify a valid RelayB FreqSort filename.", __FILE__, __LINE__ );
     return( (boolean)FALSE );
  }

 //############# Open input and output files

  file1 = EVt_open_out_file( RelayA_FreqSortFile, TRUE,  __FILE__, __LINE__ ); 

  if( file1 == NULL )
     return ( ( boolean )FALSE );

  file2 = EVt_open_out_file( RelayB_FreqSortFile, TRUE, __FILE__, __LINE__ ); 

  if( file2 == NULL )
     return ( ( boolean )FALSE );

  if(( Merged_FreqSortFile.isEmpty() == 0 ) && ( Merged_FreqSortFile.locate(' ') == -1 ))  { 
    file3 = EVt_open_out_file( Merged_FreqSortFile, FALSE, __FILE__, __LINE__ ); 
  }
  else
    file3 = NULL;


//############# Set up parameters and Run the Merge

  char *buf1,*buf2;
  
  data data1,data2;
  int sno=0;
  int patcount = 0;

  buf1= new char[BUFFER_DATA_SIZE];
  buf2 = new char[BUFFER_DATA_SIZE];

  data1.ppd= new char[20];
  data1.freq=new char[20];
  data1.blk=new char[20];
  data1.ptrn=new char[100];
  data1.unit=new char[5];

  data2.ppd= new char[20];
  data2.freq=new char[20];
  data2.blk=new char[20];
  data2.ptrn=new char[100];
  data2.unit=new char[5];


  while(1) {
    fgets(buf1,BUFFER_DATA_SIZE,file1);
    fgets(buf2,BUFFER_DATA_SIZE,file2);
    if (strcmp(buf1,buf2)==0 && strstr(buf1,"\n")!=NULL && strlen(buf1) <= 1){
      cprintf( file3, "%s", buf1 );
    }
  
    if(strcmp(buf1,buf2)==0 && strstr(buf1,"Frequency Sort")!=NULL){
      cprintf( file3, "%s", buf1 );
      header1(buf1);
      header2(buf2);
      break;
    }
  }
      
  fgets(buf1,BUFFER_DATA_SIZE,file1);
  fgets(buf2,BUFFER_DATA_SIZE,file2);
  cprintf( file3, "%s", buf1 );

  long startp= ftell(file2);

  fgets(buf1,BUFFER_DATA_SIZE,file1);
  getdata(buf1,data1);

  while(strstr(buf2,"Stop Time")==NULL  && strcmp(buf2,"\n")!=0 && strlen(buf2) >= 1) {
    if( tr_sp->reset_flag != EVs_RUN_MODE )
       break;
    fgets(buf2,1000,file2);
    if(strcmp(buf2,"\n")!=0 && strlen(buf2)>=1)
      patcount++;
  } 
  data* mgdata = new data[patcount];

 

  while(strstr(buf1,"Stop Time")==NULL  && strcmp(buf1,"\n")!=0 && strlen(buf1) >= 1){
    if( tr_sp->reset_flag != EVs_RUN_MODE )
       break;

    fseek(file2,startp,SEEK_SET);
    fgets(buf2,BUFFER_DATA_SIZE,file2);
    getdata(buf2,data2);
    mergedata(data1,data2, buf2);
    mgdata[sno].ppd= new char[20];
    mgdata[sno].freq=new char[20];
    mgdata[sno].blk=new char[20];
    mgdata[sno].ptrn=new char[100];
    mgdata[sno].unit=new char[5];
    strcpy(mgdata[sno].ppd,data1.ppd);
    strcpy(mgdata[sno].freq,data1.freq);
    strcpy(mgdata[sno].blk,data1.blk);
    strcpy(mgdata[sno].ptrn,data1.ptrn);
    strcpy(mgdata[sno].unit,data1.unit);
    sno++;

    fgets(buf1,BUFFER_DATA_SIZE,file1);
    getdata(buf1,data1);

  }
  sort(sno,mgdata);

  do{
   fgets(buf1,BUFFER_DATA_SIZE,file1);
   cprintf( file3, "%s", buf1 );
  }while(!feof(file1));

  fclose(file1);
  fclose(file2);
  fclose(file3);

  delete[] buf1;
  buf1 = NULL;

  delete[] buf2;
  buf2 = NULL;

  delete[] data1.ppd;
  data1.ppd = NULL;
 
  delete[] data1.freq;
  data1.freq = NULL;

  delete[] data1.blk;
  data1.blk = NULL;

  delete[] data1.ptrn;
  data1.ptrn = NULL;

  delete[] data1.unit;
  data1.unit = NULL;


  delete[] data2.ppd;
  data2.ppd = NULL;

  delete[] data2.freq;
  data2.freq = NULL;

  delete[] data2.blk;
  data2.blk = NULL;

  delete[] data2.ptrn;
  data2.ptrn = NULL;

  delete[] data2.unit;
  data2.unit = NULL;

  int kk;
  for( kk = 0; kk < patcount ; kk++ ){
    delete[] mgdata[kk].ppd;
    mgdata[kk].ppd = NULL;
    delete[] mgdata[kk].freq;
    mgdata[kk].freq = NULL;
    delete[] mgdata[kk].blk;
    mgdata[kk].blk = NULL;
    delete[] mgdata[kk].ptrn;
    mgdata[kk].ptrn = NULL;
    delete[] mgdata[kk].unit;
    mgdata[kk].unit = NULL;
  }
  delete[] mgdata ;
  mgdata = NULL;
     

  EVm_MF_conclusion();
  return(( boolean )TRUE ); // default return.  Need to be replaced by programmer
} // TIRelayedFreqSortMerge::Execute */

//------------------------------------------------------------------------------
void TIRelayedFreqSortMerge::StartUp( void )
{
} // TIRelayedFreqSortMerge::StartUp */

//------------------------------------------------------------------------------
boolean TIRelayedFreqSortMerge::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // TIRelayedFreqSortMerge::ParamCheck */

//------------------------------------------------------------------------------
void TIRelayedFreqSortMerge::Reset( void )
{
} // TIRelayedFreqSortMerge::Reset */

//------------------------------------------------------------------------------
const char* TIRelayedFreqSortMerge::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TIRelayedFreqSortMerge::CompileDate */

