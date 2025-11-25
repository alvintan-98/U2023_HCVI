////////////////////////////////////////////////////////////////////////////////
//  AT1x_MTX physical driver

#include "at1x_mtx.h"
#include "at1x_mtx_gdt.h"
#include <config/phx_at1x/at1xGlobals.h>
#include <target_name.h>
#include <core/testerbus/manager/TesterBusIf.h>
#include <utl_PinML.h>

#include <dev/UTLDigitalSupport.h>
#include <support_lib/at1x/relay_control/at1xRelayControl.h>

#include <algorithm>
#include <cmath>

using namespace LTXC;
using namespace Core;
using namespace UTL;
using namespace std;
using namespace LTXC::Cosmos;
using namespace LTXC::PHX_AT1x;
using namespace LTXC::PHX_AT1x::SEG1::CHEZ;
using namespace AT1x_RELAY_CONTROL;

////////////////////////////////////////////////////////////////////////////////
//
#define USE_SERIALIZERS 0

////////////////////////////////////////////////////////////////////////////////
//
namespace AT1x_MTX
{
UTL_DELAY_MANAGER *delayMgr = UTL_DELAY_MANAGER::GetDelayManager();
UTL_PROPERTY_MANAGER *propMgr;
UTL_DRIVER *driverInstance;

//  AT1x_TMU is a plug-in driver.  It is loaded by our instrument ConfigDriver.
Factory::Factory() :
        UTL_DRIVER_MANAGER::PluginFactory<MTX_DRIVER>(DRIVER_NAME)
{
    propMgr = getPropertyManager();
}

Factory::~Factory()
{
    /* Intentionally left blank */
}

Factory myFac;

////////////////////////////////////////////////////////////////////////////////
//

PinPairs pinPairs;
///////////////////////////////////////////////////////////////////////////////
//
MTX_PR_PATH_CONNECT::MTX_PR_PATH_CONNECT() :
        UTL_PROPERTY_STRUCT_PINML(MATRIX_PR_PATH_CONNECT, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE))
{
    /* Intentionally left blank */
}

///////////////////////////////////////////////////////////////////////////////
//
bool MTX_PR_PATH_CONNECT::Validate(const utl_IPinML& pins1, UTL_GENERIC_STRUCT const &value) const  //
{
    UTL_MATRIX_PATH_CONNECT_STRUCT const &st = static_cast<UTL_MATRIX_PATH_CONNECT_STRUCT const &>(value);

    utl_IPinML pins2 = UTL_GetInternalPinML(st.Pins);

    if (st.State[ActiveSites.Begin().GetValue()][0] != false)
    {
        stringstream s;
        s << instrument ": " << " Unsupported value \"true\" passed as \"Overlay\" parameter to MATRIX.Connect() API."
          << " The " instrument " supports Overlay = false only." << endl;
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
        return false;
    }

    if (pins1.GetNumPins() != pins2.GetNumPins() or pins1.GetNumSites() != pins2.GetNumSites())
    {
        stringstream s;
        s << instrument ": " << " Dimensions of \"PinA\" and \"PinB\" passed as parameters to MATRIX.Connect() API are mismatched. Number of sites/pins: \"PinA\"=" << pins1.GetNumSites() << "/" << pins1.GetNumPins()
          << ", \"PinB\"=" << pins2.GetNumSites() << "/" << pins2.GetNumPins();
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
        return false;
    }

    for (utl_IPinMLIter piter = pins1.Begin(); !piter.End(); ++piter)
    {
        SITE siteNo = piter->GetSite();
        int pinIndex = piter->GetPinIndex();
        utl_PinSRec srec2 = pins2.GetPinRec(siteNo, pinIndex);

        if (piter->GetHardwareType() != MTX_DRIVER::mHwType)
        {
            stringstream s;
            s << instrument ": " << " Invalid pin \"" << piter->GetPinName() << "\" passed as \"PinA\" parameter to MATRIX.Connect() API."
              << " This pin is valid for \"PinB\" parameter only." << endl;
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            return false;
        }

        if (srec2.GetHardwareType() == MTX_DRIVER::mHwType)
        {
            stringstream s;
            s << instrument ": " << " Invalid pin \"" << srec2.GetPinName() << "\" passed as \"PinB\" parameter to MATRIX.Connect() API."
              << " This pin is valid for \"PinA\" parameter only." << endl;
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            return false;
        }

        if (piter->GetBoardSlot() != srec2.GetBoardSlot() or piter->GetBoardChannel() != srec2.GetBoardChannel())
        {
            stringstream s;
            s << instrument ": " << " Matrix connection of AT_# resource is only allowed with corresponding AT_#_DIGITAL or AT_#_DC resource (same slot, channel). Non-compatible pin-pair detected for Site: " << siteNo << " for pins " << piter->GetPinName() << " and " << srec2.GetPinName() << " passed to MATRIX.Connect() API." << endl;
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            return false;
        }
    }
    return true;
}

///////////////////////////////////////////////////////////////////////////////
//
void MTX_PR_PATH_CONNECT::Write(const utl_IPinML& pins1, UTL_GENERIC_STRUCT const &value)
{
    UTL_MATRIX_PATH_CONNECT_STRUCT const &st = static_cast<UTL_MATRIX_PATH_CONNECT_STRUCT const &>(value);
    utl_IPinML pins2 = UTL_GetInternalPinML(st.Pins);

    for (utl_IPinMLIter piter = pins1.Begin(); !piter.End(); ++piter)
    {
        utl_PinSRec srec2 = pins2.GetPinRec(piter->GetSite(), piter->GetPinIndex());

        pinPairs[piter->GetInstance()] = make_pair(piter->GetPinName(), srec2.GetPinName());

        if (srec2.GetHardwareType() == MTX_DRIVER::mDigitalHwType) RelayControl::getInstance()->markForConnect(piter, SUBSYS_DIGITAL);
        if (srec2.GetHardwareType() == MTX_DRIVER::mDcHwType) RelayControl::getInstance()->markForConnect(piter, SUBSYS_DC);
    }
    RelayControl::getInstance()->syncRelays(pins1);
}

///////////////////////////////////////////////////////////////////////////////
//
void MTX_PR_PATH_CONNECT::Read(const utl_IPinML& pins1, UTL_GENERIC_STRUCT &value)
{
    UTL_MATRIX_PATH_CONNECT_STRUCT &st = static_cast<UTL_MATRIX_PATH_CONNECT_STRUCT &>(value);
    utl_IPinML pins2 = UTL_GetInternalPinML(st.Pins);

    for (utl_IPinMLIter piter = pins1.Begin(); !piter.End(); ++piter)
    {
        SITE siteNo = piter->GetSite();
        int instance = piter->GetInstance();
        int pinIndex = piter->GetPinIndex();
        CONNECT_STATE connectState = CONNECT_OFF;

        const utl_PinSRec srec2 = pins2.GetPinRec(siteNo, pinIndex);

        if (piter->GetBoardSlot() == srec2.GetBoardSlot() and piter->GetBoardChannel() == srec2.GetBoardChannel())
        {
            if ((RelayControl::getInstance()->GetCache(instance) & SUBSYS_DC) and (srec2.GetHardwareType() == MTX_DRIVER::mDcHwType)) connectState = CONNECT_ON;
            if ((RelayControl::getInstance()->GetCache(instance) & SUBSYS_DIGITAL) and (srec2.GetHardwareType() == MTX_DRIVER::mDigitalHwType)) connectState = CONNECT_ON;
        }
        st.State[siteNo][pinIndex] = connectState;
    }
}

///////////////////////////////////////////////////////////////////////////////
//
MTX_PR_LEAF_OPEN_CLOSE::MTX_PR_LEAF_OPEN_CLOSE() :
        UTL_PROPERTY_STRUCT_PINML(MATRIX_PR_LEAF_OPEN_CLOSE, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE))
{
    /* Intentionally left blank */
}

///////////////////////////////////////////////////////////////////////////////
//
bool MTX_PR_LEAF_OPEN_CLOSE::Validate(const utl_IPinML& pins, UTL_GENERIC_STRUCT const &value) const  //
{
    UTL_MATRIX_PATH_CONNECT_STRUCT const &st = static_cast<UTL_MATRIX_PATH_CONNECT_STRUCT const &>(value);

    if (st.State[ActiveSites.Begin().GetValue()][0] == CONNECT_ON)
    {
        for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
        {
            if (piter->GetHardwareType() == MTX_DRIVER::mHwType)
            {
                stringstream s;
                s << instrument ": " << " Invalid pin \"" << piter->GetPinName() << "\" passed as \"Pins\" parameter to MATRIX.Connect() API." << endl;
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                return false;
            }
        }
    }
    else
    {
        for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
        {
            if (piter->GetHardwareType() == MTX_DRIVER::mHwType)
            {
                stringstream s;
                s << instrument ": " << " Invalid pin \"" << piter->GetPinName() << "\" passed as \"Pins\" parameter to MATRIX.Disconnect() API together with \"Clean\" parameter = false." << endl;
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                return false;
            }
        }
    }
    return true;
}

///////////////////////////////////////////////////////////////////////////////
//
void MTX_PR_LEAF_OPEN_CLOSE::Write(const utl_IPinML& pins, UTL_GENERIC_STRUCT const &value)
{
    UTL_MATRIX_PATH_CONNECT_STRUCT const &st = static_cast<UTL_MATRIX_PATH_CONNECT_STRUCT const &>(value);

    switch (st.State[ActiveSites.Begin().GetValue()][0])
    {
        case CONNECT_OFF:

            for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
            {
                pinPairs.erase(piter->GetInstance());
                if (piter->GetHardwareType() == MTX_DRIVER::mDigitalHwType) RelayControl::getInstance()->markForDisconnect(piter, SUBSYS_DIGITAL, false);
                if (piter->GetHardwareType() == MTX_DRIVER::mDcHwType) RelayControl::getInstance()->markForDisconnect(piter, SUBSYS_DC, false);
            }
            break;

        case CONNECT_ON:  //

            for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
            {
                pinPairs[piter->GetInstance()] = make_pair(StringS(""), piter->GetPinName());
                if (piter->GetHardwareType() == MTX_DRIVER::mDigitalHwType) RelayControl::getInstance()->markForConnect(piter, SUBSYS_DIGITAL);
                if (piter->GetHardwareType() == MTX_DRIVER::mDcHwType) RelayControl::getInstance()->markForConnect(piter, SUBSYS_DC);
            }
            break;
    }

    RelayControl::getInstance()->syncRelays(pins);
}

///////////////////////////////////////////////////////////////////////////////
//
void MTX_PR_LEAF_OPEN_CLOSE::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT &value)
{
    UTL_MATRIX_PATH_CONNECT_STRUCT const &st = static_cast<UTL_MATRIX_PATH_CONNECT_STRUCT &>(value);

    for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
    {
        unsigned int connectedSubSystems = RelayControl::getInstance()->GetCache(piter->GetInstance());

        if ((connectedSubSystems & SUBSYS_DC) and (piter->GetHardwareType() == MTX_DRIVER::mDcHwType)) st.State[piter->GetSite()][piter->GetPinIndex()] = CONNECT_ON;
        else if ((connectedSubSystems & SUBSYS_DIGITAL) and (piter->GetHardwareType() == MTX_DRIVER::mDigitalHwType)) st.State[piter->GetSite()][piter->GetPinIndex()] = CONNECT_ON;
        else st.State[piter->GetSite()][piter->GetPinIndex()] = CONNECT_OFF;
    }
}

///////////////////////////////////////////////////////////////////////////////
//
MTX_PR_INITIALIZE::MTX_PR_INITIALIZE() :
        UTL_PROPERTY_INT_PINML(MATRIX_PR_INITIALIZE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE))
{
    /* Intentionally left blank */
}

void MTX_PR_INITIALIZE::Write(const utl_IPinML& pins, const int& value)
{
    RelayControl::getInstance()->markForDisconnect(pins, SUBSYS_DIGITAL | SUBSYS_DC, false);
    RelayControl::getInstance()->syncRelays(pins);
}

////////////////////////////////////////////////////////////////////////////////
// AT1x_DRIVER class
////////////////////////////////////////////////////////////////////////////////

int MTX_DRIVER::mHwType;
int MTX_DRIVER::mDigitalHwType;
int MTX_DRIVER::mDcHwType;

////////////////////////////////////////////////////////////////////////////////
//
MTX_DRIVER::MTX_DRIVER() :
        UTL_DRIVER(DRIVER_NAME, "matrix", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
    // Register all supported hardware types:
    mDigitalHwType = RegisterHardwareType(UTL_PHX_HWTYPE_AT1x_DIGITAL);

    // Register all supported hardware types:
    mDcHwType = RegisterHardwareType(UTL_PHX_HWTYPE_AT1x_DC);

    // Register all supported hardware types:
    mHwType = RegisterHardwareType(UTL_PHX_HWTYPE_AT1x);
}

////////////////////////////////////////////////////////////////////////////////
//
void MTX_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
    int const RESOURCE_CHANNEL_OFFSET = 1;
    // Determine tester type. Must be done only after board inventory in UTLDriverManager::bootTP()
    if (Core::TesterBusIf().getSystemConfiguratorName().empty()) return;  // no tester type found (when no user_config)

    int const maxChannels(LTXC::Core::TesterBusIf().getUserSystemTranslator().getMaxPhysicalSlotsPerCage() * MAX_RESOURCES_PER_BOARD);

    UTL_RESOURCE_DESCRIPTOR* resourceDescriptor;

    if (UTL_DRIVER_MODE_RUNTIME == mode)
    {
        char const * const PREFIX = "AT";
        char const * const SUFFIX = "DIGITAL";

        // Register the resource descriptor:
        //resourceDescriptor = new UTL_RESOURCE_DESCRIPTOR(UTL_PHX_HWTYPE_AT1x_DIGITAL, MAX_RESOURCES_PER_BOARD, 1, RESOURCE_CHANNEL_OFFSET, EVc_LogicPin, PINTYPE_RESOURCE_PIN);
        resourceDescriptor = new UTL_RESOURCE_ANALOG_DESCRIPTOR(UTL_PHX_HWTYPE_AT1x_DIGITAL, MAX_RESOURCES_PER_BOARD, 1, RESOURCE_CHANNEL_OFFSET, EVc_AnalogPin, PINTYPE_RESOURCE_PIN);

        UTL_RESOURCE_BOARD_INFO boardInfo;
        boardInfo.HardwareType = mDigitalHwType;
        boardInfo.BoardName = UTL_PHX_BOARD_NAME_AT1x;
        boardInfo.PartNumber = "979-1697";
        boardInfo.Revision = "";
        boardInfo.MinVariation = 0;
        boardInfo.MaxVariation = 255;
        resourceDescriptor->AddHardwareType(mDigitalHwType, boardInfo);
        resourceDescriptor->SetPrefix(PREFIX);
        resourceDescriptor->SetSuffix(SUFFIX);
        RegisterResource(resourceDescriptor);
    }

    if (UTL_DRIVER_MODE_RUNTIME == mode)
    {
        char const * const PREFIX = "AT";
        char const * const SUFFIX = "DC";

        // Register the resource descriptor:
        //resourceDescriptor = new UTL_RESOURCE_DESCRIPTOR(UTL_PHX_HWTYPE_AT1x_DC, MAX_RESOURCES_PER_BOARD, 1, RESOURCE_CHANNEL_OFFSET, EVc_LogicPin, PINTYPE_RESOURCE_PIN);
        resourceDescriptor = new UTL_RESOURCE_ANALOG_DESCRIPTOR(UTL_PHX_HWTYPE_AT1x_DC, MAX_RESOURCES_PER_BOARD, 1, RESOURCE_CHANNEL_OFFSET, EVc_AnalogPin, PINTYPE_RESOURCE_PIN);
        UTL_RESOURCE_BOARD_INFO boardInfo;
        boardInfo.HardwareType = mDcHwType;
        boardInfo.BoardName = UTL_PHX_BOARD_NAME_AT1x;
        boardInfo.PartNumber = "979-1697";
        boardInfo.Revision = "";
        boardInfo.MinVariation = 0;
        boardInfo.MaxVariation = 255;
        resourceDescriptor->AddHardwareType(mDcHwType, boardInfo);
        resourceDescriptor->SetPrefix(PREFIX);
        resourceDescriptor->SetSuffix(SUFFIX);
        RegisterResource(resourceDescriptor);
    }

    // Register properties here.
    RegisterProperty(new MTX_PR_PATH_CONNECT());
    RegisterProperty(new MTX_PR_LEAF_OPEN_CLOSE());
    RegisterProperty(new MTX_PR_INITIALIZE());

    ////////////////////////////////////////////////////////////////////////////
    // GDT
    RegisterGDTInstrument(new MTX_GDT_Instrument(*propMgr, mHwType));
}

////////////////////////////////////////////////////////////////////////////////
void MTX_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
    OkayToUnload = true;
    // BoardIDs is defined in the driver base class.
    UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, UTL_PHX_BOARD_NAME_AT1x);
}


////////////////////////////////////////////////////////////////////////////////
// Disconnects, resets hardware for all AT1x pins, initializes all caches in the current adapter board.
void MTX_DRIVER::init()
{
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    const Core::Resource allResources(UTL_PHX_HWTYPE_AT1x);

    for (Core::SegmentRsrcIter segIter(allResources); !segIter.atEnd(); ++segIter)
    {
        reg.setResource(*segIter);
        reg.write(SW_DUT_CONNECT, SW_DUT_CONNECT_MATRIX_DC_WE | SW_DUT_CONNECT_MATRIX_DIGITAL_WE);
        reg.setResource(segIter.getFirstResourceItem());
        Core::HwStatus::TagPtr tag(reg.getTag(0));
        tag->append(Core::HwStatus::Event(reg.getStatusItem("SW_BUSY"), Core::HwStatus::IsClear), 500000);
        hwc.usDelay() |= tag.get();
    }

    RelayControl::getInstance()->InitializeAllCache(RelayControl::getInstance()->GetInitValue());
    pinPairs.clear();
}

////////////////////////////////////////////////////////////////////////////////
//
void MTX_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
    switch (event)
    {
        case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
            init();
            break;

        case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
            break;

        case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
            break;

        case UTL_DRIVER_EVENT_PROGRAM_START:  // = SOT
            break;

        case UTL_DRIVER_EVENT_END_OF_TEST:  // = EOT
            /* */// initialize property cache to match the hardware
            break;

        case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:  // handled by phx_system
            break;

        case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:  // N/A
            break;

        case UTL_DRIVER_EVENT_POWER_CYCLED:  // N/A
            break;
        default:
            break;
    }
}

}
