#pragma once
/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//  This file defines the udc property classes.
//   There are no global parameters defined here.
#include "UTLPropertyPM1D.h"
#include "UTLPropertyPM2D.h"
#include "UTLPropertyS.h"
#include "UTLWaveformManager.h"
#include "UTLRFSupport.h"

namespace mmWave_UpDownConverter
{
	//--------------------------------------------------------------------------------------------------------------------------------------------------
	// PROPERTY CLASSES
	//--------------------------------------------------------------------------------------------------------------------------------------------------
	// Called via RF.ResolveSetup("setupName") 
	//   RFSetupManager->ResolveSetup called just prior to this property.
	class UTL_RFUpDown_PR_SETUP : public UTL_PROPERTY_STRING_S {
	public:
	    UTL_RFUpDown_PR_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRING_S (property_id, description, "") {}
		void Write(const StringS& value);
	};
	//--------------------------------------------------------------------------------------------------------------------------------------------------
	// Called via RF.Prepare() 
	//   RFSetupManager contains Setup to prepare.
	class UTL_RFUpDown_PR_PREPARE : public UTL_PROPERTY_INT {
	public:
	    UTL_RFUpDown_PR_PREPARE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_INT (property_id, description) {}
		void Write(const int& value);
	};
	//--------------------------------------------------------------------------------------------------------------------------------------------------

	// Called via RF.SetSource(pinml, ...) 
	//   RFSetupManager contains Setup pinMl pins must be part of the RF_SETUP_SOURCE
	class UTL_RFUpDown_PR_SOURCE_SETUP : public UTL_PROPERTY_STRUCT_PINML {
	public:
	    UTL_RFUpDown_PR_SOURCE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
		bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
		void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
	};
	//--------------------------------------------------------------------------------------------------------------------------------------------------
	// Called via RF.SetMeasureUser(pinml, ...) 
	//   RFSetupManager contains Setup pinMl pins must be part of the RF_SETUP_MEASURE
	class UTL_RFUpDown_PR_USER_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML {
	public:
	    UTL_RFUpDown_PR_USER_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
		bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
		void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
	};
	//--------------------------------------------------------------------------------------------------------------------------------------------------
	// Called via RF.SetDigitizer(pinml, ...) 
	//   RFSetupManager contains Setup pinMl pins must be part of the RF_SETUP_MEASURE
	class UTL_RFUpDown_PR_DIG_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML {
	public:
	    UTL_RFUpDown_PR_DIG_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
		bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
		void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
	};
	//--------------------------------------------------------------------------------------------------------------------------------------------------
	// Called via RF.StartMeasure(pinml, ...) 
	//   RFSetupManager contains Setup pinMl pins must be part of the RF_SETUP_MEASURE
	class UTL_RFUpDown_PR_MEASURE_START : public UTL_PROPERTY_INT_PINML {
	public:
	    UTL_RFUpDown_PR_MEASURE_START(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_INT_PINML(property_id, description) {}
		void Write (utl_IPinML const &pins, int const &value);
	};

	//--------------------------------------------------------------------------------------------------------------------------------------------------
	// Called via RF.ReadTimeDomain(pinml, ...) 
	//   RFSetupManager contains Setup pinMl pins must be part of the RF_SETUP_MEASURE
	class UTL_RFUpDown_PR_TIME_DOMAIN_READ_DATA : public UTL_PROPERTY_STRUCT_PINML {
	public:
	    UTL_RFUpDown_PR_TIME_DOMAIN_READ_DATA(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
		void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
	};
	class UTL_RFUpDown_PR_TIME_DOMAIN_READ : public UTL_PROPERTY_FLOAT_PM2D {
	public:
	    UTL_RFUpDown_PR_TIME_DOMAIN_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM2D(property_id, description) {}
		void Read (const utl_IPinML& pins, FloatM2D& value);
	};

	//--------------------------------------------------------------------------------------------------------------------------------------------------
#ifdef SkipOthersForNow
	//--------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_AVERAGE_MODE : public UTL_PROPERTY_ENUM_PM1D<RF_AVERAGE_MODE>
	{
		public:
			UTL_RFUpDown_PR_AVERAGE_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) :
			UTL_PROPERTY_ENUM_PM1D<RF_AVERAGE_MODE> (property_id, description, max_chans, RF_AVERAGE_UTP)
			{
				AddConstraint(RF_AVERAGE_UTP);
				AddConstraint(RF_AVERAGE_POWER);
			}
	};

	//--------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_AVERAGES
	//--------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_AVERAGES : public UTL_PROPERTY_UNSIGNED_PM1D
	{
		public:
			UTL_RFUpDown_PR_AVERAGES(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, max_chans, 1) {}
			void GetConstraints(unsigned int& mini, unsigned int& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_CARRIER
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_CARRIER : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_CARRIER(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_CONNECTION
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_CONNECTION : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
	{
		public:
			UTL_RFUpDown_PR_CONNECTION(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, max_chans, CONNECT_OFF) 
			{
				AddConstraint(CONNECT_OFF);
				AddConstraint(CONNECT_ON);
			}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_CONVERTER_RATE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_CONVERTER_RATE : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_CONVERTER_RATE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
			double MinConverterRate() const;
			double MaxConverterRate() const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_DECIMATION_RATIO
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_DECIMATION_RATIO : public UTL_PROPERTY_UNSIGNED_PM1D
	{
		public:
			UTL_RFUpDown_PR_DECIMATION_RATIO(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, max_chans, 1) {}
			void GetConstraints(unsigned int& mini, unsigned int& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_DIG_FILTER_FREQUENCY
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_DIG_FILTER_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_DIG_FILTER_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_DIG_IF_FREQUENCY
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_DIG_IF_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_DIG_IF_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_DIG_LO_FREQUENCY
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_DIG_LO_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_DIG_LO_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_DIPLEXER_FREQUENCY
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// stores the measure diplexer frequency
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_DIPLEXER_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_DIPLEXER_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_DUT_GAIN
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_DUT_GAIN : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_DUT_GAIN(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_ENVELOPE_POWER
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_ENVELOPE_POWER : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_RFUpDown_PR_ENVELOPE_POWER(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
			bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
			void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_ENVELOPE_POWER_READ
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_ENVELOPE_POWER_READ : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_ENVELOPE_POWER_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D(property_id, description, max_chans, -200.0) {}
			void Read (const utl_IPinML& pins, FloatM1D& value);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_FILTER_FREQUENCY
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_FILTER_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_FILTER_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_FILTER_TYPE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// stores the measure filter type
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_FILTER_TYPE : public UTL_PROPERTY_ENUM_PM1D<RF_FILTER_TYPE>
	{
		public:
			UTL_RFUpDown_PR_FILTER_TYPE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_ENUM_PM1D<RF_FILTER_TYPE> (property_id, description, max_chans, RF_FILTER_LOW_PASS)
			{
				AddConstraint(RF_FILTER_NONE);
				AddConstraint(RF_FILTER_LOW_PASS);
				AddConstraint(RF_FILTER_HIGH_PASS);
				AddConstraint(RF_FILTER_BAND_PASS);
			}
	};


	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_FREQUENCY_DOMAIN_READ
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_FREQUENCY_DOMAIN_READ : public UTL_PROPERTY_FLOAT_PM2D
	{
		public:
			UTL_RFUpDown_PR_FREQUENCY_DOMAIN_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM2D(property_id, description) {}
			void Read (const utl_IPinML& pins, FloatM2D& value);
			FloatM2D m_td_data;
			FloatM1D m_fd_data_m1d[4];
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_FREQUENCY_TONE_1
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_FREQUENCY_TONE_1 : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_FREQUENCY_TONE_1(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_FREQUENCY_TONE_2
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_FREQUENCY_TONE_2 : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_FREQUENCY_TONE_2(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_FREQUENCY_TYPE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_FREQUENCY_TYPE : public UTL_PROPERTY_ENUM_PM1D<RF_FREQUENCY_TYPE>
	{
		public:
			UTL_RFUpDown_PR_FREQUENCY_TYPE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : 
			UTL_PROPERTY_ENUM_PM1D<RF_FREQUENCY_TYPE> (property_id, description, max_chans, RF_IF_FREQUENCY) 
			{
				AddConstraint(RF_IF_FREQUENCY);
				AddConstraint(RF_LO_FREQUENCY);
			}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_GENERATOR_COMMAND
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_GENERATOR_COMMAND : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_RFUpDown_PR_GENERATOR_COMMAND(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
			bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
			void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
	};


	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_GENERATOR_ID_TONE_1
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_GENERATOR_ID_TONE_1 : public UTL_PROPERTY_ENUM_PM1D<RF_GENERATOR>
	{
		public:
			UTL_RFUpDown_PR_GENERATOR_ID_TONE_1(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : 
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
	// UTL_RFUpDown_PR_GENERATOR_ID_TONE_2
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_GENERATOR_ID_TONE_2 : public UTL_PROPERTY_ENUM_PM1D<RF_GENERATOR>
	{
		public:
			UTL_RFUpDown_PR_GENERATOR_ID_TONE_2(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : 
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
	// UTL_RFUpDown_PR_GENERATOR_LEVEL_TONE_1
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_GENERATOR_LEVEL_TONE_1 : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_GENERATOR_LEVEL_TONE_1(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_GENERATOR_LEVEL_TONE_2
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_GENERATOR_LEVEL_TONE_2 : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_GENERATOR_LEVEL_TONE_2(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_HARMONIC
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_HARMONIC : public UTL_PROPERTY_UNSIGNED_PM1D
	{
		public:
			UTL_RFUpDown_PR_HARMONIC(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, max_chans, 1) {}
			void GetConstraints(unsigned int& mini, unsigned int& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_IF_FREQUENCY
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_IF_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_IF_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_IF_GAIN
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_IF_GAIN : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_IF_GAIN(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_IF_DET_TO_DIG_SLOPE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_IF_DET_TO_DIG_SLOPE : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_IF_DET_TO_DIG_SLOPE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_IF_DET_TO_DIG_OFFSET
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_IF_DET_TO_DIG_OFFSET : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_IF_DET_TO_DIG_OFFSET(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};


	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_IF_OUTPUT
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_IF_OUTPUT : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
	{
		public:
			UTL_RFUpDown_PR_IF_OUTPUT(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, max_chans, CONNECT_OFF) 
			{
				AddConstraint(CONNECT_OFF);
				AddConstraint(CONNECT_ON);
			}
	};


	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_IF_OUTPUT_PATH
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	typedef	enum
	{
		IF_OUTPUT_OFF	= 0,
		DIGITIZER_CONN	= 1,
		EXTERNAL_CONN	= 2,
		MONITOR_CONN	= 4

	}  LocalIFOutput;

	class UTL_RFUpDown_PR_IF_OUTPUT_PATH : public UTL_PROPERTY_ENUM_PM1D<RF_IF_OUTPUT>
	{
		public:
			UTL_RFUpDown_PR_IF_OUTPUT_PATH(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : 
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
	// UTL_RFUpDown_PR_IF_OUTPUT_SETUP
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_IF_OUTPUT_SETUP : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_RFUpDown_PR_IF_OUTPUT_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML (property_id, description) {}
			bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
			void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
	};


	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_IF_RESPONSE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_IF_RESPONSE : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_IF_RESPONSE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_INITIALIZE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_INITIALIZE : public UTL_PROPERTY_INT
	{
		public:
			UTL_RFUpDown_PR_INITIALIZE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_INT (property_id, description) {}
			void Write(const int& value);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_INVALID_MEASURE_VALUE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_INVALID_MEASURE_VALUE : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_INVALID_MEASURE_VALUE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, UTL_FAIL_VALUE) {}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_LEVEL_TONE_1
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_LEVEL_TONE_1 : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_LEVEL_TONE_1(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_LEVEL_TONE_2
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_LEVEL_TONE_2 : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_LEVEL_TONE_2(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_MEASURE_LO_FREQUENCY
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_MEASURE_LO_FREQUENCY : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_RFUpDown_PR_MEASURE_LO_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML (property_id, description) {}
			bool Validate ( const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value ) const;
			void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_LO_FREQUENCY
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_LO_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_LO_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_LO_OFFSET
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_LO_OFFSET : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_LO_OFFSET(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};


	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_MEASURE_FREQUENCY
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_MEASURE_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_MEASURE_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			bool Validate (const utl_IPinML& pins, const FloatM1D& value) const;
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_MEASURE_FREQUENCY_STEP
	// for swept measure frequency step size
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_MEASURE_FREQUENCY_STEP : public UTL_PROPERTY_FLOAT_PM1D
	{
	public:
		UTL_RFUpDown_PR_MEASURE_FREQUENCY_STEP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D(property_id, description, max_chans, 0.0) {}
		bool Validate(utl_IPinML const &pins, FloatM1D const &value) const;
		void GetConstraints(double &mini, double &maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_SWEPT_MEASURE_FREQUENCIES
	// stores the swept measure frequency list
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_SWEPT_MEASURE_FREQUENCIES : public UTL_PROPERTY_FLOAT_S1D
	{
	public:
		UTL_RFUpDown_PR_SWEPT_MEASURE_FREQUENCIES(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_S1D(property_id, description) {}
		void Read(FloatS1D &value) {
			value = m_frequencies;
		}

		FloatS1D m_frequencies;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_MEASURE_LEVEL
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_MEASURE_LEVEL : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_MEASURE_LEVEL(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_MEASURE_LEVEL_OFFSET
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_MEASURE_LEVEL_OFFSET : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_MEASURE_LEVEL_OFFSET(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_MEASURE_MODE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_MEASURE_MODE : public UTL_PROPERTY_ENUM_PM1D<RF_MEASURE_MODE>
	{
		public:
 			UTL_RFUpDown_PR_MEASURE_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_ENUM_PM1D<RF_MEASURE_MODE> (property_id, description, max_chans, RF_SCALAR) 
			{
				AddConstraint(RF_SCALAR);
				AddConstraint(RF_INCIDENT);
				AddConstraint(RF_REFLECTED);
			}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_MEASURE_PERFORMANCE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_MEASURE_PERFORMANCE : public UTL_PROPERTY_ENUM_S<RF_PERFORMANCE>
	{
		public:
			UTL_RFUpDown_PR_MEASURE_PERFORMANCE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_ENUM_S<RF_PERFORMANCE> (property_id, description, RF_PERFORMANCE_HIGH_LINEARITY) 
			{
				AddConstraint(RF_PERFORMANCE_HIGH_LINEARITY);
				AddConstraint(RF_PERFORMANCE_HIGH_SNR);
			}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_MEASURE_READ
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_MEASURE_READ : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_MEASURE_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D(property_id, description, max_chans, -200.0) {}
			void Read (const utl_IPinML& pins, FloatM1D& value);
			FloatM2D m_td_data;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_MEASURE_SETUP
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_RFUpDown_PR_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
			bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
			void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_MEASURE_START
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_MEASURE_START : public UTL_PROPERTY_INT_PINML
	{
	public:
		UTL_RFUpDown_PR_MEASURE_START(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, UTL_RF_MEASURE_TASK_ENUM task) :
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
	// UTL_RFUpDown_PR_MODULATION
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_MODULATION : public UTL_PROPERTY_BOOL_PM1D
	{
		public:
			UTL_RFUpDown_PR_MODULATION(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_BOOL_PM1D (property_id, description, max_chans, false) {}
			void Write(const utl_IPinML& pins, const BoolM1D& modulation);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_NOISE_MEASURE_READ
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_NOISE_MEASURE_READ : public UTL_PROPERTY_FLOAT_PM2D
	{
		public:
			UTL_RFUpDown_PR_NOISE_MEASURE_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM2D(property_id, description) {}
			void Read (const utl_IPinML& pins, FloatM2D& value);
			FloatM2D m_td_data;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_NOISE_MEASURE_SETUP
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_NOISE_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_RFUpDown_PR_NOISE_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
			bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
			void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
			PinML m_pins;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_NOISE_POWER_COLD
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_NOISE_POWER_COLD : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_NOISE_POWER_COLD(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_NOISE_POWER_HOT
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_NOISE_POWER_HOT : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_NOISE_POWER_HOT(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_NOISE_SOURCE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_NOISE_SOURCE : public UTL_PROPERTY_ENUM_PM1D<RF_NOISE_SOURCE>
	{
		public:
			UTL_RFUpDown_PR_NOISE_SOURCE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_ENUM_PM1D<RF_NOISE_SOURCE> (property_id, description, max_chans, RF_NOISE_OFF)
			{
				AddConstraint(RF_NOISE_OFF);
				AddConstraint(RF_NOISE_ON);
			}
			void Write(const utl_IPinML& pins, const RFNoiseSourceM1D& noise);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_NOISE_SOURCE_CONNECTION
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_NOISE_SOURCE_CONNECTION : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
	{
		public:
			UTL_RFUpDown_PR_NOISE_SOURCE_CONNECTION(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, max_chans, CONNECT_OFF)
			{
				AddConstraint(CONNECT_OFF);
				AddConstraint(CONNECT_ON);
			}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_NOISE_SOURCE_FREQUENCY
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_NOISE_SOURCE_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_NOISE_SOURCE_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};


	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_OCCUPIED_BANDWIDTH
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_OCCUPIED_BANDWIDTH : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_OCCUPIED_BANDWIDTH(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_PATH_MODE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_PATH_MODE : public UTL_PROPERTY_ENUM_PM1D<RF_PATH_MODE>
	{
		public:
			UTL_RFUpDown_PR_PATH_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_ENUM_PM1D<RF_PATH_MODE> (property_id, description, max_chans, RF_PATH_NORMAL)
			{
				AddConstraint(RF_PATH_NORMAL);
				AddConstraint(RF_PATH_LOCKED);
			}
			bool Validate (const utl_IPinML& pins, const RFPathModeM1D& mode) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_POWER
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_POWER : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_POWER(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_PRECISION
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_PRECISION : public UTL_PROPERTY_ENUM_PM1D<RF_PRECISION>
	{
		public:
			UTL_RFUpDown_PR_PRECISION(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_ENUM_PM1D<RF_PRECISION> (property_id, description, max_chans, RF_LOW_PRECISION)
			{
				AddConstraint(RF_HIGH_PRECISION);
				AddConstraint(RF_LOW_PRECISION);
			}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_QUIET_MODE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_QUIET_MODE : public UTL_PROPERTY_BOOL_S
	{
		public:
			UTL_RFUpDown_PR_QUIET_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_BOOL_S (property_id, description, false) {}
			void Write(const BoolS& QuietMode);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_READ_CALFACTORS
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_READ_CALFACTORS : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_RFUpDown_PR_READ_CALFACTORS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
			void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
			static double* ReadIFFrequency(const int instance, const RF_PORT port, const double frequency, const int /* dig (not used) */, int* num_factors = NULL);
			FACTOR_TYPE* Get(const RFUpDown_CAL_FACTOR factor, const int key1, const int key2, const int key3, const int key4, const int key5, const int key6, const int key7, const int key8, 
											 const double frequency, const bool interpolate = true, FACTOR_TYPE* offset = NULL, const bool error = true, int* num_factors = NULL);
			double m_frequency;
			RF_NOISE_CALFACTOR_TYPE m_noiseFactorType;
			PinML m_vector2ndPort;
			FloatM1D m_if_frequencies;
			FloatM1D m_bandwidths;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_RECEIVE_PATH
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_RECEIVE_PATH : public UTL_PROPERTY_ENUM_PM1D<RF_RCV_PATH>
	{
		public:
			UTL_RFUpDown_PR_RECEIVE_PATH(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : 
			UTL_PROPERTY_ENUM_PM1D<RF_RCV_PATH>(property_id, description, max_chans, RF_RCV_PATH_UNKNOWN)
			{
				AddConstraint(RF_RCV_PATH_1);
				AddConstraint(RF_RCV_PATH_2);
				AddConstraint(RF_RCV_PATH_3);
			}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_READ_IF_CALFACTORS
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_READ_IF_CALFACTORS : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_READ_IF_CALFACTORS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM1D(property_id, description, 0, 0.0) {}
			void Read(const utl_IPinML& pins, FloatM1D& results);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_READ_NOISE_CALFACTORS
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_READ_NOISE_CALFACTORS : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_READ_NOISE_CALFACTORS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM1D(property_id, description, 0, 0.0) {}
			void Read(const utl_IPinML& pins, FloatM1D& results);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_READ_SETUP
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_READ_SETUP : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_RFUpDown_PR_READ_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
			//bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
			void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
			UnsignedS _decimation_ratio;
			FloatM _carrier;
			RFFrequencyTypeS _frequency_type;
			FloatM _frequency;
			UnsignedS _undersampling_factor;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_READ_VECTOR_1PORT_CALFACTORS
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_READ_VECTOR_1PORT_CALFACTORS : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_READ_VECTOR_1PORT_CALFACTORS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM1D(property_id, description, 0, 0.0) {}
			void Read(const utl_IPinML& pins, FloatM1D& results);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_READ_VECTOR_2PORT_CALFACTORS
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_READ_VECTOR_2PORT_CALFACTORS : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_READ_VECTOR_2PORT_CALFACTORS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM1D(property_id, description, 0, 0.0) {}
			void Read(const utl_IPinML& pins, FloatM1D& results);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_READ_SWEPT_1PORT_CALFACTORS
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_READ_SWEPT_1PORT_CALFACTORS : public UTL_PROPERTY_FLOAT_PM1D
	{
	public:
		UTL_RFUpDown_PR_READ_SWEPT_1PORT_CALFACTORS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM1D(property_id, description, 0, 0.0) {}
		void Read(utl_IPinML const &pins, FloatM1D &results);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_READ_SWEPT_2PORT_CALFACTORS
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_READ_SWEPT_2PORT_CALFACTORS : public UTL_PROPERTY_FLOAT_PM1D
	{
	public:
		UTL_RFUpDown_PR_READ_SWEPT_2PORT_CALFACTORS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM1D(property_id, description, 0, 0.0) {}
		void Read(utl_IPinML const &pins, FloatM1D &results);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_RESOLUTION_BANDWIDTH
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_RESOLUTION_BANDWIDTH : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_RESOLUTION_BANDWIDTH(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_RF_GAIN
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_RF_GAIN : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_RF_GAIN(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_RF_CALFACTOR
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_RF_CALFACTOR : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_RF_CALFACTOR(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_SAMPLE_RATE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_SAMPLE_RATE : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_SAMPLE_RATE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_SEQUENCE_MODE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_SEQUENCE_MODE : public UTL_PROPERTY_ENUM_PM1D<RF_SEQUENCE_MODE>
	{
		public:
			UTL_RFUpDown_PR_SEQUENCE_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : 
			UTL_PROPERTY_ENUM_PM1D<RF_SEQUENCE_MODE> (property_id, description, max_chans, RF_SEQUENCE_INTERNAL)
			{
				AddConstraint(RF_SEQUENCE_INTERNAL);
				AddConstraint(RF_SEQUENCE_USER);
			}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_SET_USERCAL
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_SET_USERCAL : public UTL_PROPERTY_STRUCT
	{
		public:
			UTL_RFUpDown_PR_SET_USERCAL(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT (property_id, description), userCal(NULL) {}
			void Write (const UTL_GENERIC_STRUCT& value);
			RFUserCal* getUserCal() { return (userCal ? (userCal->isOn() ? userCal : NULL) : NULL); }
		private:
			RFUserCal* userCal;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_SLICE_SAMPLES
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_SLICE_SAMPLES : public UTL_PROPERTY_UNSIGNED_PM1D
	{
		public:
			UTL_RFUpDown_PR_SLICE_SAMPLES(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, max_chans, 1) {}
			void GetConstraints(unsigned int& mini, unsigned int& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_SOURCE_LEVEL_OFFSET
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_SOURCE_LEVEL_OFFSET : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_SOURCE_LEVEL_OFFSET(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_SOURCE_NOISE_SETUP
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_SOURCE_NOISE_SETUP : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_SOURCE_NOISE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
			void Write(const utl_IPinML& pins, const FloatM1D& frequency);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_SOURCE_PATH
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_SOURCE_PATH : public UTL_PROPERTY_ENUM_PM1D<RF_SRC_PATH>
	{
		public:
			UTL_RFUpDown_PR_SOURCE_PATH(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : 
			UTL_PROPERTY_ENUM_PM1D<RF_SRC_PATH>(property_id, description, max_chans, RF_SRC_PATH_UNKNOWN)
			{
				AddConstraint(RF_SRC_PATH_1);
			}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_SOURCE_PERFORMANCE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_SOURCE_PERFORMANCE : public UTL_PROPERTY_ENUM_S<RF_PERFORMANCE>
	{
		public:
			UTL_RFUpDown_PR_SOURCE_PERFORMANCE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_ENUM_S<RF_PERFORMANCE> (property_id, description, RF_PERFORMANCE_HIGH_LINEARITY) 
			{
				AddConstraint(RF_PERFORMANCE_HIGH_LINEARITY);
				AddConstraint(RF_PERFORMANCE_HIGH_SNR);
			}
	};

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // UTL_RFUpDown_PR_START
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class UTL_RFUpDown_PR_START : public UTL_PROPERTY_INT_PINML
  {
    public:
      UTL_RFUpDown_PR_START(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_INT_PINML (property_id, description) {}
      void Write(const utl_IPinML& pins, const int& value) {}
  };
  
  
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_SYNC_MODE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_SYNC_MODE : public UTL_PROPERTY_ENUM_S<RF_SYNC_MODE>
	{
		public:
			UTL_RFUpDown_PR_SYNC_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_ENUM_S<RF_SYNC_MODE> (property_id, description, RF_SYNC_MODE_SYNCHRONOUS) 
			{
				AddConstraint(RF_SYNC_MODE_SYNCHRONOUS);
				AddConstraint(RF_SYNC_MODE_ASYNCHRONOUS);
			}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_TERMINATION
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_TERMINATION : public UTL_PROPERTY_INT_PINML
	{
		public:
			UTL_RFUpDown_PR_TERMINATION(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_INT_PINML(property_id, description) {}
			void Write (const utl_IPinML& pins, const int& value);
	};


	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_TO_DSP_GAIN_OFFSET
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_TO_DSP_GAIN_OFFSET : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_RFUpDown_PR_TO_DSP_GAIN_OFFSET(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
			bool Validate (const utl_IPinML& pins1, const UTL_GENERIC_STRUCT& value) const;
			void Write (const utl_IPinML& pins1, const UTL_GENERIC_STRUCT& value);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_USER_MEASURE_READ
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_USER_MEASURE_READ : public UTL_PROPERTY_FLOAT_PM2D
	{
		public:
			UTL_RFUpDown_PR_USER_MEASURE_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM2D(property_id, description) {}
			void Read (const utl_IPinML& pins, FloatM2D& value);
			FloatM2D m_td_data;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_VECTOR_1PORT_MEASURE_READ
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_VECTOR_1PORT_MEASURE_READ : public UTL_PROPERTY_FLOAT_PM2D
	{
		public:
			UTL_RFUpDown_PR_VECTOR_1PORT_MEASURE_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM2D(property_id, description) {}
			void Read (const utl_IPinML& pins, FloatM2D& value); 
			FloatM2D m_td_data;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_VECTOR_1PORT_MEASURE_SETUP
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_VECTOR_1PORT_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_RFUpDown_PR_VECTOR_1PORT_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
			bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
			void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 
			double m_capture_wait;
			FloatM1D m_level;
			FloatM1D m_if_frequency;
			unsigned long m_ratio_averages;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_VECTOR_2PORT_MEASURE_READ
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_VECTOR_2PORT_MEASURE_READ : public UTL_PROPERTY_FLOAT_PM2D
	{
		public:
			UTL_RFUpDown_PR_VECTOR_2PORT_MEASURE_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM2D(property_id, description) {}
			void Read (const utl_IPinML& pins, FloatM2D& value); 
			FloatM2D m_td_data;
			FloatM2D m_td_data_2nd;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_VECTOR_2PORT_MEASURE_SETUP
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_VECTOR_2PORT_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_RFUpDown_PR_VECTOR_2PORT_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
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
	// UTL_RFUpDown_PR_VECTOR_WAIT
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_VECTOR_WAIT : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_VECTOR_WAIT(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_VECTOR_RATIO_AVERAGES
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_VECTOR_RATIO_AVERAGES : public UTL_PROPERTY_UNSIGNED_PM1D
	{
		public:
			UTL_RFUpDown_PR_VECTOR_RATIO_AVERAGES(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, max_chans, 1) {}
			void GetConstraints(unsigned int& mini, unsigned int& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_SWEPT_1PORT_MEASURE_READ
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_SWEPT_1PORT_MEASURE_READ : public UTL_PROPERTY_FLOAT_PM2D
	{
	public:
		UTL_RFUpDown_PR_SWEPT_1PORT_MEASURE_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
			UTL_PROPERTY_FLOAT_PM2D(property_id, description) {
		}

		void Read(utl_IPinML const &pins, FloatM2D &value);

		// storage for temporary time domain data
		FloatM2D m_td_data;
		PinML m_pins;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_SWEPT_1PORT_MEASURE_SETUP
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_SWEPT_1PORT_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
	{
	public:
		UTL_RFUpDown_PR_SWEPT_1PORT_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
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
	// UTL_RFUpDown_PR_SWEPT_2PORT_MEASURE_READ
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_SWEPT_2PORT_MEASURE_READ : public UTL_PROPERTY_FLOAT_PM2D
	{
	public:
		UTL_RFUpDown_PR_SWEPT_2PORT_MEASURE_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
			UTL_PROPERTY_FLOAT_PM2D(property_id, description) {
		}

		void Read(utl_IPinML const &pins, FloatM2D &value);

		// storage for temporary time domain data
		FloatM2D m_td_data;
		FloatM2D m_td_data_2nd;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_SWEPT_2PORT_MEASURE_SETUP
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_SWEPT_2PORT_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
	{
	public:
		UTL_RFUpDown_PR_SWEPT_2PORT_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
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
	// UTL_RFUpDown_PR_SWEPT_MEASURE_READ_DATA
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_SWEPT_MEASURE_READ_DATA : public UTL_PROPERTY_STRUCT_PINML
	{
	public:
		UTL_RFUpDown_PR_SWEPT_MEASURE_READ_DATA(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
			UTL_PROPERTY_STRUCT_PINML(property_id, description),
			m_result_type(RF_VECTOR_CARTESIAN), m_data_mode(RF_DATA_CALIBRATED) {
		}

		// TODO dead code? bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
		void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);

		// temporary storage
		RF_VECTOR_RESULT_TYPE m_result_type;
		RF_DATA_MODE m_data_mode;
		FloatS1D m_frequencies;
		PinML m_pins;
		int m_numCenterFreqs;         // number of center freqs (bands) used
		double m_centerFreqs[30];     // center freq list
		int m_centerFreqStep[30];     // the step count for the center freq in the band
		int m_bandStepCounts[30];     // the number of freq steps in each band
		int m_bandStepData[30][999];  // the list of freq step indicies in each band
		bool m_dualSideBand[30][999]; // bool to indicate that this freq step has a corresponding higher sideband freq step in the freq list
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_WAVEFORM_LOAD
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_WAVEFORM_LOAD : public UTL_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_RFUpDown_PR_WAVEFORM_LOAD(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
      void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
	}; 

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_SOURCE_ALC_MODE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_SOURCE_ALC_MODE : public UTL_PROPERTY_ENUM_PM1D<RF_ALC_MODE>
	{
	public:
		UTL_RFUpDown_PR_SOURCE_ALC_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxRsrcPerBucket, RF_TONE tone,
		                                 RF_ALC_MODE init, std::vector<RF_ALC_MODE> const &&constraints) :
			UTL_PROPERTY_ENUM_PM1D<RF_ALC_MODE>(property_id, description, maxRsrcPerBucket, init, UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer(), constraints),
			tone(tone) {
		}

		void Write(utl_IPinML const &pins, RFAlcModeM1D const &value);

	private:
		RF_TONE const tone;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_RECV_RX_DSA
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_RECV_RX_DSA : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_RECV_RX_DSA(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFUpDown_PR_RECV_IF_DSA
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFUpDown_PR_RECV_IF_DSA : public UTL_PROPERTY_FLOAT_PM1D
	{
		public:
			UTL_RFUpDown_PR_RECV_IF_DSA(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// RFUpDown_DEBUG
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	inline void RFUpDown_DEBUG(const char* format, ...)
	{
		// format message
		va_list args;
		va_start(args, format);
		char str[1000];
		vsprintf(str, format, args);
		va_end(args);

		// check flag
		if (RFUpDownDebug & RF_DEBUG_TRACE)
		{
			// show message
			if (RFUpDownDebug & RF_DEBUG_FILE)
			{
				string name = getenv("HOME");
				name += "/rf.log";
				FILE* log = fopen(name.c_str(), "a+");
				fprintf(log, "%s\n", str);
				fclose(log);
			}
			else
				printf("%s\n", str);
		}
	}

	inline void RFUpDown_DEBUG(RF_DEBUG flag, const char* format, ...)
	{
		// check flag
		if (RFUpDownDebug & flag)
		{
			// format message
			va_list args;
			va_start(args, format);
			char str[1000];
			vsprintf(str, format, args);
			va_end(args);

			// show message
			if (RFUpDownDebug & RF_DEBUG_FILE)
			{
				string name = getenv("HOME");
				name += "/rf.log";
				FILE* log = fopen(name.c_str(), "a+");
				fprintf(log, "%s", str);
				fclose(log);
			}
			else
				printf("%s", str);
		}
	}

	inline void RFUpDown_LOG(const char *format, ...)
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
#endif // Skip others for now.
}
