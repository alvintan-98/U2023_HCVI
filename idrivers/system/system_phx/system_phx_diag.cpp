
#include <ostream>
#include <math.h>
#include <list>

// This includes some legacy testscape headers, so it must appear before any
// of the Unison header files, or there will be namespace conflicts.
#include "support_lib/dcv_support/xseries_dcv_task.h"

#include "system_phx.h"
#include "system_phx_relays.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/InstrumentTable.h"
#include "phx_tests.h"
#include "dev/ThctlBoardCalData.h"
#include "support_lib/dcv_support/dmd_dcv_task.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
#include "CSCRM_ResMap.h"
#include <map>                               //    STL vector class
#include <vector>                            //    STL vector class
#include "UODResMapInterface.h"
#include "CSCRM_ServicesResMapInterfaceImpl.h"
#include <map>                               //    STL map class
#include "UTLDMDHelpers.h"
#include "UTLDigitalSupport.h"

// Include THCTL and SDU register definitions.
//#define INSTALL_REGTABLE 1
#include "XDB/Phoenix/derived/registers/THCTL.h"

using namespace LTXC;  // All internal code is in (should be) the LTXC namespace.

namespace {
  // For voltage, uncalibrated LSB = 300 micro-volts
  // For current, uncalibrated LSB = .002% of full scale
  const double THCTL_VSRC_DAC_LSB    = 300.0E-6;
  const double THCTL_ISRC_DAC_LSB    = 0.000020;
  const double THCTL_MIN_ADC_VOLTAGE = -10.0;
  const double THCTL_MAX_ADC_VOLTAGE =  10.0;
  // ADC gain is a built-in input voltage reduction, to make sure the ADC can
  // always measure a full 10.0V, after allowing for part tolerances.
  const double THCTL_ADC_GAIN        =  (1.0/1.0226);
  const unsigned int THCTL_VSRC_DAC_MAX_VAL  = 65535;
  const unsigned int THCTL_ISRC_DAC_MAX_VAL  = THCTL_VSRC_DAC_MAX_VAL;
  const unsigned int THCTL_VSRC_DAC_MIDPOINT = 0x8000;
  const unsigned int THCTL_NUM_ADC_VALUES    = 65536;

  // This map is used to convert register addresses to string names, to aid in
  // debugging.
  std::map<unsigned int, std::string> regNames;
  bool regNames_initialized = false;

  // This enum used by the THCTL DC functions.  The assigned values correspond
  // to bit assignments in register TH_DC_CSR1.
  enum { ForceVoltage = 0, ForceCurrent = 4 };

#define DEBUG_PRINT 1
#undef  DEBUG_PRINT
#define DEBUG_THCSR 1
#undef DEBUG_THCSR


  UTL_DELAY_MANAGER* DelayManager = UTL_DELAY_MANAGER::GetDelayManager();

  //
  // Phoenix System physical driver properties for diags / DCV.
  //

  // Diag driver properties.  By convention, the trailing "PHX" in the name
  // indicates the Phoenix physical driver.
  class SYSTEM_PR_DCV_FAN_SPEED_PHX : public UTL_PROPERTY_STRUCT
  {
  public:
    SYSTEM_PR_DCV_FAN_SPEED_PHX() :  // xtor
      UTL_PROPERTY_STRUCT(UTL::SYSTEM_PR_DCV_FAN_SPEED,  // generic driver property id
                          // 
                          // Stored states (SS) are used in conjunction with the data
                          // sequencer; we don't need them for the fan controls.  Fan speed
                          // is a read/write property, although the read units are RPM, and
                          // the write units are duty cyle (%).
                          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS )) {
      // initialize member data here.
    }

    virtual ~SYSTEM_PR_DCV_FAN_SPEED_PHX() {}
    void Write(UTL_GENERIC_STRUCT const &fan_struct);
    void Read(UTL_GENERIC_STRUCT &fan_struct);

    void GetConstraints(double min, double max) const {
      // These constraints apply to the fan speed 'write' value, which is a
      // number representing the duty cycle in %.  The read value is RPM, so
      // this property is non-symmetrical.
      min = 0.0;
      max = 1.0;
    }

  private:
    // Private class member data and internal-use functions.
  };

  class SYSTEM_PR_DCV_FAN_SERVO_PHX : public UTL_PROPERTY_STRUCT
  {
  public:
    SYSTEM_PR_DCV_FAN_SERVO_PHX() :  // xtor
		  UTL_PROPERTY_STRUCT(UTL::SYSTEM_PR_DCV_FAN_SERVO,  // generic driver property id
                          // 
                          // Stored states (SS) are used in conjunction with the data
                          // sequencer; we don't need them for the fan controls.  Fan speed
                          // is a read/write property, although the read units are RPM, and
                          // the write units are duty cyle (%).
                          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS )) {
      // initialize member data here.
    }

    virtual ~SYSTEM_PR_DCV_FAN_SERVO_PHX() {}
    void Write(UTL_GENERIC_STRUCT const &fan_struct);
    // Constraints are N/A for fan servo enable -- it's a boolean on/off.

  private:
    // Private class member data and internal-use functions.
  };

  class SYSTEM_PR_DCV_FAN_SPEED_LOW_LIMIT_PHX : public UTL_PROPERTY_STRUCT
  {
  public:
    SYSTEM_PR_DCV_FAN_SPEED_LOW_LIMIT_PHX() :  // xtor
      UTL_PROPERTY_STRUCT(UTL::SYSTEM_PR_DCV_FAN_SPEED_LOW_LIMIT,  // generic driver property id
                          // 
                          // Stored states (SS) are used in conjunction with the data
                          // sequencer; we don't need them for the fan controls.  Fan speed
                          // is a read/write property, although the read units are RPM, and
                          // the write units are duty cyle (%).
                          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_GLOBAL_SS )) {
      // initialize member data here.
    }

    virtual ~SYSTEM_PR_DCV_FAN_SPEED_LOW_LIMIT_PHX() {}
    void Read(UTL_GENERIC_STRUCT &fan_struct);
    // Constraints do not apply to read-only properites.

  private:
    // Private class member data and internal-use functions.
  };

  class SYSTEM_PR_DCV_REG_ACCESS_PHX : public UTL_PROPERTY_STRUCT
  {
    // This property supports register read/write access only for native
    // Phoenix boards (e.g. THCTL, SDU) at this time.

  public:
    SYSTEM_PR_DCV_REG_ACCESS_PHX() :  // xtor
      UTL_PROPERTY_STRUCT(UTL::SYSTEM_PR_DCV_REGISTER_ACCESS,  // generic driver property id
                          // 
                          // Stored states (SS) are used in conjunction with the data
                          // sequencer; we don't need them for low-level register read /
                          // write.  Because of the nature of diags using register read /
                          // write, we do not want the driver to cache the data; we want to
                          // always read from hardware.
                          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS )) {
      // initialize member data here.
    }

    virtual ~SYSTEM_PR_DCV_REG_ACCESS_PHX() {}
    void Write(UTL_GENERIC_STRUCT const &Reg_Access_Struct);
    void Read(UTL_GENERIC_STRUCT &Reg_Access_Struct);
    // Constraints do not apply to raw register r/w.

  private: // Private class member data and internal-use functions.
  };

  class SYSTEM_PR_DCV_CHECK_STATUS_PHX : public UTL_PROPERTY_STRUCT
  {
    // This property supports status register readback for Phoenix boards
    // (e.g. THCTL) .

  public:
    SYSTEM_PR_DCV_CHECK_STATUS_PHX() :  // xtor
      UTL_PROPERTY_STRUCT(UTL::SYSTEM_PR_DCV_STATUS_ITEM,  // generic driver property id
                          // 
                          // Stored states (SS) are used in conjunction with
                          // the data sequencer ... For this property, we want
                          // to always read from hardware (or from the status
                          // poller).
                          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS )) {
      // initialize member data here.
    }

    virtual ~SYSTEM_PR_DCV_CHECK_STATUS_PHX() {}
    void Read(UTL_GENERIC_STRUCT &Status_Struct);
    // Constraints do not apply to status readback.

  private:
    // Private class member data and internal-use functions.
  };

  class SYSTEM_PR_DCV_TEMP_SENSOR_PHX : public UTL_PROPERTY_STRUCT
  {
    // This property supports reading of temperature sensor data from
    // Phoenix boards (e.g. THCTL, SDU).

  public:
    SYSTEM_PR_DCV_TEMP_SENSOR_PHX() :  // xtor
      UTL_PROPERTY_STRUCT(UTL::SYSTEM_PR_DCV_TEMP_SENSOR,  // generic driver property id
                          // 
                          // Stored states (SS) are used in conjunction with the data
                          // sequencer; we don't need them for low-level register read /
                          // write.  Because of the nature of diags using register read /
                          // write, we do not want the driver to cache the data; we want to
                          // always read from hardware.
                          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS )) {
      // initialize member data here.
    }

    virtual ~SYSTEM_PR_DCV_TEMP_SENSOR_PHX() {}
    // void Write(UTL_GENERIC_STRUCT const &Temperature_Struct);
    void Read(UTL_GENERIC_STRUCT &Temperature_Struct);
    // Constraints are N/A.

  private:
    // Private class member data and internal-use functions.
  };

  class SYSTEM_PR_DCV_EXEC_TEST_PHX : public UTL_PROPERTY_STRUCT
  {
    // This property allows execution of I/O intensive tests (e.g. memory
    // tests) that exist at the physical driver level.

  public:
    SYSTEM_PR_DCV_EXEC_TEST_PHX() :  // xtor
      UTL_PROPERTY_STRUCT(UTL::SYSTEM_PR_DCV_EXEC_TEST,  // generic driver property id
                          // Exec-test is a write-only property.
                          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS )) {
      // initialize member data here.
    }

    virtual ~SYSTEM_PR_DCV_EXEC_TEST_PHX() {}
    void Write(UTL_GENERIC_STRUCT const &Test_Struct);
    // void Read(UTL_GENERIC_STRUCT &Test_Struct);  // Read does not apply for exec-test
    // Constraints are N/A.

  private:
    // Private class member data and internal-use functions.
  };

  class SYSTEM_PR_DCV_EVENT_TEST_PHX : public UTL_PROPERTY_STRUCT
  {
    // This property provides access to the various Event bus registers in
    // the THCTL EVSW FPGA, and in the CPI FPGA for other Phoenix instruments.

  public:
    SYSTEM_PR_DCV_EVENT_TEST_PHX() :  // xtor
      UTL_PROPERTY_STRUCT(UTL::SYSTEM_PR_DCV_EVENT_BUS_CHECK,  // generic driver property id
                          // Event test is a write-only property.
                          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS )) {
      // initialize member data here.
    }

    virtual ~SYSTEM_PR_DCV_EVENT_TEST_PHX() {}
    void Write(UTL_GENERIC_STRUCT const &Event_Struct);
    // void Read(UTL_GENERIC_STRUCT &Event_Struct);  // Read does not apply for event test
    void thctlEvswControl(SYSTEM_DCV_EVENT_CHECK_STRUCT &Event_Struct);
    void phxGeneralEvswControl(SYSTEM_DCV_EVENT_CHECK_STRUCT &Event_Struct);
    // Constraints are N/A.

  private:
    // Private class member data and internal-use functions.
  };

  class SYSTEM_PR_DCV_REF_RESISTOR_PHX : public UTL_PROPERTY_STRUCT
  {
    // This property provides access to the various Event bus registers in
    // the THCTL EVSW FPGA, and in the CPI FPGA for other Phoenix instruments.

  public:
    SYSTEM_PR_DCV_REF_RESISTOR_PHX() :  // xtor
      UTL_PROPERTY_STRUCT(UTL::SYSTEM_PR_DCV_REF_RESISTOR,  // generic driver property id
                          // Event test is a write-only property.
                          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS )) {
      // initialize member data here.
    }

    virtual ~SYSTEM_PR_DCV_REF_RESISTOR_PHX() {}
    void Write(UTL_GENERIC_STRUCT const &Resistor_Struct);
    // void Read(UTL_GENERIC_STRUCT &Resistor_Struct);  // Read does not apply for event test
    // Constraints are N/A.

  private:
    // Private class member data and internal-use functions.
  };

  class SYSTEM_PR_DCV_DC_INIT_PHX : public UTL_PROPERTY_STRUCT
  {
    // This property is used to cause an initialization (or re-init) of the DC
    // Cal circuits on the THCTL.

  public:
    SYSTEM_PR_DCV_DC_INIT_PHX() :  // xtor
      UTL_PROPERTY_STRUCT(UTL::SYSTEM_PR_DCV_DC_INIT,  // generic driver property id
                          // Init DC Subsystem is a write-only property.
                          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS )) {
      // initialize member data here.
    }

    virtual ~SYSTEM_PR_DCV_DC_INIT_PHX() {}
    void Write(UTL_GENERIC_STRUCT const &slot);
    // void Read(UTL_GENERIC_STRUCT &slot);  // Read does not apply for Init DC Subsystem.
    // Constraints are N/A.

  private:
    // Private class member data and internal-use functions.
  };

  class SYSTEM_PR_DCV_LOAD_DIAMOND_RESOURCE_PHX : public UTL_PROPERTY_STRUCT
  {
  public:
    SYSTEM_PR_DCV_LOAD_DIAMOND_RESOURCE_PHX(UTL_PROPERTY_MANAGER *const digitalPropMgr, UTL_PROPERTY_MANAGER *const dspPropMgr, UTL_PROPERTY_MANAGER *const viPropMgr) :  // xtor
      UTL_PROPERTY_STRUCT(UTL::SYSTEM_PR_DCV_LOAD_DIAMOND_RESOURCE,  // generic driver property id
        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS )),
      digitalPropMgr(digitalPropMgr), dspPropMgr(dspPropMgr), viPropMgr(viPropMgr) {
    }

    virtual ~SYSTEM_PR_DCV_LOAD_DIAMOND_RESOURCE_PHX() {}
    void Write(UTL_GENERIC_STRUCT const &Value);

  private:
    // Private class member data and internal-use functions.
    UTL_PROPERTY_MANAGER *const digitalPropMgr;
    UTL_PROPERTY_MANAGER *const dspPropMgr;
    UTL_PROPERTY_MANAGER *const viPropMgr;
  };

  class SYSTEM_PR_DCV_LOAD_CAL_PHX : public UTL_PROPERTY_STRUCT
  {
  public:
    SYSTEM_PR_DCV_LOAD_CAL_PHX(UTL_PROPERTY_MANAGER *const digitalPropMgr, UTL_PROPERTY_MANAGER *const viPropMgr) :  // xtor
      UTL_PROPERTY_STRUCT(UTL::SYSTEM_PR_DCV_LOAD_CAL,  // generic driver property id
        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS )),
      digitalPropMgr(digitalPropMgr), viPropMgr(viPropMgr) {
    }

    virtual ~SYSTEM_PR_DCV_LOAD_CAL_PHX() {}
    void Write(UTL_GENERIC_STRUCT const &Value);

  private:
    // Private class member data and internal-use functions.
    UTL_PROPERTY_MANAGER *const digitalPropMgr;
    UTL_PROPERTY_MANAGER *const viPropMgr;
  };

  class SYSTEM_PR_DCV_DC_CONTROL_PHX : public UTL_PROPERTY_STRUCT
  {
    // This property is used to control various aspects of the DC Cal circuits
    // on the THCTL.  For example, setting the Vforce or Iforce level.

  public:
    SYSTEM_PR_DCV_DC_CONTROL_PHX() :  // xtor
      UTL_PROPERTY_STRUCT(UTL::SYSTEM_PR_DCV_DC_CONTROL,  // generic driver property id
                          // Phoenix DC Controls is a write-only property.  Force voltage,
                          // force current, etc.
                          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE )) {
      // initialize member data here.
    }

    virtual ~SYSTEM_PR_DCV_DC_CONTROL_PHX() {}
    void Write(UTL_GENERIC_STRUCT  const &dc_struct);
    // void Read(UTL_GENERIC_STRUCT  &dc_struct);  // Read does not apply for DC Controls.

    // This property is a candidate for constraints (e.g. min & max force
    // voltage), but because the struct contains multiple values (voltage and
    // current), we can't use the Unison constraint / validation mechanism.

  private:
    // Private class member data and internal-use functions.
    void do_force_voltage_dac(unsigned int slot, double voltage);
    void do_force_current_dac(unsigned int slot, double current, double irange);
    void do_vsrc_internal_config(unsigned int slot, double voltage, double vrange);
    void do_vsrc_range(unsigned int slot, double vrange);
    void do_vsrc_polarity(unsigned int slot, double voltage);
    void do_vsrc_relays(unsigned int slot, bool state);
    void do_isrc_relays(unsigned int slot, bool state);
    void do_isrc_internal_config(unsigned int slot, double current, double irange);
    void do_vmeas_relays(unsigned int slot, bool state);
    THCTL_I_RANGES findIRangeEnum(int slot, const double irange);
  };

  class SYSTEM_PR_DCV_INSTRUMENT_INFO_PHX : public UTL_PROPERTY_STRUCT
  {
    // This property is used to obtain Instrument-specific information.  At
    // this time, instrument name is the only data returned.

  public:
    SYSTEM_PR_DCV_INSTRUMENT_INFO_PHX() :  // xtor
      UTL_PROPERTY_STRUCT(UTL::SYSTEM_PR_DCV_INSTRUMENT_INFO,  // generic driver property id
                          // Instrument info is a read-only property.
                          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS )) {
      // initialize member data here.
    }

    virtual ~SYSTEM_PR_DCV_INSTRUMENT_INFO_PHX() {}
    // void Write(UTL_GENERIC_STRUCT  const &info_struct);  // Write does not apply for Instrument Info.
    void Read(UTL_GENERIC_STRUCT  &info_struct);

  private:
    // Private class member data and internal-use functions.
  };

  class SYSTEM_PR_DCV_NOMINAL_CAL_PHX : public UTL_PROPERTY_STRUCT
  {
    // This property is used to control whether nominal or actual
    // cal values are applied in the Unison physical driver.
  public:
    SYSTEM_PR_DCV_NOMINAL_CAL_PHX() :  // xtor
      UTL_PROPERTY_STRUCT(UTL::SYSTEM_PR_DCV_NOMINAL_CAL_FACTOR,  // generic driver property id
                          // Instrument info is a read/write property.
                          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS )) {
      // initialize member data here.
    }

    virtual ~SYSTEM_PR_DCV_NOMINAL_CAL_PHX() {}
    void Read(UTL_GENERIC_STRUCT  &nominal_struct);
    void Write(UTL_GENERIC_STRUCT const &nominal_struct);

  private:
    // This map indicates which instruments (slots) are currently using nominal
    // cal values (true), or actual cal values (false).  The default is actual
    // cal values, but the diag program(s) can request nominal.
    std::map<int, bool> nominalCalValuesMap;
  };

  class SYSTEM_PR_DCV_IS_CALIBRATED_PHX : public UTL_PROPERTY_STRUCT
  {
    // This property is used to determine whether a particular instrument is
    // calibrated; i.e. has valid cal value available.  The property is
    // implemented only for THCTL at this time.
  public:
    SYSTEM_PR_DCV_IS_CALIBRATED_PHX() :  // xtor
      UTL_PROPERTY_STRUCT(UTL::SYSTEM_PR_DCV_IS_CALIBRATED,  // generic driver property id
                          // Instrument info is a read/write property.
                          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_GLOBAL_SS )) {
      // initialize member data here.
    }

    virtual ~SYSTEM_PR_DCV_IS_CALIBRATED_PHX() {}
    void Read(UTL_GENERIC_STRUCT  &calibrated_struct);

  private:
  };

  class SYSTEM_PR_DCV_VMEASURE_PHX : public UTL_PROPERTY_STRUCT
  {
    // This property is used to initiate a voltage measurement using the
    // Phoenix THCTL central resources. 
  public:
    SYSTEM_PR_DCV_VMEASURE_PHX() :  // xtor
      UTL_PROPERTY_STRUCT(UTL::SYSTEM_PR_DCV_VMEASURE,  // generic driver property id
                          // Vmeasure is a read-only property.
                          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS )) {
      // initialize member data here.
    }

    virtual ~SYSTEM_PR_DCV_VMEASURE_PHX() {}
    void Read(UTL_GENERIC_STRUCT  &vmeas_struct);
    //void Write(UTL_GENERIC_STRUCT const &vmeas_struct);

  private:
  };

  // This property starts a multiple-sample voltage measurement, but does not
  // read it back.
  class SYSTEM_PR_DCV_MEASURE_SETUP_PHX : public UTL_PROPERTY_STRUCT
  {
    // This property is used to initiate a voltage measurement using the
    // Phoenix THCTL central resources. 
  public:
    SYSTEM_PR_DCV_MEASURE_SETUP_PHX() :  // xtor
      UTL_PROPERTY_STRUCT(UTL::SYSTEM_PR_DCV_MEASURE_SETUP,  // generic driver property id
                          // Vmeasure is a read-only property.
                          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS )) {
      // initialize member data here.
    }

    virtual ~SYSTEM_PR_DCV_MEASURE_SETUP_PHX() {}
    void Write(UTL_GENERIC_STRUCT  const &vmeas_struct);

  private:
  };

  // This property is used to read back the samples from a multiple-sample
  // voltage measurement.
  class SYSTEM_PR_DCV_READ_MEASURED_PHX : public UTL_PROPERTY_STRUCT
  {
  public:
    SYSTEM_PR_DCV_READ_MEASURED_PHX() :  // xtor
      UTL_PROPERTY_STRUCT(UTL::SYSTEM_PR_DCV_READ_MEASURED,  // generic driver property id
                          // Vmeasure is a read-only property.
                          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS )) {
      // initialize member data here.
    }

    virtual ~SYSTEM_PR_DCV_READ_MEASURED_PHX() {}
    void Read(UTL_GENERIC_STRUCT  &vmeas_struct);

  private:
  };

  // This property is used to obtain the pointer to the calibration data
	// structure (object) for a specific instrument.
  class SYSTEM_PR_DCV_CAL_OBJECT_PHX : public UTL_PROPERTY_STRUCT
  {
  public:
    SYSTEM_PR_DCV_CAL_OBJECT_PHX() :  // xtor
      UTL_PROPERTY_STRUCT(UTL::SYSTEM_PR_DCV_CAL_OBJECT,  // generic driver property id
                          // This is a read-only property.
                          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS )) {
      // initialize member data here.
    }

    virtual ~SYSTEM_PR_DCV_CAL_OBJECT_PHX() {}
    void Read(UTL_GENERIC_STRUCT  &cal_obj_struct);

  private:
  };

  // Here are global pointers to selected property classes, allowing one
  // physical property to call another.
  SYSTEM_PR_DCV_RELAY_CTRL_PHX      * g_relayProp   = 0;
  SYSTEM_PR_DCV_NOMINAL_CAL_PHX     * g_nominalProp = 0;
  ///SYSTEM_PR_DCV_INSTRUMENT_INFO_PHX * g_infoProp    = 0;
  /// SYSTEM_PR_DCV_VMEASURE_PHX        * g_VmeasProp   = 0;


  //
  // Function definitions begin here.
  //

  // Utility functions

  // These register names are provided for debugging purposes.
  void initializeRegisterNames() {
    using namespace LTXC::THCTL::SEG2::THC;

    if (! regNames_initialized) {
      regNames[TH_CSR] = "TH_CSR";
      regNames[TH_MISC] = "TH_MISC";
      regNames[TH_CLKDCSYNC] = "TH_CLKDCSYNC";
      regNames[TH_SPI] = "TH_SPI";
      regNames[TH_EVNT] = "TH_EVNT";

      regNames[TH_FAN_PER] = "TH_FAN_PER";
      regNames[TH_FAN_LIMLO] = "TH_FAN_LIMLO";
      regNames[TH_FAN_DELTA] = "TH_FAN_DELTA";
      regNames[TH_FAN_SOAK] = "TH_FAN_SOAK";
      regNames[TH_FAN_DELAY] = "TH_FAN_DELAY";
      regNames[TH_FAN_CSR] = "TH_FAN_CSR";
      regNames[TH_FAN_TACHV] = "TH_FAN_TACHV";
      regNames[TH_FAN_TACHCALC] = "TH_FAN_TACHCALC";
      regNames[TH_FAN_TACHMEM] = "TH_FAN_TACHMEM";
      regNames[TH_AIR_LIMHI] = "TH_AIR_LIMHI";
      regNames[TH_AIR_LIMLO] = "TH_AIR_LIMLO";
      regNames[TH_AIR_KILL] = "TH_AIR_KILL";
      regNames[TH_AIRTMP9] = "TH_AIRTMP9";
      regNames[TH_AIRTMP8] = "TH_AIRTMP8";
      regNames[TH_AIRTMP7] = "TH_AIRTMP7";
      regNames[TH_AIRTMP6] = "TH_AIRTMP6";
      regNames[TH_AIRTMP5] = "TH_AIRTMP5";
      regNames[TH_AIRTMP4] = "TH_AIRTMP4";
      regNames[TH_AIRTMP3] = "TH_AIRTMP3";
      regNames[TH_AIRTMP2] = "TH_AIRTMP2";
      regNames[TH_AIRTMP1] = "TH_AIRTMP1";
      regNames[TH_AIRTMP0] = "TH_AIRTMP0";
      regNames[TH_48SHTDWN] = "TH_48SHTDWN";

      regNames[TH_DC_CSR] = "TH_DC_CSR";
      regNames[TH_DC_DAC] = "TH_DC_DAC";
      regNames[TH_DC_ADC] = "TH_DC_ADC";
      regNames[TH_DC_DMM] = "TH_DC_DMM";
      regNames[TH_DC_GLBL] = "TH_DC_GLBL";
      regNames[TH_DC_ABUS] = "TH_DC_ABUS";
      regNames[TH_DC_VSRC] = "TH_DC_VSRC";
      regNames[TH_DC_ISRC] = "TH_DC_ISRC";
      regNames[TH_DC_REFR] = "TH_DC_REFR";
      regNames[TH_DC_VMTR] = "TH_DC_VMTR";
      regNames[TH_DC_S0CSR] = "TH_DC_S0CSR";
      regNames[TH_DC_S0C01] = "TH_DC_S0C01";
      regNames[TH_DC_S0C23] = "TH_DC_S0C23";
      regNames[TH_DC_S1CSR] = "TH_DC_S1CSR";
      regNames[TH_DC_S1C01] = "TH_DC_S1C01";
      regNames[TH_DC_S1C23] = "TH_DC_S1C23";
      regNames[TH_DC_S1C45] = "TH_DC_S1C45";
      regNames[TH_DC_S1C67] = "TH_DC_S1C67";
      regNames[TH_DC_S2CSR] = "TH_DC_S2CSR";
      regNames[TH_DC_S2C01] = "TH_DC_S2C01";
      regNames[TH_DC_S2C23] = "TH_DC_S2C23";
      regNames[TH_DC_S2C45] = "TH_DC_S2C45";
      regNames[TH_DC_S2C67] = "TH_DC_S2C67";
      regNames[TH_DC_S3CSR] = "TH_DC_S3CSR";
      regNames[TH_DC_S3CFG] = "TH_DC_S3CFG";
      regNames[TH_DC_S4CSR] = "TH_DC_S4CSR";
      regNames[TH_DC_S4C01] = "TH_DC_S4C01";
      regNames[TH_DC_S4C23] = "TH_DC_S4C23";
    }

    regNames_initialized = true;
  }
}

// In addition to register address, these read/write function overloads
// require slot number and bus segment as input arguments, and therefore are
// suitable for accessing registers in any Phoenix native board, for any bus
// segment.
void PhxWriteReg(LTXC::XDB::REG_ADDR_TYPE regAddr,
                 unsigned int slot,
                 unsigned int segment,
                 unsigned int data)
{
#if 0
  // Convert UTL slot # (one based) to Testerbus slot number (zero based).
  // The backplane (UTL slot 0) is an exception to the rule.
  LTXC::Core::TesterBusIf testerBusIf;
  LTXC::Core::TesterBus::UserSystemTranslator const &translator(testerBusIf.getUserSystemTranslator());
  slot = (translator.user2systemSlot(slot));
#endif

  Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
  if (instr) {
	  Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment));
	  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	  Core::Register  &reg(hwc.getRegister()); // Get register which could be a capture buffer.
	  reg.setRegisterBus( regBus );
	  reg.write(regAddr, data);
  }
  else {
	  std::stringstream detail;
	  detail<<"Slot="<<slot;
	  COSMOS_THROW(Cosmos::RuntimeError, 
				   "system_phx_diag::PhxWriteReg instrument does not exist.", detail.str());
  }

#if defined(DEBUG_PRINT)
  {
    std::string regName;
    if (regNames.find(regAddr) == regNames.end()) {
      regName = "";
    }
    else {
      regName = regNames.find(regAddr)->second;
    }
  std::cout << "PhxWriteReg (slot,seg,regaddr,regname,data) " <<
    dec << slot << ", " << segment <<
    ", 0x" << std::hex << regAddr << " " << regName <<
    ", 0x" << std::hex << data <<
    std::dec <<
    std::endl;
  }
#endif
}

// This overload of PhxWriteReg is intended for use with resource-based
// registers such as THCTL:EVSW:STX_CSR, where multiple instances (resources)
// are associated with a single register address.
void PhxWriteReg(LTXC::XDB::REG_ADDR_TYPE regAddr,
                 unsigned int slot,         // slot number of the target register
                 unsigned int segment,      // segment number of the target register
                 std::string resName,       // e.g. "EVSIMA"
                 unsigned int resSelect,    // resource selector / index
                 unsigned int data)
{
  std::ostringstream resourceName;
  // Compose TesterBus resource name as a string, to identify the resource-
  // based register we want to talk to.  Example:  EVSIMA0_SLOT9
  // "SLOT" may not always represent a slot, conceptually.  For example, when
  // used in conjunction with register IRX_PHY0, the resource name
  // EVSIMA0_SLOT0 refers to serial data line 0 in IMA 0.
  unsigned int ima = slot / 32;    // convert zero-based slot # to IMA #

  // convert resource index from 1-based to zero-based.  This maintains
  // consistency for the diag user:  both slot # and resource # will appear
  // as one-based at that level.
  resSelect -= 1;

  if ((resSelect == 20) && ((slot%32) == 30) && (regAddr == LTXC::THCTL::SEG1::EVS::STX_CSR)) {
    // special case for THCTL slot link.
    if (Core::TesterBusIf().getSystemTypeName() == "VTAP")
      resourceName << resName << ima << "_" << "VBP_CPIN" ;
    else  
      resourceName << resName << ima << "_" << "THCTL_CPIN" ;
  }
  else {
    // all other slot links (resources).
    resourceName << resName << ima << "_" << "SLOT" << resSelect ;
  }
  LTXC::Core::Resource  res(resourceName.str());

  LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());

  LTXC::Core::Register &reg(hwc.getRegister());
  LTXC::Core::Resource  evs_res(resourceName.str());

  reg.setResource(evs_res);
  reg.write(regAddr, data);

#if defined(DEBUG_PRINT)
  {
    std::string regName;
    if (regNames.find(regAddr) == regNames.end()) {
      regName = "";
    }
    else {
      regName = regNames.find(regAddr)->second;
    }
    std::cout << "PhxWriteReg (slot,seg,regaddr,regname,resource,data) " <<
      dec << slot << ", " << segment <<
      ", 0x" << std::hex << regAddr << " " << regName << " " << resourceName.str() <<
      ", 0x" << std::hex << data <<
      std::dec <<
      std::endl;
  }
#endif
}

unsigned int PhxReadReg(LTXC::XDB::REG_ADDR_TYPE regAddr,
                        unsigned int slot,
                        unsigned int segment)
{
  unsigned int data = 0;
  Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
  if (instr) {
	  Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment));
	  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	  Core::Register  &reg(hwc.getRegister()); // Get register which could be a capture buffer.
	  reg.setRegisterBus( regBus );
	  data = reg.read(regAddr);
  }
  else {
	  std::stringstream detail;
	  detail<<"Slot="<<slot;
	  COSMOS_THROW(Cosmos::RuntimeError, 
				   "system_phx_diag:PhxReadReg instrument does not exist.", detail.str());
  }

#if defined(DEBUG_PRINT)
  {
    std::string regName;
    if (regNames.find(regAddr) == regNames.end()) {
      regName = "";
    }
    else {
      regName = regNames.find(regAddr)->second;
    }
  std::cout << "PhxReadReg (slot,seg,regaddr,regname,data) " <<
    dec << slot << ", " << segment <<
    ", 0x" << std::hex << regAddr << " " << regName <<
    ", 0x" << std::hex << data <<
    std::dec <<
    std::endl;
  }
#endif

  return data;
}


// This overload of PhxReadReg is intended for use with resource-based
// registers such as THCTL:EVSW:IRX_PHY0, where multiple instances (resources)
// are associated with a single register address.
unsigned int PhxReadReg(LTXC::XDB::REG_ADDR_TYPE regAddr,
                        unsigned int slot,
                        unsigned int segment,
                        std::string resName,       // e.g. "EVSIMA"
                        unsigned int resSelect)    // resource selector / index
{
  // convert resource index from 1-based to zero-based.  This maintains
  // consistency for the diag user:  both slot # and resource # will appear
  // as one-based at that level.
  resSelect -= 1;

  unsigned int data = 0;
  std::ostringstream resourceName;
  // Compose TesterBus resource name as a string, to identify the resource-
  // based register we want to talk to.  Example:  EVSIMA0_SLOT9
  // "SLOT" may not always represent a slot, conceptually.  For example, when
  // used in conjunction with register IRX_PHY0, the resource name
  // EVSIMA0_SLOT0 refers to serial data line 0 in IMA 0.
  unsigned int ima = slot / 32;    // convert zero-based slot # to IMA #

  if ((resSelect == 20) && ((slot%32) == 30) && (regAddr == LTXC::THCTL::SEG1::EVS::STX_CSR)) {
    // special case for THCTL slot link.
    if (Core::TesterBusIf().getSystemTypeName() == "VTAP")
      resourceName << resName << ima << "_" << "VBP_CPIN" ;
    else  
      resourceName << resName << ima << "_" << "THCTL_CPIN" ;
  }
  else {
    // all other slot links (resources).
    resourceName << resName << ima << "_" << "SLOT" << resSelect ;
  }

  LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());

  LTXC::Core::Register &reg(hwc.getRegister());
  LTXC::Core::Resource  evs_res(resourceName.str());

  reg.setResource(evs_res);

  data = reg.read(regAddr);



#if defined(DEBUG_PRINT)
  {
    std::string regName;
    if (regNames.find(regAddr) == regNames.end()) {
      regName = "";
    }
    else {
      regName = regNames.find(regAddr)->second;
    }
    std::cout << "PhxReadReg (slot,seg,regaddr,regname,resource,data) " <<
      dec << slot << ", " << segment <<
      ", 0x" << std::hex << regAddr << " " << regName << " " << resourceName.str() <<
      ", 0x" << std::hex << data <<
      std::dec <<
      std::endl;
  }
#endif

  return data;
}

LTXC::Core::RegisterBus& GetRegBus(
                        unsigned int slot,
                        unsigned int segment)
{
  unsigned int data = 0;
  Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
  if (instr) return instr->getRegisterBusByIndex(segment);

  std::stringstream detail;
  detail<<"Slot="<<slot;
  COSMOS_THROW(Cosmos::RuntimeError, 
			   "system_phx_diag:GetRegBus instrument does not exist.", detail.str());
}

namespace {
  // This function returns instrument name as a string, for the specified slot.
  // Example return values:  PHX_THCTL, PHX_SDU, DD1096_16, etc.  The return value is
  // std::string, and not std::string& because the stack area reserved for
  // function return values is temporary storage.
  std::string getInstrumentNameForSlot(unsigned int slot)
  {

    LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
    std::ostringstream slotName;
    // Compose slot # as a string, to identify the resource (board) we want to
    // talk to via the TesterBus library.
    slotName << "Slot" << slot;
    const LTXC::Core::Resource       rsrc(slotName.str());
    LTXC::Core::HWContext::ResourcePusher pusher(hwc, rsrc);
    LTXC::Core::InstrumentBase *iBase(rsrc.currInstrumentBase());
    if (!iBase) {
      // Empty string means no instrument object found.
      return "";
    }
    std::string const &instrName(iBase->getName());

    return instrName;
  }

  // This function returns instrument part number as a string, for the
  // specified slot.  'slot' must specify a single instrument instance.
  const std::string getInstrumentPartNumber(unsigned int slot)
  {

    LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
    std::ostringstream slotName;
    // Compose slot # as a string, to identify the resource (board) we want to
    // talk to via the TesterBus library.
    slotName << "Slot" << slot;
    const LTXC::Core::Resource       rsrc(slotName.str());
    LTXC::Core::HWContext::ResourcePusher pusher(hwc, rsrc);

    // Use class InstrumentBase for detecting instrument presence,
    // but use class Instrument for obtaining the part number.
    LTXC::Core::InstrumentBase *iBase(rsrc.currInstrumentBase());
    if (! iBase) {
      // Empty string means no instrument object found.
      return "";
    }

    LTXC::Core::Instrument *instr(&rsrc.getInstrument());
    if (! instr) {
      // Should not get here; this is an error condition.
      return "";
    }
    const std::string partNum(instr->getId().partNum());

    return partNum;
  }

  // This function returns instrument serial number as a string, for the
  // specified slot.  'slot' must specify a single instrument instance.
  const std::string getInstrumentSerialNumber(unsigned int slot)
  {

    LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
    std::ostringstream slotName;
    // Compose slot # as a string, to identify the resource (board) we want to
    // talk to via the TesterBus library.
    slotName << "Slot" << slot;
    const LTXC::Core::Resource       rsrc(slotName.str());
    LTXC::Core::HWContext::ResourcePusher pusher(hwc, rsrc);

    // Use class InstrumentBase for detecting instrument presence,
    // but use class Instrument for obtaining the part number.
    LTXC::Core::InstrumentBase *iBase(rsrc.currInstrumentBase());
    if (! iBase) {
      // Empty string means no instrument object found.
      return "";
    }

    LTXC::Core::Instrument *instr(&rsrc.getInstrument());
    if (! instr) {
      // Should not get here; this is an error condition.
      return "";
    }
    const std::string serialNum(instr->getId().serialNum());

    return serialNum;
  }
}

// Diag driver functions start here


void SYSTEM_PR_DCV_FAN_SPEED_PHX::Write(UTL_GENERIC_STRUCT const &Value)
{
    SYSTEM_DCV_FAN_STRUCT const &value = static_cast<SYSTEM_DCV_FAN_STRUCT const &> (Value);
    double dutyCycle = value.getSpeed();
    unsigned int slot = value.getSlot();
    unsigned int segment = 2;

    // Read fan speed period from hardware.  LSB = 1 usec.  The expected
    // readback of 256 would ~~ 3.9 KHz (256 usec).
    // Period must be between 1 KHz and 10 KHz, see THC_FPGA FS section 3.4.
    unsigned int period = PhxReadReg(LTXC::THCTL::SEG2::THC::TH_FAN_PER, slot, segment);

    // Convert user-requested duty-cycle value (0.0 <= DC <= 1.0) to a hardware
    // pulse-width value.  Set the value in bits 0...15, and set the
    // write-enable in bit 16.  As a practical matter, the firmware will not
    // allow duty cycle values below 0.5.
    unsigned int intValue = static_cast<unsigned int>(static_cast<int>(dutyCycle * period));
    intValue &= LTXC::THCTL::SEG2::THC::TH_FAN_CSR_PWVAL;
    intValue |= LTXC::THCTL::SEG2::THC::TH_FAN_CSR_PWVAL_WE;

    // write requested value to TH_FAN_CSR (set the pulse width).
    // Fan servo control must be disabled for this register to have any
    // lasting effect.
    PhxWriteReg(LTXC::THCTL::SEG2::THC::TH_FAN_CSR, slot, segment, intValue);
}

void SYSTEM_PR_DCV_FAN_SPEED_PHX::Read(UTL_GENERIC_STRUCT &Value)
{
   SYSTEM_DCV_FAN_STRUCT &value = static_cast<SYSTEM_DCV_FAN_STRUCT &> (Value);
   const unsigned int segment = 2;

   // When TH_FAN_TACHV bit 31 == 1, this indicates that the fan tachometer is
   // enabled.  Before reading the tach value, loop for a finite time, waiting
   // for the FPGA to enable the fan tach.  It can be temporarily disabled,
   // for example, after a change in fan speed, or enabling / disabling the
   // fan servo.  The length of time it can be disabled is in TH_FAN_DELAY,
   // and this can be 5 seconds or longer.  We cannot wait that long in the
   // driver, but we will wait for a brief interval before timing out.
   // Diags _do_ need to be aware of this, and wait for the full interval.
   bool tach_enabled = 0;
   unsigned int readData = 0;
   // SPR 131448:  At Cheng-Wei's request, the driver should loop one time
   // only.  Diags will do the looping.
   unsigned int countdown = 1;
   while ((! tach_enabled) && (countdown > 0)) {
      // Examine bit 31 of TH_FAN_TACHV (tach enabled bit)
      readData = PhxReadReg(LTXC::THCTL::SEG2::THC::TH_FAN_TACHV, value.getSlot(), segment);
      if ((readData & 0x80000000) == 0x80000000) {
         tach_enabled = 1;
      }
      DelayManager->QueueSystemDelay(10.0E-6);  // 10 microseconds
      DelayManager->WaitForSystem();
      countdown--;
   }

   // SPR 131448:  Fan tach timeouts should return a negative number
   // indicating the error condition.  Do not print a warning message, as the
   // timeouts are a routine occurrence in diags.
   if ((! tach_enabled)) {
      value.setSpeed(-1.0);
      return;
   }

   // Convert TH_FAN_TACHV bits 0:15 to speed (RPM).  The raw reg value is
   // RPM*10; the user wants to know RPM.
   value.setSpeed( static_cast<double>((readData & 0xFFFF) * 10) );
}

void SYSTEM_PR_DCV_FAN_SERVO_PHX::Write(UTL_GENERIC_STRUCT const &Value)
{
    SYSTEM_DCV_FAN_STRUCT const &value = static_cast<SYSTEM_DCV_FAN_STRUCT const &> (Value);
    bool enable = value.getEnableFlag();
   const unsigned int segment = 2;

    // Enable / Turn on the fan servo control.
    // This is controlled by the TH_FAN_CSR, bit 17.
    // When disabling, the servo will be automatically turned on by the FPGA
    // after a 2-minute interval.

    unsigned int intValue = enable ? 0 : 1;
    intValue = intValue << LTXC::THCTL::SEG2::THC::TH_FAN_CSR_SOVR_OFFSET;
    intValue |= LTXC::THCTL::SEG2::THC::TH_FAN_CSR_SOVR_WE;

    // write the requested value to TH_FAN_CSR .
    PhxWriteReg(LTXC::THCTL::SEG2::THC::TH_FAN_CSR, value.getSlot(), segment, intValue);
}

void SYSTEM_PR_DCV_FAN_SPEED_LOW_LIMIT_PHX::Read(UTL_GENERIC_STRUCT &Value)
{
   SYSTEM_DCV_FAN_STRUCT &value = static_cast<SYSTEM_DCV_FAN_STRUCT &> (Value);
   const unsigned int segment = 2;

   // Read the fan speed lower limit from TH_FAN_LIMLO.
   // Since TH_FAN_LIMLO reads a pulse width (in usec), we must also read the
   // period from TH_FAN_PER, in order to compute the speed.

   // Period and pulse width are both scaled at 1 usec per LSB.
   unsigned int period     = PhxReadReg(LTXC::THCTL::SEG2::THC::TH_FAN_PER,   value.getSlot(), segment);
   unsigned int pulseWidth = PhxReadReg(LTXC::THCTL::SEG2::THC::TH_FAN_LIMLO, value.getSlot(), segment);
   period     &= LTXC::THCTL::SEG2::THC::TH_FAN_PER_DAT;
   pulseWidth &= LTXC::THCTL::SEG2::THC::TH_FAN_LIMLO_DAT;

   // Multiply by 1.0 to force floating-point arithmetic.
   value.setLowLimit( ((period * 1.0) / pulseWidth) );
}

void SYSTEM_PR_DCV_REG_ACCESS_PHX::Read(UTL_GENERIC_STRUCT &Value)
{

   // The read and write property functions are essentially the same:  the
   // difference is in the "action" member of the struct, and branching on
   // action is best handled from within a single function.  So, Read()
   // becomes just a wrapper around Write.
   SYSTEM_PR_DCV_REG_ACCESS_PHX::Write(Value);

}

void SYSTEM_PR_DCV_REG_ACCESS_PHX::Write(UTL_GENERIC_STRUCT const &Value)
{
	SYSTEM_DCV_REGISTER_ACCESS_STRUCT const &v = static_cast<SYSTEM_DCV_REGISTER_ACCESS_STRUCT const &> (Value);
	SYSTEM_DCV_REGISTER_ACCESS_STRUCT &value = const_cast<SYSTEM_DCV_REGISTER_ACCESS_STRUCT &> (v);
   unsigned int data = 0;

   switch (value.getAction()) {
	case SYSTEM_DCV_REG_ACCESS_READ:
   // 1.  Use slot to identify appropriate resources (slot & segment).
   // 2.  Read data from register.
   // 3.  Store data in property struct.
      data = PhxReadReg(value.getRegAddr(), value.getSlot(), value.getSegment());
      value.setData(data);
      break;
	case SYSTEM_DCV_REG_ACCESS_WRITE:
   // 1.  Use slot to identify appropriate resources (slot & segment).
   // 2.  Write data to register.
      {
      PhxWriteReg(value.getRegAddr(), value.getSlot(), value.getSegment(), value.getData());
      }
      break;
   default:
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unknown Read/Write action.", NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return;

   }

}

void SYSTEM_PR_DCV_TEMP_SENSOR_PHX::Read(UTL_GENERIC_STRUCT &Value)
{
	SYSTEM_DCV_TEMPERATURE_STRUCT &v     = static_cast<SYSTEM_DCV_TEMPERATURE_STRUCT &> (Value);
	SYSTEM_DCV_TEMPERATURE_STRUCT &value = v;

   unsigned int slot = value.getSlot();

   LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
   std::ostringstream slotName;
   // Compose slot # as a string, to identify the resource (board) we want to
   // talk to via the TesterBus library.
   slotName << "Slot" << slot ;
   const LTXC::Core::Resource       rsrc(slotName.str());
   LTXC::Core::HWContext::ResourcePusher pusher(hwc, rsrc);
   LTXC::Core::InstrumentBase *iBase(rsrc.currInstrumentBase());
   if (!iBase) {
      std::cerr << "Can't get InstrumentBase, file " <<
         __FILE__ << ", line " << __LINE__ << std::endl;
      return;
   }
   std::string const &instrName(iBase->getName()); // should return instr name, D. Lam

   // Future optimization:  Instrument Type ID is an integer, and comparing an
   // int would be faster than comparing strings.
#if 0
   const LTXC::Core::InstrumentInfo &instrInfo( rsrc.getInstrInfo());
   int instrTypeId = instrInfo.getInstrTypeId();
#endif

   if (LTXC::Core::Resource("_PHX_THCTL").constructMask(false)[slot]) {
      unsigned int data = 0;
      // There are 10 temp sensors on THCTL, each with its own readback reg.
      const LTXC::XDB::REG_ADDR_TYPE th_airtmp_addr[] = {
         LTXC::THCTL::SEG2::THC::TH_AIRTMP0,
         LTXC::THCTL::SEG2::THC::TH_AIRTMP1,
         LTXC::THCTL::SEG2::THC::TH_AIRTMP2,
         LTXC::THCTL::SEG2::THC::TH_AIRTMP3,
         LTXC::THCTL::SEG2::THC::TH_AIRTMP4,
         LTXC::THCTL::SEG2::THC::TH_AIRTMP5,
         LTXC::THCTL::SEG2::THC::TH_AIRTMP6,
         LTXC::THCTL::SEG2::THC::TH_AIRTMP7,
         LTXC::THCTL::SEG2::THC::TH_AIRTMP8,
         LTXC::THCTL::SEG2::THC::TH_AIRTMP9,
      };
      const unsigned NUM_TH_AIRTMP_REG = sizeof(th_airtmp_addr) / sizeof(th_airtmp_addr[0]);

      // Use slot to identify appropriate resources (e.g. THCTL or SDU).
      // Select desired temp sensor (1 of n).
      // Read data from hdw register.
      // Convert raw data to degrees C.
      // Store data in property struct.
      const LTXC::XDB::REG_ADDR_TYPE  regAddr = th_airtmp_addr[value.getSensor()];
      data = PhxReadReg(regAddr, value.getSlot(), 2 /*segment*/);

      // For LM75A, LSB = 0.125 deg C (11-bit, 2's comp data), 0xF648 = -55,
      // 0x03f8 = +127
      // Data is right-shifted 5 bits by the THC FPGA, per email from Adam Peltz,
      // 2010-06-28, so don't do it again here.
      double scaledValue = 0.0;
      const double scaleFactor = 0.125;
      if (data & 0x400) {
         // if MSB D10 == 1, data is a negative 2s-comp integer
         data = (~data) + 1;
      }
      scaledValue = data * scaleFactor;
      value.setData(scaledValue);

      return;
   }  // if THCTL
   else {
      // SDU, or any other instrument with temp sensors on the I2C bus.

      // For SDU, we can use the CoreLib approach suggested by Bill Fritzsche.
      // Actually, this approach should work for any intrument, including
      // THCTL, once getTemp has been enhanced to support more than 2 sensors.
      LTXC::Core::Instrument &instr(iBase->getInstrument());


      bool sensor = value.getSensor();   // true = sensor 1 (hot), false = sensor 0 (cold)
      LTXC::Core::InstrumentBusSM &bus = instr.getBus();
      double temp = bus.getTemp(hwc, sensor);

      value.setData(temp);
      return;
   }

   return;
}


void SYSTEM_PR_DCV_EXEC_TEST_PHX::Write(UTL_GENERIC_STRUCT const &Value)
{
	SYSTEM_DCV_EXEC_TEST_STRUCT const &v = static_cast<SYSTEM_DCV_EXEC_TEST_STRUCT  const &> (Value);
	SYSTEM_DCV_EXEC_TEST_STRUCT &value   = const_cast<SYSTEM_DCV_EXEC_TEST_STRUCT  &> (v);
   int retval = 0;
   dcvGenericTest * myTest = 0;

   // TODO:  Select appropriate shared library based on instrument name, and
   // dlopen the library.  Until then, the test source code must reside in the
   // system_phx driver.

   // TODO: replace 'int' status variables with UDS::DiagStatus, once the
   // header file conflicts have been resolved.

   // Look at the test name specified by the caller, and create an instance of
   // the desired test class.
   if (value.getTestName() == "SimpleTest") {
      myTest = new dcv_SimpleTest();
   }
   else if (value.getTestName() == "AnotherSimpleTest") {
      // myTest = new dcv_AnotherSimpleTest();
   }
   else {
      // no matching test found
      retval = 0x20 /*UDS::DIAG_ERROR*/;
      value.setStatus(retval);
      return;
   }

   myTest->init();
   retval = myTest->runTest();
   myTest->cleanup();

   value.setStatus(retval);
   return;

}

#if 0
namespace {
  void dump_stx_csr(unsigned int slot, unsigned int seg, std::string resourceName)
  {
    using namespace LTXC::THCTL::SEG1::EVS;

    // Loop over one-based resource numbers:  PhxReadReg will subtract 1.
    for (unsigned int i=1; i<22; i++) {
      unsigned int data = PhxReadReg(STX_CSR, slot, seg, resourceName, i);
      std::cout << "STX_CSR slot " << std::dec << slot << " Link # " << i << " data = " << std::hex
                << data << std::dec << std::endl;
    }
  }
}
#endif


void SYSTEM_PR_DCV_EVENT_TEST_PHX::thctlEvswControl(SYSTEM_DCV_EVENT_CHECK_STRUCT &value)
{
   // This function handles Event Bus setup and readback for THCTL only.
   // THCTL-specific event bus registers are located in the EVSW FPGA, segment 1,
   // page 5.  General-purpose Event handling registers are in CPI seg0, as
   // they are for all other Phoenix instruments.
   // THCTL uses different register names, and has some additional
   // registers to control inter-IMA event bus signals, which other Phoenix
   // instruments do not have.

   // 'using namespace' goes out of scope at the next closing curly brace,
   // which is the intent here:  different driver functions will be poking
   // into different bus segments.
   // See http://www.cprogramming.com/tutorial/namespaces.html
   using namespace LTXC::THCTL::SEG1::EVS;

   unsigned int   data = 0;
   unsigned int   stopOnFail = 0;
   unsigned int   resourceSelect = 0;
   std::string    resourceName = "EVSIMA";
   const unsigned seg1 = 1;   // for THCTL EVSW-specific event controls

   // Segment is always 1 for EVSW registers on THCTL, and is 0 for event control
   // registers in the CPI FPGA.
   switch (value.getAction()) {
   case SYSTEM_DCV_EVENT_BUS_RX_CHECK:
      // Set Event Bus Receiver mode, SRX_CSR, bits 8:10
      // Logic is the same for all instruments (not unique to THCTL).
      data = (value.getRxCheckerMode() << SRX_CSR_CHKR_OFFSET);
      stopOnFail = (value.getStopOnError());
      // bit-field CHKR_SOE shares a WE bit with CHKR
      data = data | (stopOnFail << SRX_CSR_CHKR_SOE_OFFSET) ;
      data = data | (SRX_CSR_CHKR_WE) ;
      PhxWriteReg(SRX_CSR, value.getSlot(), seg1, data);
      break;
   case SYSTEM_DCV_EVENT_BUS_TX_SOURCE:
      {
      // Set event bus transmit source.  STX_CSR bits 0:1
      // STX_CSR:  resources 0-20
      // Logic is the same for all instruments (not unique to THCTL).
      data = (value.getEvswSource() << STX_CSR_SRC_OFFSET) | (STX_CSR_SRC_WE);
      resourceSelect = value.getResourceNum();
      PhxWriteReg(STX_CSR, value.getSlot(), seg1, resourceName,
            resourceSelect, data);
      }
      break;

   case SYSTEM_DCV_EVENT_BUS_SET_PRBS_GEN:
      // Start or Stop the PRBS generator, and optionally force a bit error.
      // STEST_CSR, bits 0:2
      data  = (value.getPrbsStartStopSelect() << STEST_CSR_START_OFFSET) |
              (STEST_CSR_START_WE); 
      data |= (value.getForceError() << STEST_CSR_FRC_ERR_OFFSET) |
              (STEST_CSR_FRC_ERR_WE); 
      PhxWriteReg(STEST_CSR, value.getSlot(), seg1, data);
      break;

   case SYSTEM_DCV_EVENT_BUS_GET_CHECKER_STATUS:
      // Get Event bus checker status, SRX_CSR bit 6
      // 1 == true == an error occurred
      // Logic is the same for all instruments (not unique to THCTL).
      data = PhxReadReg(SRX_CSR, value.getSlot(), seg1);
      data = ((data & SRX_CSR_CHKERR) >> SRX_CSR_CHKERR_OFFSET);
      value.setStatus(data);
      break;

   case SYSTEM_DCV_EVENT_BUS_CLEAR_CHECKER_STATUS:
      // Clear Event bus checker status, SRX_CSR bit 6
      // CHKERR is an RC bit, software must write a '1' to clear the latched
      // error status.
      // Logic is the same for all instruments (not unique to THCTL).
      data  = (1 << SRX_CSR_CHKERR_OFFSET);
      PhxWriteReg(SRX_CSR, value.getSlot(), seg1, data);
      break;

   case SYSTEM_DCV_EVENT_BUS_IMA_RESET_PRBS:
	  // Reset IMA link to receive 2^7 PRBS data
      data = IRX_PHY0_RST;
      resourceSelect = value.getResourceNum();
      PhxWriteReg(IRX_PHY0, value.getSlot(), seg1,
         resourceName, resourceSelect, data);
	  break;

   case SYSTEM_DCV_EVENT_BUS_IMA_RX_PRBS:
      // Enable / Disable inter-IMA event bus receiver.
      // IRX_PHY0 bits 17-18, resources 0-1
	  // Clear the error bit
      data = (value.getPrbsReceiveEnable() << IRX_PHY0_PRBS_OFFSET);
      data = data | (IRX_PHY0_PRBS_WE) | (0x01 << IRX_PHY0_PRBS_ERR_OFFSET);
      resourceSelect = value.getResourceNum();
      PhxWriteReg(IRX_PHY0, value.getSlot(), seg1,
         resourceName, resourceSelect, data);
      break;

   case SYSTEM_DCV_EVENT_BUS_IMA_TX_PRBS:
      // Start / Stop inter-IMA event bus transmit.
      // ITX_PHY0 bits 0-1, resources 0-1
      data = (value.getPrbsTransmitEnable() << ITX_PHY0_PRBS_OFFSET);
      data = data | (ITX_PHY0_PRBS_WE) ;
      resourceSelect = value.getResourceNum();
      PhxWriteReg(ITX_PHY0, value.getSlot(), seg1,
         resourceName, resourceSelect, data);
      break;

   case SYSTEM_DCV_EVENT_BUS_GET_IMA_CHECKER_STATUS:
      // Get inter-IMA event bus checker status
      // IRX_PHY0 bit 20, resources 0-1
      // 1 == true == an error occurred
      resourceSelect = value.getResourceNum();
      data = PhxReadReg(IRX_PHY0, value.getSlot(), seg1,
         resourceName, resourceSelect);
      data = ((data & IRX_PHY0_PRBS_ERR) >> IRX_PHY0_PRBS_ERR_OFFSET);
      value.setStatus(data);
      break;

   case SYSTEM_DCV_EVENT_BUS_CLEAR_IMA_CHECKER_STATUS:
      // Clear latched status bit for inter-IMA event bus checker
      // IRX_PHY0 bit 20, resources 0-1
      // CHKERR is an RC bit, software must write a '1' to clear the latched
      // error status.
	  // Stop IRX_PHY0 to receive PRBS string
      data  = (1 << IRX_PHY0_PRBS_ERR_OFFSET) | (IRX_PHY0_PRBS_WE | (0 << IRX_PHY0_PRBS_OFFSET));
      resourceSelect = value.getResourceNum();
      PhxWriteReg(IRX_PHY0, value.getSlot(), seg1,
         resourceName, resourceSelect, data);
      break;

   default:
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unknown Event Bus action.", NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return;

   }  // end switch (value.action)
}

void SYSTEM_PR_DCV_EVENT_TEST_PHX::phxGeneralEvswControl(SYSTEM_DCV_EVENT_CHECK_STRUCT &value)
{
   // All Phoenix instruments except the THCTL have the event bus registers
   // located in the CPI FPGA, segment 0, page 2.  This function handles those
   // instruments (the general case).  These instruments do not have registers
   // to control the inter-IMA event bus signals. 

   // 'using namespace' goes out of scope at the next closing curly brace,
   // which is the intent here:  different driver functions will be poking
   // into different bus segments.
   // See http://www.cprogramming.com/tutorial/namespaces.html
   using namespace LTXC::THCTL::SEG0::CPIN;

   unsigned int   data = 0;
   unsigned int   stopOnFail = 0;
   const unsigned seg0 = 0;

   // Segment is always 1 for EVSW registers on THCTL.
   switch (value.getAction()) {
   case SYSTEM_DCV_EVENT_BUS_RX_CHECK:
      // Set Event Bus Receiver mode, ERX_CSR, bits 8:10
      data = (value.getRxCheckerMode() << ERX_CSR_CHKR_OFFSET);
      stopOnFail = (value.getStopOnError());
      // bit-field CHKR_SOE shares a WE bit with CHKR
      data = data | (stopOnFail << ERX_CSR_CHKR_SOE_OFFSET) ;
      data = data | (ERX_CSR_CHKR_WE) ;
      PhxWriteReg(ERX_CSR, value.getSlot(), seg0, data);
      break;
   case SYSTEM_DCV_EVENT_BUS_TX_SOURCE:
      // Set event bus transmit source.  ETX_CSR bits 0:1
      data = (value.getEvswSource() << ETX_CSR_SRC_OFFSET) | (ETX_CSR_SRC_WE);
      PhxWriteReg(ETX_CSR, value.getSlot(), seg0, data);
      break;

   case SYSTEM_DCV_EVENT_BUS_SET_PRBS_GEN:
      // Start or Stop the PRBS generator, and optionally force a bit error.
      // ETST_CSR, bits 0:2
      data  = (value.getPrbsStartStopSelect() << ETST_CSR_START_OFFSET) |
              (ETST_CSR_START_WE); 
      data |= (value.getForceError() << ETST_CSR_FRC_ERR_OFFSET) |
              (ETST_CSR_FRC_ERR_WE); 
      PhxWriteReg(ETST_CSR, value.getSlot(), seg0, data);
      break;

   case SYSTEM_DCV_EVENT_BUS_GET_CHECKER_STATUS:
      // Get Event bus checker status, ERX_CSR bit 6
      // 1 == true == an error occurred
      data = PhxReadReg(ERX_CSR, value.getSlot(), seg0);
      data = ((data & ERX_CSR_CHKERR) >> ERX_CSR_CHKERR_OFFSET);
      value.setStatus(data);
      break;

   case SYSTEM_DCV_EVENT_BUS_CLEAR_CHECKER_STATUS:
      // Clear Event bus checker status, ERX_CSR bit 6
      // CHKERR is an RC bit, software must write a '1' to clear the latched
      // error status.
      data  = (1 << ERX_CSR_CHKERR_OFFSET);
      PhxWriteReg(ERX_CSR, value.getSlot(), seg0, data);
      break;

   case SYSTEM_DCV_EVENT_BUS_IMA_RX_PRBS:
   case SYSTEM_DCV_EVENT_BUS_IMA_RESET_PRBS:
   case SYSTEM_DCV_EVENT_BUS_IMA_TX_PRBS:
   case SYSTEM_DCV_EVENT_BUS_GET_IMA_CHECKER_STATUS:
   case SYSTEM_DCV_EVENT_BUS_CLEAR_IMA_CHECKER_STATUS:
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "The requested event bus action is not supported for this instrument.", NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return;
   default:
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unknown Event Bus action.", NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return;

   }  // end switch (value.action)
}

void SYSTEM_PR_DCV_EVENT_TEST_PHX::Write(UTL_GENERIC_STRUCT const &Value)
{
	SYSTEM_DCV_EVENT_CHECK_STRUCT const &v = static_cast<SYSTEM_DCV_EVENT_CHECK_STRUCT const &> (Value);
	SYSTEM_DCV_EVENT_CHECK_STRUCT &value   = const_cast<SYSTEM_DCV_EVENT_CHECK_STRUCT &> (v);

   // Only a few event bus functions return status to the caller, but to
   // ensure deterministic behavior, we always set status to zero before
   // reading or writing the hardware.
   value.setStatus(0);

   // Does the requested operation apply to EVSW (central == true) or to CPIN
   // (central == false)?
   const bool     central = value.getCentral();

   if (LTXC::Core::Resource("_PHX_THCTL").constructMask(false)[value.getSlot()] &&central) {
      // THCTL has the event bus registers located
      // in the EVSW FPGA, segment 1, page 5.  THCTL uses different register
      // names, and has some additional registers to control inter-IMA event
      // bus signals.
      thctlEvswControl(value);
   }
   else {
      // All instruments except the THCTL have the event bus registers located
      // in the CPI FPGA, segment 0, page 2
      phxGeneralEvswControl(value);
   }

   return;
}

void SYSTEM_PR_DCV_REF_RESISTOR_PHX::Write(UTL_GENERIC_STRUCT const &Value)
{
	SYSTEM_DCV_REF_RESISTOR_STRUCT const &v = static_cast<SYSTEM_DCV_REF_RESISTOR_STRUCT const &> (Value);
	SYSTEM_DCV_REF_RESISTOR_STRUCT &value   = const_cast<SYSTEM_DCV_REF_RESISTOR_STRUCT &> (v);
   unsigned int data          = 0;
   const unsigned int segment = 2;
   using namespace LTXC::THCTL::SEG2::THC;

   int resistor = value.getResistor().GetIntVal();
   data  = (resistor << TH_DC_REFR_M_REFR_OFFSET) ;
   data |= (TH_DC_REFR_M_REFR_WE) ;
   PhxWriteReg(TH_DC_REFR, value.getSlot(), segment, data);

   return;
}


namespace {
  // Check all THC DC-related busy flags.
  // In normal operation, returns true for a busy / timeout condition, and
  // false for a not busy (success) condition.
  // When recording or running a sequence, check_thc_busy always returns false
  // (not busy).  That's because the CSR bits cannot be read by the CPU while
  // a sequence is running, and it makes no sense to read them while recording
  // a sequence.
bool check_thc_busy(unsigned int slot)
{
    // Poll until the THC DAC, ADC, and related circuits are not busy, or until
    // a substantial time interval has elapsed (do not poll forever).
    // SPR 140189:  re-write this function to avoid direct polling of the
    // hardware.  Not only is that inefficient, but it's not compatible with
    // the Data Sequencer.

    using namespace LTXC;
    using namespace LTXC::THCTL::SEG2::THC;
    const unsigned int segment = 2;  // THC FPGA is in bus seg 2
    // 2012-05-29:  According to the specification, the busy bit requires 4 mS to 4.01 mS 
	// to do slef-clear. In order to have consistently pass. 10 mS is used here to give a margin of safety.
    unsigned int timeout = 10000; // in microseconds
    Core::RegisterBus& regBus = GetRegBus(slot, segment);
    // Obtain the hardware context for the current thread.
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    // Create a register object tied to the hardware context.
    Core::Register &reg(hwc.getRegister());
    // Tie the register obj to the Register bus for this THCTL.
    reg.setRegisterBus(regBus);
    // Create a status item (i.e. object) that looks at bits 0:7 of TH_CSR.
    Core::HwStatus::ItemPtr statusItem = regBus.getStatusItem("THC::DC_BSY");

#if defined(DEBUG_THCSR)
    unsigned int preWaitThcStat (reg.read(TH_CSR));
    Cosmos::ulong64 preWaitMirror (static_cast<LTXC::Phoenix::CpiRegBus&>(regBus.wrappedBus()).getMirroredStatus());
    bool preStat(statusItem->isSet());
    Cosmos::CpuTickTime startTime;
#endif

    // Define a tag associated with the TH_CSR bits of interest.  This will be
    // an event tag, where the event is "all bits clear".  The tag mechanism
    // will wait up to 'timeout' usec for the bits to clear.  This will work
    // in regular execution, or in a sequence.
    // TODO:  Set this delay to non-zero, after confirming that a timeout can
    // be forced.
    Core::HwStatus::TagPtr tag = reg.getTag(0 /*delay*/);
   	// Why was this removed??
    tag->append(Core::HwStatus::Event(statusItem, Core::HwStatus::IsClear), timeout);
    reg.waitForTag(tag);

    // Setup for reg.retrieveRead, which may be called after the sequence is
    // finished.
#if 0
    reg.initPostRead(1);  // number of reads anticipated.
    int afterWaitIndex = reg.postRead(THCTL::SEG2::THC::TH_CSR);
#endif

#if defined(DEBUG_THCSR)
    Cosmos::CpuTickTime stopTime;
    unsigned int postWaitThcStat (reg.read(TH_CSR));
    Cosmos::ulong64 postWaitMirror (static_cast<LTXC::Phoenix::CpiRegBus&>(regBus.wrappedBus()).getMirroredStatus());
    bool postStat(statusItem->isSet());

    std::cout<<" ThcBusy wait:"<<Cosmos::SecondsValue(stopTime.time(startTime))
         <<" Pre:"<<std::hex<<preWaitThcStat<<"  "<<preWaitMirror<<"  "<<preStat
         <<" Post:"<<std::hex<<postWaitThcStat<<"  "<<postWaitMirror<<"  "<<postStat
         <<std::dec<<std::endl;
#endif

    // Read the CSR bits only in a non-sequenced environment, for reasons
    // described at the start of check_thc_busy().  In a sequenced
    // environment, the caller can check for a timeout condition in the
    // sequence.  See
    // /vobs/idrivers/system/system_phx/unit_test/systemPhxSeqLIB.cpp for
    // examples.
    if ((! UTL_DataSeqManager::getInstance().IsSeqRecording()) &&
          (! UTL_DataSeqManager::getInstance().IsSeqRunning()) ) {
        unsigned int afterWait(0);
#if 1
        // In a sequence, this will do a posted read.  Outside of a sequence, it
        // will read the register immediately.
        reg.postRead(THCTL::SEG2::THC::TH_CSR, afterWait);
#else
        // retrieveRead will throw an exception if called while a sequence is
        // executing.
        reg.initPostRead(1);  // number of reads anticipated.
        int afterWaitIndex = reg.postRead(THCTL::SEG2::THC::TH_CSR);
        afterWait = reg.retrieveRead(afterWaitIndex);
#endif
        const unsigned int busy_mask = 
                                         (TH_CSR_BSY8 | TH_CSR_BSY7 | TH_CSR_BSY6 |
                                          TH_CSR_BSY5 | TH_CSR_BSY4 | TH_CSR_BSY3 |
                                          TH_CSR_BSY2 | TH_CSR_BSY1 | TH_CSR_BSY0) ;
        if ((afterWait & busy_mask) != 0) {
          std::ostringstream buff;
          buff << "timeout while polling TH_CSR, value = 0x" << std::hex << afterWait
          << std::dec << std::endl;
          UTL_ReportError(UTL_ERR_GENERIC_WARNING, buff.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
          return true;
        }  // if afterWait
    }  // if IsSeqRecording || IsSeqRunning

    return false;
}  // check_thc_busy()

  // The following relays are not reset by the cal bus reset firmware
  std::string relayNames[] = {
    "R_VLF_GND",
    "O_MLF_GND_N",       // K8
    "O_MHF_GND_N",       // K6
    "O_VLS_VLF_N",       // K12
    "VHS_VHF_N",         // K10
    "IHF_BHF",			// K17
    "S_RES_VMTR_N",
  };

  const unsigned int NUM_RELAY_NAMES = sizeof(relayNames) / sizeof(relayNames[0]);
}

void SYSTEM_PR_DCV_CHECK_STATUS_PHX::Read(UTL_GENERIC_STRUCT &Value)
{
	SYSTEM_DCV_STATUS_STRUCT &v     = static_cast<SYSTEM_DCV_STATUS_STRUCT &> (Value);
	SYSTEM_DCV_STATUS_STRUCT &value = v;

   unsigned int slot = value.getSlot();
   bool status = check_thc_busy(slot);
   value.setStatus(status);

   return;
}

static void tagRead(int slot, int segment, int delay)
{
   Core::RegisterBus& regBus = GetRegBus(slot, segment);
   // Obtain the hardware context for the current thread.
   Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
   // Create a register object tied to the hardware context.
   Core::Register &reg(hwc.getRegister());
   // Tie the register obj to the Register bus for this THCTL.
   reg.setRegisterBus(regBus);

   Core::HwStatus::TagPtr tag = reg.getTag(delay);
   reg.waitForTag(tag);
}

// Initialize the THCTL DC Subsystem.  That means open all the cal bus relays,
// and force 0V (force voltage mode).
void SYSTEM_PR_DCV_DC_INIT_PHX::Write(UTL_GENERIC_STRUCT const &Value)
{
	SYSTEM_DCV_DC_INIT_STRUCT const &value = static_cast<SYSTEM_DCV_DC_INIT_STRUCT const &> (Value);

   unsigned int data          = 0;
   const unsigned int segment = 2;
   using namespace LTXC::THCTL::SEG2::THC;
   enum { ForceCurrent = 4, ForceVoltage = 0, };

   // Set Vforce DAC to 0V.  This will be an uncalibrated 0V.
   unsigned int DACdata = 0;
   DACdata = DACdata << TH_DC_DAC_DAT_OFFSET;
   PhxWriteReg(TH_DC_DAC, value.getSlot(), segment, DACdata);
   tagRead(value.getSlot(),  segment, 1);

   // Wait for DAC output to settle.
   DelayManager->QueueSystemDelay(100.0E-6);
   DelayManager->WaitForSystem();

   // Open all VSRC, ISRC, Vmeas, and cal bus relays & switches.
   // Don't open Analog bus relays; those are controlled by SYS.Disconnect().

   // Reset the cal bus through firmware
   PhxWriteReg(TH_MISC, value.getSlot(), segment,
   					TH_MISC_CALBUSRST_WE | TH_MISC_CALBUSRST);
   DelayManager->QueueSystemDelay(1.0E-3);
   DelayManager->WaitForSystem();
   PhxWriteReg(TH_MISC, value.getSlot(), segment, TH_MISC_CALBUSRST_WE);

	// Open additonal relays that are not touched by cal bus reset
   for (unsigned int i=0; i<NUM_RELAY_NAMES; i++) {
      SYSTEM_DCV_RELAY_STRUCT relayStruct(value.getSlot(), relayNames[i], false);
      g_relayProp->Write(relayStruct);
   }

   // Poll until DAC and related circuits are not busy.
   // This will always return false when recording or running a sequence.
   bool timeout = check_thc_busy(value.getSlot());
   if (timeout) {
      return; // check_thc_busy will log the error.
   }

   // Configure for force voltage mode.
   // 0 == force current, 4 == force voltage
   unsigned int configData = (ForceVoltage << TH_DC_S1CSR_CFGREQ_OFFSET) | TH_DC_S1CSR_CFGREQ_WE;
   PhxWriteReg(TH_DC_S1CSR, value.getSlot(), segment, configData);

   // Set VSRC polarity (0 == positive), and select the -6 to +16V range (-10
   // to +20V P/S rails).
   unsigned int polarity = (0 << TH_DC_VSRC_S_VPOLARITY_OFFSET) |
      (TH_DC_VSRC_S_VPOLARITY_WE);
   PhxWriteReg(TH_DC_VSRC, value.getSlot(), segment, polarity);
   tagRead(value.getSlot(), segment, 100);
   configData = (0 << TH_DC_S0CSR_CFGREQ_OFFSET) | TH_DC_S0CSR_CFGREQ_WE;
   PhxWriteReg(TH_DC_S0CSR, value.getSlot(), segment, configData);

   // Wait for DAC output to settle.
   // TODO:  Need to find out the correct settling time for the DAC.
   DelayManager->QueueSystemDelay(100.0E-6);
   DelayManager->WaitForSystem();

   return;
}

void SYSTEM_PR_DCV_LOAD_DIAMOND_RESOURCE_PHX::Write(UTL_GENERIC_STRUCT const &value)
{
   SYSTEM_LOAD_DIAMOND_RESOURCE_STRUCT const &val(static_cast<SYSTEM_LOAD_DIAMOND_RESOURCE_STRUCT const &>(value));
   PinML pins(val.Pins);
   int pinTypes(val.PinTypes);

   UTL::Adapterboard ab = UTL::TestProg.GetActiveAdapterboard();
   const UTL::PinML &allPins = ab.GetPinList();
   utl_IPinML iPinML = UTL_GetInternalPinML(allPins);

   CSCRM_ServicesResMapInterfaceImpl *pResMap = CSCRM_ServicesResMapInterfaceImpl::getInterface();
   pResMap->getResMap()->clear(); // clear out the resource map, for reallocation.

   if (pinTypes & DigitalPinType)
     digitalPropMgr->WriteProperty(DIGITAL_PR_CLEAR_INSTRUMENT_PTR, pins, 1);

   if (pinTypes & ViPinType)
     viPropMgr->WriteProperty(VI_PR_CLEAR_INSTRUMENT_PTR, pins, 1);

   UODResMapInterface *resMapIF = UODResMapInterface::Instance();
   resMapIF->LoadDiamondResource(iPinML);

   // set qualify sites
   UTL_DMDSites dmdSites(false); // no restore of current active sites state
   int nsites;
   SITE const *sites = UTL_SiteInfo::GetLoadedSites(nsites);
   UTL_DMDSites::clearUnisonToDmdSiteMap();
   for (int idx(0); idx < nsites; ++idx) {
      if (ActiveSites.IsSiteEnabled(sites[idx])) {
         dmdSites.setSiteBit(idx); // DMD sites are consecutive. unison sites do not have to.
         UTL_DMDSites::addUnisonToDmdMapEntry(sites[idx], idx);
      }
   }
   // there will never be sites per thread, thus this single idriver will always handle all loaded sites
   dmdSites.apply(nsites);
}

void SYSTEM_PR_DCV_LOAD_CAL_PHX::Write(UTL_GENERIC_STRUCT const &value)
{
   SYSTEM_LOAD_CAL_STRUCT const &val(static_cast<SYSTEM_LOAD_CAL_STRUCT const &>(value));
   PinML pins(val.Pins);
   int pinTypes(val.PinTypes);

   if (pinTypes & DigitalPinType)
     digitalPropMgr->WriteProperty(DIGITAL_PR_LOAD_CAL, pins, 1);

   if (pinTypes & ViPinType)
     viPropMgr->WriteProperty(VI_PR_LOAD_CAL, pins, 1);
}

namespace {
  // Here are structs, enums, and helper functions for dealing with current ranges.
  struct RangeXlate
  {
    double maxValue;
    double resistance;
    THCTL_I_RANGES rangeEnum;
  };

  RangeXlate rangeList [] = {   // THCTL current ranges
#if 1   // Isense resistors
    0.000010, 800000,  THCTL_I_RANGE_10_uA,
    0.000100, 100000,  THCTL_I_RANGE_100_uA,
    0.001,    10000, THCTL_I_RANGE_1_mA,
    0.010,    1000,    THCTL_I_RANGE_10_mA,
    0.100,    100,     THCTL_I_RANGE_100_mA
#else   // Reference resistors
    0.000010, 80000,  THCTL_I_RANGE_10_uA,
    0.000100, 10000,  THCTL_I_RANGE_100_uA,
    0.001,    1000,   THCTL_I_RANGE_1_mA,
    0.010,    100,    THCTL_I_RANGE_10_mA,
    0.100,    10,     THCTL_I_RANGE_100_mA
#endif
  };
  const unsigned int RANGELIST_SIZE  = sizeof(rangeList) / sizeof(rangeList[0]);
}

// Convert the user-requested floating point current range to one of 5 actual
// THCTL hardware-supported current ranges.
THCTL_I_RANGES SYSTEM_PR_DCV_DC_CONTROL_PHX::findIRangeEnum(int slot, const double irange)
{
   unsigned int i;
   THCTL_I_RANGES rangeEnum = THCTL_I_RANGE_10_uA;
   double range = fabs(irange);
   
   // Correct for floating-point quantization error:  round magnitude of
   // requested I range to next smaller representable value.   This idea came
   // from the OVI driver for X series.
   range -= (range * 0.000001);

   if (range <= rangeList[0].maxValue) {
      rangeEnum = rangeList[0].rangeEnum;
   }
   else {
      for (i = 1 ; i < 5 ; i++) {
         if ((range <= rangeList[i].maxValue) &&
             (range > rangeList[i - 1].maxValue)) {
            rangeEnum = rangeList[i].rangeEnum;
         }
      }
   }

   if ((rangeEnum < 0) || (rangeEnum > 4)) {
     using namespace std;
     ostringstream buff;
     buff << "Error:  rangeEnum == " << rangeEnum << " in file "
        __FILE__ << " line " << __LINE__ << endl;
     COSMOS_THROW(Cosmos::RuntimeError, 
        buff.str(), "");
   }

   return rangeEnum;
}


// This function is intended to be called only by
// SYSTEM_PR_DCV_DC_CONTROL_PHX::Write()
// This is the final step in the Force Voltage sequence; writing the requested
// voltage value to the DAC.
void SYSTEM_PR_DCV_DC_CONTROL_PHX::do_force_voltage_dac(
      unsigned int slot, double voltage)
{
   using namespace LTXC::THCTL::SEG2::THC;
   const unsigned int segment = 2;  // THC FPGA is in bus seg 2
   const double vRef = 4.096;
   const double vOffset = 0.003996;  // built-in offset to allow for +/- calibration

   // Validate input voltage.  Validate the user value before applying cal
   // corrections; there is some cal overhead in the circuit so the hardware
   // value can go above |16.0| volts.
   if (fabs(voltage) > 16.0) {
      char buff[255];
      snprintf(buff, sizeof(buff), "%f", voltage); //SPR 161389
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Requested voltage is out of range.", NO_SITES, StringS(buff), __FILE__, __LINE__);
      return;
   }

   // Apply cal values.
	SYSTEM_DCV_NOMINAL_CAL_STRUCT nominalStruct(slot, false); 
   g_nominalProp -> Read(nominalStruct);
   bool useNominalCalValues = nominalStruct.getNominal();

   double offset = 0.0;
   double gain   = 1.0;
   UTL::CalPolarity polarity = (voltage < 0.0) ? negative : positive;
   if (! useNominalCalValues) {
      //ThctlBoardCalData *calObj = UTL_SYSTEMDIAG::GetCalObject(slot);
      // False means "is not a calibration program," and a warning will be
      // displayed if the cal file is not found.  This only matters on the
      // first cal to GetCalObject, which is generally made by the cal
      // program, not the driver.  On subsequent calls, it does not try to
      // open the cal file.
      ThctlBoardCalData *calObj = ThctlBoardCalData::GetCalObject(slot, false);

      offset = calObj->GetFullList()->m_forceV.getOffset(polarity);
      gain   = calObj->GetFullList()->m_forceV.getGain  (polarity);
   }
#if 0
   // Apply gain correction before offset, as recommended by N. Greco.
   voltage = (voltage * gain) + offset;
#else
   // Apply offset correction before gain, as recommended by Dave Leip
   voltage = (voltage + offset) * gain;
#endif


   // DAC code equation
   // V = [+/-](4.096) * ((code/65536) * 4 - vOffset)
   // where the +/- is determined by the polarity bit.  See
   // THCtl_CentralResource_Proposal.pdf for details.
   // Re-stated in the form we need here:
   // DAC code = ((V / 4.096) + vOffset) * (65536/4)

   // Scale the user-requested floating point value into a 16-bit DAC
   // value.
   // TODO:  Apply THCTL cal values.  This implementation 
   // will result in an uncalibrated voltage.
   double vRefVal = (polarity == positive) ? vRef : -vRef;
   double float_DACdata =  ((voltage/vRefVal) + vOffset) * (65536/4);
   unsigned int DACdata =  static_cast<unsigned int>(static_cast<int>(round(float_DACdata))) << TH_DC_DAC_DAT_OFFSET;
   PhxWriteReg(TH_DC_DAC, slot, segment, DACdata);
   tagRead(slot,  segment, 1);

   // Wait for DAC output to settle.
   DelayManager->QueueSystemDelay(100.0E-6);
   DelayManager->WaitForSystem();
}

// This function is intended to be called only by
// SYSTEM_PR_DCV_DC_CONTROL_PHX::Write()
void SYSTEM_PR_DCV_DC_CONTROL_PHX::do_force_current_dac(
      unsigned int slot, double current, double irange)
{
   using namespace LTXC::THCTL::SEG2::THC;
   const unsigned int segment = 2;  // THC FPGA is in bus seg 2
   const double vRef = 4.096;
   const double vOffset = 0.003996;  // built-in offset to allow for +/- calibration

   // Relay / switch states are set elsewhere.  We are programming the force
   // DAC only.

   // Set VSRC polarity.  Polarity bit is in the VSRC register.
   int voltage_polarity;
   if (current < 0.0) {
      voltage_polarity = 0;
   }
   else {
      voltage_polarity = 1;
   }
   unsigned int data = (voltage_polarity << TH_DC_VSRC_S_VPOLARITY_OFFSET) | (TH_DC_VSRC_S_VPOLARITY_WE);
   PhxWriteReg(TH_DC_VSRC, slot, segment, data);
   tagRead(slot,  segment, 100);

   // Do not close relays / switches as part of DC_CONTROL property.

   // Map user-requested current range to one of the 5 ranges supported by
   // THCTL.
   THCTL_I_RANGES discrete_irange = findIRangeEnum(slot, irange);
   double resistor = rangeList[discrete_irange].resistance;

   // Apply cal values.
	SYSTEM_DCV_NOMINAL_CAL_STRUCT nominalStruct(slot, false); 
   g_nominalProp -> Read(nominalStruct);
   bool useNominalCalValues = nominalStruct.getNominal();

   double offset = 0.0;
   double gain   = 1.0;
   UTL::CalPolarity polarity = (current < 0.0) ? negative : positive;
   if (! useNominalCalValues) {
      ThctlBoardCalData *calObj = ThctlBoardCalData::GetCalObject(slot, false);

      offset = calObj->GetFullList()->m_forceI.getOffset(polarity, discrete_irange);
      gain   = calObj->GetFullList()->m_forceI.getGain  (polarity, discrete_irange);
   }
#if 0
   // Apply gain correction before offset, as recommended by N. Greco.
   current = (current * gain) + offset;
#else
   // Apply offset correction before gain, as recommended by Dave Leip
   current = (current + offset) * gain;
#endif

   // DAC code equation:
   // I = [+/-](4.096)*((code/65536) * 4 - vOffset)/R
   // where R is the value of the current range resistor, and the +/- is
   // determined by the polarity bit, above.  See
   // THCtl_CentralResource_Proposal.pdf for details.
   // Re-stated in the form we need here:
   // DAC code = ((I*R / 4.096) + vOffset) * (65536/4)

   // Set DAC to desired value
   double vRefVal = (polarity == positive) ? vRef : -vRef;
   double float_DACdata = (((current * resistor)/vRefVal) + vOffset) * (65536/4);
   unsigned int DACdata = static_cast<unsigned int>(static_cast<int>(round(float_DACdata))) << TH_DC_DAC_DAT_OFFSET;
   PhxWriteReg(TH_DC_DAC, slot, segment, DACdata);
   tagRead(slot,  segment, 1);

   // Wait for DAC output to settle.
   DelayManager->QueueSystemDelay(100.0E-6);
   DelayManager->WaitForSystem();

   return;
}

// This function is intended to be called only by
// SYSTEM_PR_DCV_DC_CONTROL_PHX::Write()
// Set the THCTL config register(s) for force voltage mode.
void SYSTEM_PR_DCV_DC_CONTROL_PHX::do_vsrc_internal_config(unsigned int slot, double voltage, double vrange)
{
   using namespace LTXC::THCTL::SEG2::THC;
   const unsigned int segment = 2;  // THC FPGA is in bus seg 2
   enum { ForceCurrent = 4, ForceVoltage = 0, };

   // Set force mode = "not force current."  That's equivalent to force
   // voltage mode.
   unsigned int configData =  (ForceVoltage  << TH_DC_S1CSR_CFGREQ_OFFSET) | TH_DC_S1CSR_CFGREQ_WE;
   PhxWriteReg(TH_DC_S1CSR, slot, segment, configData);

   // Poll until DAC and related circuits are not busy.
   // This will always return false when recording or running a sequence.
   bool timeout = check_thc_busy(slot);
   if (timeout) {
      return;
   }

   do_vsrc_polarity(slot, voltage);
   do_vsrc_range(slot, vrange);

}

// This function is intended to be called only by
// SYSTEM_PR_DCV_DC_CONTROL_PHX::Write()
// Set the THCTL config register(s) for force current mode.  This function
// sets the DAC to force near-zero current, but does not the set final DAC
// current value.  That's the job of do_force_current_dac().
void SYSTEM_PR_DCV_DC_CONTROL_PHX::do_isrc_internal_config(
   unsigned int slot,
   double current,
   double irange)
{
   using namespace LTXC::THCTL::SEG2::THC;
   const unsigned int segment = 2;  // THC FPGA is in bus seg 2

   if ((UTL_DataSeqManager::getInstance().IsSeqRecording()) ||
         (UTL_DataSeqManager::getInstance().IsSeqRunning()) ) {{
         using namespace std;
         ostringstream buff;
         buff << "Error:  cannot change Isrc config in a data sequence."
            << " File " << __FILE__ << " line " << __LINE__ << endl;
         COSMOS_THROW(Cosmos::RuntimeError, 
            buff.str(), "");
      }
   }

   // THCTL has 5 current ranges.  Convert caller's floating point current
   // to a discrete range.
   THCTL_I_RANGES irange_discrete = findIRangeEnum(slot, irange);

   // Read the previous modes & switch configs from hardware.
   // TODO:  Use Unison driver cache to avoid reading hardware.  For the case
   // of polarity, we must keep track of both current polarity and voltage
   // polarity, which must be opposite states for forcing current.
   enum { PolarityPositive = 0, PolarityNegative = 1, };
   enum { Irange10uA = 0, Irange100uA = 1, Irange1mA = 2, Irange10mA = 3, Irange100mA = 4, };

   unsigned int previous_force_mode = (PhxReadReg(TH_DC_S1CSR, slot, segment) &
         TH_DC_S1CSR_CFGCUR) >> TH_DC_S1CSR_CFGCUR_OFFSET ;
   unsigned int previous_irange = (PhxReadReg(TH_DC_S3CSR, slot, segment) &
         TH_DC_S3CSR_CFGCUR) >>  TH_DC_S3CSR_CFGCUR_OFFSET;
   // Previous polarity refers to the current source polarity.
   // 4 == negative, 0 == positive.
   unsigned int previous_polarity = (PhxReadReg(TH_DC_S2CSR, slot, segment) &
         TH_DC_S2CSR_CFGCUR) >>  TH_DC_S2CSR_CFGCUR_OFFSET;
   // Read the voltage source polarity
   // For voltage polarity, 1 == negative, 0 == positive. 
   unsigned int previous_voltage_polarity =
      (PhxReadReg(TH_DC_VSRC, slot, segment) &
      TH_DC_VSRC_S_VPOLARITY) >> TH_DC_VSRC_S_VPOLARITY_OFFSET;

   if (previous_polarity != 0) {
      // In the hardware, polarity == 0 means positive, and polarity == 4
      // means negative.  Here, we use "1" to mean negative, to be consistent
      // with other usage.
      previous_polarity = 1;
   }

   if (previous_voltage_polarity == previous_polarity) {
      // For forcing current, the Vforce circuit must be set to the opposite
      // polarity of the Iforce circuit.  If they are not in oppposite states,
      // then set previous_polarity to an invalid value, to force a complete
      // update of the hardware.
      previous_polarity = 99;
   }

   // Determine output current polarity.  Current polarity is always the
   // opposite of voltage polarity, per Jeff Currin.
   int current_polarity, voltage_polarity;
   if (current < 0.0) {
      current_polarity = 1;
      voltage_polarity = 0;
   }
   else {
      current_polarity = 0;
      voltage_polarity = 1;
   }

   // If previous force mode is not force current, or there has been a
   // range change, or a polarity change, start by setting the DAC to zero
   // current.  Actually, set it to the lowest stable current value.
   //
   // The general philosophy here is to change a hardware setting only if it
   // differs from the previous value.  That's not for efficiency reasons, but
   // because we want to avoid producing unnecessary glitches on the current
   // source outputs.
#if 1
   if ((previous_force_mode != ForceCurrent) ||
       (previous_irange != irange_discrete) ||
       (previous_polarity != current_polarity))
#endif
       {
      // Set DAC to zero (actually, 0.1% FS)
      do_force_current_dac(slot, 0.001 * irange, irange);

      // Set force mode = "not force current."  Current must not be forced
      // when changing relay / switch states.  We will set the mode back to
      // "force current" later, during gate_on().
      // This opens IHF_BHF, S_VHF_I, and S_VHS_I, and closes IHF_GND.
      unsigned int configData =  (ForceVoltage << TH_DC_S1CSR_CFGREQ_OFFSET) |
         TH_DC_S1CSR_CFGREQ_WE;
      PhxWriteReg(TH_DC_S1CSR, slot, segment, configData);

#if 1
      if (previous_polarity != current_polarity)
#endif
      {
         // Set VSRC internal range configuration.  The VSRC DAC drives the
         // Iforce circuits.
         configData =  (voltage_polarity == 0 ? 0 : 2);
         configData = (configData << TH_DC_S0CSR_CFGREQ_OFFSET) |
            TH_DC_S0CSR_CFGREQ_WE;
         PhxWriteReg(TH_DC_S0CSR, slot, segment, configData);
         // Poll until DAC and related circuits are not busy.
         bool timeout = check_thc_busy(slot);
         if (timeout) {
            return;
         }
         // Program DAC to 0.  Iforce = 0 is normally not allowed (even for
         // diags), but it is needed here to minimize saturation during the
         // next step, since execution time is fast.
         do_force_current_dac(slot, 0.0, irange);

         // Set the voltage source polarity
         unsigned int data = (voltage_polarity << TH_DC_VSRC_S_VPOLARITY_OFFSET);
         data = data | TH_DC_VSRC_S_VPOLARITY_WE;
         PhxWriteReg(TH_DC_VSRC, slot, segment, data);
         tagRead(slot,  segment, 100);

         // Set current source power supply polarity.
         configData =  (current_polarity == 0 ? 0 : 4);
         configData = (configData << TH_DC_S2CSR_CFGREQ_OFFSET) |
            TH_DC_S2CSR_CFGREQ_WE;
         PhxWriteReg(TH_DC_S2CSR, slot, segment, configData);
         // Poll until DAC and related circuits are not busy.
         timeout = check_thc_busy(slot);
         if (timeout) {
            return;
         }

         // Program DAC again to a stable Iforce value, 0.1% of range.  It
         // will stay here until client software (diags) call generic driver
         // function UTL_SYSTEMDIAG::ForceCurrentDAC().
         do_force_current_dac(slot, 0.001 * irange, irange);
      }   // if (previous_polarity != current_polarity)

#if 1
      if (previous_irange != irange_discrete)
#endif
      {
         // Set ISRC internal range configuration.
         // 0: 10uA Range (default Power-up State)
         // 1: 100uA Range
         // 2: 1mA Range
         // 3:  10mA Range
         // 4:  100mA Range
         // 5-7:  illegal value
         unsigned int rangeData = ((irange_discrete << TH_DC_S3CSR_CFGREQ_OFFSET) & TH_DC_S3CSR_CFGREQ) |
            (TH_DC_S3CSR_CFGREQ_WE);
         PhxWriteReg(TH_DC_S3CSR, slot, segment, rangeData);
         // Poll until DAC and related circuits are not busy.
         bool timeout = check_thc_busy(slot);
         if (timeout) {
            return;
         }
      }  // if (previous_irange != irange_discrete)

      // After all other setups are complete, set force mode = "force
      // current."
      // This closes IHF_BHF, S_VHF_I, and S_VHS_I, and opens IHF_GND.
      configData =  (ForceCurrent << TH_DC_S1CSR_CFGREQ_OFFSET) | TH_DC_S1CSR_CFGREQ_WE;
      PhxWriteReg(TH_DC_S1CSR, slot, segment, configData);
   }  // if (force_mode || irange_discrete || current_polarity)


   // Wait for relays / switches to settle.  Settling times are specified
   // in section 4 of Generic PMU for THCTL implementation doc:
   // http://pdeng.ltxc.com/projects/Phoenix/Phase_3_-_Design./
   //    Engineering/DCV/DCV_Generic_PMU_API_Specification.doc
   DelayManager->QueueSystemDelay(500.0E-6);
   DelayManager->WaitForSystem();

   // TODO:  update driver cache
   // force_mode[thctl] = ForceCurrent;
   // sdw[thctl].pending_force_current = current;

   // Poll until DAC and related circuits are not busy.
   bool timeout = check_thc_busy(slot);
   if (timeout) {
      return;
   }
}

// This function is intended to be called only by
// SYSTEM_PR_DCV_DC_CONTROL_PHX::Write()
// Set the THCTL VSRC voltage range.  The vrange also affects the polarity in
// current force mode.
void SYSTEM_PR_DCV_DC_CONTROL_PHX::do_vsrc_range(unsigned int slot, double vrange)
{
   using namespace LTXC::THCTL::SEG2::THC;
   const unsigned int segment = 2;  // THC FPGA is in bus seg 2

   // Set VSRC internal range configuration.
   // 0 == -10 to +20V compliance, -6 to +16V range
   // 1 == -10 to +10V compliance, -6 to +6V range (not used)
   // 2 == -20 to +10V compliance, -16 to +6V range
   // 3 == illegal
   unsigned int configData; 
   if (rint(vrange) == 16) {
      configData = 0;
   }
   else
   if (rint(vrange) == -16) {
      configData = 2;
   }
   else {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid voltage range requested.", NO_SITES, UTL_VOID, __FILE__, __LINE__);
   }

   configData = (configData << TH_DC_S0CSR_CFGREQ_OFFSET) | TH_DC_S0CSR_CFGREQ_WE;
   PhxWriteReg(TH_DC_S0CSR, slot, segment, configData);

   // Poll until DAC and related circuits are not busy.
   bool timeout = check_thc_busy(slot);
   if (timeout) {
      return;
   }
}

// This function is intended to be called only by
// SYSTEM_PR_DCV_DC_CONTROL_PHX::Write()
// Set the THCTL VSRC output polarity.  The vrange also affects the polarity in
// current force mode.  Polarity selection is based on requested voltage, not
// on range, to allow for forcing of "negative zero".
void SYSTEM_PR_DCV_DC_CONTROL_PHX::do_vsrc_polarity(unsigned int slot, double voltage)
{
   using namespace LTXC::THCTL::SEG2::THC;
   const unsigned int segment = 2;  // THC FPGA is in bus seg 2

   int pending_polarity;
   if (voltage < 0.0) {
      // If requested voltage is any real number less than zero, that will result
      // in negative polarity, even if the DAC value resolves to zero.  That's
      // how the user can request Vforce = -0 .
      pending_polarity = 1;
   }
   else {
      pending_polarity = 0;
   }

   unsigned int data = (pending_polarity << TH_DC_VSRC_S_VPOLARITY_OFFSET);
   data = data | TH_DC_VSRC_S_VPOLARITY_WE;
   PhxWriteReg(TH_DC_VSRC, slot, segment, data);
   tagRead(slot,  segment, 100);

}

// This function is intended to be called only by
// SYSTEM_PR_DCV_DC_CONTROL_PHX::Write()
// Open or close the relays / switches used to force voltage onto the
// backplane cal bus.
void SYSTEM_PR_DCV_DC_CONTROL_PHX::do_vsrc_relays(unsigned int slot,
      bool state)
{
   using namespace LTXC::THCTL::SEG2::THC;
   const unsigned int segment = 2;  // THC FPGA is in bus seg 2

   // The masks below are used to change the VSRC switch configuration to one
   // of two legal states.  When Hi-force and Hi-sense are connected to the
   // backplane cal bus, the internal Hi-force to Hi-sense switch must be
   // open.  Conversely, when the VSRC is disconnected from the cal bus, then
   // VHS-VHF must be closed.  The VSRC must always have feedback in the sense
   // loop.
   // In order to make sure that happens, we will write to the S4CSR register
   // with a single write transactions.  Changing relay states one at a time,
   // in a loop, won't suffice in this case.

#if 0
                                // VHF-BHF    VHS-BHS  VHS-VHF
   unsigned int S4CSR_closed_mask = 0x30000 | 0xC000 | 0x2000;
   unsigned int S4CSR_open_mask   = 0x20000 | 0x8000 | 0x3000;
#else
                                // VHF-BHF    VHS-VHF  VHS-VHF
   unsigned int S4CSR_closed_mask = 0x30000 | 0x3000 | 0x2000;
   unsigned int S4CSR_open_mask   = 0x20000 | 0x2000 | 0x3000;
#endif

   // Here's a list of all the switches involved with forcing voltage onto the
   // backplane cal bus.
   static std::string relayNames[] = {
      // "VHS_BHS_N",
      // "VHF_BHF",
      //"R_VLF_BLF",
      //"O_VLS_BLS_N",
      //"VHS_VHF_N",
      "O_VLS_VLF_N",
      "R_VLF_BLF",
      "R_VLF_GND",
   };
   const unsigned int NUM_RELAY_NAMES = sizeof(relayNames) / sizeof(relayNames[0]);

   if (state == true) {  // true = close the relay
      PhxWriteReg(TH_DC_S4CSR, slot, segment, S4CSR_closed_mask);
      for (unsigned int i=0; i<NUM_RELAY_NAMES; i++) {
         SYSTEM_DCV_RELAY_STRUCT relayStruct(slot, relayNames[i], true);
         g_relayProp->Write(relayStruct);
      }
   }
   else {  // false = open the relay
      PhxWriteReg(TH_DC_S4CSR, slot, segment, S4CSR_open_mask);
      for (unsigned int i=0; i<NUM_RELAY_NAMES; i++) {
         SYSTEM_DCV_RELAY_STRUCT relayStruct(slot, relayNames[i], false);
         g_relayProp->Write(relayStruct);
      }
   }
}


// This function is intended to be called only by
// SYSTEM_PR_DCV_DC_CONTROL_PHX::Write()
// Open or close the relays / switches used to force current onto the
// backplane cal bus.
void SYSTEM_PR_DCV_DC_CONTROL_PHX::do_isrc_relays(unsigned int slot,
      bool state)
{
   // Here's a list of all the switches involved with forcing voltage onto the
   // backplane cal bus.
   static std::string relayNames[] = {
      "IHF_BHF",
#if 1
      "O_IHG_BHG_N",
#endif
   };
   const unsigned int NUM_RELAY_NAMES = sizeof(relayNames) / sizeof(relayNames[0]);

   if (state == true) {  // true = close the relay
      for (unsigned int i=0; i<NUM_RELAY_NAMES; i++) {
         SYSTEM_DCV_RELAY_STRUCT relayStruct(slot, relayNames[i], true);
         g_relayProp->Write(relayStruct);
      }
   }
   else {  // false = open the relay
      for (unsigned int i=0; i<NUM_RELAY_NAMES; i++) {
         SYSTEM_DCV_RELAY_STRUCT relayStruct(slot, relayNames[i], false);
         g_relayProp->Write(relayStruct);
      }
   }
}

// This function is intended to be called only by
// SYSTEM_PR_DCV_DC_CONTROL_PHX::Write()
// Open or close the relays / switches used to connect the diag voltmeter to
// the backplane cal bus.
void SYSTEM_PR_DCV_DC_CONTROL_PHX::do_vmeas_relays(unsigned int slot,
      bool state)
{
   // Here's a list of all the switches needed to connect the diag voltmeter.
   static std::string relayNames[] = {
      "O_MHF_BHF_N",
      "O_MLF_BLF_N",
   };
   const unsigned int NUM_RELAY_NAMES = sizeof(relayNames) / sizeof(relayNames[0]);

   if (state == true) {  // true = close the relay
      for (unsigned int i=0; i<NUM_RELAY_NAMES; i++) {
         SYSTEM_DCV_RELAY_STRUCT relayStruct(slot, relayNames[i], true);
         g_relayProp->Write(relayStruct);
      }
   }
   else {  // false = open the relay
      for (unsigned int i=0; i<NUM_RELAY_NAMES; i++) {
         SYSTEM_DCV_RELAY_STRUCT relayStruct(slot, relayNames[i], false);
         g_relayProp->Write(relayStruct);
      }
   }
}


// Implement THCTL DC Subsystem controls (force voltage, force current etc.).
void SYSTEM_PR_DCV_DC_CONTROL_PHX::Write(UTL_GENERIC_STRUCT const &Value)
{
	SYSTEM_DCV_DC_CONTROL_STRUCT const &v = static_cast<SYSTEM_DCV_DC_CONTROL_STRUCT const &> (Value);
	SYSTEM_DCV_DC_CONTROL_STRUCT &value = const_cast<SYSTEM_DCV_DC_CONTROL_STRUCT &> (v);
   using namespace LTXC::THCTL::SEG2::THC;
   const unsigned int segment = 2;  // THC FPGA is in bus seg 2
   int slot = value.getSlot();

   switch (value.getMode()) {
   case SYSTEM_DCV_FORCE_VSRC_DAC:
      do_force_voltage_dac(slot, value.getVoltage());
      break;
   case SYSTEM_DCV_FORCE_ISRC_DAC:
      do_force_current_dac(slot, value.getCurrent(),
         value.getIrange());
      break;
   case SYSTEM_DCV_FORCE_VSRC_INTERNAL_CONFIG:
      do_vsrc_internal_config(slot, value.getVoltage(), value.getVrange());
      break;
   case SYSTEM_DCV_FORCE_VSRC_RANGE:
      do_vsrc_range(slot, value.getVrange());
      break;
   case SYSTEM_DCV_FORCE_VSRC_POLARITY:
      do_vsrc_polarity(slot, value.getVoltage());
      break;
   case SYSTEM_DCV_FORCE_VSRC_SET_RELAYS:
      do_vsrc_relays(slot, value.getRelayState());
      break;
   case SYSTEM_DCV_FORCE_ISRC_SET_RELAYS:
      do_isrc_relays(slot, value.getRelayState());
      break;
   case SYSTEM_DCV_VMEASURE_SET_RELAYS:
      do_vmeas_relays(slot, value.getRelayState());
      break;
   case SYSTEM_DCV_FORCE_ISRC_INTERNAL_CONFIG:
      do_isrc_internal_config(slot, value.getCurrent(), value.getIrange());
      break;

   case SYSTEM_DCV_FORCE_VOLTAGE:
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Force Voltage not yet implemented", NO_SITES, UTL_VOID, __FILE__, __LINE__);
      break;
   case SYSTEM_DCV_FORCE_CURRENT:
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Force Current not yet implemented", NO_SITES, UTL_VOID, __FILE__, __LINE__);
      break;
   case SYSTEM_DCV_MEASURE_VOLTAGE:
      // This has been replaced by physical driver property SYSTEM_PR_DCV_VMEASURE_PHX.
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Measure Voltage not yet implemented", NO_SITES, UTL_VOID, __FILE__, __LINE__);
      break;
   case SYSTEM_DCV_MEASURE_CURRENT:
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Measure current mode not supported by THCTL.", NO_SITES, UTL_VOID, __FILE__, __LINE__);
      break;
   }

}


void SYSTEM_PR_DCV_INSTRUMENT_INFO_PHX::Read(UTL_GENERIC_STRUCT &Value)
{
	SYSTEM_DCV_INSTRUMENT_INFO_STRUCT &value = static_cast<SYSTEM_DCV_INSTRUMENT_INFO_STRUCT &> (Value);

   std::string name = getInstrumentNameForSlot(value.getSlot());
   value.setName(name);
   std::string partNum = getInstrumentPartNumber(value.getSlot());
   value.setPartNum(partNum);
   std::string serialNum = getInstrumentSerialNumber(value.getSlot());
   value.setSerialNum(serialNum);
}

void SYSTEM_PR_DCV_NOMINAL_CAL_PHX::Read(UTL_GENERIC_STRUCT &Value)
{
	SYSTEM_DCV_NOMINAL_CAL_STRUCT &value = static_cast<SYSTEM_DCV_NOMINAL_CAL_STRUCT &> (Value);
   unsigned int slot = value.getSlot();
   bool usingNominalCalValues = false;

   if (nominalCalValuesMap.find(slot) == nominalCalValuesMap.end()) {
      // If slot is not in the map, then there has been no previous call to
      // useNominalCalValues, nor useActualCalValues.  Default driver behavior
      // is to use cal values when available, so return "false".
      value.setNominal(false);
   }
   else {
      // Slot was found in the map, so the diag user has made a previous
      // selection.  Return that value.
      usingNominalCalValues = nominalCalValuesMap.find(slot)->second;
      value.setNominal(usingNominalCalValues);
   }
}

void SYSTEM_PR_DCV_NOMINAL_CAL_PHX::Write(UTL_GENERIC_STRUCT const &Value)
{
	SYSTEM_DCV_NOMINAL_CAL_STRUCT const &value = static_cast<SYSTEM_DCV_NOMINAL_CAL_STRUCT const &> (Value);
   unsigned int slot = value.getSlot();
   bool useNominal   = value.getNominal();

   // No parameter checking is provided for slot.  If "slot" does not already
   // exist in the map, this will add it, even if it's not a legal tester
   // slot.
   nominalCalValuesMap[slot] = useNominal;
}


void SYSTEM_PR_DCV_IS_CALIBRATED_PHX::Read(UTL_GENERIC_STRUCT &Value)
{
	SYSTEM_DCV_IS_CALIBRATED_STRUCT &value = static_cast<SYSTEM_DCV_IS_CALIBRATED_STRUCT &> (Value);
   unsigned int slot = value.getSlot();
   bool calibrated = false;
   ThctlBoardCalData *calObj = ThctlBoardCalData::GetCalObject(slot, false);
   UTL_PROPERTY_MANAGER* propMgr = SystemPropertyManager;

   if (calObj) {
      calibrated = calObj->isCalibrated(slot);
   }
   if ( propMgr->GetSimulation() ) {
      // In simulation, the system PMU is always calibrated.  This allows
      // diags using the PMU to proceed with their (simulated) execution.
      calibrated = true;
   }

   value.setCalibrated(calibrated);
}


void SYSTEM_PR_DCV_VMEASURE_PHX::Read(UTL_GENERIC_STRUCT &Value)
{
	SYSTEM_DCV_VMEASURE_STRUCT &value = static_cast<SYSTEM_DCV_VMEASURE_STRUCT &> (Value);
   unsigned int slot = value.getSlot();
   using namespace LTXC::THCTL::SEG2::THC;
   const unsigned int segment = 2;  // THC FPGA is in bus seg 2


   // 1.  If not using nominal cal, then get cal values from cal object.
	SYSTEM_DCV_NOMINAL_CAL_STRUCT nominalStruct(slot, false); 
   g_nominalProp -> Read(nominalStruct);
   bool useNominalCalValues = nominalStruct.getNominal();

   double offset = 0.0;
   double gain   = 1.0;
   if (! useNominalCalValues) {
      ThctlBoardCalData *calObj = ThctlBoardCalData::GetCalObject(slot, false);

      offset = calObj->GetFullList()->m_measureV.getOffset();
      gain   = calObj->GetFullList()->m_measureV.getGain  ();
   }

   // 2.  Make measurement.

   // There is no checking here to make sure that the switch configuration 
   // is correct for voltage measure.  That should be done by the DCV generic
   // PMU software.

   // Set ADC configuration:  +/- 10V range
   unsigned int data = (3 << TH_DC_ADC_RNG_OFFSET) | TH_DC_ADC_RNG_WE;
   // Set ADC configuration:  power on
   data |= (0 << TH_DC_ADC_PD_OFFSET) | TH_DC_ADC_PD_WE;
   // Set ADC configuration:  one's comp (straight binary) output data
   data |= (1 << TH_DC_ADC_BIN_OFFSET) | TH_DC_ADC_BIN_WE;
   // Enable loading of ADC config register with the new data.
   data |= (1 << TH_DC_ADC_STRT_OFFSET) | TH_DC_ADC_STRT_WE;

   // Write new config data to ADC control register.
   // 2012-05-02 Adam said that it is okay to combine all three writes into
   // one register write.  The THC FPGA will sequence them in the proper
   // order, and hold the busy bit(s) high the whole time.
   PhxWriteReg(TH_DC_ADC, slot, segment, data);
   // Initiate internal ADC configuration update (this bit is self-clearing).
   data = (1 << TH_DC_ADC_CFG_OFFSET) | TH_DC_ADC_CFG_WE;
   PhxWriteReg(TH_DC_ADC, slot, segment, data);

   // wait for busy bit to turn off.
   bool timeout = check_thc_busy(slot);
   if (timeout) {
      return;
   }

   // Start ADC conversion, and wait for busy bit again.
   PhxWriteReg(TH_DC_ADC, slot, segment, (1 << TH_DC_ADC_CVT_OFFSET));
   timeout = check_thc_busy(slot);
   if (timeout) {
      return;
   }

   // ADC code equation
   // V = 10 * ((code/65536) * 2 - 1) * 1.0226
   // where 'code' is the straight-binary data from the ADC.
   // See THCtl_CentralResource_Proposal.pdf for details.

   // Read raw ADC data, and convert to floating point, in range -10 to +10V.
   unsigned int adcData = PhxReadReg(TH_DC_ADC, slot, segment);
   adcData &= 0x0000FFFF;
   double result = 0.0;
   result = THCTL_MAX_ADC_VOLTAGE * ((1.0 * adcData / THCTL_NUM_ADC_VALUES) * 2 - 1)
         * (1.0 / THCTL_ADC_GAIN);
   // Apply gain correction before offset, as recommended by N. Greco.
   result = (result * gain) + offset;
   value.setVmeas(result);

	return;

}


namespace {
	// This array is used for storing the data captured during sequence
	// execution.  The array must be defined (allocated) during MEASURE_SETUP,
	// so the data sequencer can record the addresses of the array elements.
	// During sequence execution, the data will be stored in the sequencer
	// Mfifo.  During WaitForSequencer() or AbortSequencer(), the data will be
	// copied from the Fifo to the array (at most once).  In case of a timeout,
	// the data will not be copied.  If neither WaitForSequencer() nor
	// AbortSequencer() are called, then no data will be copied.
	unsigned int *measure_results = 0;
}

// Make the hdw setups for an ADC measurement, and trigger the measurement.
// This includes setting up the CPI data sequencer for capturing multiple
// samples in real-time.
void SYSTEM_PR_DCV_MEASURE_SETUP_PHX::Write(UTL_GENERIC_STRUCT const &Value)
{
	SYSTEM_DCV_VMEASURE_STRUCT const &value = static_cast<SYSTEM_DCV_VMEASURE_STRUCT const &> (Value);
	unsigned int slot = value.getSlot();
	using namespace LTXC::THCTL::SEG2::THC;
	const unsigned int segment = 2;  // THC FPGA is in bus seg 2
	UTL_DELAY_MANAGER *delayMgr = UTL_DELAY_MANAGER::GetDelayManager();

	using namespace LTXC;
	using namespace LTXC::THCTL::SEG2::THC;

	Core::RegisterBus& regBus = GetRegBus(slot, segment);
	// Obtain the hardware context for the current thread.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	// Create a register object tied to the hardware context.
	Core::Register &reg(hwc.getRegister());
	// Tie the register obj to the Register bus for this THCTL.
	reg.setRegisterBus(regBus);

	// Allocate the samples array.  SYSTEM_PR_DCV_READ_MEASURED_PHX is responsible for freeing
	// (deleting) the array.
	measure_results = new unsigned int[value.m_num_samples];
	if (measure_results == 0) {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unable to allocate memory in SYSTEM_PR_DCV_MEASURE_SETUP_PHX::Write.", NO_SITES, UTL_VOID, __FILE__, __LINE__);
			return;
	}
	// Initialize the array.
	for (unsigned int i=0; i < value.m_num_samples; i++) {
		measure_results[i] = 0;
	}

	for (unsigned int i=0; i < value.m_num_samples; i++) {
		// 1.  Set ADC configuration and make measurement.

		// There is no checking here to make sure that the switch configuration 
		// is correct for voltage measure.  That should be done by the diag, before
		// initiating a measurement.

		// Set ADC configuration:  +/- 10V range
		unsigned int data = (3 << TH_DC_ADC_RNG_OFFSET) | TH_DC_ADC_RNG_WE;
		// Set ADC configuration:  power on
		data |= (0 << TH_DC_ADC_PD_OFFSET) | TH_DC_ADC_PD_WE;
		// Set ADC configuration:  one's comp (straight binary) output data
		data |= (1 << TH_DC_ADC_BIN_OFFSET) | TH_DC_ADC_BIN_WE;
		// Enable loading of ADC config register with the new data.
		data |= (1 << TH_DC_ADC_STRT_OFFSET) | TH_DC_ADC_STRT_WE;
		// Initiate internal ADC configuration update (this bit is self-clearing).
		data |= (1 << TH_DC_ADC_CFG_OFFSET) | TH_DC_ADC_CFG_WE;
		// Start ADC conversion, and wait for busy bit again.
		data |= (1 << TH_DC_ADC_CVT_OFFSET);

		// 2012-05-02 Adam said that it is okay to combine all three writes into
		// one register write.  The THC FPGA will sequence them in the proper
		// order, and hold the busy bit(s) high the whole time.
		PhxWriteReg(TH_DC_ADC, slot, segment, data);

		// 2.  Wait for sample period to elapse.  This wait interval is tuned to
		// produce the correct interval in the CPId data sequencer.  The sample
		// period is not guaranteed when running outside a sequence.
		// This approach (a tag) inserts a hardware-controlled delay in the
		// sequence.  First convert the user sample period to an integer timer
		// value, in microseconds.  A constant is applied to adjust for sequencer
		// overhead required when inserting a delay.
		double per = (value.m_sample_period - 3.85E-6);

		// Convert period to integer microseconds.
		unsigned int timeout = static_cast<unsigned int>(static_cast<int>(per * 1.0E+6));
		Core::HwStatus::TagPtr tag = reg.getTag(timeout);
		reg.waitForTag(tag);

		// Wait for busy bit to turn off.  If the sample period is short, it's
		// possible that the ADC conversion may not finish before the next sample
		// period starts.  In that case, this will force the sample period to be
		// extended.
		// If recording or running a data sequence, timeout will always = false.
#if 0
		// TODO:  Status polling is disabled during initial debug of ADC
		// sampling.
		bool timeout = check_thc_busy(slot);
		if (timeout) {
			return;
		}
#endif

		// 3.  Copy the ADC data to the CPId data FIFO.
		// In a sequence, this will do a posted read (i.e. store the data in the
		// sequencer FIFO).  Outside of a sequence, it will read the register
		// immediately.
		reg.postRead(THCTL::SEG2::THC::TH_DC_ADC, measure_results[i]);

	}  // for i

	return;

}

// Read back the captured measurement data from the CPI data sequencer FIFO.
// This also supports reading back multiple samples.
// This is intended to be called after after a call to
// SYSTEM_PR_DCV_MEASURE_SETUP_PHX::Write(), and should not be called while
// the data sequencer is recording / running.
void SYSTEM_PR_DCV_READ_MEASURED_PHX::Read(UTL_GENERIC_STRUCT &Value)
{
	SYSTEM_DCV_VMEASURE_STRUCT &value = static_cast<SYSTEM_DCV_VMEASURE_STRUCT &> (Value);
	unsigned int slot = value.getSlot();
	using namespace LTXC::THCTL::SEG2::THC;
	const unsigned int segment = 2;  // THC FPGA is in bus seg 2

	using namespace LTXC;
	using namespace LTXC::THCTL::SEG2::THC;

	Core::RegisterBus& regBus = GetRegBus(slot, segment);
	// Obtain the hardware context for the current thread.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	// Create a register object tied to the hardware context.
	Core::Register &reg(hwc.getRegister());
	// Tie the register obj to the Register bus for this THCTL.
	reg.setRegisterBus(regBus);

	// 1.  If not using nominal cal, then get cal values from cal object.
	SYSTEM_DCV_NOMINAL_CAL_STRUCT nominalStruct(slot, false); 
	g_nominalProp -> Read(nominalStruct);
	bool useNominalCalValues = nominalStruct.getNominal();

	double offset = 0.0;
	double gain   = 1.0;
	if (! useNominalCalValues) {
		ThctlBoardCalData *calObj = ThctlBoardCalData::GetCalObject(slot, false);

		offset = calObj->GetFullList()->m_measureV.getOffset();
		gain   = calObj->GetFullList()->m_measureV.getGain  ();
	}

	if (measure_results == 0) {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
			"Result array is empty in SYSTEM_PR_DCV_READ_MEASURED_PHX::Read.",
			NO_SITES, UTL_VOID, __FILE__, __LINE__);
			// Since measure_results == 0, there's no need to delete the array
			// before returning.
			return;
	}

	for (unsigned int i=0; i < value.m_num_samples; i++) {
		// Read raw ADC measurement data.  The actual measurements have already
		// taken place (see property SYSTEM_PR_DCV_MEASURE_SETUP_PHX), so there's
		// no need to do another register read here.
		unsigned int adcData = measure_results[i];

		// Convert ADC data to floating point, in range -10 to +10V.
		adcData &= 0x0000FFFF;
		double result = 0.0;
		// ADC code equation
		// See comments in SYSTEM_PR_DCV_VMEASURE_PHX::Read() or
		// see THCtl_CentralResource_Proposal.pdf for further details.
		result = THCTL_MAX_ADC_VOLTAGE * ((1.0 * adcData / THCTL_NUM_ADC_VALUES) * 2 - 1)
			* (1.0 / THCTL_ADC_GAIN);
		// Apply gain correction before offset, as recommended by N. Greco.
		result = (result * gain) + offset;
		value.m_vmeas_samples.push_back(result);
	}

	delete [] measure_results;
	measure_results = 0;

	return;
}

// Return the calibration data structure (object) for a specific instrument.
// This function currently supports only the THCTL cal data object.  As
// support for other instruments is added, additional cases in the 'if' stmt
// can be added below, and the appropriate instrument-specific code can be
// called based on the instrument name.
void SYSTEM_PR_DCV_CAL_OBJECT_PHX::Read(UTL_GENERIC_STRUCT &Value)
{
	SYSTEM_DCV_CAL_OBJECT_STRUCT &value = static_cast<SYSTEM_DCV_CAL_OBJECT_STRUCT &> (Value);
	unsigned int slot = value.m_slot;

	// Check for valid THCTL slot.
        if (LTXC::Core::Resource("_PHX_THCTL").constructMask(false)[slot]) {
		value.m_cal_object = ThctlBoardCalData::GetCalObject(value.m_slot, value.m_is_calibration);
	}
	else {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
			"GetCalObject:  No cal data available for the requested slot.",
			NO_SITES, UnsignedS(value.m_slot), __FILE__, __LINE__);
			return;
	}

	return;
}

namespace {
  char const UTL_PHX_HWTYPE_THCTL[] = "PHX_THCTL";
  char const UTL_PHX_HWTYPE_THCTL3[] = "PHX_THCTL3";
  char const IU_NAME_THCTL[] = "thctl";
  char const IU_NAME_THCTL3[] = "thctl3";
}

int SYSTEM_PHX_DRIVER::hwTypeTHCTL = UTL_INVALID_HARDWARE_TYPE;

// **************************************************************************** 
// Register the common properites between the Vtap and the Thctl
void SYSTEM_PHX_DRIVER::InitializeDiags( void )
{
    RegisterProperty(new SYSTEM_PR_DCV_REG_ACCESS_PHX());
    RegisterProperty(new SYSTEM_PR_DCV_EXEC_TEST_PHX());
    RegisterProperty( new SYSTEM_PR_DCV_INSTRUMENT_INFO_PHX());

    // Register properties implemented in dmd_dcv_task.cpp
    RegisterProperty(new SYSTEM_PR_DCV_DMD_TASK_DMD());

    // Register properties implemented in xseries_dcv_task.cpp
    RegisterProperty(new SYSTEM_PR_DCV_XS_MS_TASK_XS());
    RegisterProperty(new SYSTEM_PR_DCV_HSIO_TASK_XS());

    UTL_DRIVER_MANAGER *const dvrMgr(UTL_DRIVER_MANAGER::GetDriverManager());
    RegisterProperty(new SYSTEM_PR_DCV_LOAD_DIAMOND_RESOURCE_PHX(
      dvrMgr->GetPropertyManager("digital"),
      dvrMgr->GetPropertyManager("dsp"),
      dvrMgr->GetPropertyManager("vi")));

    RegisterProperty(new SYSTEM_PR_DCV_LOAD_CAL_PHX(
      dvrMgr->GetPropertyManager("digital"),
      dvrMgr->GetPropertyManager("vi")));

}

void SYSTEM_PHX_DRIVER::InitializeDiagsThctl( void )
{
  // Make sure you only register diag properties in the physical driver when
  // the diag generic driver is loaded (registration will fail if the apps
  // driver is loaded instead). 
    // Add THCTL pseudo pin
    if (UTL_DRIVER_MANAGER::IsUDSProgram()) {
      hwTypeTHCTL = RegisterHardwareType(UTL_PHX_HWTYPE_THCTL);
      UTL_RESOURCE_DESCRIPTOR *rsrc = new UTL_RESOURCE_DESCRIPTOR(UTL_PHX_HWTYPE_THCTL, 1, 1, 1, EVc_AnalogPin, UTL::PINTYPE_RESOURCE_PIN);
	  rsrc->SetPrefix( "THCTL" );

	  UTL_RESOURCE_BOARD_INFO	boardInfo;
		boardInfo.HardwareType 	= hwTypeTHCTL;
		boardInfo.BoardName	 	= IU_NAME_THCTL;
		boardInfo.PartNumber	= "974-1297";
		boardInfo.Revision	 	= "";
		boardInfo.MinVariation	= 0;
		boardInfo.MaxVariation	= 255;
		rsrc->AddHardwareType( hwTypeTHCTL, boardInfo );

		boardInfo.PartNumber	= "979-1297";
		rsrc->AddHardwareType( hwTypeTHCTL, boardInfo );

		boardInfo.BoardName	 	= IU_NAME_THCTL3;
		boardInfo.PartNumber	= "974-1784";
		rsrc->AddHardwareType( hwTypeTHCTL, boardInfo );

                RegisterResource(rsrc);
    }

    initializeRegisterNames();

    // The relay property is handled differently, because other property
    // classes call the relay property functions via a global ptr.
    RegisterProperty(new SYSTEM_PR_DCV_FAN_SPEED_PHX()); //thctl reg
    RegisterProperty(new SYSTEM_PR_DCV_FAN_SERVO_PHX()); //thctl reg
    RegisterProperty(new SYSTEM_PR_DCV_FAN_SPEED_LOW_LIMIT_PHX()); //thctl reg
    RegisterProperty(new SYSTEM_PR_DCV_CHECK_STATUS_PHX());//thctl reg
    RegisterProperty(new SYSTEM_PR_DCV_TEMP_SENSOR_PHX()); //thctl reg
    RegisterProperty( g_relayProp = new SYSTEM_PR_DCV_RELAY_CTRL_PHX() ); //thctl reg
    RegisterProperty(new SYSTEM_PR_DCV_EVENT_TEST_PHX());//thctl reg
    RegisterProperty(new SYSTEM_PR_DCV_REF_RESISTOR_PHX());//thctl reg
    RegisterProperty(new SYSTEM_PR_DCV_DC_INIT_PHX());//thctl reg
    RegisterProperty(new SYSTEM_PR_DCV_DC_CONTROL_PHX());//thctl reg
    RegisterProperty( g_nominalProp = new SYSTEM_PR_DCV_NOMINAL_CAL_PHX()); //Cal info
    RegisterProperty(new SYSTEM_PR_DCV_IS_CALIBRATED_PHX());//thctl calobject
    RegisterProperty( new SYSTEM_PR_DCV_VMEASURE_PHX());//thctl reg
    RegisterProperty( new SYSTEM_PR_DCV_MEASURE_SETUP_PHX());//thctl reg
    RegisterProperty( new SYSTEM_PR_DCV_READ_MEASURED_PHX());//thctl reg
    RegisterProperty( new SYSTEM_PR_DCV_CAL_OBJECT_PHX());//thctl calobject
}
