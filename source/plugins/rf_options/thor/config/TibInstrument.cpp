/*************************************************************************\
 * (c) Copyright 2019-2020, Cohu Inc.                                      *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
 *   by Cohu, you have no license to use or exploit this program, and all  *
 *   use, disclosure, and/or reproduction is prohibited unless authorized  *
 *   in writing by an officer of Cohu.                                     *
 *   All Rights Reserved.                                                  *
\*************************************************************************/
#include "TibInstrument.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/hwaccess/HWContext.h"
#include "support_lib/hprf/config/ThorCalData.h"

using namespace LTXC;
using TIB::TibBaseInstrument;
using TIB::Tib1Instrument;
using TIB::Tib2Instrument;
using CommonSys::LoadBoardFactory;

//-----------------------------------------------------------------------------
namespace {
    LoadBoardFactory<Tib1Instrument> Tib1InstrumentFac("LTXC_THOR_RF");
    LoadBoardFactory<Tib2Instrument> Tib2InstrumentFac("LTXC_THOR_RF_TIB2");
}

//-----------------------------------------------------------------------------
// All THOR designs have a 24LC16 (2048-byte) eeprom on the main idI2c
TibBaseInstrument::TibBaseInstrument(const Core::InstrumentId &instId, CommonSys::LoadBoard::HwInterface &hwIf, const TibBusSM::TibType tibType):
    CommonSys::LoadBoard(instId, hwIf),
    _myBusSM  (_instrInfo, hwIf, tibType)
{
    registerCore(_myBusSM, _myBusSM.idEeprom(), _myBusSM.instrHistory(), _myBusSM.calDataStore());

    int numRfEnces = (tibType == TibBusSM::TIB1) ? 4 : 8;
    for(int i(0); i<numRfEnces; ++i) {
        std::ostringstream rfEncName;
        rfEncName << "HPRFEnc" << (i+1);
        _tibRfEnces.push_back(new TibRfEnc(_instrInfo, rfEncName.str(), _myBusSM.getTibI2c(i+1), _myBusSM.getTibBus(i+1)));
        registerModule(*_tibRfEnces[i]);
    }
}

TibBaseInstrument::~TibBaseInstrument()
{
    for(auto tibRfEnc : _tibRfEnces) {
        delete tibRfEnc;
    }
    _tibRfEnces.clear();
}

void TibBaseInstrument::identifyUnisonIDrivers()
{
}

int TibBaseInstrument::getResourceSpaceSize() const
{
    return 1;
}

void TibBaseInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
    // Nothing is threadable on Thor TIB
}

bool TibBaseInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
    bool err(_myBusSM.checkAndClearStatus(estat));
    return err;
}

void TibBaseInstrument::initialize(Core::HWContext &hwc)
{
    if (!isConfigured()) return;
    Instrument::initSerial(hwc);
}

void TibBaseInstrument::fullReset(Core::HWContext &hwc)
{
    if (!isConfigured()) return;
    Instrument::resetSerial(hwc);
}

void TibBaseInstrument::fastReset(Core::HWContext &hwc)
{
    if (!isConfigured()) return;
    // With serial Initialization required, leave fast Reset to the registered drivers.
}

//-------------------------------------------------------------------
// Used when operating as a loadboard handler. FIXME needed?
void TibBaseInstrument::selfInit(Core::HWContext &hwc)
{
    if (!isConfigured())
        return;

    if (TibDutBus::isBusLockedOut()) return;

    if (_state >= Configured) {
        // Make sure the cal data object gets constructed before cal expire
        // checking occurs.
        for (unsigned int i = 0; i < getModules().size(); i++) {            
            try { // catch the exception in case of bad calData reference and output the error message
                if (getModules()[i]->isAlive(hwc)) {
                    std::string tibSerial(getInstrInfo().getId().serialNum());  // TIB serial num
                    std::string encSerial(getModules()[i]->findIdEeprom()->getId().serialNum());  // enc serial num
                    std::string encNum(std::to_string(i+1)); // enc num
                    std::string calFileName("ThorCalibration/" + tibSerial + "_" + encSerial + "_SITE_" + encNum);
                    ThorCalData &caldata(ThorCalData::reference(getInstrInfo(), tibSerial, encSerial, (i+1), Core::InstrCal::READONLY_CAL));
                    (void)caldata; // to avoid unused variable warning/error
                 }
            }
            catch (Cosmos::BaseException &exc) {
                std::cout<<std::endl
                    <<"**** Warning: Failed to reference calData."<<std::endl
                    <<" Instrument="<<getInstrInfo().getName()
                    <<" Slot="<<getInstrInfo().getSlotId()
                    <<", error:"<<exc.getErrorData().getDetail()
                    <<std::endl;
            }
            Cosmos::BaseException::clearException();
        }
    }

    return;
}

void TibBaseInstrument::instantiateDrivers()
{
    createSpecialGroups();
    // For now we do not have an IDriver.  We are handled by an Apps driver. FIXME is that true?
}

void TibBaseInstrument::hwProbe(Core::HWContext &hwc) 
{
    if (_state > Instanciated) return;
    if (TibDutBus::isBusLockedOut()) return;

    _myBusSM.busInit(); // Init SMBus incase it has not be done already.

    for(auto tibRfEnc : _tibRfEnces) {
        tibRfEnc->hwProbe(hwc);
    }
    Cosmos::BitMask xMsk;
    //for (int idx(MAX_RESOURCES_PER_BOARD_THORDOCK), jdx(getBaseRsrc()); --idx >= 0; ++jdx)
    //  xMsk += jdx;
    _myBusSM.initBus(xMsk);

    //registerRsrcList(xMsk);
    _state = Instanciated;
}

void TibBaseInstrument::createSpecialGroups()
{
    Cosmos::BitMask myMsk;
    myMsk += getSlotId();
    std::string slotName("Slot");
    slotName += std::to_string(getSlotId());
    Core::ResourceManager::Reference().createResourceGroup("THOR_RF", myMsk); // FIXME
    Core::ResourceManager::Reference().createResourceGroup(slotName+".THOR_RF_1", myMsk); // FIXME
    Core::ResourceManager::Reference().createResourceGroup("LOADBOARD_AS_INSTRUMENT", myMsk);
    Core::ResourceManager::Reference().createResourceGroup("UTL_CAL_EXPIRE_FORCE_CHECK", myMsk);
}

//------------------------------------------------------------------------------
Tib1Instrument::Tib1Instrument(const Core::InstrumentId &instId, CommonSys::LoadBoard::HwInterface &hwIf) :
    TibBaseInstrument(instId, hwIf, TibBusSM::TIB1) // 4 RfEncs
{
}

Tib1Instrument::~Tib1Instrument()
{
}

const std::string &Tib1Instrument::getInstallDir() const
{
    return Tib1InstrumentFac.findInstallDir();
}

const std::string &Tib1Instrument::getFactoryName() const
{
    return Tib1InstrumentFac.name();
}

//------------------------------------------------------------------------------
Tib2Instrument::Tib2Instrument(const Core::InstrumentId &instId, CommonSys::LoadBoard::HwInterface &hwIf) :
    TibBaseInstrument(instId, hwIf, TibBusSM::TIB2) // 8 RfEncs
{
}

Tib2Instrument::~Tib2Instrument()
{
}

const std::string &Tib2Instrument::getInstallDir() const
{
    return Tib2InstrumentFac.findInstallDir();
}

const std::string &Tib2Instrument::getFactoryName() const
{
    return Tib2InstrumentFac.name();
}

void Tib2Instrument::createSpecialGroups()
{
    // do the baseclass common implementation of createSpecialGroups
    TibBaseInstrument::createSpecialGroups();

    // add TIB2 specialization
    Cosmos::BitMask myMsk;
    myMsk += getSlotId();
    Core::ResourceManager::Reference().createResourceGroup("THOR_RF_TIB2", myMsk);
}

