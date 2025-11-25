//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf32_brick.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2010-02-02 jfulco 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include "rf32_brick.h" // First include to assure can compile standalone
#include "rf32.h"

using namespace LTXC;
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/eeprom/Eeprom.h"
#include "testerbus/manager/InstrumentTable.h"


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// delay manager object pointer
extern UTL_DELAY_MANAGER* RF32DM;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CONSTANTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// msb register address
const unsigned short RF32_REG_MSB_ID            = 0x00;
const unsigned short RF32_REG_MSB_REV_EEPROM    = 0x01;
const unsigned short RF32_REG_MSB_RESET         = 0x09;
const unsigned short RF32_REG_MSB_TEST_1        = 0x20;
const unsigned short RF32_REG_MSB_DIG           = 0x30;
const unsigned short RF32_REG_MSB_DIG_MUX_IN    = 0x31;
const unsigned short RF32_REG_MSB_DIG_MUX_OUT   = 0x32;
const unsigned short RF32_REG_MSB_POWER_MONITOR = 0x33;
const unsigned short RF32_REG_MSB_DIG_GAIN      = 0x34;
const unsigned short RF32_REG_MSB_ADC           = 0x40;
const unsigned short RF32_REG_MSB_ADC_DATA      = 0x41;
const unsigned short RF32_REG_MSB_TEST_2        = 0x51;
const unsigned short RF32_REG_MSB_TEST_3        = 0x52;
const unsigned short RF32_REG_MSB_TEST_4        = 0x54;
const unsigned short RF32_REG_MSB_TEST_5        = 0x58;
const unsigned short RF32_REG_MSB_CLOCK_STATUS  = 0xD0;
const unsigned short RF32_REG_MSB_MOD_BROADCAST = 0xDF;

// module register address
const unsigned short RF32_REG_MOD_TEST      = 0x00;
const unsigned short RF32_REG_MOD_REV_RESET = 0x01;
const unsigned MSB_NUM_RELAYS = 16;
struct relayData 
{
 string relayName;
 string ctrlName;
 unsigned reg;
 unsigned ctrlBit;
 unsigned wrEnableBit;
 int eePromIndex;
};

relayData msbRelayData[MSB_NUM_RELAYS] =   
{//Relay,   Ctrl name,            register, Bit , WrEnablebit   eepromIndex
{ "K1",  "CTRL_ANA_MOD_B",          0x030,  12,     13,           0},
{ "K2",  "CTRL_DIG1_SYS_COAX_AB",   0x030,   6,      7,           1},
{ "K3",  "CTRL_ANA_MOD_A",          0x030,  14,     15,           2},
{ "K4",  "CTRL_DIG2_USER_COAX_BA",  0x030,   8,      9,           3},
{ "K5",  "CTRL_DIG1_USER_COAX_BA",  0x030,  10,     11,           4},
{ "K6",  "CTRL_DIG2_SYS_COAX_AB",   0x030,   4,      5,           5},
{ "K7",  "CTRL_DIG4_SYS_COAX_AB",   0x030,   0,      1,           6},
{ "K8",  "CTRL_DIG3_SYS_COAX_AB",   0x030,   2,      3,           7},

{ "K9",  "CTRL_PMA_RLY_GALI",       0x034,  12,     15,           8},
{ "K10", "CTRL_PMA_RLY_OP",         0x034,  13,     15,           9},
{ "K11", "CTRL_PMB_RLY_GALI",       0x034,   8,     11,          10},        
{ "K12", "CTRL_PMB_RLY_OP",         0x034,   9,     11,          11},
{ "K13", "CTRL_PMC_RLY_GALI",       0x034,   4,      7,          12},
{ "K14", "CTRL_PMC_RLY_OP",         0x034,   5,      7,          13},
{ "K15", "CTRL_PMD_RLY_GALI",       0x034,   0,      3,          14},
{ "K16", "CTRL_PMD_RLY_OP",         0x034,   1,      3,          15}};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_BRICK
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_BRICK::RF32_BRICK()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF32_BRICK::RF32_BRICK(Xseries::RF_ModuleSupportBoard &msb, RF_BRICK id) :
    RFSystem::MsbBrick(msb, id), Revision(0),
    TempMatrixInput(RF_MODULE_NONE),
    TempMatrixOutput(RF_MODULE_NONE),
    AnalogMonitorConnected(false)
{
  memset(MuxModule,    0, sizeof(MuxModule));
  memset(PortModule,   0, sizeof(PortModule));
  memset(MatrixInput,  0, sizeof(MatrixInput));
  memset(MatrixOutput, 0, sizeof(MatrixInput));
  memset(MatrixGain,   0, sizeof(MatrixGain));
  memset(MatrixPort,   0, sizeof(MatrixPort));

  if (RF32Debug & RF_DEBUG_HARDWARE) 
      UTL_RF32_DEBUG::getDebugLog()<<"RF32_BRICK::RF32_BRICK(brick="<< getBrickId()
                                   <<") = "<<msb
                                   <<std::endl;
  ProbeModules();
  LoadEEpromRelayCountData(); 
  _regWriteCount = 0;   //Track the number of RegWrites to Relay Registers
  _msbDigGainRegCache = 0;
  _msbDigGainRegCache = 0;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_BRICK::~RF32_BRICK()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF32_BRICK::~RF32_BRICK()
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_BRICK[%d]::~RF32_BRICK()", getBrickId());
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_BRICK::Reset()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_BRICK::Reset(bool full)
{
    reset(Core::HWContext::getCurrentThreadHWContext(), full);
}

void RF32_BRICK::reset(Core::HWContext &hwc, bool full) 
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_BRICK[%d]::Reset(full=%c)", getBrickId(), full ? 'T' : 'F');

  enableDataBusClock(hwc, true);
//	#define	DEBUG_PA
#ifdef	DEBUG_PA
  fprintf( stderr,	"\t ###### Reset Brick in slot %d : pwr up %d\n", getInstrInfo().getSlotId(), full );
  fflush( stderr );
#endif

    // Powerup moved to configDriver.

	// save revision
	Revision = ReadReg16(RF32_REG_MSB_REV_EEPROM, 0) >> 8;
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "  BRICK=%d REV=%d\n", getBrickId(), Revision);

	// initialize if matrix
	RF_MODULE output[] = { RF_MODULE_4, RF_MODULE_4, RF_MODULE_3, RF_MODULE_2 };
	RF_MODULE input[]  = { RF_MODULE_4, RF_MODULE_4, RF_MODULE_1, RF_MODULE_2 };
	for (RF_MODULE module = RF_MODULE_1 ; module <= RF_MODULE_4 ; ++module)
	{
		SetIFMatrixInput(module, output[module-RF_MODULE_1]);   
		SetIFMatrixOutput(module, input[module-RF_MODULE_1]);   
		SetIFMatrixOutputGain(module, false);
		DisconnectIFMatrixOutput(module);
	}

		// reset mux modules
		for (RF_MODULE module = RF_MODULE_1 ; module <= RF_MODULE_3 ; ++module)
		    if (GetMuxModule(module))
            GetMuxModule(module)->reset(hwc, false);

		// reset port modules
		for (RF_MODULE module = RF_MODULE_1 ; module <= RF_MODULE_4 ; ++module)
		    if (GetPortModule(module))
		    GetPortModule(module)->reset(hwc, false);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_BRICK::ProbeModules()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool RF32_BRICK::ProbeModules()
{
    Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
    enableDataBusClock(hwc, true);

    bool reinit(!getModuleMap().empty());
    // debug
    if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_BRICK[%d]::ProbeModules()", getBrickId());

    if (reinit) {
        memset(MuxModule,    0, sizeof(MuxModule));
        memset(PortModule,   0, sizeof(PortModule));
        memset(MatrixInput,  0, sizeof(MatrixInput));
        memset(MatrixOutput, 0, sizeof(MatrixInput));
        memset(MatrixGain,   0, sizeof(MatrixGain));
        memset(MatrixPort,   0, sizeof(MatrixPort));
    }

    struct ModuleConfig {
        int hwId;
        enum { NULL_MOD, RD_MUX, RD_PORT } type;
        RF_MODULE index; // module index per type (mdx), different than absolute module (any type) index (idx)
    };
    ModuleConfig configs[] = {
        { 0, ModuleConfig::RD_MUX,  RF_MODULE_2 }, // 0 = SrcMuxB
        { 1, ModuleConfig::RD_PORT, RF_MODULE_1 }, // 1 = QuadPort1
        { 2, ModuleConfig::RD_PORT, RF_MODULE_2 }, // 2 = QuadPort2
        { 3, ModuleConfig::RD_MUX,  RF_MODULE_3 }, // 3 = LOMux
        { 4, ModuleConfig::RD_PORT, RF_MODULE_3 }, // 4 = QuadPort3
        { 5, ModuleConfig::RD_PORT, RF_MODULE_4 }, // 5 = QuadPort4
        { 6, ModuleConfig::RD_MUX,  RF_MODULE_1 }  // 6 = SrcMuxA
    };

    Xseries::RF_ModuleSupportBoard &msbCfg(getConfigMod());
    // loop all module slots
    for(auto const &config : configs ) { // Look for modules 1-7 (idx 0-6)
        Xseries::RF_BrickModule &cfgMod(msbCfg.getMsbModule(config.hwId));
        RF_MODULE baseId(static_cast<RF_MODULE>(config.hwId+1)); // Convert to 1's based RF_MODULE_#
        if (reinit && !using_sim) { // TestBrick to get here, re-read module setup.
            cfgMod.setState(Xseries::RF_BrickModule::NameSimId::Reconfigurable); // Set to reconfigure rev/id info.
            cfgMod.hwProbe(hwc); // Probe the module.  This powers it up.
            cfgMod.configFinalize(hwc, Core::InstrumentConfig::Update); // Update ID and Fpga rev.
        }
        switch (config.type) {
        case ModuleConfig::RD_MUX:
            MuxModule[config.index-RF_MODULE_1] = baseId;
            if (!getModule(baseId))
                setMsbModule(new RF32_MUX_MODULE(cfgMod, (RF_BRICK)getBrickId(), config.index));
            break;

        case ModuleConfig::RD_PORT:
            PortModule[config.index-RF_MODULE_1] = baseId;
            if (!getModule(baseId))
                setMsbModule(new RF32_PORT_MODULE(cfgMod, (RF_BRICK)getBrickId(), config.index));
            break;

        default:
            break;
        }                
    }
    return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_BRICK::ConnectDIG()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// establishes connection between port module and digitizer
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_BRICK::ConnectDIG(const RF_PORT port, const unsigned short dig, const bool gain)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_BRICK[%d]::ConnectDIG(port=%d, dig=%d, gain=%d)", getBrickId(), port, dig, gain);

  // define input mux
  RF_MODULE input = RF32_PORT_MOD_PORT(port);

  // define is system or user coax
  bool sys_coax = ((dig % 2) == (getBrickId() % 2));

  // define output mux
  RF_MODULE output = (RF_MODULE)((unsigned short)((dig - 1) / 2) + (sys_coax ? 0 : 2) + RF_MODULE_1);

  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "  INPUT=%d OUTPUT=%d SYS COAX=%d\n", input, output, sys_coax);

//  // program input/output mux
//  SetIFMatrixInput(input, output);   
//  SetIFMatrixOutput(output, input);   

//  // program gain stage
//  SetIFMatrixOutputGain(output, gain);

//  // program output relays
//  ConnectIFMatrixOutput(output, sys_coax ? 1 : 2 ); 

  //Reversing the order of switching to avoid hot switching the Reed relays
  //Step 1 is to set the input switch to safe state.
  //  Step 2. is to connect the rest of the output in reverse order

  RF_MODULE outputTerm[RF32_PORT_MODULES] = { RF_MODULE_3, RF_MODULE_1, RF_MODULE_1, RF_MODULE_1 };
  SetIFMatrixInput(input, outputTerm[input-RF_MODULE_1]);     

  // program output relays
  ConnectIFMatrixOutput(output, sys_coax ? 1 : 2 ); 

  // program gain stage
  SetIFMatrixOutputGain(output, gain);


  // program gain stage
  SetIFMatrixOutputGain(output, gain);

  // program input/output mux
  SetIFMatrixOutput(output, input);   
  SetIFMatrixInput(input, output);   
  
  
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_BRICK::SetIFMatrixInput()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// programs IF input switch based on input module # (RF_MODULE_1..RF_MODULE_4) and output module # (RF_MODULE_1..RF_MODULE_4)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_BRICK::SetIFMatrixInput(const RF_MODULE input, const RF_MODULE output)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_BRICK[%d]::SetIFMatrixInput(input=%d, output=%d)", getBrickId(), input, output);

  // define RF port # (RF_PORT_1..RF_PORT_4)
  RF_PORT ports[RF32_PORT_MODULES][RF32_PORT_MODULES] = { { RF_PORT_2, RF_PORT_1, RF_PORT_3, RF_PORT_4 }, 
                                                          { RF_PORT_3, RF_PORT_4, RF_PORT_2, RF_PORT_1 }, 
                                                          { RF_PORT_3, RF_PORT_4, RF_PORT_2, RF_PORT_1 }, 
                                                          { RF_PORT_3, RF_PORT_1, RF_PORT_4, RF_PORT_2 } };

  // program input switch   RF1  RF2  RF3  RF4
  unsigned short bits[] = { 0x0, 0x2, 0x1, 0x3 };
  WriteReg16(RF32_REG_MSB_DIG_MUX_IN, (BIT(2) | bits[ports[input-RF_MODULE_1][output-RF_MODULE_1]-RF_PORT_1]) << ((input-RF_MODULE_1) * 3));

  // post delay (1ms)
  RF32DM->QueueSystemDelay ( RF32_DELAY_NON_GENERATOR_EVENT );

  // cache data
  MatrixInput[input-RF_MODULE_1] = output;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_BRICK::SetIFMatrixOutput()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// programs IF output switch based on output module # (RF_MODULE_1..RF_MODULE_4) and input module # (RF_MODULE_1..RF_MODULE_4)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_BRICK::SetIFMatrixOutput(const RF_MODULE output, const RF_MODULE input)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_BRICK[%d]::SetIFMatrixOutput(output=%d, input=%d)", getBrickId(), output, input);

  // define RF port # (RF_PORT_1..RF_PORT_4)
  RF_PORT ports[RF32_PORT_MODULES][RF32_PORT_MODULES] = { { RF_PORT_4, RF_PORT_3, RF_PORT_2, RF_PORT_1 }, 
                                                          { RF_PORT_1, RF_PORT_2, RF_PORT_4, RF_PORT_3 }, 
                                                          { RF_PORT_1, RF_PORT_2, RF_PORT_4, RF_PORT_3 }, 
                                                          { RF_PORT_1, RF_PORT_2, RF_PORT_3, RF_PORT_4 } };

  // program output switch  RF1  RF2  RF3  RF4
  unsigned short bits[] = { 0x0, 0x2, 0x1, 0x3 };
  WriteReg16(RF32_REG_MSB_DIG_MUX_OUT, (BIT(2) | bits[ports[output-RF_MODULE_1][input-RF_MODULE_1]-RF_PORT_1]) << ((output - RF_MODULE_1) * 3));

  // post delay (1ms)
  RF32DM->QueueSystemDelay ( RF32_DELAY_NON_GENERATOR_EVENT );

  // cache data
  MatrixOutput[output-RF_MODULE_1] = input;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_BRICK::SetIFMatrixOutputGain()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// programs IF matrix output gain based on output module # (RF_MODULE_1..RF_MODULE_4) and gain option
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_BRICK::SetIFMatrixOutputGain(const RF_MODULE output, bool gain)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_BRICK[%d]::SetIFMatrixOutputGain(output=%d, gain=%d)", getBrickId(), output, gain);

  // program gain stage
  WriteReg16(RF32_REG_MSB_DIG_GAIN, (BIT(3) | (gain ? BIT(0) : BIT(2) | BIT(1))) << ((output - RF_MODULE_1) << 2));

  // post delay
  RF32DM->QueueSystemDelay ( RF32_DELAY_NON_GENERATOR_EVENT );  // 1ms

  // cache data
  MatrixGain[output-RF_MODULE_1] = gain;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_BRICK::ConnectIFMatrixOutput()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// connects IF matrix output based on output module # (RF_MODULE_1..RF_MODULE_4) and port # (RF_PORT_1..RF_PORT_2) and disconnects adjacent port
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_BRICK::ConnectIFMatrixOutput(const RF_MODULE output, unsigned short port)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_BRICK[%d]::ConnectIFMatrixOutput(output=%d, port=%d)", getBrickId(), output, port);

  // connect matrix
  WriteReg16(RF32_REG_MSB_DIG, SET(port * 8 - output * 2) | CLEAR(24 - port * 8 - output * 2));

  // post delay (1ms)
  RF32DM->QueueSystemDelay ( RF32_DELAY_NON_GENERATOR_EVENT );

  // cache data
  MatrixPort[output-RF_MODULE_1][port-1] = true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_BRICK::DisconnectIFMatrixOutput()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// disconnects IF matrix output based on output module # (RF_MODULE_1..RF_MODULE_4)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_BRICK::DisconnectIFMatrixOutput(const RF_MODULE output)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_BRICK[%d]::DisconnectIFMatrixOutput(output=%d)", getBrickId(), output);

  // disconnect matrix
  WriteReg16(RF32_REG_MSB_DIG, CLEAR(8 - output * 2) | CLEAR(16 - output * 2));

  // post delay (1ms)
  RF32DM->QueueSystemDelay ( RF32_DELAY_NON_GENERATOR_EVENT );

  // cache data
  MatrixPort[output-RF_MODULE_1][0] = false;
  MatrixPort[output-RF_MODULE_1][1] = false;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_BRICK::ConnectIFOutput(const RF_PORT port)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// connects IF output relay
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_BRICK::ConnectIFOutput(const RF_PORT port)
{
	// debug
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_BRICK[%d]::ConnectIFOutput(%d)", getBrickId(), port);

	// if previously connected, disconnect first
	if (AnalogMonitorConnected)
		DisconnectIFOutput(port);

	// define input/output paths
	RF_MODULE input  = RF32_PORT_MOD_PORT(port);
	RF_MODULE output = RF_MODULE_1;									 // output mux module is alway 1 for analog ouput

	// save current I/O matrix mux for specified ports
	TempMatrixInput  = MatrixInput [input - RF_MODULE_1];
	TempMatrixOutput = MatrixOutput[0];

	// program input/output mux
	SetIFMatrixInput (input,  output);
	SetIFMatrixOutput(output, input );

	// disconnect from digitizer
	DisconnectIFMatrixOutput(output);    

	// close analog monitor relay
	WriteReg16 (RF32_REG_MSB_DIG, BIT(15) | BIT(14));

	// post delay (1ms)
	RF32DM->QueueSystemDelay ( RF32_DELAY_NON_GENERATOR_EVENT );

	// set analog connection flag
	AnalogMonitorConnected = true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_BRICK::DisconnectIFOutput(const RF_PORT port)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// connects IF output relay
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_BRICK::DisconnectIFOutput(const RF_PORT port)
{
	// debug
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_BRICK[%d]::DisconnectIFOutput(%d)", getBrickId(), port);

	// open analog monitor relay
	WriteReg16 (RF32_REG_MSB_DIG, BIT(15));

	// define input/output paths
	RF_MODULE input  = RF32_PORT_MOD_PORT(port);
	RF_MODULE output = RF_MODULE_1;									 // output mux module is alway 1 for analog ouput

	// restore input and output mux
	SetIFMatrixInput ( input,  TempMatrixInput  );
	SetIFMatrixOutput( output, TempMatrixOutput );    

	// program output relays
	ConnectIFMatrixOutput(output, 1); 

	// post delay
	RF32DM->QueueSystemDelay ( RF32_DELAY_NON_GENERATOR_EVENT );	// 1ms

	// reset analog connection flag
	AnalogMonitorConnected = false;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_BRICK::ReadMonitor()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double RF32_BRICK::ReadMonitor(const RF_BRICK_MONITOR monitor)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_BRICK[%d]::ReadMonitor(monitor=%d)", getBrickId(), monitor);

  double result = getConfigMod().readMonitor(Core::HWContext::getCurrentThreadHWContext(), monitor);

  // return value
  return result;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_BRICK::WriteReg16()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_BRICK::WriteReg16(const unsigned short address, const unsigned short value)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegBus());
    reg.write(address, value);
    IncrementRelayCounts(address, value);

  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_REGISTERS, "B%d W %04X=%04X\n", getBrickId(), (int)address, (int)value);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_BRICK::ReadReg16()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
unsigned short RF32_BRICK::ReadReg16(const unsigned short address, const unsigned short sim_value)
{
  // assume simulator value
  unsigned short value = sim_value;
  if (!using_sim) {
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      Core::Register &reg(hwc.getRegister());
      reg.setRegisterBus(getConfigMod().getRegBus());
      value = reg.read(address);
  }

  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_REGISTERS, "B%d R %04X=%04X\n", getBrickId(), (int)address, (int)value);

  // return value
  return value;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_BRICK::Dump()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_BRICK::Dump()
{
    dump(Core::HWContext::getCurrentThreadHWContext(), std::cout);
}

void RF32_BRICK::dump(Core::HWContext &hwc, std::ostream &ost, const std::string &offs)
{
  // dump mux modules
  for (RF_MODULE module = RF_MODULE_1 ; module <= RF_MODULE_3 ; ++module) {
	  RF32_MUX_MODULE* pMuxMod = GetMuxModule(module);
	  if (NULL != pMuxMod)
		  pMuxMod->dump(hwc, ost, offs);
  }

  // dump port modules
  for (RF_MODULE module = RF_MODULE_1 ; module <= RF_MODULE_4 ; ++module) {
	  RF32_PORT_MODULE* pPortMod = GetPortModule(module);
	  if (NULL != pPortMod)
		  pPortMod->dump(hwc, ost, offs);
  }

  // dump if matrix
  ost<<offs<<"  B"<<getBrickId()<<":  ";
  for (unsigned short index = 1 ; index <= 4 ; index++)
      ost<<" ["<<MatrixInput[index-1]
         <<"-"<<MatrixOutput[index-1]
         <<"-"<<(MatrixGain[index-1] ? 'G' : 'T')
         <<"-"<<(MatrixPort[index-1][0] ? 'C' : 'x')
         <<"-"<<(MatrixPort[index-1][1] ? 'C' : 'x')
         <<"]";
  ost<<std::endl;
}



// ********************************************************************************************************
// ******************************       Relay counts      ************************************************
// ********************************************************************************************************
// increment Relay count
void RF32_BRICK::IncrementRelayCounts(const unsigned short address, const unsigned short value)
{
	if(address == RF32_REG_MSB_DIG)  //Output connections Register 0x30. 1 Write Enable for each Relay
	{
		++_regWriteCount;
        unsigned eePromAddress[16] = {6,0,7,0, 5,0,1,0, 3,0,4,0, 0,0,2,0};

		for (int i = 15; i >=1; i = i - 2)// Write enable bit 15,13,11,9,7,5,3,1
		{
			if (value & (1 << i)) // WREnable
			{
				unsigned mask = (1 << (i-1));
				if (value & mask) //This bit a 1?
				{
					if ((_msbDigRegCache & mask) == 0) //is Cache 0?
					{   
						++_relayCount[eePromAddress[i-1]];
						_msbDigRegCache = _msbDigRegCache | mask;
                                                if (RF32DebugActive)
                                                        printf("RFBrick. Incrementing Relay count. Setting Cache Brick %d,\tRegister: RF32_REG_MSB_DIG,\tData: %d,\tBit: %d,\tCtrlName: %s,\tRelayName %s,\tCount: %u,\tCache: %u,\tRegWrCount: %u\n", getBrickId(), value, i - 1,
                                                                 msbRelayData[eePromAddress[int(i-1)]].ctrlName.c_str(), msbRelayData[unsigned(eePromAddress[i - 1])].relayName.c_str(), _relayCount[eePromAddress[i-1]], _msbDigRegCache, _regWriteCount); //debug
					}//increment count
				}
				else
				{
				    _msbDigRegCache = _msbDigRegCache & ~mask;
                                    if (RF32DebugActive)
                                                printf("RFBrick. Clearing Cache Brick %d,\tRegister: RF32_REG_MSB_DIG,\tData: %d,\tBit: %d,\tCtrlName: %s,\tRelayName %s,\tCount: %u,\tCache: %u,\tRegWrCount: %u\n", getBrickId(), value, i - 1,
                                                        msbRelayData[eePromAddress[int(i-1)]].ctrlName.c_str(), msbRelayData[unsigned(eePromAddress[i - 1])].relayName.c_str(), _relayCount[eePromAddress[i-1]], _msbDigRegCache, _regWriteCount); //debug

				}//Clear cache				
			}//if WrEnable
		}//Bit loop
	}//address == RF32_REG_MSB_DIG

	if(address == RF32_REG_MSB_DIG_GAIN) //1 Write Enable for 3 relays. bits 2,6,10,14 control semiconductor switches and are not counted.
	{	 
		++_regWriteCount;
		unsigned int eePromAddress[MSB_NUM_RELAYS] = {8,9,0,0, 10,11,0,0, 12,13,0,0, 14,15,0,0};  //offset location in eeprom where count is stored. K1 = 0. K2=1.....K16 = 15
        for (int i = 15; i >=3; i = i-4)   
		{
			if (value & (1 << i)) //Write Enable. 15,11,7,3
			{
				unsigned mask = (1 << (i-2));  //OpAmp Bits
				if (value & mask)  //Only increment if positive and it changed from zero. OpAmp
				{
					if ((_msbDigGainRegCache & mask) ==0) //Is this bit a 0, if so increment count and set cache
					{
						++_relayCount[eePromAddress[i-2]];
						_msbDigGainRegCache = _msbDigGainRegCache | mask;  //Set the Cache
                                                if (RF32DebugActive)
                                                        printf("RFBrick. Incrementing Relay count. Setting Cache. Brick %d,\tRegister: RF32_REG_MSB_DIG_GAIN,\tData: %d,\tBit: %d,\tCtrlName: %s, \tRelayName %s,\tCount: %u,\tCache: %u,\tRegWrCount: %u\n", getBrickId(), value, i-2,
                                                                   msbRelayData[eePromAddress[i-2]].ctrlName.c_str(), msbRelayData[eePromAddress[i-2]].relayName.c_str(), _relayCount[eePromAddress[i-2]], _msbDigGainRegCache, _regWriteCount);//debug

				    }
				}
				else 
				{	  //clear the cache
					_msbDigGainRegCache = _msbDigGainRegCache & ~mask;
                                        if (RF32DebugActive)
                                                printf("RFBrick. Clearing Cache. Brick %d,\tRegister: RF32_REG_MSB_DIG_GAIN,\tData: %d,\tBit: %d,\tCtrlName: %s,\tRelayName %s,\tCount: %u,\tCache: %u,\tRegWrCount: %u\n", getBrickId(), value, i-2,
                                                   msbRelayData[eePromAddress[i-2]].ctrlName.c_str(), msbRelayData[eePromAddress[i-2]].relayName.c_str(), _relayCount[eePromAddress[i-2]], _msbDigGainRegCache, _regWriteCount);//debug
				}
 


			    mask = (1 << (i-3)); //Gali Bits
				if  (value & mask) //Only increment if positive and it changed from zero. Gali
				{
					if ((_msbDigGainRegCache & mask) == 0 )   //if cache bit not set. increment the count and set the cache bit
					{
						++_relayCount[eePromAddress[i-3]];
						_msbDigGainRegCache = _msbDigGainRegCache | mask;   //Set the Cache
                                                if (RF32DebugActive)
                                                        printf("RFBrick. Incrementing Relay count, Setting Cache. Brick %d,\tRegister: RF32_REG_MSB_DIG_GAIN,\tData: %d,\tBit: %d,\tCtrlName: %s,\tRelayName %s,\tCount: %u,\tCache: %u,\tRegWrCount: %u\n", getBrickId(), value, i-3,
                                                                   msbRelayData[eePromAddress[i-3]].ctrlName.c_str(), msbRelayData[eePromAddress[i-3]].relayName.c_str(), _relayCount[eePromAddress[i-3]], _msbDigGainRegCache, _regWriteCount);//debug

					}
				}
				else //bit = 0 so clear the cache
				{
				    _msbDigGainRegCache = _msbDigGainRegCache & ~mask;
                                    if (RF32DebugActive)
                                        printf("RFBrick. Clearing Cache. Brick %d,\tRegister: RF32_REG_MSB_DIG_GAIN,\tData: %d,\tBit: %d,\tCtrlName: %s,\tRelayName %s,\tCount: %u,\tCache: %u,\tRegWrCount: %u\n", 
                                        getBrickId(), value, i-3,msbRelayData[eePromAddress[i-3]].ctrlName.c_str(), msbRelayData[eePromAddress[i-3]].relayName.c_str(), _relayCount[eePromAddress[i-3]], _msbDigGainRegCache, _regWriteCount );//debug
				}

			}//Write enable
		}//bit loop
	}//address == RF32_REG_MSB_DIG_GAIN
}//IncrementRelayCounts


void RF32_BRICK::LoadEEpromRelayCountData()
{
		std::vector <unsigned> relayCount;
        LTXC::Cosmos::ArrayOfOctet buf(MSB_NUM_RELAYS* sizeof(unsigned));

        LTXC::Core::Instrument *myInstr = LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(getInstrInfo().getSlotId());
        if (!myInstr) 
        {
			std::cerr << "Error: resultBuffer is nullptr after reading EEPROM for slot " << getInstrInfo().getSlotId() << "." << std::endl;
            return;
        }

        LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
        try 
        {
            LTXC::Core::Eeprom &relayCountEep(myInstr->getEeprom("relayCount"));
            relayCountEep.readArr(hwc, 0, buf);
        }
        catch (LTXC::Cosmos::BaseException &err) 
        {
            hwc.getCOut() << "**IdEeprom read error: " << err.getErrorData().getDetail() << ", " << myInstr->getEeprom("relayCount") << std::endl;
			return;
		}

        unsigned* resultBuffer = reinterpret_cast<unsigned*>(buf.getBuffer());
        if (resultBuffer == nullptr)
		{
            std::cerr << "Error: resultBuffer is nullptr after reading EEPROM for slot " << getInstrInfo().getSlotId() << "." << std::endl;
			return;
		}

		_relayCount =  std::vector<unsigned> (resultBuffer, resultBuffer + MSB_NUM_RELAYS);
}


void RF32_BRICK::WriteEEpromRelayCountData()
{
	if (RF32DebugActive) 
		for (int i = 0; i < MSB_NUM_RELAYS; ++i)
			printf("Writing Relay Count data to EEPRom. Slot: %d. EEPromIndex: %d. CtrlName: %s. RelayName %s. Count: %d.\n", getInstrInfo().getSlotId(), i, 
                 msbRelayData[i].ctrlName.c_str(), msbRelayData[i].relayName.c_str(), _relayCount[msbRelayData[i].eePromIndex]);

	LTXC::Core::Instrument *myInstr = LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(getInstrInfo().getSlotId());
	LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
	LTXC::Cosmos::ArrayOfOctet buf(reinterpret_cast<unsigned char*>(_relayCount.data()), _relayCount.size() * sizeof(unsigned), false);
	LTXC::Core::Eeprom& relayCountEep = myInstr->getEeprom("relayCount");

	try 
	{
		relayCountEep.writeArr(hwc, 0, buf);
	}
	catch (LTXC::Cosmos::BaseException& err)
	{
		hwc.getCOut() << "IdEeprom write error: " << err.getErrorData().getDetail() << ", " << myInstr->getEeprom("relayCount") << std::endl;
	}
	LTXC::Cosmos::BaseException::clearException();
}


void RF32_BRICK::SetRelayCountData(UnsignedS1D& relayCountInputData)
{
    // check for size here
    if (relayCountInputData.GetSize() != MSB_NUM_RELAYS)
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "SetRelayCountData: Input UnsignedS1D size does not match number of switches in RF32 brick", UTL_VOID, NO_SITES, "Input UnsignedS1D Size", 
                                    IntS(relayCountInputData.GetSize()), "Number of Switches Counted Per Brick", IntS(MSB_NUM_RELAYS), __FILE__, __LINE__);
        return;
    }

	for (int index = 0; index < MSB_NUM_RELAYS; ++index)
		_relayCount[index] = relayCountInputData[index];

}

void RF32_BRICK::GetRelayCountData(UnsignedS1D& relayCountOutputData)
{
    // Resize output UnsignedS1D for size of [numRelays] to return switch count of all slots passed in
    relayCountOutputData.Resize(MSB_NUM_RELAYS);
    
	for (int index = 0; index < MSB_NUM_RELAYS; ++index)
		relayCountOutputData[index] = _relayCount[index];

}
