#pragma once
/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

/*! @file
 *
 *   Base class for LoadBoardHandler Instrument.
 *
 *   The loadboardHandler sits in the TesterBus::InstrumentTable
 *   providing a static-const instantance that once created never changes
 *   (object address), obeying the rules of a standard instrument.
 *
 *   The handler manages the dynamic change-ability of the loadboard
 *   while allowing specialized loadboard drivers to dynamically change,
 *   such as those used for specialized DiagCal / User loadboards.
 *
*/
#include "LoadBoard.h"
#include "config/infrastructures/InfrastrucSupport/loadboard/LBEepSec.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/IdEeprom.h"
#include "instrument_generic/spi/SpiBus.h"
#include "instrument_generic/eeprom/Eeprom.h"
#include "instrument_generic/generic/Instrument.h"
#include "cosmlib/silo/SiloFactoryInterface.h"
#include "instrument_generic/testsupport/TestHydrant.h"

namespace LTXC {
namespace CommonSys {

class LoadBoardHandler : public LoadBoard {
public:
	LoadBoardHandler(LoadBoard::HwInterface&);
	~LoadBoardHandler();

	static const Core::InstrumentId &getDefaultId();
	static void identifyUnisonIDrivers();

	// The following methods do not shadow _userLbrd
	void instantiateDrivers();
	virtual void hwProbe(Core::HWContext &);
	void instantiateDependencies(ConfigMode, Core::InstrumentIDMap const &simInstrIDs);
	void configFinalize(Core::HWContext&, ConfigMode cmode);

	bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

	void displayConfig(Core::HWContext&, std::ostream&, 
					   Core::ConfigDisplay::Flags, const std::string&) const;
	void print(std::ostream &str) const;

	//----------------------------------------------------
	// The following methods directly shadow _userLbrd
	virtual HwInterface &getHwInterface();

	const Core::InstrumentInfo &getInstrInfo() const;
	const Core::InstrumentId          &getId() const;

	Core::Instrument   &getInstrument();
	const std::string &getFactoryName() const;
	const std::string        &getName() const;

	Core::Eeprom             &getCalStorage() const;
	Core::Eeprom             &getUserData();
	Core::IdEeprom           &getIdEeprom() const;
	Core::InstrumentHistory  &getInstrHistory() const;
	Core::InstrumentBusSM    &getBus() const;

	const InstrModList &getModules() const;
	const EepromList &getEeproms() const;

	void gatherFpgas(Core::HWContext&, Core::FpgaList &fpgaList, std::string const &name);
	void gatherModuleFpgas(Core::HWContext&, Core::FpgaList &fpgaList, std::string const &name);
	void loadFpga(Core::HWContext&, std::string const &fpgaName, 
				  bool force = false, std::string const &fpgaFile = "");

	// Rem these operate in Resource Mode where the resource may span multiple slots.
	void initialize(Core::HWContext&);
	void fullReset(Core::HWContext&);
	void fastReset(Core::HWContext&) {} 

	static LoadBoardFactoryItf *findLoadBoardFactory(const Core::InstrumentId &lbId);

protected:
	//    - Serial operates individually on each instance.
	virtual void selfInit (Core::HWContext&);
	virtual void _setupLoadboard(Core::HWContext&) =0;

private:
	void selfReset(Core::HWContext&);
	bool _sysConfiged;

protected:
	LoadBoard *_userLbrd;
	Core::InstrumentId *_simLBInstrId;
	Core::InstrumentId _lbrdId;

private:
	// Disallow copies of any kind.
	LoadBoardHandler(const LoadBoardHandler&);
	LoadBoardHandler &operator=(const LoadBoardHandler&);
}; // end class LoadBoardHandler

} // end namespace CommonSys
} // end namespace LTXC 
