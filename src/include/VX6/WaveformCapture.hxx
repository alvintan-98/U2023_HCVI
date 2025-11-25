//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: Harrison Chu
// Module: WaveFormCapture.hxx
// Created: Jun 05, 2005
// Description:
//

#ifndef WAVEFORMCAPTURE_HXX
#define WAVEFORMCAPTURE_HXX

#include "vx6DiagTestObjectBase.hxx"
// Create a PWT Low Speed Object and run it.

void runWaveformCapture(Vx6DiagContext& pwtctx);

// PWT High Speed Class

class WaveformCapture : public Vx6DiagTestObjectBase
{
public:

  DiagLoaders            load;
  DiagNormalRun          execPatt;
  int                    WFlogSkip[PINS_PER_TPA +1];

  WaveformCapture(Vx6DiagContext& pwtctx);
 ~WaveformCapture();

  virtual void ExecuteTest( void ) {};
  void Execute();

  void preExecute();
  void postExecute();
  void setupMode(dcv_ExecMode mode);
  void resetMode();
  int  loadFile(const char* PatFile, const char* TmgFile);
  void calibration(const char* PatFile, const char* TmgFile, int* WFlogSkip);
  void checkWFClock();
  };

#endif


