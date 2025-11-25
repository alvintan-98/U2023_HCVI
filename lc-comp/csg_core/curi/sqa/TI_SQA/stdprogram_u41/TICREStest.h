// *************************************************************************************
//  Module      : TICREStest.h
//  Description : TICREStest include file
//
// *************************************************************************************

#ifndef TICRESTEST_H
#define TICRESTEST_H

#include <Unison.h>
#include <TMFamily.h>

using namespace UTL;

class TICREStest : public TMFamily
{
 public:
    TICREStest();
    virtual ~TICREStest() { }

    TM_RETURN DoAction(TM_ACTION action);

    virtual TM_RETURN Execute();

    virtual BoolM     ParamCheck();

    virtual BoolM     Initialize();

    BoolS     CheckReturnType(const FunctionCall &func, const VarTypeS expected_type, const VarConfigS expected_config, const StringS expected_name) const;

    TMResultM AccumulateResults(TMResultM &test_result, const TMResultM new_result);

    StringS FormatBreakpointMessage(const StringS TestName, const StringS EventName, const StringS MethodMessage, const StringS ExtraMessage, const TMResultM result_break);

    enum TWOption { OFF = 0,
		  ON = 1,
		  ON_with_PPID = 2
    }; // enum TWOption
    enum RelayOption { NonRelay = 0,
		     RelayA = 1,
		     RelayB = 2
    }; // enum RelayOption


 protected:
    // locally defined parameter variables
    	    
    PinML			     Test_pins;
    Levels			     Levels_setup;
    FunctionCall		     CallAfterSetup;
    FloatS			     Forced_current_1;
    FloatS			     Forced_current_2;
    BoolS			     Stat_Analysis_Output;
    FloatS			     Max_allowed_current;
    FloatS			     Max_expected_voltage;
    FloatS			     Measurement_delay;
    EnumS<TWOption>		     TWDatalog;
    EnumS<RelayOption>  	     RelayPinControl;
    FloatM			     Low_limit;
    FloatM			     High_limit;
    FunctionCall		     CallAtEnd;
    BoolS			     ShowAdditionalArgs;
    UnsignedS			     Measurement_averages;
    FloatM1D			     Per_pin_measurements;
    StringM			     Worst_pin_min;
    FloatM			     min_resistance;
    StringM			     Worst_pin_max;
    FloatM			     max_resistance;
    FloatM			     Mean_Resistance;
    FloatM			     Standard_Deviation;
    FloatM			     Three_Sigma_High;
    FloatM			     Three_Sigma_Low;
    StringS			     Filename;
    TMResultM			     SimulatedTestResult;
    FloatM1D			     SimulatedPerPinMeasurements;
    //BoolS			       CharacterizationEnable;
    //Margin			       CharacterizationObject;
    //BoolS			       run_time_characterization;

 private:
    // characterization support
    static TICREStest	 *ParamPtr;
    void   SetParamPtr() { ParamPtr = this; }
    static TMResultM Callback();
    
};

TM_RETURN TICREStest::DoAction(TM_ACTION action)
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

TMResultM TICREStest::AccumulateResults(TMResultM &test_result, TMResultM new_result)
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


BoolS TICREStest::CheckReturnType( const FunctionCall &func, const VarTypeS expected_type, const VarConfigS expected_config, const StringS expected_name) const
{
  if ((expected_type != UTL_VOID) && (func.GetReturnType() != expected_type))
      return false;
  if ((expected_config != UTL_VOID) && (func.GetReturnConfig() != expected_config))
      return false;
  if (expected_name.Length() && (func.GetReturnTypeName() != expected_name))
      return false;
  return true;
}

StringS TICREStest::FormatBreakpointMessage(const StringS TestName, const StringS EventName, const StringS MethodMessage,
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

#endif  // TICRESTEST_H



		
