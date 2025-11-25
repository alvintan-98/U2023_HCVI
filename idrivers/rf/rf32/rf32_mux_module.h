//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf32_mux_module.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2010-06-22 jfulco 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef RF32_MUX_MODULE_H
#define RF32_MUX_MODULE_H

#include "../diag/RFDiag.h"
#include "rf32_module.h"

namespace UTL
{

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// class RF32_MUX_MODULE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class RF32_MUX_MODULE : public RF32_MODULE
{
  public:

    // constructor
    RF32_MUX_MODULE(LTXC::Xseries::RF_BrickModule&, RF_BRICK brick, RF_MODULE module);

    RF32_MODULE_TYPE GetType() { return RF32_MODULE_MUX; }

    // ---------- MODULE SETUP ------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    // initialize the entire module
    void reset(LTXC::Core::HWContext&, bool full = true);

    // setups both the input and output paths
    void Set(const RF_MUX_MODE mode, const double dsa_in, const RF_PORT port, const double dsa_out, const bool gain, const bool split = true);

    // setups the input path (input mode and dsas)
    void SetInput(const RF_MUX_MODE mode, const double dsa = 31.75);

    // setups the input path (input mode and dsas)
    void SetInput(const RF_MUX_MODE mode, const double steperr_dsa[], const double dsa = 31.75, const bool oddPort = true);    
    
    // sets the input dsas
    void SetInputDSA(const RF_MUX_MODE mode, const double dsa);

    // sets the input dsas
    void SetInputDSA(const RF_MUX_MODE mode, const double steperr_dsa[], const double dsa, const bool oddPort);
        
    
    // setups the output path of one or all ports (output dsa, gain stage and port termination)
    void SetOutput(const double dsa, const bool gain, const RF_PORT port = RF_PORT_ALL, const bool split = true);

    // setups the output path of individual ports (output dsa, gain stage and port termination)
    void SetOutput(const double dsa, const bool gain, const bool ports[]);
    
    // sets the output dsa of one or all ports to a single code
    void SetOutputDSA(const double dsa, const RF_PORT port = RF_PORT_ALL);

    // sets the output dsa of individual ports to a single code
    void SetOutputDSA(const double dsa, const bool ports[]);

    // sets the output dsa of individual ports to distinct codes
    void SetOutputDSA(const double dsas[]);
    
    // setups the output gain stage of one or all ports
    void SetOutputGain(const bool gain, const RF_PORT port = RF_PORT_ALL);
    
    // terminates one or all ports
    void ResetPort(const RF_PORT port = RF_PORT_ALL);


    // ---------- HARDWARE SETUP ----------------------------------------------------------------------------------------------------------------------------------------------------------------------

    // selects the input mode
    void SetInputMode(const RF_MUX_MODE mode);

    // turns on or off the output gain stage of one or more ports 
    void SetOutputGain(const bool gain, const bool ports[]);

    // terminates one or more ports
    void ResetPort(const bool ports[]);


    // ---------- CAL SUPPORT -------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    // reads dsa cal factors from flash
    bool ReadDSACalFactors();

    // reads dsa calfactor from memory
    double GetOutputDSACalFactor(const RF_PORT port, const bool gain, const double frequency);


    // ---------- DCV SUPPORT -------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    // flips an individual swicth
    void FlipSwitch(const RF_MUX_SWITCH switch_);

    // returns the reading (in volts, amps or celcius) of one the monitors
    double ReadMonitor(const RF_MUX_MONITOR monitor);

    // dump
    void dump(LTXC::Core::HWContext&, std::ostream&, const std::string &offs="");


  private:

    // local cache
    RF_MUX_MODE Mode;
    bool        Gain[4];
    bool        Terminated[4];

    // DSA cal factors
    double      DSACalFactor[2][4][160];
};

}

#endif
