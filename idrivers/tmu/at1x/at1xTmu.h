#pragma once

////////////////////////////////////////////////////////////////////////////////
//  TMU physical driver for AT1x on Diamondx.
////////////////////////////////////////////////////////////////////////////////

#include <UnisonDriver.h>
#include <vector>
#include <map>

namespace AT1x_TMU
{
#define UTL_ERR_UNSUPPORTED_API UTL_ERR_INVALID_PARAMETER

#define instrument "AT1x"

#define INCLUDE_UNSUPPORTED_PROPETRIES     1
#define INCLUDE_SUPPORTED_PROPETRIES       1

#define TMU_MAX_SAMPLES                    1

extern UTL_DELAY_MANAGER *delayMgr;
extern UTL_PROPERTY_MANAGER *propMgr;
extern UTL_DRIVER *driverInstance;
char const DRIVER_NAME[] = "at1x_tmu";

bool isNan(double x);
const double ITRG_CSR_DELAY_LSB = 20e-9;
const double HI_RES = 1e-9;
const double LO_RES = 20e-9;
const double VMAX = +28.0;
const double VMIN = -28.0;

////////////////////////////////////////////////////////////////////////////////
//
class TMU_DRIVER: public UTL_DRIVER
{
    friend class TMU_GDT_Instrument;

public:
    TMU_DRIVER();

    void SetBoardIDs(std::vector<UTL_BOARD_ENTRY>& crate_board_info, bool &OkayToUnload);
    void Initialize(UTL_DRIVER_MODE driver_mode);
    void InitializeUnsup(UTL_DRIVER_MODE driver_mode);
    void ProcessEvent(UTL_DRIVER_EVENT driver_event);

private:
    void init(void);
    static int hwType;

};

//  AT1x_TMU is a plugin idriver.  It is loaded by our instrument ConfigDriver.
//  This eliminates the "extern C get_<>_driver_instance() method.
class Factory: public UTL_DRIVER_MANAGER::PluginFactory<TMU_DRIVER>
{
public:
    Factory();
    ~Factory();
};

////////////////////////////////////////////////////////////////////////////////
//  Supported Propetries
////////////////////////////////////////////////////////////////////////////////
#if INCLUDE_SUPPORTED_PROPETRIES

////////////////////////////////////////////////////////////////////////////////
//
class PR_FILTER_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:

    PR_FILTER_SETUP(int maxChannels);
    virtual bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;  //
    virtual void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

////////////////////////////////////////////////////////////////////////////////
//
class PR_FILTER_TYPE: public UTL_PROPERTY_ENUM_PM1D<TMU_FILTER_TYPE>
{
public:
    PR_FILTER_TYPE(int maxChannels);
};

extern PR_FILTER_TYPE * prFilterType;

////////////////////////////////////////////////////////////////////////////////
//
class PR_FILTER_FREQUENCY: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_FILTER_FREQUENCY(int maxChannels);
};

extern PR_FILTER_FREQUENCY * prFilterFrequency;

////////////////////////////////////////////////////////////////////////////////
//
class PR_MEASURE_MODE: public UTL_PROPERTY_ENUM_PM1D<TMU_MEASURE_MODE>
{
public:
    PR_MEASURE_MODE(int maxChannels);
    virtual void Write(const utl_IPinML& pins, const EnumM1D<TMU_MEASURE_MODE>& value);
    virtual bool Validate(const utl_IPinML& pins, const EnumM1D<TMU_MEASURE_MODE>& value) const;
};

extern PR_MEASURE_MODE * prMeasureMode;

////////////////////////////////////////////////////////////////////////////////
//
class PR_STATE: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    typedef enum tagSTATES
    {
        LEVELS_NONE              = 1,   // Uninitialized, no levels are set
        SETUP_CHANGED            = 2,   // Setup altered - flag to rerun post-processing and load results
        MEASUREMENT_IN_PROGRESS  = 3,   // Measurement started/in progress - flag to post-processing but load results
        MEASUREMENT_DONE         = 4,   // Post Processed - flag to bypass  post-processing and bypass loading results
    } STATES;

    PR_STATE(int maxChannels);
};

extern PR_STATE *prState;

////////////////////////////////////////////////////////////////////////////////
//
class PR_CONNECT_PATH: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_CONNECT_PATH>
{
public:
    PR_CONNECT_PATH(int maxChannels);
    void Read(const utl_IPinML& pins, UTL::EnumM1D<UTL::TMU_CONNECT_PATH>& invalue);
};

extern PR_CONNECT_PATH *prConnectPath;

////////////////////////////////////////////////////////////////////////////////
//
class PR_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    PR_CONNECT_SETUP();
    virtual bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;  //
    virtual void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

extern PR_CONNECT_SETUP* prConnectSetup;

////////////////////////////////////////////////////////////////////////////////
//
class PR_TRIGGER_TIME_DELAY: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_TRIGGER_TIME_DELAY(int maxChannels);
    virtual void GetConstraints(double& min, double& max) const;    //
};

extern PR_TRIGGER_TIME_DELAY *prTriggerTimeDelay;

////////////////////////////////////////////////////////////////////////////////
//
class PR_TRIGGER_DELAY_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    PR_TRIGGER_DELAY_SETUP();
    virtual bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;  //
    virtual void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

///////////////////////////////////////////////////////////////////////////////
//
class PR_TRIGGER_TYPE: public UTL_PROPERTY_ENUM_PM1D<TMU_TRIGGER_TYPE>
{
public:
    PR_TRIGGER_TYPE(int maxChannels);

};

extern PR_TRIGGER_TYPE *prTriggerType;

////////////////////////////////////////////////////////////////////////////////
//
class PR_TRIGGER_SYNC_REF: public UTL_PROPERTY_STRING_PM1D
{
public:
    PR_TRIGGER_SYNC_REF(int maxChannels);

};

extern PR_TRIGGER_SYNC_REF *prTriggerSyncRef;

////////////////////////////////////////////////////////////////////////////////
//
class PR_TRIGGER_SYNC_LINE: public UTL_PROPERTY_INT_PM1D
{
public:
    PR_TRIGGER_SYNC_LINE(int maxChannels);
    void GetConstraints(int& min, int& max) const;  //
};

extern PR_TRIGGER_SYNC_LINE *prTriggerSyncLine;

////////////////////////////////////////////////////////////////////////////////
//
class PR_TRIGGER_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    PR_TRIGGER_SETUP();
    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

/******************************************************************************\
| Measure Section                                                              |
|                                                                              |
\******************************************************************************/
////////////////////////////////////////////////////////////////////////////////
//
class PR_INVALID_MEASURE_VALUE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_INVALID_MEASURE_VALUE(int maxChannels);
};

extern PR_INVALID_MEASURE_VALUE *prInvalidMeasureValue;

////////////////////////////////////////////////////////////////////////////////
//
class PR_MEASURE_TYPE: public UTL_PROPERTY_ENUM_PM1D<TMU_MEASURE_TYPE>
{
public:
    PR_MEASURE_TYPE(int maxChannels);

};

extern PR_MEASURE_TYPE *prMeasureType;

////////////////////////////////////////////////////////////////////////////////
//
class PR_READ_STATUS: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_STATUS>
{
public:
    PR_READ_STATUS(int maxChannels);
    virtual void Read(const utl_IPinML& pins, TMUStatusM1D& invalue);
};

////////////////////////////////////////////////////////////////////////////////
//
class PR_COMPARATOR: public UTL_PROPERTY_ENUM_PM1D<TMU_COMPARATOR>
{
public:
    PR_COMPARATOR(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
};

////////////////////////////////////////////////////////////////////////////////
//
class PR_START_COMPARATOR: public PR_COMPARATOR
{
public:
    PR_START_COMPARATOR(int maxChannels);
};

extern PR_START_COMPARATOR *prStartCmp;

////////////////////////////////////////////////////////////////////////////////
//
class PR_STOP_COMPARATOR: public PR_COMPARATOR
{
public:
    PR_STOP_COMPARATOR(int maxChannels);

};
extern PR_STOP_COMPARATOR *prStopCmp;

////////////////////////////////////////////////////////////////////////////////
//
class PR_EDGE: public UTL_PROPERTY_ENUM_PM1D<TMU_EDGE_TYPE>
{
public:
    PR_EDGE(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
};
////////////////////////////////////////////////////////////////////////////////
//
class PR_START_EDGE: public PR_EDGE
{
public:
    PR_START_EDGE(int maxChannels);
};

extern PR_START_EDGE *prStartEdge;

////////////////////////////////////////////////////////////////////////////////
//
class PR_STOP_EDGE: public PR_EDGE
{
public:
    PR_STOP_EDGE(int maxChannels);
};

extern PR_STOP_EDGE *prStopEdge;

////////////////////////////////////////////////////////////////////////////////
//
class PR_SAMPLES: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    PR_SAMPLES(int maxChannels);
    void GetConstraints(unsigned int & min, unsigned int& max) const;  //

};

extern PR_SAMPLES *prSamples;

////////////////////////////////////////////////////////////////////////////////
//
class PR_MEASURED_SAMPLES: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    PR_MEASURED_SAMPLES(int maxChannels);
};

extern PR_MEASURED_SAMPLES *prMeasuredSamples;

////////////////////////////////////////////////////////////////////////////////
//
class PR_DELAY_DIRECTION: public UTL_PROPERTY_ENUM_PM1D<TMU_DELAY_DIRECTION>
{
public:
    PR_DELAY_DIRECTION(int maxChannels);
};

extern PR_DELAY_DIRECTION* prDelayDirection;

////////////////////////////////////////////////////////////////////////////////
//
class PR_READ_REFERENCE_WAVEFORM_COUNT: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    PR_READ_REFERENCE_WAVEFORM_COUNT(int maxChannels);
    void Read(const utl_IPinML& pins, UnsignedM1D& value);

};

extern PR_READ_REFERENCE_WAVEFORM_COUNT *prReadReferenceWaveformCount;

////////////////////////////////////////////////////////////////////////////////
//
class PR_MEASURE_WAVEFORM_COUNT: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    PR_MEASURE_WAVEFORM_COUNT(int maxChannels);
    void GetConstraints(unsigned int & min, unsigned int& max) const;  //
    void Read(const utl_IPinML& pins, UnsignedM1D& value);

};

extern PR_MEASURE_WAVEFORM_COUNT *prMeasureWaveformCount;

////////////////////////////////////////////////////////////////////////////////
//
class PR_MEASURE_EXPECTED_WAVEFORM_COUNT: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    PR_MEASURE_EXPECTED_WAVEFORM_COUNT(int maxChannels);
};

extern PR_MEASURE_EXPECTED_WAVEFORM_COUNT *prMeasureExpectedWaveformCount;

////////////////////////////////////////////////////////////////////////////////
//
class PR_MEASURE_ACTUAL_WAVEFORM_COUNT: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    PR_MEASURE_ACTUAL_WAVEFORM_COUNT(int maxChannels);
    virtual void Read(const utl_IPinML& pins, UnsignedM1D& invalue);   //
};

extern PR_MEASURE_ACTUAL_WAVEFORM_COUNT *prMeasureActualWaveformCount;

////////////////////////////////////////////////////////////////////////////////
//
class PR_VOH: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_VOH(int maxChannels);                                        //
    virtual void GetConstraints(double& min, double& max) const;    //
    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue);   //
};

extern PR_VOH* prVoh;
////////////////////////////////////////////////////////////////////////////////
//
class PR_VOL: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_VOL(int maxChannels);                                       //
    virtual void GetConstraints(double& min, double& max) const;   //
    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue);  //
};

extern PR_VOL* prVol;
////////////////////////////////////////////////////////////////////////////////
//
class PR_VMID: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_VMID(int maxChannels);                                       //
    virtual void GetConstraints(double& min, double& max) const;   //
    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue);  //
};

extern PR_VMID* prVmid;

////////////////////////////////////////////////////////////////////////////////
//
class PR_RISE_VOL_VALUE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_RISE_VOL_VALUE(int maxChannels);
};

extern PR_RISE_VOL_VALUE *prRiseVolValue;

////////////////////////////////////////////////////////////////////////////////
//
class PR_RISE_VMID_VALUE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_RISE_VMID_VALUE(int maxChannels);
};

extern PR_RISE_VMID_VALUE *prRiseVmidValue;

////////////////////////////////////////////////////////////////////////////////
//
class PR_RISE_VOH_VALUE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_RISE_VOH_VALUE(int maxChannels);
};

extern PR_RISE_VOH_VALUE *prRiseVohValue;

////////////////////////////////////////////////////////////////////////////////
//
class PR_FALL_VOL_VALUE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_FALL_VOL_VALUE(int maxChannels);
};

extern PR_FALL_VOL_VALUE *prFallVolValue;

////////////////////////////////////////////////////////////////////////////////
//
class PR_FALL_VMID_VALUE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_FALL_VMID_VALUE(int maxChannels);
};

extern PR_FALL_VMID_VALUE *prFallVmidValue;

////////////////////////////////////////////////////////////////////////////////
//
class PR_FALL_VOH_VALUE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_FALL_VOH_VALUE(int maxChannels);
};

extern PR_FALL_VOH_VALUE *prFallVohValue;

////////////////////////////////////////////////////////////////////////////////
//
class PR_RISE_VOL_TIME: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_RISE_VOL_TIME(int maxChannels);
};

extern PR_RISE_VOL_TIME *prRiseVolTime;

////////////////////////////////////////////////////////////////////////////////
//
class PR_RISE_VMID_TIME: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_RISE_VMID_TIME(int maxChannels);
};

extern PR_RISE_VMID_TIME *prRiseVmidTime;

////////////////////////////////////////////////////////////////////////////////
//
class PR_RISE_VOH_TIME: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_RISE_VOH_TIME(int maxChannels);
};

extern PR_RISE_VOH_TIME *prRiseVohTime;

////////////////////////////////////////////////////////////////////////////////
//
class PR_FALL_VOL_TIME: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_FALL_VOL_TIME(int maxChannels);
};

extern PR_FALL_VOL_TIME *prFallVolTime;

////////////////////////////////////////////////////////////////////////////////
//
class PR_FALL_VMID_TIME: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_FALL_VMID_TIME(int maxChannels);
};

extern PR_FALL_VMID_TIME *prFallVmidTime;

////////////////////////////////////////////////////////////////////////////////
//
class PR_FALL_VOH_TIME: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_FALL_VOH_TIME(int maxChannels);
};

extern PR_FALL_VOH_TIME *prFallVohTime;

////////////////////////////////////////////////////////////////////////////////
//
class PR_MEASURE_RESULT: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_MEASURE_RESULT(int maxChannels);
};

extern PR_MEASURE_RESULT *prMeasureResult;

////////////////////////////////////////////////////////////////////////////////
//
class TMU_EVENTS: public std::map<double, int>
{
public:
    void dump();
};


class MEASURE_EVENTS: public std::vector<TMU_EVENTS>
{
public:
    MEASURE_EVENTS();
    void init(int maxChannels);
    void init();
};

extern MEASURE_EVENTS measureEvents;

////////////////////////////////////////////////////////////////////////////////
//
class PR_MEASURE_RATE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_MEASURE_RATE(int maxChannels);
};

extern PR_MEASURE_RATE *prMeasureRate;

////////////////////////////////////////////////////////////////////////////////
//
class PR_DUT_WAVEFORM_PERIOD: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_DUT_WAVEFORM_PERIOD(int maxChannels);
};

extern PR_DUT_WAVEFORM_PERIOD *prDutWaveformPeriod;

////////////////////////////////////////////////////////////////////////////////
//
class PR_DUT_WAVEFORM_USER_RESOLUTION: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_DUT_WAVEFORM_USER_RESOLUTION(int maxChannels);
};

extern PR_DUT_WAVEFORM_USER_RESOLUTION *prDutWaveformUserResolution;

////////////////////////////////////////////////////////////////////////////////
//
class PR_DUT_WAVEFORM_REAL_RESOLUTION: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    PR_DUT_WAVEFORM_REAL_RESOLUTION(int maxChannels);
};

extern PR_DUT_WAVEFORM_REAL_RESOLUTION *prDutWaveformRealResolution;

////////////////////////////////////////////////////////////////////////////////
//
class PR_DUT_WAVEFORM_TYPE: public UTL_PROPERTY_ENUM_PM1D<TMU_WAVEFORM_TYPE>
{
public:
    PR_DUT_WAVEFORM_TYPE(int maxChannels);
};

extern PR_DUT_WAVEFORM_TYPE* prDutWaveformType;

////////////////////////////////////////////////////////////////////////////////
//
class PR_SETUP_WAVEFORM_MEASURE: public UTL_PROPERTY_STRUCT_PINML
{
public:
    PR_SETUP_WAVEFORM_MEASURE();
    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool ValidateLevels(const utl_IPinML& pins, const TMULevelStruct& RiseLevel, const TMULevelStruct& FallLevel) const;  //
    void UpdateLevels(const utl_IPinML& pins, const TMULevelStruct& RiseLevel, const TMULevelStruct& FallLevel);
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    static unsigned int CalculateCaptureMemorySize(double waveformPeriod, double resolution, TMU_WAVEFORM_TYPE waveformType);
    static double CalculateRealResolution(double waveformPeriod, double resolution, TMU_WAVEFORM_TYPE waveformType);
};

extern PR_SETUP_WAVEFORM_MEASURE* prSetupWaveformMeasure;

////////////////////////////////////////////////////////////////////////////////
//
class PR_READ_REFERENCE_WAVEFORM: public UTL_PROPERTY_STRUCT_PINML
{
public:
    PR_READ_REFERENCE_WAVEFORM();
    bool ValidateReadParams(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
};

extern PR_READ_REFERENCE_WAVEFORM* prReadReferenceWafeform;

////////////////////////////////////////////////////////////////////////////////
//
class PR_READ_MEASURE_WAVEFORM: public UTL_PROPERTY_STRUCT_PINML
{
public:
    PR_READ_MEASURE_WAVEFORM();
    bool ValidateReadParams(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
};

////////////////////////////////////////////////////////////////////////////////
//
class SupportMethods
{
public:

    static void applyFilterSettings(const utl_IPinML& pins);

    static bool validateMeasurementParams(const utl_IPinML& pins, UTL_TMU_WAVEFORM_MEASURE_TASK task, TMU_EDGE_TYPE startEdge, TMU_COMPARATOR startComparator, TMU_EDGE_TYPE stopEdge, TMU_COMPARATOR stopComparator, TMU_DELAY_DIRECTION delayDirection, const char* callNameSuffx);
    static void readMeasurementAverage(const utl_IPinML& pins, FloatM1D& average, UTL_TMU_WAVEFORM_MEASURE_TASK, TMU_EDGE_TYPE startEdge, TMU_COMPARATOR startComparator, TMU_EDGE_TYPE stopEdge, TMU_COMPARATOR stopComparator, TMU_DELAY_DIRECTION delayDirection);
    static void readMeasurementSamples(const utl_IPinML& pins, FloatM1D& average, FloatM2D& samples, UTL_TMU_WAVEFORM_MEASURE_TASK, TMU_EDGE_TYPE startEdge, TMU_COMPARATOR startComparator, TMU_EDGE_TYPE stopEdge, TMU_COMPARATOR stopComparator, TMU_DELAY_DIRECTION delayDirection);
    static void updateMeasurementCaches(const utl_IPinML& pins, const FloatM1D& results, UTL_TMU_WAVEFORM_MEASURE_TASK task, TMU_EDGE_TYPE startEdge, TMU_COMPARATOR startComparator, TMU_EDGE_TYPE stopEdge, TMU_COMPARATOR stopComparator, TMU_DELAY_DIRECTION delayDirection);

    static double calculatePropagationDelay(int instance, double* pBuffer, uint32_t szBuffer, double calFactor, TMU_EDGE_TYPE edge, TMU_COMPARATOR comparator);
    static double calculateInterval(int instance, double* pBuffer, uint32_t szBuffer, TMU_EDGE_TYPE startEdge, TMU_COMPARATOR startComparator, TMU_EDGE_TYPE stopEdge, TMU_COMPARATOR stopComparator);
    static double calculatePulseWidth(int instance, double* pBuffer, uint32_t szBuffer, TMU_EDGE_TYPE startEdge, TMU_COMPARATOR startComparator, TMU_EDGE_TYPE stopEdge, TMU_COMPARATOR stopComparator);
    static double calculateRiseTime(int instance, double* pBuffer, uint32_t szBuffer, TMU_EDGE_TYPE startEdge, TMU_COMPARATOR startComparator, TMU_EDGE_TYPE stopEdge, TMU_COMPARATOR stopComparator);
    static double calculateFallTime(int instance, double* pBuffer, uint32_t szBuffer, TMU_EDGE_TYPE startEdge, TMU_COMPARATOR startComparator, TMU_EDGE_TYPE stopEdge, TMU_COMPARATOR stopComparator);
    static double calculateDelay(int instance, double* pBuffer, uint32_t szBuffer, TMU_EDGE_TYPE startEdge, TMU_COMPARATOR startComparator, TMU_EDGE_TYPE stopEdge, TMU_COMPARATOR stopComparator);
    static double calculateDutyCycle(int instance, double* pBuffer, uint32_t szBuffer, TMU_EDGE_TYPE startEdge, TMU_COMPARATOR startComparator, TMU_EDGE_TYPE stopEdge, TMU_COMPARATOR stopComparator);

    static void updatePostProcessResults(const utl_IPinML& pins);
    static bool inRange(double x, double min, double max);
    static FloatM1D getTref(const utl_IPinML& pins, TMU_EDGE_TYPE startEdge);
    static double calFactor(const utl_PinSRec& pinSrec, TMU_MEASURE_MODE measureMode, TMU_DELAY_DIRECTION delayDirection);
    static unsigned int converToEvent(TMU_EDGE_TYPE edgeType, TMU_COMPARATOR comparator);
};

////////////////////////////////////////////////////////////////////////////////
//
class PR_PATH_DELAY: public UTL_PROPERTY_STRUCT_PINML
{
public:
    PR_PATH_DELAY();
    void Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
};
extern PR_PATH_DELAY *prPathDelay;

////////////////////////////////////////////////////////////////////////////////
//
class PR_READ_WAVEFORM_MEASURE_SAMPLES: public UTL_PROPERTY_STRUCT_PINML
{
public:
    PR_READ_WAVEFORM_MEASURE_SAMPLES();
    void Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
};

////////////////////////////////////////////////////////////////////////////////
//
class PR_READ_WAVEFORM_MEASURE_AVERAGE: public UTL_PROPERTY_STRUCT_PINML
{
public:
    PR_READ_WAVEFORM_MEASURE_AVERAGE();
    virtual void Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
};

extern PR_READ_WAVEFORM_MEASURE_AVERAGE *prReadWaveformMeasureAverage;

////////////////////////////////////////////////////////////////////////////////
//
class PR_START: public UTL_PROPERTY_INT_PINML
{
public:

    PR_START();
    virtual bool Validate(const utl_IPinML& pins, const int& value) const;
    virtual void Write(const utl_IPinML& pins, const int& value);
};

////////////////////////////////////////////////////////////////////////////////
//
class PR_TIMEOUT: public UTL_PROPERTY_FLOAT_S
{
public:
    PR_TIMEOUT();
    void GetConstraints(double& min, double& max) const;  //
};

////////////////////////////////////////////////////////////////////////////////
//
class PR_TIMEOUT_BOOL: public UTL_PROPERTY_BOOL_PM1D
{
public:
    PR_TIMEOUT_BOOL(int maxChannels);
    virtual void Read(const utl_IPinML& pins, BoolM1D& value);
};

extern PR_TIMEOUT_BOOL *prTimeoutBool;

////////////////////////////////////////////////////////////////////////////////
class PR_CURSOR: public UTL_PROPERTY_INT_PM1D
{
public:
    enum
    {
        RISE_VOH,
        RISE_VMID,
        RISE_VOL,
        RISE_TREF,
        FALL_VOH,
        FALL_VMID,
        FALL_VOL,
        FALL_TREF,
        ZERO
    };

    PR_CURSOR(int maxChannels);
};

extern PR_CURSOR* prCursor1;
extern PR_CURSOR* prCursor2;

////////////////////////////////////////////////////////////////////////////////
//
class PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
public:
    PR_INITIALIZE();
    void Write(const utl_IPinML& pins, const int& value);
};
extern PR_INITIALIZE* prInitialize;

#endif
}
