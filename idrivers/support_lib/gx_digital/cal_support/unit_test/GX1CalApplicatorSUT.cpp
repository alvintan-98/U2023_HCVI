/*************************************************************************\    
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "support_lib/gx_digital/cal_support/GXModesCache.h" // 1st include to assure can compile standalone.
#include "unit_test_plus_plus/Test.h"
#include "unit_test_plus_plus/TestList.h"
#include "unit_test_plus_plus/TestSuite.h"
#include "unit_test_plus_plus/TestMacros.h"
#include "unit_test_plus_plus/CheckMacros.h"
#include "unit_test/UTL_UnitTestSutMacros.h"
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"	// registers
#include <vector>
#include <string>
#include "cosmlib/string_util/EnvAccess.h"
#include "testerbus/resource/RsrcItemIter.h"
//#include <Unison.h>

using namespace LTXC;
using namespace LTXC::PHX_GX1;
using namespace LTXC::PHX_GX1::SEG1;

namespace {
  bool Presetup()
  {
    Cosmos::EnvAccess::putStr("1", "GXMODESCACHE_BOUNDS_CHECK");
    return true;
  }
}
TEST(ModeCache) {
          Core::HWContext hwc;
          Core::Resource rsrc("GX1");
          Core::HWContext::ResourcePusher push(hwc, rsrc);
          GXModesCache *modeCache(GXModesCache::instance());
          CHECK(modeCache != 0);
          Core::Register &reg(hwc.getRegister());
          Core::Resource rsrc0("Slot11.DP_0");
          unsigned int tgcalDat0(0);
          unsigned int tgdrvDat0(0);
          reg.setResource(rsrc0);
          tgcalDat0 = reg.read(PE::TGCAL_DAT0);
          tgdrvDat0 = reg.read(STG::TG_DRVDAT_T0);
          CHECK(tgcalDat0 == 219); // Initial value based on CAL file for HS mode is 219
          CHECK(tgdrvDat0 == 3);
          int rsrc0Num(rsrc0.getFirstResourceItem().getRsrcNum());
          Core::Resource rsrc64("Slot11.DP_64");
          int rsrc64Num(rsrc64.getFirstResourceItem().getRsrcNum());
          Core::Resource rsrc128("Slot11.DP_128");
          int rsrc128Num(rsrc128.getFirstResourceItem().getRsrcNum());
          Core::Resource rsrc160("Slot11.DP_160");
          int rsrc160Num(rsrc160.getFirstResourceItem().getRsrcNum());
          Core::Resource rsrc1("Slot11.DP_1");
          int rsrc1Num(rsrc1.getFirstResourceItem().getRsrcNum());
          Core::Resource rsrc64128(rsrc64);
          rsrc64128 += rsrc128;
          Core::Resource rsrc164128(rsrc64128);
          Core::Resource rsrc0160(rsrc0);
          rsrc0160 += rsrc160;
          Core::Resource rsrc6("Slot11.DP_6"), rsrc9("Slot11.DP_9");

          Core::Resource evenResources(rsrc0), divSixResources(rsrc6), oddResources(rsrc1), divNineResources(rsrc9), TwentyTo60Resources;
          int divSixResourcesNum(1), divNineResourcesNum(1);
          for (Core::RsrcItemIter resIter(rsrc); !resIter.atEnd(); ++resIter) {
            if ((resIter.getInstrRelativeId() % 2) == 0) {
              evenResources += *resIter;
              if ((resIter.getInstrRelativeId() % 6) == 0) {
                divSixResources += *resIter;
                 ++divSixResourcesNum;
              }
            }
            else {
              oddResources += *resIter;
              if ((resIter.getInstrRelativeId() % 9) == 0) {
                 divNineResources += *resIter;
                 ++divNineResourcesNum;
              }
            }
            if ((resIter.getInstrRelativeId() > 20) && (resIter.getInstrRelativeId() < 60))
              TwentyTo60Resources += *resIter;
          }
          Cosmos::BitMask PowerModeMSB, PowerModeLSB, LevelsModeMSB, LevelsModeLSB; 
          Cosmos::BitMask savedModeMSB, savedModeLSB, savedLevelsMSB, savedLevelsLSB; 
          GXModesCache::BitMaskPair PowerMode (PowerModeMSB, PowerModeLSB);
          GXModesCache::BitMaskPair LevelsMode (LevelsModeMSB, LevelsModeLSB);
          GXModesCache::BitMaskPair savedMode (savedModeMSB, savedModeLSB);
          GXModesCache::BitMaskPair savedLevels (savedLevelsMSB, savedLevelsLSB);
          modeCache -> getSetMasks(PowerMode, LevelsMode);
          // Make sure that the default state is HS for both mode and levels
          CHECK((PowerMode.first.any() == false) && (PowerMode.second.any() == false));
          CHECK((LevelsMode.first.any() == false) && (LevelsMode.second.any() == false));

          // Set level to HV, mode is still HS, make sure this is an error
          modeCache -> setLevelsModeChange(rsrc0, GX::HighVoltage);
          modeCache -> getSetMasks(PowerMode, LevelsMode); // Get current change masks
          CHECK((PowerMode.first.any() == false) && (PowerMode.second.any() == false)); // Only levels should show a change
          GXModesCache::ConstResourceItemList faultList;
          bool OK(modeCache -> levelsModeOK(faultList));
          CHECK(OK != true); // We changed levels mode to HV but the pin mode is not changed, this is an error
          CHECK(faultList.size() == 1); // Make sure faulting resources are returned
          if (faultList.size())
            CHECK(faultList[0]->getRsrcNum() == 416);

          // Level still in HV, set mode to HV, no more error
          modeCache -> setPowerMode(rsrc0, GX::HighVoltage); // Set pin mode
          OK = modeCache -> levelsModeOK(faultList);
          CHECK(OK == true); // Should not be an error now
          modeCache -> resolveChanges(hwc); // Set changes to HW
          reg.setResource(rsrc0);
          tgcalDat0 = reg.read(PE::TGCAL_DAT0); // Read cal from HW
          CHECK(tgcalDat0 == 485); // Value for HV mode is 485

          // Level still in HV, set mode to HS, error again
          modeCache -> setPowerMode(rsrc0, GX::HighSpeed); // Set pin 0 back to HS mode
          OK = modeCache -> levelsModeOK(faultList);
          CHECK(OK != true); // Error again

          // Set level to HS, mode still in HS, no error
          modeCache -> setLevelsModeChange(rsrc0, GX::HighSpeed); // Set pin 0 to HS levels
          OK = modeCache -> levelsModeOK(faultList);
          CHECK(OK == true); // Should be OK again

          // Level still in HS, set mode to FE, error
          modeCache -> setPowerMode(rsrc0, GX::FastEdge); 
          OK = modeCache -> levelsModeOK(faultList);
          CHECK(OK != true); // Error again

          // Level still in HS, set mode to HV, no error
          modeCache -> setPowerMode(rsrc0, GX::HighVoltage); 
          OK = modeCache -> levelsModeOK(faultList);
          CHECK(OK == true);

          // Set level to FE, mode still in HV, no error
          modeCache -> setLevelsModeChange(rsrc0, GX::FastEdge);
          OK = modeCache -> levelsModeOK(faultList);
          CHECK(OK == true); // Should be OK again

          // Set level to HS, mode to HS, no error
          modeCache -> setPowerMode(rsrc0, GX::HighSpeed); // Set pin 0 back to HS mode
          modeCache -> setLevelsModeChange(rsrc0, GX::HighSpeed); // Set pin 0 to HS levels
          OK = modeCache -> levelsModeOK(faultList);
          CHECK(OK == true); // Should be OK again
          modeCache -> resolveChanges(hwc); // Set changes to HW
          reg.setResource(rsrc0);
          tgcalDat0 = reg.read(PE::TGCAL_DAT0); // Read cal from HW
          CHECK(tgcalDat0 == 219); // Value for HS mode is 219

          modeCache -> setLevelValue(rsrc0, GX1CalApplicator::GX1_CAL_TYPE_VIH, 1.5, true); // Set changes to HW
          // Need to download the levels to HW, as DCV_Update reads it directly from HW
          unsigned int drh_ref_value = (1.5 - (-1.4)) / STG::DRH_REF_VAL_LSB;
          reg.write(STG::DRH_REF, drh_ref_value);
          modeCache -> resolveChanges(hwc); // Set changes to HW
          reg.setResource(rsrc0);
          tgcalDat0 = reg.read(PE::TGCAL_DAT0); // Read cal from HW
          CHECK(tgcalDat0 == 349); // TGCAL value now 349 because of different swing
          modeCache -> getSetMasks(PowerMode, LevelsMode); // Check that restoring works properly
          modeCache -> setPowerMode(rsrc0, GX::HighVoltage); // Set pin 0 to HV mode
          modeCache -> getSetMasks(PowerMode, LevelsMode, true); // Restore masks, pin 0 back to HS mode
          OK = modeCache -> levelsModeOK(faultList);
          CHECK(OK == true);
          modeCache -> setFixtureCalValue(rsrc0.getFirstResourceItem(), 5.1e-9); // Test that the fixture cal changes work
          modeCache -> resolveChanges(hwc); // Set changes to HW
          reg.setResource(rsrc0);
          tgcalDat0 = reg.read(PE::TGCAL_DAT0); // Read cal from HW
          tgdrvDat0 = reg.read(STG::TG_DRVDAT_T0);
          CHECK(tgcalDat0 == 339); // Fine Skew Value
          CHECK(tgdrvDat0 == 2); // Coarse Skew

          //CHECK(modeCache -> checkLevelsModeChangeOK(rsrc0, faultList) == true);
          //CHECK(faultList.size() == 0); // Make sure faultList is empty
          CHECK_EQUAL(modeCache -> checkLevelsModeChangeOK(rsrc0, faultList), false);
          CHECK(faultList.size() == 1); // Make sure faultList returns faulty resources 

          modeCache -> setPowerMode(rsrc0, GX::HighVoltage); // Set pin 0 to HV mode
          modeCache -> resolveChanges(hwc); // Set changes to HW, should not affect levels mode change
          CHECK(modeCache -> checkLevelsModeChangeOK(rsrc0, faultList) != true); // Levels needs to be written now that the mode is changed
          CHECK(faultList.size() == 1); // Make sure faulting resources are returned
          modeCache -> setLevelsModeChange(rsrc0, GX::HighVoltage); // Set pin 0 to HV levels
          CHECK(modeCache -> checkLevelsModeChangeOK(rsrc0, faultList) == true); // Mode change OK now that levels are changed
          CHECK(faultList.size() == 0); // Make sure faultList is empty

          modeCache -> getSetMasks(PowerMode, LevelsMode, true);
          modeCache -> setPowerMode(rsrc64, GX::HighVoltage);
          modeCache -> getSetMasks(PowerMode, LevelsMode);
          CHECK((PowerMode.first.any() == false) && (PowerMode.second.any() == true)); // rsrc64 is in HV mode
          modeCache -> setLevelsModeChange(rsrc128, GX::HighVoltage);
          CHECK((LevelsMode.first.any() == false) && (LevelsMode.second.any() == false)); // haven't updated masks yet

          modeCache -> getSetMasks(PowerMode, LevelsMode); // let's check again
          modeCache -> setLevelsModeChange(rsrc160, GX::HighVoltage);//modeCache -> setLevelsModeChange(rsrc128, 2);
          modeCache -> setLevelsModeChange(rsrc1, GX::HighVoltage);
          OK = modeCache -> levelsModeOK(faultList);
          CHECK_EQUAL(false, OK); // We changed levels mode for rsrc0, and the pin mode for rsrc64 and rsrc128 do not match their levels.
          CHECK(faultList.size() == 3);
          OK = modeCache -> checkModeSetToAll(rsrc64, GX::HighVoltage);
          CHECK(OK == true);

          OK = modeCache -> checkModeSetToAll(rsrc128, GX::HighSpeed);
          CHECK(OK == true);

          modeCache -> setPowerMode(rsrc0, GX::HighSpeed);
          OK = modeCache -> levelsModeOK(faultList);
          CHECK(OK != true);
          CHECK(faultList.size() == 3); // rsrc1, rsrc128, rsrc160
          OK = modeCache -> checkLevelsModeOK(rsrc164128, faultList);
          CHECK(OK != true);
          CHECK(faultList.size() == 1);

          // Set rsrc160 to HV Mode, it was already in HV level
          modeCache -> setPowerMode(rsrc160, GX::HighVoltage);
          OK = modeCache -> levelsModeOK(faultList);
          CHECK(OK != true);
          CHECK(faultList.size() == 2);//rsrc1, rsrc128
          if (faultList.size() == 2) {
            bool rsrc1Seen(false), rsrc128Seen(false);
            for (int ndx(0); ndx < 2; ++ndx) {
              if (faultList[ndx]->getRsrcNum() == rsrc1Num)
                rsrc1Seen = true;
              if (faultList[ndx]->getRsrcNum() == rsrc128Num)
                rsrc128Seen = true;
            }
            CHECK(rsrc128Seen == rsrc1Seen == true);
          }
                

          OK = modeCache -> checkLevelsModeOK(rsrc0, faultList);
          CHECK(OK == true);
          CHECK(faultList.size() == 0);

          // Set rsrc1 to HV mode, it was already in HV level
          modeCache -> setPowerMode(rsrc1, GX::HighVoltage);
          modeCache -> setLevelsModeChange(rsrc128, GX::HighVoltage);

          OK = modeCache -> levelsModeOK(faultList);
          CHECK(OK == false);
          CHECK(faultList.size() == 1);//rsrc128
          if (faultList.size() == 1) {
            CHECK(faultList[0]->getRsrcNum() == rsrc128Num);
          }

          // Extended Validation Checks
          modeCache -> setPowerMode(rsrc0, GX::FastEdge);
          modeCache -> setLevelsModeChange(rsrc0, GX::FastEdge);
          OK = modeCache -> checkLevelsModeChangeOK(rsrc0, faultList);
          CHECK(OK == true);

          // Set rsrc 64 and 128 to FE Mode
          // For both rsrcs, we changed mode but not level, so they are faulty
          modeCache -> setPowerMode(rsrc64128, GX::FastEdge);
          OK = modeCache -> checkLevelsModeChangeOK(rsrc64128, faultList);
          CHECK(OK == false);
          CHECK(faultList.size() == 2);

          modeCache -> setLevelsModeChange(rsrc64, GX::FastEdge);
          OK = modeCache -> checkLevelsModeChangeOK(rsrc64128, faultList);
          CHECK(OK == false);
          CHECK(faultList.size() == 1);
          modeCache -> setLevelsModeChange(rsrc128, GX::FastEdge);
          OK = modeCache -> checkLevelsModeChangeOK(rsrc64128, faultList);
          CHECK(OK == true);
          CHECK(faultList.size() == 0);

          modeCache -> setLevelsModeChange(rsrc0, GX::HighSpeed);
          modeCache -> setLevelsModeChange(rsrc1, GX::HighSpeed);
          modeCache -> setLevelsModeChange(rsrc64, GX::HighSpeed);
          modeCache -> setLevelsModeChange(rsrc128, GX::HighSpeed);
          modeCache -> setLevelsModeChange(rsrc160, GX::HighSpeed);
          modeCache -> setPowerMode(rsrc0, GX::HighSpeed);
          modeCache -> setPowerMode(rsrc1, GX::HighSpeed);
          modeCache -> setPowerMode(rsrc64, GX::HighSpeed);
          modeCache -> setPowerMode(rsrc128, GX::HighSpeed);
          modeCache -> setPowerMode(rsrc160, GX::HighSpeed);

          OK = modeCache -> levelsModeOK(faultList);
          CHECK(OK == true);
          CHECK(faultList.size() == 0);
          modeCache -> setPowerMode(rsrc0, GX::HighVoltage);
          modeCache -> setLevelsModeChange(rsrc0, GX::HighVoltage);
          CHECK(modeCache -> checkLevelsModeChangeOK(rsrc0, faultList) == true);
          //modeCache -> setPowerMode(rsrc0, GX::HighVoltage);
          //CHECK(modeCache -> checkLevelsModeChangeOK(rsrc0, faultList) == false);
          modeCache -> setPowerMode(rsrc0, GX::HighSpeed);
          CHECK(modeCache -> checkLevelsModeChangeOK(rsrc0, faultList) == false);
          modeCache -> setPowerMode(rsrc0, GX::HighVoltage);
          modeCache -> setLevelsModeChange(rsrc0, GX::HighVoltage);
          CHECK(modeCache -> checkLevelsModeChangeOK(rsrc0, faultList) == true);

          modeCache -> getSetMasks(PowerMode, LevelsMode);
          modeCache -> getSetMasks(PowerMode, LevelsMode, true);
          modeCache -> getSetMasks(PowerMode, LevelsMode);
          modeCache -> getSetMasks(PowerMode, LevelsMode, true);
          modeCache -> getSetMasks(PowerMode, LevelsMode);
          modeCache -> getSetMasks(PowerMode, LevelsMode, true);
          modeCache -> getSetMasks(PowerMode, LevelsMode);
          modeCache -> getSetMasks(PowerMode, LevelsMode, true);

          // Save rsrc0 states for DCVUpdate
          modeCache -> getSetMasks(savedMode, savedLevels);
          // Testing alternating resources across 4 GX1 instruments (evenResources)
          modeCache -> setPowerMode(evenResources, GX::FastEdge);
          modeCache -> setPowerMode(oddResources, GX::HighSpeed);
          CHECK_EQUAL(modeCache -> checkModeSetToAll(evenResources, GX::FastEdge), true);
          CHECK_EQUAL(modeCache -> checkModeSetToAll(oddResources, GX::FastEdge), false);
          CHECK_EQUAL(modeCache -> checkModeSetToAll(evenResources, GX::HighSpeed), false);
          CHECK_EQUAL(modeCache -> checkModeSetToAll(oddResources, GX::HighSpeed), true);
          
          modeCache -> setPowerMode(rsrc0, GX::HighSpeed); // make changes
          modeCache -> setPowerMode(rsrc1, GX::FastEdge);

          modeCache -> setLevelsModeChange(evenResources, GX::HighVoltage);
          // checkLevelsModeChangeOK only checks that the levels for any given pin have been changed AFTER the latest mode change for that pin
          // what the level/mode combination is doesn't matter
          CHECK_EQUAL(true, modeCache -> checkLevelsModeChangeOK(evenResources, faultList));
          // checkLevelsModeOK checks that the levels/mode combination is OK for each pin
          CHECK_EQUAL(false, modeCache -> checkLevelsModeOK(evenResources, faultList));
          CHECK_EQUAL(evenResources.constructMask().numBits(), faultList.size()); // rsrc0: mode HS level HV which is a fault, all other even resources: mode is FE while level is HV, also a fault

          modeCache -> setPowerMode(rsrc0, GX::HighVoltage);
          modeCache -> getSetMasks(PowerMode, LevelsMode); // these will be checked below
          CHECK_EQUAL(false, modeCache -> checkLevelsModeOK(evenResources, faultList));
          CHECK_EQUAL(evenResources.constructMask().numBits() - 1, faultList.size()); // rsrc0: mode HV level HV which is OK, all other even resources: mode is FE while level is HV, also a fault

          modeCache -> setPowerMode(evenResources, GX::FastEdge);
          modeCache -> setLevelsModeChange(evenResources, GX::FastEdge);
          modeCache -> setLevelsModeChange(rsrc0, GX::HighSpeed);
          CHECK_EQUAL(false, modeCache -> checkLevelsModeOK(evenResources, faultList));
          CHECK_EQUAL(1, faultList.size()); // rsrc0: mode FE, levels HS which is not OK, all other even resources: mode and levels are both FE, which is OK

          // check again
          modeCache -> getSetMasks(PowerMode, LevelsMode, true);
          CHECK_EQUAL(modeCache -> checkModeSetToAll(evenResources, GX::FastEdge), false);
          CHECK_EQUAL(modeCache -> checkModeSetToAll(rsrc0, GX::HighVoltage), true);
          CHECK_EQUAL(modeCache -> checkModeSetToAll(oddResources, GX::HighSpeed), false);
          CHECK_EQUAL(modeCache -> checkModeSetToAll(rsrc1, GX::FastEdge), true);
          
          modeCache -> setPowerMode(rsrc, GX::HighVoltage);
          modeCache -> setPowerMode(divSixResources, GX::FastEdge);
          modeCache -> setPowerMode(divNineResources, GX::HighSpeed);
          modeCache -> setLevelsModeChange(rsrc, GX::HighVoltage);
          Core::Resource tempEvenResource(evenResources), tempOddResources(oddResources);
          tempEvenResource -= divSixResources;
          modeCache -> setLevelsModeChange(tempEvenResource, GX::FastEdge);
          CHECK_EQUAL(modeCache -> checkLevelsModeOK(evenResources, faultList), false);
          CHECK_EQUAL(evenResources.constructMask().numBits() - tempEvenResource.constructMask().numBits(), faultList.size());
          tempOddResources -= divNineResources;
          modeCache ->setLevelsModeChange(tempOddResources, GX::HighSpeed);
          CHECK_EQUAL(modeCache -> checkLevelsModeOK(oddResources, faultList), false);
          CHECK_EQUAL(oddResources.constructMask().numBits() - tempOddResources.constructMask().numBits(), faultList.size());
          
          modeCache -> setPowerMode(TwentyTo60Resources, GX::FastEdge);
          modeCache -> setLevelsModeChange(TwentyTo60Resources, GX::HighSpeed);
          CHECK_EQUAL(modeCache -> checkLevelsModeOK(rsrc, faultList), false);
          CHECK(faultList.size() >= TwentyTo60Resources.constructMask().numBits());

          // Test "changing" the mode to the same mode, then changing to a new mode
          modeCache -> setPowerMode(rsrc0, GX::HighSpeed);
          modeCache -> setPowerMode(rsrc0, GX::HighSpeed); // set same mode twice

          modeCache -> setLevelsModeChange(rsrc0, GX::HighSpeed); // proper order, mode then levels

          CHECK_EQUAL(modeCache -> checkLevelsModeChangeOK(rsrc0, faultList), true);
          CHECK_EQUAL(faultList.size(), 0);

          modeCache -> setLevelsModeChange(rsrc0, GX::HighSpeed);
          modeCache -> setPowerMode(rsrc0, GX::HighSpeed); // shouldn't be OK, levels then mode but PowerMode stayed the same, so no fault

          CHECK_EQUAL(modeCache -> checkLevelsModeChangeOK(rsrc0, faultList), true);
          //CHECK_EQUAL(faultList.size(), 1);

          modeCache -> setPowerMode(rsrc0, GX::FastEdge);
          modeCache -> setPowerMode(rsrc0, GX::FastEdge);
          CHECK_EQUAL(modeCache -> checkLevelsModeChangeOK(rsrc0, faultList), false);
          CHECK_EQUAL(modeCache -> checkLevelsModeOK(rsrc0, faultList), false);
          CHECK_EQUAL(faultList.size(), 1);

          // register checks for FastEdge
          modeCache -> setPowerMode(rsrc0, GX::FastEdge);
          modeCache -> setLevelValue(rsrc0, GX1CalApplicator::GX1_CAL_TYPE_VIL, 0.0, true); // Set changes to HW
          modeCache -> setLevelValue(rsrc0, GX1CalApplicator::GX1_CAL_TYPE_VIH, 2.6, true); // Set changes to HW
          modeCache -> resolveChanges(hwc);
          reg.setResource(rsrc0);
          tgcalDat0 = reg.read(PE::TGCAL_DAT0);
          tgdrvDat0 = reg.read(STG::TG_DRVDAT_T0);
          CHECK_EQUAL(142, tgcalDat0);
          CHECK_EQUAL(3, tgdrvDat0);
          modeCache -> setLevelValue(rsrc0, GX1CalApplicator::GX1_CAL_TYPE_VIL, 1.3, true); // reduce overall swing
          modeCache -> setLevelValue(rsrc0, GX1CalApplicator::GX1_CAL_TYPE_VIH, 2.1, true); 
          modeCache -> resolveChanges(hwc);
          reg.setResource(rsrc0);
          tgcalDat0 = reg.read(PE::TGCAL_DAT0);
          tgdrvDat0 = reg.read(STG::TG_DRVDAT_T0);
          CHECK_EQUAL(138, tgcalDat0); // make sure the register value changes
          CHECK_EQUAL(3, tgdrvDat0);

          // Now Restore rsrc0
          modeCache -> getSetMasks(savedMode, savedLevels, true);
}
TEST(DCVUpdate) {
	  Core::HWContext hwc;
	  Core::Resource rsrc("GX1");
	  Core::HWContext::ResourcePusher push(hwc, rsrc);
	  GXModesCache *modeCache(GXModesCache::instance());
	  CHECK(modeCache != 0);
	  Core::Register &reg(hwc.getRegister());
	  Core::Resource rsrc0("Slot11.DP_0");
	  reg.setResource(rsrc0);
          unsigned int tgcalDat0(reg.read(PE::TGCAL_DAT0));
          unsigned int tgdrvDat0(reg.read(STG::TG_DRVDAT_T0));
          modeCache -> DCV_Update(hwc, GX1CalApplicator::GX1_CAL_DO_DRV, true); // Load drive CAL defaults using DCV interface
	  reg.setResource(rsrc0);
	  tgcalDat0 = reg.read(PE::TGCAL_DAT0);
	  tgdrvDat0 = reg.read(STG::TG_DRVDAT_T0);
          CHECK(tgcalDat0 == 0); // Default is 0
	  CHECK(tgdrvDat0 == 0);
	  tgcalDat0 = reg.read(PE::VERN_SPAN);
	  tgdrvDat0 = reg.read(PE::VERN_FIX_SPAN);
	  CHECK(tgcalDat0 == 346); // SPAN should not change
	  CHECK(tgdrvDat0 == 1023);
	  tgcalDat0 = reg.read(PE::TGCAL_STB1A);
	  tgdrvDat0 = reg.read(STG::TG_STROBE_T0);
	  CHECK(tgcalDat0 == 49); // Should not change, we only updated the drive
	  CHECK(tgdrvDat0 == 6);
	  modeCache -> DCV_Update(hwc, GX1CalApplicator::GX1_CAL_DO_DRV, false); // Load drive CAL from file using DCV interface
	  reg.setResource(rsrc0);
	  tgcalDat0 = reg.read(PE::TGCAL_DAT0); // Check that it restores from cal file
	  tgdrvDat0 = reg.read(STG::TG_DRVDAT_T0);
	  CHECK(tgcalDat0 == 160);
	  CHECK(tgdrvDat0 == 3);
	  modeCache -> DCV_Update(hwc, GX1CalApplicator::GX1_CAL_DO_STB, true); // Load strobe CAL defaults using DCV interface
	  reg.setResource(rsrc0);
	  tgcalDat0 = reg.read(PE::TGCAL_DAT0); // Check that drive did not change since we asked for strobe default
	  tgdrvDat0 = reg.read(STG::TG_DRVDAT_T0);
	  CHECK(tgcalDat0 == 160);
	  CHECK(tgdrvDat0 == 3);
	  tgcalDat0 = reg.read(PE::VERN_SPAN);
	  tgdrvDat0 = reg.read(PE::VERN_FIX_SPAN);
	  CHECK(tgcalDat0 == 314); // SPAN should not change
	  CHECK(tgdrvDat0 == 1023);
	  tgcalDat0 = reg.read(PE::TGCAL_STB1A); // Make sure it is default (0)
	  tgdrvDat0 = reg.read(STG::TG_STROBE_T0);
	  CHECK(tgcalDat0 == 0);
	  CHECK(tgdrvDat0 == 0);
	  modeCache -> DCV_Update(hwc, GX1CalApplicator::GX1_CAL_DO_SPAN, true); // Load strobe CAL defaults using DCV interface
	  reg.setResource(rsrc0);
	  tgcalDat0 = reg.read(PE::TGCAL_DAT0); // Check that drive did not change since we asked for strobe default
	  tgdrvDat0 = reg.read(STG::TG_DRVDAT_T0);
	  CHECK(tgcalDat0 == 160);
	  CHECK(tgdrvDat0 == 3);
	  tgcalDat0 = reg.read(PE::VERN_SPAN);
	  tgdrvDat0 = reg.read(PE::VERN_FIX_SPAN);
	  CHECK(tgcalDat0 == 330); // SPAN should not change
	  CHECK(tgdrvDat0 == 1023);
	  tgcalDat0 = reg.read(PE::TGCAL_STB1A); // Make sure it is default (0)
	  tgdrvDat0 = reg.read(STG::TG_STROBE_T0);
	  CHECK(tgcalDat0 == 0);
	  CHECK(tgdrvDat0 == 0);
}
SIMPLE_RUN_ALL_WITH_PRE_SETUP(Presetup);
//-----------------------------------------------------------------------------
