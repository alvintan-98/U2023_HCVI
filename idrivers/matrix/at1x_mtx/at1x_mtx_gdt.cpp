////////////////////////////////////////////////////////////////////////////////
//  MTX physical driver on Diamondx

#include <cmath>
#include <algorithm>

#include <dev/UTLDigitalSupport.h>

#include <config/phx_at1x/at1xGlobals.h>
#include <support_lib/at1x/relay_control/at1xRelayControl.h>
#include "at1x_mtx.h"
#include "at1x_mtx_gdt.h"

using namespace LTXC;
using namespace Core;
using namespace UTL;
using namespace std;
using namespace LTXC::PHX_AT1x;
using namespace AT1x_RELAY_CONTROL;
////////////////////////////////////////////////////////////////////////////////
// GDT
namespace AT1x_MTX
{

enum MTX_GDT_PR
{
    GDT_PR_SPECIFIC = MATRIX_GDT_PR_CONNECT_PIN_ALT_B_ML,
    GDT_PR_AT_n_PIN_NAME,
    GDT_PR_AT_n_DIGITAL_PIN_NAME,
    GDT_PR_AT_n_DC_PIN_NAME,
    GDT_PR_AT_n_DIGITAL_RELAY,
    GDT_PR_AT_n_DC_RELAY,
    GDT_PR_SUBSYSTEM_VI,
    GDT_PR_SUBSYSTEM_DISCHARGE,
    GDT_PR_SUBSYSTEM_TMU,
    GDT_PR_SUBSYSTEM_LIN_DCL,
    GDT_PR_SUBSYSTEM_CAN_LOAD,
    GDT_PR_SUBSYSTEM_TRANSIENT_DETECT,
    GDT_PR_SUBSYSTEM_DIGITAL,
    GDT_PR_SUBSYSTEM_DC,
    GDT_PR_CONNECT_PATH
};

enum MTX_CONNECT_PATH
{
    CONNECT_DIGITAL_PASS_THROUGH,
    CONNECT_DC_PASS_THROUGH,
    CONNECT_OFF
};

#define PROP_CHECK_OFF      0
#define PROP_CHECK_ON       1

#define NOT_AVAILABLE       "N/A"
#define READ_ONLY           false
#define WRITEABLE           true
#define NO_UNITS            NULL
#define VOLTS               "V"
#define AMPERS              "A"
#define SECONDS             "s"

#if 0
#include "at1x_mtx_debug.h"
#else
////////////////////////////////////////////////////////////////////////////////
//
#define dout if (0) cout
#define derr if (0) cout<<__FILE__ << ":" << __LINE__ << ": error: "
#define dinfo if (0) cout<<__FILE__ << ":" << __LINE__ <<": info: "
#define dwarn if (0) cout<<__FILE__ << ":" << __LINE__ << ": warning: "
#define dname if (0) cout<<__LINE__ <<":" <<__FUNCTION__  << " "
#endif

////////////////////////////////////////////////////////////////////////////////
//
void MTX_GDT_Instrument::SetEditable(int prop_id, const PinML& pins, const BoolM& state)
{
    SetPropertyEditable(prop_id, state[UTL_SiteInfo::GetFirstActiveSite()]);
}
void MTX_GDT_Instrument::SetEditable(int prop_id, const PinML& pins, const BoolM1D& state)
{
    SetPropertyEditable(prop_id, state[UTL_SiteInfo::GetFirstActiveSite()][0]);
}

void MTX_GDT_Instrument::SetEditable(int prop_id, int pinIdx, int siteNum, bool state)
{
    SetPropertyEditable(prop_id, state);
}

////////////////////////////////////////////////////////////////////////////////
MTX_GDT_Instrument::MTX_GDT_Instrument(UTL_PROPERTY_MANAGER const &propMgr, int hwType) :
        UTL_GDT_INSTRUMENT("MATRIX", hwType), propMgr(propMgr)
{
    /* Intentionally left blank */
}

int MTX_GDT_Instrument::Initialize()
{
    dname << endl;

    // Connection Switch Setup
    RegisterProperty(GDT_PR_AT_n_PIN_NAME, new UTL_GDT_PROPERTY("AT_n", GDT_PROPERTY_TYPE_STRING, NO_UNITS, !WRITEABLE, ""));
    RegisterProperty(GDT_PR_AT_n_DIGITAL_PIN_NAME, new UTL_GDT_PROPERTY("AT_n_DIGITAL", GDT_PROPERTY_TYPE_STRING, NO_UNITS, WRITEABLE, ""));
    RegisterProperty(GDT_PR_AT_n_DC_PIN_NAME, new UTL_GDT_PROPERTY("AT_n_DC", GDT_PROPERTY_TYPE_STRING, NO_UNITS, WRITEABLE, ""));
    RegisterProperty(GDT_PR_AT_n_DIGITAL_RELAY, new UTL_GDT_PROPERTY("DIGITAL_RELAY", GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, !WRITEABLE, ""));
    RegisterProperty(GDT_PR_AT_n_DC_RELAY, new UTL_GDT_PROPERTY("DC_RELAY", GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, !WRITEABLE, ""));

    RegisterProperty(GDT_PR_CONNECT_PATH, new UTL_GDT_PROPERTY("Connect Path", GDT_PROPERTY_TYPE_ENUM, NULL, WRITEABLE, ""));
    RegisterProperty(GDT_PR_SUBSYSTEM_VI, new UTL_GDT_PROPERTY("VI", GDT_PROPERTY_TYPE_STRING, NO_UNITS, !WRITEABLE, "VI Connect - VI_TO_DUT, VI_MODE_LOCAL/REMOTE"));
    RegisterProperty(GDT_PR_SUBSYSTEM_DISCHARGE, new UTL_GDT_PROPERTY("DISCHARGE", GDT_PROPERTY_TYPE_STRING, NO_UNITS, !WRITEABLE, "VI Connect - VI_TO_DUT, VI_MODE_DISCHARGE"));
    RegisterProperty(GDT_PR_SUBSYSTEM_TMU, new UTL_GDT_PROPERTY("TMU", GDT_PROPERTY_TYPE_STRING, NO_UNITS, !WRITEABLE, "TMU Connect - TMU_DIRECT_TO_DUT"));
    RegisterProperty(GDT_PR_SUBSYSTEM_LIN_DCL, new UTL_GDT_PROPERTY("LIN_DCL", GDT_PROPERTY_TYPE_STRING, NO_UNITS, !WRITEABLE, "DIGITAL.Connect - DIGITAL_LIN_DCL_TO_DUT"));
    RegisterProperty(GDT_PR_SUBSYSTEM_CAN_LOAD, new UTL_GDT_PROPERTY("CAN_LOAD", GDT_PROPERTY_TYPE_STRING, NO_UNITS, !WRITEABLE, "VI SetTransientLimit, EnableTrasientDetect"));
    RegisterProperty(GDT_PR_SUBSYSTEM_TRANSIENT_DETECT, new UTL_GDT_PROPERTY("TRANSIENT_DETECT", GDT_PROPERTY_TYPE_STRING, NO_UNITS, !WRITEABLE, "DIGITAL Connect - DIGITAL_CAN_DCL_TO_DUT"));
    RegisterProperty(GDT_PR_SUBSYSTEM_DIGITAL, new UTL_GDT_PROPERTY("DIGITAL", GDT_PROPERTY_TYPE_STRING, NO_UNITS, !WRITEABLE, "MATRIX Connect - AT_#, AT_#_DIGITAL"));
    RegisterProperty(GDT_PR_SUBSYSTEM_DC, new UTL_GDT_PROPERTY("DC", GDT_PROPERTY_TYPE_STRING, NO_UNITS, !WRITEABLE, "MATRIX Connect - AT_#, AT_#_DC"));

    LoadEnum(GDT_PR_CONNECT_PATH, 0, "CONNECT_DIGITAL_PASS_THROUGH", CONNECT_DIGITAL_PASS_THROUGH);
    LoadEnum(GDT_PR_CONNECT_PATH, 1, "CONNECT_DC_PASS_THROUGH", CONNECT_DC_PASS_THROUGH);
    LoadEnum(GDT_PR_CONNECT_PATH, 2, "CONNECT_OFF", CONNECT_OFF);

    RegisterPanel(DRIVER_NAME, MATRIX_GDT_PANEL_MAIN, new UTL_GDT_PANEL(" MATRIX_GDT_Link", "at1x_mtx.xml", "MATRIX", GetHardwareType()));
    return 0;
}

////////////////////////////////////////////////////////////////////////////////
//
void MTX_GDT_Instrument::GetProperties(PinML const &pins)
{
    dname << endl;
    UpdateConnectionSwitchSetup(pins);
    UpdateMatrixSwitchSetup(pins);
}

////////////////////////////////////////////////////////////////////////////////
//
void MTX_GDT_Instrument::CheckProperties(PinM const &pin)
{
    dname << endl;

}

////////////////////////////////////////////////////////////////////////////////
//
void MTX_GDT_Instrument::ApplyProperties(PinM const &pin)
{
    dname << endl;
    ApplyMatrixSwitchSetup(pin);
}

////////////////////////////////////////////////////////////////////////////////
//
void MTX_GDT_Instrument::DoOperation(PinML const &pins, int operation)
{
    dname << endl;

    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    int numPins = pins.GetNumPins();
    switch (operation)
    {
        default:
            break;
    }
}

void MTX_GDT_Instrument::UpdateConnectionSwitchSetup(PinML const &pins)
{
    int numPins = pins.GetNumPins();
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    UnsignedM1D connectedSubsystems(pins.GetNumPins());
    RelayControl::getInstance()->Read(ipins, connectedSubsystems);

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        SITE siteNo = siter.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            if (connectedSubsystems[siteNo][pinNo] & SUBSYS_DIGITAL) SetPropertyValueIntS(GDT_PR_CONNECT_PATH, pinNo, siteNo, CONNECT_DIGITAL_PASS_THROUGH);
            else if (connectedSubsystems[siteNo][pinNo] & SUBSYS_DC) SetPropertyValueIntS(GDT_PR_CONNECT_PATH, pinNo, siteNo, CONNECT_DC_PASS_THROUGH);
            else SetPropertyValueIntS(GDT_PR_CONNECT_PATH, pinNo, siteNo, CONNECT_OFF);

            SetPropertyValueStringS(GDT_PR_SUBSYSTEM_VI, pinNo, siteNo, (connectedSubsystems[siteNo][pinNo] & SUBSYS_VI) ? "Connected" : "Disconnected");
            SetPropertyValueStringS(GDT_PR_SUBSYSTEM_TMU, pinNo, siteNo, (connectedSubsystems[siteNo][pinNo] & SUBSYS_TMU) ? "Connected" : "Disconnected");
            SetPropertyValueStringS(GDT_PR_SUBSYSTEM_DISCHARGE, pinNo, siteNo, (connectedSubsystems[siteNo][pinNo] & SUBSYS_DISCHARGE) ? "Connected" : "Disconnected");
            SetPropertyValueStringS(GDT_PR_SUBSYSTEM_LIN_DCL, pinNo, siteNo, (connectedSubsystems[siteNo][pinNo] & SUBSYS_LIN_DCL) ? "Connected" : "Disconnected");
            SetPropertyValueStringS(GDT_PR_SUBSYSTEM_CAN_LOAD, pinNo, siteNo, (connectedSubsystems[siteNo][pinNo] & SUBSYS_CAN_DCL) ? "Connected" : "Disconnected");
            SetPropertyValueStringS(GDT_PR_SUBSYSTEM_TRANSIENT_DETECT, pinNo, siteNo, (connectedSubsystems[siteNo][pinNo] & SUBSYS_TRANSIENT) ? "Connected" : "Disconnected");
            SetPropertyValueStringS(GDT_PR_SUBSYSTEM_DIGITAL, pinNo, siteNo, (connectedSubsystems[siteNo][pinNo] & SUBSYS_DIGITAL) ? "Connected" : "Disconnected");
            SetPropertyValueStringS(GDT_PR_SUBSYSTEM_DC, pinNo, siteNo, (connectedSubsystems[siteNo][pinNo] & SUBSYS_DC) ? "Connected" : "Disconnected");

        }
    }
}
void MTX_GDT_Instrument::UpdateMatrixSwitchSetup(PinML const &pins)
{
    int numPins = pins.GetNumPins();
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    UnsignedM1D connectedSubsystems(pins.GetNumPins());
    RelayControl::getInstance()->Read(ipins, connectedSubsystems);
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        SITE siteNo = siter.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            if (connectedSubsystems[siteNo][pinNo] & SUBSYS_DIGITAL)
            {
                SetPropertyValueStringS(GDT_PR_AT_n_PIN_NAME, pinNo, siteNo, pinPairs[ipins.GetPinRec(siteNo, pinNo).GetInstance()].first);
                SetPropertyValueStringS(GDT_PR_AT_n_DIGITAL_PIN_NAME, pinNo, siteNo, pinPairs[ipins.GetPinRec(siteNo, pinNo).GetInstance()].second);
                SetPropertyValueBoolS(GDT_PR_AT_n_DIGITAL_RELAY, pinNo, siteNo, true);
                SetPropertyValueBoolS(GDT_PR_AT_n_DC_RELAY, pinNo, siteNo, false);
            }
            else if (connectedSubsystems[siteNo][pinNo] & SUBSYS_DC)
            {
                SetPropertyValueStringS(GDT_PR_AT_n_PIN_NAME, pinNo, siteNo, pinPairs[ipins.GetPinRec(siteNo, pinNo).GetInstance()].first);
                SetPropertyValueStringS(GDT_PR_AT_n_DC_PIN_NAME, pinNo, siteNo, pinPairs[ipins.GetPinRec(siteNo, pinNo).GetInstance()].second);
                SetPropertyValueBoolS(GDT_PR_AT_n_DIGITAL_RELAY, pinNo, siteNo, false);
                SetPropertyValueBoolS(GDT_PR_AT_n_DC_RELAY, pinNo, siteNo, true);

            }
            else
            {
                SetPropertyValueBoolS(GDT_PR_AT_n_DC_RELAY, pinNo, siteNo, false);
                SetPropertyValueBoolS(GDT_PR_AT_n_DIGITAL_RELAY, pinNo, siteNo, false);
            }
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
//
void MTX_GDT_Instrument::ApplyMatrixSwitchSetup(PinM const &pin)
{
    if (PropertyHasNewValue(GDT_PR_CONNECT_PATH, pin) || PropertyHasNewValue(GDT_PR_AT_n_DIGITAL_PIN_NAME, pin) || PropertyHasNewValue(GDT_PR_AT_n_DC_PIN_NAME, pin))
    {
        PinML pinA(pin);
        int path = GetPropertyValueIntS(GDT_PR_CONNECT_PATH, pin);
        if (path == CONNECT_OFF)
        {
            MATRIX.Disconnect(pinA, true);
        }
        else if (path == CONNECT_DIGITAL_PASS_THROUGH)
        {
            StringS digName = GetPropertyValueStringS(GDT_PR_AT_n_DIGITAL_PIN_NAME, pin);
            PinML pinB(digName);
            MATRIX.Connect(pinA, pinB, false);
        }
        else if (path == CONNECT_DC_PASS_THROUGH)
        {
            StringS dcName = GetPropertyValueStringS(GDT_PR_AT_n_DC_PIN_NAME, pin);
            PinML pinB(dcName);
            MATRIX.Connect(pinA, pinB, false);
        }
    }
}

}
