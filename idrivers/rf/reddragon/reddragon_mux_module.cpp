/*************************************************************************\
* (c) Copyright 2019-2023 Cohu Inc.                                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "reddragon_mux_module.h" // First include to assure can compile standalone.
#include "reddragon.h"
#include "cosmlib/numeric/EngValue.h"
#include "XDB/Xseries/derived/registers/REDDRAGON_BRICK.h"
//#include <cmath>

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFINITIONS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// register bit macros
#define REDDRAGON_BIT_OUTPUT_PORT(port)      ((1 - ((port - 1) % 2)) << 3)

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using REDDRAGON::REDDRAGON_MUX_MODULE;
using namespace UTL;
using namespace LTXC;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_MUX_MODULE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_MUX_MODULE::REDDRAGON_MUX_MODULE()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
REDDRAGON_MUX_MODULE::REDDRAGON_MUX_MODULE(Xseries::RF_BrickModule &cfg, RF_MODULE id):
    REDDRAGON_MODULE(cfg,id),
    _inputMode(RF_MUX_ISOLATED)
{
    if (REDDRAGONDebug & RF_DEBUG_MODULE) 
        REDDRAGON_DRIVER::getDebugLog()<<"REDDRAGON_MUX_MODULE::REDDRAGON_MUX_MODULE(brick="<<GetBrick()
                                       <<", module="<<GetModule()<<") = "<<cfg
                                       <<std::endl;

    for (int index = 0; index < 4; ++index) {
        _gain[index] = false;
        _terminated[index] = false;
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MODULE SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_MUX_MODULE::Reset()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// initializes the entire module
// . initializes base module
// . select SGU input
// . set to port 1
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_MUX_MODULE::reset(Core::HWContext &hwc, bool full)
{
    // debug
    if (REDDRAGONDebugActive) 
        REDDRAGON_DEBUG(RF_DEBUG_MODULE, "REDDRAGON_MUX_MODULE[%d,%d]::Reset(full=%c)\n", GetBrick(), GetModule(), full ? 'T' : 'F');

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    reg.setOffs(getConfigMod().getRegOffset());

    setDigitalPotentiometer(reg, 2, 1, REDDRAGON_LO_AMP_DIG_POT_RESET_CODE);

    setInputMode(reg, RF_MUX_ISOLATED); // set to isolation mode
    setInputDSA(reg, RF_MUX_ISOLATED, DSA_ATTEN_MAX);;
    bool ports[] = { true, true, true, true };
    resetPorts(reg, ports); // Tie output to 50ohm ground.

    if (REDDRAGONHW->IsDMDx())
        doTag(hwc, REDDRAGON_DELAY_NON_GENERATOR_EVENT*1e6);
    else
        hwc.usDelay() |= reg.getTag((int)(REDDRAGON_DELAY_NON_GENERATOR_EVENT*1e6)).get();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// terminates one or all ports outputs to 50ohm ground.
void REDDRAGON_MUX_MODULE::resetPort(Core::HWContext &hwc, const bool ports[])
{
    if (REDDRAGONDebugActive) {
        std::string portStr("FFFF");
        for (int pi(0); pi < 4; ++pi)
            if (ports[pi]) portStr[pi] = 'T';
        REDDRAGON_DEBUG(RF_DEBUG_MODULE, "REDDRAGON_MUX_MODULE[%d,%d]::ResetPort(port=%s)\n",
                        GetBrick(), GetModule(), portStr.c_str());
    }

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    reg.setOffs(getConfigMod().getRegOffset());

    resetPorts(reg, ports);

    if (REDDRAGONHW->IsDMDx())
        doTag(hwc, DSA_DELAY*1e6);
    else
        hwc.usDelay() |= reg.getTag((int)(DSA_DELAY*1e6)).get();
}

void REDDRAGON_MUX_MODULE::resetPort(Core::HWContext &hwc, RF_PORT port)
{
    bool ports[] = { false, false, false, false };
    if (port != RF_PORT_ALL)  ports[port - 1] = true;
    else ports[0] = ports[1] = ports[2] = ports[3] = true;
    resetPort(hwc, ports);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_MUX_MODULE::Set(): setups both input and output paths
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_MUX_MODULE::set(Core::HWContext &hwc, RF_MUX_MODE mode, double dsa_in, RF_PORT port, double dsa_out, bool gain, bool split)
{
    if (REDDRAGONDebugActive) 
        REDDRAGON_DEBUG(RF_DEBUG_MODULE, "REDDRAGON_MUX_MODULE[%d,%d]::Set(mode=%d, dsa_in=%f, port=%d, dsa_out=%f, gain=%d, split=%d)\n",
                        GetBrick(), GetModule(), mode, dsa_in, port, dsa_out, gain, split);

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    reg.setOffs(getConfigMod().getRegOffset());

    setInputMode(reg, RF_MUX_ISOLATED); // set input dsa to max attenuation level, before changing gain selection
    setInputDSA(reg, RF_MUX_ISOLATED, DSA_ATTEN_MAX);

    // select output gain path(s)
    bool ports[4] = { false, false, false, false };
    if (port != RF_PORT_ALL) ports[port - 1] = true;
    else ports[0] = ports[1] = ports[2] = ports[3] = true;
    setOutputGain(reg, gain, ports);

    // set output dsa(s)
    setOutputDSA(reg, dsa_out, port);

    // terminates other ports if not split mode
    if (!split && port != RF_PORT_ALL) {
        bool ports[4] = { true, true, true, true };
        ports[port - 1] = false;
        resetPorts(reg, ports);
    }

    // set input
    setInputMode(reg, mode);
    setInputDSA(reg, mode, dsa_in);

    if (REDDRAGONHW->IsDMDx())
        doTag(hwc, DSA_DELAY*1e6);
    else
        hwc.usDelay() |= reg.getTag((int)(DSA_DELAY*1e6)).get();
}

//-------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_MUX_MODULE::set(Core::HWContext &hwc, RF_MUX_MODE mode, const bool ports[], double dsa_in, double dsa_out, bool gain)
{
    if (REDDRAGONDebugActive) {
        std::string portStr("FFFF");
        for (int pi(0); pi < 4; ++pi)
            if (ports[pi]) portStr[pi] = 'T';
        REDDRAGON_DEBUG(RF_DEBUG_MODULE, "REDDRAGON_MUX_MODULE[%d,%d]::Set(mode=%d, ports=%s, dsa_in=%f, dsa_out=%f, gain=%d)\n",
                        GetBrick(), GetModule(), mode, portStr.c_str(), dsa_in, dsa_out, gain);
    }

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    reg.setOffs(getConfigMod().getRegOffset());

    setInputMode(reg, RF_MUX_ISOLATED); // set input dsa to max attenuation level, before changing gain selection
    setInputDSA(reg, RF_MUX_ISOLATED, DSA_ATTEN_MAX);

    // set output
    setOutputGain(reg, gain, ports); // program output gain switch
    for (RF_PORT port = RF_PORT_1; port <= RF_PORT_4; ++port)
        if (ports[port - 1]) // program output dsa
            setOutputDSA (reg, dsa_out, port);

    // set input
    setInputMode(reg, mode);
    setInputDSA(reg, mode, dsa_in);

    if (REDDRAGONHW->IsDMDx())
        doTag(hwc, DSA_DELAY*1e6);
    else
        hwc.usDelay() |= reg.getTag((int)(DSA_DELAY*1e6)).get();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_MUX_MODULE::SetInput()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_MUX_MODULE::setInput(Core::HWContext &hwc, RF_MUX_MODE mode, double dsa)
{
    if (REDDRAGONDebugActive)
        REDDRAGON_DEBUG(RF_DEBUG_MODULE, "REDDRAGON_MUX_MODULE[%d,%d]::SetInput(mode=%d, dsa=%f)\n", 
                        GetBrick(), GetModule(), mode, dsa);

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    reg.setOffs(getConfigMod().getRegOffset());

    setInputMode(reg, mode);
    setInputDSA(reg, mode, dsa);

    if (REDDRAGONHW->IsDMDx())
        doTag(hwc, DSA_DELAY*1e6);
    else
        hwc.usDelay() |= reg.getTag((int)(DSA_DELAY*1e6)).get();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_MUX_MODULE::setInputDSA(Core::HWContext &hwc, RF_MUX_MODE mode, double dsa)
{
    if (REDDRAGONDebugActive)
        REDDRAGON_DEBUG(RF_DEBUG_MODULE, "REDDRAGON_MUX_MODULE[%d,%d]::SetInputDSA(mode=%d, dsa=%f)\n", 
                        GetBrick(), GetModule(), mode, dsa);

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    reg.setOffs(getConfigMod().getRegOffset());

    setInputDSA(reg, mode, dsa);

    if (REDDRAGONHW->IsDMDx())
        doTag(hwc, DSA_DELAY*1e6);
    else
        hwc.usDelay() |= reg.getTag((int)(DSA_DELAY*1e6)).get();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_MUX_MODULE::SetOutput()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_MUX_MODULE::setOutput(Core::HWContext &hwc, double dsa, const bool ports[], bool gain)
{
    if (REDDRAGONDebugActive) {
        std::string portStr("FFFF");
        for (int pi(0); pi < 4; ++pi)
            if (ports[pi]) portStr[pi] = 'T';
        REDDRAGON_DEBUG(RF_DEBUG_MODULE, "REDDRAGON_MUX_MODULE[%d,%d]::SetOutput(port=%s,dsa=%f,gain=%d)\n",
                        GetBrick(), GetModule(), portStr.c_str(), dsa, gain);
    }

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    reg.setOffs(getConfigMod().getRegOffset());

    setOutputGain(reg, gain, ports); // program output gain switch
    for (RF_PORT port = RF_PORT_1; port <= RF_PORT_4; ++port)
        if (ports[port - 1]) // program output dsa
            setOutputDSA (reg, dsa, port);

    if (REDDRAGONHW->IsDMDx())
        doTag(hwc, DSA_DELAY*1e6);
    else
        hwc.usDelay() |= reg.getTag((int)(DSA_DELAY*1e6)).get();
}

void REDDRAGON_MUX_MODULE::setOutput(Core::HWContext &hwc, double dsa, RF_PORT port, bool gain)
{
    bool ports[4] = {false, false, false, false};
    if (port != RF_PORT_ALL) ports[port - 1] = true;
    else ports[0] = ports[1] = ports[2] = ports[3] = true;
    setOutput(hwc, dsa, ports, gain);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_MUX_MODULE::SetOutputDSA()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_MUX_MODULE::setOutputDSA(Core::HWContext &hwc, double dsa, RF_PORT port)
{
    if (REDDRAGONDebugActive) 
        REDDRAGON_DEBUG(RF_DEBUG_MODULE, "REDDRAGON_MUX_MODULE[%d,%d]::SetOutputDSA(dsa=%f, port=%d)\n", 
                        GetBrick(), GetModule(), dsa, port);

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    reg.setOffs(getConfigMod().getRegOffset());

    setOutputDSA(reg, dsa, port);

    if (REDDRAGONHW->IsDMDx())
        doTag(hwc, DSA_DELAY*1e6);
    else
        hwc.usDelay() |= reg.getTag((int)(DSA_DELAY*1e6)).get();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DCV SUPPORT :: 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_MUX_MODULE::flipSwitch(Core::HWContext &hwc, RF_MUX_SWITCH switch_)
{
    if (REDDRAGONDebugActive)
        REDDRAGON_DEBUG(RF_DEBUG_MODULE, "REDDRAGON_MUX_MODULE[%d,%d]::FlipSwitch(switch=%d)\n", GetBrick(), GetModule(), switch_);

    struct switchInfo {
        unsigned short address;
        unsigned short bit;
        unsigned short we_bit;
    };
    using namespace REDDRAGON_BRICK::MUX_ONLY::RF;
    static std::map<RF_MUX_SWITCH, switchInfo> switchMap
    {
        {RF_MUX_U11, {D_IN_MODE, D_IN_MODE_SW111, D_IN_MODE_SW111_WE}},
        {RF_MUX_U12, {D_IN_MODE, D_IN_MODE_SW112, D_IN_MODE_SW112_WE}},
        {RF_MUX_U16, {D_IN_MODE, D_IN_MODE_SW116, D_IN_MODE_SW116_WE}},

        {RF_MUX_U29, {D_OUT_MODE1, D_OUT_MODE1_SW129, D_OUT_MODE1_SW129_WE}},            //Port 1
        {RF_MUX_U25, {D_OUT_MODE1, D_OUT_MODE1_SW125, D_OUT_MODE1_J1_WE}},
        {RF_MUX_U26, {D_OUT_MODE1, D_OUT_MODE1_SW126, D_OUT_MODE1_J1_WE}},
        {RF_MUX_U28, {D_OUT_MODE1, D_OUT_MODE1_SW128, D_OUT_MODE1_J1_WE}},

        {RF_MUX_U34, {D_OUT_MODE1, D_OUT_MODE1_SW134, D_OUT_MODE1_SW134_WE}},            //Port 2
        {RF_MUX_U30, {D_OUT_MODE1, D_OUT_MODE1_SW130, D_OUT_MODE1_J2_WE}},
        {RF_MUX_U31, {D_OUT_MODE1, D_OUT_MODE1_SW131, D_OUT_MODE1_J2_WE}},
        {RF_MUX_U33, {D_OUT_MODE1, D_OUT_MODE1_SW133, D_OUT_MODE1_J2_WE}},

        {RF_MUX_U39, {D_OUT_MODE2, D_OUT_MODE2_SW139, D_OUT_MODE2_SW139_WE}},            //Port 3
        {RF_MUX_U35, {D_OUT_MODE2, D_OUT_MODE2_SW135, D_OUT_MODE2_J3_WE}},
        {RF_MUX_U36, {D_OUT_MODE2, D_OUT_MODE2_SW136, D_OUT_MODE2_J3_WE}},
        {RF_MUX_U38, {D_OUT_MODE2, D_OUT_MODE2_SW138, D_OUT_MODE2_J3_WE}},

        {RF_MUX_U44, {D_OUT_MODE2, D_OUT_MODE2_SW144, D_OUT_MODE2_SW144_WE}},             //Port 4
        {RF_MUX_U40, {D_OUT_MODE2, D_OUT_MODE2_SW140, D_OUT_MODE2_J4_WE}},
        {RF_MUX_U41, {D_OUT_MODE2, D_OUT_MODE2_SW141, D_OUT_MODE2_J4_WE}},
        {RF_MUX_U43, {D_OUT_MODE2, D_OUT_MODE2_SW143, D_OUT_MODE2_J4_WE}}
    };

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    reg.setOffs(getConfigMod().getRegOffset());

    auto swItr(switchMap.find(switch_));
    if (swItr == switchMap.end()) {
        std::cout<<"****REDDRAGON_PORT_MODULE["<<GetBrick()<<","<<GetModule()<<"]::flipSwitch(switch="<<switch_<<") ****Invalid switch"<<std::endl;
        return;
    }

    // read register
    unsigned short value = reg.read(swItr->second.address);

    // flip bit, xor it.
    value ^= swItr->second.bit;

    // write register (forcing write enable bit)
    reg.write(swItr->second.address, value | swItr->second.we_bit);

    if (REDDRAGONHW->IsDMDx())
        doTag(hwc, SWITCH_DELAY*1e6);
    else
        hwc.usDelay() |= reg.getTag((int)(SWITCH_DELAY*1e6)).get();
}

//----------------------------------------------------------------------------------------------------------------------------------
//----------------------------------------------------------------------------------------------------------------------------------
// HW level access methods.
//--------------------------------------------------------------------------------------------------------
void REDDRAGON_MUX_MODULE::setInputMode(Core::Register &reg, RF_MUX_MODE mode)
{
    using namespace REDDRAGON_BRICK::MUX_ONLY::RF;
    static unsigned short bits[RF_MUX_MODE_NUM] = { // define input mode bits
        D_IN_MODE_SW116,                                     // RF_MUX_ISOLATED
        D_IN_MODE_SW111 | D_IN_MODE_SW116,                   // RF_MUX_INPUT_A
        D_IN_MODE_SW111,                                     // RF_MUX_INPUT_B
        D_IN_MODE_SW111,                                     // RF_MUX_2TONE
        0x0,                                                 // RF_MUX_OTHER_BRICK
        D_IN_MODE_SW112,                                     // RF_MUX_LO_MUX
        D_IN_MODE_SW112 | D_IN_MODE_SW116,                   // RF_MUX_OTHER_MUX
        D_IN_MODE_SW116,                                     // RF_MUX_HMM - J5 to J6. J7 & J8 isolated
        D_IN_MODE_SW112                                      // RF_MUX_TERM - presents 50 Ohm load on LO
    };

    if (mode < RF_MUX_MODE_NUM) {// program input mode
        reg.write(D_IN_MODE, D_IN_MODE_SW116_WE | D_IN_MODE_SW115_WE | D_IN_MODE_SW112_WE | D_IN_MODE_SW111_WE | bits[mode]);
        _inputMode = mode; // save to local cache
    }
}

//--------------------------------------------------------------------------------------------------------
void REDDRAGON_MUX_MODULE::setInputDSA(Core::Register &reg, RF_MUX_MODE mode, double dsa)
{
    switch (mode) { // program input DSA5 and/or DSA6
    case RF_MUX_INPUT_A:
        setSingleDSA(reg, RD_DSA_5, dsa);
        break;
    case RF_MUX_INPUT_B:
        setSingleDSA(reg, RD_DSA_6, dsa);
        break;
    default:
        setSingleDSA(reg, RD_DSA_5, dsa);
        setSingleDSA(reg, RD_DSA_6, dsa);
        break;
    }
}

//--------------------------------------------------------------------------------------------------------
double REDDRAGON_MUX_MODULE::getInputDSA(RF_MUX_MODE mode)
{
    double dsaVal(RF_DSA_IGNORE);
    switch (mode) { // program input DSA5 and/or DSA6
    case RF_MUX_INPUT_A:
        dsaVal = GetDSA(RD_DSA_5);
        break;
    case RF_MUX_INPUT_B:
        dsaVal = GetDSA(RD_DSA_6);
        break;
    default:
        break;
    }
    return dsaVal;
}

//--------------------------------------------------------------------------------------------------------
void REDDRAGON_MUX_MODULE::setOutputDSA(Core::Register &reg, double dsa, RF_PORT port)
{
    switch (port) { // program output dsa(s)
    case RF_PORT_ALL:
        setSingleDSA(reg, RD_DSA_1, dsa);
        setSingleDSA(reg, RD_DSA_2, dsa);
        setSingleDSA(reg, RD_DSA_3, dsa);
        setSingleDSA(reg, RD_DSA_4, dsa);
        break;
    case RF_PORT_1:
        setSingleDSA(reg, RD_DSA_1, dsa);
        break;
    case RF_PORT_2:
        setSingleDSA(reg, RD_DSA_2, dsa);
        break;
    case RF_PORT_3:
        setSingleDSA(reg, RD_DSA_3, dsa);
        break;
    case RF_PORT_4:
        setSingleDSA(reg, RD_DSA_4, dsa);
        break;
    default:
        break;
    }
}

//--------------------------------------------------------------------------------------------------------
double REDDRAGON_MUX_MODULE::getOutputDSA(RF_PORT port)
{
    double dsaVal(RF_DSA_IGNORE);
    switch (port) { // program output dsa(s)
    case RF_PORT_1:
        dsaVal = GetDSA(RD_DSA_1);
        break;
    case RF_PORT_2:
        dsaVal = GetDSA(RD_DSA_2);
        break;
    case RF_PORT_3:
        dsaVal = GetDSA(RD_DSA_3);
        break;
    case RF_PORT_4:
        dsaVal = GetDSA(RD_DSA_4);
        break;
    default:
        break;
    }
    return dsaVal;
}

//--------------------------------------------------------------------------------------------------------
void REDDRAGON_MUX_MODULE::resetPorts(Core::Register &reg, const bool ports[])
{
    using namespace REDDRAGON_BRICK::MUX_ONLY::RF;
    static unsigned short disconnectPort[] = {
        D_OUT_MODE1_SW129_WE,                       // RF_PORT_1
        D_OUT_MODE1_SW134_WE,                       // RF_PORT_2
        D_OUT_MODE2_SW139_WE,                       // RF_PORT_3
        D_OUT_MODE2_SW144_WE                        // RF_PORT_4
    };
    static unsigned short terminateGain[] = {
      //SW1 (128, 133, 138, 143) (Left-most gain switch)
      //SW2 (126, 131, 136, 141)
      //SW3 (125, 130, 135, 140)
      // WE                     //SW1            //SW2                //SW3
        (D_OUT_MODE1_J1_WE |       0         | D_OUT_MODE1_SW126 |      0        ),         // RF_PORT_1
        (D_OUT_MODE1_J2_WE |       0         | D_OUT_MODE1_SW131 |      0        ),         // RF_PORT_2
        (D_OUT_MODE2_J3_WE |       0         | D_OUT_MODE2_SW136 |      0        ),         // RF_PORT_3
        (D_OUT_MODE2_J4_WE |       0         | D_OUT_MODE2_SW141 |      0        )          // RF_PORT_4
    };

    unsigned dmode1(0), dmode2(0); // HW is organized for Port1/2 on MODE1, Port3/4 on MODE2.
    for (int pi = 0; pi < 4; pi++) 
        if (ports[pi]) {
            if (pi < 2) dmode1 |= (disconnectPort[pi] | terminateGain[pi]);
            else        dmode2 |= (disconnectPort[pi] | terminateGain[pi]);
            _terminated[pi] = true;
            _gain[pi]       = false;
            
            setOutputDSA(reg, DSA_ATTEN_MAX, (RF_PORT)(RF_PORT_1 + pi));
        }

    if (dmode1) reg.write(D_OUT_MODE1, dmode1); // Only write D_OUT_MODEx that has data to write.
    if (dmode2) reg.write(D_OUT_MODE2, dmode2);
}

//--------------------------------------------------------------------------------------------------------
void REDDRAGON_MUX_MODULE::setOutputGain(Core::Register &reg, bool gain, const bool ports[])
{
    // Note: For Port-1, following will be programmed, if (gain == True ): SW129=1, SW125=1, SW126=1, SW128=1 in D_OUT_MODE1
    //                                                 if (gain == False): SW129=1, SW125=0, SW126=0, SW128=0 in D_OUT_MODE1
    using namespace REDDRAGON_BRICK::MUX_ONLY::RF;
    static unsigned short portsToEnable[] = {
        D_OUT_MODE1_SW129_WE | D_OUT_MODE1_SW129,   // RF_PORT_1
        D_OUT_MODE1_SW134_WE | D_OUT_MODE1_SW134,   // RF_PORT_2
        D_OUT_MODE2_SW139_WE | D_OUT_MODE2_SW139,   // RF_PORT_3
        D_OUT_MODE2_SW144_WE | D_OUT_MODE2_SW144    // RF_PORT_4
    };
    static unsigned short gainOn[] = {
        D_OUT_MODE1_J1_WE | D_OUT_MODE1_SW125 | D_OUT_MODE1_SW128,
        D_OUT_MODE1_J2_WE | D_OUT_MODE1_SW130 | D_OUT_MODE1_SW133,
        D_OUT_MODE2_J3_WE | D_OUT_MODE2_SW135 | D_OUT_MODE2_SW138,
        D_OUT_MODE2_J4_WE | D_OUT_MODE2_SW140 | D_OUT_MODE2_SW143
    };
    static unsigned short gainOff[] = {
        D_OUT_MODE1_J1_WE,   
        D_OUT_MODE1_J2_WE, 
        D_OUT_MODE2_J3_WE,  
        D_OUT_MODE2_J4_WE  
    };
    
    unsigned dmode1(0), dmode2(0); // HW is organized for Port1/2 on MODE1, Port3/4 on MODE2.
    for (int pi = 0; pi < 4; pi++) 
        if (ports[pi]) {
            if (pi < 2) dmode1 |= portsToEnable[pi] | ((gain) ? gainOn[pi] : gainOff[pi]);
            else        dmode2 |= portsToEnable[pi] | ((gain) ? gainOn[pi] : gainOff[pi]);
            _terminated[pi] = false;
            _gain[pi]       = gain;
        }

    if (dmode1) reg.write(D_OUT_MODE1, dmode1); // Only write D_OUT_MODEx that has data to write.
    if (dmode2) reg.write(D_OUT_MODE2, dmode2);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_MUX_MODULE::Dump()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_MUX_MODULE::Dump()
{
    if (REDDRAGONDebug & RF_DEBUG_MODULE) 
        dump(Core::HWContext::getCurrentThreadHWContext(), REDDRAGON_DRIVER::getDebugLog());
}

void REDDRAGON_MUX_MODULE::dump(Core::HWContext &hwc, std::ostream &ostr, const std::string &offs)
{
    std::stringstream errStr;
    if (!getConfigMod().isAlive(hwc, &errStr))
        ostr<<"ConfigErr:Brick"<<GetBrick()<<":"<<getConfigMod()<<" == "<<errStr.str()<<std::endl;

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    using namespace REDDRAGON_BRICK::MUX_ONLY::RF;
    reg.setOffs(getConfigMod().getRegOffset());
    unsigned int d_in_mode   = reg.read(D_IN_MODE);
    unsigned int d_out_mode1 = reg.read(D_OUT_MODE1);
    unsigned int d_out_mode2 = reg.read(D_OUT_MODE2);

    if ((d_in_mode == 0xffff) && (d_out_mode1 == 0xffff) && (d_out_mode2 == 0xffff) && !getConfigMod().doesExist())
        return; // No need to print more than the configErr.

    ostr<<offs<<"B"<<GetBrick()<<"M"<<GetModule()
        <<": ["<<(d_in_mode & D_IN_MODE_SW116? 'S' : 'T')
        <<"-"  <<(d_in_mode & D_IN_MODE_SW115? 'S' : 'T')
        <<"-"  <<(d_in_mode & D_IN_MODE_SW112? 'S' : 'T')
        <<"-"  <<(d_in_mode & D_IN_MODE_SW111? 'S' : 'T')
        <<"-"  <<(d_out_mode1 & D_OUT_MODE1_SW129? 'S' : 'T')
        <<"-"  <<(d_out_mode1 & D_OUT_MODE1_SW125? 'S' : 'T')
        <<"-"  <<(d_out_mode1 & D_OUT_MODE1_SW126? 'S' : 'T')
        <<"-"  <<(d_out_mode1 & D_OUT_MODE1_SW128? 'S' : 'T')
        <<"-"  <<(d_out_mode1 & D_OUT_MODE1_SW134? 'S' : 'T')
        <<"-"  <<(d_out_mode1 & D_OUT_MODE1_SW130? 'S' : 'T')
        <<"-"  <<(d_out_mode1 & D_OUT_MODE1_SW133? 'S' : 'T')
        <<"-"  <<(d_out_mode1 & D_OUT_MODE1_SW131? 'S' : 'T')
        <<"-"  <<(d_out_mode2 & D_OUT_MODE2_SW139? 'S' : 'T')
        <<"-"  <<(d_out_mode2 & D_OUT_MODE2_SW135? 'S' : 'T')
        <<"-"  <<(d_out_mode2 & D_OUT_MODE2_SW136? 'S' : 'T')
        <<"-"  <<(d_out_mode2 & D_OUT_MODE2_SW138? 'S' : 'T')
        <<"-"  <<(d_out_mode2 & D_OUT_MODE2_SW144? 'S' : 'T')
        <<"-"  <<(d_out_mode2 & D_OUT_MODE2_SW140? 'S' : 'T')
        <<"-"  <<(d_out_mode2 & D_OUT_MODE2_SW141? 'S' : 'T')
        <<"-"  <<(d_out_mode2 & D_OUT_MODE2_SW143? 'S' : 'T')
        <<"]\n";
        
    const char* input = "TAB2NLOH5?";
    ostr<<offs<<" [Input:"<<(char)input[_inputMode<10?_inputMode:9];  // input
    ostr<<"] [Output:";
    const char *sep="";
    for(int i(0); i < 4; ++i, sep=",")
        ostr<<sep<<!_terminated[i];
    ostr<<"] [Gain:"; sep="";
    for(int i(0); i < 4; ++i, sep=",")
        ostr<<sep<<_gain[i];
    ostr<<"] [DSA:"; sep="";
    for(int i(RD_DSA_1); i <= RD_DSA_6; ++i, sep=",")
        ostr<<sep<<GetDSA(i);
    ostr<<"]"<<std::endl;
}
