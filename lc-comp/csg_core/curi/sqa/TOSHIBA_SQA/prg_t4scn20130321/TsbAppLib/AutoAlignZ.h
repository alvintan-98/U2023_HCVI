//=============================================================================
// AutoAlignZ.h  Ver1.0  2013/02/25  LTXC Japan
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

#ifndef AUTO_PROBER_Z_ALIGN_H
#define AUTO_PROBER_Z_ALIGN_H

#include <Unison.h>
#include <sstream>
#include <fstream>
#include "CoreFamily.h"

enum RESULT_OUTPUT_TYPE
{
  ALL,
  Fails_Only
};


namespace TSB
{
  class AutoProberZAlign : public LTXC::CoreFamily
  {
  public:
    enum AutoZ_exception
    {
      ZUP_LIMIT_ERROR,
      RESET_BUTTON_PRESSED
    };

    AutoProberZAlign();
    virtual ~AutoProberZAlign() { }

    // method entry points

    // To translate the block ascii string
    //virtual StringS TranslateMethodArguments(const StringS &blockStr) const;

    TM_RETURN  Execute();
    BoolM  ParamCheck();

  protected:
    // locally defined parameter variables
    PinML  TestPins;
    EnumS<RESULT_OUTPUT_TYPE>  ResultOutputType;
    FloatS  ForceValue;
    FloatS  ForceRange;
    FloatS  MeasureRange;
    FloatS  LowLimit;
    FloatS  HighLimit;
    FloatS  LowClamp;
    FloatS  HighClamp;
    FunctionCall  CallAfterSetup;
    BoolS  ShowPresetArgs;
    PinML  PresetPinsOpen;
    PinML  PresetPinsHigh;
    PinML  PresetPinsLow;
    FunctionCall  CallAfterPreset;
    FloatS  MeasurementDelay;
    EnumS<MEASURE_METHOD>  MethodOfTest;
    EnumS<VI_CONNECT_SEQUENCE>  MakeBeforeBreakRelays;
    FunctionCall  CallAtEnd;
    BoolS  ShowAdditionalArgs;
    FloatS  InterSampleDelay;
    UnsignedS  MeasurementAverages;
    EnumS<OPTIMIZATION_METHOD>  OptimizationMethod;
    IntS  MinorID;
    BoolS  DisableDatalog;
    TMResultM  SimulatedTestResult;
    FloatM1D  PerPinMeasurements;
    FloatM1D  SimulatedPerPinMeasurements;
        
    // class variables
    BoolS  run_time_characterization;

  private:
    // characterization support
    static AutoProberZAlign  *ParamPtr;
    void  SetParamPtr() { ParamPtr = this; }
    static TMResultM  Callback();

    void  get_config();
    bool  ExecuteContactTest(std::ofstream &log_fs, bool expect_all_pins_pass,
			     bool enable_output);
    int  ProberCommandSrq(const StringS &command);
    FloatS  sim_val;
    FloatS  unit_range;

    bool  enable_log;
    int  zup_limit;	// limit of "Z+20" execution count.
    int  pos_type;	// indicates that the contact position type is where
			// some pin passed.
			//   0 : all pins passed position.
			//   others : some pins passed position.
  };

  class FaprocDisableTemporarily
  {
  public:
    FaprocDisableTemporarily();
    ~FaprocDisableTemporarily();
  };

} // namespace TSB

#endif  // AUTO_PROBER_Z_ALIGN_H
