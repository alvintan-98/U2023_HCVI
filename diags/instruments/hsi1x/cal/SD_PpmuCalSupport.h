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

//////////////////////////////////////////////////////////////////////////
// Module:  SD_PpmuCalSupport.h
//
// Purpose: support functions for HSI2x ppmu cal
//
// History:
//          20130111 -nbg-  Created.
//
//////////////////////////////////////////////////////////////////////////

#include <vector>
#include <string>

class utl_IPinML; 

namespace DCV { 
  const int PPMU_MAX_DAC = 3; //F0,F1,F2

  class PinInfoStatusData;
  class PinInfoStatusDataMix;

  class CoeffDlogInfo {
  public:
    double expect;
    double loLimit;
    double hiLimit;
    int dlogId;
    std::string dlogMsg;
  };

  enum PPMU_CalSelect
  {
    PpmuMV_Cal,
    PpmuFV_Cal,
    PpmuMI_Cal,
    PpmuFI_Cal, 
    PpmuCV_Cal,

    LevelsCV_Cal,
    Comparator_Cal,
    ADCTransfer_Cal,
    Resistor_Cal,
    DAC_Cal,
  };

  void PpmuInitCalfactors(utl_IPinML iPins, PPMU_CalSelect cal_select, int iRange, int select);
  void PpmuInitCalfactors(utl_IPinML iPins, PPMU_CalSelect cal_select, int iRange);
  void PpmuInitCalfactors(utl_IPinML iPins, PPMU_CalSelect cal_select);

  class PpmuCalfactorBase
  {
  public:
    std::vector<PinInfoStatusData> pinInfoStatusData1D;//holds all pin data
    std::vector<bool> slotFlag;
     
    PpmuCalfactorBase();      
    virtual void PpmuInitCal(utl_IPinML iPins) = 0;
    virtual bool PpmuCalcAndStoreCal(bool clearCoeffsC2C3 = false, bool useDefaultCal = true) = 0;
    virtual void setCoeffDlogInfo(const std::vector <CoeffDlogInfo> & coeffDlogInfo) {
      coeffDlogInfoVec = coeffDlogInfo;
    }

  protected:
    std::vector <CoeffDlogInfo> coeffDlogInfoVec;
  };

  class PpmuCalfactorBaseMix
  {
  public:
    std::vector<PinInfoStatusDataMix> pinInfoStatusData1D;//holds all pin data
    std::vector<bool> slotFlag;
     
    PpmuCalfactorBaseMix();      
    virtual void PpmuInitCal(utl_IPinML iPins) = 0;
    virtual bool PpmuCalcAndStoreCal(bool clearCoeffsC2C3 = false, bool useDefaultCal = true) = 0;
  };

//----------------------------------------------------

  class PpmuMVCalfactors : public PpmuCalfactorBase{
  public:
    void PpmuInitCal(utl_IPinML iPins);
    bool PpmuCalcAndStoreCal(bool clearCoeffsC2C3 = false, bool useDefaultCal = true);
  };

  class PpmuFVCalfactors : public PpmuCalfactorBase{
  public:
    PpmuFVCalfactors()
    {
    }
    void PpmuInitCal(utl_IPinML iPins);
    bool PpmuCalcAndStoreCal(bool clearCoeffsC2C3 = false, bool useDefaultCal = true);
  };   

  class PpmuMICalfactors : public PpmuCalfactorBase{
  private:
    int range;

  public:
    PpmuMICalfactors(int irange);
    void PpmuInitCal(utl_IPinML iPins);
    bool PpmuCalcAndStoreCal(bool clearCoeffsC2C3 = false, bool useDefaultCal = true);
    void SetRange(int irange);
  };   

  class PpmuFICalfactors : public PpmuCalfactorBase{
  public:
    int range, isrcIsnkSelect;

    PpmuFICalfactors(int irange, int IsrcIsnkSelect);
    void PpmuInitCal(utl_IPinML iPins);
    bool PpmuCalcAndStoreCal(bool clearCoeffsC2C3 = false, bool useDefaultCal = true);
    void SetRange(int irange);
    void SetIsrcIsnkSelect(int select);
  };   

  class PpmuCVCalfactors : public PpmuCalfactorBase{
  public:
    int region;

    PpmuCVCalfactors(int cvRegion);
    void PpmuInitCal(utl_IPinML iPins);
    bool PpmuCalcAndStoreCal(bool clearCoeffsC2C3 = false, bool useDefaultCal = true);
    void SetRegion(int cvRegion);
  };   

  class PpmuCICalfactors : public PpmuCalfactorBase{
  public:
    int range;

    PpmuCICalfactors(int irange);
    void PpmuInitCal(utl_IPinML iPins);
    bool PpmuCalcAndStoreCal(bool clearCoeffsC2C3 = false, bool useDefaultCal = true);
    void SetRange(int irange);
  };

  class PpmuDacCalfactors : public PpmuCalfactorBaseMix{
  public:
    void PpmuInitCal(utl_IPinML iPins);
    bool PpmuCalcAndStoreCal(bool clearCoeffsC2C3 = false, bool useDefaultCal = true);
    bool PpmuDacOverlapVerify();
  };

}//end DCV namespace
