/*************************************************************************\
* (c) Copyright 2018-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "prismGdtSupport.h"
#include "config/phx_prism/PRISMGlobals.h"
#include "support_lib/prism/idriver/prismConnectStates.h"
#include "XDB/Phoenix/derived/registers/PHX_PRISM.h"
#include <vector>

using namespace LTXC;
using namespace LTXC::PHX_PRISM;
using namespace LTXC::PHX_PRISM::SEG1::PRISM;  // for DBG_DUT_CONNECT_1 register

namespace {
    bool isDebug() {
        return (getenv("PRISM_GDT_DEBUG"));
    }
}

PrismGdtSupport::PrismGdtSupport()
{
    /* Intentionally left blank */
}

// -----------------------------------------------------------------
// One-time instantiator
// -----------------------------------------------------------------
PrismGdtSupport *PrismGdtSupport::getInstance()
{
    static PrismGdtSupport *supportObject = new PrismGdtSupport();
    return supportObject;
}


// -----------------------------------------------------------------
// For the given pin, return the connection switch setup display by
// getting the connection states of all pins on that channel
// -----------------------------------------------------------------
SwitchSetup PrismGdtSupport::GetConnectionSwitchSetup(const utl_PinSRec &pin, bool isSim) const
{
    SwitchSetup switchSetup;

    if (isSim) {
        PrismConnectState *connectCache = PrismConnectState::getInstance();
        PRISM_CONNECTION connectState = connectCache->GetCurrentConnectCache(pin);

        if (isDebug()) std::cout << "Current connect state = " << connectState << std::endl;

        // handle switch that decides between Loopback or DUT path for P side
        if ((connectState == LB_AP_SE) || (connectState == LB_BP_SE) || (connectState == LB_A_DIFF) || (connectState == LB_B_DIFF))
            switchSetup.dspOrLoopback_P = DUT_LOOPBACK_DSP_LOOPBACK;
        else
            switchSetup.dspOrLoopback_P = DUT_LOOPBACK_DSP_TO_DUT;

        // handle switch that decides between AP and BP DUT resource
        if ((connectState == DSP_AP_SE) || (connectState == DSP_A_DIFF) || (connectState == ALT_AP) || (connectState == ALT_AP_AN) || (connectState == ALT_AP_BN))
            switchSetup.dutResource_P = DUT_RESOURCE_A;
        else if ((connectState == DSP_BP_SE) || (connectState == DSP_B_DIFF) || (connectState == ALT_BP) || (connectState == ALT_BP_AN) || (connectState == ALT_BP_BN))
            switchSetup.dutResource_P = DUT_RESOURCE_B;
        else
            switchSetup.dutResource_P = DUT_RESOURCE_OPEN;

        // handle switch that decides between ALT or DSP to DUT for P side
        if ((connectState == ALT_AP) || (connectState == ALT_BP) || (connectState == ALT_AP_AN) || (connectState == ALT_AP_BN) || (connectState == ALT_BP_BN) || (connectState == ALT_BP_AN))
            switchSetup.dspOrAlt_P = DUT_ALT_DUT_TO_ALT;
        else
            switchSetup.dspOrAlt_P = DUT_ALT_DSP_TO_DUT;

        // handle switch that decides between Loopback or DUT path for N side
        if ((connectState == LB_AN_SE) || (connectState == LB_BN_SE) || (connectState == LB_A_DIFF) || (connectState == LB_B_DIFF))
            switchSetup.dspOrLoopback_N = DUT_LOOPBACK_DSP_LOOPBACK;
        else
            switchSetup.dspOrLoopback_N = DUT_LOOPBACK_DSP_TO_DUT;

        // handle switch that decides between AN and BN DUT resource
        if ((connectState == DSP_AN_SE) || (connectState == DSP_A_DIFF) || (connectState == ALT_AN) || (connectState == ALT_AP_AN) || (connectState == ALT_BP_AN))
            switchSetup.dutResource_N = DUT_RESOURCE_A;
        else if ((connectState == DSP_BN_SE) || (connectState == DSP_B_DIFF) || (connectState == ALT_BN) || (connectState == ALT_BP_BN) || (connectState == ALT_AP_BN))
            switchSetup.dutResource_N = DUT_RESOURCE_B;
        else
            switchSetup.dutResource_N = DUT_RESOURCE_OPEN;

        // handle switch that decides between ALT or DSP to DUT for N side
        if ((connectState == ALT_AN) || (connectState == ALT_BN) || (connectState == ALT_AP_AN) || (connectState == ALT_AP_BN) || (connectState == ALT_BP_BN) || (connectState == ALT_BP_AN))
            switchSetup.dspOrAlt_N = DUT_ALT_DUT_TO_ALT;
        else
            switchSetup.dspOrAlt_N = DUT_ALT_DSP_TO_DUT;

        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());
        reg.setResource(pin.GetTesterBusResourceItem());
        unsigned int vcmReg = reg.read(VCM_CONNECT);

        // handle switch that decides VCM from DSP or ALT
        if (vcmReg & VCM_CONNECT_VCM_ALT)
            switchSetup.dspOrAlt_VCM = VCM_ALT;
        else if ((vcmReg & VCM_CONNECT_VCM_CON) >> 0x1)
            switchSetup.dspOrAlt_VCM = VCM_DUT;
        else
            switchSetup.dspOrAlt_VCM = VCM_OPEN;

        // handle switch that decides between VCM1 and VCM2
        if (vcmReg & VCM_CONNECT_VCM_MUX)
            switchSetup.dutResource_VCM = VCM_DUT_VCM2;
        else
            switchSetup.dutResource_VCM = VCM_DUT_VCM1;
    }
    else { // not in simulation
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        hwc.usDelay().wait(); // wait for the switches to finish updating
        Core::Register &reg(hwc.getRegister());
        reg.setResource(pin.GetTesterBusResourceItem());
        unsigned int connectReg = reg.read(DBG_DUT_CONNECT_1);

        // handle switch that decides between Loopback or DUT path for P side
        if (connectReg & DBG_DUT_CONNECT_1_LOOP_P)
            switchSetup.dspOrLoopback_P = DUT_LOOPBACK_DSP_LOOPBACK;
        else
            switchSetup.dspOrLoopback_P = DUT_LOOPBACK_DSP_TO_DUT;

        // handle switch that decides between AP and BP DUT resource
        if (connectReg & DBG_DUT_CONNECT_1_DUT_AP)
            switchSetup.dutResource_P = DUT_RESOURCE_A;
        else if (connectReg & DBG_DUT_CONNECT_1_DUT_BP)
            switchSetup.dutResource_P = DUT_RESOURCE_B;
        else
            switchSetup.dutResource_P = DUT_RESOURCE_OPEN;

        // handle switch that decides between ALT or DSP to DUT for P side
        if (connectReg & DBG_DUT_CONNECT_1_DUT_ALT_P)
            switchSetup.dspOrAlt_P = DUT_ALT_DUT_TO_ALT;
        else
            switchSetup.dspOrAlt_P = DUT_ALT_DSP_TO_DUT;

        // handle switch that decides between Loopback or DUT path for N side
        if (connectReg & DBG_DUT_CONNECT_1_LOOP_N)
            switchSetup.dspOrLoopback_N = DUT_LOOPBACK_DSP_LOOPBACK;
        else
            switchSetup.dspOrLoopback_N = DUT_LOOPBACK_DSP_TO_DUT;

        // handle switch that decides between AN and BN DUT resource
        if (connectReg & DBG_DUT_CONNECT_1_DUT_AN)
            switchSetup.dutResource_N = DUT_RESOURCE_A;
        else if (connectReg & DBG_DUT_CONNECT_1_DUT_BN)
            switchSetup.dutResource_N = DUT_RESOURCE_B;
        else
            switchSetup.dutResource_N = DUT_RESOURCE_OPEN;

        // handle switch that decides between ALT or DSP to DUT for N side
        if (connectReg & DBG_DUT_CONNECT_1_DUT_ALT_N)
            switchSetup.dspOrAlt_N = DUT_ALT_DUT_TO_ALT;
        else
            switchSetup.dspOrAlt_N = DUT_ALT_DSP_TO_DUT;

        // handle switch that decides VCM from DSP or ALT
        if (connectReg & DBG_DUT_CONNECT_1_DUT_VCM_ALT)
            switchSetup.dspOrAlt_VCM = VCM_ALT;
        else if (connectReg & DBG_DUT_CONNECT_1_MB_VCM)
            switchSetup.dspOrAlt_VCM = VCM_DUT;
        else
            switchSetup.dspOrAlt_VCM = VCM_OPEN;

        // handle switch that decides between VCM1 and VCM2
        if (connectReg & DBG_DUT_CONNECT_1_DUT_VCM_1)
            switchSetup.dutResource_VCM = VCM_DUT_VCM1;
        else
            switchSetup.dutResource_VCM = VCM_DUT_VCM2;
    }

    if (isDebug()) {
        std::cout << "----- Switch Setup (From GdtSupport) -----" << std::endl;
        std::cout << "P side" << std::endl;
        std::cout << "Switch 1, DSP or Loopback:  Switch is set to " << switchSetup.dspOrLoopback_P << ((switchSetup.dspOrLoopback_P == DUT_LOOPBACK_DSP_LOOPBACK) ? " Loopback" : " DSP") << std::endl;
        std::cout << "Switch 2, DSP or ALT:       Switch is set to " << switchSetup.dspOrAlt_P      << ((switchSetup.dspOrAlt_P == DUT_ALT_DUT_TO_ALT) ? " ALT" : " DSP") << std::endl;
        std::cout << "Switch 3, AP, BP or Open:   Switch is set to " << switchSetup.dutResource_P   << ((switchSetup.dutResource_P == DUT_RESOURCE_A) ? " AP" : ((switchSetup.dutResource_P == DUT_RESOURCE_B) ? " BP" : " Open")) << std::endl;
        std::cout << "N side" << std::endl;
        std::cout << "Switch 4, DSP or Loopback:  Switch is set to " << switchSetup.dspOrLoopback_N << ((switchSetup.dspOrLoopback_N == DUT_LOOPBACK_DSP_LOOPBACK) ? " Loopback" : " DSP") << std::endl;
        std::cout << "Switch 5, DSP or ALT:       Switch is set to " << switchSetup.dspOrAlt_N      << ((switchSetup.dspOrAlt_N == DUT_ALT_DUT_TO_ALT) ? " ALT" : " DSP") << std::endl;
        std::cout << "Switch 6, AP, Open, or BP:  Switch is set to " << switchSetup.dutResource_N   << ((switchSetup.dutResource_N == DUT_RESOURCE_A) ? " AN" : ((switchSetup.dutResource_N == DUT_RESOURCE_B) ? " BN" : " Open")) << std::endl;
        std::cout << "------------------------------------------" << std::endl;
    }
    return switchSetup;
}


const StringS PrismGdtSupport::GetChannelConnectionState(const utl_PinSRec &pin, bool isSim) const
{
    StringS connectionString("");
    if (isSim) {
        PrismConnectState *connectCache = PrismConnectState::getInstance();
        PRISM_CONNECTION connectState = connectCache->GetCurrentConnectCache(pin);

        static const std::map<int, StringS> connectionCacheMap = {
            { DSP_AP_SE  , "DSP Single-Ended AP"          } ,
            { DSP_AN_SE  , "DSP Single-Ended AN"          } ,
            { DSP_BP_SE  , "DSP Single-Ended BP"          } ,
            { DSP_BN_SE  , "DSP Single-Ended BN"          } ,
            { DSP_A_DIFF , "DSP Differential A"           } ,
            { DSP_B_DIFF , "DSP Differential B"           } ,
            { LB_AP_SE   , "Loopback Single-Ended P"      } , // Loopback Single-Ended AP
            { LB_AN_SE   , "Loopback Single-Ended N"      } , // Loopback Single-Ended AN
            { LB_BP_SE   , "Loopback Single-Ended P"      } , // Loopback Single-Ended BP
            { LB_BN_SE   , "Loopback Single-Ended N"      } , // Loopback Single-Ended BN
            { LB_A_DIFF  , "Loopback Differential"        } , // Loopback Differential A
            { LB_B_DIFF  , "Loopback Differential"        } , // Loopback Differential B
            { ALT_AP     , "Alternate Single-Ended AP"    } ,
            { ALT_AN     , "Alternate Single-Ended AN"    } ,
            { ALT_BP     , "Alternate Single-Ended BP"    } ,
            { ALT_BN     , "Alternate Single-Ended BN"    } ,
            { ALT_AP_AN  , "Alternate Single-Ended AP,AN" } ,
            { ALT_BP_BN  , "Alternate Single-Ended BP,BN" } ,
            { ALT_AP_BN  , "Alternate Single-Ended AP,BN" } ,
            { ALT_BP_AN  , "Alternate Single-Ended BP,AN" } ,
            { DISCONNECT , "Disconnect" }
        };

        std::map<int, StringS>::const_iterator currentConnection = connectionCacheMap.find(connectState);
        if (currentConnection == connectionCacheMap.end())
            connectionString = "Unknown";
        else
            connectionString = currentConnection->second;
    }
    else { // not in simulation
        static const std::map<unsigned int, StringS> connectionStateMap = {
            //   Bit Mask for DBG_DUT_CONNECT_1 register (which bits are set)                                                      Connection
            //   FW update 1.1.15 (SPR176831) made MB_P and MB_N switches always closed unless in ALT path
            //   Any additional firmware updates to the switch behaviors will require an update to this method
            { (DBG_DUT_CONNECT_1_MB_P | DBG_DUT_CONNECT_1_MB_N | DBG_DUT_CONNECT_1_DUT_AP)                                      , "DSP Single-Ended AP" },
            { (DBG_DUT_CONNECT_1_MB_P | DBG_DUT_CONNECT_1_MB_N | DBG_DUT_CONNECT_1_DUT_AN)                                      , "DSP Single-Ended AN" },
            { (DBG_DUT_CONNECT_1_MB_P | DBG_DUT_CONNECT_1_MB_N | DBG_DUT_CONNECT_1_DUT_BP)                                      , "DSP Single-Ended BP" },
            { (DBG_DUT_CONNECT_1_MB_P | DBG_DUT_CONNECT_1_MB_N | DBG_DUT_CONNECT_1_DUT_BN)                                      , "DSP Single-Ended BN" },
            { (DBG_DUT_CONNECT_1_MB_P | DBG_DUT_CONNECT_1_MB_N | DBG_DUT_CONNECT_1_DUT_AP | DBG_DUT_CONNECT_1_DUT_AN)           , "DSP Differential A" },
            { (DBG_DUT_CONNECT_1_MB_P | DBG_DUT_CONNECT_1_MB_N | DBG_DUT_CONNECT_1_DUT_BP | DBG_DUT_CONNECT_1_DUT_BN)           , "DSP Differential B" },
            { (DBG_DUT_CONNECT_1_MB_P | DBG_DUT_CONNECT_1_MB_N | DBG_DUT_CONNECT_1_LOOP_P)                                      , "Loopback Single-Ended P" },
            { (DBG_DUT_CONNECT_1_MB_P | DBG_DUT_CONNECT_1_MB_N | DBG_DUT_CONNECT_1_LOOP_N)                                      , "Loopback Single-Ended N" },
            { (DBG_DUT_CONNECT_1_MB_P | DBG_DUT_CONNECT_1_MB_N | DBG_DUT_CONNECT_1_LOOP_P | DBG_DUT_CONNECT_1_LOOP_N)           , "Loopback Differential" },
            { (DBG_DUT_CONNECT_1_MB_N | DBG_DUT_CONNECT_1_DUT_ALT_P | DBG_DUT_CONNECT_1_DUT_AP)                                 , "Alternate Single-Ended AP" },
            { (DBG_DUT_CONNECT_1_MB_P | DBG_DUT_CONNECT_1_DUT_ALT_N | DBG_DUT_CONNECT_1_DUT_AN)                                 , "Alternate Single-Ended AN" },
            { (DBG_DUT_CONNECT_1_MB_N | DBG_DUT_CONNECT_1_DUT_ALT_P | DBG_DUT_CONNECT_1_DUT_BP)                                 , "Alternate Single-Ended BP" },
            { (DBG_DUT_CONNECT_1_MB_P | DBG_DUT_CONNECT_1_DUT_ALT_N | DBG_DUT_CONNECT_1_DUT_BN)                                 , "Alternate Single-Ended BN" },
            { (DBG_DUT_CONNECT_1_DUT_ALT_P | DBG_DUT_CONNECT_1_DUT_AP | DBG_DUT_CONNECT_1_DUT_ALT_N | DBG_DUT_CONNECT_1_DUT_AN) , "Alternate Single-Ended AP,AN" },
            { (DBG_DUT_CONNECT_1_DUT_ALT_P | DBG_DUT_CONNECT_1_DUT_BP | DBG_DUT_CONNECT_1_DUT_ALT_N | DBG_DUT_CONNECT_1_DUT_BN) , "Alternate Single-Ended BP,BN" },
            { (DBG_DUT_CONNECT_1_DUT_ALT_P | DBG_DUT_CONNECT_1_DUT_AP | DBG_DUT_CONNECT_1_DUT_ALT_N | DBG_DUT_CONNECT_1_DUT_BN) , "Alternate Single-Ended AP,BN" },
            { (DBG_DUT_CONNECT_1_DUT_ALT_P | DBG_DUT_CONNECT_1_DUT_BP | DBG_DUT_CONNECT_1_DUT_ALT_N | DBG_DUT_CONNECT_1_DUT_AN) , "Alternate Single-Ended BP,AN" },
            { (DBG_DUT_CONNECT_1_MB_P | DBG_DUT_CONNECT_1_MB_N)                                                                 , "Disconnect" }
        };

        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());
        reg.setResource(pin.GetTesterBusResourceItem());
        unsigned int connectReg = reg.read(DBG_DUT_CONNECT_1);
        unsigned int switchMask = (DBG_DUT_CONNECT_1_MB_P | DBG_DUT_CONNECT_1_MB_N |
                                   DBG_DUT_CONNECT_1_LOOP_P | DBG_DUT_CONNECT_1_LOOP_N |
                                   DBG_DUT_CONNECT_1_DUT_ALT_P | DBG_DUT_CONNECT_1_DUT_ALT_N |
                                   DBG_DUT_CONNECT_1_DUT_AP | DBG_DUT_CONNECT_1_DUT_AN | DBG_DUT_CONNECT_1_DUT_BP | DBG_DUT_CONNECT_1_DUT_BN);
        connectReg &= switchMask;

        std::map<unsigned int, StringS>::const_iterator currentConnection = connectionStateMap.find(connectReg);
        if (currentConnection == connectionStateMap.end())
            connectionString = "Unknown";
        else
            connectionString = currentConnection->second;
    }
    return connectionString;
}
