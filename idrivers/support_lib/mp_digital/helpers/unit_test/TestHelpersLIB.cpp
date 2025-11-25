/*************************************************************************\
* (c) Copyright 2018-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//-----------------------------------------------------------------------------
// TestHelpersLIB.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the MP1 Helpers drivers.
//
// 
// 
//-----------------------------------------------------------------------------

#include "support_lib/mp_digital/helpers/portIterators.h"
#include "PinSupport.h"
#include "unit_test/LtxUtso.h"
#include "testerbus/hwaccess/HWContext.h"

//#define SHOW_DEBUG
// TODO:  add 2-site adapterboard to the unit test.
//#define TWO_SITE

using namespace LTXC;
using namespace std;

bool isEUT = false;  // TestHelpersEUT.cpp set true because standalone EUT not supporting user defined constraint

namespace {

#ifdef SHOW_DEBUG
  int showDebug(1);
#else
  int showDebug(0);
#endif

#ifdef TWO_SITE
  Core::Resource allTxPortRsrcs[] = {
    Core::Resource("P00.site1"),
    Core::Resource("P10.site1"),
    Core::Resource("P00.site2"),
    Core::Resource("P10.site2"),
    Core::Resource("P12.site1"),
    Core::Resource("P22.site1"),
    Core::Resource("P12.site2"),
    Core::Resource("P22.site2"),
    Core::Resource("P24.site1"),
    Core::Resource("P34.site1"),
    Core::Resource("P24.site2"),
    Core::Resource("P34.site2"),
    Core::Resource("P36.site1"),
    Core::Resource("P46.site1"),
    Core::Resource("P36.site2"),
    Core::Resource("P46.site2"),
    Core::Resource("P48.site1"),
    Core::Resource("P58.site1"),
    Core::Resource("P48.site2"),
    Core::Resource("P58.site2"),
    Core::Resource("P60.site1"),
    Core::Resource("P69.site1"),
    Core::Resource("P70.site1"),
    Core::Resource("P60.site2"),
    Core::Resource("P69.site2"),
    Core::Resource("P70.site2"),
    Core::Resource("P72.site1"),
    Core::Resource("P81.site1"),
    Core::Resource("P82.site1"),
    Core::Resource("P72.site2"),
    Core::Resource("P81.site2"),
    Core::Resource("P82.site2"),
  };
#else
  Core::Resource allTxPortRsrcs[] = {
    Core::Resource("P00.site1"),
    Core::Resource("P10.site1"),
    Core::Resource("P12.site1"),
    Core::Resource("P22.site1"),
    Core::Resource("P24.site1"),
    Core::Resource("P34.site1"),
    Core::Resource("P36.site1"),
    Core::Resource("P46.site1"),
    Core::Resource("P48.site1"),
    Core::Resource("P58.site1"),
    Core::Resource("P60.site1"),
    Core::Resource("P69.site1"),
    Core::Resource("P70.site1"),
    Core::Resource("P72.site1"),
    Core::Resource("P81.site1"),
    Core::Resource("P82.site1"),
  };
#endif
  unsigned const numAllTxRsrcs = sizeof(allTxPortRsrcs) / sizeof(allTxPortRsrcs[0]);

  // Odd pin port iteration should give the same result as all pins iteration,
  // because they share the same port.
  Core::Resource oddTxPortRsrcs[numAllTxRsrcs] = allTxPortRsrcs;

  // Pin0 per-port iteration should give the same result as all pins iteration.
  Core::Resource pins0TxPortRsrcs[numAllTxRsrcs] = allTxPortRsrcs;

  // Pin1 per-port does not give the same result as Pin0, because pins 69 and
  // 81 (slot-relative) are single-pin ports.
  Core::Resource pins1TxPortRsrcs[] = {
    Core::Resource("P00.site1"),
    Core::Resource("P10.site1"),
    Core::Resource("P12.site1"),
    Core::Resource("P22.site1"),
    Core::Resource("P24.site1"),
    Core::Resource("P34.site1"),
    Core::Resource("P36.site1"),
    Core::Resource("P46.site1"),
    Core::Resource("P48.site1"),
    Core::Resource("P58.site1"),
    Core::Resource("P60.site1"),
    Core::Resource("P70.site1"),
    Core::Resource("P72.site1"),
    Core::Resource("P82.site1"),
  };

  Core::Resource pins8TxPortRsrcs[] = {
    Core::Resource("P00.site1"),
    Core::Resource("P12.site1"),
    Core::Resource("P24.site1"),
    Core::Resource("P36.site1"),
    Core::Resource("P48.site1"),
    Core::Resource("P60.site1"),
    Core::Resource("P72.site1"),
  };

  // RX resources

  Core::Resource allRxPortRsrcs[] = {
    Core::Resource("P00.site1"),
    Core::Resource("P10.site1"),
    Core::Resource("P12.site1"),
    Core::Resource("P22.site1"),
    Core::Resource("P24.site1"),
    Core::Resource("P34.site1"),
    Core::Resource("P36.site1"),
    Core::Resource("P46.site1"),
    Core::Resource("P48.site1"),
    Core::Resource("P58.site1"),
    Core::Resource("P60.site1"),
    Core::Resource("P68.site1"),
    Core::Resource("P72.site1"),
    Core::Resource("P80.site1"),
  };
  unsigned const numAllRxRsrcs = sizeof(allRxPortRsrcs) / sizeof(allRxPortRsrcs[0]);

  // Odd pin port iteration should give the same result as all pins iteration,
  // because they share the same port.
  Core::Resource oddRxPortRsrcs[numAllRxRsrcs] = allRxPortRsrcs;

  // Pin0 per-port iteration should give the same result as all pins iteration.
  Core::Resource pins0RxPortRsrcs[numAllRxRsrcs] = allRxPortRsrcs;

  // Pin1 per-port iteration should give the same result as all pins
  // iteration, because there are no single-pin RX ports.
  Core::Resource pins1RxPortRsrcs[numAllRxRsrcs] = allRxPortRsrcs;

  Core::Resource pins3RxPortRsrcs[] = {
    Core::Resource("P00.site1"),
    Core::Resource("P12.site1"),
    Core::Resource("P24.site1"),
    Core::Resource("P36.site1"),
    Core::Resource("P48.site1"),
    Core::Resource("P60.site1"),
    Core::Resource("P68.site1"),
    Core::Resource("P72.site1"),
    Core::Resource("P80.site1"),
  };

  Core::Resource pins7RxPortRsrcs[] = {
    Core::Resource("P00.site1"),
    Core::Resource("P12.site1"),
    Core::Resource("P24.site1"),
    Core::Resource("P36.site1"),
    Core::Resource("P48.site1"),
    Core::Resource("P60.site1"),
    Core::Resource("P72.site1"),
  };

  Core::Resource pins8RxPortRsrcs[] = {
    Core::Resource("P00.site1"),
    Core::Resource("P12.site1"),
    Core::Resource("P24.site1"),
    Core::Resource("P36.site1"),
    Core::Resource("P48.site1"),
  };
}

//-----------------------------------------------------------------------------
TEST(Check_Iterators)
{
    using namespace LTXC::MP1;
    cout << endl << "----------------------------------------" << endl;
    cout         << "Check Nested Iterators Test             " << endl;
    cout         << "----------------------------------------" << endl;

    UTL::PinML allPins("allPins");
    UTL::PinML oddPins("oddPins");
    UTL::PinML pins0PerPort("pin0perPort");
    UTL::PinML pins1PerPort("pin1perPort");
    UTL::PinML pins8PerPortTx("pin8perPortTx");
    UTL::PinML pins3PerPortRx("pin3perPortRx");
    UTL::PinML pins7PerPortRx("pin7perPortRx");
    UTL::PinML pins8PerPortRx("pin8perPortRx");

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    {
        cout << "TX Port Iterators" << endl;

        utl_IPinML iPins = UTL_GetInternalPinML(allPins);
        Core::Resource allRsrc(iPins.GetFilteredTesterBusResource());
        if (showDebug)
          cout << "all TX ports " << endl;
        unsigned i=0;
        for(MP1GroupRsrcIter txItr(allRsrc, txIter); !txItr.atEnd(); ++txItr, ++i) {
            if (showDebug)
              cout << "allPins txItr Resource = " << (*txItr) << endl;
            CHECK(i < sizeof(allTxPortRsrcs));
            // CHECK will show the C++ argument names in the log.
            // CHECK_EQUAL will show the values.  Both may be useful,
            // depending on the circumstances.
            CHECK_EQUAL(allTxPortRsrcs[i] , (*txItr));
        }

        iPins = UTL_GetInternalPinML(oddPins);
        Core::Resource oddRsrc(iPins.GetFilteredTesterBusResource());
        if (showDebug)
          cout << "odd TX ports " << endl;
        i = 0;
        for(MP1GroupRsrcIter txItr(oddRsrc, txIter); !txItr.atEnd(); ++txItr, ++i) {
            if (showDebug)
              cout << "txItr Resource = " << (*txItr) << endl;
            CHECK(i < sizeof(oddTxPortRsrcs));
            CHECK_EQUAL(oddTxPortRsrcs[i] , (*txItr));
        }

        iPins = UTL_GetInternalPinML(pins0PerPort);
        Core::Resource pins0(iPins.GetFilteredTesterBusResource());
        if (showDebug)
          cout << "pins0perPort " << endl;
        i = 0;
        for(MP1GroupRsrcIter txItr(pins0, txIter); !txItr.atEnd(); ++txItr, ++i) {
            if (showDebug)
              cout << "txItr Resource = " << (*txItr) << endl;
            CHECK(i < sizeof(pins0TxPortRsrcs));
            CHECK_EQUAL(pins0TxPortRsrcs[i] , (*txItr));
        }

        iPins = UTL_GetInternalPinML(pins1PerPort);
        Core::Resource pins1(iPins.GetFilteredTesterBusResource());
        if (showDebug)
          cout << "pins1perPort " << endl;
        i = 0;
        for(MP1GroupRsrcIter txItr(pins1, txIter); !txItr.atEnd(); ++txItr, ++i) {
            if (showDebug)
              cout << "txItr Resource = " << (*txItr) << endl;
            CHECK(i < sizeof(pins1TxPortRsrcs));
            CHECK_EQUAL(pins1TxPortRsrcs[i] , (*txItr));
        }

        iPins = UTL_GetInternalPinML(pins8PerPortTx);
        Core::Resource pins8(iPins.GetFilteredTesterBusResource());
        if (showDebug)
          cout << "pins8perPortTx " << endl;
        i = 0;
        for(MP1GroupRsrcIter txItr(pins8, txIter); !txItr.atEnd(); ++txItr, ++i) {
            if (showDebug)
              cout << "txItr Resource = " << (*txItr) << endl;
            CHECK(i < sizeof(pins8TxPortRsrcs));
            CHECK_EQUAL(pins8TxPortRsrcs[i] , (*txItr));
        }
    }
        // RX port tests
    {
      cout << "RX Port Iterators" << endl;
      utl_IPinML iPins = UTL_GetInternalPinML(allPins);
      Core::Resource allRsrc(iPins.GetFilteredTesterBusResource());
      if (showDebug)
        cout << "all RX ports " << endl;
      unsigned i=0;
      for(MP1GroupRsrcIter rxItr(allRsrc, rxIter); !rxItr.atEnd(); ++rxItr, ++i) {
          if (showDebug)
            cout << "allPins rxItr Resource = " << (*rxItr) << endl;
          CHECK(i < sizeof(allRxPortRsrcs));
          CHECK_EQUAL(allRxPortRsrcs[i] , (*rxItr));
      }

      iPins = UTL_GetInternalPinML(oddPins);
      Core::Resource oddRsrc(iPins.GetFilteredTesterBusResource());
      if (showDebug)
        cout << "odd RX ports " << endl;
      i = 0;
      for(MP1GroupRsrcIter rxItr(oddRsrc, rxIter); !rxItr.atEnd(); ++rxItr, ++i) {
          if (showDebug)
            cout << "rxItr Resource = " << (*rxItr) << endl;
          CHECK(i < sizeof(oddRxPortRsrcs));
          CHECK_EQUAL(oddRxPortRsrcs[i] , (*rxItr));
      }

      iPins = UTL_GetInternalPinML(pins0PerPort);
      Core::Resource pins0(iPins.GetFilteredTesterBusResource());
      if (showDebug)
        cout << "pins0perPort " << endl;
      i = 0;
      for(MP1GroupRsrcIter rxItr(pins0, rxIter); !rxItr.atEnd(); ++rxItr, ++i) {
          if (showDebug)
            cout << "rxItr Resource = " << (*rxItr) << endl;
          CHECK(i < sizeof(pins0RxPortRsrcs));
          CHECK_EQUAL(pins0RxPortRsrcs[i] , (*rxItr));
      }

      iPins = UTL_GetInternalPinML(pins1PerPort);
      Core::Resource pins1(iPins.GetFilteredTesterBusResource());
      if (showDebug)
        cout << "pins1perPort " << endl;
      i = 0;
      for(MP1GroupRsrcIter rxItr(pins1, rxIter); !rxItr.atEnd(); ++rxItr, ++i) {
          if (showDebug)
            cout << "rxItr Resource = " << (*rxItr) << endl;
          CHECK(i < sizeof(pins1RxPortRsrcs));
          CHECK_EQUAL(pins1RxPortRsrcs[i] , (*rxItr));
      }

      iPins = UTL_GetInternalPinML(pins3PerPortRx);
      Core::Resource pins3(iPins.GetFilteredTesterBusResource());
      if (showDebug)
        cout << "pins3perPortRx " << endl;
      i = 0;
      for(MP1GroupRsrcIter rxItr(pins3, rxIter); !rxItr.atEnd(); ++rxItr, ++i) {
          if (showDebug)
            cout << "rxItr Resource = " << (*rxItr) << endl;
          CHECK(i < sizeof(pins3RxPortRsrcs));
          CHECK_EQUAL(pins3RxPortRsrcs[i] , (*rxItr));
      }

      iPins = UTL_GetInternalPinML(pins7PerPortRx);
      Core::Resource pins7(iPins.GetFilteredTesterBusResource());
      if (showDebug)
        cout << "pins7perPortRx " << endl;
      i = 0;
      for(MP1GroupRsrcIter rxItr(pins7, rxIter); !rxItr.atEnd(); ++rxItr, ++i) {
          if (showDebug)
            cout << "rxItr Resource = " << (*rxItr) << endl;
          CHECK(i < sizeof(pins7RxPortRsrcs));
          CHECK_EQUAL(pins7RxPortRsrcs[i] , (*rxItr));
      }
      iPins = UTL_GetInternalPinML(pins8PerPortRx);
      Core::Resource pins8(iPins.GetFilteredTesterBusResource());
      if (showDebug)
        cout << "pins8perPortRx " << endl;
      i = 0;
      for(MP1GroupRsrcIter rxItr(pins8, rxIter); !rxItr.atEnd(); ++rxItr, ++i) {
          if (showDebug)
            cout << "rxItr Resource = " << (*rxItr) << endl;
          CHECK(i < sizeof(pins8RxPortRsrcs));
          // CHECK will show the C++ argument names in the log.
          // CHECK_EQUAL will show the values.
          CHECK_EQUAL(pins8RxPortRsrcs[i] , (*rxItr));
      }
    }


    cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"
              << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
}

