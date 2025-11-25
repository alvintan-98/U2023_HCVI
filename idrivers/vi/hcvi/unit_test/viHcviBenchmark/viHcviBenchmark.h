/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#pragma once

#include "../viHcviUT.h" // code shared by EUT and HUT
#include "testerbus/resource/SlotRsrcIter.h"
#include "core/instrument_generic/generic/Instrument.h"

#include <ctime>
#include <functional>

using namespace std;
using namespace LTXC;
using namespace LTXC::PHX_HCVI;
using namespace LTXC::PHX_HCVI::SEG0::CPIN;
using namespace LTXC::PHX_HCVI::SEG1::HCVI;
using namespace LTXC::UT_DEBUG;
using namespace HCVI_VI_UT;

struct PinSetupStruct {
  PinML pins;
  PinML dmmPins;
};

typedef std::function<void(const PinSetupStruct)> TTRSetup;
typedef std::function<void(const PinSetupStruct)> TTRTestTarget;

namespace {
  TTRSetup emptySetup {};
  TTRTestTarget emptyTestTarget {};


  bool enableSimTrace = false;
  Core::RegisterBus *regBusForTraceMark;

  int viHcviNumBoards(0);
  int viHcviNumSites(0);
  int viHcviGangNum(0);
  bool doNotRunHUT(false);

  enum viHcviPinStrategy {
    NormalPinsA,
    NormalPinsAB,
    SharedPins,  // Might be used in the future for TestKelvin Benchmark
  };

  //WARNING: This is a forward declaration of a static function. The .cpp including this header
  void getPinsFromStrategy(const viHcviPinStrategy pinStrategy, PinML& testPins);

  void printTestHeaderInformation()
  {
    time_t timev;
    time(&timev);
    char time_buf[128];
    struct tm t;
    struct tm *tmp = &t;
    std::cout << "Build: " <<  ev_GetTargetName()  << "  " << asctime_r(localtime_r(&timev, tmp), time_buf); // asctime_r terminates with \n.

    std::cout << "Tester: " << SYS.GetTesterName() << "; " << viHcviNumBoards << " Boards; " << viHcviNumSites << " Sites; " << "Gang " << viHcviGangNum << std::endl;
  }

  void printMeasureResult(const char* title, const Sites& activeSites, const int& numPins, vector<double>::iterator itTime, bool enablePTE) {
    // Print header of table.
    dprintf(title);
    dprintf("\n");
    dprintf("%11s,", "pins\\sites");
    bool doPTE(false);
    int cnt(0);
    const Sites savedSites(ActiveSites);
    for (SiteIter siteItr = savedSites.Begin(); !siteItr.End(); ++siteItr) {
      SITE siteNo = *siteItr;
      dprintf("%20d,", siteNo);
      ++cnt;
      if (cnt > 1)
        doPTE = true;  // if more than 1 site active then do PTE
    }
    dprintf("\n");

    // Print table content.
    std::vector<double> finalValues;
    for (int pinNo = 0; pinNo < numPins; pinNo++) {
      dprintf("%11d,", pinNo + 1);
      for (SiteIter it = savedSites.Begin(); !it.End(); ++it) {
        if (pinNo == (numPins - 1)) {
          finalValues.push_back(*itTime);
        }
        dprintf("%20g,", *itTime);
        ++itTime;
      }
      dprintf("\n");
    }

    // Calculate and print PTE
    if (enablePTE) {
      if (doPTE) {
        dprintf("%11s,", "PTE");
        double site1Time(0.0);
        int siteCnt(0);
        vector<double>::iterator itVal = finalValues.begin();
        for (SiteIter it = savedSites.Begin(); !it.End(); ++it) {
          if (siteCnt == 0) {
            site1Time = *itVal;
            dprintf("%20s,", "");
          }
          else {
            double curSiteTime(*itVal);
            double pte = 100-(100 * (curSiteTime - site1Time) / siteCnt / site1Time);
            // std::cout << "site1:" << site1Time << " site" << siteCnt+1 << ":" << curSiteTime << std::endl;
            dprintf("%20g,", pte);
          }
          ++itVal;
          ++siteCnt;
        }
        dprintf("\n");
      }
      else {
        dprintf("\n");  // Let single site data that doesn't do PTE have an line just like PTE is done.
      }
    }
    dprintf("\n\n");
  }

  void startTestWithPostDelayReport(const char* title, const viHcviPinStrategy pinStrategy, const bool useFakeTime, const TTRTestTarget& target, const TTRSetup& preSetup, const TTRSetup& postSetup, const bool enablePostDelayReport)
  {
    dprintf("\n");
    subTestHeader(title, 1);

    if (enableSimTrace) LTXC::Core::TesterBus::TesterItf::enableLog();

    const Sites savedSites = ActiveSites;

    // Set testPins base on pinStrategy and gangNumber
    PinML testPins;
    getPinsFromStrategy(pinStrategy, testPins);
    int numPins = testPins.GetNumPins();

    double fakeResultVal(-1);

    vector<double> avgTime, minTime, maxTime, postDelayTime;
    PinSetupStruct pinStruct;
    Core::Register& reg(Core::HWContext::getCurrentThreadHWContext().getRegister());

    for (int pinNo = 0; pinNo < numPins; pinNo++) {
      Sites sites;
      pinStruct.pins += testPins[pinNo];

      for (SiteIter it = savedSites.Begin(); !it.End(); ++it) {
        sites += it.GetValue();
        RunTime.SetActiveSites(sites);
        double time = 0, min_time = 999999, max_time = 0, posted_delay = 0;
        int maxLoops = 32;
        int numTrash = 6;

        if (true == useFakeTime) {
          avgTime.push_back(fakeResultVal);
          minTime.push_back(fakeResultVal);
          maxTime.push_back(fakeResultVal);
          postDelayTime.push_back(fakeResultVal);
        }
        else {
          for (int loopNo = 0; loopNo < numTrash+maxLoops; ++loopNo) {
            // Preparation of the test
            if (preSetup)
            {
              preSetup(pinStruct);
            }

            FloatM1D pinResult;
            double timeOfEach = 0;
            double postedDelayOfEach = 0;
            // TIME.WaitForAllDelays();
            VI.Wait(pinStruct.pins);  // Wait for fpga time

            // Add a tag to wait for the bus to be cleared before sending target commands.
            utl_IPinML ipins = UTL_GetInternalPinML(pinStruct.pins);
            Core::Resource const &rsrcs = ipins.GetFilteredTesterBusResource();
            for ( Core::SegmentRsrcIter segItr(rsrcs); !segItr.atEnd(); ++segItr ) {
              reg.setResource(*segItr);
              reg.waitForTag(reg.getTag(0));
            }

            if (enableSimTrace && (numTrash <= loopNo)) {
              std::stringstream stm;
              stm << "--------- " << title << " start " << "(pins: " << pinStruct.pins << ", sites: " << sites << ") ---------";
              regBusForTraceMark->tracerMark(stm.str().c_str());
            }

            TIME.StartTimer(); // Start of timer, only after setup is completed and stable.
            target(pinStruct); // Focused API whose benchmark measurement is done.
            timeOfEach = TIME.StopTimer(); // Stop of timer, immediately after API is returned.

            if (enableSimTrace && (numTrash <= loopNo)) {
              std::stringstream stm;
              stm << "--------- " << title << " end " << "(pins: " << pinStruct.pins << ", sites: " << sites << ") ---------";
              regBusForTraceMark->tracerMark(stm.str().c_str());
            }

            if (enablePostDelayReport) {
              TIME.StartTimer(); // Start posted delay timer, only after API returned.
              // TIME.WaitForAllDelays(); // Wait for posted delay time to expire.
              VI.Wait(pinStruct.pins);  // Wait for fpga time
              postedDelayOfEach = TIME.StopTimer(); // Stop of timer, immediately after API is returned.
            }

            if (numTrash <= loopNo) {
              posted_delay += postedDelayOfEach;
              min_time = timeOfEach < min_time ? timeOfEach : min_time;
              max_time = timeOfEach > max_time ? timeOfEach : max_time;
              time += timeOfEach;
            }

            if (postSetup)
            {
              postSetup(pinStruct);
            }
          }

          avgTime.push_back(time / maxLoops * 1e3);
          minTime.push_back(min_time * 1e3);
          maxTime.push_back(max_time * 1e3);

          if (enablePostDelayReport) {
            postDelayTime.push_back(posted_delay / maxLoops * 1e3);
          }
          else {
            postDelayTime.push_back(fakeResultVal);
          }
        }
      }
    }

    if (enableSimTrace) LTXC::Core::TesterBus::TesterItf::disableLog();

    printMeasureResult("Average time (ms) vs number of pins and number of sites.", savedSites, numPins, avgTime.begin(), true);
    printMeasureResult("Minimum time (ms) vs number of pins and number of sites.", savedSites, numPins, minTime.begin(), true);
    printMeasureResult("Maximum time (ms) vs number of pins and number of sites.", savedSites, numPins, maxTime.begin(), true);
    
    printMeasureResult("VI.Wait time (ms) vs number of pins and number of sites.", savedSites, numPins, postDelayTime.begin(), false);

    RunTime.SetActiveSites(savedSites);
  }

  void startTest(const char* title, const viHcviPinStrategy pinStrategy, const bool useFakeTime, const TTRTestTarget& target, const TTRSetup& preSetup = emptySetup, const TTRSetup& postSetup = emptySetup)
  {
    startTestWithPostDelayReport(title, pinStrategy, useFakeTime, target, preSetup, postSetup, true);
  }

}