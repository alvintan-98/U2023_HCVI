/*************************************************************************\    
* (c) Copyright 2010-2016 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "SDU3Instrument.h" // Assure can build standalone
#include "core/testerbus/manager/InstrumentTable.h"
#include "VTAPGlobals.h"
#include "../phx_sdu/SDUGlobals.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "config/infrastructures/PhxInfrastruc/loadboard/LoadBoardHandler.h"
#include "Sdu3LbrdEventBus.h"

using namespace LTXC;
using Phoenix::SDU3Instrument;

//----------------------------------------------------------------------------------
namespace {
	const Core::InstrumentId dfltId("LTXC","PHX_SDU3","00.AA");
	std::string nullStr;
	enum relativeResourceAssignments {
		RelRsrcSysThc   = 8
	};

}

//----------------------------------------------------------------------------------
//----------------------------------------------------------------------------------
SDU3Instrument::SDU3Instrument(const Core::InstrumentId &id, Phoenix::CPInativeModule &myBus):
  Instrument(id), _sduBus(_instrInfo, myBus), _sduId(&Core::Eeprom::getNullEeprom()),
  _sduMod(_instrInfo, _sduBus.getRegisterBus("Seg2")),
  _lbrdHandler(0)

{
    registerCore(_sduBus, _sduId, Core::InstrumentHistory::getNullHistory(), Core::Eeprom::getNullEeprom());
    registerModule(_sduMod);
    // Register the LbrdEventBus capabilities.
    Sdu3LbrdEventBus::registerToLink(_sduBus.getEventLink(), myBus.getEventLink());
    _sduMod.finalizeConstruction();
}

SDU3Instrument::~SDU3Instrument()
{
}

//----------------------------------------------------------------------------------
void SDU3Instrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
    Cosmos::BitMask bMsk;
    bMsk += getSlotId();
    tTbl.push_back(bMsk);
    bMsk  = getInstrInfo().getRsrcId().getMask();
    bMsk -= getSlotId();
    bMsk -= bMsk.first(); // FIXME  The SDU3 contains the THC Rsrc currently as the first Rsrc.  This should be fixed.
    tTbl.push_back(bMsk);
}

bool SDU3Instrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
    bool err(_sduMod.checkAndClearStatus(estat));
	return err;
}

const Core::InstrumentId &SDU3Instrument::getDefaultId()
{
	return dfltId;
}

const std::string &SDU3Instrument::getInstallDir() const
{
	return nullStr;
}

const std::string &SDU3Instrument::getFactoryName() const 
{
	return dfltId.getSystemDriverName();
}

int  SDU3Instrument::getResourceSpaceSize() const
{
	int numRsrcs(2+MAX_CHANNELS_PER_BOARD_SDU3CBIT +
		     MAX_CHANNELS_PER_BOARD_VTAPPS +
		     MAX_CHANNELS_PER_BOARD_VTAPSYNC +
		     MAX_CHANNELS_PER_BOARD_VTAPI2CID +
		     MAX_CHANNELS_PER_BOARD_VTAPI2C +
		     MAX_CHANNELS_PER_BOARD_VTAPSPI +
		     MAX_CHANNELS_PER_BOARD_VTAPCAL);
	return numRsrcs;
}

void SDU3Instrument::hwProbe(Core::HWContext&)
{
	Cosmos::BitMask seg2Msk;
	int jdx(getBaseRsrc());
	Cosmos::BitMask seg2MskHw;
	seg2MskHw += jdx;
	seg2Msk += jdx++; // For THC
	for (int idx(MAX_CHANNELS_PER_BOARD_SDU3CBIT);  --idx >= 0; ++jdx) seg2Msk += jdx; // 000 - 31 32 cbits
	for (int idx(MAX_CHANNELS_PER_BOARD_VTAPPS);    --idx >= 0; ++jdx) seg2Msk += jdx; // 32 - 34 3 Power
	for (int idx(MAX_CHANNELS_PER_BOARD_VTAPSYNC);  --idx >= 0; ++jdx) seg2Msk += jdx; // 40  1 EventBus
	for (int idx(MAX_CHANNELS_PER_BOARD_VTAPI2CID); --idx >= 0; ++jdx) seg2Msk += jdx; // 48 IDPROM I2C
	for (int idx(MAX_CHANNELS_PER_BOARD_VTAPI2C);   --idx >= 0; ++jdx) seg2Msk += jdx; // 49 User I2C
	for (int idx(MAX_CHANNELS_PER_BOARD_VTAPSPI);   --idx >= 0; ++jdx) seg2Msk += jdx; // 50 SPI
	for (int idx(MAX_CHANNELS_PER_BOARD_VTAPCAL);   --idx >= 0; ++jdx) seg2Msk += jdx; // 51 DCCAL

	registerRsrcList(seg2Msk); // Report total to our parent.
	_sduBus.initBus(2, seg2Msk, seg2MskHw); // Update seg2 rsrc masks.

	_state = Instanciated;
}

// Create the special Resoruce Groups for the instrument.
void SDU3Instrument::createSpecialGroups()
{
    //--------------------------------------------------------
    // Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	//     Then do the groups.
    //--------------------------------------------------------
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	Cosmos::BitMask tMsk, gmsk;
	std::stringstream imaName;
	int slot = getSlotId();
	imaName<<"IMA"<<_sduBus.getPciFabric().getImaId();

	std::string chnName;

	gmsk += getBaseRsrc();
	rMgr.createResourceGroup((imaName.str()+"_THC"), gmsk);
	int jdx(1);
	//	jdx++;
	gmsk = 0;
	// 32 CBIT Outputs and Inputs
	for (int idx(0); idx < MAX_CHANNELS_PER_BOARD_SDU3CBIT; ++idx, ++jdx) {
		tMsk = 0;
		tMsk += jdx + getBaseRsrc();
		gmsk += jdx + getBaseRsrc();
		PHXResourceHelper::createNumberedResourceGroup(idx + 1, slot, MAX_CHANNELS_PER_BOARD_SDU3CBIT, UTL_PHX_CHDESIG_CBIT, chnName, tMsk);
	}
	PHXResourceHelper::growResourceGroup(slot, UTL_PHX_CHDESIG_CBIT, gmsk);
	PHXResourceHelper::growResourceGroup(RSC_GRP_SDU3CBIT, gmsk);
	//	while (jdx % 8)
	//		++jdx;

	// 1 each for the 3 power supplies
	gmsk = 0;
	tMsk = 0; tMsk += jdx + getBaseRsrc(); PHXResourceHelper::createNumberedResourceGroup(1, slot, MAX_CHANNELS_PER_BOARD_VTAPP5V,  UTL_PHX_CHDESIG_P5,  chnName, tMsk);
	PHXResourceHelper::growResourceGroup(slot, UTL_PHX_CHDESIG_P5,  tMsk); // Power Supply 5V
    PHXResourceHelper::growResourceGroup(RSC_GRP_SDUP5V, tMsk);

	gmsk += jdx + getBaseRsrc();
	tMsk = 0; tMsk += ++jdx + getBaseRsrc(); PHXResourceHelper::createNumberedResourceGroup(1, slot, MAX_CHANNELS_PER_BOARD_VTAPP15V, UTL_PHX_CHDESIG_P15, chnName, tMsk);
	PHXResourceHelper::growResourceGroup(slot, UTL_PHX_CHDESIG_P15, tMsk);
	PHXResourceHelper::growResourceGroup(RSC_GRP_SDUP15V, tMsk);
	gmsk += jdx + getBaseRsrc();
	tMsk = 0; tMsk += ++jdx + getBaseRsrc(); PHXResourceHelper::createNumberedResourceGroup(1, slot, MAX_CHANNELS_PER_BOARD_VTAPN15V, UTL_PHX_CHDESIG_N15, chnName, tMsk);
	PHXResourceHelper::growResourceGroup(slot, UTL_PHX_CHDESIG_N15, tMsk);
	PHXResourceHelper::growResourceGroup(RSC_GRP_SDUN15V, tMsk);
	gmsk += jdx + getBaseRsrc();
	PHXResourceHelper::growResourceGroup("LdBrdPower", gmsk);
	PHXResourceHelper::growResourceGroup(RSC_GRP_SDUPS, gmsk);

	// 1 Event Bus
	tMsk = 0; tMsk += ++jdx + getBaseRsrc(); PHXResourceHelper::createNumberedResourceGroup(1, slot, MAX_CHANNELS_PER_BOARD_VTAPSYNC, UTL_PHX_CHDESIG_SYNC, chnName, tMsk);
	PHXResourceHelper::growResourceGroup(slot, UTL_PHX_CHDESIG_SYNC, tMsk);
	PHXResourceHelper::growResourceGroup(RSC_GRP_SDUSYNC, tMsk);

	// 1 each for IDPROM I2C, User I2C, SPI, RegBus, DC Calibration Bus
	tMsk = 0; tMsk += ++jdx + getBaseRsrc(); PHXResourceHelper::createNumberedResourceGroup(1, slot, MAX_CHANNELS_PER_BOARD_VTAPI2CID, UTL_PHX_CHDESIG_I2CID, chnName, tMsk);
	PHXResourceHelper::growResourceGroup(RSC_GRP_SDUI2CID, tMsk);
	tMsk = 0; tMsk += ++jdx + getBaseRsrc(); PHXResourceHelper::createNumberedResourceGroup(1, slot, MAX_CHANNELS_PER_BOARD_VTAPI2C,   UTL_PHX_CHDESIG_I2C,   chnName, tMsk);
	PHXResourceHelper::createNumberedResourceGroup(1, slot, MAX_CHANNELS_PER_BOARD_VTAPI2C,    RSC_GRP_SDUI2C,  		 chnName, tMsk);
	PHXResourceHelper::growResourceGroup(RSC_GRP_SDUI2C, tMsk);
	PHXResourceHelper::growResourceGroup(slot, RSC_GRP_SDUI2C,  	 tMsk);
	tMsk = 0; tMsk += ++jdx + getBaseRsrc(); PHXResourceHelper::createNumberedResourceGroup(1, slot, MAX_CHANNELS_PER_BOARD_VTAPSPI,   UTL_PHX_CHDESIG_SPI,   chnName, tMsk);
	PHXResourceHelper::growResourceGroup(RSC_GRP_SDUSPI, tMsk);
	tMsk = 0; tMsk += ++jdx + getBaseRsrc(); PHXResourceHelper::createNumberedResourceGroup(1, slot, MAX_CHANNELS_PER_BOARD_VTAPCAL,   UTL_PHX_CHDESIG_CAL,   chnName, tMsk);
	PHXResourceHelper::growResourceGroup(RSC_GRP_SDUCAL, tMsk);

	_sduMod.setRsrcList(gmsk);

	if (_lbrdHandler)
	  _sduMod.getLbrdIf().regBus().assignRsrcId(_lbrdHandler->getRsrcId());
}

void SDU3Instrument::instantiateDependencies(Core::InstrumentConfig::ConfigMode mode, Core::InstrumentIDMap const &/*simInstrIDs*/)
{
    // Install our associate LoadBoardHandler in next available LoadBoard slot.
	Cosmos::BitMask lbrdSlots("240-255"); // LoadBoard Slot area.
	int base(lbrdSlots.first());
	lbrdSlots -= Core::TesterBus::InstrumentTable::getInstrumentTable().getAllSlots();
	if (!lbrdSlots.any())
		COSMOS_THROW(Cosmos::RuntimeError, "VTHCTLInstrument::instantiateDependencies ",
					 ("Cannot find a slot number for "+LoadBoardHandler::getDefaultId().getFullName()));

	// Create the loadboard handled and register to the the Instument table.
	_lbrdHandler = new LoadBoardHandler(_sduMod.getLbrdIf());

	std::ostringstream indexName;
	indexName << "LBRD_ITEM" << (lbrdSlots.first() - base);
	_lbrdHandler->registerIndexName(indexName.str());

	Core::TesterBus::InstrumentTable::getInstrumentTable().add(lbrdSlots.first(), _lbrdHandler);
	_sduMod.setLbrdHandler(*_lbrdHandler);
}

void SDU3Instrument::instantiateDrivers()
{
  //	_sduBus.instantiateDrivers(_instrInfo.accessTypeInfo());
	//	new SduPower(_instrInfo.accessTypeInfo());
	_lbrdHandler->instantiateDrivers();
}

void SDU3Instrument::initialize(Core::HWContext &hwc)
{
	Instrument::initSerial(hwc);
}

void SDU3Instrument::fullReset(Core::HWContext &hwc)
{
	Instrument::resetSerial(hwc);
}

//----------------------------------------------------------------------------------
//----------------------------------------------------------------------------------

SDU3Instrument::BusModule::BusModule(Core::InstrumentInfo &iInfo, Phoenix::CPInativeModule &parSm):
  InstrumentBusSM(iInfo, "SDU3Instrument"), _parSm(parSm), _myBus(parSm.getRegisterBus("Seg2")),
  _eventLink(iInfo, parSm.getPciFabric(), parSm.getRegisterBus("Seg0"), parSm.getRegisterBus("Seg2"), parSm.getRegisterBus("Seg2"))
{
  registerRegBus(parSm.getRegisterBus("Seg0"));
  //  registerRegBus(parSm.getRegisterBus("Seg1"));
  registerRegBus(_myBus);
  registerRegBus(_myBus);
}

SDU3Instrument::BusModule::~BusModule()
{
}

//----------------------------------------------------------------------------------
Core::RegisterBus &SDU3Instrument::BusModule::getAssignedRegBus(int)
{
	return _myBus;
}

//----------------------------------------------------------------------------------
//----------------------------------------------------------------------------------
