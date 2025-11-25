#pragma once
/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/********************************************
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/

#define RFNH_NAME "rfnh"
#define RFNH_GENERIC_NAME "rf"

#include "UnisonDriverDiag.h"

#include "rfnh_config.h"


#include "nh_io.h"
#include "rfnh_math.h"
#include "DetectorCalfactor.h"

//void logStatus( const char *format, ...);
//void WriteNXPRegister(FPGA_REGISTER, const unsigned short value);
//void WriteNXPRegister(const unsigned short address, const unsigned short value);
unsigned short ReadNXPRegister(const unsigned short address, const unsigned short sim_value);

extern bool RFNHIsDiag;
extern NightHawkCalTable  * RFNHCAL[];
extern bool RFNHCAL_loaded[];

#define IO_RETRY 2 //Number of trys waiting befor IO times out

#define SET_CACHE(Property, Instance, Value)     \
(                                                \
    {                                            \
        Property->SetCache(Instance, Value);     \
    }                                            \
) 
#define SET_CACHE_4(Property, Instance, Value)                                       \
(                                                                                    \
    {                                                                                \
		int firstInstance = ( Instance & 0xfffffffC );   					 		 \
        for (int ii= 0; ii<4; ii++) Property->SetCache(firstInstance+ii, Value);     \
    }                                                                                \
) 
#define SET_CACHE_8(Property, Instance, Value)                                       \
(                                                                                    \
    {                                                                                \
		int firstInstance = ( Instance & 0xfffffff8 );   					 		 \
        for (int ii= 0; ii<8; ii++) Property->SetCache(firstInstance+ii, Value);     \
    }                                                                                \
) 

// measure type
enum RFNH_MEASURE_TYPE
{
  RFNH_MEASURE_TYPE_SCALAR,
  RFNH_MEASURE_TYPE_HARMONICS
};

namespace UTL
{

/*************************************************
 *  RFNH_DEBUG
 **************************************************/
inline void RFNH_DEBUG(const char *format, ...)
{
  // check flag
  if (true)//RF32Debug & RF_DEBUG_ON)
    {
      // format message
    va_list args;
    va_start(args, format);
    char str[1000];
    vsprintf(str, format, args);
    va_end(args);

    // show message
    if (true)//RF32Debug == RF_DEBUG_POWER_UP)
      {
      std::string name = getenv("HOME");
      name += "/rfnh.log";
      FILE* log = fopen(name.c_str(), "a+"); 
      fprintf(log, "%s\n", str); 
      fclose(log);
    }
  }
}

/********************************
 * UTL_RF32_PR_CONNECTION
 * stores the source connection state
 ****************************************/

class UTL_RFNH_PR_CONNECTION : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
  public:

    // constructor
    UTL_RFNH_PR_CONNECTION(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxChannels, CONNECT_OFF)
    {
      AddConstraint(CONNECT_OFF);
      AddConstraint(CONNECT_ON);
    }
};
/**********************************************
 *  UTL_RFNH_PR_INITIALIZE
 *******************************************/
class UTL_RFNH_PR_INITIALIZE: public UTL_PROPERTY_INT
{
public:
  // constructor
  UTL_RFNH_PR_INITIALIZE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_INT (property_id, description) 
  {
  }
  
  // write
  void Write(const int& value);
  

};
}
/**********************************************
 *  UTL_RFNH_PR_SOURCE_SETUP
 *******************************************/
class UTL_RFNH_PR_SOURCE_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_RFNH_PR_SOURCE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
    }

    // validate
  bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const{ return true;}

    // validate (hardware type)
  bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const{return true;}

    // write
  void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
  // setup common source path
  //BOB Not Implemented yet: void SetupSourceCommonPath (const RF_PORT port, const RF_TONE tone, const RF32_SRC_FACTORS& factors, const double level, const double frequency);

  // setup port specific source path
  //BOB Not Impemented yet:   void SetupSourcePortPath (const RF_PORT port, const RF32_SRC_FACTORS& factors, const double frequency, const unsigned short pa = RF32_PA_CODE_MAX_GAIN);

    // returns the port dsa input calfactor
    double GetPortDSAInputCalFactor (const RF_PORT port, const RF_MODULE mux, const double frequency);

    // returns the source gain (stage 1 + stage 2 + stage 4)
  double GetSourceGain (const RF_PORT port, const RFNH_SOURCE_PATH   path, /*const RF32_SRC_FACTORS& factors,*/ const double frequency);

    // returns port module output dsa gain calfactor (stage 3)
  double GetSourceOutputDSAGain (const RF_PORT port, const double dsa, const double frequency){return 0;}

  void SetSource(unsigned port, double CarrierFreq, float dsa1, float dsa2, float dsa3, RFNH_SOURCE_PATH path, bool programSrc);
};

/**********************************************
 *  UTL_RFNH_PR_SOURCE_LEVEL_OFFSET
 *******************************************/
class UTL_RFNH_PR_SOURCE_LEVEL_OFFSET : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RFNH_PR_SOURCE_LEVEL_OFFSET(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
    {
    }

    // get constraints
    void GetConstraints(double& mini, double& maxi) const{
      logStatus("IN: UTL_RFNH_PR_SOURCE_LEVEL_OFFSET getConstraints");
      mini = -12.0;
      maxi = 12.0;
    }
};
/**********************************************
 *  UTL_RFNH_PR_MODULATION
 *******************************************/
class UTL_RFNH_PR_MODULATION : public UTL_PROPERTY_BOOL_PM1D
{
  public:

    // constructor
    UTL_RFNH_PR_MODULATION(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_BOOL_PM1D (property_id, description, maxChannels, false)
    {
    }

    // write
  void Write(const utl_IPinML& pins, const BoolM1D& modulation);
};

/**********************************************
 *  UTL_RFNH_PR_SETUP
 *******************************************/
class UTL_RFNH_PR_SETUP : public UTL_PROPERTY_STRING_S
{
public:

  // constructor
  UTL_RFNH_PR_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRING_S (property_id, description, "") 
  {
  }

  // write
  void Write(const StringS& value);

  // resolve reserved dsp resources (awg and dig)
  void ResolveReservedResources();
  
  // check port module constraint
  bool CheckPortModuleConstraint();
  
  // resolve resources used for source (gen and agw)
  bool ResolveSource();
  
  // resolve resources used for measure (dig)
  bool ResolveMeasure();
  
private:
  
  // reserved dsp resources (awg and dig)
  bool AWGReserved[RFNH_AWG_CHANNELS];
  bool DIGReserved[RFNH_DIG_CHANNELS];
  
  // port modules used (source and measure)
  bool SrcPorts[RFNH_MAX_PORTS];
  bool MsrPorts[RFNH_MAX_PORTS];
  
  // source and measure pins
  bool SrcPin;
  bool MsrPin;
  
  // # of ports used for measure
  unsigned short numMsrPorts;

  int MsrPortInstances[RFNH_MAX_PORTS];
  
};

/*********************************************************************
 * UTL_RFNH_PR_AVERAGE_MODE
 ***********************************************************************/
class UTL_RFNH_PR_AVERAGE_MODE : public UTL_PROPERTY_ENUM_PM1D<RF_AVERAGE_MODE>
{
  public:

    // constructor
    UTL_RFNH_PR_AVERAGE_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_ENUM_PM1D<RF_AVERAGE_MODE> (property_id, description, maxChannels, RF_AVERAGE_UTP)
    {
      AddConstraint(RF_AVERAGE_UTP);
      AddConstraint(RF_AVERAGE_POWER);
    }
};

/*********************************************************************
 * UTL_RFNH_PR_AVERAGES
 ***********************************************************************/
class UTL_RFNH_PR_AVERAGES : public UTL_PROPERTY_UNSIGNED_PM1D
{
public:

  // constructor
  UTL_RFNH_PR_AVERAGES(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, maxChannels, 1)
  {
  }

  // get constraints
  void GetConstraints(unsigned int& mini, unsigned int& maxi) const
  {
    mini = 1;
    maxi = 1024;    //limiting to 1024 per SPR 148566
  }
};

/*********************************************************************
 * UTL_RFNH_PR_BIN
 ***********************************************************************/
class UTL_RFNH_PR_BIN : public UTL_PROPERTY_UNSIGNED_PM1D
{
public:

  // constructor
  UTL_RFNH_PR_BIN(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, maxChannels, 1)
  {
  }
  
  // get constraints
  void GetConstraints(unsigned int& mini, unsigned int& maxi) const
  {
    mini = 1;
    maxi = 8*1024*1024;
  }
};

/*********************************************************************
 * UTL_RFNH_PR_CARRIER
 ***********************************************************************/
class UTL_RFNH_PR_CARRIER : public UTL_PROPERTY_FLOAT_PM1D
{
public:

  // constructor
  UTL_RFNH_PR_CARRIER(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
  {
  }
  
  // get constraints
  void GetConstraints(double& mini, double& maxi) const
  {
    mini = 0.0;
    maxi = 1e15;
  }
};


/*********************************************************************
 * UTL_RFNH_PR_CONVERTER_RATE
 ***********************************************************************/
class UTL_RFNH_PR_CONVERTER_RATE : public UTL_PROPERTY_FLOAT_PM1D
{
public:

  // constructor
  UTL_RFNH_PR_CONVERTER_RATE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
  {
  }
  
  // get constraints
  void GetConstraints(double& mini, double& maxi) const
  {
    mini = 12.5e6;
    maxi = 105e6;
  }
};

/*********************************************************************
 * UTL_RFNH_PR_DECIMATION_RATIO
 ***********************************************************************/
class UTL_RFNH_PR_DECIMATION_RATIO : public UTL_PROPERTY_UNSIGNED_PM1D
{
public:

  // constructor
  UTL_RFNH_PR_DECIMATION_RATIO(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, maxChannels, 1)
  {
  }
  
  // get constraints
  void GetConstraints(unsigned int& mini, unsigned int& maxi) const
  {
    mini = 1;
    maxi = 256;
  }
};

/*********************************************************************
 * UTL_RFNH_PR_SOURCE_FILTER_FREQUENCY
 ***********************************************************************/
class UTL_RFNH_PR_SOURCE_FILTER_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
{
public:

  // constructor
  UTL_RFNH_PR_SOURCE_FILTER_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
  {
  }
  
  // get constraints
  void GetConstraints(double& mini, double& maxi) const
  {
    mini = 0.0;
    maxi = 1e15;
  }
};

/*********************************************************************
 * UTL_RFNH_PR_DIG_FILTER_FREQUENCY
 ***********************************************************************/
class UTL_RFNH_PR_DIG_FILTER_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
{
public:

  // constructor
  UTL_RFNH_PR_DIG_FILTER_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
  {
  }
  
  // get constraints
  void GetConstraints(double& mini, double& maxi) const
  {
    mini = 0.0;
    maxi = 1e15;
  }
};

/*********************************************************************
 * UTL_RFNH_PR_DIG_IF_FREQUENCY
 ***********************************************************************/
class UTL_RFNH_PR_DIG_IF_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
{
public:

  // constructor
  UTL_RFNH_PR_DIG_IF_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
  {
  }
  
  // get constraints
  void GetConstraints(double& mini, double& maxi) const
  {
    mini = -52.5e6;
    maxi = 52.5e6;
  }
};

/*********************************************************************
 * UTL_RFNH_PR_DIG_LO_FREQUENCY
 ***********************************************************************/
class UTL_RFNH_PR_DIG_LO_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
{
public:

  // constructor
  UTL_RFNH_PR_DIG_LO_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
  {
  }
  
  // get constraints
  void GetConstraints(double& mini, double& maxi) const
  {
    mini = 0;
    maxi = 200e6;
    
  }
};

/*********************************************************************
 * UTL_RFNH_PR_DIG_MEASURE_SETUP
 ***********************************************************************/
class UTL_RFNH_PR_DIG_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_RFNH_PR_DIG_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
    }

    // validate
  bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;

    // validate (hardware type)
  bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;

    // write
  void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

/*********************************************************************
 * UTL_RFNH_PR_DIPLEXER_FREQUENCY
 ***********************************************************************/
class UTL_RFNH_PR_DIPLEXER_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
{
public:
  
  // constructor
  UTL_RFNH_PR_DIPLEXER_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
  {
  }
  
  // get constraints
  void GetConstraints(double& mini, double& maxi) const
  {
    mini = 0.0;
    maxi = 1e15;
  }
};

/*********************************************************************
 * UTL_RFNH_PR_DOWN_CONVERSION
 ***********************************************************************/
class UTL_RFNH_PR_DOWN_CONVERSION : public UTL_PROPERTY_BOOL_PM1D
{
  public:

    // constructor
    UTL_RFNH_PR_DOWN_CONVERSION(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) : UTL_PROPERTY_BOOL_PM1D (property_id, description, maxChannels, false)
    {
    }
};

/*********************************************************************
 * UTL_RFNH_PR_DUT_GAIN
 ***********************************************************************/
class UTL_RFNH_PR_DUT_GAIN : public UTL_PROPERTY_FLOAT_PM1D
{
public:

  // constructor
  UTL_RFNH_PR_DUT_GAIN(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
  {
  }
  
  // get constraints
  void GetConstraints(double& mini, double& maxi) const
  {
    mini = -6e9;
    maxi = 6e9;
  }
};

/*********************************************************************
 * UTL_RFNH_PR_FILTER_FREQUENCY
 ***********************************************************************/
class UTL_RFNH_PR_FILTER_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
{
public:
  
  // constructor
  UTL_RFNH_PR_FILTER_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
  {
  }
  
  // get constraints
  void GetConstraints(double& mini, double& maxi) const
  {
    mini = 0.0;
    maxi = 250e6;
  }
};

/*********************************************************************
 * UTL_RFNH_PR_FILTER_TYPE
 ***********************************************************************/
class UTL_RFNH_PR_FILTER_TYPE : public UTL_PROPERTY_ENUM_PM1D<RF_FILTER_TYPE>
{
  public:

    // constructor
    UTL_RFNH_PR_FILTER_TYPE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_ENUM_PM1D<RF_FILTER_TYPE> (property_id, description, maxChannels, RF_FILTER_BAND_PASS)
    {
      AddConstraint(RF_FILTER_LOW_PASS);
      AddConstraint(RF_FILTER_BAND_PASS);
    }
};

/*********************************************************************
 * UTL_RFNH_PR_FREQUENCY_TYPE
 ***********************************************************************/
class UTL_RFNH_PR_FREQUENCY_TYPE : public UTL_PROPERTY_ENUM_PM1D<RF_FREQUENCY_TYPE>
{
  public:

    // constructor
    UTL_RFNH_PR_FREQUENCY_TYPE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_ENUM_PM1D<RF_FREQUENCY_TYPE> (property_id, description, maxChannels, RF_IF_FREQUENCY)
    {
      AddConstraint(RF_IF_FREQUENCY);
      AddConstraint(RF_LO_FREQUENCY);
    }
};

/*********************************************************************
 * UTL_RFNH_PR_IF_FREQUENCY
 ***********************************************************************/
class UTL_RFNH_PR_IF_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
{
public:
  
  // constructor
  UTL_RFNH_PR_IF_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
  {
  }
  
  // get constraints
  void GetConstraints(double& mini, double& maxi) const
  {
    mini = -200.0e6;
    maxi = 200.0e6;
  }
};

/*********************************************************************
 * UTL_RFNH_PR_IF_GAIN
 ***********************************************************************/
class UTL_RFNH_PR_IF_GAIN : public UTL_PROPERTY_FLOAT_PM1D
{
public:

  // constructor
  UTL_RFNH_PR_IF_GAIN(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
  {
  }
  
  // get constraints
  void GetConstraints(double& mini, double& maxi) const
  {
    mini = -31.75;
    maxi = 0.0;
  }
};

/*********************************************************************
 * UTL_RFNH_PR_IF_OUTPUT
 ***********************************************************************/
class UTL_RFNH_PR_IF_OUTPUT : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
  public:

    // constructor
    UTL_RFNH_PR_IF_OUTPUT(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) : 
    UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxChannels, CONNECT_OFF) 
    {
      AddConstraint(CONNECT_OFF);
      AddConstraint(CONNECT_ON);
    }
};


/*********************************************************************
 * UTL_RFNH_PR_IF_OUTPUT_PATH
 ***********************************************************************/
class UTL_RFNH_PR_IF_OUTPUT_PATH : public UTL_PROPERTY_ENUM_PM1D<RF_IF_OUTPUT>
{
  public:

    // constructor
    UTL_RFNH_PR_IF_OUTPUT_PATH(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) : 
    UTL_PROPERTY_ENUM_PM1D<RF_IF_OUTPUT> (property_id, description, maxChannels, RF_IF_TO_DIGITIZER) 
    {
      AddConstraint(RF_IF_TO_DIGITIZER);
	  AddConstraint(RF_IF_EXTERNAL);
	  AddConstraint(RF_IF_TO_ANALOG_MONITOR);
    }
};


/*********************************************************************
 * UTL_RFNH_PR_IF_OUTPUT_SETUP
 ***********************************************************************/
class UTL_RFNH_PR_IF_OUTPUT_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_RFNH_PR_IF_OUTPUT_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_STRUCT_PINML (property_id, description)
    {
    }

    // validate
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;

    // validate (hardware type)
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
      
    // write
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

/*********************************************************************
 * UTL_RFNH_PR_DUT_CLK_SETUP
 ***********************************************************************/
class UTL_RFNH_PR_DUT_CLK_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_RFNH_PR_DUT_CLK_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_STRUCT_PINML (property_id, description)
    {
    }

    // validate
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;

    // validate (hardware type)
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
      
    // write
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

/*********************************************************************
 * UTL_RFNH_PR_PHASE_NOISE_OPTIMIZATION
 ***********************************************************************/
class UTL_RFNH_PR_PHASE_NOISE_OPTIMIZATION : public UTL_PROPERTY_ENUM_PM1D<RF_PHASE_NOISE_OPTIMIZATION_MODE>
{
  public:

    // constructor
    UTL_RFNH_PR_PHASE_NOISE_OPTIMIZATION(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) : 
	UTL_PROPERTY_ENUM_PM1D<RF_PHASE_NOISE_OPTIMIZATION_MODE> (property_id, description, maxChannels, RF_PHASE_NOISE_BEST_WIDE_OFFSET)
    {
		AddConstraint(RF_PHASE_NOISE_BEST_CLOSE_IN);
		AddConstraint(RF_PHASE_NOISE_BEST_WIDE_OFFSET);
	}

    // write
    void Write(const utl_IPinML& pins, const RFPhaseNoiseOptimizationModeM1D& mode);
};

/*********************************************************************
 * UTL_RFNH_PR_IF_RESPONSE
 ***********************************************************************/
class UTL_RFNH_PR_IF_RESPONSE : public UTL_PROPERTY_FLOAT_PM1D
{
public:
  
  // constructor
  UTL_RFNH_PR_IF_RESPONSE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM1D (property_id, description, 8/*BOBRF32_PORTS*/, 0.0) 
  {
  }
  
  // get constraints
  void GetConstraints(double& mini, double& maxi) const
  {
    mini = -1e9; // TBD
    maxi = +1e9; // TBD
  }
};

/*********************************************************************
 * UTL_RFNH_PR_HARMONIC
 ***********************************************************************/
class UTL_RFNH_PR_HARMONIC : public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
  
  // constructor
  UTL_RFNH_PR_HARMONIC(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, maxChannels, 1)
  {
  }
  
  // get constraints
  void GetConstraints(unsigned int& mini, unsigned int& maxi) const
  {
    mini = 1;
    maxi = 16; // TBD
  }
};


/*********************************************************************
 * UTL_RFNH_PR_INVALID_MEASURE_VALUE
 ***********************************************************************/
class UTL_RFNH_PR_INVALID_MEASURE_VALUE : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RFNH_PR_INVALID_MEASURE_VALUE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
    {
    }
    
    // write
    void Write(const utl_IPinML& pins, const FloatM1D& values);
};
/*********************************************************************
 * UTL_RFNH_PR_LO_OFFSET
 ***********************************************************************/
class UTL_RFNH_PR_LO_OFFSET : public UTL_PROPERTY_FLOAT_PM1D
{
public:

  // constructor
  UTL_RFNH_PR_LO_OFFSET(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
  {
  }
  
  // get constraints
  void GetConstraints(double& mini, double& maxi) const
  {
    mini = (RFNHIsDiag ? -1e9 : -200e6);
    maxi = (RFNHIsDiag ?  1e9 :  200e6);
  }
};
/*********************************************************************
 * UTL_RFNH_PR_LOOPS
 ***********************************************************************/
class UTL_RFNH_PR_LOOPS : public UTL_PROPERTY_UNSIGNED_PM1D
{
public:

  // constructor
  UTL_RFNH_PR_LOOPS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, maxChannels, 1)
  {
  }
  
  // get constraints
  void GetConstraints(unsigned int& mini, unsigned int& maxi) const
  {
    mini = 1;
    maxi = 16*1024*1024;
  }
};
/*********************************************************************
 * UTL_RFNH_PR_LOW_SAMPLING
 ***********************************************************************/
class UTL_RFNH_PR_LOW_SAMPLING : public UTL_PROPERTY_BOOL_PM1D
{
  public:

    // constructor
    UTL_RFNH_PR_LOW_SAMPLING(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) : UTL_PROPERTY_BOOL_PM1D (property_id, description, maxChannels, false)
    {
    }
};
/*********************************************************************
 * UTL_RFNH_PR_MEASURE_FREQUENC
 ***********************************************************************/
class UTL_RFNH_PR_MEASURE_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
{
public:
  
  // constructor
  UTL_RFNH_PR_MEASURE_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
  {
  }
  
   // validate
   bool Validate (const utl_IPinML& pins, const FloatM1D& value) const;
   bool Validate (int& hw_type, const FloatM value) const;
  
  // get constraints
  void GetConstraints(double& mini, double& maxi) const
  {
    mini = 10.0e6;
    maxi = 8.0e9;
  }
};
/*********************************************************************
 * UTL_RFNH_PR_MEASURE_LEVEL_OFFSET
 ***********************************************************************/
class UTL_RFNH_PR_MEASURE_LEVEL_OFFSET : public UTL_PROPERTY_FLOAT_PM1D
{
public:

  // constructor
  UTL_RFNH_PR_MEASURE_LEVEL_OFFSET(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
  {
  }
  
  // get constraints
  void GetConstraints(double& mini, double& maxi) const
  {
    mini = -70.0;
    maxi = 30.0;
  }
};
/*********************************************************************
 * UTL_RFNH_PR_MEASURE_MODE
 ***********************************************************************/
class UTL_RFNH_PR_MEASURE_MODE : public UTL_PROPERTY_ENUM_PM1D<RF_MEASURE_MODE>
{
  public:

    // constructor
    UTL_RFNH_PR_MEASURE_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_ENUM_PM1D<RF_MEASURE_MODE> (property_id, description, maxChannels, RF_SCALAR)
    {
      AddConstraint(RF_SCALAR);
      AddConstraint(RF_LOOPBACK); 
    }
};
/*********************************************************************
 * UTL_RFNH_PR_NOMINAL_CAL_FACT
 ***********************************************************************/
class UTL_RFNH_PR_NOMINAL_CAL_FACTOR : public UTL_PROPERTY_ENUM_S<RF_NOMINAL_CAL_FACTOR>
{
  public:

    // constructor
    UTL_RFNH_PR_NOMINAL_CAL_FACTOR(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_ENUM_S<RF_NOMINAL_CAL_FACTOR> (property_id, description, RF_NOMINAL_CAL_FACTOR_NONE) 
    {
    }
};
/*********************************************************************
 * UTL_RFNH_PR_OCCUPIED_BANDWIDTH
 ***********************************************************************/
class UTL_RFNH_PR_OCCUPIED_BANDWIDTH : public UTL_PROPERTY_FLOAT_PM1D
{
public:

  // constructor
  UTL_RFNH_PR_OCCUPIED_BANDWIDTH(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
  {
  }
  
  // get constraints
  void GetConstraints(double& mini, double& maxi) const
  {
    mini = 0.0;
    maxi = 200e6;
  }
};
/*********************************************************************
 * UTL_RFNH_PR_PATH_MODE
 ***********************************************************************/
class UTL_RFNH_PR_PATH_MODE : public UTL_PROPERTY_ENUM_PM1D<RF_PATH_MODE>
{
  public:

    // constructor
    UTL_RFNH_PR_PATH_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_ENUM_PM1D<RF_PATH_MODE> (property_id, description, maxChannels, RF_PATH_NORMAL)
    {
      AddConstraint(RF_PATH_NORMAL);
      AddConstraint(RF_PATH_LOCKED);
    }
};
/*********************************************************************
 * UTL_RFNH_PR_POWER
 ***********************************************************************/
class UTL_RFNH_PR_POWER : public UTL_PROPERTY_FLOAT_PM1D
{
public:
  
  // constructor
  UTL_RFNH_PR_POWER(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
  {
  }
  
  // get constraints
  void GetConstraints(double& mini, double& maxi) const
  {
    mini = -174.0;
    maxi = 20.0;
  }
};
/*********************************************************************
 * UTL_RFNH_PR_PRECISION
 ***********************************************************************/
class UTL_RFNH_PR_PRECISION : public UTL_PROPERTY_ENUM_PM1D<RF_PRECISION>
{
  public:

    // constructor
    UTL_RFNH_PR_PRECISION(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_ENUM_PM1D<RF_PRECISION> (property_id, description, maxChannels, RF_HIGH_PRECISION)
    {
      AddConstraint(RF_HIGH_PRECISION);
      AddConstraint(RF_LOW_PRECISION);
    }
};
/*********************************************************************
 * UTL_RFNH_PR_QUIET_MODE
 ***********************************************************************/
class UTL_RFNH_PR_QUIET_MODE : public UTL_PROPERTY_BOOL_S
{
  public:

    // constructor
    UTL_RFNH_PR_QUIET_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_BOOL_S (property_id, description, false) 
    {
    }
    void Write(const BoolS& QuietMode);
};
/*********************************************************************
 * UTL_RFNH_PR_RECEIVE_PATH
 ***********************************************************************/
class UTL_RFNH_PR_RECEIVE_PATH : public UTL_PROPERTY_ENUM_PM1D<RF_RCV_PATH>
{
  public:

    // constructor
    UTL_RFNH_PR_RECEIVE_PATH(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) : UTL_PROPERTY_ENUM_PM1D<RF_RCV_PATH>(property_id, description, maxChannels, RF_RCV_PATH_UNKNOWN)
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
/*********************************************************************
 * UTL_RFNH_PR_RESOLUTION_BANDWIDT
 ***********************************************************************/
class UTL_RFNH_PR_RESOLUTION_BANDWIDTH : public UTL_PROPERTY_FLOAT_PM1D
{
public:
  
  // constructor
  UTL_RFNH_PR_RESOLUTION_BANDWIDTH(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
  {
  }
  
  // get constraints
  void GetConstraints(double& mini, double& maxi) const
  {
    mini = 0.0;
    maxi = 100e3;
  }
};
/*********************************************************************
 * UTL_RFNH_PR_RF_GAIN
 ***********************************************************************/
class UTL_RFNH_PR_RF_GAIN : public UTL_PROPERTY_FLOAT_PM1D
{
public:

  // constructor
  UTL_RFNH_PR_RF_GAIN(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
  {
  }
  
  // get constraints
  void GetConstraints(double& mini, double& maxi) const
  {
    mini = -64.0;
    maxi = 64.0;
  }
};


/*********************************************************************
 * UTL_RFNH_PR_RF_CALFACTOR
 ***********************************************************************/
class UTL_RFNH_PR_RF_CALFACTOR : public UTL_PROPERTY_FLOAT_PM1D
{
public:

  // constructor
  UTL_RFNH_PR_RF_CALFACTOR(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
  {
  }
  
  // get constraints
  void GetConstraints(double& mini, double& maxi) const
  {
    mini = -64.0;
    maxi = 64.0;
  }
};

/*********************************************************************
 * UTL_RFNH_PR_SAMPLE_RATE
 ***********************************************************************/
class UTL_RFNH_PR_SAMPLE_RATE : public UTL_PROPERTY_FLOAT_PM1D
{
public:

  // constructor
  UTL_RFNH_PR_SAMPLE_RATE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
  {
  }
  
  // get constraints
  void GetConstraints(double& mini, double& maxi) const
  {
    mini = 763.0;
    maxi = 525e6;
  }
};
/*********************************************************************
 * UTL_RFNH_PR_SAMPLES
 ***********************************************************************/
class UTL_RFNH_PR_SAMPLES : public UTL_PROPERTY_UNSIGNED_PM1D
{
public:

  // constructor
  UTL_RFNH_PR_SAMPLES(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, maxChannels, 1)
  {
  }
  
  // get constraints
  void GetConstraints(unsigned int& mini, unsigned int& maxi) const
  {
    mini = 1;
    maxi = 16*1024*1024;
  }
};
/*********************************************************************
 * UTL_RFNH_PR_SELECT_MEASURE
 ***********************************************************************/
class UTL_RFNH_PR_SELECT_MEASURE : public UTL_PROPERTY_STRING_S
{
  public:

    // constructor
    UTL_RFNH_PR_SELECT_MEASURE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRING_S (property_id, description, "__RFNH") 
    {
    }

    // write
  void Write(const StringS& value);

};
/*********************************************************************
 * UTL_RFNH_PR_SEQUENCE_MOD
 ***********************************************************************/
class UTL_RFNH_PR_SEQUENCE_MODE : public UTL_PROPERTY_ENUM_PM1D<RF_SEQUENCE_MODE>
{
  public:

    // constructor
    UTL_RFNH_PR_SEQUENCE_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_ENUM_PM1D<RF_SEQUENCE_MODE> (property_id, description, maxChannels, RF_SEQUENCE_INTERNAL)
    {
      AddConstraint(RF_SEQUENCE_INTERNAL);
      AddConstraint(RF_SEQUENCE_USER);
    }
};
/*********************************************************************
 * UTL_RFNH_PR_SLICE_SAMPLES
 ***********************************************************************/
class UTL_RFNH_PR_SLICE_SAMPLES : public UTL_PROPERTY_UNSIGNED_PM1D
{
public:

  // constructor
  UTL_RFNH_PR_SLICE_SAMPLES(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, maxChannels, 1)
  {
  }
  
  // get constraints
  void GetConstraints(unsigned int& mini, unsigned int& maxi) const
  {
    mini = 1;
    maxi = 16*1024*1024; // TBD
  }
};

/*********************************************************************
 * UTL_RFNH_PR_SOURCE_PATH
 ***********************************************************************/
class UTL_RFNH_PR_SOURCE_PATH : public UTL_PROPERTY_ENUM_PM1D<RFNH_SOURCE_PATH>
{
  public:

    // constructor
    UTL_RFNH_PR_SOURCE_PATH(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_ENUM_PM1D<RFNH_SOURCE_PATH>(property_id, description, maxChannels, SRC_PATH_UNKNOWN)
    {
      AddConstraint(SRC_THRU_THRU);
      AddConstraint(SRC_GAIN_THRU);
      AddConstraint(SRC_THRU_GAIN_LF);
      AddConstraint(SRC_THRU_GAIN_HF);
      AddConstraint(SRC_GAIN_GAIN_LF);
      AddConstraint(SRC_GAIN_GAIN_HF);
      AddConstraint(SRC_ISOL);
      AddConstraint(SRC_PATH_UNKNOWN);
    }
};

/*********************************************************************
 * UTL_RFNH_PR_TIMEOUT
 ***********************************************************************/
class UTL_RFNH_PR_TIMEOUT : public UTL_PROPERTY_FLOAT_S
{
public:

  // constructor
  UTL_RFNH_PR_TIMEOUT(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_S (property_id, description, 1.0) 
  {
  }
  
  // get constraints
  void GetConstraints(double& mini, double& maxi) const
  {
    mini = 0.0; // TBD
    maxi = 10.0; // TBD
  }
};
/*********************************************************************
 * UTL_RFNH_PR_PREPARE
 ***********************************************************************/
class UTL_RFNH_PR_PREPARE : public UTL_PROPERTY_INT
{
  public:

    // constructor
    UTL_RFNH_PR_PREPARE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_INT (property_id, description) 
    {
    }

    // write
    void Write(const int& value);
};
/*********************************************************************
 * UTL_RFNH_PR_START
 ***********************************************************************/
class UTL_RFNH_PR_START : public UTL_PROPERTY_INT_PINML
{
  public:

    // constructor
    UTL_RFNH_PR_START(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_INT_PINML (property_id, description) 
    {
    }

    // write
  void Write(const utl_IPinML& pins, const int& value){}
};

/*********************************************************************
 *UTL_RFNH_PR_TIME_DOMAIN_READ_DATA
 ***********************************************************************/
class UTL_RFNH_PR_TIME_DOMAIN_READ_DATA : public UTL_PROPERTY_STRUCT_PINML
{
public:

  // constructor
  UTL_RFNH_PR_TIME_DOMAIN_READ_DATA(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) 
  {
  }

  // validate
  bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
  // validate (hardware type)
  bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
  // write
  void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

  // requested offset
  UnsignedM m_offset;

  // requested samples
  unsigned int m_samples;
  
  // data mode
  RF_DATA_MODE m_data_mode;

  IntS m_scale_factor;
       
  BoolS m_integer_data;
};
/*********************************************************************
 * UTL_RFNH_PR_TIME_DOMAIN_READ  Unsigned
 ***********************************************************************/
class UTL_RFNH_PR_INTEGER_TIME_DOMAIN_READ : public UTL_PROPERTY_INT_PM2D
{

public:

  // constructor
  UTL_RFNH_PR_INTEGER_TIME_DOMAIN_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_INT_PM2D(property_id, description) 
  {
  }
  // read
  void Read (const utl_IPinML& pins, IntM2D& value);
  void Read (const PinM& pin, UTL_DSP_WAVEFORM* waveform, const UnsignedM& offset, const unsigned int size, 
	     IntM2D& data, const short pin_index);

  IntM2D m_td_data;
};
/*********************************************************************
 * UTL_RFNH_PR_TIME_DOMAIN_READ
 ***********************************************************************/
class UTL_RFNH_PR_TIME_DOMAIN_READ : public UTL_PROPERTY_FLOAT_PM2D
{
public:

  // constructor
  UTL_RFNH_PR_TIME_DOMAIN_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM2D(property_id, description) 
  {
  }

  // read
  void Read (const utl_IPinML& pins, FloatM2D& value);
 
  // read data into SV and returns internal pointer
  double* Read (UTL_DSP_WAVEFORM* waveform, const unsigned short slot, const unsigned short chan, const unsigned int  offset, 
		const unsigned int samples, FloatS1DRef data, const bool dump = true);
  
  
  // perform calibration on raw data
  void Calibrate(const RF_PORT port, const UTL_DSP_WAVEFORM* wave, const double rate, const unsigned int size, const bool complex, 
		 const unsigned short dig, double* data, const bool dump = true);

  void Read (const PinM& pin, UTL_DSP_WAVEFORM* waveform, const UnsignedM& offset, const unsigned int size, 
	     FloatM2D& data, const short pin_index);
  
  // storage for temporary time domain data		
  FloatM2D m_td_data;

};
/*********************************************************************
 * UTL_RFNH_PR_MEASURE_SETUP
 ***********************************************************************/
class UTL_RFNH_PR_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_RFNH_PR_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
    }

    // validate
  bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;

    // validate (hardware type)
  bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;

    // write
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

/******************************************************************
 * UTL_RFNH_PR_USER_MEASURE_READ
 *******************************************************************/
class UTL_RFNH_PR_USER_MEASURE_READ : public UTL_PROPERTY_FLOAT_PM2D
{
  public:

    // constructor
    UTL_RFNH_PR_USER_MEASURE_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM2D(property_id, description) 
    {
    }

    // read
  void Read (const utl_IPinML& pins, FloatM2D& value);

  FloatM2D m_td_data;
};

/*********************************************************
 * UTL_RFNH_PR_USER_MEASURE_READ_DATA
 **************************************************************/
class UTL_RFNH_PR_USER_MEASURE_READ_DATA : public UTL_PROPERTY_STRUCT_PINML
{
public:

  // constructor
  UTL_RFNH_PR_USER_MEASURE_READ_DATA(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) 
  {
  }
  
  // validate
  bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
  
  // validate (hardware type)
  bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
  
  // write
  void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
  {
    // get reference to struct
    const UTL_RF_USER_MEASURE_READ_STRUCT& st = (const UTL_RF_USER_MEASURE_READ_STRUCT&) value;
    
    // save frequencies and bandwidths
    m_bandwidths = st.Bandwidths;
    m_frequencies = st.Frequencies;
    
  }
  
  // temporary storage
  FloatS1D m_bandwidths;
  FloatS1D m_frequencies;
};
/***********************************************
 * UTL_RFNH_PR_USER_MEASURE_SETUP
 ***********************************************/
class UTL_RFNH_PR_USER_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
public:

  // constructor
  UTL_RFNH_PR_USER_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) 
  {
  }
  
  // validate
  bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const ;
  
  // validate (hardware type)
  bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const ;
  
  // write
  void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
  
  // setup
  RFNH_RECV_GAIN Setup (const RF_PORT port, const RF_MEASURE_MODE mode, const double level, const double frequency, const unsigned short harmonic, 
			const double offset, const short dig, const RF_FILTER_TYPE filter_type = RF_FILTER_BAND_PASS, 
			const double filter_frequency = 1e6, const RF_PERFORMANCE performance = RF_PERFORMANCE_HIGH_LINEARITY, 
			const RF_IF_PATH if_path = RF_IF_PATH_AUTO);
  
  RFNH_RECV_GAIN Setup (const RF_PORT port, const RF_MEASURE_MODE mode, const double frequency, const unsigned short harmonic, 
			const double offset, const short dig, const RF_PATH RFpath, const double RXDSA, const double IFDSA, const RF_FILTER_TYPE filter_type = RF_FILTER_BAND_PASS, 
			const double filter_frequency = 1e6, const RF_PERFORMANCE performance = RF_PERFORMANCE_HIGH_LINEARITY, 
			const RF_IF_PATH if_path = RF_IF_PATH_AUTO);  
};

/***************************************************************
 * UTL_RFNH_PR_FREQUENCY_DOMAIN_READ
 **************************************************************/
class UTL_RFNH_PR_FREQUENCY_DOMAIN_READ : public UTL_PROPERTY_FLOAT_PM2D
{
  public:

    // constructor
    UTL_RFNH_PR_FREQUENCY_DOMAIN_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_FLOAT_PM2D(property_id, description) 
    {
			for (RF_PORT port = RF_PORT_FIRST ; port <= RF_PORT_LAST ; ++port)
				m_fft[port-RF_PORT_FIRST] = NULL;
    }

    // read
    void Read (const utl_IPinML& pins, FloatM2D& value);

		// storage for power averaging fft
		double* m_fft[RF_PORT_LAST];
};
/***************************************************************
 * UTL_RFNH_PR_FREQUENCY_DOMAIN_READ_DATA
 ***************************************************************/
class UTL_RFNH_PR_FREQUENCY_DOMAIN_READ_DATA : public UTL_PROPERTY_STRUCT_PINML
{
public:

  // constructor
  UTL_RFNH_PR_FREQUENCY_DOMAIN_READ_DATA(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :  UTL_PROPERTY_STRUCT_PINML(property_id, description) 
  {
    m_fft_type = RF_LOG_DBM;
    m_data_mode = RF_DATA_RAW;
  }

  // validate
  bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const{
    // get reference to struct
    const UTL_RF_FREQUENCY_DOMAIN_STRUCT& st = (const UTL_RF_FREQUENCY_DOMAIN_STRUCT&) value;
    
    // otherwise return valid
    return true;
  }

  // validate (hardware type)
  bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const{
    // get reference to struct
    const UTL_RF_FREQUENCY_DOMAIN_STRUCT& st = (const UTL_RF_FREQUENCY_DOMAIN_STRUCT&) value;

    // otherwise return valid
    return true;
  }
    // write
  void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value){
    // get reference to struct
    const UTL_RF_FREQUENCY_DOMAIN_STRUCT& st =(const UTL_RF_FREQUENCY_DOMAIN_STRUCT&) value;

    // save frequency domain mode and data mode
    m_fft_type = st.Mode;
    m_data_mode = st.DataMode;
  }

		// storage for data types
		RF_FREQUENCY_DOMAIN_MODE m_fft_type;
		RF_DATA_MODE m_data_mode;
};

/**************************************************************
 * UTL_RFNH_PR_SYNC_MODE
 **************************************************************/
class UTL_RFNH_PR_SYNC_MODE : public UTL_PROPERTY_ENUM_S<RF_SYNC_MODE>
{
  public:

    // constructor
    UTL_RFNH_PR_SYNC_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_ENUM_S<RF_SYNC_MODE> (property_id, description, RF_SYNC_MODE_SYNCHRONOUS) 
    {
			AddConstraint(RF_SYNC_MODE_SYNCHRONOUS);
			AddConstraint(RF_SYNC_MODE_ASYNCHRONOUS);
    }
};
/***************************************************
 * UTL_RFNH_PR_LO_FREQUENCY
 *     stores the LO generator frequency
 ****************************************************/
class UTL_RFNH_PR_LO_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RFNH_PR_LO_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
    {
    }

    // get constraints
    void GetConstraints(double& mini, double& maxi) const;

		// write
		void Write(const utl_IPinML& pins, const FloatM1D& frequency);
};
/********************************************************
 * UTL_RFNH_PR_MEASURE_START
 *********************************************************/
class UTL_RFNH_PR_MEASURE_START : public UTL_PROPERTY_INT_PINML
{
  public:

  // constructor
  UTL_RFNH_PR_MEASURE_START(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_INT_PINML(property_id, description) 
  {
  }
  
  // validate
  bool Validate (const utl_IPinML& pins, const int& value) const{return true;}//BOB what rf32 does
  
  // validate (hardware type)
  bool Validate (int hw_type, int pin_index, const int& value) const{return true;}//BOB what rf32 does
  
  // write
  void Write (const utl_IPinML& pins, const int& value);
  
  // start scalar measure
  void StartScalar(const utl_IPinML pins);

};
/************************************************
 * UTL_RFNH_PR_MEASURE_PERFORMANCE
 *       stores the measure performance mode
 ****************************************************/
class UTL_RFNH_PR_MEASURE_PERFORMANCE : public UTL_PROPERTY_ENUM_S<RF_PERFORMANCE>
{
  public:

  // constructor
  UTL_RFNH_PR_MEASURE_PERFORMANCE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_ENUM_S<RF_PERFORMANCE> (property_id, description, RF_PERFORMANCE_HIGH_LINEARITY) 
    {
      AddConstraint(RF_PERFORMANCE_HIGH_LINEARITY);
      AddConstraint(RF_PERFORMANCE_HIGH_SNR);
    }
};

/********************************************************
 * UTL_RFNH_PR_MEASURE_READ
 *********************************************************/
class UTL_RFNH_PR_MEASURE_READ : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RFNH_PR_MEASURE_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D(property_id, description, maxChannels, -200.0)
    {
    }

    // read
    void Read (const utl_IPinML& pins, FloatM1D& value);
};

/***************************************************
 * UTL_RFNH_PR_DRIVER Temporary way to control driver in apps test program
 **************************************************/
class UTL_RFNH_PR_DRIVER : public UTL_PROPERTY_STRUCT
{
public:

  UTL_RFNH_PR_DRIVER(UTL_RF_PR  id, UTL_PROPERTY_DESCRIPTION description):
    UTL_PROPERTY_STRUCT(id, description) 
  { }

private:
  void WriteStatus(void);
  void WriteHelp(void);
public:
  void Write(const UTL_GENERIC_STRUCT& value);

};
/****************************************************************
 * UTL_RFNH_PR_NH_DSP_CALFACTOR_DATA 
 *    The Nighthawk system only has one cal file. It is read by the RFNH driver.
 *    This property is used by the AWGNH/DIGNH to retieve their respective 
 *    calfactors from the RFNH driver
 **************************************************************/
class UTL_RFNH_PR_NH_DSP_CALFACTOR_DATA :  public UTL_PROPERTY_STRUCT
{
public:
  UTL_RFNH_PR_NH_DSP_CALFACTOR_DATA(UTL_RF_PR id, UTL_PROPERTY_DESCRIPTION description):
    UTL_PROPERTY_STRUCT(id, description) 
  {
  }
  void Write(const UTL_GENERIC_STRUCT &value);
};


 // ---------------------------------------------------
 //  RFNH_NIGHTHAWK_UTIL
 // ---------------------------------------------------
class RFNH_NIGHTHAWK_UTIL
{
public:
  
 static std::string  ReadModuleInfoLegacy(unsigned modType, unsigned slot, 
                      std::string& partNum, std::string& serialNum, std::string& rev);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UNUSED S-TYPE Properties
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 

/*********************************************************************
 * UTL_RFNh_PR_MODIFY_CAL_FILE
 ***********************************************************************/
class UTL_RFNH_PR_MODIFY_CAL_FILE : public UTL_PROPERTY_STRUCT
{
public:
    // constructor
    UTL_RFNH_PR_MODIFY_CAL_FILE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_STRUCT(property_id, description){}
    // validate
    bool Validate (const UTL_GENERIC_STRUCT& value) const{ return true;}

    // validate (hardware type)
    bool Validate (int hw_type, const UTL_GENERIC_STRUCT& value) const{return true;
    }

    // write
    void Write (const UTL_GENERIC_STRUCT& value){}

};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFNH_PR_TERMINATION
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RFNH_PR_TERMINATION : public UTL_PROPERTY_INT_PINML
{
  public:

    // constructor
    UTL_RFNH_PR_TERMINATION(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_INT_PINML(property_id, description) 
    {
    }

    // write
    void Write (const utl_IPinML& pins, const int& value);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFNH_PR_TO_DSP_GAIN_OFFSET
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RFNH_PR_TO_DSP_GAIN_OFFSET : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_RFNH_PR_TO_DSP_GAIN_OFFSET(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
    }

    // validate
    bool Validate (const utl_IPinML& pins1, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;

    // write
    void Write (const utl_IPinML& pins1, const UTL_GENERIC_STRUCT& value);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFNH_PR_READ_CALFACTORS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RFNH_PR_READ_CALFACTORS : public UTL_PROPERTY_STRUCT_PINML
{
	public:

		// constructor
		UTL_RFNH_PR_READ_CALFACTORS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT_PINML(property_id, description) 
		{
		}

		// write
		void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

		// frequency and bandwidth
		FloatM1D m_frequencies;
		FloatM1D m_bandwidths;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFNH_PR_READ_IF_CALFACTORS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RFNH_PR_READ_IF_CALFACTORS : public UTL_PROPERTY_FLOAT_PM1D
{
	public:

		// constructor
		UTL_RFNH_PR_READ_IF_CALFACTORS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) : UTL_PROPERTY_FLOAT_PM1D(property_id, description, maxChannels, 0.0) 
		{
		}

		// read
        void Read(const utl_IPinML& pins, FloatM1D& results);
        IfResponse*/*double*/ Get(unsigned short slot, RF_PORT port, double RfFreq/*, double ifFreq*/);
};
#ifdef BOB_GDT
/************************************************************
 * UTL_RFNH_PR_GDT_HOOK
 *************************************************************/
class UTL_RFNH_PR_SRC_GDT_HOOK :public UTL_PROPERTY_STRUCT
{
public:
    // constructor
    UTL_RFNH_PR_SRC_GDT_HOOK(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_STRUCT(property_id, description){}

  void Write (const UTL_GENERIC_STRUCT& value);
  //  {
  //printf("Hello world from Capt'n Hook\n");
  //}
};
#endif
