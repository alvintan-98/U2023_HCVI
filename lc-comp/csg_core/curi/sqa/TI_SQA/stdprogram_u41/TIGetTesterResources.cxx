 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIGetTesterResources.cxx                
        VERSION NO.     : 1.6
        FILE CREATED    : 11/29/12 14:31:38
        PREVIOUS DELTA  : 07/26/11 14:46:12
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIGetTesterResources.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIGetTesterResources.cxx         ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***	mdua	1.1	02/01/08	Release TIGetTesterResource  ***/
/***    mdua    1.2     02/11/08        changes for ganged supplies  ***/
/***    lah     1.3     02/18/08        Mahesh fixes for EX crashes  ***/
/***                                    caused by null defined pins  ***/
/***    lah     1.4     04/24/08        Merge data to 1 line         ***/
/***    dvo     1.5     09/04/08        Changes for R15.2.0          ***/
/***    dvo     1.6     07/26/11        Add correct SCCS header      ***/
/***							             ***/
/***********************************************************************/



//******************************************************************************
//
//  Module : TIGetTesterResources.cxx
//  Purpose: Source file for TIGetTesterResources
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "TIGetTesterResources.hxx"
#include "TIGetTesterResources.mid"
#include <TIPattern.hxx>
#include <tester_struct.h>
#include "Revision.cxx"

#define BUFFER_DATA_SIZE 4096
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

boolean lookup_str(EV_String str1, const char* str2){
   char tempbuff[4096];tempbuff[0] = '\0';
   char* nexttoken = NULL;
   strcpy( tempbuff, str1.getSafeString() );
   if( ( nexttoken = strtok( tempbuff, ",") )!= NULL ) {
     do {
        if(!strcmp(nexttoken,str2))
          return TRUE;
       
     }while( ( nexttoken = strtok( NULL, "," ) )!= NULL );
   }
 
   return(FALSE); 
}

boolean isgangedsupply( EV_Pgid& pin_test, int& num_ganged, int site ){
    int tcnum = pin_test.GetTCNum(site);
    EVO_PinType* pin_type = pin_test.GetEVO_PinType();
    boolean ganged_ps = FALSE;

    if(EV_IS_VALID_CPS(tcnum)){
      int cps_num = EV_GET_CPS_CHANNEL(tcnum);
      if((ev_ts -> DynamicConfig.CompositeCps[cps_num - 1]) > 1){
        ganged_ps = TRUE;
        num_ganged = ev_ts -> DynamicConfig.CompositeCps[cps_num - 1];
      }
      
    }

    if(EV_IS_VALID_ECPS(tcnum)){
      int ecps_num = EV_GET_CPS_CHANNEL(tcnum);
      if((ev_ts -> DynamicConfig.CompositeCps[ecps_num - 1]) > 1){
        ganged_ps = TRUE;
        num_ganged = ev_ts -> DynamicConfig.CompositeCps[ecps_num - 1];
      }
      
    }

    if(EV_IS_VALID_DPS(tcnum)){
      int dps_num = EV_GET_DPS_CHANNEL(tcnum);
      if((ev_ts -> DynamicConfig.CompositeDps[dps_num - 1]) > 1){
        ganged_ps = TRUE;
        num_ganged = ev_ts -> DynamicConfig.CompositeDps[dps_num - 1];
      }
    }

    if(EV_IS_VALID_OVI(tcnum)){
      int ovi_num = EV_GET_OVI_CHANNEL(tcnum);
      if((ev_ts -> DynamicConfig.CompositePowerVI[ovi_num - 1]) > 1){
        ganged_ps = TRUE;
        num_ganged = ev_ts -> DynamicConfig.CompositePowerVI[ovi_num - 1];
      }
    }

    if(EV_IS_VALID_HCOVI(tcnum)){
      int hcovi_num = EV_GET_HCOVI_CHANNEL(tcnum);
      if((ev_ts -> DynamicConfig.CompositePowerVI[hcovi_num - 1]) > 1){
        ganged_ps = TRUE;
        num_ganged = ev_ts -> DynamicConfig.CompositePowerVI[hcovi_num - 1];       
      }
    }
    return(ganged_ps);

}


//------------------------------------------------------------------------------
boolean TIGetTesterResources::Execute( void )
{
   FILE* out_file = EVt_open_out_file( "/opt/ltx_nic/TI_apps/TesterResourceUsage.txt", __FILE__, __LINE__ ); // output file for log

   evc_Pgid allpg =  evc_RunTime::GetAllPins();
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
   double max_vil = 0.0;
   double max_vih = 0.0;

   char  start_date_stamp[25] = "";
   time_t start_time = time( ( time_t * )0 );
   struct tm *sts = localtime( &start_time );
   strftime( start_date_stamp, sizeof( start_date_stamp ), "%b %d %Y %T", sts );

   ev_SiteIterator Iter (EV_CURTP -> GetLoadedSites ());
   for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()){
      EV_String analog_pins("");
      EV_String normal_pins("");
      EV_String cbit_pins("");
      EV_String power_pins("");
      EV_String sms_pins("");
      EV_String ctmu_pins("");
      EV_String dpro_pins("");
      EV_String ganged_supplies("");
      
      for(int pin_counter = 0; pin_counter < allpg.NumPins(); pin_counter++) {
         EV_Pgid pin_test = allpg.GetPgid(pin_counter);
         if(pin_test.GetTCStr(site)== NULL) continue;
         ev_RTLS_pin_type RTLS_pin_type = pin_test.GetPinType();
         if(RTLS_pin_type == POWER_PIN || RTLS_pin_type == HIGH_POWER_PIN ){
           if(strstr(power_pins.getSafeString(),pin_test.GetTCStr(site))!= NULL)
             if(lookup_str(power_pins, pin_test.GetTCStr(site)))
               continue;
           if(strncmp(EV_NS(pin_test.GetTCStr(site)),"GND",3)){
              if(count_supply > 0)
                 power_pins += ",";
              count_supply++;
              power_pins += pin_test.GetTCStr(site);
              int num_ganged = 0;
              if(isgangedsupply(pin_test,num_ganged,site)){
                if(count_ganged > 0) 
                  ganged_supplies += ",";
                ganged_supplies += pin_test.GetTCStr(site);
                ganged_supplies.concatSprintf("[%d/%.2fA]",num_ganged,(pin_test.GetEVO_PinType())->GetMaxCurrent ());
                count_ganged++;
              }               
           }
         }
         else if(RTLS_pin_type == NORMAL_PIN ){
           if(strstr(normal_pins.getSafeString(),pin_test.GetTCStr(site))!= NULL)
             if(lookup_str(normal_pins, pin_test.GetTCStr(site)))
               continue;
           if(count_normal > 0)
              normal_pins += ",";
           count_normal++;
           normal_pins += pin_test.GetTCStr(site);
           if(atoi(pin_test.GetTCStr(site)) > max_pin)
             max_pin = atoi(pin_test.GetTCStr(site));
         }
         else if(RTLS_pin_type == ANALOG_PIN) {
           if(strstr(analog_pins.getSafeString(),pin_test.GetTCStr(site))!= NULL)
             if(lookup_str(analog_pins, pin_test.GetTCStr(site)))
               continue;
           if(count_analog > 0)
              analog_pins += ",";
           count_analog++;
           analog_pins += pin_test.GetTCStr(site);
         }
         else if(RTLS_pin_type == RESOURCE_PIN) {
           if(strstr((pin_test.GetTCStr(site)),"SMS")!=NULL){
              if(strstr(sms_pins.getSafeString(),pin_test.GetTCStr(site))!= NULL)
                if(lookup_str(sms_pins, pin_test.GetTCStr(site)))
                  continue;
              if(count_sms > 0) 
                sms_pins += ",";
              count_sms++;
              sms_pins += pin_test.GetTCStr(site);
           }
           if(strstr((pin_test.GetTCStr(site)),"DPRO")!=NULL){
              if(strstr(dpro_pins.getSafeString(),pin_test.GetTCStr(site))!= NULL)
                if(lookup_str(dpro_pins, pin_test.GetTCStr(site)))
                  continue;
              if(count_dpro > 0) 
                dpro_pins += ",";
              count_dpro++;
              dpro_pins += pin_test.GetTCStr(site);
           }
           if(strstr((pin_test.GetTCStr(site)),"ctmu")!=NULL){
             if(strstr(ctmu_pins.getSafeString(),pin_test.GetTCStr(site))!= NULL)
               if(lookup_str(ctmu_pins, pin_test.GetTCStr(site)))
                 continue;
              if(count_ctmu > 0)
                 ctmu_pins += ",";
              count_ctmu++;
              ctmu_pins += pin_test.GetTCStr(site);
           }
         }
         else if(RTLS_pin_type == CBIT_PIN) {
           if(strstr(cbit_pins.getSafeString(),pin_test.GetTCStr(site))!= NULL)
             if(lookup_str(cbit_pins, pin_test.GetTCStr(site)))
               continue;
           if(count_cbit > 0)
              cbit_pins += ",";
           count_cbit++;
           cbit_pins += pin_test.GetTCStr(site);

         }
      }
   }
   cprintf(out_file,"\n\nTest program:%s ",EV_CURTP->GetDir());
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
   int num_pats = evc_RunTime::GetNumPatterns();

   for(int pid = 0; pid < num_pats; pid++) {
     const char *pat_name = evc_RunTime::GetPatternName(pid);
     if(pat_name != NULL) {
       evc_Pattern pat(pat_name);
       int nvecs = pat.NumVectors();
       PatternLV *patlv = (PatternLV *)EV_CURTP -> GetPatternPid(pid);
       if(patlv != NULL) {
         EVP_PatternContent pt = patlv -> GetPatternType().GetPatternContent();
         if((pt == EV_CPM_PAT)||(pt == EV_BASE_PAT)){
           num_CPM_vecs += nvecs;
         }
         else{
           num_DPM_vecs += nvecs;
         }
       }
     }
   }
   cprintf(out_file, "cpm:%d ",num_CPM_vecs);
   cprintf(out_file, "dpm:%d ",num_DPM_vecs);

   EV_String pintype_str("");
   EV_String max_vil_str("");
   EV_String max_vih_str("");
   int count_pintype = 0;

   for(int pin_counter = 0; pin_counter < allpg.NumPins(); pin_counter++) {
      EV_Pgid pin_test = allpg.GetPgid(pin_counter);
      EVO_PinType* pin_type = pin_test.GetEVO_PinType();
      if(pin_type == NULL) continue;

      if(strstr(pintype_str.getSafeString(),EV_NS(pin_type->GetFullName()))!= NULL)
        if(lookup_str(pintype_str, EV_NS(pin_type->GetFullName())))
          continue;

      if(count_pintype > 0) 
        pintype_str += ",";
      count_pintype++;
      pintype_str += EV_NS(pin_type->GetFullName());

      boolean header = FALSE;
      for( int ii = 0; ii < pin_type->GetNumRows() ; ii++){
        for( int jj = 0; jj < pin_type->GetNumColumns() ; jj++){
          const Expr *user_expr = pin_type->GetUserExpr(ii,jj);
          if(user_expr!=NULL){
            //if(!header){cprintf(out_file, "\nPinType %s:",EV_NS(pin_type->GetFullName())); header = TRUE; }
            if(!strcmp(pin_type->GetRowName(ii),"Vil") && !strcmp(pin_type->GetColumnName(jj),"Max"))
              if(user_expr->GetValue() > max_vil){
                max_vil = user_expr->GetValue();
                max_vil_str = EV_NS(user_expr->GetValue(ENGINEERING));
              }
            if(!strcmp(pin_type->GetRowName(ii),"Vih") && !strcmp(pin_type->GetColumnName(jj),"Max"))
              if(user_expr->GetValue() > max_vih){
                max_vih = user_expr->GetValue();
                max_vih_str = EV_NS(user_expr->GetValue(ENGINEERING));
              }
          }
        }
      }

   }

   cprintf(out_file, "Vil Max:%s ",max_vil_str.getSafeString());
   cprintf(out_file, "Vih Max:%s\n",max_vih_str.getSafeString());

   return(( boolean )TRUE ); // default return.  Need to be replaced by programmer
} // TIGetTesterResources::Execute */

//------------------------------------------------------------------------------
void TIGetTesterResources::ProgramLoad( void )
{
} // TIGetTesterResources::ProgramLoad */

//------------------------------------------------------------------------------
void TIGetTesterResources::ProgramUnLoad( void )
{
} // TIGetTesterResources::ProgramUnLoad */

//------------------------------------------------------------------------------
void TIGetTesterResources::ProcessStart( void )
{
} // TIGetTesterResources::ProcessStart */

//------------------------------------------------------------------------------
void TIGetTesterResources::ProcessEnd( void )
{
} // TIGetTesterResources::ProcessEnd */

//------------------------------------------------------------------------------
void TIGetTesterResources::ResetRecover( void )
{
} // TIGetTesterResources::ResetRecover */

//------------------------------------------------------------------------------
const char* TIGetTesterResources::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TIGetTesterResources::CompileDate */

