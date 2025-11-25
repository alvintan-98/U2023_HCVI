/*************************************************************************\
 * (c) Copyright 2019-2020, Cohu Inc.                                      *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
 *   by Cohu, you have no license to use or exploit this program, and all  *
 *   use, disclosure, and/or reproduction is prohibited unless authorized  *
 *   in writing by an officer of Cohu.                                     *
 *   All Rights Reserved.                                                  *
\*************************************************************************/
#include "RFDI_LoadBoardHandler.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/string_util/OStreamFlags.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "instrument_generic/i2c/I2cDeviceScanner.h"
#include "instrument_generic/i2c/I2cEepromAuto.h"
#include "testerbus/manager/InstrumentTable.h"
#include <iomanip> 

using namespace LTXC;

//------------------------------------------------------------------------------
namespace {
    int debug_enable(Cosmos::EnvAccess::getInt("LTXC_DEBUG_THORLOADBOARDHANDLER", 0));
    class NoopEeprom : public Core::Eeprom {
        const std::string _name; // Dummy eeprom to support NoopId for this handler.
    public:
        NoopEeprom(): Eeprom(256), _name("NoopId") {}
        ~NoopEeprom() {}
        int read(Core::HWContext&, int, unsigned char data[], int s) { return 0; }
        int write(Core::HWContext&, int, const unsigned char data[], int s, bool,bool) { return s; }
        const std::string &getName() const { return _name; }
        void print(std::ostream &str) const { str << getName(); }
        NoopEeprom(const NoopEeprom&)            = delete; // No copies
        NoopEeprom &operator=(const NoopEeprom&) = delete; // No assignment
    };
}

RFDirectDock::LoadBoardHandler::LoadBoardHandler(CommonSys::LoadBoard::HwInterface& ssbaHwItf):
    CommonSys::LoadBoardHandler(ssbaHwItf)
{
}

RFDirectDock::LoadBoardHandler::~LoadBoardHandler()
{
}

void RFDirectDock::LoadBoardHandler::finalizeConstruction(RFDirectDock::LoadBoard::HwInterface &hwIf)
{
    _myBus.finalizeConstruction(hwIf);
}

void RFDirectDock::LoadBoardHandler::print(std::ostream &str) const
{
    if (_userLbrd) str << *_userLbrd;
    else {
        if (Cosmos::OStreamFlags::isXml(str))
            str << "<InstrumentId><"<<getMarketingName()<<"/>"<< _lbrdId << "</InstrumentId>";
        else {
            str << getInstrInfo().getIndexName()
                << " Slot[" << getSlotId() << "]:"
                << getMarketingName() << ": " << _lbrdId.getFullName()
                << ", PN# " << _lbrdId.partNum()
                << ", SN# " << _lbrdId.serialNum()
                << ", VRev " << _lbrdId.getFullVRev();
        }
    }
}

void RFDirectDock::LoadBoardHandler::instantiateDependencies(ConfigMode, Core::InstrumentIDMap const &simInstrIDs)
{
    // If Sim and there is an id in slot+1, trigger it to be loaded as the loadboard on the system.
    const Core::InstrumentIDMap::const_iterator sItr(simInstrIDs.find(getLbrdSimSlotId()));
    if (Core::HWContext::isSimMode() && (sItr != simInstrIDs.end())) {
        if (_simLBInstrId) delete _simLBInstrId;
        _simLBInstrId = NULL;
        _simLBInstrId = new Core::InstrumentId(sItr->second); // Create id for initialization mechanism to pickup.
    }
}

void RFDirectDock::LoadBoardHandler::_setupLoadboard(Core::HWContext &hwc)
{
    if (debug_enable) std::cout
        << ".   Entering RFDirectDock::LoadBoardHandler::_setupLoadboard()"
        << "\n.    Old User ID: " << _lbrdId << std::endl;

    // If we are in context of bus lockout we need to skip the detection, otherwise it would delete the current loadboard object
    if (getConfigHelper().isDutBusLockedOut()) return;

    bool somethingPresent = false; // true unless the head is bare (no LB or Adapter)
    bool lbSignalShort(false);
    Cosmos::BitMask scanEepAddrs("0xa0, 0xa2..0xae");
    if (debug_enable) std::cout
        << ".    LoadBoardHandler scanning main and aux for module addresses: " << scanEepAddrs << std::endl;
    Core::I2C_Bus *lbrdI2C(&getHwInterface().idI2c());
    bool userI2c(false);
    Cosmos::BitMask availEepAddrs;
    if (!hwc.isSimMode()) {
        CommonSys::LoadBoard::HwInterface &hwIf(CommonSys::LoadBoardHandler::getHwInterface());
        hwIf.lbrdPowerEnable(hwc, hwIf.lbrdPowerAvailable()); // no-op if no change to power
        if (hwIf.isLbrdPowerOk(hwc)) {
            doLbrdPowerInit(hwc); // Trigger Lbrd interface to re-init after possible PowerCycle.
            {
                Cosmos::Mutex::Lock lock(lbrdI2C->getMutex());
                lbrdI2C->init(hwc, Core::I2C_Bus::S100k);
                std::string i2cWhyFailed;
                if (lbrdI2C->hasError(hwc, &i2cWhyFailed)) {
                    lbSignalShort = true; // I2C bus is shorted low, therefore a loadboard is installed
                    std::cout << "     LoadBoard warning - " << i2cWhyFailed << std::endl;
                }
                else
                    Core::I2C_DeviceScanner(*lbrdI2C).scan(hwc, scanEepAddrs, availEepAddrs);
            }
            if (availEepAddrs.empty()) {
                userI2c = true;
                lbrdI2C = &getHwInterface().i2cBus(); // Switch to userI2c
                Cosmos::Mutex::Lock lock(lbrdI2C->getMutex());
                lbrdI2C->init(hwc, Core::I2C_Bus::S100k);
                std::string i2cWhyFailed;
                if (lbrdI2C->hasError(hwc, &i2cWhyFailed)) {
                    lbSignalShort = true; // I2C bus is shorted low, therefore a loadboard is installed
                    std::cout << "     LoadBoard warning - " << i2cWhyFailed << std::endl;
                }
                else
                    Core::I2C_DeviceScanner(*lbrdI2C).scan(hwc, scanEepAddrs, availEepAddrs);
            }
            somethingPresent = availEepAddrs.any();
            if (debug_enable) {
                if (somethingPresent)
                    std::cout << ".    LoadBoardHandler found I2C devices on "<<(userI2c?"UserI2c":"IdI2c")<< std::endl
                              << ".      at I2C addresses: " << availEepAddrs << std::endl;
                else 
                    std::cout << ".    LoadBoardHandler: No i2c eeproms found" << std::endl;
            }
        }
    }

    // Save a copy of the old ID for comparison, before (re-)reading the ID
    const Core::InstrumentId oldId(_lbrdId);

    CommonSys::LoadBoardFactoryItf *factory(NULL);
    bool eepPresent(!hwc.isSimMode() && availEepAddrs[0xA0]);
    bool lbPresent(lbSignalShort || eepPresent);
    int eepSize(8192);
    somethingPresent |= lbPresent;

    bool hasId(true);
    bool eepromGood(false);
    std::string description("Loadboard");
    if (eepPresent) {
        { // Start new read sequence.
            Core::I2C_EepromAuto lbrdEep(_instrInfo, "LbrdId", *lbrdI2C, /*devId*/0);
            lbrdEep.detect(hwc);
            eepSize = lbrdEep.getSize();
            Core::IdEeprom  lbrdIdep(new CommonSys::LBEepIdSec(lbrdEep, 0));
            lbrdIdep.registerId(_lbrdId);
            eepromGood = lbrdIdep.updateInstrId(hwc);
        }
        //SPR190407 This part fixes the loadboard warning.
        //It has been fixed by the SPR 185825.
        //This change won't be delivered from U1909_RF to U1909 any time soon,
        //so this change will also be updated on the SPR branch.
        const Core::InstrumentId &parId(getHwInterface().getParent().getId());
        if ( !eepromGood) {
            std::cout << "     LoadBoard warning: Invalid Checksum on " << lbrdI2C->name() << " eeprom" << std::endl;
            description = "Invalid Checksum";
        }
        else if (_lbrdId.getFullName() == parId.getFullName()) {
            std::cout << "     LoadBoard warning: InvalidId matching parentHandler: " << parId.getFullName() << std::endl;
            _lbrdId = nonEepromLbrd(); // Stop recursion loadboard issue.
            hasId = false;
        } else {
            factory = findLoadBoardFactory(_lbrdId);
            if (factory) 
                description = "Loadboard Driver";
        }
    }

    if (eepromGood) {
        // 3. A good main eeprom with a generic LoadBoard driver
    }
    else if (eepPresent) {
        // A bad main eeprom with a generic LoadBoard driver
        // ID name already set to "InvalidOr_BlankEeprom"
        _lbrdId = nonEepromLbrd();
        hasId = false;
    }
    else if (lbSignalShort) {
        // Loadboard exists but does not have an eeprom
        description = "Loadboard has no Id Eeprom";
        _lbrdId = nonEepromLbrd();
        hasId = false;
    }
    else if(_simLBInstrId) {
        // A Simulated loadboard, start its driver (Custom or generic)
        _lbrdId = *_simLBInstrId;
        somethingPresent = true;
        description = "Simulating Loadboard";
    }
    else { // No eeproms therefore no loadboard
        _lbrdId = notPresentLbrd();
        hasId = false;
        description = "No Loadboard";
    }

    // This newId will become the new _userLbrd
    bool changed = false;
    changed = changed || (oldId.getFullVRev()         != _lbrdId.getFullVRev());
    changed = changed || (oldId.serialNum()           != _lbrdId.serialNum());
    changed = changed || (oldId.getFullName()         != _lbrdId.getFullName());
    changed = changed || (oldId.getSystemDriverName() != _lbrdId.getSystemDriverName());

    if (changed) {
        std::cout << "     Slot[" << getSlotId() << "]: RFDi-" << description << " : ";
        if (hasId) std::cout << _lbrdId << std::endl;
        else       std::cout << _lbrdId.getFullName() << std::endl;
    }

    if (debug_enable) {
        if (changed) std::cout << ".    Loadboard state has changed" << std::endl;
        else         std::cout << ".    Loadboard state has not changed" << std::endl;
    }

    if (_userLbrd) {
        if (!changed) {
            _userLbrd->hwProbe(hwc); // Reprobe the loadboard.
            if (debug_enable)
                std::cout << ".   End LoadBoardHandler::_setupLoadboard()" << std::endl;
            return;
        }
        delete _userLbrd;
        _userLbrd = 0;
    }

    // At this point, the loadboard or adapter has changed
    // and the old driver has been deleted.
    // (re)Instantiate a LoadBoard, unless the head is completely bare
    LoadBoard *newLbrd(0);
    if (!factory) 
        factory = findLoadBoardFactory(_lbrdId);
    if (factory) {
        newLbrd = factory->create(_lbrdId, getHwInterface());
        if (debug_enable && newLbrd) std::cout
            << ".    Started Loadboard driver   : " << _lbrdId << std::endl;
    }
    if (!newLbrd && somethingPresent) {
        if (debug_enable)
            std::cout << ".    Using GenericLB driver, eesize="<<eepSize<<" for : " << _lbrdId << std::endl;
        newLbrd = new RFDirectDock::LoadBoard(_lbrdId, getHwInterface(), (userI2c?-1:0), eepSize);
    }

    const std::string lbrdRsrcName("LoadBoard"); // Get existing loadboard rsrcMask.
    Core::Resource lbrdRsrc(lbrdRsrcName);
    Cosmos::BitMask lbrdMask(lbrdRsrc.constructMask());

    if (newLbrd) { // New loadboard driver, establish it as the userLoadboard.
        Core::TesterBus::InstrumentTable::getInstrumentTable().setShadowInstrInfo(_instrInfo, newLbrd);
        std::string idxName("RFDI-");
        idxName += newLbrd->getIndexName();
        newLbrd->registerIndexName(idxName);
        _userLbrd = newLbrd;
        _userLbrd->hwProbe(hwc);
        _userLbrd->hwConfig(hwc, Core::InstrumentConfig::Full);
        _userLbrd->instantiateDrivers();
    }

    if (somethingPresent)
        lbrdMask += getSlotId(); // Add our slotId (rsrc) to the loadboard RsrcMask.
    else lbrdMask -= getSlotId(); // Subtract our slotId (rsrc) from the loadboard RsrcMask.

    Core::ResourceManager::Reference().createResourceGroup(lbrdRsrcName, lbrdMask);
    if (debug_enable)
        std::cout << ".   End RFDirectDock::LoadBoardHandler::_setupLoadboard()" << std::endl;
}

// Need to stop possible stack dive if SlotBoard not in control OR DUT power is turned OFF.
void RFDirectDock::LoadBoardHandler::initialize(Core::HWContext &hwc)
{
    static Cosmos::Mutex _stackMu(false); // non-recursize mutex.
    Cosmos::Mutex::Lock lock(_stackMu, false);
    if (lock.tryLock()) // Stop recursive nested dive which can happen if SlotBoard/MotherBoard not functioning correctly.
        CommonSys::LoadBoardHandler::initialize(hwc);
}

//-----------------------------------------------------------------------------
