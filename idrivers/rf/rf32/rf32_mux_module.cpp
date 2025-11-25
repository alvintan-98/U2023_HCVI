//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf32_mux_module.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2010-02-02 jfulco 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include "rf32_mux_module.h" // First include to assure can compile standalone.
#include "rf32.h"
#include <math.h>

using namespace LTXC;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFINITIONS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// register address
const unsigned short RF32_REG_MOD_DETECTOR  = 0x06;
const unsigned short RF32_REG_MUX_IN        = 0x0C;
const unsigned short RF32_REG_MUX_OUT_1     = 0x0D;
const unsigned short RF32_REG_MUX_OUT_2     = 0x0E;

// dsa not touch value
const double RF32_DSA_NOT_TOUCH = -1.0;

// register bit macros
#define RF32_BIT_OUTPUT_PORT(port)      ((1 - ((port - 1) % 2)) << 3)
#define RF32_BIT_PORT_ON(port)          (SET(4) << RF32_BIT_OUTPUT_PORT(port))
#define RF32_BIT_PORT_OFF(port)         (CLEAR(4) << RF32_BIT_OUTPUT_PORT(port))
#define RF32_BIT_GAIN_ON(port)          ((BIT(3) | BIT(2) | BIT(1) | BIT(0)) << RF32_BIT_OUTPUT_PORT(port))
#define RF32_BIT_GAIN_OFF(port)         (BIT(3) << RF32_BIT_OUTPUT_PORT(port))
#define RF32_BIT_GAIN_TERM(port)        ((BIT(3) | BIT(2)) << RF32_BIT_OUTPUT_PORT(port))

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REFERENCES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// delay manager object pointer
extern UTL_DELAY_MANAGER* RF32DM;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MUX_MODULE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MUX_MODULE::RF32_MUX_MODULE()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF32_MUX_MODULE::RF32_MUX_MODULE(Xseries::RF_BrickModule &cfgMod, RF_BRICK brick, RF_MODULE module) : 
    RF32_MODULE(cfgMod, brick, module), Mode(RF_MUX_INPUT_A)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_MUX_MODULE[%d%d]::RF32_MUX_MODULE(brick=%d, module=%d, index=%d)", 
                                  GetBrick(), GetModule(), GetBrick(), GetModule(), getModuleId());

  memset(DSACalFactor, 0, sizeof(DSACalFactor));
  memset(Gain,         0, sizeof(Gain));
  memset(Terminated,   0, sizeof(Terminated));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MODULE SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MUX_MODULE::Reset()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// initializes the entire module
// . initializes base module (common to both mux and port modules)
// . reads cal factors from flash (if power up)
// . isolates the inputs
// . sets all dsas to max attenuation
// . terminates all ports
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_MUX_MODULE::reset(Core::HWContext &hwc, bool full)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_MUX_MODULE[%d%d]::Reset(full=%c)", GetBrick(), GetModule(), full ? 'T' : 'F');

  // intialize base module
  RF32_MODULE::reset(hwc, full);

  // read dsa cal factors (only during load)
  if (full)
      if (!ReadDSACalFactors() && GetBrick() <= 2) {
          RF32_LOG("Invalid mux module calibration (brick=%d module=%d)\n", GetBrick(), GetModule());
          return;
      }

  // isolate input
  SetInput(RF_MUX_ISOLATED);

  // terminate all ports
  ResetPort();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MUX_MODULE::Set()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// setups both input and output paths
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_MUX_MODULE::Set(const RF_MUX_MODE mode, const double dsa_in, const RF_PORT port, const double dsa_out, const bool gain, const bool split)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_MUX_MODULE[%d%d]::Set(mode=%d, dsa_in=%f, port=%d, dsa_out=%f, gain=%d, split=%d)", GetBrick(), GetModule(), mode, dsa_in, port, dsa_out, gain, split);

  // set input
  SetInput(mode, dsa_in);

  // set output
  SetOutput(dsa_out, gain, port, split);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MUX_MODULE::SetInput()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// setups input path (input mode and dsas)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_MUX_MODULE::SetInput(const RF_MUX_MODE mode, const double dsa)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_MUX_MODULE[%d%d]::SetInput(mode=%d, dsa=%f)", GetBrick(), GetModule(), mode, dsa);

  // program input mode
  SetInputMode(mode);

  // program input dsa(s)
  SetInputDSA(mode, (mode == RF_MUX_INPUT_A || mode == RF_MUX_INPUT_B || mode == RF_MUX_2TONE ? dsa : 31.75));

  // max attenuation for other input if applicable
  if (mode == RF_MUX_INPUT_A || mode == RF_MUX_INPUT_B)
    SetInputDSA(mode == RF_MUX_INPUT_A ? RF_MUX_INPUT_B : RF_MUX_INPUT_A, 31.75);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MUX_MODULE::SetInput()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// setups input path (input mode and dsas)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_MUX_MODULE::SetInput(const RF_MUX_MODE mode, const double steperr_dsa[], const double dsa, const bool oddPort)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_MUX_MODULE[%d%d]::SetInput(mode=%d, dsa=%f)", GetBrick(), GetModule(), mode, dsa);

  // program input mode
  SetInputMode(mode);

  // program input dsa(s)
  SetInputDSA(mode, steperr_dsa, (mode == RF_MUX_INPUT_A || mode == RF_MUX_INPUT_B || mode == RF_MUX_2TONE ? dsa : 31.75), oddPort);

  // max attenuation for other input if applicable
  if (mode == RF_MUX_INPUT_A || mode == RF_MUX_INPUT_B)
    SetInputDSA(mode == RF_MUX_INPUT_A ? RF_MUX_INPUT_B : RF_MUX_INPUT_A, 31.75);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MUX_MODULE::SetInputDSA()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets the input dsas
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_MUX_MODULE::SetInputDSA(const RF_MUX_MODE mode, const double steperr_dsa[], const double dsa, const bool oddPort)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_MUX_MODULE[%d%d]::SetInputDSA(mode=%d, dsa=%f)", GetBrick(), GetModule(), mode, dsa);

  bool roundDSA = steperr_dsa[0] || steperr_dsa[0];

  if(mode == RF_MUX_2TONE)
  {
    if(oddPort)
    {
        SetDSA(RF32_BIT_DSA(5), dsa + steperr_dsa[0], roundDSA);
        SetDSA(RF32_BIT_DSA(6), dsa + steperr_dsa[1], roundDSA);
    }
    else
    {
        SetDSA(RF32_BIT_DSA(5), dsa + steperr_dsa[1], roundDSA);
        SetDSA(RF32_BIT_DSA(6), dsa + steperr_dsa[0], roundDSA);        
    }
  }
  else
  {
    // program input DSA5 and/or DSA6
    SetDSA((mode == RF_MUX_INPUT_A ? RF32_BIT_DSA(5) : (mode == RF_MUX_INPUT_B ? RF32_BIT_DSA(6) : RF32_BIT_DSA(5) | RF32_BIT_DSA(6))), mode == RF_MUX_INPUT_A ? dsa + steperr_dsa[0] : dsa + steperr_dsa[1], roundDSA);
  }

}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MUX_MODULE::SetInputDSA()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets the input dsas
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_MUX_MODULE::SetInputDSA(const RF_MUX_MODE mode, const double dsa)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_MUX_MODULE[%d%d]::SetInputDSA(mode=%d, dsa=%f)", GetBrick(), GetModule(), mode, dsa);

  // program input DSA5 and/or DSA6
  SetDSA((mode == RF_MUX_INPUT_A ? RF32_BIT_DSA(5) : (mode == RF_MUX_INPUT_B ? RF32_BIT_DSA(6) : RF32_BIT_DSA(5) | RF32_BIT_DSA(6))), dsa);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MUX_MODULE::SetOutput()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// setups the output path of one or all ports (output dsa, gain stage and port termination)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_MUX_MODULE::SetOutput(const double dsa, const bool gain, const RF_PORT port, const bool split)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_MUX_MODULE[%d%d]::SetOutput(dsa=%f, gain=%d, port=%d, split=%d)", GetBrick(), GetModule(), dsa, gain, port, split);

  // set output dsa(s)
  SetOutputDSA(dsa, port);

  // select output gain path(s)
  SetOutputGain(gain, port);

  // terminates other ports if not split mode
  if (!split && port != RF_PORT_ALL)
  {
    bool ports[] = { true, true, true, true };
    ports[port-1] = false;
    ResetPort(ports);
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MUX_MODULE::SetOutput()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// setups the output path of individual ports (output dsa, gain stage and port termination)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_MUX_MODULE::SetOutput(const double dsa, const bool gain, const bool ports[])
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_MUX_MODULE[%d%d]::SetOutput(dsa=%f, gain=%d, port=[%d,%d,%d,%d])", GetBrick(), GetModule(), dsa, gain, ports[0], ports[1], ports[2], ports[3]);

  // set output dsa(s)
  SetOutputDSA(dsa, ports);

  // select output gain path(s)
  SetOutputGain(gain, ports);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MUX_MODULE::SetOutputDSA()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets the output dsa of one or all ports to a single code
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_MUX_MODULE::SetOutputDSA(const double dsa, const RF_PORT port)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_MUX_MODULE[%d%d]::SetOutputDSA(dsa=%f, port=%d)", GetBrick(), GetModule(), dsa, port);

  // program output dsa(s)
  SetDSA(port != RF_PORT_ALL ? RF32_BIT_DSA(port) : RF32_BIT_DSA(1) | RF32_BIT_DSA(2) | RF32_BIT_DSA(3) | RF32_BIT_DSA(4), dsa);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MUX_MODULE::SetOutputDSA()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets the output dsa of individual ports to a single code
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_MUX_MODULE::SetOutputDSA(const double dsa, const bool ports[])
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_MUX_MODULE[%d%d]::SetOutputDSA(dsa=%f, port=[%d,%d,%d,%d])", GetBrick(), GetModule(), dsa, ports[0], ports[1], ports[2], ports[3]);

  // program output dsa(s)
  unsigned short bits = 0;
  for (RF_PORT port = RF_PORT_1 ; port <= RF_PORT_4 ; ++port)
    if (ports[port-1])
      bits |= RF32_BIT_DSA(port); 
  SetDSA(bits, dsa);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MUX_MODULE::SetOutputDSA()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets the output dsa of individual ports to distinct codes
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_MUX_MODULE::SetOutputDSA(const double dsas[])
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_MUX_MODULE[%d%d]::SetOutputDSA(dsas=[%f,%f,%f,%f])", GetBrick(), GetModule(), dsas[0], dsas[1], dsas[2], dsas[3]);

  // program output dsa(s)
	for (RF_PORT port = RF_PORT_1 ; port <= RF_PORT_4 ; ++port)
    if (dsas[port-1] != RF32_DSA_NOT_TOUCH)
      SetDSA(RF32_BIT_DSA(port), dsas[port-1]);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MUX_MODULE::SetOutputGain()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// setups the output gain stage of one or all ports
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_MUX_MODULE::SetOutputGain(const bool gain, const RF_PORT port)
{
  // terminate port(s)
  bool port_list[4] = { false, false, false, false };
  if (port != RF_PORT_ALL)
    port_list[port-1] = true;
  else
    port_list[0] = port_list[1] = port_list[2] = port_list[3] = true;
  SetOutputGain(gain, port_list);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MUX_MODULE::ResetPort()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// terminates one or all ports
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_MUX_MODULE::ResetPort(const RF_PORT port)
{
  // terminate port(s)
  bool terminate[4] = { false, false, false, false };
  if (port != RF_PORT_ALL)
    terminate[port-1] = true;
  else
    terminate[0] = terminate[1] = terminate[2] = terminate[3] = true;
  ResetPort(terminate);
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HARDWARE CONTROL
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MUX_MODULE::SetInputMode()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// selects the input mode
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_MUX_MODULE::SetInputMode(const RF_MUX_MODE mode)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_MUX_MODULE[%d%d]::SetInputMode(mode=%d)", GetBrick(), GetModule(), mode);

  // define input mode bits
  unsigned short bits[RF_MUX_MODE_NUM] = 
  { 
    SET(0)   | CLEAR(2) | CLEAR(4) | CLEAR(6),  // RF_MUX_ISOLATED
    SET(0)   | CLEAR(2) | CLEAR(4) | SET(6),    // RF_MUX_INPUT_A
    SET(0)   | CLEAR(2) | CLEAR(4) | CLEAR(6),  // RF_MUX_INPUT_B
    SET(0)   | CLEAR(2) | CLEAR(4) | CLEAR(6),  // RF_MUX_2TONE
    CLEAR(0) | CLEAR(2) | CLEAR(4) | CLEAR(6),  // RF_MUX_OTHER_BRICK
    CLEAR(0) | SET(2)   | CLEAR(4) | CLEAR(6),  // RF_MUX_LO_MUX
    CLEAR(0) | SET(2)   | SET(4)   | SET(6),     // RF_MUX_OTHER_MUX
    CLEAR(0) | CLEAR(2) | CLEAR(4) | SET(6),     // RF_MUX_HMM - J5 to J6. J7 & J8 isolated 
	CLEAR(0) | SET(2)   | SET(4)   | CLEAR(6)    // RF_MUX_TERM - presents 50 Ohm load on LO 
  };

  // program input mode
  WriteReg16(RF32_REG_MUX_IN, bits[mode]);

  // post delay
  RF32DM->QueueSystemDelay ( RF32_DELAY_NON_GENERATOR_EVENT );  // 1ms

  // save to local cache
  Mode = mode;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MUX_MODULE::SetOutputGain()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// turns on or off the output gain stage of one or more ports 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_MUX_MODULE::SetOutputGain(const bool gain, const bool ports[])
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_MUX_MODULE[%d%d]::SetOutputGain(gain=%d, port=[%d,%d,%d,%d])", GetBrick(), GetModule(), gain, ports[0], ports[1], ports[2], ports[3]);

  // define bits to enable port(s) and gain
  unsigned short bits[2] = { 0x0000, 0x0000 };
	for (RF_PORT port = RF_PORT_1 ; port <= RF_PORT_4 ; ++port)
    if (ports[port-1])
    {
      bits[(port - 1) / 2] |= (RF32_BIT_PORT_ON(port) | (gain ? RF32_BIT_GAIN_ON(port) : RF32_BIT_GAIN_OFF(port)));
      Gain[port-1] = gain;
      Terminated[port-1] = false;
    }

  // write registers
  unsigned short address[2] = { RF32_REG_MUX_OUT_1, RF32_REG_MUX_OUT_2 };
  for (unsigned short index = 0 ; index < 2 ; index++)
    if (bits[index])
      WriteReg16(address[index], bits[index]);

  // post delay
  RF32DM->QueueSystemDelay ( RF32_DELAY_NON_GENERATOR_EVENT );  // 1ms
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MUX_MODULE::ResetPort()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// terminates one or more ports
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_MUX_MODULE::ResetPort(const bool ports[])
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_MUX_MODULE[%d%d]::ResetPort(port=[%d,%d,%d,%d])", GetBrick(), GetModule(), ports[0], ports[1], ports[2], ports[3]);

  // define bits to terminate port(s)
  unsigned short bits[2] = { 0x0000, 0x0000 };
	for (RF_PORT port = RF_PORT_1 ; port <= RF_PORT_4 ; ++port)
    if (ports[port-1])
    {
      bits[(port - 1) / 2] |= (RF32_BIT_PORT_OFF(port) | RF32_BIT_GAIN_TERM(port));
      Terminated[port-1] = true;
    }

  // write registers when applicable
  unsigned short address[2] = { RF32_REG_MUX_OUT_1, RF32_REG_MUX_OUT_2 };
  for (unsigned short index = 0 ; index < 2 ; index++)
    if (bits[index])
      WriteReg16(address[index], bits[index]);

  // post delay
  RF32DM->QueueSystemDelay ( RF32_DELAY_NON_GENERATOR_EVENT );  // 1ms

  // set DSAs to 31.75
  SetOutputDSA(31.75, ports);
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CAL SUPPORT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MUX_MODULE::ReadDSACalFactors()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool RF32_MUX_MODULE::ReadDSACalFactors()
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_MUX_MODULE[%d%d]::ReadDSACalFactors()");

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Eeprom &flashMem(getConfigMod().getFlashMem());

  // checks first signature
  bool ok = true;
  unsigned short signature;
  if (hwc.isSimMode()) signature = 0xA500;
  else flashMem.read(hwc, 0x000, (unsigned char*) &signature, 2); // Core::Eeprom operates with bytes.
  if ((signature >> 8) != 0xA5)
    ok = false;
  else
  {
    // reads cal factors
    unsigned short data[160];
    for (unsigned short amp = 0 ; amp < 2 ; amp++)
    {
      flashMem.read(hwc, (amp * 160 +1)*2, (unsigned char*) data, 160*2); // Core::Eeprom operates with bytes.
      for (unsigned short index = 0 ; index < 160 ; index++)
        for (unsigned short dsa = 0 ; dsa < 4 ; dsa++)
          DSACalFactor[amp][dsa][index] = (double)((data[index] >> (dsa << 2)) & 0x000F) * 0.25;
    }

    // checks second signature
    if (hwc.isSimMode()) signature = 0xA500;
    else flashMem.read(hwc, 321*2, (unsigned char*) &signature, 2); // Core::Eeprom operates with bytes.
    if ((signature >> 8) != 0xA5)
      ok = false;
  }

  // debug
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "  FLASH=%s\n", ok ? "GOOD" : "BAD");

	// return status
	return ok;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MUX_MODULE::GetOutputDSACalFactor()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double RF32_MUX_MODULE::GetOutputDSACalFactor(const RF_PORT port, const bool gain, const double frequency)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_MUX_MODULE[%d%d]::GetOutputDSACalFactor(port=%d, gain=%d, frequency=%f)", GetBrick(), GetModule(), port, gain, frequency);

  // get cal factor
  double calfactor = DSACalFactor[gain ? 0 : 1][port-RF_PORT_1][(int)fabs((frequency-25e6)/50e6)];

  // debug
  //if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "  FACTOR=%f\n", calfactor);

  // return calfactor
  return calfactor;
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DCV SUPPORT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MUX_MODULE::FlipSwitch()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// flips an individual swicth
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_MUX_MODULE::FlipSwitch(const RF_MUX_SWITCH switch_)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_MUX_MODULE[%d%d]::FlipSwitch(switch=%d)", GetBrick(), GetModule(), switch_);

  // switches (address and bit)
  struct 
  {
    unsigned short address;
    unsigned short bit;
    unsigned short we_bit;
  } 
  sw[] = { { RF32_REG_MUX_IN,     0,  1 },   // U11
           { RF32_REG_MUX_IN,     2,  3 },   // U12
           { RF32_REG_MUX_IN,     4,  5 },   // U15
           { RF32_REG_MUX_IN,     6,  7 },   // U16
           { RF32_REG_MUX_OUT_1, 10, 11 },   // U25
           { RF32_REG_MUX_OUT_1,  9, 11 },   // U26
           { RF32_REG_MUX_OUT_1,  8, 11 },   // U28
           { RF32_REG_MUX_OUT_1, 12, 13 },   // U29
           { RF32_REG_MUX_OUT_1,  2,  3 },   // U30
           { RF32_REG_MUX_OUT_1,  1,  3 },   // U31
           { RF32_REG_MUX_OUT_1,  0,  3 },   // U33
           { RF32_REG_MUX_OUT_1,  4,  5 },   // U34
           { RF32_REG_MUX_OUT_2, 10, 11 },   // U35
           { RF32_REG_MUX_OUT_2,  9, 11 },   // U36
           { RF32_REG_MUX_OUT_2,  8, 11 },   // U38
           { RF32_REG_MUX_OUT_2, 12, 13 },   // U39
           { RF32_REG_MUX_OUT_2,  2,  3 },   // U40
           { RF32_REG_MUX_OUT_2,  1,  3 },   // U41
           { RF32_REG_MUX_OUT_2,  0,  3 },   // U43
           { RF32_REG_MUX_OUT_2,  4,  5 } }; // U44

  // read register
  unsigned short value = ReadReg16(sw[switch_].address, 0x00);

  // flip bit
  if (value & BIT(sw[switch_].bit))
    value &= (~BIT(sw[switch_].bit));
  else
    value |= BIT(sw[switch_].bit);

  // write register (forcing write enable bit)
  WriteReg16(sw[switch_].address, value | BIT(sw[switch_].we_bit));

  // post delay
  RF32DM->QueueSystemDelay ( RF32_DELAY_NON_GENERATOR_EVENT );  // 1ms
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MUX_MODULE::ReadMonitor()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the reading (in volts, amps or celcius) of one the monitors
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double RF32_MUX_MODULE::ReadMonitor(const RF_MUX_MONITOR monitor)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_MUX_MODULE[%d%d]::ReadMonitor(monitor=%d)", GetBrick(), GetModule(), monitor);

  double result(readMonitor(Core::HWContext::getCurrentThreadHWContext(), monitor));

  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "  RESULT=%f\n", result);

  // return value
  return result;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MUX_MODULE::Dump()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_MUX_MODULE::dump(Core::HWContext &hwc, std::ostream &ostr, const std::string &offs)
{
    static std::string modeStr("TAB2NLOH5");
    char modC('X');
    if (Mode < modeStr.size()) modC = modeStr[Mode];

    // header + input
    ostr<<offs<<"  B"<<GetBrick()<<":M"<<GetModule()
        <<" ["<<modC<<"-"<<GetDSA(5)<<"-"<<GetDSA(6)<<"]";
    // output
	for (RF_PORT port = RF_PORT_1 ; port <= RF_PORT_4 ; ++port)
        ostr<<" ["<<GetDSA(port)<<"-"<<(Terminated[port-1] ? 'x' : (Gain[port-1] ? 'G' : 'T'))
            <<"-"<<(Terminated[port-1] ? 'x' : 'S')<<"]";
    ostr<<std::endl;
}

