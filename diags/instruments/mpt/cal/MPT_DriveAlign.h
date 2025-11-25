//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2012 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Michael P. Bruno
// Module: MPT_DriveAlign.h
// Created: November 13, 2012
// Description:
//             Class defintion for MPT instrument drive signal alignment.
//
// History:
//            2012/11/13  -mpb- Created.
///           2013/12/11  -Adel- Refactored.
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "MPT_TCalBase.h"

class MPT_DriveAlign : public MPT_TCalBase
{
public:
  MPT_DriveAlign();
  virtual ~MPT_DriveAlign() ;
  
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML&) ;
  
private:
  double _charNoVal;
  double _vcomStart, _vcomStop, _vcomInc;
  double _vswingStart, _vswingStop, _vswingInc;
  signed int _trefSetting, _trefSetting5nS;
  unsigned int _cmpLvlLoSearch, _cmpLvlHiSearch;
  unsigned int _strtDlyLoSearch, _strtDlyHiSearch;
  unsigned int _port2PortLoSearch, _port2PortHiSearch;
  unsigned int _pin2PinLoSearch, _pin2PinHiSearch;
  unsigned int _EnFDLoSearch, _EnFDHiSearch;
  unsigned int _FEALoSearch, _FEAHiSearch;
  unsigned int _linearSearchRange;
  unsigned int _TCalTermCount;
  unsigned int _startUpDly;
  bool _skipEnable;
  double _compRef1p5[14];

  // limits
  unsigned int _port2PortMin, _port2PortMax;
  unsigned int _port2PortDeltaMin, _port2PortDeltaMax;
  unsigned int _pin2PinMin, _pin2PinMax;
  unsigned int _pin2PinDeltaMin, _pin2PinDeltaMax;
  unsigned int _EnFDMin, _EnFDMax;
  unsigned int _FEAMin, _FEAMax;
  unsigned int _FdFeaMin, _FdFeaMax;
  unsigned int _FEADeltaMin, _FEADeltaMax;
 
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
  void setCalibratedCompLevel(PinML& iPin, int port, double requestedVal);
  LTXC::DCVAPI::DiagStatus calCompDac(utl_IPinML& iPins, int testId);

  LTXC::DCVAPI::DiagStatus findStartUpDly(utl_IPinML& iPins, int testId);

  LTXC::DCVAPI::DiagStatus doCalPin2Pin(utl_IPinML& iPins, int testId, CalPerPin calPerPin[], CalPerPort calPerPort[], bool isUsingPort2Port, bool isFea=false);
  LTXC::DCVAPI::DiagStatus calPin2Pin(utl_IPinML& iPins, int testId);

  LTXC::DCVAPI::DiagStatus vrfPin2PinDrive(utl_IPinML& iPins, int testId);
  LTXC::DCVAPI::DiagStatus vrfPin2PinEnable(utl_IPinML& iPins, int testId);

  bool doPinEnable(utl_IPinML& iPins, CalPerPin calPerPin[], std::string testName, int lowEnd, int highEnd, int testId);
  LTXC::DCVAPI::DiagStatus calEnable(utl_IPinML& iPins, int testId);

  void initTest(const utl_IPinML& iPins);
  int locateEdge(int slot,  int port, int chan, LTXC::Core::Register & reg, LTXC::Core::HWContext & hwc,
                 int lowEnd, int highEnd, int RegAddr, int RegValOffset, int RegVal_we, bool &status, int testId, int simArr[], bool isDirectionHi);
  int locateCompLevelEdge(utl_IPinML& iPins, int slot,  int port, int chan, LTXC::Core::HWContext & hwc,
                          int lowEnd, int highEnd, bool &status, int testId, int simArr[], bool isDirectionHi);

  void adjustAllTxBitShifts(utl_IPinML& iPins, double minDly, bool adjMinDly = false);

  void tweakTxBitShift(utl_IPinMLIter &pinIter, int& tXBitShift, int testId);

};
