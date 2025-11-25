/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "TesterBusIf.h" // Assure can build standalone
#include "BusManager.h"
#include "testerbus/eventbus/EventHandler.h"

using namespace LTXC;
using Core::TesterBusIf;
using Core::TesterBus::BusManager;

namespace {
	const std::string nullString;
}

//-----------------------------------------------------------------------------
// Sole purpose of TesterBusIf is to hide access to the TesterItfManager 
//  where the work is actually done and data is managed.
//-----------------------------------------------------------------------------
void TesterBusIf::setProcessingMode(Core::TesterBus::ProcessingMode mode) { BusManager::getInstance().setProcessingMode(mode); }
double TesterBusIf::getMasterClockFreq()      const { return BusManager::getInstance().getMasterClockFreq(); }
int64_t TesterBusIf::getMasterClockTicks()      const { return BusManager::getInstance().getMasterClockTicks(); }
void   TesterBusIf::setMasterClockFreq(double freq, int64_t ticks) { BusManager::getInstance().setMasterClockFreq(freq, ticks); }

const std::string &TesterBusIf::getSystemConfiguratorName() const { return BusManager::getInstance().getSystemConfiguratorName(); }

const std::string &TesterBusIf::getSystemTypeName() const { return BusManager::getInstance().getSystemTypeName(); }

const std::string &TesterBusIf::getSystemId() const { return BusManager::getInstance().getSystemId(); }

const std::string &TesterBusIf::getTesterName() const { return BusManager::getInstance().getTesterName(); }
void TesterBusIf::setTesterName(std::string const &name) { BusManager::getInstance().setTesterName(name); }

//-----------------------------------------------------------------------------
// User to/from System Translator for slots...
Core::TesterBus::UserSystemTranslator const &TesterBusIf::getUserSystemTranslator(std::string const &configuratorName) const { return BusManager::getInstance().getUserSystemTranslator(configuratorName); }

//-----------------------------------------------------------------------------
// Management control.
void TesterBusIf::busDetect(const std::string &simList) { BusManager::getInstance().busDetect(simList); }
void TesterBusIf::probeBus(InstrumentIDMap const &simInstrIDs) { BusManager::getInstance().probeBus(simInstrIDs); }
void TesterBusIf::configBus(Core::InstrumentConfig::ConfigMode mode, Core::InstrumentIDMap const &simInstrIDs) { BusManager::getInstance().configBus(mode, simInstrIDs); }
void TesterBusIf::initBus()      {	BusManager::getInstance().initBus(); }
void TesterBusIf::powerOnReset() {	BusManager::getInstance().powerOnReset(); }

//-----------------------------------------------------------------------------
bool TesterBusIf::checkAndClearStatus(Core::TesterBus::ErrorStatus &errStat, const std::string &name) {
	return BusManager::getInstance().checkAndClearStatus(errStat, name);
}

//-----------------------------------------------------------------------------
// Info display 
void TesterBusIf::displayConfig(std::ostream &str, Core::ConfigDisplay::Flags flags, const std::string &offs) const {
	BusManager::getInstance().displayConfig(str, flags, offs);
}

void TesterBusIf::displayEvents(std::ostream &str) const {
	BusManager::getInstance().getEventHandler().displayEvents(str);
}

void TesterBusIf::displayEventConfig(std::ostream &str, Core::ConfigDisplay::Flags, const std::string&) const {
	BusManager::getInstance().getEventHandler().displayConfig(str);
}

//-----------------------------------------------------------------------------
