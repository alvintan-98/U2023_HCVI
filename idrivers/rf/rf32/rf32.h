//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf32.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2009-10-29 jfulco 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef RF32_H
#define RF32_H


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include <UnisonDriverDiag.h>

// rf32
#include "rf32_config.h"
#include "rf32_data.h"
#include "rf32_generator.h"
#include "rf32_module.h"


namespace UTL
{

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFINITIONS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// driver
#define RF32_NAME "rf32"
#define RF32_GENERIC_NAME "rf"
#define RF32_NO_FLOAT 8.589934592e9
                                  
// component gain
#define RF32_13FT_CABLE(freq)           (freq / 6e9 * -3.0)
#define RF32_4FT_CABLE(freq)            (freq / 6e9 * -2.0)
#define RF32_2FT_CABLE(freq)            (freq / 6e9 * -1.2)
#define RF32_6IN_CABLE(freq)            (freq / 6e9 * -0.8)

// bit operation macros                 
#undef BIT
#define BIT(bit)                        (1 << bit)
#undef SET
#define SET(bit)                        (BIT(bit + 1) | BIT(bit))
#undef CLEAR
#define CLEAR(bit)                      (BIT(bit + 1))

// dsa bits
#define RF32_BIT_DSA(dsa)               (BIT(dsa + 7))

// ADC setup
#define RF32_BIT_ADC_SETUP              0x3C49

// measure type
enum RF32_MEASURE_TYPE
{
  RF32_MEASURE_TYPE_SCALAR,
  RF32_MEASURE_TYPE_VECTOR_1PORT,
  RF32_MEASURE_TYPE_VECTOR_2PORT,
  RF32_MEASURE_TYPE_NOISE_TERMINATION,
  RF32_MEASURE_TYPE_NOISE_Y_FACTOR,
  RF32_MEASURE_TYPE_HARMONICS
};

extern RF_DEBUG RF32Debug;
extern bool RF32DebugActive;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PROPERTY CLASSES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_AVERAGE_MODE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the average mode
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_AVERAGE_MODE : public UTL_PROPERTY_ENUM_PM1D<RF_AVERAGE_MODE>
{
  public:

    // constructor
    UTL_RF32_PR_AVERAGE_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_ENUM_PM1D<RF_AVERAGE_MODE> (property_id, description, maxChannels, RF_AVERAGE_UTP)
    {
      AddConstraint(RF_AVERAGE_UTP);
      AddConstraint(RF_AVERAGE_POWER);
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_AVERAGES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the number of capture averages
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_AVERAGES : public UTL_PROPERTY_UNSIGNED_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_AVERAGES(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, maxChannels, 1)
    {
    }

    // constraints
    void GetConstraints(unsigned int& mini, unsigned int& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_BIN
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the bin number
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_BIN : public UTL_PROPERTY_UNSIGNED_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_BIN(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, maxChannels, 1)
    {
    }

    // constraints
    //void GetConstraints(unsigned int& mini, unsigned int& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_CARRIER
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the carrier frequency in
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_CARRIER : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_CARRIER(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
    {
    }

    // constraints
    void GetConstraints(double& mini, double& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_CONNECTION
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the source connection state
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_CONNECTION : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
  public:

    // constructor
    UTL_RF32_PR_CONNECTION(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxChannels, CONNECT_OFF)
    {
      AddConstraint(CONNECT_OFF);
      AddConstraint(CONNECT_ON);
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_CONVERTER_RATE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the digitizer converter rate in
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_CONVERTER_RATE : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_CONVERTER_RATE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
    {
    }

    // constraints
    void GetConstraints(double& mini, double& maxi) const;

		// returns maximum converter rate
		double MinConverterRate() const;
		double MaxConverterRate() const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_DECIMATION_RATIO
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the digitizer decimation ratio
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_DECIMATION_RATIO : public UTL_PROPERTY_UNSIGNED_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_DECIMATION_RATIO(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, maxChannels, 1)
    {
    }

    // constraints
    void GetConstraints(unsigned int& mini, unsigned int& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_DIG_FILTER_FREQUENCY
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the digitizer filter frequency in
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_DIG_FILTER_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_DIG_FILTER_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
    {
    }

    // constraints
    void GetConstraints(double& mini, double& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_DIG_IF_FREQUENCY
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the digitizer IF frequency in
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_DIG_IF_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_DIG_IF_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
    {
    }

    // constraints
    void GetConstraints(double& mini, double& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_DIG_LO_FREQUENCY
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the digitizer LO frequency in Hz
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_DIG_LO_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_DIG_LO_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
    {
    }

    // constraints
    void GetConstraints(double& mini, double& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_DIG_MEASURE_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_DIG_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_RF32_PR_DIG_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
    }

    // validate
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;

    // write
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

		// setup storage
		unsigned int m_averages;
    UTL_RF_DIG_MEASURE_COPY_STRUCT m_st;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_DIPLEXER_FREQUENCY
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the measure diplexer frequency
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_DIPLEXER_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_DIPLEXER_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
    {
    }

    // constraints
    void GetConstraints(double& mini, double& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_DOWN_CONVERSION
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores digitizer down conversion status
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_DOWN_CONVERSION : public UTL_PROPERTY_BOOL_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_DOWN_CONVERSION(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) : UTL_PROPERTY_BOOL_PM1D (property_id, description, maxChannels, false)
    {
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_DUT_GAIN
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the digitizer converter rate in
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_DUT_GAIN : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_DUT_GAIN(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
    {
    }

    // constraints
    void GetConstraints(double& mini, double& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_ENVELOPE_POWER
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_ENVELOPE_POWER : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_RF32_PR_ENVELOPE_POWER(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
    }

    // validate
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;

    // write
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_ENVELOPE_POWER_READ
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_ENVELOPE_POWER_READ : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_ENVELOPE_POWER_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) : UTL_PROPERTY_FLOAT_PM1D(property_id, description, maxChannels, -200.0)
    {
    }

    // read
    void Read (const utl_IPinML& pins, FloatM1D& value);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_FILTER_FREQUENCY
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the digitizer filter frequency in
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_FILTER_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_FILTER_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
    {
    }

    // constraints
    void GetConstraints(double& mini, double& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_FILTER_TYPE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the measure filter type
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_FILTER_TYPE : public UTL_PROPERTY_ENUM_PM1D<RF_FILTER_TYPE>
{
  public:

    // constructor
    UTL_RF32_PR_FILTER_TYPE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_ENUM_PM1D<RF_FILTER_TYPE> (property_id, description, maxChannels, RF_FILTER_BAND_PASS)
    {
      AddConstraint(RF_FILTER_BAND_PASS);
      AddConstraint(RF_FILTER_LOW_PASS);
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_FREQUENCY_DOMAIN_READ
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_FREQUENCY_DOMAIN_READ : public UTL_PROPERTY_FLOAT_PM2D
{
  public:

    // constructor
    UTL_RF32_PR_FREQUENCY_DOMAIN_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM2D(property_id, description) 
    {
    }

    // read
    void Read (const utl_IPinML& pins, FloatM2D& value);

		// storage for temporary time domain data
		FloatM2D m_td_data;

		// storage for power averaged fft
		FloatM1D m_fd_data_m1d[4];
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_FREQUENCY_DOMAIN_READ_DATA
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_FREQUENCY_DOMAIN_READ_DATA : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_RF32_PR_FREQUENCY_DOMAIN_READ_DATA(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :  UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
			m_fft_type = RF_LOG_DBM;
			m_data_mode = RF_DATA_RAW;
    }

    // validate
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;

    // write
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

		// storage for data types
		RF_FREQUENCY_DOMAIN_MODE m_fft_type;
		RF_DATA_MODE m_data_mode;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_FREQUENCY_TONE_1
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the generator frequency in
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_FREQUENCY_TONE_1 : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_FREQUENCY_TONE_1(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
    {
    }

    // constraints
    void GetConstraints(double& mini, double& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_FREQUENCY_TONE_2
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the generator frequency in for the 2nd tone
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_FREQUENCY_TONE_2 : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_FREQUENCY_TONE_2(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
    {
    }

    // constraints
    void GetConstraints(double& mini, double& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_FREQUENCY_TYPE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the measure filter type
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_FREQUENCY_TYPE : public UTL_PROPERTY_ENUM_PM1D<RF_FREQUENCY_TYPE>
{
  public:

    // constructor
    UTL_RF32_PR_FREQUENCY_TYPE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_ENUM_PM1D<RF_FREQUENCY_TYPE> (property_id, description, maxChannels, RF_IF_FREQUENCY)
    {
      AddConstraint(RF_IF_FREQUENCY);
      AddConstraint(RF_LO_FREQUENCY);
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_GENERATOR_COMMAND
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_GENERATOR_COMMAND : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_RF32_PR_GENERATOR_COMMAND(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
    }

    // validate
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;

    // write
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_GENERATOR_ID_TONE_1
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the generator id
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_GENERATOR_ID_TONE_1 : public UTL_PROPERTY_ENUM_PM1D<RF_GENERATOR>
{
  public:

    // constructor
    UTL_RF32_PR_GENERATOR_ID_TONE_1(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_ENUM_PM1D<RF_GENERATOR> (property_id, description, maxChannels, RF_GENERATOR_NONE)
    {
      AddConstraint(RF_GENERATOR_NONE);
      AddConstraint(RF_GENERATOR_1);
      AddConstraint(RF_GENERATOR_2);
      AddConstraint(RF_GENERATOR_3);
      AddConstraint(RF_GENERATOR_4);
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_GENERATOR_ID_TONE_2
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the generator id
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_GENERATOR_ID_TONE_2 : public UTL_PROPERTY_ENUM_PM1D<RF_GENERATOR>
{
  public:

    // constructor
    UTL_RF32_PR_GENERATOR_ID_TONE_2(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_ENUM_PM1D<RF_GENERATOR> (property_id, description, maxChannels, RF_GENERATOR_NONE)
    {
      AddConstraint(RF_GENERATOR_NONE);
      AddConstraint(RF_GENERATOR_1);
      AddConstraint(RF_GENERATOR_2);
      AddConstraint(RF_GENERATOR_3);
      AddConstraint(RF_GENERATOR_4);
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_GENERATOR_LEVEL_TONE_1
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the port level in
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_GENERATOR_LEVEL_TONE_1 : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_GENERATOR_LEVEL_TONE_1(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
    {
    }

    // constraints
    void GetConstraints(double& mini, double& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_GENERATOR_LEVEL_TONE_2
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// saves the port level in for the 2nd tone
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_GENERATOR_LEVEL_TONE_2 : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_GENERATOR_LEVEL_TONE_2(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
    {
    }

    // constraints
    void GetConstraints(double& mini, double& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_HARMONIC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the measure harmonic
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_HARMONIC : public UTL_PROPERTY_UNSIGNED_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_HARMONIC(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, maxChannels, 1)
    {
    }

    // constraints
    void GetConstraints(unsigned int& mini, unsigned int& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_IF_FREQUENCY
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the IF frequency in
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_IF_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_IF_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
    {
    }

    // constraints
    void GetConstraints(double& mini, double& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_IF_GAIN
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the IF gain in
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_IF_GAIN : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_IF_GAIN(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
    {
    }

    // constraints
    void GetConstraints(double& mini, double& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_IF_DET_TO_DIG_SLOPE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the IF Detector to Digitizer Slope
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_IF_DET_TO_DIG_SLOPE : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_IF_DET_TO_DIG_SLOPE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
    {
    }

    // constraints
    void GetConstraints(double& mini, double& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_IF_DET_TO_DIG_OFFSET
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the IF Detector to Digitizer Offset
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_IF_DET_TO_DIG_OFFSET : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_IF_DET_TO_DIG_OFFSET(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
    {
    }

    // constraints
    void GetConstraints(double& mini, double& maxi) const;
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_IF_OUTPUT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// makes connect to IF Output relay 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_IF_OUTPUT : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
  public:

    // constructor
    UTL_RF32_PR_IF_OUTPUT(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) : 
    UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxChannels, CONNECT_OFF) 
    {
      AddConstraint(CONNECT_OFF);
      AddConstraint(CONNECT_ON);
    }
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_IF_OUTPUT_PATH
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// makes connect to IF Output relay 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

typedef	enum
{
	IF_OUTPUT_OFF	= 0,
	DIGITIZER_CONN	= 1,
	EXTERNAL_CONN	= 2,
	MONITOR_CONN	= 4

}  LocalIFOutput;

class UTL_RF32_PR_IF_OUTPUT_PATH : public UTL_PROPERTY_ENUM_PM1D<RF_IF_OUTPUT>
{
  public:

    // constructor
    UTL_RF32_PR_IF_OUTPUT_PATH(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) : 
		UTL_PROPERTY_ENUM_PM1D<RF_IF_OUTPUT> (property_id, description, maxChannels, RF_IF_TO_ANALOG_MONITOR) 
    {
      AddConstraint(RF_IF_TO_ANALOG_MONITOR);

	  outputSettings[ 0 ] = IF_OUTPUT_OFF;
	  outputSettings[ 1 ] = IF_OUTPUT_OFF;
    }

	unsigned int outputSettings[ 2 ];

	bool	DigitizerSet( int port ) { return (outputSettings[ (port - 1) % 2 ] & DIGITIZER_CONN) ? true : false; }
	bool	ExternalSet	( int port ) { return (outputSettings[ (port - 1) % 2 ] & EXTERNAL_CONN)  ? true : false; }
	bool	MonitorSet	( int port ) { return (outputSettings[ (port - 1) % 2 ] & MONITOR_CONN)   ? true : false; }
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_IF_OUTPUT_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// makes connect to IF Output relay 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_IF_OUTPUT_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_RF32_PR_IF_OUTPUT_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_STRUCT_PINML (property_id, description)
    {
    }

    // validate
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
      
    // write
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_IF_RESPONSE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the IF response calfactor
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_IF_RESPONSE : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_IF_RESPONSE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, RF32_PORTS, 0.0) 
    {
    }

    // constraints
    void GetConstraints(double& mini, double& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_INITIALIZE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_INITIALIZE : public UTL_PROPERTY_INT
{
  public:

    // constructor
    UTL_RF32_PR_INITIALIZE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_INT (property_id, description) 
    {
    }

    // write
    void Write(const int& value);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_INVALID_MEASURE_VALUE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the invalid mneasure value in V
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_INVALID_MEASURE_VALUE : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_INVALID_MEASURE_VALUE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, UTL_FAIL_VALUE)
    {
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_LEVEL_TONE_1
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the port level in
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_LEVEL_TONE_1 : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_LEVEL_TONE_1(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
    {
    }

    // constraints
    void GetConstraints(double& mini, double& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_LEVEL_TONE_2
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// saves the port level in for the 2nd tone
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_LEVEL_TONE_2 : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_LEVEL_TONE_2(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
    {
    }

    // constraints
    void GetConstraints(double& mini, double& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_MEASURE_LO_FREQUENCY
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the LO generator frequency in
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_MEASURE_LO_FREQUENCY : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_RF32_PR_MEASURE_LO_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) 
		: UTL_PROPERTY_STRUCT_PINML (property_id, description)
    {
    }

    // validate
    bool Validate ( const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value ) const;
    bool Validate ( int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value ) const;

	// write
	void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_LO_FREQUENCY
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the LO generator frequency in
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_LO_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_LO_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
    {
    }

    // constraints
    void GetConstraints(double& mini, double& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_LO_OFFSET
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the LO offset frequency in
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_LO_OFFSET : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_LO_OFFSET(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
    {
    }

    // constraints
    void GetConstraints(double& mini, double& maxi) const;
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_LOOPS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the digitizer number of loops
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_LOOPS : public UTL_PROPERTY_UNSIGNED_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_LOOPS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, maxChannels, 1)
    {
    }

    // constraints
    void GetConstraints(unsigned int& mini, unsigned int& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_LOW_SAMPLING
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores digitizer low sampling status
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_LOW_SAMPLING : public UTL_PROPERTY_BOOL_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_LOW_SAMPLING(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) : UTL_PROPERTY_BOOL_PM1D (property_id, description, maxChannels, false)
    {
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_MEASURE_FREQUENCY
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the measure port level offset in
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_MEASURE_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_MEASURE_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
    {
    }
    
    // validate
    bool Validate (const utl_IPinML& pins, const FloatM1D& value) const;
    bool Validate (int& hw_type, const FloatM value) const;

    // constraints
    void GetConstraints(double& mini, double& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_MEASURE_FREQUENCY_STEP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// for swept measure frequency step size
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_MEASURE_FREQUENCY_STEP : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_MEASURE_FREQUENCY_STEP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
    {
    }
    
    // validate
    bool Validate (const utl_IPinML& pins, const FloatM1D& value) const;
    bool Validate (int& hw_type, const FloatM value) const;

    // constraints
    void GetConstraints(double& mini, double& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SWEPT_MEASURE_FREQUENCIES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the swept measure frequency list
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_SWEPT_MEASURE_FREQUENCIES : public UTL_PROPERTY_FLOAT_S1D
{
  public:

    // constructor
    UTL_RF32_PR_SWEPT_MEASURE_FREQUENCIES(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_FLOAT_S1D (property_id, description)
    {
    }

    //Read
    void Read(FloatS1D& value)
    {
      value = m_frequencies;
    }

  FloatS1D m_frequencies;

};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SWEPT_NUM_REQUESTED_FREQS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the number of requested frequencies from the user
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_SWEPT_NUM_REQUESTED_FREQS : public UTL_PROPERTY_UNSIGNED_S
{
    public:
        UTL_RF32_PR_SWEPT_NUM_REQUESTED_FREQS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_UNSIGNED_S(property_id, description, 0) {}

};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_MEASURE_LEVEL
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the measure port level offset in
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_MEASURE_LEVEL : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_MEASURE_LEVEL(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
    {
    }

    // constraints
    void GetConstraints(double& mini, double& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_MEASURE_LEVEL_OFFSET
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the measure port level offset in
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_MEASURE_LEVEL_OFFSET : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_MEASURE_LEVEL_OFFSET(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
    {
    }

    // constraints
    void GetConstraints(double& mini, double& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_MEASURE_MODE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the measure mode
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_MEASURE_MODE : public UTL_PROPERTY_ENUM_PM1D<RF_MEASURE_MODE>
{
  public:

    // constructor
    UTL_RF32_PR_MEASURE_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_ENUM_PM1D<RF_MEASURE_MODE> (property_id, description, maxChannels, RF_SCALAR)
    {
      AddConstraint(RF_SCALAR);
      AddConstraint(RF_INCIDENT);
      AddConstraint(RF_REFLECTED);
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_MEASURE_PERFORMANCE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the measure performance mode
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_MEASURE_PERFORMANCE : public UTL_PROPERTY_ENUM_S<RF_PERFORMANCE>
{
  public:

    // constructor
    UTL_RF32_PR_MEASURE_PERFORMANCE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_ENUM_S<RF_PERFORMANCE> (property_id, description, RF_PERFORMANCE_HIGH_LINEARITY) 
    {
			AddConstraint(RF_PERFORMANCE_HIGH_LINEARITY);
			AddConstraint(RF_PERFORMANCE_HIGH_SNR);
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_MEASURE_READ
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_MEASURE_READ : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_MEASURE_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D(property_id, description, maxChannels, -200.0)
    {
    }

    // read
    void Read (const utl_IPinML& pins, FloatM1D& value);

		// storage for temporary time domain data
		FloatM2D m_td_data;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_MEASURE_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_RF32_PR_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
    }

    // validate
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;

    // write
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_MEASURE_START
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_MEASURE_START : public UTL_PROPERTY_INT_PINML
{
  public:

    // constructor
    UTL_RF32_PR_MEASURE_START(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_INT_PINML(property_id, description) 
    {
        m_task = UTL_RF_MEASURE_TASK_NUM;
    }

    // validate
    bool Validate (const utl_IPinML& pins, const int& value) const;
    bool Validate (int hw_type, int pin_index, const int& value) const;

    // write
    void Write (const utl_IPinML& pins, const int& value);

    // start scalar measure
    void StartScalar(const utl_IPinML pins);

    // start noise termination measure
    void StartNoise(const utl_IPinML pins, const bool termination);

    // start 1 port vector measure
    void StartVector1Port(const utl_IPinML pins);

    // start 2 port vector measure
    void StartVector2Port(const utl_IPinML pins1);

    // start 1 port swept measure
    void StartSwept1Port(const utl_IPinML pins);

    // start 2 port swept measure
    void StartSwept2Port(const utl_IPinML pins1);

		// local storage
		FloatM2D m_td_data;
		UTL_RF_MEASURE_TASK_ENUM m_task;  
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_MODULATION
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// enables/disables and stores the state of the generator modulation
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_MODULATION : public UTL_PROPERTY_BOOL_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_MODULATION(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_BOOL_PM1D (property_id, description, maxChannels, false)
    {
    }

    // write
    void Write(const utl_IPinML& pins, const BoolM1D& modulation);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_NOISE_MEASURE_READ
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_NOISE_MEASURE_READ : public UTL_PROPERTY_FLOAT_PM2D
{
  public:

    // constructor
    UTL_RF32_PR_NOISE_MEASURE_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM2D(property_id, description)
    {
    }

    // read
    void Read (const utl_IPinML& pins, FloatM2D& value);

		// storage for temporary time domain data
		FloatM2D m_td_data;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_NOISE_MEASURE_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_NOISE_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_RF32_PR_NOISE_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
    }

    // validate
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;

    // write
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

		// setup storage
		PinML m_pins;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_NOISE_POWER_COLD
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the measure noise power in when noise source off
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_NOISE_POWER_COLD : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_NOISE_POWER_COLD(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
    {
    }

    // constraints
    void GetConstraints(double& mini, double& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_NOISE_POWER_HOT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the measure noise power in when noise source on
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_NOISE_POWER_HOT : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_NOISE_POWER_HOT(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
    {
    }

    // constraints
    void GetConstraints(double& mini, double& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_NOISE_SOURCE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// turns noise source on and off
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_NOISE_SOURCE : public UTL_PROPERTY_ENUM_PM1D<RF_NOISE_SOURCE>
{
  public:

    // constructor
    UTL_RF32_PR_NOISE_SOURCE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_ENUM_PM1D<RF_NOISE_SOURCE> (property_id, description, maxChannels, RF_NOISE_OFF)
    {
      AddConstraint(RF_NOISE_OFF);
      AddConstraint(RF_NOISE_ON);
    }

    // write
    void Write(const utl_IPinML& pins, const RFNoiseSourceM1D& noise);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_NOISE_SOURCE_CONNECTION
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// turns noise source on and off
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_NOISE_SOURCE_CONNECTION : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
  public:

    // constructor
    UTL_RF32_PR_NOISE_SOURCE_CONNECTION(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxChannels, CONNECT_OFF)
    {
      AddConstraint(CONNECT_OFF);
      AddConstraint(CONNECT_ON);
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_NOISE_SOURCE_FREQUENCY
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the source frequency for the measure Y factor 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_NOISE_SOURCE_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_NOISE_SOURCE_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) : 
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0) 
    {
    }

    // constraints
    void GetConstraints(double& mini, double& maxi) const;
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_NOMINAL_CAL_FACTOR
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the cal factor nominal status
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_NOMINAL_CAL_FACTOR : public UTL_PROPERTY_ENUM_S<RF_NOMINAL_CAL_FACTOR>
{
  public:

    // constructor
    UTL_RF32_PR_NOMINAL_CAL_FACTOR(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_ENUM_S<RF_NOMINAL_CAL_FACTOR> (property_id, description, RF_NOMINAL_CAL_FACTOR_NONE) 
    {
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_OCCUPIED_BANDWIDTH
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the measure port level offset in dBm
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_OCCUPIED_BANDWIDTH : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_OCCUPIED_BANDWIDTH(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
    {
    }

    // constraints
    void GetConstraints(double& mini, double& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_PATH_MODE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the source path mode
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_PATH_MODE : public UTL_PROPERTY_ENUM_PM1D<RF_PATH_MODE>
{
  public:

    // constructor
    UTL_RF32_PR_PATH_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_ENUM_PM1D<RF_PATH_MODE> (property_id, description, maxChannels, RF_PATH_NORMAL)
    {
      AddConstraint(RF_PATH_NORMAL);
      AddConstraint(RF_PATH_LOCKED);
    }

		// validate
		bool Validate (const utl_IPinML& pins, const RFPathModeM1D& mode) const;
		bool Validate (int hw_type, const RFPathModeM& mode) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_POWER
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the measure power
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_POWER : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_POWER(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
    {
    }

    // constraints
    void GetConstraints(double& mini, double& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_PRECISION
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the source attenuation mode
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_PRECISION : public UTL_PROPERTY_ENUM_PM1D<RF_PRECISION>
{
  public:

    // constructor
    UTL_RF32_PR_PRECISION(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_ENUM_PM1D<RF_PRECISION> (property_id, description, maxChannels, RF_LOW_PRECISION)
    {
      AddConstraint(RF_HIGH_PRECISION);
      AddConstraint(RF_LOW_PRECISION);
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_PREPARE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_PREPARE : public UTL_PROPERTY_INT
{
  public:

    // constructor
    UTL_RF32_PR_PREPARE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_INT (property_id, description) 
    {
    }

    // write
    void Write(const int& value);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_RECV_RX_DSA_WRITE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// writes the Receive RX DSA value
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_RECV_RX_DSA_WRITE : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_RF32_PR_RECV_RX_DSA_WRITE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_STRUCT_PINML (property_id, description)
    {
    }

    void GetConstraints(double& mini, double& maxi) const;
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
	void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_RECV_RX_DSA
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the Receive RX DSA value
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_RECV_RX_DSA : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_RECV_RX_DSA(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 31.75)
    {
    }
};



//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_START
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_START : public UTL_PROPERTY_INT_PINML
{
  public:

    // constructor
    UTL_RF32_PR_START(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_INT_PINML (property_id, description) 
    {
    }

    // write
    void Write(const utl_IPinML& pins, const int& value);
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_QUIET_MODE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// turns quiet mode on and off
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_QUIET_MODE : public UTL_PROPERTY_BOOL_S
{
  public:

    // constructor
    UTL_RF32_PR_QUIET_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_BOOL_S (property_id, description, false) 
    {
    }

    // write
    //void Write(const utl_IPinML& pins, const BoolS& QuietMode);
    void Write(const BoolS& QuietMode);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_READ_CALFACTORS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RF32_PR_READ_CALFACTORS : public UTL_PROPERTY_STRUCT_PINML
	{
	public:

		// constructor
		UTL_RF32_PR_READ_CALFACTORS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) 
		{
		}

		double m_frequency;
		RF_NOISE_CALFACTOR_TYPE m_noiseFactorType;
		PinML m_vector2ndPort;
		FloatM1D m_if_frequencies;
		FloatM1D m_bandwidths;

		// validate
		bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
		{
			// get reference to struct
			const UTL_RF_AUTOCAL_STRUCT& st = (const UTL_RF_AUTOCAL_STRUCT&) value;
			// otherwise return valid
			return true;
		}


		// validate (hardware type)
		bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
		{
			// get reference to struct
			const UTL_RF_AUTOCAL_STRUCT& st = (const UTL_RF_AUTOCAL_STRUCT&) value;
			// otherwise return valid
			return true;
		}

		// write
		void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
		double* ReadIFFrequency(const RF_PORT port, const int instance, const double frequency, const int dig, int* num_factors = NULL);

		// get functions
		FACTOR_TYPE* Get(const RF_CALIBRATION_COEFFICIENT_TYPE factor, const int key1, const int key2, const int key3, const int key4, const int key5, const int key6, const int key7, const int key8, 
										 const double frequency, const bool interpolate = true, FACTOR_TYPE* offset = NULL, const bool error = true, int* num_factors = NULL);
	};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_RECEIVE_PATH
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the receive path number
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_RECEIVE_PATH : public UTL_PROPERTY_ENUM_PM1D<RF_RCV_PATH>
{
  public:

    // constructor
    UTL_RF32_PR_RECEIVE_PATH(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) : 
		UTL_PROPERTY_ENUM_PM1D<RF_RCV_PATH>(property_id, description, maxChannels, RF_RCV_PATH_UNKNOWN)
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
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_READ_IF_CALFACTORS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_READ_IF_CALFACTORS : public UTL_PROPERTY_FLOAT_PM1D
{
	public:

		// constructor
		UTL_RF32_PR_READ_IF_CALFACTORS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM1D(property_id, description, RF32_PORTS, 0.0) 
		{
		}

		// read
		void Read(const utl_IPinML& pins, FloatM1D& results);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_READ_NOISE_CALFACTORS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_READ_NOISE_CALFACTORS : public UTL_PROPERTY_FLOAT_PM1D
{
	public:

		// constructor
		UTL_RF32_PR_READ_NOISE_CALFACTORS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM1D(property_id, description, RF32_PORTS, 0.0) 
		{
		}

		// read
		void Read(const utl_IPinML& pins, FloatM1D& results);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_READ_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_READ_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_RF32_PR_READ_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
    }

    // methods
    //bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

		// members
		UnsignedS        _decimation_ratio;
		FloatM           _carrier;
		RFFrequencyTypeS _frequency_type;
		FloatM           _frequency;
		UnsignedS        _undersampling_factor;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_READ_VECTOR_1PORT_CALFACTORS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_READ_VECTOR_1PORT_CALFACTORS : public UTL_PROPERTY_FLOAT_PM1D
{
	public:

		// constructor
		UTL_RF32_PR_READ_VECTOR_1PORT_CALFACTORS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM1D(property_id, description, RF32_PORTS, 0.0)
		{
		}

		// read
		void Read(const utl_IPinML& pins, FloatM1D& results);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_READ_VECTOR_2PORT_CALFACTORS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_READ_VECTOR_2PORT_CALFACTORS : public UTL_PROPERTY_FLOAT_PM1D
{
	public:

		// constructor
		UTL_RF32_PR_READ_VECTOR_2PORT_CALFACTORS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM1D(property_id, description, RF32_PORTS, 0.0)
		{
		}

		// read
		void Read(const utl_IPinML& pins, FloatM1D& results);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_READ_SWEPT_1PORT_CALFACTORS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_READ_SWEPT_1PORT_CALFACTORS : public UTL_PROPERTY_FLOAT_PM1D
{
	public:

		// constructor
		UTL_RF32_PR_READ_SWEPT_1PORT_CALFACTORS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM1D(property_id, description, RF32_PORTS, 0.0)
		{
		}

		// read
		void Read(const utl_IPinML& pins, FloatM1D& results);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_READ_SWEPT_2PORT_CALFACTORS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_READ_SWEPT_2PORT_CALFACTORS : public UTL_PROPERTY_FLOAT_PM1D
{
	public:

		// constructor
		UTL_RF32_PR_READ_SWEPT_2PORT_CALFACTORS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM1D(property_id, description, RF32_PORTS, 0.0)
		{
		}

		// read
		void Read(const utl_IPinML& pins, FloatM1D& results);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_RESOLUTION_BANDWIDTH
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the resolution bandwidth
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_RESOLUTION_BANDWIDTH : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_RESOLUTION_BANDWIDTH(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
    {
    }

    // constraints
    void GetConstraints(double& mini, double& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_RF_GAIN
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// saves the resolution bandwidth
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_RF_GAIN : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_RF_GAIN(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
    {
    }

    // constraints
    void GetConstraints(double& mini, double& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_RF_CALFACTOR
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_RF_CALFACTOR : public UTL_PROPERTY_FLOAT_PM1D
{
public:

  // constructor
  UTL_RF32_PR_RF_CALFACTOR(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
  {
  }
  
  // get constraints
  void GetConstraints(double& mini, double& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SAMPLE_RATE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// saves the resolution bandwidth
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_SAMPLE_RATE : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_SAMPLE_RATE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
    {
    }

    // constraints
    void GetConstraints(double& mini, double& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SAMPLES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the # of samples to be captured (passed to the digitizer)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_SAMPLES : public UTL_PROPERTY_UNSIGNED_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_SAMPLES(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, maxChannels, 1)
    {
    }

    // constraints
    void GetConstraints(unsigned int& mini, unsigned int& maxi) const;
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SEQUENCE_MODE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the source attenuation mode
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_SEQUENCE_MODE : public UTL_PROPERTY_ENUM_PM1D<RF_SEQUENCE_MODE>
{
  public:

    // constructor
    UTL_RF32_PR_SEQUENCE_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_ENUM_PM1D<RF_SEQUENCE_MODE> (property_id, description, maxChannels, RF_SEQUENCE_INTERNAL)
    {
      AddConstraint(RF_SEQUENCE_INTERNAL);
      AddConstraint(RF_SEQUENCE_USER);
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_SETUP : public UTL_PROPERTY_STRING_S
{
  public:

    // constructor
    UTL_RF32_PR_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description);

    // write
    void Write(const StringS& value);

		// resolve reserved dsp resources (awg and dig)
		void ResolveReservedResources(bool& src, bool& msr);

		// check port module constraint
		bool CheckPortModuleConstraint();

		// resolve resources used for source (gen and agw)
		bool ResolveSource(const RF_SETUP_MODE setup_mode = (RF_SETUP_MODE)0xFFFF, const RF_RESOURCE_MODE resource_mode = (RF_RESOURCE_MODE)0xFFFF);

		// resolve resources used for measure (dig)
		bool ResolveMeasure();

  private:

    // reserved dsp resources (awg and dig)
    bool m_awg_reserved[RF32_AWG_CHANNELS];
    bool m_dig_reserved[RF32_DIG_CHANNELS];

		// generator allocation 
		bool m_gen_free[RF32_SOURCE_GENERATORS];

		// # of ports used for measure
		unsigned short m_ports;
		RF_PORT m_port[RF32_PORTS];
		unsigned short m_option[RF32_PORTS];
		bool m_option_forced;
		bool m_same_board;
		bool m_distinct_board;
		bool m_extended;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SLICE_SAMPLES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the number of capture samples
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_SLICE_SAMPLES : public UTL_PROPERTY_UNSIGNED_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_SLICE_SAMPLES(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, maxChannels, 1)
    {
    }

    // constraints
    void GetConstraints(unsigned int& mini, unsigned int& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SOURCE_LEVEL_OFFSET
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the source port level offset in
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_SOURCE_LEVEL_OFFSET : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_SOURCE_LEVEL_OFFSET(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
    {
    }

    // constraints
    void GetConstraints(double& mini, double& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SOURCE_NOISE_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_SOURCE_NOISE_SETUP : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_SOURCE_NOISE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
    {
    }

    // constraints
    void GetConstraints(double& mini, double& maxi) const;

		// write
		void Write(const utl_IPinML& pins, const FloatM1D& frequency);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SOURCE_PATH
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the source path number
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_SOURCE_PATH : public UTL_PROPERTY_ENUM_PM1D<RF_SRC_PATH>
{
  public:

    // constructor
    UTL_RF32_PR_SOURCE_PATH(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_ENUM_PM1D<RF_SRC_PATH>(property_id, description, maxChannels, RF_SRC_PATH_UNKNOWN)
    {
      AddConstraint(RF_SRC_PATH_1);
      AddConstraint(RF_SRC_PATH_2);
      AddConstraint(RF_SRC_PATH_3);
      AddConstraint(RF_SRC_PATH_4);
      AddConstraint(RF_SRC_PATH_5);
      AddConstraint(RF_SRC_PATH_6);
      AddConstraint(RF_SRC_PATH_7);
      AddConstraint(RF_SRC_PATH_8);
      AddConstraint(RF_SRC_PATH_9);
      AddConstraint(RF_SRC_PATH_10);
      AddConstraint(RF_SRC_PATH_11);
      AddConstraint(RF_SRC_PATH_12);
      AddConstraint(RF_SRC_PATH_13);
      AddConstraint(RF_SRC_PATH_14);
      AddConstraint(RF_SRC_PATH_15);
      AddConstraint(RF_SRC_PATH_16);
      AddConstraint(RF_SRC_PATH_17);
      AddConstraint(RF_SRC_PATH_18);
      AddConstraint(RF_SRC_PATH_19);
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SOURCE_PERFORMANCE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores source the performance mode
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_SOURCE_PERFORMANCE : public UTL_PROPERTY_ENUM_S<RF_PERFORMANCE>
{
  public:

    // constructor
    UTL_RF32_PR_SOURCE_PERFORMANCE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_ENUM_S<RF_PERFORMANCE> (property_id, description, RF_PERFORMANCE_HIGH_LINEARITY) 
    {
			AddConstraint(RF_PERFORMANCE_HIGH_LINEARITY);
			AddConstraint(RF_PERFORMANCE_HIGH_SNR);
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SOURCE_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_SOURCE_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_RF32_PR_SOURCE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
    }

    // validate
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;

    // write
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

    // setup port specific source path
    void SetupSourcePortPath (const RF_PORT port, const RF32_SRC_FACTORS& factors, const double frequency, const bool locked, const unsigned short pa = 0x00);

    // returns the port dsa input calfactor
    double GetPortDSAInputCalFactor (const RF_PORT port, const RF_MODULE mux, const double frequency, double* offset = NULL);

    // returns the source gain (stage 1 + stage 2 + stage 4)
    double GetSourceGain (const RF_PORT port, const RF_GENERATOR generator, const RF_SRC_PATH path, const RF32_SRC_FACTORS& factors, const double frequency, const RF_ADJACENT_PORT_MODULE adjacent);

    // returns port module output dsa gain calfactor (stage 3)
    double GetSourceOutputDSAGain (const RF_PORT port, const double dsa, const double frequency);
    
    double GetGeneratorCalfactors(const RF_GENERATOR generator,const double frequency, const double genLevel, double& atten); 
    
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SYNC_MODE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the measure performance mode
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_SYNC_MODE : public UTL_PROPERTY_ENUM_S<RF_SYNC_MODE>
{
  public:

    // constructor
    UTL_RF32_PR_SYNC_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_ENUM_S<RF_SYNC_MODE> (property_id, description, RF_SYNC_MODE_SYNCHRONOUS) 
    {
			AddConstraint(RF_SYNC_MODE_SYNCHRONOUS);
			AddConstraint(RF_SYNC_MODE_ASYNCHRONOUS);
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_TERMINATION
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_TERMINATION : public UTL_PROPERTY_INT_PINML
{
  public:

    // constructor
    UTL_RF32_PR_TERMINATION(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_INT_PINML(property_id, description) 
    {
    }

    // write
    void Write (const utl_IPinML& pins, const int& value);
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_TIME_DOMAIN_READ
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_TIME_DOMAIN_READ : public UTL_PROPERTY_FLOAT_PM2D
{
  public:

    // constructor
    UTL_RF32_PR_TIME_DOMAIN_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM2D(property_id, description) 
    {
    }

    // read
    void Read (const utl_IPinML& pins, FloatM2D& value);

		// read data using multithreading
		void ReadRaw (const PinM& pin, UTL_DSP_WAVEFORM* waveform, const UnsignedM& offset, const unsigned int size, FloatM2D& data, const short pin_index = -1, const bool enable_fir = false);

		// build FIR filter
		void BuildFIRFilter(const utl_IPinMLIter i_pin, const int dig, const double rate);

		// temporary storage
		FloatM2D _fir_filter;
		FloatM2D m_td_data;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_TIME_DOMAIN_READ_DATA
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_TIME_DOMAIN_READ_DATA : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_RF32_PR_TIME_DOMAIN_READ_DATA(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
    }

    // validate
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;

    // write
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

		// requested offset
		UnsignedM m_offset;

		// requested samples
		unsigned int m_samples;

		// data mode
		RF_DATA_MODE m_data_mode;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_USER_MEASURE_READ
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_USER_MEASURE_READ : public UTL_PROPERTY_FLOAT_PM2D
{
  public:

    // constructor
    UTL_RF32_PR_USER_MEASURE_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM2D(property_id, description) 
    {
    }

    // read
    void Read (const utl_IPinML& pins, FloatM2D& value);

		// storage for temporary time domain data
		FloatM2D m_td_data;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_USER_MEASURE_READ_DATA
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_USER_MEASURE_READ_DATA : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_RF32_PR_USER_MEASURE_READ_DATA(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
    }

    // validate
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;

    // write
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

		// temporary storage
		FloatS1D m_bandwidths;
		FloatS1D m_frequencies;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_USER_MEASURE_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_USER_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_RF32_PR_USER_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
        m_IFGainDet[0]     = 0.0;
        m_IFGainDet[1]     = 0.0;
        m_IFResponseDet[0] = 0.0;
        m_IFResponseDet[1] = 0.0;
    }

    // validate
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;

    // write
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    
    // storage for dector cal factors
    double m_IFGainDet[2];
    double m_IFResponseDet[2];
    utl_IPinML m_pins;
		RF_IF_PATH m_if_path;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_VECTOR_1PORT_MEASURE_READ
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_VECTOR_1PORT_MEASURE_READ : public UTL_PROPERTY_FLOAT_PM2D
{
  public:

    // constructor
    UTL_RF32_PR_VECTOR_1PORT_MEASURE_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM2D(property_id, description) 
    {
    }

    // read
    void Read (const utl_IPinML& pins, FloatM2D& value); 

		// storage for temporary time domain data
		FloatM2D m_td_data;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_VECTOR_1PORT_MEASURE_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_VECTOR_1PORT_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_RF32_PR_VECTOR_1PORT_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
    }

    // validate
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;

    // write
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 

		// setup storage
		double m_capture_wait;
		FloatM1D m_level;
		FloatM1D m_if_frequency;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_VECTOR_2PORT_MEASURE_READ
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_VECTOR_2PORT_MEASURE_READ : public UTL_PROPERTY_FLOAT_PM2D
{
  public:

    // constructor
    UTL_RF32_PR_VECTOR_2PORT_MEASURE_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM2D(property_id, description) 
    {
    }

    // read
    void Read (const utl_IPinML& pins, FloatM2D& value); 

		// storage for temporary time domain data
		FloatM2D m_td_data;
		FloatM2D m_td_data_2nd;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_VECTOR_2PORT_MEASURE_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_VECTOR_2PORT_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_RF32_PR_VECTOR_2PORT_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
    }

    // validate
    bool Validate (const utl_IPinML& pins1, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;

    // write
    void Write (const utl_IPinML& pins1, const UTL_GENERIC_STRUCT& value);

		// setup storage
		double m_capture_wait;
		double m_user_wait;
		FloatM1D m_level;
		FloatM1D m_if_frequency;
		double m_dut_gain;
		PinML m_pins;
		PinML m_dig_pins;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_VECTOR_MEASURE_READ_DATA
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_VECTOR_MEASURE_READ_DATA : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_RF32_PR_VECTOR_MEASURE_READ_DATA(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
			m_result_type = RF_VECTOR_CARTESIAN;
			m_data_mode = RF_DATA_CALIBRATED;
    }

    // validate
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;

    // write
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 

		// temporary storage
		RF_VECTOR_RESULT_TYPE m_result_type;
		RF_DATA_MODE m_data_mode;
		FloatS1D m_frequencies;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_VECTOR_WAIT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the 2 port vector measure wait in s
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_VECTOR_WAIT : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RF32_PR_VECTOR_WAIT(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
    {
    }

    // constraints
    void GetConstraints(double& mini, double& maxi) const;
};


class UTL_RF32_PR_SET_USERCAL : public UTL_PROPERTY_STRUCT
{
  public:

    // constructor
    UTL_RF32_PR_SET_USERCAL(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_STRUCT (property_id, description)
    {
		userCal = NULL;
//		printf("USERCAL CONSTRUCTOR");
    }

	void Write (const UTL_GENERIC_STRUCT& value);

	RFUserCal* getUserCal()
	{
		if (userCal)
		{
			if(userCal->isOn()) 
				return userCal;
			else 
				return NULL;
		}
		else
			return NULL;
		
	}

	private:

	RFUserCal* userCal;
};
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_TO_DSP_GAIN_OFFSET
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_TO_DSP_GAIN_OFFSET : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_RF32_PR_TO_DSP_GAIN_OFFSET(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
    }

    // validate
    bool Validate (const utl_IPinML& pins1, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;

    // write
    void Write (const utl_IPinML& pins1, const UTL_GENERIC_STRUCT& value);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SOURCE_PAPR_TONE_1
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_SOURCE_PAPR_TONE_1 : public UTL_PROPERTY_FLOAT_PM1D
{
	public:
		UTL_RF32_PR_SOURCE_PAPR_TONE_1(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SOURCE_PAPR_TONE_2
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_SOURCE_PAPR_TONE_2 : public UTL_PROPERTY_FLOAT_PM1D
{
	public:
		UTL_RF32_PR_SOURCE_PAPR_TONE_2(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, max_chans, 0.0) {}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SWEPT_1PORT_MEASURE_READ
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_SWEPT_1PORT_MEASURE_READ : public UTL_PROPERTY_FLOAT_PM2D
{
  public:

    // constructor
    UTL_RF32_PR_SWEPT_1PORT_MEASURE_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM2D(property_id, description) 
    {
    }

    // read
    void Read (const utl_IPinML& pins, FloatM2D& value); 

	// storage for temporary time domain data
	FloatM2D m_td_data;
    PinML m_pins;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SWEPT_1PORT_MEASURE_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_SWEPT_1PORT_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_RF32_PR_SWEPT_1PORT_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
    }

    // validate
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;

    // write
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 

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
// UTL_RF32_PR_SWEPT_2PORT_MEASURE_READ
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_SWEPT_2PORT_MEASURE_READ : public UTL_PROPERTY_FLOAT_PM2D
{
  public:

    // constructor
    UTL_RF32_PR_SWEPT_2PORT_MEASURE_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM2D(property_id, description) 
    {
    }

    // read
    void Read (const utl_IPinML& pins, FloatM2D& value); 

		// storage for temporary time domain data
		FloatM2D m_td_data;
		FloatM2D m_td_data_2nd;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SWEPT_2PORT_MEASURE_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_SWEPT_2PORT_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_RF32_PR_SWEPT_2PORT_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
    }

    // validate
    bool Validate (const utl_IPinML& pins1, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;

    // write
    void Write (const utl_IPinML& pins1, const UTL_GENERIC_STRUCT& value);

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
// UTL_RF32_PR_SWEPT_MEASURE_READ_DATA
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_SWEPT_MEASURE_READ_DATA : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_RF32_PR_SWEPT_MEASURE_READ_DATA(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
			m_result_type = RF_VECTOR_CARTESIAN;
			m_data_mode = RF_DATA_CALIBRATED;
    }

    // validate
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;

    // write
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 

	// temporary storage
	RF_VECTOR_RESULT_TYPE m_result_type;
	RF_DATA_MODE m_data_mode;
	FloatS1D m_frequencies;
    PinML m_pins;
	int m_numCenterFreqs;			// number of center freqs (bands) used
	double m_centerFreqs[30];		// center freq list
	int m_centerFreqStep[30];  		// the step count for the center freq in the band
	int m_bandStepCounts[30];	    // the number of freq steps in each band
	int m_bandStepData[30][999];	// the list of freq step indicies in each band
	bool m_dualSideBand[30][999];	// bool to indicate that this freq step has a corresponding higher sideband freq step in the freq list

};

class UTL_RF32_PR_OVERLAY_CONTROL : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_RF32_PR_OVERLAY_CONTROL(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
    }

    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_DEBUG
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_DEBUG {
  public:
    static std::ostream &getDebugLog();
};

inline void RF32_DEBUG(const char* format, ...)
{
	// format message
	va_list args;
	va_start(args, format);
	char str[1000];
	vsprintf(str, format, args);
	va_end(args);

    UTL_RF32_DEBUG::getDebugLog()<<str<<std::endl;
}

inline void RF32_DEBUG(RF_DEBUG flag, const char* format, ...)
{
	// check flag
	if (RF32Debug & flag)
	{
		// format message
		va_list args;
		va_start(args, format);
		char str[1000];
		vsprintf(str, format, args);
		va_end(args);

        UTL_RF32_DEBUG::getDebugLog()<<str<<std::endl;
	}
}

inline void RF32_LOG(const char *format, ...)
{
	// format message
	va_list args;
	va_start(args, format);
	char str[1000];
	vsprintf(str, format, args);
	va_end(args);

	// show message
	char name[200];
	snprintf(name, 200,  "%s/testers/%s/log/rf32.log", getenv("CUSTOMER_DIR"), getenv("LTX_TESTER"));
	FILE* log = fopen(name, "a+"); 
	fprintf(log, "[]%s\n", str); 
	fclose(log);
}

}

#endif

