#pragma once
/*************************************************************************\
* (c) Copyright 2013, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

///////////////////////////////////////////////////////////////////////////
//
// Module:  SD_PpmuTestSupport.h
//
// Purpose: support functions and variables common to HSI2 ppmu cal/ck/ver
//
// History:
//          20130114 -nbg- Created.
//
///////////////////////////////////////////////////////////////////////////

#include <vector>
#include "UnisonDiag.h"  // For utl_IPinML, FloatS, etc.
#include "dev/PinSupport.h"
#include "dev/PinGroupFilter.h"
#include "support_lib/hsix/cal_data/HSI1xCalData.h"
#include "XDB/Phoenix/derived/registers/PHX_HSI2x.h"

namespace DCV {
  const double relaySettlingDelay = 0.5e-3;  //need to find real value
  const double dutSettlingDelay   = 1.5e-3;  //need to find real value
  const double settlingDelay      = 1.0e-3;  //need to find real value
  const double iRngSettlingDelay[LTXC::Helios::RANGEI_MAX] =
    {40.0e-3,//rngE
     10.0e-3,
     5.0e-3,
     5.0e-3,
     5.0e-3};//rngA
  const double vref2RelaySettlingDelay  = 4.0e-3; //from DH

  const double ICLAMP_LSB(LTXC::PHX_HSI2x::SEG1::HS2::PMU_IC_REF_VAL_LSB * 10000.0); // ICLAMP MAX LSB = 16e-9*10000=160e-6

  const double MAX_ICLAMP(31.25e-3-ICLAMP_LSB);    // +31.25 mA - 160e-6 = +31.09 mA
  const double MIN_ICLAMP(-31.25e-3+ICLAMP_LSB);   // -31.25 mA + 160e-6 = -31.09 mA
  const double MAX_VFORCE_RANGE(3.5);              // +3.5 V
  const double MAX_VCLAMP(3.55);               // +3.55 V
  const double MIN_VCLAMP(-1.5);               // -1.5 V 

  static const unsigned int MAX_NUM_HSI2x = 64;

  enum{
    ISNK_CLAMP,
    ISRC_CLAMP,
    CLAMP_MAX_TYPE
  };

  static const int numPpmuAvgs[3] =  {10, 100, 100}; // ck, cal, vrf

  //class to store pin results and data
  class PinInfoStatusData{
  public:
    std::vector<double> meas1D;
    std::vector<double> expect1D;
    int slot, chNum;
    bool isPass;
    PinInfoStatusData();
    PinInfoStatusData(const PinInfoStatusData &from);
    PinInfoStatusData & operator=(const PinInfoStatusData&);
  };

  class PinInfoStatusDataMix{
  public:
    std::vector<double> meas1D;
    std::vector<unsigned int> expect1D;
    int slot, chNum;
    bool isPass;
    PinInfoStatusDataMix();
    PinInfoStatusDataMix(const PinInfoStatusDataMix &from);
    PinInfoStatusDataMix & operator=(const PinInfoStatusDataMix&);
  };

  class PpmuDriverControl{
  public:

    enum dcvPpmuFeedbackType{
      DCV_PPMU_FB_TIGHT = 0x0,
      DCV_PPMU_FB_LOCAL = 0x1,
      DCV_PPMU_FB_REMOTE = 0x2,
      DCV_PPMU_FB_MAX_TYPE
    };

    PpmuDriverControl();
    ~PpmuDriverControl();
    void Restore(utl_IPinML iPinML);
    void Disconnect(utl_IPinML iPinML);
    void SetFeedbackType(utl_IPinML iPinML, dcvPpmuFeedbackType type);

  private:
    std::vector<unsigned int> restore_PE_CH_PMU_CTL_Data;
    std::vector<unsigned int> restore_PE_CH_LVL_SEL_PMU_CTL_Data;//use map with resource?
    std::vector<unsigned int> restore_PE_CH_ANALOG_CTL_REV7_Data;
  };

  double convertDacValToFloat(unsigned int hwVal);

  typedef std::vector<double> resVal1D;
  typedef std::map<int, resVal1D> ResValMap;
  void GetResistorValueMap(utl_IPinML pins, ResValMap &resValMap);
};
