#include "unit_test/LtxUtso.h"
#include "cap/area/CapArea.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegMirror.h" // print SimRegtable structure
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "instrument_generic/generic/IdEeprom.h"
#include "instrument_generic/i2c/I2cBus.h"
#include "instrument_generic/usb/USB_Port.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"

using namespace LTXC;

namespace {
  const int numInstrs = 2;

  bool isSim() {
    static bool isSim(Core::TesterBusIf().isSimMode());
    return isSim;
  }
}

TEST(configPhxPsm5Display)
{
  std::cout << "Running Psm5 Instruments Display test...\n\n"
            << "Display======================================================" << std::endl;

  Core::HWContext hwc;
  Core::Resource allRsrcs("AllSystemResources");
  Core::Resource psm5Rsrc("PHX_PSM5");
  Core::Resource psmDisc ("PSM_Disconnect");
  Core::Resource psmAttn ("PSM_Attenuate");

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
    Core::Resource srsrc(*rItr);
    Core::Resource disc(srsrc);
    Core::Resource attn(srsrc);
    attn &= psmAttn;
    disc &= psmDisc;
    if (disc.any() || attn.any()) {
        std::cout                <<"     Slot Rsrcs     == " << srsrc << std::endl;
        if (disc.any()) std::cout<<"     PSM_Disconnect == " << disc << std::endl;
        if (attn.any()) std::cout<<"     PSM_Attenuate  == " << attn << std::endl;
    }
  }

  std::cout << "\n******* Instrument displayConfig:" << std::endl;
  for (Core::SlotRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
    Core::HWContext::ResourcePusher push(hwc, *rItr);
    const Core::Instrument &inst(rItr.getInstrument());
    std::cout << "\n  Slot: " << rItr.getSlotId() << " " << inst << std::endl;
    inst.displayConfig(hwc, std::cout, (Core::ConfigDisplay::Flags)0xffff, "  ");
  }

  /*std::cout << "\n******* RegBus by type display:" << std::endl;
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
  */

  // no event capability
  std::cout << "\n******* Event Capability display:" << std::endl;
  Cosmos::CapArea::rootArea("")->setS("TesterBus.Event.Capability.Display", ""); // rootArea("") to force get current local cap worker
}

TEST(configPhxPsm5)
{
  if (!isSim())
    return;

  std::cout << "Running Psm5 Instruments test..." << std::endl;

  Core::HWContext hwc;
  bool rsrcValid;
  int instrTypeId = -1;

  // Constants common to all SDU Instruments
  const std::string parentName ("LTXC");
  const std::string BTmoduleName ("PHX_CLIPON");
  const std::string THmoduleName ("Tuxedo");

  const int rsrcAlloc(16); // Min resource allocation size for a tailor instrument.
  const int rsrcSize(1); // PSM5 active resource size per instrument.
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
    //                                                                          serialNum
    //                                                                full          ^    
    // slot  slotStr    indexName      instName    partNum     var    rev    rev    ^    
    // ----  --------  -------------  ----------  ----------  ----  -------  ---   -^-   
      {{ 1, "Slot1", "IMA0_Slot1", "PHX_PSM5", "974-1799", "00", "00.BB", "BB", "0" },
       { 33, "Slot33", "IMA1_Slot1", "PHX_PSM5", "974-1799", "00", "00.AC", "AC", "0" }};


  // Test all SDU Instruments
  Core::Resource AllPsm5Rsrc("PHX_PSM5", &rsrcValid);
  CHECK_EQUAL(true, rsrcValid);
  CHECK_EQUAL(rsrcSize * numInstrs, AllPsm5Rsrc.getArraySize()); 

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
    Core::InstrumentModule         &BTmodule     = inst.getModule(BTmoduleName);
    Core::InstrumentModule         &THmodule     = inst.getModule(THmoduleName);

    // const Core::ResourceItem       &resourceItem = inst.getResourceItem(pogoId); // FIXME Instrument::insertPogoMap has not been called

    const Core::InstrumentId       &instrumentId = instrInfo.getId();
    const Core::InstrumentTypeInfo &typeInfo     = instrInfo.getTypeInfo();
    const Core::ResourceId         &rsrcIdInfo   = instrInfo.getRsrcId();

    const Core::InstrumentHistory::HistoryList &histList = instrHist.getHistory(hwc);

    // Check values common to all instruments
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
    CHECK_EQUAL(inst.getBaseRsrc(), BTmodule.getBaseRsrc());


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

    Core::FpgaList flist; // Verify all expected FPGAs are available and programmable.
    inst.gatherFpgas(hwc, flist, "*");
    std::cout<<" Fpgas:";
    for(int k(0); k < flist.size(); ++k)
        std::cout<<" ["<<k<<"]:"<<flist[k]->getName();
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
    
    // ** Test the objects the PSM5 has added.
    int j(0); // Test Modules
    const char *modNames[] = { "CPIn", "Tuxedo", "PHX_CLIPON", "PHX_PSM5", 0 };
    for (const char **nptr(&modNames[0]); *nptr != 0; ++nptr, ++j) 
      if (j < inst.listModules().size())
        CHECK_EQUAL(*nptr, inst.listModules()[j]->getName());
    CHECK_EQUAL(j, inst.listModules().size());

    j = 0; // Test registerBus entries.
    const char *regBusNames[] = { "Seg0", "Seg1", "Seg2", "CpiCfgBus", "Plx8604", 
                                  "UsbCfgBus", "UsbHciBus", "UsbMsiBus", 0 };
    for (const char **nptr(&regBusNames[0]); *nptr != 0; ++nptr, ++j) 
      if (j < bus.getRegBuses().size())
        CHECK_EQUAL(*nptr, bus.getRegBuses()[j]->getName(false));
    CHECK_EQUAL(j, bus.getRegBuses().size());

    j = 0; // Test JTagPort entries.
    const char *jtagNames[] = { "JTag1_0", "JTag1_1", "JTag2_0", "JTag2_1", 0 };
    for (const char **nptr(&jtagNames[0]); *nptr != 0; ++nptr, ++j) 
        if (j < bus.getJTagPorts().size())
        CHECK_EQUAL(*nptr, bus.getJTagPorts()[j]->name());
    CHECK_EQUAL(j, bus.getJTagPorts().size());

    j = 0; // Test Spi entries.
    const char *spiNames[] = { "Spi1", "Spi2", "TopHat_Spi0", "TopHat_Spi1", 0 };
    for (const char **nptr(&spiNames[0]); *nptr != 0; ++nptr, ++j) 
        if (j < bus.getSpiDebugAccess().size())
        CHECK_EQUAL(*nptr, bus.getSpiDebugAccess()[j]->name());
    CHECK_EQUAL(j, bus.getSpiDebugAccess().size());

    CHECK_EQUAL(true,              BTmodule.validId(hwc));
    CHECK_EQUAL(true,              BTmodule.isAlive(hwc));
    CHECK_EQUAL(BTmoduleName,      BTmodule.getName());
    CHECK_EQUAL(THmoduleName,      THmodule.getName());
    std::string eepName;
    BTmodule.findEeprom("", &eepName);
    CHECK_EQUAL("Id", eepName);
    THmodule.findEeprom("", &eepName);
    CHECK_EQUAL("Id", eepName);
    CHECK_EQUAL(parentName,        instrumentId.parentName());
    CHECK_EQUAL(slotVals[i].instName, instrumentId.getName());
    CHECK_EQUAL(fullName,          instrumentId.getFullName());
    CHECK_EQUAL(slotVals[i].instName, instrumentId.partName());

    CHECK_EQUAL(0,                 histList.size());

    Core::FpgaList fpgas; // Verify all expected FPGAs are available and programmable.
    const char *expFpgas[] = { "CPIn", "ClipOn", 0};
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
