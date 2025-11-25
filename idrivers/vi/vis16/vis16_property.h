// .h is intentionally a non self contained (see comment in .h)
// and requires prior necessary inclusions.
#pragma once
#include "VIS16Type.h"     // including Diamond VIS16 defines
#include "vis16CompnsationMap.h"
#include "VISWaveformMgr.h"
#include "UTLConnectionManager.h"
#include "PhxUtils.h"      // Phoenix adapter card registers
#include <cmath>
#include "target_name.h"
#include "dev/UTLLevelsDriverSupport.h"
#include "testerbus/manager/TesterBusIf.h"
#include "Profiler/Region_Timer.hxx"
#include "utl_PinML.h"
#include "vis16_cfm.h"

namespace VIS16_PR
{
    unsigned isGanged(utl_PinSRec const &psrec);
    // VIS16 only supports gang by 2
    unsigned getGangMultiplier(utl_PinSRec const &psrec); 

    double promoteMeasRange(VI_MEASURE_TYPE measType, const double range_in);

    // These should be in $DMD, no idrivers
    double const VIS16_MAX_VOLTAGE    = 60.0;
    double const VIS16_MIN_VOLTAGE    = -60.0;
    double const VIS16_MAX_CURRENT    = 0.3;
    double const VIS16_MIN_CURRENT    = -0.3;
    double const VIS16_MAX_CURRENT_60V= 0.1;
    double const VIS16_MIN_CURRENT_60V= -0.1;
    double const VIS16_MAX_VOLTAGE_300mA = 20;
    double const VIS16_MIN_VOLTAGE_300mA = -20;
    double const VIS16_MAX_DIFF_VFORCE= 5.0;
    
    double const VIS16_DEFAULT_VRANGE = 20.0;
    double const VIS16_DEFAULT_IRANGE = 300e-6;
    double const VIS16_DEFAULT_VCLAMP_MIN = -VIS16_DEFAULT_VRANGE;
    double const VIS16_DEFAULT_VCLAMP_MAX = VIS16_DEFAULT_VRANGE;
    
    csc::teInstrumentType const DMD_TYPE(csc::keInstrumentType_VIS16);
    const int MAX_GANGED_CHANNELS(2);
    
    const double VIS16_MAX_VRANGE = VIS16_VFORCE_RANGE_60V; // VIS16_VFORCE_RANGE_60V;
    const double VIS16_MIN_VRANGE = -VIS16_VFORCE_RANGE_60V;
    const double VIS16_MAX_VDIFF_RANGE = VIS16_MAX_DIFF_VFORCE;
    const double VIS16_MIN_VDIFF_RANGE = -VIS16_MAX_DIFF_VFORCE;
    const double VIS16_MAX_IRANGE = VIS16_IRANGE_300MA;
    const double VIS16_MIN_IRANGE = -VIS16_IRANGE_300MA;
    
    // delay constant number between each two samples in a multi-sample measurement
    const double VIS16_MAX_MEASURE_BANDWIDTH = 250E3;   // in Hz
    const double VIS16_MAX_MEASURE_DELAY = 1.0;         // in Sec
    const double VIS16_MIN_MEASURE_DELAY = 1.0 / VIS16_MAX_MEASURE_BANDWIDTH; // in Sec
    const double VIS16_INVALID_MEAS_VALUE = UTL_FAIL_VALUE;
    
    // default VIS16 memory configuration
    const unsigned int VIS16_TOTAL_MEM_SIZE         = 8192;
    const unsigned int VIS16_WAVEFORM_MEM_DFLT_SIZE = 4096;
    const unsigned int VIS16_MEASURE_MEM_DFLT_SIZE  = 1024;
    const unsigned int VIS16_SAMPLE_MEM_DFLT_SIZE   = 1024;
    const unsigned int VIS16_TMU_MEM_DFLT_SIZE      = 2048;
    const unsigned int VIS16_SAMPLE_MEM_DFLT_SIZE_NEW   = 3072;
    
    const unsigned int VIS16_MAX_MEASURE_SAMPLES_CAPTURE = 7168; // 7K
    const unsigned int VIS16_MAX_MEASURE_SAMPLES_AVERAGE = VIS16_SAMPLES_MAX_AVERAGE;
    const unsigned int VIS16_MIN_MEASURE_SAMPLES = VIS16_SAMPLES_MIN;
    
    const double VIS16_MIN_GATE_TIME   = 0.0;
    
    // fix fix fix ??? check spec
    const unsigned int VIS16_MIN_WAVEFORM_SIZE = 1;
    const unsigned int VIS16_MAX_WAVEFORM_SIZE = 6144; // 6K
    const unsigned int VIS16_MIN_WAVEFORM_LOOP_COUNT = 0;
    const unsigned int VIS16_MAX_WAVEFORM_LOOP_COUNT = UINT_MAX / VIS16_MAX_WAVEFORM_SIZE;
    const double VIS16_MAX_WAVEFORM_SAMPLE_RATE = 625E3;
    const double VIS16_MIN_WAVEFORM_SAMPLE_RATE = 1.0;
    
    // These values come from register(IC_GEN_INCREMENT) description
    const unsigned int VIS16_MAX_RAMP_WAVEFORM_INCREMENT = 256;
    const unsigned int VIS16_MIN_RAMP_WAVEFORM_INCREMENT = 1;

    // These values come from VIS16Type.cpp (s_vRange, s_iRange), it should be updated when VIS16Type is changed.
    const double VIS16_IRANGE_OVH = 1.01862721;
    const double VIS16_WAVEFORM_2V_LSB = 2.079776 / 32768;
    const double VIS16_WAVEFORM_6V_LSB = 6.119776 / 32768;
    const double VIS16_WAVEFORM_20V_LSB = 20.183224 / 32768;
    const double VIS16_WAVEFORM_60V_LSB = 60.944572 / 32768;
    const double VIS16_WAVEFORM_300NA_LSB = 300e-9 * VIS16_IRANGE_OVH / 32768;
    const double VIS16_WAVEFORM_3UA_LSB = 3e-6 * VIS16_IRANGE_OVH / 32768;
    const double VIS16_WAVEFORM_300UA_LSB = 300e-6 * VIS16_IRANGE_OVH / 32768;
    const double VIS16_WAVEFORM_3MA_LSB = 3e-3 * VIS16_IRANGE_OVH / 32768;
    const double VIS16_WAVEFORM_30MA_LSB = 30e-3 * VIS16_IRANGE_OVH / 32768;
    const double VIS16_WAVEFORM_100MA_LSB = 300e-3 * VIS16_IRANGE_OVH / 32768;
    const double VIS16_WAVEFORM_300MA_LSB = 300e-3 * VIS16_IRANGE_OVH / 32768;
    
    const double   PI = 3.1415926;
    const double   VIS16_MIN_SAMPLE_RATE = VIS16_MIN_MEASURE_DELAY;
    
    const double   VIS16_MAX_CLOAD = 1.0E-4;
    const double   VIS16_MIN_CLOAD = 1.0E-11;
    
    const double   VIS16_DEF_BANDW_FREQ = 6000.0;
    
    const double   VIS16_MAX_TIMEOUT     = 120.0;
    const double   VIS16_MIN_TIMEOUT     =   0.0;
    const double   VIS16_DEFAULT_TIMEOUT =   1.0;
    
    const double   VIS16_RLY_ON_DLY_TYP  = 2.57E-03;   // typical relay on delay from Gagik
    const double   VIS16_RLY_OFF_DLY_TYP = 0.1E-03;    // typical relay off delay from Gagik
    const double   VIS16_RLY_ON_DLY_MAX  = 10.0E-03;   // maximum relay on delay from Gagik
    const double   VIS16_RLY_OFF_DLY_MAX = 3.0E-03;    // maximum relay off delay from Gagik
    
    const double   VIS16_DEFAULT_DUTY_CYCLE_CREDIT = 1.0;
    
    const int INVALID_SYNCREF_LINE = -1;

    typedef enum {
        MEAS_TYPE_BIT        = 0x0001,
        MEAS_MODE_BIT        = 0x0002,
        MEAS_RANGE_BIT       = 0x0004,
        MEAS_SAMPLES_BIT     = 0x0008,
        MEAS_DELAY_BIT       = 0x0010,                    // Note: delay between sample
        MEAS_TRIG_BIT        = 0x0020,
        MEAS_FILTER_TYPE_BIT = 0x0040,
        MEAS_FILTER_FREQ_BIT = 0x0080,
        MEAS_SAMPLES_AVERAGE_COUNT_BIT = 0x00100,
        ALL_MEAS_BITS    = MEAS_TYPE_BIT |
                           MEAS_MODE_BIT |
                           MEAS_RANGE_BIT |
                           MEAS_SAMPLES_BIT |
                           MEAS_DELAY_BIT |
                           MEAS_TRIG_BIT  |
                           MEAS_FILTER_TYPE_BIT |
                           MEAS_FILTER_FREQ_BIT |
                           MEAS_SAMPLES_AVERAGE_COUNT_BIT
    } MEAS_FIELD_MODIFIED;

    // This will be used for HW constraints tracking by the pin type
    // interpreter class:
    enum OUTPUT_CURRENT_MODE {
        OUTPUT_CURRENT_MODE_300mA,
        OUTPUT_CURRENT_MODE_100mA
    };

    // properties
    // These are the properties to be used in the setup_structures.
    
    // If the property constraints are not a function of the setup (e.g. range)
    // the UTL_PROPERTY_CONSTANT_CONSTRAINTS bit should be used in the property
    // description and the new type of GetConstraints method should be
    // implemented. In this scenario the base class Validate functions for
    // HW types and pins will pick up the constraints and don't need to be
    // implemented in this class.
    // UTL_PROPERTY_CONSTANT_CONSTRAINTS is default now you specify when there are not constant constraints
    
    template<typename TBase>
    class VIS16_PR_NUM_PM1D : public TBase
    {
        typedef typename TBase::TFund TFund;
        public:
            VIS16_PR_NUM_PM1D(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, TFund mini, TFund maxi, TFund init, int maxResourcesPerBucket) :
                  TBase(propertyId, usageFlags, maxResourcesPerBucket, init), _min(mini), _max(maxi)
            {
                // Intentionally left blank
            }
            void GetConstraints(TFund &mini, TFund &maxi) const { mini = _min; maxi = _max; }
        
        private:
            TFund _min, _max;
    };
    typedef VIS16_PR_NUM_PM1D<UTL_PROPERTY_FLOAT_PM1D> VIS16_PR_FLOAT_PM1D;
    typedef VIS16_PR_NUM_PM1D<UTL_PROPERTY_UNSIGNED_PM1D> VIS16_PR_UNSIGNED_PM1D;

    //////////////////
    // Config
    /////////////////
    
    class VIS16_PR_CONFIG_I : public UTL_PROPERTY_FLOAT_PM1D
    {
        public:
            VIS16_PR_CONFIG_I (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
                  : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxResourcesPerBucket, VIS16_MAX_CURRENT) {}
            void GetConstraints(const utl_IPinML& pins, FloatM1D &mini, FloatM1D &maxi) const;
            void GetConstraints(int hwtype, double &mini, double &maxi) const { mini = VIS16_MIN_CURRENT; maxi = VIS16_MAX_CURRENT; }
    };
    
    typedef UTL_PROPERTY_ENUM_PM1D<VI_CONFIG_MODE> VIS16_PR_CONFIG_MODE;
    
    class VIS16_PR_CONFIG_SETUP : public UTL_PROPERTY_STRUCT_PINML
    {
        public:
            VIS16_PR_CONFIG_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
                  : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
            
            bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
            void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    };

    
    //////////////////
    // Connect
    //////////////////
    
    typedef UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_PATH> VIS16_PR_CONNECT_PATH;
    typedef UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_MODE> VIS16_PR_CONNECT_MODE;
        
    // UOD                                            Diamond VIS16 Legacy
    // VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL)     close(signalID, VIS_KELVIN_LINK )
    //                                                connect(singalID );
    // VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE)    open(signalID, VIS_KELVIN_LINK )
    //                                                connect(signalID );
    // VI.Disconnect(pins)                            open(signalID, VIS_KELVIN_LINK )
    //
    class VIS16_PR_CONNECT_SETUP : public UTL_PROPERTY_STRUCT_PINML
    {
        // Diamondx_DC_PTE section
        enum ConnectCriteriaEnum
        {
            CRITERIA_ID_PATH,  // new value for path
            CRITERIA_ID_MODE,  // new value for mode
        };
        // serialization criteria will be different depending on whether we are
        // connecting local, remote or disconnecting
        UTL_SERIALIZE_CRITERIA ConnectCriteria, DisconnectCriteria;
        
        public:
            VIS16_PR_CONNECT_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags), mRunOnce(true)
            {
                // Intentionally left blank 
            }
            bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
            
            void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
            void initSerializer();
            // methods are public for access by PrCFM
            void ConnectInternal (UTL_SERIALIZER_DMD_ITER &iter, CSCInstrumentType *instrument);
            void DisconnectInternal(utl_IPinML const &pins);

        private:       
            void connectSetup(const utl_IPinML &pins, const UTL_VI_CONNECT_STRUCT &st);
            bool mRunOnce;
    };
    
    class VIS16_PR_SURETEST_SUPPORT : public UTL_PROPERTY_STRUCT_PINML
    {
        public:
            VIS16_PR_SURETEST_SUPPORT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
                : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
            bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
            void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    };
    
    typedef UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> VIS16_PR_TRIGGER_STATUS;
    
    class VIS16_PR_TRIGGER_SYNCREF_LINE : public UTL_PROPERTY_INT_PM1D
    {
        public:
            VIS16_PR_TRIGGER_SYNCREF_LINE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
              : UTL_PROPERTY_INT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, INVALID_SYNCREF_LINE) 
            {
            }
            
            bool Validate(const utl_IPinML& pins, const IntM1D& syncRefLine) const;
    };
    
    class VIS16_PR_TRIGGER_CONNECT : public UTL_PROPERTY_STRUCT_PINML
    {
        public:
            VIS16_PR_TRIGGER_CONNECT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
              : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
            
            bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
            void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    };

    class VIS16_PR_GATE_STATE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_STATE>
    {
        // Diamondx_DC_PTE section
        enum StateCriteria
        {
            CRITERIA_ID_GATE_STATE,  // new value for Gate state
        };
        UTL_SERIALIZE_CRITERIA GateStateCriteria;
        
        public:
            VIS16_PR_GATE_STATE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
            : UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_STATE> (propertyId, usageFlags, maxResourcesPerBucket, VI_GATE_OFF_LOZ)
            {
                AddConstraint(VI_GATE_ON);
                AddConstraint(VI_GATE_OFF_LOZ);
                
                // Configure the serialization criteria for gate state
                GateStateCriteria.AddInt( CRITERIA_ID_GATE_STATE, UTL_CRITERION_SCALAR, this );
            }
            
            void Write (const utl_IPinML& pins, const VIGateStateM1D& value);
            
            // methods are public for access by PrCFM
            void WriteGateStateInternal(UTL_SERIALIZER_DMD_ITER &iter, CSCInstrumentType *instrument, const VIGateStateM1D &value, double &settlingTime);
        
        private:
            void setGateState(CSCInstrumentType *instrument,
                            const csc::SignalID & sigrefID,
                            const VI_GATE_STATE gateState);
    };


    //-------------------------------------------------------------------------------
    // VIS16_PR_CONNECT_STATE_ABUS
    //-------------------------------------------------------------------------------
    
    // valid connection paths: ABUS, analog bus and auxiliary
    typedef UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> VIS16_PR_CONNECT_STATE_ABUS;
    
    //////////////////////////////
    // PinType section
    //////////////////////////////
    
    class VIS16_PIN_TYPE_INTERPRETER : public VI_PIN_TYPE_INTERPRETER
    {
        public:
            VIS16_PIN_TYPE_INTERPRETER(UTL_DRIVER* parent_driver, int hw_type, int maxResourcesPerBucket);
            ~VIS16_PIN_TYPE_INTERPRETER();
        
            virtual void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
        
        private:
            int maxResources;
            int *UsageMap;
    };
    
    static struct {
        int NChans;
        int Mask;
        int ChanOffset;
    } VIS16GangInfo[] = {
        { 1, 0x0, 0 },  // 1 channel
        { 2, 0x1, 16 },  // 2 channels
    };
    
        
    class VIS16_PR_IFORCE : public UTL_PROPERTY_FLOAT_PM1D
    {
        public:
            VIS16_PR_IFORCE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
                  : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, 0.0) {}
            void GetConstraints(int hwtype, double &mini, double &maxi) const { mini = VIS16_MIN_CURRENT; maxi = VIS16_MAX_CURRENT; }
            void GetConstraints(const utl_IPinML& pins, FloatM1D &mini, FloatM1D &maxi) const;
    };
    
    // Clamp
    
    class VIS16_PR_ICLAMP_MIN : public UTL_PROPERTY_FLOAT_PM1D
    {
        public:
            VIS16_PR_ICLAMP_MIN(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
                  : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, 0.0) {}
            void GetConstraints(int hwtype, double &mini, double &maxi) const { mini = VIS16_MIN_CURRENT; maxi = 0.0; }
            void GetConstraints(const utl_IPinML& pins, FloatM1D &mini, FloatM1D &maxi) const;
    };
    
    class VIS16_PR_ICLAMP_MAX : public UTL_PROPERTY_FLOAT_PM1D
    {
        public:
            VIS16_PR_ICLAMP_MAX(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
                  : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, 0.0) {}
            void GetConstraints(int hwtype, double &mini, double &maxi) const { mini = 0.0; maxi = VIS16_MAX_CURRENT; }
            void GetConstraints(const utl_IPinML& pins, FloatM1D &mini, FloatM1D &maxi) const;
    };
    
    // Force
    
    class VIS16_PR_IFORCE_RANGE : public UTL_PROPERTY_FLOAT_PM1D
    {
        public:
            VIS16_PR_IFORCE_RANGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
                  : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxResourcesPerBucket,  VIS16_DEFAULT_IRANGE) {}
            void GetConstraints(const utl_IPinML& pins, FloatM1D &mini, FloatM1D &maxi) const;
            void GetConstraints(int hwtype, double &mini, double &maxi) const { mini = VIS16_MIN_CURRENT; maxi = VIS16_MAX_CURRENT; }
    };
    
    typedef UTL_PROPERTY_ENUM_PM1D<VI_FORCE_TYPE> VIS16_PR_FORCE_TYPE;
    
    typedef UTL_PROPERTY_ENUM_PM1D<VI_MEASURE_TYPE> VIS16_PR_MEASURE_TYPE;
    
    class VIS16_PR_MEASURE_IRANGE : public UTL_PROPERTY_FLOAT_PM1D
    {
        public:
            VIS16_PR_MEASURE_IRANGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
                  : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, VIS16_MAX_IRANGE)
            {}
            void GetConstraints(const utl_IPinML& pins, FloatM1D &mini, FloatM1D &maxi) const;
            void GetConstraints(int hw_type, double &mini, double &maxi) const { mini = VIS16_MIN_IRANGE; maxi = VIS16_MAX_IRANGE; }
    };
    
    
    class VIS16_PR_FORCEV_SETUP : public UTL_PROPERTY_STRUCT_PINML
    {
        // Diamondx_DC_PTE section
        enum ForceSetupCriteria
        {
            CRITERIA_ID_FORCEV_ICLAMP_MAX,    // new value for Iclamp_max
            CRITERIA_ID_FORCEV_ICLAMP_MIN,    // new value for Iclamp_min
            CRITERIA_ID_FORCEV_IRANGE,        // existing MeasureIrange from cache
            CRITERIA_ID_FORCEV_IRANGE_CACHE,  // old value MeasureIrange
            CRITERIA_ID_FORCEV_VFORCE,        // new value for Vforce
            CRITERIA_ID_FORCEV_VFORCE_CACHE,  // old value for vforce
            CRITERIA_ID_FORCEV_VRANGE,        // new value for Vrange
            CRITERIA_ID_FORCEV_FORCE_TYPE,    // new value for force type
            CRITERIA_ID_FORCEV_ICONFIG        // existing ConfigI from cache
        };
        // serialization criteria will be different depending on whether we are
        // connecting local, remote or disconnecting
        UTL_SERIALIZE_CRITERIA ForceVCriteria, ClampVCriteria;
        
        public:
            VIS16_PR_FORCEV_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
              UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags), mRunOnce(true)
            {
            }
            
            bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
            
            void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
            void initSerializer();
            
            bool ValidateForceVWithRange(const utl_IPinMLIter &pinItr, double vforce, double vrange, const double iRange, const unsigned int gangMultiplier, const bool IsCalledFromMclExecutive) const;            
            bool ValidateForceVWithClamps(const utl_IPinMLIter &pinItr, double iclampMin, double iclampMax, double vrange, const unsigned int gangMultiplier, const bool isCalledFromMclExecutive) const;
            void SetForceVWithRange( const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& val);
            void SetForceVWithIClamps( const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& val);
            void SetIClamps( const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& val);
            void SetForceVWithIClampsInternal(UTL_SERIALIZER_DMD_ITER &iter, CSCInstrumentType *instrument, bool isSeqRecording, double &accumulated_time);
            void SetForceVWithRangeInternal(UTL_SERIALIZER_DMD_ITER &iter, CSCInstrumentType *instrument, bool isSeqRecording, double &accumulated_time);
            void SetIClampsInternal(UTL_SERIALIZER_DMD_ITER &iter, CSCInstrumentType *instrument, bool & needToWait);
            bool IsScalarIrangeConfigI(const utl_IPinML &pins) const;
            double getRange(double range) const;

        private:
            bool ValidateForceV(utl_IPinML const &pins, const UTL_VI_FORCEV_SETUP_STRUCT &value) const;        
            bool ValidateForceVWithRangeAndClamps(utl_IPinML const &pins, const UTL_VI_FORCEV_SETUP_STRUCT &value) const;
            bool ValidateForceVWithRange(utl_IPinML const &pins, const UTL_VI_FORCEV_SETUP_STRUCT &value) const;
            bool ValidateDefaultIClampConstraints(utl_IPinML const &pins, const UTL_VI_FORCEV_SETUP_STRUCT &value) const;
            bool mRunOnce;
    };

    
    class VIS16_PR_FORCEI_SETUP : public UTL_PROPERTY_STRUCT_PINML
    {
        // Diamondx_DC_PTE section
        enum ForceSetupCriteria
        {
            CRITERIA_ID_FORCEI_VCLAMP_MAX, // new value for Vclamp_max
            CRITERIA_ID_FORCEI_VCLAMP_MIN, // new value for Vclamp_min
            CRITERIA_ID_FORCEI_IFORCE,  // new value for Iforce
            CRITERIA_ID_FORCEI_IFORCE_CACHE,  // old value for Iforce
            CRITERIA_ID_FORCEI_IRANGE,  // new value for Irange
            CRITERIA_ID_FORCEI_ICONFIG, // existing ConfigI from cache
            CRITERIA_ID_FORCEI_FORCE_TYPE, // new value for force type
        };
        // serialization criteria will be different depending on whether we are
        // connecting local, remote or disconnecting
        UTL_SERIALIZE_CRITERIA ForceICriteria, ClampICriteria;
    
        public:
            VIS16_PR_FORCEI_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
              UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags), mRunOnce(true)
            {
            }
            
            bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
            bool ValidateForceI(const utl_IPinMLIter &pinItr, const double iforce, unsigned int gangMultiplier, const double clampMax, const double clampMin) const;
            bool ValidateForceIWithRange(const utl_IPinMLIter &pinItr, const double force, const double range, unsigned int gangMultiplier, bool isCalledFromMclExecutive, double VClampMax, double VClampMin) const;
            bool ValidateForceIWithClamps(const utl_IPinMLIter &pinItr, const double iforce, const double irange, const double clampMax, const double clampMin, unsigned int gangMultiplier, bool isCalledFromMclExecutive) const;
            bool ValidateVClamps(const utl_IPinMLIter &pinItr, const double irange, unsigned int gangMultiplier, const double VClampMax, const double VClampMin) const;

            void SetForceIWithRangeInternal(UTL_SERIALIZER_DMD_ITER &iter, CSCInstrumentType *instrument, bool isCalledFromMclExecutive, double &accumulated_time);            
            void SetForceIWithVClampsInternal(UTL_SERIALIZER_DMD_ITER &iter, CSCInstrumentType *instrument, bool isCalledFromMclExecutive, double &accumulated_time); 
            void SetVClampsInternal(UTL_SERIALIZER_DMD_ITER &iter, CSCInstrumentType *instrument, bool isCalledFromMclExecutive, double &accumulated_time);
            
            void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
            void initSerializer();
            double getRange(double range) const;
            void   updateCompensation(utl_IPinML const &pins, FloatM1D const &iRangeM1D ) const;
            bool IsScalarVClampMaxVClampMinConfigI(const utl_IPinML &pins) const;
            bool IsScalarIrangeConfigI(const utl_IPinML &pins) const;
            
        private:
            bool mRunOnce;
            bool ValidateForceI(utl_IPinML const &pins, const UTL_VI_FORCEI_SETUP_STRUCT &value) const;        
            bool ValidateForceIWithClamps(utl_IPinML const &pins, const UTL_VI_FORCEI_SETUP_STRUCT &value) const;
            bool ValidateForceIWithRange(utl_IPinML const &pins, const UTL_VI_FORCEI_SETUP_STRUCT &value) const;        
            bool ValidateVClamps(utl_IPinML const &pins, const UTL_VI_FORCEI_SETUP_STRUCT &value) const;           
    };
    
    //--- COMPENSATION -----
    
    // UOD                                Diamond Legacy (CSCSlewRateSetting)
            // VI_COMP_MIN_RISE_TIME              SLEW_FAST
    // VI_COMP_MIN_SETTLING_TIME          SLEW_NORMAL
            // VI_COMP_MIN_OVERSHOOT              SLEW_SLOW
    // VI_COMP_MIN_RESISTANCE             N/A
    typedef UTL_PROPERTY_ENUM_PM1D<VI_COMPENSATION_TYPE> VIS16_PR_COMPENSATIONV_TYPE;
    
    class VIS16_PR_BANDWIDTH_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
    {
        // Diamondx_DC_PTE section
        enum BWFrequencySetupCriteria
        {
            CRITERIA_ID_BW_FREQ, // new value for Bandwidth Frequency
            CRITERIA_ID_VRANGE,  // existing Vrange from cache
        };
    
        UTL_SERIALIZE_CRITERIA BWFreqCriteria;
    
        public:
            VIS16_PR_BANDWIDTH_FREQUENCY(VI_PR propertyID, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
                  : UTL_PROPERTY_FLOAT_PM1D(propertyID, usageFlags, maxResourcesPerBucket, VIS16_DEF_BANDW_FREQ), mRunOnce(true)
            {
            }
            
            void Write (utl_IPinML const &pins, FloatM1D const &value);
            void initSerializer();
        private:
            bool mRunOnce;
    };
    

    class VIS16_PR_DEFAULT_BANDWIDTH : public UTL_PROPERTY_INT_PINML
    {
        public:
            VIS16_PR_DEFAULT_BANDWIDTH (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
                    : UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {}
            void Write(const utl_IPinML& pins, const int& value);
    };

    class VIS16_PR_BANDWIDTHV_SETUP : public UTL_PROPERTY_STRUCT_PINML
    {
        // Diamondx_DC_PTE section
		enum BandwidthSetupCriteria
		{
			CRITERIA_ID_COMP_TYPE,	// new value for Compensation Type
			CRITERIA_ID_LOAD,		// new value for Load
			CRITERIA_ID_VRANGE,		// existing Vrange from cache
			CRITERIA_ID_IRANGE		// existing Irange from cache
		};

		UTL_SERIALIZE_CRITERIA BandwidthCriteria;

        public:
            VIS16_PR_BANDWIDTHV_SETUP( VI_PR propertyID,  UTL_PROPERTY_DESCRIPTION usageFlags)
                : UTL_PROPERTY_STRUCT_PINML( propertyID, usageFlags), mRunOnce(true) {}
            bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
            void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
            void initSerializer();
        private:
            bool mRunOnce;
    };

    
    ////////////////////
    // --- Measure ---
    ////////////////////
    
    class VIS16_PR_MEASURE_INITIALIZE : public UTL_PROPERTY_INT_PINML
    {
        // Diamondx_DC_PTE section
        enum MeasureInitializeCriteria
        {
            CRITERIA_ID_MEAS_VRANGE,  // existing Measure Vrange value from cache
            CRITERIA_ID_MEAS_VDIFF_RANGE, // existing Measure Vdiff range value from cache
            CRITERIA_ID_MEAS_IRANGE,  // existing Measure Irange value from cache
            CRITERIA_ID_FORCE_VRANGE,  // existing Force Vrange value from cache
            CRITERIA_ID_FORCE_IRANGE,  // existing Force Irange value from cache
            CRITERIA_ID_FORCE_TYPE,   // existing Force Type value from cache
            CRITERIA_ID_MEAS_TYPE,   // existing Measure Type value from cache
            CRITERIA_ID_VFORCE,    // existing Vforce value from cache
            CRITERIA_ID_IFORCE,    // existing Iforce value from cache
        };
    
        UTL_SERIALIZE_CRITERIA MeasInitCriteria;

        public:
            VIS16_PR_MEASURE_INITIALIZE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
              : UTL_PROPERTY_INT_PINML(propertyId, usageFlags ), mRunOnce(true)
            {
            }
        
            void Write(const utl_IPinML& pins, const int& value);
            void initSerializer();
        private:
            bool mRunOnce;
            void setMeasInit(
                      CSCInstrumentType *instrument,
                      csc::SignalID const & sigrefID,
                      VI_FORCE_TYPE   forceType,
                      VI_MEASURE_TYPE measType,
                      double const & force,
                      double const & actualForceRange,
                      double const & actualMeasRange   );
    };

    class VIS16_PR_MEASURE_CLEAR : public UTL_PROPERTY_INT_PINML
    {
        public:
        VIS16_PR_MEASURE_CLEAR(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
          : UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {}
        
        void Write (const utl_IPinML& pins, const int& value);
    };
    
    //  Unison Enum(VI_MEASURE_MODE)    Legacy Diamond Enum ( CSC::DMD::CSCSampleMode )
    //  VI_MEASURE_AVERAGE              SAMPLE_AVERAGE
    //  VI_MEASURE_SAMPLE               SAMPLE_CAPTURE
    typedef UTL_PROPERTY_ENUM_PM1D<VI_MEASURE_MODE> VIS16_PR_MEASURE_MODE;
    
    // Unison Enum(VI_FILTER_TYPE)          Legacy Diamond Enum
    // VI_FILTER_BYPASS                     VIS16_NO_FILTER
    // VI_FILTER_LOW_PASS                   VIS16_SLOW_FILTER (5  KHz )
    //                                      VIS16_FAST_FILTER (21 KHz )
    typedef UTL_PROPERTY_ENUM_PM1D<VI_FILTER_TYPE> VIS16_PR_MEASURE_FILTER_TYPE;
    
    class VIS16_PR_MEASURE_METHOD : public UTL_PROPERTY_ENUM_S<UTL::MEASURE_METHOD>
    {
        public:
        VIS16_PR_MEASURE_METHOD(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
          : UTL_PROPERTY_ENUM_S<UTL::MEASURE_METHOD> (propertyId, usageFlags, UTL::MEASURE_PARALLEL)
        {
          AddConstraint(MEASURE_PARALLEL);
          AddConstraint(MEASURE_SERIAL);
        }
    };

  
    class VIS16_PR_READ_MEASURE_AVERAGE : public UTL_PROPERTY_FLOAT_PM1D
    {
        public:
        VIS16_PR_READ_MEASURE_AVERAGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
          : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, 0.0 )  {}
        
        void Read(const utl_IPinML& pins, FloatM1D& results);
    };

    class VIS16_PR_READ_MEASURE_SAMPLES : public UTL_PROPERTY_FLOAT_PM2D
    {
        public:
        VIS16_PR_READ_MEASURE_SAMPLES(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
          : UTL_PROPERTY_FLOAT_PM2D(propertyId, usageFlags) {}
        
        void Read(const utl_IPinML& pins, FloatM2D& results);
    };

    class VIS16_PR_READ_MEASURE_COUNT : public UTL_PROPERTY_UNSIGNED_PM1D
    {
    public:
        VIS16_PR_READ_MEASURE_COUNT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
          : UTL_PROPERTY_UNSIGNED_PM1D(propertyId, usageFlags, maxResourcesPerBucket, 0)  {}
        
        void Read(const utl_IPinML& pins, UnsignedM1D& results);
    };

    class VIS16_PR_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
    {
        // Diamondx_DC_PTE section
        enum StartMeasCriteria
        {
            CRITERIA_ID_SM_DELAY,    // startMeasure
            CRITERIA_ID_SM_DELAY_CACHE,    // startMeasure
            CRITERIA_ID_SM_FORCE_TYPE,   // startMeasure
            CRITERIA_ID_SM_TRIG_START_STATUS, // startMeasure
            CRITERIA_ID_SM_TRIG_STEP_STATUS, // startMeasure
            CRITERIA_ID_SM_TRIG_START_SYNCREFL, // startMeasure
            CRITERIA_ID_SM_ICLAMP_MAX,   // startMeasure
            CRITERIA_ID_SM_ICLAMP_MIN,   // startMeasure
            CRITERIA_ID_SM_SAMPLAVCOUNT,  // startMeasure
            CRITERIA_ID_SM_MEAS_TYPE,   // startMeasure
            CRITERIA_ID_SM_MEAS_RANGE,   // startMeasure
            CRITERIA_ID_SM_MEAS_RANGE_CACHE,   // startMeasure
            CRITERIA_ID_SM_FORCEV_RANGE,   // startMeasure
            CRITERIA_ID_SM_FORCEI_RANGE,   // startMeasure
            CRITERIA_ID_SM_MEAS_MODE,   // startMeasure
            CRITERIA_ID_SM_SAMPLES,    // startMeasure
            CRITERIA_ID_SM_TRIG_STEP_SYNCREFL, // startMeasure
        };
        UTL_SERIALIZE_CRITERIA DelayCriteria;
    
        enum MeasAvSCriteria
        {
            CRITERIA_ID_MAS_DELAY,    // startMeasure
            CRITERIA_ID_MAS_FORCE_TYPE,   // startMeasure
            CRITERIA_ID_MAS_ICLAMP_MAX,   // startMeasure
            CRITERIA_ID_MAS_ICLAMP_MIN,   // startMeasure
            CRITERIA_ID_MAS_SAMPLAVCOUNT,  // startMeasure
            CRITERIA_ID_MAS_MEAS_TYPE,   // startMeasure
            CRITERIA_ID_MAS_MEAS_RANGE,   // startMeasure
            CRITERIA_ID_MAS_FORCE_RANGE,   // startMeasure
            CRITERIA_ID_MAS_MEAS_MODE,   // startMeasure
            CRITERIA_ID_MAS_SAMPLES,    // startMeasure
        };
    
        enum StartMeasAtomicCriteria
        {
            CRITERIA_ID_SMA_FORCE_TYPE,   // startAtomic
            CRITERIA_ID_SMA_TRIG_START_STATUS, // startAtomic
            CRITERIA_ID_SMA_TRIG_STEP_STATUS, // startAtomic
            CRITERIA_ID_SMA_SAMPLAVCOUNT,  // startAtomic
            CRITERIA_ID_SMA_MEAS_TYPE,   // startAtomic
            CRITERIA_ID_SMA_MEAS_MODE,   // startAtomic
            CRITERIA_ID_SMA_MEAS_MODE_CACHE,   // startAtomic
            CRITERIA_ID_SMA_SAMPLES,   // startAtomic
            CRITERIA_ID_SMA_MEAS_RANGE,   // startAtomic
            CRITERIA_ID_SMA_FORCE_RANGE,  // startAtomic
        };
    
        enum SetMeasFilterCriteria
        {
            CRITERIA_ID_SMF_FILTER_TYPE,
            CRITERIA_ID_SMF_FILTER_FREQ,
        };
    
        enum SetMeasRangeCriteria
        {
            CRITERIA_ID_SMR_FORCE_TYPE,
            CRITERIA_ID_SMR_MEAS_TYPE,
            CRITERIA_ID_SMR_MEAS_RANGE,
            CRITERIA_ID_SMR_MEAS_RANGE_CACHE,
            CRITERIA_ID_SMR_CLAMP_VMAX,
            CRITERIA_ID_SMR_CLAMP_VMIN,
            CRITERIA_ID_SMR_CLAMP_IMAX,
            CRITERIA_ID_SMR_CLAMP_IMIN,
            CRITERIA_ID_SMR_FORCE_I,
            CRITERIA_ID_SMR_MEAS_TYPE_CACHE,
        };

    public:
        VIS16_PR_MEASURE_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
          : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags), mRunOnce(true)
          {
          }
    
        bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const; 
#ifdef UNUSED_CODE        
        bool waitForSerializeMeas(unsigned int slot,
                                  unsigned int chan,
                                  FloatS timeoutS,
                                  int samples,
                                  bool firstMeas[]);
#endif // UNUSED_CODE    
        void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
        void initSerializer();
        void SetMeasureVRangeInternal(UTL_SERIALIZER_DMD_ITER &iter, CSCInstrumentType *instrument);
        void SetMeasureIRangeInternal(UTL_SERIALIZER_DMD_ITER &iter, CSCInstrumentType *instrument, bool & needToWait);
        void setMeasureSamplesInternal( const utl_IPinML& pins, unsigned int measSamples);
        void startAtomicMeasureInternal( UTL_SERIALIZER_DMD_ITER &iter, CSCInstrumentType *instrument, VI_MEASURE_TYPE mtype, bool valuesFromCache = true );

    private:
        bool mRunOnce;
        void checkCache(int inst,
                        VI_MEASURE_TYPE measType,
                        VI_MEASURE_MODE measMode,
                        unsigned int    &measFieldModified);
    
        void checkCache(const int inst,
                        const VI_MEASURE_TYPE &measType,
                        const double          actualRange,
                        const VI_MEASURE_MODE &measMode,
                        const unsigned int    measSamples,
                        const unsigned int    samplesAverageCount,
                        const double          measDelay,
                        unsigned int   &measFieldModified);
    
        void setMeasure( CSCInstrumentType *instrument,
                         csc::SignalID const & sigrefID,
                         VI_FORCE_TYPE forceType,
                         double iClampMax,
                         double iClampMin,
                         VI_MEASURE_TYPE measType,
                         const double actualRange,
                         VI_MEASURE_MODE measMode,
                         unsigned int measSamples,
                         unsigned int samplesAverageCount,
                         const double measDelay,
                         CONNECT_STATE trigStatus,
                         CONNECT_STATE trigStepStatus,
                         int trigSyncRefLine,
                         unsigned int measFieldModified );
    
        void setDiffMeasure( CSCInstrumentType *instrument,
                             csc::SignalID const & sigrefID,
                             csc::SignalID const & refSigrefID,
                             VI_FORCE_TYPE forceType,
                             VI_MEASURE_TYPE measType,
                             const double actualRange,
                             VI_MEASURE_MODE measMode,
                             unsigned int measSamples,
                             unsigned int samplesAverageCount,
                             const double measDelay,
                             CONNECT_STATE trigStatus,
                             CONNECT_STATE trigStepStatus,
                             int trigSyncRefLine,
                             unsigned int measFieldModified );
    
        void setAtomicMeasure( CSCInstrumentType *instrument,
                               const csc::SignalID & sigrefID,
                               VI_FORCE_TYPE forceType,
                               VI_MEASURE_TYPE measType,
                               const double actualRange,
                               VI_MEASURE_MODE measMode,
                               unsigned int measSamples,
                               unsigned int samplesAverageCount,
                               CONNECT_STATE trigStatus,
                               CONNECT_STATE trigStepStatus,
                               unsigned int measFieldModified );
    
        void setAtomicDiffMeasure( CSCInstrumentType *instrument,
                               const csc::SignalID & sigrefID,
                               csc::SignalID const & refSigrefID,
                               VI_FORCE_TYPE forceType,
                               VI_MEASURE_TYPE measType,
                               const double actualRange,
                               VI_MEASURE_MODE measMode,
                               unsigned int measSamples,
                               unsigned int samplesAverageCount,
                               CONNECT_STATE trigStatus,
                               CONNECT_STATE trigStepStatus,
                               unsigned int measFieldModified );
    
        void updateCache( const int inst, const utl_PinSRec& pin_rec,
                          const VI_MEASURE_TYPE &measType,
                          const double actualRange,
                          const VI_MEASURE_MODE &measMode,
                          const unsigned int measSamples,
                          const unsigned int samplesAverageCount,
                          const double measDelay,
                          const unsigned int measFieldModified );
    
        void updateCache( const int inst,
                          const VI_MEASURE_TYPE measType,
                          const VI_MEASURE_MODE measMode,
                          const unsigned int measFieldModified );
    
        void setMeasureVRange( const utl_IPinML& pins,
                              const UTL_VI_MEASURE_SETUP_STRUCT &st );
                              
        void setMeasureIRange( const utl_IPinML& pins,
                              const UTL_VI_MEASURE_SETUP_STRUCT &st );
    
        void setMeasureDelay( const utl_IPinML& pins,
                              const UTL_VI_MEASURE_SETUP_STRUCT &st );
    
        void setMeasureFilter( const utl_IPinML& pins,
                               const UTL_VI_MEASURE_SETUP_STRUCT& st );
    
        bool isValidMeasureSamples( VI_MEASURE_MODE measMode,
                                            unsigned int measSamples,
                                            unsigned int samplesAverageCount,
                                    CONNECT_STATE trigStatus );
    
        bool setSamplesMemCfg(const utl_IPinML& pins,
                              const VIMeasureModeM1D& measModesM1D,
                              const UnsignedM1D& measSamplesM1D,
                              const UnsignedM1D& samplesAverageCountM1D,
                              const ConnectStateM1D trigStepStatusesM1D);
    

        void setMeasureSamples( const utl_IPinML& pins,
                                const UTL_VI_MEASURE_SETUP_STRUCT& st );
    
         void setMeasureSamplesAverageCount( const utl_IPinML& pins,
                                             const UTL_VI_MEASURE_SETUP_STRUCT& st );
    
        void startMeasure( const utl_IPinML& pins,
                           const UTL_VI_MEASURE_SETUP_STRUCT &st );
    
        void startMeasureDiff( const utl_IPinML& pins,
                           const UTL_VI_MEASURE_SETUP_STRUCT &st );
    
        void startAtomicMeasure( const utl_IPinML& pins,
                                 const UTL_VI_MEASURE_SETUP_STRUCT &st );
    
        void startAtomicMeasureDiff( const utl_IPinML& pins,
                                 const UTL_VI_MEASURE_SETUP_STRUCT &st );
    
        // for MeasureVAverage and MeasureVSampeles
        void measureAvgSamples( const utl_IPinML& pins,
                                const UTL_VI_MEASURE_SETUP_STRUCT &st );
    
        void measureAvgSamplesDiff( const utl_IPinML& pins,
                                const UTL_VI_MEASURE_SETUP_STRUCT &st );
    
        void createSMCriteria( const UTL_VI_MEASURE_SETUP_STRUCT &st, UTL_SERIALIZE_CRITERIA & Criteria );
    };
    
    //////////////////////////////
    // Waveform Section
    //////////////////////////////

    class VIS16_PR_WAVEFORM_RANGE : public UTL_PROPERTY_FLOAT_PM1D
    {
    public:
        VIS16_PR_WAVEFORM_RANGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
          : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, VIS16_DEFAULT_VRANGE) {}
        void GetConstraints(const utl_IPinML& pins, FloatM1D &mini, FloatM1D &maxi) const;
    };

    class VIS16_PR_WAVEFORM_LOAD : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
        VIS16_PR_WAVEFORM_LOAD(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
          : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
        
        bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
        void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    
    private:
        bool getWaveformRange(UTL_VI_WAVEFORM_LOAD_STRUCT const & st, FloatM& rangeM) const;
        void getWaveformSamples(UTL_VI_WAVEFORM_LOAD_STRUCT const & st, UnsignedM & samplesM) const;
        void sineWaveLoad( const utl_IPinML& pins, const UTL_DSP_WAVEFORM& waveform );
        void arbWaveLoad ( const utl_IPinML& pins, const UTL_DSP_WAVEFORM& waveform, const FloatM1D &waveData );
        void trgWaveLoad ( const utl_IPinML& pins, const UTL_DSP_WAVEFORM& waveform, const FloatM1D &waveData );
        void rampWaveLoad( const utl_IPinML& pins, const UTL_DSP_WAVEFORM& waveform );
        bool getNextMemLoc(const utl_IPinML& pins, const std::string& currWaveformName,
                       const UnsignedM& samplesM, UnsignedM1D& memLocsM1D);
        bool loadWaveMemMap(const utl_IPinML& pins, const std::string& currWaveformName,
                       const UnsignedM& samplesM, UnsignedM1D& memLocsM1D);
    };

    class VIS16_PR_WAVEFORM_PREPARE : public UTL_PROPERTY_INT_PINML
    {
    public:
        VIS16_PR_WAVEFORM_PREPARE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
          : UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {}
        
        bool Validate(utl_IPinML const &pins, int const &value) const;
        void Write(utl_IPinML const &pins, int const &value);
        
    private:
        void getWaveformSamples(utl_IPinML const &pins, UTL_DSP_WAVEFORM *waveform, UnsignedM & samplesM) const;
        
        void setPrepareWaveform(UTL_DSP_WAVEFORM  * utlDspWaveform,
                                CSCInstrumentType *instrument,
                                csc::SignalID const & sigrefID,
                                VI_FORCE_TYPE const forceType,
                                double const & sampleRate,
                                unsigned int const loopCount,
                                CONNECT_STATE trigStatus,
                                bool extStep,
                                unsigned int const startAddress,
                                unsigned int const stopAddress);
        
        UnsignedM1D getWaveformStartAddress( utl_IPinML const &pins,
                                        UTL_DSP_WAVEFORM  * dspWaveform,
                                            std::string const & waveformName );
        unsigned int getRampWaveformIncrementRegValue(UTL_DSP_RAMP_WAVEFORM const *rmpWaveform, utl_IPinMLIter const &pinItr) const;
    };

    class VIS16_PR_WAVEFORM_START : public UTL_PROPERTY_INT_PINML
    {
    public:
        VIS16_PR_WAVEFORM_START(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
          : UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {}
        
        void Write (const utl_IPinML& pins, const int& value);
    };

    class VIS16_PR_WAVEFORM_STOP : public UTL_PROPERTY_INT_PINML
    {
    public:
        VIS16_PR_WAVEFORM_STOP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
          : UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {}
        
        void Write (const utl_IPinML& pins, const int& value);
    };

    class VIS16_PR_WAVEFORM_DELETE : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
        VIS16_PR_WAVEFORM_DELETE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
          : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
        
        bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
        void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
        bool deleteWaveformMem(const utl_IPinML& pins, const std::string &waveformName);
    };

    class VIS16_PR_WAVEFORM_SETUP_READ : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
        VIS16_PR_WAVEFORM_SETUP_READ(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
          : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
        
        bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
        void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    };

    struct VIS16_WAVEMEM_CFG {
        VIS16_WAVEMEM_CFG() : m_uiCurrLoc(0), m_uiSize(0) { }
        VIS16_WAVEMEM_CFG( unsigned int uiLoc, unsigned int uiSize ) :
                  m_uiCurrLoc( uiLoc ), m_uiSize( uiSize ), m_wave_gen( vis16::Arbitrary) { }
        VIS16_WAVEMEM_CFG( unsigned int uiLoc, unsigned int uiSize, vis16::CSCVIS16Waveforms waveGenType ) :
                  m_uiCurrLoc( uiLoc ), m_uiSize( uiSize ), m_wave_gen( waveGenType) { }
        
        unsigned int m_uiCurrLoc;
        unsigned int m_uiSize;
        vis16::CSCVIS16Waveforms m_wave_gen;
    };

    class VIS16_MEM_CFG {
    public:
        static VIS16_MEM_CFG* getInstance(int maxResources);
        
        bool DeleteWaveformMem( int inst, const std::string &waveformName );
        bool GetNextLoc( const int instance,
                   const std::string &waveformName,
                       unsigned int uiWaveSize,
                       unsigned int &uiNextLoc  );
        
        bool LoadWaveInstance( const int instance,
                         const std::string &waveformName,
                             vis16::CSCVIS16Waveforms waveformGenType,
                             unsigned int uiWaveSize,
                             unsigned int uiNextLoc,
                           bool &bWaveCfgChanged );
        
        bool setSamplesCfg(int instance,
                            unsigned int measSamples,
                            unsigned int samplesAverageCount,
                            CONNECT_STATE trigStepStatus,
                            bool &bMemCfgChanged);
        
        unsigned int GetWaveMemStartLoc ( const int instance, const std::string &waveformName );
        unsigned int GetWaveMemBlkSize  ( int instance, const std::string &waveformName );
        
        void ChangeReqWaveMem(int instance);
        
        unsigned int GetWaveMemSize( int instance );
        unsigned int GetMeasMemSize( int instance );
        unsigned int GetSampMemSize( int instance );
        
        bool isValidMeasMem( int instance );
        bool isValidSampMem( int instance );
        
        void ClearWaveMem(int instance);
    
    private:
        VIS16_MEM_CFG(int maxResources);
        ~VIS16_MEM_CFG();
        
        int maxResources;
        unsigned int *m_uiWaveMem;
        unsigned int *m_uiMeasMem;
        unsigned int *m_uiSampMem;
        unsigned int *m_uiTMUMem;
        unsigned int *m_reqWaveMem;
        unsigned int *m_reqMeasMem;
        unsigned int *m_reqSampMem;
        unsigned int *m_reqTMUMem;
        std::map<std::string, VIS16_WAVEMEM_CFG*> *m_mapWaveMem;
    };
        
    static VIForceTypeS  WaveformForceType  = VI_FORCE_V;
    
    ////////////////////////////////////////////////////////////////////
    //  ABUS_CONNECT_SETUP

    class VIS16_PR_ABUS_CONNECT_SETUP : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
        VIS16_PR_ABUS_CONNECT_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
          : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
        
          void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    };

    enum VIS16_ABUS_CONNECTION_ID
    {
        //VIS16_ABUS_CONNECTION_ABUS_LOCAL,       // not supported
        //VIS16_ABUS_CONNECTION_ABUS_REMOTE,      // not supported
        //VIS16_ABUS_CONNECTION_ABUS_REMOTE_HIZ,  // not supported
        //VIS16_ABUS_CONNECTION_ABUS_VM,          // not supported
        VIS16_ABUS_CONNECTION_CALBUS_LOCAL_HF,    // supported - only cal bus is supported in legacy driver
        VIS16_ABUS_CONNECTION_CALBUS_LOCAL_HFLF   // supported - only cal bus is supported in legacy driver
    };
    
    class VIS16_PR_ABUS_CONNECT_QUERY : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
        VIS16_PR_ABUS_CONNECT_QUERY (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
        : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
        
        void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
    };

    ////////////////////////////
    // Ripple
    ////////////////////////////
    
    typedef UTL_PROPERTY_ENUM_PM1D<VI_RIPPLE_CONNECT_PATH> VIS16_PR_RIPPLE_CONNECT_PATH;
    typedef UTL_PROPERTY_ENUM_PM1D<VI_RIPPLE_MODE>         VIS16_PR_RIPPLE_MODE; 
    
    class VIS16_PR_CONNECT_RIPPLE_SETUP : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
        VIS16_PR_CONNECT_RIPPLE_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
          : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
        
        bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
        void  Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    };
    
    
    //////////////////////////////
    // Misc
    /////////////////////////////

    class VIS16_PR_TIMEOUT : public UTL_PROPERTY_FLOAT_S
    {
    public:
        VIS16_PR_TIMEOUT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
          : UTL_PROPERTY_FLOAT_S (propertyId, usageFlags, VIS16_DEFAULT_TIMEOUT) {}
        void GetConstraints (double &mini, double &maxi) const { mini = VIS16_MIN_TIMEOUT; maxi = VIS16_MAX_TIMEOUT; }
    };

    class VIS16_PR_WAIT : public UTL_PROPERTY_BOOL_PM1D
    {
    public:
        VIS16_PR_WAIT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
          : UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags, maxResourcesPerBucket, false) {}
        
        void Read (const utl_IPinML& pins, BoolM1D& value);
    };

    class VIS16_PR_WAIT_FOR_CHARGE : public UTL_PROPERTY_BOOL_PM1D
    {
    public:
        VIS16_PR_WAIT_FOR_CHARGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
          : UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags, maxResourcesPerBucket, false) {}
        
        void Read (const utl_IPinML& pins, BoolM1D& value);
    };

    class VIS16_PR_ALARM_STATUS : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
        VIS16_PR_ALARM_STATUS (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
        : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
        
        void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
    };

    class VIS16_PR_DUTY_CYCLE_CREDIT : public UTL_PROPERTY_FLOAT_PM1D
    {
    public:
        VIS16_PR_DUTY_CYCLE_CREDIT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
          : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, VIS16_DEFAULT_DUTY_CYCLE_CREDIT) {}
        
        void Read(const utl_IPinML& pins, FloatM1D& value);
    };

    class VIS16_PR_RAILSV_SETUP : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
        VIS16_PR_RAILSV_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
          : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
        
        bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const { return true; }
        void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) {}
    };
        
    class VIS16_PR_INITIALIZE : public UTL_PROPERTY_INT_PINML
    {
    public:
        VIS16_PR_INITIALIZE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
          : UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {}
        
        void Write (const utl_IPinML& pins, const int& value);
    
    private:
        void setInit(CSCInstrumentType *instrument, csc::SignalID const & sigrefID, const int dmdSite);
    };
    
    class VIS16_PR_CLEAR_INSTRUMENT_PTR : public UTL_PROPERTY_INT_PINML
    {
    public:
        VIS16_PR_CLEAR_INSTRUMENT_PTR (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
          : UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {}
        
        void Write (const utl_IPinML& pins, const int& value)
        {
            VI_VIS16_DRIVER::ClearInstrumentPtr();
        }
    };
    
    ////////////////  Config ///////////////////////////
    
    extern VIS16_PR_FLOAT_PM1D           *PRConfigV;
    extern VIS16_PR_CONFIG_I             *PRConfigI;
    extern VIS16_PR_CONFIG_MODE          *PRConfigMode;

    ////////////////  Connect  /////////////////////////
    
    extern VIS16_PR_CONNECT_PATH         *PRconnectPath;
    extern VIS16_PR_CONNECT_MODE         *PRconnectModeHs;
    extern VIS16_PR_CONNECT_MODE         *PRconnectModeLs;
    extern VIS16_PR_CONNECT_SETUP        *PRConnectSetup;

    extern VIS16_PR_GATE_STATE           *PRGateState;
    extern VIS16_PR_TRIGGER_STATUS       *PRMeasureTrigStatusStart;
    extern VIS16_PR_TRIGGER_STATUS       *PRMeasureTrigStatusStep;
    extern UTL_PROPERTY_STRING_PM1D      *PRMeasureTrigSyncRefStart;
    extern UTL_PROPERTY_STRING_PM1D      *PRMeasureTrigSyncRefStep;
    extern VIS16_PR_TRIGGER_STATUS       *PRSourceTrigStatusStart;
    extern VIS16_PR_TRIGGER_STATUS       *PRSourceTrigStatusStep;
    extern UTL_PROPERTY_STRING_PM1D      *PRSourceTrigSyncRefStart;
    extern UTL_PROPERTY_STRING_PM1D      *PRSourceTrigSyncRefStep;
    
    extern VIS16_PR_TRIGGER_SYNCREF_LINE *PRSourceTrigSyncRefLineStart;
    extern VIS16_PR_TRIGGER_SYNCREF_LINE *PRSourceTrigSyncRefLineStep;
    extern VIS16_PR_TRIGGER_SYNCREF_LINE *PRMeasureTrigSyncRefLineStart;
    extern VIS16_PR_TRIGGER_SYNCREF_LINE *PRMeasureTrigSyncRefLineStep;
    
    extern VIS16_PR_CONNECT_STATE_ABUS   *Vis16ConnectStateABUS;
    extern VIS16_PR_FLOAT_PM1D           *PRforceV;
    extern VIS16_PR_IFORCE               *PRforceI;
    extern VIS16_PR_FLOAT_PM1D           *PRforceVrange;
    extern VIS16_PR_IFORCE_RANGE         *PRforceIrange;
    extern VIS16_PR_FLOAT_PM1D           *PRforceVclampMin;
    extern VIS16_PR_FLOAT_PM1D           *PRforceVclampMax;
    extern VIS16_PR_ICLAMP_MIN           *PRforceIclampMin;
    extern VIS16_PR_ICLAMP_MAX           *PRforceIclampMax;
    extern VIS16_PR_FORCE_TYPE           *PRforceType;
    extern VIS16_PR_MEASURE_TYPE         *PRMeasType;
    extern VIS16_PR_FLOAT_PM1D           *PRMeasVRange;
    extern VIS16_PR_FLOAT_PM1D           *PRMeasVdiffRange;
    extern VIS16_PR_MEASURE_IRANGE       *PRMeasIRange;
    extern VIS16_PR_FORCEV_SETUP         *PRForceVSetup;
    extern VIS16_PR_FORCEI_SETUP         *PRForceISetup;
    extern VIS16_PR_COMPENSATIONV_TYPE   *PRCompVType;
    extern VIS16_PR_FLOAT_PM1D           *PRCompVCLoad;
    extern VIS16_PR_BANDWIDTH_FREQUENCY  *PRCompBandWidth_freq;
    extern VIS16_PR_BANDWIDTHV_SETUP     *PRBandWidthVSetup;
    extern VIS16_PR_FLOAT_PM1D           *PRMeasDelay;
    extern UTL_PROPERTY_FLOAT_PM1D       *PRInvalidMeasValue;
    extern VIS16_PR_MEASURE_INITIALIZE   *PRMeasInitialize;
    extern VIS16_PR_MEASURE_CLEAR        *PRMeasClear;
    extern VIS16_PR_MEASURE_MODE         *PRMeasMode;
    extern VIS16_PR_MEASURE_FILTER_TYPE  *PRMeasFilterType;
    extern VIS16_PR_FLOAT_PM1D           *PRMeasFilterFreq;
    extern VIS16_PR_MEASURE_METHOD       *PRMeasMethod;
    extern VIS16_PR_UNSIGNED_PM1D        *PRMeasSamples;
    extern VIS16_PR_MEASURE_SETUP        *PRMeasureSetup;
    extern VIS16_PR_UNSIGNED_PM1D        *PRMeasureSamplesAverageCount;
    extern VIS16_PR_READ_MEASURE_AVERAGE *PRReadMeasAverage;
    extern VIS16_PR_READ_MEASURE_SAMPLES *PRReadMeasSamples;
    extern VIS16_PR_READ_MEASURE_COUNT   *PRReadMeasCount;
    
    // Waveform
    extern VIS16_PR_UNSIGNED_PM1D        *PRWaveSamples;
    extern VIS16_PR_WAVEFORM_RANGE       *PRWaveRange;
    extern VIS16_PR_FLOAT_PM1D           *PRWaveSampleRate;
    extern VIS16_PR_UNSIGNED_PM1D        *PRWaveLoopCount;
    extern VIS16_MEM_CFG                 *VIS16MemCfg;
    extern VIS16_PR_RIPPLE_CONNECT_PATH  *PRRippleConnectPath;
    extern VIS16_PR_RIPPLE_MODE          *PRRippleMode;
    extern VIS16_PR_TIMEOUT              *PRTimeout;

    extern VIS16_CFM                     *PrCFM;
    extern UTL_PROPERTY_MANAGER          *propMgr;
}
