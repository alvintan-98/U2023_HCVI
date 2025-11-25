// *************************************************************************************
//  Module      : TICREStest.cpp
//  Description : TICREStest method
//
// *************************************************************************************
#include "TICREStest.h"
#include "TWPDL.h"
#include "TWPDLexterns.h"
#include <ev_ns.hxx>
#include <math.h>

#define BUFFER_DATA_SIZE 1024
#define BUFSIZE  256
#define EVt_NEG_ABS(value) (((value) < 0.0) ? (value) : -(value))
#define EVt_ABS(value) (((value) < 0.0) ? -(value) : (value))
char EVt_msg[512];

//##################################cprintf##################################
//#                                                                         #
//#  This function outputs the results to dataviewer and also logs to file  #
//#  if it exists.                                                          #
//#                                                                         #
//###########################################################################

static void cprintf(FILE* out_file, const char* format, ...) 
{
  va_list arg_pointer;
  char buffer[BUFFER_DATA_SIZE];
  // Get the variable argument list and send it off to sprintf to create our output line.
  va_start(arg_pointer, format);
  vsprintf(buffer, format, arg_pointer);
  va_end(arg_pointer);
  if (out_file != ( FILE* )NULL) {
    fprintf(out_file, buffer);
    fflush(out_file);
  }

} //End of cprintf 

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
  if (Filename[0] == '/') 
  { //Absolute path
    if (Filename[strlen( Filename ) - 1] == '/') { // Absolute Path only
      sprintf(EVt_msg, "File name(%s) is not complete.\n It is required to log results", Filename);
      ERR.ReportError(ERR_GENERIC_CRITICAL, EVt_msg, UTL_VOID, NO_SITES, UTL_VOID);
      return(NULL);
    }
    else
      (void)sprintf(pathname, "%s", Filename);
  }
  else { //relative path
    char dir[BUFFER_DATA_SIZE] = "";
    strcpy(dir, TestProg.GetDirectory());
    int ii;
    for (ii = strlen( dir ); ii > 0; ii--)
      if (dir[ii] == '/')
        break;
    dir[ii + 1] = '\0'; // Remove file name
    if (Filename[strlen( Filename ) - 1] == '/') { // Relative Path only
       sprintf(EVt_msg, "File name(%s) is not complete.\n It is required to log results",Filename);
       ERR.ReportError(ERR_GENERIC_CRITICAL, EVt_msg, UTL_VOID, NO_SITES, UTL_VOID);
       return(NULL);
    }
    else  // Relative Path and file name
      (void)sprintf(pathname, "%s%s", dir, Filename);
  }
  if ((log_file = fopen( pathname, "a+" ) ) == ( FILE* )NULL) {  // Open file in append mode
       sprintf(EVt_msg, "Unable to open log file '%s'.", EV_NS( pathname ));
       ERR.ReportError(ERR_GENERIC_CRITICAL, EVt_msg, UTL_VOID, NO_SITES, UTL_VOID);
       return(NULL);
  }
  return(log_file);

} // End of EVt_open_out_file

//######################################################################### 
//#                                                                       #
//#  This Function sends CRES values to testware.                         #
//#                                                                       #
//#########################################################################

bool TWPDLCRESData(char* name, float value, const char* units, SITE site) 
{
  Sites present_sites = ActiveSites;
  RunTime.SetActiveSites(site); 

  TWPDLDataLogRealVariable(name, units, value, TWMinimumData);
  
  RunTime.SetActiveSites(present_sites);   
  return true;
} 

//######################################################################### 
//#                                                                       #
//#  This Function reads value from specs                                 #
//#                                                                       #
//#########################################################################

BasicVar ReadGlobSpec(const char * Flag) 
{   
  Object obj = Object :: Find(Flag);
  if (obj.Valid()) {  //found parameter
      if (obj.GetType() == OBJ_PARAM) {					      
  	  Parameter myparam = obj; 
          Expression myexpr = myparam.GetExpression(PARAM_SELECTED);
          BasicVar myvar = myexpr.GetValue();
          return myvar;		 
      }
      else {
        return UTL_VOID;
      }
  }   
  else {
     return UTL_VOID;
  }
}

//################################################################# Execute
//#                                                                       #
//#  This is the actual main TestMethod function, where execution starts  #
//#                                                                       #
//#########################################################################

TMFAMILY_CLASS(TICREStest)

TM_RETURN TICREStest::Execute()
{
  TMResultM local_result = TM_NOTEST;
  TMResultM test_result  = TM_NOTEST;
  if (RunTime.ResetPressed()) {
      SetResult(test_result);
      return TM_HAS_RESULT;
  }
  Sites SavedSites = ActiveSites;
  SiteIter site_iter = SavedSites.Begin();

  FILE* out_file;
  if ((Filename != "") && (Filename != UTL_VOID))
       out_file = EVt_open_out_file( Filename, __FILE__, __LINE__ ); // output file for log
  else
      out_file = NULL;         

  if (Stat_Analysis_Output == UTL_VOID)
      Stat_Analysis_Output = true;


  FloatS I1	      = Forced_current_1;
  FloatS I2	      = Forced_current_2;
  FloatS meas_range = Max_expected_voltage != UTL_VOID ? Max_expected_voltage : (FloatS)2.0;
  FloatS meas_delay = Measurement_delay != UTL_VOID ? Measurement_delay : (FloatS)500e-6;
  UnsignedS Averages   = Measurement_averages;
  FloatS max_I = EVt_NEG_ABS(Forced_current_2); //maximum force current
  FloatS min_V = EVt_NEG_ABS(meas_range);
  FloatS max_V = EVt_ABS(meas_range);
  FloatS min_V_clamp = EVt_NEG_ABS(meas_range);
  FloatS max_V_clamp = EVt_ABS(meas_range);


  char resource[15] = "";
  char CRESInstance[BUFSIZE] = "";
  BasicVar SpecVal;

  SpecVal = ReadGlobSpec("TIScreenPrint");
  bool TIScreenPrint = SpecVal != UTL_VOID ? SpecVal.GetBoolS() : (BoolS)false;

  SpecVal = ReadGlobSpec("CRESInstance"); 
  StringS CRESInstanceStr = (SpecVal != UTL_VOID) && (strcmp(SpecVal.GetStringS(),"") != 0) ? SpecVal.GetStringS() : (StringS)"0";
  strcpy(CRESInstance, CRESInstanceStr); 

  if (Levels_setup.Valid())
      Levels_setup.Execute();
    	   
  // execute optional CallAfterSetup function call
  if (CallAfterSetup.Valid()) {
      if (CheckReturnType(CallAfterSetup, SV_ENUM, SV_SCALAR_M, "TM_RESULT")) {
	  local_result = CallAfterSetup.Execute().GetEnumM();
	  test_result = AccumulateResults(test_result, local_result);
      }
      else
	  CallAfterSetup.Execute();
  }
  if (RunTime.ResetPressed()) {
      SetResult(test_result);
      return TM_HAS_RESULT;
  }

  RunTime.Breakpoint("AfterSetup",(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),"AfterSetup", "DCTest","",UTL_VOID));
    
  FloatM1D first_meas(Test_pins.GetNumPins(), 0.0); //can also use Resize(Test_pins.GetNumPins(), 0V)
  FloatM1D second_meas(Test_pins.GetNumPins(), 0.0); 
  FloatM1D sim_meas(Test_pins.GetNumPins(), 0.0);
  Per_pin_measurements.Resize(Test_pins.GetNumPins(), 0.0);
  FloatM single_meas = 0.0;
  FloatM mean_resistance = 0.0;
  FloatM sum_resistance = 0.0;
  FloatM sum_resistance_squares = 0.0;
  FloatM count = 0.0;


  if (Max_allowed_current == UTL_VOID) { //do serial measurements one pin at a time
      PinMLIter pin_iter(Test_pins.Begin());
      int pin_counter = 0;
      for (; !pin_iter.End(); pin_iter++,pin_counter++) {
           PinM pin_test = *pin_iter;	   
           if (pin_test == UTL_VOID)
  	       break;	
  	//Using DCTEST
  	   DCTEST.Setup (pin_test, VI_FORCE_I, EVt_NEG_ABS(I1), EVt_NEG_ABS(I1), VI_MEASURE_V, EVt_NEG_ABS(meas_range), max_V_clamp, min_V_clamp); 
           DCTEST.Measure (pin_test, MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED, VI_MAKE_BEFORE_BREAK, Measurement_delay, UTL_VOID, Averages, single_meas, sim_meas[pin_counter]);	
           first_meas.SetValue(pin_counter,single_meas);
  	   if (Test_pins.GetNumPins() == 1)
  	       break;	
      }	      
  }
  else if (Max_allowed_current != UTL_VOID) {
  	   DCTEST.Setup (Test_pins, VI_FORCE_I, EVt_NEG_ABS(I1), EVt_NEG_ABS(I1), VI_MEASURE_V, EVt_NEG_ABS(meas_range), max_V_clamp, min_V_clamp); 
           DCTEST.Measure (Test_pins, MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED, VI_MAKE_BEFORE_BREAK, Measurement_delay, UTL_VOID, Averages, first_meas, sim_meas);		
  }

    //----- Setup second current and measure again: 

  if (Max_allowed_current == UTL_VOID) { //do serial measurements one pin at a time
      PinMLIter pin_iter(Test_pins.Begin());
      int pin_counter = 0;
      for (; !pin_iter.End(); pin_iter++,pin_counter++) {
           PinM pin_test = *pin_iter;	   
           if (pin_test == UTL_VOID)
  	       break;	
  	   //Using DCTEST
  	   DCTEST.Setup (pin_test, VI_FORCE_I,  EVt_NEG_ABS(I2),  EVt_NEG_ABS(I2), VI_MEASURE_V, EVt_NEG_ABS(meas_range), max_V_clamp, min_V_clamp); 
           DCTEST.Measure (pin_test, MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED, VI_MAKE_BEFORE_BREAK, Measurement_delay, UTL_VOID, Averages, single_meas, sim_meas[pin_counter]);
  	   second_meas.SetValue(pin_counter,single_meas);  	
           if (Test_pins.GetNumPins() == 1)
  	       break;	
      }	      
  }
  else if (Max_allowed_current != UTL_VOID) {
    	   DCTEST.Setup (Test_pins, VI_FORCE_I, EVt_NEG_ABS(I2), EVt_NEG_ABS(I2), VI_MEASURE_V, EVt_NEG_ABS(meas_range), max_V_clamp, min_V_clamp); 
	   DCTEST.Measure (Test_pins, MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED, VI_MAKE_BEFORE_BREAK, Measurement_delay, UTL_VOID, Averages, second_meas, sim_meas); 	  
  }

  //----- Compute resistance and test for each pin:
  bool header2 = true;
  bool fileheader2 = true;
  bool printoutput = true;
  bool ret_status = false;
  char testwarestring[512];
  testwarestring[0] = '\0';
  char pinbuff[512];
  pinbuff[0] = '\0';
  char tw_pinbuff[31];
  tw_pinbuff[0] = '\0';

  char tempbuff[512];
  tempbuff[0] = '\0';
  char ppidstr[512];
  ppidstr[0] = '\0';
  char tempstr[512];
  tempstr[0] = '\0';
  int ii = 0;
  int jj = 0;
  //const char * ppidstrptr;
  char tmpstr[80];
  char res = 'P';

	
  SITE site;
  for (site_iter.Begin(); !site_iter.End(); site_iter++) 
  { // start measure context block
    site = site_iter.GetValue();      
    FloatM max_value = 0.0;
    FloatM min_value = 999.0;
    bool header = true;
    bool fileheader1 = true;
    
    PinMLIter pin_iter(Test_pins.Begin());
    int pin_counter = 0;

    for (; !pin_iter.End(); pin_iter++,pin_counter++)
    {
      PinM Pin_test = *pin_iter;	   
      if (Pin_test == UTL_VOID)
          break;
      //----- Make pass/fail decision:
      float  test_value;
      FloatS  err_value = 999;
      if (RunTime.ConnectedToTester())
      {        
        test_value = ( (EVt_ABS(I2) - EVt_ABS(I1)) > 1e-20 ) ? ( (EVt_ABS(second_meas[site][pin_counter]) - EVt_ABS(first_meas[site][pin_counter])) / (EVt_ABS(I2) - EVt_ABS(I1)) ) 
        					     : err_value;  
        if ( (EVt_ABS(first_meas[site][pin_counter]) >= (EVt_ABS(meas_range) - 0.008)) 
             ||(EVt_ABS(second_meas[site][pin_counter]) >= (EVt_ABS(meas_range) - 0.008 ))) //taking care of worse accuracy
        	test_value = 999;        
      }
      else 
        test_value = (SimulatedPerPinMeasurements == UTL_VOID)
        			 ? 0.0 : (float)SimulatedPerPinMeasurements[site][pin_counter];

      Per_pin_measurements[site][pin_counter] = test_value;
    	
      char* nexttoken = NULL;
      int kk = 0;

      strcpy(tempbuff, Pin_test.GetName());
      if (RelayPinControl == 1)
      {
        for (kk = 0; kk < strlen(tempbuff); kk++)
	{
          if (tempbuff[kk] == '_' && tempbuff[kk+1] == '_')
	  {
            tempbuff[kk] = '\0';
            break;
          }
          else
            continue;
        }
        strcpy(pinbuff,tempbuff);
      }
      else if (RelayPinControl == 2)
      {
        if((nexttoken = strstr( tempbuff, "__" ))!= NULL)
            strcpy(pinbuff, &nexttoken[2]);
        else
            strcpy(pinbuff,tempbuff);
      }
      else if (RelayPinControl == 0)
      {
        strcpy(pinbuff,tempbuff);
      }
    	
      if (((High_limit != UTL_VOID) && (test_value > High_limit[site])) || 
	   ((Low_limit != UTL_VOID) && (test_value < Low_limit[site]))) {
	   res = 'F';		    
      }
      else {
	   res = 'P';
      }

	//----- Print to measurements to DataViewer if TIScreenPrint is TRUE.
      if (TIScreenPrint)  {
         fflush(stdout);
         if (header)fprintf(stdout,"\n\n\nP/F\tSITE\tPIN NAME\tFORCE I1\tFORCE I2\tMEASURE V1\tMEASURE V2\tCOMPUTED RES\tTEST\tROW\n");
         fflush(stdout);
         if (header)fprintf(stdout,"----------------------------------------------------------------------------------------------------------------------------------------------------------\n");
         fflush(stdout);
         fprintf(stdout,"%c\t%d\t%8s\t%fA\t%fA\t%fV\t%fV\t%fOhms\t%s\t%s\n",res,site,
        		(const char*)Pin_test.GetName(),(float)EVt_NEG_ABS(I1),(float)EVt_NEG_ABS(I2),
        		(float)first_meas[site][pin_counter],(float)second_meas[site][pin_counter],test_value,
        		(const char*)RunTime.GetActiveTest().GetName(),(const char*)RunTime.GetActiveTestBlockName());
         fflush(stdout);
         header = false;
         header2 = true;
      }
      testwarestring[0] = '\0';
    	
      if (TWDatalog == 1) {
          sprintf( testwarestring, "CR_%s_%d_", CRESInstance, (int)RunTime.GetActiveTestBlockIndex() );
      }
      if (TWDatalog == 2) {
          AdapterPinInfo PinInfo = TestProg.GetActiveAdapterboard().GetPinInfo(Pin_test);
          strcpy(tmpstr, PinInfo.PPId);
          if (strlen(tmpstr) == 0)
              strcpy(tempstr,"0");  
          else
              strcpy(tempstr,tmpstr);
          if (strtok(tempstr," ")) {
              for (ii=0,jj=0;ii<=strlen(tempstr);ii++){
                   if (tempstr[ii]!=' ') {
        	       ppidstr[jj]=tempstr[ii];
        	       jj++;
                   }
              }
              ppidstr[jj]='\0';
          }
          sprintf( testwarestring, "CR_%s_%d_%s_", CRESInstance,(int)RunTime.GetActiveTestBlockIndex(), ppidstr);
      }
    	
      for(kk=0 ; pinbuff[kk] != '\0' && kk < (TWNameLen - strlen(testwarestring)); ++kk)
          tw_pinbuff[kk] = pinbuff[kk];
          
      tw_pinbuff[kk] = '\0';
      strcat( testwarestring, tw_pinbuff );
      ret_status = TWPDLCRESData( testwarestring, test_value, "Ohm", site );

      //----- Print the measurements to file
      if( out_file != ( FILE* )NULL ) {
         if(fileheader1)cprintf(out_file,"\n\n\nP/F\tSITE\tPIN NAME\tFORCE I1\tFORCE I2\tMEASURE V1\tMEASURE V2\tCOMPUTED RES\tTEST\tROW\n");
         if(fileheader1)cprintf(out_file,"----------------------------------------------------------------------------------------------------------------------------------------------------------\n");
         cprintf(out_file,"%c\t%d\t%8s\t%fA\t%fA\t%fV\t%fV\t%fOhms\t%s\t%s\n",res, site,
        		  (const char*)Pin_test.GetName(),(float)EVt_NEG_ABS(I1),(float)EVt_NEG_ABS(I2),
        		  (float)first_meas[site][pin_counter],(float)second_meas[site][pin_counter],test_value,
        		  (const char*)RunTime.GetActiveTest().GetName(),(const char*)RunTime.GetActiveTestBlockName());
         fileheader1 = false;
         fileheader2 = true;
      }

	// Calculation for standard deviation and Three sigma if Quality_Paramters flag is set TRUE
      if (Stat_Analysis_Output == true) {
         sum_resistance[site] += test_value;
         count[site]++;
         sum_resistance_squares[site]+= test_value*test_value;
      }

      //----- Record min/max resistance values  
           
      if (test_value > max_value[site]) {
         max_value[site] = test_value;
         max_resistance[site] = max_value[site];
         Worst_pin_max[site]  = Pin_test.GetName();
      }
           
      if (test_value <= min_value[site]) {
         min_value[site] = test_value;
         min_resistance[site] = min_value[site];
         Worst_pin_min[site] = Pin_test.GetName();
      }

      if (Test_pins.GetNumPins() == 1)
    	  break;    	    
    }// End of for (pin_counter = 0; ... loop

    if (((High_limit != UTL_VOID) && (max_value[site] > High_limit[site])) || 
       ((Low_limit != UTL_VOID) && (min_value[site] < Low_limit[site]))) {
         test_result[site] = TM_FAIL;
         res = 'F';		
    }
    else {
       test_result[site] = TM_PASS;
       res = 'P';
    }
    		  //----- Print the measurements to DataViewer 
    if (TIScreenPrint) { 
        fflush(stdout);
        if (header2)fprintf(stdout,"\n%-5s""%-5s""%-20s""%-25s""%-20s""%-25s\n","P/F","Site","Worst Min Pin","Worst Min Value (Ohms)","Worst Max Pin","Worst Max Value (Ohms)\n");
        fflush(stdout);
        if (header2)fprintf(stdout,"--------------------------------------------------------------------------------------------------\n"); 
        fflush(stdout);
        fprintf(stdout,"%-5c""%-5d""%-20s""%-25f""%-20s""%-25f\n",res,site,
        	      (const char*)Worst_pin_min[site],(float)min_resistance[site],
        	      (const char*)Worst_pin_max[site],(float)max_resistance[site]);	     
        fflush(stdout);
        header2 = false;
    } 

      //----- Print to measurements to file 
    if (out_file != ( FILE* )NULL) { 
        if(fileheader2)cprintf(out_file,"\n\n%-5s""%-5s""%-20s""%-25s""%-20s""%-25s\n","P/F","Site","Worst Min Pin","Worst Min Value (Ohms)","Worst Max Pin","Worst Max Value (Ohms)");
        if(fileheader2)cprintf(out_file,"\n--------------------------------------------------------------------------------------------------\n"); 
        cprintf(out_file,"%-5c""%-5d""%-20s""%-25f""%-20s""%-25f\n",res,site,
        		(const char*)Worst_pin_min[site],(float)min_resistance[site],
        		(const char*)Worst_pin_max[site],(float)max_resistance[site]);         
        fileheader2 = false;
    } 
    if (TWDatalog == 1 || TWDatalog == 2) {
	sprintf( testwarestring, "CRESMIN_%s_%d", CRESInstance, (int)RunTime.GetActiveTestBlockIndex());
	ret_status = TWPDLCRESData( testwarestring, min_resistance[site], "Ohm", site );
	sprintf( testwarestring, "CRESMAX_%s_%d", CRESInstance, (int)RunTime.GetActiveTestBlockIndex());
	ret_status = TWPDLCRESData( testwarestring, max_resistance[site], "Ohm", site );
    } 
	   
  }//for site

  site_iter = ActiveSites.Begin();
  if (Stat_Analysis_Output == true) 
  {
    for (site_iter.Begin(); !site_iter.End(); site_iter++) 
    { // start measure context block
      site = site_iter.GetValue();

      Mean_Resistance[site] =  sum_resistance[site]/count[site];
      Standard_Deviation[site] = sqrt (EVt_ABS(((count[site] * sum_resistance_squares[site]) 
        							       - (sum_resistance[site]*sum_resistance[site]))
        							       / (count[site]*(count[site] - 1.0))));
      Three_Sigma_High[site] = (3.0 * Standard_Deviation[site]) + Mean_Resistance[site];
      Three_Sigma_Low[site] = EVt_ABS(Mean_Resistance[site] - (3.0 * Standard_Deviation[site]));
      if (TIScreenPrint) {
         fflush(stdout);
         fprintf(stdout,"\n\n%-5s""%-15s""%-20s""%-25s""%-20s\n","Site","Mean (Ohms)","Std Deviation","3Sigma High","3Sigma Low");
         fflush(stdout);
         fprintf(stdout,"\n--------------------------------------------------------------------------------------------------\n"); 
         fprintf(stdout,"%-5d""%-15f""%-20f""%-25f""%-20f\n",site,(float)Mean_Resistance[site],
        		(float)Standard_Deviation[site],(float)Three_Sigma_High[site], 
        		(float)Three_Sigma_Low[site]);
      }

      //----- Print to measurements to file
      if (out_file != ( FILE* )NULL ) {
         cprintf(out_file,"\n\n%-5s""%-15s""%-20s""%-25s""%-20s\n","Site","Mean (Ohms)","Std Deviation","3Sigma High","3Sigma Low");
         cprintf(out_file,"\n--------------------------------------------------------------------------------------------------\n"); 
         cprintf(out_file,"%-5d""%-15f""%-20f""%-25f""%-20f\n",site, (float)Mean_Resistance[site],
        		  (float)Standard_Deviation[site], (float)Three_Sigma_High[site], 
        		  (float)Three_Sigma_Low[site]);
      }
      if (TWDatalog == 1 || TWDatalog == 2) {
         sprintf( testwarestring, "CRESAVG_%s_%d", CRESInstance, (int)RunTime.GetActiveTestBlockIndex());
         ret_status = TWPDLCRESData( testwarestring, Mean_Resistance[site], "Ohm", site );
         sprintf( testwarestring, "CRESSTDDEV_%s_%d", CRESInstance, (int)RunTime.GetActiveTestBlockIndex());
         ret_status = TWPDLCRESData( testwarestring, Standard_Deviation[site], "Ohm", site );
      }
    }
  }

    // execute optional CallAtEnd function call
  if (CallAtEnd.Valid()) {
      if (CheckReturnType(CallAtEnd, SV_ENUM, SV_SCALAR_M, "TM_RESULT")) {
          local_result = CallAtEnd.Execute().GetEnumM();
          test_result = AccumulateResults(test_result, local_result);
      }
      else
          CallAtEnd.Execute();
  }

  if (!RunTime.ConnectedToTester() && SimulatedPerPinMeasurements == UTL_VOID)
      test_result = SimulatedTestResult;

  SetResult(test_result);
  return TM_HAS_RESULT;
}

//############################################################## ParamCheck
//#                                                                       #
//#  Parameter check function, to check integrity of user inputs.         #
//#                                                                       #
//#########################################################################

BoolM TICREStest::ParamCheck()
{
  StringS error_message;
  int NumPins = Test_pins.GetNumPins();

  if (NumPins <= 0) 
  {
    error_message = "Test_pins is not specified or is empty. This field is required.";
    ERR.ReportError(ERR_INVALID_PIN, error_message, UTL_VOID, NO_SITES, Test_pins);
    return false;
  }
  if (!Forced_current_1.Valid()) {
     error_message = "A valid value for Forced_current_1 is required.";
     ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
     return false;
  }
  if (Forced_current_1.GetUnits() != "A") {
     error_message = "Forced_current_1 must be of type Amps.";
     ERR.ReportError(ERR_INVALID_PARAMETER, error_message, Forced_current_1, NO_SITES, UTL_VOID);
     return false;
  }
  if (EVt_ABS(Forced_current_1) < 1e-3) {
      error_message = "Forced_current_1 value is not allowed. "; 
      error_message += "The absolute value must be programmed as >= 1mA.";
      ERR.ReportError(ERR_INVALID_PARAMETER, error_message, Forced_current_1, NO_SITES, UTL_VOID);
      return false;
  }
  if (!Forced_current_2.Valid()) {
     error_message = "A valid value for Forced_current_2 is required.";
     ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
     return false;
  }
  if (Forced_current_2.GetUnits() != "A") {
     error_message = "Forced_current_2 must be of type Amps.";
     ERR.ReportError(ERR_INVALID_PARAMETER, error_message, Forced_current_2, NO_SITES, UTL_VOID);
     return false;
  }
  if (EVt_ABS(Forced_current_2) < 1e-3) {
      error_message = "Forced_current_2 value is not allowed. "; 
      error_message += "The absolute value must be programmed as >= 1mA.";
      ERR.ReportError(ERR_INVALID_PARAMETER, error_message, Forced_current_2, NO_SITES, UTL_VOID);
      return false;
  }
  if (EVt_ABS(Forced_current_1) >= EVt_ABS(Forced_current_2) ) {
     error_message = "The absolute value of Forced_current_1 should always be less than absolute value of Forced_current_2.";
     ERR.ReportError(ERR_INVALID_PARAMETER, error_message, Forced_current_1, NO_SITES, UTL_VOID);
     return false;
  }
  if (Max_allowed_current != UTL_VOID) {
      if (NumPins*EVt_ABS(Forced_current_1) > EVt_ABS(Max_allowed_current)) {
          error_message = "Forced_current_1 value is too high. ";
          error_message += "Divide test pins in more test columns OR ";
          error_message += "Program the absolute value of Forced_current_1 as: ";
          error_message += "\nNumPins * Forced_current_1 <= Max_allowed_current.";
          ERR.ReportError(ERR_INVALID_PARAMETER, error_message, Forced_current_1, NO_SITES, UTL_VOID);
          return false;
          
      }
      if (NumPins*EVt_ABS(Forced_current_2) > EVt_ABS(Max_allowed_current)) {
          error_message =  "Forced_current_2 value is too high. ";
          error_message += "Divide test pins in more test columns OR ";
          error_message += "Program the absolute value of Forced_current_2 as: ";
          error_message += "\nNumPins * Forced_current_2 <= Max_allowed_current. " ; 
          ERR.ReportError(ERR_INVALID_PARAMETER, error_message, Forced_current_2, NO_SITES, UTL_VOID);
          return false;
          
      }

  }
  if (Measurement_delay != UTL_VOID && Measurement_delay < 0) {
      error_message = "Measurement_delay value is not allowed. The value must be >= 0, or default (blank).";
      ERR.ReportError(ERR_INVALID_PARAMETER, error_message, Measurement_delay, NO_SITES, UTL_VOID);
      return false;
  }
  if (Measurement_averages < 1 || Measurement_averages > 100) {
      error_message = "Measurement_averages value must be an integer between 1 and 100, inclusive.";
      ERR.ReportError(ERR_INVALID_PARAMETER, error_message, Measurement_averages, NO_SITES, UTL_VOID);
      return false;
  }
  if ((High_limit == UTL_VOID) && (Low_limit == UTL_VOID)) {
       error_message = "Both limits are omitted. Atleast one must be specified.";
       ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
       return false;
  }
  return true;

}

BoolM TICREStest::Initialize()
{
  BoolM init_status(true);  
  return (init_status);
}

TICREStest *TICREStest::ParamPtr;

TMResultM TICREStest::Callback()
{
// callback coding
  TMResultM local_result = TM_NOTEST;
  return local_result;
}

TICREStest::TICREStest()
{
  StringS text_field;

  AddInputParameter(Test_pins, "Test_pins");
  SetParameterAttribute("Test_pins", "tooltip", "Pin expression listing pins to be tested");
  text_field = "    Test_pins (Input argument, Single value Pin group type):\n";
  text_field += "\n";
  text_field += "This is a pin group expression, which specifies which pins are to be\n";
  text_field += "used by this Test Method.  Pin groups must be pre-defined in the Package\n";
  text_field += "Tool.\n"; 
  text_field += "These are pin groups which must only have Tester Pin Card resources\n";
  text_field += "associated with them.\n";
  text_field += "Examples:\n";
  text_field += "    All_ins\n";
  text_field += "    All_ins - XtalI\n";
  text_field += "-------------------------------------------------------------";
  SetParameterAttribute("Test_pins", "description", text_field);
  
  AddInputParameter(Levels_setup, "Levels_setup");
  text_field = "Optional Levels object executed prior to performing the test";
  SetParameterAttribute("Levels_setup", "tooltip", text_field);
  text_field = "LevelsObject - An optional Levels object to be executed prior to performing ";
  text_field += "the test.<br>";
  text_field += "If ExecuteSitesSerially is enabled, the Levels object will be executed ";
  text_field += "for each site prior to the test.";
  SetParameterAttribute("Levels_setup", "description", text_field);

  AddInputParameter(CallAfterSetup, "CallAfterSetup");
  text_field = "Optional FunctionCall executed prior to performing the test";
  SetParameterAttribute("CallAfterSetup", "tooltip", text_field);
  text_field = "CallAfterSetup - An optional FunctionCall object allowing execution of any ";
  text_field += "valid Unison function. This routine will be executed after execution of ";
  text_field += "the optional LevelsObject, but prior to performing any preset activities or ";
  text_field += "performing the test.<br>";
  text_field += "If the CallAfterSetup routine has a return type of TMResultM or EnumM&lt TM_RESULT &gt, ";
  text_field += "it's return value will be included in the block test result:";
  text_field += "<table border=1><tr><td><b>Return Value</b></td><td><b>Previous Block Test Result</b></td>";
  text_field += "<td><b>Resultant Block Test Result</b></td></tr>";
  text_field += "<tr><td>TM_PASS</td><td>TM_NOTEST</td><td>TM_PASS</td></tr>";
  text_field += "<tr><td>TM_PASS</td><td>Not TM_NOTEST</td><td>no change</td></tr>";
  text_field += "<tr><td>Not TM_PASS</td><td>TM_NOTEST or TM_PASS</td><td>FunctionCall result</td></tr>";
  text_field += "<tr><td>Not TM_PASS</td><td>Not (TM_NOTEST or TM_PASS)</td><td>no change</td></tr></table>";
  text_field += "If the block test return type is other than TMResultM or EnumM&lt TM_RESULT &gt, ";
  text_field += "it will be ignored.<br>";
  text_field += "If ExecuteSitesSerially is enabled, the FunctionCall will be executed ";
  text_field += "for each site prior to the test.";
  SetParameterAttribute("CallAfterSetup", "description", text_field);

  Forced_current_1.SetUnits("A");
  AddInputParameter(Forced_current_1, "Forced_current_1");
  text_field = "Forced current 1";
  SetParameterAttribute("Forced_current_1", "tooltip", text_field);
  text_field =  "   Forced_current_1 (Input argument, Single value Current type):\n";
  text_field += "\n";
  text_field += "This is a required entry.  \n";
  text_field += "The current to be applied to the Test_pins during the first voltage\n";
  text_field += "measurement used to accomplish a resistance test.  The test is\n";
  text_field += "performed by measuring the voltages with the Per-Pin PMU (PPMU) or PMU, \n";
  text_field += "at two different applied currents and then computing the resistance as:\n";
  text_field += "\nThe 2nd forced current should be higher than the 1st forced current.\n";
  text_field += "\n";
  text_field += "   R = (V2 - V1) / ( I2 - I1)\n";
  text_field += "\n";
  text_field += "NOTE: TICREStest will actually force the Negative Absolute current regardless\n";
  text_field += "	  the input forced current value is positive or negative.\n";
  text_field += "\n";
  text_field += "\nThe following tester's instrument will be used to parallely force current: \n";
  text_field += "On VX250 or VX500: Forced_current < 50mA --> Pin Load\n";
  text_field +=  "On VX4:		     Forced_current < 30mA --> Pin Load\n";
  text_field +=  "On EX:		     Forced_current < 25mA --> PPMU\n";
  text_field +=  "and TICREStest will use PPMU to measure voltage for each pin in parallel. \n";
  text_field +=  "\n";
  text_field +=  "If the Forced_current is higher than the spec limit for each tester,\n";
  text_field +=  "PMU will be used to serially force current and measure voltage for each pin.\n";
  text_field +=  "\n";
  text_field +=  "In most case in order to avoid the negative calculated resistance, \n";
  text_field +=  "the gap between Forced_current_1 and Forced_current_2 should be \n";
  text_field +=  "between 10mA and 15mA.\n";
  text_field +=  "Furthermore, it is recommended that the minimum forced_current to be 10mA.\n";
  text_field +=  "\n";
  text_field +=  "Examples:\n";
  text_field +=  "\n";
  text_field +=  "	  15mA\n";
  text_field +=  "-------------------------------------------------------------\n";
  SetParameterAttribute("Forced_current_1", "description", text_field);

  Forced_current_2.SetUnits("A");
  AddInputParameter(Forced_current_2, "Forced_current_2");
  text_field = "Forced current 2";
  SetParameterAttribute("Forced_current_2", "tooltip", text_field);
  text_field =  "    Forced_current_2 (Input argument, Single value Current type):\n";
  text_field += "\n";
  text_field += "This is a required entry.  \n";
  text_field += "The current to be applied to the Test_pins during the second voltage\n";
  text_field += "measurement used to accomplish a resistance test.  The test is\n";
  text_field += "performed by measuring the voltages with the Per-Pin PMU (PPMU) or PMU, \n";
  text_field += "at two different applied currents and then computing the resistance as:\n";
  text_field += "\nThe 2nd forced current should be higher than the 1st forced current.\n";
  text_field += "\n";
  text_field += "    R = (V2 - V1) / ( I2 - I1)\n";
  text_field += "\n";
  text_field += "NOTE: TICREStest will actually force the Negative Absolute current regardless\n";
  text_field += "	   the input forced current value is positive or negative.\n";
  text_field += "\n";
  text_field += "\nThe following tester's instrument will be used to parallely force current: \n";
  text_field += "On VX250 or VX500: Forced_current < 50mA --> Pin Load\n";
  text_field += "On VX4:		    Forced_current < 30mA --> Pin Load\n";
  text_field += "On EX: 		    Forced_current < 25mA --> PPMU\n";
  text_field += "and TICREStest will use PPMU to measure voltage for each pin in parallel. \n";
  text_field += "\n";
  text_field += "If the Forced_current is higher than the spec limit for each tester,\n";
  text_field += "PMU will be used to serially force current and measure voltage for each pin.\n";
  text_field += "\n";
  text_field += "In most case in order to avoid the negative calculated resistance, \n";
  text_field += "the gap between Forced_current_1 and Forced_current_2 should be \n";
  text_field += "between 10mA and 15mA.\n";
  text_field += "Furthermore, it is recommended that the minimum forced_current to be 10mA.\n";
  text_field += "\n";
  text_field += "Examples:\n";
  text_field += "\n";
  text_field += "    25mA\n";
  text_field += "-------------------------------------------------------------\n";
  SetParameterAttribute("Forced_current_2", "description", text_field);

  AddInputParameter(Stat_Analysis_Output, "Stat_Analysis_Output", "TRUE");
  text_field = "Stat_Analysis_Output a boolean flag";
  SetParameterAttribute("Stat_Analysis_Output", "tooltip", text_field);
  text_field =  "This is a flag which if TRUE, the Test method evaluates and \n";
  text_field += "displays the Quality related parameters: Standard Deviation, Mean\n";
  text_field += " Resistance, Three Sigma Low and Three Sigma High. User may \n";
  text_field += " choose to not evaluate these above parameters by setting this field to\n";
  text_field += "FALSE\n";
  text_field += " By default this field is enabled as TRUE\n";
  text_field += "\n";
  text_field += "Examples:\n";
  text_field += "\n";
  text_field += "FALSE\n";
  text_field += "TRUE\n";
  text_field += "-------------------------------------------------------------\n";
  SetParameterAttribute("Stat_Analysis_Output", "description", text_field);

  Max_allowed_current.SetUnits("A");
  AddInputParameter(Max_allowed_current, "Max_allowed_current");
  text_field = "Maximum allowed current";
  SetParameterAttribute("Max_allowed_current", "tooltip", text_field);
  text_field =  "    Max_allowed_current (Input argument, Single value Current type):\n";
  text_field += "\n";
  text_field += "This is the set of hardware constraints to be applied to the two Force current\n";
  text_field += "arguments in the test column. This constraint is intended as a precaution\n";
  text_field += "against destroying the device and is applicable when Per_Pin PMU(PPMU) is used\n";
  text_field += "\n";
  text_field += "It is highly recommended that the Max_allowed_current is defined.\n";
  text_field += "If not specified, measurements will be done in serial mode \n";
  text_field += "(one pin at a time) which may cause test time to increase significantly.\n";
  text_field += "\n";
  text_field += "The Max_allowed_current should be equaled or greater than  \n";
  text_field += "NumPins * (Forced_current_1 or Forced_current_2, whichever higher)\n";
  text_field += "\n";
  text_field += "Examples:\n";
  text_field += "     3.5A\n";
  text_field += "-------------------------------------------------------------\n";
  SetParameterAttribute("Max_allowed_current", "description", text_field);

  Max_expected_voltage.SetUnits("V");
  AddInputParameter(Max_expected_voltage, "Max_expected_voltage", "2V");
  text_field = "Maximum expected Voltage used to select measurement range";
  SetParameterAttribute("Max_expected_voltage", "tooltip", text_field);
  text_field =  "    Max_expected_voltage (Input argument, Single value Voltage type):\n";
  text_field += "\n";
  text_field += "This value is applied to the Per-Pin PMU (PPMU) voltage measuring range.\n";
  text_field += "This is the set of hardware ranges to be applied to the measuring\n";
  text_field += "instrument prior to the measurement being made.\n";
  text_field += "\n";
  text_field += "This is an optional entry, however it is default to 2V.\n";
  text_field += "If this input argument is not specified, TICREStest uses 2V voltage clamp.\n";
  text_field += "\n";
  text_field += "Examples:\n";
  text_field += "    2V\n";
  text_field += "-------------------------------------------------------------\n";
  SetParameterAttribute("Max_expected_voltage", "description", text_field);

  Measurement_delay.SetUnits("s");
  AddInputParameter(Measurement_delay, "Measurement_delay");
  text_field = "Delay applied after setup but before measurement (seconds)";
  SetParameterAttribute("Measurement_delay", "tooltip", text_field);
  text_field =  "    Measurement_delay (Input argument, Single value Time type):\n";
  text_field += "\n";
  text_field += "In most cases, leaving this entry blank will be sufficient delay (using\n";
  text_field += "internal defaults), but you may need to increase the time between the voltages\n";
  text_field += "are applied, and the measurements are made.\n";
  text_field += "\n";
  text_field += "Examples:\n";
  text_field += "\n";
  text_field += "    1mS\n";
  text_field += "    10mS\n";
  text_field += "-------------------------------------------------------------";
  SetParameterAttribute("Measurement_delay", "description", text_field);

  AddInputParameter(TWDatalog, "TWDatalog", "TWOption:OFF");
  text_field = "Selects the TestWare Datalogging";
  SetParameterAttribute("TWDatalog", "tooltip", text_field);
  text_field =  "    TWDatalog (Input argument, Single value 'TWOption' enum type):\n";
  text_field += "\n";
  text_field += "The enum inputs are: \n";
  text_field += "     TWOption:OFF	    - does not send any CRES data to the testware. \n";
  text_field += "     TWOption:ON	    - sends per pin CRES values,Min Resistance,Max Resistance\n";
  text_field += "			      Mean Resistance and Standard Deviation to testware\n";
  text_field += "     TWOption:ON_with_PPID - Same as TWOption:ON but also sends PPID with per pin\n";
  text_field += "			      CRES values.\n";
  text_field += "\n";
  text_field += "Examples:\n";
  text_field += "\n";
  text_field += "TWOption:OFF\n";
  text_field += "TWOption:ON\n";
  text_field += "-------------------------------------------------------------\n";
  SetParameterAttribute("TWDatalog", "description", text_field);

  AddInputParameter(RelayPinControl, "RelayPinControl", "RelayOption:NonRelay");
  text_field = "Selects the RelayOption";
  SetParameterAttribute("RelayPinControl", "tooltip", text_field);
  text_field =  "    RelayPinControl (Input argument, Single value 'RelayOption' enum type):\n";
  text_field += "\n";
  text_field += "The enum inputs are: \n";
  text_field += "     RelayOption:NonRelay  \n";
  text_field += "     RelayOption:RelayA    \n";
  text_field += "     RelayOption:RelayB    \n";
  text_field += "\n";
  text_field += "This argument will be mainly used by SPARC group.  SPARC uses relays to connect\n";
  text_field += "2 device pins to the same PEC.  The pin names for these 2 pins will be seperated\n";
  text_field += "by 2 underscores, for example, Pin1__Pin2.  When Relay A is ON,  testware\n";
  text_field += "variable will use Pin1.  When Relay B is ON,testware variable will use Pin2\n";
  text_field += "NonRelay Option is for non-sparc and TI standard.\n";
  text_field += "\n";
  SetParameterAttribute("RelayPinControl", "description", text_field);

  Low_limit.SetUnits("Ohm");
  AddInputParameter(Low_limit, "Low_limit");
  text_field = "Low test limit (Ohms)";
  SetParameterAttribute("Low_limit", "tooltip", text_field);
  text_field =  "    Low_limit (Input argument, Multiple value Resistance type):\n";
  text_field += "\n";
  text_field += "This is the set of the lower test limits to be applied to the test results.\n";
  text_field += "If Low_limit entry is blank, then the High_limit must be present, and the\n";
  text_field += "test result is only compared against the High_limit.  Low_limit, if\n";
  text_field += "specified, must be lower than the High_limit, in relative terms.\n";
  text_field += "Unspecified Low_limit will be default to 0Ohm. \n";
  text_field += "\n";
  text_field += "If this value is outside of the Per-Pin PMU (PPMU) current range, the\n";
  text_field += "Parametric Measurement Unit (PMU) is used, independent of any other\n";
  text_field += "arguments.\n";
  text_field += "\n";
  text_field += "Examples:\n";
  text_field += "\n";
  text_field += "    12Ohm\n";
  text_field += "    5KOhm\n";
  text_field += "-------------------------------------------------------------\n";
  SetParameterAttribute("Low_limit", "description", text_field);

  High_limit.SetUnits("Ohm");
  AddInputParameter(High_limit, "High_limit");
  text_field = "High test limit (Ohm)";
  SetParameterAttribute("High_limit", "tooltip", text_field);
  text_field =  "    High_limit (Input argument, Multiple value Resistance type):\n";
  text_field += "\n";
  text_field += "This is the set of the upper test limits to be applied to the test results.\n";
  text_field += "If High_limit entry is blank, then the Low_limit must be present, and the\n";
  text_field += "test result is only compared against the Low_limit.  High_limit, if\n";
  text_field += "specified, must be higher than the Low_limit, in relative terms.\n";
  text_field += "Unspecified High_limit will be default to 100Ohm. \n";
  text_field += "\n";
  text_field += "If this value is outside of the Per-Pin PMU (PPMU) current range, the\n";
  text_field += "Parametric Measurement Unit (PMU) is used, independent of any other\n";
  text_field += "arguments.\n";
  text_field += "\n";
  text_field += "Examples:\n";
  text_field += "\n";
  text_field += "    100Ohm\n";
  text_field += "    50KOhm\n";
  text_field += "-------------------------------------------------------------\n";
  SetParameterAttribute("High_limit", "description", text_field);

  AddInputParameter(CallAtEnd, "CallAtEnd");
  text_field = "Optional FunctionCall object executed after performing the test";
  SetParameterAttribute("CallAtEnd", "tooltip", text_field);
  text_field = "CallAtEnd - An optional FunctionCall object allowing execution of any ";
  text_field += "valid Unison function. This routine will be executed after completion of ";
  text_field += "the test execution and datalog activities.<br>";
  text_field += "If the CallAtEnd routine has a return type of TMResultM or EnumM&lt TM_RESULT &gt, ";
  text_field += "it's return value will be included in the block test result:";
  text_field += "<table border=1><tr><td><b>Return Value</b></td><td><b>Previous Block Test Result</b></td>";
  text_field += "<td><b>Resultant Block Test Result</b></td></tr>";
  text_field += "<tr><td>TM_PASS</td><td>TM_NOTEST</td><td>TM_PASS</td></tr>";
  text_field += "<tr><td>TM_PASS</td><td>Not TM_NOTEST</td><td>no change</td></tr>";
  text_field += "<tr><td>Not TM_PASS</td><td>TM_NOTEST or TM_PASS</td><td>FunctionCall result</td></tr>";
  text_field += "<tr><td>Not TM_PASS</td><td>Not (TM_NOTEST or TM_PASS)</td><td>no change</td></tr></table>";
  text_field += "If the block test return type is other than TMResultM or EnumM&lt TM_RESULT &gt, ";
  text_field += "it will be ignored.<br>";
  text_field += "If ExecuteSitesSerially is enabled, the FunctionCall will be executed ";
  text_field += "for each site after completion of the test.";
  SetParameterAttribute("CallAtEnd", "description", text_field);

  AddInputParameter(ShowAdditionalArgs, "ShowAdditionalArgs", "FALSE");
  text_field = "Displays additional method arguments when set to TRUE";
  SetParameterAttribute("ShowAdditionalArgs", "tooltip", text_field);
  text_field = "ShowAdditionalArgs - Boolean expression that enables display of additional ";
  text_field += "arguments if set to TRUE. The default value for this parameter is FALSE.";
  SetParameterAttribute("ShowAdditionalArgs", "description", text_field);

  AddInputParameter(Measurement_averages, "Measurement_averages", "5U");
  SetParameterAttribute("Measurement_averages", "display-if", "..ShowAdditionalArgs");
  text_field = "Number of samples to be averaged";
  SetParameterAttribute("Measurement_averages", "tooltip", text_field);
  text_field = "Measurement_averages - An optional unsigned expression that specifies the number ";
  text_field += "of samples to average to calculate the measurement. If omitted, the default of ";
  text_field += "5 samples will be asserted.";
  SetParameterAttribute("Measurement_averages", "description", text_field);
  
  Per_pin_measurements.SetUnits("Ohm");
  AddOutputParameter(Per_pin_measurements, "Per_pin_measurements");
  SetParameterAttribute("Per_pin_measurements", "display-if", "..ShowAdditionalArgs");
  text_field = "Output parameter containing per pin measurement values";
  SetParameterAttribute("Per_pin_measurements", "tooltip", text_field);
  text_field = "Per_pin_measurements - Output multisite floating point array containing ";
  text_field += "per pin measurement values.";
  SetParameterAttribute("Per_pin_measurements", "description", text_field);

  AddOutputParameter(Worst_pin_min, "Worst_pin_min");
  SetParameterAttribute("Worst_pin_min", "display-if", "..ShowAdditionalArgs");
  text_field = "Output parameter containing Pin having the least resistance value";
  SetParameterAttribute("Worst_pin_min", "tooltip", text_field);
  text_field = "Pin having the least resistance value(Output Argument).In\n";
  text_field += "a multisite environment";
  SetParameterAttribute("Worst_pin_min", "description", text_field);
  	  
  min_resistance.SetUnits("Ohm");
  AddOutputParameter(min_resistance, "min_resistance");
  SetParameterAttribute("min_resistance", "display-if", "..ShowAdditionalArgs");
  text_field = "Output parameter containing Least Resistance value";
  SetParameterAttribute("min_resistance", "tooltip", text_field);
  text_field = "Least Resistance value (Output Argument) ";
  SetParameterAttribute("min_resistance", "description", text_field);

  AddOutputParameter(Worst_pin_max, "Worst_pin_max");
  SetParameterAttribute("Worst_pin_max", "display-if", "..ShowAdditionalArgs");
  text_field = "Output parameter containing Pin having the highest Resistance";
  SetParameterAttribute("Worst_pin_max", "tooltip", text_field);
  text_field = "Pin having the highest Resistance(Output Argument). In";
  text_field += "a multisite environment";
  SetParameterAttribute("Worst_pin_max", "description", text_field);
  
  max_resistance.SetUnits("Ohm");
  AddOutputParameter(max_resistance, "max_resistance");
  SetParameterAttribute("max_resistance", "display-if", "..ShowAdditionalArgs");
  text_field = "Output parameter containing Max Resistance value";
  SetParameterAttribute("max_resistance", "tooltip", text_field);
  text_field = "Max Resistance value(Output Argument)";
  SetParameterAttribute("max_resistance", "description", text_field);

  Mean_Resistance.SetUnits("Ohm");
  AddOutputParameter(Mean_Resistance, "Mean_Resistance");
  SetParameterAttribute("Mean_Resistance", "display-if", "..ShowAdditionalArgs");
  text_field = "Output parameter containing Average value of Resistances";
  SetParameterAttribute("Mean_Resistance", "tooltip", text_field);
  text_field = "Average value of Resistances in a site (Output Argument)";
  SetParameterAttribute("Mean_Resistance", "description", text_field);

  Standard_Deviation.SetUnits("Ohm");
  AddOutputParameter(Standard_Deviation, "Standard_Deviation");
  SetParameterAttribute("Standard_Deviation", "display-if", "..ShowAdditionalArgs");
  text_field = "Output parameter containing Standard Deviation";
  SetParameterAttribute("Standard_Deviation", "tooltip", text_field);
  text_field = "Standard Deviation (Output Argument)";
  SetParameterAttribute("Standard_Deviation", "description", text_field);
  	  
  Three_Sigma_High.SetUnits("Ohm");
  AddOutputParameter(Three_Sigma_High, "Three_Sigma_High");
  SetParameterAttribute("Three_Sigma_High", "display-if", "..ShowAdditionalArgs");
  text_field = "Output parameter containing Three Sigma High";
  SetParameterAttribute("Three_Sigma_High", "tooltip", text_field);
  text_field = "Three Sigma High (Output Argument)";
  SetParameterAttribute("Three_Sigma_High", "description", text_field);

  Three_Sigma_Low.SetUnits("Ohm");
  AddOutputParameter(Three_Sigma_Low, "Three_Sigma_Low");
  SetParameterAttribute("Three_Sigma_Low", "display-if", "..ShowAdditionalArgs");
  text_field = "Output parameter containing Three_Sigma_Low";
  SetParameterAttribute("Three_Sigma_Low", "tooltip", text_field);
  text_field = "Three Sigma Low(Output Argument)";
  SetParameterAttribute("Three_Sigma_Low", "description", text_field);
  	  
  AddInputParameter(Filename, "Filename");
  text_field = "Filename for datalogging";
  SetParameterAttribute("Filename", "tooltip", text_field);
  text_field = "Filename for datalogging to a file. Example : 'Results/CRESdata.txt'";
  SetParameterAttribute("Filename", "description", text_field);

  AddInputParameter(SimulatedTestResult, "SimulatedTestResult", "TM_RESULT:TM_PASS");
  SetParameterAttribute("SimulatedTestResult", "display-if", "..ShowAdditionalArgs");
  text_field = "Test result expression returned in simulation mode";
  SetParameterAttribute("SimulatedTestResult", "tooltip", text_field);
  text_field = "SimulatedTestResult - If SimulatedPerPinMeasurements is empty, the ";
  text_field += "the SimulatedTestResult value will be returned as the block test ";
  text_field += "result in simulation mode. The default value for this parameter is TM_PASS.";
  SetParameterAttribute("SimulatedTestResult", "description", text_field);

  AddInputParameter(SimulatedPerPinMeasurements, "SimulatedPerPinMeasurements");
  SetParameterAttribute("SimulatedPerPinMeasurements", "display-if", "..ShowAdditionalArgs");
  text_field = "Value returned in PerPinMeasurements in simulation mode";
  SetParameterAttribute("SimulatedPerPinMeasurements", "tooltip", text_field);
  text_field = "SimulatedPerPinMeasurements - Multisite floating point array of values ";
  text_field += "to be returned in PerPinMeasurements when in simulation mode.";
  SetParameterAttribute("SimulatedPerPinMeasurements", "description", text_field);

  /*AddInputParameter(CharacterizationEnable,  "CharacterizationEnable", "FALSE");
  SetParameterAttribute("CharacterizationEnable", "display-if", "..ShowAdditionalArgs");
  text_field = "Enables execution of the CharacterizationObject when set to TRUE";
  SetParameterAttribute("CharacterizationEnable", "tooltip", text_field);
  text_field = "CharacterizationEnable - Boolean expression that enables execution of the ";
  text_field += "optional CharacterizationObject when set to TRUE. The default value for ";
  text_field += "this parameter is FALSE.";
  SetParameterAttribute("CharacterizationEnable", "description", text_field);

  AddInputParameter(CharacterizationObject,  "CharacterizationObject", "");
  SetParameterAttribute("CharacterizationObject", "display-if", "..ShowAdditionalArgs");
  text_field = "Optional Margin object executed when CharacterizationEnable is TRUE";
  SetParameterAttribute("CharacterizationObject", "tooltip", text_field);
  text_field = "CharacterizationObject - Optional Margin object executed when CharacterizationEnable ";
  text_field += "is set to TRUE.";
  SetParameterAttribute("CharacterizationObject", "description", text_field);*/
  // register breakpoints
  AddLocalBreakpoint("AfterSetup");
  //AddLocalBreakpoint("AfterPreset");
  AddLocalBreakpoint("AfterTest");
  // initialize class variables
  //run_time_characterization = false;

}

