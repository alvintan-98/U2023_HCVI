/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// This unit tests all the functionality of the REDDRAGON rf diag driver.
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

  void processEvent(UTL_DRIVER_EVENT event) {
    static UTL_DRIVER_MANAGER *drvMgr(UTL_DRIVER_MANAGER::GetDriverManager());
    drvMgr->GetDriver("reddragon")->ProcessEvent(event);
  }

  bool isXSeries(true);
}

TEST(SYS)
{
  PrintTestName();
  isXSeries = !LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("Xseries");

  VERBOSE_CHECK(checkEqual(pinRf1, true, pinRf1.Valid()));
  VERBOSE_CHECK(checkEqual(pinsAllRf, true, pinsAllRf.Valid()));

  // Test_SysInfo[] needs to match the unison_config RD_BRICK content
  struct Test_SysInfo {
    unsigned slot;
    unsigned prefix;
    unsigned partNumber;
    unsigned variation;
  };

  std::vector<Test_SysInfo> const valuesPhoenix {
    {20, 979, 1748, 0},
    {21, 979, 1748, 0}
  };

  std::vector<Test_SysInfo> const valuesXseries {
    {228, 979, 1748, 0},
    {229, 979, 1748, 0}
  };

  std::vector<Test_SysInfo> const &values(isXSeries ? valuesXseries : valuesPhoenix);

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
}

// Test the default property values
TEST(Defaults)
{
  PrintTestName();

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
}

// Negative tests
// Test Error message expected from APIs (exception path in routines)
// To see all output errors:
//   setenv LTX_UT_ERROR_HANDLER Learn
TEST(Negative)
{
  PrintTestName();

  // Setup
  NEGATIVE(RFDIAG.GetAWGPins(pinsAllRf)); // No setup currently selected

  // Configuration
  NEGATIVE(RFDIAG.IsHummingbird()); // Invalid task
  NEGATIVE(RFDIAG.GetMuxModule(pinRf1)); // No setup currently selected


  NEGATIVE(RFDIAG.DigOptionToDigIndex(RF_PORT_1,1)); // This API is not supported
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
  unsigned slotDig[] {11, INVALIDU, INVALIDU, INVALIDU/* TODO INVALIDU*/}; // max 4 digs
  for (int idx(0); idx < 4; ++idx)
    VERBOSE_CHECK(checkEqual(slotDig[idx], RFDIAG.GetDIGSlot(idx)));
  VERBOSE_CHECK_TRUE(RFDIAG.IsLoGeneratorPresent());
  VERBOSE_CHECK(checkEqual(INVALIDU, RFDIAG.GetBrickSlot(RF_BRICK_NONE)));
  VERBOSE_CHECK(checkEqual(isXSeries ? 228 : 20, RFDIAG.GetBrickSlot(RF_BRICK_1)));
  VERBOSE_CHECK(checkEqual(isXSeries ? 229 : 21, RFDIAG.GetBrickSlot(RF_BRICK_2)));
  VERBOSE_CHECK(checkEqual(INVALIDU, RFDIAG.GetBrickSlot(RF_BRICK_3)));
  VERBOSE_CHECK(checkEqual(INVALIDU, RFDIAG.GetBrickSlot(RF_BRICK_4)));
  VERBOSE_CHECK(checkEqual(INVALIDU, RFDIAG.GetBrickSlot(RF_BRICK_ALL)));
  VERBOSE_CHECK(checkEqual(RF_BRICK_1, RFDIAG.GetBrick(pinRf1)));
  VERBOSE_CHECK(checkEqual(RF_MODULE_1, RFDIAG.GetPortModule(pinRf1)));
  VERBOSE_CHECK(checkEqual(RF_PORT_1, RFDIAG.GetPortModuleOutPort(pinRf1)));
  VERBOSE_CHECK(checkClose(10.6e9, RFDIAG.GetMaxSourceFrequency(), 0.0));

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
                      (module >= RF_MODULE_1 && module <= RF_MODULE_4));
        if (isResult)
          VERBOSE_CHECK_TRUE(RFDIAG.SetSourcePort(brick, module, frequency, level, portSrcMode));
        else
          VERBOSE_CHECK_FALSE(RFDIAG.SetSourcePort(brick, module, frequency, level, portSrcMode));

        frequency += frequencyStep;
        level += levelStep;
      }
    }
    
  //test Locked Mode by checking that path does not change across multiple SetSource calls, using RFDIAG.GetSourcePath()
  subTestHeader("Source Locked Mode (using RFDIAG.GetSourcePath())");
    
  struct lockedSourceTestStruct
  {
    double freq;
    double origLevel;
    double changedLevel;
  };
    
  lockedSourceTestStruct lockedSourceParams[] =
  {
    {1e9,  5.0,  -30.0},
    {2e9,  7.0,  -20.0},
    {4e9,  6.0,  -60.0},
    {6e9,  5.0,  -40.0},
    {8e9, 10.0,  -25.0} 
  };
    
  VERBOSE(RF.DefineSetup("Setup_Source_Locked", pinRf1, RF_SOURCE_CW));
  VERBOSE(RF.ResolveSetup("Setup_Source_Locked"));
  VERBOSE(RF.SelectSetup("Setup_Source_Locked"));  
  
  int ii = 0;
  
  //for each entry above, Set the first source, then lock the path, then set the second (much lower) level source, and make sure the path stays the same
  for (auto const &testRow : lockedSourceParams) {
  
  if (verboseLevel() >= 3) std::cout << "    ii: " << ii << ",    RF Source Locked Mode Test, Freq: " << testRow.freq << ", Original Level: " << testRow.origLevel << ", New Level: " << testRow.changedLevel << std::endl;
   
  VERBOSE(RF.SetPathMode(pinRf1, RF_PATH_NORMAL));  
  VERBOSE(RF.SetSource(pinRf1, testRow.origLevel, testRow.freq)); 
  
  RFSrcPathM1D preLockPath = RFDIAG.GetSourcePath(pinRf1);
  
  VERBOSE(RF.SetPathMode(pinRf1, RF_PATH_LOCKED));
  VERBOSE(RF.SetSource(pinRf1, testRow.changedLevel, testRow.freq));
  
  RFSrcPathM1D postLockPath = RFDIAG.GetSourcePath(pinRf1);
  
  VERBOSE_CHECK(checkEqual(pinRf1, preLockPath, postLockPath));
  
  }
  VERBOSE(RF.SetPathMode(pinRf1, RF_PATH_NORMAL));
  
  subTestHeader("RFDIAG.SetSource(with RF_SRC_PATH_UNKNOWN)");
  VERBOSE(RF.DefineSetup("Setup_Source_Paths", pinRf1, RF_SOURCE_CW));
  VERBOSE(RF.ResolveSetup("Setup_Source_Paths"));
  VERBOSE(RF.SelectSetup("Setup_Source_Paths"));
  
   struct sourcePathTestStruct {
    double freq;
    double level;
    RFSrcPathS srcPath;
  };
  
  //High Linearity Path Changes Testing
  sourcePathTestStruct sourcePath_HighLinearity_TestList[] = {
    // Check transition at <= 2GHz, >= -20dBm
    { 2e9+0,  -19.99, RF_SRC_PATH_2 },  // 0
    { 2e9-1,  -19.99, RF_SRC_PATH_2 },  // 1
    { 2e9+0,  -20.00, RF_SRC_PATH_4 },  // 2
    { 2e9-1,  -20.00, RF_SRC_PATH_4 },  // 3

    // Check transition at <= 7GHz, >= -38dBm
    { 7e9+0,   -37.99, RF_SRC_PATH_2 },  // 4
    { 7e9-1,   -37.99, RF_SRC_PATH_4 },  // 5
    { 7e9+0,   -38.00, RF_SRC_PATH_4 },  // 6
    { 7e9-1,   -38.00, RF_SRC_PATH_4 },  // 7

    // Check transition at <= 8GHz, >= -17dBm
    { 8e9+0,  -16.99, RF_SRC_PATH_1 },  // 8
    { 8e9-1,  -16.99, RF_SRC_PATH_1 },  // 9
    { 8e9+0,  -17.00, RF_SRC_PATH_2 },  // 10
    { 8e9-1,  -17.00, RF_SRC_PATH_1 },  // 11
  };
  
  ii = 0;
  for (auto const &testRow : sourcePath_HighLinearity_TestList) {
    if (verboseLevel() >= 3) std::cout << "    ii: " << ii << ",    RF_SOURCE_HIGHLINEARITY, Freq: " << testRow.freq << ", Level: " << testRow.level << ", SrcPath: " << testRow.srcPath << std::endl;
 
    RF.SetSource(pinRf1, testRow.level, testRow.freq, RF_PERFORMANCE_HIGH_LINEARITY);  
    VERBOSE_CHECK(checkEqual(pinRf1, testRow.srcPath, RFDIAG.GetSourcePath(pinRf1)));
    ii++;
  }
   
   //High SNR Low Level Path Changes Testing (original source High SNR table)
  sourcePathTestStruct sourcePath_HighSNR_lowLevel_TestList[] = {
    // Check transition at <= 7GHz, >= -23dBm
    { 7e9+0,  -22.99, RF_SRC_PATH_4 },  // 0
    { 7e9-1,  -22.99, RF_SRC_PATH_4 },  // 1
    { 7e9+0,  -23.00, RF_SRC_PATH_4 },  // 2
    { 7e9-1,  -23.00, RF_SRC_PATH_4 },  // 3

    // Check transition at <= 9GHz, >= -29dBm
    { 8.5e9+0,  -28.99, RF_SRC_PATH_4 },  // 4
    { 8.5e9-1,  -28.99, RF_SRC_PATH_4 },  // 5
    { 8.5e9+0,  -29.00, RF_SRC_PATH_4 },  // 6
    { 8.5e9-1,  -29.00, RF_SRC_PATH_4 },  // 7
  };
  
  ii = 0;
  for (auto const &testRow : sourcePath_HighSNR_lowLevel_TestList) {
    if (verboseLevel() >= 3) std::cout << "    ii: " << ii << ",    RF_SOURCE_HIGH_SNR_LOWLEVELS, Freq: " << testRow.freq << ", Level: " << testRow.level << ", SrcPath: " << testRow.srcPath << std::endl;
 
    RF.SetSource(pinRf1, testRow.level, testRow.freq, RF_PERFORMANCE_HIGH_SNR);
    VERBOSE_CHECK(checkEqual(pinRf1, testRow.srcPath, RFDIAG.GetSourcePath(pinRf1)));
    ii++;
  }
  
  //High SNR High Level Path Changes Testing (new EVM Performance High SNR Table)
  sourcePathTestStruct sourcePath_HighSNR_highLevel_TestList[] = {
    // Check transition at <= 4GHz, >= 14dBm
    { 4e9+1,   14.01, RF_SRC_PATH_2 },  // 0
    { 4e9+0,   14.01, RF_SRC_PATH_3 },  // 1
    { 4e9+1,   14.00, RF_SRC_PATH_2 },  // 2
    { 4e9+0,   14.00, RF_SRC_PATH_3 },  // 3

    // Check transition at <= 6GHz, >= 7dBm
    { 6e9+1,   7.01,  RF_SRC_PATH_2 },  // 4
    { 6e9+1,   7.00,  RF_SRC_PATH_3 },  // 5
    { 6e9+0,   7.01,  RF_SRC_PATH_3 },  // 6
    { 6e9+0,   7.00,  RF_SRC_PATH_3 },  // 7

    // Check transition at <= 9GHz, >= 3dBm
    { 8.5e9+1,   3.01, RF_SRC_PATH_1 },  // 8
    { 8.5e9+1,   3.00, RF_SRC_PATH_1 },  // 9
    { 8.5e9+0,   3.01, RF_SRC_PATH_2 },  // 10
    { 8.5e9+0,   3.00, RF_SRC_PATH_3 },  // 11
  };
  
  ii = 0;
  for (auto const &testRow : sourcePath_HighSNR_highLevel_TestList) {
    if (verboseLevel() >= 3) std::cout << "    ii: " << ii << ",    RF_SOURCE_HIGH_SNR_HIGHLEVELS, Freq: " << testRow.freq << ", Level: " << testRow.level << ", SrcPath: " << testRow.srcPath << std::endl;
   
    RF.SetSource(pinRf1, testRow.level, testRow.freq, RF_PERFORMANCE_HIGH_SNR); 
    VERBOSE_CHECK(checkEqual(pinRf1, testRow.srcPath, RFDIAG.GetSourcePath(pinRf1)));       
    ii++;
  }

  subTestHeader("RFDIAG.*SourcePath");
  for (auto const &srcPath : srcPaths) {
    if (verboseLevel() >= 3)
      std::cout<<srcPath<<std::endl;
    VERBOSE_CHECK(checkEqual(pinRf1, RF_SRC_PATH_3, RFDIAG.GetSourcePath(pinRf1)));
    VERBOSE_CHECK(checkEqual(pinsAllRf-pinRf1, RF_SRC_PATH_UNKNOWN, RFDIAG.GetSourcePath(pinsAllRf-pinRf1)));
    VERBOSE_CHECK(checkClose(0.0, RFDIAG.GetSourceMaxLevel(srcPath, frequency), 0.0));
  }

  VERBOSE(RF.DeleteSetup("Setup_Source_Paths"));

  subTestHeader("RF.SetSource test low frequency limit");
  double lowFreq = 10.0e6;

  // Single tone
  VERBOSE(RF.DefineSetup("Setup_LowFreq", pinRf1, RF_SOURCE_CW));
  VERBOSE(RF.ResolveSetup("Setup_LowFreq"));
  VERBOSE(RF.SelectSetup("Setup_LowFreq"));

  VERBOSE(RF.SetSource(pinRf1, -10.0, lowFreq));
  VERBOSE_CHECK(checkClose(pinRf1, lowFreq, RF.GetSourceFrequency(pinRf1, RF_TONE_1), tolerance));

  // Check that freq below limit errors
  NEGATIVE(RF.SetSource(pinRf1, -10.0, lowFreq-1.0));

  VERBOSE(RF.DeleteSetup("Setup_LowFreq"));

  // 2-Tone.  Note this is presently not used in DCV at low frequencies, but
  // the constraint is in place so we should test it here.
  VERBOSE(RF.DefineSetup("Setup_LowFreq2", pinRf1, RF_SOURCE_2TONE));
  VERBOSE(RF.ResolveSetup("Setup_LowFreq2"));
  VERBOSE(RF.SelectSetup("Setup_LowFreq2"));

  //Two-tone
  VERBOSE(RF.SetSource(pinRf1, -10.0, lowFreq, -10.0, lowFreq));
  VERBOSE_CHECK(checkClose(pinRf1, lowFreq, RF.GetSourceFrequency(pinRf1, RF_TONE_1), tolerance));
  VERBOSE_CHECK(checkClose(pinRf1, lowFreq, RF.GetSourceFrequency(pinRf1, RF_TONE_2), tolerance));

  // Check that freq below limit errors
  NEGATIVE(RF.SetSource(pinRf1, -10.0, lowFreq-1.0, -10.0, lowFreq)); //tone1 error
  NEGATIVE(RF.SetSource(pinRf1, -10.0, lowFreq, -10.0, lowFreq-1.0)); //tone2 error

  VERBOSE(RF.DeleteSetup("Setup_LowFreq2"));

}

TEST(Measure)
{
  PrintTestName();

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
  subTestHeader("RFDIAG.SetMeasureUser(SCALAR with RF_RCV_PATH_UNKNOWN)");
  if (verboseLevel() >= 3)
    std::cout<<RFRcvPathS(RF_RCV_PATH_UNKNOWN)<<std::endl;
  RFDIAG.SetMeasureUser(pinRf1, RFRcvPathS(RF_RCV_PATH_UNKNOWN), RF_SCALAR, 14.0, 2e9, -1.1e6, RF_FILTER_LOW_PASS, 1e9, 400e6, RF_IF_PATH_AUTO, 1, RF_PERFORMANCE_HIGH_LINEARITY);
  // For Unknown path, based on level and frequency, SetMeasureUser() should select PATH_5 which is for SCALAR, Port LNA = TERM, RF LNA = OFF, Reflect Path Bypass, HighPower, using REFLECT path
  VERBOSE_CHECK(checkEqual(pinRf1, RFRcvPathS(RF_RCV_PATH_5), RFDIAG.GetMeasurePath(pinRf1)));
  //RFDIAG.SetDigitizer(pinRf1, 204.8e6, 128, 16, 999.0e6, RF_HIGH_PRECISION, 1, 1, RF_AVERAGE_UTP, false, const FloatS& Carrier, RF_IF_FREQUENCY, 0.0, const BoolS& SyncDDC, false, DSP_CONVERTER_AUTO);
  //TODO vary RFDIAG.SetDigitizer(pinRf1, 204.8e6, 128, 16, 999.0e6, const RFPrecisionS& Precision, const UnsignedS& Loops, const UnsignedS& Averages, const RFAverageModeS& AverageMode, const BoolS& LowSampling, const FloatS& Carrier, const RFFrequencyTypeS& FrequencyType, const FloatS& Frequency, const BoolS& SyncDDC, const BoolS& UTPSync, const DSPConverterSelectionS& ConverterSelection);

  struct measurePathTestStruct {
    double freq;
    double level;
    RFRcvPathS rcvPath;
  };
  
  //High Linearity Path Changes Testing
  measurePathTestStruct scalarMeasurePath_HighLinearity_TestList[] = {
    // Check transition at <= 1GHz, >= 14dBm
    { 1e9+0,   14.00, RF_RCV_PATH_4 },  // 0
    { 1e9+0,   16.99, RF_RCV_PATH_4 },  // 1
    { 1e9+0,   17.00, RF_RCV_PATH_5 },  // 2
    { 1e9+1,   14.00, RF_RCV_PATH_5 },  // 3

    // Check transition at <= 7GHz, >= 14dBm
    { 7e9+0,   14.00, RF_RCV_PATH_4 },  // 4
    { 7e9+0,   16.99, RF_RCV_PATH_4 },  // 5
    { 7e9+0,   17.00, RF_RCV_PATH_5 },  // 6
    { 6e9+0,   14.00, RF_RCV_PATH_5 },  // 7

    // Check transition at <= 2GHz, >= -10dBm
    { 2e9+0,  -10.00, RF_RCV_PATH_2 },  // 8
    { 2e9+0,   -7.00, RF_RCV_PATH_4 },  // 9
    { 1e9+0,  -10.00, RF_RCV_PATH_4 },  // 10
  };
  int ii = 0;
  for (auto const &testRow : scalarMeasurePath_HighLinearity_TestList) {
    if (verboseLevel() >= 3) std::cout << "    ii: " << ii << ",    RF_SCALAR_HIGHLINEARITY, Freq: " << testRow.freq << ", Level: " << testRow.level << ", RcvPath: " << testRow.rcvPath << std::endl;
    RFDIAG.SetMeasureUser(pinRf1, RFRcvPathS(RF_RCV_PATH_UNKNOWN), RF_SCALAR, testRow.level, testRow.freq, -1.1e6, RF_FILTER_LOW_PASS, 1e9, 400e6, RF_IF_PATH_AUTO, 1, RF_PERFORMANCE_HIGH_LINEARITY);
    VERBOSE_CHECK(checkEqual(pinRf1, testRow.rcvPath, RFDIAG.GetMeasurePath(pinRf1)));
    ii++;
  }
  
   //High SNR Path Changes Testing
  measurePathTestStruct scalarMeasurePath_HighSNR_TestList[] = {
    // Check transition at <= 1GHz, >= 14dBm
    { 1e9+0,   14.00, RF_RCV_PATH_4 },  // 0
    { 1e9+0,   16.99, RF_RCV_PATH_4 },  // 1
    { 1e9+0,   17.00, RF_RCV_PATH_5 },  // 2
    { 1e9+1,   14.00, RF_RCV_PATH_5 },  // 3

    // Check transition at <= 7GHz, >= 14dBm
    { 7e9+0,   14.00, RF_RCV_PATH_4 },  // 4
    { 7e9+0,   16.99, RF_RCV_PATH_4 },  // 5
    { 7e9+0,   17.00, RF_RCV_PATH_5 },  // 6
    { 6e9+0,   14.00, RF_RCV_PATH_5 },  // 7

    // Check transition at <= 4GHz, >= -25dBm
    { 4e9+1, -25.00, RF_RCV_PATH_1 },  // 8
    { 4e9,   -25.00, RF_RCV_PATH_2 },  // 9
    { 4e9,   -25.01, RF_RCV_PATH_1 },  // 10
    { 4e9+1, -25.01, RF_RCV_PATH_1 },  // 11

    // Check transition at <= 1GHz, >= -28dBm
    { 2e9,   -31.00, RF_RCV_PATH_2 },  // 12
    { 2e9+1, -31.00, RF_RCV_PATH_1 },  // 13
    { 2e9+1, -31.01, RF_RCV_PATH_1 },  // 14
    
    // Check freq transitions are all Path2 
    // (if driver was incorrectly using linearity table, this would error)
    { 3e9,   -19.00, RF_RCV_PATH_2 },  // 15
    { 3e9+1, -19.00, RF_RCV_PATH_2 },  // 16
    { 5e9,   -19.00, RF_RCV_PATH_2 },  // 17
    { 5e9+1, -19.00, RF_RCV_PATH_2 },  // 18
    
  };
  ii = 0;
  for (auto const &testRow : scalarMeasurePath_HighSNR_TestList) {
    if (verboseLevel() >= 3) std::cout << "    ii: " << ii << ",    RF_SCALAR_HIGHSNR, Freq: " << testRow.freq << ", Level: " << testRow.level << ", RcvPath: " << testRow.rcvPath << std::endl;
    RFDIAG.SetMeasureUser(pinRf1, RFRcvPathS(RF_RCV_PATH_UNKNOWN), RF_SCALAR, testRow.level, testRow.freq, -1.1e6, RF_FILTER_LOW_PASS, 1e9, 400e6, RF_IF_PATH_AUTO, 1, RF_PERFORMANCE_HIGH_SNR);
    VERBOSE_CHECK(checkEqual(pinRf1, testRow.rcvPath, RFDIAG.GetMeasurePath(pinRf1)));
    ii++;
  }

  subTestHeader("RFDIAG.SetMeasureUser(INCIDENT, REFLECTED with RF_RCV_PATH_UNKNOWN)");
  measurePathTestStruct reflectMeasurePathTestList[] = {
    // Check transition at <= 1GHz, >= -13dBm
    { 1e9,   -10.0, RF_RCV_PATH_7 },  // 0
    { 1e9,   -13.0, RF_RCV_PATH_6 },  // 1
    { 1e9,   -16.0, RF_RCV_PATH_6 },  // 2
    { 2e9,   -13.0, RF_RCV_PATH_6 },  // 3

    // Check transition at <= 3GHz, >= -10dBm
    { 3e9,    -7.0, RF_RCV_PATH_7 },  // 4
    { 3e9,   -10.0, RF_RCV_PATH_7 },  // 5
    { 3e9,   -13.0, RF_RCV_PATH_6 },  // 6
    { 2e9,   -10.0, RF_RCV_PATH_7 },  // 7
  };

  ii = 0;
  for (auto const &testRow : reflectMeasurePathTestList) {
    if (verboseLevel() >= 3) std::cout << "    ii: " << ii << ",  RF_INCIDENT, Freq: " << testRow.freq << ", Level: " << testRow.level << ", RcvPath: " << testRow.rcvPath << std::endl;
    RFDIAG.SetMeasureUser(pinRf1, RFRcvPathS(RF_RCV_PATH_UNKNOWN), RF_INCIDENT, testRow.level, testRow.freq, -1.1e6, RF_FILTER_LOW_PASS, 1e9, 400e6);
    VERBOSE_CHECK(checkEqual(pinRf1, testRow.rcvPath, RFDIAG.GetMeasurePath(pinRf1)));

    if (verboseLevel() >= 3) std::cout << "    ii: " << ii << ", RF_REFLECTED, Freq: " << testRow.freq << ", Level: " << testRow.level << ", RcvPath: " << testRow.rcvPath << std::endl;
    RFDIAG.SetMeasureUser(pinRf1, RFRcvPathS(RF_RCV_PATH_UNKNOWN), RF_REFLECTED, testRow.level, testRow.freq, -1.1e6, RF_FILTER_LOW_PASS, 1e9, 400e6);
    VERBOSE_CHECK(checkEqual(pinRf1, testRow.rcvPath + 2, RFDIAG.GetMeasurePath(pinRf1)));
    ii++;
  }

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


  //RFDIAG.GetSweptMeasureTuningWords(const UnsignedS FreqIndex, unsigned long long& SWGTuningWord, unsigned long long& DDCTuningWord); // TODO do not test at this time, not implemented because caller (UNUSED_CODE;code commented)REDDRAGONBase::SetTuningWords

  subTestHeader("RF.SetMeasure test low frequency limit");
  double lowFreq = 10.0e6;

  VERBOSE(RF.SetMeasure(pinRf1, RF_SCALAR, -10.0, lowFreq, 30.0e3));
  VERBOSE_CHECK(checkClose(pinRf1, lowFreq, RF.GetMeasureFrequency(pinRf1), tolerance));

  // Note, these match Filter Combo 1
  VERBOSE(RF.SetMeasureUser(pinRf1, RF_SCALAR, -10.0, lowFreq, 1.125e6, RF_FILTER_BAND_PASS, 1.0e6, 7.0e6));
  VERBOSE_CHECK(checkClose(pinRf1, lowFreq, RF.GetMeasureFrequency(pinRf1), tolerance));

  // Check that freq below limit errors
  NEGATIVE(RF.SetMeasureUser(pinRf1, RF_SCALAR, -10.0, lowFreq-1.0, 1.125e6, RF_FILTER_BAND_PASS, 1.0e6, 7.0e6));


  VERBOSE(RF.DeleteSetup("Setup_Measure"));
}

TEST(Vector1PortPath)
{
  PrintTestName();

  VERBOSE(RF.DefineSetup("Setup_Vector1Port", pinRf1, RF_MEASURE_VECTOR));
  VERBOSE(RF.ResolveSetup("Setup_Vector1Port"));
  VERBOSE(RF.SelectSetup("Setup_Vector1Port"));
  
  //check that we can force any path (though only paths 6 and 7 are actually used for vector)
  double level(-10.0);
  FloatS1D freq(1, 1e9);
  RFRcvPathS rcvPaths[] = {
    RF_RCV_PATH_1,
    RF_RCV_PATH_2,
    RF_RCV_PATH_3,
    RF_RCV_PATH_4,
    RF_RCV_PATH_5,
    RF_RCV_PATH_8,
    RF_RCV_PATH_9,
    RF_RCV_PATH_10,
    RF_RCV_PATH_11,
    RF_RCV_PATH_12,
    RF_RCV_PATH_13,
    RF_RCV_PATH_14,
    RF_RCV_PATH_15,
    RF_RCV_PATH_16,
    RF_RCV_PATH_17,
    RF_RCV_PATH_18,
    RF_RCV_PATH_19,
    RF_RCV_PATH_20
  };
  
  for (auto const &rcvPath : rcvPaths) {
    if (verboseLevel() >= 3)
      std::cout<<rcvPath<<std::endl;
      
    RFDIAG.SetMeasure1PortVector(pinRf1, rcvPath, level, freq, 0.0, 512, 1);
    
    VERBOSE_CHECK(checkEqual(pinRf1, rcvPath, RFDIAG.GetMeasurePath(pinRf1)));
    
    RF.Prepare();
    RF.SetPathMode(pinRf1, RF_PATH_LOCKED);
    RF.StartMeasure(pinRf1);
    RF.SetPathMode(pinRf1, RF_PATH_NORMAL);
    RF.Wait(pinRf1);
    
    VERBOSE_CHECK(checkEqual(pinRf1, rcvPath, RFDIAG.GetMeasurePath(pinRf1)));  
      
    RFDIAG.SetMeasure1PortVector(pinRf1, rcvPath, level, freq, 0.0, 512, 1);
    
    VERBOSE_CHECK(checkEqual(pinRf1, rcvPath, RFDIAG.GetMeasurePath(pinRf1)));
    
    RF.Prepare();
    RF.StartMeasure(pinRf1);
    RF.Wait(pinRf1);
    
    VERBOSE_CHECK(checkEqual(pinRf1, RF_RCV_PATH_7, RFDIAG.GetMeasurePath(pinRf1)));
    
  }
  
  VERBOSE(RF.DeleteSetup("Setup_Vector1Port"));
  
}

TEST(Vector1PortRange)
{

    PrintTestName();
    
    VERBOSE(RF.DefineSetup("Setup_Vector1Port", pinRf1, RF_MEASURE_VECTOR));
    VERBOSE(RF.ResolveSetup("Setup_Vector1Port"));
    VERBOSE(RF.SelectSetup("Setup_Vector1Port"));
    
    struct measurePathTestStruct {
        double freq;
        double level;
        RFRcvPathS rcvPath;
    };
    measurePathTestStruct scalarMeasurePathTestList[] = {
        // Check transitions where path changes across freqencies and levels
        { 1e9+0,   -10.00, RF_RCV_PATH_7 },  // 0
        { 2e9-0,   -10.00, RF_RCV_PATH_7 },  // 1
        { 2e9+0,   -10.01, RF_RCV_PATH_6 },  // 2
        { 1e9+0,   -10.01, RF_RCV_PATH_6 },  // 3
        
        { 3e9+0,   -10.00, RF_RCV_PATH_7 },  // 4
        { 3e9+1,   -10.00, RF_RCV_PATH_6 },  // 5
        { 3e9+0,   -10.01, RF_RCV_PATH_6 },  // 6
        
        { 4e9+0,    -7.00, RF_RCV_PATH_7 },  // 7
        { 4e9+0,   -7.01, RF_RCV_PATH_6 },  // 8
        
        { 5e9+0,    -7.00, RF_RCV_PATH_7 },  // 9
        { 5e9+0,   -7.01, RF_RCV_PATH_6 },  // 10
        
        { 6e9+0,    -7.00, RF_RCV_PATH_7 },  // 11
        { 6e9+0,   -7.01, RF_RCV_PATH_6 },  // 12
        { 6e9+1,   -7.00, RF_RCV_PATH_6 },  // 13
        
        { 7e9+0,    -4.00, RF_RCV_PATH_7 },  // 14
        { 7e9+0,   -4.01, RF_RCV_PATH_6 },  // 15
        
        { 8e9+0,    -1.00, RF_RCV_PATH_7 },  // 16
        { 8e9+0,   -1.01, RF_RCV_PATH_6 },  // 17
    
    };
    
    int ii = 0;
    for (auto const &testRow : scalarMeasurePathTestList) 
    {
        FloatS1D freqL(1, testRow.freq);
        if (verboseLevel() >= 3) std::cout << "    ii: " << ii << ",    RF_VECTOR, Freq: " << testRow.freq << ", Level: " << testRow.level << ", RcvPath: " << testRow.rcvPath << std::endl;
        
        //make sure correct path is determined by driver if it is not forced
        RFDIAG.SetMeasure1PortVector(pinRf1, RFRcvPathS(RF_RCV_PATH_UNKNOWN), testRow.level, freqL, 0.0, 512, 1);
        VERBOSE_CHECK(checkEqual(pinRf1, testRow.rcvPath, RFDIAG.GetMeasurePath(pinRf1)));
        RF.Prepare();
        RF.StartMeasure(pinRf1);
        RF.Wait(pinRf1);
        VERBOSE_CHECK(checkEqual(pinRf1, testRow.rcvPath, RFDIAG.GetMeasurePath(pinRf1)));
        
        //same check for user RF API
        RF.SetMeasure1PortVector(pinRf1, testRow.level, testRow.freq, 0.0, 512);
        VERBOSE_CHECK(checkEqual(pinRf1, testRow.rcvPath, RFDIAG.GetMeasurePath(pinRf1)));
        RF.Prepare();
        RF.StartMeasure(pinRf1);
        RF.Wait(pinRf1);
        VERBOSE_CHECK(checkEqual(pinRf1, testRow.rcvPath, RFDIAG.GetMeasurePath(pinRf1)));
        
        //check if we can now force paths 6 and 7 regardless of level/frequency, will be set after set measure, but not start measure unless we lock the path
        
        for(int msrRange = 1; msrRange <= 2 && ii == 0; msrRange++)
        {    
            RFRcvPathS rfRcvPath = RFRcvPathS(RF_RCV_PATH_7 - (msrRange - 1));
            
            RFDIAG.SetMeasure1PortVector(pinRf1, rfRcvPath, testRow.level, freqL, 0.0, 512, 1);
            
            VERBOSE_CHECK(checkEqual(pinRf1, rfRcvPath, RFDIAG.GetMeasurePath(pinRf1)));
            
            RF.Prepare();
            RF.StartMeasure(pinRf1);
            RF.Wait(pinRf1);
            //If we didn't lock the path when forcing, then it should be what the driver determined by default
            VERBOSE_CHECK(checkEqual(pinRf1, testRow.rcvPath, RFDIAG.GetMeasurePath(pinRf1)));
            
            //do the same, but lock the path this time
            RFDIAG.SetMeasure1PortVector(pinRf1, rfRcvPath, testRow.level, freqL, 0.0, 512, 1);
            
            VERBOSE_CHECK(checkEqual(pinRf1, rfRcvPath, RFDIAG.GetMeasurePath(pinRf1)));
            
            RF.Prepare();
            RF.SetPathMode(pinRf1, RF_PATH_LOCKED);
            RF.StartMeasure(pinRf1);
            RF.SetPathMode(pinRf1, RF_PATH_NORMAL);
            RF.Wait(pinRf1);
            VERBOSE_CHECK(checkEqual(pinRf1, rfRcvPath, RFDIAG.GetMeasurePath(pinRf1)));
        }
        
        ii++;
    }
    
    
    //check paths after frequency sweep for user RF API
    FloatS1D freqs = (double[]){5.8e9, 6.2e9};
    
    RF.SetMeasure1PortVector(pinRf1, -7.0, freqs, 0.0, 512);
    VERBOSE_CHECK(checkEqual(pinRf1, RF_RCV_PATH_7, RFDIAG.GetMeasurePath(pinRf1)));
    
    RF.Prepare();
    RF.StartMeasure(pinRf1);
    RF.Wait(pinRf1);
    
    VERBOSE_CHECK(checkEqual(pinRf1, RF_RCV_PATH_6, RFDIAG.GetMeasurePath(pinRf1)));
    
    VERBOSE(RF.DeleteSetup("Setup_Vector1Port"));
  
}

TEST(Vector1PortRead)
{
  //this test ensures manual sizing of the data array used in Read1PortVector works the same with RFDIAG.SetMeasure1PortVector as how
  //RF.SetMeasure1PortVector automatically sizes the array
  PrintTestName();
  
  VERBOSE(RF.DefineSetup("Setup_Vector1Port", pinRf1, RF_MEASURE_VECTOR));
  VERBOSE(RF.ResolveSetup("Setup_Vector1Port"));
  VERBOSE(RF.SelectSetup("Setup_Vector1Port"));

  FloatS1D freqL = (double[]){1e9, 1e9};
  FloatS level = -10.0;
  RFDIAG.SetMeasure1PortVector(pinRf1, RFRcvPathS(RF_RCV_PATH_UNKNOWN), level, freqL, 0.0, 512, 1);
  RF.Prepare();
  RF.StartMeasure(pinRf1);
  RF.Wait(pinRf1);
  
  FloatM2D diag_data(1, freqL.GetSize() * 2);
  FloatM2D diag_simdata;
  RF.Read1PortVector(pinRf1, RF_VECTOR_CARTESIAN, RF_DATA_RAW, diag_data, diag_simdata);
  
  RF.SetMeasure1PortVector(pinRf1, level, freqL, 0.0, 512, 1);
  RF.Prepare();
  RF.StartMeasure(pinRf1);
  RF.Wait(pinRf1);
  
  FloatM2D data;
  FloatM2D simdata;
  RF.Read1PortVector(pinRf1, RF_VECTOR_CARTESIAN, RF_DATA_RAW, data, simdata);
  
  VERBOSE_CHECK(checkEqual(diag_data.GetSize(), data.GetSize()));
  
  VERBOSE(RF.DeleteSetup("Setup_Vector1Port"));
}

TEST(Vector2PortPath)
{
    PrintTestName();
    
    PinM const pinRf2("rf3");
    PinML pins = pinRf1 + pinRf2;
    
    VERBOSE(RF.DefineSetup("Setup_Vector2Port", pinRf1, pinRf2, RF_MEASURE_VECTOR));
    VERBOSE(RF.ResolveSetup("Setup_Vector2Port"));
    VERBOSE(RF.SelectSetup("Setup_Vector2Port"));
    
    //check that we can force paths 6 and 7
    FloatM level(-10.0);
    FloatS1D freq(1, 1e9);
    
    typedef struct {
        RFRcvPathS incident;
        RFRcvPathS reflect;
    } Paths;
    
    Paths rcvPaths[] = {       
        {RF_RCV_PATH_6, RF_RCV_PATH_8},
        {RF_RCV_PATH_7, RF_RCV_PATH_9}      
    };
    
    for (auto const &rcvPath1 : rcvPaths) {
        for (auto const &rcvPath2 : rcvPaths) {
                        
            if (verboseLevel() >= 3)
                std::cout << rcvPath1.incident << "\t" << rcvPath2.incident << std::endl;
        
            RFDIAG.SetMeasure2PortVector(pinRf1, pinRf2, rcvPath1.incident, rcvPath2.incident, level, freq, 0.0, 512, 1);
            
            VERBOSE_CHECK(checkEqual(pinRf1, rcvPath1.incident, RFDIAG.GetMeasurePath(pinRf1)));
            VERBOSE_CHECK(checkEqual(pinRf2, rcvPath2.reflect, RFDIAG.GetMeasurePath(pinRf2))); //add 2 for reflect path
            
            RF.Prepare();
            RF.SetPathMode(pins, RF_PATH_LOCKED);
            RF.StartMeasure(pinRf1);
            RF.SetPathMode(pins, RF_PATH_NORMAL);
            
            VERBOSE_CHECK(checkEqual(pinRf1, rcvPath1.reflect, RFDIAG.GetMeasurePath(pinRf1)));
            VERBOSE_CHECK(checkEqual(pinRf2, rcvPath2.incident, RFDIAG.GetMeasurePath(pinRf2))); 
            
            RFDIAG.SetMeasure2PortVector(pinRf1, pinRf2, rcvPath1.incident, rcvPath2.incident, level, freq, 0.0, 512, 1);
            
            VERBOSE_CHECK(checkEqual(pinRf1, rcvPath1.incident, RFDIAG.GetMeasurePath(pinRf1)));
            VERBOSE_CHECK(checkEqual(pinRf2, rcvPath2.reflect, RFDIAG.GetMeasurePath(pinRf2)));
            
            RF.Prepare();
            RF.StartMeasure(pinRf1);
            
            VERBOSE_CHECK(checkEqual(pinRf1, RF_RCV_PATH_9, RFDIAG.GetMeasurePath(pinRf1)));
            VERBOSE_CHECK(checkEqual(pinRf2, RF_RCV_PATH_7, RFDIAG.GetMeasurePath(pinRf2)));
        }
    }
    VERBOSE(RF.DeleteSetup("Setup_Vector2Port"));
  
}

TEST(Vector2PortRange)
{

    PrintTestName();
    
    PinM const pinRf2("rf3");
    PinML pins = pinRf1 + pinRf2;
    
    VERBOSE(RF.DefineSetup("Setup_Vector2Port", pinRf1, pinRf2, RF_MEASURE_VECTOR));
    VERBOSE(RF.ResolveSetup("Setup_Vector2Port"));
    VERBOSE(RF.SelectSetup("Setup_Vector2Port"));
    
    struct measurePathTestStruct {
        double freq;
        double level;
        RFRcvPathS incident;
        RFRcvPathS reflect;
    };
    measurePathTestStruct scalarMeasurePathTestList[] = {
        // Check transitions where path changes across freqencies and levels
        { 1e9+0,   -10.00, RF_RCV_PATH_7, RF_RCV_PATH_9 },  // 0
        { 2e9-0,   -10.00, RF_RCV_PATH_7, RF_RCV_PATH_9 },  // 1
        { 2e9+0,   -10.01, RF_RCV_PATH_6, RF_RCV_PATH_8 },  // 2
        { 1e9+0,   -10.01, RF_RCV_PATH_6, RF_RCV_PATH_8 },  // 3
        
        { 3e9+0,   -10.00, RF_RCV_PATH_7, RF_RCV_PATH_9 },  // 4
        { 3e9+1,   -10.00, RF_RCV_PATH_6, RF_RCV_PATH_8 },  // 5
        { 3e9+0,   -10.01, RF_RCV_PATH_6, RF_RCV_PATH_8 },  // 6
        
        { 4e9+0,    -7.00, RF_RCV_PATH_7, RF_RCV_PATH_9 },  // 7
        { 4e9+0,   -7.01, RF_RCV_PATH_6, RF_RCV_PATH_8 },  // 8
        
        { 5e9+0,    -7.00, RF_RCV_PATH_7, RF_RCV_PATH_9 },  // 9
        { 5e9+0,   -7.01, RF_RCV_PATH_6, RF_RCV_PATH_8 },  // 10
        
        { 6e9+0,    -7.00, RF_RCV_PATH_7, RF_RCV_PATH_9 },  // 11
        { 6e9+0,   -7.01, RF_RCV_PATH_6, RF_RCV_PATH_8 },  // 12
        { 6e9+1,   -7.00, RF_RCV_PATH_6, RF_RCV_PATH_8 },  // 13
        
        { 7e9+0,    -4.00, RF_RCV_PATH_7, RF_RCV_PATH_9 },  // 14
        { 7e9+0,   -4.01, RF_RCV_PATH_6, RF_RCV_PATH_8 },  // 15
        
        { 8e9+0,    -1.00, RF_RCV_PATH_7, RF_RCV_PATH_9 },  // 16
        { 8e9+0,   -1.01, RF_RCV_PATH_6, RF_RCV_PATH_8 },  // 17
    
    };
    
    int ii = 0;
    for (auto const &testRow : scalarMeasurePathTestList) 
    {
        FloatS1D freqL(1, testRow.freq);
        if (verboseLevel() >= 3) std::cout << "    ii: " << ii << ",    RF_VECTOR, Freq: " << testRow.freq << ", Level: " << testRow.level << ", RcvPath: " << testRow.incident << std::endl;
        
        //make sure correct path is determined by driver if it is not forced
        RFDIAG.SetMeasure2PortVector(pinRf1, pinRf2, RFRcvPathS(RF_RCV_PATH_UNKNOWN), RFRcvPathS(RF_RCV_PATH_UNKNOWN), testRow.level, freqL, 0.0, 512, 1);
        VERBOSE_CHECK(checkEqual(pinRf1, testRow.incident, RFDIAG.GetMeasurePath(pinRf1)));
        VERBOSE_CHECK(checkEqual(pinRf2, testRow.reflect, RFDIAG.GetMeasurePath(pinRf2))); // + 2 for the reflect path
        RF.Prepare();
        RF.StartMeasure(pinRf1);
        VERBOSE_CHECK(checkEqual(pinRf1, testRow.reflect, RFDIAG.GetMeasurePath(pinRf1)));
        VERBOSE_CHECK(checkEqual(pinRf2, testRow.incident, RFDIAG.GetMeasurePath(pinRf2)));
        
        //same check for user RF API
        RF.SetMeasure2PortVector(pinRf1, pinRf2, testRow.level, testRow.freq, 0.0, 512);
        VERBOSE_CHECK(checkEqual(pinRf1, testRow.incident, RFDIAG.GetMeasurePath(pinRf1)));
        VERBOSE_CHECK(checkEqual(pinRf2, testRow.reflect, RFDIAG.GetMeasurePath(pinRf2)));
        RF.Prepare();
        RF.StartMeasure(pinRf1);
        VERBOSE_CHECK(checkEqual(pinRf1, testRow.reflect, RFDIAG.GetMeasurePath(pinRf1)));
        VERBOSE_CHECK(checkEqual(pinRf2, testRow.incident, RFDIAG.GetMeasurePath(pinRf2)));
        
        //check if we can now force paths 6 and 7 regardless of level/frequency, will be set after set measure, but not start measure unless we lock the path
        
        for(int msrRange = 1; msrRange <= 2 && ii == 0; msrRange++)
        {    
            RFRcvPathS rfRcvPathIncident = RFRcvPathS(RF_RCV_PATH_7 - (msrRange - 1));
            RFRcvPathS rfRcvPathReflect = RFRcvPathS(RF_RCV_PATH_9 - (msrRange - 1));
            
            RFDIAG.SetMeasure2PortVector(pinRf1, pinRf2, rfRcvPathIncident, rfRcvPathIncident, testRow.level, freqL, 0.0, 512, 1);
            
            VERBOSE_CHECK(checkEqual(pinRf1, rfRcvPathIncident, RFDIAG.GetMeasurePath(pinRf1)));
            VERBOSE_CHECK(checkEqual(pinRf2, rfRcvPathReflect, RFDIAG.GetMeasurePath(pinRf2)));
            
            RF.Prepare();
            RF.StartMeasure(pinRf1);
            //If we didn't lock the path when forcing, then it should be what the driver determined by default
            VERBOSE_CHECK(checkEqual(pinRf1, testRow.reflect, RFDIAG.GetMeasurePath(pinRf1)));
            VERBOSE_CHECK(checkEqual(pinRf2, testRow.incident, RFDIAG.GetMeasurePath(pinRf2)));
            
            //do the same, but lock the path this time
            RFDIAG.SetMeasure2PortVector(pinRf1, pinRf2, rfRcvPathIncident, rfRcvPathIncident, testRow.level, freqL, 0.0, 512, 1);
            
            VERBOSE_CHECK(checkEqual(pinRf1, rfRcvPathIncident, RFDIAG.GetMeasurePath(pinRf1)));
            VERBOSE_CHECK(checkEqual(pinRf2, rfRcvPathReflect, RFDIAG.GetMeasurePath(pinRf2)));
            
            RF.Prepare();
            RF.SetPathMode(pins, RF_PATH_LOCKED);
            RF.StartMeasure(pinRf1);
            RF.SetPathMode(pins, RF_PATH_NORMAL);
            VERBOSE_CHECK(checkEqual(pinRf1, rfRcvPathReflect, RFDIAG.GetMeasurePath(pinRf1)));
            VERBOSE_CHECK(checkEqual(pinRf2, rfRcvPathIncident, RFDIAG.GetMeasurePath(pinRf2)));;
        }
        
        ii++;
    }
    
    
    //check paths after frequency sweep for user RF API
    FloatS1D freqs = (double[]){5.8e9, 6.2e9};
    
    RF.SetMeasure2PortVector(pinRf1, pinRf2, -7.0, freqs, 0.0, 512);
    VERBOSE_CHECK(checkEqual(pinRf1, RF_RCV_PATH_7, RFDIAG.GetMeasurePath(pinRf1)));
    VERBOSE_CHECK(checkEqual(pinRf2, RF_RCV_PATH_9, RFDIAG.GetMeasurePath(pinRf2)));
    
    RF.Prepare();
    RF.StartMeasure(pinRf1);
    
    VERBOSE_CHECK(checkEqual(pinRf1, RF_RCV_PATH_8, RFDIAG.GetMeasurePath(pinRf1)));
    VERBOSE_CHECK(checkEqual(pinRf2, RF_RCV_PATH_6, RFDIAG.GetMeasurePath(pinRf2)));
    
    VERBOSE(RF.DeleteSetup("Setup_Vector2Port"));
  
}

TEST(Vector2PortRead)
{
    //this test ensures manual sizing of the data array used in Read2PortVector works the same with RFDIAG.SetMeasure2PortVector as how
    //RF.SetMeasure2PortVector automatically sizes the array
    PrintTestName();
    
    PinM const pinRf2("rf3");
    PinML pins = pinRf1 + pinRf2;
    
    VERBOSE(RF.DefineSetup("Setup_Vector2Port", pinRf1, pinRf2, RF_MEASURE_VECTOR));
    VERBOSE(RF.ResolveSetup("Setup_Vector2Port"));
    VERBOSE(RF.SelectSetup("Setup_Vector2Port"));
    
    FloatS1D freqL = (double[]){1e9, 1e9};
    FloatS level = -10.0;
    RFDIAG.SetMeasure2PortVector(pinRf1, pinRf2, RFRcvPathS(RF_RCV_PATH_UNKNOWN), RFRcvPathS(RF_RCV_PATH_UNKNOWN), level, freqL, 0.0, 512, 1);
    RF.Prepare();
    RF.StartMeasure(pinRf1);
    
    FloatM2D diag_data(1, freqL.GetSize() * 8);
    FloatM2D diag_simdata;
    RF.Read2PortVector(pinRf1, pinRf2, RF_VECTOR_CARTESIAN, RF_DATA_RAW, diag_data, diag_simdata);
    
    RF.SetMeasure2PortVector(pinRf1, pinRf2, level, freqL, 0.0, 512, 1);
    RF.Prepare();
    RF.StartMeasure(pinRf1);
    
    FloatM2D data;
    FloatM2D simdata;
    RF.Read2PortVector(pinRf1, pinRf2, RF_VECTOR_CARTESIAN, RF_DATA_RAW, data, simdata);
    
    VERBOSE_CHECK(checkEqual(diag_data.GetSize(), data.GetSize()));
    
    VERBOSE(RF.DeleteSetup("Setup_Vector2Port"));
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
    FloatS gotDSA = RFDIAG.GetIFDSA(brick, 2);
    if (brick == RF_BRICK_1 || brick == RF_BRICK_2)
        VERBOSE_CHECK_TRUE(2 == gotDSA);
    else
        VERBOSE_CHECK_TRUE(UTL_VOID == gotDSA);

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
#endif

        if (brick > 0 && brick <= 2 && module > 0 && module <= 3 && (muxMode == 1 || muxMode == 2)) {
            FloatS setDSA(5.5);
            RFDIAG.SetMuxInputDSA(brick, module, muxMode, setDSA);
            FloatS gotDSA(RFDIAG.GetMuxInputDSA(brick, module, muxMode));
            VERBOSE_CHECK_TRUE(gotDSA == setDSA);
        }
      }

      if (brick > 0 && brick <= 2 && module > 0 && module <= 3) {
          // SetMuxOutputDSA - Sets a single output dsa to a specific value (0dBm-31.75dBm) based on a port # (1-4).
          FloatS dsaValA(7.75);
          RFDIAG.SetMuxOutputDSA(brick, module, 3/*port*/, dsaValA);

          // SetMuxOutputDSA - Sets one or more dsas to a unique value (0dBm-31.75dBm) based on the port # (1-4). The boolean array of ports will define which ones will be set.
          FloatS dsaValB(3.25);
          BoolS1D ports(4);
          ports[0] = true;
          ports[1] = true;
          ports[2] = false;
          ports[3] = true;
          RFDIAG.SetMuxOutputDSA(brick, module, ports, dsaValB);
          FloatS1D gotMuxOutputDSA(4);
          for (int port=1; port <= 4; ++port) {
              gotMuxOutputDSA[port-1] = RFDIAG.GetMuxOutputDSA(brick, module, port);
              if (ports[port-1])
                  VERBOSE_CHECK_TRUE(dsaValB == gotMuxOutputDSA[port-1]);
              else
                  VERBOSE_CHECK_TRUE(dsaValA == gotMuxOutputDSA[port-1]);
          }
      }

      //subTestHeader("RFDIAG.ResetMux");
      //TODO exception RFDIAG.ResetMux(brick, module);
#if 0
  // SetMuxOutput - Setups one mux output section based on the port # (1-4). A dsa value (0.0dBm-31.75dBm) and gain mode (true or false) will be used.
  RFDIAG.SetMuxOutput(brick, module, const UnsignedS& Port, const FloatS& DSA, const BoolS& Gain);
  // SetMuxOutput - Setups the one or more mux output sections based on the boolean array of port #s (1-4). A unique dsa value (0.0dBm-31.75dBm) and gain mode (true or false) will be used.
  RFDIAG.SetMuxOutput(brick, module, const BoolS1D& PortList, const FloatS& DSA, const BoolS& Gain);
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

TEST(Port)
{
  PrintTestName();
  RF_BRICK brick(RF_BRICK_1);
  RF_MODULE module(RF_MODULE_3);
  UnsignedS Port(3);

  // programs the source input dsa to the specified value
  RFPortSrcModeS mode(RF_PORT_SRC_MODE_B);
  FloatS setDSA(3.25);
  RFDIAG.SetPortSrcInputDSA(brick, module, mode, setDSA);
  FloatS gotDSA(RFDIAG.GetPortSrcInputDSA(brick, module, mode));
  VERBOSE_CHECK_TRUE(setDSA == gotDSA);

  // programs the source output dsa (DUT DSA) to the specified value
  setDSA = 4.5;
  RFDIAG.SetPortSrcOutputDSA(brick, module, Port, setDSA);
  gotDSA = RFDIAG.GetPortSrcOutputDSA(brick, module, Port);
  VERBOSE_CHECK_TRUE(setDSA == gotDSA);

  setDSA = 4.75;
  RFPortDiplexerS diplexer(RF_PORT_DIPLEXER_7MHZ);
  RFPortFilterS filter(RF_RD_FILTER_LP_50MHZ);
  RFDIAG.SetPortRcvIF(brick, module, diplexer, setDSA, filter);
  gotDSA = RFDIAG.GetPortRcvIFDSA(brick, module);
  FloatS ifDsa = RFDIAG.GetIFDSA(brick, module);
  VERBOSE_CHECK_TRUE(setDSA == gotDSA);

  // SetPortVectorDSA - Sets a single output dsa to a specific value (0dBm-31.75dBm) based on a port # (1-4).
  // Vector DSAs are not in port order --> check all 4 ports
  for (int ppp = 1; ppp <= 4; ++ppp) {
      setDSA = 6.75 + ppp;
      RFDIAG.SetPortVectorDSA(brick, module, ppp, setDSA);
      gotDSA = RFDIAG.GetPortVectorDSA(brick, module, ppp);
      VERBOSE_CHECK_TRUE(setDSA == gotDSA);
  }

  setDSA = 7.25;
  RFDIAG.SetIFDSA(brick, module, setDSA);
  gotDSA = RFDIAG.GetIFDSA(brick, module);
  VERBOSE_CHECK_TRUE(setDSA == gotDSA);

  // writes a 8 bit value to the digital potentiometer
  UnsignedS setPotVal(123);
  RFDIAG.SetPortDigPot(brick, module, UTL_VOID/*DigPot*/,setPotVal);
  UnsignedS gotPotVal(RFDIAG.GetPortDigPot(brick, module, UTL_VOID/*DigPot*/));
  VERBOSE_CHECK_TRUE(setPotVal == gotPotVal);

#if 0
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

  // sets up the output section of the source path
  RFDIAG.SetPortSrcOutput(brick, module, const UnsignedS& Port, const FloatS& DSA);

  // programs the source noise
  RFDIAG.SetPortSrcNoise(brick, module, const BoolS& Noise, const UnsignedS& Port);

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
  
  // programs source output dsas in dB for the given pins
  RFDIAG.SetPortVectorDSA(const PinML& Pins, const FloatM1D& DSAs);
  
    // programs source output dsas to the given code (0-127) for the given pins
  RFDIAG.SetPortVectorDSA(const PinML& Pins, const UnsignedM1D& DSAs);
  
  // flips the state of the specified switches base on RF_PORT_U?? constants
  RFDIAG.FlipPortSwitches(brick, module, const RF_PORT_SWITCH Switch);

  // erases the entire flash memory
  RFDIAG.EraseFlash(brick, module);

  // writes a 16 bit values to a specifc address in the flash memory
  RFDIAG.WriteFlash(brick, module, const UnsignedS& Address, const UnsignedS& Value);

  // reads back a 16 bit value from the specified addres on the flash memory
  VERBOSE_CHECK(checkEqual(0, RFDIAG.ReadFlash(brick, module, const UnsignedS& Address)));

  // calibrates the power amplifier current and stores the digi pot value in the flash memory
  RFDIAG.CalibratePA(brick, module, const RFPortDigPotS& DigPot = RF_PORT_DIG_POT_1_CH_1);

  // dump te contents of the port module
  RFDIAG.DumpPort(brick, module);

#endif
}

#if 0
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
