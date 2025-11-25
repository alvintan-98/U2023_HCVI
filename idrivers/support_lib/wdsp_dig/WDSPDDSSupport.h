#pragma once
//-----------------------------------------------------------------------------------------------------
// WDSPDDSSupport.h
//-----------------------------------------------------------------------------------------------------
/*************************************************************************\
* (c) Copyright 2019-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
/*! @file
 *   WDSP/D DDS Support Module
*/

//-----------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------
#include "cosmlib/numeric/AutoValues.h"
#include "testerbus/hwaccess/HWContext.h"

// Support routines for programming the clock DDS's

namespace LTXC {
  namespace WDSP_DIG {
    // ---------------------------------------------------------------------------
    // class WDSPDDSSupport - ConfigSupport helper services
    // ---------------------------------------------------------------------------
    class WDSPDDSSupport {
    public:
      typedef enum {
        clkDDS = 1,
        digDDS = 3
      } wdspDDSTypes;

      typedef enum {
        ddsSuccess = 0, // Successful completion
        ddsTimeout = 1, // Operation timedout on HW
        ddsRange = 2, // Invalid frequency for operation
        ddsUnsupp = 3, // Unsupported DDS
        ddsOverflow = 4 // JESD frequency counter overflowed
      } wdspDDSErr;

      WDSPDDSSupport() {};
      static const WDSPDDSSupport &reference();
      wdspDDSErr programDds(Core::HWContext&, wdspDDSTypes, double) const; // To program based on frequency
      wdspDDSErr programDds(Core::HWContext&, wdspDDSTypes, Cosmos::ulong64) const; // To program based on tuning word
      Cosmos::ulong64 calcTuningWord(wdspDDSTypes, double) const; // Calulate tuning word from frequency
      double calcFrequency(wdspDDSTypes, Cosmos::ulong64) const; // Calculate frequency from tuning word
      wdspDDSErr getFrequency(Core::HWContext&, wdspDDSTypes, double&) const; // Read DDS and return frequency
      wdspDDSErr getTuningWord(Core::HWContext&, wdspDDSTypes, Cosmos::ulong64&) const; // Read DDS and return tuning word
      wdspDDSErr measFreqCounter(Core::HWContext&, wdspDDSTypes, double&,
          unsigned int&, unsigned int&) const; // Measure frequency using the built-in counter
      wdspDDSErr measFreqCounter(Core::HWContext&, wdspDDSTypes,
          unsigned int, unsigned int&) const; // Measure frequency using the built-in counter
      static constexpr double digDdsDef   = 1.9e+9;
      static constexpr double digDdsMin   = 1.8e+9;
      static constexpr double digDdsMax   = 2.7e+9;
      static constexpr double digDds1960M = 1.96e+9;
      static constexpr double digDds2000M = 2.0e+9;
      static constexpr double digDds2046M = 2.046875e+9;
      static constexpr double digDds2200M = 2.2e+9;
      static constexpr double digDds2400M = 2.4e+9;
      static constexpr double digDds2456M = 2.45625e+9;
      static constexpr double digDds2500M = 2.5e+9;
      static constexpr double windowLSB   = 640.0e-9; // Frequency counter Window is 640ns/bit

    private:
      bool writeTuningWord(Core::HWContext&, wdspDDSTypes, Cosmos::ulong64) const;

    private:
      // Disallow copies of any kind.
      WDSPDDSSupport(WDSPDDSSupport const &);
      WDSPDDSSupport &operator=(WDSPDDSSupport const &);
    };
  }
}
