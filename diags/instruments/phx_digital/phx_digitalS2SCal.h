#pragma once
//*************************************************************************************
//*                                                           
//*          Confidential and Proprietary.  Copyright 2012 by LTXC,
//*                         Milpitas, California.                 
//*  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States.
//*                         All Rights Reserved.                                 
//*                                                                              
//*    LTXC reserves all rights, title and interest with respect to copying,      
//*    modification or the distribution of such software programs and associated 
//*    documentation.                                                            
//*                                                                              
//*************************************************************************************
//*
//* Module:  
//*
//* Purpose:
//*
//* History:
//*          12/21/2012  -Adel-  Created.
//*
//* NOTES:
//*
//*************************************************************************************

#include "dev/DcvTaskBase.h"
#include "PinSupport.h"

namespace LTXC {
 namespace Core {
    class EventFolder;
  }

namespace DCVAPI {
  typedef std::map <int, utl_IPinML> SlotIPinMLMap;

class phx_digitalS2SCal : public LTXC::DCVAPI::DcvTaskBase
{
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML &) {};
protected:
  unsigned int debugPrint();
  bool isSlotCalLoadboard(LTXC::DCVAPI::SlotIPinMLMap& slotPinGrpBy1Map, int thisCage, unsigned int & MS_SDU_Slot);
  bool doS2SPerCage(const utl_IPinML& iPins, int thisCage, int refSlot);
  double locateEdge(const UTL::PinML& pinsPerCage_Ml, const UTL::PinML& pinsPerSlot_Ml, int thisSlot, unsigned int MS_SDU_Slot, float startPt, float stopPt, unsigned int width, float vernierLsb, int testId, bool &status);
  void setupEventRouting(const utl_IPinML& iPins);
  void unregisterEventFolder();
  void setChar();
  bool getRefSlot(const utl_IPinML& ThisCagePinMl,int & slotRef);
  bool getSlotForHwType(const utl_IPinML& ThisCagePinMl,int& slotRef, int hwType);
  void trigger (unsigned int uiTrigNo);
  void registerEventFolder ();
  void startPat(const UTL::PinML & Pins);
  void stopPat(const UTL::PinML  & Pins);
  void getLimitsBasedOnHWType(const utl_IPinML RefSlotIPinMl, const utl_IPinML CurSlotIPinMl ,  double &loLimit, double &hiLimit, double &FbLength, int &testId );
  bool m_simulationMode;
  bool m_isCalMode;
	double m_baseUI;
	int    m_numUI;
	double m_fbLength_MP1;
	double m_fbLength_GX1;
	double m_fbLength_D96;
  double m_slotLoLimitD96;
  bool m_debugEnable;
  unsigned int m_debugBits;
  double m_slotHiLimitD96;
  double m_slotLoLimitMP1;
  double m_slotHiLimitMP1;
  double m_slotLoLimitMP1D96;
  double m_slotHiLimitMP1D96;
  double m_slotLoLimitGX1;
  double m_slotHiLimitGX1;
  double m_slotLoLimitMP1GX1;
  double m_slotHiLimitMP1GX1;
  double m_slotLoLimitGX1D96;
  double m_slotHiLimitGX1D96;
  double m_slotLoLimitDeltaMin; // the limits are used to dlog the worst offset slots deltas
  double m_slotHiLimitDeltaMax; // the limits are used to dlog the worst offset slots deltas
  Core::EventFolder const *eventFolder;

};

class phx_digitalS2SStartupDelay : public phx_digitalS2SCal
{
public:
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML &) {};
protected:
  double locateEdge(const UTL::PinML& pinsPerCage_Ml, const UTL::PinML& pinsPerSlot_Ml, int thisSlot, unsigned int MS_SDU_Slot, float startPt, float stopPt, unsigned int width, float vernierLsb, int testId, bool &status);
  bool doS2SPerCage(const utl_IPinML& iPins, int thisCage, int refSlot);
private:
};

}; // end namespace DCVAPI
}; // end namespace LTXC
