/*************************************************************************\    
 * (c) Copyright 2011-2014 Ltx-Credence Inc, unpublished work.             *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Credence.  All use, disclosure, and/or       *
 *   reproduction is prohibited unless authorized in writing by an officer *
 *   of Ltx-Credence.  All Rights Reserved.                                *
 \*************************************************************************/
///////////////////////////////////////////////////////////////////////////////
// M9037A - Embedded Keysight PXI Controller

#include "M9037A.h" // 1st include to assure can build standalone

#include "cosmlib/exception/Exceptions.h"
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "config/infrastructures/PxiInfrastruc/InstrumentFactory.h"

#include <boost/lexical_cast.hpp>

#include "M9037A_globals.h"

using namespace LTXC;
using PxiRack::M9037A;

namespace
{
    PxiRack::InstrumentFactory<M9037A> instrFac(UTL_M9037A_FULL_NAME);
}

M9037A::M9037A(const Core::InstrumentId &id) :
        Instrument(id), bus(_instrInfo)
{
    registerCore(bus, bus.idEeprom(), bus.instrHistory(), bus.calDataStore());
}

M9037A::~M9037A()
{
}

bool M9037A::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
    return false;  // No Error.
}

const std::string &M9037A::getInstallDir() const
{
    return instrFac.findInstallDir();
}

const std::string &M9037A::getFactoryName() const
{
    return instrFac.name();
}

// Our assigned getSlotId() is our only resource.
int M9037A::getResourceSpaceSize() const
{
    return MAX_RESOURCES_PER_M9037A;
}

void M9037A::getThreadableRsrcTable(ThreadableRsrcTable &threadRsrcs)
{
}

void M9037A::hwProbe(Core::HWContext &hwc)
{
    Cosmos::BitMask rsrcMsk;  // Establish our resource / bus assignment.

    // Allocate all channel resources's as they all exist when the instrument exists.
    int jdx(getBaseRsrc());
    for (int idx(MAX_RESOURCES_PER_M9037A); --idx >= 0; ++jdx)
        rsrcMsk += jdx;

    bus.initBus(rsrcMsk);  // Update rsrc masks.
    registerRsrcList(rsrcMsk);  // Report total to our parent.
    _state = Instanciated;

}


void M9037A::initialize(Core::HWContext &)
{
}

void M9037A::fullReset(Core::HWContext &)
{
}

void M9037A::fastReset(Core::HWContext &)
{
}

//----------------------------------------------------------------------------------
void M9037A::instantiateDrivers()
{
    // directly load associated PhysicalDrivers.
//    CommonSys::PluginFinder::loadIDriver("PXI", "M9037A", getInstallDir());
}

void M9037A::identifyUnisonIDrivers()
{
}

//----------------------------------------------------------------------------------
// Create the special Resoruce Groups for the instrument.
void M9037A::createSpecialGroups()
{
}
