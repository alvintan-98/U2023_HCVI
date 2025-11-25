//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2014 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Adel Sawaya
// Module: MPT_ClockDividerCal.h
// Created: Mar 19, 2014
// Description:
//             Class defintion for MPT instrument Clock Divider Cal.
//
// History:
///           2014/3/19  -Adel- Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "MPT_TCalBase.h"

class MPT_ClockDividerCal : public MPT_TCalBase
{
public:
  MPT_ClockDividerCal();
  virtual ~MPT_ClockDividerCal() ;
  
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML&) ;
  
private:
  double _charNoVal;
  unsigned int  _trefCombinedLoSearch,_trefCombinedHiSearch;
  unsigned int  _clkDivLoSearch,_clkDivHiSearch;
  unsigned int _linearSearchRange;
  unsigned int _TCalTermCount;
  unsigned int _startUpDlyOffset;

  // limits
  unsigned int _clkDivMin,_clkDivMax;
  unsigned int _clkDivDeltaMin ,_clkDivDeltaMax ;

  unsigned int _trefMin,_trefMax;
  unsigned int _tref5psMin,_tref5psMax;
  unsigned int _trefCombinedDeltaMin,_trefCombinedDeltaMax;

  // to hold the Tref 5ns and 5pS delays
  struct TRefCalPerPort{
    int val5nS;
    int val;
   bool isPass;
  };

  // to hold the caldata
  struct CalPerPort{
    int val;
    bool isPass;
  };

  struct CalPerPin{
    int val;
    bool isPass;
  };

  void getSimVals(int simArr1[], int maxIdx, int chNum, bool isDirectionHi);
  LTXC::DCVAPI::DiagStatus findTref(utl_IPinML& iPins, int testId, TRefCalPerPort tRefCalPerPort[]);
  LTXC::DCVAPI::DiagStatus calClockDiv(utl_IPinML& iPins, int testId, TRefCalPerPort tRefCalPerPort[]);
  LTXC::DCVAPI::DiagStatus setupHalfRate(utl_IPinML& iPins, int slot);
  LTXC::DCVAPI::DiagStatus setupFullRate(utl_IPinML& iPins, int slot);
  void initTest(const utl_IPinML& iPins);
  int locateEdge(int slot,  int port, int chan, LTXC::Core::Register & reg, LTXC::Core::HWContext & hwc,
                 int lowEnd, int highEnd, int RegAddr, int RegValOffset, int RegVal_we, bool &status, int testId, int simArr[], bool isDirectionHi);
  int locateTref(int slot,  int port, int chan, LTXC::Core::Register & reg, LTXC::Core::HWContext & hwc,
                 int lowEnd, int highEnd,  bool &status, int testId, int simArr[]);

  int charTref(int slot,  int port, int chan, LTXC::Core::Register & reg, LTXC::Core::HWContext & hwc,
                 int lowEnd, int highEnd,  bool &status, int testId, int simArr[]);

};
