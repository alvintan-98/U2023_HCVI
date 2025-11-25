//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf32_generator.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2009-11-07 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef RF32_GENERATOR_H
#define RF32_GENERATOR_H

#include "../diag/RFDiag.h"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// C++
#include <string>
using std::string;



//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PROPERTIES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// generator models
enum RF32_GEN_MODEL
{
  RF32_GEN_MODEL_SGS100A_6G_ATN_MOD,
  RF32_GEN_MODEL_SGS100A_12G,
  RF32_GEN_MODEL_SGS100A_12G_ATN,
  RF32_GEN_MODEL_SGS100A_20G,
  RF32_GEN_MODEL_SGS100A_20G_ATN_MOD,
  RF32_GEN_MODEL_SGT100A_6G_ATN_MOD,
  RF32_GEN_MODEL_NUM
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLASS RF32_GEN
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class RF32_GEN
{
  public:

		// constructor
    RF32_GEN(const RF32_GEN_MODEL model, const unsigned int address, const unsigned int serial, const double min_level, const double max_level, const double min_frequency, 
						 const double max_frequency, const double min_frequency_modulation, const bool pcie = true) : 
						 m_model(model), m_address(address), m_serial(serial), m_min_level(min_level), m_max_level(max_level), m_min_frequency(min_frequency), m_max_frequency(max_frequency), 
						 m_min_frequency_modulation(min_frequency_modulation), m_modulation(false), m_pcie(pcie)
    {
    }

    virtual ~RF32_GEN() {}

    // initialize the generator
    virtual void Initialize(const bool full = true, double input_ref = 10e6, double output_ref = 10e6);

		// read response
		virtual string ReadResponse() { return string(""); }

    // send command
    virtual bool SendCommand(const UTL::RF_GENERATOR_COMMAND command, const double data1 = -1e-20, const double data2 = -1e-20, const bool fast_sync = true) { return false; }

    // send command (string version)
    virtual bool SendCommand(const string command) { return false; }
		// set generator frequency in Hz and level in dB
		virtual bool SetFrequencyAndLevel(const double frequency, const double level, const bool fast_sync = true);

		// set modulation mode on or off
		virtual bool SetModulation(const bool modulation);

    // constraints                                          											
    double GetMinLevel() 																	{ return m_min_level; }
    double GetMaxLevel() 																	{ return m_max_level; }
    double GetMinFrequency(const bool modulation = false) { return modulation ? m_min_frequency_modulation : m_min_frequency; }
    double GetMaxFrequency() 															{ return m_max_frequency; }
											
    // modulation capability                                											
    bool CanModulate() 																		{ return m_min_frequency_modulation > 0.0; }
											
		// gets and sets											
		void Frequency(double frequency)											{ m_frequency = frequency; }
		double Frequency( void ) 															{ return m_frequency; }
		void Level(double level)															{ m_level = level; }
		double Level( void ) 																	{ return m_level; }
		void Modulation(bool modulation)											{ m_modulation = modulation; }
		bool   Modulation() 																	{ return m_modulation; }
		void Result(string result)														{ m_result = result; }
		string Result()																				{ return m_result; }
		unsigned int Address()																{ return m_address; }
		unsigned int Serial()																{ return m_serial; }
		bool PCIe()																						{ return m_pcie; }
        void SetExternalRefFrequencies(double inputRefFreq, double outputRefFreq);

  private:

    // model
    RF32_GEN_MODEL m_model;

    // address
    unsigned int m_address;

		// serial number
		unsigned int m_serial;

		// bus
		bool m_pcie;

		// result string
		string m_result;

    // constraints
    double m_min_level;
    double m_max_level;
    double m_min_frequency;
    double m_max_frequency;
    double m_min_frequency_modulation;

    // for GDT
    double m_frequency;
    double m_level;
    bool   m_modulation;
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLASS RF32_GEN_SGS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class RF32_GEN_SGS : public RF32_GEN
{
  public:

    RF32_GEN_SGS(const RF32_GEN_MODEL model, const unsigned int address, const unsigned int serial, const double min_level, const double max_level, const double min_frequency, 
								 const double max_frequency, const double min_frequency_modulation, const bool pcie = true) : 
		RF32_GEN(model, address, serial, min_level, max_level, min_frequency, max_frequency, min_frequency_modulation, pcie)
    {
    }

    ~RF32_GEN_SGS();

		bool SendCommand(const UTL::RF_GENERATOR_COMMAND command, const double data1 = -1e-20, const double data2 = -1e-20, const bool fast_sync = true);
		bool SendCommand(const string command);
		string ReadResponse();
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLASS RF32_GEN_SGS100A_6G_ATN_MOD
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class RF32_GEN_SGS100A_6G_ATN_MOD : public RF32_GEN_SGS
{
  public:

    RF32_GEN_SGS100A_6G_ATN_MOD(const unsigned int address, const unsigned int serial = 0) : RF32_GEN_SGS(RF32_GEN_MODEL_SGS100A_6G_ATN_MOD, address, serial, -120.0, +25.0, 1e6, 6e9, 80e6)
    {
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLASS RF32_GEN_SGS100A_12G
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class RF32_GEN_SGS100A_12G : public RF32_GEN_SGS
{
  public:

    RF32_GEN_SGS100A_12G(const unsigned int address, const unsigned int serial = 0) : RF32_GEN_SGS(RF32_GEN_MODEL_SGS100A_12G, address, serial, -20.0, +25.0, 1e6, 12.75e9, 0.0)
    {
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLASS RF32_GEN_SGS100A_12G_ATN
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class RF32_GEN_SGS100A_12G_ATN : public RF32_GEN_SGS
{
  public:

    RF32_GEN_SGS100A_12G_ATN(const unsigned int address, const unsigned int serial = 0) : RF32_GEN_SGS(RF32_GEN_MODEL_SGS100A_12G_ATN, address, serial, -120.0, +25.0, 1e6, 12.75e9, 0.0)
    {
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLASS RF32_GEN_SGS100A_20G
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class RF32_GEN_SGS100A_20G : public RF32_GEN_SGS
{
  public:

    RF32_GEN_SGS100A_20G(const unsigned int address, const unsigned int serial = 0);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLASS RF32_GEN_SGS100A_20G_ATN_MOD
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class RF32_GEN_SGS100A_20G_ATN_MOD : public RF32_GEN_SGS
{
  public:

    RF32_GEN_SGS100A_20G_ATN_MOD(const unsigned long address, const unsigned long serial = 0) : RF32_GEN_SGS(RF32_GEN_MODEL_SGS100A_20G_ATN_MOD, address, serial, -20.0, +25.0, 1e6, 20e9, 80e6)
    {
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLASS RF32_GEN_SGT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class RF32_GEN_SGT : public RF32_GEN
{
  public:

    RF32_GEN_SGT(const RF32_GEN_MODEL model, const unsigned int address, const unsigned int serial, const double min_level, const double max_level, const double min_frequency, 
								 const double max_frequency, const double min_frequency_modulation) : 
		RF32_GEN(model, address, serial, min_level, max_level, min_frequency, max_frequency, min_frequency_modulation)
    {
    }

		bool SendCommand(const UTL::RF_GENERATOR_COMMAND command, const double data1 = -1e-20, const double data2 = -1e-20, const bool fast_sync = true);
		bool SendCommand(const string command);
		string ReadResponse();
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLASS RF32_GEN_SGT100A_6G_ATN_MOD
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class RF32_GEN_SGT100A_6G_ATN_MOD : public RF32_GEN_SGT
{
  public:

    RF32_GEN_SGT100A_6G_ATN_MOD(const unsigned int address, const unsigned int serial = 0) : RF32_GEN_SGT(RF32_GEN_MODEL_SGT100A_6G_ATN_MOD, address, serial, -120.0, +25.0, 1e6, 6e9, 80e6)
    {
    }

};

#endif

