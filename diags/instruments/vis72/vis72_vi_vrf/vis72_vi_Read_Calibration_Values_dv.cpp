
/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/////////////////////////////////////////////////////////////////////////////////////
/// \file     vis72_vi_Read_Calibration_Values_dv.cpp
/// \brief
///
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <math.h>
#include "vis72_vi_Read_Calibration_Values_dv.h"
#include "vi/support/pmvi/idriver/vis72_vi_cal_support.h"   // for cal support functions

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace VIS72::VI;
using namespace VIS72::CAL;
using namespace LTXC::PHX_VIS72::SEG1;

namespace
{
    const int MAX_VALUES = 6;
    const int NUM_TESTS = 24;
    const int FAIL_TEST_NR = 99;
    const double MAX_GAIN_ERROR = 2.0 / 0xFFFF;
    
    enum test_code
    {
        TEST_OTHER          = 0x00,
        TEST_CALSET_TO_HEX  = 0x01,
        TEST_CALSET_COMPARE = 0x02,
        TEST_REGVAL_TO_DBL  = 0x10,
        TEST_REGVAL_COMPARE = 0x20,
    };
    
    enum error_codes
    {
        ERR_OK          = 0x0,
        ERR_BELOW_MIN   = 0x10,
        ERR_ABOVE_MAX   = 0x20,
        ERR_NEG_GAIN    = 0x40,
        ERR_DIV_ZERO    = 0x80,
        ERR_COMPARE_HEX = 0x100,
        ERR_COMPARE_DBL = 0x200,
        ERR_INTERNAL    = 0x1000,
        ERR_STRUCTURE   = 0x4000
    };
    
    struct teststruct
    {
       CAL_STRUCTURE    calstruct;
       CAL_RANGE_INDEX  calrangeindex;
       int              num_values;
       int              regs[MAX_VALUES];
       int              type[MAX_VALUES];
       double           factor[MAX_VALUES];
       double           minval[MAX_VALUES];
       double           maxval[MAX_VALUES];
       double           max_error[MAX_VALUES];
       std::string      name[MAX_VALUES];
    };
    
    const teststruct tests[NUM_TESTS] =
    {
        {
            CAL_STRUCT_DPS_FV, 
            CAL_RANGE_DPS_FV_RANGE_20_V, 
            2, 
            {HAWK::AD5560_FIN_DAC_M,        HAWK::AD5560_FIN_DAC_C,         0,0,0,0},
            {GAIN,                          OFFSET_AD5560,                  0,0,0,0},
            {DPS_FV_RANGE_20_V_GAIN_REF,    DPS_FV_RANGE_20_V_OFFSET_LSB,   0,0,0,0},
            {DPS_FV_RANGE_20_V_GAIN_MIN,    DPS_FV_RANGE_20_V_OFFSET_MIN,   0,0,0,0},
            {DPS_FV_RANGE_20_V_GAIN_MAX,    DPS_FV_RANGE_20_V_OFFSET_MAX,   0,0,0,0},
            {MAX_GAIN_ERROR,                DPS_FV_RANGE_20_V_OFFSET_LSB,   0,0,0,0},
            {"FV Gain 20V",                 "FV Offset 20V",                "","","",""}
        },
        {
            CAL_STRUCT_DPS_CL, 
            CAL_RANGE_DPS_CL_RANGE_LO, 
            2, 
            {HAWK::AD5560_CLL_DAC_M,        HAWK::AD5560_CLL_DAC_C,         0,0,0,0},
            {GAIN,                          OFFSET_AD5560,                  0,0,0,0},
            {DPS_CL_RANGE_LO_GAIN_REF,      DPS_CL_RANGE_LO_OFFSET_LSB,     0,0,0,0},
            {DPS_CL_RANGE_LO_GAIN_MIN,      DPS_CL_RANGE_LO_OFFSET_MIN,     0,0,0,0},
            {DPS_CL_RANGE_LO_GAIN_MAX,      DPS_CL_RANGE_LO_OFFSET_MAX,     0,0,0,0},
            {MAX_GAIN_ERROR,                DPS_CL_RANGE_LO_OFFSET_LSB,     0,0,0,0},
            {"IClamp Lo Gain",              "IClamp Lo Offset",             "","","",""}
        },
        {
            CAL_STRUCT_DPS_CL, 
            CAL_RANGE_DPS_CL_RANGE_HI, 
            2, 
            {HAWK::AD5560_CLH_DAC_M,        HAWK::AD5560_CLH_DAC_C,         0,0,0,0},
            {GAIN,                          OFFSET_AD5560,                  0,0,0,0},
            {DPS_CL_RANGE_HI_GAIN_REF,      DPS_CL_RANGE_HI_OFFSET_LSB,     0,0,0,0},
            {DPS_CL_RANGE_HI_GAIN_MIN,      DPS_CL_RANGE_HI_OFFSET_MIN,     0,0,0,0},
            {DPS_CL_RANGE_HI_GAIN_MAX,      DPS_CL_RANGE_HI_OFFSET_MAX,     0,0,0,0},
            {MAX_GAIN_ERROR,                DPS_CL_RANGE_HI_OFFSET_LSB,     0,0,0,0},
            {"IClamp Hi Gain",              "IClamp Hi Offset",             "","","",""}
        },
        {
            CAL_STRUCT_DPS_CPV, 
            CAL_RANGE_DPS_CPL_RANGE_V, 
            2, 
            {HAWK::AD5560_CPL_DAC_M,        HAWK::AD5560_CPL_DAC_C,         0,0,0,0},
            {GAIN,                          OFFSET_AD5560,                  0,0,0,0},
            {DPS_CP_RANGE_LO_GAIN_REF,      DPS_CP_RANGE_LO_OFFSET_LSB,     0,0,0,0},
            {DPS_CP_RANGE_LO_GAIN_MIN,      DPS_CP_RANGE_LO_OFFSET_MIN,     0,0,0,0},
            {DPS_CP_RANGE_LO_GAIN_MAX,      DPS_CP_RANGE_LO_OFFSET_MAX,     0,0,0,0},
            {MAX_GAIN_ERROR,                DPS_CP_RANGE_LO_OFFSET_LSB,     0,0,0,0},
            {"CPV Lo Gain",                 "CPV Lo Offset",                "","","",""}
        },
        {
            CAL_STRUCT_DPS_CPV, 
            CAL_RANGE_DPS_CPH_RANGE_V, 
            2, 
            {HAWK::AD5560_CPH_DAC_M,        HAWK::AD5560_CPH_DAC_C,         0,0,0,0},
            {GAIN,                          OFFSET_AD5560,                  0,0,0,0},
            {DPS_CP_RANGE_HI_GAIN_REF,      DPS_CP_RANGE_HI_OFFSET_LSB,     0,0,0,0},
            {DPS_CP_RANGE_HI_GAIN_MIN,      DPS_CP_RANGE_HI_OFFSET_MIN,     0,0,0,0},
            {DPS_CP_RANGE_HI_GAIN_MAX,      DPS_CP_RANGE_HI_OFFSET_MAX,     0,0,0,0},
            {MAX_GAIN_ERROR,                DPS_CP_RANGE_HI_OFFSET_LSB,     0,0,0,0},
            {"CPV Hi Gain",                 "CPV Hi Offset",                "","","",""}
        },
        {
            CAL_STRUCT_DPS_CPI, 
            CAL_RANGE_DPS_CPL_RANGE_5_uA, 
            2, 
            {HAWK::AD5560_CPL_DAC_M_5UA,    HAWK::AD5560_CPL_DAC_C_5UA,     0,0,0,0},
            {GAIN,                          OFFSET_AD5560,                  0,0,0,0},
            {DPS_CP_RANGE_LO_GAIN_REF,      DPS_CP_RANGE_LO_OFFSET_LSB,     0,0,0,0},
            {DPS_CP_RANGE_LO_GAIN_MIN,      DPS_CP_RANGE_LO_OFFSET_MIN,     0,0,0,0},
            {DPS_CP_RANGE_LO_GAIN_MAX,      DPS_CP_RANGE_LO_OFFSET_MAX,     0,0,0,0},
            {MAX_GAIN_ERROR,                DPS_CP_RANGE_LO_OFFSET_LSB,     0,0,0,0},
            {"CPI 5uA Lo Gain",             "CPI 5uA Lo Offset",            "","","",""}
        },
        {
            CAL_STRUCT_DPS_CPI, 
            CAL_RANGE_DPS_CPH_RANGE_5_uA, 
            2, 
            {HAWK::AD5560_CPH_DAC_M_5UA,    HAWK::AD5560_CPH_DAC_C_5UA,     0,0,0,0},
            {GAIN,                          OFFSET_AD5560,                  0,0,0,0},
            {DPS_CP_RANGE_HI_GAIN_REF,      DPS_CP_RANGE_HI_OFFSET_LSB,     0,0,0,0},
            {DPS_CP_RANGE_HI_GAIN_MIN,      DPS_CP_RANGE_HI_OFFSET_MIN,     0,0,0,0},
            {DPS_CP_RANGE_HI_GAIN_MAX,      DPS_CP_RANGE_HI_OFFSET_MAX,     0,0,0,0},
            {MAX_GAIN_ERROR,                DPS_CP_RANGE_HI_OFFSET_LSB,     0,0,0,0},
            {"CPI 5uA Hi Gain",             "CPI 5uA Hi Offset",            "","","",""}
        },
        {
            CAL_STRUCT_DPS_CPI, 
            CAL_RANGE_DPS_CPL_RANGE_25_uA, 
            2, 
            {HAWK::AD5560_CPL_DAC_M_25UA,   HAWK::AD5560_CPL_DAC_C_25UA,    0,0,0,0},
            {GAIN,                          OFFSET_AD5560,                  0,0,0,0},
            {DPS_CP_RANGE_LO_GAIN_REF,      DPS_CP_RANGE_LO_OFFSET_LSB,     0,0,0,0},
            {DPS_CP_RANGE_LO_GAIN_MIN,      DPS_CP_RANGE_LO_OFFSET_MIN,     0,0,0,0},
            {DPS_CP_RANGE_LO_GAIN_MAX,      DPS_CP_RANGE_LO_OFFSET_MAX,     0,0,0,0},
            {MAX_GAIN_ERROR,                DPS_CP_RANGE_LO_OFFSET_LSB,     0,0,0,0},
            {"CPI 25uA Lo Gain",            "CPI 25uA Lo Offset",           "","","",""}
        },
        {
            CAL_STRUCT_DPS_CPI, 
            CAL_RANGE_DPS_CPH_RANGE_25_uA, 
            2, 
            {HAWK::AD5560_CPH_DAC_M_25UA,   HAWK::AD5560_CPH_DAC_C_25UA,    0,0,0,0},
            {GAIN,                          OFFSET_AD5560,                  0,0,0,0},
            {DPS_CP_RANGE_HI_GAIN_REF,      DPS_CP_RANGE_HI_OFFSET_LSB,     0,0,0,0},
            {DPS_CP_RANGE_HI_GAIN_MIN,      DPS_CP_RANGE_HI_OFFSET_MIN,     0,0,0,0},
            {DPS_CP_RANGE_HI_GAIN_MAX,      DPS_CP_RANGE_HI_OFFSET_MAX,     0,0,0,0},
            {MAX_GAIN_ERROR,                DPS_CP_RANGE_HI_OFFSET_LSB,     0,0,0,0},
            {"CPI 25uA Hi Gain",            "CPI 25uA Hi Offset",           "","","",""}
        },
        {
            CAL_STRUCT_DPS_CPI, 
            CAL_RANGE_DPS_CPL_RANGE_250_uA, 
            2, 
            {HAWK::AD5560_CPL_DAC_M_250UA,  HAWK::AD5560_CPL_DAC_C_250UA,   0,0,0,0},
            {GAIN,                          OFFSET_AD5560,                  0,0,0,0},
            {DPS_CP_RANGE_LO_GAIN_REF,      DPS_CP_RANGE_LO_OFFSET_LSB,     0,0,0,0},
            {DPS_CP_RANGE_LO_GAIN_MIN,      DPS_CP_RANGE_LO_OFFSET_MIN,     0,0,0,0},
            {DPS_CP_RANGE_LO_GAIN_MAX,      DPS_CP_RANGE_LO_OFFSET_MAX,     0,0,0,0},
            {MAX_GAIN_ERROR,                DPS_CP_RANGE_LO_OFFSET_LSB,     0,0,0,0},
            {"CPI 250uA Lo Gain",           "CPI 250uA Lo Offset",          "","","",""}
        },
        {
            CAL_STRUCT_DPS_CPI, 
            CAL_RANGE_DPS_CPH_RANGE_250_uA, 
            2, 
            {HAWK::AD5560_CPH_DAC_M_250UA,  HAWK::AD5560_CPH_DAC_C_250UA,   0,0,0,0},
            {GAIN,                          OFFSET_AD5560,                  0,0,0,0},
            {DPS_CP_RANGE_HI_GAIN_REF,      DPS_CP_RANGE_HI_OFFSET_LSB,     0,0,0,0},
            {DPS_CP_RANGE_HI_GAIN_MIN,      DPS_CP_RANGE_HI_OFFSET_MIN,     0,0,0,0},
            {DPS_CP_RANGE_HI_GAIN_MAX,      DPS_CP_RANGE_HI_OFFSET_MAX,     0,0,0,0},
            {MAX_GAIN_ERROR,                DPS_CP_RANGE_HI_OFFSET_LSB,     0,0,0,0},
            {"CPI 250uA Hi Gain",           "CPI 250uA Hi Offset",          "","","",""}
        },
        {
            CAL_STRUCT_DPS_CPI, 
            CAL_RANGE_DPS_CPL_RANGE_2500_uA, 
            2, 
            {HAWK::AD5560_CPL_DAC_M_2_5MA,  HAWK::AD5560_CPL_DAC_C_2_5MA,   0,0,0,0},
            {GAIN,                          OFFSET_AD5560,                  0,0,0,0},
            {DPS_CP_RANGE_LO_GAIN_REF,      DPS_CP_RANGE_LO_OFFSET_LSB,     0,0,0,0},
            {DPS_CP_RANGE_LO_GAIN_MIN,      DPS_CP_RANGE_LO_OFFSET_MIN,     0,0,0,0},
            {DPS_CP_RANGE_LO_GAIN_MAX,      DPS_CP_RANGE_LO_OFFSET_MAX,     0,0,0,0},
            {MAX_GAIN_ERROR,                DPS_CP_RANGE_LO_OFFSET_LSB,     0,0,0,0},
            {"CPI 2.5mA Lo Gain",           "CPI 2.5mA Lo Offset",          "","","",""}
        },
        {
            CAL_STRUCT_DPS_CPI, 
            CAL_RANGE_DPS_CPH_RANGE_2500_uA, 
            2, 
            {HAWK::AD5560_CPH_DAC_M_2_5MA,  HAWK::AD5560_CPH_DAC_C_2_5MA,   0,0,0,0},
            {GAIN,                          OFFSET_AD5560,                  0,0,0,0},
            {DPS_CP_RANGE_HI_GAIN_REF,      DPS_CP_RANGE_HI_OFFSET_LSB,     0,0,0,0},
            {DPS_CP_RANGE_HI_GAIN_MIN,      DPS_CP_RANGE_HI_OFFSET_MIN,     0,0,0,0},
            {DPS_CP_RANGE_HI_GAIN_MAX,      DPS_CP_RANGE_HI_OFFSET_MAX,     0,0,0,0},
            {MAX_GAIN_ERROR,                DPS_CP_RANGE_HI_OFFSET_LSB,     0,0,0,0},
            {"CPI 2.5mA Hi Gain",          "CPI 2.5mA Hi Offset",         "","","",""}
        },
        {
            CAL_STRUCT_DPS_CPI, 
            CAL_RANGE_DPS_CPL_RANGE_25_mA, 
            2, 
            {HAWK::AD5560_CPL_DAC_M_25MA,   HAWK::AD5560_CPL_DAC_C_25MA,    0,0,0,0},
            {GAIN,                          OFFSET_AD5560,                  0,0,0,0},
            {DPS_CP_RANGE_LO_GAIN_REF,      DPS_CP_RANGE_LO_OFFSET_LSB,     0,0,0,0},
            {DPS_CP_RANGE_LO_GAIN_MIN,      DPS_CP_RANGE_LO_OFFSET_MIN,     0,0,0,0},
            {DPS_CP_RANGE_LO_GAIN_MAX,      DPS_CP_RANGE_LO_OFFSET_MAX,     0,0,0,0},
            {MAX_GAIN_ERROR,                DPS_CP_RANGE_LO_OFFSET_LSB,     0,0,0,0},
            {"CPI 25mA Lo Gain",            "CPI 25mA Lo Offset",           "","","",""}
        },
        {
            CAL_STRUCT_DPS_CPI, 
            CAL_RANGE_DPS_CPH_RANGE_25_mA, 
            2, 
            {HAWK::AD5560_CPH_DAC_M_25MA,   HAWK::AD5560_CPH_DAC_C_25MA,    0,0,0,0},
            {GAIN,                          OFFSET_AD5560,                  0,0,0,0},
            {DPS_CP_RANGE_HI_GAIN_REF,      DPS_CP_RANGE_HI_OFFSET_LSB,     0,0,0,0},
            {DPS_CP_RANGE_HI_GAIN_MIN,      DPS_CP_RANGE_HI_OFFSET_MIN,     0,0,0,0},
            {DPS_CP_RANGE_HI_GAIN_MAX,      DPS_CP_RANGE_HI_OFFSET_MAX,     0,0,0,0},
            {MAX_GAIN_ERROR,                DPS_CP_RANGE_HI_OFFSET_LSB,     0,0,0,0},
            {"CPI 25mA Hi Gain",            "CPI 25mA Hi Offset",           "","","",""}
        },
        {
            CAL_STRUCT_DPS_CPI, 
            CAL_RANGE_DPS_CPL_RANGE_500_mA, 
            2, 
            {HAWK::AD5560_CPL_DAC_M_EXT_R2, HAWK::AD5560_CPL_DAC_C_EXT_R2,  0,0,0,0},
            {GAIN,                          OFFSET_AD5560,                  0,0,0,0},
            {DPS_CP_RANGE_LO_GAIN_REF,      DPS_CP_RANGE_LO_OFFSET_LSB,     0,0,0,0},
            {DPS_CP_RANGE_LO_GAIN_MIN,      DPS_CP_RANGE_LO_OFFSET_MIN,     0,0,0,0},
            {DPS_CP_RANGE_LO_GAIN_MAX,      DPS_CP_RANGE_LO_OFFSET_MAX,     0,0,0,0},
            {MAX_GAIN_ERROR,                DPS_CP_RANGE_LO_OFFSET_LSB,     0,0,0,0},
            {"CPI 500mA Lo Gain",           "CPI 500mA Lo Offset",          "","","",""}
        },
        {
            CAL_STRUCT_DPS_CPI, 
            CAL_RANGE_DPS_CPH_RANGE_500_mA, 
            2, 
            {HAWK::AD5560_CPH_DAC_M_EXT_R2, HAWK::AD5560_CPH_DAC_C_EXT_R2,  0,0,0,0},
            {GAIN,                          OFFSET_AD5560,                  0,0,0,0},
            {DPS_CP_RANGE_HI_GAIN_REF,      DPS_CP_RANGE_HI_OFFSET_LSB,     0,0,0,0},
            {DPS_CP_RANGE_HI_GAIN_MIN,      DPS_CP_RANGE_HI_OFFSET_MIN,     0,0,0,0},
            {DPS_CP_RANGE_HI_GAIN_MAX,      DPS_CP_RANGE_HI_OFFSET_MAX,     0,0,0,0},
            {MAX_GAIN_ERROR,                DPS_CP_RANGE_HI_OFFSET_LSB,     0,0,0,0},
            {"CPI 500mA Hi Gain",           "CPI 500mA Hi Offset",          "","","",""}
        },
        {
            CAL_STRUCT_DPS_CPI, 
            CAL_RANGE_DPS_CPL_RANGE_1000_mA, 
            2, 
            {HAWK::AD5560_CPL_DAC_M_EXT_R1, HAWK::AD5560_CPL_DAC_C_EXT_R1,  0,0,0,0},
            {GAIN,                          OFFSET_AD5560,                  0,0,0,0},
            {DPS_CP_RANGE_LO_GAIN_REF,      DPS_CP_RANGE_LO_OFFSET_LSB,     0,0,0,0},
            {DPS_CP_RANGE_LO_GAIN_MIN,      DPS_CP_RANGE_LO_OFFSET_MIN,     0,0,0,0},
            {DPS_CP_RANGE_LO_GAIN_MAX,      DPS_CP_RANGE_LO_OFFSET_MAX,     0,0,0,0},
            {MAX_GAIN_ERROR,                DPS_CP_RANGE_LO_OFFSET_LSB,     0,0,0,0},
            {"CPI 1000mA Lo Gain",          "CPI 1000mA Lo Offset",         "","","",""}
        },
        {
            CAL_STRUCT_DPS_CPI, 
            CAL_RANGE_DPS_CPH_RANGE_1000_mA, 
            2, 
            {HAWK::AD5560_CPH_DAC_M_EXT_R1, HAWK::AD5560_CPH_DAC_C_EXT_R1,  0,0,0,0},
            {GAIN,                          OFFSET_AD5560,                  0,0,0,0},
            {DPS_CP_RANGE_HI_GAIN_REF,      DPS_CP_RANGE_HI_OFFSET_LSB,     0,0,0,0},
            {DPS_CP_RANGE_HI_GAIN_MIN,      DPS_CP_RANGE_HI_OFFSET_MIN,     0,0,0,0},
            {DPS_CP_RANGE_HI_GAIN_MAX,      DPS_CP_RANGE_HI_OFFSET_MAX,     0,0,0,0},
            {MAX_GAIN_ERROR,                DPS_CP_RANGE_HI_OFFSET_LSB,     0,0,0,0},
            {"CPI 1000mA Hi Gain",          "CPI 1000mA Hi Offset",         "","","",""}
        },
        {
            CAL_STRUCT_PCL_SI, 
            CAL_RANGE_PCL_SI_RANGE_200_mA, 
            2, 
            {HAWK::PCL_Q2_GAIN,             HAWK::PCL_Q2_OFFSET,            0,0,0,0},
            {GAIN,                          OFFSET,                         0,0,0,0},
            {PCL_SI_RANGE_200_mA_GAIN_REF,  PCL_SI_RANGE_200_mA_OFFSET_LSB, 0,0,0,0},
            {PCL_SI_RANGE_200_mA_GAIN_MIN,  PCL_SI_RANGE_200_mA_OFFSET_MIN, 0,0,0,0},
            {PCL_SI_RANGE_200_mA_GAIN_MAX,  PCL_SI_RANGE_200_mA_OFFSET_MAX, 0,0,0,0},
            {MAX_GAIN_ERROR,                PCL_SI_RANGE_200_mA_OFFSET_LSB, 0,0,0,0},
            {"PCL Q2 200mA Gain",           "PCL Q2 200mA Offset",          "","","",""}
        },
        {
            CAL_STRUCT_PCL_SI, 
            CAL_RANGE_PCL_SI_RANGE_500_mA, 
            2, 
            {HAWK::PCL_Q4_LO_GAIN,          HAWK::PCL_Q4_LO_OFFSET,         0,0,0,0},
            {GAIN,                          OFFSET,                         0,0,0,0},
            {PCL_SI_RANGE_500_mA_GAIN_REF,  PCL_SI_RANGE_500_mA_OFFSET_LSB, 0,0,0,0},
            {PCL_SI_RANGE_500_mA_GAIN_MIN,  PCL_SI_RANGE_500_mA_OFFSET_MIN, 0,0,0,0},
            {PCL_SI_RANGE_500_mA_GAIN_MAX,  PCL_SI_RANGE_500_mA_OFFSET_MAX, 0,0,0,0},
            {MAX_GAIN_ERROR,                PCL_SI_RANGE_500_mA_OFFSET_LSB, 0,0,0,0},
            {"PCL Q4Lo 500mA Gain",         "PCL Q4Lo 500mA Offset",        "","","",""}
        },
        {
            CAL_STRUCT_PCL_SI, 
            CAL_RANGE_PCL_SI_RANGE_1000_mA, 
            2, 
            {HAWK::PCL_Q4_HI_GAIN,          HAWK::PCL_Q4_HI_OFFSET,         0,0,0,0},
            {GAIN,                          OFFSET,                         0,0,0,0},
            {PCL_SI_RANGE_1000_mA_GAIN_REF, PCL_SI_RANGE_1000_mA_OFFSET_LSB,0,0,0,0},
            {PCL_SI_RANGE_1000_mA_GAIN_MIN, PCL_SI_RANGE_1000_mA_OFFSET_MIN,0,0,0,0},
            {PCL_SI_RANGE_1000_mA_GAIN_MAX, PCL_SI_RANGE_1000_mA_OFFSET_MAX,0,0,0,0},
            {MAX_GAIN_ERROR,                PCL_SI_RANGE_1000_mA_OFFSET_LSB,0,0,0,0},
            {"PCL Q4Hi 1000mA Gain",        "PCL Q4Hi 1000mA Offset",       "","","",""}
        },
        {
            CAL_STRUCT_PCL_OV, 
            CAL_RANGE_PCL_LEV, 
            2, 
            {HAWK::PCL_LEV_GAIN,            HAWK::PCL_LEV_OFFSET,           0,0,0,0},
            {GAIN,                          OFFSET,                         0,0,0,0},
            {PCL_LEV_GAIN_REF,              PCL_LEV_OFFSET_LSB,             0,0,0,0},
            {PCL_LEV_GAIN_MIN,              PCL_LEV_OFFSET_MIN,             0,0,0,0},
            {PCL_LEV_GAIN_MAX,              PCL_LEV_OFFSET_MAX,             0,0,0,0},
            {MAX_GAIN_ERROR,                PCL_LEV_OFFSET_LSB,             0,0,0,0},
            {"PCL VLevel Gain",             "PCL VLevel Offset",            "","","",""}
        },
        {
            CAL_STRUCT_PCL_VP, 
            CAL_RANGE_PCL_VPROT, 
            2, 
            {HAWK::PCL_VPROT_POS_GAIN,      HAWK::PCL_VPROT_POS_OFFSET,     0,0,0,0},
            {GAIN,                          OFFSET,                         0,0,0,0},
            {PCL_VPROT_POS_GAIN_REF,        PCL_VPROT_POS_OFFSET_LSB,       0,0,0,0},
            {PCL_VPROT_POS_GAIN_MIN,        PCL_VPROT_POS_OFFSET_MIN,       0,0,0,0},
            {PCL_VPROT_POS_GAIN_MAX,        PCL_VPROT_POS_OFFSET_MAX,       0,0,0,0},
            {MAX_GAIN_ERROR,                PCL_VPROT_POS_OFFSET_LSB,       0,0,0,0},
            {"PCL VProtect Gain",           "PCL VProtect Offset",          "","","",""}
        }
        
    };
    
    unsigned int HexToDouble(int type, int coeff, double factor, double min, double max, double& retVal)
    {
        int value(coeff);               // working copy of the coeff
        bool negative = false;          // indicating we are dealing with a negative value
        unsigned int errval = ERR_OK;   // error indicator

        switch(type)
        {
            case GAIN:
            {
                // default gain calculation
                retVal = value / factor;
                break;
            }
            case OFFSET:
            {
                if(value > 0x8000)
                {
                    negative = true;
                    value = 0x10000 - value;
                }
                
                retVal = value * factor;

                if(negative)
                {
                    retVal *= -1;
                }
                break;
            }
            case OFFSET_AD5560:
            {
                if(value >= 0x8000)
                {
                    value -= 0x8000;
                }
                else
                {
                    negative = true;                    
                }
                
                retVal = value * factor;

                if(negative)
                {
                    retVal *= -1;
                }

                break;
            }
            default:
                // if we get here something is wrong
                errval |= ERR_INTERNAL;
        }
        
        // check if the coeff value doesnt exceed the min of max allowed values
        if(min > retVal)    {   errval |= ERR_BELOW_MIN;   }
        if(max < retVal)    {   errval |= ERR_ABOVE_MAX;   }

        return errval;
    }
    
    unsigned int DoubleToHex(int type, double coeff, double factor, double min, double max, int& retVal)
    {
        double value(coeff);            // working copy of the coeff
        bool negative = false;          // indicating we are dealing with a negative value
        double absval;                  // absolute of value
        unsigned int errval = ERR_OK;   // error indicator

        // check if the coeff value doesnt exceed the min of max allowed values
        if(min > value)     {   value = min; errval |= ERR_BELOW_MIN;   }
        if(max < value)     {   value = max; errval |= ERR_ABOVE_MAX;   }

        negative = (0.0 > value);
        absval = (negative ? (-1.0 * value) : value);

        switch(type)
        {
            case GAIN:
            {
                // check for negative gains
                // can only occur when the min/max values are listed incorrectly
                if(negative)
                {
                    errval |= ERR_NEG_GAIN;
                }

                // default gain calculation
                retVal = static_cast<unsigned int>(static_cast<int>((value * factor) + 0.5)) & 0xFFFF;
                break;
            }
            case OFFSET:
            {
                // check if we have a possible divide by zero on the offset
                // can only occur when the min/max values are listed incorrectly
                if((NEAR_NULL_ERROR_VALUE > factor) && (-NEAR_NULL_ERROR_VALUE < factor))
                {
                    errval |= ERR_DIV_ZERO;
                    retVal = 0.0;
                }
                else
                {
                    // default signed offset calculation
                    retVal = static_cast<unsigned int>(static_cast<int>((absval / factor) + 0.5)) & 0x7FFF;
                    if(negative)
                    {
                        retVal = 0x10000 - retVal;
                    }
                    retVal &= 0xFFFF;
                }
                break;
            }
            case OFFSET_AD5560:
            {
                // check if we have a possible divide by zero on the offset
                if((NEAR_NULL_ERROR_VALUE > factor) && (-NEAR_NULL_ERROR_VALUE < factor))
                {
                    COSMOS_THROW(Cosmos::RuntimeError, "VIS72CalData::value2hex() error", "Internal error: Illegal offset LSB value (divide by zero)");
                }

                // AD5560 offset calculation. 2^15 = 0
                retVal = static_cast<unsigned int>(static_cast<int>((absval / factor) + 0.5)) & 0x7FFF;
                retVal = negative? (0x8000 - retVal) : (0x8000 + retVal);
                break;
            }
            default:
                // if we get here something is wrong
                errval |= ERR_INTERNAL;
        }

        return errval;
    }
    
    void reportError(int testcode, int errcode, int slot, int channel, const teststruct* specs, int testindex, double valA, double valB)
    {
        std::ostringstream cmd;
        cmd.str("");
        
        switch(testcode)
        {
            case TEST_OTHER:
                break;
            case TEST_CALSET_TO_HEX:
                cmd << "While converting a double from the calibration xml to a hex value: ";
                break;
            case TEST_CALSET_COMPARE:
                cmd << "While comparing the converted double from the calibration xml with the register read value from the hardware: ";
                break;
            case TEST_REGVAL_TO_DBL:
                cmd << "While converting the register read value from the hardware to a double: ";
                break;
            case TEST_REGVAL_COMPARE:
                cmd << "While comparing the converted hex value from the hardware with the double from the calibration xml: ";
                break;
            default:
                return;
        }
        
        if(ERR_STRUCTURE == (ERR_STRUCTURE & errcode))
        {
            cmd << "Calibration xml contains " << valA << " values, expected number is " << valB;
            DLOG::DLogFailMessage(slot, channel, FAIL_TEST_NR, specs->name[testindex].c_str(), cmd.str().c_str());
        }
        
        if(ERR_COMPARE_HEX == (ERR_COMPARE_HEX & errcode))
        {
            cmd << "Compare failed, expected " << valA << ", actual " << valB;
            DLOG::DLogFailMessage(slot, channel, FAIL_TEST_NR, specs->name[testindex].c_str(), cmd.str().c_str());
        }
        
        if(ERR_COMPARE_DBL == (ERR_COMPARE_DBL & errcode))
        {
            cmd << "Compare failed, expected " << valA << " +/- " << specs->max_error[testindex] << ", actual " << valB;
            DLOG::DLogFailMessage(slot, channel, FAIL_TEST_NR, specs->name[testindex].c_str(), cmd.str().c_str());
        }
        
        if(ERR_BELOW_MIN == (ERR_BELOW_MIN & errcode))
        {
            cmd << "Calibration value below minimum value, minimum " << specs->minval[testindex] << ", actual " << valB;
            DLOG::DLogFailMessage(slot, channel, FAIL_TEST_NR, specs->name[testindex].c_str(), cmd.str().c_str());
        }
        
        if(ERR_ABOVE_MAX == (ERR_ABOVE_MAX & errcode))
        {
            cmd << "Calibration value above maximum value, maximum " << specs->maxval[testindex] << ", actual " << valB;
            DLOG::DLogFailMessage(slot, channel, FAIL_TEST_NR, specs->name[testindex].c_str(), cmd.str().c_str());
        }
        
        if(ERR_NEG_GAIN == (ERR_NEG_GAIN & errcode))
        {
            cmd << "Negative gains are not valid, actual " << valB;
            DLOG::DLogFailMessage(slot, channel, FAIL_TEST_NR, specs->name[testindex].c_str(), cmd.str().c_str());
        }
        
        if(ERR_DIV_ZERO == (ERR_DIV_ZERO & errcode))
        {
            cmd << "Internal Error, calculation factor is illegal: " << specs->factor[testindex];
            DLOG::DLogFailMessage(slot, channel, FAIL_TEST_NR, specs->name[testindex].c_str(), cmd.str().c_str());
        }
        
        if(ERR_INTERNAL == (ERR_INTERNAL & errcode))
        {
            cmd << "Internal Error, unknown calibration type: " << specs->type;
            DLOG::DLogFailMessage(slot, channel, FAIL_TEST_NR, specs->name[testindex].c_str(), cmd.str().c_str());
        }
    }
}


/**
 * RunTask is the "meat" of the vis72 diagnostic task.  This is where measurements are made,
 * and results are datalogged.
 *
 * @return single PASS/FAIL result of the task
 */
LTXC::DCVAPI::DiagStatus vis72_vi_Read_Calibration_Values_dv::RunTask()
{
    UTL::PinML mypins = UTL_VOID;
    bool dlogPassed(true);
    
    bool retrieveXmlParams( true );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );
    
    DLOG::DLogTestTitle("Calibration Values Vrf", XMLPARAM_tnStart, XMLPARAM_tnEnd );
    
    if( false == retrieveXmlParams )
    {
        DCVSelectMode( SELECT_PARALLEL );
        DCVSelectFirstPins( mypins );
        DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "Error while retrieving parameters from XML", "");
        return DCVAPI::DIAGSTATUS_FAIL;
    }
    
    DCVSelectMode(SELECT_SERIAL);
    while(DCVSelectNextPins(mypins))
    {
        PinM singlepin = mypins[0];
        utl_IPinMLIter pinIter = UTL_GetInternalPinML(mypins).Begin();
        const int slotnr = (*pinIter).GetBoardSlot();
        const int channr = (*pinIter).GetBoardChannel();
        int testnr = 0;
        
        for(int itest = 0; itest < NUM_TESTS; ++itest)
        {
            Cosmos::ArrayOfDouble cal_values;
            
            VIS72_VI_CAL_SUPPORT::AccessCalValues(
                    slotnr,
                    channr,
                    tests[itest].calstruct,
                    tests[itest].calrangeindex,
                    cal_values,
                    false);
            
            if(cal_values.size() != tests[itest].num_values)
            {
                reportError(TEST_CALSET_TO_HEX, ERR_STRUCTURE, slotnr, channr, &tests[itest], 0, cal_values.size(), tests[itest].num_values);
            }
            else
            {
                for(int ivalue = 0; ivalue < tests[itest].num_values; ++ivalue, ++testnr)
                {
                    unsigned int    errval;
                    int             expval_hex;
                    double          expval_dbl;
                    IntM1D          regvalM1D;
                    unsigned int    regval_hex;
                    double          regval_dbl;

                    expval_dbl = cal_values[ivalue];

                    errval = DoubleToHex(
                                tests[itest].type[ivalue],
                                expval_dbl,
                                tests[itest].factor[ivalue],
                                tests[itest].minval[ivalue],
                                tests[itest].maxval[ivalue],
                                expval_hex);

                    if(ERR_OK != errval)
                    {
                        reportError(TEST_CALSET_TO_HEX, errval, slotnr, channr, &tests[itest], ivalue, expval_hex, expval_dbl);
                    }

                    regvalM1D = VI_DIAGS().RegRead(singlepin, tests[itest].regs[ivalue], expval_hex );
                    regval_hex = regvalM1D[SITE_1][0];

                    if(regval_hex != expval_hex)
                    {
                        reportError(TEST_CALSET_TO_HEX, ERR_COMPARE_HEX, slotnr, channr, &tests[itest], ivalue, regval_hex, expval_hex);
                    }

                    errval = HexToDouble(
                                tests[itest].type[ivalue],
                                regval_hex,
                                tests[itest].factor[ivalue],
                                tests[itest].minval[ivalue],
                                tests[itest].maxval[ivalue],
                                regval_dbl);

                    if(ERR_OK != errval)
                    {
                        reportError(TEST_REGVAL_TO_DBL, errval, slotnr, channr, &tests[itest], ivalue, regval_hex, regval_dbl);
                    }

                    if(fabs(regval_dbl - expval_dbl) > tests[itest].max_error[ivalue])
                    {
                        reportError(TEST_CALSET_TO_HEX, ERR_COMPARE_DBL, slotnr, channr, &tests[itest], ivalue, regval_dbl, expval_dbl);
                    }

                    dlogPassed &= DLOG::DLog(
                                testnr,
                                slotnr,
                                channr,
                                regval_dbl,
                                expval_dbl,
                                tests[itest].minval[ivalue],
                                tests[itest].maxval[ivalue],
                                DLOG::DLOG_SCALE_NONE,
                                DLOG::DLOG_UNIT_NONE,
                                tests[itest].name[ivalue].c_str());
                }
            }
        }
    }

    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
