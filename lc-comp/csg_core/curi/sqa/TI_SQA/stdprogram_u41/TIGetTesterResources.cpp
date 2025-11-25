/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name: TIGetTesterResources.cpp          ***/
/***                    Description: TIGetTesterResources.cpp        ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/

#include <Unison.h>
#include "Revision.cxx"

#define BUFFER_DATA_SIZE 4096
#define EV_NS(s) (((s) != NULL) ? (s) : "(Null)")

const char* STR_REV_NUM = StdProgRev;


static void cprintf( FILE* out_file, const char* format, ... )
{
   va_list arg_pointer;
   char    buffer[BUFFER_DATA_SIZE];
// Get the variable argument list and send it off to sprintf to create our output line.
   va_start( arg_pointer, format );
   vsprintf( buffer, format, arg_pointer );
   va_end( arg_pointer );
   //fprintf( stdout, buffer );
   //fflush( stdout );
   if( out_file != ( FILE* )NULL ) {
     fprintf( out_file, buffer );
     fflush( out_file );
   }
} //End of cprintf 

static FILE* EVt_open_out_file( const char* Filename, const char* file, const int line )
{
   FILE* log_file = ( FILE * )NULL;
   char  pathname [BUFFER_DATA_SIZE] = "";
   char EVt_msg[512];

   if( Filename[0] == '/' ) { //Absolute path
     if( Filename[strlen( Filename ) - 1] == '/' ) { // Absolute Path only
       sprintf( EVt_msg, "File name(%s) is not complete.\n It is required to log results", Filename );
       ERR.ReportError(ERR_GENERIC_CRITICAL, EVt_msg, UTL_VOID, NO_SITES, UTL_VOID);
       return( NULL );
     }
     else
       ( void )sprintf( pathname, "%s", Filename );
   }
   else { //relative path
     char dir[BUFFER_DATA_SIZE] = "";
     strcpy(dir, TestProg.GetDirectory());
     int ii;
     for( ii = strlen( dir ); ii > 0; ii-- )
       if( dir[ii] == '/' )
	 break;
     dir[ii + 1] = '\0'; // Remove file name
     if ( Filename[strlen( Filename ) - 1] == '/' ) { // Relative Path only
        sprintf( EVt_msg, "File name(%s) is not complete.\n It is required to log results",Filename );
        ERR.ReportError(ERR_GENERIC_CRITICAL, EVt_msg, UTL_VOID, NO_SITES, UTL_VOID);
        return( NULL );
     }
     else  // Relative Path and file name
      ( void )sprintf( pathname, "%s%s", dir, Filename );
   }
   if( ( log_file = fopen( pathname, "a+" ) ) == ( FILE* )NULL ) {  // Open file in append mode
     ( void )sprintf( EVt_msg, "Unable to open log file '%s'.", EV_NS( pathname ) );
     ERR.ReportError(ERR_GENERIC_CRITICAL, EVt_msg, UTL_VOID, NO_SITES, UTL_VOID);
     return( NULL );
   }
   return( log_file );
} // End of EVt_open_out_file

bool lookup_str(StringS str1, const char* str2){
   char tempbuff[4096];tempbuff[0] = '\0';
   char* nexttoken = NULL;
   strcpy( tempbuff, str1 );
   if( ( nexttoken = strtok( tempbuff, ",") )!= NULL ) {
     do {
        if(!strcmp(nexttoken,str2))
          return true;
       
     }while( ( nexttoken = strtok( NULL, "," ) )!= NULL );
   }
 
   return(false); 
}

BoolS TIGetTesterResources()
{
   FILE* out_file = EVt_open_out_file( "/opt/ltx_nic/TI_apps/TesterResourceUsage.txt", __FILE__, __LINE__ ); // output file for log
   
   if( out_file == ( FILE* )NULL ) {
     return false;
   }

   PinML allpg =  TestProg.GetActiveAdapterboard().GetPinList();

   int max_pin = -1;
   int count_normal = 0;
   int count_supply = 0;
   int count_analog = 0;
   int count_cbit = 0;
   int count_null = 0;
   int count_gnd = 0;
   int count_resource = 0;
   int count_sms = 0;
   int count_ctmu = 0;
   int count_dpro = 0;
   int count_ganged = 0;
   int count_awghsb = 0;
   int count_dighsb = 0;


   double max_vil = 0.0;
   double max_vih = 0.0;


   char  start_date_stamp[25] = "";
   time_t start_time = time( ( time_t * )0 );
   struct tm *sts = localtime( &start_time );
   strftime( start_date_stamp, sizeof( start_date_stamp ), "%b %d %Y %T", sts );
   
   SiteIter site_iter = LoadedSites.Begin();
   SITE EVs_site;
   
   StringS analog_pins("");
   StringS normal_pins("");
   StringS cbit_pins("");
   StringS power_pins("");
   StringS sms_pins("");
   StringS ctmu_pins("");
   StringS dpro_pins("");
   StringS ganged_supplies("");

   for (site_iter.Begin(); !site_iter.End(); site_iter++){
      EVs_site = site_iter.GetValue();
      PinMLIter pin_iter(allpg.Begin());
      
      for (pin_iter.Begin(); !pin_iter.End(); pin_iter++){
         PinM pin_test = *pin_iter;
	 	 
         if (pin_test == UTL_VOID)
	   break;
	 if (pin_test.GetChannelName(EVs_site)== NULL) continue;
	 //fprintf(stdout, "Site : %d Channel : %s\n", EVs_site, (const char*)pin_test.GetChannelName(EVs_site)); //Debug
	 PinType PT(pin_test.GetPinType());
	 PintypeTypeS type = PT.GetBasicType();
	 
	 if(type == PINTYPE_POWER_PIN){
	   if(strstr(power_pins,pin_test.GetChannelName(EVs_site))!= NULL)
             if(lookup_str(power_pins, pin_test.GetChannelName(EVs_site)))
               continue;
           if(strncmp(EV_NS(pin_test.GetChannelName(EVs_site)),"GND",3)){
             if(count_supply > 0)
                power_pins += ",";
              count_supply++;
              power_pins += pin_test.GetChannelName(EVs_site);
           }

	 }
	 else if(type == PINTYPE_DIGITAL_PIN ){
	   if(strstr(normal_pins,pin_test.GetChannelName(EVs_site))!= NULL)
             if(lookup_str(normal_pins, pin_test.GetChannelName(EVs_site)))
               continue;
           if(count_normal > 0)
              normal_pins += ",";
           count_normal++;
           normal_pins += pin_test.GetChannelName(EVs_site);
           if(atoi(pin_test.GetChannelName(EVs_site)) > max_pin)
             max_pin = atoi(pin_test.GetChannelName(EVs_site));
 
	 }
	 else if(type == PINTYPE_ANALOG_PIN) {
	   if(strstr(analog_pins,pin_test.GetChannelName(EVs_site))!= NULL)
             if(lookup_str(analog_pins, pin_test.GetChannelName(EVs_site)))
               continue;
           if(count_analog > 0)
              analog_pins += ",";
           count_analog++;
           analog_pins += pin_test.GetChannelName(EVs_site);

	 }
	 else if(type == PINTYPE_RESOURCE_PIN) {
	   if(strstr((pin_test.GetChannelName(EVs_site)),"SMS")!=NULL){
              if(strstr(sms_pins,pin_test.GetChannelName(EVs_site))!= NULL)
                if(lookup_str(sms_pins, pin_test.GetChannelName(EVs_site)))
                  continue;
              if(count_sms > 0) 
                sms_pins += ",";
              count_sms++;
              sms_pins += pin_test.GetChannelName(EVs_site);
           }
           if(strstr((pin_test.GetChannelName(EVs_site)),"DPRO")!=NULL){
              if(strstr(dpro_pins,pin_test.GetChannelName(EVs_site))!= NULL)
                if(lookup_str(dpro_pins, pin_test.GetChannelName(EVs_site)))
                  continue;
              if(count_dpro > 0) 
                dpro_pins += ",";
              count_dpro++;
              dpro_pins += pin_test.GetChannelName(EVs_site);
           }
           if(strstr((pin_test.GetChannelName(EVs_site)),"ctmu")!=NULL){
             if(strstr(ctmu_pins,pin_test.GetChannelName(EVs_site))!= NULL)
               if(lookup_str(ctmu_pins, pin_test.GetChannelName(EVs_site)))
                 continue;
              if(count_ctmu > 0)
                 ctmu_pins += ",";
              count_ctmu++;
              ctmu_pins += pin_test.GetChannelName(EVs_site);
           }

	 }
	 else if(type == PINTYPE_CBIT_PIN) {
	   if(strstr(cbit_pins,pin_test.GetChannelName(EVs_site))!= NULL)
             if(lookup_str(cbit_pins, pin_test.GetChannelName(EVs_site)))
               continue;
           if(count_cbit > 0)
              cbit_pins += ",";
           count_cbit++;
           cbit_pins += pin_test.GetChannelName(EVs_site);

	 }

      }

   }
   cprintf(out_file,"\n\nTest program:%s%s ",(const char*)TestProg.GetDirectory(),(const char*)SYS.GetProgramFileName());
   cprintf(out_file, "date:%s ",start_date_stamp);
   cprintf(out_file,"USP:%s ",STR_REV_NUM);
   cprintf(out_file, "total digital:%d ",count_normal);
   cprintf(out_file, "highest:%d ",max_pin);
   cprintf(out_file, "supplies:%d ",count_supply);
   cprintf(out_file, "analog:%d ",count_analog);
   cprintf(out_file, "sms:%d ",count_sms);
   cprintf(out_file, "dpro:%d ",count_dpro);
   cprintf(out_file, "ctmu:%d ",count_ctmu);

   int num_CPM_vecs = 0;
   int num_DPM_vecs = 0;
   int total_vecs = 0;
   int num_pats = TestProg.GetNumberOfLoadedPatterns();
   //cprintf(out_file, "total patterns:%d ",num_pats); //Debug
   
   for(int pid = 1; pid <= num_pats; pid++) {
      Pattern pat = TestProg.GetLoadedPattern(pid);
      if(pat.Valid()) {        
	//cprintf(out_file, "pattern :%s ",(const char*)pat.GetName()); //Debug
	 int nvecs = pat.GetNumberOfVectors();
	  //cprintf(out_file, "vectors :%d ",nvecs); //Debug
	 total_vecs += nvecs;
      }
   }
   cprintf(out_file, "total pattern memory:%d ",total_vecs);
   

   StringS pintype_str("");
   StringS max_vil_str("");
   StringS max_vih_str("");
   int count_pintype = 0;

   site_iter = LoadedSites.Begin();
   for(int pin_counter = 0; pin_counter < allpg.GetNumPins(); pin_counter++) {
      PinM pin_test = allpg[pin_counter];
      PinType pin_type(pin_test.GetPinType());                         
      if(pin_type.Valid() == false) continue;
      if(strstr(pintype_str,pin_type.GetName())!= NULL)
        if(lookup_str(pintype_str, pin_type.GetName()))
          continue;

      if(count_pintype > 0) 
        pintype_str += ",";
      count_pintype++;
      pintype_str += pin_type.GetName();

      bool header = false;
      int num_cs = pin_type.GetNumberOfConstraints();
      for(int ii = 0; ii < num_cs; ii++) {
         for(site_iter.Begin(); !site_iter.End(); site_iter++){
            EVs_site = site_iter.GetValue();
            if((pin_type.GetConstraintName(ii) == "Vil") && (pin_type.GetUserConstraint(ii, PINTYPE_COL_MAX) != UTL_VOID)) {
	      if((pin_type.GetUserConstraint(ii, PINTYPE_COL_MAX))[EVs_site] > max_vil){
	        max_vil = (pin_type.GetUserConstraint(ii, PINTYPE_COL_MAX))[EVs_site];
		
	      }
	
            }
	    if((pin_type.GetConstraintName(ii) == "Vih") && (pin_type.GetUserConstraint(ii, PINTYPE_COL_MAX) != UTL_VOID)) {
	      if((pin_type.GetUserConstraint(ii, PINTYPE_COL_MAX))[EVs_site] > max_vih){
                max_vih = (pin_type.GetUserConstraint(ii, PINTYPE_COL_MAX))[EVs_site];

	      }
            }

         }
      }
   }

   cprintf(out_file, "Vil Max:%.2fV ",max_vil);
   cprintf(out_file, "Vih Max:%.2fV\n",max_vih);
   
   //check cpm/dpm etc using BQ8050
   if( out_file != ( FILE* )NULL ) {
     fclose( out_file );
   }

   return true;

}
