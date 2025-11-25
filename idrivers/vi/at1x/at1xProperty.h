#pragma once

#include "config/phx_at1x/at1xGlobals.h"
#include "at1xDriver.h"
#include <utility>

//using namespace LTXC;
namespace LTXC {
    namespace PHX_AT1x {

        // Property cache indexer (Needed when multiple hardware types are to be supported by single driver OR when different indexing of cache (i.e., per board) needs to be done instead of per-resource)
        extern UTL_PROPERTY_PINBASE_INDEXER const *indexer;
        extern UTL_PROPERTY_PINBASE_INDEXER const *indexerBoard;
        extern UTL_PROPERTY_PINBASE_INDEXER const *indexerSegments;

        /////////////////////////////////////////////////////////////////////////////////
        /// Initialize
        /////////////////////////////////////////////////////////////////////////////////
        class AT1x_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML {
        public:
            AT1x_PR_INITIALIZE(); 
            virtual void Write(utl_IPinML const &pins, int const &value);
            void initHW(const Core::HWContext &hwc);
            void initCache(const utl_IPinML& pins);
        };

        ////////////////////////////////////////////////////////////////////////////////
        // begin Trigger
        ////////////////////////////////////////////////////////////////////////////////
        class AT1x_PR_MEASURE_TRIGGER_STATUS_START: public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
        {
        public:
            AT1x_PR_MEASURE_TRIGGER_STATUS_START(int maxChannels);
        };


        class AT1x_PR_TRIGGER_CONNECT: public UTL_PROPERTY_STRUCT_PINML
        {
        public:
            AT1x_PR_TRIGGER_CONNECT(int maxChannels);
            bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
            void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
        };

        /////////////////////////////////////////////////////////////////////////////
        /// Connect
        /////////////////////////////////////////////////////////////////////////////

        class AT1x_PR_CONNECT_PATH: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_PATH>
        {
        public:
            AT1x_PR_CONNECT_PATH(int maxChannels);
            void Read(const utl_IPinML& pins, VIConnectPathM1D& value);
        };

        class AT1x_PR_CONNECT_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE>
        {
        public:
            AT1x_PR_CONNECT_MODE(int maxChannels);
        };

        class AT1x_PR_LS_CONNECT_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE>
        {
        public:
            AT1x_PR_LS_CONNECT_MODE(int maxChannels);
        };

        class AT1x_PR_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML {
        public:
            AT1x_PR_CONNECT_SETUP();
           
            virtual bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
            virtual void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);

            typedef std::map<unsigned int/*slotId*/, LTXC::Cosmos::BitMask/*channelRscMask*/>SlotRscMaskMap;
            typedef std::map<std::pair<unsigned int/*slotId*/, int/*channelRscNum*/>, utl_PinSRec> SlotRscInfoMap;
            typedef std::map<std::pair<unsigned int/*segId*/, int/*groupNum*/>, int/*channelGroupMask*/> SegmentGroupChannelMaskMap; 
            typedef std::map<std::pair<unsigned int/*segId*/, int/*groupNum*/>, utl_PinSRec> SegmentChannelGroupInfoMap;

            SegmentGroupChannelMaskMap mConnectedGroupChannelMask; // which pin in the sub-group of the segments is connected
            SegmentChannelGroupInfoMap mConnectedChannelGroupInfo; // pinRec info of the connected pin in group of the segment 
            SlotRscMaskMap mConnectedSlotRscMask;
            SlotRscInfoMap mConnectedSlotRscInfo;

        private:
            void updatePinCache(const utl_PinSRec* srec, bool isConnected);            
        };

        class AT1x_PR_SWITCH_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_SWITCH_MODE>
        {
        public:
            AT1x_PR_SWITCH_MODE(int maxChannels);
        };

        class AT1x_PR_GATE_STATE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_STATE>
        {
        public:
            AT1x_PR_GATE_STATE(int maxChannels);
        };

        /////////////////////////////////////////////////////////////////////////////
        /// ForceV
        /////////////////////////////////////////////////////////////////////////////

        class AT1x_PR_VFORCE : public UTL_PROPERTY_FLOAT_PM1D
        {
        public:
            AT1x_PR_VFORCE(int maxChannels, UTL_PROPERTY_PINBASE_INDEXER const &brdIndexer);
            virtual void GetConstraints (double& min, double& max) const;
        };

        class AT1x_PR_VFORCE_RANGE : public UTL_PROPERTY_FLOAT_PM1D
        {
        public:
            AT1x_PR_VFORCE_RANGE(int maxChannels, UTL_PROPERTY_PINBASE_INDEXER const &brdIndexer);
            virtual void GetConstraints(double& min, double& max) const;
        };


        class AT1x_PR_FORCE_TYPE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_FORCE_TYPE>
        {
        public:
            AT1x_PR_FORCE_TYPE(int maxChannels, UTL_PROPERTY_PINBASE_INDEXER const &brdIndexer);
        };

        class AT1x_PR_FORCEI_SETUP: public UTL_PROPERTY_STRUCT_PINML
        {
        public:
            AT1x_PR_FORCEI_SETUP();

            virtual bool Validate(const utl_IPinML &pins, UTL_GENERIC_STRUCT const &value) const;
            virtual void Write(const utl_IPinML &pins, UTL_GENERIC_STRUCT const &value);
        };

        class AT1x_PR_FORCEV_SETUP: public UTL_PROPERTY_STRUCT_PINML
        {
        public:
            AT1x_PR_FORCEV_SETUP();

            virtual bool Validate(const utl_IPinML &pins, UTL_GENERIC_STRUCT const &value)  const;
            virtual void Write(const utl_IPinML &pins, UTL_GENERIC_STRUCT const &value);
        };

        /////////////////////////////////////////////////////////////////////////////
        /// Measurement
        /////////////////////////////////////////////////////////////////////////////

        class AT1x_PR_MEASURE_CLEAR: public UTL_PROPERTY_INT_PINML
        {
        public:
            AT1x_PR_MEASURE_CLEAR();
            void Write(utl_IPinML const &pins, int const &value);
        };

        class AT1x_PR_MEASURE_SETUP: public UTL_PROPERTY_STRUCT_PINML
        {
        public:
            AT1x_PR_MEASURE_SETUP();

            bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
            void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);

        private:
            bool validateMeasureDelay(utl_IPinML const &pins, FloatM1D const &delay, double &retDelay) const;
            bool validateMeasureSamples(utl_IPinML const &pins, UnsignedM1D const &Samples) const;
            void startSingleShotMeasurement(utl_IPinML const &pins);
        };

        class AT1x_PR_MEASURE_TRIGGER_DELAY: public UTL_PROPERTY_FLOAT_PM1D
        {
        public:
            AT1x_PR_MEASURE_TRIGGER_DELAY(int maxChannels);
            virtual void GetConstraints(double& min, double& max) const;
            void Write(utl_IPinML const &pins, FloatM1D const &value);
        };

        class AT1x_PR_MEASURE_INITIALIZE : public UTL_PROPERTY_INT_PINML  {
        public:
            AT1x_PR_MEASURE_INITIALIZE();
            virtual void Write(utl_IPinML const &pins, int const &value);
        };

        class AT1x_PR_INVALID_MEASURE_VALUE: public UTL_PROPERTY_FLOAT_PM1D
        {
        public:
            AT1x_PR_INVALID_MEASURE_VALUE ( int maxChannels);
        };


        class AT1x_PR_MEASURE_TYPE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_TYPE>
        {
        public:
            AT1x_PR_MEASURE_TYPE(int maxChannels);
        };


        class AT1x_PR_MEASURE_IRANGE : public UTL_PROPERTY_FLOAT_PM1D
        {
        public:
            AT1x_PR_MEASURE_IRANGE(int maxChannels);
            virtual void GetConstraints(double& min, double& max) const;
        };

        class AT1x_PR_MEASURE_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_MODE>
        {
        public:
            AT1x_PR_MEASURE_MODE(int maxChannels);
        };

        class AT1x_PR_MEASURE_FILTER_TYPE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_FILTER_TYPE>
        {
        public:
            AT1x_PR_MEASURE_FILTER_TYPE(int maxChannels);
        };


        class AT1x_PR_MEASURE_METHOD: public UTL_PROPERTY_ENUM_S<UTL::MEASURE_METHOD>
        {
        public:
            AT1x_PR_MEASURE_METHOD(int maxChannels);
        };

        class AT1x_PR_MEASURE_DELAY : public UTL_PROPERTY_FLOAT_PM1D
        {
        public:
            AT1x_PR_MEASURE_DELAY(int maxChannels);  

            virtual void GetConstraints(double& min, double& max) const;
        };


        class AT1x_PR_MEASURE_SAMPLES_AVERAGE_COUNT : public UTL_PROPERTY_UNSIGNED_PM1D
        {
        public:
            AT1x_PR_MEASURE_SAMPLES_AVERAGE_COUNT(int maxChannels);
        };

        class AT1x_PR_MEASURE_SAMPLES : public UTL_PROPERTY_UNSIGNED_PM1D
        {
        public:
            AT1x_PR_MEASURE_SAMPLES(int maxChannels);

            void GetConstraints(unsigned int & min, unsigned int& max) const;
        };


        class AT1x_PR_READ_MEASURE_SAMPLES : public UTL_PROPERTY_FLOAT_PM2D
        {
        public:
            AT1x_PR_READ_MEASURE_SAMPLES();

            virtual void Read(utl_IPinML const &pins, FloatM2D &value);
        };

        class AT1x_PR_READ_MEASURE_AVERAGE : public UTL_PROPERTY_FLOAT_PM1D
        {
        public:
            AT1x_PR_READ_MEASURE_AVERAGE(int maxChannels);

            virtual void Read (const utl_IPinML& pins, FloatM1D& results);
        };

        class AT1x_PR_READ_MEASURE_COUNT : public UTL_PROPERTY_UNSIGNED_PM1D
        {
        public:
            AT1x_PR_READ_MEASURE_COUNT(int maxChannels);

            virtual void Read(const utl_IPinML& pins, UnsignedM1D& results);
        };

        class AT1x_PR_READ_MEASURE_WAVEFORM : public UTL_PROPERTY_STRUCT_PINML
        {
        public:
            AT1x_PR_READ_MEASURE_WAVEFORM();

            virtual void Read(utl_IPinML const &pins, UTL_GENERIC_STRUCT& value);
        };

        class AT1x_PR_READ_MEASURE_WAVEFORM_COUNT : public UTL_PROPERTY_UNSIGNED_PM1D
        {
        public:
            AT1x_PR_READ_MEASURE_WAVEFORM_COUNT(int maxChannels);

            virtual void Read(const utl_IPinML& pins, UnsignedM1D& results);
        };

        class AT1x_PR_READ_LEAKAGE_RESULT: public UTL_PROPERTY_STRUCT_PINML
        {
        public:
            AT1x_PR_READ_LEAKAGE_RESULT();
            virtual void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
        };

        ///////////////////////////////////////////////////////////////////////////////
        // GDT support
        class AT1x_PR_LEAKAGE_RESULT: public UTL_PROPERTY_ENUM_PM1D<UTL::TM_RESULT>
        {
        public:
            AT1x_PR_LEAKAGE_RESULT(int maxResources);
        };

        class AT1x_PR_LEAKAGE_CURRENT_RESULT: public UTL_PROPERTY_FLOAT_PM1D
        {
        public:
            AT1x_PR_LEAKAGE_CURRENT_RESULT(int maxResources);
        };

        class AT1x_PR_LEAKAGE_VOLTAGE_RESULT: public UTL_PROPERTY_FLOAT_PM1D
        {
        public:
            AT1x_PR_LEAKAGE_VOLTAGE_RESULT(int maxResources);
        };

        class AT1x_PR_LEAKAGE_TIME_RESULT: public UTL_PROPERTY_FLOAT_PM1D
        {
        public:
            AT1x_PR_LEAKAGE_TIME_RESULT(int maxResources);
        };

        class AT1x_PR_PEEK_CURRENT_RESULT: public UTL_PROPERTY_FLOAT_PM1D
        {
        public:
            AT1x_PR_PEEK_CURRENT_RESULT(int maxResources);
        };

        class AT1x_PR_PEEK_VOLTAGE_RESULT: public UTL_PROPERTY_FLOAT_PM1D
        {
        public:
            AT1x_PR_PEEK_VOLTAGE_RESULT(int maxResources);
        };

        class AT1x_PR_PEEK_TIME_RESULT: public UTL_PROPERTY_FLOAT_PM1D
        {
        public:
            AT1x_PR_PEEK_TIME_RESULT(int maxResources);
        };

        ///////////////////////////////////////////////////////////////////////////////
        // Transient Detect section
        ///////////////////////////////////////////////////////////////////////////////

        class AT1x_PR_TRANSIENTDETECT_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_TRANSIENT_STATUS>
        {
        public:
            AT1x_PR_TRANSIENTDETECT_MODE (int maxResources);
        };

        class AT1x_PR_TRANSIENTDETECT_TYPE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_TYPE>
        {
        public:
            AT1x_PR_TRANSIENTDETECT_TYPE (int maxResources);
        };

        class AT1x_PR_TRANSIENTDETECT_HILIM: public UTL_PROPERTY_FLOAT_PM1D
        {
        public:
            AT1x_PR_TRANSIENTDETECT_HILIM (int maxResources);
        };

        class AT1x_PR_TRANSIENTDETECT_LOLIM: public UTL_PROPERTY_FLOAT_PM1D
        {
        public:
            AT1x_PR_TRANSIENTDETECT_LOLIM (int maxResources);
        };

        class AT1x_PR_TRANSIENTDETECT_ENABLE: public UTL_PROPERTY_BOOL_PM1D
        {
        public:
            AT1x_PR_TRANSIENTDETECT_ENABLE (int maxResources);
            void Read(const utl_IPinML& pins, BoolM1D &state);
        } ;

        class AT1x_PR_TRANSIENTDETECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
        {
        public:
            AT1x_PR_TRANSIENTDETECT_SETUP();

            bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
            void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
        };

        class AT1x_PR_TRANSIENTDETECT_VOLTAGE_LIMIT : public UTL_PROPERTY_FLOAT_PM1D
        {
        public:
            AT1x_PR_TRANSIENTDETECT_VOLTAGE_LIMIT (int maxChannels);
            virtual void GetConstraints (double& min, double& max) const;
        };


        ///////////////////////////////////////////////////////////////////////////////
        // Misc Section
        ///////////////////////////////////////////////////////////////////////////////
        class AT1x_PR_ALARM_STATUS: public UTL_PROPERTY_STRUCT_PINML
        {
        public:
            AT1x_PR_ALARM_STATUS (int maxChannels);

            void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
        };


        class AT1x_PR_TIMEOUT : public UTL_PROPERTY_FLOAT_S
        {
        public:
            AT1x_PR_TIMEOUT ();
            virtual void GetConstraints (double& min, double& max) const;
        };

        class AT1x_PR_WAIT : public UTL_PROPERTY_BOOL_PM1D
        {
        public:
            AT1x_PR_WAIT (int maxChannels);
            virtual void Read (const utl_IPinML& pins, BoolM1D& value);
        };


        class AT1x_PR_READ_OUTPUT_RESISTANCE: public UTL_PROPERTY_FLOAT_PM1D {
        public:
            AT1x_PR_READ_OUTPUT_RESISTANCE (int maxChannels);
            void Read (const utl_IPinML& pins,   FloatM1D& invalue);
        };

        class AT1x_PR_VRAIL_MAX : public UTL_PROPERTY_FLOAT_PM1D {
        public:
            AT1x_PR_VRAIL_MAX (int maxChannels, UTL_PROPERTY_PINBASE_INDEXER const &brdIndexer);

        };

        class AT1x_PR_VRAIL_MIN : public UTL_PROPERTY_FLOAT_PM1D {
        public:
            AT1x_PR_VRAIL_MIN (int maxChannels, UTL_PROPERTY_PINBASE_INDEXER const &brdIndexer);
        };

        class AT1x_PR_RAILS_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_RAILS_MODE>
        {
        public:
            AT1x_PR_RAILS_MODE (int maxChannels, UTL_PROPERTY_PINBASE_INDEXER const &idxer);
        };


        class AT1x_PR_RAILSV_SETUP: public UTL_PROPERTY_STRUCT_PINML
        {
        public:
            AT1x_PR_RAILSV_SETUP ();
            virtual bool Validate (const utl_IPinML& iPins, const UTL_GENERIC_STRUCT& value) const;
            virtual void Write (const utl_IPinML& iPins, const UTL_GENERIC_STRUCT& value);
            void UpdateRailSetup (const utl_IPinML& iPins, const VI_RAILS_MODE railMode);
        };

        class AT1x_PR_ACCURACY : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_ACCURACY_MODE>
        {
        public:
            AT1x_PR_ACCURACY(int maxChannels);
            virtual void Write (const utl_IPinML& pins, const VIAccuracyM1D& value) {/* do nothing but no fault */}
        };


        // *****************************************************************************
        // Properties classes

        // ---------------------------------------------------------------------------
        // I.  Structure Properties
        //

        // ---------------------------------------------------------------------------
        // AT1x_PR_SEQUENCE_CONTROL()
        class AT1x_PR_SEQUENCE_CONTROL : public UTL_PROPERTY_STRUCT_PINML
        {
        public:
            AT1x_PR_SEQUENCE_CONTROL ( );

            virtual bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
            virtual void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
        }; // class VI_PR_SEQUENCE_CONTROL


        // ---------------------------------------------------------------------------
        // ---------------------------------------------------------------------------
        // Static pointers to manager instances
        // ---------------------------------------------------------------------------
        //**********************************
        // Caching Variable Declarations
        //**********************************

        // Initialization
        extern AT1x_PR_INITIALIZE*                  prInitialize                ;

        // Config/Connect
        extern AT1x_PR_CONNECT_PATH*                prConnectPath               ;
        extern AT1x_PR_CONNECT_MODE*                prConnectMode               ;
        extern AT1x_PR_LS_CONNECT_MODE*             prLsConnectMode             ;
        extern AT1x_PR_CONNECT_SETUP*               prConnectSetup              ;
        extern AT1x_PR_SWITCH_MODE*                 prSwitchMode                ;
        extern AT1x_PR_GATE_STATE*                  prGateState                 ;

        // Clamp/Force
        extern AT1x_PR_VFORCE*                      prVForce                    ;
        extern AT1x_PR_VFORCE_RANGE*                prVForceRange               ;
        extern AT1x_PR_FORCE_TYPE*                  prForceType                 ;
        extern AT1x_PR_FORCEV_SETUP*                prForceVSetup               ;
        extern AT1x_PR_FORCEI_SETUP*                prForceISetup               ;

        // Triggers
        extern AT1x_PR_MEASURE_TRIGGER_STATUS_START* prMeasTrigStateStart       ;
        extern UTL_PROPERTY_INT_PM1D*               prMeasTrigSyncLineStart     ;
        extern UTL_PROPERTY_STRING_PM1D*            prMeasTrigSyncRefStart      ;
        extern AT1x_PR_TRIGGER_CONNECT*             prTriggerSetup              ;

        // Measure
        extern AT1x_PR_MEASURE_TRIGGER_DELAY*       prMeasTriggerDelay          ;
        extern AT1x_PR_MEASURE_SETUP*               prMeasureSetup              ;
        extern AT1x_PR_MEASURE_CLEAR*               prMeasureClear              ;
        extern AT1x_PR_INVALID_MEASURE_VALUE*       prMeasureInvalid            ;
        extern AT1x_PR_MEASURE_INITIALIZE*          prMeasureInit               ;
        extern AT1x_PR_MEASURE_TYPE*                prMeasureType               ;
        extern AT1x_PR_MEASURE_IRANGE*              prMeasureIRange             ;
        extern AT1x_PR_MEASURE_MODE*                prMeasureMode               ;
        extern AT1x_PR_MEASURE_FILTER_TYPE*         prMeasureFilterType         ;
        extern AT1x_PR_MEASURE_METHOD*              prMeasureMethod             ;
        extern AT1x_PR_MEASURE_DELAY*               prMeasureDelay              ;
        extern AT1x_PR_MEASURE_SAMPLES*             prMeasureSample             ;
        extern AT1x_PR_MEASURE_SAMPLES_AVERAGE_COUNT *prMeasureSampleAvgCount   ;
        extern AT1x_PR_READ_MEASURE_SAMPLES*        prReadMeasureSamples        ;
        extern AT1x_PR_READ_MEASURE_AVERAGE*        prReadMeasureAverage        ;
        extern AT1x_PR_READ_MEASURE_COUNT*          prReadMeasureCount          ;
        extern AT1x_PR_READ_MEASURE_WAVEFORM*       prReadMeasureWaveform       ;
        extern AT1x_PR_READ_MEASURE_WAVEFORM_COUNT* prReadMeasureWaveformCount  ;

        extern AT1x_PR_LEAKAGE_RESULT*              prLeakageResult             ;
        extern AT1x_PR_LEAKAGE_CURRENT_RESULT*      prLeakageCurrentResult      ;
        extern AT1x_PR_LEAKAGE_VOLTAGE_RESULT*      prLeakageVoltageResult      ;
        extern AT1x_PR_LEAKAGE_TIME_RESULT*         prLeakageTimeResult         ;
        extern AT1x_PR_PEEK_CURRENT_RESULT*         prPeekCurrentResult         ;
        extern AT1x_PR_PEEK_VOLTAGE_RESULT*         prPeekVoltageResult         ;
        extern AT1x_PR_PEEK_TIME_RESULT*            prPeekTimeResult            ;

        extern AT1x_PR_READ_LEAKAGE_RESULT*         prReadLeakageResult         ;

        //Compensation

        //Transient Detect
        extern AT1x_PR_TRANSIENTDETECT_MODE*        prTransientDetectMode       ;
        extern AT1x_PR_TRANSIENTDETECT_TYPE*        prTransientDetectType       ;
        extern AT1x_PR_TRANSIENTDETECT_HILIM*       prTransientDetectHiLim      ;
        extern AT1x_PR_TRANSIENTDETECT_LOLIM*       prTransientDetectLoLim      ;
        extern AT1x_PR_TRANSIENTDETECT_SETUP*       prTransientDetectSetup      ;
        extern AT1x_PR_TRANSIENTDETECT_VOLTAGE_LIMIT* prTransientDetectVoltage  ;

        // Misc
        extern AT1x_PR_ALARM_STATUS*                prAlarmStatus               ;
        extern AT1x_PR_VRAIL_MAX*                   prRailMax                   ;
        extern AT1x_PR_VRAIL_MIN*                   prRailMin                   ;
        extern AT1x_PR_WAIT*                        prWait                      ;
        extern AT1x_PR_ACCURACY*                    prAccuracy                  ;
        extern AT1x_PR_RAILSV_SETUP*                prRailSetup                 ;
        extern AT1x_PR_RAILS_MODE*                  prRailMode                  ;
        extern AT1x_PR_READ_OUTPUT_RESISTANCE*      prOutputResistance          ;

        // Sequence Control
        extern AT1x_PR_SEQUENCE_CONTROL*            prSequenceCntrl             ;

        // Local
        extern UTL_PROPERTY_STRING_PM1D*            prLastExecutedSequence      ;
        extern UTL_PROPERTY_FLOAT_PM1D*             prLastSingleShotMeasure     ;

        // Maintaining a list of segment resources timeout status: This list will be clearout at StartSequence and will be set after the first wait
        extern Core::Resource                       AT1xSegResourceTimeout;

    }
}

