/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Implementation of the Plx8648 test module
 * This is used only for development and testing of the instrument configuration process
 * This allows us to recognize and instantiate an instrument based on the Plx8648 evaluation board in lieu of an actual
 * Phoenix instrument since the hardware was not ready as of the time of the software development
 * It is lightweight so no harm leaving it in
 *
*/
#include "Plx8648Module.h" // Assure can compile standalone
#include "instrument_generic/generic/Instrument.h"
#include "cosmlib/string_util/OStreamFlags.h"
#include <iomanip>

using namespace LTXC;
using Phoenix::Plx8648Module;

namespace {
  const unsigned int VEN_ID = 0x000;
}

//-----------------------------------------------------------------------------
namespace {
	enum { 
		EepSize  = 16384,
		CfgStart = 0,
		CfgSize  = (EepSize-2048),
		IdStart  = CfgSize,
		IdSize   = 256,
		CalStart = (IdStart+IdSize),
		CalSize  = 256,
		HistStart= (CalStart+CalSize),
		HistSize = (EepSize-HistStart)
	};
}

Plx8648Module::Plx8648Module(const Core::InstrumentInfo &iInfo, Core::PciDevice &pci):
	InstrumentBusSM(iInfo, "Plx8648Module"),
	_busDevice(&pci),
	_plxBus0(_busDevice.getPci()),
	_segBus0(_plxBus0.registerToBusManager()),
	_eep(iInfo, EepSize, _busDevice),
	_cfgEep(_eep, "PlxConfig", CfgStart, CfgSize),
	_instrId(new Core::EepromSection(_eep, "InstId", IdStart, IdSize)),
	_instrHist(new Core::EepromSection(_eep, "History", HistStart, HistSize)),
	_calStore(_eep, "CalData", CalStart, CalSize),
	_eventLink(iInfo)
{
	pci.updateInstrInfo(iInfo, "Plx8648");
	// Register all our buses.  Assure tables are filled in proper order.
	_regBuses.push_back(&_plxBus0);

	iInfo.getInstr().registerEeprom(_cfgEep);
}

//-----------------------------------------------------------------------------
void Plx8648Module::print(std::ostream &str) const
{
	if(Cosmos::OStreamFlags::isXml(str))
		str << "<BusSM>"
		    << "Plx8648"
		    << "</BusSM>";
	else
		str <<std::hex<<std::setfill('0') 
			<< "BusSM:: " << getName() << " PCI Id = 0x" << _busDevice.getPci().getPciId()
			<<std::dec<<std::setfill(' ') << std::endl;
}

//---------------------------------------------------------------------------
bool Plx8648Module::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Configured) {
		Core::Register &reg(hwc.getRegister());
		reg.setRegisterBus(_segBus0);
		unsigned int confId = reg.read(VEN_ID);
		alive = ((confId & 0xFF00FFFF) == 0x860010b5); // Works for any Plx 8600 device
		alive |= hwc.isSimMode();
	}
	if (str) *str << getStateString(alive);
	return alive;
}

//---------------------------------------------------------------------------
void Plx8648Module::displayExtra(Core::HWContext&, std::ostream&, Core::ConfigDisplay::Flags, 
								 const std::string &offs) const
{
}

void Plx8648Module::displayConfig(Core::HWContext &hwc, std::ostream &str, 
								  Core::ConfigDisplay::Flags flgs, const std::string &offs) const
{
	int mFlgs = flgs;
	mFlgs &= ~Core::ConfigDisplay::Id;

	if (Cosmos::OStreamFlags::isXml(str)) {
		str <<offs<<"<BusSM>";
		if ((mFlgs & Core::ConfigDisplay::BusSM) || 
			(mFlgs & Core::ConfigDisplay::Raw))
			_busDevice.displayConfig(str, (flgs & Core::ConfigDisplay::Raw));

		if ((int) flgs & Core::ConfigDisplay::Name)
			str << "<Module>"<< _busDevice << "</Module>"<<std::endl;

		str <<"</BusSM>"<<std::endl;
		return;
	}

	if ((mFlgs & Core::ConfigDisplay::BusSM) || 
		(mFlgs & Core::ConfigDisplay::Raw))
		_busDevice.displayConfig(str, (flgs & Core::ConfigDisplay::Raw), offs);

	if ((int) flgs & Core::ConfigDisplay::Name)
	  str << offs << _busDevice << std::endl;
}


bool Plx8648Module::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
	return false;
}

//---------------------------------------------------------------------------
