//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// raven_brick.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2016-08-10 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "raven_brick.h" // First include to assure can compile standalone
#include "raven_debug.h"
#include "raven.h"
// XDB
#include "registers/RAVENBrick.h"

using namespace UTL;
using namespace RAVEN;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RAVEN_BRICK::RAVEN_BRICK(LTXC::Xseries::RF_ModuleSupportBoard &msb, RF_BRICK id) :
    LTXC::RFSystem::MsbBrick(msb, id),
    _revision(0),
    _muxModule(RF_MODULE_NONE), 
    _loMuxModule(RF_MODULE_NONE),
    _tmpMatrixInput(RF_MODULE_NONE),
    _tmpMatrixOutput(RF_MODULE_NONE),
    _analogMonitorConnected(false),
    _numModules(0)
{
    memset(_portModule,   0, sizeof(_portModule));
    memset(_matrixInput,  0, sizeof(_matrixInput));
    memset(_matrixOutput, 0, sizeof(_matrixInput));
    memset(_matrixGain,   0, sizeof(_matrixGain));
    memset(_matrixPort,   0, sizeof(_matrixPort));

    // debug
    if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_BRICK::RAVEN_BRICK(brick=%d, slot=%d)\n", 
                    GetBrick(), getInstrInfo().getSlotId());
    ProbeModules();
}

RAVEN_BRICK::~RAVEN_BRICK()
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_BRICK[%d]::~RAVEN_BRICK()", GetBrick());
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_BRICK::Reset(const bool full)
{
    reset(LTXC::Core::HWContext::getCurrentThreadHWContext(), full);
}

void RAVEN_BRICK::reset(LTXC::Core::HWContext &hwc, bool full)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_BRICK[%d]::Reset(full=%c)\n", GetBrick(), full ? 'T' : 'F');

    using namespace LTXC::RAVEN_BRICK::BIG;
    _revision = (ReadReg16(MSB::EEPROM_REV) & MSB::EEPROM_REV_FPGA_REV) >> MSB::EEPROM_REV_FPGA_REV_OFFSET;
  
	// initialize matrix
    RF_MODULE output[] = { RF_MODULE_4, RF_MODULE_4, RF_MODULE_3, RF_MODULE_2 };
    RF_MODULE input[] = { RF_MODULE_4, RF_MODULE_4, RF_MODULE_1, RF_MODULE_2 };
    for (RF_MODULE module = RF_MODULE_1; module <= RF_MODULE_4; ++module) {
        SetIFMatrixInput(module, output[module - RF_MODULE_1]);
        SetIFMatrixOutput(module, input[module - RF_MODULE_1]);
        SetIFMatrixOutputGain(module, true);
        DisconnectIFMatrixOutput(module);
    }

		// reset mux module
		if (GetMuxModule())
        GetMuxModule()->reset(hwc, false);

		// reset lo mux module
		if (GetLOMuxModule())
        GetLOMuxModule()->reset(hwc, false);

		// reset port modules
		for (RF_MODULE module = RF_MODULE_1; module <= RF_MODULE_4; ++module)
			if (GetPortModule(module))
            GetPortModule(module)->reset(hwc, false);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_BRICK::ProbeModules()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool RAVEN_BRICK::ProbeModules()
{
  // debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_BRICK[%d]::ProbeModules()\n", GetBrick());

    LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
    enableDataBusClock(hwc, true);

    bool reinit(!getModuleMap().empty());
    if (reinit) {
        _muxModule      =RF_MODULE_NONE;
        _loMuxModule    =RF_MODULE_NONE;
        _tmpMatrixInput =RF_MODULE_NONE;
        _tmpMatrixOutput=RF_MODULE_NONE;
        _analogMonitorConnected=false;
        memset(_portModule,   0, sizeof(_portModule));
        memset(_matrixInput,  0, sizeof(_matrixInput));
        memset(_matrixOutput, 0, sizeof(_matrixInput));
        memset(_matrixGain,   0, sizeof(_matrixGain));
        memset(_matrixPort,   0, sizeof(_matrixPort));
    }

    struct ModuleConfig {
        int hwId;
        enum { NULL_MOD, RV_MUX, RV_LO, RV_PORT } type;
        RF_MODULE index; // module index per type (mdx), different than absolute module (any type) index (idx)
    };
    ModuleConfig configs[] = {
        { 1, ModuleConfig::RV_PORT, RF_MODULE_1 }, // 1 = QuadPort1
        { 2, ModuleConfig::RV_PORT, RF_MODULE_2 }, // 2 = QuadPort2
        { 3, ModuleConfig::RV_LO,   RF_MODULE_1 }, // 3 = LOMux
        { 4, ModuleConfig::RV_PORT, RF_MODULE_3 }, // 4 = QuadPort3
        { 5, ModuleConfig::RV_PORT, RF_MODULE_4 }, // 5 = QuadPort4
        { 6, ModuleConfig::RV_MUX,  RF_MODULE_1 }  // 6 = SrcMux
    };

    LTXC::Xseries::RF_ModuleSupportBoard &msbCfg(getConfigMod());
  // loop all module slots
    for(auto const &config : configs ) { // Look for modules 2-7 (idx 1-6)
        LTXC::Xseries::RF_BrickModule &cfgMod(msbCfg.getMsbModule(config.hwId));
        RF_MODULE baseId(static_cast<RF_MODULE>(config.hwId+1)); // Convert to 1's based RF_MODULE_#
        if (reinit && !hwc.isSimMode()) { // TestBrick to get here, re-read module setup.
            cfgMod.setState(LTXC::Xseries::RF_BrickModule::NameSimId::Reconfigurable); // Set to reconfigure rev/id info.
            cfgMod.hwProbe(hwc); // Probe the module.  This powers it up.
            cfgMod.configFinalize(hwc, LTXC::Core::InstrumentConfig::Update); // Update ID and Fpga rev.
        }
        switch (config.type) {
        case ModuleConfig::RV_MUX:
            _muxModule = baseId;
            ++_numModules;
            if (!getModule(baseId))
                setMsbModule(new RAVEN_MUX_MODULE(cfgMod, GetBrick(), config.index));
            break;

        case ModuleConfig::RV_LO:
            _loMuxModule = baseId;
            ++_numModules;
            if (!getModule(baseId))
                setMsbModule(new RAVEN_LO_MUX_MODULE(cfgMod, GetBrick(), config.index));
            break;

        case ModuleConfig::RV_PORT:
            _portModule[config.index-RF_MODULE_1] = baseId;
            ++_numModules;
            if (!getModule(baseId))
                setMsbModule(new RAVEN_PORT_MODULE(cfgMod, GetBrick(), config.index));
            break;

          default:
            break;
        }
      }
    return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_BRICK::SetIFMatrixInput()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// programs IF input switch based on input module # (RF_MODULE_1..RF_MODULE_4) and output module # (RF_MODULE_1..RF_MODULE_4)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_BRICK::SetIFMatrixInput(const RF_MODULE input, const RF_MODULE output)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_BRICK[%d]::SetIFMatrixInput(input=%d, output=%d)\n", GetBrick(), input, output);

	// define RF port # (RF_PORT_1..RF_PORT_4)
	RF_PORT ports[RAVEN_PORT_MODULES][RAVEN_PORT_MODULES] = { 
	  { RF_PORT_2, RF_PORT_1, RF_PORT_3, RF_PORT_4 },
		{ RF_PORT_3, RF_PORT_4, RF_PORT_2, RF_PORT_1 },
		{ RF_PORT_3, RF_PORT_4, RF_PORT_2, RF_PORT_1 },
		{ RF_PORT_3, RF_PORT_1, RF_PORT_4, RF_PORT_2 } 
	};

    using namespace LTXC::RAVEN_BRICK::BIG;
	// program input switch   RF1  RF2  RF3  RF4
	unsigned short bits[] = { 
	  0x0, 
	  MSB::SWITCH1_CTRL_PMA_I_V2, 
	  MSB::SWITCH1_CTRL_PMA_I_V1, 
	  MSB::SWITCH1_CTRL_PMA_I_V1 | MSB::SWITCH1_CTRL_PMA_I_V2 
	};
	WriteReg16(MSB::SWITCH1, (MSB::SWITCH1_CTRL_PMA_I_WE | bits[ports[input-RF_MODULE_1][output-RF_MODULE_1]-RF_PORT_1]) << ((input-RF_MODULE_1)*3));

	// post delay (1ms)
	RAVENDM->QueueSystemDelay(RAVEN_DELAY_NON_GENERATOR_EVENT);

	// cache data
	_matrixInput[(input-RF_MODULE_1)&3] = output;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_BRICK::SetIFMatrixOutput()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// programs IF output switch based on output module # (RF_MODULE_1..RF_MODULE_4) and input module # (RF_MODULE_1..RF_MODULE_4)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_BRICK::SetIFMatrixOutput(const RF_MODULE output, const RF_MODULE input)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_BRICK[%d]::SetIFMatrixOutput(output=%d, input=%d)\n", GetBrick(), output, input);

	// define RF port # (RF_PORT_1..RF_PORT_4)
	RF_PORT ports[RAVEN_PORT_MODULES][RAVEN_PORT_MODULES] = { 
	  { RF_PORT_4, RF_PORT_3, RF_PORT_2, RF_PORT_1 },
		{ RF_PORT_1, RF_PORT_2, RF_PORT_4, RF_PORT_3 },
		{ RF_PORT_1, RF_PORT_2, RF_PORT_4, RF_PORT_3 },
		{ RF_PORT_1, RF_PORT_2, RF_PORT_3, RF_PORT_4 } 
	};

    using namespace LTXC::RAVEN_BRICK::BIG;
	// program output switch  RF1  RF2  RF3  RF4
	unsigned short bits[] = { 
	  0x0, 
	  MSB::SWITCH2_CTRL_PMA_O_V2, 
	  MSB::SWITCH2_CTRL_PMA_O_V1, 
	  MSB::SWITCH2_CTRL_PMA_O_V2 |  MSB::SWITCH2_CTRL_PMA_O_V1 
	};
	WriteReg16(MSB::SWITCH2, (MSB::SWITCH2_CTRL_PMA_O_WE | bits[ports[output-RF_MODULE_1][input-RF_MODULE_1]-RF_PORT_1]) << ((output-RF_MODULE_1)*3));

	// post delay
	RAVENDM->QueueSystemDelay(RAVEN_DELAY_NON_GENERATOR_EVENT);

	// cache data
	_matrixOutput[(output-RF_MODULE_1)&3] = input;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_BRICK::SetIFMatrixOutputGain()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// programs IF matrix output gain based on output module # (RF_MODULE_1..RF_MODULE_4) and gain option
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_BRICK::SetIFMatrixOutputGain(const RF_MODULE output, bool gain)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_BRICK[%d]::SetIFMatrixOutputGain(output=%d, gain=%d)\n", GetBrick(), output, gain);

    using namespace LTXC::RAVEN_BRICK::BIG;
	// program gain stage
	unsigned short bits = (gain ? MSB::SWITCH4_CTRL_PMA_RLY_GAL : MSB::SWITCH4_CTRL_PMA_I_GAIN | MSB::SWITCH4_CTRL_PMA_RLY_OP);
	WriteReg16(MSB::SWITCH4, (MSB::SWITCH4_CTRL_PMA_WE | bits) << ((output - RF_MODULE_1) << 2));

	// post delay
	RAVENDM->QueueSystemDelay(RAVEN_DELAY_NON_GENERATOR_EVENT);
    
	// cache data
	_matrixGain[(output-RF_MODULE_1)&3] = gain;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_BRICK::ConnectIFMatrixOutput()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// connects IF matrix output based on output module # (RF_MODULE_1..RF_MODULE_4) and port # (RF_PORT_1..RF_PORT_2) and disconnects adjacent port.  Or vice-versa if flag is set.
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_BRICK::ConnectIFMatrixOutput(const RF_MODULE output, unsigned short port, const bool adjacent)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_BRICK[%d]::ConnectIFMatrixOutput(output=%d, port=%d, adjacent=%s)\n", GetBrick(), output, port, (adjacent ? "true" : "false"));

    using namespace LTXC::RAVEN_BRICK::BIG;
	// connect matrix
    if (adjacent)
        WriteReg16(MSB::SWITCH0, SET(24-port*8-output*2) | CLEAR(port*8-output*2));
    else
        WriteReg16(MSB::SWITCH0, SET(port*8-output*2) | CLEAR(24-port*8-output*2));

	// post delay
	RAVENDM->QueueSystemDelay(RAVEN_DELAY_NON_GENERATOR_EVENT);

	// cache data
	_matrixPort[(output-RF_MODULE_1)&3][(port-1)&1] = true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_BRICK::DisconnectIFMatrixOutput()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// disconnects IF matrix output based on output module # (RF_MODULE_1..RF_MODULE_4)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_BRICK::DisconnectIFMatrixOutput(const RF_MODULE output)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_BRICK[%d]::DisconnectIFMatrixOutput(output=%d)\n", GetBrick(), output);

    using namespace LTXC::RAVEN_BRICK::BIG;
	// disconnect matrix
	WriteReg16(MSB::SWITCH0, CLEAR(8-output*2) | CLEAR(16-output*2));

	// post delay (1ms)
	RAVENDM->QueueSystemDelay(RAVEN_DELAY_NON_GENERATOR_EVENT);

	// cache data
	_matrixPort[(output-RF_MODULE_1)&3][0] = false;
	_matrixPort[(output-RF_MODULE_1)&3][1] = false;	
        _numModules = 0;
}  

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_BRICK::ConnectDIG()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// establishes connection between port module and digitizer
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_BRICK::ConnectDIG(const RF_PORT port, const unsigned short dig, const bool gain, const bool adjacent)
{
  // debug
  if (RAVENDebugActive) 
      RAVEN_DEBUG(RF_DEBUG_HARDWARE, "RAVEN_BRICK[%d]::ConnectDIG(port=%d, dig=%d, gain=%d, adjacent=%s)\n", GetBrick(), port, dig, gain, adjacent ? "true" : "false");

  // define input mux
  RF_MODULE input = RAVEN_PORT_MOD(port);

  // define is system or user coax
  bool sys_coax = true;

  int dig_channel = (dig + 1) / 2 > 4 ? ((dig + 1) / 2 - 4) : (dig + 1) / 2;
  int dig_idx = dig;

  // define output mux
  RF_MODULE output = (RF_MODULE)dig_channel;
  
//  std::cout << "output mux is: " << output << std::endl;

  // debug
  if (RAVENDebugActive) RAVEN_DEBUG(RF_DEBUG_HARDWARE, "  INPUT=%d OUTPUT=%d SYS COAX=%d\n", input, output, sys_coax);

  // program input/output mux
  SetIFMatrixInput(input, output);   
  SetIFMatrixOutput(output, input);   

  // program gain stage
  SetIFMatrixOutputGain(output, gain);

  // program output relays
    ConnectIFMatrixOutput(output, sys_coax ? 1 : 2, adjacent); 
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets paths to IF Output and connects IF Output relay
void RAVEN_BRICK::ConnectIFOutput(const RF_MODULE input)
{
	// debug
    if (RAVENDebugActive) 
        RAVEN_DEBUG(RF_DEBUG_HARDWARE, "RAVEN_BRICK[%d]::ConnectIFOutput(%d)\n", GetBrick(), input);

	// if previously connected, disconnect first
	if (_analogMonitorConnected)
		DisconnectIFOutput(input);

	// define input/output paths
	RF_MODULE output = RF_MODULE_1;

	// save current I/O matrix mux for specified ports
	_tmpMatrixInput  = _matrixInput[input - RF_MODULE_1];
	_tmpMatrixOutput = _matrixOutput[0];

	// program input/output mux
	SetIFMatrixInput(input, output);
	SetIFMatrixOutput(output, input);

	// disconnect from digitizer
	DisconnectIFMatrixOutput(output);

    using namespace LTXC::RAVEN_BRICK::BIG;
	// close analog monitor relay
	WriteReg16(MSB::SWITCH0, MSB::SWITCH0_CTRL_ANA_MOD_A_WE | MSB::SWITCH0_CTRL_ANA_MOD_A);

	// post delay (1ms)
	RAVENDM->QueueSystemDelay(RAVEN_DELAY_NON_GENERATOR_EVENT);

	// set analog connection flag
	_analogMonitorConnected = true;
}

// restore paths and disconnect IF Output relay
void RAVEN_BRICK::DisconnectIFOutput(const RF_MODULE input)
{
	// debug
    if (RAVENDebugActive) 
        RAVEN_DEBUG(RF_DEBUG_HARDWARE, "RAVEN_BRICK[%d]::DisconnectIFOutput(%d)\n", GetBrick(), input);

    using namespace LTXC::RAVEN_BRICK::BIG;
	// open analog monitor relay
	WriteReg16(MSB::SWITCH0, MSB::SWITCH0_CTRL_ANA_MOD_A_WE);

	// define input/output paths
	RF_MODULE output = RF_MODULE_1;

	// restore input and output mux
	SetIFMatrixInput (input,  _tmpMatrixInput);
	SetIFMatrixOutput(output, _tmpMatrixOutput);

	// program output relays
	ConnectIFMatrixOutput(output, 1);

	// post delay (1ms)
	RAVENDM->QueueSystemDelay(RAVEN_DELAY_NON_GENERATOR_EVENT);

	// reset analog connection flag
	_analogMonitorConnected = false;
}

// read monitor
double RAVEN_BRICK::ReadMonitor(const UTL::RF_BRICK_MONITOR monitor)
{
  // debug
  if (RAVENDebugActive) RAVEN_DEBUG(RF_DEBUG_HARDWARE, "RAVEN_BRICK[%d]::ReadMonitor(monitor=%d)", getBrickId(), monitor);

  double result = getConfigMod().readMonitor(LTXC::Core::HWContext::getCurrentThreadHWContext(), monitor);
  if (RAVENDebugActive) RAVEN_DEBUG(RF_DEBUG_HARDWARE, "  Result=%7.2f)", result);

  // return value
  return result;
}

// writes/read a register
void RAVEN_BRICK::WriteReg16(const unsigned short address, const unsigned short value)
{
    LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
    LTXC::Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegBus());
    reg.write(address, value);

    // debug
    if (RAVENDebugActive) RAVEN_DEBUG(RF_DEBUG_REGISTERS, "B%d W %04X=%04X\n", getBrickId(), (int)address, (int)value);
}

unsigned short RAVEN_BRICK::ReadReg16(const unsigned short address, const unsigned short sim_value)
{
    // assume simulator value
    unsigned short value = sim_value;
    if (!using_sim) {
        LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
        LTXC::Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(getConfigMod().getRegBus());
        value = reg.read(address);
    }

    // debug
    if (RAVENDebugActive) RAVEN_DEBUG(RF_DEBUG_REGISTERS, "B%d R %04X=%04X\n", getBrickId(), (int)address, (int)value);
    
    // return value
    return value;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_BRICK::Dump()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_BRICK::RAVEN_BRICK::Dump()
{
    dump(LTXC::Core::HWContext::getCurrentThreadHWContext(), std::cout);
}

void RAVEN_BRICK::dump(LTXC::Core::HWContext &hwc, std::ostream &ost, const std::string &offs)
{
	// dump mux modules
	if (GetMuxModule())
		GetMuxModule()->dump(hwc, ost, offs);

	// dump lo mux modules
	if (GetLOMuxModule())
		GetLOMuxModule()->dump(hwc, ost, offs);

	// dump port modules
	for (RF_MODULE module = RF_MODULE_1; module <= RF_MODULE_4; ++module)
		if (GetPortModule(module))
			GetPortModule(module)->dump(hwc, ost, offs);

  // dump if matrix
    ost<<offs<<"  B"<<getBrickId()<<":  ";
    for (unsigned short index = 1 ; index <= 4 ; index++)
        ost<<" ["<<_matrixInput[index-1]
           <<"-"<<_matrixOutput[index-1]
           <<"-"<<(_matrixGain[index-1] ? 'G' : 'T')
           <<"-"<<(_matrixPort[index-1][0] ? 'C' : 'x')
           <<"-"<<(_matrixPort[index-1][1] ? 'C' : 'x')
           <<"]";
    ost<<std::endl;
}

