/*************************************************************************\    
 * (c) Copyright 2011-2014 Ltx-Credence Inc, unpublished work.             *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Credence.  All use, disclosure, and/or       *
 *   reproduction is prohibited unless authorized in writing by an officer *
 *   of Ltx-Credence.  All Rights Reserved.                                *
 \*************************************************************************/

///////////////////////////////////////////////////////////////////////////////
// M9300A - Keysight Frequency Reference 10 / 100MHz
#include "M9300A.h" // 1st include to assure can build standalone

#include <boost/regex.hpp>
#include <boost/lexical_cast.hpp>

#include "cosmlib/exception/Exceptions.h"
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "config/infrastructures/PxiInfrastruc/InstrumentFactory.h"
#include "support_lib/scpi/std_socket.h"

#include "M9300A_globals.h"

using namespace std;
using namespace LTXC;
using PxiRack::M9300A;
using namespace SCPI;

namespace
{

#define dout  if ( 0 ) std::cout
#define derr  if ( 0 ) std::cout<<__FILE__ << ":"<< __FUNCTION__ << ":" << __LINE__ << ": error: "
#define dinfo if ( 0 ) std::cout<<__FILE__ << ":"<< __FUNCTION__ << ":" << __LINE__ <<": info: "
#define dwarn if ( 0 ) std::cout<<__FILE__ << ":"<< __FUNCTION__ << ":" << __LINE__ << ": warning: "
#define dname if ( 0 ) std::cout<<__FILE__ << ":"<< __FUNCTION__ << ":" << __LINE__ <<": warning: "<<endl;

    PxiRack::InstrumentFactory<M9300A> instrFac(UTL_M9300A_FULL_NAME);
}

M9300A::M9300A(const Core::InstrumentId &id) :
        Instrument(id), bus(_instrInfo)
{
    registerCore(bus, bus.idEeprom(), bus.instrHistory(), bus.calDataStore());
}

M9300A::~M9300A()
{
}

bool M9300A::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
    return false;  // No Error.
}

const std::string &M9300A::getInstallDir() const
{
    return instrFac.findInstallDir();
}

const std::string &M9300A::getFactoryName() const
{
    return instrFac.name();
}

// Our assigned getSlotId() is our only resource.
int M9300A::getResourceSpaceSize() const
{
    return MAX_RESOURCES_PER_M9300A;
}

void M9300A::getThreadableRsrcTable(ThreadableRsrcTable &threadRsrcs)
{
}

void M9300A::hwProbe(Core::HWContext &hwc)
{
    Cosmos::BitMask rsrcMsk;  // Establish our resource / bus assignment.

    // Allocate all channel resources's as they all exist when the instrument exists.
    int jdx(getBaseRsrc());
    for (int idx(MAX_RESOURCES_PER_M9300A); --idx >= 0; ++jdx)
        rsrcMsk += jdx;

    bus.initBus(rsrcMsk);  // Update rsrc masks.
    registerRsrcList(rsrcMsk);  // Report total to our parent.
    _state = Instanciated;

}


void M9300A::initialize(Core::HWContext &)
{
    boost::regex ex("(SCPI)://([^/ :]+):(\\d*)/(SLOT)?(\\d+).*", boost::regex::perl | boost::regex::icase);
    boost::cmatch what;

    if (regex_match(bus.getInstrInfo().getId().comment().c_str(), what, ex))
    {
        string host = string(what[2].first, what[2].second);
        string port = string(what[3].first, what[3].second);
        string slot = string(what[5].first, what[5].second);

        STD_SOCKET socket(host, stoi(port));

        socket.WriteStringFmt("REF:INITIALIZE PXI0::CHASSIS1::SLOT%s::FUNC0::INSTR", slot.c_str());
        socket.WriteString("REF:OUTPUT:ENABLE 100MHz, 1, True");
        socket.WriteString("REF:OUTPUT:ENABLE 10MHz, True");
        socket.WriteString("REF:OUTPUT:ENABLE Backplane, True");
    }
}

void M9300A::fullReset(Core::HWContext &)
{
}

void M9300A::fastReset(Core::HWContext &)
{
}

//----------------------------------------------------------------------------------
void M9300A::instantiateDrivers()
{
    // directly load associated PhysicalDrivers.
//    CommonSys::PluginFinder::loadIDriver("PXI", "M9300A", getInstallDir());
}

void M9300A::identifyUnisonIDrivers()
{
}

//----------------------------------------------------------------------------------
// Create the special Resoruce Groups for the instrument.
void M9300A::createSpecialGroups()
{
}
