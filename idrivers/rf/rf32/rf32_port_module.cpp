//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf32_port_module.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2010-02-02 jfulco 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include "rf32_port_module.h" // First include to assure can compile standalone
#include "rf32.h"
#include "rf/rf32/rf32_port_module.h"

// C
#include <math.h>

using namespace LTXC;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REFERENCES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// delay manager object pointer
extern UTL_DELAY_MANAGER* RF32DM;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CONSTANTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// register address
static const unsigned short RF32_REG_MOD_DETECTOR        = 0x06;
static const unsigned short RF32_REG_MOD_POWER           = 0x08;
static const unsigned short RF32_REG_PORT_SRC_IN         = 0x10;
static const unsigned short RF32_REG_PORT_SRC_OUT        = 0x11;
static const unsigned short RF32_REG_PORT_RCV_LNA        = 0x12;
static const unsigned short RF32_REG_PORT_RCV_PORT       = 0x13;
static const unsigned short RF32_REG_PORT_RCV_MODE       = 0x14;
static const unsigned short RF32_REG_PORT_RCV_RF         = 0x15;
static const unsigned short RF32_REG_PORT_RCV_LO         = 0x16;
static const unsigned short RF32_REG_PORT_RCV_IF         = 0x17;
static const unsigned short RF32_REG_PORT_DIGITAL_POT_1  = 0x18;
static const unsigned short RF32_REG_PORT_DIGITAL_POT_2  = 0x19;
static const unsigned short RF32_REG_PORT_ANALOG_MUX     = 0x1A;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_PORT_MODULE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_PORT_MODULE::RF32_PORT_MODULE()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF32_PORT_MODULE::RF32_PORT_MODULE(Xseries::RF_BrickModule &cfgMod, RF_BRICK brick, RF_MODULE module) : 
    RF32_MODULE(cfgMod, brick, module)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_PORT_MODULE[%d%d]::RF32_PORT_MODULE(brick=%d, module=%d, index=%d, slot=%d)", 
                                  GetBrick(), GetModule(), GetBrick(), GetModule(), getModuleId(), getConfigMod().getSlotId());

  // clear cache
  SrcMode = RF_PORT_SRC_MODE_ISOLATED;
  SrcGain = RF_PORT_SRC_NOISE;
  SrcNoiseOn = false;
  SrcPort = RF_PORT_NONE;
  RcvPort = RF_PORT_NONE;
  RcvGain1 = RF_PORT_GAIN_TERMINATED;
  RcvDiscriminator = RF_PORT_DISCRIMINATOR_3_2GHZ;
  RcvGain2 = RF_PORT_GAIN_TERMINATED;
  RcvLOTerminated = true;
  RcvLOLowFrequency = true;
  RcvDiplexer = RF_PORT_DIPLEXER_7MHZ;
  RcvFilter = RF_PORT_FILTER_BP_1MHZ;
  for (RF_PORT port = RF_PORT_1 ; port <= RF_PORT_4 ; ++port)
  {
    PortSource[port-RF_PORT_1] = false;
    PortVector[port-RF_PORT_1] = RF_PORT_RCV_MODE_ISOLATED;
    PortGain[port-RF_PORT_1] = RF_PORT_GAIN_TERMINATED;
  }
  DigiPot[0][0] = 0;
  DigiPot[0][1] = 0;
  DigiPot[1][0] = 0;
  DigiPot[1][1] = 0;
}
  
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MODULE SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_PORT_MODULE::SetSrcIn()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// programs the source input path
// . sets one or both input dsas based on input mode
// . sets the input mode
// . sets the gain state or noise
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_PORT_MODULE::SetSrcIn(const RF_PORT_SRC_MODE mode, const double dsa_in, const RF_PORT_SRC_GAIN gain, const unsigned short code)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_PORT_MODULE[%d%d]::SetSrcIn(mode=%d, dsa_in=%f, gain=%d, code=%X)", GetBrick(), GetModule(), mode, dsa_in, gain, code);

  // sets the input path
  SetSrcGain(gain);
  SetSrcNoise(false);
  SetSrcPA(code);
  SetSrcDSA(dsa_in, mode);
  SetSrcMode(mode);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_PORT_MODULE::SetSrcOut()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// programs the source output path
// . terminates the current source port if applicable
// . sets the port for sourcing
// . sets the port dsa
// . terminates the receive gain stage
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_PORT_MODULE::SetSrcOut(const RF_PORT port, const double dsa)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_PORT_MODULE[%d%d]::SetSrcOut(port=%d, dsa=%f)", GetBrick(), GetModule(), port, dsa);

  // first terminate current source port if not the same
  if (SrcPort != RF_PORT_NONE && (SrcPort != port) && (SrcPort != RcvPort))
    ResetPort(SrcPort, false);

  // if port is scalar, clear it
  if (RcvPort == port && PortVector[port-RF_PORT_1] == RF_PORT_RCV_MODE_SCALAR)
  {
    RcvPort = RF_PORT_NONE;
    SetRcvRF(RF_PORT_GAIN_TERMINATED, RF_PORT_DISCRIMINATOR_3_2GHZ, RF_PORT_GAIN_TERMINATED);
    SetRcvLO(true, true);
    SetRcvIF(RF_PORT_DIPLEXER_7MHZ, RF32_DSA_MAX_ATTENUATION, RF_PORT_FILTER_BP_1MHZ);
  }
  
  // sets the output path
	SetSrcPort(port);
  SetPortGain(RF_PORT_GAIN_TERMINATED, port);
  SetPortDSA(dsa, port);
  SetPortMode(RF_PORT_RCV_MODE_SOURCE, port);
  if (RcvPort != port)
    SetPortVector(RF_PORT_RCV_MODE_SOURCE, port);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_PORT_MODULE::SetRcvIn()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// programs the receive input path
// . terminates the current receive port if applicable
// . sets the port for receiving
// . sets the input mode
// . sets the port dsa
// . sets the gain stage
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_PORT_MODULE::SetRcvIn(const RF_PORT port, const RF_PORT_RCV_MODE mode, const double dsa, const RF_PORT_GAIN gain)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_PORT_MODULE[%d%d]::SetRcvIn(port=%d, mode=%d, dsa=%f, gain=%d)", GetBrick(), GetModule(), port, mode, dsa, gain);

  // terminate current receive port if not the same
  if (RcvPort && (RcvPort != port) && (RcvPort != SrcPort))
    ResetPort(RcvPort, false);

  // if scalar, clear source
  if (mode == RF_PORT_RCV_MODE_SCALAR && SrcPort == port)
  {
    SrcPort = RF_PORT_NONE;
    SetSrcIn(RF_PORT_SRC_MODE_ISOLATED, RF32_DSA_MAX_ATTENUATION, RF_PORT_SRC_NOISE);
  }

  // sets the input path
  SetRcvPort(port);
  if (SrcPort != port)
    SetPortDSA(dsa, port);
  if (SrcPort != port)
    SetPortMode(mode, port);
  SetPortVector(mode, port);
  SetPortGain(mode == RF_PORT_RCV_MODE_SCALAR ? gain : RF_PORT_GAIN_TERMINATED, port);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_PORT_MODULE::SetRcvRF()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// programs the common rf path
// . sets the 1st gain stage
// . sets the discrminator
// . stes the 2nd gain stage
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_PORT_MODULE::SetRcvRF(const RF_PORT_GAIN gain1, const RF_PORT_DISCRIMINATOR discriminator, const RF_PORT_GAIN gain2)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_PORT_MODULE[%d%d]::SetRcvRF(gain1=%d, discriminator=%d, gain2=%d)", GetBrick(), GetModule(), gain1, discriminator, gain2);

  // sets the common rf path
  SetRcvRFGain1(gain1);
  SetRcvRFDiscriminator(discriminator);
  SetRcvRFGain2(gain2);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_PORT_MODULE::SetRcvLO()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// programs the LO path
// . selects the LO input path
// . sets the low/high frequency path
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_PORT_MODULE::SetRcvLO(const bool lo_terminated, const bool lo_low_frequency)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_PORT_MODULE[%d%d]::SetRcvLO(lo_terminated=%d, lo_low_frequency)", GetBrick(), GetModule(), lo_terminated, lo_low_frequency);

  // sthe the LO path
  SetRcvLOTerminated(lo_terminated);
  SetRcvLOLowFrequency(lo_low_frequency);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_PORT_MODULE::SetRcvIF()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// programs the IF path
// . selects the diplexer
// . sets the dsa
// . selects the filter
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_PORT_MODULE::SetRcvIF(const RF_PORT_DIPLEXER diplexer, const double dsa, const RF_PORT_FILTER filter)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_PORT_MODULE[%d%d]::SetRcvIF(diplexer=%d, dsa=%f, filter=%d)", GetBrick(), GetModule(), diplexer, dsa, filter);

  // sets the IF path
  SetRcvDiplexer(diplexer);
  SetRcvDSAIF(dsa);
  SetRcvFilter(filter);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_PORT_MODULE::SetRcvDSAIF()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// controls U86 (DSA_7)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_PORT_MODULE::SetRcvDSAIF(const double dsa)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_PORT_MODULE[%d%d]::SetRcvDSAIF(dsa=%f)", GetBrick(), GetModule(), dsa);

  // programs the IF DSA in dB
  SetDSA(RF32_BIT_DSA(7), dsa);
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HARDWARE SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_PORT_MODULE::Reset()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_PORT_MODULE::reset(Core::HWContext &hwc, bool full)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_PORT_MODULE[%d%d]::Reset(full=%c)", GetBrick(), GetModule(), full ? 'T' : 'F');

//	#define	DEBUG_PA
#ifdef	DEBUG_PA
  fprintf( stderr, "\t ##### Reset Port Module %d for brick %d\n", GetModule(), GetBrick() );
  fflush( stderr );
#endif

  // Powerup handled by config driver.

  // intialize base module
  RF32_MODULE::reset(hwc, full);

  // terminate ports
  ResetPort();

  // select source port 4
  WriteReg16(RF32_REG_PORT_SRC_OUT, BIT(11) | BIT(10) | BIT(9));

  // select measure port 1
  WriteReg16(RF32_REG_PORT_RCV_PORT, BIT(5) | BIT(4) | BIT(3) | BIT(2) | BIT(1));

  // isolate filters (hack)
  WriteReg16(RF32_REG_PORT_RCV_IF, BIT(12) | BIT(10) | BIT(4) | BIT(0));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_PORT_MODULE::ResetPort()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_PORT_MODULE::ResetPort(const RF_PORT port, const bool reset_common)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_PORT_MODULE[%d%d]::ResetPort(port=%d, reset_common=%d)", GetBrick(), GetModule(), port, reset_common);

  // terminate port
  SetPortDSA(RF32_DSA_MAX_ATTENUATION, port);
  SetPortMode(RF_PORT_RCV_MODE_ISOLATED, port);
  SetPortVector(RF_PORT_RCV_MODE_ISOLATED, port);
  SetPortGain(RF_PORT_GAIN_TERMINATED, port);

  // reset source input if applicable
  if (reset_common && port == SrcPort || port == RF_PORT_ALL)
  {
    SrcPort = RF_PORT_NONE;
    SetSrcIn(RF_PORT_SRC_MODE_ISOLATED, RF32_DSA_MAX_ATTENUATION, RF_PORT_SRC_NOISE);
  }

  // reset receive output if applicable
  if (reset_common && port == RcvPort || port == RF_PORT_ALL)
  {
    RcvPort = RF_PORT_NONE;
    SetRcvRF(RF_PORT_GAIN_TERMINATED, RF_PORT_DISCRIMINATOR_3_2GHZ, RF_PORT_GAIN_TERMINATED);
    SetRcvLO(true, true);
    SetRcvIF(RF_PORT_DIPLEXER_7MHZ, RF32_DSA_MAX_ATTENUATION, RF_PORT_FILTER_BP_1MHZ);
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_PORT_MODULE::SetSrcDSA()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// controls U3 (DSA_5) and U9 (DSA_6)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_PORT_MODULE::SetSrcDSA(const double dsa, const RF_PORT_SRC_MODE mode)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_PORT_MODULE[%d%d]::SetSrcDSA(dsa=%f, mode=%d)", GetBrick(), GetModule(), dsa, mode);

  // program dsa (A or B mode)
	SetDSA((mode == RF_PORT_SRC_MODE_ISOLATED ? RF32_BIT_DSA(5) | RF32_BIT_DSA(6) : (mode == RF_PORT_SRC_MODE_A ? RF32_BIT_DSA(5) : RF32_BIT_DSA(6))), dsa);

  // isolate other dsa
  if (mode != RF_PORT_SRC_MODE_ISOLATED)
    SetDSA(mode == RF_PORT_SRC_MODE_A ? RF32_BIT_DSA(6) : RF32_BIT_DSA(5), 31.75);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_PORT_MODULE::SetSrcMode()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// controls U1 (A), U8 (B) and U37 (A/B)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_PORT_MODULE::SetSrcMode(const RF_PORT_SRC_MODE mode)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_PORT_MODULE[%d%d]::SetSrcMode(mode=%d)", GetBrick(), GetModule(), mode);

  // define input mode bits
  unsigned short bits[] = { BIT(4) | BIT(6), 0 , BIT(4) | BIT(5) | BIT(6) };

  // program input mode
  WriteReg16(RF32_REG_PORT_SRC_IN, BIT(7) | bits[mode]);

  // post delay
  RF32DM->QueueSystemDelay ( RF32_DELAY_NON_GENERATOR_EVENT );  // 1ms

  // save to cache
  SrcMode = mode;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_PORT_MODULE::SetSrcGain()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// controls U14 (GAIN/THRU), U19 (THRU/NOISE) and U20 (GAIN/THRU)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_PORT_MODULE::SetSrcGain(const RF_PORT_SRC_GAIN gain)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_PORT_MODULE[%d%d]::SetSrcGain(gain=%d)", GetBrick(), GetModule(), gain);

  // select gain path
  unsigned short bits[] = { BIT(1), 0, BIT(2) | BIT(1) | BIT(0) };
  WriteReg16(RF32_REG_PORT_SRC_IN, BIT(3) | bits[gain]);

  // post delay
  RF32DM->QueueSystemDelay ( RF32_DELAY_NON_GENERATOR_EVENT );  // 1ms

  // cache gain mode
  SrcGain = gain;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_PORT_MODULE::SetSrcPA()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_PORT_MODULE::SetSrcPA(const unsigned short code)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_PORT_MODULE[%d%d]::SetSrcPA(code=%2X)", GetBrick(), GetModule(), code);

  // set code
  SetDigitalPotentiometer(1, 2, code == 0x00 ?  (ReadVersion() >= "30" ? RF32_PA_CODE_MAX_GAIN_V30 : RF32_PA_CODE_MAX_GAIN_V02) : code);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_PORT_MODULE::SetSrcNoise()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// controls CR1 (ENR)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_PORT_MODULE::SetSrcNoise(const bool noise)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_PORT_MODULE[%d%d]::SetSrcNoise(noise=%d)", GetBrick(), GetModule(), noise);

	// turn noise source on or off
	WriteReg16(RF32_REG_PORT_SRC_IN, BIT(9) | (noise ? BIT(8) : 0));

	// post delay (5ms) only if in source noise mode
	if (SrcGain == RF_PORT_SRC_NOISE)
		RF32DM->QueueSystemDelay (RF32_DELAY_RF_NOISE_SOURCE_RELAY);

	// save to cache
	SrcNoiseOn = noise;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_PORT_MODULE::SetSrcPort()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// controls U25, U30, U119, U31, U34, U26 and U7
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_PORT_MODULE::SetSrcPort(const RF_PORT port)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_PORT_MODULE[%d%d]::SetSrcPort(port=%d)", GetBrick(), GetModule(), port);

  // select port
  unsigned short bits[] = { 0, BIT(10) | BIT(8), BIT(9), BIT(10) };
  WriteReg16(RF32_REG_PORT_SRC_OUT, BIT(11) | bits[port-RF_PORT_1] | SET((port - 1) * 2));

  // save to cache
  SrcPort = port;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_PORT_MODULE::SetRcvPort()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// controls U54, U55 (A/C), U13 (D/B)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_PORT_MODULE::SetRcvPort(const RF_PORT port)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_PORT_MODULE[%d%d]::SetRcvPort(port=%d)", GetBrick(), GetModule(), port);

  // program receive port selection switches
  unsigned short bits[] = { SET(4) | SET(2), CLEAR(4) | CLEAR(0), SET(4) | CLEAR(2), CLEAR(4) | SET(0) };
  WriteReg16(RF32_REG_PORT_RCV_PORT, bits[port-RF_PORT_1]);

  // post delay
  RF32DM->QueueSystemDelay ( RF32_DELAY_NON_GENERATOR_EVENT );  // 1ms

  // cache port
  RcvPort = port;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_PORT_MODULE::SetRcvRFGain1()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// controls U59, U57 and U56
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_PORT_MODULE::SetRcvRFGain1(const RF_PORT_GAIN gain)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_PORT_MODULE[%d%d]::SetRcvRFGain1(gain=%d)", GetBrick(), GetModule(), gain);

  // select gain path
  unsigned short bits[] = { BIT(1) | BIT(0), 0, BIT(2) | BIT(1) | BIT(0) };
  WriteReg16(RF32_REG_PORT_RCV_RF, BIT(3) | bits[gain]);

  // post delay
  RF32DM->QueueSystemDelay ( RF32_DELAY_NON_GENERATOR_EVENT );  // 1ms

  // save to cache
  RcvGain1 = gain;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_PORT_MODULE::SetRcvRFDiscriminator()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// controls U63, U62, U61 and U60
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_PORT_MODULE::SetRcvRFDiscriminator(const RF_PORT_DISCRIMINATOR discriminator)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_PORT_MODULE[%d%d]::SetRcvRFDiscriminator(discriminator=%d)", GetBrick(), GetModule(), discriminator);

  // discrminator bits
  unsigned short bits[RF_PORT_DISCRIMINATOR_NUM] = { BIT(9) | BIT(8), 0, BIT(12) | BIT(11) }; 

  // select discriminator
  WriteReg16(RF32_REG_PORT_RCV_RF, BIT(13) | BIT(10) | bits[discriminator]);

  // post delay
  RF32DM->QueueSystemDelay ( RF32_DELAY_NON_GENERATOR_EVENT );  // 1ms

  // save to cache
  RcvDiscriminator = discriminator;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_PORT_MODULE::SetRcvRFGain2()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// controls U73, U71 and U70
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_PORT_MODULE::SetRcvRFGain2(const RF_PORT_GAIN gain)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_PORT_MODULE[%d%d]::SetRcvRFGain2(gain=%d)", GetBrick(), GetModule(), gain);

  // select gain path
  unsigned short bits[] = { BIT(5) | BIT(4), 0, BIT(6) | BIT(5) | BIT(4) };
  WriteReg16(RF32_REG_PORT_RCV_RF, BIT(7) | bits[gain]);

  // post delay
  RF32DM->QueueSystemDelay ( RF32_DELAY_NON_GENERATOR_EVENT );  // 1ms

  // save to cache
  RcvGain2 = gain;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_PORT_MODULE::SetRcvLOTerminated()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// controls U120
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_PORT_MODULE::SetRcvLOTerminated(const bool terminated)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_PORT_MODULE[%d%d]::SetRcvLOTerminated(terminated=%d)", GetBrick(), GetModule(), terminated);

  // enable/disabel LO input
  WriteReg16(RF32_REG_PORT_RCV_LO, terminated ? CLEAR(3) : SET(3));

  // post delay
  RF32DM->QueueSystemDelay ( RF32_DELAY_NON_GENERATOR_EVENT );  // 1ms

  // save to cache
  RcvLOTerminated = terminated;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_PORT_MODULE::SetRcvLOLowFrequency()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// controls U100 and U104
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_PORT_MODULE::SetRcvLOLowFrequency(const bool low_frequency)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_PORT_MODULE[%d%d]::SetRcvLOLowFrequency(low_frequency=%d)", GetBrick(), GetModule(), low_frequency);

  // select LO gain path
  WriteReg16(RF32_REG_PORT_RCV_LO, BIT(2) | (low_frequency ? 0 : BIT(1) | BIT(0)));

  // post delay
  RF32DM->QueueSystemDelay ( RF32_DELAY_NON_GENERATOR_EVENT );  // 1ms

  // save to cache
  RcvLOLowFrequency = low_frequency;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_PORT_MODULE::SetRcvDiplexer()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// controls U88, U89, U90, U92, U91 and U5
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_PORT_MODULE::SetRcvDiplexer(const RF_PORT_DIPLEXER diplexer)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_PORT_MODULE[%d%d]::SetRcvDiplexer(diplexer=%d)", GetBrick(), GetModule(), diplexer);

  // select diplexer
  unsigned short bits[RF_PORT_DIPLEXER_NUM] = { BIT(8) | BIT(6), BIT(14) | BIT(13) | BIT(8) | BIT(6), BIT(8) | BIT(7) | BIT(5), 0 };
  WriteReg16(RF32_REG_PORT_RCV_IF, BIT(15) | BIT(9) | bits[diplexer]);

  // post delay
  RF32DM->QueueSystemDelay ( RF32_DELAY_NON_GENERATOR_EVENT );  // 1ms

  // save to cache
  RcvDiplexer = diplexer;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_PORT_MODULE::SetRcvFilter()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// controls U87, U94, U95 and U93
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_PORT_MODULE::SetRcvFilter(const RF_PORT_FILTER filter)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_PORT_MODULE[%d%d]::SetRcvFilter(filter=%d)", GetBrick(), GetModule(), filter);

  // select filter
  unsigned short bits[RF_PORT_FILTER_NUM] = { 0, BIT(0), BIT(3) | BIT(1) | BIT(0), BIT(3) | BIT(2) | BIT(1), BIT(2) };
  WriteReg16(RF32_REG_PORT_RCV_IF, BIT(12) | (filter == RF_PORT_FILTER_BP_1MHZ ? 0 : BIT(11) | BIT(10)) | BIT(4) | bits[filter]);

  // post delay
  RF32DM->QueueSystemDelay ( RF32_DELAY_NON_GENERATOR_EVENT );  // 1ms

  // save to cache
  RcvFilter = filter;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_PORT_MODULE::SetPortDSA()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// controls U22 (DSA_1), U23 (DSA_3), U21 (DSA_4) and U11 (DSA_2)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_PORT_MODULE::SetPortDSA(const double dsa, const RF_PORT port)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_PORT_MODULE[%d%d]::SetPortDSA(dsa=%f, port=%d)", GetBrick(), GetModule(), dsa, port);

	// -30 version of the port module requires additional +1.75dB on the DSA
	double new_dsa = dsa;
	if (ReadVersion() >= "30" && port == SrcPort)
	{
		new_dsa += 1.75;
		new_dsa = (new_dsa > 31.75 ? 31.75 : new_dsa);
	}

	// program output dsa(s)
  SetDSA(port != RF_PORT_ALL ? RF32_BIT_DSA(port) : RF32_BIT_DSA(1) | RF32_BIT_DSA(2) | RF32_BIT_DSA(3) | RF32_BIT_DSA(4), new_dsa);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_PORT_MODULE::SetPortMode()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// controls U31 (A), U7 (B), U34 (C) and U26 (D)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_PORT_MODULE::SetPortMode(const RF_PORT_RCV_MODE mode, const RF_PORT port)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_PORT_MODULE[%d%d]::SetPortMode(mode=%d, port=%d)", GetBrick(), GetModule(), mode, port);

  // program port input/output switch
  unsigned short bits[] = { CLEAR(0), CLEAR(0), CLEAR(0), CLEAR(0), SET(0), SET(0) };
  unsigned short value = 0;
  for (RF_PORT port_loop = RF_PORT_1 ; port_loop <= RF_PORT_4 ; ++port_loop)
    if (port == port_loop || port == RF_PORT_ALL)
    {
      value |= (bits[mode] << ((port_loop - 1) * 2));
      PortSource[port_loop-RF_PORT_1] = (mode == RF_PORT_RCV_MODE_SOURCE);
    }
  WriteReg16(RF32_REG_PORT_SRC_OUT, value);

  // post delay
  RF32DM->QueueSystemDelay ( RF32_DELAY_NON_GENERATOR_EVENT );  // 1ms
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_PORT_MODULE::SetPortVector()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// controls U32/U39 (A), U10/U29 (B), U35/U44 (C) and U27/U49 (D)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_PORT_MODULE::SetPortVector(const RF_PORT_RCV_MODE mode, const RF_PORT port)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_PORT_MODULE[%d%d]::SetPortVector(mode=%d, port=%d)", GetBrick(), GetModule(), mode, port);

  // program input mode
  unsigned short bits[] = { CLEAR(0) | SET(2), CLEAR(0) | SET(2), CLEAR(0) | CLEAR(2), SET(0) | CLEAR(2), SET(0) | SET(2), SET(0) | SET(2)};
  unsigned short value = 0;
  for (RF_PORT port_loop = RF_PORT_1 ; port_loop <= RF_PORT_4 ; ++port_loop)
    if (port == port_loop || port == RF_PORT_ALL)
    {
      value |= (bits[mode] << ((port_loop - 1) << 2));
      PortVector[port_loop-RF_PORT_1] = mode;
    }
  WriteReg16(RF32_REG_PORT_RCV_MODE, value);

  // post delay
  RF32DM->QueueSystemDelay ( RF32_DELAY_NON_GENERATOR_EVENT );  // 1ms
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_PORT_MODULE::SetPortGain()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// controls U43/U42/U40 (A), U46/U47/U45 (C), U53/U52/U50 (D) and U67/U4/U2 (B)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_PORT_MODULE::SetPortGain(const RF_PORT_GAIN gain, const RF_PORT port)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_PORT_MODULE[%d%d]::SetPortGain(gain=%d, port=%d)", GetBrick(), GetModule(), gain, port);

  // sets gain path
  unsigned short bits[] = { BIT(2) | BIT(1), 0, BIT(2) | BIT(1) | BIT(0) };
  unsigned short value = 0;
  for (RF_PORT port_loop = RF_PORT_1 ; port_loop <= RF_PORT_4 ; ++port_loop)
    if (port == port_loop || port == RF_PORT_ALL)
    {
      value |= ((BIT(3) | bits[gain]) << ((port_loop - 1) * 4));
      PortGain[port_loop-RF_PORT_1] = gain;
    }
  WriteReg16(RF32_REG_PORT_RCV_LNA, value);

  // post delay
  RF32DM->QueueSystemDelay ( RF32_DELAY_NON_GENERATOR_EVENT );  // 1ms
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_PORT_MODULE::SetDigitalPotentiometer()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_PORT_MODULE::SetDigitalPotentiometer(const unsigned potentiometer, const unsigned short channel, const unsigned char value)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_PORT_MODULE[%d%d]::SetDigitalPotentiometer(potentiometer=%d, channel=%d, value=%d)", GetBrick(), GetModule(), potentiometer, channel, value);

  // program digital potentiometer
  WriteReg16(potentiometer == 1 ? RF32_REG_PORT_DIGITAL_POT_1 : RF32_REG_PORT_DIGITAL_POT_2, (channel == 1 ? 0 : BIT(9)) | value);


  // post delay
  RF32DM->QueueSystemDelay ( RF32_DELAY_PA_GAIN_CONTROL );   // 1 ms

	// cache it
	DigiPot[potentiometer-1][channel-1] = value;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DCV SUPPORT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_PORT_MODULE::ReadMonitor()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double RF32_PORT_MODULE::ReadMonitor(const RF_PORT_MONITOR monitor, const FloatS& detector_wait)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_PORT_MODULE[%d%d]::ReadMonitor(monitor=%d, wait=%f)", GetBrick(), GetModule(), monitor, (double)detector_wait);

  double result(readMonitor(Core::HWContext::getCurrentThreadHWContext(), monitor));

  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "  RESULT=%f\n", result);

  // return value
  return result;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_PORT_MODULE::FlipSwitch()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_PORT_MODULE::FlipSwitch(const RF_PORT_SWITCH switch_)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_PORT_MODULE[%d%d]::FlipSwitches(switch=%d)", GetBrick(), GetModule(), switch_);

  // switches
  struct 
  {
    unsigned short address;
    unsigned short bit;
    unsigned short we_bit;
  } 
  sw[] = { { RF32_REG_PORT_SRC_IN,    6,  7 },   // U1 
           { RF32_REG_PORT_RCV_LNA,   6,  7 },   // U2 
           { RF32_REG_PORT_RCV_LNA,   5,  7 },   // U4 
           { RF32_REG_PORT_RCV_IF,    8,  9 },   // U5 
           { RF32_REG_PORT_SRC_OUT,   2,  3 },   // U7 
           { RF32_REG_PORT_SRC_IN,    5,  7 },   // U8 
           { 0,                       0,  0 },   // U9
           { RF32_REG_PORT_RCV_MODE,  4,  5 },   // U10
           { 0,                       0,  0 },   // U11
           { 0,                       0,  0 },   // U12
           { RF32_REG_PORT_RCV_PORT,  0,  1 },   // U13
           { RF32_REG_PORT_SRC_IN,    2,  3 },   // U14
           { RF32_REG_PORT_SRC_IN,    1,  3 },   // U19
           { RF32_REG_PORT_SRC_IN,    0,  3 },   // U20
           { RF32_REG_PORT_SRC_OUT,  10, 11 },   // U25
           { RF32_REG_PORT_SRC_OUT,   6,  7 },   // U26
           { RF32_REG_PORT_RCV_MODE, 12, 13 },   // U27
           { RF32_REG_PORT_RCV_MODE,  6,  7 },   // U29
           { RF32_REG_PORT_SRC_OUT,   9, 11 },   // U30
           { RF32_REG_PORT_SRC_OUT,   0,  1 },   // U31
           { RF32_REG_PORT_RCV_MODE,  0,  1 },   // U32
           { RF32_REG_PORT_SRC_OUT,   4,  5 },   // U34
           { RF32_REG_PORT_RCV_MODE,  8,  9 },   // U35
           { RF32_REG_PORT_SRC_IN,    4,  7 },   // U37
           { RF32_REG_PORT_RCV_MODE,  2,  3 },   // U39
           { RF32_REG_PORT_RCV_LNA,   2,  3 },   // U40
           { RF32_REG_PORT_RCV_LNA,   1,  3 },   // U42
           { RF32_REG_PORT_RCV_LNA,   0,  3 },   // U43
           { RF32_REG_PORT_RCV_MODE, 10, 11 },   // U44
           { RF32_REG_PORT_RCV_LNA,  10, 11 },   // U45
           { RF32_REG_PORT_RCV_LNA,   9, 11 },   // U47
           { RF32_REG_PORT_RCV_LNA,   8, 11 },   // U48
           { RF32_REG_PORT_RCV_MODE, 14, 15 },   // U49
           { RF32_REG_PORT_RCV_LNA,  14, 15 },   // U50
           { RF32_REG_PORT_RCV_LNA,  13, 15 },   // U52
           { RF32_REG_PORT_RCV_LNA,  12, 15 },   // U53
           { RF32_REG_PORT_RCV_PORT,  4,  5 },   // U54
           { RF32_REG_PORT_RCV_PORT,  2,  3 },   // U55
           { RF32_REG_PORT_RCV_RF,    2,  3 },   // U56
           { RF32_REG_PORT_RCV_RF,    1,  3 },   // U57
           { RF32_REG_PORT_RCV_RF,    0,  3 },   // U59
           { RF32_REG_PORT_RCV_RF,   12, 13 },   // U60
           { RF32_REG_PORT_RCV_RF,    9, 10 },   // U61
           { RF32_REG_PORT_RCV_RF,    8, 10 },   // U62
           { RF32_REG_PORT_RCV_RF,   11, 13 },   // U63
           { RF32_REG_PORT_RCV_LNA,   4,  7 },   // U67
           { RF32_REG_PORT_RCV_RF,    6,  7 },   // U70
           { RF32_REG_PORT_RCV_RF,    5,  7 },   // U71
           { RF32_REG_PORT_RCV_RF,    4,  7 },   // U73
           { RF32_REG_PORT_RCV_IF,   11, 12 },   // U87
           { RF32_REG_PORT_RCV_IF,    7,  9 },   // U88
           { RF32_REG_PORT_RCV_IF,    6,  9 },   // U89
           { RF32_REG_PORT_RCV_IF,   14, 15 },   // U90
           { RF32_REG_PORT_RCV_IF,    5,  9 },   // U91 
           { RF32_REG_PORT_RCV_IF,   13, 15 },   // U92
           { RF32_REG_PORT_RCV_IF,   10, 12 },   // U93
           { RF32_REG_PORT_RCV_LO,    1,  2 },   // U100
           { RF32_REG_PORT_RCV_LO,    0,  2 },   // U104
           { RF32_REG_PORT_SRC_OUT,   8, 11 },   // U119
           { RF32_REG_PORT_RCV_LO,    3,  4 } }; // U120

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

#include <iomanip>
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_PORT_MODULE::Dump()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_PORT_MODULE::dump(Core::HWContext &hwc, std::ostream &ostr, const std::string &offs)
{
  // header
  ostr<<offs<<"  B"<<GetBrick()<<":P"<<GetModule();
  // digi pots
  ostr<<" ["<<std::hex<<std::setw(2)<<DigiPot[0][0]<<"-"<<std::setw(2)<<DigiPot[0][1]
      <<"-"<<std::setw(2)<<DigiPot[1][0]<<"-"<<std::setw(2)<<DigiPot[1][1]<<std::dec<<"]";

  // src input
  const char* src_mode = "xAB";
  const char* src_gain = "NTG";
  ostr<<" ["<<GetDSA(5)<<"-"<<GetDSA(6)<<"-"<<src_mode[SrcMode]<<"-"<<src_gain[SrcGain]
      <<"-"<<(SrcNoiseOn ? 'O' : 'x')<<"-"<<std::hex<<std::setw(2)<<DigiPot[0][1]<<std::dec<<"]";

  // ports
  const char* port_mode = "SM";
  const char* port_gain = "xTG";
  const char* port_vector = "xMIRS";
  for (RF_PORT port = RF_PORT_1 ; port <= RF_PORT_4 ; ++port)
      ostr<<" ["<<(port == SrcPort && port == RcvPort ? 'B' : (port == SrcPort ? 'S' : (port == RcvPort ? 'M' : 'x')))
          <<"-"<<GetDSA(port)<<"-"<<(PortSource[port-RF_PORT_1] ? 'S' : 'M')
          <<"-"<<port_gain[PortGain[port-RF_PORT_1]]<<"-"<<port_vector[PortVector[port-RF_PORT_1]]<<"]";

  // rcv output
  const char* discriminator[] = {"3.2", "1.6", "BYP"};
  const char* diplexer[] = {"007", "050", "200", "BYP"};
  const char* filter[] = {"001", "025", "050", "100", "200", "BYP"};
  ostr<<" ["<<port_gain[RcvGain1]<<"-"<<discriminator[RcvDiscriminator]<<"-"<<port_gain[RcvGain2]
      <<"] ["<<(RcvLOTerminated ? 'x' : 'L')<<"-"<<(RcvLOLowFrequency ? 'L' : 'H')
      <<"] ["<<diplexer[RcvDiplexer]<<"-"<<GetDSA(7)<<"-"<<filter[RcvFilter]<<"]"
      <<std::endl;
}

