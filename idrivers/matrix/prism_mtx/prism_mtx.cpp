/*************************************************************************\
* (c) Copyright 2018-2019, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

///////////////////////////////////////////////////////
// Matrix driver for PRISM
///////////////////////////////////////////////////////

#include "prism_mtx.h"
#include "include/dev/UnisonDriver.h"
#include "prism_mtx_gdt.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiStatusPoolerSupport.h"
#include "config/phx_prism/PRISMGlobals.h"
#include "core/instrument_generic/generic/Instrument.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/InstrItemRsrcIter.h"
#include "core/testerbus/resource/SiteHelper.h"
#include "support_lib/prism/config/prismConfigSupport.h" // for PrismConfigSupport::getChannelFirstRsrcItem
#include "target_name.h"
#include "XDB/Phoenix/derived/registers/PHX_PRISM.h"

using namespace LTXC;
using namespace PHX_PRISM;
using namespace SEG1::PRISM;

//#define NO_PIN_LOOP_VALIDATE 1
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

namespace {
    UTL_PROPERTY_MANAGER *propMgr(NULL);

    // PRISM is a plugin idriver. It is loaded by our instrument ConfigDriver.
    // This eliminates the "extern C get_<>_driver_instance() method.
    class PrismMtxFactory : public UTL_DRIVER_MANAGER::PluginFactory<PRISM_MTX_DRIVER>
    {
    public:
        PrismMtxFactory() : UTL_DRIVER_MANAGER::PluginFactory<PRISM_MTX_DRIVER>(UTL_DRIVER_NAME_MTXPRISM) {
            propMgr = getPropertyManager();
        }
        ~PrismMtxFactory() { /* Intentionally left blank */ }
    };
    PrismMtxFactory myFac;

    typedef std::pair<int, int> IntPair;

    std::string const statusConnectBusy("CONNECT_BUSY"); // dut/vcm relay connect busy
    int const usTimeoutMaxConnectBusy(100000); // large timeout, never should occur unless FW is broken
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

//-------------------------------------------------------------------------------
// PRISM_MTX_PR_PATH_CONNECT
//-------------------------------------------------------------------------------
// Class to connect Pin A to Pin B

PRISM_MTX_PR_PATH_CONNECT::PRISM_MTX_PR_PATH_CONNECT() :
    UTL_PROPERTY_STRUCT_PINML(MATRIX_PR_PATH_CONNECT, UTL_PROPERTY_WITHOUT_CACHE),
    sharedConnectControl(PrismConnectState::getInstance())
{ /* Intentionally left blank */ }


// ---------------------------------------------------------------------------

bool PRISM_MTX_PR_PATH_CONNECT::FindCorrespondingDigPin(const utl_PinSRec &pinA, const utl_IPinML &digPinsA, const utl_IPinML &digPinsB) const
{
    int awgChannel(pinA.GetBoardChannel());
    for (utl_IPinMLIter dpin = digPinsA.Begin(); !dpin.End(); ++dpin) {
        const utl_PinSRec &dRec = *dpin;
        int digChannel(dRec.GetBoardChannel());
        if (awgChannel == digChannel)
            return true;
    }
    // need a second loop for pinsB since no union operator for utl_IPinML
    for (utl_IPinMLIter dpin = digPinsB.Begin(); !dpin.End(); ++dpin) {
        const utl_PinSRec &dRec = *dpin;
        int digChannel(dRec.GetBoardChannel());
        if (awgChannel == digChannel)
            return true;
    }
    return false;
}

// ---------------------------------------------------------------------------


bool PRISM_MTX_PR_PATH_CONNECT::Validate(const utl_IPinML& pinsA, UTL_GENERIC_STRUCT const &value) const
{
    // get reference to struct
    UTL_MATRIX_PATH_CONNECT_STRUCT const &val(static_cast<UTL_MATRIX_PATH_CONNECT_STRUCT const &>(value));
    utl_IPinML pinsB = UTL_GetInternalPinML(val.Pins);

    // validate overlay
    if (val.State[ActiveSites.Begin().GetValue()][0] != false)
    {
        std::ostringstream s;
        s << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute MATRIX.Connect(PinA, PinB) API. Unsupported parameter \"Overlay=true\" detected. Valid supported Overlay values are: false.";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str(), UTL_VOID, NO_SITES,
                        "PinA", *propMgr->GetCurrentPins(), "PinB", val.Pins, "Overlay", BoolM1D(true, val.Pins.GetNumPins()), __FILE__, __LINE__);
        return false;
    }

    // validate pin dimensions match
    if ((pinsA.GetNumPins() != pinsB.GetNumPins()) || (pinsA.GetNumSites() != pinsB.GetNumSites()))
    {
        std::ostringstream s;
        s << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute MATRIX.Connect(PinA, PinB) API. Number of pins passed as parameters \"PinA\" and \"PinB\" must match. \nNumber of pins passed for \"PinA\": " << pinsA.GetNumPins() << ". \nNumber of pins passed for \"PinB\": " << pinsB.GetNumPins() << ".";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str(), UTL_VOID, NO_SITES,
                        "PinA", *propMgr->GetCurrentPins(), "PinB", val.Pins,  __FILE__, __LINE__);
        return false;
    }

    // validate pin pairs:
    // AWG_#_AP    &  AWG_#_ALTP        |      DIG_#_AP    &  DIG_#_ALTP
    // AWG_#_BP    &  AWG_#_ALTP        |      DIG_#_BP    &  DIG_#_ALTP
    // AWG_#_AN    &  AWG_#_ALTN        |      DIG_#_AN    &  DIG_#_ALTN
    // AWG_#_BN    &  AWG_#_ALTN        |      DIG_#_BN    &  DIG_#_ALTN
    // AWG_#_VCM1  &  AWG_#_VCM_ALT     |      DIG_#_VCM1  &  DIG_#_VCM_ALT
    // AWG_#_VCM2  &  AWG_#_VCM_ALT     |      DIG_#_VCM2  &  DIG_#_VCM_ALT

    struct PIN_PAIRS
    {
        int hwType_A;
        int hwType_B;
    }
    pinPairs[] = { { PRISM_MTX_DRIVER::HwTypeAwg,    PRISM_MTX_DRIVER::HwTypeAwgAlt },
                   { PRISM_MTX_DRIVER::HwTypeDig,    PRISM_MTX_DRIVER::HwTypeDigAlt },
                   { PRISM_MTX_DRIVER::HwTypeAwgVcm, PRISM_MTX_DRIVER::HwTypeAwgVcmAlt },
                   { PRISM_MTX_DRIVER::HwTypeDigVcm, PRISM_MTX_DRIVER::HwTypeDigVcmAlt }
                 };

    int pinPairsSize = sizeof(pinPairs) / sizeof(PIN_PAIRS);
    std::map<IntPair, char> pinPorts;
    for (utl_IPinMLIter piterA = pinsA.Begin(); !piterA.End(); ++piterA)
    {
        const utl_PinSRec &pinA = *piterA;
        SITE siteNum = pinA.GetSite();
        int pinIndex = pinA.GetPinIndex();
        utl_PinSRec pinB (pinsB.GetPinRec(siteNum, pinIndex));
        int instanceA = pinA.GetInstance();
        int instanceB = pinB.GetInstance();
        int const uniqueChannelID_A(PrismConfigSupport::getChannelFirstRsrcItem(pinA.GetTesterBusResourceItem()).getRsrcNum());
        int const uniqueChannelID_B(PrismConfigSupport::getChannelFirstRsrcItem(pinB.GetTesterBusResourceItem()).getRsrcNum());

        if (pinA.GetBoardSlot() != pinB.GetBoardSlot() || uniqueChannelID_A != uniqueChannelID_B)
        {
            std::ostringstream s;
            s << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute MATRIX.Connect(PinA, PinB) API. One or more resources supplied for PinA and PinB are not compatible.\n"
                                          << "Compatible AWG channel resource pairs for PinA and PinB pins are: AWG_#_AP/BP with AWG_#_ALTP, AWG_#_AN/BN with AWG_#_ALTN, AWG_#_VCM1/2 with AWG_#_VCM_ALT\n"
                                          << "Compatible DIG channel resource pairs for PinA and PinB pins are: DIG_#_AP/BP with DIG_#_ALTP, DIG_#_AN/BN with DIG_#_ALTN, DIG_#_VCM1/2 with DIG_#_VCM_ALT";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str(), UTL_VOID, NO_SITES,
                            "PinA", *propMgr->GetCurrentPins(), "PinB", val.Pins,  __FILE__, __LINE__);
            return false;
        }

        for (int i = 0; i < pinPairsSize; ++i)
        {
            if (((pinA.GetHardwareType() == pinPairs[i].hwType_A) && (pinB.GetHardwareType() != pinPairs[i].hwType_B)) ||
                ((pinA.GetHardwareType() == pinPairs[i].hwType_B) && (pinB.GetHardwareType() != pinPairs[i].hwType_A)) ||
                ((pinB.GetHardwareType() == pinPairs[i].hwType_A) && (pinA.GetHardwareType() != pinPairs[i].hwType_B)) ||
                ((pinB.GetHardwareType() == pinPairs[i].hwType_B) && (pinA.GetHardwareType() != pinPairs[i].hwType_A)))
            {
                std::ostringstream s;
                s << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute MATRIX.Connect(PinA, PinB) API. One or more resources supplied for PinA and PinB are not compatible.\n"
                                              << "Compatible AWG channel resource pairs for PinA and PinB pins are: AWG_#_AP/BP with AWG_#_ALTP, AWG_#_AN/BN with AWG_#_ALTN, AWG_#_VCM1/2 with AWG_#_VCM_ALT\n"
                                              << "Compatible DIG channel resource pairs for PinA and PinB pins are: DIG_#_AP/BP with DIG_#_ALTP, DIG_#_AN/BN with DIG_#_ALTN, DIG_#_VCM1/2 with DIG_#_VCM_ALT";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str(), UTL_VOID, NO_SITES,
                                "PinA", *propMgr->GetCurrentPins(), "PinB", val.Pins,  __FILE__, __LINE__);
                return false;
            }
        }

        // validate P resource does not pair with ALTN, and vice versa
        if (((pinA.GetHardwareType() == PRISM_MTX_DRIVER::HwTypeAwg) || (pinB.GetHardwareType() == PRISM_MTX_DRIVER::HwTypeAwg) ||
             (pinA.GetHardwareType() == PRISM_MTX_DRIVER::HwTypeDig) || (pinB.GetHardwareType() == PRISM_MTX_DRIVER::HwTypeDig)))
        {
            //if ((instanceA % 2) != (instanceB % 2))
            if ((PrismSupport::isPpin(instanceA) && PrismSupport::isNpin(instanceB)) || (PrismSupport::isNpin(instanceA) && PrismSupport::isPpin(instanceB)))
            {
                std::ostringstream s;
                s << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute MATRIX.Connect(PinA, PinB) API. One or more resources supplied for PinA and PinB are not compatible.\n"
                                              << "Compatible AWG channel resource pairs for PinA and PinB pins are: AWG_#_AP/BP with AWG_#_ALTP, AWG_#_AN/BN with AWG_#_ALTN, AWG_#_VCM1/2 with AWG_#_VCM_ALT\n"
                                              << "Compatible DIG channel resource pairs for PinA and PinB pins are: DIG_#_AP/BP with DIG_#_ALTP, DIG_#_AN/BN with DIG_#_ALTN, DIG_#_VCM1/2 with DIG_#_VCM_ALT";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str(), UTL_VOID, NO_SITES,
                                "PinA", *propMgr->GetCurrentPins(), "PinB", val.Pins,  __FILE__, __LINE__);
                return false;
            }
        }

        // validate AP and BP cannot go together, AN and BN cannot go together
        // Already validated: uniqueChannelID_A = uniqueChannelID_B
        // Already validated: (instanceA % 2) = (instanceB % 2)
        if (pinPorts.count(IntPair(uniqueChannelID_A, siteNum))) {
            if ((PrismSupport::isPpin(instanceA) && pinPorts[IntPair(uniqueChannelID_A, siteNum)] == 'P') || (PrismSupport::isNpin(instanceA) && pinPorts[IntPair(uniqueChannelID_A, siteNum)] == 'N')) {
                std::ostringstream s;
                s << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute MATRIX.Connect(PinA, PinB) API. Invalid attempt to connect multiple resources from one channel resource group.\n"
                  << "Only a single resource from channel resource group can be connected at a time.\n"
                  << "AWG channel resource groups: AWG_#_AP or AWG_#_BP, AWG_#_AN or AWG_#_BN, AWG_#_VCM1 or AWG_#_VCM2\n"
                  << "DIG channel resource groups: DIG_#_AP or DIG_#_BP, DIG_#_AN or DIG_#_BN, DIG_#_VCM1 or DIG_#_VCM2";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str(), UTL_VOID, NO_SITES,
                                "PinA", *propMgr->GetCurrentPins(), "PinB", val.Pins, __FILE__, __LINE__);
                return false;
            }
        }
        else {
            pinPorts.insert(std::pair<IntPair, char> (IntPair(uniqueChannelID_A, siteNum), (PrismSupport::isPpin(instanceA) ? 'P' : 'N')));
        }

        // Verify that connecting ALT path does not leave DIG connected in loopback mode
        if (pinA.GetHardwareType() == PRISM_MTX_DRIVER::HwTypeAwg) {
            PRISM_CONNECTION digCon = sharedConnectControl->GetCorrespondingDigConnectCache(pinA);
            if (digCon == LB_AP_SE || digCon == LB_AN_SE || digCon == LB_BP_SE || digCon == LB_BN_SE || digCon == LB_A_DIFF || digCon == LB_B_DIFF) {
                utl_IPinML iDigPinsA(pinsA);
                utl_IPinML iDigPinsB(pinsB);
                iDigPinsA.SetFilter(utl_HWAttr(PRISM_MTX_DRIVER::HwTypeDig));
                iDigPinsB.SetFilter(utl_HWAttr(PRISM_MTX_DRIVER::HwTypeDig));
                if (!FindCorrespondingDigPin(pinA, iDigPinsA, iDigPinsB)) {
                    std::ostringstream s;
                    s << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute MATRIX.Connect(PinA, PinB) API, which will result in disconnection of DSP_LOOPBACK for AWG while the corresponding DIG channel is connected in the DSP_LOOPBACK path.\n"
                                                  << "Disconnect corresponding DIG channel from Loopback path before connecting AWG in the ALT path.\n"
                                                  << "Required order of connection/disconnection for DSP_LOOPBACK path:\n"
                                                  << "1. Connect AWG before connecting DIG\n"
                                                  << "2. Disconnect DIG before disconnecting AWG";
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str(), UTL_VOID, NO_SITES,
                                    "PinA", *propMgr->GetCurrentPins(), "PinB", val.Pins, __FILE__, __LINE__);
                    return false;
                }
            }
        }
        else if (pinB.GetHardwareType() == PRISM_MTX_DRIVER::HwTypeAwg) {
            PRISM_CONNECTION digCon = sharedConnectControl->GetCorrespondingDigConnectCache(pinB);
            if (digCon == LB_AP_SE || digCon == LB_AN_SE || digCon == LB_BP_SE || digCon == LB_BN_SE || digCon == LB_A_DIFF || digCon == LB_B_DIFF) {
                utl_IPinML iDigPinsA(pinsA);
                utl_IPinML iDigPinsB(pinsB);
                iDigPinsA.SetFilter(utl_HWAttr(PRISM_MTX_DRIVER::HwTypeDig));
                iDigPinsB.SetFilter(utl_HWAttr(PRISM_MTX_DRIVER::HwTypeDig));
                if (!FindCorrespondingDigPin(pinB, iDigPinsA, iDigPinsB)) {
                    std::ostringstream s;
                    s << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute MATRIX.Connect(PinA, PinB) API, which will result in disconnection of DSP_LOOPBACK for AWG while the corresponding DIG channel is connected in the DSP_LOOPBACK path.\n"
                                                  << "Disconnect corresponding DIG channel from Loopback path before connecting AWG in the ALT path.\n"
                                                  << "Required order of connection/disconnection for DSP_LOOPBACK path:\n"
                                                  << "1. Connect AWG before connecting DIG\n"
                                                  << "2. Disconnect DIG before disconnecting AWG";
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str(), UTL_VOID, NO_SITES,
                                    "PinA", *propMgr->GetCurrentPins(), "PinB", val.Pins, __FILE__, __LINE__);
                    return false;
                }
            }
        }
    }
    return true;
}

// ---------------------------------------------------------------------------

void PRISM_MTX_PR_PATH_CONNECT::Write(const utl_IPinML& pinsA, UTL_GENERIC_STRUCT const &value)
{
    // get reference to struct
    UTL_MATRIX_PATH_CONNECT_STRUCT const &val(static_cast<UTL_MATRIX_PATH_CONNECT_STRUCT const &>(value));
    utl_IPinML pinsB = UTL_GetInternalPinML(val.Pins);
    static Core::Resource vcm1Resources ("PRISM_VCM1");
    static Core::Resource vcm2Resources ("PRISM_VCM2");

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg (hwc.getRegister());
    Phoenix::CpiStatusPooler status(hwc, statusConnectBusy);

    for (utl_IPinMLIter piterA = pinsA.Begin(); !piterA.End(); ++piterA) {
        const utl_PinSRec &pinA = *piterA;
        SITE siteNum = pinA.GetSite();
        int pinIndex = pinA.GetPinIndex();
        utl_PinSRec pinB (pinsB.GetPinRec(siteNum, pinIndex));

        if (pinA.GetHardwareType() == PRISM_MTX_DRIVER::HwTypeAwg)
            sharedConnectControl->WriteConnectAwgDspToAlt(pinA);
        else if (pinA.GetHardwareType() == PRISM_MTX_DRIVER::HwTypeDig)
            sharedConnectControl->WriteConnectDigDspToAlt(pinA);
        else if (pinB.GetHardwareType() == PRISM_MTX_DRIVER::HwTypeAwg)
            sharedConnectControl->WriteConnectAwgDspToAlt(pinB);
        else if (pinB.GetHardwareType() == PRISM_MTX_DRIVER::HwTypeDig)
            sharedConnectControl->WriteConnectDigDspToAlt(pinB);
        else {
            if (vcm1Resources.hasIntersect(pinA.GetTesterBusResourceItem())) {
                reg.setResource(pinA.GetTesterBusResourceItem());
                PrismSupport::CheckDacs(reg, pinA, PRISM_MTX_DRIVER::HwTypeAwgVcm, "MATRIX.Connect(VCM1 to VCM_ALT)");
                reg.write(VCM_CONNECT, ((VCM_CONNECT_VCM_MUX_WE | ((0x0 << VCM_CONNECT_VCM_MUX_OFFSET) & VCM_CONNECT_VCM_MUX)) |  // 0x0: Connect VCM1
                                        (VCM_CONNECT_VCM_ALT_WE | ((0x1 << VCM_CONNECT_VCM_ALT_OFFSET) & VCM_CONNECT_VCM_ALT)))); // 0x1: Connect DUT_VCM to ALT
            }
            else if (vcm1Resources.hasIntersect(pinB.GetTesterBusResourceItem())) {
                reg.setResource(pinB.GetTesterBusResourceItem());
                PrismSupport::CheckDacs(reg, pinB, PRISM_MTX_DRIVER::HwTypeAwgVcm, "MATRIX.Connect(VCM1 to VCM_ALT)");
                reg.write(VCM_CONNECT, ((VCM_CONNECT_VCM_MUX_WE | ((0x0 << VCM_CONNECT_VCM_MUX_OFFSET) & VCM_CONNECT_VCM_MUX)) |  // 0x0: Connect VCM1
                                        (VCM_CONNECT_VCM_ALT_WE | ((0x1 << VCM_CONNECT_VCM_ALT_OFFSET) & VCM_CONNECT_VCM_ALT)))); // 0x1: Connect DUT_VCM to ALT
            }
            else if (vcm2Resources.hasIntersect(pinA.GetTesterBusResourceItem())) {
                reg.setResource(pinA.GetTesterBusResourceItem());
                PrismSupport::CheckDacs(reg, pinA, PRISM_MTX_DRIVER::HwTypeAwgVcm, "MATRIX.Connect(VCM2 to VCM_ALT)");
                reg.write(VCM_CONNECT, ((VCM_CONNECT_VCM_MUX_WE | ((0x1 << VCM_CONNECT_VCM_MUX_OFFSET) & VCM_CONNECT_VCM_MUX)) |  // 0x1: Connect VCM2
                                        (VCM_CONNECT_VCM_ALT_WE | ((0x1 << VCM_CONNECT_VCM_ALT_OFFSET) & VCM_CONNECT_VCM_ALT)))); // 0x1: Connect DUT_VCM to ALT
            }
            else if (vcm2Resources.hasIntersect(pinB.GetTesterBusResourceItem())) {
                reg.setResource(pinB.GetTesterBusResourceItem());
                PrismSupport::CheckDacs(reg, pinB, PRISM_MTX_DRIVER::HwTypeAwgVcm, "MATRIX.Connect(VCM2 to VCM_ALT)");
                reg.write(VCM_CONNECT, ((VCM_CONNECT_VCM_MUX_WE | ((0x1 << VCM_CONNECT_VCM_MUX_OFFSET) & VCM_CONNECT_VCM_MUX)) |  // 0x1: Connect VCM2
                                        (VCM_CONNECT_VCM_ALT_WE | ((0x1 << VCM_CONNECT_VCM_ALT_OFFSET) & VCM_CONNECT_VCM_ALT)))); // 0x1: Connect DUT_VCM to ALT
            }
            status.append(reg, usTimeoutMaxConnectBusy); // append status poller
        }
    }
}

// ---------------------------------------------------------------------------

void PRISM_MTX_PR_PATH_CONNECT::Read(const utl_IPinML& pinsA, UTL_GENERIC_STRUCT &value)
{
    if (UTL_DataSeqManager::getInstance().IsSeqRecording()) {
        std::ostringstream s;
        s << UTL_PHX_BOARD_NAME_PRISM << ": MATRIX.GetConnectState() not supported in bus sequences.\n";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
    }
    else {
        UTL_MATRIX_PATH_CONNECT_STRUCT const &val(static_cast<UTL_MATRIX_PATH_CONNECT_STRUCT const &>(value));
        utl_IPinML pinsB = UTL_GetInternalPinML(val.Pins);

        // valid pin pairs: (All other pairs return CONNECT_OFF)
        // AWG_#_AP    &  AWG_#_ALTP        |      DIG_#_AP    &  DIG_#_ALTP
        // AWG_#_BP    &  AWG_#_ALTP        |      DIG_#_BP    &  DIG_#_ALTP
        // AWG_#_AN    &  AWG_#_ALTN        |      DIG_#_AN    &  DIG_#_ALTN
        // AWG_#_BN    &  AWG_#_ALTN        |      DIG_#_BN    &  DIG_#_ALTN
        // AWG_#_VCM1  &  AWG_#_VCM_ALT     |      DIG_#_VCM1  &  DIG_#_VCM_ALT
        // AWG_#_VCM2  &  AWG_#_VCM_ALT     |      DIG_#_VCM2  &  DIG_#_VCM_ALT

        struct PIN_PAIRS
        {
            int hwType_A;
            int hwType_B;
        }
        pinPairs[] = { { PRISM_MTX_DRIVER::HwTypeAwg,    PRISM_MTX_DRIVER::HwTypeAwgAlt },
                       { PRISM_MTX_DRIVER::HwTypeDig,    PRISM_MTX_DRIVER::HwTypeDigAlt },
                       { PRISM_MTX_DRIVER::HwTypeAwgVcm, PRISM_MTX_DRIVER::HwTypeAwgVcmAlt },
                       { PRISM_MTX_DRIVER::HwTypeDigVcm, PRISM_MTX_DRIVER::HwTypeDigVcmAlt }
                     };

        std::map<IntPair, char> pinPorts;
        int pinPairsSize = sizeof(pinPairs) / sizeof(PIN_PAIRS);

        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg (hwc.getRegister());

        for (utl_IPinMLIter piterA = pinsA.Begin(); !piterA.End(); ++piterA) {
            const utl_PinSRec &pinA = *piterA;
            SITE siteNum = pinA.GetSite();
            int pinIndex = pinA.GetPinIndex();
            utl_PinSRec pinB (pinsB.GetPinRec(siteNum, pinIndex));
            int instanceA = pinA.GetInstance();
            int instanceB = pinB.GetInstance();
            int const uniqueChannelID_A(PrismConfigSupport::getChannelFirstRsrcItem(pinA.GetTesterBusResourceItem()).getRsrcNum());
            int const uniqueChannelID_B(PrismConfigSupport::getChannelFirstRsrcItem(pinB.GetTesterBusResourceItem()).getRsrcNum());
            bool isDone (false);
            utl_IRWEnumM1DIter connectStateItr(val.State, piterA);

            if (pinA.GetBoardSlot() != pinB.GetBoardSlot() || uniqueChannelID_A != uniqueChannelID_B) {
                *connectStateItr = CONNECT_OFF;
                isDone = true;
            }

            for (int i = 0; i < pinPairsSize; ++i) {
                if (((pinA.GetHardwareType() == pinPairs[i].hwType_A) && (pinB.GetHardwareType() != pinPairs[i].hwType_B)) ||
                    ((pinA.GetHardwareType() == pinPairs[i].hwType_B) && (pinB.GetHardwareType() != pinPairs[i].hwType_A)) ||
                    ((pinB.GetHardwareType() == pinPairs[i].hwType_A) && (pinA.GetHardwareType() != pinPairs[i].hwType_B)) ||
                    ((pinB.GetHardwareType() == pinPairs[i].hwType_B) && (pinA.GetHardwareType() != pinPairs[i].hwType_A)))
                {
                    *connectStateItr = CONNECT_OFF;
                    isDone = true;
                    break;
                }
            }

            // validate P resource does not pair with ALTN, and vice versa
            if (((pinA.GetHardwareType() == PRISM_MTX_DRIVER::HwTypeAwg) || (pinB.GetHardwareType() == PRISM_MTX_DRIVER::HwTypeAwg) ||
                 (pinA.GetHardwareType() == PRISM_MTX_DRIVER::HwTypeDig) || (pinB.GetHardwareType() == PRISM_MTX_DRIVER::HwTypeDig)))
            {
                //if ((instanceA % 2) != (instanceB % 2))
                if ((PrismSupport::isPpin(instanceA) && PrismSupport::isNpin(instanceB)) || (PrismSupport::isNpin(instanceA) && PrismSupport::isPpin(instanceB)))
                {
                    *connectStateItr = CONNECT_OFF;
                    isDone = true;
                }
            }

            // validate AP and BP cannot go together, AN and BN cannot go together
            if (pinPorts.count(IntPair(uniqueChannelID_A, siteNum))) {
                if ((PrismSupport::isPpin(instanceA) && pinPorts[IntPair(uniqueChannelID_A, siteNum)] == 'P') || (PrismSupport::isNpin(instanceA) && pinPorts[IntPair(uniqueChannelID_A, siteNum)] == 'N'))
                {
                    *connectStateItr = CONNECT_OFF;
                    isDone = true;
                }
            }
            else {
                pinPorts.insert(std::pair<IntPair, char> (IntPair(uniqueChannelID_A, siteNum), (PrismSupport::isPpin(instanceA) ? 'P' : 'N')));
            }

            // At this point, we know the pin pair is valid
            if (!isDone) {
                bool connectionStatus (false);
                static Core::Resource vcmRsrc1 ("PRISM_VCM1");
                static Core::Resource vcmRsrc2 ("PRISM_VCM2");

                if ((pinA.GetHardwareType() == PRISM_MTX_DRIVER::HwTypeAwg) || (pinA.GetHardwareType() == PRISM_MTX_DRIVER::HwTypeDig))
                    sharedConnectControl->ReadConnectDspPinDspToAlt(pinA, connectionStatus);
                else if ((pinB.GetHardwareType() == PRISM_MTX_DRIVER::HwTypeAwg) || (pinB.GetHardwareType() == PRISM_MTX_DRIVER::HwTypeDig))
                    sharedConnectControl->ReadConnectDspPinDspToAlt(pinB, connectionStatus);
                else if (vcmRsrc1.hasIntersect(pinA.GetTesterBusResourceItem())) {
                    reg.setResource(pinA.GetTesterBusResourceItem());
                    const unsigned int vcmReg = (reg.read(VCM_CONNECT) & VCM_CONNECT_VCM_ALT) >> VCM_CONNECT_VCM_ALT_OFFSET;
                    const unsigned int vcmMux = (reg.read(VCM_CONNECT) & VCM_CONNECT_VCM_MUX) >> VCM_CONNECT_VCM_MUX_OFFSET;
                    connectionStatus = ((vcmReg == 0x1) && (vcmMux == 0x0));
                }
                else if (vcmRsrc1.hasIntersect(pinB.GetTesterBusResourceItem())) {
                    reg.setResource(pinB.GetTesterBusResourceItem());
                    const unsigned int vcmReg = (reg.read(VCM_CONNECT) & VCM_CONNECT_VCM_ALT) >> VCM_CONNECT_VCM_ALT_OFFSET;
                    const unsigned int vcmMux = (reg.read(VCM_CONNECT) & VCM_CONNECT_VCM_MUX) >> VCM_CONNECT_VCM_MUX_OFFSET;
                    connectionStatus = ((vcmReg == 0x1) && (vcmMux == 0x0));
                }
                else if (vcmRsrc2.hasIntersect(pinA.GetTesterBusResourceItem())) {
                    reg.setResource(pinA.GetTesterBusResourceItem());
                    const unsigned int vcmReg = (reg.read(VCM_CONNECT) & VCM_CONNECT_VCM_ALT) >> VCM_CONNECT_VCM_ALT_OFFSET;
                    const unsigned int vcmMux = (reg.read(VCM_CONNECT) & VCM_CONNECT_VCM_MUX) >> VCM_CONNECT_VCM_MUX_OFFSET;
                    connectionStatus = ((vcmReg == 0x1) && (vcmMux == 0x1));
                }
                else if (vcmRsrc2.hasIntersect(pinB.GetTesterBusResourceItem())) {
                    reg.setResource(pinB.GetTesterBusResourceItem());
                    const unsigned int vcmReg = (reg.read(VCM_CONNECT) & VCM_CONNECT_VCM_ALT) >> VCM_CONNECT_VCM_ALT_OFFSET;
                    const unsigned int vcmMux = (reg.read(VCM_CONNECT) & VCM_CONNECT_VCM_MUX) >> VCM_CONNECT_VCM_MUX_OFFSET;
                    connectionStatus = ((vcmReg == 0x1) && (vcmMux == 0x1));
                }

                *connectStateItr = (connectionStatus ? CONNECT_ON : CONNECT_OFF);
            }
        }
    }
}

// ---------------------------------------------------------------------------

//-------------------------------------------------------------------------------
// PRISM_MTX_PR_LEAF_OPEN_CLOSE
//-------------------------------------------------------------------------------
// Class to connect single pin (VCM)

PRISM_MTX_PR_LEAF_OPEN_CLOSE::PRISM_MTX_PR_LEAF_OPEN_CLOSE() :
    UTL_PROPERTY_STRUCT_PINML(MATRIX_PR_LEAF_OPEN_CLOSE, UTL_PROPERTY_WITHOUT_CACHE),
    sharedConnectControl(PrismConnectState::getInstance())
{ /* Intentionally left blank */ }

// ---------------------------------------------------------------------------

bool PRISM_MTX_PR_LEAF_OPEN_CLOSE::Validate(const utl_IPinML& pins, UTL_GENERIC_STRUCT const &value) const
{
    // get reference to struct
    UTL_MATRIX_PATH_CONNECT_STRUCT const &val(static_cast<UTL_MATRIX_PATH_CONNECT_STRUCT const &>(value));

    switch (val.State[ActiveSites.Begin().GetValue()][0])
    {
        case CONNECT_OFF: {
            // validate pins are ALT type
#ifdef NO_PIN_LOOP_VALIDATE
            Core::Resource rsrc (pins.GetFilteredTesterBusResource());
            Core::Resource awgResources ("AWGPRISM");
            Core::Resource digResources ("DIGPRISM");
            Core::Resource awgVcmResources ("AWGPRISM_VCM");
            Core::Resource digVcmResources ("DIGPRISM_VCM");
            Core::Resource nonAltResources (awgResources);
            nonAltResources |= digResources;
            nonAltResources |= awgVcmResources;
            nonAltResources |= digVcmResources;

            for (Core::SegmentRsrcIter segIter(rsrc); !segIter.atEnd(); ++segIter) {
                nonAltResources &= *segIter;
                if (nonAltResources.any()) {
                    std::ostringstream s;
                    s << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute MATRIX.Disconnect(Pins) API. One or more resources associated with supplied pins is invalid.\n"
                                                  << "Valid supported resources for Pins are: AWG_#_ALTP, AWG_#_ALTN, AWG_#_VCM_ALT, DIG_#_ALTP, DIG_#_ALTN, DIG_#_VCM_ALT.\n";
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str(), UTL_VOID, NO_SITES,
                                    "Pins", *propMgr->GetCurrentPins(), __FILE__, __LINE__);
                    return false;
                }
            }
#else
// -------------------------------------------------------------------------------------
            for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
            {
                if ((piter->GetHardwareType() != PRISM_MTX_DRIVER::HwTypeAwgAlt) && (piter->GetHardwareType() != PRISM_MTX_DRIVER::HwTypeAwgVcmAlt) &&
                    (piter->GetHardwareType() != PRISM_MTX_DRIVER::HwTypeDigAlt) && (piter->GetHardwareType() != PRISM_MTX_DRIVER::HwTypeDigVcmAlt))
                {
                    std::ostringstream s;
                    s << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute MATRIX.Disconnect(Pins) API. One or more resources associated with supplied pins is invalid.\n"
                                                  << "Valid supported resources for Pins are: AWG_#_ALTP, AWG_#_ALTN, AWG_#_VCM_ALT, DIG_#_ALTP, DIG_#_ALTN, DIG_#_VCM_ALT.\n";
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str(), UTL_VOID, NO_SITES,
                                    "Pins", *propMgr->GetCurrentPins(), __FILE__, __LINE__);
                    return false;
                }
            }
// -------------------------------------------------------------------------------------
#endif
            break;
        }
        case CONNECT_ON: {

#ifdef NO_PIN_LOOP_VALIDATE
            Core::Resource rsrc (pins.GetFilteredTesterBusResource());
            Core::Resource awgResources ("AWGPRISM");
            Core::Resource digResources ("DIGPRISM");
            Core::Resource awgAltResources ("AWGPRISM_ALT");
            Core::Resource digAltResources ("DIGPRISM_ALT");
            Core::Resource awgVcmAltResources ("AWGPRISM_VCM_ALT");
            Core::Resource digVcmAltResources ("DIGPRISM_VCM_ALT");
            Core::Resource nonVcmResources (awgResources);
            nonVcmResources |= digResources;
            nonVcmResources |= awgAltResources;
            nonVcmResources |= digAltResources;
            nonVcmResources |= awgVcmAltResources;
            nonVcmResources |= digVcmAltResources;

            for (Core::SegmentRsrcIter segIter(rsrc); !segIter.atEnd(); ++segIter) {
                nonVcmResources &= *segIter;
                if (nonVcmResources.any()) {
                    std::ostringstream s;
                    s << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute MATRIX.Connect(Pins) API. One or more resources associated with supplied pins is invalid.\n"
                                                  << "Valid supported resources for Pins are: AWG_#_VCM1, AWG_#_VCM2, DIG_#_VCM1, DIG_#_VCM2.\n";
                    // nonVcmResources.GetName()
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str(), UTL_VOID, NO_SITES,
                                    "Pins", *propMgr->GetCurrentPins(), __FILE__, __LINE__);
                    return false;
                }
            }
            // Could potentially use channel iterator here instead of pin iterator
            std::map<int, int> vcmPins;
            for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
            {
                int instance = (*piter).GetInstance();
                int chanNum = piter->GetBoardChannel();

                if (vcmPins.count(chanNum)) {
                    if ((((instance % 4) == 0) && vcmPins[chanNum] != 1) || (((instance % 4) == 1) && vcmPins[chanNum] != 2)) {
                        std::ostringstream s;
                        s << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute MATRIX.Connect(Pins) API. Invalid attempt to connect multiple resources from one channel resource group.\n"
                          << "Only a single resource from channel resource group can be connected at a time.\n"
                          << "AWG channel resource groups: AWG_#_AP or AWG_#_BP, AWG_#_AN or AWG_#_BN, AWG_#_VCM1 or AWG_#_VCM2\n"
                          << "DIG channel resource groups: DIG_#_AP or DIG_#_BP, DIG_#_AN or DIG_#_BN, DIG_#_VCM1 or DIG_#_VCM2";
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str(), UTL_VOID, NO_SITES,
                                        "Pins", *propMgr->GetCurrentPins(), __FILE__, __LINE__);
                        return false;
                    }
                }
                else {
                    vcmPins.insert(IntPair(chanNum, (((instance % 4) == 0) ? 1 : 2)));
                }
            }
#else
// -------------------------------------------------------------------------------------
            // validate pins are VCM type
            std::map<int, int> vcmPins;
            for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
            {
                int instance = (*piter).GetInstance();
                int chanNum = piter->GetBoardChannel();

                if ((piter->GetHardwareType() != PRISM_MTX_DRIVER::HwTypeAwgVcm) && (piter->GetHardwareType() != PRISM_MTX_DRIVER::HwTypeDigVcm))
                {
                    std::ostringstream s;
                    s << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute MATRIX.Connect(Pins) API. One or more resources associated with supplied pins is invalid.\n"
                                                  << "Valid supported resources for Pins are: AWG_#_VCM1, AWG_#_VCM2, DIG_#_VCM1, DIG_#_VCM2.\n";
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str(), UTL_VOID, NO_SITES,
                                    "Pins", *propMgr->GetCurrentPins(), __FILE__, __LINE__);
                    return false;
                }
                else {
                    if (vcmPins.count(chanNum)) {
                        if ((((instance % 4) == 0) && vcmPins[chanNum] != 1) || (((instance % 4) == 1) && vcmPins[chanNum] != 2)) {
                            std::ostringstream s;
                            s << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute MATRIX.Connect(Pins) API. Invalid attempt to connect multiple resources from one channel resource group.\n"
                              << "Only a single resource from channel resource group can be connected at a time.\n"
                              << "AWG channel resource groups: AWG_#_AP or AWG_#_BP, AWG_#_AN or AWG_#_BN, AWG_#_VCM1 or AWG_#_VCM2\n"
                              << "DIG channel resource groups: DIG_#_AP or DIG_#_BP, DIG_#_AN or DIG_#_BN, DIG_#_VCM1 or DIG_#_VCM2";
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str(), UTL_VOID, NO_SITES,
                                            "Pins", *propMgr->GetCurrentPins(), __FILE__, __LINE__);
                            return false;
                        }
                    }
                    else {
                        vcmPins.insert(IntPair(chanNum, (((instance % 4) == 0) ? 1 : 2)));
                    }
                }
            }
// -------------------------------------------------------------------------------------
#endif
            return true;
            break;
        }
    }

    return true;
}

// ---------------------------------------------------------------------------

void PRISM_MTX_PR_LEAF_OPEN_CLOSE::Write(const utl_IPinML& pins, UTL_GENERIC_STRUCT const &value)
{
    // get reference to struct
    UTL_MATRIX_PATH_CONNECT_STRUCT const &val(static_cast<UTL_MATRIX_PATH_CONNECT_STRUCT const &>(value));
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg (hwc.getRegister());
    Phoenix::CpiStatusPooler status(hwc, statusConnectBusy);

    switch (val.State[0][(ActiveSites.Begin()).GetValue()])
    {
        case CONNECT_OFF: { // DISCONNECT
            // These will only be ALTP or ALTN  or VCM_ALT pins
            for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter) {
                const utl_PinSRec &pin = *piter;

                if (pin.GetHardwareType() == PRISM_MTX_DRIVER::HwTypeAwgAlt)
                    sharedConnectControl->WriteDisconnectAwgDspToAlt(pin);
                else if (pin.GetHardwareType() == PRISM_MTX_DRIVER::HwTypeDigAlt)
                    sharedConnectControl->WriteDisconnectDigDspToAlt(pin);
                else if ((pin.GetHardwareType() == PRISM_MTX_DRIVER::HwTypeAwgVcmAlt) ||
                         (pin.GetHardwareType() == PRISM_MTX_DRIVER::HwTypeDigVcmAlt))
                {
                    reg.setResource(pin.GetTesterBusResourceItem());
                    PrismSupport::CheckDacs(reg, pin, PRISM_MTX_DRIVER::HwTypeAwgVcmAlt, "MATRIX.Disconnect(VCM_ALT)");
                    reg.write(VCM_CONNECT, (VCM_CONNECT_VCM_ALT_WE | ((0x0 << VCM_CONNECT_VCM_ALT_OFFSET) & VCM_CONNECT_VCM_ALT)));
                    status.append(reg, usTimeoutMaxConnectBusy); // append status poller
                }
            }
            break;
        }
        case CONNECT_ON: {
            static Core::Resource vcm1Resources ("PRISM_VCM1");
            static Core::Resource vcm2Resources ("PRISM_VCM2");
            for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter) {
                const utl_PinSRec &pin = *piter;
                reg.setResource(pin.GetTesterBusResourceItem());
                PrismSupport::CheckDacs(reg, pin, PRISM_MTX_DRIVER::HwTypeAwgVcm, "MATRIX.Connect(VCM)");
                if (vcm1Resources.hasIntersect(pin.GetTesterBusResourceItem()))
                    reg.write(VCM_CONNECT, (VCM_CONNECT_VCM_MUX_WE | ((0x0 << VCM_CONNECT_VCM_MUX_OFFSET) & VCM_CONNECT_VCM_MUX))); // 0x0: Connect VCM1
                else if (vcm2Resources.hasIntersect(pin.GetTesterBusResourceItem()))
                    reg.write(VCM_CONNECT, (VCM_CONNECT_VCM_MUX_WE | ((0x1 << VCM_CONNECT_VCM_MUX_OFFSET) & VCM_CONNECT_VCM_MUX))); // 0x1: Connect VCM2
                status.append(reg, usTimeoutMaxConnectBusy); // append status poller
            }
            break;
        }
        default:
            break;
    }
}

// ---------------------------------------------------------------------------

void PRISM_MTX_PR_LEAF_OPEN_CLOSE::Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT &value)
{
    if (UTL_DataSeqManager::getInstance().IsSeqRecording()) {
        std::ostringstream s;
        s << UTL_PHX_BOARD_NAME_PRISM << ": MATRIX.GetConnectState() not supported in bus sequences.\n";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
    }
    else {
        UTL_MATRIX_PATH_CONNECT_STRUCT const &val(static_cast<UTL_MATRIX_PATH_CONNECT_STRUCT const &>(value));
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg (hwc.getRegister());

        static Core::Resource rsrcVcm1 ("PRISM_VCM1");
        static Core::Resource rsrcVcm2 ("PRISM_VCM2");

        for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter) {
            const utl_PinSRec &pin = *piter;
            bool connectionStatus (false);
            utl_IRWEnumM1DIter connectStateItr(val.State, piter);

            if ((pin.GetHardwareType() == PRISM_MTX_DRIVER::HwTypeAwg) || (pin.GetHardwareType() == PRISM_MTX_DRIVER::HwTypeDig))
                sharedConnectControl->ReadConnectDspPinDspToAlt(pin, connectionStatus);
            else if (pin.GetHardwareType() == PRISM_MTX_DRIVER::HwTypeAwgAlt)
                sharedConnectControl->ReadConnectAwgAltPinDspToAlt(pin, connectionStatus);
            else if (pin.GetHardwareType() == PRISM_MTX_DRIVER::HwTypeDigAlt)
                sharedConnectControl->ReadConnectDigAltPinDspToAlt(pin, connectionStatus);
            else {
                reg.setResource(pin.GetTesterBusResourceItem());
                unsigned int vcmReg = (reg.read(VCM_CONNECT) & VCM_CONNECT_VCM_ALT) >> VCM_CONNECT_VCM_ALT_OFFSET;
                unsigned int vcmMux = (reg.read(VCM_CONNECT) & VCM_CONNECT_VCM_MUX) >> VCM_CONNECT_VCM_MUX_OFFSET;

                if (rsrcVcm1.hasIntersect(pin.GetTesterBusResourceItem()))
                    connectionStatus = ((vcmReg == 0x1) && (vcmMux == 0x0));
                else if (rsrcVcm2.hasIntersect(pin.GetTesterBusResourceItem()))
                    connectionStatus = ((vcmReg == 0x1) && (vcmMux == 0x1));
                else if ((pin.GetHardwareType() == PRISM_MTX_DRIVER::HwTypeAwgVcmAlt) || (pin.GetHardwareType() == PRISM_MTX_DRIVER::HwTypeDigVcmAlt))
                    connectionStatus = (vcmReg == 0x1);
            }

            *connectStateItr = (connectionStatus ? CONNECT_ON : CONNECT_OFF);
        }
    }
}

// ---------------------------------------------------------------------------

//-------------------------------------------------------------------------------
// PRISM_MTX_PR_INITIALIZE
//-------------------------------------------------------------------------------
class PRISM_MTX_PR_INITIALIZE : public UTL_PROPERTY_INT_PINML
{
public:
    PRISM_MTX_PR_INITIALIZE(PRISM_MTX_PR_LEAF_OPEN_CLOSE *obj) :
        UTL_PROPERTY_INT_PINML (MATRIX_PR_INITIALIZE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE)),
        leafObject(obj)
    { /* Intentionally left blank */ }

    bool Validate(const utl_IPinML& pins, int const &value) const
    {
        const PinML nullPin;
        const MatrixConnectModeM1D cModeM1D(pins.GetNumPins(), MATRIX_MODE_TRACKING);
        ConnectStateM1D stateM1D (pins.GetNumPins(), CONNECT_OFF);
        UTL_MATRIX_PATH_CONNECT_STRUCT val(nullPin, cModeM1D, stateM1D);

        return leafObject->Validate(pins, val);
    }

    void Write (const utl_IPinML& pins, int const &value)
    {
        PRISM_MTX_PR_LEAF_OPEN_CLOSE leafObject;

        const PinML nullPin;
        const MatrixConnectModeM1D cModeM1D(pins.GetNumPins(), MATRIX_MODE_TRACKING);
        ConnectStateM1D stateM1D (pins.GetNumPins(), CONNECT_OFF);
        UTL_MATRIX_PATH_CONNECT_STRUCT val(nullPin, cModeM1D, stateM1D);

        leafObject.Write(pins, val);
    }

private:
    PRISM_MTX_PR_LEAF_OPEN_CLOSE *leafObject;
};

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

//-------------------------------------------------------------------------------
// PRISM_MTX_DRIVER
//-------------------------------------------------------------------------------
int PRISM_MTX_DRIVER::HwTypeAwg(0);
int PRISM_MTX_DRIVER::HwTypeDig(0);
int PRISM_MTX_DRIVER::HwTypeAwgAlt(0);
int PRISM_MTX_DRIVER::HwTypeDigAlt(0);
int PRISM_MTX_DRIVER::HwTypeAwgVcm(0);
int PRISM_MTX_DRIVER::HwTypeDigVcm(0);
int PRISM_MTX_DRIVER::HwTypeAwgVcmAlt(0);
int PRISM_MTX_DRIVER::HwTypeDigVcmAlt(0);

// ---------------------------------------------------------------------------

PRISM_MTX_DRIVER::PRISM_MTX_DRIVER() :
    UTL_DRIVER (UTL_DRIVER_NAME_MTXPRISM, "matrix", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
    HwTypeAwg = RegisterHardwareType(UTL_PHX_HWTYPE_AWGPRISM);
    HwTypeDig = RegisterHardwareType(UTL_PHX_HWTYPE_DIGPRISM);
    HwTypeAwgAlt = RegisterHardwareType(UTL_PHX_HWTYPE_AWGPRISM_ALT);
    HwTypeDigAlt = RegisterHardwareType(UTL_PHX_HWTYPE_DIGPRISM_ALT);
    HwTypeAwgVcm = RegisterHardwareType(UTL_PHX_HWTYPE_AWGPRISM_VCOM);
    HwTypeDigVcm = RegisterHardwareType(UTL_PHX_HWTYPE_DIGPRISM_VCOM);
    HwTypeAwgVcmAlt = RegisterHardwareType(UTL_PHX_HWTYPE_AWGPRISM_VCOM_ALT);
    HwTypeDigVcmAlt = RegisterHardwareType(UTL_PHX_HWTYPE_DIGPRISM_VCOM_ALT);

    PrismConnectState::CreateChIndexer(HwTypeAwg, HwTypeDig, HwTypeAwgAlt, HwTypeDigAlt, HwTypeAwgVcm, HwTypeDigVcm, HwTypeAwgVcmAlt, HwTypeDigVcmAlt);
}

// ---------------------------------------------------------------------------

void PRISM_MTX_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
    OkayToUnload = true;

    // determine tester type
    // must be done only after board inventory in UTLDriverManager::bootTP()
    std::string testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType.empty() || testerType.compare("PHX"))
        return; // no tester type found (when no user_config) or unsupported tester type

    // BoardIDs is defined in the driver base class
    UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, UTL_PHX_BOARD_NAME_PRISM);
}

// ---------------------------------------------------------------------------

void PRISM_MTX_DRIVER::PrismCheckAndClear()
{
    PinML const &allPins(TestProg.GetActiveAdapterboard().GetPinList());
    if (allPins.Valid()) {
        // use tester loadedSites for the duration of this scope
        Core::SiteHelper siteHelper(Core::ResourceManager::Reference().getLoadedSites());
        utl_IPinML iPins(UTL_GetInternalPinML(allPins));
        iPins.SetFilter(utl_HWAttr(std::vector<int>{PRISM_MTX_DRIVER::HwTypeAwg, PRISM_MTX_DRIVER::HwTypeDig}));
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::HWContext::ResourcePusher push(hwc, iPins.GetFilteredTesterBusResource());

        Core::TesterBus::ErrorStatus estat;
        for (Core::InstrItemRsrcIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
            Core::Instrument &instr(itr.getInstrument());
            Core::HWContext::ResourcePusher push(hwc, *itr);
            instr.checkAndClearStatus(estat);
        }
        bool hasError = false;
        std::ostringstream ostr;
        for (Core::TesterBus::ErrorStatus::MsgMap::const_iterator sitr(estat.msgMap().begin()), seitr(estat.msgMap().end()); sitr != seitr; ++sitr) {
            for (Core::TesterBus::ErrorStatus::ErrList::const_iterator mitr(sitr->second.begin()), meItr(sitr->second.end()); mitr != meItr; ++mitr) {
                hasError = true;
                if (sitr->first < 0) ostr <<" System: 0x";
                else ostr <<" Slot[" << sitr->first << "]: 0x";
                ostr << std::hex << mitr->first << std::dec << " " << mitr->second << std::endl;
            }
        }
        if (hasError)
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, ostr.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
}

// ---------------------------------------------------------------------------

void PRISM_MTX_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
    switch (event) {
        case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
            break; // hw already inited with config fullreset
        case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
            PrismAdapterboardSupport::getInstance()->InitializePinMap(HwTypeAwg, HwTypeDig, HwTypeAwgAlt, HwTypeDigAlt, HwTypeAwgVcm, HwTypeDigVcm, HwTypeAwgVcmAlt, HwTypeDigVcmAlt);
            break;
        case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD: {
            // initialize all property cache to match the hardware
            for (int idx = GetPropertiesNum(); --idx >= 0;)
                if (GetProperty(idx))
                    GetProperty(idx)->InitializeCache();
            PrismCheckAndClear();
            break;
        }
        case UTL_DRIVER_EVENT_PROGRAM_START: { // = SOT
            // intentionally left blank
            break;
        }
        case UTL_DRIVER_EVENT_END_OF_TEST: { // = EOT
            PrismCheckAndClear();
            break;
        }
        case UTL_DRIVER_EVENT_POWER_CYCLED: // N/A
        case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
        case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
        default:
            break;
    }
}

// ---------------------------------------------------------------------------

void PRISM_MTX_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
    // Determine tester type.
    // This must be done only after board inventory in UTLDriverManager::bootTP()
    std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType.empty())
        return; // no tester type found (when no user_config)

    std::vector<std::string> vcmSuffixes;
    vcmSuffixes.push_back("VCM1");
    vcmSuffixes.push_back("VCM2");
    std::vector<std::string> altSuffixes;
    altSuffixes.push_back("ALTP");
    altSuffixes.push_back("ALTN");
    std::vector<std::string> vcmAltSuffixes;
    vcmAltSuffixes.push_back("VCM_ALT");
    char const *const AwgPrefix = "AWG";
    char const *const DigPrefix = "DIG";
    bool has8ChPrism = (PrismSupport::MaxPrismVariation() >= 1);

    if (UTL_DRIVER_MODE_RUNTIME == mode) {
        // Register the resource descriptors
        UTL_RESOURCE_DESCRIPTOR* resourceDescriptorAwgVcm = new UTL_RESOURCE_ANALOG_DESCRIPTOR(UTL_PHX_HWTYPE_AWGPRISM_VCOM, MAX_CHANNELS_PER_BOARD_AWGPRISM / (has8ChPrism ? 1 : 4), MAX_VCM_RESOURCES_PER_CHANNEL_AWGPRISM, 1 /*channel offset*/, EVc_AnalogPin, PINTYPE_RESOURCE_PIN);
        UTL_RESOURCE_DESCRIPTOR* resourceDescriptorDigVcm = new UTL_RESOURCE_ANALOG_DESCRIPTOR(UTL_PHX_HWTYPE_DIGPRISM_VCOM, MAX_CHANNELS_PER_BOARD_AWGPRISM / (has8ChPrism ? 1 : 4), MAX_VCM_RESOURCES_PER_CHANNEL_DIGPRISM, 1 /*channel offset*/, EVc_AnalogPin, PINTYPE_RESOURCE_PIN);
        UTL_RESOURCE_DESCRIPTOR* resourceDescriptorAwgAlt = new UTL_RESOURCE_ANALOG_DESCRIPTOR(UTL_PHX_HWTYPE_AWGPRISM_ALT, MAX_CHANNELS_PER_BOARD_AWGPRISM / (has8ChPrism ? 1 : 4), MAX_ALT_PORTS_PER_CHANNEL_AWGPRISM, 1 /*channel offset*/, EVc_AnalogPin, PINTYPE_RESOURCE_PIN);
        UTL_RESOURCE_DESCRIPTOR* resourceDescriptorDigAlt = new UTL_RESOURCE_ANALOG_DESCRIPTOR(UTL_PHX_HWTYPE_DIGPRISM_ALT, MAX_CHANNELS_PER_BOARD_AWGPRISM / (has8ChPrism ? 1 : 4), MAX_ALT_PORTS_PER_CHANNEL_DIGPRISM, 1 /*channel offset*/, EVc_AnalogPin, PINTYPE_RESOURCE_PIN);
        UTL_RESOURCE_DESCRIPTOR* resourceDescriptorAwgVcmAlt = new UTL_RESOURCE_ANALOG_DESCRIPTOR(UTL_PHX_HWTYPE_AWGPRISM_VCOM_ALT, MAX_CHANNELS_PER_BOARD_AWGPRISM / (has8ChPrism ? 1 : 4), MAX_VCM_ALT_RESOURCES_PER_CHANNEL_AWGPRISM, 1 /*channel offset*/, EVc_AnalogPin, PINTYPE_RESOURCE_PIN);
        UTL_RESOURCE_DESCRIPTOR* resourceDescriptorDigVcmAlt = new UTL_RESOURCE_ANALOG_DESCRIPTOR(UTL_PHX_HWTYPE_DIGPRISM_VCOM_ALT, MAX_CHANNELS_PER_BOARD_AWGPRISM / (has8ChPrism ? 1 : 4), MAX_VCM_ALT_RESOURCES_PER_CHANNEL_DIGPRISM, 1 /*channel offset*/, EVc_AnalogPin, PINTYPE_RESOURCE_PIN);

        UTL_RESOURCE_BOARD_INFO boardInfo;
        boardInfo.Revision     = "";
        boardInfo.MinVariation = 0;
        boardInfo.MaxVariation = 255;
        boardInfo.BoardName    = UTL_PHX_BOARD_NAME_PRISM;
        boardInfo.PartNumber   = "979-1777";

        boardInfo.HardwareType = HwTypeAwgVcm;
        resourceDescriptorAwgVcm->AddHardwareType(HwTypeAwgVcm, boardInfo);
        resourceDescriptorAwgVcm->SetPrefix(AwgPrefix);
        resourceDescriptorAwgVcm->SetSuffixes(vcmSuffixes);
        RegisterResource(resourceDescriptorAwgVcm);

        boardInfo.HardwareType = HwTypeDigVcm;
        resourceDescriptorDigVcm->AddHardwareType(HwTypeDigVcm, boardInfo);
        resourceDescriptorDigVcm->SetPrefix(DigPrefix);
        resourceDescriptorDigVcm->SetSuffixes(vcmSuffixes);
        RegisterResource(resourceDescriptorDigVcm);

        boardInfo.HardwareType = HwTypeAwgAlt;
        resourceDescriptorAwgAlt->AddHardwareType(HwTypeAwgAlt, boardInfo);
        resourceDescriptorAwgAlt->SetPrefix(AwgPrefix);
        resourceDescriptorAwgAlt->SetSuffixes(altSuffixes);
        RegisterResource(resourceDescriptorAwgAlt);

        boardInfo.HardwareType = HwTypeDigAlt;
        resourceDescriptorDigAlt->AddHardwareType(HwTypeDigAlt, boardInfo);
        resourceDescriptorDigAlt->SetPrefix(DigPrefix);
        resourceDescriptorDigAlt->SetSuffixes(altSuffixes);
        RegisterResource(resourceDescriptorDigAlt);

        boardInfo.HardwareType = HwTypeAwgVcmAlt;
        resourceDescriptorAwgVcmAlt->AddHardwareType(HwTypeAwgVcmAlt, boardInfo);
        resourceDescriptorAwgVcmAlt->SetPrefix(AwgPrefix);
        resourceDescriptorAwgVcmAlt->SetSuffixes(vcmAltSuffixes);
        RegisterResource(resourceDescriptorAwgVcmAlt);

        boardInfo.HardwareType = HwTypeDigVcmAlt;
        resourceDescriptorDigVcmAlt->AddHardwareType(HwTypeDigVcmAlt, boardInfo);
        resourceDescriptorDigVcmAlt->SetPrefix(DigPrefix);
        resourceDescriptorDigVcmAlt->SetSuffixes(vcmAltSuffixes);
        RegisterResource(resourceDescriptorDigVcmAlt);
    }

    RegisterProperty(new PRISM_MTX_PR_PATH_CONNECT());
    PRISM_MTX_PR_LEAF_OPEN_CLOSE *PRISMLeafOpenClose (new PRISM_MTX_PR_LEAF_OPEN_CLOSE());
    RegisterProperty(PRISMLeafOpenClose);
    RegisterProperty(new PRISM_MTX_PR_INITIALIZE(PRISMLeafOpenClose));

    // Register the GDT instrument for PRISM_MTX
    RegisterGDTInstrument(new PRISM_MTX_GDT_Instrument(GetPropertyManager(),  true, HwTypeAwg, HwTypeAwgAlt, HwTypeAwgVcm, HwTypeAwgVcmAlt));
    RegisterGDTInstrument(new PRISM_MTX_GDT_Instrument(GetPropertyManager(), false, HwTypeDig, HwTypeDigAlt, HwTypeDigVcm, HwTypeDigVcmAlt));
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
