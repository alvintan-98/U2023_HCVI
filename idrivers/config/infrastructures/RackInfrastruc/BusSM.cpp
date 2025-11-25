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
#include "testerbus/manager/InstrumentTable.h"
#include <iomanip>

using namespace LTXC;
using ExtRack::BusSM;

namespace {

}

//----------------------------------------------------------------------
BusSM::BusSM(const Core::InstrumentInfo &iInfo, ExtItf::BusInfo const &busInfo, const ExtItf::ExternalInstrument &extInstr)
	: InstrumentBusSM(iInfo, "RackBusSM")
	, busInfo(busInfo)
	, nullId(new Core::EepromSection(Core::Eeprom::getNullEeprom()))
	, eLink(iInfo)
	, _extInstr(extInstr)
{
}

BusSM::BusSM(const Core::InstrumentInfo &iInfo, ExtItf::BusInfo const &busInfo, ExtItf::ExternalInstrument &extInstr)
        : InstrumentBusSM(iInfo, "RackBusSM")
        , busInfo(busInfo)
        , nullId(new Core::EepromSection(Core::Eeprom::getNullEeprom()))
        , eLink(iInfo)
        , _extInstr(const_cast<const ExtItf::ExternalInstrument &>(extInstr))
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

ExtItf::BusInfo const &BusSM::getBusInfo() const
{
        return busInfo;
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
	iTbl.setLabel("RACK", slot);
	if (!busInfo.getInterfaces().empty()) {
		typedef boost::tokenizer<> LabelTokenizer;
		LabelTokenizer tok(busInfo.getInterfaces());
		for (LabelTokenizer::const_iterator ttr(tok.begin()), tEnd(tok.end()); ttr != tEnd; ++ttr)
			iTbl.setLabel(*ttr, slot);
	}
}

void BusSM::initBus(Cosmos::BitMask const &rMsk)
{
	rsrcMsk = rMsk;
}

void BusSM::print(std::ostream &str) const
{
	if(Cosmos::OStreamFlags::isXml(str)) {
		str <<"<BusSM name='"<<getName();
		if (!busInfo.getInterfaces().empty()) {
			str <<"' bus='"<<busInfo.getInterfaces();
			if (busInfo.getBusId() != -1)
				str <<"_"<<busInfo.getBusId();
		}
		str <<"'>"
		    <<"<Rsrc>0x"<<std::hex<<getBaseRsrc()<<std::dec<<"</Rsrc>"
		    <<"</BusSM>";
	}
	else {
		str <<"BusSM:"<<getName()<<":: ";
		if (!busInfo.getInterfaces().empty()) {
			str <<busInfo.getInterfaces();
			if (busInfo.getBusId() != -1)
				str <<"_"<<busInfo.getBusId();
			str <<",";
		}
		str <<" Rsrc 0x"<<std::hex<<std::setfill('0')<<std::setw(4)<<getBaseRsrc()<<std::dec<<std::setfill(' ');
	}
}
//----------------------------------------------------------------------
