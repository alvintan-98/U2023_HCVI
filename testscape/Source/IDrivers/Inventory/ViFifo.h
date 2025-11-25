//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// HCOVI board status and calibration information.
//---------------------------------------------------------------------------

#ifndef ViFifo_H
#define ViFifo_H

#define SAMPLE_PERIOD_RESOLUTION    0.00000012      // 120 nSec
#define SAMPLE_PERIOD_MINIMUM       SAMPLE_PERIOD_RESOLUTION * 42       // 5.04 uSec
#define SAMPLE_PERIOD_MAXIMUM       SAMPLE_PERIOD_RESOLUTION * 65535    // 7.8642 mSec
#define VI_READ_TIMEOUT_TIME        45.0            // Sec
#define VI_READ_TIME_WARNING        5.0             // Sec
#define VI_READ_TIMEOUT_TIME_INC    0.000003        // 3.0 uSec, based on STEPBUS 2 speed
#define OVI_MAX_SAMPLES             4096

#endif
