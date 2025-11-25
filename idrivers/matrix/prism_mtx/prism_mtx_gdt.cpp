/*************************************************************************\
* (c) Copyright 2018-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//#include "prism_mtx_gdt.h"
#include "include/dev/UnisonDriver.h"
#include "prism_mtx_gdt.h"
#include "prism_mtx.h"
#include "config/phx_prism/PRISMGlobals.h"

using namespace LTXC;
using namespace LTXC::PHX_PRISM;

// ---------------------------------------------------------------------------

#define PROP_CHECK_OFF 0
#define PROP_CHECK_ON  1
#define READ_ONLY      false
#define WRITEABLE      true
#define NO_UNITS       NULL

// ---------------------------------------------------------------------------

namespace {
    bool isSim() {
        return (Core::TesterBus::TesterItf::isSimMode());
    }

    bool isDebug() {
        return (getenv("PRISM_GDT_DEBUG"));
    }
}

// ---------------------------------------------------------------------------

PRISM_MTX_GDT_Instrument::PRISM_MTX_GDT_Instrument(UTL_PROPERTY_MANAGER const *propMgr, bool isAwg, int hwTypeDsp, int hwTypeAlt, int hwTypeVcm, int hwTypeVcmAlt) :
    MATRIX_GDT_Instrument(hwTypeDsp), propMgr(propMgr),
    IsAwg(isAwg), HwTypeAlt(hwTypeAlt), HwTypeVcm(hwTypeVcm), HwTypeVcmAlt(hwTypeVcmAlt),
    gdtSupport(PrismGdtSupport::getInstance())
{
    /* Intentionally left blank */
}

// ---------------------------------------------------------------------------

void PRISM_MTX_GDT_Instrument::InitializeSpecific()
{
    // Order dependency is important for Initialization of GDT
    // 1. Register properties
    // 2. Load enumerations
    // 3. Register panel(s)

    // Register properties for Pin Names
    RegisterProperty(GDT_PR_PIN_NAME_AP, new UTL_GDT_PROPERTY("AP Pin Name", GDT_PROPERTY_TYPE_STRING, NO_UNITS, READ_ONLY, "The adapterboard pin name for the AP resource for this channel"));
    RegisterProperty(GDT_PR_PIN_NAME_AN, new UTL_GDT_PROPERTY("AN Pin Name", GDT_PROPERTY_TYPE_STRING, NO_UNITS, READ_ONLY, "The adapterboard pin name for the AN resource for this channel"));
    RegisterProperty(GDT_PR_PIN_NAME_BP, new UTL_GDT_PROPERTY("BP Pin Name", GDT_PROPERTY_TYPE_STRING, NO_UNITS, READ_ONLY, "The adapterboard pin name for the BP resource for this channel"));
    RegisterProperty(GDT_PR_PIN_NAME_BN, new UTL_GDT_PROPERTY("BN Pin Name", GDT_PROPERTY_TYPE_STRING, NO_UNITS, READ_ONLY, "The adapterboard pin name for the BN resource for this channel"));
    RegisterProperty(GDT_PR_PIN_NAME_ALTP, new UTL_GDT_PROPERTY("ALTP Pin Name", GDT_PROPERTY_TYPE_STRING, NO_UNITS, READ_ONLY, "The adapterboard pin name for the ALTP resource for this channel"));
    RegisterProperty(GDT_PR_PIN_NAME_ALTN, new UTL_GDT_PROPERTY("ALTN Pin Name", GDT_PROPERTY_TYPE_STRING, NO_UNITS, READ_ONLY, "The adapterboard pin name for the ALTN resource for this channel"));
    RegisterProperty(GDT_PR_PIN_NAME_VCM1, new UTL_GDT_PROPERTY("VCM1 Pin Name", GDT_PROPERTY_TYPE_STRING, NO_UNITS, READ_ONLY, "The adapterboard pin name for the VCM1 resource for this channel"));
    RegisterProperty(GDT_PR_PIN_NAME_VCM2, new UTL_GDT_PROPERTY("VCM2 Pin Name", GDT_PROPERTY_TYPE_STRING, NO_UNITS, READ_ONLY, "The adapterboard pin name for the VCM2 resource for this channel"));
    RegisterProperty(GDT_PR_PIN_NAME_VCMALT, new UTL_GDT_PROPERTY("VCMALT Pin Name", GDT_PROPERTY_TYPE_STRING, NO_UNITS, READ_ONLY, "The adapterboard pin name for the VCM_ALT resource for this channel"));

    // Register properties for Connection Switch Setup
    RegisterProperty(GDT_PR_SWITCH_DUT_LOOPBACK_P,  new UTL_GDT_PROPERTY("Switch DUT Loopback P", GDT_PROPERTY_TYPE_UINT, NO_UNITS, READ_ONLY, ""));
    RegisterProperty(GDT_PR_SWITCH_DUT_ALT_P,       new UTL_GDT_PROPERTY("Switch DUT ALT P",      GDT_PROPERTY_TYPE_UINT, NO_UNITS, READ_ONLY, ""));
    RegisterProperty(GDT_PR_SWITCH_DUT_P,           new UTL_GDT_PROPERTY("Switch DUT P",          GDT_PROPERTY_TYPE_UINT, NO_UNITS, READ_ONLY, ""));
    RegisterProperty(GDT_PR_SWITCH_DUT_LOOPBACK_N,  new UTL_GDT_PROPERTY("Switch DUT Loopback N", GDT_PROPERTY_TYPE_UINT, NO_UNITS, READ_ONLY, ""));
    RegisterProperty(GDT_PR_SWITCH_DUT_ALT_N,       new UTL_GDT_PROPERTY("Switch DUT ALT N",      GDT_PROPERTY_TYPE_UINT, NO_UNITS, READ_ONLY, ""));
    RegisterProperty(GDT_PR_SWITCH_DUT_N,           new UTL_GDT_PROPERTY("Switch DUT N",          GDT_PROPERTY_TYPE_UINT, NO_UNITS, READ_ONLY, ""));
    RegisterProperty(GDT_PR_SWITCH_OFFSET_MODE, new UTL_GDT_PROPERTY("Switch Offset Mode",    GDT_PROPERTY_TYPE_UINT, NO_UNITS, READ_ONLY, ""));
    RegisterProperty(GDT_PR_SWITCH_OFFSET_ALT,  new UTL_GDT_PROPERTY("Switch Offset ALT",     GDT_PROPERTY_TYPE_UINT, NO_UNITS, READ_ONLY, ""));
    RegisterProperty(GDT_PR_SWITCH_VCM_DUT,     new UTL_GDT_PROPERTY("Switch VCM DUT",        GDT_PROPERTY_TYPE_UINT, NO_UNITS, READ_ONLY, ""));

    // Register Properties for path selections
    RegisterProperty(GDT_PR_CHANNEL_CONNECTION, new UTL_GDT_PROPERTY("Channel Connection", GDT_PROPERTY_TYPE_STRING, NO_UNITS, READ_ONLY, "The overall connection state of the current channel", PROP_CHECK_OFF));
    RegisterProperty(GDT_PR_ALTP_PATH, new UTL_GDT_PROPERTY("ALTP Path", GDT_PROPERTY_TYPE_ENUM, NO_UNITS, WRITEABLE, ""));
    RegisterProperty(GDT_PR_ALTN_PATH, new UTL_GDT_PROPERTY("ALTN Path", GDT_PROPERTY_TYPE_ENUM, NO_UNITS, WRITEABLE, ""));
    RegisterProperty(GDT_PR_VCM_PATH, new UTL_GDT_PROPERTY("VCM Path", GDT_PROPERTY_TYPE_ENUM, NO_UNITS, WRITEABLE, ""));
    RegisterProperty(GDT_PR_VCM_DUT_PATH, new UTL_GDT_PROPERTY("VCM DUT Path", GDT_PROPERTY_TYPE_ENUM, NO_UNITS, WRITEABLE, ""));

    // Load enumerations for ALTP path selections
    LoadEnum(GDT_PR_ALTP_PATH, 0, "CONNECT_ALTP_TO_AP", CONNECT_ALTP_TO_AP);
    LoadEnum(GDT_PR_ALTP_PATH, 1, "CONNECT_ALTP_TO_BP", CONNECT_ALTP_TO_BP);
    LoadEnum(GDT_PR_ALTP_PATH, 2, "DISCONNECT_ALTP", DISCONNECT_ALTP);

    // Load enumerations for ALTN path selections
    LoadEnum(GDT_PR_ALTN_PATH, 0, "CONNECT_ALTN_TO_AN", CONNECT_ALTN_TO_AN);
    LoadEnum(GDT_PR_ALTN_PATH, 1, "CONNECT_ALTN_TO_BN", CONNECT_ALTN_TO_BN);
    LoadEnum(GDT_PR_ALTN_PATH, 2, "DISCONNECT_ALTN", DISCONNECT_ALTN);

    // Load enumerations for VCM path selections
    LoadEnum(GDT_PR_VCM_PATH, 0, "CONNECT_VCM_ALT", CONNECT_VCM_ALT);
    LoadEnum(GDT_PR_VCM_PATH, 1, "DISCONNECT_VCM_ALT", DISCONNECT_VCM_ALT);

    // Load enumerations for VCM DUT path selections
    LoadEnum(GDT_PR_VCM_DUT_PATH, 0, "VCM1", VCM_DUT_VCM1);
    LoadEnum(GDT_PR_VCM_DUT_PATH, 1, "VCM2", VCM_DUT_VCM2);

    const char* xmlFile = (IsAwg) ? "prism_mtx_awg.xml" : "prism_mtx_dig.xml";
    RegisterPanel(UTL_DRIVER_NAME_MTXPRISM, MATRIX_GDT_PANEL_MAIN, new UTL_GDT_PANEL(" MATRIX_GDT_Link", xmlFile, "MATRIX", GetHardwareType()));
}

// ---------------------------------------------------------------------------

using namespace UTL;

void PRISM_MTX_GDT_Instrument::GetProperties(PinML const &pins)
{
    DSPOffsetModeM1D offsetMode = DSP.GetOffsetMode(pins);
    utl_IPinML internalPins = UTL_GetInternalPinML(pins);

    for (utl_IPinMLIter iter = internalPins.Begin(); !iter.End(); iter++) {
        const utl_PinSRec &pinSRec = *iter;
        int pinIndex = pinSRec.GetPinIndex();
        SITE site = pinSRec.GetSite();

        DSPOffsetModeS mode = offsetMode[site][pinIndex];
        if (mode == DSP_OFFSET_GROUND)
            SetPropertyValueUnsignedS(GDT_PR_SWITCH_OFFSET_MODE, pinIndex, site, 2);
        else if (mode == DSP_OFFSET_INTERNAL)
            SetPropertyValueUnsignedS(GDT_PR_SWITCH_OFFSET_MODE, pinIndex, site, 3);
        else if (mode == DSP_OFFSET_DUT)
            SetPropertyValueUnsignedS(GDT_PR_SWITCH_OFFSET_MODE, pinIndex, site, 0);
        else
            SetPropertyValueUnsignedS(GDT_PR_SWITCH_OFFSET_MODE, pinIndex, site, 1);

        // Now update the connection switches and pin names
        SwitchSetup switches = gdtSupport->GetConnectionSwitchSetup(pinSRec, isSim());
        const ChannelResources &rsrcs = PrismAdapterboardSupport::getInstance()->GetChannelResources(pinSRec);

        if (isDebug()) {
            std::cout << "----- Switch Setup (From Gdt Driver) -----" << std::endl;
            std::cout << "P side" << std::endl;
            std::cout << "Switch 1, DSP or Loopback:  Switch is set to " << switches.dspOrLoopback_P << std::endl;
            std::cout << "Switch 2, DSP or ALT:       Switch is set to " << switches.dspOrAlt_P << std::endl;
            std::cout << "Switch 3, AP, BP or Open:   Switch is set to " << switches.dutResource_P << std::endl;
            std::cout << "N side" << std::endl;
            std::cout << "Switch 4, DSP or Loopback:  Switch is set to " << switches.dspOrLoopback_N << std::endl;
            std::cout << "Switch 5, DSP or ALT:       Switch is set to " << switches.dspOrAlt_N << std::endl;
            std::cout << "Switch 6, AP, BP or Open:   Switch is set to " << switches.dutResource_N << std::endl;
            std::cout << "------------------------------------------" << std::endl << std::endl;
            PrismAdapterboardSupport::getInstance()->DumpChannelResources();
        }

        SetPropertyValueUnsignedS(GDT_PR_SWITCH_DUT_LOOPBACK_P, pinIndex, site, switches.dspOrLoopback_P);
        SetPropertyValueUnsignedS(GDT_PR_SWITCH_DUT_LOOPBACK_N, pinIndex, site, switches.dspOrLoopback_N);
        SetPropertyValueUnsignedS(GDT_PR_SWITCH_DUT_ALT_P, pinIndex, site, switches.dspOrAlt_P);
        SetPropertyValueUnsignedS(GDT_PR_SWITCH_DUT_ALT_N, pinIndex, site, switches.dspOrAlt_N);
        SetPropertyValueUnsignedS(GDT_PR_SWITCH_DUT_P, pinIndex, site, switches.dutResource_P);
        SetPropertyValueUnsignedS(GDT_PR_SWITCH_DUT_N, pinIndex, site, switches.dutResource_N);
        SetPropertyValueUnsignedS(GDT_PR_SWITCH_OFFSET_ALT, pinIndex, site, switches.dspOrAlt_VCM);
        SetPropertyValueUnsignedS(GDT_PR_SWITCH_VCM_DUT, pinIndex, site, switches.dutResource_VCM);

        SetPropertyValueStringS(GDT_PR_PIN_NAME_AP, pinIndex, site, rsrcs.APpin);
        SetPropertyValueStringS(GDT_PR_PIN_NAME_AN, pinIndex, site, rsrcs.ANpin);
        SetPropertyValueStringS(GDT_PR_PIN_NAME_BP, pinIndex, site, rsrcs.BPpin);
        SetPropertyValueStringS(GDT_PR_PIN_NAME_BN, pinIndex, site, rsrcs.BNpin);
        SetPropertyValueStringS(GDT_PR_PIN_NAME_ALTP, pinIndex, site, rsrcs.ALTPpin);
        SetPropertyValueStringS(GDT_PR_PIN_NAME_ALTN, pinIndex, site, rsrcs.ALTNpin);
        SetPropertyValueStringS(GDT_PR_PIN_NAME_VCM1, pinIndex, site, rsrcs.VCM1pin);
        SetPropertyValueStringS(GDT_PR_PIN_NAME_VCM2, pinIndex, site, rsrcs.VCM2pin);
        SetPropertyValueStringS(GDT_PR_PIN_NAME_VCMALT, pinIndex, site, rsrcs.VCMALTpin);

        // Update the overall channel connection status
        const StringS channelConnection = gdtSupport->GetChannelConnectionState(pinSRec, isSim());
        SetPropertyValueStringS(GDT_PR_CHANNEL_CONNECTION, pinIndex, site, channelConnection);

        // Update the ALTP Path
        if (switches.dspOrAlt_P == DUT_ALT_DUT_TO_ALT) {
            if (switches.dutResource_P == DUT_RESOURCE_A)
                SetPropertyValueIntS(GDT_PR_ALTP_PATH, pinIndex, site, CONNECT_ALTP_TO_AP);
            else if (switches.dutResource_P == DUT_RESOURCE_B)
                SetPropertyValueIntS(GDT_PR_ALTP_PATH, pinIndex, site, CONNECT_ALTP_TO_BP);
        }
        else
            SetPropertyValueIntS(GDT_PR_ALTP_PATH, pinIndex, site, DISCONNECT_ALTP);

        // Update the ALTN Path
        if (switches.dspOrAlt_N == DUT_ALT_DUT_TO_ALT) {
            if (switches.dutResource_N == DUT_RESOURCE_A)
                SetPropertyValueIntS(GDT_PR_ALTN_PATH, pinIndex, site, CONNECT_ALTN_TO_AN);
            else if (switches.dutResource_N == DUT_RESOURCE_B)
                SetPropertyValueIntS(GDT_PR_ALTN_PATH, pinIndex, site, CONNECT_ALTN_TO_BN);
        }
        else
            SetPropertyValueIntS(GDT_PR_ALTN_PATH, pinIndex, site, DISCONNECT_ALTN);

        // Update the VCM ALT Path
        if (switches.dspOrAlt_VCM == VCM_ALT)
            SetPropertyValueIntS(GDT_PR_VCM_PATH, pinIndex, site, CONNECT_VCM_ALT);
        else
            SetPropertyValueIntS(GDT_PR_VCM_PATH, pinIndex, site, DISCONNECT_VCM_ALT);

        // Update the VCM DUT Selection
        if (switches.dutResource_VCM == VCM_DUT_VCM2)
            SetPropertyValueIntS(GDT_PR_VCM_DUT_PATH, pinIndex, site, VCM_DUT_VCM2);
        else
            SetPropertyValueIntS(GDT_PR_VCM_DUT_PATH, pinIndex, site, VCM_DUT_VCM1);
    }
}

// ---------------------------------------------------------------------------

// From GDT changes -> apply to driver
// Since the GDT is defined for the DSP pintype only, the generic GDT forces the hardware type to only DSP.
// When connecting/disconnecting pins using the MATRIX APIs, we need to use ALT/VCM pins as parameters.
// To resolve this, we force the hardware type scope whenever we need to call an API on a non-DSP pin
// using UTL_PROPERTY_MANAGER::FORCE_HWTYPE_SCOPE (which auto-destructs when we exit the scope)
void PRISM_MTX_GDT_Instrument::ApplyProperties(PinM const &pin)
{
    if (PropertyHasNewValue(GDT_PR_ALTP_PATH, pin)) {
        StringS altpName = GetPropertyValueStringS(GDT_PR_PIN_NAME_ALTP, pin);
        const PinM ALTP_Pin(altpName);
        if (GetPropertyValueIntS(GDT_PR_ALTP_PATH, pin) == CONNECT_ALTP_TO_AP) {
            StringS apName = GetPropertyValueStringS(GDT_PR_PIN_NAME_AP, pin);
            const PinM AP_Pin(apName);
            MATRIX.Connect(AP_Pin, ALTP_Pin, false);
        }
        else if (GetPropertyValueIntS(GDT_PR_ALTP_PATH, pin) == CONNECT_ALTP_TO_BP) {
            StringS bpName = GetPropertyValueStringS(GDT_PR_PIN_NAME_BP, pin);
            const PinM BP_Pin(bpName);
            MATRIX.Connect(BP_Pin, ALTP_Pin, false);
        }
        else if (GetPropertyValueIntS(GDT_PR_ALTP_PATH, pin) == DISCONNECT_ALTP) {
            UTL_PROPERTY_MANAGER::FORCE_HWTYPE_SCOPE hwScope(propMgr, HwTypeAlt); // See comment at top of function
            MATRIX.Disconnect(ALTP_Pin);
        }
    }
    if (PropertyHasNewValue(GDT_PR_ALTN_PATH, pin)) {
        StringS altnName = GetPropertyValueStringS(GDT_PR_PIN_NAME_ALTN, pin);
        const PinM ALTN_Pin(altnName);
        if (GetPropertyValueIntS(GDT_PR_ALTN_PATH, pin) == CONNECT_ALTN_TO_AN) {
            StringS anName = GetPropertyValueStringS(GDT_PR_PIN_NAME_AN, pin);
            const PinM AN_Pin(anName);
            MATRIX.Connect(AN_Pin, ALTN_Pin, false);
        }
        else if (GetPropertyValueIntS(GDT_PR_ALTN_PATH, pin) == CONNECT_ALTN_TO_BN) {
            StringS bnName = GetPropertyValueStringS(GDT_PR_PIN_NAME_BN, pin);
            const PinM BN_Pin(bnName);
            MATRIX.Connect(BN_Pin, ALTN_Pin, false);
        }
        else if (GetPropertyValueIntS(GDT_PR_ALTN_PATH, pin) == DISCONNECT_ALTN) {
            UTL_PROPERTY_MANAGER::FORCE_HWTYPE_SCOPE hwScope(propMgr, HwTypeAlt); // See comment at top of function
            MATRIX.Disconnect(ALTN_Pin);
        }
    }
    if (PropertyHasNewValue(GDT_PR_VCM_PATH, pin)) {
        if (GetPropertyValueIntS(GDT_PR_VCM_PATH, pin) == CONNECT_VCM_ALT) {
            UTL_PROPERTY_MANAGER::FORCE_HWTYPE_SCOPE hwScope(propMgr, HwTypeVcm); // See comment at top of function
            if (GetPropertyValueIntS(GDT_PR_VCM_DUT_PATH, pin) == VCM_DUT_VCM2) {
                StringS vcm2Name = GetPropertyValueStringS(GDT_PR_PIN_NAME_VCM2, pin);
                StringS vcmAltName = GetPropertyValueStringS(GDT_PR_PIN_NAME_VCMALT, pin);
                const PinM VCM2_Pin(vcm2Name);
                const PinM VCMALT_Pin(vcmAltName);
                MATRIX.Connect(VCM2_Pin, VCMALT_Pin, false);
            }
            else {
                StringS vcm1Name = GetPropertyValueStringS(GDT_PR_PIN_NAME_VCM1, pin);
                StringS vcmAltName = GetPropertyValueStringS(GDT_PR_PIN_NAME_VCMALT, pin);
                const PinM VCM1_Pin(vcm1Name);
                const PinM VCMALT_Pin(vcmAltName);
                MATRIX.Connect(VCM1_Pin, VCMALT_Pin, false);
            }
        }
        else if (GetPropertyValueIntS(GDT_PR_VCM_PATH, pin) == DISCONNECT_VCM_ALT) {
            UTL_PROPERTY_MANAGER::FORCE_HWTYPE_SCOPE hwScope(propMgr, HwTypeVcmAlt); // See comment at top of function
            StringS vcmAltName = GetPropertyValueStringS(GDT_PR_PIN_NAME_VCMALT, pin);
            const PinM VCMALT_Pin(vcmAltName);
            MATRIX.Disconnect(VCMALT_Pin);
        }
    }
    else if (PropertyHasNewValue(GDT_PR_VCM_DUT_PATH, pin)) {
        UTL_PROPERTY_MANAGER::FORCE_HWTYPE_SCOPE hwScope(propMgr, HwTypeVcm); // See comment at top of function
        if (GetPropertyValueIntS(GDT_PR_VCM_DUT_PATH, pin) == VCM_DUT_VCM2) {
            StringS vcm2Name = GetPropertyValueStringS(GDT_PR_PIN_NAME_VCM2, pin);
            const PinM VCM2_Pin(vcm2Name);
            MATRIX.Connect(VCM2_Pin);
        }
        else {
            StringS vcm1Name = GetPropertyValueStringS(GDT_PR_PIN_NAME_VCM1, pin);
            const PinM VCM1_Pin(vcm1Name);
            MATRIX.Connect(VCM1_Pin);
        }
    }
}
