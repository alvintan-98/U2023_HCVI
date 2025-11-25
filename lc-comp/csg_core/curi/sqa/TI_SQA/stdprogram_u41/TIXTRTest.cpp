/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name: TIXTRTest.cpp                     ***/
/***                    Description: TIXTRTest source file           ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/
#include "TIXTRTest.h"
#include "TWPDL.h"
#include "TWPDLexterns.h"

char ErrStr[1024] = "";
#define DefRowInThread 0
#define BUFSIZE  256
#define EVt_NEG_ABS(value) (((value) < 0.0) ? (value) : -(value))
#define EVt_ABS(value) (((value) < 0.0) ? -(value) : (value))


//---------------------- Begin Local Functions ----------------------------------------

BasicVar ReadGlobSpec(const char * Flag) {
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

bool UpdateVectors(StringM InputStr, int ThreadToUpdate, 
                       int RowInThread, PinML Pin, StringS LabelName) {

  //Check Args 
  PatternSetup pattern_setup = RunTime.GetActivePatternSetup();

  if ((ThreadToUpdate < 0) || (ThreadToUpdate > pattern_setup.GetNumberOfPatternBurst())) 
    return false;
  if ( !(Pin.Valid()) )
    return false;

  if(InputStr == UTL_VOID){
      sprintf(ErrStr,"UpdateVectors::ERROR - Enter an Input_string using the valid input \n"
                     "alias characters 'L' and 'H' used in this load pattern.\n");
      ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
      return false;  
  }
  
  PatternBurst burst = pattern_setup.GetPatternBurst(ThreadToUpdate);
  Pattern Pat = burst.GetPattern(RowInThread);
  if(!Pat.Valid()){
     sprintf(ErrStr,"UpdateVectors::ERROR - Couldn't find pattern in row %d of thread %d and\n"
                          "in the current active pattern sequence", RowInThread, ThreadToUpdate);
     ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
     return false;     
  }
  int LabelLocation = Pat.GetLabelLocation(LabelName);
  if(LabelLocation == -1){
     sprintf(ErrStr,"UpdateVectors::ERROR - Couldn't find label %s in the pattern %s\n"
                          "in row %d of thread %d in the current active pattern sequence.", 
                           (const char*)LabelName, (const char*)Pat.GetName(), RowInThread, ThreadToUpdate);
     ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);   
     return false; 
  } 
  
  // Note : start label should be in format <pattern name>.<label>.
  StringS start_label;
  IO.Print(start_label, "%s%s%s", Pat.GetName(),(StringS)".", LabelName);

  StringML vec_data;  
  
  SiteIter site_iter = ActiveSites.Begin();
  SITE site;
  
  for (site_iter.Begin(); !site_iter.End(); site_iter++) { 
    site = site_iter.GetValue();
    for( int ii = 0; ii <  (int)(InputStr[site].Length()); ii++)
    {
      char buff[256];
      sprintf(buff,"%c", InputStr[site][ii]);
      StringS mystr = buff;
      vec_data[site].PushBack(mystr);
    }      
  }
  //Call the Etic
/*cac
  UnsignedM BitsUpdated = DIGITAL.ModifyVectors( Pin, pattern_setup.GetPatternBurst(ThreadToUpdate).GetName(), start_label, vec_data );

  site_iter = ActiveSites.Begin(); 
  
  for (site_iter.Begin(); !site_iter.End(); site_iter++) { 
    site = site_iter.GetValue();        
    if (RunTime.ConnectedToTester()) {
       if (BitsUpdated[site] != (int)(InputStr[site].Length())) { 
        sprintf(ErrStr, "UpdateVectors::ERROR - ModifyVectors modified %d bits "
                        "in pattern thread %d for site %d. This should be equal to length of data input %d.\n",
			 (int)BitsUpdated[site], ThreadToUpdate, site, (int)InputStr[site].Length()); 
        ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, site, UTL_VOID);
	return false;
      }
    }
  }
cac */
  return false; // changed to false
}

bool TWPDLXTRData( const char* name, float value, const char* units, SITE site ) {

  Sites present_sites = ActiveSites;
  RunTime.SetActiveSites(site); 

  TWPDLDataLogRealVariable(name, units, value, TWMinimumData);

  RunTime.SetActiveSites(present_sites);
  return true;   

} 

//---------------------- End Local Functions ----------------------------------------

//################################################################# Execute
//#                                                                       #
//#  This is the actual main TestMethod function, where execution starts  #
//#                                                                       #
//#########################################################################
TMFAMILY_CLASS(TIXTRTest)

TM_RETURN TIXTRTest::Execute()
{
  TMResultM local_result = TM_NOTEST;
  TMResultM test_result  = TM_NOTEST;
  if (RunTime.ResetPressed()) {
      SetResult(test_result);
      return TM_HAS_RESULT;
  }
  
  char OutStr[BUFSIZE] = "";
  BasicVar SpecVal = ReadGlobSpec("TIScreenPrint"); 
  bool TIScreenPrint = SpecVal != UTL_VOID ? SpecVal.GetBoolS() : (BoolS)false;
  
  if (TIScreenPrint) printf("\n"); 
    
  bool UpdateRslt = UpdateVectors(Input_string, Pattern_index, DefRowInThread, Pattern_update_pin, Update_label);
  if (!UpdateRslt) {
      printf("\n\nUNSUCCESSFULLY in Updating Load Pattern.\n");
      test_result = TM_FAIL;
      SetResult(test_result); 
      return(TM_HAS_RESULT);
  }
  PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
  DIGITAL.ExecutePattern(pattern_setup.GetPatternBurst(Pattern_index).GetName());
  if (TIScreenPrint) printf("\n"); 
  
  FloatS measure_range;    
  if (Max_expected_current != UTL_VOID)
      measure_range = Max_expected_current;
  
  FloatM current_result = 0.0; 
  FloatM sim_meas = 0.0;   
  UnsignedS Measurement_averages = Averages;

  Sites present_sites = ActiveSites;
  SiteIter site_iter = ActiveSites.Begin();
  SITE active_site;
  for (site_iter.Begin(); !site_iter.End(); site_iter++) 
  {
    active_site = site_iter.GetValue();
    if (Execute_sites_serially)
        RunTime.SetActiveSites(active_site);
    pattern_setup.SetActivePins(Test_pins);
	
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
    //&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&& START ACTUAL TEST:
    
    DCTEST.Setup (DC_IO_pin, VI_FORCE_V, Forced_voltage, Forced_voltage, VI_MEASURE_I, measure_range, EVt_ABS(Max_expected_current), EVt_NEG_ABS(Max_expected_current)); 
    DCTEST.Measure (DC_IO_pin[0], MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED, VI_BREAK_BEFORE_MAKE, Measurement_delay, UTL_VOID, Measurement_averages, current_result, sim_meas);	 

    Measured_current[active_site] = current_result[active_site];
    if (TIScreenPrint)
        printf("Site %d - Input String: %s\tMeasured_current = %f\n", active_site, 
                 (const char*)Input_string[active_site], (float)Measured_current[active_site]);       
    
    // Send data to testware
    TWPDLXTRData( TW_variable, Measured_current[active_site], "A", active_site );

    if (((High_limit != UTL_VOID) 
       && (Measured_current[active_site] > High_limit)) 
       || ((Low_limit != UTL_VOID) 
       && (Measured_current[active_site] < Low_limit))) {
    	  test_result = TM_FAIL;
    }
    else  test_result = TM_PASS;
    //&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&& END ACTUAL TEST.	

    // execute optional CallAtEnd function call
    if (CallAtEnd.Valid()) {
      if (CheckReturnType(CallAtEnd, SV_ENUM, SV_SCALAR_M, "TM_RESULT")) {
          local_result = CallAtEnd.Execute().GetEnumM();
          test_result = AccumulateResults(test_result, local_result);
      }
      else
         CallAtEnd.Execute();
    }

  }
  if (Execute_sites_serially)
      RunTime.SetActiveSites(present_sites);
  
  
  SetResult(test_result);
  return TM_HAS_RESULT;

}
//############################################################## ParamCheck
//#                                                                       #
//#  Parameter check function, to check integrity of user inputs.         #
//#                                                                       #
//#########################################################################

BoolM TIXTRTest::ParamCheck()
{
  StringS error_message;
    
  PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
    
  if (!pattern_setup.Valid()) 
  {
    error_message = "PatternSequence object is not specified. It is a required entry.\n";
    ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
    return(false);
  }

  if(Test_pins == UTL_VOID)
  {
    error_message = "Test_pins are not specified. They are required.\n";
    ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
    return(false); 
  }

  if (Input_string == UTL_VOID) 
  {
    error_message = "Input_string not specified. \nEnter an Input_string using the valid alias characters used in this load pattern.\n";
    ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
    return(false); 
  }

  if (TW_variable == UTL_VOID) 
  {
    error_message = "Empty or invalid TW_varible. \nPlease enter a valid testware variable name\n";
    ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
    return(false); 
  }

  if ((Pattern_index == UTL_VOID) || (!pattern_setup.GetPatternBurst(Pattern_index).Valid()))
  {
    error_message = "Empty or Invalid Pattern index.\nPlease specify a correct Pattern index.\n";
    ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
    return(false); 
  }
  
  if (Update_label == UTL_VOID) 
  {
    error_message = "Empty Update_label. Please specify a valid Pattern label name\n";
    ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
    return(false);		     
  }

  if(Forced_voltage == UTL_VOID)
  {
    error_message = "Forced_voltage is not specified. It is a required entry.\n";
    ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
    return(false); 
  }
  
  if(Max_expected_current == UTL_VOID)
  {
    error_message = "Max_expected_current is not specified. It is a required entry.\n";
    ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
    return(false); 
  }
  
  if(Pattern_update_pin == UTL_VOID)
  {
    error_message = "Pattern_update_pin is not specified. It is a required entry.\n";
    ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
    return(false); 
  }
  
  if(Pattern_update_pin.GetNumPins() != 1){
    error_message = "Only one pin in Pattern_update_pin field is allowed.\n";
    ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
    return(false);
  }

  if(DC_IO_pin == UTL_VOID)
  {
    error_message = "DC_IO_pin is not specified. It is a required entry.\n";
    ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
    return(false); 
  }

  if(DC_IO_pin.GetNumPins() != 1){
    error_message = "Only one pin in DC_IO_pin field is allowed.\n";
    ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
    return(false);
  }
  
  for (int pin_counter = 0 ; pin_counter <  Test_pins.GetNumPins();  pin_counter++) {
    PinM pin = Test_pins[pin_counter];
    PinType PT(pin.GetPinType());    
    if(PT.GetBasicType() != PINTYPE_DIGITAL_PIN){
     error_message = "Test_pins should be of digital pin type.\n";
     ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
     return(false);  
    }    
  }
   

  PintypeTypeS1D Pin_Type = DC_IO_pin.GetBasicTypes();
  if(Pin_Type[0] != PINTYPE_DIGITAL_PIN) {
     error_message = "ERROR - DC_IO_pin should be an IO pin.\n";
     ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
     return(false);  
  
  }

  Pin_Type = Pattern_update_pin.GetBasicTypes();
  if(Pin_Type[0] != PINTYPE_DIGITAL_PIN) {
     error_message = "ERROR - Pattern_update_pin should be a digital pin type.\n";
     ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
     return(false);  
  
  }
  
  if ((High_limit == UTL_VOID) && (Low_limit == UTL_VOID)) {
       error_message = "Both limits are omitted. Atleast one must be specified.";
       ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
       return false;
  }
  
  if ((Levels_setup !=  UTL_VOID) && (!Levels_setup.Valid())) 
  {
    error_message = "Invalid Levels_setup object specified.\n";
    ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
    return(false);
  }

  return true;
}

BoolM TIXTRTest::Initialize()
{
  BoolM init_status(true);  
  return (init_status);
}

TIXTRTest::TIXTRTest()
{
  StringS text_field;
  
  AddInputParameter(Test_pins, "Test_pins");
  SetParameterAttribute("Test_pins", "tooltip", "Pin expression listing pins to be tested");
  text_field = "    Test_pins (Input argument, Single value Pin group/Pins type):\n";
  text_field += "\n";
  text_field += "This is a pin group expression, which specifies which pins are to be\n";
  text_field += "used by this Test Method.  Pin groups must be pre-defined in the Package\n";
  text_field += "Tool.\n";
  text_field += "For TIXTRTest, this is the list of pins to be tested functionally.\n";
  text_field += "All other pins, will have their error strobing masked.\n"; 
  text_field += "These are pin groups which must only have Tester Pin Card resources\n";
  text_field += "associated with them.\n";
  text_field += "WARNING:  Specifying only input pins in this group will most likely \n";
  text_field += "cause all fails from being detected.  It is recommended that you use all \n";
  text_field += "functional pins in this entry.\n";
  text_field += "Examples:\n";
  text_field += "    All_ins\n";
  text_field += "    All_ins - XtalI\n";
  text_field += "-------------------------------------------------------------";
  SetParameterAttribute("Test_pins", "description", text_field);

  AddInputParameter(Input_string, "Input_string");
  SetParameterAttribute("Input_string", "tooltip", "Input argument, String type");
  text_field = "    Input_string (Input argument, String type):\n";
  text_field += "This input field is required.\n";
  text_field += "This argument contains the input string you want to update the pattern with. \n";
  text_field += "This string must contain the input Low (L) and High (H) alias characters used for \n";
  text_field += "the input pin as defined in the waveform and the load pattern.\n";
  text_field += "The length of each input string indicates how many vectors will get updated \n";
  text_field += "accordingly starting from the Update_Label. \n"; 
  text_field += "For example: You want to update 24 vectors in the Load pattern starting from \n";
  text_field += "             the label 'Update_Label' via the TDI pin.  \n";
  text_field += "For multi-site testing, use Site function to define the input string for each site.\n";
  text_field += "Otherwise, a single input string will be used for both sites.\n";
  text_field += "Example: Site('LLLHLLLLHHHHH','LLHLLLLLHHHHH')\n";
  text_field += "-------------------------------------------------------------";
  SetParameterAttribute("Input_string", "description", text_field);

  AddInputParameter(TW_variable, "TW_variable");
  SetParameterAttribute("TW_variable", "tooltip", "Input argument, String type");
  text_field = "    TW_variable (Input argument, String type):\n";
  text_field += "This input field is required and String format.\n";
  text_field += "This argument contains the Testware variable name.\n";
  text_field += "For example: 'IRO_NOLOAD'\n";
  text_field += "-------------------------------------------------------------";
  SetParameterAttribute("TW_variable", "description", text_field);

  AddInputParameter(Pattern_index, "Pattern_index");
  SetParameterAttribute("Pattern_index", "tooltip", "Input argument, Single value Integer type");
  text_field =  "    Pattern_index (Input argument, Single value Integer type):\n";
  text_field += "\n";
  text_field += "This is the index from the required Pattern Sequence Entry object, to be\n";
  text_field += "executed by the selected column.  The Entry object provides all of the\n";
  text_field +=	"necessary information to the Test Method, once the index is supplied.\n";
  text_field += "\n";
  text_field +=	"You should refer to the index with the syntax:\n";
  text_field +=	"\n";
  text_field +=	"    Pattern Sequence name.Thread.Thread index name\n";
  text_field +=	"\n";
  text_field +=	"Examples:\n";
  text_field +=	"\n";
  text_field +=	"    Pats.Thread.Setup_bus_low\n";
  text_field +=	"    3\n";
  text_field += "-------------------------------------------------------------";
  SetParameterAttribute("Pattern_index", "description", text_field);

  AddInputParameter(Update_label, "Update_label");
  SetParameterAttribute("Update_label", "tooltip", "Input argument, String type");
  text_field = "    Update_label (Input argument, String type):\n";
  text_field += "This input field is required.\n";
  text_field += "This argument contains the Pattern Label in the specified \n";
  text_field += "Transistor pattern where the test method will start to update \n";
  text_field += "the vectors with the input string.\n";
  text_field += "A number of vectors will get updated according to the length \n";
  text_field += "of the input string starting from this Label. \n";
  text_field += "The input format is 'LabelName'>. \n";
  text_field += "For example: 'Osc_Select'\n";
  text_field += "-------------------------------------------------------------";
  SetParameterAttribute("Update_label", "description", text_field);

  AddInputParameter(Pattern_update_pin, "Pattern_update_pin");
  SetParameterAttribute("Pattern_update_pin", "tooltip", "Input argument, Single Pin type");
  text_field =  "    Pattern_update_pin (Input argument, Single Pin type):\n";
  text_field += "This input field is required.\n";
  text_field += "This argument contains a single input pin name where the update will be done\n";
  text_field += ".For example: TDI\n";
  text_field += "-------------------------------------------------------------";
  SetParameterAttribute("Pattern_update_pin", "description", text_field);

  AddInputParameter(DC_IO_pin, "DC_IO_pin");
  SetParameterAttribute("DC_IO_pin", "tooltip", "Input argument, Single Pin type");
  text_field =  "    DC_IO_pin(Input argument, Single Pin type):\n";
  text_field += "This input field is required.\n";
  text_field += "This argument contains a single output pin name where the data will be read\n";
  text_field += ".For example: TDO\n";
  text_field += "-------------------------------------------------------------";
  SetParameterAttribute("DC_IO_pin", "description", text_field);

  Forced_voltage.SetUnits("V");
  AddInputParameter(Forced_voltage, "Forced_voltage");
  text_field = "Input argument, Single value Voltage type";
  SetParameterAttribute("Forced_voltage", "tooltip", text_field);
  text_field =  "   Forced_voltage (Input argument, Single value Voltage type):\n";
  text_field += "\n";
  text_field += "Voltage to be applied to the pin in the DC_IO_pin argument.  This entry is\n";
  text_field += "required.\n";
  text_field += "For Pin Card resources, the instrument used (PMU or PPMU) is determined\n";
  text_field += "by the value in this argument.  If this value exceeds the PPMU maximum\n";
  text_field += "force voltage value, the PMU is selected, otherwise the PPMU is programmed.\n";
  text_field += "\n";
  text_field += "The decision to setup the PPMU flag also depends on the Max_expected_current\n";
  text_field += "argument.\n";
  text_field += "\n";
  text_field += "Examples:\n";
  text_field += "\n";
  text_field += "    100mV\n";
  text_field += "-------------------------------------------------------------";
  SetParameterAttribute("Forced_current_1", "description", text_field);

  Max_expected_current.SetUnits("A");
  AddInputParameter(Max_expected_current, "Max_expected_current");
  text_field = "Input argument, Single value Current type";
  SetParameterAttribute("Max_expected_current", "tooltip", text_field);
  text_field =  "    Max_expected_current (Input argument, Single value Current type):\n";
  text_field += "\n";
  text_field += "This is the set of hardware current ranges, needed to cover a wide range\n";
  text_field += "of possible measurements.  If not specified, the range will remain\n";
  text_field += "as previously set, except for PPMU, where the highest current range is\n";
  text_field += "programmed.\n";
  text_field += "\n";
  text_field += "For Pin Card resources, the instrument used (PMU or PPMU) is determined\n";
  text_field += "by the value in this argument.  If this value exceeds the PPMU maximum\n";
  text_field += "measure current value, the PMU is selected, otherwise the PPMU is programmed.\n";
  text_field += "Forced_voltage is also used in this decision.\n";
  text_field += "\n";
  text_field +=	"Examples:\n";
  text_field +=	"    500uA\n";
  text_field +=	"-------------------------------------------------------------";
  SetParameterAttribute("Max_expected_current", "description", text_field);


  Measurement_delay.SetUnits("s");
  AddInputParameter(Measurement_delay, "Measurement_delay", "1ms");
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

  AddInputParameter(Averages, "Averages", "10");
  text_field = "Number of samples to be averaged";
  SetParameterAttribute("Averages", "tooltip", text_field);
  text_field = "When the measurement is made, the system normally performs it multiple\n";
  text_field +="times, and then averages the result into the final measurement value.\n";
  text_field +="By default, this averaging is based on 10 measurements.\n";
  text_field +=	"\n";
  text_field +=	"This argument gives the user control over the number of measurements to be\n";
  text_field +=	"averaged.\n";
  text_field +=	"\n";
  text_field +=	"Examples:\n";
  text_field +=	"\n";
  text_field += "    5\n";
  text_field +=	"-------------------------------------------------------------";
  SetParameterAttribute("Averages", "description", text_field);

  AddInputParameter(Levels_setup, "Levels_setup");
  SetParameterAttribute("Levels_setup", "tooltip", "Input argument, Single value Levels object type");
  text_field =  "    Levels_setup (Input argument, Single value Levels object type):\n";
  text_field += "\n";
  text_field += "This is a Levels object which can be used to setup different voltage\n";
  text_field += "conditions with which to execute the functional pattern.\n";
  text_field +=	"\n";
  text_field += "This is an optional entry.  The Levels object in the Entry object area is\n";
  text_field +=	"used for the initial setup, and if Levels_setup is not used, then the Entry\n";
  text_field +=	"levels remains in effect.\n";
  text_field +=	"\n";
  text_field +=	"Examples:\n";
  text_field +=	"\n";
  text_field +=	"    Low_Vcc\n";
  text_field +=	"    High_VDD\n";
  text_field += "-------------------------------------------------------------";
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

  Low_limit.SetUnits("A");
  AddInputParameter(Low_limit, "Low_limit");
  SetParameterAttribute("Low_limit", "tooltip", "Input argument, Float value Current type");
  text_field =  "    Low_Limit (Input argument, Float value Current type):\n";
  text_field += "\n";
  text_field += "This is the lower test limits in Amperes to be applied to the test results.\n";
  text_field += "Low_Limit must be lower than the High_limit, in relative terms.\n";
  text_field +=	"Examples:  100uA \n";
  text_field += "-------------------------------------------------------------";
  SetParameterAttribute("Low_limit", "description", text_field);

  High_limit.SetUnits("A");
  AddInputParameter(High_limit, "High_limit");
  SetParameterAttribute("High_limit", "tooltip", "Input argument, Float value Current type");
  text_field =  "    High_limit (Input argument, Float value Current type):\n";
  text_field += "\n";
  text_field += "This is the upper test limits in Amperes to be applied to the test results.\n";
  text_field += "High_Limit must be higher than the Low_limit, in relative terms.\n";
  text_field +=	"Examples:  500uA \n";
  text_field += "-------------------------------------------------------------";
  SetParameterAttribute("High_limit", "description", text_field);


  Measured_current.SetUnits("A");
  AddOutputParameter(Measured_current, "Measured_current");
  text_field = "Output argument, Multiple value Current type";
  SetParameterAttribute("Measured_current", "tooltip", text_field);
  text_field =  "    Measured_current (Output argument, Multiple value Current type):\n";
  text_field += "\n";
  text_field += "This is an output argument, where the value of the current measurement, for each\n";
  text_field += "column is returned.  \n";
  text_field += "\n";
  text_field += "Each site measurement is returned, reflecting the actual site value.\n";
  text_field += "\n";
  text_field += "Examples:\n";
  text_field += "\n";
  text_field += "    17.48mA\n";
  text_field += "-------------------------------------------------------------";
  SetParameterAttribute("Measured_current", "description", text_field);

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
  
  AddInputParameter(SimulatedTestResult, "SimulatedTestResult", "TM_RESULT:TM_PASS");
  SetParameterAttribute("SimulatedTestResult", "display-if", "..ShowAdditionalArgs");
  text_field = "Test result expression returned in simulation mode";
  SetParameterAttribute("SimulatedTestResult", "tooltip", text_field);
  text_field = "The SimulatedTestResult value will be returned as the block test ";
  text_field += "result in simulation mode. The default value for this parameter is TM_PASS.";
  SetParameterAttribute("SimulatedTestResult", "description", text_field);
  
  AddInputParameter(Execute_sites_serially, "Execute_sites_serially", "TRUE");
  SetParameterAttribute("Execute_sites_serially", "display-if", "..ShowAdditionalArgs");
  SetParameterAttribute("Execute_sites_serially", "tooltip", "Input argument, Single value Boolean type");
  text_field = "    Execute_sites_serially (Input argument, Single value Boolean type):\n";
  text_field += "\n";
  text_field +=	"This is a Boolean expression, which specifies whether or not the test\n";
  text_field +=	"block execution is to be performed serially or in multisite (the default).\n";
  text_field +=	"\n";
  text_field +=	"Examples:\n";
  text_field +=	"\n";
  text_field +=	"    TRUE\n";
  text_field +=	"    FALSE\n";
  SetParameterAttribute("Execute_sites_serially", "description", text_field);

}
