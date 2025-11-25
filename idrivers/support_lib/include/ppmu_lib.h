#ifndef _PPMU_LIB_H_
#define _PPMU_LIB_H_

#include "UnisonDriver.h"
#include <dev/UTLDigitalSupport.h>
#include "XS_Utilities.h"

void debugdump(const IntM1D data);
void debugdump(const FloatM1D data);
void debugdump(const IntS1D data);
void debugdump(const utl_IPinML pins);

// Contains information about the constants for a ppmu current range.
class PPMU_IRANGE_CONSTANTS {
  public:
    PPMU_IRANGE_CONSTANTS(double irange, int irange_bits, double iforce_delay, double imeas_delay)
      : ppmu_IRANGE(irange), ppmu_IRANGE_BITS(irange_bits), ppmu_IFORCE_DELAY(iforce_delay), ppmu_IMEAS_DELAY(imeas_delay) {}
    const double ppmu_IRANGE;
    const int    ppmu_IRANGE_BITS;
    const double ppmu_IFORCE_DELAY;
    const double ppmu_IMEAS_DELAY;
};

// Define a list of constants for ppmu current ranges.
typedef std::vector<PPMU_IRANGE_CONSTANTS*> PPMU_IRANGE_CONSTANTS_LIST;

// Define an iterator on the list of constants for ppmu current ranges.
typedef PPMU_IRANGE_CONSTANTS_LIST::iterator PPMU_IRANGE_CONSTANTS_LIST_ITR;

// Contains information about the instrument the driver will instantiated with.
// All of the varieties of specifications relevant to the ppmu for all platforms are contained in this struct
// An object of this type is passed to the constructor of the xx_PPMU_DRIVER base class (e.g. XS_PPMU_DRIVER)
struct PPMU_CONSTANTS {
  const char    *ppmu_NAME;
  const	char	*ppmu_GENERIC_NAME;
  const	char	*ppmu_VERSION;
  
  const double	 ppmu_MAX_VFORCE;
  const double	 ppmu_MIN_VFORCE;
  
  const double	 ppmu_MAX_VRANGE;
  const double	 ppmu_MIN_VRANGE;
  
  const double	 ppmu_MAX_VMEAS;
  const double	 ppmu_MIN_VMEAS;
  
  const double	 ppmu_MAX_VCLAMP_HI;
  const double	 ppmu_MIN_VCLAMP_HI;
  const double   ppmu_MAX_VCLAMP_LO;
  const double   ppmu_MIN_VCLAMP_LO;
  const double	 ppmu_VCLAMP_DIFF_MIN;
  
  const double	 ppmu_MAX_IFORCE; 
  const double	 ppmu_MIN_IFORCE;
  
  const double	 ppmu_MAX_IRANGE;
  const double	 ppmu_MIN_IRANGE;
  const double   ppmu_DEFAULT_IRANGE;
  
  const double	 ppmu_MAX_IMEAS;
  const double	 ppmu_MIN_IMEAS;
  
  const double	 ppmu_MAX_ICLAMP;
  const double	 ppmu_MIN_ICLAMP;
  const double	 ppmu_ICLAMP_DIFF_MIN;

  PPMU_IRANGE_CONSTANTS_LIST ppmu_IRANGE_CONSTANTS_LIST;

  
  PPMU_CONSTANTS(const char *PPMU_NAME, const char *PPMU_GENERIC_NAME, const char *PPMU_VERSION,
                 double PPMU_MAX_VFORCE, double PPMU_MIN_VFORCE,
                 double PPMU_MAX_VRANGE, double PPMU_MIN_VRANGE,
                 double PPMU_MAX_VMEAS,  double PPMU_MIN_VMEAS,
                 double PPMU_MAX_VCLAMP_HI, double PPMU_MIN_VCLAMP_HI,
                 double PPMU_MAX_VCLAMP_LO, double PPMU_MIN_VCLAMP_LO,
                 double PPMU_VCLAMP_DIFF_MIN,
                 double PPMU_MAX_IFORCE, double PPMU_MIN_IFORCE,
                 double PPMU_MAX_IRANGE, double PPMU_MIN_IRANGE, double PPMU_DEFAULT_IRANGE,
                 double PPMU_MAX_IMEAS,  double PPMU_MIN_IMEAS,
                 double PPMU_MAX_ICLAMP, double PPMU_MIN_ICLAMP, double PPMU_ICLAMP_DIFF_MIN)

         : ppmu_NAME(PPMU_NAME), ppmu_GENERIC_NAME(PPMU_GENERIC_NAME), ppmu_VERSION(PPMU_VERSION),
           ppmu_MAX_VFORCE(PPMU_MAX_VFORCE), ppmu_MIN_VFORCE(PPMU_MIN_VFORCE),
           ppmu_MAX_VRANGE(PPMU_MAX_VRANGE), ppmu_MIN_VRANGE(PPMU_MIN_VRANGE),
           ppmu_MAX_VMEAS(PPMU_MAX_VMEAS), ppmu_MIN_VMEAS(PPMU_MIN_VMEAS),
           ppmu_MAX_VCLAMP_HI(PPMU_MAX_VCLAMP_HI), ppmu_MIN_VCLAMP_HI(PPMU_MIN_VCLAMP_HI),
           ppmu_MAX_VCLAMP_LO(PPMU_MAX_VCLAMP_LO), ppmu_MIN_VCLAMP_LO(PPMU_MIN_VCLAMP_LO),
           ppmu_VCLAMP_DIFF_MIN(PPMU_VCLAMP_DIFF_MIN),
           ppmu_MAX_IFORCE(PPMU_MAX_IFORCE), ppmu_MIN_IFORCE(PPMU_MIN_IFORCE),
           ppmu_MAX_IRANGE(PPMU_MAX_IRANGE), ppmu_MIN_IRANGE(PPMU_MIN_IRANGE),  ppmu_DEFAULT_IRANGE(PPMU_DEFAULT_IRANGE),
           ppmu_MAX_IMEAS(PPMU_MAX_IMEAS), ppmu_MIN_IMEAS(PPMU_MIN_IMEAS),
           ppmu_MAX_ICLAMP(PPMU_MAX_ICLAMP), ppmu_MIN_ICLAMP(PPMU_MIN_ICLAMP), ppmu_ICLAMP_DIFF_MIN(PPMU_ICLAMP_DIFF_MIN),
           ppmu_IRANGE_CONSTANTS_LIST() {}

  ~PPMU_CONSTANTS()
  {
    for (auto it = ppmu_IRANGE_CONSTANTS_LIST.begin(); it != ppmu_IRANGE_CONSTANTS_LIST.end(); ++it)
      delete *it;
  }

  //
  // Return the IRangeConstants for the best fit current range to the
  // specified range value.
  //
  const PPMU_IRANGE_CONSTANTS* getIrangeConstants(double currentValue) {
      PPMU_IRANGE_CONSTANTS_LIST_ITR rangeIter;
      PPMU_IRANGE_CONSTANTS* IrangeConstants;

      double IrangeValue = fabs(currentValue); // use the absolute value for comparison

      for (rangeIter = ppmu_IRANGE_CONSTANTS_LIST.begin(); rangeIter != ppmu_IRANGE_CONSTANTS_LIST.end(); rangeIter++) {
          IrangeConstants = *rangeIter;

          // Make sure delay defaults to delay for highest range if IrangeValue exceeds highest range.
          if (IrangeValue <= IrangeConstants->ppmu_IRANGE) break; // Return delay for proper range
      }

      return(IrangeConstants);
  }

};

// The list of all properties which the PPMU needs to implement along with their base class
// When initialize is called on xx_PPMU_DRIVER base class e.g. XS_PPMU_DRIVER, the objects which implement each property
// for all instrument types are created and added to this struct.
// The instrument driver, e.g. FX1_PPMU_DRIVER, has the option to use this standard implementation of
// the property, or create its own (if the standard implementation can't do the job).
struct PPMU_PROPERTIES {
  UTL_PROPERTY_ENUM_PM1D<VI_CONFIG_MODE>        *common_ppmu_CONFIG_MODE;
  UTL_PROPERTY_FLOAT_PM1D                       *common_ppmu_CONFIG_V;
  UTL_PROPERTY_FLOAT_PM1D                       *common_ppmu_CONFIG_I;
  UTL_PROPERTY_FLOAT_S                          *common_ppmu_TIMEOUT;
  UTL_PROPERTY_INT_PINML                        *common_ppmu_DEFAULT_BANDWIDTH;
  UTL_PROPERTY_ENUM_PM1D<UTL::VI_ACCURACY_MODE> *common_ppmu_ACCURACY;
  UTL_PROPERTY_FLOAT_PM1D                       *common_ppmu_VRAIL_MAX;
  UTL_PROPERTY_FLOAT_PM1D                       *common_ppmu_VRAIL_MIN;
  UTL_PROPERTY_STRUCT_PINML                     *common_ppmu_RAILSV_SETUP;
  UTL_PROPERTY_BOOL_PM1D                        *common_ppmu_WAIT;
  UTL_PROPERTY_BOOL_PM1D                        *common_ppmu_WAIT_FOR_CHARGE;
  UTL_PROPERTY_STRUCT_PINML                     *common_ppmu_ALARM_STATUS;
  UTL_PROPERTY_FLOAT_PM1D                       *common_ppmu_DUTY_CYCLE_CREDIT;
  UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_PATH>       *common_ppmu_CONNECT_PATH;
  UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_MODE>       *common_ppmu_HS_CONNECT_MODE;
  UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_MODE>       *common_ppmu_LS_CONNECT_MODE;
  UTL_PROPERTY_ENUM_PM1D<VI_SWITCH_MODE>        *common_ppmu_SWITCH_MODE;
  UTL_PROPERTY_ENUM_PM1D<VI_GATE_STATE>         *common_ppmu_GATE_STATE;
  UTL_PROPERTY_ENUM_PM1D<VI_FORCE_TYPE>         *common_ppmu_FORCE_TYPE;
  UTL_PROPERTY_FLOAT_PM1D                       *common_ppmu_VFORCE;
  UTL_PROPERTY_FLOAT_PM1D                       *common_ppmu_IFORCE;
  UTL_PROPERTY_FLOAT_PM1D                       *common_ppmu_VFORCE_RANGE;
  UTL_PROPERTY_FLOAT_PM1D                       *common_ppmu_IFORCE_RANGE;
  UTL_PROPERTY_FLOAT_PM1D                       *common_ppmu_VCLAMP_MIN;
  UTL_PROPERTY_FLOAT_PM1D                       *common_ppmu_VCLAMP_MAX;
  UTL_PROPERTY_FLOAT_PM1D                       *common_ppmu_ICLAMP_MIN;
  UTL_PROPERTY_FLOAT_PM1D                       *common_ppmu_ICLAMP_MAX;
  UTL_PROPERTY_STRUCT_PINML 		                  *common_ppmu_TRIGGER_CONNECT;
  UTL_PROPERTY_FLOAT_PM1D                       *common_ppmu_INVALID_MEASURE_VALUE;
  UTL_PROPERTY_FLOAT_PM1D                       *common_ppmu_MEASURE_VRANGE;
  UTL_PROPERTY_FLOAT_PM1D                       *common_ppmu_MEASURE_IRANGE;
  UTL_PROPERTY_UNSIGNED_PM1D                    *common_ppmu_MEASURE_SAMPLES;
  UTL_PROPERTY_FLOAT_PM1D                       *common_ppmu_MEASURE_DELAY;
  UTL_PROPERTY_ENUM_PM1D<VI_FILTER_TYPE>        *common_ppmu_MEASURE_FILTER_TYPE;
  UTL_PROPERTY_FLOAT_PM1D                       *common_ppmu_MEASURE_FILTER_FREQUENCY;
  UTL_PROPERTY_ENUM_S<MEASURE_METHOD>           *common_ppmu_MEASURE_METHOD;
  UTL_PROPERTY_ENUM_PM1D<VI_MEASURE_TYPE>       *common_ppmu_MEASURE_TYPE;
  UTL_PROPERTY_ENUM_PM1D<VI_MEASURE_MODE>       *common_ppmu_MEASURE_MODE;
  UTL_PROPERTY_FLOAT_PM1D                       *xs_ppmu_READ_MEASURE_AVERAGE;
  UTL_PROPERTY_FLOAT_PM1D                       *xs_ppmu_READ_MEASURE_AVERAGE_HW;
  UTL_PROPERTY_UNSIGNED_PM1D                    *common_ppmu_READ_MEASURE_COUNT;
  UTL_PROPERTY_STRUCT_PINML                     *common_ppmu_CONFIG_SETUP;
  UTL_PROPERTY_STRUCT_PINML                     *xs_ppmu_CONNECT_SETUP;
  UTL_PROPERTY_STRUCT_PINML                     *xs_ppmu_CONNECT_SETUP_HW;
  UTL_PROPERTY_STRUCT_PINML 		            *xs_ppmu_FORCEV_SETUP;
  UTL_PROPERTY_STRUCT_PINML 		            *xs_ppmu_FORCEV_SETUP_HW;
  UTL_PROPERTY_STRUCT_PINML 		            *xs_ppmu_FORCEI_SETUP;
  UTL_PROPERTY_STRUCT_PINML 		            *xs_ppmu_FORCEI_SETUP_HW;
  UTL_PROPERTY_INT_PINML                        *xs_ppmu_MEASURE_INITIALIZE;
  UTL_PROPERTY_INT_PINML                        *xs_ppmu_MEASURE_INITIALIZE_HW;
  UTL_PROPERTY_INT_PINML                        *common_ppmu_MEASURE_CLEAR;
  UTL_PROPERTY_STRUCT_PINML                     *xs_ppmu_MEASURE_SETUP;
  UTL_PROPERTY_STRUCT_PINML                     *xs_ppmu_MEASURE_SETUP_HW;
  UTL_PROPERTY_INT_PINML                        *xs_ppmu_INITIALIZE;
  UTL_PROPERTY_INT_PINML                        *xs_ppmu_INITIALIZE_HW;
  UTL_PROPERTY_BOOL_PM1D                        *common_ppmu_COMBO_DCL_PPMU_RELAY;
  UTL_PROPERTY_ENUM_PM1D<UTL_VI_DCL_PPMU_STATE> *common_ppmu_DCL_STATE;
  UTL_PROPERTY_ENUM_PM1D<UTL_VI_DCL_PPMU_STATE> *common_ppmu_PPMU_STATE;

  PPMU_PROPERTIES() : common_ppmu_CONFIG_MODE(NULL), common_ppmu_CONFIG_V(NULL), common_ppmu_CONFIG_I(NULL), common_ppmu_TIMEOUT(NULL), common_ppmu_ACCURACY(NULL), common_ppmu_DEFAULT_BANDWIDTH(NULL), common_ppmu_VRAIL_MAX(NULL), common_ppmu_VRAIL_MIN(NULL), common_ppmu_RAILSV_SETUP(NULL), common_ppmu_WAIT(NULL), common_ppmu_WAIT_FOR_CHARGE(NULL), common_ppmu_ALARM_STATUS(NULL), common_ppmu_DUTY_CYCLE_CREDIT(NULL), common_ppmu_CONNECT_PATH(NULL), common_ppmu_HS_CONNECT_MODE(NULL), common_ppmu_LS_CONNECT_MODE(NULL), common_ppmu_SWITCH_MODE(NULL), common_ppmu_GATE_STATE(NULL), common_ppmu_FORCE_TYPE(NULL), common_ppmu_VFORCE(NULL), common_ppmu_IFORCE(NULL), common_ppmu_VFORCE_RANGE(NULL), common_ppmu_IFORCE_RANGE(NULL), common_ppmu_VCLAMP_MIN(NULL), common_ppmu_VCLAMP_MAX(NULL), common_ppmu_ICLAMP_MIN(NULL), common_ppmu_ICLAMP_MAX(NULL), common_ppmu_INVALID_MEASURE_VALUE(NULL), common_ppmu_MEASURE_VRANGE(NULL), common_ppmu_MEASURE_IRANGE(NULL), common_ppmu_MEASURE_SAMPLES(NULL), common_ppmu_MEASURE_DELAY(NULL), common_ppmu_MEASURE_FILTER_TYPE(NULL), common_ppmu_MEASURE_FILTER_FREQUENCY(NULL), common_ppmu_MEASURE_METHOD(NULL), common_ppmu_MEASURE_TYPE(NULL), common_ppmu_MEASURE_MODE(NULL), xs_ppmu_READ_MEASURE_AVERAGE(NULL), xs_ppmu_READ_MEASURE_AVERAGE_HW(NULL), common_ppmu_READ_MEASURE_COUNT(NULL), common_ppmu_CONFIG_SETUP(NULL), xs_ppmu_CONNECT_SETUP(NULL), xs_ppmu_FORCEV_SETUP_HW(NULL), xs_ppmu_FORCEV_SETUP(NULL), xs_ppmu_FORCEI_SETUP(NULL), xs_ppmu_MEASURE_INITIALIZE(NULL), xs_ppmu_MEASURE_INITIALIZE_HW(NULL), common_ppmu_MEASURE_CLEAR(NULL), xs_ppmu_MEASURE_SETUP(NULL), xs_ppmu_MEASURE_SETUP_HW(NULL), xs_ppmu_INITIALIZE(NULL), xs_ppmu_INITIALIZE_HW(NULL), common_ppmu_COMBO_DCL_PPMU_RELAY(NULL), common_ppmu_DCL_STATE(NULL), common_ppmu_PPMU_STATE(NULL), xs_ppmu_CONNECT_SETUP_HW(NULL), xs_ppmu_FORCEI_SETUP_HW(NULL), common_ppmu_TRIGGER_CONNECT(NULL) {}
};
// Contains user data which was sent in the form of UTL_GENERIC_STRUCT, or other generic type
// Whichever information any ppmu driver needs is extracted, modified if necessary by the property driver and put into this struct.
struct PPMU_USER_DATA {
  PPMU_CONSTANTS *constants; // The reg bit funcs sometimes need to know this info.  Since they have to be static because they are function pointers, including the constants here provides the necessary information
  PPMU_PROPERTIES *properties; // The reg bit funcs sometimes need to know this info.  Since they have to be static because they are function pointers, including the constants here provides the necessary information
  FloatM1D Vforce; 
  FloatM1D VclampHi;
  FloatM1D VclampLo;
  FloatM1D Iforce;
  FloatM1D Irange; // The HW has only one Irange which it uses for both FI and MI
  VIMeasureTypeS MeasureType; // either current or voltage
  FloatM1D *MeasureValue; 
  UnsignedM1D Samples; // the number of samples to be averaged together to create the final value
  VIConnectPathM1D Path; // either VI_TO_DUT or not
  VIConnectModeM1D HSMode; // either VI_MODE_LOCAL or VI_MODE_VM, can be different for every pin
};

struct PPMU_HW_WRITE_READ; //forward declaration of the struct which has info required to do a register write or read

// This struct contains the information required to successfully write the register in question.
// If a register has very different behavior depending on which bits are written, or whether it is read or written,
// another instance of this struct should be created and used based on which way the register will be used for a particular property driver.
struct PPMU_REG_INFO {
  const int name; //enum reg_names in /vobs/src/include/register_names.h
  const int format; // FMT001 or FMT016
  const float minExecTime; // The minimum amount of time this register could take under ideal circumstances
  const float maxExecTime; // The maximum amount of time this register could take under worst case conditions.
  const float analogSettlingTime; // when changing a level, the data gets written, however the analog circuit may require extra time.  This normally doesn't prevent the next stage from executing, but if this delay hasn't expired by the time the driver is complete, it needs to get tacked onto the global DelayManager
  const boolean waitAfterWrite; //these may need to get more detailed if some bits of the register require waiting and others don't. The individual property driver can add a wait if necessary
  const boolean pollAfterWrite; // whether or not waiting or polling is required may be context specific, thus these are not "const". The individual property driver can add a poll if necessary
  //const boolean waitAfterRead; //don't think these are necessary
  //const boolean pollAfterRead;
  
  void (*pt2RegBitFunc) (const utl_IPinML*, PPMU_USER_DATA*, PPMU_HW_WRITE_READ*); // the function which knows how to convert user provided data to IntM or FloatM data along with utl_IPinML
  void (*pt2evWriteReadFunc) (PPMU_HW_WRITE_READ*); // a wrapper function for the call to evRead or evWrite which this register will use
  
  PPMU_REG_INFO(int register_name, int register_format, float minimum_execution_time, float maximum_execution_time, float analog_settling_time, boolean must_wait_after_write, boolean must_poll_after_write, void (*function_pointer) (const utl_IPinML*, PPMU_USER_DATA*, PPMU_HW_WRITE_READ*), void (*WriteReadFuncPointer) (PPMU_HW_WRITE_READ*) )
  	: name(register_name), format(register_format), minExecTime(minimum_execution_time), maxExecTime(maximum_execution_time), waitAfterWrite(must_wait_after_write), analogSettlingTime(analog_settling_time), pollAfterWrite(must_poll_after_write), pt2RegBitFunc(function_pointer), pt2evWriteReadFunc(WriteReadFuncPointer) {}
};
struct PPMU_CHAN_LIST {
  int chans [XS_NUM_DIGITAL_CHANNELS];
  int numChans;
};
// The information required to perform a single hw interaction for a pin group.  (could be multiple HW writes depending on what evWrite or evRead does)
struct PPMU_HW_WRITE_READ { 
  const PPMU_REG_INFO* regInfo; // information about the register
  const utl_IPinML *pins;  //the same pins passed to the property.  If a cut down version of the pins is required, must use *chanList, because there is no way to make a new utl_IPinML that works with pin filtering.
  PPMU_CHAN_LIST * chanList;
  IntM1D *intValues; // This can be specified by the constructor, or be different based on user provided information  see /vobs/vars/int/IntM1D.cpp
  FloatM1D *floatValues; // This can be specified by the constructor, or be different based on user provided information  see /vobs/vars/float/FloatM1D.cpp
  int intValue; // for FMT0 registers which have no pins and no sites
  FloatM *floatValue; // for initialize when are not receiving a FloatM1D in  userData
  void (*pt2RegBitFunc) (const utl_IPinML*, PPMU_USER_DATA*, PPMU_HW_WRITE_READ*); //pointer to the function that will be used to figure out which bits go where
  
  PPMU_HW_WRITE_READ( const PPMU_REG_INFO* register_information,                                                   void (*bit_config_func_ptr) (const utl_IPinML*, PPMU_USER_DATA*, PPMU_HW_WRITE_READ*) ) 
	: regInfo(register_information), chanList(NULL),     pins(NULL),     intValues(NULL),            floatValues(NULL),            intValue(-1),        floatValue(NULL),        pt2RegBitFunc(bit_config_func_ptr) {}

  PPMU_HW_WRITE_READ( const PPMU_REG_INFO* register_information,                        int simpleInt,             void (*bit_config_func_ptr) (const utl_IPinML*, PPMU_USER_DATA*, PPMU_HW_WRITE_READ*) )// single int for fmt0 registers
	: regInfo(register_information), chanList(NULL),     pins(NULL),     intValues(NULL),            floatValues(NULL),            intValue(simpleInt), floatValue(NULL),        pt2RegBitFunc(bit_config_func_ptr) {}

  PPMU_HW_WRITE_READ( const PPMU_REG_INFO* register_information,                        IntM1D *register_values,   void (*bit_config_func_ptr) (const utl_IPinML*, PPMU_USER_DATA*, PPMU_HW_WRITE_READ*) ) //int
	: regInfo(register_information), chanList(NULL),     pins(NULL),     intValues(register_values), floatValues(NULL),            intValue(-1),        floatValue(NULL),        pt2RegBitFunc(bit_config_func_ptr) {}
  PPMU_HW_WRITE_READ( const PPMU_REG_INFO* register_information,                        FloatM1D *register_values, void (*bit_config_func_ptr) (const utl_IPinML*, PPMU_USER_DATA*, PPMU_HW_WRITE_READ*) ) //float
	: regInfo(register_information), chanList(NULL),     pins(NULL),     intValues(NULL),            floatValues(register_values), intValue(-1),        floatValue(NULL),        pt2RegBitFunc(bit_config_func_ptr) {}
  //  PPMU_HW_WRITE_READ( const PPMU_REG_INFO* register_information,                            void (*bit_config_func_ptr) (const utl_IPinML*, PPMU_USER_DATA*, PPMU_HW_WRITE_READ*) ) //int
  //: regInfo(register_information), chanList(NULL),     pins(NULL),     intValues(NULL),            floatValues(NULL),            intValue(-1),        floatValue(NULL),        pt2RegBitFunc(bit_config_func_ptr) {}

  //PPMU_HW_WRITE_READ( const PPMU_REG_INFO* register_information, IntM1D *register_values,   void (*bit_config_func_ptr) (const utl_IPinML*, PPMU_USER_DATA*, PPMU_HW_WRITE_READ*) ) //int
  //: regInfo(register_information), chanList(NULL),     pins(NULL),     intValues(register_values), floatValues(NULL),            intValue(-1),        floatValue(NULL),        pt2RegBitFunc(bit_config_func_ptr) {}
  PPMU_HW_WRITE_READ( const PPMU_REG_INFO* register_information, IntM1D *register_values, int simpleInt,  void (*bit_config_func_ptr) (const utl_IPinML*, PPMU_USER_DATA*, PPMU_HW_WRITE_READ*) ) //int
  	: regInfo(register_information), chanList(NULL),     pins(NULL),     intValues(register_values), floatValues(NULL),            intValue(simpleInt), floatValue(NULL),        pt2RegBitFunc(bit_config_func_ptr) {}
  //PPMU_HW_WRITE_READ( const PPMU_REG_INFO* register_information, FloatM1D *register_values, void (*bit_config_func_ptr) (const utl_IPinML*, PPMU_USER_DATA*, PPMU_HW_WRITE_READ*) ) //float
  //: regInfo(register_information), chanList(NULL),     pins(NULL),     intValues(NULL),            floatValues(register_values), intValue(-1),        floatValue(NULL),        pt2RegBitFunc(bit_config_func_ptr) {}
  PPMU_HW_WRITE_READ( const PPMU_REG_INFO* register_information, FloatM1D *register_values, FloatM *simpleFloat, void (*bit_config_func_ptr) (const utl_IPinML*, PPMU_USER_DATA*, PPMU_HW_WRITE_READ*) ) //float
  	: regInfo(register_information), chanList(NULL),     pins(NULL),     intValues(NULL),            floatValues(register_values), intValue(-1),        floatValue(simpleFloat), pt2RegBitFunc(bit_config_func_ptr) {}
  PPMU_HW_WRITE_READ( const PPMU_REG_INFO* register_information, PPMU_CHAN_LIST *channels,                          int simpleInt ) //int
  	: regInfo(register_information), chanList(channels), pins(NULL), intValues(NULL),            floatValues(NULL),            intValue(simpleInt), floatValue(NULL),        pt2RegBitFunc(NULL)                {}
}; 

// a group of HW read and writes.  Could be;
//   - how to change HW states
//   - how to implement a property
//   - the list of HW commands for a stage (a stage is a group of hw interactions which require a delay or poll at the end.  Each driver property implementation is broken up into one or more stages.)
typedef std::vector<PPMU_HW_WRITE_READ*> PPMU_HW_WRITE_READ_LIST;
// a complete hw interaction.  Includes the timers required around the hw_write_read_list



// The timer used by the stages.  It contains:
//   - the minimum possible time required to execute a stage
//   - the maximum possible time it could take to execute a stage
// It knows how to poll if it is asked to wait() and the maximum possible time has not yet expired and polling could can be used to tell whether the sub-system is ready before the maximum possible time has expired
class PPMU_TIMER { 
  enum { numPPMUStates = 8 }; // total number of states the PPMU can be in.  Initially defined as 2^3, however, I expect this to grow as we learn more
  enum { MAX_BOARDS = 128 };
  enum { MAX_CHANNELS = XS_NUM_DIGITAL_CHANNELS };
 public:
  PPMU_TIMER( void );
  void setMinTime(double minDelay);
  void setMaxTime(double maxDelay);
  // says whether polling will be helpful or not.  If polling will be used, reduces the inPins to the smallest possible number of pins.
  void setPolling(bool poll, const utl_IPinML *inPins, PPMU_CHAN_LIST *inChanList);
  bool getPolling(); // is this timer setup to poll if necessary?
  void start(); // start the minTime and maxTime timers
  bool wait(); // wait for the timer to expire, or poll if it will help get done faster.
  bool isDone();  // check to see if the maxTimer has expired
  double remaining(); // remaining time of the maxTimer
  void clear(); // clear all timers
 private:
  bool poll();
  LTXC::Cosmos::MicroSecDelay minTimer;
  LTXC::Cosmos::MicroSecDelay maxTimer;
  double minCumulativeExecTime;
  double maxCumulativeExecTime;
  bool pollingIsNecessary;
  //utl_IPinML pins;
  PPMU_CHAN_LIST chanList;
};
// These are implemented as a circular queue via the nextObject pointer.
// Also, the postTimer of one is the preTimer of the next.  
class PPMU_HW_INTERACTION {
 public: 
  PPMU_HW_INTERACTION();
  ~PPMU_HW_INTERACTION();

  PPMU_TIMER *preTimer; // The timer (or polling) which is required to finish prior to starting the register write sequence
  PPMU_HW_WRITE_READ_LIST writeReadList;  // the list of HW writes or reads to be performed in this stage
  boolean written; //allows each hw interaction to know if it has been written to hw or not
  PPMU_HW_INTERACTION *nextObject; // the pointer to the next PPMU_HW_INTERACTION object
  PPMU_TIMER *postTimer; // The time required to wait after this HW interaction is done before the next one starts
};

// A list of "stages".  This is the largest container for HW interactions.
// This will be created by XS_PPMU_PR_xxx::Write the first time it is called
// for subsequent calls to XS_PPMU_PR_xxx::Write, the next stage will be executed, i.e. the set of register writes or reads will happen
typedef std::vector<PPMU_HW_INTERACTION*> PPMU_STAGES;


class PPMU_DRIVER_UTILITY
{
 public:
  PPMU_DRIVER_UTILITY();
  ~PPMU_DRIVER_UTILITY();

  PPMU_STAGES *stages;
  
  void                  addHWInteractionBetween(PPMU_HW_INTERACTION *nth, PPMU_HW_INTERACTION *nthPlus1);
  PPMU_HW_INTERACTION * getHWInteractionFromPool();
  PPMU_STAGES *         splitIntoStages(PPMU_HW_WRITE_READ_LIST *hwInteractionsList);
  void                  writeStage(PPMU_HW_INTERACTION *stage);
  //static utl_IPinML     reducePinList(const utl_IPinML *inPins, int registerFormat);
  
 private:
  std::vector<PPMU_HW_INTERACTION*> HWInteractionPool; //a pool of HW interactions to be doled out on demand when a property driver creates HWInteraction stages
  PPMU_HW_INTERACTION *currentHWInteractionPoolPtr; // the pointer the the next available hw interaction object in the circular queue

};

#endif
