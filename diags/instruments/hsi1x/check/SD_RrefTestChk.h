
#pragma once

#include "dev/DcvTaskBase.h"
//#include "../common/SD1_DiagUtil.h"
#include "dev/DcvReg.h"
#include <sstream>
#include "UnisonDiag.h"  // For utl_IPinML, FloatS, etc.

class SD_RrefTestChk : public LTXC::DCVAPI::DcvTaskBase
{
  public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&);
    virtual void TaskCleanup(const utl_IPinML&);
    SD_RrefTestChk();

  private:

    // generic parameters
    int verbose;
    bool isSim;

    bool runtest(const utl_IPinML& iPins, int dcvMode);

    double PMU_0VExpect;
    double PMU_0VLoLimit;
    double PMU_0VHiLimit;
    int PMU_0VDlogId;
    std::stringstream PMU_0VDlogMsg;

    double if1ref_RExpect;
    double if1ref_RLoLimit;
    double if1ref_RHiLimit;
    int if1ref_RDlogId;
    std::stringstream if1ref_RDlogMsg;

    double if1_0V8_RrawExpect;
    double if1_0V8_RrawLoLimit;
    double if1_0V8_RrawHiLimit;
    int if1_0V8_RrawDlogId;
    std::stringstream if1_0V8_RrawDlogMsg;

    double vs2_0V8RrawExpect;
    double vs2_0V8RrawLoLimit;
    double vs2_0V8RrawHiLimit;
    int vs2_0V8RrawDlogId;
    std::stringstream vs2_0V8RrawDlogMsg;

    double if1_0V8_RExpect;
    double if1_0V8_RLoLimit;
    double if1_0V8_RHiLimit;
    int if1_0V8_RDlogId;
    std::stringstream if1_0V8_RDlogMsg;

    double vs2_0V8RExpect;
    double vs2_0V8RLoLimit;
    double vs2_0V8RHiLimit;
    int vs2_0V8RDlogId;
    std::stringstream vs2_0V8RDlogMsg;

    double vf1_0V8_RrawExpect;
    double vf1_0V8_RrawLoLimit;
    double vf1_0V8_RrawHiLimit;
    int vf1_0V8_RrawDlogId;
    std::stringstream vf1_0V8_RrawDlogMsg;

    double vf1_0V8_RExpect;
    double vf1_0V8_RLoLimit;
    double vf1_0V8_RHiLimit;
    int vf1_0V8_RDlogId;
    std::stringstream vf1_0V8_RDlogMsg;

    double rf1_0V8RExpect;
    double rf1_0V8RLoLimit;
    double rf1_0V8RHiLimit;
    int rf1_0V8RDlogId;
    std::stringstream rf1_0V8RDlogMsg;

    double iopen1_EF_F_RrawExpect;
    double iopen1_EF_F_RrawLoLimit;
    double iopen1_EF_F_RrawHiLimit;
    int iopen1_EF_F_RrawDlogId;
    std::stringstream iopen1_EF_F_RrawDlogMsg;

    double iopen1_EF_F_RExpect;
    double iopen1_EF_F_RLoLimit;
    double iopen1_EF_F_RHiLimit;
    int iopen1_EF_F_RDlogId;
    std::stringstream iopen1_EF_F_RDlogMsg;

    double iopen1_RrawSExpect;
    double iopen1_RrawSLoLimit;
    double iopen1_RrawSHiLimit;
    int iopen1_RrawSDlogId;
    std::stringstream iopen1_RrawSDlogMsg;

    double iopen1_RExpect;
    double iopen1_RLoLimit;
    double iopen1_RHiLimit;
    int iopen1_RDlogId;
    std::stringstream iopen1_RDlogMsg;
};
