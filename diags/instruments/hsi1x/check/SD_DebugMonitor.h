
#pragma once

#include "dev/DcvTaskBase.h"
//#include "../common/SD1_DiagUtil.h"
#include "dev/DcvReg.h"
#include <sstream>
#include "UnisonDiag.h"  // For utl_IPinML, FloatS, etc.

class SD_DebugMonitor : public LTXC::DCVAPI::DcvTaskBase
{
  public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&);
    virtual void TaskCleanup(const utl_IPinML&);
    SD_DebugMonitor();

  private:

    // generic parameters
    int verbose;
    bool isSim;

    bool runtest(const utl_IPinML& iPins, int dcvMode);

    double Neg2V25_RawExpect;
    double Neg2V25_RawLoLimit;
    double Neg2V25_RawHiLimit;
    int Neg2V25_RawDlogId;
    std::stringstream Neg2V25_RawDlogMsg;

    double BDGSExpect;
    double BDGSLoLimit;
    double BDGSHiLimit;
    int BDGSDlogId;
    std::stringstream BDGSDlogMsg;

    double Pos4V75_TempVExpect;
    double Pos4V75_TempVLoLimit;
    double Pos4V75_TempVHiLimit;
    int Pos4V75_TempVDlogId;
    std::stringstream Pos4V75_TempVDlogMsg;

    double Pos4V75_TempExpect;
    double Pos4V75_TempLoLimit;
    double Pos4V75_TempHiLimit;
    int Pos4V75_TempDlogId;
    std::stringstream Pos4V75_TempDlogMsg;

    double Neg2V25_TempVExpect;
    double Neg2V25_TempVLoLimit;
    double Neg2V25_TempVHiLimit;
    int Neg2V25_TempVDlogId;
    std::stringstream Neg2V25_TempVDlogMsg;

    double Neg2V25_TempExpect;
    double Neg2V25_TempLoLimit;
    double Neg2V25_TempHiLimit;
    int Neg2V25_TempDlogId;
    std::stringstream Neg2V25_TempDlogMsg;
};
