////////////////////////////////////////////////////////////////////////////////
//  AT1X DIGITAL GDT

#include <cmath>
#include <algorithm>
#include <dev/UTLDigitalSupport.h>
#include <config/phx_at1x/at1xGlobals.h>
#include "at1x_digital_gdt.h"
#include <support_lib/at1x/relay_control/at1xRelayControl.h>

using namespace LTXC;
using namespace Core;
using namespace UTL;
using namespace std;
using namespace LTXC::PHX_AT1x;
using namespace AT1x_RELAY_CONTROL;

////////////////////////////////////////////////////////////////////////////////
// GDT
namespace AT1x_DIGITAL_GDT
{

template<class T>
IntM1D toIntM1D(T from)
{
    int numPins = from.GetSize();
    IntM1D to(numPins);
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        SITE siteNo = siter.GetValue();
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            to[siteNo][pinNo] = from[siteNo][pinNo];
        }
    }
    return to;
}

template<class T>
BoolM1D toBoolM1D(T from)
{
    int numPins = from.GetSize();
    BoolM1D to(numPins);
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        SITE siteNo = siter.GetValue();
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            to[siteNo][pinNo] = from[siteNo][pinNo];
        }
    }
    return to;
}

enum AT1X_DIGITAL_GDT_PR
{
    DIGITAL_GDT_PR_SPECIFIC = DIGITAL_GDT_PR_SPARE_003,
    DIGITAL_GDT_PR_VHYST,

    DIGITAL_GDT_PR_CONNECT_PATH,
    DIGITAL_GDT_PR_LIN_DCL_PATH_SW1,
    DIGITAL_GDT_PR_LIN_DCL_PATH_SW2,
    DIGITAL_GDT_PR_CAN_DIGITAL_SW,
    DIGITAL_GDT_PR_CAN_DCL_PATH_SW,

    DIGITAL_GDT_PR_RLV,
    DIGITAL_GDT_PR_CLV,
    DIGITAL_GDT_PR_LIN_500OHM,
    DIGITAL_GDT_PR_LIN_1ONF,
    DIGITAL_GDT_PR_CAN_45OHM,
    DIGITAL_GDT_PR_CAN_6OOHM,
    DIGITAL_GDT_PR_CAN_1OOPF,

    DIGITAL_GDT_PR_SWITCH_WFMS,
    DIGITAL_GDT_PR_SWITCH_LINDCL,
    DIGITAL_GDT_PR_SWITCH_CANLOADS,
    DIGITAL_GDT_PR_SWITCH_DIGITAL_PASSTHRU,
    DIGITAL_GDT_PR_SWITCH_DC_PASSTHRU,
    DIGITAL_GDT_PR_SWITCH_LEAKAGE,
    DIGITAL_GDT_PR_SWITCH_DISCHARGE,
    DIGITAL_GDT_PR_SWITCH_TD,    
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
//#include "at1x_digital_gdt_debug.h"
#else

////////////////////////////////////////////////////////////////////////////////
//
uint32_t verboseLevel()
{
#if 0
    static char *tmp = getenv("VERBOSE");
    int verboseLevel = 0;
    if (tmp)
    verboseLevel = strtol(tmp, 0, 10);
    return verboseLevel;
#else
    return 0;
#endif
}


////////////////////////////////////////////////////////////////////////////////
//
#define dout if (verboseLevel()>=1) cout
#define derr if (verboseLevel()>=1) cout<<__FILE__ << ":" << __LINE__ << ": error: "
#define dinfo if (verboseLevel()>=1) cout<<__FILE__ << ":" << __LINE__ <<": info: "
#define dwarn if (verboseLevel()>=1) cout<<__FILE__ << ":" << __LINE__ << ": warning: "
#define dname if (verboseLevel()>=1) cout<<__LINE__ <<":" <<__FUNCTION__  << " "

////////////////////////////////////////////////////////////////////////////////
//
#define VERBOSE(text) \
        if (verboseLevel() >=3) \
            printf("%s:%d: info:  %s\n", __FILE__, __LINE__, #text); \
        text;

#endif


////////////////////////////////////////////////////////////////////////////////
//
void DIGITAL_GDT_Instrument::SetEditable(int prop_id, const PinML& pins, const BoolM& state)
{
    SetPropertyEditable(prop_id, state[UTL_SiteInfo::GetFirstActiveSite()]);
}
void DIGITAL_GDT_Instrument::SetEditable(int prop_id, const PinML& pins, const BoolM1D& state)
{
    SetPropertyEditable(prop_id, state[UTL_SiteInfo::GetFirstActiveSite()][0]);
}

void DIGITAL_GDT_Instrument::SetEditable(int prop_id, int pinIdx, int siteNum, bool state)
{
    SetPropertyEditable(prop_id, state);
}

////////////////////////////////////////////////////////////////////////////////
DIGITAL_GDT_Instrument::DIGITAL_GDT_Instrument(UTL_PROPERTY_MANAGER const &propMgr, int hwType) :
        UTL_GDT_INSTRUMENT(DIGITAL_GDT_NAME, hwType), propMgr(propMgr)
{
    /* Intentionally left blank */
    dname << endl;
}

int DIGITAL_GDT_Instrument::Initialize()
{
    dname << endl;

    ///////////////////////////////////////////////////////////////////////////
    // Create and register properties by specifying an ID, name, type,units, flags and optional tool tip and property check flags.
    RegisterProperty(DIGITAL_GDT_PR_DRIVE_MODE, new UTL_GDT_PROPERTY("DriveMode", GDT_PROPERTY_TYPE_ENUM, NO_UNITS, WRITEABLE, "Drive Mode"));
    RegisterProperty(DIGITAL_GDT_PR_VIL, new UTL_GDT_PROPERTY("VIL", GDT_PROPERTY_TYPE_DOUBLE, "V", WRITEABLE, "Voltage Input Low"));
    RegisterProperty(DIGITAL_GDT_PR_VIH, new UTL_GDT_PROPERTY("VIH", GDT_PROPERTY_TYPE_DOUBLE, "V", WRITEABLE, "Voltage Input High"));

    ///////////////////////////////////////////////////////////////////////////
    RegisterProperty(DIGITAL_GDT_PR_LOAD_MODE, new UTL_GDT_PROPERTY("LoadMode", GDT_PROPERTY_TYPE_ENUM, NO_UNITS, WRITEABLE, "Load Mode"));
    RegisterProperty(DIGITAL_GDT_PR_RLV, new UTL_GDT_PROPERTY("RLV", GDT_PROPERTY_TYPE_ENUM, NO_UNITS, WRITEABLE, "RLoad"));
    RegisterProperty(DIGITAL_GDT_PR_CLV, new UTL_GDT_PROPERTY("CLV", GDT_PROPERTY_TYPE_ENUM, NO_UNITS, WRITEABLE, "CLoad"));
    RegisterProperty(DIGITAL_GDT_PR_LIN_500OHM, new UTL_GDT_PROPERTY("LIN_500OHM", GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, !WRITEABLE, "500ohm/1K"));
    RegisterProperty(DIGITAL_GDT_PR_LIN_1ONF, new UTL_GDT_PROPERTY("LIN_1ONF", GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, !WRITEABLE, "1nF/10nF"));

    RegisterProperty(DIGITAL_GDT_PR_CAN_45OHM, new UTL_GDT_PROPERTY("CAN_45OHM", GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, !WRITEABLE, "45ohm"));
    RegisterProperty(DIGITAL_GDT_PR_CAN_6OOHM, new UTL_GDT_PROPERTY("CAN_6OOHM", GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, !WRITEABLE, "60ohm"));
    RegisterProperty(DIGITAL_GDT_PR_CAN_1OOPF, new UTL_GDT_PROPERTY("CAN_1OOPF", GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, !WRITEABLE, "100pF"));

    ///////////////////////////////////////////////////////////////////////////
    RegisterProperty(DIGITAL_GDT_PR_VOL, new UTL_GDT_PROPERTY("VOL", GDT_PROPERTY_TYPE_DOUBLE, "V", WRITEABLE, "Voltage Output Low"));
    RegisterProperty(DIGITAL_GDT_PR_VHYST, new UTL_GDT_PROPERTY("VHYST", GDT_PROPERTY_TYPE_DOUBLE, "V", WRITEABLE, "Hysteresis"));

    ///////////////////////////////////////////////////////////////////////////
    RegisterProperty(DIGITAL_GDT_PR_CONNECT_PATH, new UTL_GDT_PROPERTY("Connect Path", GDT_PROPERTY_TYPE_ENUM, NO_UNITS, WRITEABLE, "Connect Path"));
    RegisterProperty(DIGITAL_GDT_PR_LIN_DCL_PATH_SW1, new UTL_GDT_PROPERTY("LIN_DCL_PATH_SW1", GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, !WRITEABLE, "LIN_DCL_PATH"));
    RegisterProperty(DIGITAL_GDT_PR_LIN_DCL_PATH_SW2, new UTL_GDT_PROPERTY("LIN_DCL_PATH_SW2", GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, !WRITEABLE, "LIN_DCL_PATH"));
    RegisterProperty(DIGITAL_GDT_PR_CAN_DIGITAL_SW, new UTL_GDT_PROPERTY("CAN_DCL_DIGITAL_SW", GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, !WRITEABLE, "CAN_DCL_DIGITAL"));
    RegisterProperty(DIGITAL_GDT_PR_CAN_DCL_PATH_SW, new UTL_GDT_PROPERTY("CAN_DCL_PATH_SW", GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, !WRITEABLE, "CAN_DCL_PATH"));

    RegisterProperty(DIGITAL_GDT_PR_SWITCH_LEAKAGE, new UTL_GDT_PROPERTY("VI", GDT_PROPERTY_TYPE_STRING, NO_UNITS, !WRITEABLE, "VI Connect - VI_TO_DUT, VI_MODE_LOCAL/REMOTE"));
    RegisterProperty(DIGITAL_GDT_PR_SWITCH_DISCHARGE, new UTL_GDT_PROPERTY("DISCHARGE", GDT_PROPERTY_TYPE_STRING, NO_UNITS, !WRITEABLE, "VI Connect - VI_TO_DUT, VI_MODE_DISCHARGE"));
    RegisterProperty(DIGITAL_GDT_PR_SWITCH_WFMS, new UTL_GDT_PROPERTY("TMU", GDT_PROPERTY_TYPE_STRING, NO_UNITS, !WRITEABLE, "TMU Connect - TMU_DIRECT_TO_DUT"));
    RegisterProperty(DIGITAL_GDT_PR_SWITCH_LINDCL, new UTL_GDT_PROPERTY("LIN_DCL", GDT_PROPERTY_TYPE_STRING, NO_UNITS, !WRITEABLE, "DIGITAL.Connect - DIGITAL_LIN_DCL_TO_DUT"));
    RegisterProperty(DIGITAL_GDT_PR_SWITCH_TD, new UTL_GDT_PROPERTY("TRANSIENT_DETECT", GDT_PROPERTY_TYPE_STRING, NO_UNITS, !WRITEABLE, "VI SetTransientLimit, EnableTrasientDetect"));
    RegisterProperty(DIGITAL_GDT_PR_SWITCH_CANLOADS, new UTL_GDT_PROPERTY("CAN_LOAD", GDT_PROPERTY_TYPE_STRING, NO_UNITS, !WRITEABLE, "DIGITAL Connect - DIGITAL_CAN_DCL_TO_DUT"));
    RegisterProperty(DIGITAL_GDT_PR_SWITCH_DIGITAL_PASSTHRU, new UTL_GDT_PROPERTY("DIGITAL", GDT_PROPERTY_TYPE_STRING, NO_UNITS, !WRITEABLE, "MATRIX Connect - AT_#, AT_#_DIGITAL"));
    RegisterProperty(DIGITAL_GDT_PR_SWITCH_DC_PASSTHRU, new UTL_GDT_PROPERTY("DC", GDT_PROPERTY_TYPE_STRING, NO_UNITS, !WRITEABLE, "MATRIX Connect - AT_#, AT_#_DC"));

    ///////////////////////////////////////////////////////////////////////////
    char const xmlFile[] = "at1x_digital_gdt.xml";
    RegisterPanel(DRIVER_NAME, DIGITAL_GDT_PANEL_MAIN, new UTL_GDT_PANEL("AT1x_GDT_DIGITAL_Link", xmlFile, UTL_PHX_BOARD_NAME_AT1x, GetHardwareType()));

    ///////////////////////////////////////////////////////////////////////////
    LoadEnum(DIGITAL_GDT_PR_DRIVE_MODE, 0, "DIGITAL_DRV_MODE_LOW", DIGITAL_DRV_MODE_LOW);
    LoadEnum(DIGITAL_GDT_PR_DRIVE_MODE, 1, "DIGITAL_DRV_MODE_HIGH", DIGITAL_DRV_MODE_HIGH);
    LoadEnum(DIGITAL_GDT_PR_DRIVE_MODE, 2, "DIGITAL_DRV_MODE_OFF", DIGITAL_DRV_MODE_OFF);
    LoadEnum(DIGITAL_GDT_PR_DRIVE_MODE, 3, "DIGITAL_DRV_MODE_ON", DIGITAL_DRV_MODE_ON);

    LoadEnum(DIGITAL_GDT_PR_LOAD_MODE, 0, "DIGITAL_LD_MODE_OFF", DIGITAL_LD_MODE_OFF);
    LoadEnum(DIGITAL_GDT_PR_LOAD_MODE, 1, "DIGITAL_LD_MODE_RLOAD", DIGITAL_LD_MODE_RLOAD);
    LoadEnum(DIGITAL_GDT_PR_LOAD_MODE, 2, "DIGITAL_LD_MODE_CLOAD", DIGITAL_LD_MODE_CLOAD);
    LoadEnum(DIGITAL_GDT_PR_LOAD_MODE, 3, "DIGITAL_LD_MODE_RCLOAD", DIGITAL_LD_MODE_RCLOAD);

    LoadEnum(DIGITAL_GDT_PR_CONNECT_PATH, 0, "DIGITAL_LIN_DCL_TO_DUT", DIGITAL_LIN_DCL_TO_DUT);
    LoadEnum(DIGITAL_GDT_PR_CONNECT_PATH, 1, "DIGITAL_CAN_DCL_TO_DUT", DIGITAL_CAN_DCL_TO_DUT);
    LoadEnum(DIGITAL_GDT_PR_CONNECT_PATH, 2, "CONNECT_OFF", CONNECT_OFF);

    LoadEnum(DIGITAL_GDT_PR_RLV, 0, "45ohm", 0);
    LoadEnum(DIGITAL_GDT_PR_RLV, 1, "60ohm", 1);
    LoadEnum(DIGITAL_GDT_PR_RLV, 2, "500ohm", 2);
    LoadEnum(DIGITAL_GDT_PR_RLV, 3, "1000ohm", 3);
    LoadEnum(DIGITAL_GDT_PR_RLV, 4, "Undefined", 4);

    LoadEnum(DIGITAL_GDT_PR_CLV, 0, "100pF", 0);
    LoadEnum(DIGITAL_GDT_PR_CLV, 1, "1nF", 1);
    LoadEnum(DIGITAL_GDT_PR_CLV, 2, "10nF", 2);
    LoadEnum(DIGITAL_GDT_PR_CLV, 3, "Undefined", 3);

    return 0;
}

void DIGITAL_GDT_Instrument::UpdateSwitchPropetries(PinML const &pins)
{
    dname << endl;
    int numPins = pins.GetNumPins();
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    UnsignedM1D connectedSubsystems(pins.GetNumPins());
    RelayControl::getInstance()->Read(ipins, connectedSubsystems);

    SetPropertyValueIntM1D(DIGITAL_GDT_PR_CONNECT_PATH, pins, GetConnectPath(pins));

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        SITE siteNo = siter.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            int connectStatus = connectedSubsystems[siteNo][pinNo];                      
            
            if (connectStatus & SUBSYS_LIN_DCL)
            {
                SetPropertyValueStringS(DIGITAL_GDT_PR_SWITCH_LINDCL, pinNo, siteNo, "Connected");
            } else {
                SetPropertyValueStringS(DIGITAL_GDT_PR_SWITCH_LINDCL, pinNo, siteNo, "Disconnected");
            }
    
            if (connectStatus & SUBSYS_CAN_DCL)
            {
                SetPropertyValueStringS(DIGITAL_GDT_PR_SWITCH_CANLOADS, pinNo, siteNo, "Connected");
            } else {
                SetPropertyValueStringS(DIGITAL_GDT_PR_SWITCH_CANLOADS, pinNo, siteNo, "Disconnected");
            }
    
            if (connectStatus & SUBSYS_DIGITAL)
            {
                SetPropertyValueStringS(DIGITAL_GDT_PR_SWITCH_DIGITAL_PASSTHRU, pinNo, siteNo, "Connected");
            } else {
                SetPropertyValueStringS(DIGITAL_GDT_PR_SWITCH_DIGITAL_PASSTHRU, pinNo, siteNo, "Disconnected");
            }

            if (connectStatus & SUBSYS_DC)
            {
                SetPropertyValueStringS(DIGITAL_GDT_PR_SWITCH_DC_PASSTHRU, pinNo, siteNo, "Connected");
            } else {
                SetPropertyValueStringS(DIGITAL_GDT_PR_SWITCH_DC_PASSTHRU, pinNo, siteNo, "Disconnected");
            }
            
    
            if (connectStatus & SUBSYS_TRANSIENT)
            { 
                SetPropertyValueStringS(DIGITAL_GDT_PR_SWITCH_TD, pinNo, siteNo, "Connected");
            } else {
                SetPropertyValueStringS(DIGITAL_GDT_PR_SWITCH_TD, pinNo, siteNo, "Disconnected");
            }
    
            if (connectStatus & SUBSYS_DISCHARGE)
            {
                SetPropertyValueStringS(DIGITAL_GDT_PR_SWITCH_DISCHARGE, pinNo, siteNo, "Connected");
            } else {
                SetPropertyValueStringS(DIGITAL_GDT_PR_SWITCH_DISCHARGE, pinNo, siteNo, "Disconnected");
            }
    
            if (connectStatus & SUBSYS_TMU)
            {
                SetPropertyValueStringS(DIGITAL_GDT_PR_SWITCH_WFMS, pinNo, siteNo, "Connected");
            } else {
                SetPropertyValueStringS(DIGITAL_GDT_PR_SWITCH_WFMS, pinNo, siteNo, "Disconnected");
            }
    
            if (connectStatus & SUBSYS_VI)
            {
                SetPropertyValueStringS(DIGITAL_GDT_PR_SWITCH_LEAKAGE, pinNo, siteNo, "Connected");
            } else {
                SetPropertyValueStringS(DIGITAL_GDT_PR_SWITCH_LEAKAGE, pinNo, siteNo, "Disconnected");
            }
        }
    }
}

IntM1D DIGITAL_GDT_Instrument::GetConnectPath(PinML pins)
{
    dname << endl;
    int const numPins(pins.GetNumPins());
    IntM1D value(numPins, CONNECT_OFF);
    ConnectStateM1D linConnectState = DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT);
    ConnectStateM1D canConnectState = DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT);

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        SITE siteNo = siter.GetValue();
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            if (linConnectState[siteNo][pinNo] == CONNECT_ON) value[siteNo][pinNo] = DIGITAL_LIN_DCL_TO_DUT;
            if (canConnectState[siteNo][pinNo] == CONNECT_ON) value[siteNo][pinNo] = DIGITAL_CAN_DCL_TO_DUT;

        }
    }
    return value;
}

BoolM1D DIGITAL_GDT_Instrument::GetLinSwithState(PinML pins)
{
    int const numPins(pins.GetNumPins());
    BoolM1D state(numPins, 0);
    ConnectStateM1D connectState = DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT);

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        SITE siteNo = siter.GetValue();
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            if (connectState[siteNo][pinNo] == CONNECT_ON) state[siteNo][pinNo] = 1;
        }
    }
    return state;
}

BoolM1D DIGITAL_GDT_Instrument::GetDigitalPassThroughtSwithState(PinML pins)
{
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    int const numPins(pins.GetNumPins());
    BoolM1D state(numPins, 0);
    UnsignedM1D connectedSubsystems(pins.GetNumPins());
    RelayControl::getInstance()->Read(ipins, connectedSubsystems);

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        SITE siteNo = siter.GetValue();
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            if (connectedSubsystems[siteNo][pinNo] & SUBSYS_DIGITAL) state[siteNo][pinNo] = 1;
        }
    }
    return state;
}

BoolM1D DIGITAL_GDT_Instrument::GetCanSwithState(PinML pins)
{
    int const numPins(pins.GetNumPins());
    BoolM1D state(numPins, 0);
    ConnectStateM1D connectState = DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT);

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        SITE siteNo = siter.GetValue();
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            if (connectState[siteNo][pinNo] == CONNECT_ON) state[siteNo][pinNo] = 1;
        }
    }
    return state;
}

BoolM1D DIGITAL_GDT_Instrument::GetLin500ohmSwithState(PinML pins)
{
    int const numPins(pins.GetNumPins());
    BoolM1D state = GetPropertyValueBoolM1D(DIGITAL_GDT_PR_LIN_500OHM, pins);
    FloatM1D value = DIGITAL.GetRlv(pins);
    ConnectStateM1D connectState = DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT);

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        SITE siteNo = siter.GetValue();
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            if (connectState[siteNo][pinNo] == CONNECT_ON)
            {
                if (499 <= value[siteNo][pinNo] && value[siteNo][pinNo] <= 501) state[siteNo][pinNo] = 0;
                else state[siteNo][pinNo] = 1;
            }
        }
    }
    return state;
}

BoolM1D DIGITAL_GDT_Instrument::GetLin10nfSwithState(PinML pins)
{
    int const numPins(pins.GetNumPins());
    BoolM1D state = GetPropertyValueBoolM1D(DIGITAL_GDT_PR_LIN_1ONF, pins);
    FloatM1D value = DIGITAL.GetClv(pins);
    ConnectStateM1D connectState = DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT);

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        SITE siteNo = siter.GetValue();
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            if (connectState[siteNo][pinNo] == CONNECT_ON)
            {

                if (9e-9 <= value[siteNo][pinNo] && value[siteNo][pinNo] <= 11e-9) state[siteNo][pinNo] = 1;
                else state[siteNo][pinNo] = 0;
            }
        }
    }
    return state;
}

BoolM1D DIGITAL_GDT_Instrument::GetCan45ohmSwithState(PinML pins)
{
    int const numPins(pins.GetNumPins());
    BoolM1D state = GetPropertyValueBoolM1D(DIGITAL_GDT_PR_CAN_45OHM, pins);
    FloatM1D value = DIGITAL.GetRlv(pins);
    DigitalLoadModeM1D loadMode = DIGITAL.GetLoadMode(pins);
    ConnectStateM1D connectState = DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT);
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        SITE siteNo = siter.GetValue();
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            if (connectState[siteNo][pinNo] == CONNECT_ON)
            {
                if (loadMode[siteNo][pinNo] == DIGITAL_LD_MODE_RLOAD || loadMode[siteNo][pinNo] == DIGITAL_LD_MODE_RCLOAD)
                {
                    if (44 <= value[siteNo][pinNo] && value[siteNo][pinNo] <= 46) state[siteNo][pinNo] = 1;
                    else state[siteNo][pinNo] = 0;
                }
                else state[siteNo][pinNo] = 0;
            }
        }
    }
    return state;
}

BoolM1D DIGITAL_GDT_Instrument::GetCan60ohmSwithState(PinML pins)
{
    int const numPins(pins.GetNumPins());
    BoolM1D state = GetPropertyValueBoolM1D(DIGITAL_GDT_PR_CAN_6OOHM, pins);
    BoolM1D state45 = GetPropertyValueBoolM1D(DIGITAL_GDT_PR_CAN_45OHM, pins);
    FloatM1D value = DIGITAL.GetRlv(pins);
    DigitalLoadModeM1D loadMode = DIGITAL.GetLoadMode(pins);
    ConnectStateM1D connectState = DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT);
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        SITE siteNo = siter.GetValue();
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            if (connectState[siteNo][pinNo] == CONNECT_ON)
            {
                if (loadMode[siteNo][pinNo] == DIGITAL_LD_MODE_RLOAD || loadMode[siteNo][pinNo] == DIGITAL_LD_MODE_RCLOAD)
                {
                    if (59 <= value[siteNo][pinNo] && value[siteNo][pinNo] <= 61) state[siteNo][pinNo] = 1;
                    else state[siteNo][pinNo] = 0;
                }
                else  state[siteNo][pinNo] = 0;
            }
            else if (state45[siteNo][pinNo]) state[siteNo][pinNo] = 0;
        }
    }
    return state;
}

BoolM1D DIGITAL_GDT_Instrument::GetCan100pfSwithState(PinML pins)
{
    int const numPins(pins.GetNumPins());
    BoolM1D state = GetPropertyValueBoolM1D(DIGITAL_GDT_PR_CAN_1OOPF, pins);
    DigitalLoadModeM1D loadMode = DIGITAL.GetLoadMode(pins);
    ConnectStateM1D connectState = DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT);
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        SITE siteNo = siter.GetValue();
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            if (connectState[siteNo][pinNo] == CONNECT_ON)
            {
                if (loadMode[siteNo][pinNo] == DIGITAL_LD_MODE_CLOAD || loadMode[siteNo][pinNo] == DIGITAL_LD_MODE_RCLOAD)
                {
                    state[siteNo][pinNo] = 1;
                }
                else state[siteNo][pinNo] = 0;
            }
        }
    }
    return state;
}

FloatM1D DIGITAL_GDT_Instrument::mkRlv(PinML pins)
{
    int const numPins(pins.GetNumPins());
    FloatM1D result(numPins, 0);
    IntM1D value = GetPropertyValueIntM1D(DIGITAL_GDT_PR_RLV, pins);
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        SITE siteNo = siter.GetValue();
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            switch (value[siteNo][pinNo])
            {
                case 0:
                    result[siteNo][pinNo] = 45;
                    break;
                case 1:
                    result[siteNo][pinNo] = 60;
                    break;
                case 2:
                    result[siteNo][pinNo] = 500;
                    break;
                case 3:
                    result[siteNo][pinNo] = 1000;
                    break;
            }
        }
    }
    return result;
}

FloatM1D DIGITAL_GDT_Instrument::mkClv(PinML pins)
{
    int const numPins(pins.GetNumPins());
    FloatM1D result(numPins, 0);
    IntM1D value = GetPropertyValueIntM1D(DIGITAL_GDT_PR_CLV, pins);
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        SITE siteNo = siter.GetValue();
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            switch (value[siteNo][pinNo])
            {
                case 0:
                    result[siteNo][pinNo] = 100e-12;
                    break;
                case 1:
                    result[siteNo][pinNo] = 1e-9;
                    break;
                case 2:
                    result[siteNo][pinNo] = 10e-9;
                    break;
            }
        }
    }
    return result;
}

IntM1D DIGITAL_GDT_Instrument::GetRlv(PinML pins)
{
    int const numPins(pins.GetNumPins());
    IntM1D result(numPins, 4);
    FloatM1D value = DIGITAL.GetRlv(pins);
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        SITE siteNo = siter.GetValue();
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            if (fabs(value[siteNo][pinNo] - 45) < 1) result[siteNo][pinNo] = 0;
            if (fabs(value[siteNo][pinNo] - 60) < 1) result[siteNo][pinNo] = 1;
            if (fabs(value[siteNo][pinNo] - 500) < 1) result[siteNo][pinNo] = 2;
            if (fabs(value[siteNo][pinNo] - 1000) < 1) result[siteNo][pinNo] = 3;
        }
    }
    return result;
}

IntM1D DIGITAL_GDT_Instrument::GetClv(PinML pins)
{
    int const numPins(pins.GetNumPins());
    IntM1D result(numPins, 3);
    FloatM1D value = DIGITAL.GetClv(pins);
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        SITE siteNo = siter.GetValue();
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            if (fabs(value[siteNo][pinNo] - 100e-12) < 10e-12) result[siteNo][pinNo] = 0;
            if (fabs(value[siteNo][pinNo] - 1e-9) < 1e-10) result[siteNo][pinNo] = 1;
            if (fabs(value[siteNo][pinNo] - 10e-9) < 1e-9) result[siteNo][pinNo] = 2;
        }
    }
    return result;
}

void DIGITAL_GDT_Instrument::SetEditMode(int mode)
{
    SetPropertyEditable(DIGITAL_GDT_PR_LIN_500OHM, mode);
    SetPropertyEditable(DIGITAL_GDT_PR_LIN_1ONF, mode);
    SetPropertyEditable(DIGITAL_GDT_PR_CAN_45OHM, mode);
    SetPropertyEditable(DIGITAL_GDT_PR_CAN_6OOHM, mode);
    SetPropertyEditable(DIGITAL_GDT_PR_CAN_1OOPF, mode);
    SetPropertyEditable(DIGITAL_GDT_PR_LIN_DCL_PATH_SW1, mode);
    SetPropertyEditable(DIGITAL_GDT_PR_LIN_DCL_PATH_SW2, mode);
    SetPropertyEditable(DIGITAL_GDT_PR_CAN_DCL_PATH_SW, mode);
}

////////////////////////////////////////////////////////////////////////////////
//
void DIGITAL_GDT_Instrument::GetProperties(PinML const &pins)
{
    dname << endl;
    int const numPins(pins.GetNumPins());

    SetPropertyValueFloatM1D(DIGITAL_GDT_PR_VIH, pins, UTL::DIGITAL.GetVih(pins));
    SetPropertyValueFloatM1D(DIGITAL_GDT_PR_VIL, pins, UTL::DIGITAL.GetVil(pins));
    SetPropertyValueFloatM1D(DIGITAL_GDT_PR_VOL, pins, UTL::DIGITAL.GetVol(pins));
    SetPropertyValueFloatM1D(DIGITAL_GDT_PR_VHYST, pins, UTL::DIGITAL.GetVolHysteresis(pins));

    SetPropertyValueIntM1D(DIGITAL_GDT_PR_RLV, pins, GetRlv(pins));
    SetPropertyValueIntM1D(DIGITAL_GDT_PR_CLV, pins, GetClv(pins));

    SetPropertyValueIntM1D(DIGITAL_GDT_PR_CONNECT_PATH, pins, GetConnectPath(pins));

    SetPropertyValueBoolM1D(DIGITAL_GDT_PR_LIN_DCL_PATH_SW1, pins, GetLinSwithState(pins));
    SetPropertyValueBoolM1D(DIGITAL_GDT_PR_LIN_DCL_PATH_SW2, pins, GetLinSwithState(pins));
    SetPropertyValueBoolM1D(DIGITAL_GDT_PR_CAN_DIGITAL_SW, pins, GetDigitalPassThroughtSwithState(pins));
    SetPropertyValueBoolM1D(DIGITAL_GDT_PR_CAN_DCL_PATH_SW, pins, GetCanSwithState(pins));

    SetPropertyValueIntM1D(DIGITAL_GDT_PR_DRIVE_MODE, pins, toIntM1D(UTL::DIGITAL.GetDriveMode(pins)));
    SetPropertyValueIntM1D(DIGITAL_GDT_PR_LOAD_MODE, pins, toIntM1D(UTL::DIGITAL.GetLoadMode(pins)));

    SetPropertyValueBoolM1D(DIGITAL_GDT_PR_LIN_500OHM, pins, GetLin500ohmSwithState(pins));
    SetPropertyValueBoolM1D(DIGITAL_GDT_PR_LIN_1ONF, pins, GetLin10nfSwithState(pins));

    SetPropertyValueBoolM1D(DIGITAL_GDT_PR_CAN_45OHM, pins, GetCan45ohmSwithState(pins));
    SetPropertyValueBoolM1D(DIGITAL_GDT_PR_CAN_6OOHM, pins, GetCan60ohmSwithState(pins));
    SetPropertyValueBoolM1D(DIGITAL_GDT_PR_CAN_1OOPF, pins, GetCan100pfSwithState(pins));
    UpdateSwitchPropetries(pins);
}

////////////////////////////////////////////////////////////////////////////////
//
void DIGITAL_GDT_Instrument::CheckProperties(PinM const &pin)
{
    dname << endl;
}


////////////////////////////////////////////////////////////////////////////////
//
void DIGITAL_GDT_Instrument::ApplyProperties(PinM const &pin)
{
    dname << endl;

    ///////////////////////////////////////////////////////////////////////////
    if (PropertyHasNewValue(DIGITAL_GDT_PR_LIN_500OHM, pin))
    {    
        if (DIGITAL.GetConnectState(pin, DIGITAL_LIN_DCL_TO_DUT) == CONNECT_ON)
        {
            if (GetPropertyValueBoolS(DIGITAL_GDT_PR_LIN_500OHM, pin) == 0) DIGITAL.SetRlv(pin, 500);
            else DIGITAL.SetRlv(pin, 1000);
        }
    }

    ///////////////////////////////////////////////////////////////////////////
    if (PropertyHasNewValue(DIGITAL_GDT_PR_LIN_1ONF, pin))
    {
        if (DIGITAL.GetConnectState(pin, DIGITAL_LIN_DCL_TO_DUT) == CONNECT_ON)
        {
            if (GetPropertyValueBoolS(DIGITAL_GDT_PR_LIN_1ONF, pin) == 0) DIGITAL.SetClv(pin, 1e-9);
            else DIGITAL.SetClv(pin, 10e-9);
        }
    }

    ///////////////////////////////////////////////////////////////////////////
    if (PropertyHasNewValue(DIGITAL_GDT_PR_CAN_45OHM, pin))
    {
        if (DIGITAL.GetConnectState(pin, DIGITAL_CAN_DCL_TO_DUT) != CONNECT_ON)
        {
            SetPropertyValueBoolM(DIGITAL_GDT_PR_CAN_6OOHM, pin, 0);
        }
        else
        {
            bool state = GetPropertyValueBoolS(DIGITAL_GDT_PR_CAN_45OHM, pin);

            switch (DIGITAL.GetLoadMode(pin)[*ActiveSites.Begin()])
            {
                case DIGITAL_LD_MODE_OFF:
                    if (state)
                    {
                        DIGITAL.SetRlv(pin, 45);
                        DIGITAL.SetLoadMode(pin, DIGITAL_LD_MODE_RLOAD);
                    }
                    else
                    {
                    }
                    break;

                case DIGITAL_LD_MODE_RLOAD:
                    if (state)
                    {
                        DIGITAL.SetRlv(pin, 45);
                        DIGITAL.SetLoadMode(pin, DIGITAL_LD_MODE_RLOAD);
                    }
                    else
                    {
                        DIGITAL.SetLoadMode(pin, DIGITAL_LD_MODE_OFF);
                    }
                    break;

                case DIGITAL_LD_MODE_CLOAD:
                    if (state)
                    {
                        DIGITAL.SetRlv(pin, 45);
                        DIGITAL.SetLoadMode(pin, DIGITAL_LD_MODE_RCLOAD);
                    }
                    else
                    {
                    }
                    break;

                case DIGITAL_LD_MODE_RCLOAD:
                    if (state)
                    {
                        DIGITAL.SetRlv(pin, 45);
                    }
                    else
                    {
                        DIGITAL.SetLoadMode(pin, DIGITAL_LD_MODE_CLOAD);
                    }
                    break;
            }
        }

    }

    ///////////////////////////////////////////////////////////////////////////
    if (PropertyHasNewValue(DIGITAL_GDT_PR_CAN_6OOHM, pin))
    {
        if (DIGITAL.GetConnectState(pin, DIGITAL_CAN_DCL_TO_DUT) != CONNECT_ON)
        {
            SetPropertyValueBoolM(DIGITAL_GDT_PR_CAN_45OHM, pin, 0);
        }
        else
        {
            bool state = GetPropertyValueBoolS(DIGITAL_GDT_PR_CAN_6OOHM, pin);

            switch (DIGITAL.GetLoadMode(pin)[*ActiveSites.Begin()])
            {
                case DIGITAL_LD_MODE_OFF:
                    if (state)
                    {
                        DIGITAL.SetRlv(pin, 60);
                        DIGITAL.SetLoadMode(pin, DIGITAL_LD_MODE_RLOAD);
                    }
                    else
                    {
                    }
                    break;

                case DIGITAL_LD_MODE_RLOAD:
                    if (state)
                    {
                        DIGITAL.SetRlv(pin, 60);
                        DIGITAL.SetLoadMode(pin, DIGITAL_LD_MODE_RLOAD);
                    }
                    else
                    {
                        DIGITAL.SetLoadMode(pin, DIGITAL_LD_MODE_OFF);
                    }
                    break;

                case DIGITAL_LD_MODE_CLOAD:
                    if (state)
                    {
                        DIGITAL.SetRlv(pin, 60);
                        DIGITAL.SetLoadMode(pin, DIGITAL_LD_MODE_RCLOAD);
                    }
                    else
                    {
                    }
                    break;

                case DIGITAL_LD_MODE_RCLOAD:
                    if (state)
                    {
                        DIGITAL.SetRlv(pin, 60);
                    }
                    else
                    {
                        DIGITAL.SetLoadMode(pin, DIGITAL_LD_MODE_CLOAD);
                    }
                    break;
            }
        }
    }

    ///////////////////////////////////////////////////////////////////////////
    if (PropertyHasNewValue(DIGITAL_GDT_PR_CAN_1OOPF, pin))
    {
        if (DIGITAL.GetConnectState(pin, DIGITAL_CAN_DCL_TO_DUT) != CONNECT_ON)
        {
        }
        else
        {
            bool state = GetPropertyValueBoolS(DIGITAL_GDT_PR_CAN_1OOPF, pin);

            switch (DIGITAL.GetLoadMode(pin)[*ActiveSites.Begin()])
            {
                case DIGITAL_LD_MODE_OFF:
                    if (state)
                    {
                        DIGITAL.SetClv(pin, 100e-12);
                        DIGITAL.SetLoadMode(pin, DIGITAL_LD_MODE_CLOAD);
                    }
                    else
                    {
                    }
                    break;

                case DIGITAL_LD_MODE_RLOAD:
                    if (state)
                    {
                        DIGITAL.SetClv(pin, 100e-12);
                        DIGITAL.SetLoadMode(pin, DIGITAL_LD_MODE_RCLOAD);
                    }
                    else
                    {
                    }
                    break;

                case DIGITAL_LD_MODE_CLOAD:
                    if (state)
                    {
                        DIGITAL.SetClv(pin, 100e-12);
                    }
                    else
                    {
                        DIGITAL.SetLoadMode(pin, DIGITAL_LD_MODE_OFF);
                    }
                    break;

                case DIGITAL_LD_MODE_RCLOAD:
                    if (state)
                    {
                        DIGITAL.SetClv(pin, 100e-12);
                    }
                    else
                    {
                        DIGITAL.SetLoadMode(pin, DIGITAL_LD_MODE_RLOAD);
                    }
                    break;
            }
        }
    }

    ///////////////////////////////////////////////////////////////////////////
    if (PropertyHasNewValue(DIGITAL_GDT_PR_LIN_DCL_PATH_SW1, pin))
    {
        bool state = GetPropertyValueBoolS(DIGITAL_GDT_PR_LIN_DCL_PATH_SW1, pin);
        if (DIGITAL.GetConnectState(pin, DIGITAL_LIN_DCL_TO_DUT) == CONNECT_ON)
        {
            if (!state) DIGITAL.Disconnect(pin, DIGITAL_LIN_DCL_TO_DUT);
        }
        else if (DIGITAL.GetConnectState(pin, DIGITAL_CAN_DCL_TO_DUT) == CONNECT_OFF)
        {
            if (state)
            {
                if (GetPropertyValueBoolS(DIGITAL_GDT_PR_LIN_500OHM, pin)) DIGITAL.SetRlv(pin, 1000);
                else DIGITAL.SetRlv(pin, 500);
                if (GetPropertyValueBoolS(DIGITAL_GDT_PR_LIN_1ONF, pin)) DIGITAL.SetClv(pin, 10e-9);
                else DIGITAL.SetClv(pin, 1e-9);
                DIGITAL.SetLoadMode(pin, DIGITAL_LD_MODE_RCLOAD);
                DIGITAL.Connect(pin, DIGITAL_LIN_DCL_TO_DUT);
            }
        }
        else if (state) DIGITAL.Connect(pin, DIGITAL_LIN_DCL_TO_DUT);
    }

    ///////////////////////////////////////////////////////////////////////////
    if (PropertyHasNewValue(DIGITAL_GDT_PR_LIN_DCL_PATH_SW2, pin))
    {
        bool state = GetPropertyValueBoolS(DIGITAL_GDT_PR_LIN_DCL_PATH_SW2, pin);
        if (DIGITAL.GetConnectState(pin, DIGITAL_LIN_DCL_TO_DUT) == CONNECT_ON)
        {
            if (!state) DIGITAL.Disconnect(pin, DIGITAL_LIN_DCL_TO_DUT);
        }
        else if (DIGITAL.GetConnectState(pin, DIGITAL_CAN_DCL_TO_DUT) == CONNECT_OFF)
        {
            if (state)
            {
                if (GetPropertyValueBoolS(DIGITAL_GDT_PR_LIN_500OHM, pin)) DIGITAL.SetRlv(pin, 1000);
                else DIGITAL.SetRlv(pin, 500);
                if (GetPropertyValueBoolS(DIGITAL_GDT_PR_LIN_1ONF, pin)) DIGITAL.SetClv(pin, 10e-9);
                else DIGITAL.SetClv(pin, 1e-9);
                DIGITAL.SetLoadMode(pin, DIGITAL_LD_MODE_RCLOAD);
                DIGITAL.Connect(pin, DIGITAL_LIN_DCL_TO_DUT);
            }
        }
        else if (state) DIGITAL.Connect(pin, DIGITAL_LIN_DCL_TO_DUT);
    }

    ///////////////////////////////////////////////////////////////////////////
    if (PropertyHasNewValue(DIGITAL_GDT_PR_CAN_DCL_PATH_SW, pin))
    {
        bool state = GetPropertyValueBoolS(DIGITAL_GDT_PR_CAN_DCL_PATH_SW, pin);
        if (DIGITAL.GetConnectState(pin, DIGITAL_CAN_DCL_TO_DUT) == CONNECT_ON)
        {
            if (!state) DIGITAL.Disconnect(pin, DIGITAL_CAN_DCL_TO_DUT);
        }
        else if (DIGITAL.GetConnectState(pin, DIGITAL_LIN_DCL_TO_DUT) == CONNECT_OFF)
        {
            if (state)
            {

                if (GetPropertyValueBoolS(DIGITAL_GDT_PR_CAN_45OHM, pin)) DIGITAL.SetRlv(pin, 45);
                else if (GetPropertyValueBoolS(DIGITAL_GDT_PR_CAN_6OOHM, pin)) DIGITAL.SetRlv(pin, 60);
                else DIGITAL.SetRlv(pin, 45);

                if (GetPropertyValueBoolS(DIGITAL_GDT_PR_CAN_1OOPF, pin)) DIGITAL.SetClv(pin, 100e-12);
                else DIGITAL.SetClv(pin, 100e-12);

                if (GetPropertyValueBoolS(DIGITAL_GDT_PR_CAN_45OHM, pin) || GetPropertyValueBoolS(DIGITAL_GDT_PR_CAN_6OOHM, pin))
                {
                    if (GetPropertyValueBoolS(DIGITAL_GDT_PR_CAN_1OOPF, pin)) DIGITAL.SetLoadMode(pin, DIGITAL_LD_MODE_RCLOAD);
                    else DIGITAL.SetLoadMode(pin, DIGITAL_LD_MODE_RLOAD);
                }
                else
                {
                    if (GetPropertyValueBoolS(DIGITAL_GDT_PR_CAN_1OOPF, pin)) DIGITAL.SetLoadMode(pin, DIGITAL_LD_MODE_CLOAD);
                    else DIGITAL.SetLoadMode(pin, DIGITAL_LD_MODE_OFF);

                }

                DIGITAL.SetDriveMode(pin, DIGITAL_DRV_MODE_ON);
                DIGITAL.Connect(pin, DIGITAL_CAN_DCL_TO_DUT);
            }
        }
        else if (state) DIGITAL.Connect(pin, DIGITAL_CAN_DCL_TO_DUT);
    }

    ///////////////////////////////////////////////////////////////////////////
    if (PropertyHasNewValue(DIGITAL_GDT_PR_DRIVE_MODE, pin))
    {
        DIGITAL.SetDriveMode(pin, (DIGITAL_DRV_MODE) GetPropertyValueIntS(DIGITAL_GDT_PR_DRIVE_MODE, pin));
    }

    ///////////////////////////////////////////////////////////////////////////
    if (PropertyHasNewValue(DIGITAL_GDT_PR_LOAD_MODE, pin))
    {
        DIGITAL.SetLoadMode(pin, (DIGITAL_LOAD_MODE) GetPropertyValueIntS(DIGITAL_GDT_PR_LOAD_MODE, pin));
    }

    ///////////////////////////////////////////////////////////////////////////
    if (PropertyHasNewValue(DIGITAL_GDT_PR_RLV, pin))
    {
        DIGITAL.SetRlv(pin, mkRlv(pin));
    }

    ///////////////////////////////////////////////////////////////////////////
    if (PropertyHasNewValue(DIGITAL_GDT_PR_CLV, pin))
    {
        DIGITAL.SetClv(pin, mkClv(pin));
    }

    ///////////////////////////////////////////////////////////////////////////
    if (PropertyHasNewValue(DIGITAL_GDT_PR_VIH, pin))
    {
        double vih = GetPropertyValueFloatS(DIGITAL_GDT_PR_VIH, pin);
        if (fabs(vih - 32e-15) > 1e-18) DIGITAL.SetVih(pin, vih);
        else SetEditMode(1);
    }

    ///////////////////////////////////////////////////////////////////////////
    if (PropertyHasNewValue(DIGITAL_GDT_PR_VIL, pin))
    {
        double vil = GetPropertyValueFloatS(DIGITAL_GDT_PR_VIL, pin);
        if (fabs(vil - 32e-15) > 1e-18) DIGITAL.SetVil(pin, vil);
        else SetEditMode(0);
    }

    ///////////////////////////////////////////////////////////////////////////
    if (PropertyHasNewValue(DIGITAL_GDT_PR_VOL, pin) || PropertyHasNewValue(DIGITAL_GDT_PR_VHYST, pin))
    {
        DIGITAL.SetVol(pin, FloatM(GetPropertyValueFloatS(DIGITAL_GDT_PR_VOL, pin)), FloatM(GetPropertyValueFloatS(DIGITAL_GDT_PR_VHYST, pin)));
    }

    ///////////////////////////////////////////////////////////////////////////
    if (PropertyHasNewValue(DIGITAL_GDT_PR_CONNECT_PATH, pin))
    {
        int connectPath = GetPropertyValueIntS(DIGITAL_GDT_PR_CONNECT_PATH, pin);
        switch (connectPath)
        {
            case CONNECT_OFF:
                if (DIGITAL.GetConnectState(pin, DIGITAL_LIN_DCL_TO_DUT) != CONNECT_OFF)
                {
                    DIGITAL.Disconnect(pin, DIGITAL_LIN_DCL_TO_DUT);
                }

                if (DIGITAL.GetConnectState(pin, DIGITAL_CAN_DCL_TO_DUT) != CONNECT_OFF)
                {
                    DIGITAL.Disconnect(pin, DIGITAL_CAN_DCL_TO_DUT);
                }
                break;

            case DIGITAL_LIN_DCL_TO_DUT:
                DIGITAL.Connect(pin, DIGITAL_LIN_DCL_TO_DUT);
                break;

            case DIGITAL_CAN_DCL_TO_DUT:
                DIGITAL.Connect(pin, DIGITAL_CAN_DCL_TO_DUT);
                break;
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
//
void DIGITAL_GDT_Instrument::DoOperation(PinML const &pins, int operation)
{
    dname << endl;
#if 0
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    int numPins = pins.GetNumPins();
    switch (operation)
    {
        default:
        break;
    }
#endif
}

}
