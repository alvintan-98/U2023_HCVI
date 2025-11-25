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
// Module: MPT_TimingChar.h
// Created: Feb 11, 2014
// Description:
//             Class defintion for MPT instrument characterization.
//
// History:
///           2014/02/11  -Adel- Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "cal/MPT_TCalBase.h"
//#include "instrument_generic/generic/Instrument.h" // LTXC::Core::Resource

class MPT_TimingChar : public MPT_TCalBase
{
public:
  MPT_TimingChar();
  virtual ~MPT_TimingChar() {};
  
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML&) {};
  
private:
  double _charNoVal;
  unsigned int _port2PortLoSearch, _port2PortHiSearch;
  unsigned int _ClkDivOsLoSearch, _ClkDivOsHiSearch;
  unsigned int _T0offsetCm,_RxT0offsetCm,  _TestRx, _TestTx;
  unsigned int _FreqSel;

  // limits
  unsigned int _dloglimtMin, _dloglimtMax;
  int _BitShiftDelta;
  unsigned int _pFailCnt;
  unsigned int _port2PortMin, _port2PortMax, _port2PortStepSize;
  unsigned int _ClkDivOsMin, _ClkDivOsMax, _ClkDivOsStepSize;

  // to hold the caldata
  struct CalPerPort{
    int val;
    bool isPass;
  };

  struct CalPerPin{
    int val;
    bool isPass;
  };

  void getSimVals(int simArr1[], int maxIdx, int chNum);
  LTXC::DCVAPI::DiagStatus findStartUpDly(utl_IPinML& iPins, int testId);
  void initTest(const utl_IPinML& iPins);
  void setupHwForTest(LTXC::Core::Resource &rsrc, bool isTx);

  int locateEdgeLinear(int slot,  int port, int chan, LTXC::Core::Register & reg, LTXC::Core::HWContext & hwc, utl_IPinML iPins,
                       int lowEnd, int highEnd, int RegAddr, int RegValOffset, int RegVal_we, bool &status, int testId, int simArr[], bool isTx);
  int locateEdgeLinearTxRx(int slot,  int port, int chan, LTXC::Core::Register & reg, LTXC::Core::HWContext & hwc,
                           int lowEnd, int highEnd, int RegAddr, int RegValOffset, int RegVal_we, int RegAddr2, bool &status, int testId, int readRxT0_Val, int detectedCountArr[],int MaxLinearSearch,   int simArr[]);
  LTXC::DCVAPI::DiagStatus doport2Port(utl_IPinML& iPins, int testId, CalPerPin calPerPin[], CalPerPort calPerPort[], bool isTx);
  LTXC::DCVAPI::DiagStatus port2Port(utl_IPinML& iPins, int t0OffsetCalVals[], int testId, bool isTx);
  LTXC::DCVAPI::DiagStatus doCheckRx(utl_IPinML& iPins, int testId, CalPerPin calPerPin[], CalPerPort calPerPort[], int t0OffsetCalVals[], int Txt0OffsetCalVals[], bool isTx);
  LTXC::DCVAPI::DiagStatus checkRx(utl_IPinML& iPins, int t0OffsetCalVals[], int testId, bool isTx);

};
