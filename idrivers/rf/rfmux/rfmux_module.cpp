/*************************************************************************\
* (c) Copyright 2023, Cohu Inc.                                           *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "rfmux_module.h" // First include to assure can compile standalone.
#include "rfmux_driver.h"
#include "rfmux_config.h"

#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"

#include "support_lib/rf_config/RFConfigManager.h"
#include "testerbus/manager/TesterBusIf.h"
#include "XDB/Xseries/derived/registers/RFMUX_BRICK.h"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace RFMUX;
using namespace UTL;
using namespace LTXC;
using namespace RFMUX_BRICK::MUX_ONLY::RFPX;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CONSTANTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
const double RFMUX::RFMUX_MODULE::SWITCH_DELAY  = 1e-3;
const double RFMUX::RFMUX_MODULE::DSA_DELAY     = 1e-3;
const double RFMUX::RFMUX_MODULE::DSA_ATTEN_MAX = 31.75;
const double RFMUX::RFMUX_MODULE::RF_DSA_IGNORE = (double)FloatS(UTL_VOID);
const short  RFMUX::RFMUX_MODULE::TOTAL_DSAS = 8;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_MODULE::RFMUX_MODULE()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RFMUX_MODULE::RFMUX_MODULE(Xseries::RF_BrickModule &cfg):
    RFSystem::MsbModule(cfg, cfg.getModNum()+1)
{

    if (RFMUX_DRIVER::IsDebugPrintActive())
        RFMUX_DRIVER::GetDebugLog() << "RFMUX_MODULE::RFMUX_MODULE(module=" << GetModule() << ")"  << std::endl;

}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_MODULE::~RFMUX_MODULE()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RFMUX_MODULE::~RFMUX_MODULE()
{

    if (RFMUX_DRIVER::IsDebugPrintActive())
        RFMUX_DRIVER::GetDebugLog() << "RFMUX_MODULE::~RFMUX_MODULE(module=" << GetModule() << ")"  << std::endl;

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_MODULE::GetBrick()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF_BRICK RFMUX_MODULE::GetBrick() const
{
    RFSystem::HwConfigTable::InstrHelper *iHlpr(RFSystem::HwConfigTable::get().getHelper(getConfigMod().getInstrInfo().getRsrcId()));
    if (iHlpr)
        return (RF_BRICK) iHlpr->getConfigTypeId();

    return RF_BRICK_NONE;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_MODULE::GetModule()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF_MODULE RFMUX_MODULE::GetModule() const
{
    return (RF_MODULE)getModuleId();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_MODULE::reset()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUX_MODULE::reset(Core::HWContext &hwc, RFMUX_MOD_SECTION modSection, bool full)
{
    // Resets the entire module section:
    // -> Sets 4 to 1 input to BYPASS
    // -> Sets 4 to 1 Mux to first position
    // -> Sets 2 to 1 switches to Mux state
    // -> Sets DSAs to max attenuation

    if (RFMUX_DRIVER::IsDebugPrintActive())
        RFMUX_DRIVER::GetDebugLog() << "RFMUX_MODULE::reset(module=" << GetModule() << ", section= " << modSection << ")"  << std::endl;

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    reg.setOffs(getConfigMod().getRegOffset());

    //Pick Register based on Mod Section
    //P_SWITCH_A = J9 input section, P_SWITCH_B = J10 input section
    unsigned registerToWrite = 0;
    if (modSection == RFMUX_MOD_SECTION_1)
        registerToWrite = P_SWITCH_A;
    else
        registerToWrite = P_SWITCH_B;

    unsigned dataToWrite = 0;

    //loop all 4 output legs
    for (int i = 0; i < 4; i++)
    {
        RF_PORT port = static_cast<RF_PORT>(i + 1);
        
        // 2 to 1s to mux path (default)
        dataToWrite |= get2to1SwitchBits(modSection, port, /*useSplitPath?*/false);
    
        //set DSA to max atten
        setDSA(hwc, modSection, port, DSA_ATTEN_MAX);
    }

    //input 4 to 1 to BYPASS
    dataToWrite |= getInput4to1SwitchBits(modSection, RF_MUX_BYPASS);

    //mux 4 to 1 to first leg
    dataToWrite |= getMux4to1SwitchBits(modSection, RF_PORT_1);

    // register write to update HW
    reg.write(registerToWrite, dataToWrite);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_MODULE::reset()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUX_MODULE::reset(Core::HWContext &hwc, bool full)
{
    reset(hwc, RFMUX_MOD_SECTION_1, full);
    reset(hwc, RFMUX_MOD_SECTION_2, full);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_MODULE::resetPorts()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUX_MODULE::resetPorts(Core::HWContext &hwc, RFMUX_MOD_SECTION section, std::vector<bool> portsSelected)
{
    // Resets the mux outputs specified in portsSelected
    // -> Sets 2 to 1 switch to Mux state
    // -> Sets DSA to max attenuation

    if (section != RFMUX_MOD_SECTION_1 && section != RFMUX_MOD_SECTION_2)
    {
        std::cout << "Error in resetPorts: Invalid Module Section passed in." << std::endl;
        return;
    }

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    reg.setOffs(getConfigMod().getRegOffset());

    //Pick Register based on Mod Section
    unsigned registerToWrite = 0;
    if (section == RFMUX_MOD_SECTION_1)
        registerToWrite = P_SWITCH_A;
    else
        registerToWrite = P_SWITCH_B;

    unsigned dataToWrite = 0;

    for (int i = 0; i < portsSelected.size(); i++)
    {
        if (portsSelected[i])
        {
            RF_PORT port = static_cast<RF_PORT>(i + 1);
            // 2 to 1 to mux path (default)
            dataToWrite |= get2to1SwitchBits(section, port, /*useSplitPath?*/false);

            //set DSA to max atten
            setDSA(hwc, section, port, DSA_ATTEN_MAX);
        }
    }

    // reg write sets all selected ports 2 to 1 to default mux path
    reg.write(registerToWrite, dataToWrite);
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_MODULE::resetPort()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUX_MODULE::resetPort(Core::HWContext &hwc, RFMUX_MOD_SECTION modSection, RF_PORT port)
{
    std::vector<bool> portsSelected = { false, false, false, false };
    if (port != RF_PORT_ALL)  portsSelected[port - 1] = true;
    else portsSelected[0] = portsSelected[1] = portsSelected[2] = portsSelected[3] = true;

    resetPorts(hwc, modSection, portsSelected);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_MODULE::GetDSA()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double RFMUX_MODULE::GetDSA(int id) const
{
    auto itr(_dsaCache.find(id));
    return (itr != _dsaCache.end()) ? itr->second : RF_DSA_IGNORE;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_MODULE::setSingleDSA()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUX_MODULE::setSingleDSA(Core::Register &reg, unsigned dsaIndex, double dsa)
{ 
     if (RFMUX_DRIVER::IsDebugPrintActive())
        RFMUX_DRIVER::GetDebugLog() << "RFMUX_MODULE(module=" << getModuleId() << ")::SetSingleDSA(DSA_" 
        << dsaIndex << " set to " << dsa << ")" << std::endl;

    //if an ignore value was passed, do not set DSA. This can be a converted FloatS(UTL_VOID) or the use of the constant itself
    if (dsa == RF_DSA_IGNORE)
        return;

    if (dsaIndex < 1 || dsaIndex > TOTAL_DSAS) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid DSA index", UTL_VOID, NO_SITES, "Module", IntS(getModuleId()), "DSA", UnsignedS(dsaIndex), "Value", FloatS(dsa), __FILE__, __LINE__);
        return;
    }
    // check dsa value
    if (dsa < 0.0 || dsa > DSA_ATTEN_MAX) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid DSA value", UTL_VOID, NO_SITES, "Module", IntS(getModuleId()), "DSA", UnsignedS(dsaIndex), "Value", FloatS(dsa), __FILE__, __LINE__);
        return;
    }

    using namespace RFMUX_BRICK::MOD_ONLY::RFPX; // Using module independent addressing.
    // dsa register lsb = 0.5dB. 64 codes. regVal = dsa*2.0,
    reg.write(ATTEN, ((ATTEN_LE) | 
                      (ATTEN_SEL_WE | ((dsaIndex << ATTEN_SEL_OFFSET) & ATTEN_SEL)) |
                      (ATTEN_DAT_WE | ((((int)(dsa * 2.0)) << ATTEN_DAT_OFFSET) & ATTEN_DAT))));

    _dsaCache[dsaIndex] = ((int)(dsa * 2.0)) / 2.0;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_MODULE::getInputSwitchBits()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
unsigned short RFMUX_MODULE::getInput4to1SwitchBits (RFMUX_MOD_SECTION section, RF_MUX_MODE inputMode)
{

    if (inputMode != RF_MUX_MUX_PATH && inputMode != RF_MUX_SPLIT_PATH && inputMode != RF_MUX_BYPASS)
    {
        std::cout << "Invalid inputMode " << EnumS<RF_MUX_MODE>(inputMode) << " passed in to getInput4to1SwitchBits!!" << std::endl;
        return 0;
    }
    
    /////////////////
    //Input 4 to 1
    static unsigned short inputModeBits_ModSection1[3] = 
    {
            P_SWITCH_A_SW4_IN1_WE,                                                    // RF_MUX_BYPASS
            P_SWITCH_A_SW4_IN1_WE | P_SWITCH_A_SW4_IN1_CV1 | P_SWITCH_A_SW4_IN1_CV2,  // RF_MUX_SPLIT_PATH
            P_SWITCH_A_SW4_IN1_WE | P_SWITCH_A_SW4_IN1_CV1,                           // RF_MUX_MUX_PATH
    };
    static unsigned short inputModeBits_ModSection2[3] = 
    {
            P_SWITCH_B_SW4_IN2_WE,                                                     // RF_MUX_BYPASS
            P_SWITCH_B_SW4_IN2_WE | P_SWITCH_B_SW4_IN2_CV1 | P_SWITCH_B_SW4_IN2_CV2,   // RF_MUX_SPLIT_PATH
            P_SWITCH_B_SW4_IN2_WE | P_SWITCH_B_SW4_IN2_CV1,                            // RF_MUX_MUX_PATH
    };

    int idx = (inputMode == RF_MUX_BYPASS? 0 : (inputMode == RF_MUX_SPLIT_PATH? 1 : 2));

    if (section == RFMUX_MOD_SECTION_1)
        return inputModeBits_ModSection1[idx];
    else
        return inputModeBits_ModSection2[idx];
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_MODULE::get2to1SwitchBits()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
unsigned short RFMUX_MODULE::get2to1SwitchBits (RFMUX_MOD_SECTION section, RF_PORT port, bool usingSplitPath)
{
    ////////////////////////
    // Mod Section 1 bits
    // Mux Path
    static unsigned short mux2to1SwitchBits_ModSection1_Mux[RFMUX_MOD_PORTS_PER_SECTION] = 
    {
            P_SWITCH_A_SW2_1_WE,                       // RF_PORT_1
            P_SWITCH_A_SW2_2_WE,                       // RF_PORT_2
            P_SWITCH_A_SW2_3_WE | P_SWITCH_A_SW2_3,    // RF_PORT_3
            P_SWITCH_A_SW2_4_WE | P_SWITCH_A_SW2_4     // RF_PORT_4
    };
    // Split Path
    static unsigned short mux2to1SwitchBits_ModSection1_Split[RFMUX_MOD_PORTS_PER_SECTION] = 
    {
            P_SWITCH_A_SW2_1_WE | P_SWITCH_A_SW2_1,    // RF_PORT_1
            P_SWITCH_A_SW2_2_WE | P_SWITCH_A_SW2_2,    // RF_PORT_2
            P_SWITCH_A_SW2_3_WE,                       // RF_PORT_3
            P_SWITCH_A_SW2_4_WE                        // RF_PORT_4
    };
    
    ////////////////////////
    // Mod Section 2 bits
    // Mux Path
    static unsigned short mux2to1SwitchBits_ModSection2_Mux[RFMUX_MOD_PORTS_PER_SECTION] = 
    {
            P_SWITCH_B_SW2_5_WE,                       // RF_PORT_1
            P_SWITCH_B_SW2_6_WE,                       // RF_PORT_2
            P_SWITCH_B_SW2_7_WE | P_SWITCH_B_SW2_7,    // RF_PORT_3
            P_SWITCH_B_SW2_8_WE | P_SWITCH_B_SW2_8     // RF_PORT_4
    };
    // Split Path
    static unsigned short mux2to1SwitchBits_ModSection2_Split[RFMUX_MOD_PORTS_PER_SECTION] = 
    {
            P_SWITCH_B_SW2_5_WE | P_SWITCH_B_SW2_5,    // RF_PORT_1
            P_SWITCH_B_SW2_6_WE | P_SWITCH_B_SW2_6,    // RF_PORT_2
            P_SWITCH_B_SW2_7_WE,                       // RF_PORT_3
            P_SWITCH_B_SW2_8_WE                        // RF_PORT_4
    };


    // no op if RF_PORT_NONE or other invalid port
    if (port >= RF_PORT_1 && port <= RF_PORT_4)
    {
        if (section == RFMUX_MOD_SECTION_1)
            return (usingSplitPath? mux2to1SwitchBits_ModSection1_Split[port - 1] : mux2to1SwitchBits_ModSection1_Mux[port - 1]);
        else
            return (usingSplitPath? mux2to1SwitchBits_ModSection2_Split[port - 1] : mux2to1SwitchBits_ModSection2_Mux[port - 1]);
    }
    else
        return 0;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_MODULE::getMux4to1SwitchBits()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
unsigned short RFMUX_MODULE::getMux4to1SwitchBits (RFMUX_MOD_SECTION section, RF_PORT port)
{
    /////////////////
    // Mux Path 4 to 1
    static unsigned short mux4to1SwitchBits_ModSection1[RFMUX_MOD_PORTS_PER_SECTION] = 
    {
            P_SWITCH_A_SW4_WAY1_WE,                                                     // RF_PORT_1
            P_SWITCH_A_SW4_WAY1_WE | P_SWITCH_A_SW4_WAY1_CV1,                           // RF_PORT_2
            P_SWITCH_A_SW4_WAY1_WE | P_SWITCH_A_SW4_WAY1_CV2,                           // RF_PORT_3
            P_SWITCH_A_SW4_WAY1_WE | P_SWITCH_A_SW4_WAY1_CV1 | P_SWITCH_A_SW4_WAY1_CV2  // RF_PORT_4
    };
    static unsigned short mux4to1SwitchBits_ModSection2[RFMUX_MOD_PORTS_PER_SECTION] = 
    {
            P_SWITCH_B_SW4_WAY2_WE,                                                     // RF_PORT_1
            P_SWITCH_B_SW4_WAY2_WE | P_SWITCH_B_SW4_WAY2_CV1,                           // RF_PORT_2
            P_SWITCH_B_SW4_WAY2_WE | P_SWITCH_B_SW4_WAY2_CV2,                           // RF_PORT_3
            P_SWITCH_B_SW4_WAY2_WE | P_SWITCH_B_SW4_WAY2_CV1 | P_SWITCH_B_SW4_WAY2_CV2  // RF_PORT_4
    };
    
    // no op if RF_PORT_NONE or other invalid port
    if (port >= RF_PORT_1 && port <= RF_PORT_4)
    {
        if (section == RFMUX_MOD_SECTION_1)
            return mux4to1SwitchBits_ModSection1[port - 1];
        else
            return mux4to1SwitchBits_ModSection2[port - 1];
    }
    else
        return 0;
    
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_MODULE::setModSectionMux()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUX_MODULE::setModSectionMux(LTXC::Core::HWContext& hwc, RFMUX_MOD_SECTION section, RF_PORT muxPort, double dsaVal)
{

    if (section != RFMUX_MOD_SECTION_1 && section != RFMUX_MOD_SECTION_2)
    {
        std::cout << "Error in setModuleSectionMux: Invalid Module Section passed in." << std::endl;
        return;
    }
    
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    reg.setOffs(getConfigMod().getRegOffset());

    unsigned dataToWrite = 0;
 
    //input 4 to 1
    dataToWrite |= getInput4to1SwitchBits(section, RF_MUX_MUX_PATH);

    //mux 4 to 1
    dataToWrite |= getMux4to1SwitchBits(section, muxPort);

    // 2 to 1 to mux path
    dataToWrite |= get2to1SwitchBits(section, muxPort, /*useSplitPath?*/false);

    /////////////////
    //Pick Register based on Mod Section, and write to hardware to connect RFMUX from base ref pin to DUT
    unsigned registerToWrite = 0;
    if (section == RFMUX_MOD_SECTION_1)
        registerToWrite = P_SWITCH_A;
    else
        registerToWrite = P_SWITCH_B;

    reg.write(registerToWrite, dataToWrite);

    //set DSA
    setDSA(hwc, section, muxPort, dsaVal);

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_MODULE::setModSectionSplit()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUX_MODULE::setModSectionSplit(LTXC::Core::HWContext& hwc, RFMUX_MOD_SECTION section, std::vector<bool> ports, std::vector<double> dsaVals)
{
    if (ports.size() != 4 || dsaVals.size() != 4)
    {
        std::cout << "Error in setModuleSectionSplit: Size of vectors 'port' and 'dsas' must be 4." << std::endl;
        return;
    }
    
    if (section != RFMUX_MOD_SECTION_1 && section != RFMUX_MOD_SECTION_2)
    {
        std::cout << "Error in setModuleSectionSplit: Invalid Module Section passed in." << std::endl;
        return;
    }
    
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    reg.setOffs(getConfigMod().getRegOffset());

    unsigned dataToWrite = 0;

    //Input 4 to 1
    dataToWrite |= getInput4to1SwitchBits(section, RF_MUX_SPLIT_PATH);
    
    // for each port set to true, connect 2 to 1 to split path, for each false, connect to mux path for isolation
    for (unsigned i = 0; i < ports.size(); i++)
    {
        if (ports[i])
            dataToWrite |= get2to1SwitchBits(section, static_cast<RF_PORT>(i+1), true);
        else
            dataToWrite |= get2to1SwitchBits(section, static_cast<RF_PORT>(i+1), false);
    }
    
    // write register to update switches
    unsigned registerToWrite = 0;
    if (section == RFMUX_MOD_SECTION_1)
        registerToWrite = P_SWITCH_A;
    else
        registerToWrite = P_SWITCH_B;

    reg.write(registerToWrite, dataToWrite);
    
    
    // set DSAs
    for (unsigned i = 0; i < dsaVals.size(); i++)
    {
        setDSA(hwc, section, static_cast<RF_PORT>(i+1), dsaVals[i]);
    }
    

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_MODULE::setModSectionInput()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 void RFMUX_MODULE::setModSectionInput(LTXC::Core::HWContext& hwc, RFMUX_MOD_SECTION section, RF_MUX_MODE inputMode)
{
    if (section != RFMUX_MOD_SECTION_1 && section != RFMUX_MOD_SECTION_2)
    {
        std::cout << "Error in setModuleSectionMux: Invalid Module Section passed in." << std::endl;
        return;
    }

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    reg.setOffs(getConfigMod().getRegOffset());

    unsigned dataToWrite = 0;

    //Input 4 to 1
    dataToWrite |= getInput4to1SwitchBits(section, inputMode);

    unsigned registerToWrite = 0;
    if (section == RFMUX_MOD_SECTION_1)
        registerToWrite = P_SWITCH_A;
    else
        registerToWrite = P_SWITCH_B;

    reg.write(registerToWrite, dataToWrite);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_MODULE::setDSA()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUX_MODULE::setDSA(Core::HWContext &hwc, RFMUX_MOD_SECTION section, RF_PORT port, double dsaVal)
{
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    reg.setOffs(getConfigMod().getRegOffset());
    
    if (dsaVal == RF_DSA_IGNORE)
        return;
    
    //dsas used are 1-4 mod section #1, 5-8 mod section #2
    short dsaOffset = (section == RFMUX_MOD_SECTION_2? 4 : 0);

    switch (port) { // program output dsa(s)
    case RF_PORT_ALL:
        setSingleDSA(reg, RFMUX_DSA_1 + dsaOffset, dsaVal);
        setSingleDSA(reg, RFMUX_DSA_2 + dsaOffset, dsaVal);
        setSingleDSA(reg, RFMUX_DSA_3 + dsaOffset, dsaVal);
        setSingleDSA(reg, RFMUX_DSA_4 + dsaOffset, dsaVal);
        break;
    case RF_PORT_1:
        setSingleDSA(reg, RFMUX_DSA_1 + dsaOffset, dsaVal);
        break;
    case RF_PORT_2:
        setSingleDSA(reg, RFMUX_DSA_2 + dsaOffset, dsaVal);
        break;
    case RF_PORT_3:
        setSingleDSA(reg, RFMUX_DSA_3 + dsaOffset, dsaVal);
        break;
    case RF_PORT_4:
        setSingleDSA(reg, RFMUX_DSA_4 + dsaOffset, dsaVal);
        break;
    default:
        break;
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_MODULE::dump()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUX_MODULE::dump(LTXC::Core::HWContext& hwc, std::ostream& ostr, const std::string &offs)
{
    std::stringstream errStr;
    if (!getConfigMod().isAlive(hwc, &errStr))
        ostr<<"ConfigErr:Brick"<<GetBrick()<<":"<<getConfigMod()<<" == "<<errStr.str()<<std::endl;

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    reg.setOffs(getConfigMod().getRegOffset());
    
    unsigned int switchA = reg.read(P_SWITCH_A);
    unsigned int switchB = reg.read(P_SWITCH_B);

    if ((switchA == 0xffff) && (switchB == 0xffff) && !getConfigMod().doesExist())
        return; // No need to print more than the configErr.

    ostr<<offs<<"----MODULE " << GetModule() << "----"<<std::endl;

    ////////////////////////////////
    // Module Section 1
    unsigned in1_CV1bit = (switchA & P_SWITCH_A_SW4_IN1_CV1)? 1 : 0;
    unsigned in1_CV2bit = (switchA & P_SWITCH_A_SW4_IN1_CV2)? 1 : 0;
    unsigned input4to1Val_sec1 = in1_CV2bit * 2 + in1_CV1bit;
    
    unsigned way1_CV1bit = (switchA & P_SWITCH_A_SW4_WAY1_CV1)? 1 : 0;
    unsigned way1_CV2bit = (switchA & P_SWITCH_A_SW4_WAY1_CV2)? 1 : 0;
    unsigned mux4to1Val_sec1 = way1_CV2bit * 2 + way1_CV1bit;

    ostr<<offs<<"-> Section1: " <<
        "[IN4 SW:" << input4to1Val_sec1 <<
        " | MUX4 SW:"  << mux4to1Val_sec1 <<
        "]  [OUT1 SW:" << (switchA & P_SWITCH_A_SW2_1) <<
        " | DSA: " << _dsaCache[RFMUX_DSA_1] <<
        "]  [OUT2 SW:" << (switchA & P_SWITCH_A_SW2_2) <<
        " | DSA: " << _dsaCache[RFMUX_DSA_2] <<
        "]  [OUT3 SW:" << (switchA & P_SWITCH_A_SW2_3) <<
        " | DSA: " << _dsaCache[RFMUX_DSA_3] <<
        "]  [OUT4 SW:" << (switchA & P_SWITCH_A_SW2_4) <<
        " | DSA: " << _dsaCache[RFMUX_DSA_4] <<
        "]\n";

    ////////////////////////////////
    // Module Section 2
    unsigned in2_CV1bit = (switchB & P_SWITCH_B_SW4_IN2_CV1)? 1 : 0;
    unsigned in2_CV2bit = (switchB & P_SWITCH_B_SW4_IN2_CV2)? 1 : 0;
    unsigned input4to1Val_sec2 = in2_CV2bit * 2 + in2_CV1bit;
    
    unsigned way2_CV1bit = (switchB & P_SWITCH_B_SW4_WAY2_CV1)? 1 : 0;
    unsigned way2_CV2bit = (switchB & P_SWITCH_B_SW4_WAY2_CV2)? 1 : 0;
    unsigned mux4to1Val_sec2 = way2_CV2bit * 2 + way2_CV1bit;

    ostr<<offs<<"-> Section2: "<<
        "[IN4 SW:" << input4to1Val_sec2 <<
        " | MUX4 SW:"  << mux4to1Val_sec2 <<
        "]  [OUT1 SW:" << (switchA & P_SWITCH_B_SW2_5) <<
        " | DSA:" << _dsaCache[RFMUX_DSA_5] <<
        "]  [OUT2 SW:" << (switchA & P_SWITCH_B_SW2_6) <<
        " | DSA: " << _dsaCache[RFMUX_DSA_6] <<
        "]  [OUT3 SW:" << (switchA & P_SWITCH_B_SW2_7) <<
        " | DSA: " << _dsaCache[RFMUX_DSA_7] <<
        "]  [OUT4 SW:" << (switchA & P_SWITCH_B_SW2_8) <<
        " | DSA: " << _dsaCache[RFMUX_DSA_8] <<
        "]\n";
}
