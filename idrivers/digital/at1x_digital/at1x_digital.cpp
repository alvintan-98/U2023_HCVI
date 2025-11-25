// *****************************************************************************
// AT1x_digital_properties.cpp
// This is the physical driver connect syntax of the AT1x digital.
// *****************************************************************************
#include "at1x_digital_properties.h"
#include <config/phx_at1x/at1xGlobals.h>
#include <target_name.h>
#include <core/testerbus/manager/TesterBusIf.h>
#include <core/testerbus/manager/ThreadInfo.h>

#include <support_lib/at1x/relay_control/at1xRelayControl.h>
#include "at1x_digital_gdt.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiStatusPoolerSupport.h"    // for statuspoller

using namespace LTXC;
using namespace Core;
using namespace UTL;
using namespace std;
using namespace LTXC::Cosmos;
using namespace LTXC::PHX_AT1x;
using namespace LTXC::PHX_AT1x::SEG1::CHEZ;
using namespace AT1x_RELAY_CONTROL;

namespace
{
char const DRIVER_NAME[] = "at1x_digital";

UTL_DELAY_MANAGER *delayMgr = UTL_DELAY_MANAGER::GetDelayManager();
UTL_PROPERTY_MANAGER *propMgr;
UTL_DRIVER *driverInstance;
const int AT1x_US_TIMEOUT(0.5e6); // 0.5s

//  AT1x is a plug-in driver.  It is loaded by our instrument ConfigDriver.
//  This eliminates the "extern C get_<>_driver_instance() method.

//  AT1x is a plugin idriver.  It is loaded by our instrument ConfigDriver.
//  This eliminates the "extern C get_<>_driver_instance() method.
class Factory: public UTL_DRIVER_MANAGER::PluginFactory<AT1x_DIGITAL_DRIVER>
{
public:
    Factory();
    ~Factory();
};

Factory::Factory() :
        UTL_DRIVER_MANAGER::PluginFactory<AT1x_DIGITAL_DRIVER>(DRIVER_NAME)
{
}

Factory::~Factory()
{
    /* Intentionally left blank */
}

Factory myFac;  // Our load-time instantiator.

}

namespace AT1x_DIGITAL {

// ******************************************************************************
// **********   Variables
// ******************************************************************************
enum RLOAD_VALUE {
    INVALID_RLOAD = -1,
    RLOAD_45_OHM,
    RLOAD_60_OHM,
    RLOAD_500_OHM,
    RLOAD_1K_OHM
};

enum CLOAD_VALUE {
    INVALID_CLOAD = -1,
    CLOAD_100pF_Enum,
    CLOAD_1nF_Enum,
    CLOAD_10nF_Enum
};

const double RLOAD_ZERO  =  0.0;
const double RLOAD_45    =  45.0;
const double RLOAD_60    =  60.0;
const double RLOAD_500   =  500;
const double RLOAD_1K    =  1000.0;

// This array need to match with previous define enum RLOAD_VALUE ordering
static const double RLoadArray[] = {RLOAD_45, RLOAD_60, RLOAD_500, RLOAD_1K};

const double CLOAD_ZERO  =  0.0;
const double CLOAD_100pF =  100e-12;
const double CLOAD_1nF   =  1e-9;
const double CLOAD_10nF  =  10e-9;

// This array need to match with previous define enum CLOAD_VALUE ordering
static const double CLoadArray[] = {CLOAD_100pF, CLOAD_1nF, CLOAD_10nF};

const double MIN_LEVEL   =  0.0;
const double MAX_LEVEL   =  28.0;

const int DIGITAL_CONNECT_OFF = -1;  // not LIN or CAN

map<int, const char*> rLoad2string = { { RLOAD_45_OHM, "45 Ohm" }, { RLOAD_60_OHM, "60 Ohm" }, { RLOAD_500_OHM, "500 Ohm" }, { RLOAD_1K_OHM, "1000 Ohm" } };
map<int, const char*> cLoad2string = { { CLOAD_100pF_Enum, "100 pF" }, { CLOAD_1nF_Enum, "1 nF" }, { CLOAD_10nF_Enum, "10 nF" } };

// ******************************************************************************
// **********   Properties Pointer Declaration
// ******************************************************************************

PR_RLOAD         *prRLoad;
PR_CLOAD         *prCLoad;
PR_CONNECT_PATH  *prConnectPath;
PR_INITIALIZE    *prInit;
PR_CONNECT_SETUP *prConnectSetup;
PR_VIH           *prVih;
PR_VIL           *prVil;
PR_VOH           *prVoh;
PR_VOL           *prVol;
PR_IOH           *prIoh;
PR_IOL           *prIol;
PR_VCH           *prVch;
PR_VCL           *prVcl;
PR_VREF          *prVref;
PR_IOHR          *prIohr;
PR_IOLR          *prIolr;
PR_RLV           *prRlv;
PR_CLV           *prClv;
PR_VOH_HYS       *prVohHys;
PR_VOL_HYS       *prVolHys;
PR_DRIVEMODE     *prDriveMode;
PR_LOADMODE      *prLoadMode;
PR_LIN_CONNECT_STATE *prLinConnectState;
PR_CAN_CONNECT_STATE *prCanConnectState;
PR_EXEC_LEVELS   *prExecLevel;

// ******************************************************************************
// **********   Acceserries functions
// ******************************************************************************
////////////////////////////////////////////////////////////////////////////////
//
string mkPinListPerValue(const utl_IPinML& pins, FloatM1D values, const char* unit = "")
{
    map<double, set<string>> errorList;
    uint32_t maxLines = 5;

    for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
    {
        SITE siteNo = piter->GetSite();
        StringS pinName = piter->GetPinName();
        uint32_t pinIndex = piter->GetPinIndex();
        errorList[values[pinIndex][siteNo]].insert((string) piter->GetPinName());
    }

    stringstream s;

    uint32_t numLines = min(maxLines, (uint32_t) errorList.size());
    uint32_t lineNo = 1;

    for (map<double, set<string>>::const_iterator it = errorList.begin(); it != errorList.end(); ++it)
    {
        const double value = it->first;
        const set<string>& pins = it->second;
        size_t numPins = pins.size();
        uint32_t numRemainingPins = numPins;
        s << "  " << value << unit << " is requested for pins: ";

        for (set<string>::const_iterator it = pins.begin(); it != pins.end(); ++it)
        {
            s << *it;
            numRemainingPins -= 1;
            if (numRemainingPins == 1)
            {
                if (numPins == 2) s << " and ";
                else s << ", and ";
            }
            else if (numRemainingPins > 1) s << ", ";
        }
        if (lineNo < numLines) s << ";" << endl;
        if (lineNo == numLines) s << ".";
        lineNo++;
    }

    return s.str();
}

const char* getConnectPathString(const int path)
{
    if (path == DIGITAL_CAN_DCL_TO_DUT)
        return "DIGITAL_CAN_DCL_TO_DUT";
    else if (path == DIGITAL_LIN_DCL_TO_DUT)
        return "DIGITAL_LIN_DCL_TO_DUT";
    else
        return "Not connected";
}

const char* getDriveModeStr(const DIGITAL_DRV_MODE mode)
{
    switch (mode) {
        case DIGITAL_DRV_MODE_OFF:  return "DIGITAL_DRV_MODE_OFF";
        case DIGITAL_DRV_MODE_ON:   return "DIGITAL_DRV_MODE_ON";
        case DIGITAL_DRV_MODE_HIGH: return "DIGITAL_DRV_MODE_HIGH";
        case DIGITAL_DRV_MODE_LOW:  return "DIGITAL_DRV_MODE_LOW";
        default: break;
    }
    return "INVALID";
}

const char* getLoadModeStr(const DIGITAL_LOAD_MODE mode)
{
    switch (mode) {
        case DIGITAL_LD_MODE_OFF:    return "DIGITAL_LD_MODE_OFF";
        case DIGITAL_LD_MODE_RLOAD:  return "DIGITAL_LD_MODE_RLOAD";
        case DIGITAL_LD_MODE_CLOAD:  return "DIGITAL_LD_MODE_CLOAD";
        case DIGITAL_LD_MODE_RCLOAD: return "DIGITAL_LD_MODE_RCLOAD";
        default: break;
    }
    return "INVALID";
}

unsigned int encodeDAC(double dac_value, double dac_lsb) {
    return (round(dac_value / dac_lsb));
}

bool isValid(double val, double validVal, double eps)
{
    if (fabs(validVal - val) > eps)
        return false;
    return true;
}

bool validRLoad(int path, int value)
{
    bool status = false;  // invalid
    if (path == DIGITAL_CONNECT_OFF)
    {
        if ( (value == RLOAD_45_OHM) || (value == RLOAD_60_OHM) || (value == RLOAD_500_OHM) || (value == RLOAD_1K_OHM) )
            status = true;
    }
    else if (path == DIGITAL_LIN_DCL_TO_DUT)
    {
        if ((value == RLOAD_500_OHM) || (value == RLOAD_1K_OHM))
            status = true;
    }
    else if (path == DIGITAL_CAN_DCL_TO_DUT) {
        if ((value == RLOAD_45_OHM) || (value == RLOAD_60_OHM))
            status = true;
    }
    return status;
}


bool validRlvReturnRLoad(int path, const double value, int& retValue)
{
    bool status = true; // valid
    if (path == DIGITAL_CONNECT_OFF)
    {
        if (isValid(value, RLOAD_45, 1.0))
            retValue = RLOAD_45_OHM;
        else if (isValid(value, RLOAD_60, 1.0))
            retValue = RLOAD_60_OHM;
        else if (isValid(value, RLOAD_500, 1.0))
            retValue = RLOAD_500_OHM;
        else if (isValid(value, RLOAD_1K, 1.0))
            retValue = RLOAD_1K_OHM;
        else
            status = false;
    }
    else if (path == DIGITAL_LIN_DCL_TO_DUT)
    {
        if (isValid(value, RLOAD_500, 1.0))
            retValue = RLOAD_500_OHM;
        else if (isValid(value, RLOAD_1K, 1.0))
            retValue = RLOAD_1K_OHM;
        else
            status = false;
    }
    else if (path == DIGITAL_CAN_DCL_TO_DUT)
    {
        if (isValid(value, RLOAD_45, 1.0))
            retValue = RLOAD_45_OHM;
        else if (isValid(value, RLOAD_60, 1.0))
            retValue = RLOAD_60_OHM;
        else
            status = false;
    }
    else status = false;
    return status;
}


bool validCLoad(int path, int value)
{
    bool status = false;  // invalid
    if (path == DIGITAL_CONNECT_OFF)
    {
        if ( (value == CLOAD_1nF_Enum) || (value == CLOAD_10nF_Enum) || (value == CLOAD_100pF_Enum) )
            status = true;
    }
    else if (path == DIGITAL_LIN_DCL_TO_DUT)
    {
        if (value == CLOAD_1nF_Enum || value == CLOAD_10nF_Enum)
            status = true;
    }
    else if (path == DIGITAL_CAN_DCL_TO_DUT)
    {
        if (value == CLOAD_100pF_Enum)
            status = true;
    }
    return status;
}

bool validClvReturnCLoad(int path, const double value, int& retValue)
{
    bool status = true; // valid
    if (path == DIGITAL_CONNECT_OFF)
    {
        if (isValid(value, CLOAD_1nF, 1e-12))
            retValue = CLOAD_1nF_Enum;
        else if (isValid(value, CLOAD_10nF, 1e-12))
            retValue = CLOAD_10nF_Enum;
        else if (isValid(value, CLOAD_100pF, 1e-12))
            retValue = CLOAD_100pF_Enum;
        else
            status = false;
    }
    else if (path == DIGITAL_LIN_DCL_TO_DUT)
    {
        if (isValid(value, CLOAD_1nF, 1e-12))
            retValue = CLOAD_1nF_Enum;
        else if (isValid(value, CLOAD_10nF, 1e-12))
            retValue = CLOAD_10nF_Enum;
        else
            status = false;
    }
    else if (path == DIGITAL_CAN_DCL_TO_DUT)
    {
        if (isValid(value, CLOAD_100pF, 1e-12))
            retValue = CLOAD_100pF_Enum;
        else
            status = false;
    }
    else
        status = false;
    return status;
}


bool validLoadMode(int path, const DIGITAL_LOAD_MODE mode)
{
    bool status = false; // default to invalid
    if (path == DIGITAL_CONNECT_OFF)
    {
        if ((mode == DIGITAL_LD_MODE_OFF) || (mode == DIGITAL_LD_MODE_RLOAD) || (mode == DIGITAL_LD_MODE_CLOAD) || (mode == DIGITAL_LD_MODE_RCLOAD))
            status = true;
    }
    else if (path == DIGITAL_LIN_DCL_TO_DUT)
    {
        if (mode == DIGITAL_LD_MODE_RCLOAD)
            status = true;
    }
    else if (path == DIGITAL_CAN_DCL_TO_DUT)
    {
        if ((mode == DIGITAL_LD_MODE_OFF) || (mode == DIGITAL_LD_MODE_RLOAD) || (mode == DIGITAL_LD_MODE_CLOAD) || (mode == DIGITAL_LD_MODE_RCLOAD))
            status = true;
    }
    return status;
}

bool validDriveMode(int path, const DIGITAL_DRV_MODE mode)
{
    bool status = false;   // default to invalid
    if (path == DIGITAL_CONNECT_OFF)
    {
        if ((mode == DIGITAL_DRV_MODE_ON) || (mode == DIGITAL_DRV_MODE_OFF) || (mode == DIGITAL_DRV_MODE_HIGH) || (mode == DIGITAL_DRV_MODE_LOW))
            status = true;
    }
    else if (path == DIGITAL_LIN_DCL_TO_DUT)
    {
        if ((mode == DIGITAL_DRV_MODE_ON) || (mode == DIGITAL_DRV_MODE_OFF) || (mode == DIGITAL_DRV_MODE_HIGH) || (mode == DIGITAL_DRV_MODE_LOW))
            status = true;
    }
    else if (path == DIGITAL_CAN_DCL_TO_DUT)
    {
        if (mode == DIGITAL_DRV_MODE_ON)
            status = true;
    }
    return status;
}

// take care case path is variable (from cache), load value is scalar
bool validateLoadValues(const utl_IPinML& pins, const bool isRLoadMode, const double value, IntM1D& correctedValue)
{
    bool status = true; // default is valid
    int numResourceError = 0;
    bool foundMaxError = false;
    std::stringstream pinError;
    utl_IPinMLIter piter;
    utl_IRWIntM1DIter  correctedValueItr(correctedValue, piter);

    for (piter = pins.Begin(); !piter.End() && !foundMaxError; ++piter)
    {
        const utl_PinSRec& pRec = (*piter);
        int connectState = RelayControl::getInstance()->GetCache(piter->GetInstance());
        int path = DIGITAL_CONNECT_OFF;
        if (connectState & SUBSYS_LIN_DCL)
            path = DIGITAL_LIN_DCL_TO_DUT;
        else if (connectState & SUBSYS_CAN_DCL)
            path = DIGITAL_CAN_DCL_TO_DUT;
        prConnectPath->SetCache(pRec.GetInstance(), path);
        const char *pathStr = getConnectPathString(path);

        if ( isRLoadMode )
            status = validRlvReturnRLoad(path, value, *correctedValueItr);
        else
            status = validClvReturnCLoad(path, value, *correctedValueItr);
        if (status == false)
        {
            const std::string& loadStr = isRLoadMode ? "RLoad" : "CLoad";
            const std::string& unitStr = isRLoadMode ? " Ohm" : "F";
            pinError << "  Pin: " << pRec.GetPinName()
                     << ", Site: " << pRec.GetSite()
                     << ", Resource: " << pRec.GetResourceName()
                     << ", current Connected Path: " << pathStr
                     << ", requested " << loadStr.c_str() << " value: " << value << unitStr.c_str() <<  "." << std::endl;
            if (++numResourceError >= 5)
            {
                pinError << "..." << std::endl << std::endl;
                foundMaxError = true;
            }
        }
    }

    if (numResourceError != 0)
    {
        std::ostringstream msg;
        const std::string& loadStr = isRLoadMode ? "SetRlv()" : "SetClv()";
        const std::string& validLoadStr = isRLoadMode ?
            "Valid RLoad values for the connected path CAN_DCL_TO_DUT are 45, 50 Ohms and for the connected path LIN_DCL_TO_DUT are 500, 1k Ohms."
          : "Valid CLoad values for the connected path CAN_DCL_TO_DUT is 100pF and for the connected path LIN_DCL_TO_DUT are 1nF, 10nF.";
        msg << UTL_PHX_HWTYPE_AT1x << ": Unable to perform DIGITAL." << loadStr.c_str() << " for one or more pins." << std::endl
            << validLoadStr.c_str() << std::endl
            << "Violation detected for the following pins: " << std::endl
            << pinError.str().c_str();
        UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, "Pin", *propMgr->GetCurrentPins(), "Value", FloatS(value), __FILE__, __LINE__);
        return false;
    }
    return true;
}

// take care case path (from cache) and load values are both variables
bool validateLoadValues(const utl_IPinML& pins, const bool isRLoadMode, const FloatM1D& value, IntM1D& correctedValue)
{
    bool status = true; // default is valid
    int numResourceError = 0;
    bool foundMaxError = false;
    std::stringstream pinError;

    utl_IPinMLIter piter;
    utl_IRFloatM1DIter valueItr(value, piter);
    utl_IRWIntM1DIter correctedValueItr(correctedValue, piter);
    // Check one pin at a time
    for (piter = pins.Begin(); !piter.End() && !foundMaxError; ++piter)
    {
        const utl_PinSRec& pRec = (*piter);
        int connectState = RelayControl::getInstance()->GetCache(piter->GetInstance());
        int path = DIGITAL_CONNECT_OFF;
        if (connectState & SUBSYS_LIN_DCL)
            path = DIGITAL_LIN_DCL_TO_DUT;
        else if (connectState & SUBSYS_CAN_DCL)
            path = DIGITAL_CAN_DCL_TO_DUT;
        prConnectPath->SetCache(pRec.GetInstance(), path);
        const char *pathStr = getConnectPathString(path);
        if ( isRLoadMode )
            status = validRlvReturnRLoad(path, *valueItr, *correctedValueItr);
        else
            status = validClvReturnCLoad(path, *valueItr, *correctedValueItr);
        if (status == false)
        {
            const std::string& loadStr = isRLoadMode ? "RLoad" : "CLoad";
            const std::string& unitStr = isRLoadMode ? " Ohm" : "F";
            pinError << "  Pin: " << pRec.GetPinName()
                     << ", Site: " << pRec.GetSite()
                     << ", Resource: " << pRec.GetResourceName()
                     << ", current Connected Path: " << pathStr
                     << ", requested " << loadStr.c_str() << " value: " << value << unitStr.c_str() <<  "." << std::endl;
            if (++numResourceError >= 5)
            {
                pinError << "..." << std::endl << std::endl;
                foundMaxError = true;
            }
        }
    }

    if (numResourceError != 0)
    {
        std::ostringstream msg;
        const std::string& loadStr = isRLoadMode ? "SetRlv()" : "SetClv()";
        const std::string& validLoadStr = isRLoadMode ?
            "Valid RLoad values for the connected path CAN_DCL_TO_DUT are 45, 50 Ohms and for the connected path LIN_DCL_TO_DUT are 500, 1k Ohms."
          : "Valid CLoad values for the connected path CAN_DCL_TO_DUT is 100pF and for the connected path LIN_DCL_TO_DUT are 1nF, 10nF.";
        msg << UTL_PHX_HWTYPE_AT1x << ": Unable to perform DIGITAL." << loadStr.c_str() << " for one or more pins." << std::endl
            << validLoadStr.c_str() << std::endl
            << "Violation detected for the following pins: " << std::endl
            << pinError.str().c_str();
        UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID,  NO_SITES, "Pin", *propMgr->GetCurrentPins(), "Value", value, __FILE__, __LINE__);
        return false;
    }
    return status;
}

unsigned int BuildValueForRLoad(int path, const DIGITAL_LOAD_MODE lmode, int rlv)
{
    unsigned int regValue = 0;
    switch (path)
    {
         case DIGITAL_LIN_DCL_TO_DUT:
            if (lmode == DIGITAL_LD_MODE_RCLOAD)
            {
                switch (rlv)
                {
                    case RLOAD_500_OHM:
                        regValue |= ((0 << SW_LIN_RCLOAD_LIN_RLOAD_OFFSET) & SW_LIN_RCLOAD_LIN_RLOAD) | SW_LIN_RCLOAD_LIN_RLOAD_WE;
                        break;
                    case RLOAD_1K_OHM:
                        regValue |= ((1 << SW_LIN_RCLOAD_LIN_RLOAD_OFFSET) & SW_LIN_RCLOAD_LIN_RLOAD) | SW_LIN_RCLOAD_LIN_RLOAD_WE;
                        break;
                }
            }
            break;
        case DIGITAL_CAN_DCL_TO_DUT:
            regValue = SW_CAN_RCLOAD_CAN_RLOAD_WE;   // RLOAD_NONE
            if (lmode == DIGITAL_LD_MODE_RCLOAD || lmode == DIGITAL_LD_MODE_RLOAD)
            {
                switch (rlv)
                {
                    case RLOAD_45_OHM:
                        regValue |= ((1 << SW_CAN_RCLOAD_CAN_RLOAD_OFFSET) & SW_CAN_RCLOAD_CAN_RLOAD);
                        break;
                    case RLOAD_60_OHM:
                        regValue |= ((2 << SW_CAN_RCLOAD_CAN_RLOAD_OFFSET) & SW_CAN_RCLOAD_CAN_RLOAD);
                        break;
                }
            }
            break;
        default:
            break;
    }
//    cout << "path = " << getConnectPathString(path) << " RLOAD = 0x"<<std::hex << regValue << endl;
    return regValue;
}

unsigned int BuildValueForCLoad(int path, const DIGITAL_LOAD_MODE lmode, int clv)
{
    unsigned int regValue = 0;
    switch (path)
    {
        case DIGITAL_LIN_DCL_TO_DUT:
            if (lmode == DIGITAL_LD_MODE_RCLOAD)
            {
                switch (clv)
                {
                    case CLOAD_1nF_Enum:
                        regValue |= ((0 << SW_LIN_RCLOAD_LIN_CLOAD_OFFSET) & SW_LIN_RCLOAD_LIN_CLOAD) | SW_LIN_RCLOAD_LIN_CLOAD_WE;
                        break;
                    case CLOAD_10nF_Enum:
                        regValue |= ((1 << SW_LIN_RCLOAD_LIN_CLOAD_OFFSET) & SW_LIN_RCLOAD_LIN_CLOAD) | SW_LIN_RCLOAD_LIN_CLOAD_WE;
                        break;
                }
            }
            break;
        case DIGITAL_CAN_DCL_TO_DUT:
            regValue |= SW_CAN_RCLOAD_CAN_CLOAD_WE;   // CLOAD_NONE
            if ((lmode == DIGITAL_LD_MODE_RCLOAD) || (lmode == DIGITAL_LD_MODE_CLOAD))
            {
                if (clv == CLOAD_100pF_Enum)
                    regValue |= ((1 << SW_CAN_RCLOAD_CAN_CLOAD_OFFSET) & SW_CAN_RCLOAD_CAN_CLOAD);
            }
            break;
        default:
            break;
    }
//    cout << "path = " << getConnectPathString(path) << " CLOAD = 0x"<<std::hex << regValue << endl;
    return regValue;
}

unsigned int BuildValueForDriveMode(const DIGITAL_DRV_MODE dmode)
{
    unsigned int regValue = LDR_DRIVE_CSR_DRIVE_MODE_WE; // DIGITAL_DRV_MODE_OFF
    switch (dmode)
    {
        case DIGITAL_DRV_MODE_ON:
            regValue |= ((0x1 << LDR_DRIVE_CSR_DRIVE_MODE_OFFSET) & LDR_DRIVE_CSR_DRIVE_MODE);
            break;
        case DIGITAL_DRV_MODE_HIGH:
            regValue |= ((0x2 << LDR_DRIVE_CSR_DRIVE_MODE_OFFSET) & LDR_DRIVE_CSR_DRIVE_MODE);
            break;
        case DIGITAL_DRV_MODE_LOW:
            regValue |= ((0x3 << LDR_DRIVE_CSR_DRIVE_MODE_OFFSET) & LDR_DRIVE_CSR_DRIVE_MODE);
            break;
        default:
            break;
    }

    return regValue;
}


// *****************************************************************************
// Properties classes
// *****************************************************************************

PR_INITIALIZE::PR_INITIALIZE()
    : UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_INITIALIZE, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS))
{
}

void PR_INITIALIZE::Write(const utl_IPinML& pins,  const UTL_GENERIC_STRUCT& value)
{
    propMgr->WriteProperty(DIGITAL_PR_CONNECT_SETUP, pins, UTL_DIGITAL_CONNECT_STRUCT(UTL_DIGITAL_DISCONNECT_TASK, DIGITAL_LIN_DCL_TO_DUT, false));
    propMgr->WriteProperty(DIGITAL_PR_CONNECT_SETUP, pins, UTL_DIGITAL_CONNECT_STRUCT(UTL_DIGITAL_DISCONNECT_TASK, DIGITAL_CAN_DCL_TO_DUT, false));

    propMgr->WriteProperty(DIGITAL_PR_VIL, pins, FloatM1D(pins.GetNumPins(), MIN_LEVEL));
    propMgr->WriteProperty(DIGITAL_PR_VIH, pins, FloatM1D(pins.GetNumPins(), MIN_LEVEL));
    propMgr->WriteProperty(DIGITAL_PR_EXEC_LEVELS, pins, IntM1D(pins.GetNumPins(), DIGITAL_TASK_VIHVIL));
    propMgr->WriteProperty(DIGITAL_PR_VOH, pins, FloatM1D(pins.GetNumPins(), MIN_LEVEL));
    propMgr->WriteProperty(DIGITAL_PR_VOL, pins, FloatM1D(pins.GetNumPins(), MIN_LEVEL));
    propMgr->WriteProperty(DIGITAL_PR_VOL_HYSTERESIS, pins, FloatM1D(pins.GetNumPins(), MIN_LEVEL));
    propMgr->WriteProperty(DIGITAL_PR_EXEC_LEVELS, pins, IntM1D(pins.GetNumPins(), DIGITAL_TASK_VOL));
    propMgr->WriteProperty(DIGITAL_PR_DRVMODE, pins, DigitalDrvModeM1D(pins.GetNumPins(), DIGITAL_DRV_MODE_ON));
    propMgr->WriteProperty(DIGITAL_PR_LOADMODE, pins, DigitalLoadModeM1D(pins.GetNumPins(), DIGITAL_LD_MODE_RCLOAD));

    // update Rlv and Clv cache
    for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
    {
        int instance = piter->GetInstance();
        prClv->SetCache(instance, 0.0);
        prRlv->SetCache(instance, 0.0);
    }
}

// Internal cache, use to to store the connected path
PR_CONNECT_PATH::PR_CONNECT_PATH(int maxChannels)
     : UTL_PROPERTY_INT_PM1D(0, UTL_PROPERTY_CACHE_ONLY, maxChannels, DIGITAL_CONNECT_OFF)
{
    // Intentionally left blank
}

// external cache, use to store the state of LIN Path
PR_LIN_CONNECT_STATE::PR_LIN_CONNECT_STATE(int maxChannels)
    : UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>(
      DIGITAL_PR_LIN_DCL_PATH,
      UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_READ_ONLY), // | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
      maxChannels,
      CONNECT_OFF)
{
    // Intentionally left blank
}

void PR_LIN_CONNECT_STATE::Read(const utl_IPinML& pins, ConnectStateM1D& connectState)
{
    utl_IPinMLIter piter;
    utl_IRWEnumM1DIter connectStateItr(connectState, piter);

    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        if (RelayControl::getInstance()->GetCache(piter->GetInstance()) & SUBSYS_LIN_DCL) *connectStateItr = CONNECT_ON;
        else *connectStateItr = CONNECT_OFF;
    }
}


// external cache, use to store the state of CAN path
PR_CAN_CONNECT_STATE::PR_CAN_CONNECT_STATE(int maxChannels)
    : UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>(
      DIGITAL_PR_CAN_DCL_PATH,
      UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_READ_ONLY), // | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
      maxChannels,
      CONNECT_OFF)
{
    // Intentionally left blank
}

void PR_CAN_CONNECT_STATE::Read(const utl_IPinML& pins, ConnectStateM1D& connectState)
{
    utl_IPinMLIter piter;
    utl_IRWEnumM1DIter connectStateItr(connectState, piter);

    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        if (RelayControl::getInstance()->GetCache(piter->GetInstance()) & SUBSYS_CAN_DCL) *connectStateItr = CONNECT_ON;
        else *connectStateItr = CONNECT_OFF;
    }
}


PR_CONNECT_SETUP::PR_CONNECT_SETUP() :
    UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_CONNECT_SETUP, UTL_PROPERTY_WRITE_ONLY)
{
    // Intentionally left blank
}

bool PR_CONNECT_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT &value) const
{
    const UTL_DIGITAL_CONNECT_STRUCT &st(static_cast<const UTL_DIGITAL_CONNECT_STRUCT &>(value));
    bool result = false;

    switch (st.Task)
    {
        case UTL_DIGITAL_DISCONNECT_TASK:  //
            if ((st.Path == DIGITAL_LIN_DCL_TO_DUT) || (st.Path == DIGITAL_CAN_DCL_TO_DUT) || (st.Path == DIGITAL_ALL_PATHS))
                result = true;
            break;
        case UTL_DIGITAL_CONNECT_TASK:
            if ((st.Path == DIGITAL_LIN_DCL_TO_DUT) || (st.Path == DIGITAL_CAN_DCL_TO_DUT)) {
                const char *pathStr = getConnectPathString(st.Path);
                int numResourceError = 0;
                bool foundMaxError = false;
                std::stringstream pinError;
                for (utl_IPinMLIter piter = pins.Begin(); !piter.End() && !foundMaxError; ++piter)
                {
                    const utl_PinSRec& pRec = (*piter);
                    int instance = piter->GetInstance();
                    DIGITAL_LOAD_MODE loadMode = prLoadMode->GetCache(instance);
                    DIGITAL_DRV_MODE drvMode = prDriveMode->GetCache(instance);
                    int rLoad = prRLoad->GetCache(instance);
                    int cLoad = prCLoad->GetCache(instance);
                    if (numResourceError < 5 && !validLoadMode(st.Path, loadMode))
                    {
                        pinError << "  Pin: " << pRec.GetPinName()
                                 << ", Site: " << pRec.GetSite()
                                 << ", Resource: " << pRec.GetResourceName()
                                 << ", current Load mode: " << getLoadModeStr(loadMode)
                                 << ", requested Connect Path: " << pathStr << "." << std::endl;
                        if (++numResourceError >= 5)
                        {
                            pinError << "..." << std::endl << std::endl;
                            foundMaxError = true;
                        }
                    }
                    if (numResourceError < 5 && !validDriveMode(st.Path, drvMode))
                    {
                        pinError << "  Pin: " << pRec.GetPinName()
                                 << ", Site: " << pRec.GetSite()
                                 << ", Resource: " << pRec.GetResourceName()
                                 << ", current Drive mode: " << getDriveModeStr(drvMode)
                                 << ", requested Connect Path: " << pathStr << "." << std::endl;
                        if (++numResourceError >= 5)
                        {
                            pinError << "..." << std::endl << std::endl;
                            foundMaxError = true;
                        }
                    }
                    if (numResourceError < 5 && ((loadMode == DIGITAL_LD_MODE_RCLOAD) || (loadMode == DIGITAL_LD_MODE_RLOAD)))
                    {
                        if (!validRLoad(st.Path, rLoad))
                        {
                            pinError << "  Pin: " << pRec.GetPinName()
                                     << ", Site: " << pRec.GetSite()
                                     << ", Resource: " << pRec.GetResourceName()
                                     << ", current RLoad: " << rLoad2string[rLoad]
                                     << ", requested Connect Path: " << pathStr << "." << std::endl;
                            if (++numResourceError >= 5)
                            {
                                pinError << "..." << std::endl << std::endl;
                                foundMaxError = true;
                            }
                        }
                    }
                    if (numResourceError < 5 && ((loadMode == DIGITAL_LD_MODE_RCLOAD) || (loadMode == DIGITAL_LD_MODE_CLOAD)))
                    {
                        if ( !validCLoad(st.Path, cLoad))
                        {
                            pinError << "  Pin: " << pRec.GetPinName()
                                     << ", Site: " << pRec.GetSite()
                                     << ", Resource: " << pRec.GetResourceName()
                                     << ", current CLoad: " << cLoad2string[cLoad]
                                     << ", requested Connect Path: " << pathStr << "." << std::endl;
                            if (++numResourceError >= 5)
                            {
                                pinError << "..." << std::endl << std::endl;
                                foundMaxError = true;
                            }
                        }
                    }
                }

                if ( numResourceError != 0 )
                {
                    std::ostringstream msg;
                    msg << UTL_PHX_HWTYPE_AT1x << ": Unable to perform DIGITAL.Connect() for one or more pins." << std::endl
                        << "Violation detected for the following pins: " << std::endl
                        << pinError.str().c_str();
                    UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, "Pin", *propMgr->GetCurrentPins(), __FILE__, __LINE__);
                    result = false;
                } else
                    result = true;
            }
            break;
        default:
            std::ostringstream s;
            s << UTL_PHX_HWTYPE_AT1x << ": Unsupported API (DIGITAL_PR_CONNECT_SETUP task =" << IntS(st.Task) << ")";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            result = false;
            break;
    }
    return result;
}


//------------------------------------------------------------------------------
void PR_CONNECT_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_DIGITAL_CONNECT_STRUCT& st = static_cast<const UTL_DIGITAL_CONNECT_STRUCT&>(value);

    switch (st.Task)
    {
        case UTL_DIGITAL_DISCONNECT_TASK:  //
            Disconnect(pins, st.Path, st.InstrToMatrixOnly);
            break;

        case UTL_DIGITAL_CONNECT_TASK:  //
            Connect(pins, st.Path, st.InstrToMatrixOnly);
            break;

        default:
            break;
    }
}


void PR_CONNECT_SETUP::Connect(const utl_IPinML& pins, const DigitalConnectPathS& path, const bool /* InstrToMatrixOnly */)
{
    bool status = true;
    const char *pathStr = getConnectPathString(path);
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register& reg(hwc.getRegister());
    const XDB::REG_ADDR_TYPE SW_RCLOAD_REG = (path == DIGITAL_LIN_DCL_TO_DUT) ? SW_LIN_RCLOAD : SW_CAN_RCLOAD;
    unsigned int LDRRegValue = LDR_RECEIVE_CSR_RECEIVE_MODE_WE | ((0x1 << LDR_RECEIVE_CSR_RECEIVE_MODE_OFFSET) & LDR_RECEIVE_CSR_RECEIVE_MODE);

    // Step 1: Set the RCLoad value before making the connection
    // NOTE: The syncRelays() will post the final SW_BUSY tag to usDelay() object
    for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
    {
        int instance = piter->GetInstance();
        prConnectPath->SetCache(instance, path);

        DIGITAL_LOAD_MODE lmode = prLoadMode->GetCache(instance);
        DIGITAL_DRV_MODE dmode = prDriveMode->GetCache(instance);
        int rload = prRLoad->GetCache(instance);
        int cload = prCLoad->GetCache(instance);

        // Build hwvalue for RCLoad
        unsigned int regValue = 0;
        regValue |= BuildValueForRLoad(path, lmode, rload);
        regValue |= BuildValueForCLoad(path, lmode, cload);

        // Now Write the RC Load and LDR_RECIEVE_CSR(RECEIVE_PATTERN)
        reg.setResource(piter->GetTesterBusResourceItem());
        reg.write(SW_RCLOAD_REG, regValue);
        reg.write(LDR_RECEIVE_CSR, LDRRegValue);
    }

    // Step 2: Make the connection
    RelayControl::getInstance()->Connect(pins, (path == DIGITAL_LIN_DCL_TO_DUT) ? SUBSYS_LIN_DCL : SUBSYS_CAN_DCL);
}

//------------------------------------------------------------------------------
void PR_CONNECT_SETUP::Disconnect(const utl_IPinML& pins, const DigitalConnectPathS& path, const bool InstrToMatrixOnly )
{
    utl_IPinMLIter piter;
    switch (path) {
        case DIGITAL_LIN_DCL_TO_DUT:
            RelayControl::getInstance()->Disconnect(pins, SUBSYS_LIN_DCL, InstrToMatrixOnly);
            break;
        case DIGITAL_CAN_DCL_TO_DUT:
            RelayControl::getInstance()->Disconnect(pins, SUBSYS_CAN_DCL, InstrToMatrixOnly);
            break;
        case DIGITAL_ALL_PATHS:
            RelayControl::getInstance()->Disconnect(pins, SUBSYS_LIN_DCL | SUBSYS_CAN_DCL, InstrToMatrixOnly);
            break;
    }
    
    // Now update LDR_RECIEVE_CSR to RECEIVE_OFF and update cache
    Core::Register& reg(Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
    for (piter = pins.Begin(); !piter.End(); ++piter)
    {
        // update LDR_RECIEVE_CSR to RECEIVE_OFF
        reg.setResource(piter->GetTesterBusResourceItem());
        reg.write(LDR_RECEIVE_CSR, LDR_RECEIVE_CSR_RECEIVE_MODE_WE | 0);

        int instance = piter->GetInstance();
        prConnectPath->SetCache(instance, DIGITAL_CONNECT_OFF);
     }
}

// Contructor for supported levels : VIL, VIH, VOL, VOLHYS
// Getxxx() API will be get directly from cache in generic layer
PR_LEVEL::PR_LEVEL(int maxChannels, DIGITAL_PR propId, double min, double max, double init) :
    UTL_PROPERTY_FLOAT_PM1D(propId, UTL_PROPERTY_DESCRIPTION(), maxChannels, init), minLimit(min), maxLimit(max)
{
}

// Constructor for the rest: Read() will be called to return UTL_VOID_VALUE
PR_LEVEL::PR_LEVEL(int maxChannels, DIGITAL_PR propId, double init) :
    UTL_PROPERTY_FLOAT_PM1D(propId,
         UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE),
         maxChannels, init), minLimit(UTL_DIGITAL_LEVEL_MIN_CONSTRAINT), maxLimit(UTL_DIGITAL_LEVEL_MAX_CONSTRAINT)
{
}

void PR_LEVEL::HardwareWrite(LTXC::Core::Register& , double)
{
    // intentionally left blank
}

void PR_LEVEL::Write(const utl_IPinML& pins, const FloatM1D& value)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    DIGITAL_PR propId = (DIGITAL_PR)GetID();
    // Only VIL/VIH are program to HW, the rest just update cache
    // VOL/VOLHYST will be done in PR_EXEC_LEVELS task
    if (propId == DIGITAL_PR_VIH || propId == DIGITAL_PR_VIL)
    {
        static std::string statusBusy("LIN_BUSY");
        if (value.GetDataConfig() == SV_SCALAR_S)
        {
            double level = value.GetScalarValue();
            for (Core::SegmentRsrcIter segItr(pins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr)
            {
                reg.setResource(*segItr);
                HardwareWrite(reg, level);
                Phoenix::CpiStatusPooler status(hwc, statusBusy);
                status.append(reg, AT1x_US_TIMEOUT);
            }
            SetCache(pins, value);
        }
        else
        {
            utl_IPinMLIter piter;
            utl_IRFloatM1DIter valueIter(value, piter);
            for (piter = pins.Begin(); !piter.End(); ++piter)
            {
                 int instance = (*piter).GetInstance();
                 reg.setResource(piter->GetTesterBusResourceItem());
                 HardwareWrite(reg, *valueIter);
                 SetCache(instance, *valueIter);
            }
            for (Core::SegmentRsrcIter segItr(pins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr)
            {
                reg.setResource(*segItr);
                Phoenix::CpiStatusPooler status(hwc, statusBusy);
                status.append(reg, AT1x_US_TIMEOUT);
            }
        }
        if (UTL_DataSeqManager::getInstance().IsSeqRecording())  hwc.usDelay().wait();
    }
    else
        SetCache(pins, value);
}

void PR_LEVEL::Read(const utl_IPinML& pins, FloatM1D& value)
{
    utl_IPinMLIter pinIter;
    utl_IRWFloatM1DIter valueIter(value, pinIter);
    // just return UTL_VOID_VALUE
    for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
        *valueIter = UTL_VOID_VALUE;
}

void PR_LEVEL::GetConstraints (const utl_IPinML&, FloatM1D& min, FloatM1D& max) const
{
    UTL::SITE site = UTL_SiteInfo::GetFirstActiveSite();
    GetConstraints(min[site][0], max[site][0]);
}

void PR_LEVEL::GetConstraints(double &min, double &max) const
{
    max = maxLimit;
    min = minLimit;
}

// *****************************************************************************

// *****************************************************************************
//      PR_VIH Property
//      Description:
//              Set/Get the driver high levels.
// *****************************************************************************
PR_VIH::PR_VIH (int maxChannels)
    : PR_LEVEL(maxChannels, DIGITAL_PR_VIH, MIN_LEVEL, MAX_LEVEL, MIN_LEVEL )
{
    // Intentionally left blank
}

void PR_VIH::HardwareWrite(Core::Register& reg, double value)
{
    reg.write(LDR_DAC_DRIVE_LVL_HI, LDR_DAC_DRIVE_LVL_HI_VAL_WE | ((encodeDAC(value, LDR_DAC_DRIVE_LVL_HI_VAL_LSB) << LDR_DAC_DRIVE_LVL_HI_VAL_OFFSET) & LDR_DAC_DRIVE_LVL_HI_VAL));
}

// *****************************************************************************
//      PR_VIL Property
//      Description:
//              Set/Get the driver low levels.
// *****************************************************************************
PR_VIL::PR_VIL (int maxChannels)
    : PR_LEVEL(maxChannels, DIGITAL_PR_VIL, MIN_LEVEL, MAX_LEVEL, MIN_LEVEL)
{
    // Intentionally left blank
}

void PR_VIL::HardwareWrite(Core::Register& reg, double value)
{
    reg.write(LDR_DAC_DRIVE_LVL_LO, LDR_DAC_DRIVE_LVL_LO_VAL_WE | ((encodeDAC(value, LDR_DAC_DRIVE_LVL_LO_VAL_LSB) << LDR_DAC_DRIVE_LVL_LO_VAL_OFFSET) & LDR_DAC_DRIVE_LVL_LO_VAL));
}

// *****************************************************************************
//      PR_VOL Property
//      Description:
//              Set/Get the comparator low levels.
// *****************************************************************************
PR_VOL::PR_VOL (int maxChannels)
    : PR_LEVEL(maxChannels, DIGITAL_PR_VOL, MIN_LEVEL, MAX_LEVEL, MIN_LEVEL)
{
    // Intentionally left blank
}


// *****************************************************************************
//      PR_VOH Property
//      Description:
//              Set/Get the comparator low levels.
// *****************************************************************************
PR_VOH::PR_VOH (int maxChannels)
    : PR_LEVEL(maxChannels, DIGITAL_PR_VOH, 0.0)
{
    // Intentionally left blank
}

// *****************************************************************************
//      PR_VOL_HYS Property
//      Description:
//              Set/Get the comparator hysteresis low levels.
// *****************************************************************************
PR_VOL_HYS::PR_VOL_HYS (int maxChannels)
    : PR_LEVEL(maxChannels, DIGITAL_PR_VOL_HYSTERESIS, MIN_LEVEL, MAX_LEVEL, MIN_LEVEL)
{
    // Intentionally left blank
}


// *****************************************************************************
//      PR_VOH_HYS Property
//      Description:
//              Set/Get the comparator hysteresis high levels.
// *****************************************************************************
PR_VOH_HYS::PR_VOH_HYS (int maxChannels)
    : PR_LEVEL(maxChannels, DIGITAL_PR_VOH_HYSTERESIS, 0.0)
{
    // Intentionally left blank
}


// *****************************************************************************
//      PR_IOH Property
//      Description:
//              Set/Get the source load current levels for the load.
// *****************************************************************************
PR_IOH::PR_IOH (int maxChannels)
    : PR_LEVEL(maxChannels, DIGITAL_PR_IOH, 0.0)
{
    // Intentionally left blank
}


// *****************************************************************************
//      PR_IOL Property
//      Description:
//              Set/Get the load current sink level for the load.
// *****************************************************************************

PR_IOL::PR_IOL (int maxChannels)
    : PR_LEVEL(maxChannels, DIGITAL_PR_IOL, 0.0)
{
    // Intentionally left blank
}


// *****************************************************************************
//      PR_IOHR Property
//      Description:
//              Set/Get the source load current levels for the load.
// *****************************************************************************
PR_IOHR::PR_IOHR (int maxChannels)
    : PR_LEVEL(maxChannels, DIGITAL_PR_IOHR, 0.0)
{
    // Intentionally left blank
}


// *****************************************************************************
//      PR_IOLR Property
//      Description:
//              Set/Get the load current sink level for the load.
// *****************************************************************************

PR_IOLR::PR_IOLR (int maxChannels)
    : PR_LEVEL(maxChannels, DIGITAL_PR_IOLR, 0.0)
{
    // Intentionally left blank
}


// *****************************************************************************
//      PR_VCH Property
//      Description:
//              Set/Get the transmission line clamp high levels.
// *****************************************************************************
PR_VCH::PR_VCH(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D(DIGITAL_PR_VCH, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE), maxChannels, 0)
{
    // Intentionally left blank
}

void PR_VCH::GetConstraints(double &min, double &max) const //
{
    max = 13.0;
    min = UTL_DIGITAL_LEVEL_MIN_CONSTRAINT;
}

void PR_VCH::Read(const utl_IPinML& pins, FloatM1D& value)
{

    Core::Register &reg = Core::HWContext::getCurrentThreadHWContext().getRegister();

    utl_IPinMLIter pinIter;
    utl_IRWFloatM1DIter valueIter(value, pinIter);

    reg.setResource(pins.Begin()->GetTesterBusResourceItem());
    double clampVoltage = (reg.read(DBG_CALSW_STATE) & DBG_CALSW_STATE_CLAMP_6_8V) ? 7.0 : 13.0;
    for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
    {
        *valueIter = clampVoltage;
    }
}

bool PR_VCH::Validate(const utl_IPinML& pins, const FloatM1D& value) const
{
    // Validate against the PinType defined constraint
    if (!UTL_PROPERTY_FLOAT_PM1D::Validate(pins, value)) {
        return false;
    }

    double clampVoltage = 0;
    if (value.GetDataConfig() == SV_SCALAR_S) clampVoltage = value.GetScalarValue();
    else
    {
        utl_IPinMLIter pinIter = pins.Begin();
        clampVoltage = value[ActiveSites.Begin().GetValue()][0];

        for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
        {
            if (clampVoltage != value[pinIter->GetSite()][pinIter->GetPinIndex()])
            {
                stringstream s;
                s << UTL_PHX_HWTYPE_AT1x << ": Vch must be the same for all pins:" << endl << mkPinListPerValue(pins, value,"V");
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                return false;
            }
        }
    }

    return true;
}

void PR_VCH::Write(const utl_IPinML& pins, const FloatM1D& value)
{
    double clampVoltage = value[ActiveSites.Begin().GetValue()][0];
    int clamp6vValue = DBG_CALSW_STATE_CLAMP_6_8V_WE | (clampVoltage > 7.0 ? 0 : DBG_CALSW_STATE_CLAMP_6_8V);

    Core::Register &reg = Core::HWContext::getCurrentThreadHWContext().getRegister();
    Core::Resource const allAT1x(UTL_PHX_HWTYPE_AT1x);
    for (LTXC::Core::SegmentRsrcIter segItr(allAT1x); !segItr.atEnd(); ++segItr)
    {
        reg.setResource(*segItr);
        reg.write(DBG_CALSW_STATE, clamp6vValue);
    }
}

// *****************************************************************************
//      PR_VCL Property
//      Description:
//              Set/Get the transmission line clamp low levels.
// *****************************************************************************

PR_VCL::PR_VCL (int maxChannels)
    : UTL_PROPERTY_FLOAT_PM1D(DIGITAL_PR_VCL, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels, 0)
{
    // Intentionally left blank
}

void PR_VCL::GetConstraints(double &min, double &max) const  //
{
    max = UTL_DIGITAL_LEVEL_MAX_CONSTRAINT;
    min = UTL_DIGITAL_LEVEL_MIN_CONSTRAINT;
}

void PR_VCL::Write(const utl_IPinML& pins, const FloatM1D& value)
{
    // Intentionally left blank
}

void PR_VCL::Read(const utl_IPinML& pins, FloatM1D& value)
{
    utl_IPinMLIter pinIter;
    utl_IRWFloatM1DIter valueIter(value, pinIter);

    for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
        *valueIter = -2.0;
}

// *****************************************************************************
//      PR_VREF Property
//      Description:
//              Set/Get reference voltage for the load.
// *****************************************************************************
PR_VREF::PR_VREF (int maxChannels)
    : PR_LEVEL(maxChannels, DIGITAL_PR_VREF, 0.0)
{
    // Intentionally left blank
}


// *****************************************************************************
// PR_EXEC_LEVELS Property
// *****************************************************************************
PR_EXEC_LEVELS::PR_EXEC_LEVELS (int maxChannels)
   : UTL_PROPERTY_INT_PM1D(
       DIGITAL_PR_EXEC_LEVELS,
       UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ),
       maxChannels,
       -1)
{
    // Intentionally left blank
}

bool PR_EXEC_LEVELS::Validate(const utl_IPinML& pins, const IntM1D& value)  const
{
    int numResourceError = 0;
    bool foundMaxError = false;
    std::stringstream pinError;
    utl_IPinMLIter piter(pins.Begin());
    utl_IRIntM1DIter  valueIter(value, piter);
    DIGITAL_LEVELS_TASK task = static_cast<DIGITAL_LEVELS_TASK>(*valueIter);

    switch (task)
    {
        case DIGITAL_TASK_VOHVOL:  //
        case DIGITAL_TASK_VOL:     //
            for (piter = pins.Begin(); !piter.End() && !foundMaxError; piter++)
            {
                const utl_PinSRec& pRec = (*piter);
                int instance = pRec.GetInstance();
                double halfVolHys = prVolHys->GetCache(instance) / 2.0;
                double vol = prVol->GetCache(instance);

                if ((vol - halfVolHys < MIN_LEVEL) || (vol + halfVolHys > MAX_LEVEL))
                {
                    const std::string& err = (vol - halfVolHys < MIN_LEVEL) ? "underflow" : "overflow";
                    pinError << "  Pin: " << pRec.GetPinName()
                             << ", Site: " << pRec.GetSite()
                             << ", Resource: " << pRec.GetResourceName() << " has invalid VolHysterisis value: "
                             << prVolHys->GetCache(instance) << "V set as it causes "
                             << err.c_str() << " for compare threshold." << std::endl;
                    if (++numResourceError >= 5)
                    {
                        pinError << "..." << std::endl << std::endl;
                        foundMaxError = true;
                    }
                }
            }
            break;
        case DIGITAL_TASK_VIHVIL:  //
            for (piter = pins.Begin(); !piter.End() && !foundMaxError; piter++)
            {
                const utl_PinSRec& pRec = (*piter);
                int instance = pRec.GetInstance();
                if (prVil->GetCache(instance) > prVih->GetCache(instance))
                {
                    pinError << "  Pin: " << pRec.GetPinName()
                             << ", Site:" << pRec.GetSite()
                             << ", Resource: " << pRec.GetResourceName()
                             << " has invalid Vil, Vih values.  Only Vil <= Vih allowed.  Detected usage of Vil: " << prVil->GetCache(instance)
                             << "V, Vih: " << prVih->GetCache(instance) << "V." << std::endl;
                    if (++numResourceError >= 5)
                    {
                        pinError << "..." << std::endl << std::endl;
                        foundMaxError = true;
                    }
                }
            }
            break;
        default:
            break;
    }
    if (numResourceError != 0)
    {
        std::ostringstream msg;
        msg << UTL_PHX_HWTYPE_AT1x << ": Invalid levels setting for one or more pins" << std::endl
            << "Violation detected for the following pins:" << std::endl
            << pinError.str().c_str();
        UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, "Pin", *propMgr->GetCurrentPins(), __FILE__, __LINE__);
        return false;
    }
    return true;
}

void PR_EXEC_LEVELS::Write(const utl_IPinML& pins, const IntM1D& value)
{
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    utl_IPinMLIter piter(pins.Begin());
    utl_IRIntM1DIter  valueIter(value, piter);
    DIGITAL_LEVELS_TASK task = static_cast<DIGITAL_LEVELS_TASK>(*valueIter);
    
    switch (task)
    {
        case DIGITAL_TASK_VOHVOL: //
        case DIGITAL_TASK_VOL:
        {
            for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); piter++)
            {
                int instance = piter->GetInstance();
                double vol = prVol->GetCache(instance);
                double volHys = prVolHys->GetCache(instance);
                reg.setResource(piter->GetTesterBusResourceItem());
                reg.write(LDR_RX_VBUS_CENTER, LDR_RX_VBUS_CENTER_VAL_WE | ((encodeDAC(vol, LDR_RX_VBUS_CENTER_VAL_LSB) << LDR_RX_VBUS_CENTER_VAL_OFFSET) & LDR_RX_VBUS_CENTER_VAL));
                reg.write(LDR_RX_VHYS, LDR_RX_VHYS_VAL_WE | ((encodeDAC(volHys, LDR_RX_VHYS_VAL_LSB) << LDR_RX_VHYS_VAL_OFFSET) & LDR_RX_VHYS_VAL));
            }
        }
        break;
        default: break;
    }
}


// *****************************************************************************
// PR_RLV Property
// *****************************************************************************
PR_RLV::PR_RLV(int maxChannels) :
    UTL_PROPERTY_FLOAT_PM1D(DIGITAL_PR_RLV,
    UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE),
    maxChannels, 0.0)
{
    // Intentionally left blank
}

void PR_RLV::GetConstraints(double &min, double &max) const
{
    min = RLOAD_45;
    max = RLOAD_1K;
}

void PR_RLV::Write (const utl_IPinML &pins, const FloatM1D &value)
{
    
    IntM1D correctedValue(pins.GetNumPins());
    bool status = true;
    if (value.GetDataConfig() == SV_SCALAR_S)
        status = validateLoadValues(pins, true, value.GetScalarValue(), correctedValue);
    else
        status = validateLoadValues(pins, true, value, correctedValue);
    if (status == false)
        return;
    // Program new value to hw if needed
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    // Update Cache and hw if needed
    utl_IPinMLIter piter;
    utl_IRIntM1DIter correctedValueIter(correctedValue, piter);
    utl_IPinML adapterPins = UTL_GetInternalPinML(TestProg.GetActiveAdapterboard().GetPinList());
    bool needPolling = false;
    for (piter = pins.Begin(); !piter.End(); ++piter)
    {
        int instance = piter->GetInstance();
        prRLoad->SetCache(instance, *correctedValueIter);  // local cache
        prRlv->SetCache(instance, RLoadArray[*correctedValueIter]);  // for GetRlv()
        int path = prConnectPath->GetCache(instance);
        if (path == DIGITAL_CAN_DCL_TO_DUT)
        {
            // Store its differential pair with the same value
            if (*correctedValueIter == RLOAD_60_OHM || *correctedValueIter == RLOAD_45_OHM) {
                prRLoad->SetCache(instance^1, *correctedValueIter);
                prRlv->SetCache(instance^1, RLoadArray[*correctedValueIter]);
            } // end if
        }
        DIGITAL_LOAD_MODE lmode = prLoadMode->GetCache(instance);
        int rload = *correctedValueIter;
        // Only program to hw if currently connected and in correct loadmode
        if (path != DIGITAL_CONNECT_OFF)
        {
            unsigned int regValue = BuildValueForRLoad(path, lmode, rload);
            reg.setResource(piter->GetTesterBusResourceItem());
            reg.write((path == DIGITAL_LIN_DCL_TO_DUT) ? SW_LIN_RCLOAD : SW_CAN_RCLOAD, regValue);
            needPolling = true;
        }
    }
    if (needPolling) {
        Phoenix::CpiStatusPooler status(hwc, "SW_BUSY");
        status.append(pins.GetFilteredTesterBusResource(), AT1x_US_TIMEOUT);
        if (UTL_DataSeqManager::getInstance().IsSeqRecording())  hwc.usDelay().wait();
    }
}

// *****************************************************************************
//

PR_RLOAD::PR_RLOAD(int maxChannels)
    : UTL_PROPERTY_INT_PM1D (
      0,
      UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_CACHE_ONLY),
      maxChannels,
      INVALID_RLOAD)
{
    // intentionally left blank
}

// *****************************************************************************
// PR_CLV Property
// *****************************************************************************
PR_CLV::PR_CLV(int maxChannels)
    : UTL_PROPERTY_FLOAT_PM1D(DIGITAL_PR_CLV,
      UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE),
      maxChannels, 0.0)
{
    // Intentionally left blank
}

void PR_CLV::GetConstraints(double &min, double &max) const
{
    min = CLOAD_100pF;
    max = CLOAD_10nF;
}

void PR_CLV::Write (const utl_IPinML &pins, const FloatM1D &value)
{
    IntM1D correctedValue(pins.GetNumPins());
    bool status = true;
    if (value.GetDataConfig() == SV_SCALAR_S)
        status = validateLoadValues(pins, false, value.GetScalarValue(), correctedValue);
    else
        status = validateLoadValues(pins, false, value, correctedValue);
    if (status == false)
        return;

    // Program new value to hw if needed
    bool needPolling = false;
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register& reg(hwc.getRegister());

    // update cache
    utl_IPinMLIter piter;
    utl_IRIntM1DIter correctedValueIter(correctedValue, piter);
    utl_IPinML adapterPins = UTL_GetInternalPinML(TestProg.GetActiveAdapterboard().GetPinList());
    for (piter = pins.Begin(); !piter.End(); ++piter)
    {
        int instance = piter->GetInstance();
        prCLoad->SetCache(instance, *correctedValueIter);  // local cache
        prClv->SetCache(instance, CLoadArray[*correctedValueIter]);  // for GetClv()
        int path = prConnectPath->GetCache(instance);
        if (path == DIGITAL_CAN_DCL_TO_DUT)
        {
            // Store its differential pair with the same value
            if (*correctedValueIter == CLOAD_100pF_Enum)
            {
                prCLoad->SetCache(instance^1, *correctedValueIter);
                prClv->SetCache(instance^1, CLoadArray[*correctedValueIter]);
            } // end if
        }
        if (path != DIGITAL_CONNECT_OFF)
        {
            DIGITAL_LOAD_MODE lmode = prLoadMode->GetCache(instance);
            unsigned int regValue = BuildValueForCLoad(path, lmode, *correctedValueIter);
            reg.setResource(piter->GetTesterBusResourceItem());
            reg.write((path == DIGITAL_LIN_DCL_TO_DUT) ? SW_LIN_RCLOAD : SW_CAN_RCLOAD, regValue);
            needPolling = true;
        }
    }
    if (needPolling)
    {
        Phoenix::CpiStatusPooler status(hwc, "SW_BUSY");
        status.append(pins.GetFilteredTesterBusResource(), AT1x_US_TIMEOUT);
        if (UTL_DataSeqManager::getInstance().IsSeqRecording())  hwc.usDelay().wait();
    }
}

// *****************************************************************************
//

PR_CLOAD::PR_CLOAD(int maxChannels)
    : UTL_PROPERTY_INT_PM1D (
      0,
      UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_CACHE_ONLY),
      maxChannels,
      INVALID_CLOAD)
{
    // Intentionally left blank
}

//
// *****************************************************************************
//
PR_DRIVEMODE::PR_DRIVEMODE(int maxChannels, DIGITAL_DRV_MODE drvMode) :
    UTL_PROPERTY_ENUM_PM1D<DIGITAL_DRV_MODE>(DIGITAL_PR_DRVMODE,
    UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WRITE_ONLY),
    maxChannels,
    drvMode)
{
    AddConstraint( DIGITAL_DRV_MODE_OFF);
    AddConstraint( DIGITAL_DRV_MODE_ON);
    AddConstraint( DIGITAL_DRV_MODE_HIGH);
    AddConstraint( DIGITAL_DRV_MODE_LOW);
}


bool PR_DRIVEMODE::Validate(const utl_IPinML& pins, const DigitalDrvModeM1D& value) const
{
    int numResourceError = 0;
    bool foundMaxError = false;
    std::stringstream pinError;
    utl_IPinMLIter piter;
    utl_IREnumM1DIter valueItr(value, piter);

    // Validate path vs drive mode restriction
    for (piter = pins.Begin(); !piter.End() && !foundMaxError; ++piter)
    {
        const utl_PinSRec& pRec = (*piter);
        int instance = piter->GetInstance();
        int path = prConnectPath->GetCache(instance);
        // error if currently connected to a different path
        DIGITAL_DRV_MODE mode = (DIGITAL_DRV_MODE)*valueItr;
        if (!validDriveMode((DIGITAL_CONNECT_PATH)path, mode))
        {
            pinError << "  Pin: " << pRec.GetPinName()
                     << ", Site: " << pRec.GetSite()
                     << ", Resource: " << pRec.GetResourceName()
                     << ", current Connected Path: " << getConnectPathString(path)
                     << ", requested Drive mode: " << getDriveModeStr((DIGITAL_DRV_MODE)*valueItr) << std::endl;
            if (++numResourceError >= 5)
            {
                pinError << "..." << std::endl << std::endl;
                foundMaxError = true;
            }
        }
    }
    if (numResourceError != 0)
    {
        std::ostringstream msg;
        msg << UTL_PHX_HWTYPE_AT1x << ": Unable to perform DIGITAL.SetDriveMode() for one or more pins." << std::endl
            << "Valid Drive mode for the connected path CAN_DCL_TO_DUT is DRV_MODE_ON, and for the connected path LIN_DCL_TO_DUT are DRV_MODE_ON, DRV_MODE_OFF, DRV_MODE_HIGH, and DRV_MODE_LOW." << std::endl
            << "Violation detected for the following pins: " << std::endl
            << pinError.str().c_str();
        UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, "Pin", *propMgr->GetCurrentPins(), "Value", value, __FILE__, __LINE__);
        return false;
    }
    return true;
}

void PR_DRIVEMODE::Write(const utl_IPinML& pins, const DigitalDrvModeM1D& value)
{
    // Program new values to hw
    Core::HWContext& hwc(TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    if (value.GetDataConfig() == SV_SCALAR_S)
    {
        const DIGITAL_DRV_MODE drvMode(value.GetScalarValue());
        for (Core::SegmentRsrcIter segItr(pins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr)
        {
            reg.setResource(*segItr);
            int regValue = BuildValueForDriveMode(drvMode);
            reg.write(LDR_DRIVE_CSR, regValue);
        }
        SetCache(pins, value);
    }
    else
    {
        utl_IPinMLIter piter;
        utl_IREnumM1DIter valueItr(value, piter);
        for (piter = pins.Begin(); !piter.End(); ++piter)
        {
            int regValue = BuildValueForDriveMode((DIGITAL_DRV_MODE)(*valueItr));
            reg.setResource(piter->GetTesterBusResourceItem());
            reg.write(LDR_DRIVE_CSR, regValue);
            int instance = piter->GetInstance();
            prDriveMode->SetCache(instance, *valueItr);
        }
    }
    Phoenix::CpiStatusPooler status(hwc, "LIN_BUSY");
    status.append(pins.GetFilteredTesterBusResource(), AT1x_US_TIMEOUT);
    if (UTL_DataSeqManager::getInstance().IsSeqRecording())  hwc.usDelay().wait();
}


// *****************************************************************************
//

PR_LOADMODE::PR_LOADMODE(int maxChannels, DIGITAL_LOAD_MODE loadMode) :
    UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE> (DIGITAL_PR_LOADMODE,
        UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WRITE_ONLY), maxChannels, loadMode)
{
    AddConstraint( DIGITAL_LD_MODE_OFF);
    AddConstraint( DIGITAL_LD_MODE_RLOAD);
    AddConstraint( DIGITAL_LD_MODE_CLOAD);
    AddConstraint( DIGITAL_LD_MODE_RCLOAD);
}

bool PR_LOADMODE::Validate(const utl_IPinML& pins, const DigitalLoadModeM1D& value) const
{
    int numResourceError = 0;
    bool foundMaxError = false;
    std::stringstream pinError;
    utl_IPinMLIter piter;
    utl_IREnumM1DIter valueItr(value, piter);

    for (piter = pins.Begin(); !piter.End() && !foundMaxError; ++piter)
    {
        const utl_PinSRec& pRec = (*piter);
        int instance = piter->GetInstance();
        int curPath = prConnectPath->GetCache(instance);
        // error if currently connected to a different path
        DIGITAL_LOAD_MODE mode = (DIGITAL_LOAD_MODE) *valueItr;
        if (!validLoadMode(curPath, mode))
        {
            pinError << "  Pin: " << pRec.GetPinName()
                     << ", Site: " << pRec.GetSite()
                     << ", Resource: " << pRec.GetResourceName()
                     << ", current Connected Path: " << getConnectPathString(curPath)
                     << ", requested Load mode: " << getLoadModeStr((DIGITAL_LOAD_MODE) *valueItr) << std::endl;
            if (++numResourceError >= 5)
            {
                pinError << "..." << std::endl << std::endl;
                foundMaxError = true;
            }
        }
    }
    if (numResourceError != 0)
    {
        std::ostringstream msg;
        msg << UTL_PHX_HWTYPE_AT1x << ": Unable to perform DIGITAL.SetLoadMode() for one or more pins." << std::endl
            << "Valid Load mode for the connected path CAN_DCL_TO_DUT are LD_MODE_OFF, LD_MODE_RLOAD, LD_MODE_CLOAD and LD_MODE_RCLOAD and for the connected path LIN_DCL_TO_DUT is LD_MODE_RCLOAD." << std::endl
            << "Violation detected for the following pins: " << std::endl
            << pinError.str().c_str();
        UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, "Pin", *propMgr->GetCurrentPins(), "Value", value, __FILE__, __LINE__);
        return false;
    }
    return true;
}

void PR_LOADMODE::Write(const utl_IPinML& pins, const DigitalLoadModeM1D& value)
{
    int numResourceError = 0;
    bool foundMaxError = false;
    std::stringstream pinError;
    utl_IPinMLIter piter;
    utl_IREnumM1DIter valueItr(value, piter);
    bool needPolling = false;

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register& reg(hwc.getRegister());
    // Update cache and write to hardware
    for (piter = pins.Begin(); !piter.End(); ++piter)
    {
        int instance = piter->GetInstance();
        // save cache
        prLoadMode->SetCache(instance, *valueItr);
        int curPath = prConnectPath->GetCache(instance);

        // write to hardware if connected
        if (curPath != DIGITAL_CONNECT_OFF)
        {
            DIGITAL_LOAD_MODE lmode = (DIGITAL_LOAD_MODE) *valueItr;
            int rload = prRLoad->GetCache(instance);
            int cload = prCLoad->GetCache(instance);

            // build RCLoad hw value
            int regValue = BuildValueForRLoad(curPath, lmode, rload);
            regValue |= BuildValueForCLoad(curPath, lmode, cload);

            // Now Write to hw
            reg.setResource(piter->GetTesterBusResourceItem());
            reg.write((curPath == DIGITAL_LIN_DCL_TO_DUT) ? SW_LIN_RCLOAD : SW_CAN_RCLOAD, regValue);
            needPolling = true;
        }
    }
    if (needPolling)
    {
        Phoenix::CpiStatusPooler status(hwc, "SW_BUSY");
        status.append(pins.GetFilteredTesterBusResource(), AT1x_US_TIMEOUT);
        if (UTL_DataSeqManager::getInstance().IsSeqRecording())  hwc.usDelay().wait();
    }
}

} // namespace AT1x_DIGITAL



void AT1x_DIGITAL_DRIVER::InitializeProperties()
{
    using namespace AT1x_DIGITAL;
    int maxChannels = LTXC::Core::TesterBusIf().getUserSystemTranslator().getMaxPhysicalSlotsPerCage() * MAX_RESOURCES_PER_BOARD;
    
    // local properties, use for storing caches, not register
    prConnectPath  = new PR_CONNECT_PATH(maxChannels);
    prRLoad = new PR_RLOAD(maxChannels);
    prCLoad = new PR_CLOAD(maxChannels);
    RegisterProperty (prInit            = new PR_INITIALIZE());
    RegisterProperty (prLinConnectState = new PR_LIN_CONNECT_STATE(maxChannels));
    RegisterProperty (prCanConnectState = new PR_CAN_CONNECT_STATE(maxChannels));
    RegisterProperty (prConnectSetup    = new PR_CONNECT_SETUP());
    RegisterProperty (new PR_ALL(maxChannels));
    RegisterProperty (prVih             = new PR_VIH  (maxChannels));
    RegisterProperty (prVil             = new PR_VIL  (maxChannels));
    RegisterProperty (prVoh             = new PR_VOH  (maxChannels));
    RegisterProperty (prVol             = new PR_VOL  (maxChannels));
    RegisterProperty (prIoh             = new PR_IOH  (maxChannels));
    RegisterProperty (prIol             = new PR_IOL  (maxChannels));
    RegisterProperty (prVch             = new PR_VCH  (maxChannels));
    RegisterProperty (prVcl             = new PR_VCL  (maxChannels));
    RegisterProperty (prVref            = new PR_VREF (maxChannels));
    RegisterProperty (prIohr            = new PR_IOHR (maxChannels));
    RegisterProperty (prIolr            = new PR_IOLR (maxChannels));
    RegisterProperty (prRlv             = new PR_RLV  (maxChannels));
    RegisterProperty (prClv             = new PR_CLV  (maxChannels));
    RegisterProperty (prVohHys          = new PR_VOH_HYS  (maxChannels));
    RegisterProperty (prVolHys          = new PR_VOL_HYS  (maxChannels));
    RegisterProperty (prExecLevel       = new PR_EXEC_LEVELS (maxChannels));
    RegisterProperty (prDriveMode       = new PR_DRIVEMODE(maxChannels));
    RegisterProperty (prLoadMode        = new PR_LOADMODE(maxChannels));
}


//////////////////////////////////////////////////////////////////////////////////////////////////////////////////

int AT1x_DIGITAL_DRIVER::hwTypeAT1x = UTL_INVALID_HARDWARE_TYPE;

// AT1x_DIGITAL_DRIVER class
AT1x_DIGITAL_DRIVER::AT1x_DIGITAL_DRIVER() :
        UTL_DRIVER(DRIVER_NAME, "digital", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
    // Register all supported hardware types:
    hwTypeAT1x = RegisterHardwareType(UTL_PHX_HWTYPE_AT1x, UTL_PHX_HWTYPE_AT1x);
}

void AT1x_DIGITAL_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
    InitializeProperties();
    InitializeFixtureCal();
    propMgr = GetPropertyManager();

    ////////////////////////////////////////////////////////////////////////////
    // GDT
    RegisterGDTInstrument(new AT1x_DIGITAL_GDT::DIGITAL_GDT_Instrument(*propMgr, hwTypeAT1x));
}

void AT1x_DIGITAL_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
    OkayToUnload = true;
    UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, UTL_PHX_BOARD_NAME_AT1x);
}

////////////////////////////////////////////////////////////////////////////////
// Disconnects, initializes all caches, resets hardware for all AT1x pins in the current adapter board.
void AT1x_DIGITAL_DRIVER::init()
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::Resource const allAT1x(UTL_PHX_HWTYPE_AT1x);

    int clamp6vValue = DBG_CALSW_STATE_CLAMP_6_8V_WE;

    if (1)
    {
        const utl_HWAttr adapterBoardHwTypes = UTL_GetInternalPinML(TestProg.GetActiveAdapterboard().GetPinList()).GetHWTypes();
        UTL_RESOURCE_MANAGER * resourceManager = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("digital")->GetResourceManager();

        if (adapterBoardHwTypes.Contains(resourceManager->GetHardwareType("GX1")) || adapterBoardHwTypes.Contains(resourceManager->GetHardwareType("GX1_256")))
        {
            clamp6vValue = DBG_CALSW_STATE_CLAMP_6_8V_WE |DBG_CALSW_STATE_CLAMP_6_8V;
        }
    }

    if (allAT1x.any())
    {
        // Disable all AT1x resources from DIGITAL LIN and CAN subsystems, and reset all VIL, VIH, VOL, VHYS
        static std::string statusBusy("LIN_BUSY");
        for (LTXC::Core::SegmentRsrcIter segItr(allAT1x); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);
            reg.write(DBG_CALSW_STATE, clamp6vValue);
            reg.write(SW_DUT_CONNECT, SW_DUT_CONNECT_DIGITAL_LIN_WE | SW_DUT_CONNECT_DIGITAL_CAN_WE);
            reg.write(LDR_DAC_DRIVE_LVL_LO, LDR_DAC_DRIVE_LVL_LO_VAL_WE);
            reg.write(LDR_DAC_DRIVE_LVL_HI, LDR_DAC_DRIVE_LVL_HI_VAL_WE);
            reg.write(LDR_RX_VBUS_CENTER, LDR_RX_VBUS_CENTER_VAL_WE);
            reg.write(LDR_RX_VHYS, LDR_RX_VHYS_VAL_WE);
            Core::HwStatus::ItemPtr busy(reg.getStatusItem(statusBusy));
            Core::HwStatus::TagPtr tag(reg.getTag(0));
            tag->append(Core::HwStatus::Event(busy, Core::HwStatus::IsClear), AT1x_US_TIMEOUT);   // wait in us
            hwc.usDelay() |= tag.get();
        }
        RelayControl::getInstance()->InitializeAllCache(RelayControl::getInstance()->GetInitValue());
        // initialize all property cache to match the hardware, note that RLV,CLV, LOADMODE, DRVMODE are not need
        // to reset in hw as LIN and CAN Subsystem are disconnect, when they are connect the init cache will be used to set
        for (int idx = GetPropertiesNum(); --idx >= 0;) {
            if (GetProperty(idx))
                GetProperty(idx)->InitializeCache();
        }
    }
}


void AT1x_DIGITAL_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
    switch (event)
    {
        case UTL_DRIVER_EVENT_PRE_FIXTURE_CAL:
            ProccessFixtureCalEvent(FIXTURE_CAL_SWITCH_COMMAND_SAVE | FIXTURE_CAL_SWITCH_COMMAND_OPEN);
            break;
        case UTL_DRIVER_EVENT_POST_FIXTURE_CAL:
            ProccessFixtureCalEvent(FIXTURE_CAL_SWITCH_COMMAND_RESTORE);
            break;
        case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
            init();
            break;
        case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
            break;
        case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
            break;
        case UTL_DRIVER_EVENT_PROGRAM_START:  // = SOT
            break;
        case UTL_DRIVER_EVENT_END_OF_TEST: // = EOT
            break;
        case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:  // handled by phx_system
            break;
        case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
            case UTL_DRIVER_EVENT_POWER_CYCLED:  // N/A
        default:
            break;
    }
}

