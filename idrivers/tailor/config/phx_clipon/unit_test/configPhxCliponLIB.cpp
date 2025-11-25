#include "unit_test/LtxUtso.h"
#include "cap/area/CapArea.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegMirror.h" // print SimRegtable structure
#include "tailor/config/infrastructure/TailorInstrument.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"

using namespace LTXC;

namespace {
    const int numInstrs = 3;

    bool isSim() {
        static bool isSim(Core::TesterBusIf().isSimMode());
        return isSim;
    }
}

TEST(configPhxCliponDisplay)
{
  std::cout << "Running Clipon Instruments Display test...\n\n"
            << "Display======================================================" << std::endl;

  Core::HWContext hwc;
  Core::Resource allRsrcs("AllSystemResources");

  Core::ResourceManager::Reference().displayConfig(std::cout, Core::ConfigDisplay::Extra);
  Core::TesterBusIf().displayConfig(std::cout, Core::ConfigDisplay::Extra);
  Core::TesterBus::InstrumentTable::getInstrumentTable().displayConfig(std::cout, Core::ConfigDisplay::Extra);
  std::cout << " SlotMask=" << Core::TesterBus::InstrumentTable::getInstrumentTable().getAllSlots()
            << "\n\n\nIters======================================================\n"
            << " Iter by Type:" << std::endl;
  for (Core::InstrTypeRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
    const Core::InstrumentTypeInfo &tInfo(rItr.getInstrTypeInfo());
    std::cout << "  IType:  " << tInfo.getTypeName() << "\n   Rsrc=" << tInfo.getInstrRsrcId() << std::endl;
  }

  std::cout << "\n Iter by Item:" << std::endl;
  for (Core::InstrItemRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
    const Core::InstrumentInfo &iInfo(rItr.getInstrInfo());
    std::cout << "  Item:  " << iInfo << "\n   Rsrc=" << iInfo.getRsrcId() << std::endl;
  }

  std::cout << "\n Iter by Slot:" << std::endl;
  for (Core::SlotRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
    const Core::InstrumentInfo &iInfo(rItr.getInstrInfo());
    std::cout<<"  Slot: " << rItr.getSlotId() << " " << iInfo << std::endl;
  }

  std::cout << "\n Iter by SegBus:" << std::endl;
  for (Core::SegmentRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
    std::cout<<"  SegBus: " << rItr.getRegisterBus().getName() << " " << *rItr << std::endl;
  }

  std::cout << "\n******* Instrument displayConfig:" << std::endl;
  for (Core::SlotRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
    Core::HWContext::ResourcePusher push(hwc, *rItr);
    const Core::Instrument &inst(rItr.getInstrument());
    std::cout << "\n  Slot: " << rItr.getSlotId() << " " << inst << std::endl;
    inst.displayConfig(hwc, std::cout, (Core::ConfigDisplay::Flags)0xffff, "  ");
  }

  std::cout << "\n******* RegBus by type display:" << std::endl;
  for (Core::InstrTypeRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
    const Core::InstrumentTypeInfo &tInfo(rItr.getInstrTypeInfo());
    const Core::Instrument &inst(Core::SlotRsrcIter(*rItr).getInstrument());
    const Core::InstrumentBusSM::RegBusTable &rbTbl(inst.getBus().getRegBuses());
    std::cout << "\n  IType:  " << tInfo.getFactoryName()
              << ", num RegBus's= " << rbTbl.size() << std::endl;
    for (unsigned int i(0); i<rbTbl.size(); ++i) {
      Phoenix::CpiRegMirror *simBus(dynamic_cast<Phoenix::CpiRegMirror*>(rbTbl[i]));
      if (simBus) simBus->displaySimTable(std::cout);
      else rbTbl[i]->getRegisterTable().displayTable(std::cout, true, "    ");
    }
  }

  // no event capability
  std::cout << "\n******* Event Capability display:" << std::endl;
  Cosmos::CapArea::rootArea("")->setS("TesterBus.Event.Capability.Display", ""); // rootArea("") to force get current local cap worker
}

TEST(configPhxClipon)
{
  if (!isSim())
    return;

  std::cout << "Running Clipon Instruments test..." << std::endl;

  Core::HWContext hwc;
  bool rsrcValid;
  int instrTypeId = -1;

  // Constants common to all SDU Instruments
  const std::string parentName ("LTXC");
  const std::string THmoduleName ("TopHatID");

  const int rsrcAlloc(16); // Min resource allocation limit for a Tailor instrument.
  const int rsrcSize(1); // Min default resource limit for a Tailor instrument.
  const int histStorageSpace = 2097152;

  // const std::string pogoId(""); // FIXME When is Instrument::insertPogoMap called?

  const bool hwAccessOk = false;
  const std::string stateString("Configured");

  // Slot specific values
  struct SlotValues {
    int slot;
    std::string slotStr;
    std::string indexName;
    std::string instName;
    std::string partNum;
    std::string variation;   // Equivalent to FlashHeader.version
    std::string fullRev;     // derived from (version.revision)
    std::string revision;    // Equivalent to FlashHeader.revision
    std::string serialNum;   // Optional field in user_config
    // comment, uniqueId not tested.
  } slotVals[numInstrs] =
    //                                                                           serialNum
    //                                                                 full          ^    
    // slot slotStr    indexName      instName      partNum     var    rev    rev    ^    
    // ---- -------   -------------  -----------   ----------  ----  -------  ---   -^-   
      {{  4, "Slot4",  "IMA0_Slot4", "PHX_CLIPON", "979-1641", "00", "00.BB", "BB", "0" },
       {  5, "Slot5",  "IMA0_Slot5", "PHX_CLIPON", "969-1641", "01", "01.CC", "CC", "0" },
       { 47,"Slot47", "IMA1_Slot15", "PHX_CLIPON", "974-1641", "03", "03.AC", "AC", "0" }};

  // Test all SDU Instruments
  Core::Resource AllCliponRsrc("PHX_CLIPON", &rsrcValid);
  CHECK_EQUAL(true, rsrcValid);
  CHECK_EQUAL(rsrcSize * numInstrs, AllCliponRsrc.getArraySize()); 

  std::set<int> instrItemIdSet;
  // Test the individual SDU Instruments
  for (int i=0; i<numInstrs; ++i) {
    // Acquire the objects for testing
    Core::Resource rsrc(slotVals[i].slotStr, &rsrcValid);
    CHECK(rsrcValid);
    CHECK_EQUAL(rsrcSize, rsrc.getArraySize());

    Core::SlotRsrcIter rItr(rsrc);
    CHECK(!rItr.atEnd());
    Core::HWContext::ResourcePusher stuffRsrc(hwc,*rItr);

    Core::Instrument &inst(rItr.getInstrument());

    const Core::InstrumentInfo     &instrInfo    = inst.getInstrInfo();
    const Core::Eeprom             &calStorage   = inst.getCalStorage();
    const Core::IdEeprom           &idEeprom     = inst.getIdEeprom();
    Core::InstrumentHistory        &instrHist    = inst.getInstrHistory();
    const Core::InstrumentBusSM    &bus          = inst.getBus();
    Core::InstrumentModule         &THmodule     = inst.getModule(THmoduleName);

    // const Core::ResourceItem       &resourceItem = inst.getResourceItem(pogoId); // FIXME Instrument::insertPogoMap has not been called

    const Core::InstrumentId       &instrumentId = instrInfo.getId();
    const Core::InstrumentTypeInfo &typeInfo     = instrInfo.getTypeInfo();
    const Core::ResourceId         &rsrcIdInfo   = instrInfo.getRsrcId();

    const Core::InstrumentHistory::HistoryList &histList = instrHist.getHistory(hwc);

    // Check values common to all instruments
    CHECK_EQUAL(4, inst.listModules().size());
    CHECK_EQUAL(slotVals[i].instName, inst.getName());
    std::string const fullName("LTXC_"+slotVals[i].instName);
    CHECK_EQUAL(fullName,    inst.getFactoryName());
    CHECK_EQUAL(stateString, inst.getStateString(hwAccessOk));
    CHECK_EQUAL(rsrcAlloc,   inst.getResourceSpaceSize());
    // CHECK_EQUAL(pogoId,            inst.getPogoId(resourceItem)); // FIXME Instrument::insertPogoMap has not been called

    CHECK_EQUAL(fullName, instrInfo.getName());
    if (instrTypeId == -1)
      instrTypeId = instrInfo.getInstrTypeId();
    else
      CHECK_EQUAL(instrTypeId, instrInfo.getInstrTypeId());

    CHECK_EQUAL(inst.getBaseRsrc(), instrInfo.getBaseRsrc());

    // No test for IdEeprom, other than it exists.
    //  It only contains 1 method Id extraction which must work for instrument existence on the system.
    unsigned int histSize;
    instrHist.remainingSpace(hwc, &histSize);
    CHECK_EQUAL(histStorageSpace, histSize);

    CHECK_EQUAL(true,              bus.isAlive(hwc));

    std::cout<<"************\n Modules:";
    for(int k(0); k < inst.listModules().size(); ++k)
        std::cout<<" ["<<k<<"]:"<<inst.listModules()[k]->getName();
    std::cout<<std::endl;

    std::cout<<" Eeproms:";
    for(int k(0); k < inst.getEeproms().size(); ++k)
        std::cout<<" ["<<k<<"]:"<<inst.getEeproms()[k]->getName();
    std::cout<<std::endl;

    std::cout<<" RegBus:";
    for(int k(0); k < bus.getRegBuses().size(); ++k)
        std::cout<<" ["<<k<<"]:"<<bus.getRegBuses()[k]->getName(false);
    std::cout<<std::endl;

    std::cout<<" I2c:";
    for(int k(0); k < bus.getI2cBuses().size(); ++k)
        std::cout<<" ["<<k<<"]:"<<bus.getI2cBuses()[k]->name();
    std::cout<<std::endl;

    std::cout<<" JTag:";
    for(int k(0); k < bus.getJTagPorts().size(); ++k)
        std::cout<<" ["<<k<<"]:"<<bus.getJTagPorts()[k]->name();
    std::cout<<std::endl;
 
    std::cout<<" Usb:";
    for(int k(0); k < bus.getUsbPorts().size(); ++k)
        std::cout<<" ["<<k<<"]:"<<bus.getUsbPorts()[k]->getName();
    std::cout<<std::endl;

    std::cout<<" Spi:";
    for(int k(0); k < bus.getSpiDebugAccess().size(); ++k)
        std::cout<<" ["<<k<<"]:"<<bus.getSpiDebugAccess()[k]->name();
    std::cout<<std::endl;
    
    int j(0); // Test Modules
    const char *modNames[] = { "CPIn", "Tuxedo", "PHX_CLIPON", "TopHatID", 0 };
    for (const char **nptr(&modNames[0]); *nptr != 0; ++nptr, ++j) 
      if (j < inst.listModules().size())
        CHECK_EQUAL(*nptr, inst.listModules()[j]->getName());
    CHECK_EQUAL(j, inst.listModules().size());

    j = 0; // Test Eeproms
    const char *eepromNames[] = { "InstId-Spare", "InstId-Scratch", "Data-Scratch", "PlxConfig", "Plx-Spare", 
                                  "UsbConfig", "Usb-Spare", "PHX_CLIPON-Scratch", "PHX_CLIPON-Spare", 0 };
    for (const char **nptr(&eepromNames[0]); *nptr != 0; ++nptr, ++j) 
      if (j < inst.getEeproms().size())
        CHECK_EQUAL(*nptr, inst.getEeproms()[j]->getName());
    CHECK_EQUAL(j, inst.getEeproms().size());

    j = 0; // Test registerBus entries.
    const char *regBusNames[] = { "Seg0", "Seg1", "Seg2", "CpiCfgBus", "Plx8604", 
                                  "UsbCfgBus", "UsbHciBus", "UsbMsiBus", 0 };
    for (const char **nptr(&regBusNames[0]); *nptr != 0; ++nptr, ++j) 
      if (j < bus.getRegBuses().size())
        CHECK_EQUAL(*nptr, bus.getRegBuses()[j]->getName(false));
    CHECK_EQUAL(j, bus.getRegBuses().size());

    j = 0; // Test I2C Bus entries.
    const char *i2cNames[] = { "CpiId", "CpiB1", "CpiB2", "TopHat_I2c", 0 };
    for (const char **nptr(&i2cNames[0]); *nptr != 0; ++nptr, ++j) 
      if (j < bus.getI2cBuses().size())
        CHECK_EQUAL(*nptr, bus.getI2cBuses()[j]->name());
    CHECK_EQUAL(j, bus.getI2cBuses().size());

    j = 0; // Test JTagPort entries.
    const char *jtagNames[] = { "JTag1_0", "JTag1_1", "JTag2_0", "JTag2_1", 0 };
    for (const char **nptr(&jtagNames[0]); *nptr != 0; ++nptr, ++j) 
        if (j < bus.getJTagPorts().size())
        CHECK_EQUAL(*nptr, bus.getJTagPorts()[j]->name());
    CHECK_EQUAL(j, bus.getJTagPorts().size());

    j = 0; // Test UsbPort entries.
    const char *usbNames[] = { "TailorUsb", "UsbP2_NC", 0 };
    for (const char **nptr(&usbNames[0]); *nptr != 0; ++nptr, ++j) 
        if (j < bus.getUsbPorts().size())
        CHECK_EQUAL(*nptr, bus.getUsbPorts()[j]->getName());
    CHECK_EQUAL(j, bus.getUsbPorts().size());

    j = 0; // Test Spi entries.
    const char *spiNames[] = { "Spi1", "Spi2", "TopHat_Spi0", "TopHat_Spi1", 0 };
    for (const char **nptr(&spiNames[0]); *nptr != 0; ++nptr, ++j) 
        if (j < bus.getSpiDebugAccess().size())
        CHECK_EQUAL(*nptr, bus.getSpiDebugAccess()[j]->name());
    CHECK_EQUAL(j, bus.getSpiDebugAccess().size());

    CHECK_EQUAL(THmoduleName,      THmodule.getName());
    std::string eepName;
    THmodule.findEeprom("", &eepName);
    CHECK_EQUAL("Id", eepName);
    CHECK_EQUAL(parentName,        instrumentId.parentName());
    CHECK_EQUAL(slotVals[i].instName, instrumentId.getName());
    CHECK_EQUAL(fullName,          instrumentId.getFullName());
    CHECK_EQUAL(slotVals[i].instName, instrumentId.partName());

    CHECK_EQUAL(0,                 histList.size());

    Core::FpgaList fpgas; // Verify all expected FPGAs are available and programmable.
    const char *expFpgas[] = { "CPIn", "ClipOn", 0 };
    inst.gatherFpgas(hwc, fpgas, "*");
    for(const char **nptr(&expFpgas[0]); *nptr != 0; ++nptr) {
      Core::Fpga *fpga(0);
      for(Core::FpgaList::iterator itr(fpgas.begin()); itr != fpgas.end(); ++itr) 
        if ((*itr)->getName() == *nptr) {
          fpga = *itr;
          fpgas.erase(itr); // Elimnate from list so we can check for duplicates.
          break;
        }
      if (!fpga)
        CHECK_EQUAL(*nptr, "FPGA NOT FOUND"); // Test that will always fail.
      else {
        const Core::JTagDevice *jDev = fpga->jTagDevice();
        if (jDev != NULL) {
          CHECK_EQUAL(true, jDev->isValid());  // Always true in sim if valid object.
          CHECK_EQUAL(true, jDev->isProgrammed());
        }
        else
          CHECK_EQUAL(*nptr, "Has No JTagDevice for Programming");  // Test that will always fail.
      }
    }
    CHECK_EQUAL(0, fpgas.size()); // Verify we have detected all expected FPGA's.

    // Check slot specific values
    CHECK_EQUAL(slotVals[i].slot,         rItr.getSlotId());

    // Make sure the instrument id is unique for each installed board (no need to compare with slotVals[i].instrItemId);
    CHECK(instrItemIdSet.find(instrInfo.getInstrItemId()) == instrItemIdSet.end());
    instrItemIdSet.insert(instrInfo.getInstrItemId());
    CHECK_EQUAL(slotVals[i].indexName,    instrInfo.getIndexName());
    CHECK_EQUAL(slotVals[i].instName+':'+slotVals[i].indexName, instrInfo.getPathName());
    CHECK_EQUAL(slotVals[i].slot,         instrInfo.getSlotId());
    CHECK_EQUAL(slotVals[i].fullRev,      instrInfo.getVRev());

    CHECK_EQUAL(slotVals[i].variation,    instrumentId.variationId());
    CHECK_EQUAL(slotVals[i].revision,     instrumentId.revisionId());
    CHECK_EQUAL(slotVals[i].fullRev,      instrumentId.getFullVRev());
    CHECK_EQUAL(slotVals[i].partNum,      instrumentId.partNum());
    CHECK_EQUAL(slotVals[i].serialNum,    instrumentId.serialNum());

    ++rItr;
    CHECK(rItr.atEnd());
  }
}

#include <typeinfo>
namespace {
    void dispItf(Tailor::TailorHwInterface &tItf) {
        std::cout<<"************\n Self   :"<<&tItf<<" == "<<typeid(tItf).name()
                 <<"\n Layered:"<<&tItf.getLayeredInterface()<<" == "<<typeid(tItf.getLayeredInterface()).name()
                 <<"\n Parent :"<<&tItf.getParentInterface()<<" == "<<typeid(tItf.getParentInterface()).name()
                 <<std::endl;
        std::cout<<" I2c:";
        for(int k(0); k < tItf.numI2cBuses(); ++k)
            std::cout<<" ["<<k<<"]:"<<tItf.getI2cBus(k).name();
        std::cout<<std::endl;

        std::cout<<" JTag:";
        for(int k(0); k < tItf.numJTagPorts(); ++k)
            std::cout<<" ["<<k<<"]:"<<tItf.getJTagPort(k).name();
        std::cout<<std::endl;
 
        std::cout<<" Usb:";
        for(int k(0); k < tItf.numUsbPorts(); ++k)
            std::cout<<" ["<<k<<"]:"<<tItf.getUsbPort(k).getName();
        std::cout<<std::endl;

        std::cout<<" Spi:";
        for(int k(0); k < tItf.numSpiBuses(); ++k)
            std::cout<<" ["<<k<<"]:"<<tItf.getSpiBus(k).name();
        std::cout<<std::endl;
    }
}

TEST(configPhxTuxedoHwInterface)
{
    std::cout << "Running Clipon HwInterface tests..." << std::endl;

    Core::HWContext hwc;
    bool rsrcValid;

    // Test all ClipOn Instruments
    Core::Resource AllCliponRsrc("PHX_CLIPON", &rsrcValid);
    CHECK_EQUAL(true, rsrcValid);
    for(Core::SlotRsrcIter sItr(AllCliponRsrc); !sItr.atEnd(); ++sItr) {

        Tailor::TailorInstrument *tailorInstr(dynamic_cast<Tailor::TailorInstrument*>(&sItr.getInstrument()));
        CHECK(tailorInstr);
        if (!tailorInstr) continue;

        // Since we are Clipon the TailorHwInterface should be the level1 interface to the TopHat.
        Tailor::TailorHwInterface &cliponItf(tailorInstr->getTailorHwInterface());
        Tailor::TailorHwInterface &tophatItf(cliponItf.getLayeredInterface());

        CHECK(&tophatItf != &cliponItf);
        CHECK(&tophatItf == &cliponItf.getLayeredInterface());
        CHECK(&cliponItf == &cliponItf.getParentInterface());
        CHECK(&tophatItf == &tophatItf.getLayeredInterface());

        //*************************************************************
        std::cout<<"\n****ClipOnItf\n:";
        CHECK_EQUAL(cliponItf.getRegisterBus().getName(false), "Seg1");

        dispItf(cliponItf);

        int j(0); // Test I2C Bus entries.
        const char *ci2cNames[] = { "CpiB1", "CpiB2", 0 };
        for (const char **nptr(&ci2cNames[0]); *nptr != 0; ++nptr, ++j) 
            if (j < cliponItf.numI2cBuses())
                CHECK_EQUAL(*nptr, cliponItf.getI2cBus(j).name());
        CHECK_EQUAL(j, cliponItf.numI2cBuses());

        j = 0; // Test JTagPort entries.
        const char *cjtagNames[] = { "JTag1_1", "JTag2_0", "JTag2_1", 0 };
        for (const char **nptr(&cjtagNames[0]); *nptr != 0; ++nptr, ++j) 
            if (j < cliponItf.numJTagPorts())
                CHECK_EQUAL(*nptr, cliponItf.getJTagPort(j).name());
        CHECK_EQUAL(j, cliponItf.numJTagPorts());

        j = 0; // Test UsbPort entries.
        const char *cusbNames[] = { "TailorUsb", 0 };
        for (const char **nptr(&cusbNames[0]); *nptr != 0; ++nptr, ++j) 
            if (j < cliponItf.numUsbPorts())
                CHECK_EQUAL(*nptr, cliponItf.getUsbPort(j).getName());
        CHECK_EQUAL(j, cliponItf.numUsbPorts());

        j = 0; // Test Spi entries.
        const char *cspiNames[] = { "Spi1", "Spi2", 0 };
        for (const char **nptr(&cspiNames[0]); *nptr != 0; ++nptr, ++j) 
            if (j < cliponItf.numSpiBuses())
                CHECK_EQUAL(*nptr, cliponItf.getSpiBus(j).name());
        CHECK_EQUAL(j, cliponItf.numSpiBuses());
        
        // Power monitor internal to Tuxedo are tested in configPhxTuxedoEUT
        CHECK_CLOSE((isSim()) ? 0.0 : 24.0, cliponItf.adcPowerMeas(hwc, "P24V0_BT_MON"), 24.0 * 0.2);
        CHECK_CLOSE((isSim()) ? 0.0 :  9.6, cliponItf.adcPowerMeas(hwc, "P9V6_BT_MON" ),  9.6 * 0.2);

        //*************************************************************
        std::cout<<"\n****TopHatItf\n:";
        CHECK_EQUAL(tophatItf.getRegisterBus().getName(false), "Seg1");

        dispItf(tophatItf);

        j = 0; // Test I2C Bus entries.
        const char *ti2cNames[] = { "CpiB2", "TopHat_I2c", 0 };
        for (const char **nptr(&ti2cNames[0]); *nptr != 0; ++nptr, ++j) 
            if (j < tophatItf.numI2cBuses())
                CHECK_EQUAL(*nptr, tophatItf.getI2cBus(j).name());
        CHECK_EQUAL(j, tophatItf.numI2cBuses());

        j = 0; // Test JTagPort entries.
        const char *tjtagNames[] = { "JTag2_0", "JTag2_1", 0 };
        for (const char **nptr(&tjtagNames[0]); *nptr != 0; ++nptr, ++j) 
            if (j < tophatItf.numJTagPorts())
                CHECK_EQUAL(*nptr, tophatItf.getJTagPort(j).name());
        CHECK_EQUAL(j, tophatItf.numJTagPorts());

        j = 0; // Test UsbPort entries.
        const char *tusbNames[] = { "TailorUsb", 0 };
        for (const char **nptr(&tusbNames[0]); *nptr != 0; ++nptr, ++j) 
            if (j < tophatItf.numUsbPorts())
                CHECK_EQUAL(*nptr, tophatItf.getUsbPort(j).getName());
        CHECK_EQUAL(j, tophatItf.numUsbPorts());

        j = 0; // Test Spi entries.
        const char *tspiNames[] = { "TopHat_Spi0", "TopHat_Spi1", 0 };
        for (const char **nptr(&tspiNames[0]); *nptr != 0; ++nptr, ++j) 
            if (j < tophatItf.numSpiBuses())
                CHECK_EQUAL(*nptr, tophatItf.getSpiBus(j).name());
        CHECK_EQUAL(j, tophatItf.numSpiBuses());
        
        // Power monitor internal to Tuxedo are tested in configPhxTuxedoEUT
        CHECK_CLOSE((isSim()) ? 0.0 : 24.0, tophatItf.adcPowerMeas(hwc, "P24V0_BT_MON"), 24.0 * 0.2);
        CHECK_CLOSE((isSim()) ? 0.0 :  9.6, tophatItf.adcPowerMeas(hwc, "P9V6_BT_MON" ),  9.6 * 0.2);
    }
}
