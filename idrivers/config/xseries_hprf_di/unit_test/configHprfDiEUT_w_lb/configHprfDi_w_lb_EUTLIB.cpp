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
#include <sys/utsname.h>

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

#include <bitset>

using namespace LTXC;

namespace {
    bool isExhaustiveTests(false);
    PinML pins1_2("pin1+pin2");
    PinM  pin1("pin1");
};

//------------------------------------------------------------------------------
TEST(SetupEUT)
{
    using namespace std;
    PrintTestName();
    static int loopNum = 1, verboseLvl = -1;
    cout << "\n###################### Loop " << setw(3) << loopNum << " ################################" << endl;
    PinML adapterBoardPins;
    if (loopNum == 1) {
        time_t tm(time(NULL));
        struct utsname uts;
        uname(&uts);
        char hostName[HOST_NAME_MAX] = "Unknown";
        char userName[LOGIN_NAME_MAX] = "Unknown";
        gethostname(hostName, HOST_NAME_MAX);
        getlogin_r(userName, LOGIN_NAME_MAX);

        cout <<   "Date          = " << asctime(localtime(&tm))
                  <<   "Build         = " << getenv("TARGET_NAME")
                  << "\nSystem        = " << uts.sysname << " " << uts.release
                  << "\nHost          = " << hostName
                  << "\nUser          = " << userName << endl;
  
        StringS adapterBoardName(TestProg.GetActiveAdapterboard().GetName());
        adapterBoardPins = TestProg.GetActiveAdapterboard().GetPinList();
        cout << "\nAdapter Board = \"" << adapterBoardName << "\"" << endl;
        displayPins(adapterBoardPins);
  
        cout << "Simulator     = " << ((isSim()) ? "true" : "false") << endl;
    }
    if (verboseLvl != verboseLevel()) {
        verboseLvl = verboseLevel();
        cout <<   "Verbose Level = " << verboseLvl << endl;
    }
    isExhaustiveTests = boolVar("ExhaustiveTests", false);
    if (isExhaustiveTests)
        cout <<   "ExhaustiveTests = " << isExhaustiveTests << endl;

    SetUnitTestCheckAdvisory(true);
    ++loopNum;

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
TEST(Config_SLOT_232_HPRF_DI)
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
    CHECK_EQUAL(true,        instBusSM.isConfigured());
    CHECK_EQUAL(true,        instBusSM.isAlive(hwc)); // Always alive in sim

    //----------------------------------
    // Eeprom instCalStore
    std::cout << std::endl;
    std::cout << "instCalStore.getName() " << instCalStore.getName() << std::endl;
    std::cout << "instCalStore.getSize() " << instCalStore.getSize() << std::endl;
    CHECK_EQUAL("NullEeprom", instCalStore.getName());
    CHECK_EQUAL(0,            instCalStore.getSize());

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
    CHECK_EQUAL("HPRF_DI", typeInfo.getTypeName());
    CHECK_EQUAL(1,            typeInfo.getInstrumentList().size());

    for(auto typeInst : instList) {
        std::cout << std::endl;
        std::cout << "typeInst->getName() " << typeInst->getName() << std::endl;
        CHECK_EQUAL("HPRF_DI", typeInst->getName());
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
    CHECK_EQUAL("HPRF_DI",         instIdIdEep.getName());
    CHECK_EQUAL("LTXC_HPRF_DI",    instIdIdEep.getFullName());
    CHECK_EQUAL("979-1819",        instIdIdEep.partNum());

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
        { "PogoBoard",       "CbitsCpld",  2048 },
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

    //----------------------------------
    // Decoder for HPRFEnc modules 
    // instIdIdEep.variationId() is 0-based bit field for the 1-based modules
    // e.g. var = 89 = 0x59 = 0b 01011001 bits 0,3,4,6 are set so 1-based modules 1,4,5,7 are registered
    //----------------------------------
    
    unsigned var(std::atoi(instIdIdEep.variationId().c_str()));
    for(auto instrMod : instrMods) {

        //----------------------------------
        // Verify the existance of every module without requiring them to be in a certain order.
        InstrModStruct instrModStruct;
        for(InstrModStructs::iterator itr = instrModStructs.begin(); itr != instrModStructs.end(); ++itr) {
            if ((*itr).modName == instrMod->getName()) {
                instrModStruct = *itr;
                instrModStructs.erase(itr); // Eliminate from list so we can check for duplicates.
                break;
            }
        }

        //----------------------------------
        // Some HPRFEnc modules might not be registered
        bool modIsRegistered(true);
        std::string modName = instrMod->getName();
        std::size_t thorEncPos = modName.find("HPRFEnc");
        if (thorEncPos != std::string::npos) {
            std::string numStr = modName.substr(modName.length()-1, modName.length());
            unsigned encNum = std::atoi(numStr.c_str()); // 1-based 1..8
            encNum -= 1; // convert to 0-based // 0..7
            modIsRegistered = (1 << encNum) & var;
        }
        
        //----------------------------------
        // InstrumentModule
        std::cout << std::endl;
        std::cout << "modIsRegistered          " << modIsRegistered << std::endl;
        std::cout << "instrMod->getName()      " << instrMod->getName() << std::endl;
        std::cout << "instrMod->doesExist()    " << instrMod->doesExist() << std::endl;
        std::cout << "instrMod->isConfigured() " << instrMod->isConfigured() << std::endl;
        std::cout << "instrMod->isAlive(hwc)   " << instrMod->isAlive(hwc) << std::endl;
        std::cout << "instrMod->getBaseRsrc()  0x" << std::hex << instrMod->getBaseRsrc() << std::dec << std::endl;
        CHECK_EQUAL(instrModStruct.modName, instrMod->getName());
        CHECK_EQUAL(modIsRegistered,        instrMod->doesExist());
        CHECK_EQUAL(modIsRegistered,        instrMod->isConfigured());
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
            std::cout << std::endl;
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
        CHECK(fpga != NULL);
        if(fpga) {
            std::cout << std::endl;
            std::cout << "fpga->getName()         " << fpga->getName() << std::endl;
            std::cout << "fpga->isProgrammed(hwc) " << fpga->isProgrammed(hwc) << std::endl;
            std::cout << "fpga->expectDesignRev() 0x" << std::hex << fpga->expectDesignRev() << std::dec << std::endl;
            std::cout << "fpga->getDesignRev()    0x" << std::hex << fpga->getDesignRev() << std::dec << std::endl;
            CHECK_EQUAL(instrModStruct.fpgaName, fpga->getName());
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
    CHECK_EQUAL(0, instrModStructs.size()); // Verify we have detected all expected objects

    //----------------------------------
    // I2cBus
    typedef std::vector<std::string> I2cBusNames;
    I2cBusNames i2cBusNames = {
        "IdI2c","UserI2c",
        "PogoBrdId",
        "PogoI2c1","PogoI2c2","PogoI2c3","PogoI2c4","PogoI2c5","PogoI2c6","PogoI2c7","PogoI2c8",
        "EncI2c1", "EncI2c2", "EncI2c3", "EncI2c4", "EncI2c5", "EncI2c6", "EncI2c7", "EncI2c8",
        "i2cMain", "i2cAux"
    };

    std::cout << std::endl;
    std::cout << "i2cBusTable.size() " << i2cBusTable.size() << std::endl;
    CHECK_EQUAL(i2cBusNames.size(), i2cBusTable.size());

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
        "LbrdBus", "CbitBus", "MainBus", 
        "EncBus1", "EncBus2", "EncBus3", "EncBus4", "EncBus5", "EncBus6", "EncBus7", "EncBus8", 
        "EncBCastBus", 
        "DutBus"
    };

    std::cout << std::endl;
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
    // Is LTXC_UILB_DI installed?
    bool isUilbDiInstalled(inst.getMarketingName() == "LTXC_UILB_DI");
    std::cout << "isUilbDiInstalled " << isUilbDiInstalled << std::endl;
    CHECK_EQUAL(true, isUilbDiInstalled);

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
    CHECK_EQUAL("LTXC_UILB_DI", instInfo.getName());
                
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
    CHECK_EQUAL(true,            instBusSM.isAlive(hwc)); // Always alive in sim

    //----------------------------------
    // Eeprom instCalStore
    std::cout << std::endl;
    std::cout << "instCalStore.getName()   " << instCalStore.getName() << std::endl;
    std::cout << "instCalStore.getSize() 0x" << std::hex << instCalStore.getSize() << std::dec << std::endl;
    CHECK_EQUAL("Lbrd-Cal", instCalStore.getName());
    CHECK(instCalStore.getSize() > 0);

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
    struct InstrEep
    {
        InstrEep() : 
            name("EEPROM_NOT_FOUND"), size(0) {}

        InstrEep(const std::string &name, unsigned size) : 
            name(name), size(size) {}

        std::string name;
        unsigned size;
    };

    // See "Decoder for Interceptor modules" below
    typedef std::vector<InstrEep> InstrEeps;
    InstrEeps instrEeps = {
        { "Lbrd-User",       0x0ffc },
        { "Lbrd-Scratch",    0x0100 },
        { "Interceptor1-Scratch", 0x0100 },
        { "Interceptor1-User",    0x1dfc },
        { "Interceptor4-Scratch", 0x0100 },
        { "Interceptor4-User",    0x1dfc },
        { "Interceptor5-Scratch", 0x0100 },
        { "Interceptor5-User",    0x1dfc },
        { "Interceptor7-Scratch", 0x0100 },
        { "Interceptor7-User",    0x1dfc },
    };

    std::cout << std::endl;
    std::cout << "eepromList.size() " << eepromList.size() << std::endl;
    CHECK_EQUAL(instrEeps.size(), eepromList.size());

    for(auto eep : eepromList) {

        //----------------------------------
        // Verify the existance of every EEPROM without requiring them to be in a certain order.
        CHECK(eep != NULL);
        if(eep) {
            InstrEep instrEep;
            for(InstrEeps::iterator itr = instrEeps.begin(); itr != instrEeps.end(); ++itr) {
                if (itr->name == eep->getName()) {
                    instrEep = *itr;
                    instrEeps.erase(itr); // Eliminate from list so we can check for duplicates.
                    break;
                }
            }
            std::cout << "eep->getName() " << eep->getName() << std::endl;
            std::cout << "eep->getSize() 0x" << std::hex << eep->getSize() << std::dec << std::endl;
            CHECK_EQUAL(instrEep.name, eep->getName());
            CHECK_EQUAL(instrEep.size, eep->getSize());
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
    CHECK_EQUAL("RFDirectDock", typeInfo.getTypeName());
    CHECK_EQUAL(0,              typeInfo.getInstrumentList().size());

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
    typedef std::vector<std::string> InstrModNames;
    InstrModNames instrModNames = {
        "Interceptor1", "Interceptor2", "Interceptor3", "Interceptor4", "Interceptor5", "Interceptor6", "Interceptor7", "Interceptor8"
    }; 

    const int instrModNamesSize = instrModNames.size();
    std::cout << "instrMods.size() " << instrMods.size() << std::endl;

    //----------------------------------
    // Decoder for Interceptor modules 
    // instIdIdEep.variationId() is 0-based bit field for the 1-based modules
    // e.g. var = 89 = 0x59 = 0b 01011001 bits 0,3,4,6 are set so 1-based modules 1,4,5,7 are registered
    //----------------------------------
    
    unsigned var(std::atoi(instIdIdEep.variationId().c_str()));
    for(auto instrMod : instrMods) {

        //----------------------------------
        // Verify the existance of every module without requiring them to be in a certain order.
        std::string  instrModName("MOD_NOT_FOUND");
        for(InstrModNames::iterator itr = instrModNames.begin(); itr != instrModNames.end(); ++itr) {
            if (*itr == instrMod->getName()) {
                instrModName = *itr;
                instrModNames.erase(itr); // Eliminate from list so we can check for duplicates.
                break;
            }
        }

        //----------------------------------
        // Some Interceptor modules might not be registered
        bool modIsRegistered(true);
        std::string modName = instrMod->getName();
        std::size_t rfPogoPos = modName.find("Interceptor");
        if (rfPogoPos != std::string::npos) {
            std::string numStr = modName.substr(modName.length()-1, modName.length());
            unsigned encNum = std::atoi(numStr.c_str()); // 1-based 1..8
            encNum -= 1; // convert to 0-based // 0..7
            modIsRegistered = (1 << encNum) & var;
        }
        
        //----------------------------------
        // InstrumentModule
        std::cout << std::endl;
        std::cout << "modIsRegistered          " << modIsRegistered << std::endl;
        std::cout << "instrMod->getName()      " << instrMod->getName() << std::endl;
        std::cout << "instrMod->doesExist()    " << instrMod->doesExist() << std::endl;
        std::cout << "instrMod->isConfigured() " << instrMod->isConfigured() << std::endl;
        std::cout << "instrMod->isAlive(hwc)   " << instrMod->isAlive(hwc) << std::endl;
        std::cout << "instrMod->getBaseRsrc()  0x" << std::hex << instrMod->getBaseRsrc() << std::dec << std::endl;
        CHECK_EQUAL(instrModName,instrMod->getName());
        CHECK_EQUAL(modIsRegistered, instrMod->doesExist());
        CHECK_EQUAL(modIsRegistered, instrMod->isConfigured());
        CHECK_EQUAL(true,                instrMod->isAlive(hwc)); // Always alive in sim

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
        // InstrumentModule Eeproms
        CHECK(modEep != NULL);
        if(modEep) {
            std::cout << std::endl;
            std::cout << "modEep->getName() " << modEep->getName() << std::endl;
            std::cout << "modEep->getSize() " << modEep->getSize() << std::endl;
            CHECK_EQUAL(instrMod->getName(), modEep->getName());
            CHECK_EQUAL(8192,                modEep->getSize());
        }

        //----------------------------------
        // InstrumentModule FPGA
        std::cout << std::endl;
        std::cout << "fpgaList.size() " << fpgaList.size() << std::endl;
        CHECK_EQUAL(0, fpgaList.size());
    }
    int numModules = instrModNamesSize;
    std::cout << "numModules (before) " << numModules << std::endl;
    std::cout << "var " << var << std::endl;
    if (var != 0) {
        std::bitset<8> varBitset(var & 0xFF);
        numModules = varBitset.count();
    }
    std::cout << "numModules (after) " << numModules << std::endl;
    CHECK_EQUAL(numModules, instrMods.size());                         // Verify we have detected all expected objects
    CHECK_EQUAL(instrModNamesSize - numModules, instrModNames.size()); // Verify we have detected all expected objects

    //----------------------------------
    // I2cBus
    typedef std::vector<std::string> I2cBusNames;
    I2cBusNames i2cBusNames = {
        "IdI2c","UserI2c",
        "PogoI2c1","PogoI2c2","PogoI2c3","PogoI2c4","PogoI2c5","PogoI2c6","PogoI2c7","PogoI2c8",
    };

    std::cout << std::endl;
    std::cout << "i2cBusTable.size() " << i2cBusTable.size() << std::endl;
    CHECK_EQUAL(i2cBusNames.size(), i2cBusTable.size());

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
        CHECK_EQUAL("LbrdBus", regBus->getName(false));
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
// FIXME more work required
TEST(SYS_ReadDUTBoardInfo_WriteDUTBoardInfo)
{
    PrintTestName();

    //----------------------------------------------------------------------------
    subTestHeader("SYS.ReadDUTBoardInfo");

    BoardInfoStruct infoMain = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);
    DebugBoardInfoStruct(DUT_BOARD_MAIN, infoMain);
    CHECK_EQUAL(974,      infoMain.Prefix);
    CHECK_EQUAL(1822,     infoMain.PartNumber);
    CHECK_EQUAL(89,       infoMain.Variation);
    CHECK_EQUAL("YY",     infoMain.Revision);
    CHECK_EQUAL("654321", infoMain.SerialNumber);

    BoardInfoStruct infoAux1 = SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1);
    DebugBoardInfoStruct(DUT_BOARD_AUX1, infoAux1);
    CHECK_EQUAL(0,  infoAux1.Prefix);
    CHECK_EQUAL(0,  infoAux1.PartNumber);
    CHECK_EQUAL(0,  infoAux1.Variation);
    CHECK_EQUAL("", infoAux1.Revision);
    CHECK_EQUAL("", infoAux1.SerialNumber);

    // These silently fail Validate with no error message
    SYS.ReadDUTBoardInfo(DUT_BOARD_AUX2);
    SYS.ReadDUTBoardInfo(DUT_BOARD_AUX3);
    SYS.ReadDUTBoardInfo(DUT_BOARD_AUX4);
    SYS.ReadDUTBoardInfo(DUT_BOARD_AUX5);
    SYS.ReadDUTBoardInfo(DUT_BOARD_AUX6);
    SYS.ReadDUTBoardInfo(DUT_BOARD_AUX7);

    // FIXME add Interposer 1..8 // wait for use model.
    // FIXME add I2CBUS     0..7 // wait for use model.

    //----------------------------------------------------------------------------
    subTestHeader("SYS.WriteDUTBoardInfo");
  
    // Synopsis
    //   SYS.WriteDUTBoardInfo (IDProm, Address, Data);
    //   SYS.WriteDUTBoardInfo (IDProm, Address, Count, Data);
    //
    // Arguments                     I/O  Acceptable Values                X-Series
    // ----------------------------- ---  -------------------------------- --------
    // DUTBoardIDPromS IDProm         I   DUT_BOARD_MAIN                   X
    //                                    DUT_BOARD_AUX1                   X
    // UnsignedS& Address             I   The address to write data to     X
    // UnsignedS& Count               I   The number of bytes to write     X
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

    // Copied from /vobs/idrivers/system/system_x/unit_test/TestSystemXLibHUT.cpp
    // which tested both MAIN and AUX1. We just test MAIN.
    UnsignedS save;
    const UnsignedS address = 1; // FIXME determine appropriate addresses
    const UnsignedS simulatedData = UTL_VOID; // force it to read from driver was 14;
    DUT_BOARD_IDPROM currPROM(DUT_BOARD_MAIN);

    SYS.ReadDUTBoardInfo(currPROM, address, save, simulatedData);

    UnsignedS write_data(5);
    SYS.WriteDUTBoardInfo(currPROM, address, write_data);

    UnsignedS read_data;
    SYS.ReadDUTBoardInfo(currPROM, address, read_data, simulatedData);

    // CHECK_EQUAL(read_data, simulatedData);

    //restore previous data
    write_data = save;
    SYS.WriteDUTBoardInfo(currPROM, address, write_data);
}

//------------------------------------------------------------------------------
// FIXME more work required
TEST(SYS_ReadDUTBus_WriteDUTBus ) 
{
    PrintTestName();

    //----------------------------------------------------------------------------
    // Test constants
    const PinM ioPin("XIOPin");
    // FIXME not used PinML ioPinML(ioPin);
    const Sites savedSites = ActiveSites;

    //----------------------------------------------------------------------------
    // Debug
    // sct ReadDUTBus|grep unit_test
    // /vobs/idrivers/system/dmd_system/unit_test/dmd_systemLIB.cpp
    // /vobs/idrivers/system/system_phx/unit_test/systemPhxDutBusLIB.cpp
    // /vobs/idrivers/system/system_x/unit_test/TestSystemXLibEUT.cpp
    // /vobs/idrivers/system/system_x/unit_test/TestSystemXSysLibHUT.

    //----------------------------------------------------------------------------
    // Not supported on Xseries:
    // SYS.ConfigDUTBus(Pin, ConfigInfo);
    // SYS.ConfigDUTBus(BusType, BusInstance, ConfigInfo);

    //----------------------------------------------------------------------------
    // Chris:
    // Inside the ECBIT driver associated with the thor_driver I see:
    // SYS.WriteDUTBus(SYS_BUS_PARALLEL,...)
    // SYS.ReadDUTBus(SYS_BUS_PARALLEL,...)
    //----------------------------------------------------------------------------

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

        UnsignedS address(3); // FIXME determine appropriate addresses
        UnsignedM data;
        UnsignedM simData(UTL_VOID); // FIXME force it to call the driver

        for (SiteIter siter = savedSites.Begin(); !siter.End(); ++siter) {
            std::cout << "-- site " << *siter << std::endl;
            RunTime.SetActiveSites(*siter);

            // Read initial data
            SYS.ReadDUTBus(ioPin, address, data, simData);
            std::cout << "-- ReadDUTBus data " << data << std::endl;
      
            // Write a new value
            SYS.WriteDUTBus(ioPin, address, data);

            // Read it again and check for appropriate sim result
            SYS.ReadDUTBus(ioPin, address, data, simData);
            std::cout << "-- ReadDUTBus data " << data << std::endl;
        }
        RunTime.SetActiveSites(savedSites);
    }

    //----------------------------------------------------------------------------
    {
        subTestHeader("SYS.Read/Write DUTBus by BusType");

        //----------------------------------------------------------------------------
        // SYS.ReadDUTBus (BusType, BusInstance, Address, Data, SimulatedData);
        // Arguments                I/O Acceptable Values               X-Series
        // ------------------------ --- ------------------------------- --------
        // SYSBusTypeS BusType       I  SYS_BUS_PARALLEL                X
        //                              SYS_BUS_I2C
        //                              SYS_BUS_SPI                     X
        // UnsignedS BusInstance     I  An integer bus instance         X
        // UnsignedS Address         I  Data address                    X
        // UnsignedM Data            O  Data                            X 
        // UnsignedM SimulatedData   I  Simulated Data                  X

        UnsignedS busInstance(0);
        UnsignedS address(3); // FIXME determine appropriate addresses depends on uilb
        UnsignedS readData;
        UnsignedS writeData(6);
        UnsignedS simData(UTL_VOID); // FIXME force it to call the driver

        std::vector<SYSBusTypeS> busTypes = {SYS_BUS_PARALLEL}; // Not supported: SYS_BUS_I2C, SYS_BUS_SPI

        for(auto busType : busTypes) {
            for (SiteIter siter = savedSites.Begin(); !siter.End(); ++siter) {
                std::cout << "-- busType " << busType << " site " << *siter << std::endl;
                RunTime.SetActiveSites(*siter);

                // Read initial data
                SYS.ReadDUTBus  (busType, busInstance, address, readData, simData);
                std::cout << "-- ReadDUTBus data " << readData << std::endl;

                // Write a new value
                SYS.WriteDUTBus (busType, busInstance, address, writeData);

                // Read it again and check for appropriate sim result
                SYS.ReadDUTBus  (busType, busInstance, address, readData, simData);
                std::cout << "-- ReadDUTBus data " << readData << std::endl;
            }
        }
    }
}

TEST(GCOV){
    if(isGcov()){
        PrintTestName();
        
        idPromToString(DUT_BOARD_AUX2);
        idPromToString(DUT_BOARD_AUX3);
        idPromToString(DUT_BOARD_AUX4);
        idPromToString(DUT_BOARD_AUX5);
        idPromToString(DUT_BOARD_AUX6);
        idPromToString(DUT_BOARD_AUX7);
        
        IsEqual("int", 1, 2);
        
        isTester();
        isLearnMode();
        isHUT();
        
        setExtendedValidation(UTL_DRIVER_MANAGER::IsExtendedValidation());
        
        isNan(0);
        
        stringVar("Verbose");
        boolVar("Verbose");
        floatVar("Verbose");
        
        getGuardBand();
        
        enum testGcov {
            GCOV_EN0,
            GCOV_EN1
        };
        
        typedef EnumM1D<testGcov>  GcovM1D;
        enumColumnWidthMax(GcovM1D(1,GCOV_EN0));
        
        int numpins = pins1_2.GetNumPins();
        regRead(pins1_2, 0, 0, 0);
        regWrite(pins1_2, 0, 0, 0, 0, FloatM1D(numpins,0));
        regWrite(pins1_2, 0, 0, 0, UnsignedM1D(numpins,0));
        regWrite(pins1_2, 0, 0, 0, 0, UnsignedM1D(numpins,0));
        regWrite(pins1_2, 0, 0, 0, 0);
        regWrite(pins1_2, 0, 0, 0, 0, 0);
        CHECK_REGISTER(pins1_2,0,0,0,0);
        
        utLog(pins1_2, FloatS(0), double(0), double(1), StringS(""), "");
        utLog(pin1, FloatM(0), FloatM(0), FloatM(1), StringS(""), "");
        
        vector<int> Gcov = {1,1};
        dump(Gcov);
        dump(pins1_2, BoolM1D(numpins,1));
        dump(pins1_2, IntM1D(numpins,1));
        dump(pins1_2, UnsignedM1D(numpins,1));
        dump(pins1_2, FloatM2D(numpins,1));
        dump(pin1,  FloatM1D(1,1));
        dump(pins1_2, FloatM1D(numpins,1));
        dump(ArrayOfBasicEnumM(UTL_VOID));
        dump(pins1_2, GcovM1D(numpins,GCOV_EN0));
        dump(pin1, BoolM(true));
        dump(pin1, IntM(1));
        dump(pin1, FloatM(1));
        dump(pin1, UnsignedM(1));
        dump(pin1, TMResultM(true));
        
        checkClose(FloatM(0), FloatM(0), FloatM(1));
        checkClose(FloatS1D(1,0), FloatS1D(1,0), FloatS1D(1,1));
        checkClose(pins1_2, FloatM1D(numpins,0), FloatM1D(numpins,0), FloatM1D(numpins,1));
        checkClosePinM(pin1, FloatM1D(1,0), FloatM1D(1,0),FloatM1D(1,1));
        checkClose(pins1_2, FloatM2D(numpins,1), FloatM2D(numpins,1), FloatM2D(numpins,1));
        checkClose(pins1_2, FloatM1D(numpins,1), FloatM2D(numpins,1), FloatM1D(numpins,1));
        checkClose(0, FloatM(0), 0);
        checkClose(0, FloatS(0), 0);
        checkClose(0, FloatS1D(1,0), 0);
        checkClose(pins1_2, FloatM1D(numpins,1), FloatM1D(numpins,1), 0);
        checkClose(pin1, FloatM(0), FloatM(0), 0);
        checkClose(pin1, FloatM(0), FloatM(0), FloatM(0));
        checkClose(pins1_2, 0, FloatM1D(numpins,1), 0);
        checkClose(pins1_2, 0, FloatM(0), 0);
        checkClose(pin1, 0, FloatM(0), 0);
        checkClose(pins1_2, FloatM1D(numpins,1), FloatM2D(numpins,1), 0);
        checkClose(pins1_2, FloatM2D(numpins,1), FloatM2D(numpins,1), 0);
        checkClose(pins1_2, 0, FloatM2D(numpins,1), 0);
        checkClosePinM(pin1, FloatM1D(1,1), FloatM1D(1,1), 0);
        checkClosePinM(pin1, 0, FloatM1D(1,1), FloatM1D(1,1));
        checkClosePinM(pin1, 0, FloatM1D(1,1), 0);
        
        checkEqual(pins1_2, BoolM1D(numpins,true), BoolM1D(numpins,true));
        checkEqual(UnsignedM(1), UnsignedM(1));
        checkEqual(pins1_2, IntM1D(numpins,1), IntM1D(numpins,1));
        checkEqual(pins1_2, UnsignedM2D(numpins,2,1), UnsignedM2D(numpins,2,1));
        checkEqual(IntM(1), IntM(1));
        checkEqual(FloatM(1), FloatM(1));
        checkEqual(pins1_2, GcovM1D(numpins,GCOV_EN0), GcovM1D(numpins,GCOV_EN0));
        checkEqual(pins1_2, StringM1D(numpins,""), StringM1D(numpins,""));
        checkEqual(pins1_2, 0, UnsignedM(0));
        checkEqual(pins1_2, 0, IntM1D(numpins,1));
        checkEqual(pins1_2, TM_RESULT(true), TMResultM1D(numpins,TM_RESULT(true)));
        checkEqual(pins1_2, StringM(""), StringM1D(numpins,""));
        checkEqual(pin1, StringM(""), StringM(""));
        set<string> expectedSet;
        checkEqual(expectedSet, StringS1D(2,""));
        checkEqual(StringS(""), StringS(""));
        checkGreater(FloatM(1), FloatM(0));
        checkLess(FloatM(0), FloatM(1));
        checkGreaterOrEqual(FloatM(1), FloatM(1));
        checkLessOrEqual(FloatM(1), FloatM(1));
    }
}
