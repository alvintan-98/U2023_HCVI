#pragma once
/*************************************************************************\
* (c) Copyright 2014-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* PD1 VI Physical driver header file                                    *
\*************************************************************************/

#include "support_lib/pd/pd.h"

namespace LTXC {

class PD1_DRIVER : public UTL_DRIVER
{
public:
  static int GetHardwareType() { return hwType; }

  PD1_DRIVER();
  virtual ~PD1_DRIVER();

  void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
  // create and register resource and properties
  void Initialize(UTL_DRIVER_MODE driver_mode);
  void ProcessEvent(UTL_DRIVER_EVENT driver_event);

private:
  static int hwType;
};

  // Initialization
  class PD1_PR_INITIALIZE: public PD_PR_INITIALIZE
  {
  public:
    PD1_PR_INITIALIZE(int propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
      PD_PR_INITIALIZE(propertyId, usageFlags) {}

    void initForce(Core::HWContext &hwc, bool isForce = false);
  };

  // Connect
  class PD1_PR_CONNECT_SETUP: public PD_PR_CONNECT_SETUP
  {
  public:
    PD1_PR_CONNECT_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);

    //bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);

  };

  // Clamps
  double const PD_CLAMPV_MIN = -12.0;
  double const PD_CLAMPV_MAX = 12.0;

  double const PD_FORCEV_MIN = -10.0;
  double const PD_FORCEV_MAX = 10.0;
  double const PD_FORCEV_DEF = 0.0;
  double const PD_FORCEV_LSB = 10.5 / 32768.0; // 10V range

  // Force
  class PD1_PR_FORCEV_SETUP: public PD_PR_FORCEV_SETUP
  {
  public:
    PD1_PR_FORCEV_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);

    bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
  };

}; // namespace
