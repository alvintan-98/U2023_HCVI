/*************************************************************************\
 * (c) Copyright 2019-2020, Cohu Inc.                                      *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
 *   by Cohu, you have no license to use or exploit this program, and all  *
 *   use, disclosure, and/or reproduction is prohibited unless authorized  *
 *   in writing by an officer of Cohu.                                     *
 *   All Rights Reserved.                                                  *
\*************************************************************************/
#include "HPRF_DI_LoadBoardHandler.h"
#include "testerbus/manager/InstrumentTable.h"
#include "instrument_generic/generic/InstrumentHistory.h"

using namespace LTXC;
using HPRF_DI::HPRF_DI_LoadBoardHandler;

//------------------------------------------------------------------------------
namespace {
    CommonSys::LoadBoardFactory<HPRF_DI_LoadBoardHandler> _thorFactory("LTXC_HPRF_DI");
    const Core::InstrumentId _thorHandlerId("LTXC","HPRF_DI_LoadBoardHandler","01.AA");

    class DoThorDockStartup {
        HPRF_DI::HPRF_DI_Instrument *_thorInst;
    public:
        DoThorDockStartup(const Core::InstrumentId &instId, CommonSys::LoadBoard::HwInterface& ssbaHwItf):
            _thorInst(0)
        {
            int tInstSlot(232); // See if running Sim with HPRF_DI in slot232 (utlrt).
            Core::Instrument *s232Inst = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(tInstSlot);
            if (s232Inst)
                _thorInst = dynamic_cast<HPRF_DI::HPRF_DI_Instrument*>(s232Inst);

            if (!_thorInst) { // Must be on real HW / Sim using HPRF_DI by loadboard detection.
                _thorInst = new HPRF_DI::HPRF_DI_Instrument(instId, _thorFactory);

                Cosmos::BitMask rfSlots("232-235"); // RFBrick expansion area.
                rfSlots -= Core::TesterBus::InstrumentTable::getInstrumentTable().getAllSlots();
                if (!rfSlots.any())
                    std::cout<<"HPRF Installation error, No RF expansion slots available."<<std::endl;
                else { // Create the loadboard handle and register to the the Instument table.
                    _thorInst->registerIndexName("THOR_DI"); // register the HPRF_DI_Instrument to the the Instrument table.
                    Core::TesterBus::InstrumentTable::getInstrumentTable().add(rfSlots.first(), _thorInst);
                    std::cout << "  Created Instrument: "<< *_thorInst << std::endl;
                }
            }

            _thorInst->getBus().setTestheadIf(ssbaHwItf);

        }
        ~DoThorDockStartup() {}

        HPRF_DI::HPRF_DI_Instrument *getThorInst() { return _thorInst; }

        DoThorDockStartup(const DoThorDockStartup&) = delete; // No copies.
        DoThorDockStartup &operator=(const DoThorDockStartup&) = delete; // No copies.
    };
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

HPRF_DI_LoadBoardHandler::HPRF_DI_LoadBoardHandler(const Core::InstrumentId &instId, CommonSys::LoadBoard::HwInterface& ssbaHwItf):
    RFDirectDock::LoadBoardHandler(ssbaHwItf), _hprf_di(0)
{
    // The Thor instrument must be created static.  
    // The HPRF_DI_LoadBoardHandler will be deleted if the user turns off DutPower and triggers loadboard detection.
    // The handler will be recreated when DutPower is back on and the loadboard is re-detected.  
    // This can all happen with Unison loaded.
    // Due to this, the HPRF instrument is only created on the first instance and re-linked to the current handler.
    static DoThorDockStartup *doer(new DoThorDockStartup(instId, ssbaHwItf));
    _hprf_di = doer->getThorInst();
    _hprf_di->setHandler(*this);

    static Core::IdEeprom *noopId(new Core::IdEeprom(new NoopEeprom));
    registerCore(_myBus, *noopId, Core::InstrumentHistory::getNullHistory(), Core::Eeprom::getNullEeprom());
    finalizeConstruction(_hprf_di->getHwInterface());

    // Update the handler Id to take on ThorLoadboardHandler as its name.
    noopId->updateEepromInfo(Core::HWContext::getCurrentThreadHWContext(), _thorHandlerId);
}

HPRF_DI_LoadBoardHandler::~HPRF_DI_LoadBoardHandler()
{
}

const std::string &HPRF_DI_LoadBoardHandler::getMarketingName() const
{
    return _thorHandlerId.getName();
}

RFDirectDock::LoadBoard::HwInterface &HPRF_DI_LoadBoardHandler::getHwInterface()
{
    return _hprf_di->getHwInterface();
}

RFDirectDock::PogoBoard::ConfigHelper &HPRF_DI_LoadBoardHandler::getConfigHelper()
{
    return _hprf_di->getConfigHelper();
}

int HPRF_DI_LoadBoardHandler::getLbrdSimSlotId() const
{
    return getSlotId()+1;
}

void HPRF_DI_LoadBoardHandler::doLbrdPowerInit(Core::HWContext &hwc)
{
    doSelfInit(_hprf_di->getModule("PogoBoard"), hwc); // Trigger ECBit module to re-init after possible PowerCycle.
}

const std::string &HPRF_DI_LoadBoardHandler::getFactoryName() const
{
    if (_userLbrd) return _userLbrd->getFactoryName();
    return _thorHandlerId.getName();
}

const std::string &HPRF_DI_LoadBoardHandler::getInstallDir() const
{
    if (_userLbrd) return _userLbrd->getInstallDir();
    return _thorFactory.findInstallDir();
}

//-----------------------------------------------------------------------------
