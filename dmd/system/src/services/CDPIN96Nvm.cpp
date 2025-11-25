//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CDPIN96Nvm.cpp $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// SW_VERSION: 1.0
// 
// Date:	
// Author:  Emil Goranov 
//
// Description: This file describe calibration data for DPIN96 board
//             
//
// 04/09/04 EG: Created (ported from CDPIN128Nvm.cpp).
// 04/09/04 EG: Added Pipeline Cal stuff
//

#include <string>
#include <time.h>
#include <sstream>                      // ostream
#include <iomanip>                      // stream manipulators
#include <fstream>                      // ofstream, ifsream
#include <iostream>                     // stream classes
#include <iosfwd>                       // stream classes
#include <algorithm>

#include <unistd.h>                     // gethostname()
#include <sys/stat.h>                   // mkdir()
#include <sys/types.h>                  // mkdir()
#include <errno.h>                      // mkdir()
#include <cmath>

#include "DPIN96FixtureCalLoader.h"
#include "TgEdgeNameToEnumMap.h"
#include "PhxUtils.h"          // Phoenix adapter card registers
#include "cap/area/CapArea.h"
#include "cosmlib/file/DirectoryTree.h"
#include "testerbus/manager/TesterBusIf.h"

#define GAIN_OFFSET_DAC_DSP_MESSAGE     0

using namespace std;
using namespace csc;
using namespace pate;
using namespace CSC::DMD;

namespace {
  char g_SIGNATURE[] = "DMD";
  std::string const calFilePrefix("CalSetDPIN96");
  std::string calDir;

  std::string const &getCalDir() {
    if (calDir.empty()) {
      LTXC::Cosmos::CapArea::rootArea("")->getS("TesterBus.CalDir", calDir);
      if (calDir.empty()) calDir = "/tmp/";
      else if (calDir[calDir.size() - 1] != '/') calDir += '/';
    }
    return calDir;
  }

// "Binary search" definitions
csc::UINT32   BS_CMP_READ_SAMPLES = 81;
double        BS_PDF_LO           = 0.5 - 1.0/BS_CMP_READ_SAMPLES;
double        BS_PDF_HI           = 0.5 + 1.0/BS_CMP_READ_SAMPLES;
}

const char *IRNames[] = { "IR0", "IR1", "IR2", "IR3", "IR4", "IR5", "IR6", "IR7" };
const char *CalItemName[] = {
    "VIH", "VIL", "VTT", "VOH", "VOL", "VOHP", "VOLP", "FV", "FI", "CLH", "CLL",
    "MV", "FV16", "FI0", "FI1", "FI2", "FI3", "FI4", "FI5", "FI6", "FI7", "MI0",
    "MI1", "MI2", "MI3", "MI4", "MI5", "MI6", "MI7",
    // Here are names for Measure Current via PMU comparators.
    "CMI0", "CMI1", "CMI2", "CMI3", "CMI4", "CMI5", "CMI6", "CMI7",
    "ADC", "DAC", "PIPE" };
const char *ExecStateNames[] = {"EXEC_STATE_RUNNING    ", "EXEC_STATE_COMPLETED  ",
                          "EXEC_STATE_INTERRUPTED", "EXEC_STATE_RESUMED    ",
                          "EXEC_STATE_UNKNOWN    " };

//-------------------------------------------------------------------
T_CLK10_CLK2P5 CSCSDPIN96Nvm::F_CLK10_CLK2P5_Default = {0x260, 1, 1, 0/*false*/};

TCorValUint16 DEFAULT_GAIN_UINT16   = { 0x7FFF/*gain=1.0*/, 0, 0, 0, 0, 0, 0 };
TCorValUint16 DEFAULT_OFFSET_UINT16 = { 0x7FFF/*offset=0*/, 0, 0, 0, 0, 0, 0 };
TCorValUint16 DEFAULT_PIPE_UINT16 = { 0x260/*pipecal*/, 0, 0, 0, 0, 0, 0 };
TCorValDouble DEFAULT_GAIN_DOUBLE   = { 1.0/*gain*/, 0, 0, 0, 0, 0, 0 };
TCorValDouble DEFAULT_OFFSET_DOUBLE = { 0.0/*offset*/, 0, 0, 0, 0, 0, 0 };
TCorValDouble DEFAULT_CMRR_DOUBLE   = { 0.0/*cmrr_gain*/, 0, 0, 0, 0, 0, 0 };
TRunPassCnt   DEFAULT_RUN_PASS_CNT  = { {0, 0}, {0, 0}, {0, 0} };
TCalSummaryUINT16_ DEFAULT_GAIN_SUM = { DEFAULT_RUN_PASS_CNT, 0, 0, 0 };
TCalSummaryUINT16_ DEFAULT_OFFSET_SUM={ DEFAULT_RUN_PASS_CNT, 0, 0, 0 };
TCalSummaryDouble_ DEFAULT_GAIN_SUM_DOUBLE = { DEFAULT_RUN_PASS_CNT, 0.0, 0.0, 0.0 };
TCalSummaryDouble_ DEFAULT_OFFSET_SUM_DOUBLE={ DEFAULT_RUN_PASS_CNT, 0.0, 0.0, 0.0 };
TCalSummaryUINT16  venus1_LevelSummary[pate::NUM_LEVEL] = {
    /* gain, offset, errors_min, errors_avg, errors_max, limit_min, limit_max */
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, -20e-3, 20e-3}, // VIH
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, -20e-3, 20e-3}, // VIL
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, -20e-3, 20e-3}, // VTT
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, -70e-3, 70e-3}, // VOH
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, -70e-3, 70e-3}, // VOL
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, -70e-3, 70e-3}, // VOHP
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, -70e-3, 70e-3}, // VOLP
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, -20e-3, 20e-3}, // FV
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, -500e-6, 500e-6}, // FI
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, -100e-3, 100e-3}, // CLH
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, -100e-3, 100e-3}  // CLL
};
TCalSummaryUINT16  venus2_LevelSummary[pate::NUM_LEVEL] = {
    /* gain, offset, errors_min, errors_avg, errors_max, limit_min, limit_max */
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, -20e-3, 20e-3}, // VIH
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, -20e-3, 20e-3}, // VIL
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, -20e-3, 20e-3}, // VTT
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, -30e-3, 30e-3}, // VOH KRB 7/19/11, 10/3/11
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, -30e-3, 30e-3}, // VOL
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, -30e-3, 30e-3}, // VOHP
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, -30e-3, 30e-3}, // VOLP
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, -20e-3, 20e-3}, // FV
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, -500e-6, 500e-6}, // FI
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, -150e-3, 150e-3}, // CLH
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, -100e-3, 100e-3}  // CLL
};
TCalSummaryUINT16  venus1_LevelFV16SummaryAll = 
    /* gain, offset, errors_min, errors_avg, errors_max, limit_min, limit_max */
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, -30e-3, 30e-3}; // FV16
TCalSummaryUINT16  venus2_LevelFV16SummaryAll = 
    /* gain, offset, errors_min, errors_avg, errors_max, limit_min, limit_max */
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, -30e-3, 30e-3}; // FV16
const double VENUS1_FI_ACC = 0.04; // +/-4.0% accuracy
TNewCalSummaryUINT16  venus1_FI_Summary[pate::NUM_IR] = {
// gain, offset, ofs_min, ofs_avg, ofs_max, err_min, err_avg, err_max,
// ofs_limit_min, ofs_limit_max, err_limit_min, err_limit_max 
// offset limits are stated in volts, error limits are stated as % of reading.
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, 0, 0, 0,  -20.0E-09,   20.0E-09, 0.985,  1.015 }, // FI0
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, 0, 0, 0,  -80.0E-09,   80.0E-09, 0.985,  1.015 }, // FI1
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, 0, 0, 0, -320.0E-09,  320.0E-09, 0.985,  1.015 }, // FI2
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, 0, 0, 0,  -1.25E-06,   1.25E-06, 0.985,  1.015 }, // FI3
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, 0, 0, 0,   -5.0E-06,    5.0E-06, 0.985,  1.015 }, // FI4
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, 0, 0, 0,  -20.0E-06,   20.0E-06, 0.985,  1.015 }, // FI5
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, 0, 0, 0,  -80.0E-06,   80.0E-06, 0.985,  1.015 }, // FI6
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, 0, 0, 0, -320.0E-06,  320.0E-06, 0.985,  1.015 }  // FI7
};
const double VENUS2_FI_ACC = 0.04; // +/-4.0% accuracy
TNewCalSummaryUINT16  venus2_FI_Summary[pate::NUM_IR] = {
// gain, offset, ofs_min, ofs_avg, ofs_max, err_min, err_avg, err_max,
// ofs_limit_min, ofs_limit_max, gain_limit_min, gain_limit_max, 
// offset limits are stated in volts, error limits are stated as % of reading.
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, 0, 0, 0,  -20.0E-09,   20.0E-09, 0.985,  1.015 }, // FI0
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, 0, 0, 0,  -80.0E-09,   80.0E-09, 0.985,  1.015 }, // FI1
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, 0, 0, 0, -320.0E-09,  320.0E-09, 0.985,  1.015 }, // FI2
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, 0, 0, 0,  -1.25E-06,   1.25E-06, 0.985,  1.015 }, // FI3
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, 0, 0, 0,   -5.0E-06,    5.0E-06, 0.985,  1.015 }, // FI4
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, 0, 0, 0,  -20.0E-06,   20.0E-06, 0.985,  1.015 }, // FI5
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, 0, 0, 0,  -80.0E-06,   80.0E-06, 0.985,  1.015 }, // FI6
    { DEFAULT_GAIN_SUM, DEFAULT_OFFSET_SUM, 0, 0, 0, 0, 0, 0, -320.0E-06,  320.0E-06, 0.985,  1.015 }  // FI7
};
const double VENUS1_MI_ACC = 0.04; // +/-4.0% accuracy
TNewCalSummaryFloat  venus1_MI_Summary[pate::NUM_IR] = {
// gain, offset, ofs_min, ofs_avg, ofs_max, err_min, err_avg, err_max,
// ofs_limit_min, ofs_limit_max, err_limit_min, err_limit_max, 
// offset limits are stated in volts, error limits are stated as % of reading.
    { DEFAULT_GAIN_SUM_DOUBLE, DEFAULT_OFFSET_SUM_DOUBLE, 0, 0, 0, 0, 0, 0,  -25.0E-09,   25.0E-09, 0.975,  1.025 }, // MI0
    { DEFAULT_GAIN_SUM_DOUBLE, DEFAULT_OFFSET_SUM_DOUBLE, 0, 0, 0, 0, 0, 0,  -80.0E-09,   80.0E-09, 0.975,  1.025 }, // MI1
    { DEFAULT_GAIN_SUM_DOUBLE, DEFAULT_OFFSET_SUM_DOUBLE, 0, 0, 0, 0, 0, 0, -320.0E-09,  320.0E-09, 0.975,  1.025 }, // MI2
    { DEFAULT_GAIN_SUM_DOUBLE, DEFAULT_OFFSET_SUM_DOUBLE, 0, 0, 0, 0, 0, 0,  -1.25E-06,   1.25E-06, 0.975,  1.025 }, // MI3
    { DEFAULT_GAIN_SUM_DOUBLE, DEFAULT_OFFSET_SUM_DOUBLE, 0, 0, 0, 0, 0, 0,   -5.0E-06,    5.0E-06, 0.975,  1.025 }, // MI4
    { DEFAULT_GAIN_SUM_DOUBLE, DEFAULT_OFFSET_SUM_DOUBLE, 0, 0, 0, 0, 0, 0,  -20.0E-06,   20.0E-06, 0.975,  1.025 }, // MI5
    { DEFAULT_GAIN_SUM_DOUBLE, DEFAULT_OFFSET_SUM_DOUBLE, 0, 0, 0, 0, 0, 0,  -80.0E-06,   80.0E-06, 0.975,  1.025 }, // MI6
    { DEFAULT_GAIN_SUM_DOUBLE, DEFAULT_OFFSET_SUM_DOUBLE, 0, 0, 0, 0, 0, 0, -320.0E-06,  320.0E-06, 0.975,  1.025 }  // MI7
};
const double VENUS2_MI_ACC = 0.04; // +/-4.0% accuracy
TNewCalSummaryFloat  venus2_MI_Summary[pate::NUM_IR] = {
// gain, offset, ofs_min, ofs_avg, ofs_max, err_min, err_avg, err_max,
// ofs_limit_min, ofs_limit_max, err_limit_min, err_limit_max, 
// offset limits are stated in volts, error limits are stated as % of reading.
//limits for M10 changed from +/-25nA to +/-80nA to reduce MTBF -mk
    { DEFAULT_GAIN_SUM_DOUBLE, DEFAULT_OFFSET_SUM_DOUBLE, 0, 0, 0, 0, 0, 0,  -80.0E-09,   80.0E-09, 0.985,  1.015 }, // MI0
    { DEFAULT_GAIN_SUM_DOUBLE, DEFAULT_OFFSET_SUM_DOUBLE, 0, 0, 0, 0, 0, 0,  -80.0E-09,   80.0E-09, 0.985,  1.015 }, // MI1
    { DEFAULT_GAIN_SUM_DOUBLE, DEFAULT_OFFSET_SUM_DOUBLE, 0, 0, 0, 0, 0, 0, -320.0E-09,  320.0E-09, 0.985,  1.015 }, // MI2
    { DEFAULT_GAIN_SUM_DOUBLE, DEFAULT_OFFSET_SUM_DOUBLE, 0, 0, 0, 0, 0, 0,  -1.25E-06,   1.25E-06, 0.985,  1.015 }, // MI3
    { DEFAULT_GAIN_SUM_DOUBLE, DEFAULT_OFFSET_SUM_DOUBLE, 0, 0, 0, 0, 0, 0,   -5.0E-06,    5.0E-06, 0.985,  1.015 }, // MI4
    { DEFAULT_GAIN_SUM_DOUBLE, DEFAULT_OFFSET_SUM_DOUBLE, 0, 0, 0, 0, 0, 0,  -20.0E-06,   20.0E-06, 0.985,  1.015 }, // MI5
    { DEFAULT_GAIN_SUM_DOUBLE, DEFAULT_OFFSET_SUM_DOUBLE, 0, 0, 0, 0, 0, 0,  -80.0E-06,   80.0E-06, 0.985,  1.015 }, // MI6
    { DEFAULT_GAIN_SUM_DOUBLE, DEFAULT_OFFSET_SUM_DOUBLE, 0, 0, 0, 0, 0, 0, -320.0E-06,  320.0E-06, 0.985,  1.015 }  // MI7
};

TNewCalSummaryFloat  venus1_Comp_MI_Summary[pate::NUM_IR] = {
// gain, offset, ofs_min, ofs_avg, ofs_max, err_min, err_avg, err_max,
// ofs_limit_min, ofs_limit_max, err_limit_min, err_limit_max, 
// offset limits are stated in volts, error limits are stated as % of reading.
    { DEFAULT_GAIN_SUM_DOUBLE, DEFAULT_OFFSET_SUM_DOUBLE, 0, 0, 0, 0, 0, 0,  -20.0E-09,   20.0E-09, 0.94,  1.06 }, // FI0
    { DEFAULT_GAIN_SUM_DOUBLE, DEFAULT_OFFSET_SUM_DOUBLE, 0, 0, 0, 0, 0, 0,  -80.0E-09,   80.0E-09, 0.94,  1.06 }, // FI1
    { DEFAULT_GAIN_SUM_DOUBLE, DEFAULT_OFFSET_SUM_DOUBLE, 0, 0, 0, 0, 0, 0, -320.0E-09,  320.0E-09, 0.94,  1.06 }, // FI2
    { DEFAULT_GAIN_SUM_DOUBLE, DEFAULT_OFFSET_SUM_DOUBLE, 0, 0, 0, 0, 0, 0,  -1.25E-06,   1.25E-06, 0.94,  1.06 }, // FI3
    { DEFAULT_GAIN_SUM_DOUBLE, DEFAULT_OFFSET_SUM_DOUBLE, 0, 0, 0, 0, 0, 0,   -5.0E-06,    5.0E-06, 0.94,  1.06 }, // FI4
    { DEFAULT_GAIN_SUM_DOUBLE, DEFAULT_OFFSET_SUM_DOUBLE, 0, 0, 0, 0, 0, 0,  -20.0E-06,   20.0E-06, 0.94,  1.06 }, // FI5
    { DEFAULT_GAIN_SUM_DOUBLE, DEFAULT_OFFSET_SUM_DOUBLE, 0, 0, 0, 0, 0, 0,  -80.0E-06,   80.0E-06, 0.94,  1.06 }, // FI6
    { DEFAULT_GAIN_SUM_DOUBLE, DEFAULT_OFFSET_SUM_DOUBLE, 0, 0, 0, 0, 0, 0, -320.0E-06,  320.0E-06, 0.94,  1.06 }  // FI7
};

//******************************************************************************
//* According to the request from CR100296, The gain range is changed from 2.5% 
//* to 4.0% and offset range is changed from 1.0% to 2.5%.
//******************************************************************************
TNewCalSummaryFloat  venus2_Comp_MI_Summary[pate::NUM_IR] = {
// gain, offset, ofs_min, ofs_avg, ofs_max, err_min, err_avg, err_max,
// ofs_limit_min, ofs_limit_max, err_limit_min, err_limit_max, 
// offset limits are stated in volts, error limits are stated as % of reading.
    { DEFAULT_GAIN_SUM_DOUBLE, DEFAULT_OFFSET_SUM_DOUBLE, 0, 0, 0, 0, 0, 0,  -50.0E-09,   50.0E-09, 0.960,  1.040 }, // FI0
    { DEFAULT_GAIN_SUM_DOUBLE, DEFAULT_OFFSET_SUM_DOUBLE, 0, 0, 0, 0, 0, 0,  -200.0E-09,   200.0E-09, 0.960,  1.040 }, // FI1
    { DEFAULT_GAIN_SUM_DOUBLE, DEFAULT_OFFSET_SUM_DOUBLE, 0, 0, 0, 0, 0, 0, -800.0E-09,  800.0E-09, 0.960,  1.040 }, // FI2
    { DEFAULT_GAIN_SUM_DOUBLE, DEFAULT_OFFSET_SUM_DOUBLE, 0, 0, 0, 0, 0, 0,  -3.125E-06,   3.125E-06, 0.960,  1.040 }, // FI3
    { DEFAULT_GAIN_SUM_DOUBLE, DEFAULT_OFFSET_SUM_DOUBLE, 0, 0, 0, 0, 0, 0,   -12.5E-06,    12.5E-06, 0.960,  1.040 }, // FI4
    { DEFAULT_GAIN_SUM_DOUBLE, DEFAULT_OFFSET_SUM_DOUBLE, 0, 0, 0, 0, 0, 0,  -50.0E-06,   50.0E-06, 0.960,  1.040 }, // FI5
    { DEFAULT_GAIN_SUM_DOUBLE, DEFAULT_OFFSET_SUM_DOUBLE, 0, 0, 0, 0, 0, 0,  -200.0E-06,   200.0E-06, 0.960,  1.040 }, // FI6
    { DEFAULT_GAIN_SUM_DOUBLE, DEFAULT_OFFSET_SUM_DOUBLE, 0, 0, 0, 0, 0, 0, -800.0E-06,  800.0E-06, 0.960,  1.040 }  // FI7
};

TCalSummaryDouble  DEFAULT_ADC_SummaryAll =  // ADC
    // Limits widened per agreement with Ted, 2006-JAN-24.
    { DEFAULT_GAIN_SUM_DOUBLE, DEFAULT_OFFSET_SUM_DOUBLE, 0, 0, 0, -3000e-6, 3000e-6};

// aka Vref
TCalSummaryDouble  DEFAULT_DAC_SummaryAll =  // DAC
    { DEFAULT_GAIN_SUM_DOUBLE, DEFAULT_OFFSET_SUM_DOUBLE, 0, 0, 0, -500e-6, 500e-6};

TCalSummaryUINT16  DEFAULT_Omni_SummaryAll =  // PIPECAL
    { {{{0x260, 0x260}}}, {{{0, 0}}}, 0, 0, 0};  

TCalSummaryDouble  venus1_MV_SummaryAll =  // MV
    { DEFAULT_GAIN_SUM_DOUBLE, DEFAULT_OFFSET_SUM_DOUBLE, 0, 0, 0, -20e-3, 20e-3};
TCalSummaryDouble  venus2_MV_SummaryAll =  // MV
    { DEFAULT_GAIN_SUM_DOUBLE, DEFAULT_OFFSET_SUM_DOUBLE, 0, 0, 0, -20e-3, 20e-3};
    
TNewVerSummaryFloat venus2_IRange_Summary[pate::NUM_IR] = {
    //limit_max = ( ( ( gain_limits.max - 1 ) * IR_range[IR] ) + offset_limits.max )
    //limit_min = ( ( ( gain_limits.min - 1 ) * IR_range[IR] ) + offset_limits.min )
    //where gain_limits and offset_limits are from venus2_FI_Summary,venus2_MI_Summary,venus2_Comp_MI_Summary
    {   -50.0E-09,   50.0E-09, -110.0E-09,  110.0E-09,  -50.0E-09,   50.0E-09 },
    {  -200.0E-09,  200.0E-09, -200.0E-09,  200.0E-09, -200.0E-09,  200.0E-09 },
    {  -800.0E-09,  800.0E-09, -800.0E-09,  800.0E-09, -800.0E-09,  800.0E-09 },
    {   -3.17E-06,   3.17E-06,  -3.17E-06,   3.17E-06,  -3.17E-06,   3.17E-06 },
    {  -12.68E-06,  12.68E-06, -12.68E-06,  12.68E-06, -12.68E-06,  12.68E-06 },
    {   -50.0E-06,   50.0E-06,  -50.0E-06,   50.0E-06,  -50.0E-06,   50.0E-06 },
    {  -200.0E-06,  200.0E-06, -200.0E-06,  200.0E-06, -200.0E-06,  200.0E-06 },
    {  -800.0E-06,  800.0E-06, -800.0E-06,  800.0E-06, -800.0E-06,  800.0E-06 }
};    
    
TErrorsPerCh       DEFAULT_ErrorsPerCh = { { 0 }, { 0 }, 0, 0};


// x - NvmData
#define  NvmDataKeyMacros(x) \
        m_NvmDataKeys[ind].tag=et_##x; \
        m_NvmDataKeys[ind].size=sizeof(x); \
        m_NvmDataKeys[ind].addr=&x;	 \
        ind++;   	    

enum DPIN96AcCalType
{
	None,				//0
	LegacyCommonNode,	//1
	OneTimeFactory		//2
};

std::string DPIN96AcCalTypeDescriptionMap[] = { "", "Old", "New" };
//-------------------------------------------------------------------

bool CSCSDPIN96Nvm::saveToFileMirror( Key *ky, unsigned int ky_sz)
  {
    bool ret=false; 
    char *pTagCalData = new char[m_TagCalDataSize];
    memset(pTagCalData, 0xFF, m_TagCalDataSize);
    SaveToRawMem(pTagCalData, m_TagCalDataSize, ky, ky_sz);
    // don't save the cal file in sim
    if ( CSCTesterMode::getInstance( )->getTesterMode ( ) != csc::keOffline ){
    
#if 0 && defined(DEBUG_MODE)
    cout << "SAVE calValues to file " << m_fileNameMirror << "..." << endl ;
#endif
    
    bool isNewFile(false);
    // check if the file exists.
    if ( access( m_fileNameMirror.c_str(), 0 ) != 0 )
      isNewFile=true;

    ofstream os(m_fileNameMirror.c_str(), ios::out | ios::binary);
    if (!os.is_open()) {
      cerr << "ERROR: Can not open output file " << m_fileNameMirror << endl;
      ret=false;
    }
    else
      {
        setDateTimeNow();
        os.write((const char *)pTagCalData, (const int)m_TagCalDataSize);    
        
        // If we just created the file then Make sure the file permission is set to 777 octal.
        // We don't want to set the permission on a file that was created by another user, it will fail.
        if (isNewFile){
          int stat = chmod(m_fileNameMirror.c_str(), 0777);
          if (stat != 0){
            cerr << "Warning: Can not set permission 0777 on the file " << m_fileNameMirror << endl;
            ret=false;
          }
        }
 
        ret=true;
      }
    }
    else // in sim
      ret=true;

    delete [] pTagCalData;
    return ret;
  }

  //-------------------------------------------------------------------
  bool CSCSDPIN96Nvm::loadFromFileMirror(Key *ky, unsigned int ky_sz)
  {
    unsigned int uiTagCalDataSize;
    char tmp[8];
    
    // Don't read the file in Sim
    if ( CSCTesterMode::getInstance( )->getTesterMode ( ) == csc::keOffline )
        return true;

    ifstream is(m_fileNameMirror.c_str(), ios::in | ios::binary);
    if (!is.is_open()) {
      // Don't issue a message. It is confusing. If the file is not there it will be generated from the eeprom.
      // cerr << "Warning: Can not open input file " << m_fileNameMirror << endl;
      return false;
    }
       
    is.read(tmp, sizeof(tmp)-1);
    tmp[7]=0;
    
    if(!strcmp(tmp,"Version"))
      {
        cout << "File: obsolete DC Cal Data Format" << endl;
        return false;
      }
    else
      {
        is.seekg(sizeof(uiTagCalDataSize));
        
        memcpy(&uiTagCalDataSize, tmp, sizeof(uiTagCalDataSize));
        if(uiTagCalDataSize < 12)
          return false;
        
        char *pTagCalData = new char[uiTagCalDataSize];
        
        memcpy(pTagCalData, tmp, sizeof(uiTagCalDataSize));
        
        is.read(pTagCalData+sizeof(uiTagCalDataSize), uiTagCalDataSize-sizeof(uiTagCalDataSize));
        
        
        LoadFromRawMem(pTagCalData, uiTagCalDataSize, ky, ky_sz, false);
        delete [] pTagCalData;
      }
    
    setLimits();
    return true;
  }

CSCSDPIN96Nvm::CSCSDPIN96Nvm(CSCDPIN96CardImp* dpin, const char * version)
    : CSCDPIN96NvmImage(), m_size(sizeof(CSCDPIN96NvmImage))
{
    initNvmDataKeys();

    m_dpin = dpin;
    m_slot = dpin->getSlot();
    // m_EE_addr = EEPROM_START_ADDR;
    // m_EE_size is only used for write to eeprom, read op uses size previously written to eeprom , that would be actual size of data structures
    m_EE_size = m_TagCalDataSize/2+m_TagCalDataSize%2;
    // m_EE_size += ( NVM_BIG_BLOCK - m_EE_size%NVM_BIG_BLOCK ) ; //nice and even, cnt will match m_EE_size
    Create(version);

    setAcCalTgEdgeNames ( );
}

void CSCSDPIN96Nvm::initNvmDataKeys()
{
    int ind = 0;

    //strcpy(New_Item, "ABC");

    // 0
    NvmDataKeyMacros(Version_str)			
    NvmDataKeyMacros(DateTime_str)
    NvmDataKeyMacros(__SIGNATURE__)
    NvmDataKeyMacros(__NVM_VERSION__)
    NvmDataKeyMacros(NumCh)
    //5
    NvmDataKeyMacros(AdcCalibrated)
    NvmDataKeyMacros(VrefCalibrated)
    NvmDataKeyMacros(ResCalibrated)
    NvmDataKeyMacros(LevelsCalibrated)
    NvmDataKeyMacros(RefLevelCalibrated)
    //10
    NvmDataKeyMacros(CmpLevelsCalibrated)
    NvmDataKeyMacros(DrvLevelsCalibrated)
    NvmDataKeyMacros(LevelFV16Calibrated)
    NvmDataKeyMacros(more_calibrated_flags)
    NvmDataKeyMacros(AdcGainCor)
    //15
    NvmDataKeyMacros(AdcOffsetCor)
    NvmDataKeyMacros(VrefGainCor)
    NvmDataKeyMacros(VrefOffsetCor)
    NvmDataKeyMacros(CP1)
    NvmDataKeyMacros(CP2)
    //20
    NvmDataKeyMacros(TP0)
    NvmDataKeyMacros(TP1)
    NvmDataKeyMacros(TP2)
    NvmDataKeyMacros(CalRes)
    NvmDataKeyMacros(LevelGainCor)
    //25
    NvmDataKeyMacros(LevelOffsetCor)
    NvmDataKeyMacros(LevelFV16GainCor)
    NvmDataKeyMacros(LevelFV16OffsetCor)
    NvmDataKeyMacros(PpmuMVGainCor)
    NvmDataKeyMacros(PpmuMVOffsetCor)
    //30
    NvmDataKeyMacros(PpmuMVCalibrated)
    NvmDataKeyMacros(PpmuFIGainCor)
    NvmDataKeyMacros(PpmuFIOffsetCor)
    NvmDataKeyMacros(PpmuFICalibrated)
    NvmDataKeyMacros(PpmuMIGainCor)
    //35
    NvmDataKeyMacros(PpmuMIOffsetCor)
    NvmDataKeyMacros(PpmuMIGainVohCor)
    NvmDataKeyMacros(PpmuMIGainVolCor)
    NvmDataKeyMacros(PpmuMIOffsetVohCor)
    NvmDataKeyMacros(PpmuMIOffsetVolCor)
    //40
    NvmDataKeyMacros(PpmuMICmrr)
    NvmDataKeyMacros(PpmuMICalibrated)
    NvmDataKeyMacros(PpmuMICompCalibrated)
    NvmDataKeyMacros(PpmuMICmrrCalibrated)
    NvmDataKeyMacros(F_CLK10_CLK2P5_Chan)
    //45
    NvmDataKeyMacros(Omni_Summary)
    NvmDataKeyMacros(F_CLK10_CLK2P5_Util)
    NvmDataKeyMacros(PipelineCalibrated)
    NvmDataKeyMacros(LevelSummary)
    NvmDataKeyMacros(LevelSummaryAll)
    //50
    NvmDataKeyMacros(LevelFV16SummaryAll)
    NvmDataKeyMacros(FI_Summary)
    NvmDataKeyMacros(FI_SummaryAll)
    NvmDataKeyMacros(MI_Summary)
    NvmDataKeyMacros(MI_Comp_Summary)
    //55
    NvmDataKeyMacros(MI_SummaryAll)
    NvmDataKeyMacros(MI_Comp_SummaryAll)
    NvmDataKeyMacros(ADC_SummaryAll)
    NvmDataKeyMacros(DAC_SummaryAll)
    NvmDataKeyMacros(Omni_SummaryAll)
    //60
    NvmDataKeyMacros(MV_SummaryAll)
    NvmDataKeyMacros(dut_gnd)
    NvmDataKeyMacros(PerChnlPathResistance)
    NvmDataKeyMacros(ErrorsPerCh)
    NvmDataKeyMacros(ExecContext)
    //65
    NvmDataKeyMacros(ext_force_resistance)
    NvmDataKeyMacros(ext_sense_resistance)
    NvmDataKeyMacros(sv_resistance)
    NvmDataKeyMacros(MonitorGainCor)
    NvmDataKeyMacros(MonitorOffsetCor)
    //70
    NvmDataKeyMacros(MonitorCalibrated)
    NvmDataKeyMacros(GainDacGainCor)
    NvmDataKeyMacros(GainDacOffsetCor)
    NvmDataKeyMacros(OffsetDacGainCor)
    NvmDataKeyMacros(OffsetDacOffsetCor)
    //75
    NvmDataKeyMacros(GainOfsDacCalibrated)
    NvmDataKeyMacros(__DO_NOT_USE__)
    NvmDataKeyMacros(AcCalCalibrated)
    NvmDataKeyMacros(AcCal_Date)
    NvmDataKeyMacros(AcCal_TimeScale)
    //80
    NvmDataKeyMacros(AcCal_VenusType)
    NvmDataKeyMacros(AcCal_DHIZ)
    NvmDataKeyMacros(AcCal_DH)
    NvmDataKeyMacros(AcCal_DL)
    NvmDataKeyMacros(AcCal_DHL)
    //85
    NvmDataKeyMacros(AcCal_CH)
    NvmDataKeyMacros(AcCal_CL)
    NvmDataKeyMacros(AcCal_StrbZ)
    NvmDataKeyMacros(AcCal_StrbHZ)
    NvmDataKeyMacros(AcCal_StrbLZ)
    //90
    NvmDataKeyMacros(AcCal_StrbV)
    NvmDataKeyMacros(AcCal_StrbHV)
    NvmDataKeyMacros(AcCal_StrbLV)
    NvmDataKeyMacros(AcCal_OPENW)
    NvmDataKeyMacros(AcCalRevLevel)
    //95
    NvmDataKeyMacros(PerChnlPathResistanceSet)
    NvmDataKeyMacros(IRange_Summary)
    NvmDataKeyMacros(PerChannelTdr)	
    NvmDataKeyMacros(InterSlotCal)
    NvmDataKeyMacros(TimingCalTypeFlag)
    //100
    NvmDataKeyMacros(Slot2SlotCal)	
    NvmDataKeyMacros(VernierCal)
    NvmDataKeyMacros(TempBaselineCal)	
    NvmDataKeyMacros(DeskewDrvH)
    NvmDataKeyMacros(DeskewDrvL)
    //105
    NvmDataKeyMacros(DeskewDrvZ)
    NvmDataKeyMacros(DeskewExpH)
    NvmDataKeyMacros(DeskewExpL)
    NvmDataKeyMacros(DeskewNExpL)
    NvmDataKeyMacros(DeskewOW)
    //110
    NvmDataKeyMacros(VernierTempFactors)	
    NvmDataKeyMacros(Extra_Item)
    //NvmDataKeyMacros(New_Item)
    // add New_Item after Extra_Item
    m_TagCalDataSize =  sizeof(m_TagCalDataSize) + 
                        sizeof(crc_t) + 
                        et_USED_ITEMS*(sizeof(m_NvmDataKeys[0].tag)+sizeof(m_NvmDataKeys[0].size));

    for(int i = 0; i < et_USED_ITEMS; i++) m_TagCalDataSize += m_NvmDataKeys[i].size;
	assert((4*NVM_CAL_SIZE)>m_TagCalDataSize);
	assert(m_TagCalDataSize%2==0); //this would cause 1 byte padding, add a dummy char to your new struct.
					//cal'ing back and forth in various versions would present that as a problem

#if (0)	// Debug the size of each cal record
    for(int i = 0; i < et_USED_ITEMS; i++)
	{
		printf("i=%d size=%X addr=%X\n", i, m_NvmDataKeys[i].size, m_NvmDataKeys[i].addr);
	}
#endif
}

//-------------------------------------------------------------------
void CSCSDPIN96Nvm::Create(const char * version)
{
    setVersionName (version);
    createFileName();
    setDateTimeNow();
    setDefaults();
    m_uiSizeReadFromEeprom = 0 ;

    // The cal will be read from the calfile.
    // Don't need to re-read it from eeprom (which takes about 1.5 Sec each time) at the load step.
    // If the calfile does not exists the eeprom will be used to load and generate new calfiles.
    // The calfiles are stored in /opt/ltx_nic/calfiles/.
    // The Calfiles gets deleted and updated to match the eeprom during the calibration process.
    bool fileLoadOK (false);

       fileLoadOK =loadFromFile();
    // if the cal was not loaded from the file, then load from eeprom.
    //And create an up-to-date cal file for next time.
    if (!fileLoadOK ){
      loadFromEeprom(EEPROM_START_ADDR, m_NvmDataKeys, et_USED_ITEMS);
      saveToFile();
    }

    NumCh               = NUM_CH_D96;
    __SIGNATURE__ = *((int *)g_SIGNATURE);


	if (__NVM_VERSION__ < SW_VERSION) {

		setDateTimeNow();
		setDefaults();
		saveToEeprom(EEPROM_START_ADDR);
	}
    Key pipe[2];
    pipe[0].tag  = et_F_CLK10_CLK2P5_Chan;
    pipe[0].size = sizeof (F_CLK10_CLK2P5_Chan);
    pipe[0].addr = &F_CLK10_CLK2P5_Chan;
    pipe[1].tag  = et_F_CLK10_CLK2P5_Util;
    pipe[1].size = sizeof (F_CLK10_CLK2P5_Util);
    pipe[1].addr = &F_CLK10_CLK2P5_Util;

    // The cal will be read from the mirror calfile.
    // Don't need to re-read it from eeprom (which takes about 1.5 Sec each time) at the load step.
    // If the calfile does not exists the eeprom will be used to load and generate new mirror calfiles.
    // The calfiles are stored in /opt/ltx_nic/calfile/.
    // The Calfiles gets deleted and updated to match the eeprom during the calibration process.
      fileLoadOK = loadFromFileMirror(pipe, 2);

    // if the cal was not loaded from the file, then load from eeprom
    if(!fileLoadOK){
      loadFromEeprom(EEPROM_START_MIRROR_ADDR, pipe, 2);
      saveToFileMirror(pipe, 2);
    }

    if (PhxUtils::isPhoenixSystem())
    {
        T_CLK10_CLK2P5 *cd;
        for(cd = F_CLK10_CLK2P5_Chan; cd < &F_CLK10_CLK2P5_Chan[N_DPIN96_OMNI*N_OMNI_CHNL]; ++cd)
            cd->cal_value = toPipeCalHwValue(fromPipeCalHwValue(*cd) + CLK2P5_PHX_OFFSET);
        for(cd = F_CLK10_CLK2P5_Util; cd < &F_CLK10_CLK2P5_Util[N_DPIN96_OMNI*N_OMNI_UTCHNL]; ++cd)
            cd->cal_value = toPipeCalHwValue(fromPipeCalHwValue(*cd) + CLK2P5_PHX_OFFSET);
    }
}

bool CSCSDPIN96Nvm::getMirror()
{	
    bool result = verifyValidBacup( EEPROM_START_MIRROR_ADDR ) ;
    if ( result == false ) return false ;
    // m_EE_addr = EEPROM_START_MIRROR_ADDR;
    result = loadFromEeprom(EEPROM_START_MIRROR_ADDR, m_NvmDataKeys, et_USED_ITEMS);
    // m_EE_addr = EEPROM_START_ADDR;
    if ( result == false ) return false ;
    return saveToEeprom(EEPROM_START_ADDR);
}
bool  CSCSDPIN96Nvm::mirror()
{
    // m_EE_addr = EEPROM_START_MIRROR_ADDR;
    bool result = saveToEeprom(EEPROM_START_MIRROR_ADDR);
    // m_EE_addr = EEPROM_START_ADDR;
    return result ;
}

//-------------------------------------------------------------------
void CSCSDPIN96Nvm::setDefaults()
{
   // Use channel 0 as the reference channel when querying the Venus chip
   // type.
   const unsigned int chan = 0;
   CSC::DMD::teVenusType venusType = m_dpin->getVenusType(chan).getType();

   switch (venusType) {
   case keVenus2:
   case keVenus2R3:
   case keVenus3R7:
   case keVenus3R8:
      setDefaultsVenus2();
      break;
   case keVenus1:
   case keVenusOther:
   default:
      setDefaultsVenus1();
      break;
   }
}

//-------------------------------------------------------------------
void CSCSDPIN96Nvm::setDefaultsVenus1()
{
static double CalResDefault[] = {1e6, 249e3, 62e3, 16e3, 3.9e3, 1e3, 255, 64};
int ch, ir, lvl, cal_item;

    NumCh               = NUM_CH_D96;
    AdcCalibrated       = false;
    VrefCalibrated      = false;
    ResCalibrated       = false;
    LevelsCalibrated    = false;
    LevelFV16Calibrated = false;
    RefLevelCalibrated  = false;
    CmpLevelsCalibrated = false;
    DrvLevelsCalibrated = false;
    PipelineCalibrated  = false;
    PpmuMVCalibrated    = false;
    PpmuFICalibrated    = false;
    PpmuMICalibrated    = false;
    PpmuMICmrrCalibrated= false;
    MonitorCalibrated   = false;
    GainOfsDacCalibrated= false;
    AcCalCalibrated     = false;
    AcCalRevLevel       = 0;
    AcCal_TimeScale     = 1e-12;
    AcCal_VenusType     = keVenus2R3;

    AdcGainCor = VrefGainCor = DEFAULT_GAIN_DOUBLE;
    AdcOffsetCor = VrefOffsetCor = DEFAULT_OFFSET_DOUBLE;
    for (ch=0; ch < NUM_CH_D96; ch++) {
        PpmuMVGainCor[ch] = DEFAULT_GAIN_DOUBLE;
        PpmuMVOffsetCor[ch] = DEFAULT_OFFSET_DOUBLE;
        F_CLK10_CLK2P5_Chan[ch] = F_CLK10_CLK2P5_Default;
        Omni_Summary[ch] = DEFAULT_PIPE_UINT16;
        LevelFV16GainCor[ch] = DEFAULT_GAIN_UINT16;      //0x7300;
        LevelFV16OffsetCor[ch] = DEFAULT_OFFSET_UINT16;  //0x8400;
        for (lvl=0; lvl < NUM_LEVEL; lvl++) {
            LevelGainCor[ch][lvl] = DEFAULT_GAIN_UINT16;      //0x7300;
            LevelOffsetCor[ch][lvl] = DEFAULT_OFFSET_UINT16;  //0x8400;
        }
        for (ir=0; ir < NUM_IR; ir++) {
            PpmuFIGainCor[ch][ir] = DEFAULT_GAIN_UINT16;
            PpmuFIOffsetCor[ch][ir] = DEFAULT_GAIN_UINT16;
            PpmuMIGainCor[ch][ir] = DEFAULT_GAIN_DOUBLE;
            PpmuMIOffsetCor[ch][ir] = DEFAULT_OFFSET_DOUBLE;
            PpmuMIGainVohCor[ch][ir] = DEFAULT_GAIN_DOUBLE;
            PpmuMIGainVolCor[ch][ir] = DEFAULT_GAIN_DOUBLE;
            PpmuMIOffsetVohCor[ch][ir] = DEFAULT_OFFSET_DOUBLE;
            PpmuMIOffsetVolCor[ch][ir] = DEFAULT_OFFSET_DOUBLE;
        }
        PpmuMICmrr[ch] = DEFAULT_CMRR_DOUBLE;
        for (cal_item = 0; cal_item < NUM_CAL_ITEMS; cal_item++) {
            ErrorsPerCh[cal_item][ch] = DEFAULT_ErrorsPerCh;    
        }
        // Set the resistances to typical / default values.
        PerChnlPathResistance[ch]   = 0;
        ext_force_resistance[ch] = 50;
        ext_sense_resistance[ch] = 6500;
        sv_resistance[ch]        = 50;
    }

    PerChnlPathResistanceSet = false;
    PerChannelTdr.init ( );
    InterSlotCal.init ( );
    Slot2SlotCal.baseInit ( );
    Slot2SlotCal.init ( );
    VernierCal.baseInit ( );
    VernierCal.init ( );
    TempBaselineCal.baseInit ( );
    TempBaselineCal.init ( );
    VernierTempFactors.baseInit ( );
    VernierTempFactors.init ( );

    for (ch=0; ch < 2*N_OMNI_UTCHNL; ch++) {
        F_CLK10_CLK2P5_Util[ch] = F_CLK10_CLK2P5_Default;
    }
    for (ir=0; ir < NUM_IR; ir++) {
        CalRes[ir] = CalResDefault[ir];
    }
    for (ir=0; ir < NUM_IR; ir++) {
        FI_Summary[ir] = venus1_FI_Summary[ir];
        MI_Summary[ir] = venus1_MI_Summary[ir];
        MI_Comp_Summary[ir] = venus1_Comp_MI_Summary[ir];
    }
    for (lvl=0; lvl < NUM_LEVEL; lvl++) {
        LevelSummary[lvl] = venus1_LevelSummary[lvl];
    }

    for (unsigned chip=0; chip < NUM_CH_D96 / 2; chip++) {
       // Set the default values for Monitor op-amp gain & offset.  There's
       // one monitor output per chip, not per channel.
       MonitorGainCor[chip]   = DEFAULT_GAIN_DOUBLE;
       MonitorOffsetCor[chip] = DEFAULT_OFFSET_DOUBLE;

       // Set defaults for the Gain and Offset DAC's.  There's one gain and
       // offset DAC per chip, not per channel.
       for (unsigned segment=0; segment < 4; segment++) {
           GainDacGainCor[chip].cor_val[segment]     = 1.0;
           GainDacOffsetCor[chip].cor_val[segment]   = 0.0;
           OffsetDacGainCor[chip].cor_val[segment]   = 1.0;
           OffsetDacOffsetCor[chip].cor_val[segment] = 0.0;
       }
    }

    LevelFV16SummaryAll = venus1_LevelFV16SummaryAll;
    ADC_SummaryAll    = DEFAULT_ADC_SummaryAll;
    DAC_SummaryAll    = DEFAULT_DAC_SummaryAll;
    Omni_SummaryAll   = DEFAULT_Omni_SummaryAll;
    MV_SummaryAll     = venus1_MV_SummaryAll;
    setLimits();
    CP1 = -0.5; CP2 = +5.5; TP0 = +2.5; TP1 = -1.5; TP2 = +6.5;
    __SIGNATURE__ = *((int *)g_SIGNATURE);
    __NVM_VERSION__ = SW_VERSION;

    ExecContext.args.argc = 0;
    for (unsigned int i=0; i<MAX_CMD_LINE_LENGHT; i++) ExecContext.args.buf[i] = 0;
    ExecContext.execPoint = 0;
    ExecContext.execResumePoint = 0;
    ExecContext.completedPoints = 0;
    ExecContext.execState = EXEC_STATE_COMPLETED;

}

void CSCSDPIN96Nvm::setDefaultsVenus2()
{
static double CalResDefault[] = {1e6, 249e3, 62e3, 16e3, 3.9e3, 1e3, 255, 64};
int ch, ir, lvl, cal_item;

    NumCh               = NUM_CH_D96;
    AdcCalibrated       = false;
    VrefCalibrated      = false;
    ResCalibrated       = false;
    LevelsCalibrated    = false;
    LevelFV16Calibrated = false;
    RefLevelCalibrated  = false;
    CmpLevelsCalibrated = false;
    DrvLevelsCalibrated = false;
    PipelineCalibrated  = false;
    PpmuMVCalibrated    = false;
    PpmuFICalibrated    = false;
    PpmuMICalibrated    = false;
    PpmuMICmrrCalibrated= false;
    MonitorCalibrated   = false;
    GainOfsDacCalibrated= false;
    AcCalCalibrated     = false;
    AcCalRevLevel       = 0;
    AcCal_TimeScale     = 1e-12,
    AcCal_VenusType     = keVenus2R3,

    AdcGainCor = VrefGainCor = DEFAULT_GAIN_DOUBLE;
    AdcOffsetCor = VrefOffsetCor = DEFAULT_OFFSET_DOUBLE;
    for (ch=0; ch < NUM_CH_D96; ch++) {
        PpmuMVGainCor[ch] = DEFAULT_GAIN_DOUBLE;
        PpmuMVOffsetCor[ch] = DEFAULT_OFFSET_DOUBLE;
        F_CLK10_CLK2P5_Chan[ch] = F_CLK10_CLK2P5_Default;
        Omni_Summary[ch] = DEFAULT_PIPE_UINT16;
        LevelFV16GainCor[ch] = DEFAULT_GAIN_UINT16;      //0x7300;
        LevelFV16OffsetCor[ch] = DEFAULT_OFFSET_UINT16;  //0x8400;
        for (lvl=0; lvl < NUM_LEVEL; lvl++) {
            LevelGainCor[ch][lvl] = DEFAULT_GAIN_UINT16;      //0x7300;
            LevelOffsetCor[ch][lvl] = DEFAULT_OFFSET_UINT16;  //0x8400;
        }
        for (ir=0; ir < NUM_IR; ir++) {
            PpmuFIGainCor[ch][ir] = DEFAULT_GAIN_UINT16;
            PpmuFIOffsetCor[ch][ir] = DEFAULT_GAIN_UINT16;
            PpmuMIGainCor[ch][ir] = DEFAULT_GAIN_DOUBLE;
            PpmuMIOffsetCor[ch][ir] = DEFAULT_OFFSET_DOUBLE;
            PpmuMIGainVohCor[ch][ir] = DEFAULT_GAIN_DOUBLE;
            PpmuMIGainVolCor[ch][ir] = DEFAULT_GAIN_DOUBLE;
            PpmuMIOffsetVohCor[ch][ir] = DEFAULT_OFFSET_DOUBLE;
            PpmuMIOffsetVolCor[ch][ir] = DEFAULT_OFFSET_DOUBLE;
        }
        PpmuMICmrr[ch] = DEFAULT_CMRR_DOUBLE;
        for (cal_item = 0; cal_item < NUM_CAL_ITEMS; cal_item++) {
            ErrorsPerCh[cal_item][ch] = DEFAULT_ErrorsPerCh;    
        }
        // Set the resistances to typical / default values.
        PerChnlPathResistance[ch]   = 0;
        ext_force_resistance[ch] = 50;
        ext_sense_resistance[ch] = 6500;
        sv_resistance[ch]        = 50;
    }

    PerChnlPathResistanceSet = false;
    PerChannelTdr.init ( );
    InterSlotCal.init ( );
    Slot2SlotCal.baseInit ( );
    Slot2SlotCal.init ( );
    VernierCal.baseInit ( );
    VernierCal.init ( );
    TempBaselineCal.baseInit ( );
    TempBaselineCal.init ( );
    VernierTempFactors.baseInit ( );
    VernierTempFactors.init ( );

    for (ch=0; ch < 2*N_OMNI_UTCHNL; ch++) {
        F_CLK10_CLK2P5_Util[ch] = F_CLK10_CLK2P5_Default;
    }
    for (ir=0; ir < NUM_IR; ir++) {
        CalRes[ir] = CalResDefault[ir];
    }
    for (ir=0; ir < NUM_IR; ir++) {
        FI_Summary[ir] = venus2_FI_Summary[ir];
        MI_Summary[ir] = venus2_MI_Summary[ir];
        MI_Comp_Summary[ir] = venus2_Comp_MI_Summary[ir];
	IRange_Summary[ir] = venus2_IRange_Summary[ir];
    }
    for (lvl=0; lvl < NUM_LEVEL; lvl++) {
        LevelSummary[lvl] = venus2_LevelSummary[lvl];
    }

    for (unsigned chip=0; chip < NUM_CH_D96 / 2; chip++) {
       // Set the default values for Monitor op-amp gain & offset.  There's
       // one monitor output per chip, not per channel.
       MonitorGainCor[chip]   = DEFAULT_GAIN_DOUBLE;
       MonitorOffsetCor[chip] = DEFAULT_OFFSET_DOUBLE;

       // Set defaults for the Gain and Offset DAC's.  There's one gain and
       // offset DAC per chip, not per channel.
       for (unsigned segment=0; segment < 4; segment++) {
           GainDacGainCor[chip].cor_val[segment]     = 1.0;
           GainDacOffsetCor[chip].cor_val[segment]   = 0.0;
           OffsetDacGainCor[chip].cor_val[segment]   = 1.0;
           OffsetDacOffsetCor[chip].cor_val[segment] = 0.0;
       }
    }

    LevelFV16SummaryAll = venus2_LevelFV16SummaryAll;
    ADC_SummaryAll    = DEFAULT_ADC_SummaryAll;
    DAC_SummaryAll    = DEFAULT_DAC_SummaryAll;
    Omni_SummaryAll   = DEFAULT_Omni_SummaryAll;
    MV_SummaryAll     = venus2_MV_SummaryAll;
    setLimits();
    CP1 = -0.5; CP2 = +5.5; TP0 = +2.5; TP1 = -1.5; TP2 = +6.5;
    __SIGNATURE__ = *((int *)g_SIGNATURE);
    __NVM_VERSION__ = SW_VERSION;

    ExecContext.args.argc = 0;
    for (unsigned int i=0; i<MAX_CMD_LINE_LENGHT; i++) ExecContext.args.buf[i] = 0;
    ExecContext.execPoint = 0;
    ExecContext.execResumePoint = 0;
    ExecContext.completedPoints = 0;
    ExecContext.execState = EXEC_STATE_COMPLETED;

}



//-------------------------------------------------------------------
void CSCSDPIN96Nvm::setLimits()
{
   // Use channel 0 as the reference channel when querying the Venus chip
   // type.
   const unsigned int chan = 0;
   CSC::DMD::teVenusType venusType = m_dpin->getVenusType(chan).getType();

   switch (venusType) {
   case keVenus1:
      setLimitsVenus1();
      break;
   case keVenusOther: //a new dia ID will use this case and by default it should assume
   					  //V2/V3like limits. OC 1/21/2011
   case keVenus2:
   case keVenus2R3:
   case keVenus3R7:
   case keVenus3R8:
   default:
      setLimitsVenus2();
      break;
   }
}

void CSCSDPIN96Nvm::setLimitsVenus1()
{
int ir, lvl;
    for (ir=0; ir < NUM_IR; ir++) {
        FI_Summary[ir].offset_limit_min = venus1_FI_Summary[ir].offset_limit_min;
        FI_Summary[ir].offset_limit_max = venus1_FI_Summary[ir].offset_limit_max;
        FI_Summary[ir].gain_limit_min  = venus1_FI_Summary[ir].gain_limit_min;
        FI_Summary[ir].gain_limit_max  = venus1_FI_Summary[ir].gain_limit_max;
        MI_Summary[ir].offset_limit_min = venus1_MI_Summary[ir].offset_limit_min;
        MI_Summary[ir].offset_limit_max = venus1_MI_Summary[ir].offset_limit_max;
        MI_Summary[ir].gain_limit_min  = venus1_MI_Summary[ir].gain_limit_min;
        MI_Summary[ir].gain_limit_max  = venus1_MI_Summary[ir].gain_limit_max;
        MI_Comp_Summary[ir].offset_limit_min = venus1_Comp_MI_Summary[ir].offset_limit_min;
        MI_Comp_Summary[ir].offset_limit_max = venus1_Comp_MI_Summary[ir].offset_limit_max;
        MI_Comp_Summary[ir].gain_limit_min   = venus1_Comp_MI_Summary[ir].gain_limit_min;
        MI_Comp_Summary[ir].gain_limit_max   = venus1_Comp_MI_Summary[ir].gain_limit_max;
	//OC 1/21/2011 just in case, make sure these fields are init'ed, at least with V2's numbers
	IRange_Summary[ir].FI_limit_min   =  venus2_IRange_Summary[ir].FI_limit_min;
	IRange_Summary[ir].FI_limit_max   =  venus2_IRange_Summary[ir].FI_limit_max;
	IRange_Summary[ir].MI_limit_min   =  venus2_IRange_Summary[ir].MI_limit_min;
	IRange_Summary[ir].MI_limit_max   =  venus2_IRange_Summary[ir].MI_limit_max;
	IRange_Summary[ir].CMI_limit_min   =  venus2_IRange_Summary[ir].CMI_limit_min;
	IRange_Summary[ir].CMI_limit_max   =  venus2_IRange_Summary[ir].CMI_limit_max;
    }
    for (lvl=0; lvl < NUM_LEVEL; lvl++) {
        LevelSummary[lvl].limit_min = venus1_LevelSummary[lvl].limit_min;
        LevelSummary[lvl].limit_max = venus1_LevelSummary[lvl].limit_max;
    }
    ADC_SummaryAll.limit_min    = DEFAULT_ADC_SummaryAll.limit_min;
    ADC_SummaryAll.limit_max    = DEFAULT_ADC_SummaryAll.limit_max;
    DAC_SummaryAll.limit_min    = DEFAULT_DAC_SummaryAll.limit_min;
    DAC_SummaryAll.limit_max    = DEFAULT_DAC_SummaryAll.limit_max;
    Omni_SummaryAll.limit_min   = DEFAULT_Omni_SummaryAll.limit_min;
    Omni_SummaryAll.limit_max   = DEFAULT_Omni_SummaryAll.limit_max;
    MV_SummaryAll.limit_min     = venus1_MV_SummaryAll.limit_min;
    MV_SummaryAll.limit_max     = venus1_MV_SummaryAll.limit_max;
    LevelFV16SummaryAll.limit_min = venus1_LevelFV16SummaryAll.limit_min;
    LevelFV16SummaryAll.limit_max = venus1_LevelFV16SummaryAll.limit_max;
}

void CSCSDPIN96Nvm::setLimitsVenus2()
{
int ir, lvl;
    for (ir=0; ir < NUM_IR; ir++) {
        FI_Summary[ir].offset_limit_min = venus2_FI_Summary[ir].offset_limit_min;
        FI_Summary[ir].offset_limit_max = venus2_FI_Summary[ir].offset_limit_max;
        FI_Summary[ir].gain_limit_min  = venus2_FI_Summary[ir].gain_limit_min;
        FI_Summary[ir].gain_limit_max  = venus2_FI_Summary[ir].gain_limit_max;
        MI_Summary[ir].offset_limit_min = venus2_MI_Summary[ir].offset_limit_min;
        MI_Summary[ir].offset_limit_max = venus2_MI_Summary[ir].offset_limit_max;
        MI_Summary[ir].gain_limit_min  = venus2_MI_Summary[ir].gain_limit_min;
        MI_Summary[ir].gain_limit_max  = venus2_MI_Summary[ir].gain_limit_max;
        MI_Comp_Summary[ir].offset_limit_min = venus2_Comp_MI_Summary[ir].offset_limit_min;
        MI_Comp_Summary[ir].offset_limit_max = venus2_Comp_MI_Summary[ir].offset_limit_max;
        MI_Comp_Summary[ir].gain_limit_min   = venus2_Comp_MI_Summary[ir].gain_limit_min;
        MI_Comp_Summary[ir].gain_limit_max   = venus2_Comp_MI_Summary[ir].gain_limit_max;
	IRange_Summary[ir].FI_limit_min   =  venus2_IRange_Summary[ir].FI_limit_min;
	IRange_Summary[ir].FI_limit_max   =  venus2_IRange_Summary[ir].FI_limit_max;
	IRange_Summary[ir].MI_limit_min   =  venus2_IRange_Summary[ir].MI_limit_min;
	IRange_Summary[ir].MI_limit_max   =  venus2_IRange_Summary[ir].MI_limit_max;
	IRange_Summary[ir].CMI_limit_min   =  venus2_IRange_Summary[ir].CMI_limit_min;
	IRange_Summary[ir].CMI_limit_max   =  venus2_IRange_Summary[ir].CMI_limit_max;
    }
    for (lvl=0; lvl < NUM_LEVEL; lvl++) {
        LevelSummary[lvl].limit_min = venus2_LevelSummary[lvl].limit_min;
        LevelSummary[lvl].limit_max = venus2_LevelSummary[lvl].limit_max;
    }
    ADC_SummaryAll.limit_min    = DEFAULT_ADC_SummaryAll.limit_min;
    ADC_SummaryAll.limit_max    = DEFAULT_ADC_SummaryAll.limit_max;
    DAC_SummaryAll.limit_min    = DEFAULT_DAC_SummaryAll.limit_min;
    DAC_SummaryAll.limit_max    = DEFAULT_DAC_SummaryAll.limit_max;
    Omni_SummaryAll.limit_min   = DEFAULT_Omni_SummaryAll.limit_min;
    Omni_SummaryAll.limit_max   = DEFAULT_Omni_SummaryAll.limit_max;
    MV_SummaryAll.limit_min     = venus2_MV_SummaryAll.limit_min;
    MV_SummaryAll.limit_max     = venus2_MV_SummaryAll.limit_max;
    LevelFV16SummaryAll.limit_min = venus2_LevelFV16SummaryAll.limit_min;
    LevelFV16SummaryAll.limit_max = venus2_LevelFV16SummaryAll.limit_max;
}

//-------------------------------------------------------------------
void CSCSDPIN96Nvm::createFileName()
{
    ostringstream s2, stmModSlot, stmSNExt;
    const int STRLEN = 256;
    char host[STRLEN] = "";
    if (gethostname(host, STRLEN) != 0)  strcpy(host, "unknownhost");

    // Make the directory writable for all users.
    // Note:  The mode bits are in OCTAL!, hence the leading 0.
    
      s2.str("");
    if (getenv("DMD_CALFILE_DIR_LOCATION") != 0)  {
       s2 << getenv("DMD_CALFILE_DIR_LOCATION") << '/';
       cout << "Using DMD_CALFILE_DIR_LOCATION : " << s2.str()<< endl;
    }
    else {
      s2 << getCalDir();
    }

    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int module;
    int slotByModule(translator.systemSlot2physicalCageSlot(m_slot, module));
    stmModSlot << "_M" << ((PhxUtils::isPhoenixSystem()) ? module : 0) << "_S" << ((PhxUtils::isPhoenixSystem()) ? slotByModule : m_slot);
    calFileModSlot = stmModSlot.str();
    stmSNExt << "_SN" << m_dpin->getInstrInfo().getId().serialNum() << ".dat";
    calFileSNExt = stmSNExt.str();

    m_fileName = s2.str();
    m_fileName += calFilePrefix;
    m_fileName += calFileModSlot;
    m_fileName += calFileSNExt;
    m_fileNameMirror  = s2.str();
    m_fileNameMirror += calFilePrefix;
    m_fileNameMirror += "_Mir";
    m_fileNameMirror += calFileModSlot;
    m_fileNameMirror += calFileSNExt;
}


//-------------------------------------------------------------------
bool CSCSDPIN96Nvm::saveToFile()
{
    bool ret=false; 
    char *pTagCalData = new char[m_TagCalDataSize];
    memset(pTagCalData, 0xFF, m_TagCalDataSize);
    SaveToRawMem(pTagCalData, m_TagCalDataSize, m_NvmDataKeys, et_USED_ITEMS);

#if 0 && defined(DEBUG_MODE)
        cout << "SAVE calValues to file " << m_fileName << "..." << endl ;
#endif
     // don't save the cal file in sim
     if ( CSCTesterMode::getInstance( )->getTesterMode ( ) != csc::keOffline ){
 
       bool isNewFile(false);
       // check if the file exists.
       if ( access( m_fileName.c_str(), 0 ) != 0 )
         isNewFile=true;
        ofstream os(m_fileName.c_str(), ios::out | ios::binary);
        if (!os.is_open()) {
            cerr << "ERROR: Can not open output file " << m_fileName << endl;
            ret=false;
        }
        else
        {
            setDateTimeNow();
            os.write((const char *)pTagCalData, (const int)m_TagCalDataSize);
            // If we just created the file then Make sure the file permission is set to 777 octal.
            // We don't want to set the permission on a file that was created by another user, it will fail.
             if (isNewFile){
              int stat = chmod(m_fileName.c_str(), 0777);
              if (stat != 0){
                cerr << "Warning: Can not set permission 0777 on the file " << m_fileName << endl;
                ret=false;
              }
            }

            ret=true;
        }
    }
    else // in sim
      ret=true;

    delete [] pTagCalData;
    return ret;
}
void CSCSDPIN96Nvm::storeDefaults()
{
	setDateTimeNow();
	setDefaults();
        set_eeprom();
}

//-------------------------------------------------------------------
bool CSCSDPIN96Nvm::saveToEeprom(int ep_addr)
{
	bool ret=false; 
	char *pTagCalData = new char[m_TagCalDataSize+1]; //allocate buffer
	memset(pTagCalData, 0xFF, m_TagCalDataSize+1); //set size to FFFFFFFF
	SaveToRawMem(pTagCalData, m_TagCalDataSize, m_NvmDataKeys, et_USED_ITEMS ); //copy structs to buffer allocated above

    unsigned int size = m_TagCalDataSize / 2;/* number of WORDs*/
    if (m_TagCalDataSize %2)
        ++size;
    assert (size <= m_EE_size);

	unsigned int cnt = m_dpin->getEeprom()->writeEEPROMBlock
            ( ep_addr, size, (csc::UINT16 *)pTagCalData/* data*/);
#if 0 && defined(DEBUG_MODE)
	cout  << "wr request " << size << " words wr returned " << cnt  << " words " << ((cnt<m_EE_size) ? "FAIL" : "") << endl;
#endif
	ret = ((cnt>=size) ? true : false);
	delete [] pTagCalData;
	return ret;
}

//-------------------------------------------------------------------
bool CSCSDPIN96Nvm::SaveToRawMem(char *pRawCalData, unsigned int uiRawCalDataSize, Key *ky, unsigned int ky_sz)
{
    unsigned int uiOff = 0;
    uiOff+=sizeof(uiRawCalDataSize);

    for(int i = 0; i < ky_sz; i++)
    {
        *((unsigned int*)((void*)(pRawCalData+uiOff))) = ky[i].tag;
        uiOff+=sizeof(ky[i].tag);

        *((unsigned int*)((void*)(pRawCalData+uiOff))) = ky[i].size;
        uiOff+=sizeof(ky[i].size);

        memcpy(pRawCalData+uiOff, ky[i].addr, ky[i].size);
        uiOff+=ky[i].size;
    }

    *((unsigned int*)((void*)(pRawCalData))) = uiOff + sizeof(crc_t);

    crc_t CRC = CalcCRC(uiOff, pRawCalData);

    *((unsigned int*)((void*)(pRawCalData+uiOff))) = CRC;
    return true;
}

//-------------------------------------------------------------------
// This function will be called from a mandatory task in Dpin96 Cal which will be executed at the begining of the Cal flow.
bool CSCSDPIN96Nvm::removeCalFile()
{
  // Don't need to delete the file in Sim.
  if ( CSCTesterMode::getInstance( )->getTesterMode ( ) == csc::keOffline )
    return true;

  // Delete all the slot cal file. in /opt/ltx_nic/calfiles/CalSetDPIN96_.*_SN1131111.dat, which includes and CalSetDPIN96_Mx_Sxx_SNxxxxxx.dat and CalSetDPIN96_Mir_Mx_Sxx_SNxxxxxx.dat
  // This will force the cal files to be regenerated (when the cal gets read again) from the eeprom and stay in sync with eeprom.
  LTXC::Cosmos::DirectoryTree::FileRevisionList flist;
  LTXC::Cosmos::DirectoryTree dirList(calDir);
  dirList.searchAndFillTree(calFileSNExt, "", false);
  bool status(dirList.findFiles(calFilePrefix, calFileSNExt, flist));
  while (flist.size()) {
    status &= LTXC::Cosmos::FileUtil::deleteFile(flist.back().fullPath());
    flist.pop_back();
  }
  return status;
}
//-------------------------------------------------------------------

bool CSCSDPIN96Nvm::loadFromFile()
{
    unsigned int uiTagCalDataSize;
    char tmp[8];

        // Don't read the file in Sim
        if ( CSCTesterMode::getInstance( )->getTesterMode ( ) == csc::keOffline )
            return true;

        ifstream is(m_fileName.c_str(), ios::in | ios::binary);
        if (!is.is_open()) {
          // Don't issue a message. It is confusing. If the file is not there it will be generated from the eeprom.
          // cerr << "Warning: Can not open input file " << m_fileName << endl;
            return false;
        }

        //is.read((char *)&Version_str, (const int)m_size);
        
        is.read(tmp, sizeof(tmp)-1);
        tmp[7]=0;

        if(!strcmp(tmp,"Version"))
        {
            // if (there is no changes in CSCDPIN96NvmImage structure)
            // {
            //  is.read((char *)&Version_str, (const int)m_size);
            // }
            // else
            // {
                cout << "File: obsolete DC Cal Data Format" << endl;
                return false;
            // }
        }
        else
        {
            is.seekg(sizeof(uiTagCalDataSize));

            memcpy(&uiTagCalDataSize, tmp, sizeof(uiTagCalDataSize));
            if(uiTagCalDataSize < 12)
                return false;

            char *pTagCalData = new char[uiTagCalDataSize];

            memcpy(pTagCalData, tmp, sizeof(uiTagCalDataSize));

            is.read(pTagCalData+sizeof(uiTagCalDataSize), uiTagCalDataSize-sizeof(uiTagCalDataSize));

    
            LoadFromRawMem(pTagCalData, uiTagCalDataSize, m_NvmDataKeys, et_USED_ITEMS, false);
            delete [] pTagCalData;
        }

        setLimits();
        return true;
}

bool CSCSDPIN96Nvm::verifyValidBacup( unsigned int address)
{
	unsigned int size ;
	unsigned int firstTag ;
	if ( CSCTesterMode::getInstance( )->getTesterMode ( ) == csc::keOffline ) return false;
	/*int cnt =*/ m_dpin->getEeprom()->readEEPROMBlock( address, sizeof(unsigned int)/2, (csc::UINT16 *)&size );
	/*cnt =*/ m_dpin->getEeprom()->readEEPROMBlock( address+2, sizeof(unsigned int)/2, (csc::UINT16 *)&firstTag );
	if ( firstTag != et_Version_str ) return false ;
	char* buf = new char[size] ;
	assert(buf);
	/*cnt =*/ m_dpin->getEeprom()->readEEPROMBlock( address, size/2+size%2, (csc::UINT16*)buf );
    	crc_t loadCRC = *((crc_t*)((void*)(buf+(size-sizeof(crc_t)))));
    	crc_t actCRC = CalcCRC(size-sizeof(crc_t), buf);
	delete [] buf ;
	if ( loadCRC != actCRC ) return false ;
	return true;
}
bool CSCSDPIN96Nvm::isVernierDelaysDataValid()
{
	for ( int i = 0; i < TGS_PER_CHAN*(NUM_CH_D96+4); i++ )
		if ( VernierCal.m_valid[i] == false ) return false ;
	return true ;
}
//-------------------------------------------------------------------
bool CSCSDPIN96Nvm::loadFromEeprom(int ep_addr, Key *ky, unsigned int sz)
{ 
	unsigned int uiTagCalDataSize;
    int cnt; 
	unsigned int words ;
    char tmp[8];

	if ( CSCTesterMode::getInstance( )->getTesterMode ( ) == csc::keOffline ) return false;
	cnt = m_dpin->getEeprom()->readEEPROMBlock
            ( ep_addr, (4)/* number of WORDs*/, (csc::UINT16 *)&tmp/* data*/);
	tmp[7]=0;
	if(!strcmp(tmp,"Version")) {
		cerr << "In " << __FILE__ << " line " << __LINE__ << " EEPROM: obsolete DC Cal Data Format" << endl;
		return false;
	}
	else {
		memcpy(&uiTagCalDataSize, tmp, sizeof(uiTagCalDataSize)); //convert from chars to unsigned int uiTagCalDataSize 
            //EEPROM ending address cannot exceed 0x3FFFFF under any circumstance
		if(uiTagCalDataSize < 12 || uiTagCalDataSize > 0x400000) {
			cerr << "In " << __FILE__ << " line " << __LINE__ << 
				" EEPROM contains garbage/uninitialized data for size of cal data, need to recal or restore from backup" 
				<< endl;
			return false;
		}
		m_uiSizeReadFromEeprom = uiTagCalDataSize ;
		char *pTagCalData ;
#ifdef OVER_PREVIOUS_SWW
		if ( m_TagCalDataSize > m_uiSizeReadFromEeprom )  { //well, something is going on...
			words = ((m_TagCalDataSize-sizeof(m_TagCalDataSize))/2+ (m_TagCalDataSize-sizeof(m_TagCalDataSize))%2) ;
			pTagCalData = new char[m_TagCalDataSize+m_TagCalDataSize%2];
		}
		else {
#endif
			words = ((uiTagCalDataSize-sizeof(uiTagCalDataSize))/2+ (uiTagCalDataSize-sizeof(uiTagCalDataSize))%2) ;
			pTagCalData = new char[uiTagCalDataSize+uiTagCalDataSize%2];
#ifdef OVER_PREVIOUS_SWW
		}
#endif
		memcpy(pTagCalData, tmp, sizeof(uiTagCalDataSize)); //copy size to local buffer
		cnt = m_dpin->getEeprom()->readEEPROMBlock( ep_addr+2, words, 
			(csc::UINT16 *)(pTagCalData+sizeof(uiTagCalDataSize))/* data*/); //read eeprom into local buffer after the size word.
#ifdef DEBUG_MODE
		if ( cnt == 0 ) cerr << "In " << __FILE__ << " line " << __LINE__ << " 0 bytes were read!!! " << endl ; 
#endif
		LoadFromRawMem(pTagCalData, uiTagCalDataSize, ky, sz, true); //pass local buffer to be parsed and copied into nvm' data structes
								//notice this buffer contains the greater between the current size and
								//size that was read from eeprom
		delete [] pTagCalData;
	}
        setLimits();
        return ((cnt != 0) ? true : false);
}

void  CSCSDPIN96Nvm::identifyCalToRedo(unsigned int tag, unsigned int sizeInEprom, unsigned int sizeOfCurrentVersionCalItem)
{
	std::stringstream   sout;
	cerr 	<< " tag " << tag << " exp size " << sizeOfCurrentVersionCalItem 
		<< " size in eeprom " << sizeInEprom 
		<< " this structure's data is not initialiazed from eeprom" << endl ;
	switch ( tag ) {
                case et_Slot2SlotCal   :
			sout << " Slot to Slot Cal " ;
			break ;
                case et_VernierCal     :
			sout << " Verrnier Cal " ;
			break ;
                case et_TempBaselineCal :
			sout << " Temperature Baseline Cal " ;
			break ;
                case et_DeskewDrvZ    :
                case et_DeskewDrvL    :
                case et_DeskewDrvH    :
			sout << " DTS AC Drive Cal, follow with remainder of timing cal ";
			break;
                case et_DeskewExpH    :
                case et_DeskewExpL    :
                case et_DeskewNExpL   :
                case et_DeskewOW      :
			sout << " Comparator Calibration under DPIN96 Ac Cal, follow with remainder of timing cal ";
			break ;
		default:
#ifdef DEBUG_MODE
		cerr << " Please report this to SPE group personnel" << endl ; return ;
#endif
			sout << " timing cal " << endl ;
			break;
	}
	cerr << "Please repeat " << sout.str() << endl ;
}

//-------------------------------------------------------------------
bool CSCSDPIN96Nvm::LoadFromRawMem
    (char *pTagCalData, unsigned int uiTagCalDataSize, Key *ky, unsigned int ky_sz, bool checkBackup)
{
	int tags[et_USED_ITEMS];
        unsigned int ind;
    bool gotValidBackup  ;
    crc_t loadCRC = *((crc_t*)((void*)(pTagCalData+(uiTagCalDataSize-sizeof(crc_t)))));
    crc_t actCRC = CalcCRC(uiTagCalDataSize-sizeof(crc_t), pTagCalData);

    memset(tags, '\0', sizeof(tags));
    if(actCRC != loadCRC)
    {
        cout << "Dpin 96 Uncalibrated! Slot " << m_slot << ": Nvm collective CRC fail!" << endl;
        return false;
    }

    if (checkBackup) // Only check for valid backup when loading from EEprom (not from file)
        gotValidBackup = verifyValidBacup( EEPROM_START_MIRROR_ADDR ) ;
    else
        gotValidBackup = true;

    char *pRawCalData = pTagCalData + sizeof(uiTagCalDataSize);
#ifdef OVER_PREVIOUS_SWW
    unsigned int uiRawCalDataSize = ( ( m_TagCalDataSize > uiTagCalDataSize )?m_TagCalDataSize:uiTagCalDataSize ) - sizeof(uiTagCalDataSize) - sizeof(crc_t);
#else
    unsigned int uiRawCalDataSize =  uiTagCalDataSize  - sizeof(uiTagCalDataSize) - sizeof(crc_t);
#endif

    unsigned int tag=~0;
    unsigned int size=0;

    for(unsigned int uiOff = 0; uiOff < uiRawCalDataSize;)
    {
        tag=*((unsigned int*)((void*)(pRawCalData+uiOff)));
        uiOff+=sizeof(tag);
        size=*((unsigned int*)((void*)(pRawCalData+uiOff)));
        uiOff+=sizeof(size);
        for(ind = 0; ind < ky_sz && ky[ind].tag!=tag; ind++)
            ; // find the entry in the list of requests for the block we have.
        if(ind < ky_sz) 
        { // this is one that we want.
	    if ( size != ky[ind].size ) {
		if ( gotValidBackup == false )  { //size mismatch and no backup - tell user to redo cal
			cerr << "Main LoadFromRawMem loop " << endl ;
			identifyCalToRedo(tag, size,  ky[ind].size );
		} 
	    }
	    else { // the size matches.
	        if ( tag <= et_USED_ITEMS) 
                    tags[tag-1] = 1 ;
            	memcpy(ky[ind].addr, pRawCalData+uiOff, size);
	    }
        }
#ifdef DEBUG_MODE
	else if (ind >= et_USED_ITEMS)
            // we found an entry in eeprom that we do not understand.
            cout << __FILE__ << ":" << __LINE__ << " unknown tag " << tag << endl ;
#endif

        uiOff+=size;
    }
    for ( int i = 0 ; i < et_USED_ITEMS ; i++ )
        if(tags[i])
            --ky_sz;
    if ( ky_sz ) {
        setAcCalTypeLegacyCommonNode(); //missing records, default to legacy cal.
        // cerr << __FILE__ << ":" << __LINE__ << " tag " << i+1 << " not found, possible old version cal eeprom image" << endl ;
        if ( gotValidBackup ) {
            // cout << " Detected valid factory cal backup, contact factory for recovery" << endl ;
            //no longer auto recovery - see CSC00240829
            //seekToRecoverFromBackup(EEPROM_START_MIRROR_ADDR, tags);
        }
        else{
            // setAcCalTypeLegacyCommonNode(); //missing records, no valid backup, default to legacy cal.
            if ( getenv("DMD_AUTO_WRITE_TO_EEPROM") != NULL ) set_eeprom(); //CSC00240829, reverse default 
                                                                            // behavior, eeprom to be updated
                                                                            // ONLY if this env var is set.
#ifdef DEBUG_MODE
            cerr	<< __FILE__ << ":" 
                    << __LINE__ << " unable to recover missing cal records - backup copy does not verify" 
                    << endl ;
#endif	
        }
    }
    if ( false == AcCalCalibrated ) clearAcCaldata ( );
    return true;
}

crc_t CSCSDPIN96Nvm::CalcCRC(unsigned int num, char *stream)
{
    crc_t seed=0;

    for (unsigned int i=0; i < num; i++)  
    {
        unsigned int fb =   (seed&0x00000001 ? 1 : 0) ^ 
                            (seed&0x00000010 ? 1 : 0) ^ 
                            (seed&0x00000100 ? 1 : 0) ^ 
                            (seed&0x00001000 ? 1 : 0) ^ 
                            (seed&0x00010000 ? 1 : 0) ^ 
                            (seed&0x00100000 ? 1 : 0) ^
                            (seed&0x01000000 ? 1 : 0) ^ 
                            (seed&0x10000000 ? 1 : 0) ; 

        seed <<=1; 
        seed ^= stream[i] ^ fb;
    }

	return seed;
}


//-------------------------------------------------------------------
int CSCSDPIN96Nvm::set_eeprom()
{
    setDateTimeNow();
    saveToFile();
    if ( saveToEeprom(EEPROM_START_ADDR) == true ) return 0 ;
    else return 1 ;
}

//-------------------------------------------------------------------
string CSCSDPIN96Nvm::dump()
{
    int i, ch, ir;
    stringstream os;
    os << "=======================================================" << endl
       << "Dump Cal values from the file: " << m_fileName.c_str() << endl
       << "=======================================================" << endl << endl
       << "Version_str:  " << Version_str << endl
       << "NVM_VERSION = " << __NVM_VERSION__ << endl
       << "Time of the last record: " << DateTime_str << endl
       << "\n========== THE LAST EXEC_STATE ===========" << endl
       << " cmd_line:          ";

    os << endl    
       << " exec_point:        " << ExecContext.execPoint << endl
       << " exec_resume_point: " << ExecContext.execResumePoint << endl
       << " completed_points:  " << ExecContext.completedPoints << endl 
       << " exec_state:        " << ExecStateNames[ExecContext.execState] << endl
       << "\n===== FLAGS =====" << endl
       << "\tAdcCalibrated = " << AdcCalibrated << endl
       << "\tVrefCalibrated = " << VrefCalibrated << endl
       << "\tResCalibrated = " << ResCalibrated << endl
       << "\tRefLevelCalibrated = " << RefLevelCalibrated << " (VIH, VIL, FV, VTT)" << endl
       << "\tCmpLevelsCalibrated = " << CmpLevelsCalibrated
       << " (VOH, VOL, VOH_PPMU, VOL_PPMU)" << endl
       << "\tDrvLevelsCalibrated = " << DrvLevelsCalibrated
       << " (VCL, VCH)" << endl
       << "\tPpmuMVCalibrated = " << PpmuMVCalibrated << endl
       << "\tPpmuFICalibrated = " << PpmuFICalibrated << endl
       << "\tPpmuMICalibrated = " << PpmuMICalibrated << endl
       << "\tPpmuMICmrrCalibrated = " << PpmuMICmrrCalibrated << endl
       << "\tPipelineCalibrated = " << PipelineCalibrated << endl
       << "\tMonitorCalibrated = " << MonitorCalibrated << endl
       << "\tGainOfsDacCalibrated = " << GainOfsDacCalibrated << endl
       << "\tPerChnlPathResistanceSet = " << PerChnlPathResistanceSet << endl

       << endl << endl << "===== ADC CAL VALUES =====" << endl
       << "\tGain = " << AdcGainCor.cor_val << "\t\tOffset = " << AdcOffsetCor.cor_val << endl

       << "===== VREF CAL VALUES =====" << endl
       << "\tGain = " << VrefGainCor.cor_val << "\t\tOffset = " << VrefOffsetCor.cor_val << endl

       << endl << "===== CALIRATION RESISTORS VALUES (in Ohm) =====" << endl;
    for (i=0; i<8; i++) {
        os << "R[" << i << "] = " << CalRes[i] << endl;
    }

    os << endl << "===== DRIVER (& PPMU) CAL GAIN & OFFSET VALUES (in HEX) =====" << endl;
    os << setw(3) << right << "CH#" 
       << setw(12) << right << "VIH    " << setw(12) << right << "VIL    "
       << setw(12) << right << "VTT    " << setw(12) << right << "FV     " << setw(12) << right << "FV16   "
       << setw(12) << right << "VCL    " << setw(12) << right << "VCH    " << endl
       << setw(3) << " "
       << setw(6) << right << "GAIN " << setw(6) << right << "OFFSET"
       << setw(6) << right << "GAIN " << setw(6) << right << "OFFSET"
       << setw(6) << right << "GAIN " << setw(6) << right << "OFFSET"
       << setw(6) << right << "GAIN " << setw(6) << right << "OFFSET"
       << setw(6) << right << "GAIN " << setw(6) << right << "OFFSET"
       << setw(6) << right << "GAIN " << setw(6) << right << "OFFSET"
       << setw(6) << right << "GAIN " << setw(6) << right << "OFFSET" << endl
       << "==========================================================================="
       << endl;
    for (ch = 0; ch < NUM_CH_D96; ch++) {
        os << setw(3) << right << dec << ch
           << setw(6) << right << hex << LevelGainCor  [ch][Level_VIH].cor_val
           << setw(6) << right << hex << LevelOffsetCor[ch][Level_VIH].cor_val
           << setw(6) << right << hex << LevelGainCor  [ch][Level_VIL].cor_val
           << setw(6) << right << hex << LevelOffsetCor[ch][Level_VIL].cor_val
           << setw(6) << right << hex << LevelGainCor  [ch][Level_VTT].cor_val
           << setw(6) << right << hex << LevelOffsetCor[ch][Level_VTT].cor_val
           << setw(6) << right << hex << LevelGainCor  [ch][Level_V_VForce].cor_val
           << setw(6) << right << hex << LevelOffsetCor[ch][Level_V_VForce].cor_val
           << setw(6) << right << hex << LevelFV16GainCor  [ch].cor_val
           << setw(6) << right << hex << LevelFV16OffsetCor[ch].cor_val
           << setw(6) << right << hex << LevelGainCor  [ch][Level_V_ClampLo].cor_val
           << setw(6) << right << hex << LevelOffsetCor[ch][Level_V_ClampLo].cor_val
           << setw(6) << right << hex << LevelGainCor  [ch][Level_V_ClampHi].cor_val
           << setw(6) << right << hex << LevelOffsetCor[ch][Level_V_ClampHi].cor_val 
           << endl;
    }

    os << endl << "===== COMPARATOR (& PPMU) CAL GAIN & OFFSET VALUES (in HEX) =====" << endl;
    os << setw(3) << right << "CH#"
       << setw(12) << right << "VOH    " << setw(12) << right << "VOL    "
       << setw(12) << right << "VOH_PPMU  " << setw(12) << right << "VOL_PPMU  " << endl
       << setw(3) << " "
       << setw(6) << right << "GAIN " << setw(6) << right << "OFFSET"
       << setw(6) << right << "GAIN " << setw(6) << right << "OFFSET"
       << setw(6) << right << "GAIN " << setw(6) << right << "OFFSET"
       << setw(6) << right << "GAIN " << setw(6) << right << "OFFSET" << endl
       << "===================================================" << endl;
    for (ch=0; ch<NUM_CH_D96; ch++) {
        os << setw(3) << right << dec << ch
           << setw(6) << right << hex << LevelGainCor  [ch][Level_VOH].cor_val
           << setw(6) << right << hex << LevelOffsetCor[ch][Level_VOH].cor_val
           << setw(6) << right << hex << LevelGainCor  [ch][Level_VOL].cor_val
           << setw(6) << right << hex << LevelOffsetCor[ch][Level_VOL].cor_val
           << setw(6) << right << hex << LevelGainCor  [ch][Level_VOH_PPMU].cor_val
           << setw(6) << right << hex << LevelOffsetCor[ch][Level_VOH_PPMU].cor_val
           << setw(6) << right << hex << LevelGainCor  [ch][Level_VOL_PPMU].cor_val
           << setw(6) << right << hex << LevelOffsetCor[ch][Level_VOL_PPMU].cor_val 
           << endl;
    }
    // PipelineCal
    os << endl << "====== CHAN PipelineCal(vernier (dly10) value is in HEX) =======" << endl;
    os << setw(3) << right << "CH#"
       << setw(20) << right << " CalValue (clk10_dly)" << setw(17) << right << " num_gates_2p5ns"
       << setw(17) << right << " num_gates_posPW" << setw(6) << right << "valid" << endl
        <<         "================================================================" << endl;
    for (ch=0; ch<NUM_CH_D96; ch++) {
        os << setw(3) << right << dec << ch
           << setw(20) << right << hex << F_CLK10_CLK2P5_Chan[ch].cal_value
           << setw(17) << right << hex << F_CLK10_CLK2P5_Chan[ch].num_gates_2p5ns
           << setw(17) << right << hex << F_CLK10_CLK2P5_Chan[ch].num_gates_posPW
           << setw(6) << right << hex << F_CLK10_CLK2P5_Chan[ch].valid << endl;
    }
    os << endl << "====== UTIL PipelineCal(vernier (dly10) value is in HEX) =======" << endl;
    os << setw(3) << right << "CH#"
       << setw(20) << right << " CalValue (clk10_dly)" << setw(17) << right << " num_gates_2p5ns"
       << setw(17) << right << " num_gates_posPW" << setw(6) << right << "valid" << endl
       <<         "================================================================" << endl;
    for (ch=0; ch<2*N_OMNI_UTCHNL; ch++) {
        os << setw(3) << right << dec << ch
           << setw(20) << right << hex << F_CLK10_CLK2P5_Chan[ch].cal_value
           << setw(17) << right << hex << F_CLK10_CLK2P5_Chan[ch].num_gates_2p5ns
           << setw(17) << right << hex << F_CLK10_CLK2P5_Chan[ch].num_gates_posPW
           << setw(6) << right << hex << F_CLK10_CLK2P5_Chan[ch].valid << endl;
    }

    // Ppmu MV cal
    os << endl << "===== PPMU MV CAL GAIN & OFFSET VALUES =====" << endl;
    os << setw(3) << right << "CH#"
       << setw(12) << right << "GAIN " << setw(12) << right << "OFFSET" << endl
       << "===============================" << endl;
    for (ch=0; ch<NUM_CH_D96; ch++) {
        os << setw(3) << right << dec << ch
           << setw(4) << right << " " << setw(10) << left << PpmuMVGainCor[ch].cor_val
           << setw(4) << right << " " << setw(10) << left << PpmuMVOffsetCor[ch].cor_val << endl;
    }

    // Ppmu FI cal
    os << endl << "===== PPMU FI CAL GAIN & OFFSET VALUES (in HEX) =====" << endl;
    os << setw(3) << right << "CH#";
    for (ir=0; ir<NUM_IR; ir++) {
        os << setw(6) << right << "    IR" << dec << ir << "   ";
    }
    os << endl << setw(3) << " ";
    for (ir=0; ir<NUM_IR; ir++) {
        os << setw(5) << right << " GAIN" << setw(5) << right << "OFFS";
    }
    os << endl <<
    "==================================================================================="
        << endl;
    for (ch=0; ch<NUM_CH_D96; ch++) {
        os << setw(3) << right << dec << ch;
        for (ir=0; ir<NUM_IR; ir++) {
            os << setw(5) << right << hex << PpmuFIGainCor  [ch][ir].cor_val
               << setw(5) << right << hex << PpmuFIOffsetCor[ch][ir].cor_val;
        }
        os << endl;
    }

    // Ppmu MI cal
    os << endl << 
    "================================= PPMU MI CAL GAIN, OFFSET [uA] & CMRR_GAIN VALUES ================================================" << endl;
    os << setw(3) << right << "CH#";
    for (ir=0; ir<NUM_IR; ir++) {
        os << setw(8) << right << "      IR" << dec << ir << "      ";
    }
    os << setw(7) << right << "   IRx" << endl << setw(2) << " ";
    for (ir=0; ir<NUM_IR; ir++) {
        os << setw(6) << right << "  GAIN" << setw(9) << right << "     OFFS";
    }
    os << setw(6) << right << "  CMRR*e-6" << endl <<
    "==================================================================================================================================="
        << endl;
    for (ch=0; ch<NUM_CH_D96; ch++) {
        os << setw(3) << right << dec << ch << fixed;
        for (ir=0; ir<NUM_IR; ir++) {
            os << setw(6) << right << setprecision(3) << PpmuMIGainCor  [ch][ir].cor_val
               << setw(9) << right << setprecision(3) << PpmuMIOffsetCor[ch][ir].cor_val*1e6;
        }
        os << " " << setprecision(4) << setw(7) << right << PpmuMICmrr[ch].cor_val*1e6 << endl;
    }

    // Ppmu VOH Comparator MI cal
    os << endl << 
    "================================= PPMU VOH Comparator MI CAL GAIN, OFFSET [V] VALUES =====================================" << endl;
    os << setw(3) << right << "CH#";
    for (ir=0; ir<NUM_IR; ir++) {
        os << setw(8) << right << "      IR" << dec << ir << "      ";
    }
    os << endl;
    os << "  ";
    for (ir=0; ir<NUM_IR; ir++) {
        os << setw(6) << right << "  GAIN" << setw(9) << right << "     OFFS";
    }
    os << endl <<
    "==========================================================================================================================="
        << endl;
    for (ch=0; ch<NUM_CH_D96; ch++) {
        os << setw(3) << right << dec << ch << fixed;
        for (ir=0; ir<NUM_IR; ir++) {
            // VOH cal values
            os << setw(6) << right << setprecision(3) << PpmuMIGainVohCor  [ch][ir].cor_val
               << setw(9) << right << setprecision(3) << PpmuMIOffsetVohCor[ch][ir].cor_val*1;
        }
        os << endl;
    }


    os << endl << 
    "================================= PPMU VOL Comparator MI CAL GAIN, OFFSET [V] VALUES =====================================" << endl;
    os << setw(3) << right << "CH#";
    for (ir=0; ir<NUM_IR; ir++) {
        os << setw(8) << right << "      IR" << dec << ir << "      ";
    }
    os << endl;
    os << "  ";    
    for (ir=0; ir<NUM_IR; ir++) {
        os << setw(6) << right << "  GAIN" << setw(9) << right << "     OFFS";
    }
    os << endl <<
    "==========================================================================================================================="
        << endl;
    for (ch=0; ch<NUM_CH_D96; ch++) {
        os << setw(3) << right << dec << ch << fixed;
        for (ir=0; ir<NUM_IR; ir++) {
            // VOL cal values
            os << setw(6) << right << setprecision(3) << PpmuMIGainVolCor  [ch][ir].cor_val
               << setw(9) << right << setprecision(3) << PpmuMIOffsetVolCor[ch][ir].cor_val*1;
        }
        os << endl;
    }

    os << endl << 
          "============================================ INTERNAL RESISTANCE VALUES ===================================================" << endl;
    os << setw(3) << right << "CH#";
    os << setw(12) << right << "DUT Path";
    os << setw(12) << right << "Ext Force";
    os << setw(12) << right << "Ext Sense";
    os << setw(12) << right << "SV";
    os << endl;
    os << "===========================================================================================================================" << endl;
    for (ch=0; ch<NUM_CH_D96; ch++) {
        os << setw(3) << right << dec << ch << fixed;
        os << setw(12) << right << setprecision(2) << PerChnlPathResistance[ch];
        os << setw(12) << right << setprecision(2) << ext_force_resistance[ch];
        os << setw(12) << right << setprecision(2) << ext_sense_resistance[ch];
        os << setw(12) << right << setprecision(2) << sv_resistance[ch];
        os << endl;
    }

    os << endl << 
          "============================================== MONITOR OUTPUT VALUES ===============================================" << endl;
    os << setw(4) << right << "Chip";
    os << setw(12) << right << "Mon Gain";
    os << setw(12) << right << "Mon Offset";
    os << endl;
    os << "====================================================================================================================" << endl;
    for (ch=0; ch<NUM_CH_D96/2; ch++) {
        os << setw(4) << right << dec << ch << fixed;
        os << setw(12) << right << setprecision(6) << MonitorGainCor[ch].cor_val;
        os << setw(12) << right << setprecision(6) << MonitorOffsetCor[ch].cor_val;
        os << endl;
    }


    os << endl << 
          "============================================== GAIN/OFFSET DAC VALUES ==============================================" << endl;
    os << setw(4) << right << "Chip";
    os << setw(8) << right << "Segment";
    os << setw(14) << right << "Gain DAC Gain";
    os << setw(16) << right << "Gain DAC Offset";
    os << setw(13) << right << "Ofs DAC Gain";
    os << setw(15) << right << "Ofs DAC Offset";
    os << endl;
    os << "====================================================================================================================" << endl;
    for (ch=0; ch<NUM_CH_D96/2; ch++) {
        for (unsigned segment=0; segment<4; segment++) {
           os << setw(4) << right << dec << ch ;
           os << setw(8) << right << dec << segment << fixed;
           os << setw(14) << right << setprecision(6) << GainDacGainCor[ch].cor_val[segment];
           os << setw(16) << right << setprecision(6) << GainDacOffsetCor[ch].cor_val[segment];
           os << setw(13) << right << setprecision(6) << OffsetDacGainCor[ch].cor_val[segment];
           os << setw(15) << right << setprecision(6) << OffsetDacOffsetCor[ch].cor_val[segment];
           os << endl;
        }
    }

    return os.str();
}

//-------------------------------------------------------------------
static
 struct SLevels {
   pate::Level_Type level;
   const char *name;}
 Levels[] =
   {{Level_VIH,  "VIH"}  , {Level_VIL,  "VIL"}, {Level_VTT,   "VT" },
    {Level_VOH,  "VOH"}, {Level_VOL,  "VOL"},
    {Level_VOH_PPMU,  "VOHP"}, {Level_VOL_PPMU,  "VOLP"},
    {Level_V_VForce,  "FV" }, {Level_V_IForce,   "FI" },
    {Level_V_ClampHi,  "CLH"}, {Level_V_ClampLo,  "CLL"} };

//-------------------------------------------------------------------
string CSCSDPIN96Nvm::disp_cor_val_lvl_statistic()
{
  //csc::UINT16 g_cor, g_min, g_max, g_avg, o_cor, o_min, o_max, o_avg;
  //int g_sum, o_sum, i, ir;
  int lvl;
static stringstream os;
    // display staistic for correction values (gain,offset):min/avg/max per level
    os << endl
       << "========== LEVELS CORRECTION GAIN & OFFSET VALUES STATISTIC ===========" << endl
       << setw(5) << left << "LVL"
       << setw(15) << left << "     GAIN" << " " << setw(15) << left << "     OFFSET"
       << setw(12) << left << "  DIAG(G/O)" << setw(12) << left << "  CAL(G/O)"
       << setw(12) << left << "  VER(G/O)" << endl
       << setw(5) << left << ""
       << setw(15) << left << " min  avg  max" << " "
       << setw(15) << left << " min  avg  max"
       << setw(12) << left << " run   pass" << setw(12) << left << " run   pass"
       << setw(12) << left << " run   pass" << endl
       << "======================================================================="
       << endl;
    for (lvl = Level_First; lvl < NUM_LEVEL; lvl++) {
        if (lvl == Level_V_IForce)      continue;
        os << setw(5) << left << Levels[lvl].name
        << hex << setw(5) << left << LevelSummary[lvl].gain.cor_val_min
        << hex << setw(5) << left << LevelSummary[lvl].gain.cor_val_avg
        << hex << setw(5) << left << LevelSummary[lvl].gain.cor_val_max << " "
        << hex << setw(5) << left << LevelSummary[lvl].offset.cor_val_min
        << hex << setw(5) << left << LevelSummary[lvl].offset.cor_val_avg
        << hex << setw(5) << left << LevelSummary[lvl].offset.cor_val_max 
        << dec << setw(2) << right << LevelSummary[lvl].gain.run_pass.diag.run_cnt << "/"
        << dec << setw(2) << right << LevelSummary[lvl].offset.run_pass.diag.run_cnt << " "
        << dec << setw(2) << right << LevelSummary[lvl].gain.run_pass.diag.pass_cnt << "/"
        << dec << setw(2) << right << LevelSummary[lvl].offset.run_pass.diag.pass_cnt << " "
        << dec << setw(2) << right << LevelSummary[lvl].gain.run_pass.cal.run_cnt << "/"
        << dec << setw(2) << right << LevelSummary[lvl].offset.run_pass.cal.run_cnt << " "
        << dec << setw(2) << right << LevelSummary[lvl].gain.run_pass.cal.pass_cnt << "/"
        << dec << setw(2) << right << LevelSummary[lvl].offset.run_pass.cal.pass_cnt << " "
        << dec << setw(2) << right << LevelSummary[lvl].gain.run_pass.ver.run_cnt << "/"
        << dec << setw(2) << right << LevelSummary[lvl].offset.run_pass.ver.run_cnt << " "
        << dec << setw(2) << right << LevelSummary[lvl].gain.run_pass.ver.pass_cnt << "/"
        << dec << setw(2) << right << LevelSummary[lvl].offset.run_pass.ver.pass_cnt
        << endl;
    }
    // display the statistic among all levels
    os << endl << setw(5) << left << "all:"
        << hex << setw(5) << left << LevelSummaryAll.gain.cor_val_min
        << hex << setw(5) << left << LevelSummaryAll.gain.cor_val_avg
        << hex << setw(5) << left << LevelSummaryAll.gain.cor_val_max << " "
        << hex << setw(5) << left << LevelSummaryAll.offset.cor_val_min
        << hex << setw(5) << left << LevelSummaryAll.offset.cor_val_avg
        << hex << setw(5) << left << LevelSummaryAll.offset.cor_val_max 
        << dec << setw(2) << right << LevelSummaryAll.gain.run_pass.diag.run_cnt << "/"
        << dec << setw(2) << right << LevelSummaryAll.offset.run_pass.diag.run_cnt << " "
        << dec << setw(2) << right << LevelSummaryAll.gain.run_pass.diag.pass_cnt << "/"
        << dec << setw(2) << right << LevelSummaryAll.offset.run_pass.diag.pass_cnt << " "
        << dec << setw(2) << right << LevelSummaryAll.gain.run_pass.cal.run_cnt << "/"
        << dec << setw(2) << right << LevelSummaryAll.offset.run_pass.cal.run_cnt << " "
        << dec << setw(2) << right << LevelSummaryAll.gain.run_pass.cal.pass_cnt << "/"
        << dec << setw(2) << right << LevelSummaryAll.offset.run_pass.cal.pass_cnt << " "
        << dec << setw(2) << right << LevelSummaryAll.gain.run_pass.ver.run_cnt << "/"
        << dec << setw(2) << right << LevelSummaryAll.offset.run_pass.ver.run_cnt << " "
        << dec << setw(2) << right << LevelSummaryAll.gain.run_pass.ver.pass_cnt << "/"
        << dec << setw(2) << right << LevelSummaryAll.offset.run_pass.ver.pass_cnt
        << endl;

    return os.str();
}

//-------------------------------------------------------------------
string CSCSDPIN96Nvm::disp_cor_val_FI_statistic()
{
  //csc::UINT16 g_cor, g_min, g_max, g_avg, o_cor, o_min, o_max, o_avg;
  //int g_sum, o_sum, i;
  int ir;
static stringstream os;
    // display staistic for PMU FI correction value (gain,offset):min/avg/max per current range
    os << endl
       << "========== PMU FI CORRECTION GAIN & OFFSET VALUES STATISTIC ==========="
       << endl << setw(5) << left << "FIRx"
       << setw(15) << left << "     GAIN" << " " << setw(15) << left << "     OFFSET"
       << setw(12) << left << "  DIAG(G/O)" << setw(12) << left << "  CAL(G/O)"
       << setw(12) << left << "  VER(G/O)" << endl
       << setw(5) << left << ""
       << setw(15) << left << " min  avg  max" << " "
       << setw(15) << left << " min  avg  max"
       << setw(12) << left << " run   pass" << setw(12) << left << " run   pass"
       << setw(12) << left << " run   pass" << endl
       << "======================================================================="
       << endl;
    for (ir = 0; ir < NUM_IR; ir++) {
        os << setw(3) << left << "FIR" << dec << ir << " "
        << hex << setw(5) << left << FI_Summary[ir].gain.cor_val_min
        << hex << setw(5) << left << FI_Summary[ir].gain.cor_val_avg
        << hex << setw(5) << left << FI_Summary[ir].gain.cor_val_max << " "
        << hex << setw(5) << left << FI_Summary[ir].offset.cor_val_min
        << hex << setw(5) << left << FI_Summary[ir].offset.cor_val_avg
        << hex << setw(5) << left << FI_Summary[ir].offset.cor_val_max 
        << dec << setw(2) << right << FI_Summary[ir].gain.run_pass.diag.run_cnt << "/"
        << dec << setw(2) << right << FI_Summary[ir].offset.run_pass.diag.run_cnt << " "
        << dec << setw(2) << right << FI_Summary[ir].gain.run_pass.diag.pass_cnt << "/"
        << dec << setw(2) << right << FI_Summary[ir].offset.run_pass.diag.pass_cnt << " "
        << dec << setw(2) << right << FI_Summary[ir].gain.run_pass.cal.run_cnt << "/"
        << dec << setw(2) << right << FI_Summary[ir].offset.run_pass.cal.run_cnt << " "
        << dec << setw(2) << right << FI_Summary[ir].gain.run_pass.cal.pass_cnt << "/"
        << dec << setw(2) << right << FI_Summary[ir].offset.run_pass.cal.pass_cnt << " "
        << dec << setw(2) << right << FI_Summary[ir].gain.run_pass.ver.run_cnt << "/"
        << dec << setw(2) << right << FI_Summary[ir].offset.run_pass.ver.run_cnt << " "
        << dec << setw(2) << right << FI_Summary[ir].gain.run_pass.ver.pass_cnt << "/"
        << dec << setw(2) << right << FI_Summary[ir].offset.run_pass.ver.pass_cnt
        << endl;
    }
    // display the statistic among all current ranges
    os << endl << setw(4) << left << "all: "
        << hex << setw(5) << left << FI_SummaryAll.gain.cor_val_min
        << hex << setw(5) << left << FI_SummaryAll.gain.cor_val_avg
        << hex << setw(5) << left << FI_SummaryAll.gain.cor_val_max << " "
        << hex << setw(5) << left << FI_SummaryAll.offset.cor_val_min
        << hex << setw(5) << left << FI_SummaryAll.offset.cor_val_avg
        << hex << setw(5) << left << FI_SummaryAll.offset.cor_val_max 
        << dec << setw(2) << right << FI_SummaryAll.gain.run_pass.diag.run_cnt << "/"
        << dec << setw(2) << right << FI_SummaryAll.offset.run_pass.diag.run_cnt << " "
        << dec << setw(2) << right << FI_SummaryAll.gain.run_pass.diag.pass_cnt << "/"
        << dec << setw(2) << right << FI_SummaryAll.offset.run_pass.diag.pass_cnt << " "
        << dec << setw(2) << right << FI_SummaryAll.gain.run_pass.cal.run_cnt << "/"
        << dec << setw(2) << right << FI_SummaryAll.offset.run_pass.cal.run_cnt << " "
        << dec << setw(2) << right << FI_SummaryAll.gain.run_pass.cal.pass_cnt << "/"
        << dec << setw(2) << right << FI_SummaryAll.offset.run_pass.cal.pass_cnt << " "
        << dec << setw(2) << right << FI_SummaryAll.gain.run_pass.ver.run_cnt << "/"
        << dec << setw(2) << right << FI_SummaryAll.offset.run_pass.ver.run_cnt << " "
        << dec << setw(2) << right << FI_SummaryAll.gain.run_pass.ver.pass_cnt << "/"
        << dec << setw(2) << right << FI_SummaryAll.offset.run_pass.ver.pass_cnt
        << endl;
    return os.str();
}

//-------------------------------------------------------------------
string CSCSDPIN96Nvm::disp_cor_val_MI_statistic()
{
  //csc::UINT16 g_cor, g_min, g_max, g_avg, o_cor, o_min, o_max, o_avg;
  //int g_sum, o_sum, i;
int ir;
static stringstream os;
    // display staistic for PMU MI correction value (gain,offset):min/avg/max per current range

    os << endl
       << "========== PMU MI CORRECTION GAIN & OFFSET VALUES STATISTIC ==========="
       << endl << setw(5) << left << "MIRx"
       << setw(15) << left << "     GAIN" << " " << setw(15) << left << " OFFSET[mA]"
       << setw(12) << left << "  DIAG(G/O)" << setw(12) << left << "  CAL(G/O)"
       << setw(12) << left << "  VER(G/O)" << endl
       << setw(5) << left << ""
       << setw(15) << left << " min  avg  max" << " "
       << setw(15) << left << " min  avg  max"
       << setw(12) << left << " run   pass" << setw(12) << left << " run   pass"
       << setw(12) << left << " run   pass" << endl
       << "======================================================================="
       << endl << fixed;  
    for (ir = 0; ir < NUM_IR; ir++) {
        os << setw(3) << left << "MIR" << dec << ir << " " << setprecision(2)
        << setw(5) << left << MI_Summary[ir].gain.cor_val_min
        << setw(5) << left << MI_Summary[ir].gain.cor_val_avg
        << setw(5) << left << MI_Summary[ir].gain.cor_val_max << " " << setprecision(1)
        << setw(5) << left << MI_Summary[ir].offset.cor_val_min * 1e3
        << setw(5) << left << MI_Summary[ir].offset.cor_val_avg * 1e3
        << setw(5) << left << MI_Summary[ir].offset.cor_val_max * 1e3
        << dec << setw(2) << right << MI_Summary[ir].gain.run_pass.diag.run_cnt << "/"
        << dec << setw(2) << right << MI_Summary[ir].offset.run_pass.diag.run_cnt << " "
        << dec << setw(2) << right << MI_Summary[ir].gain.run_pass.diag.pass_cnt << "/"
        << dec << setw(2) << right << MI_Summary[ir].offset.run_pass.diag.pass_cnt << " "
        << dec << setw(2) << right << MI_Summary[ir].gain.run_pass.cal.run_cnt << "/"
        << dec << setw(2) << right << MI_Summary[ir].offset.run_pass.cal.run_cnt << " "
        << dec << setw(2) << right << MI_Summary[ir].gain.run_pass.cal.pass_cnt << "/"
        << dec << setw(2) << right << MI_Summary[ir].offset.run_pass.cal.pass_cnt << " "
        << dec << setw(2) << right << MI_Summary[ir].gain.run_pass.ver.run_cnt << "/"
        << dec << setw(2) << right << MI_Summary[ir].offset.run_pass.ver.run_cnt << " "
        << dec << setw(2) << right << MI_Summary[ir].gain.run_pass.ver.pass_cnt << "/"
        << dec << setw(2) << right << MI_Summary[ir].offset.run_pass.ver.pass_cnt
        << endl;
    }
    // display the statistic among all current ranges
    os << endl << setw(4) << left << "all: " << fixed  << setprecision(2)
        << setw(5) << left << MI_SummaryAll.gain.cor_val_min
        << setw(5) << left << MI_SummaryAll.gain.cor_val_avg
        << setw(5) << left << MI_SummaryAll.gain.cor_val_max << " " << setprecision(1)
        << setw(5) << left << MI_SummaryAll.offset.cor_val_min * 1e3
        << setw(5) << left << MI_SummaryAll.offset.cor_val_avg * 1e3
        << setw(5) << left << MI_SummaryAll.offset.cor_val_max * 1e3
        << dec << setw(2) << right << MI_SummaryAll.gain.run_pass.diag.run_cnt << "/"
        << dec << setw(2) << right << MI_SummaryAll.offset.run_pass.diag.run_cnt << " "
        << dec << setw(2) << right << MI_SummaryAll.gain.run_pass.diag.pass_cnt << "/"
        << dec << setw(2) << right << MI_SummaryAll.offset.run_pass.diag.pass_cnt << " "
        << dec << setw(2) << right << MI_SummaryAll.gain.run_pass.cal.run_cnt << "/"
        << dec << setw(2) << right << MI_SummaryAll.offset.run_pass.cal.run_cnt << " "
        << dec << setw(2) << right << MI_SummaryAll.gain.run_pass.cal.pass_cnt << "/"
        << dec << setw(2) << right << MI_SummaryAll.offset.run_pass.cal.pass_cnt << " "
        << dec << setw(2) << right << MI_SummaryAll.gain.run_pass.ver.run_cnt << "/"
        << dec << setw(2) << right << MI_SummaryAll.offset.run_pass.ver.run_cnt << " "
        << dec << setw(2) << right << MI_SummaryAll.gain.run_pass.ver.pass_cnt << "/"
        << dec << setw(2) << right << MI_SummaryAll.offset.run_pass.ver.pass_cnt
        << endl;
    return os.str();

}

//-------------------------------------------------------------------
string CSCSDPIN96Nvm::disp_cor_val_MI_Comp_statistic()
{
  //csc::UINT16 g_cor, g_min, g_max, g_avg, o_cor, o_min, o_max, o_avg;
  //int g_sum, o_sum, i;
int ir;
static stringstream os;
    // display staistic for PMU MI correction value (gain,offset):min/avg/max per current range


    os << endl
       << "====== PMU Comparator MI CORRECTION GAIN & OFFSET VALUES STATISTIC ======="
       << endl << setw(5) << left << "MIRx"
       << setw(15) << left << "     GAIN" << " " << setw(15) << left << " OFFSET[mA]"
       << setw(12) << left << "  DIAG(G/O)" << setw(12) << left << "  CAL(G/O)"
       << setw(12) << left << "  VER(G/O)" << endl
       << setw(5) << left << ""
       << setw(15) << left << " min  avg  max" << " "
       << setw(15) << left << " min  avg  max"
       << setw(12) << left << " run   pass" << setw(12) << left << " run   pass"
       << setw(12) << left << " run   pass" << endl
       << "======================================================================="
       << endl << fixed;  
    for (ir = 0; ir < NUM_IR; ir++) {
        os << setw(3) << left << "MIR" << dec << ir << " " << setprecision(2)
        << setw(5) << left << MI_Comp_Summary[ir].gain.cor_val_min
        << setw(5) << left << MI_Comp_Summary[ir].gain.cor_val_avg
        << setw(5) << left << MI_Comp_Summary[ir].gain.cor_val_max << " " << setprecision(1)
        << setw(5) << left << MI_Comp_Summary[ir].offset.cor_val_min * 1e3
        << setw(5) << left << MI_Comp_Summary[ir].offset.cor_val_avg * 1e3
        << setw(5) << left << MI_Comp_Summary[ir].offset.cor_val_max * 1e3
        << dec << setw(2) << right << MI_Comp_Summary[ir].gain.run_pass.diag.run_cnt << "/"
        << dec << setw(2) << right << MI_Comp_Summary[ir].offset.run_pass.diag.run_cnt << " "
        << dec << setw(2) << right << MI_Comp_Summary[ir].gain.run_pass.diag.pass_cnt << "/"
        << dec << setw(2) << right << MI_Comp_Summary[ir].offset.run_pass.diag.pass_cnt << " "
        << dec << setw(2) << right << MI_Comp_Summary[ir].gain.run_pass.cal.run_cnt << "/"
        << dec << setw(2) << right << MI_Comp_Summary[ir].offset.run_pass.cal.run_cnt << " "
        << dec << setw(2) << right << MI_Comp_Summary[ir].gain.run_pass.cal.pass_cnt << "/"
        << dec << setw(2) << right << MI_Comp_Summary[ir].offset.run_pass.cal.pass_cnt << " "
        << dec << setw(2) << right << MI_Comp_Summary[ir].gain.run_pass.ver.run_cnt << "/"
        << dec << setw(2) << right << MI_Comp_Summary[ir].offset.run_pass.ver.run_cnt << " "
        << dec << setw(2) << right << MI_Comp_Summary[ir].gain.run_pass.ver.pass_cnt << "/"
        << dec << setw(2) << right << MI_Comp_Summary[ir].offset.run_pass.ver.pass_cnt
        << endl;
    }
    // display the statistic among all current ranges
    os << endl << setw(4) << left << "all: " << fixed  << setprecision(2)
        << setw(5) << left << MI_Comp_SummaryAll.gain.cor_val_min
        << setw(5) << left << MI_Comp_SummaryAll.gain.cor_val_avg
        << setw(5) << left << MI_Comp_SummaryAll.gain.cor_val_max << " " << setprecision(1)
        << setw(5) << left << MI_Comp_SummaryAll.offset.cor_val_min * 1e3
        << setw(5) << left << MI_Comp_SummaryAll.offset.cor_val_avg * 1e3
        << setw(5) << left << MI_Comp_SummaryAll.offset.cor_val_max * 1e3
        << dec << setw(2) << right << MI_Comp_SummaryAll.gain.run_pass.diag.run_cnt << "/"
        << dec << setw(2) << right << MI_Comp_SummaryAll.offset.run_pass.diag.run_cnt << " "
        << dec << setw(2) << right << MI_Comp_SummaryAll.gain.run_pass.diag.pass_cnt << "/"
        << dec << setw(2) << right << MI_Comp_SummaryAll.offset.run_pass.diag.pass_cnt << " "
        << dec << setw(2) << right << MI_Comp_SummaryAll.gain.run_pass.cal.run_cnt << "/"
        << dec << setw(2) << right << MI_Comp_SummaryAll.offset.run_pass.cal.run_cnt << " "
        << dec << setw(2) << right << MI_Comp_SummaryAll.gain.run_pass.cal.pass_cnt << "/"
        << dec << setw(2) << right << MI_Comp_SummaryAll.offset.run_pass.cal.pass_cnt << " "
        << dec << setw(2) << right << MI_Comp_SummaryAll.gain.run_pass.ver.run_cnt << "/"
        << dec << setw(2) << right << MI_Comp_SummaryAll.offset.run_pass.ver.run_cnt << " "
        << dec << setw(2) << right << MI_Comp_SummaryAll.gain.run_pass.ver.pass_cnt << "/"
        << dec << setw(2) << right << MI_Comp_SummaryAll.offset.run_pass.ver.pass_cnt
        << endl;
    return os.str();

}

//-------------------------------------------------------------------
string CSCSDPIN96Nvm::disp_cor_val_misc_statistic()
{
  //csc::UINT16 g_cor, g_min, g_max, g_avg, o_cor, o_min, o_max, o_avg;
  //int g_sum, o_sum, i, ir;
    stringstream os;
    // display staistic for PMU MI correction value (gain,offset):min/avg/max per current range


    os << endl
       << "=========== ADC CORRECTION GAIN & OFFSET VALUES STATISTIC ============="
       << endl << setw(5) << left << "ADC"
       << setw(15) << left << "     GAIN" << " " << setw(15) << left << " OFFSET[mV]"
       << setw(12) << left << "  DIAG(G/O)" << setw(12) << left << "  CAL(G/O)"
       << setw(12) << left << "  VER(G/O)" << endl
       << setw(5) << left << ""
       << setw(15) << left << " min  avg  max" << " "
       << setw(15) << left << " min  avg  max"
       << setw(12) << left << " run   pass" << setw(12) << left << " run   pass"
       << setw(12) << left << " run   pass" << endl
       << "======================================================================="
       << endl;
    // display the statistic
    os << setw(4) << left << "ADC: "
        << setw(3) << left << " "
        << setw(9) << left << ADC_SummaryAll.gain.cor_val_avg
        << setw(3) << left << " " << " "
        << setw(3) << left << " "
        << setw(9) << left << ADC_SummaryAll.offset.cor_val_avg * 1e3
        << setw(3) << left << " "
        << dec << setw(2) << right << ADC_SummaryAll.gain.run_pass.diag.run_cnt << "/"
        << dec << setw(2) << right << ADC_SummaryAll.offset.run_pass.diag.run_cnt << " "
        << dec << setw(2) << right << ADC_SummaryAll.gain.run_pass.diag.pass_cnt << "/"
        << dec << setw(2) << right << ADC_SummaryAll.offset.run_pass.diag.pass_cnt << " "
        << dec << setw(2) << right << ADC_SummaryAll.gain.run_pass.cal.run_cnt << "/"
        << dec << setw(2) << right << ADC_SummaryAll.offset.run_pass.cal.run_cnt << " "
        << dec << setw(2) << right << ADC_SummaryAll.gain.run_pass.cal.pass_cnt << "/"
        << dec << setw(2) << right << ADC_SummaryAll.offset.run_pass.cal.pass_cnt << " "
        << dec << setw(2) << right << ADC_SummaryAll.gain.run_pass.ver.run_cnt << "/"
        << dec << setw(2) << right << ADC_SummaryAll.offset.run_pass.ver.run_cnt << " "
        << dec << setw(2) << right << ADC_SummaryAll.gain.run_pass.ver.pass_cnt << "/"
        << dec << setw(2) << right << ADC_SummaryAll.offset.run_pass.ver.pass_cnt
        << endl;

    os << endl
       << "=========== DAC CORRECTION GAIN & OFFSET VALUES STATISTIC ============="
       << endl << setw(5) << left << "DAC"
       << setw(15) << left << "     GAIN" << " " << setw(15) << left << " OFFSET[mV]"
       << setw(12) << left << "  DIAG(G/O)" << setw(12) << left << "  CAL(G/O)"
       << setw(12) << left << "  VER(G/O)" << endl
       << setw(5) << left << ""
       << setw(15) << left << " min  avg  max" << " "
       << setw(15) << left << " min  avg  max"
       << setw(12) << left << " run   pass" << setw(12) << left << " run   pass"
       << setw(12) << left << " run   pass" << endl
       << "======================================================================="
       << endl;
    // display the statistic
    os << setw(4) << left << "DAC: "
        << setw(3) << left << " "
        << setw(9) << left << DAC_SummaryAll.gain.cor_val_avg
        << setw(3) << left << " " << " "
        << setw(3) << left << " "
        << setw(9) << left << DAC_SummaryAll.offset.cor_val_avg * 1e3
        << setw(3) << left << " "
        << dec << setw(2) << right << DAC_SummaryAll.gain.run_pass.diag.run_cnt << "/"
        << dec << setw(2) << right << DAC_SummaryAll.offset.run_pass.diag.run_cnt << " "
        << dec << setw(2) << right << DAC_SummaryAll.gain.run_pass.diag.pass_cnt << "/"
        << dec << setw(2) << right << DAC_SummaryAll.offset.run_pass.diag.pass_cnt << " "
        << dec << setw(2) << right << DAC_SummaryAll.gain.run_pass.cal.run_cnt << "/"
        << dec << setw(2) << right << DAC_SummaryAll.offset.run_pass.cal.run_cnt << " "
        << dec << setw(2) << right << DAC_SummaryAll.gain.run_pass.cal.pass_cnt << "/"
        << dec << setw(2) << right << DAC_SummaryAll.offset.run_pass.cal.pass_cnt << " "
        << dec << setw(2) << right << DAC_SummaryAll.gain.run_pass.ver.run_cnt << "/"
        << dec << setw(2) << right << DAC_SummaryAll.offset.run_pass.ver.run_cnt << " "
        << dec << setw(2) << right << DAC_SummaryAll.gain.run_pass.ver.pass_cnt << "/"
        << dec << setw(2) << right << DAC_SummaryAll.offset.run_pass.ver.pass_cnt
        << endl;

    os << endl
       << "============ PIPECAL CORRECTION VALUES (in HEX) STATISTIC ============="
       << endl << setw(5) << left << "PIPE"
       << setw(15) << left << "     OMNI_0" << " " << setw(15) << left << "     OMNI_1"
       << setw(12) << left << "  DIAG(0/1)" << setw(12) << left << "  CAL(0/1)"
       << setw(12) << left << "  VER(0/1)" << endl
       << setw(5) << left << ""
       << setw(15) << left << " min  avg  max" << " "
       << setw(15) << left << " min  avg  max"
       << setw(12) << left << " run   pass" << setw(12) << left << " run   pass"
       << setw(12) << left << " run   pass" << endl
       << "======================================================================="
       << endl;
    // display the statistic (OMNI0=>gain, OMNI1=>offset)
    os << setw(4) << left << "PIPE: "
        << hex << setw(5) << left << Omni_SummaryAll.gain.cor_val_min
        << hex << setw(5) << left << Omni_SummaryAll.gain.cor_val_avg
        << hex << setw(5) << left << Omni_SummaryAll.gain.cor_val_max << " "
        << hex << setw(5) << left << Omni_SummaryAll.offset.cor_val_min
        << hex << setw(5) << left << Omni_SummaryAll.offset.cor_val_avg
        << hex << setw(5) << left << Omni_SummaryAll.offset.cor_val_max
        << dec << setw(2) << right << Omni_SummaryAll.gain.run_pass.diag.run_cnt << "/"
        << dec << setw(2) << right << Omni_SummaryAll.offset.run_pass.diag.run_cnt << " "
        << dec << setw(2) << right << Omni_SummaryAll.gain.run_pass.diag.pass_cnt << "/"
        << dec << setw(2) << right << Omni_SummaryAll.offset.run_pass.diag.pass_cnt << " "
        << dec << setw(2) << right << Omni_SummaryAll.gain.run_pass.cal.run_cnt << "/"
        << dec << setw(2) << right << Omni_SummaryAll.offset.run_pass.cal.run_cnt << " "
        << dec << setw(2) << right << Omni_SummaryAll.gain.run_pass.cal.pass_cnt << "/"
        << dec << setw(2) << right << Omni_SummaryAll.offset.run_pass.cal.pass_cnt << " "
        << dec << setw(2) << right << Omni_SummaryAll.gain.run_pass.ver.run_cnt << "/"
        << dec << setw(2) << right << Omni_SummaryAll.offset.run_pass.ver.run_cnt << " "
        << dec << setw(2) << right << Omni_SummaryAll.gain.run_pass.ver.pass_cnt << "/"
        << dec << setw(2) << right << Omni_SummaryAll.offset.run_pass.ver.pass_cnt
        << endl;

    return os.str();
}

//-------------------------------------------------------------------
string CSCSDPIN96Nvm::disp_cor_val_statistic()
{
  //csc::UINT16 g_cor, g_min, g_max, g_avg, o_cor, o_min, o_max, o_avg;
  //int g_sum, o_sum, i, ir, lvl;
    stringstream os;

    os << "=======================================================" << endl
       << "Display Correction values statistic from" << endl
       << " file: " << m_fileName.c_str() << endl
       << "=======================================================" << endl;
    // display staistic for level correction values (gain,offset):min/avg/max per level
    string os2 = disp_cor_val_lvl_statistic();
    os << os2.c_str();

    // display staistic for PMU FI correction value (gain,offset):min/avg/max per current range
    string os3 = disp_cor_val_FI_statistic();
    os << os3.c_str();

    // display staistic for PMU MI correction value (gain,offset):min/avg/max per current range
    string os4 = disp_cor_val_MI_statistic();
    os << os4.c_str();

    // display staistic for PMU Comparator MI 
    string os4a = disp_cor_val_MI_Comp_statistic();
    os << os4a.c_str();

    // display misc (ADC, DAC and Pipecal) correction value (gain,offset):min/avg/max statistic 
    string os5 = disp_cor_val_misc_statistic();
    os << os5.c_str();

    return os.str();
}

//-------------------------------------------------------------------
string CSCSDPIN96Nvm::disp_errors_lvl_statistic()
{
  //csc::UINT16 g_cor, g_min, g_max, g_avg, o_cor, o_min, o_max, o_avg;
  //int g_sum, o_sum, i, ir;
  int lvl;
  stringstream os;
    // display staistic for correction values (gain,offset):min/avg/max per level
    os << endl
       << "============ LEVELS ERRORS VALUES (ACCURACY) STATISTIC =============" << endl
       << setw(5) << left << "LVL"
       << setw(27) << left << "---------- [mV] -----------" << " " 
       << setw(12) << left << "  DIAG(G/O)" << setw(12) << left << "  CAL(G/O)"
       << setw(12) << left << "  VER(G/O)" << endl
       << setw(5) << left << ""
       << setw(27) << left << "     min      avg      max" << " "
       << setw(12) << left << " run   pass" << setw(12) << left << " run   pass"
       << setw(12) << left << " run   pass" << endl
       << "===================================================================="
       << endl << fixed << setprecision(3);
    for (lvl = Level_First; lvl < NUM_LEVEL; lvl++) {
        if (lvl == Level_V_IForce)      continue;
        os << setw(5) << left << Levels[lvl].name
        << setw(9) << right << LevelSummary[lvl].errors_min * 1e3
        << setw(9) << right << LevelSummary[lvl].errors_avg * 1e3
        << setw(9) << right << LevelSummary[lvl].errors_max * 1e3 << " "
        << dec << setw(2) << right << LevelSummary[lvl].gain.run_pass.diag.run_cnt << "/"
        << dec << setw(2) << right << LevelSummary[lvl].offset.run_pass.diag.run_cnt << " "
        << dec << setw(2) << right << LevelSummary[lvl].gain.run_pass.diag.pass_cnt << "/"
        << dec << setw(2) << right << LevelSummary[lvl].offset.run_pass.diag.pass_cnt << " "
        << dec << setw(2) << right << LevelSummary[lvl].gain.run_pass.cal.run_cnt << "/"
        << dec << setw(2) << right << LevelSummary[lvl].offset.run_pass.cal.run_cnt << " "
        << dec << setw(2) << right << LevelSummary[lvl].gain.run_pass.cal.pass_cnt << "/"
        << dec << setw(2) << right << LevelSummary[lvl].offset.run_pass.cal.pass_cnt << " "
        << dec << setw(2) << right << LevelSummary[lvl].gain.run_pass.ver.run_cnt << "/"
        << dec << setw(2) << right << LevelSummary[lvl].offset.run_pass.ver.run_cnt << " "
        << dec << setw(2) << right << LevelSummary[lvl].gain.run_pass.ver.pass_cnt << "/"
        << dec << setw(2) << right << LevelSummary[lvl].offset.run_pass.ver.pass_cnt
        << endl;
    }
    // display the statistic among all levels
    os << endl << setw(5) << left << "all:"
        << setw(9) << right << LevelSummaryAll.errors_min * 1e3
        << setw(9) << right << LevelSummaryAll.errors_avg * 1e3
        << setw(9) << right << LevelSummaryAll.errors_max * 1e3 << " "
        << dec << setw(2) << right << LevelSummaryAll.gain.run_pass.diag.run_cnt << "/"
        << dec << setw(2) << right << LevelSummaryAll.offset.run_pass.diag.run_cnt << " "
        << dec << setw(2) << right << LevelSummaryAll.gain.run_pass.diag.pass_cnt << "/"
        << dec << setw(2) << right << LevelSummaryAll.offset.run_pass.diag.pass_cnt << " "
        << dec << setw(2) << right << LevelSummaryAll.gain.run_pass.cal.run_cnt << "/"
        << dec << setw(2) << right << LevelSummaryAll.offset.run_pass.cal.run_cnt << " "
        << dec << setw(2) << right << LevelSummaryAll.gain.run_pass.cal.pass_cnt << "/"
        << dec << setw(2) << right << LevelSummaryAll.offset.run_pass.cal.pass_cnt << " "
        << dec << setw(2) << right << LevelSummaryAll.gain.run_pass.ver.run_cnt << "/"
        << dec << setw(2) << right << LevelSummaryAll.offset.run_pass.ver.run_cnt << " "
        << dec << setw(2) << right << LevelSummaryAll.gain.run_pass.ver.pass_cnt << "/"
        << dec << setw(2) << right << LevelSummaryAll.offset.run_pass.ver.pass_cnt
        << endl;

    return os.str();
}

// Return a string showing the units of measure (e.g. nA, uA, or mA) for the
// specified current range.
// If you modify this function, be sure to change getUnitsScale also.
string CSCSDPIN96Nvm::getUnitsString(unsigned int cal_item)
{
    switch (cal_item) {
    case CAL_ITEM_Level_VIH:
    case CAL_ITEM_Level_VIL:  
    case CAL_ITEM_Level_VTT:
    case CAL_ITEM_Level_VOH: 
    case CAL_ITEM_Level_VOL:
    case CAL_ITEM_Level_VOH_PPMU: 
    case CAL_ITEM_Level_VOL_PPMU:
    case CAL_ITEM_Level_V_VForce: 
    case CAL_ITEM_Level_V_IForce:
    case CAL_ITEM_Level_V_ClampHi: 
    case CAL_ITEM_Level_V_ClampLo:
    case CAL_ITEM_Level_MV:
    case CAL_ITEM_Level_V_VForce16: 
    case CAL_ITEM_ADC:
    case CAL_ITEM_DAC:
       // Errors are normally reported in milliVolts for all of the above.
       return("mV");
       break;

    case CAL_ITEM_FI0:   //  2uA range, offsets from  -25 ...  +25 nA
    case CAL_ITEM_FI1:   //  8uA range, offsets from  -80 ...  +80 nA
    case CAL_ITEM_FI2:   // 32uA range, offsets from -320 ... +320 nA
    case CAL_ITEM_MI0:
    case CAL_ITEM_MI1:
    case CAL_ITEM_MI2:
    case CAL_ITEM_COMP_MI0:
    case CAL_ITEM_COMP_MI1:
    case CAL_ITEM_COMP_MI2:
       return(static_cast<string>("nA"));
       break;
    case CAL_ITEM_FI3:   // 128uA range, offsets from -1.25 ... +1.25 uA
    case CAL_ITEM_FI4:   // 512uA range, offsets from    -5 ...    +5 uA
    case CAL_ITEM_FI5:   //  2mA range, offsets from  -20 ...  +20 uA
    case CAL_ITEM_FI6:   //  8mA range, offsets from  -80 ...  +80 uA
    case CAL_ITEM_FI7:   // 32mA range, offsets from -320 ... +320 uA
    case CAL_ITEM_MI3:
    case CAL_ITEM_MI4:
    case CAL_ITEM_MI5:
    case CAL_ITEM_MI6:
    case CAL_ITEM_MI7:
    case CAL_ITEM_COMP_MI3:
    case CAL_ITEM_COMP_MI4:
    case CAL_ITEM_COMP_MI5:
    case CAL_ITEM_COMP_MI6:
    case CAL_ITEM_COMP_MI7:
       return(static_cast<string>("uA"));
       break;
    default:
       return(static_cast<string>("??"));
       break;
    }
}

// Return a floating-point showing the units of measure (e.g. 1.0e+09 for nA,
// 1.0e+06 for uA, etc.) for the specified current range.
// If you modify this function, be sure to change getUnitsString also.
double CSCSDPIN96Nvm::getUnitsScale(unsigned int cal_item)
{
    switch (cal_item) {
    case CAL_ITEM_Level_VIH:
    case CAL_ITEM_Level_VIL:  
    case CAL_ITEM_Level_VTT:
    case CAL_ITEM_Level_VOH: 
    case CAL_ITEM_Level_VOL:
    case CAL_ITEM_Level_VOH_PPMU: 
    case CAL_ITEM_Level_VOL_PPMU:
    case CAL_ITEM_Level_V_VForce: 
    case CAL_ITEM_Level_V_IForce:
    case CAL_ITEM_Level_V_ClampHi: 
    case CAL_ITEM_Level_V_ClampLo:
    case CAL_ITEM_Level_MV:
    case CAL_ITEM_Level_V_VForce16: 
    case CAL_ITEM_ADC:
    case CAL_ITEM_DAC:
       // Errors are normally reported in milliVolts for all of the above.
       return(1.0E+03);
       break;

    case CAL_ITEM_FI0:   //  2uA range, offsets from  -25 ...  +25 nA
    case CAL_ITEM_FI1:   //  8uA range, offsets from  -80 ...  +80 nA
    case CAL_ITEM_FI2:   // 32uA range, offsets from -320 ... +320 nA
    case CAL_ITEM_MI0:
    case CAL_ITEM_MI1:
    case CAL_ITEM_MI2:
    case CAL_ITEM_COMP_MI0:
    case CAL_ITEM_COMP_MI1:
    case CAL_ITEM_COMP_MI2:
       return(1.0E+09);
       break;
    case CAL_ITEM_FI3:   // 128uA range, offsets from -1.25 ... +1.25 uA
    case CAL_ITEM_FI4:   // 512uA range, offsets from    -5 ...    +5 uA
    case CAL_ITEM_FI5:   //  2mA range, offsets from  -20 ...  +20 uA
    case CAL_ITEM_FI6:   //  8mA range, offsets from  -80 ...  +80 uA
    case CAL_ITEM_FI7:   // 32mA range, offsets from -320 ... +320 uA
    case CAL_ITEM_MI3:
    case CAL_ITEM_MI4:
    case CAL_ITEM_MI5:
    case CAL_ITEM_MI6:
    case CAL_ITEM_MI7:
    case CAL_ITEM_COMP_MI3:
    case CAL_ITEM_COMP_MI4:
    case CAL_ITEM_COMP_MI5:
    case CAL_ITEM_COMP_MI6:
    case CAL_ITEM_COMP_MI7:
       return(1.0E+06);
       break;
    default:
       return(1.0);
       break;
    }
}
//-------------------------------------------------------------------
string CSCSDPIN96Nvm::disp_errors_FI_statistic()
{
  //csc::UINT16 g_cor, g_min, g_max, g_avg, o_cor, o_min, o_max, o_avg;
  //int g_sum, o_sum, i,
  int ir;
  stringstream os;
    // display staistic for PMU FI correction value (gain,offset):min/avg/max per current range
    os << endl
       << "============ PMU FI ERRORS VALUES (ACCURACY) STATISTIC ============="
       << endl << setw(5) << left << "FIRx"
       << setw(27) << left << "---------- [uA] -----------" << " "    // offset err
       << setw(27) << left << "---------- [uA] -----------" << " "    // % errors
       << setw(12) << left << "  DIAG(G/O)" << setw(12) << left << "  CAL(G/O)"
       << setw(12) << left << "  VER(G/O)" << endl
       << setw(5) << left << ""
       << setw(27) << left << "     min      avg      max" << " "
       << setw(12) << left << " run   pass" << setw(12) << left << " run   pass"
       << setw(12) << left << " run   pass" << endl
       << "===================================================================="
       << endl << fixed << setprecision(3);
    for (ir = 0; ir < NUM_IR; ir++) {
        os << setw(3) << left << "FIR" << dec << ir << " "
        // offset errors
        << setw(9) << right << FI_Summary[ir].offset_min * 1e6
        << setw(9) << right << FI_Summary[ir].offset_avg * 1e6
        << setw(9) << right << FI_Summary[ir].offset_max * 1e6 << " "
        // % of reading errors
        << setw(9) << right << FI_Summary[ir].gain_min * 1e6
        << setw(9) << right << FI_Summary[ir].gain_avg * 1e6
        << setw(9) << right << FI_Summary[ir].gain_max * 1e6 << " "
        << dec << setw(2) << right << FI_Summary[ir].gain.run_pass.diag.run_cnt << "/"
        << dec << setw(2) << right << FI_Summary[ir].offset.run_pass.diag.run_cnt << " "
        << dec << setw(2) << right << FI_Summary[ir].gain.run_pass.diag.pass_cnt << "/"
        << dec << setw(2) << right << FI_Summary[ir].offset.run_pass.diag.pass_cnt << " "
        << dec << setw(2) << right << FI_Summary[ir].gain.run_pass.cal.run_cnt << "/"
        << dec << setw(2) << right << FI_Summary[ir].offset.run_pass.cal.run_cnt << " "
        << dec << setw(2) << right << FI_Summary[ir].gain.run_pass.cal.pass_cnt << "/"
        << dec << setw(2) << right << FI_Summary[ir].offset.run_pass.cal.pass_cnt << " "
        << dec << setw(2) << right << FI_Summary[ir].gain.run_pass.ver.run_cnt << "/"
        << dec << setw(2) << right << FI_Summary[ir].offset.run_pass.ver.run_cnt << " "
        << dec << setw(2) << right << FI_Summary[ir].gain.run_pass.ver.pass_cnt << "/"
        << dec << setw(2) << right << FI_Summary[ir].offset.run_pass.ver.pass_cnt
        << endl;
    }
    // display the statistic among all current ranges
    os << endl << setw(4) << left << "all: "
        << setw(9) << right << FI_SummaryAll.errors_min * 1e6
        << setw(9) << right << FI_SummaryAll.errors_avg * 1e6
        << setw(9) << right << FI_SummaryAll.errors_max * 1e6 << " "
        << dec << setw(2) << right << FI_SummaryAll.gain.run_pass.diag.run_cnt << "/"
        << dec << setw(2) << right << FI_SummaryAll.offset.run_pass.diag.run_cnt << " "
        << dec << setw(2) << right << FI_SummaryAll.gain.run_pass.diag.pass_cnt << "/"
        << dec << setw(2) << right << FI_SummaryAll.offset.run_pass.diag.pass_cnt << " "
        << dec << setw(2) << right << FI_SummaryAll.gain.run_pass.cal.run_cnt << "/"
        << dec << setw(2) << right << FI_SummaryAll.offset.run_pass.cal.run_cnt << " "
        << dec << setw(2) << right << FI_SummaryAll.gain.run_pass.cal.pass_cnt << "/"
        << dec << setw(2) << right << FI_SummaryAll.offset.run_pass.cal.pass_cnt << " "
        << dec << setw(2) << right << FI_SummaryAll.gain.run_pass.ver.run_cnt << "/"
        << dec << setw(2) << right << FI_SummaryAll.offset.run_pass.ver.run_cnt << " "
        << dec << setw(2) << right << FI_SummaryAll.gain.run_pass.ver.pass_cnt << "/"
        << dec << setw(2) << right << FI_SummaryAll.offset.run_pass.ver.pass_cnt
        << endl;
    return os.str();
}

//-------------------------------------------------------------------
string CSCSDPIN96Nvm::disp_errors_MI_statistic()
{
  //csc::UINT16 g_cor, g_min, g_max, g_avg, o_cor, o_min, o_max, o_avg;
  //int g_sum, o_sum, i,
int  ir;
stringstream os;
    // display staistic for PMU MI correction value (gain,offset):min/avg/max per current range

    os << endl
       << "============ PMU MI ERRORS VALUES (ACCURACY) STATISTIC ============="
       << endl << setw(5) << left << "MIRx"
       << setw(27) << left << "---------- [uA] -----------" << " "  // offset errors
       << setw(27) << left << "---------- [uA] -----------" << " "  // % reading errors
       << setw(12) << left << "  DIAG(G/O)" << setw(12) << left << "  CAL(G/O)"
       << setw(12) << left << "  VER(G/O)" << endl
       << setw(5) << left << ""
       << setw(27) << left << "     min      avg      max" << " "
       << setw(12) << left << " run   pass" << setw(12) << left << " run   pass"
       << setw(12) << left << " run   pass" << endl
       << "===================================================================="
       << endl << fixed << setprecision(3);
    for (ir = 0; ir < NUM_IR; ir++) {
        os << setw(3) << left << "MIR" << dec << ir << " "
        // offset errors
        << setw(9) << right << MI_Summary[ir].offset_min * 1e6
        << setw(9) << right << MI_Summary[ir].offset_avg * 1e6
        << setw(9) << right << MI_Summary[ir].offset_max * 1e6 << " "
        // % of reading errors
        << setw(9) << right << MI_Summary[ir].gain_min * 1e6
        << setw(9) << right << MI_Summary[ir].gain_avg * 1e6
        << setw(9) << right << MI_Summary[ir].gain_max * 1e6 << " "
        << dec << setw(2) << right << MI_Summary[ir].gain.run_pass.diag.run_cnt << "/"
        << dec << setw(2) << right << MI_Summary[ir].offset.run_pass.diag.run_cnt << " "
        << dec << setw(2) << right << MI_Summary[ir].gain.run_pass.diag.pass_cnt << "/"
        << dec << setw(2) << right << MI_Summary[ir].offset.run_pass.diag.pass_cnt << " "
        << dec << setw(2) << right << MI_Summary[ir].gain.run_pass.cal.run_cnt << "/"
        << dec << setw(2) << right << MI_Summary[ir].offset.run_pass.cal.run_cnt << " "
        << dec << setw(2) << right << MI_Summary[ir].gain.run_pass.cal.pass_cnt << "/"
        << dec << setw(2) << right << MI_Summary[ir].offset.run_pass.cal.pass_cnt << " "
        << dec << setw(2) << right << MI_Summary[ir].gain.run_pass.ver.run_cnt << "/"
        << dec << setw(2) << right << MI_Summary[ir].offset.run_pass.ver.run_cnt << " "
        << dec << setw(2) << right << MI_Summary[ir].gain.run_pass.ver.pass_cnt << "/"
        << dec << setw(2) << right << MI_Summary[ir].offset.run_pass.ver.pass_cnt
        << endl;
    }
    // display the statistic among all current ranges
    os << endl << setw(4) << left << "all: "
        << setw(9) << right << MI_SummaryAll.errors_min * 1e6
        << setw(9) << right << MI_SummaryAll.errors_avg * 1e6
        << setw(9) << right << MI_SummaryAll.errors_max * 1e6 << " "
        << dec << setw(2) << right << MI_SummaryAll.gain.run_pass.diag.run_cnt << "/"
        << dec << setw(2) << right << MI_SummaryAll.offset.run_pass.diag.run_cnt << " "
        << dec << setw(2) << right << MI_SummaryAll.gain.run_pass.diag.pass_cnt << "/"
        << dec << setw(2) << right << MI_SummaryAll.offset.run_pass.diag.pass_cnt << " "
        << dec << setw(2) << right << MI_SummaryAll.gain.run_pass.cal.run_cnt << "/"
        << dec << setw(2) << right << MI_SummaryAll.offset.run_pass.cal.run_cnt << " "
        << dec << setw(2) << right << MI_SummaryAll.gain.run_pass.cal.pass_cnt << "/"
        << dec << setw(2) << right << MI_SummaryAll.offset.run_pass.cal.pass_cnt << " "
        << dec << setw(2) << right << MI_SummaryAll.gain.run_pass.ver.run_cnt << "/"
        << dec << setw(2) << right << MI_SummaryAll.offset.run_pass.ver.run_cnt << " "
        << dec << setw(2) << right << MI_SummaryAll.gain.run_pass.ver.pass_cnt << "/"
        << dec << setw(2) << right << MI_SummaryAll.offset.run_pass.ver.pass_cnt
        << endl;
    return os.str();
}

//-------------------------------------------------------------------
string CSCSDPIN96Nvm::disp_errors_MI_Comp_statistic()
{
  //csc::UINT16 g_cor, g_min, g_max, g_avg, o_cor, o_min, o_max, o_avg;
  //int g_sum, o_sum, i,
int  ir;
stringstream os;
    // display staistic for PMU MI correction value (gain,offset):min/avg/max per current range

    os << endl
       << "====== PMU Comparator MI ERRORS VALUES (ACCURACY) STATISTIC ========"
       << endl << setw(5) << left << "MIRx"
       << setw(27) << left << "---------- [uA] -----------" << " " 
       << setw(27) << left << "---------- [uA] -----------" << " " 
       << setw(12) << left << "  DIAG(G/O)" << setw(12) << left << "  CAL(G/O)"
       << setw(12) << left << "  VER(G/O)" << endl
       << setw(5) << left << ""
       << setw(27) << left << "     min      avg      max" << " "
       << setw(12) << left << " run   pass" << setw(12) << left << " run   pass"
       << setw(12) << left << " run   pass" << endl
       << "===================================================================="
       << endl << fixed << setprecision(3);
    for (ir = 0; ir < NUM_IR; ir++) {
        os << setw(3) << left << "MIR" << dec << ir << " "
        << setw(9) << right << MI_Comp_Summary[ir].gain_min * 1e6
        << setw(9) << right << MI_Comp_Summary[ir].gain_avg * 1e6
        << setw(9) << right << MI_Comp_Summary[ir].gain_max * 1e6
        << setw(9) << right << MI_Comp_Summary[ir].offset_min * 1e6
        << setw(9) << right << MI_Comp_Summary[ir].offset_avg * 1e6
        << setw(9) << right << MI_Comp_Summary[ir].offset_max * 1e6 << " "
        << dec << setw(2) << right << MI_Comp_Summary[ir].gain.run_pass.diag.run_cnt << "/"
        << dec << setw(2) << right << MI_Comp_Summary[ir].offset.run_pass.diag.run_cnt << " "
        << dec << setw(2) << right << MI_Comp_Summary[ir].gain.run_pass.diag.pass_cnt << "/"
        << dec << setw(2) << right << MI_Comp_Summary[ir].offset.run_pass.diag.pass_cnt << " "
        << dec << setw(2) << right << MI_Comp_Summary[ir].gain.run_pass.cal.run_cnt << "/"
        << dec << setw(2) << right << MI_Comp_Summary[ir].offset.run_pass.cal.run_cnt << " "
        << dec << setw(2) << right << MI_Comp_Summary[ir].gain.run_pass.cal.pass_cnt << "/"
        << dec << setw(2) << right << MI_Comp_Summary[ir].offset.run_pass.cal.pass_cnt << " "
        << dec << setw(2) << right << MI_Comp_Summary[ir].gain.run_pass.ver.run_cnt << "/"
        << dec << setw(2) << right << MI_Comp_Summary[ir].offset.run_pass.ver.run_cnt << " "
        << dec << setw(2) << right << MI_Comp_Summary[ir].gain.run_pass.ver.pass_cnt << "/"
        << dec << setw(2) << right << MI_Comp_Summary[ir].offset.run_pass.ver.pass_cnt
        << endl;
    }
    // display the statistic among all current ranges
    os << endl << setw(4) << left << "all: "
        << setw(9) << right << MI_Comp_SummaryAll.errors_min * 1e6
        << setw(9) << right << MI_Comp_SummaryAll.errors_avg * 1e6
        << setw(9) << right << MI_Comp_SummaryAll.errors_max * 1e6 << " "
        << dec << setw(2) << right << MI_Comp_SummaryAll.gain.run_pass.diag.run_cnt << "/"
        << dec << setw(2) << right << MI_Comp_SummaryAll.offset.run_pass.diag.run_cnt << " "
        << dec << setw(2) << right << MI_Comp_SummaryAll.gain.run_pass.diag.pass_cnt << "/"
        << dec << setw(2) << right << MI_Comp_SummaryAll.offset.run_pass.diag.pass_cnt << " "
        << dec << setw(2) << right << MI_Comp_SummaryAll.gain.run_pass.cal.run_cnt << "/"
        << dec << setw(2) << right << MI_Comp_SummaryAll.offset.run_pass.cal.run_cnt << " "
        << dec << setw(2) << right << MI_Comp_SummaryAll.gain.run_pass.cal.pass_cnt << "/"
        << dec << setw(2) << right << MI_Comp_SummaryAll.offset.run_pass.cal.pass_cnt << " "
        << dec << setw(2) << right << MI_Comp_SummaryAll.gain.run_pass.ver.run_cnt << "/"
        << dec << setw(2) << right << MI_Comp_SummaryAll.offset.run_pass.ver.run_cnt << " "
        << dec << setw(2) << right << MI_Comp_SummaryAll.gain.run_pass.ver.pass_cnt << "/"
        << dec << setw(2) << right << MI_Comp_SummaryAll.offset.run_pass.ver.pass_cnt
        << endl;
    return os.str();
}

//-------------------------------------------------------------------
string CSCSDPIN96Nvm::disp_errors_misc_statistic()
{
stringstream os;
    // display staistic for ADC, DAC and Pipecal correction value (gain,offset):min/avg/max

    os << endl
       << "============ ADC ERRORS VALUES (ACCURACY) STATISTIC ============="
       << endl << setw(5) << left << "ADC"
       << setw(27) << left << "---------- [mV] -----------" << " " 
       << setw(12) << left << "  DIAG(G/O)" << setw(12) << left << "  CAL(G/O)"
       << setw(12) << left << "  VER(G/O)" << endl
       << setw(5) << left << ""
       << setw(27) << left << "     min      avg      max" << " "
       << setw(12) << left << " run   pass" << setw(12) << left << " run   pass"
       << setw(12) << left << " run   pass" << endl
       << "===================================================================="
       << endl << fixed << setprecision(3);
    // display the statistic
    os << setw(4) << left << "ADC: "
        << setw(9) << right << ADC_SummaryAll.errors_min * 1e3
        << setw(9) << right << ADC_SummaryAll.errors_avg * 1e3
        << setw(9) << right << ADC_SummaryAll.errors_max * 1e3 << " "
        << dec << setw(2) << right << ADC_SummaryAll.gain.run_pass.diag.run_cnt << "/"
        << dec << setw(2) << right << ADC_SummaryAll.offset.run_pass.diag.run_cnt << " "
        << dec << setw(2) << right << ADC_SummaryAll.gain.run_pass.diag.pass_cnt << "/"
        << dec << setw(2) << right << ADC_SummaryAll.offset.run_pass.diag.pass_cnt << " "
        << dec << setw(2) << right << ADC_SummaryAll.gain.run_pass.cal.run_cnt << "/"
        << dec << setw(2) << right << ADC_SummaryAll.offset.run_pass.cal.run_cnt << " "
        << dec << setw(2) << right << ADC_SummaryAll.gain.run_pass.cal.pass_cnt << "/"
        << dec << setw(2) << right << ADC_SummaryAll.offset.run_pass.cal.pass_cnt << " "
        << dec << setw(2) << right << ADC_SummaryAll.gain.run_pass.ver.run_cnt << "/"
        << dec << setw(2) << right << ADC_SummaryAll.offset.run_pass.ver.run_cnt << " "
        << dec << setw(2) << right << ADC_SummaryAll.gain.run_pass.ver.pass_cnt << "/"
        << dec << setw(2) << right << ADC_SummaryAll.offset.run_pass.ver.pass_cnt
        << endl;

    os << endl
       << "============ DAC ERRORS VALUES (ACCURACY) STATISTIC ============="
       << endl << setw(5) << left << "DAC"
       << setw(27) << left << "---------- [mV] -----------" << " " 
       << setw(12) << left << "  DIAG(G/O)" << setw(12) << left << "  CAL(G/O)"
       << setw(12) << left << "  VER(G/O)" << endl
       << setw(5) << left << ""
       << setw(27) << left << "     min      avg      max" << " "
       << setw(12) << left << " run   pass" << setw(12) << left << " run   pass"
       << setw(12) << left << " run   pass" << endl
       << "===================================================================="
       << endl << fixed << setprecision(3);
    // display the statistic
    os << setw(4) << left << "DAC: "
        << setw(9) << right << DAC_SummaryAll.errors_min * 1e3
        << setw(9) << right << DAC_SummaryAll.errors_avg * 1e3
        << setw(9) << right << DAC_SummaryAll.errors_max * 1e3 << " "
        << dec << setw(2) << right << DAC_SummaryAll.gain.run_pass.diag.run_cnt << "/"
        << dec << setw(2) << right << DAC_SummaryAll.offset.run_pass.diag.run_cnt << " "
        << dec << setw(2) << right << DAC_SummaryAll.gain.run_pass.diag.pass_cnt << "/"
        << dec << setw(2) << right << DAC_SummaryAll.offset.run_pass.diag.pass_cnt << " "
        << dec << setw(2) << right << DAC_SummaryAll.gain.run_pass.cal.run_cnt << "/"
        << dec << setw(2) << right << DAC_SummaryAll.offset.run_pass.cal.run_cnt << " "
        << dec << setw(2) << right << DAC_SummaryAll.gain.run_pass.cal.pass_cnt << "/"
        << dec << setw(2) << right << DAC_SummaryAll.offset.run_pass.cal.pass_cnt << " "
        << dec << setw(2) << right << DAC_SummaryAll.gain.run_pass.ver.run_cnt << "/"
        << dec << setw(2) << right << DAC_SummaryAll.offset.run_pass.ver.run_cnt << " "
        << dec << setw(2) << right << DAC_SummaryAll.gain.run_pass.ver.pass_cnt << "/"
        << dec << setw(2) << right << DAC_SummaryAll.offset.run_pass.ver.pass_cnt
        << endl;

    return os.str();
}

//-------------------------------------------------------------------
string CSCSDPIN96Nvm::disp_errors_statistic()
{
  //csc::UINT16 g_cor, g_min, g_max, g_avg, o_cor, o_min, o_max, o_avg;
// int g_sum, o_sum;
//int i, ir, lvl;
    stringstream os;
    os << "=======================================================" << endl
       << "Display Errors values (Accuracy) statistic from" << endl
       << " file: " << m_fileName.c_str() << endl
       << "=======================================================" << endl;
    // display staistic for level error values: min/avg/max per level
    string os2 = disp_errors_lvl_statistic();
    os << os2.c_str();

    // display staistic for PMU FI error values: min/avg/max per current range
    string os3 = disp_errors_FI_statistic();
    os << os3.c_str();

    // display staistic for PMU MI error values: min/avg/max per current range
    string os4 = disp_errors_MI_statistic();
    os << os4.c_str();

    // display staistic for PMU Comparator MI error values
    string os4a = disp_errors_MI_Comp_statistic();
    os << os4a.c_str();

    // display misc (ADC, DAC and Pipecal) staistic for error values: min/avg/max
    string os5 = disp_errors_misc_statistic();
    os << os5.c_str();

    return os.str();
}

// PF macro generates a pass/fail graphic for on-screen display.  For easy
// reading, we define '.' for pass, and 'F' for fail.  If a particular cal
// item was not run, then display a blank (space).
#define PF(x, y)       ((!(x)) ? ' ' : (y) ? '.' : 'F')       

//-------------------------------------------------------------------
string CSCSDPIN96Nvm::disp_overal_diag_statistic()
{
int ir, lvl, cal_item;
 unsigned int ch;
TCorValUint16 * cor16_g, * cor16_o;
TCorValDouble * cor_g, *cor_o;
TCorValDouble * cor_g_hi, *cor_o_hi, *cor_g_lo, *cor_o_lo;
TCorValDouble   temp_cor_g, temp_cor_o;
stringstream os;

    os << endl
       << "========================= DIAGNOSTIC PASS(.)/FAIL(F) per cal_item per channel ======================="
       << endl << setw(5) << left << " cal"
       << setw(96) 
       << "           1         2         3         4         5         6         7         8         9"
       << endl << setw(5) << left << "name"<< setw(96)
       << " 012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345" 
       << endl
       << "======================================================================================================"
       << endl;
    for (cal_item = CAL_ITEM_FIRST; cal_item < CAL_ITEM_LAST; cal_item++) {  
       if (cal_item == CAL_ITEM_Level_V_IForce)      continue;
       os << endl << setw(4) << left << CalItemName[cal_item] << ": "; // cal_item name
       for (ch = 0; ch < NumCh; ch++) {
            if (cal_item == CAL_ITEM_Level_MV || cal_item == CAL_ITEM_ADC 
                || cal_item == CAL_ITEM_DAC
                || (cal_item >= CAL_ITEM_FIRST_COMP_MI && cal_item <= CAL_ITEM_LAST_COMP_MI) 
                || (cal_item >= CAL_ITEM_FIRST_MI && cal_item <= CAL_ITEM_LAST_MI)) {
                // This block of code handles floating-pnt cal data.
                if (cal_item == CAL_ITEM_Level_MV) {
                    cor_g = &PpmuMVGainCor[ch];  cor_o = &PpmuMVOffsetCor[ch];
                } else if (cal_item == CAL_ITEM_ADC) {
                    cor_g = &AdcGainCor; cor_o = &AdcOffsetCor;
                } else if (cal_item == CAL_ITEM_DAC) {
                    cor_g = &VrefGainCor; cor_o = &VrefOffsetCor;
                } else if (cal_item >= CAL_ITEM_FIRST_MI && cal_item <= CAL_ITEM_LAST_MI) {
                    ir = cal_item - CAL_ITEM_FIRST_MI;
                    cor_g = &PpmuMIGainCor[ch][ir]; cor_o = &PpmuMIOffsetCor[ch][ir];
                } else if (cal_item >= CAL_ITEM_FIRST_COMP_MI &&
                           cal_item <= CAL_ITEM_LAST_COMP_MI) {
                    ir = cal_item - CAL_ITEM_FIRST_COMP_MI;
                    // For purposes of
                    // reporting pass/fail/run status in a compact format, we must
                    // combine two results from MI Voh and Vol operations into one.
                    cor_g_hi = &PpmuMIGainVohCor[ch][ir]; cor_o_hi = &PpmuMIOffsetVohCor[ch][ir];
                    cor_g_lo = &PpmuMIGainVolCor[ch][ir]; cor_o_lo = &PpmuMIOffsetVolCor[ch][ir];
                    cor_g = &temp_cor_g; cor_o = &temp_cor_o;
                    cor_g->diag_run  = cor_g_hi->diag_run  && cor_g_lo->diag_run;
                    // cor_o->diag_run:  Just assume that it's the same as
                    // cor_g.  Emil has done that everywhere else.
                    cor_g->diag_pass = cor_g_hi->diag_pass && cor_g_lo->diag_pass;
                    cor_o->diag_pass = cor_o_hi->diag_pass && cor_o_lo->diag_pass;
                }       
                os << PF(cor_g->diag_run, cor_g->diag_pass && cor_o->diag_pass);
            } else {
                // This block of code handles integer cal data.
                if (cal_item >= CAL_ITEM_FIRST_LEVEL && cal_item <= CAL_ITEM_LAST_LEVEL) {
                    lvl = cal_item - CAL_ITEM_FIRST_LEVEL;
                    cor16_g = &LevelGainCor[ch][lvl]; cor16_o = &LevelOffsetCor[ch][lvl];
                } else if (cal_item >= CAL_ITEM_FIRST_FI && cal_item <= CAL_ITEM_LAST_FI) {
                    ir = cal_item - CAL_ITEM_FIRST_FI;
                    cor16_g = &PpmuFIGainCor[ch][ir]; cor16_o = &PpmuFIOffsetCor[ch][ir];
                } else if (cal_item == CAL_ITEM_PIPE) {
                    cor16_g = &Omni_Summary[ch]; cor16_o = &Omni_Summary[ch];
                } else if (cal_item == CAL_ITEM_Level_V_VForce16) {
                    cor16_g = &LevelFV16GainCor[ch]; cor16_o = &LevelFV16OffsetCor[ch];
                }
                os << PF(cor16_g->diag_run, cor16_g->diag_pass && cor16_o->diag_pass);
            }
       }   
    }
    return os.str();
}

//-------------------------------------------------------------------
string CSCSDPIN96Nvm::disp_overal_cal_statistic()
{
int ir, lvl,  cal_item;
 unsigned int ch;
TCorValUint16 * cor16_g, * cor16_o;
TCorValDouble * cor_g, *cor_o;
TCorValDouble * cor_g_voh, *cor_o_voh, *cor_g_vol, *cor_o_vol;
TCorValDouble temp_cor_g, temp_cor_o;
stringstream os;

    os << endl
       << "========================= CALIBRATION PASS(.)/FAIL(F) per cal_item per channel ======================="
       << endl << setw(5) << left << " cal"
       << setw(96) 
       << "           1         2         3         4         5         6         7         8         9"
       << endl << setw(5) << left << "name"<< setw(96)
       << " 012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345" 
       << endl
       << "======================================================================================================"
       << endl;
    for (cal_item = CAL_ITEM_FIRST; cal_item < CAL_ITEM_LAST; cal_item++) {  
       if (cal_item == CAL_ITEM_Level_V_IForce)      continue;
       os << endl << setw(4) << left << CalItemName[cal_item] << ": "; // cal_item name
       for (ch = 0; ch < NumCh; ch++) {
            if (cal_item == CAL_ITEM_Level_MV || cal_item == CAL_ITEM_ADC 
                || cal_item == CAL_ITEM_DAC
                || (cal_item >= CAL_ITEM_FIRST_COMP_MI && cal_item <= CAL_ITEM_LAST_COMP_MI)
                || (cal_item >= CAL_ITEM_FIRST_MI && cal_item <= CAL_ITEM_LAST_MI)) {
                if (cal_item == CAL_ITEM_Level_MV) {
                    cor_g = &PpmuMVGainCor[ch];  cor_o = &PpmuMVOffsetCor[ch];
                } else if (cal_item == CAL_ITEM_ADC) {
                    cor_g = &AdcGainCor; cor_o = &AdcOffsetCor;
                } else if (cal_item == CAL_ITEM_DAC) {
                    cor_g = &VrefGainCor; cor_o = &VrefOffsetCor;
                } else if (cal_item >= CAL_ITEM_FIRST_MI && cal_item <= CAL_ITEM_LAST_MI) {
                    ir = cal_item - CAL_ITEM_FIRST_MI;
                    cor_g = &PpmuMIGainCor[ch][ir]; cor_o = &PpmuMIOffsetCor[ch][ir];
                } else if (cal_item >= CAL_ITEM_FIRST_COMP_MI && cal_item <= CAL_ITEM_LAST_COMP_MI) {
                    ir = cal_item - CAL_ITEM_FIRST_COMP_MI;
                    cor_g_voh = &PpmuMIGainVohCor[ch][ir]; cor_o_voh = &PpmuMIOffsetVohCor[ch][ir];
                    cor_g_vol = &PpmuMIGainVolCor[ch][ir]; cor_o_vol = &PpmuMIOffsetVolCor[ch][ir];
                    // For purposes of
                    // reporting pass/fail/run status in a compact format, we must
                    // combine two results from MI Voh and Vol operations into one.
                    cor_g = &temp_cor_g; cor_o = &temp_cor_o;
                    cor_g->cal_run  = cor_g_voh->cal_run  && cor_g_vol->cal_run;
                    // cor_o->cal_run:  Just assume that it's the same as
                    // cor_g.  Emil has done that everywhere else.
                    cor_g->cal_pass = cor_g_voh->cal_pass && cor_g_vol->cal_pass;
                    cor_o->cal_pass = cor_o_voh->cal_pass && cor_o_vol->cal_pass;
                }       
                os << PF(cor_g->cal_run, cor_g->cal_pass && cor_o->cal_pass);
            } else {
                if (cal_item >= CAL_ITEM_FIRST_LEVEL && cal_item <= CAL_ITEM_LAST_LEVEL) {
                    lvl = cal_item - CAL_ITEM_FIRST_LEVEL;
                    cor16_g = &LevelGainCor[ch][lvl]; cor16_o = &LevelOffsetCor[ch][lvl];
                } else if (cal_item >= CAL_ITEM_FIRST_FI && cal_item <= CAL_ITEM_LAST_FI) {
                    ir = cal_item - CAL_ITEM_FIRST_FI;
                    cor16_g = &PpmuFIGainCor[ch][ir]; cor16_o = &PpmuFIOffsetCor[ch][ir];
                } else if (cal_item == CAL_ITEM_PIPE) {
                    cor16_g = &Omni_Summary[ch]; cor16_o = &Omni_Summary[ch];
                } else if (cal_item == CAL_ITEM_Level_V_VForce16) {
                    cor16_g = &LevelFV16GainCor[ch]; cor16_o = &LevelFV16OffsetCor[ch];
                }
                os << PF(cor16_g->cal_run, cor16_g->cal_pass && cor16_o->cal_pass);
            }
       }   
    }
    return os.str();
}

//-------------------------------------------------------------------
string CSCSDPIN96Nvm::disp_overal_ver_statistic()
{
int ir, lvl, cal_item;
 unsigned int ch;
TCorValUint16 * cor16_g, * cor16_o;
TCorValDouble * cor_g, *cor_o;
TCorValDouble * cor_g_voh, *cor_o_voh, *cor_g_vol, *cor_o_vol;
TCorValDouble temp_cor_g, temp_cor_o;
stringstream os;

    os << endl
       << "========================= VERIFICATION PASS(.)/FAIL(F) per cal_item per channel ======================="
       << endl << setw(5) << left << " cal"
       << setw(96) 
       << "           1         2         3         4         5         6         7         8         9"
       << endl << setw(5) << left << "name"<< setw(96)
       << " 012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345" 
       << endl
       << "======================================================================================================"
       << endl;
    for (cal_item = CAL_ITEM_FIRST; cal_item < CAL_ITEM_LAST; cal_item++) {  
       if (cal_item == CAL_ITEM_Level_V_IForce)      continue;
       os << endl << setw(4) << left << CalItemName[cal_item] << ": "; // cal_item name
       for (ch = 0; ch < NumCh; ch++) {
            if (cal_item == CAL_ITEM_Level_MV || cal_item == CAL_ITEM_ADC 
                || cal_item == CAL_ITEM_DAC
                || (cal_item >= CAL_ITEM_FIRST_COMP_MI && cal_item <= CAL_ITEM_LAST_COMP_MI)
                || (cal_item >= CAL_ITEM_FIRST_MI && cal_item <= CAL_ITEM_LAST_MI)) {
                if (cal_item == CAL_ITEM_Level_MV) {
                    cor_g = &PpmuMVGainCor[ch];  cor_o = &PpmuMVOffsetCor[ch];
                } else if (cal_item == CAL_ITEM_ADC) {
                    cor_g = &AdcGainCor; cor_o = &AdcOffsetCor;
                } else if (cal_item == CAL_ITEM_DAC) {
                    cor_g = &VrefGainCor; cor_o = &VrefOffsetCor;
                } else if (cal_item >= CAL_ITEM_FIRST_MI && cal_item <= CAL_ITEM_LAST_MI) {
                    ir = cal_item - CAL_ITEM_FIRST_MI;
                    cor_g = &PpmuMIGainCor[ch][ir]; cor_o = &PpmuMIOffsetCor[ch][ir];
                } else if (cal_item >= CAL_ITEM_FIRST_COMP_MI && cal_item <= CAL_ITEM_LAST_COMP_MI) {
                    ir = cal_item - CAL_ITEM_FIRST_COMP_MI;
                    cor_g_voh = &PpmuMIGainVohCor[ch][ir]; cor_o_voh = &PpmuMIOffsetVohCor[ch][ir];
                    cor_g_vol = &PpmuMIGainVolCor[ch][ir]; cor_o_vol = &PpmuMIOffsetVolCor[ch][ir];
                    // For purposes of
                    // reporting pass/fail/run status in a compact format, we must
                    // combine two results from MI Voh and Vol operations into one.
                    cor_g = &temp_cor_g; cor_o = &temp_cor_o;
                    cor_g->ver_run  = cor_g_voh->ver_run  && cor_g_vol->ver_run;
                    // cor_o->ver_run:  Just assume that it's the same as
                    // cor_g.  Emil has done that everywhere else.
                    cor_g->ver_pass = cor_g_voh->ver_pass && cor_g_vol->ver_pass;
                    cor_o->ver_pass = cor_o_voh->ver_pass && cor_o_vol->ver_pass;
                }       
                os << PF(cor_g->ver_run, cor_g->ver_pass && cor_o->ver_pass);
            } else {
                if (cal_item >= CAL_ITEM_FIRST_LEVEL && cal_item <= CAL_ITEM_LAST_LEVEL) {
                    lvl = cal_item - CAL_ITEM_FIRST_LEVEL;
                    cor16_g = &LevelGainCor[ch][lvl]; cor16_o = &LevelOffsetCor[ch][lvl];
                } else if (cal_item >= CAL_ITEM_FIRST_FI && cal_item <= CAL_ITEM_LAST_FI) {
                    ir = cal_item - CAL_ITEM_FIRST_FI;
                    cor16_g = &PpmuFIGainCor[ch][ir]; cor16_o = &PpmuFIOffsetCor[ch][ir];
                } else if (cal_item == CAL_ITEM_PIPE) {
                    cor16_g = &Omni_Summary[ch]; cor16_o = &Omni_Summary[ch];
                } else if (cal_item == CAL_ITEM_Level_V_VForce16) {
                    cor16_g = &LevelFV16GainCor[ch]; cor16_o = &LevelFV16OffsetCor[ch];
                }
                os << PF(cor16_g->ver_run, cor16_g->ver_pass && cor16_o->ver_pass);
            }
       }   
    }
    return os.str();
}

//-------------------------------------------------------------------
string CSCSDPIN96Nvm::disp_overal_statistic()
{
    stringstream os;

    os << "=======================================================" << endl
       << "Display Overal PASS(.)/FAIL(F) per cal_item per channel" << endl
       << " file: " << m_fileName.c_str() << endl
       << "=======================================================" << endl;
    string os2 = disp_overal_diag_statistic();
    os << os2.c_str();

    string os3 = disp_overal_cal_statistic();
    os << os3.c_str();
	string os4 = disp_overal_ver_statistic();
    os << os4.c_str();
    return os.str();
}

//-------------------------------------------------------------------
void disp_graph(stringstream& os, TLimits& limits, TLimits& errors)
{
    static const double dv = 0.4999999999;
    double step = fabs((limits.max-limits.min)/21.0);
    double _p1 = (errors.min-limits.min)/step; 
    int p1 = 10 + (int)(_p1 + (_p1>0 ? dv : -dv)); 
    double _p2 = (errors.max-limits.min)/step; 
    int p2 = 10 + (int)(_p2 + (_p2>0 ? dv : -dv));
    os << '-';
    for (int i=0; i < 41; i++)    
        os << ((i==10 || i==30)  ? '|' : 
               (i==20 && p1!=p2) ? '0' :
               (i==p1 && p1!=p2) ? '{' :
               (i==p2 && p1!=p2) ? '}' :
               (i>=p1 && i<=p2)  ? '*' : 
                                   '.'
              );
    os << '+';
//    os << "   _p1/p1=" << _p1 << "/" << p1 << "   _p2/p2=" << _p2 << "/" << p2; 
}

//-------------------------------------------------------------------
string CSCSDPIN96Nvm::disp_limits()
{
    int cal_item;
    static stringstream os;
    char host[200]; 
    gethostname(host, 200);
    os << endl
       << "====================== LIMITS & ERRORS (MIN..MAX) for ALL_CH per cal_item ======================="
       << endl << setw(6) << left << " cal" 
       << setw(20) << "           LIMITS" << setw(20) << "            ERRORS" 
       << setw(8) << "   UNITS" 
       << endl << setw(6) << left << "name" 
       << setw(10) << "        MIN" << setw(10) << "        MAX" 
       << setw(10) << "        MIN" << setw(10) << "        MAX" 
       << "          | HOST: " << host << ":S" << m_slot << endl
       << "================================================================================================="
       << setprecision(4) << endl;
    for (cal_item = CAL_ITEM_FIRST; cal_item < CAL_ITEM_LAST; cal_item++) {  
       if (cal_item == CAL_ITEM_PIPE)                continue;
       if (cal_item == CAL_ITEM_Level_V_IForce)      continue;
       //os << endl << setw(4) << left << CalItemName[cal_item] << ": "; // cal_item name
       TLimits limits, errors;
       TLimits offset_limits, gain_limits, FI_limits, MI_limits, CMI_limits, tmp_limits;
       TLimits offset_errors, gain_errors;
       if (cal_item == CAL_ITEM_Level_MV || cal_item == CAL_ITEM_ADC 
            || cal_item == CAL_ITEM_DAC  || cal_item == CAL_ITEM_Level_V_VForce16
            || (cal_item >= CAL_ITEM_FIRST_LEVEL && cal_item <= CAL_ITEM_LAST_LEVEL) ) {
       get_limits((TCalItem)cal_item, limits);
       get_errors((TCalItem)cal_item, errors);
            // print cal_item name
            os << endl << setw(5) << left << CalItemName[cal_item] << ": ";
	    os << setw(10) << right << setiosflags(ios_base::fixed) << setprecision(0) << limits.min*getUnitsScale(cal_item) 
	       << setw(10) << right << setiosflags(ios_base::fixed) << setprecision(0) << limits.max*getUnitsScale(cal_item) 
	       << setw(10) << right << setprecision(1) << errors.min*getUnitsScale(cal_item) 
	       << setw(10) << right << setprecision(1) << errors.max*getUnitsScale(cal_item)
               << "  [" << getUnitsString(cal_item) << "]  ";
            disp_graph(os, limits, errors);
       } else if ((cal_item >= CAL_ITEM_FIRST_MI && cal_item <= CAL_ITEM_LAST_MI)
            ||(cal_item >= CAL_ITEM_FIRST_COMP_MI && cal_item <= CAL_ITEM_LAST_COMP_MI)
            ||(cal_item >= CAL_ITEM_FIRST_FI && cal_item <= CAL_ITEM_LAST_FI)) {
            // We need to display offset AND gain data for Iforce and Imeas
            // calibration.  That's two lines of output per cal item.
	   get_enhanced_limits((TCalItem)cal_item, offset_limits, gain_limits, FI_limits, MI_limits, CMI_limits);
            get_enhanced_errors((TCalItem)cal_item, offset_errors, gain_errors);
	   os << endl << setw(4) << left << CalItemName[cal_item] << "m: ";
	    if (cal_item >= CAL_ITEM_FIRST_MI && cal_item <= CAL_ITEM_LAST_MI){
		os << setw(10) << right << setprecision(1) << MI_limits.min*getUnitsScale(cal_item) 
		   << setw(10) << right << setprecision(1) << MI_limits.max*getUnitsScale(cal_item);
		tmp_limits.min = MI_limits.min;
		tmp_limits.max = MI_limits.max;
	    }else if (cal_item >= CAL_ITEM_FIRST_COMP_MI && cal_item <= CAL_ITEM_LAST_COMP_MI){
		os << setw(10) << right << setprecision(1) << CMI_limits.min*getUnitsScale(cal_item) 
		   << setw(10) << right << setprecision(1) << CMI_limits.max*getUnitsScale(cal_item);
		tmp_limits.min = CMI_limits.min;
		tmp_limits.max = CMI_limits.max;
	    }else if (cal_item >= CAL_ITEM_FIRST_FI && cal_item <= CAL_ITEM_LAST_FI){
		os << setw(10) << right << setprecision(1) << FI_limits.min*getUnitsScale(cal_item) 
		   << setw(10) << right << setprecision(1) << FI_limits.max*getUnitsScale(cal_item);
		tmp_limits.min = FI_limits.min;
		tmp_limits.max = FI_limits.max;
	    }
	    os << setw(10) << right << setprecision(1) << gain_errors.min*getUnitsScale(cal_item) 
	       << setw(10) << right << setprecision(1) << gain_errors.max*getUnitsScale(cal_item)
	       << "  [" << getUnitsString(cal_item) << "]  ";
	    disp_graph(os, tmp_limits, gain_errors);
       }
    }
    return os.str();
}

//-------------------------------------------------------------------
bool CSCSDPIN96Nvm::get_errorsPerCh(int ch, TCalItem cal_item, TLimits& errors)
{
    if (cal_item == CAL_ITEM_ADC || cal_item == CAL_ITEM_DAC)   ch = 0;
    if (cal_item == CAL_ITEM_PIPE) {
        errors.min = 0;
        errors.max = 0;
        return false;
    } else {
        TLimits limits;
        get_limits((TCalItem)cal_item, limits);
        double step = fabs( (limits.max - limits.min) / 128 );
        errors.min = limits.min + (ErrorsPerCh[cal_item][ch].min-(-64)) * step;
        errors.max = limits.min + (ErrorsPerCh[cal_item][ch].max-(-64)) * step;
    }
    return true;
}

//-------------------------------------------------------------------
bool CSCSDPIN96Nvm::set_errorsPerCh(int ch, TCalItem cal_item, 
                                    double _min, double _max)
{

    if (cal_item == CAL_ITEM_ADC || cal_item == CAL_ITEM_DAC)   ch = 0;
    if (cal_item != CAL_ITEM_PIPE) {
        TLimits limits;
        get_limits((TCalItem)cal_item, limits);
        double half_range = fabs((limits.max - limits.min) / 2);
        double _p1 = (_min/half_range) * 64; int p1 = (int)(_p1 + (_p1>0 ? 0.5 : -0.5));
        double _p2 = (_max/half_range) * 64; int p2 = (int)(_p2 + (_p2>0 ? 0.5 : -0.5));
        ErrorsPerCh[cal_item][ch].min = (p1 <= -127) ? -127 : (p1 >= +127) ? +127 : p1;
        ErrorsPerCh[cal_item][ch].max = (p2 <= -127) ? -127 : (p2 >= +127) ? +127 : p2;
    } else {
        ErrorsPerCh[cal_item][ch].min = 0;
        ErrorsPerCh[cal_item][ch].max = 0;
        return false;
    }
//    cout << endl << "set_errorsPerCh()  ~~ch=" << ch << "  cal_item=" << CalItemName[cal_item] 
//    << "  min=" << _min << " (" << (int)ErrorsPerCh[cal_item][ch].min << ") " 
//    << "  max=" << _max << " (" << (int)ErrorsPerCh[cal_item][ch].max << ")";
    return true;
}

bool CSCSDPIN96Nvm::get_enhanced_errorsPerCh(int ch, TCalItem cal_item,
   TLimits& offset_errors, TLimits& gain_errors)
{
    double step;

    if (cal_item == CAL_ITEM_ADC || cal_item == CAL_ITEM_DAC)   ch = 0;
    if ((cal_item >= CAL_ITEM_FIRST_MI && cal_item <= CAL_ITEM_LAST_MI)
       || (cal_item >= CAL_ITEM_FIRST_FI && cal_item <= CAL_ITEM_LAST_FI)
	   || (cal_item >= CAL_ITEM_FIRST_COMP_MI && cal_item <= CAL_ITEM_LAST_COMP_MI)) {
	TLimits offset_limits, gain_limits,FI_limits, MI_limits, CMI_limits;
	get_enhanced_limits((TCalItem)cal_item, offset_limits, gain_limits, FI_limits, MI_limits, CMI_limits);
        step = fabs( (offset_limits.max - offset_limits.min) / 128 );
        offset_errors.min = offset_limits.min + (ErrorsPerCh[cal_item][ch].offset_min-(-64)) * step;
        offset_errors.max = offset_limits.min + (ErrorsPerCh[cal_item][ch].offset_max-(-64)) * step;
        step = fabs( (gain_limits.max - gain_limits.min) / 128 );
        gain_errors.min = gain_limits.min + (ErrorsPerCh[cal_item][ch].gain_min-(-64)) * step;
        gain_errors.max = gain_limits.min + (ErrorsPerCh[cal_item][ch].gain_max-(-64)) * step;
    }
    else  {
        cerr << "Warning:  Cal item not supported in set_enhanced_errorsPerCh !" << endl;
        return false;
    } 
    return true;
}

bool CSCSDPIN96Nvm::set_enhanced_errorsPerCh(int ch, TCalItem cal_item,
    TLimits offset_errors, TLimits gain_errors)
{

    if (cal_item == CAL_ITEM_ADC || cal_item == CAL_ITEM_DAC)   ch = 0;

    if ((cal_item >= CAL_ITEM_FIRST_MI && cal_item <= CAL_ITEM_LAST_MI)
       || (cal_item >= CAL_ITEM_FIRST_FI && cal_item <= CAL_ITEM_LAST_FI)
	   || (cal_item >= CAL_ITEM_FIRST_COMP_MI && cal_item <= CAL_ITEM_LAST_COMP_MI)) {
	TLimits offset_limits, gain_limits,FI_limits, MI_limits, CMI_limits;
	get_enhanced_limits((TCalItem)cal_item, offset_limits, gain_limits, FI_limits, MI_limits, CMI_limits);
        double offset_half_range  =
           fabs((offset_limits.max - offset_limits.min) / 2);
        double gain_half_range =
           fabs((gain_limits.max - gain_limits.min) / 2);
        double _p1o = (offset_errors.min/offset_half_range) * 64;
        int     p1o = (int)(_p1o + (_p1o>0 ? 0.5 : -0.5));
        double _p2o = (offset_errors.max/offset_half_range) * 64;
        int     p2o = (int)(_p2o + (_p2o>0 ? 0.5 : -0.5));
        double _p1g = (gain_errors.min/gain_half_range) * 64;
        int     p1g = (int)(_p1g + (_p1g>0 ? 0.5 : -0.5));
        double _p2g = (gain_errors.max/gain_half_range) * 64;
        int     p2g = (int)(_p2g + (_p2g>0 ? 0.5 : -0.5));
        ErrorsPerCh[cal_item][ch].offset_min = (p1o <= -127) ? -127 : (p1o >= +127) ? +127 : p1o;
        ErrorsPerCh[cal_item][ch].offset_max = (p2o <= -127) ? -127 : (p2o >= +127) ? +127 : p2o;
        ErrorsPerCh[cal_item][ch].gain_min   = (p1g <= -127) ? -127 : (p1g >= +127) ? +127 : p1g;
        ErrorsPerCh[cal_item][ch].gain_max   = (p2g <= -127) ? -127 : (p2g >= +127) ? +127 : p2g;
    }
    else  {
        cerr << "Warning:  Cal item not supported in set_enhanced_errorsPerCh !" << endl;
        return false;
    } 

    return true;
}

//-------------------------------------------------------------------
string CSCSDPIN96Nvm::disp_errorsPerCh(int ch)
{
    int cal_item;
    static stringstream os;
    char host[200]; 
    gethostname(host, 200);
    os << endl
       << "====================== LIMITS & ERRORS (MIN..MAX) per CH #" 
       << setw(2) << dec << ch << " per cal_item ======================="
       << endl << setw(6) << left << " cal" 
       << setw(20) << "           LIMITS" << setw(20) << "            ERRORS" 
       << setw(8) << "   UNITS"
       << endl << setw(6) << left << "name" 
       << setw(10) << "        MIN" << setw(10) << "        MAX" 
       << setw(10) << "        MIN" << setw(10) << "        MAX" 
       << "          | HOST: " << host << ":S" << m_slot << endl
       << "================================================================================================="
       << setprecision(3) << endl;
    for (cal_item = CAL_ITEM_FIRST; cal_item < CAL_ITEM_LAST; cal_item++) {  
       if (cal_item == CAL_ITEM_PIPE)                continue;
       if (cal_item == CAL_ITEM_Level_V_IForce)      continue;
       TLimits limits, errors;
       TLimits offset_limits, gain_limits, FI_limits, MI_limits, CMI_limits, tmp_limits;
       TLimits offset_errors, gain_errors;
       if (cal_item == CAL_ITEM_Level_MV || cal_item == CAL_ITEM_ADC 
            || cal_item == CAL_ITEM_DAC  || cal_item == CAL_ITEM_Level_V_VForce16
            || (cal_item >= CAL_ITEM_FIRST_LEVEL && cal_item <= CAL_ITEM_LAST_LEVEL) ) {
            get_limits((TCalItem)cal_item, limits);
            get_errorsPerCh(ch, (TCalItem)cal_item, errors);
            // print cal_item name
            os << endl << setw(5) << left << CalItemName[cal_item] << ": ";
            os << setw(10) << right << limits.min*1e3 
               << setw(10) << right << limits.max*1e3 
               << setw(10) << right << (((fabs(errors.min) < 1e-6) ? 0 : errors.min) * 1e3) 
               << setw(10) << right << (((fabs(errors.max) < 1e-6) ? 0 : errors.max) * 1e3)
               << "  [mV]  ";
            disp_graph(os, limits, errors);
       } else if ((cal_item >= CAL_ITEM_FIRST_MI && cal_item <= CAL_ITEM_LAST_MI)
            ||(cal_item >= CAL_ITEM_FIRST_COMP_MI && cal_item <= CAL_ITEM_LAST_COMP_MI)
            ||(cal_item >= CAL_ITEM_FIRST_FI && cal_item <= CAL_ITEM_LAST_FI)) {
            // We need to display offset AND gain data for Iforce and Imeas
            // calibration.  That's two lines of output per cal item.
	   get_enhanced_limits((TCalItem)cal_item, offset_limits, gain_limits, FI_limits, MI_limits, CMI_limits);
            get_enhanced_errorsPerCh(ch, (TCalItem)cal_item, offset_errors, gain_errors);
	   os << endl << setw(4) << left << CalItemName[cal_item] << "m: ";
	    if (cal_item >= CAL_ITEM_FIRST_MI && cal_item <= CAL_ITEM_LAST_MI){
		os << setw(10) << right << setprecision(1) << MI_limits.min*getUnitsScale(cal_item) 
		   << setw(10) << right << setprecision(1) << MI_limits.max*getUnitsScale(cal_item);
		tmp_limits.min = MI_limits.min;
		tmp_limits.max = MI_limits.max;
	    }else if (cal_item >= CAL_ITEM_FIRST_COMP_MI && cal_item <= CAL_ITEM_LAST_COMP_MI){ 
		os << setw(10) << right << setprecision(1) << MI_limits.min*getUnitsScale(cal_item) 
		   << setw(10) << right << setprecision(1) << MI_limits.max*getUnitsScale(cal_item);
		tmp_limits.min = MI_limits.min;
		tmp_limits.max = MI_limits.max;
	    }else if (cal_item >= CAL_ITEM_FIRST_FI && cal_item <= CAL_ITEM_LAST_FI){
		os << setw(10) << right << setprecision(1) << MI_limits.min*getUnitsScale(cal_item) 
		   << setw(10) << right << setprecision(1) << MI_limits.max*getUnitsScale(cal_item);
		tmp_limits.min = MI_limits.min;
		tmp_limits.max = MI_limits.max;
	    }
	    os<< setw(10) << right << (((fabs(gain_errors.min) < 1e-9) ? 0 : gain_errors.min) * 1) 
	      << setw(10) << right << (((fabs(gain_errors.max) < 1e-9) ? 0 : gain_errors.max) * 1)	
	      << "  [uA]  ";
	    disp_graph(os, tmp_limits,   gain_errors);
       }
    }
    return os.str();
}

//-------------------------------------------------------------------
string CSCSDPIN96Nvm::disp_errorsPerCal(TCalItem cal_item)
{
unsigned int ch;
static stringstream os;
    char host[200]; 
    gethostname(host, 200);
    os << endl
       << "====================== LIMITS & ERRORS (MIN..MAX) for " << CalItemName[cal_item] 
       << setw(2) << dec << " (all channels) =========================="
       << endl << setw(5) << left << " cal" 
       << setw(20) << "           LIMITS" << setw(20) << "            ERRORS" 
       << setw(8) << "   UNITS"
       << endl << setw(5) << left << "name" 
       << setw(10) << "        MIN" << setw(10) << "        MAX" 
       << setw(10) << "        MIN" << setw(10) << "        MAX" 
       << "          | HOST: " << host << ":S" << m_slot << endl
       << "==================================================================================================="
       << setprecision(3) << endl;
    for (ch = 0; ch < NumCh+1; ch++) {  
       TLimits limits, errors;
       TLimits offset_limits, gain_limits, FI_limits, MI_limits, CMI_limits;
       TLimits offset_errors, gain_errors;
       get_limits((TCalItem)cal_item, limits);
       if (ch == NumCh) {
           os << endl 
              << "==================================================================================================="
              << endl << setw(4) << left << CalItemName[cal_item] << " ALL";
             get_errors( (TCalItem) cal_item, errors);
       } else {
           os << endl << setw(4) << left << "Ch #" << setw(2) << ch << ": "; // ch
           get_errorsPerCh(ch, (TCalItem)cal_item, errors);
       }    
       if (cal_item == CAL_ITEM_Level_MV || cal_item == CAL_ITEM_ADC 
            || cal_item == CAL_ITEM_DAC  || cal_item == CAL_ITEM_Level_V_VForce16
            || (cal_item >= CAL_ITEM_FIRST_LEVEL && cal_item <= CAL_ITEM_LAST_LEVEL) ) {
            os << setw(10) << right << limits.min*1e3 
               << setw(10) << right << limits.max*1e3 
               << setw(10) << right << (((fabs(errors.min) < 1e-6) ? 0 : errors.min) * 1e3) 
               << setw(10) << right << (((fabs(errors.max) < 1e-6) ? 0 : errors.max) * 1e3)
               << "  [mV]  ";
            disp_graph(os, limits, errors);
       } else if ((cal_item >= CAL_ITEM_FIRST_MI && cal_item <= CAL_ITEM_LAST_MI)
            ||(cal_item >= CAL_ITEM_FIRST_COMP_MI && cal_item <= CAL_ITEM_LAST_COMP_MI)
            ||(cal_item >= CAL_ITEM_FIRST_FI && cal_item <= CAL_ITEM_LAST_FI)) {
            // We need to display offset AND gain data for Iforce and Imeas
            // calibration.  That's two lines of output per cal item.
	   get_enhanced_limits((TCalItem)cal_item, offset_limits, gain_limits, FI_limits, MI_limits, CMI_limits);
            get_enhanced_errors((TCalItem)cal_item, offset_errors, gain_errors);
            os << setw(10) << right << offset_limits.min*1e6 
               << setw(10) << right << offset_limits.max*1e6 
               << setw(10) << right << (((fabs(offset_errors.min) < 1e-9) ? 0 : offset_errors.min) * 1) 
               << setw(10) << right << (((fabs(offset_errors.max) < 1e-9) ? 0 : offset_errors.max) * 1)
               << "  [uA]  ";
            disp_graph(os, offset_limits, offset_errors);
            os << endl;
            os << "      ";
            os << setw(10) << right << gain_limits.min*1e6 
               << setw(10) << right << gain_limits.max*1e6 
               << setw(10) << right << (((fabs(gain_errors.min) < 1e-9) ? 0 : gain_errors.min) * 1) 
               << setw(10) << right << (((fabs(gain_errors.max) < 1e-9) ? 0 : gain_errors.max) * 1)
               << "  [uA]  ";
            disp_graph(os, gain_limits, gain_errors);
       }
    }
    return os.str();
}

//-------------------------------------------------------------------
void CSCSDPIN96Nvm::set_lvl_statistic(int lvl, double _min, double _avg, double _max)
{
    LevelSummary[lvl].errors_min  = _min;
    LevelSummary[lvl].errors_avg  = _avg;
    LevelSummary[lvl].errors_max  = _max;
}

//-------------------------------------------------------------------
void CSCSDPIN96Nvm::set_lvl_FV16_statistic(double _min, double _avg, double _max)
{
    LevelFV16SummaryAll.errors_min  = _min;
    LevelFV16SummaryAll.errors_avg  = _avg;
    LevelFV16SummaryAll.errors_max  = _max;
}

//-------------------------------------------------------------------
void CSCSDPIN96Nvm::set_FI_statistic(int ir,
   double offset_min, double offset_avg, double offset_max,
   double errors_min, double errors_avg, double errors_max)
{
    FI_Summary[ir].offset_min  = offset_min;
    FI_Summary[ir].offset_avg  = offset_avg;
    FI_Summary[ir].offset_max  = offset_max;
    FI_Summary[ir].gain_min    = errors_min;
    FI_Summary[ir].gain_avg    = errors_avg;
    FI_Summary[ir].gain_max    = errors_max;
    if (ir == 0) { // fill LevelSummary[FI] with FI0 values
        // Coin toss:  Choose offset values, or % reading errors.   BJW,
        // 2006-01-13.
        LevelSummary[Level_V_IForce].errors_min  = errors_min;
        LevelSummary[Level_V_IForce].errors_avg  = errors_avg;
        LevelSummary[Level_V_IForce].errors_max  = errors_max;
    }
}

//-------------------------------------------------------------------
void CSCSDPIN96Nvm::set_MI_statistic(int ir,
   double offset_min, double offset_avg, double offset_max,
   double errors_min, double errors_avg, double errors_max)
{
    MI_Summary[ir].offset_min  = offset_min;
    MI_Summary[ir].offset_avg  = offset_avg;
    MI_Summary[ir].offset_max  = offset_max;
    MI_Summary[ir].gain_min    = errors_min;
    MI_Summary[ir].gain_avg    = errors_avg;
    MI_Summary[ir].gain_max    = errors_max;
}

void CSCSDPIN96Nvm::set_Comp_MI_statistic(int ir,
   double offset_min, double offset_avg, double offset_max,
   double errors_min, double errors_avg, double errors_max)
{
    MI_Comp_Summary[ir].offset_min  = offset_min;
    MI_Comp_Summary[ir].offset_avg  = offset_avg;
    MI_Comp_Summary[ir].offset_max  = offset_max;
    MI_Comp_Summary[ir].gain_min    = errors_min;
    MI_Comp_Summary[ir].gain_avg    = errors_avg;
    MI_Comp_Summary[ir].gain_max    = errors_max;
}

//-------------------------------------------------------------------
void CSCSDPIN96Nvm::set_ADC_statistic (double _min, double _avg, double _max)
{
    ADC_SummaryAll.errors_min  = _min;
    ADC_SummaryAll.errors_avg  = _avg;
    ADC_SummaryAll.errors_max  = _max;
    ADC_SummaryAll.gain.run_pass.ver.run_cnt = AdcGainCor.ver_run = 1;
    ADC_SummaryAll.gain.run_pass.ver.pass_cnt = AdcGainCor.ver_pass =
        (ADC_SummaryAll.limit_min < _min && ADC_SummaryAll.limit_max > _max);
    ADC_SummaryAll.offset.run_pass.ver.run_cnt = AdcOffsetCor.ver_run = 1;
    ADC_SummaryAll.offset.run_pass.ver.pass_cnt = AdcOffsetCor.ver_pass = 
        (ADC_SummaryAll.limit_min < _min && ADC_SummaryAll.limit_max > _max);
}

//-------------------------------------------------------------------
void CSCSDPIN96Nvm::set_DAC_statistic (double _min, double _avg, double _max)
{
    DAC_SummaryAll.errors_min  = _min;
    DAC_SummaryAll.errors_avg  = _avg;
    DAC_SummaryAll.errors_max  = _max;
    DAC_SummaryAll.gain.run_pass.ver.run_cnt = VrefGainCor.ver_run = 1;
    DAC_SummaryAll.gain.run_pass.ver.pass_cnt = VrefGainCor.ver_pass =
        (DAC_SummaryAll.limit_min < _min && DAC_SummaryAll.limit_max > _max);
    DAC_SummaryAll.offset.run_pass.ver.run_cnt = VrefOffsetCor.ver_run = 1;
    DAC_SummaryAll.offset.run_pass.ver.pass_cnt = VrefOffsetCor.ver_pass = 
        (DAC_SummaryAll.limit_min < _min && DAC_SummaryAll.limit_max > _max);
}


//-------------------------------------------------------------------
void CSCSDPIN96Nvm::set_MV_statistic(double _min, double _avg, double _max)
{
    MV_SummaryAll.errors_min  = _min;
    MV_SummaryAll.errors_avg  = _avg;
    MV_SummaryAll.errors_max  = _max;
}

//-------------------------------------------------------------------
bool CSCSDPIN96Nvm::update_run_pass(csc::UINT16 ch, TCalItem cal_item,
                                    TTestMode test_mode, TGainOffset gain_offset, 
                                    bool pass)
{
    TCorValUint16 * cor16;
    TCorValDouble * cor;
    int lvl, ir;
    if (cal_item == CAL_ITEM_Level_MV || cal_item == CAL_ITEM_ADC 
        || cal_item == CAL_ITEM_DAC
        || (cal_item >= CAL_ITEM_FIRST_COMP_MI && cal_item <= CAL_ITEM_LAST_COMP_MI)
        || (cal_item >= CAL_ITEM_FIRST_MI && cal_item <= CAL_ITEM_LAST_MI)) {

        // This section handles run/pass flags for floating-point cal values.
        if (cal_item == CAL_ITEM_Level_MV) {
            switch (gain_offset) {
               case GAIN:      cor = &PpmuMVGainCor[ch]; break;
               case OFFSET:    cor = &PpmuMVOffsetCor[ch]; break;
            }
        } else if (cal_item == CAL_ITEM_ADC) {
            switch (gain_offset) {
               case GAIN:      cor = &AdcGainCor; break;
               case OFFSET:    cor = &AdcOffsetCor; break;
            }   
        } else if (cal_item == CAL_ITEM_DAC) {
            switch (gain_offset) {
               case GAIN:      cor = &VrefGainCor; break;
               case OFFSET:    cor = &VrefOffsetCor; break;
            }   
        } else if (cal_item >= CAL_ITEM_FIRST_MI && cal_item <= CAL_ITEM_LAST_MI) {
            ir = cal_item - CAL_ITEM_FIRST_MI;
            switch (gain_offset) {
               case GAIN:      cor = &PpmuMIGainCor[ch][ir]; break;
               case OFFSET:    cor = &PpmuMIOffsetCor[ch][ir]; break;
            }
        } else if (cal_item >= CAL_ITEM_FIRST_COMP_MI && cal_item <= CAL_ITEM_LAST_COMP_MI) {
            ir = cal_item - CAL_ITEM_FIRST_COMP_MI;
            switch (gain_offset) {
               case GAIN:      cor = &PpmuMIGainVohCor[ch][ir]; break;
               case OFFSET:    cor = &PpmuMIOffsetVohCor[ch][ir]; break;
            }
        }       
        switch (test_mode) {
            case DIAG:  cor->diag_run = true; cor->diag_pass = pass; break;
            case CAL:   cor->cal_run  = true; cor->cal_pass  = pass; break;
            case VER:   cor->ver_run  = true; cor->ver_pass  = pass; break;
            case TEST_MODE_UNKNOWN: break;
        }

        // Special case for PMU Comparator MI cal:  Set Vol flags = Voh flag
        // values.
        if (cal_item >= CAL_ITEM_FIRST_COMP_MI && cal_item <= CAL_ITEM_LAST_COMP_MI) {
           ir = cal_item - CAL_ITEM_FIRST_COMP_MI;
           switch (gain_offset) {
              case GAIN:      cor = &PpmuMIGainVolCor[ch][ir]; break;
              case OFFSET:    cor = &PpmuMIOffsetVolCor[ch][ir]; break;
           }
           switch (test_mode) {
               case DIAG:  cor->diag_run = true; cor->diag_pass = pass; break;
               case CAL:   cor->cal_run  = true; cor->cal_pass  = pass; break;
               case VER:   cor->ver_run  = true; cor->ver_pass  = pass; break;
               case TEST_MODE_UNKNOWN: break;
           }
        }
    } else {

        // This section handles run/pass flags for integer cal values.
        if (cal_item >= CAL_ITEM_FIRST_LEVEL && cal_item <= CAL_ITEM_LAST_LEVEL) {
            lvl = cal_item - CAL_ITEM_FIRST_LEVEL;
            switch (gain_offset) {
                case GAIN:      cor16 = &LevelGainCor[ch][lvl]; break;
                case OFFSET:    cor16 = &LevelOffsetCor[ch][lvl]; break;
            }
        } else if (cal_item == CAL_ITEM_Level_V_VForce16) {
            switch (gain_offset) {
                case GAIN:      cor16 = &LevelFV16GainCor[ch]; break;
                case OFFSET:    cor16 = &LevelFV16OffsetCor[ch]; break;
            }
        } else if (cal_item >= CAL_ITEM_FIRST_FI && cal_item <= CAL_ITEM_LAST_FI) {
            ir = cal_item - CAL_ITEM_FIRST_FI;
            switch (gain_offset) {
                case GAIN:      cor16 = &PpmuFIGainCor[ch][ir]; break;
                case OFFSET:    cor16 = &PpmuFIOffsetCor[ch][ir]; break;
            }
        } else if (cal_item == CAL_ITEM_PIPE) {
            switch (gain_offset) {
                case GAIN:      cor16 = &Omni_Summary[ch]; break;
                case OFFSET:    cor16 = &Omni_Summary[ch]; break;
            }
        }
        switch (test_mode) {
            case DIAG:  cor16->diag_run = true; cor16->diag_pass = pass; break;
            case CAL:   cor16->cal_run  = true; cor16->cal_pass  = pass; break;
            case VER:   cor16->ver_run  = true; cor16->ver_pass  = pass; break;
	case TEST_MODE_UNKNOWN: break;
        }
    }
    return true;
}

//-------------------------------------------------------------------
bool CSCSDPIN96Nvm::get_limits( TCalItem cal_item, TLimits& limits)
{
    int lvl;
    limits.min = limits.max = 0;
    if (cal_item == CAL_ITEM_Level_MV) {
        limits.min = MV_SummaryAll.limit_min;
        limits.max = MV_SummaryAll.limit_max;
    } else if (cal_item == CAL_ITEM_ADC) {
        limits.min = ADC_SummaryAll.limit_min;
        limits.max = ADC_SummaryAll.limit_max;
    } else if (cal_item == CAL_ITEM_DAC) {
        limits.min = DAC_SummaryAll.limit_min;
        limits.max = DAC_SummaryAll.limit_max;
    } else if (cal_item >= CAL_ITEM_FIRST_LEVEL && cal_item <= CAL_ITEM_LAST_LEVEL) {
        lvl = cal_item - CAL_ITEM_FIRST_LEVEL;
        limits.min = LevelSummary[lvl].limit_min;
        limits.max = LevelSummary[lvl].limit_max;
    } else if (cal_item == CAL_ITEM_Level_V_VForce16) {
        limits.min = LevelFV16SummaryAll.limit_min;
        limits.max = LevelFV16SummaryAll.limit_max;
    } else if (cal_item >= CAL_ITEM_FIRST_FI && cal_item <= CAL_ITEM_LAST_FI) {
        cerr << "Warning:  call to get_limits(), but should be get_enhanced_limits!" << endl;
    } else if (cal_item >= CAL_ITEM_FIRST_MI && cal_item <= CAL_ITEM_LAST_MI) {
        cerr << "Warning:  call to get_limits(), but should be get_enhanced_limits!" << endl;
    } else if (cal_item >= CAL_ITEM_FIRST_COMP_MI && cal_item <= CAL_ITEM_LAST_COMP_MI) {
        cerr << "Warning:  call to get_limits(), but should be get_enhanced_limits!" << endl;
    } else {
        return false;
    }
    return true;
}

bool CSCSDPIN96Nvm::get_enhanced_limits( TCalItem cal_item,
					 TLimits& offset_limits, TLimits& gain_limits,
					 TLimits& FI_limits,  TLimits& MI_limits,
					 TLimits& CMI_limits)
{
    int ir;
    offset_limits.min = offset_limits.max = MI_limits.max = FI_limits.max = CMI_limits.max = 0;
    gain_limits.min   = gain_limits.max = MI_limits.min = FI_limits.min = CMI_limits.min = 0;
    if (cal_item >= CAL_ITEM_FIRST_FI && cal_item <= CAL_ITEM_LAST_FI) {
        ir = cal_item - CAL_ITEM_FIRST_FI;
        offset_limits.min = FI_Summary[ir].offset_limit_min;
        offset_limits.max = FI_Summary[ir].offset_limit_max;
        gain_limits.min   = FI_Summary[ir].gain_limit_min;
        gain_limits.max   = FI_Summary[ir].gain_limit_max;
	FI_limits.min   = IRange_Summary[ir].FI_limit_min;
        FI_limits.max   = IRange_Summary[ir].FI_limit_max;
    } else if (cal_item >= CAL_ITEM_FIRST_MI && cal_item <= CAL_ITEM_LAST_MI) {
        ir = cal_item - CAL_ITEM_FIRST_MI;
        offset_limits.min = MI_Summary[ir].offset_limit_min;
        offset_limits.max = MI_Summary[ir].offset_limit_max;
        gain_limits.min   = MI_Summary[ir].gain_limit_min;
        gain_limits.max   = MI_Summary[ir].gain_limit_max;
	MI_limits.min   = IRange_Summary[ir].MI_limit_min;
        MI_limits.max   = IRange_Summary[ir].MI_limit_max;
    } else if (cal_item >= CAL_ITEM_FIRST_COMP_MI && cal_item <= CAL_ITEM_LAST_COMP_MI) {
        ir = cal_item - CAL_ITEM_FIRST_COMP_MI;
        offset_limits.min = MI_Comp_Summary[ir].offset_limit_min;
        offset_limits.max = MI_Comp_Summary[ir].offset_limit_max;
        gain_limits.min   = MI_Comp_Summary[ir].gain_limit_min;
        gain_limits.max   = MI_Comp_Summary[ir].gain_limit_max;
	CMI_limits.min   = IRange_Summary[ir].CMI_limit_min;
        CMI_limits.max   = IRange_Summary[ir].CMI_limit_max;
    } else {
         return false;
    }
    return true;
}

//-------------------------------------------------------------------
bool CSCSDPIN96Nvm::get_errors( TCalItem cal_item, TLimits& errors)
{
    int lvl;
    errors.min = errors.max = 0;
    if (cal_item == CAL_ITEM_Level_MV) {
        errors.min = MV_SummaryAll.errors_min;
        errors.max = MV_SummaryAll.errors_max;
    } else if (cal_item == CAL_ITEM_ADC) {
        errors.min = ADC_SummaryAll.errors_min;
        errors.max = ADC_SummaryAll.errors_max;
    } else if (cal_item == CAL_ITEM_DAC) {
        errors.min = DAC_SummaryAll.errors_min;
        errors.max = DAC_SummaryAll.errors_max;
    } else if (cal_item >= CAL_ITEM_FIRST_LEVEL && cal_item <= CAL_ITEM_LAST_LEVEL) {
        lvl = cal_item - CAL_ITEM_FIRST_LEVEL;
        errors.min = LevelSummary[lvl].errors_min;
        errors.max = LevelSummary[lvl].errors_max;
    } else if (cal_item == CAL_ITEM_Level_V_VForce16) {
        errors.min = LevelFV16SummaryAll.errors_min;
        errors.max = LevelFV16SummaryAll.errors_max;
    } else if (cal_item >= CAL_ITEM_FIRST_FI && cal_item <= CAL_ITEM_LAST_FI) {
       cerr << "Warning:  Call to get_errors(), should be get_enhanced_errors!" << endl;
    } else if (cal_item >= CAL_ITEM_FIRST_MI && cal_item <= CAL_ITEM_LAST_MI) {
       cerr << "Warning:  Call to get_errors(), should be get_enhanced_errors!" << endl;
    } else if (cal_item >= CAL_ITEM_FIRST_COMP_MI && cal_item <= CAL_ITEM_LAST_COMP_MI) {
       cerr << "Warning:  Call to get_errors(), should be get_enhanced_errors!" << endl;
    } else {
        return false;
    }
    return true;
}

bool CSCSDPIN96Nvm::get_enhanced_errors( TCalItem cal_item,
   TLimits& offset_errors, TLimits& gain_errors)
{
    int ir;
    offset_errors.min  = offset_errors.max  = 0;
    gain_errors.min    = gain_errors.max = 0;
    if (cal_item >= CAL_ITEM_FIRST_FI && cal_item <= CAL_ITEM_LAST_FI) {
        ir = cal_item - CAL_ITEM_FIRST_FI;
        offset_errors.min  = FI_Summary[ir].offset_min;
        offset_errors.max  = FI_Summary[ir].offset_max;
        gain_errors.min    = FI_Summary[ir].gain_min;
        gain_errors.max    = FI_Summary[ir].gain_max;
    } else if (cal_item >= CAL_ITEM_FIRST_MI && cal_item <= CAL_ITEM_LAST_MI) {
        ir = cal_item - CAL_ITEM_FIRST_MI;
        offset_errors.min  = MI_Summary[ir].offset_min;
        offset_errors.max  = MI_Summary[ir].offset_max;
        gain_errors.min    = MI_Summary[ir].gain_min;
        gain_errors.max    = MI_Summary[ir].gain_max;
    } else if (cal_item >= CAL_ITEM_FIRST_COMP_MI && cal_item <= CAL_ITEM_LAST_COMP_MI) {
        ir = cal_item - CAL_ITEM_FIRST_COMP_MI;
        offset_errors.min  = MI_Comp_Summary[ir].offset_min;
        offset_errors.max  = MI_Comp_Summary[ir].offset_max;
        gain_errors.min    = MI_Comp_Summary[ir].gain_min;
        gain_errors.max    = MI_Comp_Summary[ir].gain_max;
    } else {
        return false;
    }
    return true;
}

// PipelineCal

//-------------------------------------------------------------------
void CSCSDPIN96Nvm::setPipelineChanCor(const csc::UINT16 ch, const T_CLK10_CLK2P5& value)
{ 
    F_CLK10_CLK2P5_Chan[ch] = value; 
    Omni_Summary[ch].cor_val = (value.cal_value & 0xFFFF);
    Omni_Summary[ch].diag_run = 
    Omni_Summary[ch].cal_run =  
    Omni_Summary[ch].ver_run = 1;
    Omni_Summary[ch].diag_pass = 
    Omni_Summary[ch].cal_pass = 
    Omni_Summary[ch].ver_pass = value.valid;
}

//-------------------------------------------------------------------
void CSCSDPIN96Nvm::setPipelineUtilCor(const csc::UINT16 ch, const T_CLK10_CLK2P5& value)
    { F_CLK10_CLK2P5_Util[ch] = value; }

//-------------------------------------------------------------------
T_CLK10_CLK2P5& CSCSDPIN96Nvm::getPipelineChanCor(const csc::UINT16 ch, T_CLK10_CLK2P5& value)
    { value = F_CLK10_CLK2P5_Chan[ch]; return value; }

//-------------------------------------------------------------------
T_CLK10_CLK2P5& CSCSDPIN96Nvm::getPipelineUtilCor(const csc::UINT16 ch, T_CLK10_CLK2P5& value)
    { value = F_CLK10_CLK2P5_Util[ch]; return value; }

int CSCSDPIN96Nvm::fromPipeCalHwValue (const T_CLK10_CLK2P5& value)
{
    int d = value.cal_value >> 5;

    d &= ~(3 << 5);
    d += d >> 10;
    return d & 0x3f;
}
int CSCSDPIN96Nvm::toPipeCalHwValue (int taps)
{
    if(taps < 1 )
        return 1;
    if(taps > 62)
        taps = 62;
    if(taps > 31)
        return ((taps - 31) << 15) | (31 << 5);
    else
        return taps << 5;
}
// Adc related functions

//-------------------------------------------------------------------
void    CSCSDPIN96Nvm::setAdcCor( const double gain, const double offset) 
{
    ADC_SummaryAll.gain.cor_val_avg = AdcGainCor.cor_val = gain; 
    ADC_SummaryAll.gain.run_pass.diag.run_cnt = 
    ADC_SummaryAll.gain.run_pass.cal.run_cnt = 1;
    ADC_SummaryAll.gain.run_pass.diag.pass_cnt = 
    ADC_SummaryAll.gain.run_pass.cal.pass_cnt = (gain > 0.8 && gain < 1.2);
    ADC_SummaryAll.offset.cor_val_avg = AdcOffsetCor.cor_val = offset; 
    ADC_SummaryAll.offset.run_pass.diag.run_cnt = 
    ADC_SummaryAll.offset.run_pass.cal.run_cnt = 1;
    ADC_SummaryAll.offset.run_pass.diag.pass_cnt = 
    ADC_SummaryAll.offset.run_pass.cal.pass_cnt = (offset > -100e-3 && offset < 100e-3);
    AdcCalibrated = true;
}

//-------------------------------------------------------------------
double  CSCSDPIN96Nvm::getAdcGainCor()      
    { return AdcGainCor.cor_val; }

//-------------------------------------------------------------------
double  CSCSDPIN96Nvm::getAdcOffsetCor()    
    { return AdcOffsetCor.cor_val; }
    
// Vref related functions

//-------------------------------------------------------------------
void    CSCSDPIN96Nvm::setVrefCor( const double gain, const double offset) 
{
    DAC_SummaryAll.gain.cor_val_avg = VrefGainCor.cor_val = gain; 
    DAC_SummaryAll.gain.run_pass.diag.run_cnt = 
    DAC_SummaryAll.gain.run_pass.cal.run_cnt = 1;
    DAC_SummaryAll.gain.run_pass.diag.pass_cnt = 
    DAC_SummaryAll.gain.run_pass.cal.pass_cnt = (gain > 0.8 && gain < 1.2);
    DAC_SummaryAll.offset.cor_val_avg = VrefOffsetCor.cor_val = offset; 
    DAC_SummaryAll.offset.run_pass.diag.run_cnt = 
    DAC_SummaryAll.offset.run_pass.cal.run_cnt = 1;
    DAC_SummaryAll.offset.run_pass.diag.pass_cnt = 
    DAC_SummaryAll.offset.run_pass.cal.pass_cnt = (offset > -100e-3 && offset < 100e-3);
    VrefCalibrated = true;
}

//-------------------------------------------------------------------
double  CSCSDPIN96Nvm::getVrefGainCor()     
    { return VrefGainCor.cor_val; }

//-------------------------------------------------------------------
double  CSCSDPIN96Nvm::getVrefOffsetCor()      
    { return VrefOffsetCor.cor_val; }
    
// CalRes related functions

//-------------------------------------------------------------------
void    CSCSDPIN96Nvm::setCalRes           (const double *values)
{
    for (int i=0; i<pate::NUM_IR; i++) CalRes[i] = values[i]; 
    ResCalibrated = true;
}

//-------------------------------------------------------------------
double  CSCSDPIN96Nvm::getCalRes(const pate::IRangeSelect ir)     
    { return CalRes[ir]; }
    
// Level related functions

//-------------------------------------------------------------------
void    CSCSDPIN96Nvm::setLevelGainCor(const csc::UINT16 grpID, const pate::Level_Type lvl, const csc::UINT16 value) 
{
    unmap(grpID);
    for (i = beg; i <= end; i += step) LevelGainCor[i][lvl].cor_val = value;
}

//-------------------------------------------------------------------
void    CSCSDPIN96Nvm::setLevelOffsetCor(const csc::UINT16 grpID, const pate::Level_Type lvl, const csc::UINT16 value)
{
    unmap(grpID);
    for (i = beg; i <= end; i += step) LevelOffsetCor[i][lvl].cor_val = value;
}

//-------------------------------------------------------------------
csc::UINT16 CSCSDPIN96Nvm::getLevelGainCor  (const csc::UINT16 ch, const pate::Level_Type lvl)
    { return LevelGainCor[ch][lvl].cor_val; }

//-------------------------------------------------------------------
csc::UINT16 CSCSDPIN96Nvm::getLevelOffsetCor(const csc::UINT16 ch, const pate::Level_Type lvl)
    { return LevelOffsetCor[ch][lvl].cor_val; }

//-------------------------------------------------------------------
void    CSCSDPIN96Nvm::setLevelFV16GainCor(const csc::UINT16 grpID, const csc::UINT16 value) 
{
    unmap(grpID);
    for (i = beg; i <= end; i += step) LevelFV16GainCor[i].cor_val = value;
}

//-------------------------------------------------------------------
void    CSCSDPIN96Nvm::setLevelFV16OffsetCor(const csc::UINT16 grpID, const csc::UINT16 value)
{
    unmap(grpID);
    for (i = beg; i <= end; i += step) LevelFV16OffsetCor[i].cor_val = value;
}

//****************************************************************************
//* The following functions are used to read/write gain/offset DAC
//* calibration data from/to the EPROM.
//****************************************************************************

//-------------------------------------------------------------------
void CSCSDPIN96Nvm::setGainDacGainCor(const csc::UINT32 ch,
                                const csc::UINT32 segment, float value) 
{
    GainDacGainCor[ch / 2].cor_val[segment] = value;
}

//-------------------------------------------------------------------
void CSCSDPIN96Nvm::setGainDacOffsetCor(const csc::UINT32 ch,
                                const csc::UINT32 segment, float value) 
{
    GainDacOffsetCor[ch / 2].cor_val[segment] = value;
}

//-------------------------------------------------------------------
void CSCSDPIN96Nvm::setOffsetDacGainCor(const csc::UINT32 ch,
                                const csc::UINT32 segment, float value) 
{
    OffsetDacGainCor[ch / 2].cor_val[segment] = value;
}

//-------------------------------------------------------------------
void CSCSDPIN96Nvm::setOffsetDacOffsetCor(const csc::UINT32 ch,
                                const csc::UINT32 segment, float value) 
{
    OffsetDacOffsetCor[ch / 2].cor_val[segment] = value;
}

//-------------------------------------------------------------------
void CSCSDPIN96Nvm::initGainOffsetDac(void)
{

    for (unsigned chip=0; chip < NUM_CH_D96 / 2; chip++) {
       // Set defaults for the Gain and Offset DAC's.  There's one gain and
       // offset DAC per chip, not per channel.
       for (unsigned segment=0; segment < 4; segment++) {
           GainDacGainCor[chip].cor_val[segment]     = 1.0;
           GainDacOffsetCor[chip].cor_val[segment]   = 0.0;
           OffsetDacGainCor[chip].cor_val[segment]   = 1.0;
           OffsetDacOffsetCor[chip].cor_val[segment] = 0.0;
       }
    }

} // end CSCSDPIN96Nvm::initGainOffsetDac

//****************************************************************************
//* The following functions are used to calibrate data of GAIN/OFFSET DAC.
//****************************************************************************
const double gain_dac_seg[5]      = { 0.875,  0.9375, 1.0, 1.0625, 1.125 };
const double offset_dac_seg[5]    = {-0.432, -0.216,  0.0, 0.216,  0.432 };

//-------------------------------------------------------------------
float CSCSDPIN96Nvm::getGainDacValue(const csc::UINT16 ch, float expect_val)
{
    return(expect_val);
} // end CSCSDPIN96Nvm::getGainDacValue

//-------------------------------------------------------------------
float CSCSDPIN96Nvm::getOffsetDacValue(const csc::UINT16 ch, float expect_val)
{
    return(expect_val);
}  // end CSCSDPIN96Nvm::getOffsetDacValue

//-------------------------------------------------------------------
csc::UINT16 CSCSDPIN96Nvm::getLevelFV16GainCor  (const csc::UINT16 ch)
    { return LevelFV16GainCor[ch].cor_val; }

//-------------------------------------------------------------------
csc::UINT16 CSCSDPIN96Nvm::getLevelFV16OffsetCor(const csc::UINT16 ch)
    { return LevelFV16OffsetCor[ch].cor_val; }

// common functions
//-------------------------------------------------------------------
bool    CSCSDPIN96Nvm::getAdcCalibrated()
    { return AdcCalibrated; }

//-------------------------------------------------------------------
bool    CSCSDPIN96Nvm::getVrefCalibrated()
    { return VrefCalibrated; }

//-------------------------------------------------------------------
bool    CSCSDPIN96Nvm::getResCalibrated()
    { return ResCalibrated; }


//-------------------------------------------------------------------
bool    CSCSDPIN96Nvm::getRefLevelCalibrated()
    { return RefLevelCalibrated; }

//-------------------------------------------------------------------
bool    CSCSDPIN96Nvm::getCmpLevelsCalibrated()
    { return CmpLevelsCalibrated; }

//-------------------------------------------------------------------
bool    CSCSDPIN96Nvm::getDrvLevelsCalibrated()
    { return DrvLevelsCalibrated; }


//-------------------------------------------------------------------
bool    CSCSDPIN96Nvm::isDefaultValues()
{
    return !(AdcCalibrated
        && VrefCalibrated
        && ResCalibrated
        && RefLevelCalibrated
        && CmpLevelsCalibrated
        && DrvLevelsCalibrated
        && PpmuMVCalibrated
        && PipelineCalibrated
        && PpmuFICalibrated
        && PpmuMICalibrated
        && LevelFV16Calibrated
        );
}

//-------------------------------------------------------------------
void    CSCSDPIN96Nvm::setAdcCalibrated(const bool calibrated)
    { AdcCalibrated = calibrated; }

//-------------------------------------------------------------------
void    CSCSDPIN96Nvm::setVrefCalibrated(const bool calibrated)
    { VrefCalibrated = calibrated; }

//-------------------------------------------------------------------
void    CSCSDPIN96Nvm::setResCalibrated(const bool calibrated)
    { ResCalibrated = calibrated; }


//-------------------------------------------------------------------
void    CSCSDPIN96Nvm::setLevelFV16Calibrated(const bool calibrated)
    { LevelFV16Calibrated = calibrated; }

//-------------------------------------------------------------------
void    CSCSDPIN96Nvm::setRefLevelCalibrated(const bool calibrated)
    { RefLevelCalibrated = calibrated; }

//-------------------------------------------------------------------
void    CSCSDPIN96Nvm::setCmpLevelsCalibrated(const bool calibrated)
    { CmpLevelsCalibrated = calibrated; }

//-------------------------------------------------------------------
void    CSCSDPIN96Nvm::setDrvLevelsCalibrated(const bool calibrated)
    { DrvLevelsCalibrated = calibrated; }

//-------------------------------------------------------------------
void    CSCSDPIN96Nvm::setPipelineCalibrated(const bool calibrated)
    { PipelineCalibrated = calibrated; }


//-------------------------------------------------------------------
void    CSCSDPIN96Nvm::setVersionName(const char * SW_VERSION) 
    {strncpy(Version_str, SW_VERSION, 63); Version_str[63] = 0;}

//-------------------------------------------------------------------
void    CSCSDPIN96Nvm::setDateTimeNow()     
    {time_t t; time(&t); char tb[32]; strcpy(DateTime_str, ctime_r(&t, tb));}
    
// special (calibration related) functions


//-------------------------------------------------------------------
void    CSCSDPIN96Nvm::setVrefCP1( const double value) 
    { CP1 = value; }

//-------------------------------------------------------------------
void    CSCSDPIN96Nvm::setVrefCP2( const double value) 
    { CP2 = value; }

//-------------------------------------------------------------------
void    CSCSDPIN96Nvm::setVrefTP0( const double value) 
    { TP0 = value; }

//-------------------------------------------------------------------
void    CSCSDPIN96Nvm::setVrefTP1( const double value)
    { TP1 = value; }

//-------------------------------------------------------------------
void    CSCSDPIN96Nvm::setVrefTP2( const double value) 
    { TP2 = value; }

// Ppmu related


//-------------------------------------------------------------------
void    CSCSDPIN96Nvm::setPpmuMVCalibrated(const bool calibrated)
    { PpmuMVCalibrated = calibrated; }

//-------------------------------------------------------------------
void    CSCSDPIN96Nvm::setPpmuMVGainCor(const csc::UINT16 grpID, const double value) 
{
    unmap(grpID);
    for (i = beg; i <= end; i += step) PpmuMVGainCor[i].cor_val = value;
}

//-------------------------------------------------------------------
void    CSCSDPIN96Nvm::setPpmuMVOffsetCor(const csc::UINT16 grpID, const double value)
{
    unmap(grpID);
    for (i = beg; i <= end; i += step) PpmuMVOffsetCor[i].cor_val = value;
}

//-------------------------------------------------------------------
double CSCSDPIN96Nvm::getPpmuMVGainCor  (const csc::UINT16 ch)
    { return PpmuMVGainCor[ch].cor_val; }

//-------------------------------------------------------------------
double CSCSDPIN96Nvm::getPpmuMVOffsetCor  (const csc::UINT16 ch)
    { return PpmuMVOffsetCor[ch].cor_val; }


//-------------------------------------------------------------------
void    CSCSDPIN96Nvm::setPpmuFICalibrated(const bool calibrated)
    { PpmuFICalibrated = calibrated; }

//-------------------------------------------------------------------
void    CSCSDPIN96Nvm::setPpmuFIGainCor(const csc::UINT16 grpID, const csc::UINT16 ir, const csc::UINT16 value)
{
    unmap(grpID);
    for (i = beg; i <= end; i += step) PpmuFIGainCor[i][ir].cor_val = value;
}

//-------------------------------------------------------------------
void    CSCSDPIN96Nvm::setPpmuFIOffsetCor(const csc::UINT16 grpID, const csc::UINT16 ir, const csc::UINT16 value)
{
    unmap(grpID);
    for (i = beg; i <= end; i += step) PpmuFIOffsetCor[i][ir].cor_val = value;
}

//-------------------------------------------------------------------
csc::UINT16 CSCSDPIN96Nvm::getPpmuFIGainCor  (const csc::UINT16 ch, const csc::UINT16 ir)
    { return PpmuFIGainCor[ch][ir].cor_val; }

//-------------------------------------------------------------------
csc::UINT16 CSCSDPIN96Nvm::getPpmuFIOffsetCor  (const csc::UINT16 ch, const csc::UINT16 ir)
    { return PpmuFIOffsetCor[ch][ir].cor_val; }


//-------------------------------------------------------------------
void    CSCSDPIN96Nvm::setPpmuMICalibrated(const bool calibrated)
    { PpmuMICalibrated = calibrated; }

//-------------------------------------------------------------------
void    CSCSDPIN96Nvm::setPpmuMICompCalibrated(const bool calibrated)
{
   PpmuMICompCalibrated = calibrated;
}


//-------------------------------------------------------------------
void    CSCSDPIN96Nvm::setPpmuMICmrrCalibrated(const bool calibrated)
    { PpmuMICmrrCalibrated = calibrated; }

//-------------------------------------------------------------------
void    CSCSDPIN96Nvm::setPpmuMIGainCor(const csc::UINT16 grpID, 
                                const csc::UINT16 ir, const double value)
{
    unmap(grpID);
    for (i = beg; i <= end; i += step) PpmuMIGainCor[i][ir].cor_val = value;
}

//-------------------------------------------------------------------
void    CSCSDPIN96Nvm::setPpmuMIOffsetCor(const csc::UINT16 grpID, 
                                const csc::UINT16 ir, const double value)
{
    unmap(grpID);
    for (i = beg; i <= end; i += step) PpmuMIOffsetCor[i][ir].cor_val = value;
}


//-------------------------------------------------------------------
// Set gain / offset for Measure Current path through PMU comparators.
void CSCSDPIN96Nvm::setPpmuMIGainCompCor(const csc::UINT16 grpID, 
      const csc::UINT16 ir, const double vohValue, const double volValue)
{
    unmap(grpID);
    for (i = beg; i <= end; i += step) {
       PpmuMIGainVohCor[i][ir].cor_val = vohValue;
       PpmuMIGainVolCor[i][ir].cor_val = volValue;
    }
}

void CSCSDPIN96Nvm::setPpmuMIOffsetCompCor(const csc::UINT16 grpID, 
      const csc::UINT16 ir, const double vohValue, const double volValue)
{
    unmap(grpID);
    for (i = beg; i <= end; i += step) {
       PpmuMIOffsetVohCor[i][ir].cor_val = vohValue;
       PpmuMIOffsetVolCor[i][ir].cor_val = volValue;
    }
}

//-------------------------------------------------------------------
void    CSCSDPIN96Nvm::setPpmuMICmrrCor(const csc::UINT16 grpID, double value)
{
    unmap(grpID);
    for (i = beg; i <= end; i += step) PpmuMICmrr[i].cor_val = value;
}

//-------------------------------------------------------------------
double CSCSDPIN96Nvm::getPpmuMIGainCor  (const csc::UINT16 ch, const csc::UINT16 ir)
    { return PpmuMIGainCor[ch][ir].cor_val; }

//-------------------------------------------------------------------
double CSCSDPIN96Nvm::getPpmuMIOffsetCor  (const csc::UINT16 ch, const csc::UINT16 ir)
    { return PpmuMIOffsetCor[ch][ir].cor_val; }


//-------------------------------------------------------------------
// Return gain / offset for Measure Current path through PMU comparators.
bool CSCSDPIN96Nvm::getPpmuMIGainCompCor  (const csc::UINT16 ch,
   const csc::UINT16 ir, double& vohValue, double& volValue)
{
   vohValue = PpmuMIGainVohCor[ch][ir].cor_val;
   volValue = PpmuMIGainVolCor[ch][ir].cor_val;
   return true;
}

bool CSCSDPIN96Nvm::getPpmuMIOffsetCompCor  (const csc::UINT16 ch,
   const csc::UINT16 ir, double& vohValue, double& volValue)
{
   vohValue = PpmuMIOffsetVohCor[ch][ir].cor_val;
   volValue = PpmuMIOffsetVolCor[ch][ir].cor_val;
   return true;
}


//-------------------------------------------------------------------
void    CSCSDPIN96Nvm::unmap(csc::UINT16 grpID)
{
   const csc::UINT16 EVEN_CH = 3202+1;
   const csc::UINT16 ODD_CH = 3202+2;
   switch (grpID) {
      case 3202:      beg = 0; end = NUM_CH_D96-1; step = 1; break;
      case EVEN_CH:     beg = 0; end = NUM_CH_D96-1; step = 2; break;
      case ODD_CH:      beg = 1; end = NUM_CH_D96-1; step = 2; break;
      default:          beg = grpID; end = grpID; step = 1; break;
   }
}

//-------------------------------------------------------------------
void 
CSCSDPIN96Nvm::copyTgEdgeName ( OneTimingEdgeTypeAcCalValuesWithName& edgeAcCal,
				ENvmDataTag                           edgeType )
{
    strcpy ( edgeAcCal.edgeName, TgEdgeNameToEnumMap::getInstance( )->
	     getTgEdgeName ( edgeType ).c_str ( ) );
}

//-------------------------------------------------------------------
void 
CSCSDPIN96Nvm::setAcCalTgEdgeNames ( )
{

    copyTgEdgeName ( AcCal_DHL, et_AcCal_DHL );

    copyTgEdgeName ( AcCal_StrbZ, et_AcCal_StrbZ );

    copyTgEdgeName ( AcCal_StrbHZ, et_AcCal_StrbHZ );

    copyTgEdgeName ( AcCal_StrbLZ, et_AcCal_StrbLZ );

    copyTgEdgeName ( AcCal_StrbV, et_AcCal_StrbV );

    copyTgEdgeName ( AcCal_StrbHV, et_AcCal_StrbHV );

    copyTgEdgeName ( AcCal_StrbLV, et_AcCal_StrbLV );


    copyTgEdgeName ( AcCal_DL, et_AcCal_DL );
    copyTgEdgeName ( AcCal_DH, et_AcCal_DH );
    copyTgEdgeName ( AcCal_DHIZ, et_AcCal_DHIZ );

    copyTgEdgeName ( AcCal_CH, et_AcCal_CH );
    copyTgEdgeName ( AcCal_CL, et_AcCal_CL );
    copyTgEdgeName ( AcCal_OPENW, et_AcCal_OPENW );

}

//-------------------------------------------------------------------
void 
CSCSDPIN96Nvm::getAllAcTgEdgeTypes ( vector<int>& allTgEdgeTypes )
{
    const int c_numberOfEdgeTypes = 13;
    ENvmDataTag tgEdgeTypeEnums[ c_numberOfEdgeTypes ] = {
	et_DeskewDrvZ,   et_DeskewDrvH,  et_DeskewDrvL,   et_AcCal_DHL,
	et_DeskewExpH,   et_DeskewExpL,  et_AcCal_StrbZ,  et_AcCal_StrbHZ,
	et_AcCal_StrbLZ, et_AcCal_StrbV, et_AcCal_StrbHV, et_AcCal_StrbLV, 
	et_DeskewOW };

    allTgEdgeTypes.insert ( allTgEdgeTypes.end ( ), &tgEdgeTypeEnums[ 0 ], 
			    &tgEdgeTypeEnums[ c_numberOfEdgeTypes] );
		

}

//-------------------------------------------------------------------
void 
CSCSDPIN96Nvm::setAcCalibratedState ( bool  calibratedState )
{
    AcCalCalibrated = calibratedState;
}

//-------------------------------------------------------------------
void 
CSCSDPIN96Nvm::getAcCalibratedState ( bool& calibratedState )
{
    calibratedState = AcCalCalibrated;
}
    
//-------------------------------------------------------------------
void 
CSCSDPIN96Nvm::setAcCalRevLevel ( unsigned int majorNumber,
				  unsigned int minorNumber )
{
    AcCalRevLevel = ((majorNumber & 0xFF ) << 16 ) | (minorNumber & 0xFF );
}

//-------------------------------------------------------------------
void 
CSCSDPIN96Nvm::getAcCalRevLevel ( unsigned int& majorNumber,
				  unsigned int& minorNumber )
{
    majorNumber = (AcCalRevLevel >> 16 ) & 0xFF;
    minorNumber = ( AcCalRevLevel ) & 0xFF;
}

//-------------------------------------------------------------------
void 
CSCSDPIN96Nvm::setAcCalibrationDate ( const time_t& date )
{
	memcpy(&AcCal_Date, &date, 4); 
}

//-------------------------------------------------------------------
void 
CSCSDPIN96Nvm::getAcCalibrationDate ( time_t& date )
{
	time_t temp(0);

	memcpy(&temp, &AcCal_Date, 4);

    date = temp;
}

//-------------------------------------------------------------------
void 
CSCSDPIN96Nvm::setAcCalVenusType ( unsigned int venusType )
{
    AcCal_VenusType = venusType;
}

//-------------------------------------------------------------------
void
CSCSDPIN96Nvm::getAcCalVenusType ( unsigned int& venusType )
{
    venusType = AcCal_VenusType;
}

//-------------------------------------------------------------------
void 
CSCSDPIN96Nvm::setAcCalTimeScale ( double newTimeScale )
{
    double oldTimeScale = AcCal_TimeScale;
    AcCal_TimeScale     = newTimeScale;
    if ( newTimeScale == oldTimeScale ) return;
    updateTimeScale ( newTimeScale, oldTimeScale, AcCal_DHL.calValues );
    updateTimeScale ( newTimeScale, oldTimeScale, AcCal_StrbZ.calValues );
    updateTimeScale ( newTimeScale, oldTimeScale, AcCal_StrbHZ.calValues );
    updateTimeScale ( newTimeScale, oldTimeScale, AcCal_StrbLZ.calValues );
    updateTimeScale ( newTimeScale, oldTimeScale, AcCal_StrbV.calValues );
    updateTimeScale ( newTimeScale, oldTimeScale, AcCal_StrbHV.calValues );
    updateTimeScale ( newTimeScale, oldTimeScale, AcCal_StrbLV.calValues );
    updateTimeScale ( newTimeScale, oldTimeScale, AcCal_DH.calValues );
    updateTimeScale ( newTimeScale, oldTimeScale, AcCal_DL.calValues );
    updateTimeScale ( newTimeScale, oldTimeScale, AcCal_DHIZ.calValues );
    updateTimeScale ( newTimeScale, oldTimeScale, AcCal_CH.calValues );
    updateTimeScale ( newTimeScale, oldTimeScale, AcCal_CL.calValues );
    updateTimeScale ( newTimeScale, oldTimeScale, AcCal_OPENW.calValues );
}

void 
CSCSDPIN96Nvm::updateTimeScale ( double                        newTimeScale, 
				 double                        oldTimeScale, 
				 OneTimingEdgeTypeAcCalValues& calValues )
{

    double roundOff = newTimeScale / 2;

    for (  unsigned int chnl = 0 ; chnl < NUM_CH_D96; ++chnl ) {
	for ( unsigned int tg = 0 ; tg < NUM_TIMING_EDGES; ++tg ) {
	    if ( calValues[ chnl ][ tg ] == 0 ) continue;

	    double newScaledValue = (calValues[ chnl ][ tg ] * oldTimeScale ) / newTimeScale;

	    calValues[ chnl ][ tg ] = static_cast<unsigned int> (newScaledValue + roundOff );
	}
    }
}

//-------------------------------------------------------------------
void
CSCSDPIN96Nvm::getAcCalTimeScale ( double& timeScale )
{
    timeScale = AcCal_TimeScale;
}

//-------------------------------------------------------------------
OneTimingEdgeTypeAcCalValues&
CSCSDPIN96Nvm::getRefernaceToOneEdgeAcCalData ( ENvmDataTag  edgeType )
{
    OneTimingEdgeTypeAcCalValues* ptrCalValues = 0;

    switch ( edgeType ) {
    case et_AcCal_DHL    : ptrCalValues = &AcCal_DHL.calValues;    break;
    case et_AcCal_DH    : ptrCalValues = &AcCal_DH.calValues;    break;
    case et_AcCal_DL    : ptrCalValues = &AcCal_DL.calValues;    break;
    case et_AcCal_DHIZ    : ptrCalValues = &AcCal_DHIZ.calValues;    break;
    case et_AcCal_StrbZ  : ptrCalValues = &AcCal_StrbZ.calValues;  break;	
    case et_AcCal_StrbHZ : ptrCalValues = &AcCal_StrbHZ.calValues; break;
    case et_AcCal_StrbLZ : ptrCalValues = &AcCal_StrbLZ.calValues; break;
    case et_AcCal_StrbV  : ptrCalValues = &AcCal_StrbV.calValues;  break;
    case et_AcCal_StrbHV : ptrCalValues = &AcCal_StrbHV.calValues; break;
    case et_AcCal_StrbLV : ptrCalValues = &AcCal_StrbLV.calValues; break;
    case et_AcCal_CH   : ptrCalValues = &AcCal_CH.calValues;  break;
    case et_AcCal_CL   : ptrCalValues = &AcCal_CL.calValues;  break;
    case et_AcCal_OPENW     : ptrCalValues = &AcCal_OPENW.calValues;  break;
    default: assert ( 0 );
    }

    return *ptrCalValues;
}
    

//-------------------------------------------------------------------	    
OneTimingEdgeTypeAcCalValues&
CSCSDPIN96Nvm::getRefernaceToOneEdgeAcCalData ( const std::string&  edgeTypeName )
{
    ENvmDataTag edgeType = TgEdgeNameToEnumMap::getInstance ( )->getNvmEnum ( edgeTypeName );
    return getRefernaceToOneEdgeAcCalData ( edgeType );
}

//-------------------------------------------------------------------
bool
CSCSDPIN96Nvm::validAcEdgeType ( ENvmDataTag edgeType )
{
    return ( ( edgeType >= et_AcCal_Date && edgeType <= et_AcCal_OPENW ) ||
	     ( edgeType >= et_DeskewDrvH && edgeType <= et_DeskewOW ) );
}

//-------------------------------------------------------------------
bool
CSCSDPIN96Nvm::validAcEdgeType ( const std::string& edgeTypeName )
{
    ENvmDataTag edgeType = TgEdgeNameToEnumMap::getInstance ( )->getNvmEnum ( edgeTypeName );
    return validAcEdgeType( edgeType );
}

//-------------------------------------------------------------------
void 
CSCSDPIN96Nvm::clearAcCaldata ( )
{
    setAcCalTgEdgeNames ( );

    bzero ( &AcCal_DHL.calValues[0][0], sizeof ( AcCal_DHL.calValues) );
    bzero ( &AcCal_StrbZ.calValues[0][0], sizeof ( AcCal_StrbZ.calValues) );
    bzero ( &AcCal_StrbHZ.calValues[0][0], sizeof ( AcCal_StrbHZ.calValues) );
    bzero ( &AcCal_StrbLZ.calValues[0][0], sizeof ( AcCal_StrbLZ.calValues) );
    bzero ( &AcCal_StrbV.calValues[0][0], sizeof ( AcCal_StrbV.calValues) );
    bzero ( &AcCal_StrbHV.calValues[0][0], sizeof ( AcCal_StrbHV.calValues) );
    bzero ( &AcCal_StrbLV.calValues[0][0], sizeof ( AcCal_StrbLV.calValues) );
    bzero ( &DeskewDrvH.getDrvH ( ).calValues[0][0], sizeof ( DeskewDrvH.getDrvH ( ).calValues ) );
    bzero ( &DeskewDrvL.getDrvL ( ).calValues[0][0], sizeof ( DeskewDrvL.getDrvL ( ).calValues ) );
    bzero ( &DeskewDrvZ.getDrvZ ( ).calValues[0][0], sizeof ( DeskewDrvZ.getDrvZ ( ).calValues ) );
    bzero ( &DeskewExpH.cm0.getDeskewCompTimeT ().getExpH ().calValues[0][0], sizeof ( DeskewExpH.cm0.getDeskewCompTimeT ().getExpH ().calValues ) );
    bzero ( &DeskewExpL.cm1.getDeskewCompTimeT ().getExpL ().calValues[0][0], sizeof ( DeskewExpL.cm1.getDeskewCompTimeT ().getExpL ().calValues ) );
    bzero ( &DeskewOW.getOW ( ).calValues[0][0], sizeof ( DeskewOW.getOW ( ).calValues ) );
}

//-------------------------------------------------------------------
void 
CSCSDPIN96Nvm::setAcCalRegValue ( unsigned int  chnl,
				  ENvmDataTag   edgeType,
				  unsigned int  timingEdgeNumber,
				  unsigned int  acCalRegValue )
{
    if ( NUM_CH_D96 <= chnl ) { assert ( 0 ) ; return; }

    if ( !validAcEdgeType ( edgeType ) ) { assert ( 0 ) ; return; }

    if ( NUM_TIMING_EDGES <= timingEdgeNumber ) { assert ( 0 ); return; }

    double acCalValue = DPIN96FixtureCalLoader::tgCalRegValueToSecond ( acCalRegValue  );

    OneTimingEdgeTypeAcCalValues& refDestCalValues = getRefernaceToOneEdgeAcCalData ( edgeType );

    double half_AcCal_TimeScale = AcCal_TimeScale / 2;

    unsigned int scaledCalValue = static_cast<unsigned int>((acCalValue + half_AcCal_TimeScale) / AcCal_TimeScale) ;

    refDestCalValues[chnl][ timingEdgeNumber ] = scaledCalValue;
}


//-------------------------------------------------------------------
void 
CSCSDPIN96Nvm::setAcCalibrationData ( const std::string&                              edgeTypeName,
				      const std::vector< std::vector<unsigned int> >& acCalValues)
{

    if ( !validAcEdgeType ( edgeTypeName ) ) { assert ( 0 ) ; return; }

    OneTimingEdgeTypeAcCalValues& refDestCalValues = getRefernaceToOneEdgeAcCalData ( edgeTypeName );

    assert ( acCalValues.size ( ) == NUM_CH_D96 );

    for ( size_t chnl = 0 ; chnl < acCalValues.size ( ) ; ++chnl ) {

	const vector<unsigned int>& oneChnlCalData = acCalValues[ chnl ];

	assert ( oneChnlCalData.size ( ) == NUM_TIMING_EDGES );

	std::copy ( oneChnlCalData.begin ( ), oneChnlCalData.end ( ), 
		    &refDestCalValues[chnl][0] );
    }
}


//-------------------------------------------------------------------
void
CSCSDPIN96Nvm::getAcCalibrationData 
    (OneTimingEdgeTypeAcCalValuesWithName &OneVal, AllTgEdgeTypesCalValues &AllVal)
{
    const std::string &edgeTypeName = OneVal.edgeName;

    getAcCalibrationData (edgeTypeName, AllVal[edgeTypeName]);
}
void setCalValueSizes (std::vector< std::vector<unsigned int> >& acCalValues)
{
    acCalValues.resize ( NUM_CH_D96 );
    for ( size_t chnl = 0 ; chnl < NUM_CH_D96 ; ++chnl )
        acCalValues[chnl].resize(NUM_TIMING_EDGES );
}
void
CSCSDPIN96Nvm::getAcCalibrationData ( const std::string&                        edgeTypeName,
                      std::vector< std::vector<unsigned int> >& acCalValues)
{
    if ( !validAcEdgeType ( edgeTypeName ) ) { assert ( 0 ) ; return; }

    OneTimingEdgeTypeAcCalValues& refDestCalValues = getRefernaceToOneEdgeAcCalData ( edgeTypeName );

    setCalValueSizes(acCalValues);

    for ( size_t chnl = 0 ; chnl < NUM_CH_D96 ; ++chnl ) {

        std::copy ( &refDestCalValues[chnl][0], &refDestCalValues[chnl][NUM_TIMING_EDGES],
            acCalValues[ chnl ].begin ( ) );
    }
}
unsigned int avgOf2 (unsigned int x1, unsigned int x2)
{
    return (x1 + x2) / 2;
}
void CSCSDPIN96Nvm::calculateAcCalData 
  (OneTimingEdgeTypeAcCalValuesWithName &src1, OneTimingEdgeTypeAcCalValuesWithName &src2,
      OneTimingEdgeTypeAcCalValuesWithName &dest, AllTgEdgeTypesCalValues &AllVal)
{
    std::vector< std::vector<unsigned int> >
        &sv1 = AllVal[ src1.edgeName],
        &sv2 = AllVal[ src2.edgeName],
        &dsv = AllVal[ dest.edgeName];

    setCalValueSizes(dsv);
    for ( size_t chnl = 0 ; chnl < NUM_CH_D96 ; ++chnl ) 
        std::transform
            (sv1[chnl].begin(), sv1[chnl].end(), sv2[chnl].begin(), dsv[chnl].begin(), avgOf2);

}
class bumper
{
    unsigned int m_fudge;
public:
    bumper (double fudge)
    { m_fudge = static_cast <unsigned int> (fudge * 1e12); };
    unsigned int operator() (unsigned int n)
    { return n + m_fudge; };
};
void CSCSDPIN96Nvm::copyAcCalData
  (OneTimingEdgeTypeAcCalValuesWithName &src, OneTimingEdgeTypeAcCalValuesWithName &dest,
      AllTgEdgeTypesCalValues &AllVal, double fudge)
{
    std::vector< std::vector<unsigned int> >
        &srv = AllVal[ src.edgeName],
        &dsv = AllVal[ dest.edgeName];
    bumper bump (fudge);

    setCalValueSizes(dsv);
    for ( size_t chnl = 0 ; chnl < NUM_CH_D96 ; ++chnl ) 
        std::transform(srv[chnl].begin(), srv[chnl].end(), dsv[chnl].begin(), bump);
}

//-------------------------------------------------------------------
void 
CSCSDPIN96Nvm::getAcCalibrationData ( Dpin96AcCalNvmContainer& dpin96AcCALNvmContainer )
{
    getAcCalibratedState ( dpin96AcCALNvmContainer.m_tgCalibrated );
    getAcCalTimeScale ( dpin96AcCALNvmContainer.m_timeScale );
    getAcCalibrationDate ( dpin96AcCALNvmContainer.m_calDate );

    unsigned int venusType;
    getAcCalVenusType ( venusType );
    dpin96AcCALNvmContainer.m_venusType = static_cast<CSC::DMD::teVenusType>(venusType);
    getAcCalRevLevel ( dpin96AcCALNvmContainer.m_majorRev,
		       dpin96AcCALNvmContainer.m_minorRev);

    AllTgEdgeTypesCalValues&  allTgEdgeTypesCal = dpin96AcCALNvmContainer.m_allTgEdgeTypesCal;
    getAcCalibrationData ( AcCal_DH,     allTgEdgeTypesCal);
    getAcCalibrationData ( AcCal_DL,     allTgEdgeTypesCal);
    getAcCalibrationData ( AcCal_DHIZ,   allTgEdgeTypesCal);
    getAcCalibrationData ( AcCal_CH,     allTgEdgeTypesCal);
    getAcCalibrationData ( AcCal_CL,     allTgEdgeTypesCal);

    calculateAcCalData (AcCal_DH,    AcCal_DL, AcCal_DHL,    allTgEdgeTypesCal);
    calculateAcCalData (AcCal_CH,    AcCal_CL, AcCal_StrbZ,  allTgEdgeTypesCal);
    calculateAcCalData (AcCal_StrbZ, AcCal_CH, AcCal_StrbHZ, allTgEdgeTypesCal);
    calculateAcCalData (AcCal_StrbZ, AcCal_CL, AcCal_StrbLZ, allTgEdgeTypesCal);

    const double OW_fudge = 300e-12;  
    copyAcCalData (AcCal_StrbZ,  AcCal_OPENW,  allTgEdgeTypesCal, OW_fudge);
    copyAcCalData (AcCal_StrbZ,  AcCal_StrbV,  allTgEdgeTypesCal);
    copyAcCalData (AcCal_StrbHZ, AcCal_StrbHV, allTgEdgeTypesCal);
    copyAcCalData (AcCal_StrbLZ, AcCal_StrbLV, allTgEdgeTypesCal);
    // get the interslot calibration
    dpin96AcCALNvmContainer.m_interSlotCalValid    = isInterSlotCalValid ( );
    dpin96AcCALNvmContainer.m_interSlotCal         = getInterSlotCal ( );

    // get the slot2slot calibration
    dpin96AcCALNvmContainer.m_slot2SlotCalSet          = Slot2SlotCal.isSlot2SlotFlagSet ( );
    dpin96AcCALNvmContainer.m_slot2SlotCalValue        = Slot2SlotCal.getSlot2SlotCalValue ( );
}

//-------------------------------------------------------------------
void 
CSCSDPIN96Nvm::saveAcCalibrationData ( )
{
    set_eeprom ( );
}


//-------------------------------------------------------------------
//
void 
CSCSDPIN96Nvm::setPerChnlPathResistanceValidState ( bool validState )
{
    PerChnlPathResistanceSet = validState;
}

//-------------------------------------------------------------------
//
bool
CSCSDPIN96Nvm::isPerChnlPathResistanceValid (  )
{
    return PerChnlPathResistanceSet;
}

//-------------------------------------------------------------------
//
void 
CSCSDPIN96Nvm::setPerChnlPathResistance ( unsigned int chnl,
					  float       resistance )
{
    assert ( chnl < NUM_CH_D96 );
    if ( chnl > NUM_CH_D96 ) return;
    
    PerChnlPathResistance[ chnl ] = resistance;
}


//-------------------------------------------------------------------
//
float
CSCSDPIN96Nvm::getPerChnlPathResistance ( unsigned int chnl ) {
    assert ( chnl < NUM_CH_D96 );
    if ( chnl > NUM_CH_D96 ) return 0;
    
    if (PerChnlPathResistanceSet) {
    return PerChnlPathResistance[ chnl ];
}
    else {
	return(0.0);
    }
}

//-------------------------------------------------------------------
//
void
CSCSDPIN96Nvm::getPerChnlPathResistance ( std::vector<float>& resistance )
{

    resistance.clear ( );
    if (PerChnlPathResistanceSet) {
    resistance.insert ( resistance.end ( ), &PerChnlPathResistance[ 0 ], 
			&PerChnlPathResistance[ NUM_CH_D96 ] );
}

}


//-------------------------------------------------------------------
//
void
CSCSDPIN96Nvm::getPerChnlTdr ( std::vector<float>& tdr )
{
    tdr.clear ( );
    tdr.insert ( tdr.end ( ), &PerChannelTdr.m_achannelTdr[ 0 ], 
			&PerChannelTdr.m_achannelTdr[ NUM_CH_D96 ] );
}

//-------------------------------------------------------------------
//
void
CSCSDPIN96Nvm::setInterSlotCal ( float cal )
{
    InterSlotCal.m_interSlotCal = cal;
}

//-------------------------------------------------------------------
//
float
CSCSDPIN96Nvm::getInterSlotCal (  )
{
    return InterSlotCal.m_interSlotCal;
}
    
//-------------------------------------------------------------------
//
void
CSCSDPIN96Nvm::setInterSlotCalValidState ( bool validState )
{
    InterSlotCal.m_interSlotCalSet = validState;
}

//-------------------------------------------------------------------
//
bool
CSCSDPIN96Nvm::isInterSlotCalValid ( )
{
    return InterSlotCal.m_interSlotCalSet;
}

//-------------------------------------------------------------------
//
void
BaseCalStruct::baseInit ( )
{
    	m_version = m_slot = 0;
	for (int i = 0; i < 4; i++)
	    {
		m_calTemp[i] = 0.0;
		m_validTemp[i] = FALSE;
	    }
	m_validTime = m_validCRC = m_validSlot = m_validCRCSlot = m_defaultData = FALSE;		
	m_timeDate = time ( 0 );
	m_systemID [ 0 ] = '\0';
}

//-------------------------------------------------------------------
//
unsigned int
BaseCalStruct::getVersion ( )
{
    return m_version;
}

//-------------------------------------------------------------------
//
void
BaseCalStruct::setVersion ( unsigned int version )
{
    m_version = version;
}

//-------------------------------------------------------------------
//
char*
BaseCalStruct::getSystemID ( )
{
    return m_systemID;
}

//-------------------------------------------------------------------
//
void
BaseCalStruct::setSystemID ( char* systemID )
{
    for ( int i = 0; i < 20; i++ ){
	m_systemID[i] = systemID[i];
    }
}

//-------------------------------------------------------------------
//
csc::UINT32
BaseCalStruct::getCalSlot ( )
{

    return m_slot;
}

//-------------------------------------------------------------------
//
void
BaseCalStruct::setCalSlot ( csc::UINT32 slot )
{

    m_slot = slot;
}

//-------------------------------------------------------------------
//
void
BaseCalStruct::setCRCValid ( unsigned int crc, unsigned int m_crc  )
{
    if ( crc == m_crc)
	m_validCRC = true;
    else
	m_validCRC = false;
} 

//-------------------------------------------------------------------
//
void
BaseCalStruct::setCRCValid ( bool validCRC )
{
    m_validCRC = validCRC;
}

//-------------------------------------------------------------------
//
bool
BaseCalStruct::isCRCValid ( )
{
    return  m_validCRC;
}

//-------------------------------------------------------------------
//
void
BaseCalStruct::setSlotValid ( csc::UINT32 slot )
{
    if ( slot == m_slot )
	m_validSlot = true;
    else
	m_validSlot = false;
}

//-------------------------------------------------------------------
//
bool
BaseCalStruct::isSlotValid ( )
{
    return m_validSlot;
}

//-------------------------------------------------------------------
//
void
BaseCalStruct::setCRCSlotValid( )
{
    // if ( isCRCValid ( ) && isSlotValid ( ) )
    if ( isSlotValid ( ) )
	m_validCRCSlot =  true;
    else
	m_validCRCSlot =  false;
}

//-------------------------------------------------------------------
//
void
BaseCalStruct::setCRCSlotValid( bool validCRCSlot )
{
    m_validCRCSlot = validCRCSlot;
}

//-------------------------------------------------------------------
//
bool
BaseCalStruct::isCRCSlotValid( )
{
    return m_validCRCSlot;
}

//-------------------------------------------------------------------
//
void
BaseCalStruct::setTempValid ( float* calTemp )
{

    for ( int i = 0; i < 4; i++ )
	{
	    if ( fabs ( calTemp[i] - m_calTemp[i] ) < 0.0000001 )
		m_validTemp[i] = true;
	    else
		m_validTemp[i] =  false;
	}
}

//-------------------------------------------------------------------
//
bool*
BaseCalStruct::isTempValid ( )
{
    return m_validTemp;
}

//-------------------------------------------------------------------
//
float*
BaseCalStruct::getTemp ( )
{
    return m_calTemp;
}

//-------------------------------------------------------------------
//
void
BaseCalStruct::setTemp ( float* calTemp )
{
    for ( int i = 0; i < 4; i++ )
	{
	    m_calTemp[i] = calTemp[i];
	}
}

//-------------------------------------------------------------------
//
time_t
BaseCalStruct::getTimeDate ( )
{
	time_t temp(0);

	memcpy(&temp, &m_timeDate, 4);

    return temp;
}

//-------------------------------------------------------------------
//
void
BaseCalStruct::setTimeDate ( )
{
	time_t	temp(0);

	time (&temp);

	memcpy(&m_timeDate, &temp, 4);
}

//-------------------------------------------------------------------
//
void
BaseCalStruct::setTimeDate ( time_t caltime )
{
	memcpy(&m_timeDate, &caltime, 4); 
}

//-------------------------------------------------------------------
//
bool
BaseCalStruct::isTimeValid ( )
{

    return m_validTime;
}

//-------------------------------------------------------------------
//
void
BaseCalStruct::setTimeValid ( time_t timeDate )
{
	time_t	temp(0);
    struct tm t1;
    struct tm t2;
    struct tm * timeDate_ptr = &t1;
    gmtime_r ( &timeDate, timeDate_ptr  );
    struct tm * mtimeDate_ptr = &t2;
    gmtime_r ( &temp, mtimeDate_ptr );
    memcpy(&m_timeDate, &temp, 4); 
    if ( ( timeDate_ptr->tm_year == mtimeDate_ptr->tm_year ) &&
	 ( timeDate_ptr->tm_mon  == mtimeDate_ptr->tm_mon  ) &&
	 ( timeDate_ptr->tm_wday == mtimeDate_ptr->tm_wday ) )
	m_validTime = true; 
    else
	m_validTime = false; 
}

//-------------------------------------------------------------------
//
void
BaseCalStruct::setTimeValid ( bool timeValid )
{
    	m_validTime = timeValid;
}
 
//-------------------------------------------------------------------
//
void
BaseCalStruct::setDefaultData ( bool defaultData )
{
    m_defaultData = defaultData;
}

//-------------------------------------------------------------------
//
bool
BaseCalStruct::isDefaultData ( )
{
    return m_defaultData;
}

//-------------------------------------------------------------------
//
const unsigned int*
BaseCalStruct::getSignature ( )
{
    return m_signature;
}
    

//-------------------------------------------------------------------
//
void
VernierCalStruct::init ( )
{
    for ( int j = 0; j < ( ( NUM_CH_D96+4)*TGS_PER_CHAN ); j++ ){
	m_valid [j] = FALSE;
    }
    m_ch = 0;
    m_vernCrc = 0;
}


//-------------------------------------------------------------------
//
void
VernierCalStruct::setVernDelayData ( VernierCalStruct& vernCalStruct )
{
    for ( int i = 0; i < TGS_PER_CHAN*(NUM_CH_D96+4); i++ )
	m_Delays[i] = vernCalStruct.m_Delays[i];
}


//-------------------------------------------------------------------
//
void
VernierCalStruct::setVernCalValid ( VernierCalStruct& vernCalStruct )
{
    for ( int i = 0; i < TGS_PER_CHAN*(NUM_CH_D96+4); i++ )
        {
            m_valid[i] = vernCalStruct.m_valid[i];
        }
}

//-------------------------------------------------------------------
//
csc::UINT32
VernierCalStruct::getVernCalCh ( )
{
    
    return m_ch;

}

//-------------------------------------------------------------------
//
void
VernierCalStruct::setVernCalCh ( csc::UINT32 ch )
{
    
    m_ch = ch;

}

//-------------------------------------------------------------------
//
crc_t
VernierCalStruct::getVernCRC ( )
{
    return m_vernCrc;
}

//-------------------------------------------------------------------
//
void
VernierCalStruct::setVernCRC ( crc_t crc  )
{
    m_vernCrc = crc;
}

//-------------------------------------------------------------------
//
void
Slot2SlotCalStruct::init ( )
{
    m_slot2SlotCalSet = FALSE;
    m_slot2SlotCalVal = 0;
    for ( int i = 0; i < NUM_CH_D96; i++ )
	{
	    m_slot2SlotCalIncident[ i ] = 0.0;
	    m_validIncident[i] = false;
	}
    m_s2sCrc = 0;
}

//-------------------------------------------------------------------
//
void
Slot2SlotCalStruct::setSlot2SlotFlag ( bool s2sCalSet )
{
    m_slot2SlotCalSet = s2sCalSet;
}

//-------------------------------------------------------------------
//
bool
Slot2SlotCalStruct::isSlot2SlotFlagSet ( )
{
    return m_slot2SlotCalSet;
}

//-------------------------------------------------------------------
//
void
Slot2SlotCalStruct::setSlot2SlotCalValue ( float s2sCalVal )
{
    m_slot2SlotCalVal = s2sCalVal;
}

//-------------------------------------------------------------------
//
float
Slot2SlotCalStruct::getSlot2SlotCalValue ( )
{
    return m_slot2SlotCalVal;
}

//-------------------------------------------------------------------
//
void
Slot2SlotCalStruct::setSlotCalIncident( float* s2sIncident )
{
    for ( int i = 0; i < NUM_CH_D96; i++ )
	{
	    m_slot2SlotCalIncident[ i ] = s2sIncident[i];
	}
}

//-------------------------------------------------------------------
//
float*
Slot2SlotCalStruct::getSlotCalIncident( )
{
    return m_slot2SlotCalIncident;
}

//-------------------------------------------------------------------
//
unsigned int
Slot2SlotCalStruct::getS2SCRC ( )
{
    return m_s2sCrc;
}

//-------------------------------------------------------------------
//
void
Slot2SlotCalStruct::setS2SCRC ( unsigned int crc  )
{
    m_s2sCrc = crc;
}

//-------------------------------------------------------------------
//
void
TempBaselineCalStruct::init ( )
{
    for (int i=0; i<NUM_CH_D96/2; i++)
	{
	    m_venusTemp[i] = 0.0;
	}
    for (int i=0; i<NUM_CH_D96; i++)
	{
	    m_tIncident[i] = 0.0;
	}
    m_tempBLCrc = 0;
}

//-------------------------------------------------------------------
//
float*
TempBaselineCalStruct::getVenusTemp ( )
{
    return m_venusTemp;
}

//-------------------------------------------------------------------
//
void
TempBaselineCalStruct::setVenusTemp ( float* venusTemp )
{
    for ( int i = 0; i < 48; i++ )
	{
	    m_venusTemp[i] = venusTemp[i];
	}
    
}

//-------------------------------------------------------------------
//
float*
TempBaselineCalStruct::getIncident ( )
{
    return m_tIncident;
}

//-------------------------------------------------------------------
//
void
TempBaselineCalStruct::setIncident ( float* tIncident )
{
    for ( int i = 0; i < NUM_CH_D96; i++ )
	{
	    m_tIncident[i] = tIncident[i];
	}
}
 
//-------------------------------------------------------------------
//
unsigned int
TempBaselineCalStruct::getTempBLCRC ( )
{
    return m_tempBLCrc;
}

//-------------------------------------------------------------------
//
void
TempBaselineCalStruct::setTempBLCRC ( unsigned int crc  )
{
    m_tempBLCrc = crc;
}
 
//-------------------------------------------------------------------
//
OneTimingEdgeTypeAcCalValuesWithName&
DeskewCompareTimesStruct::getExpH ( )
{
    return m_eh;
}

//-------------------------------------------------------------------
//
void
DeskewCompareTimesStruct::setExpH ( OneTimingEdgeTypeAcCalValuesWithName& eh )
{
    m_eh = eh;
}

//-------------------------------------------------------------------
//
OneTimingEdgeTypeAcCalValuesWithName&
DeskewCompareTimesStruct::getExpL ( )
{
    return m_el;
}

//-------------------------------------------------------------------
//
void
DeskewCompareTimesStruct::setExpL ( OneTimingEdgeTypeAcCalValuesWithName& el )
{
    m_el = el;
}

//-------------------------------------------------------------------
//
OneTimingEdgeTypeAcCalValuesWithName&
DeskewCompareTimesStruct::getNExpL ( )
{
    return m_nel;
}

//-------------------------------------------------------------------
//
void
DeskewCompareTimesStruct::setNExpL ( OneTimingEdgeTypeAcCalValuesWithName& nel )
{
    m_nel = nel;
}

//-------------------------------------------------------------------
//
void
DeskewDriveHStruct::init ( )
{
    m_ch0_delta = 0.0;	
}

//-------------------------------------------------------------------
//
OneTimingEdgeTypeAcCalValuesWithName&
DeskewDriveHStruct::getDrvH ( )
{
    return m_dh;
}

//-------------------------------------------------------------------
//
void
DeskewDriveHStruct::setDrvH ( OneTimingEdgeTypeAcCalValuesWithName& dh )
{
    m_dh =dh;
}

//-------------------------------------------------------------------
//
OneTimingEdgeTypeAcCalValuesWithName&
DeskewDriveLStruct::getDrvL ( )
{
    return m_dl;
}

//-------------------------------------------------------------------
//
void
DeskewDriveLStruct::setDrvL ( OneTimingEdgeTypeAcCalValuesWithName& dl )
{
    m_dl =dl;
}

//-------------------------------------------------------------------
//
OneTimingEdgeTypeAcCalValuesWithName&
DeskewDriveZStruct::getDrvZ ( )
{
    return m_dz;
}

//-------------------------------------------------------------------
//
void
DeskewDriveZStruct::setDrvZ ( OneTimingEdgeTypeAcCalValuesWithName& dz )
{
    m_dz =dz;
}

//-------------------------------------------------------------------
//
crc_t
DeskewDriveZStruct::getDrvCRC ( )
{
    return m_drvCrc;
}

//-------------------------------------------------------------------
//
void
DeskewDriveZStruct::setDrvCRC ( crc_t crc  )
{
    m_drvCrc = crc;
}

//-------------------------------------------------------------------
//
float
DeskewDriveHStruct::getChnl0Delta ( )
{
    return m_ch0_delta;
}

//-------------------------------------------------------------------
//
void
DeskewDriveHStruct::setChnl0Delta ( float ch0_delta )
{
    m_ch0_delta = ch0_delta;
}


//-------------------------------------------------------------------
//
bool
DeskewCompareHStruct::getFinal ( )
{
    return m_final;
}

//-------------------------------------------------------------------
//
void
DeskewCompareHStruct::setFinal ( bool final )
{
    m_final = final;
}

//-------------------------------------------------------------------
//
time_t
DeskewCompareHStruct::getPrelimTime ( )
{
	time_t temp(0);

	memcpy(&temp, &m_prelim, 4);
    return temp;
}

//-------------------------------------------------------------------
//
void
DeskewCompareHStruct::setPrelimTime ( time_t prelim )
{
	memcpy(&m_prelim, &prelim, 4);
}

//-------------------------------------------------------------------
//
DeskewCompareTimesStruct&
DeskewCompareModesStruct::getDeskewCompTimeT ( )
{
    return m_t;
}


//-------------------------------------------------------------------
//
DeskewCompareTimesStruct&
DeskewCompareModesStruct::getDeskewCompTimeZ ( )
{
    return m_z;
}


//-------------------------------------------------------------------
//
DeskewCompareTimesStruct&
DeskewCompareModesStruct::getDeskewCompTimeT2 ( )
{
    return m_t2;
}


//-------------------------------------------------------------------
//
DeskewCompareTimesStruct&
DeskewCompareModesStruct::getDeskewCompTimeZ2 ( )
{
    return m_z2;
}


//-------------------------------------------------------------------
//
OneTimingEdgeTypeAcCalValuesWithName&
DeskewCompareOWStruct::getOW ( )
{
    return m_ow;
}

//-------------------------------------------------------------------
//
void
DeskewCompareOWStruct::setOW ( OneTimingEdgeTypeAcCalValuesWithName& ow )
{
    m_ow = ow;
}
    
//-------------------------------------------------------------------
//
crc_t
DeskewCompareOWStruct::getExpCRC ( )
{
    return m_expCrc;
}

//-------------------------------------------------------------------
//
void
DeskewCompareOWStruct::setExpCRC ( crc_t crc  )
{
    m_expCrc = crc;
}

//-------------------------------------------------------------------
//
void
VernierTempFactorsStruct::init ( )
{
    for ( int i = 0; i < 100; i++ )
	{
	    m_searchFactors[i] = 1.0;
	    m_averageGateDelayPs[i] = (unsigned char)120;
	}
}


//-------------------------------------------------------------------
//
void
CSCSDPIN96Nvm::setVernPicoNanoCalData ( VernierCalStruct& vernCalStruct )
{
    VernierCal.setVersion       ( vernCalStruct.getVersion( ) );     
    VernierCal.setTimeDate      ( );    
    VernierCal.setSystemID      ( vernCalStruct.getSystemID( ) );
    VernierCal.setCalSlot       ( vernCalStruct.getCalSlot( ) );       
    VernierCal.setTemp          ( vernCalStruct.getTemp( ) );
    VernierCal.setTempValid     ( vernCalStruct.getTemp( ) );
    VernierCal.setTimeValid     ( VernierCal.getTimeDate( ) );   
    VernierCal.setSlotValid     ( vernCalStruct.getCalSlot( ) );   
    VernierCal.setDefaultData   ( vernCalStruct.isDefaultData ( ) ); 
    VernierCal.setVernDelayData ( vernCalStruct ); 
    VernierCal.setVernCalValid  ( vernCalStruct );
    VernierCal.setVernCalCh     ( vernCalStruct.getVernCalCh( ) );
    VernierCal.setCRCValid      ( vernCalStruct.isCRCValid( ) );
    VernierCal.setCRCSlotValid  ( vernCalStruct.isCRCSlotValid ( ) ) ;
    VernierCal.setVernCRC       ( CalcCRC ( sizeof(VernierCal) - sizeof(crc_t), (char* )&VernierCal) );
    setAcCalTypeOneTimeFactory ( );
}

//-------------------------------------------------------------------
//
VernierCalStruct&
CSCSDPIN96Nvm::getVernPicoNanoCalData ( VernierCalStruct& vernCalStruct )
{
    vernCalStruct.setVersion        ( VernierCal.getVersion( ) );     	    
    vernCalStruct.setTimeDate       ( VernierCal.getTimeDate( ) );    
    vernCalStruct.setSystemID       ( VernierCal.getSystemID( ) );
    vernCalStruct.setCalSlot        ( VernierCal.getCalSlot( ) );     
    vernCalStruct.setTemp           ( VernierCal.getTemp( ) );
    vernCalStruct.setTempValid      ( VernierCal.getTemp( ) );
    vernCalStruct.setTimeValid      ( VernierCal.isTimeValid ( ) );   
    vernCalStruct.setSlotValid      ( VernierCal.getCalSlot( ) );   
    vernCalStruct.setDefaultData    ( VernierCal.isDefaultData ( ) );  
    vernCalStruct.setVernDelayData  ( VernierCal );  
    vernCalStruct.setVernCalValid   ( VernierCal );
    vernCalStruct.setVernCalCh      ( VernierCal.getVernCalCh( ) );
    vernCalStruct.setVernCRC        ( CalcCRC ( sizeof(VernierCal) - sizeof(crc_t), (char* )&VernierCal ) );
    vernCalStruct.setCRCValid       ( vernCalStruct.getVernCRC( ), VernierCal.getVernCRC( ) );
    vernCalStruct.setCRCSlotValid   ( );
    return vernCalStruct;
}

//-------------------------------------------------------------------
//
VernierCalStruct&
CSCSDPIN96Nvm::initVernPicoNanoCalData ( VernierCalStruct& vernCalStruct )
{
	getVernPicoNanoCalData ( vernCalStruct );
	return vernCalStruct;
}

//-------------------------------------------------------------------
//
void
CSCSDPIN96Nvm::setSlot2SlotCalData ( Slot2SlotCalStruct& s2sCalStruct )
{
    Slot2SlotCal.setVersion           ( s2sCalStruct.getVersion( ) );     
    Slot2SlotCal.setTimeDate          ( );    
    Slot2SlotCal.setSystemID          ( s2sCalStruct.getSystemID( ) );
    Slot2SlotCal.setCalSlot           ( s2sCalStruct.getCalSlot( ) );       
    Slot2SlotCal.setTemp              ( s2sCalStruct.getTemp( ) );
    Slot2SlotCal.setTempValid         ( s2sCalStruct.getTemp( ) );
    Slot2SlotCal.setTimeValid         ( Slot2SlotCal.getTimeDate( ) );   
    Slot2SlotCal.setSlotValid         ( s2sCalStruct.getCalSlot( ) );   
    Slot2SlotCal.setDefaultData       ( s2sCalStruct.isDefaultData ( ) ); 
    Slot2SlotCal.setSlot2SlotFlag     ( s2sCalStruct.isSlot2SlotFlagSet ( ) );
    Slot2SlotCal.setSlot2SlotCalValue ( s2sCalStruct.getSlot2SlotCalValue ( ) );
    Slot2SlotCal.setSlotCalIncident   ( s2sCalStruct.getSlotCalIncident ( ) );
    Slot2SlotCal.setCRCValid          ( s2sCalStruct.isCRCValid ( ) );
    Slot2SlotCal.setCRCSlotValid      ( s2sCalStruct.isCRCSlotValid ( ) );
    Slot2SlotCal.setS2SCRC            ( CalcCRC ( sizeof(Slot2SlotCal) - sizeof(crc_t), (char* )&Slot2SlotCal ) );
    setAcCalTypeOneTimeFactory ( );
}

//-------------------------------------------------------------------
//
Slot2SlotCalStruct&
CSCSDPIN96Nvm::getSlot2SlotCalData ( Slot2SlotCalStruct& s2sCalStruct )
{
    s2sCalStruct.setVersion           ( Slot2SlotCal.getVersion( ) );     
    s2sCalStruct.setTimeDate          ( Slot2SlotCal.getTimeDate( ) );
    s2sCalStruct.setSystemID          ( Slot2SlotCal.getSystemID( ) );
    s2sCalStruct.setCalSlot           ( Slot2SlotCal.getCalSlot( ) );       
    s2sCalStruct.setTemp              ( Slot2SlotCal.getTemp( ) );
    s2sCalStruct.setTempValid         ( Slot2SlotCal.getTemp( ) );
    s2sCalStruct.setTimeValid         ( Slot2SlotCal.isTimeValid ( ) );   
    s2sCalStruct.setSlotValid         ( Slot2SlotCal.getCalSlot( ) );   
    s2sCalStruct.setDefaultData       ( Slot2SlotCal.isDefaultData ( ) ); 
    s2sCalStruct.setSlot2SlotFlag     ( Slot2SlotCal.isSlot2SlotFlagSet ( ) );
    s2sCalStruct.setSlot2SlotCalValue ( Slot2SlotCal.getSlot2SlotCalValue ( ) );
    s2sCalStruct.setSlotCalIncident   ( Slot2SlotCal.getSlotCalIncident ( ) );
    s2sCalStruct.setS2SCRC            ( CalcCRC ( sizeof(Slot2SlotCal) - sizeof(crc_t), (char* )&Slot2SlotCal ) );
    s2sCalStruct.setCRCValid          ( s2sCalStruct.getS2SCRC( ), Slot2SlotCal.getS2SCRC( ) );
    s2sCalStruct.setCRCSlotValid      ( );
    return s2sCalStruct;
}

//-------------------------------------------------------------------
//
Slot2SlotCalStruct&
CSCSDPIN96Nvm::initSlot2SlotCalData ( Slot2SlotCalStruct& s2sCalStruct )
{
    getSlot2SlotCalData ( s2sCalStruct );
    return s2sCalStruct;
}

//-------------------------------------------------------------------
//
void
CSCSDPIN96Nvm::setTempBaselineCalData ( TempBaselineCalStruct& tempBaselineStruct )
{
    TempBaselineCal.setVersion       ( tempBaselineStruct.getVersion ( ) );
    TempBaselineCal.setTimeDate      ( );
    TempBaselineCal.setSystemID      ( tempBaselineStruct.getSystemID ( ) );
    TempBaselineCal.setCalSlot       ( tempBaselineStruct.getCalSlot ( ) );
    TempBaselineCal.setTemp          ( tempBaselineStruct.getTemp ( ) );
    TempBaselineCal.setTempValid     ( tempBaselineStruct.getTemp ( ) );
    TempBaselineCal.setTimeValid     ( TempBaselineCal.getTimeDate ( ) );
    TempBaselineCal.setSlotValid     ( tempBaselineStruct.getCalSlot ( ) );
    TempBaselineCal.setDefaultData   ( tempBaselineStruct.isDefaultData ( ) );
    TempBaselineCal.setVenusTemp     ( tempBaselineStruct.getVenusTemp ( ) );
    TempBaselineCal.setIncident      ( tempBaselineStruct.getIncident ( ) );
    TempBaselineCal.setCRCValid      ( tempBaselineStruct.isCRCValid ( ) );
    TempBaselineCal.setCRCSlotValid  ( tempBaselineStruct.isCRCSlotValid ( ) );
    TempBaselineCal.setTempBLCRC     ( CalcCRC ( sizeof(TempBaselineCal) - sizeof(crc_t), (char* )&TempBaselineCal ) );
    setAcCalTypeOneTimeFactory ( );
}

//-------------------------------------------------------------------
//
TempBaselineCalStruct&
CSCSDPIN96Nvm::getTempBaselineCalData ( TempBaselineCalStruct& tempBaselineStruct )
{
    tempBaselineStruct.setVersion       ( TempBaselineCal.getVersion ( ) );
    tempBaselineStruct.setTimeDate      ( TempBaselineCal.getTimeDate ( ) );
    tempBaselineStruct.setSystemID      ( TempBaselineCal.getSystemID ( ) );
    tempBaselineStruct.setCalSlot       ( TempBaselineCal.getCalSlot ( ) );
    tempBaselineStruct.setTemp          ( TempBaselineCal.getTemp ( ) );
    tempBaselineStruct.setTempValid     ( TempBaselineCal.getTemp ( ) );
    tempBaselineStruct.setTimeValid     ( TempBaselineCal.isTimeValid ( ) );
    tempBaselineStruct.setSlotValid     ( TempBaselineCal.getCalSlot ( ) );
    tempBaselineStruct.setDefaultData   ( TempBaselineCal.isDefaultData ( ) );
    tempBaselineStruct.setVenusTemp     ( TempBaselineCal.getVenusTemp ( ) );
    tempBaselineStruct.setIncident      ( TempBaselineCal.getIncident ( ) );
    tempBaselineStruct.setTempBLCRC     ( CalcCRC ( sizeof(TempBaselineCal) - sizeof(crc_t), (char* )&TempBaselineCal ) );
    tempBaselineStruct.setCRCValid      ( tempBaselineStruct.getTempBLCRC( ), TempBaselineCal.getTempBLCRC( ) );
    tempBaselineStruct.setCRCSlotValid  ( );
    return tempBaselineStruct;
}

//-------------------------------------------------------------------
//
TempBaselineCalStruct&
CSCSDPIN96Nvm::initTempBaselineCalData ( TempBaselineCalStruct& tempBaselineStruct )
{
    getTempBaselineCalData ( tempBaselineStruct );
    return tempBaselineStruct;
}

//-------------------------------------------------------------------
//
void
CSCSDPIN96Nvm::setDeskewDriveHCalData ( DeskewDriveStruct& deskewDrvStruct )
{
    DeskewDrvH.setVersion       ( deskewDrvStruct.drvhs.getVersion ( ) );
    DeskewDrvH.setTimeDate      ( );
    DeskewDrvH.setSystemID      ( deskewDrvStruct.drvhs.getSystemID ( ) );
    DeskewDrvH.setCalSlot       ( deskewDrvStruct.drvhs.getCalSlot ( ) );
    DeskewDrvH.setTemp          ( deskewDrvStruct.drvhs.getTemp ( ) );
    DeskewDrvH.setTempValid     ( deskewDrvStruct.drvhs.getTemp ( ) );
    DeskewDrvH.setTimeValid     ( DeskewDrvH.getTimeDate ( ) );
    DeskewDrvH.setSlotValid     ( deskewDrvStruct.drvhs.getCalSlot ( ) );
    DeskewDrvH.setDefaultData   ( deskewDrvStruct.drvhs.isDefaultData ( ) );
    DeskewDrvH.setChnl0Delta    ( deskewDrvStruct.drvhs.getChnl0Delta ( ) );
    DeskewDrvH.setDrvH          ( deskewDrvStruct.drvhs.getDrvH ( ) );
    DeskewDrvH.setCRCValid      ( deskewDrvStruct.drvhs.isCRCValid ( ) );
    DeskewDrvH.setCRCSlotValid  ( deskewDrvStruct.drvhs.isCRCSlotValid ( ) );
    setOldDrvH                  ( deskewDrvStruct.drvhs.getDrvH ( ) );
}

//-------------------------------------------------------------------
//
DeskewDriveStruct&
CSCSDPIN96Nvm::getDeskewDriveHCalData ( DeskewDriveStruct& deskewDrvStruct )
{
    deskewDrvStruct.drvhs.setVersion         ( DeskewDrvH.getVersion ( ) );   
    deskewDrvStruct.drvhs.setTimeDate        ( DeskewDrvH.getTimeDate ( ) );  
    deskewDrvStruct.drvhs.setSystemID        ( DeskewDrvH.getSystemID ( ) );  
    deskewDrvStruct.drvhs.setCalSlot         ( DeskewDrvH.getCalSlot ( ) );   
    deskewDrvStruct.drvhs.setTemp            ( DeskewDrvH.getTemp ( ) );      
    deskewDrvStruct.drvhs.setTempValid       ( DeskewDrvH.getTemp ( ) );  
    deskewDrvStruct.drvhs.setTimeValid       ( DeskewDrvH.isTimeValid ( ) );  
    deskewDrvStruct.drvhs.setSlotValid       ( DeskewDrvH.getCalSlot ( ) );   
    deskewDrvStruct.drvhs.setDefaultData     ( DeskewDrvH.isDefaultData ( ) );	
    deskewDrvStruct.drvhs.setChnl0Delta ( DeskewDrvH.getChnl0Delta ( ) );	
    deskewDrvStruct.drvhs.setDrvH       ( DeskewDrvH.getDrvH ( ) );
    return deskewDrvStruct;
}


//-------------------------------------------------------------------
//
void
CSCSDPIN96Nvm::setDeskewDriveLCalData ( DeskewDriveStruct& deskewDrvStruct )
{
    DeskewDrvL.setDrvL ( deskewDrvStruct.drvls.getDrvL ( ) );
    setOldDrvL         ( deskewDrvStruct.drvls.getDrvL ( ) );
}

//-------------------------------------------------------------------
//
DeskewDriveStruct&
CSCSDPIN96Nvm::getDeskewDriveLCalData ( DeskewDriveStruct& deskewDrvStruct )
{
    deskewDrvStruct.drvls.setDrvL ( DeskewDrvL.getDrvL ( ) );
    return deskewDrvStruct;
}


//-------------------------------------------------------------------
//
void
CSCSDPIN96Nvm::setDeskewDriveZCalData ( DeskewDriveStruct& deskewDrvStruct )
{
    DeskewDrvZ.setDrvZ ( deskewDrvStruct.drvzs.getDrvZ ( ) );
    setOldDrvHZ        ( deskewDrvStruct.drvzs.getDrvZ ( ) );
}

//-------------------------------------------------------------------
//
DeskewDriveStruct&
CSCSDPIN96Nvm::getDeskewDriveZCalData ( DeskewDriveStruct& deskewDrvStruct )
{
    deskewDrvStruct.drvzs.setDrvZ         ( DeskewDrvZ.getDrvZ ( ) ); 	
    return deskewDrvStruct;
}


//-------------------------------------------------------------------
//
void
CSCSDPIN96Nvm::setDeskewDriveCalData ( DeskewDriveStruct& deskewDrvStruct )
{
    setDeskewDriveHCalData ( deskewDrvStruct );
    setDeskewDriveLCalData ( deskewDrvStruct );
    setDeskewDriveZCalData ( deskewDrvStruct );
    setAcCalTypeOneTimeFactory ( );
    DeskewDrvZ.setDrvCRC   (CalcCRC(sizeof(DeskewDrvH),(char* )&DeskewDrvH) +
			    CalcCRC(sizeof(DeskewDrvL),(char* )&DeskewDrvL) +
			    CalcCRC(sizeof(DeskewDrvZ)- sizeof(crc_t),(char* )&DeskewDrvZ));
    setAcCalibratedState ( true );
    AcCal_TimeScale = 1e-12;
}

//-------------------------------------------------------------------
//
DeskewDriveStruct&
CSCSDPIN96Nvm::getDeskewDriveCalData ( DeskewDriveStruct& deskewDrvStruct )
{
    getDeskewDriveHCalData ( deskewDrvStruct );
    getDeskewDriveLCalData ( deskewDrvStruct );
    getDeskewDriveZCalData ( deskewDrvStruct );
    deskewDrvStruct.drvzs.setDrvCRC (CalcCRC(sizeof(DeskewDrvH),(char* )&DeskewDrvH) +
				     CalcCRC(sizeof(DeskewDrvL),(char* )&DeskewDrvL) +
				     CalcCRC(sizeof(DeskewDrvZ)- sizeof(crc_t),(char* )&DeskewDrvZ));
    deskewDrvStruct.drvhs.setCRCValid      ( deskewDrvStruct.drvzs.getDrvCRC ( ), DeskewDrvZ.getDrvCRC ( ) );
    deskewDrvStruct.drvhs.setCRCSlotValid  ( );
    return deskewDrvStruct;
}

    
//-------------------------------------------------------------------
//
void
CSCSDPIN96Nvm::setDeskewExpectHCalData ( DeskewCompareStruct& deskewExpStruct )
{
    DeskewExpH.setVersion           ( deskewExpStruct.ehs.getVersion ( ) );
    DeskewExpH.setTimeDate          ( );
    DeskewExpH.setSystemID          ( deskewExpStruct.ehs.getSystemID ( ) );
    DeskewExpH.setCalSlot           ( deskewExpStruct.ehs.getCalSlot ( ) );
    DeskewExpH.setTemp              ( deskewExpStruct.ehs.getTemp ( ) );
    DeskewExpH.setTempValid         ( deskewExpStruct.ehs.getTemp ( ) );
    DeskewExpH.setTimeValid         ( DeskewExpH.getTimeDate ( ) );
    DeskewExpH.setSlotValid         ( deskewExpStruct.ehs.getCalSlot ( ) );
    DeskewExpH.setDefaultData       ( deskewExpStruct.ehs.isDefaultData ( ) );
    DeskewExpH.setFinal             ( deskewExpStruct.ehs.getFinal ( ) );
    DeskewExpH.setPrelimTime        ( deskewExpStruct.ehs.getPrelimTime ( ) );
    DeskewExpH.cm0.getDeskewCompTimeT ().setExpH(deskewExpStruct.ehs.cm0.getDeskewCompTimeT ().getExpH());
    DeskewExpH.cm0.getDeskewCompTimeZ ().setExpH(deskewExpStruct.ehs.cm0.getDeskewCompTimeZ ().getExpH());
    DeskewExpH.cm0.getDeskewCompTimeT2().setExpH(deskewExpStruct.ehs.cm0.getDeskewCompTimeT2().getExpH());
    DeskewExpH.cm0.getDeskewCompTimeZ2().setExpH(deskewExpStruct.ehs.cm0.getDeskewCompTimeZ2().getExpH());
    DeskewExpH.setCRCValid          ( deskewExpStruct.ehs.isCRCValid ( ) );
    DeskewExpH.setCRCSlotValid      ( deskewExpStruct.ehs.isCRCSlotValid ( ) );
    setOldExpH                      (deskewExpStruct.ehs.cm0.getDeskewCompTimeT().getExpH());
}

//-------------------------------------------------------------------
//
DeskewCompareStruct&
CSCSDPIN96Nvm::getDeskewExpectHCalData ( DeskewCompareStruct& deskewExpStruct )
{
    deskewExpStruct.ehs.setVersion          ( DeskewExpH.getVersion ( ) );
    deskewExpStruct.ehs.setTimeDate         ( DeskewExpH.getTimeDate ( ) );
    deskewExpStruct.ehs.setSystemID         ( DeskewExpH.getSystemID ( ) );
    deskewExpStruct.ehs.setCalSlot          ( DeskewExpH.getCalSlot ( ) );
    deskewExpStruct.ehs.setTemp             ( DeskewExpH.getTemp ( ) );
    deskewExpStruct.ehs.setTempValid        ( DeskewExpH.getTemp ( ) );
    deskewExpStruct.ehs.setTimeValid        ( DeskewExpH.isTimeValid ( ) );
    deskewExpStruct.ehs.setSlotValid        ( DeskewExpH.getCalSlot ( ) );
    deskewExpStruct.ehs.setDefaultData      ( DeskewExpH.isDefaultData ( ) );
    deskewExpStruct.ehs.setFinal            ( DeskewExpH.getFinal ( ) );
    deskewExpStruct.ehs.setPrelimTime       ( DeskewExpH.getPrelimTime ( ) );
    deskewExpStruct.ehs.cm0.getDeskewCompTimeT ().setExpH(DeskewExpH.cm0.getDeskewCompTimeT ().getExpH());
    deskewExpStruct.ehs.cm0.getDeskewCompTimeZ ().setExpH(DeskewExpH.cm0.getDeskewCompTimeZ ().getExpH());
    deskewExpStruct.ehs.cm0.getDeskewCompTimeT2().setExpH(DeskewExpH.cm0.getDeskewCompTimeT2().getExpH());
    deskewExpStruct.ehs.cm0.getDeskewCompTimeZ2().setExpH(DeskewExpH.cm0.getDeskewCompTimeZ2().getExpH());
    return deskewExpStruct;
}


//-------------------------------------------------------------------
//
void
CSCSDPIN96Nvm::setDeskewExpectLCalData ( DeskewCompareStruct& deskewExpStruct )
{
    DeskewExpL.cm1.getDeskewCompTimeT ().setExpL(deskewExpStruct.els.cm1.getDeskewCompTimeT ().getExpL());
    DeskewExpL.cm1.getDeskewCompTimeZ ().setExpL(deskewExpStruct.els.cm1.getDeskewCompTimeZ ().getExpL());
    DeskewExpL.cm1.getDeskewCompTimeT2().setExpL(deskewExpStruct.els.cm1.getDeskewCompTimeT2().getExpL());
    DeskewExpL.cm1.getDeskewCompTimeZ2().setExpL(deskewExpStruct.els.cm1.getDeskewCompTimeZ2().getExpL());
    setOldExpL                                  (deskewExpStruct.els.cm1.getDeskewCompTimeT().getExpL());
}

//-------------------------------------------------------------------
//
DeskewCompareStruct&
CSCSDPIN96Nvm::getDeskewExpectLCalData ( DeskewCompareStruct& deskewExpStruct )
{
    deskewExpStruct.els.cm1.getDeskewCompTimeT ().setExpL(DeskewExpL.cm1.getDeskewCompTimeT ().getExpL());
    deskewExpStruct.els.cm1.getDeskewCompTimeZ ().setExpL(DeskewExpL.cm1.getDeskewCompTimeZ ().getExpL());
    deskewExpStruct.els.cm1.getDeskewCompTimeT2().setExpL(DeskewExpL.cm1.getDeskewCompTimeT2().getExpL());
    deskewExpStruct.els.cm1.getDeskewCompTimeZ2().setExpL(DeskewExpL.cm1.getDeskewCompTimeZ2().getExpL());
    return deskewExpStruct;
}


//-------------------------------------------------------------------
//
void
CSCSDPIN96Nvm::setDeskewNExpectLCalData ( DeskewCompareStruct& deskewExpStruct )
{
    DeskewNExpL.cm2.getDeskewCompTimeT ().setNExpL(deskewExpStruct.nels.cm2.getDeskewCompTimeT ().getNExpL());
    DeskewNExpL.cm2.getDeskewCompTimeZ ().setNExpL(deskewExpStruct.nels.cm2.getDeskewCompTimeZ ().getNExpL());
    DeskewNExpL.cm2.getDeskewCompTimeT2().setNExpL(deskewExpStruct.nels.cm2.getDeskewCompTimeT2().getNExpL());
    DeskewNExpL.cm2.getDeskewCompTimeZ2().setNExpL(deskewExpStruct.nels.cm2.getDeskewCompTimeZ2().getNExpL());
}

//-------------------------------------------------------------------
//
DeskewCompareStruct&
CSCSDPIN96Nvm::getDeskewNExpectLCalData ( DeskewCompareStruct& deskewExpStruct )
{
    deskewExpStruct.nels.cm2.getDeskewCompTimeT ().setNExpL(DeskewNExpL.cm2.getDeskewCompTimeT ().getNExpL());
    deskewExpStruct.nels.cm2.getDeskewCompTimeZ ().setNExpL(DeskewNExpL.cm2.getDeskewCompTimeZ ().getNExpL());
    deskewExpStruct.nels.cm2.getDeskewCompTimeT2().setNExpL(DeskewNExpL.cm2.getDeskewCompTimeT2().getNExpL());
    deskewExpStruct.nels.cm2.getDeskewCompTimeZ2().setNExpL(DeskewNExpL.cm2.getDeskewCompTimeZ2().getNExpL());
    return deskewExpStruct;
}


//-------------------------------------------------------------------
//
void
CSCSDPIN96Nvm::setDeskewOpenWinCalData ( DeskewCompareStruct& deskewExpStruct )
{
    DeskewOW.setOW ( deskewExpStruct.ows.getOW ( ) );
    setOldOW       ( deskewExpStruct.ows.getOW ( ) );
}

//-------------------------------------------------------------------
//
DeskewCompareStruct&
CSCSDPIN96Nvm::getDeskewOpenWinCalData ( DeskewCompareStruct& deskewExpStruct )
{
    deskewExpStruct.ows.setOW ( DeskewOW.getOW ( ) );
    return deskewExpStruct;
}


//-------------------------------------------------------------------
//
void
CSCSDPIN96Nvm::setDeskewExpectCalData ( DeskewCompareStruct& deskewExpStruct )
{
    setDeskewExpectHCalData  ( deskewExpStruct );
    setDeskewExpectLCalData  ( deskewExpStruct );
    setDeskewNExpectLCalData ( deskewExpStruct );
    setDeskewOpenWinCalData  ( deskewExpStruct );
    DeskewOW.setExpCRC       (CalcCRC(sizeof (DeskewExpH), (char*)&DeskewExpH) +
				   CalcCRC(sizeof (DeskewExpL), (char*)&DeskewExpL) + 
				   CalcCRC(sizeof (DeskewNExpL),(char*)&DeskewNExpL) +
				   CalcCRC(sizeof (DeskewOW) - sizeof(crc_t), (char*)&DeskewOW));
    setAcCalibratedState ( true );
    AcCal_TimeScale = 1e-12;
    setAcCalTypeOneTimeFactory ( );
}

//-------------------------------------------------------------------
//
DeskewCompareStruct&
CSCSDPIN96Nvm::getDeskewExpectCalData ( DeskewCompareStruct& deskewExpStruct )
{
    getDeskewExpectHCalData  ( deskewExpStruct );
    getDeskewExpectLCalData  ( deskewExpStruct );
    getDeskewNExpectLCalData ( deskewExpStruct );
    getDeskewOpenWinCalData  ( deskewExpStruct );
    deskewExpStruct.ows.setExpCRC (CalcCRC(sizeof (DeskewExpH), (char*)&DeskewExpH) +
				   CalcCRC(sizeof (DeskewExpL), (char*)&DeskewExpL) + 
				   CalcCRC(sizeof (DeskewNExpL),(char*)&DeskewNExpL) +
				   CalcCRC(sizeof (DeskewOW) - sizeof(crc_t), (char*)&DeskewOW));
    deskewExpStruct.ehs.setCRCValid     ( deskewExpStruct.ows.getExpCRC ( ), DeskewOW.getExpCRC ( ) );
    deskewExpStruct.ehs.setCRCSlotValid ( );
    return deskewExpStruct;
}


//-------------------------------------------------------------------
//
void
CSCSDPIN96Nvm::setOldDrvH ( OneTimingEdgeTypeAcCalValuesWithName& dh )
{
    AcCal_DH = dh;
}


//-------------------------------------------------------------------
//
void
CSCSDPIN96Nvm::setOldDrvL ( OneTimingEdgeTypeAcCalValuesWithName& dl )
{
    AcCal_DL = dl;
}


//-------------------------------------------------------------------
//
void
CSCSDPIN96Nvm::setOldDrvHZ ( OneTimingEdgeTypeAcCalValuesWithName& dhz )
{
    AcCal_DHIZ = dhz;
}


//-------------------------------------------------------------------
//
void
CSCSDPIN96Nvm::setOldExpH ( OneTimingEdgeTypeAcCalValuesWithName& exph )
{
    AcCal_CH = exph;
}


//-------------------------------------------------------------------
//
void
CSCSDPIN96Nvm::setOldExpL ( OneTimingEdgeTypeAcCalValuesWithName& expl )
{
    AcCal_CL = expl;
}


//-------------------------------------------------------------------
//
void
CSCSDPIN96Nvm::setOldOW ( OneTimingEdgeTypeAcCalValuesWithName& ow )
{
    AcCal_OPENW = ow;
}


int CSCSDPIN96Nvm::m_reported_slots = 0;


//-------------------------------------------------------------------
//
void
CSCSDPIN96Nvm::setAcCalType(int ac_cal_type )
{
	switch ( ac_cal_type ) {
		case AC_CAL_COMMON_NODE_LEGACY :
		case AC_CAL_ONE_TIME_FACTORY :
			TimingCalTypeFlag.m_slotCalFlag[3] = SIGNATURE[3] + ac_cal_type ;
			break;
		default:
			cerr << __FILE__ << ":" << __LINE__ << " invalid ac cal type given to CSCSDPIN96Nvm::setAcCalType " << endl ;
			break;
	}
}

//-------------------------------------------------------------------
//
bool
CSCSDPIN96Nvm::isAcCalTypeLegacyCommonNode ( )
{
	if ( getenv("DMD_DCV_FORCE_LEGACY_CAL") ) return true ; 
	if ( CSCTesterMode::getInstance( )->getTesterMode ( ) == csc::keOffline ) return false;
	return   ( TimingCalTypeFlag.m_slotCalFlag[3] == SIGNATURE[3] + AC_CAL_COMMON_NODE_LEGACY ) ;
}

//-------------------------------------------------------------------
//
bool
CSCSDPIN96Nvm::isAcCalTypeOneTimeFactory ( )
{
	if ( getenv("DMD_DCV_FORCE_LEGACY_CAL") ) return false ; 
	if ( CSCTesterMode::getInstance( )->getTesterMode ( ) == csc::keOffline ) return true ;
	return   ( TimingCalTypeFlag.m_slotCalFlag[3] == SIGNATURE[3] + AC_CAL_ONE_TIME_FACTORY ) ;
}

//-------------------------------------------------------------------
//
void
CSCSDPIN96Nvm::setAcCalTypeOneTimeFactory ( )
{
	setAcCalType(AC_CAL_ONE_TIME_FACTORY);
}

//-------------------------------------------------------------------
//
void
CSCSDPIN96Nvm::setAcCalTypeLegacyCommonNode ( )
{
	setAcCalType(AC_CAL_COMMON_NODE_LEGACY);
}


//---------------------------------------------------------------------------

std::string 
CSCSDPIN96Nvm::getCalDescription()
{ 
	//only one can of the state can be true and one should be true: Ovi
	if( isAcCalTypeLegacyCommonNode() )
	{
		return DPIN96AcCalTypeDescriptionMap[LegacyCommonNode];
	}
	else if(isAcCalTypeOneTimeFactory())
	{
		return DPIN96AcCalTypeDescriptionMap[OneTimeFactory];
	}

	//anyway, return None
	return DPIN96AcCalTypeDescriptionMap[None];
}


//
// calcAvgDelTincident - calculate the avg delta Tincident for
//                       the two OMNIs of the slot
//
void CSCSDPIN96Nvm::calcAvgDelTincident(double &avgDelTincident0, double &avgDelTincident1)
{

    avgDelTincident0 = avgDelTincident1 = 0;
    if(isAcCalTypeOneTimeFactory()){
        TempBaselineCalStruct tempBaselineData;
        getTempBaselineCalData (tempBaselineData);
        Slot2SlotCalStruct slot2SlotData;
        getSlot2SlotCalData(slot2SlotData);

        for (int channel=0; channel<96; channel++) {
            if (channel < 48){  // OMNI 0
                avgDelTincident0 += slot2SlotData.m_slot2SlotCalIncident[channel] -
                    tempBaselineData.m_tIncident[channel];
            }
            else{  // OMNI 1
                avgDelTincident1 += slot2SlotData.m_slot2SlotCalIncident[channel] -
                    tempBaselineData.m_tIncident[channel];
            }
        }
        avgDelTincident0 /= 48;
        avgDelTincident1 /= 48;
    }

}

// this method gets an external file name 

bool CSCSDPIN96Nvm::saveToExternalFile(const char * inputfile)
{
    bool ret=false;

    char *pTagCalData = new char[m_TagCalDataSize];
    memset(pTagCalData, 0xFF, m_TagCalDataSize);
    SaveToRawMem(pTagCalData, m_TagCalDataSize, m_NvmDataKeys, et_USED_ITEMS);

 
        ofstream os(inputfile, ios::out | ios::binary);
        if (!os.is_open()) {
            cerr << "ERROR: Can not open output file " << inputfile << endl;
            ret=false;
        }
        else
        {
            setDateTimeNow();
					//	cout << "the calibration data that we are getting" << endl;
						//cout << "buffer length = : "<< m_TagCalDataSize << endl;
						//cout.write((const char*)pTagCalData,m_TagCalDataSize);
            os.write((const char *)pTagCalData, (const int)m_TagCalDataSize);
   //         os.write((const char *)&Version_str, (const int)m_size);
            os.close();
            ret=true;
        }
   
    delete [] pTagCalData;
    return ret;
}
   
bool CSCSDPIN96Nvm::RestoreEEPROMFromExternalFile(const char* extfilename)
{
    unsigned int uiTagCalDataSize;
    char tmp[8];

    ifstream is(extfilename, ios::in | ios::binary);
    if (!is.is_open()) {
        cerr << "Warning: Can not open input file " << extfilename << endl;
        return false;
    }
        
    is.read(tmp, sizeof(tmp)-1);
    tmp[7]=0;

    if(!strcmp(tmp,"Version"))
    {
        cout << "File: obsolete DC Cal Data Format" << endl;
        return false;
    }

    is.seekg(sizeof(uiTagCalDataSize));

    memcpy(&uiTagCalDataSize, tmp, sizeof(uiTagCalDataSize));
    if(uiTagCalDataSize < 12)
        //	cout << "cal data size is :" << uiTagCalDataSize << endl;
        return false;

    char *pTagCalData = new char[uiTagCalDataSize];

    memcpy(pTagCalData, tmp, sizeof(uiTagCalDataSize));

    is.read((char*)(pTagCalData+sizeof(uiTagCalDataSize)), uiTagCalDataSize-sizeof(uiTagCalDataSize));

      //  cout.write(pTagCalData,uiTagCalDataSize); 
    unsigned int size = uiTagCalDataSize / 2;/* number of WORDs*/
    if (uiTagCalDataSize %2)
        ++size;

    unsigned int cnt = m_dpin->getEeprom()->writeEEPROMBlock
            ( EEPROM_START_ADDR, size, (csc::UINT16 *)pTagCalData/* data*/);
    cout << "size , cnt  : " << size << ":: "<< cnt << endl;
    delete [] pTagCalData;

    cout << "RESTORE FROM FILE IS DONE:" << uiTagCalDataSize << endl;

    return true;
}



