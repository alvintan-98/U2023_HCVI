//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// dighb_properties.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2013-03-04 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#pragma once


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include "UnisonDriverDiag.h"
//#include "UTLDriverSupport.h"

// dighb
#include "dighb_constants.h"
#include "config/icpi_dighb/DIGHBGlobals.h"

// core


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PROPERTY CLASSES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_CONNECT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHB_PR_CONNECT : public UTL_PROPERTY_STRUCT_PINML
{
	public:
		UTL_DIGHB_PR_CONNECT(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) : UTL_PROPERTY_STRUCT_PINML(property, flags) {}
		bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
		void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
		void WriteConnect(const utl_IPinML& pins, const UTL_DSP_CONNECT_STRUCT& st);
		void WriteDisconnect(const utl_IPinML& pins, const UTL_DSP_CONNECT_STRUCT& st);
		void WriteConnectAlt(const utl_IPinML& pins, const UTL_DSP_CONNECT_STRUCT& st);
		void WriteDisconnectAlt(const utl_IPinML& pins, const UTL_DSP_CONNECT_STRUCT& st);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_CONNECT_STATE_COAX
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHB_PR_CONNECT_STATE_COAX : public UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE>
{
	public:
		UTL_DIGHB_PR_CONNECT_STATE_COAX(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags, int resources) : UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE>(property, flags, resources, CONNECT_OFF) 
		{
			AddConstraint(CONNECT_ON);
			AddConstraint(CONNECT_OFF);
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_CONVERTER_RATE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHB_PR_CONVERTER_RATE : public UTL_PROPERTY_FLOAT_PM1D
{
	public:
		UTL_DIGHB_PR_CONVERTER_RATE(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags, int resources) : UTL_PROPERTY_FLOAT_PM1D(property, flags, resources, 200000000.0) {}
        void GetConstraints(double& mini, double& maxi) const;
		void SetCache4(int instance, const double value)
		{
			for (short i = 0 ; i < LTXC::DIGHB::CHANNELS_PER_BOARD ; i++)
				SetCache((short)((i/LTXC::DIGHB::CHANNELS_PER_BOARD) * LTXC::DIGHB::CHANNELS_PER_BOARD + i), value);
		}
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_CONVERTER_SELECTION
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHB_PR_CONVERTER_SELECTION : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CONVERTER_SELECTION>
{
	public:
		UTL_DIGHB_PR_CONVERTER_SELECTION(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags, int resources) : 
		UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CONVERTER_SELECTION>(property, flags, resources, DSP_CONVERTER_AUTO) 
		{
			AddConstraint(DSP_CONVERTER_AUTO);
			AddConstraint(DSP_CONVERTER_LOW_SPEED);
			AddConstraint(DSP_CONVERTER_HIGH_SPEED);
		}
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_SAMPLE_RATE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHB_PR_SAMPLE_RATE : public UTL_PROPERTY_FLOAT_PM1D
{
	public:
		UTL_DIGHB_PR_SAMPLE_RATE(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags, int resources) : UTL_PROPERTY_FLOAT_PM1D(property, flags, resources, 200e6) {}
        void GetConstraints(double& mini, double& maxi) const;
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_DECIMATION_RATIO
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHB_PR_DECIMATION_RATIO : public UTL_PROPERTY_UNSIGNED_PM1D
{
	public:
		UTL_DIGHB_PR_DECIMATION_RATIO(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags, int resources) : UTL_PROPERTY_UNSIGNED_PM1D(property, flags, resources, 1) {}
        void GetConstraints(unsigned int& mini, unsigned int& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_LOOP_COUNT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHB_PR_LOOP_COUNT : public UTL_PROPERTY_UNSIGNED_PM1D
{
	public:
		UTL_DIGHB_PR_LOOP_COUNT(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags, int resources) : UTL_PROPERTY_UNSIGNED_PM1D(property, flags, resources, 1) {}
        void GetConstraints(unsigned int& mini, unsigned int& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_DOWNCONVERSION
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHB_PR_DOWNCONVERSION : public UTL_PROPERTY_STRUCT_PINML
{
	public:
		UTL_DIGHB_PR_DOWNCONVERSION(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags)  : UTL_PROPERTY_STRUCT_PINML(property, flags) {}
		void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_ENVELOPE_POWER
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHB_PR_ENVELOPE_POWER : public UTL_PROPERTY_FLOAT_PM1D
{
	public:
		UTL_DIGHB_PR_ENVELOPE_POWER(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags, int resources) : UTL_PROPERTY_FLOAT_PM1D(property, flags, resources, 0.0) {}
		void Read(const utl_IPinML& pins, FloatM1D& data);

};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_ENVELOPE_TRIGGER_EDGE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHB_PR_ENVELOPE_TRIGGER_EDGE : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_TRIGGER_EVENT>
{
	public:
		UTL_DIGHB_PR_ENVELOPE_TRIGGER_EDGE(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags, int resources) : UTL_PROPERTY_ENUM_PM1D<UTL::DSP_TRIGGER_EVENT>(property, flags, resources, DSP_TRIGGER_RISING) 
		{
			AddConstraint(DSP_TRIGGER_RISING);
			AddConstraint(DSP_TRIGGER_FALLING);
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_ENVELOPE_TRIGGER_FILTER
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHB_PR_ENVELOPE_TRIGGER_FILTER : public UTL_PROPERTY_FLOAT_PM1D
{
	public:
		UTL_DIGHB_PR_ENVELOPE_TRIGGER_FILTER(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags, int resources) : UTL_PROPERTY_FLOAT_PM1D(property, flags, resources, 0.0) {}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_ENVELOPE_TRIGGER_THRESHOLD
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHB_PR_ENVELOPE_TRIGGER_THRESHOLD : public UTL_PROPERTY_FLOAT_PM1D
{
	public:
		UTL_DIGHB_PR_ENVELOPE_TRIGGER_THRESHOLD(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags, int resources) : UTL_PROPERTY_FLOAT_PM1D(property, flags, resources, 0.0) {}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_FILTER
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHB_PR_FILTER : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_FILTER_TYPE>
{
	public:
		UTL_DIGHB_PR_FILTER(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags, int resources) : UTL_PROPERTY_ENUM_PM1D<UTL::DSP_FILTER_TYPE>(property, flags, resources, DSP_FILTER_BYPASS) 
		{
			AddConstraint(DSP_FILTER_BYPASS);
			AddConstraint(DSP_FILTER_BANDPASS);
			AddConstraint(DSP_FILTER_LOW_PASS);
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_FILTER_FREQUENCY
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHB_PR_FILTER_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
{
	public:
		UTL_DIGHB_PR_FILTER_FREQUENCY(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags, int resources) : UTL_PROPERTY_FLOAT_PM1D(property, flags, resources, 0.0) {}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_FIR_FILTER
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHB_PR_FIR_FILTER : public UTL_PROPERTY_BOOL_PM1D
{
	public:
		UTL_DIGHB_PR_FIR_FILTER(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags, int resources) : UTL_PROPERTY_BOOL_PM1D(property, flags,resources, false) {}
    void Write(const utl_IPinML& pins, const BoolM1D& data);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_FIR_FILTER_LOAD
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHB_PR_FIR_FILTER_LOAD : public UTL_PROPERTY_FLOAT_PM2D
{
	public:
		UTL_DIGHB_PR_FIR_FILTER_LOAD(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) : UTL_PROPERTY_FLOAT_PM2D(property, flags) {}
    void Write(const utl_IPinML& pins, const FloatM2D& data);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_GENERATE_TRIGGERS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHB_PR_GENERATE_TRIGGERS : public UTL_PROPERTY_INT_PINML
{
	public:
    UTL_DIGHB_PR_GENERATE_TRIGGERS(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_INT_PINML(id, description) {}
    void Write(const utl_IPinML& pins, const int& value);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_INITIALIZE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHB_PR_INITIALIZE : public UTL_PROPERTY_INT_PINML
{
	public:
		UTL_DIGHB_PR_INITIALIZE(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) : UTL_PROPERTY_INT_PINML(property, flags) {}
		void Write(const utl_IPinML& pins, const int& value);
		void WriteInit(LTXC::Core::HWContext &hwc, LTXC::Core::Register &reg, const LTXC::Core::Resource& resource);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_OVERRANGE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHB_PR_OVERRANGE : public UTL_PROPERTY_BOOL_PM1D
{
	public:
		UTL_DIGHB_PR_OVERRANGE(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags, int resources) : UTL_PROPERTY_BOOL_PM1D(property, flags, resources, false) {}
		void Read(const utl_IPinML& pins, BoolM1D& overrange);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_PREPARE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHB_PR_PREPARE : public UTL_PROPERTY_INT_PINML
{
	public:
		UTL_DIGHB_PR_PREPARE(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) : UTL_PROPERTY_INT_PINML(property, flags) {}
		bool Validate(const utl_IPinML& pins, const int& value) const;
		void Write(const utl_IPinML& pins, const int& value);
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_REGISTER
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHB_PR_REGISTER : public UTL_PROPERTY_STRUCT_PINML
{
	public:
		UTL_DIGHB_PR_REGISTER(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) : UTL_PROPERTY_STRUCT_PINML(property, flags) {}
		void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

		void Binary(const unsigned long value, const unsigned long mask, char* str)
		{
			strcpy(str, "");
			for (short i = 0 ; i < 32 ; i++)
			{
				strcat(str, (mask & (1 << (31 - i)) ? (value & (1 << (31 - i)) ? "1" : "0") : "_"));
				if (!((i + 1) % 4))
					strcat(str, " ");
			}
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_CAPTURE_STATUS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHB_PR_CAPTURE_STATUS : public UTL_PROPERTY_STRUCT_PINML
{
	public:
		UTL_DIGHB_PR_CAPTURE_STATUS(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) : UTL_PROPERTY_STRUCT_PINML(property, flags) {}
		void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

	private:
		bool GetStartedStatus  (const utl_IPinML& pins, double timeoutSec);
		bool GetIdleStatus     (const utl_IPinML& pins, double timeoutSec);
		bool GetTriggeredStatus(const utl_IPinML& pins, double timeoutSec, unsigned numTriggersSent);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_RELAY
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHB_PR_RELAY : public UTL_PROPERTY_STRUCT_PINML
{
	public:
		UTL_DIGHB_PR_RELAY(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) : UTL_PROPERTY_STRUCT_PINML(property, flags) {}
		void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

		void GetCurrentSwitchCount (const utl_IPinML& pins, UnsignedS2D& switchCountData);
		void WriteSwitchCount (const utl_IPinML& pins, UnsignedS2D& switchCountData);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_READ_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHB_PR_READ_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
	public:
		UTL_DIGHB_PR_READ_SETUP(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) : UTL_PROPERTY_STRUCT_PINML(property, flags), _decimation_ratio(1), _carrier(0.0), _if(0.0), _resequence_step(1) {}
		void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
		int _decimation_ratio;
		double _carrier;
		double _if;
		int _resequence_step;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_START
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHB_PR_START : public UTL_PROPERTY_INT_PINML
{
	public:
		UTL_DIGHB_PR_START(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) : UTL_PROPERTY_INT_PINML(property, flags) {}
		void Write(const utl_IPinML& pins, const int& value);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_STOP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHB_PR_STOP : public UTL_PROPERTY_STRUCT_PINML
{
	public:
		UTL_DIGHB_PR_STOP(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) : UTL_PROPERTY_STRUCT_PINML(property, flags) {}
		void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_TIMEOUT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHB_PR_TIMEOUT : public UTL_PROPERTY_FLOAT_S
{
	public:
		UTL_DIGHB_PR_TIMEOUT(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) : UTL_PROPERTY_FLOAT_S(property, flags, 1.0) {}
		void GetConstraints(double& mini, double& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_TEST_PATTERN
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHB_PR_TEST_PATTERN : public UTL_PROPERTY_STRUCT_PINML
{
	public:
		UTL_DIGHB_PR_TEST_PATTERN(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) : UTL_PROPERTY_STRUCT_PINML(property, flags) {}
		void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_TRIGGER_CONNECT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHB_PR_TRIGGER_CONNECT : public UTL_PROPERTY_STRUCT_PINML
{
	public:
		UTL_DIGHB_PR_TRIGGER_CONNECT(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) : UTL_PROPERTY_STRUCT_PINML(property, flags) {}
		bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
		void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_WAIT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHB_PR_WAIT : public UTL_PROPERTY_BOOL_PM1D
{
	public:
		UTL_DIGHB_PR_WAIT(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags, int resources) : UTL_PROPERTY_BOOL_PM1D(property, flags, resources, false) {}
		void Read(const utl_IPinML& pins, BoolM1D& wait);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_WAVEFORM
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHB_PR_WAVEFORM : public UTL_PROPERTY_STRUCT
{
	public:
		UTL_DIGHB_PR_WAVEFORM(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) : UTL_PROPERTY_STRUCT(property, flags) {}
		void Write(const UTL_GENERIC_STRUCT& value);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_WAVEFORM_DATA
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHB_PR_WAVEFORM_DATA : public UTL_PROPERTY_FLOAT_PM2D
{
	public:
		UTL_DIGHB_PR_WAVEFORM_DATA(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) : UTL_PROPERTY_FLOAT_PM2D(property, flags) 
		{
		}

    void ReadTask(const utl_IPinML& pins, FloatM2D& data);
    void Read(const utl_IPinML& pins, FloatM2D& data);

		const UTL_DSP_WAVEFORM_READ_STRUCT* _settings;
		BoolM1D _overrange;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_WAVEFORM_READ
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHB_PR_WAVEFORM_READ : public UTL_PROPERTY_STRUCT_PINML
{
	public:
		UTL_DIGHB_PR_WAVEFORM_READ(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) : UTL_PROPERTY_STRUCT_PINML(property, flags) {}
		bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
		void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

		UnsignedM1D		GetOffset( void ) { return _offset; }
		UnsignedM1D		GetCount ( void ) { return _count;  }
		UnsignedM1D		_offset;
		UnsignedM1D		_count;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_WAVEFORM_SETUP_READ
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHB_PR_WAVEFORM_SETUP_READ : public UTL_PROPERTY_STRUCT_PINML
{
	public:
		UTL_DIGHB_PR_WAVEFORM_SETUP_READ(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) : UTL_PROPERTY_STRUCT_PINML(property, flags) {}
		bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
		void Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_TUNING_WORD
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHB_PR_TUNING_WORD : public UTL_PROPERTY_STRUCT_PINML
{
	public:
		UTL_DIGHB_PR_TUNING_WORD(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) : UTL_PROPERTY_STRUCT_PINML(property, flags) {}
		void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
		bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
		unsigned64 CalculateTuningWord(double frequency);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_TRIGGER_DELAY
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHB_PR_TRIGGER_DELAY : public UTL_PROPERTY_FLOAT_PM1D
{
	public:
		UTL_DIGHB_PR_TRIGGER_DELAY(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags, int resources) : UTL_PROPERTY_FLOAT_PM1D(property, flags, resources, 0.0) {}
		void Write(const utl_IPinML& pins, const FloatM1D& delay);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_CLOCK_PARAMS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHB_PR_CLOCK_PARAMS : public UTL_PROPERTY_STRUCT_PINML
{
	public:
		UTL_DIGHB_PR_CLOCK_PARAMS(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) : UTL_PROPERTY_STRUCT_PINML(property, flags) {}
		void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
		bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
	private:
		// NOTES: The following functions were duplicated from rf_support library
		unsigned short UndersamplingFactor(const double rate, const double max_rate);
		unsigned long ResequencingModulo(const double rate, const double max_rate, const unsigned long samples, const bool bcomplex);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_CALC_CAPTURE_TIME
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHB_PR_CALC_CAPTURE_TIME : public UTL_PROPERTY_STRUCT_PINML
{
	public:
		UTL_DIGHB_PR_CALC_CAPTURE_TIME(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) : UTL_PROPERTY_STRUCT_PINML(property, flags) {}
		void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PROPERTY POINTERS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace LTXC
{
	namespace DIGHB
	{
		extern UTL_PROPERTY_FLOAT_PM1D*											DIGHBCarrier;
		extern UTL_PROPERTY_FLOAT_PM1D*											DIGHBCarrierRead;
		extern UTL_DIGHB_PR_CONNECT_STATE_COAX* 						DIGHBConnectStateCOAX1;
		extern UTL_DIGHB_PR_CONNECT_STATE_COAX* 						DIGHBConnectStateCOAX2;
		extern UTL_DIGHB_PR_CONNECT_STATE_COAX* 						DIGHBConnectStateCOAX3;
		extern UTL_DIGHB_PR_CONNECT_STATE_COAX* 						DIGHBConnectStateCOAX4;
		extern UTL_DIGHB_PR_CONVERTER_RATE*									DIGHBConverterRate;
		extern UTL_DIGHB_PR_CONVERTER_SELECTION*								DIGHBConverterSelection;
		extern UTL_DIGHB_PR_DECIMATION_RATIO*									DIGHBDecimationRatio;
		extern UTL_PROPERTY_UNSIGNED_PM1D*									DIGHBDecimationRatioRead;
		extern UTL_PROPERTY_BOOL_PM1D*											DIGHBDownconversionStatus;
		extern UTL_PROPERTY_UNSIGNED_PM1D*									DIGHBEnvelopePowerHold;
		extern UTL_PROPERTY_UNSIGNED_PM1D*									DIGHBEnvelopePowerRatio;
		extern UTL_PROPERTY_BOOL_PM1D*											DIGHBEnvelopePowerSet;
		extern UTL_PROPERTY_UNSIGNED_PM1D*									DIGHBEnvelopePowerWindow;
		extern UTL_DIGHB_PR_ENVELOPE_TRIGGER_EDGE*					DIGHBEnvelopeTriggerEdge;
		extern UTL_DIGHB_PR_ENVELOPE_TRIGGER_FILTER*				DIGHBEnvelopeTriggerFilter;
		extern UTL_DIGHB_PR_ENVELOPE_TRIGGER_THRESHOLD*			DIGHBEnvelopeTriggerThreshold;
		extern UTL_PROPERTY_BOOL_PM1D*											DIGHBEnableUTPSync;
		extern UTL_DIGHB_PR_FILTER*													DIGHBFilter;
		extern UTL_DIGHB_PR_FILTER_FREQUENCY*								DIGHBFilterFrequency;
		extern UTL_PROPERTY_BOOL_PM1D*											DIGHBFIRFilter;
		extern UTL_PROPERTY_UNSIGNED_PM2D*									DIGHBFIRFilterLoad;
		extern UTL_PROPERTY_FLOAT_PM1D*											DIGHBIF;
		extern UTL_PROPERTY_FLOAT_PM1D*											DIGHBIFRead;
		extern UTL_PROPERTY_FLOAT_PM1D*	 										DIGHBInvalidMeasureValue;
		extern UTL_PROPERTY_UNSIGNED_PM1D*									DIGHBLoopCount;
		extern UTL_PROPERTY_BOOL_PM1D*			 								DIGHBLowPrecisionMode;
		extern UTL_PROPERTY_UNSIGNED_PM1D*									DIGHBPoints;
		extern UTL_DIGHB_PR_READ_SETUP*											DIGHBReadSetup;
		extern UTL_DIGHB_PR_SAMPLE_RATE*											DIGHBSampleRate;
		extern UTL_PROPERTY_STRING_PM1D*	 									DIGHBSelectedPatternName;
		extern UTL_DIGHB_PR_TIMEOUT*												DIGHBTimeout;
		extern UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE>*	DIGHBTriggerStatusEnvelope;
		extern UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE>*	DIGHBTriggerStatusStart;
		extern UTL_PROPERTY_INT_PM1D*												DIGHBTriggerSynclineStart;
		extern UTL_PROPERTY_STRING_PM1D*										DIGHBTriggerSyncrefStart;
		extern UTL_PROPERTY_UNSIGNED_PM1D*									DIGHBUTPAverages;
		extern UTL_DIGHB_PR_WAVEFORM_DATA*									DIGHBWaveformData;
		extern UTL_DIGHB_PR_WAVEFORM_READ*									DIGHBWaveformRead;
		extern UTL_DIGHB_PR_CLOCK_PARAMS*										DIGHBClockParams;
	}
}

