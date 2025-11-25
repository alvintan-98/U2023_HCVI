/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIPinROffset.cxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:39
        PREVIOUS DELTA  : 09/08/08 08:56:41
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIPinROffset.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIPinROffset.cxx                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     06/02/08    First release of TIPinROffset        ***/
/***  dvo   1.2     09/08/08    Changes for R15.2.0 compatibility    ***/
/***                                                                 ***/
/***********************************************************************/


//******************************************************************************
//
//  Module : TIPinROffset.cxx
//  Purpose: Source file for TIPinROffset
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "TIPinROffset.hxx"
#include "TIPinROffset.mid"
#include "math.h"
#include "strings.h"
#define BUFFER_DATA_SIZE 1024

extern ev_SiteNumber ev_ExprSite;               /* Expression processor will stuff this with the
                                                   site that is being executed */
                                                   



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
   if( Filename[0] == '/' ) { //Absolute path
     if( Filename[strlen( Filename ) - 1] == '/' ) { // Absolute Path only
       sprintf( EVt_msg, "File name(%s) is not complete.\n It is required to log results", Filename );
       fprintf(stdout, "%s\n", EVt_msg);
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
        fprintf(stdout, "%s\n", EVt_msg);
        return( NULL );
     }
     else  // Relative Path and file name
      ( void )sprintf( pathname, "%s%s", dir, Filename );
   }
   if( ( log_file = fopen( pathname, "r" ) ) == ( FILE* )NULL ) {  // Open file in append mode
     ( void )sprintf( EVt_msg, "Unable to open file '%s'.", EV_NS( pathname ) );
     fprintf(stdout, "%s\n", EVt_msg);
     fclose(log_file);
     return( NULL );
   }
   return( log_file );
} // End of EVt_open_out_file

time_t to_seconds(char *src_date)
{
        const char *fmt = "%a %b %d %T %Y";
	struct tm tmp_time;
	if(! *src_date) return 0; /* this means an error */
	strptime(src_date, fmt, &tmp_time);
	return mktime(&tmp_time);
}

//------------------------------------------------------------------------------
evc_ArrayId TIPinROffset::Execute( void )
{
   int i,j,c=0,char_ctr=0,flag=0,marker_line = 0,rctr=0;
   char tmpword[1024] = "";
   char tmp_tmpword[128] = "";
   char *offset= NULL;
   char rline[128]="0:0";
   char tmp_rline[1024] = "";
   FILE* offset_file;
   FILE* timing_file;
   char *pinchannel = NULL;
   char pogo_ck_date[BUFFER_DATA_SIZE] = "";
   int num_pins = PinName.NumPins();


   if(PinName.NumPins() == 0) 
     fprintf(stdout, "Must be atleast ONE PIN in the PinList.\n");

   evc_ArrayId  offset_value;
   offset_value.SetDataType("Ohm");
   offset_value.SetNumPoints(1024);
   for(int ii = 0; ii < 1024 ; ii++ )
     offset_value.SetFloatValue(0.0, ii );

   evc_ArrayId  return_value;
   return_value.SetDataType("Ohm");
   return_value.SetNumPoints(PinName.NumPins());
   for(int ii = 0; ii < num_pins ; ii++ )
     return_value.SetFloatValue(0.0, ii );


   EV_String Rcalfile = "/opt/ltx_nic/calfiles/pathResistance";

   offset_file = EVt_open_out_file( Rcalfile, __FILE__, __LINE__ );
   if(offset_file == NULL ){
     return(return_value);
   }

   while((c = getc(offset_file)) != EOF) {
      while((c != '\0') && (c != '\n')) {
    	 if( c == ' '  && c == '\t' ){
    	   *(tmpword + char_ctr++) = ' ';
    	 }   
    	 else{
    	    *(tmpword + char_ctr++ )= c;
    	     //fprintf(stdout," tmpword = %s\n",tmpword);
    	 }
    	 *(tmpword + char_ctr) = '\0';
    	 c = getc(offset_file);	    
      }

      // load tmpword into tmp_tmpword when # does not exist	 
      if (strstr(tmpword,"#") == NULL  && *(tmpword+1)!= '\0'){       
    	  sprintf(tmp_tmpword,"%s\0",tmpword);
      }
      else {
    	  //fprintf(stdout,"string has # in it\n");
    	  sprintf(tmp_tmpword,"%s\0","#");
      }    
     //fprintf(stdout," value of tmp_tmpword = %s\n",tmp_tmpword);
      char_ctr = 0;
     *tmpword = '\0';

      if(strstr(tmp_tmpword, "FileDate:") != NULL )
        strcpy(pogo_ck_date,tmp_tmpword);
   
      // start searching for the pin once past PathResistance:
      if (strstr(tmp_tmpword,"PathResistance:") != NULL && (marker_line == 0)){
    	      marker_line = 1;
    	      //fprintf("change to hash so it won't fall into the loop below\n");
    	      sprintf(tmp_tmpword,"%s\0","#"); /* so it won't drop into the loop the first time */
      }
      
      if ((marker_line == 1) && (strstr(tmp_tmpword,"#") == NULL) &&(strstr(tmp_tmpword,":") == NULL) &&strlen(tmp_tmpword) > 11){
       //fprintf(stdout,"line has no : or # in it \n");
       //fprintf(stdout," tmp_tmpword in resistance loop = %s\n",tmp_tmpword);  
    	for(i = 0,j = 0,rctr=0; i <= strlen(tmp_tmpword);i++){
          while((tmp_tmpword[i] == ' ') && j == 0){
             i++;
    	  }
          while(tmp_tmpword[i] != ' ' && tmp_tmpword[i] != '\0'){
    	     tmp_rline[j] = tmp_tmpword[i]; 
    	     j++;
    	     i++;
    	  }
          tmp_rline[j] = '\0';
    		  //fprintf(stdout,"tmp_rline = %s\n",tmp_rline);
    	  i++; 
    	  if(strcmp(tmp_rline,"Pin") == 0) {
    	     rctr =0;
             strcpy(tmp_rline," ");
             while (tmp_tmpword[i] != ' ')  {
    	       rline[rctr]=tmp_tmpword[i];
    	       i++;
    	       rctr++;
    	     }
    	     rline[rctr] = ':';
             rline[rctr+1] = '\0';
             rctr++;  			   
    	    //fprintf(stdout,"rline = %s and rctr = %d\n",rline,rctr);
    	     j=0;
          }
          else if(strcmp(tmp_rline,"Path_Resistance") == 0) {
    	    //fprintf(stdout,"inside loop to get resistance\n");
    	    while((tmp_tmpword[i] == ' ')||(tmp_tmpword[i] == '\t')){/*burn counter while spaces */
    	      i++;
    	    }
    	    while((tmp_tmpword[i] != ' ')&&(tmp_tmpword[i] != '\t')) {
    	       rline[rctr]=tmp_tmpword[i];
    	       i++;
    	       rctr++;
    	    }
    	    rline[rctr]='\0';
    	    //fprintf(stdout,"rline with res = %s\n",rline);
    	    j=0; 
          }
          else{
    	    /* init */ 
    	    i++;
            j=0;
          }
    		 
    	} /*end of for i */
      
    	/* at this point  rline should contain channel and the R measurement*/
    	if((strcmp(rline,"0:0")== 0) && (marker_line == 0)) {
    	  fprintf(stdout," Marker, PathResistance: is not found\n");

    	}
    	else{
    	   pinchannel=strtok(rline,":");
    	   offset = strtok(NULL,":");
    	   offset_value.SetFloatValue(strtod(offset,NULL),atoi(pinchannel));
           //fprintf(stdout," rline = %s:%s\n",offset, pinchannel);
    	}   
      }
   } /* end of while c != EOF */
   fclose(offset_file);


   char returnstr[80] = "";
   char tmpstr[80] = "";
 
   for (int pin_counter = 0; pin_counter < num_pins; pin_counter++) { 
     evc_Pgid    Pin_test = EVt_next_pin(PinName, pin_counter);
     if(!Pin_test.Valid())
       break;  // End of pin group

     int dutpgid = (int) Pin_test;
     PackagePin *pkgpin = EV_CURTP->GetPackagePin(dutpgid);
     strcpy(tmpstr, pkgpin->GetTCStr(ev_ExprSite));
     if(strtok(tmpstr," ")) {
        for(i=0,j=0;i<=strlen(tmpstr);i++){
           if(tmpstr[i]!=' ') {returnstr[j]=tmpstr[i];j++;}
        }
        returnstr[j]='\0'; /* returnstr - contains the pin channel */
     }
     ev_ArrayFloat* offset_array = offset_value.GetFloatArray();
     return_value.SetFloatValue(offset_array[atoi(returnstr)],pin_counter);
     if(PinName.IsPin())
       break;  // Single pin group

   }

   EV_String Tcalfile = "/opt/ltx_nic/calfiles/timing_th1";

   timing_file = EVt_open_out_file( Tcalfile, __FILE__, __LINE__ );
   if(timing_file == NULL ){
     return(return_value);
   }
  
   char cal_date[BUFFER_DATA_SIZE] = "";

   while(!feof(timing_file)){
     fgets(cal_date,BUFFER_DATA_SIZE,timing_file);
     if(strstr(cal_date,"Creation Date")!=NULL)
       break;
   }
   fgets(cal_date,BUFFER_DATA_SIZE,timing_file);

   char temp_cal_date[BUFFER_DATA_SIZE] = "";
   char temp_pogo_date[BUFFER_DATA_SIZE] = "";

   int ii = 0;
   int jj = 0;
   int startp = 0;

   if(cal_date[strlen(cal_date) -1] == '\n')
     startp = strlen(cal_date) -25;
   else
     startp = strlen(cal_date) -24;
     
   for( ii = startp, jj = 0; ii < strlen(cal_date); ii++,jj++ ){
      if(cal_date[ii] != '\n')
        temp_cal_date[jj] = cal_date[ii];
   }
   temp_cal_date[jj] = '\0';


   if(pogo_ck_date[strlen(pogo_ck_date) -1] == '\n')
     startp = strlen(pogo_ck_date) -25;
   else
     startp = strlen(pogo_ck_date) -24;

   for( ii = startp, jj = 0; ii < strlen(pogo_ck_date) ; ii++,jj++ ){
      if(pogo_ck_date[ii] != '\n')
        temp_pogo_date[jj] = pogo_ck_date[ii];
   }
   temp_pogo_date[jj] = '\0';


   time_t cal_t = to_seconds(temp_cal_date);
   time_t pogo_ck_t = to_seconds(temp_pogo_date);

   if(pogo_ck_t == 0)
      fprintf(stdout,"%s\n", "Error in getting creation date time samp for pathResistance file\n"); 
   else if(cal_t == 0)
      fprintf(stdout,"%s\n", "Error in getting creation date time samp for timing cal file\n"); 
   else if(pogo_ck_t < cal_t)
      fprintf(stdout,"%s\n", "Pogo_ck is not run after timing cal. Please run pogo ck"); 

   fclose(timing_file);
   return(return_value);
                         
 } // TIPinROffset::Execute */

//------------------------------------------------------------------------------
void TIPinROffset::ProgramLoad( void )
{
} // TIPinROffset::ProgramLoad */

//------------------------------------------------------------------------------
void TIPinROffset::ProgramUnLoad( void )
{
} // TIPinROffset::ProgramUnLoad */

//------------------------------------------------------------------------------
void TIPinROffset::ProcessStart( void )
{
} // TIPinROffset::ProcessStart */

//------------------------------------------------------------------------------
void TIPinROffset::ProcessEnd( void )
{
} // TIPinROffset::ProcessEnd */

//------------------------------------------------------------------------------
void TIPinROffset::ResetRecover( void )
{
} // TIPinROffset::ResetRecover */

//------------------------------------------------------------------------------
const char* TIPinROffset::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TIPinROffset::CompileDate */

