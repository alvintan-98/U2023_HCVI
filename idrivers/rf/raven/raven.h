//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// raven.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2016-08-10 jfulco / 2018-08-31 jsmendes
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef RAVEN_H
#define RAVEN_H


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison

// /vobs/idrivers
//#include "support_lib/rf/rf_hardware.h"
#include "support_lib/rf/rf_properties.h"
#include "rf/raven/raven_config.h"
#include "rf/raven/raven_data.h"
#include "rf/raven/raven_driver.h"
#include "rf/raven/raven_mux_module.h"
#include "rf/raven/raven_lo_mux_module.h"
#include "rf/raven/raven_port_module.h"
#include "rf/raven/raven_brick.h"
#include "rf/raven/raven_hardware.h"
#include "rf/raven/raven_cal_object.h"

namespace RAVEN
{
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// DEFINITIONS
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // driver object pointer
  extern RAVEN_DRIVER* RAVENDRV;
  
  // hardware object pointer
  extern RAVEN_HARDWARE* RAVENHW;
  
  // setup manager object pointer
  extern UTL_RF_SETUP_MANAGER* RAVENSM;
  
  // waveform manager object pointer
  extern UTL_WAVEFORM_MANAGER* RAVENWM;
  
  // generic DSP driver property manager object pointer
  extern UTL_PROPERTY_MANAGER* RAVENDSPPM;

  // system property manager object pointer  
  extern UTL_PROPERTY_MANAGER* RAVENSYSPM;
  
  // resource manager object pointer
  extern UTL_RESOURCE_MANAGER* RAVENRM;

  // delay manager object pointer
  extern UTL_DELAY_MANAGER* RAVENDM;

  // raven property manager object pointer
  extern UTL_PROPERTY_MANAGER* RAVENPM;
  
  // cal object
  extern UTL_CAL_OBJECT* RAVENCAL;

  // commmon properties object
  extern RFS::PROPERTIES* PRS;
  
  // DUTSparameters M2D array for noise
  extern FloatM2D NoiseDUTSpar;
  
	// driver
	#define RAVEN_NAME "raven"
	#define RAVEN_GENERIC_NAME "rf"
	#define RAVEN_NO_FLOAT 8.589934592e9
																		
	// bit operation macros                 
	#undef BIT
	#define BIT(bit)                        (1 << bit)
	#undef SET
	#define SET(bit)                        (BIT(bit + 1) | BIT(bit))
	#undef CLEAR
	#define CLEAR(bit)                      (BIT(bit + 1))

	// ADC setup
	#define RAVEN_BIT_ADC_SETUP              0x3C49

//	#ifdef RAVENDEBUG
//		RF_DEBUG RAVENDebug = RF_DEBUG_OFF;
//		bool RAVENDebugActive = false;
//		bool isRavenRatioLoop;
//		unsigned long numRatioLoops;
//		unsigned long capturesPerRatioLoop;

//	#else
//		extern RF_DEBUG RAVENDebug;
//		extern bool RAVENDebugActive;
//		extern bool isRavenRatioLoop;
//		extern unsigned long numRatioLoops;
//		extern unsigned long capturesPerRatioLoop;
//	#endif

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// PROPERTY CLASSES
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_AVERAGE_MODE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// stores the average mode
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_AVERAGE_MODE : public UTL_PROPERTY_ENUM_PM1D<RF_AVERAGE_MODE>
	{
		public:
			UTL_RAVEN_PR_AVERAGE_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) :
			UTL_PROPERTY_ENUM_PM1D<RF_AVERAGE_MODE> (property_id, description, max_chans, RF_AVERAGE_UTP)
			{
				AddConstraint(RF_AVERAGE_UTP);
				AddConstraint(RF_AVERAGE_POWER);
			}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_AVERAGES
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_AVERAGES : public UTL_PROPERTY_UNSIGNED_PM1D
	{
		public:
			UTL_RAVEN_PR_AVERAGES(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, max_chans, 1) {}
			void GetConstraints(unsigned int& mini, unsigned int& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_CARRIER
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_CARRIER : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RAVEN_PR_CARRIER(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_CONNECTION
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_CONNECTION : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
	{
		public:
			UTL_RAVEN_PR_CONNECTION(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, max_chans, CONNECT_OFF) 
			{
				AddConstraint(CONNECT_OFF);
				AddConstraint(CONNECT_ON);
			}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_CONVERTER_RATE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_CONVERTER_RATE : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RAVEN_PR_CONVERTER_RATE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
			double MinConverterRate() const;
			double MaxConverterRate() const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_DECIMATION_RATIO
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_DECIMATION_RATIO : public UTL_PROPERTY_UNSIGNED_PM1D
	{
		public:
			UTL_RAVEN_PR_DECIMATION_RATIO(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, max_chans, 1) {}
			void GetConstraints(unsigned int& mini, unsigned int& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_DIG_FILTER_FREQUENCY
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_DIG_FILTER_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RAVEN_PR_DIG_FILTER_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_DIG_IF_FREQUENCY
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_DIG_IF_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RAVEN_PR_DIG_IF_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_DIG_LO_FREQUENCY
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_DIG_LO_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RAVEN_PR_DIG_LO_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_DIG_MEASURE_SETUP
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_DIG_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_RAVEN_PR_DIG_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
			bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
			void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
			unsigned long m_averages;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_DUT_GAIN
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_DUT_GAIN : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RAVEN_PR_DUT_GAIN(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_ENVELOPE_POWER
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_ENVELOPE_POWER : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_RAVEN_PR_ENVELOPE_POWER(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
			bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
			void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_ENVELOPE_POWER_READ
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_ENVELOPE_POWER_READ : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RAVEN_PR_ENVELOPE_POWER_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D(property_id, description, max_chans, -200.0) {}
			void Read (const utl_IPinML& pins, FloatM1D& value);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_FILTER_FREQUENCY
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_FILTER_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RAVEN_PR_FILTER_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_FILTER_TYPE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// stores the measure filter type
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_FILTER_TYPE : public UTL_PROPERTY_ENUM_PM1D<RF_FILTER_TYPE>
	{
	  public:

		// constructor
		UTL_RAVEN_PR_FILTER_TYPE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
		UTL_PROPERTY_ENUM_PM1D<RF_FILTER_TYPE> (property_id, description, maxChannels, RF_FILTER_LOW_PASS)
		{
		  AddConstraint(RF_FILTER_NONE);
		  AddConstraint(RF_FILTER_LOW_PASS);
		  AddConstraint(RF_FILTER_HIGH_PASS);
		}
	};


	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_FREQUENCY_DOMAIN_READ
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_FREQUENCY_DOMAIN_READ : public UTL_PROPERTY_FLOAT_PM2D
	{
		public:
			UTL_RAVEN_PR_FREQUENCY_DOMAIN_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM2D(property_id, description) {}
			void Read (const utl_IPinML& pins, FloatM2D& value);
			FloatM2D m_td_data;
			FloatM1D m_fd_data_m1d[4];
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_FREQUENCY_TONE_1
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_FREQUENCY_TONE_1 : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RAVEN_PR_FREQUENCY_TONE_1(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_FREQUENCY_TYPE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_FREQUENCY_TYPE : public UTL_PROPERTY_ENUM_PM1D<RF_FREQUENCY_TYPE>
	{
		public:
			UTL_RAVEN_PR_FREQUENCY_TYPE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : 
			UTL_PROPERTY_ENUM_PM1D<RF_FREQUENCY_TYPE> (property_id, description, max_chans, RF_IF_FREQUENCY) 
			{
				AddConstraint(RF_IF_FREQUENCY);
				AddConstraint(RF_LO_FREQUENCY);
			}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_GENERATOR_COMMAND
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_GENERATOR_COMMAND : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_RAVEN_PR_GENERATOR_COMMAND(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
			bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
			void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
	};


	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_GENERATOR_ID_TONE_1
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_GENERATOR_ID_TONE_1 : public UTL_PROPERTY_ENUM_PM1D<RF_GENERATOR>
	{
		public:
			UTL_RAVEN_PR_GENERATOR_ID_TONE_1(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : 
			UTL_PROPERTY_ENUM_PM1D<RF_GENERATOR> (property_id, description, max_chans, RF_GENERATOR_NONE)
			{
				AddConstraint(RF_GENERATOR_NONE);
				AddConstraint(RF_GENERATOR_1);
				AddConstraint(RF_GENERATOR_2);
			}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_GENERATOR_LEVEL_TONE_1
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_GENERATOR_LEVEL_TONE_1 : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RAVEN_PR_GENERATOR_LEVEL_TONE_1(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_IF_FREQUENCY
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_IF_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RAVEN_PR_IF_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_IF_GAIN
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_IF_GAIN : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RAVEN_PR_IF_GAIN(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_IF_DET_TO_DIG_SLOPE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_IF_DET_TO_DIG_SLOPE : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RAVEN_PR_IF_DET_TO_DIG_SLOPE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_IF_DET_TO_DIG_OFFSET
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_IF_DET_TO_DIG_OFFSET : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RAVEN_PR_IF_DET_TO_DIG_OFFSET(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};


	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_IF_OUTPUT
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_IF_OUTPUT : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
	{
		public:
			UTL_RAVEN_PR_IF_OUTPUT(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, max_chans, CONNECT_OFF) 
			{
				AddConstraint(CONNECT_OFF);
				AddConstraint(CONNECT_ON);
			}
	};


	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_IF_OUTPUT_PATH
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	typedef	enum
	{
		IF_OUTPUT_OFF	= 0,
		DIGITIZER_CONN	= 1,
		EXTERNAL_CONN	= 2,
		MONITOR_CONN	= 4

	}  LocalIFOutput;

	class UTL_RAVEN_PR_IF_OUTPUT_PATH : public UTL_PROPERTY_ENUM_PM1D<RF_IF_OUTPUT>
	{
		public:
			UTL_RAVEN_PR_IF_OUTPUT_PATH(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : 
			UTL_PROPERTY_ENUM_PM1D<RF_IF_OUTPUT> (property_id, description, max_chans, RF_IF_TO_ANALOG_MONITOR) 
			{
				AddConstraint(RF_IF_TO_ANALOG_MONITOR);
				outputSettings[ 0 ] = IF_OUTPUT_OFF;
				outputSettings[ 1 ] = IF_OUTPUT_OFF;
			}
			bool	DigitizerSet( int port ) { return (outputSettings[ (port - 1) % 2 ] & DIGITIZER_CONN) ? true : false; }
			bool	ExternalSet	( int port ) { return (outputSettings[ (port - 1) % 2 ] & EXTERNAL_CONN)  ? true : false; }
			bool	MonitorSet	( int port ) { return (outputSettings[ (port - 1) % 2 ] & MONITOR_CONN)   ? true : false; }
			unsigned int outputSettings[2];
	};


	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_IF_OUTPUT_SETUP
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_IF_OUTPUT_SETUP : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_RAVEN_PR_IF_OUTPUT_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML (property_id, description) {}
			bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
			void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
	};


	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_IF_RESPONSE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_IF_RESPONSE : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RAVEN_PR_IF_RESPONSE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, RAVEN_PORTS, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_INITIALIZE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_INITIALIZE : public UTL_PROPERTY_INT
	{
		public:
			UTL_RAVEN_PR_INITIALIZE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_INT (property_id, description) {}
			void Write(const int& value);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_INVALID_MEASURE_VALUE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_INVALID_MEASURE_VALUE : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RAVEN_PR_INVALID_MEASURE_VALUE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, UTL_FAIL_VALUE) {}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_LEVEL_TONE_1
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_LEVEL_TONE_1 : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RAVEN_PR_LEVEL_TONE_1(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_MEASURE_LO_FREQUENCY
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_MEASURE_LO_FREQUENCY : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_RAVEN_PR_MEASURE_LO_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML (property_id, description) {}
			bool Validate ( const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value ) const;
			void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_LO_FREQUENCY
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_LO_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RAVEN_PR_LO_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_LO_OFFSET
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_LO_OFFSET : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RAVEN_PR_LO_OFFSET(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};


	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_LOOPS
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_LOOPS : public UTL_PROPERTY_UNSIGNED_PM1D
	{
		public:
			UTL_RAVEN_PR_LOOPS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, max_chans, 1) {}
			void GetConstraints(unsigned int& mini, unsigned int& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_MEASURE_FREQUENCY
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_MEASURE_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RAVEN_PR_MEASURE_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			bool Validate (const utl_IPinML& pins, const FloatM1D& value) const;
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_MEASURE_LEVEL
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_MEASURE_LEVEL : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RAVEN_PR_MEASURE_LEVEL(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_MEASURE_LEVEL_OFFSET
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_MEASURE_LEVEL_OFFSET : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RAVEN_PR_MEASURE_LEVEL_OFFSET(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_MEASURE_MODE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_MEASURE_MODE : public UTL_PROPERTY_ENUM_PM1D<RF_MEASURE_MODE>
	{
		public:
 			UTL_RAVEN_PR_MEASURE_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_ENUM_PM1D<RF_MEASURE_MODE> (property_id, description, max_chans, RF_SCALAR) 
			{
				AddConstraint(RF_SCALAR);
				AddConstraint(RF_INCIDENT);
				AddConstraint(RF_REFLECTED);
			}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_MEASURE_PERFORMANCE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_MEASURE_PERFORMANCE : public UTL_PROPERTY_ENUM_S<RF_PERFORMANCE>
	{
		public:
			UTL_RAVEN_PR_MEASURE_PERFORMANCE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_ENUM_S<RF_PERFORMANCE> (property_id, description, RF_PERFORMANCE_HIGH_LINEARITY) 
			{
				AddConstraint(RF_PERFORMANCE_HIGH_LINEARITY);
				AddConstraint(RF_PERFORMANCE_HIGH_SNR);
			}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_MEASURE_READ
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_MEASURE_READ : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RAVEN_PR_MEASURE_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D(property_id, description, max_chans, -200.0) {}
			void Read (const utl_IPinML& pins, FloatM1D& value);
			FloatM2D m_td_data;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_MEASURE_SETUP
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_RAVEN_PR_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
			bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
			void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_MEASURE_START
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_MEASURE_START : public UTL_PROPERTY_INT_PINML
	{
		public:
    UTL_RAVEN_PR_MEASURE_START(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, UTL_RF_MEASURE_TASK_ENUM task) : UTL_PROPERTY_INT_PINML(property_id, description) { m_task = task; }
			void Write (const utl_IPinML& pins, const int& value);
			void StartScalar(const utl_IPinML pins);
			void StartNoise(const utl_IPinML pins, const bool termination);
			void StartVector1Port(const utl_IPinML pins);
			void StartVector2Port(const utl_IPinML pins1);
			FloatM2D m_td_data;
			UTL_RF_MEASURE_TASK_ENUM m_task;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_MODULATION
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_MODULATION : public UTL_PROPERTY_BOOL_PM1D
	{
		public:
			UTL_RAVEN_PR_MODULATION(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_BOOL_PM1D (property_id, description, max_chans, false) {}
			void Write(const utl_IPinML& pins, const BoolM1D& modulation);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_NOISE_MEASURE_READ
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_NOISE_MEASURE_READ : public UTL_PROPERTY_FLOAT_PM2D
	{
		public:
			UTL_RAVEN_PR_NOISE_MEASURE_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM2D(property_id, description) {}
			void Read (const utl_IPinML& pins, FloatM2D& value);
			FloatM2D m_td_data;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_NOISE_MEASURE_SETUP
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_NOISE_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_RAVEN_PR_NOISE_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
			bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
			void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
			PinML m_pins;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_NOISE_POWER_COLD
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_NOISE_POWER_COLD : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RAVEN_PR_NOISE_POWER_COLD(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_NOISE_POWER_HOT
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_NOISE_POWER_HOT : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RAVEN_PR_NOISE_POWER_HOT(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_NOISE_SOURCE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_NOISE_SOURCE : public UTL_PROPERTY_ENUM_PM1D<RF_NOISE_SOURCE>
	{
		public:
			UTL_RAVEN_PR_NOISE_SOURCE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_ENUM_PM1D<RF_NOISE_SOURCE> (property_id, description, max_chans, RF_NOISE_OFF)
			{
				AddConstraint(RF_NOISE_OFF);
				AddConstraint(RF_NOISE_ON);
			}
			void Write(const utl_IPinML& pins, const RFNoiseSourceM1D& noise);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_NOISE_SOURCE_CONNECTION
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_NOISE_SOURCE_CONNECTION : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
	{
		public:
			UTL_RAVEN_PR_NOISE_SOURCE_CONNECTION(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, max_chans, CONNECT_OFF)
			{
				AddConstraint(CONNECT_OFF);
				AddConstraint(CONNECT_ON);
			}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_NOISE_SOURCE_FREQUENCY
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_NOISE_SOURCE_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RAVEN_PR_NOISE_SOURCE_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};


	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_OCCUPIED_BANDWIDTH
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_OCCUPIED_BANDWIDTH : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RAVEN_PR_OCCUPIED_BANDWIDTH(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_PATH_MODE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_PATH_MODE : public UTL_PROPERTY_ENUM_PM1D<RF_PATH_MODE>
	{
		public:
			UTL_RAVEN_PR_PATH_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_ENUM_PM1D<RF_PATH_MODE> (property_id, description, max_chans, RF_PATH_NORMAL)
			{
				AddConstraint(RF_PATH_NORMAL);
				AddConstraint(RF_PATH_LOCKED);
			}
			bool Validate (const utl_IPinML& pins, const RFPathModeM1D& mode) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_POWER
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_POWER : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RAVEN_PR_POWER(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_PRECISION
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_PRECISION : public UTL_PROPERTY_ENUM_PM1D<RF_PRECISION>
	{
		public:
			UTL_RAVEN_PR_PRECISION(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_ENUM_PM1D<RF_PRECISION> (property_id, description, max_chans, RF_LOW_PRECISION)
			{
				AddConstraint(RF_HIGH_PRECISION);
				AddConstraint(RF_LOW_PRECISION);
			}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_PREPARE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_PREPARE : public UTL_PROPERTY_INT
	{
		public:
			UTL_RAVEN_PR_PREPARE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_INT (property_id, description) {}
			void Write(const int& value);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_QUIET_MODE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_QUIET_MODE : public UTL_PROPERTY_BOOL_S
	{
		public:
			UTL_RAVEN_PR_QUIET_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_BOOL_S (property_id, description, false) {}
			void Write(const BoolS& QuietMode);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_READ_CALFACTORS
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_READ_CALFACTORS : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_RAVEN_PR_READ_CALFACTORS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
			void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
			double* ReadIFFrequency(const int instance, const RF_PORT port, const double frequency, const int dig, int* num_factors = NULL);
			FACTOR_TYPE* Get(const RAVEN_CAL_FACTOR factor, const int key1, const int key2, const int key3, const int key4, const int key5, const int key6, const int key7, const int key8, 
											 const double frequency, const bool interpolate = true, FACTOR_TYPE* offset = NULL, const bool error = true, int* num_factors = NULL);
			double m_frequency;
			RF_NOISE_CALFACTOR_TYPE m_noiseFactorType;
			PinML m_vector2ndPort;
			FloatM1D m_if_frequencies;
			FloatM1D m_bandwidths;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_RECEIVE_PATH
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_RECEIVE_PATH : public UTL_PROPERTY_ENUM_PM1D<RF_RCV_PATH>
	{
		public:
			UTL_RAVEN_PR_RECEIVE_PATH(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : 
			UTL_PROPERTY_ENUM_PM1D<RF_RCV_PATH>(property_id, description, max_chans, RF_RCV_PATH_UNKNOWN)
			{
				AddConstraint(RF_RCV_PATH_1);
				AddConstraint(RF_RCV_PATH_2);
				AddConstraint(RF_RCV_PATH_3);
				AddConstraint(RF_RCV_PATH_4);
				AddConstraint(RF_RCV_PATH_5);
				AddConstraint(RF_RCV_PATH_6);
				AddConstraint(RF_RCV_PATH_7);
				AddConstraint(RF_RCV_PATH_8);
				AddConstraint(RF_RCV_PATH_9);
				AddConstraint(RF_RCV_PATH_10);
				AddConstraint(RF_RCV_PATH_11);
				AddConstraint(RF_RCV_PATH_12);
				AddConstraint(RF_RCV_PATH_13);
				AddConstraint(RF_RCV_PATH_14);
				AddConstraint(RF_RCV_PATH_15);
				AddConstraint(RF_RCV_PATH_16);
				AddConstraint(RF_RCV_PATH_17);
			}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_READ_IF_CALFACTORS
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_READ_IF_CALFACTORS : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RAVEN_PR_READ_IF_CALFACTORS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM1D(property_id, description, RAVEN_PORTS, 0.0) {}
			void Read(const utl_IPinML& pins, FloatM1D& results);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_READ_NOISE_CALFACTORS
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_READ_NOISE_CALFACTORS : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RAVEN_PR_READ_NOISE_CALFACTORS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM1D(property_id, description, RAVEN_PORTS, 0.0) {}
			void Read(const utl_IPinML& pins, FloatM1D& results);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_READ_SETUP
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_READ_SETUP : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_RAVEN_PR_READ_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
			//bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
			void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
			UnsignedS _decimation_ratio;
			FloatM _carrier;
			RFFrequencyTypeS _frequency_type;
			FloatM _frequency;
			UnsignedS _undersampling_factor;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_READ_VECTOR_1PORT_CALFACTORS
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_READ_VECTOR_1PORT_CALFACTORS : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RAVEN_PR_READ_VECTOR_1PORT_CALFACTORS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM1D(property_id, description, RAVEN_PORTS, 0.0) {}
			void Read(const utl_IPinML& pins, FloatM1D& results);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_READ_VECTOR_2PORT_CALFACTORS
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_READ_VECTOR_2PORT_CALFACTORS : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RAVEN_PR_READ_VECTOR_2PORT_CALFACTORS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM1D(property_id, description, RAVEN_PORTS, 0.0) {}
			void Read(const utl_IPinML& pins, FloatM1D& results);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_RESOLUTION_BANDWIDTH
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_RESOLUTION_BANDWIDTH : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RAVEN_PR_RESOLUTION_BANDWIDTH(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_RF_GAIN
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_RF_GAIN : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RAVEN_PR_RF_GAIN(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_RF_CALFACTOR
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_RF_CALFACTOR : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RAVEN_PR_RF_CALFACTOR(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_SAMPLE_RATE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_SAMPLE_RATE : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RAVEN_PR_SAMPLE_RATE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_SAMPLES
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_SAMPLES : public UTL_PROPERTY_UNSIGNED_PM1D
	{
		public:
			UTL_RAVEN_PR_SAMPLES(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, max_chans, 1) {}
			void GetConstraints(unsigned int& mini, unsigned int& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_SEQUENCE_MODE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_SEQUENCE_MODE : public UTL_PROPERTY_ENUM_PM1D<RF_SEQUENCE_MODE>
	{
		public:
			UTL_RAVEN_PR_SEQUENCE_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : 
			UTL_PROPERTY_ENUM_PM1D<RF_SEQUENCE_MODE> (property_id, description, max_chans, RF_SEQUENCE_INTERNAL)
			{
				AddConstraint(RF_SEQUENCE_INTERNAL);
				AddConstraint(RF_SEQUENCE_USER);
			}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_SET_USERCAL
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_SET_USERCAL : public UTL_PROPERTY_STRUCT
	{
		public:
			UTL_RAVEN_PR_SET_USERCAL(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT (property_id, description), userCal(NULL) {}
			void Write (const UTL_GENERIC_STRUCT& value);
			RFUserCal* getUserCal() { return (userCal ? (userCal->isOn() ? userCal : NULL) : NULL); }
		private:
			RFUserCal* userCal;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_SETUP
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_SETUP : public UTL_PROPERTY_STRING_S
	{
		public:
			UTL_RAVEN_PR_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRING_S (property_id, description, "") {}
			void Write(const StringS& value);
			void ResolveReservedResources(bool& src, bool& msr);
			bool CheckPortModuleConstraint();
			bool ResolveSource(const RF_SETUP_MODE setup_mode = (RF_SETUP_MODE)0xFFFF, const RF_RESOURCE_MODE resource_mode = (RF_RESOURCE_MODE)0xFFFF);
			bool ResolveMeasure();
		private:
            RF_PORT m_port[RAVEN_PORTS];
			bool m_awg_reserved[RAVEN_AWG_CHANNELS];
			bool m_dig_reserved[RAVEN_DIG_CHANNELS];
			bool m_gen_free[RAVEN_SOURCE_GENERATORS];
			bool m_option_forced;
			bool m_same_board;
            bool m_distinct_board;
			unsigned short m_option[RAVEN_PORTS];
			unsigned short m_ports; 
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_SLICE_SAMPLES
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_SLICE_SAMPLES : public UTL_PROPERTY_UNSIGNED_PM1D
	{
		public:
			UTL_RAVEN_PR_SLICE_SAMPLES(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, max_chans, 1) {}
			void GetConstraints(unsigned int& mini, unsigned int& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_SOURCE_LEVEL_OFFSET
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_SOURCE_LEVEL_OFFSET : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RAVEN_PR_SOURCE_LEVEL_OFFSET(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_SOURCE_NOISE_SETUP
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_SOURCE_NOISE_SETUP : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RAVEN_PR_SOURCE_NOISE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
			void Write(const utl_IPinML& pins, const FloatM1D& frequency);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_SOURCE_PATH
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_SOURCE_PATH : public UTL_PROPERTY_ENUM_PM1D<RF_SRC_PATH>
	{
		public:
			UTL_RAVEN_PR_SOURCE_PATH(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : 
			UTL_PROPERTY_ENUM_PM1D<RF_SRC_PATH>(property_id, description, max_chans, RF_SRC_PATH_UNKNOWN)
			{
				AddConstraint(RF_SRC_PATH_1);
			}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_SOURCE_PERFORMANCE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_SOURCE_PERFORMANCE : public UTL_PROPERTY_ENUM_S<RF_PERFORMANCE>
	{
		public:
			UTL_RAVEN_PR_SOURCE_PERFORMANCE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_ENUM_S<RF_PERFORMANCE> (property_id, description, RF_PERFORMANCE_HIGH_LINEARITY) 
			{
				AddConstraint(RF_PERFORMANCE_HIGH_LINEARITY);
				AddConstraint(RF_PERFORMANCE_HIGH_SNR);
				AddConstraint(RF_PERFORMANCE_CONSTANT_VSWR);
				AddConstraint((RF_PERFORMANCE)(RF_PERFORMANCE_CONSTANT_VSWR | RF_PERFORMANCE_HIGH_SNR));
			}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_SOURCE_SETUP
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_SOURCE_SETUP : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_RAVEN_PR_SOURCE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
			bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
			void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
			void SetupSourceCommonPath (const RF_PORT port, const RF_GENERATOR generator, const double level, const double frequency, const bool locked);
			
			void CheckBestDSAValuesForOneAttLevel (double AttLevel, double targetLevel, double * PortInDSA, double * PortOutDSA, int & bestPortIn, int & bestPortOut, double & gainDiff);
			
			void GetBestDSACombo (double targetAttenuation, double * PortInDSA, double * PortOutDSA, int & pInDSAIndex, int & pOutDSAIndex, double & leftoverDiff);
			
			void SetupSourcePortPath (const RF_PORT port, const double frequency);
			void SetupSourcePortPath (const RF_PORT port, const RAVEN_SRC_FACTORS& factors, const double frequency, const bool locked);
			
			void SetupSourceMuxPorts (bool * brick1Ports, bool * brick2Ports);
			
			double GetSourceGain (const RF_PORT port, const double frequency, const double level, RF_ADJACENT_PORT_MODULE adjacent);
			
			double GetSourceGain (const RF_PORT port, const double frequency, const double level, RF_ADJACENT_PORT_MODULE adjacent, const RAVEN_SRC_FACTORS& factors);
																									
			double GetPortDSAInputCalFactor (const RF_PORT port, const RF_MODULE mux, const double frequency, double* offset);
	};

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // UTL_RAVEN_PR_START
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class UTL_RAVEN_PR_START : public UTL_PROPERTY_INT_PINML
  {
    public:
      UTL_RAVEN_PR_START(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_INT_PINML (property_id, description) {}
      void Write(const utl_IPinML& pins, const int& value) {}
  };
  
  
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_SYNC_MODE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_SYNC_MODE : public UTL_PROPERTY_ENUM_S<RF_SYNC_MODE>
	{
		public:
			UTL_RAVEN_PR_SYNC_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_ENUM_S<RF_SYNC_MODE> (property_id, description, RF_SYNC_MODE_SYNCHRONOUS) 
			{
				AddConstraint(RF_SYNC_MODE_SYNCHRONOUS);
				AddConstraint(RF_SYNC_MODE_ASYNCHRONOUS);
			}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_TERMINATION
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_TERMINATION : public UTL_PROPERTY_INT_PINML
	{
		public:
			UTL_RAVEN_PR_TERMINATION(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_INT_PINML(property_id, description) {}
			void Write (const utl_IPinML& pins, const int& value);
	};


	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_TIME_DOMAIN_READ
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_TIME_DOMAIN_READ : public UTL_PROPERTY_FLOAT_PM2D
	{
		public:
			UTL_RAVEN_PR_TIME_DOMAIN_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM2D(property_id, description) {}
			void Read (const utl_IPinML& pins, FloatM2D& value);
			void ReadRaw (const PinM& pin, UTL_DSP_WAVEFORM* waveform, const UnsignedM& offset, const unsigned long size, FloatM2D& data, const short pin_index = -1, const bool enable_fir = false);
			void BuildFIRFilter(const utl_IPinMLIter i_pin, const int dig, const double rate);
			FloatM2D _fir_filter;
			FloatM2D m_td_data;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_TO_DSP_GAIN_OFFSET
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_TO_DSP_GAIN_OFFSET : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_RAVEN_PR_TO_DSP_GAIN_OFFSET(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
			bool Validate (const utl_IPinML& pins1, const UTL_GENERIC_STRUCT& value) const;
			void Write (const utl_IPinML& pins1, const UTL_GENERIC_STRUCT& value);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_USER_MEASURE_READ
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_USER_MEASURE_READ : public UTL_PROPERTY_FLOAT_PM2D
	{
		public:
			UTL_RAVEN_PR_USER_MEASURE_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM2D(property_id, description) {}
			void Read (const utl_IPinML& pins, FloatM2D& value);
			FloatM2D m_td_data;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_USER_MEASURE_SETUP
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_USER_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_RAVEN_PR_USER_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) 
			{
				m_IFGainDet[0]     = 0.0;
				m_IFGainDet[1]     = 0.0;
				m_IFResponseDet[0] = 0.0;
				m_IFResponseDet[1] = 0.0;
			}
			bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
			void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
			double m_IFGainDet[2];
			double m_IFResponseDet[2];
			utl_IPinML m_pins;
			RF_IF_PATH m_if_path;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_VECTOR_1PORT_MEASURE_READ
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_VECTOR_1PORT_MEASURE_READ : public UTL_PROPERTY_FLOAT_PM2D
	{
		public:
			UTL_RAVEN_PR_VECTOR_1PORT_MEASURE_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM2D(property_id, description) {}
			void Read (const utl_IPinML& pins, FloatM2D& value); 
			FloatM2D m_td_data;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_VECTOR_1PORT_MEASURE_SETUP
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_VECTOR_1PORT_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_RAVEN_PR_VECTOR_1PORT_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
			bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
			void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 
			double m_capture_wait;
			FloatM1D m_level;
			FloatM1D m_if_frequency;
			unsigned long m_ratio_averages;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_VECTOR_2PORT_MEASURE_READ
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_VECTOR_2PORT_MEASURE_READ : public UTL_PROPERTY_FLOAT_PM2D
	{
		public:
			UTL_RAVEN_PR_VECTOR_2PORT_MEASURE_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM2D(property_id, description) {}
			void Read (const utl_IPinML& pins, FloatM2D& value); 
			FloatM2D m_td_data;
			FloatM2D m_td_data_2nd;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_VECTOR_2PORT_MEASURE_SETUP
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_VECTOR_2PORT_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_RAVEN_PR_VECTOR_2PORT_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
			bool Validate (const utl_IPinML& pins1, const UTL_GENERIC_STRUCT& value) const;
			void Write (const utl_IPinML& pins1, const UTL_GENERIC_STRUCT& value);
			double m_capture_wait;
			double m_user_wait;
			FloatM1D m_level;
			FloatM1D m_if_frequency;
			double m_dut_gain;
			PinML m_pins;
			PinML m_dig_pins;
			unsigned long m_ratio_averages;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_VECTOR_WAIT
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_VECTOR_WAIT : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RAVEN_PR_VECTOR_WAIT(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_VECTOR_RATIO_AVERAGES
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_VECTOR_RATIO_AVERAGES : public UTL_PROPERTY_UNSIGNED_PM1D
	{
		public:
			UTL_RAVEN_PR_VECTOR_RATIO_AVERAGES(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, max_chans, 1) {}
			void GetConstraints(unsigned int& mini, unsigned int& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RAVEN_PR_WAVEFORM_LOAD
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RAVEN_PR_WAVEFORM_LOAD : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_RAVEN_PR_WAVEFORM_LOAD(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
      void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
	}; 

}

#endif

