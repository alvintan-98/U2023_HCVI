//=============================================================================
// AutoAlignZ.cpp  Ver1.0  2013/02/25  LTXC Japan
//
//   Custom UTL test method for auto z-up.
//
// [History]
//
//  - Version 1.0
//	Date:	2013/02/25
//	Author:	Hidenori Kakizaki (LTXC Japan)
//	Description:
//	  Initial version.
//
//=============================================================================

#include "AutoAlignZ.h"
#include <iomanip>

#define  Debug  0
#define  NoneProbingDebug  0
#define  ProberOfflineDebug	0

using namespace LTXC;
using namespace std;


#if NoneProbingDebug > 0
static double  aaa;	// for debug.
static int  N;		// for debug.
#endif

static const string  empty_string;
static const StringS gpib_direct("TEL Test:GPIB:Direct");
static const StringS gpib_write("TEL Test:GPIB:Write");

namespace TSB
{
  TMFAMILY_CLASS(TSB::AutoProberZAlign);

  //===========================================================================
  TM_RETURN  AutoProberZAlign::Execute()
  {
    //cout << "AutoProberZAlign::Execute(): invoked." << endl;
    TMResultM test_result  = TM_NOTEST;
    ofstream  log_fs;
    ostringstream  buff_s;

    // disable CURI serial polling.
    FaprocDisableTemporarily  faproc_disbale_spoll;

    try
    {
      if (RunTime.ResetPressed()) throw RESET_BUTTON_PRESSED;

      OpVar  AutoZ_Offset = OpVar::Find("AutoZ_Offset");
      if (AutoZ_Offset == UTL_VOID)
      {
	cout << "OpVar::Create()" << endl;
	AutoZ_Offset = OpVar::Create("AutoZ_Offset");
      }
      AutoZ_Offset.SetContent(StringS(""));
 
      OpVar  AutoZ_Dispersion = OpVar::Find("AutoZ_Dispersion");
      if (AutoZ_Dispersion == UTL_VOID)
      {
	cout << "OpVar::Create()" << endl;
	AutoZ_Dispersion = OpVar::Create("AutoZ_Dispersion");
      }
      AutoZ_Dispersion.SetContent(StringS(""));

      get_config();

      if (enable_log) log_fs.open("/tmp/AutoAlignZ_TemporaryFile.log");

      DCTEST.Setup(
	  TestPins, ForceValue.GetUnits() == "V" ? VI_FORCE_V : VI_FORCE_I,
	  ForceValue, ForceRange.Valid() ? ForceRange : ForceValue,
	  MeasureRange.GetUnits() == "V" ? VI_MEASURE_V : VI_MEASURE_I,
	  MeasureRange, HighClamp, LowClamp, HighLimit, LowLimit);
     
      RunTime.Breakpoint(
	  "AfterSetup",
	  (StringS)FormatBreakpointMessage(
	      RunTime.GetActiveTest().GetName(),
	      "AfterSetup", "AutoProberZAlign", "",
	      UTL_VOID));

      if (RunTime.ResetPressed()) throw RESET_BUTTON_PRESSED;

      if (PresetPinsHigh.GetNumPins() > 0)
      {
	DIGITAL.SetDriveState(PresetPinsHigh, DIGITAL_DRV_STATE_HIGH);
      }
    
      if (PresetPinsLow.GetNumPins() > 0) 
      {
	DIGITAL.SetDriveState(PresetPinsLow, DIGITAL_DRV_STATE_LOW);
      }
    
      if (PresetPinsOpen.GetNumPins() > 0) 
      {
	DIGITAL.SetDriveState(PresetPinsOpen, DIGITAL_DRV_STATE_OFF);
      }
    
      RunTime.Breakpoint(
	  "AfterPreset",
	  (StringS)FormatBreakpointMessage(
	      RunTime.GetActiveTest().GetName(),
	      "AfterPreset", "AutoProberZAlign", "",
	      UTL_VOID));
    
      if (RunTime.ResetPressed()) throw RESET_BUTTON_PRESSED;

      unit_range = MeasureRange;
      if (ForceValue < 0.0)
      {
	sim_val = LowClamp.Valid() ? LowClamp.GetScalarValue() : -2.0;
      }
      else
      {
	sim_val = HighClamp.Valid() ? HighClamp.GetScalarValue() : 6.0;
      }
      
      if (HighLimit.Valid())
      {
	HighLimit.SetUnits(MeasureRange.GetUnits());
	HighLimit.SetUnitRange(unit_range);
      }
      
      if (LowLimit.Valid()) 
      {
	LowLimit.SetUnits(MeasureRange.GetUnits());
	LowLimit.SetUnitRange(unit_range);
      }

#if NoneProbingDebug > 0
      aaa = 0.0;
      N = 0;
#endif

      TIME.Wait(10ms);

      int  test_count = 0;
      int  count = -20;
      int  ps;
      int  pa;
      int  width = 0;
      int  offset = -200;
      
      while (1)
      {
#if Debug > 0
	cout << "offset = " << offset << endl;	// debug.
#endif
	if (ExecuteContactTest(log_fs, false, true)) break;
	if (RunTime.ResetPressed()) throw RESET_BUTTON_PRESSED;

	if (offset >= 100) throw ZUP_LIMIT_ERROR;
#if ProberOfflineDebug == 0
	if (ProberCommandSrq("Z+20") != 0x5c) throw ZUP_LIMIT_ERROR;
#endif
	offset += 20;

#if NoneProbingDebug > 0
	aaa += 0.2;
	N++;
#endif
      }

#if ProberOfflineDebug == 0
      if (ProberCommandSrq("Z-20") != 0x5c) throw ZUP_LIMIT_ERROR;
      offset -= 20;
#endif

#if NoneProbingDebug > 0
      aaa = 0.0;
      N = 0;
#endif

      bool  search_some_pins = true;
      for (; ; count++)
      {
	cout << "offset = " << offset << endl;	// debug.
	bool  status;
	if (search_some_pins)
	{
	  status =  ExecuteContactTest(log_fs, false, true);
	}
	else
	{
	  status =  ExecuteContactTest(log_fs, true, true);
	}
	
	buff_s << "/// AutoZup-Count ";
	if (search_some_pins && !status) buff_s << "xx";
	else                             buff_s << width;
	buff_s << ", Count " << count << endl << endl;
	cout << buff_s.str();
	if (log_fs) log_fs << buff_s.str();
	buff_s.str(empty_string);
	
	if (status)
	{
	  if (search_some_pins)
	  {
	    ps = offset;
	    search_some_pins = false;
	  }
	  else
	  {
	    pa = offset;
	    break;
	  }
	}

	if (RunTime.ResetPressed()) throw RESET_BUTTON_PRESSED;

	if (!search_some_pins && (offset - ps) >= zup_limit)
	{
	  throw ZUP_LIMIT_ERROR;
	}
#if ProberOfflineDebug == 0
	if (ProberCommandSrq("Z+01") != 0x5c) throw ZUP_LIMIT_ERROR;
#endif
	offset++;
	if (!search_some_pins) width++;

#if NoneProbingDebug > 0
	aaa += 0.05;
	N++;
#endif

      }


      //cout << "set variables. ps = " << ps << ",  pa = " << pa << endl;
      AutoZ_Offset.SetContent(CONV.IntToString(IntS(pos_type ? ps : pa)));
      AutoZ_Dispersion.SetContent(CONV.IntToString(IntS(pa - ps)));

      if (pos_type)
      {
	char  zd_text[10];
	snprintf(zd_text, sizeof(zd_text), "Z-%02d", pa - ps);
	string  zd(zd_text);
#if ProberOfflineDebug == 0
	if (ProberCommandSrq(zd_text) != 0x5c) throw ZUP_LIMIT_ERROR;
#endif
      }
#if ProberOfflineDebug == 0
      if (ProberCommandSrq("z") != 0x74) throw ZUP_LIMIT_ERROR;
#endif

      SetParamPtr();
      CallbackFunction callback(Callback);
      test_result = TM_PASS;
    }
    catch (AutoZ_exception e)
    {
      if (e == ZUP_LIMIT_ERROR)
      {
	buff_s << endl << "Zup limit error." << endl;
	cout << buff_s.str();
	if (log_fs) log_fs << buff_s.str();
	buff_s.str(empty_string);
	ProberCommandSrq("e");
	test_result = TM_FAIL;
      }
    }
    catch (...)
    {
    }

    cout << flush;
    if (log_fs) log_fs.close();
    SetResult(test_result);
    return TM_HAS_RESULT;

  } // M_RETURN  AutoProberZAlign::Execute()


  //===========================================================================
  void  AutoProberZAlign::get_config()
  {
    enable_log = false;
    //cout << "look for AutoZ_EnableLog..." << endl;
    OpVar  opvar_enable_log = OpVar::Find("AutoZ_EnableLog");
    if (opvar_enable_log != UTL_VOID)
    {
      //cout << "OK, found." << endl;
      const Expression  &expr = opvar_enable_log.GetContent();
      enable_log = BoolS(expr.GetDisplayString()).GetScalarValue();
    }
    //cout << "AutoZ_EnableLog = " << enable_log << endl;

    zup_limit = 0;
    //cout << "look for AutoZ_Limit..." << endl;
    OpVar  opvar_zup_limit = OpVar::Find("AutoZ_Limit");
    if (opvar_zup_limit != UTL_VOID)
    {
      //cout << "OK, found." << endl;
      const Expression  &expr = opvar_zup_limit.GetContent();
      zup_limit = IntS(expr.GetDisplayString()).GetScalarValue();
    }
    //cout << "AutoZ_Limit = " << zup_limit << endl;

    pos_type = 0;
    //cout << "look for AutoZ_PositionType..." << endl;
    OpVar  opvar_pos_type = OpVar::Find("AutoZ_PositionType");
    if (opvar_pos_type != UTL_VOID)
    {
      //cout << "OK, found." << endl;
      const Expression  &expr = opvar_pos_type.GetContent();
      pos_type = IntS(expr.GetDisplayString()).GetScalarValue();
    }
    //cout << "AutoZ_PositionType = " << pos_type << endl;

  } // void  AutoProberZAlign::get_config()


  //===========================================================================
  bool  AutoProberZAlign::ExecuteContactTest(
      ofstream  &log_fs,
      bool  expect_all_pins_pass,
      bool  enable_output)
  {
    const int  precision = 4;

    DCTEST.Measure(TestPins, MethodOfTest, OptimizationMethod,
		   MakeBeforeBreakRelays, MeasurementDelay,
		   InterSampleDelay, MeasurementAverages,
		   PerPinMeasurements, sim_val);
    
    ostringstream  llimit_s, hlimit_s, meas_value_s, buff_s;
   
    if (LowLimit.Valid())
    {
      llimit_s << fixed << showpoint << setprecision(precision) << LowLimit;
    }
    if (HighLimit.Valid())
    {
      hlimit_s << fixed << showpoint << setprecision(precision) << HighLimit;
    }

    meas_value_s << fixed << showpoint << setprecision(precision);
    
    FloatS  meas_value;
    FloatM  fail_rate;
    int  num_pins = TestPins.GetNumPins();
    bool  test_status;
    bool  all_pin_passed = true;
    bool  some_pin_passed = false;
    
    if (enable_output)
    {
      buff_s <<
	"/// AutoContact Test Start." << endl <<
	"    P/F  Site        Minimum       Measured        Maximum   Pin_Name" <<
	endl <<
	"    ---  ----  -------------  -------------  -------------  ---------------------" << endl;
      cout << buff_s.str();
      if (log_fs) log_fs << buff_s.str();
      buff_s.str(empty_string);
    }
    
    for (SiteIter site_iter = ActiveSites.Begin();
	 !site_iter.End();
	 ++site_iter)
    {
      SITE  site = site_iter.GetValue();
      buff_s << fixed << showpoint << setprecision(5);
      int  num_fails = 0;
      for (int i = 0; i < num_pins; i++)
      {
	meas_value = PerPinMeasurements[site][i];

#if NoneProbingDebug > 0
	//if ((MATH.Rnd() + aaa) > 1.5) meas_value /= 2.0;
	if (N > 10) meas_value = meas_value /= 3.0;
	else if (N > 2 && i == 0) meas_value /= 3.0;
#endif

	test_status = true;
	if ((LowLimit.Valid()  && meas_value < LowLimit) ||
	    (HighLimit.Valid() && meas_value > HighLimit))
	{
	  test_status = false;
	  num_fails++;
	  all_pin_passed = false;
	}
	else
	{
	  some_pin_passed = true;
	}
	meas_value.SetUnits(MeasureRange.GetUnits());
	meas_value.SetUnitRange(unit_range);
	meas_value_s.str(empty_string);
	meas_value_s << meas_value;
	if (enable_output)
	{
	  buff_s <<
	    "    " << (test_status ? " P " : "*F*") << setw(6) << site <<
	    setw(15) << llimit_s.str() << setw(15) << meas_value_s.str() <<
	    setw(15) << hlimit_s.str() << "  " << TestPins[i].GetName() <<
	    endl;
	  cout << buff_s.str();
	  if (log_fs) log_fs << buff_s.str();
	  buff_s.str(empty_string);
	}
      }
      fail_rate[site] = 100.0 * num_fails / num_pins;
    }

#if 0
    if (enable_output)
    {
      for (SiteIter site_iter = ActiveSites.Begin();
	   !site_iter.End();
	   ++site_iter)
      {
	SITE  site = site_iter.GetValue();
	buff_s << "  Site " << setw(2) << site << ":  " << setw(4);
	if (fail_rate[site] == 0.0)
	{
	  buff_s << " Pass" << endl;
	}
	else
	{	
	  buff_s << "*Fail* " << fixed << showpoint << setprecision(1)
		 << fail_rate[site] << "%" << endl;
	}
	cout << buff_s.str();
	if (log_fs) log_fs << buff_s.str();
	buff_s.str(empty_string);
      }
    }
#endif

    if (enable_output)
    {
      buff_s << "/// AutoContact Test End." << endl << flush;
      cout << buff_s.str();
      if (log_fs) log_fs << buff_s.str();
      buff_s.str(empty_string);
    }

    RunTime.Breakpoint("AfterTest",
        (StringS)FormatBreakpointMessage(
	    RunTime.GetActiveTest().GetName(),
	    "AfterTest", "", "", UTL_VOID));

#if Debug > 0
    cout << "return " << expect_all_pins_pass << " ? " <<
      all_pin_passed << " : " << some_pin_passed << endl;
#endif
    return expect_all_pins_pass ? all_pin_passed : some_pin_passed;

  } // bool  AutoProberZAlign::ExecuteContactTest()


  //===========================================================================
  int  AutoProberZAlign::ProberCommandSrq(const StringS &command)
  {
#if Debug > 0
    cout << "GPIB write: " << command << endl;
#endif
    StringS  srq_s;
    StringS  zero("0");
    StringS  spoll("SERIAL_POLL");
    FAPROC.Set(gpib_direct, zero);
    FAPROC.Invoke(gpib_write, command);
    FAPROC.Invoke(gpib_direct, spoll);
    FAPROC.Get(gpib_direct, srq_s);
    cout << "srq = " << srq_s << endl;
    IntS  srq(srq_s);
    return srq.GetScalarValue();
  }


  //===========================================================================
  BoolM  AutoProberZAlign::ParamCheck()
  {
    StringS  error_message;
    BoolM  param_check_status = true;

    if (TestPins.GetNumPins() <= 0)
    {
      error_message =
	"TestPins is not specified or is empty. A valid PinGroup is required.";

      ERR.ReportError(ERR_INVALID_PIN, error_message, UTL_VOID, NO_SITES,
		      TestPins);
      param_check_status = false;
    }
    else
    {
      if (!VerifyBasicTypes(TestPins, DIGITAL_PINS) &&
	  !VerifyBasicTypes(TestPins, DSP_PINS) &&
	  !VerifyBasicTypes(TestPins, SERDES_PINS) &&
	  !VerifyBasicTypes(TestPins, VI_PINS))
      {
	error_message =
	  "TestPins pin type must be DIGITAL_PINS, DSP_PINS, SERDES_PINS or"
	  " VI_PINS. All pins must be of the same type.";
	ERR.ReportError(ERR_INVALID_PIN, error_message, UTL_VOID, NO_SITES,
			TestPins);
	param_check_status = false;
      }
    }

    // check force value and range
    if (!ForceValue.Valid())
    {
      error_message = "A valid ForceValue is required.";
      ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID,
		      NO_SITES, UTL_VOID);
      param_check_status = false;
    }
    else if (ForceValue.GetUnits() != "V" && ForceValue.GetUnits() != "A")
    {
      error_message = "ForceValue must be of type Volts or Amps.";
      ERR.ReportError(ERR_INVALID_PARAMETER, error_message, ForceValue,
		      NO_SITES, UTL_VOID);
      param_check_status = false;
    }
    else if (ForceRange.Valid() &&
	     (ForceRange.GetUnits() != ForceValue.GetUnits()))
    {
      error_message = "ForceRange units must match ForceValue units.";
      ERR.ReportError(ERR_INVALID_PARAMETER, error_message, ForceRange,
		      NO_SITES, UTL_VOID);
      param_check_status = false;
    }
    // check clamp setup
    if (HighClamp.Valid() && (HighClamp.GetUnits() == ForceValue.GetUnits()))
    {
      error_message =
	"HighClamp units must not be the same as ForceValue units.";
      ERR.ReportError(ERR_INVALID_PARAMETER, error_message, HighClamp,
		      NO_SITES, UTL_VOID);
      param_check_status = false;
    }
    if (LowClamp.Valid() && (LowClamp.GetUnits() == ForceValue.GetUnits()))
    {
      error_message =
	"LowClamp units must not be the same as ForceValue units.";
      ERR.ReportError(ERR_INVALID_PARAMETER, error_message, LowClamp,
		      NO_SITES, UTL_VOID);
      param_check_status = false;
    }
    // check measure setup
    if (!MeasureRange.Valid())
    {
      error_message = "A valid MeasureRange is required.";
      ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES,
		      UTL_VOID);
      param_check_status = false;
    }
    else
    {
      if (MeasureRange.GetUnits() != "V" && MeasureRange.GetUnits() != "A")
      {
	error_message = "MeasureRange must be of type Volts or Amps.";
	ERR.ReportError(ERR_INVALID_PARAMETER, error_message, MeasureRange,
			NO_SITES, UTL_VOID);
	param_check_status = false;
      }
      if (HighLimit.Valid() &&
	  (HighLimit.GetUnits() != MeasureRange.GetUnits()))
      {
	error_message = "HighLimit units must match MeasureRange units.";
	ERR.ReportError(ERR_INVALID_PARAMETER, error_message, HighLimit,
			NO_SITES, UTL_VOID);
	param_check_status = false;
      }
      if (LowLimit.Valid() && (LowLimit.GetUnits() != MeasureRange.GetUnits()))
      {
	error_message = "LowLimit units must match MeasureRange units.";
	ERR.ReportError(ERR_INVALID_PARAMETER, error_message, LowLimit,
			NO_SITES, UTL_VOID);
	param_check_status = false;
      }
    }

    DCTEST.Setup(TestPins,
		 ForceValue.GetUnits() == "V" ? VI_FORCE_V : VI_FORCE_I,
		 ForceValue, ForceRange, 
		 MeasureRange.GetUnits() == "V" ? VI_MEASURE_V : VI_MEASURE_I,
		 MeasureRange, HighClamp, LowClamp, HighLimit, LowLimit);

    if (PresetPinsHigh.GetNumPins() > 0)
    {
      if (!VerifyBasicTypes(PresetPinsHigh, DIGITAL_PINS))
      {
	error_message =
	  "PresetPinsHigh pin type must be DIGITAL_PINS or NULL_PINS.";

	ERR.ReportError(ERR_INVALID_PIN, error_message, UTL_VOID, NO_SITES,
			PresetPinsHigh);
	param_check_status = false;
      }
      DIGITAL.SetDriveState(PresetPinsHigh, DIGITAL_DRV_STATE_HIGH);
    }

    if (PresetPinsLow.GetNumPins() > 0)
    {
      if (!VerifyBasicTypes(PresetPinsLow, DIGITAL_PINS))
      {
	error_message =
	  "PresetPinsLow pin type must be DIGITAL_PINS or NULL_PINS.";

	ERR.ReportError(ERR_INVALID_PIN, error_message, UTL_VOID, NO_SITES,
			PresetPinsLow);
	param_check_status = false;
      }
      DIGITAL.SetDriveState(PresetPinsLow, DIGITAL_DRV_STATE_LOW);
    }

    if (PresetPinsOpen.GetNumPins() > 0)
    {
      if (!VerifyBasicTypes(PresetPinsOpen, DIGITAL_PINS))
      {
	error_message =
	  "PresetPinsOpen pin type must be DIGITAL_PINS or NULL_PINS.";

	ERR.ReportError(ERR_INVALID_PIN, error_message, UTL_VOID, NO_SITES,
			PresetPinsOpen);
	param_check_status = false;
      }
      DIGITAL.SetDriveState(PresetPinsOpen, DIGITAL_DRV_STATE_OFF);
    }

    if (!MethodOfTest.Valid())
    {
      error_message =
	"MethodOfTest is not valid or is empty. A valid MEASURE_METHOD is"
	" required.";

      ERR.ReportError(ERR_INVALID_PARAMETER, error_message, MethodOfTest,
		      NO_SITES, UTL_VOID);
      param_check_status = false;
    }

    if (!MakeBeforeBreakRelays.Valid())
    {
      error_message =
	"MakeBeforeBreakRelays is not valid or is empty. A valid"
	" VI_CONNECT_SEQUENCE is required.";

      ERR.ReportError(ERR_INVALID_PARAMETER, error_message,
		      MakeBeforeBreakRelays, NO_SITES, UTL_VOID);
      param_check_status = false;
    }

    if (!OptimizationMethod.Valid())
    {
      error_message =
	"OptimizationMethod is not valid or is empty. A valid"
	" OPTIMIZATION_METHOD is required..";

      ERR.ReportError(ERR_INVALID_PARAMETER, error_message,
		      OptimizationMethod, NO_SITES, UTL_VOID);
      param_check_status = false;
    }

    return param_check_status;

  } // BoolM  AutoProberZAlign::ParamCheck()


  AutoProberZAlign  *AutoProberZAlign::ParamPtr;


  //===========================================================================
  TMResultM  AutoProberZAlign::Callback()
  {
    return TMResultM(TM_NOTEST);
  }


  //===========================================================================
  AutoProberZAlign::AutoProberZAlign()
  {
    StringS  param_name;
    StringS  param_group_name;
    const StringS  description("description");
    const StringS  tooltip("tooltip");
    const StringS  display_if("display-if");
    const StringS  parameter_group("parameter-group");

    param_group_name = "Display";

    //-------------------------------------------------------------------------
    AddInputParameter(ShowAdditionalArgs, param_name = "ShowAdditionalArgs",
		      "FALSE");
    SetParameterAttribute(
	param_name, tooltip,
	"Displays additional method arguments when set to TRUE");
    SetParameterAttribute(
	param_name, description,
	"ShowAdditionalArgs - Boolean expression that enables display of"
	" additional arguments if set to TRUE. The default value for this"
	" parameter is FALSE.");
    SetParameterAttribute(param_name, parameter_group, param_group_name);

    //-------------------------------------------------------------------------
    AddInputParameter(ShowPresetArgs, param_name = "ShowPresetArgs", "FALSE");
    SetParameterAttribute(
	param_name, tooltip,
	"Displays Preset method arguments when set to TRUE");
    SetParameterAttribute(
	param_name, description,
	"ShowPresetArgs - Boolean expression that enables display of Preset"
	" arguments if set to TRUE. The default value for this parameter is"
	" FALSE.");
    SetParameterAttribute(param_name, parameter_group, param_group_name);

    param_group_name = "Execution";

    //-------------------------------------------------------------------------
    AddInputParameter(DisableDatalog, param_name = "DisableDatalog", "FALSE");
    SetParameterAttribute(param_name, display_if, "..ShowAdditionalArgs");
    SetParameterAttribute(
	param_name, tooltip, "Disables datalog output when set to TRUE");
    SetParameterAttribute(
	param_name, description,
	"DisableDatalog - Boolean expression that suppresses datalog"
	" generation if set to TRUE. The default value for this parameter is"
	" FALSE.");
    SetParameterAttribute(param_name, parameter_group, param_group_name);

    /*
    //-------------------------------------------------------------------------
    AddInputParameter(ExecuteSitesSerially,
		      param_name = "ExecuteSitesSerially", "FALSE");
    SetParameterAttribute(param_name, display_if, "..ShowAdditionalArgs");
    SetParameterAttribute(
	param_name, tooltip, "Executes sites serially when set to TRUE");
    SetParameterAttribute(
	param_name, description,
	"ExecuteSiteSerially - Boolean expression that causes the test to"
	" execute the sites individually in a serial site loop if set to TRUE."
	" The default value for this parameter is FALSE.");
    SetParameterAttribute(param_name, parameter_group, param_group_name);

    param_group_name = "Setup";

    //-------------------------------------------------------------------------
    AddInputParameter(LevelsSetup, param_name = "LevelsSetup");
    SetParameterAttribute(
	param_name, tooltip,
	"Optional Levels object executed prior to performing the test");
    SetParameterAttribute(
	param_name, description,
	"LevelsObject - An optional Levels object to be executed prior to"
	" performing the test.<br>"
	"If ExecuteSitesSerially is enabled, the Levels object will be"
	" executed for each site prior to the test.");
    SetParameterAttribute(param_name, parameter_group, param_group_name);

    //-------------------------------------------------------------------------
    AddInputParameter(CallAfterSetup, param_name = "CallAfterSetup");
    SetParameterAttribute(
	param_name, tooltip,
	"Optional FunctionCall executed prior to performing the test");
    SetParameterAttribute(
	param_name, description,
	"CallAfterSetup - An optional FunctionCall object allowing execution"
	" of any valid Unison function. This routine will be executed after"
	" execution of the optional LevelsObject, but prior to performing any"
	" preset activities or performing the test.<br>"
	"If the CallAfterSetup routine has a return type of TMResultM or"
	" EnumM&lt TM_RESULT &gt, it's return value will be included in the"
	" block test result:"
	"<table border=1><tr>"
	"<td><b>Return Value</b></td>"
	"<td><b>Previous Block Test Result</b></td>"
	"<td><b>Resultant Block Test Result</b></td></tr>"
	"<tr><td>TM_PASS</td><td>TM_NOTEST</td><td>TM_PASS</td></tr>"
	"<tr><td>TM_PASS</td><td>Not TM_NOTEST</td><td>no change</td></tr>"
	"<tr><td>Not TM_PASS</td><td>TM_NOTEST or TM_PASS</td>"
	"<td>FunctionCall result</td></tr>"
	"<tr><td>Not TM_PASS</td><td>Not (TM_NOTEST or TM_PASS)</td>"
	"<td>no change</td></tr></table>"
	"If the block test return type is other than TMResultM or EnumM&lt"
	" TM_RESULT &gt, it will be ignored.<br>"
	"If ExecuteSitesSerially is enabled, the FunctionCall will be executed"
	" for each site prior to the test.");
    SetParameterAttribute(param_name, parameter_group, param_group_name);

    param_group_name = "Preset Patterns";

    //-------------------------------------------------------------------------
    AddInputParameter(PresetPatterns, param_name = "PresetPatterns");
    SetParameterAttribute(param_name, display_if, "..ShowPresetArgs");
    SetParameterAttribute(
	param_name, tooltip, "Test Pattern or PatternBurst to be executed");
    SetParameterAttribute(
	param_name, description,
	"PresetPatterns - String expression specifying the Test Pattern or"
	" PatternBurst to be executed during device preset or during"
	" synchronous testing. The Pattern must exist in the PatternSetup or"
	" PatternSequence object specified in the test object Entry Objects"
	" field.");
    SetParameterAttribute(param_name, parameter_group, param_group_name);

    //-------------------------------------------------------------------------
    AddInputParameter(PresetTestPins, param_name = "PresetTestPins");
    SetParameterAttribute(
	param_name, display_if,
	"..ShowPresetArgs AND if(strcmp(..PresetPatterns,'')=0,FALSE,TRUE)");
    SetParameterAttribute(
	param_name, tooltip,
	"Pin expression listing pins to be tested during preset pattern"
	" execution");
    SetParameterAttribute(
	param_name, description,
	"PresetTestPins - A required pin expression that contains the list of"
	" pins to be tested during preset pattern execution. "
	"This parameter is required if PresetPatterns is specified."
	"The only allowed pin type is DIGITAL_PINS.");
    SetParameterAttribute(param_name, parameter_group, param_group_name);

    //-------------------------------------------------------------------------
    AddInputParameter(
	OverridePatternFails, param_name = "OverridePatternFails", "FALSE");
    SetParameterAttribute(
	param_name, display_if,
	"..ShowPresetArgs AND if(strcmp(..PresetPatterns,'')=0,FALSE,TRUE)");
    SetParameterAttribute(
	param_name, tooltip,
	"Ignores patterns failures when set to TRUE");
    SetParameterAttribute(
	param_name, description,
	"OverridePatternFails - Boolean expression that causes the pattern to"
	" be executed ignoring failures if set to TRUE. The default value for"
	" this parameter is FALSE.");
    SetParameterAttribute(param_name, parameter_group, param_group_name);

    //-------------------------------------------------------------------------
    AddInputParameter(
	DisablePatternDatalog, param_name = "DisablePatternDatalog", "FALSE");
    SetParameterAttribute(
	param_name, display_if,
	"..ShowPresetArgs AND if(strcmp(..PresetPatterns,'')=0,FALSE,TRUE)");
    SetParameterAttribute(
	param_name, tooltip, "Disables datalog output when set to TRUE");
    SetParameterAttribute(
	param_name, description,
	"DisablePatternDatalog - Boolean expression that suppresses datalog"
	" generation if set to TRUE. The default value for this parameter is"
	" FALSE.");
    SetParameterAttribute(param_name, parameter_group, param_group_name);

    //-------------------------------------------------------------------------
    AddInputParameter(
	PresetPatternMinorID, param_name = "PresetPatternMinorID");
    SetParameterAttribute(
	param_name, display_if,
	"..ShowPresetArgs AND if(strcmp(..PresetPatterns,'')=0,FALSE,TRUE)");
    SetParameterAttribute(
	param_name, tooltip,
	"Minor ID used in preset pattern datalog test ID calculation.");
    SetParameterAttribute(
	param_name, description,
	"PresetPatternMinorID - integer expression added to the test object"
	" major ID to calculate the datalog test ID during preset pattern"
	" execution. The value specified has additional functionality as shown"
	" in the following table:"
	"<table border=1>"
	"<tr><td><b>MinorID</b></td><td><b>Effect</b></td></tr>"
	"<tr><td>(empty)</td><td>System algorithm used to set the minor ID for"
	" all pins datalogged</td></tr>"
	"<tr><td>integer</td><td>Value used as the minor ID for all pins"
	" datalogged</td></tr>"
	"<tr><td>-integer</td><td>Ones compliment of the value is used as the"
	" minor ID.</td></tr></table>");
    SetParameterAttribute(param_name, "needs-minor-id-init", "");
    SetParameterAttribute(param_name, parameter_group, param_group_name);
    */

    param_group_name = "Preset Pins";

    //-------------------------------------------------------------------------
    AddInputParameter(PresetPinsHigh, param_name = "PresetPinsHigh");
    SetParameterAttribute(param_name, display_if, "..ShowPresetArgs");
    SetParameterAttribute(
	param_name, tooltip, "Pins to force high during device preset");
    SetParameterAttribute(
	param_name, description,
	"PresetPinsHigh - An optional list of pins to force high during device"
	" preset. This preset occurs after preset pattern execution but before"
	" PresetPinsLow. The only allowed pin type is DIGITAL_PINS.");
    SetParameterAttribute(param_name, parameter_group, param_group_name);

    //-------------------------------------------------------------------------
    AddInputParameter(PresetPinsLow, param_name = "PresetPinsLow");
    SetParameterAttribute(param_name, display_if, "..ShowPresetArgs");
    SetParameterAttribute(
	param_name, tooltip, "Pins to force low during device preset");
    SetParameterAttribute(
	param_name, description,
	"PresetPinsLow - An optional list of pins to force low during device"
	" preset. This preset occurs after preset pattern execution and"
	" PresetPinsHigh.The only allowed pin type is DIGITAL_PINS.");
    SetParameterAttribute(param_name, parameter_group, param_group_name);

    //-------------------------------------------------------------------------
    AddInputParameter(PresetPinsOpen, param_name = "PresetPinsOpen");
    SetParameterAttribute(param_name, display_if, "..ShowPresetArgs");
    SetParameterAttribute(
	param_name, tooltip, "Pins to force open during device preset");
    SetParameterAttribute(
	param_name, description,
	"PresetPinsOpen - An optional list of pins to force open during device"
	" preset. This preset occurs after preset pattern execution and"
	" PresetPinsHigh.The only allowed pin type is DIGITAL_PINS.");
    SetParameterAttribute(param_name, parameter_group, param_group_name);

    param_group_name = "Preset";

    /*
    //-------------------------------------------------------------------------
    AddInputParameter(CallAfterPreset, param_name = "CallAfterPreset");
    SetParameterAttribute(param_name, display_if, "..ShowPresetArgs");
    SetParameterAttribute(
	param_name, tooltip,
	"Optional FunctionCall executed after the preset has been performed,"
	" but prior to performing the test");
    SetParameterAttribute(
	param_name, description,
	"CallAfterPreset - An optional FunctionCall object allowing execution"
	" of any valid Unison function. This routine will be executed after"
	" preset activities have been completed, but prior to performing the"
	" test.<br>"
	"If the CallAfterPreset routine has a return type of TMResultM or"
	" EnumM&lt TM_RESULT &gt, it's return value will be included in the"
	" block test result:"
	"<table border=1>"
	"<tr>"
	"<td><b>Return Value</b></td>"
	"<td><b>Previous Block Test Result</b></td>"
	"<td><b>Resultant Block Test Result</b></td>"
	"</tr>"
	"<tr>"
	"<td>TM_PASS</td><td>TM_NOTEST</td><td>TM_PASS</td>"
	"</tr>"
	"<tr>"
	"<td>TM_PASS</td><td>Not TM_NOTEST</td><td>no change</td>"
	"</tr>"
	"<tr>"
	"<td>Not TM_PASS</td><td>TM_NOTEST or TM_PASS</td>"
	"<td>FunctionCall result</td>"
	"</tr>"
	"<tr>"
	"<td>Not TM_PASS</td><td>Not (TM_NOTEST or TM_PASS)</td>"
	"<td>no change</td>"
	"</tr>"
	"</table>"
	"If the block test return type is other than TMResultM or EnumM&lt"
	" TM_RESULT &gt, it will be ignored.<br>"
	"If ExecuteSitesSerially is enabled, the FunctionCall will be"
	" executed for each site prior to the test.");
    SetParameterAttribute(param_name, parameter_group, param_group_name);
    */

    param_group_name = "Limits";

    /*
    //-------------------------------------------------------------------------
    AddInputParameter(TestLimitSource, param_name = "TestLimitSource",
		      "DC_LIMITS_TYPE_ENUM:USE_LEVELS_SETUP");
    SetParameterAttribute(
	param_name, tooltip,
	"Enumerated type that selects the test setup and limits used for"
	" this block.");
    SetParameterAttribute(
	param_name, description,
	"TestLimitSource - Selects one of two test setups and one of three"
	" test limits for this block.<br>"
	"Available TestLimitSources are:"
	"<table border=1>"
	"<tr>"
	"<td><b>Value</b></td><td><b>TestLimitSource</b></td>"
	"</tr>"
	"<tr>"
	"<td>USE_LEVELS_SETUP</td>"
	"<td>The test setup and limits are defined in the Levels Object"
	" AutoProberZAlign column. </td>"
	"</tr>"
	"<tr>"
	"<td>USE_LOCAL_LIMITS</td><td>The test setup and limits are defined"
	" locally to the block. </td>"
	"</tr>"
	"<tr>"
	"<td>USE_LIMIT_STRUCT</td>"
	"<td>The test setup is defined in the Levels Object AutoProberZAlign"
	" column and the test limits are defined in the associated"
	" LimitStructure. </td>"
	"</tr>"
	"</table>"
	"The default value is USE_LEVELS_SETUP.");
    SetParameterAttribute(param_name, parameter_group, param_group_name);

    //-------------------------------------------------------------------------
    AddInputParameter(LimitStructure, param_name = "LimitStructure");
    SetParameterAttribute(param_name, "restrict-type", "LimitStruct");
    SetParameterAttribute(
	param_name, display_if,
	"..TestLimitSource=DC_LIMITS_TYPE_ENUM:USE_LIMIT_STRUCT");
    SetParameterAttribute(
	param_name, tooltip,
	"LimitStructure - An optional limit structure that defines the test"
	" limits");
    SetParameterAttribute(
	param_name, description,
	"LimitStructure - The limit structure defines the test number,"
	" limits, datalog text and fail bin for the pass/fail result of the"
	" specified test. ");
    SetParameterAttribute(param_name, parameter_group, param_group_name);
    */

    //-------------------------------------------------------------------------
    AddInputParameter(MinorID, param_name = "MinorID");
    /*
    SetParameterAttribute(
    param_name, display_if,
    "..TestLimitSource!=DC_LIMITS_TYPE_ENUM:USE_LIMIT_STRUCT");
    */
    SetParameterAttribute(
	param_name, tooltip,
	"Minor ID used in datalog test ID calculation.");
    SetParameterAttribute(
	param_name, description,
	"MinorID - integer expression added to the test object major ID to"
	" calculate the datalog test ID. The value specified has additional"
	" functionality as shown in the following table:"
	"<table border=1>"
	"<tr>"
	"<td><b>MinorID</b></td><td><b>Effect</b></td>"
	"</tr>"
	"<tr>"
	"<td>(empty)</td>"
	"<td>System algorithm used to set the minor ID for all pins"
	" datalogged</td>"
	"</tr>"
	"<tr>"
	"<td>integer</td>"
	"<td>Value used as the minor ID for all pins datalogged</td>"
	"</tr>"
	"<tr>"
	"<td>-integer</td>"
	"<td>Ones compliment of the value is used as the starting minor ID,"
	" with each pin's datalogged minor ID incremented by one from the"
	" previous pin</td>"
	"</tr>"
	"</table>");
    SetParameterAttribute(param_name, "needs-minor-id-init", "");
    SetParameterAttribute(param_name, parameter_group, param_group_name);

    //-------------------------------------------------------------------------
    AddInputParameter(LowLimit, param_name = "LowLimit");
    /*
    SetParameterAttribute(
    param_name, display_if,
    "..TestLimitSource=DC_LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS");
    */
    SetParameterAttribute(
	param_name, tooltip,
	"Low test limit (Units must match MeasureRange)");
    SetParameterAttribute(
	param_name, description,
	"LowLimit - An optional floating point expression of type Volts or"
	" Amps that specifies the low limit for the locally defined test"
	" setup. If specified, the units for LowLimit must be the same as"
	" those of MeasureRange.");
    SetParameterAttribute(param_name, parameter_group, param_group_name);

    //-------------------------------------------------------------------------
    AddInputParameter(HighLimit, param_name = "HighLimit");
    /*
    SetParameterAttribute(
    param_name, display_if,
    "..TestLimitSource=DC_LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS");
    */
    SetParameterAttribute(
	param_name, tooltip,
	"High test limit (Units must match MeasureRange)");
    SetParameterAttribute(
	param_name, description,
	"HighLimit - An optional floating point expression of type Volts or"
	" Amps that specifies the high limit for the locally defined test"
	" setup. If specified, the units for HighLimit must be the same as"
	" those of MeasureRange.");
    SetParameterAttribute(param_name, parameter_group, param_group_name);

    param_group_name = "Measure Setup";

    //-------------------------------------------------------------------------
    MeasurementDelay.SetUnits("S");
    AddInputParameter(MeasurementDelay, param_name = "MeasurementDelay");
    SetParameterAttribute(
	param_name, tooltip,
	"Delay applied after setup but before measurement (seconds)");
    SetParameterAttribute(
	param_name, description,
	"MeasurementDelay - An optional floating point expression of type"
	" seconds that specifies the user delay forced after completion of"
	" the test setup, but before the measurement is performed. "
	"If omitted, the minimum instrument delay will be asserted.");
    SetParameterAttribute(param_name, parameter_group, param_group_name);

    //-------------------------------------------------------------------------
    AddInputParameter(MethodOfTest, param_name = "MethodOfTest",
		      "MEASURE_METHOD:MEASURE_SERIAL");
    SetParameterAttribute(
	param_name, tooltip, "Selects parallel or serial test sequencing");
    SetParameterAttribute(
	param_name, description,
	"MethodOfTest - MEASURE_METHOD_ENUM expression selects test"
	" sequencing methodology.<br>"
	"Available methods are:"
	"<table border=1>"
	"<tr>"
	"<td><b>Value</b></td><td><b>Method</b></td>"
	"</tr>"
	"<tr>"
	"<td>MEASURE_PARALLEL</td>"
	"<td>Performs tests in parallel if supported by the instrument</td>"
	"</tr>"
	"<tr>"
	"<td>MEASURE_SERIAL</td>"
	"<td>Performs tests serially</td>"
	"</tr>"
	"</table>"
	"The default value for this parameter is MEASURE_PARALLEL.");
    SetParameterAttribute(param_name, parameter_group, param_group_name);

    MakeBeforeBreakRelays = VI_MAKE_BEFORE_BREAK;
    /*
    //-------------------------------------------------------------------------
    AddInputParameter(
	MakeBeforeBreakRelays, param_name = "MakeBeforeBreakRelays",
	"VI_CONNECT_SEQUENCE:VI_MAKE_BEFORE_BREAK");
    SetParameterAttribute(
	param_name, tooltip,
	"Selects instrument connection sequencing (if applicable)");
    SetParameterAttribute(
	param_name, description,
	"MakeBeforeBreakRelays - VI_CONNECT_SEQUENCE expression selects"
	" relay connection sequencing (as applicable). "
	"Available sequences are:"
	"<table border=1>"
	"<tr>"
	"<td><b>Value</b></td><td><b>Sequencing</b></td>"
	"</tr>"
	"<tr>"
	"<td>VI_MAKE_BEFORE_BREAK</td>"
	"<td>Connects the VI before disconnecting the DCL</td>"
	"</tr>"
	"<tr>"
	"<td>VI_BREAK_BEFORE_MAKE</td>"
	"<td>Disconnects the DCL before connecting the VI</td>"
	"</tr>"
	"<tr>"
	"<td>VI_NO_BREAK</td>"
	"<td>Does not change the VI connection before making the"
	" measurement</td>"
	"</tr>"
	"</table>"
	"The default value for this parameter is VI_MAKE_BEFORE_BREAK.");
    SetParameterAttribute(param_name, parameter_group, param_group_name);
    */

    OptimizationMethod = OPTIMIZE_FOR_SPEED;
    /*
    //-------------------------------------------------------------------------
    AddInputParameter(OptimizationMethod, param_name = "OptimizationMethod",
		      "OPTIMIZATION_METHOD:OPTIMIZE_FOR_SPEED");
    SetParameterAttribute(param_name, display_if, "..ShowAdditionalArgs");
    SetParameterAttribute(
	param_name, tooltip, "Select optimization method (if applicable)");
    SetParameterAttribute(
	param_name, description,
	"OptimizationMethod - OPTIMIZATION_METHOD expression selects"
	" optimization methodology.<br>"
	"Available methods are:"
	"<table border=1>"
	"<tr>"
	"<td><b>Value</b></td><td><b>Method</b></td>"
	"</tr>"
	"<tr>"
	"<td>OPTIMIZE_FOR_SPEED</td>"
	"<td>Performs tests using the fastest instrument available</td>"
	"</tr>"
	"<tr>"
	"<td>OPTIMIZE_FOR_ACCURACY</td>"
	"<td>Performs tests using the most accurate instrument"
	" available</td>"
	"</tr>"
	"</table>"
	"The default value for this parameter is OPTIMIZE_FOR_SPEED.");
    SetParameterAttribute(param_name, parameter_group, param_group_name);
    */

    param_group_name = "Measurement";

    //-------------------------------------------------------------------------
    AddInputParameter(TestPins, param_name = "TestPins");
    SetParameterAttribute(
	param_name, tooltip, "Pin expression listing pins to be tested");
    SetParameterAttribute(
	param_name, description,
	"TestPins - A required pin expression that contains the list of pins"
	" to be measured or tested by this test method.<br>"
	"The only allowed pin types are DIGITAL_PINS, DSP_PINS, SERDES_PINS"
	" and VI_PINS. All pins must be of the same type.");
    SetParameterAttribute(param_name, parameter_group, param_group_name);

    //-------------------------------------------------------------------------
    AddInputParameter(ForceValue, param_name = "ForceValue");
    /*
    SetParameterAttribute(
    param_name, display_if,
    "..TestLimitSource=DC_LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS");
    */
    SetParameterAttribute(
	param_name, tooltip, "Forced value (Volts or Amps)");
    SetParameterAttribute(
	param_name, description,
	"ForceValue - A required floating point expression of type Volts or"
	" Amps that specifies the forcing function and magnitude for the"
	" locally defined test setup.");
    SetParameterAttribute(param_name, parameter_group, param_group_name);

    //-------------------------------------------------------------------------
    AddInputParameter(ForceRange, param_name = "ForceRange");
    /*
      SetParameterAttribute(
      param_name, display_if,
      "..TestLimitSource=DC_LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS");
    */
    SetParameterAttribute(
	param_name, tooltip, "Forcing range (same units as ForceValue)");
    SetParameterAttribute(
	param_name, description,
	"ForceRange - An optional floating point expression of type Volts"
	" or Amps that specifies the forcing range for the locally defined"
	" test setup. If specified, the units for ForceRange must be the"
	" same as those of ForceValue. Omission of ForceRange will result"
	" in automatic range selection.");
    SetParameterAttribute(param_name, parameter_group, param_group_name);

    //-------------------------------------------------------------------------
    AddInputParameter(MeasureRange, param_name = "MeasureRange");
    /*
    SetParameterAttribute(
    param_name, display_if,
    "..TestLimitSource=DC_LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS");
    */
    SetParameterAttribute(
	param_name, tooltip, "Measure range (Volts or Amps)");
    SetParameterAttribute(
	param_name, description,
	"MeasureRange - A required floating point expression of type Volts"
	" or Amps that specifies the measurement range for the locally"
	" defined test setup. The closest instrument measurement range will"
	" be selected. In the case where the specified value exceeds the"
	" maximum instrument measurement range, the closest measurement"
	" will be selected and no fault will be set.");
    SetParameterAttribute(param_name, parameter_group, param_group_name);

    //-------------------------------------------------------------------------
    AddInputParameter(LowClamp, param_name = "LowClamp");
    /*
    SetParameterAttribute(
    param_name, display_if,
    "..TestLimitSource=DC_LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS");
    */
    SetParameterAttribute(
	param_name, tooltip,
	"Low clamp (Units must be opposite ForceValue)");
    SetParameterAttribute(
	param_name, description,
	"LowClamp - An optional floating point expression of type Volts or"
	" Amps that specifies the low clamp for the locally defined test"
	" setup. If specified, the units for LowClamp must be opposite"
	" those of ForceValue.");
    SetParameterAttribute(param_name, parameter_group, param_group_name);

    //-------------------------------------------------------------------------
    AddInputParameter(HighClamp, param_name = "HighClamp");
    /*
    SetParameterAttribute(
    param_name, display_if,
    "..TestLimitSource=DC_LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS");
    */
    SetParameterAttribute(
	param_name, tooltip,
	"High clamp (Units must be opposite ForceValue)");
    SetParameterAttribute(
	param_name, description,
	"HighClamp - An optional floating point expression of type Volts or"
	" Amps that specifies the high clamp for the locally defined test"
	" setup. If specified, the units for HighClamp must be opposite"
	" those of ForceValue.");
    SetParameterAttribute(param_name, parameter_group, param_group_name);


    //-------------------------------------------------------------------------
    InterSampleDelay.SetUnits("S");
    AddInputParameter(InterSampleDelay, param_name = "InterSampleDelay");
    SetParameterAttribute(param_name, display_if, "..ShowAdditionalArgs");
    SetParameterAttribute(
	param_name, tooltip,
	"Delay applied between measurements when multiple samples are"
	" performed (seconds)");
    SetParameterAttribute(
	param_name, description,
	"InterSampleDelay - An optional floating point expression of type"
	" seconds that specifies the user delay forced between measurements"
	" when multiple samples are taken. If omitted, the minimum"
	" instrument delay will be asserted.");
    SetParameterAttribute(param_name, parameter_group, param_group_name);

    //-------------------------------------------------------------------------
    AddInputParameter(MeasurementAverages,
		      param_name = "MeasurementAverages", "1");
    SetParameterAttribute(param_name, display_if, "..ShowAdditionalArgs");
    SetParameterAttribute(
	param_name, tooltip, "Number of samples to be averaged");
    SetParameterAttribute(
	param_name, description,
	"MeasurementAverages - An optional unsigned integer that specifies"
	" the number of samples to average to calculate the measurement. "
	"If omitted, the default of 1 sample will be asserted.");
    SetParameterAttribute(param_name, parameter_group, param_group_name);

    /*
    //-------------------------------------------------------------------------
    AddOutputParameter(PerPinMeasurements,
		       param_name = "PerPinMeasurements");
    SetParameterAttribute(param_name, display_if, "..ShowAdditionalArgs");
    SetParameterAttribute(
	param_name, tooltip,
	"Output parameter containing per pin measurement values");
    SetParameterAttribute(
	param_name, description,
	"PerPinMeasurements - Output multisite floating point array"
	" containing per pin measurement values.");
    SetParameterAttribute(param_name, parameter_group, param_group_name);
    */

    param_group_name = "Simulation";

    //-------------------------------------------------------------------------
    /*
    AddInputParameter(SimulatedTestResult,
		      param_name = "SimulatedTestResult",
		      "TM_RESULT:TM_PASS");
    SetParameterAttribute(param_name, display_if, "..ShowAdditionalArgs");
    SetParameterAttribute(
	param_name, tooltip,
	"Test result expression returned in simulation mode");
    SetParameterAttribute(
	param_name, description,
	"SimulatedTestResult - If SimulatedPerPinMeasurements is empty,"
	" the the SimulatedTestResult value will be returned as the block"
	" test result in simulation mode. The default value for this"
	" parameter is TM_PASS.");
    SetParameterAttribute(param_name, parameter_group, param_group_name);
     */

    //-------------------------------------------------------------------------
    /*
    AddInputParameter(SimulatedPerPinMeasurements,
		      param_name = "SimulatedPerPinMeasurements");
    SetParameterAttribute(param_name, display_if, "..ShowAdditionalArgs");
    SetParameterAttribute(
	param_name, tooltip,
	"Value returned in PerPinMeasurements in simulation mode");
    SetParameterAttribute(
	param_name, description,
	"SimulatedPerPinMeasurements - Multisite floating point array of"
	" values to be returned in PerPinMeasurements when in simulation"
	" mode.");
    SetParameterAttribute(param_name, parameter_group, param_group_name);
    */

    param_group_name = "Characterization";

    /*
    //-------------------------------------------------------------------------
    AddInputParameter(CharacterizationEnable,
		      param_name = "CharacterizationEnable", "FALSE");
    SetParameterAttribute(param_name, display_if, "..ShowAdditionalArgs");
    SetParameterAttribute(
	param_name, tooltip,
	"Enables execution of the CharacterizationObject when set to TRUE");
    SetParameterAttribute(
	param_name, description,
	"CharacterizationEnable - Boolean expression that enables execution"
	" of the optional CharacterizationObject when set to TRUE. "
	"The default value for this parameter is FALSE.");
    SetParameterAttribute(param_name, parameter_group, param_group_name);

    //-------------------------------------------------------------------------
    AddInputParameter(CharacterizationObject,
		      param_name =  "CharacterizationObject", "");
    SetParameterAttribute(param_name, display_if, "..ShowAdditionalArgs");
    SetParameterAttribute(
	param_name, tooltip,
	"Optional Margin object executed when CharacterizationEnable is"
	" TRUE");
    SetParameterAttribute(
	param_name, description,
	"CharacterizationObject - Optional Margin object executed when"
	" CharacterizationEnable is set to TRUE.");
    SetParameterAttribute(param_name, parameter_group, param_group_name);

    param_group_name = "Cleanup";

    //-------------------------------------------------------------------------
    AddInputParameter(CallAtEnd, param_name = "CallAtEnd");
    SetParameterAttribute(
	param_name, tooltip,
	"Optional FunctionCall object executed after performing the test");
    SetParameterAttribute(
	param_name, description,
	"CallAtEnd - An optional FunctionCall object allowing execution of"
	" any valid Unison function. This routine will be executed after"
	" completion of the test execution and datalog activities.<br>"
	"If the CallAtEnd routine has a return type of TMResultM or EnumM&lt"
	" TM_RESULT &gt, it's return value will be included in the block"
	" test result:"
	"<table border=1>"
	"<tr>"
	"<td><b>Return Value</b></td>"
	"<td><b>Previous Block Test Result</b></td>"
	"<td><b>Resultant Block Test Result</b></td>"
	"</tr>"
	"<tr>"
	"<td>TM_PASS</td><td>TM_NOTEST</td><td>TM_PASS</td>"
	"</tr>"
	"<tr>"
	"<td>TM_PASS</td><td>Not TM_NOTEST</td><td>no change</td>"
	"</tr>"
	"<tr>"
	"<td>Not TM_PASS</td>"
	"<td>TM_NOTEST or TM_PASS</td><td>FunctionCall result</td>"
	"</tr>"
	"<tr>"
	"<td>Not TM_PASS</td><td>Not (TM_NOTEST or TM_PASS)</td>"
	"<td>no change</td>"
	"</tr>"
	"</table>"
	"If the block test return type is other than TMResultM or EnumM&lt"
	" TM_RESULT &gt, it will be ignored.<br>"
	"If ExecuteSitesSerially is enabled, the FunctionCall will be"
	" executed for each site after completion of the test.");
    SetParameterAttribute(param_name, parameter_group, param_group_name);
    */


    // register breakpoints
    AddLocalBreakpoint("AfterSetup");
    AddLocalBreakpoint("AfterPreset");
    AddLocalBreakpoint("AfterTest");

    // initialize class variables
    run_time_characterization = false;

  } // AutoProberZAlign::AutoProberZAlign()


  void disable_faproc_spoll()
  {
    try
    {
      FAPROC.Invoke("Test Start", "Disable All");
      cout << "FAPROC.Invoke(): Test Start, Disable ALll" << endl;
    }
    catch (...)
    {
    }
  }

  void enable_faproc_spoll()
  {
    try
    {
      FAPROC.Invoke("Test Start", "Enable");
      cout << "FAPROC.Invoke(): Test Start, Enable" << endl;
    }
    catch (...)
    {
    }
  }

  FaprocDisableTemporarily::FaprocDisableTemporarily()
  {
    disable_faproc_spoll();
  }
  
  FaprocDisableTemporarily::~FaprocDisableTemporarily()
  {
    enable_faproc_spoll();
  }

} // namespace TSB
