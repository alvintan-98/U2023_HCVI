/*************************************************************************\
 * (c) Copyright 2019-2020, Cohu Inc.                                      *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
 *   by Cohu, you have no license to use or exploit this program, and all  *
 *   use, disclosure, and/or reproduction is prohibited unless authorized  *
 *   in writing by an officer of Cohu.                                     *
 *   All Rights Reserved.                                                  *
\*************************************************************************/
#include "HPRF_DI_Instrument.h"
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/XseriesInfrastruc/globals/XSeriesResourceHelper.h"
#include "testerbus/manager/InstrumentTable.h"
#include <iomanip> 

using namespace LTXC;
using HPRF_DI::HPRF_DI_Instrument;

//------------------------------------------------------------------------------
namespace {
    Xseries::InstrumentFactory<HPRF_DI_Instrument> xseriesSimFactory("LTXC_HPRF_DI");
    const int MAX_HPRF_DI_CBITS(128);
    char const *const UTL_DRIVER_NAME_RFDI_CBIT = "rfdi_cbit";
    char const *const UTL_HWTYPE_HPRF_DI_CBIT = "HPRFDICBIT";
};

//------------------------------------------------------------------------------
// Simulation startup from Xseries configurator as a standard slot instrument.
HPRF_DI_Instrument::HPRF_DI_Instrument(const Core::InstrumentId &instId, Core::RegisterBus&, Core::RegisterBus*):
    Core::Instrument(instId),
    _installDir(xseriesSimFactory.findInstallDir()),
    _facName(xseriesSimFactory.getName()),
    _myBusSM  (_instrInfo),
    _pogoBoard(_instrInfo, _myBusSM.getConfigHelper()),
    _enc1 (_instrInfo, "HPRFEnc1", _myBusSM.getHPRF_DI_I2c(HPRF_DI_BusSM::EncBus1), _myBusSM.getHPRF_DI_Bus(HPRF_DI_BusSM::EncBus1)),
    _enc2 (_instrInfo, "HPRFEnc2", _myBusSM.getHPRF_DI_I2c(HPRF_DI_BusSM::EncBus2), _myBusSM.getHPRF_DI_Bus(HPRF_DI_BusSM::EncBus2)),
    _enc3 (_instrInfo, "HPRFEnc3", _myBusSM.getHPRF_DI_I2c(HPRF_DI_BusSM::EncBus3), _myBusSM.getHPRF_DI_Bus(HPRF_DI_BusSM::EncBus3)),
    _enc4 (_instrInfo, "HPRFEnc4", _myBusSM.getHPRF_DI_I2c(HPRF_DI_BusSM::EncBus4), _myBusSM.getHPRF_DI_Bus(HPRF_DI_BusSM::EncBus4)),
    _enc5 (_instrInfo, "HPRFEnc5", _myBusSM.getHPRF_DI_I2c(HPRF_DI_BusSM::EncBus5), _myBusSM.getHPRF_DI_Bus(HPRF_DI_BusSM::EncBus5)),
    _enc6 (_instrInfo, "HPRFEnc6", _myBusSM.getHPRF_DI_I2c(HPRF_DI_BusSM::EncBus6), _myBusSM.getHPRF_DI_Bus(HPRF_DI_BusSM::EncBus6)),
    _enc7 (_instrInfo, "HPRFEnc7", _myBusSM.getHPRF_DI_I2c(HPRF_DI_BusSM::EncBus7), _myBusSM.getHPRF_DI_Bus(HPRF_DI_BusSM::EncBus7)),
    _enc8 (_instrInfo, "HPRFEnc8", _myBusSM.getHPRF_DI_I2c(HPRF_DI_BusSM::EncBus8), _myBusSM.getHPRF_DI_Bus(HPRF_DI_BusSM::EncBus8))
{
    registerCore(_myBusSM, _myBusSM.idEeprom(), _myBusSM.instrHistory(), _myBusSM.calDataStore());
    registerModule(_pogoBoard);
    registerModule(_enc1);
    registerModule(_enc2);
    registerModule(_enc3);
    registerModule(_enc4);
    registerModule(_enc5);
    registerModule(_enc6);
    registerModule(_enc7);
    registerModule(_enc8);
}

// Real HW startup from ThorLoadboard Handler.
HPRF_DI_Instrument::HPRF_DI_Instrument(const Core::InstrumentId &instId, CommonSys::LoadBoardFactoryItf &fac):
    Core::Instrument(instId),
    _installDir(fac.findInstallDir()),
    _facName(fac.getName()),
    _myBusSM  (_instrInfo),
    _pogoBoard(_instrInfo, _myBusSM.getConfigHelper()),
    _enc1 (_instrInfo, "HPRFEnc1", _myBusSM.getHPRF_DI_I2c(HPRF_DI_BusSM::EncBus1), _myBusSM.getHPRF_DI_Bus(HPRF_DI_BusSM::EncBus1)),
    _enc2 (_instrInfo, "HPRFEnc2", _myBusSM.getHPRF_DI_I2c(HPRF_DI_BusSM::EncBus2), _myBusSM.getHPRF_DI_Bus(HPRF_DI_BusSM::EncBus2)),
    _enc3 (_instrInfo, "HPRFEnc3", _myBusSM.getHPRF_DI_I2c(HPRF_DI_BusSM::EncBus3), _myBusSM.getHPRF_DI_Bus(HPRF_DI_BusSM::EncBus3)),
    _enc4 (_instrInfo, "HPRFEnc4", _myBusSM.getHPRF_DI_I2c(HPRF_DI_BusSM::EncBus4), _myBusSM.getHPRF_DI_Bus(HPRF_DI_BusSM::EncBus4)),
    _enc5 (_instrInfo, "HPRFEnc5", _myBusSM.getHPRF_DI_I2c(HPRF_DI_BusSM::EncBus5), _myBusSM.getHPRF_DI_Bus(HPRF_DI_BusSM::EncBus5)),
    _enc6 (_instrInfo, "HPRFEnc6", _myBusSM.getHPRF_DI_I2c(HPRF_DI_BusSM::EncBus6), _myBusSM.getHPRF_DI_Bus(HPRF_DI_BusSM::EncBus6)),
    _enc7 (_instrInfo, "HPRFEnc7", _myBusSM.getHPRF_DI_I2c(HPRF_DI_BusSM::EncBus7), _myBusSM.getHPRF_DI_Bus(HPRF_DI_BusSM::EncBus7)),
    _enc8 (_instrInfo, "HPRFEnc8", _myBusSM.getHPRF_DI_I2c(HPRF_DI_BusSM::EncBus8), _myBusSM.getHPRF_DI_Bus(HPRF_DI_BusSM::EncBus8))
{
    registerCore(_myBusSM, _myBusSM.idEeprom(), _myBusSM.instrHistory(), _myBusSM.calDataStore());
    registerModule(_pogoBoard);
    registerModule(_enc1);
    registerModule(_enc2);
    registerModule(_enc3);
    registerModule(_enc4);
    registerModule(_enc5);
    registerModule(_enc6);
    registerModule(_enc7);
    registerModule(_enc8);
}

HPRF_DI_Instrument::~HPRF_DI_Instrument()
{
}

void HPRF_DI_Instrument::identifyUnisonIDrivers()
{
}

const std::string &HPRF_DI_Instrument::getInstallDir() const
{
    return _installDir;
}

const std::string &HPRF_DI_Instrument::getFactoryName() const
{
    return _facName;
}

int HPRF_DI_Instrument::getResourceSpaceSize() const
{
    return 8*24; // FIXME use symbolic constants
}

void HPRF_DI_Instrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
    // Nothing is threadable on ThorDock.
}

bool HPRF_DI_Instrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
    bool err(_myBusSM.checkAndClearStatus(estat));
    err |= _pogoBoard.checkAndClearStatus(estat);
    return err;
}

void HPRF_DI_Instrument::initialize(Core::HWContext &hwc)
{
    if (!isConfigured()) return;
    Instrument::initSerial(hwc);
}

void HPRF_DI_Instrument::fullReset(Core::HWContext &hwc)
{
    if (!isConfigured()) return;
    Instrument::resetSerial(hwc);
}

void HPRF_DI_Instrument::fastReset(Core::HWContext &hwc)
{
    if (!isConfigured()) return;
    // With serial Initialization required, leave fast Reset to the registered drivers.
}

RFDirectDock::LoadBoard::HwInterface &HPRF_DI_Instrument::getHwInterface()
{ 
    return _pogoBoard.getHwInterface(); 
}

RFDirectDock::PogoBoard::ConfigHelper &HPRF_DI_Instrument::getConfigHelper()
{
    return _myBusSM.getConfigHelper();
}

void HPRF_DI_Instrument::setHandler(RFDirectDock::LoadBoardHandler &h)
{  // Our handler can change if DutPower is switch on/off and the Loadboard is redetected in the process.
    return _pogoBoard.setHandler(h);
}

void HPRF_DI_Instrument::instantiateDrivers()
{
//     _pogoBoard.instantiateDrivers(_instrInfo.accessTypeInfo()); // FIXME
//     getPowerIta(_instrInfo.accessTypeInfo()); // FIXME: Register ITA power driver.

    // directly load associated physical drivers.
    std::string const testerType("XSeries");
    std::string const &installDir(getInstallDir());
    CommonSys::PluginFinder::loadIDriver(testerType, UTL_DRIVER_NAME_RFDI_CBIT, installDir);
}

void HPRF_DI_Instrument::instantiateDependencies(Core::InstrumentConfig::ConfigMode cmode, Core::InstrumentIDMap const &simIDs)
{
    if (!_myBusSM.needsTestheadIf()) return; // Must have started via normal Loadboard detection manner.

    // This is counting on the order of instantiateDependencies at the system level.  
    //  This always BY DEFINITION runs from slot0 to last slot detected.
    //  For Xseries.
    //1. Slot0  -TestHeadInstrument::instantiatedDependencies -> creates the Xseries::Loadboard handler in Slot240.
    //2. Slot232-HPRF_DI_Instrument:: this method -> calls the LoadboardHandler in slot in Slot240 with new LbrdId
    //3. system will then call Slot240->instantiateDependencies. But since we already called it, it will not do anything.
    int lbrdSlot(240);
    // Must have started from sim mode as a Xseries::Instrument.  Need to tell Xseries::LoadboardHandler to startup us.
    Core::Instrument *lbhdl = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(lbrdSlot);
    if (lbhdl) {
        Core::InstrumentIDMap newSimIds;
        newSimIds[lbrdSlot] = getId(); // Put our Id in so ThorLoadboardHandler is instantiated as the Xseries::Loadboard.
        Core::InstrumentIDMap::const_iterator sItr(simIDs.find(lbrdSlot));
        if ((sItr != simIDs.end()) && (sItr->second.partName() == getId().partName())) // If 240 is us, we already handled this.
            sItr = simIDs.find(lbrdSlot+1); // Check 241 also.
        if (sItr != simIDs.end())
            newSimIds[lbrdSlot+1] = sItr->second; // Add in Lbrd to have ThorLoadboard handler simulate it as the RFDI-Loadboard.

        lbhdl->instantiateDependencies(cmode, newSimIds); // This will startup the ThorLoadboardHandler and initialize the TestheadIf.
    }
}

//---------------------------------------------------------------------------
void HPRF_DI_Instrument::hwProbe(Core::HWContext &hwc)
{
    _myBusSM.busInit(); // Init SMBus incase it has not be done already.
    _pogoBoard.hwProbe(hwc);
    _enc1.hwProbe(hwc);
    _enc2.hwProbe(hwc);
    _enc3.hwProbe(hwc);
    _enc4.hwProbe(hwc);
    _enc5.hwProbe(hwc);
    _enc6.hwProbe(hwc);
    _enc7.hwProbe(hwc);
    _enc8.hwProbe(hwc);
    
    // FIXME setup up resources.  Needed for Phase 2.  Ok with only Slot# for Phase1
    Cosmos::BitMask xMsk;
    for (int idx(MAX_HPRF_DI_CBITS), jdx(getBaseRsrc()); --idx >= 0; ++jdx)
        xMsk += jdx;
    _myBusSM.initBus(xMsk);
    registerRsrcList(xMsk);

    _state = Instanciated;
}

void HPRF_DI_Instrument::createSpecialGroups()
{
    Core::ResourceManager &coreResMgr(Core::ResourceManager::Reference());

    // Create Unison resource names which match the AdapterBoard naming convention.
    //  ** Do the individual Names first so the Resources pick up these names.
    //     Then do the groups.
    // FIXME setup up named resources.  Needed for Phase 2.  Ok with only Slot# for Phase1
    Cosmos::BitMask myMsk;
    int slot = getSlotId();
    myMsk += slot;
    std::string slotName("Slot");
    slotName += std::to_string(slot);
    coreResMgr.createResourceGroup("UTL_CAL_EXPIRE_FORCE_CHECK", myMsk);

    // cbits
    std::string cbitBase = slotName + ".CBIT_";
    Cosmos::BitMask tMskCbit, bMskCbit;
    for (int idx(0); idx < MAX_HPRF_DI_CBITS; ++idx) {
        tMskCbit = 0; tMskCbit += idx + getBaseRsrc(); bMskCbit += tMskCbit;
        coreResMgr.createResourceGroup(cbitBase+std::to_string(idx+1), tMskCbit);
    }
    // Add the CBIT HwType resource for DCV to use
    coreResMgr.growResourceGroup(UTL_HWTYPE_HPRF_DI_CBIT, bMskCbit);
    myMsk += bMskCbit;

    // THOR_RF hardware type update
    coreResMgr.growResourceGroup("THOR_RF", myMsk);
}

//-------------------------------------------------------------------
