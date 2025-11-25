/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "RackConfigurator.h" // 1st include to assure can compile standalone
#include "config/infrastructures/RackInfrastruc/InstrumentFactory.h"
#include "config/rack_hp34401/DMMGlobals.h"
#include "cosmlib/autolog/AutoLog.h"
#include "cosmlib/silo/Silo.h"
#include "cosmlib/string_util/OStreamFlags.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/InstrumentTable.h"
#include "support_lib/rf_config/RSGenDetector.h"
#include <iomanip>
#include <algorithm>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/poll.h>
#include <errno.h>
#include "externalbus/BusTypeController.h"
#include "externalbus/DataAccess.h"

#include <inttypes.h>
#include <linux/usb/tmc.h>
#include <values.h>
#include <unistd.h>

// This is defined in Centos 7.6, but we need it now.
#ifndef USBTMC488_IOCTL_READ_STB
#define USBTMC488_IOCTL_READ_STB	_IOR(USBTMC_IOC_NR, 18, unsigned char)
#endif

using namespace LTXC;
using ExtRack::RackConfigurator;

#undef DEBUG_RACKCFG
//#define DEBUG_RACKCFG

namespace {
#ifdef DEBUG_RACKCFG
	int showDebug(1);
#else
	int showDebug(0);
#endif

	// Null reference for all to use when needed.
	const Core::InstrumentInfo &_nullIInfo(Core::InstrumentInfo::getNullInfo());
	const std::string rsDevName("/dev/rhodeSchwarz");
	std::string const labelRFSupp("RFSupp");
	std::string const labelRFSuppGpib("RFSupp GPIB");
	std::string const labelGpib("GPIB");
	std::string const labelRs232("RS232");
	std::string const labelUsb("USB");
	std::string const labelUsbGpib("USBGPIB");

	// refer to table in http://ca-wiki.ltx.com/twiki/bin/view/Drivers/PhoenixSlotNumbering for rack slots allocation
	const Cosmos::BitMask rackSlotMask("192-239"); // Bucket #6 + 1/2 #7.
	const Cosmos::BitMask rfeSlotMask("192-201"); // RFE in Bucket #6.
	const Cosmos::BitMask dmmSlotMask("208-215"); // DMM in Bucket #6.

	// Rack translator
	class RackTranslator : public Core::TesterBus::UserSystemTranslator {
	public:
		RackTranslator() : rfeSlotOffset(rfeSlotMask.first() - 1) {}
		~RackTranslator() {}

		// slotTB starting at 32 * 6:
		//  - RFSupp: UTL 1 based, TB 0 based with offset
		//  - DMM: UTL = TB
		int user2systemSlot(int slotu) const { return (dmmSlotMask[slotu]) ? slotu : slotu + rfeSlotOffset; }
		int system2userSlot(int slots, bool = false) const { return (dmmSlotMask[slots]) ? slots : slots - rfeSlotOffset; }
		int systemSlot2physicalCageSlot(int slots, int &cage) const {
			if (rfeSlotMask[slots]) // rfe
				cage = (slots - rfeSlotMask.first()) / 5;
			else { // dmm
				int const dmmSlotMaskFirst(dmmSlotMask.first());
				cage = (slots - dmmSlotMaskFirst) >> 1;
				if (slots >= dmmSlotMaskFirst + 6)
					cage = 0; // not per IMA
			}
			return slots; // return TB slot
		}
		int physicalCageSlot2systemSlot(int, int slotp) const { return slotp; }
		// What to return for the following? should be invalid (error)?
		// ok for now as long as gets() are not called
		int getMaxPhysicalCages() const { return 0; }
		int getMaxPhysicalSlots() const { return 0; }
		int getMaxPhysicalSlotsPerCage() const { return 0; }
		int getMaxLogicalSlotsPerCage() const { return 0; }

	private:
		int const rfeSlotOffset; // -1 due to UTL 1 based, TB 0 based

		// Disallow copies of any kind.
		RackTranslator(RackTranslator const &);
		RackTranslator &operator=(RackTranslator const &);
	};
	RackTranslator translator;

	const std::string _nullStr;
	Cosmos::PooledString rackName("RACK"); // Must be before the singleton constructor below
	RackConfigurator singletonSelf;

    extern bool using_sim;
    ExtItf::ExternalBusInterface &ebi(ExtItf::ExternalBusInterface::getInstance());
    ExtItf::InstrumentIdQuery hp3458AIdQ("HP3458A", "ID?");
    ExtItf::InstrumentIdQuery hp34401AIdQ("HEWLETT-PACKARD,34401A");
    ExtItf::InstrumentIdQuery sma100IdQ("SMA100");
    ExtItf::InstrumentIdQuery smate200IdQ("SMATE200");
    ExtItf::InstrumentIdQuery smiq06IdQ("SMIQ06");
    ExtItf::InstrumentIdQuery kt34461AIdQ("Keysight Technologies,34461A");
}

//-----------------------------------------------------------------------------
RackConfigurator::RackConfigurator()
	: Core::TesterBus::InstrConfigurator(rackName, rackName)
	, _rsFD(-1)
	, _plugins(getName())
{
	if (this != &singletonSelf)
		COSMOS_THROW(Cosmos::RuntimeError, "RackConfigurator multiple copies not allowed", "");

	// keep this until RF type controller ready
	_rsFD = open(rsDevName.c_str(), O_RDWR); // This device interface is only for verifying RF PCIe existence.

	// fill in default IDs to autoprobe
	// RFE
	rackInstIdsDefault.insert(std::make_pair( 192
	                                        , RackInstID(Core::InstrumentId("LTXC", "RFE_GEN_SMA"  , "00", "875-0800")
	                                        	, ExtItf::BusInfo(labelRFSuppGpib, 15)
	                                        	, sma100IdQ)
	                                        )
	                         ); // LO Generator
	rackInstIdsDefault.insert(std::make_pair( 192
	                                        , RackInstID(Core::InstrumentId("LTXC", "RFE_GEN_SMATE", "00", "875-0799")
	                                        	, ExtItf::BusInfo(labelRFSuppGpib, 15)
	                                        	, smate200IdQ)
	                                        )
	                         ); // LO Generator
	rackInstIdsDefault.insert(std::make_pair( 192
	                                        , RackInstID(Core::InstrumentId("LTXC", "RFE_GEN_SMIQ" , "00", "974-0158")
	                                        	, ExtItf::BusInfo(labelRFSuppGpib, 15)
	                                        	, smiq06IdQ)
	                                        )
	                         ); // LO Generator
	rackInstIdsDefault.insert(std::make_pair( 193
	                                        , RackInstID(Core::InstrumentId("LTXC", "RFE_GEN_SMATE", "00", "875-0799")
	                                        	, ExtItf::BusInfo(labelRFSuppGpib, 11)
	                                        	, smate200IdQ)
	                                        )
	                         ); // main left A Generator
	rackInstIdsDefault.insert(std::make_pair( 193
	                                        , RackInstID(Core::InstrumentId("LTXC", "RFE_GEN_SMIQ" , "00", "974-0158")
	                                        	, ExtItf::BusInfo(labelRFSuppGpib, 11)
	                                        	, smiq06IdQ)
	                                        )
	                         ); // main left A Generator
	rackInstIdsDefault.insert(std::make_pair( 196
	                                        , RackInstID(Core::InstrumentId("LTXC", "RFE_GEN_SMATE", "00", "875-0799")
	                                        	, ExtItf::BusInfo(labelRFSuppGpib, 12)
	                                        	, smate200IdQ)
	                                        )
	                         ); // main right A Generator
	rackInstIdsDefault.insert(std::make_pair( 196
                                                , RackInstID(Core::InstrumentId("LTXC", "RFE_GEN_SMIQ" , "00", "974-0158")
	                                        	, ExtItf::BusInfo(labelRFSuppGpib, 12)
	                                        	, smiq06IdQ)
	                                        )
	                         ); // main right A Generator
	rackInstIdsDefault.insert(std::make_pair( 199
	                                        , RackInstID(Core::InstrumentId("LTXC", "RFE_GEN_SMATE", "00", "875-0799")
	                                        	, ExtItf::BusInfo(labelRFSuppGpib, 13)
	                                        	, smate200IdQ)
	                                        )
	                         ); // aux left B Generator
	rackInstIdsDefault.insert(std::make_pair( 199
	                                        , RackInstID(Core::InstrumentId("LTXC", "RFE_GEN_SMIQ" , "00", "974-0158")
	                                        	, ExtItf::BusInfo(labelRFSuppGpib, 13)
	                                        	, smiq06IdQ)
	                                        )
	                         ); // aux left B Generator
	rackInstIdsDefault.insert(std::make_pair( 200
	                                        , RackInstID(Core::InstrumentId("LTXC", "RFE_GEN_SMATE", "00", "875-0799")
	                                        	, ExtItf::BusInfo(labelRFSuppGpib, 14)
	                                        	, smate200IdQ)
	                                        )
	                         ); // aux right B Generator
	rackInstIdsDefault.insert(std::make_pair( 200
	                                        , RackInstID(Core::InstrumentId("LTXC", "RFE_GEN_SMIQ" , "00", "974-0158")
	                                        	, ExtItf::BusInfo(labelRFSuppGpib, 14)
	                                        	, smiq06IdQ)
	                                        )
	                         ); // aux right B Generator
 
	// IMA0 system calbus DMM
	rackInstIdsDefault.insert(std::make_pair( 208
	                                        , RackInstID(Core::InstrumentId("LTXC", BOARD_NAME_DMM3458A , "00", "874-9851")
	                                        	, ExtItf::BusInfo(labelGpib, 22)
	                                        	, hp3458AIdQ)
	                                        )
	                         );
	rackInstIdsDefault.insert(std::make_pair( 208
	                                        , RackInstID(Core::InstrumentId("LTXC", BOARD_NAME_DMM3458A , "00", "874-9851")
	                                        	, ExtItf::BusInfo(labelUsbGpib, 22)
	                                        	, hp3458AIdQ)
	                                        )
	                         );
	rackInstIdsDefault.insert(std::make_pair( 208
	                                        , RackInstID(Core::InstrumentId("LTXC", BOARD_NAME_DMM3458A , "00", "874-5193")
	                                        	, ExtItf::BusInfo(labelGpib, 22)
	                                        	, hp3458AIdQ)
	                                        )
	                         );
	rackInstIdsDefault.insert(std::make_pair( 208
                                                , RackInstID(Core::InstrumentId("LTXC", BOARD_NAME_DMM34401A, "00", "610-0042")
                                                        , ExtItf::BusInfo(labelGpib, 22)
                                                        , hp34401AIdQ)
                                                )
                                 );
	rackInstIdsDefault.insert(std::make_pair( 208
	                                        , RackInstID(Core::InstrumentId("LTXC", BOARD_NAME_DMM34401A, "00", "610-0042")
	                                        	, ExtItf::BusInfo(labelRs232, 0)
	                                        	, hp34401AIdQ)
	                                        )
	                         );
	rackInstIdsDefault.insert(std::make_pair( 208
	                                        , RackInstID(Core::InstrumentId("LTXC", BOARD_NAME_DMM34401A, "00", "610-0042")
	                                        	, ExtItf::BusInfo(labelUsb,   0)
	                                        	, hp34401AIdQ)
	                                        )
	                         );
	rackInstIdsDefault.insert(std::make_pair( 208
	                                        , RackInstID(Core::InstrumentId("LTXC", BOARD_NAME_DMM34461A, "00", "118-8375")
	                                        	, ExtItf::BusInfo(labelGpib, 22)
	                                        	, kt34461AIdQ)
                                          )
                          );
	rackInstIdsDefault.insert(std::make_pair( 208
	                                        , RackInstID(Core::InstrumentId("LTXC", BOARD_NAME_DMM34461A, "00", "118-8375")
	                                        	, ExtItf::BusInfo(labelUsb,   0)
	                                        	, kt34461AIdQ)
	                                        )
	                         );
	// IMA0 user DMM
	rackInstIdsDefault.insert(std::make_pair( 209
	                                        , RackInstID(Core::InstrumentId("LTXC", BOARD_NAME_DMM3458A , "00", "874-9851")
	                                        	, ExtItf::BusInfo(labelGpib, 20)
	                                        	, hp3458AIdQ)
	                                        )
	                         );
	rackInstIdsDefault.insert(std::make_pair( 209
	                                        , RackInstID(Core::InstrumentId("LTXC", BOARD_NAME_DMM3458A , "00", "874-5193")
	                                        	, ExtItf::BusInfo(labelGpib, 20)
	                                        	, hp3458AIdQ)
	                                        )
	                         );
	rackInstIdsDefault.insert(std::make_pair( 209
	                                        , RackInstID(Core::InstrumentId("LTXC", BOARD_NAME_DMM34401A, "00", "610-0042")
	                                        	, ExtItf::BusInfo(labelGpib, 20)
	                                        	, hp34401AIdQ)
	                                        )
	                         );
	rackInstIdsDefault.insert(std::make_pair( 209
	                                        , RackInstID(Core::InstrumentId("LTXC", BOARD_NAME_DMM34401A, "00", "610-0042")
	                                        	, ExtItf::BusInfo(labelUsb,   1)
	                                        	, hp34401AIdQ)
	                                        )
	                         );
 	rackInstIdsDefault.insert(std::make_pair( 209
	                                        , RackInstID(Core::InstrumentId("LTXC", BOARD_NAME_DMM34461A, "00", "118-8375")
	                                        	, ExtItf::BusInfo(labelGpib, 20)
	                                        	, kt34461AIdQ)
	                                        )
	                         );
 	rackInstIdsDefault.insert(std::make_pair( 209
	                                        , RackInstID(Core::InstrumentId("LTXC", BOARD_NAME_DMM34461A, "00", "118-8375")
	                                        	, ExtItf::BusInfo(labelUsb,   1)
	                                        	, kt34461AIdQ)
	                                        )
	                         );
	// probing on hw is always within IMA
	// auxilliary calbus DMM (for DCTM on Xseries)
	rackInstIdsDefault.insert(std::make_pair( 214
	                                        , RackInstID(Core::InstrumentId("LTXC", BOARD_NAME_DMM3458A , "00", "874-9851")
	                                        	, ExtItf::BusInfo(labelGpib, 24)
	                                        	, hp3458AIdQ)
	                                        )
	                         );
	rackInstIdsDefault.insert(std::make_pair( 214
	                                        , RackInstID(Core::InstrumentId("LTXC", BOARD_NAME_DMM3458A , "00", "874-5193")
	                                        	, ExtItf::BusInfo(labelGpib, 24)
	                                        	, hp3458AIdQ)
	                                        )
	                         );

	// code converted from /vobs/idrivers/rf/rf32/rf32_driver.cpp@@/main/UTL_integration/UOP_integration/0
	//rackInstIdsDefault.insert(std::make_pair(197, RackInstID(Core::InstrumentId("LTXC", "RFE_GEN_2408AL", "00", "119-8834"), BusInfo(labelGpib, 16, "2408", "IDN?")))); // gigatronics
	//rackInstIdsDefault.insert(std::make_pair(198, RackInstID(Core::InstrumentId("LTXC", "RFE_GEN_2408AL", "00", "119-8834"), BusInfo(labelGpib, 17, "2408", "IDN?")))); // gigatronics
}

RackConfigurator::~RackConfigurator()
{
	if (_rsFD >= 0)
		close(_rsFD);

	rackInstIds.clear();
	rackInstIdsDefault.clear();
	usedAddresses.clear();
}

const Core::TesterBus::UserSystemTranslator &RackConfigurator::getUserSystemTranslator() const
{
	return translator;
}

const std::string &RackConfigurator::getSystemId() const
{
	Core::Instrument *inst(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(_managedInstrs.first()));
	if (inst) return inst->getId().serialNum(); 
	return _nullStr;
}

// Create the Instrument object, for either simulation and hardware mode.
// Call only for Rack slots
void RackConfigurator::updateInstrumentTable(int slot, RackInstID const &rinstrId, const ExtItf::ExternalInstrument &instr)
{
	Cosmos::PooledString drvName(rinstrId.instrId.getSystemDriverName().c_str());
	if (ExtRack::InstrFactoryItf::getSilo().find(drvName) || _plugins.find(drvName, false)) {
		if (showDebug)
			std::cout << "RackConfig: slotTB=" << slot << ": " << rinstrId.instrId << std::endl;
		rackInstIds.insert(std::make_pair(slot, rinstrId));
		extInstruments.emplace(slot, instr);
	}
}

// detect that RFE generators are present and responding
void RackConfigurator::probeRfe(int slot, RackInstID const &rinstrId)
{
	// probe gpib
	if (rinstrId.busInfo.getInterfaces().find(labelGpib) != std::string::npos)
		probeInstr(slot, rinstrId);

	else { // Ask RFSystem lib to Detect available SGS generators.
        int serNum = atoi(rinstrId.instrId.serialNum().c_str());
        const std::set<int> &genIds(RFSystem::RSGenDetector::detect(serNum)); // Returns set<serialNum> of detected SGS generators

        if (genIds.count(serNum)) {  // SGS Generator found.
            RFSystem::RSGenDetector::ConnectionTypes conType(RFSystem::RSGenDetector::getConnectionType(serNum));
            if (conType != RFSystem::RSGenDetector::Noop_Connection) {
                RackInstID newId(rinstrId.instrId, ExtItf::BusInfo(RFSystem::RSGenDetector::connectionTypeName(conType)), rinstrId.idQ);
                updateInstrumentTable(slot, newId);
            }
            else
                updateInstrumentTable(slot, rinstrId);
        }
        else if (genIds.empty() && rackInstIdsDefault.find(slot) != rackInstIdsDefault.end()) // only when no SGS gen devices were found, we probe gpib
                probeInstr(slot, rackInstIdsDefault.find(slot)->second);
	}
}

bool RackConfigurator::probeInstr(int slot, RackInstID const &rinstrId) {
	bool result(false);
	const std::string &type(rinstrId.busInfo.getInterfaces());

	typedef std::vector<std::string> ControllerNames;
	ControllerNames controllerNames(ebi.getControllerNames());
	auto controllerNameItrBegin = controllerNames.cbegin();
	auto controllerNameItrEnd = controllerNames.cend();
	auto controllerNameItr = std::find(controllerNameItrBegin, controllerNameItrEnd, type);

	if (controllerNameItr == controllerNameItrEnd) // we don't have an instance of this controller type, get out
		return false;

	const std::string &idQuery(rinstrId.idQ.getQuery());
	const std::string &idResponse(rinstrId.idQ.getExpectedResponse());
	if (showDebug) {
		std::cout << type<<" hw: probing address "<<rinstrId.busInfo.getBusId()<<", slot "<<slot
		          <<": query="<<idQuery<<", comp="<<idResponse<<std::endl;
	}
	const ExtItf::ExternalInstrument &instr(ebi.probeInstr(rinstrId.busInfo, rinstrId.idQ));
	const int address(rinstrId.busInfo.getBusId());
	if (instr.isValid()) {
          if (usedAddresses.count(type) && usedAddresses[type][address]) { //already have something at this address
            std::ostringstream detail, what;
            detail<<"Invalid "<<type<<" address for Slot S"<<slot<<". "<<type<<"_"<<address<<" already assigned to another slot.";
            what<<"RackConfigurator::probe Invalid "<<type<<" address";
            COSMOS_THROW(Cosmos::ValidationError, what.str(), detail.str());
          }
          usedAddresses[type] += address;
          updateInstrumentTable(slot, rinstrId, instr);
          if (showDebug)
            std::cout << "Found "<<type<<" device @ "<<address<<" : slot "<<slot<<std::endl;
          result = true;

	} else {
		if (showDebug)
			std::cout <<type<<" device @ "<<address<<" : slot "<<slot<<" : "<<idResponse<<" : wrong type "<<std::endl;
	}
	return result;
}

// Display the string returned by the meter, converting non-printing
// characters to hexadecimal numbers.
void RackConfigurator::displayResp ( const char *strResponse )
{
	int len = strlen (strResponse);
	if ( len == 0 ) {
		std::cout << "The response from the meter was of length " << len << std::endl;
		return;
	}

	std::cout << "     The string is " << "\"";
	for ( int i = 0 ; i < len; ++i ) {
		if (( strResponse[ i ] > 0x14 ) && ( strResponse[ i ] < 0x7F )) {
			std::cout << strResponse[ i ] << " " ;
		} else {
			std::cout << std::hex << std::showbase << (int)strResponse[ i ] << std::dec << " " ;
		}
	}
	std::cout << "\"" << std::endl;
}

//-----------------------------------------------------------------------------------
bool RackConfigurator::probe(bool simMode, const Core::TesterBusIf::InstrumentIDMap &simRef)
{
	if (!_managedInstrs.empty())	// Already processed, do not re-do.
		return true;

	rackInstIds.clear();
	usedAddresses.clear();
	RackInstIDMap rackInstIdsUser; // stores default user RackIds not added into rackInstIds in simRef loop

	// When running in simulation, build an instrument table that looks exactly
	// like the given simRef table (the unison_config entries).
	// When running on hardware, create an instrument table based on what is found
	// by probing. simRef may also provide some clues.
	// The exception is for the RF generators.  Since they are not fully PCIe-compliant,
	// we must look at the simRef table in order to know what to probe.
	for (Core::TesterBusIf::InstrumentIDMap::const_iterator itr(simRef.begin()), iEnd(simRef.end()); itr != iEnd; ++itr) {
		int slot(itr->first);
		if (rackSlotMask[slot]) { // only probe rack instruments
			Core::InstrumentId const &instrId(itr->second);
			bool const isRfe(rfeSlotMask[slot]);
			bool const isDmm(dmmSlotMask[slot]);

			// get bus label and bus id
			std::string comment(instrId.comment());
			int busId(-1);
			std::string labelBus;
			int cIdx(comment.find(';'));
			if (cIdx != std::string::npos)
				comment.resize(cIdx); // skip real comments starting with ';'
			size_t lblIdx(0);
			if (!comment.empty()) {
				const std::vector<std::string> &controllerNames(ebi.getControllerNames());
				auto controllerNamesItr = controllerNames.cbegin();
				auto controllerNamesEItr = controllerNames.cend();
				for ( ; controllerNamesItr != controllerNamesEItr; ++controllerNamesItr) {
					lblIdx = comment.find(*controllerNamesItr);
					if (lblIdx != std::string::npos) {
						const ExtItf::BusTypeController &busTypeController(ebi.getController(*controllerNamesItr));
						labelBus = comment.substr(lblIdx + (*controllerNamesItr).size() + 1); // +1 for '_' character
						std::istringstream strStream(labelBus);
						strStream >> busId;
						if (strStream.bad() || !busTypeController.isValidAddress(busId)) {
							std::ostringstream what, detail;
							detail<<"unison_config: Invalid "<<*controllerNamesItr<<" syntax for Slot S"
							      <<slot<<". Valid Syntax is "<<*controllerNamesItr
							      <<"_<address> with <address> between "
							      <<busTypeController.minAddress()<<" and "
							      <<busTypeController.maxAddress()<<".";
							what<<"RackConfigurator::probe Invalid "<<*controllerNamesItr
							      <<" address in unison_config file";
							COSMOS_THROW(Cosmos::ValidationError, what.str(), detail.str());
						} else {
							break;
						}
					}

				}
				try {
					labelBus.resize(labelBus.size() - 1);
				} 
                catch (std::exception &e) {
				}
                Cosmos::BaseException::clearException();
			}
			// get BusInfo
			ExtItf::BusInfo rbusInfo((isRfe) ? ExtItf::BusInfo(labelRFSupp) : ExtItf::BusInfo());
			int bucket;
			translator.systemSlot2physicalCageSlot(slot, bucket);
			int slotDef(slot);
			if (dmmSlotMask[slot])
				slotDef -= bucket << 1; // 2 resources per module
			ExtItf::InstrumentIdQuery *idQ(&ExtItf::InstrumentIdQuery::getNullIdQuery());
			bool isFound(false);
			RackInstIDMMap::const_iterator rtr(rackInstIdsDefault.lower_bound(slotDef));
			RackInstIDMMap::const_iterator rLast(rackInstIdsDefault.upper_bound(slotDef));
			for (;!isFound && rbusInfo.getInterfaces().empty() && rtr != rLast; ++rtr) {
				RackInstID const &rinstrIdDef(rtr->second);
				idQ = const_cast<ExtItf::InstrumentIdQuery *>(&rinstrIdDef.idQ);
				Core::InstrumentId const &instrIdDef(rinstrIdDef.instrId);
				if (instrIdDef.getName() == instrId.getName()) {
					RackInstIDMMap::const_iterator rtrNext(rtr);
					++rtrNext;
					if (instrIdDef.partNum() != instrId.partNum()) {
						if (rtrNext == rLast || rtrNext->second.instrId.getName() != instrId.getName()) {
							std::ostringstream detail;
							detail<<"unison_config: Invalid board syntax for Slot S"<<slot<<"= Board "<<instrId
							      <<". Expected Board name "<<instrIdDef.getName()<<", PartNumber "<<instrIdDef.partNum()<< ".";
							COSMOS_THROW(Cosmos::ValidationError, "RackConfigurator::probe Invalid Board syntax in unison_config file", detail.str());
						}
						//else // continue to check the next one with same board name but different PN#
					}
					else {
						isFound = rtrNext != rLast && rtrNext->second.instrId.partNum() != instrId.partNum();
						if (isRfe) // if listed here, it's rfe and gpib
							rbusInfo = rinstrIdDef.busInfo;
						else if (isDmm) {
							if (!simMode) {
								if (rinstrIdDef.busInfo.getInterfaces() == labelBus) {
									rbusInfo = ExtItf::BusInfo(rinstrIdDef.busInfo.getInterfaces(), busId);
								}
							}
							else // sim: use default; real not Rfe: no default, use autoprobe later to detect bus
								rbusInfo = rinstrIdDef.busInfo;
						}
					}
				}
			}

			RackInstID rinstrId(instrId, rbusInfo, *idQ);
			if (simMode) {
				// parse all simrefs in rack
				updateInstrumentTable(slot, rinstrId);
			}
			else {
				if (isRfe)
					probeRfe(slot, rinstrId); // probe RFE generators

				if (isDmm) {
					// no need to check for unicity of system meter as map guarantees that there is only one system meter slot
					bool valid(probeInstr(slot, rinstrId));
					if (!valid) // missing info: skip this board, will be autoprobed later
						rackInstIdsUser.insert(std::make_pair(slot, rinstrId)); // store user specified instId
				}
			}
		}
	}

	// fill with auto-probed instruments even if it's not listed in unison_config
	if (!simMode) {
		for (RackInstIDMMap::const_iterator rtr(rackInstIdsDefault.begin()), rEnd(rackInstIdsDefault.end()); rtr != rEnd; ++rtr) {
			int slot(rtr->first);
			RackInstID const &rinstrIdDef(rtr->second);

			if (!rackInstIds.count(slot)) { // not detected: autoprobe
				if (rfeSlotMask[slot])
					probeRfe(slot, rinstrIdDef); // probe RFE generators
				else if (dmmSlotMask[slot]) {
					RackInstIDMMap::const_iterator const &utr(rackInstIdsUser.find(slot));
					if (showDebug) {
						std::cout<<slot<<": def "<<rinstrIdDef.instrId;
						if (utr != rackInstIdsUser.end())
							std::cout<<" vs"<<(rinstrIdDef.instrId.partNum() == utr->second.instrId.partNum())<<" user "<<utr->second.instrId;
						std::cout<<std::endl;
					}

					if (utr != rackInstIdsUser.end() && rinstrIdDef.instrId.partNum() != utr->second.instrId.partNum())
						; // not the right PN as specified by user: continue to next
					else {
						const std::vector<std::string> &controllerTypes(ebi.getControllerNames());
						const std::string &busType(rinstrIdDef.busInfo.getInterfaces());
						if (std::find(controllerTypes.cbegin(), controllerTypes.cend(), busType) != controllerTypes.cend()) {
							if (!usedAddresses[busType][rinstrIdDef.busInfo.getBusId()])
								probeInstr(slot, rinstrIdDef);
						}
					}
				}
			}
		}
	}

	if (rackInstIds.empty())
		return false; //  No RFe boards = nothing to do.

	bool configErr(false);
	std::string hdrName;
	hdrName=(inSimMode() || simMode) ? "##RackConfigurator-SimMode" : "**RackConfigurator";
	if (Cosmos::AutoLog::isEnabled(Cosmos::AutoLog::TesterBus)) {
		Cosmos::AutoLog log; // AutoLog must be temp object since it CS-Locks/Unlocks.
		log<<hdrName<<": NumInstr="<<rackInstIds.size()<<std::endl;
	}

	for (RackInstIDMap::iterator itr(rackInstIds.begin()), iEnd(rackInstIds.end()); itr != iEnd; ++itr) {
//		Cosmos::BitMask availSlots(rackSlotMask);
//		availSlots -= Core::TesterBus::InstrumentTable::getInstrumentTable().getAllSlots();
//		int slots(availSlots.first());
		int slots(itr->first);
		if (slots < 0) {
			std::ostringstream detail;
			detail<<"userSlot="<<slots<<" "<<itr->second.instrId.getFullName();
			COSMOS_THROW(Cosmos::RuntimeError, "RackConfigurator::probe Out of available slots", detail.str());
		}
		Core::Instrument *instr(_createInstr(itr->second, slots));
		if (instr) {
			int bucket;
			translator.systemSlot2physicalCageSlot(slots, bucket);
			int slotu(translator.system2userSlot(slots));
			if (slotu <= 10) {
				--slotu;
				if (bucket > 0) slotu -= 5;
			}
			std::ostringstream idxName;
			idxName << "UBOX" << bucket << "_Slot" << slotu;
			instr->registerIndexName(idxName.str());
			Core::TesterBus::InstrumentTable::getInstrumentTable().add(slots, instr);
			_managedInstrs += slots;
                        std::cout << "  Created Instrument:" << *instr << std::endl;
		}
	}

	rackInstIds.clear();
	return true;
}

void RackConfigurator::config(Core::InstrumentConfig::ConfigMode cmode)
{
	Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());
	for(Cosmos::BitMask::iterator sItr(_managedInstrs.begin());	!sItr.atEnd(); ++sItr) {
		Core::Instrument *instr(iTbl.getInstrument(*sItr));
		if (instr)
			instr->getBus().busConfig(cmode);
		else
			COSMOS_THROW(Cosmos::RuntimeError,
						 "RackConfigurator::config Managed Instr not available", "");
	}
}

void RackConfigurator::init()
{
	Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());
	for(Cosmos::BitMask::iterator sItr(_managedInstrs.begin());	!sItr.atEnd(); ++sItr) {
		Core::Instrument *instr(iTbl.getInstrument(*sItr));
		if (instr) instr->getBus().busInit();
	}
}

void RackConfigurator::identifyInstrumentDrivers()
{
	// Load all instrumentDrivers for everything assure everything is identified.
	// Once the lists are emtpy (first pass) this part is a no-op.
	_plugins.loadAll();

	for(Cosmos::Silo::Map::const_iterator itr(InstrFactoryItf::getSilo().begin()),
			etr(InstrFactoryItf::getSilo().end()); itr != etr; ++itr) {
		InstrFactoryItf *factory(dynamic_cast<InstrFactoryItf*>(itr->second));
		if (factory)
			factory->identifyUnisonIDrivers();
	}
}

//-----------------------------------------------------------------------------------
Core::Instrument *RackConfigurator::_createInstr(const RackInstID &rackInstId, const int slot)
{
	Core::InstrumentId const &instrId(rackInstId.instrId);
	Cosmos::PooledString drvName(instrId.getSystemDriverName().c_str());
	// Valid IdEeprom detected.
	//  Try to create the instrument instance
	//  First, see if we have an instrument factory for this instrument name
	InstrFactoryItf *factory(dynamic_cast<InstrFactoryItf*>(InstrFactoryItf::getSilo().find(drvName)));

	if (!factory || factory->pluginPath().empty()) { // Try loading plugin if factory not already available.
		bool err(true);
		try {
			// Loaded instrument plugin, try finding instrument instance again
			if (_plugins.find(drvName, true))
				factory = dynamic_cast<InstrFactoryItf*>(InstrFactoryItf::getSilo().find(drvName));
			err = false;
		}
		catch (Cosmos::BaseException &e) {
			std::cout<<"***RackConfig: Exception detected loading factory "<<drvName<<"\n   "<<e.getErrorData().getDetail()<<std::endl;
		}
		catch (std::exception &e) {
			std::cout<<"***RackConfig: Std::Exception detected loading factory "<<drvName<<"\n   "<<e.what()<<std::endl;
		}
		catch (...) {
			std::cout<<"***RackConfig: Unknown-Exception detected loading factory "<<drvName<<std::endl;
		}
		Cosmos::BaseException::clearException();
		if (err)
			return 0;
	}
	// Finally return the created instrument.
	Core::Instrument *instr(0);
	if (factory) {
		try {
			const ExtItf::ExternalInstrument &extInstr(extInstruments.at(slot));
			ExtItf::BusInfo busInfo(rackInstId.busInfo.getInterfaces(), rackInstId.busInfo.getBusId());
			instr = factory->create(instrId, busInfo, extInstr);
		}
		catch (Cosmos::BaseException &e) {
			std::cout<<"***RackConfig: Exception detected creating instrument "<<drvName<<"\n   "<<e.getErrorData().getDetail()<<std::endl;
		}
		catch (std::exception &e) {
			std::cout<<"***RackConfig: Std::Exception detected creating instrument "<<drvName<<"\n   "<<e.what()<<std::endl;
		}
		catch (...) {
			std::cout<<"***RackConfig: Unknown-Exception detected creating instrument "<<drvName<<std::endl;
		}
		Cosmos::BaseException::clearException();
	}
	else
		std::cout <<"**Error: Could not load instrument plugin, unknown instrument name : \""<<drvName<< "\""<< std::endl;
	return instr;
}

//-----------------------------------------------------------------------------
void RackConfigurator::displayConfig(std::ostream &str, Core::ConfigDisplay::Flags flgs, const std::string &offsIn)
{
	if (Cosmos::OStreamFlags::isXml(str)) {
		str <<offsIn<<"<Configurator>";
		if ((int) flgs & Core::ConfigDisplay::Id) {
			auto controllerEItr = ebi.getControllerNames().cend();
			auto controllerWithInstanceEItr = ebi.getControllerNames(true).cend();
			str <<name()<<"<Mode ";
			for (auto controllerItr = ebi.getControllerNames().cbegin(); controllerItr != controllerEItr; ++controllerItr) {
				bool present = controllerWithInstanceEItr != std::find(ebi.getControllerNames(true).cbegin(), controllerWithInstanceEItr, *controllerItr);
				str <<*controllerItr<<"bus= ";
				if (!present) str <<"Not ";
				str << "Present";
			}
			str << (inSimMode() ? ">Sim" : ">Real");
			str<<"</Mode>"<<std::endl<<offsIn;
		}
		else if ((int) flgs & Core::ConfigDisplay::Name)
			str << name() << std::endl << offsIn;
		str <<"</Configurator>"<<std::endl;
		return;
	}
	std::string offs(offsIn);
	if ((int) flgs & Core::ConfigDisplay::Id) {
		str << offs << name();
		const std::vector<std::string> &controllerNames = ebi.getControllerNames();
		auto controllerEItr = controllerNames.cend();
		for (auto controllerItr = controllerNames.cbegin(); controllerItr != controllerEItr; ++controllerItr)
			str <<" "<<*controllerItr<<"bus";
		str << "  " << ((inSimMode()) ? "Sim" : "Real");
		str << std::endl;
		offs += "  ";
	}
	else if ((int) flgs & Core::ConfigDisplay::Name) {
		str << offs << name() << std::endl;
		offs += "  ";
	}

	if ((int) flgs & Core::ConfigDisplay::Extra) {
		str << offs << "Managed instrument slots:" << _managedInstrs << std::endl;
	}
}
