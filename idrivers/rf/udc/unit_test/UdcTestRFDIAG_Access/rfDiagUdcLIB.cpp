/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// This unit tests all the functionality of the UDC rf diag driver.
// Each TEST() should leave the instrument in its default state to avoid interaction between tests.

#include <iomanip>
#include <vector>
#include "UnisonDriver.h"
#include "XDB/Xseries/derived/registers/REDDRAGON_BRICK.h"
#include "rf/diag/RFDiag.h"
#include "support_lib/rf/rfUnitTestDebug.h"

namespace {
  PinM const pinRf1("rf1");
  PinML const pinsAllRf("allRf");
  unsigned const INVALIDU((unsigned)(-1));
  double const tolerance(1e-10);
}

TEST(SYS)
{
  PrintTestName();

  VERBOSE_CHECK(checkEqual(pinRf1, true, pinRf1.Valid()));
  VERBOSE_CHECK(checkEqual(pinsAllRf, true, pinsAllRf.Valid()));

  // Test_SysInfo[] needs to match the unison_config RD_BRICK content
  struct Test_SysInfo {
    unsigned slot;
    unsigned prefix;
    unsigned partNumber;
    unsigned variation;
  };

  std::vector<Test_SysInfo> const values {
    {228, 979, 1748, 0},
    {229, 979, 1748, 0}
  };
  subTestHeader("SYS.GetHardwareType");
  for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr) {
    Test_SysInfo const &tsi(*itr);
    BoolS slotValid(false);
    StringS1D info(SYS.GetHardwareType(tsi.slot, slotValid));
    VERBOSE_CHECK_TRUE(slotValid);
    if (slotValid) {
      bool found_REDDRAGON(false);
      for (RStringS1DIter hwType(info.Begin()); ! hwType.End(); ++hwType) {
        if (verboseLevel() >= 2)
          std::cout << "Slot: " << std::setw(2) << tsi.slot << ", Instrument: " << *hwType << std::endl;
        if (*hwType == "RED_DRAGON")
          found_REDDRAGON = true;
      }
      VERBOSE_CHECK_TRUE(found_REDDRAGON);
    }
  }

  subTestHeader("SYS.TesterBoardInfo");
  for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr) {
    Test_SysInfo const &tsi(*itr);
    BoolS slotValid(false);
    BoardInfoStruct info(SYS.TesterBoardInfo(TESTHEAD_CRATE, tsi.slot, slotValid));
    VERBOSE_CHECK_TRUE(slotValid);
    if (slotValid) {
      if (verboseLevel() >= 2)
        std::cout << "Slot: " << std::setw(2) << std::setfill(' ') << tsi.slot << ", Instrument: " << info.PartName
                  << " " << std::setw(3) << info.Prefix << "-" << std::setw(4) << info.PartNumber << "-" << std::setw(2) << std::setfill('0') << info.Variation << " Rev(" << info.Revision
                  << "), Serial# : " << std::setw(8) << info.SerialNumber << ", EEPROM Last Updated : \'" << info.Date << "\'" << std::setfill(' ')
                  << std::endl;
      CHECK_EQUAL("RED_DRAGON", info.PartName);
      CHECK_EQUAL(tsi.prefix, info.Prefix);
      CHECK_EQUAL(tsi.partNumber, info.PartNumber);
      CHECK_EQUAL(tsi.variation, info.Variation);
      // Skip checking of info.Revision, it isn't available in simulation mode
      CHECK_EQUAL("0", info.SerialNumber);
      // Skip checking of info.Date, it isn't available in simulation mode
    }
  }
  //LTXC::Core::ResourceManager::Reference().displayConfig(std::cout, LTXC::Core::ConfigDisplay::Extra);
  
  //subTestHeader("RFDIAG.WriteRegister");
  RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
  RFDIAG.WriteRegister(RF_BRICK_1, LTXC::REDDRAGON_BRICK::BIG::MSB::TEST, 0x5555);
  //RFDIAG.WriteModuleRegister(RF_BRICK_1, 0, 0x10, 0x1015);
  //RFDIAG.WritePortRegister(RF_BRICK_1, 0, 0x10, 0x1025);
  //RFDIAG.WriteMuxRegister(RF_BRICK_1, 0, 0x10, 0x1035);
  RFDIAG.WriteModuleRegister(RF_BRICK_1, 1, 0x10, 0x1115);
  RFDIAG.WritePortRegister(RF_BRICK_1, 1, 0x10, 0x1125);
  RFDIAG.WriteMuxRegister(RF_BRICK_1, 1, 0x10, 0x1135);
  RFDIAG.WriteModuleRegister(RF_BRICK_1, 2, 0x10, 0x1215);
  RFDIAG.WritePortRegister(RF_BRICK_1, 2, 0x10, 0x1225);
  RFDIAG.WriteMuxRegister(RF_BRICK_1, 2, 0x10, 0x1235);
  RFDIAG.WriteModuleRegister(RF_BRICK_1, 3, 0x10, 0x1315);
  RFDIAG.WritePortRegister(RF_BRICK_1, 3, 0x10, 0x1325);
  RFDIAG.WriteMuxRegister(RF_BRICK_1, 3, 0x10, 0x1335);
  RFDIAG.WriteModuleRegister(RF_BRICK_1, 4, 0x10, 0x1415);
  RFDIAG.WritePortRegister(RF_BRICK_1, 4, 0x10, 0x1425);
  RFDIAG.WriteMuxRegister(RF_BRICK_1, 4, 0x10, 0x1435);
  RFDIAG.WriteModuleRegister(RF_BRICK_1, 5, 0x10, 0x1515);
  //RFDIAG.WritePortRegister(RF_BRICK_1, 5, 0x10, 0x1525);
  //RFDIAG.WriteMuxRegister(RF_BRICK_1, 5, 0x10, 0x1535);
  RFDIAG.WriteModuleRegister(RF_BRICK_1, 6, 0x10, 0x1615);
  //RFDIAG.WritePortRegister(RF_BRICK_1, 6, 0x10, 0x1625);
  //RFDIAG.WriteMuxRegister(RF_BRICK_1, 6, 0x10, 0x1635);
  RFDIAG.WriteModuleRegister(RF_BRICK_1, 7, 0x10, 0x1715);
  //RFDIAG.WritePortRegister(RF_BRICK_1, 7, 0x10, 0x1725);
  //RFDIAG.WriteMuxRegister(RF_BRICK_1, 7, 0x10, 0x1735);
  RFDIAG.WriteModuleRegister(RF_BRICK_1, 8, 0x10, 0x1815);
  //RFDIAG.WritePortRegister(RF_BRICK_1, 8, 0x10, 0x1825);
  //RFDIAG.WriteMuxRegister(RF_BRICK_1, 8, 0x10, 0x1835);
  //RFDIAG.WriteModuleRegister(RF_BRICK_1, 9, 0x10, 0x1915);
  //RFDIAG.WritePortRegister(RF_BRICK_1, 9, 0x10, 0x1925);
  //RFDIAG.WriteMuxRegister(RF_BRICK_1, 9, 0x10, 0x1935);
  int rval = RFDIAG.ReadRegister(RF_BRICK_1, LTXC::REDDRAGON_BRICK::BIG::MSB::TEST);

  RFDIAG.SetRFSystem(RF_SYSTEM_UDC);
  RFDIAG.WriteRegister(RF_BRICK_4, LTXC::REDDRAGON_BRICK::BIG::MSB::TEST, 0x5555);
  RFDIAG.WriteModuleRegister(RF_BRICK_4, 0, 0x10, 0x1015);
  RFDIAG.WritePortRegister(RF_BRICK_4, 0, 0x10, 0x1025);
  RFDIAG.WriteMuxRegister(RF_BRICK_4, 0, 0x10, 0x1035);
  RFDIAG.WriteModuleRegister(RF_BRICK_4, 1, 0x10, 0x1115);
  RFDIAG.WritePortRegister(RF_BRICK_4, 1, 0x10, 0x1125);
  RFDIAG.WriteMuxRegister(RF_BRICK_4, 1, 0x10, 0x1135);
  RFDIAG.WriteModuleRegister(RF_BRICK_4, 2, 0x10, 0x1215);
  RFDIAG.WritePortRegister(RF_BRICK_4, 2, 0x10, 0x1225);
  RFDIAG.WriteMuxRegister(RF_BRICK_4, 2, 0x10, 0x1235);
  RFDIAG.WriteModuleRegister(RF_BRICK_4, 3, 0x10, 0x1315);
  RFDIAG.WritePortRegister(RF_BRICK_4, 3, 0x10, 0x1325);
  RFDIAG.WriteMuxRegister(RF_BRICK_4, 3, 0x10, 0x1335);
  RFDIAG.WriteModuleRegister(RF_BRICK_4, 4, 0x10, 0x1415);
  RFDIAG.WritePortRegister(RF_BRICK_4, 4, 0x10, 0x1425);
  RFDIAG.WriteMuxRegister(RF_BRICK_4, 4, 0x10, 0x1435);
  RFDIAG.WriteModuleRegister(RF_BRICK_4, 5, 0x10, 0x1515);
  RFDIAG.WritePortRegister(RF_BRICK_4, 5, 0x10, 0x1525);
  RFDIAG.WriteMuxRegister(RF_BRICK_4, 5, 0x10, 0x1535);
  RFDIAG.WriteModuleRegister(RF_BRICK_4, 6, 0x10, 0x1615);
  RFDIAG.WritePortRegister(RF_BRICK_4, 6, 0x10, 0x1625);
  RFDIAG.WriteMuxRegister(RF_BRICK_4, 6, 0x10, 0x1635);
  RFDIAG.WriteModuleRegister(RF_BRICK_4, 7, 0x10, 0x1715);
  RFDIAG.WritePortRegister(RF_BRICK_4, 7, 0x10, 0x1725);
  RFDIAG.WriteMuxRegister(RF_BRICK_4, 7, 0x10, 0x1735);
  RFDIAG.WriteModuleRegister(RF_BRICK_4, 8, 0x10, 0x1815);
  RFDIAG.WritePortRegister(RF_BRICK_4, 8, 0x10, 0x1825);
  RFDIAG.WriteMuxRegister(RF_BRICK_4, 8, 0x10, 0x1835);
  RFDIAG.WriteModuleRegister(RF_BRICK_4, 9, 0x10, 0x1915);
  RFDIAG.WritePortRegister(RF_BRICK_4, 9, 0x10, 0x1925);
  RFDIAG.WriteMuxRegister(RF_BRICK_4, 9, 0x10, 0x1935);
  int rval1 = RFDIAG.ReadRegister(RF_BRICK_4, LTXC::REDDRAGON_BRICK::BIG::MSB::TEST);

  FloatS1D lfVals1(2);
  lfVals1[0] = 8e9; // 8GHz
  lfVals1[1] = 0.1; // 0.1 dbm
  RFDIAG.SendGeneratorCommand(RF_GENERATOR_3, RF_GENERATOR_FREQUENCY_AND_LEVEL, lfVals1);

  FloatS1D lfVals2(2);
  lfVals2[0] = 8.5e9; // 8.5GHz
  lfVals2[1] = 2.1;   // 2.1 dbm source
  RFDIAG.SendGeneratorCommand(RF_GENERATOR_3, RF_GENERATOR_FREQUENCY_AND_LEVEL, lfVals2);

  FloatS1D lfVals3(2);
  lfVals3[0] = 8e9; // 8GHz
  lfVals3[1] = 1.9; // 1.9 dbm meas
  RFDIAG.SendGeneratorCommand(RF_GENERATOR_4, RF_GENERATOR_FREQUENCY_AND_LEVEL, lfVals3);
  //  RFDIAG.SendGeneratorCommand WritePortRegister(RF_BRICK_1, 4, 0x10, 0x1425);
  //RFDIAG.WriteMuxRegister(RF_BRICK_1, 4, 0x10, 0x1435);

    //subTestHeader("RFDIAG.ReadRegister");
    //VERBOSE_CHECK(checkEqual(0/* TODO? 0x5555*/, RFDIAG.ReadRegister(brick, LTXC::REDDRAGON_BRICK::BIG::MSB::TEST))); // default SimValue=0
    //VERBOSE_CHECK(checkEqual((brick == RF_BRICK_1 || brick == RF_BRICK_2) ? 0xaaaa : 0/* TODO*/, RFDIAG.ReadRegister(brick, LTXC::REDDRAGON_BRICK::BIG::MSB::TEST, 0xaaaa)));
}

// Test the default property values
TEST(Defaults)
{
  
  PrintTestName();
  /*
  processEvent(UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD); // gcov

  for (int cnt(0); cnt < 3; ++cnt) {
    switch (cnt) {
    case 0: processEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD); break;
    case 1: processEvent(UTL_DRIVER_EVENT_PROGRAM_START); break;
    case 2: processEvent(UTL_DRIVER_EVENT_END_OF_TEST); break;
    default: break;
    }

  }
  // perform all tests in sot state
  processEvent(UTL_DRIVER_EVENT_PROGRAM_START);
  */
}
#ifdef skipit
// Negative tests
// Test Error message expected from APIs (exception path in routines)
// To see all output errors:
//   setenv LTX_UT_ERROR_HANDLER Learn
TEST(Negative)
{
  PrintTestName();

  // Setup
  //  NEGATIVE(RFDIAG.GetAWGPins(pinsAllRf)); // No setup currently selected

  // Configuration
  //NEGATIVE(RFDIAG.GetMuxModule(pinRf1)); // No setup currently selected
}

TEST(Configuration)
{
  PrintTestName();

  VERBOSE(RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON));
  VERBOSE_CHECK(checkEqual(2, RFDIAG.GetNumBricks()));
  VERBOSE_CHECK(checkEqual(4, RFDIAG.GetNumGenerators()));
  VERBOSE_CHECK(checkEqual(2, RFDIAG.GetNumGeneratorOptions()));
  VERBOSE_CHECK(checkEqual(4, RFDIAG.GetNumAWGs()));
  unsigned slotAwg[] {INVALIDU, 8, 9, 7, 10, INVALIDU};
  for (int idx(0); idx < 6; ++idx) // generator id (1 based)
    VERBOSE_CHECK(checkEqual(slotAwg[idx], RFDIAG.GetAWGSlot(idx)));
  VERBOSE_CHECK(checkEqual(1, RFDIAG.GetNumDIGs()));
  unsigned slotDig[] {11, INVALIDU, INVALIDU, INVALIDU, 1133/* TODO INVALIDU*/}; // max 5 digs
  for (int idx(0); idx < 5; ++idx)
    VERBOSE_CHECK(checkEqual(slotDig[idx], RFDIAG.GetDIGSlot(idx)));
  VERBOSE_CHECK_TRUE(RFDIAG.IsLoGeneratorPresent());
  VERBOSE_CHECK(checkEqual(INVALIDU, RFDIAG.GetBrickSlot(RF_BRICK_NONE)));
  VERBOSE_CHECK(checkEqual(228, RFDIAG.GetBrickSlot(RF_BRICK_1)));
  VERBOSE_CHECK(checkEqual(229, RFDIAG.GetBrickSlot(RF_BRICK_2)));
  VERBOSE_CHECK(checkEqual(INVALIDU, RFDIAG.GetBrickSlot(RF_BRICK_3)));
  VERBOSE_CHECK(checkEqual(INVALIDU, RFDIAG.GetBrickSlot(RF_BRICK_4)));
  VERBOSE_CHECK(checkEqual(INVALIDU, RFDIAG.GetBrickSlot(RF_BRICK_ALL)));
  VERBOSE_CHECK_TRUE(RFDIAG.IsHummingbird());
  VERBOSE_CHECK(checkEqual(RF_BRICK_1, RFDIAG.GetBrick(pinRf1)));
  VERBOSE_CHECK(checkEqual(RF_MODULE_1, RFDIAG.GetPortModule(pinRf1)));
  VERBOSE_CHECK(checkEqual(RF_PORT_1, RFDIAG.GetPortModuleOutPort(pinRf1)));

  subTestHeader("GetMuxModule");
  VERBOSE(RFDIAG.DefineSetup("setup", pinsAllRf, RF_SOURCE_CW, RF_DEFAULT_MODE, 1));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));
  VERBOSE_CHECK(checkEqual(RF_MODULE_1, RFDIAG.GetMuxModule(pinRf1)));
  VERBOSE(RF.DeleteSetup("setup"));
  VERBOSE(RFDIAG.DefineSetup("setup", pinsAllRf, RF_SOURCE_CW, RF_DEFAULT_MODE, 2));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));
  VERBOSE_CHECK(checkEqual(RF_MODULE_2, RFDIAG.GetMuxModule(pinRf1)));
  VERBOSE(RF.DeleteSetup("setup"));
}

TEST(Setup)
{
  PrintTestName();

  // TODO more testing with different setup and rsrc modes and rsrcoption
  subTestHeader("RFDIAG.DefineSetup");
  VERBOSE(RFDIAG.DefineSetup("setupAwgReserved", pinsAllRf, RF_AWG_RESERVED, RF_DEFAULT_MODE, 1));

  // TODO test per setup? how to clear cache? cache is still as of last RFsetups, not cleared at DeleteSetup()
  subTestHeader("RFDIAG.GetGeneratorID");
  RFGeneratorM1D generatorM1D(pinsAllRf.GetNumPins(), RF_GENERATOR_NONE);
  generatorM1D.SetValue(0, RF_GENERATOR_2);
  generatorM1D.SetValue(1, RF_GENERATOR_1);
  VERBOSE_CHECK(checkEqual(pinsAllRf, generatorM1D, RFDIAG.GetGeneratorID(pinsAllRf))); // defaulted to RF_TONE_1 // TODO correct?
  VERBOSE_CHECK(checkEqual(pinsAllRf, RF_GENERATOR_NONE, RFDIAG.GetGeneratorID(pinsAllRf, RF_TONE_2))); // TODO correct?
  VERBOSE_CHECK(checkEqual(pinsAllRf, RF_GENERATOR_NONE, RFDIAG.GetGeneratorID(pinsAllRf, RF_TONE_BOTH))); // TODO correct?

  // TODO test per setup?
  subTestHeader("RFDIAG.GetAWGPins");
  //VERBOSE_CHECK(checkEqual(PinML(UTL_VOID), RFDIAG.GetAWGPins(pinsAllRf))); // defaulted to RF_MODULATION_I_Q, RF_TONE_BOTH
//   VERBOSE_CHECK(checkEqual(pinsAllRf, RFDIAG.GetAWGPins(pinsAllRf))); // defaulted to RF_MODULATION_I_Q, RF_TONE_BOTH
//   VERBOSE_CHECK(checkEqual(pinsAllRf, RFDIAG.GetAWGPins(pinsAllRf, RF_MODULATION_I_Q, RF_TONE_1)));
//   VERBOSE_CHECK(checkEqual(pinsAllRf, RFDIAG.GetAWGPins(pinsAllRf, RF_MODULATION_I_Q, RF_TONE_2)));
//   VERBOSE_CHECK(checkEqual(pinsAllRf, RFDIAG.GetAWGPins(pinsAllRf, RF_MODULATION_I))); // defaulted to RF_TONE_BOTH
//   VERBOSE_CHECK(checkEqual(pinsAllRf, RFDIAG.GetAWGPins(pinsAllRf, RF_MODULATION_I, RF_TONE_1)));
//   VERBOSE_CHECK(checkEqual(pinsAllRf, RFDIAG.GetAWGPins(pinsAllRf, RF_MODULATION_I, RF_TONE_2)));
//   VERBOSE_CHECK(checkEqual(pinsAllRf, RFDIAG.GetAWGPins(pinsAllRf, RF_MODULATION_Q))); // defaulted to RF_TONE_BOTH
//   VERBOSE_CHECK(checkEqual(pinsAllRf, RFDIAG.GetAWGPins(pinsAllRf, RF_MODULATION_Q, RF_TONE_1)));
//   VERBOSE_CHECK(checkEqual(pinsAllRf, RFDIAG.GetAWGPins(pinsAllRf, RF_MODULATION_Q, RF_TONE_2)));

  subTestHeader("RFDIAG.GetDIGPins");
  //VERBOSE_CHECK(checkEqual(PinML(UTL_VOID), RFDIAG.GetDIGPins(pinsAllRf))); // TODO exception
  subTestHeader("RFDIAG.GetDIGSystemCoax");
  //VERBOSE_CHECK_FALSE(RFDIAG.GetDIGSystemCoax(pinsAllRf)); // TODO exception
  subTestHeader("RFDIAG.GetSetupResolved");
  VERBOSE_CHECK_FALSE(RFDIAG.GetSetupResolved());
}

TEST(Generator)
{
  PrintTestName();

  RF_GENERATOR generators[] {/*RF_GENERATOR_NONE, */RF_GENERATOR_1/*, RF_GENERATOR_2, RF_GENERATOR_3, RF_GENERATOR_4, RF_GENERATOR_5, RF_GENERATOR_HMM*/}; // TODO crash
  for (auto const &generator : generators) {
    if (verboseLevel() >= 3)
      std::cout<<"G"<<generator<<std::endl;
    RFDIAG.SendGeneratorCommand(generator, RF_GENERATOR_ID);
    //RFDIAG.SendGeneratorCommand(generator, RF_GENERATOR_ID, FloatS1D& Parameters = UTL_VOID);
    //RFDIAG.SendGeneratorCommand(generator, StringS& Command);
    //VERBOSE_CHECK(checkEqual("", RFDIAG.ReadGeneratorResponse(generator)));
    // TODO dead codeVERBOSE_CHECK(checkEqual(1e6, RFDIAG.GetGeneratorMinFrequency(generator)));
    VERBOSE_CHECK(checkClose(12.75e9, RFDIAG.GetGeneratorMaxFrequency(generator), 0.0));
    // TODO dead code VERBOSE_CHECK(checkEqual(-120.0, RFDIAG.GetGeneratorMinLevel(generator)));
    // TODO dead code VERBOSE_CHECK(checkEqual(  25.0, RFDIAG.GetGeneratorMaxLevel(generator)));
  }
}

TEST(Source)
{
  PrintTestName();

  double frequency(1e6), level(-20.0), frequencyStep(1e6), levelStep(0.1);
  RFSrcPathS srcPaths[] = { RF_SRC_PATH_UNKNOWN,
                            RF_SRC_PATH_1, RF_SRC_PATH__0DB_GAIN_0DB_GAIN__0DB,  RF_SRC_PATH_2, RF_SRC_PATH__0DB_GAIN_8DB_GAIN__0DB,
                            RF_SRC_PATH_3, RF_SRC_PATH__0DB_GAIN_4DB_GAIN__0DB,  RF_SRC_PATH_4, RF_SRC_PATH__0DB_GAIN_0DB_THRU__0DB,
                            RF_SRC_PATH_5, RF_SRC_PATH__0DB_GAIN_0DB_THRU__4DB,  RF_SRC_PATH_6, RF_SRC_PATH__0DB_GAIN_4DB_THRU__0DB,
                            RF_SRC_PATH_7, RF_SRC_PATH__0DB_GAIN_4DB_THRU__4DB,  RF_SRC_PATH_8, RF_SRC_PATH__0DB_GAIN_8DB_THRU__0DB,
                            RF_SRC_PATH_9, RF_SRC_PATH__0DB_GAIN_0DB_THRU_12DB,  RF_SRC_PATH_10, RF_SRC_PATH__0DB_GAIN_0DB_THRU_16DB,
                            RF_SRC_PATH_11, RF_SRC_PATH__0DB_THRU_0DB_GAIN__0DB, RF_SRC_PATH_12, RF_SRC_PATH__0DB_THRU_0DB_THRU__0DB,
                            RF_SRC_PATH_13, RF_SRC_PATH__0DB_THRU_0DB_THRU__4DB, RF_SRC_PATH_14, RF_SRC_PATH__0DB_THRU_0DB_THRU__8DB,
                            RF_SRC_PATH_15, RF_SRC_PATH__0DB_THRU_0DB_THRU_12DB, RF_SRC_PATH_16, RF_SRC_PATH__0DB_THRU_0DB_THRU_16DB,
                            RF_SRC_PATH_17, RF_SRC_PATH__0DB_THRU_0DB_THRU_20DB, RF_SRC_PATH_18, RF_SRC_PATH_28DB_THRU_0DB_THRU_20DB,
                            RF_SRC_PATH_19, RF_SRC_PATH__0DB_THRU_0DB_GAIN__4DB };
/* TODO no setup selected & segv
  subTestHeader("RFDIAG.SetSource");
  for (auto const &srcPath : srcPaths) {
    if (verboseLevel() >= 3)
      std::cout<<srcPath<<std::endl;
    FloatM1D frequencyM1D(2, frequency), levelM1D(2, level);
    frequency += frequencyStep;
    level += levelStep;
    frequencyM1D.SetValue(1, frequency);
    levelM1D.SetValue(1, level);
    RFDIAG.SetSource(pinsAllRf, srcPath, level, frequency); // default Level2=UTL_VOID, Frequency2=UTL_VOID
    RFDIAG.SetSource(pinsAllRf, srcPath, levelM1D, frequencyM1D); // default Level2=UTL_VOID, Frequency2=UTL_VOID
    RFDIAG.SetSource(pinsAllRf, srcPath, level, frequency, level + levelStep);
    RFDIAG.SetSource(pinsAllRf, srcPath, level, frequency, level + levelStep, frequency + frequencyStep);
    RFDIAG.SetSource(pinsAllRf, srcPath, levelM1D, frequencyM1D, levelM1D + levelStep);
    RFDIAG.SetSource(pinsAllRf, srcPath, levelM1D, frequencyM1D, levelM1D + levelStep, frequencyM1D + frequencyStep);
    RFDIAG.SetSource(pinsAllRf, srcPath, level, frequency, level + levelStep, frequency + frequencyStep, level + levelStep);
    RFDIAG.SetSource(pinsAllRf, srcPath, levelM1D, frequencyM1D, levelM1D + levelStep, frequencyM1D + frequencyStep, level + levelStep);
  }*/

  subTestHeader("RFDIAG.SetSourceMux RFDIAG.SetSourcePort");
  RFMuxModeS muxModes[] {RF_MUX_ISOLATED, RF_MUX_INPUT_A, RF_MUX_INPUT_B, RF_MUX_2TONE, RF_MUX_OTHER_BRICK, RF_MUX_LO_MUX, RF_MUX_OTHER_MUX, RF_MUX_HMM, RF_MUX_TERM};
  RFPortSrcModeS portSrcModes[] {RF_PORT_SRC_MODE_ISOLATED, RF_PORT_SRC_MODE_A, RF_PORT_SRC_MODE_B};
  for (unsigned brick(0); brick < 5; ++brick)
    for (unsigned module(0); module < 5; ++module) {
      for (auto const &muxMode : muxModes) {
        if (verboseLevel() >= 3)
          std::cout<<"B"<<brick<<"M"<<module<<" "<<muxMode<<" f="<<frequency<<" l="<<level<<std::endl;
        bool isResult((brick == RF_BRICK_1 || brick == RF_BRICK_2) &&
                      (module >= RF_MODULE_1 && module <= RF_MODULE_3) &&
                      (muxMode >= RF_MUX_INPUT_A && muxMode <= RF_MUX_OTHER_MUX && muxMode != RF_MUX_LO_MUX));
        if ((module == RF_MODULE_1 && muxMode == RF_MUX_OTHER_MUX) || // TODO why?
            ((brick == RF_BRICK_1 || brick == RF_BRICK_2) && module == RF_MODULE_1 && muxMode == RF_MUX_OTHER_BRICK) || // TODO why?
            (module == RF_MODULE_2 && (muxMode == RF_MUX_INPUT_B || muxMode == RF_MUX_2TONE || muxMode == RF_MUX_OTHER_BRICK)) || // TODO why?
            (module == RF_MODULE_3 && muxMode != RF_MUX_INPUT_A))
          isResult = false;
        if (isResult)
          VERBOSE_CHECK_TRUE(RFDIAG.SetSourceMux(brick, module, frequency, level, muxMode));
        else
          VERBOSE_CHECK_FALSE(RFDIAG.SetSourceMux(brick, module, frequency, level, muxMode));
        FloatS1D frequencyS1D(2, frequency), levelS1D(2, level);
        frequency += frequencyStep;
        level += levelStep;
        frequencyS1D[1] = frequency;
        levelS1D[1] = level;
        VERBOSE_CHECK_FALSE(RFDIAG.SetSourceMux(brick, module, frequencyS1D, levelS1D, muxMode));
      }
      for (auto const &portSrcMode : portSrcModes) {
        if (verboseLevel() >= 3)
          std::cout<<"B"<<brick<<"M"<<module<<" "<<portSrcMode<<" f="<<frequency<<" l="<<level<<std::endl;
        bool isResult((brick == RF_BRICK_1 || brick == RF_BRICK_2) &&
                      (module >= RF_MODULE_1 && module <= RF_MODULE_3));
        if (isResult)
          VERBOSE_CHECK_TRUE(RFDIAG.SetSourcePort(brick, module, frequency, level, portSrcMode));
        else
          VERBOSE_CHECK_FALSE(RFDIAG.SetSourcePort(brick, module, frequency, level, portSrcMode));
        frequency += frequencyStep;
        level += levelStep;
      }
    }

  subTestHeader("RFDIAG.*SourcePath");
  for (auto const &srcPath : srcPaths) {
    if (verboseLevel() >= 3)
      std::cout<<srcPath<<std::endl;
    VERBOSE_CHECK(checkEqual(pinsAllRf, RF_SRC_PATH_UNKNOWN, RFDIAG.GetSourcePath(pinsAllRf))); // TODO
    VERBOSE_CHECK(checkClose(0.0, RFDIAG.GetSourceMaxLevel(srcPath, frequency), 0.0));
  }
}

TEST(Measure)
{
  PrintTestName();

  RFDIAG.WriteRegister(RF_BRICK_1, 0x10, 0x1234);
  UnsignedS rval = RFDIAG.ReadRegister(RF_BRICK_1, 0x10);

  VERBOSE(RF.DefineSetup("Setup_Measure", pinRf1, RF_MEASURE));
  VERBOSE(RF.ResolveSetup("Setup_Measure"));
  VERBOSE(RF.SelectSetup("Setup_Measure"));
  double frequency(1e6), level(-100.0), frequencyStep(1e6), levelStep(2.0);
  RFRcvPathS rcvPaths[] = {
    RF_RCV_PATH_1,  RF_RCV_PATH_0DB_GAIN_GAIN_GAIN,
    RF_RCV_PATH_2,  RF_RCV_PATH_0DB_GAIN_GAIN_THRU,
    RF_RCV_PATH_3,  RF_RCV_PATH_0DB_GAIN_THRU_THRU,
    RF_RCV_PATH_4,  RF_RCV_PATH_0DB_THRU_THRU_THRU,
    RF_RCV_PATH_5,  RF_RCV_PATH_12DB_THRU_THRU_THRU,
    RF_RCV_PATH_6,  RF_RCV_PATH_28DB_THRU_THRU_THRU,
    RF_RCV_PATH_7,  RF_RCV_PATH_REF_0DB_THRU_THRU,
    RF_RCV_PATH_8,  RF_RCV_PATH_REF_0DB_THRU_GAIN,
    RF_RCV_PATH_9,  RF_RCV_PATH_INC_6DB_GAIN_GAIN,
    RF_RCV_PATH_10, RF_RCV_PATH_INC_6DB_GAIN_THRU,
    RF_RCV_PATH_11, RF_RCV_PATH_INC_6DB_THRU_THRU,
    RF_RCV_PATH_12, RF_RCV_PATH_REF_6DB_GAIN_GAIN,
    RF_RCV_PATH_13, RF_RCV_PATH_REF_6DB_GAIN_THRU,
    RF_RCV_PATH_14, RF_RCV_PATH_REF_6DB_THRU_THRU,
    RF_RCV_PATH_15,
    RF_RCV_PATH_16,
    RF_RCV_PATH_17,
    RF_RCV_PATH_18,
    RF_RCV_PATH_19,
    RF_RCV_PATH_20
  };
  subTestHeader("RFDIAG.SetMeasureUser");
  for (auto const &rcvPath : rcvPaths) {
    if (verboseLevel() >= 3)
      std::cout<<rcvPath<<std::endl;
    RFDIAG.SetMeasureUser(pinRf1, rcvPath, RF_SCALAR, 0.0, 5e9, -1.1e6, RF_FILTER_LOW_PASS, 1e9, 400e6);
    VERBOSE_CHECK(checkEqual(pinRf1, rcvPath, RFDIAG.GetMeasurePath(pinRf1)));
    //RFDIAG.SetMeasureUser(pinRf1, rcvPath, const RFMeasureModeS& Mode, const FloatM1D& Level, const FloatM1D& Frequency, const FloatM1D& LOOffset, const RFFilterTypeS& FilterType, const FloatM1D& FilterFrequency, const FloatM1D& DiplexerFrequency, const RFIFPathS& if_path = RF_IF_PATH_AUTO, const UnsignedS& Harmonic = 1);
  }
  if (verboseLevel() >= 3)
    std::cout<<RFRcvPathS(RF_RCV_PATH_UNKNOWN)<<std::endl;
  RFDIAG.SetMeasureUser(pinRf1, RFRcvPathS(RF_RCV_PATH_UNKNOWN), RF_SCALAR, 0.0, 5e9, -1.1e6, RF_FILTER_LOW_PASS, 1e9, 400e6);
 // For Unknown path, based on level and frequency, SetMeasureUser() should select PATH_5 which is for SCALAR, Port LNA = TERM, RF LNA = OFF, Reflect Path Bypass, HighPower, using REFLECT path
  VERBOSE_CHECK(checkEqual(pinRf1, RFRcvPathS(RF_RCV_PATH_5), RFDIAG.GetMeasurePath(pinRf1)));
  //RFDIAG.SetDigitizer(pinRf1, 204.8e6, 128, 16, 999.0e6, RF_HIGH_PRECISION, 1, 1, RF_AVERAGE_UTP, false, const FloatS& Carrier, RF_IF_FREQUENCY, 0.0, const BoolS& SyncDDC, false, DSP_CONVERTER_AUTO);
  //TODO vary RFDIAG.SetDigitizer(pinRf1, 204.8e6, 128, 16, 999.0e6, const RFPrecisionS& Precision, const UnsignedS& Loops, const UnsignedS& Averages, const RFAverageModeS& AverageMode, const BoolS& LowSampling, const FloatS& Carrier, const RFFrequencyTypeS& FrequencyType, const FloatS& Frequency, const BoolS& SyncDDC, const BoolS& UTPSync, const DSPConverterSelectionS& ConverterSelection);

  subTestHeader("RFDIAG.SetLO");
  RFPortSrcModeS portSrcModes[] {RF_PORT_SRC_MODE_ISOLATED/*, RF_PORT_SRC_MODE_A*/, RF_PORT_SRC_MODE_B}; // TODO exception
  for (unsigned brick(0); brick < 5; ++brick)
    for (unsigned module(0); module < 5; ++module)
      for (auto const &portSrcMode : portSrcModes) {
        if (verboseLevel() >= 3)
          std::cout<<"B"<<brick<<"M"<<module<<" "<<portSrcMode<<std::endl;
        VERBOSE_CHECK_FALSE(RFDIAG.SetLO(brick, module, frequency, level, portSrcMode));
        frequency += frequencyStep;
        level += levelStep;
      }

  //subTestHeader("RFDIAG.SetDigitizerLOFrequency");
  //RFDIAG.SetDigitizerLOFrequency(pinRf1, FloatM1D(pinRf1.GetNumPins(), 204.8e6)); // TODO exception

  subTestHeader("RFDIAG.GetMeasureMaxLevel");
  for (auto const &rcvPath : rcvPaths) {
    if (verboseLevel() >= 3)
      std::cout<<rcvPath<<std::endl;
    double levelExp((rcvPath == RF_RCV_PATH_1) ? -42.0 :
                    (rcvPath == RF_RCV_PATH_2) ? -33.0 : 
                    (rcvPath == RF_RCV_PATH_3) ? -38.0 : -45.0);
    VERBOSE_CHECK(checkClose(levelExp, RFDIAG.GetMeasureMaxLevel(rcvPath, frequency), tolerance)); // default useDetector = false
    VERBOSE_CHECK(checkClose(levelExp, RFDIAG.GetMeasureMaxLevel(rcvPath, frequency, true), tolerance));
    frequency += frequencyStep;
  }

  //subTestHeader("RFDIAG.ConnectTrigger");
  //RFDIAG.ConnectTrigger(pinRf1); // TODO exception
  //RFDIAG.ConnectTrigger(pinRf1, const IntM& SyncLine);
  //subTestHeader("RFDIAG.GenerateTrigger");
  //RFDIAG.GenerateTrigger(pinRf1); // TODO exception

  //subTestHeader("RFDIAG.PowerAverage");
  //VERBOSE_CHECK(checkClose(0.0, RFDIAG.PowerAverage(FloatM1D(16, 0.0), 2), 0.0)); // TODO exception

  //RFDIAG.GetSweptMeasureTuningWords(const UnsignedS FreqIndex, unsigned long long& SWGTuningWord, unsigned long long& DDCTuningWord); // TODO do not test at this time, not implemented because caller (UNUSED_CODE;code commented)REDDRAGONBase::SetTuningWords
  VERBOSE(RF.DeleteSetup("Setup_Measure"));
}

TEST(Brick)
{
  PrintTestName();

  RFBrickMonitorS brickMonitors[] {RF_BRICK_P3_3V, RF_BRICK_P2_5V_FPGA, RF_BRICK_P1_2V_FPGA, RF_BRICK_P10V_GALI, RF_BRICK_MONITOR_IN4, RF_BRICK_MONITOR_IN5, RF_BRICK_MONITOR_IN6, RF_BRICK_MONITOR_MUX};
  for (unsigned brick(0); brick < 5; ++brick) {
    if (verboseLevel() >= 3)
      std::cout<<"B"<<brick<<std::endl;
    subTestHeader("RFDIAG.IsBrickValid");
    /* TODO if (brick == RF_BRICK_1 || brick == RF_BRICK_2)
      VERBOSE_CHECK_TRUE(RFDIAG.IsBrickValid(brick));
    else*/
      VERBOSE_CHECK_FALSE(RFDIAG.IsBrickValid(brick));
    subTestHeader("RFDIAG.GetFPGARevision");
    VERBOSE_CHECK(checkEqual(0, RFDIAG.GetFPGARevision(brick)));

    // TODO dead code RFDIAG.WriteTestRegister(brick, const UnsignedS& Address, const UnsignedS& Value);
    // TODO dead code VERBOSE_CHECK(checkEqual(0, RFDIAG.ReadTestRegister(brick, const UnsignedS& Address, UnsignedS SimValue=0)));

    subTestHeader("RFDIAG.WriteRegister");
    RFDIAG.WriteRegister(brick, LTXC::REDDRAGON_BRICK::BIG::MSB::TEST, 0x5555);
    subTestHeader("RFDIAG.ReadRegister");
    VERBOSE_CHECK(checkEqual(0/* TODO? 0x5555*/, RFDIAG.ReadRegister(brick, LTXC::REDDRAGON_BRICK::BIG::MSB::TEST))); // default SimValue=0
    VERBOSE_CHECK(checkEqual((brick == RF_BRICK_1 || brick == RF_BRICK_2) ? 0xaaaa : 0/* TODO*/, RFDIAG.ReadRegister(brick, LTXC::REDDRAGON_BRICK::BIG::MSB::TEST, 0xaaaa)));

    subTestHeader("RFDIAG.ReadBrickMonitor");
    for (auto const &monitor : brickMonitors) {
      if (verboseLevel() >= 3)
        std::cout<<" "<<monitor<<std::endl;
      VERBOSE_CHECK(checkClose((brick == RF_BRICK_1 || brick == RF_BRICK_2) ? 0.0 : -200.0/* TODO*/, RFDIAG.ReadBrickMonitor(brick, monitor), tolerance));
    }
    subTestHeader("RFDIAG.ProbeTestModule");
    VERBOSE_CHECK(checkEqual(0, RFDIAG.ProbeTestModule())); // TODO dead code?

    VERBOSE(RFDIAG.SetIFFilter(brick, 1, RF_MSB_FILTER_LP_900MHZ));
    VERBOSE(RFDIAG.SetIFFilter(brick, 2, RF_MSB_FILTER_LP_1900MHZ));
    VERBOSE(RFDIAG.SetIFFilter(brick, 3, RF_MSB_FILTER_LP_2400MHZ));
    VERBOSE(RFDIAG.SetIFFilter(brick, 4, RF_MSB_FILTER_BYPASS));

    VERBOSE(RFDIAG.SetIFDSA(brick, 1, 1 /*dB*/));
    VERBOSE(RFDIAG.SetIFDSA(brick, 2, 2 /*dB*/));
    VERBOSE(RFDIAG.SetIFDSA(brick, 3, 3 /*dB*/));
    VERBOSE(RFDIAG.SetIFDSA(brick, 4, 4 /*dB*/));

    VERBOSE(RFDIAG.ConnectIFOutput(brick, 1, RF_IF_TO_DIGITIZER));
    VERBOSE(RFDIAG.ConnectIFOutput(brick, 2, RF_IF_TO_ANALOG_MONITOR));

    subTestHeader("RFDIAG.Dump");
    //RFDIAG.Dump(brick); TODO crash
  }
}

TEST(Mux)
{
  PrintTestName();
  RF_MUX_TYPE muxTypes[] {RF_MUX_TYPE_QUAD, RF_MUX_TYPE_QUAD_8G, RF_MUX_TYPE_SINGLE, RF_MUX_TYPE_QUAD_15G};
  subTestHeader("RFDIAG.SetMuxType");
  for (auto const &muxType : muxTypes) {
    if (verboseLevel() >= 3)
      std::cout<<"muxType="<<muxType<<std::endl;
    RFDIAG.SetMuxType(muxType);
  }

  RFMuxMonitorS muxMonitors[] {RF_MUX_DETECTOR_1, RF_MUX_DETECTOR_2, RF_MUX_P5V_AMP_U37, RF_MUX_AMP2_P11V, RF_MUX_TEMP_1, RF_MUX_TEMP_2, RF_MUX_P3_3V_B1, RF_MUX_AMP1_P11V, RF_MUX_P3_3V_B2, RF_MUX_P3_3V_B3, RF_MUX_P10V, RF_MUX_VDD_AMP1, RF_MUX_VDD_AMP2};
  RFMuxModeS muxModes[] {RF_MUX_ISOLATED, RF_MUX_INPUT_A, RF_MUX_INPUT_B, RF_MUX_2TONE, RF_MUX_OTHER_BRICK, RF_MUX_LO_MUX, RF_MUX_OTHER_MUX, RF_MUX_HMM, RF_MUX_TERM}; // TODO crash?
  for (unsigned brick(0); brick < 5; ++brick)
    for (unsigned module(0); module < 5; ++module) {
      if (verboseLevel() >= 3)
        std::cout<<"B"<<brick<<"M"<<module<<std::endl;
      subTestHeader("RFDIAG.IsMuxValid");
      VERBOSE_CHECK_FALSE(RFDIAG.IsMuxValid(brick, module));
      subTestHeader("RFDIAG.GetMuxCPLDRevision");
      VERBOSE_CHECK(checkEqual(0, RFDIAG.GetMuxCPLDRevision(brick, module)));

      subTestHeader("RFDIAG.WriteMuxTestRegister ReadMuxTestRegister");
      RFDIAG.WriteMuxTestRegister(brick, module, 0x5555);
      VERBOSE_CHECK(checkEqual(0/* TODO*/, RFDIAG.ReadMuxTestRegister(brick, module)));

      // TODO dead code RFDIAG.WriteMuxRegister(brick, module, const UnsignedS& Address, const UnsignedS& Value);
      // TODO dead code VERBOSE_CHECK(checkEqual(0, RFDIAG.ReadMuxRegister(brick, module, const UnsignedS& Address)));

      //subTestHeader("RFDIAG.ReadMuxMonitor");
      for (auto const &monitor : muxMonitors) {
        //if (verboseLevel() >= 3)
        //  std::cout<<" "<<monitor<<std::endl;
        // TODO VERBOSE_CHECK(checkClose((brick == RF_BRICK_1 || brick == RF_BRICK_2) ? 0.0 : -200.0/* TODO*/, RFDIAG.ReadMuxMonitor(brick, module, monitor), tolerance));
      }

      //subTestHeader("RFDIAG.ReadMuxDetector");
      for (auto const &muxMode : muxModes) {
        //if (verboseLevel() >= 3)
        //  std::cout<<" "<<muxMode<<std::endl;
        //TODO VERBOSE_CHECK(checkClose(-200.0/* TODO*/, RFDIAG.ReadMuxDetector(brick, module, muxMode), tolerance));
        //TODO VERBOSE_CHECK(checkEqual(INVALIDU, RFDIAG.GetGeneratorID(brick, module, muxMode)));
#if 0
        RFDIAG.SetMux(brick, module, muxMode, const FloatS& DSAInput, const UnsignedS& Port, const FloatS& DSAOutput, const BoolS& Gain);
        RFDIAG.SetMux(brick, module, muxMode, const FloatS& DSAInput, const BoolS1D& Ports, const FloatS& DSAOutput, const BoolS& Gain);
        RFDIAG.SetMuxInput(brick, module, muxMode, const FloatS& DSA = UTL_VOID);
        RFDIAG.SetMuxInputDSA(brick, module, muxMode, const FloatS& DSA);
#endif
      }

      //subTestHeader("RFDIAG.ResetMux");
      //TODO exception RFDIAG.ResetMux(brick, module);
#if 0
  // SetMuxOutput - Setups one mux output section based on the port # (1-4). A dsa value (0.0dBm-31.75dBm) and gain mode (true or false) will be used.
  RFDIAG.SetMuxOutput(brick, module, const UnsignedS& Port, const FloatS& DSA, const BoolS& Gain);
  // SetMuxOutput - Setups the one or more mux output sections based on the boolean array of port #s (1-4). A unique dsa value (0.0dBm-31.75dBm) and gain mode (true or false) will be used.
  RFDIAG.SetMuxOutput(brick, module, const BoolS1D& PortList, const FloatS& DSA, const BoolS& Gain);
  // SetMuxOutputDSA - Sets a single output dsa to a specific value (0dBm-31.75dBm) based on a port # (1-4).
  RFDIAG.SetMuxOutputDSA(brick, module, const UnsignedS& Port, const FloatS& DSA);
  // SetMuxOutputDSA - Sets one or more dsas to a unique value (0dBm-31.75dBm) based on the port # (1-4). The boolean array of ports will define which ones will be set.
  RFDIAG.SetMuxOutputDSA(brick, module, const BoolS1D& Ports, const FloatS& DSA);
  // SetMuxOutputDSA - Sets one or more output dsas to a distinct value (0dBm-31.75dBm). If a particular value in the array is set to -1.0, the corresponding dsa will not be affected.
  RFDIAG.SetMuxOutputDSA(brick, module, const FloatS1D& DSA);

  // SetMuxOutputTerminated - Terminates a single port. Output dsa will be set to 31.75dBm.
  RFDIAG.SetMuxOutputTerminated(brick, module, const UnsignedS& Port);

  // SetMuxOutputTerminated - Terminates one or more ports based on the boolena array of port #s (1-4).
  RFDIAG.SetMuxOutputTerminated(brick, module, const BoolS1D& Ports);

  // TODO dead code RFDIAG.SetMuxSrcNoise(brick, module, const BoolS& NoiseOn);
  // TODO dead code RFDIAG.SetMuxDigPot(brick, module, const RFPortDigPotS& DigPot, const UnsignedS& Value);
  // TODO dead code? RFDIAG.CalibrateMuxPA(brick, module, const RFPortDigPotS& DigPot = RF_PORT_DIG_POT_1_CH_1);

  // FlipMuxSwitches - Flips one or more switches to their opossite position. Switch names could be ORed to enable multiple swicthes version.
  RFDIAG.FlipMuxSwitches(brick, module, const RF_MUX_SWITCH Switch);
#endif
  // TODO dead code RFDIAG.DumpMux(brick, module);
    }
}
#if 0
TEST(Port)
{
  PrintTestName();

  VERBOSE_CHECK_TRUE(RFDIAG.IsPortValid(brick, module));

  // returns the revision # of the module CPLD (returns 0 if module is not present).
  VERBOSE_CHECK(checkEqual(0, RFDIAG.GetPortCPLDRevision(brick, module)));

  // writes a 16 bit value to the test register.
  RFDIAG.WritePortTestRegister(brick, module, const UnsignedS& Value);

  // returns a 16 bit value from the test register.
  VERBOSE_CHECK(checkEqual(0, RFDIAG.ReadPortTestRegister(brick, module)));

  // TODO dead code RFDIAG.WritePortRegister(brick, module, const UnsignedS& Address, const UnsignedS& Value);
  // TODO dead code VERBOSE_CHECK(checkEqual(0, RFDIAG.ReadPortRegister(brick, module, const UnsignedS& Address));

  // returns a voltage in V or a current in A or a temperature in C according to the selection made from enum RF_PORT_MONITOR defined above.
  VERBOSE_CHECK(checkClosel(0.0, RFDIAG.ReadPortMonitor(brick, module, const RFPortMonitorS& Monitor, const FloatS& DetectorWait = 50e-3), 0.0));

  // sets up the port to a known state (port terminated, bypass amplifiers, discriminators, diplexers and filters)
  RFDIAG.ResetPort(brick, module);

  // sets up the source path (other ports are terminated if not in measure mode)
  RFDIAG.SetPortSrc(brick, module, const RFPortSrcModeS& Mode, const FloatS& DSAInput, const BoolS& Gain, const UnsignedS& Port, const FloatS& DSAOutput);

  // sets up the input section of the source path
  RFDIAG.SetPortSrcInput(brick, module, const RFPortSrcModeS& Mode, const FloatS& DSA, const BoolS& Gain);

  // programs the source input dsa to the specified value
  RFDIAG.SetPortSrcInputDSA(brick, module, const RFPortSrcModeS& Mode, const FloatS& DSA);

  // sets up the output section of the source path
  RFDIAG.SetPortSrcOutput(brick, module, const UnsignedS& Port, const FloatS& DSA);

  // programs the source output dsa to the specified value
  RFDIAG.SetPortSrcOutputDSA(brick, module, const UnsignedS& Port, const FloatS& DSA);

  // programs the source noise
  RFDIAG.SetPortSrcNoise(brick, module, const BoolS& Noise, const UnsignedS& Port);

  // sets up the measure path
  RFDIAG.SetPortRcv(brick, module, const UnsignedS& Path);

  // sets up the measure path
  RFDIAG.SetPortRcv(brick, module, const UnsignedS& Port, const RFPortRcvModeS& Mode, const FloatS& DSAIn, const BoolS& Gain1, const BoolS& Gain2, const RFPortDiscriminatorS& Discriminator, const BoolS& Gain3, const BoolS& LOTerminated, const BoolS& LOLowFrequency, const RFPortDiplexerS& Diplexer, const FloatS& DSA, const RFPortFilterS& Filter, const FloatS& DSAVector = UTL_VOID);

  // sets up the input section of the measure path (coupler mode, output dsa and gain stage - other ports are terminated if not sourcing)
  RFDIAG.SetPortRcvInput(brick, module, const UnsignedS& Port, const RFPortRcvModeS& Mode, const FloatS& DSA, const BoolS& Gain, const FloatS& DSAVector = UTL_VOID);

  // sets up the rf section of the measure path (1st gain stage, discriminator, 2nd gain stage, lo input and lo gain stage)
  RFDIAG.SetPortRcvRF(brick, module, const BoolS& Gain1, const RFPortDiscriminatorS& Discriminator, const BoolS& Gain2, const BoolS& LOTerminated = UTL_VOID, const BoolS& LOLowFrequency = UTL_VOID);

  // sets the discriminator on the receive path
  RFDIAG.SetPortRcvRFDiscriminator(brick, module, const RFPortDiscriminatorS& Discriminator);

  // sets the discriminator on the receive path
  RFDIAG.SetPortRcvRFDiscriminator(const PinML& Pins, const RFPortDiscriminatorS& Discriminator);

  // sets up the if section of the measure path (diplexer, IF dsa and filter)
  RFDIAG.SetPortRcvIF(brick, module, const RFPortDiplexerS& Diplexer, const FloatS& DSA, const RFPortFilterS& Filter);

  // programs source output dsas in dB for the given pins
  RFDIAG.SetPortOutputDSA(const PinML& Pins, const FloatM1D& DSAs);
  
  // programs source output dsas to the given code (0-127) for the given pins
  RFDIAG.SetPortOutputDSA(const PinML& Pins, const UnsignedM1D& DSAs);
  
  RFDIAG.SetPortOutputDSA(brick, module, const UnsignedS& Port, const FloatS& DSA);
  
  // programs source output dsas in dB for the given pins
  RFDIAG.SetPortVectorDSA(const PinML& Pins, const FloatM1D& DSAs);
  
    // programs source output dsas to the given code (0-127) for the given pins
  RFDIAG.SetPortVectorDSA(const PinML& Pins, const UnsignedM1D& DSAs);
  
    // SetPortVectorDSA - Sets a single output dsa to a specific value (0dBm-31.75dBm) based on a port # (1-4).
  RFDIAG.SetPortVectorDSA(brick, module, const UnsignedS& Port, const FloatS& DSA);

  // flips the state of the specified switches base on RF_PORT_U?? constants
  RFDIAG.FlipPortSwitches(brick, module, const RF_PORT_SWITCH Switch);

  // erases the entire flash memory
  RFDIAG.EraseFlash(brick, module);

  // writes a 16 bit values to a specifc address in the flash memory
  RFDIAG.WriteFlash(brick, module, const UnsignedS& Address, const UnsignedS& Value);

  // reads back a 16 bit value from the specified addres on the flash memory
  VERBOSE_CHECK(checkEqual(0, RFDIAG.ReadFlash(brick, module, const UnsignedS& Address)));

  // writes a 8 bit value to the digital potentiometer
  RFDIAG.SetPortDigPot(brick, module, const RFPortDigPotS& DigPot, const UnsignedS& Value);

  // calibrates the power amplifier current and stores the digi pot value in the flash memory
  RFDIAG.CalibratePA(brick, module, const RFPortDigPotS& DigPot = RF_PORT_DIG_POT_1_CH_1);

  // dump te contents of the port module
  RFDIAG.DumpPort(brick, module);
}

TEST(Module)
{
  PrintTestName();

  VERBOSE_CHECK_TRUE(RFDIAG.IsModuleValid(brick, module));

  // TODO dead code VERBOSE_CHECK(checkEqual(0, RFDIAG.GetModuleCPLDRevision(brick, module)));
  // TODO dead code RFDIAG.WriteModuleTestRegister(brick, module, const UnsignedS& Value);
  // TODO dead code VERBOSE_CHECK(checkEqual(0, RFDIAG.ReadModuleTestRegister(brick, module, UnsignedS SimValue=0)));
  // TODO dead code RFDIAG.WriteModuleRegister(brick, module, const UnsignedS& Address, const UnsignedS& Value);
  // TODO dead code VERBOSE_CHECK(checkEqual(0, RFDIAG.ReadModuleRegister(brick, module, const UnsignedS& Address, UnsignedS SimValue=0)));
  // TODO dead code? RFDIAG.ResetModule(brick, module); hmm only caller

  // dump the contents of the module
  RFDIAG.DumpModule(brick, module);
}

TEST(NegativeHMM)
{
  PrintTestName();

  VERBOSE_CHECK_FALSE(RFDIAG.IsHmmValid(brick, module));

  // returns the revision # of the module CPLD (returns 0 if module is not present).
  VERBOSE_CHECK(checkEqual(0, RFDIAG.GetHmmCPLDRevision(brick, module)));

  // writes a 16 bit value to the test register.
  RFDIAG.WriteHmmTestRegister(brick, module, const UnsignedS& Value);

  // returns a 16 bit value from the test register.
  VERBOSE_CHECK(checkEqual(0, RFDIAG.ReadHmmTestRegister(brick, module, UnsignedS SimValue=0)));

  // writes the given value to the given register.
  RFDIAG.WriteHmmRegister(brick, module, const UnsignedS& Address, const UnsignedS& Value);

  // reads back from the given register.
  VERBOSE_CHECK(checkEqual(0, RFDIAG.ReadHmmRegister(brick, module, const UnsignedS& Address, UnsignedS SimValue=0)));

  // returns a voltage in V or a current in A or a temperature in C according to the selection made from enum RF_PORT_MONITOR defined above.
  VERBOSE_CHECK(checkEqual(0.0, RFDIAG.ReadHmmMonitor(brick, module, const RFHmmMonitorS& Monitor, const FloatS& DetectorWait = 50e-3)));

  // sets up the if section of the measure path (IF dsa and filter)
  RFDIAG.SetHmmRcvIF(brick, module, const FloatS& DSA, const RFHmmIFFilterS& Filter, const UnsignedS& Chan = 0);

  // programs the IF dsa to the specified value
  RFDIAG.SetHmmIFDSA(brick, module, const FloatS& DSA, const UnsignedS& Chan = 0);

  // programs the value of the IF Filter based on RF_HMM_FILTER constants
  RFDIAG.SetHmmIFFilter(brick, module, const RFHmmIFFilterS& Filter, const UnsignedS& Chan = 0);

  // flips the state of the specified switches based on RF_HMM_SWITCH constants
  RFDIAG.FlipHmmSwitches(brick, module, const RF_PORT_SWITCH Switch, const UnsignedS& Chan = 0);

  // writes a 8 bit value to the digital potentiometer
  RFDIAG.SetHmmDigPot(brick, module, const RFHmmDigPotS& DigPot, const UnsignedS& Value);

  // calibrates the power amplifier current and stores the digi pot value in the flash memory
  RFDIAG.CalibrateHmmLO(brick, module, const UnsignedS& Chan = 0);
}

TEST(Calibration)
{
  PrintTestName();

  VERBOSE_CHECK(checkEqual(UTL_RF_CAL_OBJECT*, GetCalObject()));

  // returns a pointer to the HMM calibration object
  VERBOSE_CHECK(checkEqual(UTL_CAL_OBJECT*, RFDIAG.GetCalObject(const StringS& CalObjName)));
  
  //returns a pointer to the calibration object based on RF_SYSTEM
  VERBOSE_CHECK(checkEqual(UTL_CAL_OBJECT*, GetCalObject(RF_SYSTEM sysType)));

  // saves factory dsa calfactors
  RFDIAG.WriteMuxDSACalFactors(brick, module, const UnsignedS2D& AmpOff, const UnsignedS2D& AmpOn);

  // reads back factory dsa calfactors
  RFDIAG.ReadMuxDSACalFactors(brick, module, UnsignedS2D& AmpOff, UnsignedS2D& AmpOn);

  // set cal factors to be nominal
  RFDIAG.UseNominalCalFactor(const RFNominalCalFactorS& CalFactor);

  // For systems with multiple Vaunix external sources, use this
  // to set the serial number of the source you want to use.
  // Otherwise, the system will use the first one it finds.
  RFDIAG.SetExternalSourceSerialNumber(const IntS& serialNum);

  RFDIAG.ReadAutoCalLoadBoardFactors (const PinM& Pin, const RFAutoCalConnectModeS& Mode, const FloatM& Frequency, FloatM1D& Result, const FloatM1D& SimData);
  RFDIAG.ReadAutoCalLoadBoardFactors (const PinML& Pins, const RFAutoCalConnectModeS& Mode, const FloatM1D& Frequency, FloatM2D& Result, const FloatM2D& SimData);
  RFDIAG.ReadAutoCalLoadBoardFactors (const PinM& Pin1, const PinM& Pin2, const RFAutoCalConnectModeS& Mode, const FloatM& Frequency, FloatM1D& Result, const FloatM1D& SimData);
  RFDIAG.ReadAutoCalLoadBoardFactors (const PinML& Pins1, const PinML& Pins2, const RFAutoCalConnectModeS& Mode, const FloatM1D& Frequency, FloatM2D& Result, const FloatM2D& SimData);
    
  RFDIAG.SetAutoCalLoadBoardExternalSource(const FloatM& Level, const FloatM& Frequency);
  RFDIAG.SetAutoCalLoadBoardExternalSource (const FloatM1D& Level, const FloatM1D& Frequency);

  VERBOSE_CHECK(checkEqual(RFAutoCalStatusS, RFDIAG.OpenAutoCalLoadBoard(const BoolS& printFileInfo)));
  VERBOSE_CHECK(checkEqual(RFAutoCalStatusS, RFDIAG.CloseAutoCalLoadBoard(const BoolS& printFileInfo)));

  VERBOSE_CHECK(checkEqual(0, RFDIAG.DigOptionToDigIndex(const RFPortS& Port, const UnsignedS& Option)));
}

TEST(NegativeNighthawk)
{
  PrintTestName();

  RFDIAG.SetNighthawkTestHeadTypeDMDx(void);
  RFDIAG.ConnectNighthawkLJCToPort(const unsigned PortNum);
  RFDIAG.ConnectNighthawkAutoCalLoadBoardPortToPort (const unsigned PortNum1, const unsigned PortNum2);
  RFDIAG.ConnectNighthawkAutoCalLoadBoardPortToResource (const unsigned PortNum, const unsigned ResourceNum);

  RFDIAG.WriteNighthawkSrcReg(brick, const unsigned reg, const unsigned value);
  RFDIAG.WriteNighthawkSynthReg(brick, const unsigned reg, const unsigned value);
  RFDIAG.WriteNighthawkMeasReg(brick, const unsigned reg, const unsigned value);
  RFDIAG.WriteNighthawkAwgDac(brick, const RFNHAwgDacS& dac, const unsigned page, const unsigned reg, const unsigned value);
  RFDIAG.WriteNighthawkDigReg(brick, const unsigned reg, const unsigned value);
  RFDIAG.WriteNighthawkCpeReg(brick, const unsigned reg, const unsigned value);

  VERBOSE_CHECK(checkEqual(0, RFDIAG.ReadNighthawkSrcReg(brick, const unsigned reg)));
  VERBOSE_CHECK(checkEqual(0, RFDIAG.ReadNighthawkSynthReg(brick, const unsigned reg)));
  VERBOSE_CHECK(checkEqual(0, RFDIAG.ReadNighthawkMeasReg(brick, const unsigned reg)));
  VERBOSE_CHECK(checkEqual(0, RFDIAG.ReadNighthawkAwgDac(brick, const RFNHAwgDacS& dac, const unsigned page, const unsigned reg)));
  VERBOSE_CHECK(checkEqual(0, RFDIAG.ReadNighthawkDigReg(brick, const unsigned reg)));
  VERBOSE_CHECK(checkEqual(0, RFDIAG.ReadNighthawkCpeReg(brick, const unsigned reg)));

  RFDIAG.WriteNighthawkAwgMemory(brick, const unsigned startAddr, unsigned* data, const unsigned nelem);
  RFDIAG.ReadNighthawkAwgMemory(brick, const unsigned startAddr, unsigned* data, const unsigned nelem);

  RFDIAG.StartNighthawkAwg(brick, const unsigned startAddr, const unsigned length, const unsigned loops);
  RFDIAG.StopNighthawkAwg(brick);

  RFDIAG.WriteNighthawkDigMemory(brick, const unsigned startAddr, unsigned* data, const unsigned nelem);
  RFDIAG.ReadNighthawkDigMemory(brick, const unsigned startAddr, unsigned* data, const unsigned nelem);

  RFDIAG.ClearNighthawkWaveformMemory(brick); //Can be used in place of StartNighthawkDig to clear dma buffer

  //This version does hi-precision read
  RFDIAG.ReadNighthawkWaveform(const unsigned chan,const unsigned startAddr, double* data, const unsigned nelem, const unsigned averages, const BoolS& raw=false);
  //This version does low-precision read. UTP averaging is not allowed in low-precision
  RFDIAG.ReadNighthawkWaveformLP(const unsigned chan,const unsigned startAddr, double* data, const unsigned nelem, const BoolS& raw=false);
  
  RFDIAG.StartNighthawkDig(brick,const unsigned startAddr, const unsigned length, const unsigned loops);
  RFDIAG.StartNighthawkDig(brick,const unsigned startAddr, const unsigned length, const unsigned loops, const unsigned decimationRatio, const double sampleRate, const double ncoFreq);
  RFDIAG.StopNighthawkDig(brick);
  
  RFDIAG.StartNighthawkSynchronized(brick,const unsigned AwgStartAddr, const unsigned AwgLength, const unsigned AwgLoops, const unsigned DigStartAddr, const unsigned DigLength, const unsigned DigLoops);

  RFDIAG.EnableNighthawkLog(void);
  RFDIAG.DisableNighthawkLog(void);

  RFDIAG.DumpNighthawkMeasSetup(brick);
  RFDIAG.DumpNighthawkDigConnections(brick);
  
  RFDIAG.NighthawkCpeFlashReadCmd(brick, const unsigned cpeModule, const unsigned flashCmd, const unsigned addr, unsigned char *data, const unsigned numDataBytes);
  RFDIAG.NighthawkCpeFlashWriteCmd(brick, const unsigned cpeModule, const unsigned flashCmd, const unsigned addr, unsigned char *data, const unsigned numDataBytes);

  /**************************NH Source Control******************************/
  RFDIAG.SetNighthawkSrcFilter(brick, const RFNHSourceFilterS&   Filter );
  RFDIAG.SetNighthawkSrcLOFilter(brick, double LOFreq );
  RFDIAG.SetNighthawkSrcPath(brick, const RFNHSourcePathS&   Path );
  RFDIAG.SetNighthawkSrcDsa(brick, const RFNHSrcDsaSelS&   sel, const UnsignedS value);

  /***************************NH Synthesizer Control*********************/
  RFDIAG.SetNighthawkSynthPath(brick, const RFNHSynthPathS&   path );
  RFDIAG.SetNighthawkSynthSrc(brick, UnsignedS pwr ,double freq, UnsignedS cp_curr);
  RFDIAG.SetNighthawkSynthSrc(brick, UnsignedS pwr ,double freq);
  RFDIAG.SetNighthawkSynthMsr(brick, UnsignedS pwr, double freq, UnsignedS cp_curr);
  RFDIAG.SetNighthawkSynthMsr(brick, UnsignedS pwr, double freq);
  RFDIAG.SetNighthawkSynthDutClk(brick, double freq);
  RFDIAG.SetNighthawkSynthDutDsa(brick, UnsignedS value);
    
  /*************************NH  AWG Control *************************/
  RFDIAG.LoadNighthawkAwgMarker(brick,const DSPMarkerS& marker, const UnsignedS1D& data, const BoolS& singleShot=false);
  RFDIAG.EnableNighthawkAwgMarker(brick,const DSPMarkerS& marker);
  RFDIAG.DisableNighthawkAwgMarker(brick,const DSPMarkerS& marker);
  RFDIAG.ClearNighthawkAwgMarker(brick,const DSPMarkerS& marker);

  RFDIAG.SetNighthawkAwgPath(brick, const RFNHAwgPathS& path);

  RFDIAG.SetNighthawkAwgOffset(brick,const RFNHAwgDacS& dac,double voltage);
  RFDIAG.SetNighthawkAwgGain(brick,const RFNHAwgDacS& dac,double voltage);
  RFDIAG.SetNighthawkAwgDCOutput(brick,const RFNHAwgDacS& dac, double voltage);

  RFDIAG.SetNighthawkAwgOffset(brick,const RFNHAwgDacS& dac,UnsignedS code);
  RFDIAG.SetNighthawkAwgGain(brick,const RFNHAwgDacS& dac,UnsignedS code);
  RFDIAG.SetNighthawkAwgDCOutput(brick,const RFNHAwgDacS& dac, UnsignedS code);


  RFDIAG.DumpNighthawkAwgDacRegisters(brick);
  RFDIAG.SetNighthawkAwgSampleRate(brick, double freq, UnsignedS interpolationRatio=1, BoolS zeroHold=false);
  RFDIAG.SetNighthawkAwgMode(brick,const RFNHAwgModeS& mode);
  RFDIAG.SetNighthawkAwgUpconverter(brick,const RFNHAwgDacS& dac, double NCOFreq, double SampleRate);

  /*******************************Read/Write Register control*************************/
  RFDIAG.WriteNighthawkRegister(brick, unsigned regNum, unsigned value);
  VERBOSE_CHECK(checkEqual(0, RFDIAG.ReadNighthawkRegister(brick, unsigned regNum)));
  VERBOSE_CHECK_FALSE(RFDIAG.IsNighthawkCPIn(void));

  /*******************************Read/Write cal to flash*************************/
  RFDIAG.WriteNighthawkCalToFlash(brick, const StringS& fileName);
  RFDIAG.ReadNighthawkCalFromFlash(brick, const StringS& fileName);
  RFDIAG.ClearNighthawkCalFromFlash(brick);  

  RFDIAG.WriteNighthawkCpeCalToFlash  (brick, const UnsignedS cpeModule, const StringS& fileName);
  RFDIAG.ReadNighthawkCpeCalFromFlash (brick, const UnsignedS cpeModule, const StringS& fileName);
  RFDIAG.ClearNighthawkCpeCalFromFlash(brick, const UnsignedS cpeModule);  

  /*************************NH Digitizer Control *************************/
  RFDIAG.SetNighthawkDigPath( const RFNHDigPathS& path, const UnsignedS& channel);

  RFDIAG.ConnectNighthawkDigBB(const RFNHDigBBGainS gain, const RFNHDigBBImpedanceS z, const RFNHDigBBOffsetS off, const UnsignedS channel);
  RFDIAG.ConnectNighthawkDigIF(const UnsignedS channel);
  RFDIAG.ConnectNighthawkDigBBForCalibration(const RFNHDigBBGainS gain, const RFNHDigBBImpedanceS z, const RFNHDigBBOffsetS off, const UnsignedS channel);

  RFDIAG.ConnectNighthawkDigCalBBOffset(const RFNHDigBBGainS gain , const  RFNHDigBBImpedanceS z,const UnsignedS channel);
  RFDIAG.ConnectNighthawkDigCalBBOffset(const RFNHDigBBGainS gain , const  RFNHDigBBImpedanceS z,const UnsignedS channel, const RFNHDigBBOffsetS off);
  
  RFDIAG.ConnectNighthawkDigCalBBGainImpedance(const RFNHDigBBGainS gain , const  RFNHDigBBImpedanceS z,const UnsignedS channel);
  RFDIAG.ConnectNighthawkDigCalBBGainImpedance(const RFNHDigBBGainS gain , const  RFNHDigBBImpedanceS z,const UnsignedS channel, const RFNHDigBBOffsetS off);

  RFDIAG.ConnectNighthawkDigCalBBGain(const RFNHDigBBGainS gain , const UnsignedS channel);
  RFDIAG.ConnectNighthawkDigCalIF(const UnsignedS channel);

  RFDIAG.SetNighthawkDigCalDac(brick, const RFNHDigDeviceS& device, const UnsignedS& chan, const UnsignedS& value);
  RFDIAG.SetNighthawkDigAdcReg(brick, const UnsignedS& chan, const UnsignedS& addr, const UnsignedS& data);

  RFDIAG.SetNighthawkDigSampleRate(brick, double freq);
  VERBOSE_CHECK_FALSE(RFDIAG.WaitNighthawkDig(brick, double timeout));
  VERBOSE_CHECK_FALSE(RFDIAG.WaitNighthawkDig(brick, double timeout, const UnsignedS chan));
  VERBOSE_CHECK(checkClose(0.0, RFDIAG.GetNighthawkBBGainCalFactor(const UnsignedS Brick, const UnsignedS Channel, unsigned Impedance, unsigned Range), 0.0));

  /*************************NH Recv control*************************/
  RFDIAG.SetNighthawkRecvDsa(const RFNHRecvDsaS& sel, const UnsignedS port, UnsignedS value);
  RFDIAG.SetNighthawkRecvPath(const RFNHRecvGainS& gain, const RFNHRecvDiscS& disc, const RFNHRecvFEPathS& fePath, const RFNHRecvIFFilterS& filter, UnsignedS port);

  /*************************NH CPE control*************************/
  RFDIAG.SetNighthawkCpeMux(brick, unsigned cpeModule, unsigned value);
  VERBOSE_CHECK(checkEqual(0, RFDIAG.GetNighthawkCpeMux(brick, unsigned cpeModule)));
  VERBOSE_CHECK_FALSE(RFDIAG.IsNighthawkCpePresent(brick, const UnsignedS cpeModule));
  RFDIAG.NighthawkCpeSetPowerState(brick, const BoolS powerOn);

  /****************************NH Commands to read ADC's************************************/
  VERBOSE_CHECK(checkEqual(0.0, RFDIAG.GetNighthawkRecvAdc(const RFNHRecvAdcS& sel, const UnsignedS port, UnsignedS average)));
  VERBOSE_CHECK(checkEqual(0.0, RFDIAG.GetNighthawkSrcAdc(brick, const RFNHSrcAdcS& sel, UnsignedS average)));
  VERBOSE_CHECK(checkEqual(0.0, RFDIAG.GetNighthawkSynthAdc(brick, const RFNHSynthAdcS& sel, UnsignedS average)));
  VERBOSE_CHECK(checkEqual(0.0, RFDIAG.GetNighthawkAwgAdc(brick, const RFNHAwgAdcS& sel, UnsignedS average)));

  RFDIAG.GetNighthawkBoardTemp(brick, FloatS& Temp1, FloatS& Temp2 = UTL_VOID, FloatS& Temp3 = UTL_VOID, FloatS& Temp4 = UTL_VOID, module = 0);
  VERBOSE_CHECK(checkEqual("", RFDIAG.GetNighthawkCpinRev(brick)));
  VERBOSE_CHECK(checkEqual(0, RFDIAG.GetNighthawkCalStorageSize(brick)));

  RFDIAG.GetNighthawkPowerStats(brick, FloatS1D& Results);

  /*************************NH Accessors for Module Info **********************************/

  /**********************************  GetNighthawkBoardInfo **************************************************/
  /* This is a general purpose function to Read Module Info                                                   */
  /* It takes a module parameter to identify the module of intrest                                            */
  /* Module:                                                                                                  */
  /* 0=NightHawk Instrument, 1=BaseBoard, 2=AWG, 3=LED, 4=Clock, 5=SRC, 6=Dig, 7=Recv, 8=Synth                */
  /************************************************************************************************************/
  RFDIAG.GetNighthawkBoardInfo(brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision, module = 0);

  /************************************************************************************************************/
  /* These are dedicated functions to Read Module Info from specific modules                                  */
  /************************************************************************************************************/
  RFDIAG.GetNighthawkUnitInfo(brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);
  RFDIAG.GetNighthawkBaseBoardInfo(brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);
  RFDIAG.GetNighthawkAWGBoardInfo(brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);
  RFDIAG.GetNighthawkLEDBoardInfo(brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);
  RFDIAG.GetNighthawkClockBoardInfo(brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);
  RFDIAG.GetNighthawkSrcBoardInfo(brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);
  RFDIAG.GetNighthawkRecvBoardInfo(brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);
  RFDIAG.GetNighthawkSynBoardInfo(brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);
  RFDIAG.GetNighthawkDigBoardInfo(brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);

  /*********************************   Obsolete **********************************************************/
  RFDIAG.GetNighthawkSynBoardInfo(brick, StringS& PartNumber, StringS& SerialNumber);
  RFDIAG.GetNighthawkSrcBoardInfo(brick, StringS& PartNumber, StringS& SerialNumber);
  RFDIAG.GetNighthawkRecvBoardInfo(brick, StringS& PartNumber, StringS& SerialNumber);
  RFDIAG.GetNighthawkDigBoardInfo(brick, StringS& PartNumber, StringS& SerialNumber);

  /**********************************  SetNighthawkBoardInfo **************************************************/
  /* This is a general purpose function to Write Module Info                                                  */
  /* It takes a module parameter to identify the module of intrest                                            */
  /* Module:                                                                                                  */
  /* 0=NightHawk Instrument, 1=BaseBoard, 2=AWG, 3=LED, 4=Clock, 5=SRC, 6=Dig, 7=Recv, 8=Synth                */
  /************************************************************************************************************/
  RFDIAG.SetNighthawkBoardInfo(brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision, module);

  /************************************************************************************************************/
  /* These are dedicated functions to Write Module Info to specific modules                                   */
  /************************************************************************************************************/
  RFDIAG.SetNighthawkUnitInfo(brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);
  RFDIAG.SetNighthawkBaseBoardInfo(brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);
  RFDIAG.SetNighthawkAWGBoardInfo(brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);
  RFDIAG.SetNighthawkLEDBoardInfo(brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);
  RFDIAG.SetNighthawkClockBoardInfo(brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);
  RFDIAG.SetNighthawkSrcBoardInfo(brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);
  RFDIAG.SetNighthawkRecvBoardInfo(brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);
  RFDIAG.SetNighthawkSynBoardInfo(brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);
  RFDIAG.SetNighthawkDigBoardInfo(brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);
}

TEST(Debug)
{
  PrintTestName();

  RFDIAG.SetDebug(const RFDebugS& Debug);
}
#endif
#endif // skipit
