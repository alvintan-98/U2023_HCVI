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

// ---------------------------------------------------------------------------
// This should be the 1st TEST to ensure that the correct loadboard is installed
TEST (LoadBoardCheck)
{
    PrintTestName();
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(974, 1798, 0, 100))); // THOR_RF AKA TIB1
}

//------------------------------------------------------------------------------
TEST(DisplayConfig)
{
    PrintTestName();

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

//------------------------------------------------------------------------------
TEST(Config_SLOT_240_THOR_RF)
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
    CHECK_EQUAL("LTXC_THOR_RF", inst.getMarketingName());
    CHECK_EQUAL(true,           inst.isConfigured());

    //----------------------------------
    // InstrumentInfo
    std::cout << std::endl;
    std::cout << "instInfo.getName()        " << instInfo.getName() << std::endl;
    std::cout << "instInfo.getInstrTypeId() " << instInfo.getInstrTypeId() << std::endl;
    std::cout << "instInfo.getBaseRsrc()    0x" << std::hex << instInfo.getBaseRsrc() << std::dec << std::endl;
    CHECK_EQUAL("LTXC_THOR_RF", instInfo.getName());
                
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
    CHECK_EQUAL("TibBusSM", instBusSM.getName());
    CHECK_EQUAL(true,       instBusSM.isConfigured());
    CHECK_EQUAL(true,       instBusSM.isAlive(hwc));

    //----------------------------------
    // Eeprom instCalStore
    std::cout << std::endl;
    std::cout << "instCalStore.getName() " << instCalStore.getName() << std::endl;
    std::cout << "instCalStore.getSize() 0x" << std::hex << instCalStore.getSize() << std::dec << std::endl;
    CHECK_EQUAL(0,            instCalStore.getSize());
    CHECK_EQUAL("NullEeprom", instCalStore.getName());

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
    CHECK_EQUAL(2, eepromList.size());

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
    CHECK_EQUAL("THOR_RF", typeInfo.getTypeName());
    CHECK_EQUAL(0,         typeInfo.getInstrumentList().size());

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
    CHECK_EQUAL("THOR_RF",      instIdIdEep.getName());
    CHECK_EQUAL("LTXC_THOR_RF", instIdIdEep.getFullName());
    CHECK_EQUAL("974-1798",     instIdIdEep.partNum());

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
        // modName       fpgaName     idEepSize
        // ------------- ------------ ---------
        { "HPRFEnc1",     "EncCpld1",   2048 },
        { "HPRFEnc2",     "EncCpld2",   2048 },
        { "HPRFEnc3",     "EncCpld3",   2048 },
        { "HPRFEnc4",     "EncCpld4",   2048 }
    };

    std::cout << std::endl;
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
        std::cout << "instrMod->getName()      " << instrMod->getName() << std::endl;
        std::cout << "instrMod->doesExist()    " << instrMod->doesExist() << std::endl;
        std::cout << "instrMod->isConfigured() " << instrMod->isConfigured() << std::endl;
        std::cout << "instrMod->isAlive(hwc)   " << instrMod->isAlive(hwc) << std::endl;
        std::cout << "instrMod->getBaseRsrc()  0x" << std::hex << instrMod->getBaseRsrc() << std::dec << std::endl;
        CHECK_EQUAL(instrModStruct.modName, instrMod->getName());
        // These depend on how the enclosures are connected
        // CHECK_EQUAL(true, instrMod->doesExist());
        // CHECK_EQUAL(true, instrMod->isConfigured());
        // CHECK_EQUAL(true, instrMod->isAlive(hwc));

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
        CHECK(fpga != NULL);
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
        "EncI2c1", "EncI2c2", "EncI2c3", "EncI2c4"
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
        "EncBus1", "EncBus2", "EncBus3", "EncBus4",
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
    CHECK_EQUAL(1798,     infoMain.PartNumber);

    BoardInfoStruct infoAux1 = SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1);
    DebugBoardInfoStruct(DUT_BOARD_AUX1, infoAux1);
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



