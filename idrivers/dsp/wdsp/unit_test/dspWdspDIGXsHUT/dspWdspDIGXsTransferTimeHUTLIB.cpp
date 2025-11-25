/*************************************************************************\
* (c) Copyright 2019-2024, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// This unit tests all the functionality of the WDSP_DIG RF DSP DIG (WDSPDIG) driver.
// Each TEST() should leave the instrument in its default state to avoid interaction between tests.
// HUT requires a tester with at least 1 WDSP_DIG board.

#include "../dspWdspDIGXsUT.h" // code shared by EUT and HUT

// to debug with cap area access
//  Cosmos::CapArea::rootArea("")->setS("Hw.WDSP_DIG.DIG.execCmd", "setup");
// or
//  Cosmos::CapArea::Pointer cap(Cosmos::CapArea::rootArea(""));
//  cap->setS("Hw.WDSP_DIG.DIG.execCmd", "setup");

using namespace LTXC;
using namespace LTXC::WDSP_DIG; // For all WDSP_DIG registers
using namespace WDSP_DIG::SEG1::SAIL; // For all registers that have the same value for SEG1 and SEG2
using namespace WDSP_UT; // For EUT/HUT shared helpers

namespace
{
  //----------------------------------------------------------------------------
  // File constants
  //----------------------------------------------------------------------------
  const UTL::PinM  Dig_OddA ("Dig_OddA"),  Dig_OddB ("Dig_OddB");
  const UTL::PinM  Dig_EvenA("Dig_EvenA"), Dig_EvenB("Dig_EvenB");
  const UTL::PinML Dig_Odd ("Dig_Odd"),    Dig_Even ("Dig_Even"), Dig_A("Dig_A"), Dig_B("Dig_B");
  const UTL::PinML allDigPins("Dig");

  const UTL::PinML Dig_AllA("Dig_AllA");

  const int minSlot(isDMDx() ? 0 : LTXC::WDSP_DIG::MIN_SLOT); // the minimum PAx slot number
  const int maxSlot(LTXC::WDSP_DIG::MAX_SLOT); // the maximum PAx slot number

  const unsigned WDSP_DIG_PN(1801);
  const unsigned WDSP_PN(1817);
  const unsigned PHX_WDSP_PN(1847);

  bool enableVerbose(false);

  //----------------------------------------------------------------------------
  // File variables
  //----------------------------------------------------------------------------
  bool adapterBoardIsSet(false);
  int maxSites(0);
  bool slotsScanned(false);

  vector<uint32_t> atSlot; // track what is associated with the @Slot0 and @Slot1 references
  int firstWdspIdx(-1);

  //----------------------------------------------------------------------------
  // Helper functions and classes
  //----------------------------------------------------------------------------

  //----------------------------------------------------------------------------
  // Display a subset of /proc/meminfo entries
  // To see the description of each entry: > man proc
  void PrintMemInfo(bool printAll=false)
  {
    IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

    // The set of /proc/meminfo entries that are normally displayed
    std::set<std::string> meminfoDisplay = { "MemTotal", "MemFree", "MemAvailable", "SwapCached", "SwapTotal", "SwapFree", "Shmem" };

    std::string line;
    const char *filename("/proc/meminfo");
    std::ifstream myfile (filename);
    if (myfile.is_open()) {
      std::cout << std::endl;
      std::cout << "Parsing file \"" << filename << "\"" << std::endl;
      while(getline (myfile,line)) {
        std::size_t endOfName = line.find(":");
        std::string name = line.substr(0, endOfName);
        if(printAll)
          std::cout << line << std::endl;
        else {
          if(meminfoDisplay.find(name) != meminfoDisplay.end()) {
            std::cout << line << std::endl;
          }
        }
      }
      myfile.close();
    }
    else {
      CHECK(false);
      std::cout << std::endl;
      std::cout << "PrintMemInfo was unable to open file \"" << filename << "\"" << std::endl;
    }
    std::cout << std::endl;
  }

  //----------------------------------------------------------------------------
  // GetMemInfo
  // To see the set of meminfo names: > man proc
  unsigned GetMemInfo(const std::string &name)
  {
    IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

    bool nameFound(false);
    unsigned long value(0);
    std::string line;
    const char *filename("/proc/meminfo");
    std::ifstream myfile (filename);
    if (myfile.is_open()) {
      while(getline (myfile,line)) {
        std::size_t endOfName = line.find(":");
        std::string thisName = line.substr(0, endOfName);
        if(name == thisName) {
          nameFound = true;
          std::string rest  = line.substr(endOfName+1);
          std::string thisValue = rest.substr(rest.find(" "));
          value = atoi(thisValue.c_str());
          break;
        }
      }
      myfile.close();
    }
    else {
      std::cout << "GetMemInfo was unable to open file \"" << filename << "\"" << std::endl;
    }
    CHECK(nameFound);
    return value;
  }

  //----------------------------------------------------------------------------
  // use this to stuff info into the atSlot vector
  uint32_t AT_SLOT (const unsigned instr, const int physicalSlot)
  {
    return ((instr << 16) | physicalSlot);
  }

  //----------------------------------------------------------------------------
  // use this to extract the physical slot associated with uint32val
  uint16_t SLOT_AT_SLOT     (const uint32_t uint32val)
  {
    return (uint32val & 0xFFFFu);
  }

  //------------------------------------------------------------------------------
  // Scan the slots to find our boards of interest
  // - in a PAx system, our instrument should be in a "digital" slot (13-21)
  //------------------------------------------------------------------------------
  void ScanSlots()
  {
    if(slotsScanned)
      return;

    atSlot.clear();
    BoolS slotValid = false;
    firstWdspIdx = -1;
    int vecIdx(0);

    for ( int slot(minSlot); slot <= maxSlot; ++slot ) {
      StringS1D htInfo = SYS.GetHardwareType(slot, slotValid);
      if ( slotValid ) {
        bool found_WDSP_DIG(false);
        for ( RStringS1DIter instr = htInfo.Begin(); ! instr.End(); ++instr ) {
          if ((*instr == UTL_HWTYPE_WDSP_DIG) || (*instr == UTL_BOARD_NAME_WDSP)) { // UTL_BOARD_NAME_WDSP is "WDSP" and UTL_HWTYPE_WDSP_DIG is "WDSPDIG"
            found_WDSP_DIG = true;
            if ( isDebug() ) {
              std::cout << "Slot: " << std::setw(2) << slot << ", InstrumentHwType: " << *instr << std::endl;
            }
          }
        }
        if ( found_WDSP_DIG ) {
          BoardInfoStruct brdInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, slot, slotValid);
          if ( slotValid ) {
            if ( isDebug() ) {
              std::cout << "Slot: " << std::setw(2) << std::setfill(' ') << slot << ", Instrument: " << brdInfo.PartName
                        << " " << std::setw(3) << brdInfo.Prefix << "-" << std::setw(4) << brdInfo.PartNumber
                        << "-" << std::setw(2) << std::setfill('0') << brdInfo.Variation << " Rev(" << brdInfo.Revision
                        << "), Serial# : " << std::setw(8) << brdInfo.SerialNumber << ", EEPROM Last Updated : \'" << brdInfo.Date << "\'"
                        << std::endl;
            }
            if (isDMDx()) {
              if ( PHX_WDSP_PN == brdInfo.PartNumber  ) {
                if ( firstWdspIdx < 0 ) {
                  firstWdspIdx = vecIdx;
                }
                atSlot.push_back(AT_SLOT(brdInfo.PartNumber, slot));
                ++vecIdx;
              }
            }
            else { // PAx
              if ( WDSP_DIG_PN == brdInfo.PartNumber || WDSP_PN == brdInfo.PartNumber ) {
                if ( firstWdspIdx < 0 ) {
                  firstWdspIdx = vecIdx;
                }
                atSlot.push_back(AT_SLOT(brdInfo.PartNumber, slot));
                ++vecIdx;
              }
            }
          }
        }
      }
    }
    slotsScanned = true;
  }

} // namespace

//------------------------------------------------------------------------------
// Must be first test and cannot be by-passed.
//------------------------------------------------------------------------------
TEST(LoadBoardCheck)
{
  PrintTestName();

  // Test variables
  bool loadBoardCheck_enableExtendedValidation(true);
  loadBoardCheck_enableExtendedValidation = boolVar("LoadBoardCheck_EnableExtendedValidation", loadBoardCheck_enableExtendedValidation);

  // Set ExtendedValidation so the driver will run Validate
  setExtendedValidation(loadBoardCheck_enableExtendedValidation);

  UT_LoadBoardInfo(); // display load board info; no pass/fail needed
}

//------------------------------------------------------------------------------
// Must be second test and cannot be by-passed.
//------------------------------------------------------------------------------
TEST(InitializeAdapterBoard)
{
  PrintTestName();

  // Use AdapterBoard_wdsp_dig

  // Only needed on first execution
  if (adapterBoardIsSet == false) {

    int wdspCount(0);
    for ( int slot(minSlot); slot <= maxSlot; ++slot ) {
      BoolS slotValid(false);
      BoardInfoStruct brdInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, slot, slotValid);
      if (slotValid) {
        if (isDMDx()) {
          if (brdInfo.PartNumber == PHX_WDSP_PN)
             ++wdspCount;
        }
        else {
          if(brdInfo.PartNumber == WDSP_DIG_PN || brdInfo.PartNumber == WDSP_PN)
            ++wdspCount;
        }
      }
    }
    std::cout << "InitializeAdapterBoard Number of WDSPDIG boards: " << wdspCount << std::endl;

    StringS adapterBoardS;
    adapterBoardS = "AdapterBoard_wdsp_dig";
    maxSites = 4;

    Adapterboard adapterBoard(adapterBoardS);
    if (adapterBoard.Valid()) {
      BaseSymbol *symb = TR_FindSymbol((const char *)adapterBoardS);
      if (symb != NULL) {
        EV_CURTP -> SetActiveLoadboard(symb);
        std::cout << "Setting Adapterboard to " << adapterBoardS << std::endl;
        adapterBoardIsSet = true;
      }
    }
    CHECK(adapterBoardIsSet);
  }

  // Determine whether extra Verbose output is desired
  enableVerbose = (5 <= verboseLevel()) ? true : false;

  // Print memory values
  PrintMemInfo(enableVerbose);

  // Determine system installed RAM
  unsigned memTotal_kb = GetMemInfo("MemTotal");
  if (isDMDx()) {
    unsigned minMem_kB = 32000000; // 32GB
    std::cout << "MinMem:         " << minMem_kB   << " kB" << std::endl;
    if(!isSimMode)
      VERBOSE_CHECK(minMem_kB <= memTotal_kb);
  }
  else { // PAx
    unsigned minMem_kB = 16000000; // 16GB
    std::cout << "MinMem:         " << minMem_kB   << " kB" << std::endl;
    if(!isSimMode)
      VERBOSE_CHECK(minMem_kB <= memTotal_kb);
  }

  std::cout << std::endl;
}

//------------------------------------------------------------------------------
// Display Cage/Slot/FPGA info
//------------------------------------------------------------------------------
TEST(InstrumentBoardInfo)
{
  PrintTestName();

  // Check the actual against the minimum FPGA revisions
  class FpgaRev
  {
  private:
    std::string Name;
    int Major, Minor, Rev;

  public:
    FpgaRev(const std::string Name, int Major, int Minor, int Rev) 
      :Name(Name),  Major(Major), Minor(Minor), Rev(Rev) 
    {}

    void Display() const
    {
      std::cout << "  " << Name << ": " << Major << "." << Minor << "." << Rev << std::endl;
    }
  };

  ScanSlots();

  Core::Register& reg(Core::HWContext::getCurrentThreadHWContext().getRegister());

  // for each installed WDSP_DIG_PN
  for ( auto itr : atSlot) {
    uint16_t slot (SLOT_AT_SLOT(itr));
    // uint16_t instr_at_slot(INSTR_AT_SLOT(itr));
    Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);

    {
      Core::RegisterBus &kayakRegBus(instr->getRegisterBusByName("Kayak")); // SPIBUS
      reg.setRegisterBus(kayakRegBus);
      const uint16_t kayakFpgaRev(reg.read(SPIBUS::KAYAK::FPGA_REV_Kayak));

      // Display the Cage/Slot info
      if (isDMDx()) {
        std::string cageId(instr->getInstrInfo().getIndexName());
        uint16_t slotId(instr->getInstrInfo().getSlotId());
        std::cout << "Slot: " << std::setw(2) << std::setfill(' ') << slot << ", CageID: " << cageId << ", SlotID: " << slotId << std::endl;
      }
      else {
        const uint16_t kayakStatus(reg.read(SPIBUS::KAYAK::STATUS_Kayak));
        uint16_t cageId((kayakStatus & SPIBUS::KAYAK::STATUS_Kayak_CAGEID) >> SPIBUS::KAYAK::STATUS_Kayak_CAGEID_OFFSET);
        uint16_t slotId((kayakStatus & SPIBUS::KAYAK::STATUS_Kayak_SLOTID) >> SPIBUS::KAYAK::STATUS_Kayak_SLOTID_OFFSET);
        std::cout << "Slot: " << std::setw(2) << std::setfill(' ') << slot << ", CageID: " << cageId << ", SlotID: " << slotId << std::endl;
      }

      // Display and check the KAYAK FPGA Rev info
      FpgaRev KAYAK_FpgaRev("KAYAK     FPGA Revision",
                            ((kayakFpgaRev & SPIBUS::KAYAK::FPGA_REV_Kayak_MAJOR) >> SPIBUS::KAYAK::FPGA_REV_Kayak_MAJOR_OFFSET),
                            ((kayakFpgaRev & SPIBUS::KAYAK::FPGA_REV_Kayak_MINOR) >> SPIBUS::KAYAK::FPGA_REV_Kayak_MINOR_OFFSET),
                            ((kayakFpgaRev & SPIBUS::KAYAK::FPGA_REV_Kayak_REV)   >> SPIBUS::KAYAK::FPGA_REV_Kayak_REV_OFFSET));

      KAYAK_FpgaRev.Display();
    }

    {
      Core::RegisterBus &cpinRegBus(instr->getRegisterBusByName("Seg0"));
      reg.setRegisterBus(cpinRegBus);
      const uint32_t cpinFpgaRev(reg.read(SEG0::CPIN::FPGA_REV));

      // Display and check the CPIn FPGA Rev info
      FpgaRev CPIn_FpgaRev("CPIn      FPGA Revision",
                           ((cpinFpgaRev & SEG0::CPIN::FPGA_REV_MAJOR) >> SEG0::CPIN::FPGA_REV_MAJOR_OFFSET),
                           ((cpinFpgaRev & SEG0::CPIN::FPGA_REV_MINOR) >> SEG0::CPIN::FPGA_REV_MINOR_OFFSET),
                           ((cpinFpgaRev & SEG0::CPIN::FPGA_REV_REV)   >> SEG0::CPIN::FPGA_REV_REV_OFFSET));

      CPIn_FpgaRev.Display();
    }

    {
      Core::RegisterBus &sailRegBus1(instr->getRegisterBusByName("Seg1"));
      reg.setRegisterBus(sailRegBus1);
      const uint32_t sailFpgaRevSeg1(reg.read(SEG1::SAIL::FPGA_REV));

      // Display and check the SAILBOAT SEG1 FPGA Rev info
      FpgaRev SailSeg1_FpgaRev("SAIL.Seg1 FPGA Revision",
                               ((sailFpgaRevSeg1 & SEG1::SAIL::FPGA_REV_MAJOR) >> SEG1::SAIL::FPGA_REV_MAJOR_OFFSET),
                               ((sailFpgaRevSeg1 & SEG1::SAIL::FPGA_REV_MINOR) >> SEG1::SAIL::FPGA_REV_MINOR_OFFSET),
                               ((sailFpgaRevSeg1 & SEG1::SAIL::FPGA_REV_REV)   >> SEG1::SAIL::FPGA_REV_REV_OFFSET));

      SailSeg1_FpgaRev.Display();
      Core::RegisterBus &sailRegBus2(instr->getRegisterBusByName("Seg2"));
      reg.setRegisterBus(sailRegBus2);
      const uint32_t sailFpgaRevSeg2(reg.read(SEG2::SAIL::FPGA_REV));

      // Display and check the SAILBOAT SEG2 FPGA Rev info
      FpgaRev SailSeg2_FpgaRev("SAIL.Seg2 FPGA Revision",
                               ((sailFpgaRevSeg2 & SEG1::SAIL::FPGA_REV_MAJOR) >> SEG1::SAIL::FPGA_REV_MAJOR_OFFSET),
                               ((sailFpgaRevSeg2 & SEG1::SAIL::FPGA_REV_MINOR) >> SEG1::SAIL::FPGA_REV_MINOR_OFFSET),
                               ((sailFpgaRevSeg2 & SEG1::SAIL::FPGA_REV_REV)   >> SEG1::SAIL::FPGA_REV_REV_OFFSET));

      SailSeg2_FpgaRev.Display();
    }
  }
}

//------------------------------------------------------------------------------
// Test WDSP Transfer Time
//------------------------------------------------------------------------------
TEST(WdspTransferTime)
{
  PrintTestName();

  // Tests will use Pins Dig_OddA and Dig_AllA
  //
  // Pin        SITE_1          SITE_2          SITE_3          SITE_4
  // ---------- --------------  --------------  --------------  --------------
  // Dig_OddA   @Slot0.DIG_1_A  @Slot0.DIG_3_A  @Slot1.DIG_1_A  @Slot1.DIG_3_A
  // Dig_AllA   @Slot0.DIG_1_A  @Slot0.DIG_2_A  @Slot0.DIG_3_A  @Slot0.DIG_4_A

  //--------------------------------------------------------------------------

  // Test constants
  const StringS waveNameS("WdspTransferTime");
  const unsigned loopCount(1);
  const unsigned utpAverages(8);
  const double sampleRate(WDSP_DIG_CONVERTER_RATE_2500M);
  const bool isComplex(true);
  const unsigned ddcFactor(2);
  const UTL_COMPLEX_OR_REAL complexOrReal(UTL_COMPLEX);
  const unsigned decimationRatio(2);
  const unsigned offset(0);
  const int numReadRaws(5);

  // If UTP is enabled need to account for 1 more utp sync in the timeout time.
  // Worse case is we just missed the sync and need to wait until the next UTP period.
  const bool utpEnable(true);
  const unsigned utpOverhead(1);

  //----------------------------------------------------------------------------
  // Test variables
  int numSites;
  const SITE *curSites = utl_Sites::GetActiveSites(numSites);

  //----------------------------------------------------------------------------
  typedef std::set<Sites> SiteSet;
  struct TransferTimeTestStruct {
    PinML pinML;
    SiteSet sites;
  };

  SiteSet sitesDig_OddA;
  SiteSet sitesDig_AllA;

  if(numSites == 4) {
    sitesDig_OddA.insert(SITE_1);
    sitesDig_OddA.insert(SITE_1+SITE_2);
    sitesDig_OddA.insert(SITE_1+SITE_2+SITE_3+SITE_4);
    sitesDig_AllA.insert(SITE_1+SITE_2+SITE_3+SITE_4);
  }
  else if((numSites == 2) || (numSites == 3)) {
    // use 2 sets of sites for OddA
    // firstActiveSite
    // firstActiveSite + nextActiveSite
    //use 1 set of sites for AllA
    // firstActiveSite + nextActiveSite
    Sites newSites(NO_SITES);
    for (int ii(0); ii<2; ++ii) {
      newSites += curSites[ii];
      sitesDig_OddA.insert(newSites);
      if (ii == 1)
        sitesDig_AllA.insert(newSites);
    }
  }
  else if(numSites == 1) {
    sitesDig_OddA.insert(utl_Sites::GetFirstActiveSite());
    sitesDig_AllA.insert(utl_Sites::GetFirstActiveSite());
  }


  std::vector<TransferTimeTestStruct> transferTimeTestStructs = {
    { "Dig_OddA", sitesDig_OddA },
    { "Dig_AllA", sitesDig_AllA }
  };

  // UTP sync average complex captures must be a min of 128 samples and a modulus of 16 samples
  std::vector<u_int64_t> captureSizes = { 1024, 8192 }; // readSize = 2X captureSize
  if(!isSimMode) {
    captureSizes.push_back(61440);
    captureSizes.push_back(500000);
    captureSizes.push_back(1000000);
    captureSizes.push_back(10000000);
  }

  //----------------------------------------------------------------------------
  // Test Initialization
  //----------------------------------------------------------------------------

  // Force the driver to call ThreadableReader in sim
  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  //----------------------------------------------------------------------------
  for (auto transferTimeTestStruct : transferTimeTestStructs) {

    auto pinML(transferTimeTestStruct.pinML);
    auto sites(transferTimeTestStruct.sites);

    const int numPins(pinML.GetNumPins());

    //----------------------------------------------------------------------------
    for(auto site : sites) 
    {
      {
        // Create this code block so that SiteSetRestore destructor
        // restores ActiveSites before calling Initialize.
        // Avoid continue statements in this code block.
        SiteSetRestore siteSetRestore(site);

        int numActiveSites;
        UTL_SiteInfo::GetActiveSites(numActiveSites);

        const UnsignedM loopCountM(loopCount);
        const UnsignedM utpAveragesM(utpAverages);
        const FloatM sampleRateM(sampleRate);
        const FloatM1D Carrier(numPins, 999.0);
        const FloatM1D IF(numPins, 0.0);
        const UnsignedM offsetM(offset);
        const UnsignedM decimationRatioM(decimationRatio);

        // Enable UTP Sync
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, pinML, BoolM1D(numPins, utpEnable)));

        UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));

        //----------------------------------------------------------------------
        for(auto captureSize : captureSizes) {

          const UnsignedM captureSizeM(captureSize);
          const unsigned readSize(captureSize * ddcFactor);

          // DefineWaveform
          DefineWaveform defineWaveform (waveNameS, pinML, captureSizeM, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
          UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

          // Prepare
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

          // Set timeout
          double timeOutSec = 1.25*GetCaptureTime(isComplex, utpAverages+utpOverhead, captureSize, sampleRate); // 25% greater than expected capture time
          dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(timeOutSec));

          // Start, Wait, and Stop to set DIG_CAPTURE_CNT
          delayMgr->WaitForSystem();
          BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
          VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
          VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, pinML, UTL_GENERIC_STRUCT()));

          // No need for LoadCaptureMemoryArbitrary since we are not going to check the captured values

          // Measure ReadRaw test time
          std::stringstream ss;
          ss << "WdspTransferTime"
             << "; pinName; " << pinML.GetName()
             << "; numActiveSites; " << numActiveSites
             << "; site; " << site
             << "; isComplex; " << isComplex
             << "; captureSize; " << captureSize;

          TestTimeHelper testTimeHelper(ss.str());
          FloatM2D dataM2DAct(numPins, readSize, -999.0);
          for(unsigned readRawCount(0); readRawCount < numReadRaws; ++readRawCount) {
            testTimeHelper.StartTimer();
            VERBOSE(ReadRaw(pinML[0], waveform, offset, captureSize, dataM2DAct, -1)); // use pin_index = -1 for faster performance
            testTimeHelper.StopTimer();
          }
          testTimeHelper.Display();
        }
      }
      // put back to initial state
      VERBOSE(InitAtEndOfTestBlock());
    }
  }
  // put back to initial state
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1));
}

//------------------------------------------------------------------------------
// Do not put tests below this one.
// Do not comment out this test.  It is the last test to be run.
// If this is not executed then the HUT will get errors from the model
// about dsp pins still being connected.
//------------------------------------------------------------------------------
TEST(LastTest)
{
  PrintTestName();

  // Set ExtendedValidation back to false
  setExtendedValidation(false);
}
