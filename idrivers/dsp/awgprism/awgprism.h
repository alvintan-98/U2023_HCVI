#pragma once
/*************************************************************************\
* (c) Copyright 2018-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// PHX_PRISM DSP Analog Waveform generator physical driver header file

#include "dev/UnisonDriver.h"

// This is intentionally a non self contained header file
// in order to minimize header files dependencies.
// This is acceptable with header files non visible to the user.

// ---------------------------------------------------------------------------

class AWGPRISM_DRIVER : public UTL_DRIVER
{
public:
  static int GetHardwareType() { return hwType; }

  AWGPRISM_DRIVER();

  void Initialize(UTL_DRIVER_MODE mode);
  void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
  void ProcessEvent(UTL_DRIVER_EVENT event);
  void DumpProperty(int propId) const;

private:
  static int hwType;
};

// ---------------------------------------------------------------------------

class AwgCapDriver {
public:
    static void DumpChannelSetup();
    static void DumpProperty(std::string propId);
    static void SetupAwgDebugFlags(std::string value);
    static void SetupAwgCoefficients(std::string value);
    static void DumpAwgCoefficients();
    static void SetupAwgStartTimeout(std::string value);
    static void SetupAwgTagDelay(std::string value);
};

// ---------------------------------------------------------------------------
