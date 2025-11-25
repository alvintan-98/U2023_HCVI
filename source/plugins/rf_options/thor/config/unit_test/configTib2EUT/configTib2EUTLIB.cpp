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
#include "cosmlib/silo/Silo.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/time/CpuTickTime.h"

#include "cap/area/CapArea.h"
#include "cosmos/cosmlib/silo/Silo.h"

#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"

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

//------------------------------------------------------------------------------
TEST(ConfigDisplay)
{
    PrintTestName();

    Core::ConfigDisplay::Flags dispFlags = Core::ConfigDisplay::AllInfo;
    Core::Resource rsrcs("Slot240");
    Core::HWContext hwc;
    Core::SlotRsrcIter rItr(rsrcs);
    Core::HWContext::ResourcePusher push(hwc, *rItr);
    const Core::Instrument &inst(rItr.getInstrument());
    std::cout<<std::endl<<"  Slot:"<<rItr.getSlotId()<<" ";
    inst.displayConfig(hwc, std::cout, dispFlags, "  ");
    std::cout << std::endl;
}

//------------------------------------------------------------------------------
TEST(Validate_SLOT_240)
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
    CHECK_EQUAL("LTXC_THOR_RF_TIB2", inst.getMarketingName());
    CHECK_EQUAL(true,                inst.isConfigured());

    //----------------------------------
    // InstrumentInfo
    std::cout << std::endl;
    std::cout << "instInfo.getName()        " << instInfo.getName() << std::endl;
    std::cout << "instInfo.getInstrTypeId() " << instInfo.getInstrTypeId() << std::endl;
    std::cout << "instInfo.getBaseRsrc()    " << instInfo.getBaseRsrc() << std::endl;
    CHECK_EQUAL("LTXC_THOR_RF_TIB2", instInfo.getName());
                
    //----------------------------------
    // InstrumentBusSM
    std::cout << std::endl;
    std::cout << "instBusSM.getName()           " << instBusSM.getName() << std::endl;
    std::cout << "instBusSM.getBaseRsrc()       " << instBusSM.getBaseRsrc() << std::endl;
    std::cout << "instBusSM.hasTemp()           " << instBusSM.hasTemp() << std::endl;
    std::cout << "instBusSM.isAlive(hwc)        " << instBusSM.isAlive(hwc) << std::endl;
    std::cout << "instBusSM.isPowerOn(hwc)      " << instBusSM.isPowerOn(hwc) << std::endl;
    std::cout << "instBusSM.getPowerStatus(hwc) " << instBusSM.getPowerStatus(hwc) << std::endl;
    CHECK_EQUAL("TibBusSM", instBusSM.getName());
    CHECK_EQUAL(true,       instBusSM.isConfigured());
    CHECK_EQUAL(true,       instBusSM.isAlive(hwc)); // Always alive in sim

    //----------------------------------
    // Eeprom instCalStore
    std::cout << std::endl;
    std::cout << "instCalStore.getName()   " << instCalStore.getName() << std::endl;
    std::cout << "instCalStore.getSize() 0x" << std::hex << instCalStore.getSize() << std::dec << std::endl;
    CHECK_EQUAL(0, instCalStore.getSize());
    CHECK_EQUAL("NullEeprom", instCalStore.getName());

    //--------------------------------------------------------------------------
    // Instrument ResourceItem
    std::cout << std::endl;
    std::cout << "instRItems .size() " << instRItems .size() << std::endl;

    for(auto rItem : instRItems) {
        std::cout << "rItem " << rItem <<std::endl;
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
    CHECK_EQUAL("THOR_RF_TIB2", typeInfo.getTypeName());
    CHECK_EQUAL(0,              typeInfo.getInstrumentList().size());

    for(auto typeInst : instList) {
        std::cout << "typeInst " << typeInst << std::endl;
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
    CHECK_EQUAL("THOR_RF_TIB2",      instIdIdEep.getName());
    CHECK_EQUAL("LTXC_THOR_RF_TIB2", instIdIdEep.getFullName());
    CHECK_EQUAL("999-2222",          instIdIdEep.partNum());

    //----------------------------------
    // InstrumentModules
    struct InstrModStruct
    {
        InstrModStruct() :
            modName("MOD_NOT_FOUND"), fpgaName("FPGA_NOT_FOUND"), idEepSize(0) {}

        InstrModStruct(const std::string &modName, const std::string &fpgaName, unsigned idEepSize) 
            : modName(modName), fpgaName(fpgaName), idEepSize(idEepSize) {}

        std::string modName;
        std::string fpgaName;
        unsigned    idEepSize;
    };

    typedef std::vector<InstrModStruct> InstrModStructs;
    InstrModStructs instrModStructs = {
        // modName           fpgaName     idEepSize
        // -------------     ------------ ---------
        { "HPRFEnc1",        "EncCpld1",   2048 },
        { "HPRFEnc2",        "EncCpld2",   2048 },
        { "HPRFEnc3",        "EncCpld3",   2048 },
        { "HPRFEnc4",        "EncCpld4",   2048 },
        { "HPRFEnc5",        "EncCpld5",   2048 },
        { "HPRFEnc6",        "EncCpld6",   2048 },
        { "HPRFEnc7",        "EncCpld7",   2048 },
        { "HPRFEnc8",        "EncCpld8",   2048 },
    };

    std::cout << "instrMods.size() " << instrMods.size() << std::endl;
    CHECK_EQUAL(instrModStructs.size(), instrMods.size());

    for(auto instrMod : instrMods) {

        //----------------------------------
        // Verify the existance of every object without requiring them to be in a certain order.
        InstrModStruct instrModStruct;
        for(InstrModStructs::iterator itr = instrModStructs.begin(); itr != instrModStructs.end(); ++itr) {
            if (itr->modName == instrMod->getName()) {
                instrModStruct = *itr;
                instrModStructs.erase(itr); // Eliminate from list so we can check for duplicates.
                break;
            }
        }

        //----------------------------------
        // InstrumentModule
        std::cout << std::endl;
        std::cout << "instrMod->getName()     " << instrMod->getName() << std::endl;
        std::cout << "instrMod->doesExist()    " << instrMod->doesExist() << std::endl;
        std::cout << "instrMod->isConfigured() " << instrMod->isConfigured() << std::endl;
        std::cout << "instrMod->isAlive(hwc)  " << instrMod->isAlive(hwc) << std::endl;
        std::cout << "instrMod->getBaseRsrc() " << instrMod->getBaseRsrc() << std::endl;
        CHECK_EQUAL(instrModStruct.modName, instrMod->getName());
        CHECK_EQUAL(true,                   instrMod->doesExist());
        CHECK_EQUAL(true,                   instrMod->isConfigured());
        CHECK_EQUAL(true,                   instrMod->isAlive(hwc)); // Always alive in sim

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
        std::cout << "instrModInstId.getName()             " << instrModInstId.getName() << std::endl;
        std::cout << "instrModInstId.getFullName()         " << instrModInstId.getFullName() << std::endl;
        std::cout << "instrModInstId.getFullVRev()         " << instrModInstId.getFullVRev() << std::endl;
        std::cout << "instrModInstId.getSystemDriverName() " << instrModInstId.getSystemDriverName() << std::endl;
        std::cout << "instrModInstId.parentName()          " << instrModInstId.parentName() << std::endl;
        std::cout << "instrModInstId.partName()            " << instrModInstId.partName() << std::endl;
        std::cout << "instrModInstId.variationId()         " << instrModInstId.variationId() << std::endl;
        std::cout << "instrModInstId.revisionId()          " << instrModInstId.revisionId() << std::endl;
        std::cout << "instrModInstId.partNum()             " << instrModInstId.partNum() << std::endl;
        std::cout << "instrModInstId.serialNum()           " << instrModInstId.serialNum() << std::endl;
        std::cout << "instrModInstId.comment()             " << instrModInstId.comment() << std::endl;
        std::cout << "instrModInstId.swDriver()            " << instrModInstId.swDriver() << std::endl;

        //----------------------------------
        // InstrumentModule IdEeprom
        CHECK(modIdEep != NULL);
        if(modIdEep) {
            std::cout << "modIdEep->getId() " << modIdEep->getId() << std::endl;
            CHECK(CheckEqualInstrumentIds(instrModInstId, modIdEep->getId()));
        }

        //----------------------------------
        // InstrumentModule Eeprom
        CHECK(modEep != NULL);
        if(modEep) {
            std::cout << std::endl;
            std::cout << "modEep->getName() " << modEep->getName() << std::endl;
            std::cout << "modEep->getSize() " << modEep->getSize() << std::endl;
            CHECK_EQUAL(instrModStruct.modName,   modEep->getName());
            CHECK_EQUAL(instrModStruct.idEepSize, modEep->getSize());
        }

        //----------------------------------
        // InstrumentModule FPGA
        CHECK_EQUAL(1, fpgaList.size());
        const Core::Fpga *fpga(*fpgaList.begin());
        CHECK(fpga !=NULL);
        if(fpga) {
            std::cout << std::endl;
            std::cout << "fpga->getName()         " << fpga->getName() << std::endl;
            std::cout << "fpga->isProgrammed(hwc) " << fpga->isProgrammed(hwc) << std::endl;
            std::cout << "fpga->expectDesignRev() 0x" << std::hex << fpga->expectDesignRev() << std::dec << std::endl;
            std::cout << "fpga->getDesignRev()    0x" << std::hex << fpga->getDesignRev() << std::dec << std::endl;
            CHECK_EQUAL(instrModStruct.fpgaName, fpga->getName());
        }
    }
    CHECK_EQUAL(0, instrModStructs.size()); // Verify we have detected all expected objects

    //----------------------------------
    // I2cBus
    typedef std::vector<std::string> I2cBusNames;
    I2cBusNames i2cBusNames = {
        "i2cMain", 
        "EncI2c1", "EncI2c2", "EncI2c3", "EncI2c4",
        "EncI2c5", "EncI2c6", "EncI2c7", "EncI2c8"
    };

    for(auto i2cBus : i2cBusTable) {
        CHECK(i2cBus != NULL);
        if(i2cBus) {
            //----------------------------------
            // Verify the existance of every I2cBus without requiring them to be in a certain order.
            std::string  i2cBusName("I2C_BUS_NOT_FOUND");
            for(I2cBusNames::iterator itr = i2cBusNames.begin(); itr != i2cBusNames.end(); ++itr) {
                if (*itr == i2cBus->name()) {
                    i2cBusName = *itr;
                    i2cBusNames.erase(itr); // Eliminate from list so we can check for duplicates.
                    break;
                }
            }

            std::cout << "i2cBus->name()        " << i2cBus->name() << std::endl;
            std::cout << "i2cBus->hasError(hwc) " << i2cBus->hasError(hwc) << std::endl;
            CHECK(instBusSM.findI2cBus(i2cBus->name()) != NULL);
            CHECK_EQUAL(i2cBusName, i2cBus->name());
            CHECK_EQUAL(false, i2cBus->hasError(hwc));
        }
    }
    CHECK_EQUAL(0, i2cBusNames.size()); // Verify we have detected all expected objects

    //----------------------------------
    // RegBus
    typedef std::vector<std::string> RegBusNames;
    RegBusNames regBusNames = {
        "EncBCastBus", 
        "EncBus1", "EncBus2", "EncBus3", "EncBus4", "EncBus5", "EncBus6", "EncBus7", "EncBus8",
        "DutBus"
    };

    std::cout << "regBusTable.size() " << regBusTable.size() << std::endl;
    CHECK_EQUAL(regBusNames.size(), regBusTable.size());

    for(auto regBus : regBusTable) {
        CHECK(regBus != NULL);
        if(regBus) {

            //----------------------------------
            // Verify the existance of every regBus without requiring them to be in a certain order.
            std::string  regBusName("REG_BUS_NOT_FOUND");
            for(I2cBusNames::iterator itr = regBusNames.begin(); itr != regBusNames.end(); ++itr) {
                if (*itr == regBus->getName(false)) { // false -> short name
                    regBusName = *itr;
                    regBusNames.erase(itr); // Eliminate from list so we can check for duplicates.
                    break;
                }
            }

            std::cout << "regBus->getName(true)         " << regBus->getName(true) << std::endl;
            std::cout << "regBus->getName(false)        " << regBus->getName(false) << std::endl;
            std::cout << "regBus->getUid()              " << regBus->getUid() << std::endl;
            std::cout << "regBus->getRsrcId().getName() " << regBus->getRsrcId().getName() << std::endl;
            CHECK_EQUAL(regBusName, regBus->getName(false));
        }
    }
    CHECK_EQUAL(0, regBusNames.size()); // Verify we have detected all expected objects
}









