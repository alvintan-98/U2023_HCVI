/*************************************************************************\
* (c) Copyright 2011-2013 Ltx-Credence Inc, unpublished work.             *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Credence.  All use, disclosure, and/or       *
 *   reproduction is prohibited unless authorized in writing by an officer *
 *   of Ltx-Credence.  All Rights Reserved.                                *
 \*************************************************************************/
#include "BusSM.h" // Assure can compile standalone.
#include "boost/tokenizer.hpp"
#include "cosmlib/string_util/OStreamFlags.h"
#include "instrument_generic/eeprom/Eeprom.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include <iomanip>

using namespace LTXC;
using namespace PxiRack;

//----------------------------------------------------------------------
BusSM::BusSM(const Core::InstrumentInfo &iInfo) :
        InstrumentBusSM(iInfo, "PxiBusSM"), nullId(new Core::EepromSection(Core::Eeprom::getNullEeprom())), eLink(iInfo)
{
}

BusSM::~BusSM()
{
}

//----------------------------------------------------------------------
Core::RegisterBus &BusSM::getAssignedRegBus(int)
{
    return Core::RegisterBus::getNullBus();
}

Core::IdEeprom &BusSM::idEeprom()
{
    return nullId;
}

Core::InstrumentHistory &BusSM::instrHistory()
{
    return Core::InstrumentHistory::getNullHistory();
}

Core::Eeprom &BusSM::calDataStore()
{
    return Core::Eeprom::getNullEeprom();
}

Core::EventLink &BusSM::getEventLink()
{
    return eLink;
}


bool BusSM::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
    return true;				// Always alive.
}

bool BusSM::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
    return false;
}

void BusSM::busInit()
{
    // fill in label
    Cosmos::BitMask slot;
    slot += getInstrInfo().getSlotId();
    Core::TesterBus::InstrumentTable &iTbl = Core::TesterBus::InstrumentTable::getInstrumentTable();
    iTbl.setLabel("PXI", slot);
}

void BusSM::initBus(Cosmos::BitMask const &rMsk)
{
    rsrcMsk = rMsk;
}

void BusSM::print(std::ostream &str) const
{
    if (Cosmos::OStreamFlags::isXml(str))
    {
        str << "<BusSM name='" << getName();
        str << "'>" << "<Rsrc>0x" << std::hex << getBaseRsrc() << std::dec << "</Rsrc>" << "</BusSM>";
    }
    else
    {
        str << "BusSM:" << getName() << ":: ";
        str << " Rsrc 0x" << std::hex << std::setfill('0') << std::setw(4) << getBaseRsrc() << std::dec << std::setfill(' ');
    }
}
//----------------------------------------------------------------------
