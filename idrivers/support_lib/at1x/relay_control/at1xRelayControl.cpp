#include <config/phx_at1x/at1xGlobals.h>
#include <core/testerbus/manager/TesterBusIf.h>
#include <core/testerbus/manager/ThreadInfo.h>
#include <sstream>
#include <string>

#include "at1xRelayControl.h"

using namespace LTXC;
using namespace Core;
using namespace UTL;
using namespace std;
using namespace LTXC::Cosmos;
using namespace LTXC::PHX_AT1x;
using namespace LTXC::PHX_AT1x::SEG1::CHEZ;

namespace AT1x_RELAY_CONTROL
{
////////////////////////////////////////////////////////////////////////////////
//
RelayControl::RelayControl(int maxChannels) :
        UTL_PROPERTY_UNSIGNED_PM1D(0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_WRITE), maxChannels, SUBSYS_NONE)
{
    weBits.resize(maxChannels);
    fill(weBits.begin(), weBits.end(), 0);
}
//////////////////////////////////////////////////////////////////////////////////
//
void RelayControl::Read(const utl_IPinML& pins, UnsignedM1D& value)
{
    utl_IPinMLIter piter;
    utl_IRWUnsignedM1DIter valueIter(value, piter);
    Register &reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();
    for (piter = pins.Begin(); !piter.End(); ++piter)
    {
        reg.setResource(piter->GetTesterBusResourceItem());
        *valueIter = reg.read(SW_DUT_CONNECT);
    }
}


unsigned int RelayControl::Read(LTXC::Core::HWContext &hwc) const
{
    // Get will only has one resource in the context; Caller will be responsible for filling this info
    Core::Register &reg(hwc.getRegister());
    const Core::ResourceItem &ritem(hwc.getResource().getFirstResourceItem());
    reg.setResource(ritem);
    return reg.read(SW_DUT_CONNECT);
}

//////////////////////////////////////////////////////////////////////////////////
//
RelayControl* RelayControl::getInstance()
{
    static RelayControl* prRelayControl = new RelayControl(LTXC::Core::TesterBusIf().getUserSystemTranslator().getMaxPhysicalSlotsPerCage() * MAX_RESOURCES_PER_BOARD);
    return prRelayControl;
}

std::map<uint32_t, uint32_t> RelayControl::subsysWeBits = {

//
        { SUBSYS_TMU /*       */, SW_DUT_CONNECT_TMU_WFMS_WE },
        { SUBSYS_LIN_DCL /*   */, SW_DUT_CONNECT_DIGITAL_LIN_WE },
        { SUBSYS_CAN_DCL /*   */, SW_DUT_CONNECT_DIGITAL_CAN_WE },
        { SUBSYS_DIGITAL /*   */, SW_DUT_CONNECT_MATRIX_DIGITAL_WE },
        { SUBSYS_DC /*        */, SW_DUT_CONNECT_MATRIX_DC_WE },
        { SUBSYS_VI /*        */, SW_DUT_CONNECT_VI_BDMS_WE },
        { SUBSYS_DISCHARGE /* */, SW_DUT_CONNECT_VI_DISCHARGE_WE },
        { SUBSYS_TRANSIENT /* */, SW_DUT_CONNECT_VI_TRANSIENT_WE }
};

std::map<uint32_t, uint32_t> RelayControl::andMask = {
        //                        SUBSYS_TMU   SUBSYS_LIN_DCL   SUBSYS_CAN_DCL   SUBSYS_DIGITAL   SUBSYS_DC   SUBSYS_VI   SUBSYS_DISCHARGE   SUBSYS_TRANSIENT
        { SUBSYS_TMU /*       */, /*     */0 | /*         */0 | /*         */0 | /*         */0 | SUBSYS_DC | SUBSYS_VI | SUBSYS_DISCHARGE | /*           */0 },
        { SUBSYS_LIN_DCL /*   */, /*     */0 | /*         */0 | SUBSYS_CAN_DCL | SUBSYS_DIGITAL | SUBSYS_DC | SUBSYS_VI | SUBSYS_DISCHARGE | /*           */0 },
        { SUBSYS_CAN_DCL /*   */, /*     */0 | SUBSYS_LIN_DCL | /*         */0 | /*         */0 | SUBSYS_DC | SUBSYS_VI | SUBSYS_DISCHARGE | /*           */0 },
        { SUBSYS_DIGITAL /*   */, /*     */0 | SUBSYS_LIN_DCL | /*         */0 | /*         */0 | SUBSYS_DC | SUBSYS_VI | SUBSYS_DISCHARGE | /*           */0 },
        { SUBSYS_DC /*        */, SUBSYS_TMU | SUBSYS_LIN_DCL | SUBSYS_CAN_DCL | SUBSYS_DIGITAL | /*    */0 | SUBSYS_VI | SUBSYS_DISCHARGE | /*           */0 },
        { SUBSYS_VI /*        */, SUBSYS_TMU | SUBSYS_LIN_DCL | SUBSYS_CAN_DCL | SUBSYS_DIGITAL | SUBSYS_DC | /*    */0 | SUBSYS_DISCHARGE | /*           */0 },
        { SUBSYS_DISCHARGE /* */, SUBSYS_TMU | SUBSYS_LIN_DCL | SUBSYS_CAN_DCL | SUBSYS_DIGITAL | SUBSYS_DC | SUBSYS_VI | /*           */0 | /*           */0 },
        { SUBSYS_TRANSIENT /* */, /*     */0 | /*         */0 | /*         */0 | /*         */0 | /*    */0 | /*    */0 | /*           */0 | /*           */0 }
};

std::map<uint32_t, uint32_t> RelayControl::orMask = {
        //                        SUBSYS_TMU   SUBSYS_LIN_DCL   SUBSYS_CAN_DCL   SUBSYS_DIGITAL   SUBSYS_DC   SUBSYS_VI   SUBSYS_DISCHARGE   SUBSYS_TRANSIENT
        { SUBSYS_TMU /*       */, SUBSYS_TMU | /*         */0 | /*         */0 | /*         */0 | /*    */0 | /*    */0 | /*           */0 | /*           */0 },
        { SUBSYS_LIN_DCL /*   */, /*     */0 | SUBSYS_LIN_DCL | /*         */0 | /*         */0 | /*    */0 | /*    */0 | /*           */0 | /*           */0 },
        { SUBSYS_CAN_DCL /*   */, /*     */0 | /*         */0 | SUBSYS_CAN_DCL | /*         */0 | /*    */0 | /*    */0 | /*           */0 | /*           */0 },
        { SUBSYS_DIGITAL /*   */, /*     */0 | /*         */0 | /*         */0 | SUBSYS_DIGITAL | /*    */0 | /*    */0 | /*           */0 | /*           */0 },
        { SUBSYS_DC /*        */, /*     */0 | /*         */0 | /*         */0 | /*         */0 | SUBSYS_DC | /*    */0 | /*           */0 | /*           */0 },
        { SUBSYS_VI /*        */, /*     */0 | /*         */0 | /*         */0 | /*         */0 | /*    */0 | SUBSYS_VI | /*           */0 | /*           */0 },
        { SUBSYS_DISCHARGE /* */, /*     */0 | /*         */0 | /*         */0 | /*         */0 | /*    */0 | /*    */0 | SUBSYS_DISCHARGE | /*           */0 },
        { SUBSYS_TRANSIENT /* */, /*     */0 | /*         */0 | /*         */0 | /*         */0 | /*    */0 | /*    */0 | /*           */0 | SUBSYS_TRANSIENT }
};

std::map<uint32_t, std::string> subsysName = {
        //
        { SUBSYS_TMU /*       */, "TMU - Waveform Measurement" },
        { SUBSYS_LIN_DCL /*   */, "DIGITAL - LIN DCL" },
        { SUBSYS_CAN_DCL /*   */, "DIGITAL - CAN Loads" },
        { SUBSYS_DIGITAL /*   */, "MATRIX - DIGITAL Pass Through" },
        { SUBSYS_DC /*        */, "MATRIX - DC Pass Through" },
        { SUBSYS_VI /*        */, "VI - Leakage Measurement" },
        { SUBSYS_DISCHARGE /* */, "VI - Discharge" }
};

uint32_t numBits(uint32_t subSystems)
{
    uint32_t num = 0;
    while (subSystems)
    {
        num += 1;
        subSystems &= subSystems - 1;
    }
    return num;
}

string subSystemsNameList(uint32_t subSystems)
{
    stringstream s;
    static vector<uint32_t> subsysList = { SUBSYS_TMU, SUBSYS_LIN_DCL, SUBSYS_CAN_DCL, SUBSYS_DIGITAL, SUBSYS_DC, SUBSYS_VI, SUBSYS_DISCHARGE };
    uint32_t numSubsystemsTotal = numBits(subSystems);
    uint32_t numSubsystemsRemaining = numSubsystemsTotal;

    if (numSubsystemsRemaining)
    {
        for (vector<uint32_t>::const_iterator it = subsysList.begin(); it != subsysList.end(); ++it)
        {
            uint32_t subSystem = *it;
            if (subSystems & subSystem)
            {
                s << "'" << subsysName[subSystem] << "'";

                numSubsystemsRemaining -= 1;
                if (numSubsystemsRemaining == 1)
                {
                    if (numSubsystemsTotal == 2) s << " and ";
                    else s << ", and ";
                }
                else if (numSubsystemsRemaining > 1) s << ", ";
            }
        }
    }
    return s.str();
}

bool RelayControl::Validate(const utl_PinSRec* srec, int subSystem)
{
    int instance = srec->GetInstance();
    uint32_t master = 0;
    uint32_t slave = 0;

    switch (subSystem)
    {
        case SUBSYS_DISCHARGE:  //
        case SUBSYS_VI:  //
        case SUBSYS_DC:  //
        case SUBSYS_LIN_DCL:  //
            slave = GetCache(instance ^ 1) & SUBSYS_CAN_DCL & ~SUBSYS_TRANSIENT;
            break;

        case SUBSYS_CAN_DCL:
            slave = GetCache(instance ^ 1) & andMask[subSystem] & ~SUBSYS_TRANSIENT;
            break;
    }

    master = GetCache(instance) & andMask[subSystem] & ~SUBSYS_TRANSIENT;

    if (master or slave)
    {
        stringstream s;

        if (master)
        {
            s << "AT1x: Connection of subsystem '" << subsysName[subSystem] << "' for pin = '" << srec->GetPinName() << "', Site = '" << srec->GetSite() << "' causes automatic disconnection of following subsystems: ";
            s << subSystemsNameList(master) << "." << endl;
        }

        if (slave)
        {
            s << "AT1x: Connection of subsystem '" << subsysName[subSystem] << "' for pin = '" << srec->GetPinName() << "', Site = '" << srec->GetSite() << "' causes automatic disconnection of following subsystems: ";
            s << subSystemsNameList(slave) << " on it's neighboring odd/even pair." << endl;
        }

        UTL_ReportExtValidationWarning(s.str().c_str());
    }

    return !(master or slave);
}

//////////////////////////////////////////////////////////////////////////////////
//
void RelayControl::markForConnect(const utl_PinSRec* srec, int subSystem)
{
    if (UTL_DRIVER_MANAGER::IsExtendedValidation()) Validate(srec, subSystem);

    int instance = srec->GetInstance();

    switch (subSystem)
    {
        case SUBSYS_DISCHARGE:  //
        case SUBSYS_VI:  //
        case SUBSYS_DC:  //
        case SUBSYS_LIN_DCL:  //
            SetCache(instance ^ 1, GetCache(instance ^ 1) & ~(SUBSYS_CAN_DCL));
            break;

        case SUBSYS_CAN_DCL:
            SetCache(instance ^ 1, (GetCache(instance ^ 1) & ~andMask[subSystem]) | orMask[subSystem]);
            break;
    }
    weBits[instance] |= subsysWeBits[subSystem];
    SetCache(instance, (GetCache(instance) & ~andMask[subSystem]) | orMask[subSystem]);
}


//////////////////////////////////////////////////////////////////////////////////
//
void RelayControl::markForDisconnect(const utl_PinSRec* srec, int subSystem, bool instrToMatrixOnly)
{
    int instance = srec->GetInstance();
    if (instrToMatrixOnly)
    {
        if (subSystem & SUBSYS_CAN_DCL) SetCache(instance ^ 1, (GetCache(instance ^ 1) & ~subSystem));
        SetCache(instance, GetCache(instance) & ~subSystem);
        weBits[instance] |= subsysWeBits[subSystem];
    }
    else
    {
        if (subSystem & SUBSYS_CAN_DCL) SetCache(instance ^ 1, GetCache(instance ^ 1) & ~(SUBSYS_CAN_DCL));
        SetCache(instance, GetCache(instance) & ~(subSystem | SUBSYS_DIGITAL | SUBSYS_DC));
        weBits[instance] |= (subsysWeBits[subSystem] | subsysWeBits[SUBSYS_DIGITAL] | subsysWeBits[SUBSYS_DC]);
    }
}

//////////////////////////////////////////////////////////////////////////////////
//
void RelayControl::markForDisconnect(const utl_IPinML& pins, int subSystem, const bool instrToMatrixOnly)
{
    for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
    {
        markForDisconnect(piter, subSystem, instrToMatrixOnly);
    }
}

//////////////////////////////////////////////////////////////////////////////////
//

void RelayControl::Wait(const utl_IPinML& pins)
{
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter segIter(pins.GetFilteredTesterBusResource()); !segIter.atEnd(); ++segIter)
    {

        reg.setResource(segIter.getFirstResourceItem());
        Core::HwStatus::ItemPtr busy(reg.getStatusItem("SW_BUSY"));
        Core::HwStatus::TagPtr tag(reg.getTag(0));
        tag->append(Core::HwStatus::Event(busy, Core::HwStatus::IsClear), 500000);   // wait in us
        hwc.usDelay() |= tag.get();
    }

    if (UTL_DataSeqManager::getInstance().IsSeqRecording()) hwc.usDelay().wait();
}

//////////////////////////////////////////////////////////////////////////////////
//
void RelayControl::syncRelays(const utl_IPinML& pins)
{

    Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());

    std::map<int, Resource> regValues;

    for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
    {
        int instance = piter->GetInstance();
        int connectedSubsystems = GetCache(instance);
        regValues[weBits[instance] | connectedSubsystems] |= piter->GetTesterBusResourceItem();
        weBits[instance] = 0;  // clear write enable bits as we are done using it
    }

    for (std::map<int, Resource>::const_iterator it = regValues.begin(); it != regValues.end(); ++it)
    {
        unsigned int scalar = it->first;
        for (Core::SegmentRsrcIter segIter(it->second); !segIter.atEnd(); ++segIter)
        {
            reg.setResource(*segIter);
            reg.write(SW_DUT_CONNECT, scalar);
        }
    }
    Wait(pins);
}

//////////////////////////////////////////////////////////////////////////////////
//
void RelayControl::Connect(const utl_IPinML& pins, int subSystem)
{

    if (UTL_DRIVER_MANAGER::IsExtendedValidation())
    {
        for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
            Validate(piter, subSystem);
    }

    Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());

    for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
    {
        int instance = piter->GetInstance();

        switch (subSystem)
        {
            case SUBSYS_DISCHARGE:  //
            case SUBSYS_VI:  //
            case SUBSYS_DC:  //
            case SUBSYS_LIN_DCL:  //
                SetCache(instance ^ 1, GetCache(instance ^ 1) & ~(SUBSYS_CAN_DCL));
                break;

            case SUBSYS_CAN_DCL:
                SetCache(instance ^ 1, (GetCache(instance ^ 1) & ~andMask[subSystem]) | orMask[subSystem]);
                break;
        }
        SetCache(instance, (GetCache(instance) & ~andMask[subSystem]) | orMask[subSystem]);
    }

    for (Core::SegmentRsrcIter segIter(pins.GetFilteredTesterBusResource()); !segIter.atEnd(); ++segIter)
    {
        reg.setResource(*segIter);
        reg.write(SW_DUT_CONNECT, subsysWeBits[subSystem] | subSystem);
    }
    Wait(pins);
}

//////////////////////////////////////////////////////////////////////////////////
//
void RelayControl::Disconnect(const utl_IPinML& pins, int subSystem, bool instrToMatrixOnly)
{
    Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());

    for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
    {
        int instance = piter->GetInstance();
        if (instrToMatrixOnly)
        {
            if (subSystem & SUBSYS_CAN_DCL) SetCache(instance ^ 1, (GetCache(instance ^ 1) & ~subSystem));
            SetCache(instance, GetCache(instance) & ~subSystem);
        }
        else
        {
            if (subSystem & SUBSYS_CAN_DCL) SetCache(instance ^ 1, GetCache(instance ^ 1) & ~(SUBSYS_CAN_DCL));
            SetCache(instance, GetCache(instance) & ~(subSystem | SUBSYS_DIGITAL | SUBSYS_DC));
        }
    }

    for (Core::SegmentRsrcIter segIter(pins.GetFilteredTesterBusResource()); !segIter.atEnd(); ++segIter)
    {
        reg.setResource(*segIter);
        if (instrToMatrixOnly) reg.write(SW_DUT_CONNECT, subsysWeBits[subSystem]);
        else reg.write(SW_DUT_CONNECT, subsysWeBits[subSystem] | subsysWeBits[SUBSYS_DIGITAL] | subsysWeBits[SUBSYS_DC]);
    }
    Wait(pins);
}

}  // namespace
