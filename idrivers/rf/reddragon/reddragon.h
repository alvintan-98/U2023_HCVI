#pragma once
/*************************************************************************\
* (c) Copyright 2019-2021, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// reddragon.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include <UnisonDiag.h>
#include <UnisonDriverDiag.h>
#include "target_name.h"

// /vobs/idrivers
#include "support_lib/rf/rf_math.h"
#include "support_lib/rf/rf_properties.h"
#include "rf/reddragon/reddragon_config.h"
#include "rf/reddragon/reddragon_data.h"
#include "rf/reddragon/reddragon_driver.h"
#include "rf/reddragon/reddragon_mux_module.h"
#include "rf/reddragon/reddragon_port_module.h"
#include "rf/reddragon/reddragon_brick.h"
#include "rf/reddragon/reddragon_hardware.h"
#include "rf/reddragon/reddragon_cal_object.h"
#include "cosmlib/numeric/ApproximationSearch.h"


namespace REDDRAGON
{
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// DEFINITIONS
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  
  // hardware object pointer
  extern REDDRAGON_HARDWARE* REDDRAGONHW;
  
  // setup manager object pointer
  extern UTL_RF_SETUP_MANAGER* REDDRAGONSM;
  
  // waveform manager object pointer
  extern UTL_WAVEFORM_MANAGER* REDDRAGONWM;
  extern UTL_RF_WAVEFORM_MANAGER *REDDRAGONRFWM;

  // generic DSP driver property manager object pointer
  extern UTL_PROPERTY_MANAGER* REDDRAGONDSPPM;

  // system property manager object pointer  
  extern UTL_PROPERTY_MANAGER* REDDRAGONSYSPM;
  
  // resource manager object pointer
  extern UTL_RESOURCE_MANAGER* REDDRAGONRM;

  // delay manager object pointer
  extern UTL_DELAY_MANAGER* REDDRAGONDM;

  // reddragon property manager object pointer
  extern UTL_PROPERTY_MANAGER* REDDRAGONPM;
  
  // cal object
  extern UTL_CAL_OBJECT* REDDRAGONCAL;

  // commmon properties object
  extern RFS::PROPERTIES* PRS;
  
  // DUTSparameters M2D array for noise
  extern FloatM2D NoiseDUTSpar;
  
	// driver
	#define REDDRAGON_NAME "reddragon"
	#define REDDRAGON_GENERIC_NAME "rf"
	#define REDDRAGON_NO_FLOAT 8.589934592e9
																		
	// bit operation macros                 
	#undef BIT
	#define BIT(bit)                        (1 << (bit))
	#undef SET
	#define SET(bit)                        (BIT((bit) + 1) | BIT(bit))
	#undef CLEAR
	#define CLEAR(bit)                      (BIT((bit) + 1))

	// ADC setup
	#define REDDRAGON_BIT_ADC_SETUP              0x3C49

	#ifdef REDDRAGONDEBUG
		RF_DEBUG REDDRAGONDebug = RF_DEBUG_OFF;
		bool REDDRAGONDebugActive = false;
//		bool isReddragonRatioLoop;
//		unsigned long numRatioLoops;
//		unsigned long capturesPerRatioLoop;

	#else
		extern RF_DEBUG REDDRAGONDebug;
		extern bool REDDRAGONDebugActive;
//		extern bool isReddragonRatioLoop;
//		extern unsigned long numRatioLoops;
//		extern unsigned long capturesPerRatioLoop;
	#endif

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// PROPERTY CLASSES
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_AVERAGE_MODE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// stores the average mode
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_AVERAGE_MODE : public UTL_PROPERTY_ENUM_PM1D<RF_AVERAGE_MODE>
	{
		public:
			UTL_REDDRAGON_PR_AVERAGE_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) :
			UTL_PROPERTY_ENUM_PM1D<RF_AVERAGE_MODE> (property_id, description, max_chans, RF_AVERAGE_UTP)
			{
				AddConstraint(RF_AVERAGE_UTP);
				AddConstraint(RF_AVERAGE_POWER);
			}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_AVERAGES
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_AVERAGES : public UTL_PROPERTY_UNSIGNED_PM1D
	{
		public:
			UTL_REDDRAGON_PR_AVERAGES(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, max_chans, 1) {}
			void GetConstraints(unsigned int& mini, unsigned int& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_CARRIER
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_CARRIER : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_CARRIER(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_CONNECTION
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_CONNECTION : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
	{
		public:
			UTL_REDDRAGON_PR_CONNECTION(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, max_chans, CONNECT_OFF) 
			{
				AddConstraint(CONNECT_OFF);
				AddConstraint(CONNECT_ON);
			}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_CONVERTER_RATE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_CONVERTER_RATE : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_CONVERTER_RATE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 200.0e6) {}
			void GetConstraints(double& mini, double& maxi) const;

			double MinConverterRate() const;
			double MaxConverterRate() const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_DECIMATION_RATIO
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_DECIMATION_RATIO : public UTL_PROPERTY_UNSIGNED_PM1D
	{
		public:
			UTL_REDDRAGON_PR_DECIMATION_RATIO(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, max_chans, 1) {}
			void GetConstraints(unsigned int& mini, unsigned int& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_DIG_FILTER_FREQUENCY
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_DIG_FILTER_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_DIG_FILTER_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 300e6) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_DIG_IF_FREQUENCY
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_DIG_IF_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_DIG_IF_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_DIG_LO_FREQUENCY
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_DIG_LO_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_DIG_LO_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_DIG_MEASURE_SETUP
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_DIG_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_REDDRAGON_PR_DIG_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
			bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
			void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
			unsigned long m_averages;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_DIPLEXER_FREQUENCY
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// stores the measure diplexer frequency
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_DIPLEXER_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_DIPLEXER_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_DUT_GAIN
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_DUT_GAIN : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_DUT_GAIN(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_ENVELOPE_POWER
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_ENVELOPE_POWER : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_REDDRAGON_PR_ENVELOPE_POWER(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
			bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
			void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_ENVELOPE_POWER_READ
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_ENVELOPE_POWER_READ : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_ENVELOPE_POWER_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D(property_id, description, max_chans, -200.0) {}
			void Read (const utl_IPinML& pins, FloatM1D& value);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_FILTER_FREQUENCY
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_FILTER_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_FILTER_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_FILTER_TYPE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// stores the measure filter type
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_FILTER_TYPE : public UTL_PROPERTY_ENUM_PM1D<RF_FILTER_TYPE>
	{
		public:
			UTL_REDDRAGON_PR_FILTER_TYPE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_ENUM_PM1D<RF_FILTER_TYPE> (property_id, description, max_chans, RF_FILTER_LOW_PASS)
			{
				AddConstraint(RF_FILTER_NONE);
				AddConstraint(RF_FILTER_LOW_PASS);
				AddConstraint(RF_FILTER_HIGH_PASS);
				AddConstraint(RF_FILTER_BAND_PASS);
			}
	};


	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_FREQUENCY_DOMAIN_READ
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_FREQUENCY_DOMAIN_READ : public UTL_PROPERTY_FLOAT_PM2D
	{
		public:
			UTL_REDDRAGON_PR_FREQUENCY_DOMAIN_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM2D(property_id, description) {}
			void Read (const utl_IPinML& pins, FloatM2D& value);
			FloatM2D m_td_data;
			FloatM1D m_fd_data_m1d[8];
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_FREQUENCY_TONE_1
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_FREQUENCY_TONE_1 : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_FREQUENCY_TONE_1(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_FREQUENCY_TONE_2
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_FREQUENCY_TONE_2 : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_FREQUENCY_TONE_2(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_FREQUENCY_TYPE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_FREQUENCY_TYPE : public UTL_PROPERTY_ENUM_PM1D<RF_FREQUENCY_TYPE>
	{
		public:
			UTL_REDDRAGON_PR_FREQUENCY_TYPE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : 
			UTL_PROPERTY_ENUM_PM1D<RF_FREQUENCY_TYPE> (property_id, description, max_chans, RF_IF_FREQUENCY) 
			{
				AddConstraint(RF_IF_FREQUENCY);
				AddConstraint(RF_LO_FREQUENCY);
			}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_GENERATOR_COMMAND
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_GENERATOR_COMMAND : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_REDDRAGON_PR_GENERATOR_COMMAND(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
			bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
			void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
	};


	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_GENERATOR_ID_TONE_1
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_GENERATOR_ID_TONE_1 : public UTL_PROPERTY_ENUM_PM1D<RF_GENERATOR>
	{
		public:
			UTL_REDDRAGON_PR_GENERATOR_ID_TONE_1(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : 
			UTL_PROPERTY_ENUM_PM1D<RF_GENERATOR> (property_id, description, max_chans, RF_GENERATOR_NONE)
			{
				AddConstraint(RF_GENERATOR_NONE);
                AddConstraint(RF_GENERATOR_1);
                AddConstraint(RF_GENERATOR_2);
                AddConstraint(RF_GENERATOR_3);
                AddConstraint(RF_GENERATOR_4);
			}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_GENERATOR_ID_TONE_2
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_GENERATOR_ID_TONE_2 : public UTL_PROPERTY_ENUM_PM1D<RF_GENERATOR>
	{
		public:
			UTL_REDDRAGON_PR_GENERATOR_ID_TONE_2(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : 
			UTL_PROPERTY_ENUM_PM1D<RF_GENERATOR> (property_id, description, max_chans, RF_GENERATOR_NONE)
			{
				AddConstraint(RF_GENERATOR_NONE);
                AddConstraint(RF_GENERATOR_1);
                AddConstraint(RF_GENERATOR_2);
                AddConstraint(RF_GENERATOR_3);
                AddConstraint(RF_GENERATOR_4);
			}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_GENERATOR_LEVEL_TONE_1
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_GENERATOR_LEVEL_TONE_1 : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_GENERATOR_LEVEL_TONE_1(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_GENERATOR_LEVEL_TONE_2
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_GENERATOR_LEVEL_TONE_2 : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_GENERATOR_LEVEL_TONE_2(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_HARMONIC
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_HARMONIC : public UTL_PROPERTY_UNSIGNED_PM1D
	{
		public:
			UTL_REDDRAGON_PR_HARMONIC(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, max_chans, 1) {}
			void GetConstraints(unsigned int& mini, unsigned int& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_IF_FREQUENCY
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_IF_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_IF_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_IF_GAIN
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_IF_GAIN : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_IF_GAIN(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_IF_DET_TO_DIG_SLOPE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_IF_DET_TO_DIG_SLOPE : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_IF_DET_TO_DIG_SLOPE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_IF_DET_TO_DIG_OFFSET
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_IF_DET_TO_DIG_OFFSET : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_IF_DET_TO_DIG_OFFSET(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};


	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_IF_OUTPUT
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_IF_OUTPUT : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
	{
		public:
			UTL_REDDRAGON_PR_IF_OUTPUT(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, max_chans, CONNECT_OFF) 
			{
				AddConstraint(CONNECT_OFF);
				AddConstraint(CONNECT_ON);
			}
	};


	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_IF_OUTPUT_PATH
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	typedef	enum
	{
		IF_OUTPUT_OFF	= 0,
		DIGITIZER_CONN	= 1,
		EXTERNAL_CONN	= 2,
		MONITOR_CONN	= 4

	}  LocalIFOutput;

	class UTL_REDDRAGON_PR_IF_OUTPUT_PATH : public UTL_PROPERTY_ENUM_PM1D<RF_IF_OUTPUT>
	{
		public:
			UTL_REDDRAGON_PR_IF_OUTPUT_PATH(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : 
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
	// UTL_REDDRAGON_PR_IF_OUTPUT_SETUP
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_IF_OUTPUT_SETUP : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_REDDRAGON_PR_IF_OUTPUT_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML (property_id, description) {}
			bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
			void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
	};


	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_IF_RESPONSE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_IF_RESPONSE : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_IF_RESPONSE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_INITIALIZE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_INITIALIZE : public UTL_PROPERTY_INT
	{
		public:
			UTL_REDDRAGON_PR_INITIALIZE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_INT (property_id, description) {}
			void Write(const int& value);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_INVALID_MEASURE_VALUE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_INVALID_MEASURE_VALUE : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_INVALID_MEASURE_VALUE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, UTL_FAIL_VALUE) {}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_LEVEL_TONE_1
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_LEVEL_TONE_1 : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_LEVEL_TONE_1(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_LEVEL_TONE_2
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_LEVEL_TONE_2 : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_LEVEL_TONE_2(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_MEASURE_LO_FREQUENCY
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_MEASURE_LO_FREQUENCY : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_REDDRAGON_PR_MEASURE_LO_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML (property_id, description) {}
			bool Validate ( const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value ) const;
			void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_LO_FREQUENCY
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_LO_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_LO_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_LO_OFFSET
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_LO_OFFSET : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_LO_OFFSET(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};


	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_LOOPS
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_LOOPS : public UTL_PROPERTY_UNSIGNED_PM1D
	{
		public:
			UTL_REDDRAGON_PR_LOOPS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, max_chans, 1) {}
			void GetConstraints(unsigned int& mini, unsigned int& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_MEASURE_FREQUENCY
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_MEASURE_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_MEASURE_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			bool Validate (const utl_IPinML& pins, const FloatM1D& value) const;
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_MEASURE_FREQUENCY_STEP
	// for swept measure frequency step size
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_MEASURE_FREQUENCY_STEP : public UTL_PROPERTY_FLOAT_PM1D
	{
	public:
		UTL_REDDRAGON_PR_MEASURE_FREQUENCY_STEP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D(property_id, description, max_chans, 0.0) {}
		bool Validate(utl_IPinML const &pins, FloatM1D const &value) const;
		void GetConstraints(double &mini, double &maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_SWEPT_MEASURE_FREQUENCIES
	// stores the swept measure frequency list
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_SWEPT_MEASURE_FREQUENCIES : public UTL_PROPERTY_FLOAT_S1D
	{
	public:
		UTL_REDDRAGON_PR_SWEPT_MEASURE_FREQUENCIES(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_S1D(property_id, description) {}
		void Read(FloatS1D &value) {
			value = m_frequencies;
		}

		FloatS1D m_frequencies;
	};
	
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_SWEPT_NUM_REQUESTED_FREQS
	// stores the number of frequencies requested by the user
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_SWEPT_NUM_REQUESTED_FREQS : public UTL_PROPERTY_UNSIGNED_S
	{
	public:
		UTL_REDDRAGON_PR_SWEPT_NUM_REQUESTED_FREQS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_UNSIGNED_S(property_id, description, 0) {}

	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_MEASURE_LEVEL
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_MEASURE_LEVEL : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_MEASURE_LEVEL(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_MEASURE_LEVEL_OFFSET
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_MEASURE_LEVEL_OFFSET : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_MEASURE_LEVEL_OFFSET(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_MEASURE_MODE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_MEASURE_MODE : public UTL_PROPERTY_ENUM_PM1D<RF_MEASURE_MODE>
	{
		public:
 			UTL_REDDRAGON_PR_MEASURE_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_ENUM_PM1D<RF_MEASURE_MODE> (property_id, description, max_chans, RF_SCALAR) 
			{
				AddConstraint(RF_SCALAR);
				AddConstraint(RF_INCIDENT);
				AddConstraint(RF_REFLECTED);
			}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_MEASURE_PERFORMANCE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_MEASURE_PERFORMANCE : public UTL_PROPERTY_ENUM_S<RF_PERFORMANCE>
	{
		public:
			UTL_REDDRAGON_PR_MEASURE_PERFORMANCE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_ENUM_S<RF_PERFORMANCE> (property_id, description, RF_PERFORMANCE_HIGH_LINEARITY) 
			{
				AddConstraint(RF_PERFORMANCE_HIGH_LINEARITY);
				AddConstraint(RF_PERFORMANCE_HIGH_SNR);
			}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_MEASURE_READ
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_MEASURE_READ : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_MEASURE_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D(property_id, description, max_chans, -200.0) {}
			void Read (const utl_IPinML& pins, FloatM1D& value);
			FloatM2D m_td_data;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_MEASURE_SETUP
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_REDDRAGON_PR_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
			bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
			void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_MEASURE_START
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_MEASURE_START : public UTL_PROPERTY_INT_PINML
	{
	public:
		UTL_REDDRAGON_PR_MEASURE_START(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, UTL_RF_MEASURE_TASK_ENUM task) :
			UTL_PROPERTY_INT_PINML(property_id, description),
			m_task(task) {}

		void Write (utl_IPinML const &pins, int const &value);
		void StartScalar(utl_IPinML const &pins);
		void StartNoise(utl_IPinML const &pins, bool termination);
		void StartVector1Port(utl_IPinML const &pins);
		void StartVector2Port(utl_IPinML const &pins1);
		void StartSwept1Port(utl_IPinML const &pins);
		void StartSwept2Port(utl_IPinML const &pins1);

		FloatM2D m_td_data;
		UTL_RF_MEASURE_TASK_ENUM m_task;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_MODULATION
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_MODULATION : public UTL_PROPERTY_BOOL_PM1D
	{
		public:
			UTL_REDDRAGON_PR_MODULATION(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_BOOL_PM1D (property_id, description, max_chans, false) {}
			void Write(const utl_IPinML& pins, const BoolM1D& modulation);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_READ_TEMPERATURE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_READ_TEMPERATURE : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_REDDRAGON_PR_READ_TEMPERATURE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
			void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_NOISE_MEASURE_READ
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_NOISE_MEASURE_READ : public UTL_PROPERTY_FLOAT_PM2D
	{
		public:
			UTL_REDDRAGON_PR_NOISE_MEASURE_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM2D(property_id, description) {}
			void Read (const utl_IPinML& pins, FloatM2D& value);
			FloatM2D m_td_data;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_NOISE_MEASURE_SETUP
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_NOISE_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_REDDRAGON_PR_NOISE_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
			bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
			void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
			PinML m_pins;
	};


        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_NOISE_MODE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        class UTL_REDDRAGON_PR_NOISE_MODE : public UTL_PROPERTY_ENUM_S<RF_NOISE_BW>
        {
            public:
                    UTL_REDDRAGON_PR_NOISE_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description ) : UTL_PROPERTY_ENUM_S<RF_NOISE_BW> (property_id, description, RF_NOISE_BW_1)
                    {
                        AddConstraint(RF_NOISE_BW_1);
                        AddConstraint(RF_NOISE_BW_2);
                        AddConstraint(RF_NOISE_BW_3);
                        AddConstraint(RF_NOISE_BW_4);
                    }
                
       };


	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_NOISE_POWER_COLD
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_NOISE_POWER_COLD : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_NOISE_POWER_COLD(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_NOISE_POWER_HOT
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_NOISE_POWER_HOT : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_NOISE_POWER_HOT(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_NOISE_SOURCE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_NOISE_SOURCE : public UTL_PROPERTY_ENUM_PM1D<RF_NOISE_SOURCE>
	{
		public:
			UTL_REDDRAGON_PR_NOISE_SOURCE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_ENUM_PM1D<RF_NOISE_SOURCE> (property_id, description, max_chans, RF_NOISE_OFF)
			{
				AddConstraint(RF_NOISE_OFF);
				AddConstraint(RF_NOISE_ON);
			}
			void Write(const utl_IPinML& pins, const RFNoiseSourceM1D& noise);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_NOISE_SOURCE_CONNECTION
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_NOISE_SOURCE_CONNECTION : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
	{
		public:
			UTL_REDDRAGON_PR_NOISE_SOURCE_CONNECTION(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, max_chans, CONNECT_OFF)
			{
				AddConstraint(CONNECT_OFF);
				AddConstraint(CONNECT_ON);
			}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_NOISE_SOURCE_FREQUENCY
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_NOISE_SOURCE_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_NOISE_SOURCE_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};


	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_OCCUPIED_BANDWIDTH
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_OCCUPIED_BANDWIDTH : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_OCCUPIED_BANDWIDTH(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_PATH_MODE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_PATH_MODE : public UTL_PROPERTY_ENUM_PM1D<RF_PATH_MODE>
	{
		public:
			UTL_REDDRAGON_PR_PATH_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_ENUM_PM1D<RF_PATH_MODE> (property_id, description, max_chans, RF_PATH_NORMAL)
			{
				AddConstraint(RF_PATH_NORMAL);
				AddConstraint(RF_PATH_LOCKED);
			}
			bool Validate (const utl_IPinML& pins, const RFPathModeM1D& mode) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_POWER
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_POWER : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_POWER(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_PRECISION
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_PRECISION : public UTL_PROPERTY_ENUM_PM1D<RF_PRECISION>
	{
		public:
			UTL_REDDRAGON_PR_PRECISION(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_ENUM_PM1D<RF_PRECISION> (property_id, description, max_chans, RF_LOW_PRECISION)
			{
				AddConstraint(RF_HIGH_PRECISION);
				AddConstraint(RF_LOW_PRECISION);
			}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_PREPARE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_PREPARE : public UTL_PROPERTY_INT
	{
		public:
			UTL_REDDRAGON_PR_PREPARE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_INT (property_id, description) {}
			void Write(const int& value);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_QUIET_MODE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_QUIET_MODE : public UTL_PROPERTY_BOOL_S
	{
		public:
			UTL_REDDRAGON_PR_QUIET_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_BOOL_S (property_id, description, false) {}
			void Write(const BoolS& QuietMode);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_READ_CALFACTORS
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_READ_CALFACTORS : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_REDDRAGON_PR_READ_CALFACTORS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
			void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
			static double* ReadIFFrequency(const int instance, const RF_PORT port, int* num_factors = NULL);
			static double ReadRFFrequency(const int instance, const RF_PORT port, double rf_frequency, int pinResource);
			FACTOR_TYPE* Get(const REDDRAGON_CAL_FACTOR factor, const int key1, const int key2, const int key3, const int key4, const int key5, const int key6, const int key7, const int key8, 
											 const double frequency, const bool interpolationAllowed = true, FACTOR_TYPE* offset = NULL, const bool error = true, int* num_factors = NULL, int pinResource = -1, int pinResource2 = -1, BoolS& CheckForInterpolate = UTL_VOID);
			double m_frequency;
			RF_NOISE_CALFACTOR_TYPE m_noiseFactorType;
			PinML m_vector2ndPort;
			FloatM1D m_if_frequencies;
			FloatM1D m_bandwidths;
			FloatM1D m_rf_frequencies;			
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_RECEIVE_PATH
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_RECEIVE_PATH : public UTL_PROPERTY_ENUM_PM1D<RF_RCV_PATH>
	{
		public:
			UTL_REDDRAGON_PR_RECEIVE_PATH(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : 
			UTL_PROPERTY_ENUM_PM1D<RF_RCV_PATH>(property_id, description, max_chans, RF_RCV_PATH_UNKNOWN)
			{
				AddConstraint(RF_RCV_PATH_1);
				AddConstraint(RF_RCV_PATH_2);
				AddConstraint(RF_RCV_PATH_3);
			}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_READ_IF_CALFACTORS
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_READ_IF_CALFACTORS : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_READ_IF_CALFACTORS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM1D(property_id, description, 0, 0.0) {}
			void Read(const utl_IPinML& pins, FloatM1D& results);
	};
	
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_READ_RF_CALFACTORS
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_READ_RF_CALFACTORS : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_READ_RF_CALFACTORS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM1D(property_id, description, 0, 0.0) {}
			void Read(const utl_IPinML& pins, FloatM1D& results);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_READ_NOISE_CALFACTORS
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_READ_NOISE_CALFACTORS : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_READ_NOISE_CALFACTORS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM1D(property_id, description, 0, 0.0) {}
			void Read(const utl_IPinML& pins, FloatM1D& results);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_READ_SETUP
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_READ_SETUP : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_REDDRAGON_PR_READ_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
			bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
			void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
			UnsignedS _decimation_ratio;
			FloatM _carrier;
			RFFrequencyTypeS _frequency_type;
			FloatM _frequency;
			UnsignedS _undersampling_factor;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_READ_VECTOR_1PORT_CALFACTORS
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_READ_VECTOR_1PORT_CALFACTORS : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_READ_VECTOR_1PORT_CALFACTORS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM1D(property_id, description, 0, 0.0) {}
			void Read(const utl_IPinML& pins, FloatM1D& results);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_READ_VECTOR_2PORT_CALFACTORS
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_READ_VECTOR_2PORT_CALFACTORS : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_READ_VECTOR_2PORT_CALFACTORS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM1D(property_id, description, 0, 0.0) {}
			void Read(const utl_IPinML& pins, FloatM1D& results);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_READ_SWEPT_1PORT_CALFACTORS
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_READ_SWEPT_1PORT_CALFACTORS : public UTL_PROPERTY_FLOAT_PM1D
	{
	public:
		UTL_REDDRAGON_PR_READ_SWEPT_1PORT_CALFACTORS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM1D(property_id, description, 0, 0.0) {}
		void Read(utl_IPinML const &pins, FloatM1D &results);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_READ_SWEPT_2PORT_CALFACTORS
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_READ_SWEPT_2PORT_CALFACTORS : public UTL_PROPERTY_FLOAT_PM1D
	{
	public:
		UTL_REDDRAGON_PR_READ_SWEPT_2PORT_CALFACTORS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM1D(property_id, description, 0, 0.0) {}
		void Read(utl_IPinML const &pins, FloatM1D &results);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_RESOLUTION_BANDWIDTH
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_RESOLUTION_BANDWIDTH : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_RESOLUTION_BANDWIDTH(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_RF_GAIN
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_RF_GAIN : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_RF_GAIN(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_RF_CALFACTOR
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_RF_CALFACTOR : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_RF_CALFACTOR(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_SAMPLE_RATE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_SAMPLE_RATE : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_SAMPLE_RATE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;

	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_SAMPLES
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_SAMPLES : public UTL_PROPERTY_UNSIGNED_PM1D
	{
		public:
			UTL_REDDRAGON_PR_SAMPLES(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, max_chans, 1) {}
			void GetConstraints(unsigned int& mini, unsigned int& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_SEQUENCE_MODE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_SEQUENCE_MODE : public UTL_PROPERTY_ENUM_PM1D<RF_SEQUENCE_MODE>
	{
		public:
			UTL_REDDRAGON_PR_SEQUENCE_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : 
			UTL_PROPERTY_ENUM_PM1D<RF_SEQUENCE_MODE> (property_id, description, max_chans, RF_SEQUENCE_INTERNAL)
			{
				AddConstraint(RF_SEQUENCE_INTERNAL);
				AddConstraint(RF_SEQUENCE_USER);
			}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_SET_USERCAL
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_SET_USERCAL : public UTL_PROPERTY_STRUCT
	{
		public:
			UTL_REDDRAGON_PR_SET_USERCAL(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT (property_id, description), userCal(NULL) {}
			void Write (const UTL_GENERIC_STRUCT& value);
			RFUserCal* getUserCal() { return (userCal ? (userCal->isOn() ? userCal : NULL) : NULL); }
		private:
			RFUserCal* userCal;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_SETUP
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_SETUP : public UTL_PROPERTY_STRING_S
	{
		public:
			UTL_REDDRAGON_PR_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRING_S (property_id, description, "") {}
			void Write(const StringS& value);
			void ResolveReservedResources(bool& src, bool& msr);
			bool CheckPortModuleConstraint();
			bool ResolveSource(const RF_SETUP_MODE setup_mode = (RF_SETUP_MODE)0xFFFF, const RF_RESOURCE_MODE resource_mode = (RF_RESOURCE_MODE)0xFFFF);
			bool ResolveMeasure();
		private:
			bool m_awg_reserved[REDDRAGON_AWG_CHANNELS];
			bool m_dig_reserved[REDDRAGON_DIG_CHANNELS];
			bool m_gen_free[REDDRAGON_SOURCE_GENERATORS + 1];
			unsigned short m_ports; //unique measure ports in current setup
			bool m_extended;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_SLICE_SAMPLES
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_SLICE_SAMPLES : public UTL_PROPERTY_UNSIGNED_PM1D
	{
		public:
			UTL_REDDRAGON_PR_SLICE_SAMPLES(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, max_chans, 1) {}
			void GetConstraints(unsigned int& mini, unsigned int& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_SOURCE_LEVEL_OFFSET
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_SOURCE_LEVEL_OFFSET : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_SOURCE_LEVEL_OFFSET(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_SOURCE_PAPR_TONE_1
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_SOURCE_PAPR_TONE_1 : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_SOURCE_PAPR_TONE_1(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_SOURCE_PAPR_TONE_2
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_SOURCE_PAPR_TONE_2 : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_SOURCE_PAPR_TONE_2(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_SOURCE_NOISE_SETUP
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_SOURCE_NOISE_SETUP : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_SOURCE_NOISE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
			void Write(const utl_IPinML& pins, const FloatM1D& frequency);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_SOURCE_PATH
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_SOURCE_PATH : public UTL_PROPERTY_ENUM_PM1D<RF_SRC_PATH>
	{
		public:
			UTL_REDDRAGON_PR_SOURCE_PATH(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : 
			UTL_PROPERTY_ENUM_PM1D<RF_SRC_PATH>(property_id, description, max_chans, RF_SRC_PATH_UNKNOWN)
			{
				AddConstraint(RF_SRC_PATH_1);
			}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_SOURCE_PERFORMANCE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_SOURCE_PERFORMANCE : public UTL_PROPERTY_ENUM_S<RF_PERFORMANCE>
	{
		public:
			UTL_REDDRAGON_PR_SOURCE_PERFORMANCE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_ENUM_S<RF_PERFORMANCE> (property_id, description, RF_PERFORMANCE_HIGH_LINEARITY) 
			{
				AddConstraint(RF_PERFORMANCE_HIGH_LINEARITY);
				AddConstraint(RF_PERFORMANCE_HIGH_SNR);
			}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_SOURCE_SETUP
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_SOURCE_SETUP : public UTL_PROPERTY_STRUCT_PINML
    {
		public:
			UTL_REDDRAGON_PR_SOURCE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
			bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
			void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
			void CheckBestDSAValuesForOneAttLevel (double AttLevel, double targetLevel, double * PortInDSA, double * PortOutDSA, int & bestPortIn, int & bestPortOut, double & gainDiff);
			
			void GetDSAComboDiagonal (double targetAttenuation, double * PortInDSA, double * PortOutDSA, int & pInDSAIndex, int & pOutDSAIndex, double & leftoverDiff);

            void SetupGeneneratorConnections (RF_BRICK brick, RF_MODULE mux, RF_GENERATOR generatorTone1, RF_GENERATOR generatorTone2, unsigned int numTones);
			//void SetupSourceCommonPath (const RF_PORT port, const RF_GENERATOR generator, const double level, const double frequency, const bool locked);
            //            void SetupSourcePortPath (const RF_PORT port, const REDDRAGON_SRC_FACTORS& factors, const double frequency, const bool locked, const unsigned short pa);
			double GetSourceGain (const RF_PORT port, const RF_GENERATOR generator, double level, const RF_SRC_PATH path, const REDDRAGON_SRC_FACTORS& factors, const double frequency, const RF_ADJACENT_PORT_MODULE adjacent, double* overlay_rd_tone_gain, unsigned int toneNumber, unsigned int overlayMode = 1, int resourceNum = -1, BoolS& CheckForInterpolation = UTL_VOID);

            void GetDsaCombo (bool isSplitMode, bool isReferencePort, bool isVector, bool useTargetLevelHighSNR, RF_PORT port, double dsa_cal_freq, double (&frequencyPerTone)[2], int tones, RF_TONE higherLevelTone, 
                            RF_GENERATOR genUsed, double genLevels[2], int overlayPinResourceNum, bool (&mux_in_dsa_needed)[2], REDDRAGON_SRC_FACTORS& factors, double (&compLeftPerTone)[2], double &totalPortDSAUsed, double &maxPortDSAAtten);
                            
            double GetPaDigiPotCode(const RF_PORT port, double freq, double compensation_left, double pa_op, unsigned short &pa_code, double &pa_compensation);
     
            double GetGenCorrection (const RF_BRICK brick, const RF_GENERATOR generator, const RF_SRC_PATH path, const double genLevel, const double frequency);          
     
            //map with key: reference RD port #, and value: overlay pin pgid, used to find waveform when using PORTEXP pins (DefineWaveform() maps new waveform to PORTEXP pin pgid)
            std::map<int, int> refPortToOverlayPgid;
            
    };

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // UTL_REDDRAGON_PR_START
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class UTL_REDDRAGON_PR_START : public UTL_PROPERTY_INT_PINML
  {
    public:
      UTL_REDDRAGON_PR_START(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_INT_PINML (property_id, description) {}
      void Write(const utl_IPinML& pins, const int& value);
  };
  
  
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_SYNC_MODE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_SYNC_MODE : public UTL_PROPERTY_ENUM_S<RF_SYNC_MODE>
	{
		public:
			UTL_REDDRAGON_PR_SYNC_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_ENUM_S<RF_SYNC_MODE> (property_id, description, RF_SYNC_MODE_SYNCHRONOUS) 
			{
				AddConstraint(RF_SYNC_MODE_SYNCHRONOUS);
				AddConstraint(RF_SYNC_MODE_ASYNCHRONOUS);
			}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_TERMINATION
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_TERMINATION : public UTL_PROPERTY_INT_PINML
	{
		public:
			UTL_REDDRAGON_PR_TERMINATION(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_INT_PINML(property_id, description) {}
			void Write (const utl_IPinML& pins, const int& value);
	};


	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_TIME_DOMAIN_READ
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_TIME_DOMAIN_READ : public UTL_PROPERTY_FLOAT_PM2D
	{
		public:
			UTL_REDDRAGON_PR_TIME_DOMAIN_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM2D(property_id, description) {}
			~UTL_REDDRAGON_PR_TIME_DOMAIN_READ(); //destructor to delete coeff cache data
			void Read (const utl_IPinML& pins, FloatM2D& value);
			void ReadRaw (const PinM& pin, UTL_DSP_WAVEFORM* waveform, const UnsignedM& offset, const unsigned long size, FloatM2D& data, const short pin_index = -1, const FloatM1D& multFact=UTL_VOID);
			bool BuildFIRFilter(const utl_IPinMLIter i_pin, int fir_samples, int filterCombo);
			FloatM2D _fir_filter;
			FloatM2D m_td_data;
			
			//store the sets of FIR filter coefficients based on [adcClockFrequency, RF carrier, filtercombo, moduleNum] key so they dont have to be calculated every Prepare
			std::map <std::tuple<double, double, int, int>, double*> coeffCache;
			std::map <std::tuple<double, double, int, int>, double> FIRscale;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_TIMEDOMAIN_DATABUFF_READ
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_TIMEDOMAIN_TO_DATABUFF : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_REDDRAGON_PR_TIMEDOMAIN_TO_DATABUFF(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
			void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_TO_DSP_GAIN_OFFSET
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_TO_DSP_GAIN_OFFSET : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_REDDRAGON_PR_TO_DSP_GAIN_OFFSET(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
			bool Validate (const utl_IPinML& pins1, const UTL_GENERIC_STRUCT& value) const;
			void Write (const utl_IPinML& pins1, const UTL_GENERIC_STRUCT& value);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_USER_MEASURE_READ
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_USER_MEASURE_READ : public UTL_PROPERTY_FLOAT_PM2D
	{
		public:
			UTL_REDDRAGON_PR_USER_MEASURE_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM2D(property_id, description) {}
			void Read (const utl_IPinML& pins, FloatM2D& value);
			FloatM2D m_td_data;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_USER_MEASURE_SETUP
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_USER_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_REDDRAGON_PR_USER_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) 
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
	// UTL_REDDRAGON_PR_VECTOR_1PORT_MEASURE_READ
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_VECTOR_1PORT_MEASURE_READ : public UTL_PROPERTY_FLOAT_PM2D
	{
		public:
			UTL_REDDRAGON_PR_VECTOR_1PORT_MEASURE_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM2D(property_id, description) {}
			void Read (const utl_IPinML& pins, FloatM2D& value); 
			FloatM2D m_td_data;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_VECTOR_1PORT_MEASURE_SETUP
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_VECTOR_1PORT_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_REDDRAGON_PR_VECTOR_1PORT_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
			bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
			void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
            void GetSourceLevel(int freqIndex, FloatM1D& sourceLevel);
        
			double m_capture_wait;
			FloatM1D m_level;
			RF_FILTER_TYPE pm_filter_type;
			double pm_filter_frequency;
			double diplexer_frequency;
			FloatM1D m_if_frequency;
			unsigned long m_ratio_averages;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_VECTOR_2PORT_MEASURE_READ
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_VECTOR_2PORT_MEASURE_READ : public UTL_PROPERTY_FLOAT_PM2D
	{
		public:
			UTL_REDDRAGON_PR_VECTOR_2PORT_MEASURE_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM2D(property_id, description) {}
			void Read (const utl_IPinML& pins, FloatM2D& value); 
			void FrequencyCorrect(FloatS1D &cplxArray, const FloatS &sampleRate, const FloatS &frequencyError);
			void CosSin(const FloatS1D &in_ary, FloatS1D &cplx_out);			
			FloatM2D m_td_data;
			FloatM2D m_td_data_2nd;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_VECTOR_2PORT_MEASURE_SETUP
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_VECTOR_2PORT_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_REDDRAGON_PR_VECTOR_2PORT_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
			bool Validate (const utl_IPinML& pins1, const UTL_GENERIC_STRUCT& value) const;
			void Write (const utl_IPinML& pins1, const UTL_GENERIC_STRUCT& value);
			double m_capture_wait;
			double m_user_wait;
			FloatM1D m_level;
			RF_FILTER_TYPE pm_filter_type;
			double pm_filter_frequency;
			double diplexer_frequency;
			FloatM1D m_if_frequency;
			double m_dut_gain;
			PinML m_pins;
			PinML m_dig_pins;
			unsigned long m_ratio_averages;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_VECTOR_WAIT
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_VECTOR_WAIT : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_VECTOR_WAIT(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_VECTOR_RATIO_AVERAGES
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_VECTOR_RATIO_AVERAGES : public UTL_PROPERTY_UNSIGNED_PM1D
	{
		public:
			UTL_REDDRAGON_PR_VECTOR_RATIO_AVERAGES(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, max_chans, 1) {}
			void GetConstraints(unsigned int& mini, unsigned int& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_SWEPT_1PORT_MEASURE_READ
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_SWEPT_1PORT_MEASURE_READ : public UTL_PROPERTY_FLOAT_PM2D
	{
	public:
		UTL_REDDRAGON_PR_SWEPT_1PORT_MEASURE_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
			UTL_PROPERTY_FLOAT_PM2D(property_id, description) {
		}

		void Read(utl_IPinML const &pins, FloatM2D &value);

		// storage for temporary time domain data
		FloatM2D m_td_data;
		PinML m_pins;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_SWEPT_1PORT_MEASURE_SETUP
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_SWEPT_1PORT_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
	{
	public:
		UTL_REDDRAGON_PR_SWEPT_1PORT_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
			UTL_PROPERTY_STRUCT_PINML(property_id, description) {
		}

		bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
		void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);

		// setup storage
		double m_capture_wait;
		FloatM1D m_level;
		FloatS m_startFreq;
		FloatS m_stopFreq;
		FloatS m_freqStep;
		FloatM1D m_if_frequency;
		std::set<double, std::less<double> > m_measureFreqSet;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_SWEPT_2PORT_MEASURE_READ
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_SWEPT_2PORT_MEASURE_READ : public UTL_PROPERTY_FLOAT_PM2D
	{
	public:
		UTL_REDDRAGON_PR_SWEPT_2PORT_MEASURE_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
			UTL_PROPERTY_FLOAT_PM2D(property_id, description) {
		}

		void Read(utl_IPinML const &pins, FloatM2D &value);

		// storage for temporary time domain data
		FloatM2D m_td_data;
		FloatM2D m_td_data_2nd;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_SWEPT_2PORT_MEASURE_SETUP
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_SWEPT_2PORT_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
	{
	public:
		UTL_REDDRAGON_PR_SWEPT_2PORT_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
			UTL_PROPERTY_STRUCT_PINML(property_id, description) {
		}

		bool Validate(utl_IPinML const &pins1, UTL_GENERIC_STRUCT const &value) const;
		void Write(utl_IPinML const &pins1, UTL_GENERIC_STRUCT const &value);

		// setup storage
		double m_capture_wait;
		double m_user_wait;
		FloatM1D m_level;
		FloatS m_startFreq;
		FloatS m_stopFreq;
		FloatS m_freqStep;
		FloatM1D m_if_frequency;
		double m_dut_gain;
		PinML m_pins;
		PinML m_dig_pins;
		std::set<double, std::less<double> > m_measureFreqSet;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_SWEPT_MEASURE_READ_DATA
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_SWEPT_MEASURE_READ_DATA : public UTL_PROPERTY_STRUCT_PINML
	{
	public:
		UTL_REDDRAGON_PR_SWEPT_MEASURE_READ_DATA(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
			UTL_PROPERTY_STRUCT_PINML(property_id, description),
			m_result_type(RF_VECTOR_CARTESIAN), m_data_mode(RF_DATA_CALIBRATED) {
			sweptTablesBuilt = false;
			numRingingLoops = 0;
			m_numCenterFreqs = 0;
		}

		// TODO dead code? bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
		void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);

		// temporary storage
		RF_VECTOR_RESULT_TYPE m_result_type;
		RF_DATA_MODE m_data_mode;
		RFSweptFreqGridModeS m_grid_mode;
		FloatS1D m_frequencies; //full list of frequencies to be measured
		PinML m_pins;
		int m_numCenterFreqs;         // number of center freqs (bands) used
		double m_centerFreqs[45];     // center freq list
		int m_centerFreqStep[45];     // the step count for the center freq in the band (which step in that center freq usage is the actual center freq)
		int m_bandStepCounts[45];     // the number of freq steps in each center freq / band
		int m_bandStepData[45][761];  // the list of freq step indicies in each band (how far from center freq)
				
		SWEPT_BAND_POSITION m_bandPosition[45][761]; //specifies the tone needed, in relation to the center freq (left, right, or dual if using both tones)
		
        std::pair<int, int> m_freqIndex[45][761]; //index of frequency being measured for that particular step (m_frequencies[m_freqIndex[currentCF][currentMeasureStep]] = freq being measured), aligns with storeIndex in Read()

        //keep track of bandIndex, stepIndex and SweepNum (in that order) to easily fetch the calfactors for that frequency
		std::map<double, std::tuple<int, int, int>> frequencyInfo;

		int numSweepsRequired;  //how many times do we need to sweep to get frequency grid to 10KHz-250KHz (only 1 needed if Freq Step is >250KHz)
        double FreqOffsets[25];  //a list of the frequency offsets that we will be sweeping to support freq steps < 250KHz
        
        int numTriggerSkips; //counts triggers that are not necessary when a CF offset is used
	
        bool sweptTablesBuilt;
        
        unsigned64 swgTuningWordTable[REDDRAGON_SWEPT_MEASURE_SWEEP_FREQUENCIES]; // 95MHz / 250KHz = 380
        unsigned64 ddcTuningWordTable[REDDRAGON_DIG_TYPES][REDDRAGON_SWEPT_MEASURE_SWEEP_FREQUENCIES];
        double     swgDigitalGain[REDDRAGON_SWEPT_MEASURE_SWEEP_FREQUENCIES];

        const std::vector<double> sweptSFirFilterCoefficients {
          0.006405807722893367,  0.00775736208209018,   0.008817435915362746,  0.009466847397045895,  0.009591228997591824,
          0.009087681194454592,  0.007871286411588692,  0.005881103047690821,  0.003085272495223913, -0.0005150924731186242,
         -0.004883513149751101, -0.009947444815034512, -0.01559938310770574,  -0.02169979098211759,  -0.02808175903874171,
         -0.03455721309970133,  -0.04092439234557966,  -0.04697624464732143,  -0.05250932767739915,  -0.05733276866930354,
         -0.06127682471728858,  -0.06420060021313993,  -0.06599851781700426,   0.8833947978379515,   -0.06599851781700426,
         -0.06420060021313993,  -0.06127682471728858,  -0.05733276866930354,  -0.05250932767739915,  -0.04697624464732143,
         -0.04092439234557966,  -0.03455721309970133,  -0.02808175903874171,  -0.02169979098211759,  -0.01559938310770574,
         -0.009947444815034512, -0.004883513149751101, -0.0005150924731186242, 0.003085272495223913,  0.005881103047690821,
          0.007871286411588692,  0.009087681194454592,  0.009591228997591824,  0.009466847397045895,  0.008817435915362746,
          0.00775736208209018,   0.0,                   0.0
        };
        
        //SPR181754 - This specific index (68.25MHz) causes ringing in the results, the driver will
        //perform RINGING_LOOPS times the measurement and average time domain data before passing down to FFT to remove this issue
        const int RINGING_INDEX = 273; // 68.25MHz / 250KHz (DDC step) = 273
        const int RINGING_LOOPS = 16;
        unsigned int numRingingLoops;
        
        //need to add 160us delay when programming AWG gain for this index (38.25MHz) to improve measurement
        const int DELAY_INDEX = 153; // 38.25MHz / 250KHz (DDC step) = 153
        const double DELAY_INDEX_TIME = 160e-6;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_WAVEFORM_LOAD
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_WAVEFORM_LOAD : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_REDDRAGON_PR_WAVEFORM_LOAD(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
      void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
	}; 

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_SOURCE_ALC_MODE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_SOURCE_ALC_MODE : public UTL_PROPERTY_ENUM_PM1D<RF_ALC_MODE>
	{
	public:
		UTL_REDDRAGON_PR_SOURCE_ALC_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxRsrcPerBucket, RF_TONE tone,
		                                 RF_ALC_MODE init, std::vector<RF_ALC_MODE> const &&constraints) :
			UTL_PROPERTY_ENUM_PM1D<RF_ALC_MODE>(property_id, description, maxRsrcPerBucket, init, UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer(), constraints),
			tone(tone) {
		}

		void Write(utl_IPinML const &pins, RFAlcModeM1D const &value);

	private:
		RF_TONE const tone;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_RECV_RX_DSA
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_RECV_RX_DSA : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_RECV_RX_DSA(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_REDDRAGON_PR_RECV_IF_DSA
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_REDDRAGON_PR_RECV_IF_DSA : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_REDDRAGON_PR_RECV_IF_DSA(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	class UTL_REDDRAGON_PR_OVERLAY_CONTROL : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_REDDRAGON_PR_OVERLAY_CONTROL(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description)
			{
			}

			void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

	class UTL_REDDRAGON_PR_MODULATION_CAL_MODE: public UTL_PROPERTY_ENUM_S<RF_MODULATION_CAL_MODE>
	{
	public:
	        UTL_REDDRAGON_PR_MODULATION_CAL_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description):
	            UTL_PROPERTY_ENUM_S<RF_MODULATION_CAL_MODE>(property_id, description, RF_MODULATION_CAL_MODE_PER_FREQUENCY )
	        {

	        }
	};
	
	
	class UTL_REDDRAGON_PR_DIGITIZER_LO_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
    {
		public:
		
		// constructor
		UTL_REDDRAGON_PR_DIGITIZER_LO_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) : 
		UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0) 
		{
		}
		
		// write
		void Write (const utl_IPinML& pins, const FloatM1D& value); 
		
    };
    
    class UTL_REDDRAGON_PR_WIDEBAND_IQ_MODE_WRITE : public UTL_PROPERTY_BOOL_S
    {
		public:
		
		// constructor
		UTL_REDDRAGON_PR_WIDEBAND_IQ_MODE_WRITE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
		UTL_PROPERTY_BOOL_S (property_id, description, true) 
		{
		}
		
		// write
		void Write (const BoolS& mode); 
		
    };
    
    class UTL_REDDRAGON_PR_WIDEBAND_IQ_MODE_READ : public UTL_PROPERTY_BOOL_S
    {
		public:
		
		// constructor
		UTL_REDDRAGON_PR_WIDEBAND_IQ_MODE_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
		UTL_PROPERTY_BOOL_S (property_id, description, true) 
		{
		}
		
		// read
		void Read (BoolS& mode); 
		
    };

	class UTL_REDDRAGON_PR_SETUP_CACHEDATA : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_REDDRAGON_PR_SETUP_CACHEDATA(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
			void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    };

	class UTL_REDDRAGON_PR_WAIT : public UTL_PROPERTY_STRUCT
	{
		public:
			UTL_REDDRAGON_PR_WAIT(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT (property_id, description) {}
			void Write (const UTL_GENERIC_STRUCT& value);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// REDDRAGON_DEBUG
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	inline bool REDDRAGON_DEBUG_ACTIVE(RF_DEBUG flag) {
        return REDDRAGONDebug & flag;
    }

	inline void REDDRAGON_DEBUG(const char* format, ...)
	{
		// check flag
		if (REDDRAGON_DEBUG_ACTIVE(RF_DEBUG_TRACE)) {
            // format message
            va_list args;
            va_start(args, format);
            char str[1000];
            vsprintf(str, format, args);
            va_end(args);

            REDDRAGON_DRIVER::getDebugLog()<<str<<std::endl;
		}
	}

	inline void REDDRAGON_DEBUG(RF_DEBUG flag, const char* format, ...)
	{
		// check flag
		if (REDDRAGON_DEBUG_ACTIVE(flag)) {
			// format message
			va_list args;
			va_start(args, format);
			char str[1000];
			vsprintf(str, format, args);
			va_end(args);

            REDDRAGON_DRIVER::getDebugLog()<<str<<std::endl;
		}
	}

	inline void REDDRAGON_LOG(const char *format, ...)
	{
		// format message
		va_list args;
		va_start(args, format);
		char str[1000];
		vsprintf(str, format, args);
		va_end(args);

		// show message
		char name[200];
		sprintf(name, "%s/testers/%s/log/reddragon.log", getenv("CUSTOMER_DIR"), getenv("LTX_TESTER"));
		FILE* log = fopen(name, "a+"); 
		fprintf(log, "[]%s\n", str); 
		fclose(log);
	}

    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // RDTimer
    // If REDDRAGON_DEBUG_TRACE is set & trace = true, prints trace output at beginning & end
    // If REDDRAGON_DEBUG_TIME is set, prints timing info
    // Times a specific scope (instantiate RDTimer wherever you want timing to start, timing will end when scope ends)
    // Sprinkle these timers anywhere in driver code for easy future debugging, they should not add overhead if the flag is not set
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //
    // Example:
    //
    // void exampleFunction() {
    //     RDTimer timer1("exampleFunction trace and timing", 0, true); // timer1 starts here
    //
    //     if (x) {
    //         RDTimer timer2("Timer 2", 1); // timer2 starts here
    //         RDTimer timer3("Timer 3", 1); // timer3 starts here
    //
    //         doSomething();
    //         timer2.endTimer(); // timer2 ends here
    //
    //         doSomethingElse();
    //
    //         if (y) {
    //             RDTimer timer4("Timer 4", 2); // timer4 starts here
    //             doAnotherThing();
    //         } // timer4 ends here
    //
    //     } // timer3 ends here
    //      
    //     return; // timer1 ends here
    // }
    //
    // Output:
    //
    // If REDDRAGON_DEBUG_TRACE is turned on:
    //     Start: exampleFunction trace and timing
    //     End:   exampleFunction trace and timing
    //
    // If REDDRAGON_DEBUG_TIME is turned on:
    //       End:   Timer 2 [Total time = 0.0008]
    //         End:   Timer 4 [Total time = 0.00003]
    //       End:   Timer 3 [Total time = 0.002]
    //     End:   exampleFunction trace and timing [Total time = 0.01]
    //
    // If REDDRAGON_DEBUG_TRACE and REDDRAGON_DEBUG_TIME are turned on:
    //     Start: exampleFunction trace and timing
    //       End:   Timer 2 [Total time = 0.0008]
    //         End:   Timer 4 [Total time = 0.00003]
    //       End:   Timer 3 [Total time = 0.002]
    //     End:   exampleFunction trace and timing [Total time = 0.01]
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    class RDTimer
    {
    public:
        RDTimer(const std::string &desc, const unsigned int level = 0, const bool trace = false) :
            _description(desc), _indentLevel(level), _endedEarly(false), _trace(trace)
        {
            if (REDDRAGONDebugActive && trace)
                REDDRAGON_DEBUG("*RD*_Start: %s", desc.c_str());

            if (REDDRAGONDebug & RF_DEBUG_TIME) {
                _time = new LTXC::Cosmos::CpuTickTime(); // start timer
            }
        }

        ~RDTimer()
        {
            if (!_endedEarly) {
                if (REDDRAGONDebug & RF_DEBUG_TIME) {
                    double execTime(LTXC::Cosmos::CpuTickTime().time(*_time));
                    std::string padding("");

                    // If this is an intermediate debug timer, not a function trace, only track time
                    if (!_trace) {
                        for (unsigned i(0); i < _indentLevel; ++i) padding += "  ";
                        REDDRAGON_DEBUG(RF_DEBUG_TIME, "%s*RD*_Total time [%s] = %f\n", padding.c_str(), _description.c_str(), execTime);
                    }
                    // Otherwise, end trace & track time
                    else
                        REDDRAGON_DEBUG(static_cast<RF_DEBUG>(RF_DEBUG_TIME | RF_DEBUG_TRACE), "*RD*_End:   %s [Total time = %f]\n", _description.c_str(), execTime);

                    delete _time;
                }
                // If not tracking time, just end trace
                else {
                    if (REDDRAGONDebugActive && _trace)
                        REDDRAGON_DEBUG("*RD*_End:   %s", _description.c_str());
                }
            }
        }

        // Option to end the timer early. If this is called the timer ends here, and it
        // is not limited to only end when the scope ends. This turns the destructor into a do-nothing.
        void endTimer()
        {
            if (REDDRAGONDebug & RF_DEBUG_TIME) {
                double execTime(LTXC::Cosmos::CpuTickTime().time(*_time));
                std::string padding("");

                for (unsigned i(0); i < _indentLevel; ++i) padding += "  ";
                REDDRAGON_DEBUG(RF_DEBUG_TIME, "%s*RD*_Total time [%s] = %f\n", padding.c_str(), _description.c_str(), execTime);

                delete _time;
                _endedEarly = true;
            }
        }

    private:
        LTXC::Cosmos::CpuTickTime *_time;
        std::string _description;
        unsigned int _indentLevel; // how much to indent (0 if general function trace)
        bool _endedEarly;          // keeps track if need to end in destructor
        bool _trace;               // if true, this is treated as a function trace (beginning & end info)
    };

// -------------------------------------------------------------------------------------
// RD_DEBUG_TRACE() and RD_TIME_SCOPE(text, level)
// Macros defined for cleaner driver usage
// -------------------------------------------------------------------------------------
//
// Example:
//
// void exampleFunction() {
//     RD_DEBUG_TRACE(); // prints function beginning & end if trace flag is turned on
//     doSomething1();
//     doSomething2();
//
//     if (x) {
//         RD_TIME_SCOPE("exampleFunction inner scope", 1);
//         doSomething3();
//         doSomething4();
//     } // scope timer ends here
//
//     return; // trace timer ends here, prints time if timing flag is turned on
// }
//
// Output:
//
// If REDDRAGON_DEBUG_TRACE is turned on:
//     Start: void exampleFunction()
//     End:   void exampleFunction()
//
// If REDDRAGON_DEBUG_TIME is turned on:
//       End:   exampleFunction inner scope [Total time = 0.002]
//     End:   void exampleFunction() [Total time = 0.01]
//
// If REDDRAGON_DEBUG_TRACE and REDDRAGON_DEBUG_TIME are turned on:
//     Start: void exampleFunction()
//       End:   exampleFunction inner scope [Total time = 0.002]
//     End:   void exampleFunction() [Total time = 0.01]
// -------------------------------------------------------------------------------------
#define RD_DEBUG_TRACE(); \
    RDTimer tracer(__PRETTY_FUNCTION__, 0, true); \

#define RD_TIME_SCOPE(text, level); \
    RDTimer tracer(text, level); \


    /// @class DsaSearch
    ///
    /// @brief Derived class from ApproximationSearch that overrides the
    /// calculateComparisonValue method in the base class.
    ///
    /// @param _pathGain A double value to be used in the overridden
    /// calculateComparisonValue function.  Provided in the constructor.
    class DsaSearch : public ApproximationSearch<double>
    {
    public:
        /// @fn DsaSearch(const double *array, double pathGain)
        ///
        /// @brief DsaSearch constructor.
        ///
        /// @param array The array of doubles to search.  Provided to the
        ///   parent ApproximationSearch constructor.
        /// @param pathGain The value of the _pathGain double to be used in the
        ///   overridden implementation of calculateComparisonValue.
        /// @param backtrackFirst A Boolean indicating whether or not the run
        ///   method should search backward or forward first after the binary
        ///   search and during the linear searches.
        DsaSearch(const double *array, double pathGain, bool backtrackFirst = false):
            ApproximationSearch(array, backtrackFirst), _pathGain(pathGain)
        {
        }

    protected:
        /// @fn virtual inline double calculateComparisonValue(int comparisonIndex)
        ///
        /// @brief Calculate the value to use in search comparisons for searches
        /// in this implementation.
        ///
        /// @param comparisonIndex The index into _searchArray to use in the
        ///   calculations.
        ///
        /// @return Returns a double value to be used in search comparisons.
        virtual inline double calculateComparisonValue(int comparisonIndex)
        {
            if (comparisonIndex >= 0)
            {
                return _pathGain - _searchArray[comparisonIndex];
            }
            return 0.0;
        }

        /// @fn virtual inline bool moveLeft(double difference)
        ///
        /// @brief Calculate whether or not the next iteration of the search
        /// should be to the "left" of the current value under consideration
        /// by the run method.  The implementation here reverses the
        /// implementation in the base class.
        ///
        /// @param difference The value of targetValue - comparisonValue.
        ///
        /// @return Returns true if the next iteration of the search should be
        /// to the left of the current value, false otherwise.
        virtual inline bool moveLeft(double difference)
        {
            double zero = 0.0;
            return (difference < zero);
        }

        /// @fn virtual inline bool moveRight(double difference)
        ///
        /// @brief Calculate whether or not the next iteration of the search
        /// should be to the "right" of the current value under consideration
        /// by the run method.  The implementation here reverses the
        /// implementation in the base class.
        ///
        /// @param difference The value of targetValue - comparisonValue.
        ///
        /// @return Returns true if the next iteration of the search should be
        /// to the right of the current value, false otherwise.
        virtual inline bool moveRight(double difference)
        {
            double zero = 0.0;
            return (difference > zero);
        }

    private:
        double _pathGain = 0.0;
    };

    /// @class PaSearch
    ///
    /// @brief Derived class from ApproximationSearch that overrides the
    /// moveLeft and moveRight methods in the base class.
    class PaSearch : public ApproximationSearch<double>
    {
    public:
        /// @fn PaSearch(const double *array, double pathGain)
        ///
        /// @brief DsaSearch constructor.
        ///
        /// @param array The array of doubles to search.  Provided to the
        ///   parent ApproximationSearch constructor.
        /// @param backtrackFirst A Boolean indicating whether or not the run
        ///   method should search backward or forward first after the binary
        ///   search and during the linear searches.
        PaSearch(const double *array, bool backtrackFirst = false):
            ApproximationSearch(array, backtrackFirst)
        {
        }

    protected:
        /// @fn virtual inline bool moveLeft(double difference)
        ///
        /// @brief Calculate whether or not the next iteration of the search
        /// should be to the "left" of the current value under consideration
        /// by the run method.  The implementation here reverses the
        /// implementation in the base class.
        ///
        /// @param difference The value of targetValue - comparisonValue.
        ///
        /// @return Returns true if the next iteration of the search should be
        /// to the left of the current value, false otherwise.
        virtual inline bool moveLeft(double difference)
        {
            double zero = 0.0;
            return (difference < zero);
        }

        /// @fn virtual inline bool moveRight(double difference)
        ///
        /// @brief Calculate whether or not the next iteration of the search
        /// should be to the "right" of the current value under consideration
        /// by the run method.  The implementation here reverses the
        /// implementation in the base class.
        ///
        /// @param difference The value of targetValue - comparisonValue.
        ///
        /// @return Returns true if the next iteration of the search should be
        /// to the right of the current value, false otherwise.
        virtual inline bool moveRight(double difference)
        {
            double zero = 0.0;
            return (difference > zero);
        }
    };

}
