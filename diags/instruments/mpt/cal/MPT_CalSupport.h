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
// Module:  MptPpmuCalSupport.h
//
// Purpose: support functions for MPT ppmu cal
//
// History:
//          20130111 -nbg-  Created.
//
//////////////////////////////////////////////////////////////////////////

#include <vector>

class utl_IPinML; 

namespace DCV { 
   const int MPT_MAX_DAC = 3; //F0,F1,F2

   class PinInfoStatusData;
   class PinInfoStatusDataMix;

   enum MPT_CalSelect
   {
      MPT_PpmuMV_Cal,
      MPT_PpmuFV_Cal,
      MPT_PpmuMI_Cal,
      MPT_PpmuFI_Cal, 
      MPT_PpmuCV_Cal,
      MPT_ClkVern_Cal,
      MPT_BitCellTxVern0_533MHz_Cal,
      MPT_BitCellTxVern0_640MHz_Cal,
      MPT_BitCellTxVern0_800MHz_Cal,
      MPT_BitCellTxVern0_1066MHz_Cal,
      MPT_BitCellRxVern0_533MHz_Cal,
      MPT_BitCellRxVern0_640MHz_Cal,
      MPT_BitCellRxVern0_800MHz_Cal,
      MPT_BitCellRxVern0_1066MHz_Cal,
      MPT_BitCellTxPhaserMod_533MHz_Cal,
      MPT_BitCellTxPhaserMod_640MHz_Cal,
      MPT_BitCellTxPhaserMod_800MHz_Cal,
      MPT_BitCellTxPhaserMod_1066MHz_Cal,
      MPT_BitCellRxPhaserMod_533MHz_Cal,
      MPT_BitCellRxPhaserMod_640MHz_Cal,
      MPT_BitCellRxPhaserMod_800MHz_Cal,
      MPT_BitCellRxPhaserMod_1066MHz_Cal,
      MPT_DrivePinDeskew_Cal,
      MPT_DrivePortDeskew_Cal,
      MPT_EnablePinDeskew_Cal,
      MPT_ComparePinDeskew_Cal,
      MPT_ComparePortDeskew_Cal,
      MPT_LevelsVIH_Cal,
      MPT_LevelsVIL_Cal,
      MPT_LevelsVTT_Cal,
      MPT_LevelsANIN_Cal,
      MPT_LevelsCV_Cal,
      MPT_Comparator_Cal,
      MPT_ADCTransfer_Cal,
      MPT_Resistor_Cal,
      MPT_OutImp_Cal,
      MPT_DAC_Cal,
      MPT_ClockDivider_Cal,
      MPT_VernierSpan_Cal,
      MPT_Pipeline_533MHz_Cal,
      MPT_Pipeline_640MHz_Cal,
      MPT_Pipeline_800MHz_Cal,
      MPT_Pipeline_1066MHz_Cal,
      MPT_DriveCreep_Cal,
   };

   void MptInitCalfactors(utl_IPinML iPins, MPT_CalSelect cal_select, int iRange, int select);
   void MptInitCalfactors(utl_IPinML iPins, MPT_CalSelect cal_select, int iRange);
   void MptInitCalfactors(utl_IPinML iPins, MPT_CalSelect cal_select);

   class MptCalfactorBase
   {
   public:
      std::vector<PinInfoStatusData> pinInfoStatusData1D;//holds all pin data
      std::vector<bool> slotFlag;
     
      MptCalfactorBase();      
      virtual void MptInitCal(utl_IPinML iPins) = 0;
      virtual bool MptCalcAndStoreCal(bool clearCoeffs_C2_C3 = false) = 0;
   };

   class MptCalfactorBaseMix
   {
   public:
      std::vector<PinInfoStatusDataMix> pinInfoStatusData1D;//holds all pin data
      std::vector<bool> slotFlag;
     
      MptCalfactorBaseMix();      
      virtual void MptInitCal(utl_IPinML iPins) = 0;
      virtual bool MptCalcAndStoreCal(bool clearCoeffs_C2_C3 = false) = 0;
   };


//----------------------------------------------------

   class MptPpmuMVCalfactors : public MptCalfactorBase{
   public:
      void MptInitCal(utl_IPinML iPins);
      bool MptCalcAndStoreCal(bool clearCoeffs_C2_C3 = false);

   };

   class MptPpmuFVCalfactors : public MptCalfactorBase{
   public:
      void MptInitCal(utl_IPinML iPins);
      bool MptCalcAndStoreCal(bool clearCoeffs_C2_C3 = false);
   };   

   class MptPpmuMICalfactors : public MptCalfactorBase{
   public:
      int range;

      MptPpmuMICalfactors(int irange);
      void MptInitCal(utl_IPinML iPins);
      bool MptCalcAndStoreCal(bool clearCoeffs_C2_C3 = false);
      void SetRange(int irange);
   };   

class MptPpmuFICalfactors : public MptCalfactorBase{
   public:
      int range, isrcIsnkSelect;

      MptPpmuFICalfactors(int irange, int IsrcIsnkSelect);
      void MptInitCal(utl_IPinML iPins);
      bool MptCalcAndStoreCal(bool clearCoeffs_C2_C3 = false);
      void SetRange(int irange);
      void SetIsrcIsnkSelect(int select);
   };   

class MptPpmuCVCalfactors : public MptCalfactorBase{
   public:
      int region;

      MptPpmuCVCalfactors(int cvRegion);
      void MptInitCal(utl_IPinML iPins);
      bool MptCalcAndStoreCal(bool clearCoeffs_C2_C3 = false);
      void SetRegion(int cvRegion);
   };   

class MptPpmuCICalfactors : public MptCalfactorBase{
   public:
      int range;

      MptPpmuCICalfactors(int irange);
      void MptInitCal(utl_IPinML iPins);
      bool MptCalcAndStoreCal(bool clearCoeffs_C2_C3 = false);
      void SetRange(int irange);
   };

class MptDacCalfactors : public MptCalfactorBaseMix{
   public:
      void MptInitCal(utl_IPinML iPins);
      bool MptCalcAndStoreCal(bool clearCoeffs_C2_C3 = false);
      bool MptDacOverlapVerify();
   };

class MptBandGapCalfactors : public MptCalfactorBaseMix{
   public:
      void MptInitCal(utl_IPinML iPins);
      bool MptCalcAndStoreCal(bool clearCoeffs_C2_C3 = false);
   };

bool CalculateBandgapTempAdj(PinInfoStatusDataMix &it, double &tcAdjVal);


class MptLevelsVIHCalfactors : public MptCalfactorBase{
   public:
      void MptInitCal(utl_IPinML iPins);
      bool MptCalcAndStoreCal(bool clearCoeffs_C2_C3 = false);
   };   

class MptLevelsVILCalfactors : public MptCalfactorBase{
   public:
      void MptInitCal(utl_IPinML iPins);
      bool MptCalcAndStoreCal(bool clearCoeffs_C2_C3 = false);
   };
class MptLevelsVTTCalfactors : public MptCalfactorBase{
   public:
      void MptInitCal(utl_IPinML iPins);
      bool MptCalcAndStoreCal(bool clearCoeffs_C2_C3 = false);
   };
class MptLevelsANINCalfactors : public MptCalfactorBase{
   public:
      void MptInitCal(utl_IPinML iPins);
      bool MptCalcAndStoreCal(bool clearCoeffs_C2_C3 = false);
   };
class MptLevelsCVCalfactors : public MptCalfactorBase{
   public:
      void MptInitCal(utl_IPinML iPins);
      bool MptCalcAndStoreCal(bool clearCoeffs_C2_C3 = false);
   };
class MptADCTransferCalfactors : public MptCalfactorBase{
   public:
      int range;
      MptADCTransferCalfactors(int irange);
      void MptInitCal(utl_IPinML iPins);
      bool MptCalcAndStoreCal(bool clearCoeffs_C2_C3 = false);
      void SetRange(int adcRange);
   };
class MptResistorCalfactors : public MptCalfactorBase{
   public:
      void MptInitCal(utl_IPinML iPins);
      bool MptCalcAndStoreCal(bool clearCoeffs_C2_C3 = false);
   };
class MptImpedanceCalfactors : public MptCalfactorBaseMix{
   public:
      void MptInitCal(utl_IPinML iPins);
      bool MptCalcAndStoreCal(bool clearCoeffs_C2_C3 = false);
   };

}//end DCV namespace
