
#pragma once

#include "dev/DcvTaskBase.h"
//#include "../common/SD1_DiagUtil.h"
#include "dev/DcvReg.h"
#include <sstream>
#include "UnisonDiag.h"  // For utl_IPinML, FloatS, etc.


class SD_EFSwitchTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
  virtual void TaskSetup(const utl_IPinML&);
  virtual void TaskCleanup(const utl_IPinML&);
  SD_EFSwitchTest();

private:

  // generic parameters
  int verbose;
  bool isSim;

  bool runtest(const utl_IPinML& iPins, int dcvMode);

  double PMUx_VrefExpect;
  double PMUx_VrefLoLimit;
  double PMUx_VrefHiLimit;
  int PMUx_VrefDlogId;
  std::stringstream PMUx_VrefDlogMsg;

  double PMUx_IrefExpect;
  double PMUx_IrefLoLimit;
  double PMUx_IrefHiLimit;
  int PMUx_IrefDlogId;
  std::stringstream PMUx_IrefDlogMsg;

  double If1_2V_RrawExpect;
  double If1_2V_RrawLoLimit;
  double If1_2V_RrawHiLimit;
  int If1_2V_RrawDlogId;
  std::stringstream If1_2V_RrawDlogMsg;

  double Vs2_2V_RrawExpect;
  double Vs2_2V_RrawLoLimit;
  double Vs2_2V_RrawHiLimit;
  int Vs2_2V_RrawDlogId;
  std::stringstream Vs2_2V_RrawDlogMsg;

  double If1_2V_RExpect;
  double If1_2V_RLoLimit;
  double If1_2V_RHiLimit;
  int If1_2V_RDlogId;
  std::stringstream If1_2V_RDlogMsg;

  double Vs2_2V_RExpect;
  double Vs2_2V_RLoLimit;
  double Vs2_2V_RHiLimit;
  int Vs2_2V_RDlogId;
  std::stringstream Vs2_2V_RDlogMsg;

  double Vf1_2V_RrawExpect;
  double Vf1_2V_RrawLoLimit;
  double Vf1_2V_RrawHiLimit;
  int Vf1_2V_RrawDlogId;
  std::stringstream Vf1_2V_RrawDlogMsg;

  double Vf1_2V_RExpect;
  double Vf1_2V_RLoLimit;
  double Vf1_2V_RHiLimit;
  int Vf1_2V_RDlogId;
  std::stringstream Vf1_2V_RDlogMsg;

  double Rf1_2V_RExpect;
  double Rf1_2V_RLoLimit;
  double Rf1_2V_RHiLimit;
  int Rf1_2V_RDlogId;
  std::stringstream Rf1_2V_RDlogMsg;

  double Iopen1_EFrawExpect;
  double Iopen1_EFrawLoLimit;
  double Iopen1_EFrawHiLimit;
  int Iopen1_EFrawDlogId;
  std::stringstream Iopen1_EFrawDlogMsg;

  double Iopen1_EFExpect;
  double Iopen1_EFLoLimit;
  double Iopen1_EFHiLimit;
  int Iopen1_EFDlogId;
  std::stringstream Iopen1_EFDlogMsg;
};

