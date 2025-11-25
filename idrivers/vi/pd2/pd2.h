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
* PD2 VI Physical driver header file                                      *
\*************************************************************************/

#include "support_lib/pd/pd.h"

namespace LTXC {

  class PD2_DRIVER : public UTL_DRIVER
  {
  public:
    static int GetHardwareType() { return hwType; }

    PD2_DRIVER();
    virtual ~PD2_DRIVER();

    void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
    // create and register resource and properties
    void Initialize(UTL_DRIVER_MODE driver_mode);
    void ProcessEvent(UTL_DRIVER_EVENT driver_event);

  private:
    static int hwType;
  };

  // Initialization
  class PD2_PR_INITIALIZE: public PD_PR_INITIALIZE
  {
  public:
    PD2_PR_INITIALIZE(int propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
      PD_PR_INITIALIZE(propertyId, usageFlags) {}

    void initForce(Core::HWContext &hwc, bool isForce = false);
  };

  // Connect
  class PD2_PR_CONNECT_SETUP: public PD_PR_CONNECT_SETUP
  {
  public:
    PD2_PR_CONNECT_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);

    //bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);

  };

  // Clamps
  double const PD_CLAMPV_MIN = -12.0;
  double const PD_CLAMPV_MAX = 22.0;

  double const PD_FORCEV_MIN = -10.0;
  double const PD_FORCEV_MAX = 20.0;
  double const PD_FORCEV_DEF = 0.0;
  double const PD_FORCEV_LSB = 10.5 / 32768.0; // 10V range
  double const PD_FORCEV_HV_LSB = 30.06 / 262144.0; // 30V range

  unsigned int convertHvDacDouble2Int(double fval, double rangeLsb) {
    return static_cast<unsigned int>(static_cast<int>((fval + 10.03) / rangeLsb + 0.5));
  }

  // Force
  class PD2_PR_FORCEV_SETUP: public PD_PR_FORCEV_SETUP
  {
  public:
    PD2_PR_FORCEV_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);

    bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);

  };

  // Measure
  class PD2_PR_MEASURE_SETUP: public PD_PR_MEASURE_SETUP
  {
  public:
    PD2_PR_MEASURE_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
      PD_PR_MEASURE_SETUP(propertyId, usageFlags) {}

  protected:
    void writeMeasVRange(utl_IPinML const &pins, FloatM1D const &vrange);
  };

  class PD2_PR_READ_MEASURE_AVERAGE: public PD_PR_READ_MEASURE_AVERAGE
  {
  public:
    PD2_PR_READ_MEASURE_AVERAGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket) :
      PD_PR_READ_MEASURE_AVERAGE(propertyId, usageFlags, maxRsrcPerBucket) {}

  protected:
    double getVmeasValOffset(double vmeasRange);
  };

  class PD2_PR_READ_MEASURE_SAMPLES: public PD_PR_READ_MEASURE_SAMPLES
  {
  public:
    PD2_PR_READ_MEASURE_SAMPLES(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
      PD_PR_READ_MEASURE_SAMPLES(propertyId, usageFlags) {}

  protected:
    double getVmeasValOffset(double vmeasRange);
  };

}; // namespace
