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
#include "data_buffer/DataBuffer.h" // vobs/objects
#include <fstream>

// to debug with cap area access
//  Cosmos::CapArea::rootArea("")->setS("Hw.WDSP_DIG.DIG.execCmd", "setup");
// or
//  Cosmos::CapArea::Pointer cap(Cosmos::CapArea::rootArea(""));
//  cap->setS("Hw.WDSP_DIG.DIG.execCmd", "setup");

using namespace LTXC;
using namespace LTXC::WDSP_DIG; // For all WDSP_DIG registers
using namespace WDSP_DIG::SEG1::SAIL; // For all registers that have the same value for SEG1 and SEG2
using namespace WDSP_DIG::SEG1::CPIN;     // For all CPin registers
using namespace WDSP_DIG::SPIBUS::KAYAK;  // For all kayak registers
using namespace WDSP_UT; // For EUT/HUT shared helpers

namespace
{
  //#define WDSP_DEBUG_BUFF
  //#define WDSP_USE_AUTOMARKER    // NOTE: to remove after debug
  //#define WDSP_TRIGGER_LOG_SNIFF // NOTE: to remove after debug

  //----------------------------------------------------------------------------
  // File constants
  //----------------------------------------------------------------------------
  const UTL::PinM  Dig_OddA ("Dig_OddA"),  Dig_OddB ("Dig_OddB");
  const UTL::PinM  Dig_EvenA("Dig_EvenA"), Dig_EvenB("Dig_EvenB");
  const UTL::PinML Dig_Odd ("Dig_Odd"),    Dig_Even ("Dig_Even"), Dig_A("Dig_A"), Dig_B("Dig_B");
  const UTL::PinML allDigPins("Dig");

  const int minSlot(isDMDx() ? 0 : LTXC::WDSP_DIG::MIN_SLOT); // the minimum PAx slot number
  const int maxSlot(LTXC::WDSP_DIG::MAX_SLOT); // the maximum PAx slot number

  const unsigned WDSP_DIG_PN(1801);
  const unsigned WDSP_PN(1817);
  const unsigned PHX_WDSP_PN(1847);

  // ADC Register names ending in _LOCAL are per channel registers
  unsigned const FAST_DETECT_CONTROL_LOCAL = 0x245;

  bool enableVerbose(false);

  //----------------------------------------------------------------------------
  // File variables
  //----------------------------------------------------------------------------
  bool adapterBoardIsSet(false);
  int maxSites(0);

  //----------------------------------------------------------------------------
  // Helper functions and classes
  //----------------------------------------------------------------------------

#ifdef WDSP_USE_AUTOMARKER
  class AutoMarker {
      const std::string Cxt;
  public:
      AutoMarker(std::string const& cxt) : Cxt(cxt) {
          if (Core::TesterBus::TesterItf::isLoggingOn()) {
              Cosmos::AutoLog log;
              log << "WdspTraceMark (Enter): " << Cxt << std::endl;
          }
      }
      ~AutoMarker() {
          if (Core::TesterBus::TesterItf::isLoggingOn()) {
              Cosmos::AutoLog log;
              log << "WdspTraceMark (Exit ): " << Cxt << std::endl;
          }
      }
      void appendMsg(std::string const& msg) {
          if (Core::TesterBus::TesterItf::isLoggingOn()) {
              Cosmos::AutoLog log;
              log << msg << std::endl;
          }
      }
  };
#endif
#ifdef WDSP_TRIGGER_LOG_SNIFF // NOTE: to remove after debug
  void triggerLog(const PinML &pinML, const bool enable)
  {
    if (isSimMode)
      return;

    utl_IPinML iPins = UTL_GetInternalPinML(pinML);
    Core::Resource rsrc(iPins.GetInternalTesterBusResourceId());
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Register &reg(hwc.getRegister());

    // Trigger Log operations are per segment, not per resource
    for (SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
      RegisterBus &regBus(segItr.getRegisterBus());
      reg.setRegisterBus(regBus);
      if ( enable ) {
        reg.write(SAIL_CONTROL, SAIL_CONTROL_TRG_LOG_RST);
        reg.write(SAIL_CONTROL, SAIL_CONTROL_TRG_LOG_EN_WE | SAIL_CONTROL_TRG_LOG_EN | SAIL_CONTROL_TRG_LOG_NO_WRAP_WE);
      } else {
        reg.write(SAIL_CONTROL, SAIL_CONTROL_TRG_LOG_EN_WE);
      }
    }
  }
#endif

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
  bool DoSkipReadRaw(int numPins, u_int64_t readSize, bool isComplex, int sizeFactor, std::ostringstream &msg)
  {
    bool doSkipReadRaw(false);
    const unsigned bytesPer_Sample(8), bytesPer_kiloByte(1024);
    int numActiveSites;
    UTL_SiteInfo::GetActiveSites(numActiveSites);
    int numLoadedSites;
    UTL_SiteInfo::GetLoadedSites(numLoadedSites);

    int newSizeFactor((isValgrind() ? 2 : 1) * sizeFactor);
    u_int64_t maxReadSize = MAX_READ_SAMPLES;
    u_int64_t memRqrd_kB = numPins*readSize*numActiveSites*newSizeFactor*bytesPer_Sample/bytesPer_kiloByte;
    u_int64_t memFree_kB = GetMemInfo("MemFree");

    msg << "DoSkipReadRaw"
        << " numPins " << numPins
        << " readSize " << readSize
        << " isComplex " << isComplex
        << " sizeFactor " << sizeFactor
        << " newSizeFactor " << newSizeFactor
        << " numActiveSites " << numActiveSites
        << " numLoadedSites " << numLoadedSites
        << " maxReadSize " << maxReadSize
        << std::endl
        << " Required memory is " << memRqrd_kB << " kB"
        << " Free memory is " << memFree_kB << " kB"
        << std::endl;

    if(maxReadSize < readSize) {
      msg << " Read size is greater than maxReadSize. doSkipReadRaw = true" << std::endl;

      doSkipReadRaw = true;
    }
    if(memFree_kB < memRqrd_kB) {
      msg << " Required memory is greater than free memory. doSkipReadRaw = true" << std::endl;
      doSkipReadRaw = true;
    }
    if(!doSkipReadRaw)
      msg << " doSkipReadRaw = false" << std::endl;

    return doSkipReadRaw;
  }

  //----------------------------------------------------------------------------
  struct prepareStruct
  {
    double converterRate;
    unsigned points;
    unsigned decimation;
    unsigned fpga_jesd_clkdiv;
    unsigned utp;
    unsigned loopCnt;
    UTL_COMPLEX_OR_REAL complexType;
    std::string comment;
  };

  //----------------------------------------------------------------------------
  void measFreqCounter(const UTL::PinML &Pins, const double expFreq, const WDSPDDSSupport::wdspDDSErr expResult)
  {
    IMPORT_UT_CONTEXT(); // to use CHECK

    // Use SegmentRsrcIter since each instrument has 2 slices with different counters.

    utl_IPinML iPins = UTL_GetInternalPinML(Pins);
    const WDSPDDSSupport &suppRef(WDSPDDSSupport::reference());
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource wdspRsrc(iPins.GetInternalTesterBusResourceId());
    for (Core::SegmentRsrcIter sItr(wdspRsrc); !sItr.atEnd(); ++sItr)
    {
      // freq will get overwritten by the call to measFreqCounter.
      double measFreq(expFreq);
      unsigned int winSize(0), sampCnt(0);
      Core::HWContext::ResourcePusher push(hwc, *sItr);
      WDSPDDSSupport::wdspDDSErr status(suppRef.measFreqCounter(hwc, WDSPDDSSupport::digDDS, measFreq, winSize, sampCnt));
      if (!isSimMode) {
        VERBOSE_CHECK_EQUAL(expResult, status);
        if (expResult == WDSPDDSSupport::wdspDDSErr::ddsSuccess)
          VERBOSE_CHECK(checkClose(expFreq, FloatS(measFreq), expFreq * 0.01));
      }

      if(isDebug()) {
        std::stringstream ss;
        ss << "  measFreqCounter: Expected Freq: " << std::setprecision(12) << expFreq << " Measured Freq: " << measFreq;
        ss << " Window Size: " << winSize << " Sample Count: " << sampCnt << " Segment Resources: " << *sItr;
        std::cout << ss.str() << std::endl;
      }
    }
  }

  //----------------------------------------------------------------------------
  // This Window is a moving average window.
  // The window contains maxSamples of data and averages them.
  // The window acts like a fifo so first element in is first
  // pushed out when a new element is added.
  class Window
  {
  public:
    Window() : maxSize(16) {};
    Window(unsigned maxSamples) : maxSize(maxSamples) {};
    ~Window()
    {
      container.clear();
    }

    void push(unsigned count, double value)
    {
      size_t size(container.size());
      container.resize(size+1);
      for (size_t ii(size); ii > 0; --ii) {
        container[ii] = container[ii-1];
      }
      container[0] = std::make_tuple(count, value);
      if (container.size() > maxSize) {
        container.resize(maxSize);
      }
    }

    // returns the average of the values in the container
    double average()
    {
      double total(0.0);
      size_t size(container.size());
      for (size_t ii(0); ii < size; ++ii) {
        total += std::get<1>(container[ii]);
      }
      double average = total / size;
      return average;
    }

  private:
    //                        count,     value
    std::vector<std::tuple<unsigned,    double>> container; // count is for debug.
    const size_t maxSize;
  };

  //----------------------------------------------------------------------------
  void CheckSamplesPerPeriod(const PinM &pinM, const FloatM2D &dataM2DAct, const unsigned numSamplesPerStep, const double numStepsPerPeriod,
                             const unsigned numSamplesToAverage, const unsigned numPeriodsBetweenEdges, const double tolerance,
                             const UTL_COMPLEX_OR_REAL &complexOrReal, bool testPhase=false, bool iBeforeQ=true)
  {
    // dataM2DAct has the sampled waveform data but we don't know where in the waveform the capture started.
    // numSamplesPerStep used in undersampling. should be 1 if not undersampling.
    // numStepsPerPeriod is the number of steps to sample one period of the waveform.
    // numSamplesToAverage is to create the window size and average that number of samples to determine hi or low value.
    // numPeriodBetweenEdges is the number of periods between the first rising edge and the next rising edge to be found.
    // tolerance is a percent divided by 100, ie .05.
    // testPhase if true will cause the validation of I is before Q or Q before I in time domain. If false then iBeforeQ is ignored and no validation occurs.
    // iBeforeQ if true will validate I is before Q in time domain. If false will validate Q before I in time domain.
    // Find edges in 2 passes for each pin.
    // complexOrReal is used to to determine if needed to divide the sample index by 2 in the capture memory.
    // For complex the hardware layout is i and q sample in one memory location.
    // Reading the data into the M2D the i is in the even locations and the q is in the odd locations.
    // The first pass find the min and max of the data and calculate the midpoint.
    // The second pass is compare data to midpoint.
    // Use an averaging window to look at the samples.
    // The window is like a fifo, first in and first out; we only keep the latest samples in the window.
    // The window holds numSamplesToAverage and the average is what comes out of the window.
    // If the average is below the midpoint then mark the sample as 0.
    // If the sample is above the midpoint then mark the sample as 1.
    // When the sample switches from 0 to 1 that is the rising edge.
    // When the sample switches from 1 to 0 that is the falling edge.
    // Mark the index where the rising edge is and then mark where the next rising edge is.
    // The difference should be within tolerance of calculated steps.

    IMPORT_UT_CONTEXT(); // to use CHECK

    static const unsigned numHysteresisBits(32);
    static const double hysteresisVal(numHysteresisBits * SEG1::SAIL::DIG_MEMDAT_VAL_LSB);
    static const double minVLimit(-1.118); // From WDSP_DCV_Verify_Descriptin.docx
    static const double maxVLimit(1.118); // From WDSP_DCV_Verify_Descriptin.docx

    unsigned numSamplesBetweenEdges(numSamplesPerStep * numStepsPerPeriod * numPeriodsBetweenEdges);
    unsigned numSamplesPerPeriod(numSamplesPerStep * numStepsPerPeriod);
    double edgeLimit((numSamplesBetweenEdges * tolerance));

    utl_IPinML ipins = UTL_GetInternalPinML(pinM);

    for (utl_IPinMLIter pinItr(ipins.Begin()); !pinItr.End(); ++pinItr) {
      utl_PinSRec const &pinSRec(*pinItr);
      SITE site(pinSRec.GetSite());
      int pinIndex(pinSRec.GetPinIndex());
      double *ptr_start, *ptr_stop;
      auto tmpRef(dataM2DAct[site][pinIndex]);
      tmpRef.GetPointers(ptr_start, ptr_stop);
      bool dumpM2DToCsv(false);

      // make vector of vectors of points.
      // single vector for real capture
      // two vectors for complex (I and Q)

      std::vector<std::vector<double>> memDataToTest;
      std::vector<double> iData;
      std::vector<double> qData;

      if (complexOrReal == UTL_REAL) {
        for (; ptr_start != ptr_stop; ++ptr_start) {
          iData.push_back(*ptr_start);
        }
        memDataToTest.push_back(iData);
      }
      else { // complex
        for (unsigned ii(0); ptr_start != ptr_stop; ++ptr_start, ++ii) {
          if ((ii % 2) == 0) { // iData
            iData.push_back(*ptr_start);
          }
          else { // qData
            qData.push_back(*ptr_start);
          }
        }
        memDataToTest.push_back(iData);
        memDataToTest.push_back(qData);
      }

      unsigned risingEdgeSampleIdata(0);
      unsigned risingEdgeSampleQdata(0);
      unsigned iDataIs0(0);
      for (auto memData : memDataToTest) {
        dumpM2DToCsv = false; // reset for each capture
        double min(DBL_MAX), max(-DBL_MAX), midpoint(0), highLimit(0), lowLimit(0), currentLimit(0);
        size_t memSize(memData.size());

        for (size_t ii(0); ii < memSize; ++ii) {
          if (min > memData[ii])
            min = memData[ii];
          if (max < memData[ii])
            max = memData[ii];
        }

        VERBOSE_CHECK((min > minVLimit) && (max < maxVLimit));
        if (!((min > minVLimit) && (max < maxVLimit))) {
          std::cout << "min: " << min << " max: " << max << " minVLimit: "<< minVLimit <<" maxVLimit: " << maxVLimit << std::endl;
          if (enableVerbose) {
            std::ostringstream filename;
            FloatM2D ncDataM2D(dataM2DAct);  // need non const version
            filename << "/opt/ltx/testers/" << SYS.GetTesterName() << "/log/WDSPHUTCheckSamplesPerPeriodM2D_" << numStepsPerPeriod << ".csv";
            DumpCapture(ncDataM2D, ncDataM2D, filename.str().c_str());
            dumpM2DToCsv = true;
          }
        }

        midpoint = (max + min) / 2.0;
        highLimit = midpoint + hysteresisVal;
        lowLimit  = midpoint - hysteresisVal;
        currentLimit = highLimit;

        if ( isDebug() )
          std::cout << "CheckSamplesPerPeriod " << numStepsPerPeriod << " Vmin:" << min << " Vmax:" << max << " Vmid:" << midpoint
                    <<  " highLimit:" << highLimit << " lowLimit:" << lowLimit << std::endl;

        // Use a window to search thru the points to find rising edges.
        // Mark where the first and next rising edges are found.

        unsigned firstRisingEdge(0), nextRisingEdge(0);
        unsigned state(0); // state 0: initial state, looking for low
        // state 1: low found looking for rising edge.
        // state 2: first rising edge found, looking for falling edge.
        // state 3: falling edge found, looking for next rising edge.

        Window window(numSamplesToAverage);

        // 2nd pass find rising edges
        bool Found2RisingEdges(false); // This is to flag found both edges.  Easier to understand than state > 2.
        bool cacheLevel(false);
        unsigned numPeriodsWalked(0);
        unsigned numSamplesInWindow(0);
        for (size_t ii(0); ii < memSize; ++ii) {
          if ((ii % numSamplesPerStep) == 0) {  // decimate and only look at every step.
            window.push(ii, memData[ii]);
            ++numSamplesInWindow;

            // Fill window with samples until full and can average
            if (numSamplesInWindow < numSamplesToAverage) {
              continue;
            }

            // For levels, false = average below midpoint.
            //             true  = average above midpoint.

            double average(window.average());
            bool newLevel(average > currentLimit);

            // Add hysteresis to remove dips from causing a change in level.
            // Now it has to dip below the hysteresis value or rise above hysteresis value
            // to change the level.

            if (newLevel) {
              currentLimit = lowLimit;
            } else {
              currentLimit = highLimit;
            }

            if (numSamplesInWindow == numSamplesToAverage)
              cacheLevel = newLevel;

#if 0
            std::cout << "ii:" << ii << " numSamplesInWindow:" << numSamplesInWindow
                      << " Val:" << memData[ii] << " Ave:" << average << " currentLimit:" << currentLimit
                      << " cacheLevel:" << cacheLevel << " newLevel:" << newLevel << std::endl;
#endif
            switch (state) {
            case 0:
              // For initial state want a low.
              if (cacheLevel == false) {
                // at a low so increment state
                ++state;
              }
              else if (newLevel == false) {
                cacheLevel = newLevel;
                ++state;
              }
              break;
            case 1:
              // Found low now find high point.
              if (newLevel == true) {
                firstRisingEdge = ii;
                cacheLevel = newLevel;
                if(iDataIs0 == 0)
                  risingEdgeSampleIdata = ii;
                else
                  risingEdgeSampleQdata = ii;
                ++state;
              }
              break;
            case 2:
              // found high now find low
              if (newLevel == false) {
                cacheLevel = newLevel;
                ++state;
              }
            case 3:
              // found first high and low now search thru periods for next rising edge.
              if (cacheLevel == false) { // cacheLevel is low
                // searching for the right rising edge
                if (newLevel == true) {
                  ++numPeriodsWalked;
                  cacheLevel = newLevel;
                  if (numPeriodsWalked == numPeriodsBetweenEdges) {
                    // At the right period and at first high for that period.
                    // std::cout << "Found Hi Level risingEdge state 3" << std::endl;
                    nextRisingEdge = ii;
                    Found2RisingEdges = true;
                    ++state;
                  }
                }
              }
              else if(newLevel == false) {  // cacheLevel is high and newLevel is low
                cacheLevel = false;
              }
              break;
            default:
              break;
            };

            if (state > 3)
              break;  // break from for loop
          }
        }

        if (state > 3) {
          // Now check that the edges are the correct samples apart.

          unsigned expectedSamplesBetweenEdges(numSamplesBetweenEdges);
          unsigned actualSamplesBetweenEdges(nextRisingEdge - firstRisingEdge);
          if ( isDebug() )
            std::cout << "Rising Edge Locations: " << pinSRec.GetTesterBusResourceItem() << " firstRisingEdge Sample Count: " << firstRisingEdge
                      << " nextRisingEdge Sample Count: " << nextRisingEdge<< " actualSamplesBetweenEdges:" << actualSamplesBetweenEdges
                      << " expectedSamplesBetweenEdges: " << expectedSamplesBetweenEdges << " tolerance:" << tolerance <<"(" << edgeLimit
                      <<  ")" << std::endl;
          VERBOSE_CHECK((actualSamplesBetweenEdges <= (expectedSamplesBetweenEdges + edgeLimit)) &&
                        (actualSamplesBetweenEdges >= (expectedSamplesBetweenEdges - edgeLimit)));
          if(!((actualSamplesBetweenEdges <= (expectedSamplesBetweenEdges + edgeLimit)) &&
               (actualSamplesBetweenEdges >= (expectedSamplesBetweenEdges - edgeLimit)))) {
            if (dumpM2DToCsv == false) {
              if (enableVerbose) {
                std::ostringstream filename;
                FloatM2D ncDataM2D(dataM2DAct);  // need non const version
                filename << "/opt/ltx/testers/" << SYS.GetTesterName() << "/log/WDSPHUTCheckSamplesPerPeriodM2D_" << numStepsPerPeriod << ".csv";
                DumpCapture(ncDataM2D, ncDataM2D, filename.str().c_str());
              }
            }
          }
        }

        // Verify that we captured 2 rising edges and performed the test.
        VERBOSE_CHECK_EQUAL(true, Found2RisingEdges);
        iDataIs0++;
      }

      // Check if we are to testPhase and we did I and Q data.
      if ((testPhase) && (iDataIs0 > 1)) {
        // The diff between I and Q edges should be 25% of the period.
        // Have a tolerance of 1%.
        const unsigned minPeriodTolerance(numSamplesPerPeriod * 0.24);
        const unsigned maxPeriodTolerance(numSamplesPerPeriod * 0.26);
        unsigned diffIandQ(0);
        unsigned tempIdata(risingEdgeSampleIdata);
        unsigned tempQdata(risingEdgeSampleQdata);
        if (iBeforeQ) {
          // if qdata greater than 1 period away from idata then they are from different periods
          // and bring qdata back 1 period to make them in the same period.
          // else if idata is in the next period and qdata is in this period then
          // bring idata back to this period.
          // else if idata is greater than qdata and idata is less than the period
          // then didn't capture idata before qdata so add 1 period to qdata to get them synced.

          if ((tempQdata > tempIdata) && (tempQdata > (tempIdata + numSamplesPerPeriod))) {
            tempQdata -= numSamplesPerPeriod;
          }
          else if ((tempIdata > tempQdata) && (tempIdata > numSamplesPerPeriod) && (tempQdata < numSamplesPerPeriod)) {
             tempIdata -= numSamplesPerPeriod;
          }
          else if ((tempIdata > tempQdata) && (tempIdata <= numSamplesPerPeriod)) {
            tempQdata += numSamplesPerPeriod;
          }
          diffIandQ = tempQdata - tempIdata;
        }
        else {
          // if idata greater than 1 period away from qdata then they are from different periods
          // and bring idata back 1 period to make them in the same period.
          // else if qdata is in the next period and idata is in this period then
          // bring qdata back to this period.
          // else if qdata is greater than idata and qdata is less than the period
          // then didn't capture qdata before idata so add 1 period to idata to get them synced.

          if ((tempIdata > tempQdata) && (tempIdata > (tempQdata + numSamplesPerPeriod))) {
            tempIdata -= numSamplesPerPeriod;
          }
          else if ( (tempQdata > tempIdata) && (tempQdata > numSamplesPerPeriod) && (tempIdata < numSamplesPerPeriod)) {
             tempQdata -= numSamplesPerPeriod;
          }
          else if ((tempQdata > tempIdata) && (tempQdata <= numSamplesPerPeriod)) {
            tempIdata += numSamplesPerPeriod;
          }
          diffIandQ = tempIdata - tempQdata;
        }
        if ( isDebug() ) {
          std::cout << "iBeforeQ:" << (iBeforeQ ? "true" : "false")
                    << " diffIandQ:" << diffIandQ
                    << " risingEdgeSampleIdata:" << risingEdgeSampleIdata
                    << " risingEdgeSampleQdata:" << risingEdgeSampleQdata
                    << " tempIdata:" << tempIdata
                    << " tempQdata:" << tempQdata
                    << " (minPeriodTolerance):" << (minPeriodTolerance)
                    << " (maxPeriodTolerance):" << (maxPeriodTolerance)
                    << std::endl;
        }
        VERBOSE_CHECK((diffIandQ > 0) && (diffIandQ >= minPeriodTolerance) && (diffIandQ < maxPeriodTolerance));
      }
    }
  }

  //----------------------------------------------------------------------------
  void GetNumberSamplesToEdge(const int pinIndex, const FloatM2D &dataActM2D, const unsigned numSamplesPerStep, const double numStepsPerPeriod,
                             const unsigned numSamplesToAverage, const UTL_COMPLEX_OR_REAL &complexOrReal,
                              const BoolM1D &sampleRisingEdgeM1D, UnsignedM1D &samplesToEdgeIM1D, UnsignedM1D &samplesToEdgeQM1D)
  {
    // Need to pass samplesToEdgeIM1D and samplesToEdgeQM1D as M1D otherwise will be cast to const if passed in as UnsignedM
    // pinIndex is passed in to index dataActM2D
    // dataM2Act has the sampled waveform data but we don't know where in the waveform the capture started.
    // numSamplesPerStep used in undersampling.  should be 1 if not undersampling.
    // numStepsPerPeriod is the number of steps to sample one period of the waveform.
    // numSamplesToAverage is to create the window size and average that number of samples to determine hi or low value.
    // sampleRisingEdgeM is true then want the sample that switches from falling to rising.  If false want sample of rising to falling.
    // Find edges in 2 passes for each pin.
    // complexOrReal is used to to determine if needed to divide the sample index by 2 in the capture memory.
    // If complex then both sampleRisingEdgeIM1D and sampleRisingEdgeQM1D will be filled.
    // For real captures only sampleRisingEdgeIM1D will be filled.
    // For complex the hardware layout is i and q sample in one memory location.
    // Reading the data into the M2D the i is in the even locations and the q is in the odd locations.
    // The first pass find the min and max of the data and calculate the midpoint.
    // The second pass is compare data to midpoint.
    // Use an averaging window to look at the samples.
    // The window is like a fifo, first in and first out; we only keep the latest samples in the window.
    // The window holds numSamplesToAverage and the average is what comes out of the window.
    // If the average is below the midpoint then mark the sample as 0.
    // If the sample is above the midpoint then mark the sample as 1.
    // When the sample switches from 0 to 1 that is the rising edge.
    // When the sample switches from 1 to 0 that is the falling edge.
    // Put the sample count where the sample switches from rise to fall or fall to rise in the samplesToEdgeM1D

    IMPORT_UT_CONTEXT(); // to use CHECK

    static const unsigned numHysteresisBits(32);
    static const double hysteresisVal(numHysteresisBits * SEG1::SAIL::DIG_MEMDAT_VAL_LSB);
    static const double minVLimit(-1.118); // From WDSP_DCV_Verify_Descriptin.docx
    static const double maxVLimit(1.118); // From WDSP_DCV_Verify_Descriptin.docx

    const FloatM1D dataActM1D(dataActM2D[pinIndex]);
    const BoolM sampleRisingEdgeM(sampleRisingEdgeM1D[pinIndex]);

    for (SiteIter sItr(LoadedSites.Begin()); !sItr.End(); ++sItr) {
      SITE site(sItr.GetValue());
      double *ptr_start, *ptr_stop;
      auto tmpRef(dataActM1D[site]);
      tmpRef.GetPointers(ptr_start, ptr_stop);

      // make vector of vectors of points.
      // single vector for real capture
      // two vectors for complex (I and Q)

      std::vector<std::vector<double>> memDataToTest;
      std::vector<double> iData;
      std::vector<double> qData;

      if (complexOrReal == UTL_REAL) {
        for (; ptr_start != ptr_stop; ++ptr_start) {
          iData.push_back(*ptr_start);
        }
        memDataToTest.push_back(iData);
      }
      else { // complex
        for (unsigned ii(0); ptr_start != ptr_stop; ++ptr_start, ++ii) {
          if ((ii % 2) == 0) { // iData
            iData.push_back(*ptr_start);
          }
          else { // qData
            qData.push_back(*ptr_start);
          }
        }
        memDataToTest.push_back(iData);
        memDataToTest.push_back(qData);
      }
      unsigned iDataIs0(0);
      for (auto memData : memDataToTest) {
        double min(DBL_MAX), max(-DBL_MAX), midpoint(0), highLimit(0), lowLimit(0), currentLimit(0);
        unsigned memSize(memData.size());

        for (unsigned ii(0); ii < memSize; ++ii) {
          if (min > memData[ii])
            min = memData[ii];
          if (max < memData[ii])
            max = memData[ii];
        }

        VERBOSE_CHECK((min > minVLimit) && (max < maxVLimit));
        if (!((min > minVLimit) && (max < maxVLimit))) {
          std::cout << "min: " << min << " max: " << max << " minVLimit: "<< minVLimit <<" maxVLimit: " << maxVLimit << std::endl;
          if (enableVerbose) {
            std::ostringstream filename;
            FloatM1D ncDataM1D(dataActM1D);  // need non const version
            filename << "/opt/ltx/testers/" << SYS.GetTesterName() << "/log/WDSPHUTGetNumberSamplesToEdgeM2D_" << numStepsPerPeriod << ".csv";
            DumpCapture(ncDataM1D, ncDataM1D, filename.str().c_str());
          }
        }

        midpoint = (max + min) / 2.0;
        highLimit = midpoint + hysteresisVal;
        lowLimit  = midpoint - hysteresisVal;
        currentLimit = highLimit;

        if ( isDebug() )
          std::cout << "GetNumberSamplesToEdge " << numStepsPerPeriod << " Vmin:" << min << " Vmax:" << max << " Vmid:" << midpoint
                    <<  " highLimit:" << highLimit << " lowLimit:" << lowLimit << std::endl;

        // Use a window to search thru the points to find rising / falling edges.
        // Mark where the first rising / falling edge is found.

        bool findRisingEdge(sampleRisingEdgeM[site]); // true is find rising edge, false find falling edge
        unsigned state(0);
        // for finding rising edge
        // state 0: initial state, looking for low
        // state 1: low found looking for rising edge.
        // for finding falling edge
        // state 0: initial state, looking for high
        // state 1: high found looking for falling edge.

        Window window(numSamplesToAverage);

        // 2nd pass find rising edges
        bool cacheLevel(false);
        unsigned numSamplesInWindow(0);
        for (unsigned ii(0); ii < memSize; ++ii) {
          if ((ii % numSamplesPerStep) == 0) {  // decimate and only look at every step.
            window.push(ii, memData[ii]);
            ++numSamplesInWindow;

            // Fill window with samples until full and can average
            if (numSamplesInWindow < numSamplesToAverage) {
              continue;
            }

            // For levels, false = average below midpoint.
            //             true  = average above midpoint.

            double average(window.average());
            bool newLevel(average > currentLimit);

            // Add hysteresis to remove dips from causing a change in level.
            // Now it has to dip below the hysteresis value or rise above hysteresis value
            // to change the level.

            if (newLevel) {
              currentLimit = lowLimit;
            }
            else {
              currentLimit = highLimit;
            }

            if (numSamplesInWindow == numSamplesToAverage)
              cacheLevel = newLevel;

#if 0
            std::cout << "ii:" << ii << " numSamplesInWindow:" << numSamplesInWindow
                      << " Val:" << memData[ii] << " Ave:" << average << " currentLimit:" << currentLimit
                      << " cacheLevel:" << cacheLevel << " newLevel:" << newLevel << std::endl;
#endif
            if (findRisingEdge) {
              switch (state) {
              case 0:
                // For initial state want a low.
                if (cacheLevel == false) {
                  // at a low so increment state
                  ++state;
                }
                else if (newLevel == false) {
                  cacheLevel = newLevel;
                  ++state;
                }
                break;
              case 1:
                // Found low now find high point.
                if (newLevel == true) {
                  if (iDataIs0 == 0) {
                    samplesToEdgeIM1D[site][pinIndex] = ii;
                  }
                  else {
                    samplesToEdgeQM1D[site][pinIndex] = ii;
                  }
                  cacheLevel = newLevel;
                  ++state;
                }
                break;
              default:
                break;
              };
            }
            else {
              switch (state) {
              case 0:
                // For initial state want a high.
                if (cacheLevel == true) {
                  // at a high so increment state
                  ++state;
                }
                else if (newLevel == true) {
                  cacheLevel = newLevel;
                  ++state;
                }
                break;
              case 1:
                // Found high now find low point.
                if (newLevel == false) {
                 if (iDataIs0 == 0) {
                    samplesToEdgeIM1D[site][pinIndex] = ii;
                  }
                  else {
                    samplesToEdgeQM1D[site][pinIndex] = ii;
                  }
                  cacheLevel = newLevel;
                  ++state;
                }
                break;
              default:
                break;
              };
            }

            if (state > 1)
              break;  // break from for loop
          }
        }

        iDataIs0++;
      }
    }
  }

  //----------------------------------------------------------------------------
  // typedef used to hold sample index and time to that index
  //                  sample, time
  typedef std::pair<unsigned, double> periodPair;

  //                freqNum  periodPair
  typedef std::map<unsigned, std::vector<periodPair>> MapFreqToSampleModuloTime;
  //----------------------------------------------------------------------------
  void SortCaptureTimeModulo(std::vector<periodPair> &vecSampleModuloTime, MapFreqToSampleModuloTime &mapFreqToSampleModuloTime,
                             const unsigned decimationRatio, const double converterRate, const double modulo, const unsigned numSamples, const unsigned freqNum)
  {
    if (mapFreqToSampleModuloTime.find(freqNum) != mapFreqToSampleModuloTime.end()) {

      // already did this for this sampleRate so just return what is cached.
      vecSampleModuloTime = mapFreqToSampleModuloTime[freqNum];
      return;
    }

    for (unsigned ii(0); ii < numSamples; ++ii) {
      double tempTime(ii*decimationRatio/converterRate);
      double result(std::fmod(tempTime, modulo));
      vecSampleModuloTime.push_back(std::make_pair(ii,result));
    }

    // sort the vector by increasing order of its pair's second value
    // if second value are equal, order by the pair's first value
    for (unsigned ii(0); ii < numSamples - 1; ++ii) {
      periodPair p1(vecSampleModuloTime[ii]);
      for (unsigned jj(ii+1); jj < numSamples; ++jj) {
        periodPair p2(vecSampleModuloTime[jj]);
        if (p1.second != p2.second) {
          if (p2.second < p1.second) {
            // swap positions of p1 and p2.
            vecSampleModuloTime[ii] = p2;
            vecSampleModuloTime[jj] = p1;
            p1 = p2;
          }
        }
        else {
          if (p2.first < p1.first) {
            // swap positions of p1 and p2.
            vecSampleModuloTime[ii] = p2;
            vecSampleModuloTime[jj] = p1;
            p1 = p2;
          }
        }
      }
      // std::cout << "index: " <<p1.first << " time: " << std::setprecision(12) << p1.second << std::endl;
    }

    // cache vecSampleModuloTime for time savings
    mapFreqToSampleModuloTime[freqNum] = vecSampleModuloTime;
  }

  //----------------------------------------------------------------------------
  // typedef used to hold sample time and value
  //                  time, value
  typedef std::pair<double, double> valuePair;
  //----------------------------------------------------------------------------
  void SortM2DCaptureOrder(const int pinIndex, const FloatM2D &dataM2D, const std::vector<periodPair> &vecSampleModuloTime,
                           const unsigned numSamples, FloatM1D &sortedTimeM1D, FloatM1D &sortedValueM1D, const unsigned executionNumber,
                           const double converterRate, const unsigned decimation, const unsigned freqNum, const bool ncoOn)
  {

    // Put the values and time into sorted order
    for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
      SITE site(sItr.GetValue());
      const FloatS1D &dataS1DRef(dataM2D[site][pinIndex]);
      unsigned index(0);
      for (std::pair<unsigned, double> element : vecSampleModuloTime) {

        // If ncoOn (complex data) then the even indexes of dataS1DRef is IData and odd indexes are QData.
        // Only care about IData so look at even indexes.
        double tempVal(0.0);
        if (ncoOn) {
          tempVal = dataS1DRef[element.first * 2];
        }
        else {
          tempVal = dataS1DRef[element.first];
        }
        sortedTimeM1D[site][index] = element.second;
        sortedValueM1D[site][index] = tempVal;
        index++;
      }
    }

    // save the captured values to file.
    if (enableVerbose) {
      std::ostringstream filename1;
      filename1 << "/tmp/SortM2DCaptureOrderValue_freqNum_" << freqNum
                << "_converterRate_" << converterRate
                << "_dec_" << decimation
                <<  "_" << executionNumber
                <<"_PinIndex_"<< pinIndex
                << ".csv";
      std::cout << "Dumping " << filename1.str() << std::endl;
      DumpCapture(sortedValueM1D, filename1.str().c_str());

      std::ostringstream filename2;
      filename2 << "/tmp/SortM2DCaptureOrderTime_freqNum_" << freqNum
                << "_converterRate_" << converterRate
                << "_dec_" << decimation
                <<  "_" << executionNumber
                <<"_PinIndex_"<< pinIndex
                << ".csv";
      std::cout << "Dumping " << filename2.str() << std::endl;
      DumpCapture(sortedTimeM1D, filename2.str().c_str());
    }
  }

  //----------------------------------------------------------------------------
  // map to hold Arr of RisingEdge times for each channel.
  //                chanNum,  Arr of Times
  typedef std::map<unsigned, std::vector<double>> MapChannelToTimeArr;

  //                chanNum,           slot, s_chan
  typedef std::map<unsigned, std::tuple<int, int>> MapChannelToSlotCh;

  //                freqNum, MapChannelToTimeArr
  typedef std::map<unsigned, MapChannelToTimeArr> MapFreqToChanToTimeArr;
  //----------------------------------------------------------------------------
  bool GetChannelRisingEdgeTime(PinM &pinM, const int pinIndex, const FloatM1D &sortedTimeM1D, const FloatM1D &sortedValueM1D, unsigned numSamples,
                                unsigned numSamplesToAverage, MapFreqToChanToTimeArr &mapFreqToChanToTimeArr, MapChannelToSlotCh &mapChannelToSlotCh, const BoolM1D &sampleRisingEdgeM1D,
                                const double converterRate, const unsigned decimation, const int numPins, const unsigned numExecutions, const unsigned executionNumber, const unsigned numExecutionAttempts, const unsigned freqNum, const bool ncoOn)
  {
    // sortedTimeM1D is an array of time that corresponds to the voltage value in sortedValueM1D at the same index.
    // numSamplesToAverage is to create the window size and average that number of samples to determine hi or low value.
    // Find edges in 2 passes for each pin.
    // The first pass find the min and max of the data and calculate the midpoint.
    // The second pass is compare data to midpoint.
    // Use an averaging window to look at the samples.
    // The window is like a fifo, first in and first out, we only keep the latest samples in the window.
    // The window holds numSamplesToAverage and the average is what comes out of the window.
    // If the average is below the midpoint then mark the sample as 0.
    // If the average is above the midpoint then mark the sample as 1.
    // When the sample switches from 0 to 1 that is the rising edge.
    // When the sample switches from 1 to 0 that is the falling edge.
    // Put the sorted time value where the sample switches from fall to rise in the mapChannelToTimeArr
    // returns true if rising edge was found. false otherwise

    IMPORT_UT_CONTEXT(); // to use CHECK
    bool result (true);
    const unsigned numHysteresisBits(32 * (ncoOn ? 120 : 1)); // need more hysteresis for using NCO because there's a ripple in the waveform with nco.
    const double hysteresisVal(numHysteresisBits * SEG1::SAIL::DIG_MEMDAT_VAL_LSB);
    static const double minVLimit(-1.118); // From WDSP_DCV_Verify_Descriptin.docx
    static const double maxVLimit(1.118); // From WDSP_DCV_Verify_Descriptin.docx

    const BoolM sampleRisingEdgeM(sampleRisingEdgeM1D[pinIndex]);

    utl_IPinML iPins = UTL_GetInternalPinML (pinM);
    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); ++piter) {
      const utl_PinSRec& pinSRec = *piter;
      int slot(pinSRec.GetBoardSlot());
      SITE site(pinSRec.GetSite());
      int s_chan(pinSRec.GetBoardChannel());
      unsigned channel(((site - 1) * numPins) + (pinIndex + 1));

      // Only need to fill mapChannelToSlotCh once per channel.
      if (mapChannelToSlotCh.find(freqNum) == mapChannelToSlotCh.end()) {
        mapChannelToSlotCh[channel] = std::make_tuple(slot, s_chan);
      }

      double *ptr_startTime, *ptr_stopTime, *ptr_startValue, *ptr_stopValue;
      auto tmpTimeRef(sortedTimeM1D[site]);
      tmpTimeRef.GetPointers(ptr_startTime, ptr_stopTime);
      auto tmpValueRef(sortedValueM1D[site]);
      tmpValueRef.GetPointers(ptr_startValue, ptr_stopValue);

      std::vector<double> valueVec;
      std::vector<double> timeVec;

      for (; ptr_startValue != ptr_stopValue; ++ptr_startValue) {
        valueVec.push_back(*ptr_startValue);
      }
      for (; ptr_startTime != ptr_stopTime; ++ptr_startTime) {
        timeVec.push_back(*ptr_startTime);
      }

      double min(DBL_MAX), max(-DBL_MAX), midpoint(0), highLimit(0), lowLimit(0), currentLimit(0);
      unsigned memSize(valueVec.size());

      for (unsigned ii(0); ii < memSize; ++ii) {
        if (min > valueVec[ii])
          min = valueVec[ii];
        if (max < valueVec[ii])
          max = valueVec[ii];
      }

      if (!((min > minVLimit) && (max < maxVLimit))) {
        VERBOSE_CHECK((min > minVLimit) && (max < maxVLimit));
        std::cout << "Site " << site << " pin index " << pinIndex << " min: " << min << " max: " << max << " minVLimit: "<< minVLimit <<" maxVLimit: " << maxVLimit << std::endl;
        if (enableVerbose) {
          std::ostringstream filename;
          FloatM1D ncsortedValueM1D(sortedValueM1D);  // need non const version
          filename << "/opt/ltx/testers/" << SYS.GetTesterName() << "/log/WDSPHUTGetChannelRisingEdgeTimeM1D" << ".csv";
          DumpCapture(ncsortedValueM1D, ncsortedValueM1D, filename.str().c_str());
        }
      }

      midpoint = (max + min) / 2.0;
      highLimit = midpoint + hysteresisVal;
      lowLimit  = midpoint - hysteresisVal;
      currentLimit = highLimit;

      if ( isDebug() )
        std::cout << "GetChannelRisingEdgeTime  Site " << site << " pin index " << pinIndex
                  << " Vmin:" << min << " Vmax:" << max << " Vmid:" << midpoint
                  <<  " highLimit:" << highLimit << " lowLimit:" << lowLimit << std::endl;

      // Use a window to search thru the points to find rising / falling edges.
      // Mark where the first rising / falling edge is found.

      bool findRisingEdge(sampleRisingEdgeM[site]); // true is find rising edge, false find falling edge
      unsigned state(0);
      // for finding rising edge
      // state 0: initial state, looking for low
      // state 1: low found looking for rising edge.

      Window window(numSamplesToAverage);

      // 2nd pass find rising edges
      // If the desired edge is at the beginning of the waveform then won't see it.
      // Go 2x and mod the value of ii by memSize to get a repeating waveform.
       bool cacheLevel(false);
      unsigned numSamplesInWindow(0);
      for (unsigned idx(0); idx < memSize * 2; ++idx) {
        unsigned ii(std::fmod(idx, memSize));
        window.push(ii, valueVec[ii]);
        ++numSamplesInWindow;

        // Fill window with samples until full and can average
        if (numSamplesInWindow < numSamplesToAverage) {
          continue;
        }

        // For levels, false = average below midpoint.
        //             true  = average above midpoint.

        double average(window.average());
        bool newLevel(average > currentLimit);
        bool belowLowLimit(average < lowLimit);
        bool aboveHighLimit(average > highLimit);

        // Add hysteresis to remove dips from causing a change in level.
        // Now it has to dip below the hysteresis value or rise above hysteresis value
        // to change the level.

        if (newLevel) {
          currentLimit = lowLimit;
        }
        else {
          currentLimit = highLimit;
        }

        if (numSamplesInWindow == numSamplesToAverage)
          cacheLevel = newLevel;

#if 0
        std::cout << "ii:" << ii << " numSamplesInWindow:" << numSamplesInWindow
                  << " Val:" << valueVec[ii] << " Ave:" << average << " currentLimit:" << currentLimit
                  << " cacheLevel:" << cacheLevel << " newLevel:" << newLevel << std::endl;
#endif

        if (findRisingEdge) {
          switch (state) {
          case 0:
            // For initial state want a low.
            if ((cacheLevel == false) && belowLowLimit) {
              // at a low so increment state
              ++state;
            }
            else if ((newLevel == false) && belowLowLimit) {
              cacheLevel = newLevel;
              ++state;
            }
            break;
          case 1:
            // Found low now find high point.
            if (newLevel == true) {
              // Found Rising Edge so create an entry in the map.
              if (mapFreqToChanToTimeArr.find(freqNum) == mapFreqToChanToTimeArr.end()) {
                MapChannelToTimeArr mapChannelToTimeArr;
                std::vector<double> times;
                times.resize(numExecutions);
                times[executionNumber] = timeVec[ii];
                mapChannelToTimeArr[channel] = times;
                mapFreqToChanToTimeArr[freqNum] = mapChannelToTimeArr;
              }
              else {
                MapChannelToTimeArr &mapChannelToTimeArr = mapFreqToChanToTimeArr[freqNum];
                if (mapChannelToTimeArr.find(channel) == mapChannelToTimeArr.end()) {
                  std::vector<double> times;
                  times.resize(numExecutions);
                  times[executionNumber] = timeVec[ii];
                  mapChannelToTimeArr[channel] = times;
                }
                else {
                  std::vector<double> &times = mapChannelToTimeArr[channel];
                  times[executionNumber] = timeVec[ii];
                }
              }

              cacheLevel = newLevel;
              ++state;

              std::cout << "freqNum " << freqNum << " converterRate " << converterRate << " decimation " << decimation << " slot " << slot << " channel " << s_chan << " execution " << executionNumber
                        << " numExecutionAttempts " << numExecutionAttempts << " Rising Edge time " << timeVec[ii]  << " value " << valueVec[ii] << " index " << ii << std::endl;
            }
            break;
          default:
            break;
          };
        }
        else {
          switch (state) {
          case 0:
            // For initial state want a high.
            if ((cacheLevel == true) && aboveHighLimit) {
              // at a high so increment state
              ++state;
            }
            else if ((newLevel == true) && aboveHighLimit) {
              cacheLevel = newLevel;
              ++state;
            }
            break;
          case 1:
            // Found high now find low point.
            if (newLevel == false) {
              // Found falling Edge so create an entry in the map.
              if (mapFreqToChanToTimeArr.find(freqNum) == mapFreqToChanToTimeArr.end()) {
                MapChannelToTimeArr mapChannelToTimeArr;
                std::vector<double> times;
                times.resize(numExecutions);
                times[executionNumber] = timeVec[ii];
                mapChannelToTimeArr[channel] = times;
                mapFreqToChanToTimeArr[freqNum] = mapChannelToTimeArr;
              }
              else {
                MapChannelToTimeArr &mapChannelToTimeArr = mapFreqToChanToTimeArr[freqNum];
                if (mapChannelToTimeArr.find(channel) == mapChannelToTimeArr.end()) {
                  std::vector<double> times;
                  times.resize(numExecutions);
                  times[executionNumber] = timeVec[ii];
                  mapChannelToTimeArr[channel] = times;
                }
                else {
                  std::vector<double> &times = mapChannelToTimeArr[channel];
                  times[executionNumber] = timeVec[ii];
                }
              }
              cacheLevel = newLevel;
              ++state;

              std::cout << "freqNum " << freqNum << " converterRate " << converterRate << " decimation " << decimation << " slot " << slot << " channel " << s_chan << " execution " << executionNumber
                        << " numExecutionAttempts " << numExecutionAttempts << " Falling Edge time " << timeVec[ii]  << " value " << valueVec[ii] << " index " << ii << std::endl;
            }
            break;
          default:
            break;
          };
        }

       if (state > 1)
          break;  // break from for loop
      }

      // make sure we got to state 1
      if (state != 2) {
        result = false;
        std::cout << "GetChannelRisingEdgeTime did not find Rising Edge, state: " << state << std::endl;
      }
    }
    return result;
  }

  //----------------------------------------------------------------------------
  // map to hold Arr of RisingEdge times for each channel.
  //                chanNum, Arr of SampleNum
  typedef std::map<unsigned, std::vector<unsigned>> MapChannelToSampleNumArr;

  //                freqNum, MapChannelToSampleNumArr
  typedef std::map<unsigned, MapChannelToSampleNumArr> MapFreqToChanToSampleNumArr;
  //----------------------------------------------------------------------------
  void GetChannelRisingEdgeSampleNum(const int pinIndex, const FloatM2D &dataActM2D, unsigned numSamples,
                                     MapFreqToChanToSampleNumArr &mapFreqToChanToSampleNumArr, BoolM1D &sampleRisingEdgeM1D, double converterRate,
                                     const int numPins, const unsigned numExecutions, const unsigned executionNumber, const unsigned freqNum)
  {
    // pinIndex is passed in to index dataActM2D
    // dataActM2D has the sampled waveform data but we don't know where in the waveform
    // Find edges in 2 passes for each pin.
    // The first pass find the min and max of the data and calculate the midpoint.
    // The second pass is compare data to midpoint.
    // If the sample is below the midpoint then mark the
    // sample as 0.  If the sample is above the midpoint then mark the sample as 1.
    // When the sample switches from 0 to 1 that is the rising edge.
    // When the sample switches from 1 to 0 that is the falling edge.
    // Put the sample count where the sample switches from fall to rise in the mapChannelToTimeArr

    IMPORT_UT_CONTEXT(); // to use CHECK

    static const unsigned numHysteresisBits(32);
    static const double hysteresisVal(numHysteresisBits * SEG1::SAIL::DIG_MEMDAT_VAL_LSB);
    static const double minVLimit(-1.118); // From WDSP_DCV_Verify_Descriptin.docx
    static const double maxVLimit(1.118); // From WDSP_DCV_Verify_Descriptin.docx

    const BoolM sampleRisingEdgeM(sampleRisingEdgeM1D[pinIndex]);
    const FloatM1D dataActM1D(dataActM2D[pinIndex]);

    for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
      SITE site(sItr.GetValue());
      unsigned channel(((site - 1) * numPins) + (pinIndex + 1));
      double *ptr_start, *ptr_stop;
      auto tmpRef(dataActM1D[site]);
      tmpRef.GetPointers(ptr_start, ptr_stop);

      std::vector<double> valueVec;

      for (; ptr_start != ptr_stop; ++ptr_start) {
        valueVec.push_back(*ptr_start);
      }

      double min(DBL_MAX), max(-DBL_MAX), midpoint(0), highLimit(0), lowLimit(0), currentLimit(0);
      unsigned memSize(valueVec.size());

      for (unsigned ii(0); ii < memSize; ++ii) {
        if (min > valueVec[ii])
          min = valueVec[ii];
        if (max < valueVec[ii])
          max = valueVec[ii];
      }

      bool dumpedCapture(false);
      if (enableVerbose) {
        std::ostringstream filename;
        FloatM1D ncDataM1D(dataActM1D);  // need non const version
        filename << "/tmp/WDSPHUTGetChannelRisingEdgeSampleNumM1D_"
                 << converterRate << "_Site_"<< site << "_" << pinIndex << "_" << executionNumber << ".csv";
        DumpCapture(ncDataM1D, ncDataM1D, filename.str().c_str());
        dumpedCapture = true;
      }

      if (!((min > minVLimit) && (max < maxVLimit))) {
        VERBOSE_CHECK((min > minVLimit) && (max < maxVLimit));
        std::cout << "Site " << site << " pin index " << pinIndex << " min: " << min << " max: " << max << " minVLimit: "<< minVLimit <<" maxVLimit: " << maxVLimit << std::endl;
        if (enableVerbose && !dumpedCapture) {
          std::ostringstream filename;
          FloatM1D ncDataM1D(dataActM1D);  // need non const version
          filename << "/opt/ltx/testers/" << SYS.GetTesterName() << "/log/WDSPHUTGetChannelRisingEdgeSampleNumM1D_" << site
                   << "_" << pinIndex << "_" << executionNumber << ".csv";
          DumpCapture(ncDataM1D, ncDataM1D, filename.str().c_str());
        }
      }

      midpoint = (max + min) / 2.0;
      highLimit = midpoint + hysteresisVal;
      lowLimit  = midpoint - hysteresisVal;
      currentLimit = highLimit;

      std::cout << "GetChannelRisingEdgeSampleNum  Site " << site << " pin index " << pinIndex
                << " Vmin:" << min << " Vmax:" << max << " Vmid:" << midpoint
                <<  " highLimit:" << highLimit << " lowLimit:" << lowLimit << std::endl;

      bool findRisingEdge(sampleRisingEdgeM[site]); // true is find rising edge, false find falling edge
      unsigned state(0);
      // for finding rising edge
      // state 0: initial state, looking for low
      // state 1: low found looking for rising edge.

      // 2nd pass find rising edges
      bool cacheLevel(false);
      for (unsigned ii(0); ii < memSize; ++ii) {

        // For levels, false = average below midpoint.
        //             true  = average above midpoint.

        double value(valueVec[ii]);
        bool newLevel(value > currentLimit);

        // Add hysteresis to remove dips from causing a change in level.
        // Now it has to dip below the hysteresis value or rise above hysteresis value
        // to change the level.

        if (newLevel) {
          currentLimit = lowLimit;
        }
        else {
          currentLimit = highLimit;
        }

        // set cacheLevel 1 time
        if (ii == 0) {
          cacheLevel = newLevel;
        }

#if 0
        std::cout << "ii:" << ii <<
                   " value:" << value << " currentLimit:" << currentLimit
                  << " cacheLevel:" << cacheLevel << " newLevel:" << newLevel << std::endl;
#endif

        if (findRisingEdge) {
          switch (state) {
          case 0:
            // For initial state want a low.
            if (cacheLevel == false) {
              // at a low so increment state
              ++state;
            }
            else if (newLevel == false) {
              cacheLevel = newLevel;
              ++state;
            }
            break;
          case 1:
            // Found low now find high point.
            if (newLevel == true) {
              // Found Rising Edge so create an entry in the map.
              if (mapFreqToChanToSampleNumArr.find(freqNum) == mapFreqToChanToSampleNumArr.end()) {
                MapChannelToSampleNumArr mapChannelToSampleNumArr;
                std::vector<unsigned> sampleNums;
                sampleNums.resize(numExecutions);
                sampleNums[executionNumber] = ii;
                mapChannelToSampleNumArr[channel] = sampleNums;
                mapFreqToChanToSampleNumArr[freqNum] = mapChannelToSampleNumArr;
              }
              else {
                MapChannelToSampleNumArr &mapChannelToSampleNumArr = mapFreqToChanToSampleNumArr[freqNum];
                if (mapChannelToSampleNumArr.find(channel) == mapChannelToSampleNumArr.end()) {
                  std::vector<unsigned> sampleNums;
                  sampleNums.resize(numExecutions);
                  sampleNums[executionNumber] = ii;
                  mapChannelToSampleNumArr[channel] = sampleNums;
                }
                else {
                  std::vector<unsigned> &sampleNums = mapChannelToSampleNumArr[channel];
                  sampleNums[executionNumber] = ii;
                }
              }

              cacheLevel = newLevel;
              ++state;

              std::cout << "converterRate " << converterRate << " channel " << channel << " execution " << executionNumber
                        << " Rising Edge found at sample " << ii << std::endl;
            }
            break;
          default:
            break;
          };
        }
        else {
          switch (state) {
          case 0:
            // For initial state want a high.
            if (cacheLevel == true) {
              // at a high so increment state
              ++state;
            }
            else if (newLevel == true) {
              cacheLevel = newLevel;
              ++state;
            }
            break;
          case 1:
            // Found high now find low point.
            if (newLevel == false) {
              // Found Falling Edge so create an entry in the map.
              if (mapFreqToChanToSampleNumArr.find(freqNum) == mapFreqToChanToSampleNumArr.end()) {
                MapChannelToSampleNumArr mapChannelToSampleNumArr;
                std::vector<unsigned> sampleNums;
                sampleNums.resize(numExecutions);
                sampleNums[executionNumber] = ii;
                mapChannelToSampleNumArr[channel] = sampleNums;
                mapFreqToChanToSampleNumArr[freqNum] = mapChannelToSampleNumArr;
              }
              else {
                MapChannelToSampleNumArr &mapChannelToSampleNumArr = mapFreqToChanToSampleNumArr[freqNum];
                if (mapChannelToSampleNumArr.find(channel) == mapChannelToSampleNumArr.end()) {
                  std::vector<unsigned> sampleNums;
                  sampleNums.resize(numExecutions);
                  sampleNums[executionNumber] = ii;
                  mapChannelToSampleNumArr[channel] = sampleNums;
                }
                else {
                  std::vector<unsigned> &sampleNums = mapChannelToSampleNumArr[channel];
                  sampleNums[executionNumber] = ii;
                }
              }

              cacheLevel = newLevel;
              ++state;

              std::cout << "converterRate " << converterRate << " channel " << channel << " execution " << executionNumber
                        << " Falling Edge found at sample " << ii << std::endl;
            }
            break;
          default:
            break;
          };
        }

        if (state > 1)
          break;  // break from for loop
      }

      // make sure we got to state 1
      if (state != 2) {
        VERBOSE_CHECK_EQUAL(2, state);
        std::cout << "GetChannelRisingEdgeSampleNum did not find Risinge Edge, state: " << state << std::endl;
      }
    }
  }

  //----------------------------------------------------------------------------
  // overrange can be forced in the ADC during a capture operation.
  // Need to start a capture to see the overrange flag be set.
  //----------------------------------------------------------------------------
  void  ForceAndCheckOverrange(const PinML &pins, Core::HWContext &hwc)
  {
    IMPORT_UT_CONTEXT(); // to use CHECK

    int numPins(pins.GetNumPins());
    int fastDetectOutput(0);
    int fastDetectWrite(0);

    Core::Register& reg(hwc.getRegister());
    const utl_IPinML ipins = UTL_GetInternalPinML(pins);
    Core::Resource pinRsrc(ipins.GetFilteredTesterBusResource());

    // Setup Waveform to start a capture
    StringS waveNameS("ForceOverrange");
    unsigned captureSize(0x10000);
    UTL_COMPLEX_OR_REAL complexOrReal(UTL_REAL);
    FloatM sampleRateM(WDSP_DIG_SAMPLE_RATE_DEF);
    UnsignedM decimationRatioM(1);
    unsigned utpAverages(1);
    UnsignedM utpAveragesM(utpAverages);
    UnsignedM loopCountM(1);
    DefineWaveform defineWaveform (waveNameS, pins, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);

    // Force overrange
    subTestHeader("Test that overrange is set");
    for (Core::RsrcItemIter rItr(pinRsrc); !rItr.atEnd(); ++rItr) // iterate per channel
    {
      int slot = rItr.getSlotId();
      std::string adcRsrcName, adcRegbusName;
      WDSPConfigSupport::getAdcRsrcStrFromRelId(rItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
      Core::Resource adcRsrc(adcRsrcName);
      reg.setResource(adcRsrc);
      fastDetectOutput = (reg.read(FAST_DETECT_CONTROL_LOCAL));  // store for read/modify-write
      fastDetectWrite = (0xC | fastDetectOutput);
      reg.write(FAST_DETECT_CONTROL_LOCAL, fastDetectWrite);
    }

    // start a capture
    // Prepare
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pins, StringM1D(numPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pins, 2));

    // Start, Wait, and Stop
    delayMgr->WaitForSystem();
    BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pins, 1));
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pins, actWaitValM1D));
    VERBOSE_CHECK(checkEqual(pins, expWaitValM1D, actWaitValM1D)); // should not timeout
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pins, UTL_GENERIC_STRUCT()));

    // Check that overrange is set
    BoolM1D valueM1D(numPins);
    BoolM1D simValueM1D(numPins, true);
    VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_OVERRANGE_FLAG, pins, valueM1D, simValueM1D));
    VERBOSE_CHECK(checkEqual(pins, true, valueM1D));

    subTestHeader("Test that overrange is clear");
    for (Core::RsrcItemIter rItr(pinRsrc); !rItr.atEnd(); ++rItr) // iterate per channel
    {
      // turn off the force overrange
      int slot = rItr.getSlotId();
      std::string adcRsrcName, adcRegbusName;
      WDSPConfigSupport::getAdcRsrcStrFromRelId(rItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
      Core::Resource adcRsrc(adcRsrcName);
      reg.setResource(adcRsrc);
      fastDetectWrite = (fastDetectOutput);
      reg.write(FAST_DETECT_CONTROL_LOCAL, fastDetectWrite);
    }

    // Write INITIALIZE to turn off overrange
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pins, 1));

    // Check that overrange is cleared
    simValueM1D = false;
    VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_OVERRANGE_FLAG, pins, valueM1D, simValueM1D));
    VERBOSE_CHECK(checkEqual(pins, false, valueM1D));
  }

  //----------------------------------------------------------------------------
  class stop_watch {
    struct timeval endTime;
    struct timeval curTime;
  public:
    stop_watch(int32_t time_ms)
    {
      int const ONE_SECOND(1000);
      struct timeval diff;
      gettimeofday(&curTime, NULL);
      int32_t seconds = time_ms/ONE_SECOND;
      int32_t u_seconds = ONE_SECOND*(time_ms - seconds*ONE_SECOND);

      diff.tv_sec = seconds;
      diff.tv_usec = u_seconds;
      timeradd(&curTime, &diff, &endTime);
    }
    bool done()
    {
      bool done(false);
      struct timeval curTime;
      gettimeofday(&curTime, NULL);
      if (timercmp(&curTime, &endTime, >=) != 0)
        done = true;
      return done;
    }
  };

  //----------------------------------------------------------------------------
  struct InitializePrepareTestStruct
  {
    bool       Real;
    UnsignedS  Decimation;
    FloatS     ConverterRate;
    UnsignedS  UtpAverages;
    UnsignedS  LoopCount;

    // Constructor
    InitializePrepareTestStruct(BoolS Real,
                                UnsignedS Decimation,
                                FloatS ConverterRate,
                                UnsignedS UtpAverages,
                                UnsignedS LoopCount) :
      Real(Real),
      Decimation(Decimation),
      ConverterRate(ConverterRate),
      UtpAverages(UtpAverages),
      LoopCount(LoopCount)
    {}
  };

  //----------------------------------------------------------------------------
  struct BlockDecimationTestStruct
  {
    unsigned Decimation;
    double NumStepsPerPeriod;
    unsigned NumSamplesToAverage;
    unsigned NumPeriodsBetweenEdgesToTest;

    // Constructor
    BlockDecimationTestStruct(unsigned Decimation,
                              double NumStepsPerPeriod,
                              unsigned NumSamplesToAverage,
                              unsigned NumPeriodsBetweenEdgesToTest) :
      Decimation(Decimation),
      NumStepsPerPeriod(NumStepsPerPeriod),
      NumSamplesToAverage(NumSamplesToAverage),
      NumPeriodsBetweenEdgesToTest(NumPeriodsBetweenEdgesToTest)
    {}
  };

  //----------------------------------------------------------------------------
  struct NCOTestStruct
  {
    unsigned Decimation;
    double ConverterRate;
    double NcoFreq;
    unsigned NumStepsPerPeriod;
    uint64_t NcoFtw;

    // Constructor
    NCOTestStruct(unsigned Decimation,
        double ConverterRate,
        double NcoFreq,
        unsigned NumStepsPerPeriod,
        uint64_t NcoFtw) :
      Decimation(Decimation),
      ConverterRate(ConverterRate),
      NcoFreq(NcoFreq),
      NumStepsPerPeriod(NumStepsPerPeriod),
      NcoFtw(NcoFtw)
    {}
  };

  //----------------------------------------------------------------------------
  struct NcoNyquistTestStruct
  {
    unsigned Harmonic;
    double CarrierFreq;
    double IData;
    double QData;
    double ExpdBFS;  // expected dB Full Scale.

    // constructor
    NcoNyquistTestStruct(unsigned Harmonic,
                         double CarrierFreq,
                         double IData,
                         double QData,
                         double ExpdBFS) :
      Harmonic(Harmonic),
      CarrierFreq(CarrierFreq),
      IData(IData),
      QData(QData),
      ExpdBFS(ExpdBFS)
    {}
  };

 //----------------------------------------------------------------------------
  struct NcoNyquistTestResultStruct
  {
    unsigned Harmonic;
    double IData;
    double QData;
    double ExpdBFS; // expected dB Full Scale.
    double ActdBFS; // actual dB Full Scale.
    double DeltaPhase;

    // constructor
    NcoNyquistTestResultStruct(unsigned Harmonic,
                               double IData,
                               double QData,
                               double ExpdBFS,
                               double ActdBFS,
                               double DeltaPhase) :
      Harmonic(Harmonic),
      IData(IData),
      QData(QData),
      ExpdBFS(ExpdBFS),
      ActdBFS(ActdBFS),
      DeltaPhase(DeltaPhase)
    {}
  };

  //----------------------------------------------------------------------------
  typedef std::vector<NcoNyquistTestStruct> NcoNyquistTestStructArray;
  struct NcoNyquistConverterRateStruct
  {
    double ConverterRate;
    unsigned Samples;
    NcoNyquistTestStructArray & NcoNyquistTestStructArr;

    // constructor
    NcoNyquistConverterRateStruct(double ConverterRate,
                                  unsigned Samples,
                                  NcoNyquistTestStructArray & NcoNyquistTestStructArr) :
      ConverterRate(ConverterRate),
      Samples(Samples),
      NcoNyquistTestStructArr(NcoNyquistTestStructArr)
    {}
  };

  //----------------------------------------------------------------------------
  struct FirTestStruct
  {
    unsigned CoefficientSet;
    double Harmonic_1_Expect;
    double Harmonic_3_Expect;
    double Harmonic_5_Expect;
  };

  //----------------------------------------------------------------------------
  // The following coefficient sets come from "Sprint 8: UT definition from Ben Brown and Peter Ho"
  // http://pdeng.ltx.com/projects/swordfish/phase3-design/System/Sprint_Notes/Sprint8_UT_Ben_Peter.docx
  // Timestamped 2019-09-11 14:52:09.

  const int firCoeffSet1[48] = {0x7fff, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0  };

  const int firCoeffSet2[] = {0x7,0xA,0xFFFB,0xFFE2,0xFFE8,0x22,0x53,0x1C,
    0xFF8D,0xFF59,0x13,0x11E,0x100,0xFF45,0xFDBE,0xFEE0,
    0x253,0x40B,0x74,0xF9E9,0xF8AA,0x349,0x1682,0x25D8,
    0x25D8,0x1682,0x349,0xF8AA,0xF9E9,0x74,0x40B,0x253,
    0xFEE0,0xFDBE,0xFF45,0x100,0x11E,0x13,0xFF59,0xFF8D,
    0x1C,0x53,0x22,0xFFE8,0xFFE2,0xFFFB,0xA,0x7 };

  const int firCoeffSet3[] = {0xFFFF,0xFFF9,0xFFEE,0xFFE3,0xFFDF,0xFFEB,0xD,0x43,
    0x82,0xAF,0xAC,0x5D,0xFFBB,0xFEDC,0xFDFB,0xFD71,
    0xFD9E,0xFED1,0x128,0x47E,0x866,0xC3D,0xF52,0x1108,
    0x1108,0xF52,0xC3D,0x866,0x47E,0x128,0xFED1,0xFD9E,
    0xFD71,0xFDFB,0xFEDC,0xFFBB,0x5D,0xAC,0xAF,0x82,
    0x43,0xD,0xFFEB,0xFFDF,0xFFE3,0xFFEE,0xFFF9,0xFFFF };

  const int firCoeffSet4[] = {0xC,0x14,0x1E,0x2C,0x3D,0x51,0x69,0x84,
    0xA2,0xC4,0xE9,0x110,0x139,0x163,0x18D,0x1B6,
    0x1DE,0x204,0x226,0x244,0x25D,0x270,0x27D,0x284,
    0x284,0x27D,0x270,0x25D,0x244,0x226,0x204,0x1DE,
    0x1B6,0x18D,0x163,0x139,0x110,0xE9,0xC4,0xA2,
    0x84,0x69,0x51,0x3D,0x2C,0x1E,0x14,0xC };

  // This set of coefficients is for about 15% input amplitude reduction
  const int firCoeffSet5[48] = {0x6CFF, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0  };

  const double intToDouble(const int &hexval) {
    double myval = 0.0;
    if ((hexval >> 15) & 0x1)
      myval = double(double(hexval - (1 << 16))/double(1 << 15));
    else
      myval = double(double(hexval)/double(1 << 15));
    //std::cout << "hexval = " << hexval << " myval = " << myval << std::endl;
    return myval;
  }

  //-------------------------------------------------------------------------------------------------
  // Get Ramp Negative Going Edge Sample Numbers
  //-------------------------------------------------------------------------------------------------
  bool GetRampNegativeGoingEdgeSampleNumbers(const FloatM1D &dataM1D, IntM1D &edgeSamplesM1D)
  {
    bool status(true);
    unsigned max_edges(edgeSamplesM1D.GetSize());

    // Walk through the samples and find the sample number with large negative value change.
    int dataSize(dataM1D.GetSize());
    for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
      SITE site(sItr.GetValue());
      int edgeIdx(0);
      for(int dataIdx(1); dataIdx<dataSize; ++dataIdx) {
        double delta(dataM1D[site][dataIdx] - dataM1D[site][dataIdx -1]);
        if(delta < -0.5) {
          if (edgeIdx < max_edges) {
            if ( isDebug() )
              std::cout << "GetRampNegativeGoingEdgeSampleNumbers edge at site " << site
                        << " edgeIdx " << edgeIdx
                        << " dataIdx " << dataIdx
                        << " good" << std::endl;
            edgeSamplesM1D[site][edgeIdx++] = dataIdx;
          }
          else {
            std::cout << "GetRampNegativeGoingEdgeSampleNumbers edge at site " << site
                      << " edgeIdx " << edgeIdx
                      << " dataIdx " << dataIdx
                      << " bad" << std::endl;
            edgeIdx++;
            status = false; // Unexpected edge found
          }
        }
      }
    }
    return status;
  }

  //----------------------------------------------------------------------------
  // class SailboatRampGenerator
  //----------------------------------------------------------------------------
  class SailboatRampGenerator
  {
  private:
    Core::HWContext &hwc;

  public:
    SailboatRampGenerator(Core::HWContext &hwc) : hwc(hwc)
    {
      Core::Resource rsrc(hwc.getResource());
      Core::Register &reg(hwc.getRegister());
      for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
        reg.setResource(*segItr);

        // SAMPLES_PER_CLK
        // Number of consecutive-in-time ramp samples each period of the datapath clock
        // This field is ignored and will always generate 8 samples per clock
        unsigned SAMPLES_PER_CLK(0x8 << DIG_TEST_RAMP_GEN_SAMPLES_PER_CLK_OFFSET); // 8 -> the largest possible period
        SAMPLES_PER_CLK |= DIG_TEST_RAMP_GEN_SAMPLES_PER_CLK_WE;

        // INCREMENT
        // Increment value for successive samples of the test ramp.
        // This is an unsigned, positive value in the range 0 (flatline) to 15
        unsigned INCREMENT(1 << DIG_TEST_RAMP_GEN_INCREMENT_OFFSET); // 1 -> smallest possible slope -> the largest possible period
        INCREMENT |= DIG_TEST_RAMP_GEN_INCREMENT_WE;

        reg.write(DIG_TEST_RAMP_GEN, SAMPLES_PER_CLK | INCREMENT);

        // TEST_RAMP
        // When this bit is written, the ramp generator will start at its maximum negative value
        // and count until it reaches it's maximum positive value, and then repeat that ramp indefinitely.
        reg.write(DIG_CONTROL, DIG_CONTROL_TEST_RAMP_EN_WE | DIG_CONTROL_TEST_RAMP_EN);
      }
    }

    ~SailboatRampGenerator()
    {
      Core::Resource rsrc(hwc.getResource());
      Core::Register &reg(hwc.getRegister());
      for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
        reg.setResource(*segItr);

        // Stop the ramp generator
        reg.write(DIG_CONTROL, DIG_CONTROL_TEST_RAMP_EN_WE);
      }
    };
  };

  //----------------------------------------------------------------------------
  // class AdcTestModeRamp
  //----------------------------------------------------------------------------
  class AdcTestModeRamp
  {
  private:
    Core::HWContext &hwc;

  public:
    AdcTestModeRamp(Core::HWContext &hwc) : hwc(hwc)
    {
      IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
      VERBOSE_CHECK_EQUAL(true, WDSPADCSupport::reference().SetAdcTestMode(hwc, WDSPADCSupport::Ramp));
    }

    ~AdcTestModeRamp()
    {
      IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
      VERBOSE_CHECK_EQUAL(true, WDSPADCSupport::reference().SetAdcTestMode(hwc, WDSPADCSupport::Off));
    }
  };

  bool isZero(const FloatM1D &dataActM1D, const unsigned numSamplesToCheck, const double &tolerance)
  {
    unsigned dataSize(dataActM1D.GetSize());
    if (numSamplesToCheck > dataSize) {
      std::cout << "Error in isZero() - numSamplesToCheck must be less than dataActM1D\n";
      return false;
    }

    bool result(true);
    for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
      SITE site(sItr.GetValue());
      for (int dataIdx(0); dataIdx < numSamplesToCheck; ++dataIdx) {
        double val(dataActM1D[site][dataIdx]);
        if((val <= (0 + tolerance)) && (val >= (0 - tolerance)))
          continue;
        std::cout << "In isZero() site " << site << " Sample " << dataIdx << " is " << val << " Expected 0\n";
        result =  false;
      }
    }
    return result;
  }

  //----------------------------------------------------------------------------
  bool isFullScale(const FloatM1D &dataActM1D, const unsigned numSamplesToCheck, const double fullScaleVal, const double &tolerance)
  {
    unsigned dataSize(dataActM1D.GetSize());
    if (numSamplesToCheck > dataSize) {
      std::cout << "Error in isFullScale() - numSamplesToCheck must be less than dataActM1D\n";
      return false;
    }

    for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
      SITE site(sItr.GetValue());
      for (int dataIdx(0); dataIdx < numSamplesToCheck; ++dataIdx) {
        double val(dataActM1D[site][dataIdx]);
        if((val <= (fullScaleVal + tolerance)) && (val >= (fullScaleVal - tolerance)))
          continue;
        std::cout << "isFullScale() site " << site << " Sample " << dataIdx << " is " << std::setprecision(12) << val << " Expected +FS(" << fullScaleVal <<"V) tolerance: " << tolerance << "\n";
        return false;
      }
    }
    return true;
  }

  //----------------------------------------------------------------------------
  bool isRamp(const FloatM1D &dataActM1D, const unsigned numSamplesToCheck, const double &expectedRampStep,
              const unsigned &expMinStep, const unsigned &expMaxStep, const unsigned &expAveStep,
              const double &minConverterVal, const double &maxConverterVal, const double &tolerance, bool posRamp)
  {
    IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
    double roundUp(tolerance);
    unsigned dataSize(dataActM1D.GetSize());
    if (numSamplesToCheck > dataSize) {
      std::cout << "Error in isRamp() - numSamplesToCheck must be less than dataActM1D\n";
      return false;
    }

    for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
      SITE site(sItr.GetValue());
      double accumulatedVal(0.0);
      double measuredRampStep(0.0);
      double lastDiff(0.0);  // keep track of last diff to subtract if odd number of samples captured.
      unsigned actMinStep(0xFFFFFFFF);
      unsigned actMaxStep(0);
      unsigned samplesToCount(0);
      unsigned state(0);

      // Only count samples for 1 ramp from after min value to before max value.
      // Want to stop before wrap around due to complexity of what min/max values are
      // for the inverted channels (ch2 & ch4).

      for (int dataIdx(1); dataIdx < numSamplesToCheck; ++dataIdx) {
        double val0(dataActM1D[site][dataIdx-1]);
        double val1(dataActM1D[site][dataIdx]);
        if (posRamp) {
          // Skip samples until we get to transition edge (top of ramp to bottom of ramp).
          if ((val0 > 0) && (val1 < 0) && (state == 0)) {
            state = 1;
            continue;
          }
          // Skip the bottom measurement
          if (state == 1) {
            state = 2;
            continue;
          }
          // Accumulate samples until top of the ramp.
          if ((val0 > minConverterVal) && (state == 2)) {
            if ((val0 > 0) && (val1 < 0)) {
              state = 3;
              break;
            }
            samplesToCount++;
            double diffVal(val1 - val0);
            accumulatedVal += diffVal;

            double diffStepDouble((diffVal/DIG_MEMDAT_VAL_LSB));
            unsigned diffStep(diffStepDouble + roundUp);
#if 0
            std::cout  << "posRamp val1:" << std::setprecision(12) << val1
                       << " val0:" << std::setprecision(12) << val0
                       << " diffVal:" << std::setprecision(12) << diffVal
                       << " LSB:" << std::setprecision(12) << DIG_MEMDAT_VAL_LSB
                       << " diffStepDouble:" <<std::setprecision(12) << std::fixed << diffStepDouble
                       << " diffStep:" << diffStep
                       << std::endl;
#endif

            if (diffStep < actMinStep)
              actMinStep = diffStep;
            if (diffStep > actMaxStep)
              actMaxStep = diffStep;

            lastDiff = diffVal;
          }
        }
        else { // negRamp
         // Skip samples until we get to transition edge (bottom for ramp to top of ramp).
          if ((val0 < 0) && (val1 > 0) && (state == 0)) {
            state = 1;
            continue;
          }
          // Skip the bottom measurement
          if (state == 1) {
            state = 2;
            continue;
          }
          // Accumulate samples until bottom of the ramp.
          if ((val0 < maxConverterVal) && (state == 2)) {
            if ((val0 < 0) && (val1 > 0)) {
              state = 3;
              break;
            }
            samplesToCount++;
            double diffVal(val0 - val1);
            accumulatedVal += diffVal;

            double diffStepDouble((diffVal/DIG_MEMDAT_VAL_LSB));
            unsigned diffStep(diffStepDouble + roundUp);
#if 0
            std::cout  << "negRamp val1:" << std::setprecision(12) << val1
                       << " val0:" << std::setprecision(12) << val0
                       << " diffVal:" << std::setprecision(12) << diffVal
                       << " LSB:" << std::setprecision(12) << DIG_MEMDAT_VAL_LSB
                       << " diffStepDouble:" <<std::setprecision(12) << std::fixed << diffStepDouble
                       << " diffStep:" << diffStep
                       << std::endl;
#endif

            if (diffStep < actMinStep)
              actMinStep = diffStep;
            if (diffStep > actMaxStep)
              actMaxStep = diffStep;

            lastDiff = diffVal;
          }
        }
      }

      // When min != max subtract 1 sample and
      // reduce accumulatedVal by last diff.
      // this is so we have the same number of min and max samples.

      if ((samplesToCount % 2) && (actMinStep != actMaxStep)) { // odd number of samples
        accumulatedVal -= lastDiff;
        samplesToCount--;
      }

      measuredRampStep = accumulatedVal / samplesToCount;
      unsigned actAveStep((measuredRampStep / DIG_MEMDAT_VAL_LSB) + roundUp);

      // Didn't try to simulate different min/max values.
      if (!isSimMode) {
        if (expMinStep != actMinStep) {
          std::cout << "isRamp expMinStep:" << expMinStep << " actMinStep:" << actMinStep << std::endl;
          VERBOSE_CHECK_EQUAL(expMinStep, actMinStep);
        }
        if (expMaxStep != actMaxStep) {
          std::cout << "isRamp expMaxStep:" << expMaxStep << " actMaxStep:" << actMaxStep << std::endl;
          VERBOSE_CHECK_EQUAL(expMaxStep, actMaxStep);
        }
        if (expAveStep != actAveStep) {
          std::cout << "isRamp expAveStep:" << expAveStep << " actAveStep:" << actAveStep << std::endl;
          VERBOSE_CHECK_EQUAL(expAveStep, actAveStep);
        }
      }
      std::cout << "measuredRampStep:" << measuredRampStep << " accumulatedVal:" << accumulatedVal << " samplesToCount:" << samplesToCount << " expectedRampStep:" << expectedRampStep << " tolerance:" << tolerance << std::endl;
      if ((measuredRampStep > (expectedRampStep+tolerance)) || (measuredRampStep < (expectedRampStep-tolerance))) {
        std::cout << "isRamp() site " << site << " is not a ramp pattern\n";
        return false;
      }
    }
    return true;
  }

  //----------------------------------------------------------------------------
  bool isComplexRampAndFS(const FloatM1D &dataActM1D, const unsigned numSamplesToCheck, const double &expectedRampStep,
                          unsigned expMinStep, unsigned expMaxStep, unsigned expAveStep, const double &minConverterVal,
                          const double &maxConverterVal, const double &tolerance, const double fullScaleVal,
                          bool isIDataRamp, bool posRamp)
  {
    IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

    double roundUp(tolerance);
    unsigned dataSize(dataActM1D.GetSize());
    if (numSamplesToCheck > dataSize) {
      std::cout << "Error in isComplexRampAndFS() - numSamplesToCheck must be less than dataActM1D\n";
      return false;
    }

    bool result(true);
    for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {

      SITE site(sItr.GetValue());

      // Separate the data to rampData and fullscaleData
      std::vector<double> rampData;
      std::vector<double> fsData;
      for (int dataIdx(0); dataIdx < numSamplesToCheck; ++dataIdx) {
        if (isIDataRamp) {
          if ((dataIdx % 2) == 0) { // iData
            rampData.push_back(dataActM1D[site][dataIdx]);
          }
          else { // qData
            fsData.push_back(dataActM1D[site][dataIdx]);
          }
        }
        else {
          if ((dataIdx % 2) == 0) { // iData
            fsData.push_back(dataActM1D[site][dataIdx]);
          }
          else { // qData
            rampData.push_back(dataActM1D[site][dataIdx]);
          }
        }
      }

      // Validate rampData
      double rampSize(rampData.size());
      double accumulatedVal(0.0);
      double measuredRampStep(0.0);
      double lastDiff(0.0);  // keep track of last diff to subtract if odd number of samples captured.
      unsigned actMinStep(0xFFFFFFFF);
      unsigned actMaxStep(0);
      unsigned samplesToCount(0);
      unsigned state(0);

      // Only count samples for 1 ramp from after min value to before max value.
      // Want to stop before wrap around due to complexity of what min/max values are
      // for the inverted channels (ch2 & ch4).

      for (int dataIdx(1); dataIdx < rampSize; ++dataIdx) {
        double val0(rampData[dataIdx-1]);
        double val1(rampData[dataIdx]);
        if (posRamp) {
          // Skip samples until we get to transition edge (top of ramp to bottom of ramp).
          if ((val0 > 0) && (val1 < 0) && (state == 0)) {
            state = 1;
            continue;
          }
          // Skip the bottom measurement
          if (state == 1) {
            state = 2;
            continue;
          }
          // Accumulate samples until top of the ramp.
          if ((val0 > minConverterVal) && (state == 2)) {
            if ((val0 > 0) && (val1 < 0)) {
              state = 3;
              break;
            }
            samplesToCount++;
            double diffVal(val1 - val0);
            accumulatedVal += diffVal;

            double diffStepDouble((diffVal/DIG_MEMDAT_VAL_LSB));
            unsigned diffStep(diffStepDouble + roundUp);
#if 0
            std::cout  << "posRamp val1:" << std::setprecision(12) << val1
                       << " val0:" << std::setprecision(12) << val0
                       << " diffVal:" << std::setprecision(12) << diffVal
                       << " LSB:" << std::setprecision(12) << DIG_MEMDAT_VAL_LSB
                       << " diffStepDouble:" <<std::setprecision(12) << std::fixed << diffStepDouble
                       << " diffStep:" << diffStep
                       << std::endl;
#endif

            if (diffStep < actMinStep)
              actMinStep = diffStep;
            if (diffStep > actMaxStep)
              actMaxStep = diffStep;

            lastDiff = diffVal;
          }
        }
        else { // negRamp
         // Skip samples until we get to transition edge (bottom for ramp to top of ramp).
          if ((val0 < 0) && (val1 > 0) && (state == 0)) {
            state = 1;
            continue;
          }
          // Skip the bottom measurement
          if (state == 1) {
            state = 2;
            continue;
          }
          // Accumulate samples until bottom of the ramp.
          if ((val0 < maxConverterVal) && (state == 2)) {
            if ((val0 < 0) && (val1 > 0)) {
              state = 3;
              break;
            }
            samplesToCount++;
            double diffVal(val0 - val1);
            accumulatedVal += diffVal;

            double diffStepDouble((diffVal/DIG_MEMDAT_VAL_LSB));
            unsigned diffStep(diffStepDouble + roundUp);
#if 0
            std::cout  << "negRamp val1:" << std::setprecision(12) << val1
                       << " val0:" << std::setprecision(12) << val0
                       << " diffVal:" << std::setprecision(12) << diffVal
                       << " LSB:" << std::setprecision(12) << DIG_MEMDAT_VAL_LSB
                       << " diffStepDouble:" <<std::setprecision(12) << std::fixed << diffStepDouble
                       << " diffStep:" << diffStep
                       << std::endl;
#endif

            if (diffStep < actMinStep)
              actMinStep = diffStep;
            if (diffStep > actMaxStep)
              actMaxStep = diffStep;

            lastDiff = diffVal;
          }
        }
      }

      // When min != max subtract 1 sample and
      // reduce accumulatedVal by last diff.
      // this is so we have the same number of min and max samples.

      if ((samplesToCount % 2) && (actMinStep != actMaxStep)) { // odd number of samples
        accumulatedVal -= lastDiff;
        samplesToCount--;
      }

      measuredRampStep = accumulatedVal / samplesToCount;
      unsigned actAveStep((measuredRampStep / DIG_MEMDAT_VAL_LSB) + roundUp);

      // Didn't try to simulate different min/max values.
      if (!isSimMode) {
        if (expMinStep != actMinStep) {
          std::cout << "isComplexRampAndFS expMinStep:" << expMinStep << " actMinStep:" << actMinStep << std::endl;
          VERBOSE_CHECK_EQUAL(expMinStep, actMinStep);
        }
        if (expMaxStep != actMaxStep) {
          std::cout << "isComplexRampAndFS expMaxStep:" << expMaxStep << " actMaxStep:" << actMaxStep << std::endl;
          VERBOSE_CHECK_EQUAL(expMaxStep, actMaxStep);
        }
        if (expAveStep != actAveStep) {
          std::cout << "isComplexRampAndFS expAveStep:" << expAveStep << " actAveStep:" << actAveStep << std::endl;
          VERBOSE_CHECK_EQUAL(expAveStep, actAveStep);
        }
      }
      std::cout << "measuredRampStep:" << measuredRampStep << " accumulatedVal:" << accumulatedVal << " samplesToCount:" << samplesToCount << " expectedRampStep:" << expectedRampStep << " tolerance:" << tolerance << std::endl;
      if ((measuredRampStep > (expectedRampStep+tolerance)) || (measuredRampStep < (expectedRampStep-tolerance))) {
        std::cout << "isComplexRampAndFS() site " << site << " is not a ramp pattern\n";
        return false;
      }

      // Validate fsData
      double fsSize(fsData.size());
      for (int dataIdx(0); dataIdx < fsSize; ++dataIdx) {
        if (result) {
          double val(fsData[dataIdx]);
          if((val <= (fullScaleVal + tolerance)) && (val >= (fullScaleVal - tolerance)))
            continue;
          std::cout << "isComplexRampAndFS() site " << site << " Sample " << dataIdx << " is " << val << " Expected FS(" << fullScaleVal <<"V)\n";
          result = false;
        }
      }
    }
    return result;
  }

  //------------------------------------------------------------------------------
  // Program TRIGGER_CONNECT
  //------------------------------------------------------------------------------
  typedef std::map<int, uint16_t> KayakValMap; // <slot, syncline value in kayak>
  typedef std::map<int, uint16_t> KayakTrgStartMap; // <slot, syncline/chan>
  typedef std::map<int, std::map<int, uint32_t>> EvMapValMap;  // <segment, map<chan, EVMAP val>>

  //------------------------------------------------------------------------------
  void validateTriggerConnect(PinML const &pinML, Core::Register &reg, IntM1D const &syncLineM1D, KayakValMap &kayakValMap, KayakTrgStartMap &kayakTrgStartMap, EvMapValMap &evMapValMap)
  {
    IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

    utl_IPinML iPins = UTL_GetInternalPinML (pinML);

    // For DMDx cannot check if EVMAP is written correctly in simulation.
    // EVMAP is a hydrant that isn't supported in sim.
    // Can only verify the last channel per segment was written correctly for DMDx and EVMAP.

    if (isDMDx()) {
      if (false == isSimMode) {
        // EVMAP is a hydrant and doesn't readback corectly for PTR value in simulation.
        // Check Cpin Register
        for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); ++piter) {
          const utl_PinSRec& pin = *piter;
          int slot(pin.GetBoardSlot());
          unsigned short chan(pin.GetBoardChannel());
          reg.setResource(pin.GetTesterBusResourceItem());

          // wirte EVMAP PTR value to get the correct channel data.
          int evmapPtrVal = (chan & 1) ? 1 : 4; // ch1 is PTR 1, ch2 is PTR 4
          unsigned evmapVal (EVMAP_PTR_WE | ((0 << EVMAP_OUT_OFFSET) & EVMAP_OUT) |  // WE and OUT
                             ((evmapPtrVal << EVMAP_PTR_OFFSET) & EVMAP_PTR));       // PTR
          reg.write(EVMAP, evmapVal);  // evsw slot link event #

          unsigned actEvmap(reg.read(EVMAP) & EVMAP_EV);
          unsigned expEvmap((evMapValMap[slot][chan]) & EVMAP_EV);
          CHECK_EQUAL(expEvmap, actEvmap);
          if (expEvmap != actEvmap) {
            std::cout << std::hex << "expEvmap 0x" << expEvmap << " actEvmap 0x" << actEvmap
                      << " slot " << slot << " chan " << chan << std::dec << std::endl;
          }
        }
      }
    }
    else {  // PAx
      // CHECK kayak registers for correct value
      Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
      for (Core::SlotRsrcIter i_slot(rsrc); !i_slot.atEnd(); ++i_slot) {
        // Core::HWContext::ResourcePusher push(hwc, *i_slot);
        Core::Resource brdRsrc(*i_slot);
        int slot(brdRsrc.getSlotId());
        Core::Instrument &instr(brdRsrc.getInstrument());
        reg.setRegisterBus(instr.getRegisterBusByName("Kayak")); // Set the Kayak register bus from the instrument

        unsigned actExtKayakVal(reg.read(TRG_EXT_RCV_Kayak) & TRG_EXT_RCV_Kayak_SEL);
        CHECK_EQUAL(kayakValMap[slot], actExtKayakVal);
        if (kayakValMap[slot] != actExtKayakVal) {
          std::cout << std::hex << "kayakVal 0x" << kayakValMap[slot] << " actExtKayakVal 0x" << actExtKayakVal << std::dec << std::endl;
        }
        unsigned actIntKayakVal(reg.read(TRG_INT_RCV_Kayak) & TRG_INT_RCV_Kayak_SEL);
        CHECK_EQUAL(kayakValMap[slot], actIntKayakVal);
        if (kayakValMap[slot] != actIntKayakVal) {
          std::cout << std::hex << "kayakVal 0x" << kayakValMap[slot] << " actIntKayakVal 0x" << actIntKayakVal << std::dec << std::endl;
        }
        unsigned actTrgStartSel(reg.read(TRG_START_SEL_Kayak));
        CHECK_EQUAL(kayakTrgStartMap[slot], actTrgStartSel);
        if (kayakTrgStartMap[slot] != actTrgStartSel) {
          std::cout << std::hex << "kayakTrgStart 0x" << kayakTrgStartMap[slot] << " actTrgStartSel 0x" << actTrgStartSel << std::dec << std::endl;
        }
      }
    } // end PAx

    // Check SAIL Register
    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); ++piter) {
      reg.setResource((*piter).GetTesterBusResourceItem());
      unsigned actDigSyncBus(reg.read(DIG_SYNC_BUS) & DIG_SYNC_BUS_START_ENABLE);
      unsigned expDigSyncBus(DIG_SYNC_BUS_START_ENABLE);
      CHECK_EQUAL(expDigSyncBus, actDigSyncBus);
      if (expDigSyncBus != actDigSyncBus) {
        std::cout << std::hex << "expDigSyncBus 0x" << expDigSyncBus << " actDigSyncBus 0x" << actDigSyncBus << std::dec << std::endl;
      }
    }
  }

  //------------------------------------------------------------------------------
  void validateTriggerDisconnect(PinML const &pinML, Core::Register &reg)
  {
    IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

    utl_IPinML iPins = UTL_GetInternalPinML (pinML);

    // For DMDx EVMAP is not written to clear the syncbus.
    // Only check PAx kayak registers

    if (false == isDMDx()) { // PAx
      // CHECK kayak registers for correct value    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
      Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
      for (Core::SlotRsrcIter i_slot(rsrc); !i_slot.atEnd(); ++i_slot) {
        // Core::HWContext::ResourcePusher push(hwc, *i_slot);
        Core::Resource brdRsrc(*i_slot);
        Core::Instrument &instr(brdRsrc.getInstrument());
        reg.setRegisterBus(instr.getRegisterBusByName("Kayak")); // Set the Kayak register bus from the instrument

        unsigned actExtKayakVal(reg.read(TRG_EXT_RCV_Kayak) & TRG_EXT_RCV_Kayak_SEL);
        unsigned expExtKayakVal(0);
        CHECK_EQUAL(expExtKayakVal, actExtKayakVal);
        if (expExtKayakVal != actExtKayakVal) {
          std::cout << std::hex << "expExtKayakVal 0x" << expExtKayakVal << " actExtKayakVal 0x" << actExtKayakVal << std::dec << std::endl;
        }
        unsigned actIntKayakVal(reg.read(TRG_INT_RCV_Kayak) & TRG_INT_RCV_Kayak_SEL);
        unsigned expIntKayakVal(0);
        CHECK_EQUAL(expIntKayakVal, actIntKayakVal);
        if (expIntKayakVal != actIntKayakVal) {
          std::cout << std::hex << "expIntKayakVal 0x" <<expIntKayakVal << " actIntKayakVal 0x" << actIntKayakVal << std::dec << std::endl;
        }
        unsigned actTrgStartSel(reg.read(TRG_START_SEL_Kayak));
        unsigned expTrgStartSel(0);
        CHECK_EQUAL(expTrgStartSel, actTrgStartSel);
        if (expTrgStartSel != actTrgStartSel) {
          std::cout << std::hex << "expTrgStartSel 0x" << expTrgStartSel << " actTrgStartSel 0x" << actTrgStartSel << std::dec << std::endl;
        }
      }
    } // end PAx

    // Check SAIL Register
    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); ++piter) {
      reg.setResource((*piter).GetTesterBusResourceItem());
      unsigned actDigSyncBus(reg.read(DIG_SYNC_BUS) & DIG_SYNC_BUS_START_ENABLE);
      unsigned expDigSyncBus(0x0);
      CHECK_EQUAL(expDigSyncBus, actDigSyncBus);
      if (expDigSyncBus != actDigSyncBus) {
        std::cout << std::hex << "expDigSyncBus 0x" << expDigSyncBus << " actDigSyncBus 0x" << actDigSyncBus << std::dec << std::endl;
      }
    }
  }

  //----------------------------------------------------------------------------
  void getExpCpuTrigs(IntM1D &expTrgCpuCnt, unsigned numPins)
  {
    // Only first Ch of the board will get a CPU trigger. It is the CSA Master.
    // All other channels on the board get CSA trigger.

    // resize passed in variable in case user didn't size it correctly.
    expTrgCpuCnt.Resize(numPins, 0);
    bool brd1Triggered(false);
    bool brd2Triggered(false);
    for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
      SITE site(sItr.GetValue());
      for (int pin_index(0); pin_index < numPins; ++pin_index) {
        if ((site == SITE_1) || (site == SITE_2)) {
          if ((pin_index == 0) &&  (!brd1Triggered)) {
            expTrgCpuCnt[site][pin_index] = isSimMode ? 0 : 1;
            brd1Triggered = true;
          }
        }
        else { // site 3 or 4
          if ((pin_index == 0) &&  (!brd2Triggered)) {
            expTrgCpuCnt[site][pin_index] = isSimMode ? 0 : 1;
            brd2Triggered = true;
          }
        }
      }
    }
  }

  //----------------------------------------------------------------------------
  void getErrStatus(int status, int &bit0err, int &bit1err, int &bit2err){
    if (status & 0x1)
      ++bit0err;
    if (status & 0x2)
      ++bit1err;
    if (status & 0x4)
      ++bit2err;
  }

  //----------------------------------------------------------------------------
  const std::string currentDateTime() {
    time_t     now = time(0);
    struct tm  tstruct;
    char       buf[80];
    tstruct = *localtime(&now);
    // Visit http://en.cppreference.com/w/cpp/chrono/c/strftime
    // for more information about date/time format
    strftime(buf, sizeof(buf), "%Y-%m-%d.%X", &tstruct);

    return buf;
  }

  //----------------------------------------------------------------------------
  // Inspired by  UTL_REDDRAGON_PR_DIG_MEASURE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
  // Need to tracedown slowdown in reddragon using wdsp thru this property
  //----------------------------------------------------------------------------
  void UTL_REDDRAGON_PR_DIG_MEASURE_SETUP_Write(const UTL_GENERIC_STRUCT& value, bool coaxA, bool isSweptS,
                                                TestTimeHelper &precisionTestTime,      TestTimeHelper &samplingTestTime,
                                                TestTimeHelper &waveformTestTime,       TestTimeHelper &selectedPatternTestTime,
                                                TestTimeHelper &clockParamsTestTime,    TestTimeHelper &adcDDCTestTime,
                                                TestTimeHelper &downConversionTestTime, TestTimeHelper &utpSyncTestTime,
                                                TestTimeHelper &ddcSyncTestTime,        TestTimeHelper &internTrigTestTime,
                                                TestTimeHelper &connectTaskTestTime,    TestTimeHelper &converterSelectionTestTime)
  {
    // get reference to struct
    const UTL_RF_DIG_MEASURE_STRUCT& st = (const UTL_RF_DIG_MEASURE_STRUCT&)value;

#if 0
    std::cout << "UTL_REDDRAGON_PR_DIG_MEASURE_SETUP_Write:"
            << " st.Task " << st.Task
            << " st.Samples " << st.Samples
            << " st.SampleRate " << st.SampleRate
            << " st.DecimationRatio " << st.DecimationRatio
            << " st.FilterType " << st.FilterType
            << " st.FilterFrequency " << st.FilterFrequency
            << " st.Averages " << st.Averages
            << " st.AverageMode " << st.AverageMode
            << " st.Precision " << st.Precision
            << " st.Loops " << st.Loops
            << " st.LowSampling " << st.LowSampling
            << " st.Carrier " << st.Carrier
            << " st.FrequencyType " << st.FrequencyType
            << " st.Frequency " << st.Frequency
            << " st.SyncDDC " << st.SyncDDC
            << " st.UTPSync " << st.UTPSync
            << " st.UseInternalTrigger " << st.UseInternalTrigger
            << " st.ConverterSelection " << st.ConverterSelection
            << std::endl;
#endif

    // get digs pins
    // PinML dig_pins = REDDRAGONSM->GetDIGPins();
    PinML dig_pins = ("Dig_OddA + Dig_EvenA");
    unsigned short num_pins = dig_pins.GetNumPins();

    // check for down conversion
    bool ddc = (st.Task == UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK);

    // calculate actual sample rate
    clockParamsTestTime.StartTimer();
    UTL_DSP_CLOCK_PARAMS_STRUCT st_clock_params(st.SampleRate, st.DecimationRatio, st.Samples, ddc, isSweptS);
    dspPM->WriteProperty(UTL_DSP_PR_CLOCK_PARAMS, dig_pins, st_clock_params);
    clockParamsTestTime.StopTimer();

    // DSPConverterSelectionS const &dspConverterS(getDigParams().dspConverter);
    DSPConverterSelectionS const &dspConverterS(st.ConverterSelection);
    if (DSP_CONVERTER_HIGH_SPEED == dspConverterS) // TODO find better and faster way to determine this is a DIGHB
      // clear readback parameters
      dspPM->WriteProperty(UTL_DSP_PR_READ_SETUP, dig_pins, UTL_DSP_READ_SETUP_STRUCT(UTL_DSP_READ_SETUP_TASK, 1, 0.0, 0.0, 1, st_clock_params.ComputedModulo));

    // loop pins and create waveforms
    waveformTestTime.StartTimer();
    FloatS filter_frequency = st.FilterFrequency;
    StringM1D waves(num_pins);
    for (unsigned short pin_index = 0; pin_index < num_pins; ++pin_index) {
      // look for waveform, if not found, create one
      StringS wave = "__REDDRAGON_" + dig_pins[pin_index].GetName();
      UTL_DSP_ARBITRARY_WAVEFORM* waveform = new UTL_DSP_ARBITRARY_WAVEFORM(wave, dig_pins[pin_index], ddc ? UTL_COMPLEX : UTL_REAL);
      wfMgr->Add(waveform);

      // set waveform parameters
      waveform->SetSampleRate(st_clock_params.ComputedSampleRate);
      waveform->SetPoints(st.Samples);
      waveform->SetUTPAverages(st.AverageMode == RF_AVERAGE_UTP ? st.Averages : UnsignedM(1));
      waveform->SetLoopCount(st.Loops);
      waveform->SetRange(1.0);
      waveform->SetFilterFrequency(st.FilterFrequency);

      // Set filter type and frequency based on which digitizer we have.
      // HB has bandpass filters so program them.
      // WDSP doesn't have filters so use the MSB Module filters.
      bool IsDigWDSP(true);
      if (IsDigWDSP)
        {
          // Bypass all types that aren't LOW_PASS.
          // If filter_type is DSP_FILTER_LOW_PASS then use filter_frequency to set the filter on the MSB module.
          waveform->SetFilter((DSP_FILTER_TYPE)st.FilterType);
          if (st.FilterType != DSP_FILTER_LOW_PASS)
            filter_frequency = FloatS(0.0);
        }
      else
        {
          waveform->SetFilter(st.FilterType == DSP_FILTER_LOW_PASS ? DSP_FILTER_BYPASS : (DSP_FILTER_TYPE)st.FilterType);
          if (st.FilterType != DSP_FILTER_BANDPASS)
            filter_frequency = FloatS(1e9);
        }

      waveform->SetDecimationRatio(st_clock_params.ComputedDecimationRatio);
      waveform->SetSelection(0, 0);

      // select waveform
      // REDDRAGONWM->Select(waveform, dig_pins[pin_index]); // HELP

      // save waveform name
      waves.SetValue(pin_index, wave);
    }
    waveformTestTime.StopTimer();

    // send selected waveform names to the physical driver
    selectedPatternTestTime.StartTimer();
    dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, dig_pins, waves);
    selectedPatternTestTime.StopTimer();

    // set under sampling
    // Call this before precisionTimer even though the RDdriver has it the other way.
    samplingTestTime.StartTimer();
    bool lowSampling(st.LowSampling == true);
    dspPM->WriteProperty(UTL_DSP_PR_LOW_SAMPLING_MODE, dig_pins, BoolM1D(num_pins, lowSampling));
    samplingTestTime.StopTimer();

    // set precision
    precisionTestTime.StartTimer();
    bool low_precision = (st.Precision == RF_LOW_PRECISION || st.Precision == UTL_VOID);
    if (st.Precision == UTL_VOID && st.AverageMode == RF_AVERAGE_UTP && st.Averages > 1)
      low_precision = false;
    dspPM->WriteProperty(UTL_DSP_PR_LOW_PRECISION_MODE, dig_pins, BoolM1D(num_pins, low_precision));
    precisionTestTime.StopTimer();

    // set down conversion
    FloatM if_frequency(0.0);
    FloatM lo_frequency(0.0);
    FloatM carrier_frequency(st.Carrier);

    if (ddc) {
      adcDDCTestTime.StartTimer();

      //since these values are FloatM's, we need to loop through every site
      for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
        {
          SITE curSite = *si;
          /*
            DDC - FrequencyType == RF_LO_FREQUENCY

            Goal here is to make sure the passed in LO frequency is what the digitizer uses to compute the tuning word.
            This is not straightforward because the RF driver passes in a Carrier and IF instead. The Logic Below will make sure
            the passed in Carrier and IF will yield the user-given LO frequency (except for a negative carrier, which will result
            in the LO being the negative equivalent of the user LO)

            Examples (MHz):

            //   <----------Input--------->   <--------Output---------------->
            //   Carrier FreqType Frequency   DIG-Carrier    DIG-IF    DIG_LO
            // 1.    300       LO       200           300       100       200
            // 2.    300       LO      -200          -300      -100      -200
            // 3.   -300       LO       200          -300      -100      -200
            // 4.   -300       LO      -200           300       100       200
            // 5.    300       LO         0           300       300         0

          */
          if (st.FrequencyType == RF_LO_FREQUENCY)
            {
              if (st.Frequency[curSite] < 0)
                {
                  if_frequency[curSite] = MATH.Abs(st.Frequency[curSite]) - MATH.Abs(st.Carrier[curSite]);

                  carrier_frequency[curSite] = carrier_frequency[curSite] * -1;
                  if (carrier_frequency[curSite] > 0) //if carrier is + after *= -1, we have 2 negatives passed, make if freq negative
                    {
                      if_frequency[curSite] = if_frequency[curSite] * -1;
                    }
                }
              else
                {
                  if_frequency[curSite] = MATH.Abs(st.Carrier[curSite]) - MATH.Abs(st.Frequency[curSite]);

                  if (carrier_frequency[curSite] < 0) //if carrier is negative, flip
                    if_frequency[curSite] = if_frequency[curSite] * -1;
                }
            }
          /* DDC - FrequencyType == RF_IF_FREQUENCY

          First, calculate the expected LO frequency based on the Carrier and IF passed by the user,
          using the equations below provided by Jim M.

          Then, since DigHB takes in a Carrier and IF, algebra is done to derive an 'updated' IF
          that will give the calculated LO value at the Dig driver. This essentially means that
          the carrier (+ or -) will determine whether to perform an spectral inversion, while the IF
          will determine any offset from 0Hz. In general, the calculated new IF is either the exact
          user value, or that value * -1, but it depends on whether the passed in IF and Carrier are
          positive or negative.

          Examples (MHz):

          //   <----------Input--------->   <--------Output---------------->
          //   Carrier FreqType Frequency   DIG-Carrier    DIG-IF    DIG_LO
          // 1.    300       IF        50           300        50       250
          // 2.    300       IF       -50           300       -50       350
          // 3.   -300       IF        50          -300       -50      -250
          // 4    -300       IF       -50          -300        50      -350
          // 5.    300       IF         0           300         0       300

          */
          else
            {
              if (st.Frequency[curSite] < 0)
                lo_frequency[curSite] = MATH.Abs(carrier_frequency[curSite]) + MATH.Abs(st.Frequency[curSite]);
              else
                lo_frequency[curSite] = MATH.Abs(carrier_frequency[curSite]) - MATH.Abs(st.Frequency[curSite]);

              if (carrier_frequency[curSite] < 0)
                lo_frequency[curSite] = lo_frequency[curSite] * -1;

              // derive updated if_frequency that will give the DigHB driver the lo_frequency
              // calculated above
              if_frequency[curSite] = carrier_frequency[curSite] - lo_frequency[curSite];

            }

        } //end site loop
      adcDDCTestTime.StopTimer();
    } // end ddc

    downConversionTestTime.StartTimer();
    dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, dig_pins, UTL_DSP_DOWNCONVERSION_STRUCT(ddc ? UTL_DSP_DOWNCONVERSION_ENABLE_TASK : UTL_DSP_DOWNCONVERSION_DISABLE_TASK, FloatM1D(num_pins, carrier_frequency), FloatM1D(num_pins, if_frequency)));
    downConversionTestTime.StopTimer();

    // set UTP sync mode
    utpSyncTestTime.StartTimer();
    dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, dig_pins, BoolM1D(num_pins, BoolM(st.UTPSync)));
    utpSyncTestTime.StopTimer();

    // set DDC sync mode
    ddcSyncTestTime.StartTimer();
    dspPM->WriteProperty(UTL_DSP_PR_SYNCHRONIZE_DDC, dig_pins, BoolM1D(num_pins, BoolM(ddc && st.SyncDDC)));
    ddcSyncTestTime.StopTimer();

    // set internal trigger
    internTrigTestTime.StartTimer();
    UTL_DSP_TRIGGER_CONNECT_TASK_ENUM task = (st.UseInternalTrigger && st.Loops > 1 ? UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK : UTL_DSP_TRIGGER_DISCONNECT_TASK);
    dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, dig_pins, UTL_DSP_TRIGGER_CONNECT_STRUCT(task, DSP_TRIGGER_START, DSP_TRIGGER_RISING, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID));
    internTrigTestTime.StopTimer();

    // connect to coax
    // BoolM1D coax_a = REDDRAGONSM->GetDIGSystemCoax();  // HELP
    BoolM1D coax_a(num_pins, coaxA);
    utl_IPinMLIter i_pin;
    utl_IPinML idig_pins = UTL_GetInternalPinML(dig_pins);
    DSPConnectPathM1D connect_path(num_pins);
    utl_IRWEnumM1DIter i_connect_path(connect_path, i_pin);
    utl_IRBoolM1DIter i_coax_a(coax_a, i_pin);
    for (i_pin = idig_pins.Begin(); !i_pin.End(); i_pin++)
      {
        *i_connect_path = (*i_coax_a ? DSP_TO_COAX2 : DSP_TO_COAX1);
      }

    connectTaskTestTime.StartTimer();
    dspPM->WriteProperty(UTL_DSP_PR_CONNECT, dig_pins, UTL_DSP_CONNECT_STRUCT(UTL_DSP_CONNECT_TASK, connect_path, DSPConnectModeS(DSP_MODE_SE), ConnectMethodS(CONNECT_REPLACE)));
    connectTaskTestTime.StopTimer();

    converterSelectionTestTime.StartTimer();
    dspPM->WriteProperty(UTL_DSP_PR_CONVERTER_SELECTION, dig_pins, DSPConverterSelectionM1D(num_pins, DSPConverterSelectionM(dspConverterS)));
    converterSelectionTestTime.StopTimer();

  }

  //----------------------------------------------------------------------------
  // TestDigMeasureSetupStruct is similar to UTL_RF_DIG_MEASURE_STRUCT with fields added to the end
  //----------------------------------------------------------------------------
  struct TestDigMeasureSetupStruct  {
    UTL_RF_DIG_MEASURE_TASK_ENUM task;
    UnsignedS                    samples;
    FloatS                       sampleRate;
    UnsignedS                    decimationRatio;
    DSPFilterTypeS               filterType;
    FloatS                       filterFrequency;
    UnsignedS                    averages;
    RFAverageModeS               averageMode;
    RFPrecisionS                 precision;
    UnsignedS                    loops;
    BoolS                        lowSampling;
    FloatM                       carrier;
    RFFrequencyTypeS             frequencyType;
    FloatM                       frequency;
    BoolS                        syncDDC;
    BoolS                        utpSync;
    BoolS                        useInternalTrigger;
    DSPConverterSelectionS      converterSelection;
    BoolS                       coaxA;
    BoolS                       sweptS;

    TestDigMeasureSetupStruct (const UTL_RF_DIG_MEASURE_TASK_ENUM& task, const unsigned& samples, const double& sample_rate, const unsigned& decimation_ratio, const DSP_FILTER_TYPE& filter_type,
                               const double& filter_frequency, const unsigned& averages, const RF_AVERAGE_MODE& average_mode, const RF_PRECISION& precision, const unsigned& loops,
                               const bool& low_sampling, const double& carrier, const RF_FREQUENCY_TYPE& frequency_type, const double& frequency, const bool& sync_ddc, const bool& utp_sync,
                               const bool& use_internal_trigger, const DSP_CONVERTER_SELECTION& converter_selection, const bool& coaxA, const bool& swepts) :
      task(task), samples(samples), sampleRate(sample_rate), decimationRatio(decimation_ratio), filterType(filter_type), filterFrequency(filter_frequency), averages(averages),
      averageMode(average_mode), precision(precision), loops(loops), lowSampling(low_sampling), carrier(carrier), frequencyType(frequency_type), frequency(frequency), syncDDC(sync_ddc),
      utpSync(utp_sync), useInternalTrigger(use_internal_trigger), converterSelection(converter_selection), coaxA(coaxA), sweptS(swepts)
    {
    }
  };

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
  // FIXME review this change after BETA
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


  Core::Register& reg(Core::HWContext::getCurrentThreadHWContext().getRegister());

  // for each installed WDSP_DIG_PN
  const utl_IPinML iPinML = UTL_GetInternalPinML(allDigPins);
  Core::Resource pinRsrc(iPinML.GetFilteredTesterBusResource());
  for (Core::SlotRsrcIter i_slot(pinRsrc); !i_slot.atEnd(); ++i_slot)
  {
    IntS slot = i_slot.getSlotId();
    Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
    BoolS slotValid(false);
    BoardInfoStruct brdInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, slot, slotValid);
    CHECK_EQUAL(true, slotValid);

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

      // Display the KAYAK FPGA Rev info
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

      // Display the CPIn FPGA Rev info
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

      // Display the SAILBOAT SEG1 FPGA Rev info
      FpgaRev SailSeg1_FpgaRev("SAIL.Seg1 FPGA Revision",
                               ((sailFpgaRevSeg1 & SEG1::SAIL::FPGA_REV_MAJOR) >> SEG1::SAIL::FPGA_REV_MAJOR_OFFSET),
                               ((sailFpgaRevSeg1 & SEG1::SAIL::FPGA_REV_MINOR) >> SEG1::SAIL::FPGA_REV_MINOR_OFFSET),
                               ((sailFpgaRevSeg1 & SEG1::SAIL::FPGA_REV_REV)   >> SEG1::SAIL::FPGA_REV_REV_OFFSET));

      SailSeg1_FpgaRev.Display();
      Core::RegisterBus &sailRegBus2(instr->getRegisterBusByName("Seg2"));
      reg.setRegisterBus(sailRegBus2);
      const uint32_t sailFpgaRevSeg2(reg.read(SEG2::SAIL::FPGA_REV));

      // Display the SAILBOAT SEG2 FPGA Rev info
      FpgaRev SailSeg2_FpgaRev("SAIL.Seg2 FPGA Revision",
                               ((sailFpgaRevSeg2 & SEG1::SAIL::FPGA_REV_MAJOR) >> SEG1::SAIL::FPGA_REV_MAJOR_OFFSET),
                               ((sailFpgaRevSeg2 & SEG1::SAIL::FPGA_REV_MINOR) >> SEG1::SAIL::FPGA_REV_MINOR_OFFSET),
                               ((sailFpgaRevSeg2 & SEG1::SAIL::FPGA_REV_REV)   >> SEG1::SAIL::FPGA_REV_REV_OFFSET));

      SailSeg2_FpgaRev.Display();
    }
  }
}

//------------------------------------------------------------------------------
// Test Max Capture Buffer Allocation (SPR's 177369, 177391)
//   Confirm that a large enough structured variable can be allocated to contain the results of a max capture scenario.
//   The HUT adapterboard definition is designed to represent the intended max configuration for WDSP.
//   This test will automatically resize to changes in the number of boards, pins, sites and samples.
//   This is an Engineering characterization test. It only needs to be enabled for internal engineering investigation; not part of nightly build or SQA test pass.
//   This test requires a system with a large amount of CPU memory and potentially takes minutes to execute.
//
// NOTE: Can only do 1 site and 1 pin at a time at 2G-32.
//
//------------------------------------------------------------------------------
TEST(MaxCaptureBufferAllocation)
{
  PrintTestName();

  {
    // Create this code block so that SiteSetRestore destructor
    // restores ActiveSites before calling Initialize.
    SITE firstSite(utl_Sites::GetFirstActiveSite());
    SiteSetRestore siteSetRestore(firstSite);

    PinML pinML(Dig_OddA);
    //uint32_t captureSize(MAX_SAMPLES);  // FIXME = FloatM2D constructor does not allocate memory or report an error for 2 Gsamples (0x80000000)
    //size_t   captureSize(64*1024*1024);  // Start at DIGHB compatible max capture size
    uint32_t numPins(pinML.GetNumPins());
    uint32_t numSites(EnabledSites.GetNumSites());
    uint32_t pinIdx(0);
    double   initDval(-666.0);

    { // SPR 177391
      // This portion of the test (at 2 boards each supporting 4 channels that can each capture 2 Gsamples)
      // FIXME  executes in TBD seconds.
      size_t   captureSize(64*1024*1024);  // Start at DIGHB compatible max capture size
      uint32_t numTestTimeCaptures(6);     // number of left shifts to get to captureSize of 2G.

      //std::stringstream ss;
      //ss << "Capture Size " << captureSize << ", Num Sites " << numSites << ", Num Pins " << numPins;
      //subTestHeader(ss.str());

      //TestTimeHelper testTimeHelper("MaxCaptureBufferAllocation via Resize");

      for(uint32_t i(0); i < numTestTimeCaptures; ++i) {
        std::stringstream ss;
        ss << "Capture Size " << captureSize << ", Num Sites " << numSites << ", Num Pins " << numPins;
        subTestHeader(ss.str());

        bool allocFailed(false);
        FloatM2D dataM2D;

        //testTimeHelper.StartTimer();
        LTXC::Cosmos::CpuTickTime StartTime;
        try {
          dataM2D.Resize(numPins, captureSize, initDval);
        }
        catch (...) {
          allocFailed = true;
        }

        CHECK_EQUAL(false, allocFailed);
        //if ( false == allocFailed ) {
        size_t dim1 = dataM2D.GetSize(2);
        CHECK_EQUAL(numPins, dim1);
        size_t dim2 = dataM2D.GetSize(1);
        CHECK_EQUAL(captureSize, dim2);
        CHECK_EQUAL(initDval, dataM2D[firstSite][pinIdx][captureSize-1]);
        //}

        std::cout << "-- Resize elapsed time (sec) = " << LTXC::Cosmos::CpuTickTime().time(StartTime) << std::endl;
        //testTimeHelper.StopTimer();

        captureSize <<= 1;
        if (captureSize >= 0x80000000)  // FIXME 2G need to change to 2G-1
          captureSize -= 1;
      }

      //testTimeHelper.Display();
    }

    { // SPR 177369
      // This portion of the test (at 2 boards each supporting 4 channels that can each capture 2 Gsamples)
      // FIXME  executes in TBD seconds.
      //size_t   captureSize(2*1024*1024*1024);  // MAX_SAMPLES, 2G, 0x80000000  FIXME
      size_t   captureSize(MAX_CAPT_SAMPLES_REAL_HW - 1);  // FIXME when MAX_SAMPLES is fixed, 2G, 0x80000000  FIXME
      //uint32_t captureSize(MAX_SAMPLES);  // MAX_SAMPLES, 2G, 0x80000000  FIXME
      uint32_t numTestTimeCaptures(10);

      std::stringstream ss;
      ss << "Capture Size " << captureSize << ", Num Sites " << numSites << ", Num Pins " << numPins;
      subTestHeader(ss.str());

      TestTimeHelper testTimeHelper("MaxCaptureBufferAllocation via Constructor");

      for(uint32_t i(0); i < numTestTimeCaptures; ++i) {
        bool allocFailed(false);

        testTimeHelper.StartTimer();
        //LTXC::Cosmos::CpuTickTime StartTime;
        try {
          std::cout << "num allocations count: " << i << std::endl;
          FloatM2D dataM2D(numPins, captureSize, initDval);

          size_t dim1 = dataM2D.GetSize(2);
          CHECK_EQUAL(numPins, dim1);
          size_t dim2 = dataM2D.GetSize(1);
          CHECK_EQUAL(captureSize, dim2);
          CHECK_EQUAL(initDval, dataM2D[firstSite][pinIdx][captureSize-1]);
        }
        catch (...) {
          allocFailed = true;
        }

        CHECK_EQUAL(false, allocFailed);

        //std::cout << "-- Constructor & check elapsed time (sec) = " << LTXC::Cosmos::CpuTickTime().time(StartTime) << std::endl;
        testTimeHelper.StopTimer();
      }

      testTimeHelper.Display();
    }
  }
  // put back to initial state
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// sniff the time it takes for a tag to make the round trip to SAILBOAT and back
//------------------------------------------------------------------------------
TEST(SniffRuntimeTagSpeed)
{
  PrintTestName();

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  int loopSize(10);

  hwc.usDelay() |= 1000;
  hwc.usDelay().wait(); // Wait for prior IO before starting test.

  const utl_IPinML iPinML = UTL_GetInternalPinML(allDigPins);
  Core::Resource iPinMLRsrcs(iPinML.GetFilteredTesterBusResource());
  std::map<int,Cosmos::LoopTimer> segLoopTimers;

  for(Core::SegmentRsrcIter segItr(iPinMLRsrcs); !segItr.atEnd(); ++segItr) {
    reg.setResource(*segItr);
    Cosmos::LoopTimer &segTimer(segLoopTimers[segItr.getIterId()]);
    segTimer = segItr.getRegisterBus().getName();
    while(segTimer.loopTag(loopSize)) reg.waitForTag(reg.getTag(0));
  }

  for(Core::SegmentRsrcIter segItr(iPinMLRsrcs); !segItr.atEnd(); ++segItr) {
    Cosmos::LoopTimer &segTimer(segLoopTimers[segItr.getIterId()]);
    std::cout<<"  Segment TagTime: "<<segTimer<<std::endl;
  }
}

//------------------------------------------------------------------------------
// Check WDSP Kayak registers
//------------------------------------------------------------------------------
TEST(WdspKayak)
{
  PrintTestName();

  using namespace LTXC::WDSP_DIG::SPIBUS::KAYAK;

  Core::Register& reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
  const utl_IPinML iPinML = UTL_GetInternalPinML(allDigPins);
  Core::Resource pinRsrc(iPinML.GetFilteredTesterBusResource());
  for (Core::SlotRsrcIter i_slot(pinRsrc); !i_slot.atEnd(); ++i_slot)
  {
    int slot = i_slot.getSlotId();
    if ( isDebug() ) {
      std::cout << "CPI SPI test: WDSP_PN in slot " << slot << std::endl;
    }
    Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
    Core::RegisterBus &kayakRegBus(instr->getRegisterBusByName("Kayak")); //SPIBUS
    reg.setRegisterBus(kayakRegBus);

    uint16_t resetValue(KAYAK_TEST_TEMP_Kayak_DATA_RESET);
    Cosmos::CpuTickTime time0;  // mark the current time
    uint16_t regData(reg.read(KAYAK_TEST_TEMP_Kayak));
    CHECK_EQUAL(resetValue, regData);
    uint16_t regDataFlipped(regData ^ KAYAK_TEST_TEMP_Kayak_DATA);
    reg.write(KAYAK_TEST_TEMP_Kayak, regDataFlipped);
    regData = reg.read(KAYAK_TEST_TEMP_Kayak);
    CHECK_EQUAL(regDataFlipped, regData);
    reg.write(KAYAK_TEST_TEMP_Kayak, resetValue);
    regData = reg.read(KAYAK_TEST_TEMP_Kayak);
    CHECK_EQUAL(resetValue, regData);
    Cosmos::CpuTickTime time1;  // mark the current time
    double elapsed_us(time1.time(time0)*1e6);  // 3 reg reads + 2 reg writes
    if ( isDebug() ) {
      std::cout << "CPI SPI test: execution time(us) = " << elapsed_us << std::endl;
    }
  }
}

//------------------------------------------------------------------------------
// Check WDSP Sailboat registers
//------------------------------------------------------------------------------
TEST(WdspSailboat)
{
  PrintTestName();

  using namespace LTXC::WDSP_DIG::SEG1::SAIL;

  Core::Register& reg(Core::HWContext::getCurrentThreadHWContext().getRegister());

  const utl_IPinML iPinML = UTL_GetInternalPinML(allDigPins);
  Core::Resource pinRsrc(iPinML.GetFilteredTesterBusResource());
  for (Core::SlotRsrcIter i_slot(pinRsrc); !i_slot.atEnd(); ++i_slot)
  {
    int slot = i_slot.getSlotId();
    if ( isDebug() ) {
      std::cout << "CPIn segbus connection to local bus test: WDSP_PN in slot " << slot << std::endl;
    }
    Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
    Core::RegisterBus &sailRegBus1(instr->getRegisterBusByName("Seg1"));
    reg.setRegisterBus(sailRegBus1);

    uint32_t resetValue(SAIL_TEST_TEMP_TEST_DATA_RESET);
    Cosmos::CpuTickTime time0;  // mark the current time
    uint32_t regData(reg.read(SAIL_TEST_TEMP));
    CHECK_EQUAL(resetValue, regData);
    uint16_t regDataFlipped(regData ^ SAIL_TEST_TEMP_TEST_DATA);
    reg.write(SAIL_TEST_TEMP, regDataFlipped);
    regData = reg.read(SAIL_TEST_TEMP);
    CHECK_EQUAL(regDataFlipped, regData);
    reg.write(SAIL_TEST_TEMP, resetValue);
    regData = reg.read(SAIL_TEST_TEMP);
    CHECK_EQUAL(resetValue, regData);
    Cosmos::CpuTickTime time1;  // mark the current time
    double elapsed_us(time1.time(time0)*1e6);  // 3 reg reads + 2 reg writes
    if ( isDebug() ) {
      std::cout << "CPIn segbus connection to local bus test: execution time(us) = " << elapsed_us << std::endl;
    }
  }
}

//------------------------------------------------------------------------------
// Call prepare with non-default values near min and max converter rates.
// Use converter rate with decimation value to setup waveform.
// PREPARE will validate the converter rate and decimation combination are valid
// and then program the clock.  Verify the clock is programmed by using the
// sailboat measure clock freq circuit.
//------------------------------------------------------------------------------
TEST(Clock)
{
  PrintTestName();

  PinML pinML(Dig_B);
  int numPins(Dig_B.GetNumPins());
  double offset(1.0e6);

  std::vector<prepareStruct> tests = {
    //                                                              FPGA
    //                                                              JESD
    // converterRate                            points  decimation  ClkDiv UTP   Loop Cnt   Complex   Comment
    // ------------------------------------     ------  ----------  ------ ----  --------   --------  --------------
    { WDSP_DIG_CONVERTER_RATE_MIN,              1024,   1,          8,     1,     1,        UTL_REAL, "MinRate-PLL1"             },
    { WDSP_DIG_CONVERTER_RATE_MIN    + offset,  1024,   1,          8,     1,     1,        UTL_REAL, "MinRate+offset-PLL1"      },
    { WDSP_DIG_CONVERTER_RATE_2500M  - offset,  1024,   1,          8,     1,     1,        UTL_REAL, "2.5e9-offset-PLL1"        },
    { WDSP_DIG_CONVERTER_RATE_2500M,            1024,   1,          8,     1,     1,        UTL_REAL, "2.5e9-PLL1"               },
    { WDSP_DIG_CONVERTER_RATE_MIN,              1024,   2,          8,     1,     1,        UTL_REAL, "Dec2-MinRate-PLL1"        },
    { WDSP_DIG_CONVERTER_RATE_2500M,            1024,   2,          8,     1,     1,        UTL_REAL, "Dec2-2.5e9-PLL1"          },
    { WDSP_DIG_CONVERTER_RATE_MIN    + offset,  1024,   2,          8,     1,     1,        UTL_REAL, "Dec2-MinRate+offset-PLL1" },
    { WDSP_DIG_CONVERTER_RATE_2500M  - offset,  1024,   2,          8,     1,     1,        UTL_REAL, "Dec2-2.5e9-offset-PLL1"   },
    { WDSP_DIG_CONVERTER_RATE_2400M,            1024,   3,          12,    1,     1,        UTL_REAL, "Dec3-2.4e9-PLL0"          },
    { WDSP_DIG_CONVERTER_RATE_2400M  + offset,  1024,   3,          12,    1,     1,        UTL_REAL, "Dec3-2.4e9+offset-PLL1"   },
    { WDSP_DIG_CONVERTER_RATE_MIN,              1024,   3,          12,    1,     1,        UTL_REAL, "Dec3-MinRate-PLL0"        },
    { WDSP_DIG_CONVERTER_RATE_MAX,              1024,   3,          12,    1,     1,        UTL_REAL, "Dec3-Max-PLL1"            },
    { WDSP_DIG_CONVERTER_RATE_2500M,            1024,   4,          8,     1,     1,        UTL_REAL, "Dec4-2.5e9-PLL1"          },
    { WDSP_DIG_CONVERTER_RATE_2500M  + offset,  1024,   4,          16,    1,     1,        UTL_REAL, "Dec4-2.5e9+offset-PLL0"   },
    { WDSP_DIG_CONVERTER_RATE_MIN,              1024,   4,          8,     1,     1,        UTL_REAL, "Dec4-MinRate-PLL1"        },
    { WDSP_DIG_CONVERTER_RATE_MAX,              1024,   4,          16,    1,     1,        UTL_REAL, "Dec4-MaxRate-PLL0"        },
    { WDSP_DIG_CONVERTER_RATE_2400M,            1024,   6,          12,    1,     1,        UTL_REAL, "Dec6-2.4e9-PLL0"          },
    { WDSP_DIG_CONVERTER_RATE_2400M  + offset,  1024,   6,          12,    1,     1,        UTL_REAL, "Dec6-2.4e9+offset-PLL1"   },
    { WDSP_DIG_CONVERTER_RATE_MIN,              1024,   6,          12,    1,     1,        UTL_REAL, "Dec6-MinRate-PLL0"        },
    { WDSP_DIG_CONVERTER_RATE_MAX,              1024,   6,          12,    1,     1,        UTL_REAL, "Dec6-MaxRate-PLL1"        },
    { WDSP_DIG_CONVERTER_RATE_2500M,            1024,   8,          8,     1,     1,        UTL_REAL, "Dec8-2.5e9-PLL1"          },
    { WDSP_DIG_CONVERTER_RATE_2500M  + offset,  1024,   8,          16,    1,     1,        UTL_REAL, "Dec8-2.5e9+offset-PLL0"   },
    { WDSP_DIG_CONVERTER_RATE_MIN,              1024,   8,          8,     1,     1,        UTL_REAL, "Dec8-MinRate-PLL1"        },
    { WDSP_DIG_CONVERTER_RATE_MAX,              1024,   8,          16,    1,     1,        UTL_REAL, "Dec8-MaxRate-PLL0"        },
    { WDSP_DIG_CONVERTER_RATE_2000M,            1024,   10,         10,    1,     1,        UTL_REAL, "Dec10-2.0e9-PLL0"         },
    { WDSP_DIG_CONVERTER_RATE_2000M  + offset,  1024,   10,         10,    1,     1,        UTL_REAL, "Dec10-2.0e9+offset-PLL1"  },
    { WDSP_DIG_CONVERTER_RATE_MIN,              1024,   10,         10,    1,     1,        UTL_REAL, "Dec10-MinRate-PLL0"       },
    { WDSP_DIG_CONVERTER_RATE_MAX,              1024,   10,         10,    1,     1,        UTL_REAL, "Dec10-MaxRate-PLL1"       },
    { WDSP_DIG_CONVERTER_RATE_2400M,            1024,   12,         12,    1,     1,        UTL_REAL, "Dec12-2.4e9-PLL0"         },
    { WDSP_DIG_CONVERTER_RATE_2400M  + offset,  1024,   12,         12,    1,     1,        UTL_REAL, "Dec12-2.4e9+offset-PLL1"  },
    { WDSP_DIG_CONVERTER_RATE_MIN,              1024,   12,         12,    1,     1,        UTL_REAL, "Dec12-MinRate-PLL0"       },
    { WDSP_DIG_CONVERTER_RATE_MAX,              1024,   12,         12,    1,     1,        UTL_REAL, "Dec12-MaxRate-PLL1"       },
    { WDSP_DIG_CONVERTER_RATE_2500M,            1024,   16,         8,     1,     1,        UTL_REAL, "Dec16-2.5e9-PLL1"         },
    { WDSP_DIG_CONVERTER_RATE_2500M  + offset,  1024,   16,         16,    1,     1,        UTL_REAL, "Dec16-2.5e9+offset-PLL0"  },
    { WDSP_DIG_CONVERTER_RATE_MIN,              1024,   16,         8,     1,     1,        UTL_REAL, "Dec16-MinRate-PLL1"       },
    { WDSP_DIG_CONVERTER_RATE_MIN,              1024,   8,          8,     1,     1,        UTL_REAL, "Dec8-MinRate-PLL1"        }, // This subtest added to provide GCOV for WDSPSupport::ChangeDecimationWithinGroup()
    { WDSP_DIG_CONVERTER_RATE_MAX,              1024,   16,         16,    1,     1,        UTL_REAL, "Dec16-MaxRate-PLL0"       }
  };

  for (int ii(0); ii < tests.size(); ++ii)
  {
    std::stringstream ss;
    ss << "Converter Rate = " << std::setprecision(12) << tests[ii].converterRate << " Decimation ratio = " << tests[ii].decimation << " Test " << tests[ii].comment;
    subTestHeader(ss.str());

    // Create Waveform
    StringS wave("__RF32_" + pinML.GetName());
    DefineWaveform waveform(wave, pinML, tests[ii].points, tests[ii].converterRate,
        tests[ii].decimation, tests[ii].utp, tests[ii].loopCnt, tests[ii].complexType);

    // Write the Pattern name
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, wave)));

    // write prepare
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2)); // value is 2 when called by RF. Is required by WDSP_DIG

    // The measFreqCounter() support_lib implementation needs to be enhanced to work when the FPGA JESD Clock Divider is not 8.
    // Until then, skip tests that do not conform to that limitation.
    if ( 8 == tests[ii].fpga_jesd_clkdiv ) {
      VERBOSE(measFreqCounter(pinML, tests[ii].converterRate, WDSPDDSSupport::wdspDDSErr::ddsSuccess));
    }

    BREAKPOINT("AfterTest", tests[ii].comment.c_str(), 1);
  }

  // put back to initial state, init clk subsystem
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Setup to capture a waveform and program to non-initialized state.
// Call UTL_DSP_PR_INITIALIZE property and verify hardware is programmed to initialized state.
//------------------------------------------------------------------------------
TEST(HardwareInitializeAfterPrepare)
{
  PrintTestName();

  bool limitFails(false);

  // Get opvar values for this test
  limitFails  = boolVar("HardwareInitializeAfterPrepare_LimitFails",      limitFails);

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

  // Test constants
  PinML pinML(Dig_A);
  const UnsignedM captureSize(2048);
  StringS waveNameS("HardwareInitializeAfterPrepare");
  int numPins(pinML.GetNumPins());
  FloatM1D carrierM1D(numPins, 123.0), iFreqM1D(numPins, 0.0); // arbitrary valid values

  dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(1e-6));

  const utl_IPinML ipinml = UTL_GetInternalPinML(pinML);
  Core::Resource pinRsrc(ipinml.GetFilteredTesterBusResource());

  std::vector<InitializePrepareTestStruct> initializePrepareTestStructs = {
    //  Real   Decimation  ConverterRate  UtpAverages   LoopCount
    //  -----  ----------  --------------  -----------  ---------
    {    true,   UTL_VOID,    1.9e6+12000,           1,         1  },
    {   false,         10, 1.0/500.25e-12,           1,         1  },
    {    true,   UTL_VOID,    1.9e6+12000,           5,         3  },
    {   false,         10, 1.0/500.25e-12,           4,         3  }
  };

  for(auto test : initializePrepareTestStructs)
  {
    if ( isDebug() )
      std::cout << "Real " << test.Real
                << " Decimation "    << test.Decimation
                << " ConverterRate " << test.ConverterRate
                << " UtpAverages "   << test.UtpAverages
                << " LoopCount "     << test.LoopCount
                << std::endl;

    bool      real(test.Real);
    FloatS    userRateS(test.ConverterRate);
    UnsignedS userDecimationS(test.Decimation);
    FloatM    userRateM(userRateS);
    UnsignedM userDecimationM(userDecimationS);
    UnsignedM utpAveragesM(test.UtpAverages);
    UnsignedM loopCountM(test.LoopCount);

    // Verify clock parameters
    VERBOSE_CHECK_EQUAL(true, VerifyRateAndDecimation(real, userDecimationS, userRateS));

    // Init Clock Subsystem
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));

    Core::HWContext::ResourcePusher push(hwc, pinRsrc);

    // DefineWaveform
    UTL_COMPLEX_OR_REAL complexOrReal(real ? UTL_REAL : UTL_COMPLEX);
    DefineWaveform defineWaveform (waveNameS, pinML, captureSize, userRateM, userDecimationM, utpAveragesM, loopCountM, complexOrReal);
    UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));
    VERBOSE_CHECK(waveform != NULL);

    // Waveform complexOrReal and UTL_DSP_PR_DOWNCONVERSION true or false must be in agreement
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML,
                                 UTL_DSP_DOWNCONVERSION_STRUCT(real ? UTL_DSP_DOWNCONVERSION_DISABLE_TASK : UTL_DSP_DOWNCONVERSION_ENABLE_TASK, carrierM1D, iFreqM1D)));

    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));

    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    // send START to start capturing. Don't care what the data is being captured.
    // Just going to test the capture has stopped and the DIG_CAPTURE_SZ = 0.

    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));

    // verify hardware at non default state.
    WDSPSupport::IncorrectClockHwStates incorrectClockHwStates;
    VERBOSE(WDSPSupport::reference().GetIncorrectInitialHwRegStates(hwc, incorrectClockHwStates));
    VERBOSE_CHECK(!incorrectClockHwStates.empty());  // expect fails because not at initialized state.

    VERBOSE_CHECK(!VerifyDigCaptureSzZero(hwc, false));
    if (test.UtpAverages != 1)
      VERBOSE_CHECK(!VerifyUtpAveragesDefault(hwc, false));
    if (test.LoopCount != 1)
      VERBOSE_CHECK(!VerifyLoopCountDefault(hwc, false));

    BREAKPOINT("AfterTest", "HardwareInitializeAfterPrepare Before Initialize", 1);

    // Only Initialize some pins, the whole board should be initialized.
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, Dig_EvenA, 1)); // value 1 is ignored

    // Check h/w in initialized state

    VERBOSE_CHECK(VerifyDigCaptureSzZero(hwc, true));
    VERBOSE_CHECK(VerifyUtpAveragesDefault(hwc, true));
    VERBOSE_CHECK(VerifyLoopCountDefault(hwc, true));
    VERBOSE_CHECK(VerifyAdcInvertDefault(hwc, true));

    incorrectClockHwStates.clear();
    VERBOSE(WDSPSupport::reference().GetIncorrectInitialHwRegStates(hwc, incorrectClockHwStates));
    VERBOSE_CHECK(incorrectClockHwStates.empty());

    // print h/w registers that are not initialized
    // if opvar "HardwareInitializeAfterPrepare_LimitFails" is true
    // then limit to printing first 5 of each Resource type fails.

    if (!incorrectClockHwStates.empty()) {
      std::string currentRsc("");
      unsigned failCnt(0);
      const unsigned MAX_FAIL_CNT(5);
      bool printFail(false);
      for(auto failReg : incorrectClockHwStates) {
        if (limitFails) {
          if (currentRsc.compare(std::get<0>(failReg)) != 0) {
            currentRsc = std::get<0>(failReg);
            failCnt = 1;
            printFail = true;
          }
          else if (failCnt < MAX_FAIL_CNT) {
            failCnt++;
            printFail = true;
          }
          else {
            printFail = false;
          }
        }
        if ((!limitFails) || (printFail)) {
          std::cout << std::setw(4)  << std::setfill(' ') << std::get<0>(failReg) << ": Slot:"
                    << std::setw(2)  << std::setfill(' ') << std::get<1>(failReg) << " RegBus:"
                    << std::setw(10) << std::setfill(' ') << std::get<2>(failReg) << " Addr:0x"
                    << std::setw(4)  << std::setfill('0') << std::hex  << std::get<3>(failReg) << " Act:0x"
                    << std::setw(4)  << std::setfill('0') << std::hex  << std::get<4>(failReg) << " Exp:0x"
                    << std::setw(4)  << std::setfill('0') << std::hex  << std::get<5>(failReg) << std::dec << std::endl;
        }
      }
    }
  }

  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test capture stop
//------------------------------------------------------------------------------
TEST(CaptureStop)
{
  PrintTestName();

  // Test constants
  StringS waveNameS ("CaptureStop");

  double sampleRate(WDSP_DIG_SAMPLE_RATE_MIN);
  FloatM sampleRateM(sampleRate);

  int captureSize(100000000);
  UnsignedM captureSizeM(captureSize); // 100M at 1.8Gsps ~ 55.6ms

  std::vector<Sites> sites;
  int numSites;
  const SITE *curSites = utl_Sites::GetActiveSites(numSites);

  if(maxSites == 4) { // "AdapterBoard_wdsp_dig"
    if(numSites == 4) {
      sites.push_back(SITE_1);
      sites.push_back(SITE_1 + SITE_3);
      sites.push_back(SITE_1 + SITE_2 + SITE_3 + SITE_4);
    }
    else if((numSites == 2) ||(numSites == 3)) {
      // use 2 sets of sites
      // firstActiveSite
      // firstActiveSite + nextActiveSite
      Sites newSites(NO_SITES);
      for (int ii(0); ii<2; ++ii) {
        newSites += curSites[ii];
        sites.push_back(newSites);
      }
    }
    else if(numSites == 1) {
      sites.push_back(utl_Sites::GetFirstActiveSite());
    }
    // NO SITES site loop is NOP (no test).
  }

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register& reg(hwc.getRegister());

  // Set timeout just once for all tests
  bool isComplex(false);
  unsigned utpAverages(1);
  double timeOutSec = 1.25*GetCaptureTime(isComplex, utpAverages, captureSize, sampleRate); // 25% greater than expected capture time
  dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

  {
    std::vector<PinML> pinMLs = { Dig_OddA, Dig_A };

    for(auto site : sites)
    {
      {
        // Create this code block so that SiteSetRestore destructor
        // restores ActiveSites before calling Initialize.
        // Avoid continue statements in this code block.
        SiteSetRestore siteSetRestore(site);

        for(auto pinML : pinMLs) {
          std::stringstream ss;
          ss << "CaptureStop: Stop each of the started pins: site(s) " << site << " pin(s) " << pinML;
          subTestHeader(ss.str());

          int numPins(pinML.GetNumPins());
          StringM1D waveNameM1D(numPins, waveNameS);

          // DefineWaveform
          DefineWaveform defineWaveform (waveNameS, pinML, captureSizeM, sampleRateM);

          // Prepare
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, waveNameM1D));
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

          // Start Capture
          delayMgr->WaitForSystem();
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));

          // Stop all pins immediately
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, pinML, UTL_GENERIC_STRUCT()));

          // Wait in case it did not stop
          BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
          VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
          VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout

          // Check that DIG_CAPTURE_CNT < DIG_CAPTURE_SZ for all pins
          const utl_IPinML iPinML = UTL_GetInternalPinML(pinML);
          for (utl_IPinMLIter pinItr = iPinML.Begin(); !pinItr.End(); ++pinItr) {
            reg.setResource((*pinItr).GetTesterBusResourceItem());
            unsigned dig_capture_sz  = reg.read(DIG_CAPTURE_SZ);
            unsigned dig_capture_cnt = reg.read(DIG_CAPTURE_CNT);
            if(!isSimMode)
              VERBOSE_CHECK(dig_capture_cnt < dig_capture_sz);
          }
        }
      }
      // Initialize after SiteSetRestore destructor restores ActiveSites
      VERBOSE(InitAtEndOfTestBlock());
    }
  }

  {
    PinML oddPinML  (Dig_OddA); // no need to test B pins
    PinML evenPinML (Dig_EvenA);
    PinML pinML(oddPinML + evenPinML); // 2 pins

    for(auto site : sites)
    {
      {
        // Create this code block so that SiteSetRestore destructor
        // restores ActiveSites before calling Initialize.
        // Avoid continue statements in this code block.
        SiteSetRestore siteSetRestore(site);

        std::stringstream ss;
        ss << "CaptureStop: Stop a subset of the started pins Dig_OddA: site(s) " << site << " pin(s) " << pinML;
        subTestHeader(ss.str());

        int numPins(pinML.GetNumPins());
        StringM1D waveNameM1D(numPins, waveNameS);

        // DefineWaveform
        DefineWaveform defineWaveform (waveNameS, pinML, captureSizeM, sampleRateM);

        // Prepare
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, waveNameM1D));
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

        // Start Capture for all pins
        delayMgr->WaitForSystem();
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));

        // Stop Dig_OddA immediately
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, oddPinML, UTL_GENERIC_STRUCT()));

        // Wait for it in case it did not stop
        BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
        VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
        VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout

        // Check that DIG_CAPTURE_CNT < DIG_CAPTURE_SZ for the pin that was stopped
        const utl_IPinML iOddPinML = UTL_GetInternalPinML(oddPinML);
        for (utl_IPinMLIter pinItr = iOddPinML.Begin(); !pinItr.End(); ++pinItr) {
          reg.setResource((*pinItr).GetTesterBusResourceItem());
          unsigned dig_capture_sz  = reg.read(DIG_CAPTURE_SZ);
          unsigned dig_capture_cnt = reg.read(DIG_CAPTURE_CNT);
          if(!isSimMode)
            VERBOSE_CHECK(dig_capture_cnt < dig_capture_sz);
        }

        // Check that DIG_CAPTURE_CNT == DIG_CAPTURE_SZ for the pin that was not stopped
        const utl_IPinML iEvenPinML = UTL_GetInternalPinML(evenPinML);
        for (utl_IPinMLIter pinItr = iEvenPinML.Begin(); !pinItr.End(); ++pinItr) {
          reg.setResource((*pinItr).GetTesterBusResourceItem());
          unsigned dig_capture_sz  = reg.read(DIG_CAPTURE_SZ);
          unsigned dig_capture_cnt = reg.read(DIG_CAPTURE_CNT);
          if(!isSimMode)
            VERBOSE_CHECK_EQUAL(dig_capture_sz, dig_capture_cnt);
        }
      }
      // Initialize after SiteSetRestore destructor restores ActiveSites
      VERBOSE(InitAtEndOfTestBlock());
    }
  }

  {
    PinML oddPinML  (Dig_OddA); // no need to test B pins
    PinML evenPinML (Dig_EvenA);
    PinML pinML(oddPinML + evenPinML); // 2 pins

    for(auto site : sites)
    {
      {
        // Create this code block so that SiteSetRestore destructor
        // restores ActiveSites before calling Initialize.
        // Avoid continue statements in this code block.
        SiteSetRestore siteSetRestore(site);

        std::stringstream ss;
        ss << "CaptureStop: Stop a subset of the started pins Dig_EvenA: site(s) " << site << " pin(s) " << pinML;
        subTestHeader(ss.str());

        int numPins(pinML.GetNumPins());
        StringM1D waveNameM1D(numPins, waveNameS);

        // DefineWaveform
        DefineWaveform defineWaveform (waveNameS, pinML, captureSizeM, sampleRateM);

        // Prepare
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, waveNameM1D));
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

        // Start Capture for all pins
        delayMgr->WaitForSystem();
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));

        // Stop Dig_EvenA immediately
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, evenPinML, UTL_GENERIC_STRUCT()));

        // Wait for it in case it did not stop
        BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
        VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
        VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout

        // Check that DIG_CAPTURE_CNT < DIG_CAPTURE_SZ for the pin that was stopped
        const utl_IPinML iEvenPinML = UTL_GetInternalPinML(evenPinML);
        for (utl_IPinMLIter pinItr = iEvenPinML.Begin(); !pinItr.End(); ++pinItr) {
          reg.setResource((*pinItr).GetTesterBusResourceItem());
          unsigned dig_capture_sz  = reg.read(DIG_CAPTURE_SZ);
          unsigned dig_capture_cnt = reg.read(DIG_CAPTURE_CNT);
          if(!isSimMode)
            VERBOSE_CHECK(dig_capture_cnt < dig_capture_sz);
        }

        // Check that DIG_CAPTURE_CNT == DIG_CAPTURE_SZ for the pin that was not stopped
        const utl_IPinML iOddPinML = UTL_GetInternalPinML(oddPinML);
        for (utl_IPinMLIter pinItr = iOddPinML.Begin(); !pinItr.End(); ++pinItr) {
          reg.setResource((*pinItr).GetTesterBusResourceItem());
          unsigned dig_capture_sz  = reg.read(DIG_CAPTURE_SZ);
          unsigned dig_capture_cnt = reg.read(DIG_CAPTURE_CNT);
          if(!isSimMode)
            VERBOSE_CHECK_EQUAL(dig_capture_sz, dig_capture_cnt);
        }
      }
      // Initialize after SiteSetRestore destructor restores ActiveSites
      VERBOSE(InitAtEndOfTestBlock());
    }
  }
}

//------------------------------------------------------------------------------
// Test that a capture:
// - Starts with unique number of points per channel (UTL_DSP_PR_START)
// - Does or does not time out appropriately (UTL_DSP_PR_WAIT)
// - Stops if still running (UTL_DSP_PR_STOP)
//------------------------------------------------------------------------------
TEST(CaptureStartWaitStop)
{
  PrintTestName();

  // Test constants
  PinML oddPinML  (Dig_OddA); // no need to test B pins
  PinML evenPinML (Dig_EvenA);
  PinML pinML(oddPinML + evenPinML);
  int numPins(pinML.GetNumPins()); // 2 pins

  StringS oddPinWaveNameS ("CaptureStartWaitStopOddPin");
  StringS evenPinWaveNameS("CaptureStartWaitStopEvenPin");

  FloatM sampleRateM(WDSP_DIG_SAMPLE_RATE_MIN);

  std::vector<WaitParams> waitParams = {
    // OddPinPoints, EvenPinPoints, OddPinWaitVal, EvenPinWaitVal  Comment
    {           111,           222,         false,          false, "No pins should timeout" },
    {     100000333,     100000444,    !isSimMode,     !isSimMode, "Both pins should timeout (on tester)" },
    {           111,     100000666,         false,     !isSimMode, "Only EvenPin should timeout (on tester)" },
    {     100000333,           111,    !isSimMode,          false, "Only OddPin should timeout (on tester)" }
  };

  // Test execution
  dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(50e-6)); // 100M at 1.8Gsps ~ 55.6ms, much greater than 50us

  for (auto waitParam : waitParams) {

    subTestHeader(waitParam.Comment);

    // DefineWaveform
    UnsignedM oddPinPointsM (waitParam.OddPinPoints);
    UnsignedM evenPinPointsM(waitParam.EvenPinPoints);

    DefineWaveform oddPinWaveform  (oddPinWaveNameS,  oddPinML,  oddPinPointsM,  sampleRateM);
    DefineWaveform evenPinWaveform (evenPinWaveNameS, evenPinML, evenPinPointsM, sampleRateM);

    StringM1D waveNameM1D(numPins);
    BoolM1D expWaitValM1D(numPins);
    for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
      SITE site(sItr.GetValue());
      waveNameM1D[site][0] = oddPinWaveNameS;
      waveNameM1D[site][1] = evenPinWaveNameS;
      expWaitValM1D[site][0] = waitParam.OddPinWaitVal;
      expWaitValM1D[site][1] = waitParam.EvenPinWaitVal;
    }

    // Prepare
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, waveNameM1D));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    // Capture
    BoolM1D actWaitValM1D(numPins);
    delayMgr->WaitForSystem();
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT,  pinML, actWaitValM1D));
    VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));
  }

  // Init Clock Subsystem
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test DIG_CAPTURE_CNT and DIG_CAPTURE_SZ
//------------------------------------------------------------------------------
TEST(CaptureCntSz)
{
  PrintTestName();

  // Test constants
  StringS waveNameS("CaptureSize");

  PinML pinML(Dig_OddA + Dig_EvenA);
  int numPins(pinML.GetNumPins());

  int captureSize(10000000);
  UnsignedM captureSizeM(captureSize); // 10M at 1.8Gsps ~ 5.6ms
  double sampleRate(WDSP_DIG_CONVERTER_RATE_MIN);
  FloatM sampleRateM(sampleRate);

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register& reg(hwc.getRegister());

  // DefineWaveform
  DefineWaveform defineWaveform (waveNameS, pinML, captureSizeM, sampleRateM);

  // Prepare
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

  // Set timeout just once for all tests
  bool isComplex(false);
  unsigned utpAverages(1);
  double timeOutSec = 1.25*GetCaptureTime(isComplex, utpAverages, captureSize, sampleRate); // 25% greater than expected capture time
  dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

  {
    subTestHeader("Don't allow capture to complete");

    // Capture Start, don't wait, and Stop
    delayMgr->WaitForSystem();
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
    // don't call UTL_DSP_PR_WAIT
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, pinML, UTL_GENERIC_STRUCT()));
    VERBOSE(TIME.Wait(10e-3)); // Wait more than enough time for it to complete to prove that UTL_DSP_PR_STOP stopped it.

    // Check DIG_CAPTURE_CNT
    const utl_IPinML iPinML = UTL_GetInternalPinML(pinML);
    for (utl_IPinMLIter pinItr = iPinML.Begin(); !pinItr.End(); ++pinItr) {
      reg.setResource((*pinItr).GetTesterBusResourceItem());
      unsigned dig_capture_sz  = reg.read(DIG_CAPTURE_SZ);
      unsigned dig_capture_cnt = reg.read(DIG_CAPTURE_CNT);
      if(!isSimMode)
        VERBOSE_CHECK(dig_capture_cnt < dig_capture_sz);
    }
  }

  {
    subTestHeader("Do allow capture to complete");

    // Capture Start, wait, and Stop
    delayMgr->WaitForSystem();
    BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT,  pinML, actWaitValM1D));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, pinML, UTL_GENERIC_STRUCT()));

    // Check DIG_CAPTURE_CNT
    const utl_IPinML iPinML = UTL_GetInternalPinML(pinML);
    for (utl_IPinMLIter pinItr = iPinML.Begin(); !pinItr.End(); ++pinItr) {
      reg.setResource((*pinItr).GetTesterBusResourceItem());
      unsigned dig_capture_sz  = reg.read(DIG_CAPTURE_SZ);
      unsigned dig_capture_cnt = reg.read(DIG_CAPTURE_CNT);
      if(!isSimMode)
        VERBOSE_CHECK_EQUAL(dig_capture_sz, dig_capture_cnt);
    }
  }
  // put back to initial state, init clk subsystem
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test overrange by forcing the overrange in the ADC
//------------------------------------------------------------------------------
TEST(Overrange)
{
  PrintTestName();

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

  PinML oddPinML(Dig_OddA); // no need to test B pins
  PinML evenPinML(Dig_EvenA); // no need to test B pins

  ForceAndCheckOverrange(oddPinML, hwc);
  ForceAndCheckOverrange(evenPinML, hwc);
  // put back to initial state, init clk subsystem
  // comment next statement out as it's already called at end of ForceAndCheckOverrange()
  // VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test ADC and Fpga overrange
// SPR179767 FPGAoverrangeHUT.docx
//------------------------------------------------------------------------------
TEST(FpgaOverrange)
{
  PrintTestName();

  // To force WDSP_DIG_PR_WAVEFORM_DATA::Read into non-sim logic
  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  // Constants and variables for all sub tests
  PinML pinML(Dig_OddA + Dig_EvenA);
  int numPins(pinML.GetNumPins());
  unsigned offset(0);
  UnsignedM offsetM(offset);
  unsigned captureSize(10000);
  unsigned loopCount(1);
  unsigned utpAverages(1);
  double converterRate(2.7e9);
  double NcoFreq(8.0e6);

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register& reg(hwc.getRegister());

  // Connect 100MHz internal test waveform
  const utl_IPinML iPinML = UTL_GetInternalPinML(pinML);
  Core::Resource pinRsrc(iPinML.GetFilteredTesterBusResource());
  InternalTestWaveform internalTestWaveform(hwc, pinRsrc); // Destructor disables it.

  {
    subTestHeader("Decimation 10 NCO On FPGA MaxCode Overrange");

    bool isComplex(true);
    UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
    StringS waveNameS("AdcAndFpgaOverrange");
    unsigned decimationRatio(10);

    DefineWaveform defineWaveform (waveNameS, pinML, captureSize, converterRate, decimationRatio, utpAverages, loopCount, complexOrReal);

    // Set timeout
    double sampleRate(converterRate/decimationRatio);
    double timeOutSec = 1.25*GetCaptureTime(isComplex, utpAverages, captureSize, sampleRate); // 25% greater than expected capture time
    dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

    // Program and connect NCO
    FloatM1D Carrier(numPins, NcoFreq);
    FloatM1D IF     (numPins, 0.0);
    UTL_DSP_DOWNCONVERSION_STRUCT st(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, st));

    // Program fir filter to reduce ADC Input.
    // This is suppose to persist until a PR_INITIALIZE at end of test.
    const unsigned arrSize(WDSP_DIG_FIR_FILTER_SAMPLES); // 48 coefficients per pin.
    FloatM2D dataM2DSet(numPins,arrSize);
    for(utl_IPinMLIter pItr = iPinML.Begin(); !pItr.End(); ++pItr) {
      SITE site((*pItr).GetSite());
      int pinIndex((*pItr).GetPinIndex());
      for(unsigned idx=0; idx < arrSize; ++idx) {
        dataM2DSet[site][pinIndex][idx] = intToDouble(firCoeffSet5[idx]);
      }
    }

    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER, pinML, BoolM1D(numPins, true)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER_LOAD, pinML, dataM2DSet));

    // Prepare
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    // Start, Wait, and Stop
    delayMgr->WaitForSystem();
    BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
    VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

    // Check that fpga input overrange is set
    for (utl_IPinMLIter pinItr = iPinML.Begin(); !pinItr.End(); ++pinItr) {
      reg.setResource((*pinItr).GetTesterBusResourceItem());

      // Verify the DIG_DSP bits are set
      unsigned expFpgaOverrange(DIG_DSP_ADC_MAX_CODE_DETECTED);
      unsigned actFpgaOverrange(reg.read(DIG_DSP) & (DIG_DSP_ADC_MAX_CODE_DETECTED | DIG_DSP_GAIN_2X_OVF_UNF));
      if(isSimMode) {
        actFpgaOverrange = DIG_DSP_ADC_MAX_CODE_DETECTED;
      }
      if (expFpgaOverrange != actFpgaOverrange) {
        CHECK_EQUAL(expFpgaOverrange, actFpgaOverrange);
        std::cout << (*pinItr).GetTesterBusResourceItem() << std::hex
                  << " expFpgaOverrange:0x" << expFpgaOverrange
                  << " actFpgaOverrange:0x" << actFpgaOverrange
                  << std::dec << std::endl << std::endl;
      }

      // Verify ADC Overrange bit not set
      unsigned expAdcOverrange(0);
      unsigned actAdcOverrange(reg.read(DIG_STATUS) & DIG_STATUS_ADC_OVERRANGE);
      if (expAdcOverrange != actAdcOverrange) {
        CHECK_EQUAL(expAdcOverrange, actAdcOverrange);
        std::cout << (*pinItr).GetTesterBusResourceItem() << std::hex
                  << " expAdcOverrange:0x" << expAdcOverrange
                  << " actAdcOverrange:0x" << actAdcOverrange
                  << std::dec << std::endl << std::endl;
      }

      // Verify the SAIL_STATUS bit is set
      // per segment register
      unsigned expSailStatus(SAIL_STATUS_OVERRANGE_DETECTED);
      unsigned actSailStatus(reg.read(SAIL_STATUS) & SAIL_STATUS_OVERRANGE_DETECTED);
      if(isSimMode) {
        actSailStatus = SAIL_STATUS_OVERRANGE_DETECTED;
      }
      if (expSailStatus != actSailStatus) {
        CHECK_EQUAL(expSailStatus, actSailStatus);
        std::cout << (*pinItr).GetTesterBusResourceItem() << std::hex
                  << " expSailStatus:0x" << expSailStatus
                  << " actSailStatus:0x" << actSailStatus
                  << std::dec << std::endl << std::endl;
      }
    }

    // Verify PR_OVERRANGE shows overrange detected
    {
      BoolM1D actOverrangeM1D(numPins);
      BoolM1D expOverrangeM1D(numPins, true);
      BoolM1D overrangeSimValueM1D(numPins, true);
      VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_OVERRANGE_FLAG, pinML, actOverrangeM1D, overrangeSimValueM1D));
      VERBOSE_CHECK(checkEqual(pinML, expOverrangeM1D, actOverrangeM1D));
    }

    BREAKPOINT("AfterTest", "Decimation 10 NCO On FPGA MaxCode and Overflow/Underflow Overrange", 1);

    // Disable Nco
    st.Task = UTL_DSP_DOWNCONVERSION_DISABLE_TASK;
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, st));

    // cleanup waveforms
    VERBOSE(InitAtEndOfTestBlock());
  }

  {
    subTestHeader("Decimation 20 NCO On No FPGA Overrange");

    bool isComplex(true);
    UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
    StringS waveNameS("NoFpgaOverrange");
    unsigned decimationRatio(20);

    DefineWaveform defineWaveform (waveNameS, pinML, captureSize, converterRate, decimationRatio, utpAverages, loopCount, complexOrReal);

    // Set timeout
    double sampleRate(converterRate/decimationRatio);
    double timeOutSec = 1.25*GetCaptureTime(isComplex, utpAverages, captureSize, sampleRate); // 25% greater than expected capture time
    dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

    // Program and connect NCO
    FloatM1D Carrier(numPins, NcoFreq);
    FloatM1D IF     (numPins, 0.0);
    UTL_DSP_DOWNCONVERSION_STRUCT st(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, st));

    // Prepare
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    // Start, Wait, and Stop
    delayMgr->WaitForSystem();
    BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
    VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

    // Check that overrange is not set
    for (utl_IPinMLIter pinItr = iPinML.Begin(); !pinItr.End(); ++pinItr) {
      reg.setResource((*pinItr).GetTesterBusResourceItem());

      // Werify the DIG_DSP bits are not set
      unsigned expFpgaOverrange(0);
      unsigned actFpgaOverrange(reg.read(DIG_DSP) & (DIG_DSP_ADC_MAX_CODE_DETECTED | DIG_DSP_GAIN_2X_OVF_UNF));
      if (expFpgaOverrange != actFpgaOverrange) {
        CHECK_EQUAL(expFpgaOverrange, actFpgaOverrange);
        std::cout << (*pinItr).GetTesterBusResourceItem() << std::hex
                  << " expFpgaOverrange:0x" << expFpgaOverrange
                  << " actFpgaOverrange:0x" << actFpgaOverrange
                  << std::dec << std::endl << std::endl;
      }

      // Verify ADC Overrange bit not set
      unsigned expAdcOverrange(0);
      unsigned actAdcOverrange(reg.read(DIG_STATUS) & DIG_STATUS_ADC_OVERRANGE);
      if (expAdcOverrange != actAdcOverrange) {
        CHECK_EQUAL(expAdcOverrange, actAdcOverrange);
        std::cout << (*pinItr).GetTesterBusResourceItem() << std::hex
                  << " expAdcOverrange:0x" << expAdcOverrange
                  << " actAdcOverrange:0x" << actAdcOverrange
                  << std::dec << std::endl << std::endl;
      }

      // Verify the SAIL_STATUS bit is not set
      // per segment register
      unsigned expSailStatus(0);
      unsigned actSailStatus(reg.read(SAIL_STATUS) & SAIL_STATUS_OVERRANGE_DETECTED);
      if (expSailStatus != actSailStatus) {
        CHECK_EQUAL(expSailStatus, actSailStatus);
        std::cout << (*pinItr).GetTesterBusResourceItem() << std::hex
                  << " expSailStatus:0x" << expSailStatus
                  << " actSailStatus:0x" << actSailStatus
                  << std::dec << std::endl << std::endl;
      }
    }

    // Verify PR_OVERRANGE shows overrange not detected
    {
      BoolM1D actOverrangeM1D(numPins);
      BoolM1D expOverrangeM1D(numPins, false);
      BoolM1D overrangeSimValueM1D(numPins, false);
      VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_OVERRANGE_FLAG, pinML, actOverrangeM1D, overrangeSimValueM1D));
      VERBOSE_CHECK(checkEqual(pinML, expOverrangeM1D, actOverrangeM1D));
    }

    BREAKPOINT("AfterTest", "Decimation 20 NCO On No FPGA Overrange", 1);

    subTestHeader("Decimation 20 NCO On Force ADC Gain, Clear Fpga 2x Gain, Verify MaxCode Overrange");

    // Prepare
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    hwc.usDelay().wait(); // Assure we wait for any backgrounded activity before talking directly to the WDSP.
    // Force ADC 6dB gain
    unsigned int ddcCtrlAddr(0);
    for (Core::RsrcItemIter rsrcItr(pinRsrc); !rsrcItr.atEnd(); ++rsrcItr) {
      int slot = rsrcItr.getSlotId();
      std::string adcRsrcName, adcRegbusName;
      int chan(WDSPConfigSupport::getAdcRsrcStrFromRelId(rsrcItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName));
      Core::Resource adcRsrc(adcRsrcName);
      reg.setResource(adcRsrc);
      if (chan & 1) { // Chan 1 or 3
        ddcCtrlAddr =  DDC_0_CTRL;
      } else { // Chan 2 or 4
        ddcCtrlAddr =  DDC_1_CTRL;
      }
      unsigned int oldVal = reg.read(ddcCtrlAddr);
      unsigned int writeVal = (oldVal | DDC_6DB_GAIN_SELECT) ;
      reg.write(ddcCtrlAddr, writeVal);
    }

    // Clear the FPGA 2X gain bit
    for (Core::SegmentRsrcIter segIter(pinRsrc); !segIter.atEnd(); ++segIter) {
      reg.setResource(*segIter);
      reg.write(DIG_DSP, DIG_DSP_GAIN_2X_WE);
    }

    // Start, Wait, and Stop
    delayMgr->WaitForSystem();
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
    VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

    // Check that fpga MaxCode overrange is set but not Overflow/Underflow overrange.
    for (utl_IPinMLIter pinItr = iPinML.Begin(); !pinItr.End(); ++pinItr) {
      reg.setResource((*pinItr).GetTesterBusResourceItem());

      // Werify the DIG_DSP bits are set
      unsigned expFpgaOverrange(DIG_DSP_ADC_MAX_CODE_DETECTED);
      unsigned actFpgaOverrange(reg.read(DIG_DSP) & (DIG_DSP_ADC_MAX_CODE_DETECTED | DIG_DSP_GAIN_2X_OVF_UNF));
      if(isSimMode) {
        actFpgaOverrange = DIG_DSP_ADC_MAX_CODE_DETECTED;
      }
      if (expFpgaOverrange != actFpgaOverrange) {
        CHECK_EQUAL(expFpgaOverrange, actFpgaOverrange);
        std::cout << (*pinItr).GetTesterBusResourceItem() << std::hex
                  << " expFpgaOverrange:0x" << expFpgaOverrange
                  << " actFpgaOverrange:0x" << actFpgaOverrange
                  << std::dec << std::endl << std::endl;
      }

      // Verify ADC Overrange bit not set
      unsigned expAdcOverrange(0);
      unsigned actAdcOverrange(reg.read(DIG_STATUS) & DIG_STATUS_ADC_OVERRANGE);
      if (expAdcOverrange != actAdcOverrange) {
        CHECK_EQUAL(expAdcOverrange, actAdcOverrange);
        std::cout << (*pinItr).GetTesterBusResourceItem() << std::hex
                  << " expAdcOverrange:0x" << expAdcOverrange
                  << " actAdcOverrange:0x" << actAdcOverrange
                  << std::dec << std::endl << std::endl;
      }

      // Verify the SAIL_STATUS bit is set
      // per segment register
      unsigned expSailStatus(SAIL_STATUS_OVERRANGE_DETECTED);
      unsigned actSailStatus(reg.read(SAIL_STATUS) & SAIL_STATUS_OVERRANGE_DETECTED);
      if(isSimMode) {
        actSailStatus = SAIL_STATUS_OVERRANGE_DETECTED;
      }
      if (expSailStatus != actSailStatus) {
        CHECK_EQUAL(expSailStatus, actSailStatus);
        std::cout << (*pinItr).GetTesterBusResourceItem() << std::hex
                  << " expSailStatus:0x" << expSailStatus
                  << " actSailStatus:0x" << actSailStatus
                  << std::dec << std::endl << std::endl;
      }
    }

    // Verify PR_OVERRANGE shows overrange detected
    {
      BoolM1D actOverrangeM1D(numPins);
      BoolM1D expOverrangeM1D(numPins, true);
      BoolM1D overrangeSimValueM1D(numPins, true);
      VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_OVERRANGE_FLAG, pinML, actOverrangeM1D, overrangeSimValueM1D));
      VERBOSE_CHECK(checkEqual(pinML, expOverrangeM1D, actOverrangeM1D));
    }

    BREAKPOINT("AfterTest", "Decimation 20 NCO On Force ADC Gain, Clear Fpga 2x Gain, Verify MaxCode Overrange", 1);

    // Disable Nco
    st.Task = UTL_DSP_DOWNCONVERSION_DISABLE_TASK;
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, st));

    // cleanup waveforms
    VERBOSE(InitAtEndOfTestBlock());
  }

  {
    subTestHeader("Decimation 10, No NCO, No FPGA Overrange");

    bool isComplex(false);
    UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
    StringS waveNameS("NoNcoDec10Overrange");
    unsigned decimationRatio(10);

    DefineWaveform defineWaveform (waveNameS, pinML, captureSize, converterRate, decimationRatio, utpAverages, loopCount, complexOrReal);

    // Set timeout
    double sampleRate(converterRate/decimationRatio);
    double timeOutSec = 1.25*GetCaptureTime(isComplex, utpAverages, captureSize, sampleRate); // 25% greater than expected capture time
    dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

    // Prepare
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    // Start, Wait, and Stop
    delayMgr->WaitForSystem();
    BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
    VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

    // Check that overrange is not set
    for (utl_IPinMLIter pinItr = iPinML.Begin(); !pinItr.End(); ++pinItr) {
      reg.setResource((*pinItr).GetTesterBusResourceItem());

      // Werify the DIG_DSP bits are not set
      unsigned expFpgaOverrange(0);
      unsigned actFpgaOverrange(reg.read(DIG_DSP) & (DIG_DSP_ADC_MAX_CODE_DETECTED | DIG_DSP_GAIN_2X_OVF_UNF));
      if (expFpgaOverrange != actFpgaOverrange) {
        CHECK_EQUAL(expFpgaOverrange, actFpgaOverrange);
        std::cout << (*pinItr).GetTesterBusResourceItem() << std::hex
                  << " expFpgaOverrange:0x" << expFpgaOverrange
                  << " actFpgaOverrange:0x" << actFpgaOverrange
                  << std::dec << std::endl << std::endl;
      }

      // Verify ADC Overrange bit not set
      unsigned expAdcOverrange(0);
      unsigned actAdcOverrange(reg.read(DIG_STATUS) & DIG_STATUS_ADC_OVERRANGE);
      if (expAdcOverrange != actAdcOverrange) {
        CHECK_EQUAL(expAdcOverrange, actAdcOverrange);
        std::cout << (*pinItr).GetTesterBusResourceItem() << std::hex
                  << " expAdcOverrange:0x" << expAdcOverrange
                  << " actAdcOverrange:0x" << actAdcOverrange
                  << std::dec << std::endl << std::endl;
      }

      // Verify the SAIL_STATUS bit is not set
      // per segment register
      unsigned expSailStatus(0);
      unsigned actSailStatus(reg.read(SAIL_STATUS) & SAIL_STATUS_OVERRANGE_DETECTED);
      if (expSailStatus != actSailStatus) {
        CHECK_EQUAL(expSailStatus, actSailStatus);
        std::cout << (*pinItr).GetTesterBusResourceItem() << std::hex
                  << " expSailStatus:0x" << expSailStatus
                  << " actSailStatus:0x" << actSailStatus
                  << std::dec << std::endl << std::endl;
      }
    }

    // Verify PR_OVERRANGE shows overrange not detected
    {
      BoolM1D actOverrangeM1D(numPins);
      BoolM1D expOverrangeM1D(numPins, false);
      BoolM1D overrangeSimValueM1D(numPins, false);
      VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_OVERRANGE_FLAG, pinML, actOverrangeM1D, overrangeSimValueM1D));
      VERBOSE_CHECK(checkEqual(pinML, expOverrangeM1D, actOverrangeM1D));
    }

    BREAKPOINT("AfterTest", "Decimation 10, No NCO, No FPGA Overrange", 1);

    subTestHeader("Decimation 10, No NCO, Force ADC Gain, Verify MaxCode Overrange");

    // Prepare
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    hwc.usDelay().wait(); // Assure we wait for any backgrounded activity before talking directly to the WDSP.
    // Force ADC 6dB gain
    unsigned int ddcCtrlAddr(0);
    for (Core::RsrcItemIter rsrcItr(pinRsrc); !rsrcItr.atEnd(); ++rsrcItr) {
      int slot = rsrcItr.getSlotId();
      std::string adcRsrcName, adcRegbusName;
      int chan(WDSPConfigSupport::getAdcRsrcStrFromRelId(rsrcItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName));
      Core::Resource adcRsrc(adcRsrcName);
      reg.setResource(adcRsrc);
      if (chan & 1) { // Chan 1 or 3
        ddcCtrlAddr =  DDC_0_CTRL;
      } else { // Chan 2 or 4
        ddcCtrlAddr =  DDC_1_CTRL;
      }
      unsigned int oldVal = reg.read(ddcCtrlAddr);
      unsigned int writeVal = (oldVal | DDC_6DB_GAIN_SELECT) ;
      reg.write(ddcCtrlAddr, writeVal);
    }

    // Clear the FPGA 2X gain bit
    for (Core::SegmentRsrcIter segIter(pinRsrc); !segIter.atEnd(); ++segIter) {
      reg.setResource(*segIter);
      reg.write(DIG_DSP, DIG_DSP_GAIN_2X_WE);
    }

    // Start, Wait, and Stop
    delayMgr->WaitForSystem();
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
    VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

    // Check that fpga input overrange is set
    for (utl_IPinMLIter pinItr = iPinML.Begin(); !pinItr.End(); ++pinItr) {
      reg.setResource((*pinItr).GetTesterBusResourceItem());

      // Werify the DIG_DSP bits are set
      unsigned expFpgaOverrange(DIG_DSP_ADC_MAX_CODE_DETECTED);
      unsigned actFpgaOverrange(reg.read(DIG_DSP) & (DIG_DSP_ADC_MAX_CODE_DETECTED | DIG_DSP_GAIN_2X_OVF_UNF));
      if(isSimMode) {
        actFpgaOverrange = DIG_DSP_ADC_MAX_CODE_DETECTED;
      }
      if (expFpgaOverrange != actFpgaOverrange) {
        CHECK_EQUAL(expFpgaOverrange, actFpgaOverrange);
        std::cout << (*pinItr).GetTesterBusResourceItem() << std::hex
                  << " expFpgaOverrange:0x" << expFpgaOverrange
                  << " actFpgaOverrange:0x" << actFpgaOverrange
                  << std::dec << std::endl << std::endl;
      }

      // Verify ADC Overrange bit not set
      unsigned expAdcOverrange(0);
      unsigned actAdcOverrange(reg.read(DIG_STATUS) & DIG_STATUS_ADC_OVERRANGE);
      if (expAdcOverrange != actAdcOverrange) {
        CHECK_EQUAL(expAdcOverrange, actAdcOverrange);
        std::cout << (*pinItr).GetTesterBusResourceItem() << std::hex
                  << " expAdcOverrange:0x" << expAdcOverrange
                  << " actAdcOverrange:0x" << actAdcOverrange
                  << std::dec << std::endl << std::endl;
      }

      // Verify the SAIL_STATUS bit is set
      // per segment register
      unsigned expSailStatus(SAIL_STATUS_OVERRANGE_DETECTED);
      unsigned actSailStatus(reg.read(SAIL_STATUS) & SAIL_STATUS_OVERRANGE_DETECTED);
      if(isSimMode) {
        actSailStatus = SAIL_STATUS_OVERRANGE_DETECTED;
      }
      if (expSailStatus != actSailStatus) {
        CHECK_EQUAL(expSailStatus, actSailStatus);
        std::cout << (*pinItr).GetTesterBusResourceItem() << std::hex
                  << " expSailStatus:0x" << expSailStatus
                  << " actSailStatus:0x" << actSailStatus
                  << std::dec << std::endl << std::endl;
      }
    }

    // Verify PR_OVERRANGE shows overrange detected
    {
      BoolM1D actOverrangeM1D(numPins);
      BoolM1D expOverrangeM1D(numPins, true);
      BoolM1D overrangeSimValueM1D(numPins, true);
      VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_OVERRANGE_FLAG, pinML, actOverrangeM1D, overrangeSimValueM1D));
      VERBOSE_CHECK(checkEqual(pinML, expOverrangeM1D, actOverrangeM1D));
    }

    BREAKPOINT("AfterTest", "Decimation 10, No NCO, Force ADC Gain, Verify MaxCode Overrange", 1);

    // cleanup waveforms
    VERBOSE(InitAtEndOfTestBlock());
  }

  {
    subTestHeader("Decimation 20, No NCO, No FPGA Overrange");

    bool isComplex(false);
    UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
    StringS waveNameS("NoNcoDec20Overrange");
    unsigned decimationRatio(20);

    DefineWaveform defineWaveform (waveNameS, pinML, captureSize, converterRate, decimationRatio, utpAverages, loopCount, complexOrReal);

    // Set timeout
    double sampleRate(converterRate/decimationRatio);
    double timeOutSec = 1.25*GetCaptureTime(isComplex, utpAverages, captureSize, sampleRate); // 25% greater than expected capture time
    dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

    // Prepare
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    // Start, Wait, and Stop
    delayMgr->WaitForSystem();
    BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
    VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

    // Check that overrange is not set
    for (utl_IPinMLIter pinItr = iPinML.Begin(); !pinItr.End(); ++pinItr) {
      reg.setResource((*pinItr).GetTesterBusResourceItem());

      // Werify the DIG_DSP bits are not set
      unsigned expFpgaOverrange(0);
      unsigned actFpgaOverrange(reg.read(DIG_DSP) & (DIG_DSP_ADC_MAX_CODE_DETECTED | DIG_DSP_GAIN_2X_OVF_UNF));
      if (expFpgaOverrange != actFpgaOverrange) {
        CHECK_EQUAL(expFpgaOverrange, actFpgaOverrange);
        std::cout << (*pinItr).GetTesterBusResourceItem() << std::hex
                  << " expFpgaOverrange:0x" << expFpgaOverrange
                  << " actFpgaOverrange:0x" << actFpgaOverrange
                  << std::dec << std::endl << std::endl;
      }

      // Verify ADC Overrange bit not set
      unsigned expAdcOverrange(0);
      unsigned actAdcOverrange(reg.read(DIG_STATUS) & DIG_STATUS_ADC_OVERRANGE);
      if (expAdcOverrange != actAdcOverrange) {
        CHECK_EQUAL(expAdcOverrange, actAdcOverrange);
        std::cout << (*pinItr).GetTesterBusResourceItem() << std::hex
                  << " expAdcOverrange:0x" << expAdcOverrange
                  << " actAdcOverrange:0x" << actAdcOverrange
                  << std::dec << std::endl << std::endl;
      }

      // Verify the SAIL_STATUS bit is not set
      // per segment register
      unsigned expSailStatus(0);
      unsigned actSailStatus(reg.read(SAIL_STATUS) & SAIL_STATUS_OVERRANGE_DETECTED);
       if (expSailStatus != actSailStatus) {
        CHECK_EQUAL(expSailStatus, actSailStatus);
        std::cout << (*pinItr).GetTesterBusResourceItem() << std::hex
                  << " expSailStatus:0x" << expSailStatus
                  << " actSailStatus:0x" << actSailStatus
                  << std::dec << std::endl << std::endl;
      }
   }

    // Verify PR_OVERRANGE shows overrange not detected
    {
      BoolM1D actOverrangeM1D(numPins);
      BoolM1D expOverrangeM1D(numPins, false);
      BoolM1D overrangeSimValueM1D(numPins, false);
      VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_OVERRANGE_FLAG, pinML, actOverrangeM1D, overrangeSimValueM1D));
      VERBOSE_CHECK(checkEqual(pinML, expOverrangeM1D, actOverrangeM1D));
    }

    BREAKPOINT("AfterTest", "Decimation 20, No NCO, No FPGA Overrange", 1);

    subTestHeader("Decimation 20, No NCO, Force ADC Gain, Verify MaxCode");

    // Prepare
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    hwc.usDelay().wait(); // Assure we wait for any backgrounded activity before talking directly to the WDSP.
    // Force ADC 6dB gain
    unsigned int ddcCtrlAddr(0);
    for (Core::RsrcItemIter rsrcItr(pinRsrc); !rsrcItr.atEnd(); ++rsrcItr) {
      int slot = rsrcItr.getSlotId();
      std::string adcRsrcName, adcRegbusName;
      int chan(WDSPConfigSupport::getAdcRsrcStrFromRelId(rsrcItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName));
      Core::Resource adcRsrc(adcRsrcName);
      reg.setResource(adcRsrc);
      if (chan & 1) { // Chan 1 or 3
        ddcCtrlAddr =  DDC_0_CTRL;
      } else { // Chan 2 or 4
        ddcCtrlAddr =  DDC_1_CTRL;
      }
      unsigned int oldVal = reg.read(ddcCtrlAddr);
      unsigned int writeVal = (oldVal | DDC_6DB_GAIN_SELECT) ;
      reg.write(ddcCtrlAddr, writeVal);
    }

    // Clear the FPGA 2X gain bit
    for (Core::SegmentRsrcIter segIter(pinRsrc); !segIter.atEnd(); ++segIter) {
      reg.setResource(*segIter);
      reg.write(DIG_DSP, DIG_DSP_GAIN_2X_WE);
    }

    // Start, Wait, and Stop
    delayMgr->WaitForSystem();
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
    VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

    // Check that fpga input overrange is set
    for (utl_IPinMLIter pinItr = iPinML.Begin(); !pinItr.End(); ++pinItr) {
      reg.setResource((*pinItr).GetTesterBusResourceItem());

      // Werify the DIG_DSP bits are set
      unsigned expFpgaOverrange(DIG_DSP_ADC_MAX_CODE_DETECTED);
      unsigned actFpgaOverrange(reg.read(DIG_DSP) & (DIG_DSP_ADC_MAX_CODE_DETECTED | DIG_DSP_GAIN_2X_OVF_UNF));
      if(isSimMode) {
        actFpgaOverrange = DIG_DSP_ADC_MAX_CODE_DETECTED;
      }
      if (expFpgaOverrange != actFpgaOverrange) {
        CHECK_EQUAL(expFpgaOverrange, actFpgaOverrange);
        std::cout << (*pinItr).GetTesterBusResourceItem() << std::hex
                  << " expFpgaOverrange:0x" << expFpgaOverrange
                  << " actFpgaOverrange:0x" << actFpgaOverrange
                  << std::dec << std::endl << std::endl;
      }

      // Verify ADC Overrange bit not set
      unsigned expAdcOverrange(0);
      unsigned actAdcOverrange(reg.read(DIG_STATUS) & DIG_STATUS_ADC_OVERRANGE);
      if (expAdcOverrange != actAdcOverrange) {
        CHECK_EQUAL(expAdcOverrange, actAdcOverrange);
        std::cout << (*pinItr).GetTesterBusResourceItem() << std::hex
                  << " expAdcOverrange:0x" << expAdcOverrange
                  << " actAdcOverrange:0x" << actAdcOverrange
                  << std::dec << std::endl << std::endl;
      }

      // Verify the SAIL_STATUS bit is set
      // per segment register
      unsigned expSailStatus(SAIL_STATUS_OVERRANGE_DETECTED);
      unsigned actSailStatus(reg.read(SAIL_STATUS) & SAIL_STATUS_OVERRANGE_DETECTED);
      if(isSimMode) {
        actSailStatus = SAIL_STATUS_OVERRANGE_DETECTED;
      }
      if (expSailStatus != actSailStatus) {
        CHECK_EQUAL(expSailStatus, actSailStatus);
        std::cout << (*pinItr).GetTesterBusResourceItem() << std::hex
                  << " expSailStatus:0x" << expSailStatus
                  << " actSailStatus:0x" << actSailStatus
                  << std::dec << std::endl << std::endl;
      }
    }

    // Verify PR_OVERRANGE shows overrange detected
    {
      BoolM1D actOverrangeM1D(numPins);
      BoolM1D expOverrangeM1D(numPins, true);
      BoolM1D overrangeSimValueM1D(numPins, true);
      VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_OVERRANGE_FLAG, pinML, actOverrangeM1D, overrangeSimValueM1D));
      VERBOSE_CHECK(checkEqual(pinML, expOverrangeM1D, actOverrangeM1D));
    }

    BREAKPOINT("AfterTest", "Decimation 20, No NCO, Force ADC Gain, Verify MaxCode", 1);

    // cleanup waveforms
    VERBOSE(InitAtEndOfTestBlock());
  }

  {
    //cleanup
    subTestHeader("INITIALIZE To Clear Overrange");

    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1));

    subTestHeader("After INITIALIZE");

    // Check that overrange is not set
    for (utl_IPinMLIter pinItr = iPinML.Begin(); !pinItr.End(); ++pinItr) {
      reg.setResource((*pinItr).GetTesterBusResourceItem());

      // Werify the DIG_DSP bits are not set
      unsigned expFpgaOverrange(0);
      unsigned actFpgaOverrange(reg.read(DIG_DSP) & (DIG_DSP_ADC_MAX_CODE_DETECTED | DIG_DSP_GAIN_2X_OVF_UNF));
      if (expFpgaOverrange != actFpgaOverrange) {
        CHECK_EQUAL(expFpgaOverrange, actFpgaOverrange);
        std::cout << (*pinItr).GetTesterBusResourceItem() << std::hex
                  << " expFpgaOverrange:0x" << expFpgaOverrange
                  << " actFpgaOverrange:0x" << actFpgaOverrange
                  << std::dec << std::endl << std::endl;
      }

      // Verify ADC Overrange bit not set
      unsigned expAdcOverrange(0);
      unsigned actAdcOverrange(reg.read(DIG_STATUS) & DIG_STATUS_ADC_OVERRANGE);
      if (expAdcOverrange != actAdcOverrange) {
        CHECK_EQUAL(expAdcOverrange, actAdcOverrange);
        std::cout << (*pinItr).GetTesterBusResourceItem() << std::hex
                  << " expAdcOverrange:0x" << expAdcOverrange
                  << " actAdcOverrange:0x" << actAdcOverrange
                  << std::dec << std::endl << std::endl;
      }


      // Verify the SAIL_STATUS bit is not set
      // per segment register
      unsigned expSailStatus(0);
      unsigned actSailStatus(reg.read(SAIL_STATUS) & SAIL_STATUS_OVERRANGE_DETECTED);
      if (expSailStatus != actSailStatus) {
        CHECK_EQUAL(expSailStatus, actSailStatus);
        std::cout << (*pinItr).GetTesterBusResourceItem() << std::hex
                  << " expSailStatus:0x" << expSailStatus
                  << " actSailStatus:0x" << actSailStatus
                  << std::dec << std::endl << std::endl;
      }
    }

    // Verify PR_OVERRANGE shows overrange not detected
    {
      BoolM1D actOverrangeM1D(numPins);
      BoolM1D expOverrangeM1D(numPins, false);
      BoolM1D overrangeSimValueM1D(numPins, false);
      VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_OVERRANGE_FLAG, pinML, actOverrangeM1D, overrangeSimValueM1D));
      VERBOSE_CHECK(checkEqual(pinML, expOverrangeM1D, actOverrangeM1D));
    }

    BREAKPOINT("AfterTest", "After INITIALIZE", 1);
  }
}

//------------------------------------------------------------------------------
// ReadRaw - Test UTL_DSP_PR_WAVEFORM_READ and UTL_DSP_PR_WAVEFORM_DATA
//------------------------------------------------------------------------------
TEST(ReadRaw)
{
  PrintTestName();

  int memCaptureSize(MEMDAT_DEPTH_SIM); // 65536 mem locations (max for simulation).
  int memReadSize   (MEMDAT_DEPTH_SIM);
  int memOffset(0);
  bool captureCsv(false);
  bool checkClose(true);
  double sampleRate(WDSP_DIG_SAMPLE_RATE_DEF);

  // Get opvar values for this test
  memCaptureSize = intVar ("ReadRaw_MemCaptureSize",    memCaptureSize);
  memReadSize    = intVar ("ReadRaw_MemReadSize",       memReadSize);
  memOffset      = intVar ("ReadRaw_MemOffsetLocation", memOffset);
  captureCsv     = boolVar("ReadRaw_CaptureToCsv",      captureCsv);
  checkClose     = boolVar("ReadRaw_CheckClose",        checkClose);

  CHECK((memReadSize + memOffset) <= memCaptureSize);

  if ((memReadSize + memOffset) > memCaptureSize) {
    std::cout << "memReadSize + MemOffset (" << memReadSize << " + " << memOffset << " = " << (memReadSize + memOffset) << ")"
              << " must be less than or equal to captureSize " << memCaptureSize
              << ". Test not executed." << std::endl;
    return;
  }

  // DefineWaveform just once for all sub tests
  StringS waveNameS("ReadRaw");
  PinML pinML(Dig_A);
  FloatM sampleRateM(sampleRate);
  UnsignedM decimationRatioM(1);
  unsigned utpAverages(1);
  UnsignedM utpAveragesM(utpAverages);
  UnsignedM loopCountM(1);
  UTL_COMPLEX_OR_REAL complexOrReal(UTL_REAL);
  DefineWaveform defineWaveform (waveNameS, pinML, memCaptureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
  UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));
  VERBOSE_CHECK(waveform != NULL);

  // Prepare just once for all sub tests
  int numPins(pinML.GetNumPins());
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

  // Set timeout just once for all tests
  bool isComplex(false);
  double timeOutSec = 1.25*GetCaptureTime(isComplex, utpAverages, memCaptureSize, sampleRate); // 25% greater than expected capture time
  dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

  BREAKPOINT("AfterTest", "ReadRaw After PREPARE", 1);

  //------------------------------------------------------------------------------
  {
    ExecutionTime executionTime("ReadRaw for 4 pins");

    RestoreForceHwRead restoreForceHwRead;
    WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

    // wdsp
    // pin               SITE_1          SITE_2          SITE_3          SITE_4
    // ---------- --------------  --------------  --------------  --------------
    // Dig_OddA;  @Slot0.DIG_1_A; @Slot0.DIG_3_A; @Slot1.DIG_1_A; @Slot1.DIG_3_A;
    // Dig_OddB;  @Slot0.DIG_1_B; @Slot0.DIG_3_B; @Slot1.DIG_1_B; @Slot1.DIG_3_B;
    // Dig_EvenA; @Slot0.DIG_2_A; @Slot0.DIG_4_A; @Slot1.DIG_2_A; @Slot1.DIG_4_A;
    // Dig_EvenB; @Slot0.DIG_2_B; @Slot0.DIG_4_B; @Slot1.DIG_2_B; @Slot1.DIG_4_B;

    unsigned offset(memOffset);
    unsigned readSize(memReadSize);
    UnsignedM offsetM(offset);

    for (int pin_index(0); pin_index < numPins; ++pin_index) {

      // Start, Wait, and Stop to set DIG_CAPTURE_CNT
      delayMgr->WaitForSystem();
      BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
      VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
      VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

      // Check that overrange is not set
      BoolM1D overrangeM1D(numPins);
      BoolM1D overrangeSimValueM1D(numPins, false);
      VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_OVERRANGE_FLAG, pinML, overrangeM1D, overrangeSimValueM1D));
      VERBOSE_CHECK(checkEqual(pinML, false, overrangeM1D));

      // Fill capture memory with known values
      LoadCaptureMemory loadCaptureMemory(memCaptureSize); // hardcoded to use allDigPins
      FloatM2D dataM2DLoaded (loadCaptureMemory.dataM2DLoaded);

      // ReadRaw
      FloatM1D dataM1DExp(dataM2DLoaded[pin_index].Slice(offset, offset+readSize - 1));
      FloatM2D dataM2DAct(numPins, readSize, -999.0);
      VERBOSE(ReadRaw(pinML[pin_index], waveform, offsetM, readSize, dataM2DAct, pin_index));
      if(checkClose)
        VERBOSE_CHECK(checkClosePinM(pinML[pin_index], dataM1DExp, dataM2DAct[pin_index], 1e-9));

      if (captureCsv) {
        dataM2DAct.SetPrecision(10);
        dataM1DExp.SetPrecision(10);
        std::ostringstream filename;
        filename << "/tmp/ReadRaw_4_pins_idx_" << pin_index << ".csv";
        DumpCapture(dataM2DAct[pin_index], dataM1DExp, filename.str().c_str());
      }

      BREAKPOINT("AfterTest", "ReadRaw After ReadRaw", 1);
    }
  }

  // put back to initial state, init clk subsystem
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// ReadRaw - Test UTL_DSP_PR_WAVEFORM_READ and UTL_DSP_PR_WAVEFORM_DATA
//------------------------------------------------------------------------------
namespace {
  using LTXC::DataBuffer;

  class BufferExecHUT : public DataBuffer::BufferExec {
    unsigned int maxCount;
  public:
    BufferExecHUT(char const *execName) :
      DataBuffer::BufferExec(execName), maxCount(0) {
    }
    unsigned int getMaxCount() {
      return maxCount;
    }
    void resetMaxCount() { // reset maxCount to process another pin
      maxCount = 0;
    }
    // 1. user implements calculation code in self-contained and reentrant userCode()
    void userCode(DataBuffer::BufferHandle &captureh) {
      if (captureh.isDbl()) { // store result in separate buffNameResult
#ifdef WDSP_DEBUG_BUFF
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
#endif
        double const *capturePtr(captureh.getConstDblArray());
        if (capturePtr) {
   	      unsigned int loopCount(0);
          unsigned long long const sliceSize(captureh.getSliceSize()); // 64k*1
          unsigned long long const samplesMin(1<<14); // 16k
          unsigned long long samplesAvail(0), samplesRequest(0);
          do {
            samplesRequest = samplesAvail + samplesMin;
            if (samplesRequest > sliceSize)
              samplesRequest = sliceSize;
            samplesAvail = captureh.waitForAvailable(samplesRequest, 100e-3, true);
	        loopCount++;
#ifdef WDSP_DEBUG_BUFF
            hwc.getCOut() << std::endl << "***samplesRequest = " << samplesRequest<<" samplesAvail = "<<samplesAvail;
#endif
            if (samplesAvail < samplesRequest) {
#ifdef WDSP_DEBUG_BUFF
              hwc.getCOut() << " *F* timedout,"<< std::endl;
#endif
              return; // timeout for the slice
            }
          } while (samplesRequest < sliceSize);
	      if (loopCount > maxCount)
	        maxCount = loopCount;
	    }
      }
    }

  private:
  };
}

TEST(ReadRawDataBuff)
{
  PrintTestName();

  int memCaptureSize(MEMDAT_DEPTH_SIM); // 65536 mem locations (max for simulation).
  int memReadSize   (MEMDAT_DEPTH_SIM);
  int memOffset(0);
  bool captureCsv(false);
  bool checkClose(true);
  double sampleRate(WDSP_DIG_SAMPLE_RATE_DEF);

  // Get opvar values for this test
  memCaptureSize = intVar ("ReadRaw_MemCaptureSize",    memCaptureSize) * 16; // Make it larger so we can capture minimum number of loops
  memReadSize    = intVar ("ReadRaw_MemReadSize",       memReadSize) * 16;
  memOffset      = intVar ("ReadRaw_MemOffsetLocation", memOffset);
  captureCsv     = boolVar("ReadRaw_CaptureToCsv",      captureCsv);
  checkClose     = boolVar("ReadRaw_CheckClose",        checkClose);

  CHECK((memReadSize + memOffset) <= memCaptureSize);

  if ((memReadSize + memOffset) > memCaptureSize) {
    std::cout << "memReadSize + MemOffset (" << memReadSize << " + " << memOffset << " = " << (memReadSize + memOffset) << ")"
              << " must be less than or equal to captureSize " << memCaptureSize
              << ". Test not executed." << std::endl;
    return;
  }

  // DefineWaveform just once for all sub tests
  StringS waveNameS("ReadRaw");
  StringS execNameS("execDiff");
  //  PinML tmpML(Dig_OddA);
  //  PinML pinML(Dig_OddA);
  PinML pinML(Dig_A);
  FloatM sampleRateM(sampleRate);
  UnsignedM decimationRatioM(1);
  unsigned utpAverages(1);
  UnsignedM utpAveragesM(utpAverages);
  UnsignedM loopCountM(1);
  UTL_COMPLEX_OR_REAL complexOrReal(UTL_REAL);
  BufferExecHUT execDiff(execNameS);
  // 2. user defines a named CaptureBuffer with associated pins
  VERBOSE(DATABUFF.Create(waveNameS));
  // 3. user assigns a named ExecObject to the named CaptureBuffer
  VERBOSE(DATABUFF.AssignExecObject(waveNameS, execNameS, DATABUFF_PER_PIN));

  DefineWaveform defineWaveform (waveNameS, pinML, memCaptureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
  UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));
  VERBOSE_CHECK(waveform != NULL);

  // Prepare just once for all sub tests
  int numPins(pinML.GetNumPins());
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

  // Set timeout just once for all tests
  bool isComplex(false);
  double timeOutSec = 1.25*GetCaptureTime(isComplex, utpAverages, memCaptureSize, sampleRate); // 25% greater than expected capture time
  dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

  BREAKPOINT("AfterTest", "ReadRawDataBuff After PREPARE", 1);

  //------------------------------------------------------------------------------
  {
    ExecutionTime executionTime("ReadRawDataBuff for 4 pins");

    RestoreForceHwRead restoreForceHwRead;
    WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

    // wdsp
    // pin               SITE_1          SITE_2          SITE_3          SITE_4
    // ---------- --------------  --------------  --------------  --------------
    // Dig_OddA;  @Slot0.DIG_1_A; @Slot0.DIG_3_A; @Slot1.DIG_1_A; @Slot1.DIG_3_A;
    // Dig_OddB;  @Slot0.DIG_1_B; @Slot0.DIG_3_B; @Slot1.DIG_1_B; @Slot1.DIG_3_B;
    // Dig_EvenA; @Slot0.DIG_2_A; @Slot0.DIG_4_A; @Slot1.DIG_2_A; @Slot1.DIG_4_A;
    // Dig_EvenB; @Slot0.DIG_2_B; @Slot0.DIG_4_B; @Slot1.DIG_2_B; @Slot1.DIG_4_B;

    unsigned offset(memOffset);
    unsigned readSize(memReadSize);
    UnsignedM offsetM(offset);
    FloatM2D dataM2DAct(numPins, readSize);


    // Start, Wait, and Stop to set DIG_CAPTURE_CNT
    dataM2DAct = -999.0;
    delayMgr->WaitForSystem();
    BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
    VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

    // Check that overrange is not set
    BoolM1D overrangeM1D(numPins);
    BoolM1D overrangeSimValueM1D(numPins, false);
    VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_OVERRANGE_FLAG, pinML, overrangeM1D, overrangeSimValueM1D));
    VERBOSE_CHECK(checkEqual(pinML, false, overrangeM1D));

    // Fill capture memory with known values
    LoadCaptureMemory loadCaptureMemory(memCaptureSize); // hardcoded to use allDigPins
    FloatM2D dataM2DLoaded (loadCaptureMemory.dataM2DLoaded);
    for (int pin_index(0); pin_index < numPins; ++pin_index) {
      // ReadRaw
      FloatM1D dataM1DExp(dataM2DLoaded[pin_index].Slice(offset, offset+readSize - 1));
      VERBOSE(ReadRawDataBuff(pinML[pin_index], waveform, offsetM, readSize, dataM2DAct, pin_index, waveNameS));
      // TODO:::Will enable this check when all testers have kernel driver 1.4.20 installed  
      // CHECK(execDiff.getMaxCount() > 4);
      if(checkClose)
        VERBOSE_CHECK(checkClosePinM(pinML[pin_index], dataM1DExp, dataM2DAct[0], 1e-9));

      if (captureCsv) {
        dataM2DAct.SetPrecision(10);
        dataM1DExp.SetPrecision(10);
        std::ostringstream filename;
        filename << "/tmp/ReadRawDataBuff_4_pins_idx_" << pin_index << ".csv";
        DumpCapture(dataM2DAct[pin_index], dataM1DExp, filename.str().c_str());
      }
      execDiff.resetMaxCount();  // for next pin
      BREAKPOINT("AfterTest", "ReadRawDataBuff After ReadRaw", 1);
    }
  }
  VERBOSE(DATABUFF.Delete(waveNameS));

  // put back to initial state, init clk subsystem
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test ReadRaw Execution Time
//------------------------------------------------------------------------------
TEST(ReadRawExecutionTime)
{
  PrintTestName();

  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  int captureSize(MEMDAT_DEPTH_SIM); // 65536 mem locations (max for simulation).
  unsigned offset(0);
  UnsignedM offsetM(offset);
  double sampleRate(WDSP_DIG_SAMPLE_RATE_DEF);

  int numSubTestCaptures(100);

  std::vector<Sites> sites;
  int numSites;
  const SITE *curSites = utl_Sites::GetActiveSites(numSites);

  if(maxSites == 4) { // "AdapterBoard_wdsp_dig"
    if(numSites == 4) {
      sites.push_back(SITE_1);
      sites.push_back(SITE_1 + SITE_3);
      sites.push_back(SITE_1 + SITE_2 + SITE_3 + SITE_4);
    }
    else if((numSites == 2) ||(numSites == 3)) {
      // use 2 sets of sites
      // firstActiveSite
      // firstActiveSite + nextActiveSite
      Sites newSites(NO_SITES);
      for (int ii(0); ii<2; ++ii) {
        newSites += curSites[ii];
        sites.push_back(newSites);
      }
    }
    else if(numSites == 1) {
      sites.push_back(utl_Sites::GetFirstActiveSite());
    }
    // NO SITES site loop is NOP (no test).
  }

  std::vector<PinML> pinMLs = { Dig_OddA, Dig_A };

  // Set timeout just once for all tests
  bool isComplex(false);
  unsigned utpAverages(1);
  double timeOutSec = 1.25*GetCaptureTime(isComplex, utpAverages, captureSize, sampleRate); // 25% greater than expected capture time
  dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

  for(auto site : sites)
  {
    {
      // Create this code block so that SiteSetRestore destructor
      // restores ActiveSites before calling Initialize.
      // Avoid continue statements in this code block.
      SiteSetRestore siteSetRestore(site);

      for(auto pinML : pinMLs) {

        std::stringstream ss;
        ss << "ReadRaw captureSize " << captureSize << " site(s) " << site << " pin(s) " << pinML;
        subTestHeader(ss.str());

        // DefineWaveform
        StringS waveNameS("ReadRawExecutionTime");
        FloatM sampleRateM(sampleRate);
        UnsignedM decimationRatioM(1);
        unsigned utpAverages(1);
        UnsignedM utpAveragesM(utpAverages);
        UnsignedM loopCountM(1);
        UTL_COMPLEX_OR_REAL complexOrReal(UTL_REAL);
        DefineWaveform defineWaveform (waveNameS, pinML, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
        UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));
        CHECK(waveform != NULL);

        // Prepare
        int numPins(pinML.GetNumPins());
        dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS));
        dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2);

        // Start, Wait, and Stop to set DIG_CAPTURE_CNT
        delayMgr->WaitForSystem();
        BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
        VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
        VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

        // Check that overrange is not set
        BoolM1D overrangeM1D(numPins);
        BoolM1D overrangeSimValueM1D(numPins, false);
        VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_OVERRANGE_FLAG, pinML, overrangeM1D, overrangeSimValueM1D));
        VERBOSE_CHECK(checkEqual(pinML, false, overrangeM1D));

        FloatM2D dataM2DAct(numPins, captureSize, -999.0);

        TestTimeHelper testTimeHelper(ss.str());

        for(int i(0); i < numSubTestCaptures; ++i) {
          testTimeHelper.StartTimer();
          for (int pin_index(0); pin_index < numPins; ++pin_index) {
            ReadRaw(pinML[pin_index], waveform, offsetM, captureSize, dataM2DAct, pin_index);
          }
          testTimeHelper.StopTimer();
        }

        testTimeHelper.Display();
      }
    }
    // put back to initial state after sites have been restored to ActiveSites
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1));
    VERBOSE(InitAtEndOfTestBlock());
  }
}

//------------------------------------------------------------------------------
// Test ReadRaw At End Of Capture Memory
//------------------------------------------------------------------------------
TEST(ReadRawAtEndOfCaptureMemory)
{
  PrintTestName();

  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  PinML pinML(Dig_A);
  int readSize(32);
  unsigned captureSize(MEMDAT_DEPTH_SIM); // 65536 mem locations (max for simulation).
  unsigned offset(captureSize-readSize); // offset/2 must be mod 16
  UnsignedM offsetM(offset);
  double sampleRate(WDSP_DIG_SAMPLE_RATE_DEF);

  // DefineWaveform just once
  StringS waveNameS("ReadRawAtEndOfCaptureMemory");
  FloatM sampleRateM(sampleRate);
  UnsignedM decimationRatioM(1);
  unsigned utpAverages(1);
  UnsignedM utpAveragesM(utpAverages);
  UnsignedM loopCountM(1);
  UTL_COMPLEX_OR_REAL complexOrReal(UTL_REAL);
  DefineWaveform defineWaveform (waveNameS, pinML, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
  UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));
  VERBOSE_CHECK(waveform != NULL);

  // Prepare just once
  int numPins(pinML.GetNumPins());
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

  // Set timeout just once for all tests
  bool isComplex(false);
  double timeOutSec = 1.25*GetCaptureTime(isComplex, utpAverages, captureSize, sampleRate); // 25% greater than expected capture time
  dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

  // Start, Wait, and Stop to set DIG_CAPTURE_CNT just once for all tests
  delayMgr->WaitForSystem();
  BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
  VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
  VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

  // Check that overrange is not set
  BoolM1D overrangeM1D(numPins);
  BoolM1D overrangeSimValueM1D(numPins, false);
  VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_OVERRANGE_FLAG, pinML, overrangeM1D, overrangeSimValueM1D));
  VERBOSE_CHECK(checkEqual(pinML, false, overrangeM1D));

  // Fill capture memory with known values
  LoadCaptureMemory loadCaptureMemory(readSize, offset); // Just load a section of memory for performance reasons
  FloatM2D dataM2DLoaded (loadCaptureMemory.dataM2DLoaded);
  FloatM2D dataM2DAct(numPins, readSize, -999.0);

  // All channels are loaded in memory so the pin_index
  // needs to be adjusted for just A channels being asked for from loaded memory.
  for (int pin_index(0); pin_index < numPins; ++pin_index) {
    int new_index(pin_index * 2); // just the A pins
    FloatM1D dataM1DExp(dataM2DLoaded[new_index].Slice(0, readSize - 1));
    FloatM2D dataM2DAct(numPins, readSize, -999.0);
    VERBOSE(ReadRaw(pinML[pin_index], waveform, offsetM, readSize, dataM2DAct, pin_index));
    VERBOSE_CHECK(checkClosePinM(pinML[pin_index], dataM1DExp, dataM2DAct[pin_index], 1e-9));
  }
  // put back to initial state, init clk subsystem
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test ReadRaw Many Samples
//------------------------------------------------------------------------------
TEST(ReadRawManySamples)
{
  PrintTestName();

  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  PinML pinML(Dig_A);

  int numSamples(isSimMode ? MEMDAT_DEPTH_SIM : 33554432); // 0x2000000
  double sampleRate(WDSP_DIG_SAMPLE_RATE_DEF);

  // Get opvar values for this test
  numSamples = intVar ("ReadRawManySamples_NumSamples", numSamples);
  unsigned offset(0);
  UnsignedM offsetM(offset);

  // DefineWaveform just once
  StringS waveNameS("ReadRawManySamples");
  FloatM sampleRateM(sampleRate);
  UnsignedM decimationRatioM(1);
  unsigned utpAverages(1);
  UnsignedM utpAveragesM(utpAverages);
  UnsignedM loopCountM(1);
  UTL_COMPLEX_OR_REAL complexOrReal(UTL_REAL);
  DefineWaveform defineWaveform (waveNameS, pinML, numSamples, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
  UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));
  VERBOSE_CHECK(waveform != NULL);

  // Prepare just once
  int numPins(pinML.GetNumPins());
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

  // Set timeout just once for all tests
  bool isComplex(false);
  double timeOutSec = 1.25*GetCaptureTime(isComplex, utpAverages, numSamples, sampleRate); // 25% greater than expected capture time
  dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

  // Start, Wait, and Stop to set DIG_CAPTURE_CNT just once for all tests
  delayMgr->WaitForSystem();
  BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
  VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
  VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

  // Check that overrange is not set
  BoolM1D overrangeM1D(numPins);
  BoolM1D overrangeSimValueM1D(numPins, false);
  VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_OVERRANGE_FLAG, pinML, overrangeM1D, overrangeSimValueM1D));
  VERBOSE_CHECK(checkEqual(pinML, false, overrangeM1D));

  ExecutionTime *dataM2DActexecutionTime = new ExecutionTime("FloatM2D dataM2DAct");
  FloatM2D dataM2DAct(numPins, numSamples, -999.0);
  delete dataM2DActexecutionTime;

  bool printExecutionTimes = true;

  for (int pin_index(0); pin_index < numPins; ++pin_index) {
    std::stringstream ss;
    ss << "ReadRawManySamples_pin_" << pin_index;
    ExecutionTime executionTime(ss.str());
    VERBOSE(ReadRaw(pinML[pin_index], waveform, offsetM, numSamples, dataM2DAct, pin_index, printExecutionTimes));
  }
  // put back to initial state, init clk subsystem
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test ReadRaw Nax Samples
//------------------------------------------------------------------------------
TEST(ReadRawMaxSamples)
{
  PrintTestName();

  // All tests will use Pin Dig_OddA and first active site
  //
  // Pin        SITE_1
  // ---------- --------------
  // Dig_OddA   @Slot0.DIG_1_A

  //--------------------------------------------------------------------------
  // On a system with 16GB of RAM all tests will be skipped
  // On a system with 32GB of RAM test execution is not know
  // On a system with 48GB of RAM no tests will be skipped and it takes ~24 minutes to run
  //--------------------------------------------------------------------------

  //--------------------------------------------------------------------------
  // Test constants
  StringS waveNameS("ReadRawMaxSamples");
  const double sampleRate(WDSP_DIG_SAMPLE_RATE_DEF);
  const bool utpEnable(true);
  const unsigned utpOverhead(1);
  const unsigned utpAverages(1);
  const unsigned loopCount(1);
  const unsigned offset(0);
  const bool printExecutionTimes = true;

  //----------------------------------------------------------------------------
  // Test variables
  std::stringstream subTestStr;

  bool readRawMaxSamples_CheckClose(true);
  readRawMaxSamples_CheckClose = boolVar("ReadRawMaxSamples_CheckClose", readRawMaxSamples_CheckClose);

  //----------------------------------------------------------------------------
  // Test Initialization
  //----------------------------------------------------------------------------
  // Force the driver to call ThreadableReader in sim
  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  //----------------------------------------------------------------------------
  // Test execution
  //----------------------------------------------------------------------------

  //--------------------------------------------------------------------------
  {
    subTestStr.str("");
    subTestStr << "ReadRaw Max Samples without check close";
    subTestHeader(subTestStr.str());

    ExecutionTime executionTime(subTestStr.str());

    {
      // Create this code block so that SiteSetRestore destructor
      // restores ActiveSites before calling Initialize.
      // Avoid continue statements in this code block.
      SITE firstSite(utl_Sites::GetFirstActiveSite()); // 1 site
      SiteSetRestore siteSetRestore(firstSite);
      int numActiveSites;
      UTL_SiteInfo::GetActiveSites(numActiveSites);

      // Declare M structured variables after SiteSetRestore
      PinML pinML(Dig_OddA); // one pin
      const int numPins(pinML.GetNumPins());

      FloatM sampleRateM(sampleRate);
      UnsignedM utpAveragesM(utpAverages);
      UnsignedM loopCountM(loopCount);
      UnsignedM offsetM(offset);
      FloatM1D Carrier(numPins, 999.0);
      FloatM1D IF(numPins, 0.0);

      //--------------------------------------------------------------------------
      for (int i(0); i < 2; ++i) {
        bool isComplex((i == 0) ? false : true);
        UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
        unsigned ddcFactor(isComplex ? 2 : 1);
        unsigned decimationRatio(isComplex ? 2 : 1);
        UnsignedM decimationRatioM(decimationRatio);

        u_int64_t captureSize(0);
        if(isComplex) captureSize = (isSimMode ? MAX_CAPT_SAMPLES_COMPLEX_SIM : MAX_READ_SAMPLES/2); //  64k (0x10000 =  65536) : 1GB-1 (0x3FFFFFFF = 1073741823)
        else          captureSize = (isSimMode ? MAX_CAPT_SAMPLES_REAL_SIM    : MAX_READ_SAMPLES);   // 128k (0x20000 = 131072) : 2GB-1 (0x7FFFFFFF = 2147483647)

        u_int64_t readSize(captureSize*ddcFactor); // read entire capture with 0 offset

        // Check for sufficient free memory
        int sizeFactor(1); // for FloatM2D dataM2DAct
        std::ostringstream readRawMsg;
        bool doSkipReadRaw(DoSkipReadRaw(numPins, readSize, isComplex, sizeFactor, readRawMsg));
        std::cout << readRawMsg.str() << std::endl;
        if(doSkipReadRaw) {
          std::cout << "Skipping readSize " << readSize << std::endl;
        }
        else {
          double timeOutSec(1.25*GetCaptureTime(isComplex, utpAverages+utpOverhead, captureSize, sampleRate)); // 25% greater than expected capture time

          std::stringstream testStr;
          testStr << subTestStr.str()
                  << " isComplex " << isComplex
                  << " readSize " << readSize
                  << " timeOutSec " << timeOutSec;

          if ( isDebug() )
            std::cout << testStr.str() << std::endl;

          // Enable UTP
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, pinML, BoolM1D(numPins, utpEnable)));

          // Downconversion
          if(isComplex) {
            UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
            VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));
          }
          else {
            UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF);
            VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));
          }

          // DefineWaveform
          DefineWaveform defineWaveform (waveNameS, pinML, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
          UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

          // Prepare
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

          // Set timeout
          dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(timeOutSec));

          // Start, Wait, and Stop to set DIG_CAPTURE_CNT
          delayMgr->WaitForSystem();
          BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
          VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
          VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, pinML, UTL_GENERIC_STRUCT()));

          // This subtest does not fill capture memory with known values
          // in order to call ReadRaw with maximum free memory.

          PrintMemInfo();

          ExecutionTime *dataM2DActExecutionTime = new ExecutionTime("FloatM2D dataM2DAct");
          FloatM2D dataM2DAct(numPins, readSize, -999.0);
          delete dataM2DActExecutionTime;

          PrintMemInfo();

          ExecutionTime *readRawExecutionTime = new ExecutionTime(testStr.str());
          const short pin_index = -1; // Call the faster ReadRaw code block
          VERBOSE(ReadRaw(pinML[0], waveform, offsetM, readSize, dataM2DAct, pin_index, printExecutionTimes));
          delete readRawExecutionTime;
        }
      }
    }
    // Initialize after SiteSetRestore destructor restores ActiveSites
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1));
    VERBOSE(InitAtEndOfTestBlock());
  }

  //--------------------------------------------------------------------------
  {
    subTestStr.str("");
    subTestStr << "ReadRaw Max Samples with check close";
    subTestHeader(subTestStr.str());

    ExecutionTime executionTime(subTestStr.str());

    {
      // Create this code block so that SiteSetRestore destructor
      // restores ActiveSites before calling Initialize.
      // Avoid continue statements in this code block.
      SITE firstSite(utl_Sites::GetFirstActiveSite()); // 1 site
      SiteSetRestore siteSetRestore(firstSite);
      int numActiveSites;
      UTL_SiteInfo::GetActiveSites(numActiveSites);

      // Declare M structured variables after SiteSetRestore
      PinML pinML(Dig_OddA); // one pin
      const int numPins(pinML.GetNumPins());

      FloatM sampleRateM(sampleRate);
      UnsignedM utpAveragesM(utpAverages);
      UnsignedM loopCountM(loopCount);
      UnsignedM offsetM(offset);
      FloatM1D Carrier(numPins, 999.0);
      FloatM1D IF(numPins, 0.0);
      const double tolerance(SEG1::SAIL::DIG_MEMDAT_VAL_LSB);

      //--------------------------------------------------------------------------
      for (int i(0); i < 2; ++i) {
        bool isComplex((i == 0) ? false : true);
        UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
        unsigned ddcFactor(isComplex ? 2 : 1);
        unsigned decimationRatio(isComplex ? 2 : 1);
        UnsignedM decimationRatioM(decimationRatio);

        u_int64_t captureSize(0);
        if(isComplex) captureSize = (isSimMode ? MAX_CAPT_SAMPLES_COMPLEX_SIM : MAX_READ_SAMPLES/2); //  64k (0x10000 =  65536) : 1GB-1 (0x3FFFFFFF = 1073741823)
        else          captureSize = (isSimMode ? MAX_CAPT_SAMPLES_REAL_SIM    : MAX_READ_SAMPLES);   // 128k (0x20000 = 131072) : 2GB-1 (0x7FFFFFFF = 2147483647)

        u_int64_t readSize(captureSize*ddcFactor); // read entire capture with 0 offset

        // Check for sufficient free memory
        int sizeFactor(2); // for FloatM2D dataM2DAct and FloatM1D dataM1DExp
        std::ostringstream readRawMsg;
        bool doSkipReadRaw(DoSkipReadRaw(numPins, readSize, isComplex, sizeFactor, readRawMsg));
        std::cout << readRawMsg.str() << std::endl;
        if(doSkipReadRaw) {
          std::cout << "Skipping readSize " << readSize << std::endl;
        }
        else {
          double timeOutSec(1.25*GetCaptureTime(isComplex, utpAverages+utpOverhead, captureSize, sampleRate)); // 25% greater than expected capture time

          std::stringstream testStr;
          testStr << subTestStr.str()
                  << " isComplex " << isComplex
                  << " readSize " << readSize
                  << " timeOutSec " << timeOutSec;

          if ( isDebug() )
            std::cout << testStr.str() << std::endl;

          // Enable UTP
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, pinML, BoolM1D(numPins, utpEnable)));

          // Downconversion
          if(isComplex) {
            UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
            VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));
          }
          else {
            UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF);
            VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));
          }

          // DefineWaveform
          DefineWaveform defineWaveform (waveNameS, pinML, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
          UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

          // Prepare
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

          // Set timeout
          dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(timeOutSec));

          // Start, Wait, and Stop to set DIG_CAPTURE_CNT
          delayMgr->WaitForSystem();
          BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
          VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
          VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, pinML, UTL_GENERIC_STRUCT()));

          PrintMemInfo();

          // Load ramps into capture memory
          const double rampStep(DIG_MEMDAT_VAL_LSB);
          //                                   vi vq      numSamp     iStep      qStep holdCount
          LoadCapMemArbData loadCapMemArbData(-1, +1, captureSize, rampStep, -rampStep, 1);
          FloatM1D dataM1DExp;
          LoadCaptureMemoryM1D loadCaptureMemoryM1D(pinML, loadCapMemArbData, isComplex, dataM1DExp);

          PrintMemInfo();

          ExecutionTime *dataM2DActExecutionTime = new ExecutionTime("FloatM2D dataM2DAct");
          FloatM2D dataM2DAct(numPins, readSize, -999.0);
          delete dataM2DActExecutionTime;

          PrintMemInfo();

          ExecutionTime *readRawExecutionTime = new ExecutionTime(testStr.str());
          const short pin_index = -1; // Call the faster ReadRaw code block
          VERBOSE(ReadRaw(pinML[0], waveform, offsetM, readSize, dataM2DAct, pin_index, printExecutionTimes));
          delete readRawExecutionTime;

          if(isSimMode || readRawMaxSamples_CheckClose) {
            ExecutionTime *checkCloseExecutionTime = new ExecutionTime("Check Close");
            VERBOSE_CHECK(checkClosePinM(pinML[0], dataM1DExp, dataM2DAct[0], tolerance));
            delete checkCloseExecutionTime;
          }
        }
      }
    }
    // Initialize after SiteSetRestore destructor restores ActiveSites
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1));
    VERBOSE(InitAtEndOfTestBlock());
  }
}

//------------------------------------------------------------------------------
// Test Capture User Continuous Test Pattern
// Expect to see 4x time increase for this test when running with 2 boards vs 1 board.
// For 2 boards the PR_INITIALIZE property will take 2x as long.
// Plus for 2 boards there is an additional site test of all 4 sites (additional 2x).
//------------------------------------------------------------------------------
TEST(CaptureUserContinuousTestPattern)
{
  PrintTestName();

  // Get opvar values for this test
  bool enableLinkCheck(false);
  enableLinkCheck = boolVar("CaptureUserContinuousTestPattern_EnableLinkCheck", enableLinkCheck);
  std::string clockParamsIndexes;
  clockParamsIndexes = stringVar("CaptureUserContinuousTestPattern_ClockParamsIndexes", clockParamsIndexes);
  //unsigned numClkParamsIndexes(0);

  // find clkParamIndexes to execute
  // Put in own block to keep variables in this block.
  std::vector<unsigned> clkParamsIndexes;
  {
    std::size_t start(0);
    std::size_t end(0);
    std::size_t len(0);
    end = clockParamsIndexes.find(',', start);
    while(end != std::string::npos) {
      len = end - start;
      clkParamsIndexes.push_back(std::stoi(clockParamsIndexes.substr(start, len)));
      start = end + 1;
      end = clockParamsIndexes.find(',', start);
    }
    // Get the last index
    len = end - start;
    clkParamsIndexes.push_back(std::stoi(clockParamsIndexes.substr(start, len)));
    //numClkParamsIndexes = clkParamsIndexes.size();
  }

  // Test constants
  int captureSize(DIG_CAP_DATA_MEMORY_DEPTH);
  StringS waveNameS("CaptureUserContinuousTestPattern");
  unsigned utpAverages(1);

  std::vector<Sites> sites;
  int numSites;
  const SITE *curSites = utl_Sites::GetActiveSites(numSites);

  if(maxSites == 4) { // "AdapterBoard_wdsp_dig"
    if(numSites == 4) {
      sites.push_back(SITE_1);
      sites.push_back(SITE_1 + SITE_3);
      sites.push_back(SITE_1 + SITE_2 + SITE_3 + SITE_4);
    }
    else if((numSites == 2) ||(numSites == 3)) {
      // use 2 sets of sites
      // firstActiveSite
      // firstActiveSite + nextActiveSite
      Sites newSites(NO_SITES);
      for (int ii(0); ii<2; ++ii) {
        newSites += curSites[ii];
        sites.push_back(newSites);
      }
    }
    else if(numSites == 1) {
      sites.push_back(utl_Sites::GetFirstActiveSite());
    }
    // NO SITES site loop is NOP (no test).
  }

  std::vector<PinML> pinMLs = { Dig_OddA, Dig_A };

  std::vector<ClockParams> clockParams = {

    // real   dec       rate
    {  true, UTL_VOID, WDSP_DIG_CONVERTER_RATE_MIN          },
    {  true, UTL_VOID, WDSP_DIG_CONVERTER_RATE_2500M - 1e6  },
    {  true, UTL_VOID, 2345234523.45                        },
    {  true, UTL_VOID, WDSP_DIG_CONVERTER_RATE_MIN + 1e6    },
    {  true, UTL_VOID, WDSP_DIG_CONVERTER_RATE_2500M        },
    {  true,        1, WDSP_DIG_CONVERTER_RATE_MIN          },
    {  true,        1, WDSP_DIG_CONVERTER_RATE_2500M - 1e6  },
    {  true,        1, 2345234523.45                        },
    {  true,        1, WDSP_DIG_CONVERTER_RATE_MIN + 1e6    },
    {  true,        1, WDSP_DIG_CONVERTER_RATE_2500M        } // rates intentionally not in order
  };

  // Test variables
  bool linkStatus(false);

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

  // Test one time initialization
  dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(1e-6));

  // Init Clock Subsystem.
  // Don't do INITIALIZE if there's linkStatus stability issues.
  if (enableLinkCheck) {
    dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1);
  }

  // Test execution
  for(auto site : sites)
  {
    {
      // Create this code block so that SiteSetRestore destructor
      // restores ActiveSites before calling Initialize.
      // Avoid continue statements in this code block.

      SiteSetRestore siteSetRestore(site);
      int numActiveSites;
      UTL_SiteInfo::GetActiveSites(numActiveSites);

      const UnsignedM captureSizeM(captureSize); // depth=1024
      UnsignedM utpAveragesM(utpAverages);
      UnsignedM loopCountM(1);

      for(auto pinML : pinMLs) {
        int numPins(pinML.GetNumPins());
        const utl_IPinML ipinml = UTL_GetInternalPinML(pinML);
        const Core::Resource &pinRsrc(ipinml.GetFilteredTesterBusResource());

        Core::HWContext::ResourcePusher push(hwc, pinRsrc);

        unsigned clockParamIndex(0);
        std::vector<unsigned>::iterator iter = clkParamsIndexes.begin();
        for(auto clockParam : clockParams) {
          if (iter != clkParamsIndexes.end()) {
            if (*iter == clockParamIndex) {
              ++iter;
              clockParamIndex++;
            }
            else {
              clockParamIndex++;
              continue;  // not an index to test.
            }
          }
          else {
            clockParamIndex++;
            continue;  // no more indexes to test.
          }

          bool real                (clockParam.real);
          UnsignedM userDecimationM(clockParam.dec);
          FloatM    userRateM      (clockParam.rate);

          // Verify clock parameters
          bool isSampleRate(userDecimationM == UTL_VOID);
          VERBOSE_CHECK_EQUAL(true, VerifyRateAndDecimation(real, clockParam.dec, clockParam.rate));

          // Init Clock Subsystem
          dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1);

          linkStatus = GetFpgaJesdLinkStatus(hwc);
          if (enableLinkCheck) {
            VERBOSE_CHECK_EQUAL(true, linkStatus);
            if(linkStatus == false)
              continue;
          }

          // Disable Cross Segment Alignment
          // This test cannot use CSA. DIG_CAP_DATA doesn't listen to CSA.
          // InitAtEndOfTestBlock restores wdsp cache back to default values.
          for (utl_IPinMLIter pinItr = ipinml.Begin(); !pinItr.End(); ++pinItr) {
            utl_PinSRec const &pinSRec(*pinItr);
            unsigned instance(pinSRec.GetInstance());
            WDSP_DIG::WDSPConfigSupport::IsCrossSegmentStatus[instance] = false;
          }

          // DefineWaveform
          UTL_COMPLEX_OR_REAL complexOrReal(real ? UTL_REAL : UTL_COMPLEX);
          DefineWaveform defineWaveform (waveNameS, pinML, captureSizeM, userRateM, userDecimationM, utpAveragesM, loopCountM, complexOrReal);
          UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));
          CHECK(waveform != NULL);

          dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS));

          {
            std::ostringstream ss;
            ss << "CaptureUserContinuousTestPattern"
               << "_NumActiveSites_" << numActiveSites
               << "_NumPins_" << numPins
               << "_IsSampleRate_" << isSampleRate
               << "_Real_" << real
               << "_FwDec_" << clockParam.dec
               << "_fwRate_" << clockParam.rate;

            // Prepare
            ExecutionTime executionTime(ss.str());
            VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));
          }

          // Set a breakpoint before LinkStatus so it can be changed
          // May be needed for demonstration.
          // BREAKPOINT("AfterTest", "CaptureUserContinuousTestPattern Before LinkStatus", 1);

          if (enableLinkCheck) {
            linkStatus = GetFpgaJesdLinkStatus(hwc);
            VERBOSE_CHECK_EQUAL(true, linkStatus);
          }

          // If linkStatus failed and we are suppose to check linkStatus
          // then don't call CaptureUserContinuousTestPattern

          bool runCapture(true);
          if (enableLinkCheck && (linkStatus == false))
            runCapture = false;
          if (runCapture) {
            // If link state is good, Run/Capture User Continuous Test Pattern
            // Check Captured Pattern matches expected
            CaptureUserContinuousTestPattern(hwc, pinML);
            BREAKPOINT("AfterTest", "CaptureUserContinuousTestPattern Before LinkStatus", 1);
          }
        }
      }
    }
    // Initialize after SiteSetRestore destructor restores ActiveSites
    VERBOSE(InitAtEndOfTestBlock());
  }

  // Verify that one resource of segment can be programmed to ramp
  // and the other resource programmed to user_pattern.
  // Then flip and verify the opposite.

  subTestHeader("CaptureUserContinuousTestPatternAndRamp");
  PinML pins(Dig_A);
  const utl_IPinML ipinml = UTL_GetInternalPinML(pins);

  // Disable Cross Segment Alignment
  // This test cannot use CSA. DIG_CAP_DATA doesn't listen to CSA.
  // InitAtEndOfTestBlock restores wdsp cache back to default values.
  for (utl_IPinMLIter pinItr = ipinml.Begin(); !pinItr.End(); ++pinItr) {
    utl_PinSRec const &pinSRec(*pinItr);
    unsigned instance(pinSRec.GetInstance());
    WDSP_DIG::WDSPConfigSupport::IsCrossSegmentStatus[instance] = false;
  }

  Core::Resource pinRsrc(ipinml.GetFilteredTesterBusResource());
  for (Core::SegmentRsrcIter i_seg(pinRsrc); !i_seg.atEnd(); ++i_seg) {
    Core::HWContext::ResourcePusher push(hwc, *i_seg);
    CaptureUserContinuousTestPatternAndRamp(hwc, pins, true);  // true is first resource to ramp second resource to user_pattern.
    CaptureUserContinuousTestPatternAndRamp(hwc, pins, false); // false is first resource to user_pattern second resource to ramp.
  }

  // Init Clock Subsystem
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test that channels can be captured independently
//------------------------------------------------------------------------------
TEST(CaptureChannelsIndependently)
{
  PrintTestName();

  // Test constants
  PinML oddPinML  (Dig_OddA); // no need to test B pins
  PinML evenPinML (Dig_EvenA);
  PinML pinML(oddPinML + evenPinML);
  int numPins(pinML.GetNumPins());

  StringS waveNameS("CaptureChannelsIndependently");
  StringM1D waveNameM1D(numPins, waveNameS);

  FloatM sampleRateM(WDSP_DIG_CONVERTER_RATE_MIN);

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register& reg(hwc.getRegister());

  {
    subTestHeader("Capture all pins for mod 32 value 32768");

    // DefineWaveform for both pins
    UnsignedM captureSizeM (32768);
    DefineWaveform defineWaveform(waveNameS, pinML, captureSizeM, sampleRateM);

    // Prepare both pins
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, waveNameM1D));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    // Capture both pins
    BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
    delayMgr->WaitForSystem();
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT,  pinML, actWaitValM1D));
    VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not time out
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, pinML, UTL_GENERIC_STRUCT()));

    // Verify that DIG_CAPTURE_CNT == 32768 for both pins
    utl_IPinML iPinML = UTL_GetInternalPinML(pinML);
    for (utl_IPinMLIter pinItr = iPinML.Begin(); !pinItr.End(); ++pinItr) {
      reg.setResource((*pinItr).GetTesterBusResourceItem());
      unsigned dig_capture_cnt = reg.read(DIG_CAPTURE_CNT);
      if(!isSimMode)
        VERBOSE_CHECK_EQUAL(32768, dig_capture_cnt);
    }
  }

  {
    subTestHeader("Capture some pins for mod 32 value 65536");

    // DefineWaveform for all pins
    UnsignedM captureSizeM (65536);
    DefineWaveform defineWaveform(waveNameS, pinML, captureSizeM, sampleRateM);

    // Prepare all pins
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, waveNameM1D));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    // Capture just oddPinML
    BoolM1D actWaitValM1D(1), expWaitValM1D(1, false); // 1 pin
    delayMgr->WaitForSystem();
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, oddPinML, 1));
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, oddPinML, actWaitValM1D));
    VERBOSE_CHECK(checkEqual(oddPinML, expWaitValM1D, actWaitValM1D)); // should not time out
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, oddPinML, UTL_GENERIC_STRUCT()));

    // Verify that DIG_CAPTURE_CNT is 65536 for oddPinML
    utl_IPinML iOddPinML = UTL_GetInternalPinML(oddPinML);
    for (utl_IPinMLIter pinItr = iOddPinML.Begin(); !pinItr.End(); ++pinItr) {
      reg.setResource((*pinItr).GetTesterBusResourceItem());
      unsigned dig_capture_cnt = reg.read(DIG_CAPTURE_CNT);
      if(!isSimMode)
        VERBOSE_CHECK_EQUAL(65536, dig_capture_cnt);
    }

    // Verify that DIG_CAPTURE_CNT remains unchanged at 32768 for evenPinML
    utl_IPinML iEvenPinML = UTL_GetInternalPinML(evenPinML);
    for (utl_IPinMLIter pinItr = iEvenPinML.Begin(); !pinItr.End(); ++pinItr) {
      reg.setResource((*pinItr).GetTesterBusResourceItem());
      unsigned dig_capture_cnt = reg.read(DIG_CAPTURE_CNT);
      if(!isSimMode)
        VERBOSE_CHECK_EQUAL(32768, dig_capture_cnt);
    }
  }
  // put back to initial state, init clk subsystem
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test that Prepare stops a running capture
//------------------------------------------------------------------------------
TEST(PrepareStopsCapture)
{
  PrintTestName();

  // To force WDSP_DIG_PR_WAVEFORM_DATA::Read into non-sim logic
  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  // Test constants
  PinML pinML(Dig_A); // Just the A pins
  int numPins(pinML.GetNumPins());

  StringS waveNameS("PrepareStopsCapture");
  StringM1D waveNameM1D(numPins, waveNameS);

  int captureSize(isSimMode ? 1024 : 100000000); // In sim the "capture size not equal" error is by-passed. Reduce captureSize so that ReadRaw is faster in sim.
  UnsignedM captureSizeM(captureSize); // 100M at 1.8Gsps ~ 55.6ms
  FloatM sampleRateM(WDSP_DIG_CONVERTER_RATE_MIN);

  // DefineWaveform
  DefineWaveform defineWaveform (waveNameS, pinML, captureSizeM, sampleRateM);
  UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));
  VERBOSE_CHECK(waveform != NULL);

  // Prepare
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, waveNameM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

  // Start Capture
  delayMgr->WaitForSystem();
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));

  // Call Prepare immediately which should stop it and leave it stopped
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, waveNameM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

  // Wait for it to complete in case Prepare did not stop it
  BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
  VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT,  pinML, actWaitValM1D));
  VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not time out

  // Stop it just in case it did not stop
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

  // Check that overrange is not set
  BoolM1D overrangeM1D(numPins);
  BoolM1D overrangeSimValueM1D(numPins, false);
  VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_OVERRANGE_FLAG, pinML, overrangeM1D, overrangeSimValueM1D));
  VERBOSE_CHECK(checkEqual(pinML, false, overrangeM1D));

  // Call ReadRaw to see "capture size is not equal to expected size" error message
  for (int pin_index(0); pin_index < numPins; ++pin_index) {
    UnsignedM offsetM(0);
    FloatM2D dataM2DAct(numPins, captureSize, -999.0);
    VERBOSE(ReadRaw(pinML[pin_index], waveform, offsetM, captureSize, dataM2DAct, pin_index));
  }

  // Call processEvent(UTL_DRIVER_EVENT_END_OF_TEST) with extended validation to reach CheckAndClearStatus()
  RestoreExtendedValidation restoreExtendedValidation;
  setExtendedValidation(true);
  VERBOSE(processEvent(UTL_DRIVER_EVENT_END_OF_TEST));

  // put back to initial state, init clk subsystem
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test that capture:
// - Can be restarted per channel independently
// - Can timeout independently
//------------------------------------------------------------------------------
TEST(CaptureRestartPerChannel)
{
  PrintTestName();

  // Test constants
  PinML oddPinML  (Dig_OddA); // no need to test B pins
  PinML evenPinML (Dig_EvenA);
  PinML pinML(oddPinML + evenPinML);
  int numPins(pinML.GetNumPins()); // 2 pins

  StringS waveNameS ("CaptureRestartPerChannel");
  StringM1D waveNameM1D(numPins, waveNameS);

  unsigned captureSize(400000000); // 400M at 1.9Gsps ~ 210ms
  int32_t delayTime_ms(210);       // wait 210ms time for ch1 to complete capture

  FloatM sampleRateM(WDSP_DIG_SAMPLE_RATE_DEF);
  UnsignedM captureSizeM (captureSize);

  BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins);
  for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
    SITE site(sItr.GetValue());
    expWaitValM1D[site][0] = false;      // oddPinML  will not time out
    expWaitValM1D[site][1] = !isSimMode; // evenPinML will time out on tester
  }

  // The timeout is to have Ch2 timeout because of restarting capture.
  // wait 50ms for ch1 to complete capture and ch2 not complete.
  double timeout_us(50000);
  timeout_us = intVar ("CaptureRestartPerChannel_timout_us", timeout_us);
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeout_us*1e-6)));

  // DefineWaveform for both pins
  DefineWaveform defineWaveform (waveNameS, pinML, captureSizeM, sampleRateM);

  // Prepare both pins
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, waveNameM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

  // Start Capture for both pins
  delayMgr->WaitForSystem();
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));

  // While capture is running restart evenPinML multiple times taking enough time for oddPinML to finish
  // The evenPinML should not finish because it is being restarted.
  {
    ExecutionTime executiontime("Restart evenPinML for 200ms");
    stop_watch timer(delayTime_ms);
    bool done(false);
    while (!done) {
      dspPM->WriteProperty(UTL_DSP_PR_START, evenPinML, 1);
      done = timer.done();
    }
  }

  // Wait for capture to complete
  {
    std::stringstream ss;
    ss << "Time for UTL_DSP_PR_WAIT with timeout = " << (timeout_us*1e-6) << " seconds";
    ExecutionTime executiontime(ss.str());
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
  }

  VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D));

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

  // put back to initial state, init clk subsystem
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test ADC Invert
// This is based on the methodology used in the Decimation testing.
// See http://pdeng.ltx.com/projects/swordfish/phase3-design/System/Sprint_Notes/Sprint8_UT_Ben_Peter.docx
//------------------------------------------------------------------------------
TEST(ADCInvert)
{
  PrintTestName();

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

  // To force WDSP_DIG_PR_WAVEFORM_DATA::Read into non-sim logic
  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  // Enable extended validation for the duration of this test
  RestoreExtendedValidation restoreExtendedValidation;
  setExtendedValidation(true);

  // Constants and variables for all sub tests
  PinML pinML(Dig_EvenA + Dig_OddA);
  int numPins(pinML.GetNumPins());
  int numAllPins(allDigPins.GetNumPins());
  unsigned offset(0);
  UnsignedM offsetM(offset);

  // Connect 100MHz internal test waveform
  const utl_IPinML ipinml = UTL_GetInternalPinML(pinML);
  Core::Resource pinRsrc(ipinml.GetFilteredTesterBusResource());
  InternalTestWaveform internalTestWaveform(hwc, pinRsrc); // Destructor disables it.

  // Edge location can be found by digitizing the 100MHz internal test waveform.
  // The idea is to sample the 100MHz waveform.
  // For Ch1 find where the rising edge starts.
  // For Ch2 find where the falling edge starts.
  // These edges should be within +-1ns of each other.
  // 100ps resolution should work well.

  // <picture>
  // 100 MHz square wave input waveform (period = 10nS)
  // Converter rate = 1/505.00 pS (1,980,198,019 Hz)
  // A rising edge will be seen after 20 converter clocks (20*505.0pS = 10.1nS)

  // In the picture above, the frequencies are chosen such that every 20 converter clocks effectively strobes 100ps later on the repeating waveform.
  // Since the repeating waveform has a 10ns period, the waveform will be "walked thru" in 100 steps where each step is 20 converter clocks.

  double converterRate( 1.0/505.00e-12); // 1,980,198,019 Hz
  unsigned decimation(1);
  bool isComplex(false);
  UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
  unsigned numConverterClocksPerStep(20);
  unsigned numExtraPeriodsToCapture(2);
  unsigned numStepsPerPeriod(100);
  unsigned numSamplesToAverage(15);
  unsigned captureSize((numStepsPerPeriod * numConverterClocksPerStep * numExtraPeriodsToCapture) + numSamplesToAverage);
  unsigned newCaptureSize(ComputeCaptureSize(isComplex, captureSize));
  FloatM1D freqM1D (numAllPins, 100e6); // 100MHz clock for sim
  FloatM1D scaleM1D(numAllPins, 0.3);
  double tolerance_s(1.0e-9);
  double underSampleRate(100.0e-12);
  double toleranceDouble(tolerance_s / underSampleRate * numConverterClocksPerStep); // 1ns (tolerance) / 100ps (undersampled rate)  * 20 (undersample ratio)  = 200
  unsigned tolerance(toleranceDouble);  // tolerance from Lane_Invert_HUT.ppt

  // DefineWaveform
  StringS waveNameS("BlockOneDecimationOneThruEight");
  double sampleRate(converterRate);
  FloatM sampleRateM(sampleRate);
  UnsignedM decimationRatioM(decimation);
  unsigned utpAverages(1);
  UnsignedM utpAveragesM(utpAverages);
  UnsignedM loopCountM(1);
  DefineWaveform defineWaveform (waveNameS, pinML, newCaptureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
  UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));
  CHECK(waveform != NULL);

  // Set timeout
  double timeOutSec = 1.25*GetCaptureTime(isComplex, utpAverages, newCaptureSize, converterRate/decimation); // 25% greater than expected capture time
  dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

  if(isSimMode) {
    if (newCaptureSize > MEMDAT_DEPTH_SIM) {
      newCaptureSize = MEMDAT_DEPTH_SIM;
    }

    // On WDSP/D the ADC_INVERT bit is set so the test clk will be inverted on ch2 vs ch1.
    bool invertTestClk100MHz(true);
    VERBOSE(LoadCaptureMemorySquare loadCaptureMemorySquare(newCaptureSize, decimation, converterRate, freqM1D, scaleM1D, invertTestClk100MHz));
  }

  // Prepare
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

  // Start, Wait, and Stop
  delayMgr->WaitForSystem();
  BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
  VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
  VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

  // Check that overrange is not set
  BoolM1D overrangeM1D(numPins);
  BoolM1D overrangeSimValueM1D(numPins, false);
  VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_OVERRANGE_FLAG, pinML, overrangeM1D, overrangeSimValueM1D));
  VERBOSE_CHECK(checkEqual(pinML, false, overrangeM1D));

  // Set the 2nd Ch of each segment to catch falling edge.
  BoolM1D sampleRisingEdge(numPins, true);
  utl_IPinMLIter pinItr;
  utl_IRWBoolM1DIter edgeItr(sampleRisingEdge, pinItr);

  // If WDSP/D then Ch2/Ch4 are inverted using the 100MHz clk.
  // Need to set Ch2/Ch4 values to false. (Ch1 - Ch4)
  for (pinItr = ipinml.Begin(); !pinItr.End(); ++pinItr) {
    int channel((*pinItr).GetBoardChannel());
    if ((channel % 2) == 0) {
      *edgeItr = false;
    }
  }

  FloatM2D dataM2DAct(numPins, newCaptureSize, -999.0);
  UnsignedM1D samplesToEdgeIM1D(numPins, 0);
  UnsignedM1D samplesToEdgeQM1D(numPins, 0);
  for (int pin_index(0); pin_index < numPins; ++pin_index) {
    VERBOSE(ReadRaw(pinML[pin_index], waveform, offsetM, newCaptureSize, dataM2DAct, pin_index));
    VERBOSE(GetNumberSamplesToEdge(pin_index, dataM2DAct, numConverterClocksPerStep, numStepsPerPeriod, numSamplesToAverage, complexOrReal, sampleRisingEdge, samplesToEdgeIM1D, samplesToEdgeQM1D));
  }
  BREAKPOINT("AfterTest", "ADCInvert After GetNumberSamplesToEdge", 1);

  // Check that rising edge on Ch0 and falling edge on Ch1 occur about the same time within tolerance
  // This test is specifcally for Real data hence no Q component so only check I data which contains the Real Data.
  double squareWavePeriod(10.0e-9);
  double numSamplesPerPeriod(1/underSampleRate * squareWavePeriod * numConverterClocksPerStep);
  for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
    SITE site(sItr.GetValue());
    unsigned samplesToEdgeICh1(0);
    unsigned samplesToEdgeICh2(0);
    bool didTestI(false);
    for (int pin_index(0); pin_index < numPins; ++pin_index) {
      int channel(pin_index+1);
      if ( isDebug() )
        std::cout << "ADCInvert Test channel:" << channel
                  << " site:" << site
                  << " pin_index:" << pin_index
                  <<   (sampleRisingEdge[site][pin_index] ? " RisingEdge" : " FallingEdge")
                  << " toleranceDouble:" << toleranceDouble
                  << " tolerance:" << tolerance
                  << " sampleToEdge:" <<  samplesToEdgeIM1D[site][pin_index]
                  << std::endl;

      if (channel % 2) {
        samplesToEdgeICh1 = samplesToEdgeIM1D[site][pin_index];
      }
      else {
        samplesToEdgeICh2 = samplesToEdgeIM1D[site][pin_index];
      }

      if (samplesToEdgeICh1 && samplesToEdgeICh2) {

        // calculate the delta
        unsigned deltaBetweenChannels(samplesToEdgeICh1 - samplesToEdgeICh2);
        if (samplesToEdgeICh1 < samplesToEdgeICh2)
          deltaBetweenChannels = samplesToEdgeICh2 - samplesToEdgeICh1;

        // If either edge is near the period edge sample boundary then the diff will be close to
        // num samples per period.
        // because one edge is near the beginning of the period and the other edge is near the
        // end of the period.
        // Adjust the diff by subtracting 1 period number of samples from it (10ns).

        unsigned limitToEdgeOfPeriod(numSamplesPerPeriod - tolerance);
        if (((samplesToEdgeICh1 > limitToEdgeOfPeriod) || (samplesToEdgeICh2 > limitToEdgeOfPeriod)) && (deltaBetweenChannels > limitToEdgeOfPeriod)) {
          deltaBetweenChannels = numSamplesPerPeriod - deltaBetweenChannels;
        }

        std::cout << "samplesToEdgeICh1: " << samplesToEdgeICh1
                  << " samplesToEdgeICh2: " << samplesToEdgeICh2
                  << " deltaBetweenChannels: " << deltaBetweenChannels
                  << " limitToEdgeOfPeriod: " << limitToEdgeOfPeriod
                  << " tolerance: " << tolerance
                  << " numSamplesPerPeriod: " << numSamplesPerPeriod << std::endl;

        VERBOSE_CHECK(deltaBetweenChannels <= tolerance);
        if (deltaBetweenChannels > tolerance) {
          std::cout << "samplesToEdgeICh1 " << samplesToEdgeICh1 << " samplesToEdgeICh2 " << samplesToEdgeICh2
                    << " tolerance " << tolerance << " deltaBetweenChannels " << deltaBetweenChannels << std::endl;
        }
        didTestI = true;
        samplesToEdgeICh1 = 0;
        samplesToEdgeICh2 = 0;
      }
    }
    VERBOSE_CHECK(didTestI);
  }

  // Verify ADC_DATA_INVERT is correct
  Core::HWContext::ResourcePusher push(hwc, pinRsrc);
  VERBOSE_CHECK(VerifyAdcInvertDefault(hwc, true));

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test Decimation
//------------------------------------------------------------------------------
TEST(Decimation)
{
  PrintTestName();

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

  // To force WDSP_DIG_PR_WAVEFORM_DATA::Read into non-sim logic
  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  // reference: http://pdeng.ltx.com/projects/swordfish/phase3-design/SW/Sprint_8_CookedCapture/Sprint_8_CookedCapture.xlsx
  // WDSP_DIG_PR_PREPARE
  // Glenn Schuman:
  // Just doing a Sailboat MeasureFrequency operation for each associated converter rate is not sufficient.
  // See http://pdeng.ltx.com/projects/swordfish/phase3-design/System/Sprint_Notes/Sprint8_UT_Ben_Peter.docx

  // Constants and variables for all sub tests
  PinML pinML(Dig_EvenA);
  int numPins(pinML.GetNumPins());
  int numAllPins(allDigPins.GetNumPins());
  unsigned offset(0);
  UnsignedM offsetM(offset);

  // Connect 100MHz internal test waveform
  const utl_IPinML ipinml = UTL_GetInternalPinML(pinML);
  Core::Resource pinRsrc(ipinml.GetFilteredTesterBusResource());
  InternalTestWaveform internalTestWaveform(hwc, pinRsrc); // Destructor disables it.

  // Program fir filter to reduce ADC Input.
  // This is suppose to persist until a PR_INITIALIZE at end of test.
  const unsigned arrSize(WDSP_DIG_FIR_FILTER_SAMPLES); // 48 coefficients per pin.
  FloatM2D dataM2DSet(numPins,arrSize);
  for(utl_IPinMLIter pItr = ipinml.Begin(); !pItr.End(); ++pItr) {
    SITE site((*pItr).GetSite());
    int pinIndex((*pItr).GetPinIndex());
    for(unsigned idx=0; idx < arrSize; ++idx) {
      dataM2DSet[site][pinIndex][idx] = intToDouble(firCoeffSet5[idx]);
    }
  }

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER, pinML, BoolM1D(numPins, true)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER_LOAD, pinML, dataM2DSet));

  {
    subTestHeader("Block 1 Decimators, Decimation 1 to 8");

    // Proper decimation can be confirmed by digitizing the 100MHz internal test waveform.
    // The idea is to sample the 100MHz waveform at a precise rate.
    // Then look at the rep rate of this signal by counting the number of samples between rising edges.
    // As you decimate, the number of samples between rising edges will change.

    // <picture>
    // 100 MHz square wave input waveform (period = 10nS)
    // Converter rate = 1/500.25 pS (1999000499.750124938 Hz)
    // A rising edge will be seen after 20 converter clocks (20*500.25pS = 10.005nS)

    // In the picture above, the frequencies are chosen such that every 20 converter clocks effectively strobes 5ps later on the repeating waveform.
    // Since the repeating waveform has a 10ns period, the waveform will be "walked thru" in 2000 steps where each step is 20 converter clocks.

    // By changing the decimation, you will change the number of steps per period.
    // For example, decimation 2 would have 1000 steps for a waveform.
    // Decimation 3 would have 666 steps per waveform.

    // Note that for the first block decimators (Decimate by 1 thru 8), the decimators insert filters as well.
    // For decimate by 1 thru 6, this algorithm should work well.
    // For decimate by 8 the waveform will start to look like a sine wave with slightly reduced amplitude, but not enough to invalidate the algorithm.

    std::vector<BlockDecimationTestStruct> blockDecimationTestStructs = {
    // Decimation  NumStepsPerPeriod  NumSamplesToAverage NumPeriodsBetweenEdgesToTest
    // ----------  -----------------  ------------------- ----------------------------
      {         1,              2000,                 360,                           1 },
      {         2,              1000,                 180,                           1 },
      {         3,               666,                 120,                           1 },
      {         4,               500,                  90,                           1 },
      {         6,               333,                  60,                           1 },
      {         8,               250,                  45,                           1 }
    };

    unsigned captureSize(40000);
    double converterRate( 1.0/500.25e-12); // 1,999,000,499.750124938 Hz
    bool isComplex(false);
    UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
    unsigned numConverterClocksPerStep(20);
    unsigned numExtraPeriodsToCapture(2);
    FloatM1D freqM1D (numAllPins, 100e6); // 100MHz clock for sim
    FloatM1D scaleM1D(numAllPins, 0.3);
    double tolerance(0.05);  // tolerance from HUT8Limits.xls file

    // DefineWaveform
    StringS waveNameS("BlockOneDecimationOneThruEight");
    FloatM sampleRateM(WDSP_DIG_SAMPLE_RATE_DEF); // will be changed per test iteration
    UnsignedM decimationRatioM(1); // will be changed per test iteration
    unsigned utpAverages(1);
    UnsignedM utpAveragesM(utpAverages);
    UnsignedM loopCountM(1);
    DefineWaveform defineWaveform (waveNameS, pinML, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
    UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));
    CHECK(waveform != NULL);

    std::vector<DSPSyncModeS> syncModeVec = { DSP_SYNC_CHANNEL_ON, DSP_SYNC_CHANNEL_OFF };
    for (auto testSyncMode : syncModeVec)
    {
      std::string xsegStr = testSyncMode == DSP_SYNC_CHANNEL_ON ? "DSP_SYNC_CHANNEL_ON" : "DSP_SYNC_CHANNEL_OFF";
      subTestHeader("  X-seg status: " + xsegStr);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SYNC_MODE, pinML, DSPSyncModeM1D(numPins, DSPSyncModeM(testSyncMode))));

      // Execute the tests
      for(auto test : blockDecimationTestStructs)
      {
        unsigned numStepsPerPeriod(test.NumStepsPerPeriod);
        unsigned numSamplesToAverage(test.NumSamplesToAverage);
        unsigned numPeriodsBetweenEdgesToTest(test.NumPeriodsBetweenEdgesToTest);
        unsigned newCaptureSize((numStepsPerPeriod * numConverterClocksPerStep * (numExtraPeriodsToCapture + numPeriodsBetweenEdgesToTest)) + numSamplesToAverage);
        defineWaveform.SetSampleRateAndDecimationRatio(converterRate, test.Decimation);
        defineWaveform.SetPoints(newCaptureSize);

        if ( isDebug() )
          std::cout << "ConverterRate:" << converterRate << " Decimation:" << test.Decimation
                    << " numStepsPerPeriod: " << numStepsPerPeriod << " newCaptureSize: " << newCaptureSize << std::endl;

        // Set timeout
        double sampleRate(converterRate/test.Decimation);
        double timeOutSec = 1.25*GetCaptureTime(isComplex, utpAverages, newCaptureSize, sampleRate); // 25% greater than expected capture time
        dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

        if(isSimMode) {
          if (newCaptureSize > MEMDAT_DEPTH_SIM) {
            newCaptureSize = MEMDAT_DEPTH_SIM;
          }
          VERBOSE(LoadCaptureMemorySquare loadCaptureMemorySquare(newCaptureSize, test.Decimation, converterRate, freqM1D, scaleM1D));
        }

        // Prepare
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

        // Start, Wait, and Stop
        delayMgr->WaitForSystem();
        BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
        VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
        VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

        // Check that overrange is not set
        BoolM1D overrangeM1D(numPins);
        BoolM1D overrangeSimValueM1D(numPins, false);
        VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_OVERRANGE_FLAG, pinML, overrangeM1D, overrangeSimValueM1D));
        VERBOSE_CHECK(checkEqual(pinML, false, overrangeM1D));

        FloatM2D dataM2DAct(numPins, newCaptureSize, -999.0);

        for (int pin_index(0); pin_index < numPins; ++pin_index) {
          VERBOSE(ReadRaw(pinML[pin_index], waveform, offsetM, newCaptureSize, dataM2DAct, pin_index));
          VERBOSE(CheckSamplesPerPeriod(pinML[pin_index], dataM2DAct, numConverterClocksPerStep, numStepsPerPeriod, numSamplesToAverage, numPeriodsBetweenEdgesToTest, tolerance, complexOrReal));
          BREAKPOINT("AfterTest", "Decimation after CheckSamplesPerPeriod", 1);
        }
      }
    }
  }

  {
    subTestHeader("Block 1 Decimators, Decimation 10 to 16");

    // For decimate by 10, 12 and 16, the Block 1 decimators significantly filter the 10MHz waveform.
    // This makes the waveform effectively a sinewave with significantly reduced amplitude.
    // Thus, we need a different algorithm.

    // So, program the NCO to output a digital sine wave at 100.01 MHz.
    // This will get mixed with the 100MHz input square wave in the down converter.
    // The output will be the sum and different signals - 200.01 MHz and 0.01 MHz.
    // The 200.1MHz gets automatically filtered out by the decimator.
    // Only the 10kHz signal survives.
    // This is sent to the FPGA and stored in sample memory.
    // Validate that the samples in the FPGA's sample memory describe a 10kHz sine wave for both the I and Q samples.

    std::vector<BlockDecimationTestStruct> blockDecimationTestStructs = {
    // Decimation  numStepsPerPeriod  NumSamplesToAverage NumPeriodsBetweenEdgesToTest
    // ----------  -----------------  ------------------- ----------------------------
      {        10,             19990,                1200,                           1 },  // numSteps=(100us/((1/convRate)/Dec)
      {        12,           16658.3,                1000,                           1 },  // numSteps=(100us/((1/convRate)/Dec)
      {        16,             12494,                 750,                           1 }   // numSteps=(100us/((1/convRate)/Dec)
    };

    unsigned captureSize(MEMDAT_DEPTH_SIM);
    double converterRate(1.0/500.25e-12);
    bool isComplex(true);
    UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
    unsigned numConverterClocksPerStep(1);
    unsigned numExtraPeriodsToCapture(2);
    unsigned ddcFactor(2);
    FloatM1D freqM1D (numAllPins, 10e3);
    FloatM1D scaleM1D(numAllPins, 0.3);
    double tolerance(0.03); // tolerance from HUT8Limits.xls file

    // DefineWaveform
    StringS waveNameS("BlockOneDecimationTenThruSixteen");
    FloatM sampleRateM(WDSP_DIG_SAMPLE_RATE_DEF); // will be changed per test iteration
    UnsignedM decimationRatioM(1); // will be changed per test iteration
    unsigned utpAverages(1);
    UnsignedM utpAveragesM(utpAverages);
    UnsignedM loopCountM(1);
    DefineWaveform defineWaveform (waveNameS, pinML, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
    UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));
    CHECK(waveform != NULL);

    // Program and connect NCO
    double NcoFreq(99.99e6);
    FloatM1D Carrier(numPins, NcoFreq);
    FloatM1D IF     (numPins, 0.0);
    UTL_DSP_DOWNCONVERSION_STRUCT st(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, st));

    std::vector<DSPSyncModeS> syncModeVec = { DSP_SYNC_CHANNEL_ON, DSP_SYNC_CHANNEL_OFF };
    for (auto testSyncMode : syncModeVec)
    {
      std::string xsegStr = testSyncMode == DSP_SYNC_CHANNEL_ON ? "DSP_SYNC_CHANNEL_ON" : "DSP_SYNC_CHANNEL_OFF";
      subTestHeader("  X-seg status: " + xsegStr);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SYNC_MODE, pinML, DSPSyncModeM1D(numPins, DSPSyncModeM(testSyncMode))));

      // Execute the tests
      for(auto test : blockDecimationTestStructs) {

        unsigned numStepsPerPeriod(test.NumStepsPerPeriod);
        unsigned numSamplesToAverage(test.NumSamplesToAverage);
        unsigned numPeriodsBetweenEdgesToTest(test.NumPeriodsBetweenEdgesToTest);
        unsigned newCaptureSize((numStepsPerPeriod * numConverterClocksPerStep * (numExtraPeriodsToCapture + numPeriodsBetweenEdgesToTest)) + numSamplesToAverage);
        defineWaveform.SetSampleRateAndDecimationRatio(converterRate, test.Decimation);
        defineWaveform.SetPoints(newCaptureSize);

        if ( isDebug() )
          std::cout << "ConverterRate:" << converterRate << " Decimation:" << test.Decimation
                    << " numStepsPerPeriod: " << numStepsPerPeriod << " newCaptureSize: " << newCaptureSize << std::endl;

        // Set timeout
        double sampleRate(converterRate/test.Decimation);
        double timeOutSec = 1.25*GetCaptureTime(isComplex, utpAverages, newCaptureSize, sampleRate); // 25% greater than expected capture time
        dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

        if(isSimMode) {
          if (newCaptureSize > MEMDAT_DEPTH_SIM) {
            newCaptureSize = MEMDAT_DEPTH_SIM;
          }
          LoadCaptureMemoryComplex loadCaptureMemoryComplex(newCaptureSize, test.Decimation, converterRate, freqM1D, scaleM1D);
        }

        // Prepare
        dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS));
        dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2);

        // Start, Wait, and Stop
        delayMgr->WaitForSystem();
        BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
        VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
        VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

        // Check that overrange is not set
        BoolM1D overrangeM1D(numPins);
        BoolM1D overrangeSimValueM1D(numPins, false);
        VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_OVERRANGE_FLAG, pinML, overrangeM1D, overrangeSimValueM1D));
        VERBOSE_CHECK(checkEqual(pinML, false, overrangeM1D));

        // memory size for complex needs 2x because I is in even index and Q is in odd index
        unsigned captureMemSize(newCaptureSize*ddcFactor);
        FloatM2D dataM2DAct(numPins, captureMemSize, -999.0);

        for (int pin_index(0); pin_index < numPins; ++pin_index) {
          VERBOSE(ReadRaw(pinML[pin_index], waveform, offsetM, captureMemSize, dataM2DAct, pin_index));
          VERBOSE(CheckSamplesPerPeriod(pinML[pin_index], dataM2DAct, numConverterClocksPerStep, numStepsPerPeriod, numSamplesToAverage, numPeriodsBetweenEdgesToTest, tolerance, complexOrReal));
          BREAKPOINT("AfterTest", "Decimation after CheckSamplesPerPeriod", 1);
        }
      }
    }

    // Disable Nco
    st.Task = UTL_DSP_DOWNCONVERSION_DISABLE_TASK;
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, st));
  }

  {
    subTestHeader("Block 2 Decimators");

    // Block 2 decimators need a different technique.
    // This is because their filtering impact will squash the 100MHz input waveform.

    // Start with the test as described by the Block 1 Decimator in divide by 12 mode (above).
    // This effectively creates a 10kHz signal input to the FPGA.

    // Now you can add in decimations of 2, 4, 8 ... 512
    // and validate that the samples in the FPGA's sample memory describe the expected 10kHz sine wave.
    // This is identical to the "Block 1 Decimator, Divide by 10-16" test.

    std::vector<BlockDecimationTestStruct> blockDecimationTestStructs = {
    // Decimation  NumStepsPerPeriod  NumSamplesToAverage NumPeriodsBetweenEdgesToTest
    // ----------  -----------------  ------------------- ----------------------------
      {        24,              8329,                 500,                           1 },  // numSteps=(100us/((1/convRate)*Dec)
      {        48,              4165,                 250,                           1 },  // numSteps=(100us/((1/convRate)*Dec)
      {        96,              2082,                 125,                           1 },  // numSteps=(100us/((1/convRate)*Dec)
      {       192,              1041,                  80,                           3 },  // numSteps=(100us/((1/convRate)*Dec)
      {       384,               521,                  40,                           3 },  // numSteps=(100us/((1/convRate)*Dec)
      {       768,               260,                  20,                           5 },  // numSteps=(100us/((1/convRate)*Dec)
      {      1536,             130.1,                  10,                           8 },  // numSteps=(100us/((1/convRate)*Dec)
      {      3072,              65.1,                   5,                          10 },  // numSteps=(100us/((1/convRate)*Dec)
      {      6144,              32.5,                   4,                          10 }   // numSteps=(100us/((1/convRate)*Dec)
    };

    unsigned captureSize(0x10000);
    double converterRate(1.0/500.25e-12);
    bool isComplex(true);
    UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
    unsigned numConverterClocksPerStep(1);
    unsigned numExtraPeriodsToCapture(2);
    unsigned ddcFactor(2);
    FloatM1D freqM1D (numAllPins, 10e3);
    FloatM1D scaleM1D(numAllPins, 0.3);
    double tolerance(0.03); // tolerance from HUT8Limits.xls file

    // DefineWaveform
    StringS waveNameS("BlockTwoDecimation");
    FloatM sampleRateM(WDSP_DIG_SAMPLE_RATE_DEF); // will be changed per test iteration
    UnsignedM decimationRatioM(1); // will be changed per test iteration
    unsigned utpAverages(1);
    UnsignedM utpAveragesM(utpAverages);
    UnsignedM loopCountM(1);
    DefineWaveform defineWaveform (waveNameS, pinML, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
    UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));
    CHECK(waveform != NULL);

    // Program and connect NCO
    double NcoFreq(99.99e6);
    FloatM1D Carrier(numPins, NcoFreq);
    FloatM1D IF     (numPins, 0.0);
    UTL_DSP_DOWNCONVERSION_STRUCT st(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, st));

    std::vector<DSPSyncModeS> syncModeVec = { DSP_SYNC_CHANNEL_ON, DSP_SYNC_CHANNEL_OFF };
    for (auto testSyncMode : syncModeVec)
    {
      std::string xsegStr = testSyncMode == DSP_SYNC_CHANNEL_ON ? "DSP_SYNC_CHANNEL_ON" : "DSP_SYNC_CHANNEL_OFF";
      subTestHeader("  X-seg status: " + xsegStr);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SYNC_MODE, pinML, DSPSyncModeM1D(numPins, DSPSyncModeM(testSyncMode))));

      // Execute the tests
      for(auto test : blockDecimationTestStructs) {

        double numStepsPerPeriod(test.NumStepsPerPeriod);
        unsigned numSamplesToAverage(test.NumSamplesToAverage);
        unsigned numPeriodsBetweenEdgesToTest(test.NumPeriodsBetweenEdgesToTest);
        unsigned newCaptureSize((numStepsPerPeriod * numConverterClocksPerStep * (numExtraPeriodsToCapture + numPeriodsBetweenEdgesToTest)) + numSamplesToAverage);
        defineWaveform.SetSampleRateAndDecimationRatio(converterRate, test.Decimation);
        defineWaveform.SetPoints(newCaptureSize);

        if ( isDebug() )
          std::cout << "ConverterRate:" << converterRate << " Decimation:" << test.Decimation
                    << " numStepsPerPeriod: " << numStepsPerPeriod << " newCaptureSize: " << newCaptureSize << std::endl;

        // Set timeout
        double sampleRate(converterRate/test.Decimation);
        double timeOutSec = 1.25*GetCaptureTime(isComplex, utpAverages, newCaptureSize, sampleRate); // 25% greater than expected capture time
        dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

        if(isSimMode) {
          LoadCaptureMemoryComplex loadCaptureMemoryComplex(newCaptureSize, test.Decimation, converterRate, freqM1D, scaleM1D);
        }

        // Prepare
        dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS));
        dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2);

        // Start, Wait, and Stop
        delayMgr->WaitForSystem();
        BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
        VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
        VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

        // Check that overrange is not set
        BoolM1D overrangeM1D(numPins);
        BoolM1D overrangeSimValueM1D(numPins, false);
        VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_OVERRANGE_FLAG, pinML, overrangeM1D, overrangeSimValueM1D));
        VERBOSE_CHECK(checkEqual(pinML, false, overrangeM1D));

        // memory size for complex needs 2x because I is in even index and Q is in odd index
        unsigned captureMemSize(newCaptureSize*ddcFactor);
        FloatM2D dataM2DAct(numPins, captureMemSize, -999.0);

        for (int pin_index(0); pin_index < numPins; ++pin_index) {
          VERBOSE(ReadRaw(pinML[pin_index], waveform, offsetM, captureMemSize, dataM2DAct, pin_index));
          VERBOSE(CheckSamplesPerPeriod(pinML[pin_index], dataM2DAct, numConverterClocksPerStep, numStepsPerPeriod, numSamplesToAverage, numPeriodsBetweenEdgesToTest, tolerance, complexOrReal));
          BREAKPOINT("AfterTest", "Decimation after CheckSamplesPerPeriod", 1);
        }
      }
    }

    // Disable Nco
    st.Task = UTL_DSP_DOWNCONVERSION_DISABLE_TASK;
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, st));
  }

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test NCO
//------------------------------------------------------------------------------
TEST(NCO)
{
  PrintTestName();

  // To force WDSP_DIG_PR_WAVEFORM_DATA::Read into non-sim logic
  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  // reference: http://pdeng.ltx.com/projects/swordfish/phase3-design/SW/Sprint_8_CookedCapture/Sprint_8_CookedCapture.xlsx
  // WDSP_DIG_PR_DOWNCONVERSION
  // Glenn Schuman:
  // Will need help from a DSP knowledable person to determine how to test the AD9689 NCO support is working.
  // HUT should cover nominal (NCO Off) and Min/Mid/Max (NCO On) frequencies.
  // See http://pdeng.ltx.com/projects/swordfish/phase3-design/System/Sprint_Notes/Sprint8_UT_Ben_Peter.docx

  // NCO Unit Test

  // Insert a pseudo-DC waveform into the ADC.
  // Peter will find the register that creates a static value into the input data stream, over-riding the ADC converter result.

  // Select the NCO path.
  // Program the NCO to a frequency, say 99.97 MHz.
  // Select the NCO path.
  // You should see a 30kHz sine wave and cosine wave show up in the FPGA's sample memory.
  // Confirm that they are 90 degrees out of phase with each other.

  // Then select another NCO frequency and retest.

  // There will some noise on this signal.
  // So you may need to average several (16?) waveforms to get a nicely stable result.

  const WDSPADCSupport &adcRef(WDSPADCSupport::reference());

  unsigned offset(0);
  UnsignedM offsetM(offset);
  using namespace LTXC::WDSP_DIG::SEG1::SAIL;

  const double converterRate( 1.0/500.25e-12); // 1,999,000,499.750124938 Hz
  std::vector<NCOTestStruct> ncoTestStructs = {
    // hardcode the NcoFtw number so we know if the calculation changes in the driver.
    // Use the WDSPADCSupport::ConvNcoFreqToFtw to calculate number
    // Decimation   ConverterRate  NCO Freq   NumStepsPerPeriod  NcoFtw
    // ---------- --------------- ----------  -----------------  ------
    {        16,  converterRate,   99.97e6,       4164,          0x0CCD747242BE },
    {        16,  converterRate,   99.948748e6,   2437,          0x0CCCC2151E7B },
    {        16,  converterRate,   -99.97e6,      4164,          0xF3328B8DBD42 },
    {        16,  converterRate,   -99.948748e6,  2437,          0xF3333DEAE185 },
  };

  PinML pinML(Dig_EvenA);
  int numPins(pinML.GetNumPins());
  int numAllPins(allDigPins.GetNumPins());
  utl_IPinML iPins = UTL_GetInternalPinML(pinML);
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource wdspRsrc(iPins.GetInternalTesterBusResourceId());

  unsigned captureSize(0x2000); // 1 period = 4164 samples, so capture 8k or more samples
  bool isComplex(true);
  UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
  unsigned numConverterClocksPerStep(1);
  unsigned numExtraPeriodsToCapture(2);
  unsigned ddcFactor(2);
  double tolerance(0.03); // tolerance from HUT8Limits.xls file
  unsigned numSamplesToAverage(750);
  unsigned numPeriodsBetweenEdgesToTest(1);

  // DefineWaveform
  StringS waveNameS("NCOTest");
  FloatM sampleRateM(WDSP_DIG_SAMPLE_RATE_DEF); // will be changed per test iteration
  UnsignedM decimationRatioM(1); // will be changed per test iteration
  unsigned utpAverages(1);
  UnsignedM utpAveragesM(utpAverages);
  UnsignedM loopCountM(1);
  DefineWaveform defineWaveform (waveNameS, pinML, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal); // If decimation is not UTL_VOID, sampleRate is really Converter Rate
  UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

  //--------------------------------------------------------------------------
  // Connect 100MHz internal test waveform
  InternalTestWaveform internalTestWaveform(hwc, wdspRsrc); // Destructor disables it.

  // Program fir filter to reduce ADC Input.
  // This is suppose to persist until a PR_INITIALIZE at end of test.
  const unsigned arrSize(WDSP_DIG_FIR_FILTER_SAMPLES); // 48 coefficients per pin.
  FloatM2D dataM2DSet(numPins,arrSize);
  for(utl_IPinMLIter pItr = iPins.Begin(); !pItr.End(); ++pItr) {
    SITE site((*pItr).GetSite());
    int pinIndex((*pItr).GetPinIndex());
    for(unsigned idx=0; idx < arrSize; ++idx) {
      dataM2DSet[site][pinIndex][idx] = intToDouble(firCoeffSet5[idx]);
    }
  }

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER, pinML, BoolM1D(numPins, true)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER_LOAD, pinML, dataM2DSet));

  // Execute the tests
  for(auto test : ncoTestStructs) {

    std::stringstream ss;
    ss << "Converter Rate = " << std::setprecision(12) << test.ConverterRate
       << " Decimation Ratio = " << test.Decimation
       << " NcoFreq " << test.NcoFreq;
    subTestHeader(ss.str());

    unsigned numStepsPerPeriod(test.NumStepsPerPeriod);
    unsigned newCaptureSize((numStepsPerPeriod * numConverterClocksPerStep * (numExtraPeriodsToCapture + numPeriodsBetweenEdgesToTest)) + numSamplesToAverage);
    defineWaveform.SetPoints(newCaptureSize);
    defineWaveform.SetSampleRateAndDecimationRatio(test.ConverterRate, test.Decimation);

    // Set timeout
    double sampleRate(test.ConverterRate/test.Decimation);
    double timeOutSec = 1.25*GetCaptureTime(isComplex, utpAverages, newCaptureSize, sampleRate); // 25% greater than expected capture time
    dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

    // Program and connect NCO
    FloatM1D Carrier(numPins, test.NcoFreq);
    FloatM1D IF     (numPins, 0.0);
    UTL_DSP_DOWNCONVERSION_STRUCT st(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, st));

    // Is in Sim, load capture memory with expected waveform
    if(isSimMode) {
      bool posFreq(test.NcoFreq > 0.0);
      FloatM1D freqM1D (numAllPins, (100e6 - std::abs(test.NcoFreq)));
      FloatM1D scaleM1D(numAllPins, 0.3);
      LoadCaptureMemoryComplex loadCaptureMemoryComplex(newCaptureSize, test.Decimation, test.ConverterRate, freqM1D, scaleM1D, posFreq);
    }

    // Prepare
    dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS));
    dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2);

    // Start, Wait, and Stop
    delayMgr->WaitForSystem();
    BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
    VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

    // Check that overrange is not set
    BoolM1D overrangeM1D(numPins);
    BoolM1D overrangeSimValueM1D(numPins, false);
    VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_OVERRANGE_FLAG, pinML, overrangeM1D, overrangeSimValueM1D));
    VERBOSE_CHECK(checkEqual(pinML, false, overrangeM1D));

    // memory size for complex needs 2x because I data is in even index and Q data is in odd index
    unsigned captureMemSize(newCaptureSize*ddcFactor);
    FloatM2D dataM2DAct(numPins, captureMemSize, -999.0);

    bool testPhase(true);
    bool iBeforeQ(test.NcoFreq >= 0.0);
    for (int pin_index(0); pin_index < numPins; ++pin_index) {
      ReadRaw(pinML[pin_index], waveform, offsetM, captureMemSize, dataM2DAct, pin_index);
      VERBOSE(CheckSamplesPerPeriod(pinML[pin_index], dataM2DAct, numConverterClocksPerStep, numStepsPerPeriod, numSamplesToAverage, numPeriodsBetweenEdgesToTest, tolerance, complexOrReal, testPhase, iBeforeQ));
      BREAKPOINT("AfterTest", "NCO after ReadRaw", 1);
    }

    // compare NcoFtw
    uint64_t expFtw(test.NcoFtw);
    for(utl_IPinMLIter pItr = iPins.Begin(); !pItr.End(); ++pItr) {
      uint64_t actFtw(0x0);
      // SITE site((*pItr).GetSite());
      // int pinIndex((*pItr).GetPinIndex());
      Core::Resource rsrc((*pItr).GetTesterBusResourceItem());
      Core::HWContext::ResourcePusher push(hwc, rsrc);
      adcRef.GetNcoFtw(hwc, actFtw);
      if ( isDebug() ) {
      std::cout << (*pItr).GetTesterBusResourceItem() << std::hex
                  << " expFtw:0x" << expFtw
                  << " actFtw:0x" << actFtw
                  << std::dec << std::endl;
      }
      VERBOSE_CHECK_EQUAL(expFtw, actFtw);
     }

    // Disable Nco
    st.Task = UTL_DSP_DOWNCONVERSION_DISABLE_TASK;
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, st));
  }

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

typedef std::vector<NcoNyquistTestResultStruct> NcoNyquistTestResultStructArray;
//               pos=0, neg=1, arrayOfNcoNyquistTestResultStruct
typedef std::map<unsigned, NcoNyquistTestResultStructArray> MapPosNegNyquistTestStructArray;
//              <channel,   PosNegArrayOfNcoNyquistTestStruct>
typedef std::map<unsigned, MapPosNegNyquistTestStructArray> MapChannelToPosNegNyquistTestStructArray;
//------------------------------------------------------------------------------
// Test NCONyquistZones
// See SPR 181084 for Sprint8_UT_Ben_Peter.docx "NCO for different Nyquist zones"
//------------------------------------------------------------------------------
TEST(NCONyquistZones)
{
  PrintTestName();


  bool testNyquistBands(true);
  bool testIFFreq(true);

  testNyquistBands = boolVar("NCONyquistZones_TestNyquistBands", testNyquistBands);
  testIFFreq       = boolVar("NCONyquistZones_TestIFFreq", testIFFreq);

  // To force WDSP_DIG_PR_WAVEFORM_DATA::Read into non-sim logic
  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;


  NcoNyquistTestStructArray rate1p8125PosTestStructs = {
    // Harmonic, CarrierFreq,  IsimData,              QsimData,            ExpdBFS
    {         1,     100.0e6,  0.188176439251078000, -0.46737384007947200,   -00.3 },
    {         3,     300.0e6,  0.292252352842134000, -0.09496872912176720,   -10.6 },
    {         5,     500.0e6,  0.142121368197737000,  0.09519600922683190,   -15.5 },
    {         7,     700.0e6,  0.004467230603448280,  0.11209872339709100,   -18.7 },
    {         9,     900.0e6, -0.069603153623383600,  0.04849326171875000,   -20.6 },
    {        11,    1100.0e6, -0.069248116244612100, -0.02316697400323280,   -22.4 },
    {        13,    1300.0e6, -0.028692359913793100, -0.06009963126346980,   -23.9 },
    {        15,    1500.0e6,  0.015887338025323300, -0.05090879882812500,   -25.3 },
    {        17,    1700.0e6,  0.036166276602909500, -0.02230745352909480,   -26.8 },
    {        19,    1900.0e6,  0.024038151939655200,  0.00521441911368535,   -29.4 },
    {        21,    2100.0e6,  0.003305259630926720,  0.01941948107489220,   -31.6 },
    {        23,    2300.0e6, -0.007875345837823280,  0.01605323006465520,   -33.8 },
    {        25,    2500.0e6, -0.010315735789331900,  0.00178998585668103,   -36.9 },
    {        27,    2700.0e6, -0.006093370824353450, -0.00636772662984914,   -39.9 },
    {        29,    2900.0e6, -0.000199748114224138, -0.00636707199622845,   -42.5 },
    {        31,    3100.0e6,  0.002839795595366380, -0.00218688745959052,   -44.9 },
  };

  NcoNyquistTestStructArray rate1p8125NegTestStructs = {
    // Harmonic, CarrierFreq,  IsimData,              QsimData,            ExpdBFS
    {         1,    -100.0e6,  0.189171871464170000,  0.46678670090247800,   -00.3 },
    {         3,    -300.0e6,  0.292389622508082000,  0.09447514278017240,   -10.6 },
    {         5,    -500.0e6,  0.142122839439655000, -0.09522131499191810,   -15.5 },
    {         7,    -700.0e6,  0.003802651872306030, -0.11217161334859900,   -18.7 },
    {         9,    -900.0e6, -0.069691255387931000, -0.04840768116918100,   -20.6 },
    {        11,   -1100.0e6, -0.069053336476293100,  0.02362001650053880,   -22.4 },
    {        13,   -1300.0e6, -0.028335720635775900,  0.06018699858566810,   -23.9 },
    {        15,   -1500.0e6,  0.016120625336745700,  0.05075959556842670,   -25.3 },
    {        17,   -1700.0e6,  0.036318085600754300,  0.02198328125000000,   -26.8 },
    {        19,   -1900.0e6,  0.024003485317887900, -0.00542565766433190,   -29.4 },
    {        21,   -2100.0e6,  0.003208285627693970, -0.01948963530441810,   -31.6 },
    {        23,   -2300.0e6, -0.007772812163254310, -0.01615755589978450,   -33.8 },
    {        25,   -2500.0e6, -0.010319537311422400, -0.00182993669181034,   -36.9 },
    {        27,   -2700.0e6, -0.006079142645474140,  0.00631757004310345,   -39.9 },
    {        29,   -2900.0e6, -0.000156563846982759,  0.00631164769665948,   -42.5 },
    {        31,   -3100.0e6,  0.002825687297952590,  0.00214464271282328,   -44.9 },
  };

  NcoNyquistTestStructArray rate2p4875PosTestStructs = {
    // Harmonic, CarrierFreq,  IsimData,              QsimData,            ExpdBFS
    {         1,     100.0e6, -0.23029722121348900,   0.43711130665534700,   -00.3 },
    {         3,     300.0e6, -0.30145410524301200,   0.00528380697432475,   -10.6 },
    {         5,     500.0e6, -0.07715541722283290,  -0.14782467881399200,   -15.5 },
    {         7,     700.0e6,  0.06797390492501570,  -0.08595055134068780,   -18.7 },
    {         9,     900.0e6,  0.07943357436597050,   0.02460508720359610,   -20.6 },
    {        11,    1100.0e6,  0.00944329729703204,   0.07117889594456660,   -22.4 },
    {        13,    1300.0e6, -0.05105567166889130,   0.04235304451947240,   -23.9 },
    {        15,    1500.0e6, -0.05206179726758790,  -0.01341793390782040,   -25.3 },
    {        17,    1700.0e6, -0.01693139697510990,  -0.04019375220830720,   -26.8 },
    {        19,    1900.0e6,  0.01336905646396040,  -0.02196518505614010,   -29.4 },
    {        21,    2100.0e6,  0.01930041172660180,   0.00700495274222676,   -31.6 },
    {        23,    2300.0e6,  0.00792325960858982,   0.01700444802135680,   -33.8 },
    {        25,    2500.0e6, -0.00689706614125314,   0.00854295795383166,   -36.9 },
    {        27,    2700.0e6, -0.00859562436204460,  -0.00250310806964510,   -39.9 },
    {        29,    2900.0e6, -0.00206895439109611,  -0.00601792335701947,   -42.5 },
    {        31,    3100.0e6,  0.00247542816622173,  -0.00242942029483354,   -44.9 },
  };

  NcoNyquistTestStructArray rate2p4875NegTestStructs = {
    // Harmonic, CarrierFreq,  IsimData,              QsimData,            ExpdBFS
    {         1,    -100.0e6, -0.23113092967277800,  -0.43635440213764100,   -00.3 },
    {         3,    -300.0e6, -0.30134116824356200,  -0.00658356283369975,   -10.6 },
    {         5,    -500.0e6, -0.07710987235984610,   0.14770259844142600,   -15.5 },
    {         7,    -700.0e6,  0.06816101356391330,   0.08569640095006280,   -18.7 },
    {         9,    -900.0e6,  0.07958111872840770,  -0.02413291604506910,   -20.6 },
    {        11,   -1100.0e6,  0.00915041123586683,  -0.07127283217847050,   -22.4 },
    {        13,   -1300.0e6, -0.05060224265860550,  -0.04293483457325690,   -23.9 },
    {        15,   -1500.0e6, -0.05208615415946920,   0.01321410102269160,   -25.3 },
    {        17,   -1700.0e6, -0.01722666972558100,   0.04001819227975820,   -26.8 },
    {        19,   -1900.0e6,  0.01322809285686240,   0.02200149674152010,   -29.4 },
    {        21,   -2100.0e6,  0.01934800737083860,  -0.00693080956540515,   -31.6 },
    {        23,   -2300.0e6,  0.00798602362397927,  -0.01703705686636310,   -33.8 },
    {        25,   -2500.0e6, -0.00683194414455088,  -0.00865233491677136,   -36.9 },
    {        27,   -2700.0e6, -0.00858471777834485,   0.00248170981862437,   -39.9 },
    {        29,   -2900.0e6, -0.00218087704145729,   0.00591767308220792,   -42.5 },
    {        31,   -3100.0e6,  0.00245676159115892,   0.00238753336997487,   -44.9 },
  };

  std::vector<NcoNyquistConverterRateStruct> converterRateSamplesStructs = {
    // ConverterRate, Samples, NcoNyquistTestStructArr
    {       1.8125e9,  181250, rate1p8125PosTestStructs },
    {       1.8125e9,  181250, rate1p8125NegTestStructs },
    {       2.4875e9,  248750, rate2p4875PosTestStructs },
    {       2.4875e9,  248750, rate2p4875NegTestStructs },
  };
  // constants
  PinML pinML(Dig_OddA + Dig_EvenA);
  int numPins(pinML.GetNumPins());
  utl_IPinML iPins = UTL_GetInternalPinML(pinML);

  int numActiveSites(0);
  UTL_SiteInfo::GetActiveSites(numActiveSites);

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register& reg(hwc.getRegister());
  Core::Resource wdspRsrc(iPins.GetInternalTesterBusResourceId());

  unsigned const decimation(8192);
  unsigned ddcFactor(2);
  unsigned utpAverages(1);
  unsigned loops(1);
  bool isComplex(true);
  UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);


  if (testNyquistBands) {
    unsigned numCRateTries(0);
    unsigned mapSize = converterRateSamplesStructs.size();
    StringS waveNameS("NCONyquistZonesTest");
    MapChannelToPosNegNyquistTestStructArray mapChannelToNyquistTestStructArr;

    //--------------------------------------------------------------------------
    // Connect 100MHz internal test waveform
    InternalTestWaveform internalTestWaveform(hwc, wdspRsrc); // Destructor disables it.

    for (unsigned cRateCnt(0); cRateCnt < mapSize; ++cRateCnt) {
      bool cRateTryAgain(false);
      auto &cRate = converterRateSamplesStructs[cRateCnt];
      unsigned captureSize(cRate.Samples);
      double converterRate(cRate.ConverterRate);
      NcoNyquistTestStructArray &ncoNyquistTestStructArr(cRate.NcoNyquistTestStructArr);

      // Define Waveform
      FloatM converterRateM(converterRate);
      UnsignedM decimationRatioM(decimation);
      UnsignedM utpAveragesM(utpAverages);
      UnsignedM loopCountM(loops);
      DefineWaveform defineWaveform (waveNameS, pinML, captureSize, converterRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal); // If decimation is not UTL_VOID, sampleRate is really Converter Rate
      UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

      // Execute the tests
      // unsigned testStructSize(rate1p8125TestStructs.size());
      std::vector<double> prevAbsPhase;
      prevAbsPhase.resize((numActiveSites * numPins), 0.0);
      for(auto test : ncoNyquistTestStructArr) {
        unsigned harmonic(test.Harmonic);
        double carrierFreq(test.CarrierFreq);
        double isimData(test.IData);
        double qsimData(test.QData);
        double expdBFS(test.ExpdBFS);

        std::stringstream ss;
        ss << "converterRate:" << std::setprecision(8) << converterRate
           << " harmonic:" << harmonic
           << " carrierFreq:" << carrierFreq;
        subTestHeader(ss.str());

        // Set timeout
        double sampleRate(converterRate/decimation);
        double timeOutSec = 1.25*GetCaptureTime(isComplex, utpAverages, captureSize, sampleRate); // 25% greater than expected capture time
        dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

        // Program and connect NCO
        FloatM1D Carrier(numPins, carrierFreq);
        FloatM1D IF     (numPins, 0.0);
        UTL_DSP_DOWNCONVERSION_STRUCT st(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, st));

        // Is in Sim, load capture memory with expected waveform
        if(isSimMode) {
          int loadSize(captureSize > MAX_CAPT_SAMPLES_COMPLEX_SIM ? MAX_CAPT_SAMPLES_COMPLEX_SIM : captureSize);
          std::vector<LoadCapMemArbData> captureData = {
            {isimData, qsimData, loadSize}
          };
          LoadCaptureMemoryArbitrary loadCaptureMemoryArbitraryDC (pinML, captureData, isComplex);
          captureSize = loadSize; // only try to read up to sim capture size.
        }

        // Prepare
        dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS));
        dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2);

        hwc.usDelay().wait(); // Assure we wait for any backgrounded activity before talking directly to the WDSP.
        // If 1st harmonic then turn off fpga 2X gain to prevent overflow.
        if (harmonic == 1) {
          for (Core::SegmentRsrcIter segIter(wdspRsrc); !segIter.atEnd(); ++segIter) {
            reg.setResource(*segIter);
            reg.write(DIG_DSP,  DIG_DSP_GAIN_2X_WE);
          }
        }

        // Start, Wait, and Stop
        delayMgr->WaitForSystem();
        BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
        VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
        VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

        // Check that overrange is not set
        BoolM1D overrangeM1D(numPins);
        BoolM1D overrangeSimValueM1D(numPins, false);
        VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_OVERRANGE_FLAG, pinML, overrangeM1D, overrangeSimValueM1D));
        VERBOSE_CHECK(checkEqual(pinML, false, overrangeM1D));

        // memory size for complex needs 2x because I data is in even index and Q data is in odd index
        unsigned captureMemSize(captureSize*ddcFactor);
        FloatM2D dataM2DAct(numPins, captureMemSize, -999.0);

        UnsignedM offsetM(0);
        for (int pin_index(0); pin_index < numPins; ++pin_index) {
          ReadRaw(pinML[pin_index], waveform, offsetM, captureMemSize, dataM2DAct, pin_index);

          const FloatM1D dataActM1D(dataM2DAct[pin_index]);

          unsigned siteCnt(0);
          for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
            SITE site(sItr.GetValue());
            unsigned channel(((site - 1) * numPins) + (pin_index + 1));
            unsigned prevIdx((siteCnt * numPins) + pin_index);
            double *ptr_start, *ptr_stop;
            auto tmpRef(dataActM1D[site]);
            tmpRef.GetPointers(ptr_start, ptr_stop);

            double totalI(0.0);
            double totalQ(0.0);
            for (unsigned cnt(0); ptr_start != ptr_stop; ++ptr_start,++cnt) {
              if ((cnt & 1) == 0)
                totalI += *ptr_start;
              else
                totalQ += *ptr_start;
            }
            double averageI(totalI / captureSize);
            double averageQ(totalQ / captureSize);
            double squareI(pow(averageI, 2.0));
            double squareQ(pow(averageQ, 2.0));
            double fS(sqrt(squareI + squareQ));
            double actdBFS(20.0 * log10(fS) + (harmonic == 1 ? 6 : 0)); // Add 6db to 1st harmonic for turning off the 6db gain.
            double absPhase(atan2(averageQ, averageI) * 180 / M_PI);
            double deltaPhase(0.0);

            // calculate deltaPhase
            if (harmonic != 1) {
              if ((absPhase - prevAbsPhase[prevIdx]) > 180.0) {
                deltaPhase = absPhase - prevAbsPhase[prevIdx] - 360.0;
              }
              else if ((absPhase - prevAbsPhase[prevIdx]) < -180.0) {
                deltaPhase = absPhase - prevAbsPhase[prevIdx] + 360.0;
              }
              else {
                deltaPhase = absPhase - prevAbsPhase[prevIdx];
              }
            }
#if 0
            std::cout << " site:"         << site
                      << " pin_index:"    << pin_index
                      << " channel:"      << channel
                      << " prevIdx:"      << prevIdx
                      << " harmonic:"     << harmonic
                      << " averageI:"     << averageI
                      << " averageQ:"     << averageQ
                      << " fS:"           << fS
                      << " actdBFS:"      << actdBFS
                      << " absPhase:"     << absPhase
                      << " prevAbsPhase:" << prevAbsPhase[prevIdx]
                      << " deltaPhase:"   << deltaPhase
                      << std::endl;
#endif

            prevAbsPhase[prevIdx] = absPhase;

            NcoNyquistTestResultStruct testStruct(harmonic, averageI, averageQ, expdBFS, actdBFS, deltaPhase);

            // Fill in the mapChannelToNyquistTestStructArr
            // even number cRateCnt are pos carrier freq, odd number cRateCnt are neg carrier freq
            // once we get a pos/neg pair we can do work on them.
            if (mapChannelToNyquistTestStructArr.find(channel) == mapChannelToNyquistTestStructArr.end()) {
              MapPosNegNyquistTestStructArray mapPosNegNyquistTestStructArr;
              NcoNyquistTestResultStructArray nyquistTestResultStructArr;
              nyquistTestResultStructArr.push_back(testStruct);
              mapPosNegNyquistTestStructArr[cRateCnt] = nyquistTestResultStructArr;
              mapChannelToNyquistTestStructArr[channel] = mapPosNegNyquistTestStructArr;
            }
            else {
              MapPosNegNyquistTestStructArray &mapPosNegNyquistTestStructArr = mapChannelToNyquistTestStructArr[channel];
              if (mapPosNegNyquistTestStructArr.find(cRateCnt) == mapPosNegNyquistTestStructArr.end()) {
                NcoNyquistTestResultStructArray nyquistTestResultStructArr;
                nyquistTestResultStructArr.push_back(testStruct);
                mapPosNegNyquistTestStructArr[cRateCnt] = nyquistTestResultStructArr;
                mapChannelToNyquistTestStructArr[channel] = mapPosNegNyquistTestStructArr;
              }
              else {
                NcoNyquistTestResultStructArray &nyquistTestResultStructArr = mapPosNegNyquistTestStructArr[cRateCnt];
                nyquistTestResultStructArr.push_back(testStruct);
              }
            }
            ++siteCnt;
          }
        }
        BREAKPOINT("AfterTest", ss.str().c_str(), 1);
      }

      // If we have pos and neg carrier freq captures then do the testing on the data.
      if ((cRateCnt & 1) == 1) {
        for (MapChannelToPosNegNyquistTestStructArray::iterator it(mapChannelToNyquistTestStructArr.begin());
             it != mapChannelToNyquistTestStructArr.end(); ++it) {

          unsigned channel(it->first);
          std::stringstream ss1;
          ss1 << " Check captured data channel:" << channel
              << " converterRate:" << std::setprecision(8) << converterRate;
          subTestHeader(ss1.str());

          // for each channel do the test comparisons.
          MapPosNegNyquistTestStructArray &posNegTestStructArry = it->second;
          NcoNyquistTestResultStructArray &posTestResultArr = posNegTestStructArry[cRateCnt - 1];
          NcoNyquistTestResultStructArray &negTestResultArr = posNegTestStructArry[cRateCnt];

          // Test 1: Verify the average posDeltaPhase - average negDeltaPhase is greater than or equal to 60.0 degrees
          // and less than or equal to 300.0 degress.
          // But if the difference is less than 60.0 or greater than 300.0 then we need to do a jesd sync and rerun both
          // pos and neg carrier freqs.
          // If the difference is less than 60.0 degrees 20 times in a row then the test fails.

          unsigned posArrSize(posTestResultArr.size());
          double totalPosDeltaPhase(0.0);
          for(auto data : posTestResultArr) {
            if (data.Harmonic != 1) // skip since no delta
              totalPosDeltaPhase += data.DeltaPhase;
          }
          double averagePosDeltaPhase(totalPosDeltaPhase / posArrSize);

          unsigned negArrSize(negTestResultArr.size());
          double totalNegDeltaPhase(0.0);
          for(auto data : negTestResultArr) {
            if (data.Harmonic != 1) // skip since no delta
              totalNegDeltaPhase += data.DeltaPhase;
          }
          double averageNegDeltaPhase(totalNegDeltaPhase / negArrSize);

          std::cout << " channel:" << channel
                    << " converterRate:" << converterRate
                    << " posArrSize:" << posArrSize
                    << " negArrSize:" << negArrSize
                    << " totalPosDeltaPhase:" << totalPosDeltaPhase
                    << " totalNegDeltaPhase:" << totalNegDeltaPhase
                    << " averagePosDeltaPhase:" << averagePosDeltaPhase
                    << " averageNegDeltaPhase:" << averageNegDeltaPhase
                    << std::endl;

          const double lowDeltaLimit(60.0);
          const double highDeltaLimit(300.0);
          const unsigned MAX_CRATE_TRIES(15);
          double diffDelta(std::abs(averagePosDeltaPhase - averageNegDeltaPhase));
          if ((diffDelta >= lowDeltaLimit) && (diffDelta <= highDeltaLimit)) {
            VERBOSE_CHECK((diffDelta >= lowDeltaLimit) && (diffDelta <= highDeltaLimit));
            numCRateTries = 0;
            setExtendedValidation(true);  // enable extended validation in case it was disabled to run syncJesd.
          }
          else {
            std::cout << " numCRateTries:" << numCRateTries
                      << " channel:"              << channel
                      << " converterRate:"        << converterRate
                      << " posArrSize:"           << posArrSize
                      << " negArrSize:"           << negArrSize
                      << " totalPosDeltaPhase:"   << totalPosDeltaPhase
                      << " totalNegDeltaPhase:"   << totalNegDeltaPhase
                      << " averagePosDeltaPhase:" << averagePosDeltaPhase
                      << " averageNegDeltaPhase:" << averageNegDeltaPhase
                      << " diffDelta:"            << diffDelta
                      << " lowDeltaLimit:"        << lowDeltaLimit
                      << " highDeltaLimit:"       << highDeltaLimit
                      << std::endl;

            if (numCRateTries < MAX_CRATE_TRIES) {
              ++numCRateTries;
              setExtendedValidation(false);  // don't want additional extended validations.
              std::stringstream ss2;
              ss2 << " Retry captured data converterRate:" << std::setprecision(8) << converterRate;
              subTestHeader(ss2.str());
              Core::HWContext::ResourcePusher push(hwc, wdspRsrc);
              WDSPJESDSupport::reference().SyncJesd(hwc);
              cRateTryAgain = true; // Will clear vector of data down below for all channels.
              break;  // break from mapChannelToNyquistTestStructArr for loop
            }
            else {
              VERBOSE_CHECK((diffDelta >= lowDeltaLimit) && (diffDelta <= highDeltaLimit)); // give error
            }
          }

          // Test 2:  Verify each pos I value - each neg I value equals 0 within 0.01 limit.
          // Verify each pos Q value + each neg Q value equals 0  within 0.01 limit.

          VERBOSE_CHECK(posArrSize == negArrSize);

          const double valLimit(0.01);
          if (posArrSize != negArrSize) {
            std::cout << " channel:"       << channel
                      << " converterRate:" << converterRate
                      << " posArrSize:"    << posArrSize
                      << " negArrSize:"    << negArrSize
                      << std::endl;
            VERBOSE_CHECK(posArrSize == negArrSize);
          }
          else {
            for (unsigned idx(0); idx < posArrSize; ++idx) {
              double posI(posTestResultArr[idx].IData);
              double posQ(posTestResultArr[idx].QData);
              double negI(negTestResultArr[idx].IData);
              double negQ(negTestResultArr[idx].QData);

              double idiff(posI - negI);
              double qdiff(posQ + negQ);

              if (idiff > valLimit) {
                std::cout << " channel:"       << channel
                          << " converterRate:" << converterRate
                          << " harmonic:"      << posTestResultArr[idx].Harmonic
                          << " posI:"          << posI
                          << " negI:"          << negI
                          << " idiff:"         << idiff
                          << " valLimit:"      << valLimit
                          << std::endl;
                VERBOSE_CHECK(idiff <= valLimit);
              }
              if (qdiff > valLimit) {
                std::cout << " channel:"       << channel
                          << " converterRate:" << converterRate
                          << " harmonic:"      << posTestResultArr[idx].Harmonic
                          << " posQ:"          << posQ
                          << " negQ:"          << negQ
                          << " qdiff:"         << qdiff
                          << " valLimit:"      << valLimit
                          << std::endl;
                VERBOSE_CHECK(qdiff <= valLimit);
              }
            }
          }

          // Test 3: For each pos dBFS and each neg dBFS verify they are within 6dB of the target dBFS.

          const double dBLimit(6.0);
          for(auto data : posTestResultArr) {
            double expdBFS(data.ExpdBFS);
            double actdBFS(data.ActdBFS);
            double diffdBFS(std::abs(expdBFS - actdBFS));

            if (diffdBFS > dBLimit) {
              std::cout << " channel:"       << channel
                        << " converterRate:" << converterRate
                        << " harmonic:"      << data.Harmonic
                        << " expdBFS:"       << expdBFS
                        << " actdBFS:"       << actdBFS
                        << " diffdBFS:"      << diffdBFS
                        << " dBLimit:"       << dBLimit
                        << std::endl;
              VERBOSE_CHECK(diffdBFS <= dBLimit);
            }
          }

          for(auto data : negTestResultArr) {
            double expdBFS(data.ExpdBFS);
            double actdBFS(data.ActdBFS);
            double diffdBFS(std::abs(expdBFS - actdBFS));

            if (diffdBFS > dBLimit) {
              std::cout << " channel:"       << channel
                        << " converterRate:" << converterRate
                        << " harmonic:"      << data.Harmonic
                        << " expdBFS:"       << expdBFS
                        << " actdBFS:"       << actdBFS
                        << " diffdBFS:"      << diffdBFS
                        << " dBLimit:"       << dBLimit
                        << std::endl;
              VERBOSE_CHECK(diffdBFS <= dBLimit);
            }
          }

          // Test 4: Verify pos deltaPhase max - min value is within limit 60.0 degrees.
          // Verify neg deltaPhase max - min value is within limit 60.0 degrees.
          // If deltaPhase is greater than 60 then add 360 to all negative values and
          // calculate min and max again. If fails again then that's a real fail.
          const unsigned MaxTries(2);
          for (unsigned numTries(0); numTries < MaxTries; ++numTries) {
            double minPosDelta(DBL_MAX), maxPosDelta(-DBL_MAX);

            for(auto data : posTestResultArr) {
              if (data.Harmonic != 1) { // skip since no delta
                double deltaPhase = (data.DeltaPhase + (data.DeltaPhase < 0.0 ? (numTries * 360.0) : 0.0));
                if (deltaPhase < minPosDelta) {
                  minPosDelta = deltaPhase;
                }
                if (deltaPhase > maxPosDelta) {
                  maxPosDelta = deltaPhase;
                }
              }
            }
            double diffPosDelta(maxPosDelta - minPosDelta);
            if ((diffPosDelta > lowDeltaLimit) && (numTries > 0)) {
              std::cout << " channel:"       << channel
                        << " converterRate:" << converterRate
                        << " maxPosDelta:"   << maxPosDelta
                        << " minPosDelta:"   << minPosDelta
                        << " diffPosDelta:"  << diffPosDelta
                        << " lowDeltaLimit:" << lowDeltaLimit
                        << std::endl;
              VERBOSE_CHECK(diffPosDelta <= lowDeltaLimit);
            }
            else if (diffPosDelta <= lowDeltaLimit) {
              VERBOSE_CHECK(diffPosDelta <= lowDeltaLimit);
              break;  // Got a pass break from numTries loop.
            }
          }

          for (unsigned numTries(0); numTries < MaxTries; ++numTries) {
            double minNegDelta(DBL_MAX), maxNegDelta(-DBL_MAX);

            for(auto data : negTestResultArr) {
              if (data.Harmonic != 1) { // skip since no delta
                double deltaPhase = (data.DeltaPhase + (data.DeltaPhase < 0.0 ? (numTries * 360.0) : 0.0));
                if (deltaPhase < minNegDelta) {
                  minNegDelta = deltaPhase;
                }
                if (deltaPhase > maxNegDelta) {
                  maxNegDelta = deltaPhase;
                }
              }
            }
            double diffNegDelta(maxNegDelta - minNegDelta);
            if ((diffNegDelta > lowDeltaLimit) && (numTries > 0)) {
              std::cout << " channel:"       << channel
                        << " converterRate:" << converterRate
                        << " maxNegDelta:"   << maxNegDelta
                        << " minNegDelta:"   << minNegDelta
                        << " diffNegDelta:"  << diffNegDelta
                        << " lowDeltaLimit:" << lowDeltaLimit
                        << std::endl;
              VERBOSE_CHECK(diffNegDelta <= lowDeltaLimit);
            }
            else if (diffNegDelta <= lowDeltaLimit) {
              VERBOSE_CHECK(diffNegDelta <= lowDeltaLimit);
              break;  // Got a pass break from numTries loop.
            }
          }
        }
      }

      // if cRateTryAgain is true then we need to clear the mapChannelToNyquistTestStructArr
      // of it's PosNeg arrays for this group of cRates because we are going to rerun the test.
      if (cRateTryAgain) {
        if ((cRateCnt & 1) == 1) {
          for (MapChannelToPosNegNyquistTestStructArray::iterator it(mapChannelToNyquistTestStructArr.begin());
               it != mapChannelToNyquistTestStructArr.end(); ++it) {

            // Clear NcoNyquistTestResultStructArray for Pos and Neg results for this converter rate.
            MapPosNegNyquistTestStructArray &posNegTestStructArry = it->second;
            NcoNyquistTestResultStructArray &posTestResultArr = posNegTestStructArry[cRateCnt - 1];
            NcoNyquistTestResultStructArray &negTestResultArr = posNegTestStructArry[cRateCnt];
            posTestResultArr.clear();
            negTestResultArr.clear();
          }
        }
        cRateCnt -= 2;  // decrement by 2 because top of for loop will increment so we start on even number (pos carrier).
      }
    }
  }


  // Run the tests again but now program IF to 5Khz and -5Khz.
  // For Positive 5Khz should see a 5Khz tone with I leading Q by 90 degrees.
  // For Negative 5Khz should see a 5khz tone with Q leading I by 90 degrees.

  if (testIFFreq) {
    std::vector<double> IFRateVector = {5.0e3, -5.0e3};
    StringS waveNameS("NCONyquistIFTest");

    //--------------------------------------------------------------------------
    // Connect 100MHz internal test waveform
    InternalTestWaveform internalTestWaveform(hwc, wdspRsrc); // Destructor disables it.

    for (auto &IFRate : IFRateVector) {
      for (auto &cRate : converterRateSamplesStructs) {
        unsigned captureSize(cRate.Samples);
        double converterRate(cRate.ConverterRate);
        NcoNyquistTestStructArray &ncoNyquistTestStructArr(cRate.NcoNyquistTestStructArr);

        // Define Waveform
        FloatM converterRateM(converterRate);
        UnsignedM decimationRatioM(decimation);
        UnsignedM utpAveragesM(utpAverages);
        UnsignedM loopCountM(loops);
        DefineWaveform defineWaveform (waveNameS, pinML, captureSize, converterRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal); // If decimation is not UTL_VOID, sampleRate is really Converter Rate
        UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

        // Execute the tests
        for(auto &test : ncoNyquistTestStructArr) {
          unsigned harmonic(test.Harmonic);
          double carrierFreq(test.CarrierFreq);
          int multiplier(((std::abs(carrierFreq) / converterRate) + 0.5 ) * (carrierFreq >= 0.0 ? 1.0 : -1.0));  // same as excel INT
          double ncoFreq(carrierFreq - (multiplier * converterRate));
          double isimData(test.IData);

          std::stringstream ss;
          ss << " IFRate:" << IFRate
             << " converterRate:" << std::setprecision(8) << converterRate
             << " harmonic:" << harmonic
             << " carrierFreq:" << carrierFreq;
          subTestHeader(ss.str());

          // Set timeout
          double sampleRate(converterRate/decimation);
          double timeOutSec = 1.25*GetCaptureTime(isComplex, utpAverages, captureSize, sampleRate); // 25% greater than expected capture time
          dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

          // Program and connect NCO
          FloatM1D Carrier(numPins, carrierFreq);
          FloatM1D IF     (numPins, IFRate);
          UTL_DSP_DOWNCONVERSION_STRUCT st(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, st));

          // Is in Sim, load capture memory with 5Khz sine wave
          if(isSimMode) {
            int loadSize(captureSize > MAX_CAPT_SAMPLES_COMPLEX_SIM ? MAX_CAPT_SAMPLES_COMPLEX_SIM : captureSize);
            int numAllPins(allDigPins.GetNumPins());
            FloatM1D freqM1D (numAllPins, std::abs(IFRate));
            FloatM1D scaleM1D(numAllPins, std::abs(isimData));
            bool posFreq(IFRate > 0.0 ? true : false);
            double evenChannelPhaseAngleRad(20.0 / 180 * M_PI);
            LoadCaptureMemoryComplex loadCaptureMemoryComplex(loadSize, decimation, converterRate, freqM1D, scaleM1D, posFreq, evenChannelPhaseAngleRad);
            captureSize = loadSize; // only try to read up to sim capture size.
          }

          // Prepare
          dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS));
          dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2);

          hwc.usDelay().wait(); // Assure we wait for any backgrounded activity before talking directly to the WDSP.
          // If 1st harmonic then turn off fpga 2X gain to prevent overflow.
          if (harmonic == 1) {
            for (Core::SegmentRsrcIter segIter(wdspRsrc); !segIter.atEnd(); ++segIter) {
              reg.setResource(*segIter);
              reg.write(DIG_DSP,  DIG_DSP_GAIN_2X_WE);
            }
          }

          // Start, Wait, and Stop
          delayMgr->WaitForSystem();
          BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
          VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
          VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

          // Check that overrange is not set
          BoolM1D overrangeM1D(numPins);
          BoolM1D overrangeSimValueM1D(numPins, false);
          VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_OVERRANGE_FLAG, pinML, overrangeM1D, overrangeSimValueM1D));
          VERBOSE_CHECK(checkEqual(pinML, false, overrangeM1D));

          // memory size for complex needs 2x because I data is in even index and Q data is in odd index
          unsigned captureMemSize(captureSize*ddcFactor);
          FloatM2D dataM2DAct(numPins, captureMemSize, -999.0);

          UnsignedM offsetM(0);
          for (int pin_index(0); pin_index < numPins; ++pin_index) {
            ReadRaw(pinML[pin_index], waveform, offsetM, captureMemSize, dataM2DAct, pin_index);

            // Separate I and Q data
            FloatM1D iArrayM1D, qArrayM1D;
            GetIAndQArrayFromComplexCapture(dataM2DAct[pin_index], iArrayM1D, qArrayM1D);

            // Calculate the phase for the I and Q data in radians
            // Want BestFitSine of pos 5Khz always. Otherwise the phaseDiff will have different rules.
            // We don't check the freq to be 5Khz because if it wasn't then BestFitSine will give us incorrect phaseDiff.
            FloatM1D realResults = MATH.BestFitSine(iArrayM1D, FloatM(std::abs(IFRate)), FloatM(sampleRate), UnsignedM(iArrayM1D.GetSize()));
            FloatM1D complexResults = MATH.BestFitSine(qArrayM1D, FloatM(std::abs(IFRate)), FloatM(sampleRate), UnsignedM(qArrayM1D.GetSize()));

#if 0
            std::stringstream iFile;
            std::stringstream qFile;
            iFile <<  "/tmp/iArray_" << converterRate << "_"<< IFRate << "_" << carrierFreq << "_" << pin_index << ".csv";
            qFile <<  "/tmp/qArray_" << converterRate << "_"<< IFRate << "_" << carrierFreq << "_" << pin_index << ".csv";
            DumpCapture(iArrayM1D, iFile.str().c_str());
            DumpCapture(qArrayM1D, qFile.str().c_str());
#endif

            // Want to verify phase and period of captured data.
            // period should be 1/5Khz,
            // Phase should be I before Q by 90 degrees for +5Khz.
            // Phase should be Q before I by 90 degrees for -5Khz.

            for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
              SITE site(sItr.GetValue());

              double capturePhaseI(realResults[site][1]);
              double capturePhaseQ(complexResults[site][1]);

              // Convert from Radians to Degrees
              double capturePhaseIDeg = MATH.Deg(capturePhaseI);
              double capturePhaseQDeg = MATH.Deg(capturePhaseQ);
              double phaseDiff = (capturePhaseIDeg - capturePhaseQDeg);
              const double phaseLimit(1.0);
              const double expPhaseDiff(90.0);

              if (IFRate > 0.0) {
                // I phase before Q phase expect 90 phaseDiff
                if (phaseDiff < -180.0)
                  phaseDiff += 360.0;  // Add 360 to make positive degrees (90 degrees same as -270 degrees)
                VERBOSE_CHECK((phaseDiff - expPhaseDiff) <= phaseLimit);
                if ((phaseDiff - expPhaseDiff) > phaseLimit) {
                  std::cout << " IFRate:"        << IFRate
                            << " converterRate:" << converterRate
                            << " harmonic:"      << harmonic
                            << " carrierFreq:"   << carrierFreq
                            << " multiplier:"    << multiplier
                            << " ncoFreq:"       << ncoFreq
                            << " pin_index:"     << pin_index
                            << " site:"          << site
                            << " capturePhaseI:" << capturePhaseI
                            << " capturePhaseQ:" << capturePhaseQ
                            << " capturePhaseIDeg:" << capturePhaseIDeg
                            << " capturePhaseQDeg:" << capturePhaseQDeg
                            << " phaseDiff:"     << phaseDiff
                            << std::endl;
                }
              }
              else {
                // Q phase before I phase expect -90 phaseDiff
                if (phaseDiff > 180.0)
                  phaseDiff -= 360.0;  // Subtract 360 to make negative degrees (-90 degrees same as 270 degrees)
                VERBOSE_CHECK((phaseDiff + expPhaseDiff) <= phaseLimit);
                if ((phaseDiff + expPhaseDiff) > phaseLimit) {
                  std::cout << " IFRate:"        << IFRate
                            << " converterRate:" << converterRate
                            << " harmonic:"      << harmonic
                            << " carrierFreq:"   << carrierFreq
                            << " multiplier:"    << multiplier
                            << " ncoFreq:"       << ncoFreq
                            << " pin_index:"     << pin_index
                            << " site:"          << site
                            << " capturePhaseI:" << capturePhaseI
                            << " capturePhaseQ:" << capturePhaseQ
                            << " capturePhaseIDeg:" << capturePhaseIDeg
                            << " capturePhaseQDeg:" << capturePhaseQDeg
                            << " phaseDiff:"     << phaseDiff
                            << std::endl;
                }
              }
            }
            BREAKPOINT("AfterTest", "In NCONyquist IFRate, after ReadRaw", 1);
          }
        }
      }
    }
  }

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test FIR
//------------------------------------------------------------------------------
TEST(FIR)
{
  PrintTestName();

  // To force WDSP_DIG_PR_WAVEFORM_DATA::Read into non-sim logic
  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  if(isSimMode) {
    std::cout << "Skipping TEST(FIR)... This test should only be run on hardware." << std::endl;
    return;
  }

  // reference: http://pdeng.ltx.com/projects/swordfish/phase3-design/SW/Sprint_8_CookedCapture/Sprint_8_CookedCapture.xlsx
  // WDSP_DIG_PR_FIR_FILTER_LOAD
  // Glenn Schuman:
  // Will need help from a DSP knowledgeable person to determine how to test the AD9689 EQFIR support is working.
  // HUT should cover nominal (default FIR coefficients) and extreme FIR coefficients.
  // See http://pdeng.ltx.com/projects/swordfish/phase3-design/System/Sprint_Notes/Sprint8_UT_Ben_Peter.docx

  // FIR Unit Test

  // Inject the 100 MHz signal into the ADC and digitize.
  // Use FIR coefficient set 1 Perform an FFT and confirm that there are frequencies at 100MHz, 300MHz, 500MHz etc. as shown below.

  // <diagram>
  // As an example of what you learn from a Fourier transform,
  // the transform of a square wave shows that is has only odd harmonics
  // and that the amplitude of those harmonics drops in a geometric fashion,
  // with the nth harmonic having 1/n times the amplitude of the fundamental.
  // Source:  http://hyperphysics.phy-astr.gsu.edu/hbase/Audio/fourier.html

  // Now, use FIR coefficient set 2 and retake the data.
  // Do an FFT and confirm that the 100MHz and 300MHz signals are still there, but the 500MHz is greatly reduced.

  // Now use FIR coefficient set 3 and repeat.
  // This time the 100MHz should remain, and the 300 & 500MHz signals should both be reduced.

  // Now use FIR coefficient set 4 and repeat.
  // All 3 frequencies (100, 300, 500MHz) should be greatly reduced.

  // FIR coefficient sets 1, 2, 3, and 4 will come from Peter Ho.
  // Test limits will also come from Peter Ho.

  std::vector<FirTestStruct> firTestStructs = {
    // CoefficientSet    HarmonicAmplitudes
    // --------------  ----------------------
    {               1,  0.0,  -9.3,   -12.6 },
    {               2, -1.41, -9.3,   -90.0 },
    {               3, -2.0,  -100.0, -135.0},
    {               4, -68.0,  -29.0, -24.0 }
  };

  unsigned offset(0);
  UnsignedM offsetM(offset);
  double fullScale(1.02);
  bool dumpM2DToCsv(false);
  using namespace LTXC::WDSP_DIG::SEG1::SAIL;

  PinML pinML(Dig_OddA + Dig_EvenA);
  int numPins(pinML.GetNumPins());
  utl_IPinML iPins = UTL_GetInternalPinML(pinML);
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource wdspRsrc(iPins.GetInternalTesterBusResourceId());

  const unsigned arrSize(48); // 48 coefficients per pin.
  FloatM2D dataM2DSet1(numPins,arrSize);
  FloatM2D dataM2DSet2(numPins,arrSize);
  FloatM2D dataM2DSet3(numPins,arrSize);
  FloatM2D dataM2DSet4(numPins,arrSize);
  for(utl_IPinMLIter pItr = iPins.Begin(); !pItr.End(); ++pItr) {
    SITE site((*pItr).GetSite());
    int pinIndex((*pItr).GetPinIndex());
    for(unsigned idx=0; idx < arrSize; ++idx) {
      dataM2DSet1[site][pinIndex][idx] = intToDouble(firCoeffSet1[idx]);
      dataM2DSet2[site][pinIndex][idx] = intToDouble(firCoeffSet2[idx]);
      dataM2DSet3[site][pinIndex][idx] = intToDouble(firCoeffSet3[idx]);
      dataM2DSet4[site][pinIndex][idx] = intToDouble(firCoeffSet4[idx]);
      //std::cout << "firFilterLoad1: dataM2D: site:" << site << " pinIndex:" << pinIndex << " idx:" << idx << "  " << dataM2DSet1[site][pinIndex][idx] << std::endl;
      //std::cout << "firFilterLoad2: dataM2D: site:" << site << " pinIndex:" << pinIndex << " idx:" << idx << "  " << dataM2DSet2[site][pinIndex][idx] << std::endl;
    }
  }

  unsigned captureSize(0x100000); // 1M Samples
  bool isComplex(false);
  UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);

  // DefineWaveform
  StringS waveNameS("FIRTest");
  double sampleRate(1.999e9);
  FloatM sampleRateM(sampleRate);
  UnsignedM decimationRatioM(1); // will be changed per test iteration
  unsigned utpAverages(1);
  UnsignedM utpAveragesM(utpAverages);
  UnsignedM loopCountM(1);
  DefineWaveform defineWaveform (waveNameS, pinML, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
  UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

  // Set timeout
  double timeOutSec = 1.25*GetCaptureTime(isComplex, utpAverages, captureSize, sampleRate); // 25% greater than expected capture time
  dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

  // Connect 100MHz internal test waveform
  InternalTestWaveform internalTestWaveform(hwc, wdspRsrc); // Destructor disables it.

  // Enable FIR_FITLER
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER, pinML, BoolM1D(numPins, true)));

  // Execute the tests
  for(auto test : firTestStructs) {

    // Prepare
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    // Program FIR Filter Coeffs
    switch(test.CoefficientSet)
    {
      case 1: VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER_LOAD, pinML, dataM2DSet1));
              break;
      case 2: VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER_LOAD, pinML, dataM2DSet2));
              break;
      case 3: VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER_LOAD, pinML, dataM2DSet3));
              break;
      case 4: VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER_LOAD, pinML, dataM2DSet4));
              break;
      default: std::cout << "Valid FIR Coefficients not provided\n";
    }

    // Start, Wait, and Stop
    delayMgr->WaitForSystem();
    BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
    VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

    // Check that overrange is not set
    BoolM1D overrangeM1D(numPins);
    BoolM1D overrangeSimValueM1D(numPins, false);
    VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_OVERRANGE_FLAG, pinML, overrangeM1D, overrangeSimValueM1D));
    VERBOSE_CHECK(checkEqual(pinML, false, overrangeM1D));

    FloatM2D dataM2DAct(numPins, captureSize, -999.0);

    int numSites;
    const SITE *curSites = utl_Sites::GetActiveSites(numSites);
    SITE lastSite(curSites[numSites-1]);

    for (int pinIndex(0); pinIndex < numPins; ++pinIndex) {
      ReadRaw(pinML[pinIndex], waveform, offsetM, captureSize, dataM2DAct, pinIndex);

      for (int siteIdx(0); siteIdx < numSites; ++siteIdx) {
        SITE site(curSites[siteIdx]);
        int pin_index(pinIndex);

        std::ostringstream filename;
        if (dumpM2DToCsv)
          {
            std::string timeNow = currentDateTime();
            if((pin_index == (numPins - 1)) && (site == lastSite)) // Will dump all channels, so only need to do once for last channel
              {
                filename << "/tmp/FirFilter_"
                         << "_CoeffSet" << test.CoefficientSet
                         << "_" << timeNow
                         << ".csv";
                std::cout << "Dumping " << filename.str() << std::endl;
                DumpCapture(dataM2DAct, filename.str().c_str());
              }
          }

        BREAKPOINT("AfterTest", "FIR after ReadRaw", 1);

        FloatS1D dftHarm = MATH.DFTHarmonics(dataM2DAct[site][pin_index], FloatS(100e6), sampleRateM[site], IntS(5) /*numHarms*/);
        double harm1dBFS = 20*log10((dftHarm[3])/fullScale);
        double harm3dBc =  20*log10((dftHarm[9])/(dftHarm[3]));
        double harm5dBc =  20*log10((dftHarm[15])/(dftHarm[3]));
        double tolerance(10.0); // +/- 10 dB

        VERBOSE_CHECK_CLOSE(pinML[pin_index], test.Harmonic_1_Expect, harm1dBFS, tolerance);
        VERBOSE_CHECK_CLOSE(pinML[pin_index], test.Harmonic_3_Expect, harm3dBc,  tolerance);
        if (test.CoefficientSet == 3) { // Tolerance for 500MHz bin is +10 and -75 (expected -125) for third set
          VERBOSE_CHECK(harm5dBc <= -115);
          VERBOSE_CHECK(harm5dBc >= -200);
        }
        else
          VERBOSE_CHECK_CLOSE(pinML[pin_index], test.Harmonic_5_Expect, harm5dBc,  tolerance);

        if ( isDebug() ) {
          std::cout << "Signal Vp = " << dftHarm[0] <<std::endl;
          std::cout << "Pin = " << pinML[pin_index] <<std::endl;
          std::cout << "Site = " << site <<std::endl;
          std::cout << "FIR Coeff Set = " << test.CoefficientSet <<std::endl;
          std::cout << "Peak Amplitude of 1st harmonic (Vp) = " << dftHarm[3] <<std::endl;
          std::cout << "Peak Amplitude of 2nd harmonic (Vp) = " << dftHarm[6] <<std::endl;
          std::cout << "Peak Amplitude of 3rd harmonic (Vp) = " << dftHarm[9] <<std::endl;
          std::cout << "Peak Amplitude of 4th harmonic (Vp) = " << dftHarm[12] <<std::endl;
          std::cout << "Peak Amplitude of 5th harmonic (Vp) = " << dftHarm[15] <<std::endl;
          std::cout << "100MHz Bin (dBFS) = " << harm1dBFS <<std::endl;
          std::cout << "300MHz Bin (dBc) = " << harm3dBc <<std::endl;
          std::cout << "500MHz Bin (dBc) = " << harm5dBc <<std::endl;
        }
      }
    }
  }

  // INITIALIZE will disable FIR_FILTER and write default values into the hardware.
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test FIR_FILTER_LOAD Time
//------------------------------------------------------------------------------
TEST(FirFilterLoadTime)
{
  PrintTestName();

  // To force WDSP_DIG_PR_WAVEFORM_DATA::Read into non-sim logic
  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  // The coefficients don't matter but these come from reddragon swepts coefficients.
  const unsigned arrSize(WDSP_DIG_FIR_FILTER_SAMPLES); // 48 coefficients per pin.
  double firCoefficients[arrSize] = {
     0.006405807722893367,  0.00775736208209018,    0.008817435915362746, 0.009466847397045895,  0.009591228997591824,
     0.009087681194454592,  0.007871286411588692,   0.005881103047690821, 0.003085272495223913, -0.0005150924731186242,
    -0.004883513149751101, -0.009947444815034512,  -0.01559938310770574, -0.02169979098211759,  -0.02808175903874171,
    -0.03455721309970133,  -0.04092439234557966,   -0.04697624464732143, -0.05250932767739915,  -0.05733276866930354,
    -0.06127682471728858,  -0.06420060021313993,   -0.06599851781700426,  0.8833947978379515,   -0.06599851781700426,
    -0.06420060021313993,  -0.06127682471728858,   -0.05733276866930354, -0.05250932767739915,  -0.04697624464732143,
    -0.04092439234557966,  -0.03455721309970133,   -0.02808175903874171, -0.02169979098211759,  -0.01559938310770574,
    -0.009947444815034512, -0.004883513149751101,  -0.0005150924731186242,0.003085272495223913,  0.005881103047690821,
     0.007871286411588692,  0.009087681194454592,   0.009591228997591824, 0.009466847397045895,  0.008817435915362746,
     0.00775736208209018,   0,                      0
  };

  int numTestLoops(1);
  numTestLoops = intVar("FirFilterLoadTime_numTestLoops", numTestLoops);
  std::cout << "numTestLoops:" << numTestLoops << std::endl;
  for (int zz(0); zz < numTestLoops; ++zz) {
    {
      subTestHeader("Single Site Single Pin load coefficients");

      {
        // Create this code block so that SiteSetRestore destructor
        // restores ActiveSites before calling Initialize.
        // Avoid continue statements in this code block.

        Sites site(utl_Sites::GetFirstActiveSite());
        SiteSetRestore siteSetRestore(site);
        int numActiveSites;
        UTL_SiteInfo::GetActiveSites(numActiveSites);

        PinML pinML(Dig_OddA);
        int numPins(pinML.GetNumPins());

        utl_IPinML iPins = UTL_GetInternalPinML(pinML);

        FloatM2D dataM2DSet1(numPins,arrSize);
        for(utl_IPinMLIter pItr = iPins.Begin(); !pItr.End(); ++pItr) {
          SITE site((*pItr).GetSite());
          int pinIndex((*pItr).GetPinIndex());
          std::cout << "site:" << site << " pinIndex:" << pinIndex << std::endl;
          for(unsigned idx=0; idx < arrSize; ++idx) {
            dataM2DSet1[site][pinIndex][idx] = firCoefficients[idx];
          }
        }

        // Enable FIR FILTER
        {
          ExecutionTime executionTime("Single Site Single Pin enable UTL_DSP_PR_FIR_FILTER");
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER, pinML, BoolM1D(numPins, true)));
        }

        // Program FIR Filter Coeffs
        {
          ExecutionTime executionTime("Single Site Single Pin UTL_DSP_PR_FIR_FILTER_LOAD");
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER_LOAD, pinML, dataM2DSet1));
        }

        // Program FIR Filter Coeffs again so nothing should load since same value
        {
          ExecutionTime executionTime("Single Site Single Pin load again UTL_DSP_PR_FIR_FILTER_LOAD");
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER_LOAD, pinML, dataM2DSet1));
        }

        // Disable FIR FILTER
        {
          ExecutionTime executionTime("Single Site Single Pin disable UTL_DSP_PR_FIR_FILTER");
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER, pinML, BoolM1D(numPins, false)));
        }

#if 0
        // Enable FIR FILTER so can disable again
        {
          ExecutionTime executionTime("Single Site Single Pin enable again UTL_DSP_PR_FIR_FILTER");
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER, pinML, BoolM1D(numPins, true)));
        }
#endif

        // Disable FIR FILTER again so nothing should load since same value
        {
          ExecutionTime executionTime("Single Site Single Pin disable again UTL_DSP_PR_FIR_FILTER");
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER, pinML, BoolM1D(numPins, false)));
        }
      }
      VERBOSE(InitAtEndOfTestBlock());
    }

    {
      subTestHeader("Multi Site Multi Pin load same coefficients");

      {
        PinML pinML(allDigPins);
        int numPins(pinML.GetNumPins());

        utl_IPinML iPins = UTL_GetInternalPinML(pinML);

        FloatM2D dataM2DSet1(numPins,arrSize);
        for(utl_IPinMLIter pItr = iPins.Begin(); !pItr.End(); ++pItr) {
          SITE site((*pItr).GetSite());
          int pinIndex((*pItr).GetPinIndex());
          for(unsigned idx=0; idx < arrSize; ++idx) {
            dataM2DSet1[site][pinIndex][idx] = firCoefficients[idx];
          }
        }

        // Enable FIR FILTER
        {
          ExecutionTime executionTime("Multi Site Multi Pin same coeffs enable UTL_DSP_PR_FIR_FILTER");
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER, pinML, BoolM1D(numPins, true)));
        }

        // Program FIR Filter Coeffs
        {
          ExecutionTime executionTime("Multi Site Multi Pin same coeffs UTL_DSP_PR_FIR_FILTER_LOAD");
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER_LOAD, pinML, dataM2DSet1));
        }

        // Program FIR Filter Coeffs again so nothing should load since same value
        {
          ExecutionTime executionTime("Multi Site Multi Pin same coeffs again UTL_DSP_PR_FIR_FILTER_LOAD");
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER_LOAD, pinML, dataM2DSet1));
        }

        // Disable FIR FILTER
        {
          ExecutionTime executionTime("Multi Site Multi Pin same coeffs disable UTL_DSP_PR_FIR_FILTER");
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER, pinML, BoolM1D(numPins, false)));
        }
#if 0
        // Enable FIR FILTER so can disable again
        {
          ExecutionTime executionTime("Multi Site Multi Pin same coeffs enable again UTL_DSP_PR_FIR_FILTER");
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER, pinML, BoolM1D(numPins, true)));
        }
#endif

        // Disable FIR FILTER again so nothing should load since same value
        {
          ExecutionTime executionTime("Multi Site Multi Pin same coeffs disable again UTL_DSP_PR_FIR_FILTER");
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER, pinML, BoolM1D(numPins, false)));
        }
      }
      VERBOSE(InitAtEndOfTestBlock());
    }

    {
      subTestHeader("Multi Site Multi Pin load different coefficients");

      {
        PinML pinML(allDigPins);
        int numPins(pinML.GetNumPins());

        utl_IPinML iPins = UTL_GetInternalPinML(pinML);

        FloatM2D dataM2DSet1(numPins,arrSize);
        for(utl_IPinMLIter pItr = iPins.Begin(); !pItr.End(); ++pItr) {
          SITE site((*pItr).GetSite());
          int pinIndex((*pItr).GetPinIndex());
          for(unsigned idx=0; idx < arrSize; ++idx) {
            double negativeOne(firCoeffSet1[idx] < 0.0 ? -1.0 : 1.0);
            dataM2DSet1[site][pinIndex][idx] = firCoefficients[idx] + (negativeOne * static_cast<double>(pinIndex + site) *0.005);
            // std::cout << "firFilterLoad1: dataM2D: site:" << site << " pinIndex:" << pinIndex << " idx:" << idx << "  " << dataM2DSet1[site][pinIndex][idx] << std::endl;
          }
        }

        // Enable FIR FILTER
        {
          ExecutionTime executionTime("Multi Site Multi Pin different coeffs enable UTL_DSP_PR_FIR_FILTER");
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER, pinML, BoolM1D(numPins, true)));
        }

        // Program FIR Filter Coeffs
        {
          ExecutionTime executionTime("Multi Site Multi Pin different coeffs UTL_DSP_PR_FIR_FILTER_LOAD");
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER_LOAD, pinML, dataM2DSet1));
        }

        // Disable FIR FILTER
        {
          ExecutionTime executionTime("Multi Site Multi Pin different coeffs UTL_DSP_PR_FIR_FILTER");
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER, pinML, BoolM1D(numPins, false)));
        }
      }
      VERBOSE(InitAtEndOfTestBlock());
    }
  }
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1));
}

//------------------------------------------------------------------------------
// Verify reorder table is programmed correctly for all adc decimations : FIXME
//------------------------------------------------------------------------------
TEST(ReorderTableTest)
{
  PrintTestName();

  const double minAdcClk(WDSP_DIG_CONVERTER_RATE_MIN);
  const double maxAdcClk(WDSP_DIG_CONVERTER_RATE_MAX);
  const double ncoFreq1MHz(1e6);

  //----------------------------------------------------------------------------
  struct ReorderTableTestStruct
  {
    unsigned Decimation;
    double ConverterRate;
    double NcoFreq;
    unsigned MinStep;
    unsigned MaxStep;
    unsigned AveStep;
    UTL_COMPLEX_OR_REAL ComplexOrReal;

    // Constructor
    ReorderTableTestStruct(unsigned Decimation,
                           double ConverterRate,
                           double NcoFreq,
                           unsigned MinStep,
                           unsigned MaxStep,
                           unsigned AveStep,
                           UTL_COMPLEX_OR_REAL ComplexOrReal) :
      Decimation(Decimation),
      ConverterRate(ConverterRate),
      NcoFreq(NcoFreq),
      MinStep(MinStep),
      MaxStep(MaxStep),
      AveStep(AveStep),
      ComplexOrReal(ComplexOrReal)
    {}
  };

  // The steps correspond to the decimation groups. members of the group are doubled
  // the previous member (ie 2, 4, 8, 16 are 1 group per converterRate).
  // The steps are how the jesd grabs the same sample instead of setting up the jesd clk.

  std::vector<ReorderTableTestStruct> reorderTableTestStruct = {
    // Decimation   ConverterRate      NCO Freq  MinStep  MaxStep  AveStep  ComplexOrReal
    // ---------- ---------------     ---------  -------  -------  -------  -------------
    {          2,       minAdcClk,            0,       1,       1,       1,       UTL_REAL },
    {          2,           2.5e9,            0,       1,       1,       1,       UTL_REAL },
    {          2,       minAdcClk,  ncoFreq1MHz,       1,       1,       1,    UTL_COMPLEX },
    {          2,          2.5e9,   ncoFreq1MHz,       1,       1,       1,    UTL_COMPLEX },
    {          3,       minAdcClk,            0,       1,       1,       1,       UTL_REAL },
    {          3,       maxAdcClk,            0,       1,       1,       1,       UTL_REAL },
    {          3,       minAdcClk,  ncoFreq1MHz,       1,       1,       1,    UTL_COMPLEX },
    {          3,       maxAdcClk,  ncoFreq1MHz,       1,       1,       1,    UTL_COMPLEX },
    {          4,       minAdcClk,            0,       2,       2,       2,       UTL_REAL },
    {          4,       maxAdcClk,            0,       1,       1,       1,       UTL_REAL },
    {          4,       minAdcClk,  ncoFreq1MHz,       2,       2,       2,    UTL_COMPLEX },
    {          4,       maxAdcClk,  ncoFreq1MHz,       1,       1,       1,    UTL_COMPLEX },
    {          6,       minAdcClk,            0,       1,       3,       2,       UTL_REAL },
    {          6,       maxAdcClk,            0,       1,       3,       2,       UTL_REAL },
    {          6,       minAdcClk,  ncoFreq1MHz,       1,       3,       2,    UTL_COMPLEX },
    {          6,       maxAdcClk,  ncoFreq1MHz,       1,       3,       2,    UTL_COMPLEX },
    {          8,       minAdcClk,            0,       4,       4,       4,       UTL_REAL },
    {          8,       maxAdcClk,            0,       2,       2,       2,       UTL_REAL },
    {          8,       minAdcClk,  ncoFreq1MHz,       4,       4,       4,    UTL_COMPLEX },
    {          8,       maxAdcClk,  ncoFreq1MHz,       2,       2,       2,    UTL_COMPLEX },
    {         10,       minAdcClk,            0,       1,       1,       1,       UTL_REAL },
    {         10,       maxAdcClk,            0,       1,       1,       1,       UTL_REAL },
    {         10,       minAdcClk,  ncoFreq1MHz,       1,       1,       1,    UTL_COMPLEX },
    {         10,       maxAdcClk,  ncoFreq1MHz,       1,       1,       1,    UTL_COMPLEX },
    {         12,       minAdcClk,            0,       3,       5,       4,       UTL_REAL },
    {         12,       maxAdcClk,            0,       3,       5,       4,       UTL_REAL },
    {         12,       minAdcClk,  ncoFreq1MHz,       3,       5,       4,    UTL_COMPLEX },
    {         12,       maxAdcClk,  ncoFreq1MHz,       3,       5,       4,    UTL_COMPLEX },
    {         16,       minAdcClk,            0,       8,       8,       8,       UTL_REAL },
    {         16,       maxAdcClk,            0,       4,       4,       4,       UTL_REAL },
    {         16,       minAdcClk,  ncoFreq1MHz,       8,       8,       8,    UTL_COMPLEX },
    {         16,       maxAdcClk,  ncoFreq1MHz,       4,       4,       4,    UTL_COMPLEX }
  };

  int firCoeffSet[48] = {
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0
  };

  // To force WDSP_DIG_PR_WAVEFORM_DATA::Read into non-sim logic
  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register& reg(hwc.getRegister());
  const WDSPADCSupport &adcRef(WDSPADCSupport::reference());
  bool dumpToCsvs(false);

  // Test constants
  const double tolerance(0.000001);
  unsigned captureSize(0xC000); //48K want 3 ramps captured.
  const unsigned rampStepMultiplier(4); // default multipler for decimation 1

  PinML pinML(Dig_OddA + Dig_EvenA);
  PinML pinOddML(Dig_OddA);
  PinML pinEvenML(Dig_EvenA);
  int numPins(pinML.GetNumPins());
  const utl_IPinML iPins = UTL_GetInternalPinML(pinML);
  Core::Resource pinRsrc(iPins.GetFilteredTesterBusResource());
  unsigned offset(0);
  UnsignedM offsetM(offset);
  StringS waveNameS("ReorderTableTest");
  const unsigned arrSize(48); // 48 coefficients per pin.
  FloatM2D dataM2DSet(numPins,arrSize);

  // Write FIR Coeffs write 0 to regs 0xe00 and 0xe01
  // Only need to write once for entire test as they do not change.
  for(utl_IPinMLIter pItr = iPins.Begin(); !pItr.End(); ++pItr) {
    SITE site((*pItr).GetSite());
    int pinIndex((*pItr).GetPinIndex());
    for(unsigned idx=0; idx < arrSize; ++idx) {
      dataM2DSet[site][pinIndex][idx] = intToDouble(firCoeffSet[idx]);
    }
  }

  // enable and load fir filter coefficients.
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER, pinML, BoolM1D(numPins, true)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER_LOAD, pinML, dataM2DSet));

  {
    subTestHeader("Decimation 1");

    // subtest constants
    // For decimation 1 the ADC has 14-bit ADC codes (for 16bit pad 0's for bit0 and bit1).
    const double rampStep(DIG_MEMDAT_VAL_LSB * rampStepMultiplier);
    const int16_t minADCCode(0x8000);
    const int16_t maxADCCode(0x7ffC);
    const double minConverterVal(DIG_MEMDAT_VAL_LSB * minADCCode);
    const double maxConverterVal(DIG_MEMDAT_VAL_LSB * maxADCCode);
    const double negFS(-1.0 * maxConverterVal); // Should be +FS inverted which is -1 * +FS.
    std::cout << std::setprecision(12) << "minConverterVal:" << minConverterVal << " maxConverterVal:" << maxConverterVal << std::endl;

    // Setup Waveform
    bool isComplex(false);
    unsigned newCaptureSize(ComputeCaptureSize(isComplex, captureSize));
    double converterRate(minAdcClk);
    UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
    double sampleRate(converterRate);
    FloatM sampleRateM(sampleRate);
    UnsignedM decimationRatioM(1);
    unsigned utpAverages(1);
    UnsignedM utpAveragesM(utpAverages);
    UnsignedM loopCountM(1);
    DefineWaveform defineWaveform (waveNameS, pinML, newCaptureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
    UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

    // Set timeout
    double timeOutSec = 1.25*GetCaptureTime(isComplex, utpAverages, newCaptureSize, sampleRate); // 25% greater than expected capture time
    dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

    // Prepare
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    subTestHeader("Ramp on Ch1 and +FS on Ch2");

    hwc.usDelay().wait(); // Assure we wait for any backgrounded activity before talking directly to the WDSP.
    // Start Ramp on Ch1 and +FS on Ch2
    for (Core::RsrcItemIter rsrcItr(pinRsrc); !rsrcItr.atEnd(); ++rsrcItr) {
      int slot = rsrcItr.getSlotId();
      std::string adcRsrcName, adcRegbusName;
      WDSPConfigSupport::getAdcRsrcStrFromRelId(rsrcItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
      Core::Resource adcRsrc(adcRsrcName);
      reg.setResource(adcRsrc);
      WDSPADCSupport:: wdspAdcTestMode patSelect((1 & WDSPConfigSupport::getDspRelChannelId(rsrcItr->getFirstResourceItem())) ? WDSPADCSupport::Ramp : WDSPADCSupport::PlusFullScale);
      Core::HWContext::ResourcePusher push(hwc, *rsrcItr);
      adcRef.SetAdcTestMode(hwc, patSelect);
    }

    if(isSimMode) {
      if (newCaptureSize > MEMDAT_DEPTH_SIM) {
        newCaptureSize = MEMDAT_DEPTH_SIM;
      }

      int loadCaptureSize(newCaptureSize); // needs to be int for LoadCapMemArbData

      std::vector<LoadCapMemArbData> loadCapMemArbDataFS = {
        //   vi,     vq,       numSamples
        { negFS,  negFS,  loadCaptureSize }
      };
      std::vector<LoadCapMemArbData> loadCapMemArbDataRamp = {
        //    vi,                                       vq,                       numSamples,    iStep,    qStep, holdCount
        { maxConverterVal - (1*rampStep),   maxConverterVal - (1*rampStep),  loadCaptureSize, rampStep, rampStep,   1  }
      };
      LoadCaptureMemoryArbitrary loadCaptureMemoryArbitraryFS   (pinEvenML,   loadCapMemArbDataFS, isComplex);
      LoadCaptureMemoryArbitrary loadCaptureMemoryArbitraryRamp ( pinOddML, loadCapMemArbDataRamp, isComplex);
    }

    // Perform the capture
    delayMgr->WaitForSystem();
    BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
    VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

    // Check that Ch1 (and Ch3) are ramps while Ch2 (and Ch4) are +FS
    unsigned captureMemSize(newCaptureSize * (isComplex ? 2 : 1));
    FloatM2D dataM2DAct(numPins, captureMemSize, -999.0);
    bool posRamp(true);
    for (int pin_index(0); pin_index < numPins; ++pin_index) {
     VERBOSE(ReadRaw(pinML[pin_index], waveform, UnsignedM(offset), captureMemSize, dataM2DAct, pin_index));
     if (dumpToCsvs) {
        std::ostringstream filename;
        filename << "/tmp/ReorderTableDec1_"
          << "_PinInx_" <<pin_index + 1
          << ".csv";
        std::cout << "Dumping " << filename.str() << std::endl;
        DumpCapture(dataM2DAct, filename.str().c_str());
      }

      if (((pin_index + 1) % 2) == 0) { // Even Chans have ADCInvert so need -FS
        VERBOSE_CHECK(isFullScale(dataM2DAct[pin_index], captureMemSize, negFS, tolerance));
      }
      else // Odd Chans
        VERBOSE_CHECK(isRamp(dataM2DAct[pin_index], captureMemSize, rampStep, rampStepMultiplier, rampStepMultiplier, rampStepMultiplier, minConverterVal, maxConverterVal, tolerance, posRamp));
    }

    BREAKPOINT("AfterTest", "Reorder Table Decimation=1, Ramp on Odd Chans, +FS on Even Chans", 1);

    subTestHeader("+FS on Ch1 and Ramp on Ch2");

    // subtest constants
    const int16_t invertMinADCCode(-1 * maxADCCode);
    const int16_t invertMaxADCCode(~minADCCode);
    double invertMinConverterVal(invertMinADCCode * DIG_MEMDAT_VAL_LSB);
    double invertMaxConverterVal(invertMaxADCCode * DIG_MEMDAT_VAL_LSB);
    posRamp = false;

    std::cout << "invertMinConverterVal:" << invertMinConverterVal
              << " invertMaxConverterVal:" << invertMaxConverterVal
              << std::hex
               << " invertMinADCCode:0x" << invertMinADCCode
              << " invertMaxADCCode:0x" << invertMaxADCCode
              << std::dec << std::endl;

    // Start +FS on Ch1 and Ramp on Ch2
    for (Core::RsrcItemIter rsrcItr(pinRsrc); !rsrcItr.atEnd(); ++rsrcItr) {
      int slot = rsrcItr.getSlotId();
      std::string adcRsrcName, adcRegbusName;
      WDSPConfigSupport::getAdcRsrcStrFromRelId(rsrcItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
      Core::Resource adcRsrc(adcRsrcName);
      reg.setResource(adcRsrc);
      WDSPADCSupport:: wdspAdcTestMode patSelect((1 & WDSPConfigSupport::getDspRelChannelId(rsrcItr->getFirstResourceItem())) ? WDSPADCSupport::PlusFullScale : WDSPADCSupport::Ramp);
      Core::HWContext::ResourcePusher push(hwc, *rsrcItr);
      adcRef.SetAdcTestMode(hwc, patSelect);
    }

    if(isSimMode) {
      if (newCaptureSize > MEMDAT_DEPTH_SIM) {
        newCaptureSize = MEMDAT_DEPTH_SIM;
      }

      int loadCaptureSize(newCaptureSize); // needs to be int for LoadCapMemArbData

      std::vector<LoadCapMemArbData> loadCapMemArbDataFS = {
        //                   vi,                     vq,   numSamples
        { maxConverterVal,  maxConverterVal,  loadCaptureSize }
      };
      std::vector<LoadCapMemArbData> loadCapMemArbDataRamp = {
        //                   vi,                                    vq,                       numSamples,         iStep,         qStep, holdCount
        { invertMinConverterVal + (1*rampStep),   invertMinConverterVal + (1*rampStep),  loadCaptureSize, (-1*rampStep), (-1*rampStep),   1  }
      };
      LoadCaptureMemoryArbitrary loadCaptureMemoryArbitraryFS   ( pinOddML,   loadCapMemArbDataFS, isComplex);
      LoadCaptureMemoryArbitrary loadCaptureMemoryArbitraryRamp (pinEvenML, loadCapMemArbDataRamp, isComplex);
    }

    // Perform the capture
    delayMgr->WaitForSystem();
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
    VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

    // Check that Ch1 (and Ch3) are +FS while Ch2 (and Ch4) are Ramps

    for (int pin_index(0); pin_index < numPins; ++pin_index) {
      VERBOSE(ReadRaw(pinML[pin_index], waveform, UnsignedM(offset), captureMemSize, dataM2DAct, pin_index));

      if (((pin_index + 1) % 2) == 0) // Even Chans
        VERBOSE_CHECK(isRamp(dataM2DAct[pin_index], captureMemSize, rampStep, rampStepMultiplier, rampStepMultiplier, rampStepMultiplier, invertMinConverterVal, invertMaxConverterVal, tolerance, posRamp));
      else // Odd Chans
        VERBOSE_CHECK(isFullScale(dataM2DAct[pin_index], captureMemSize, maxConverterVal, tolerance));
    }
    BREAKPOINT("AfterTest", "Reorder Table Decimation=1, +FS on Odd Chans, Ramp on Even Chans", 1);

    // put back to initial state
    VERBOSE(InitAtEndOfTestBlock());
  }

  {
    subTestHeader("Real Decimations 2-16");

    // subtest constants
    // For decimation 2-16 the ADC has 16-bit ADC codes.
    const int16_t minADCCode(0x8000);
    const int16_t maxADCCode(0x7ffF);
    const double minConverterVal(DIG_MEMDAT_VAL_LSB * minADCCode);
    const double maxConverterVal(DIG_MEMDAT_VAL_LSB * maxADCCode);
    std::cout << std::setprecision(12) << "minConverterVal:" << minConverterVal << " maxConverterVal:" << maxConverterVal << std::endl;

    // Setup Waveform
    bool isComplex(false);
    // unsigned newCaptureSize(ComputeCaptureSize(isComplex, captureSize));
    UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);

    FloatM sampleRateM(minAdcClk); // Will change in test loop
    UnsignedM decimationRatioM(1); // Will change in test loop
    unsigned utpAverages(1);
    UnsignedM utpAveragesM(utpAverages);
    UnsignedM loopCountM(1);
    DefineWaveform defineWaveform (waveNameS, pinML, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
    UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

    // Execute the tests
    for(auto test : reorderTableTestStruct)
    {
      if (test.ComplexOrReal == UTL_COMPLEX)
        continue;

      unsigned localCaptureSize((captureSize * rampStepMultiplier) / test.AveStep);
      unsigned newCaptureSize(ComputeCaptureSize(isComplex, localCaptureSize));
      const double rampStep(DIG_MEMDAT_VAL_LSB * test.AveStep);
      defineWaveform.SetSampleRateAndDecimationRatio(test.ConverterRate, test.Decimation);
      defineWaveform.SetPoints(newCaptureSize);

      std::cout << "\nReal Decimation:" << test.Decimation
                << " ConverterRate:" << test.ConverterRate
                << " NCO Freq:" << test.NcoFreq
                << " MinStep:" << test.MinStep
                << " MaxStep:" << test.MaxStep
                << " AveStep:" << test.AveStep
                << " localCaptureSize:" << localCaptureSize
                << " newCaptureSize:" << newCaptureSize
                << std::endl;

      // Set timeout
      double timeOutSec = 1.25*GetCaptureTime(isComplex, utpAverages, newCaptureSize, test.ConverterRate/test.Decimation); // 25% greater than expected capture time
      dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

      // Prepare
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

      subTestHeader("Ramp on Ch1 and Zero on Ch2");

      hwc.usDelay().wait(); // Assure we wait for any backgrounded activity before talking directly to the WDSP.
      // Start Ramp on Ch1 and +FS on Ch2
      // The output is after the decimation stage in the ADC so the ramp will be the same across decimations.
      for (Core::RsrcItemIter rsrcItr(pinRsrc); !rsrcItr.atEnd(); ++rsrcItr) {
        int slot = rsrcItr.getSlotId();
        std::string adcRsrcName, adcRegbusName;
        WDSPConfigSupport::getAdcRsrcStrFromRelId(rsrcItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
        Core::Resource adcRsrc(adcRsrcName);
        reg.setResource(adcRsrc);
        bool oddChan((1 & WDSPConfigSupport::getDspRelChannelId(rsrcItr->getFirstResourceItem())) ? true : false);
        WDSPADCSupport:: wdspAdcTestMode patSelect(oddChan ? WDSPADCSupport::Ramp : WDSPADCSupport::PlusFullScale);
        Core::HWContext::ResourcePusher push(hwc, *rsrcItr);
        adcRef.SetAdcTestMode(hwc, patSelect);
      }

      // Enable Patterns for DDC0
      Core::HWContext::ResourcePusher push(hwc, pinRsrc);
      adcRef.SetDdcTestEnable(hwc, true /*enable*/, 0);
      adcRef.SetDdcTestEnable(hwc, false /*disable*/, 1);

      if(isSimMode) {
        if (newCaptureSize > MEMDAT_DEPTH_SIM) {
          newCaptureSize = MEMDAT_DEPTH_SIM;
        }

        int loadCaptureSize(newCaptureSize); // needs to be int for LoadCapMemArbData

        std::vector<LoadCapMemArbData> loadCapMemArbDataZero = {
          // vi, vq,   numSamples
          {   0,  0,  loadCaptureSize }
        };
        std::vector<LoadCapMemArbData> loadCapMemArbDataRamp = {
          //             vi,                              vq,                       numSamples,    iStep,    qStep, holdCount
          { maxConverterVal - (1*rampStep),   maxConverterVal - (1*rampStep),  loadCaptureSize, rampStep, rampStep,   1  }
        };
        LoadCaptureMemoryArbitrary loadCaptureMemoryArbitraryZero(pinEvenML, loadCapMemArbDataZero, isComplex);
        LoadCaptureMemoryArbitrary loadCaptureMemoryArbitraryRamp( pinOddML, loadCapMemArbDataRamp, isComplex);
      }

      // Perform the capture
      delayMgr->WaitForSystem();
      BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
      VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
      VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

      unsigned captureMemSize(newCaptureSize * (isComplex ? 2 : 1));
      FloatM2D dataM2DAct(numPins, captureMemSize, -999.0);
      bool posRamp(true);
      // Check that Ch1 (and Ch3) are ramps while Ch2 (and Ch4) are 0
      for (int pin_index(0); pin_index < numPins; ++pin_index) {
        VERBOSE(ReadRaw(pinML[pin_index], waveform, UnsignedM(offset), captureMemSize, dataM2DAct, pin_index));
        if(dumpToCsvs) {
          std::ostringstream filename;
          filename << "/tmp/ReorderTableDec_" << test.Decimation
            << "_ConvRate_" << test.ConverterRate << "_"
            << CpuTickTime::readCpuClockCount()
            << "_PinInx_" << pin_index + 1
            << ".csv";
          std::cout << "Dumping " << filename.str() << std::endl;
          DumpCapture(dataM2DAct, filename.str().c_str());
        }

        if (((pin_index + 1) % 2) == 0) // Even Chans
          VERBOSE_CHECK(isZero(dataM2DAct[pin_index], captureMemSize, tolerance));
        else // Odd Chans
          VERBOSE_CHECK(isRamp(dataM2DAct[pin_index], captureMemSize, rampStep, test.MinStep, test.MaxStep, test.AveStep, minConverterVal, maxConverterVal, tolerance, posRamp));
      }
      BREAKPOINT("AfterTest", "Reorder Table Decimations: 2-16, Ramp on Odd Chans, 0 on Even Chans", 1);

      // Disable patterns for DDC0 and enable them for DDC1
      adcRef.SetDdcTestEnable(hwc, false /*disable*/, 0);
      adcRef.SetDdcTestEnable(hwc, true /*enable*/, 1);

      subTestHeader("Zero on Ch1 and Ramp on Ch2");

      // subtest constants
      const int16_t invertMinADCCode(-1 * maxADCCode);
      const int16_t invertMaxADCCode(~minADCCode);
      const double invertMinConverterVal(invertMinADCCode * DIG_MEMDAT_VAL_LSB);
      const double invertMaxConverterVal(invertMaxADCCode * DIG_MEMDAT_VAL_LSB);
      posRamp = false;

      std::cout << "invertMinConverterVal:" << invertMinConverterVal
              << " invertMaxConverterVal:" << invertMaxConverterVal
              << std::hex
               << " invertMinADCCode:0x" << invertMinADCCode
              << " invertMaxADCCode:0x" << invertMaxADCCode
              << std::dec << std::endl;

      if(isSimMode) {
        if (newCaptureSize > MEMDAT_DEPTH_SIM) {
          newCaptureSize = MEMDAT_DEPTH_SIM;
        }

        int loadCaptureSize(newCaptureSize); // needs to be int for LoadCapMemArbData

        std::vector<LoadCapMemArbData> loadCapMemArbDataZero = {
          // vi, vq,   numSamples
          {   0,  0,  loadCaptureSize }
        };
        std::vector<LoadCapMemArbData> loadCapMemArbDataRamp = {
          //                   vi,                                     vq,                      numSamples,         iStep,         qStep, holdCount
          { invertMinConverterVal + (1*rampStep),   invertMinConverterVal + (1*rampStep),  loadCaptureSize, (-1*rampStep), (-1*rampStep),   1  }
        };
        LoadCaptureMemoryArbitrary loadCaptureMemoryArbitraryZero(pinOddML, loadCapMemArbDataZero, isComplex);
        LoadCaptureMemoryArbitrary loadCaptureMemoryArbitraryRamp( pinEvenML, loadCapMemArbDataRamp, isComplex);
      }

      // Perform the capture
      delayMgr->WaitForSystem();
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
      VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
      VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

      // Check that Ch1 (and Ch3) are 0 while Ch2 (and Ch4) are ramps

      for (int pin_index(0); pin_index < numPins; ++pin_index) {
        VERBOSE(ReadRaw(pinML[pin_index], waveform, UnsignedM(offset), captureMemSize, dataM2DAct, pin_index));

        if (((pin_index + 1) % 2) == 0) // Even Chans
          VERBOSE_CHECK(isRamp(dataM2DAct[pin_index], captureMemSize, rampStep, test.MinStep, test.MaxStep, test.AveStep, invertMinConverterVal, invertMaxConverterVal, tolerance, posRamp));
        else // Odd Chans
          VERBOSE_CHECK(isZero(dataM2DAct[pin_index], captureMemSize, tolerance));
      }
      BREAKPOINT("AfterTest", "Reorder Table Decimations: 2-16, 0 on Odd Chans, ramp on Even Chans", 1);

      // Disable patterns for DDC1
      adcRef.SetDdcTestEnable(hwc, false /*disable*/, 1);
    }
    // put back to initial state
    VERBOSE(InitAtEndOfTestBlock());
  }

  {
    subTestHeader("Complex Decimations 2-16, I Data");

    // subtest constants
    // For decimation 2-16 the ADC has 16-bit ADC codes.
    const int16_t minADCCode(0x8000);
    const int16_t maxADCCode(0x7ffF);
    const double minConverterVal(DIG_MEMDAT_VAL_LSB * minADCCode);
    const double maxConverterVal(DIG_MEMDAT_VAL_LSB * maxADCCode);
    std::cout << std::setprecision(12) << "minConverterVal:" << minConverterVal << " maxConverterVal:" << maxConverterVal << std::endl;

    // Setup Waveform
    bool isComplex(true);
    // unsigned newCaptureSize(ComputeCaptureSize(isComplex, captureSize));
    UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);

    FloatM sampleRateM(minAdcClk); // Will change in test loop
    UnsignedM decimationRatioM(1); // Will change in test loop
    unsigned utpAverages(1);
    UnsignedM utpAveragesM(utpAverages);
    UnsignedM loopCountM(1);
    DefineWaveform defineWaveform (waveNameS, pinML, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
    UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

    // Execute the tests
    for(auto test : reorderTableTestStruct)
    {
      if (test.ComplexOrReal == UTL_REAL)
        continue;

      unsigned localCaptureSize((captureSize * rampStepMultiplier) / test.AveStep);
      unsigned newCaptureSize(ComputeCaptureSize(isComplex, localCaptureSize));
      const double rampStep(DIG_MEMDAT_VAL_LSB * test.AveStep);
      defineWaveform.SetSampleRateAndDecimationRatio(test.ConverterRate, test.Decimation);
      defineWaveform.SetPoints(newCaptureSize);

      std::cout << "\nComplexI Decimation:" << test.Decimation
                << " ConverterRate:" << test.ConverterRate
                << " NCO Freq:" << test.NcoFreq
                << " MinStep:" << test.MinStep
                << " MaxStep:" << test.MaxStep
                << " AveStep:" << test.AveStep
                << " localCaptureSize:" << localCaptureSize
                << " newCaptureSize:" << newCaptureSize
                << std::endl;

      // Set timeout
      double timeOutSec = 1.25*GetCaptureTime(isComplex, utpAverages, newCaptureSize, test.ConverterRate/test.Decimation); // 25% greater than expected capture time
      dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

      // Program and connect NCO
      FloatM1D Carrier(numPins, ncoFreq1MHz);
      FloatM1D IF     (numPins, 0.0);
      UTL_DSP_DOWNCONVERSION_STRUCT st(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, st));

      // Prepare
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

      subTestHeader("Ramp Ch1 I and +FS on Ch1 Q and Zero on Ch2");

      hwc.usDelay().wait(); // Assure we wait for any backgrounded activity before talking directly to the WDSP.
      // Start Ramp on Adc ChA (I Data) and +FS on Adc ChB (Q Data)
      for (Core::RsrcItemIter rsrcItr(pinRsrc); !rsrcItr.atEnd(); ++rsrcItr) {
        int slot = rsrcItr.getSlotId();
        std::string adcRsrcName, adcRegbusName;
        WDSPConfigSupport::getAdcRsrcStrFromRelId(rsrcItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
        Core::Resource adcRsrc(adcRsrcName);
        reg.setResource(adcRsrc);
        bool oddChan((1 & WDSPConfigSupport::getDspRelChannelId(rsrcItr->getFirstResourceItem())) ? true : false);
        WDSPADCSupport:: wdspAdcTestMode patSelect(oddChan ? WDSPADCSupport::Ramp : WDSPADCSupport::PlusFullScale);
        Core::HWContext::ResourcePusher push(hwc, *rsrcItr);
        adcRef.SetAdcTestMode(hwc, patSelect);
      }

      // Enable Patterns for DDC0
      Core::HWContext::ResourcePusher push(hwc, pinRsrc);
      adcRef.SetDdcTestEnable(hwc, true /*enable*/, 0);
      adcRef.SetDdcTestEnable(hwc, false /*disable*/, 1);

      if(isSimMode) {
        if (newCaptureSize > MEMDAT_DEPTH_SIM) {
          newCaptureSize = MEMDAT_DEPTH_SIM;
        }

        int loadCaptureSize(newCaptureSize); // needs to be int for LoadCapMemArbData

        std::vector<LoadCapMemArbData> loadCapMemArbDataZero = {
          // vi, vq,   numSamples
          {   0,  0,  loadCaptureSize }
        };
        std::vector<LoadCapMemArbData> loadCapMemArbDataRampFS = {
          //             vi,                               vq,       numSamples,    iStep, qStep, holdCount
          { maxConverterVal - (1*rampStep),   maxConverterVal,  loadCaptureSize, rampStep,     0,   1  }
        };
        LoadCaptureMemoryArbitrary loadCaptureMemoryArbitraryZero(pinEvenML, loadCapMemArbDataZero, isComplex);
        LoadCaptureMemoryArbitrary loadCaptureMemoryArbitraryRamp( pinOddML, loadCapMemArbDataRampFS, isComplex);
      }

      // If Decimation 3 then turn off GAIN_2X
      if (test.Decimation == 3) {
        bool enable(false);
        Core::HWContext::ResourcePusher push(hwc, pinRsrc);
        InternalGain2X(hwc,enable);
      }

      // Perform the capture
      delayMgr->WaitForSystem();
      BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
      VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
      VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

      // If Decimation 3 then restore GAIN_2X
      if (test.Decimation == 3) {
        bool enable(true);
        Core::HWContext::ResourcePusher push(hwc, pinRsrc);
        InternalGain2X(hwc,enable);
      }

      bool iDataIsRamp(true);
      bool posRamp(true);
      unsigned captureMemSize(newCaptureSize * (isComplex ? 2 : 1));
      FloatM2D dataM2DAct(numPins, captureMemSize, -999.0);
      // Check that Odd Chan I are ramps, Q Data is +FS. Even Chans I/Q data is 0
      for (int pin_index(0); pin_index < numPins; ++pin_index) {
        VERBOSE(ReadRaw(pinML[pin_index], waveform, UnsignedM(offset), captureMemSize, dataM2DAct, pin_index));
        if(dumpToCsvs) {
          std::ostringstream filename;
          filename << "/tmp/ComplexIDataReorderTableDec_" << test.Decimation
            << "_ConvRate_" << test.ConverterRate << "_"
            << CpuTickTime::readCpuClockCount()
            << "_PinInx_" << pin_index + 1
            << ".csv";
          std::cout << "Dumping " << filename.str() << std::endl;
          DumpCapture(dataM2DAct, filename.str().c_str());
        }

        if (((pin_index + 1) % 2) == 0) // Even Chans
          VERBOSE_CHECK(isZero(dataM2DAct[pin_index], captureMemSize, tolerance));
        else // Odd Chans
          VERBOSE_CHECK(isComplexRampAndFS(dataM2DAct[pin_index], captureMemSize, rampStep, test.MinStep, test.MaxStep, test.AveStep, minConverterVal, maxConverterVal, tolerance, maxConverterVal, iDataIsRamp, posRamp));
      }
      BREAKPOINT("AfterTest", "Reorder Table Decimations: 2-16, Complex, Ramp on Odd Chan I, +FS on Odd Chan Q, 0 on Even Chans", 1);

      // Disable patterns for DDC0 and enable them for DDC1
      adcRef.SetDdcTestEnable(hwc, false /*disable*/, 0);
      adcRef.SetDdcTestEnable(hwc, true /*enable*/, 1);

      subTestHeader("Zero on Ch1 and Ramp on Ch2 I and -FS on Ch2 Q");

      // subtest constants
      const int16_t invertMinADCCode(-1 * maxADCCode);
      const int16_t invertMaxADCCode(~minADCCode);
      const double invertMinConverterVal(invertMinADCCode * DIG_MEMDAT_VAL_LSB);
      const double invertMaxConverterVal(invertMaxADCCode * DIG_MEMDAT_VAL_LSB);
      posRamp = false;

      std::cout << "invertMinConverterVal:" << invertMinConverterVal
              << " invertMaxConverterVal:" << invertMaxConverterVal
              << std::hex
               << " invertMinADCCode:0x" << invertMinADCCode
              << " invertMaxADCCode:0x" << invertMaxADCCode
              << std::dec << std::endl;

      if(isSimMode) {
        if (newCaptureSize > MEMDAT_DEPTH_SIM) {
          newCaptureSize = MEMDAT_DEPTH_SIM;
        }

        int loadCaptureSize(newCaptureSize); // needs to be int for LoadCapMemArbData

        std::vector<LoadCapMemArbData> loadCapMemArbDataZero = {
          // vi, vq,   numSamples
          {   0,  0,  loadCaptureSize }
        };
        std::vector<LoadCapMemArbData> loadCapMemArbDataRampFS = {
          //                   vi,                                     vq,       numSamples,          iStep, qStep, holdCount
          { invertMinConverterVal + (1*rampStep),   invertMinConverterVal,  loadCaptureSize, (-1 *rampStep),     0,   1  }
        };
        LoadCaptureMemoryArbitrary loadCaptureMemoryArbitraryZero( pinOddML,   loadCapMemArbDataZero, isComplex);
        LoadCaptureMemoryArbitrary loadCaptureMemoryArbitraryRamp(pinEvenML, loadCapMemArbDataRampFS, isComplex);
      }

      // If Decimation 3 then turn off GAIN_2X
      if (test.Decimation == 3) {
        bool enable(false);
        Core::HWContext::ResourcePusher push(hwc, pinRsrc);
        InternalGain2X(hwc,enable);
      }

      // Perform the capture
      delayMgr->WaitForSystem();
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
      VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
      VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

      // If Decimation 3 then restore GAIN_2X
      if (test.Decimation == 3) {
        bool enable(true);
        Core::HWContext::ResourcePusher push(hwc, pinRsrc);
        InternalGain2X(hwc,enable);
      }

      // Check that Even Chan I are ramps, Q Data is -FS. Odd Chans I/Q data is 0

      for (int pin_index(0); pin_index < numPins; ++pin_index) {
        VERBOSE(ReadRaw(pinML[pin_index], waveform, UnsignedM(offset), captureMemSize, dataM2DAct, pin_index));

        if (((pin_index + 1) % 2) == 0) { // Even Chans
          VERBOSE_CHECK(isComplexRampAndFS(dataM2DAct[pin_index], captureMemSize, rampStep, test.MinStep, test.MaxStep, test.AveStep, invertMinConverterVal, invertMaxConverterVal, tolerance, invertMinConverterVal, iDataIsRamp, posRamp));
        }
        else // Odd Chans
          VERBOSE_CHECK(isZero(dataM2DAct[pin_index], captureMemSize, tolerance));
      }
      BREAKPOINT("AfterTest", "Reorder Table Decimations: 2-16, Complex, Ramp on Even Chan I, -FS on Even Chan Q, 0 on Odd Chans", 1);

      // Disable NCO
      UTL_DSP_DOWNCONVERSION_STRUCT st2(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, st));

      // Disable patterns for DDC1
      adcRef.SetDdcTestEnable(hwc, false /*disable*/, 1);
    }
    // put back to initial state
    VERBOSE(InitAtEndOfTestBlock());
  }

  {
    subTestHeader("Complex Decimations 2-16, Q Data");

    // subtest constants
    // For decimation 2-16 the ADC has 16-bit ADC codes.
    const int16_t minADCCode(0x8000);
    const int16_t maxADCCode(0x7ffF);
    const double minConverterVal(DIG_MEMDAT_VAL_LSB * minADCCode);
    const double maxConverterVal(DIG_MEMDAT_VAL_LSB * maxADCCode);
    std::cout << std::setprecision(12) << "minConverterVal:" << minConverterVal << " maxConverterVal:" << maxConverterVal << std::endl;

    // Setup Waveform
    bool isComplex(true);
    // unsigned newCaptureSize(ComputeCaptureSize(isComplex, captureSize));
    UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);

    FloatM sampleRateM(minAdcClk); // Will change in test loop
    UnsignedM decimationRatioM(1); // Will change in test loop
    unsigned utpAverages(1);
    UnsignedM utpAveragesM(utpAverages);
    UnsignedM loopCountM(1);
    DefineWaveform defineWaveform (waveNameS, pinML, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
    UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

    // Execute the tests
    for(auto test : reorderTableTestStruct)
    {
      if (test.ComplexOrReal == UTL_REAL)
        continue;

      unsigned localCaptureSize((captureSize * rampStepMultiplier) / test.AveStep);
      unsigned newCaptureSize(ComputeCaptureSize(isComplex, localCaptureSize));
      const double rampStep(DIG_MEMDAT_VAL_LSB * test.AveStep);
      defineWaveform.SetSampleRateAndDecimationRatio(test.ConverterRate, test.Decimation);
      defineWaveform.SetPoints(newCaptureSize);

      std::cout << "\nComplexQ Decimation:" << test.Decimation
                << " ConverterRate:" << test.ConverterRate
                << " NCO Freq:" << test.NcoFreq
                << " MinStep:" << test.MinStep
                << " MaxStep:" << test.MaxStep
                << " AveStep:" << test.AveStep
                << " localCaptureSize:" << localCaptureSize
                << " newCaptureSize:" << newCaptureSize
                << std::endl;

      // Set timeout
      double timeOutSec = 1.25*GetCaptureTime(isComplex, utpAverages, newCaptureSize, test.ConverterRate/test.Decimation); // 25% greater than expected capture time
      dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

      // Program and connect NCO
      FloatM1D Carrier(numPins, ncoFreq1MHz);
      FloatM1D IF     (numPins, 0.0);
      UTL_DSP_DOWNCONVERSION_STRUCT st(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, st));

      // Prepare
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

      subTestHeader("Ramp Ch1 Q and +FS on Ch1 I and Zero on Ch2");

      hwc.usDelay().wait(); // Assure we wait for any backgrounded activity before talking directly to the WDSP.
      // Start +FS on Adc ChA (I Data) an Ramp on Adc ChB (Q Data)
      for (Core::RsrcItemIter rsrcItr(pinRsrc); !rsrcItr.atEnd(); ++rsrcItr) {
        int slot = rsrcItr.getSlotId();
        std::string adcRsrcName, adcRegbusName;
        WDSPConfigSupport::getAdcRsrcStrFromRelId(rsrcItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
        Core::Resource adcRsrc(adcRsrcName);
        reg.setResource(adcRsrc);
        bool oddChan((1 & WDSPConfigSupport::getDspRelChannelId(rsrcItr->getFirstResourceItem())) ? true : false);
        WDSPADCSupport:: wdspAdcTestMode patSelect(oddChan ? WDSPADCSupport::PlusFullScale : WDSPADCSupport::Ramp);
        Core::HWContext::ResourcePusher push(hwc, *rsrcItr);
        adcRef.SetAdcTestMode(hwc, patSelect);
      }

      // Enable Patterns for DDC0
      Core::HWContext::ResourcePusher push(hwc, pinRsrc);
      adcRef.SetDdcTestEnable(hwc, true /*enable*/, 0);
      adcRef.SetDdcTestEnable(hwc, false /*disable*/, 1);

      if(isSimMode) {
        if (newCaptureSize > MEMDAT_DEPTH_SIM) {
          newCaptureSize = MEMDAT_DEPTH_SIM;
        }

        int loadCaptureSize(newCaptureSize); // needs to be int for LoadCapMemArbData

        std::vector<LoadCapMemArbData> loadCapMemArbDataZero = {
          // vi, vq,   numSamples
          {   0,  0,  loadCaptureSize }
        };
        std::vector<LoadCapMemArbData> loadCapMemArbDataRampFS = {
          //             vi,               vq,                     numSamples, iStep,     qStep, holdCount
          { maxConverterVal,  maxConverterVal - (1*rampStep), loadCaptureSize,     0,  rampStep,   1  }
        };
        LoadCaptureMemoryArbitrary loadCaptureMemoryArbitraryZero(pinEvenML, loadCapMemArbDataZero, isComplex);
        LoadCaptureMemoryArbitrary loadCaptureMemoryArbitraryRamp( pinOddML, loadCapMemArbDataRampFS, isComplex);
      }

      // If Decimation 3 then turn off GAIN_2X
      if (test.Decimation == 3) {
        bool enable(false);
        Core::HWContext::ResourcePusher push(hwc, pinRsrc);
        InternalGain2X(hwc,enable);
      }

      // Perform the capture
      delayMgr->WaitForSystem();
      BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
      VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
      VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

      // If Decimation 3 then restore GAIN_2X
      if (test.Decimation == 3) {
        bool enable(true);
        Core::HWContext::ResourcePusher push(hwc, pinRsrc);
        InternalGain2X(hwc,enable);
      }

      bool iDataIsRamp(false);
      bool posRamp(true);
      unsigned captureMemSize(newCaptureSize * (isComplex ? 2 : 1));
      FloatM2D dataM2DAct(numPins, captureMemSize, -999.0);
      // Check that Odd Chan I are ramps, Q Data is +FS. Even Chans I/Q data is 0
      for (int pin_index(0); pin_index < numPins; ++pin_index) {
        VERBOSE(ReadRaw(pinML[pin_index], waveform, UnsignedM(offset), captureMemSize, dataM2DAct, pin_index));
        if(dumpToCsvs) {
          std::ostringstream filename;
          filename << "/tmp/ComplexIDataReorderTableDec_" << test.Decimation
            << "_ConvRate_" << test.ConverterRate << "_"
            << CpuTickTime::readCpuClockCount()
            << "_PinInx_" << pin_index + 1
            << ".csv";
          std::cout << "Dumping " << filename.str() << std::endl;
          DumpCapture(dataM2DAct, filename.str().c_str());
        }

        if (((pin_index + 1) % 2) == 0) // Even Chans
          VERBOSE_CHECK(isZero(dataM2DAct[pin_index], captureMemSize, tolerance));
        else // Odd Chans
          VERBOSE_CHECK(isComplexRampAndFS(dataM2DAct[pin_index], captureMemSize, rampStep, test.MinStep, test.MaxStep, test.AveStep, minConverterVal, maxConverterVal, tolerance, maxConverterVal, iDataIsRamp, posRamp));
      }
      BREAKPOINT("AfterTest", "Reorder Table Decimations: 2-16, Complex, +FS on Odd Chan I, Ramp on Odd Chan Q, 0 on Even Chans", 1);

      // Disable patterns for DDC0 and enable them for DDC1
      adcRef.SetDdcTestEnable(hwc, false /*disable*/, 0);
      adcRef.SetDdcTestEnable(hwc, true /*enable*/, 1);

      subTestHeader("Zero on Ch1 and Ramp on Ch2 Q and -FS on Ch2 I");

      // subtest constants
      const int16_t invertMinADCCode(-1 * maxADCCode);
      const int16_t invertMaxADCCode(~minADCCode);
      const double invertMinConverterVal(invertMinADCCode * DIG_MEMDAT_VAL_LSB);
      const double invertMaxConverterVal(invertMaxADCCode * DIG_MEMDAT_VAL_LSB);
      posRamp = false;

      std::cout << "invertMinConverterVal:" << invertMinConverterVal
                << " invertMaxConverterVal:" << invertMaxConverterVal
                << std::hex
                << " invertMinADCCode:0x" << invertMinADCCode
                << " invertMaxADCCode:0x" << invertMaxADCCode
                << std::dec << std::endl;

      if(isSimMode) {
        if (newCaptureSize > MEMDAT_DEPTH_SIM) {
          newCaptureSize = MEMDAT_DEPTH_SIM;
        }

        int loadCaptureSize(newCaptureSize); // needs to be int for LoadCapMemArbData

        std::vector<LoadCapMemArbData> loadCapMemArbDataZero = {
          // vi, vq,   numSamples
          {   0,  0,  loadCaptureSize }
        };
        std::vector<LoadCapMemArbData> loadCapMemArbDataRampFS = {
          //                   vi,                      vq,                     numSamples, iStep,         qStep, holdCount
          { invertMinConverterVal,   invertMinConverterVal + (1*rampStep), loadCaptureSize,     0,  (-1*rampStep),   1  }
        };
        LoadCaptureMemoryArbitrary loadCaptureMemoryArbitraryZero( pinOddML,   loadCapMemArbDataZero, isComplex);
        LoadCaptureMemoryArbitrary loadCaptureMemoryArbitraryRamp(pinEvenML, loadCapMemArbDataRampFS, isComplex);
      }

      // If Decimation 3 then turn off GAIN_2X
      if (test.Decimation == 3) {
        bool enable(false);
        Core::HWContext::ResourcePusher push(hwc, pinRsrc);
        InternalGain2X(hwc,enable);
      }

      // Perform the capture
      delayMgr->WaitForSystem();
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
      VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
      VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

      // If Decimation 3 then restore GAIN_2X
      if (test.Decimation == 3) {
        bool enable(true);
        Core::HWContext::ResourcePusher push(hwc, pinRsrc);
        InternalGain2X(hwc,enable);
      }

      // Check that Even Chan I are ramps, Q Data is +FS. Odd Chans I/Q data is 0

      for (int pin_index(0); pin_index < numPins; ++pin_index) {
        VERBOSE(ReadRaw(pinML[pin_index], waveform, UnsignedM(offset), captureMemSize, dataM2DAct, pin_index));

       if (((pin_index + 1) % 2) == 0) { // Even Chans
          VERBOSE_CHECK(isComplexRampAndFS(dataM2DAct[pin_index], captureMemSize, rampStep, test.MinStep, test.MaxStep, test.AveStep, invertMinConverterVal, invertMaxConverterVal, tolerance, invertMinConverterVal, iDataIsRamp, posRamp));
        }
        else // Odd Chans
          VERBOSE_CHECK(isZero(dataM2DAct[pin_index], captureMemSize, tolerance));
      }
      BREAKPOINT("AfterTest", "Reorder Table Decimations: 2-16, Complex, -FS on Even Chan I, Ramp on Even Chan Q, 0 on Odd Chans", 1);

      // Disable NCO
      UTL_DSP_DOWNCONVERSION_STRUCT st2(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, st));

      // Disable patterns for DDC1
      adcRef.SetDdcTestEnable(hwc, false /*disable*/, 1);
    }
    // put back to initial state
    VERBOSE(InitAtEndOfTestBlock());
  }

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test Skip Unnecessary Hardware Programming - for Engineering characterization
//------------------------------------------------------------------------------
TEST(SkipUnnecessaryHwPrograming)
{
  PrintTestName();

  // To force WDSP_DIG_PR_WAVEFORM_DATA::Read into non-sim logic
  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  // Constants for all tests
  PinML pinML(Dig_B);
  int numPins(pinML.GetNumPins());
  const int numExecutions = 1000;
  const UnsignedM captureSizeM = 1024;
  const UnsignedM utpAveragesM = 1;
  const UnsignedM loopCountM = 1;
  const UTL_COMPLEX_OR_REAL complexType = UTL_REAL;

  // First waveform to program
  StringS         First_WaveNameS("First_WaveName");
  StringM1D       First_WaveNameM1D(numPins);
  FloatM const    First_SampleRateM(WDSP_DIG_CONVERTER_RATE_MIN);
  UnsignedM const First_DecimationRatio = 1;
  DefineWaveform  First_Waveform(First_WaveNameS, pinML, captureSizeM, First_SampleRateM, First_DecimationRatio, utpAveragesM, loopCountM, complexType);

  // Second waveform to program
  StringS         Second_WaveNameS("Second_WaveName");
  StringM1D       Second_WaveNameM1D(numPins);
  FloatM const    Second_SampleRateM(WDSP_DIG_CONVERTER_RATE_2500M);
  UnsignedM const Second_DecimationRatio = 1;
  DefineWaveform  Second_Waveform(Second_WaveNameS, pinML, captureSizeM, Second_SampleRateM, Second_DecimationRatio, utpAveragesM, loopCountM, complexType);

  // Get the execution time to program clock multiple times with different values
  ExecutionTime *diff_ExecutionTime = new ExecutionTime("Program clock 1000 times with different values");
  for(int i(0); i < numExecutions; ++i) {
    if(i % 2)
      dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, First_WaveNameM1D);
    else
      dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, Second_WaveNameM1D); // different
    dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2); // programs the clock subsystem
  }
  delete diff_ExecutionTime; // Destructor prints the execution time

  // Get the execution time to program clock multiple times with identical values
  ExecutionTime *same_ExecutionTime = new ExecutionTime("Program clock 1000 times with identical values");
  for(int i(0); i < numExecutions; ++i) {
    if(i % 2)
      dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, First_WaveNameM1D);
    else
      dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, First_WaveNameM1D); // same
    dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2); // programs the clock subsystem
  }
  delete same_ExecutionTime; // Destructor prints the execution time

  // Initialize at end of TEST
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Tests Cross Segment triggering for different site combinations.
//------------------------------------------------------------------------------
TEST(CpuTrigCount)
{
  PrintTestName();

  // All tests will use Pins Dig_OddA and Dig_EvenA
  //
  // Pin        SITE_1          SITE_2          SITE_3          SITE_4
  // ---------- --------------  --------------  --------------  --------------
  // Dig_OddA   @Slot0.DIG_1_A  @Slot0.DIG_3_A  @Slot1.DIG_1_A  @Slot1.DIG_3_A
  // Dig_EvenA  @Slot0.DIG_2_A  @Slot0.DIG_4_A  @Slot1.DIG_2_A  @Slot1.DIG_4_A

  std::vector<Sites> sites;
  int numSites;
  const SITE *curSites = utl_Sites::GetActiveSites(numSites);

  if(maxSites == 4) { // "AdapterBoard_wdsp_dig"
    if(numSites == 4) {
      sites.push_back(SITE_1);
      sites.push_back(SITE_2);
      sites.push_back(SITE_3);
      sites.push_back(SITE_4);
      sites.push_back(SITE_1 + SITE_2);
      sites.push_back(SITE_1 + SITE_3);
      sites.push_back(SITE_1 + SITE_4);
      sites.push_back(SITE_2 + SITE_3);
      sites.push_back(SITE_2 + SITE_4);
      sites.push_back(SITE_3 + SITE_4);
      sites.push_back(SITE_1 + SITE_2 + SITE_3);
      sites.push_back(SITE_1 + SITE_2 + SITE_4);
      sites.push_back(SITE_1 + SITE_3 + SITE_4);
      sites.push_back(SITE_2 + SITE_3 + SITE_4);
      sites.push_back(SITE_1 + SITE_2 + SITE_3 + SITE_4);
    }
    else if((numSites == 2) ||(numSites == 3)) {
      // use 2 sets of sites
      // firstActiveSite
      // firstActiveSite + nextActiveSite
      Sites newSites(NO_SITES);
      for (int ii(0); ii<2; ++ii) {
        newSites += curSites[ii];
        sites.push_back(newSites);
      }
    }
    else if(numSites == 1) {
      sites.push_back(utl_Sites::GetFirstActiveSite());
    }
    // NO SITES site loop is NOP (no test).
  }

  std::vector<PinML> pinMLs = { Dig_A , Dig_OddA, Dig_EvenA };

  // Test constants
  StringS waveNameS ("CpuTrigCount");

  double sampleRate(WDSP_DIG_SAMPLE_RATE_MIN);
  FloatM sampleRateM(sampleRate);

  int captureSize(10000);
  UnsignedM captureSizeM(captureSize);

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register& reg(hwc.getRegister());

  // Set timeout just once for all tests
  bool isComplex(false);
  unsigned utpAverages(1);
  double timeOutSec = 1.25*GetCaptureTime(isComplex, utpAverages, captureSize, sampleRate); // 25% greater than expected capture time
  dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

  for(auto testSites : sites)
  {
    {
      // Create this code block so that SiteSetRestore destructor
      // restores ActiveSites before calling Initialize.
      // Avoid continue statements in this code block.
      SiteSetRestore siteSetRestore(testSites);

      for(auto pinML : pinMLs) {
        std::stringstream ss;
        ss << "CpuTrigCount: testSites " << testSites << " pins " << pinML;
        subTestHeader(ss.str());

        int numPins(pinML.GetNumPins());
        StringM1D waveNameM1D(numPins, waveNameS);

        // DefineWaveform
        DefineWaveform defineWaveform (waveNameS, pinML, captureSizeM, sampleRateM);

        // Prepare
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, waveNameM1D));
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

        // Start Capture
        delayMgr->WaitForSystem();
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));

        // all pins should start and not timeout.
        BoolM1D actWaitValM1D(numPins);
        BoolM1D expWaitValM1D(numPins, false);
        delayMgr->WaitForSystem();
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
        VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
        VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D));

        // Verify DIG_TRG_CPU_CNT
        IntM1D expTrgCpuCnt(numPins, 0);
        getExpCpuTrigs(expTrgCpuCnt, numPins);

        IntM1D actTrgCpuCnt;
        VERBOSE(actTrgCpuCnt = (ReadRegister(DIG_TRG_CPU_CNT, reg, pinML)));
        VERBOSE_CHECK(checkEqual(pinML, expTrgCpuCnt, actTrgCpuCnt));

      }
    }
    // Initialize after SiteSetRestore destructor restores ActiveSites
    VERBOSE(InitAtEndOfTestBlock());
  }
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1));
}

//------------------------------------------------------------------------------
TEST(TriggerConnectRegisters)
{
  // Similar to EUT TriggerConnect because DMDx needs hardware to readback EVMAP register correctly
  // because EVMAP is a hydrant.

  PrintTestName();

  StringS syncRef("syncTest");
  unsigned short MAX_SYNCLINE(8);

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register& reg(hwc.getRegister());

  subTestHeader("Trigger Connect different sync lines");
  {
    KayakValMap kayakValMap;           // <slot, syncline value in kayak>
    KayakTrgStartMap kayakTrgStartMap; // <slot, syncline/chan>
    EvMapValMap evmapValMap;           // <slot, map<chan, EVMAP val>>
    PinML pinML(Dig_OddA + Dig_EvenA);
    int numPins = pinML.GetNumPins();
    IntM1D syncLineM1D(numPins, 1);
    utl_IPinML iPins = UTL_GetInternalPinML (pinML);
    unsigned cnt(0);
    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); ++piter) {
      int slot((*piter).GetBoardSlot());
      int chan((*piter).GetBoardChannel());
      uint16_t syncline(cnt % MAX_SYNCLINE);
      syncLineM1D[(*piter).GetSite()][(*piter).GetPinIndex()] = syncline;

      if (isDMDx()) {
        int evmapPtrVal = (chan & 1) ? 1 : 4; // ch1 is PTR 1, ch2 is PTR 4
        uint32_t evmapVal (((0 << EVMAP_OUT_OFFSET) & EVMAP_OUT) |            // input event from segment
                              ((evmapPtrVal << EVMAP_PTR_OFFSET) & EVMAP_PTR) | // event number (start)
                             ((syncline << EVMAP_EV_OFFSET) & EVMAP_EV));       // syncline
        evmapValMap[slot][chan] = evmapVal;
      }
      else { // PAX
        if (kayakValMap.find(slot) == kayakValMap.end()) {
          kayakValMap[slot] = ((1 << syncline) & TRG_EXT_RCV_Kayak_SEL);
        }
        else {
          kayakValMap[slot] |=  ((1 << syncline) & TRG_EXT_RCV_Kayak_SEL);
        }

        // calculate syncline value for TRG_START_REG.
        uint16_t val((syncline & TRG_START_SEL_Kayak_CH1));
        uint16_t chanVal(val << (TRG_START_SEL_Kayak_CH2_OFFSET * (chan - 1)));
        if (kayakTrgStartMap.find(slot) == kayakTrgStartMap.end()) {
          kayakTrgStartMap[slot] = chanVal;
        }
        else {
          kayakTrgStartMap[slot] |=  chanVal;
        }
      }
      ++cnt;
    }

    // connect
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, pinML,
                                 UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK, DSP_TRIGGER_START, DSP_TRIGGER_RISING, syncRef, syncLineM1D, UTL_VOID, UTL_VOID)));

    VERBOSE(validateTriggerConnect(pinML, reg, syncLineM1D, kayakValMap, kayakTrgStartMap, evmapValMap));

    // disconnect a syncline by setting only single site active (disable SITE_2)
    {
      subTestHeader("Trigger disconnect SITE_2 sync line");

      if ((false == ActiveSites.IsSiteEnabled(SITE_1)) || (false == ActiveSites.IsSiteEnabled(SITE_2))) {
        std::cout << "Skipping subtest Trigger disconnect SITE_2 sync line" << std::endl;
      }
      else {
        SiteSetRestore siteSetRestore(SITE_2);
        PinML oddML(Dig_OddA);
        int numOddPins = oddML.GetNumPins();
        IntM1D oddSyncLineM1D(numOddPins, 1);
        utl_IPinML iOddPins = UTL_GetInternalPinML (oddML);
        cnt = 1;
        for (utl_IPinMLIter odditer = iOddPins.Begin(); !odditer.End(); ++odditer) {
          int slot((*odditer).GetBoardSlot());
          int chan((*odditer).GetBoardChannel());
          uint16_t syncline(cnt % MAX_SYNCLINE);
          oddSyncLineM1D[(*odditer).GetSite()][(*odditer).GetPinIndex()] = syncline;
          kayakValMap[slot] &= (~((1 << syncline) & TRG_EXT_RCV_Kayak_SEL));

          // calculate syncline value for TRG_START_REG.
          uint16_t chanVal(0x7 << (TRG_START_SEL_Kayak_CH2_OFFSET * (chan - 1)));
          kayakTrgStartMap[slot] &=  ~chanVal;
          ++cnt;
        }

        // disconnect SITE_2
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, oddML,
                                     UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_DISCONNECT_TASK, DSP_TRIGGER_START, DSP_TRIGGER_RISING, syncRef, oddSyncLineM1D, UTL_VOID, UTL_VOID)));

        // cannot call validateTriggerConnect or validateTriggerDisconnect because pins are mixed.
        // For DMDx EVMAP is not written to clear the syncbus.
        // Only check PAx kayak registers

        if (false == isDMDx()) { // PAx
          // CHECK kayak registers for correct value
          Core::Resource oddrsrc(iOddPins.GetFilteredTesterBusResource());
          for (Core::SlotRsrcIter i_slot(oddrsrc); !i_slot.atEnd(); ++i_slot) {
            // Core::HWContext::ResourcePusher push(hwc, *i_slot);
            Core::Resource brdRsrc(*i_slot);
            int slot(brdRsrc.getSlotId());
            Core::Instrument &instr(brdRsrc.getInstrument());
            reg.setRegisterBus(instr.getRegisterBusByName("Kayak")); // Set the Kayak register bus from the instrument

            unsigned actExtKayakVal(reg.read(TRG_EXT_RCV_Kayak) & TRG_EXT_RCV_Kayak_SEL);
            CHECK_EQUAL(kayakValMap[slot], actExtKayakVal);
            if (kayakValMap[slot] != actExtKayakVal) {
              std::cout << std::hex << "kayakVal 0x" << kayakValMap[slot] << " actExtKayakVal 0x" << actExtKayakVal << std::dec << std::endl;
            }
            unsigned actIntKayakVal(reg.read(TRG_INT_RCV_Kayak) & TRG_INT_RCV_Kayak_SEL);
            CHECK_EQUAL(kayakValMap[slot], actIntKayakVal);
            if (kayakValMap[slot] != actIntKayakVal) {
              std::cout << std::hex << "kayakVal 0x" << kayakValMap[slot] << " actIntKayakVal 0x" << actIntKayakVal << std::dec << std::endl;
            }
            unsigned actTrgStartSel(reg.read(TRG_START_SEL_Kayak));
            CHECK_EQUAL(kayakTrgStartMap[slot], actTrgStartSel);
            if (kayakTrgStartMap[slot] != actTrgStartSel) {
              std::cout << std::hex << "kayakTrgStart 0x" << kayakTrgStartMap[slot] << " actTrgStartSel 0x" << actTrgStartSel << std::dec << std::endl;
            }
          }
        } // end PAx

        // Check SAIL Register
        for (utl_IPinMLIter odditer = iOddPins.Begin(); !odditer.End(); ++odditer) {
          reg.setResource((*odditer).GetTesterBusResourceItem());
          unsigned actDigSyncBus(reg.read(DIG_SYNC_BUS) & DIG_SYNC_BUS_START_ENABLE);
          unsigned expDigSyncBus(0x0);
          CHECK_EQUAL(expDigSyncBus, actDigSyncBus);
          if (expDigSyncBus != actDigSyncBus) {
            std::cout << std::hex << "expDigSyncBus 0x" << expDigSyncBus << " actDigSyncBus 0x" << actDigSyncBus << std::dec << std::endl;
          }
        }
      }
    }

    // disconnect all pins now passing UTL_VOID for unused parameters
    subTestHeader("Disconnect all pins");
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, pinML,
                         UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_DISCONNECT_TASK, DSP_TRIGGER_START, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)));

    VERBOSE(validateTriggerDisconnect(pinML, reg));
  }

  subTestHeader("Trigger Connect then Connect Internal");
  {
    KayakValMap kayakValMap;           // <slot, syncline value in kayak>
    KayakTrgStartMap kayakTrgStartMap; // <slot, syncline/chan>
    EvMapValMap evmapValMap;           // <slot, map<chan, EVMAP val>>
    PinML pinML(Dig_OddA + Dig_EvenA);
    int numPins = pinML.GetNumPins();
    IntM1D syncLineM1D(numPins, 1);
    utl_IPinML iPins = UTL_GetInternalPinML (pinML);
    unsigned cnt(0);

    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); ++piter) {
      int slot((*piter).GetBoardSlot());
      int chan((*piter).GetBoardChannel());
      uint16_t syncline(cnt % MAX_SYNCLINE);
      syncLineM1D[(*piter).GetSite()][(*piter).GetPinIndex()] = syncline;

      if (isDMDx()) {
        int evmapPtrVal = (chan & 1) ? 1 : 4; // ch1 is PTR 1, ch2 is PTR 4
        uint32_t evmapVal (((0 << EVMAP_OUT_OFFSET) & EVMAP_OUT) |            // input event from segment
                              ((evmapPtrVal << EVMAP_PTR_OFFSET) & EVMAP_PTR) | // event number (start)
                             ((syncline << EVMAP_EV_OFFSET) & EVMAP_EV));       // syncline
        evmapValMap[slot][chan] = evmapVal;
      }
      else { // PAX
        if (kayakValMap.find(slot) == kayakValMap.end()) {
          kayakValMap[slot] = ((1 << syncline) & TRG_EXT_RCV_Kayak_SEL);
        }
        else {
          kayakValMap[slot] |=  ((1 << syncline) & TRG_EXT_RCV_Kayak_SEL);
        }

        // calculate syncline value for TRG_START_REG.
        uint16_t val((syncline & TRG_START_SEL_Kayak_CH1));
        uint16_t chanVal(val << (TRG_START_SEL_Kayak_CH2_OFFSET * (chan - 1)));
        if (kayakTrgStartMap.find(slot) == kayakTrgStartMap.end()) {
          kayakTrgStartMap[slot] = chanVal;
        }
        else {
          kayakTrgStartMap[slot] |=  chanVal;
        }
      } // end PAx
      ++cnt;
    }

    // connect
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, pinML,
                                 UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK, DSP_TRIGGER_START, DSP_TRIGGER_RISING, syncRef, syncLineM1D, UTL_VOID, UTL_VOID)));

    VERBOSE(validateTriggerConnect(pinML, reg, syncLineM1D, kayakValMap, kayakTrgStartMap, evmapValMap));

    // Connect Internal
    subTestHeader("Connect Internal Task");
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, pinML,
                         UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK, DSP_TRIGGER_START, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)));

    // For DMDx EVMAP is not written to clear the syncbus.
    // Only check PAx kayak registers

    if (false == isDMDx()) { // PAx
      // CHECK kayak registers for correct value
      // CONNECT_INTERNAL removes the resource from kayak.
      Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
      for (Core::SlotRsrcIter i_slot(rsrc); !i_slot.atEnd(); ++i_slot) {
        Core::Resource brdRsrc(*i_slot);
        Core::Instrument &instr(brdRsrc.getInstrument());
        reg.setRegisterBus(instr.getRegisterBusByName("Kayak")); // Set the Kayak register bus from the instrument

        unsigned actExtKayakVal(reg.read(TRG_EXT_RCV_Kayak) & TRG_EXT_RCV_Kayak_SEL);
        unsigned expExtKayakVal(0);
        CHECK_EQUAL(expExtKayakVal, actExtKayakVal);
        if (expExtKayakVal != actExtKayakVal) {
          std::cout << std::hex << "expExtKayakVal 0x" << expExtKayakVal << " actExtKayakVal 0x" << actExtKayakVal << std::dec << std::endl;
        }
        unsigned actIntKayakVal(reg.read(TRG_INT_RCV_Kayak) & TRG_INT_RCV_Kayak_SEL);
        unsigned expIntKayakVal(0);
        CHECK_EQUAL(expIntKayakVal, actIntKayakVal);
        if (expIntKayakVal != actIntKayakVal) {
          std::cout << std::hex << "expIntKayakVal 0x" <<expIntKayakVal << " actIntKayakVal 0x" << actIntKayakVal << std::dec << std::endl;
        }
        unsigned actTrgStartSel(reg.read(TRG_START_SEL_Kayak));
        unsigned expTrgStartSel(0);
        CHECK_EQUAL(expTrgStartSel, actTrgStartSel);
        if (expTrgStartSel != actTrgStartSel) {
          std::cout << std::hex << "expTrgStartSel 0x" << expTrgStartSel << " actTrgStartSel 0x" << actTrgStartSel << std::dec << std::endl;
        }
      }
    } // end PAx

    // Check SAIL Register
    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); ++piter) {
      reg.setResource((*piter).GetTesterBusResourceItem());
      unsigned actDigSyncBus(reg.read(DIG_SYNC_BUS) & DIG_SYNC_BUS_START_ENABLE);
      unsigned expDigSyncBus(DIG_SYNC_BUS_START_ENABLE);
      CHECK_EQUAL(expDigSyncBus, actDigSyncBus);
      if (expDigSyncBus != actDigSyncBus) {
        std::cout << std::hex << "expDigSyncBus 0x" << expDigSyncBus << " actDigSyncBus 0x" << actDigSyncBus << std::dec << std::endl;
      }
    }

    // disconnect all pins now passing UTL_VOID for unused parameters
    subTestHeader("Disconnect all pins");
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, pinML,
                         UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_DISCONNECT_TASK, DSP_TRIGGER_START, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)));

    VERBOSE(validateTriggerDisconnect(pinML, reg));
  }

  subTestHeader("Trigger Connect Even pins");
  {
    KayakValMap kayakValMap;           // <slot, syncline value in kayak>
    KayakTrgStartMap kayakTrgStartMap; // <slot, syncline/chan>
    EvMapValMap evmapValMap;           // <slot, map<chan, EVMAP val>>
    PinML pinML(Dig_EvenA);
    PinML oddML(Dig_OddA);
    int numPins = pinML.GetNumPins();
    IntM1D syncLineM1D(numPins, 1);
    utl_IPinML iPins = UTL_GetInternalPinML (pinML);
    unsigned cnt(0);

    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); ++piter) {
      int slot((*piter).GetBoardSlot());
      int chan((*piter).GetBoardChannel());
      uint16_t syncline(cnt % MAX_SYNCLINE);
      syncLineM1D[(*piter).GetSite()][(*piter).GetPinIndex()] = syncline;

      if (isDMDx()) {
        int evmapPtrVal = (chan & 1) ? 1 : 4; // ch1 is PTR 1, ch2 is PTR 4
        uint32_t evmapVal (((0 << EVMAP_OUT_OFFSET) & EVMAP_OUT) |            // input event from segment
                              ((evmapPtrVal << EVMAP_PTR_OFFSET) & EVMAP_PTR) | // event number (start)
                             ((syncline << EVMAP_EV_OFFSET) & EVMAP_EV));       // syncline
        evmapValMap[slot][chan] = evmapVal;
      }
      else { // PAX
        if (kayakValMap.find(slot) == kayakValMap.end()) {
          kayakValMap[slot] = ((1 << syncline) & TRG_EXT_RCV_Kayak_SEL);
        }
        else {
          kayakValMap[slot] |=  ((1 << syncline) & TRG_EXT_RCV_Kayak_SEL);
        }

        // calculate syncline value for TRG_START_REG.
        uint16_t val((syncline & TRG_START_SEL_Kayak_CH1));
        uint16_t chanVal(val << (TRG_START_SEL_Kayak_CH2_OFFSET * (chan - 1)));
        if (kayakTrgStartMap.find(slot) == kayakTrgStartMap.end()) {
          kayakTrgStartMap[slot] = chanVal;
        }
        else {
          kayakTrgStartMap[slot] |=  chanVal;
        }
      }
      ++cnt;
    }

    // connect
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, pinML,
                                 UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK, DSP_TRIGGER_START, DSP_TRIGGER_RISING, syncRef, syncLineM1D, UTL_VOID, UTL_VOID)));

    VERBOSE(validateTriggerConnect(pinML, reg, syncLineM1D, kayakValMap, kayakTrgStartMap, evmapValMap));

    // verify Dig_OddA is still at default
    // cannot call validateTriggerConnect or validateTriggerDisconnect because pins are mixed.
    // Check SAIL Register at default for odd pins
    utl_IPinML ioddPins = UTL_GetInternalPinML (oddML);
    for (utl_IPinMLIter piter = ioddPins.Begin(); !piter.End(); ++piter) {
      reg.setResource((*piter).GetTesterBusResourceItem());
      unsigned actDigSyncBus(reg.read(DIG_SYNC_BUS) & DIG_SYNC_BUS_START_ENABLE);
      unsigned expDigSyncBus(0x0);
      CHECK_EQUAL(expDigSyncBus, actDigSyncBus);
      if (expDigSyncBus != actDigSyncBus) {
        std::cout << std::hex << "expDigSyncBus 0x" << expDigSyncBus << " actDigSyncBus 0x" << actDigSyncBus << std::dec << std::endl;
      }
    }

    // disconnect
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, pinML,
                         UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_DISCONNECT_TASK, DSP_TRIGGER_START, DSP_TRIGGER_RISING, syncRef, syncLineM1D, UTL_VOID, UTL_VOID)));

    validateTriggerDisconnect(pinML, reg);
  }

  subTestHeader("Trigger Connect called again different syncRef and syncLine without Disconnect");
  {
    KayakValMap kayakValMap;           // <slot, syncline value in kayak>
    KayakTrgStartMap kayakTrgStartMap; // <slot, syncline/chan>
    EvMapValMap evmapValMap;           // <segment, map<chan, EVMAP val>>
    PinML pinML(Dig_OddA + Dig_EvenA);
    int numPins = pinML.GetNumPins();
    IntM1D syncLineM1D(numPins, 1);
    utl_IPinML iPins = UTL_GetInternalPinML (pinML);
    unsigned cnt(0);

    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); ++piter) {
      int slot((*piter).GetBoardSlot());
      int chan((*piter).GetBoardChannel());
      uint16_t syncline(cnt % MAX_SYNCLINE);
      syncLineM1D[(*piter).GetSite()][(*piter).GetPinIndex()] = syncline;

      if (isDMDx()) {
        int evmapPtrVal = (chan & 1) ? 1 : 4; // ch1 is PTR 1, ch2 is PTR 4
        uint32_t evmapVal (((0 << EVMAP_OUT_OFFSET) & EVMAP_OUT) |            // input event from segment
                              ((evmapPtrVal << EVMAP_PTR_OFFSET) & EVMAP_PTR) | // event number (start)
                             ((syncline << EVMAP_EV_OFFSET) & EVMAP_EV));       // syncline
        evmapValMap[slot][chan] = evmapVal;
      }
      else { // PAX
        if (kayakValMap.find(slot) == kayakValMap.end()) {
          kayakValMap[slot] = ((1 << syncline) & TRG_EXT_RCV_Kayak_SEL);
        }
        else {
          kayakValMap[slot] |=  ((1 << syncline) & TRG_EXT_RCV_Kayak_SEL);
        }

        // calculate syncline value for TRG_START_REG.
        uint16_t val((syncline & TRG_START_SEL_Kayak_CH1));
        uint16_t chanVal(val << (TRG_START_SEL_Kayak_CH2_OFFSET * (chan - 1)));
        if (kayakTrgStartMap.find(slot) == kayakTrgStartMap.end()) {
          kayakTrgStartMap[slot] = chanVal;
        }
        else {
          kayakTrgStartMap[slot] |=  chanVal;
        }
      }
      ++cnt;
    }

    // connect
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, pinML,
                                 UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK, DSP_TRIGGER_START, DSP_TRIGGER_RISING, syncRef, syncLineM1D, UTL_VOID, UTL_VOID)));

    VERBOSE(validateTriggerConnect(pinML, reg, syncLineM1D, kayakValMap, kayakTrgStartMap, evmapValMap));

    // Now create diferent sync lines
    cnt = 2;
    kayakValMap.clear();
    kayakTrgStartMap.clear();
    evmapValMap.clear();
    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); ++piter) {
      int slot((*piter).GetBoardSlot());
      int chan((*piter).GetBoardChannel());
      uint16_t syncline(cnt % MAX_SYNCLINE);
      syncLineM1D[(*piter).GetSite()][(*piter).GetPinIndex()] = syncline;

      if (isDMDx()) {
        int evmapPtrVal = (chan & 1) ? 1 : 4; // ch1 is PTR 1, ch2 is PTR 4
        uint32_t evmapVal (((0 << EVMAP_OUT_OFFSET) & EVMAP_OUT) |            // input event from segment
                              ((evmapPtrVal << EVMAP_PTR_OFFSET) & EVMAP_PTR) | // event number (start)
                             ((syncline << EVMAP_EV_OFFSET) & EVMAP_EV));       // syncline
        evmapValMap[slot][chan] = evmapVal;
      }
      else { // PAX
        if (kayakValMap.find(slot) == kayakValMap.end()) {
          kayakValMap[slot] = ((1 << syncline) & TRG_EXT_RCV_Kayak_SEL);
        }
        else {
          kayakValMap[slot] |=  ((1 << syncline) & TRG_EXT_RCV_Kayak_SEL);
        }

        // calculate syncline value for TRG_START_REG.
        uint16_t val((syncline & TRG_START_SEL_Kayak_CH1));
        uint16_t chanVal(val << (TRG_START_SEL_Kayak_CH2_OFFSET * (chan - 1)));
        if (kayakTrgStartMap.find(slot) == kayakTrgStartMap.end()) {
          kayakTrgStartMap[slot] = chanVal;
        }
        else {
          kayakTrgStartMap[slot] |=  chanVal;
        }
      }
      ++cnt;
    }

    // connect
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, pinML,
                                 UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK, DSP_TRIGGER_START, DSP_TRIGGER_RISING, syncRef, syncLineM1D, UTL_VOID, UTL_VOID)));

    VERBOSE(validateTriggerConnect(pinML, reg, syncLineM1D, kayakValMap, kayakTrgStartMap, evmapValMap));
  }

  subTestHeader("End Of Test Disconnect all pins");
  {
    PinML pinML(Dig_OddA + Dig_EvenA);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, pinML,
                         UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_DISCONNECT_TASK, DSP_TRIGGER_START, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)));

    VERBOSE(validateTriggerDisconnect(pinML, reg));
  }
}

//------------------------------------------------------------------------------
TEST(TriggerConnect)
{
  // Test TRIGGER_CONNECT by connecting a channel to a trigger
  // and the other channel not connected and issue a PR_START.
  // The non-connected channel should start/complete and the connected channel should timeout.
  // Then issue a GenerateTrigger.
  // The non-connected channel should not timeout and the connected channel should start/complete and not timeout
  // Reverse which channel is connected.
  // Repeat above test.

  PrintTestName();

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  std::vector<TriggerConnectTestStruct> triggerConnectTestStruct = {
    // connectPins    nonconnectPins    comment
    {   "Dig_OddA",      "Dig_EvenA",  "Test Connected Pins are OddA, Non-Connected Pins are EvenA" },
    {  "Dig_EvenA",       "Dig_OddA",  "Test Connected Pins are EvenA, Non-Connected Pins are OddA" }
  };

  StringS syncTableName("SyncTableNotShared");
  StringS syncRefName  ("SyncRowNotSharedAPins"); // Dig_OddA+Dig_EvenA

  PinML sourcePin("SysTrigOutNotSharedA");
  PinML allPins("Dig_OddA + Dig_EvenA");
  int numAllPins(allPins.GetNumPins());

  const bool isComplex(false);
  UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);

  unsigned utpAverages(1);
  unsigned loopCount(1);
  unsigned captureSize(ComputeCaptureSize(isComplex, 2048));
  unsigned decimationRatio(1);
  double sampleRate(WDSP_DIG_SAMPLE_RATE_DEF);
  double expectedCaptureTimePerTrigger(GetCaptureTime(isComplex, utpAverages, captureSize, sampleRate));
  double expectedTimeout(1.25 * expectedCaptureTimePerTrigger);
  StringS waveNameS("TriggerConnect");
  UnsignedM captureSizeM(captureSize);
  UnsignedM decimationRatioM(decimationRatio);
  UnsignedM utpAveragesM(utpAverages);
  UnsignedM loopCountM(loopCount);
  FloatM sampleRateM(sampleRate);

  //--------------------------------------------------------------------------
  // Test execution
  UnitTestSetupObjects syncTableNotShared(syncTableName);
  VERBOSE_CHECK(syncTableNotShared.Valid());

  //--------------------------------------------------------------------------
  // Walk through the tests
  unsigned testNum(0);
  for (auto test : triggerConnectTestStruct) {

    subTestHeader(test.comment);

    PinML connectPins(test.connectPins);
    PinML nonconnectPins(test.nonconnectPins);
    testNum++;

    // set expected default values for connected pins
    BoolM1D expStartWaitValM1D(numAllPins, !isSimMode);
    IntM1D  expStartCapCount(numAllPins, 0);

    // Set expected values for nonconnect pins
    utl_IPinML iallPins = UTL_GetInternalPinML(allPins);
    for(utl_IPinMLIter pItr = iallPins.Begin(); !pItr.End(); ++pItr) {
      SITE site((*pItr).GetSite());
      int pinIndex((*pItr).GetPinIndex());
      int chan((*pItr).GetBoardChannel());
      // std::cout << "site: " << site << " pinIndex: " << pinIndex << " chan: " << chan << " testNum: " << testNum << std::endl;
      if ((chan +(testNum % 2)) % 2) {
        // std::cout << "Changing chan " << chan << std::endl;
        expStartWaitValM1D[site][pinIndex] =  false;
        expStartCapCount[site][pinIndex] = (isSimMode ? 0 : captureSize);
      }
    }

    //--------------------------------------------------------------------------
    // Connect triggers
    VERBOSE(SYS.ConnectSyncRef(sourcePin, syncRefName, SYNC_REF_SOURCE_CPU));
    VERBOSE(ConnectTrigger(connectPins, syncRefName));

    //--------------------------------------------------------------------------
    // DefineWaveform
    DefineWaveform defineWaveform (waveNameS, allPins, captureSizeM, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);

    // Set Timeout.
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(expectedTimeout)));

    // Prepare performs the validation
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, allPins, StringM1D(numAllPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, allPins, 2));

    // Start, Wait, but do not send the trigger
    // connectPins should not capture and should timeout.
    // non connect Pins should capture and not timeout
    {
      BoolM1D actWaitValM1D(numAllPins);
      delayMgr->WaitForSystem();
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, allPins, 1));
      VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, allPins, actWaitValM1D));
      VERBOSE_CHECK(checkEqual(allPins, expStartWaitValM1D, actWaitValM1D));

      // Verify DIG_CAPTURE_CNT
      IntM1D actStartCapCnt(ReadRegister(DIG_CAPTURE_CNT, reg, allPins));
      VERBOSE_CHECK(checkEqual(allPins, expStartCapCount, actStartCapCnt));

      BREAKPOINT("AfterTest", "TriggerConnect after UTL_DSP_PR_START", 1);
    }

    // Now send the trigger.
    VERBOSE(SYS.GenerateTrigger(sourcePin));

    // Now the Triggered pins should capture.
    // The pins that were not triggered should still have their previous values.
    {
      BoolM1D actWaitValM1D(numAllPins);
      BoolM1D expWaitValM1D(numAllPins, false);
      delayMgr->WaitForSystem();
      VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, allPins, actWaitValM1D));
      VERBOSE_CHECK(checkEqual(allPins, expWaitValM1D, actWaitValM1D)); // all pins should complete
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, allPins, UTL_GENERIC_STRUCT()));

      // Verify DIG_CAPTURE_CNT
      IntM1D actCapCnt;
      VERBOSE(actCapCnt = (ReadRegister(DIG_CAPTURE_CNT, reg, allPins)));
      IntM1D expCapCnt(numAllPins, isSimMode ? 0 : captureSize);
      VERBOSE_CHECK(checkEqual(allPins,  expCapCnt, actCapCnt)); // all pins should capture captureSize.

      BREAKPOINT("AfterTest", "TriggerConnect after SYS.GenerateTrigger", 1);
    }

    // Disconnect Trigger and Syncref
    VERBOSE(DisconnectTrigger(connectPins, DSP_TRIGGER_START));
    VERBOSE(SYS.DisconnectSyncRef(sourcePin));
  }

  // Leave test in Initialized state.
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allPins, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test Trigger Sync Count
//------------------------------------------------------------------------------
TEST(TriggerSyncCount)
{
  PrintTestName();

  // Just use the A pins
  //
  // wdsp
  // name                         SITE_1          SITE_2          SITE_3          SITE_4
  // -------------------- --------------  --------------  --------------  --------------
  // Dig_OddA;            @Slot0.DIG_1_A; @Slot0.DIG_3_A; @Slot1.DIG_1_A; @Slot1.DIG_3_A;
  // Dig_EvenA;           @Slot0.DIG_2_A; @Slot0.DIG_4_A; @Slot1.DIG_2_A; @Slot1.DIG_4_A;
  // SysTrigOutNotSharedA;  SYSTRIGOUT_1;   SYSTRIGOUT_2;   SYSTRIGOUT_3;   SYSTRIGOUT_4;

  //--------------------------------------------------------------------------
  // Test constants
  StringS waveNameS     ("TriggerSyncCount");
  StringS syncTableName ("SyncTableNotShared");
  StringS syncRefName   ("SyncRowNotSharedAPins"); // Dig_OddA+Dig_EvenA

  PinML sourcePin       ("SysTrigOutNotSharedA");
  PinML destPinsOddA    ("Dig_OddA");
  PinML destPinsEvenA   ("Dig_EvenA");
  PinML destPinsBothA   ("Dig_OddA +Dig_EvenA");

  int numPinsBothA(destPinsBothA.GetNumPins()); // 2 pins

  BoolM1D actWaitValM1D(numPinsBothA);

  const bool isComplex(false);
  UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);

  const unsigned utpAverages(1);
  const unsigned points(128);
  const unsigned captureSize(ComputeCaptureSize(isComplex, points));

  unsigned decimation(1);
  double converterRate(WDSP_DIG_SAMPLE_RATE_DEF);
  double sampleRate(converterRate/decimation);

  BoolM1D timedOutTrue (numPinsBothA, !isSimMode);
  BoolM1D timedOutFalse(numPinsBothA, false);

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  //--------------------------------------------------------------------------
  // Test execution
  //--------------------------------------------------------------------------

  //--------------------------------------------------------------------------
  // Test Initialization
  UnitTestSetupObjects syncTableNotShared(syncTableName);
  VERBOSE_CHECK(syncTableNotShared.Valid());

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1));

  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  {
    //--------------------------------------------------------------------------
    subTestHeader("Send 0 triggers to both channels");

    //--------------------------------------------------------------------------
    // Subtest constants
    unsigned loopCount(1);
    double expectedCaptureTimePerTrigger(GetCaptureTime(isComplex, utpAverages, captureSize, sampleRate));

    //--------------------------------------------------------------------------
    // Set timeout
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(1.25*expectedCaptureTimePerTrigger)));

    //--------------------------------------------------------------------------
    // Connect triggers
    VERBOSE(SYS.ConnectSyncRef(sourcePin,     syncRefName, SYNC_REF_SOURCE_CPU));
    VERBOSE(ConnectTrigger    (destPinsBothA, syncRefName));

    //--------------------------------------------------------------------------
    // Create Real Waveform
    DefineWaveform defineWaveform(waveNameS, destPinsBothA, captureSize,
                                  FloatM(converterRate), FloatM(decimation),
                                  UnsignedM(utpAverages), UnsignedM(loopCount), complexOrReal);

    //--------------------------------------------------------------------------
    // Select and Prepare
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, destPinsBothA, StringM1D(numPinsBothA, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, destPinsBothA, 2));

    //--------------------------------------------------------------------------
    // Start will arm ch1 and ch2
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, destPinsBothA, 1));

    //--------------------------------------------------------------------------
    // Do NOT Send trigger

    //--------------------------------------------------------------------------
    // Wait for capture to complete
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, destPinsBothA, actWaitValM1D));
    VERBOSE_CHECK(checkEqual(destPinsBothA, timedOutTrue, actWaitValM1D)); // should timeout
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, destPinsBothA, UTL_GENERIC_STRUCT()));

    //--------------------------------------------------------------------------
    // Verify that DIG_TRG_SYNC_CNT indicates 0 for chan 1 and chan 2
    //
    IntM1D trgSyncCntOddA (ReadRegister(DIG_TRG_SYNC_CNT, reg, destPinsOddA));
    IntM1D trgSyncCntEvenA(ReadRegister(DIG_TRG_SYNC_CNT, reg, destPinsEvenA));

    if(!isSimMode) {
      VERBOSE_CHECK(checkEqual(destPinsOddA,  0, trgSyncCntOddA));
      VERBOSE_CHECK(checkEqual(destPinsEvenA, 0, trgSyncCntEvenA));
    }

    //--------------------------------------------------------------------------
    // Verify that DIG_TRG_CPU_CNT indicates 0 for chan 1 and chan 2
    //
    IntM1D trgCpuCntOddA (ReadRegister(DIG_TRG_CPU_CNT, reg, destPinsOddA));
    IntM1D trgCpuCntEvenA(ReadRegister(DIG_TRG_CPU_CNT, reg, destPinsEvenA));

    if(!isSimMode) {
      VERBOSE_CHECK(checkEqual(destPinsOddA,  0, trgCpuCntOddA));
      VERBOSE_CHECK(checkEqual(destPinsEvenA, 0, trgCpuCntEvenA));
    }

    BREAKPOINT("AfterTest", "Send 0 triggers to both channels", 1);

    //--------------------------------------------------------------------------
    // Cleanup
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  destPinsBothA, UTL_GENERIC_STRUCT()));
    VERBOSE(DisconnectTrigger (destPinsBothA, DSP_TRIGGER_START));
    VERBOSE(SYS.DisconnectSyncRef(sourcePin));

    // put back to initial state
    VERBOSE(InitAtEndOfTestBlock());
  }

  {
    //--------------------------------------------------------------------------
    subTestHeader("Send 1 trigger to chan 1");

    //--------------------------------------------------------------------------
    // Subtest constants
    unsigned loopCount(1);
    double expectedCaptureTimePerTrigger(GetCaptureTime(isComplex, utpAverages, captureSize, sampleRate));

    //--------------------------------------------------------------------------
    // Set timeout
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(1.25*expectedCaptureTimePerTrigger)));

    //--------------------------------------------------------------------------
    // Connect triggers
    VERBOSE(SYS.ConnectSyncRef(sourcePin,     syncRefName, SYNC_REF_SOURCE_CPU));
    VERBOSE(ConnectTrigger    (destPinsOddA, syncRefName));

    //--------------------------------------------------------------------------
    // Create Real Waveform
    DefineWaveform defineWaveform(waveNameS, destPinsBothA, captureSize,
                                  FloatM(converterRate), FloatM(decimation),
                                  UnsignedM(utpAverages), UnsignedM(loopCount), complexOrReal);

    //--------------------------------------------------------------------------
    // Select and Prepare
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, destPinsBothA, StringM1D(numPinsBothA, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, destPinsBothA, 2));

    //--------------------------------------------------------------------------
    // Start will arm ch1 and start ch2
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, destPinsBothA, 1));

    //--------------------------------------------------------------------------
    // Send trigger(s)
    VERBOSE(SYS.GenerateTrigger(sourcePin));
    VERBOSE(TIME.Wait(1.25*expectedCaptureTimePerTrigger));

    //--------------------------------------------------------------------------
    // Wait for capture to complete
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, destPinsBothA, actWaitValM1D));
    VERBOSE_CHECK(checkEqual(destPinsBothA, timedOutFalse, actWaitValM1D)); // should not timeout
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, destPinsBothA, UTL_GENERIC_STRUCT()));

    //--------------------------------------------------------------------------
    // Verify that DIG_TRG_SYNC_CNT indicates 1 for chan 1 and 0 for chan 2
    //
    IntM1D trgSyncCntOddA (ReadRegister(DIG_TRG_SYNC_CNT, reg, destPinsOddA));
    IntM1D trgSyncCntEvenA(ReadRegister(DIG_TRG_SYNC_CNT, reg, destPinsEvenA));

    if(!isSimMode) {
      VERBOSE_CHECK(checkEqual(destPinsOddA,  1, trgSyncCntOddA));
      VERBOSE_CHECK(checkEqual(destPinsEvenA, 0, trgSyncCntEvenA));
    }

    //--------------------------------------------------------------------------
    // Verify that DIG_TRG_CPU_CNT indicates 0 for chan 1 and 1 for chan 2
    //
    IntM1D trgCpuCntOddA (ReadRegister(DIG_TRG_CPU_CNT, reg, destPinsOddA));
    IntM1D trgCpuCntEvenA(ReadRegister(DIG_TRG_CPU_CNT, reg, destPinsEvenA));

    if(!isSimMode) {
      VERBOSE_CHECK(checkEqual(destPinsOddA,  0, trgCpuCntOddA));
      VERBOSE_CHECK(checkEqual(destPinsEvenA, 1, trgCpuCntEvenA));
    }

    BREAKPOINT("AfterTest", "Send 1 trigger to chan 1: After Checks", 1);

    //--------------------------------------------------------------------------
    // Cleanup
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  destPinsBothA, UTL_GENERIC_STRUCT()));
    VERBOSE(DisconnectTrigger (destPinsOddA, DSP_TRIGGER_START));
    VERBOSE(SYS.DisconnectSyncRef(sourcePin));

    // put back to initial state
    VERBOSE(InitAtEndOfTestBlock());
  }

  {
    //--------------------------------------------------------------------------
    subTestHeader("Setup for internal triggers on all active channels but only send internal trigger to first active channel");

    //--------------------------------------------------------------------------
    // Subtest constants
    unsigned loopCount(2);
    double expectedCaptureTimePerTrigger(GetCaptureTime(isComplex, utpAverages, captureSize, sampleRate));

    //--------------------------------------------------------------------------
    // Set timeout
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(1.25*expectedCaptureTimePerTrigger)));

    //--------------------------------------------------------------------------
    // Connect triggers
    // VERBOSE(SYS.ConnectSyncRef    (sourcePin,     syncRefName, SYNC_REF_SOURCE_CPU));
    VERBOSE(ConnectTriggerInternal(destPinsBothA));
    //VERBOSE(ConnectTrigger        (destPinsEvenA, syncRefName));

    //--------------------------------------------------------------------------
    // Create Real Waveform
    DefineWaveform defineWaveform(waveNameS, destPinsBothA, captureSize,
                                  FloatM(converterRate), FloatM(decimation),
                                  UnsignedM(utpAverages), UnsignedM(loopCount), complexOrReal);

    //--------------------------------------------------------------------------
    // Select and Prepare
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, destPinsBothA, StringM1D(numPinsBothA, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, destPinsBothA, 2));

    //--------------------------------------------------------------------------
    // Start will arm ch1 thru ch4
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, destPinsBothA, 1));

    //--------------------------------------------------------------------------
    // Wait for capture to complete
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, destPinsBothA, actWaitValM1D));
    VERBOSE_CHECK(checkEqual(destPinsBothA, timedOutTrue, actWaitValM1D)); // should timeout

    //--------------------------------------------------------------------------
    // Verify that DIG_TRG_SYNC_CNT indicates 0 for all pins
    //
    {
      IntM1D trgSyncCntOddA (ReadRegister(DIG_TRG_SYNC_CNT, reg, destPinsOddA));
      IntM1D trgSyncCntEvenA(ReadRegister(DIG_TRG_SYNC_CNT, reg, destPinsEvenA));

      if(!isSimMode) {
        VERBOSE_CHECK(checkEqual(destPinsOddA,  0, trgSyncCntOddA));
        VERBOSE_CHECK(checkEqual(destPinsEvenA, 0, trgSyncCntEvenA));
      }
    }

    //--------------------------------------------------------------------------
    // Verify that DIG_TRG_CPU_CNT indicates 0 for all pins
    //
    {
      IntM1D trgCpuCntOddA (ReadRegister(DIG_TRG_CPU_CNT, reg, destPinsOddA));
      IntM1D trgCpuCntEvenA(ReadRegister(DIG_TRG_CPU_CNT, reg, destPinsEvenA));

      if(!isSimMode) {
        VERBOSE_CHECK(checkEqual(destPinsOddA,  0, trgCpuCntOddA));
        VERBOSE_CHECK(checkEqual(destPinsEvenA, 0, trgCpuCntEvenA));
      }
    }

    //--------------------------------------------------------------------------
    // Send trigger(s)
    // xseg s/b enabled so ch1 thru ch4 should triggered by only sending ch1 trigger.
    for(unsigned i(0); i < loopCount; ++i) {
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_GENERATE_TRIGGERS, destPinsOddA, 1));
      VERBOSE(TIME.Wait(1.25*expectedCaptureTimePerTrigger));
    }

    //--------------------------------------------------------------------------
    // Wait for capture to complete
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, destPinsBothA, actWaitValM1D));
    VERBOSE_CHECK(checkEqual(destPinsBothA, timedOutFalse, actWaitValM1D)); // should not timeout
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, destPinsBothA, UTL_GENERIC_STRUCT()));

    //--------------------------------------------------------------------------
    // Verify that DIG_TRG_SYNC_CNT indicates 0 for chan 1 thru chan 4
    //
    {
      IntM1D trgSyncCntOddA (ReadRegister(DIG_TRG_SYNC_CNT, reg, destPinsOddA));
      IntM1D trgSyncCntEvenA(ReadRegister(DIG_TRG_SYNC_CNT, reg, destPinsEvenA));

      if(!isSimMode) {
        VERBOSE_CHECK(checkEqual(destPinsOddA,  0, trgSyncCntOddA));
        VERBOSE_CHECK(checkEqual(destPinsEvenA, 0, trgSyncCntEvenA));
      }
    }

    //--------------------------------------------------------------------------
    // Verify that DIG_TRG_CPU_CNT indicates loopCount for first active channel per board and 0 for all other channels.
    // Verify that DIG_CAPTURE_CNT indicates loopCount * points for all channels.
    //
    {
      IntM1D trgCpuCntOddA (ReadRegister(DIG_TRG_CPU_CNT, reg, destPinsOddA));
      IntM1D trgCpuCntEvenA(ReadRegister(DIG_TRG_CPU_CNT, reg, destPinsEvenA));
      IntM1D trgCpuCaptureCnt(ReadRegister(DIG_CAPTURE_CNT, reg, destPinsBothA));

      // xseg is enabled so only the first active channel on each board will have a TRG_CPU_CNT
      IntM1D expCpuCntOddA(destPinsOddA.GetNumPins(), loopCount);
      SITE firstChanBrd1(NO_SITES);
      SITE firstChanBrd2(NO_SITES);

      // SITE_1 and SITE_2 are on board1 (@slot0) and
      // SITE_3 and SITE_4 are on board2 (@slot1) if present.
      for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
        SITE site(sItr.GetValue());
        if ((SITE_1 == site) || (SITE_2 == site)) {
          if (NO_SITES == firstChanBrd1) {
            firstChanBrd1 = site;
          }
          else {
            expCpuCntOddA[site][0] = 0;
          }
        }
        else {
          if (NO_SITES == firstChanBrd2) {
            firstChanBrd2 = site;
          }
          else {
            expCpuCntOddA[site][0] = 0;
          }
        }
      }

      if(!isSimMode) {
        VERBOSE_CHECK(checkEqual(destPinsOddA,  expCpuCntOddA, trgCpuCntOddA));
        VERBOSE_CHECK(checkEqual(destPinsEvenA, 0, trgCpuCntEvenA));
        VERBOSE_CHECK(checkEqual(destPinsBothA, loopCount * points, trgCpuCaptureCnt));
      }
    }
    BREAKPOINT("AfterTest", "Setup for internal triggers on all active channels but only send internal trigger to first active channel", 1);

    //--------------------------------------------------------------------------
    // Cleanup
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  destPinsBothA, UTL_GENERIC_STRUCT()));
    VERBOSE(DisconnectTrigger (destPinsBothA, DSP_TRIGGER_START));
    VERBOSE(SYS.DisconnectSyncRef(sourcePin));

    // put back to initial state
    VERBOSE(InitAtEndOfTestBlock());
  }

  {
    //--------------------------------------------------------------------------
    subTestHeader("Send 2 internal triggers ch1 and 2 syncref triggers to ch2");

    //--------------------------------------------------------------------------
    // Subtest constants
    unsigned loopCount(2);
    double expectedCaptureTimePerTrigger(GetCaptureTime(isComplex, utpAverages, captureSize, sampleRate));

    //--------------------------------------------------------------------------
    // Set timeout
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(1.25*expectedCaptureTimePerTrigger)));

    //--------------------------------------------------------------------------
    // Connect triggers
    VERBOSE(SYS.ConnectSyncRef    (sourcePin,     syncRefName, SYNC_REF_SOURCE_CPU));
    VERBOSE(ConnectTriggerInternal(destPinsOddA));
    VERBOSE(ConnectTrigger        (destPinsEvenA, syncRefName));

    //--------------------------------------------------------------------------
    // Create Real Waveform
    DefineWaveform defineWaveform(waveNameS, destPinsBothA, captureSize,
                                  FloatM(converterRate), FloatM(decimation),
                                  UnsignedM(utpAverages), UnsignedM(loopCount), complexOrReal);

    //--------------------------------------------------------------------------
    // Select and Prepare
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, destPinsBothA, StringM1D(numPinsBothA, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, destPinsBothA, 2));

    //--------------------------------------------------------------------------
    // Start will arm ch1 (internal) and ch2 (syncRef)
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, destPinsBothA, 1));

    //--------------------------------------------------------------------------
    // Wait for capture to complete
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, destPinsBothA, actWaitValM1D));
    VERBOSE_CHECK(checkEqual(destPinsBothA, timedOutTrue, actWaitValM1D)); // should timeout

    //--------------------------------------------------------------------------
    // Verify that DIG_TRG_SYNC_CNT indicates 0 for both pins
    //
    {
      IntM1D trgSyncCntOddA (ReadRegister(DIG_TRG_SYNC_CNT, reg, destPinsOddA));
      IntM1D trgSyncCntEvenA(ReadRegister(DIG_TRG_SYNC_CNT, reg, destPinsEvenA));

      if(!isSimMode) {
        VERBOSE_CHECK(checkEqual(destPinsOddA,  0, trgSyncCntOddA));
        VERBOSE_CHECK(checkEqual(destPinsEvenA, 0, trgSyncCntEvenA));
      }
    }

    //--------------------------------------------------------------------------
    // Verify that DIG_TRG_CPU_CNT indicates 0 for both pins
    //
    {
      IntM1D trgCpuCntOddA (ReadRegister(DIG_TRG_CPU_CNT, reg, destPinsOddA));
      IntM1D trgCpuCntEvenA(ReadRegister(DIG_TRG_CPU_CNT, reg, destPinsEvenA));

      if(!isSimMode) {
        VERBOSE_CHECK(checkEqual(destPinsOddA,  0, trgCpuCntOddA));
        VERBOSE_CHECK(checkEqual(destPinsEvenA, 0, trgCpuCntEvenA));
      }
    }

    //--------------------------------------------------------------------------
    // Send trigger(s)
    for(unsigned i(0); i < loopCount; ++i) {
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_GENERATE_TRIGGERS, destPinsOddA, 1));
      VERBOSE(SYS.GenerateTrigger(sourcePin));
      VERBOSE(TIME.Wait(1.25*expectedCaptureTimePerTrigger));
    }

    //--------------------------------------------------------------------------
    // Wait for capture to complete
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, destPinsBothA, actWaitValM1D));
    VERBOSE_CHECK(checkEqual(destPinsBothA, timedOutFalse, actWaitValM1D)); // should not timeout
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, destPinsBothA, UTL_GENERIC_STRUCT()));

    //--------------------------------------------------------------------------
    // Verify that DIG_TRG_SYNC_CNT indicates 0 for chan 1 and loopCount for chan 2
    //
    {
      IntM1D trgSyncCntOddA (ReadRegister(DIG_TRG_SYNC_CNT, reg, destPinsOddA));
      IntM1D trgSyncCntEvenA(ReadRegister(DIG_TRG_SYNC_CNT, reg, destPinsEvenA));

      if(!isSimMode) {
        VERBOSE_CHECK(checkEqual(destPinsOddA,  0, trgSyncCntOddA));
        VERBOSE_CHECK(checkEqual(destPinsEvenA, 2, trgSyncCntEvenA));
      }
    }

    //--------------------------------------------------------------------------
    // Verify that DIG_TRG_CPU_CNT indicates loopCount for chan 1 and 0 for chan 2
    //
    {
      IntM1D trgCpuCntOddA (ReadRegister(DIG_TRG_CPU_CNT, reg, destPinsOddA));
      IntM1D trgCpuCntEvenA(ReadRegister(DIG_TRG_CPU_CNT, reg, destPinsEvenA));

      if(!isSimMode) {
        VERBOSE_CHECK(checkEqual(destPinsOddA,  2, trgCpuCntOddA));
        VERBOSE_CHECK(checkEqual(destPinsEvenA, 0, trgCpuCntEvenA));
      }
    }
    BREAKPOINT("AfterTest", "Send 2 trigger to chan 2", 1);

    //--------------------------------------------------------------------------
    // Cleanup
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  destPinsBothA, UTL_GENERIC_STRUCT()));
    VERBOSE(DisconnectTrigger (destPinsBothA, DSP_TRIGGER_START));
    VERBOSE(SYS.DisconnectSyncRef(sourcePin));

    // put back to initial state
    VERBOSE(InitAtEndOfTestBlock());
  }

  {
    //--------------------------------------------------------------------------
    subTestHeader("Send 3 SyncRef triggers to both channels");

    //--------------------------------------------------------------------------
    // Subtest constants
    unsigned loopCount(3);
    double expectedCaptureTimePerTrigger(GetCaptureTime(isComplex, utpAverages, captureSize, sampleRate));

    //--------------------------------------------------------------------------
    // Set timeout
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(1.25*expectedCaptureTimePerTrigger)));

    //--------------------------------------------------------------------------
    // Connect triggers
    VERBOSE(SYS.ConnectSyncRef(sourcePin,     syncRefName, SYNC_REF_SOURCE_CPU));
    VERBOSE(ConnectTrigger    (destPinsBothA, syncRefName));

    //--------------------------------------------------------------------------
    // Create Real Waveform
    DefineWaveform defineWaveform(waveNameS, destPinsBothA, captureSize,
                                  FloatM(converterRate), FloatM(decimation),
                                  UnsignedM(utpAverages), UnsignedM(loopCount), complexOrReal);

    //--------------------------------------------------------------------------
    // Select and Prepare
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, destPinsBothA, StringM1D(numPinsBothA, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, destPinsBothA, 2));

    //--------------------------------------------------------------------------
    // Start will arm both channels
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, destPinsBothA, 1));

    //--------------------------------------------------------------------------
    // Verify that DIG_TRG_SYNC_CNT indicates 0 triggers to both channels
    //
    {
      IntM1D trgSyncCntOddA (ReadRegister(DIG_TRG_SYNC_CNT, reg, destPinsOddA));
      IntM1D trgSyncCntEvenA(ReadRegister(DIG_TRG_SYNC_CNT, reg, destPinsEvenA));

      if(!isSimMode) {
        VERBOSE_CHECK(checkEqual(destPinsOddA,  0, trgSyncCntOddA));
        VERBOSE_CHECK(checkEqual(destPinsEvenA, 0, trgSyncCntEvenA));
      }
    }

    //--------------------------------------------------------------------------
    // Verify that DIG_TRG_CPU_CNT indicates 0 for both channels
    //
    {
      IntM1D trgCpuCntOddA (ReadRegister(DIG_TRG_CPU_CNT, reg, destPinsOddA));
      IntM1D trgCpuCntEvenA(ReadRegister(DIG_TRG_CPU_CNT, reg, destPinsEvenA));

      if(!isSimMode) {
        VERBOSE_CHECK(checkEqual(destPinsOddA,  0, trgCpuCntOddA));
        VERBOSE_CHECK(checkEqual(destPinsEvenA, 0, trgCpuCntEvenA));
      }
    }

    //--------------------------------------------------------------------------
    // Send trigger(s)
    for(unsigned i(0); i < loopCount; ++i) {
      VERBOSE(SYS.GenerateTrigger(sourcePin));
      VERBOSE(TIME.Wait(1.25*expectedCaptureTimePerTrigger));
    }

    //------------------------------------------------------------------------
    // Wait for capture to complete
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, destPinsBothA, actWaitValM1D));
    VERBOSE_CHECK(checkEqual(destPinsBothA, timedOutFalse, actWaitValM1D)); // should not timeout
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, destPinsBothA, UTL_GENERIC_STRUCT()));

    //--------------------------------------------------------------------------
    // Verify that DIG_TRG_SYNC_CNT indicates loopCount triggers to both channels
    //
    {
      IntM1D trgSyncCntOddA (ReadRegister(DIG_TRG_SYNC_CNT, reg, destPinsOddA));
      IntM1D trgSyncCntEvenA(ReadRegister(DIG_TRG_SYNC_CNT, reg, destPinsEvenA));

      if(!isSimMode) {
        VERBOSE_CHECK(checkEqual(destPinsOddA,  3, trgSyncCntOddA));
        VERBOSE_CHECK(checkEqual(destPinsEvenA, 3, trgSyncCntEvenA));
      }
    }

    //--------------------------------------------------------------------------
    // Verify that DIG_TRG_CPU_CNT indicates 0 for both channels
    //
    {
      IntM1D trgCpuCntOddA (ReadRegister(DIG_TRG_CPU_CNT, reg, destPinsOddA));
      IntM1D trgCpuCntEvenA(ReadRegister(DIG_TRG_CPU_CNT, reg, destPinsEvenA));

      if(!isSimMode) {
        VERBOSE_CHECK(checkEqual(destPinsOddA,  0, trgCpuCntOddA));
        VERBOSE_CHECK(checkEqual(destPinsEvenA, 0, trgCpuCntEvenA));
      }
    }

    BREAKPOINT("AfterTest", "Send 3 triggers to both channels", 1);

    //--------------------------------------------------------------------------
    // Cleanup
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  destPinsBothA, UTL_GENERIC_STRUCT()));
    VERBOSE(DisconnectTrigger (destPinsBothA, DSP_TRIGGER_START));
    VERBOSE(SYS.DisconnectSyncRef(sourcePin));

    // put back to initial state
    VERBOSE(InitAtEndOfTestBlock());
  }
}

//------------------------------------------------------------------------------
// Test Triggers Ignored During Capture
//------------------------------------------------------------------------------
TEST(TriggersIgnoredDuringCapture)
{
  PrintTestName();

  //--------------------------------------------------------------------------
  // Test constants and variables
  StringS waveNameS("TriggersIgnoredDuringCapture");

  StringS syncTableName("SyncTableNotShared");
  StringS syncRefName  ("SyncRowNotSharedAPins"); // Dig_OddA+Dig_EvenA

  PinML sourcePin       = "SysTrigOutNotSharedA";
  PinML destinationPins = "Dig_OddA + Dig_EvenA";
  int numDestPins(destinationPins.GetNumPins()); // 2 pins

  PinML destPinsOddA    ("Dig_OddA");
  PinML destPinsEvenA   ("Dig_EvenA");

  BoolM1D timedOutTrue (numDestPins, !isSimMode);
  BoolM1D timedOutFalse(numDestPins, false);
  BoolM1D actWaitValM1D(numDestPins, false);

  utl_IPinML iPins = UTL_GetInternalPinML(destinationPins);
  Core::Resource rsrc(iPins.GetInternalTesterBusResourceId());

  const unsigned utpAverages(1);

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  Core::HWContext::ResourcePusher push(hwc, rsrc);

  // ---------------------------------------------------------------------------
  // Test execution
  // ---------------------------------------------------------------------------

  //--------------------------------------------------------------------------
  // Test Initialization
  UnitTestSetupObjects syncTableNotShared(syncTableName);
  VERBOSE_CHECK(syncTableNotShared.Valid());

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, destinationPins, 1));

  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  {
    //--------------------------------------------------------------------------
    subTestHeader("Check Timeout and DIG_TRG_SYNC_CNT and DIG_CAPTURE_CNT");

    //--------------------------------------------------------------------------
    // Subtest variables
    const bool isComplex(false);
    UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);

    unsigned decimation(1);
    double converterRate(WDSP_DIG_SAMPLE_RATE_DEF);
    double sampleRate(converterRate/decimation);
    unsigned loopCount(2); // 2nd trigger will occur during capture and will be ignored

    unsigned captureSize(100*ComputeCaptureSize(isComplex, 0x10000)); // choose a large capture size
    double expectedCaptureTime(GetCaptureTime(isComplex, utpAverages, loopCount*captureSize, sampleRate)); // 2*3.4 mS

    //--------------------------------------------------------------------------
    // Connect triggers must occur before SEQ.BeginRecording
    VERBOSE(SYS.ConnectSyncRef(sourcePin,       syncRefName, SYNC_REF_SOURCE_SEQUENCE));
    VERBOSE(ConnectTrigger    (destinationPins, syncRefName));

    //--------------------------------------------------------------------------
    // Record a sequence to send 2 triggers with the 2nd occuring during the capture
    SEQ.BeginRecording("TriggersWithQuickSecondTrigger");
      SYS.GenerateTrigger(sourcePin);     // Start the capture
      SEQ.Wait(0.01*expectedCaptureTime); // delay is much smaller than the capture time
      SYS.GenerateTrigger(sourcePin);     // 2nd trigger occurs during 1st data acquisition and should be ignored
    SEQ.EndRecording();

    //--------------------------------------------------------------------------
    // Create real Waveform
    DefineWaveform defineWaveform (waveNameS, destinationPins, captureSize,
                                   FloatM(converterRate), FloatM(decimation),
                                   UnsignedM(utpAverages), UnsignedM(loopCount), complexOrReal);

    //--------------------------------------------------------------------------
    // Set timeout
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(1.25*expectedCaptureTime)));

    //------------------------------------------------------------------------
    // Select and Prepare
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, destinationPins, StringM1D(numDestPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, destinationPins, 2));

    //--------------------------------------------------------------------------
    // Start to arm the capture
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, destinationPins, 1));

    //--------------------------------------------------------------------------
    // Execute the sequence to send the triggers
    VERBOSE(SEQ.Start("TriggersWithQuickSecondTrigger"));
    bool timedOut = SEQ.Wait(); // should not timeout
    CHECK(timedOut == false);
    SEQ.Stop();
    SEQ.DeleteAll();

    //------------------------------------------------------------------------
    // Wait for capture to complete
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, destinationPins, actWaitValM1D));
    VERBOSE_CHECK(checkEqual(destinationPins, timedOutTrue, actWaitValM1D)); // should timeout waiting for the 2nd trigger
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, destinationPins, UTL_GENERIC_STRUCT()));

    //--------------------------------------------------------------------------
    // Verify that DIG_TRG_SYNC_CNT indicates 2 triggers even though one was ignored
    //
    IntM1D trgSyncCntOddA (ReadRegister(DIG_TRG_SYNC_CNT, reg, destPinsOddA));
    IntM1D trgSyncCntEvenA(ReadRegister(DIG_TRG_SYNC_CNT, reg, destPinsEvenA));

    if(!isSimMode) {
      VERBOSE_CHECK(checkEqual(destPinsOddA,  2, trgSyncCntOddA));
      VERBOSE_CHECK(checkEqual(destPinsEvenA, 2, trgSyncCntEvenA));
    }

    //--------------------------------------------------------------------------
    // Verify that DIG_CAPTURE_CNT is as if only 1 trigger was sent and 2nd ignored
    // Verify that DIG_NUM_LOOPS_ACT is only 1 since the 2nd was ignored
    //
    IntM1D numOfLoopsAct (ReadRegister(DIG_NUM_LOOPS_ACT,reg, destinationPins));
    IntM1D actCaptCnt    (ReadRegister(DIG_CAPTURE_CNT,  reg, destinationPins));

    if(!isSimMode) {
      VERBOSE_CHECK(checkEqual(destinationPins,  1,           numOfLoopsAct));
      VERBOSE_CHECK(checkEqual(destinationPins,  captureSize, actCaptCnt));
    }

    BREAKPOINT("AfterTest", "Check Timeout and DIG_TRG_SYNC_CNT", 1);

    //--------------------------------------------------------------------------
    // Cleanup
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  destinationPins, UTL_GENERIC_STRUCT()));
    VERBOSE(DisconnectTrigger (destinationPins, DSP_TRIGGER_START));
    VERBOSE(SYS.DisconnectSyncRef(sourcePin));
    VERBOSE(SEQ.DeleteAll());

    // put back to initial state
    VERBOSE(InitAtEndOfTestBlock());
  }
}

//------------------------------------------------------------------------------
TEST(DigGenerateTrigger)
{
  PrintTestName();

  std::vector<TriggerConnectTestStruct> triggerConnectTestStruct = {
    // connectPins    nonconnectPins    comment
    {   "Dig_OddA",      "Dig_EvenA",   "Test Generate Trigger Pins are OddA, Non-Generate Trigger Pins are EvenA" },
    {  "Dig_EvenA",       "Dig_OddA",   "Test Generate Trigger Pins are EvenA, Non-Generate Trigger Pins are OddA" }
  };

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  StringS syncTableName("SyncTableNotShared");
  StringS syncRefName  ("SyncRowNotSharedAPins"); // Dig_OddA+Dig_EvenA

  PinML sourcePin("SysTrigOutNotSharedA");
  PinML allPins("Dig_OddA + Dig_EvenA");
  int numAllPins(allPins.GetNumPins());

  const bool isComplex(false);
  UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);

  unsigned trigCpuCnt(1);

  unsigned utpAverages(1);
  unsigned loopCount(1);
  unsigned captureSize(ComputeCaptureSize(isComplex, 2048));
  unsigned decimationRatio(1);
  double sampleRate(WDSP_DIG_SAMPLE_RATE_DEF);

  double expectedCaptureTimePerTrigger(GetCaptureTime(isComplex, utpAverages, captureSize, sampleRate));
  double expectedTimeout(1.25 * expectedCaptureTimePerTrigger);
  StringS waveNameS("GenerateTrigger");
  UnsignedM captureSizeM(captureSize);
  UnsignedM decimationRatioM(decimationRatio);
  UnsignedM utpAveragesM(utpAverages);
  UnsignedM loopCountM(loopCount);
  FloatM sampleRateM(sampleRate);

  //--------------------------------------------------------------------------
  // Test execution
  UnitTestSetupObjects syncTableNotShared(syncTableName);
  VERBOSE_CHECK(syncTableNotShared.Valid());

  //--------------------------------------------------------------------------
  // Walk through the tests
  unsigned testNum(0);
  for (auto test : triggerConnectTestStruct) {

    subTestHeader(test.comment);

    PinML connectPins(test.connectPins);
    PinML nonconnectPins(test.nonconnectPins);
    testNum++;

    // set expected default values for trigger pins
    BoolM1D expTrigWaitValM1D(numAllPins, isSimMode ? false : true);
    IntM1D  expTrigCapCount(numAllPins, 0);
    IntM1D  expTrigPinCpuCount(numAllPins, 0);

    // Set expected values for nontrigger pins
    utl_IPinML iallPins = UTL_GetInternalPinML(allPins);
    for(utl_IPinMLIter pItr = iallPins.Begin(); !pItr.End(); ++pItr) {
      SITE site((*pItr).GetSite());
      int pinIndex((*pItr).GetPinIndex());
      int chan((*pItr).GetBoardChannel());
      // std::cout << "site: " << site << " pinIndex: " << pinIndex << " chan: " << chan << " testNum: " << testNum << std::endl;
      if ((chan +(testNum % 2)) % 2) {
        // std::cout << "Changing chan " << chan << std::endl;
        expTrigWaitValM1D[site][pinIndex] = false;
        expTrigCapCount[site][pinIndex] = (isSimMode ? 0 : captureSize);
        expTrigPinCpuCount[site][pinIndex] = (isSimMode ? 0 : trigCpuCnt);
      }
    }

    //--------------------------------------------------------------------------
    // DefineWaveform
    DefineWaveform defineWaveform (waveNameS, allPins, captureSizeM, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);

    // Set Timeout.
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(expectedTimeout)));

    // Prepare performs the validation
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, allPins, StringM1D(numAllPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, allPins, 2));

    {
      subTestHeader("Send Start with No Syncref Connections");

      // all pins should start and not timeout.
      BoolM1D actWaitValM1D(numAllPins);
      BoolM1D expWaitValM1D(numAllPins, false);
      delayMgr->WaitForSystem();
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, allPins, 1));
      VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, allPins, actWaitValM1D));
      VERBOSE_CHECK(checkEqual(allPins, expWaitValM1D, actWaitValM1D));

      // Verify DIG_CAPTURE_CNT
      IntM1D actStartCapCnt;
      VERBOSE(actStartCapCnt = (ReadRegister(DIG_CAPTURE_CNT, reg, allPins)));
      IntM1D expStartCapCnt(numAllPins, isSimMode ? 0 : captureSize);
      VERBOSE_CHECK(checkEqual(allPins, expStartCapCnt, actStartCapCnt));

      IntM1D expTrgCpuCnt(numAllPins, 0);
      getExpCpuTrigs(expTrgCpuCnt, numAllPins);

      IntM1D actTrgCpuCnt;
      VERBOSE(actTrgCpuCnt = (ReadRegister(DIG_TRG_CPU_CNT, reg, allPins)));
      VERBOSE_CHECK(checkEqual(allPins, expTrgCpuCnt, actTrgCpuCnt));

      // Verify DIG_TRG_SYNC_CNT
      IntM1D actTrgSyncCnt;
      VERBOSE(actTrgSyncCnt = (ReadRegister(DIG_TRG_SYNC_CNT, reg, allPins)));
      IntM1D expTrgSyncCnt(numAllPins, 0);
      VERBOSE_CHECK(checkEqual(allPins, expTrgSyncCnt, actTrgSyncCnt));

      BREAKPOINT("AfterTest", "TriggerConnect after Start with No Syncref Connections", 1);
    }

    {
      subTestHeader("Send Start with syncref, Connect INTERNAL write GENERATE_TRIGGER");

      // The GENERATE_TRIGGERS property needs the pin to be ARMED before the CPU START will occur.
      // We could call ConnectTriggers but that's not what the RF does.
      // The RF calls the TRIGGER_CONNECT Property with UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK.
      // This test will do the same.  Then when the START Property is called it knows
      // this pin has a syncref and will do an ARM but not a CPU START.

      //--------------------------------------------------------------------------
      // Connect triggers
      VERBOSE(SYS.ConnectSyncRef(sourcePin, syncRefName, SYNC_REF_SOURCE_CPU));
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, connectPins,
                                   UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK, DSP_TRIGGER_START, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)));

      // Prepare performs the validation
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, allPins, StringM1D(numAllPins, waveNameS)));
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, allPins, 2));

      //--------------------------------------------------------------------------
      // Send Start and trigger pins should timeout
      BoolM1D actWaitValM1D(numAllPins);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, allPins, 1));
      VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, allPins, actWaitValM1D));
      VERBOSE_CHECK(checkEqual(allPins, expTrigWaitValM1D, actWaitValM1D));

      // Verify DIG_CAPTURE_CNT
      IntM1D actStartCapCnt;
      VERBOSE(actStartCapCnt = (ReadRegister(DIG_CAPTURE_CNT, reg, allPins)));
      VERBOSE_CHECK(checkEqual(allPins, expTrigCapCount, actStartCapCnt));

      // Verify DIG_TRG_CPU_CNT
      IntM1D actTrgCpuCnt;
      VERBOSE(actTrgCpuCnt = (ReadRegister(DIG_TRG_CPU_CNT, reg, allPins)));
      VERBOSE_CHECK(checkEqual(allPins, expTrigPinCpuCount, actTrgCpuCnt));

      // Verify DIG_TRG_SYNC_CNT
      IntM1D actTrgSyncCnt(ReadRegister(DIG_TRG_SYNC_CNT, reg, allPins));
      IntM1D expTrgSyncCnt(numAllPins, 0);
      VERBOSE_CHECK(checkEqual(allPins, expTrgSyncCnt, actTrgSyncCnt));

      // Send GENERATE_TRIGGER a start on the connect line should occur.
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_GENERATE_TRIGGERS, connectPins, 1));

      // Verify DIG_CAPTURE_CNT is the same for all pins
      IntM1D actStartCapCnt1;
      VERBOSE(actStartCapCnt1 = (ReadRegister(DIG_CAPTURE_CNT, reg, allPins)));
      IntM1D expStartCapCnt1(numAllPins, isSimMode ? 0 : captureSize);
      VERBOSE_CHECK(checkEqual(allPins, expStartCapCnt1, actStartCapCnt1));

      // Verify DIG_TRG_CPU_CNT is the same for all pins
      IntM1D actTrgCpuCnt1;
      VERBOSE(actTrgCpuCnt1 = (ReadRegister(DIG_TRG_CPU_CNT, reg, allPins)));
      IntM1D expTrgCpuCnt1(numAllPins, isSimMode ? 0 : 1);
      VERBOSE_CHECK(checkEqual(allPins, expTrgCpuCnt1, actTrgCpuCnt1));

      // Verify DIG_TRG_SYNC_CNT
      IntM1D actTrgSyncCnt1;
      VERBOSE(actTrgSyncCnt1 = (ReadRegister(DIG_TRG_SYNC_CNT, reg, allPins)));
      IntM1D expTrgSyncCnt1(numAllPins, 0);
      VERBOSE_CHECK(checkEqual(allPins, expTrgSyncCnt1, actTrgSyncCnt1));

      // Disconnect Trigger and Syncref
      VERBOSE(DisconnectTrigger(connectPins, DSP_TRIGGER_START));
      VERBOSE(SYS.DisconnectSyncRef(sourcePin));

      BREAKPOINT("AfterTest", "TriggerConnect after Send Start with syncref, Connect INTERNAL write GENERATE_TRIGGER", 1);
    }
  }

  // Leave test in Initialized state.
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allPins, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test Trigger Delays using Slave Mode
// Program a delay on ch2 but the captures between ch1 and ch2 should ignore the delay
//------------------------------------------------------------------------------
TEST(TriggerDelaySlave)
{
  PrintTestName();

  //--------------------------------------------------------------------------
  // Test constants and variables
  StringS waveNameS("TriggerDelaySlave");

  StringS syncTableName("SyncTableNotShared");
  StringS syncRefName  ("SyncRowNotSharedAPins"); // Dig_OddA+Dig_EvenA

  PinML sourcePin       = "SysTrigOutNotSharedA";
  PinML destinationPins = "Dig_OddA + Dig_EvenA";
  int numDestPins(destinationPins.GetNumPins()); // 2 pins

  BoolM1D timedOutFalse(numDestPins, false);
  BoolM1D actWaitValM1D(numDestPins, false);

  utl_IPinML iPins = UTL_GetInternalPinML(destinationPins);
  Core::Resource rsrc(iPins.GetInternalTesterBusResourceId());

  const unsigned utpAverages(1);
  const unsigned offset(0);

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::HWContext::ResourcePusher push(hwc, rsrc);

  // ---------------------------------------------------------------------------
  // Test execution
  // ---------------------------------------------------------------------------

  //--------------------------------------------------------------------------
  // Test Initialization
  UnitTestSetupObjects syncTableNotShared(syncTableName);
  VERBOSE_CHECK(syncTableNotShared.Valid());

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, destinationPins, 1));

  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  //--------------------------------------------------------------------------
  subTestHeader("Capture ramps verify no delay");

  //--------------------------------------------------------------------------
  // Subtest variables
  const bool isComplex(false);
  UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);

  unsigned decimation(1);
  double converterRate(WDSP_DIG_SAMPLE_RATE_DEF);
  double sampleRate(converterRate/decimation);

  unsigned loopCount(1);
  unsigned samplesPerRamp(1 << 16); // 65536 SailboatRampGenerator SAMPLES_PER_CLK=8 INCREMENT=1
  if(isSimMode)
    samplesPerRamp = (1 << 14); // 16384
  // rampPeriodSec(samplesPerRamp/sampleRate) = 65536/1.9e9 = 34.4926uS (sim: 16384/1.9e9 = 8.623uS)
  unsigned numRamps(3); // capture 3 ramps
  unsigned captureSize(ComputeCaptureSize(isComplex, numRamps*utpAverages*loopCount*samplesPerRamp)); // 3*65536 = 196608 (sim: 3*16384=49152)
  double expectedCaptureTime(GetCaptureTime(isComplex, utpAverages, captureSize, sampleRate)); // 103.478 uS (sim: 25.869 uS)

  //--------------------------------------------------------------------------
  // Use a -1 to 1 ramp as the stimulus
  SailboatRampGenerator sailboatRampGenerator(hwc); // ctor starts it, dtor stops it

  //--------------------------------------------------------------------------
  // Connect triggers
  VERBOSE(SYS.ConnectSyncRef(sourcePin,       syncRefName, SYNC_REF_SOURCE_CPU));
  VERBOSE(ConnectTrigger    (destinationPins, syncRefName));

  //--------------------------------------------------------------------------
  // Create real Waveform
  DefineWaveform defineWaveform (waveNameS, destinationPins, captureSize,
                                 FloatM(converterRate), FloatM(decimation),
                                 UnsignedM(utpAverages), UnsignedM(loopCount), complexOrReal);

  UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

  //--------------------------------------------------------------------------
  // Set timeout
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(1.25*expectedCaptureTime)));

  //--------------------------------------------------------------------------
  // Walk through the trigger delays
  // Limit the delays to a small fraction of the ramp period 34e-6
  double triggerDelay( 6e-6 );

  //------------------------------------------------------------------------
  // Init to no trigger delay for all sites and all pins
  FloatM1D triggerDelayM1D(numDestPins, 0.0);

  //------------------------------------------------------------------------
  // Set the 2nd pin (index 1) to the trigger delay to be tested
  for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
    SITE site(sItr.GetValue());
    triggerDelayM1D[site][1] = triggerDelay;
  }

  //------------------------------------------------------------------------
  // Set the trigger delay
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_DELAY, destinationPins, triggerDelayM1D));

  //------------------------------------------------------------------------
  // Select and Prepare
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, destinationPins, StringM1D(numDestPins, waveNameS)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, destinationPins, 2));

  //--------------------------------------------------------------------------
  // Start to arm the capture
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, destinationPins, 1));

  //------------------------------------------------------------------------
  // Send one trigger
  VERBOSE(SYS.GenerateTrigger(sourcePin));

  //------------------------------------------------------------------------
  // Wait for capture to complete
  VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, destinationPins, actWaitValM1D));
  VERBOSE_CHECK(checkEqual(destinationPins, timedOutFalse, actWaitValM1D)); // should not timeout
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, destinationPins, UTL_GENERIC_STRUCT()));

  //------------------------------------------------------------------------
  // Load simulated data in sim mode both ramps are the same
  if(isSimMode) {
    int simOffset(0);
    bool syncAllSites(true);
    LoadCaptureMemory loadCaptureMemory(captureSize, simOffset, syncAllSites);
  }

  //------------------------------------------------------------------------
  // read capture and get the ramp negative going edges
  FloatM2D dataM2DAct(numDestPins, captureSize, -999.0);
  unsigned maxEdges(numRamps);
  IntM2D edgeSamplesM2D(numDestPins, maxEdges, -1);

  for (int pin_index(0); pin_index < numDestPins; ++pin_index) {
    VERBOSE(ReadRaw(destinationPins[pin_index], waveform, UnsignedM(offset), captureSize, dataM2DAct, pin_index));
    IntM1D edgeSamplesM1D(maxEdges, -1);
    bool goodRamps(true);
    VERBOSE_CHECK(goodRamps = GetRampNegativeGoingEdgeSampleNumbers(dataM2DAct[pin_index], edgeSamplesM1D));
    if(!goodRamps) {
      // Dump files
      std::ostringstream filename;
      filename << "/tmp/TriggerDelays_BadRamps_"
               << CpuTickTime::readCpuClockCount()
               << ".csv";
      std::cout << "Dumping " << filename.str() << std::endl;
      DumpCapture(dataM2DAct, filename.str().c_str());
      BREAKPOINT("AfterTestRamp", "!goodRamps", 1);
    }

    for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
      SITE site(sItr.GetValue());
      for(unsigned i(0); i < maxEdges; ++i) {
        edgeSamplesM2D[site][pin_index][i] = edgeSamplesM1D[site][i];
      }
    }
  }

  //------------------------------------------------------------------------
  // Walk through the found edges and save the valid ones
  for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
    SITE site(sItr.GetValue());
    std::vector<int> Ch1Edges, Ch2Edges;
    for (int pin_index(0); pin_index < numDestPins; ++pin_index) {
      for(unsigned i(0); i < maxEdges; ++i) {
        int edge(edgeSamplesM2D[site][pin_index][i]);
        if((edge > 0) && (edge < captureSize)) {
          if(pin_index == 0)
            Ch1Edges.push_back(edge);
          else
            Ch2Edges.push_back(edge);
        }
      }
    }
    CHECK(Ch1Edges.size() >= 2);
    CHECK(Ch2Edges.size() >= 2);

    // Remove the unmatched edges
    if(triggerDelay > 0.0) {
      if(Ch1Edges[0] < Ch2Edges[0]) {
        Ch1Edges.erase(Ch1Edges.begin()); // throw first one away
      }
    }
    else if(triggerDelay < 0.0) {
      if(Ch2Edges[0] < Ch1Edges[0]) {
        Ch2Edges.erase(Ch2Edges.begin()); // throw first one away
      }
    }

    CHECK(Ch1Edges.size() >= 2);
    CHECK(Ch2Edges.size() >= 2);

    // Find the time difference between the ramp edges
    // and check equal to the trigger delay
    int minEdgeCount(std::min(Ch1Edges.size(), Ch2Edges.size()));
    for(int edgeIdx(0); edgeIdx<minEdgeCount; ++edgeIdx) {
      int edgeDiffSamples(Ch1Edges[edgeIdx] - Ch2Edges[edgeIdx]);
      double edgeDiffTime(edgeDiffSamples/sampleRate);
      double expDelay(0);
      double delayTolerance(1.0e-9); // From FW (Dave M)
      VERBOSE(CHECK_CLOSE(expDelay, edgeDiffTime, delayTolerance));
      if(std::abs(expDelay - edgeDiffTime) > delayTolerance) {
        // Dump files
        std::ostringstream filename;
        filename << "/tmp/TriggerDelays_"
                 << CpuTickTime::readCpuClockCount()
                 << ".csv";
        std::cout << "Dumping " << filename.str() << std::endl;
        DumpCapture(dataM2DAct, filename.str().c_str());
        BREAKPOINT("AfterTestRamp", "std::abs(expDelay - edgeDiffTime) > delayTolerance", 1);
      }

      if ( isDebug() )
        std::cout << "TriggerDelays triggerDelay " << triggerDelay
                  << " Ch1Edges[edgeIdx=" << edgeIdx << "] = " << Ch1Edges[edgeIdx]
                  << " Ch2Edges[edgeIdx=" << edgeIdx << "] = " << Ch2Edges[edgeIdx]
                  << " edgeDiffSamples " << edgeDiffSamples
                  << " edgeDiffTime " << edgeDiffTime
                  << std::endl;
    }

    BREAKPOINT("AfterTest", "Decimation = 1; Capture ramps", 1);
  }

  // Disconnect
  VERBOSE(DisconnectTrigger (destinationPins, DSP_TRIGGER_START));
  VERBOSE(SYS.DisconnectSyncRef(sourcePin));

  // Cleanup
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, destinationPins, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
TEST(SharedSyncTriggerStart)
{
  PrintTestName();

  //--------------------------------------------------------------------------
  // SysTrigOutShared is a shared syncbus trigger source pin across all sites
  // The purpose of this test is to ensure syncbus triggers always fire
  //--------------------------------------------------------------------------

  // Test constants and variables
  StringS waveNameS("SharedSyncTriggerStart");

  StringS syncTableName("SyncTableShared");
  StringS syncRefName  ("SyncRowSharedAPins"); // Dig_OddA+Dig_EvenA

  PinML sourcePin       = "SysTrigOutShared";
  PinML destinationPins = "Dig_OddA + Dig_EvenA";
  int numDestPins(destinationPins.GetNumPins()); // 2 pins

  //--------------------------------------------------------------------------
  // Test Initialization
  UnitTestSetupObjects syncTableShared(syncTableName);
  VERBOSE_CHECK(syncTableShared.Valid());

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, destinationPins, 1));

  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  const double converterRate(WDSP_DIG_SAMPLE_RATE_DEF);
  const unsigned decimation(1);
  const double sampleRate(converterRate/decimation);

  const bool isComplex(false);
  const UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);

  const unsigned loopCount(1);
  const unsigned utpAverages(1);
  const unsigned numPeriods(1);
  unsigned samplesPerRamp(1 << 16); // 65536 SailboatRampGenerator SAMPLES_PER_CLK=8 INCREMENT=1
  if(isSimMode)
    samplesPerRamp = (1 << 14); // 16384

  const unsigned captureSize(ComputeCaptureSize(isComplex, utpAverages*loopCount*samplesPerRamp*numPeriods));
  const double expectedCaptureTime(GetCaptureTime(isComplex, utpAverages, captureSize, sampleRate));

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  //--------------------------------------------------------------------------
  // Use a -1 to 1 ramp as the stimulus
  SailboatRampGenerator sailboatRampGenerator(hwc); // ctor starts it, dtor stops it

  //--------------------------------------------------------------------------
  // Test Setup

  //--------------------------------------------------------------------------
  // Set timeout
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(1.25*expectedCaptureTime)));

  //--------------------------------------------------------------------------
  // Create Waveform
  DefineWaveform defineWaveform (waveNameS, destinationPins, captureSize,
                                 FloatM(converterRate), FloatM(decimation),
                                 UnsignedM(utpAverages), UnsignedM(loopCount), complexOrReal);

  //--------------------------------------------------------------------------
  // Connect triggers
  VERBOSE(SYS.ConnectSyncRef(sourcePin,       syncRefName, SYNC_REF_SOURCE_CPU));
  VERBOSE(ConnectTrigger    (destinationPins, syncRefName));

  //------------------------------------------------------------------------
  // Select and Prepare
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, destinationPins, StringM1D(numDestPins, waveNameS)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, destinationPins, 2));

  // ---------------------------------------------------------------------------
  // Test execution serialize sites and run trigger tests
  // ---------------------------------------------------------------------------
  BoolM1D actWaitValM1D(numDestPins, false);
  Sites SavedSites = ActiveSites;
  for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
    SITE site(siteItr.GetValue());

    //------------------------------------------------------------------------
    // Declare expected before setting active sites
    BoolM1D expWaitValM1D(numDestPins, false);
    IntM1D  expCapCntM1D(numDestPins, isSimMode ? 0 : captureSize);
    IntM1D  expSyncTrigCntM1D(numDestPins, isSimMode ? 0 : 1);

    //------------------------------------------------------------------------
    stringstream subhdr;
    subhdr << "Shared GenerateTrigger for site: " << site ;
    subTestHeader(subhdr.str());

    //------------------------------------------------------------------------
    // Start to arm the capture
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, destinationPins, 1));

    //------------------------------------------------------------------------
    // enable 1 site at a time
    VERBOSE(RunTime.SetActiveSites(*siteItr));

    //------------------------------------------------------------------------
    // Send trigger to one site
    VERBOSE(SYS.GenerateTrigger(sourcePin));

    //------------------------------------------------------------------------
    // restore active sites
    VERBOSE(RunTime.SetActiveSites(SavedSites));

    //------------------------------------------------------------------------
    // Wait for capture to complete
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, destinationPins, actWaitValM1D));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, destinationPins, UTL_GENERIC_STRUCT()));

    //------------------------------------------------------------------------
    // Read Registers
    IntM1D  actCapCntM1D      (ReadRegister(DIG_CAPTURE_CNT,  reg, destinationPins));
    IntM1D  actSyncTrigCntM1D (ReadRegister(DIG_TRG_SYNC_CNT, reg, destinationPins));

    //------------------------------------------------------------------------
    // Check expected values and actual values
    // one site trigger should trigger all sites
    VERBOSE_CHECK(checkEqual(destinationPins, expWaitValM1D, actWaitValM1D));
    VERBOSE_CHECK(checkEqual(destinationPins, expCapCntM1D, actCapCntM1D));
    VERBOSE_CHECK(checkEqual(destinationPins, expSyncTrigCntM1D, actSyncTrigCntM1D));

    BREAKPOINT("AfterTest", subhdr.str().c_str(), 1);
  }

  //------------------------------------------------------------------------
  // Verify that the shared trigger goes to all sites
  // after restoring active sites
  //------------------------------------------------------------------------

  //------------------------------------------------------------------------
  subTestHeader("Shared GenerateTrigger for all sites");

  //------------------------------------------------------------------------
  // Restore active sites
  VERBOSE(RunTime.SetActiveSites(SavedSites));

  //------------------------------------------------------------------------
  // Start to arm the capture
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, destinationPins, 1));

  //------------------------------------------------------------------------
  // Send one trigger
  VERBOSE(SYS.GenerateTrigger(sourcePin));

  //------------------------------------------------------------------------
  // Wait for capture to complete
  VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, destinationPins, actWaitValM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, destinationPins, UTL_GENERIC_STRUCT()));

  //------------------------------------------------------------------------
  // Read Registers
  IntM1D  actCapCntM1D      (ReadRegister(DIG_CAPTURE_CNT,  reg, destinationPins));
  IntM1D  actSyncTrigCntM1D (ReadRegister(DIG_TRG_SYNC_CNT, reg, destinationPins));

  //------------------------------------------------------------------------
  // Check expected values and actual values
  BoolM1D expWaitVal1M1D     (numDestPins, false);
  IntM1D  expCapCnt1M1D      (numDestPins, isSimMode ? 0 : captureSize);
  IntM1D  expSyncTrigCnt1M1D (numDestPins, isSimMode ? 0 : 1);

  VERBOSE_CHECK(checkEqual(destinationPins, expWaitVal1M1D,     actWaitValM1D));
  VERBOSE_CHECK(checkEqual(destinationPins, expCapCnt1M1D,      actCapCntM1D));
  VERBOSE_CHECK(checkEqual(destinationPins, expSyncTrigCnt1M1D, actSyncTrigCntM1D));

  BREAKPOINT("AfterTest", "After GenerateTrigger for all sites", 1);

  //------------------------------------------------------------------------
  // Disconnect
  VERBOSE(DisconnectTrigger (destinationPins, DSP_TRIGGER_START));
  VERBOSE(SYS.DisconnectSyncRef(sourcePin));

  //------------------------------------------------------------------------
  // cleanup
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, destinationPins, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
TEST(RegisterAccess)
{
  // read task
  // DIGHB register address 0x100 (DIGHB_STAT) will map to SAILBOAT register DIG_STATUS field CAPTURE_STATE
  // STAT bits 4,5 map to DIG_STATUS bits 2,3 for CH1
  // STAT bits 6,7 map to DIG_STATUS bits 2,3 for CH2
  // STAT bit 8 set to 1 if DIG_NUM_LOOPS_ACT > 0 for CH1
  // STAT bit 9 set to 1 if DIG_NUM_LOOPS_ACT > 0 for CH2
  // DIGHB register address 0x504 will map to SAILBOAT register DIG_NUM_LOOPS_ACT

  PrintTestName();

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  StringS syncTableName("SyncTableNotShared");
  StringS syncRefName  ("SyncRowNotSharedAPins"); // Dig_OddA+Dig_EvenA

  PinML sourcePin("SysTrigOutNotSharedA");
  PinML destinationPins("Dig_OddA + Dig_EvenA");
  int numPins(destinationPins.GetNumPins());

  const bool isComplex(false);
  UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);

  unsigned utpAverages(1);
  unsigned loopCount(2);
  double sampleRate(WDSP_DIG_SAMPLE_RATE_DEF);
  unsigned captureSize(ComputeCaptureSize(isComplex, sampleRate / 2.0)); // capture for .5 sec.
  double expectedCaptureTimePerTrigger(GetCaptureTime(isComplex, utpAverages, captureSize, sampleRate));
  unsigned expectedWaitTimeUs((expectedCaptureTimePerTrigger * 1e6) + 0.5); // add 0.5 to round up.
  StringS waveNameS("RegisterAccess");
  UnsignedM captureSizeM(captureSize);
  UnsignedM decimationRatioM(1);
  UnsignedM utpAveragesM(utpAverages);
  UnsignedM loopCountM(loopCount);
  FloatM sampleRateM(sampleRate);

  //--------------------------------------------------------------------------
  // Test execution
  UnitTestSetupObjects syncTableNotShared(syncTableName);
  VERBOSE_CHECK(syncTableNotShared.Valid());

  //--------------------------------------------------------------------------
  // Connect triggers
  VERBOSE(SYS.ConnectSyncRef(sourcePin, syncRefName, SYNC_REF_SOURCE_CPU));
  VERBOSE(ConnectTrigger(destinationPins, syncRefName));

  //--------------------------------------------------------------------------
  // DefineWaveform
  DefineWaveform defineWaveform (waveNameS, destinationPins, captureSizeM, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);

  // Set Timeout to large value to get it out of the way.
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(2.0*expectedCaptureTimePerTrigger)));

  // Write DIG_CONTROL to ARM and then DISARM to force IDLE state and ACT registers back to 0 values.
  utl_IPinML iPins = UTL_GetInternalPinML(destinationPins);
  for (Core::SegmentRsrcIter segIter(iPins.GetFilteredTesterBusResource()); !segIter.atEnd(); ++segIter) {
    reg.setResource(*segIter);
    reg.write(DIG_CONTROL, (DIG_CONTROL_CAPTURE_ARM_WE | DIG_CONTROL_CAPTURE_ARM));
    reg.write(DIG_CONTROL,  DIG_CONTROL_CAPTURE_ARM_WE);
  }

  // Prepare performs the validation
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, destinationPins, StringM1D(numPins, waveNameS)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, destinationPins, 2));

  UTL_DSP_REGISTER_STRUCT st1(UTL_DSP_REGISTER_READ_TASK, DIGHB_DSP_DBG_LOOP_CNT, 3); // set value to some value other than 0.
  UTL_DSP_REGISTER_STRUCT st2(UTL_DSP_REGISTER_READ_TASK, DIGHB_STAT, 3); // set value to some value other than 0.
  unsigned expVal1(0);
  unsigned expVal(0x000);
  unsigned expVal2(0);

  subTestHeader("Test IDLE and No Loops");

  // The REGISTER value should be IDLE, no triggers yet and no loops.
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_REGISTER, destinationPins, st1));
  VERBOSE_CHECK_EQUAL(expVal1, st1.Value);
  if ((expVal1 != st1.Value) || enableVerbose) {
    std::cout << std::hex << "Addr: 0x" << DIGHB_DSP_DBG_LOOP_CNT << std::dec
              << " expVal1 " << expVal1 << " st1.Value " << st1.Value << std::endl;
  }

  // DIGHB register address 0x100 (DIGHB_STAT) will map to SAILBOAT register DIG_STATUS field CAPTURE_STATE
  // STAT bits 4,5 map to DIG_STATUS bits 2,3 for CH1
  // STAT bits 6,7 map to DIG_STATUS bits 2,3 for CH2
  // STAT bit 8 set to 1 if DIG_NUM_LOOPS_ACT > 0 for CH1
  // STAT bit 9 set to 1 if DIG_NUM_LOOPS_ACT > 0 for CH2

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_REGISTER, destinationPins, st2));
  VERBOSE_CHECK_EQUAL(expVal2, st2.Value);
  if ((expVal2 != st2.Value) || enableVerbose) {
    std::cout << std::hex << "Addr: 0x" << DIGHB_STAT << " expVal2 0x"
              << expVal2 << " st2.Value 0x" << st2.Value << std::dec << std::endl;
  }

  BREAKPOINT("AfterTest", "RegisterAccess after Idle and No Loops", 1);

  subTestHeader("Test ARM and No Loops");

  // ARM for Capture
  delayMgr->WaitForSystem();
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, destinationPins, 1));

  // The REGISTER value should be armed, no triggers yet and no loops.
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_REGISTER, destinationPins, st1));
  VERBOSE_CHECK_EQUAL(expVal1, st1.Value);
  if ((expVal1 != st1.Value) || enableVerbose) {
    std::cout << std::hex << "Addr: 0x" << DIGHB_DSP_DBG_LOOP_CNT << std::dec
              << " expVal1 " << expVal1 << " st1.Value " << st1.Value << std::endl;
  }

  // DIGHB register address 0x100 (DIGHB_STAT) will map to SAILBOAT register DIG_STATUS field CAPTURE_STATE
  // STAT bits 4,5 map to DIG_STATUS bits 2,3 for CH1
  // STAT bits 6,7 map to DIG_STATUS bits 2,3 for CH2
  // STAT bit 8 set to 1 if DIG_NUM_LOOPS_ACT > 0 for CH1
  // STAT bit 9 set to 1 if DIG_NUM_LOOPS_ACT > 0 for CH2

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_REGISTER, destinationPins, st2));
  expVal = 0x050;
  expVal2 = (isSimMode ? 0 : expVal);
  VERBOSE_CHECK_EQUAL(expVal2, st2.Value);
  if ((expVal2 != st2.Value) || enableVerbose) {
    std::cout << std::hex << "Addr: 0x" << DIGHB_STAT << " expVal2 0x"
              << expVal2 << " st2.Value 0x" << st2.Value << std::dec << std::endl;
  }

  BREAKPOINT("AfterTest", "RegisterAccess after ARM and No Loops", 1);

  subTestHeader("Test BUSY and 1 Loop");

  // Send Trigger and read registers before it completes
  VERBOSE(SYS.GenerateTrigger(sourcePin));

  // DIG_STATUS is read only.  In sim the value will be 0;
  // Should be ARMED and BUSY and loopCnt = 0 because loop didn't complete
  // DIGHB register address 0x100 (DIGHB_STAT) will map to SAILBOAT register DIG_STATUS field CAPTURE_STATE
  // STAT bits 4,5 map to DIG_STATUS bits 2,3 for CH1
  // STAT bits 6,7 map to DIG_STATUS bits 2,3 for CH2
  // STAT bit 8 set to 1 if DIG_NUM_LOOPS_ACT > 0 for CH1
  // STAT bit 9 set to 1 if DIG_NUM_LOOPS_ACT > 0 for CH2

  // Expect Capture in progress, 0x10 << 2 and 0x10 << 4
  // Expect Loop Count Act to be 0 for the loop starting since it increments only after loop completes
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_REGISTER, destinationPins, st2));
  expVal = 0xA0;
  expVal2 = (isSimMode ? 0 : expVal);
  VERBOSE_CHECK_EQUAL(expVal2, st2.Value);
  if ((expVal2 != st2.Value) || enableVerbose) {
    std::cout << std::hex << "Addr: 0x" << DIGHB_STAT << " expVal2 0x"
              << expVal2 << " st2.Value 0x" << st2.Value << std::dec << std::endl;
  }

  // The REGISTER value should be 0 loop count;
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_REGISTER, destinationPins, st1));
  expVal1 = 0;
  VERBOSE_CHECK_EQUAL(expVal1, st1.Value);
  if ((expVal1 != st1.Value) || enableVerbose) {
    std::cout << std::hex << "Addr: 0x" << DIGHB_DSP_DBG_LOOP_CNT << std::dec
              << " expVal1 " << expVal1 << " st1.Value " << st1.Value << std::endl;
  }

  // Wait for capture to complete and then read for loop count.
  VERBOSE(Cosmos::MicroSecDelay::wait(expectedWaitTimeUs));

  // Should be ARMED and loopCnt > 0
  // DIGHB register address 0x100 (DIGHB_STAT) will map to SAILBOAT register DIG_STATUS field CAPTURE_STATE
  // STAT bits 4,5 map to DIG_STATUS bits 2,3 for CH1
  // STAT bits 6,7 map to DIG_STATUS bits 2,3 for CH2
  // STAT bit 8 set to 1 if DIG_NUM_LOOPS_ACT > 0 for CH1
  // STAT bit 9 set to 1 if DIG_NUM_LOOPS_ACT > 0 for CH2

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_REGISTER, destinationPins, st2));
  expVal = 0x350;
  expVal2 = (isSimMode ? 0 : expVal);
  VERBOSE_CHECK_EQUAL(expVal2, st2.Value);
  if ((expVal2 != st2.Value) || enableVerbose) {
    std::cout << std::hex << "Addr: 0x" << DIGHB_STAT << " expVal2 0x"
              << expVal2 << " st2.Value 0x" << st2.Value << std::dec << std::endl;
  }

  BREAKPOINT("AfterTest", "RegisterAccess after Busy and 1 loop", 1);

  subTestHeader("Test BUSY and 2 Loops");

  // Send Trigger and read registers before it completes
  VERBOSE(SYS.GenerateTrigger(sourcePin));

  // DIG_STATUS is read only.  In sim the value will be 0;
  // There are still Loops remaining to do.
  // Should be ARMED and BUSY and loopCnt > 0
  // DIGHB register address 0x100 (DIGHB_STAT) will map to SAILBOAT register DIG_STATUS field CAPTURE_STATE
  // STAT bits 4,5 map to DIG_STATUS bits 2,3 for CH1
  // STAT bits 6,7 map to DIG_STATUS bits 2,3 for CH2
  // STAT bit 8 set to 1 if DIG_NUM_LOOPS_ACT > 0 for CH1
  // STAT bit 9 set to 1 if DIG_NUM_LOOPS_ACT > 0 for CH2

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_REGISTER, destinationPins, st2));
  expVal = 0x3A0;
  expVal2 = (isSimMode ? 0 : expVal);
  VERBOSE_CHECK_EQUAL(expVal2, st2.Value);
  if ((expVal2 != st2.Value) || enableVerbose) {
    std::cout << std::hex << "Addr: 0x" << DIGHB_STAT << " expVal2 0x"
              << expVal2 << " st2.Value 0x" << st2.Value << std::dec << std::endl;
  }

  // The REGISTER value should be 1 loop count;
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_REGISTER, destinationPins, st1));
  expVal1 = (isSimMode ? 0 : 1);
  VERBOSE_CHECK_EQUAL(expVal1, st1.Value);
  if ((expVal1 != st1.Value) || enableVerbose) {
    std::cout << std::hex << "Addr: 0x" << DIGHB_DSP_DBG_LOOP_CNT << std::dec
              << " expVal1 " << expVal1 << " st1.Value " << st1.Value << std::endl;
  }

  // Wait for capture to complete and then read for loop count.
  VERBOSE(Cosmos::MicroSecDelay::wait(expectedWaitTimeUs));

  // DIG_STATUS is read only.  In sim the value will be 0;
  // Should be IDLE and loopCnt > 0
  // DIGHB register address 0x100 (DIGHB_STAT) will map to SAILBOAT register DIG_STATUS field CAPTURE_STATE
  // STAT bits 4,5 map to DIG_STATUS bits 2,3 for CH1
  // STAT bits 6,7 map to DIG_STATUS bits 2,3 for CH2
  // STAT bit 8 set to 1 if DIG_NUM_LOOPS_ACT > 0 for CH1
  // STAT bit 9 set to 1 if DIG_NUM_LOOPS_ACT > 0 for CH2

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_REGISTER, destinationPins, st2));
  expVal = 0x300;
  expVal2 = (isSimMode ? 0 : expVal);
  VERBOSE_CHECK_EQUAL(expVal2, st2.Value);
  if ((expVal2 != st2.Value) || enableVerbose) {
    std::cout << std::hex << "Addr: 0x" << DIGHB_STAT << " expVal2 0x"
              << expVal2 << " st2.Value 0x" << st2.Value << std::dec << std::endl;
  }

  // The REGISTER value should be 2 loop count;
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_REGISTER, destinationPins, st1));
  expVal1 = (isSimMode ? 0 : loopCount);
  VERBOSE_CHECK_EQUAL(expVal1, st1.Value);
  if ((expVal1 != st1.Value) || enableVerbose) {
    std::cout << std::hex << "Addr: 0x" << DIGHB_DSP_DBG_LOOP_CNT << std::dec
              << " expVal1 " << expVal1 << " st1.Value " << st1.Value << std::endl;
  }

  BREAKPOINT("AfterTest", "RegisterAccess after Busy and 2 loops", 1);

  // Disconnect Trigger and Syncref
  VERBOSE(DisconnectTrigger(destinationPins, DSP_TRIGGER_START));
  VERBOSE(SYS.DisconnectSyncRef(sourcePin));

  // Leave test in Initialized state.
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, destinationPins, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test UTP Sync
//------------------------------------------------------------------------------
TEST(UtpSync)
{
  PrintTestName();

  //--------------------------------------------------------------------------
  // Test constants and variables
  StringS waveNameS("UTP");

  StringS syncTableName("SyncTableNotShared");
  StringS syncRefName  ("SyncRowNotSharedAPins");

  PinML sourcePin       = "SysTrigOutNotSharedA";
  PinML destinationPins = "Dig_OddA + Dig_EvenA";
  int numDestPins(destinationPins.GetNumPins()); // 2 pins

  const BoolM1D timedOutFalse(numDestPins, false);
  BoolM1D actWaitValM1D(numDestPins, false);

  utl_IPinML iPins = UTL_GetInternalPinML(destinationPins);
  Core::Resource rsrc(iPins.GetInternalTesterBusResourceId());

  const unsigned loopCount(4);
  const unsigned utpAverages(1);
  const unsigned offset(0);
  bool useSeq(true);

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  Core::HWContext::ResourcePusher push(hwc, rsrc);

  #if 0
  std::ostringstream filename;
  filename << "/tmp/UtpSyncOffTrigger" << CpuTickTime::readCpuClockCount() << ".csv";
  ofstream csvfile;
  csvfile.open(filename.str());
  csvfile << "First Sample,Next Sample\n";
  #endif

  //--------------------------------------------------------------------------
  // Test Initialization
  UnitTestSetupObjects syncTableNotShared(syncTableName);
  VERBOSE_CHECK(syncTableNotShared.Valid());

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, destinationPins, 1));

  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  //--------------------------------------------------------------------------
  // Connect triggers
  if (useSeq)
    VERBOSE(SYS.ConnectSyncRef(sourcePin,syncRefName,SYNC_REF_SOURCE_SEQUENCE));
  else
    VERBOSE(SYS.ConnectSyncRef(sourcePin,syncRefName,SYNC_REF_SOURCE_CPU));

  VERBOSE(ConnectTrigger(destinationPins, syncRefName));

  //--------------------------------------------------------------------------
  // Subtest constants
  const bool isComplex(false);
  UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);

  unsigned decimation(1);
  double converterRate(WDSP_DIG_SAMPLE_RATE_DEF);
  double sampleRate(converterRate/decimation);

  unsigned samplesPerRamp(1 << 16); // 65536 step ramp
  if(isSimMode)
    samplesPerRamp = (1 << 14); // 16384
  const unsigned memdatCaptureSize(samplesPerRamp*utpAverages*loopCount);
  const unsigned digUtpCaptureSize(samplesPerRamp*loopCount);
  const double expectedCaptureTime(GetCaptureTime(isComplex, utpAverages, memdatCaptureSize, sampleRate));
  // The x2 in expectedCaptureTimePerTrigger is to account for the worst case
  // scenario where the Trigger just misses the start of the UTP and has to
  // wait to come around the second time
  const double expectedCaptureTimePerTrigger((expectedCaptureTime/loopCount)*2);

  std::vector<bool> utpSyncEnable = { true, false };

  //--------------------------------------------------------------------------
  // Use a -1 to 1 ramp as the stimulus
  SailboatRampGenerator sailboatRampGenerator(hwc); // ctor starts it, dtor stops it

  //--------------------------------------------------------------------------
  // Set timeout
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(1.25*expectedCaptureTimePerTrigger)));

  //--------------------------------------------------------------------------
  // Create real Waveform
  DefineWaveform defineWaveform (waveNameS, destinationPins, samplesPerRamp,
      FloatM(converterRate), FloatM(decimation),
      UnsignedM(utpAverages), UnsignedM(loopCount), complexOrReal);

  UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

  //--------------------------------------------------------------------------
  // Test UTP Sync enabled and disabled
  for(auto enableUtpSync : utpSyncEnable) {

    //--------------------------------------------------------------------------
    if (enableUtpSync)
      subTestHeader("UTP Sync Enabled Capture Ramps");
    else
      subTestHeader("UTP Sync Disabled Capture Ramps");

    //------------------------------------------------------------------------
    // Enable/Disable UTP Sync
    BoolM1D enableUtpSyncM1D(numDestPins, enableUtpSync);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, destinationPins, enableUtpSyncM1D));

    //------------------------------------------------------------------------
    // Select and Prepare
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, destinationPins, StringM1D(numDestPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, destinationPins, 2));

    //--------------------------------------------------------------------------
    // Start to arm the capture
    delayMgr->WaitForSystem();
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, destinationPins, 1));

    //------------------------------------------------------------------------
    // Send loopCount triggers and wait expected time for each capture.
    if (useSeq) {
      SEQ.BeginRecording("SendTriggers");
      for (int i(0); i < loopCount; ++i) {
        SYS.GenerateTrigger(sourcePin);
        SEQ.Wait(1.34*expectedCaptureTimePerTrigger);
      }
      SEQ.EndRecording();

      // Execute the sequence to send the triggers
      VERBOSE(SEQ.Start("SendTriggers"));
      CHECK_EQUAL(false, SEQ.Wait()); // should not timeout
      SEQ.Stop();
      SEQ.DeleteAll();
    }
    else {
      for (int i(0); i < loopCount; ++i) {
        VERBOSE(SYS.GenerateTrigger(sourcePin));
        VERBOSE(TIME.Wait(1.25*expectedCaptureTimePerTrigger));
      }
    }

    BoolM1D actWaitValM1D(numDestPins), expWaitValM1D(numDestPins, false);
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, destinationPins, actWaitValM1D));
    VERBOSE_CHECK(checkEqual(destinationPins, expWaitValM1D, actWaitValM1D)); // should not timeout
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, destinationPins, UTL_GENERIC_STRUCT()));

    BREAKPOINT("AfterTest", "UTP after send all triggers", 1);

    //--------------------------------------------------------------------------
    // Verify that DIG_TRG_SYNC_CNT indicates loop count triggers to both channels
    // Verify that DIG_TRG_CPU_CNT  indicates 0 triggers to both channels
    // Verify that DIG_CAPTURE_CNT is at the expected count
    IntM1D trgSyncCnt    (ReadRegister(DIG_TRG_SYNC_CNT, reg, destinationPins));
    IntM1D numOfLoopsAct (ReadRegister(DIG_NUM_LOOPS_ACT,reg, destinationPins));
    IntM1D trgCpuCnt     (ReadRegister(DIG_TRG_CPU_CNT,  reg, destinationPins));
    IntM1D actCaptCnt    (ReadRegister(DIG_CAPTURE_CNT,  reg, destinationPins));

    if(!isSimMode) {
      VERBOSE_CHECK(checkEqual(destinationPins,  loopCount, trgSyncCnt));
      VERBOSE_CHECK(checkEqual(destinationPins,  loopCount, numOfLoopsAct));
      VERBOSE_CHECK(checkEqual(destinationPins,  0, trgCpuCnt));
      VERBOSE_CHECK(checkEqual(destinationPins,  memdatCaptureSize, actCaptCnt));
    }

    //------------------------------------------------------------------------
    // Load simulated data in sim mode
    if(isSimMode) {
      int simOffset(0);
      bool syncAllSites(true);
      LoadCaptureMemory loadCaptureMemory(memdatCaptureSize, simOffset, syncAllSites);
    }

    //------------------------------------------------------------------------
    // Read captured data and verify the following for UTP Sync enabled/disabled:
    // Sync Enabled: The nth sample of each average and the nth sample of
    //               each loop should all be equal.
    // Sync Disabled: The nth sample of each average with be equal within a
    //                loop, but the nth sample of each loop will NOT be
    //                equal.

    // Check the first, middle, and last samples
    int sampleOffset1(0);
    int sampleOffset2(samplesPerRamp/2);
    int sampleOffset3(samplesPerRamp-1);

    FloatM2D dataM2DAct(numDestPins, digUtpCaptureSize, -999.0);
    for (int pinIndex(0); pinIndex < numDestPins; ++pinIndex) {
      VERBOSE(ReadRaw(destinationPins[pinIndex], waveform, UnsignedM(offset), digUtpCaptureSize, dataM2DAct, pinIndex));

      for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
        SITE site(sItr.GetValue());
        int pin_index(pinIndex);

        // The subtest to verify UTP Averaging is no longer needed as this
        // feature will be tested by TEST(UtpAverage)
#if 0
        //---------------------------------------------------------------------
        // Check UTP Averaging
        subTestHeader("UTP Average");
        for(int avgIdx(1); avgIdx < utpAverages; ++avgIdx) {
          int multiplier(samplesPerRamp*avgIdx);
          if(!isSimMode) {
            VERBOSE_CHECK(dataM2DAct[site][pin_index][sampleOffset1] == dataM2DAct[site][pin_index][multiplier]);
            VERBOSE_CHECK(dataM2DAct[site][pin_index][sampleOffset2] == dataM2DAct[site][pin_index][sampleOffset2+multiplier]);
            VERBOSE_CHECK(dataM2DAct[site][pin_index][sampleOffset3] == dataM2DAct[site][pin_index][sampleOffset3+multiplier]);
            if (enableVerbose) {
              std::cout << "First Sample Idx: "  << sampleOffset1
                        << " Corresponding Sample Idx: " << multiplier
                        << " First Sample Val: "  << dataM2DAct[site][pin_index][sampleOffset1]
                        << " Corresponding Sample Val: " << dataM2DAct[site][pin_index][multiplier]
                        << std::endl;

              std::cout << "Mid   Sample Idx: "  << sampleOffset2
                        << " Corresponding Sample Idx: " << sampleOffset2+multiplier
                        << " First Sample Val: "
                        << dataM2DAct[site][pin_index][sampleOffset2]
                        << " Corresponding Sample Val: " << dataM2DAct[site][pin_index][sampleOffset2+multiplier]
                        << std::endl;

              std::cout << "Last  Sample Idx: "  << sampleOffset3
                        << " Corresponding Sample Idx: " << sampleOffset3+multiplier
                        << " First Sample Val: "  << dataM2DAct[site][pin_index][sampleOffset3]
                        << " Corresponding Sample Val: "
                        << dataM2DAct[site][pin_index][sampleOffset3+multiplier] << std::endl;
            }
          }
        }
#endif
        //---------------------------------------------------------------------
        // Check Loops
        for(int loopIdx(1); loopIdx < loopCount; ++loopIdx) {
          int loopOffset1(samplesPerRamp*(loopIdx-1));
          int loopOffset2(samplesPerRamp*loopIdx);
          if (enableUtpSync) {
            if(!isSimMode) {
              VERBOSE_CHECK(dataM2DAct[site][pin_index][sampleOffset1+loopOffset1] == dataM2DAct[site][pin_index][loopOffset2]);
              VERBOSE_CHECK(dataM2DAct[site][pin_index][sampleOffset2+loopOffset1] == dataM2DAct[site][pin_index][sampleOffset2+loopOffset2]);
              VERBOSE_CHECK(dataM2DAct[site][pin_index][sampleOffset3+loopOffset1] == dataM2DAct[site][pin_index][sampleOffset3+loopOffset2]);
              if (enableVerbose) {
                std::cout << "First Sample Idx: "  << sampleOffset1+loopOffset1
                          << " Corresponding Sample Idx: " << loopOffset2
                          << " First Sample Val: " << dataM2DAct[site][pin_index][sampleOffset1+loopOffset1]
                          << " Corresponding Sample Val: " << dataM2DAct[site][pin_index][loopOffset2]
                          << std::endl;

                std::cout << "Mid   Sample Idx: "  << sampleOffset2+loopOffset1
                          << " Corresponding Sample Idx: " << sampleOffset2+loopOffset2
                          << " First Sample Val: " << dataM2DAct[site][pin_index][sampleOffset2+loopOffset1]
                          << " Corresponding Sample Val: " << dataM2DAct[site][pin_index][sampleOffset2+loopOffset2]
                          << std::endl;

                std::cout << "Last  Sample Idx: "  << sampleOffset3+loopOffset1
                          << " Corresponding Sample Idx: " << sampleOffset3+loopOffset2
                          << " First Sample Val: " << dataM2DAct[site][pin_index][sampleOffset3+loopOffset1]
                          << " Corresponding Sample Val: " << dataM2DAct[site][pin_index][sampleOffset3+loopOffset2]
                          << std::endl;
              }
            }
          }
          else { // UTP Sync Disabled
            if(!isSimMode) {
              VERBOSE_CHECK(dataM2DAct[site][pin_index][sampleOffset1+loopOffset1] != dataM2DAct[site][pin_index][loopOffset2]);
              VERBOSE_CHECK(dataM2DAct[site][pin_index][sampleOffset2+loopOffset1] != dataM2DAct[site][pin_index][sampleOffset2+loopOffset2]);
              VERBOSE_CHECK(dataM2DAct[site][pin_index][sampleOffset3+loopOffset1] != dataM2DAct[site][pin_index][sampleOffset3+loopOffset2]);
              if (enableVerbose) {
                std::cout << "First Sample Idx: "  << sampleOffset1+loopOffset1
                          << " Corresponding Sample Idx: " << loopOffset2
                          << " First Sample Val: " << dataM2DAct[site][pin_index][sampleOffset1+loopOffset1]
                          << " Corresponding Sample Val: " << dataM2DAct[site][pin_index][loopOffset2]
                          << std::endl;

                std::cout << "Mid   Sample Idx: "  << sampleOffset2+loopOffset1
                          << " Corresponding Sample Idx: " << sampleOffset2+loopOffset2
                          << " First Sample Val: " << dataM2DAct[site][pin_index][sampleOffset2+loopOffset1]
                          << " Corresponding Sample Val: " << dataM2DAct[site][pin_index][sampleOffset2+loopOffset2]
                          << std::endl;

                std::cout << "Last  Sample Idx: "  << sampleOffset3+loopOffset1
                          << " Corresponding Sample Idx: " << sampleOffset3+loopOffset2
                          << " First Sample Val: " << dataM2DAct[site][pin_index][sampleOffset3+loopOffset1]
                          << " Corresponding Sample Val: " << dataM2DAct[site][pin_index][sampleOffset3+loopOffset2]
                          << std::endl;
                //csvfile << dataM2DAct[site][pin_index][sampleOffset1+loopOffset1] << "," << dataM2DAct[site][pin_index][loopOffset2] << std::endl;
              }
            }
          }
        }
      }
    }
    BREAKPOINT("AfterTest", "UTP after UTP Enable test", 1);
  }

  // Disconnect
  VERBOSE(DisconnectTrigger (destinationPins, DSP_TRIGGER_START));
  VERBOSE(SYS.DisconnectSyncRef(sourcePin));

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, destinationPins, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test Trigger Delays with Ramps
//------------------------------------------------------------------------------
TEST(TriggerDelaysRamps)
{
  PrintTestName();

  //--------------------------------------------------------------------------
  // Test constants and variables
  StringS waveNameS("TriggerDelaysRamps");

  StringS syncTableName("SyncTableNotShared");
  StringS syncRefName  ("SyncRowNotSharedAPins"); // Dig_OddA+Dig_EvenA

  PinML sourcePin    = "SysTrigOutNotSharedA";
  PinML destPinEvenA = "Dig_EvenA"; //  Dig_OddA will use CPU (immediate) start

  PinML bothPins  = "Dig_OddA+Dig_EvenA";
  int numBothPins(bothPins.GetNumPins()); // 2 pins

  BoolM1D timedOutFalse(numBothPins, false);
  BoolM1D actWaitValM1D(numBothPins, false);

  const unsigned utpAverages(1);
  const unsigned loopCount(1);
  const unsigned readRawOffset(0);
  const unsigned simOffset(0);

  double evenChanOffset(0.0);
  double oddChanOffset (0.0);

  const unsigned SAMPLES_PER_CLK(8); // Hard coded in SailboatRampGenerator

  const bool isComplex(false);
  UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);

  utl_IPinML iPins = UTL_GetInternalPinML(bothPins);
  Core::Resource rsrc(iPins.GetInternalTesterBusResourceId());
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::HWContext::ResourcePusher push(hwc, rsrc);

  // Test the trigger delay limits and intermediate values
  double delayTolerance(10e-9); // Tolerance for the Sailboat Ramp generator
  std::vector<double> triggerDelays = { -10.0e-6, -1.0e-7, 0.0, 1.0e-7, 2.0e-6, 7.0e-6, 1.0e-3, 10.0e-3 };

  //--------------------------------------------------------------------------
  struct TriggerDelayRampTestStruct
  {
  public:
    // Control values
    unsigned decimation;
    double converterRate;

    // Constant values
    double rampV;
    unsigned samplesPerRamp;

    // Computed values
    double sampleRate;
    double utpPeriodSec;
    double rampPeriodSec;

    TriggerDelayRampTestStruct(unsigned decimation, double converterRate) :
      decimation(decimation), converterRate(converterRate)
    {
      samplesPerRamp = (isSimMode ? (1 << 14) : (1 << 16)); // sim: 16384, SailboatRampGenerator SAMPLES_PER_CLK=8 INCREMENT=1: 65536
      sampleRate = converterRate/decimation;

      wdspGetClkSubsystemInfoStatus status;
      Clk_Subsystem_Info csi;
      status = GetClkSubsystemInfo(wdspCaptureType::wdsp_real, converterRate, decimation, csi);
      if(status != wdspGetClkSubsystemInfoStatus::Success) {
        std::ostringstream stm;
        stm << "GetClkSubsystemInfo returned " << status;
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, stm.str().c_str());
      }

      utpPeriodSec = samplesPerRamp/sampleRate;
      rampPeriodSec = (isSimMode ? (samplesPerRamp/sampleRate) : (csi.hmc.fpgaClkDiv/converterRate)*(samplesPerRamp/SAMPLES_PER_CLK));

      double minV((short)0x8000*SEG1::SAIL::DIG_MEMDAT_VAL_LSB);
      double maxV((short)0x7FFF*SEG1::SAIL::DIG_MEMDAT_VAL_LSB);
      rampV = maxV-minV;
    }

    double ConvertVoltageToTime(double V)
    {
      return V*rampPeriodSec/rampV;
    }
  };

  std::vector<TriggerDelayRampTestStruct> triggerDelayRampTests = {
    {  1, 1.9e9 },
    {  2, 1.9e9 },
    {  3, 1.9e9 },
    {  4, 2.5e9 },
    {  4, 1.9e9 },
    {  6, 1.9e9 },
    {  8, 1.9e9 },
    { 10, 1.9e9 },
    { 12, 1.9e9 },
    { 16, 2.5e9 },
    { 16, 1.9e9 }
  };

  // ---------------------------------------------------------------------------
  // Test execution
  // ---------------------------------------------------------------------------

  // ---------------------------------------------------------------------------
  // Test Initialization
  UnitTestSetupObjects syncTableNotShared(syncTableName);
  VERBOSE_CHECK(syncTableNotShared.Valid());

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, bothPins, 1));

  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  // ---------------------------------------------------------------------------
  // Enable UTP Sync for the duration of the test
  const bool utpEnable(true);
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, bothPins, BoolM1D(numBothPins, utpEnable)));

  // If UTP is enabled need to account for 1 more utp sync in the timeout time.
  // Worse case is we just missed the sync and need to wait until the next UTP period.
  const unsigned utpOverhead(utpEnable ? 1 : 0);

  //--------------------------------------------------------------------------
  // Use a -1 to 1 ramp as the stimulus for the duration of the test
  SailboatRampGenerator sailboatRampGenerator(hwc); // ctor starts it, dtor stops it

  //--------------------------------------------------------------------------
  // Walk through the triggerDelayRampTests
  for(auto triggerDelayRampTest : triggerDelayRampTests) {

    // Get test parameters
    unsigned decimation    (triggerDelayRampTest.decimation);
    double   converterRate (triggerDelayRampTest.converterRate);
    double   sampleRate    (triggerDelayRampTest.sampleRate);
    double   rampPeriodSec (triggerDelayRampTest.rampPeriodSec);
    double   utpPeriodSec  (triggerDelayRampTest.utpPeriodSec);
    unsigned samplesPerRamp(triggerDelayRampTest.samplesPerRamp);

    unsigned captureSize(ComputeCaptureSize(isComplex, utpAverages*loopCount*samplesPerRamp)); // 1*1*65536 = 65536

    //--------------------------------------------------------------------------
    // Create real Waveform
    DefineWaveform defineWaveform (waveNameS, bothPins, captureSize,
                                   FloatM(converterRate), FloatM(decimation),
                                   UnsignedM(utpAverages), UnsignedM(loopCount), complexOrReal);

    UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

    //------------------------------------------------------------------------
    // Select and Prepare
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, bothPins, StringM1D(numBothPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, bothPins, 2));

    //--------------------------------------------------------------------------
    // Connect triggers
    VERBOSE(SYS.ConnectSyncRef(sourcePin,    syncRefName, SYNC_REF_SOURCE_CPU));
    VERBOSE(ConnectTrigger    (destPinEvenA, syncRefName)); //  Dig_OddA will use CPU (immediate) start

    //--------------------------------------------------------------------------
    // Determine the voltage of the first captured sample with trigger delay = 0
    // This will be used as the base voltage that will always be captured
    // at the beginning of any UTP period of any ramp period.
    //--------------------------------------------------------------------------

    //--------------------------------------------------------------------------
    // Set timeout for a capture with no trigger delays

    double expectedCaptureTime = GetCaptureTime(isComplex, utpAverages+utpOverhead, captureSize, sampleRate);
    //expectedCaptureTime += std::abs(triggerDelay);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(1.25*expectedCaptureTime))); // 25% greater than expected capture time

    //------------------------------------------------------------------------
    // Set the trigger delay to zero for all sites and all pins
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_DELAY, bothPins, FloatM1D(numBothPins, 0.0)));

    //--------------------------------------------------------------------------
    // Call Start to arm the capture for Dig_EvenA and arm and start the capture for Dig_OddA
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, bothPins, 1));

    //------------------------------------------------------------------------
    // Send one trigger to start the capture for Dig_EvenA
    VERBOSE(SYS.GenerateTrigger(sourcePin));

    //------------------------------------------------------------------------
    // Even though the 2 channels started at different times the first captured
    // sample should be at the same voltage per channel since UTP is enabled.
    //------------------------------------------------------------------------

    //------------------------------------------------------------------------
    // Wait for capture to complete
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, bothPins, actWaitValM1D));
    VERBOSE_CHECK(checkEqual(bothPins, timedOutFalse, actWaitValM1D)); // should not timeout
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, bothPins, UTL_GENERIC_STRUCT()));

    //------------------------------------------------------------------------
    // Load simulated data in sim mode
    if(isSimMode) {
      bool syncAllSites(true);
      evenChanOffset = 0.0;
      oddChanOffset  = 0.0;
      LoadCaptureMemory loadCaptureMemory(captureSize, simOffset, syncAllSites, evenChanOffset, oddChanOffset, decimation);
    }

    //------------------------------------------------------------------------
    // Read capture and get the first sample voltages as base voltages for zero trigger delay
    FloatM1D baseFirstSampleVoltageM1D(numBothPins, -999.0);
    FloatM2D dataM2DAct(numBothPins, captureSize, -999.0);

    for (int pin_index(0); pin_index < numBothPins; ++pin_index) {
      VERBOSE(ReadRaw(bothPins[pin_index], waveform, UnsignedM(readRawOffset), captureSize, dataM2DAct, pin_index));
      for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
        SITE site(sItr.GetValue());
        double firstSampleVoltage = dataM2DAct[site][pin_index][0];
        baseFirstSampleVoltageM1D[site][pin_index] = firstSampleVoltage;
        if ( isDebug() )
          std::cout << "baseFirstSampleVoltageM1D[site=" << site << "][pin_index=" << pin_index << "]="
                    << baseFirstSampleVoltageM1D[site][pin_index] << std::endl;
      }
      BREAKPOINT("AfterTest", "ReadRaw for baseFirstSampleVoltageM1D", 1);
    }

    //------------------------------------------------------------------------
    // Walk through the triggerDelays
    for(auto triggerDelay : triggerDelays) {

      //--------------------------------------------------------------------------
      // Set timeout including any positive trigger delay
      double timeOut(1.25*(expectedCaptureTime + std::abs(triggerDelay))); // 25% greater than expected capture time
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(timeOut)));

      //------------------------------------------------------------------------
      // Number of ramps per trigger delay
      // Note: accuracy was similar for making this an int or double
      int rampsPerTriggerDelay = static_cast<int>(std::abs(triggerDelay/rampPeriodSec));

      //------------------------------------------------------------------------
      // Init to no trigger delay for all sites and all pins
      FloatM1D triggerDelayM1D(numBothPins, 0.0);

      //------------------------------------------------------------------------
      // Set the 2nd pin (index 1) to the trigger delay to be tested
      for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
        SITE site(sItr.GetValue());
        triggerDelayM1D[site][1] = triggerDelay;
      }

      //------------------------------------------------------------------------
      // Set the trigger delay
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_DELAY, bothPins, triggerDelayM1D));

      //--------------------------------------------------------------------------
      // Call Start to arm the capture for Dig_EvenA and arm and start the capture for Dig_OddA
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, bothPins, 1));

      //------------------------------------------------------------------------
      // Send one trigger to start the capture for Dig_EvenA
      VERBOSE(SYS.GenerateTrigger(sourcePin));

      //------------------------------------------------------------------------
      // Wait for capture to complete
      VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, bothPins, actWaitValM1D));
      VERBOSE_CHECK(checkEqual(bothPins, timedOutFalse, actWaitValM1D)); // should not timeout
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, bothPins, UTL_GENERIC_STRUCT()));

      //------------------------------------------------------------------------
      // Load simulated data in sim mode
      if(isSimMode) {
        evenChanOffset = triggerDelay*sampleRate;
        oddChanOffset  = 0.0;
        bool syncAllSites(true);
        LoadCaptureMemory loadCaptureMemory(captureSize, simOffset, syncAllSites, evenChanOffset, oddChanOffset, decimation);
      }

      //------------------------------------------------------------------------
      // Read capture and get the first sample voltages
      FloatM1D testFirstSampleVoltageM1D(numBothPins, -999.0);
      FloatM2D dataM2DAct(numBothPins, captureSize, -999.0);

      for (int pin_index(0); pin_index < numBothPins; ++pin_index) {
        VERBOSE(ReadRaw(bothPins[pin_index], waveform, UnsignedM(readRawOffset), captureSize, dataM2DAct, pin_index));
        for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
          SITE site(sItr.GetValue());
          double firstSampleVoltage = dataM2DAct[site][pin_index][0];
          testFirstSampleVoltageM1D[site][pin_index] = firstSampleVoltage;
          if ( isDebug() )
            std::cout << "testFirstSampleVoltageM1D[site=" << site << "][pin_index=" << pin_index << "]="
                      << testFirstSampleVoltageM1D[site][pin_index] << std::endl;
          BREAKPOINT("AfterTest", "ReadRaw for testFirstSampleVoltageM1D", 1);
        }
      }

      // Find the voltage difference between base and test captures
      for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
        SITE site(sItr.GetValue());
        for (int idx(0); idx < baseFirstSampleVoltageM1D.GetSize(1); ++idx) {

          double expDeltaTime(0.0);
          if(idx == 1)
            expDeltaTime = triggerDelay;

          double baseVoltage = baseFirstSampleVoltageM1D[site][idx];
          double testVoltage = testFirstSampleVoltageM1D[site][idx];

          double baseTime = triggerDelayRampTest.ConvertVoltageToTime(baseVoltage);
          double testTime = triggerDelayRampTest.ConvertVoltageToTime(testVoltage);

          double deltaTime(999.999);
          double error(999.999);
          int kSmallest(999);

          // Adjust deltaTime to be in the correct ramp period
          for(int k(-rampsPerTriggerDelay-3); k <= (rampsPerTriggerDelay+3); ++k) {
            double kDeltaTime(testTime - baseTime + k*rampPeriodSec); // assumes that times are not correctly ordered
            double kError(kDeltaTime-expDeltaTime);
            if(std::abs(kError) < std::abs(error)) {
              error = kError;
              deltaTime = kDeltaTime;
              kSmallest = k;
            }
          }

          if(!isSimMode)
            VERBOSE(CHECK_CLOSE(expDeltaTime, deltaTime, delayTolerance));

          if (enableVerbose) {
            std::cout << " site " << site
                      << " idx " << idx
                      << " decimation " << decimation
                      << " converterRate " << converterRate
                      << " sampleRate " << sampleRate
                      << std::endl
                      << " triggerDelay " << triggerDelay
                      << " rampPeriodSec " << rampPeriodSec
                      << " rampsPerTriggerDelay " << rampsPerTriggerDelay
                      << " utpPeriodSec " << utpPeriodSec
                      << std::endl
                      << " evenChanOffset " << evenChanOffset
                      << " samplesPerRamp " << samplesPerRamp
                      << " captureSize " << captureSize
                      << " expectedCaptureTime " << expectedCaptureTime
                      << std::endl
                      << " baseVoltage " << baseVoltage
                      << " testVoltage " << testVoltage
                      << " baseTime " << baseTime
                      << " testTime " << testTime
                      << std::endl
                      << " expDeltaTime " << expDeltaTime
                      << " deltaTime " << deltaTime
                      << " kSmallest " << kSmallest
                      << " error " << (deltaTime - expDeltaTime)
                      << std::endl;
          }
          BREAKPOINT("AfterTest", "Find the difference between base and test captures", 1);
        }
      }
    }
  }

  // Disconnect
  VERBOSE(DisconnectTrigger (bothPins, DSP_TRIGGER_START));
  VERBOSE(SYS.DisconnectSyncRef(sourcePin));

  // Cleanup
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, bothPins, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test Trigger Delays with sine waves
//------------------------------------------------------------------------------
TEST(TriggerDelaysSineWaves)
{
  PrintTestName();

  //--------------------------------------------------------------------------
  // Test constants and variables
  StringS waveNameS("TriggerDelaysSineWaves");

  StringS syncTableName("SyncTableNotShared");
  StringS syncRefName  ("SyncRowNotSharedAPins"); // Dig_OddA+Dig_EvenA

  PinML sourcePin    = "SysTrigOutNotSharedA";
  PinML destPinEvenA = "Dig_EvenA"; //  Dig_OddA will use CPU (immediate) start

  PinML bothPins = "Dig_OddA+Dig_EvenA";
  int numBothPins(bothPins.GetNumPins()); // 2 pins

  BoolM1D timedOutFalse(numBothPins, false);
  BoolM1D actWaitValM1D(numBothPins, false);

  const unsigned utpAverages(1);
  const unsigned loopCount(1);
  const unsigned readRawOffset(0);

  const bool isComplex(true);
  const UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);

  utl_IPinML iPins = UTL_GetInternalPinML(bothPins);
  Core::Resource rsrc(iPins.GetInternalTesterBusResourceId());
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::HWContext::ResourcePusher push(hwc, rsrc);

  double internalTestFreq(100e6);
  double delayTolerancePercent(0.25);
  double ampMin(0.200);
  std::vector<double> triggerDelays = { -10.0e-6, -1.0e-7, 0.0, 1.0e-7, 2.0e-6, 7.0e-6, 1.0e-3, 10.0e-3 };

  struct TriggerDelaySineTestStruct
  {
  public:
    // Control values
    unsigned fpgaDec;
    unsigned adcDec;

    // Constant values
    unsigned samplesPerPeriod;
    double converterRate;

    // Computed values
    unsigned decimation; // fpgaDec*adcDec
    double sampleRate;
    double waveformFreq; // designed to capture one sine period over samplesPerPeriod samples
    double wavePeriodSec;

    TriggerDelaySineTestStruct(unsigned fpgaDec, unsigned adcDec) :
      fpgaDec(fpgaDec), adcDec(adcDec),
      samplesPerPeriod(16384), converterRate(1.9e9)
    {
      decimation = fpgaDec*adcDec;
      sampleRate = converterRate/decimation;
      waveformFreq = sampleRate/samplesPerPeriod;
      wavePeriodSec = 1.0/waveformFreq;
    }
  };

  std::vector<TriggerDelaySineTestStruct> triggerDelayTests = {
    {   1, 16 },
    {   2, 16 },
    {   4, 16 },
    {   8, 16 },
    {  16, 16 },
    {  32, 16 },
    {  64, 16 },
    { 128, 16 },
    { 256, 16 },
    { 512, 16 }
  };

  // ---------------------------------------------------------------------------
  // Test execution
  // ---------------------------------------------------------------------------

  // ---------------------------------------------------------------------------
  // Test Initialization
  UnitTestSetupObjects syncTableNotShared(syncTableName);
  VERBOSE_CHECK(syncTableNotShared.Valid());

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, bothPins, 1));

  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  // ---------------------------------------------------------------------------
  // Enable UTP Sync for the duration of the test
  const bool utpEnable(true);
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, bothPins, BoolM1D(numBothPins, utpEnable)));

  // If UTP is enabled need to account for 1 more utp sync in the timeout time.
  // Worse case is we just missed the sync and need to wait until the next UTP period.
  const unsigned utpOverhead(utpEnable ? 1 : 0);

  //----------------------------------------------------------------------------
  // Connect 100MHz internal test waveform for the duration of the test
  InternalTestWaveform internalTestWaveform(hwc, rsrc); // ctor starts it, dtor stops it

  //----------------------------------------------------------------------------
  // Walk through the trigger delay tests
  for(auto test : triggerDelayTests) {

    unsigned fpgaDec         (test.fpgaDec);
    unsigned adcDec          (test.adcDec);
    unsigned decimation      (test.decimation);
    double converterRate     (test.converterRate);
    double sampleRate        (test.sampleRate);
    double waveformFreq      (test.waveformFreq);
    double wavePeriodSec     (test.wavePeriodSec);
    unsigned samplesPerPeriod(test.samplesPerPeriod);

    const double ncoFreq(internalTestFreq - waveformFreq);
    const unsigned captureSize(ComputeCaptureSize(isComplex, utpAverages*loopCount*samplesPerPeriod)); // capture 1 sine wave period
    const double expectedCaptureTime(GetCaptureTime(isComplex, utpAverages+utpOverhead, captureSize, sampleRate));

    //--------------------------------------------------------------------------
    // Walk through the trigger delays
    for(auto triggerDelay : triggerDelays) {

      //--------------------------------------------------------------------------
      // Determine the phase angles with trigger delay = 0
      // This will used as the base phase angle that will always be captured
      // at the beginning of any UTP period of any sine wave period.
      //--------------------------------------------------------------------------

      //------------------------------------------------------------------------
      // Set the trigger delay to zero for all sites and all pins
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_DELAY, bothPins, FloatM1D(numBothPins, 0.0)));

      //--------------------------------------------------------------------------
      // Set timeout including any positive trigger delay
      double timeOut(1.25*(expectedCaptureTime + std::abs(triggerDelay))); // 25% greater than expected capture time
      if ( isDebug() )
        std::cout << "Decimation[" << decimation << "] TriggerDelay[" << triggerDelay << "] ExpectedCaptureTime["
                  << expectedCaptureTime << "] TimeOut[" << timeOut << "]" << std::endl;
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(timeOut)));

      //------------------------------------------------------------------------
      // Compute, program and connect NCO
      FloatM1D Carrier(numBothPins, ncoFreq);
      FloatM1D IF     (numBothPins, 0.0);
      UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, bothPins, downConversionStruct));

      //--------------------------------------------------------------------------
      // Create complex Waveform
      DefineWaveform defineWaveform (waveNameS, bothPins, captureSize,
                                     FloatM(converterRate), FloatM(decimation),
                                     UnsignedM(utpAverages), UnsignedM(loopCount), complexOrReal);

      UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

      //------------------------------------------------------------------------
      // Select and Prepare
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, bothPins, StringM1D(numBothPins, waveNameS)));
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, bothPins, 2));

      //--------------------------------------------------------------------------
      // Connect triggers
      VERBOSE(SYS.ConnectSyncRef(sourcePin,    syncRefName, SYNC_REF_SOURCE_CPU));
      VERBOSE(ConnectTrigger    (destPinEvenA, syncRefName)); //  Dig_OddA will use CPU (immediate) start

      //--------------------------------------------------------------------------
      // Call Start to arm the capture for Dig_EvenA and arm and start the capture for Dig_OddA
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, bothPins, 1));

      //------------------------------------------------------------------------
      // Send one trigger to start the capture for Dig_EvenA
      VERBOSE(SYS.GenerateTrigger(sourcePin));

      //------------------------------------------------------------------------
      // Even though the 2 channels started at different times the first captured
      // waveform should be at the same phase angle per channel since UTP is enabled.
      //------------------------------------------------------------------------

      //------------------------------------------------------------------------
      // Wait for capture to complete
      VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, bothPins, actWaitValM1D));
      VERBOSE_CHECK(checkEqual(bothPins, timedOutFalse, actWaitValM1D)); // should not timeout
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, bothPins, UTL_GENERIC_STRUCT()));

      //------------------------------------------------------------------------
      // Load simulated data in sim mode with no trigger delay
      if(isSimMode) {
        // LoadCaptureMemoryComplex is hard-coded to use allDigPins
        int numAllPins(allDigPins.GetNumPins());
        bool posFreq(true);
        double evenChannelPhaseAngleRad(0.0);
        FloatM1D freqM1D (numAllPins, (waveformFreq));
        FloatM1D scaleM1D(numAllPins, 0.3);
        LoadCaptureMemoryComplex loadCaptureMemoryComplex(captureSize, decimation, converterRate, freqM1D, scaleM1D, posFreq, evenChannelPhaseAngleRad);
      }

      //------------------------------------------------------------------------
      // Read capture and get the first phase angles as base phase angles for zero trigger delay
      FloatM2D dataM2DAct(numBothPins, 2*captureSize, -999.0);
      FloatM1D basePhaseAnglesRadM1D(numBothPins, -999.0);

      for (int pin_index(0); pin_index < numBothPins; ++pin_index) {
        VERBOSE(ReadRaw(bothPins[pin_index], waveform, UnsignedM(readRawOffset), 2*captureSize, dataM2DAct, pin_index));
        for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
          SITE site(sItr.GetValue());
          FloatM1D realArrayM1D = GetRealArrayFromComplexCapture(dataM2DAct[pin_index]);
          FloatM1D results = MATH.BestFitSine(realArrayM1D, FloatM(waveformFreq), FloatM(sampleRate), UnsignedM(realArrayM1D.GetSize()));
          double ampMeas(results[site][0]);
          VERBOSE(CHECK(ampMeas > ampMin));
          if(!(ampMeas > ampMin)) {
            std::ostringstream filename;
            filename << "/tmp/TriggerDelays_BadBaseAmp_"
                     << CpuTickTime::readCpuClockCount()
                     << "ampMeas_" << ampMeas
                     << ".csv";
            std::cout << "Dumping " << filename.str() << std::endl;
            DumpCapture(realArrayM1D, filename.str().c_str());
            BREAKPOINT("AfterBadAmp", "", 1);
          }

          double phaseSeconds(results[site][1]/(2*M_PI*waveformFreq));
          basePhaseAnglesRadM1D[site][pin_index] = results[site][1];

          if (enableVerbose) {
            std::cout << " site = " << site << std::endl;
            std::cout << " pin " << pin_index << " Waveform amplitude        = " << results[site][0] << std::endl;
            std::cout << " pin " << pin_index << " Waveform phase in radians = " << results[site][1] << std::endl;
            std::cout << " pin " << pin_index << " Waveform phase in seconds = " << phaseSeconds << std::endl;
            std::cout << " pin " << pin_index << " Waveform DC offset        = " << results[site][2] << std::endl;
            std::cout << "basePhaseAnglesRadM1D[site=" << site << "][pin_index=" << pin_index << "]="
                      <<  basePhaseAnglesRadM1D[site][pin_index] << std::endl;
          }
        }
        BREAKPOINT("AfterTest", "ReadRaw for basePhaseAnglesRadM1D", 1);
      }

      //--------------------------------------------------------------------------
      // Determine the phase angles with the trigger delay to be tested on even channel
      // This will used as the test phase angle that will always be captured
      // at the beginning of any UTP period of any sine wave period.
      //--------------------------------------------------------------------------

      //------------------------------------------------------------------------
      // Init to no trigger delay for all sites and all pins
      FloatM1D triggerDelayM1D(numBothPins, 0.0);

      //------------------------------------------------------------------------
      // Set the 2nd pin (index 1) to the trigger delay to be tested
      for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
        SITE site(sItr.GetValue());
        triggerDelayM1D[site][1] = triggerDelay;
      }

      //------------------------------------------------------------------------
      // Set the trigger delay
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_DELAY, bothPins, triggerDelayM1D));

      //--------------------------------------------------------------------------
      // Call Start to arm the capture for Dig_EvenA and arm and start the capture for Dig_OddA
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, bothPins, 1));

      //------------------------------------------------------------------------
      // Send one trigger to start the capture for Dig_EvenA
      VERBOSE(SYS.GenerateTrigger(sourcePin));

      //------------------------------------------------------------------------
      // Wait for capture to complete
      VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, bothPins, actWaitValM1D));
      VERBOSE_CHECK(checkEqual(bothPins, timedOutFalse, actWaitValM1D)); // should not timeout
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, bothPins, UTL_GENERIC_STRUCT()));

      //------------------------------------------------------------------------
      // Load simulated data with the 2nd pin trigger delay
      if(isSimMode) {
        // LoadCaptureMemoryComplex is hard-coded to use allDigPins
        int numAllPins(allDigPins.GetNumPins());
        bool posFreq(true);
        double evenChannelPhaseAngleRad(triggerDelay*2*M_PI*waveformFreq);
        FloatM1D freqM1D (numAllPins, (waveformFreq));
        FloatM1D scaleM1D(numAllPins, 0.3);
        LoadCaptureMemoryComplex loadCaptureMemoryComplex(captureSize, decimation, converterRate, freqM1D, scaleM1D, posFreq, evenChannelPhaseAngleRad);
      }

      //------------------------------------------------------------------------
      // Read capture and get the phase angles for the programmed trigger delays
      FloatM1D testPhaseAnglesRadM1D(numBothPins, -999.0);

      for (int pin_index(0); pin_index < numBothPins; ++pin_index) {
        VERBOSE(ReadRaw(bothPins[pin_index], waveform, UnsignedM(2*readRawOffset), 2*captureSize, dataM2DAct, pin_index));
        for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
          SITE site(sItr.GetValue());
          FloatM1D realArrayM1D = GetRealArrayFromComplexCapture(dataM2DAct[pin_index]);
          FloatM1D results = MATH.BestFitSine(realArrayM1D, FloatM(waveformFreq), FloatM(sampleRate), UnsignedM(realArrayM1D.GetSize()));
          double ampMeas(results[site][0]);
          VERBOSE(CHECK(ampMeas > ampMin));
          if(!(ampMeas > ampMin)) {
            std::ostringstream filename;
            filename << "/tmp/TriggerDelays_BadTestAmp_"
                     << CpuTickTime::readCpuClockCount()
                     << "ampMeas_" << ampMeas
                     << ".csv";
            std::cout << "Dumping " << filename.str() << std::endl;
            DumpCapture(realArrayM1D, filename.str().c_str());
            BREAKPOINT("AfterBadAmp", "", 1);
          }

          double phaseSeconds(results[site][1]/(2*M_PI*waveformFreq));
          testPhaseAnglesRadM1D[site][pin_index] = results[site][1];

          if (enableVerbose) {
            std::cout << " site = " << site << std::endl;
            std::cout << " pin " << pin_index << " Waveform amplitude        = " << results[site][0] << std::endl;
            std::cout << " pin " << pin_index << " Waveform phase in radians = " << results[site][1] << std::endl;
            std::cout << " pin " << pin_index << " Waveform phase in seconds = " << phaseSeconds << std::endl;
            std::cout << " pin " << pin_index << " Waveform DC offset        = " << results[site][2] << std::endl;
            std::cout << "testPhaseAnglesRadM1D[site=" << site << "][pin_index=" << pin_index << "]="
                      <<  testPhaseAnglesRadM1D[site][pin_index] << std::endl;
          }
        }
        BREAKPOINT("AfterTest", "ReadRaw for testPhaseAnglesRadM1D", 1);
      }

      //------------------------------------------------------------------------
      // Find the phase angle difference between base and test captures
      for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
        SITE site(sItr.GetValue());
        for (int idx(0); idx < basePhaseAnglesRadM1D.GetSize(1); ++idx) {

          double expDeltaTime(0.0);
          if(idx == 1)
            expDeltaTime = triggerDelay;

          int cyclesPerTriggerDelay = static_cast<int>(expDeltaTime/wavePeriodSec);
          double cyclesPerTriggerDelayFloat          = expDeltaTime/wavePeriodSec;
          double fractionOfUtpPeriod = cyclesPerTriggerDelayFloat - cyclesPerTriggerDelay;
          double fractionOfUtpPeriodRadians = fractionOfUtpPeriod*2*M_PI;

          double basePhaseAngle = basePhaseAnglesRadM1D[site][idx];
          double testPhaseAngle = testPhaseAnglesRadM1D[site][idx];
          double measuredPhaseOffsetRadians = testPhaseAngle - basePhaseAngle;
          double errorRadians = measuredPhaseOffsetRadians - fractionOfUtpPeriodRadians;

          // Find the cycle with the smallest error
          if(fabs(errorRadians - 2*M_PI) < fabs(errorRadians))
            errorRadians = errorRadians - 2*M_PI;
          if(fabs(errorRadians + 2*M_PI) < fabs(errorRadians))
            errorRadians = errorRadians + 2*M_PI;

          double errorPercentOfWaveformPeriod = 100.0*errorRadians/(2*M_PI);
          VERBOSE(CHECK_CLOSE(0.0, errorPercentOfWaveformPeriod, delayTolerancePercent));

          if (enableVerbose) {
            int errorSamples = (errorRadians/(2*M_PI))*samplesPerPeriod;
            std::cout << " site " << site
                      << " idx " << idx
                      << " fpgaDec " << fpgaDec
                      << " adcDec " << adcDec
                      << " decimation " << decimation
                      << " converterRate " << converterRate
                      << " sampleRate " << sampleRate
                      << " ncoFreq " << ncoFreq
                      << std::endl
                      << " wavePeriodSec " << wavePeriodSec
                      << " waveformFreq " << waveformFreq
                      << " expectedCaptureTime " << expectedCaptureTime
                      << " samplesPerPeriod " << samplesPerPeriod
                      << " captureSize " << captureSize
                      << " expDeltaTime " << expDeltaTime
                      << " triggerDelay " << triggerDelay
                      << std::endl
                      << " cyclesPerTriggerDelay " << cyclesPerTriggerDelay
                      << " cyclesPerTriggerDelayFloat " << cyclesPerTriggerDelayFloat
                      << " fractionOfUtpPeriod " << fractionOfUtpPeriod
                      << " fractionOfUtpPeriodRadians " << fractionOfUtpPeriodRadians
                      << std::endl
                      << " basePhaseAngle " << basePhaseAngle
                      << " testPhaseAngle " << testPhaseAngle
                      << " measuredPhaseOffsetRadians " << measuredPhaseOffsetRadians
                      << " errorRadians " << errorRadians
                      << " errorPercentOfWaveformPeriod " << errorPercentOfWaveformPeriod
                      << " errorSamples " << errorSamples 
                      << std::endl;
          }

          BREAKPOINT("AfterTest", "Find the difference between base and test captures", 1);
        }
      }

      //--------------------------------------------------------------------------
      // Disconnect
      VERBOSE(DisconnectTrigger (destPinEvenA, DSP_TRIGGER_START));
      VERBOSE(SYS.DisconnectSyncRef(sourcePin));
    }
  }

  //--------------------------------------------------------------------------
  // Cleanup
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, bothPins, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Power Measurements started by CPU-Immediate and Syncbus Triggers
// - Test both A and B inputs to cover SPR181477
//------------------------------------------------------------------------------
TEST(PowerMeasurements)
{
  PrintTestName();

  std::vector<PowerMeasurementStruct> powerMeasurementStruct = {
    // AdcDecimation   FpgaDecimation  PowerDecimation
    // -------------   --------------  ---------------
    {             1,                0,               0 },
    {            10,                0,               0 },
    {            10,                1,               0 },
    {            10,                7,               0 },
    {            10,                8,               0 },
    {            10,                9,               0 },
  };

//#define PM_ENABLE_TRIGGER_DELAY_WORKAROUND

#ifdef PM_ENABLE_TRIGGER_DELAY_WORKAROUND
  // Values from the Sailboat FPGA FS
  std::vector<double> xseg_utp_sync_delay = {
    // indexed by number of FpgaDecimation stages
            275e-9,         //     0
           0.65e-6,         //     1
           1.30e-6,         //     2
           2.69e-6,         //     3
           5.38e-6,         //     4
           8.75e-6,         //     5
          17.50e-6,         //     6
          35.00e-6,         //     7
          70.00e-6,         //     8
         140.00e-6,         //     9
  };
#endif

  //--------------------------------------------------------------------------
  // Test constants and variables

  StringS syncTableName("SyncTableNotShared");
  const unsigned loopCount(1);
  const unsigned utpAverages(1);
  const unsigned offset(0);
  UnsignedM offsetM(offset);

  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  //--------------------------------------------------------------------------
  // Test Initialization
  UnitTestSetupObjects syncTableNotShared(syncTableName);
  VERBOSE_CHECK(syncTableNotShared.Valid());

  for ( int destPinSelect(0); destPinSelect < 2; ++destPinSelect ) {
    StringS syncRefName  ((0 == destPinSelect) ? "SyncRowNotSharedAPins" : "SyncRowNotSharedBPins");

    PinML destinationPins = (0 == destPinSelect) ? "Dig_OddA + Dig_EvenA" : "Dig_OddB + Dig_EvenB";
    int numDestPins(destinationPins.GetNumPins()); // 2 pins
    PinML sourcePin       = (0 == destPinSelect) ? "SysTrigOutNotSharedA" : "SysTrigOutNotSharedB";

    if ( enableVerbose ) {
      if ( 0 != destPinSelect ) std::cout << std::endl;
      std::cout << "=> Testing: " << syncRefName  << " with pins: " << destinationPins << "\n" << std::endl;
    }

    const BoolM1D timedOutFalse(numDestPins, false);
    BoolM1D actWaitValM1D(numDestPins, false);

    utl_IPinML iPins = UTL_GetInternalPinML(destinationPins);
    Core::Resource wdspRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::HWContext::ResourcePusher push(hwc, wdspRsrc);
    Core::Register &reg(hwc.getRegister());

    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, destinationPins, 1));

    {
      subTestHeader("Power Measurement Triggered by Syncbus");
      //--------------------------------------------------------------------------
      // Connect syncbus triggers
      VERBOSE(SYS.ConnectSyncRef(sourcePin,syncRefName,SYNC_REF_SOURCE_CPU));
      VERBOSE(ConnectTrigger(destinationPins, syncRefName));

      //--------------------------------------------------------------------------
      // Subtest constants
      const bool isComplex(false);
      UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);

      const unsigned samplesToCapture(ComputeCaptureSize(isComplex, 0x10000)); // 64k Samples
      const unsigned captureSize(samplesToCapture*utpAverages*loopCount);

      // DefineWaveform
      StringS waveNameS("PowerMeasurementSyncbusTriggerStartTest");
      double converterRate(1.9e9);
      FloatM converterRateM(converterRate); // will be changed per test iteration
      UnsignedM utpAveragesM(utpAverages);
      UnsignedM loopCountM(loopCount);

      // Execute the tests
      for(auto test : powerMeasurementStruct) {

        if ( isDebug() ) {
          std::cout << std::endl;
          std::cout << "Adc Dec: " << test.AdcDecimation
                    << " Fpga Dec: " << test.FpgaDecimation
                    << " Pwr Dec: " << test.PowerDecimation
                    << std::endl;
        }

        unsigned decimation(test.AdcDecimation * (1 << test.FpgaDecimation));
        UnsignedM decimationRatioM(decimation);

        DefineWaveform defineWaveform (waveNameS, destinationPins, captureSize, converterRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal); // If decimation is not UTL_VOID, sampleRate is really Converter Rate
        UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

        // Load Patgen memory
        unsigned numOfSamplesPerPeriod(128);
        unsigned numOfPeriods(1);
        double minAmplitude(-1);
        double maxAmplitude(1);
        double periodSize(numOfSamplesPerPeriod*(isComplex ? 2.0 : 1.0));
        UnsignedM1D adcDec(numDestPins, test.AdcDecimation);
        FloatM2D inputDataM2D(numDestPins, periodSize);

        //--------------------------------------------------------------------------
        // Generate the ramp waveform data and load to the Patgen
        GenerateRampData(destinationPins, numOfSamplesPerPeriod, numOfPeriods, minAmplitude, maxAmplitude, isComplex, inputDataM2D);
        LoadPatgenMemory loadPatgenMemory(destinationPins, inputDataM2D, adcDec, isComplex);

        //--------------------------------------------------------------------------
        // Enable Patgen or Fpga Ramp for larger decimations
        if (test.FpgaDecimation < 2)
          VERBOSE_CHECK_EQUAL(true, EnablePatternGenerator(hwc, 1));
        else {
          // Cannot use SailboatRampGenerator class the way it is
          // currently implemented in this scenario. Since the class is called in a
          // conditional statement, it will go out of scope at the end of the
          // else statement and will call the dtor to disable the Ramp almost
          // immediately
          for (Core::SegmentRsrcIter segItr(wdspRsrc); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);

            // SAMPLES_PER_CLK
            // Number of consecutive-in-time ramp samples each period of the datapath clock
            // This field is ignored and will always generate 8 samples per clock
            unsigned SAMPLES_PER_CLK(0x8 << DIG_TEST_RAMP_GEN_SAMPLES_PER_CLK_OFFSET); // 8 -> the largest possible period
            SAMPLES_PER_CLK |= DIG_TEST_RAMP_GEN_SAMPLES_PER_CLK_WE;

            // INCREMENT
            // Increment value for successive samples of the test ramp.
            // This is an unsigned, positive value in the range 0 (flatline) to 15
            unsigned INCREMENT(1 << DIG_TEST_RAMP_GEN_INCREMENT_OFFSET); // 1 -> smallest possible slope -> the largest possible period
            INCREMENT |= DIG_TEST_RAMP_GEN_INCREMENT_WE;

            reg.write(DIG_TEST_RAMP_GEN, SAMPLES_PER_CLK | INCREMENT);

            // TEST_RAMP
            // When this bit is written, the ramp generator will start at its maximum negative value
            // and count until it reaches it's maximum positive value, and then repeat that ramp indefinitely.
            reg.write(DIG_CONTROL, DIG_CONTROL_TEST_RAMP_EN_WE | DIG_CONTROL_TEST_RAMP_EN);
          }
        }

        //--------------------------------------------------------------------------
        // Program Power Decimation, Power Window, and Holdoff
        UnsignedS powerWindow(128);
        UnsignedS holdoff(0);
        UnsignedS powerDecimation(1 << test.PowerDecimation);
        VERBOSE(SetMeasureEnvelopePower(destinationPins, powerWindow, holdoff, powerDecimation));

        //--------------------------------------------------------------------------
        // Program and connect NCO if in Complex Mode. Since the Patgen is used
        // as the stimulus, the NCO has no affect
        FloatM1D Carrier(numDestPins, 100e6);
        FloatM1D IF     (numDestPins, 0.0);
        // Waveform complexOrReal and UTL_DSP_PR_DOWNCONVERSION true or false must be in agreement
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, destinationPins,
              UTL_DSP_DOWNCONVERSION_STRUCT(isComplex ? UTL_DSP_DOWNCONVERSION_ENABLE_TASK: UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF )));

        double sampleRate(converterRate/decimation);
        const double expectedCaptureTime(GetCaptureTime(isComplex, utpAverages, captureSize/loopCount, sampleRate/powerDecimation));

        // Set timeout
        double timeOutSec = 1.25*(expectedCaptureTime); // 25% greater than expected capture time
        dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

        //------------------------------------------------------------------------
        // Select and Prepare
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, destinationPins, StringM1D(numDestPins, waveNameS)));
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, destinationPins, 2));

        //--------------------------------------------------------------------------
        // Start to arm the capture
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, destinationPins, 1));

        //------------------------------------------------------------------------
        // Send loopCount triggers and wait expected time for
        // each capture.
        for (int i(0); i < loopCount; ++i) {
          VERBOSE(SYS.GenerateTrigger(sourcePin));
          VERBOSE(TIME.Wait(timeOutSec));
        }

        BoolM1D actWaitValM1D(numDestPins), expWaitValM1D(numDestPins, false);
        VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, destinationPins, actWaitValM1D));
        VERBOSE_CHECK(checkEqual(destinationPins, expWaitValM1D, actWaitValM1D)); // should not timeout
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, destinationPins, UTL_GENERIC_STRUCT()));

        //--------------------------------------------------------------------------
        // Verify that DIG_TRG_SYNC_CNT indicates loop count triggers to both channels
        // Verify that DIG_TRG_CPU_CNT  indicates 0 triggers to both channels
        // Verify that DIG_CAPTURE_CNT is at the expected count
        IntM1D trgSyncCnt    (ReadRegister(DIG_TRG_SYNC_CNT, reg, destinationPins));
        IntM1D numOfLoopsAct (ReadRegister(DIG_NUM_LOOPS_ACT,reg, destinationPins));
        IntM1D trgCpuCnt     (ReadRegister(DIG_TRG_CPU_CNT,  reg, destinationPins));
        IntM1D actCaptCnt    (ReadRegister(DIG_CAPTURE_CNT,  reg, destinationPins));

        if(!isSimMode) {
          VERBOSE_CHECK(checkEqual(destinationPins,  loopCount, trgSyncCnt));
          VERBOSE_CHECK(checkEqual(destinationPins,  loopCount, numOfLoopsAct));
          VERBOSE_CHECK(checkEqual(destinationPins,  0, trgCpuCnt));
          VERBOSE_CHECK(checkEqual(destinationPins,  captureSize, actCaptCnt));
        }

        FloatM2D dataM2DAct(numDestPins, captureSize, -999.0);
        FloatM1D powerM1D(numDestPins, -1);

        for (int pinIndex(0); pinIndex < numDestPins; ++pinIndex) {
          ReadRaw(destinationPins[pinIndex], waveform, offsetM, captureSize, dataM2DAct, pinIndex);

          for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
            SITE site(sItr.GetValue());
            int pin_index(pinIndex);

            double expectedPower = GetExpectedMeasuredPower(destinationPins[pin_index], dataM2DAct, pin_index, site, complexOrReal, powerWindow, holdoff, powerDecimation);
            VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_ENVELOPE_POWER, destinationPins, powerM1D, UTL_VOID));
            if(!isSimMode) {
              if ( isDebug() ) {
                double errPct = (std::abs((expectedPower - powerM1D[site][pin_index])) / expectedPower) * 100;
                std::cout << destinationPins[pin_index] << " Site " << site << " Expected Power: " << expectedPower
                          << " Actual Power: " << powerM1D[site][pin_index]
                          << " Diff: " << (expectedPower - powerM1D[site][pin_index])
                          << " % Err: " << errPct << "%"
                          << std::endl;
              }
              VERBOSE(CHECK_CLOSE(expectedPower, powerM1D[site][pin_index], DIG_MEMDAT_VAL_LSB));
            }

            BREAKPOINT("AfterTest", "Syncbus Triggering Power Measurement after ReadRaw", 1);
          }
        }

        // Turn Patgen off
        if (test.FpgaDecimation < 2)
          VERBOSE_CHECK_EQUAL(true, EnablePatternGenerator(hwc, 0));
        else {
          for (Core::SegmentRsrcIter segItr(wdspRsrc); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);
            // Stop the ramp generator
            reg.write(DIG_CONTROL, DIG_CONTROL_TEST_RAMP_EN_WE);
          }
        }
      }

      // Disconnect
      VERBOSE(DisconnectTrigger (destinationPins, DSP_TRIGGER_START));
      VERBOSE(SYS.DisconnectSyncRef(sourcePin));
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, destinationPins, 1));
      VERBOSE(InitAtEndOfTestBlock());
    }

    {
      subTestHeader("Power Measurement Triggered by CPU Start Without Power Measurement Enabled");
      unsigned offset(0);
      UnsignedM offsetM(offset);
      using namespace LTXC::WDSP_DIG::SEG1::SAIL;

      bool isComplex(false);
      UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
      const unsigned samplesToCapture(ComputeCaptureSize(isComplex, 0x10000)); // 64k Samples
      const unsigned captureSize(samplesToCapture*utpAverages*loopCount);

      // DefineWaveform
      StringS waveNameS("PowerMeasurementCPUStartTestPowerDisabled");
      double converterRate(1.9e9);
      FloatM converterRateM(converterRate); // will be changed per test iteration
      unsigned utpAverages(1);
      UnsignedM utpAveragesM(utpAverages);
      UnsignedM loopCountM(1);

      // Execute the tests
      for(auto test : powerMeasurementStruct) {

        if ( isDebug() ) {
          std::cout << std::endl;
          std::cout << "Adc Dec: " << test.AdcDecimation
                    << " Fpga Dec: " << test.FpgaDecimation
                    << " Pwr Dec: " << test.PowerDecimation
                    << std::endl;
        }

        unsigned decimation(test.AdcDecimation * (1 << test.FpgaDecimation));
        UnsignedM decimationRatioM(decimation);

        DefineWaveform defineWaveform (waveNameS, destinationPins, captureSize, converterRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal); // If decimation is not UTL_VOID, sampleRate is really Converter Rate
        UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

        // Load Patgen memory
        unsigned numOfSamplesPerPeriod(128);
        unsigned numOfPeriods(1);
        double minAmplitude(-1);
        double maxAmplitude(1);
        double periodSize(numOfSamplesPerPeriod*(isComplex ? 2.0 : 1.0));
        UnsignedM1D adcDec(numDestPins, test.AdcDecimation);
        FloatM2D inputDataM2D(numDestPins, periodSize);

        //--------------------------------------------------------------------------
        // Generate the ramp waveform data and load to the Patgen
        GenerateRampData(destinationPins, numOfSamplesPerPeriod, numOfPeriods, minAmplitude, maxAmplitude, isComplex, inputDataM2D);
        LoadPatgenMemory loadPatgenMemory(destinationPins, inputDataM2D, adcDec, isComplex);

        //--------------------------------------------------------------------------
        // Enable Patgen or Fpga Ramp for larger decimations
        if (test.FpgaDecimation < 2)
          VERBOSE_CHECK_EQUAL(true, EnablePatternGenerator(hwc, 1));
        else {
          // Cannot use SailboatRampGenerator class the way it is
          // currently implemented in this scenario. Since the class is called in a
          // conditional statement, it will go out of scope at the end of the
          // else statement and will call the dtor to disable the Ramp almost
          // immediately
          for (Core::SegmentRsrcIter segItr(wdspRsrc); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);

            // SAMPLES_PER_CLK
            // Number of consecutive-in-time ramp samples each period of the datapath clock
            // This field is ignored and will always generate 8 samples per clock
            unsigned SAMPLES_PER_CLK(0x8 << DIG_TEST_RAMP_GEN_SAMPLES_PER_CLK_OFFSET); // 8 -> the largest possible period
            SAMPLES_PER_CLK |= DIG_TEST_RAMP_GEN_SAMPLES_PER_CLK_WE;

            // INCREMENT
            // Increment value for successive samples of the test ramp.
            // This is an unsigned, positive value in the range 0 (flatline) to 15
            unsigned INCREMENT(1 << DIG_TEST_RAMP_GEN_INCREMENT_OFFSET); // 1 -> smallest possible slope -> the largest possible period
            INCREMENT |= DIG_TEST_RAMP_GEN_INCREMENT_WE;

            reg.write(DIG_TEST_RAMP_GEN, SAMPLES_PER_CLK | INCREMENT);

            // TEST_RAMP
            // When this bit is written, the ramp generator will start at its maximum negative value
            // and count until it reaches it's maximum positive value, and then repeat that ramp indefinitely.
            reg.write(DIG_CONTROL, DIG_CONTROL_TEST_RAMP_EN_WE | DIG_CONTROL_TEST_RAMP_EN);
          }
        }

        //--------------------------------------------------------------------------
        // Do not call SetMeasureEnvelopePower.
        // Program Power Decimation, Power Window, and Holdoff indirectly via Prepare.
        // When SetMeasureEnvelopePower is not requested Prepare will set powerWindow to captureSize,
        // holdoff to 0, and powerDecimation to 1.
        UnsignedS powerWindow(captureSize);
        UnsignedS holdoff(0);
        UnsignedS powerDecimation(1 << test.PowerDecimation);

        // do not call SetMeasureEnvelopePower (would be here if it were done).

        //--------------------------------------------------------------------------
        // Program and connect NCO if in Complex Mode. Since the Patgen is used
        // as the stimulus, the NCO has no affect
        FloatM1D Carrier(numDestPins, 100e6);
        FloatM1D IF     (numDestPins, 0.0);
        // Waveform complexOrReal and UTL_DSP_PR_DOWNCONVERSION true or false must be in agreement
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, destinationPins,
              UTL_DSP_DOWNCONVERSION_STRUCT(isComplex ? UTL_DSP_DOWNCONVERSION_ENABLE_TASK: UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF )));

        double sampleRate(converterRate/decimation);
        const double expectedCaptureTime(GetCaptureTime(isComplex, utpAverages, captureSize, sampleRate));

        // Set timeout
        double timeOutSec = 1.25*(expectedCaptureTime); // 25% greater than expected capture time
        dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

        // Prepare
        dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, destinationPins, StringM1D(numDestPins, waveNameS));
        dspPM->WriteProperty(UTL_DSP_PR_PREPARE, destinationPins, 2);

        // Start, Wait, and Stop
        delayMgr->WaitForSystem();
        BoolM1D actWaitValM1D(numDestPins), expWaitValM1D(numDestPins, false);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, destinationPins, 1));
        VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, destinationPins, actWaitValM1D));
        VERBOSE_CHECK(checkEqual(destinationPins, expWaitValM1D, actWaitValM1D)); // should not timeout
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  destinationPins, UTL_GENERIC_STRUCT()));

        //--------------------------------------------------------------------------
        // Verify that DIG_TRG_SYNC_CNT indicates 0 triggers to both channels
        // Verify that DIG_NUM_LOOPS_ACT indicates 1 loop for both channels
        // Verify that DIG_TRG_CPU_CNT  indicates 1 triggers to both channels
        // Verify that DIG_CAPTURE_CNT is at the expected count
        IntM1D trgSyncCnt    (ReadRegister(DIG_TRG_SYNC_CNT, reg, destinationPins));
        IntM1D numOfLoopsAct (ReadRegister(DIG_NUM_LOOPS_ACT,reg, destinationPins));
        IntM1D trgCpuCnt     (ReadRegister(DIG_TRG_CPU_CNT,  reg, destinationPins));
        IntM1D actCaptCnt    (ReadRegister(DIG_CAPTURE_CNT,  reg, destinationPins));

        IntM1D expTrgCpuCnt(numDestPins, 0);
        getExpCpuTrigs(expTrgCpuCnt, numDestPins);

        if(!isSimMode) {
          VERBOSE_CHECK(checkEqual(destinationPins,  0, trgSyncCnt));
          VERBOSE_CHECK(checkEqual(destinationPins,  loopCount, numOfLoopsAct));
          VERBOSE_CHECK(checkEqual(destinationPins,  expTrgCpuCnt, trgCpuCnt));
          VERBOSE_CHECK(checkEqual(destinationPins,  captureSize, actCaptCnt));
        }

        FloatM2D dataM2DAct(numDestPins, captureSize, -999.0);
        FloatM1D powerM1D(numDestPins, -1);

        for (int pinIndex(0); pinIndex < numDestPins; ++pinIndex) {
          ReadRaw(destinationPins[pinIndex], waveform, offsetM, captureSize, dataM2DAct, pinIndex);

          for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
            SITE site(sItr.GetValue());
            int pin_index(pinIndex);

            double expectedPower = GetExpectedMeasuredPower(destinationPins[pin_index], dataM2DAct,  pin_index, site, complexOrReal, powerWindow, holdoff, powerDecimation);
            VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_ENVELOPE_POWER, destinationPins, powerM1D, UTL_VOID));
            if(!isSimMode) {
              if ( isDebug() ) {
                double errPct = (std::abs((expectedPower - powerM1D[site][pin_index])) / expectedPower) * 100;
                std::cout << destinationPins[pin_index] << " Site " << site << " Expected Power: " << expectedPower
                          << " Actual Power: " << powerM1D[site][pin_index]
                          << " Diff: " << (expectedPower - powerM1D[site][pin_index])
                          << " % Err: " << errPct << "%"
                          << std::endl;
              }
              VERBOSE(CHECK_CLOSE(expectedPower, powerM1D[site][pin_index], DIG_MEMDAT_VAL_LSB));
            }

            BREAKPOINT("AfterTest", "CPU Triggering Power Measurement after ReadRaw", 1);
          }
        }

        // Turn Patgen off
        if (test.FpgaDecimation < 2)
          VERBOSE_CHECK_EQUAL(true, EnablePatternGenerator(hwc, 0));
        else {
          for (Core::SegmentRsrcIter segItr(wdspRsrc); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);
            // Stop the ramp generator
            reg.write(DIG_CONTROL, DIG_CONTROL_TEST_RAMP_EN_WE);
          }
        }
      }

      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, destinationPins, 1));
      VERBOSE(InitAtEndOfTestBlock());
    }

    {
      subTestHeader("Power Measurement Triggered by CPU Start");
      unsigned offset(0);
      UnsignedM offsetM(offset);
      using namespace LTXC::WDSP_DIG::SEG1::SAIL;

      bool isComplex(false);
      UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
      const unsigned samplesToCapture(ComputeCaptureSize(isComplex, 0x10000)); // 64k Samples
      const unsigned captureSize(samplesToCapture*utpAverages*loopCount);

#ifdef PM_ENABLE_TRIGGER_DELAY_WORKAROUND
      bool useTrigDelay( 0 == access("/tmp/WDSP_PM_HUT_USE_TRIG_DELAY", F_OK) );
#endif

      // DefineWaveform
      StringS waveNameS("PowerMeasurementCPUStartTest");
      double converterRate(1.9e9);
      FloatM converterRateM(converterRate); // will be changed per test iteration
      unsigned utpAverages(1);
      UnsignedM utpAveragesM(utpAverages);
      UnsignedM loopCountM(1);

      // Execute the tests
      for(auto test : powerMeasurementStruct) {

        if ( isDebug() ) {
          std::cout << std::endl;
          std::cout << "Adc Dec: " << test.AdcDecimation
                    << " Fpga Dec: " << test.FpgaDecimation
                    << " Pwr Dec: " << test.PowerDecimation
                    << std::endl;
        }

        unsigned decimation(test.AdcDecimation * (1 << test.FpgaDecimation));
        UnsignedM decimationRatioM(decimation);

        DefineWaveform defineWaveform (waveNameS, destinationPins, captureSize, converterRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal); // If decimation is not UTL_VOID, sampleRate is really Converter Rate
        UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

        // Load Patgen memory
        unsigned numOfSamplesPerPeriod(128);
        unsigned numOfPeriods(1);
        double minAmplitude(-1);
        double maxAmplitude(1);
        double periodSize(numOfSamplesPerPeriod*(isComplex ? 2.0 : 1.0));
        UnsignedM1D adcDec(numDestPins, test.AdcDecimation);
        FloatM2D inputDataM2D(numDestPins, periodSize);

        //--------------------------------------------------------------------------
        // Generate the ramp waveform data and load to the Patgen
        GenerateRampData(destinationPins, numOfSamplesPerPeriod, numOfPeriods, minAmplitude, maxAmplitude, isComplex, inputDataM2D);
        LoadPatgenMemory loadPatgenMemory(destinationPins, inputDataM2D, adcDec, isComplex);

        //--------------------------------------------------------------------------
        // Enable Patgen or Fpga Ramp for larger decimations
        if (test.FpgaDecimation < 2)
          VERBOSE_CHECK_EQUAL(true, EnablePatternGenerator(hwc, 1));
        else {
          // Cannot use SailboatRampGenerator class the way it is
          // currently implemented in this scenario. Since the class is called in a
          // conditional statement, it will go out of scope at the end of the
          // else statement and will call the dtor to disable the Ramp almost
          // immediately
          for (Core::SegmentRsrcIter segItr(wdspRsrc); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);

            // SAMPLES_PER_CLK
            // Number of consecutive-in-time ramp samples each period of the datapath clock
            // This field is ignored and will always generate 8 samples per clock
            unsigned SAMPLES_PER_CLK(0x8 << DIG_TEST_RAMP_GEN_SAMPLES_PER_CLK_OFFSET); // 8 -> the largest possible period
            SAMPLES_PER_CLK |= DIG_TEST_RAMP_GEN_SAMPLES_PER_CLK_WE;

            // INCREMENT
            // Increment value for successive samples of the test ramp.
            // This is an unsigned, positive value in the range 0 (flatline) to 15
            unsigned INCREMENT(1 << DIG_TEST_RAMP_GEN_INCREMENT_OFFSET); // 1 -> smallest possible slope -> the largest possible period
            INCREMENT |= DIG_TEST_RAMP_GEN_INCREMENT_WE;

            reg.write(DIG_TEST_RAMP_GEN, SAMPLES_PER_CLK | INCREMENT);

            // TEST_RAMP
            // When this bit is written, the ramp generator will start at its maximum negative value
            // and count until it reaches it's maximum positive value, and then repeat that ramp indefinitely.
            reg.write(DIG_CONTROL, DIG_CONTROL_TEST_RAMP_EN_WE | DIG_CONTROL_TEST_RAMP_EN);
          }

#ifdef PM_ENABLE_TRIGGER_DELAY_WORKAROUND
          if ( useTrigDelay ) {
            double TRIG_DELAY(xseg_utp_sync_delay[test.FpgaDecimation] * 1.00);
            // Program dig for desired trigger delay
            const FloatM1D trigDelay(numDestPins, TRIG_DELAY);
            VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_DELAY, destinationPins, trigDelay));
          }
#endif
        }

        //--------------------------------------------------------------------------
        // Program Power Decimation, Power Window, and Holdoff
        UnsignedS powerWindow(128);
        UnsignedS holdoff(0);
        UnsignedS powerDecimation(1 << test.PowerDecimation);
        VERBOSE(SetMeasureEnvelopePower(destinationPins, powerWindow, holdoff, powerDecimation));

        //--------------------------------------------------------------------------
        // Program and connect NCO if in Complex Mode. Since the Patgen is used
        // as the stimulus, the NCO has no affect
        FloatM1D Carrier(numDestPins, 100e6);
        FloatM1D IF     (numDestPins, 0.0);
        // Waveform complexOrReal and UTL_DSP_PR_DOWNCONVERSION true or false must be in agreement
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, destinationPins,
              UTL_DSP_DOWNCONVERSION_STRUCT(isComplex ? UTL_DSP_DOWNCONVERSION_ENABLE_TASK: UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF )));

        double sampleRate(converterRate/decimation);
        const double expectedCaptureTime(GetCaptureTime(isComplex, utpAverages, captureSize, sampleRate));

        // Set timeout
        double timeOutSec = 1.25*(expectedCaptureTime); // 25% greater than expected capture time
        dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

        // Prepare
        dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, destinationPins, StringM1D(numDestPins, waveNameS));
        dspPM->WriteProperty(UTL_DSP_PR_PREPARE, destinationPins, 2);

        // Start, Wait, and Stop
        delayMgr->WaitForSystem();
        BoolM1D actWaitValM1D(numDestPins), expWaitValM1D(numDestPins, false);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, destinationPins, 1));
        VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, destinationPins, actWaitValM1D));
        VERBOSE_CHECK(checkEqual(destinationPins, expWaitValM1D, actWaitValM1D)); // should not timeout
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  destinationPins, UTL_GENERIC_STRUCT()));

        //--------------------------------------------------------------------------
        // Verify that DIG_TRG_SYNC_CNT indicates 0 triggers to both channels
        // Verify that DIG_NUM_LOOPS_ACT indicates 1 loop for both channels
        // Verify that DIG_TRG_CPU_CNT  indicates 1 triggers to both channels
        // Verify that DIG_CAPTURE_CNT is at the expected count
        IntM1D trgSyncCnt    (ReadRegister(DIG_TRG_SYNC_CNT, reg, destinationPins));
        IntM1D numOfLoopsAct (ReadRegister(DIG_NUM_LOOPS_ACT,reg, destinationPins));
        IntM1D trgCpuCnt     (ReadRegister(DIG_TRG_CPU_CNT,  reg, destinationPins));
        IntM1D actCaptCnt    (ReadRegister(DIG_CAPTURE_CNT,  reg, destinationPins));

        IntM1D expTrgCpuCnt(numDestPins, 0);
        getExpCpuTrigs(expTrgCpuCnt, numDestPins);

        if(!isSimMode) {
          VERBOSE_CHECK(checkEqual(destinationPins,  0, trgSyncCnt));
          VERBOSE_CHECK(checkEqual(destinationPins,  loopCount, numOfLoopsAct));
          VERBOSE_CHECK(checkEqual(destinationPins,  expTrgCpuCnt, trgCpuCnt));
          VERBOSE_CHECK(checkEqual(destinationPins,  captureSize, actCaptCnt));
        }

        FloatM2D dataM2DAct(numDestPins, captureSize, -999.0);
        FloatM1D powerM1D(numDestPins, -1);

        for (int pinIndex(0); pinIndex < numDestPins; ++pinIndex) {
          ReadRaw(destinationPins[pinIndex], waveform, offsetM, captureSize, dataM2DAct, pinIndex);

          for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
            SITE site(sItr.GetValue());
            int pin_index(pinIndex);

            double expectedPower = GetExpectedMeasuredPower(destinationPins[pin_index], dataM2DAct,  pin_index, site, complexOrReal, powerWindow, holdoff, powerDecimation);
            VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_ENVELOPE_POWER, destinationPins, powerM1D, UTL_VOID));
            if(!isSimMode) {
              if ( isDebug() ) {
                double errPct = (std::abs((expectedPower - powerM1D[site][pin_index])) / expectedPower) * 100;
                std::cout << destinationPins[pin_index] << " Site " << site << " Expected Power: " << expectedPower
                          << " Actual Power: " << powerM1D[site][pin_index]
                          << " Diff: " << (expectedPower - powerM1D[site][pin_index])
                          << " % Err: " << errPct << "%"
                          << std::endl;
              }
              VERBOSE(CHECK_CLOSE(expectedPower, powerM1D[site][pin_index], DIG_MEMDAT_VAL_LSB));
            }

            BREAKPOINT("AfterTest", "CPU Triggering Power Measurement after ReadRaw", 1);
          }
        }

        // Turn Patgen off
        if (test.FpgaDecimation < 2)
          VERBOSE_CHECK_EQUAL(true, EnablePatternGenerator(hwc, 0));
        else {
          for (Core::SegmentRsrcIter segItr(wdspRsrc); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);
            // Stop the ramp generator
            reg.write(DIG_CONTROL, DIG_CONTROL_TEST_RAMP_EN_WE);
          }
        }
      }

      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, destinationPins, 1));
      VERBOSE(InitAtEndOfTestBlock());
    }
  }
}

//------------------------------------------------------------------------------
// Power Measurements started by CPU-Immediate and Syncbus Triggers
// - Test both A and B inputs to cover SPR181477
// - Test Mod 1/2 Power window and power holdoff settings
//------------------------------------------------------------------------------
TEST(PowerMeasurementsMod2)
{
  PrintTestName();

  if(isMod2 == false) {
    std::cout << "Firmware is not mod 2. Skipping test." << std::endl;
    return;
  }

  std::vector<PowerMeasurementStruct> powerMeasurementStruct = {
    // AdcDecimation   FpgaDecimation  PowerDecimation
    // -------------   --------------  ---------------
    {             1,                0,               0 },
    {            10,                0,               0 },
    {            10,                1,               0 },
    {            10,                7,               0 },
    {            10,                8,               0 },
    {            10,                9,               0 },
  };

//#define PM_ENABLE_TRIGGER_DELAY_WORKAROUND

#ifdef PM_ENABLE_TRIGGER_DELAY_WORKAROUND
  // Values from the Sailboat FPGA FS
  std::vector<double> xseg_utp_sync_delay = {
	  // indexed by number of FpgaDecimation stages
            275e-9,         //     0
           0.65e-6,         //     1
           1.30e-6,         //     2
           2.69e-6,         //     3
           5.38e-6,         //     4
           8.75e-6,         //     5
          17.50e-6,         //     6
          35.00e-6,         //     7
          70.00e-6,         //     8
         140.00e-6,         //     9
  };
#endif

  //--------------------------------------------------------------------------
  // Test constants and variables

  StringS syncTableName("SyncTableNotShared");

  PinML sourcePin       = "SysTrigOutNotSharedA";

  const unsigned loopCount(1);
  const unsigned utpAverages(1);
  const unsigned offset(0);
  UnsignedM offsetM(offset);

  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  //--------------------------------------------------------------------------
  // Test Initialization
  UnitTestSetupObjects syncTableNotShared(syncTableName);
  VERBOSE_CHECK(syncTableNotShared.Valid());

  for ( int destPinSelect(0); destPinSelect < 2; ++destPinSelect ) {
    StringS syncRefName  ((0 == destPinSelect) ? "SyncRowNotSharedAPins" : "SyncRowNotSharedBPins");

    PinML destinationPins = (0 == destPinSelect) ? "Dig_OddA + Dig_EvenA" : "Dig_OddB + Dig_EvenB";
    int numDestPins(destinationPins.GetNumPins()); // 2 pins
    PinML sourcePin       = (0 == destPinSelect) ? "SysTrigOutNotSharedA" : "SysTrigOutNotSharedB";

    if ( enableVerbose ) {
      if ( 0 != destPinSelect ) std::cout << std::endl;
      std::cout << "=> Testing: " << syncRefName  << " with pins: " << destinationPins << "\n" << std::endl;
    }

    const BoolM1D timedOutFalse(numDestPins, false);
    BoolM1D actWaitValM1D(numDestPins, false);

    utl_IPinML iPins = UTL_GetInternalPinML(destinationPins);
    Core::Resource wdspRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::HWContext::ResourcePusher push(hwc, wdspRsrc);
    Core::Register &reg(hwc.getRegister());

    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, destinationPins, 1));

    {
      subTestHeader("Power Measurement Triggered by Syncbus");
      //--------------------------------------------------------------------------
      // Connect syncbus triggers
      VERBOSE(SYS.ConnectSyncRef(sourcePin,syncRefName,SYNC_REF_SOURCE_CPU));
      VERBOSE(ConnectTrigger(destinationPins, syncRefName));

      //--------------------------------------------------------------------------
      // Subtest constants
      const bool isComplex(false);
      UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);

      // Mod2: Change to 64k - 6
      const unsigned samplesToCapture(ComputeCaptureSize(isComplex, 65530)); // ~64k Samples (Mod2 but not Mod16 or Mod32)
      const unsigned captureSize(samplesToCapture*utpAverages*loopCount);

      // DefineWaveform
      StringS waveNameS("PowerMeasurementsMod2SyncbusTriggerStartTest");
      double converterRate(1.9e9);
      FloatM converterRateM(converterRate); // will be changed per test iteration
      UnsignedM utpAveragesM(utpAverages);
      UnsignedM loopCountM(loopCount);

      // Execute the tests
      for(auto test : powerMeasurementStruct) {

        if ( isDebug() ) {
          std::cout << std::endl;
          std::cout << "Adc Dec: " << test.AdcDecimation
                    << " Fpga Dec: " << test.FpgaDecimation
                    << " Pwr Dec: " << test.PowerDecimation
                    << std::endl;
        }

        unsigned decimation(test.AdcDecimation * (1 << test.FpgaDecimation));
        UnsignedM decimationRatioM(decimation);

        DefineWaveform defineWaveform (waveNameS, destinationPins, captureSize, converterRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal); // If decimation is not UTL_VOID, sampleRate is really Converter Rate
        UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

        // Load Patgen memory
        unsigned numOfSamplesPerPeriod(128);
        unsigned numOfPeriods(1);
        double minAmplitude(-1);
        double maxAmplitude(1);
        double periodSize(numOfSamplesPerPeriod*(isComplex ? 2.0 : 1.0));
        UnsignedM1D adcDec(numDestPins, test.AdcDecimation);
        FloatM2D inputDataM2D(numDestPins, periodSize);

        //--------------------------------------------------------------------------
        // Generate the ramp waveform data and load to the Patgen
        GenerateRampData(destinationPins, numOfSamplesPerPeriod, numOfPeriods, minAmplitude, maxAmplitude, isComplex, inputDataM2D);
        LoadPatgenMemory loadPatgenMemory(destinationPins, inputDataM2D, adcDec, isComplex);

        //--------------------------------------------------------------------------
        // Enable Patgen or Fpga Ramp for larger decimations
        if (test.FpgaDecimation < 2)
          VERBOSE_CHECK_EQUAL(true, EnablePatternGenerator(hwc, 1));
        else {
          // Cannot use SailboatRampGenerator class the way it is
          // currently implemented in this scenario. Since the class is called in a
          // conditional statement, it will go out of scope at the end of the
          // else statement and will call the dtor to disable the Ramp almost
          // immediately
          for (Core::SegmentRsrcIter segItr(wdspRsrc); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);

            // SAMPLES_PER_CLK
            // Number of consecutive-in-time ramp samples each period of the datapath clock
            // This field is ignored and will always generate 8 samples per clock
            unsigned SAMPLES_PER_CLK(0x8 << DIG_TEST_RAMP_GEN_SAMPLES_PER_CLK_OFFSET); // 8 -> the largest possible period
            SAMPLES_PER_CLK |= DIG_TEST_RAMP_GEN_SAMPLES_PER_CLK_WE;

            // INCREMENT
            // Increment value for successive samples of the test ramp.
            // This is an unsigned, positive value in the range 0 (flatline) to 15
            unsigned INCREMENT(1 << DIG_TEST_RAMP_GEN_INCREMENT_OFFSET); // 1 -> smallest possible slope -> the largest possible period
            INCREMENT |= DIG_TEST_RAMP_GEN_INCREMENT_WE;

            reg.write(DIG_TEST_RAMP_GEN, SAMPLES_PER_CLK | INCREMENT);

            // TEST_RAMP
            // When this bit is written, the ramp generator will start at its maximum negative value
            // and count until it reaches it's maximum positive value, and then repeat that ramp indefinitely.
            reg.write(DIG_CONTROL, DIG_CONTROL_TEST_RAMP_EN_WE | DIG_CONTROL_TEST_RAMP_EN);
          }
        }

        //--------------------------------------------------------------------------
        // Program Power Decimation, Power Window, and Holdoff
        // Mod2: Change window to 130
        UnsignedS powerWindow(130);
        UnsignedS holdoff(0);
        UnsignedS powerDecimation(1 << test.PowerDecimation);
        VERBOSE(SetMeasureEnvelopePower(destinationPins, powerWindow, holdoff, powerDecimation));

        //--------------------------------------------------------------------------
        // Program and connect NCO if in Complex Mode. Since the Patgen is used
        // as the stimulus, the NCO has no affect
        FloatM1D Carrier(numDestPins, 100e6);
        FloatM1D IF     (numDestPins, 0.0);
        // Waveform complexOrReal and UTL_DSP_PR_DOWNCONVERSION true or false must be in agreement
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, destinationPins,
              UTL_DSP_DOWNCONVERSION_STRUCT(isComplex ? UTL_DSP_DOWNCONVERSION_ENABLE_TASK: UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF )));

        double sampleRate(converterRate/decimation);
        const double expectedCaptureTime(GetCaptureTime(isComplex, utpAverages, captureSize/loopCount, sampleRate/powerDecimation));

        // Set timeout
        double timeOutSec = 1.25*(expectedCaptureTime); // 25% greater than expected capture time
        dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

        //------------------------------------------------------------------------
        // Select and Prepare
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, destinationPins, StringM1D(numDestPins, waveNameS)));
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, destinationPins, 2));

        //--------------------------------------------------------------------------
        // Start to arm the capture
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, destinationPins, 1));

        //------------------------------------------------------------------------
        // Send loopCount triggers and wait expected time for
        // each capture.
        for (int i(0); i < loopCount; ++i) {
          VERBOSE(SYS.GenerateTrigger(sourcePin));
          VERBOSE(TIME.Wait(timeOutSec));
        }

        BoolM1D actWaitValM1D(numDestPins), expWaitValM1D(numDestPins, false);
        VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, destinationPins, actWaitValM1D));
        VERBOSE_CHECK(checkEqual(destinationPins, expWaitValM1D, actWaitValM1D)); // should not timeout
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, destinationPins, UTL_GENERIC_STRUCT()));

        //--------------------------------------------------------------------------
        // Verify that DIG_TRG_SYNC_CNT indicates loop count triggers to both channels
        // Verify that DIG_TRG_CPU_CNT  indicates 0 triggers to both channels
        // Verify that DIG_CAPTURE_CNT is at the expected count
        IntM1D trgSyncCnt    (ReadRegister(DIG_TRG_SYNC_CNT, reg, destinationPins));
        IntM1D numOfLoopsAct (ReadRegister(DIG_NUM_LOOPS_ACT,reg, destinationPins));
        IntM1D trgCpuCnt     (ReadRegister(DIG_TRG_CPU_CNT,  reg, destinationPins));
        IntM1D actCaptCnt    (ReadRegister(DIG_CAPTURE_CNT,  reg, destinationPins));

        if(!isSimMode) {
          VERBOSE_CHECK(checkEqual(destinationPins,  loopCount, trgSyncCnt));
          VERBOSE_CHECK(checkEqual(destinationPins,  loopCount, numOfLoopsAct));
          VERBOSE_CHECK(checkEqual(destinationPins,  0, trgCpuCnt));
          VERBOSE_CHECK(checkEqual(destinationPins,  captureSize, actCaptCnt));
        }

        FloatM2D dataM2DAct(numDestPins, captureSize, -999.0);
        FloatM1D powerM1D(numDestPins, -1);

        for (int pinIndex(0); pinIndex < numDestPins; ++pinIndex) {
          ReadRaw(destinationPins[pinIndex], waveform, offsetM, captureSize, dataM2DAct, pinIndex);

          for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
            SITE site(sItr.GetValue());
            int pin_index(pinIndex);

            double expectedPower = GetExpectedMeasuredPower(destinationPins[pin_index], dataM2DAct, pin_index, site, complexOrReal, powerWindow, holdoff, powerDecimation);
            VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_ENVELOPE_POWER, destinationPins, powerM1D, UTL_VOID));
            if(!isSimMode) {
              if ( isDebug() ) {
                double errPct = (std::abs((expectedPower - powerM1D[site][pin_index])) / expectedPower) * 100;
                std::cout << destinationPins[pin_index] << " Site " << site << " Expected Power: " << expectedPower
                          << " Actual Power: " << powerM1D[site][pin_index]
                          << " Diff: " << (expectedPower - powerM1D[site][pin_index])
                          << " % Err: " << errPct << "%"
                          << std::endl;
              }
              VERBOSE(CHECK_CLOSE(expectedPower, powerM1D[site][pin_index], DIG_MEMDAT_VAL_LSB));
            }

            BREAKPOINT("AfterTest", "Syncbus Triggering Power Measurement after ReadRaw", 1);
          }
        }

        // Turn Patgen off
        if (test.FpgaDecimation < 2)
          VERBOSE_CHECK_EQUAL(true, EnablePatternGenerator(hwc, 0));
        else {
          for (Core::SegmentRsrcIter segItr(wdspRsrc); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);
            // Stop the ramp generator
            reg.write(DIG_CONTROL, DIG_CONTROL_TEST_RAMP_EN_WE);
          }
        }
      }

      // Disconnect
      VERBOSE(DisconnectTrigger (destinationPins, DSP_TRIGGER_START));
      VERBOSE(SYS.DisconnectSyncRef(sourcePin));
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, destinationPins, 1));
      VERBOSE(InitAtEndOfTestBlock());
    }

    {
      subTestHeader("Power Measurement Triggered by CPU Start Without Power Measurement Enabled");
      unsigned offset(0);
      UnsignedM offsetM(offset);
      using namespace LTXC::WDSP_DIG::SEG1::SAIL;

      bool isComplex(false);
      UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
      // Mod2: Change to 64k - 6      
      const unsigned samplesToCapture(ComputeCaptureSize(isComplex, 65530)); // ~64k Samples (Mod2 but not Mod16 or Mod32)
      const unsigned captureSize(samplesToCapture*utpAverages*loopCount);

      // DefineWaveform
      StringS waveNameS("PowerMeasurementsMod2CPUStartTestPowerDisabled");
      double converterRate(1.9e9);
      FloatM converterRateM(converterRate); // will be changed per test iteration
      unsigned utpAverages(1);
      UnsignedM utpAveragesM(utpAverages);
      UnsignedM loopCountM(1);

      // Execute the tests
      for(auto test : powerMeasurementStruct) {

        if ( isDebug() ) {
          std::cout << std::endl;
          std::cout << "Adc Dec: " << test.AdcDecimation
                    << " Fpga Dec: " << test.FpgaDecimation
                    << " Pwr Dec: " << test.PowerDecimation
                    << std::endl;
        }

        unsigned decimation(test.AdcDecimation * (1 << test.FpgaDecimation));
        UnsignedM decimationRatioM(decimation);

        DefineWaveform defineWaveform (waveNameS, destinationPins, captureSize, converterRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal); // If decimation is not UTL_VOID, sampleRate is really Converter Rate
        UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

        // Load Patgen memory
        unsigned numOfSamplesPerPeriod(128);
        unsigned numOfPeriods(1);
        double minAmplitude(-1);
        double maxAmplitude(1);
        double periodSize(numOfSamplesPerPeriod*(isComplex ? 2.0 : 1.0));
        UnsignedM1D adcDec(numDestPins, test.AdcDecimation);
        FloatM2D inputDataM2D(numDestPins, periodSize);

        //--------------------------------------------------------------------------
        // Generate the ramp waveform data and load to the Patgen
        GenerateRampData(destinationPins, numOfSamplesPerPeriod, numOfPeriods, minAmplitude, maxAmplitude, isComplex, inputDataM2D);
        LoadPatgenMemory loadPatgenMemory(destinationPins, inputDataM2D, adcDec, isComplex);

        //--------------------------------------------------------------------------
        // Enable Patgen or Fpga Ramp for larger decimations
        if (test.FpgaDecimation < 2)
          VERBOSE_CHECK_EQUAL(true, EnablePatternGenerator(hwc, 1));
        else {
          // Cannot use SailboatRampGenerator class the way it is
          // currently implemented in this scenario. Since the class is called in a
          // conditional statement, it will go out of scope at the end of the
          // else statement and will call the dtor to disable the Ramp almost
          // immediately
          for (Core::SegmentRsrcIter segItr(wdspRsrc); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);

            // SAMPLES_PER_CLK
            // Number of consecutive-in-time ramp samples each period of the datapath clock
            // This field is ignored and will always generate 8 samples per clock
            unsigned SAMPLES_PER_CLK(0x8 << DIG_TEST_RAMP_GEN_SAMPLES_PER_CLK_OFFSET); // 8 -> the largest possible period
            SAMPLES_PER_CLK |= DIG_TEST_RAMP_GEN_SAMPLES_PER_CLK_WE;

            // INCREMENT
            // Increment value for successive samples of the test ramp.
            // This is an unsigned, positive value in the range 0 (flatline) to 15
            unsigned INCREMENT(1 << DIG_TEST_RAMP_GEN_INCREMENT_OFFSET); // 1 -> smallest possible slope -> the largest possible period
            INCREMENT |= DIG_TEST_RAMP_GEN_INCREMENT_WE;

            reg.write(DIG_TEST_RAMP_GEN, SAMPLES_PER_CLK | INCREMENT);

            // TEST_RAMP
            // When this bit is written, the ramp generator will start at its maximum negative value
            // and count until it reaches it's maximum positive value, and then repeat that ramp indefinitely.
            reg.write(DIG_CONTROL, DIG_CONTROL_TEST_RAMP_EN_WE | DIG_CONTROL_TEST_RAMP_EN);
          }
        }

        //--------------------------------------------------------------------------
        // Do not call SetMeasureEnvelopePower.
        // Program Power Decimation, Power Window, and Holdoff indirectly via Prepare.
        // When SetMeasureEnvelopePower is not requested Prepare will set powerWindow to captureSize,
        // holdoff to 0, and powerDecimation to 1.
        UnsignedS powerWindow(captureSize);
        UnsignedS holdoff(0);
        UnsignedS powerDecimation(1 << test.PowerDecimation);

        // do not call SetMeasureEnvelopePower (would be here if it were done).

        //--------------------------------------------------------------------------
        // Program and connect NCO if in Complex Mode. Since the Patgen is used
        // as the stimulus, the NCO has no affect
        FloatM1D Carrier(numDestPins, 100e6);
        FloatM1D IF     (numDestPins, 0.0);
        // Waveform complexOrReal and UTL_DSP_PR_DOWNCONVERSION true or false must be in agreement
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, destinationPins,
              UTL_DSP_DOWNCONVERSION_STRUCT(isComplex ? UTL_DSP_DOWNCONVERSION_ENABLE_TASK: UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF )));

        double sampleRate(converterRate/decimation);
        const double expectedCaptureTime(GetCaptureTime(isComplex, utpAverages, captureSize, sampleRate));

        // Set timeout
        double timeOutSec = 1.25*(expectedCaptureTime); // 25% greater than expected capture time
        dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

        // Prepare
        dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, destinationPins, StringM1D(numDestPins, waveNameS));
        dspPM->WriteProperty(UTL_DSP_PR_PREPARE, destinationPins, 2);

        // Start, Wait, and Stop
        delayMgr->WaitForSystem();
        BoolM1D actWaitValM1D(numDestPins), expWaitValM1D(numDestPins, false);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, destinationPins, 1));
        VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, destinationPins, actWaitValM1D));
        VERBOSE_CHECK(checkEqual(destinationPins, expWaitValM1D, actWaitValM1D)); // should not timeout
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  destinationPins, UTL_GENERIC_STRUCT()));

        //--------------------------------------------------------------------------
        // Verify that DIG_TRG_SYNC_CNT indicates 0 triggers to both channels
        // Verify that DIG_NUM_LOOPS_ACT indicates 1 loop for both channels
        // Verify that DIG_TRG_CPU_CNT  indicates 1 triggers to both channels
        // Verify that DIG_CAPTURE_CNT is at the expected count
        IntM1D trgSyncCnt    (ReadRegister(DIG_TRG_SYNC_CNT, reg, destinationPins));
        IntM1D numOfLoopsAct (ReadRegister(DIG_NUM_LOOPS_ACT,reg, destinationPins));
        IntM1D trgCpuCnt     (ReadRegister(DIG_TRG_CPU_CNT,  reg, destinationPins));
        IntM1D actCaptCnt    (ReadRegister(DIG_CAPTURE_CNT,  reg, destinationPins));

        IntM1D expTrgCpuCnt(numDestPins, 0);
        getExpCpuTrigs(expTrgCpuCnt, numDestPins);

        if(!isSimMode) {
          VERBOSE_CHECK(checkEqual(destinationPins,  0, trgSyncCnt));
          VERBOSE_CHECK(checkEqual(destinationPins,  loopCount, numOfLoopsAct));
          VERBOSE_CHECK(checkEqual(destinationPins,  expTrgCpuCnt, trgCpuCnt));
          VERBOSE_CHECK(checkEqual(destinationPins,  captureSize, actCaptCnt));
        }

        FloatM2D dataM2DAct(numDestPins, captureSize, -999.0);
        FloatM1D powerM1D(numDestPins, -1);

        for (int pinIndex(0); pinIndex < numDestPins; ++pinIndex) {
          ReadRaw(destinationPins[pinIndex], waveform, offsetM, captureSize, dataM2DAct, pinIndex);

          for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
            SITE site(sItr.GetValue());
            int pin_index(pinIndex);

            double expectedPower = GetExpectedMeasuredPower(destinationPins[pin_index], dataM2DAct,  pin_index, site, complexOrReal, powerWindow, holdoff, powerDecimation);
            VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_ENVELOPE_POWER, destinationPins, powerM1D, UTL_VOID));
            if(!isSimMode) {
              if ( isDebug() ) {
                double errPct = (std::abs((expectedPower - powerM1D[site][pin_index])) / expectedPower) * 100;
                std::cout << destinationPins[pin_index] << " Site " << site << " Expected Power: " << expectedPower
                          << " Actual Power: " << powerM1D[site][pin_index]
                          << " Diff: " << (expectedPower - powerM1D[site][pin_index])
                          << " % Err: " << errPct << "%"
                          << std::endl;
              }
              VERBOSE(CHECK_CLOSE(expectedPower, powerM1D[site][pin_index], DIG_MEMDAT_VAL_LSB));
            }

            BREAKPOINT("AfterTest", "CPU Triggering Power Measurement after ReadRaw", 1);
          }
        }

        // Turn Patgen off
        if (test.FpgaDecimation < 2)
          VERBOSE_CHECK_EQUAL(true, EnablePatternGenerator(hwc, 0));
        else {
          for (Core::SegmentRsrcIter segItr(wdspRsrc); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);
            // Stop the ramp generator
            reg.write(DIG_CONTROL, DIG_CONTROL_TEST_RAMP_EN_WE);
          }
        }
      }

      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, destinationPins, 1));
      VERBOSE(InitAtEndOfTestBlock());
    }

    {
      subTestHeader("Power Measurement Triggered by CPU Start");
      unsigned offset(0);
      UnsignedM offsetM(offset);
      using namespace LTXC::WDSP_DIG::SEG1::SAIL;

      bool isComplex(false);
      UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
      // Mod2: Change to 64k - 6      
      const unsigned samplesToCapture(ComputeCaptureSize(isComplex, 65530)); // ~64k Samples (Mod2 but not Mod16 or Mod32)
      const unsigned captureSize(samplesToCapture*utpAverages*loopCount);

#ifdef PM_ENABLE_TRIGGER_DELAY_WORKAROUND
      bool useTrigDelay( 0 == access("/tmp/WDSP_PM_HUT_USE_TRIG_DELAY", F_OK) );
#endif

      // DefineWaveform
      StringS waveNameS("PowerMeasurementsMod2CPUStartTest");
      double converterRate(1.9e9);
      FloatM converterRateM(converterRate); // will be changed per test iteration
      unsigned utpAverages(1);
      UnsignedM utpAveragesM(utpAverages);
      UnsignedM loopCountM(1);

      // Execute the tests
      for(auto test : powerMeasurementStruct) {

        if ( isDebug() ) {
          std::cout << std::endl;
          std::cout << "Adc Dec: " << test.AdcDecimation
                    << " Fpga Dec: " << test.FpgaDecimation
                    << " Pwr Dec: " << test.PowerDecimation
                    << std::endl;
        }

        unsigned decimation(test.AdcDecimation * (1 << test.FpgaDecimation));
        UnsignedM decimationRatioM(decimation);

        DefineWaveform defineWaveform (waveNameS, destinationPins, captureSize, converterRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal); // If decimation is not UTL_VOID, sampleRate is really Converter Rate
        UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

        // Load Patgen memory
        unsigned numOfSamplesPerPeriod(128);
        unsigned numOfPeriods(1);
        double minAmplitude(-1);
        double maxAmplitude(1);
        double periodSize(numOfSamplesPerPeriod*(isComplex ? 2.0 : 1.0));
        UnsignedM1D adcDec(numDestPins, test.AdcDecimation);
        FloatM2D inputDataM2D(numDestPins, periodSize);

        //--------------------------------------------------------------------------
        // Generate the ramp waveform data and load to the Patgen
        GenerateRampData(destinationPins, numOfSamplesPerPeriod, numOfPeriods, minAmplitude, maxAmplitude, isComplex, inputDataM2D);
        LoadPatgenMemory loadPatgenMemory(destinationPins, inputDataM2D, adcDec, isComplex);

        //--------------------------------------------------------------------------
        // Enable Patgen or Fpga Ramp for larger decimations
        if (test.FpgaDecimation < 2)
          VERBOSE_CHECK_EQUAL(true, EnablePatternGenerator(hwc, 1));
        else {
          // Cannot use SailboatRampGenerator class the way it is
          // currently implemented in this scenario. Since the class is called in a
          // conditional statement, it will go out of scope at the end of the
          // else statement and will call the dtor to disable the Ramp almost
          // immediately
          for (Core::SegmentRsrcIter segItr(wdspRsrc); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);

            // SAMPLES_PER_CLK
            // Number of consecutive-in-time ramp samples each period of the datapath clock
            // This field is ignored and will always generate 8 samples per clock
            unsigned SAMPLES_PER_CLK(0x8 << DIG_TEST_RAMP_GEN_SAMPLES_PER_CLK_OFFSET); // 8 -> the largest possible period
            SAMPLES_PER_CLK |= DIG_TEST_RAMP_GEN_SAMPLES_PER_CLK_WE;

            // INCREMENT
            // Increment value for successive samples of the test ramp.
            // This is an unsigned, positive value in the range 0 (flatline) to 15
            unsigned INCREMENT(1 << DIG_TEST_RAMP_GEN_INCREMENT_OFFSET); // 1 -> smallest possible slope -> the largest possible period
            INCREMENT |= DIG_TEST_RAMP_GEN_INCREMENT_WE;

            reg.write(DIG_TEST_RAMP_GEN, SAMPLES_PER_CLK | INCREMENT);

            // TEST_RAMP
            // When this bit is written, the ramp generator will start at its maximum negative value
            // and count until it reaches it's maximum positive value, and then repeat that ramp indefinitely.
            reg.write(DIG_CONTROL, DIG_CONTROL_TEST_RAMP_EN_WE | DIG_CONTROL_TEST_RAMP_EN);
          }

#ifdef PM_ENABLE_TRIGGER_DELAY_WORKAROUND
          if ( useTrigDelay ) {
            double TRIG_DELAY(xseg_utp_sync_delay[test.FpgaDecimation] * 1.00);
            // Program dig for desired trigger delay
            const FloatM1D trigDelay(numDestPins, TRIG_DELAY);
            VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_DELAY, destinationPins, trigDelay));
          }
#endif
        }

        //--------------------------------------------------------------------------
        // Program Power Decimation, Power Window, and Holdoff
        // Mod2: window to 130
        UnsignedS powerWindow(130);
        UnsignedS holdoff(0);
        UnsignedS powerDecimation(1 << test.PowerDecimation);
        VERBOSE(SetMeasureEnvelopePower(destinationPins, powerWindow, holdoff, powerDecimation));

        //--------------------------------------------------------------------------
        // Program and connect NCO if in Complex Mode. Since the Patgen is used
        // as the stimulus, the NCO has no affect
        FloatM1D Carrier(numDestPins, 100e6);
        FloatM1D IF     (numDestPins, 0.0);
        // Waveform complexOrReal and UTL_DSP_PR_DOWNCONVERSION true or false must be in agreement
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, destinationPins,
              UTL_DSP_DOWNCONVERSION_STRUCT(isComplex ? UTL_DSP_DOWNCONVERSION_ENABLE_TASK: UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF )));

        double sampleRate(converterRate/decimation);
        const double expectedCaptureTime(GetCaptureTime(isComplex, utpAverages, captureSize, sampleRate));

        // Set timeout
        double timeOutSec = 1.25*(expectedCaptureTime); // 25% greater than expected capture time
        dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

        // Prepare
        dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, destinationPins, StringM1D(numDestPins, waveNameS));
        dspPM->WriteProperty(UTL_DSP_PR_PREPARE, destinationPins, 2);

        // Start, Wait, and Stop
        delayMgr->WaitForSystem();
        BoolM1D actWaitValM1D(numDestPins), expWaitValM1D(numDestPins, false);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, destinationPins, 1));
        VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, destinationPins, actWaitValM1D));
        VERBOSE_CHECK(checkEqual(destinationPins, expWaitValM1D, actWaitValM1D)); // should not timeout
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  destinationPins, UTL_GENERIC_STRUCT()));

        //--------------------------------------------------------------------------
        // Verify that DIG_TRG_SYNC_CNT indicates 0 triggers to both channels
        // Verify that DIG_NUM_LOOPS_ACT indicates 1 loop for both channels
        // Verify that DIG_TRG_CPU_CNT  indicates 1 triggers to both channels
        // Verify that DIG_CAPTURE_CNT is at the expected count
        IntM1D trgSyncCnt    (ReadRegister(DIG_TRG_SYNC_CNT, reg, destinationPins));
        IntM1D numOfLoopsAct (ReadRegister(DIG_NUM_LOOPS_ACT,reg, destinationPins));
        IntM1D trgCpuCnt     (ReadRegister(DIG_TRG_CPU_CNT,  reg, destinationPins));
        IntM1D actCaptCnt    (ReadRegister(DIG_CAPTURE_CNT,  reg, destinationPins));

        IntM1D expTrgCpuCnt(numDestPins, 0);
        getExpCpuTrigs(expTrgCpuCnt, numDestPins);

        if(!isSimMode) {
          VERBOSE_CHECK(checkEqual(destinationPins,  0, trgSyncCnt));
          VERBOSE_CHECK(checkEqual(destinationPins,  loopCount, numOfLoopsAct));
          VERBOSE_CHECK(checkEqual(destinationPins,  expTrgCpuCnt, trgCpuCnt));
          VERBOSE_CHECK(checkEqual(destinationPins,  captureSize, actCaptCnt));
        }

        FloatM2D dataM2DAct(numDestPins, captureSize, -999.0);
        FloatM1D powerM1D(numDestPins, -1);

        for (int pinIndex(0); pinIndex < numDestPins; ++pinIndex) {
          ReadRaw(destinationPins[pinIndex], waveform, offsetM, captureSize, dataM2DAct, pinIndex);

          for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
            SITE site(sItr.GetValue());
            int pin_index(pinIndex);

            double expectedPower = GetExpectedMeasuredPower(destinationPins[pin_index], dataM2DAct,  pin_index, site, complexOrReal, powerWindow, holdoff, powerDecimation);
            VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_ENVELOPE_POWER, destinationPins, powerM1D, UTL_VOID));
            if(!isSimMode) {
              if ( isDebug() ) {
                double errPct = (std::abs((expectedPower - powerM1D[site][pin_index])) / expectedPower) * 100;
                std::cout << destinationPins[pin_index] << " Site " << site << " Expected Power: " << expectedPower
                          << " Actual Power: " << powerM1D[site][pin_index]
                          << " Diff: " << (expectedPower - powerM1D[site][pin_index])
                          << " % Err: " << errPct << "%"
                          << std::endl;
              }
              VERBOSE(CHECK_CLOSE(expectedPower, powerM1D[site][pin_index], DIG_MEMDAT_VAL_LSB));
            }

            BREAKPOINT("AfterTest", "CPU Triggering Power Measurement after ReadRaw", 1);
          }
        }

        // Turn Patgen off
        if (test.FpgaDecimation < 2)
          VERBOSE_CHECK_EQUAL(true, EnablePatternGenerator(hwc, 0));
        else {
          for (Core::SegmentRsrcIter segItr(wdspRsrc); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);
            // Stop the ramp generator
            reg.write(DIG_CONTROL, DIG_CONTROL_TEST_RAMP_EN_WE);
          }
        }
      }

      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, destinationPins, 1));
      VERBOSE(InitAtEndOfTestBlock());
    }
  }
}

//------------------------------------------------------------------------------
// Power Measurements started by CPU-Immediate Triggers with DDS as stimulus
// Purpose of this test is to verify the dedicated power decimation stages
// TEST(PowerMeasurements) methodology (calculating expected power from
// time-domain capture) will not work since the power decimators will not
// affect the capture data
//------------------------------------------------------------------------------
TEST(PowerMeasurementsSineWaves)
{
  PrintTestName();

  //----------------------------------------------------------------------------
  struct PowerMeasurementSineWaveStruct
  {
    unsigned AdcDecimation;
    unsigned FpgaDecimation;
    unsigned PowerDecimation;
    double PassbandExpectedPower;
    double StopbandExpectedPower;

    // Constructor
    PowerMeasurementSineWaveStruct(unsigned AdcDecimation,
        unsigned FpgaDecimation,
        unsigned PowerDecimation,
        double PassbandExpectedPower,
        double StopbandExpectedPower) :
      AdcDecimation(AdcDecimation),
      FpgaDecimation(FpgaDecimation),
      PowerDecimation(PowerDecimation),
      PassbandExpectedPower(PassbandExpectedPower),
      StopbandExpectedPower(StopbandExpectedPower)
    {}
  };

  // For Passband:
  // Dedicated PowerDecimation FIR Filter Theoretical Power Loss at 0.243 of Output Sample Rate: -6 dB
  // Block 2 Decimation FIR Filter Theoretical Power Loss at 0.243 of Output Sample Rate: -6 dB

  // For Stopband:
  // Dedicated PowerDecimation FIR Filter Theoretical Power Loss at 0.486 of Output Sample Rate: -15.95 dB
  // Block 2 Decimation FIR Filter Theoretical Power Loss at 0.243 of Output Sample Rate: -11.7 dB

  std::vector<PowerMeasurementSineWaveStruct> powerMeasurementSineWaveStruct = {
    // AdcDecimation   FpgaDecimation  PowerDecimation   Passband(dB)  Stopband(dB)
    // -------------   --------------  ---------------   ------------  ------------
    {            10,                0,               1,          -6.0,      -15.95 },
    {            10,                0,               2,          -6.0,      -15.95 },
    {            10,                1,               0,          -6.0,      -11.70 },
    {            10,                2,               0,          -6.0,      -11.70 },
    {            10,                3,               0,          -6.0,      -11.70 },
    {            10,                4,               0,          -6.0,      -11.70 },
    {            10,                5,               0,          -6.0,      -11.70 },
    {            10,                6,               0,          -6.0,      -11.70 },
    {            10,                7,               0,          -6.0,      -11.70 },
    {            10,                8,               0,          -6.0,      -11.70 },
    {            10,                9,               0,          -6.0,      -11.70 },
    {            10,                4,               2,          -6.0,      -11.70 },
    {            10,                7,               2,          -6.0,      -11.70 },
    {            10,                8,               1,          -6.0,      -11.70 },
  };

  {
    subTestHeader("Power Measurement Triggered by CPU Start");
    unsigned offset(0);
    UnsignedM offsetM(offset);
    using namespace LTXC::WDSP_DIG::SEG1::SAIL;

    //--------------------------------------------------------------------------
    // Test constants
    const StringS waveNameS("PowerMeasurementsSineWave");
    const PinML pinML("Dig_OddA+Dig_EvenA");
    utl_IPinML iPins = UTL_GetInternalPinML(pinML);
    const int numPins(pinML.GetNumPins());
    const double converterRate(2.5e9);
    const FloatM converterRateM(converterRate);
    const double fpgaClkDiv(10.0);
    const double sampleRate(converterRate/fpgaClkDiv);
    unsigned loopCount(1);
    const UnsignedM loopCountM(loopCount);
    const unsigned utpAverages(1);
    const UnsignedM utpAveragesM(utpAverages);
    // the following boolean is for Engr evaluation
    bool dumpCharData(false);
    ofstream myFile;

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource wdspRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext::ResourcePusher push(hwc, wdspRsrc);
    Core::Register &reg(hwc.getRegister());

    for (int i = 0; i < 2; ++i) { // complex and real
      bool isComplex((i == 0) ? false : true);
      unsigned ddcFactor(isComplex ? 2 : 1);
      UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);

      //--------------------------------------------------------------------------
      // Program and connect NCO if in Complex Mode. Since the DDS is used
      // as the stimulus, the NCO has no affect
      FloatM1D Carrier(numPins, 100e6);
      FloatM1D IF     (numPins, 0.0);
      // Waveform complexOrReal and UTL_DSP_PR_DOWNCONVERSION true or false must be in agreement
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML,
            UTL_DSP_DOWNCONVERSION_STRUCT(isComplex ? UTL_DSP_DOWNCONVERSION_ENABLE_TASK: UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF )));

      // Execute the tests
      for(auto test : powerMeasurementSineWaveStruct) {

        const double fpgaAndPwrDec = (1 << test.FpgaDecimation) * (1 << test.PowerDecimation);
        const double sampleFreq(sampleRate/fpgaAndPwrDec);
        const double passbandFreq(sampleFreq/4.0);
        // For the Stopband frequency, theoretically it should be the Nyquist
        // frequency (half the sampling rate). However, for most decimations,
        // this will only capture 1 or 2 samples per cycle, which is not
        // sufficient to get an accurate power measurement. So, the stopband
        // frequency used will be close to but not exactly at the Nyquist
        // (sampleRate/2.0615843).
        const double stopbandFreq(sampleFreq/2.0615843);

        if ( isDebug() ) {
          std::cout << std::endl;
          std::cout << "isComplex : " << isComplex
            << " Adc Dec: " << test.AdcDecimation
            << " Fpga Dec: " << test.FpgaDecimation
            << " Pwr Dec: " << test.PowerDecimation
            << " Passband Freq: " << passbandFreq
            << " Stopband Freq: " << stopbandFreq
            << std::endl;
        }

        for (int j = 0; j < 2; ++j) { // For Passband/Stopband Freqs
          const double freqToTest = (j == 0 ? passbandFreq : stopbandFreq);
          const int samplesPerCycle = (sampleRate/freqToTest) + 0.5;
          int cycles(j == 0 ? 1024 : 2048);
          if (isSimMode)
            cycles = 8;
          if ( isDebug() )
            std::cout << "Samples Per Cycle: " << samplesPerCycle
                      << " Num of Cycles: " << cycles
                      << std::endl;

          //--------------------------------------------------------------------------
          // Program Power Decimation, Power Window, and Holdoff
          UnsignedS powerWindow(samplesPerCycle*cycles);
          UnsignedS holdoff(0);
          UnsignedS powerDecimation(1 << test.PowerDecimation);
          VERBOSE(SetMeasureEnvelopePower(pinML, powerWindow, holdoff, powerDecimation));

          // DefineWaveform
          unsigned captureSize(samplesPerCycle*cycles*ddcFactor);
          unsigned decimation(test.AdcDecimation * (1 << test.FpgaDecimation));
          const UnsignedM decimationRatioM(decimation);
          DefineWaveform defineWaveform (waveNameS, pinML, captureSize, converterRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
          UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));
          VERBOSE_CHECK(waveform != NULL);

          // Set timeout
          const double expectedCaptureTime(GetCaptureTime(isComplex, utpAverages, captureSize, sampleFreq));
          double timeOutSec = 1.25*(expectedCaptureTime); // 25% greater than expected capture time
          dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

          // Prepare
          dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS));
          dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2);

          hwc.usDelay().wait(); // Assure we wait for any backgrounded activity before talking directly to the WDSP.
          // For this test turn off the fpga_2x_gain.
          // The DDS has output almost at FS and with the 2x_gain on the output will clip.
          // This test was developed before we changed how to select GainControl.
          // The old way was if AdcDecimation=3 then use fpga_2x_gain because the adc gain is broke for dec=3
          if (decimation != 3) {
            for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
              reg.setResource(*segItr);
                reg.write(DIG_DSP, DIG_DSP_GAIN_2X_WE);
            }
          }

          //--------------------------------------------------------------------------
          // Set up and enable DDS
          SetDDSSineGenerator(hwc, true, freqToTest);

          // Start, Wait, and Stop
          delayMgr->WaitForSystem();

          // DDS Enable does not need to be synced with start for this test
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
          BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
          VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
          VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

          //--------------------------------------------------------------------------
          // Verify that DIG_TRG_CPU_CNT  indicates 1 trigger to both channels
          // Verify that DIG_CAPTURE_CNT is at the expected count
          IntM1D numOfLoopsAct (ReadRegister(DIG_NUM_LOOPS_ACT,reg, pinML));
          IntM1D trgCpuCnt     (ReadRegister(DIG_TRG_CPU_CNT,  reg, pinML));
          IntM1D actCaptCnt    (ReadRegister(DIG_CAPTURE_CNT,  reg, pinML));

          IntM1D expTrgCpuCnt(numPins, 0);
          getExpCpuTrigs(expTrgCpuCnt, numPins);

          FloatM2D dataM2DAct(numPins, captureSize, -999.0);
          FloatM1D powerM1D(numPins, -1);
          VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_ENVELOPE_POWER, pinML, powerM1D, UTL_VOID));

          for (int pinIndex(0); pinIndex < numPins; ++pinIndex) {
            ReadRaw(pinML[pinIndex], waveform, offsetM, captureSize, dataM2DAct, pinIndex);

            for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
              SITE site(sItr.GetValue());
              int pin_index(pinIndex);

              //double expectedPower = (test.ExpectedPower / (j+1)) * ddcFactor;
              double expectedPower = (j == 0) ? test.PassbandExpectedPower : test.StopbandExpectedPower; // In dB
              expectedPower = (pow(10, expectedPower/20)) * ddcFactor; // Convert to power and multiply by ddcFactor

              if (dumpCharData)
                {
                  std::ostringstream filename;
                  filename << "/tmp/Adc" << test.AdcDecimation
                           << "_Fpga"<< test.FpgaDecimation
                           << "_Pwr" << test.PowerDecimation
                           << "_PinIndex" << pin_index
                           << "_isComplex" << isComplex
                           << "_Test" << j
                           << ".csv";
                  myFile.open(filename.str().c_str(), std::ios::app);
                  myFile << powerM1D[site][pin_index] << std::endl;
                  myFile.close();
                }
              if(!isSimMode) {
                double tolerance = expectedPower * 0.00525; // Tolerance is +/- 0.525%
                if ( isDebug() ) {
                  double errPct = (std::abs((expectedPower - powerM1D[site][pin_index])) / expectedPower) * 100;
                  std::cout << "Expected Power: " << expectedPower
                            << " Actual Power: " << powerM1D[site][pin_index]
                            << " Tolerance: " << tolerance
                            << " Diff: " << (expectedPower - powerM1D[site][pin_index])
                            << " % Err: " << errPct << "%"
                            << std::endl;
                }
                VERBOSE(CHECK_CLOSE(expectedPower, powerM1D[site][pin_index], tolerance));
              }
            }
          }

          BREAKPOINT("AfterTest", "CPU Triggering Power Measurement using DDS after ReadRaw", 1);

          //--------------------------------------------------------------------------
          // Turn DDS off
          SetDDSSineGenerator(hwc, false);
        }
      }
    }

    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));
    VERBOSE(InitAtEndOfTestBlock());
  }
}

//------------------------------------------------------------------------------
// Envelope Triggering and Power Measurement
//------------------------------------------------------------------------------
TEST(EnvelopeTriggering)
{
  PrintTestName();

  using namespace LTXC::WDSP_DIG::SEG1::SAIL;
  double convRate(1.9e9);
  const double MaxSample = (0x7fff * DIG_MEMDAT_VAL_LSB);
  const unsigned MaxFilterWin = 4096;
  const double MaxThreshold = (MaxSample * MaxSample) * MaxFilterWin - .0000006;
  const double MinThreshold = 0.0;
  const double timeToCaptureOneSample = 1.0 / convRate;
  double posDelaySec = 32 * timeToCaptureOneSample; // Add Trigger Delay to start capture 32 samples later
  double negDelaySec = -32 * timeToCaptureOneSample; // Add Trigger Delay to start capture 32 samples earlier
  posDelaySec = floatVar("EnvelopeTriggering_TriggerDelayPosSecs", posDelaySec);
  negDelaySec = floatVar("EnvelopeTriggering_TriggerDelayNegSecs", negDelaySec);
  //std::cout << "posDelaySec: " << Cosmos::SecondsValue(posDelaySec) << std::endl;
  //std::cout << "negDelaySec: " << Cosmos::SecondsValue(negDelaySec) << std::endl;

  // FIXME: Max should be based on the system spec and modulus requirements
  // Max Holdoff and Power window will take too long for SQA regression testing
  //unsigned MaxHoldoff  = (MAX_SAMPLES) - 16; FIXME
  //unsigned MaxPowerWin = (MAX_SAMPLES) - 16; FIXME
#if 0 // FIXME: Enable this when failure on dcvlx is understood
  unsigned MaxHoldoff  = 1 << 27;
  unsigned MaxPowerWin = 1 << 27;
  if (isSimMode) {
    MaxHoldoff = (1UL << 14) - 8;
    MaxPowerWin =(1UL << 14) - 8;
  }
#endif
  std::vector<EnvelopeTriggerTestStruct> envelopeTriggerTestStructs = {
    // ADC Dec  Fpga Dec Stages  Power Dec Stages  Real/Complex     RISE/FALL                   Window    Threshold(W)  DIG_PWR_WINDOW      Holdoff    Expected Sample    Trigger Delay
    // -------  ---------------  ----------------  ------------     ------------------          ------     -----------  --------------      -------    ---------------    -------------
    {        1,               0,                0,     UTL_REAL,    DSP_TRIGGER_RISING,             8,           2.25,             8,           0,          0.56690843,               0}, // Check RISE
    {        1,               0,                0,     UTL_REAL,    DSP_TRIGGER_FALLING,            8,            7.0,             8,           0,          0.06297599,               0}, // Check FALL
    {        1,               0,                0,     UTL_REAL,    DSP_TRIGGER_RISING,             8,           2.25,             8,           8,          0.56690843,               0}, // Check Holdoff
    {        1,               0,                0,     UTL_REAL,    DSP_TRIGGER_FALLING,            8,            7.0,            16,           0,          0.06297599,               0}, // Check DIG_PWR_WINDOW
    // FIXME: Enable following test when large captures work on dcvlx
    //{        1,               0,                0,     UTL_REAL,    DSP_TRIGGER_RISING,             8,           2.25,   MaxPowerWin,  MaxHoldoff,          0.56690843,               0},  // Check Max DIG_PWR_WINDOW and Max Holdoff
    {        1,               0,                0,     UTL_REAL,    DSP_TRIGGER_RISING,             8,   MinThreshold,             8,           0,                 0.0,               0}, // Check Min Threshold Rise
    {        1,               0,                0,     UTL_REAL,    DSP_TRIGGER_FALLING,            8,   MinThreshold,             8,           0,                 0.0,               0}, // Check Min Threshold Fall
    {        1,               0,                0,     UTL_REAL,    DSP_TRIGGER_RISING,  MaxFilterWin,   MaxThreshold,             8,           0,           MaxSample,               0}, // Check Max Threshold Rise
    {        1,               0,                0,     UTL_REAL,    DSP_TRIGGER_FALLING, MaxFilterWin,   MaxThreshold,             8,           0,           MaxSample,               0}, // Check Max Threshold Fall
    {        2,               0,                0,  UTL_COMPLEX,    DSP_TRIGGER_RISING,             8,            8.3,             8,           0,          0.47242888,               0}, // Check Complex RISE
    {        2,               0,                0,  UTL_COMPLEX,    DSP_TRIGGER_FALLING,            8,            6.5,             8,           0,          0.53540487,               0}, // Check Complex FALL
    // Check different Power Decimation Combinations
    {        1,               0,                1,     UTL_REAL,    DSP_TRIGGER_RISING,             8,            2.85,          128,           0,          0.69289154,               0},
    {        1,               0,                2,     UTL_REAL,    DSP_TRIGGER_RISING,             8,            2.25,          128,           0,          0.69289154,               0},
    {       10,               1,                0,     UTL_REAL,    DSP_TRIGGER_RISING,             8,            2.85,          128,           0,          0.60652150,               0},
    {       10,               1,                1,     UTL_REAL,    DSP_TRIGGER_RISING,             8,            2.85,          128,           0,          0.61640935,               0},
    {       10,               1,                0,  UTL_COMPLEX,    DSP_TRIGGER_RISING,             8,            9.25,          128,           0,          0.47748750,               0},
    {       10,               1,                1,  UTL_COMPLEX,    DSP_TRIGGER_RISING,             8,            9.25,          128,           0,          0.48626146,               0},
    // Check envelope triggering with pos and neg trigger delays
    {        1,               0,                0,     UTL_REAL,    DSP_TRIGGER_RISING,             8,           2.25,             8,           0,          0.81887465,     posDelaySec}, // Pos Trigger Delay (32 samples)
    {        1,               0,                0,     UTL_REAL,    DSP_TRIGGER_RISING,             8,           2.25,             8,           0,          0.31494221,     negDelaySec}, // Neg Trigger Delay (32 samples)
    // Check Mod 1/2 Power Holdoff 
    {        1,               0,                0,     UTL_REAL,    DSP_TRIGGER_RISING,             8,           2.25,             8,           0,          0.56690843,               0}, // Check Pwr Window Mod 2 Real
    {        1,               0,                0,     UTL_REAL,    DSP_TRIGGER_RISING,             8,           2.25,            10,           0,          0.56690843,               0}, // Check Pwr Window Mod 2 Real
    {        1,               0,                0,     UTL_REAL,    DSP_TRIGGER_RISING,             8,           2.25,            10,           2,          0.56690843,               0}, // Check Holdoff Mod 2 Real
    {        2,               0,                0,  UTL_COMPLEX,    DSP_TRIGGER_RISING,             8,            8.3,             9,           0,          0.47242888,               0}, // Check Pwr Window Mod 1 Complex
    {        2,               0,                0,  UTL_COMPLEX,    DSP_TRIGGER_RISING,             8,            8.3,            10,           2,          0.47242888,               0}, // Check Holdoff Mod 1 Complex
  };

  unsigned offset(0);
  UnsignedM offsetM(offset);
  // the following boolean is for Engr evaluation
  bool dumpCharData(false);
  ofstream myFile;

  // OpVars to enable Trigger Delay tests
  bool enableTriggerDelayPos(true);
  bool enableTriggerDelayNeg(true);
  enableTriggerDelayPos = boolVar("EnvelopeTriggering_EnableTriggerDelayPos", enableTriggerDelayPos);
  enableTriggerDelayNeg = boolVar("EnvelopeTriggering_EnableTriggerDelayNeg", enableTriggerDelayNeg);

  PinML pinML(Dig_OddA + Dig_EvenA);
  int numPins(pinML.GetNumPins());
  utl_IPinML iPins = UTL_GetInternalPinML(pinML);
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource wdspRsrc(iPins.GetInternalTesterBusResourceId());
  Core::Register &reg(hwc.getRegister());
  Core::HWContext::ResourcePusher push(hwc, wdspRsrc);

  // DefineWaveform
  StringS waveNameS("EnvelopeTriggeringTest");
  FloatM convRateM(convRate);
  unsigned utpAverages(1);
  UnsignedM utpAveragesM(utpAverages);
  UnsignedM loopCountM(1);

  // Execute the tests
  for(auto test : envelopeTriggerTestStructs) {

    // Skip Trigger Delay tests if disabled in OpVars
    if((test.TriggerDelay > 0) && !enableTriggerDelayPos) {
      std::cout << "EnableTriggerDelayPos OpVar is disabled. Skipping positive trigger delay subtest. " << std::endl;
      continue;
    }
    if((test.TriggerDelay < 0) && !enableTriggerDelayNeg){
      std::cout << "EnableTriggerDelayNeg OpVar is disabled. Skipping negative trigger delay subtest. " << std::endl;
      continue;
    }

    // Skip Mod 1/2 power tests if not Mod2 FW
    if((((test.Holdoff % 8) != 0) || ((test.PowerWindow % 8) != 0)) && !isMod2){
      std::cout << "Firmware is not mod 2. Skipping Mod2 subtest." << std::endl;
      continue;
    }

    if ( isDebug() ) {
      std::cout << std::endl;
      std::stringstream title;
      title << "AdcDec=" << test.AdcDec
        << " FpgaDecStages=" << test.FpgaDecStages
        << " PowerDecStages=" << test.PowerDecStages
        << " ComplexOrReal=" << test.ComplexOrReal
        << " RiseOrFall=" << test.RiseOrFall
        << " Window=" << test.Window
        << " Threshold=" << test.Threshold
        << " PowerWindow=" << test.PowerWindow
        << " Holdoff=" << test.Holdoff
        << " TriggerDelay=" << Cosmos::SecondsValue(test.TriggerDelay)
        << std::endl;
      std::cout << title.str();
    }

    // Load Patgen memory
    unsigned numOfSamplesPerPeriod(128);
    if (test.FpgaDecStages > 0)
      numOfSamplesPerPeriod = 1024;
    unsigned numOfPeriods(1);
    double minAmplitude(0);
    double maxAmplitude(1);
    double Vpp = maxAmplitude - minAmplitude;
    bool isComplex(((test.ComplexOrReal) == UTL_COMPLEX) ? true : false);
    double periodSize(numOfSamplesPerPeriod*(isComplex ? 2.0 : 1.0));
    UnsignedM1D adcDec(numPins, test.AdcDec);
    const double defaultVal((test.Threshold == MinThreshold) ? MinThreshold : MaxSample);
    FloatM2D inputDataM2D(numPins, periodSize, defaultVal);

    //--------------------------------------------------------------------------
    // Generate the ramp waveform data and load to the Patgen
    if ((test.Threshold != MaxThreshold) && (test.Threshold != MinThreshold))
      GenerateRampData(pinML, numOfSamplesPerPeriod, numOfPeriods, minAmplitude, maxAmplitude, isComplex, inputDataM2D);
    LoadPatgenMemory loadPatgenMemory(pinML, inputDataM2D, adcDec, isComplex);

    //--------------------------------------------------------------------------
    // Connect EnvelopeTrigger
    VERBOSE(ConnectEnvelopeTrigger(pinML));

    //--------------------------------------------------------------------------
    // Program Power Decimation, Power Window, and Holdoff
    UnsignedS powerDecimation(1 << test.PowerDecStages);
    VERBOSE(SetMeasureEnvelopePower(pinML, test.PowerWindow, test.Holdoff, powerDecimation));

    //--------------------------------------------------------------------------
    // Set Envelope Trigger
    unsigned decimation(test.AdcDec * pow(2, (test.FpgaDecStages)));
    double sampleRate(convRate / decimation);
    FloatS windowSizeSecs = ConvertEnvelopeTriggerSamplesToSecs(test.Window, sampleRate, powerDecimation);
    // std::cout << "Trigger Window Size: " << test.Window << " In Secs: " << windowSizeSecs << std::endl;
    FloatM thresholdBm = ConvertAccumatedPowerTodBm(test.Threshold);
    #if 0
    std::cout << "Trigger Threshold Power: " << test.Threshold
    << " In dBm: " << thresholdBm
    << " Expected Reg Val: 0x" << std::hex << ConvertdBmToFwVal(thresholdBm[SITE_1])
    << std::dec << std::endl;
    #endif
    BoolS filterParamHz(false); // If false, window size is programmed as secs as opposed to Hz
    VERBOSE(SetEnvelopeTriggerLevel(pinML, thresholdBm, windowSizeSecs, test.RiseOrFall, 0.0, filterParamHz));

    //--------------------------------------------------------------------------
    // Program and connect NCO if in Complex Mode. Since the Patgen is used
    // as the stimulus, the NCO has no affect
    FloatM1D Carrier(numPins, 100e6);
    FloatM1D IF     (numPins, 0.0);
    // Waveform complexOrReal and UTL_DSP_PR_DOWNCONVERSION true or false must be in agreement
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML,
          UTL_DSP_DOWNCONVERSION_STRUCT(isComplex ? UTL_DSP_DOWNCONVERSION_ENABLE_TASK : UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF)));

    //--------------------------------------------------------------------------
    // Set timeout, the power measurement may take longer than the data capture to complete
    // Capture at least 3 full periods plus the Power window and holdoff.
    unsigned samplesToCapture = ((test.PowerWindow + test.Holdoff) + (numOfSamplesPerPeriod * 3));
    unsigned captureSize(ComputeCaptureSize(isComplex, samplesToCapture));
    unsigned maxSamples(isComplex ? (MAX_CAPT_SAMPLES_COMPLEX_HW) : (MAX_CAPT_SAMPLES_REAL_HW));
    if (captureSize > maxSamples)
      captureSize = maxSamples;
    // Added numOfSamplesPerPeriod to capture size for timeout
    // calculation since the start is waiting
    // on a power trigger and will not start immediately.
    double timeOutSec = 1.25*GetCaptureTime(isComplex, utpAverages, captureSize+numOfSamplesPerPeriod, sampleRate/powerDecimation); // 25% greater than expected capture time
    dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(timeOutSec));

    //--------------------------------------------------------------------------
    // Define waveform
    UnsignedM decimationRatioM(decimation);
    DefineWaveform defineWaveform (waveNameS, pinML, captureSize, convRateM, decimationRatioM, utpAveragesM, loopCountM, test.ComplexOrReal);
    UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

    //--------------------------------------------------------------------------
    // Prepare
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    hwc.usDelay().wait(); // Assure we wait for any backgrounded activity before talking directly to the WDSP.
    // For this test turn off the fpga_2x_gain.
    // This test was developed before we changed how to select GainControl.
    // The old way was if AdcDecimation=3 then use fpga_2x_gain because the adc gain is broke for dec=3
    if (decimation != 3) {
      for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
        reg.setResource(*segItr);
        reg.write(DIG_DSP, DIG_DSP_GAIN_2X_WE);
      }
    }

    //------------------------------------------------------------------------
    // Set the trigger delay
    FloatM1D triggerDelayM1D(numPins, test.TriggerDelay);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_DELAY, pinML, triggerDelayM1D));

    //--------------------------------------------------------------------------
    // Arm, Wait, and Stop
    delayMgr->WaitForSystem();
    BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);

    // Enable Patgen and Arm capture at the same time
    for (Core::SegmentRsrcIter i_seg(wdspRsrc); !i_seg.atEnd(); ++i_seg) {
      reg.setResource(*i_seg);
      reg.write(DIG_CONTROL, DIG_CONTROL_PATGEN_EN_WE | DIG_CONTROL_PATGEN_EN | DIG_CONTROL_CAPTURE_ARM_WE | DIG_CONTROL_CAPTURE_ARM);
    }
    BREAKPOINT("AfterTest", "Envelope Triggering after Start", 1);
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
    VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, pinML, UTL_GENERIC_STRUCT()));

    // Verify that DIG_CAPTURE_CNT is at the expected count
    IntM1D trgPwrCnt     (ReadRegister(DIG_TRG_PWR_CNT, reg, pinML));
    IntM1D actCaptCnt    (ReadRegister(DIG_CAPTURE_CNT, reg, pinML));

    if(!isSimMode) {
      VERBOSE_CHECK(checkEqual(pinML, 1, trgPwrCnt));
      VERBOSE_CHECK(checkEqual(pinML, captureSize, actCaptCnt));
    }

    //--------------------------------------------------------------------------
    // Process data
    FloatM2D dataM2DAct(numPins, captureSize, -999.0);
    FloatM1D powerM1D(numPins, -1);
    FloatM1D expectedPower(numPins, -1);

    VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_ENVELOPE_POWER, pinML, powerM1D, UTL_VOID));

    for (int pinIndex(0); pinIndex < numPins; ++pinIndex) {
      ReadRaw(pinML[pinIndex], waveform, offsetM, captureSize, dataM2DAct, pinIndex);

      for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
        SITE site(sItr.GetValue());
        int pin_index(pinIndex);

        expectedPower[site][pin_index] = GetExpectedMeasuredPower(pinML[pin_index], dataM2DAct, pin_index, site, test.ComplexOrReal, test.PowerWindow, test.Holdoff, powerDecimation);
        double errPct = (std::abs((expectedPower[site][pin_index] - powerM1D[site][pin_index])) / expectedPower[site][pin_index]) * 100;
        if ((expectedPower[site][pin_index] - powerM1D[site][pin_index]) == 0)
          errPct = 0;
        if ((test.PowerDecStages == 0) && isDebug()) {
          std::cout << pinML[pin_index] << " Site " << site << " Expected Power: " << expectedPower[site][pin_index]
                    << " Actual Power: " << powerM1D[site][pin_index]
                    << " Diff: " << (expectedPower[site][pin_index] - powerM1D[site][pin_index])
                    << " % Err: " << errPct << "%"
                    << " SITE: " << site
                    << " pin_index: " << pin_index
                    << std::endl;
        }

        // Check capture triggered at correct position in the ramp
        if ((test.FpgaDecStages == 0) && (test.PowerDecStages == 0)) {
          if(!isSimMode){
            VERBOSE(CHECK_CLOSE(test.ExpectedFirstSample, dataM2DAct[site][pin_index][0], DIG_MEMDAT_VAL_LSB));
            VERBOSE(CHECK_CLOSE(expectedPower[site][pin_index], powerM1D[site][pin_index], DIG_MEMDAT_VAL_LSB));
          }
        }
        else {
          // Once Fpga decimation is applied, the first captured sample may
          // differ slightly. From characterization, the spread is at most a
          // little more than 3 ramp step sizes. So the tolerance will be set to
          // 5 steps of the ramp.
          double tolerance = 5 * (Vpp / numOfSamplesPerPeriod);
          if ( isDebug() )
            std::cout << "Expected First Sample: " << test.ExpectedFirstSample
                      << " Actual = " << dataM2DAct[site][pin_index][0]
                      << " Tolerance = " << tolerance << std::endl;
          if(!isSimMode){
            VERBOSE(CHECK_CLOSE(test.ExpectedFirstSample, dataM2DAct[site][pin_index][0], tolerance));
            if (test.PowerDecStages == 0) {
              VERBOSE(CHECK_CLOSE(expectedPower[site][pin_index], powerM1D[site][pin_index], DIG_MEMDAT_VAL_LSB));
            }
          }

          if (dumpCharData)
            {
              std::ostringstream filename;
              filename << "/tmp/Adc" << test.AdcDec
                       << "_Fpga"<< test.FpgaDecStages
                       << "_Pwr" << test.PowerDecStages
                       << "_Real" << test.ComplexOrReal
                       << "_PinIndex" << pin_index
                       << "_TriggerDelay" << test.TriggerDelay
                       << ".csv";
              myFile.open(filename.str().c_str(), std::ios::app);
              myFile << dataM2DAct[site][pin_index][0] << std::endl;
              myFile.close();
            }
        }
      }
    }

    //--------------------------------------------------------------------------
    // Disconnect Trigger and Turn Patgen Off
    VERBOSE(DisconnectTrigger(pinML, DSP_TRIGGER_START));
    VERBOSE_CHECK_EQUAL(true, EnablePatternGenerator(hwc, 0));
  }

  // Verify Initialize() Property is correctly putting the
  // DIG_CONTROL_START_MODE back to its init state
  // Connect EnvelopeTrigger since DisconnectTrigger() will unset the bit
  VERBOSE(ConnectEnvelopeTrigger(pinML));
  IntM1D startModeBeforeInitialize(ReadRegister(DIG_CONTROL, reg, pinML, DIG_CONTROL_START_MODE));
  VERBOSE_CHECK(checkEqual(pinML, DIG_CONTROL_START_MODE, startModeBeforeInitialize));
  // Put back to initial state
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));
  IntM1D startModeAfterInitialize(ReadRegister(DIG_CONTROL, reg, pinML, DIG_CONTROL_START_MODE));
  VERBOSE_CHECK(checkEqual(pinML, 0, startModeAfterInitialize));

  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Verify INITIALIZE can stop UTP averaging
// - UTP averaging operations require serialization across channels on the same segment
// - since there is a single UTP averaging engine per segment.
// Expect to see a time increase for this test when running with 2 boards vs 1 board.
// When running 1 board there's 2 segments and the PR_INITIALIZE is called 2 times.
// When running 2 board there's 4 segments and the PR_INITIALIZE is called 4 times
// each taking 2x longer than with 1 board.
//------------------------------------------------------------------------------
TEST(InitializeDuringUTPAveraging)
{
  PrintTestName();

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register& reg(hwc.getRegister());

  // Test constants
  PinML pinML(Dig_EvenA); // Pick 1: Dig_OddA or Dig_EvenA
  int numPins(pinML.GetNumPins());
  const utl_IPinML ipinml = UTL_GetInternalPinML(pinML);
  Core::Resource pinRsrc(ipinml.GetFilteredTesterBusResource());

  // Confirm UTP Averaging readback errors can be cleared by INITIALIZE
  subTestHeader("Recover from UTP_READ_WHILE_IDLE error");
  for (Core::SegmentRsrcIter i_seg(pinRsrc); !i_seg.atEnd(); ++i_seg) {
    int chan(WDSPConfigSupport::getDspRelChannelId(i_seg->getFirstResourceItem()));
    int read_chan(chan & 1 ? 0 : 1);
    if ( enableVerbose )
      std::cout << "Chan: " << chan << ", ReadChan: " << read_chan << ", Resource: " << *i_seg << std::endl;
    reg.setResource(*i_seg);
    VERBOSE(reg.write(DIG_UTP_CSR, DIG_UTP_CSR_UTP_READ_PORT_WE | DIG_UTP_CSR_UTP_READ_CH_WE | read_chan));
    uint32_t regData(reg.read(DIG_UTP_CSR));
    VERBOSE_CHECK_EQUAL(0, regData & DIG_UTP_CSR_UTP_READ_WHILE_IDLE); // confirm error indicator is not set
    regData = reg.read(DIG_UTP_DATA);  // This read should cause the error indicator to be set
    if ( (1 == chan) || (2 == chan) )
      VERBOSE_CHECK(regData != 0xdeadbad1);
    else
      VERBOSE_CHECK(regData != 0xdeadbad2);
    regData = reg.read(DIG_UTP_CSR);
    if ( isSimMode ) {
      regData |= DIG_UTP_CSR_UTP_READ_WHILE_IDLE;
    }
    VERBOSE_CHECK_EQUAL(DIG_UTP_CSR_UTP_READ_WHILE_IDLE, regData & DIG_UTP_CSR_UTP_READ_WHILE_IDLE); // confirm error indicator is set
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));  // This should cause the error indicator to be cleared
    reg.setResource(*i_seg);  // restore resource mask to be used for reg.read()
    regData = reg.read(DIG_UTP_CSR);
    VERBOSE_CHECK_EQUAL(0, regData & DIG_UTP_CSR_UTP_READ_WHILE_IDLE); // confirm error indicator is not set
  }

  // non-default values used to determine that INITIALIZE restored the associated registers to their default values
  unsigned expUtpCsr(DIG_UTP_CSR_UTP_READ_PORT);
  unsigned expUtpStartAddr(16);
  unsigned expUtpMultFac0(0x12345678);
  unsigned expUtpMultFac1(0x789ABCD7);
  unsigned expDigCaptureSz(200000000);  // use a large capture to stay busy for all channels.

  subTestHeader("write UTP registers to non-default values and start UTP averaging");
  for (Core::SegmentRsrcIter i_seg(pinRsrc); !i_seg.atEnd(); ++i_seg) {
    int chan(WDSPConfigSupport::getDspRelChannelId(i_seg->getFirstResourceItem()));
    int read_chan(chan & 1 ? 0 : 1);
    reg.setResource(*i_seg);

    VERBOSE(reg.write(DIG_UTP_START_ADR, DIG_UTP_START_ADR_VAL_WE | expUtpStartAddr));
    VERBOSE(reg.write(DIG_UTP_MULT_FAC0, expUtpMultFac0));
    VERBOSE(reg.write(DIG_UTP_MULT_FAC1, expUtpMultFac1));
    VERBOSE(reg.write(DIG_CAPTURE_SZ, expDigCaptureSz));

    // Cause UTP_Averaging busy by asserting DIG_UTP_CSR_UTP_READ_START.
    // This would be normally be done by the WAVEFORM_DATA property but that would wait for the
    // UTP Averaging to complete before returning and then we couldn't test the various status bits.
    // No readback of the UTP_READ_START bit is available.
    VERBOSE(reg.write(DIG_UTP_CSR, DIG_UTP_CSR_UTP_READ_START | DIG_UTP_CSR_UTP_READ_PORT_WE | DIG_UTP_CSR_UTP_READ_CH_WE | expUtpCsr | read_chan));
  }

  if ( !isSimMode ) {
    // Allow the max time specified by the Sailboat FPGA FS for a UTP operation to occur (100ms)
    //hwc.usDelay() |= 100000;
    //hwc.usDelay().wait();
    VERBOSE(TIME.Wait(100e-3));
  }

  // Check UTP registers set to non-default
  subTestHeader("check UTP registers at non-default value");
  for (Core::SegmentRsrcIter i_seg(pinRsrc); !i_seg.atEnd(); ++i_seg) {
    int chan(WDSPConfigSupport::getDspRelChannelId(i_seg->getFirstResourceItem()));
    int read_chan(chan & 1 ? 0 : 1);
    if ( enableVerbose )
      std::cout << "Chan: " << chan << ", ReadChan: " << read_chan << ", Resource: " << *i_seg << std::endl;
    reg.setResource(*i_seg);

    unsigned expUtpCsrBusy((isSimMode ? 0 : (DIG_UTP_CSR_UTP_READ_RDY|DIG_UTP_CSR_UTP_READ_BUSY)) | expUtpCsr | read_chan);

    unsigned actDigUtpCsr     (reg.read(DIG_UTP_CSR));
    unsigned actDigUtpStartAdr(reg.read(DIG_UTP_START_ADR));
    unsigned actDigUtpMultFac0(reg.read(DIG_UTP_MULT_FAC0));
    unsigned actDigUtpMultFac1(reg.read(DIG_UTP_MULT_FAC1));
    unsigned actDigCaptureSz  (reg.read(DIG_CAPTURE_SZ));

    VERBOSE_CHECK_EQUAL(expUtpCsrBusy,    actDigUtpCsr);
    VERBOSE_CHECK_EQUAL(expUtpStartAddr,  actDigUtpStartAdr);
    VERBOSE_CHECK_EQUAL(expUtpMultFac0,   actDigUtpMultFac0);
    VERBOSE_CHECK_EQUAL(expUtpMultFac1,   actDigUtpMultFac1);
    VERBOSE_CHECK_EQUAL(expDigCaptureSz, actDigCaptureSz);
  }

  // Check SAIL_STATUS indicates UTP busy
  {
    subTestHeader("check SAIL_STATUS for UTP_READ_RDY and UTP_READ_BUSY");
    IntM1D actSailStatus(ReadRegister(SAIL_STATUS, reg, pinML, (SAIL_STATUS_UTP_READ_RDY | SAIL_STATUS_UTP_READ_BUSY)));
    IntM1D expSailStatus(numPins, isSimMode ? 0 : (SAIL_STATUS_UTP_READ_RDY | SAIL_STATUS_UTP_READ_BUSY));
    VERBOSE_CHECK(checkEqual(pinML, expSailStatus, actSailStatus));
  }

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));

  // Check SAIL_STATUS indicates UTP not busy
  {
    subTestHeader("check SAIL_STATUS UTP_READ_RDY and UTP_READ_BUSY are not asserted");
    IntM1D actSailStatus(ReadRegister(SAIL_STATUS, reg, pinML, (SAIL_STATUS_UTP_READ_RDY | SAIL_STATUS_UTP_READ_BUSY)));
    IntM1D expSailStatus(numPins, 0);
    VERBOSE_CHECK(checkEqual(pinML, expSailStatus, actSailStatus));
  }

  // Check UTP registers set to default
  {
    subTestHeader("check UTP registers at default value");
    IntM1D actDigUtpCsr     (ReadRegister(DIG_UTP_CSR,       reg, pinML));
    IntM1D actDigUtpStartAdr(ReadRegister(DIG_UTP_START_ADR, reg, pinML));
    IntM1D actDigUtpMultFac0(ReadRegister(DIG_UTP_MULT_FAC0, reg, pinML));
    IntM1D actDigUtpMultFac1(ReadRegister(DIG_UTP_MULT_FAC1, reg, pinML));
    IntM1D actDigCaptureSz  (ReadRegister(DIG_CAPTURE_SZ,    reg, pinML));

    IntM1D expDigUtpCsr     (numPins, 0);
    IntM1D expDigUtpStartAdr(numPins, 0);
    IntM1D expDigUtpMultFac0(numPins, 0);
    IntM1D expDigUtpMultFac1(numPins, 0);
    IntM1D expDigCaptureSz  (numPins, 0);

    VERBOSE_CHECK(checkEqual(pinML, expDigUtpCsr,      actDigUtpCsr));
    VERBOSE_CHECK(checkEqual(pinML, expDigUtpStartAdr, actDigUtpStartAdr));
    VERBOSE_CHECK(checkEqual(pinML, expDigUtpMultFac0, actDigUtpMultFac0));
    VERBOSE_CHECK(checkEqual(pinML, expDigUtpMultFac1, actDigUtpMultFac1));
    VERBOSE_CHECK(checkEqual(pinML, expDigCaptureSz,   actDigCaptureSz));
  }

  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test UTP Average
//------------------------------------------------------------------------------
TEST(UtpAverage)
{
  PrintTestName();

  // All tests will use Pins Dig_OddA and Dig_EvenA
  //
  // Pin        SITE_1          SITE_2          SITE_3          SITE_4
  // ---------- --------------  --------------  --------------  --------------
  // Dig_OddA   @Slot0.DIG_1_A  @Slot0.DIG_3_A  @Slot1.DIG_1_A  @Slot1.DIG_3_A
  // Dig_EvenA  @Slot0.DIG_2_A  @Slot0.DIG_4_A  @Slot1.DIG_2_A  @Slot1.DIG_4_A

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  //--------------------------------------------------------------------------
  // Test constants
  const StringS waveNameS("UtpAverage");
  const PinML pinML("Dig_OddA+Dig_EvenA");
  const int numPins(pinML.GetNumPins());
  const double sampleRate(WDSP_DIG_SAMPLE_RATE_DEF);
  const FloatM sampleRateM(sampleRate);
  const FloatM1D Carrier(numPins, 999.0);
  const FloatM1D IF(numPins, 0.0);
  const double maxVoltage = +1.0;
  const double minVoltage = -1.0;

  //--------------------------------------------------------------------------
  // Test variables

  // Subtest enables
  bool utpAverage_CaptureSize_Enable(true);
  utpAverage_CaptureSize_Enable = boolVar("UtpAverage_CaptureSize_Enable", utpAverage_CaptureSize_Enable);

  bool utpAverage_Averages_Enable(true);
  utpAverage_Averages_Enable = boolVar("UtpAverage_Averages_Enable", utpAverage_Averages_Enable);

  bool utpAverage_Loops_Enable(true);
  utpAverage_Loops_Enable = boolVar("UtpAverage_Loops_Enable", utpAverage_Loops_Enable);

  bool utpAverage_Offset_Enable(true);
  utpAverage_Offset_Enable = boolVar("UtpAverage_Offset_Enable", utpAverage_Offset_Enable);

  bool utpAverage_Averages_Loops_Offset_Enable(true);
  utpAverage_Averages_Loops_Offset_Enable = boolVar("UtpAverage_Averages_Loops_Offset_Enable", utpAverage_Averages_Loops_Offset_Enable);

  bool utpAverage_ComplexMod16_Enable(true);
  utpAverage_ComplexMod16_Enable = boolVar("UtpAverage_ComplexMod16_Enable", utpAverage_ComplexMod16_Enable);

  std::stringstream subTestStr;

  // ---------------------------------------------------------------------------
  // Test Initialization
  // ---------------------------------------------------------------------------

#ifdef WDSP_USE_AUTOMARKER // NOTE: to remove after debug
  Core::TesterBus::TesterItf::enableLog();
  AutoMarker UTPA_Marker("TEST(UtpAverage)");
#endif
#ifdef WDSP_TRIGGER_LOG_SNIFF // NOTE: to remove after debug
  VERBOSE(triggerLog(pinML, true));  // enable the trigger log
#endif
  // Enable UTP Sync for the duration of the test
  const bool utpEnable(true);

  // If UTP is enabled need to account for 1 more utp sync in the timeout time.
  // Worse case is we just missed the sync and need to wait until the next UTP period.
  const unsigned utpOverhead(utpEnable ? 1 : 0);

  // Force the driver to call ThreadableReader in sim
  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  // ---------------------------------------------------------------------------
  // Test execution
  // ---------------------------------------------------------------------------

  // -------------------------------------------------------------------------
  subTestStr.str("");
  subTestStr << "Verify Averaging Over Capture Size";
  if(!utpAverage_CaptureSize_Enable)
    std::cout << "Skipping subtest " << subTestStr.str() << std::endl;
  else {
    subTestHeader(subTestStr.str());
    ExecutionTime executionTime(subTestStr.str());

    // Constants
    const unsigned offset(0);
    const unsigned loopCount(1);
    const unsigned utpAverages(1);
    const double tolerance(SEG1::SAIL::DIG_MEMDAT_VAL_LSB);

    std::vector<Sites> sites;
    int numSites;
    const SITE *curSites = utl_Sites::GetActiveSites(numSites);

    if(maxSites == 4) { // "AdapterBoard_wdsp_dig"
      if(numSites == 4) {
        sites.push_back(SITE_1);
        sites.push_back(SITE_1 + SITE_2);
        sites.push_back(SITE_1 + SITE_3);
        sites.push_back(SITE_1 + SITE_2 + SITE_3 + SITE_4);
      }
      else if((numSites == 2) ||(numSites == 3)) {
        // use 2 sets of sites
        // firstActiveSite
        // firstActiveSite + nextActiveSite
        Sites newSites(NO_SITES);
        for (int ii(0); ii<2; ++ii) {
          newSites += curSites[ii];
          sites.push_back(newSites);
        }
      }
      else if(numSites == 1) {
        sites.push_back(utl_Sites::GetFirstActiveSite());
      }
      // NO SITES site loop is NOP (no test).
    }

    // Variables
    std::vector<LoadCapMemArbData> loadCapMemArbDataVec = {
      { +1.0, -1.0, 128 } // Only need 1 voltage for utpAverages = 1, numSamples updated per test
    };

    //--------------------------------------------------------------------------
    for (int i(0); i < 2; ++i) {
      bool isComplex((i == 0) ? false : true);
      UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
      unsigned decimationRatio(isComplex ? 2 : 1);
      UnsignedM decimationRatioM(decimationRatio);

      u_int64_t maxCapture(0);                                                                    //         sim                          hw
      if(isComplex) maxCapture = (isSimMode ? MAX_CAPT_SAMPLES_COMPLEX_SIM : MAX_READ_SAMPLES/2); //  64k (0x10000 =  65536) : 1GB-1 (0x3FFFFFFF = 1073741823)
      else          maxCapture = (isSimMode ? MAX_CAPT_SAMPLES_REAL_SIM    : MAX_READ_SAMPLES);   // 128k (0x20000 = 131072) : 2GB-1 (0x7FFFFFFF = 2147483647)

      //------------------------------------------------------------------------
      for(auto site : sites)
      {
        {
          // Create this code block so that SiteSetRestore destructor
          // restores ActiveSites before calling Initialize.
          // Avoid continue statements in this code block.
          SiteSetRestore siteSetRestore(site);

          int numActiveSites;
          UTL_SiteInfo::GetActiveSites(numActiveSites);

          // Declare M structured variables after SiteSetRestore
          const UnsignedM offsetM(offset);
          const UnsignedM loopCountM(loopCount);
          const UnsignedM utpAveragesM(utpAverages);

          std::vector<PinML> testPinMLs = { "Dig_OddA", "Dig_OddA+Dig_EvenA" };

          //--------------------------------------------------------------------
          for(auto testPinML : testPinMLs) {

            int numTestPins(testPinML.GetNumPins());

            std::set<u_int64_t> captureSizes = { 128, 1024, 16384 };

            //------------------------------------------------------------------
            for (auto captureSize : captureSizes) {

              CHECK(captureSize <= maxCapture);
              u_int64_t readSize = captureSize; // read entire capture with 0 offset

              // Check for sufficient free memory
              int sizeFactor(2); // for FloatM2D averagedDataM2D + FloatM2D dataM2DAct
              std::ostringstream readRawMsg;
              bool doSkipReadRaw(DoSkipReadRaw(numTestPins, readSize, isComplex, sizeFactor, readRawMsg));
              std::cout << readRawMsg.str() << std::endl;
              if(doSkipReadRaw) {
                std::cout << "Skipping readSize " << readSize << std::endl;
              }
              else {
                double timeOutSec(1.25*GetCaptureTime(isComplex, utpAverages+utpOverhead, captureSize, sampleRate)); // 25% greater than expected capture time

                std::stringstream testStr;
                testStr << subTestStr.str()
                        << " isComplex " << isComplex
                        << " numActiveSites " << numActiveSites
                        << " numTestPins " << numTestPins
                        << " readSize " << readSize
                        << " timeOutSec " << timeOutSec;
                if ( isDebug() )
                  std::cout << testStr.str() << std::endl;

                VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, testPinML, BoolM1D(numTestPins, utpEnable)));

                // Downconversion
                if(isComplex) {
                  UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
                  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, testPinML, downConversionStruct));
                }
                else {
                  UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF);
                  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, testPinML, downConversionStruct));
                }

                // DefineWaveform
                DefineWaveform defineWaveform (waveNameS, testPinML, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
                UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

                // Prepare
                VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, testPinML, StringM1D(numTestPins, waveNameS)));
                VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, testPinML, 2));

                // Set timeout
                dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(timeOutSec));

                // Start, Wait, and Stop to set DIG_CAPTURE_CNT
                delayMgr->WaitForSystem();
                BoolM1D actWaitValM1D(numTestPins), expWaitValM1D(numTestPins, false);
                VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, testPinML, 1));
                VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, testPinML, actWaitValM1D));
                VERBOSE_CHECK(checkEqual(testPinML, expWaitValM1D, actWaitValM1D)); // should not timeout
                VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, testPinML, UTL_GENERIC_STRUCT()));

                // Fill capture memory with known values
                loadCapMemArbDataVec[0].numSamples = readSize;
                LoadCaptureMemoryArbitrary loadCaptureMemoryArbitrary(testPinML, loadCapMemArbDataVec, isComplex);
                if(false == loadCaptureMemoryArbitrary.IsError()) {

                  // Get the expected averaged values
                  FloatM2D averagedDataM2D; // size is doubled for complex
                  if(true == AverageArbitraryValues(testPinML, isComplex, loopCount, utpAverages, loadCapMemArbDataVec, averagedDataM2D)) {
                    // ReadRaw and check close
                    for (int pin_index(0); pin_index < numTestPins; ++pin_index) {
                      std::stringstream breakpointStr;
                      breakpointStr << testStr.str() << " pin_index " << pin_index;
                      subTestHeader(breakpointStr.str());
                      FloatM1D dataM1DExp(averagedDataM2D[pin_index].Slice(0, readSize - 1));
                      FloatM2D dataM2DAct(numTestPins, readSize, -999.0);
                      VERBOSE(ReadRaw(testPinML[pin_index], waveform, offsetM, readSize, dataM2DAct, pin_index));
                      VERBOSE_CHECK(checkClosePinM(testPinML[pin_index], dataM1DExp, dataM2DAct[pin_index], tolerance));
                      BREAKPOINT("AfterTest", breakpointStr.str().c_str(), 1);
                    }
                  }
                }
              }
            }
          }
        }
        // Initialize after SiteSetRestore destructor restores ActiveSites
        VERBOSE(InitAtEndOfTestBlock());
      }
    }
  }

  // -------------------------------------------------------------------------
  subTestStr.str("");
  subTestStr << "Verify Averaging Over Averages";
  if(!utpAverage_Averages_Enable)
    std::cout << "Skipping subtest " << subTestStr.str() << std::endl;
  else {
    subTestHeader(subTestStr.str());
    ExecutionTime executionTime(subTestStr.str());

    // Constants
    const unsigned offset(0);
    const UnsignedM offsetM(offset);
    const unsigned loopCount(1);
    const UnsignedM loopCountM(loopCount);
    const double voltageInc = (maxVoltage - minVoltage)/5; // use voltage increment that is unique per subtest
    const double tolerance(SEG1::SAIL::DIG_MEMDAT_VAL_LSB);

    // Variables
    int opVarCaptureSize(128);
    opVarCaptureSize = intVar ("UtpAverage_Averages_CaptureSize", opVarCaptureSize);
    unsigned captureSize(ComputeCaptureSize(false, opVarCaptureSize)); // check for min and mod constraints
    if(captureSize != opVarCaptureSize) {
      std::ostringstream stm;
      stm << "UtpAverage_Averages_CaptureSize " << opVarCaptureSize << " must be greater than 128 and mod 32";
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, stm.str().c_str());
      return;
    }
    if(isSimMode && opVarCaptureSize > MEMDAT_DEPTH_SIM) {
      std::ostringstream stm;
      stm << "UtpAverage_Averages_CaptureSize " << opVarCaptureSize << " must be less than or equal to " << MEMDAT_DEPTH_SIM << " in simulation mode";
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, stm.str().c_str());
      return;
    }

    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, pinML, BoolM1D(numPins, utpEnable)));

    //--------------------------------------------------------------------------
    for (int i(0); i < 2; ++i) {
      bool isComplex((i == 0) ? false : true);
      unsigned ddcFactor(isComplex ? 2 : 1);
      unsigned readSize = captureSize * ddcFactor; // read entire capture with 0 offset
      // Check for sufficient free memory
      int sizeFactor(2); // for FloatM2D averagedDataM2D + FloatM2D dataM2DAct
      std::ostringstream readRawMsg;
      bool doSkipReadRaw(DoSkipReadRaw(numPins, readSize, isComplex, sizeFactor, readRawMsg));
      std::cout << readRawMsg.str() << std::endl;
      if(doSkipReadRaw) {
        std::cout << "Skipping readSize " << readSize << std::endl;
        continue;
      }

      UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
      unsigned decimationRatio(isComplex ? 2 : 1);
      UnsignedM decimationRatioM(decimationRatio);

      // Downconversion
      if(isComplex) {
        UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));
      }
      else {
        UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));
      }

      const unsigned maxAverages(65535);
      std::vector<unsigned> numAverages = { 2, 3, 15, 16, 17, unsigned(maxAverages/captureSize/ddcFactor) };

      //------------------------------------------------------------------------
      for (auto utpAverages : numAverages) {
        UnsignedM utpAveragesM(utpAverages);

        // Build up the loadCapMemArbDataVec
        double progVoltage = minVoltage;
        std::vector<LoadCapMemArbData> loadCapMemArbDataVec;
        LoadCapMemArbData loadCapMemArbData;
        loadCapMemArbData.numSamples = captureSize;
        loadCapMemArbData.holdCount = 4;
        loadCapMemArbData.iStep = +1*SEG1::SAIL::DIG_MEMDAT_VAL_LSB/4.0; // step up
        loadCapMemArbData.qStep = -1*SEG1::SAIL::DIG_MEMDAT_VAL_LSB/4.0; // step down

        for (int j(0); j < utpAverages; ++j) {
          loadCapMemArbData.vi = +progVoltage;
          loadCapMemArbData.vq = -progVoltage;
          loadCapMemArbDataVec.push_back(loadCapMemArbData);
          progVoltage += voltageInc;
          if (progVoltage > 1.0)
            progVoltage -= (maxVoltage - minVoltage);
        }

        // DefineWaveform
        DefineWaveform defineWaveform (waveNameS, pinML, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
        UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

        // Prepare
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

        // Set timeout
        double timeOutSec(1.25*GetCaptureTime(isComplex, utpAverages+utpOverhead, captureSize, sampleRate)); // 25% greater than expected capture time
        dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(timeOutSec));

        // Start, Wait, and Stop to set DIG_CAPTURE_CNT
        delayMgr->WaitForSystem();
        BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
        VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
        VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, pinML, UTL_GENERIC_STRUCT()));

        // Fill capture memory with known values
        LoadCaptureMemoryArbitrary loadCaptureMemoryArbitrary(pinML, loadCapMemArbDataVec, isComplex);
        if(loadCaptureMemoryArbitrary.IsError())
          continue;

        // Get the expected averaged values
        FloatM2D averagedDataM2D; // size is doubled for complex
        if(false == AverageArbitraryValues(pinML, isComplex, loopCount, utpAverages, loadCapMemArbDataVec, averagedDataM2D))
          continue;

        // ReadRaw and check close
        for (int pin_index(0); pin_index < numPins; ++pin_index) {
          std::stringstream breakpointStr;
          breakpointStr << subTestStr.str()
                        << " isComplex " << isComplex
                        << " loopCount " << loopCount
                        << " utpAverages " << utpAverages
                        << " captureSize*ddcFactor " << (captureSize*ddcFactor)
                        << " offset " << offset
                        << " readSize " << readSize
                        << " pin_index " << pin_index;
          subTestHeader(breakpointStr.str());
          FloatM1D dataM1DExp(averagedDataM2D[pin_index].Slice(0, readSize - 1));
          FloatM2D dataM2DAct(numPins, readSize, -999.0);
          VERBOSE(ReadRaw(pinML[pin_index], waveform, offsetM, readSize, dataM2DAct, pin_index));
          // VERBOSE_CHECK(checkClosePinM(pinML[pin_index], dataM1DExp, dataM2DAct[pin_index], tolerance));
          CHECK_CLOSE(dataM1DExp, dataM2DAct[pin_index], tolerance);
          BREAKPOINT("AfterTest", breakpointStr.str().c_str(), 1);
        }
      }
    }
    // put back to initial state, init clk subsystem
    VERBOSE(InitAtEndOfTestBlock());
  }

  // -------------------------------------------------------------------------
  subTestStr.str("");
  subTestStr << "Verify Averaging Over Loop Count";
  if(!utpAverage_Loops_Enable)
    std::cout << "Skipping subtest " << subTestStr.str() << std::endl;
  else {
    subTestHeader(subTestStr.str());
    ExecutionTime executionTime(subTestStr.str());

    // Constants
    const unsigned offset(0);
    const UnsignedM offsetM(offset);
    const double tolerance(SEG1::SAIL::DIG_MEMDAT_VAL_LSB);

    StringS syncTableName("SyncTableNotShared");
    StringS syncRefName  ("SyncRowNotSharedAPins");
    PinML sourcePin      ("SysTrigOutNotSharedA");

    // Variables
    int opVarCaptureSize(128); // Note loops and utpAverages are NOT considered
    opVarCaptureSize = intVar ("UtpAverage_Loops_CaptureSize",  opVarCaptureSize);
    int captureSize(ComputeCaptureSize(true, opVarCaptureSize)); // check for min and mod constraints
    if(captureSize != opVarCaptureSize) {
      std::ostringstream stm;
      stm << "UtpAverage_Loops_CaptureSize " << opVarCaptureSize << " must be greater than 128 and mod 32";
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, stm.str().c_str());
      return;
    }
    if(isSimMode && opVarCaptureSize > MEMDAT_DEPTH_SIM) {
      std::ostringstream stm;
      stm << "UtpAverage_Loops_CaptureSize " << opVarCaptureSize << " must be less than or equal to " << MEMDAT_DEPTH_SIM << " in simulation mode";
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, stm.str().c_str());
      return;
    }
    int utpAverages(2);
    utpAverages = intVar ("UtpAverage_Loops_Averages", utpAverages);
    if(utpAverages < 1) {
      std::ostringstream stm;
      stm << "UtpAverage_Loops_Averages " << utpAverages << " must be greater than 0";
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, stm.str().c_str());
      return;
    }

    UnsignedM utpAveragesM(utpAverages);
    double voltageInc = (maxVoltage - minVoltage)/29; // use voltage increment that is unique per subtest

    //--------------------------------------------------------------------------
    // Test Initialization
    UnitTestSetupObjects syncTableNotShared(syncTableName);
    VERBOSE_CHECK(syncTableNotShared.Valid());

    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, pinML, BoolM1D(numPins, utpEnable)));

    //--------------------------------------------------------------------------
    // Connect triggers
    VERBOSE(SYS.ConnectSyncRef(sourcePin, syncRefName, SYNC_REF_SOURCE_CPU));
    VERBOSE(ConnectTrigger(pinML, syncRefName));

    // for reg.getTag() later during loopcount trigger loop per spr193156
    Resource thcRsrc("IMA0_THC");    
    reg.setResource(thcRsrc);
   
    //--------------------------------------------------------------------------
    for (int i(0); i < 2; ++i) {
      bool isComplex((i == 0) ? false : true);
      unsigned ddcFactor(isComplex ? 2 : 1);
      UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
      unsigned decimationRatio(isComplex ? 2 : 1);
      UnsignedM decimationRatioM(decimationRatio);

      // Downconversion
      if(isComplex) {
        UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));
      }
      else {
        UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));
      }

      const unsigned maxLoops(isSimMode ? 256 : 65535);
      const std::vector<unsigned> numLoops = { 2, 5, 13, maxLoops };

      //------------------------------------------------------------------------
      for (auto loopCount : numLoops) {

        UnsignedM loopCountM(loopCount);
        unsigned readSize = loopCount * captureSize * ddcFactor; // read entire capture with 0 offset
        // Check for sufficient free memory
        int sizeFactor(2); // for FloatM2D averagedDataM2D + FloatM2D dataM2DAct
        std::ostringstream readRawMsg;
        bool doSkipReadRaw(DoSkipReadRaw(numPins, readSize, isComplex, sizeFactor, readRawMsg));
        std::cout << readRawMsg.str() << std::endl;
        if(doSkipReadRaw) {
          std::cout << "Skipping readSize " << readSize << std::endl;
          continue;
        }

        // DefineWaveform
        DefineWaveform defineWaveform (waveNameS, pinML, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
        UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

        // Prepare
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

        // Set timeout
        double timeOutSec(1.25*GetCaptureTime(isComplex, utpAverages+utpOverhead, captureSize, sampleRate)); // 25% greater than expected capture time
        dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(timeOutSec));

        BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);

        // Start to arm the capture
        delayMgr->WaitForSystem();
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));

        // Send the triggers
        const double delayBetweenTriggers(timeOutSec);
        for (int j(0); j < loopCount; ++j) {
          SYS.GenerateTrigger(sourcePin);
          TIME.Wait(delayBetweenTriggers);
          reg.waitForTag(reg.getTag(0));
        }

        // Wait for the capture and check for timeout and Stop
        VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
        VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, pinML, UTL_GENERIC_STRUCT()));

        // Build up the loadCapMemArbDataVec
        std::vector<LoadCapMemArbData> loadCapMemArbDataVec;
        double progVoltage = minVoltage;
        LoadCapMemArbData loadCapMemArbData;
        loadCapMemArbData.numSamples = captureSize;
        for (int j(0); j < utpAverages*loopCount; ++j) { // unique voltages per average and per loop
          loadCapMemArbData.vi = +progVoltage;
          loadCapMemArbData.vq = -progVoltage;
          loadCapMemArbDataVec.push_back(loadCapMemArbData);

          progVoltage += voltageInc;
          if (progVoltage > 1.0)
            progVoltage -= (maxVoltage - minVoltage);
        }

        // Fill capture memory with known values
        LoadCaptureMemoryArbitrary loadCaptureMemoryArbitrary(pinML, loadCapMemArbDataVec, isComplex);
        if(loadCaptureMemoryArbitrary.IsError())
          continue;

        // Get the expected averaged values
        FloatM2D averagedDataM2D; // size is doubled for complex
        if(false == AverageArbitraryValues(pinML, isComplex, loopCount, utpAverages, loadCapMemArbDataVec, averagedDataM2D))
          continue;

        // ReadRaw and check close
        for (int pin_index(0); pin_index < numPins; ++pin_index) {
          std::stringstream breakpointStr;
          breakpointStr << subTestStr.str()
                        << " isComplex " << isComplex
                        << " loopCount " << loopCount
                        << " utpAverages " << utpAverages
                        << " captureSize*ddcFactor " << (captureSize*ddcFactor)
                        << " offset " << offset
                        << " readSize " << readSize
                        << " pin_index " << pin_index;
          subTestHeader(breakpointStr.str());
          FloatM1D dataM1DExp(averagedDataM2D[pin_index].Slice(0, readSize - 1));
          FloatM2D dataM2DAct(numPins, readSize, -999.0);
          VERBOSE(ReadRaw(pinML[pin_index], waveform, offsetM, readSize, dataM2DAct, pin_index));
          VERBOSE_CHECK(checkClosePinM(pinML[pin_index], dataM1DExp, dataM2DAct[pin_index], tolerance));
          BREAKPOINT("AfterTest", breakpointStr.str().c_str(), 1);
        }
      }
    }
    // put back to initial state, init clk subsystem
    VERBOSE(InitAtEndOfTestBlock());
  }

  // -------------------------------------------------------------------------
  subTestStr.str("");
  subTestStr << "Verify Averaging Over Offsets";
  if(!utpAverage_Offset_Enable)
    std::cout << "Skipping subtest " << subTestStr.str() << std::endl;
  else {
    subTestHeader(subTestStr.str());
    ExecutionTime executionTime(subTestStr.str());

    // Constants
    const unsigned utpAverages(1);
    const UnsignedM utpAveragesM(utpAverages);
    const unsigned loopCount = 1;
    const UnsignedM loopCountM(loopCount);
    const double voltageInc = (maxVoltage - minVoltage)/13; // use voltage increment that is unique per subtest
    const double tolerance(SEG1::SAIL::DIG_MEMDAT_VAL_LSB);

    // Variables
    int opVarCaptureSize(1024);
    opVarCaptureSize = intVar ("UtpAverage_Offset_CaptureSize", opVarCaptureSize);
    unsigned captureSize(ComputeCaptureSize(true, opVarCaptureSize)); // check for min and mod constraints
    if(captureSize != opVarCaptureSize) {
      std::ostringstream stm;
      stm << "UtpAverage_Offset_CaptureSize " << opVarCaptureSize << " must be greater than 128 and mod 32";
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, stm.str().c_str());
      return;
    }
    if(isSimMode && opVarCaptureSize > MEMDAT_DEPTH_SIM) {
      std::ostringstream stm;
      stm << "UtpAverage_Offset_CaptureSize " << opVarCaptureSize <<  " must be less than or equal to " << MEMDAT_DEPTH_SIM << " in simulation mode";
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, stm.str().c_str());
      return;
    }

    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, pinML, BoolM1D(numPins, utpEnable)));

    //--------------------------------------------------------------------------
    for (int i(0); i < 2; ++i) {
      bool isComplex((i == 0) ? false : true);
      unsigned ddcFactor(isComplex ? 2 : 1);
      UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
      unsigned decimationRatio(isComplex ? 2 : 1);
      UnsignedM decimationRatioM(decimationRatio);

      struct OffsetReadSize
      {
        unsigned offset, readSize;
      };

      unsigned cs(captureSize); // short name for these structs
      std::vector<OffsetReadSize> offsetReadSizes = {
        {  1, 1 }, {  1, 2 }, {  1, 7 }, {  1, 8 }, {  1, 9 }, {  1, 15 }, {  1, 16 }, {  1, 17 }, {  1, 1+cs/2 }, {  1, cs -2 }, {  1, cs - 1 },
        {  2, 1 }, {  2, 2 }, {  2, 7 }, {  2, 8 }, {  2, 9 }, {  2, 15 }, {  2, 16 }, {  2, 17 }, {  2, 1+cs/2 }, {  2, cs -3 }, {  2, cs - 2 },
        {  3, 1 }, {  3, 2 }, {  3, 7 }, {  3, 8 }, {  3, 9 }, {  3, 15 }, {  3, 16 }, {  3, 17 }, {  3, 1+cs/2 }, {  3, cs -4 }, {  3, cs - 3 },

        {  7, 1 }, {  7, 2 }, {  7, 7 }, {  7, 8 }, {  7, 9 }, {  7, 15 }, {  7, 16 }, {  7, 17 }, {  7, 1+cs/2 }, {  7, cs -8 }, {  7, cs - 7 },
        {  8, 1 }, {  8, 2 }, {  8, 7 }, {  8, 8 }, {  8, 9 }, {  8, 15 }, {  8, 16 }, {  8, 17 }, {  8, 1+cs/2 }, {  8, cs -9 }, {  8, cs - 8 },
        {  9, 1 }, {  9, 2 }, {  9, 7 }, {  9, 8 }, {  9, 9 }, {  9, 15 }, {  9, 16 }, {  9, 17 }, {  9, 1+cs/2 }, {  9, cs-10 }, {  9, cs - 9 },

        { 15, 1 }, { 15, 2 }, { 15, 7 }, { 15, 8 }, { 15, 9 }, { 15, 15 }, { 15, 16 }, { 15, 17 }, { 15, 1+cs/2 }, { 15, cs-16 }, { 15, cs -15 },
        { 16, 1 }, { 16, 2 }, { 16, 7 }, { 16, 8 }, { 16, 9 }, { 16, 15 }, { 16, 16 }, { 16, 17 }, { 16, 1+cs/2 }, { 16, cs-17 }, { 16, cs -16 },
        { 17, 1 }, { 17, 2 }, { 17, 7 }, { 17, 8 }, { 17, 9 }, { 17, 15 }, { 17, 16 }, { 17, 17 }, { 17, 1+cs/2 }, { 17, cs-18 }, { 17, cs -17 },

        { 31, 1 }, { 31, 2 }, { 31, 7 }, { 31, 8 }, { 31, 9 }, { 31, 15 }, { 31, 16 }, { 31, 17 }, { 31, 1+cs/2 }, { 31, cs-32 }, { 31, cs -31 },
        { 32, 1 }, { 32, 2 }, { 32, 7 }, { 32, 8 }, { 32, 9 }, { 32, 15 }, { 32, 16 }, { 32, 17 }, { 32, 1+cs/2 }, { 32, cs-33 }, { 32, cs -32 },
        { 33, 1 }, { 33, 2 }, { 33, 7 }, { 33, 8 }, { 33, 9 }, { 33, 15 }, { 33, 16 }, { 33, 17 }, { 33, 1+cs/2 }, { 33, cs-34 }, { 33, cs -33 },

        { 63, 1 }, { 63, 2 }, { 63, 7 }, { 63, 8 }, { 63, 9 }, { 63, 15 }, { 63, 16 }, { 63, 17 }, { 63, 1+cs/2 }, { 63, cs-64 }, { 63, cs -63 },
        { 64, 1 }, { 64, 2 }, { 64, 7 }, { 64, 8 }, { 64, 9 }, { 64, 15 }, { 64, 16 }, { 64, 17 }, { 64, 1+cs/2 }, { 64, cs-65 }, { 64, cs -64 },
        { 65, 1 }, { 65, 2 }, { 65, 7 }, { 65, 8 }, { 65, 9 }, { 65, 15 }, { 65, 16 }, { 65, 17 }, { 65, 1+cs/2 }, { 65, cs-66 }, { 65, cs -65 },

        {127, 1 }, {127, 2 }, {127, 7 }, {127, 8 }, {127, 9 }, {127, 15 }, {127, 16 }, {127, 17 }, {127, 1+cs/2 }, {127, cs-128}, {127, cs -127},
        {128, 1 }, {128, 2 }, {128, 7 }, {128, 8 }, {128, 9 }, {128, 15 }, {128, 16 }, {128, 17 }, {128, 1+cs/2 }, {128, cs-129}, {128, cs -128},
        {129, 1 }, {129, 2 }, {129, 7 }, {129, 8 }, {129, 9 }, {129, 15 }, {129, 16 }, {129, 17 }, {129, 1+cs/2 }, {129, cs-130}, {129, cs -129},

        { cs-15, 1 }, { cs-15, 2 }, { cs-15, 7 }, { cs-15, 8 }, { cs-15, 9 }, { cs-15, 15-1 }, { cs-15, 15 },
        { cs-16, 1 }, { cs-16, 2 }, { cs-16, 7 }, { cs-16, 8 }, { cs-16, 9 }, { cs-16, 16-1 }, { cs-16, 16 },
        { cs-17, 1 }, { cs-17, 2 }, { cs-17, 7 }, { cs-17, 8 }, { cs-17, 9 }, { cs-17, 17-1 }, { cs-17, 17 },
      };

      for(auto test : offsetReadSizes) {

        int sampleOffset  (test.offset);
        int sampleReadSize(test.readSize);

        if((sampleOffset+sampleReadSize) > captureSize) {
          std::ostringstream stm;
          stm << "offset+readSize (" << sampleOffset << " + " << sampleReadSize << " = " << (sampleOffset+sampleReadSize) << ")"
              << " must be less than or equal to captureSize " << captureSize;
          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, stm.str().c_str());
          continue;
        }

        unsigned readSize(sampleReadSize * ddcFactor);
        // Check for sufficient free memory
        int sizeFactor(2); // for FloatM2D averagedDataM2D + FloatM2D dataM2DAct
        std::ostringstream readRawMsg;
        bool doSkipReadRaw(DoSkipReadRaw(numPins, readSize, isComplex, sizeFactor, readRawMsg));
        std::cout << readRawMsg.str() << std::endl;
        if(doSkipReadRaw) {
          std::cout << "Skipping readSize " << readSize << std::endl;
          continue;
        }

        // Build up the loadCapMemArbDataVec
        std::vector<LoadCapMemArbData> loadCapMemArbDataVec;
        double progVoltage = minVoltage;
        LoadCapMemArbData loadCapMemArbData;
        loadCapMemArbData.numSamples = captureSize;
        loadCapMemArbData.holdCount = 4;
        loadCapMemArbData.iStep = +1*SEG1::SAIL::DIG_MEMDAT_VAL_LSB/4.0; // step up
        loadCapMemArbData.qStep = -1*SEG1::SAIL::DIG_MEMDAT_VAL_LSB/4.0; // step down

        for (int j(0); j < utpAverages; ++j) {
          loadCapMemArbData.vi = +progVoltage;
          loadCapMemArbData.vq = -progVoltage;
          loadCapMemArbDataVec.push_back(loadCapMemArbData);

          progVoltage += voltageInc;
          if (progVoltage > 1.0)
            progVoltage -= (maxVoltage - minVoltage);
        }

        // Downconversion
        if(isComplex) {
          UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));
        }
        else {
          UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF);
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));
        }

        // DefineWaveform
        DefineWaveform defineWaveform (waveNameS, pinML, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
        UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

        // Prepare
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

        // Set timeout
        double timeOutSec(1.25*GetCaptureTime(isComplex, utpAverages+utpOverhead, captureSize, sampleRate)); // 25% greater than expected capture time
        dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(timeOutSec));

        // Start, Wait, and Stop to set DIG_CAPTURE_CNT
        delayMgr->WaitForSystem();
        BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
        VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
        VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, pinML, UTL_GENERIC_STRUCT()));

        // Fill capture memory with known values
        LoadCaptureMemoryArbitrary loadCaptureMemoryArbitrary(pinML, loadCapMemArbDataVec, isComplex);
        if(loadCaptureMemoryArbitrary.IsError())
          continue;

        // Get the expected averaged values
        FloatM2D averagedDataM2D; // size is doubled for complex
        if(false == AverageArbitraryValues(pinML, isComplex, loopCount, utpAverages, loadCapMemArbDataVec, averagedDataM2D))
          continue;

        // ReadRaw and check close
        unsigned offset(sampleOffset * ddcFactor);
        for (int pin_index(0); pin_index < numPins; ++pin_index) {
          std::stringstream breakpointStr;
          breakpointStr << subTestStr.str()
                        << " isComplex " << isComplex
                        << " loopCount " << loopCount
                        << " utpAverages " << utpAverages
                        << " captureSize*ddcFactor " << (captureSize*ddcFactor)
                        << " offset " << offset
                        << " readSize " << readSize
                        << " pin_index " << pin_index;
          subTestHeader(breakpointStr.str());
          FloatM1D dataM1DExp(averagedDataM2D[pin_index].Slice(offset, offset + readSize - 1)); // Get the offset slice
          FloatM2D dataM2DAct(numPins, readSize, -999.0);
          VERBOSE(ReadRaw(pinML[pin_index], waveform, FloatM(offset), readSize, dataM2DAct, pin_index));
          VERBOSE_CHECK(checkClosePinM(pinML[pin_index], dataM1DExp, dataM2DAct[pin_index], tolerance));
          BREAKPOINT("AfterTest", breakpointStr.str().c_str(), 1);
        }
      }
    }
    // put back to initial state, init clk subsystem
    VERBOSE(InitAtEndOfTestBlock());
  }

  // -------------------------------------------------------------------------
  subTestStr.str("");
  subTestStr << "Verify Averaging Over Averages, LoopCount, and Offset";
  if(!utpAverage_Averages_Loops_Offset_Enable)
    std::cout << "Skipping subtest " << subTestStr.str() << std::endl;
  else {
    subTestHeader(subTestStr.str());
    ExecutionTime executionTime(subTestStr.str());

    // Constants
    const unsigned captureSize(isSimMode ? 128 : 1024); // meets min and mod restrictions
    const unsigned sampleOffset(19);
    const int sampleReadSize(isSimMode ? 410 : 3173); // read across a loop boundary
    const unsigned loopCount(7);
    const UnsignedM loopCountM(loopCount);

    const unsigned utpAverages(5);
    const UnsignedM utpAveragesM(utpAverages);
    const double voltageInc = (maxVoltage - minVoltage)/33; // use voltage increment that is unique per subtest
    const double tolerance(SEG1::SAIL::DIG_MEMDAT_VAL_LSB);

    StringS syncTableName("SyncTableNotShared");
    StringS syncRefName  ("SyncRowNotSharedAPins");
    PinML sourcePin      ("SysTrigOutNotSharedA");

    // Build up the loadCapMemArbDataVec
    double progVoltage = minVoltage;
    LoadCapMemArbData loadCapMemArbData;
    loadCapMemArbData.numSamples = captureSize;
    loadCapMemArbData.holdCount = 1;
    loadCapMemArbData.iStep = +4*SEG1::SAIL::DIG_MEMDAT_VAL_LSB; // step up
    loadCapMemArbData.qStep = -8*SEG1::SAIL::DIG_MEMDAT_VAL_LSB; // step down

    //--------------------------------------------------------------------------
    // Test Initialization
    UnitTestSetupObjects syncTableNotShared(syncTableName);
    VERBOSE_CHECK(syncTableNotShared.Valid());

    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, pinML, BoolM1D(numPins, utpEnable)));

    //--------------------------------------------------------------------------
    // Connect triggers
    VERBOSE(SYS.ConnectSyncRef(sourcePin, syncRefName, SYNC_REF_SOURCE_CPU));
    VERBOSE(ConnectTrigger(pinML, syncRefName));

    // for reg.getTag() later during loopcount trigger loop per spr193156
    Resource thcRsrc("IMA0_THC");
    reg.setResource(thcRsrc);
    
    //--------------------------------------------------------------------------
    for (int i(0); i < 2; ++i) {
      bool isComplex((i == 0) ? false : true);
      unsigned ddcFactor(isComplex ? 2 : 1);
      UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
      unsigned decimationRatio(isComplex ? 2 : 1);
      UnsignedM decimationRatioM(decimationRatio);

      // Downconversion
      if(isComplex) {
        UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));
      }
      else {
        UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));
      }

      // DefineWaveform
      DefineWaveform defineWaveform (waveNameS, pinML, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
      UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

      // Prepare
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

      // Set timeout
      double timeOutSec(1.25*GetCaptureTime(isComplex, utpAverages+utpOverhead, captureSize, sampleRate)); // 25% greater than expected capture time
      dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(timeOutSec));

      // Start to arm the capture
      delayMgr->WaitForSystem();
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));

      // Send out a trigger for each loop
      const double delayBetweenTriggers(timeOutSec);
      for (int j(0); j < loopCount; ++j) {
        SYS.GenerateTrigger(sourcePin);
        TIME.Wait(delayBetweenTriggers);
        reg.waitForTag(reg.getTag(0));
      }

      // Wait and Stop to set DIG_CAPTURE_CNT
      BoolM1D actWaitValM1D(numPins, false), expWaitValM1D(numPins, false);
      VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
      VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, pinML, UTL_GENERIC_STRUCT()));

      // Verify that DIG_TRG_SYNC_CNT indicates loopCount
      // if this fails then the delayBetweenTriggers may be too small
      IntM1D trgSyncCnt(ReadRegister(DIG_TRG_SYNC_CNT, reg, pinML));
      if (!isSimMode) {
        VERBOSE_CHECK(checkEqual(pinML, loopCount, trgSyncCnt));
      }

      // Fill capture memory with known values
      std::vector<LoadCapMemArbData> loadCapMemArbDataVec;
      for (int j(0); j < utpAverages*loopCount; ++j) {
        loadCapMemArbData.vi = +progVoltage;
        loadCapMemArbData.vq = -progVoltage;
        loadCapMemArbDataVec.push_back(loadCapMemArbData);
        progVoltage += voltageInc;
        if (progVoltage > 1.0)
          progVoltage -= (maxVoltage - minVoltage);
      }

      LoadCaptureMemoryArbitrary loadCaptureMemoryArbitrary(pinML, loadCapMemArbDataVec, isComplex);
      if(loadCaptureMemoryArbitrary.IsError())
        continue;

      // Get the expected averaged values
      FloatM2D averagedDataM2D; // size is doubled for complex
      if(false == AverageArbitraryValues(pinML, isComplex, loopCount, utpAverages, loadCapMemArbDataVec, averagedDataM2D))
        continue;

      //--------------------------------------------------------------
      // ReadRaw values
      u_int32_t offset(sampleOffset * ddcFactor);
      u_int32_t readSize(sampleReadSize * ddcFactor);

      // Check for sufficient free memory
      int sizeFactor(2); // for FloatM2D averagedDataM2D + FloatM2D dataM2DAct
      std::ostringstream readRawMsg;
      bool doSkipReadRaw(DoSkipReadRaw(numPins, readSize, isComplex, sizeFactor, readRawMsg));
      std::cout << readRawMsg.str() << std::endl;
      if(doSkipReadRaw) {
        std::cout << "Skipping readSize " << readSize << std::endl;
        continue;
      }

      //----------------------------------------------------------
      // pins
      for (int pin_index(0); pin_index < numPins; ++pin_index) {
        std::stringstream breakpointStr;
        breakpointStr << subTestStr.str()
                      << " isComplex " << isComplex
                      << " loopCount " << loopCount
                      << " utpAverages " << utpAverages
                      << " offset " << offset
                      << " readSize " << readSize
                      << " pin_index " << pin_index;

        subTestHeader(breakpointStr.str());

        // Get the expected offset slice
        FloatM1D dataM1DExp(averagedDataM2D[pin_index].Slice(offset, offset + readSize - 1));
        
        // Call ReadRaw with the offset and readSize
        FloatM2D dataM2DAct(numPins, readSize, -999.0);

        // Validate parameters
        unsigned numPointsToRead(0);
        if(ComputeNumPointsToRead(waveform, pinML[pin_index], UnsignedM(offset), readSize, dataM2DAct, numPointsToRead) == true)
          continue;

        VERBOSE(ReadRaw(pinML[pin_index], waveform, FloatM(offset), readSize, dataM2DAct, pin_index));

        // Check the results
        VERBOSE_CHECK(checkClosePinM(pinML[pin_index], dataM1DExp, dataM2DAct[pin_index], tolerance));
        BREAKPOINT("AfterTest", breakpointStr.str().c_str(), 1);
      }
    }
    // put back to initial state, init clk subsystem
    VERBOSE(InitAtEndOfTestBlock());
  }

  // -------------------------------------------------------------------------
  subTestStr.str("");
  subTestStr << "Verify Averaging for Complex Mod 16 Capture Size";

  if(!utpAverage_ComplexMod16_Enable)
    std::cout << "Skipping subtest " << subTestStr.str() << std::endl;
  else {
    subTestHeader(subTestStr.str());
    ExecutionTime executionTime(subTestStr.str());

    // Constants
    const unsigned offset(0);
    const unsigned loopCount(1);
    const double voltageInc = (maxVoltage - minVoltage)/5; // use voltage increment that is unique per subtest
    const double tolerance(SEG1::SAIL::DIG_MEMDAT_VAL_LSB);

    const bool isComplex(true);
    const UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
    const double converterRate(2.4e9);
    const unsigned decimationRatio(12);
    const double sampleRate(converterRate / decimationRatio);
    const unsigned ddcFactor(isComplex ? 2 : 1);

    std::vector<Sites> sites;
    int numSites;
    const SITE *curSites = utl_Sites::GetActiveSites(numSites);

    if(maxSites == 4) { // "AdapterBoard_wdsp_dig"
      if(numSites == 4) {
        sites.push_back(SITE_1);
        sites.push_back(SITE_1 + SITE_2);
        sites.push_back(SITE_1 + SITE_3);
        sites.push_back(SITE_1 + SITE_2 + SITE_3 + SITE_4);
      }
      else if((numSites == 2) ||(numSites == 3)) {
        // use 2 sets of sites
        // firstActiveSite
        // firstActiveSite + nextActiveSite
        Sites newSites(NO_SITES);
        for (int ii(0); ii<2; ++ii) {
          newSites += curSites[ii];
          sites.push_back(newSites);
        }
      }
      else if(numSites == 1) {
        sites.push_back(utl_Sites::GetFirstActiveSite());
      }
      // NO SITES site loop is NOP (no test).
    }

    // Variables
    int opVarCaptureSize(isSimMode ? 16368 : 50000); // is mod 16 but not mod 32
    opVarCaptureSize = intVar ("UtpAverage_ComplexMod16_CaptureSize", opVarCaptureSize);
    unsigned captureSize(ComputeCaptureSize(isComplex, opVarCaptureSize)); // check for min and mod constraints
    if(captureSize != opVarCaptureSize) {
      std::ostringstream stm;
      stm << "UtpAverage_ComplexMod16_CaptureSize " << opVarCaptureSize << " must be greater than 128 and mod 16";
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, stm.str().c_str());
      return;
    }
    unsigned utpAverages(isSimMode ? 4 : 510);
    utpAverages = intVar ("UtpAverage_ComplexMod16_Averages", utpAverages);
    if(isSimMode && (MEMDAT_DEPTH_SIM < (opVarCaptureSize * utpAverages)) ) {
      std::ostringstream stm;
      stm << "UtpAverage_ComplexMod16_CaptureSize " << opVarCaptureSize << " must be less than or equal to " << (MEMDAT_DEPTH_SIM/utpAverages) << " in simulation mode";
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, stm.str().c_str());
      return;
    }

    //--------------------------------------------------------------------------
    {
      u_int64_t maxCapture(0);                                                                    //         sim                          hw
      if(isComplex) maxCapture = (isSimMode ? MAX_CAPT_SAMPLES_COMPLEX_SIM : MAX_READ_SAMPLES/2); //  64k (0x10000 =  65536) : 1GB-1 (0x3FFFFFFF = 1073741823)
      else          maxCapture = (isSimMode ? MAX_CAPT_SAMPLES_REAL_SIM    : MAX_READ_SAMPLES);   // 128k (0x20000 = 131072) : 2GB-1 (0x7FFFFFFF = 2147483647)

      // Build up the loadCapMemArbDataVec
      double progVoltage = minVoltage;
      std::vector<LoadCapMemArbData> loadCapMemArbDataVec;
      LoadCapMemArbData loadCapMemArbData;
      loadCapMemArbData.numSamples = captureSize;
      loadCapMemArbData.holdCount = 4;
      loadCapMemArbData.iStep = +1*SEG1::SAIL::DIG_MEMDAT_VAL_LSB/4.0; // step up
      loadCapMemArbData.qStep = -1*SEG1::SAIL::DIG_MEMDAT_VAL_LSB/4.0; // step down

      for (int j(0); j < utpAverages; ++j) {
        loadCapMemArbData.vi = +progVoltage;
        loadCapMemArbData.vq = -progVoltage;
        loadCapMemArbDataVec.push_back(loadCapMemArbData);
        progVoltage += voltageInc;
        if (progVoltage > 1.0)
          progVoltage -= (maxVoltage - minVoltage);
      }

      //------------------------------------------------------------------------

      for(auto site : sites)
      {
        {
          // Create this code block so that SiteSetRestore destructor
          // restores ActiveSites before calling Initialize.
          // Avoid continue statements in this code block.
          SiteSetRestore siteSetRestore(site);

          int numActiveSites;
          UTL_SiteInfo::GetActiveSites(numActiveSites);

          // Declare M structured variables after SiteSetRestore
          const FloatM    sampleRateM(converterRate);
          const UnsignedM decimationRatioM(decimationRatio);
          const UnsignedM offsetM(offset);
          const UnsignedM loopCountM(loopCount);
          const UnsignedM utpAveragesM(utpAverages);

          std::vector<PinML> testPinMLs = { "Dig_OddA", "Dig_OddA+Dig_EvenA" };

          //--------------------------------------------------------------------
          for(auto testPinML : testPinMLs) {

            int numTestPins(testPinML.GetNumPins());

            //------------------------------------------------------------------

            CHECK(captureSize <= maxCapture);
            u_int64_t readSize = captureSize * ddcFactor; // read entire capture with 0 offset

            // Check for sufficient free memory
            int sizeFactor(2); // for FloatM2D averagedDataM2D + FloatM2D dataM2DAct
            std::ostringstream readRawMsg;
            bool doSkipReadRaw(DoSkipReadRaw(numTestPins, readSize, isComplex, sizeFactor, readRawMsg));
            std::cout << readRawMsg.str() << std::endl;
            if(doSkipReadRaw) {
              std::cout << "Skipping readSize " << readSize << std::endl;
            }
            else {
              double timeOutSec(1.25*GetCaptureTime(isComplex, utpAverages+utpOverhead, captureSize, sampleRate)); // 25% greater than expected capture time

              std::stringstream testStr;
              testStr << subTestStr.str()
                      << " isComplex " << isComplex
                      << " numActiveSites " << numActiveSites
                      << " numTestPins " << numTestPins
                      << " captureSize " << captureSize
                      << " readSize " << readSize
                      << " timeOutSec " << timeOutSec;
              if ( isDebug() )
                std::cout << testStr.str() << std::endl;

              VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, testPinML, BoolM1D(numTestPins, utpEnable)));

              // Downconversion
              if(isComplex) {
                UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
                VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, testPinML, downConversionStruct));
              }
              else {
                UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF);
                VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, testPinML, downConversionStruct));
              }

              // DefineWaveform
              DefineWaveform defineWaveform (waveNameS, testPinML, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
              UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

              // Prepare
              VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, testPinML, StringM1D(numTestPins, waveNameS)));
              VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, testPinML, 2));

              // Set timeout
              dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(timeOutSec));

              // Start, Wait, and Stop to set DIG_CAPTURE_CNT
              delayMgr->WaitForSystem();
              BoolM1D actWaitValM1D(numTestPins), expWaitValM1D(numTestPins, false);
              VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, testPinML, 1));
              VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, testPinML, actWaitValM1D));
              VERBOSE_CHECK(checkEqual(testPinML, expWaitValM1D, actWaitValM1D)); // should not timeout
              VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, testPinML, UTL_GENERIC_STRUCT()));

              // Fill capture memory with known values
              LoadCaptureMemoryArbitrary loadCaptureMemoryArbitrary(testPinML, loadCapMemArbDataVec, isComplex);
              if(false == loadCaptureMemoryArbitrary.IsError()) {

                // Get the expected averaged values
                FloatM2D averagedDataM2D; // size is doubled for complex
                if(true == AverageArbitraryValues(testPinML, isComplex, loopCount, utpAverages, loadCapMemArbDataVec, averagedDataM2D)) {
                  // ReadRaw and check close
                  for (int pin_index(0); pin_index < numTestPins; ++pin_index) {
                    std::stringstream breakpointStr;
                    breakpointStr << testStr.str() << " pin_index " << pin_index;
                    subTestHeader(breakpointStr.str());
                    FloatM1D dataM1DExp(averagedDataM2D[pin_index].Slice(0, readSize - 1));
                    FloatM2D dataM2DAct(numTestPins, readSize, -999.0);
                    VERBOSE(ReadRaw(testPinML[pin_index], waveform, offsetM, readSize, dataM2DAct, pin_index));
                    VERBOSE_CHECK(checkClosePinM(testPinML[pin_index], dataM1DExp, dataM2DAct[pin_index], tolerance));
                    BREAKPOINT("AfterTest", breakpointStr.str().c_str(), 1);
                  }
                }
              }
            }
          }
        }
        // Initialize after SiteSetRestore destructor restores ActiveSites
        VERBOSE(InitAtEndOfTestBlock());
      }
    }
  }

#ifdef WDSP_TRIGGER_LOG_SNIFF // NOTE: to remove after debug
  VERBOSE(triggerLog(pinML, false));  // disable the trigger log
#endif
#ifdef WDSP_USE_AUTOMARKER // NOTE: to remove after debug
  LTXC::Core::TesterBusIf().disableLog();
#endif
  // -------------------------------------------------------------------------
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test UTP Average execution times
//------------------------------------------------------------------------------
TEST(UtpAverageTestTimes)
{
  PrintTestName();

  //--------------------------------------------------------------------------
  // Test constants
  const StringS waveNameS("UtpAverageTestTimes");
  const PinML pinML("Dig_OddA+Dig_EvenA");
  const std::vector<std::string> pinNames = { "Dig_OddA", "Dig_OddA+Dig_EvenA" };
  const unsigned loopCount(1);
  const UnsignedM loopCountM(loopCount);
  const unsigned decimationRatio(1);
  const UnsignedM decimationRatioM(decimationRatio);
  const double sampleRate(WDSP_DIG_SAMPLE_RATE_DEF);
  const FloatM sampleRateM(sampleRate);
  const bool isComplex(false);
  const UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);

  StringS syncTableName("SyncTableNotShared");
  StringS syncRefName  ("SyncRowNotSharedAPins");
  PinML sourcePin      ("SysTrigOutNotSharedA");

  //--------------------------------------------------------------------------
  // Test Variables
  int numReadRaws(5);
  numReadRaws = intVar ("UtpAverageTestTimes_NumReadRaws", numReadRaws);
  if(numReadRaws < 1) {
    std::ostringstream stm;
    stm << "UtpAverageTestTimes_NumReadRaws " << numReadRaws << " must be greater than 0";
    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, stm.str().c_str());
    return;
  }

  struct TestTimeStruct
  {
    unsigned averages;
    std::vector<double> captureSizes;
  };

  // ---------------------------------------------------------------------------
  // Test Initialization
  // ---------------------------------------------------------------------------

  // Force the driver to call ThreadableReader in sim
  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  // ---------------------------------------------------------------------------
  // Test execution
  // ---------------------------------------------------------------------------

  {
    //--------------------------------------------------------------------------
    std::stringstream subTestStr;
    subTestStr << "Measure test times with no offsets";
    subTestHeader(subTestStr.str());

    // Constants
    const int memOffset(0);

    const std::vector<TestTimeStruct> testTimeStructs = {
      {   1, { 128, 1e3, 10e3, 100e3, 1e6, 10e6, 100e6, 1e9 } },
      {   2, { 128, 1e3, 10e3, 100e3, 1e6, 10e6, 100e6, 1e9 } },
      {  16, { 128, 1e3, 10e3, 100e3, 1e6, 10e6, 100e6 } },
      { 100, { 128, 1e3, 10e3, 100e3, 1e6, 10e6 } },
      {1000, { 128, 1e3, 10e3, 100e3, 1e6} }
    };

    //--------------------------------------------------------------------------
    for (auto pinName : pinNames) {
      const UTL::PinML &pinML(pinName.c_str());
      const int numPins(pinML.GetNumPins());

      //------------------------------------------------------------------------
      for(auto testTimeStruct : testTimeStructs) {
        const unsigned utpAverages(testTimeStruct.averages);
        const UnsignedM utpAveragesM(utpAverages);
        const auto captureSizes(testTimeStruct.captureSizes);

        //----------------------------------------------------------------------
        for(auto captureSize : captureSizes) {

          captureSize = ComputeCaptureSize(isComplex, captureSize);  // coerce value to conform to modulus requirement
          if(isSimMode && (captureSize > MEMDAT_DEPTH_SIM))
            continue;

          u_int64_t readSize = captureSize; // read entire real capture with 0 offset
          readSize = std::min(MAX_READ_SAMPLES, readSize); // Constrain to structured variable limit

          // Check for sufficient free memory
          int sizeFactor(1); // for FloatM2D dataM2DAct
          std::ostringstream readRawMsg;
          bool doSkipReadRaw(DoSkipReadRaw(numPins, readSize, isComplex, sizeFactor, readRawMsg));
          std::cout << readRawMsg.str() << std::endl;
          if(doSkipReadRaw) {
            std::cout << "Skipping readSize " << readSize << std::endl;
            continue;
          }

          // DefineWaveform
          DefineWaveform defineWaveform (waveNameS, pinML, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
          UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

          // Prepare
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

          // Set timeout
          double timeOutSec = 1.25*GetCaptureTime(isComplex, utpAverages, captureSize, sampleRate); // 25% greater than expected capture time
          dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

          // Start, Wait, and Stop to set DIG_CAPTURE_CNT
          delayMgr->WaitForSystem();
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
          BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
          VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
          VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, pinML, UTL_GENERIC_STRUCT()));

          // No need for LoadCaptureMemoryArbitrary since we are not going to check the captured values

          // Measure ReadRaw test time
          std::stringstream ss;
          ss << "UtpAverageTestTimes with no offsets"
             << " numPins " << numPins
             << " numReadRaws " << numReadRaws
             << " utpAverages " << utpAverages
             << " captureSize " << captureSize
             << " timeOutSec " << timeOutSec;

          TestTimeHelper testTimeHelper(ss.str());
          FloatM2D dataM2DAct(numPins, captureSize, -999.0);
          for(unsigned readRawCount(0); readRawCount < numReadRaws; ++readRawCount) {
            testTimeHelper.StartTimer();
            for (int pin_index(0); pin_index < numPins; ++pin_index) {
              VERBOSE(ReadRaw(pinML[pin_index], waveform, memOffset, captureSize, dataM2DAct, -1));
            }
            testTimeHelper.StopTimer();
          }
          testTimeHelper.Display();
        }
      }
    }
    // put back to initial state
    VERBOSE(InitAtEndOfTestBlock());
  }

  {
    //--------------------------------------------------------------------------
    std::stringstream subTestStr;
    subTestStr << "Measure test times with offsets";
    subTestHeader(subTestStr.str());

    // Constants
    const std::vector<double> memOffsets = { 5, 12, 19, 72 }; // odd, even, <16, >16

    // CaptureSizes  // not mod 16, odd and even
    const std::vector<TestTimeStruct> testTimeStructs = {
      {   1, { 1e3+3, 1e3+6, 10e3+3, 10e3+6 } },
      {   2, { 1e3+3, 1e3+6, 10e3+3, 10e3+6 } },
      {  16, { 1e3+3, 1e3+6, 10e3+3, 10e3+6 } },
      { 100, { 1e3+3, 1e3+6, 10e3+3, 10e3+6 } },
      {1000, { 1e3+3, 1e3+6, 10e3+3, 10e3+6 } }
    };

    //--------------------------------------------------------------------------
    for (auto pinName : pinNames) {
      const UTL::PinML &pinML(pinName.c_str());
      int numPins(pinML.GetNumPins());

      //------------------------------------------------------------------------
      for(auto testTimeStruct : testTimeStructs) {
        unsigned utpAverages(testTimeStruct.averages);
        UnsignedM utpAveragesM(utpAverages);
        std::vector<double> captureSizes(testTimeStruct.captureSizes);

        //----------------------------------------------------------------------
        for(auto captureSize : captureSizes) {

          if(isSimMode && (captureSize > MEMDAT_DEPTH_SIM))
            continue;

          //--------------------------------------------------------------------
          for(auto memOffset : memOffsets) {

            // DefineWaveform
            uint64_t points = ComputeCaptureSize(isComplex, captureSize+memOffset);  // coerce value to conform to modulus requirement
            DefineWaveform defineWaveform (waveNameS, pinML, points, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
            UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

            // Prepare
            VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
            VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

            // Set timeout
            double timeOutSec = 1.25*GetCaptureTime(isComplex, utpAverages, points, sampleRate); // 25% greater than expected capture time
            dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

            // Start, Wait, and Stop to set DIG_CAPTURE_CNT
            delayMgr->WaitForSystem();
            VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
            BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
            VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
            VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
            VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, pinML, UTL_GENERIC_STRUCT()));

            // No need for LoadCaptureMemoryArbitrary since we are not going to check the captured values

            // Measure ReadRaw test time
            std::stringstream ss;
            ss << "UtpAverageTestTimes with offsets"
               << " numPins " << numPins
               << " numReadRaws " << numReadRaws
               << " utpAverages " << utpAverages
               << " memOffset " << memOffset
               << " captureSize " << captureSize
               << " timeOutSec " << timeOutSec;

            TestTimeHelper testTimeHelper(ss.str());
            FloatM2D dataM2DAct(numPins, captureSize, -999.0);
            for(unsigned readRawCount(0); readRawCount < numReadRaws; ++readRawCount) {
              testTimeHelper.StartTimer();
              for (int pin_index(0); pin_index < numPins; ++pin_index) {
                VERBOSE(ReadRaw(pinML[pin_index], waveform, memOffset, captureSize, dataM2DAct, -1));
              }
              testTimeHelper.StopTimer();
            }
            testTimeHelper.Display();
          }
        }
      }
    }
    // put back to initial state
    VERBOSE(InitAtEndOfTestBlock());
  }

  // Disconnect triggers
  VERBOSE(DisconnectTrigger(pinML, DSP_TRIGGER_START));
  VERBOSE(SYS.DisconnectSyncRef(sourcePin));

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Verify Phase Alignment across 4 channels
//------------------------------------------------------------------------------
TEST(PhaseAlignmentSysRef)
{
  PrintTestName();

  // This test requires both segments of a Wdsp board to be active. If either
  // one is not active, skip this test
  int numSites;
  uint16_t siteMask(0);
  const SITE *curSites = utl_Sites::GetActiveSites(numSites);
  for (int i(0); i < numSites; ++i) {
    std::cout << "curSites[i]: " << curSites[i] << std::endl;
    switch(curSites[i]) {
      case SITE_1:
        siteMask |= 0x1;
        break;
      case SITE_2:
        siteMask |= 0x2;
        break;
      case SITE_3:
        siteMask |= 0x4;
        break;
      case SITE_4:
        siteMask |= 0x8;
        break;
    }
  }

  // From HUT Adapterboard:
  // Site1 = Wdsp @Slot0 Seg 0
  // Site2 = Wdsp @Slot0 Seg 1
  // Site3 = Wdsp @Slot1 Seg 0
  // Site4 = Wdsp @Slot1 Seg 1
  // 0x3 = Sites 1 and 2 are active
  // 0xc = Sites 3 and 4 are active
  // 0xf = Sites 1,2,3,4 are active
  bool skipTest(true);
  if((siteMask == 0x3) || (siteMask == 0xc) || (siteMask == 0xf))
    skipTest = false;

  if(skipTest) {
    std::cout << "Skipping TEST(PhaseAlignmentSysRef)... Requires both segments of a Wdsp to be selected." << std::endl;
    return;
  }
    
  struct PhaseFrequencyTestStruct
  {
    unsigned WindowSamples;
    unsigned Decimation;
    double ConverterRate;
    bool     NcoOn;
    double   NcoFreq;

    // Constructor
    PhaseFrequencyTestStruct(unsigned WindowSamples,
                             unsigned Decimation,
                             double ConverterRate,
                             bool NcoOn,
                             double NcoFreq) :
      WindowSamples(WindowSamples),
      Decimation(Decimation),
      ConverterRate(ConverterRate),
      NcoOn(NcoOn),
      NcoFreq(NcoFreq)
    {}
  };

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

  // To force WDSP_DIG_PR_WAVEFORM_DATA::Read into non-sim logic
  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  // Reference http://pdeng.ltx.com/projects/swordfish/phase3-design/System/Sprint_Notes/Sysref_Align_Hut_PeterBen.docx
  // This HUT will use the 100MHz square wave generator from the WDSPD.
  // We'll be using small decimations (1, 2 and 3). This allows high analog
  // bandwidth so that the square edges stay sharp. It also allows the fast
  // sample rates, which make it easier to find the rising edge of a square wave.
  // The reason we are using multiple decimations is to stress the alignment circuits more.
  // SPR 182404 updated the test to add changing decimation but keeping same converter rate
  // so added the sequence decimation 3,12,3,2,8,2.
  // The updated document (Sysref_Align_Hut_PeterBen.docx) is attached to SPR 182404

  std::vector<PhaseFrequencyTestStruct> phaseFrequencyTestStruct = {
    // WindowSamples  Decimation  ConverterRate  NcoOn  NcoFreq
    // -------------  ----------  -------------  -----  -------
#if 0
    // Add scenarios to isolate behavior at decimation changes from 12 -> 6 -> 3 -> 6 -> 12
    {            360,         12,   2.6873129e9, false,  0.0    },
    {            360,          6,   2.6873129e9, false,  0.0    },
    {            360,          3,   2.6873129e9, false,  0.0    },
    {            360,          6,   2.6873129e9, false,  0.0    },
    {            360,         12,   2.6873129e9, false,  0.0    },
    // End of block of decimation changes to investigate PhaseAlignmentSysRef behavior
#endif
#if 0
    // Add scenarios to isolate behavior at decimation changes from 3 -> 6 -> 12 -> 6 -> 3
    {            360,          3,   2.6873129e9, false,  0.0    },
    {            360,          6,   2.6873129e9, false,  0.0    },
    {            360,         12,   2.6873129e9, false,  0.0    },
    {            360,          6,   2.6873129e9, false,  0.0    },
    {            360,          3,   2.6873129e9, false,  0.0    },
    // End of block of decimation changes to investigate PhaseAlignmentSysRef behavior
#endif
    {            360,          1,   2.0510305e9, false,  0.0    },
    {            360,          1,   2.3070911e9, false,  0.0    },
    {            360,          1,   2.4474341e9, false,  0.0    },
    {            360,          2,   2.4192123e9, false,  0.0    },
    {            360,          1,   2.1293137e9, false,  0.0    },
    {            360,          2,   2.0414347e9, false,  0.0    },
    {            360,          2,   2.2535759e9, false,  0.0    },
    {            360,          2,   2.4616771e9, false,  0.0    },
    {            360,          3,   2.0737983e9, false,  0.0    },
    {            360,          2,   2.1899789e9, false,  0.0    },
    {            360,          3,   2.5838379e9, false,  0.0    },
    {            360,          1,   2.3737167e9, false,  0.0    },
    {            360,          3,   2.6615953e9, false,  0.0    },
    {            360,          3,   2.4474341e9, false,  0.0    },
    {            360,          3,   2.6873129e9, false,  0.0    },
    {            360,         12,   2.6873129e9, false,  0.0    },
    {            360,          3,   2.6873129e9, false,  0.0    },
    {            360,          2,   2.4616771e9, false,  0.0    },
    {            360,          8,   2.4616771e9, false,  0.0    },
    {            360,          2,   2.4616771e9, false,  0.0    },
    {            360,          8,   1.9990005e9, false,  0.0    },
    {            360,          8,   1.9990005e9, true,  50.0e6  },
    {            360,         16,   1.9990005e9, true,  50.0e6  },
   };

  // Constants and variables for all sub tests
  PinML pinML(Dig_OddA+Dig_EvenA); // Must be in this order so ch1 of the board is 1st.
  int numPins(pinML.GetNumPins());
  int numAllPins(allDigPins.GetNumPins());
  unsigned offset(0);
  UnsignedM offsetM(offset);
  const utl_IPinML ipins = UTL_GetInternalPinML(pinML);
  Core::Resource pinRsrc(ipins.GetFilteredTesterBusResource());

  double inputFreq(100.0e6);            // 100MHz clock freq used as input.
  double tolerance(1e-9);               // from HUT doc.
  double testTolerance(2 * tolerance);  // +- tolerance gives 2x tolerance
  unsigned numSamples(10000);
  unsigned numExecutions(20);           // arbit, identifying number of times frequency decimation set is executed
  unsigned maxAttemptsPerExecution(10); // Try to get a capture that is outside the hysteresis zone.
  unsigned utpAverages(1);

#ifdef WDSP_USE_AUTOMARKER // NOTE: to remove after debug
  Core::TesterBus::TesterItf::enableLog();
  AutoMarker PASR_Marker("TEST(PhaseAlignmentSysRef)");
#endif
#ifdef WDSP_TRIGGER_LOG_SNIFF // NOTE: to remove after debug
  VERBOSE(triggerLog(pinML, true));  // enable the trigger log
#endif

  // Disable UTP Sync for the duration of the test
  const bool utpEnable(false);
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, pinML, BoolM1D(numPins, utpEnable)));

  // If UTP is enabled need to account for 1 more utp sync in the timeout time.
  // Worse case is we just missed the sync and need to wait until the next UTP period.
  const unsigned utpOverhead(utpEnable ? 1 : 0);

  // Connect 100MHz internal test waveform
  InternalTestWaveform internalTestWaveform(hwc, pinRsrc); // Destructor disables it.

  // Program fir filter to reduce ADC Input.
  // This is suppose to persist until a PR_INITIALIZE at end of test.
  const unsigned arrSize(WDSP_DIG_FIR_FILTER_SAMPLES); // 48 coefficients per pin.
  FloatM2D dataM2DSet(numPins,arrSize);
  for(utl_IPinMLIter pItr = ipins.Begin(); !pItr.End(); ++pItr) {
    SITE site((*pItr).GetSite());
    int pinIndex((*pItr).GetPinIndex());
    for(unsigned idx=0; idx < arrSize; ++idx) {
      dataM2DSet[site][pinIndex][idx] = intToDouble(firCoeffSet5[idx]);
    }
  }

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER, pinML, BoolM1D(numPins, true)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER_LOAD, pinML, dataM2DSet));

  // Set the 2nd Ch of each segment to catch falling edge.
  BoolM1D sampleRisingEdgeM1D(numPins, true);
  utl_IPinMLIter pinItr;
  utl_IRWBoolM1DIter edgeItr(sampleRisingEdgeM1D, pinItr);

  // If WDSP/D then Ch2/Ch4 are inverted using the 100MHz clk.
  // Need to set Ch2/Ch4 values to false. (Ch1 - Ch4)
  for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
    int channel((*pinItr).GetBoardChannel());
    if ((channel % 2) == 0) {
      *edgeItr = false;
    }
  }

  MapFreqToChanToTimeArr mapFreqToChanToTimeArr; // map to hold all time values per channel per freq.
  MapChannelToSlotCh mapChannelToSlotCh;         // map to hold slot/channel per flattend channel.
  MapFreqToSampleModuloTime mapFreqToSampleModuloTime;  // map to hold sorted time samples per freq.

  for (int ii(0); ii < numExecutions; ++ii) {

    // Execute the tests
    unsigned freqNum(0);
    for(auto test : phaseFrequencyTestStruct) {

      unsigned decimationRatio(test.Decimation);
      unsigned windowSamples(test.WindowSamples);
      double converterRate(test.ConverterRate);
      bool ncoOn(test.NcoOn);
      double ncoFreq(test.NcoFreq);

      // DefineWaveform
      bool isComplex(ncoOn);
      UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
      unsigned newCaptureSize(ComputeCaptureSize(isComplex, numSamples));
      StringS waveNameS("PhaseAlignmentSysRef");
      FloatM sampleRateM(converterRate);
      UnsignedM decimationRatioM(decimationRatio);
      UnsignedM utpAveragesM(utpAverages);
      UnsignedM loopCountM(1);
      DefineWaveform defineWaveform (waveNameS, pinML, newCaptureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
      UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));
      if (waveform == NULL) {
        CHECK(waveform != NULL);
      }

      // Program and connect NCO
      if (ncoOn) {
        FloatM1D Carrier(numPins, ncoFreq);
        FloatM1D IF     (numPins, 0.0);
        UTL_DSP_DOWNCONVERSION_STRUCT st(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, st));
      }

      // Set timeout
      double timeOutSec(1.25*GetCaptureTime(isComplex, utpAverages+utpOverhead, newCaptureSize, converterRate/decimationRatio)); // 25% greater than expected capture time
      dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

      if(isSimMode) {
        if (newCaptureSize > MEMDAT_DEPTH_SIM) {
          newCaptureSize = MEMDAT_DEPTH_SIM;
        }
        // On WDSP/D the ADC_INVERT bit is set so the test clk will be inverted on ch2 vs ch1.
        bool invertTestClk100MHz(true);
        FloatM1D freqM1D (numAllPins, ncoOn ? inputFreq - ncoFreq : inputFreq); // input freq to capture
        FloatM1D scaleM1D(numAllPins, 0.3);   // scale for sim
        if (ncoOn)
          VERBOSE(LoadCaptureMemoryComplex loadCaptureMemoryComplex(newCaptureSize, test.Decimation, converterRate, freqM1D, scaleM1D));
        else
          VERBOSE(LoadCaptureMemorySquare loadCaptureMemorySquare(newCaptureSize, decimationRatio, converterRate, freqM1D, scaleM1D, invertTestClk100MHz));
      }

      std::stringstream subTestStr;
      subTestStr << " freqNum: " << freqNum << " execution number: " << ii
                 << " converterRate: " << converterRate << " decimation: " << decimationRatio
                 << " windowSamples: " << windowSamples << " numSamples: " << numSamples << " ncoOn: " << ncoOn;
      subTestHeader(subTestStr.str());
#ifdef WDSP_USE_AUTOMARKER
      PASR_Marker.appendMsg(subTestStr.str());
#endif

      // Sort capture time to fit in 10ns or 20ns period
      std::vector<periodPair> vecSampleModuloTime;
      double modulo(ncoOn ? 1.0/(inputFreq - ncoFreq) : 1.0/inputFreq); // Either input - ncoFreq period or 100Mhz clock period
      vecSampleModuloTime.reserve(numSamples);
      SortCaptureTimeModulo(vecSampleModuloTime, mapFreqToSampleModuloTime, decimationRatio, converterRate, modulo, numSamples, freqNum);

      // Prepare
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

      delayMgr->WaitForSystem();

      unsigned numExecutionAttempts(0);
      bool executionOK(false);

      while (!executionOK) {
        // Start, Wait, and Stop
        BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
        VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
        VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

        // Check that overrange is not set
        BoolM1D overrangeM1D(numPins);
        BoolM1D overrangeSimValueM1D(numPins, false);
        VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_OVERRANGE_FLAG, pinML, overrangeM1D, overrangeSimValueM1D));
        VERBOSE_CHECK(checkEqual(pinML, false, overrangeM1D));

        unsigned captureMemSize(numSamples * (ncoOn ? 2 : 1));
        FloatM2D dataM2DAct(numPins, captureMemSize, -999.0);
        FloatM1D sortedTimeM1D(numSamples, 0);
        FloatM1D sortedValueM1D(numSamples, -999.0);

        bool foundEdge(true);
        for (int pin_index(0); pin_index < numPins; ++pin_index) {
          VERBOSE(ReadRaw(pinML[pin_index], waveform, offsetM, captureMemSize, dataM2DAct, pin_index));
          SortM2DCaptureOrder(pin_index, dataM2DAct, vecSampleModuloTime, numSamples, sortedTimeM1D, sortedValueM1D, ii, converterRate, decimationRatio, freqNum, ncoOn);
          bool foundRisingEdge = GetChannelRisingEdgeTime(pinML[pin_index], pin_index, sortedTimeM1D, sortedValueM1D, numSamples, windowSamples, mapFreqToChanToTimeArr, mapChannelToSlotCh, sampleRisingEdgeM1D, converterRate, decimationRatio, numPins, numExecutions, ii, numExecutionAttempts, freqNum, ncoOn);
          if (false == foundRisingEdge) {
            (foundEdge = false);
          }
          BREAKPOINT("AfterTest", "SortM2DCaptureOrder", 1);
        }

        // Check if we have to rerun capture
        if ( false == foundEdge) {
          if (numExecutionAttempts < maxAttemptsPerExecution) {
            ++numExecutionAttempts;
          }
          else {
            VERBOSE_CHECK(numExecutionAttempts < maxAttemptsPerExecution);
            std::cout << "freqNum:" << freqNum << " executionNum:" << ii << " numExecutionAttempts:" << numExecutionAttempts << " failed to capture rising edge." << std::endl;
            executionOK = true; // quit trying executions
          }
        }
        else {
          executionOK = true; // found rising edge in this execution, quit trying.
        }
      }

      // Disable Nco
      if (ncoOn) {
        FloatM1D Carrier(numPins, ncoFreq);
        FloatM1D IF     (numPins, 0.0);
        UTL_DSP_DOWNCONVERSION_STRUCT st(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, st));
      }
      ++freqNum;
    }
  }

  // Now check results for each converterRate
  for (MapFreqToChanToTimeArr::iterator it(mapFreqToChanToTimeArr.begin()); it != mapFreqToChanToTimeArr.end(); ++it) {

    // Find which phaseFrequencyTestStruct we started from, with freqNum.
    // freqNum is the key to the mapFreqToChanToTimeArr map.

    PhaseFrequencyTestStruct &curFreqStruct(phaseFrequencyTestStruct[it->first]);
    double converterRate(curFreqStruct.ConverterRate);
    unsigned decimation (curFreqStruct.Decimation);
    bool ncoOn(curFreqStruct.NcoOn);
    double ncoFreq(curFreqStruct.NcoFreq);

    // Compare delta of Ch1 to Ch2 for each execution are within limits for each set of converterRates.
    // Compare delta of Ch1 to Ch3 for each execution are within limits for each set of converterRates.
    // Compare delta of Ch1 to Ch4 for each execution are within limits for each set of converterRates.
    const unsigned numChannelsPerBrd(4);
    for (utl_IPinMLIter pinItr(ipins.Begin()); !pinItr.End(); ++pinItr) {
      utl_PinSRec const &pinSRec(*pinItr);
      SITE site(pinSRec.GetSite());
      int pinIndex(pinSRec.GetPinIndex());
      int s_chan(pinSRec.GetBoardChannel());

      // will display data in terms of slot/channel as defined above from PinSRec.
      // But the data is stored in MapChannelToTimeArr as continuous channels 1-8 for 2 boards.
      // Need variable channel to look into MapChannelToTimeArr and that channel is 1 -8.

      unsigned channel(((site - 1) * numPins) + (pinIndex + 1)); // Same as in GetChannelRisingEdgeTime

      // Do all the checks based off of the first channel of the board.
      if (s_chan == 1) {
        // std::cout << "Test rising edge times for Slot " << slot << " channels 1 thru 4" << std::endl;
        MapChannelToTimeArr &mapChannelToTimeArr = it->second;
        std::vector<double> &ch1_Times(mapChannelToTimeArr[channel]);
        double squareWavePeriod(ncoOn ? 1.0/(inputFreq - ncoFreq) : 1.0/inputFreq); // Either input - ncoFreq period or 100Mhz clock period

        for (unsigned ii(1); ii < numChannelsPerBrd; ++ii) {

          double min(DBL_MAX), max(-DBL_MAX);
          std::vector<double>diffArr;
          diffArr.reserve(numExecutions);
          std::vector<double> & testCh_Times(mapChannelToTimeArr[channel + ii]);
          double limitToEdgeOfPeriod(squareWavePeriod - testTolerance);

          for (size_t jj(0); jj < numExecutions; ++jj) {

            // calculate the delta
            double diff(ch1_Times[jj] - testCh_Times[jj]);

            if (diff < 0) {
              diff += squareWavePeriod;
            }

            // If either edge is near the 10ns boundary then the diff will be close to 10ns
            // because one edge is on the 0ns boundary of the period and the other edge is near the
            // 10ns boundary of the period.
            // Adjust the diff by subtracting 1 period from it (10ns).

            if (diff >= limitToEdgeOfPeriod) {
              diff -= squareWavePeriod;
            }
            diffArr[jj] = diff;

            // Now get min/max of diffs
            if (min > diff)
              min = diff;
            if (max < diff)
              max = diff;
          }

          // Check tolerance
          if ((max - min) > testTolerance) {
            for (size_t jj(0); jj < numExecutions; ++jj) {
              std::cout << std::setprecision(12) << "freqNum " << it->first << " converterRate " << converterRate 
                        << " decimation " << decimation
                        << " ch1 edge: " << ch1_Times[jj] << " ch" << ii+1 << " edge: " << testCh_Times[jj]
                        << " diff: " << diffArr[jj] << " executionNumber: " << jj
                        << " limitToEdgeOfPeriod " << limitToEdgeOfPeriod << std::endl;
            }

            std::tuple<int, int> chanTuple(mapChannelToSlotCh[channel+ii]);
            int t_slot(std::get<0>(chanTuple));
            int t_chan(std::get<1>(chanTuple));
            std::cout << "Slot:" << t_slot << " chan:" << t_chan << " min sample: " << min <<" max sample: " << max << std::endl;
            VERBOSE_CHECK((max-min) <= testTolerance);
          }
        }
      }
    }
  }

#ifdef WDSP_TRIGGER_LOG_SNIFF // NOTE: to remove after debug
  VERBOSE(triggerLog(pinML, false));  // disable the trigger log
#endif
#ifdef WDSP_USE_AUTOMARKER // NOTE: to remove after debug
  LTXC::Core::TesterBusIf().disableLog();
#endif
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Verify Consistent UTP across 4 channels
//------------------------------------------------------------------------------
TEST(UTPSysRef)
{
  PrintTestName();

  // This test requires both segments of a Wdsp board to be active. If either
  // one is not active, skip this test
  int numSites;
  uint16_t siteMask(0);
  const SITE *curSites = utl_Sites::GetActiveSites(numSites);
  // Create a bit mask instead
  for (int i(0); i < numSites; ++i) {
    switch(curSites[i]) {
      case SITE_1:
        siteMask |= 0x1;
        break;
      case SITE_2:
        siteMask |= 0x2;
        break;
      case SITE_3:
        siteMask |= 0x4;
        break;
      case SITE_4:
        siteMask |= 0x8;
        break;
    }
  }

  // From HUT Adapterboard:
  // Site1 = Wdsp @Slot0 Seg 0
  // Site2 = Wdsp @Slot0 Seg 1
  // Site3 = Wdsp @Slot1 Seg 0
  // Site4 = Wdsp @Slot1 Seg 1
  // 0x3 = Sites 1 and 2 are active
  // 0xc = Sites 3 and 4 are active
  // 0xf = Sites 1,2,3,4 are active
  bool skipTest(true);
  if((siteMask == 0x3) || (siteMask == 0xc) || (siteMask == 0xf))
    skipTest = false;

  if(skipTest) {
    std::cout << "Skipping TEST(UTPSysRef)... Requires both segments of a Wdsp to be selected." << std::endl;
    return;
  }

  struct UTPFrequencyTestStruct
  {
    unsigned NumPoints;
    double ConverterRate;

    // constructor
    UTPFrequencyTestStruct( unsigned NumPoints,
                            double ConverterRate) :
      NumPoints(NumPoints),
      ConverterRate(ConverterRate)
    {}
  };

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

  // To force WDSP_DIG_PR_WAVEFORM_DATA::Read into non-sim logic
  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  // Reference Sprint30_HUT1_2_Tutorial.docx or Sysref_Align_Hut_PeterBen.docx
  // This HUT confirms that UTP operation across all 4 channels re-align to the
  //same relative position every time you return to the same frequency.
  //This HUT will use the 100MHz square wave generator from the WDSPD.
  //All 4 channels must be programmed to the same UTP parameters for this operation.

  std::vector<UTPFrequencyTestStruct> utpFrequencyTestStruct = {
    // NumPoints  ConverterRate
    // ---------  -------------
    {        576,        1.80e9  },
    {        608,        1.90e9  },
    {        640,        2.00e9  },
    {        672,        2.10e9  },
    {        704,        2.20e9  },
    {        736,        2.30e9  },
    {        768,        2.40e9  },
    {        800,        2.50e9  }
  };

  // Constants and variables for all sub tests
  PinML pinML(Dig_OddA+Dig_EvenA); // Must be in this order so ch1 of the board is 1st.
  int numPins(pinML.GetNumPins());
  int numAllPins(allDigPins.GetNumPins());
  unsigned offset(0);
  UnsignedM offsetM(offset);
  const utl_IPinML ipins = UTL_GetInternalPinML(pinML);

  bool isComplex(false);
  UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
  FloatM1D freqM1D (numAllPins, 100e6); // 100MHz clock for sim
  FloatM1D scaleM1D(numAllPins, 0.3);   // scale for sim
  unsigned tolerance(2);               // from HUT doc (samples).
  unsigned testTolerance(2 * tolerance); // +- tolerance gives 2x tolerance
  unsigned numExecutions(50);
  unsigned utpAverages(5);
  unsigned loopCount(1);
  unsigned decimationRatio(1);

  // Enable UTP Sync for the duration of the test
  const bool utpEnable(true);
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, pinML, BoolM1D(numPins, utpEnable)));

  // If UTP is enabled need to account for 1 more utp sync in the timeout time.
  // Worse case is we just missed the sync and need to wait until the next UTP period.
  const unsigned utpOverhead(utpEnable ? 1 : 0);

  // Connect 100MHz internal test waveform
  const utl_IPinML ipinml = UTL_GetInternalPinML(pinML);
  Core::Resource pinRsrc(ipinml.GetFilteredTesterBusResource());
  InternalTestWaveform internalTestWaveform(hwc, pinRsrc); // Destructor disables it.

  // Set the 2nd Ch of each segment to catch falling edge.
  BoolM1D sampleRisingEdgeM1D(numPins, true);
  utl_IPinMLIter pinItr;
  utl_IRWBoolM1DIter edgeItr(sampleRisingEdgeM1D, pinItr);

  // If WDSP/D then Ch2/Ch4 are inverted using the 100MHz clk.
  // Need to set Ch2/Ch4 values to false. (Ch1 - Ch4)
  for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
    int channel((*pinItr).GetBoardChannel());
    if ((channel % 2) == 0) {
      *edgeItr = false;
    }
  }

  MapFreqToChanToSampleNumArr mapFreqToChanToSampleNumArr; // map to hold all sample nums per channel per freq.

  for (int ii(0); ii < numExecutions; ++ii) {

    // Execute the tests
    unsigned freqNum(0);
    for(auto test : utpFrequencyTestStruct) {

      unsigned numPoints(test.NumPoints);
      double converterRate(test.ConverterRate);
      unsigned newCaptureSize(ComputeCaptureSize(isComplex, numPoints));

      // DefineWaveform
      StringS waveNameS("UTPSysRef");
      FloatM sampleRateM(converterRate); // will be changed per test iteration
      UnsignedM decimationRatioM(decimationRatio);
      UnsignedM utpAveragesM(utpAverages);
      UnsignedM loopCountM(loopCount);
      DefineWaveform defineWaveform (waveNameS, pinML, newCaptureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
      UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));
      if (waveform == NULL) {
        CHECK(waveform != NULL);
      }

      // Set timeout
      double timeOutSec(1.25*GetCaptureTime(isComplex, utpAverages+utpOverhead, newCaptureSize, converterRate/decimationRatio)); // 25% greater than expected capture time
      dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

      if(isSimMode) {
        if (newCaptureSize > MEMDAT_DEPTH_SIM) {
          newCaptureSize = MEMDAT_DEPTH_SIM;
        }
        // On WDSP/D the ADC_INVERT bit is set so the test clk will be inverted on ch2 vs ch1.
        bool invertTestClk100MHz(true);
        VERBOSE(LoadCaptureMemorySquare loadCaptureMemorySquare(newCaptureSize,decimationRatio, converterRate, freqM1D, scaleM1D, invertTestClk100MHz));
      }

      // Prepare
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

      std::stringstream subTestStr;
      subTestStr << " execution number: " << ii+1
                 << " converterRate: " << converterRate << " numPoints: " << numPoints;
      subTestHeader(subTestStr.str());

      // Start, Wait, and Stop
      delayMgr->WaitForSystem();
      BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
      VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
      VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

      // Check that overrange is not set
      BoolM1D overrangeM1D(numPins);
      BoolM1D overrangeSimValueM1D(numPins, false);
      VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_OVERRANGE_FLAG, pinML, overrangeM1D, overrangeSimValueM1D));
      VERBOSE_CHECK(checkEqual(pinML, false, overrangeM1D));

      FloatM2D dataM2DAct(numPins, numPoints, -999.0);

      for (int pin_index(0); pin_index < numPins; ++pin_index) {
        VERBOSE(ReadRaw(pinML[pin_index], waveform, offsetM, numPoints, dataM2DAct, pin_index));
        GetChannelRisingEdgeSampleNum(pin_index, dataM2DAct, numPoints, mapFreqToChanToSampleNumArr, sampleRisingEdgeM1D, converterRate, numPins, numExecutions, ii, freqNum);
        BREAKPOINT("AfterTest", "GetChannelRisingEdgeSampleNum", 1);
      }
      ++freqNum;
    }
  }

  // Now check results for each converterRate
  for (MapFreqToChanToSampleNumArr::iterator it(mapFreqToChanToSampleNumArr.begin()); it != mapFreqToChanToSampleNumArr.end(); ++it) {

    UTPFrequencyTestStruct &curFreqStruct(utpFrequencyTestStruct[it->first]);
    double converterRate(curFreqStruct.ConverterRate);

    // Compare delta of Ch1 to Ch2 for each execution are within limits for each set of converterRates.
    // Compare delta of Ch1 to Ch3 for each execution are within limits for each set of converterRates.
    // Compare delta of Ch1 to Ch4 for each execution are within limits for each set of converterRates.

    double squareWavePeriod(10.0e-9);
    double numSamplesPerPeriod(converterRate * squareWavePeriod);
    const unsigned numChannelsPerBrd(4);

    for (utl_IPinMLIter pinItr(ipins.Begin()); !pinItr.End(); ++pinItr) {

      utl_PinSRec const &pinSRec(*pinItr);
      SITE site(pinSRec.GetSite());
      int pinIndex(pinSRec.GetPinIndex());
      unsigned channel(((site - 1) * numPins) + (pinIndex + 1)); // Same as in GetChannelRisingEdgeSampleNum

      // Ch 1, 5, etc are the first chan on each board.
      // Do all the checks based off of this channel
      if (((channel - 1) % numChannelsPerBrd) == 0) {

        std::cout << "Test rising sample number for converterRate " << converterRate << " channels " << channel << " thru " << channel - 1 + numChannelsPerBrd << std::endl;
        MapChannelToSampleNumArr &mapChannelToSampleNumArr = it->second;
        std::vector<unsigned> &ch1_Samples(mapChannelToSampleNumArr[channel]);

        for (unsigned ii(1); ii < numChannelsPerBrd; ++ii) {

          unsigned min(0xFFFFFFFF), max(0);
          std::vector<unsigned> & testCh_Samples(mapChannelToSampleNumArr[channel + ii]);
          for (size_t jj(0); jj < numExecutions; ++jj) {

            // calculate the delta
            unsigned diff(ch1_Samples[jj] - testCh_Samples[jj]);
            if (testCh_Samples[jj] > ch1_Samples[jj])
              diff = testCh_Samples[jj] - ch1_Samples[jj];

            // If either edge is near or at the period edge sample boundary then the diff will be close to
            // num samples per period.
            // because one edge is near the beginning of the period and the other edge is near the
            // end of the period.
            // Adjust the diff by subtracting 1 period number of samples from it (10ns).

            unsigned limitToEdgeOfPeriod(numSamplesPerPeriod - testTolerance);
            if (((testCh_Samples[jj] >= limitToEdgeOfPeriod) || (ch1_Samples[jj] >= limitToEdgeOfPeriod)) && (diff >= limitToEdgeOfPeriod)) {
              diff = numSamplesPerPeriod - diff;
            }

            std::cout <<"converterRate " << converterRate
                      << " channel " << channel << " sample " << ch1_Samples[jj]
                      << " channel " << channel + ii << " sample " << testCh_Samples[jj]
                      << " diff " << diff << " executionNum " << jj
                      << " numSamplesPerPeriod " << numSamplesPerPeriod << " limitToEdgeOfPeriod " << limitToEdgeOfPeriod << std::endl;

            // Now get min/max of delta
            if (min > diff)
              min = diff;
            if (max < diff)
              max = diff;
          }

          // Check tolerance
          if ((max - min) > testTolerance) {
            VERBOSE_CHECK((max-min) <= testTolerance);
            std::cout << "channel " << channel + ii << " min sample: " << min
                      <<" max sample: " << max << std::endl;
          }
        }
      }
    }
  }

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Verify Consistent NCO Phase across 4 channels
// From HUT Adapterboard:
// Site1 = Wdsp @Slot0 Seg 0 (Ch 1,2)
// Site2 = Wdsp @Slot0 Seg 1 (Ch 3,4)
// Site3 = Wdsp @Slot1 Seg 0 (Ch 1,2)
// Site4 = Wdsp @Slot1 Seg 1 (Ch 3,4)
//------------------------------------------------------------------------------
TEST(NCOSysRef)
{
  PrintTestName();

  struct NcoPhaseAlignTestStruct
  {
    unsigned Decimation;
    double ConverterRate;
    double NcoFrequency;
    unsigned Samples;

    // Constructor
    NcoPhaseAlignTestStruct(unsigned Decimation,
                             double ConverterRate,
                             double NcoFrequency,
                             unsigned Samples) :
      Decimation(Decimation),
      ConverterRate(ConverterRate),
      NcoFrequency(NcoFrequency),
      Samples(Samples)
    {}
  };

  // Constants and variables for all sub tests
  PinML pinML(Dig_A);
  const utl_IPinML iPinML = UTL_GetInternalPinML(pinML);
  int numPins(pinML.GetNumPins());
  unsigned offset(0);
  UnsignedM offsetM(offset);
  unsigned utpAverages(1);
  UnsignedM utpAveragesM(utpAverages);
  UnsignedM loopCountM(1);
  bool isComplex(true);
  UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
  StringS waveNameS("NCOSysRef");
  const WDSPADCSupport &adcRef(WDSPADCSupport::reference());
  Core::Resource pinRsrc(iPinML.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::HWContext::ResourcePusher push(hwc, pinRsrc);
  Core::Register& reg(hwc.getRegister());

  std::vector<double> chan1_s0_R_Spread;
  std::vector<double> chan2_s0_R_Spread;
  std::vector<double> chan3_s0_R_Spread;
  std::vector<double> chan4_s0_R_Spread;
  std::vector<double> chan1_s1_R_Spread;
  std::vector<double> chan2_s1_R_Spread;
  std::vector<double> chan3_s1_R_Spread;
  std::vector<double> chan4_s1_R_Spread;
  bool slot0Valid(false);
  bool slot1Valid(false);
  bool site2Valid(false);
  bool site4Valid(false);

  std::vector<NcoPhaseAlignTestStruct> ncoPhaseAlignTestStruct = {
    // Decimation  ConverterRate         NcoFrequency   Samples
    // ----------  -------------   ------------------   -------
    {          2,   2.4192123e9,   96.6768492000000e6,      125*2 }, // need an even number of samples
    {          2,   2.0414347e9,   37.1169945454546e6,      275*2 },
    {          2,   2.2535759e9,   64.3878828571428e6,      175*2 },
    {          3,   2.6873129e9,   31.6154458823530e6,      283*2 },
    {          3,   2.1899789e9,   20.8569419047620e6,      350*2 },
    {          2,   2.0414347e9,   37.1169945454546e6,      275*2 },
    {          2,   2.0414347e9,   29.1633528571000e6,      350*2 },
    {          2,   2.0414347e9,   24.5955987952000e6,      415*2 },
    {          3,   2.6615953e9,   28.0167992631578e6,      317*2 },
    {          3,   2.6615953e9,   26.3524287129000e6,      303*2 },
    {          3,   2.6615953e9,   13.4424405051000e6,      660*2 },
  };

  // Repeat 10 times
  for(int loop(0); loop < 10; ++loop)
  {

    // Execute the tests
    for(auto test : ncoPhaseAlignTestStruct) {

      unsigned numSamples(test.Samples);
      unsigned newCaptureSize(ComputeCaptureSize(isComplex, numSamples));
      unsigned decimationRatio(test.Decimation);
      double converterRate(test.ConverterRate);
      double ncoFreq(test.NcoFrequency);
      double sampleRate(converterRate / decimationRatio);

      // DefineWaveform
      FloatM converterRateM(converterRate);
      UnsignedM decimationRatioM(decimationRatio); // will be changed per test iteration

      DefineWaveform defineWaveform (waveNameS, pinML, newCaptureSize, converterRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
      UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));
      CHECK(waveform != NULL);

      // Program and connect NCO
      FloatM1D Carrier(numPins, ncoFreq);
      FloatM1D IF     (numPins, 0.0);
      UTL_DSP_DOWNCONVERSION_STRUCT st(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, st));

      std::stringstream subTestStr;
      subTestStr << "Test converterRate " << converterRate << " decimation " << decimationRatio
        << " ncoFreq " << ncoFreq << " numSamples " << numSamples;
      subTestHeader(subTestStr.str());

      // Set timeout
      double timeOutSec(1.25*GetCaptureTime(isComplex, utpAverages, newCaptureSize, sampleRate)); // 25% greater than expected capture time
      dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

      // Prepare
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

      hwc.usDelay().wait(); // Assure we wait for any backgrounded activity before talking directly to the WDSP.
      // Program the Nco test mode to force input samples to 0.999
      // Needs to be called after Prepare(), as Prepare() will overwrite these settings
      // Also turn off the fpga 2x gain bit.
      unsigned prevVal(0);
      bool enable(true);
      bool isAdc6dBGain(false);
      adcRef.SetDdcTestMode(hwc, enable, isAdc6dBGain, prevVal);

      // turn off fpga 2x gain bit.
      for (Core::SegmentRsrcIter segIter(pinRsrc); !segIter.atEnd(); ++segIter) {
        reg.setResource(*segIter);
        reg.write(DIG_DSP,  DIG_DSP_GAIN_2X_WE);
      }

      // Start, Wait, and Stop
      delayMgr->WaitForSystem();
      BoolM1D  actWaitValM1D(numPins), expWaitValM1D(numPins, false);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
      VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
      VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

      // Check that overrange is not set
      BoolM1D overrangeM1D(numPins);
      BoolM1D overrangeSimValueM1D(numPins, false);
      VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_OVERRANGE_FLAG, pinML, overrangeM1D, overrangeSimValueM1D));
      VERBOSE_CHECK(checkEqual(pinML, false, overrangeM1D));

      BREAKPOINT("AfterTest", "In NCOSysRef, after overrange", 1);

      FloatM2D dataM2DAct(numPins, newCaptureSize, -999.0);
      // Channel 1 is the reference channel
      FloatS Phase_1_s0_R(0);
      FloatS Phase_1_s0_Q(0);
      FloatS Phase_1_s1_R(0);
      FloatS Phase_1_s1_Q(0);
      for (int pin_index(0); pin_index < numPins; ++pin_index) {
        VERBOSE(ReadRaw(pinML[pin_index], waveform, offsetM, newCaptureSize, dataM2DAct, pin_index));
        BREAKPOINT("AfterTest", "In NCOSysRef, after ReadRaw", 1);
        for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
          SITE site(sItr.GetValue());
          if (site == SITE_1)
            slot0Valid = true;
          else if (site == SITE_3)
            slot1Valid = true;
          else if (site == SITE_2)
            site2Valid = true;
          else if (site == SITE_4)
            site4Valid = true;
          // Separate I and Q data
          FloatM1D iArrayM1D, qArrayM1D;
          GetIAndQArrayFromComplexCapture(dataM2DAct[pin_index], iArrayM1D, qArrayM1D);

          // Calculate the phase for the I and Q data in radians
          FloatM1D realResults = MATH.BestFitSine(iArrayM1D, FloatM(ncoFreq), FloatM(sampleRate), UnsignedM(iArrayM1D.GetSize()));
          FloatM1D complexResults = MATH.BestFitSine(qArrayM1D, FloatM(ncoFreq), FloatM(sampleRate), UnsignedM(qArrayM1D.GetSize()));
          double capturePhaseI(realResults[site][1]);

          double capturePhaseQ(complexResults[site][1]);

          // Convert from Radians to Degrees
          capturePhaseI = MATH.Deg(capturePhaseI);
          capturePhaseQ = MATH.Deg(capturePhaseQ);
          double phaseDiff = (capturePhaseI - capturePhaseQ);
          if (phaseDiff > 180)
            phaseDiff -= 360;
          if (phaseDiff < -180)
            phaseDiff += 360;

          if ( isDebug() )
            std::cout << "pin_index: " << pin_index
                      << " site: " << site
                      << " capturePhaseI: " << capturePhaseI
                      << " capturePhaseQ: " << capturePhaseQ
                      << " phaseDiff: " << phaseDiff
                      << std::endl;

          if(!isSimMode)
            VERBOSE_CHECK_CLOSE(pinML[pin_index], -90.0, phaseDiff, 1.0);

          // Check Chan 1 Phase diff between I and Q, and set them as the
          // reference for other channels (for slot 0)
          if ((site == SITE_1) && (pin_index == 0)) // Channel 1 (Reference)
          {
            std::cout << "(site == SITE_1)" << std::endl;
            Phase_1_s0_R = capturePhaseI;
            Phase_1_s0_Q = capturePhaseQ;
            chan1_s0_R_Spread.push_back(capturePhaseI);
          }
          else if ((site == SITE_1) && (pin_index == 1)) // Channel 2
            chan2_s0_R_Spread.push_back(capturePhaseI - Phase_1_s0_R);
          else if ((site == SITE_2) && (pin_index == 0)) // Channel 3
            chan3_s0_R_Spread.push_back(capturePhaseI - Phase_1_s0_R);
          else if ((site == SITE_2) && (pin_index == 1)) // Channel 4
            chan4_s0_R_Spread.push_back(capturePhaseI - Phase_1_s0_R);

         // Check Chan 1 Phase diff between I and Q, and set them as the
          // reference for other channels (for slot 1)
          if ((site == SITE_3) && (pin_index == 0)) // Channel 1 (Reference)
          {
            std::cout << "(site == SITE_3)" << std::endl;
            Phase_1_s1_R = capturePhaseI;
            Phase_1_s1_Q = capturePhaseQ;
            chan1_s1_R_Spread.push_back(capturePhaseI);
          }
          else if ((site == SITE_3) && (pin_index == 1)) // Channel 2
            chan2_s1_R_Spread.push_back(capturePhaseI - Phase_1_s1_R);
          else if ((site == SITE_4) && (pin_index == 0)) // Channel 3
            chan3_s1_R_Spread.push_back(capturePhaseI - Phase_1_s1_R);
          else if ((site == SITE_4) && (pin_index == 1)) // Channel 4
            chan4_s1_R_Spread.push_back(capturePhaseI - Phase_1_s1_R);
        }
      }
      // Disable Nco
      st.Task = UTL_DSP_DOWNCONVERSION_DISABLE_TASK;
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, st));

      // Turn off DDC test mode and program previous value
      enable = false;
      isAdc6dBGain = false;
      adcRef.SetDdcTestMode(hwc, enable, isAdc6dBGain, prevVal);
    }
  }

  if (slot0Valid) {
    // Slot 0 checks
    double minChan1(0), minChan2(0), minChan3(0), minChan4(0);
    double maxChan1(0), maxChan2(0), maxChan3(0), maxChan4(0);
    double spreadChan1(0), spreadChan2(0), spreadChan3(0), spreadChan4(0);

    minChan1 = *min_element(chan1_s0_R_Spread.begin(), chan1_s0_R_Spread.end());
    minChan2 = *min_element(chan2_s0_R_Spread.begin(), chan2_s0_R_Spread.end());
    maxChan1 = *max_element(chan1_s0_R_Spread.begin(), chan1_s0_R_Spread.end());
    maxChan2 = *max_element(chan2_s0_R_Spread.begin(), chan2_s0_R_Spread.end());
    spreadChan1 = fmod((maxChan1 - minChan1), 360.0);
    spreadChan2 = fmod((maxChan2 - minChan2), 360.0);    
    
    if(site2Valid) {
      minChan3 = *min_element(chan3_s0_R_Spread.begin(), chan3_s0_R_Spread.end());
      minChan4 = *min_element(chan4_s0_R_Spread.begin(), chan4_s0_R_Spread.end());
      maxChan3 = *max_element(chan3_s0_R_Spread.begin(), chan3_s0_R_Spread.end());
      maxChan4 = *max_element(chan4_s0_R_Spread.begin(), chan4_s0_R_Spread.end());
      spreadChan3 = fmod((maxChan3 - minChan3), 360.0);
      spreadChan4 = fmod((maxChan4 - minChan4), 360.0);      
    }

    if(!isSimMode) {
      VERBOSE(CHECK_CLOSE(0.0, spreadChan2, 2.0));
      if(site2Valid) {
        VERBOSE(CHECK_CLOSE(0.0, spreadChan3, 2.0));
        VERBOSE(CHECK_CLOSE(0.0, spreadChan4, 2.0));
      }
    }

    if ( isDebug() ) {
      std::cout << "@Slot0 Chan 1 Spread: " << spreadChan1
        << " @Slot0 Chan 2 Spread: " << spreadChan2;
      if (site2Valid) {
        std::cout << " @Slot0 Chan 3 Spread: " << spreadChan3
          << " @Slot0 Chan 4 Spread: " << spreadChan4;
      }
      std::cout << std::endl;
    }
  }

  if (slot1Valid) {
    // Slot 1 checks
    double minChan1(0), minChan2(0), minChan3(0), minChan4(0);
    double maxChan1(0), maxChan2(0), maxChan3(0), maxChan4(0);
    double spreadChan1(0), spreadChan2(0), spreadChan3(0), spreadChan4(0);

    minChan1 = *min_element(chan1_s1_R_Spread.begin(), chan1_s1_R_Spread.end());
    minChan2 = *min_element(chan2_s1_R_Spread.begin(), chan2_s1_R_Spread.end());
    maxChan1 = *max_element(chan1_s1_R_Spread.begin(), chan1_s1_R_Spread.end());
    maxChan2 = *max_element(chan2_s1_R_Spread.begin(), chan2_s1_R_Spread.end());
    spreadChan1 = fmod((maxChan1 - minChan1), 360.0);
    spreadChan2 = fmod((maxChan2 - minChan2), 360.0);
    
    if(site4Valid) {
      minChan3 = *min_element(chan3_s1_R_Spread.begin(), chan3_s1_R_Spread.end());
      minChan4 = *min_element(chan4_s1_R_Spread.begin(), chan4_s1_R_Spread.end());
      maxChan3 = *max_element(chan3_s1_R_Spread.begin(), chan3_s1_R_Spread.end());
      maxChan4 = *max_element(chan4_s1_R_Spread.begin(), chan4_s1_R_Spread.end());
      spreadChan3 = fmod((maxChan3 - minChan3), 360.0);
      spreadChan4 = fmod((maxChan4 - minChan4), 360.0);
    }

    if(!isSimMode) {
      VERBOSE(CHECK_CLOSE(0.0, spreadChan2, 2.0));
      if(site4Valid) {
        VERBOSE(CHECK_CLOSE(0.0, spreadChan3, 2.0));
        VERBOSE(CHECK_CLOSE(0.0, spreadChan4, 2.0));
      }
    }

    if ( isDebug() ) {
      std::cout << "@Slot1 Chan 1 Spread: " << spreadChan1
        << " @Slot1 Chan 2 Spread: " << spreadChan2;
      if (site4Valid) {
        std::cout << " @Slot1 Chan 3 Spread: " << spreadChan3
          << " @Slot1 Chan 4 Spread: " << spreadChan4;
      }
      std::cout << std::endl;
    }
  }

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Call Prepare with RedundantButAverages
// Duplicate the behavior in UTL_RF32_PR_DIG_MEASURE_SETUP::Write redundancy check
//------------------------------------------------------------------------------
TEST(PrepareRedundantButAverages)
{
  PrintTestName();

  // All tests will use Pins Dig_OddA and Dig_EvenA
  //
  // Pin        SITE_1          SITE_2          SITE_3          SITE_4
  // ---------- --------------  --------------  --------------  --------------
  // Dig_OddA   @Slot0.DIG_1_A  @Slot0.DIG_3_A  @Slot1.DIG_1_A  @Slot1.DIG_3_A
  // Dig_EvenA  @Slot0.DIG_2_A  @Slot0.DIG_4_A  @Slot1.DIG_2_A  @Slot1.DIG_4_A

  //--------------------------------------------------------------------------
  // Test constants
  const StringS waveNameS("PrepareRedundantButAverages");
  const PinML pinML("Dig_OddA+Dig_EvenA");
  const int numPins(pinML.GetNumPins());
  const double sampleRate(WDSP_DIG_SAMPLE_RATE_DEF);
  const FloatM sampleRateM(sampleRate);
  const FloatM1D Carrier(numPins, 999.0);
  const FloatM1D IF(numPins, 0.0);
  const unsigned offset(0);
  const UnsignedM offsetM(offset);
  const unsigned loopCount(1);
  const UnsignedM loopCountM(loopCount);
  const unsigned maxSamplesSize(1024);
  const double tolerance(SEG1::SAIL::DIG_MEMDAT_VAL_LSB);

  // LoadCapMemArbData constants
  const double maxVoltage = +1.0;
  const double minVoltage = -1.0;

  // Conduct a capture with utpAverages = 2
  // Change nothing except  utpAverages = 9 and call waveform->SetRedundantButAverages(true);
  // Conduct another capture
  const unsigned utpAverages_2(2);
  const unsigned utpAverages_9(9);

  // If UTP is enabled need to account for 1 more utp sync in the timeout time.
  // Worse case is we just missed the sync and need to wait until the next UTP period.
  const bool utpEnable(true);
  const unsigned utpOverhead(1);

  //----------------------------------------------------------------------------
  // Test variables

  //----------------------------------------------------------------------------
  // Test Initialization
  //----------------------------------------------------------------------------

  // Enable UTP Sync for the duration of the test
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, pinML, BoolM1D(numPins, utpEnable)));

  // Force the driver to call ThreadableReader in sim
  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  //----------------------------------------------------------------------------
  // Test execution
  //----------------------------------------------------------------------------

  //----------------------------------------------------------------------------
  for (int i(0); i < 2; ++i) {
    bool isComplex((i == 0) ? false : true);
    unsigned ddcFactor(isComplex ? 2 : 1);
    UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);

    if(isComplex) {
      UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));
    }
    else {
      UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));
    }

    unsigned decimationRatio(isComplex ? 2 : 1);
    UnsignedM decimationRatioM(decimationRatio);

    const unsigned captureSize(maxSamplesSize/ddcFactor);
    const unsigned readSize = captureSize * ddcFactor; // read entire capture with 0 offset

    // DefineWaveform once for both captures
    unsigned tempUtpAveragesM(1); // will be changed per test block
    DefineWaveform defineWaveform (waveNameS, pinML, captureSize, sampleRateM, decimationRatioM, tempUtpAveragesM, loopCountM, complexOrReal);
    UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

    {
      //------------------------------------------------------------------------
      // Conduct a capture with utpAverages = 2
      //------------------------------------------------------------------------
      unsigned  utpAverages = utpAverages_2;
      UnsignedM utpAveragesM = utpAverages;

      std::stringstream ss;
      ss << "Conduct a " << (isComplex ? "Complex" : "Real") << " capture with utpAverages = " << utpAverages << " and RedundantButAverages = false";
      subTestHeader(ss.str());

      VERBOSE(CHECK(waveform->GetRedundantButAverages() == false));

      // Update the variables that depend on utpAverages
      waveform->SetUTPAverages(utpAverages);
      double timeOutSec = 1.25*GetCaptureTime(isComplex, utpAverages+utpOverhead, captureSize, sampleRate); // 25% greater than expected capture time

      // Build up the loadCapMemArbDataVec
      std::vector<LoadCapMemArbData> loadCapMemArbDataVec;
      double progVoltage = minVoltage;
      LoadCapMemArbData loadCapMemArbData;
      loadCapMemArbData.numSamples = captureSize;
      loadCapMemArbData.holdCount = 1;
      loadCapMemArbData.iStep = +1*SEG1::SAIL::DIG_MEMDAT_VAL_LSB; // step up
      loadCapMemArbData.qStep = -1*SEG1::SAIL::DIG_MEMDAT_VAL_LSB; // step down

      const double voltageInc = (maxVoltage - minVoltage)/11; // use voltage increment that is unique per subtest
      for (int j(0); j < utpAverages; ++j) {
        loadCapMemArbData.vi = +progVoltage; // start high
        loadCapMemArbData.vq = -progVoltage; // start low
        loadCapMemArbDataVec.push_back(loadCapMemArbData);
        progVoltage += voltageInc;
        if (progVoltage > 1.0)
          progVoltage -= (maxVoltage - minVoltage);
      }

      // Prepare
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

      // Set timeout
      dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(timeOutSec));

      // Start, Wait, and Stop to set DIG_CAPTURE_CNT
      delayMgr->WaitForSystem();
      BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
      VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
      VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, pinML, UTL_GENERIC_STRUCT()));

      // Fill capture memory with known values
      LoadCaptureMemoryArbitrary loadCaptureMemoryArbitrary(pinML, loadCapMemArbDataVec, isComplex);
      if(loadCaptureMemoryArbitrary.IsError())
        continue;

      // Get the expected averaged values
      FloatM2D averagedDataM2D; // size is doubled for complex
      if(false == AverageArbitraryValues(pinML, isComplex, loopCount, utpAverages, loadCapMemArbDataVec, averagedDataM2D))
        continue;

      // ReadRaw and check close
      for (int pin_index(0); pin_index < numPins; ++pin_index) {
        FloatM1D dataM1DExp(averagedDataM2D[pin_index].Slice(0, readSize - 1));
        FloatM2D dataM2DAct(numPins, readSize, -999.0);
        VERBOSE(ReadRaw(pinML[pin_index], waveform, offsetM, readSize, dataM2DAct, pin_index));
        VERBOSE_CHECK(checkClosePinM(pinML[pin_index], dataM1DExp, dataM2DAct[pin_index], tolerance));
      }
    }

    {
      //----------------------------------------------------------------------------
      // Change nothing except utpAverages
      //----------------------------------------------------------------------------
      unsigned  utpAverages = utpAverages_9;
      UnsignedM utpAveragesM = utpAverages;

      std::stringstream ss;
      ss << "Conduct a " << (isComplex ? "Complex" : "Real") << " capture with utpAverages = " << utpAverages << " and RedundantButAverages = true";
      subTestHeader(ss.str());

      //----------------------------------------------------------------------------
      // Call waveform->SetRedundantButAverages(true);
      //----------------------------------------------------------------------------
      VERBOSE(waveform->SetRedundantButAverages(true));
      VERBOSE(CHECK(waveform->GetRedundantButAverages() == true));

      //----------------------------------------------------------------------------
      // Conduct a capture with the new utpAverages
      //----------------------------------------------------------------------------

      // Update the variables that depend on utpAverages
      waveform->SetUTPAverages(utpAverages);
      double timeOutSec = 1.25*GetCaptureTime(isComplex, utpAverages+utpOverhead, captureSize, sampleRate); // 25% greater than expected capture time

      // Build up the loadCapMemArbDataVec
      std::vector<LoadCapMemArbData> loadCapMemArbDataVec;
      double progVoltage = minVoltage;
      LoadCapMemArbData loadCapMemArbData;
      loadCapMemArbData.numSamples = captureSize;
      loadCapMemArbData.holdCount = 1;
      loadCapMemArbData.iStep = +1*SEG1::SAIL::DIG_MEMDAT_VAL_LSB; // step up
      loadCapMemArbData.qStep = -1*SEG1::SAIL::DIG_MEMDAT_VAL_LSB; // step down

      const double voltageInc = (maxVoltage - minVoltage)/7; // use voltage increment that is unique per subtest
      for (int j(0); j < utpAverages; ++j) {
        loadCapMemArbData.vi = +progVoltage; // start high
        loadCapMemArbData.vq = -progVoltage; // start low
        loadCapMemArbDataVec.push_back(loadCapMemArbData);
        progVoltage += voltageInc;
        if (progVoltage > 1.0)
          progVoltage -= (maxVoltage - minVoltage);
      }

      // WDSP_DIG_PR_PREPARE::Write will bypass the following register writes
      //   DIG_CAPTURE_ADR
      //   DIG_CAPTURE_SZ
      //   DIG_CONTROL
      //   DIG_DSP // DIG_DSP_GAIN_2X, DIG_DSP_FPGA_PWR_DECIM
      //   DIG_NUM_LOOPS_REQ
      //   DIG_PWR_HOLDOFF
      //   DIG_PWR_TRG_CTL
      //   DIG_PWR_TRG_LVL1
      //   DIG_PWR_TRG_LVL2
      //   DIG_PWR_WINDOW
      //   DIG_XSEG_CTL
      //
      // WDSP_DIG_PR_PREPARE::Write will bypass the following SupportLib calls
      //   ProgramClockSubsystem
      //   ProgramUtpPeriod
      //   SetNcoFreq
      //
      // WDSP_DIG_PR_PREPARE::Write will bypass the following error checks
      //   Same converter rate on all channels in a board
      //   KAYAK_STATUS:CLK_JESD_BUSY is set
      //
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

      // Prepare clears RedundantButAverages
      VERBOSE(CHECK(waveform->GetRedundantButAverages() == false));

      // Set timeout
      dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(timeOutSec));

      // Start, Wait, and Stop to set DIG_CAPTURE_CNT
      delayMgr->WaitForSystem();
      BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
      VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
      VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, pinML, UTL_GENERIC_STRUCT()));

      // Fill capture memory with known values
      LoadCaptureMemoryArbitrary loadCaptureMemoryArbitrary(pinML, loadCapMemArbDataVec, isComplex);
      if(loadCaptureMemoryArbitrary.IsError())
        continue;

      // Get the expected averaged values
      FloatM2D averagedDataM2D; // size is doubled for complex
      if(false == AverageArbitraryValues(pinML, isComplex, loopCount, utpAverages, loadCapMemArbDataVec, averagedDataM2D))
        continue;

      // ReadRaw and check close
      for (int pin_index(0); pin_index < numPins; ++pin_index) {
        FloatM1D dataM1DExp(averagedDataM2D[pin_index].Slice(0, readSize - 1));
        FloatM2D dataM2DAct(numPins, readSize, -999.0);
        VERBOSE(ReadRaw(pinML[pin_index], waveform, offsetM, readSize, dataM2DAct, pin_index));
        VERBOSE_CHECK(checkClosePinM(pinML[pin_index], dataM1DExp, dataM2DAct[pin_index], tolerance));
      }
    }
  }
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test Capture Status
// Test is based on UTL_RF32_PR_MEASURE_START::StartSwept1Port
//------------------------------------------------------------------------------
TEST(CaptureStatus)
{
  PrintTestName();

  // All tests will use Pins Dig_OddA and Dig_EvenA
  //
  // Pin        SITE_1          SITE_2          SITE_3          SITE_4
  // ---------- --------------  --------------  --------------  --------------
  // Dig_OddA   @Slot0.DIG_1_A  @Slot0.DIG_3_A  @Slot1.DIG_1_A  @Slot1.DIG_3_A
  // Dig_EvenA  @Slot0.DIG_2_A  @Slot0.DIG_4_A  @Slot1.DIG_2_A  @Slot1.DIG_4_A

  //--------------------------------------------------------------------------
  // Test constants
  StringS waveNameS("CaptureStatus");

  PinML pinML("Dig_OddA+Dig_EvenA");
  int numPins(pinML.GetNumPins());

  const bool isComplex(false);
  UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);

  unsigned  utpAverages(1);
  UnsignedM utpAveragesM(utpAverages);
  unsigned  loopCount(5);
  UnsignedM loopCountM(loopCount);
  unsigned  captureSize(ComputeCaptureSize(isComplex, 100000000)); // A large capture that takes some time to complete
  UnsignedM captureSizeM(captureSize);
  unsigned  decimationRatio(1);
  UnsignedM decimationRatioM(decimationRatio);
  double    converterRate(WDSP_DIG_CONVERTER_RATE_DEF);
  FloatM    converterRateM(converterRate);
  bool      isUtpSync(false);

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  //--------------------------------------------------------------------------
  // Test execution
  // Connect internal triggers
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, pinML,
                               UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK, DSP_TRIGGER_START,
                                                              UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)));

  // DefineWaveform
  DefineWaveform defineWaveform (waveNameS, pinML, captureSizeM, converterRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);

  // No need to set timeout since the caller of the CaptureStatus property manages the timeout

  // Get the capture time
  double captureTimePerTrigger(GetMaxCaptureTimePerTrigger(pinML, isComplex, isUtpSync, captureSize, utpAverages, converterRate/decimationRatio));

  // Prepare
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

  // Start to arm pinML
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));

  // Verify that pins are only armed and capture has not started
  IntM1D numLoopsAct(numPins);
  VERBOSE(numLoopsAct= ReadRegister(DIG_NUM_LOOPS_ACT, reg, pinML));
  VERBOSE_CHECK(checkEqual(pinML, 0, numLoopsAct));

  unsigned numTriggersExp(loopCount);
  unsigned numTriggersSent(0);
  UTL_DSP_CAPTURE_STATUS_STRUCT captureStatus(UTL_DSP_CAPTURE_STATUS_LOOP_COMPLETE_TASK, numTriggersSent, numTriggersExp, captureTimePerTrigger);
  captureStatus.Status.Resize(numPins, true);

  while(numTriggersSent < numTriggersExp)
  {
    // Send trigger
    dspPM->WriteProperty(UTL_DSP_PR_GENERATE_TRIGGERS, pinML, 1);
    ++numTriggersSent;

    // Check that all pins have triggered
    captureStatus.NumTriggersSent = numTriggersSent;
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_CAPTURE_STATUS, pinML, captureStatus));
    CHECK(captureStatus.Status == true); // always returns true in sim mode
  }
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test FPGA Overrange using the FPGA DDC
// SPR179767 FPGAoverrangeHUT.docx (FPGA DDC)
//------------------------------------------------------------------------------
TEST(FpgaDDCOverrange)
{
  PrintTestName();

  // To force WDSP_DIG_PR_WAVEFORM_DATA::Read into non-sim logic
  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register& reg(hwc.getRegister());

  subTestHeader("FPGA Overrange using FPGA DDC (Swept-S)");

  // Constants
  PinML pinML(Dig_OddA + Dig_EvenA);
  int numPins(pinML.GetNumPins());

  const utl_IPinML iPinML = UTL_GetInternalPinML(pinML);
  Core::Resource pinRsrc(iPinML.GetFilteredTesterBusResource());
  Core::HWContext::ResourcePusher push(hwc, pinRsrc);

  unsigned captureSize(sweptNumSamples);
  unsigned loopCount(1);
  unsigned utpAverages(1);
  bool isComplex(true);
  UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
  StringS waveNameS("FpgaDDCOverrange");

  FloatS    ignoreConverterRate (12.34); // ignored for SweptS
  UnsignedS ignoreDecimationRatio(5678); // ignored for SweptS
  UnsignedS ignoreSamples(captureSize); // ignored by WDSP
  bool      isDdc(true); // ignored for SweptS hardcoded to true
  bool      isSweptS(true);

  // Get Clock Params for Swept-S testing
  UTL_DSP_CLOCK_PARAMS_STRUCT st(ignoreConverterRate, ignoreDecimationRatio, ignoreSamples, isDdc, isSweptS);
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_CLOCK_PARAMS, pinML, st));

  // define waveform with clock params from the driver
  double converterRate(st.ComputedConverterRate[utl_Sites::GetFirstActiveSite()]); // should be real converter rate
  unsigned effectiveDecimationRatio(st.ComputedDecimationRatio[utl_Sites::GetFirstActiveSite()]); // 192, adcDec=3, downsampling=4, fpgadecimation=16
  double effectiveSampleRate(st.ComputedSampleRate[utl_Sites::GetFirstActiveSite()]);
  DefineWaveform defineWaveform (waveNameS, pinML, captureSize, converterRate, effectiveDecimationRatio, utpAverages, loopCount, complexOrReal);

  // Set timeout
  double timeOutSec(1.25*GetCaptureTime(isComplex, utpAverages, captureSize, effectiveSampleRate)); // 25% greater than expected capture time
  dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

  // Enable TuningWord pins
  unsigned64 dummyTW(0);
  unsigned dummyAvgs(0);
  unsigned maxUtpAvgs(0);
  std::vector<double> dummyFirFilters;
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, pinML,
                               UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_ENABLE_SWEPTS_TASK, dummyTW, sweptNumSamples, utpAverages, loopCount, maxUtpAvgs, sweptSFirFilterCoefficients)));

  VERBOSE_CHECK_EQUAL(utpAverages, maxUtpAvgs);
  if (utpAverages != maxUtpAvgs) {
    std::cout << "utpAverages:" << utpAverages << " maxUtpAvgs:" << maxUtpAvgs << std::endl;
  }

  // Downconversion
  FloatM1D carrierM1D(numPins, 123.0), iFreqM1D(numPins, 0.0); // arbitrary valid values
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, UTL_DSP_DOWNCONVERSION_STRUCT(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, carrierM1D, iFreqM1D)));

  // UTP sync mode
  BoolM1D utpSyncM1D(numPins, true);
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, pinML, utpSyncM1D));

  // DDC sync mode
  BoolM1D syncDdcM1D(numPins, true);
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SYNCHRONIZE_DDC, pinML, syncDdcM1D)); // not used by WDSP

  // Prepare
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

  hwc.usDelay().wait(); // Assure we wait for any backgrounded activity before talking directly to the WDSP.
  // Program FPGA DDS to 2MHz and the Fpga NCO to 3MHz
  // This part deviates from the FPGAoverrangeHUT.docx
  // In the wdsp driver for calculating the tuning word there is a 5MHz offset added to loFreq
  // but the passband frequency is 5.12MHz. So the sum and difference tones need to both be within 5.12MHz
  // so they will be summed up and cause overrange.
  // In wdsp driver want loFreq = 5.0e6 so fpgaDDCFreq = 0.1e6 for calculating tuningword.
  double fpgaDDCFreq(0.1e6);
  double fpgaDDSFreq(0.1e6);

  // convert freq to FPGA TuningWord
  unsigned64 ftw(0);
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, pinML, UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_GET_FTW_TASK, ftw, fpgaDDCFreq, dummyAvgs, dummyFirFilters)));

  // Write FPGA TuningWord
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, pinML, UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_WRITE_TASK, ftw, dummyAvgs, dummyFirFilters)));

  // Verify TuningWord is correct
  // tuning word is 48 bits split into 32 bits into tune_l and 16 bits into tune_h
  uint32_t tune_l(ftw & 0xFFFFFFFF);
  uint32_t tune_h((ftw >> 32) & 0xFFFF);
  IntM1D expTuneL(numPins, tune_l);
  IntM1D actTuneL = ReadRegister(DIG_TUNE_L, reg, pinML);
  VERBOSE_CHECK(checkEqual(pinML, expTuneL, actTuneL));

  IntM1D expTuneH(numPins, tune_h);
  IntM1D actTuneH = ReadRegister(DIG_TUNE_H, reg, pinML);
  VERBOSE_CHECK(checkEqual(pinML, expTuneH, actTuneH));

  // Set up and enable FPGA DDS
  bool enable(true);
  bool valid = SetDDSSineGenerator(hwc, enable, fpgaDDSFreq);
  VERBOSE_CHECK(valid == true);

  // Start, Wait, and Stop
  delayMgr->WaitForSystem();
  BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
  VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
  VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

  // Check that fpga input overrange is set
  for (utl_IPinMLIter pinItr = iPinML.Begin(); !pinItr.End(); ++pinItr) {
    reg.setResource((*pinItr).GetTesterBusResourceItem());

    // Verify the DIG_DSP bits are set
    unsigned expFpgaOverrange(DIG_DSP_GAIN_2X_OVF_UNF);
    unsigned actFpgaOverrange(reg.read(DIG_DSP) & (DIG_DSP_ADC_MAX_CODE_DETECTED | DIG_DSP_GAIN_2X_OVF_UNF));
    if(isSimMode) {
      actFpgaOverrange = DIG_DSP_GAIN_2X_OVF_UNF;
    }
    if (expFpgaOverrange != actFpgaOverrange) {
      CHECK_EQUAL(expFpgaOverrange, actFpgaOverrange);
      std::cout << (*pinItr).GetTesterBusResourceItem() << std::hex
                << " expFpgaOverrange:0x" << expFpgaOverrange
                << " actFpgaOverrange:0x" << actFpgaOverrange
                << std::dec << std::endl << std::endl;
    }

    // Verify ADC Overrange bit not set
    unsigned expAdcOverrange(0);
    unsigned actAdcOverrange(reg.read(DIG_STATUS) & DIG_STATUS_ADC_OVERRANGE);
    if (expAdcOverrange != actAdcOverrange) {
      CHECK_EQUAL(expAdcOverrange, actAdcOverrange);
      std::cout << (*pinItr).GetTesterBusResourceItem() << std::hex
                << " expAdcOverrange:0x" << expAdcOverrange
                << " actAdcOverrange:0x" << actAdcOverrange
                << std::dec << std::endl << std::endl;
    }

    // Verify the SAIL_STATUS bit is set
    // per segment register
    unsigned expSailStatus(SAIL_STATUS_OVERRANGE_DETECTED);
    unsigned actSailStatus(reg.read(SAIL_STATUS) & SAIL_STATUS_OVERRANGE_DETECTED);
    if(isSimMode) {
      actSailStatus = SAIL_STATUS_OVERRANGE_DETECTED;
    }
    if (expSailStatus != actSailStatus) {
      CHECK_EQUAL(expSailStatus, actSailStatus);
      std::cout << (*pinItr).GetTesterBusResourceItem() << std::hex
                << " expSailStatus:0x" << expSailStatus
                << " actSailStatus:0x" << actSailStatus
                << std::dec << std::endl << std::endl;
    }
  }

  // Verify PR_OVERRANGE shows overrange detected
  {
    BoolM1D actOverrangeM1D(numPins);
    BoolM1D expOverrangeM1D(numPins, true);
    BoolM1D overrangeSimValueM1D(numPins, true);
    VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_OVERRANGE_FLAG, pinML, actOverrangeM1D, overrangeSimValueM1D));
    VERBOSE_CHECK(checkEqual(pinML, expOverrangeM1D, actOverrangeM1D));
  }

  BREAKPOINT("AfterTest", "FPGA Overrange using FPGA DDC (Swept-S)", 1);

  subTestHeader("FPGA Overrange using FPGA DDC, Clear Fpga 2x Gain, Verify No Overrange");

  // Prepare
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

  // Clear the FPGA 2X gain bit
  for (Core::SegmentRsrcIter segIter(pinRsrc); !segIter.atEnd(); ++segIter) {
    reg.setResource(*segIter);
    reg.write(DIG_DSP, DIG_DSP_GAIN_2X_WE);
  }

  // Start, Wait, and Stop
  delayMgr->WaitForSystem();
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
  VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
  VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

  // Check that overrange is not set
  for (utl_IPinMLIter pinItr = iPinML.Begin(); !pinItr.End(); ++pinItr) {
    reg.setResource((*pinItr).GetTesterBusResourceItem());

    // Verify the DIG_DSP bits are not set
    unsigned expFpgaOverrange(0);
    unsigned actFpgaOverrange(reg.read(DIG_DSP) & (DIG_DSP_ADC_MAX_CODE_DETECTED | DIG_DSP_GAIN_2X_OVF_UNF));
    if (expFpgaOverrange != actFpgaOverrange) {
      CHECK_EQUAL(expFpgaOverrange, actFpgaOverrange);
      std::cout << (*pinItr).GetTesterBusResourceItem() << std::hex
                << " expFpgaOverrange:0x" << expFpgaOverrange
                << " actFpgaOverrange:0x" << actFpgaOverrange
                << std::dec << std::endl << std::endl;
    }

    // Verify ADC Overrange bit not set
    unsigned expAdcOverrange(0);
    unsigned actAdcOverrange(reg.read(DIG_STATUS) & DIG_STATUS_ADC_OVERRANGE);
    if (expAdcOverrange != actAdcOverrange) {
      CHECK_EQUAL(expAdcOverrange, actAdcOverrange);
      std::cout << (*pinItr).GetTesterBusResourceItem() << std::hex
                << " expAdcOverrange:0x" << expAdcOverrange
                << " actAdcOverrange:0x" << actAdcOverrange
                << std::dec << std::endl << std::endl;
    }

    // Verify the SAIL_STATUS bit is not set
    // per segment register
    unsigned expSailStatus(0);
    unsigned actSailStatus(reg.read(SAIL_STATUS) & SAIL_STATUS_OVERRANGE_DETECTED);
    if (expSailStatus != actSailStatus) {
      CHECK_EQUAL(expSailStatus, actSailStatus);
      std::cout << (*pinItr).GetTesterBusResourceItem() << std::hex
                << " expSailStatus:0x" << expSailStatus
                << " actSailStatus:0x" << actSailStatus
                << std::dec << std::endl << std::endl;
    }
  }

  // Verify PR_OVERRANGE shows overrange not detected
  {
    BoolM1D actOverrangeM1D(numPins);
    BoolM1D expOverrangeM1D(numPins, false);
    BoolM1D overrangeSimValueM1D(numPins, false);
    VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_OVERRANGE_FLAG, pinML, actOverrangeM1D, overrangeSimValueM1D));
    VERBOSE_CHECK(checkEqual(pinML, expOverrangeM1D, actOverrangeM1D));
  }

  BREAKPOINT("AfterTest", "FPGA Overrange using FPGA DDC, Clear Fpga 2x Gain, Verify No Overrange", 1);

  // Disable FPGA DDS
  bool disable(false);
  valid = SetDDSSineGenerator(hwc, disable);
  VERBOSE_CHECK(valid == true);

  // Disable TuningWord pins
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, pinML, UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_DISABLE_SWEPTS_TASK, dummyTW, dummyAvgs, dummyFirFilters)));

  //cleanup INITIALIZE will turn off the FPGA DDC.
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// ENGR Test Only. Characterize psuedo-random frequency and decimation change performance
//------------------------------------------------------------------------------
TEST(RandomFreqLoop)
{
  using namespace std;

  PrintTestName();

  const WDSPSupport &suppRef(WDSPSupport::reference());
  const WDSPADCSupport &adcRef(WDSPADCSupport::reference());
  const WDSPJESDSupport &jesdRef(WDSPJESDSupport::reference());
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  const utl_IPinML ipinml = UTL_GetInternalPinML(allDigPins);
  Core::Resource pinRsrc(ipinml.GetFilteredTesterBusResource());
  Core::HWContext::ResourcePusher push(hwc, pinRsrc);
  std::string timeNow = currentDateTime();
  std::ostringstream csvPath;
  std::stringstream filePath;
  csvPath  << "/opt/ltx/testers/" << SYS.GetTesterName() << "/dlog/RandomFreqChange" << timeNow << ".csv";
  filePath << "/opt/ltx/testers/" << SYS.GetTesterName() << "/dlog/RandomFreqChange" << timeNow << ".txt";
  ofstream myfile;
  ofstream csvfile;
  myfile.open (filePath.str());
  csvfile.open (csvPath.str());
  csvfile << "Freq,Decimation,Time,P/F,Test,Seg,QPLL\n";

  int numOfLoops(5);
  numOfLoops = intVar("RandomFreqLoop_NumOfLoops", numOfLoops);

  // Can select specific seed using OpVars to run the same exact sequence of tests multiple times
  bool selectSeed(false);
  int seed(0);
  selectSeed  = boolVar("RandomFreqLoop_SelectSeed",selectSeed);
  seed = intVar("RandomFreqLoop_Seed", seed);

  // Supported decimations for 1.9GHz to 2.5GHz
  std::vector<int> decimation_1_9_to_2_5 { 1, 2, 3, 4, 6, 8, 10, 12, 16};
  // Supported decimations for 1.9GHz to 2.7GHz
  std::vector<int> decimation_1_9_to_2_7 { 3, 4, 6, 8, 10, 12, 16};
  std::vector<int> decimation;

  // Counters and variables used for reporting results
  int freqRange_1_9_to_2_5_count(0);
  int freqRange_1_9_to_2_7_count(0);
  //bool prevIterDecimated(true);
  uint32_t reg38Read[2];
  uint32_t linkErrStatus[2];
  uint32_t reg3cRead[2];
  int reg38FailCount(0);
  int reg1cFailCount(0);
  int reg3cFailCount(0);
  bool allPassed(true);
  int decimateBy2Count(0);
  int decimateBy3Count(0);
  int decimateBy4Count(0);
  int decimateBy6Count(0);
  int decimateBy8Count(0);
  int decimateBy10Count(0);
  int decimateBy12Count(0);
  int decimateBy16Count(0);
  int freqChangeOnlyCount(0);
  int freqAndDecChangeCount(0);
  int decChangeOnlyCount(0);
  int runningCnt(0);
  int currentCnt(0);
  int totalFails(0);
  int lane0err[4] = {0};
  int lane1err[4] = {0};
  int lane2err[4] = {0};
  int lane3err[4] = {0};
  int lane4err[4] = {0};
  int lane5err[4] = {0};
  int lane6err[4] = {0};
  int lane7err[4] = {0};

  bool pass(true);
  int prevDecIdx(1);
  // Make sure we start at an init condition
  adcRef.Init(hwc);
  Clk_Subsystem_Info csiPrev;
  GetClkSubsystemInfo(wdsp_real, 1.9e9, 1,  csiPrev);
  for(int loop(0); loop < numOfLoops; ++loop)
  {
    int decimationFactor(0);
    bool changeDec(false);
    bool changeFreq(false);
    // If no Opvar for seed, generate a random seed
    if(!selectSeed)
      seed = time(NULL);

    srand(seed);
    currentCnt = 0;
    int testCase(seed % 3);
    switch(testCase)
    {
      case 0: // Change Freq and Dec
        changeFreq = true;
        changeDec = true;
        freqAndDecChangeCount += 100;
        break;
      case 1: // Change Freq Only
        changeFreq = true;
        changeDec = false;
        freqChangeOnlyCount += 100;
        break;
      case 2: // Change Dec Only
        changeFreq = false;
        changeDec = true;
        decChangeOnlyCount += 100;
        break;
    }

    double freq(0);
    for(int freqLoop(0); freqLoop < 100; ++freqLoop)
    {
      if (changeFreq || (freqLoop == 0) )
      {
        if(!changeDec && freqLoop != 0)
        {
          // Must pick a frequency that is supported for the current
          // decimation
          switch(prevDecIdx)
          {
            case 0: // freq > 2.5e9
              freq = rand() % 200000000;
              freq += 2500000000;
              break;
            case 1:
              freq = rand() % 600000000;
              freq += 1900000000;
              break;
          }
        }
        else {
          freq = rand() % 800000000;
          freq += 1900000000;
        }
      }

      int selDec(0);
      if(!changeDec)
        decimationFactor = csiPrev.adc.Block1_Decimation;
      if (changeDec || (freqLoop == 0)) {
        if (freq > 2.5e9){
          decimation = decimation_1_9_to_2_7;
          ++freqRange_1_9_to_2_7_count;
          prevDecIdx = 0;
        }
        else {
          decimation = decimation_1_9_to_2_5;
          ++freqRange_1_9_to_2_5_count;
          prevDecIdx = 1;
        }

        selDec = rand() % decimation.size();
        // We don't want to program same decimation as previously
        if (decimation[selDec] == csiPrev.adc.Block1_Decimation)
        {
          if (selDec != 0)
            --selDec;
          else
            ++selDec;
        }
        decimationFactor = decimation[selDec];
        //prevIterDecimated = true;
        switch(decimationFactor)
        {
          case 2: ++decimateBy2Count;
                  break;
          case 3: ++decimateBy3Count;
                  break;
          case 4: ++decimateBy4Count;
                  break;
          case 6: ++decimateBy6Count;
                  break;
          case 8: ++decimateBy8Count;
                  break;
          case 10: ++decimateBy10Count;
                   break;
          case 12: ++decimateBy12Count;
                   break;
          case 16: ++decimateBy16Count;
                   break;
        }
      }

      Clk_Subsystem_Info csi;
      wdspGetClkSubsystemInfoStatus status = GetClkSubsystemInfo(wdsp_real, freq, decimationFactor,  csi);
      if (status != Success){ // Should never hit this
        std::cout << "Invalid Converter Rate/Decimation Selected\n";
        //suppRef.DumpCsi(csi);
        //std::cout << std::endl;
        continue;
      }

      Cosmos::CpuTickTime startTime;  // mark the current time
      suppRef.ProgramClockSubsystem(hwc, csi, csiPrev);
      Cosmos::CpuTickTime stopTime;
      double executionTime(stopTime.time(startTime)*1e3); //Display in mS
      //BREAKPOINT("break1", "after ProgramClockSubsystem", 1);
      csiPrev = csi;

      int segs(0);
      // Check Jesd Link Status for each segment
      for (Core::SegmentRsrcIter segItr(pinRsrc); !segItr.atEnd(); ++segItr) {
        Core::HWContext::ResourcePusher push(hwc, *segItr);
        int slot = segItr.getSlotId();
        std::string adcRsrcName, adcRegbusName;
        WDSPConfigSupport::getAdcRsrcStrFromRelId(segItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
        //std::cout << "At Freq = " << freq << " Seg: " << adcRegbusName << std::endl;
        jesdRef.ReadFromInternalJesd(hwc, 0x38, reg38Read[segs]);
        jesdRef.ReadFromInternalJesd(hwc, 0x1C, linkErrStatus[segs]);
        Cosmos::MicroSecDelay::wait(1000); // Wait 1ms
        jesdRef.ReadFromInternalJesd(hwc, 0x1C, linkErrStatus[segs]);
        jesdRef.ReadFromInternalJesd(hwc, 0x3C, reg3cRead[segs]);
        jesdRef.ReadFromInternalJesd(hwc, 0x1C, linkErrStatus[segs]);

        if((reg38Read[segs] != 0x10001) || ((reg3cRead[segs] != 0xeeeeeeee) && (reg3cRead[segs] != 0xeeeeee) && (reg3cRead[segs] != 0xeeee) && (reg3cRead[segs] != 0xee) && (reg3cRead[segs] != 0xe)) || (linkErrStatus[segs] != 0))
          pass = false;

        if(changeFreq && !changeDec) {
          if (freqLoop != 0) // First Freq change may change decimation, so throw that sample away
            csvfile << freq << "," << csi.adc.Block1_Decimation << "," << executionTime << ","<< pass << "," << testCase << ","<< segs << "," << csi.sail.PLL_Select << std::endl;
        }
        else
          csvfile << freq << "," << decimation[selDec] << "," << executionTime << ","<< pass << "," << testCase << "," << segs << "," << csi.sail.PLL_Select << std::endl;

        ++currentCnt;
        ++runningCnt;

        if (!pass)
        {
          std::cout << "Freq = " << freq << " Decimation = " << decimation[selDec] << " Running Count = " << runningCnt << " Current Count = " << currentCnt << " Seed = " << seed << std::endl;
          std::cout << "Reg 0x1C = 0x" << std::hex << linkErrStatus[segs] << std::endl;
          std::cout << "Reg 0x38 = 0x" << std::hex << reg38Read[segs] << std::dec << std::endl;
          std::cout << "Reg 0x3c = 0x" << std::hex << reg3cRead[segs] << std::dec << std::endl;
          std::cout << "QPLL = " << csi.sail.PLL_Select << std::endl;
          jesdRef.ReadFromInternalJesd(hwc, 0x1C, linkErrStatus[segs]);
          std::cout << "Re-read 0x1c = 0x" << linkErrStatus[segs] << std::endl;
          //BREAKPOINT("ifFail", "after test", 1);
        }

        pass = true;
        bool failed(false);
        if(reg38Read[segs] != 0x10001)
        {
          std::cout << "Reg 0x38 Failure: 0x" << std::hex << reg38Read[segs] << std::dec << std::endl;
          std::cout << "Failed at Freq = 0x" << freq << " Seed = " << seed << std::endl;
          myfile << "Reg 0x38 Failure: 0x" << std::hex << reg38Read[segs] << std::dec << std::endl;
          myfile << "Failed at Freq = " << freq << " Seed = " << seed << std::endl;
          if(changeDec)
            myfile << "At Decimation = " << decimation[selDec] << std::endl;
          myfile << std::endl;
          ++reg38FailCount;
          allPassed = false;
          failed = true;
        }
        if((reg3cRead[segs] != 0xeeeeeeee) && (reg3cRead[segs] != 0xeeeeee) && (reg3cRead[segs] != 0xeeee) && (reg3cRead[segs] != 0xee) && (reg3cRead[segs] != 0xe))
        {
          std::cout << "Reg 0x3c Failure: 0x" << std::hex << reg3cRead[segs] << std::dec << std::endl;
          std::cout << "Failed at Freq = " << freq << " Seed = " << seed << std::endl;
          myfile << "Reg 0x3c Failure: 0x" << std::hex << reg3cRead[segs] << std::dec << std::endl;
          myfile << "Failed at Freq = " << freq << " Seed = " << seed << std::endl;
          if(changeDec)
            myfile << "At Decimation = " << decimation[selDec] << std::endl;
          myfile << std::endl;
          ++reg3cFailCount;
          allPassed = false;
          failed = true;
        }

        if(linkErrStatus[segs] != 0)
        {
          std::cout << "Reg 0x1C Failure: 0x " << std::hex << linkErrStatus[segs] << std::dec << std::endl;
          std::cout << "Failed at Freq = " << freq << " Seed = " << seed << std::endl;
          myfile << "Reg 0x1C Failure:\n";
          myfile << "Reg 0x1C Failure: 0x" << std::hex << linkErrStatus[segs] << std::dec << std::endl;
          if(changeDec)
            myfile << "At Decimation = " << decimation[selDec] << std::endl;
          myfile << std::endl;
          ++reg1cFailCount;
          allPassed =false;
          failed = true;
          int stat = linkErrStatus[segs] & 0x7;
          if (stat){
            ++lane0err[0];
            getErrStatus(stat, lane0err[1], lane0err[2], lane0err[3]);
          }
          stat = stat >> 3;

          stat = linkErrStatus[segs] & 0x7;
          if (stat){
            ++lane1err[0];
            getErrStatus(stat, lane1err[1], lane1err[2], lane1err[3]);
          }
          stat = stat >> 3;

          stat = linkErrStatus[segs] & 0x7;
          if (stat){
            ++lane2err[0];
            getErrStatus(stat, lane2err[1], lane2err[2], lane2err[3]);
          }
          stat = stat >> 3;

          stat = linkErrStatus[segs] & 0x7;
          if (stat){
            ++lane3err[0];
            getErrStatus(stat, lane3err[1], lane3err[2], lane3err[3]);
          }
          stat = stat >> 3;

          stat = linkErrStatus[segs] & 0x7;
          if (stat){
            ++lane4err[0];
            getErrStatus(stat, lane4err[1], lane4err[2], lane4err[3]);
          }
          stat = stat >> 3;

          stat = linkErrStatus[segs] & 0x7;
          if (stat){
            ++lane5err[0];
            getErrStatus(stat, lane5err[1], lane5err[2], lane5err[3]);
          }
          stat = stat >> 3;

          stat = linkErrStatus[segs] & 0x7;
          if (stat){
            ++lane6err[0];
            getErrStatus(stat, lane6err[1], lane6err[2], lane6err[3]);
          }
          stat = stat >> 3;

          stat = linkErrStatus[segs] & 0x7;
          if (stat){
            ++lane7err[0];
            getErrStatus(stat, lane7err[1], lane7err[2], lane7err[3]);
          }
          stat = stat >> 3;
        }
        if (failed)
          ++totalFails;
        ++segs;
      }
    } // for freq loop

    if ((loop % 500) == 0) // Save summary to file after every 500 * 100 loops
    {
      myfile << "Summary after " << runningCnt << " loops" << std::endl;
      myfile << "Reg 0x38 Fail Count: " << reg38FailCount << std::endl;
      myfile << "Reg 0x1C Fail Count: " << reg1cFailCount << std::endl;
      myfile << "Reg 0x3C Fail Count: " << reg3cFailCount << std::endl;
      myfile << std::endl;
      myfile << std::endl;

      myfile << "Lane     Total Errs     Not in Table Err     Disparity Err     Unexpected k-chars\n";
      myfile << "----     ----------     ----------------     -------------     ------------------\n";
      myfile << " 0            " << lane0err[0] << "                " << lane0err[1] << "                   " << lane0err[2] << "                   " << lane0err[3] << std::endl;
      myfile << " 0            " << lane1err[0] << "                " << lane1err[1] << "                   " << lane1err[2] << "                   " << lane1err[3] << std::endl;
      myfile << " 0            " << lane2err[0] << "                " << lane2err[1] << "                   " << lane2err[2] << "                   " << lane2err[3] << std::endl;
      myfile << " 0            " << lane3err[0] << "                " << lane3err[1] << "                   " << lane3err[2] << "                   " << lane3err[3] << std::endl;
      myfile << " 0            " << lane4err[0] << "                " << lane4err[1] << "                   " << lane4err[2] << "                   " << lane4err[3] << std::endl;
      myfile << " 0            " << lane5err[0] << "                " << lane5err[1] << "                   " << lane5err[2] << "                   " << lane5err[3] << std::endl;
      myfile << " 0            " << lane6err[0] << "                " << lane6err[1] << "                   " << lane6err[2] << "                   " << lane6err[3] << std::endl;
      myfile << " 0            " << lane7err[0] << "                " << lane7err[1] << "                   " << lane7err[2] << "                   " << lane7err[3] << std::endl;

      myfile << std::endl;
      myfile << std::endl;
    }
  }// for(int loop(0)

  // Display detailed summary to Dataviewer and output file at the end of the
  // execution
  std::cout << "Final Summary for " << runningCnt << " loops" << std::endl;
  std::cout << "Reg 0x38 Fail Count: " << reg38FailCount << std::endl;
  std::cout << "Reg 0x1C Fail Count: " << reg1cFailCount << std::endl;
  std::cout << "Reg 0x3C Fail Count: " << reg3cFailCount << std::endl;
  std::cout << std::endl;
  std::cout << std::endl;

  std::cout << "Lane     Total Errs     Not in Table Err     Disparity Err     Unexpected k-chars\n";
  std::cout << "----     ----------     ----------------     -------------     ------------------\n";
  std::cout << " 0            " << lane0err[0] << "                " << lane0err[1] << "                   " << lane0err[2] << "                   " << lane0err[3] << std::endl;
  std::cout << " 0            " << lane1err[0] << "                " << lane1err[1] << "                   " << lane1err[2] << "                   " << lane1err[3] << std::endl;
  std::cout << " 0            " << lane2err[0] << "                " << lane2err[1] << "                   " << lane2err[2] << "                   " << lane2err[3] << std::endl;
  std::cout << " 0            " << lane3err[0] << "                " << lane3err[1] << "                   " << lane3err[2] << "                   " << lane3err[3] << std::endl;
  std::cout << " 0            " << lane4err[0] << "                " << lane4err[1] << "                   " << lane4err[2] << "                   " << lane4err[3] << std::endl;
  std::cout << " 0            " << lane5err[0] << "                " << lane5err[1] << "                   " << lane5err[2] << "                   " << lane5err[3] << std::endl;
  std::cout << " 0            " << lane6err[0] << "                " << lane6err[1] << "                   " << lane6err[2] << "                   " << lane6err[3] << std::endl;
  std::cout << " 0            " << lane7err[0] << "                " << lane7err[1] << "                   " << lane7err[2] << "                   " << lane7err[3] << std::endl;

  std::cout << std::endl;
  std::cout << std::endl;

  myfile << "Final Summary after " << runningCnt << " loops" << std::endl;
  myfile << "Reg 0x38 Fail Count: " << reg38FailCount << std::endl;
  myfile << "Reg 0x1C Fail Count: " << reg1cFailCount << std::endl;
  myfile << "Reg 0x3C Fail Count: " << reg3cFailCount << std::endl;
  myfile << std::endl;
  myfile << std::endl;

  myfile << "Lane     Total Errs     Not in Table Err     Disparity Err     Unexpected k-chars\n";
  myfile << "----     ----------     ----------------     -------------     ------------------\n";
  myfile << " 0            " << lane0err[0] << "                " << lane0err[1] << "                   " << lane0err[2] << "                   " << lane0err[3] << std::endl;
  myfile << " 0            " << lane1err[0] << "                " << lane1err[1] << "                   " << lane1err[2] << "                   " << lane1err[3] << std::endl;
  myfile << " 0            " << lane2err[0] << "                " << lane2err[1] << "                   " << lane2err[2] << "                   " << lane2err[3] << std::endl;
  myfile << " 0            " << lane3err[0] << "                " << lane3err[1] << "                   " << lane3err[2] << "                   " << lane3err[3] << std::endl;
  myfile << " 0            " << lane4err[0] << "                " << lane4err[1] << "                   " << lane4err[2] << "                   " << lane4err[3] << std::endl;
  myfile << " 0            " << lane5err[0] << "                " << lane5err[1] << "                   " << lane5err[2] << "                   " << lane5err[3] << std::endl;
  myfile << " 0            " << lane6err[0] << "                " << lane6err[1] << "                   " << lane6err[2] << "                   " << lane6err[3] << std::endl;
  myfile << " 0            " << lane7err[0] << "                " << lane7err[1] << "                   " << lane7err[2] << "                   " << lane7err[3] << std::endl;

  myfile << std::endl;
  myfile << std::endl;

  std::cout << "Decimations Tested:\n";
  std::cout << "Decimation 2:  " << decimateBy2Count << std::endl;
  std::cout << "Decimation 3:  " << decimateBy3Count << std::endl;
  std::cout << "Decimation 4:  " << decimateBy4Count << std::endl;
  std::cout << "Decimation 6:  " << decimateBy6Count << std::endl;
  std::cout << "Decimation 8:  " << decimateBy8Count << std::endl;
  std::cout << "Decimation 10: " << decimateBy10Count << std::endl;
  std::cout << "Decimation 12: " << decimateBy12Count << std::endl;
  std::cout << "Decimation 16: " << decimateBy16Count << std::endl;

  std::cout << "Freq and Decimation Ranges:\n";
  std::cout << "1.9GHz to 2.5GHz: " << freqRange_1_9_to_2_5_count <<std::endl;
  std::cout << "1.9GHz to 2.7GHz: " << freqRange_1_9_to_2_7_count <<std::endl;

  std::cout << "Freq and Decimation Change Count: " << freqAndDecChangeCount << std::endl;
  std::cout << "Freq Change Only Count: " << freqChangeOnlyCount << std::endl;
  std::cout << "Decimation Change Only Count: " << decChangeOnlyCount << std::endl;

  myfile << "Decimations Tested:\n";
  myfile << "Decimation 2:  " << decimateBy2Count << std::endl;
  myfile << "Decimation 3:  " << decimateBy3Count << std::endl;
  myfile << "Decimation 4:  " << decimateBy4Count << std::endl;
  myfile << "Decimation 6:  " << decimateBy6Count << std::endl;
  myfile << "Decimation 8:  " << decimateBy8Count << std::endl;
  myfile << "Decimation 10: " << decimateBy10Count << std::endl;
  myfile << "Decimation 12: " << decimateBy12Count << std::endl;
  myfile << "Decimation 16: " << decimateBy16Count << std::endl;

  myfile << "Freq and Decimation Ranges:\n";
  myfile << "1.9GHz to 2.5GHz: " << freqRange_1_9_to_2_5_count <<std::endl;
  myfile << "1.9GHz to 2.7GHz: " << freqRange_1_9_to_2_7_count <<std::endl;

  myfile << "Freq and Decimation Change Count: " << freqAndDecChangeCount << std::endl;
  myfile << "Freq Change Only Count: " << freqChangeOnlyCount << std::endl;
  myfile << "Decimation Change Only Count: " << decChangeOnlyCount << std::endl;

  if (allPassed){
    std::cout << "All Passed!!!!\n";
    myfile << "All Passed!!!!\n";
  }
  else{
    std::cout << "Total Fails: " << totalFails << std::endl;
    myfile << "Total Fails: " << totalFails << std::endl;
  }

  myfile.close();
  csvfile.close();

  // put back to initial state
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test FPGA DDC
//
// It will set up for a Swept-S capture (FPGA DDC Enabled with cross segment sync) but then allow override of
// - the Input to the FPGA DDC via DDC_TEST_EN control
// - the FPGA DDS Sine Wave Generator Freq
// - the FPGA DDC FTW DIG_TUNE_H and DIG_TUNE_L values
// - the number of stages of FPGA decimation
// - the FPGA GAIN_2X state
//
// This test will confirm the FPGA DDC output is correct and in sync across all channels on a board
// This test is an Engineering Design Verification Test and not expected to be run as a part of SQA regression testing
//------------------------------------------------------------------------------
TEST(FpgaDDC)
{
  PrintTestName();

  // To force WDSP_DIG_PR_WAVEFORM_DATA::Read into non-sim logic
  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register& reg(hwc.getRegister());

  // Constants
  PinML pinML(Dig_OddA + Dig_EvenA);
  int numPins(pinML.GetNumPins());

  // Within a slot, each enabled site should capture the same exact thing, since everything is synchronized.
  //
  // Pin        SITE_1          SITE_2          SITE_3          SITE_4
  // ---------- --------------  --------------  --------------  --------------
  // Dig_OddA   @Slot0.DIG_1_A  @Slot0.DIG_3_A  @Slot1.DIG_1_A  @Slot1.DIG_3_A
  // Dig_EvenA  @Slot0.DIG_2_A  @Slot0.DIG_4_A  @Slot1.DIG_2_A  @Slot1.DIG_4_A

  const utl_IPinML iPinML = UTL_GetInternalPinML(pinML);
  Core::Resource pinRsrc(iPinML.GetFilteredTesterBusResource());
  Core::HWContext::ResourcePusher push(hwc, pinRsrc);

  unsigned captureSize(sweptNumSamples);
  unsigned utpAverages(1);
  bool isComplex(true);
  UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
  StringS waveNameS("FpgaDDC");

  //--------------------------------------------------------------------------
  // Test execution

  subTestHeader("Check Opvars & Capture Samples");

  bool ddcTestEnable(false);
  ddcTestEnable = boolVar("FpgaDDC_DDC_TEST_EN", ddcTestEnable);

  double testDDS_SineGenFreq(0.0); // Default (starting) Test DDS Sine Generator Frequency to use
  testDDS_SineGenFreq = floatVar("FpgaDDC_DDS_Freq", testDDS_SineGenFreq);

  uint32_t start_dig_tune_h(0);
  start_dig_tune_h = intVar ("FpgaDDC_FTW_Start_H", start_dig_tune_h);
  VERBOSE_CHECK(start_dig_tune_h <= 0x0000FFFFu);

  uint32_t start_dig_tune_l(0);
  start_dig_tune_l = intVar ("FpgaDDC_FTW_Start_L", start_dig_tune_l);

  unsigned64 startTuningWord((static_cast<unsigned64>(start_dig_tune_h) << 32) | start_dig_tune_l);

  uint32_t ftwSweepNumSteps(0);
  ftwSweepNumSteps = intVar ("FpgaDDC_FTW_Sweep_Steps", ftwSweepNumSteps);
  unsigned loopCount(1 + ftwSweepNumSteps);
  UnsignedM loopCountM(loopCount);

  uint32_t ftwSweepIncrement_h(0);
  ftwSweepIncrement_h = intVar ("FpgaDDC_FTW_Sweep_Increment_H", ftwSweepIncrement_h);
  VERBOSE_CHECK(ftwSweepIncrement_h <= 0x0000FFFFu);

  uint32_t ftwSweepIncrement_l(0);
  ftwSweepIncrement_l = intVar ("FpgaDDC_FTW_Sweep_Increment_L", ftwSweepIncrement_l);

  unsigned64 ftwSweepIncrement((static_cast<unsigned64>(ftwSweepIncrement_h) << 32) | ftwSweepIncrement_l);

  unsigned64 finalTuningWord(ftwSweepNumSteps * ftwSweepIncrement);
  finalTuningWord += startTuningWord;
  uint32_t final_dig_tune_h(static_cast<uint32_t>(finalTuningWord >> 32) & 0x0000FFFFu);
  VERBOSE_CHECK(final_dig_tune_h <= 0x0000FFFFu);

  std::string sailBlk2DecimationStages;
  sailBlk2DecimationStages = stringVar("FpgaDDC_Blk2DecStages", sailBlk2DecimationStages);

  // find fpgaBlk2DecimationStages to execute
  //  N.B. Since a complex capture will be performed, the number of FPGA Decimation stages must be 1 or more.
  // Put in own block to keep variables in this block.
  std::vector<int> fpgaBlk2DecimationStages;
  {
    int numFpgaBlk2DecimationStages(0);
    std::size_t start(0);
    std::size_t end(0);
    std::size_t len(0);
    end = sailBlk2DecimationStages.find(',', start);
    while ( end != std::string::npos ) {
      len = end - start;
      numFpgaBlk2DecimationStages = std::stoi(sailBlk2DecimationStages.substr(start, len));
      VERBOSE_CHECK((1 <= numFpgaBlk2DecimationStages) && (numFpgaBlk2DecimationStages <= 9));
      fpgaBlk2DecimationStages.push_back(numFpgaBlk2DecimationStages);
      start = end + 1;
      end = sailBlk2DecimationStages.find(',', start);
    }
    // Get the last index
    len = end - start;
    numFpgaBlk2DecimationStages = std::stoi(sailBlk2DecimationStages.substr(start, len));
    VERBOSE_CHECK((1 <= numFpgaBlk2DecimationStages) && (numFpgaBlk2DecimationStages <= 9));
    fpgaBlk2DecimationStages.push_back(numFpgaBlk2DecimationStages);
    //int numfpgaBlk2DecimationStages = fpgaBlk2DecimationStages.size();
  }

  int forceGain2x(-1);  // 0 = DIG_DSP.GAIN_2X=0; 1 = DIG_DSP.GAIN_2X=1; all other values mean don't override the DIG_DSP.GAIN_2X value
  forceGain2x = intVar ("FpgaDDC_Force_GAIN_2X", forceGain2x);

  double TRIG_DELAY(25e-6);
  TRIG_DELAY = floatVar("FpgaDDC_TriggerDelay", TRIG_DELAY);

  FloatS    ignoreConverterRate (12.34); // ignored for SweptS
  UnsignedS ignoreDecimationRatio(5678); // ignored for SweptS
  UnsignedS ignoreSamples(captureSize);  // ignored by WDSP
  bool      isUtpSync(true);
  bool      isDdc(true);     // ignored for SweptS hardcoded to true
  bool      isSweptS(true);

  // Get Clock Params for Swept-S testing
  UTL_DSP_CLOCK_PARAMS_STRUCT st(ignoreConverterRate, ignoreDecimationRatio, ignoreSamples, isDdc, isSweptS);
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_CLOCK_PARAMS, pinML, st));

  // define waveform with clock params from the driver
  // This is used to get the basic capture setup via Prepare. However this test will subsequently modify some of that setup (as needed).

  double converterRate(st.ComputedConverterRate[utl_Sites::GetFirstActiveSite()]); // should be real converter rate
  unsigned effectiveDecimationRatio(st.ComputedDecimationRatio[utl_Sites::GetFirstActiveSite()]); // 192, adcDec=3, downsampling=4, fpgadecimation=16
  DefineWaveform defineWaveform (waveNameS, pinML, captureSize, converterRate, effectiveDecimationRatio, utpAverages, loopCountM, complexOrReal);
  UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

  for ( auto numFpgaBlk2DecimationStages : fpgaBlk2DecimationStages ) {
    if ( (numFpgaBlk2DecimationStages < 1) || (9 < numFpgaBlk2DecimationStages) ) {
        std::cout << "** Skipping requested invalid number of Fpga Blk2 Decimation Stages = " << numFpgaBlk2DecimationStages << std::endl;
        continue;
    }

    std::stringstream ss;
    ss << "Test using " << numFpgaBlk2DecimationStages << " stage(s) of Blk2Decimation";
    subTestHeader(ss.str());

    // Set timeout
    double effectiveSampleRate(converterRate / (sweptAdcDecimation * sweptFpgaDownsample * (1 << numFpgaBlk2DecimationStages)));
    // No need to set timeout since the caller of the CaptureStatus property manages the timeout
    //double timeOutSec(1.25*GetCaptureTime(isComplex, utpAverages, captureSize, effectiveSampleRate)); // 25% greater than expected capture time
    //dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

    // Downconversion Note: for SweptS the ADC NCO will be turned off and the FPGA NCO will be used
    FloatM1D carrierM1D(numPins, 123.0), iFreqM1D(numPins, 0.0); // arbitrary valid values
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, UTL_DSP_DOWNCONVERSION_STRUCT(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, carrierM1D, iFreqM1D)));

    // UTP sync mode
    BoolM1D utpSyncM1D(numPins, isUtpSync);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, pinML, utpSyncM1D));

    // DDC sync mode
    BoolM1D syncDdcM1D(numPins, isDdc);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SYNCHRONIZE_DDC, pinML, syncDdcM1D)); // not used by WDSP

    // Connect internal triggers
    ConnectTriggerInternal(pinML);

    // Enable TuningWord pins
    unsigned64 dummyTW(0);
    unsigned dummyAvgs(0);
    unsigned maxUtpAvgs(0);
    std::vector<double> dummyFirFilters;
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, pinML,
                                 UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_ENABLE_SWEPTS_TASK, dummyTW, sweptNumSamples, utpAverages, loopCount, maxUtpAvgs, sweptSFirFilterCoefficients)));

    VERBOSE_CHECK_EQUAL(utpAverages, maxUtpAvgs);
    if (utpAverages != maxUtpAvgs) {
      std::cout << "utpAverages:" << utpAverages << " maxUtpAvgs:" << maxUtpAvgs << std::endl;
    }

    // Prepare
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    hwc.usDelay().wait(); // Assure we wait for any backgrounded activity before talking directly to the WDSP.
    // Setup the FPGA DDC TEST mode, FPGA Decimation and FPGA Gain_2x controls
    double expectedFreq(0.0);
    uint32_t digDspRegVal(DIG_DSP_DDC_TEST_EN_WE);
    if ( ddcTestEnable ) {
      digDspRegVal |= DIG_DSP_DDC_TEST_EN;
      unsigned64 const ftwMultiplier(1LL << 48);
      // From the Sailboat FPGA FS Table 4 : FPGA JESD Clock Divides for Different ADC Modes;
      // at the sweptAdcDecimation of 3 that is used for this test, the FPGA JESD Clock Divide is 12.
      double const fpgaClkDiv(12.0);
      double Fjesd = converterRate / fpgaClkDiv;
      expectedFreq = double((double(startTuningWord - 0.5) * Fjesd) / ftwMultiplier);
    } else {
      // Set up and enable FPGA DDS
      // In order for the cross segment alignment to also align the TestDDS output,
      // this step needs to happen before the DIG_XSEG_CTL.UTP_SYNC is issued
      // which is right after the FPGA DDC Tuning Words are written.
      VERBOSE_CHECK_EQUAL(true, SetDDSSineGenerator(hwc, true, testDDS_SineGenFreq));
      expectedFreq = testDDS_SineGenFreq;
    }
    // Need to keep the Power Decimation in sync with the FPGA Blk2 decimation to avoid capture acquisition timeouts
    digDspRegVal |= (DIG_DSP_FPGA_DSP_DECIM_WE | ((numFpgaBlk2DecimationStages & DIG_DSP_FPGA_DSP_DECIM) << DIG_DSP_FPGA_DSP_DECIM_OFFSET));
    digDspRegVal |= (DIG_DSP_FPGA_PWR_DECIM_WE | ((numFpgaBlk2DecimationStages & DIG_DSP_FPGA_PWR_DECIM) << DIG_DSP_FPGA_PWR_DECIM_OFFSET));
    if ( 0 == forceGain2x ) {
      digDspRegVal |= DIG_DSP_GAIN_2X_WE;
    } else if ( 1 == forceGain2x ) {
      digDspRegVal |= (DIG_DSP_GAIN_2X_WE | DIG_DSP_GAIN_2X);
    }
    for (Core::SegmentRsrcIter segIter(pinRsrc); !segIter.atEnd(); ++segIter) {
      reg.setResource(*segIter);
      reg.write(DIG_DSP, digDspRegVal);
    }

    UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();

    // Program dig for desired trigger delay
    const FloatM1D trigDelay(numPins, TRIG_DELAY);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_DELAY, pinML, trigDelay));

    // Arm digitizer
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));

    BREAKPOINT("FpgaDDCTest", "After SweptS Armed", 1);

    // Get the capture time
    double captureTimePerTrigger(GetMaxCaptureTimePerTrigger(pinML, isComplex, isUtpSync, captureSize, utpAverages, effectiveSampleRate));

    // Setup for capture
    unsigned numTriggersSent(0);
    UTL_DSP_CAPTURE_STATUS_STRUCT captureStatus(UTL_DSP_CAPTURE_STATUS_LOOP_COMPLETE_TASK, numTriggersSent, loopCount, captureTimePerTrigger);
    captureStatus.Status.Resize(numPins, true);

    // Perform the capture
    unsigned64 ftw(startTuningWord);
    for ( uint32_t step(0); step <= ftwSweepNumSteps; ++step, ftw += ftwSweepIncrement ) {

      // Write FPGA TuningWord
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, pinML, UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_WRITE_TASK, ftw, dummyAvgs, dummyFirFilters)));

      BREAKPOINT("FpgaDDCTest", "Before SweptS Trigger", 1);

      // Start the capture
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_GENERATE_TRIGGERS, pinML, 1));
      ++numTriggersSent;

      // Wait for capture to complete or timeout
      captureStatus.NumTriggersSent = numTriggersSent;
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_CAPTURE_STATUS, pinML, captureStatus));
      CHECK_EQUAL(false, captureStatus.Status.AnyEqual(false));
    }

    // Set the dig trigger delay to 0
    const FloatM1D trigNoDelay(numPins, 0.0);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_DELAY, pinML, trigNoDelay));

    // Disconnect trigger
    DisconnectTrigger(pinML, DSP_TRIGGER_START);

    // Disable SweptS
    // Note: RF Instrument measure setup enables/disables upon entry and RF Instrument Swept Start disables on exit;
    //       but for this HUT, we need to explicitly disable it
    UTL_DSP_TUNING_WORD_STRUCT disableTwStruct(UTL_DSP_TUNING_WORD_DISABLE_SWEPTS_TASK, dummyTW, dummyAvgs, dummyFirFilters);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, pinML, disableTwStruct));

    if ( ddcTestEnable ) {
      for (Core::SegmentRsrcIter segIter(pinRsrc); !segIter.atEnd(); ++segIter) {
        reg.setResource(*segIter);
        reg.write(DIG_DSP, DIG_DSP_DDC_TEST_EN_WE);  // Disable the DDC TEST mode
      }
    } else {
      // Disable FPGA DDS
      VERBOSE_CHECK_EQUAL(true, SetDDSSineGenerator(hwc, false));
    }

    // Double check : Wait for capture completion or timeout across all used pins
    BoolM1D timeout(numPins);
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, timeout));
    CHECK_EQUAL(false, timeout.AnyEqual(true));

    // Read captured values
    // - amplitude should be 1.0
    unsigned  readRawOffset(0);
    UnsignedM readRawOffsetM(readRawOffset);
    unsigned readSize(2*captureSize*loopCount); // 2x for complex
    FloatM2D dataM2DAct(numPins, readSize, -999.0);
    std::string timeNow = currentDateTime();

    for (int pinIndex(0); pinIndex < numPins; ++pinIndex) {
      VERBOSE(ReadRaw(pinML[pinIndex], waveform, readRawOffsetM, readSize, dataM2DAct, pinIndex));

      if (enableVerbose) {
        std::ostringstream filename;
        filename << "/tmp/TestFpgaDDC_" << pinML[pinIndex] << "_Blk2Dec_" << numFpgaBlk2DecimationStages << "_" << timeNow << ".txt";
        DumpCapture(dataM2DAct[pinIndex], filename.str().c_str());
      }
    }

    subTestHeader(" <Check Phase Alignment within Segment> ");
    BREAKPOINT("FpgaDDCTest", "Before Phase Check", 1);

    // Verify that the phase captured for each channel is the same
    // - N.B. This code is highly dependent on the adapterboard pin map. Changing that pin map will probably require a change in this code.

    for ( int pinIndex(1); pinIndex < numPins; ++pinIndex ) {
      if ( enableVerbose ) {
        std::cout << "Checking pinIndex 0 (" << pinML[0] << ") capture matches pinIndex " << pinIndex << " (" << pinML[pinIndex] << ")" << std::endl;
      }

      // Confirm that each pin captured the same thing (this does not check that each site of a pin captured the same thing)
      CHECK_EQUAL(dataM2DAct[0], dataM2DAct[pinIndex]);

#if 0  // Can't use the following because there is no cross segment alignment across boards(slots)
      FloatM1D dataM1DExp(dataM2DAct[pin_index].Slice(0, readSize - 1));
      CHECK_EQUAL(dataM1DExp, dataM2DAct[pin_index]);
#endif
    }

    {
      // Confirm that each active site of a pin (for a given board) captured the same thing

      int pinIndex(0);  // 0 : Dig_OddA; 1 : Dig_EvenA
      uint32_t l_activeSiteMask(0);

      FloatM1D iArrayM1D,   qArrayM1D;
      FloatM1D realResults, complexResults;
      FloatM   phaseI,      phaseQ;
      FloatM   phaseDiff;
      GetIAndQArrayFromComplexCapture(dataM2DAct[pinIndex], iArrayM1D, qArrayM1D);

      // TODO : if debug, save the iarrayM1D and qArrayM1D to a .csv file

      if ( 1 == loopCount ) {
        // Calculate the phase for the I and Q data in radians
        realResults = MATH.BestFitSine(iArrayM1D, FloatM(expectedFreq), FloatM(effectiveSampleRate), UnsignedM(iArrayM1D.GetSize()));
        complexResults = MATH.BestFitSine(qArrayM1D, FloatM(expectedFreq), FloatM(effectiveSampleRate), UnsignedM(qArrayM1D.GetSize()));
      }

      for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
        SITE site(sItr.GetValue());
        // Find 2 active sites that are on the same board but different segments
        l_activeSiteMask |= (1 << (site-1));

        if ( 1 == loopCount ) {
          // Convert Phase from Radians to Degrees
          double capturePhaseI(realResults[site][1]);
          double capturePhaseQ(complexResults[site][1]);

          capturePhaseI = MATH.Deg(capturePhaseI);
          capturePhaseQ = MATH.Deg(capturePhaseQ);
          //if (capturePhaseQ < -90)
          //  capturePhaseQ += 360.0;

          phaseI[site] = capturePhaseI;
          phaseQ[site] = capturePhaseQ;
          phaseDiff[site] = (capturePhaseI - capturePhaseQ);
        }
      }

      if ( 0x3 == (l_activeSiteMask & 0x3) ) {
        // Confirm the captured values of these 2 sites are the same
        subTestHeader(" <Check Phase Alignment Across Segments for Sites 1 & 2> ");
        if (isDebug()) {
          std::cout << "iArray Signal Phase(degrees) : Site 1 = " << phaseI[SITE_1] << ", Site 2 = " << phaseI[SITE_2] << std::endl;
          std::cout << "qArray Signal Phase(degrees) : Site 1 = " << phaseQ[SITE_1] << ", Site 2 = " << phaseQ[SITE_2] << std::endl;
          std::cout << "Phase Difference(degrees) : Site 1 = " << std::setprecision(12) << phaseDiff[SITE_1] << ", Site 2 = " << phaseDiff[SITE_2] << std::endl;
        }
        CHECK_EQUAL(phaseI[SITE_1], phaseI[SITE_2]);
        CHECK_EQUAL(phaseQ[SITE_1], phaseQ[SITE_2]);

        for ( int idx(0); idx < readSize; ++idx ) {
          double seg1Val(dataM2DAct[SITE_1][pinIndex][idx]);
          double seg2Val(dataM2DAct[SITE_2][pinIndex][idx]);
          if ( enableVerbose && (seg1Val != seg2Val) ) {
            unsigned seg1Chan(pinIndex + 1);
            unsigned seg2Chan(seg1Chan + numPins);
            std::cout << "Phase Error@SampleIndex " << idx << ", Pin " << pinML[pinIndex] << ", Chan " << seg1Chan << " vs Chan " << seg2Chan << std::endl;
          }
          CHECK_EQUAL(seg1Val, seg2Val);
        }
      }

      if ( 0xC == (l_activeSiteMask & 0xC) ) {
        // Confirm the captured values of these 2 sites are the same
        subTestHeader(" <Check Phase Alignment Across Segments for Sites 3 & 4> ");
        if (isDebug()) {
          std::cout << "iArray Signal Phase(degrees) : Site 3 = " << phaseI[SITE_3] << ", Site 4 = " << phaseI[SITE_4] << std::endl;
          std::cout << "qArray Signal Phase(degrees) : Site 3 = " << phaseQ[SITE_3] << ", Site 4 = " << phaseQ[SITE_4] << std::endl;
          std::cout << "Phase Difference(degrees) : Site 3 = " << std::setprecision(12) << phaseDiff[SITE_3] << ", Site 4 = " << phaseDiff[SITE_4] << std::endl;
        }
        CHECK_EQUAL(phaseI[SITE_3], phaseI[SITE_4]);
        CHECK_EQUAL(phaseQ[SITE_3], phaseQ[SITE_4]);

        for ( int idx(0); idx < readSize; ++idx ) {
          double seg1Val(dataM2DAct[SITE_3][pinIndex][idx]);
          double seg2Val(dataM2DAct[SITE_4][pinIndex][idx]);
          if ( enableVerbose && (seg1Val != seg2Val) ) {
            unsigned seg1Chan(pinIndex + 1);
            unsigned seg2Chan(seg1Chan + numPins);
            std::cout << "Phase Error@SampleIndex " << idx << ", Pin " << pinML[pinIndex] << ", Chan " << seg1Chan << " vs Chan " << seg2Chan << std::endl;
          }
          CHECK_EQUAL(seg1Val, seg2Val);
        }
      }
    }
  }

#if 0  // TODO = FIXME when the test supports looping over FTW's
  unsigned readSizePerLoop(readSize);
  unsigned readSize(loopCount * readSizePerLoop);
  for (int pin_index(0); pin_index < numPins; ++pin_index) {
    FloatM1D dataM1DExp(readSize, -999.0);
    for(int loop(0); loop<loopCount; ++loop) {
      unsigned readSizeOffset(loop*readSize);
      int loopIdx(loop*readSizePerLoop);
      const FloatM1D &sliceDataM1D(dataM2DAct[pin_index].Slice(readSizeOffset, readSizeOffset + readSizePerLoop - 1)); // Get the offset slice

      for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
        SITE site(sItr.GetValue());
        for(int idx(0); idx < readSizePerLoop; ++idx) {
          dataM1DExp[site][loopIdx+idx] = sliceDataM1D[site][idx];
        }
      }
    }

    VERBOSE_CHECK(checkClosePinM(pinML[pin_index], dataM1DExp, dataM2DAct[pin_index], 0.0));
  }
#endif

  BREAKPOINT("FpgaDDCTest", "Before Initialize@EOT", 1);

  // cleanup INITIALIZE will turn off the FPGA DDC.
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
TEST(MeasureSwept)
{
  PrintTestName();

  //--------------------------------------------------------------------------
  // Test constants
  StringS waveNameS("MeasureSwept");

  // Dig_OddA must be included in the pinML
  // Note: Only run for 1 pin (multiple pins may hide potential fw issues)
  PinML pinML("Dig_OddA");
  int numPins(pinML.GetNumPins());

  // Within a slot, each enabled site should capture the same exact thing, since everything is synchronized.
  //
  // Pin        SITE_1          SITE_2          SITE_3          SITE_4
  // ---------- --------------  --------------  --------------  --------------
  // Dig_OddA   @Slot0.DIG_1_A  @Slot0.DIG_3_A  @Slot1.DIG_1_A  @Slot1.DIG_3_A
  // Dig_EvenA  @Slot0.DIG_2_A  @Slot0.DIG_4_A  @Slot1.DIG_2_A  @Slot1.DIG_4_A

  const bool isComplex(true); // SweptS is alway complex
  UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);

  unsigned  utpAverages(16); // RD uses 16
  UnsignedM utpAveragesM(utpAverages);
  unsigned  captureSize(ComputeCaptureSize(isComplex, sweptNumSamples));
  UnsignedM captureSizeM(captureSize);
  bool      isUtpSync(true);
  bool      isSweptS(true);

  // arbitrary values for testing
  unsigned  measureFreqSetSize(381); // RD uses REDDRAGON_SWEPT_MEASURE_SWEEP_FREQUENCIES
  unsigned  numCouplerTests(2); // RD uses 2 (incident, reflection)
  unsigned  loopCount(numCouplerTests * measureFreqSetSize);
  UnsignedM loopCountM(loopCount);

  // pick ddcFreq so wdsp driver sets ddc tuning word for 100e6
  // From the wdsp driver perspective we want loFreq = 100e6 so ddcFreq = 95.1e6 for calculating tuning word.
  double ddcFreq(95.1e6);
  double desiredDdcFreq(100e6);
  double ddsFreq(96e6);
  double diffFreq(desiredDdcFreq - ddsFreq); // 4MHz picked to be under 5MHz SweptS bandwidth

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  utl_IPinML iPins = UTL_GetInternalPinML(pinML);
  Core::Resource rsrc(iPins.GetInternalTesterBusResourceId());
  reg.setResource(rsrc);
  Core::HWContext::ResourcePusher push(hwc, rsrc);

  //--------------------------------------------------------------------------
  // Test execution

  bool ddcTestEnable(false);
  ddcTestEnable = boolVar("MeasureSwept_DDC_TEST_EN", ddcTestEnable);

  //--------------------------------------------------------------------------
  // Conduct DSP parts of REDDRAGON_DATA::CreateSweptMeasureTuningWords()
  //--------------------------------------------------------------------------

  // Just create a single frequency for simplicity
  unsigned64 tuningWord(0);
  unsigned dummyAvgs(0);
  unsigned maxUtpAvgs(0);
  std::vector<double> dummyFirFilters;
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, pinML, UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_GET_FTW_TASK, tuningWord, ddcFreq, dummyAvgs, dummyFirFilters)));

  //--------------------------------------------------------------------------
  // Conduct DSP parts of RF.SetMeasure1PortSwept(rfPins, Level, StartFrequency, StopFrequency, FrequencyStep, Averages)
  //--------------------------------------------------------------------------

  // Calculate actual sample rate and decimation
  FloatS    sampleRate (12.8e6);    // ignored for SweptS
  UnsignedS decimationRatio(48); // ignored for SweptS
  UnsignedS samples(128);   // ignored by WDSP

  UTL_DSP_CLOCK_PARAMS_STRUCT st_clock_params(sampleRate, decimationRatio, samples, isComplex, isSweptS);
  VERBOSE(dspPM ->WriteProperty(UTL_DSP_PR_CLOCK_PARAMS, pinML, st_clock_params));
  UnsignedM decimationRatioM  (st_clock_params.ComputedDecimationRatio);
  FloatM converterRateM       (st_clock_params.ComputedConverterRate);
  FloatM effectiveSampleRateM (st_clock_params.ComputedSampleRate);
  double effectiveSampleRate(effectiveSampleRateM[utl_Sites::GetFirstActiveSite()]);

  // DefineWaveform
  DefineWaveform defineWaveform (waveNameS, pinML, captureSizeM, converterRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
  UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

  // Downconversion Note: for SweptS the ADC NCO will be turned off and the FPGA NCO will be used
  FloatM1D carrierM1D(numPins, 123.0), iFreqM1D(numPins, 0.0); // arbitrary valid values
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, UTL_DSP_DOWNCONVERSION_STRUCT(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, carrierM1D, iFreqM1D)));

  // UTP sync mode
  BoolM1D utpSyncM1D(numPins, true);
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, pinML, utpSyncM1D));

  // DDC sync mode
  BoolM1D syncDdcM1D(numPins, true);
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SYNCHRONIZE_DDC, pinML, syncDdcM1D)); // not used by WDSP

  // Connect internal triggers
  ConnectTriggerInternal(pinML);

  //--------------------------------------------------------------------------
  // Conduct DSP parts of RF.Prepare
  //--------------------------------------------------------------------------

  // Enable SweptS
  UTL_DSP_TUNING_WORD_STRUCT enableTwStruct(UTL_DSP_TUNING_WORD_ENABLE_SWEPTS_TASK, tuningWord, sweptNumSamples, utpAverages, loopCount, maxUtpAvgs, sweptSFirFilterCoefficients);
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, pinML, enableTwStruct));

  VERBOSE_CHECK_EQUAL(utpAverages, maxUtpAvgs);
  if (utpAverages != maxUtpAvgs) {
    std::cout << "utpAverages:" << utpAverages << " maxUtpAvgs:" << maxUtpAvgs << std::endl;
  }

  // check FirFilters are enabled
  {
    unsigned expFirFiltCtrl(INIT_FIR_FILT_CTRL);
    utl_IPinML iPins = UTL_GetInternalPinML (pinML);
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    for (Core::RsrcItemIter itemItr(rsrc); !itemItr.atEnd(); ++itemItr) {
      int slot = itemItr.getSlotId();
      std::string adcRsrcName, adcRegbusName;
      WDSPConfigSupport::getAdcRsrcStrFromRelId(itemItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
      Core::Resource adcRsrc(adcRsrcName);
      reg.setResource(adcRsrc);
      unsigned actFirFiltCtrl(reg.read(FIR_FILT_CTRL) & INIT_FIR_FILT_CTRL);
      VERBOSE_CHECK_EQUAL(expFirFiltCtrl, actFirFiltCtrl);
      if (expFirFiltCtrl != actFirFiltCtrl)
        std::cout << std::hex << "expFirFiltCtrl 0x" << expFirFiltCtrl << " actFirFiltCtrl 0x" << actFirFiltCtrl << std::dec << std::endl;
    }
  }

  // Prepare
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

  hwc.usDelay().wait(); // Assure we wait for any backgrounded activity before talking directly to the WDSP.
  // Setup the DDC TEST mode
  uint32_t ddcTestRegVal(DIG_DSP_DDC_TEST_EN_WE);
  if ( ddcTestEnable ) {
    ddcTestRegVal |= DIG_DSP_DDC_TEST_EN;
  } else {
    // Generate the signal that the swg would generate for this frequency
    // In order for the cross segment alignment to also align the TestDDS output,
    // this step needs to happen before the DIG_XSEG_CTL.UTP_SYNC is issued
    // which is right after the FPGA DDC Tuning Words are written.
    SetDDSSineGenerator(hwc, true, ddsFreq); // amplitude should be 1.0
  }

  for (Core::SegmentRsrcIter segIter(rsrc); !segIter.atEnd(); ++segIter) {
    reg.setResource(*segIter);
    reg.write(DIG_DSP, ddcTestRegVal);
  }

  // Verify DIG_DSP_GAIN_2X is set
  IntM1D actDigDsp = ReadRegister(DIG_DSP, reg, pinML);
  IntM1D expDigDsp(numPins, DIG_DSP_GAIN_2X);
  VERBOSE_CHECK(checkEqual(pinML, expDigDsp, (actDigDsp & DIG_DSP_GAIN_2X)));

  // Verify DIG_CONTROL_DDC_EN is set
  IntM1D actDigControl = ReadRegister(DIG_CONTROL, reg, pinML);
  IntM1D expDigControl(numPins, DIG_CONTROL_DDC_EN);
  VERBOSE_CHECK(checkEqual(pinML, expDigControl, (actDigControl & DIG_CONTROL_DDC_EN)));

  // Verify DIG_XSEG_CTL_DDC_EN is set
  IntM1D actDigXsegCtl = ReadRegister(DIG_XSEG_CTL, reg, pinML);
  IntM1D expDigXsegCtl(numPins, DIG_XSEG_CTL_DDC_EN);
  VERBOSE_CHECK(checkEqual(pinML, expDigXsegCtl, (actDigXsegCtl & DIG_XSEG_CTL_DDC_EN)));

  // Verify that ADC Nco is off
  VERBOSE_CHECK(checkEqual(false, IsNcoOn(pinML)));

  //--------------------------------------------------------------------------
  // Conduct DSP parts of RF.StartMeasure
  //--------------------------------------------------------------------------

  UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();

  // Program dig for positive trigger delay
  double const TRIG_DELAY(25e-6);
  const FloatM1D trigDelay(numPins, TRIG_DELAY);
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_DELAY, pinML, trigDelay));

  // Arm digitizer
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));

  BREAKPOINT("SweptSTest", "After SweptS Armed", 1);

  // No need to set timeout since the caller of the CaptureStatus property manages the timeout

  // Get the capture time
  double captureTimePerTrigger(GetMaxCaptureTimePerTrigger(pinML, isComplex, isUtpSync, captureSize, utpAverages, effectiveSampleRate));

  // Setup for capture
  unsigned numTriggersSent(0);
  UTL_DSP_CAPTURE_STATUS_STRUCT captureStatus(UTL_DSP_CAPTURE_STATUS_LOOP_COMPLETE_TASK, numTriggersSent, loopCount, captureTimePerTrigger);
  captureStatus.Status.Resize(numPins, true);

  // Perform the capture
  for(int freq(0); freq < measureFreqSetSize; ++freq) { // just 1 frequency for simplification

    // Write the TW
    dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, pinML, UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_WRITE_TASK, tuningWord, dummyAvgs, dummyFirFilters));

    for(int coupler(0); coupler < numCouplerTests; ++coupler) { // just 1 coupler for simplification

      BREAKPOINT("SweptSTestBeforeTrigger", "Before SweptS Trigger", 1);

      // Start the capture
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_GENERATE_TRIGGERS, pinML, 1));
      ++numTriggersSent;

      // Wait for capture to complete or timeout
      captureStatus.NumTriggersSent = numTriggersSent;
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_CAPTURE_STATUS, pinML, captureStatus));
      CHECK_EQUAL(false, captureStatus.Status.AnyEqual(false));
    }
  }

  // Set the dig POS Trigger delay to 0
  const FloatM1D trigNoDelay(numPins, 0.0);
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_DELAY, pinML, trigNoDelay));

  // Disconnect trigger
  DisconnectTrigger(pinML, DSP_TRIGGER_START);

  // Disable SweptS
  // Note: RF Instrument measure setup enables/disables upon entry and RF Instrument Swept Start disables on exit;
  //       but for this HUT, we need to expicitly disable it
  UTL_DSP_TUNING_WORD_STRUCT disableTwStruct(UTL_DSP_TUNING_WORD_DISABLE_SWEPTS_TASK, tuningWord, dummyAvgs, dummyFirFilters);
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, pinML, disableTwStruct));

  if ( ddcTestEnable ) {
    for (Core::SegmentRsrcIter segIter(rsrc); !segIter.atEnd(); ++segIter) {
      reg.setResource(*segIter);
      reg.write(DIG_DSP, DIG_DSP_DDC_TEST_EN_WE);  // Disable the DDC TEST mode
    }
  } else {
    // Stop the signal that the swg would generate
    SetDDSSineGenerator(hwc, false);
  }

  //--------------------------------------------------------------------------
  // Conduct DSP parts of UTL_REDDRAGON_PR_SWEPT_1PORT_MEASURE_READ::Read
  //--------------------------------------------------------------------------

  // Wait for capture completion or timeout across all used pins
  BoolM1D timeout(numPins);
  VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, timeout));
  CHECK_EQUAL(false, timeout.AnyEqual(true));

  BREAKPOINT("SweptSTest", "Before ReadRaw", 1);

  // Read captured values
  unsigned  readRawOffset(0);
  UnsignedM readRawOffsetM(readRawOffset);
  unsigned readSize(2*captureSize*loopCount); // 2x for complex, loopCount = 1
  FloatM2D dataM2DAct(numPins, readSize, -999.0);
  std::string timeNow = currentDateTime();
  uint32_t l_activeSiteMask(0);  // this will be used to find 2 active sites that are on the same board but different segments

  for (int pinIndex(0); pinIndex < numPins; ++pinIndex) {
    // Read the captured data for each active site mapped to this pin
    VERBOSE(ReadRaw(pinML[pinIndex], waveform, readRawOffsetM, readSize, dataM2DAct, pinIndex));

    if (enableVerbose) {
      std::ostringstream filename;
      filename << "/tmp/TestMeasureSwept_" << pinML[pinIndex] << "_" << timeNow << ".txt";
      DumpCapture(dataM2DAct[pinIndex], filename.str().c_str());
    }

    BREAKPOINT("SweptSTest", "Before UTP Sync Check", 1);
      
    std::stringstream subTitle;
    subTitle << "Check UTP Synchronization between Loops for Pin " << pinML[pinIndex];
    subTestHeader(subTitle.str());

    IntS loops = measureFreqSetSize*numCouplerTests;
    FloatS DDSFreq = 96 MHz;
    FloatS DDCFreq = 100 MHz;
    FloatS IFFreq = DDCFreq-DDSFreq;
    IntS samplesPerLoop = 128;
    FloatS FF = sampleRate/samplesPerLoop;
    int tBin = samplesPerLoop - (IFFreq/FF);

    FloatM1D cplx(dataM2DAct[pinIndex]);

    for(int floop = 0;floop<measureFreqSetSize;++floop)
    {
      int sstart = floop*4*samplesPerLoop;
      int sstop = sstart + samplesPerLoop*2-1;

      FloatM1D incident = cplx.Slice(sstart, sstop);

      sstart+=samplesPerLoop*2;
      sstop+=samplesPerLoop*2;

      FloatM1D reflect = cplx.Slice(sstart, sstop);

      FloatM1D fdi = MATH.ComplexFFT(incident);
      FloatM1D fdr = MATH.ComplexFFT(reflect);
      FloatM1D incBin =  fdi.Slice(tBin*2, tBin*2+1);
      FloatM1D refBin = fdr.Slice(tBin*2, tBin*2+1);

      FloatM1D cdiv = MATH.ComplexDivide(incBin, refBin);
      FloatM phase = MATH.Deg( MATH.ATan2(cdiv[1], cdiv[0]));

      //std::cout<<"Inc/RefLoop Num: "<<floop<<" Phase Diff = "<< phase <<std::endl;
      // Phase angle between 2 consecutive UTP synchronized loops should be 0
      CHECK_EQUAL(0, MATH.Abs(phase));

      if(MATH.Abs(phase) > 0.0) {
        std::cout<<"*******FAIL PHASE ON LOOP: "<<floop<<std::endl;
        BREAKPOINT("SweptSTestFail", "On Phase Mismatch", 1);
      }        
    }

    BREAKPOINT("SweptSTest", "Before Amplitude & Frequency Check", 1);

    double const tolerance(1.0e-3);
    FloatM1D iArrayM1D, qArrayM1D;
    GetIAndQArrayFromComplexCapture(dataM2DAct[pinIndex], iArrayM1D, qArrayM1D);

    // Calculate the phase for the I and Q data in radians
    FloatM1D realResults = MATH.BestFitSine(iArrayM1D, FloatM(diffFreq), FloatM(effectiveSampleRate), UnsignedM(iArrayM1D.GetSize()));
    FloatM1D complexResults = MATH.BestFitSine(qArrayM1D, FloatM(diffFreq), FloatM(effectiveSampleRate), UnsignedM(qArrayM1D.GetSize()));

    for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
      SITE site(sItr.GetValue());

      if ( 0 == pinIndex ) {  // 0 : Dig_OddA; 1 : Dig_EvenA
        l_activeSiteMask |= (1 << (site-1));
      }

      // Convert Phase from Radians to Degrees
      double capturePhaseI(realResults[site][1]);
      double capturePhaseQ(complexResults[site][1]);

      capturePhaseI = MATH.Deg(capturePhaseI);
      capturePhaseQ = MATH.Deg(capturePhaseQ);
      //if (capturePhaseQ < -90)
      //  capturePhaseQ += 360.0;

      // Verify that the complex sine wave has a frequency of diffFreq with amplitude = 1.0V

      std::stringstream ss;
      ss << "Check Amplitude & Frequency for Pin " << pinML[pinIndex] << " Site " << site;
      subTestHeader(ss.str());

      FloatS1D idftHarm = MATH.DFTHarmonics(iArrayM1D[site], FloatS(diffFreq), effectiveSampleRate, IntS(5) /*numHarms*/);
      if (isDebug()) {
        std::cout << "iArray Signal Vp = " << idftHarm[0] <<std::endl;
        std::cout << "iArray Signal Phase(degrees) = " << capturePhaseI <<std::endl;
        std::cout << "iArray Peak Amplitude of 1st harmonic (Vp) = " << idftHarm[3] <<std::endl;
        std::cout << "iArray Peak Amplitude of 2nd harmonic (Vp) = " << idftHarm[6] <<std::endl;
        std::cout << "iArray Peak Amplitude of 3rd harmonic (Vp) = " << idftHarm[9] <<std::endl;
        std::cout << "iArray Peak Amplitude of 4th harmonic (Vp) = " << idftHarm[12] <<std::endl;
        std::cout << "iArray Peak Amplitude of 5th harmonic (Vp) = " << idftHarm[15] <<std::endl;
      }

      if (isSimMode) {
        idftHarm[3] = 1.0;
      }
      CHECK_CLOSE(1.0, idftHarm[3], tolerance); // 1st harmonic
      CHECK_CLOSE(0.0, idftHarm[6], tolerance); // 2nd harmonic

      FloatS1D qdftHarm = MATH.DFTHarmonics(qArrayM1D[site], FloatS(diffFreq), effectiveSampleRate, IntS(5) /*numHarms*/);
      if (isDebug()) {
        std::cout << "qArray Signal Vp = " << qdftHarm[0] <<std::endl;
        std::cout << "qArray Signal Phase(degrees) = " << capturePhaseQ <<std::endl;
        std::cout << "qArray Peak Amplitude of 1st harmonic (Vp) = " << qdftHarm[3] <<std::endl;
        std::cout << "qArray Peak Amplitude of 2nd harmonic (Vp) = " << qdftHarm[6] <<std::endl;
        std::cout << "qArray Peak Amplitude of 3rd harmonic (Vp) = " << qdftHarm[9] <<std::endl;
        std::cout << "qArray Peak Amplitude of 4th harmonic (Vp) = " << qdftHarm[12] <<std::endl;
        std::cout << "qArray Peak Amplitude of 5th harmonic (Vp) = " << qdftHarm[15] <<std::endl;
      }

      if (isSimMode) {
        qdftHarm[3] = 1.0;
      }
      CHECK_CLOSE(1.0, qdftHarm[3], tolerance); // 1st harmonic
      CHECK_CLOSE(0.0, qdftHarm[6], tolerance); // 2nd harmonic
    }  // end site loop

    BREAKPOINT("SweptSTest", "Before Phase Check", 1);

    if ( 0 == pinIndex ) {  // 0 : Dig_OddA; 1 : Dig_EvenA
      // Confirm that each active site of a pin (for a given board) captured the same thing
      // Finds 2 active sites that are on the same board but different segments

      if ( 0x3 == (l_activeSiteMask & 0x3) ) {
        // Confirm the captured values of these 2 sites are the same
        std::stringstream ss;
        ss << "Check Phase Alignment Across Segments for Pin " << pinML[pinIndex] << " Sites 1 & 2";
        subTestHeader(ss.str());

        for ( int idx(0); idx < readSize; ++idx ) {
          double seg1Val(dataM2DAct[SITE_1][pinIndex][idx]);
          double seg2Val(dataM2DAct[SITE_2][pinIndex][idx]);
          if ( enableVerbose && (seg1Val != seg2Val) ) {
            unsigned seg1Chan(pinIndex + 1);
            unsigned seg2Chan(seg1Chan + numPins);
            std::cout << "Phase Error@SampleIndex " << idx << ", Chan " << seg1Chan << " vs Chan " << seg2Chan << std::endl;
          }
          CHECK_EQUAL(seg1Val, seg2Val);
        }
      }
      if ( 0xC == (l_activeSiteMask & 0xC) ) {
        // Confirm the captured values of these 2 sites are the same
        std::stringstream ss;
        ss << "Check Phase Alignment Across Segments for Pin " << pinML[pinIndex] << " Sites 3 & 4";
        subTestHeader(ss.str());

        for ( int idx(0); idx < readSize; ++idx ) {
          double seg1Val(dataM2DAct[SITE_3][pinIndex][idx]);
          double seg2Val(dataM2DAct[SITE_4][pinIndex][idx]);
          if ( enableVerbose && (seg1Val != seg2Val) ) {
            unsigned seg1Chan(pinIndex + 1);
            unsigned seg2Chan(seg1Chan + numPins);
            std::cout << "Phase Error@SampleIndex " << idx << ", Chan " << seg1Chan << " vs Chan " << seg2Chan << std::endl;
          }
          CHECK_EQUAL(seg1Val, seg2Val);
        }
      }
    } else {
      // Verify that the phase captured for each channel within a segment is the same
      subTestHeader("Check Phase Alignment within Segment");

      if ( enableVerbose ) {
        std::cout << "Checking pinIndex 0 (" << pinML[0] << ") capture matches pinIndex " << pinIndex << " (" << pinML[pinIndex] << ")" << std::endl;
      }

      // Confirm that each pin captured the same thing (this does not check that each site of a pin captured the same thing)
      CHECK_EQUAL(dataM2DAct[0], dataM2DAct[pinIndex]);

#if 0 // Can't use the following because there is no cross segment alignment across boards(slots)
      FloatM1D dataM1DExp(dataM2DAct[pin_index].Slice(0, readSize - 1));
      CHECK_EQUAL(dataM1DExp, dataM2DAct[pin_index]);
#endif
    }
  }

  BREAKPOINT("SweptSTest", "Before Initialize@EOT", 1);

  // Initialize at end of TEST
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Use UTL_PR_DIG_MEASURE_SETUP to evaluate execution times
//------------------------------------------------------------------------------
TEST(MeasureSetupExecutionTime)
{
  PrintTestName();

  // From ReddragonHUT 8-17-2020
  //                                                          exp         exp         exp     exp           exp     exp                                                      exp     exp
  //    band  precision         avg  avgMode     lowSampling  carrier     loOffset    rate    decim dspFilt sample  performance                    syncMode                  diplxr  flt
  // {   0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 24.000e6,  96,  0.0,   128, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS,   0.0, 1e9 }, //  1:    0Hz async
  // {   0.0, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 24.000e6,  96,  0.0,   128, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9 }, //  2:    0Hz utp
  // {   0.0, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 24.000e6,  96,  0.0,   128, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9 }, //  3:    0Hz pwr
  // {   100, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6,  6.000e6, 384,  0.0, 60000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9 }, //  4:  100Hz utp
  // {   300, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6,  6.000e6, 384,  0.0, 20000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9 }, //  5:  300Hz pwr
  // {   1e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 12.000e6, 192,  0.0, 12000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9 }, //  6:   1kHz utp
  // {   3e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 12.000e6, 192,  0.0,  4000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9 }, //  7:   3kHz pwr
  // {  10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 24.000e6,  96,  0.0,  2400, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9 }, //  8:  10kHz utp
  // {  30e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 24.000e6,  96,  0.0,   800, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9 }, //  9:  30kHz pwr
  // { 100e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 48.000e6,  48,  0.0,   480, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9 }, // 10: 100kHz utp

  std::vector<TestDigMeasureSetupStruct> measureStructs = {
    // task,                                   samples,  sampleRate, decimation, filterType,          filterFreq, avgs,  avgMode,          precision,         loops,    lowSampling, Carrier,    FreqType,        Freq,    syncDDC, utpSync, internTrig, converterSelection, coaxA, sweptS
    {  UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK, 128,      24.000e6,   96,         DSP_FILTER_LOW_PASS, 0.0,        1,     RF_AVERAGE_UTP,   RF_HIGH_PRECISION, 1,        false,       288.0000e6, RF_IF_FREQUENCY, 0.0,     false,   false,   false,      DSP_CONVERTER_AUTO, false, false },
    {  UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK, 128,      24.000e6,   96,         DSP_FILTER_LOW_PASS, 0.0,        16,    RF_AVERAGE_UTP,   RF_HIGH_PRECISION, 1,        false,       288.0000e6, RF_IF_FREQUENCY, 0.0,     false,   false,   false,      DSP_CONVERTER_AUTO, false, false },
    {  UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK, 128,      24.000e6,   96,         DSP_FILTER_LOW_PASS, 0.0,        16,    RF_AVERAGE_POWER, RF_HIGH_PRECISION, 1,        false,       288.0000e6, RF_IF_FREQUENCY, 0.0,     false,   false,   false,      DSP_CONVERTER_AUTO, false, false },
    {  UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK, 60000,     6.000e6,  384,         DSP_FILTER_LOW_PASS, 0.0,        16,    RF_AVERAGE_UTP,   RF_HIGH_PRECISION, 1,        false,       288.0000e6, RF_IF_FREQUENCY, 0.0,     false,   false,   false,      DSP_CONVERTER_AUTO, false, false },
    {  UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK, 20000,     6.000e6,  384,         DSP_FILTER_LOW_PASS, 0.0,        16,    RF_AVERAGE_POWER, RF_HIGH_PRECISION, 1,        false,       288.0000e6, RF_IF_FREQUENCY, 0.0,     false,   false,   false,      DSP_CONVERTER_AUTO, false, false },
    {  UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK, 12000,    12.000e6,  192,         DSP_FILTER_LOW_PASS, 0.0,        16,    RF_AVERAGE_UTP,   RF_HIGH_PRECISION, 1,        false,       288.0000e6, RF_IF_FREQUENCY, 0.0,     false,   false,   false,      DSP_CONVERTER_AUTO, false, false },
    {  UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK, 4000,     12.000e6,  192,         DSP_FILTER_LOW_PASS, 0.0,        16,    RF_AVERAGE_POWER, RF_HIGH_PRECISION, 1,        false,       288.0000e6, RF_IF_FREQUENCY, 0.0,     false,   false,   false,      DSP_CONVERTER_AUTO, false, false },
    {  UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK, 2400,     24.000e6,   96,         DSP_FILTER_LOW_PASS, 0.0,        16,    RF_AVERAGE_UTP,   RF_HIGH_PRECISION, 1,        false,       288.0000e6, RF_IF_FREQUENCY, 0.0,     false,   false,   false,      DSP_CONVERTER_AUTO, false, false },
    {  UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK, 800,      24.000e6,   96,         DSP_FILTER_LOW_PASS, 0.0,        16,    RF_AVERAGE_POWER, RF_HIGH_PRECISION, 1,        false,       288.0000e6, RF_IF_FREQUENCY, 0.0,     false,   false,   false,      DSP_CONVERTER_AUTO, false, false },
    {  UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK, 480,      48.000e6,   48,         DSP_FILTER_LOW_PASS, 0.0,        16,    RF_AVERAGE_UTP,   RF_HIGH_PRECISION, 1,        false,       288.0000e6, RF_IF_FREQUENCY, 0.0,     false,   false,   false,      DSP_CONVERTER_AUTO, false, false },
 };

  TestTimeHelper waveformTestTime          (" waveformTestTime          ");
  TestTimeHelper precisionTestTime         (" precisionTestTime         ");
  TestTimeHelper samplingTestTime          (" samplingTestTime          ");
  TestTimeHelper selectedPatternTestTime   (" selectedPatternTestTime   ");
  TestTimeHelper clockParamsTestTime       (" clockParamsTestTime       ");
  TestTimeHelper adcDDCTestTime            (" adcDDCTestTime            ");
  TestTimeHelper downConversionTestTime    (" downConversionTestTime    ");
  TestTimeHelper utpSyncTestTime           (" utpSyncTestTime           ");
  TestTimeHelper ddcSyncTestTime           (" ddcSyncTestTime           ");
  TestTimeHelper internTrigTestTime        (" internTrigTestTime        ");
  TestTimeHelper connectTaskTestTime       (" connectTaskTestTime       ");
  TestTimeHelper converterSelectionTestTime(" converterSelectionTestTime");

  for (auto test : measureStructs) {

    std::stringstream ss;
    ss << "samples:" << test.samples
       << " rate:"   << test.sampleRate
       << " decimation:" << test.decimationRatio
       << " avgs:" << test.averages
       << " avgMode:" << test.averageMode;
    subTestHeader(ss.str());

    // UTL_RF_DIG_MEASURE_STRUCT testStruct(UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK, Samples, SampleRate, DecimationRatio, FilterType,
    //                                      FilterFrequency, Averages, AverageMode, Precision, Loops, false, Carrier, FrequencyType,
    //                                      Frequency, SyncDDC, UTPSync, false, DSP_CONVERTER_AUTO));

    FloatS converterRate(test.sampleRate);
    if (test.decimationRatio != UTL_VOID)
      converterRate = test.sampleRate * test.decimationRatio;
    UTL_RF_DIG_MEASURE_STRUCT testStruct(test.task, test.samples, converterRate, test.decimationRatio, test.filterType,
                                         test.filterFrequency, test.averages, test.averageMode, test.precision, test.loops, test.lowSampling, test.carrier,
                                         test.frequencyType, test.frequency, test.syncDDC, test.utpSync, test.useInternalTrigger, test.converterSelection);

    UTL_REDDRAGON_PR_DIG_MEASURE_SETUP_Write(testStruct, test.coaxA, test.sweptS, waveformTestTime, precisionTestTime,
                                             samplingTestTime, selectedPatternTestTime, clockParamsTestTime,
                                             adcDDCTestTime, downConversionTestTime, utpSyncTestTime, ddcSyncTestTime,
                                             internTrigTestTime, connectTaskTestTime, converterSelectionTestTime);

    PinML pinMLNotUsed(UTL_VOID);
    dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinMLNotUsed, 2);

  }

  connectTaskTestTime.Display();
  samplingTestTime.Display();
  downConversionTestTime.Display();
  clockParamsTestTime.Display();
  internTrigTestTime.Display();
  converterSelectionTestTime.Display();
  selectedPatternTestTime.Display();
  utpSyncTestTime.Display();
  adcDDCTestTime.Display();
  waveformTestTime.Display();
  precisionTestTime.Display();
  ddcSyncTestTime.Display();

  // Here's the latest times for reference.
  // TODO: compare medianTime with expected medianTime.
  // TestTimeHelper connectTaskTestTime       ; numTestTimes; 10; totalTime; 0.000288708; medianTime; 1.90542e-05; stDev; 3.0778e-05; minTime; 1.85432e-05; maxTime; 0.000116454
  // TestTimeHelper samplingTestTime          ; numTestTimes; 10; totalTime; 0.00108877; medianTime; 8.88652e-05; stDev; 5.17303e-05; minTime; 8.59097e-05; maxTime; 0.00025136
  // TestTimeHelper downConversionTestTime    ; numTestTimes; 10; totalTime; 0.00085485; medianTime; 6.77439e-05; stDev; 5.54386e-05; minTime; 6.72516e-05; maxTime; 0.000243258
  // TestTimeHelper clockParamsTestTime       ; numTestTimes; 10; totalTime; 0.000311835; medianTime; 1.77762e-05; stDev; 3.98847e-05; minTime; 1.73213e-05; maxTime; 0.000144568
  // TestTimeHelper internTrigTestTime        ; numTestTimes; 10; totalTime; 0.000137768; medianTime; 1.12252e-05; stDev; 8.06641e-06; minTime; 1.10994e-05; maxTime; 3.67316e-05
  // TestTimeHelper converterSelectionTestTime; numTestTimes; 10; totalTime; 9.00298e-05; medianTime; 6.11029e-06; stDev; 8.90453e-06; minTime; 6.03357e-06; maxTime; 3.43394e-05
  // TestTimeHelper selectedPatternTestTime   ; numTestTimes; 10; totalTime; 0.000141275; medianTime; 7.95868e-06; stDev; 1.95692e-05; minTime; 7.60262e-06; maxTime; 6.98167e-05
  // TestTimeHelper utpSyncTestTime           ; numTestTimes; 10; totalTime; 7.31329e-05; medianTime; 5.61227e-06; stDev; 5.48117e-06; minTime; 5.38456e-06; maxTime; 2.2911e-05
  // TestTimeHelper adcDDCTestTime            ; numTestTimes; 10; totalTime; 6.70272e-05; medianTime; 4.131e-06; stDev; 8.01299e-06; minTime; 4.0296e-06; maxTime; 2.95045e-05
  // TestTimeHelper waveformTestTime          ; numTestTimes; 10; totalTime; 1.80993e-05; medianTime; 1.75799e-06; stDev; 1.87362e-07; minTime; 1.64518e-06; maxTime; 2.32516e-06
  // TestTimeHelper precisionTestTime         ; numTestTimes; 10; totalTime; 5.21123e-05; medianTime; 3.66068e-06; stDev; 4.89957e-06; minTime; 3.51877e-06; maxTime; 1.91535e-05
  // TestTimeHelper ddcSyncTestTime           ; numTestTimes; 10; totalTime; 3.0227e-05; medianTime; 2.98838e-06; stDev; 1.87321e-07; minTime; 2.81027e-06; maxTime; 3.50201e-06

  // Initialize at end of TEST
  //VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

// lamson

//------------------------------------------------------------------------------
// Test UTP Average Mod 2
//------------------------------------------------------------------------------
TEST(UtpAverageMod2)
{
  PrintTestName();

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  if(isMod2 == false) {
    std::cout << "Firmware does not support Mod 2 testing. Skipping test." << std::endl;
    return;
  }

  // Tests will use Pins Dig_OddA and Dig_EvenA
  //
  // Pin        SITE_1          SITE_2          SITE_3          SITE_4
  // ---------- --------------  --------------  --------------  --------------
  // Dig_OddA   @Slot0.DIG_1_A  @Slot0.DIG_3_A  @Slot1.DIG_1_A  @Slot1.DIG_3_A
  // Dig_EvenA  @Slot0.DIG_2_A  @Slot0.DIG_4_A  @Slot1.DIG_2_A  @Slot1.DIG_4_A

  //--------------------------------------------------------------------------
  // Test constants
  const StringS waveNameS("UtpAverage");
  const PinML pinML("Dig_OddA+Dig_EvenA");
  const int numPins(pinML.GetNumPins());
  const double sampleRate(WDSP_DIG_SAMPLE_RATE_DEF);
  const FloatM sampleRateM(sampleRate);
  const FloatM1D Carrier(numPins, 999.0);
  const FloatM1D IF(numPins, 0.0);
  const double maxVoltage = +1.0;
  const double minVoltage = -1.0;

  //--------------------------------------------------------------------------
  // Test variables

  // Subtest enables
  bool utpAverageMod2_CaptureSize_Enable(true);
  utpAverageMod2_CaptureSize_Enable = boolVar("UtpAverageMod2_CaptureSize_Enable", utpAverageMod2_CaptureSize_Enable);

  bool utpAverageMod2_Averages_Enable(true);
  utpAverageMod2_Averages_Enable = boolVar("UtpAverageMod2_Averages_Enable", utpAverageMod2_Averages_Enable);

  bool utpAverageMod2_Loops_Enable(true);
  utpAverageMod2_Loops_Enable = boolVar("UtpAverageMod2_Loops_Enable", utpAverageMod2_Loops_Enable);

  bool utpAverageMod2_Offset_Enable(true);
  utpAverageMod2_Offset_Enable = boolVar("UtpAverageMod2_Offset_Enable", utpAverageMod2_Offset_Enable);

  bool utpAverageMod2_Averages_Loops_Offset_Enable(true);
  utpAverageMod2_Averages_Loops_Offset_Enable = boolVar("UtpAverageMod2_Averages_Loops_Offset_Enable", utpAverageMod2_Averages_Loops_Offset_Enable);

  bool utpAverageMod2_ComplexMod1_Enable(true);
  utpAverageMod2_ComplexMod1_Enable = boolVar("UtpAverageMod2_ComplexMod1_Enable", utpAverageMod2_ComplexMod1_Enable);

  bool utpAverageMod2_ExtendedFirmwareValidation(false);
  utpAverageMod2_ExtendedFirmwareValidation = boolVar("UtpAverageMod2_ExtendedFirmwareValidation", utpAverageMod2_ExtendedFirmwareValidation);

  std::stringstream subTestStr;

  // ---------------------------------------------------------------------------
  // Test Initialization
  // ---------------------------------------------------------------------------

  // Enable UTP Sync for the duration of the test
  const bool utpEnable(true);

  // If UTP is enabled need to account for 1 more utp sync in the timeout time.
  // Worse case is we just missed the sync and need to wait until the next UTP period.
  const unsigned utpOverhead(utpEnable ? 1 : 0);

  // Force the driver to call ThreadableReader in sim
  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  // ---------------------------------------------------------------------------
  // Test execution
  // ---------------------------------------------------------------------------

  // -------------------------------------------------------------------------
  subTestStr.str("");
  subTestStr << "Verify Averaging Over Capture Size mod2";
  if(!utpAverageMod2_CaptureSize_Enable)
    std::cout << "Skipping subtest " << subTestStr.str() << std::endl;
  else {
    subTestHeader(subTestStr.str());
    ExecutionTime executionTime(subTestStr.str());

    // Constants
    const unsigned offset(0);
    const unsigned loopCount(1);
    const unsigned utpAverages(1);
    const double tolerance(SEG1::SAIL::DIG_MEMDAT_VAL_LSB);

    std::vector<Sites> sites;
    int numSites;
    const SITE *curSites = utl_Sites::GetActiveSites(numSites);

    if(maxSites == 4) { // "AdapterBoard_wdsp_dig"
      if(numSites == 4) {
        sites.push_back(SITE_1);
        sites.push_back(SITE_1 + SITE_2);
        sites.push_back(SITE_1 + SITE_3);
        sites.push_back(SITE_1 + SITE_2 + SITE_3 + SITE_4);
      }
      else if((numSites == 2) ||(numSites == 3)) {
        // use 2 sets of sites
        // firstActiveSite
        // firstActiveSite + nextActiveSite
        Sites newSites(NO_SITES);
        for (int ii(0); ii<2; ++ii) {
          newSites += curSites[ii];
          sites.push_back(newSites);
        }
      }
      else if(numSites == 1) {
        sites.push_back(utl_Sites::GetFirstActiveSite());
      }
      // NO SITES site loop is NOP (no test).
    }

    // Variables
    std::vector<LoadCapMemArbData> loadCapMemArbDataVec = {
      { +1.0, -1.0, 128 } // Only need 1 voltage for utpAverages = 1, numSamples updated per test
    };

    //--------------------------------------------------------------------------
    for (int i(0); i < 2; ++i) {
      bool isComplex((i == 0) ? false : true);
      unsigned ddcFactor(isComplex ? 2 : 1);
      UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
      unsigned decimationRatio(isComplex ? 2 : 1);
      UnsignedM decimationRatioM(decimationRatio);

      u_int64_t maxCapture(0);                                                                    //         sim                          hw
      if(isComplex) maxCapture = (isSimMode ? MAX_CAPT_SAMPLES_COMPLEX_SIM : MAX_READ_SAMPLES/2); //  64k (0x10000 =  65536) : 1GB-1 (0x3FFFFFFF = 1073741823)
      else          maxCapture = (isSimMode ? MAX_CAPT_SAMPLES_REAL_SIM    : MAX_READ_SAMPLES);   // 128k (0x20000 = 131072) : 2GB-1 (0x7FFFFFFF = 2147483647)

      //------------------------------------------------------------------------
      for(auto site : sites)
      {
        {
          // Create this code block so that SiteSetRestore destructor
          // restores ActiveSites before calling Initialize.
          // Avoid continue statements in this code block.
          SiteSetRestore siteSetRestore(site);

          int numActiveSites;
          UTL_SiteInfo::GetActiveSites(numActiveSites);

          // Declare M structured variables after SiteSetRestore
          const UnsignedM offsetM(offset);
          const UnsignedM loopCountM(loopCount);
          const UnsignedM utpAveragesM(utpAverages);

          std::vector<PinML> testPinMLs = { "Dig_OddA", "Dig_OddA+Dig_EvenA" };

          //--------------------------------------------------------------------
          for(auto testPinML : testPinMLs) 
          {
            int numTestPins(testPinML.GetNumPins());

            std::set<u_int64_t> captureSizes = { 128, 1024, 16384 }; // All are mod 16 and mod 32. Adjusted below.

            //------------------------------------------------------------------
            for (auto captureSize : captureSizes) 
            {
              captureSize += isComplex ? 1 : 2; // Adjust to meet the Mod2 requirement but not mod 16 or mod 32
              CHECK((captureSize%16) != 0);
              CHECK(captureSize <= maxCapture);
              u_int64_t sampleReadSize = captureSize; // read entire capture with 0 offset

              // Check for sufficient free memory
              int sizeFactor(2); // for FloatM2D averagedDataM2D + FloatM2D dataM2DAct
              std::ostringstream readRawMsg;
              bool doSkipReadRaw(DoSkipReadRaw(numTestPins, sampleReadSize, isComplex, sizeFactor, readRawMsg));
              std::cout << readRawMsg.str() << std::endl;
              if(doSkipReadRaw) {
                std::cout << "Skipping sampleReadSize " << sampleReadSize << std::endl;
              }
              else {
                double timeOutSec(1.25*GetCaptureTime(isComplex, utpAverages+utpOverhead, captureSize, sampleRate)); // 25% greater than expected capture time

                std::stringstream testStr;
                testStr << subTestStr.str()
                        << " isComplex " << isComplex
                        << " numActiveSites " << numActiveSites
                        << " numTestPins " << numTestPins
                        << " sampleReadSize " << sampleReadSize
                        << " timeOutSec " << timeOutSec;
                if ( isDebug() )
                  std::cout << testStr.str() << std::endl;

                VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, testPinML, BoolM1D(numTestPins, utpEnable)));

                // Downconversion
                if(isComplex) {
                  UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
                  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, testPinML, downConversionStruct));
                }
                else {
                  UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF);
                  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, testPinML, downConversionStruct));
                }

                // DefineWaveform
                DefineWaveform defineWaveform (waveNameS, testPinML, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
                UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

                // Prepare
                VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, testPinML, StringM1D(numTestPins, waveNameS)));
                VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, testPinML, 2));

                // Set timeout
                dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(timeOutSec));

                // Start, Wait, and Stop to set DIG_CAPTURE_CNT
                delayMgr->WaitForSystem();
                BoolM1D actWaitValM1D(numTestPins), expWaitValM1D(numTestPins, false);
                VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, testPinML, 1));
                VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, testPinML, actWaitValM1D));
                VERBOSE_CHECK(checkEqual(testPinML, expWaitValM1D, actWaitValM1D)); // should not timeout
                VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, testPinML, UTL_GENERIC_STRUCT()));

                // Fill capture memory with known values
                loadCapMemArbDataVec[0].numSamples = sampleReadSize;
                LoadCaptureMemoryArbitrary loadCaptureMemoryArbitrary(testPinML, loadCapMemArbDataVec, isComplex);
                if(loadCaptureMemoryArbitrary.IsError())
                  continue;

                // Get the expected averaged values
                FloatM2D averagedDataM2D; // size is doubled for complex
                if(false == AverageArbitraryValues(testPinML, isComplex, loopCount, utpAverages, loadCapMemArbDataVec, averagedDataM2D)) 
                  continue;

                // ReadRaw values
                u_int32_t readSize(sampleReadSize * ddcFactor);

                // ReadRaw and check close
                for (int pin_index(0); pin_index < numTestPins; ++pin_index) 
                {
                  std::stringstream breakpointStr;
                  breakpointStr << testStr.str() << " pin_index " << pin_index;
                  subTestHeader(breakpointStr.str());
                  FloatM1D dataM1DExp(averagedDataM2D[pin_index].Slice(0, readSize - 1));
                  FloatM2D dataM2DAct(numTestPins, readSize, -999.0);
                  VERBOSE(ReadRaw(testPinML[pin_index], waveform, offsetM, readSize, dataM2DAct, pin_index));
                  VERBOSE_CHECK(checkClosePinM(testPinML[pin_index], dataM1DExp, dataM2DAct[pin_index], tolerance));
                  BREAKPOINT("AfterTest", breakpointStr.str().c_str(), 1);
                }
              }
            }
          }
        }
        // Initialize after SiteSetRestore destructor restores ActiveSites
        VERBOSE(InitAtEndOfTestBlock());
      }
    }
  }

  // -------------------------------------------------------------------------
  subTestStr.str("");
  subTestStr << "Verify Averaging Over Averages mod2";
  if(!utpAverageMod2_Averages_Enable)
    std::cout << "Skipping subtest " << subTestStr.str() << std::endl;
  else {
    subTestHeader(subTestStr.str());
    ExecutionTime executionTime(subTestStr.str());

    // Constants
    const unsigned offset(0);
    const UnsignedM offsetM(offset);
    const unsigned loopCount(1);
    const UnsignedM loopCountM(loopCount);
    const double voltageInc = (maxVoltage - minVoltage)/5; // use voltage increment that is unique per subtest
    const double tolerance(SEG1::SAIL::DIG_MEMDAT_VAL_LSB);

    // Variables
    int opVarCaptureSize(130); // mod 2 and not mod 16/32
    opVarCaptureSize = intVar ("UtpAverageMod2_Averages_CaptureSize", opVarCaptureSize);
    unsigned captureSize(ComputeCaptureSize(false, opVarCaptureSize)); // check for min and mod constraints
    if(captureSize != opVarCaptureSize) {
      std::ostringstream stm;
      stm << "UtpAverageMod2_Averages_CaptureSize " << opVarCaptureSize << " must be greater than 128 and mod 2";
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, stm.str().c_str());
      return;
    }
    if(isSimMode && opVarCaptureSize > MEMDAT_DEPTH_SIM) {
      std::ostringstream stm;
      stm << "UtpAverageMod2_Averages_CaptureSize " << opVarCaptureSize << " must be less than or equal to " << MEMDAT_DEPTH_SIM << " in simulation mode";
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, stm.str().c_str());
      return;
    }

    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, pinML, BoolM1D(numPins, utpEnable)));

    //--------------------------------------------------------------------------
    for (int i(0); i < 2; ++i) {
      bool isComplex((i == 0) ? false : true);
      unsigned ddcFactor(isComplex ? 2 : 1);
      UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
      unsigned decimationRatio(isComplex ? 2 : 1);
      UnsignedM decimationRatioM(decimationRatio);

      if(isComplex) { // make captureSize mod 1
        if(isSimMode && captureSize == MEMDAT_DEPTH_SIM)
          captureSize -= 1;
        else
          captureSize += 1;
      }

      // Downconversion
      if(isComplex) {
        UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));
      }
      else {
        UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));
      }

      const unsigned maxAverages(65535);
      std::vector<unsigned> numAverages = { 2, 3, 15, 16, 17, unsigned(maxAverages/captureSize/ddcFactor) };

      //------------------------------------------------------------------------
      for (auto utpAverages : numAverages) {
        UnsignedM utpAveragesM(utpAverages);

        // Build up the loadCapMemArbDataVec
        double progVoltage = minVoltage;
        std::vector<LoadCapMemArbData> loadCapMemArbDataVec;
        LoadCapMemArbData loadCapMemArbData;
        loadCapMemArbData.numSamples = captureSize;
        loadCapMemArbData.holdCount = 4;
        loadCapMemArbData.iStep = +1*SEG1::SAIL::DIG_MEMDAT_VAL_LSB/4.0; // step up
        loadCapMemArbData.qStep = -1*SEG1::SAIL::DIG_MEMDAT_VAL_LSB/4.0; // step down

        for (int j(0); j < utpAverages; ++j) {
          loadCapMemArbData.vi = +progVoltage;
          loadCapMemArbData.vq = -progVoltage;
          loadCapMemArbDataVec.push_back(loadCapMemArbData);
          progVoltage += voltageInc;
          if (progVoltage > 1.0)
            progVoltage -= (maxVoltage - minVoltage);
        }

        // DefineWaveform
        DefineWaveform defineWaveform (waveNameS, pinML, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
        UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

        // Prepare
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

        // Set timeout
        double timeOutSec(1.25*GetCaptureTime(isComplex, utpAverages+utpOverhead, captureSize, sampleRate)); // 25% greater than expected capture time
        dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(timeOutSec));

        // Start, Wait, and Stop to set DIG_CAPTURE_CNT
        delayMgr->WaitForSystem();
        BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
        VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
        VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, pinML, UTL_GENERIC_STRUCT()));

        // Fill capture memory with known values
        LoadCaptureMemoryArbitrary loadCaptureMemoryArbitrary(pinML, loadCapMemArbDataVec, isComplex);
        if(loadCaptureMemoryArbitrary.IsError())
          continue;

        // Get the expected averaged values
        FloatM2D averagedDataM2D; // size is doubled for complex
        if(false == AverageArbitraryValues(pinML, isComplex, loopCount, utpAverages, loadCapMemArbDataVec, averagedDataM2D))
          continue;

        // ReadRaw and check close
        unsigned readSize = captureSize * ddcFactor; // read entire capture with 0 offset
        for (int pin_index(0); pin_index < numPins; ++pin_index) {
          std::stringstream breakpointStr;
          breakpointStr << subTestStr.str()
                        << " isComplex " << isComplex
                        << " loopCount " << loopCount
                        << " utpAverages " << utpAverages
                        << " captureSize*ddcFactor " << (captureSize*ddcFactor)
                        << " offset " << offset
                        << " readSize " << readSize
                        << " pin_index " << pin_index;
          subTestHeader(breakpointStr.str());
          FloatM1D dataM1DExp(averagedDataM2D[pin_index].Slice(0, readSize - 1));
          FloatM2D dataM2DAct(numPins, readSize, -999.0);
          VERBOSE(ReadRaw(pinML[pin_index], waveform, offsetM, readSize, dataM2DAct, pin_index));
          // VERBOSE_CHECK(checkClosePinM(pinML[pin_index], dataM1DExp, dataM2DAct[pin_index], tolerance));
          CHECK_CLOSE(dataM1DExp, dataM2DAct[pin_index], tolerance);
          BREAKPOINT("AfterTest", breakpointStr.str().c_str(), 1);
        }
      }
    }
    // put back to initial state, init clk subsystem
    VERBOSE(InitAtEndOfTestBlock());
  }

  // -------------------------------------------------------------------------
  subTestStr.str("");
  subTestStr << "Verify Averaging Over Loop Count mod2";
  if(!utpAverageMod2_Loops_Enable)
    std::cout << "Skipping subtest " << subTestStr.str() << std::endl;
  else {
    subTestHeader(subTestStr.str());
    ExecutionTime executionTime(subTestStr.str());

    // Constants
    const unsigned offset(0);
    const UnsignedM offsetM(offset);
    const double tolerance(SEG1::SAIL::DIG_MEMDAT_VAL_LSB);

    StringS syncTableName("SyncTableNotShared");
    StringS syncRefName  ("SyncRowNotSharedAPins");
    PinML sourcePin      ("SysTrigOutNotSharedA");

    // Variables
    int opVarCaptureSize(130); // Note loops and utpAverages are NOT considered. Value is mod 2 bit not mod 16/32 
    opVarCaptureSize = intVar ("UtpAverageMod2_Loops_CaptureSize",  opVarCaptureSize);
    int captureSize(ComputeCaptureSize(true, opVarCaptureSize)); // check for min and mod constraints
    if(captureSize != opVarCaptureSize) {
      std::ostringstream stm;
      stm << "UtpAverageMod2_Loops_CaptureSize " << opVarCaptureSize << " must be greater than 128 and mod 32";
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, stm.str().c_str());
      return;
    }
    if(isSimMode && opVarCaptureSize > MEMDAT_DEPTH_SIM) {
      std::ostringstream stm;
      stm << "UtpAverageMod2_Loops_CaptureSize " << opVarCaptureSize << " must be less than or equal to " << MEMDAT_DEPTH_SIM << " in simulation mode";
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, stm.str().c_str());
      return;
    }
    int utpAverages(2);
    utpAverages = intVar ("UtpAverageMod2_Loops_Averages", utpAverages);
    if(utpAverages < 1) {
      std::ostringstream stm;
      stm << "UtpAverageMod2_Loops_Averages " << utpAverages << " must be greater than 0";
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, stm.str().c_str());
      return;
    }

    UnsignedM utpAveragesM(utpAverages);
    double voltageInc = (maxVoltage - minVoltage)/29; // use voltage increment that is unique per subtest

    //--------------------------------------------------------------------------
    // Test Initialization
    UnitTestSetupObjects syncTableNotShared(syncTableName);
    VERBOSE_CHECK(syncTableNotShared.Valid());

    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, pinML, BoolM1D(numPins, utpEnable)));

    //--------------------------------------------------------------------------
    // Connect triggers
    VERBOSE(SYS.ConnectSyncRef(sourcePin, syncRefName, SYNC_REF_SOURCE_CPU));
    VERBOSE(ConnectTrigger(pinML, syncRefName));

    // for reg.getTag() later during loopcount trigger loop per spr193156
    Resource thcRsrc("IMA0_THC");
    reg.setResource(thcRsrc);
    
    //--------------------------------------------------------------------------
    for (int i(0); i < 2; ++i) {
      bool isComplex((i == 0) ? false : true);
      unsigned ddcFactor(isComplex ? 2 : 1);
      UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
      unsigned decimationRatio(isComplex ? 2 : 1);
      UnsignedM decimationRatioM(decimationRatio);

      // Downconversion
      if(isComplex) {
        UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));
      }
      else {
        UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));
      }

      const unsigned maxLoops(isSimMode ? 227 : 65535); // need to constrain sim to 227 to avoid LoadCaptureMemoryArbitrary error after padding
      const std::vector<unsigned> numLoops = { 2, 5, 13, maxLoops };

      //------------------------------------------------------------------------
      for (auto loopCount : numLoops) {

        UnsignedM loopCountM(loopCount);

        // DefineWaveform
        DefineWaveform defineWaveform (waveNameS, pinML, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
        UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

        // Prepare
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

        // Set timeout
        double timeOutSec(1.25*GetCaptureTime(isComplex, utpAverages+utpOverhead, captureSize, sampleRate)); // 25% greater than expected capture time
        dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(timeOutSec));

        BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);

        // Start to arm the capture
        delayMgr->WaitForSystem();
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));

        // Send the triggers
        const double delayBetweenTriggers(timeOutSec);
        for (int j(0); j < loopCount; ++j) {
          SYS.GenerateTrigger(sourcePin);
          TIME.Wait(delayBetweenTriggers);
          reg.waitForTag(reg.getTag(0));
        }

        // Wait for the capture and check for timeout and Stop
        VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
        VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, pinML, UTL_GENERIC_STRUCT()));

        // Build up the loadCapMemArbDataVec
        std::vector<LoadCapMemArbData> loadCapMemArbDataVec;
        double progVoltage = minVoltage;
        LoadCapMemArbData loadCapMemArbData;
        loadCapMemArbData.numSamples = captureSize;
        for (int j(0); j < utpAverages*loopCount; ++j) { // unique voltages per average and per loop
          loadCapMemArbData.vi = +progVoltage;
          loadCapMemArbData.vq = -progVoltage;
          loadCapMemArbDataVec.push_back(loadCapMemArbData);

          progVoltage += voltageInc;
          if (progVoltage > 1.0)
            progVoltage -= (maxVoltage - minVoltage);
        }

        // Fill capture memory with known values
        LoadCaptureMemoryArbitrary loadCaptureMemoryArbitrary(pinML, loadCapMemArbDataVec, isComplex);
        if(loadCaptureMemoryArbitrary.IsError())
          continue;

        // Get the expected averaged values
        FloatM2D averagedDataM2D; // size is doubled for complex
        if(false == AverageArbitraryValues(pinML, isComplex, loopCount, utpAverages, loadCapMemArbDataVec, averagedDataM2D))
          continue;

        // ReadRaw and check close
        unsigned readSize = loopCount * captureSize * ddcFactor; // read entire capture with 0 offset
        for (int pin_index(0); pin_index < numPins; ++pin_index) {
          std::stringstream breakpointStr;
          breakpointStr << subTestStr.str()
                        << " isComplex " << isComplex
                        << " loopCount " << loopCount
                        << " utpAverages " << utpAverages
                        << " captureSize*ddcFactor " << (captureSize*ddcFactor)
                        << " offset " << offset
                        << " readSize " << readSize
                        << " pin_index " << pin_index;
          subTestHeader(breakpointStr.str());
          FloatM1D dataM1DExp(averagedDataM2D[pin_index].Slice(0, readSize - 1));
          FloatM2D dataM2DAct(numPins, readSize, -999.0);
          VERBOSE(ReadRaw(pinML[pin_index], waveform, offsetM, readSize, dataM2DAct, pin_index));
          VERBOSE_CHECK(checkClosePinM(pinML[pin_index], dataM1DExp, dataM2DAct[pin_index], tolerance));
          BREAKPOINT("AfterTest", breakpointStr.str().c_str(), 1);
        }
      }
    }
    // put back to initial state, init clk subsystem
    VERBOSE(InitAtEndOfTestBlock());
  }

  // -------------------------------------------------------------------------
  subTestStr.str("");
  subTestStr << "Verify Averaging Over Offsets mod2";
  if(!utpAverageMod2_Offset_Enable)
    std::cout << "Skipping subtest " << subTestStr.str() << std::endl;
  else {
    subTestHeader(subTestStr.str());
    ExecutionTime executionTime(subTestStr.str());

    // Constants
    const unsigned utpAverages(1);
    const UnsignedM utpAveragesM(utpAverages);
    const unsigned loopCount = 1;
    const UnsignedM loopCountM(loopCount);
    const double voltageInc = (maxVoltage - minVoltage)/13; // use voltage increment that is unique per subtest
    const double tolerance(SEG1::SAIL::DIG_MEMDAT_VAL_LSB);

    // Variables
    int opVarCaptureSize(1026); // mod 2 and not mod 16/32
    opVarCaptureSize = intVar ("UtpAverageMod2_Offset_CaptureSize", opVarCaptureSize);
    unsigned captureSize(ComputeCaptureSize(true, opVarCaptureSize)); // check for min and mod constraints
    if(captureSize != opVarCaptureSize) {
      std::ostringstream stm;
      stm << "UtpAverageMod2_Offset_CaptureSize " << opVarCaptureSize << " must be greater than 128 and mod 2";
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, stm.str().c_str());
      return;
    }
    if(isSimMode && opVarCaptureSize > MEMDAT_DEPTH_SIM) {
      std::ostringstream stm;
      stm << "UtpAverageMod2_Offset_CaptureSize " << opVarCaptureSize <<  " must be less than or equal to " << MEMDAT_DEPTH_SIM << " in simulation mode";
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, stm.str().c_str());
      return;
    }

    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, pinML, BoolM1D(numPins, utpEnable)));

    //--------------------------------------------------------------------------
    for (int i(0); i < 2; ++i) {
      bool isComplex((i == 0) ? false : true);
      unsigned ddcFactor(isComplex ? 2 : 1);
      UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
      unsigned decimationRatio(isComplex ? 2 : 1);
      UnsignedM decimationRatioM(decimationRatio);

      struct OffsetReadSize
      {
        unsigned offset, readSize;
      };

      unsigned cs(captureSize); // short name for these structs
      std::vector<OffsetReadSize> offsetReadSizes = {
        {  1, 1 }, {  1, 2 }, {  1, 7 }, {  1, 8 }, {  1, 9 }, {  1, 15 }, {  1, 16 }, {  1, 17 }, {  1, 1+cs/2 }, {  1, cs -2 }, {  1, cs - 1 },
        {  2, 1 }, {  2, 2 }, {  2, 7 }, {  2, 8 }, {  2, 9 }, {  2, 15 }, {  2, 16 }, {  2, 17 }, {  2, 1+cs/2 }, {  2, cs -3 }, {  2, cs - 2 },
        {  3, 1 }, {  3, 2 }, {  3, 7 }, {  3, 8 }, {  3, 9 }, {  3, 15 }, {  3, 16 }, {  3, 17 }, {  3, 1+cs/2 }, {  3, cs -4 }, {  3, cs - 3 },

        {  7, 1 }, {  7, 2 }, {  7, 7 }, {  7, 8 }, {  7, 9 }, {  7, 15 }, {  7, 16 }, {  7, 17 }, {  7, 1+cs/2 }, {  7, cs -8 }, {  7, cs - 7 },
        {  8, 1 }, {  8, 2 }, {  8, 7 }, {  8, 8 }, {  8, 9 }, {  8, 15 }, {  8, 16 }, {  8, 17 }, {  8, 1+cs/2 }, {  8, cs -9 }, {  8, cs - 8 },
        {  9, 1 }, {  9, 2 }, {  9, 7 }, {  9, 8 }, {  9, 9 }, {  9, 15 }, {  9, 16 }, {  9, 17 }, {  9, 1+cs/2 }, {  9, cs-10 }, {  9, cs - 9 },

        { 15, 1 }, { 15, 2 }, { 15, 7 }, { 15, 8 }, { 15, 9 }, { 15, 15 }, { 15, 16 }, { 15, 17 }, { 15, 1+cs/2 }, { 15, cs-16 }, { 15, cs -15 },
        { 16, 1 }, { 16, 2 }, { 16, 7 }, { 16, 8 }, { 16, 9 }, { 16, 15 }, { 16, 16 }, { 16, 17 }, { 16, 1+cs/2 }, { 16, cs-17 }, { 16, cs -16 },
        { 17, 1 }, { 17, 2 }, { 17, 7 }, { 17, 8 }, { 17, 9 }, { 17, 15 }, { 17, 16 }, { 17, 17 }, { 17, 1+cs/2 }, { 17, cs-18 }, { 17, cs -17 },

        { 31, 1 }, { 31, 2 }, { 31, 7 }, { 31, 8 }, { 31, 9 }, { 31, 15 }, { 31, 16 }, { 31, 17 }, { 31, 1+cs/2 }, { 31, cs-32 }, { 31, cs -31 },
        { 32, 1 }, { 32, 2 }, { 32, 7 }, { 32, 8 }, { 32, 9 }, { 32, 15 }, { 32, 16 }, { 32, 17 }, { 32, 1+cs/2 }, { 32, cs-33 }, { 32, cs -32 },
        { 33, 1 }, { 33, 2 }, { 33, 7 }, { 33, 8 }, { 33, 9 }, { 33, 15 }, { 33, 16 }, { 33, 17 }, { 33, 1+cs/2 }, { 33, cs-34 }, { 33, cs -33 },

        { 63, 1 }, { 63, 2 }, { 63, 7 }, { 63, 8 }, { 63, 9 }, { 63, 15 }, { 63, 16 }, { 63, 17 }, { 63, 1+cs/2 }, { 63, cs-64 }, { 63, cs -63 },
        { 64, 1 }, { 64, 2 }, { 64, 7 }, { 64, 8 }, { 64, 9 }, { 64, 15 }, { 64, 16 }, { 64, 17 }, { 64, 1+cs/2 }, { 64, cs-65 }, { 64, cs -64 },
        { 65, 1 }, { 65, 2 }, { 65, 7 }, { 65, 8 }, { 65, 9 }, { 65, 15 }, { 65, 16 }, { 65, 17 }, { 65, 1+cs/2 }, { 65, cs-66 }, { 65, cs -65 },

        {127, 1 }, {127, 2 }, {127, 7 }, {127, 8 }, {127, 9 }, {127, 15 }, {127, 16 }, {127, 17 }, {127, 1+cs/2 }, {127, cs-128}, {127, cs -127},
        {128, 1 }, {128, 2 }, {128, 7 }, {128, 8 }, {128, 9 }, {128, 15 }, {128, 16 }, {128, 17 }, {128, 1+cs/2 }, {128, cs-129}, {128, cs -128},
        {129, 1 }, {129, 2 }, {129, 7 }, {129, 8 }, {129, 9 }, {129, 15 }, {129, 16 }, {129, 17 }, {129, 1+cs/2 }, {129, cs-130}, {129, cs -129},

        { cs-15, 1 }, { cs-15, 2 }, { cs-15, 7 }, { cs-15, 8 }, { cs-15, 9 }, { cs-15, 15-1 }, { cs-15, 15 },
        { cs-16, 1 }, { cs-16, 2 }, { cs-16, 7 }, { cs-16, 8 }, { cs-16, 9 }, { cs-16, 16-1 }, { cs-16, 16 },
        { cs-17, 1 }, { cs-17, 2 }, { cs-17, 7 }, { cs-17, 8 }, { cs-17, 9 }, { cs-17, 17-1 }, { cs-17, 17 },
      };

      for(auto test : offsetReadSizes) {

        int sampleOffset  (test.offset);
        int sampleReadSize(test.readSize);

        if((sampleOffset+sampleReadSize) > captureSize) {
          std::ostringstream stm;
          stm << "offset+readSize (" << sampleOffset << " + " << sampleReadSize << " = " << (sampleOffset+sampleReadSize) << ")"
              << " must be less than or equal to captureSize " << captureSize;
          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, stm.str().c_str());
          continue;
        }

        // Build up the loadCapMemArbDataVec
        std::vector<LoadCapMemArbData> loadCapMemArbDataVec;
        double progVoltage = minVoltage;
        LoadCapMemArbData loadCapMemArbData;
        loadCapMemArbData.numSamples = captureSize;
        loadCapMemArbData.holdCount = 4;
        loadCapMemArbData.iStep = +1*SEG1::SAIL::DIG_MEMDAT_VAL_LSB/4.0; // step up
        loadCapMemArbData.qStep = -1*SEG1::SAIL::DIG_MEMDAT_VAL_LSB/4.0; // step down

        for (int j(0); j < utpAverages; ++j) {
          loadCapMemArbData.vi = +progVoltage;
          loadCapMemArbData.vq = -progVoltage;
          loadCapMemArbDataVec.push_back(loadCapMemArbData);

          progVoltage += voltageInc;
          if (progVoltage > 1.0)
            progVoltage -= (maxVoltage - minVoltage);
        }

        // Downconversion
        if(isComplex) {
          UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));
        }
        else {
          UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF);
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));
        }

        // DefineWaveform
        DefineWaveform defineWaveform (waveNameS, pinML, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
        UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

        // Prepare
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

        // Set timeout
        double timeOutSec(1.25*GetCaptureTime(isComplex, utpAverages+utpOverhead, captureSize, sampleRate)); // 25% greater than expected capture time
        dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(timeOutSec));

        // Start, Wait, and Stop to set DIG_CAPTURE_CNT
        delayMgr->WaitForSystem();
        BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
        VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
        VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, pinML, UTL_GENERIC_STRUCT()));

        // Fill capture memory with known values
        LoadCaptureMemoryArbitrary loadCaptureMemoryArbitrary(pinML, loadCapMemArbDataVec, isComplex);
        if(loadCaptureMemoryArbitrary.IsError())
          continue;

        // Get the expected averaged values
        FloatM2D averagedDataM2D; // size is doubled for complex
        if(false == AverageArbitraryValues(pinML, isComplex, loopCount, utpAverages, loadCapMemArbDataVec, averagedDataM2D))
          continue;

        // ReadRaw and check close
        unsigned offset(sampleOffset * ddcFactor);
        unsigned readSize(sampleReadSize * ddcFactor);
        for (int pin_index(0); pin_index < numPins; ++pin_index) {
          std::stringstream breakpointStr;
          breakpointStr << subTestStr.str()
                        << " isComplex " << isComplex
                        << " loopCount " << loopCount
                        << " utpAverages " << utpAverages
                        << " captureSize*ddcFactor " << (captureSize*ddcFactor)
                        << " offset " << offset
                        << " readSize " << readSize
                        << " pin_index " << pin_index;
          subTestHeader(breakpointStr.str());
          FloatM1D dataM1DExp(averagedDataM2D[pin_index].Slice(offset, offset + readSize - 1)); // Get the offset slice
          FloatM2D dataM2DAct(numPins, readSize, -999.0);
          VERBOSE(ReadRaw(pinML[pin_index], waveform, FloatM(offset), readSize, dataM2DAct, pin_index));
          VERBOSE_CHECK(checkClosePinM(pinML[pin_index], dataM1DExp, dataM2DAct[pin_index], tolerance));
          BREAKPOINT("AfterTest", breakpointStr.str().c_str(), 1);
        }
      }
    }
    // put back to initial state, init clk subsystem
    VERBOSE(InitAtEndOfTestBlock());
  }

  // -------------------------------------------------------------------------
  subTestStr.str("");
  subTestStr << "Verify Averaging Over Averages, LoopCount, and Offset mod2";
  if(!utpAverageMod2_Averages_Loops_Offset_Enable)
    std::cout << "Skipping subtest " << subTestStr.str() << std::endl;
  else {
    subTestHeader(subTestStr.str());

    ExecutionTime executionTime(subTestStr.str());

    // Constants
    const double voltageInc = (maxVoltage - minVoltage)/19; // use voltage increment that is unique per subtest
    const double tolerance(SEG1::SAIL::DIG_MEMDAT_VAL_LSB);

    StringS syncTableName("SyncTableNotShared");
    StringS syncRefName  ("SyncRowNotSharedAPins");

    // Averages and LoopCount
    std::set<u_int32_t> utpAveragesSet = { 1, 2, 3, 4, 5, 6 };
    std::set<u_int32_t> loopsSet = { 1, 2, 7 };

    // Conduct test at least once with one site and one pin to reach serialPinLoopHwMode
    std::vector<Sites> sites;
    int numActiveSites;
    const SITE *curSites = utl_Sites::GetActiveSites(numActiveSites);
    if(maxSites == 4) 
    {
      if(numActiveSites > 1)
      {
        // use 2 sets of sites
        // firstActiveSite
        // firstActiveSite + nextActiveSite
        Sites newSites(NO_SITES);
        for (int ii(0); ii<2; ++ii) {
          newSites += curSites[ii];
          sites.push_back(newSites);
        }
      }
      else if(numActiveSites == 1) 
      {
        sites.push_back(utl_Sites::GetFirstActiveSite());
      }
      // NO SITES site loop is NOP (no test).
    }
    std::vector<PinML> pinMLs = { Dig_OddA, pinML };

    //--------------------------------------------------------------------------
    // Test Initialization
    UnitTestSetupObjects syncTableNotShared(syncTableName);
    VERBOSE_CHECK(syncTableNotShared.Valid());

    // Enable UTP Sync for the duration of the test
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, pinML, BoolM1D(numPins, utpEnable)));

    LoadCapMemArbData loadCapMemArbData;
    loadCapMemArbData.holdCount = 1;
    loadCapMemArbData.iStep = +4*SEG1::SAIL::DIG_MEMDAT_VAL_LSB; // step up
    loadCapMemArbData.qStep = -8*SEG1::SAIL::DIG_MEMDAT_VAL_LSB; // step down

    double progVoltage = minVoltage;

    //--------------------------------------------------------------------------
    // Sites
    for(auto site : sites) 
    {
      {
      // Create this code block so that SiteSetRestore destructor
      // restores ActiveSites before calling Initialize.
      // Avoid continue statements in this code block.
      SiteSetRestore siteSetRestore(site);
      int numSites;
      utl_Sites::GetActiveSites(numSites);

      //------------------------------------------------------------------------
      // PinMLs
      for(auto testPinML : pinMLs) 
      {
        const int numTestPins(testPinML.GetNumPins());
        PinML sourcePin      ("SysTrigOutNotSharedA");

        // Connect triggers
        VERBOSE(SYS.ConnectSyncRef(sourcePin, syncRefName, SYNC_REF_SOURCE_CPU));
        VERBOSE(ConnectTrigger(testPinML, syncRefName));

        // for reg.getTag() later during loopcount trigger loop
        Resource thcRsrc("IMA0_THC");
        reg.setResource(thcRsrc);
    
        //----------------------------------------------------------------------
        // real/complex
        for(int c(0); c <= 1; ++c)
        {
          bool isComplex((c == 0) ? false : true);
          u_int32_t mod(isComplex ? 1 : 2);
          unsigned ddcFactor(isComplex ? 2 : 1);
          UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
          unsigned decimationRatio(isComplex ? 2 : 1);
          UnsignedM decimationRatioM(decimationRatio);

          //--------------------------------------------------------------------
          // capture size
          std::set<u_int32_t> captureSizeSet = 
          { 
            128, 128+mod, 256-mod, 256, 256+mod, 32*1024+8
          };

          std::set<u_int32_t> captureSizeSetExtendedFirmwareValidation = 
          {
            128+ 0*mod, 128+ 1*mod, 128+ 2*mod, 128+ 3*mod, 128+ 4*mod, 128+ 5*mod, 128+ 6*mod, 128+ 7*mod,
            128+ 8*mod, 128+ 9*mod, 128+10*mod, 128+11*mod, 128+12*mod, 128+13*mod, 128+14*mod, 128+15*mod,
            256-mod, 256, 256+mod, 
            32*1024+8, 63*1024+16, 128*1024+8
          };

          for(auto captureSize : (utpAverageMod2_ExtendedFirmwareValidation ? captureSizeSetExtendedFirmwareValidation : captureSizeSet))
          {
            //------------------------------------------------------------------
            // UTP Averages
            for(auto utpAverages : utpAveragesSet) 
            {
              const UnsignedM utpAveragesM(utpAverages);

              //----------------------------------------------------------------
              // Loops
              for(auto loopCount : loopsSet) 
              {
                const UnsignedM loopCountM(loopCount);
                u_int32_t captureTotal(captureSize*loopCount);

                // Downconversion
                if(isComplex) {
                  UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
                  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, testPinML, downConversionStruct));
                }
                else {
                  UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF);
                  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, testPinML, downConversionStruct));
                }

                // DefineWaveform
                DefineWaveform defineWaveform (waveNameS, testPinML, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
                UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));
                VERBOSE_CHECK(waveform != NULL);

                // Prepare
                VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, testPinML, StringM1D(numTestPins, waveNameS)));
                VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, testPinML, 2));

                // Set timeout
                double timeOutSec(1.25*GetCaptureTime(isComplex, utpAverages+utpOverhead, captureSize, sampleRate)); // 25% greater than expected capture time
                dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(timeOutSec));

                // Start to arm the capture
                delayMgr->WaitForSystem();
                VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, testPinML, 1));

                // Send out a trigger for each loop
                const double delayBetweenTriggers(timeOutSec);
                for (int j(0); j < loopCount; ++j) {
                  SYS.GenerateTrigger(sourcePin);
                  TIME.Wait(delayBetweenTriggers);
                  reg.waitForTag(reg.getTag(0));
                }

                // Wait and Stop to set DIG_CAPTURE_CNT
                BoolM1D	actWaitValM1D(numTestPins), expWaitValM1D(numTestPins, false);
                VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, testPinML, actWaitValM1D));
                VERBOSE_CHECK(checkEqual(testPinML, expWaitValM1D, actWaitValM1D)); // should not timeout
                VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, testPinML, UTL_GENERIC_STRUCT()));

                // Build up loadCapMemArbDataVec
                std::vector<LoadCapMemArbData> loadCapMemArbDataVec;
                loadCapMemArbData.numSamples = captureSize;

                for (int j(0); j < utpAverages*loopCount; ++j) {
                  loadCapMemArbData.vi = +progVoltage;
                  loadCapMemArbData.vq = -progVoltage;
                  loadCapMemArbDataVec.push_back(loadCapMemArbData);
                  progVoltage += voltageInc;
                  if (progVoltage > 1.0)
                    progVoltage -= (maxVoltage - minVoltage);
                }

                // Fill capture memory with known values
                LoadCaptureMemoryArbitrary loadCaptureMemoryArbitrary(testPinML, loadCapMemArbDataVec, isComplex);
                if(loadCaptureMemoryArbitrary.IsError())
                  continue;

                // Get the expected averaged values
                FloatM2D averagedDataM2D; // size is doubled for complex
                if(false == AverageArbitraryValues(testPinML, isComplex, loopCount, utpAverages, loadCapMemArbDataVec, averagedDataM2D))
                  continue;

                //--------------------------------------------------------------
                // Test sampleOffset and sampleReadSize
                struct OffsetReadSize
                {
                  u_int32_t offset, readSize;
                };

                u_int32_t ct(captureTotal); // short name for these structs
                std::vector<OffsetReadSize> offsetReadSizes = 
                {
                  {  0, 1 }, {  0, 2 }, {  0, 3 }, {  0, 31 }, {  0, 32 }, {  0, 33 },
                  {  1, 1 }, {  1, 2 }, {  1, 3 }, {  1, 31 }, {  1, 32 }, {  1, 33 },

                  { ct-3, 1 }, { ct-3, 2 }, { ct-3, 3 },
                  { ct-2, 1 }, { ct-2, 2 },
                  { ct-1, 1 },
                };

                std::vector<OffsetReadSize> offsetReadSizesExtendedFirmwareValidation = 
                {
                  {     0, 1 }, {     0, 2 }, {     0, 3 }, {  0, 30 }, {  0, 31 }, {  0, 32 }, {  0, 33 }, {  0, ct -31 }, {  0, ct -2 }, {  0, ct -1 }, {  0, ct -0 }, { 0, 5*ct/6 },
                  {     1, 1 }, {     1, 2 }, {     1, 3 }, {  1, 29 }, {  1, 30 }, {  1, 31 }, {  1, 32 }, {  1, ct -32 }, {  1, ct -3 }, {  1, ct -2 }, {  1, ct -1 },
                  {     2, 1 }, {     2, 2 }, {     2, 3 }, {  2, 28 }, {  2, 29 }, {  2, 30 }, {  2, 31 }, {  2, ct -33 }, {  2, ct -4 }, {  2, ct -3 }, {  2, ct -2 },
                  {     3, 1 }, {     3, 2 }, {     3, 3 }, {  3, 27 }, {  3, 28 }, {  3, 29 }, {  3, 30 }, {  3, ct -34 }, {  3, ct -5 }, {  3, ct -4 }, {  3, ct -3 },

                  {    31, 1 }, {    31, 2 }, {    31, 3 }, { 31, 31 }, { 31, 32 }, { 31, 33 },                             { 31, ct-33 }, { 31, ct-32 }, { 31, ct-31 },
                  {    32, 1 }, {    32, 2 }, {    32, 3 }, { 32, 30 }, { 32, 31 }, { 32, 32 },                             { 32, ct-34 }, { 32, ct-33 }, { 32, ct-32 },
                  {    33, 1 }, {    33, 2 }, {    33, 3 }, { 33, 29 }, { 33, 30 }, { 33, 31 },                             { 33, ct-35 }, { 33, ct-34 }, { 33, ct-33 },

                  {  ct/2, 1 }, { ct/2, ct/4}, { ct/2, ct/2},

                  { ct-33, 1 }, { ct-33, 2 }, { ct-33, 3 },                                                                                               { ct-33, 33 },
                  { ct-32, 1 }, { ct-32, 2 }, { ct-32, 3 },                                                                                               { ct-32, 32 },
                  { ct-31, 1 }, { ct-31, 2 }, { ct-31, 3 },                                                                                               { ct-31, 31 },

                  { ct-3, 1 }, { ct-3, 2 }, { ct-3, 3 },
                  { ct-2, 1 }, { ct-2, 2 },
                  { ct-1, 1 },
                };

                for(auto test : (utpAverageMod2_ExtendedFirmwareValidation ? offsetReadSizesExtendedFirmwareValidation : offsetReadSizes))
                {
                  // User values
                  u_int32_t sampleOffset  (test.offset);
                  u_int32_t sampleReadSize(test.readSize);

                  // ReadRaw values
                  u_int32_t offset(sampleOffset * ddcFactor);
                  u_int32_t readSize(sampleReadSize * ddcFactor);

                  //----------------------------------------------------------
                  // pins
                  for (int pin_index(0); pin_index < numTestPins; ++pin_index) {
                    std::stringstream breakpointStr;
                    breakpointStr << subTestStr.str() 
                                  << ", numSites, " << numSites
                                  << ", site, " << site
                                  << ", numTestPins, " << numTestPins
                                  << ", pin_index, " << pin_index
                                  << ", isComplex, " << isComplex
                                  << ", captureSize, " << captureSize
                                  << ", utpAverages, " << utpAverages
                                  << ", loopCount, " << loopCount
                                  << ", captureTotal, " << captureTotal  
                                  << ", sampleOffset, " << sampleOffset
                                  << ", sampleReadSize, " << sampleReadSize
                                  << ",";

                    subTestHeader(breakpointStr.str());

                    // Get the expected offset slice
                    FloatM1D dataM1DExp(averagedDataM2D[pin_index].Slice(offset, offset + readSize - 1));

                    // Call ReadRaw with the offset and readSize
                    FloatM2D dataM2DAct(numTestPins, readSize, -999.0);

                    // Validate parameters
                    unsigned numPointsToRead(0);
                    if(ComputeNumPointsToRead(waveform, testPinML[pin_index], UnsignedM(offset), readSize, dataM2DAct, numPointsToRead) == true)
                      continue;

                    VERBOSE(ReadRaw(testPinML[pin_index], waveform, FloatM(offset), readSize, dataM2DAct, pin_index));

                    // Check the results
                    VERBOSE_CHECK(checkClosePinM(testPinML[pin_index], dataM1DExp, dataM2DAct[pin_index], tolerance));
                    BREAKPOINT("AfterTest", breakpointStr.str().c_str(), 1);
                  }
                }
              }
            }
          }
        }
      }
      }
    }

    // put back to initial state, init clk subsystem
    VERBOSE(InitAtEndOfTestBlock());
  }

  // -------------------------------------------------------------------------
  subTestStr.str("");
  subTestStr << "Verify Averaging for Complex Mod 1 Capture Size";

  if(!utpAverageMod2_ComplexMod1_Enable)
    std::cout << "Skipping subtest " << subTestStr.str() << std::endl;
  else {
    subTestHeader(subTestStr.str());
    ExecutionTime executionTime(subTestStr.str());

    // Constants
    const unsigned offset(0);
    const unsigned loopCount(1);
    const double voltageInc = (maxVoltage - minVoltage)/5; // use voltage increment that is unique per subtest
    const double tolerance(SEG1::SAIL::DIG_MEMDAT_VAL_LSB);

    const bool isComplex(true);
    const UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
    const double converterRate(2.4e9);
    const unsigned decimationRatio(12);
    const double sampleRate(converterRate / decimationRatio);
    const unsigned ddcFactor(isComplex ? 2 : 1);

    std::vector<Sites> sites;
    int numSites;
    const SITE *curSites = utl_Sites::GetActiveSites(numSites);

    if(maxSites == 4) { // "AdapterBoard_wdsp_dig"
      if(numSites == 4) {
        sites.push_back(SITE_1);
        sites.push_back(SITE_1 + SITE_2);
        sites.push_back(SITE_1 + SITE_3);
        sites.push_back(SITE_1 + SITE_2 + SITE_3 + SITE_4);
      }
      else if((numSites == 2) ||(numSites == 3)) {
        // use 2 sets of sites
        // firstActiveSite
        // firstActiveSite + nextActiveSite
        Sites newSites(NO_SITES);
        for (int ii(0); ii<2; ++ii) {
          newSites += curSites[ii];
          sites.push_back(newSites);
        }
      }
      else if(numSites == 1) {
        sites.push_back(utl_Sites::GetFirstActiveSite());
      }
      // NO SITES site loop is NOP (no test).
    }

    // Variables
    int opVarCaptureSize(isSimMode ? 16369 : 50001); // mod 1 and not mod 16/32
    opVarCaptureSize = intVar ("UtpAverageMod2_ComplexMod1_CaptureSize", opVarCaptureSize);
    unsigned captureSize(ComputeCaptureSize(isComplex, opVarCaptureSize)); // check for min and mod constraints
    if(captureSize != opVarCaptureSize) {
      std::ostringstream stm;
      stm << "UtpAverageMod2_ComplexMod1_CaptureSize " << opVarCaptureSize << " must be greater than 128 and mod 1";
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, stm.str().c_str());
      return;
    }
    unsigned utpAverages(isSimMode ? 4 : 510);
    utpAverages = intVar ("UtpAverageMod2_ComplexMod1_Averages", utpAverages);
    if(isSimMode && (MEMDAT_DEPTH_SIM < (opVarCaptureSize * utpAverages)) ) {
      std::ostringstream stm;
      stm << "UtpAverageMod2_ComplexMod1_CaptureSize " << opVarCaptureSize << " must be less than or equal to " << (MEMDAT_DEPTH_SIM/utpAverages) << " in simulation mode";
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, stm.str().c_str());
      return;
    }

    //--------------------------------------------------------------------------
    {
      u_int64_t maxCapture(0);                                                                    //         sim                          hw
      if(isComplex) maxCapture = (isSimMode ? MAX_CAPT_SAMPLES_COMPLEX_SIM : MAX_READ_SAMPLES/2); //  64k (0x10000 =  65536) : 1GB-1 (0x3FFFFFFF = 1073741823)
      else          maxCapture = (isSimMode ? MAX_CAPT_SAMPLES_REAL_SIM    : MAX_READ_SAMPLES);   // 128k (0x20000 = 131072) : 2GB-1 (0x7FFFFFFF = 2147483647)

      // Build up the loadCapMemArbDataVec
      double progVoltage = minVoltage;
      std::vector<LoadCapMemArbData> loadCapMemArbDataVec;
      LoadCapMemArbData loadCapMemArbData;
      loadCapMemArbData.numSamples = captureSize;
      loadCapMemArbData.holdCount = 4;
      loadCapMemArbData.iStep = +1*SEG1::SAIL::DIG_MEMDAT_VAL_LSB/4.0; // step up
      loadCapMemArbData.qStep = -1*SEG1::SAIL::DIG_MEMDAT_VAL_LSB/4.0; // step down

      for (int j(0); j < utpAverages; ++j) {
        loadCapMemArbData.vi = +progVoltage;
        loadCapMemArbData.vq = -progVoltage;
        loadCapMemArbDataVec.push_back(loadCapMemArbData);
        progVoltage += voltageInc;
        if (progVoltage > 1.0)
          progVoltage -= (maxVoltage - minVoltage);
      }

      //------------------------------------------------------------------------

      for(auto site : sites)
      {
        {
          // Create this code block so that SiteSetRestore destructor
          // restores ActiveSites before calling Initialize.
          // Avoid continue statements in this code block.
          SiteSetRestore siteSetRestore(site);

          int numActiveSites;
          UTL_SiteInfo::GetActiveSites(numActiveSites);

          // Declare M structured variables after SiteSetRestore
          const FloatM    sampleRateM(converterRate);
          const UnsignedM decimationRatioM(decimationRatio);
          const UnsignedM offsetM(offset);
          const UnsignedM loopCountM(loopCount);
          const UnsignedM utpAveragesM(utpAverages);

          std::vector<PinML> testPinMLs = { "Dig_OddA", "Dig_OddA+Dig_EvenA" };

          //--------------------------------------------------------------------
          for(auto testPinML : testPinMLs) {

            int numTestPins(testPinML.GetNumPins());

            //------------------------------------------------------------------

            CHECK(captureSize <= maxCapture);
            u_int64_t readSize = captureSize * ddcFactor; // read entire capture with 0 offset

            // Check for sufficient free memory
            int sizeFactor(2); // for FloatM2D averagedDataM2D + FloatM2D dataM2DAct
            std::ostringstream readRawMsg;
            bool doSkipReadRaw(DoSkipReadRaw(numTestPins, readSize, isComplex, sizeFactor, readRawMsg));
            std::cout << readRawMsg.str() << std::endl;
            if(doSkipReadRaw) {
              std::cout << "Skipping readSize " << readSize << std::endl;
            }
            else {
              double timeOutSec(1.25*GetCaptureTime(isComplex, utpAverages+utpOverhead, captureSize, sampleRate)); // 25% greater than expected capture time

              std::stringstream testStr;
              testStr << subTestStr.str()
                      << " isComplex " << isComplex
                      << " numActiveSites " << numActiveSites
                      << " numTestPins " << numTestPins
                      << " captureSize " << captureSize
                      << " readSize " << readSize
                      << " timeOutSec " << timeOutSec;
              if ( isDebug() )
                std::cout << testStr.str() << std::endl;

              VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, testPinML, BoolM1D(numTestPins, utpEnable)));

              // Downconversion
              if(isComplex) {
                UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
                VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, testPinML, downConversionStruct));
              }
              else {
                UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF);
                VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, testPinML, downConversionStruct));
              }

              // DefineWaveform
              DefineWaveform defineWaveform (waveNameS, testPinML, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
              UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

              // Prepare
              VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, testPinML, StringM1D(numTestPins, waveNameS)));
              VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, testPinML, 2));

              // Set timeout
              dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(timeOutSec));

              // Start, Wait, and Stop to set DIG_CAPTURE_CNT
              delayMgr->WaitForSystem();
              BoolM1D actWaitValM1D(numTestPins), expWaitValM1D(numTestPins, false);
              VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, testPinML, 1));
              VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, testPinML, actWaitValM1D));
              VERBOSE_CHECK(checkEqual(testPinML, expWaitValM1D, actWaitValM1D)); // should not timeout
              VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, testPinML, UTL_GENERIC_STRUCT()));

              // Fill capture memory with known values
              LoadCaptureMemoryArbitrary loadCaptureMemoryArbitrary(testPinML, loadCapMemArbDataVec, isComplex);
              if(false == loadCaptureMemoryArbitrary.IsError()) {

                // Get the expected averaged values
                FloatM2D averagedDataM2D; // size is doubled for complex
                if(true == AverageArbitraryValues(testPinML, isComplex, loopCount, utpAverages, loadCapMemArbDataVec, averagedDataM2D)) {
                  // ReadRaw and check close
                  for (int pin_index(0); pin_index < numTestPins; ++pin_index) {
                    std::stringstream breakpointStr;
                    breakpointStr << testStr.str() << " pin_index " << pin_index;
                    subTestHeader(breakpointStr.str());
                    FloatM1D dataM1DExp(averagedDataM2D[pin_index].Slice(0, readSize - 1));
                    FloatM2D dataM2DAct(numTestPins, readSize, -999.0);
                    VERBOSE(ReadRaw(testPinML[pin_index], waveform, offsetM, readSize, dataM2DAct, pin_index));
                    VERBOSE_CHECK(checkClosePinM(testPinML[pin_index], dataM1DExp, dataM2DAct[pin_index], tolerance));
                    BREAKPOINT("AfterTest", breakpointStr.str().c_str(), 1);
                  }
                }
              }
            }
          }
        }
        // Initialize after SiteSetRestore destructor restores ActiveSites
        VERBOSE(InitAtEndOfTestBlock());
      }
    }
  }

  // -------------------------------------------------------------------------
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test UTP Average execution times Mod 2
//------------------------------------------------------------------------------
TEST(UtpAverageTestTimesMod2)
{
  PrintTestName();

  if(isMod2 == false) {
    std::cout << "Firmware does not support Mod 2 testing. Skipping test." << std::endl;
    return;
  }

  //--------------------------------------------------------------------------
  // Test constants
  const StringS waveNameS("UtpAverageTestTimes");
  const PinML pinML("Dig_OddA+Dig_EvenA");
  const std::vector<std::string> pinNames = { "Dig_OddA", "Dig_OddA+Dig_EvenA" };
  const unsigned loopCount(1);
  const UnsignedM loopCountM(loopCount);
  const unsigned decimationRatio(1);
  const UnsignedM decimationRatioM(decimationRatio);
  const double sampleRate(WDSP_DIG_SAMPLE_RATE_DEF);
  const FloatM sampleRateM(sampleRate);
  const bool isComplex(false);
  const UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);

  StringS syncTableName("SyncTableNotShared");
  StringS syncRefName  ("SyncRowNotSharedAPins");
  PinML sourcePin      ("SysTrigOutNotSharedA");

  //--------------------------------------------------------------------------
  // Test Variables
  int numReadRaws(5);
  numReadRaws = intVar ("UtpAverageTestTimesMod2_NumReadRaws", numReadRaws);
  if(numReadRaws < 1) {
    std::ostringstream stm;
    stm << "UtpAverageTestTimes_NumReadRaws " << numReadRaws << " must be greater than 0";
    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, stm.str().c_str());
    return;
  }

  struct TestTimeStruct
  {
    unsigned averages;
    std::vector<double> captureSizes;
  };

  // ---------------------------------------------------------------------------
  // Test Initialization
  // ---------------------------------------------------------------------------

  // Force the driver to call ThreadableReader in sim
  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  // ---------------------------------------------------------------------------
  // Test execution
  // ---------------------------------------------------------------------------

  {
    //--------------------------------------------------------------------------
    std::stringstream subTestStr;
    subTestStr << "Measure test times with no offsets";
    subTestHeader(subTestStr.str());

    // Constants
    const int memOffset(0);

    const std::vector<TestTimeStruct> testTimeStructs = {
      {   1, { 130, 1e3, 10e3, 100e3, 1e6, 10e6, 100e6, 1e9 } }, // all captureSizes are mod 2 but not mod 32
      {   2, { 130, 1e3, 10e3, 100e3, 1e6, 10e6, 100e6, 1e9 } },
      {  16, { 130, 1e3, 10e3, 100e3, 1e6, 10e6, 100e6 } },
      { 100, { 130, 1e3, 10e3, 100e3, 1e6, 10e6 } },
      {1000, { 130, 1e3, 10e3, 100e3, 1e6} }
    };

    //--------------------------------------------------------------------------
    for (auto pinName : pinNames) {
      const UTL::PinML &pinML(pinName.c_str());
      const int numPins(pinML.GetNumPins());

      //------------------------------------------------------------------------
      for(auto testTimeStruct : testTimeStructs) {
        const unsigned utpAverages(testTimeStruct.averages);
        const UnsignedM utpAveragesM(utpAverages);
        const auto captureSizes(testTimeStruct.captureSizes);

        //----------------------------------------------------------------------
        for(auto captureSize : captureSizes) {

          captureSize = ComputeCaptureSize(isComplex, captureSize);  // coerce value to conform to modulus requirement
          if(isSimMode && (captureSize > MEMDAT_DEPTH_SIM))
            continue;

          u_int64_t readSize = captureSize; // read entire real capture with 0 offset
          readSize = std::min(MAX_READ_SAMPLES, readSize); // Constrain to structured variable limit

          // Check for sufficient free memory
          int sizeFactor(1); // for FloatM2D dataM2DAct
          std::ostringstream readRawMsg;
          bool doSkipReadRaw(DoSkipReadRaw(numPins, readSize, isComplex, sizeFactor, readRawMsg));
          std::cout << readRawMsg.str() << std::endl;
          if(doSkipReadRaw) {
            std::cout << "Skipping readSize " << readSize << std::endl;
            continue;
          }

          // DefineWaveform
          DefineWaveform defineWaveform (waveNameS, pinML, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
          UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

          // Prepare
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

          // Set timeout
          double timeOutSec = 1.25*GetCaptureTime(isComplex, utpAverages, captureSize, sampleRate); // 25% greater than expected capture time
          dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

          // Start, Wait, and Stop to set DIG_CAPTURE_CNT
          delayMgr->WaitForSystem();
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
          BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
          VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
          VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, pinML, UTL_GENERIC_STRUCT()));

          // No need for LoadCaptureMemoryArbitrary since we are not going to check the captured values

          // Measure ReadRaw test time
          std::stringstream ss;
          ss << "UtpAverageTestTimes with no offsets"
             << " numPins " << numPins
             << " numReadRaws " << numReadRaws
             << " utpAverages " << utpAverages
             << " captureSize " << captureSize
             << " timeOutSec " << timeOutSec;

          TestTimeHelper testTimeHelper(ss.str());
          FloatM2D dataM2DAct(numPins, captureSize, -999.0);
          for(unsigned readRawCount(0); readRawCount < numReadRaws; ++readRawCount) {
            testTimeHelper.StartTimer();
            for (int pin_index(0); pin_index < numPins; ++pin_index) {
              VERBOSE(ReadRaw(pinML[pin_index], waveform, memOffset, captureSize, dataM2DAct, -1));
            }
            testTimeHelper.StopTimer();
          }
          testTimeHelper.Display();
        }
      }
    }
    // put back to initial state
    VERBOSE(InitAtEndOfTestBlock());
  }

  {
    //--------------------------------------------------------------------------
    std::stringstream subTestStr;
    subTestStr << "Measure test times with offsets";
    subTestHeader(subTestStr.str());

    // Constants
    const std::vector<double> memOffsets = { 5, 12, 19, 72 }; // odd, even, <16, >16

    // CaptureSizes  // not mod 16, odd and even
    const std::vector<TestTimeStruct> testTimeStructs = {
      {   1, { 1e3+3, 1e3+6, 10e3+3, 10e3+6 } },
      {   2, { 1e3+3, 1e3+6, 10e3+3, 10e3+6 } },
      {  16, { 1e3+3, 1e3+6, 10e3+3, 10e3+6 } },
      { 100, { 1e3+3, 1e3+6, 10e3+3, 10e3+6 } },
      {1000, { 1e3+3, 1e3+6, 10e3+3, 10e3+6 } }
    };

    //--------------------------------------------------------------------------
    for (auto pinName : pinNames) {
      const UTL::PinML &pinML(pinName.c_str());
      int numPins(pinML.GetNumPins());

      //------------------------------------------------------------------------
      for(auto testTimeStruct : testTimeStructs) {
        unsigned utpAverages(testTimeStruct.averages);
        UnsignedM utpAveragesM(utpAverages);
        std::vector<double> captureSizes(testTimeStruct.captureSizes);

        //----------------------------------------------------------------------
        for(auto captureSize : captureSizes) {

          if(isSimMode && (captureSize > MEMDAT_DEPTH_SIM))
            continue;

          //--------------------------------------------------------------------
          for(auto memOffset : memOffsets) {

            // DefineWaveform
            uint64_t points = ComputeCaptureSize(isComplex, captureSize+memOffset);  // coerce value to conform to modulus requirement
            DefineWaveform defineWaveform (waveNameS, pinML, points, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
            UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

            // Prepare
            VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
            VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

            // Set timeout
            double timeOutSec = 1.25*GetCaptureTime(isComplex, utpAverages, points, sampleRate); // 25% greater than expected capture time
            dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

            // Start, Wait, and Stop to set DIG_CAPTURE_CNT
            delayMgr->WaitForSystem();
            VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
            BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
            VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
            VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
            VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, pinML, UTL_GENERIC_STRUCT()));

            // No need for LoadCaptureMemoryArbitrary since we are not going to check the captured values

            // Measure ReadRaw test time
            std::stringstream ss;
            ss << "UtpAverageTestTimes with offsets"
               << " numPins " << numPins
               << " numReadRaws " << numReadRaws
               << " utpAverages " << utpAverages
               << " memOffset " << memOffset
               << " captureSize " << captureSize
               << " timeOutSec " << timeOutSec;

            TestTimeHelper testTimeHelper(ss.str());
            FloatM2D dataM2DAct(numPins, captureSize, -999.0);
            for(unsigned readRawCount(0); readRawCount < numReadRaws; ++readRawCount) {
              testTimeHelper.StartTimer();
              for (int pin_index(0); pin_index < numPins; ++pin_index) {
                VERBOSE(ReadRaw(pinML[pin_index], waveform, memOffset, captureSize, dataM2DAct, -1));
              }
              testTimeHelper.StopTimer();
            }
            testTimeHelper.Display();
          }
        }
      }
    }
    // put back to initial state
    VERBOSE(InitAtEndOfTestBlock());
  }

  // Disconnect triggers
  VERBOSE(DisconnectTrigger(pinML, DSP_TRIGGER_START));
  VERBOSE(SYS.DisconnectSyncRef(sourcePin));

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// This test validates Siteless resources are correctly applied in the driver. 
// It will program only 1 segment (1 site) at a time. If there is a
// regression, the second segment (site 2 or site 4), cache will be out of sync with
// the hardware, and Jesd sync errors will occur.
//------------------------------------------------------------------------------
TEST(ResourceSiteMasking)
{
  PrintTestName();

  std::vector<Sites> sites;
  int numSites;
  const SITE *curSites = utl_Sites::GetActiveSites(numSites);
  for (int i(0); i < numSites; ++i)
    sites.push_back(curSites[i]);

  PinML pinML(Dig_B);
  int numPins(Dig_B.GetNumPins());
  int samples(1024);
  double convRate(1.801e9);
  int decimation(2);

  for(auto site : sites)
  {
    // SiteSetRestore destructor restores ActiveSites 
    SiteSetRestore siteSetRestore(site);

    // Create Waveform
    StringS wave("__ResourceMaskingTestCase_" + pinML.GetName());
    DefineWaveform waveform(wave, pinML, samples, convRate, decimation, 1 /*utps*/, 1 /*loops*/, UTL_REAL);

    // Write the Pattern name
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, wave)));

    // write prepare
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2)); // value is 2 when called by RF. Is required by WDSP_DIG

    // Perform a capture for debug
    BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
    double sampleRate(convRate/decimation);
    bool isComplex(false);
    double timeOutSec = 2.0*GetCaptureTime(isComplex, 1/*Utps*/, samples, sampleRate); // 100% greater than expected capture time
    dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));
    delayMgr->WaitForSystem();
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT,  pinML, actWaitValM1D));
    VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

    std::stringstream breakComment;
    breakComment << "After " << site << " iteration";
    BREAKPOINT("AfterTest", breakComment.str().c_str(), 1);
  }
}

//------------------------------------------------------------------------------
// This ENGR only task contains a simple testcase to demonstrate the
// difference in behavior of SitelessHwResources and regular site-masked
// Resources. It also contains an example on how to correctly use the
// SitelessHwResources
//------------------------------------------------------------------------------
TEST(ResourceSiteMaskDemo)
{
  PrintTestName();

  // Write to diag register (FPGA_DIAG), using a site-masked and a siteless Resource

  // FPGA_DIAG register fields being updated:
  // [0:3]   Not used, when read, this field gets incremented by 1
  // [4:7]   Not used
  // [8:15]  Order of segments iterated through using site-masked Resource
  // [16:23] Order of segments iterated through using Siteless Resource

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  PinML pinML(Dig_B);
  utl_IPinML iPins = UTL_GetInternalPinML(pinML);

  // Dump the FPGA_DIAG value before update
  Core::SitelessHwResource pinRsrcSL(iPins.GetFilteredTesterBusResource());
  for (Core::SegmentRsrcIter sItrSL(pinRsrcSL); !sItrSL.atEnd(); ++sItrSL)
  {
    reg.setResource(Core::SitelessHwResource(*sItrSL));   // works (for all resources passed down)
    unsigned int fpga_diag_value = reg.read(FPGA_DIAG);
    std::cout << "    Before: sItrSL.SegId = " << sItrSL.getFirstResourceItem().getRegisterBus().getUid() << "  FPGA_DIAG = 0x" << std::hex << fpga_diag_value << std::dec << std::endl;
  }

  // Iteration using a site-masked resource
  const Core::Resource &pinRsrc(iPins.GetFilteredTesterBusResource());
  int count = 1;
  for (Core::SegmentRsrcIter sItr(pinRsrc); !sItr.atEnd(); ++sItr)
  {
    std::cout << "    *sItr = " << (*sItr) << std::endl;
    reg.setResource(*sItr);
    reg.write(FPGA_DIAG, (count << 8) | (reg.read(FPGA_DIAG) & 0xFFFF00FF));
    count++;
  }

  // Same iteration but using a SitelessHwResource
  for (Core::SegmentRsrcIter sItrSL(pinRsrcSL); !sItrSL.atEnd(); ++sItrSL)
  {
    std::cout << "    *sItrSL = " << (*sItrSL) << std::endl;
    // reg.setResource(*sItrSL);                             // does not work
    // reg.setResource(sItrSL->getRegisterBus().getRsrcId());// does not work
    // reg.setResource(sItrSL->getFirstResourceItem());      // does not work (as resource is created)
    // reg.setRegisterBus(sItrSL.getRegisterBus());          // does not work (only select resource 0 of that segment)    
    // reg.setResource(Core::SitelessHwResource(*sItrSL));   // works (for all resources passed down)
    // reg.setResource(Core::SitelessHwResource(sItrSL.getRsrcId()));   // works (this will select all segment resources)
    reg.setResource(sItrSL.getFirstResourceItem());          // works (preferred method for per-segment registers)
    reg.write(FPGA_DIAG, (count << 16) | (reg.read(FPGA_DIAG) & 0xFF00FFFF));
    count++;
  }

  // Dump the FPGA_DIAG value after update
  for (Core::SegmentRsrcIter sItrSL(pinRsrcSL); !sItrSL.atEnd(); ++sItrSL)
  {
    reg.setResource(Core::SitelessHwResource(*sItrSL));   // works (for all resources passed down)
    unsigned int fpga_diag_value = reg.read(FPGA_DIAG);
    std::cout << "    After: sItrSL.SegId = " << sItrSL.getFirstResourceItem().getRegisterBus().getUid() << "  FPGA_DIAG = 0x" << std::hex << fpga_diag_value << std::dec << std::endl;
    reg.write(FPGA_DIAG, 0); // Clear the register back to default
  }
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
