#pragma once
/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

//////////////////////////////////////////////////////////////////////////
//
// File:        DcvPowerMonitor.h
//
// History:     11/05/2012 Ming Fu.  Rev. 1.0  Created
//
// Description: This is a generic Power Monitor routine that will test 
//              power monitor device. This routine requires the power 
//              monitor info (dcvPwrMonInfo) structure be filled by the
//              caller and the routine will do the test.
//
//////////////////////////////////////////////////////////////////////////

  #include <string>

  // Forward declaration.
  class utl_IPinML;

  namespace LTXC {
  namespace DCVAPI {


  struct dcvPwrMonChInfo {
    const int         channelNum;     // Monitor channel (0-11)
    const std::string voltageName;    // voltage name
    double            voltageExpt;    // expected voltage
    double            volLowLimit;    // low limit voltage
    double            volHighLimit;   // high limit voltage
  };
  
  struct dcvPwrMonInfo {
    const std::string      partName;       // part name: the name of Power Monitor
                                      // Controller, ie: "MAX16046"
    const std::string      busName;        // bus name
    const size_t           devAddr;        // device address
    const size_t           numOfChToTest;  // total number of channels to test
    const dcvPwrMonChInfo * const chanList; // Pointer to first array element
  };
  
  class DcvPowerMonitor
  {
  public:
    static bool doPowerMonitorTest(const dcvPwrMonInfo &pwrMonInfo, const utl_IPinML &pinsToTest);
    static bool displayPowerMonitorRevision(const dcvPwrMonInfo &pwrMonInfo, const utl_IPinML &pinsToTest);
  };
} // end namespace LTXC
}// end namespace DCVAPI
