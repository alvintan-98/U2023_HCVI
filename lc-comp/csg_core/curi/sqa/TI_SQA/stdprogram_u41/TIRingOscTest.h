// *************************************************************************************
//  Module      : TIRingOscTest.h
//  Description : TIRingOscTest include file
//
// *************************************************************************************
#if !defined(_TIRINGOSCTEST_H_)
#define _TIRINGOSCTEST_H_

#include <Unison.h>
#include <TMFamily.h>

using namespace UTL;

class TIRingOscTest : public TMFamily
{
 public:
    TIRingOscTest();
    virtual ~TIRingOscTest() { }

    TM_RETURN DoAction(TM_ACTION action);

    virtual TM_RETURN Execute();

    virtual BoolM     ParamCheck();

    virtual BoolM     Initialize();

    BoolS     CheckReturnType(const FunctionCall &func, const VarTypeS expected_type, const VarConfigS expected_config, const StringS expected_name) const;

    TMResultM AccumulateResults(TMResultM &test_result, const TMResultM new_result);

    StringS FormatBreakpointMessage(const StringS TestName, const StringS EventName, const StringS MethodMessage, const StringS ExtraMessage, const TMResultM result_break);

 protected:
    // locally defined parameter variables
    	    
    PinML			     Test_pins;
    StringM			     Input_string;
    StringS                          Update_label;
    StringS                          Count_label;
    StringS                          TW_variable;
    PinML                            Input_pin;
    PinML                            Output_pin;
    IntS                             DownCntr_value;
    IntS                             RO_div_select;
    IntS                             Max_count_bits;    
    Levels			     Levels_setup;
    FunctionCall		     CallAfterSetup;
    IntS                             Pattern_index;
    FloatS			     Low_limit;
    FloatS			     High_limit;
    FloatM                           Freq_meas;
    StringM                          Hex_output_string;
    StringM                          Binary_output_string;
    FunctionCall		     CallAtEnd;
    BoolS			     ShowAdditionalArgs;
    TMResultM			     SimulatedTestResult;
    BoolS                            Execute_sites_serially;

 private:
    // characterization support
    static TIRingOscTest *ParamPtr;
    void   SetParamPtr() { ParamPtr = this; }
    static TMResultM Callback();

};

TM_RETURN TIRingOscTest::DoAction(TM_ACTION action)
{
  switch (action) {
      case TM_EXECUTE:  	{ return Execute(); 
  				}
      case TM_PARAMETER_CHANGE: { SetValue(ParamCheck()); 
  				  return TM_HAS_VALUE; 
  				}
      case TM_INITIALIZE:	{ SetValue(Initialize()); 
  				  return TM_HAS_VALUE; 
  				}
      default:  		{ SetValue(BoolM(false)); 
  				  return TM_HAS_VALUE; 
  				}
  }
}

// ****************************
// family class service methods
// ****************************

TMResultM TIRingOscTest::AccumulateResults(TMResultM &test_result, TMResultM new_result)
{
  // accumulates non-passing site results from new_result into passing sites in test_result
  SiteIter site_iter = ActiveSites.Begin();

  for(site_iter.Begin(); !site_iter.End(); site_iter++) {
      if (test_result[site_iter.GetValue()] == TM_PASS) {
  	  switch (new_result[site_iter.GetValue()]) {
  	      case TM_PASS:
  	      case TM_NOTEST: { test_result[site_iter.GetValue()] = TM_PASS; break; }
  	      case TM_FAIL:
  	      case TM_PARAM_FAIL:
  	      case TM_REPAIRABLE:
  	      case TM_TIMEOUT: { test_result[site_iter.GetValue()] = new_result[site_iter.GetValue()]; break; }
  	      default: { break; }
  	  }
      } else if (test_result[site_iter.GetValue()] == TM_NOTEST) {
  	  switch (new_result[site_iter.GetValue()]) {
  	      case TM_PASS:
  	      case TM_FAIL:
  	      case TM_PARAM_FAIL:
  	      case TM_NOTEST:
  	      case TM_REPAIRABLE: 
  	      case TM_TIMEOUT: { test_result[site_iter.GetValue()] = new_result[site_iter.GetValue()]; break; }
  	      default: { break; }
  	  }
      }
  }
  return test_result;
}

BoolS TIRingOscTest::CheckReturnType( const FunctionCall &func, const VarTypeS expected_type, const VarConfigS expected_config, const StringS expected_name) const
{
  if ((expected_type != UTL_VOID) && (func.GetReturnType() != expected_type))
      return false;
  if ((expected_config != UTL_VOID) && (func.GetReturnConfig() != expected_config))
      return false;
  if (expected_name.Length() && (func.GetReturnTypeName() != expected_name))
      return false;
  return true;
}

StringS TIRingOscTest::FormatBreakpointMessage(const StringS TestName, const StringS EventName, const StringS MethodMessage,
                                            const StringS ExtraMessage, const TMResultM result_break)
{
  StringS finalMessage = "  "+TestName+" "+MethodMessage+": After "+ExtraMessage;
  StringS eventString = " test ";
  IntS Zero = 0;
  
  if ( EventName.Find("OnFail") == Zero )
      eventString = " fail ";
  else if ( EventName.Find("AfterSetup") == Zero )
      eventString = " setup ";
  else if ( EventName.Find("AfterPreset") == Zero )
      eventString = " preset ";

  finalMessage = finalMessage+eventString;
  
  if ( result_break != UTL_VOID )
      finalMessage = finalMessage+result_break;
  // For next line and extra information for test methods themselves.
  finalMessage = finalMessage+"\n"+"   ";

  return finalMessage;
}


#endif // _TIRINGOSCTEST_H_
