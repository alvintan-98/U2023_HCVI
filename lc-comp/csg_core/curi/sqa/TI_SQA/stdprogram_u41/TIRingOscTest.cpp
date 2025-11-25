/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name: TIRingOscTest.cpp                 ***/
/***                    Description: TIRingOscTest source file       ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/
#include "TIRingOscTest.h"
#include "TITypes.hxx"
#include "TWPDL.h"
#include "TWPDLexterns.h"

char ErrStr[1024] = "";
#define DefRowInThread 0
#define BUFSIZE  256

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
cac*/
  return false; // cac changed to false
}

bool CaptureFails(int ThreadNum, StringS LabelName, PinML Pin, int MaxBit, IntM1D &OutputArray) {

  if (Pin.GetNumPins() != 1) 
    return false;

  UnsignedS numexecs = 1;
  int startcycle = 1; //SPR 127639

  PatternSetup pattern_setup = RunTime.GetActivePatternSetup();

  DigitalPackedFailsStruct MyData = DIGITAL.CaptureAllCycles(Pin, pattern_setup.GetPatternBurst(ThreadNum).GetName(), numexecs, DIGITAL_PACK_BY_PINS, startcycle, MaxBit);
  UnsignedM len = MyData.CycleCount;
  UnsignedM1D data = MyData.Data;
   
  SiteIter site_iter = ActiveSites.Begin();
  SITE Site;
  for (site_iter.Begin(); !site_iter.End(); site_iter++)
  {
    Site = site_iter.GetValue();
    if (RunTime.ConnectedToTester()) {
      if (len[Site] == 0) 
      {
        sprintf(ErrStr,"CaptureFails:: Length of returned data OR the returned data is empty.\n");
        ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, Site, UTL_VOID);
        return(false);
      }

      //Copy the data into an array       
      for (int pin = 0; pin < Pin.GetNumPins(); pin++) {
        int NumWordsPerPin = (MaxBit + 31) >> 5;
        for (int word = 0; word < NumWordsPerPin; word++) {
          for (int bit_cntr = 0; (bit_cntr < 32) && (((word << 5)+ bit_cntr) < MaxBit); bit_cntr++) {
            if ((data[Site][(pin * NumWordsPerPin) + word]) & (0x80000000 >> bit_cntr))                
		OutputArray[Site][bit_cntr+(word*32)] = 1;
     	    else  OutputArray[Site][bit_cntr+(word*32)] = 0;
	  
          } // end bit_cntr
        } // end word loop
      } // end pin loop
    }

    if (!RunTime.ConnectedToTester()) {   //Use for values in simulation 
      for (int tempbit = 0;tempbit < MaxBit; tempbit++) {
    	  if (Site == SITE_1) { // 01101110000001100101010100011110-11011010100001100010110100110011 
    	     if ((tempbit == 0) || (tempbit == 1) || (tempbit == 4) || (tempbit == 5) || (tempbit == 8)
    		|| (tempbit == 10) || (tempbit == 11) || (tempbit == 13) || (tempbit == 17) || (tempbit == 18)
    		|| (tempbit == 23) || (tempbit == 25) || (tempbit == 27) || (tempbit == 28) || (tempbit == 30)
    		|| (tempbit == 31) || (tempbit == 33) || (tempbit == 34) || (tempbit == 35) || (tempbit == 36)
    		|| (tempbit == 40) || (tempbit == 42) || (tempbit == 44) || (tempbit == 46) || (tempbit == 49)
    		|| (tempbit == 50) || (tempbit == 57) || (tempbit == 58) || (tempbit == 59) || (tempbit == 61)
    		|| (tempbit == 62) || (tempbit == 63) || (tempbit == 65))  
		  OutputArray[Site][tempbit] = 1;
    	     else OutputArray[Site][tempbit] = 0;	
    	  }
    	  else { // 00100100110001001010001011010010-01010110010000100110001111011111
    	     if ((tempbit == 2) || (tempbit == 5) || (tempbit == 8) || (tempbit == 9) || (tempbit == 13)
    		|| (tempbit == 16) || (tempbit == 18) || (tempbit == 22) || (tempbit == 24) || (tempbit == 25)
    		|| (tempbit == 27) || (tempbit == 30) || (tempbit == 33) || (tempbit == 35) || (tempbit == 37)
    		|| (tempbit == 38) || (tempbit == 41) || (tempbit == 46) || (tempbit == 49) || (tempbit == 50)
    		|| (tempbit == 54) || (tempbit == 55) || (tempbit == 56) || (tempbit == 57) || (tempbit == 59)
    		|| (tempbit == 60) || (tempbit == 61) || (tempbit == 62) || (tempbit == 63))
    		 OutputArray[Site][tempbit] = 1;
    	    else OutputArray[Site][tempbit] = 0;
    	  } 
      }
    } // end if (!EVt_CONNECTED_TO_TESTER)

  } // end Site loop

  return true;

} 

static void PrintToHexStr(StringS& str, int numbits, int *Word) {

  IntS tmpword = 0;
  int ii;
  int jj;
  StringS buff;
  
  if (numbits > 0) {
    str = "";
    for (ii=0; ii < numbits; tmpword=0) {
      for (jj=0; jj < 32; jj++, ii++) { 
        if (ii < numbits) 
            tmpword |= (Word[ii] & 0x00000001) << (31-jj);
      }
      IO.Print( buff, "%x-", tmpword);
      str += buff;
    }
    //Remove the trailing '-' and add a '\n'
    int pos = str.RFind("-");
    if(pos >= 0) str.Erase(pos, (str.Length() - pos));
  }
}

bool TWPDLRingOscData( const char* name, float value, const char* units, SITE site ) 
{
  Sites present_sites = ActiveSites;
  RunTime.SetActiveSites(site); 

  TWPDLDataLogRealVariable(name, units, value, TWMinimumData);

  RunTime.SetActiveSites(present_sites);
  return true;   

} 

//################################################################# Execute
//#                                                                       #
//#  This is the actual main TestMethod function, where execution starts  #
//#                                                                       #
//#########################################################################
TMFAMILY_CLASS(TIRingOscTest)

TM_RETURN TIRingOscTest::Execute()
{
  TMResultM local_result = TM_NOTEST;
  TMResultM test_result  = TM_NOTEST;
  if (RunTime.ResetPressed()) {
      SetResult(test_result);
      return TM_HAS_RESULT;
  }
  
  char OutStr[BUFSIZE] = "";
  BasicVar SpecVal;

  SpecVal = ReadGlobSpec("TIScreenPrint");
  bool TIScreenPrint = SpecVal != UTL_VOID ? SpecVal.GetBoolS() : (BoolS)false;  

  if (TIScreenPrint) printf("\n"); 
    
  Sites present_sites = ActiveSites;
  SiteIter site_iter = ActiveSites.Begin();
  SITE active_site;

  int* Word = new int[Max_count_bits];
  IntM1D OutputArray(Max_count_bits);
  
  test_result = TM_PASS;  // Initialize variable
  bool UpdateRslt = UpdateVectors(Input_string, Pattern_index, DefRowInThread, Input_pin, Update_label );
  if (!UpdateRslt) {
      printf("\n\nUNSUCCESSFUL in Updating Load Pattern.\n");
      test_result = TM_FAIL; 
      SetResult(test_result);
      return(TM_HAS_RESULT);
  }
  PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
  DIGITAL.ExecutePattern(pattern_setup.GetPatternBurst(Pattern_index).GetName());
  bool CaptureRslt = CaptureFails(Pattern_index, Count_label, Output_pin, Max_count_bits, OutputArray);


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
    double OutputIntVal = 0;
    Freq_meas[active_site] = 0.0;
    Hex_output_string[active_site] = "0x";
    Binary_output_string[active_site] = "";
    char temp_reg_str[2] = "";
    StringS HexStr("");
    int dbit = 0;
        
    for (int bit_cntr = 0; bit_cntr < Max_count_bits; bit_cntr++) {
       strcpy(temp_reg_str, "");
       dbit = (int)OutputArray[active_site][bit_cntr];
       OutputIntVal = (double)(OutputIntVal * 2 + dbit);
       if (( dbit == 0 ) || ( dbit == 1 )) {
    	  Word[bit_cntr] = dbit;
    	  sprintf(temp_reg_str, "%d", dbit);
       }
       else {
    	  printf("dbit is too big...<%d\t%x>\n",dbit,dbit);
    	  dbit = 0;
    	  Word[bit_cntr] = dbit;
    	  sprintf(temp_reg_str, "%d", dbit);
       }
       Binary_output_string[active_site] += temp_reg_str;
    }
    PrintToHexStr(HexStr, Max_count_bits, Word);
    Hex_output_string[active_site] = HexStr;
   
    Freq_meas[active_site] = OutputIntVal / DownCntr_value * 10 * RO_div_select;
    if (TIScreenPrint)
        printf("Site %d - Input String: %s\tMeasured Frequency = %f MHz\n", active_site, (const char*)Input_string[active_site], (float)Freq_meas[active_site]);       
	
    // Send data to testware
    TWPDLRingOscData( TW_variable, Freq_meas[active_site], "MHz", active_site );
    if (((High_limit != UTL_VOID) 
       && (Freq_meas[active_site] > High_limit)) 
       || ((Low_limit != UTL_VOID) 
       && (Freq_meas[active_site] < Low_limit))) {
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

  delete [] Word;

  if (!RunTime.ConnectedToTester())
      test_result = SimulatedTestResult;
  
  SetResult(test_result);
  return TM_HAS_RESULT;

}

//############################################################## ParamCheck
//#                                                                       #
//#  Parameter check function, to check integrity of user inputs.         #
//#                                                                       #
//#########################################################################

BoolM TIRingOscTest::ParamCheck()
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

  if(Pattern_index == UTL_VOID)
  {
    error_message = "Pattern_index is not specified. It is a required entry.\n";
    ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
    return(false); 
  }

  if(Max_count_bits == UTL_VOID)
  {
    error_message = "Max_count_bits is not specified. It is a required entry.\n";
    ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
    return(false); 
  }
  
  if(Input_string == UTL_VOID)
  {
    error_message = "Input_string is not specified. It is a required entry.\n";
    ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
    return(false); 
  }
  
  if(Update_label == UTL_VOID)
  {
    error_message = "Update_label is not specified. It is a required entry.\n";
    ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
    return(false); 
  }
  
  if(Count_label == UTL_VOID)
  {
    error_message = "Count_label is not specified. It is a required entry.\n";
    ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
    return(false); 
  }
  
  if(TW_variable == UTL_VOID)
  {
    error_message = "TW_variable is not specified. It is a required entry.\n";
    ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
    return(false); 
  }
  
  if(Input_pin == UTL_VOID)
  {
    error_message = "Input_pin is not specified. It is a required entry.\n";
    ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
    return(false); 
  }
  
  if(Output_pin == UTL_VOID)
  {
    error_message = "Output_pin is not specified. It is a required entry.\n";
    ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
    return(false); 
  }
  
  if(DownCntr_value == UTL_VOID)
  {
    error_message = "DownCntr_value is not specified. It is a required entry.\n";
    ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
    return(false); 
  }
  
  if(RO_div_select == UTL_VOID)
  {
    error_message = "RO_div_select is not specified. It is a required entry.\n";
    ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
    return(false); 
  }
  
  return true;

}

BoolM TIRingOscTest::Initialize()
{
  BoolM init_status(true);  
  return (init_status);
}

TIRingOscTest *TIRingOscTest::ParamPtr;

TMResultM TIRingOscTest::Callback()
{
// callback coding
  TMResultM local_result = TM_NOTEST;
  return local_result;
}

TIRingOscTest::TIRingOscTest()
{
  StringS text_field;
  
  AddInputParameter(Test_pins, "Test_pins");
  SetParameterAttribute("Test_pins", "tooltip", "Pin expression listing pins to be tested");
  text_field = "    Test_pins (Input argument, Single value Pin group/Pins type):\n";
  text_field += "\n";
  text_field += "This is a pin group expression, which specifies which pins are to be\n";
  text_field += "used by this Test Method.  Pin groups must be pre-defined in the Package\n";
  text_field += "Tool.\n";
  text_field += "For TIRingOscTest, this is the list of pins to be tested functionally.\n";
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

  AddInputParameter(Update_label, "Update_label");
  SetParameterAttribute("Update_label", "tooltip", "Input argument, String type");
  text_field = "    Update_label (Input argument, String type):\n";
  text_field += "This input field is required.\n";
  text_field += "This argument contains the Pattern Label in the specified \n";
  text_field += "RingOsc pattern where the test method will start to update \n";
  text_field += "the vectors with the input string.\n";
  text_field += "A number of vectors will get updated according to the length \n";
  text_field += "of the input string starting from this Label. \n";
  text_field += "The input format is 'LabelName'>. \n";
  text_field += "For example: 'Osc_Select'\n";
  text_field += "-------------------------------------------------------------";
  SetParameterAttribute("Update_label", "description", text_field);

  AddInputParameter(Count_label, "Count_label");
  SetParameterAttribute("Count_label", "tooltip", "Input argument, String type");
  text_field = "    Count_label (Input argument, String type):\n";
  text_field += "This input field is required.\n";
  text_field += "This argument contains the Pattern Label in the specified \n";
  text_field += "RingOsc pattern where the test method will start to read \n";
  text_field += "data via the output pin.\n";
  text_field += "The number of cycles will be read is depend on the  \n";
  text_field += "Max_Count_Bits input. \n";
  text_field += "The input format is 'Pattern Label'. \n";
  text_field += "For example: 'Count'\n";
  text_field += "-------------------------------------------------------------";
  SetParameterAttribute("Count_label", "description", text_field);
  
  AddInputParameter(TW_variable, "TW_variable");
  SetParameterAttribute("TW_variable", "tooltip", "Input argument, String type");
  text_field = "    TW_variable (Input argument, String type):\n";
  text_field += "This input field is required and String format.\n";
  text_field += "This argument contains the Testware variable name.\n";
  text_field += "For example: 'IRO_NOLOAD'\n";
  text_field += "-------------------------------------------------------------";
  SetParameterAttribute("TW_variable", "description", text_field);

  AddInputParameter(Input_pin, "Input_pin");
  SetParameterAttribute("Input_pin", "tooltip", "Input argument, Single Pin type");
  text_field =  "    Input_pin (Input argument, Single Pin type):\n";
  text_field += "This input field is required.\n";
  text_field += "This argument contains a single input pin name where the update will be done\n";
  text_field += ".For example: TDI\n";
  text_field += "-------------------------------------------------------------";
  SetParameterAttribute("Input_pin", "description", text_field);

  AddInputParameter(Output_pin, "Output_pin");
  SetParameterAttribute("Output_pin", "tooltip", "Input argument, Single Pin type");
  text_field =  "    Output_pin (Input argument, Single Pin type):\n";
  text_field += "This input field is required.\n";
  text_field += "This argument contains a single output pin name where the data will be read\n";
  text_field += ".For example: TDO\n";
  text_field += "-------------------------------------------------------------";
  SetParameterAttribute("Output_pin", "description", text_field);

  AddInputParameter(DownCntr_value, "DownCntr_value", "8192");
  SetParameterAttribute("DownCntr_value", "tooltip", "Input argument, Integer type");
  text_field =  "    DownCntr_value (Input argument, Integer type):\n";
  text_field += "This input field is defaulted to 8192 and can be changed if needed.\n";
  text_field += "This argument contains an integer Ring Osc. Down Counter value.\n";
  text_field += ".For example: 2000\n";
  text_field += "-------------------------------------------------------------";
  SetParameterAttribute("DownCntr_value", "description", text_field);

  AddInputParameter(RO_div_select, "RO_div_select","8");
  SetParameterAttribute("RO_div_select", "tooltip", "Input argument, Integer type");
  text_field =  "    RO_div_select (Input argument, Integer type):\n";
  text_field += "This input field is defaulted to 8 and can be changed if needed.\n";
  text_field += "This argument contains an integer Ring Osc. Divisor Select.\n";
  text_field += ".For example: 6\n";
  text_field += "-------------------------------------------------------------";
  SetParameterAttribute("RO_div_select", "description", text_field);

  AddInputParameter(Max_count_bits, "Max_count_bits");
  SetParameterAttribute("Max_count_bits", "tooltip", "Input argument, Integer type");
  text_field =  "    Max_count_bits (Input argument, Integer type):\n";
  text_field += "This input field is required and Integer format.\n";
  text_field += "This argument contains the number of cycles where data will \n";
  text_field += "be read starting from the Count_Label. \n";
  text_field +=	"For example: 24\n";
  text_field += "-------------------------------------------------------------";
  SetParameterAttribute("Max_count_bits", "description", text_field);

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

  AddInputParameter(Low_limit, "Low_limit");
  SetParameterAttribute("Low_limit", "tooltip", "Input argument, Single value Integer type");
  text_field =  "    Low_limit (Input argument, Integer type):\n";
  text_field += "\n";
  text_field += "This is the lower test limits in MHz to be applied to the test results.\n";
  text_field += "Low_limit must be lower than the High_limit, in relative terms.\n";
  text_field +=	"Examples:  1200 \n";
  text_field += "is equaled to 1200 MHz\n";
  text_field += "-------------------------------------------------------------";
  SetParameterAttribute("Low_limit", "description", text_field);

  AddInputParameter(High_limit, "High_limit");
  SetParameterAttribute("High_limit", "tooltip", "Input argument, Single value Integer type");
  text_field =  "    High_limit (Input argument, Integer type):\n";
  text_field += "\n";
  text_field += "This is the upper test limits in MHz to be applied to the test results.\n";
  text_field += "High_limit must be higher than the Low_limit, in relative terms.\n";
  text_field +=	"Examples:  5000 \n";
  text_field += "is equaled to 5000 MHz\n";
  text_field += "-------------------------------------------------------------";
  SetParameterAttribute("High_limit", "description", text_field);

  AddOutputParameter(Freq_meas, "Freq_meas");
  SetParameterAttribute("Freq_meas", "tooltip", "Output argument, Float type");
  text_field =  "    Freq_Meas (Output argument, Float type):\n";
  text_field += "\n";
  text_field += "This is the output Frequency in MHz calculated from\n";
  text_field += "Count data / DownCntr_value * 10 * RO_div_select\n";
  text_field +=	"Examples:  3000 \n";
  text_field += "    is equaled to 3000 MHz\n";
  text_field += "-------------------------------------------------------------";
  SetParameterAttribute("Freq_meas", "description", text_field);
  
  AddOutputParameter(Hex_output_string, "Hex_output_string");
  SetParameterAttribute("Hex_output_string", "tooltip", "Output argument, String type");
  text_field =  "     Hex_output_string (Output argument, String type):\n";
  text_field += "This is the Count output data in Hex string format.\n";
  text_field += "-------------------------------------------------------------";
  SetParameterAttribute("Hex_output_string", "description", text_field);
  
  AddOutputParameter(Binary_output_string, "Binary_output_string");
  SetParameterAttribute("Binary_output_string", "tooltip", "Output argument, String type");
  text_field =  "     Binary_output_string (Output argument, String type):\n";
  text_field += "This is the Count output data in Binary string format.\n";
  text_field += "-------------------------------------------------------------";
  SetParameterAttribute("Binary_output_string", "description", text_field);
  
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
