/*************************************************************************\
* (c) Copyright 2019-2020, Cohu Inc.                                      *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
 *   by Cohu, you have no license to use or exploit this program, and all  *
 *   use, disclosure, and/or reproduction is prohibited unless authorized  *
 *   in writing by an officer of Cohu.                                     *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/
#include "reddragon_brick.h" // First include to assure can compile standalone
#include "reddragon_mux_module.h"
#include "reddragon_port_module.h"
#include "reddragon.h"
#include "XDB/Xseries/derived/registers/REDDRAGON_BRICK.h"

///////////////////////////////////////////////////////////////////////////////
//
using namespace REDDRAGON;
using namespace LTXC;
using namespace UTL;

///////////////////////////////////////////////////////////////////////////////
//
REDDRAGON_RFBRICK::REDDRAGON_RFBRICK(Xseries::RF_ModuleSupportBoard &cfg, int id):
    RFSystem::MsbBrick(cfg, id),
    _lo_mux_module(RF_MODULE_NONE), _monitor(false)
{
    memset(_mux_modules,  0, sizeof(_mux_modules));
    memset(_port_modules, 0, sizeof(_port_modules));

    if (REDDRAGONDebug & RF_DEBUG_MODULE) 
        REDDRAGON_DRIVER::getDebugLog()<<"REDDRAGON_BRICK::REDDRAGON_BRICK(brick="<<getBrickId()
                                       <<") = "<<cfg
                                       <<std::endl;
    ProbeModules();
}

///////////////////////////////////////////////////////////////////////////////
//
REDDRAGON_RFBRICK::~REDDRAGON_RFBRICK()
{
    if (REDDRAGONDebugActive)
        REDDRAGON_DEBUG(RF_DEBUG_INFO, "REDDRAGON_BRICK[%d]::~REDDRAGON_BRICK()", getBrickId());
}

bool REDDRAGON_RFBRICK::ProbeModules()
{
    LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
    enableDataBusClock(hwc, true);
    
    bool reinit(!getModuleMap().empty());

    if (REDDRAGONDebugActive)
        REDDRAGON_DEBUG(RF_DEBUG_MODULE, "REDDRAGON_BRICK[%d]::ProbeModules(), reinit=%d\n", getBrickId(), reinit);

    if (reinit) {
        _filter.clear();
        _digSwitchState.clear();
        _dsaValue.clear();        
        memset(_mux_modules,  0, sizeof(_mux_modules));
        memset(_port_modules, 0, sizeof(_port_modules));
        _lo_mux_module = RF_MODULE_NONE;
    }

    struct ModuleConfig {
        int hwId;
        enum { NULL_MOD, RD_MUX, RD_PORT, RD_LOMUX } type;
        RF_MODULE index; // module index per type (mdx), different than absolute module (any type) index (idx)
    };
    ModuleConfig configs[] = {
        { 0, ModuleConfig::RD_MUX,   RF_MODULE_2 }, // 0 = SrcMuxB
        { 1, ModuleConfig::RD_PORT,  RF_MODULE_1 }, // 1 = QuadPort1
        { 2, ModuleConfig::RD_PORT,  RF_MODULE_2 }, // 2 = QuadPort2
        { 3, ModuleConfig::RD_LOMUX, RF_MODULE_3 }, // 3 = LOMux
        { 4, ModuleConfig::RD_PORT,  RF_MODULE_3 }, // 4 = QuadPort3
        { 5, ModuleConfig::RD_PORT,  RF_MODULE_4 }, // 5 = QuadPort4
        { 6, ModuleConfig::RD_MUX,   RF_MODULE_1 }  // 6 = SrcMuxA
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
            _mux_modules[config.index-RF_MODULE_1] = baseId;
            if (!getModule(baseId))
                setMsbModule(new REDDRAGON_MUX_MODULE(cfgMod, config.index));
            break;

        case ModuleConfig::RD_LOMUX:
            _lo_mux_module = baseId;
            if (!getModule(baseId))
                setMsbModule(new REDDRAGON_MUX_MODULE(cfgMod, config.index));
            break;

        case ModuleConfig::RD_PORT:
            _port_modules[config.index-RF_MODULE_1] = baseId;
            if (!getModule(baseId))
                setMsbModule(new REDDRAGON_PORT_MODULE(cfgMod, config.index));
            break;

        default:
            break;
        }                
    }
    return true;
}

REDDRAGON_MODULE* REDDRAGON_RFBRICK::GetModule(UTL::RF_MODULE mod)
{
    return (REDDRAGON_MODULE*) getModule(mod);
}

REDDRAGON_MUX_MODULE* REDDRAGON_RFBRICK::GetMuxModule(UTL::RF_MODULE mod)
{
    if (mod == UTL::RF_MODULE_3) return GetLOMuxModule();
    unsigned idx(mod - RF_MODULE_1);
    return idx < MAX_MUX_MODULES ? static_cast<REDDRAGON_MUX_MODULE*>(getModule(_mux_modules[idx])) : 0;
}

REDDRAGON_MUX_MODULE* REDDRAGON_RFBRICK::GetLOMuxModule()
{
    return (REDDRAGON_MUX_MODULE*) getModule(_lo_mux_module);
}

REDDRAGON_PORT_MODULE* REDDRAGON_RFBRICK::GetPortModule(UTL::RF_MODULE mod)
{
    unsigned idx(mod - RF_MODULE_1);
    return idx < MAX_PORT_MODULES ? static_cast<REDDRAGON_PORT_MODULE*>(getModule(_port_modules[idx])) : 0;
}

///////////////////////////////////////////////////////////////////////////////
//
void REDDRAGON_RFBRICK::reset(LTXC::Core::HWContext &hwc, bool full)
{
    if (REDDRAGONDebugActive)
        REDDRAGON_DEBUG(RF_DEBUG_MODULE, "REDDRAGON_BRICK[%d]::Reset(full=%c)\n", getBrickId(), full ? 'T' : 'F');

    enableDataBusClock(hwc, true);

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegBus());

    // initialize IF matrix
    for (RF_MODULE module = RF_MODULE_1; module <= RF_MODULE_4; ++module) {
        setIFFilter(reg, module, RF_MSB_FILTER_LP_900MHZ);
        setIFDSA(reg, module, REDDRAGON_MODULE::DSA_ATTEN_MAX);
        connectIFOutput(reg, module, RF_IF_TO_ANALOG_MONITOR);  // the default state table says to connect the MSB outputs to the port monitor
    }

    // reset mux module
    for (RF_MODULE module(RF_MODULE_1); module <= RF_MODULE_2; ++module)
        if (GetMuxModule(module))
            GetMuxModule(module)->reset(hwc, false);

    // reset lo mux module
    if (GetLOMuxModule())
        GetLOMuxModule()->reset(hwc, false);
    
    // reset port modules
    for (RF_MODULE module = RF_MODULE_1; module <= RF_MODULE_4; ++module)
        if (GetPortModule(module))
            GetPortModule(module)->reset(hwc, false);
}

//--------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_RFBRICK::setPortIFPath(Core::HWContext &hwc, RF_MODULE mod, RF_MSB_FILTER filter, double dsa, bool useDig)
{
    if (REDDRAGON_DEBUG_ACTIVE(RF_DEBUG_HARDWARE))
        REDDRAGON_DRIVER::getDebugLog()<<"REDDRAGON_BRICK["<<getBrickId()<<"]::SetPortIFPath(module="<<mod
                                       <<",filter="<<filter<<",dsa="<<dsa<<",useDig="<<useDig
                                       <<")"<<std::endl;

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegBus());

    setIFFilter(reg, mod, filter);
    setIFDSA(reg, mod, dsa);

    connectIFOutput(reg, mod, (useDig ? RF_IF_TO_DIGITIZER : RF_IF_TO_ANALOG_MONITOR));

    hwc.usDelay() |= reg.getTag((int)(REDDRAGON_MODULE::SWITCH_DELAY*1e6)).get();
}

//--------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_RFBRICK::connectIFOutput(Core::HWContext &hwc, RF_MODULE mod, RF_IF_OUTPUT output)
{
    if (REDDRAGON_DEBUG_ACTIVE(RF_DEBUG_HARDWARE))
        REDDRAGON_DRIVER::getDebugLog()<<"REDDRAGON_BRICK["<<getBrickId()<<"]::ConnectIFOutput(module="<<mod<<",output="<<output<<")"<<std::endl;

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegBus());

    connectIFOutput(reg, mod, output);

    hwc.usDelay() |= reg.getTag((int)(REDDRAGON_MODULE::SWITCH_DELAY*1e6)).get();
}

//--------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_RFBRICK::setIFFilter(Core::HWContext &hwc, RF_MODULE mod, RF_MSB_FILTER filter)
{
    if (REDDRAGON_DEBUG_ACTIVE(RF_DEBUG_HARDWARE))
        REDDRAGON_DRIVER::getDebugLog()<<"REDDRAGON_BRICK["<<getBrickId()<<"]::SetIFFilter(module="<<mod<<",filter="<<filter<<")"<<std::endl;

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegBus());

    setIFFilter(reg, mod, filter);

    hwc.usDelay() |= reg.getTag((int)(REDDRAGON_MODULE::SWITCH_DELAY*1e6)).get();
}

//--------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_RFBRICK::setIFDSA(Core::HWContext &hwc, RF_MODULE mod, double dsa)
{
    if (REDDRAGON_DEBUG_ACTIVE(RF_DEBUG_HARDWARE))
        REDDRAGON_DRIVER::getDebugLog()<<"REDDRAGON_BRICK["<<getBrickId()<<"]::SetIFDSA(module="<<mod<<",dsa="<<dsa<<")"<<std::endl;

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegBus());

    setIFDSA(reg, mod, dsa);

    hwc.usDelay() |= reg.getTag((int)(REDDRAGON_MODULE::DSA_DELAY*1e6)).get();
}

//--------------------------------------------------------------------------------------------------------------------------------------
UTL::RF_MSB_FILTER REDDRAGON_RFBRICK::GetIFFilter(UTL::RF_MODULE module) const
{
    auto itr(_filter.find(module));
    return itr != _filter.end() ? itr->second : RF_MSB_FILTER_BYPASS;
}

int REDDRAGON_RFBRICK::GetDigSwitchState(UTL::RF_MODULE module) const
{
    auto itr(_digSwitchState.find(module));
    return itr != _digSwitchState.end() ? itr->second : -1;
}

double REDDRAGON_RFBRICK::GetIFDSA(UTL::RF_MODULE module) const
{
    auto itr(_dsaValue.find(module));
    return itr != _dsaValue.end() ? itr->second : REDDRAGON_MODULE::RF_DSA_IGNORE;
}

//--------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_RFBRICK::initialize(LTXC::Core::HWContext &hwc)
{
    reset(hwc, true);
}

void REDDRAGON_RFBRICK::shutdown(LTXC::Core::HWContext&)
{
}

//--------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_RFBRICK::Dump()
{
    if (REDDRAGONDebug & RF_DEBUG_MODULE) 
        dump(Core::HWContext::getCurrentThreadHWContext(), REDDRAGON_DRIVER::getDebugLog());
}

void REDDRAGON_RFBRICK::dump(Core::HWContext &hwc, std::ostream &ostr, const std::string &offs)
{
    std::stringstream errStr;
    if (!getConfigMod().isAlive(hwc, &errStr))
        ostr<<"ConfigErr:"<<getConfigMod()<<" == "<<errStr.str()<<std::endl;

    enableDataBusClock(hwc, true);
    hwc.usDelay().wait(); // Need to wait for any background tasks prior to dump.
    
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegBus());
    using namespace REDDRAGON_BRICK::BIG;
    unsigned sw0Dat = reg.read(MSB::SWITCH0);
    unsigned sw1Dat = reg.read(MSB::SWITCH1);
    unsigned sw4Dat = reg.read(MSB::SWITCH4);
    ostr<<offs<<"Brick "<<getBrickId()<<": MSBSwitches:"
        <<" SW0="<<std::hex<<sw0Dat<<",SW1="<<sw1Dat<<",SW4="<<sw4Dat<<std::dec
        <<", Monitor="<<_monitor<<"\n";

    for (RF_MODULE mod = RF_MODULE_1; mod <= RF_MODULE_4; ++mod)
        ostr<<offs<<" MSBIF["<<mod<<"] filter="<<GetIFFilter(mod)
            <<",dsa="<<GetIFDSA(mod)<<",output="<<GetDigSwitchState(mod)
            <<"\n";

    // dump mux modules
    for(int i(0); i < MAX_MUX_MODULES; i++) {
        RFSystem::RfModule *mod(getModule(_mux_modules[i])); 
        if (mod) mod->dump(hwc, ostr, offs);
    }

    // dump lo mux modules
    if (GetLOMuxModule())
        GetLOMuxModule()->dump(hwc, ostr, offs);

    // dump port modules
    for(int i(0); i < MAX_PORT_MODULES; i++) {
        RFSystem::RfModule *mod(getModule(_port_modules[i])); 
        if (mod) mod->dump(hwc, ostr, offs);
    }
}

//--------------------------------------------------------------------------------------------------------------------------------------
// HW programming section:
//--------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_RFBRICK::connectIFOutput(Core::Register &reg, RF_MODULE module, RF_IF_OUTPUT Output)
{
    using namespace REDDRAGON_BRICK::BIG;

    int digSwitchState;
    switch (Output) {
    case RF_IF_TO_DIGITIZER:
        _digSwitchState[module] = 1;
        digSwitchState = _digSwitchState[module];
        _monitor = false;
        switch (module) {
        case RF_MODULE_1:
            reg.write(MSB::SWITCH1, MSB::SWITCH1_CTRL_SPDT_U3_SW203_WE |
                      ((digSwitchState << MSB::SWITCH1_CTRL_SPDT_U3_SW203_OFFSET) & MSB::SWITCH1_CTRL_SPDT_U3_SW203));
            break;
            
        case RF_MODULE_2:
            reg.write(MSB::SWITCH1, MSB::SWITCH1_CTRL_SPDT_U4_SW204_WE |
                      ((digSwitchState << MSB::SWITCH1_CTRL_SPDT_U4_SW204_OFFSET) & MSB::SWITCH1_CTRL_SPDT_U4_SW204));
            break;
            
        case RF_MODULE_3:
            reg.write(MSB::SWITCH1, MSB::SWITCH1_CTRL_SPDT_U6_SW206_WE |
                      ((digSwitchState << MSB::SWITCH1_CTRL_SPDT_U6_SW206_OFFSET) & MSB::SWITCH1_CTRL_SPDT_U6_SW206));
            break;
            
        case RF_MODULE_4:
            reg.write(MSB::SWITCH1, MSB::SWITCH1_CTRL_SPDT_U8_SW208_WE |
                      ((digSwitchState << MSB::SWITCH1_CTRL_SPDT_U8_SW208_OFFSET) & MSB::SWITCH1_CTRL_SPDT_U8_SW208));
            break;
        default:
            break;
        }
        break;
        
    case RF_IF_EXTERNAL:
        _digSwitchState[module] = 0;
        digSwitchState = _digSwitchState[module];
        _monitor = false;
        switch (module) {
        case RF_MODULE_1:
            reg.write(MSB::SWITCH1, MSB::SWITCH1_CTRL_SPDT_U3_SW203_WE | ((digSwitchState << MSB::SWITCH1_CTRL_SPDT_U3_SW203_OFFSET) & MSB::SWITCH1_CTRL_SPDT_U3_SW203) |
                      MSB::SWITCH1_CTRL_SP4T_U1_SW201_WE | MSB::SWITCH1_CTRL_SP4T_U1_SW201_V1 |
                      MSB::SWITCH1_CTRL_SPDT_U2_SW202_WE | 0);
            break;
            
        case RF_MODULE_2:
            reg.write(MSB::SWITCH1, MSB::SWITCH1_CTRL_SPDT_U4_SW204_WE | ((digSwitchState << MSB::SWITCH1_CTRL_SPDT_U4_SW204_OFFSET) & MSB::SWITCH1_CTRL_SPDT_U4_SW204) |
                      MSB::SWITCH1_CTRL_SP4T_U1_SW201_WE | MSB::SWITCH1_CTRL_SP4T_U1_SW201_V1 | MSB::SWITCH1_CTRL_SP4T_U1_SW201_V2 |
                      MSB::SWITCH1_CTRL_SPDT_U2_SW202_WE | 0);
            break;
            
        case RF_MODULE_3:
            reg.write(MSB::SWITCH1, MSB::SWITCH1_CTRL_SPDT_U6_SW206_WE | ((digSwitchState << MSB::SWITCH1_CTRL_SPDT_U6_SW206_OFFSET) & MSB::SWITCH1_CTRL_SPDT_U6_SW206) |
                      MSB::SWITCH1_CTRL_SP4T_U1_SW201_WE | MSB::SWITCH1_CTRL_SP4T_U1_SW201_V2 |
                      MSB::SWITCH1_CTRL_SPDT_U2_SW202_WE | 0);
            break;
            
        case RF_MODULE_4:
            reg.write(MSB::SWITCH1, MSB::SWITCH1_CTRL_SPDT_U8_SW208_WE | ((digSwitchState << MSB::SWITCH1_CTRL_SPDT_U8_SW208_OFFSET) & MSB::SWITCH1_CTRL_SPDT_U8_SW208) |
                      MSB::SWITCH1_CTRL_SP4T_U1_SW201_WE | 0 |
                      MSB::SWITCH1_CTRL_SPDT_U2_SW202_WE | 0);
            break;
            
        default:
            break;
        }
        break;
        
    case RF_IF_TO_ANALOG_MONITOR:
        _digSwitchState[module] = 0;
        digSwitchState = _digSwitchState[module];
        _monitor = true;
        
        switch (module) {
        case RF_MODULE_1:
            reg.write(MSB::SWITCH1, MSB::SWITCH1_CTRL_SPDT_U3_SW203_WE | ((digSwitchState << MSB::SWITCH1_CTRL_SPDT_U3_SW203_OFFSET) & MSB::SWITCH1_CTRL_SPDT_U3_SW203) |
                      MSB::SWITCH1_CTRL_SP4T_U1_SW201_WE | MSB::SWITCH1_CTRL_SP4T_U1_SW201_V1 |
                      MSB::SWITCH1_CTRL_SPDT_U2_SW202_WE | MSB::SWITCH1_CTRL_SPDT_U2_SW202);
            break;
            
        case RF_MODULE_2:
            reg.write(MSB::SWITCH1, MSB::SWITCH1_CTRL_SPDT_U4_SW204_WE | ((digSwitchState << MSB::SWITCH1_CTRL_SPDT_U4_SW204_OFFSET) & MSB::SWITCH1_CTRL_SPDT_U4_SW204) |
                      MSB::SWITCH1_CTRL_SP4T_U1_SW201_WE | MSB::SWITCH1_CTRL_SP4T_U1_SW201_V1 | MSB::SWITCH1_CTRL_SP4T_U1_SW201_V2 |
                      MSB::SWITCH1_CTRL_SPDT_U2_SW202_WE | MSB::SWITCH1_CTRL_SPDT_U2_SW202);
            break;
            
        case RF_MODULE_3:
            reg.write(MSB::SWITCH1, MSB::SWITCH1_CTRL_SPDT_U6_SW206_WE | ((digSwitchState << MSB::SWITCH1_CTRL_SPDT_U6_SW206_OFFSET) & MSB::SWITCH1_CTRL_SPDT_U6_SW206) |
                      MSB::SWITCH1_CTRL_SP4T_U1_SW201_WE | MSB::SWITCH1_CTRL_SP4T_U1_SW201_V2 |
                      MSB::SWITCH1_CTRL_SPDT_U2_SW202_WE | MSB::SWITCH1_CTRL_SPDT_U2_SW202);
            break;
            
        case RF_MODULE_4:
            reg.write(MSB::SWITCH1, MSB::SWITCH1_CTRL_SPDT_U8_SW208_WE | ((digSwitchState << MSB::SWITCH1_CTRL_SPDT_U8_SW208_OFFSET) & MSB::SWITCH1_CTRL_SPDT_U8_SW208) |
                      MSB::SWITCH1_CTRL_SP4T_U1_SW201_WE | 0 |
                      MSB::SWITCH1_CTRL_SPDT_U2_SW202_WE | MSB::SWITCH1_CTRL_SPDT_U2_SW202);
            break;
            
        default:
            break;
        }
        break;
    }
}

//--------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_RFBRICK::setIFFilter(Core::Register &reg, RF_MODULE module, RF_MSB_FILTER filter)
{
    using namespace REDDRAGON_BRICK::BIG;

    _filter[module] = filter;

    static std::map<UTL::RF_MSB_FILTER, std::tuple<int, int, int, int> > tvValues =
    {
        { /* */RF_MSB_FILTER_LP_900MHZ, std::make_tuple(0, 1, 1, 1) },
        { /**/RF_MSB_FILTER_LP_1900MHZ, std::make_tuple(1, 0, 0, 0) },
        { /**/RF_MSB_FILTER_LP_2400MHZ, std::make_tuple(1, 1, 0, 1) },
        { /*    */RF_MSB_FILTER_BYPASS, std::make_tuple(0, 0, 1, 0) },
    };

    int t1v1, t1v2, t2v1, t2v2;
    std::tie(t1v1, t1v2, t2v1, t2v2) = tvValues[filter];

    switch (module) {
    case RF_MODULE_1:
        reg.write(MSB::SWITCH4, MSB::SWITCH4_CTRL_PMA_WE |
                  ((t2v1 << MSB::SWITCH4_CTRL_PMA_U17_SW217_V1_FLT_OUT_OFFSET) & MSB::SWITCH4_CTRL_PMA_U17_SW217_V1_FLT_OUT) |
                  ((t2v2 << MSB::SWITCH4_CTRL_PMA_U17_SW217_V2_FLT_OUT_OFFSET) & MSB::SWITCH4_CTRL_PMA_U17_SW217_V2_FLT_OUT));
        
        reg.write(MSB::SWITCH0, MSB::SWITCH0_CTRL_PMA_U16_SW216_FLT_IN_WE |
                  ((t1v1 << MSB::SWITCH0_CTRL_PMA_U16_SW216_V1_FLT_IN_OFFSET) & MSB::SWITCH0_CTRL_PMA_U16_SW216_V1_FLT_IN) |
                  ((t1v2 << MSB::SWITCH0_CTRL_PMA_U16_SW216_V2_FLT_IN_OFFSET) & MSB::SWITCH0_CTRL_PMA_U16_SW216_V2_FLT_IN));
        
        break;
        
    case RF_MODULE_2:
        reg.write(MSB::SWITCH4, MSB::SWITCH4_CTRL_PMB_WE |
                  ((t2v1 << MSB::SWITCH4_CTRL_PMB_U19_SW219_V1_FLT_OUT_OFFSET) & MSB::SWITCH4_CTRL_PMB_U19_SW219_V1_FLT_OUT) |
                  ((t2v2 << MSB::SWITCH4_CTRL_PMB_U19_SW219_V2_FLT_OUT_OFFSET) & MSB::SWITCH4_CTRL_PMB_U19_SW219_V2_FLT_OUT));
        
        reg.write(MSB::SWITCH0, MSB::SWITCH0_CTRL_PMB_U18_SW218_FLT_IN_WE |
                  ((t1v1 << MSB::SWITCH0_CTRL_PMB_U18_SW218_V1_FLT_IN_OFFSET) & MSB::SWITCH0_CTRL_PMB_U18_SW218_V1_FLT_IN) |
                  ((t1v2 << MSB::SWITCH0_CTRL_PMB_U18_SW218_V2_FLT_IN_OFFSET) & MSB::SWITCH0_CTRL_PMB_U18_SW218_V2_FLT_IN));
        
        break;
        
    case RF_MODULE_3:
        reg.write(MSB::SWITCH4, MSB::SWITCH4_CTRL_PMC_WE |
                  ((t2v1 << MSB::SWITCH4_CTRL_PMC_U22_SW222_V1_FLT_OUT_OFFSET) & MSB::SWITCH4_CTRL_PMC_U22_SW222_V1_FLT_OUT) |
                  ((t2v2 << MSB::SWITCH4_CTRL_PMC_U22_SW222_V2_FLT_OUT_OFFSET) & MSB::SWITCH4_CTRL_PMC_U22_SW222_V2_FLT_OUT));
        
        reg.write(MSB::SWITCH0, MSB::SWITCH0_CTRL_PMC_U20_SW220_FLT_IN_WE |
                  ((t1v1 << MSB::SWITCH0_CTRL_PMC_U20_SW220_V1_FLT_IN_OFFSET) & MSB::SWITCH0_CTRL_PMC_U20_SW220_V1_FLT_IN) |
                  ((t1v2 << MSB::SWITCH0_CTRL_PMC_U20_SW220_V2_FLT_IN_OFFSET) & MSB::SWITCH0_CTRL_PMC_U20_SW220_V2_FLT_IN));
        break;
        
    case RF_MODULE_4:
        reg.write(MSB::SWITCH4, MSB::SWITCH4_CTRL_PMD_WE |
                  ((t2v1 << MSB::SWITCH4_CTRL_PMD_U24_SW224_V1_FLT_OUT_OFFSET) & MSB::SWITCH4_CTRL_PMD_U24_SW224_V1_FLT_OUT) |
                  ((t2v2 << MSB::SWITCH4_CTRL_PMD_U24_SW224_V2_FLT_OUT_OFFSET) & MSB::SWITCH4_CTRL_PMD_U24_SW224_V2_FLT_OUT));
        
        reg.write(MSB::SWITCH0, MSB::SWITCH0_CTRL_PMD_U23_SW223_FLT_IN_WE |
                  ((t1v1 << MSB::SWITCH0_CTRL_PMD_U23_SW223_V1_FLT_IN_OFFSET) & MSB::SWITCH0_CTRL_PMD_U23_SW223_V1_FLT_IN) |
                  ((t1v2 << MSB::SWITCH0_CTRL_PMD_U23_SW223_V2_FLT_IN_OFFSET) & MSB::SWITCH0_CTRL_PMD_U23_SW223_V2_FLT_IN));
        break;

    default:
        break;
    }
}

//--------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_RFBRICK::setIFDSA(Core::Register &reg, RF_MODULE module, double value)
{
    using namespace REDDRAGON_BRICK::BIG;

    _dsaValue[module] = value;

    switch (module) {
    case RF_MODULE_1:
        reg.write(MSB::ATTEN, (MSB::ATTEN_ATEN_LE) |
                  (MSB::ATTEN_ATEN_SEL_WE | ((1 << MSB::ATTEN_ATEN_SEL_OFFSET) & MSB::ATTEN_ATEN_SEL)) |
                  (MSB::ATTEN_ATEN_DAT_WE | ((((int) (value * 4.0)) << MSB::ATTEN_ATEN_DAT_OFFSET) & MSB::ATTEN_ATEN_DAT)));
        break;
        
    case RF_MODULE_2:
        reg.write(MSB::ATTEN, (MSB::ATTEN_ATEN_LE) |
                  (MSB::ATTEN_ATEN_SEL_WE | ((2 << MSB::ATTEN_ATEN_SEL_OFFSET) & MSB::ATTEN_ATEN_SEL)) |
                  (MSB::ATTEN_ATEN_DAT_WE | ((((int) (value * 4.0)) << MSB::ATTEN_ATEN_DAT_OFFSET) & MSB::ATTEN_ATEN_DAT)));
        break;
        
    case RF_MODULE_3:
        reg.write(MSB::ATTEN, (MSB::ATTEN_ATEN_LE) |
                  (MSB::ATTEN_ATEN_SEL_WE | ((3 << MSB::ATTEN_ATEN_SEL_OFFSET) & MSB::ATTEN_ATEN_SEL)) |
                  (MSB::ATTEN_ATEN_DAT_WE | ((((int) (value * 4.0)) << MSB::ATTEN_ATEN_DAT_OFFSET) & MSB::ATTEN_ATEN_DAT)));
        break;
        
    case RF_MODULE_4:
        reg.write(MSB::ATTEN, (MSB::ATTEN_ATEN_LE) |
                  (MSB::ATTEN_ATEN_SEL_WE | ((4 << MSB::ATTEN_ATEN_SEL_OFFSET) & MSB::ATTEN_ATEN_SEL)) |
                  (MSB::ATTEN_ATEN_DAT_WE | ((((int) (value * 4.0)) << MSB::ATTEN_ATEN_DAT_OFFSET) & MSB::ATTEN_ATEN_DAT)));
        break;
        
    default:
        break;
    }
}

double REDDRAGON_RFBRICK::getIFDSA(RF_MODULE module)
{
    return _dsaValue[module];
}

//--------------------------------------------------------------------------------------------------------------------------------------
