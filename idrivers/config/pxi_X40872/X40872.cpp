/*************************************************************************\    
* (c) Copyright 2011-2014 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/

///////////////////////////////////////////////////////////////////////////////
// X40872 - Quad 4 to 1 RF Multiplexer 3GHz 50 Ohm MCX

#include "X40872.h" // 1st include to assure can build standalone

#include "cosmlib/exception/Exceptions.h"
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"  // for CommonSys::PluginFinder
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "config/infrastructures/PxiInfrastruc/InstrumentFactory.h"

#include "support_lib/rf_config/RFConfigManager.h"

#include <boost/regex.hpp>
#include "X40872_globals.h"
#include "support_lib/scpi/std_socket.h"

using namespace LTXC;
using PxiRack::X40872;

namespace
{
    PxiRack::InstrumentFactory<X40872> instrFac(UTL_X40872_FULL_NAME);
}

X40872::X40872(const Core::InstrumentId &id) :
        Instrument(id), bus(_instrInfo)
{
    registerCore(bus, bus.idEeprom(), bus.instrHistory(), bus.calDataStore());
}

X40872::~X40872()
{
}

bool X40872::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
    return false;  // No Error.
}

const std::string &X40872::getInstallDir() const
{
    return instrFac.findInstallDir();
}

const std::string &X40872::getFactoryName() const
{
    return instrFac.name();
}

// Our assigned getSlotId() is our only resource.
int X40872::getResourceSpaceSize() const
{
    return MAX_RESOURCES_PER_X40872;
}

void X40872::getThreadableRsrcTable(ThreadableRsrcTable &threadRsrcs)
{
}

void X40872::hwProbe(Core::HWContext &hwc)
{
    Cosmos::BitMask rsrcMsk;  // Establish our resource / bus assignment.

    // Allocate all channel resources's as they all exist when the instrument exists.
    int jdx(getBaseRsrc());
    for (int idx(MAX_RESOURCES_PER_X40872); --idx >= 0; ++jdx)
        rsrcMsk += jdx;

    bus.initBus(rsrcMsk);  // Update rsrc masks.
    registerRsrcList(rsrcMsk);  // Report total to our parent.
    _state = Instanciated;
}


void X40872::initialize(Core::HWContext &)
{
    boost::regex ex("(SCPI)://([^/ :]+):(\\d*)/(SLOT)?(\\d+).*", boost::regex::perl | boost::regex::icase);
    boost::cmatch what;

    // No longer need to initialize here - now done in RF physical drivers
    // if (regex_match(bus.getInstrInfo().getId().comment().c_str(), what, ex))
    // {
    //     std::string host(what[2].first, what[2].second);
    //     std::string port(what[3].first, what[3].second);
    //     std::string slot(what[5].first, what[5].second);
    //     int slotNo = stoi(slot);

    //     SCPI::STD_SOCKET socket(host, stoi(port));
    //     socket.WriteStringFmt("ROUTE:CLOSE(@%1d103,%1d203)", slotNo, slotNo);
    // }
}

void X40872::fullReset(Core::HWContext &)
{
}

void X40872::fastReset(Core::HWContext &)
{
}

//----------------------------------------------------------------------------------
void X40872::instantiateDrivers()
{
    // directly load associated PhysicalDrivers.
//    CommonSys::PluginFinder::loadIDriver("PXI", "X40872_mtx", getInstallDir());
}

void X40872::identifyUnisonIDrivers()
{
}

//---------------------------------------------------------------------------------------
namespace {
    Cosmos::PooledString psMux("MUX");
    Cosmos::PooledString psAWG("AWG");
    Cosmos::PooledString psGEN("GEN");

	class MuxConnection : public RFSystem::RfConnectionSequence {
		RFSystem::RfConnectionList _nest;
	public:
		MuxConnection(const Core::ResourceItem &src, const Core::ResourceItem &mux, const Core::ResourceItem &dst,
					  const RFSystem::PooledStringList &seq, const RFSystem::AttributeMap &ats):
			RfConnectionSequence(src,dst,seq,ats)
		{
			_nest.push_back(new RfConnection(src, mux));
			_nest.push_back(new RfConnection(mux, dst));
		}
		~MuxConnection() {
			for(; !_nest.empty(); _nest.pop_back())
				delete _nest.back();
		}
		bool isNest() const { return true; }
		const RFSystem::RfConnectionList &getNest() const { return _nest; }

		MuxConnection(const MuxConnection&) = delete;
		MuxConnection &operator=(const MuxConnection&) = delete;
	};

	class PMuxConfigHelper : public RFSystem::HwConfigTable::InstrHelper {
        RFSystem::RfConnectionList _obsoleteConnections; // To stop memory leaks.
	public:
		PMuxConfigHelper(const Core::InstrumentInfo &iInfo):
			InstrHelper(iInfo, psMux) { 
		}
		~PMuxConfigHelper() {
		}
		bool isValidConfigString(const std::string &rfStr) {
			const char* cptr(caselessCompare(rfStr.c_str(), "rfmux"));
			if (!cptr) return false; // Not a mux item.
			char c;
			while(isdigit(c = *cptr++));
			if (c                != '_') return false;
			if (toupper(*cptr++) != 'C') return false;
			if (!isdigit(*cptr++))       return false;
			while(((c = *cptr++) != 0) && (c != '=') && isspace(c)); 
			if (c != '=') return false;
			return true; // Valid rfmux#_C# = xxx string.
		}

		ParseState checkGen34syntax(const std::string &rfStr) {
			const char* cptr(caselessCompare(rfStr.c_str(), "rfgen"));
			if (!cptr) return NotMine; // Not a gen item.
			int genNum(*cptr++ - '0');
			if ((genNum != 3) && (genNum != 4)) return NotMine;
			std::string genId(rfStr.substr(0, (int)(cptr-rfStr.c_str())));
			Core::Resource genRsrc(genId);
			if (!genRsrc.empty()) return NotMine; // A valid generator exists, this is not ours to parse.
			genId.back()-=2;
			genRsrc.updateId(genId.c_str());
			if (genRsrc.empty()) return NotMine; // OverRide generator does not exists.
			RFSystem::HwConfigTable::InstrHelper *genCfg(RFSystem::HwConfigTable::get().getHelper(genRsrc));
			if (!genCfg || (genCfg->getConfigType() != psGEN)) return NotMine;

			if (        *cptr++ != '_') return BadParse;
			char c;
			if (!(((c = toupper(*cptr++)) == 'I') || (c == 'Q'))) return BadParse;
			std::string genStr(rfStr.substr(0, (int)(cptr-rfStr.c_str())));
			while(((c = *cptr++) != 0) && (c != '=') && isspace(c)); 
			if (c != '=') return BadParse;
			while(((c = *cptr++) != 0) && isspace(c));

			std::string awgName;
			for(; isprint(c) && !isspace(c) && (c != ';'); c = *cptr++) awgName += c;
			if (caselessCompare(awgName.c_str(), "awgks") == 0) return NotMine; // Not awgks over-ride syntax.

			Core::Resource awgRsrc(awgName);
			RFSystem::HwConfigTable::InstrHelper *awgCfg(RFSystem::HwConfigTable::get().getHelper(awgRsrc));
			if (awgCfg && (awgCfg->getConfigType() == psAWG) && awgRsrc.isSingle()) { 
				// We have parsed a valid AwgKS to Gen RFConnection.
				RFSystem::AttributeMap atMap;
				RFSystem::PooledStringList plist;
				plist.push_back(Cosmos::PooledString(awgName.c_str()));
				plist.push_back(Cosmos::PooledString(("RFMUX"+std::to_string(getInstrInfo().getSlotId())).c_str()));
				plist.push_back(Cosmos::PooledString(genStr.c_str()));
				const Core::ResourceItem &src(awgCfg->translateConnectionRsrcItem(awgRsrc.getFirstResourceItem(),awgName,atMap));
				const Core::ResourceItem &mux(Core::Resource(getInstrInfo().getRsrcId()).getFirstResourceItem());
				const Core::ResourceItem &dst(genCfg->translateConnectionRsrcItem(genRsrc.getFirstResourceItem(),genStr,atMap));
				registerConn(new MuxConnection(src,mux,dst,plist,atMap)); // Make new connection.
				awgCfg->setConfigId(genNum); // Set AWG configID to match the Generator3/4 ID.
				return ParseOk;
			}
			return MissingHardware;
		}

		ParseState parseConfig(const std::string &rfStr) {
			const char* cptr(caselessCompare(rfStr.c_str(), "rfmux"));
			if (!cptr) return checkGen34syntax(rfStr); // Not a mux item.
			char c;
			int slotNum(0);
			for(; isdigit(c = *cptr++); slotNum += c - '0') slotNum *= 10;
			if (slotNum != getInstrInfo().getSlotId()) return NotMine; // Not our Id item.
			if (c != '_') return BadParse;
			if (toupper(*cptr++) != 'C') return BadParse;
			if (!isdigit(c = *cptr++)) return BadParse;

			std::string muxStr(rfStr.substr(0, (int)(cptr-rfStr.c_str())));
			while(((c = *cptr++) != 0) && (c != '=') && isspace(c)); 
			if (c != '=') return BadParse;

			// Expect line: RFMUX#_C# = RFGEN#_&, P# = <AWG>#_J#, .. ;
			std::string genName;
			while(((c = *cptr++) != 0) && isspace(c));
			for(; isprint(c) && !isspace(c) && (c != ','); c = *cptr++) genName += c;
			while((c != 0) && (c != ',') && isspace(c)) c = *cptr++;
			if (c != ',') return BadParse;

			ParseState pState(ParseOk);
			Core::Resource genRsrc(genName);
			InstrHelper *genCfg(RFSystem::HwConfigTable::get().getHelper(genRsrc));
			if (genCfg && (genCfg->getConfigType() == psGEN) && genRsrc.isSingle()) { 

				// We have parsed a valid MUX connection to a Gen Input.
				int inCount(0);
				while (c == ',') {
					while(((c = *cptr++) != 0) && isspace(c)); 
					if (toupper(c)       != 'P') return BadParse;
					if (!isdigit(c = *cptr++))   return BadParse;
					int mportN = c - '0'; // Mux Port Num
					while(((c = *cptr++) != 0) && (c != '=') && isspace(c)); 
					if (c != '=') return BadParse;

					// Expect line: P# = <AWG>#_J# [,;]
					std::string awgName;
					while(((c = *cptr++) != 0) && isspace(c));
					for(; isprint(c) && !isspace(c) && (c != ','); c = *cptr++) awgName += c;
					while((c != 0) && (c != ',') && (c != ';') && isspace(c)) c = *cptr++;
					Core::Resource awgRsrc(awgName);
					InstrHelper *awgCfg(RFSystem::HwConfigTable::get().getHelper(awgRsrc));
					if (awgCfg && (awgCfg->getConfigType() == psAWG) && awgRsrc.isSingle()) { 
						RFSystem::AttributeMap atMap;
						RFSystem::PooledStringList plist;
						plist.push_back(Cosmos::PooledString(awgName.c_str()));
						plist.push_back(Cosmos::PooledString((muxStr+".P"+std::to_string(mportN)).c_str()));
						plist.push_back(Cosmos::PooledString(genName.c_str()));
						const Core::ResourceItem &src(awgCfg->translateConnectionRsrcItem(awgRsrc.getFirstResourceItem(),awgName,atMap));
						const Core::ResourceItem &mux(Core::Resource(getInstrInfo().getRsrcId()).getFirstResourceItem());
						const Core::ResourceItem &dst(genCfg->translateConnectionRsrcItem(genRsrc.getFirstResourceItem(),genName,atMap));
						RFSystem::RfConnection *myCon(new MuxConnection(src,mux,dst,plist,atMap)); // Make new connection.

						RFSystem::RfConnectionList cLst(findExisting(src,dst));
						if (cLst.empty()) registerConn(myCon); // Register new connection.
						for(unsigned int i(0); i<cLst.size(); ++i) {
							replaceConn(myCon, cLst[i]);
                            // Save prior connection to stop memory leak. 
                            _obsoleteConnections.push_back(cLst[i]); 
                            // Cannot delete since connections are static const once created.  
                            // We do not know who has a pointer to this before it was replaced.
                        }

						if (inCount == 0) // For fist connection, set AWG configID to match the Generator ID.
							awgCfg->setConfigId(genCfg->getConfigTypeId());
						inCount++;
					}
					else pState = MissingHardware;
				}
				if ((c != 0) && (c != ';')) return BadParse;
			}
			else pState = MissingHardware;

			return pState;
		}
	};
}

//----------------------------------------------------------------------------------
// Create the special Resource Groups for the instrument.
void X40872::createSpecialGroups()
{
    // Create uniquely numbered pre-defined names for resources's.
    //  ** Do the individual Names first so the Resources pick up these names.
    //     Then do the groups.
    Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	Cosmos::BitMask tMsk, fullMsk;
    // No Adapter board channels so Slot#.xx base name is not defined.
    // So define names matching connectors ID for usage in RFConnectionMap 
    std::string baseName("RFMUX"+std::to_string(getSlotId())+"_C");
    for(int idx(0); idx < MAX_RESOURCES_PER_X40872; ++idx) {
		tMsk = 0; tMsk += idx + getBaseRsrc();
        std::string chnName(baseName + std::to_string(idx+1));
        rMgr.createResourceGroup(chnName, tMsk);
        fullMsk |= tMsk;
	}
    rMgr.growResourceGroup("RF_CONTROLABLE", fullMsk);
    rMgr.growResourceGroup("RF_CONTROL_MUX", fullMsk);

	new PMuxConfigHelper(getInstrInfo()); // Self registers upon instantiation.
}
