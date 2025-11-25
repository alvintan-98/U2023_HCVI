/*************************************************************************\
* (c) Copyright 2019-2024 Cohu Inc.                                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "reddragon_port_module.h" // First include to assure can compile standalone.
#include "reddragon.h"
#include "XDB/Xseries/derived/registers/REDDRAGON_BRICK.h"
//#include <iomanip>

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using REDDRAGON::REDDRAGON_PORT_MODULE;
using namespace UTL;
using namespace LTXC;

namespace {
	//const unsigned short REDDRAGON_FILTERS = 2;
	//const unsigned short REDDRAGON_PA_CODE_MAX_GAIN = 0xFF;
    double paGainControlDelay = 0;
}

//-------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------------------------------
REDDRAGON_PORT_MODULE::REDDRAGON_PORT_MODULE(Xseries::RF_BrickModule &cfg, RF_MODULE id):
    REDDRAGON_MODULE(cfg,id),
    RcvMode (RF_PORT_RCV_MODE_ISOLATED),
    srcPortCache(RF_PORT_4)
{
    if (REDDRAGON_DEBUG_ACTIVE(RF_DEBUG_MODULE))
        REDDRAGON_DRIVER::getDebugLog()<<"REDDRAGON_PORT_MODULE::REDDRAGON_MUX_MODULE(brick="<<GetBrick()
                                       <<", module="<<GetModule()<<") = "<<cfg
                                       <<std::endl;
    // clear cache
    gdtRcvPort = RF_PORT_NONE;
    gdtRcvDiscriminator = RF_PORT_DISCRIMINATOR_3_2GHZ;
    gdtRcvDiplexer = RF_PORT_DIPLEXER_7MHZ;
    gdtRcvFilter = RF_PORT_FILTER_BP_1MHZ;
    for (RF_PORT port = RF_PORT_1 ; port <= RF_PORT_4 ; ++port) {
        gdtPortVector[port-RF_PORT_1] = RF_PORT_RCV_MODE_ISOLATED;
        gdtPortGain[port-RF_PORT_1] = RF_PORT_GAIN_TERMINATED;
    }
}

//-------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_PORT_MODULE::reset(Core::HWContext &hwc, bool full)
{
    if (REDDRAGON_DEBUG_ACTIVE(RF_DEBUG_MODULE))
        REDDRAGON_DRIVER::getDebugLog()<<"REDDRAGON_PORT_MODULE["<<GetBrick()<<","<<GetModule()<<"].reset(full="<<full<<")"<<std::endl;

    // terminate all ports, also terminatesLO input, turns off noise, sets SrcPA to default power.
    resetPort(hwc, RF_PORT_ALL);
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    reg.setOffs(getConfigMod().getRegOffset());

    setSrcIn(reg, RF_PORT_SRC_MODE_ISOLATED, DSA_ATTEN_MAX, RF_PORT_SRC_NOISE); // reset source input
    setMsrIf(reg, RF_PORT_DIPLEXER_7MHZ, RF_RD_FILTER_HP_1000MHZ);   // reset receive if
    setMsrIfDsa(reg, DSA_ATTEN_MAX);
    setMsrRf(reg, RF_PORT_GAIN_TERMINATED, RF_PORT_DISCRIMINATOR_5GHZ); //reset discriminator and RF gain block

    if (REDDRAGONHW->IsDMDx())
        doTag(hwc, REDDRAGON_DELAY_NON_GENERATOR_EVENT*1e6);
    else
        hwc.usDelay() |= reg.getTag((int)(REDDRAGON_DELAY_NON_GENERATOR_EVENT*1e6)).get();
}

//-------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------------------------------
// MODULE SETUP
//-------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_PORT_MODULE::resetPort(Core::HWContext &hwc, RF_PORT port)
{
    if (REDDRAGON_DEBUG_ACTIVE(RF_DEBUG_MODULE))
        REDDRAGON_DRIVER::getDebugLog()<<"REDDRAGON_PORT_MODULE["<<GetBrick()<<","<<GetModule()<<"].resetPort(port="<<port<<")"<<std::endl;

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    reg.setOffs(getConfigMod().getRegOffset());

    int paDelay = 0;

    if (port == RF_PORT_ALL) {
        enableNoise(reg, false); // Turn off noise.
        terminateLO(reg, true); // Also terminate the LO coming into the board.
        paDelay = setSrcPA(reg, SrcPaDefault); // Set SrcPA to default.
        for (RF_PORT curPort = RF_PORT_1; curPort <= RF_PORT_4; ++curPort) {
            setPortMode(reg, curPort, RF_PORT_RCV_MODE_ISOLATED, DSA_ATTEN_MAX, DSA_ATTEN_MAX);
            setPortMsrGain(reg, curPort, RF_PORT_GAIN_TERMINATED);
            gdtPortVector[curPort - RF_PORT_1]  = RF_PORT_RCV_MODE_ISOLATED;
        }
        //if resetting entire port module, change cached RcvMode to isolated
        RcvMode = RF_PORT_RCV_MODE_ISOLATED;
    }
    else { // terminate port
        setPortMode(reg, port, RF_PORT_RCV_MODE_ISOLATED, DSA_ATTEN_MAX, DSA_ATTEN_MAX);
        setPortMsrGain(reg, port, RF_PORT_GAIN_TERMINATED);
    }
    int nonGenDelay = REDDRAGON_DELAY_NON_GENERATOR_EVENT * 1e6;
    
    if (REDDRAGONHW->IsDMDx())
        doTag(hwc, paDelay, nonGenDelay);
    else
        // pa delay already done for PAx in setSrcPA
        hwc.usDelay() |= reg.getTag(nonGenDelay).get();
}

//-------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_PORT_MODULE::setPortForSource(Core::HWContext &hwc, RF_PORT port, RF_PORT_SRC_MODE mode, double srcInDsa, 
                                             RF_PORT_SRC_GAIN srcGain, double dutDsa, unsigned srcPApwr, bool avoidOvershoot)
{
    if (REDDRAGON_DEBUG_ACTIVE(RF_DEBUG_MODULE))
        REDDRAGON_DRIVER::getDebugLog()<<"REDDRAGON_PORT_MODULE["<<GetBrick()<<","<<GetModule()<<"].setPortForSource(port="<<port
                                       <<",mode="<<mode<<",srcDsa="<<srcInDsa<<",srcGain="<<srcGain
                                       <<",dutDsa="<<dutDsa<<",srcPA="<<srcPApwr<<",avoidOvershoot="<<avoidOvershoot<<")"<<std::endl;

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    reg.setOffs(getConfigMod().getRegOffset());

    if (avoidOvershoot) 
        setDutDsa(reg, port, DSA_ATTEN_MAX); // stop dut from seeing any glitches.
        
    enableNoise(reg, false); // Turn noise off incase it was on.

    setSrcIn(reg, mode, srcInDsa, srcGain); // Set source input mode. PathA/B &gain
    if (avoidOvershoot) 
    {
        connSrcPort(reg, port); // Connect source path to port.
        // set DUT side for source output.   
        setPortMode(reg, port, RF_PORT_RCV_MODE_SOURCE, RF_DSA_IGNORE, DSA_ATTEN_MAX);
        setPortMsrGain(reg, port, RF_PORT_GAIN_TERMINATED);
    }

    int paDelay = setSrcPA(reg, srcPApwr);
    
    setDutDsa(reg, port, dutDsa); // All set, program DUT Dsa to defined value.
    int dsaDelay = DSA_DELAY * 1e6;
    
    if (REDDRAGONHW->IsDMDx())
        doTag(hwc, paDelay, dsaDelay);
    else
        // pa delay already done for PAx in setSrcPA
        hwc.usDelay() |= reg.getTag(dsaDelay).get();
}

//-------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_PORT_MODULE::setPortForNoise(Core::HWContext &hwc, RF_PORT port, double dutDsa, bool noiseOn, UTL::RF_PORT_RCV_MODE rcvMode)
{
    if (REDDRAGON_DEBUG_ACTIVE(RF_DEBUG_MODULE))
        REDDRAGON_DRIVER::getDebugLog()<<"REDDRAGON_PORT_MODULE["<<GetBrick()<<","<<GetModule()<<"].setPortForNoise(port="<<port
                                       <<",dutDsa="<<dutDsa<<",noiseOn="<<noiseOn<<",rcvMode="<<rcvMode
                                       <<")"<<std::endl;

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    reg.setOffs(getConfigMod().getRegOffset());

    setDutDsa(reg, port, DSA_ATTEN_MAX); // stop dut from seeing any glitches.
    if (!noiseOn) enableNoise(reg, false); // Turn noise off incase it was on before.

    setSrcIn(reg, RF_PORT_SRC_MODE_ISOLATED, DSA_ATTEN_MAX, RF_PORT_SRC_NOISE);
    connSrcPort(reg, port); // Connect NoiseSrc to port.

    setPortMode(reg, port, rcvMode, RF_DSA_IGNORE, DSA_ATTEN_MAX);
    setPortMsrGain(reg, port, RF_PORT_GAIN_TERMINATED);

    int paDelay = setSrcPA(reg, SrcPaDefault);
    
    if (noiseOn) enableNoise(reg, true);

    setDutDsa(reg, port, dutDsa); // All set, program DUT Dsa to defined value.

    int dsaDelay = DSA_DELAY * 1e6;
    
    if (REDDRAGONHW->IsDMDx())
        doTag(hwc, paDelay, dsaDelay);
    else
        // pa delay already done for PAx in setSrcPA
        hwc.usDelay() |= reg.getTag(dsaDelay).get();
    
}

//-------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_PORT_MODULE::setPortForMeas(Core::HWContext &hwc, RF_PORT port, 
                                           RF_PORT_RCV_MODE mode, double dutDsa, RF_PORT_GAIN msrGain, double vecDsa, 
                                           RF_PORT_GAIN rfGain, RF_PORT_DISCRIMINATOR rfDiscriminator, 
                                           RF_PORT_DIPLEXER ifDiplexer, double ifDsa, RF_PORT_FILTER ifFilter)
{
    if (REDDRAGON_DEBUG_ACTIVE(RF_DEBUG_MODULE))
        REDDRAGON_DRIVER::getDebugLog()<<"REDDRAGON_PORT_MODULE["<<GetBrick()<<","<<GetModule()<<"].setPortForMeas(port="<<port
                                       <<",mode="<<mode<<",dutDsa="<<dutDsa<<",scalarGain="<<msrGain<<",vecDsa="<<vecDsa
                                       <<",rfGain="<<rfGain<<",rfDiscriminator="<<rfDiscriminator
                                       <<",ifDiplexer="<<ifDiplexer<<",ifDsa="<<ifDsa<<",ifFilter="<<ifFilter
                                       <<")"<<std::endl;

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    reg.setOffs(getConfigMod().getRegOffset());

    setVecDsa(reg, port, DSA_ATTEN_MAX); // Max meas path Dsa's while making changes.
    setMsrIfDsa(reg, DSA_ATTEN_MAX);
    if (mode == RF_PORT_RCV_MODE_SCALAR)
        setDutDsa(reg, port, DSA_ATTEN_MAX);
    
    setPortMode(reg, port, mode, RF_DSA_IGNORE, RF_DSA_IGNORE);
    setPortMsrGain(reg, port, (mode == RF_PORT_RCV_MODE_SCALAR) ? msrGain : RF_PORT_GAIN_TERMINATED);
    gdtPortVector[ port - RF_PORT_1 ] = mode;
    if ((mode == RF_PORT_RCV_MODE_INCIDENT) || (mode == RF_PORT_RCV_MODE_REFLECTED_SRC)) {
        for (RF_PORT otherPort = RF_PORT_1; otherPort <= RF_PORT_4; ++otherPort) {
            if (otherPort != port) {
                // Reset all other ports on this module, as they are not being used
                // Note: Incident and Reflected source require the source and measure
                //       to be used on the same port module so we can terminate the other ports to improve isolation
                setPortMode(reg, otherPort, RF_PORT_RCV_MODE_ISOLATED, DSA_ATTEN_MAX, DSA_ATTEN_MAX);
                setPortMsrGain(reg, otherPort, RF_PORT_GAIN_TERMINATED);
            }
        }
    } else if (srcPortCache == port) {
        // Redirect Source switches away from Measure Port to improve isolation
        connSrcPort(reg, (RF_PORT)((((int)port-1)^0x3)+1));
    }

    //cache RCV Mode - do not write it if mode is source or isolated
    //only way RcvMode gets reset back to ISOLATED is with a ResetPort(RF_PORT_ALL) call
    if (mode != RF_PORT_RCV_MODE_SOURCE && mode != RF_PORT_RCV_MODE_ISOLATED)
        RcvMode = mode;

    connMsrPort(reg, port);  //connect the measure port to the common RF/IF meas path.
    setMsrRf(reg, rfGain, rfDiscriminator); // Set the RF path
    setMsrIf(reg, ifDiplexer, ifFilter);    // Set the IF path
    terminateLO(reg, false); // Enable the LO to the mixer.

    setDutDsa(reg, port, dutDsa); // Done, enable the Dsa's to the programmed value.
    setVecDsa(reg, port, vecDsa);
    setMsrIfDsa(reg, ifDsa);

    if (REDDRAGONHW->IsDMDx())
        doTag(hwc, DSA_DELAY*1e6);
    else
        hwc.usDelay() |= reg.getTag((int)(DSA_DELAY*1e6)).get();
}

//-------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_PORT_MODULE::setPortMaxAttenBypass(Core::HWContext &hwc, RF_PORT port, RF_PORT_GAIN gain)
{
    if (REDDRAGON_DEBUG_ACTIVE(RF_DEBUG_MODULE))
        REDDRAGON_DRIVER::getDebugLog()<<"REDDRAGON_PORT_MODULE["<<GetBrick()<<","<<GetModule()<<"].setPortMaxAttenBypass(port="<<port
                                       <<",gain="<<gain<<")"<<std::endl;

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    reg.setOffs(getConfigMod().getRegOffset());

    setDutDsa(reg, port, DSA_ATTEN_MAX);
    setVecDsa(reg, port, DSA_ATTEN_MAX);
    setMsrIfDsa(reg, DSA_ATTEN_MAX);

    setPortMsrGain(reg, port, gain);
    setMsrRf(reg, gain, (RF_PORT_DISCRIMINATOR)-1);

    if (REDDRAGONHW->IsDMDx())
        doTag(hwc, DSA_DELAY*1e6);
    else 
        hwc.usDelay() |= reg.getTag((int)(DSA_DELAY*1e6)).get();
}

//-------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------------------------------
// Vector/Swept driver Support:
//-------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_PORT_MODULE::setPortVectorSwitch(Core::HWContext &hwc, RF_PORT port, bool incident)
{
    if (REDDRAGON_DEBUG_ACTIVE(RF_DEBUG_MODULE))
        REDDRAGON_DRIVER::getDebugLog()<<"REDDRAGON_PORT_MODULE["<<GetBrick()<<","<<GetModule()<<"].setPortVectorSwitch(port="<<port
                                       <<",incident="<<incident<<")"<<std::endl;

    using namespace REDDRAGON_BRICK::PORT_ONLY::RF;        
    static unsigned short couplerBits[4][2] = {
        {   //port A
            (SWITCH_E_SW03_WE |        0     ), // INCIDENT
            (SWITCH_E_SW03_WE | SWITCH_E_SW03)  // REFLECTED
        }, {//port B
            (SWITCH_E_SW06_WE |        0     ), // INCIDENT
            (SWITCH_E_SW06_WE | SWITCH_E_SW06)  // REFLECTED
        }, {//port C
            (SWITCH_E_SW38_WE |        0     ), // INCIDENT
            (SWITCH_E_SW38_WE | SWITCH_E_SW38)  // REFLECTED
        }, {//port D
            (SWITCH_E_SW36_WE |        0     ), // INCIDENT
            (SWITCH_E_SW36_WE | SWITCH_E_SW36)  // REFLECTED
        },
    };

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    reg.setOffs(getConfigMod().getRegOffset());

    unsigned pIdx(port - RF_PORT_1);
    if (pIdx < 4) 
        reg.write(SWITCH_E, couplerBits[pIdx][incident ? 0 : 1]);

    if (REDDRAGONHW->IsDMDx())
        doTag(hwc, REDDRAGON_DELAY_COUPLER*1e6);
    else
        hwc.usDelay() |= reg.getTag((int)(REDDRAGON_DELAY_COUPLER*1e6)).get();
}

//-------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_PORT_MODULE::isolateSrcIn(Core::HWContext &hwc)
{
    if (REDDRAGON_DEBUG_ACTIVE(RF_DEBUG_MODULE))
        REDDRAGON_DRIVER::getDebugLog()<<"REDDRAGON_PORT_MODULE["<<GetBrick()<<","<<GetModule()<<"].isolateSrcIn()"<<std::endl;

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    reg.setOffs(getConfigMod().getRegOffset());

    setSrcIn(reg, RF_PORT_SRC_MODE_ISOLATED, DSA_ATTEN_MAX, RF_PORT_SRC_GAIN_OFF);


    int paDelay = setSrcPA(reg, SrcPaDefault);
    int dsaDelay = DSA_DELAY * 1e6;
    
    if (REDDRAGONHW->IsDMDx())
        doTag(hwc, paDelay, dsaDelay);
    else
        // pa delay already done for PAx in setSrcPA
        hwc.usDelay() |= reg.getTag((int)(DSA_DELAY*1e6)).get();
    
}

//-------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_PORT_MODULE::setPortVectorTerm(Core::HWContext &hwc, RF_PORT port, double vecDsa)
{
    if (REDDRAGON_DEBUG_ACTIVE(RF_DEBUG_MODULE))
        REDDRAGON_DRIVER::getDebugLog()<<"REDDRAGON_PORT_MODULE["<<GetBrick()<<","<<GetModule()<<"].setVectorTerm(port="<<port
                                       <<",vecDsa="<<vecDsa<<")"<<std::endl;

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    reg.setOffs(getConfigMod().getRegOffset());

    setPortMode(reg, port, RF_PORT_RCV_MODE_REFLECTED_TERM, DSA_ATTEN_MAX, vecDsa);
    setPortMsrGain(reg, port, RF_PORT_GAIN_TERMINATED);

    if (REDDRAGONHW->IsDMDx())
        doTag(hwc, SWITCH_DELAY*1e6);
    else
        hwc.usDelay() |= reg.getTag((int)(SWITCH_DELAY*1e6)).get();
}

//-------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_PORT_MODULE::setPortGain(Core::HWContext &hwc, RF_PORT port, RF_PORT_GAIN gain)
{
    if (REDDRAGON_DEBUG_ACTIVE(RF_DEBUG_MODULE))
        REDDRAGON_DRIVER::getDebugLog()<<"REDDRAGON_PORT_MODULE["<<GetBrick()<<","<<GetModule()<<"].setPortGain(port="<<port
                                       <<",gain="<<gain<<")"<<std::endl;

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    reg.setOffs(getConfigMod().getRegOffset());

    setPortMsrGain(reg, port, gain);

    if (REDDRAGONHW->IsDMDx())
        doTag(hwc, SWITCH_DELAY*1e6);
    else
        hwc.usDelay() |= reg.getTag((int)(SWITCH_DELAY*1e6)).get();
}

//-------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------------------------------
// DCV Support:
//-------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_PORT_MODULE::setSrcIn(Core::HWContext &hwc, RF_PORT_SRC_MODE mode, double dsa, RF_PORT_SRC_GAIN gain)
{
    if (REDDRAGON_DEBUG_ACTIVE(RF_DEBUG_MODULE))
        REDDRAGON_DRIVER::getDebugLog()<<"REDDRAGON_PORT_MODULE["<<GetBrick()<<","<<GetModule()<<"].setSrcIn(mode="<<mode
                                       <<",dsa="<<dsa<<",gain="<<gain<<")"<<std::endl;

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    reg.setOffs(getConfigMod().getRegOffset());

    setSrcIn(reg, mode, dsa, gain);
    
    int paDelay = setSrcPA(reg, SrcPaDefault);
    int nonGenEventDelay = REDDRAGON_DELAY_NON_GENERATOR_EVENT * 1e6;

    if (REDDRAGONHW->IsDMDx())
        doTag(hwc, paDelay, nonGenEventDelay);
    else
        // pa delay already done for PAx in setSrcPA
        hwc.usDelay() |= reg.getTag(nonGenEventDelay).get();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------
// sets port for sourcing
void REDDRAGON_PORT_MODULE::setSrcOut(Core::HWContext &hwc, RF_PORT port, double dsaOut)
{
    if (REDDRAGON_DEBUG_ACTIVE(RF_DEBUG_MODULE))
        REDDRAGON_DRIVER::getDebugLog()<<"REDDRAGON_PORT_MODULE["<<GetBrick()<<","<<GetModule()<<"].setSrcOut(port="<<port
                                       <<",dsa="<<dsaOut<<")"<<std::endl;

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    reg.setOffs(getConfigMod().getRegOffset());

    connSrcPort(reg, port); // Connect source to selected port and enable output.
    setPortMode(reg, port, RF_PORT_RCV_MODE_SOURCE, dsaOut, DSA_ATTEN_MAX);
    setPortMsrGain(reg, port, RF_PORT_GAIN_TERMINATED);

    if (REDDRAGONHW->IsDMDx())
        doTag(hwc, REDDRAGON_DELAY_NON_GENERATOR_EVENT*1e6);
    else
        hwc.usDelay() |= reg.getTag((int)(REDDRAGON_DELAY_NON_GENERATOR_EVENT*1e6)).get();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_PORT_MODULE::setSrcPA(Core::HWContext &hwc, unsigned srcPaPwr)
{
    if (REDDRAGON_DEBUG_ACTIVE(RF_DEBUG_MODULE))
        REDDRAGON_DRIVER::getDebugLog()<<"REDDRAGON_PORT_MODULE["<<GetBrick()<<","<<GetModule()<<"].setSrcPA(code="<<srcPaPwr<<")"<<std::endl;

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    reg.setOffs(getConfigMod().getRegOffset());

    int paDelay = setSrcPA(reg, srcPaPwr);
    int dsaDelay = DSA_DELAY * 1e6;

    if (REDDRAGONHW->IsDMDx())
        doTag(hwc, paDelay, dsaDelay);
    else
        // pa delay already done for PAx in setSrcPA
        hwc.usDelay() |= reg.getTag(dsaDelay).get();
}

//-------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_PORT_MODULE::setRcvIn(Core::HWContext &hwc, RF_PORT_RCV_MODE mode, RF_PORT port, double dutDsa, double vecDsa, RF_PORT_GAIN scalarGain)
{
    if (REDDRAGON_DEBUG_ACTIVE(RF_DEBUG_MODULE))
        REDDRAGON_DRIVER::getDebugLog()<<"REDDRAGON_PORT_MODULE["<<GetBrick()<<","<<GetModule()<<"].setRcvIn(port="<<port
                                       <<",mode="<<mode<<",dutDsa="<<dutDsa<<",scalarGain="<<scalarGain<<",vecDsa="<<vecDsa
                                       <<")"<<std::endl;

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    reg.setOffs(getConfigMod().getRegOffset());

    // sets the port path
    setPortMode(reg, port, mode, dutDsa, vecDsa);
    setPortMsrGain(reg, port, (mode == RF_PORT_RCV_MODE_SCALAR) ? scalarGain : RF_PORT_GAIN_TERMINATED);
    gdtPortVector[ port - RF_PORT_1 ] = mode;

    if ((mode == RF_PORT_RCV_MODE_INCIDENT) || (mode == RF_PORT_RCV_MODE_REFLECTED_SRC)) {
        for (RF_PORT otherPort = RF_PORT_1; otherPort <= RF_PORT_4; ++otherPort) {
            if (otherPort != port) {
                // Reset all other ports on this module, as they are not being used
                // Note: Incident and Reflected source require the source and measure
                //       to be used on the same port module so we can terminate the other ports to improve isolation
                setPortMode(reg, otherPort, RF_PORT_RCV_MODE_ISOLATED, DSA_ATTEN_MAX, DSA_ATTEN_MAX);
                setPortMsrGain(reg, otherPort, RF_PORT_GAIN_TERMINATED);
            }
        }
    }
    //cache RCV Mode - do not write it if mode is source or isolated
    //only way RcvMode gets reset back to ISOLATED is with a ResetPort(RF_PORT_ALL) call
    if (mode != RF_PORT_RCV_MODE_SOURCE && mode != RF_PORT_RCV_MODE_ISOLATED)
        RcvMode = mode;

    connMsrPort(reg, port); //connect the right port module leg to the common RF/IF Receive

    if (REDDRAGONHW->IsDMDx())
        doTag(hwc, REDDRAGON_DELAY_NON_GENERATOR_EVENT*1e6);
    else
        hwc.usDelay() |= reg.getTag((int)(REDDRAGON_DELAY_NON_GENERATOR_EVENT*1e6)).get();
}

//-------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_PORT_MODULE::setRcvRF(Core::HWContext &hwc, RF_PORT_GAIN gain, RF_PORT_DISCRIMINATOR discrim)
{
    if (REDDRAGON_DEBUG_ACTIVE(RF_DEBUG_MODULE))
        REDDRAGON_DRIVER::getDebugLog()<<"REDDRAGON_PORT_MODULE["<<GetBrick()<<","<<GetModule()<<"].setRcvRF(gain="<<gain
                                       <<",discriminator="<<discrim<<")"<<std::endl;

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    reg.setOffs(getConfigMod().getRegOffset());

    setMsrRf(reg, gain, discrim);

    if (REDDRAGONHW->IsDMDx())
        doTag(hwc, REDDRAGON_DELAY_NON_GENERATOR_EVENT*1e6);
    else
        hwc.usDelay() |= reg.getTag((int)(REDDRAGON_DELAY_NON_GENERATOR_EVENT*1e6)).get();
}

//-------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_PORT_MODULE::setRcvIF(Core::HWContext &hwc, RF_PORT_DIPLEXER diplexer, double ifDsa, RF_PORT_FILTER filter)
{
    if (REDDRAGON_DEBUG_ACTIVE(RF_DEBUG_MODULE))
        REDDRAGON_DRIVER::getDebugLog()<<"REDDRAGON_PORT_MODULE["<<GetBrick()<<","<<GetModule()<<"].setRcvIF(diplexer="<<diplexer
                                       <<",ifDsa="<<ifDsa<<",filter="<<filter<<")"<<std::endl;

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    reg.setOffs(getConfigMod().getRegOffset());

    setMsrIf(reg, diplexer, filter);
    setMsrIfDsa(reg, ifDsa);

    if (REDDRAGONHW->IsDMDx())
        doTag(hwc, DSA_DELAY*1e6);
    else
        hwc.usDelay() |= reg.getTag((int)(DSA_DELAY*1e6)).get();
}

//-------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_PORT_MODULE::terminateLO(Core::HWContext &hwc, bool terminate)
{
    if (REDDRAGON_DEBUG_ACTIVE(RF_DEBUG_MODULE))
        REDDRAGON_DRIVER::getDebugLog()<<"REDDRAGON_PORT_MODULE["<<GetBrick()<<","<<GetModule()<<"].terminateLO("<<terminate<<")"<<std::endl;

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    reg.setOffs(getConfigMod().getRegOffset());

    terminateLO(reg, terminate);

    if (REDDRAGONHW->IsDMDx())
        doTag(hwc, SWITCH_DELAY*1e6);
    else
        hwc.usDelay() |= reg.getTag((int)(SWITCH_DELAY*1e6)).get();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_PORT_MODULE::setPortInputDSA(Core::HWContext &hwc, RF_PORT_SRC_MODE mode, double dsa)
{
    if (REDDRAGON_DEBUG_ACTIVE(RF_DEBUG_MODULE))
        REDDRAGON_DRIVER::getDebugLog()<<"REDDRAGON_PORT_MODULE["<<GetBrick()<<","<<GetModule()<<"].setPortInputDSA(mode="<<mode
                                       <<",dsa="<<dsa<<")"<<std::endl;

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    reg.setOffs(getConfigMod().getRegOffset());

    if (mode == RF_PORT_SRC_MODE_A)
        setSingleDSA(reg, RD_DSA_5, dsa);
    else if (mode == RF_PORT_SRC_MODE_B)
        setSingleDSA(reg, RD_DSA_6, dsa);

    if (REDDRAGONHW->IsDMDx())
        doTag(hwc, DSA_DELAY*1e6);
    else
        hwc.usDelay() |= reg.getTag((int)(DSA_DELAY*1e6)).get();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_PORT_MODULE::setPortVectorDSA(Core::HWContext &hwc, RF_PORT port, double dsa)
{
    if (REDDRAGON_DEBUG_ACTIVE(RF_DEBUG_MODULE))
        REDDRAGON_DRIVER::getDebugLog()<<"REDDRAGON_PORT_MODULE["<<GetBrick()<<","<<GetModule()<<"].setPortVectorDSA(port="<<port
                                       <<",dsa="<<dsa<<")"<<std::endl;

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    reg.setOffs(getConfigMod().getRegOffset());

    setVecDsa(reg, port, dsa);

    if (REDDRAGONHW->IsDMDx())
        doTag(hwc, DSA_DELAY*1e6);
    else
        hwc.usDelay() |= reg.getTag((int)(DSA_DELAY*1e6)).get();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_PORT_MODULE::setPortOutputDSA(Core::HWContext &hwc, RF_PORT port, const double dsa)
{
    if (REDDRAGON_DEBUG_ACTIVE(RF_DEBUG_MODULE))
        REDDRAGON_DRIVER::getDebugLog()<<"REDDRAGON_PORT_MODULE["<<GetBrick()<<","<<GetModule()<<"].setPortOutputDSA(port="<<port
                                       <<",dsa="<<dsa<<")"<<std::endl;

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    reg.setOffs(getConfigMod().getRegOffset());

    setDutDsa(reg, port, dsa);

    if (REDDRAGONHW->IsDMDx())
        doTag(hwc, DSA_DELAY*1e6);
    else
        hwc.usDelay() |= reg.getTag((int)(DSA_DELAY*1e6)).get();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------
// Flip the state of any relay.
void REDDRAGON_PORT_MODULE::flipSwitch(Core::HWContext &hwc, RF_PORT_SWITCH switch_)
{
    if (REDDRAGON_DEBUG_ACTIVE(RF_DEBUG_MODULE))
        REDDRAGON_DRIVER::getDebugLog()<<"REDDRAGON_PORT_MODULE["<<GetBrick()<<","<<GetModule()<<"].FlipSwitch("<<switch_<<")"<<std::endl;

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    reg.setOffs(getConfigMod().getRegOffset());

    // switches
    struct switchInfo {
        unsigned short address;
        unsigned short bit;
        unsigned short we_bit;
    };

    using namespace REDDRAGON_BRICK::PORT_ONLY::RF;
    static std::map<RF_PORT_SWITCH, switchInfo> switchMap {
        //port A near dut
        { RF_PORT_U39,  { SWITCH_E, SWITCH_E_SW05, SWITCH_E_SW05_WE  }},
        { RF_PORT_U40,  { SWITCH_C, SWITCH_C_SW29, SWITCH_C_SWC_0_WE }},
        { RF_PORT_U42,  { SWITCH_C, SWITCH_C_SW30, SWITCH_C_SWC_0_WE }},
        { RF_PORT_U43,  { SWITCH_C, SWITCH_C_SW31, SWITCH_C_SWC_0_WE }},
        { RF_PORT_U31,  { SWITCH_B, SWITCH_B_SW04, SWITCH_B_SW04_WE  }},
        { RF_PORT_U32,  { SWITCH_E, SWITCH_E_SW03, SWITCH_E_SW03_WE  }},

        //portB near dut
        { RF_PORT_U29,  { SWITCH_E, SWITCH_E_SW07, SWITCH_E_SW07_WE  }},
        { RF_PORT_U2,   { SWITCH_C, SWITCH_C_SW26, SWITCH_C_SWC_1_WE }},
        { RF_PORT_U4,   { SWITCH_C, SWITCH_C_SW27, SWITCH_C_SWC_1_WE }},
        { RF_PORT_U67,  { SWITCH_C, SWITCH_C_SW28, SWITCH_C_SWC_1_WE }},
        { RF_PORT_U7,   { SWITCH_B, SWITCH_B_SW08, SWITCH_B_SW08_WE  }},
        { RF_PORT_U10,  { SWITCH_E, SWITCH_E_SW06, SWITCH_E_SW06_WE  }},

        //portC near dut
        { RF_PORT_U44,  { SWITCH_E, SWITCH_E_SW37, SWITCH_E_SW37_WE  }},
        { RF_PORT_U45,  { SWITCH_C, SWITCH_C_SW23, SWITCH_C_SWC_2_WE }},
        { RF_PORT_U47,  { SWITCH_C, SWITCH_C_SW24, SWITCH_C_SWC_2_WE }},
        { RF_PORT_U48,  { SWITCH_C, SWITCH_C_SW25, SWITCH_C_SWC_2_WE }},
        { RF_PORT_U34,  { SWITCH_B, SWITCH_B_SW02, SWITCH_B_SW02_WE  }},
        { RF_PORT_U35,  { SWITCH_E, SWITCH_E_SW38, SWITCH_E_SW38_WE  }},

        //portD near dut
        { RF_PORT_U49,  { SWITCH_E, SWITCH_E_SW35, SWITCH_E_SW35_WE  }},
        { RF_PORT_U50,  { SWITCH_C, SWITCH_C_SW20, SWITCH_C_SWC_3_WE }},
        { RF_PORT_U52,  { SWITCH_C, SWITCH_C_SW21, SWITCH_C_SWC_3_WE }},
        { RF_PORT_U53,  { SWITCH_C, SWITCH_C_SW22, SWITCH_C_SWC_3_WE }},
        { RF_PORT_U26,  { SWITCH_B, SWITCH_B_SW09, SWITCH_B_SW09_WE  }},
        { RF_PORT_U27,  { SWITCH_E, SWITCH_E_SW36, SWITCH_E_SW36_WE  }},

        //near src mux
        { RF_PORT_U1,   { SWITCH_A, SWITCH_A_SW01, SWITCH_A_SWA_1_WE }},
        { RF_PORT_U8,   { SWITCH_A, SWITCH_A_SW15, SWITCH_A_SWA_1_WE }},
        { RF_PORT_U37,  { SWITCH_A, SWITCH_A_SW16, SWITCH_A_SWA_1_WE }},
        { RF_PORT_U14,  { SWITCH_A, SWITCH_A_SW10, SWITCH_A_SWA_0_WE }},
        { RF_PORT_U19,  { SWITCH_A, SWITCH_A_SW17, SWITCH_A_SWA_0_WE }},
        { RF_PORT_U20,  { SWITCH_A, SWITCH_A_SW18, SWITCH_A_SWA_0_WE }},

        //input port select
        { RF_PORT_U25,  { SWITCH_B, SWITCH_B_SW11, SWITCH_B_GRP_WE   }},
        { RF_PORT_U30,  { SWITCH_B, SWITCH_B_SW12, SWITCH_B_GRP_WE   }},
        { RF_PORT_U119, { SWITCH_B, SWITCH_B_SW19, SWITCH_B_GRP_WE   }},

        //rcv port select
        { RF_PORT_U55,  { SWITCH_D, SWITCH_D_SW33, SWITCH_D_SW33_WE  }},
        { RF_PORT_U13,  { SWITCH_D, SWITCH_D_SW34, SWITCH_D_SW34_WE  }},
        { RF_PORT_U54,  { SWITCH_D, SWITCH_D_SW32, SWITCH_D_SW32_WE  }},

        //to if path
        { RF_PORT_U59,  { SWITCH_F, SWITCH_F_SW48, SWITCH_F_SWF_0_WE }},
        { RF_PORT_U57,  { SWITCH_F, SWITCH_F_SW47, SWITCH_F_SWF_0_WE }},
        { RF_PORT_U56,  { SWITCH_F, SWITCH_F_SW46, SWITCH_F_SWF_0_WE }},
        { RF_PORT_U120, { SWITCH_G, SWITCH_G_SW49, SWITCH_G_SW49_WE }}
    };

    auto swItr(switchMap.find(switch_));
    if (swItr == switchMap.end()) {
        std::cout<<"****REDDRAGON_PORT_MODULE["<<GetBrick()<<","<<GetModule()<<"]::flipSwitch(switch="<<switch_<<") ****Invalid switch"<<std::endl;
        return;
    }

    switchInfo si(swItr->second);

    // read register
    unsigned short value = reg.read(si.address);

    // flip bit, xor it.
    value ^= si.bit;

    // write register (forcing write enable bit)
    reg.write(si.address, value | si.we_bit);

    if (REDDRAGONHW->IsDMDx())
        doTag(hwc, SWITCH_DELAY*1e6);
    else
        hwc.usDelay() |= reg.getTag((int)(SWITCH_DELAY*1e6)).get();

    if (si.address == SWITCH_B && (si.we_bit & SWITCH_B_GRP_WE)) {
        if (value & SWITCH_B_SW11)
            if (value & SWITCH_B_SW12) srcPortCache = RF_PORT_1;
            else                       srcPortCache = RF_PORT_3;
        else
            if (value & SWITCH_B_SW19) srcPortCache = RF_PORT_4;
            else                       srcPortCache = RF_PORT_2;
    }
}

//-------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------------------------------
// Internal register access section.
//-------------------------------------------------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------------------------------------------------
// Input source control.
void REDDRAGON_PORT_MODULE::setSrcIn(Core::Register &reg, RF_PORT_SRC_MODE mode, double dsa, RF_PORT_SRC_GAIN gain)
{
    using namespace REDDRAGON_BRICK::PORT_ONLY::RF; // Input Mode Bits
    static unsigned short srcModeBits[] = {
        //        SWA_1_WE |      SW01     |     SW15      |     SW16
        (SWITCH_A_SWA_1_WE | SWITCH_A_SW01 |       0       | SWITCH_A_SW16), // RF_PORT_SRC_MODE_ISOLATED (DETECTOR)
        (SWITCH_A_SWA_1_WE |        0      |       0       |       0      ), // RF_PORT_SRC_MODE_A
        (SWITCH_A_SWA_1_WE | SWITCH_A_SW01 | SWITCH_A_SW15 | SWITCH_A_SW16)  // RF_PORT_SRC_MODE_B
    };

    // Source Gain Mode
    static unsigned short srcGainBits[] = {
        //        SWA_0_WE |     SW10      |     SW17      |     SW18
        (SWITCH_A_SWA_0_WE |      0        | SWITCH_A_SW17 |       0      ), // RF_PORT_SRC_NOISE
        (SWITCH_A_SWA_0_WE |      0        |       0       |       0      ), // RF_PORT_SRC_GAIN_OFF
        (SWITCH_A_SWA_0_WE | SWITCH_A_SW10 |       0       | SWITCH_A_SW18)  // RF_PORT_SRC_GAIN_ON
    };

    //if ignore value is passed, we don't want to touch any dsas, including the non-used leg that would be terminated
    if (dsa != RF_DSA_IGNORE) {
        if (mode == RF_PORT_SRC_MODE_A) { // If Mode A, set Mode B DSA to max
            setSingleDSA(reg, RD_DSA_5, dsa);
            setSingleDSA(reg, RD_DSA_6, 31.75);
        }
        else if (mode == RF_PORT_SRC_MODE_B) { // If Mode B, set Mode A DSA to max
            setSingleDSA(reg, RD_DSA_5, 31.75);
            setSingleDSA(reg, RD_DSA_6, dsa);
        }
        else if (mode == RF_PORT_SRC_MODE_ISOLATED) { // If Isolated (detector mode), set both A/B to dsa for detector measurements.
            setSingleDSA(reg, RD_DSA_5, dsa);
            setSingleDSA(reg, RD_DSA_6, dsa);
        }
    }
    if ((mode < RF_PORT_SRC_MODE_ISOLATED) || (mode > RF_PORT_SRC_MODE_B) || (gain < RF_PORT_SRC_NOISE) || (gain > RF_PORT_SRC_GAIN_ON)) {
        std::cout<<"****REDDRAGON_PORT_MODULE["<<GetBrick()<<","<<GetModule()<<"]::setSrcIn(mode="<<mode<<",gain="<<gain<<") ****Invalid Mode or Gain"<<std::endl;
    }
    else
        reg.write(SWITCH_A, srcModeBits[mode] | srcGainBits[gain]);
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
// Noise source (ENR - CR1) on/off control.
void REDDRAGON_PORT_MODULE::enableNoise(Core::Register &reg, bool noise)
{
    using namespace REDDRAGON_BRICK::PORT_ONLY::RF; // turn noise source on or off
    reg.write(SWITCH_A, SWITCH_A_NOISE_ON_WE | (noise ? SWITCH_A_NOISE_ON: 0));
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
// Source PA analog power control.  **** Needs at least 15 us spacing between updates.  FPGA talks I2c to program level. ****
// returns PA delay
int REDDRAGON_PORT_MODULE::setSrcPA(Core::Register &reg, unsigned srcPaPwr)
{   
    paGainControlDelay = 0;
    int codeDiff = srcPaPwr - srcPaPwrCache;
    codeDiff = MATH.Abs(codeDiff);
    // Create delay array
    const int codegroups = 6;
    double paDelays[codegroups] = { 350, 550, 800, 1050, 1250, 1450 };

    // Get indexing for PA code change
    // PA code index
    int codeindex = codeDiff/10;
    if(codeindex > 5) codeindex = 5;
    // Get delay from the table
    paGainControlDelay = paDelays[codeindex];

    srcPaPwrCache = srcPaPwr;

    setDigitalPotentiometer(reg, 1, 2, srcPaPwr);
    if(REDDRAGON_DRIVER::GetRDDriver()->GetOldDelaysFlag() == true)
    {
        paGainControlDelay = 0;
    }

    // Apply PAx PA delay here, DMDx applies this delay later in doTag()
    if (!REDDRAGONHW->IsDMDx())
    {
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        hwc.usDelay() |= reg.getTag((int)paGainControlDelay).get();
    }

    return paGainControlDelay;
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
// Source PA analog power control readback
unsigned REDDRAGON_PORT_MODULE::getSrcPA(void)
{   
    return srcPaPwrCache;
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
// Connect source path to the selected port.
void REDDRAGON_PORT_MODULE::connSrcPort(Core::Register &reg, RF_PORT port)
{
    using namespace REDDRAGON_BRICK::PORT_ONLY::RF; //bits to select the right port of the port module
    static unsigned short PortSwitchBits[] = {
        //      B_GRP_WE |      SW11     |     SW12      |     SW19
        (SWITCH_B_GRP_WE | SWITCH_B_SW11 | SWITCH_B_SW12 |       0      ),  // RF_PORT_1
        (SWITCH_B_GRP_WE |        0      |        0      |       0      ),  // RF_PORT_2
        (SWITCH_B_GRP_WE | SWITCH_B_SW11 |        0      |       0      ),  // RF_PORT_3
        (SWITCH_B_GRP_WE |        0      |        0      | SWITCH_B_SW19)   // RF_PORT_4
    };

    unsigned pIdx(port - RF_PORT_1);
    if (pIdx >= 4)
        std::cout<<"****REDDRAGON_PORT_MODULE["<<GetBrick()<<","<<GetModule()<<"]::connSrcPort(port="<<port<<") ****Invalid Port"<<std::endl;
    else 
        reg.write(SWITCH_B, PortSwitchBits[pIdx]);

    srcPortCache = port;
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
// Set Dut connection mode for port.
void REDDRAGON_PORT_MODULE::setPortMode(Core::Register &reg, RF_PORT port, RF_PORT_RCV_MODE mode, double dutDSA, double vecDSA)
{
    using namespace REDDRAGON_BRICK::PORT_ONLY::RF; // program port mode switches
    static unsigned short portBits[4][6] = {
        // PORT A
        {
            (SWITCH_B_SW04_WE |        0     ),    // RF_PORT_RCV_MODE_ISOLATED
            (SWITCH_B_SW04_WE |        0     ),    // RF_PORT_RCV_MODE_SCALAR
            (SWITCH_B_SW04_WE | SWITCH_B_SW04),    // RF_PORT_RCV_MODE_INCIDENT
            (SWITCH_B_SW04_WE |        0     ),    // RF_PORT_RCV_MODE_REFLECTED_TERM
            (SWITCH_B_SW04_WE | SWITCH_B_SW04),    // RF_PORT_RCV_MODE_SOURCE
            (SWITCH_B_SW04_WE | SWITCH_B_SW04)     // RF_PORT_RCV_MODE_REFLECTED_SRC
        },

        // PORT B
        {
            (SWITCH_B_SW08_WE |        0     ),    // RF_PORT_RCV_MODE_ISOLATED
            (SWITCH_B_SW08_WE |        0     ),    // RF_PORT_RCV_MODE_SCALAR
            (SWITCH_B_SW08_WE | SWITCH_B_SW08),    // RF_PORT_RCV_MODE_INCIDENT
            (SWITCH_B_SW08_WE |        0     ),    // RF_PORT_RCV_MODE_REFLECTED_TERM
            (SWITCH_B_SW08_WE | SWITCH_B_SW08),    // RF_PORT_RCV_MODE_SOURCE
            (SWITCH_B_SW08_WE | SWITCH_B_SW08)     // RF_PORT_RCV_MODE_REFLECTED_SRC
        },

        // PORT C
        {
            (SWITCH_B_SW02_WE |        0     ),    // RF_PORT_RCV_MODE_ISOLATED
            (SWITCH_B_SW02_WE |        0     ),    // RF_PORT_RCV_MODE_SCALAR
            (SWITCH_B_SW02_WE | SWITCH_B_SW02),    // RF_PORT_RCV_MODE_INCIDENT
            (SWITCH_B_SW02_WE |        0     ),    // RF_PORT_RCV_MODE_REFLECTED_TERM
            (SWITCH_B_SW02_WE | SWITCH_B_SW02),    // RF_PORT_RCV_MODE_SOURCE
            (SWITCH_B_SW02_WE | SWITCH_B_SW02)     // RF_PORT_RCV_MODE_REFLECTED_SRC
        },

        // PORT D
        {
            (SWITCH_B_SW09_WE |        0     ),    // RF_PORT_RCV_MODE_ISOLATED
            (SWITCH_B_SW09_WE |        0     ),    // RF_PORT_RCV_MODE_SCALAR
            (SWITCH_B_SW09_WE | SWITCH_B_SW09),    // RF_PORT_RCV_MODE_INCIDENT
            (SWITCH_B_SW09_WE |        0     ),    // RF_PORT_RCV_MODE_REFLECTED_TERM
            (SWITCH_B_SW09_WE | SWITCH_B_SW09),    // RF_PORT_RCV_MODE_SOURCE
            (SWITCH_B_SW09_WE | SWITCH_B_SW09)     // RF_PORT_RCV_MODE_REFLECTED_SRC
        }
    };
    //Vector Portion of Switches
    // program input mode  1: 3,5 | 2: 6,7 | 3: 38,37 | 4: 36,35
    static unsigned short vectorBits[4][6] = {
        //port A
        {
            ((      0          |        0     ) | (SWITCH_E_SW05_WE |        0     )),    // RF_PORT_RCV_MODE_ISOLATED
            ((      0          |        0     ) | (SWITCH_E_SW05_WE | SWITCH_E_SW05)),    // RF_PORT_RCV_MODE_SCALAR
            ((SWITCH_E_SW03_WE |        0     ) | (SWITCH_E_SW05_WE |        0     )),    // RF_PORT_RCV_MODE_INCIDENT
            ((SWITCH_E_SW03_WE | SWITCH_E_SW03) | (SWITCH_E_SW05_WE |        0     )),    // RF_PORT_RCV_MODE_REFLECTED_TERM
            ((SWITCH_E_SW03_WE | SWITCH_E_SW03) | (SWITCH_E_SW05_WE | SWITCH_E_SW05)),    // RF_PORT_RCV_MODE_SOURCE
            ((SWITCH_E_SW03_WE | SWITCH_E_SW03) | (SWITCH_E_SW05_WE |        0     ))     // RF_PORT_RCV_MODE_REFLECTED_SRC
        },

        //port B
        {
            ((      0          |        0     ) | (SWITCH_E_SW07_WE |        0     )),    // RF_PORT_RCV_MODE_ISOLATED
            ((      0          |        0     ) | (SWITCH_E_SW07_WE | SWITCH_E_SW07)),    // RF_PORT_RCV_MODE_SCALAR
            ((SWITCH_E_SW06_WE |        0     ) | (SWITCH_E_SW07_WE |        0     )),    // RF_PORT_RCV_MODE_INCIDENT
            ((SWITCH_E_SW06_WE | SWITCH_E_SW06) | (SWITCH_E_SW07_WE |        0     )),    // RF_PORT_RCV_MODE_REFLECTED_TERM
            ((SWITCH_E_SW06_WE | SWITCH_E_SW06) | (SWITCH_E_SW07_WE | SWITCH_E_SW07)),    // RF_PORT_RCV_MODE_SOURCE
            ((SWITCH_E_SW06_WE | SWITCH_E_SW06) | (SWITCH_E_SW07_WE |        0     ))     // RF_PORT_RCV_MODE_REFLECTED_SRC
        },

        //port C
        {
            ((      0          |        0     ) | (SWITCH_E_SW37_WE |        0     )),    // RF_PORT_RCV_MODE_ISOLATED
            ((      0          |        0     ) | (SWITCH_E_SW37_WE | SWITCH_E_SW37)),    // RF_PORT_RCV_MODE_SCALAR
            ((SWITCH_E_SW38_WE |        0     ) | (SWITCH_E_SW37_WE |        0     )),    // RF_PORT_RCV_MODE_INCIDENT
            ((SWITCH_E_SW38_WE | SWITCH_E_SW38) | (SWITCH_E_SW37_WE |        0     )),    // RF_PORT_RCV_MODE_REFLECTED_TERM
            ((SWITCH_E_SW38_WE | SWITCH_E_SW38) | (SWITCH_E_SW37_WE | SWITCH_E_SW37)),    // RF_PORT_RCV_MODE_SOURCE
            ((SWITCH_E_SW38_WE | SWITCH_E_SW38) | (SWITCH_E_SW37_WE |        0     ))     // RF_PORT_RCV_MODE_REFLECTED_SRC
        },

        //port D
        {
            ((      0          |        0     ) | (SWITCH_E_SW35_WE |        0     )),    // RF_PORT_RCV_MODE_ISOLATED
            ((      0          |        0     ) | (SWITCH_E_SW35_WE | SWITCH_E_SW35)),    // RF_PORT_RCV_MODE_SCALAR
            ((SWITCH_E_SW36_WE |        0     ) | (SWITCH_E_SW35_WE |        0     )),    // RF_PORT_RCV_MODE_INCIDENT
            ((SWITCH_E_SW36_WE | SWITCH_E_SW36) | (SWITCH_E_SW35_WE |        0     )),    // RF_PORT_RCV_MODE_REFLECTED_TERM
            ((SWITCH_E_SW36_WE | SWITCH_E_SW36) | (SWITCH_E_SW35_WE | SWITCH_E_SW35)),    // RF_PORT_RCV_MODE_SOURCE
            ((SWITCH_E_SW36_WE | SWITCH_E_SW36) | (SWITCH_E_SW35_WE |        0     ))     // RF_PORT_RCV_MODE_REFLECTED_SRC
        },
    };

    unsigned pIdx(port - RF_PORT_1);
    if ((pIdx >= 4) || (mode < RF_PORT_RCV_MODE_ISOLATED) || (mode > RF_PORT_RCV_MODE_REFLECTED_SRC)) {
        std::cout<<"****REDDRAGON_PORT_MODULE["<<GetBrick()<<","<<GetModule()<<"]::setPortMode(port="<<port<<",mode="<<mode<<") ****Invalid Port or Mode"<<std::endl;
        return; // Crash protect from array out of bounds indexing.
    }
       
    setDutDsa(reg, port, dutDSA);
    reg.write(SWITCH_B, portBits[pIdx][mode]);

    //if we're setting source, and the current RcvMode for this port module is Incident or Reflected, don't modify the vector switches
    //and DSA or the measure setup will be overwriten
    bool skipVector = (mode == RF_PORT_RCV_MODE_SOURCE) && (RcvMode == RF_PORT_RCV_MODE_INCIDENT || RcvMode == RF_PORT_RCV_MODE_REFLECTED_SRC);
    if (!skipVector) {
        reg.write(SWITCH_E, vectorBits[pIdx][mode]);
        setVecDsa(reg, port, vecDSA);
    }
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
// Turn measure path scalar gain on/off / terminate DUT.
void REDDRAGON_PORT_MODULE::setPortMsrGain(Core::Register &reg, RF_PORT port, RF_PORT_GAIN gain)
{
    using namespace REDDRAGON_BRICK::PORT_ONLY::RF;
    static unsigned short bits[4][3] = {
        //port A 29 30 31
        {
            (SWITCH_C_SWC_0_WE |        0      | SWITCH_C_SW30 |        0     ),    //TERMINATE DUT
            (SWITCH_C_SWC_0_WE |        0      |        0      |        0     ),    //GAIN_OFF (BYPASS)
            (SWITCH_C_SWC_0_WE | SWITCH_C_SW29 | SWITCH_C_SW30 | SWITCH_C_SW31)     //GAIN ON
        },

        //port B  26 27 28
        {
            (SWITCH_C_SWC_1_WE |        0      | SWITCH_C_SW27 |        0     ),     //TERMINATED
            (SWITCH_C_SWC_1_WE |        0      |        0      |        0     ),     //GAIN_OFF (BYPASS)
            (SWITCH_C_SWC_1_WE | SWITCH_C_SW26 | SWITCH_C_SW27 | SWITCH_C_SW28)      //GAIN ON
        },

        //port C  23 24 25
        {
            (SWITCH_C_SWC_2_WE |        0      | SWITCH_C_SW24 |        0     ),     //TERMINATED
            (SWITCH_C_SWC_2_WE |        0      |        0      |        0     ),     //GAIN_OFF (BYPASS)
            (SWITCH_C_SWC_2_WE | SWITCH_C_SW23 | SWITCH_C_SW24 | SWITCH_C_SW25)      //GAIN ON
        },

        //port D  20 21 22
        {
            (SWITCH_C_SWC_3_WE |        0      | SWITCH_C_SW21 |        0     ),     //TERMINATED
            (SWITCH_C_SWC_3_WE |        0      |        0      |        0     ),     //GAIN_OFF (BYPASS)
            (SWITCH_C_SWC_3_WE | SWITCH_C_SW20 | SWITCH_C_SW21 | SWITCH_C_SW22)      //GAIN ON
        }
    };

    unsigned pIdx(port - RF_PORT_1);
    if ((pIdx >= 4) || (gain < RF_PORT_GAIN_TERMINATED) || (gain > RF_PORT_GAIN_ON)) 
        std::cout<<"****REDDRAGON_PORT_MODULE["<<GetBrick()<<","<<GetModule()<<"]::setPortGain(port="<<port<<",gain="<<gain<<") ****Invalid Port or Gain"<<std::endl;
    else {
        reg.write(SWITCH_C, bits[pIdx][gain]);
        gdtPortGain[pIdx]  = gain;
    }
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_PORT_MODULE::setDutDsa(Core::Register &reg, RF_PORT port, double dsa)
{
    if (dsa == RF_DSA_IGNORE) return;
    switch(port) {
    case RF_PORT_1: setSingleDSA(reg, RD_DSA_1, dsa); break;
    case RF_PORT_2: setSingleDSA(reg, RD_DSA_2, dsa); break;
    case RF_PORT_3: setSingleDSA(reg, RD_DSA_3, dsa); break;
    case RF_PORT_4: setSingleDSA(reg, RD_DSA_4, dsa); break;
    case RF_PORT_ALL:
        setSingleDSA(reg, RD_DSA_1, dsa); // Typically will be max value(31.75)
        setSingleDSA(reg, RD_DSA_2, dsa);
        setSingleDSA(reg, RD_DSA_3, dsa);
        setSingleDSA(reg, RD_DSA_4, dsa);
        break;
    default:  
        std::cout<<"****REDDRAGON_PORT_MODULE["<<GetBrick()<<","<<GetModule()<<"]::setDutDSA(port="<<port<<") ****Invalid Port"<<std::endl;
    }
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_PORT_MODULE::setVecDsa(Core::Register &reg, RF_PORT port, double dsa)
{
    if (dsa == RF_DSA_IGNORE) return;
    switch(port) {
    case RF_PORT_1: setSingleDSA(reg, RD_DSA_8,  dsa); break;
    case RF_PORT_2: setSingleDSA(reg, RD_DSA_11, dsa); break;
    case RF_PORT_3: setSingleDSA(reg, RD_DSA_9,  dsa); break;
    case RF_PORT_4: setSingleDSA(reg, RD_DSA_10, dsa); break;
    case RF_PORT_ALL:
        setSingleDSA(reg, RD_DSA_8,  dsa); // Typically will be max value(31.75)
        setSingleDSA(reg, RD_DSA_11, dsa);
        setSingleDSA(reg, RD_DSA_8,  dsa);
        setSingleDSA(reg, RD_DSA_10, dsa);
        break;
    default:  
        std::cout<<"****REDDRAGON_PORT_MODULE["<<GetBrick()<<","<<GetModule()<<"]::setVecDSA(port="<<port<<") ****Invalid Port"<<std::endl;
    }
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
// Connect port to measure path
void REDDRAGON_PORT_MODULE::connMsrPort(Core::Register &reg, RF_PORT port)
{
    using namespace REDDRAGON_BRICK::PORT_ONLY::RF; //bits to select the right port of the port module to measure path.
    static unsigned short portBits[] = {
        //   SW33/SW34_WE      SW33/SW34            SW32_WE            SW32
        //----------------   -------------     ----------------   -------------
        ((SWITCH_D_SW33_WE | SWITCH_D_SW33) | (SWITCH_D_SW32_WE | SWITCH_D_SW32)),  // RF_PORT_1
        ((SWITCH_D_SW34_WE |        0     ) | (SWITCH_D_SW32_WE |        0     )),  // RF_PORT_2
        ((SWITCH_D_SW33_WE |        0     ) | (SWITCH_D_SW32_WE | SWITCH_D_SW32)),  // RF_PORT_3
        ((SWITCH_D_SW34_WE | SWITCH_D_SW34) | (SWITCH_D_SW32_WE |        0     ))   // RF_PORT_4
    };

    unsigned pIdx(port - RF_PORT_1);
    if (pIdx >= 4)
        std::cout<<"****REDDRAGON_PORT_MODULE["<<GetBrick()<<","<<GetModule()<<"]::connMsrPort(port="<<port<<") ****Invalid Port"<<std::endl;
    else 
        reg.write(SWITCH_D, portBits[pIdx]);

    gdtRcvPort = port;
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
// Set RF measure path gain and select Discriminator.
void REDDRAGON_PORT_MODULE::setMsrRf(Core::Register &reg, RF_PORT_GAIN gain, RF_PORT_DISCRIMINATOR discrim)
{
    using namespace REDDRAGON_BRICK::PORT_ONLY::RF;
    static unsigned short gainBits[] =
    {
        SWITCH_F_SWF_0_WE | SWITCH_F_SW47,                                 //TERMINATED
        SWITCH_F_SWF_0_WE,                                                 //GAIN_OFF (BYPASS)
        SWITCH_F_SWF_0_WE | SWITCH_F_SW46 | SWITCH_F_SW47 | SWITCH_F_SW48  //GAIN ON
    };
    static unsigned short discBits[] = {
        //SWITCH_F_SW39_V1   SWITCH_F_SW39_V2     SWITCH_F_SW40_V1   SWITCH_F_SW40_V2
        //----------------   ----------------     ----------------   ----------------
        ((       0         |        0        ) | (SWITCH_F_SW40_V1 |        0        )), // RF_PORT_DISCRIMINATOR_3_2GHZ,
        ((SWITCH_F_SW39_V1 |        0        ) | (       0         |        0        )), // RF_PORT_DISCRIMINATOR_1_6GHZ,
        ((       0         | SWITCH_F_SW39_V2) | (SWITCH_F_SW40_V1 | SWITCH_F_SW40_V2)), // RF_PORT_DISCRIMINATOR_BYPASS,
        ((SWITCH_F_SW39_V1 | SWITCH_F_SW39_V2) | (       0         | SWITCH_F_SW40_V2))  // RF_PORT_DISCRIMINATOR_5GHZ,
    };

    int rval(0);
    if ((int)gain != -1) { // DCV passes gain as -1 to only program discriminator.
        if ((gain < RF_PORT_GAIN_TERMINATED) || (gain > RF_PORT_GAIN_ON)) {
            std::cout<<"****REDDRAGON_PORT_MODULE["<<GetBrick()<<","<<GetModule()<<"]::setMsrRF(gain="<<gain<<") ****Invalid Gain"<<std::endl;
        }
        else rval |= gainBits[gain];
    }
    if ((int)discrim != -1) { // DCV passes discrim as -1 to only program gain
        if ((discrim < RF_PORT_DISCRIMINATOR_3_2GHZ) || (discrim > RF_PORT_DISCRIMINATOR_5GHZ)) {
            std::cout<<"****REDDRAGON_PORT_MODULE["<<GetBrick()<<","<<GetModule()<<"]::setMsrRF(discrim="<<discrim<<") ****Invalid Discrim"<<std::endl;
        }
        else rval |= SWITCH_F_SWF_3_WE | SWITCH_F_SWF_2_WE | discBits[discrim];
    }
    if (rval) reg.write(SWITCH_F, rval);

    gdtRcvDiscriminator = discrim;
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
// Set IF measure path diplexer and filter.
void REDDRAGON_PORT_MODULE::setMsrIf(Core::Register &reg, RF_PORT_DIPLEXER diplexer, RF_PORT_FILTER filter)
{
    using namespace REDDRAGON_BRICK::PORT_ONLY::RF;
    static unsigned short diplexBits[] = {
        // SWITCH_H_SW56_V1  SWITCH_H_SW56_V2   SWITCH_H_SW56_V3       SWITCH_H_SW58_V1   SWITCH_H_SW58_V2   SWITCH_H_SW58_V3
        // ---------------   ----------------   ----------------       ----------------   ----------------   ----------------
        (         0        | SWITCH_H_SW56_V2 |         0        ) | (         0        | SWITCH_H_SW58_V2 | SWITCH_H_SW58_V3 ),  // RF_PORT_DIPLEXER_7MHZ,
        (         0        |         0        | SWITCH_H_SW56_V3 ) | ( SWITCH_H_SW58_V1 |         0        |         0        ),  // RF_PORT_DIPLEXER_50MHZ,
        (         0        | SWITCH_H_SW56_V2 | SWITCH_H_SW56_V3 ) | (         0        | SWITCH_H_SW58_V2 |         0        ),  // RF_PORT_DIPLEXER_200MHZ,
        (         0        |         0        |         0        ) | ( SWITCH_H_SW58_V1 |         0        | SWITCH_H_SW58_V3 ),  // RF_PORT_DIPLEXER_BYPASS,
        ( SWITCH_H_SW56_V1 |         0        |         0        ) | (         0        |         0        | SWITCH_H_SW58_V3 ),  // RF_PORT_DIPLEXER_400MHZ,
        ( SWITCH_H_SW56_V1 |         0        | SWITCH_H_SW56_V3 ) | (         0        |         0        |         0        ),  // RF_PORT_DIPLEXER_800MHZ,
        (         0        |         0        |         0        ) | ( SWITCH_H_SW58_V1 |         0        | SWITCH_H_SW58_V3 )   // RF_PORT_DIPLEXER_3200MHZ,
    };
    static unsigned short filterBits[] = {
        //SWITCH_H_SW13_V1   SWITCH_H_SW13_V2   SWITCH_H_SW13_V3     SWITCH_H_SW14_V1   SWITCH_H_SW14_V2   SWITCH_H_SW14_V3
        //----------------   ----------------   ----------------     ----------------   ----------------   ----------------
        ((       0         |        0         |        0        ) | (SWITCH_H_SW14_V1 | SWITCH_H_SW14_V2 | SWITCH_H_SW14_V3)), // RF_RD_FILTER_BP_1MHZ = 0,
        ((       0         |        0         | SWITCH_H_SW13_V3) | (SWITCH_H_SW14_V1 | SWITCH_H_SW14_V2 |       0         )), // RF_RD_FILTER_HP_1000MHZ = 1,
        ((       0         | SWITCH_H_SW13_V2 |        0        ) | (SWITCH_H_SW14_V1 |        0         | SWITCH_H_SW14_V3)), // RF_RD_FILTER_LP_50MHZ = 2,
        ((       0         | SWITCH_H_SW13_V2 | SWITCH_H_SW13_V3) | (SWITCH_H_SW14_V1 |        0         |       0         )), // RF_RD_FILTER_LP_1000MHZ = 3,
        ((SWITCH_H_SW13_V1 |        0         |        0        ) | (       0         | SWITCH_H_SW14_V2 | SWITCH_H_SW14_V3)), // RF_RD_FILTER_BYPASS = 4,
        ((SWITCH_H_SW13_V1 |        0         | SWITCH_H_SW13_V3) | (       0         | SWITCH_H_SW14_V2 |        0        )), // RF_RD_FILTER_LP_100MHZ = 5,
        ((SWITCH_H_SW13_V1 | SWITCH_H_SW13_V2 |        0        ) | (       0         |        0         | SWITCH_H_SW14_V3)), // RF_RD_FILTER_LP_200MHZ = 6,
        ((SWITCH_H_SW13_V1 | SWITCH_H_SW13_V2 | SWITCH_H_SW13_V3) | (       0         |        0         |        0        ))  // RF_RD_FILTER_LP_25MHZ = 7,
    };

    if ((diplexer < RF_PORT_DIPLEXER_7MHZ) || (diplexer > RF_PORT_DIPLEXER_3200MHZ) ||
        (filter   < RF_RD_FILTER_BP_1MHZ)  || (filter   > RF_RD_FILTER_LP_25MHZ)) {
        std::cout<<"****REDDRAGON_PORT_MODULE["<<GetBrick()<<","<<GetModule()<<"]::setMsrIf(diplexer="<<diplexer
                 <<",filter="<<filter<<") ****Invalid Diplexer or Filter"<<std::endl;
    }
    else 
        reg.write(SWITCH_H, ((SWITCH_H_SWH_3_WE | SWITCH_H_SWH_1_WE | diplexBits[diplexer]) |
                             (SWITCH_H_SWH_0_WE | SWITCH_H_SWH_2_WE | filterBits[filter])));

    gdtRcvDiplexer = diplexer; // save to cache
    gdtRcvFilter = filter;
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
// Set IF measure path DSA
void REDDRAGON_PORT_MODULE::setMsrIfDsa(Core::Register &reg, double dsa)
{
    setSingleDSA(reg, RD_DSA_7, dsa);
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
// Connect LO input to terminator or to mixer.
void REDDRAGON_PORT_MODULE::terminateLO(Core::Register &reg, bool terminate)
{
    using namespace REDDRAGON_BRICK::PORT_ONLY::RF;
    reg.write(SWITCH_G, SWITCH_G_SW49_WE | (terminate ? 0 : SWITCH_G_SW49));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_PORT_MODULE::Dump()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_PORT_MODULE::Dump()
{
    if (REDDRAGONDebug & RF_DEBUG_MODULE) 
        dump(Core::HWContext::getCurrentThreadHWContext(), REDDRAGON_DRIVER::getDebugLog());
}

void REDDRAGON_PORT_MODULE::dump(Core::HWContext &hwc, std::ostream &ostr, const std::string &offs)
{
    std::stringstream errStr;
    if (!getConfigMod().isAlive(hwc, &errStr))
        ostr<<"ConfigErr:Brick"<<GetBrick()<<":"<<getConfigMod()<<" == "<<errStr.str()<<std::endl;

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    using namespace REDDRAGON_BRICK::PORT_ONLY::RF;
    reg.setOffs(getConfigMod().getRegOffset());

    /*// registers
      unsigned int atten = reg.read(ATTEN);
      unsigned int detena = reg.read(DET_ENA);
      unsigned int pwrena = reg.read(PWR_ENA);
      unsigned int digipot0 = reg.read(DIGIPOT0);
      unsigned int digipot1 = reg.read(DIGIPOT1);*/

    // unsigned int atten = reg.read(ATTEN);
    unsigned int switchA = reg.read(SWITCH_A);
    unsigned int switchB = reg.read(SWITCH_B);
    unsigned int switchC = reg.read(SWITCH_C);
    unsigned int switchD = reg.read(SWITCH_D);
    unsigned int switchE = reg.read(SWITCH_E);
    unsigned int switchF = reg.read(SWITCH_F);
    unsigned int switchH = reg.read(SWITCH_H);
    if ((switchA == 0xffff) && (switchB == 0xffff) && (switchC == 0xffff) && (switchD == 0xffff) && (switchE == 0xffff)
        && (switchF == 0xffff) && (switchF == 0xffff) && !getConfigMod().doesExist()) 
        return; // No need to print more than the configErr.

    // header
    ostr<<offs<<"Brick "<<GetBrick()<<": Port Module "<<GetModule()<<"\n"
        <<offs<<" Port Input Switches: [SW1: "<<(switchA & SWITCH_A_SW01? 1 : 0)
        <<" | SW15: "<<(switchA & SWITCH_A_SW15? 1 : 0)
        <<" | SW16: "<<(switchA & SWITCH_A_SW16? 1 : 0)
        <<" | SW10: "<<(switchA & SWITCH_A_SW10? 1 : 0)
        <<" | SW17: "<<(switchA & SWITCH_A_SW17? 1 : 0)
        <<" | SW18: "<<(switchA & SWITCH_A_SW18? 1 : 0)<<"]\n"
        <<offs<<" Selection: [SW11: "<<(switchB & SWITCH_B_SW11? 1 : 0)
        <<" | SW12: "<<(switchB & SWITCH_B_SW12? 1 : 0)
        <<" | SW19: "<<(switchB & SWITCH_B_SW19? 1 : 0)<<"]\n";
    ostr<<offs<<" Switches: Port A: [SW5: "<<(switchE & SWITCH_E_SW05? 1 : 0)
        <<" | SW29: "<<(switchC & SWITCH_C_SW29? 1 : 0)
        <<" | SW30: "<<(switchC & SWITCH_C_SW30? 1 : 0)
        <<" | SW31: "<<(switchC & SWITCH_C_SW31? 1 : 0)
        <<" | SW4: " <<(switchB & SWITCH_B_SW04? 1 : 0)
        <<" | SW3: " <<(switchE & SWITCH_E_SW03? 1 : 0)<<"]\n";
    ostr<<offs<<" Switches: Port B: [SW7: "<<(switchE & SWITCH_E_SW07? 1 : 0)
        <<" | SW26: "<<(switchC & SWITCH_C_SW26? 1 : 0)
        <<" | SW27: "<<(switchC & SWITCH_C_SW27? 1 : 0)
        <<" | SW28: "<<(switchC & SWITCH_C_SW28? 1 : 0)
        <<" | SW8: " <<(switchB & SWITCH_B_SW08? 1 : 0)
        <<" | SW6: " <<(switchE & SWITCH_E_SW06? 1 : 0)<<"]\n";
    ostr<<offs<<" Switches: Port C: [SW37: "<<(switchE & SWITCH_E_SW37? 1 : 0)
        <<" | SW23: "<<(switchC & SWITCH_C_SW23? 1 : 0)
        <<" | SW24: "<<(switchC & SWITCH_C_SW24? 1 : 0)
        <<" | SW25: "<<(switchC & SWITCH_C_SW25? 1 : 0)
        <<" | SW2: " <<(switchB & SWITCH_B_SW02? 1 : 0)
        <<" | SW38: "<<(switchE & SWITCH_E_SW38? 1 : 0)<<"]\n";
    ostr<<offs<<" Switches: Port D: [SW35: "<<(switchE & SWITCH_E_SW35? 1 : 0)
        <<" | SW20: "<<(switchC & SWITCH_C_SW20? 1 : 0)
        <<" | SW21: "<<(switchC & SWITCH_C_SW21? 1 : 0)
        <<" | SW22: "<<(switchC & SWITCH_C_SW22? 1 : 0)
        <<" | SW9: " <<(switchB & SWITCH_B_SW09? 1 : 0)
        <<" | SW36: "<<(switchE & SWITCH_E_SW36? 1 : 0)<<"]\n";
    ostr<<offs<<" Port Rcv Selection: [SW32: "<<(switchD & SWITCH_D_SW32? 1 : 0)
        <<" | SW33: "<<(switchD & SWITCH_D_SW33? 1 : 0)
        <<" | SW34: "<<(switchD & SWITCH_D_SW34? 1 : 0)<<"]\n";
    ostr<<offs<<" Shared RF Gain Block (LNA #2): [SW46: "<<(switchF & SWITCH_F_SW46? 1 : 0)
        <<" | SW47: "<<(switchF & SWITCH_F_SW47? 1 : 0)
        <<" | SW48: "<<(switchF & SWITCH_F_SW48? 1 : 0)<<"]\n";

    //discriminator
    unsigned short SW39_V1 = switchF & SWITCH_F_SW39_V1? 1 : 0;
    unsigned short SW39_V2 = switchF & SWITCH_F_SW39_V2? 1 : 0;
    unsigned short SW40_V1 = switchF & SWITCH_F_SW40_V1? 1 : 0;
    unsigned short SW40_V2 = switchF & SWITCH_F_SW40_V2? 1 : 0;
    std::string discStr;
    if (SW39_V1 && !SW39_V2 && !SW40_V1 && !SW40_V2)
        discStr = "1.6GHz HPF";
    else if (!SW39_V1 && !SW39_V2 && SW40_V1 && !SW40_V2)
        discStr = "3.2GHz HPF";
    else if (SW39_V1 && SW39_V2 && !SW40_V1 && SW40_V2)
        discStr = "5GHz HPF";
    else if (!SW39_V1 && SW39_V2 && SW40_V1 && SW40_V2)
        discStr = "Bypass";
    else
        discStr = "ERR: UNKNOWN";

    ostr<<offs<<" RF Discriminator: [SW39_V1: "<<SW39_V1
        <<" | SW39_V2: "<<SW39_V2
        <<" | SW40_V1: "<<SW40_V1
        <<" | SW40_V2: "<<SW40_V2
        <<" | Type: "<<discStr<<"]\n"; 

    //diplexer
    unsigned short SW56_V1 = switchH & SWITCH_H_SW56_V1? 1 : 0;
    unsigned short SW56_V2 = switchH & SWITCH_H_SW56_V2? 1 : 0;
    unsigned short SW56_V3 = switchH & SWITCH_H_SW56_V3? 1 : 0;
    unsigned short SW58_V1 = switchH & SWITCH_H_SW58_V1? 1 : 0;
    unsigned short SW58_V2 = switchH & SWITCH_H_SW58_V2? 1 : 0;
    unsigned short SW58_V3 = switchH & SWITCH_H_SW58_V3? 1 : 0;
    std::string diplexStr;
    if (!SW56_V1 && !SW56_V2 && !SW56_V3 && SW58_V1 && !SW58_V2 && SW58_V3)
        diplexStr = "3200MHz LPF";
    else if (!SW56_V1 && !SW56_V2 && SW56_V3 && SW58_V1 && !SW58_V2 && !SW58_V3)
        diplexStr = "50MHz Diplexer";
    else if (!SW56_V1 && SW56_V2 && !SW56_V3 && !SW58_V1 && SW58_V2 && SW58_V3)
        diplexStr = "7 MHz Diplexer";
    else if (!SW56_V1 && SW56_V2 && SW56_V3 && !SW58_V1 && SW58_V2 && !SW58_V3)
        diplexStr = "200MHz Diplexer";
    else if (SW56_V1 && !SW56_V2 && !SW56_V3 && !SW58_V1 && !SW58_V2 && SW58_V3)
        diplexStr = "400MHz Diplexer";
    else if (SW56_V1 && !SW56_V2 && SW56_V3 && !SW58_V1 && !SW58_V2 && !SW58_V3)
        diplexStr = "800MHz Diplexer";
    else
        diplexStr = "ERR: UNKNOWN";

    ostr<<offs<<" IF Diplexer: [SW56_V1: "<<SW56_V1
        <<" | SW56_V2: "<<SW56_V2
        <<" | SW56_V3: "<<SW56_V3
        <<" | SW58_V1: "<<SW58_V1
        <<" | SW58_V2: "<<SW58_V2
        <<" | SW58_V3: "<<SW58_V3
        <<" | Type: "<<diplexStr<<"]\n";

    //IF Filter
    unsigned short SW13_V1 = switchH & SWITCH_H_SW13_V1? 1 : 0;
    unsigned short SW13_V2 = switchH & SWITCH_H_SW13_V2? 1 : 0;
    unsigned short SW13_V3 = switchH & SWITCH_H_SW13_V3? 1 : 0;
    unsigned short SW14_V1 = switchH & SWITCH_H_SW14_V1? 1 : 0;
    unsigned short SW14_V2 = switchH & SWITCH_H_SW14_V2? 1 : 0;
    unsigned short SW14_V3 = switchH & SWITCH_H_SW14_V3? 1 : 0;
    std::string filterStr;
    if (!SW13_V1 && !SW13_V2 && !SW13_V3 && SW14_V1 && SW14_V2 && SW14_V3)
        filterStr = "1MHz BP";
    else if (!SW13_V1 && !SW13_V2 && SW13_V3 && SW14_V1 && SW14_V2 && !SW14_V3)
        filterStr = "1000MHz HP";
    else if (!SW13_V1 && SW13_V2 && !SW13_V3 && SW14_V1 && !SW14_V2 && SW14_V3)
        filterStr = "50MHz LP";
    else if (!SW13_V1 && SW13_V2 && SW13_V3 && SW14_V1 && !SW14_V2 && !SW14_V3)
        filterStr = "1000MHz LP";
    else if (SW13_V1 && !SW13_V2 && !SW13_V3 && !SW14_V1 && SW14_V2 && SW14_V3)
        filterStr = "Bypass";
    else if (SW13_V1 && !SW13_V2 && SW13_V3 && !SW14_V1 && SW14_V2 && !SW14_V3)
        filterStr = "100MHz LP";
    else if (SW13_V1 && SW13_V2 && !SW13_V3 && !SW14_V1 && !SW14_V2 && SW14_V3)
        filterStr = "200MHz LP";
    else if (SW13_V1 && SW13_V2 && SW13_V3 && !SW14_V1 && !SW14_V2 && !SW14_V3)
        filterStr = "25MHz LP";
    else
        filterStr = "ERR: UNKNOWN";

    ostr<<offs<<" IF Filter: [SW13_V1: "<<SW13_V1
        <<" | SW13_V2: "<<SW13_V2
        <<" | SW13_V3: "<<SW13_V3
        <<" | SW14_V1: "<<SW14_V1
        <<" | SW14_V2: "<<SW14_V2
        <<" | SW14_V3: "<<SW14_V3
        <<" | Type: "<<filterStr<<"]\n";

    ostr<<offs<<" DSAs (Cached - Last Value Used): [DSA from Src Mux A: "<<GetDSA(RD_DSA_5)
        <<" | DSA from Src Mux B: "<<GetDSA(RD_DSA_6)
        <<" | PortA DUT: "<<GetDSA(RD_DSA_1)
        <<" | PortA Vector: "<<GetDSA(RD_DSA_8)<<"]\n"
        <<offs<<" [PortB DUT: "<<GetDSA(RD_DSA_2)
        <<" | PortB Vector: "<<GetDSA(RD_DSA_11)
        <<" | PortC DUT: "<<GetDSA(RD_DSA_3)
        <<" | PortC Vector: "<<GetDSA(RD_DSA_9)<<"]\n"
        <<offs<<" [PortD DUT: "<<GetDSA(RD_DSA_4)
        <<" | PortD Vector: "<<GetDSA(RD_DSA_10)
        <<" | IF: "<<GetDSA(RD_DSA_7)<<"]"
        <<std::endl;
}
//-------------------------------------------------------------------------------------------------------------------------------------------
