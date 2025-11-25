//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// raven_mux_module.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2016-08-10 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "raven_mux_module.h" // First include to assure can compile standalone
#include "raven_debug.h"
#include "raven.h"

#include "registers/RAVENBrick.h"


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace UTL;
using namespace LTXC;
using namespace RAVEN;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RAVEN_MUX_MODULE::RAVEN_MUX_MODULE(LTXC::Xseries::RF_BrickModule &cfg, RF_BRICK brick, RF_MODULE module):
    RAVEN_MODULE(cfg, brick, module), 
    _input(RF_MUX_ISOLATED), 
    _noise(false), 
    _port(RF_PORT_1)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_MUX_MODULE::RAVEN_MUX_MODULE(brick=%d, module=%d, index=%d, slot=%d)\n", 
                    GetBrick(), GetModule(), getModuleId(), getInstrInfo().getSlotId());
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MODULE SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_MUX_MODULE::Reset()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// initializes the entire module
// . initializes base module
// . select SGU input
// . set to port 1
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_MUX_MODULE::reset(Core::HWContext &hwc, bool full)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_MUX_MODULE[%d%d]::Reset(full=%c)\n", GetBrick(), GetModule(), full ? 'T' : 'F');

	// intialize base module
	RAVEN_MODULE::reset(hwc, full);

	// set to isolation mode
	SetInput(RF_MUX_ISOLATED, 31.5); 

    bool ps_false[4] = {false, false, false, false};
	// set to port 1
	SetOutput(ps_false);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_MUX_MODULE::Set()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// setups both input and output paths
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_MUX_MODULE::Set(const RF_MUX_MODE mode, const RF_PORT port, double dsa)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_MUX_MODULE[%d%d]::Set(mode=%d, port=%d)\n", GetBrick(), GetModule(), mode, port);

	// set input
	SetInput(mode);
	
	//set dsa
	SetInputDSA(dsa);

	// set output
	SetOutput(port);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_MUX_MODULE::Set()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// setups both input and output paths
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_MUX_MODULE::Set(const RF_MUX_MODE mode, const bool ports[], double dsa)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_MUX_MODULE[%d%d]::Set(mode=%d)\n", GetBrick(), GetModule(), mode);

	// set input
	SetInput(mode);
	
	//set dsa
	SetInputDSA(dsa);

	// set output
	SetOutput(ports);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HARDWARE CONTROL
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_MUX_MODULE::SetInput()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// selects source input (RF_MUX_INPUT_A = sgu or RF_MUX_OTHER_BRICK = noise/reset/dual brick)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_MUX_MODULE::SetInput(const RF_MUX_MODE input, double inputDSA)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_MUX_MODULE[%d%d]::SetInput(mode=%d)\n", GetBrick(), GetModule(), input);

    using namespace LTXC::RAVEN_BRICK::RAVEN_ONLY::RF;
	// program input mode
	WriteReg16(SWITCH_E, (input == RF_MUX_INPUT_A ? SWITCH_E_SW35 : 0) | SWITCH_E_SW35_WE);

	//set dsa
	SetInputDSA(inputDSA);

	// post delay
	RAVENDM->QueueSystemDelay(RAVEN_DELAY_NON_GENERATOR_EVENT);

	// save to local cache
	_input = input;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_MUX_MODULE::SetSrcNoise()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// controls CR1 (ENR)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_MUX_MODULE::SetSrcNoise(const bool noise)
{
  // debug
  if (RAVENDebugActive) 
    RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_MUX_MODULE[%d%d]::SetSrcNoise(noise=%c)\n", GetBrick(), GetModule(), noise ? 'T' : 'F');

    using namespace LTXC::RAVEN_BRICK::RAVEN_ONLY::RF;
	// turn noise source on or off
	//WriteReg16(SRC_IN, SRC_IN_NOISE_ON_WE | (noise ? SRC_IN_NOISE_ON : 0));

	// post delay (5ms) only if in source noise mode
	if (noise)
		RAVENDM->QueueSystemDelay (5e-3);

	// save to cache
	_noise = noise;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_MUX_MODULE::SetOutput()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// selectes output port (RF_PORT_1..RF_PORT_4)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_MUX_MODULE::SetOutput(const bool ports[])
{

	// debug
	if (RAVENDebugActive)
	{	
           char portStr[5] = {'F', 'F', 'F', 'F', '\0'};
           for (int pNum = 0; pNum < 4; pNum++)
                portStr[pNum] = ports[pNum] ? 'T' : 'F';
	   RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_MUX_MODULE[%d%d]::SetOutput(port=%s)\n", GetBrick(), GetModule(), portStr);	
	}

	// define output bits
	unsigned short result = 0x0;
	

    using namespace LTXC::RAVEN_BRICK::RAVEN_ONLY::RF;
	unsigned short portsToOpen[] =
	{
          SWITCH_A_SWA_1_WE,                     // RF_PORT_1
          SWITCH_A_SW16 | SWITCH_A_SWA_1_WE,     // RF_PORT_2
          SWITCH_A_SWA_0_WE,                     // RF_PORT_3
          SWITCH_A_SW18 | SWITCH_A_SWA_0_WE      // RF_PORT_4
	};
	
	unsigned short portsToClose[] =
	{
        SWITCH_A_SW15 | SWITCH_A_SWA_1_WE,     // RF_PORT_1
        SWITCH_A_SWA_1_WE,                     // RF_PORT_2
        SWITCH_A_SW17 | SWITCH_A_SWA_0_WE,     // RF_PORT_3
        SWITCH_A_SWA_0_WE                      // RF_PORT_4
	};


	for (int pi = 0; pi < 4; pi++)
        if (ports[pi])
           result |= portsToOpen[pi];
        else
            result |= portsToClose[pi];

	WriteReg16(SWITCH_A, result);

	// post delay
	RAVENDM->QueueSystemDelay(RAVEN_DELAY_NON_GENERATOR_EVENT);

}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_MUX_MODULE::SetOutput()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_MUX_MODULE::SetOutput(const BoolS1D& ports)
{
    bool prts[4] = {false, false, false, false};
    
    for (int i = 0; i < ports.GetSize(); i++)
    prts[i] = ports[i];
    
    SetOutput(prts);

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_MUX_MODULE::SetOutput()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

void RAVEN_MUX_MODULE::SetOutput(const RF_PORT port)
{
    bool prts[4] = {false, false, false, false};
    
    if (port == RF_PORT_ALL)
    {
        for (int i = 0; i < 4; i++)
        prts[i] = true;
    }
    else
    prts[port - RF_PORT_1] = true;
    
    SetOutput (prts);

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DCV SUPPORT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_MUX_MODULE::FlipSwitch()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// flips an individual swicth
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_MUX_MODULE::FlipSwitch(const RF_MUX_SWITCH switch_)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_MUX_MODULE[%d%d]::FlipSwitch(switch=%d)\n", GetBrick(), GetModule(), switch_);

    struct switchInfo
	{
		unsigned short address;
		unsigned short bit;
		unsigned short we_bit;
	};

    using namespace LTXC::RAVEN_BRICK::RAVEN_ONLY::RF;
    std::map<RF_MUX_SWITCH, switchInfo> switchMap
    {
    {RF_MUX_U11, {SWITCH_E, SWITCH_E_SW35, SWITCH_E_SW35_WE}},
    {RF_MUX_U12, {SWITCH_A, SWITCH_A_SW16, SWITCH_A_SWA_1_WE}},
    {RF_MUX_U15, {SWITCH_A, SWITCH_A_SW15, SWITCH_A_SWA_1_WE}},
    {RF_MUX_U16, {SWITCH_A, SWITCH_A_SW17, SWITCH_A_SWA_0_WE}},
    {RF_MUX_U46, {SWITCH_A, SWITCH_A_SW18, SWITCH_A_SWA_0_WE}}
    };
    
	// read register
	unsigned short value = ReadReg16(switchMap[switch_].address, 0x00);

	// flip bit
	if (value & switchMap[switch_].bit)
		value &= (~switchMap[switch_].bit);
	else
		value |= switchMap[switch_].bit;

	// write register (forcing write enable bit)
	WriteReg16(switchMap[switch_].address, value | switchMap[switch_].we_bit);

	// post delay
	RAVENDM->QueueSystemDelay(RAVEN_DELAY_NON_GENERATOR_EVENT);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_MUX_MODULE::ReadMonitor()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the reading (in volts, amps or celcius) of one the monitors
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double RAVEN_MUX_MODULE::ReadMonitor(const RF_MUX_MONITOR monitor)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_MUX_MODULE[%d%d]::ReadMonitor(monitor=%d)\n", GetBrick(), GetModule(), monitor);

	// make measurement
	double result(getConfigMod().readMonitor(Core::HWContext::getCurrentThreadHWContext(), monitor));

	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "  RESULT=%f\n", result);

	// return value
	return result;
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_MUX_MODULE::SetInputDSA()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_MUX_MODULE::SetInputDSA(const double dsa)
{
    if (RAVENDebugActive) 
        RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_MUX_MODULE[%d%d]::SetInputDSA(dsa=%f)\n", GetBrick(), GetModule(), dsa);
             
    using namespace LTXC::RAVEN_BRICK::RAVEN_ONLY::RF;
    SetDSA(ATTEN_ATEN2_LE, dsa);
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_MUX_MODULE::Dump()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_MUX_MODULE::dump(LTXC::Core::HWContext &hwc, std::ostream &ost, const std::string &offs)
{
    using namespace LTXC::RAVEN_BRICK::RAVEN_ONLY::RF;
    // registers
	unsigned int atten = ReadReg16(ATTEN, 0x00);
    unsigned int detena = ReadReg16(DET_ENA, 0);
    unsigned int pwrena = ReadReg16(PWR_ENA, 0);

    unsigned int digipot0 = ReadReg16(DIGIPOT0, 0x00);
    unsigned int digipot1 = ReadReg16(DIGIPOT1, 0x00);    
  
    unsigned int switchA = ReadReg16(SWITCH_A, 0x00);
    unsigned int switchE =	ReadReg16(SWITCH_E, 0x00);

	// header
	ost<<offs<<"  Brick "<<GetBrick()<<": Mux Module "<<GetModule()
       <<"Switches: [SW35: "<<(switchE & SWITCH_E_SW35? 1 : 0)
       <<" | SW15: "<<(switchA & SWITCH_A_SW15? 1 : 0)
       <<" | SW16: "<<(switchA & SWITCH_A_SW16? 1 : 0)
       <<" | SW17: "<<(switchA & SWITCH_A_SW17? 1 : 0)
       <<" | SW18: "<<(switchA & SWITCH_A_SW18? 1 : 0)
       <<"]\n";

    int attenVal = ReadReg16(ATTEN, 0x00);                     
    const double last_dsa = (attenVal & ATTEN_ATEN_DAT) / 4.0;

    //find dsa by shifting bits right until we get 0 (aka the bit written was the one just before the loop broke)
    int dsaReg = attenVal >> 8; //remove first 8 bits (7 data + 1 reserve)
    int i = 0;
    for (; (dsaReg >> i) > 0; i++);
    int dsaSlot = i;
      
    ost<<offs<<"DSA: [M_IN: "<<GetDSA(2)
       <<" | Last Write: "<<last_dsa
       <<" on DSA #"<<dsaSlot
       <<"]"<<std::endl;
}

