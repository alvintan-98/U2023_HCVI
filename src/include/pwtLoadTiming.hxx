//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Peter Reiter
// Module: pwtLoadTiming.hxx
// Created: Sep 22, 2004
// Description:
//
#ifndef DIAGLOADTIMING_HXX
#define DIAGLOADTIMING_HXX
#include "evc_Pgid.hxx"
#include <timecal_Defs.hxx>
//
// A class for loading timing waveforms
class pwtLoadTiming {
   private:
      double pin_LSB;
      double per_LSB;
      bool calibrated;

   public:
      //
      // Constructor
      pwtLoadTiming(bool calibrated_arg = TRUE) : calibrated(calibrated_arg), pin_LSB(TR_NO_FLOAT), per_LSB(TR_NO_FLOAT) {};
      //
      // Convert floats to uncalibrated ints
      int32 floatToInt_pin (double inFloat);   // Conversion for marker values
      int32 floatToInt_per (double inFloat);   // Conversion for period values
      void  initLSBs();                        // initialize pin_LSB and per_LSB
      //
      // Set / Get flag for loading timing with calibrated values
      void setCalibrated ( bool calibrated_arg ) { calibrated = calibrated_arg; };
      bool getCalibrated () { return calibrated; };
      //
      // VX6 API for loading timesets
      void timeset( evc_Pgid pin_group, int32 ts_num,
                    double d1_in, int32 d1_event,
                    double d2_in, int32 d2_event,
                    double d3_in, int32 d3_event,
                    double d4_in, int32 d4_event,
                    double r1_in, int32 r1_event,
                    double r2_in, int32 r2_event,
                    double r3_in, int32 r3_event,
                    double r4_in, int32 r4_event);
      //
      // API for loading a period
      void period( int32 ts_num, double period );
};
#endif

