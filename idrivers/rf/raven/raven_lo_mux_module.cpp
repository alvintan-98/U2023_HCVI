//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// raven_lo_mux_module.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2016-08-10 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "raven_lo_mux_module.h" // First include to assure can compile standalone
#include "raven_debug.h"
#include "raven.h"

#include "registers/RAVENBrick.h"

using namespace UTL;
using namespace LTXC;
using namespace RAVEN;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// register bit macros
#define RAVEN_BIT_OUTPUT_PORT(port)      ((1 - ((port - 1) % 2)) << 3)

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RAVEN_LO_MUX_MODULE::RAVEN_LO_MUX_MODULE(LTXC::Xseries::RF_BrickModule &cfg, RF_BRICK brick, RF_MODULE module):
    RAVEN_MODULE(cfg, brick, module), Mode(RF_MUX_INPUT_A)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_LO_MUX_MODULE[%d%d]::RAVEN_LO_MUX_MODULE(brick=%d, module=%d, index=%d)\n", GetBrick(), GetModule(), GetBrick(), GetModule(), getModuleId());

    memset(DSACalFactor, 0, sizeof(DSACalFactor));
    memset(Gain,         0, sizeof(Gain));
    memset(Terminated,   0, sizeof(Terminated));
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MODULE SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_LO_MUX_MODULE::Reset()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// initializes the entire module
// . initializes base module (common to both mux and port modules)
// . reads cal factors from flash (if power up)
// . isolates the inputs
// . sets all dsas to max attenuation
// . terminates all ports
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_LO_MUX_MODULE::reset(Core::HWContext &hwc, bool full)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_LO_MUX_MODULE[%d%d]::Reset(full=%c)\n", GetBrick(), GetModule(), full ? 'T' : 'F');

	// intialize base module
	RAVEN_MODULE::reset(hwc, full);

    // Power handled in config driver.
	if (full)
		if (!ReadDSACalFactors() && GetBrick() <= 2)
		{
			RAVEN_LOG("Invalid mux module calibration (brick=%d module=%d)\n", GetBrick(), GetModule());
			return;
		}

	// isolate input
	SetInput(RF_MUX_ISOLATED);

	// terminate all ports
	ResetPort();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_LO_MUX_MODULE::Set()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// setups both input and output paths
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_LO_MUX_MODULE::Set(RF_MUX_MODE mode, double dsa_in, RF_PORT port, double dsa_out, bool gain, bool split)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_LO_MUX_MODULE[%d%d]::Set(mode=%d, dsa_in=%f, port=%d, dsa_out=%f, gain=%d, split=%d)\n", GetBrick(), GetModule(), mode, dsa_in, port, dsa_out, gain, split);

	// set input
	SetInput(mode, dsa_in);

	// set output
	SetOutput(dsa_out, gain, port, split);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_LO_MUX_MODULE::SetInput()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// setups input path (input mode and dsas)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_LO_MUX_MODULE::SetInput(RF_MUX_MODE mode, double dsa)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_LO_MUX_MODULE[%d%d]::SetInput(mode=%d, dsa=%f)\n", GetBrick(), GetModule(), mode, dsa);

	// program input mode
	SetInputMode(mode);

	// program input dsa(s)
	SetInputDSA(mode, (mode == RF_MUX_INPUT_A || mode == RF_MUX_INPUT_B || mode == RF_MUX_2TONE ? dsa : 31.75));

	// max attenuation for other input if applicable
	if (mode == RF_MUX_INPUT_A || mode == RF_MUX_INPUT_B)
		SetInputDSA(mode == RF_MUX_INPUT_A ? RF_MUX_INPUT_B : RF_MUX_INPUT_A, 31.75);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_LO_MUX_MODULE::SetInputDSA()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets the input dsas
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_LO_MUX_MODULE::SetInputDSA(RF_MUX_MODE mode, double dsa)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_LO_MUX_MODULE[%d%d]::SetInputDSA(mode=%d, dsa=%f)\n", GetBrick(), GetModule(), mode, dsa);

	// program input DSA5 and/or DSA6
    using namespace LTXC::RAVEN_BRICK::LOMUX_ONLY::RF;
	SetDSA((mode == RF_MUX_INPUT_A ? ATTEN_ATEN5_LE : 
            mode == RF_MUX_INPUT_B ? ATTEN_ATEN6_LE : ATTEN_ATEN5_LE | ATTEN_ATEN6_LE), dsa);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_LO_MUX_MODULE::SetOutput()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// setups the output path of one or all ports (output dsa, gain stage and port termination)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_LO_MUX_MODULE::SetOutput(double dsa, bool gain, RF_PORT port, bool split)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_LO_MUX_MODULE[%d%d]::SetOutput(dsa=%f, gain=%d, port=%d, split=%d)\n", GetBrick(), GetModule(), dsa, gain, port, split);

	// set output dsa(s)
	SetOutputDSA(dsa, port);

	// select output gain path(s)
	SetOutputGain(gain, port);

	// terminates other ports if not split mode
	if (!split && port != RF_PORT_ALL)
	{
		bool ports[] = { true, true, true, true };
		ports[port - 1] = false;
		ResetPort(ports);
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_LO_MUX_MODULE::SetOutput()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// setups the output path of individual ports (output dsa, gain stage and port termination)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_LO_MUX_MODULE::SetOutput(double dsa, bool gain, const bool ports[])
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_LO_MUX_MODULE[%d%d]::SetOutput(dsa=%f, gain=%d, port=[%d,%d,%d,%d])\n", GetBrick(), GetModule(), dsa, gain, ports[0], ports[1], ports[2], ports[3]);

	// set output dsa(s)
	SetOutputDSA(dsa, ports);

	// select output gain path(s)
	SetOutputGain(gain, ports);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_LO_MUX_MODULE::SetOutputDSA()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets the output dsa of one or all ports to a single code
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_LO_MUX_MODULE::SetOutputDSA(double dsa, RF_PORT port)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_LO_MUX_MODULE[%d%d]::SetOutputDSA(dsa=%f, port=%d)\n", GetBrick(), GetModule(), dsa, port);

	// program output dsa(s)
    using namespace LTXC::RAVEN_BRICK::LOMUX_ONLY::RF;
	SetDSA((port != RF_PORT_ALL ? ATTEN_ATEN1_LE << ((int)(port-RF_PORT_1)) :
            ATTEN_ATEN1_LE | ATTEN_ATEN2_LE | ATTEN_ATEN3_LE | ATTEN_ATEN4_LE), dsa);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_LO_MUX_MODULE::SetOutputDSA()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets the output dsa of individual ports to a single code
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_LO_MUX_MODULE::SetOutputDSA(double dsa, const bool ports[])
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_LO_MUX_MODULE[%d%d]::SetOutputDSA(dsa=%f, port=[%d,%d,%d,%d])\n", GetBrick(), GetModule(), dsa, ports[0], ports[1], ports[2], ports[3]);

	// program output dsa(s)
    using namespace LTXC::RAVEN_BRICK::LOMUX_ONLY::RF;
	unsigned short bits = 0;
	for (RF_PORT port = RF_PORT_1; port <= RF_PORT_4; ++port)
		if (ports[port - 1])
			bits |= (ATTEN_ATEN1_LE << ((int)(port-RF_PORT_1)));
	SetDSA(bits, dsa);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_LO_MUX_MODULE::SetOutputDSA()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets the output dsa of individual ports to distinct codes
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_LO_MUX_MODULE::SetOutputDSA(const double dsas[])
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_LO_MUX_MODULE[%d%d]::SetOutputDSA(dsas=[%f,%f,%f,%f])\n", GetBrick(), GetModule(), dsas[0], dsas[1], dsas[2], dsas[3]);

	// program output dsa(s)
    using namespace LTXC::RAVEN_BRICK::MOD_ONLY::RF;
	for (RF_PORT port = RF_PORT_1; port <= RF_PORT_4; ++port)
		if (dsas[port - 1] != -1)
			SetDSA(ATTEN_ATEN1_LE << ((int)(port-RF_PORT_1)), dsas[port - 1]);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_LO_MUX_MODULE::SetOutputGain()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// setups the output gain stage of one or all ports
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_LO_MUX_MODULE::SetOutputGain(bool gain, RF_PORT port)
{
	// terminate port(s)
	bool port_list[4] = { false, false, false, false };
	if (port != RF_PORT_ALL)
		port_list[port - 1] = true;
	else
		port_list[0] = port_list[1] = port_list[2] = port_list[3] = true;
	SetOutputGain(gain, port_list);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_LO_MUX_MODULE::ResetPort()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// terminates one or all ports
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_LO_MUX_MODULE::ResetPort(RF_PORT port)
{
	// terminate port(s)
	bool terminate[4] = { false, false, false, false };
	if (port != RF_PORT_ALL)
		terminate[port - 1] = true;
	else
		terminate[0] = terminate[1] = terminate[2] = terminate[3] = true;
	ResetPort(terminate);
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HARDWARE CONTROL
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_LO_MUX_MODULE::SetInputMode()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// selects the input mode
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_LO_MUX_MODULE::SetInputMode(RF_MUX_MODE mode)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_LO_MUX_MODULE[%d%d]::SetInputMode(mode=%d)\n", GetBrick(), GetModule(), mode);

    using namespace LTXC::RAVEN_BRICK::LOMUX_ONLY::RFM;
	// define input mode bits
	unsigned short bits[RF_MUX_MODE_NUM] =
	{
		D_IN_MODE_U11,                                 // RF_MUX_ISOLATED
		D_IN_MODE_U11,                                 // RF_MUX_INPUT_A
		D_IN_MODE_U11,                                 // RF_MUX_INPUT_B
		D_IN_MODE_U11,                                 // RF_MUX_2TONE
		0x0,                                           // RF_MUX_OTHER_BRICK
		D_IN_MODE_U12,                                 // RF_MUX_LO_MUX
		D_IN_MODE_U12 | D_IN_MODE_U15 | D_IN_MODE_U16, // RF_MUX_OTHER_MUX
		D_IN_MODE_U16,                                 // RF_MUX_HMM - J5 to J6. J7 & J8 isolated
		D_IN_MODE_U12 | D_IN_MODE_U15                  // RF_MUX_TERM - presents 50 Ohm load on LO
	};

	// program input mode
	WriteReg16(D_IN_MODE, D_IN_MODE_U16_WE | D_IN_MODE_U15_WE | D_IN_MODE_U12_WE | D_IN_MODE_U11_WE | bits[mode]);

	// post delay
	RAVENDM->QueueSystemDelay(RAVEN_DELAY_NON_GENERATOR_EVENT);

	// save to local cache
	Mode = mode;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_LO_MUX_MODULE::SetOutputGain()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// turns on or off the output gain stage of one or more ports
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_LO_MUX_MODULE::SetOutputGain(bool gain, const bool ports[])
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_LO_MUX_MODULE[%d%d]::SetOutputGain(gain=%d, port=[%d,%d,%d,%d])\n", GetBrick(), GetModule(), gain, ports[0], ports[1], ports[2], ports[3]);

	// define bits to enable port(s) and gain
	unsigned short bits[2] = { 0x0000, 0x0000 };
	for (RF_PORT port = RF_PORT_1; port <= RF_PORT_4; ++port)
		if (ports[port-1])
		{
			bits[(port-1)/2] |= ((SET(4) << RAVEN_BIT_OUTPUT_PORT(port)) | (gain ? ((BIT(3) | BIT(2) | BIT(1) | BIT(0)) << RAVEN_BIT_OUTPUT_PORT(port)) : (BIT(3) << RAVEN_BIT_OUTPUT_PORT(port))));
			Gain[port-1] = gain;
			Terminated[port-1] = false;
		}

	// write registers
    using namespace LTXC::RAVEN_BRICK::LOMUX_ONLY::RFM;
	unsigned short address[2] = { D_OUT_MODE1, D_OUT_MODE2 };
	for (unsigned short index = 0; index < 2; index++)
		if (bits[index])
			WriteReg16(address[index], bits[index]);

	// post delay
	RAVENDM->QueueSystemDelay(RAVEN_DELAY_NON_GENERATOR_EVENT);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_LO_MUX_MODULE::ResetPort()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// terminates one or more ports
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_LO_MUX_MODULE::ResetPort(const bool ports[])
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_LO_MUX_MODULE[%d%d]::ResetPort(port=[%d,%d,%d,%d])\n", GetBrick(), GetModule(), ports[0], ports[1], ports[2], ports[3]);

	// define bits to terminate port(s)
	unsigned short bits[2] = { 0x0000, 0x0000 };
	for (RF_PORT port = RF_PORT_1; port <= RF_PORT_4; ++port)
		if (ports[port-1])
		{
			bits[(port-1)/2] |= ((CLEAR(4) << RAVEN_BIT_OUTPUT_PORT(port)) | ((BIT(3) | BIT(2)) << RAVEN_BIT_OUTPUT_PORT(port)));
			Terminated[port-1] = true;
		}

    using namespace LTXC::RAVEN_BRICK::LOMUX_ONLY::RFM;
	// write registers when applicable
	unsigned short address[2] = { D_OUT_MODE1, D_OUT_MODE2 };
	for (unsigned short index = 0; index < 2; index++)
		if (bits[index])
			WriteReg16(address[index], bits[index]);

	// post delay
	RAVENDM->QueueSystemDelay(RAVEN_DELAY_NON_GENERATOR_EVENT);

	// set DSAs to 31.75
	SetOutputDSA(31.75, ports);
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CAL SUPPORT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_LO_MUX_MODULE::ReadDSACalFactors()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool RAVEN_LO_MUX_MODULE::ReadDSACalFactors()
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_LO_MUX_MODULE[%d%d]::ReadDSACalFactors()\n", GetBrick(), GetModule());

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
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "  FLASH=%s\n", ok ? "GOOD" : "BAD");

	// return status
	return ok;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_LO_MUX_MODULE::GetOutputDSACalFactor()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double RAVEN_LO_MUX_MODULE::GetOutputDSACalFactor(RF_PORT port, bool gain, double frequency)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_LO_MUX_MODULE[%d%d]::GetOutputDSACalFactor(port=%d, gain=%d, frequency=%f)\n", GetBrick(), GetModule(), port, gain, frequency);

    double fcalc((frequency - 25e6) / 50e6);
    if (fcalc < 0) fcalc = -fcalc;
	// get cal factor
	double calfactor = DSACalFactor[gain ? 0 : 1][port - RF_PORT_1][(int)fcalc];

	// debug
	//if (RAVENDebugActive) RAVEN_DEBUG(RF_DEBUG_MODULE, "  FACTOR=%f\n", calfactor);

	// return calfactor
	return calfactor;
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DCV SUPPORT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_LO_MUX_MODULE::FlipSwitch()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// flips an individual swicth
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_LO_MUX_MODULE::FlipSwitch(RF_MUX_SWITCH switch_)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_LO_MUX_MODULE[%d%d]::FlipSwitch(switch=%d)\n", GetBrick(), GetModule(), switch_);

    using namespace LTXC::RAVEN_BRICK::LOMUX_ONLY::RFM;
	// switches (address and bit)
	struct
	{
		unsigned short address;
		unsigned short bit;
		unsigned short we_bit;
	}
	sw[] = 
	{ 
		{ D_IN_MODE,   D_IN_MODE_U11_OFFSET,   D_IN_MODE_U11_WE_OFFSET   }, // U11
		{ D_IN_MODE,   D_IN_MODE_U12_OFFSET,   D_IN_MODE_U12_WE_OFFSET   }, // U12
		{ D_IN_MODE,   D_IN_MODE_U15_OFFSET,   D_IN_MODE_U15_WE_OFFSET   }, // U15
		{ D_IN_MODE,   D_IN_MODE_U16_OFFSET,   D_IN_MODE_U16_WE_OFFSET   }, // U16
		{ D_OUT_MODE1, D_OUT_MODE1_U25_OFFSET, D_OUT_MODE1_J1_WE_OFFSET  }, // U25
		{ D_OUT_MODE1, D_OUT_MODE1_U26_OFFSET, D_OUT_MODE1_J1_WE_OFFSET  }, // U26
		{ D_OUT_MODE1, D_OUT_MODE1_U28_OFFSET, D_OUT_MODE1_J1_WE_OFFSET  }, // U28
		{ D_OUT_MODE1, D_OUT_MODE1_U29_OFFSET, D_OUT_MODE1_U29_WE_OFFSET }, // U29
		{ D_OUT_MODE1, D_OUT_MODE1_U30_OFFSET, D_OUT_MODE1_J2_WE_OFFSET  }, // U30
		{ D_OUT_MODE1, D_OUT_MODE1_U31_OFFSET, D_OUT_MODE1_J2_WE_OFFSET  }, // U31
		{ D_OUT_MODE1, D_OUT_MODE1_U33_OFFSET, D_OUT_MODE1_J2_WE_OFFSET  }, // U33
		{ D_OUT_MODE1, D_OUT_MODE1_U34_OFFSET, D_OUT_MODE1_U34_WE_OFFSET }, // U34
		{ D_OUT_MODE2, D_OUT_MODE2_U35_OFFSET, D_OUT_MODE2_J3_WE_OFFSET  }, // U35
		{ D_OUT_MODE2, D_OUT_MODE2_U36_OFFSET, D_OUT_MODE2_J3_WE_OFFSET  }, // U36
		{ D_OUT_MODE2, D_OUT_MODE2_U38_OFFSET, D_OUT_MODE2_J3_WE_OFFSET  }, // U38
		{ D_OUT_MODE2, D_OUT_MODE2_U39_OFFSET, D_OUT_MODE2_U39_WE_OFFSET }, // U39
		{ D_OUT_MODE2, D_OUT_MODE2_U40_OFFSET, D_OUT_MODE2_J4_WE_OFFSET  }, // U40
		{ D_OUT_MODE2, D_OUT_MODE2_U41_OFFSET, D_OUT_MODE2_J4_WE_OFFSET  }, // U41
		{ D_OUT_MODE2, D_OUT_MODE2_U43_OFFSET, D_OUT_MODE2_J4_WE_OFFSET  }, // U43
		{ D_OUT_MODE2, D_OUT_MODE2_U44_OFFSET, D_OUT_MODE2_U44_WE_OFFSET }  // U44
	};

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
	RAVENDM->QueueSystemDelay(RAVEN_DELAY_NON_GENERATOR_EVENT);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_LO_MUX_MODULE::ReadMonitor()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the reading (in volts, amps or celcius) of one the monitors
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double RAVEN_LO_MUX_MODULE::ReadMonitor(RF_MUX_MONITOR monitor)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_LO_MUX_MODULE[%d%d]::ReadMonitor(monitor=%d)\n", GetBrick(), GetModule(), monitor);

    double result(getConfigMod().readMonitor(Core::HWContext::getCurrentThreadHWContext(), monitor));

	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "  RESULT=%f\n", result);

	// return value
	return result;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_LO_MUX_MODULE::Dump()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_LO_MUX_MODULE::dump(LTXC::Core::HWContext &hwc, std::ostream &ost, const std::string &offs)
{
	const char* mode = "TAB2NLOH5";
    ost<<offs<<"B"<<GetBrick()<<":M"<<GetModule()
       <<" ["<<mode[Mode]<<'-'<<GetDSA(5)<<'-'<<GetDSA(6)<<']';

	for (RF_PORT port = RF_PORT_1; port <= RF_PORT_4; ++port)
		ost<<" ["<<GetDSA(port)<<'-'<<(Terminated[port - 1] ? 'x' : (Gain[port - 1] ? 'G' : 'T'))
           <<'-'<<(Terminated[port - 1] ? 'x' : 'S')<<']';
    ost<<std::endl;
}

