/*************************************************************************\
 * (c) Copyright 2019-2020, Cohu Inc.                                      *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
 *   by Cohu, you have no license to use or exploit this program, and all  *
 *   use, disclosure, and/or reproduction is prohibited unless authorized  *
 *   in writing by an officer of Cohu.                                     *
 *   All Rights Reserved.                                                  *
\*************************************************************************/
#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>

#include "../unitTestDebug.h" // unit test helper

#include "cosmlib/unit_test/UnitTest.h"
#include "cosmlib/exception/Exceptions.h"
#include "cosmlib/file/FileUtil.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/time/CpuTickTime.h"

#include "cap/area/CapArea.h"

#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoardHandler.h"
#include "config/infrastructures/XseriesInfrastruc/pamola_dock/RFDI_PogoBoard.h"

#include "instrument_generic/eeprom/Eeprom.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/i2c/I2cBus.h"
#include "instrument_generic/generic/IdEeprom.h"
#include "instrument_generic/generic/InstrumentBusSM.h"

#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/hwaccess/RegisterBus.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/instrument/InstrumentId.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"

using namespace LTXC;

namespace {

};

// ---------------------------------------------------------------------------
// This should be the 1st TEST to ensure that the correct loadboard is installed
TEST (LoadBoardCheck)
{
    PrintTestName();
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(974, 1822, 0, 100))); // UILB_DI
}

//------------------------------------------------------------------------------
TEST(DisplayConfig)
{
    PrintTestName();

    {
        //----------------------------------------------------------------------
        subTestHeader("Instrument::displayConfig SLOT 232");
        Core::ConfigDisplay::Flags dispFlags = Core::ConfigDisplay::AllInfo;
        Core::Resource rsrcs("Slot232");
        Core::HWContext hwc;
        Core::SlotRsrcIter rItr(rsrcs);
        Core::HWContext::ResourcePusher push(hwc, *rItr);
        const Core::Instrument &inst(rItr.getInstrument());
        inst.displayConfig(hwc, std::cout, dispFlags, "  ");
        std::cout << std::endl;

        //----------------------------------------------------------------------
        subTestHeader("InstrumentBusSM::displayConfig SLOT 232");
        const Core::InstrumentBusSM &instBusSM = inst.getBus();
        instBusSM.displayConfig(hwc, std::cout, dispFlags, "  ");
        std::cout << std::endl;

        //----------------------------------------------------------------------
        subTestHeader("InstrumentModule::displayConfig SLOT 232");
        const Core::Instrument::InstrModList &instrMods = inst.getModules();
        for(auto instrMod : instrMods) {
            instrMod->displayConfig(hwc, std::cout, dispFlags, "  ");
            std::cout << std::endl;
        }
    }

    {
        //----------------------------------------------------------------------
        subTestHeader("Instrument::displayConfig SLOT 240");
        Core::ConfigDisplay::Flags dispFlags = Core::ConfigDisplay::AllInfo;
        Core::Resource rsrcs("Slot240");
        Core::HWContext hwc;
        Core::SlotRsrcIter rItr(rsrcs);
        Core::HWContext::ResourcePusher push(hwc, *rItr);
        const Core::Instrument &inst(rItr.getInstrument());
        inst.displayConfig(hwc, std::cout, dispFlags, "  ");
        std::cout << std::endl;

        //----------------------------------------------------------------------
        subTestHeader("InstrumentBusSM::displayConfig SLOT 240");
        const Core::InstrumentBusSM &instBusSM = inst.getBus();
        instBusSM.displayConfig(hwc, std::cout, dispFlags, "  ");
        std::cout << std::endl;

        //----------------------------------------------------------------------
        subTestHeader("InstrumentModule::displayConfig SLOT 240");
        const Core::Instrument::InstrModList &instrMods = inst.getModules();
        for(auto instrMod : instrMods) {
            instrMod->displayConfig(hwc, std::cout, dispFlags, "  ");
            std::cout << std::endl;
        }
    }
}

//------------------------------------------------------------------------------
TEST(Config_SLOT_232_THOR_RF_DI)
{
    PrintTestName();

    Core::HWContext hwc;
    bool rsrcValid;
    Core::Resource rsrcs("Slot232", &rsrcValid);
    std::cout << "rsrcs     " << rsrcs << std::endl;
    std::cout << "rsrcValid " << rsrcValid << std::endl;
    CHECK_EQUAL(true, rsrcValid);
    Core::SlotRsrcIter rItr(rsrcs);
    Core::HWContext::ResourcePusher push(hwc, *rItr);

    //----------------------------------
    // Acquire the objects for testing
    //----------------------------------
    Core::Instrument                           &inst         = rItr.getInstrument();
    const Core::InstrumentInfo                 &instInfo     = inst.getInstrInfo();
    const Core::InstrumentBusSM                &instBusSM    = inst.getBus();
    const Core::IdEeprom                       &instIdEep    = inst.getIdEeprom();
    const Core::Eeprom                         &instCalStore = inst.getCalStorage();
    const Core::ResourceItemList               &instRItems   = inst.getResourceItemList();
    const Core::Instrument::EepromList         &eepromList   = inst.getEeproms();
    const Core::Instrument::InstrModList       &instrMods    = inst.getModules();
    const Core::InstrumentTypeInfo             &typeInfo     = instInfo.getTypeInfo();
    const Core::ResourceId                     &rsrcIdInfo   = instInfo.getRsrcId();
    const Core::InstrumentBusSM::I2cBusTable   &i2cBusTable  = instBusSM.getI2cBuses();
    const Core::InstrumentBusSM::RegBusTable   &regBusTable  = instBusSM.getRegBuses();
    const Core::InstrumentId                   &instIdIdEep  = instIdEep.getId();
    const Core::InstrumentList                 &instList     = typeInfo.getInstrumentList();

    //----------------------------------
    // Test the acquired objects
    //----------------------------------

    //----------------------------------
    // Instrument
    std::cout << std::endl;
    std::cout << "inst.getMarketingName() " << inst.getMarketingName() << std::endl;
    CHECK_EQUAL("LTXC_HPRF_DI", inst.getMarketingName());
    CHECK_EQUAL(true,              inst.isConfigured());

    //----------------------------------
    // InstrumentInfo
    std::cout << std::endl;
    std::cout << "instInfo.getName()        " << instInfo.getName() << std::endl;
    std::cout << "instInfo.getInstrTypeId() " << instInfo.getInstrTypeId() << std::endl;
    std::cout << "instInfo.getBaseRsrc()    0x" << std::hex << instInfo.getBaseRsrc() << std::dec << std::endl;
    CHECK_EQUAL("LTXC_HPRF_DI", instInfo.getName());
                
    //----------------------------------
    // InstrumentBusSM
    std::cout << std::endl;
    std::cout << "instBusSM.getName()           " << instBusSM.getName() << std::endl;
    std::cout << "instBusSM.getBaseRsrc()       " << instBusSM.getBaseRsrc() << std::endl;
    std::cout << "instBusSM.hasTemp()           " << instBusSM.hasTemp() << std::endl;
    std::cout << "instBusSM.isConfigured()      " << instBusSM.isConfigured() << std::endl;
    std::cout << "instBusSM.isAlive(hwc)        " << instBusSM.isAlive(hwc) << std::endl;
    std::cout << "instBusSM.isPowerOn(hwc)      " << instBusSM.isPowerOn(hwc) << std::endl;
    std::cout << "instBusSM.getPowerStatus(hwc) " << instBusSM.getPowerStatus(hwc) << std::endl;
    CHECK_EQUAL("HPRF_DI_BusSM", instBusSM.getName());
    CHECK_EQUAL(true,            instBusSM.isConfigured());
    CHECK_EQUAL(true,            instBusSM.isAlive(hwc));

    //----------------------------------
    // Eeprom instCalStore
    std::cout << std::endl;
    std::cout << "instCalStore.getName() " << instCalStore.getName() << std::endl;
    std::cout << "instCalStore.getSize() 0x" << std::hex << instCalStore.getSize() << std::dec << std::endl;

    //--------------------------------------------------------------------------
    // Instrument ResourceItem
    std::cout << std::endl;
    std::cout << "instRItems .size() " << instRItems .size() << std::endl;

    for(auto rItem : instRItems) {
        std::cout << std::endl;
        std::cout << "*rItem " << *rItem <<std::endl;
    }

    //--------------------------------------------------------------------------
    // Instrument Eeproms
    std::cout << std::endl;
    std::cout << "eepromList.size() " << eepromList.size() << std::endl;
    CHECK_EQUAL(0, eepromList.size());

    for(auto eep : eepromList) {
        CHECK(eep != NULL);
        if(eep) {
            std::cout << "eep->getName() " << eep->getName() << std::endl;
            std::cout << "eep->getSize() 0x" << std::hex << eep->getSize() << std::dec << std::endl;
        }
    }

    //----------------------------------
    // InstrumentTypeInfo typeInfo
    std::cout << std::endl;
    std::cout << "typeInfo.getTypeName()              " << typeInfo.getTypeName() << std::endl;
    std::cout << "typeInfo.getTypeId()                " << typeInfo.getTypeId() << std::endl;
    std::cout << "typeInfo.getClassName()             " << typeInfo.getClassName() << std::endl;
    std::cout << "typeInfo.getFactoryName()           " << typeInfo.getFactoryName() << std::endl;
    std::cout << "typeInfo.getInstallDir()            " << typeInfo.getInstallDir() << std::endl;
    std::cout << "typeInfo.getSlotList()              " << typeInfo.getSlotList() << std::endl;
    std::cout << "typeInfo.getInstrRsrcId()           " << typeInfo.getInstrRsrcId() << std::endl;
    std::cout << "typeInfo.getInstrumentList().size() " << typeInfo.getInstrumentList().size() << std::endl;
    CHECK_EQUAL(1,            typeInfo.getInstrumentList().size());

    for(auto typeInst : instList) {
        std::cout << std::endl;
        std::cout << "typeInst->getName() " << typeInst->getName() << std::endl;
    }

    //----------------------------------
    // ResourceId
    std::cout << std::endl;
    std::cout << "rsrcIdInfo.getName() " << rsrcIdInfo.getName() << std::endl;
    std::cout << "rsrcIdInfo.getMask() " << rsrcIdInfo.getMask() << std::endl;

    //----------------------------------
    // InstrumentId instIdIdEep
    std::cout << std::endl;
    std::cout << "instIdIdEep.getName()             " << instIdIdEep.getName() << std::endl;
    std::cout << "instIdIdEep.getFullName()         " << instIdIdEep.getFullName() << std::endl;
    std::cout << "instIdIdEep.getFullVRev()         " << instIdIdEep.getFullVRev() << std::endl;
    std::cout << "instIdIdEep.getSystemDriverName() " << instIdIdEep.getSystemDriverName() << std::endl;
    std::cout << "instIdIdEep.parentName()          " << instIdIdEep.parentName() << std::endl;
    std::cout << "instIdIdEep.partName()            " << instIdIdEep.partName() << std::endl;
    std::cout << "instIdIdEep.variationId()         " << instIdIdEep.variationId() << std::endl;
    std::cout << "instIdIdEep.revisionId()          " << instIdIdEep.revisionId() << std::endl;
    std::cout << "instIdIdEep.partNum()             " << instIdIdEep.partNum() << std::endl;
    std::cout << "instIdIdEep.serialNum()           " << instIdIdEep.serialNum() << std::endl;
    std::cout << "instIdIdEep.comment()             " << instIdIdEep.comment() << std::endl;
    std::cout << "instIdIdEep.swDriver()            " << instIdIdEep.swDriver() << std::endl;
    CHECK_EQUAL("HPRF_DI",      instIdIdEep.getName());
    CHECK_EQUAL("LTXC_HPRF_DI", instIdIdEep.getFullName());
    CHECK(("974-1819" == instIdIdEep.partNum()) || ("979-1819" == instIdIdEep.partNum())); // TODO, Remove 974 once all ThorRF DI are updated with 979 number

    //----------------------------------
    // InstrumentModules
    std::cout << std::endl;
    std::cout << "instrMods.size() " << instrMods.size() << std::endl;

    //----------------------------------
    // Decoder for ThorEnc modules in simulation
    // instIdIdEep.variationId() is 0-based bit field for the 1-based modules
    // e.g. var = 89 = 0x59 = 0b 01011001 bits 0,3,4,6 are set so 1-based modules 1,4,5,7 are registered
    //----------------------------------
    
    unsigned var(std::atoi(instIdIdEep.variationId().c_str()));
    for(auto instrMod : instrMods) {

        //----------------------------------
        // Some ThorEnc modules might not be registered
        bool doesExist(true), isConfigured(true), isAlive(true);
        if(isSim()) {
            isAlive = true; // always alive in sim
            std::string modName = instrMod->getName();
            std::size_t thorEncPos = modName.find("HPRF_DI_Enc");
            if (thorEncPos != std::string::npos) {
                std::string numStr = modName.substr(modName.length()-1, modName.length());
                unsigned encNum = std::atoi(numStr.c_str()); // 1-based 1..8
                encNum -= 1; // convert to 0-based // 0..7
                doesExist = isConfigured = (1 << encNum) & var;
            }
        }
        else {
            doesExist = isConfigured = isAlive = instrMod->doesExist();
        }

        //----------------------------------
        // InstrumentModule
        std::cout << std::endl;
        std::cout << "instrMod->getName()      " << instrMod->getName() << std::endl;
        std::cout << "instrMod->doesExist()    " << instrMod->doesExist() << std::endl;
        std::cout << "instrMod->isConfigured() " << instrMod->isConfigured() << std::endl;
        std::cout << "instrMod->isAlive(hwc)   " << instrMod->isAlive(hwc) << std::endl;
        std::cout << "instrMod->getBaseRsrc()  0x" << std::hex << instrMod->getBaseRsrc() << std::dec << std::endl;
        CHECK_EQUAL(doesExist,    instrMod->doesExist());
        CHECK_EQUAL(isConfigured, instrMod->isConfigured());
        CHECK_EQUAL(isAlive,      instrMod->isAlive(hwc));

        //----------------------------------
        // Acquire the objects for testing
        //----------------------------------

        const Core::ResourceId    &instrModRsrcId   = instrMod->getRsrcId();
        const Cosmos::BitMask     &instrModRsrcList = instrMod->getRsrcList();
        const Core::InstrumentId  &instrModInstId   = instrMod->getId();
        Core::IdEeprom            *modIdEep         = instrMod->findIdEeprom();
        Core::Eeprom              *modEep           = instrMod->findEeprom("Id");
        const FpgaList            &fpgaList         = instrMod->getFpgaList();

        //----------------------------------
        // Test the acquired objects
        //----------------------------------

        //----------------------------------
        // InstrumentModule ResourceId 
        std::cout << std::endl;
        std::cout << "instrModRsrcId.getName() " << instrModRsrcId.getName() << std::endl;
        std::cout << "instrModRsrcId.getMask() " << instrModRsrcId.getMask() << std::endl;

        //----------------------------------
        // InstrumentModule Cosmos::BitMask RsrcList
        std::cout << std::endl;
        std::cout << "instrModRsrcList " << instrModRsrcList << std::endl;

        //----------------------------------
        // InstrumentModule InstrumentId
        std::cout << std::endl;
        std::cout << "instrModInstId.getName()             \"" << instrModInstId.getName() << "\"" << std::endl;
        std::cout << "instrModInstId.getFullName()         \"" << instrModInstId.getFullName() << "\"" << std::endl;
        std::cout << "instrModInstId.getFullVRev()         \"" << instrModInstId.getFullVRev() << "\"" << std::endl;
        std::cout << "instrModInstId.getSystemDriverName() \"" << instrModInstId.getSystemDriverName() << "\"" << std::endl;
        std::cout << "instrModInstId.parentName()          \"" << instrModInstId.parentName() << "\"" << std::endl;
        std::cout << "instrModInstId.partName()            \"" << instrModInstId.partName() << "\"" << std::endl;
        std::cout << "instrModInstId.variationId()         \"" << instrModInstId.variationId() << "\"" << std::endl;
        std::cout << "instrModInstId.revisionId()          \"" << instrModInstId.revisionId() << "\"" << std::endl;
        std::cout << "instrModInstId.partNum()             \"" << instrModInstId.partNum() << "\"" << std::endl;
        std::cout << "instrModInstId.serialNum()           \"" << instrModInstId.serialNum() << "\"" << std::endl;
        std::cout << "instrModInstId.comment()             \"" << instrModInstId.comment() << "\"" << std::endl;
        std::cout << "instrModInstId.swDriver()            \"" << instrModInstId.swDriver() << "\"" << std::endl;

        //----------------------------------
        // InstrumentModule IdEeprom
        CHECK(modIdEep != NULL);
        if(modIdEep) {
            std::cout << std::endl;
            std::cout << "modIdEep->getId() \"" << modIdEep->getId() << "\"" << std::endl;
        }

        //----------------------------------
        // InstrumentModule Eeprom
        CHECK(modEep != NULL);
        if(modEep) {
            std::cout << std::endl;
            std::cout << "modEep->getName() " << modEep->getName() << std::endl;
            std::cout << "modEep->getSize() " << modEep->getSize() << std::endl;
        }

        //----------------------------------
        // InstrumentModule FPGA
        CHECK_EQUAL(1, fpgaList.size());
        const Core::Fpga *fpga(*fpgaList.begin());
        CHECK(fpga != NULL);
        if(fpga) {
            std::cout << std::endl;
            std::cout << "fpga->getName()         " << fpga->getName() << std::endl;
            std::cout << "fpga->isProgrammed(hwc) " << fpga->isProgrammed(hwc) << std::endl;
            std::cout << "fpga->expectDesignRev() 0x" << std::hex << fpga->expectDesignRev() << std::dec << std::endl;
            std::cout << "fpga->getDesignRev()    0x" << std::hex << fpga->getDesignRev() << std::dec << std::endl;
        }

        //----------------------------------
        // LoadBoard::HwInterface
        if(instrMod->getName() == "PogoBoard") {
            RFDirectDock::PogoBoard *pogoBoard = dynamic_cast<RFDirectDock::PogoBoard *>(instrMod);
            if(pogoBoard) {
                RFDirectDock::LoadBoard::HwInterface &hwItf(pogoBoard->getHwInterface());
                std::cout << std::endl;
                std::cout << "hwItf.isLbrdPresent(hwc)     " << hwItf.isLbrdPresent(hwc) << std::endl;
                std::cout << "hwItf.isHvAuthorized(hwc)    " << hwItf.isHvAuthorized(hwc) << std::endl;
                std::cout << "hwItf.isLbrdPowerOk(hwc)     " << hwItf.isLbrdPowerOk(hwc) << std::endl;
                std::cout << "hwItf.isLbrdPowerEnable(hwc) " << hwItf.isLbrdPowerEnable(hwc) << std::endl;
                std::cout << "hwItf.isDutSiteEnableOn(hwc) " << hwItf.isDutSiteEnableOn(hwc) << std::endl;
                std::cout << "hwItf.isCalBusBusy(hwc)      " << hwItf.isCalBusBusy(hwc) << std::endl;
                std::cout << "hwItf.lbrdPowerAvailable()   0x" << std::hex << hwItf.lbrdPowerAvailable() << std::dec << std::endl;
                DecodeLbrdPowerAvailable(hwItf.lbrdPowerAvailable());
            }
        }
    }

    //----------------------------------
    // I2cBus
    std::cout << std::endl;
    std::cout << "i2cBusTable.size() " << i2cBusTable.size() << std::endl;

    for(auto i2cBus : i2cBusTable) {
        CHECK(i2cBus != NULL);
        if(i2cBus) {
            std::cout << "i2cBus->name()        " << i2cBus->name() << std::endl;
            std::cout << "i2cBus->hasError(hwc) " << i2cBus->hasError(hwc) << std::endl;
            CHECK_EQUAL(false, i2cBus->hasError(hwc));
        }
    }

    //----------------------------------
    // RegBus
    std::cout << std::endl;
    std::cout << "regBusTable.size() " << regBusTable.size() << std::endl;

    for(auto regBus : regBusTable) {
        CHECK(regBus != NULL);
        if(regBus) {
            std::cout << "regBus->getName(true)         " << regBus->getName(true) << std::endl;
            std::cout << "regBus->getName(false)        " << regBus->getName(false) << std::endl;
            std::cout << "regBus->getUid()              " << regBus->getUid() << std::endl;
            std::cout << "regBus->getRsrcId().getName() " << regBus->getRsrcId().getName() << std::endl;
        }
    }
}

//------------------------------------------------------------------------------
TEST(Config_SLOT_240_UILB_DI)
{
    PrintTestName();

    Core::HWContext hwc;
    bool rsrcValid;
    Core::Resource rsrcs("Slot240", &rsrcValid);
    std::cout << "rsrcs     " << rsrcs << std::endl;
    std::cout << "rsrcValid " << rsrcValid << std::endl;
    CHECK_EQUAL(true, rsrcValid);
    Core::SlotRsrcIter rItr(rsrcs);
    Core::HWContext::ResourcePusher push(hwc, *rItr);

    //----------------------------------
    // Acquire the objects for testing
    //----------------------------------
    Core::Instrument                           &inst         = rItr.getInstrument();
    const Core::InstrumentInfo                 &instInfo     = inst.getInstrInfo();
    const Core::InstrumentBusSM                &instBusSM    = inst.getBus();
    const Core::IdEeprom                       &instIdEep    = inst.getIdEeprom();
    const Core::Eeprom                         &instCalStore = inst.getCalStorage();
    const Core::ResourceItemList               &instRItems   = inst.getResourceItemList();
    const Core::Instrument::EepromList         &eepromList   = inst.getEeproms();
    const Core::Instrument::InstrModList       &instrMods    = inst.getModules();
    const Core::InstrumentTypeInfo             &typeInfo     = instInfo.getTypeInfo();
    const Core::ResourceId                     &rsrcIdInfo   = instInfo.getRsrcId();
    const Core::InstrumentBusSM::I2cBusTable   &i2cBusTable  = instBusSM.getI2cBuses();
    const Core::InstrumentBusSM::RegBusTable   &regBusTable  = instBusSM.getRegBuses();
    const Core::InstrumentId                   &instIdIdEep  = instIdEep.getId();
    const Core::InstrumentList                 &instList     = typeInfo.getInstrumentList();

    //----------------------------------
    // Test the acquired objects
    //----------------------------------

    //----------------------------------
    // Instrument
    std::cout << std::endl;
    std::cout << "inst.getMarketingName() " << inst.getMarketingName() << std::endl;
    CHECK_EQUAL("LTXC_UILB_DI", inst.getMarketingName());
    CHECK_EQUAL(true,           inst.isConfigured());

    //----------------------------------
    // InstrumentInfo
    std::cout << std::endl;
    std::cout << "instInfo.getName()        " << instInfo.getName() << std::endl;
    std::cout << "instInfo.getInstrTypeId() " << instInfo.getInstrTypeId() << std::endl;
    std::cout << "instInfo.getBaseRsrc()    0x" << std::hex << instInfo.getBaseRsrc() << std::dec << std::endl;
                
    //----------------------------------
    // InstrumentBusSM
    std::cout << std::endl;
    std::cout << "instBusSM.getName()           " << instBusSM.getName() << std::endl;
    std::cout << "instBusSM.getBaseRsrc()       " << instBusSM.getBaseRsrc() << std::endl;
    std::cout << "instBusSM.hasTemp()           " << instBusSM.hasTemp() << std::endl;
    std::cout << "instBusSM.isAlive(hwc)        " << instBusSM.isAlive(hwc) << std::endl;
    std::cout << "instBusSM.isPowerOn(hwc)      " << instBusSM.isPowerOn(hwc) << std::endl;
    std::cout << "instBusSM.getPowerStatus(hwc) " << instBusSM.getPowerStatus(hwc) << std::endl;
    CHECK_EQUAL("RFDiLoadBoard", instBusSM.getName());
    CHECK_EQUAL(true,            instBusSM.isConfigured());
    CHECK_EQUAL(true,            instBusSM.isAlive(hwc));

    //----------------------------------
    // Eeprom instCalStore
    std::cout << std::endl;
    std::cout << "instCalStore.getName() " << instCalStore.getName() << std::endl;
    std::cout << "instCalStore.getSize() 0x" << std::hex << instCalStore.getSize() << std::dec << std::endl;

    //--------------------------------------------------------------------------
    // Instrument ResourceItem
    std::cout << std::endl;
    std::cout << "instRItems .size() " << instRItems .size() << std::endl;

    for(auto rItem : instRItems) {
        std::cout << std::endl;
        std::cout << "*rItem " << *rItem <<std::endl;
    }

    //--------------------------------------------------------------------------
    // Instrument Eeproms
    std::cout << std::endl;
    std::cout << "eepromList.size() " << eepromList.size() << std::endl;

    for(auto eep : eepromList) {
        CHECK(eep != NULL);
        if(eep) {
            std::cout << "eep->getName() " << eep->getName() << std::endl;
            std::cout << "eep->getSize() 0x" << std::hex << eep->getSize() << std::dec << std::endl;
        }
    }

    //----------------------------------
    // InstrumentTypeInfo typeInfo
    std::cout << std::endl;
    std::cout << "typeInfo.getTypeName()              " << typeInfo.getTypeName() << std::endl;
    std::cout << "typeInfo.getTypeId()                " << typeInfo.getTypeId() << std::endl; 
    std::cout << "typeInfo.getClassName()             " << typeInfo.getClassName() << std::endl;
    std::cout << "typeInfo.getFactoryName()           " << typeInfo.getFactoryName() << std::endl;
    std::cout << "typeInfo.getInstallDir()            " << typeInfo.getInstallDir() << std::endl;
    std::cout << "typeInfo.getSlotList()              " << typeInfo.getSlotList() << std::endl;
    std::cout << "typeInfo.getInstrRsrcId()           " << typeInfo.getInstrRsrcId() << std::endl;
    std::cout << "typeInfo.getInstrumentList().size() " << typeInfo.getInstrumentList().size() << std::endl;

    for(auto typeInst : instList) {
        std::cout << std::endl;
        std::cout << "typeInst->getName() " << typeInst->getName() << std::endl;
    }

    //----------------------------------
    // ResourceId
    std::cout << std::endl;
    std::cout << "rsrcIdInfo.getName() " << rsrcIdInfo.getName() << std::endl;
    std::cout << "rsrcIdInfo.getMask() " << rsrcIdInfo.getMask() << std::endl;

    //----------------------------------
    // InstrumentId instIdIdEep
    std::cout << std::endl;
    std::cout << "instIdIdEep.getName()             " << instIdIdEep.getName() << std::endl;
    std::cout << "instIdIdEep.getFullName()         " << instIdIdEep.getFullName() << std::endl;
    std::cout << "instIdIdEep.getFullVRev()         " << instIdIdEep.getFullVRev() << std::endl;
    std::cout << "instIdIdEep.getSystemDriverName() " << instIdIdEep.getSystemDriverName() << std::endl;
    std::cout << "instIdIdEep.parentName()          " << instIdIdEep.parentName() << std::endl;
    std::cout << "instIdIdEep.partName()            " << instIdIdEep.partName() << std::endl;
    std::cout << "instIdIdEep.variationId()         " << instIdIdEep.variationId() << std::endl;
    std::cout << "instIdIdEep.revisionId()          " << instIdIdEep.revisionId() << std::endl;
    std::cout << "instIdIdEep.partNum()             " << instIdIdEep.partNum() << std::endl;
    std::cout << "instIdIdEep.serialNum()           " << instIdIdEep.serialNum() << std::endl;
    std::cout << "instIdIdEep.comment()             " << instIdIdEep.comment() << std::endl;
    std::cout << "instIdIdEep.swDriver()            " << instIdIdEep.swDriver() << std::endl;
    CHECK_EQUAL("UILB_DI",      instIdIdEep.getName());
    CHECK_EQUAL("LTXC_UILB_DI", instIdIdEep.getFullName());
    CHECK_EQUAL("974-1822",     instIdIdEep.partNum());

    //----------------------------------
    // InstrumentModules
    std::cout << std::endl;
    std::cout << "instrMods.size() " << instrMods.size() << std::endl;

    //----------------------------------
    // Decoder for Interceptor modules in simulation
    // instIdIdEep.variationId() is 0-based bit field for the 1-based modules
    // e.g. var = 89 = 0x59 = 0b 01011001 bits 0,3,4,6 are set so 1-based modules 1,4,5,7 are registered
    //----------------------------------

    unsigned var(std::atoi(instIdIdEep.variationId().c_str()));
    for(auto instrMod : instrMods) {

        //----------------------------------
        // Some Interceptor modules might not be registered in simulation
        bool modIsRegistered(true);
        if(isSim()) {
            std::string modName = instrMod->getName();
            std::size_t rfPogoPos = modName.find("Interceptor");
            if (rfPogoPos != std::string::npos) {
                std::string numStr = modName.substr(modName.length()-1, modName.length());
                unsigned encNum = std::atoi(numStr.c_str()); // 1-based 1..8
                encNum -= 1; // convert to 0-based // 0..7
                modIsRegistered = (1 << encNum) & var;
            }
        }

        //----------------------------------
        // InstrumentModule
        std::cout << std::endl;
        std::cout << "instrMod->getName()      " << instrMod->getName() << std::endl;
        std::cout << "instrMod->doesExist()    " << instrMod->doesExist() << std::endl;
        std::cout << "instrMod->isConfigured() " << instrMod->isConfigured() << std::endl;
        std::cout << "instrMod->isAlive(hwc)   " << instrMod->isAlive(hwc) << std::endl;
        std::cout << "instrMod->getBaseRsrc()  0x" << std::hex << instrMod->getBaseRsrc() << std::dec << std::endl;
        CHECK_EQUAL(modIsRegistered, instrMod->doesExist());
        CHECK_EQUAL(modIsRegistered, instrMod->isConfigured());
        CHECK_EQUAL(true,            instrMod->isAlive(hwc));

        //----------------------------------
        // Acquire the objects for testing
        //----------------------------------

        const Core::ResourceId    &instrModRsrcId   = instrMod->getRsrcId();
        const Cosmos::BitMask     &instrModRsrcList = instrMod->getRsrcList();
        const Core::InstrumentId  &instrModInstId   = instrMod->getId();
        Core::IdEeprom            *modIdEep         = instrMod->findIdEeprom();
        Core::Eeprom              *modEep           = instrMod->findEeprom("Id");
        const FpgaList            &fpgaList         = instrMod->getFpgaList();

        //----------------------------------
        // Test the acquired objects
        //----------------------------------

        //----------------------------------
        // InstrumentModule ResourceId 
        std::cout << std::endl;
        std::cout << "instrModRsrcId.getName() " << instrModRsrcId.getName() << std::endl;
        std::cout << "instrModRsrcId.getMask() " << instrModRsrcId.getMask() << std::endl;

        //----------------------------------
        // InstrumentModule Cosmos::BitMask RsrcList
        std::cout << std::endl;
        std::cout << "instrModRsrcList " << instrModRsrcList << std::endl;

        //----------------------------------
        // InstrumentModule InstrumentId
        std::cout << std::endl;
        std::cout << "instrModInstId.getName()             \"" << instrModInstId.getName() << "\"" << std::endl;
        std::cout << "instrModInstId.getFullName()         \"" << instrModInstId.getFullName() << "\"" << std::endl;
        std::cout << "instrModInstId.getFullVRev()         \"" << instrModInstId.getFullVRev() << "\"" << std::endl;
        std::cout << "instrModInstId.getSystemDriverName() \"" << instrModInstId.getSystemDriverName() << "\"" << std::endl;
        std::cout << "instrModInstId.parentName()          \"" << instrModInstId.parentName() << "\"" << std::endl;
        std::cout << "instrModInstId.partName()            \"" << instrModInstId.partName() << "\"" << std::endl;
        std::cout << "instrModInstId.variationId()         \"" << instrModInstId.variationId() << "\"" << std::endl;
        std::cout << "instrModInstId.revisionId()          \"" << instrModInstId.revisionId() << "\"" << std::endl;
        std::cout << "instrModInstId.partNum()             \"" << instrModInstId.partNum() << "\"" << std::endl;
        std::cout << "instrModInstId.serialNum()           \"" << instrModInstId.serialNum() << "\"" << std::endl;
        std::cout << "instrModInstId.comment()             \"" << instrModInstId.comment() << "\"" << std::endl;
        std::cout << "instrModInstId.swDriver()            \"" << instrModInstId.swDriver() << "\"" << std::endl;

        //----------------------------------
        // InstrumentModule IdEeprom
        CHECK(modIdEep != NULL);
        if(modIdEep) {
            std::cout << std::endl;
            std::cout << "modIdEep->getId() \"" << modIdEep->getId() << "\"" << std::endl;
        }

        //----------------------------------
        // InstrumentModule Eeproms
        CHECK(modEep != NULL);
        if(modEep) {
            std::cout << std::endl;
            std::cout << "modEep->getName() " << modEep->getName() << std::endl;
            std::cout << "modEep->getSize() " << modEep->getSize() << std::endl;
        }

        //----------------------------------
        // InstrumentModule FPGA
        std::cout << std::endl;
        std::cout << "fpgaList.size() " << fpgaList.size() << std::endl;
        CHECK_EQUAL(0, fpgaList.size());
    }

    //----------------------------------
    // I2cBus
    std::cout << std::endl;
    std::cout << "i2cBusTable.size() " << i2cBusTable.size() << std::endl;

    for(auto i2cBus : i2cBusTable) {
        CHECK(i2cBus != NULL);
        if(i2cBus) {
            std::cout << "i2cBus->name()        " << i2cBus->name() << std::endl;
            std::cout << "i2cBus->hasError(hwc) " << i2cBus->hasError(hwc) << std::endl;
            CHECK_EQUAL(false, i2cBus->hasError(hwc));
        }
    }

    //----------------------------------
    // RegBus
    std::cout << std::endl;
    std::cout << "regBusTable.size() " << regBusTable.size() << std::endl;
    CHECK_EQUAL(1, regBusTable.size());

    auto regBus = *regBusTable.begin();
    CHECK(regBus != NULL);
    if(regBus) {
        std::cout << "regBus->getName(true)         " << regBus->getName(true) << std::endl;
        std::cout << "regBus->getName(false)        " << regBus->getName(false) << std::endl;
        std::cout << "regBus->getUid()              " << regBus->getUid() << std::endl;
        std::cout << "regBus->getRsrcId().getName() " << regBus->getRsrcId().getName() << std::endl;
    }
}

//------------------------------------------------------------------------------
TEST(SYS_DUTBoardPresent)
{
    PrintTestName();

    subTestHeader("SYS.DUTBoardPresent()");
    std::cout << "SYS.DUTBoardPresent() " << SYS.DUTBoardPresent() << std::endl;
}

//------------------------------------------------------------------------------
TEST(SYS_ReadDUTBoardInfo)
{
    PrintTestName();

    //----------------------------------------------------------------------------
    subTestHeader("SYS.ReadDUTBoardInfo");

    BoardInfoStruct infoMain = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);
    DebugBoardInfoStruct(DUT_BOARD_MAIN, infoMain);
    CHECK_EQUAL(974,      infoMain.Prefix);
    CHECK_EQUAL(1822,     infoMain.PartNumber);

    BoardInfoStruct infoAux1 = SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1);
    DebugBoardInfoStruct(DUT_BOARD_AUX1, infoAux1);
    CHECK_EQUAL(0,  infoAux1.Prefix);
    CHECK_EQUAL(0,  infoAux1.PartNumber);
    CHECK_EQUAL(0,  infoAux1.Variation);
    CHECK_EQUAL("", infoAux1.Revision);
    CHECK_EQUAL("", infoAux1.SerialNumber);

    // FIXME add Interposer 1..8 // wait for use model.
    // FIXME add I2CBUS     0..7 // wait for use model.
}

//------------------------------------------------------------------------------
TEST(SYS_ReadDUTBoardInfo_WriteDUTBoardInfo)
{
    PrintTestName();

    //----------------------------------------------------------------------------
    // Synopsis
    // SYS.ReadDUTBoardInfo (IDProm, Address,        Data, SimulatedData);
    // SYS.ReadDUTBoardInfo (IDProm, Address, Count, Data, SimulatedData);
    //
    // Arguments                        I/O  Acceptable Values                X-Series
    // -----------------------------    ---  -------------------------------- --------
    // DUTBoardIDPromS IDProm            I   DUT_BOARD_MAIN                   X
    //                                       DUT_BOARD_AUX1                   X
    // UnsignedS& Address                I   The address to write data to     X
    // UnsignedS& Count                  I   The number of bytes to write     X
    // UnsignedS&, UnsignedS1D& Data     O   The data from the IDProm         X
    // UnsignedS&, UnsignedS1D& SimData  I   The value of DUT board IDProm 
    //                                       data to use if the tester 
    //                                       is simulated                     X
    // Description
    // 
    // This statement allows the user to read user data from the DUT board IDProm. 
    // This data is stored and read from memory space outside of that used by the ReadDUTBoardInfo() and the BoardIDTest method.
    // The DUT board ID EEPROM user data can be written to using WriteDUTBoardInfo().
    //----------------------------------------------------------------------------

    //----------------------------------------------------------------------------
    // Synopsis
    //   SYS.WriteDUTBoardInfo (IDProm, Address, Data);
    //
    // Arguments                     I/O  Acceptable Values                X-Series
    // ----------------------------- ---  -------------------------------- --------
    // DUTBoardIDPromS IDProm         I   DUT_BOARD_MAIN                   X
    //                                    DUT_BOARD_AUX1                   X
    // UnsignedS& Address             I   The address to write data to     X
    // UnsignedS&, UnsignedS1D& Data  O   The data to write to the IDProm  X
    //
    // Description
    //
    // This statement allows the user to write user data to the DUT board IDProm. 
    // This data is stored in memory space outside of that used by the ReadDUTBoardInfo() and the BoardIDTest method.
    //
    // The DUT board ID EEPROM user data can be read to using ReadDUTBoardInfo(). 
    //
    // There are limitations on the available ID EEPROM user data space.
    //
    // Tester Type  ID EEPROM   Available User Memory, in Bytes
    // ------------ ----------- -------------------------------
    // X-Series     24LC16      1536 
    //----------------------------------------------------------------------------

    // FIXME add this test
    // loop over interposer 1 .. 8
    //   Read 16 bytes at address 1024
    //   if it doesn't have data that I expect then write 16 unique bytes per AUX (0x10-0x1F, 0x20-0x2F, ... 0x80-0x8F)
    //   CHECK(readback == exp)

    UnsignedS maxValue(255); // FIXME find the real max value
    UnsignedS simDataS(UTL_VOID); // force it to call the driver in sim mode

    //----------------------------
    // DUT_BOARD_MAIN
    //----------------------------
    std::vector<UnsignedS> mainAddresses = { 0, 1, 2 }; // FIXME add more addresses

    for(auto mainAddress : mainAddresses) {

        UnsignedS dataBeforeS;
        std::cout << "-- SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN, mainAddress " << mainAddress << std::endl;
        SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN, mainAddress, dataBeforeS, simDataS);
        std::cout << "-- SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN,dataBeforeS " << dataBeforeS << std::endl;

        UnsignedS dataWriteS = (dataBeforeS + 1) % maxValue; if(dataWriteS == 0) dataWriteS = 1;
        std::cout << "-- SYS.WriteDUTBoardInfo(DUT_BOARD_MAIN(mainAddress " << mainAddress << ", dataWriteS " << dataWriteS << std::endl;
        SYS.WriteDUTBoardInfo(DUT_BOARD_MAIN, mainAddress, dataWriteS);

        UnsignedS dataAfterS;
        std::cout << "-- SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN,mainAddress " << mainAddress << std::endl;
        SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN, mainAddress, dataAfterS, simDataS);
        std::cout << "-- SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN,dataAfterS " << dataAfterS << std::endl;
    }

    // FIXME add tests for SYS.ReadDUTBoardInfo (IDProm, Address, Count, Data, SimulatedData);
}

//------------------------------------------------------------------------------
TEST(SYS_ReadDUTBus)
{
    PrintTestName();

    //----------------------------------------------------------------------------
    // Test constants
    const PinM ioPin("XIOPin");

    //----------------------------------------------------------------------------
    // Not supported on Xseries:
    // SYS.ConfigDUTBus(Pin, ConfigInfo);
    // SYS.ConfigDUTBus(BusType, BusInstance, ConfigInfo);

    //----------------------------------------------------------------------------
    {
        subTestHeader("SYS.Read/Write DUTBus by Pin");

        //----------------------------------------------------------------------------
        // SYS.ReadDUTBus(Pin, Address, Data, SimulatedData);
        // Arguments                I/O Acceptable Values               X-Series
        // ------------------------ --- ------------------------------- --------
        // PinM      Pin             I  A pin indicating bus resources  XIO
        // UnsignedS Address         I  Data address                    X
        // UnsignedM Data            O  Data                            X 
        // UnsignedM SimulatedData   I  Simulated Data                  X

        //----------------------------------------------------------------------------
        // SYS.WriteDUTBus(Pin, Address, Data);
        // Arguments                I/O Acceptable Values               X-Series
        // ------------------------ --- ------------------------------- --------
        // PinM      Pin             I  A pin indicating bus resources  XIO
        // UnsignedS Address         I  Data address                    X
        // UnsignedM Data            I  Data                            X 

        UnsignedS maxValue(255); // FIXME find the real max value
        std::vector<UnsignedS> addresses = { 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15 }; // FIXME find appropriate addresses
        UnsignedM simDataM(UTL_VOID); // FIXME force it to call the driver in sim mode

        // FIXME add this test
        // for(thorEnc = 1..8)
        //   if ThorEnc is present {
        //     SYS.ReadDUTBus(ioPin, 0) should return 0
        //     { set niraj context to this enc
        //       SYS.ReadDUTBus(ioPin, 0) should return designrev
        //     }// context goes out of scope
        //     SYS.ReadDUTBus(ioPin, 0) should return 0
        //   } 

        for(auto address : addresses) {

            UnsignedM dataBeforeM;
            std::cout << "-- SYS.ReadDUTBus address " << address << std::endl;
            SYS.ReadDUTBus(ioPin, address, dataBeforeM, simDataM);
            std::cout << "-- SYS.ReadDUTBus dataBeforeM " << dataBeforeM << std::endl; // information only no checks
      
            std::cout << "-- SYS.WriteDUTBus Intentionally skipped to avoid damaging relays" << std::endl;
            // UnsignedM dataWriteM = (dataBeforeM + 1) % maxValue; if(dataWriteM == 0) dataWriteM = 1;
            // std::cout << "-- SYS.WriteDUTBus(address " << address << ", dataWriteM " << dataWriteM << std::endl;
            // SYS.WriteDUTBus(ioPin, address, dataWriteM);

            UnsignedM dataAfterM;
            std::cout << "-- SYS.ReadDUTBus address " << address << std::endl;
            SYS.ReadDUTBus(ioPin, address, dataAfterM, simDataM);
            std::cout << "-- SYS.ReadDUTBus dataAfterM " << dataAfterM << std::endl;
        }
    }

    //----------------------------------------------------------------------------
    {
        subTestHeader("SYS.Read/Write DUTBus by BusType");

        //----------------------------------------------------------------------------
        // SYS.ReadDUTBus (BusType, BusInstance, Address, Data, SimulatedData);
        // Arguments                I/O Acceptable Values               X-Series Comment
        // ------------------------ --- ------------------------------- -------- ------------------------
        // SYSBusTypeS BusType       I  SYS_BUS_PARALLEL                X        DUT site parallel IO bus
        //                              SYS_BUS_I2C
        //                              SYS_BUS_SPI
        // UnsignedS BusInstance     I  An integer bus instance         X        Xseries: cage number (0,1,2, or 3)
        // UnsignedS Address         I  Data address                    X
        // UnsignedM Data            O  Data                            X 
        // UnsignedM SimulatedData   I  Simulated Data                  X

        //----------------------------------------------------------------------------
        // SYS.WriteDUTBus (BusType, BusInstance, Address, Data
        // SYSBusTypeS BusType       I  SYS_BUS_PARALLEL                X
        //                              SYS_BUS_I2C
        //                              SYS_BUS_SPI
        // UnsignedS BusInstance     I  An integer bus instance         X
        // UnsignedS Address         I  Data address                    X
        // UnsignedM Data            O  Data                            X 

        UnsignedS maxValue(255); // FIXME find the real max value
        UnsignedS simDataS(UTL_VOID); // FIXME force it to call the driver in sim mode

        std::vector<SYSBusTypeS> busTypes = { SYS_BUS_PARALLEL }; // Not supported: SYS_BUS_I2C, SYS_BUS_SPI
        std::vector<UnsignedS> busInstances = { 0 }; // cage 0
        std::vector<UnsignedS> addresses = { 0, 1 }; // FIXME add appropriate addresses

        for(auto busType : busTypes) {
            for(auto busInstance : busInstances) {
                for(auto address : addresses) {

                    UnsignedS dataBeforeS;
                    std::cout << "-- SYS.ReadDUTBus busType " << busType 
                              << ", busInstance " << busInstance 
                              << ", address " << address << std::endl;

                    SYS.ReadDUTBus(busType, busInstance, address, dataBeforeS, simDataS);
                    std::cout << "-- SYS.ReadDUTBus dataBeforeS " << dataBeforeS << std::endl;
      
                    std::cout << "-- SYS.WriteDUTBus Intentionally skipped to avoid damaging relays" << std::endl;

                    // UnsignedS dataWriteS = (dataBeforeS + 1) % maxValue; if(dataWriteS == 0) dataWriteS = 1;
                    // std::cout << "SYS.WriteDUTBus(busType " << busType 
                    //           << ", busInstance " << busInstance 
                    //           << ", address " << address
                    //           << ", dataWriteS " << dataWriteS << std::endl;
                    // SYS.WriteDUTBus (busType, busInstance, address, dataWriteS);

                    // UnsignedS dataAfterS;
                    // std::cout << "-- SYS.ReadDUTBus busType " << busType 
                    //           << ", busInstance " << busInstance << ", address " << address << std::endl;
                    // SYS.ReadDUTBus(busType, busInstance, address, dataAfterS, simDataS);
                    // std::cout << "-- SYS.ReadDUTBus dataAfterS " << dataAfterS << std::endl;
                }
            }
        }
    }
}

// //------------------------------------------------------------------------------
// TEST(UILB_CBIT_255_256) FIXME Is this required?
// {
//     PrintTestName();
//
//     Core::HWContext hwc;
//     bool rsrcValid;
//     Core::Resource rsrcs("Slot240", &rsrcValid);
//     std::cout << "rsrcs     " << rsrcs << std::endl;
//     std::cout << "rsrcValid " << rsrcValid << std::endl;
//     CHECK_EQUAL(true, rsrcValid);
//     Core::SlotRsrcIter rItr(rsrcs);
//     Core::HWContext::ResourcePusher push(hwc, *rItr);
//
//     if (rsrcValid) {
//         CommonSys::Loadboard *lbrd(dynamic_cast<CommonSys::Loadboard*>(&rsrcs.getFirstResourceItem().getInstr()));
//
//         if (!lbrd) return;
//         CommonSys::Loadboad::HwInterface &hwIf(lbrd->getHwInterface());
//          
//     }
// }
