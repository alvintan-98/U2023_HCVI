/*
 * @file RFMUX_Instrument.cpp
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2022, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Venkat Kandasamy          02/07/2023           Updated PortMapping Table based on the new hardware design.
 *@author Venkat Kandasamy          12/13/2022           Created skeleton config driver based on HMM.
 *
 */

#include "RFMUX_Instrument.h" // 1st include to assure can compile standalone.
#include "RFMUX_Globals.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/time/CpuTickTime.h"
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include "config/infrastructures/InfrastrucSupport/caldata/RFGenericCalData.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "testerbus/resource/RsrcItemIter.h"
#include <iomanip>
#include <bits/stdc++.h>

#include "support_lib/rf_config/RFConfigManager.h"
#include "config/xseries_rd_brick/RD_BRICKGlobals.h"

#define INSTALL_REGTABLE 1
// #include "registers/RF32Brick.h"
#include "registers/RFMUX_BRICK.h"

using namespace LTXC;
using Xseries::RFMUX_Instrument;

namespace
{
	Xseries::InstrumentFactory<RFMUX_Instrument> RFMUXInstrumentFac("LTXC_PORTEXP");

	XDB::RegisterTable &RFMUXBig()
	{
		static XDB::RegisterTable *instance = new XDB::RegisterTable("RFMUX_Big", LTXC::RFMUX_BRICK::BIG::installRegTable, true); // TODO
		return *instance;
	}
}

RFMUX_Instrument::RFMUX_Instrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus *regBus) : Instrument(id),
																														 // This is a big bus-only instrument.  Ignore the passed-in huge bus arg, if any.
																														 _myBus(_instrInfo, bigBus, 0),
																														 _board(_instrInfo, _myBus.getBigBus(), _myBus.idEeprom()),
																														 _msbHelper(_board)
{
	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_board);

	_myBus.updateRegTbl(RFMUXBig());

	// After all registration finalize the Construction.
	_myBus.finalizeConstruction();
	_board.finalizeConstruction();
}

RFMUX_Instrument::~RFMUX_Instrument()
{
}

const std::string &RFMUX_Instrument::getInstallDir() const
{
	return RFMUXInstrumentFac.findInstallDir();
}

const std::string &RFMUX_Instrument::getFactoryName() const
{
	return RFMUXInstrumentFac.name();
}

void RFMUX_Instrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool RFMUX_Instrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _board.checkAndClearStatus(estat);
	return err;
}

void RFMUX_Instrument::initialize(Core::HWContext &hwc)
{
	if (!isConfigured())
		return;

	// XSeries BigBus instruments must initialize individually (serially).
	Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void RFMUX_Instrument::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured())
		return;

	// XSeries BigBus instruments must reset individually (serially).
	Instrument::resetSerial(hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void RFMUX_Instrument::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured())
		return;

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

//---------------------------------------------------------------------------
// This method installs the RFMUX RF-IDriver which implements all the RFMUX RF properties.
void RFMUX_Instrument::instantiateDrivers()
{
	CommonSys::PluginFinder::loadIDriver("Xseries", "rfmux", getInstallDir());
}

void RFMUX_Instrument::identifyUnisonIDrivers()
{
}

//---------------------------------------------------------------------------
int RFMUX_Instrument::getResourceSpaceSize() const
{
	// System determines alignment rules within and across types.
	return MAX_CHANNELS_PER_RFMUX + MAX_CHANNELS_SOURCE_RF;
}

void RFMUX_Instrument::hwProbe(Core::HWContext &hwc)
{
	_board.hwProbe(hwc);

	// For simulation, update module configuration based on variation ID
	if (hwc.isSimMode())
	{
		const Core::Instrument::InstrModList &mList(getModules());
		
		int variationId(atoi(getInstrInfo().getId().variationId().c_str()));
		//with variation passed in, only enable variation number of modules (1-4)
		if (variationId > 0)
		{
		    if (variationId > 4) variationId = 4;
		    
			for (unsigned int i(0); i < mList.size(); ++i)
			{
				int myId(mList[i]->getName().back() - '1'); // current module #
				if ((myId >= variationId))
				{
					setState(*mList[i], NonExistent);
				}
			}
		}
		else
		{
		
            // with normal -00 variation, only 4 modules max are being used, disable 5-8 in sim
            for (unsigned int i(0); i < mList.size(); ++i)
			{
                int myId(mList[i]->getName().back() - '1'); // current module #
				if ((myId >= 4))
				{
					setState(*mList[i], NonExistent);
				}
            }
		}
	}

    int numModules = 0;
	for (int moduleId = 0; moduleId < MAX_MODULE_SLOTS_RFMUX_MSB; moduleId++)
	{
		Core::InstrumentModule *mod(findModule("Fem" + std::to_string(moduleId + 1)));
		if (mod && mod->isConfigured())
		{
			numModules++;
		}
	}

	if (numModules == 3 || numModules == 4)
		_dualBrick = true;

	Cosmos::BitMask xMsk; // The RFMUX is on the XSeries register bus.

    int idx = 0;
    //add source RF resources first
    for (int i = 0; i < MAX_CHANNELS_SOURCE_RF;)
    {
        xMsk += idx + getBaseRsrc();
        idx++;
        
        if (_dualBrick)
            i += 1;
        else
            i += 2;
    }

    int totalRFMUXresources = _dualBrick? MAX_CHANNELS_PER_RFMUX : MAX_CHANNELS_PER_RFMUX / 2;
	for (int i = 0; i < totalRFMUXresources; i++)
	{
        xMsk += idx + getBaseRsrc();
		idx++;
	}
	_myBus.initBus(xMsk);

	registerRsrcList(xMsk);
	_state = Instanciated;
}

namespace
{

	static int PortMappingTable[MAX_CHANNELS_PER_RFMUX_PORT + 1][MAX_PORTS_PER_RFMUX] = {{25, 26, 27, 28, 29, 30, 31, 32}, //<--------- RedDragon PassThrough ports
																					{33, 34, 35, 36, 37, 38, 39, 40},  //<--------- Port Mux ports start
																					{41, 42, 43, 44, 45, 46, 47, 48},
																					{49, 50, 51, 52, 53, 54, 55, 56},
																					{57, 58, 59, 60, 61, 62, 63, 64}}; //<--------- Port Mux Ports end

	int getRDThruPorts(int idx)
	{
		if (idx >= MAX_PORTS_PER_RFMUX)
			idx = 0;

		return PortMappingTable[0][idx];
	}

	//------------------------------------------------------------------------------------------
	// The RFMUX BrickConfiguration helper.  This owns the setup of how the RFMUX instrument
	//  connects to the Generators and Dig's in the system.
	//  This is customized per brick type to handle it's paticulars.
	//  For RFMUX, this is:
	//  . parseConfig: Use default rfmsb connection parsing.
	//  . addDependencies: Assign all Lo and Generators to Brick inputs.
	//  . finalizeConfig:  Verify RF configuration is correct.
	Cosmos::PooledString psBRICK("BRICK");

	class RFMUXConfigHelper : public RFSystem::RfBrickConfigHelper
	{
		~RFMUXConfigHelper() {} // Helpers are never deleted.
		int numModules;

	public:
		RFMUXConfigHelper(const Core::InstrumentInfo &iInfo, int numMod) : RfBrickConfigHelper(iInfo)
		{
			numModules = numMod;
		}
		RFMUXConfigHelper(const RFMUXConfigHelper &) = delete;			  // No copies.
		RFMUXConfigHelper &operator=(const RFMUXConfigHelper &) = delete; // No assignment.

		void addDependencies()
		{
			Core::Resource portChannels("RF_CONTROL_PORT");
			Core::Resource ourRsrcs(getInstrInfo().getManagedResources());

			std::string rfOBase("Slot" + std::to_string(getInstrInfo().getSlotId() - 2) + ".RF_");
			std::string rfEBase("Slot" + std::to_string(getInstrInfo().getSlotId() - 1) + ".RF_");
            
            bool dualBrick = (numModules == 3 || numModules == 4);

			int passThruIter = 0;
			for (Core::RsrcItemIter rItr(ourRsrcs); !rItr.atEnd(); ++rItr)
			{
				int passThroughPort = -1;

				int relativeId = (*rItr).getInstrRelativeId();
				int numChannelsSourceRF = dualBrick? SOURCE_RF_CHANNELS_PER_BRICK * 2 : SOURCE_RF_CHANNELS_PER_BRICK;

				//first 32 resources are source RF pins, pass through to same pin
				if (relativeId < numChannelsSourceRF)
                    passThroughPort = dualBrick? (relativeId + 1) : ((relativeId + 1) * 2 - 1);
				else
                    passThroughPort = getRDThruPorts(passThruIter);

				bool isEven = passThroughPort % 2 == 0 ? true : false;
				std::string rfName(isEven ? rfEBase : rfOBase);

				rfName += std::to_string(passThroughPort);

				Core::Resource overlayPort(rfName);
				InstrHelper *bCfg(RFSystem::HwConfigTable::get().getHelper(overlayPort));		

				if (bCfg && (bCfg->getConfigType() == psBRICK) &&
					portChannels.hasIntersect(overlayPort) && overlayPort.isSingle())
				{
					// We have parsed a valid Port overlay connection.
					std::string portMuxName((*rItr).getName());

					Core::Resource muxPort(portMuxName);
					if (muxPort.fullyContains(*rItr))
					{ // Our parsed names all match, make the connection.
						RFSystem::AttributeMap atMap;
						RFSystem::PooledStringList plist;
						plist.push_back(Cosmos::PooledString(portMuxName.c_str()));
						plist.push_back(Cosmos::PooledString(rfName.c_str()));
						const Core::ResourceItem &src(translateConnectionRsrcItem(muxPort.getFirstResourceItem(), portMuxName, atMap));
						const Core::ResourceItem &dst(bCfg->translateConnectionRsrcItem(overlayPort.getFirstResourceItem(), rfName, atMap));
						Core::ResourceManager::Reference().growResourceGroup("RF_OVERLAID_PORT", dst.getMask());
						registerConn(new RFSystem::RfConnectionSequence(src, dst, plist, atMap));

						//std::cout << "portMuxName , reddragon_Port, src , dst, muxPort = " << portMuxName << ", " << rfName << ", " ;
						//std::cout << src << ", " << dst << ", " << muxPort << std::endl;
					}
				}

				if (numModules == 2)
					passThruIter += 2; // this is single brick configuration, it uses only 4 RD pass through ports 25, 27, 29, 31
				else
					passThruIter += 1; // this is dual brick configuration, it uses all 8 RD pass through ports 25, 26, 27, 28, 29, 30, 31, 32				

				if (passThruIter >= MAX_PORTS_PER_RFMUX )
					passThruIter = 0;
			}
		}

		bool validateConfig(std::ostream &ostr) // Runs once after finalize.
		{
			bool cfgErr(false);
			return cfgErr;
		}
	};

}
void RFMUX_Instrument::createSpecialGroups()
{
	Core::ResourceManager &rMngr(Core::ResourceManager::Reference());
	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	//     Then do the groups.
	int slot(getSlotId());
	std::string baseName("Slot" + std::to_string(slot) + ".RF_");
	Cosmos::BitMask tMsk, fullMsk;
	std::string portName;

	int portNumber = 0;
	int numModules = _dualBrick? 4 : 2;
	int portIdx = 0;

    //add RD channels 1..32
    for (int i = 1; i <= MAX_CHANNELS_SOURCE_RF; )
    {
        tMsk = 0;
        portNumber = i;
        tMsk += portIdx + getBaseRsrc();
        portName = baseName + std::to_string(portNumber);
        rMngr.createResourceGroup(portName, tMsk);
        fullMsk |= tMsk;

        if (_dualBrick)
            i += 1;  // this is dual brick configuration, add all 32 Port Mux ports
        else
            i += 2; // this is single brick configuration, only add 16 Port Mux ports
            
        portIdx++;
    }

    //add RFMUX channels 33..64
	for(int i = 1; i <= MAX_CHANNELS_PER_RFMUX_PORT; i++)
	{
		int j = 0;
		for (; j < MAX_PORTS_PER_RFMUX; )
		{
			tMsk = 0;
			portNumber = PortMappingTable[i][j];
			tMsk += portIdx + getBaseRsrc();
			portName = baseName + std::to_string(portNumber);
			rMngr.createResourceGroup(portName, tMsk);
			fullMsk |= tMsk;

			if (_dualBrick)
				j += 1;  // this is dual brick configuration, add all 32 Port Mux ports
			else
				j += 2; // this is single brick configuration, only add 16 Port Mux ports	

			portIdx++;
		}
	}

	baseName.pop_back();
	rMngr.growResourceGroup(baseName, fullMsk);
	rMngr.growResourceGroup("PORTEXP", fullMsk);
	rMngr.growResourceGroup("RF_CONTROL_PORT", fullMsk);
	rMngr.growResourceGroup("RF_CONTROL_INTERPOSER", fullMsk);

	std::string slotRName(getIndexName());
	Core::Resource cRsrc(slotRName);
	if (cRsrc.any())
		slotRName += "_BRICK"; // Create a unique name, do not overwrite
	tMsk = 0;
	tMsk += getSlotId(); // Rem Brick id is the Slot# not the ports.
	rMngr.createResourceGroup(slotRName, tMsk);
	rMngr.growResourceGroup("RF_CONTROL_BRICK", tMsk);
	fullMsk += tMsk;
	rMngr.growResourceGroup("RF_CONTROLABLE", fullMsk); // Both Brick and port items.

	// Create our rfConfigHelper.  It self registers upon instantiation.
	//  The RFSystem::HwConfigTable::RfBrickConfigHelper owns brick ID assignment.
	RFMUXConfigHelper *cfgHelper(new RFMUXConfigHelper(getInstrInfo(), numModules));
	rMngr.createResourceGroup(_board.getName() + std::to_string(cfgHelper->getConfigTypeId()), fullMsk);
	rMngr.createResourceGroup("RF_BRICK" + std::to_string(cfgHelper->getConfigTypeId()), fullMsk);
}

void RFMUX_Instrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc))
		_state = ConfigError;
	else
		Instrument::configFinalize(hwc, cmode);
}

//-----------------------------------------------------------------------
// Initalize the BRICK (may occur multiple times after power-on).
void RFMUX_Instrument::selfInit(Core::HWContext &hwc)
{
	selfReset(hwc);
	if (_state >= Configured)
	{
		// Make sure the cal data object gets constructed before cal expired
		// checking occurs.
		try
		{ // catch the exception in case of bad calData reference and output the error message
			std::string calName("PORTEXP_" + getId().serialNum() + "Calibration");
			RFGenericCalData &caldata(RFGenericCalData::reference(getInstrInfo(),
																  calName, Core::InstrCal::READONLY_CAL));
			if (0)
				caldata.isValid(); // Hack to get around unused-variable warning
		}
		catch (Cosmos::BaseException &exc)
		{
			std::cout << std::endl
					  << "**** Warning: Failed to reference calData." << std::endl
					  << " Instrument=" << getInstrInfo().getName()
					  << " Slot=" << getInstrInfo().getSlotId()
					  << ", error:" << exc.getErrorData().getDetail()
					  << std::endl;
		}
		Cosmos::BaseException::clearException();
	}
}