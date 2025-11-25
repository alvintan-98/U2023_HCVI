/*************************************************************************\
* (c) Copyright 2019-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// reddragon_data.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "rf/reddragon/reddragon.h"
#include "rf/reddragon/reddragon_driver.h"
#include "rf/reddragon/reddragon_properties.h"
#include "include/dev/UTLRFConnectionMap.h"
#include "support_lib/rf/rf_overlay_callback.h" // for insertion loss
#include "support_lib/reddragon_support/idriver/RedDragonSupport.h"
#include <cmath>

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace REDDRAGON;

namespace {
    // Spec for these tables on the "Filter implementation CW meas" tab of:
    // http://pdeng.ltx.com/projects/Red_Dragon/RedDragon_RF_Brick_State_Table.xlsx

    //For Filter Combo Settings used, see RedDragonSupport.h included above

    //DigHB SetMeasure Data
    const FCDigSettings dataDIGHB[REDDRAGON_CALIBRATED_FILTER_COMBOS][REDDRAGON_RESOLUTION_BANDWIDTHS] = 
    {
        {    // [0] = Filter Combo #1, CW, 1.5MHz, All Scaler, IF Center freq 1.101MHz
            //                                                                                        
            //    FilterCombo   LO Offset   Samples    ConverterRate    Dec Ratio   ddc on?  //     Resolution BW
            //    -----------,  -------,   --------, ----------------, ----------, --------,       --------------
            {       1,          1.125e6,       16,        384.0e6,        128,       true    },  //    0Hz (really 187.5kHz, or 5.333usec)
            {       1,          1.125e6,    30000,        384.0e6,        128,       true    },  //    100Hz (10ms)
            {       1,          1.125e6,    10000,        384.0e6,        128,       true    },  //    300Hz
            {       1,          1.125e6,     3000,        384.0e6,        128,       true    },  //    1kHz
            {       1,          1.125e6,     1000,        384.0e6,        128,       true    },  //    3kHz
            {       1,          1.125e6,      600,        384.0e6,         64,       true    },  //    10kHz
            {       1,          1.125e6,      200,        384.0e6,         64,       true    },  //    30kHz
            {       1,          1.125e6,      120,        384.0e6,         32,       true    }   //    100kHz
        },
        { // [1] = Filter Combo #8, CW, 160MHz, AC 160, IF Center Freq 300MHz
            //                                                                                        
            //    FilterCombo   LO Offset   Samples    ConverterRate    Dec Ratio   ddc on?   //    Resolution BW
            //    -----------,  -------,   --------, ----------------, -----------, -------        --------------
            {       8,          288.0e6,       16,        384.0e6,        128,       true    },  //    0Hz (really 187.5kHz, or 5.333usec)
            {       8,          288.0e6,    30000,        384.0e6,        128,       true    },  //    100Hz (10ms)
            {       8,          288.0e6,    10000,        384.0e6,        128,       true    },  //    300Hz
            {       8,          288.0e6,     3000,        384.0e6,        128,       true    },  //    1kHz
            {       8,          288.0e6,     1000,        384.0e6,        128,       true    },  //    3kHzx
            {       8,          288.0e6,      600,        384.0e6,         64,       true    },  //    10kHz
            {       8,          288.0e6,      200,        384.0e6,         64,       true    },  //    30kHz
            {       8,          288.0e6,      120,        384.0e6,         32,       true    }   //    100kHz
        }
    };

    //WDSP SetMeasure Data
    const FCDigSettings dataWDSP[REDDRAGON_CALIBRATED_FILTER_COMBOS][REDDRAGON_RESOLUTION_BANDWIDTHS] = 
    {
          // [0] = Filter Combo #17 aka "2A" - Replacement for Filter Combo #1 for Freqs < 600MHz
          // 
        {
            //    FilterCombo   LO Offset   Samples    ConverterRate    Dec Ratio   ddc on?  //     Resolution BW
            //    -----------,  -------,   --------, ----------------, ----------, --------,       --------------
            {       17,           4.8e6,       12,       2.4576e9,       1024,       true    },  //    0Hz (really 200kHz, or 5usec)
            {       17,           4.8e6,     3008,       2.4576e9,       8192,       true    },  //    100Hz (10ms)
            {       17,           4.8e6,     1008,       2.4576e9,       8192,       true    },  //    300Hz
            {       17,           4.8e6,      304,       2.4576e9,       8192,       true    },  //    1kHz
            {       17,           4.8e6,      208,       2.4576e9,       4096,       true    },  //    3kHz
            {       17,           4.8e6,      240,       2.4576e9,       1024,       true    },  //    10kHz
            {       17,           4.8e6,       80,       2.4576e9,       1024,       true    },  //    30kHz
            {       17,           4.8e6,       24,       2.4576e9,       1024,       true    }   //    100kHz
        },
        { // [1] = Filter Combo #8, CW, 160MHz, AC 160, IF Center Freq 300MHz
            //                                                                                        
            //    FilterCombo   LO Offset   Samples    ConverterRate    Dec Ratio    ddc on?      //  Resolution BW
            //    -----------,  -------,   --------, ----------------, -----------,  --------,       --------------
            {       9,          288.0e6,      128,        2.304e9,          96,       true    },  //   0Hz (really 187.5kHz, or 5.333usec)
            {       9,          288.0e6,    60000,        2.304e9,         384,       true    },  //   100Hz (10ms)
            {       9,          288.0e6,    20000,        2.304e9,         384,       true    },  //   300Hz
            {       9,          288.0e6,    12000,        2.304e9,         192,       true    },  //   1kHz
            {       9,          288.0e6,     4000,        2.304e9,         192,       true    },  //   3kHzx
            {       9,          288.0e6,     2400,        2.304e9,          96,       true    },  //   10kHz
            {       9,          288.0e6,      800,        2.304e9,          96,       true    },  //   30kHz
            {       9,          288.0e6,      480,        2.304e9,          48,       true    },  //   100kHz
        }
     };

    const FCDigSettings vectorCommonSettingDigHB[REDDRAGON_CALIBRATED_FILTER_COMBOS][REDDRAGON_RESOLUTION_BANDWIDTHS] = 
    {
        {
            // [0] = Filter Combo #1, CW, 1.5MHz, All Scaler, IF Center freq 1.101MHz
            //                                                                                        
            //    FilterCombo   LO Offset   Samples    ConverterRate    Dec Ratio    ddc on?      //   Resolution BW
            //    -----------,  -------,   --------, ----------------, -----------,  -------,         -------------
            {       1,          1.125e6,       16,        384.0e6,         128,       true    },  //    0Hz (really 187.5kHz, or 5.333usec)
            {       1,          1.125e6,    30000,        384.0e6,         128,       true    },  //    100Hz (10ms)
            {       1,          1.125e6,    10000,        384.0e6,         128,       true    },  //    300Hz
            {       1,          1.125e6,     3000,        384.0e6,         128,       true    },  //    1kHz
            {       1,          1.125e6,     1000,        384.0e6,         128,       true    },  //    3kHz
            {       1,          1.125e6,      600,        384.0e6,          64,       true    },  //    10kHz
            {       1,          1.125e6,      200,        384.0e6,          64,       true    },  //    30kHz
            {       1,          1.125e6,      120,        384.0e6,          32,       true    },  //    100kHz
        },
        { // [1] = Filter Combo #8, CW, 160MHz, AC 160, IF Center Freq 300MHz
            //                                                                                        
            //    FilterCombo   LO Offset   Samples    ConverterRate    Dec Ratio   ddc on?   //    Resolution BW
            //    -----------,  -------,   --------, ----------------, -----------, -------        --------------
            {       8,          288.0e6,       16,        384.0e6,        128,       true    },  //    0Hz (really 187.5kHz, or 5.333usec)
            {       8,          288.0e6,    30000,        384.0e6,        128,       true    },  //    100Hz (10ms)
            {       8,          288.0e6,    10000,        384.0e6,        128,       true    },  //    300Hz
            {       8,          288.0e6,     3000,        384.0e6,        128,       true    },  //    1kHz
            {       8,          288.0e6,     1000,        384.0e6,        128,       true    },  //    3kHzx
            {       8,          288.0e6,      600,        384.0e6,         64,       true    },  //    10kHz
            {       8,          288.0e6,      200,        384.0e6,         64,       true    },  //    30kHz
            {       8,          288.0e6,      120,        384.0e6,         32,       true    }   //    100kHz
        }
        
    };

    const FCDigSettings vectorCommonSettingWDSP[REDDRAGON_CALIBRATED_FILTER_COMBOS][REDDRAGON_RESOLUTION_BANDWIDTHS] = 
    {
        {                                                                                       
                //    FilterCombo   LO Offset   Samples    ConverterRate    Dec Ratio   ddc on?  //     Resolution BW
                //    -----------,  -------,   --------, ----------------, ----------, --------,       --------------
                {       17,           4.8e6,       12,       2.4576e9,       1024,       true    },  //    0Hz (really 200kHz, or 5usec)
                {       17,           4.8e6,     3008,       2.4576e9,       8192,       true    },  //    100Hz (10ms)
                {       17,           4.8e6,     1008,       2.4576e9,       8192,       true    },  //    300Hz
                {       17,           4.8e6,      304,       2.4576e9,       8192,       true    },  //    1kHz
                {       17,           4.8e6,      208,       2.4576e9,       4096,       true    },  //    3kHz
                {       17,           4.8e6,      240,       2.4576e9,       1024,       true    },  //    10kHz
                {       17,           4.8e6,       80,       2.4576e9,       1024,       true    },  //    30kHz
                {       17,           4.8e6,       24,       2.4576e9,       1024,       true    }   //    100kHz
        },
        {
                // [0] = Filter Combo #9, CW, 160MHz, AC 160, IF Center Freq 300MHz
                //                                                                                        
                //  FilterCombo     LO Offset   Samples    ConverterRate    Dec Ratio    ddc on?      //     Resolution BW
                //  -----------,   --------,   --------, ----------------, -----------,  ------- ,         ---------------
                {       9,       204.806250e6,    128,        2.4576e9,         96,       true    },  //    0Hz (really 187.5kHz, or 5.333usec)
                {       9,       204.806250e6,  96000,        2.4576e9,        256,       true    },  //    100Hz (10ms)
                {       9,       204.806250e6,  32000,        2.4576e9,        256,       true    },  //    300Hz
                {       9,       204.806250e6,   9600,        2.4576e9,        256,       true    },  //    1kHz
                {       9,       204.806250e6,   3200,        2.4576e9,        256,       true    },  //    3kHz
                {       9,       204.806250e6,    960,        2.4576e9,        256,       true    },  //    10kHz
                {       9,       204.806250e6,    320,        2.4576e9,        256,       true    },  //    30kHz
                {       9,       204.806250e6,    192,        2.4576e9,        128,       true    },  //    100kHz
        }        
    };
   
   
    // Noise DSP Params   
    const FCDigSettings noiseCommonSettingWDSP[REDDRAGON_NOISE_SETUPS] =
    {
            //   FilterCombo   LO Offset       Samples    ConverterRate  Dec Ratio  ddc on?
            {       3,         5.0e6,           640,        2.4576e9,       768,      true    },
            {       4,         30.0e6,         1280,        2.4576e9,       384,      true    },
            {       4,         30.0e6,         2560,        2.4576e9,       192,      true    },
            {       4,         30.0e6,         5120,        2.4576e9,        96,      true    }        
    };

    const FCDigSettings noiseCommonSettingDigHB[REDDRAGON_NOISE_SETUPS] =
    {
    //         FilterCombo   LO Offset       Samples    ConverterRate  Dec Ratio  ddc on?
            {       3,         5.0e6,          640,        204.8e6,        64,       true    }, //TODO ALL THE SAME FOR NOW
            {       3,         5.0e6,          640,        204.8e6,        64,       true    },
            {       3,         5.0e6,          640,        204.8e6,        64,       true    },
            {       3,         5.0e6,          640,        204.8e6,        64,       true    },
    };
   
   //Swept DSP Params
    const FCDigSettings sweptCommonSettingDigHB
            //   FilterCombo   LO Offset       Samples    ConverterRate  Dec Ratio   ddc on?
            {       8,          204.9000e6,       128,      204.8e6,        16,       true    };
    
    const FCDigSettings sweptCommonSettingWDSP
            {       9,          204.9000e6,       128,     2457.6e6,       192,       true    };
    
    struct DigParams {
		const int digTypeIndex;  //used for dig tuning word arrays
        FCDigSettings const (&data)[REDDRAGON_CALIBRATED_FILTER_COMBOS][REDDRAGON_RESOLUTION_BANDWIDTHS];
        FCDigSettings const (&vectorCommonSetting) [REDDRAGON_CALIBRATED_FILTER_COMBOS][REDDRAGON_RESOLUTION_BANDWIDTHS];
        FCDigSettings const &sweptCommonSetting;
        FCDigSettings const (&noiseCommonSetting)[REDDRAGON_NOISE_SETUPS];
        FCParams const * ParamsToDetermineFC;
        DSPConverterSelectionS const dspConverter;
    };

                              //   index data    vectorCommonSetting         sweptCommonSetting       noiseCommonSetting
    DigParams const wdspParams  = { 1, dataWDSP , vectorCommonSettingWDSP ,  sweptCommonSettingWDSP,  noiseCommonSettingWDSP,  ParamsToDetermineFC_WDSP,  DSP_CONVERTER_AUTO };
    DigParams const dighbParams = { 0, dataDIGHB, vectorCommonSettingDigHB,  sweptCommonSettingDigHB, noiseCommonSettingDigHB, ParamsToDetermineFC_DigHB, DSP_CONVERTER_HIGH_SPEED};

	// These match index in the above table
	const std::string digNames[] = { "DIGHB", "WDSP" };

    DigParams const &getDigParams() {
        static DigParams const *currentDigParams(0);
        if (!currentDigParams) {
            if (REDDRAGONHW->GetNumDIGs()) {
                if (REDDRAGONHW->IsDigWDSP()) currentDigParams = &wdspParams;  // WDPS
                else                          currentDigParams = &dighbParams; // DIGHB.
            }
            if (!currentDigParams)
                COSMOS_THROW(LTXC::Cosmos::RuntimeError, "Invalid Setup", "At least one DSP DIG instrument type is required"); // no hwtypes found
        }
        return *currentDigParams;
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_DATA::GetLOSetup()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns LO Mux Setup given frequency
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double REDDRAGON_DATA::GetLOSetup(const double lo_frequency, bool& lo_mux_gain, double& lo_mux_dsa_in, double& low_mux_dsa_out)
{
    // Default values for LO setup requiring for lo_frequency > 10GHz
    double lo_power = REDDRAGON_LO_LEVEL;
    lo_mux_gain = true;
    lo_mux_dsa_in = 5.0;
    low_mux_dsa_out = 0.0;

    // Got following rule from Tam on 7/30/2019, for computing LO MUX Gain, LO Mux InputDSA, LO Generator Level setting
    struct lo_power_setup_struct {
        double frequency;
        double lo_gen_level;
        bool   lo_mux_gain;
        double lo_mux_dsa_in;
        double low_mux_dsa_out;
    };

    static lo_power_setup_struct lo_power_setup[] = {
        // frequency,       lo_gen_level, lo_mux_gain, lo_mux_dsa_in, low_mux_dsa_out
        // ---------, ------------------, -----------, -------------, ---------------
        {      700e6,  -12,       true,         0.0,             0.0 },
        {      1.5e9,   -9,       true,         0.0,             0.0 },
        {      3.0e9,   -5,       true,         0.0,             0.0 },
        {      5.5e9,   19,       false,        0.0,             0.0 }, //decent evm at 5.5GHz, diags passed
        {      6.0e9,   14,       false,        0.0,             0.0 }, 
        {      7.0e9,   20,       false,        0.0,             0.0 }, 
        {      10.0e9,  15,       true,         0.0,             0.0 },
        {      11.0e9,  20,       true,         0.0,             0.0 }, //Turn on mux gain for lo_frequency>10GHz to support FC13
        // > 10MHz uses the defaults setting
    };
    static int num_lo_power_setup = sizeof(lo_power_setup) / sizeof(lo_power_setup[0]);

    for (int ii = 0; ii < num_lo_power_setup; ++ii) {
        if (lo_frequency < lo_power_setup[ii].frequency) {
            lo_power        = lo_power_setup[ii].lo_gen_level;
            lo_mux_gain     = lo_power_setup[ii].lo_mux_gain;
            lo_mux_dsa_in   = lo_power_setup[ii].lo_mux_dsa_in;
            low_mux_dsa_out = lo_power_setup[ii].low_mux_dsa_out;
            break; // out of for (int ii = 0; ...)
        }
    }
//    std::cout<< "num of Lo power setup" << num_lo_power_setup << "LO Freq: " << lo_frequency << "\tLo Power: " << lo_power <<  "\tLO Mux Gain: " << lo_mux_gain << "\tLO Input DSA: " <<  lo_mux_dsa_in << "\tOutPut DSA: " << low_mux_dsa_out <<std::endl;

    return lo_power;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_DATA::GetMeasurePath()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns receive path based on measure mode and level
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF_RCV_PATH REDDRAGON_DATA::GetMeasurePath (const RF_MEASURE_MODE mode, const double frequency, const bool is_vector, const double level, const bool use_detector, const RF_PERFORMANCE performance, const bool is_harm)
{
    const int REDDRAGON_MEASURE_PATH_LEVELS =      49;
    const int REDDRAGON_MEASURE_PATH_FREQUENCIES = 12;
#define _PATH_1_ RF_RCV_PATH_1 /* SCALAR, Port LNA =   ON, RF LNA =  ON */
#define _PATH_2_ RF_RCV_PATH_2 /* SCALAR, Port LNA =   ON, RF LNA = OFF */
#define _PATH_3_ RF_RCV_PATH_3 /* SCALAR, Port LNA =  OFF, RF LNA =  ON */
#define _PATH_4_ RF_RCV_PATH_4 /* SCALAR, Port LNA =  OFF, RF LNA = OFF */
#define _PATH_5_ RF_RCV_PATH_5 /* SCALAR, Port LNA = TERM, RF LNA = OFF, Reflect Path Bypass, HighPower, using REFLECT path */
#define _PATH_6_ RF_RCV_PATH_6 /* INCIDENT, Port LNA = TERM, RF LNA =  ON, Reflect Path Gain   */
#define _PATH_7_ RF_RCV_PATH_7 /* INCIDENT, Port LNA = TERM, RF LNA = OFF, Reflect Path Bypass */
#define _PATH_8_ RF_RCV_PATH_8 /* REFLECT,  Port LNA = TERM, RF LNA =  ON, Reflect Path Gain   */
#define _PATH_9_ RF_RCV_PATH_9 /* REFLECT,  Port LNA = TERM, RF LNA = OFF, Reflect Path Bypass */

    static RF_RCV_PATH SCALAR_HIGHLINEARITY_MeasureRangingPath[REDDRAGON_MEASURE_PATH_LEVELS][REDDRAGON_MEASURE_PATH_FREQUENCIES] = {
        /* >=Power\    <=599MHz,  <=1GHz,   <=2GHz,   <=3GHz,   <=4GHz,   <=5GHz,   <=6GHz,   <=7GHz,   <=8GHz,   <=9GHz,  <=10GHz, > 10GHz */
        /* >=  20 */ { _PATH_4_, _PATH_5_, _PATH_5_, _PATH_5_, _PATH_5_, _PATH_5_, _PATH_5_, _PATH_5_, _PATH_5_, _PATH_5_, _PATH_5_, _PATH_4_ },
        /* >=  17 */ { _PATH_4_, _PATH_5_, _PATH_5_, _PATH_5_, _PATH_5_, _PATH_5_, _PATH_5_, _PATH_5_, _PATH_5_, _PATH_4_, _PATH_4_, _PATH_4_ },
        /* >=  14 */ { _PATH_4_, _PATH_4_, _PATH_5_, _PATH_5_, _PATH_5_, _PATH_5_, _PATH_5_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_ },
        /* >=  11 */ { _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_ },
        /* >=   8 */ { _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_ },
        /* >=   5 */ { _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_2_ },
        /* >=   2 */ { _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_2_, _PATH_2_ },
        /* >=  -1 */ { _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_2_, _PATH_2_, _PATH_2_ },
        /* >=  -4 */ { _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_ },
        /* >=  -7 */ { _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_ },
        /* >= -10 */ { _PATH_4_, _PATH_4_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_1_ },
        /* >= -13 */ { _PATH_4_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_1_, _PATH_1_ },
        /* >= -16 */ { _PATH_4_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -19 */ { _PATH_4_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -22 */ { _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -25 */ { _PATH_2_, _PATH_2_, _PATH_2_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -28 */ { _PATH_2_, _PATH_2_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -31 */ { _PATH_2_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -34 */ { _PATH_2_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -37 */ { _PATH_2_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -40 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -43 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -46 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -49 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -52 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -55 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -58 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -61 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -64 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -67 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -70 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -73 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -76 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -79 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -82 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -85 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -88 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -91 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -94 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -97 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >=-100 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >=-103 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >=-106 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >=-109 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >=-112 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >=-115 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >=-118 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >=-121 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >=-124 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
    };                

    static RF_RCV_PATH SCALAR_HIGHSNR_MeasureRangingPath[REDDRAGON_MEASURE_PATH_LEVELS][REDDRAGON_MEASURE_PATH_FREQUENCIES] = {
        /* >=Power\  <=599.9MHz,   <=1GHz,   <=2GHz,   <=3GHz,   <=4GHz,   <=5GHz,   <=6GHz,   <=7GHz,   <=8GHz,   <=9GHz,  <=10GHz, > 10GHz */
        /* >=  20 */ { _PATH_5_, _PATH_5_, _PATH_5_, _PATH_5_, _PATH_5_, _PATH_5_, _PATH_5_, _PATH_5_, _PATH_5_, _PATH_5_, _PATH_5_, _PATH_4_ },
        /* >=  17 */ { _PATH_5_, _PATH_5_, _PATH_5_, _PATH_5_, _PATH_5_, _PATH_5_, _PATH_5_, _PATH_5_, _PATH_5_, _PATH_4_, _PATH_4_, _PATH_4_ },
        /* >=  14 */ { _PATH_4_, _PATH_4_, _PATH_5_, _PATH_5_, _PATH_5_, _PATH_5_, _PATH_5_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_ },
        /* >=  11 */ { _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_ },
        /* >=   8 */ { _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_2_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_ },
        /* >=   5 */ { _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_2_, _PATH_2_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_2_ },
        /* >=   2 */ { _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_2_, _PATH_2_, _PATH_4_, _PATH_2_, _PATH_2_, _PATH_2_ },
        /* >=  -1 */ { _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_ },
        /* >=  -4 */ { _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_4_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_ },
        /* >=  -7 */ { _PATH_4_, _PATH_4_, _PATH_4_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_ },
        /* >= -10 */ { _PATH_4_, _PATH_4_, _PATH_4_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_ },
        /* >= -13 */ { _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_ },
        /* >= -16 */ { _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_1_ },
        /* >= -19 */ { _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -22 */ { _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -25 */ { _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -28 */ { _PATH_2_, _PATH_2_, _PATH_2_, _PATH_2_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -31 */ { _PATH_2_, _PATH_2_, _PATH_2_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -34 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -37 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -40 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -43 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -46 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -49 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -52 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -55 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -58 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -61 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -64 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -67 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -70 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -73 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -76 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -79 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -82 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -85 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -88 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -91 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -94 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >= -97 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >=-100 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >=-103 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >=-106 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >=-109 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >=-112 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >=-115 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >=-118 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >=-121 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
        /* >=-124 */ { _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_, _PATH_1_ },
    };                

    // static int REDDRAGON_SCALAR_MEASURE_PATH_LEVELS = sizeof(SCALAR_MeasureRangingPath) / sizeof(SCALAR_MeasureRangingPath[0]);

    static RF_RCV_PATH REFLECT_MeasureRangingPath[REDDRAGON_MEASURE_PATH_LEVELS][REDDRAGON_MEASURE_PATH_FREQUENCIES] = {
        /* >=Power\  <=599.9MHz,   <=1GHz,   <=2GHz,   <=3GHz,   <=4GHz,   <=5GHz,   <=6GHz,   <=7GHz,   <=8GHz,   <=9GHz,  <=10GHz, > 10GHz */
        /* >=  20 */ { _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_ },
        /* >=  17 */ { _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_ },
        /* >=  14 */ { _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_ },
        /* >=  11 */ { _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_ },
        /* >=   8 */ { _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_ },
        /* >=   5 */ { _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_ },
        /* >=   2 */ { _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_ },
        /* >=  -1 */ { _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_ },
        /* >=  -4 */ { _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >=  -7 */ { _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >= -10 */ { _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >= -13 */ { _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >= -16 */ { _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >= -19 */ { _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >= -22 */ { _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >= -25 */ { _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >= -28 */ { _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >= -31 */ { _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >= -34 */ { _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >= -37 */ { _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >= -40 */ { _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >= -43 */ { _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >= -46 */ { _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >= -49 */ { _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >= -52 */ { _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >= -55 */ { _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >= -58 */ { _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >= -61 */ { _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >= -64 */ { _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >= -67 */ { _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >= -70 */ { _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >= -73 */ { _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >= -76 */ { _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >= -79 */ { _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >= -82 */ { _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >= -85 */ { _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >= -88 */ { _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >= -91 */ { _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >= -94 */ { _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >= -97 */ { _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >=-100 */ { _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >=-103 */ { _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >=-106 */ { _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >=-109 */ { _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >=-112 */ { _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >=-115 */ { _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >=-118 */ { _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >=-121 */ { _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
        /* >=-124 */ { _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_, _PATH_6_ },
    };                
    // static int REDDRAGON_REFLECT_MEASURE_PATH_LEVELS = sizeof(REFLECT_MeasureRangingPath) / sizeof(REFLECT_MeasureRangingPath[0]);

    static double measure_frequency_list[REDDRAGON_MEASURE_PATH_FREQUENCIES] = { 599.9e6, 1.0e9, 2.0e9, 3.0e9, 4.0e9, 5.0e9, 6.0e9, 7.0e9, 8.0e9, 9.0e9, 10.0e9, DBL_MAX };
    // find frequency index
    int frequency_index = 0;
    for (frequency_index = 0; frequency_index < (REDDRAGON_MEASURE_PATH_FREQUENCIES - 1); ++frequency_index)
        if (frequency <= measure_frequency_list[frequency_index])
            break;
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "REDDRAGON_DATA::GetMeasurePath() - frequency: %0.1f MHz, frequency_index: %d", frequency, frequency_index);

    static double measure_level_list[REDDRAGON_MEASURE_PATH_LEVELS] = { 23, 20, 17, 14, 11, 8, 5, 2, -1, -4, -7, -10, -13, -16, -19, -22, -25, -28, -31, -34, -37, -40, -43, -46, -49, -52, -55, -58, -61, -64, -67, -70, -73, -76, -79, -82, -85, -88, -91, -94, -97, -100, -103, -106, -109, -112, -115, -118, -121 };
    // find level index
    int level_index = 0;
    for (level_index = 0; level_index < (REDDRAGON_MEASURE_PATH_LEVELS - 1); ++level_index)
        if (level >= (measure_level_list[level_index] - 3.0))
            break;
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "REDDRAGON_DATA::GetMeasurePath() - level: %0.1f dBm, level_index: %d", level, level_index);
    // std::cout << "REDDRAGON_DATA::GetMeasurePath() - (frequency: " << frequency << ", level: " << level << ") = (frequency_index: " << frequency_index << ", level_index: " << level_index << ")" << std::endl;

    // Select the path based on the table by measure mode
    if (mode == RF_SCALAR) { // scalar
        if (performance == RF_PERFORMANCE_HIGH_LINEARITY) {
            RF_RCV_PATH path = SCALAR_HIGHLINEARITY_MeasureRangingPath[level_index][frequency_index];

            if (is_harm)
                return (path == _PATH_1_) ? _PATH_3_ : _PATH_4_;

            return path;
        }
        else if (performance == RF_PERFORMANCE_HIGH_SNR) {
            RF_RCV_PATH path = SCALAR_HIGHSNR_MeasureRangingPath[level_index][frequency_index];

            if (is_harm)
                return (path == _PATH_1_) ? _PATH_3_ : _PATH_4_;
            else if (path == _PATH_5_ && frequency < 300e6)
                path = _PATH_4_;   // Do not use directional couplers < 300MHz: SPR191821

            return path;
        }
        else //no other performance mode supported
            return RF_RCV_PATH_UNKNOWN;
    }
    else if (mode == RF_INCIDENT) { // incident
        // Incident and reflect have the same gain nominally.
        return (REFLECT_MeasureRangingPath[level_index][frequency_index]);
    }
    else { // reflected
        // Reflect/Incident uses the same MeasureRangingPath table, but return path needs to be updated to reflect REFLECT path vs INCIDENT path
        RF_RCV_PATH reflect_path = (REFLECT_MeasureRangingPath[level_index][frequency_index]);
        if (reflect_path == _PATH_6_) reflect_path = _PATH_8_;
        if (reflect_path == _PATH_7_) reflect_path = _PATH_9_;
        return reflect_path;
    }
    return _PATH_4_;
}



//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_DATA::PopulateMeasureDataFromFC()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Populates REDDRAGON_MEASURE_DATA object with given Filter Combo's properties
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_DATA::PopulateMeasureDataFromFC (REDDRAGON_MEASURE_DATA &data, int filterCombo)
{
    /////////////////////
    //grab filter combo info from ReddragonSupport
    IFFilterCombo selectedCombo = filterCombos[filterCombo - 1];

    //get IF params to be used with SetMeasureUser and SetDigitzer APIs
    REDDRAGON_SUPPORT::GetIFParamsFromFC(filterCombo, data.pm_filter_frequency, data.pm_filter_type, data.diplexer_frequency);
    
    /////////////////////
    //populate DSP filter info
    data.Dig_FilterType = selectedCombo.dspFilterType;
    data.Dig_FilterFrequency = selectedCombo.dspFilterFrequency;
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_DATA::GetMeasureData()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns measure data based on index
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_DATA::GetMeasureData(REDDRAGON_MEASURE_DATA &data, double centerFreq, unsigned short resolution_bw_index)
{
    int filterCombo = 0;
    const FCParams* fcP = getDigParams().ParamsToDetermineFC;
    
    //determine what filter combo to use based on centerFreq, pass in FCParams obj (which varies for WDSP vs DigHB) 
    filterCombo = REDDRAGON_SUPPORT::GetFilterComboFromParams(centerFreq, fcP, true);         

    // digitizer data per filter combination and resolution bandwidth
    int filt_index = 1;
    switch (filterCombo) {
        case 1:   filt_index = 0; break;
        case 8:   filt_index = 1; break;
        case 9:   filt_index = 1; break;
        case 17:  filt_index = 0; break;
        default:  filt_index = 1; break;
    }
    int res_bw_index = ((resolution_bw_index >= 0) && (resolution_bw_index < REDDRAGON_RESOLUTION_BANDWIDTHS)) ? resolution_bw_index : (REDDRAGON_RESOLUTION_BANDWIDTHS - 1);

    FCDigSettings digSettings = getDigParams().data[filt_index][res_bw_index];

    //Populate all params from specific filter combo
    PopulateMeasureDataFromFC(data, filterCombo);
 
     //populate all Dig Params from table
    data.Dig_ConverterRate = digSettings.ConverterRate;
    data.Dig_DecRatio = digSettings.DecimationRatio;
    data.sample_rate = digSettings.ConverterRate / digSettings.DecimationRatio;
    data.if_frequency = digSettings.LOOffset;
    data.samples = digSettings.Samples;
    data.Dig_DDC = digSettings.ddcOn;

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_DATA::GetDSPConverter()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
DSPConverterSelectionS const REDDRAGON_DATA::GetDSPConverter()
{
    return getDigParams().dspConverter;
}
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_DATA::GetMeasureData()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns measure settings based on resolution bandwidth
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_DATA::GetMeasureData(REDDRAGON_MEASURE_DATA &data, double centerFreq, double band)
{
  // look for bandwidth index and save it
  static double bands[REDDRAGON_RESOLUTION_BANDWIDTHS] = { 0.0, 100.0, 300.0, 1000.0, 3000.0, 10000.0, 30000.0, 100000.0 };
  unsigned short index;
  for (index = 0 ; index < REDDRAGON_RESOLUTION_BANDWIDTHS ; ++index)
    if (band <= bands[index])
      break;
  if (index == REDDRAGON_RESOLUTION_BANDWIDTHS)
    --index;

  // return digitizer data for resolution bandwidth
  REDDRAGON_DATA::GetMeasureData(data, centerFreq, index);
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_DATA::GetSourceFactors()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns source factors based on source path
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
REDDRAGON_SRC_FACTORS REDDRAGON_DATA::GetSourceFactors (const RF_SRC_PATH path)
{
  // create src factors structure
  REDDRAGON_SRC_FACTORS factors;

  double muxDsaIn[] = { 0.0, 0.0, 0.0, 0.0, 0.0};
  // set mux input dsa factor
  factors.mux_dsa_in = muxDsaIn[path - RF_SRC_PATH_1];

 // RF_PORT_GAIN muxGain[] = { RF_PORT_GAIN_ON, RF_PORT_GAIN_OFF, RF_PORT_GAIN_ON, RF_PORT_GAIN_OFF };
  bool muxGain[] = { true, false, true, false, false };
  // set mux gain factor
  factors.mux_gain = muxGain[path - RF_SRC_PATH_1];

  // set port input dsa factor
  double portDsaIn[] = { 0.0, 0.0, 0.0, 0.0, 0.0 };
  factors.port_dsa_in = portDsaIn[path - RF_SRC_PATH_1];

  // set port gain factor
 // RF_PORT_GAIN portGain[] = {RF_PORT_GAIN_ON, RF_PORT_GAIN_ON, RF_PORT_GAIN_OFF, RF_PORT_GAIN_OFF};
  bool portGain[] = {true, true, false, false, false};

  factors.port_gain = portGain[path-RF_SRC_PATH_1];

  // set port output dsa factor
  double portDsaOut[] = { 0.0, 0.0, 0.0, 0.0, 0.0 };
  factors.port_dsa_out = portDsaOut[path-RF_SRC_PATH_1];

  // return factors
  return factors;
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_DATA::GetMeasureFactors()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns measure factors based on path
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
REDDRAGON_MSR_FACTORS REDDRAGON_DATA::GetMeasureFactors (const RF_RCV_PATH path, const double portDSA, const double ifDSA, const double vectorDSA, const bool is_vector)
{
    // factors per path
    REDDRAGON_MSR_FACTORS factors;

    switch (path) {
    case RF_RCV_PATH_1: /* SCALAR, Port LNA =   ON, RF LNA =  ON */
        factors.mode       = RF_PORT_RCV_MODE_SCALAR;
        factors.port_gain  = RF_PORT_GAIN_ON;
        factors.rcv_gain   = RF_PORT_GAIN_ON;
        factors.dsa_port   = portDSA;
        factors.dsa_vector = REDDRAGON_MODULE::DSA_ATTEN_MAX;
        factors.dsa_if     = ifDSA;
        break;
    case RF_RCV_PATH_2: /* SCALAR, Port LNA =   ON, RF LNA = OFF */
        factors.mode       = RF_PORT_RCV_MODE_SCALAR;
        factors.port_gain  = RF_PORT_GAIN_ON;
        factors.rcv_gain   = RF_PORT_GAIN_OFF;
        factors.dsa_port   = portDSA;
        factors.dsa_vector = REDDRAGON_MODULE::DSA_ATTEN_MAX;
        factors.dsa_if     = ifDSA;
        break;
    case RF_RCV_PATH_3: /* SCALAR, Port LNA =  OFF, RF LNA =  ON */
        factors.mode       = RF_PORT_RCV_MODE_SCALAR;
        factors.port_gain  = RF_PORT_GAIN_OFF;
        factors.rcv_gain   = RF_PORT_GAIN_ON;
        factors.dsa_port   = portDSA;
        factors.dsa_vector = REDDRAGON_MODULE::DSA_ATTEN_MAX;
        factors.dsa_if     = ifDSA;
        break;
    case RF_RCV_PATH_4: /* SCALAR, Port LNA =  OFF, RF LNA = OFF */
        factors.mode       = RF_PORT_RCV_MODE_SCALAR;
        factors.port_gain  = RF_PORT_GAIN_OFF;
        factors.rcv_gain   = RF_PORT_GAIN_OFF;
        factors.dsa_port   = portDSA;
        factors.dsa_vector = REDDRAGON_MODULE::DSA_ATTEN_MAX;
        factors.dsa_if     = ifDSA;
        break;
    case RF_RCV_PATH_5: /* SCALAR, Port LNA = TERM, RF LNA = OFF, Reflect Path Bypass, HighPower, using REFLECT path */
        factors.mode       = RF_PORT_RCV_MODE_REFLECTED_TERM;
        factors.port_gain  = RF_PORT_GAIN_TERMINATED;
        factors.rcv_gain   = RF_PORT_GAIN_OFF;
        factors.dsa_port   = REDDRAGON_MODULE::DSA_ATTEN_MAX;
        factors.dsa_vector = portDSA;
        factors.dsa_if     = ifDSA;
        break;
    case RF_RCV_PATH_6: /* INCIDENT, Port LNA = TERM, RF LNA =  ON, Reflect Path Gain   */
        factors.mode       = RF_PORT_RCV_MODE_INCIDENT;
        factors.port_gain  = RF_PORT_GAIN_TERMINATED;
        factors.rcv_gain   = RF_PORT_GAIN_ON;
        factors.dsa_port   = REDDRAGON_MODULE::RF_DSA_IGNORE;
        factors.dsa_vector = portDSA;
        factors.dsa_if     = ifDSA;
        break;
    case RF_RCV_PATH_7: /* INCIDENT, Port LNA = TERM, RF LNA = OFF, Reflect Path Bypass */
        factors.mode       = RF_PORT_RCV_MODE_INCIDENT;
        factors.port_gain  = RF_PORT_GAIN_TERMINATED;
        factors.rcv_gain   = RF_PORT_GAIN_OFF;
        factors.dsa_port   = REDDRAGON_MODULE::RF_DSA_IGNORE;
        factors.dsa_vector = portDSA;
        factors.dsa_if     = ifDSA;
        break;
    case RF_RCV_PATH_8: /* REFLECT,  Port LNA = TERM, RF LNA =  ON, Reflect Path Gain   */
        factors.mode       = is_vector ? RF_PORT_RCV_MODE_REFLECTED_SRC : RF_PORT_RCV_MODE_REFLECTED_TERM;
        factors.port_gain  = RF_PORT_GAIN_TERMINATED;
        factors.rcv_gain   = RF_PORT_GAIN_ON;
        factors.dsa_port   = is_vector ? REDDRAGON_MODULE::RF_DSA_IGNORE : REDDRAGON_MODULE::DSA_ATTEN_MAX;
        factors.dsa_vector = portDSA;
        factors.dsa_if     = ifDSA;
        break;
    case RF_RCV_PATH_9: /* REFLECT,  Port LNA = TERM, RF LNA = OFF, Reflect Path Bypass */
        factors.mode       = is_vector ? RF_PORT_RCV_MODE_REFLECTED_SRC : RF_PORT_RCV_MODE_REFLECTED_TERM;
        factors.port_gain  = RF_PORT_GAIN_TERMINATED;
        factors.rcv_gain   = RF_PORT_GAIN_OFF;
        factors.dsa_port   = is_vector ? REDDRAGON_MODULE::RF_DSA_IGNORE : REDDRAGON_MODULE::DSA_ATTEN_MAX;
        factors.dsa_vector = portDSA;
        factors.dsa_if     = ifDSA;
        break;
    case RF_RCV_PATH_13: /* NOISE, Port LNA = ON, RF LNA = ON, All measure DSAs = 0 */
        factors.mode       = RF_PORT_RCV_MODE_SCALAR;
        factors.port_gain  = RF_PORT_GAIN_ON;
        factors.rcv_gain   = RF_PORT_GAIN_ON;
        factors.dsa_port   = portDSA;          // 0.0
        factors.dsa_vector = REDDRAGON_MODULE::DSA_ATTEN_MAX;
        factors.dsa_if     = ifDSA;            // 0.0
        break;
    default: /* Non-supported receive path */
        factors.mode       = RF_PORT_RCV_MODE_ISOLATED;
        factors.port_gain  = RF_PORT_GAIN_TERMINATED;
        factors.rcv_gain   = RF_PORT_GAIN_TERMINATED;
        factors.dsa_port   = REDDRAGON_MODULE::DSA_ATTEN_MAX;
        factors.dsa_vector = REDDRAGON_MODULE::DSA_ATTEN_MAX;
        factors.dsa_if     = REDDRAGON_MODULE::DSA_ATTEN_MAX;
        break;
    }

    // return factors for path
    return factors;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_DATA::GetMeasureMaxLevel()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns measure maximum level based on path and frequency
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double REDDRAGON_DATA::GetMeasureMaxLevel(const RF_RCV_PATH path, const double frequency, const bool useDetector)
{
  // define level
    double max_level = -45.0;

    if( path==RF_RCV_PATH_1 ) // Scalar
    {
        max_level = -42.0;
    }
    else if(path==RF_RCV_PATH_3) // Incident
    {
        max_level = -38.0;
    }
    else if(path==RF_RCV_PATH_2) // Reflected
    {
        max_level = -33.0;
    }

  // return max level
  return max_level;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_DATA::GetRcvPortDiplexer()
// return port diplexer based on diplexer_frequency
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF_PORT_DIPLEXER REDDRAGON_DATA::GetRcvPortDiplexer(const double diplexer_frequency, double& hw_diplexer_frequency)
{
    RF_PORT_DIPLEXER diplexer;
    hw_diplexer_frequency = diplexer_frequency; // by default selected diplexer filter matches requested diplexer filter frequency
    if (diplexer_frequency <= 7e6) {
        diplexer = RF_PORT_DIPLEXER_7MHZ;
        hw_diplexer_frequency = 7e6;
    }
    else if (diplexer_frequency <= 50e6) {
        diplexer = RF_PORT_DIPLEXER_50MHZ;
        hw_diplexer_frequency = 50e6;
    }
    else if (diplexer_frequency <= 200e6) {
        diplexer = RF_PORT_DIPLEXER_200MHZ;
        hw_diplexer_frequency = 200e6;
    }
    else if (diplexer_frequency <= 400e6) {
        diplexer = RF_PORT_DIPLEXER_400MHZ;
        hw_diplexer_frequency = 400e6;
    }
    else if (diplexer_frequency <= 800e6) {
        diplexer = RF_PORT_DIPLEXER_800MHZ;
        hw_diplexer_frequency = 800e6;
    }
    else {
        diplexer = RF_PORT_DIPLEXER_3200MHZ;
        hw_diplexer_frequency = 3200e6;
    }

    return diplexer;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_DATA::GetRcvPortFilter()
// return port filter based on filter type and filter_frequency
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF_PORT_FILTER REDDRAGON_DATA::GetRcvPortFilter(const RF_FILTER_TYPE filter_type, const double filter_frequency, double& hw_filter_frequency)
{
    hw_filter_frequency = filter_frequency; // by default selected filter matches requested filter frequency
    RF_PORT_FILTER filter(RF_RD_FILTER_BYPASS);
    if (filter_type == RF_FILTER_NONE) {
        filter = RF_RD_FILTER_BYPASS;
    }
    else if (filter_type == RF_FILTER_BAND_PASS) {
        filter = RF_RD_FILTER_BP_1MHZ;
        hw_filter_frequency = 1e6;
    }
    else if (filter_type == RF_FILTER_HIGH_PASS) {
        if (filter_frequency < 1000e6)
            filter = RF_RD_FILTER_BYPASS;
        else {
            filter = RF_RD_FILTER_HP_1000MHZ;
            hw_filter_frequency = 1000e6;
        }
    }
    else if (filter_type == RF_FILTER_LOW_PASS) {
        if (filter_frequency <= 25e6) {
            filter = RF_RD_FILTER_LP_25MHZ;
            hw_filter_frequency = 25e6;
        }
        else if (filter_frequency <= 50e6) {
            filter = RF_RD_FILTER_LP_50MHZ;
            hw_filter_frequency = 50e6;
        }
        else if (filter_frequency <= 100e6) {
            filter = RF_RD_FILTER_LP_100MHZ;
            hw_filter_frequency = 100e6;
        }
        else if (filter_frequency <= 200e6) {
            filter = RF_RD_FILTER_LP_200MHZ;
            hw_filter_frequency = 200e6;
        }
        else if (filter_frequency <= 1000e6) {
            filter = RF_RD_FILTER_LP_1000MHZ;
            hw_filter_frequency = 1000e6;
        }
        else
            filter = RF_RD_FILTER_BYPASS;
    }
    return filter;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_DATA::GetRcvMSBFilter()
// return msb filter based on frequency and filter type
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF_MSB_FILTER REDDRAGON_DATA::GetRcvMSBFilter(const RF_FILTER_TYPE filter_type, const double filter_frequency)
{
    RF_MSB_FILTER filter(RF_MSB_FILTER_BYPASS);
    if (filter_type == RF_FILTER_NONE) {
        filter = RF_MSB_FILTER_BYPASS;
    }
    else if (filter_type == RF_FILTER_BAND_PASS) {
        filter = RF_MSB_FILTER_BYPASS;
    }
    else if (filter_type == RF_FILTER_HIGH_PASS) {
        filter = RF_MSB_FILTER_BYPASS;
    }
    else if (filter_type == RF_FILTER_LOW_PASS) {
        if (filter_frequency <= 900e6)
            filter = RF_MSB_FILTER_LP_900MHZ;
        else if (filter_frequency <= 1900e6)
            filter = RF_MSB_FILTER_LP_1900MHZ;
        else if (filter_frequency <= 2400e6)
            filter = RF_MSB_FILTER_LP_2400MHZ;
        else
            filter = RF_MSB_FILTER_BYPASS;
    }
    return filter;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_DATA::IFDIGPath()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int REDDRAGON_DATA::IFDIGPath(const double filter, const double diplexer)
{
  return (filter > REDDRAGON_DIG_THRU_PATH_LIMIT && diplexer > REDDRAGON_DIG_THRU_PATH_LIMIT ? 1 : 0);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_DATA::ApplyScalarMeasureCalibration()
// scalar measure calibration computation service
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_DATA::ApplyScalarMeasureCalibration(/* input  params */ int port, int rcv_rf_discriminator, int if_diplexer, int if_filter, int msb_filter, int dig_filter, int dig_converter, int rcv_path, bool linearity, double msr_level, double msr_rf_frequency, double msr_if_frequency,
                                                   /* output params */ double& rf_gain, double& if_gain, double& if_response, double& if_dsa_gain_cache, int& port_dsa_code_to_program, double& port_dsa_attn_value, int& if_dsa_code_to_program, double& if_dsa_attn_value, int& msb_dsa_code_to_program, double& msb_dsa_attn_value, int overlay_resource_num, BoolS& CheckForInterpolation)
{
    int key1(0), key2(0), key3(0), key4(0), key5(0), key6(0), key7(0), key8(0);
    FACTOR_TYPE offset(0);
    bool error(true);
    int num_factors(0);
    double gain_complete_path_with_dsa0 = 0.0, port_dsa_delta_array_value = 0.0, if_dsa_delta_array_value = 0.0, msb_dsa_delta_array_value = 0.0;
    int module = (int)REDDRAGON_IF_PORT_MODULE_NUM(RF_PORT(port));

    // reset the output parameters for Gain=0, Attn=0, DSACode=0
    rf_gain = if_gain = if_response = if_dsa_gain_cache = port_dsa_attn_value = if_dsa_attn_value = msb_dsa_attn_value = 0.0;
    port_dsa_code_to_program = if_dsa_code_to_program = msb_dsa_code_to_program = 0;
    // Step 1 : Get complete RF path (RF + IF + MSB) gain with all DSA set to 0 with nominal IFFreq
    //    CALFACTOR                                                       # KEYS #FACTORS  KEY1     : KEY2     : KEY3     : KEY4     : KEY5     : KEY6     : KEY7     : KEY8     : RF FREQUENCY
    //    ----------------------------------------------------------------   ----  -------  --------   --------   --------   --------   --------   --------   --------   --------   ------------
    // {"SCALAR_MEASURE_PATH_ABS_GAIN",                                        8,   1}, // PORT     : RFPATH   : RFDiscri : IFDiplex : IFFilter : MSBFilter: DIGFilter: DIGConv  : RF FREQUENCY
    key1 = (int)port; key2 = (int)rcv_path; key3 = (int)rcv_rf_discriminator + 1; key4 = (int)if_diplexer + 1; key5 = (int)if_filter + 1; key6 = (int)msb_filter + 1; key7 = dig_filter; key8 = dig_converter;

    double* cal_path_abs_gain = REDDRAGONReadCalFactors->Get(REDDRAGON_SCALAR_MEASURE_PATH_ABS_GAIN, key1, key2, key3, key4, key5, key6, key7, key8, msr_rf_frequency, true, &offset, error, &num_factors, -1, -1, CheckForInterpolation);
    if (cal_path_abs_gain != NULL) {
        gain_complete_path_with_dsa0 = cal_path_abs_gain[0];
        rf_gain += gain_complete_path_with_dsa0;
    }

    // Step 2 : Correct the complete RF path gain for the given IFFreq (not required based on curreent IFF Calibration strategy)

    // Step 3 : Compute the port module DUT/Vector DSA based on fixed formula
    double reqdPortAttn_dB = 15.0 - msr_level - gain_complete_path_with_dsa0 ;  //IF gain compensates now
//    std::cout << msr_level << "\t";
//    std::cout << gain_complete_path_with_dsa0 << "\t ";
//    std::cout << "reqdPortAttn_dB: " << reqdPortAttn_dB << "msr_level: " << msr_level << std::endl;
    double gain_and_level = gain_complete_path_with_dsa0 + msr_level;
//    std::cout << "gain_and_level: " << gain_and_level << std::endl;
    //const double DSA_SELECTION_THRESHOLD = -19; //which is 11dBm - 30dBm (average IF path gain)

    double approxIfGain = (if_diplexer == RF_PORT_DIPLEXER_7MHZ) ? 18.0 : 30.0 ; //30dB nominal gain, for filtercombo using 7MHz diplexer, gain is about 12dB  lower

    double DSA_SELECTION_THRESHOLD = 11.0 - approxIfGain;   //Target full scale (1.1Vpk = +11dBm) minus the IF gain

    //EVM Performance update- if gain_and_level is <= threshold, use IF and MSB DSAs only, otherwise use DUT and IF DSA
    if (gain_and_level <= DSA_SELECTION_THRESHOLD) {
        port_dsa_code_to_program = 0;
        port_dsa_attn_value = 0;
        port_dsa_delta_array_value = 0;
    }
    else {
        // Step 4 : Retrieve the port module DUT/Vector DSA delta gain
        //    CALFACTOR                                                       # KEYS #FACTORS  KEY1     : KEY2     : KEY3     : KEY4     : KEY5     : KEY6     : KEY7     : KEY8     : RF FREQUENCY
        //    ----------------------------------------------------------------   ----  -------  --------   --------   --------   --------   --------   --------   --------   --------   ------------
        // {"SCALAR_MEASURE_RF_DSA_DELTA_GAIN",                                    4, 128}, // PORT     : RFPATH   : RFDiscri : RFDSA    : 0        : 0        : 0        : 0        : RF FREQUENCY
        key1 = (int)port; key2 = (int)rcv_path; key3 = (int)rcv_rf_discriminator + 1; key4 = 1 /*RFDSA_1 */; key5 = 0; key6 = 0; key7 = 0; key8 = 0;
        double* port_dsa_delta_array;
        if(overlay_resource_num != -1 &&
         rcv_path <= 4) //==4
            port_dsa_delta_array = REDDRAGONReadCalFactors->Get(REDDRAGON_SCALAR_MEASURE_RF_DSA_DELTA_GAIN, key1, key2, key3, key4, key5, key6, key7, key8, msr_rf_frequency, true, &offset, error, &num_factors, overlay_resource_num);
            //port_dsa_delta_array = REDDRAGONReadCalFactors->Get(REDDRAGON_SCALAR_SOURCE_DELTA_RF_DSA_GAIN, overlay_resource_num, 1, 4, 0, 0, 0, 0, 0, msr_rf_frequency,  true, NULL, true, NULL, overlay_resource_num);
        else
             port_dsa_delta_array = REDDRAGONReadCalFactors->Get(REDDRAGON_SCALAR_MEASURE_RF_DSA_DELTA_GAIN, key1, key2, key3, key4, key5, key6, key7, key8, msr_rf_frequency, true, &offset, error, &num_factors);

        num_factors = REDDRAGONCAL->GetCalFactorNumValues( (UTL::RFFactorTypeS)REDDRAGON_SCALAR_MEASURE_RF_DSA_DELTA_GAIN);
        if (port_dsa_delta_array != NULL) {
            int dsa_code_index = 0;
            // For incident type of measurements, restrict the DSA Vector to 15dBm, code=60 (per HW Engr)
            if ((rcv_path == RF_RCV_PATH_6) || (rcv_path == RF_RCV_PATH_7)) num_factors = 61;
            // Look for reqdPortAttn_dB in port_dsa_delta_array, not exceeding DSA value
            ApproximationSearch<double> approximationSearch(port_dsa_delta_array, true);
            approximationSearch.run(0, num_factors - 1, reqdPortAttn_dB);
            dsa_code_index = approximationSearch.getComparisonIndex();

            port_dsa_code_to_program = dsa_code_index;
            port_dsa_attn_value = (double)port_dsa_code_to_program / 4.0; // DSA LSB = 0.25dBm
            port_dsa_delta_array_value = port_dsa_delta_array[dsa_code_index];
            rf_gain += port_dsa_delta_array_value;
        }
    }
    // std::cout << port_dsa_delta_array_value << "\t "; 
    // DSL
    // IFDSA and MSBDSA relationships
    //  Pdig = Pin + GNpath + GNrfdsa + GNifdsa + GNmsbdsa
    //  GNifdsa + GNmsbdsa = Pdig - Pin - GNpath - GNrfdsa
    //  2* GNifdsa = Pdig - Pin - GNpath - GNrfdsa
    //  GNifdsa = (Pdig - Pin - GNpath - GNrfdsa) / 2
    //        where: Pdig is "dig_target_level" = 4 or 9 dBm depending on precision
    //               Pin is "msr_level"
    //               GNpath is "gain_complete_path_with_dsa0"
    //               GNrfdsa is "port_dsa_delta_array_value"
    // GNmsbdsa = GNifdsa

    // Step 5 : Recompute the gain for IF and MSB gain (by equally distributing the remaining attenuation value)
    double dig_target_level = (linearity) ? 4.0 : 9.0; // 4dBm for LINEARITY, 9 dBm for SNR

    // Split the if_dsa_gain_cache between IFDSAAttn and MSBDSAAttn equally if in high linearity. Otherwise put all into 1
    double reqdIFDSAAttn_dB;

    //if gain and level is <= threshold, we use IF DSA and MSB, instead of DUT and IF
    if (gain_and_level <= DSA_SELECTION_THRESHOLD) {
        reqdIFDSAAttn_dB = reqdPortAttn_dB;
    }
    else {
        if_dsa_gain_cache = dig_target_level - msr_level - gain_complete_path_with_dsa0 - port_dsa_delta_array_value;
        reqdIFDSAAttn_dB = if_dsa_gain_cache;
    }
//    std::cout << "dig_target_level: " << dig_target_level << "msr_level: " << msr_level <<std::endl;
//    std::cout << "reqdIFDSAAttn_dB: " << reqdIFDSAAttn_dB << std::endl;

    // Step 6 : Correct the IF_DSA for the given IFFreq
    //    CALFACTOR                                                       # KEYS #FACTORS  KEY1     : KEY2     : KEY3     : KEY4     : KEY5     : KEY6     : KEY7     : KEY8     : RF FREQUENCY
    //    ----------------------------------------------------------------   ----  -------  --------   --------   --------   --------   --------   --------   --------   --------   ------------
    // {"SCALAR_MEASURE_IF_DSA_DELTA_GAIN",                                    8, 128}, // MODULE   : IFDSA    : 0        : IFDiplex : IFFilter : MSBFilter: DIGFilter: DIGConv  : 0 (FREQUENCY)
    key1 = (int)module; key2 = 1 /* Port IF DSA */; key3 = 0; key4 = (int)if_diplexer + 1; key5 = (int)if_filter + 1; key6 = (int)msb_filter + 1; key7 = dig_filter; key8 = dig_converter;
    double* if_dsa_delta_array = REDDRAGONReadCalFactors->Get(REDDRAGON_SCALAR_MEASURE_IF_DSA_DELTA_GAIN, key1, key2, key3, key4, key5, key6, key7, key8, 0.0, false, &offset, error, &num_factors);
    if (if_dsa_delta_array != NULL) {
        num_factors = REDDRAGONCAL->GetCalFactorNumValues( (UTL::RFFactorTypeS)REDDRAGON_SCALAR_MEASURE_IF_DSA_DELTA_GAIN);
        int dsa_code_index = 0;
        // Look for reqdIFDSAAttn_dB in if_dsa_delta_array, not exceeding DSA value
        ApproximationSearch<double> approximationSearch(if_dsa_delta_array, true);
        approximationSearch.run(0, num_factors - 1, reqdIFDSAAttn_dB);
        dsa_code_index = approximationSearch.getComparisonIndex();

        if_dsa_code_to_program = dsa_code_index;
        if_dsa_attn_value = (double)if_dsa_code_to_program / 4.0; // DSA LSB = 0.25dBm
        if_dsa_delta_array_value = if_dsa_delta_array[dsa_code_index];
        if_gain += if_dsa_delta_array_value;
    }

    //we only use MSB DSA if gain_and_level is <= to the threshold, otherwise DUT and IF DSA are used instead
    if (gain_and_level <= DSA_SELECTION_THRESHOLD) {
        // Step 7 : Correct the MSB_DSA for the given IFFreq. Add the difference of required IFDSAAttn and actual selected above to MSB_DSA
        double reqdMSBDSAAttn_dB = dig_target_level - msr_level - gain_complete_path_with_dsa0 - if_dsa_delta_array_value;

        //    CALFACTOR                                                       # KEYS #FACTORS  KEY1     : KEY2     : KEY3     : KEY4     : KEY5     : KEY6     : KEY7     : KEY8     : RF FREQUENCY
        //    ----------------------------------------------------------------   ----  -------  --------   --------   --------   --------   --------   --------   --------   --------   ------------
        // {"SCALAR_MEASURE_IF_DSA_DELTA_GAIN",                                    8, 128}, // MODULE   : IFDSA    : 0        : IFDiplex : IFFilter : MSBFilter: DIGFilter: DIGConv  : 0 (FREQUENCY)
        key1 = (int)module; key2 = 2 /* Port MSB DSA */; key3 = 0; key4 = (int)if_diplexer + 1; key5 = (int)if_filter + 1; key6 = (int)msb_filter + 1; key7 = dig_filter; key8 = dig_converter;
        double* msb_dsa_delta_array = REDDRAGONReadCalFactors->Get(REDDRAGON_SCALAR_MEASURE_IF_DSA_DELTA_GAIN, key1, key2, key3, key4, key5, key6, key7, key8, 0.0, false, &offset, error, &num_factors);
        if (msb_dsa_delta_array != NULL) {
            num_factors = REDDRAGONCAL->GetCalFactorNumValues( (UTL::RFFactorTypeS)REDDRAGON_SCALAR_MEASURE_IF_DSA_DELTA_GAIN);
            int dsa_code_index = 0;
            // Look for reqdMSBDSAAttn_dB in msb_dsa_delta_array, not exceeding DSA value
            ApproximationSearch<double> approximationSearch(msb_dsa_delta_array, true);
            approximationSearch.run(0, num_factors - 1, reqdMSBDSAAttn_dB);
            dsa_code_index = approximationSearch.getComparisonIndex();

            msb_dsa_code_to_program = dsa_code_index;
            msb_dsa_attn_value = (double)msb_dsa_code_to_program / 4.0; // DSA LSB = 0.25dBm
            msb_dsa_delta_array_value = msb_dsa_delta_array[dsa_code_index];
            if_gain += msb_dsa_delta_array_value;
        }
    }
    else {
        msb_dsa_code_to_program = 0;
        msb_dsa_attn_value = 0;
    }
//    std::cout << if_dsa_delta_array_value << "\t";
//    std::cout << msb_dsa_delta_array_value << "\n";
    
    // Step 8 : Get IF response calfactor array and find the right calfactor to return
    // populate if_response, which gets cached and used later in the calibrated Read functions (ReadPower, ReadEnvelopePower)
    
    int iff_delta_gain_module = REDDRAGON_PORT_MOD_IFF_DELTA_GAIN(RF_PORT(port));
    //    CALFACTOR                                                       # KEYS  #FACTORS  KEY1     : KEY2     : KEY3     : KEY4     : KEY5     : KEY6     : KEY7     : KEY8     : RF FREQUENCY
    // {"SCALAR_MEASURE_IF_FREQ_DELTA_GAIN",                                   8, 1000}, // MODULE   : IFDSA    : IFDiplex : IFFilter : MSBDSA   : MSBFilter: DIGFilter: DIGConv  : RF FREQUENCY   
    key1 = (int)iff_delta_gain_module; key2 = 1 /*TODO: Only Cal'ed for IFDSA=1, is this right?*/; key3 = (int)if_diplexer + 1;key4 = (int)if_filter + 1;key5 = 1 /*TODO: Only cal'ed for 1?*/;key6 = (int)msb_filter + 1 ; key7 = dig_filter; key8 = dig_converter;
    double * IFFreq_cf_array = REDDRAGONReadCalFactors->Get(REDDRAGON_SCALAR_MEASURE_IF_FREQ_DELTA_GAIN, key1, key2, key3, key4, key5, key6, key7, key8, msr_rf_frequency, false, &offset, error, &num_factors);
      
    if (IFFreq_cf_array != NULL)
    {
    
        //use absolute value of msr_if (in case it's negative)
        double abs_msr_if_frequency = MATH.Abs(msr_if_frequency);
    
        //split calfactor array into frequencies and its respective calfactor
        num_factors = REDDRAGONCAL->GetCalFactorNumValues( (UTL::RFFactorTypeS)REDDRAGON_SCALAR_MEASURE_IF_FREQ_DELTA_GAIN) / 2; 
        
        //get the freq step of IFF cal data
        double calFreqStep = IFFreq_cf_array[2] - IFFreq_cf_array[0];
        
        // Index = (difference of if freq from first freq / the frequency step)
        int cfIndex = (abs_msr_if_frequency - IFFreq_cf_array[0]) / calFreqStep;
        
        if (cfIndex < 0) //if If frequency is less than the first calfactor frequency
            cfIndex = 0;
        else if (cfIndex >= num_factors)
            cfIndex = num_factors - 1;
           
        //if calculation goes beyond max index (aka the if frequency is beyond the last available calfactor, then find the last calfactor by backtracking) 
        //we do this because there's extra 0's at the end of the calfactor array
        int lastCFFreq = num_factors - 1;
        while ((IFFreq_cf_array[cfIndex*2] == 0.0) && (0 != cfIndex))
        {
            cfIndex --;
            lastCFFreq = cfIndex;    
        }

        // if exact frequency, return actual calfactor OR If calculated index is beyond the last frequency, return last frequency calfactor
        if (IFFreq_cf_array[cfIndex * 2] == abs_msr_if_frequency || cfIndex == lastCFFreq)
            if_response = IFFreq_cf_array[cfIndex * 2+1];
        else //otherwise interpolate with the subsequent index (cfIndex is rounded down, so we want to interpolate with next point)
        {        
             double freq1 = IFFreq_cf_array[(cfIndex * 2)];       
             double factor1 = IFFreq_cf_array[(cfIndex * 2 + 1)];

             double freq2 = IFFreq_cf_array[(cfIndex * 2) + 2];
             double factor2 = IFFreq_cf_array[(cfIndex * 2 + 1) + 2];
            
             //using simulator, freq2 - freq1 might be 0, causing a divide by 0 error, avoid that
             if (freq2 - freq1 != 0)
                if_response = factor1 + (factor2 - factor1) / (freq2 - freq1) * (abs_msr_if_frequency - freq1);
             else
                if_response = factor1;
        }
//        std::cout << "if_response: " << if_response << std::endl;
//        std::cout << IFFreq_cf_array[(cfIndex * 2 + 1)] << "\t" << std::endl;
               
    } //end if IFFreq_cf_array != null
    
    // Debug
//    std::cout << gain_complete_path_with_dsa0 << "\t "<< port_dsa_delta_array_value << "\t "<< if_dsa_delta_array_value << "\t "<< msb_dsa_delta_array[dsa_code_index] << std:: endl;
//     std::cout << "REDDRAGON_DATA::ApplyScalarMeasureCalibration(): path=" << rcv_path;
//     std::cout << " rf_gain=" << rf_gain << " if_gain=" << if_gain << " if_response=" << if_response << std::endl;
//     std::cout << " port_dsa_code_to_program=" << port_dsa_code_to_program << " port_dsa_attn_value=" << port_dsa_attn_value;
//     std::cout << " if_dsa_gain_cache=" << if_dsa_gain_cache << std::endl;
//     std::cout << " if_dsa_atten_value= " << if_dsa_attn_value << " if_dsa_code_to_program =" << if_dsa_code_to_program << std::endl;
//     std::cout << " msb_dsa_atten_value= " << msb_dsa_attn_value << " msb_dsa_code_to_program =" << msb_dsa_code_to_program << std::endl;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_DATA::RetrieveScalarMeasureCalibration()
// Very similar to ApplyScalarMeasureCalibration but the differences are:
//  - only for RF calfactor, there is no calculation for IF response
//  - the dsa codes are inputs instead of outputs, this is because we do not want 
//    to use dsa codes different from current measure setup. We want to use
//    the same codes to find the RF gain for a new frequency
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_DATA::RetrieveScalarMeasureCalibration(/* input  params */ int port, int rcv_rf_discriminator, int if_diplexer, int if_filter, int msb_filter, int dig_filter, int dig_converter, int rcv_path, bool linearity, double msr_level, double msr_rf_frequency,
                                                   /* output params */ double& rf_gain, double& if_gain, int port_dsa_code_to_program, int if_dsa_code_to_program, int msb_dsa_code_to_program)
{
    int key1(0), key2(0), key3(0), key4(0), key5(0), key6(0), key7(0), key8(0);
    FACTOR_TYPE offset(0);
    bool error(true);
    int num_factors(0);
    double gain_complete_path_with_dsa0 = 0.0, port_dsa_delta_array_value = 0.0, if_dsa_delta_array_value = 0.0, msb_dsa_delta_array_value = 0.0;
    int module = (int)REDDRAGON_IF_PORT_MODULE_NUM(RF_PORT(port));

    // reset the output parameters for Gain=0, Attn=0
    rf_gain = if_gain = 0.0;
    
    // Step 1 : Get complete RF path (RF + IF + MSB) gain with all DSA set to 0 with nominal IFFreq
    //    CALFACTOR                                                       # KEYS #FACTORS  KEY1     : KEY2     : KEY3     : KEY4     : KEY5     : KEY6     : KEY7     : KEY8     : RF FREQUENCY
    //    ----------------------------------------------------------------   ----  -------  --------   --------   --------   --------   --------   --------   --------   --------   ------------
    // {"SCALAR_MEASURE_PATH_ABS_GAIN",                                        8,   1}, // PORT     : RFPATH   : RFDiscri : IFDiplex : IFFilter : MSBFilter: DIGFilter: DIGConv  : RF FREQUENCY
    key1 = (int)port; key2 = (int)rcv_path; key3 = (int)rcv_rf_discriminator + 1; key4 = (int)if_diplexer + 1; key5 = (int)if_filter + 1; key6 = (int)msb_filter + 1; key7 = dig_filter; key8 = dig_converter;

    double* cal_path_abs_gain = REDDRAGONReadCalFactors->Get(REDDRAGON_SCALAR_MEASURE_PATH_ABS_GAIN, key1, key2, key3, key4, key5, key6, key7, key8, msr_rf_frequency, true, &offset, error, &num_factors);
    if (cal_path_abs_gain != NULL) {
        gain_complete_path_with_dsa0 = cal_path_abs_gain[0];
        rf_gain += gain_complete_path_with_dsa0;
    }
    //std::cout << "SCALAR_MEASURE_PATH_ABS_GAIN = " << rf_gain;
    // Step 2 : Correct the complete RF path gain for the given IFFreq (not required based on curreent IFF Calibration strategy)

    // Step 3 : adjust the rf gain if needed base on the port module DUT/Vector DSA delta value
    double gain_and_level = gain_complete_path_with_dsa0 + msr_level;

    double approxIfGain = (if_diplexer == RF_PORT_DIPLEXER_7MHZ) ? 18.0 : 30.0 ; //30dB nominal gain, for filtercombo using 7MHz diplexer, gain is about 12dB  lower

    double DSA_SELECTION_THRESHOLD = 11.0 - approxIfGain;   //Target full scale (1.1Vpk = +11dBm) minus the IF gain

    //EVM Performance update- if gain_and_level is <= threshold, use IF and MSB DSAs only, otherwise use DUT and IF DSA
    if (gain_and_level <= DSA_SELECTION_THRESHOLD) {
        //do nothing
    }
    else {
        //    CALFACTOR                                                       # KEYS #FACTORS  KEY1     : KEY2     : KEY3     : KEY4     : KEY5     : KEY6     : KEY7     : KEY8     : RF FREQUENCY
        //    ----------------------------------------------------------------   ----  -------  --------   --------   --------   --------   --------   --------   --------   --------   ------------
        // {"SCALAR_MEASURE_RF_DSA_DELTA_GAIN",                                    4, 128}, // PORT     : RFPATH   : RFDiscri : RFDSA    : 0        : 0        : 0        : 0        : RF FREQUENCY
        key1 = (int)port; key2 = (int)rcv_path; key3 = (int)rcv_rf_discriminator + 1; key4 = 1 /*RFDSA_1 */; key5 = 0; key6 = 0; key7 = 0; key8 = 0;
        double* port_dsa_delta_array = REDDRAGONReadCalFactors->Get(REDDRAGON_SCALAR_MEASURE_RF_DSA_DELTA_GAIN, key1, key2, key3, key4, key5, key6, key7, key8, msr_rf_frequency, true, &offset, error, &num_factors);
        num_factors = REDDRAGONCAL->GetCalFactorNumValues( (UTL::RFFactorTypeS)REDDRAGON_SCALAR_MEASURE_RF_DSA_DELTA_GAIN);
        if (port_dsa_delta_array != NULL) {

            port_dsa_delta_array_value = port_dsa_delta_array[port_dsa_code_to_program];
            rf_gain += port_dsa_delta_array_value;
            //std::cout << "  SCALAR_MEASURE_RF_DSA_DELTA_GAIN = " <<  port_dsa_delta_array_value ;
        }
    }


    // Step 5 : Correct the IF_DSA for the given IFFreq
    //    CALFACTOR                                                       # KEYS #FACTORS  KEY1     : KEY2     : KEY3     : KEY4     : KEY5     : KEY6     : KEY7     : KEY8     : RF FREQUENCY
    //    ----------------------------------------------------------------   ----  -------  --------   --------   --------   --------   --------   --------   --------   --------   ------------
    // {"SCALAR_MEASURE_IF_DSA_DELTA_GAIN",                                    8, 128}, // MODULE   : IFDSA    : 0        : IFDiplex : IFFilter : MSBFilter: DIGFilter: DIGConv  : 0 (FREQUENCY)
    key1 = (int)module; key2 = 1 /* Port IF DSA */; key3 = 0; key4 = (int)if_diplexer + 1; key5 = (int)if_filter + 1; key6 = (int)msb_filter + 1; key7 = dig_filter; key8 = dig_converter;
    double* if_dsa_delta_array = REDDRAGONReadCalFactors->Get(REDDRAGON_SCALAR_MEASURE_IF_DSA_DELTA_GAIN, key1, key2, key3, key4, key5, key6, key7, key8, 0.0, false, &offset, error, &num_factors);
    if (if_dsa_delta_array != NULL) {
        num_factors = REDDRAGONCAL->GetCalFactorNumValues( (UTL::RFFactorTypeS)REDDRAGON_SCALAR_MEASURE_IF_DSA_DELTA_GAIN);

        if_dsa_delta_array_value = if_dsa_delta_array[if_dsa_code_to_program];
        if_gain += if_dsa_delta_array_value;
        //std::cout << " SCALAR_MEASURE_IF_DSA_DELTA_GAIN = " << if_dsa_delta_array_value;
    }

    //we only use MSB DSA if gain_and_level is <= to the threshold, otherwise DUT and IF DSA are used instead
    if (gain_and_level <= DSA_SELECTION_THRESHOLD) {
        // Step 6 : Correct the MSB_DSA for the given IFFreq.

        //    CALFACTOR                                                       # KEYS #FACTORS  KEY1     : KEY2     : KEY3     : KEY4     : KEY5     : KEY6     : KEY7     : KEY8     : RF FREQUENCY
        //    ----------------------------------------------------------------   ----  -------  --------   --------   --------   --------   --------   --------   --------   --------   ------------
        // {"SCALAR_MEASURE_IF_DSA_DELTA_GAIN",                                    8, 128}, // MODULE   : IFDSA    : 0        : IFDiplex : IFFilter : MSBFilter: DIGFilter: DIGConv  : 0 (FREQUENCY)
        key1 = (int)module; key2 = 2 /* Port MSB DSA */; key3 = 0; key4 = (int)if_diplexer + 1; key5 = (int)if_filter + 1; key6 = (int)msb_filter + 1; key7 = dig_filter; key8 = dig_converter;
        double* msb_dsa_delta_array = REDDRAGONReadCalFactors->Get(REDDRAGON_SCALAR_MEASURE_IF_DSA_DELTA_GAIN, key1, key2, key3, key4, key5, key6, key7, key8, 0.0, false, &offset, error, &num_factors);
        if (msb_dsa_delta_array != NULL) {
            num_factors = REDDRAGONCAL->GetCalFactorNumValues( (UTL::RFFactorTypeS)REDDRAGON_SCALAR_MEASURE_IF_DSA_DELTA_GAIN);

            msb_dsa_delta_array_value = msb_dsa_delta_array[msb_dsa_code_to_program];
            if_gain += msb_dsa_delta_array_value;
            //std::cout << " SCALAR_MEASURE_IF_DSA_DELTA_GAIN MSB = " << msb_dsa_delta_array_value;
        }
    }


}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_DATA::ApplyNoiseMeasureCalibration()
// noise measure calibration computation service
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_DATA::ApplyNoiseMeasureCalibration(/* input  params */ int port, int rcv_rf_discriminator, int if_diplexer, int if_filter, int msb_filter, int dig_filter, int dig_converter, int rcv_path, bool linearity, double msr_level, double msr_rf_frequency, double msr_if_frequency,
                                                  /* output params */ double& rf_gain, double& if_gain, double& if_response, double& if_dsa_gain_cache, int& port_dsa_code_to_program, double& port_dsa_attn_value, int& if_dsa_code_to_program, double& if_dsa_attn_value, int& msb_dsa_code_to_program, double& msb_dsa_attn_value)
{
    // TODO, Niraj: Not implemented yet
    int key1(0), key2(0), key3(0), key4(0), key5(0), key6(0), key7(0), key8(0);
    FACTOR_TYPE offset(0);
    bool error(false);
    int num_factors(0);
    // int module = (int)REDDRAGON_IF_PORT_MODULE_NUM(RF_PORT(port));

    //    CALFACTOR                                                       # KEYS #FACTORS  KEY1     : KEY2     : KEY3     : KEY4     : KEY5     : KEY6     : KEY7     : KEY8     : RF FREQUENCY
    //    ----------------------------------------------------------------   ----  -------  --------   --------   --------   --------   --------   --------   --------   --------   ------------
    // {"NOISE_MEASURE",                                                       2,   4}, // PORT     : Digitizer: 0        : 0        : 0        : 0        : 0        : 0        : RF FREQUENCY
    key1 = port; key2 = 0; key3 = 0; key4 = 0; key5 = 0; key6 = 0; key7 = 0; key8 = 0;
    FACTOR_TYPE* msr_cf = REDDRAGONReadCalFactors->Get(REDDRAGON_NOISE_MEASURE, key1, key2, key3, key4, key5, key6, key7, key8, msr_rf_frequency, false, &offset, error, &num_factors);
    if (msr_cf)
    {
        if_dsa_gain_cache = (msr_rf_frequency < 3e9 ? -20.0 : -8.0);
        if (msr_rf_frequency < 3e9 && (msr_rf_frequency + offset) >= 3e9)
            if_dsa_gain_cache = -8.0;
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_DATA::BuildSweptDigitizerTables()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Builds a table of tuning words per frequency for all digitizers in the system
void REDDRAGON_DATA::BuildSweptDigitizerTables()
{

	if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Entering REDDRAGON_DATA::BuildSweptDigitizerTables");

    // Run through the digitizers in the connection map, and for each one found
    // in the system build a tuning word table

    // Resource manager: see /vobs/source/include/dev/UnisonResourceManager.h
	UTL_RESOURCE_MANAGER* rm = UTL_RESOURCE_MANAGER::instance();

	// TODO put this back in when removing WDSPDIG board support, see below
	// int digHwType[REDDRAGON_DIG_TYPES];

	// Whether a tuning word table has been built for this digitizer
	bool tableBuilt[REDDRAGON_DIG_TYPES] = { false, false };

	// TODO put this back in when removing WDSPDIG board support.
	// We would prefer using the hwType vs. the name, see below
	// for(unsigned int dig = 0; dig < REDDRAGON_DIG_TYPES; dig++) 
	// {
	// 	digHwType[dig] = rm->GetHardwareType(digNames[dig].c_str());
	// }

	// There are 8 resources total: 1-4 for odd brick, 5-8 for even brick
	// Loop through each one, looking for digitizers.  When we find the first
	// instance of a given digitizer type, create the tuning word table.
	for (unsigned int res = 0; res < REDDRAGON_DIG_CHANNELS; res++)
	{
		// Get the resource from the connectiom map.  Don't care about coax.
		bool user_coax;
		int resource = UTL_RF_CONNECTION_MAP::get().GetRDDIGConnectionResource(res, user_coax );
		
		if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "REDDRAGON_DATA::BuildSweptDigitizerTables res=%d resource=%d", res, resource);

		// No resource, keep going...
		if (resource == -1) continue;

		// From the resource, get the hardware type.
		int hwType = rm->GetHardwareType(resource);

		// TODO when WDSP board goes obsolete remove this and fix the compare below.
		// This causes WDSPDIG to be treated as WDSP.  We couldn't do this with hardware type num,
		// since it is dynamically assigned, so we're stuck with strings.
		std::string hwTypeName = rm->GetHardwareTypeName(hwType);
		if (hwTypeName.compare("WDSPDIG") == 0) hwTypeName = "WDSP";

		// Loop through all the possible (known) types of digitizers
		for(unsigned int digTypeIndex = 0; digTypeIndex < REDDRAGON_DIG_TYPES; digTypeIndex++)
		{
			// If we find one we recognize and we haven't created the table already, create it
			if ((hwTypeName.compare(digNames[digTypeIndex]) == 0) && !tableBuilt[digTypeIndex])
   	        // TODO change the string compare above to the integer compare when WDSPDIG is obsolete, 
			// since integer compare is preferable to string compare.  Can't do it now since we don't know the hwtype number.
            // if ((hwType == digHwType[digTypeIndex]) && !tableBuilt[digTypeIndex])
			{
				if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "REDDRAGON_DATA::BuildSweptDigitizerTables found digTypeIndex=%d hwType=%d hwTypeName=%s", digTypeIndex, hwType, hwTypeName.c_str());

				// Create a dynamic pin for this resource.  We will use this for the property call to get the tuning word.
                // UTL_AllocateDynamicPin() wants a vector of resources.  Not sure why the -1 is needed first, but 
				// all the other usage examples have it and it doesn't work without it
    std::vector<int> resources;
				resources.push_back(-1); 
				resources.push_back(resource);
    PinM pin = UTL_AllocateDynamicPin("TEMP", resources);

				// Create the tuning word table for this digitizer
				for (unsigned short freqIndex = 0; freqIndex < REDDRAGON_SWEPT_MEASURE_SWEEP_FREQUENCIES; freqIndex++)
				{
					// Compute the sweep frequency
					double frequency = freqIndex * REDDRAGON_SWEPT_MEASURE_DDC_FREQUENCY_INTERVAL;
        unsigned64 tuningWord(0);
          unsigned dummyAvgs(0);
          std::vector<double> dummyFirFilters;

					// Call the DSP property, which takes the frequency and fills in the tuning word
          REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, pin, UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_GET_FTW_TASK, tuningWord, frequency, dummyAvgs, dummyFirFilters));

					// Fill in the tuning word table entry
					REDDRAGONSweptMeasureReadData->ddcTuningWordTable[digTypeIndex][freqIndex] = tuningWord;

					if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "REDDRAGON_DATA::CreateSweptMeasureTuningWords DigTypeIndex: %1d, FreqIndex: %3d, Freq: %0.1f MHz, TuningWord: %lld", digTypeIndex, freqIndex, frequency/1e6, tuningWord);
	}

    // Delete the dynamic pin
    UTL_DeallocDynamicPin(pin);

				tableBuilt[digTypeIndex] = true;
			}
		}
	}
	if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Leaving REDDRAGON_DATA::BuildSweptDigitizerTables");


}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_DATA::GetVectorMeasureCommonData()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_DATA::GetVectorMeasureCommonData(REDDRAGON_MEASURE_DATA &data, FloatS1D frequencies, double band)
{
    // look for bandwidth index and save it
  static double bands[REDDRAGON_RESOLUTION_BANDWIDTHS] = { 0.0, 100.0, 300.0, 1000.0, 3000.0, 10000.0, 30000.0, 100000.0 };
  unsigned short index;
  for (index = 0 ; index < REDDRAGON_RESOLUTION_BANDWIDTHS ; ++index)
    if (band <= bands[index])
      break;
  if (index == REDDRAGON_RESOLUTION_BANDWIDTHS)
    --index;
    
    int res_bw_index = ((index >= 0) && (index < REDDRAGON_RESOLUTION_BANDWIDTHS)) ? index : (REDDRAGON_RESOLUTION_BANDWIDTHS - 1);
    
    
    const FCParams* fcP = getDigParams().ParamsToDetermineFC;
    
    //determine what filter combo to use based on centerFreq, pass in FCParams obj (which varies for WDSP vs DigHB) 
    int filterCombo;
    if(frequencies.AnyLess(REDDRAGON_BOUNDARY_VECTOR_FREQ))
        filterCombo = REDDRAGON_SUPPORT::GetFilterComboFromParams(REDDRAGON_BOUNDARY_VECTOR_FREQ-1e6, fcP, true);
    else
        filterCombo = REDDRAGON_SUPPORT::GetFilterComboFromParams(REDDRAGON_BOUNDARY_VECTOR_FREQ+1e6, fcP, true);         

    // digitizer data per filter combination and resolution bandwidth
    int filt_index = 1;
    switch (filterCombo) {
        case 1:  filt_index = 0; break;
        case 8:  filt_index = 1; break;
        case 9:  filt_index = 1; break;
        case 17: filt_index = 0; break;
        default: filt_index = 1; break;
    }
 
   FCDigSettings digSettings = getDigParams().vectorCommonSetting[filt_index][res_bw_index];
   
   //Populate the FC-related params into data
   PopulateMeasureDataFromFC(data, digSettings.FilterComboNumber);
   
    data.Dig_ConverterRate = digSettings.ConverterRate;
    data.Dig_DecRatio = digSettings.DecimationRatio;
    data.sample_rate = digSettings.ConverterRate / digSettings.DecimationRatio;
    data.if_frequency = digSettings.LOOffset;
    data.samples = digSettings.Samples;
    data.Dig_DDC = digSettings.ddcOn;
    
    REDDRAGON::IFFilterCombo selectedCombo = REDDRAGON::filterCombos[digSettings.FilterComboNumber - 1];
    data.Dig_FilterType = selectedCombo.dspFilterType;
    data.Dig_FilterFrequency = selectedCombo.dspFilterFrequency;

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_DATA::GetSweptMeasureCommonData()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_DATA::GetSweptMeasureCommonData(REDDRAGON_MEASURE_DATA &data)
{
  
  
    FCDigSettings digSettings = getDigParams().sweptCommonSetting;
  
    //Populate the FC-related params into data
    PopulateMeasureDataFromFC(data, digSettings.FilterComboNumber);
  
    data.Dig_ConverterRate = digSettings.ConverterRate;
    data.Dig_DecRatio = digSettings.DecimationRatio;
    data.sample_rate = digSettings.ConverterRate / digSettings.DecimationRatio;
    data.if_frequency = digSettings.LOOffset;
    data.samples = digSettings.Samples;
    data.Dig_DDC = digSettings.ddcOn;

    //Need this or use bypass from Filter Combo? Leaving as was previously coded for swept:
    //(when using Filter Combo #9, DSP filter there is BYPASS, but swept had this LOW_PASS 900e6 in previous infrastructure- needed?)
    if (REDDRAGONHW->IsDigWDSP())
    {
        data.Dig_FilterType = DSP_FILTER_LOW_PASS;
        data.Dig_FilterFrequency = 900e6;
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_DATA::GetNoiseMeasureCommonData()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_DATA::GetNoiseMeasureCommonData(REDDRAGON_MEASURE_DATA &data, RF_NOISE_BW NoiseMode) 
{
    FCDigSettings digSettings = getDigParams().noiseCommonSetting[NoiseMode];
  
    //Populate the FC-related params into data
    PopulateMeasureDataFromFC(data, digSettings.FilterComboNumber);
   
    data.Dig_ConverterRate = digSettings.ConverterRate;
    data.Dig_DecRatio = digSettings.DecimationRatio;
    data.sample_rate = digSettings.ConverterRate / digSettings.DecimationRatio;
    data.if_frequency = digSettings.LOOffset;
    data.samples = digSettings.Samples;
    data.Dig_DDC = digSettings.ddcOn;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_DATA::GetSweptMeasureStepData()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
REDDRAGON_SWEPT_MEASURE_STEP_SETTING REDDRAGON_DATA::GetSweptMeasureStepData(unsigned short index)
{
 
  //build table once if not already built
  if (!REDDRAGONSweptMeasureReadData->sweptTablesBuilt)
    BuildSweptMeasureTables();

  // TODO eventually replace this with something per-pin.
  int digTypeIndex = getDigParams().digTypeIndex;
 
  REDDRAGON_SWEPT_MEASURE_STEP_SETTING stepData;
  stepData.swgTuningWord = REDDRAGONSweptMeasureReadData->swgTuningWordTable[index];
  stepData.ddcTuningWord = REDDRAGONSweptMeasureReadData->ddcTuningWordTable[digTypeIndex][index];
  stepData.swgDigitalGain = REDDRAGONSweptMeasureReadData->swgDigitalGain[index];

  // return swept measure setting
  return stepData;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_DATA::BuildSweptMeasureTables()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_DATA::BuildSweptMeasureTables ()
{
	if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Entering REDDRAGON_DATA::BuildSweptMeasureTables");

    double maxFreq = 95e6;
    double swgStep = 250e3;
    double numSteps = maxFreq / swgStep + 1; //if it was 0 to 1MHz in 250KHz steps, it would be 1MHz / 250KHz = 4 + 1 = 5 (0, 250, 500, 750, 1000)
//
    for (int i = 0; i < numSteps; i ++)
    {
        double curStepFreq = swgStep * i;
        
        //calculate TW for SWG //////////////////
        
        double SWGconverterRate = 209.7152e6;
        
        unsigned64 tuningWord;
        double R;
        R = fmod(fabs(curStepFreq),SWGconverterRate);
        
        tuningWord = (uint64_t)((R/SWGconverterRate) * pow(2.0,48.0));
        if(curStepFreq < 0.0)
            tuningWord = (uint64_t)pow(2.0,48.0) - tuningWord;
         
         REDDRAGONSweptMeasureReadData->swgTuningWordTable[i] = tuningWord;
       
       
        //calculate TW for DDC /////////////////
                
        // //Step 1: Calculate Alias of Higher Freq Tone
        // double IFfreq = 204.9e6;
        // double sample_rate = 204.8e6;
        
        // double higherToneIF = IFfreq - curStepFreq;
        
        // double Nyquist = sample_rate/2.0;
        // double aliasfreq;
        // int NyquistBand = ((int)(fabs(higherToneIF)/Nyquist));
        // if((NyquistBand % 2) == 0)
        //    aliasfreq = fabs(higherToneIF)-(((double)NyquistBand)*Nyquist);
        // else
        //    aliasfreq = ( ((double)NyquistBand +1)*Nyquist)-fabs(higherToneIF);
        // aliasfreq += 5e6;
        
        // //Step 2: Use Alias Freq compute tuning word to DDC
        
        // R = fmod(fabs(aliasfreq),sample_rate);
        // tuningWord = (uint64_t)((R/sample_rate) * pow(2.0,48.0));
        // if(aliasfreq < 0.0)
        //  tuningWord = (uint64_t)pow(2.0,48.0) - tuningWord;
        // //return (tuningWord);
        // REDDRAGONSweptMeasureReadData->ddcTuningWordTable[i] = tuningWord;
        
        
        //calculate Digital Gain for SWG
        
        double maxScale =sin((M_PI*maxFreq)/SWGconverterRate)/((M_PI*maxFreq)/SWGconverterRate);
        double x = (M_PI*curStepFreq)/SWGconverterRate;
        double toneScale = 1.0;
        if(x>0) toneScale = x/sin(x);
        double digitalGain = maxScale *toneScale;
        //accounting for extra filter rolloff response of swg using expontential curve fit
        // calculated from spec analyzer measurements of swg I channel
        double linearFitConstant = 2.5;
        double exponentialFitConstant = -0.05;
        double bestFitCorrection = 1.0/(linearFitConstant*pow(curStepFreq, exponentialFitConstant));
        
        if(curStepFreq > 0 && curStepFreq < maxFreq){
            if(bestFitCorrection < 1)
                digitalGain*=bestFitCorrection;
        }
        
        //extra attenuation added because ddc image tones will be in band
        //for these freq steps and can cause clipping depending on range
        if(curStepFreq >0 && curStepFreq < 750e3) 
            digitalGain *= 0.6;
        else if(curStepFreq >0 && curStepFreq < 1e6) 
            digitalGain *= 0.707;
         
        if(curStepFreq == 0) 
            digitalGain *= 0.4;
        
        REDDRAGONSweptMeasureReadData->swgDigitalGain[i] = digitalGain;
        
        if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Frequency (%.3f): Digital Gain: %f", curStepFreq, digitalGain);
    }

	BuildSweptDigitizerTables();
    
    REDDRAGONSweptMeasureReadData->sweptTablesBuilt = true;

	if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Leaving REDDRAGON_DATA::BuildSweptMeasureTables");

}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_DATA::BuildSweptMeasureFrequencyPlan()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
unsigned long REDDRAGON_DATA::BuildSweptMeasureFrequencyPlan(const PinML pin, const UTL::RF_RCV_PATH path, const UTL::FloatM level, double startFreq, double stopFreq, double freqStep, DoubleSet& measureFreqSet, const RFSweptFreqGridModeS GridMode)
{
    return BuildSweptMeasureFrequencyPlan(pin, UTL_VOID, path, RF_RCV_PATH_UNKNOWN, level, UTL_VOID, startFreq, stopFreq, freqStep, measureFreqSet, GridMode);
}

unsigned long REDDRAGON_DATA::BuildSweptMeasureFrequencyPlan(const PinML pin1, const PinML pin2, const UTL::RF_RCV_PATH path1, const UTL::RF_RCV_PATH path2, 
    const UTL::FloatM level1, const UTL::FloatM level2, double startFreq, double stopFreq, double freqStep, DoubleSet& measureFreqSet, const RFSweptFreqGridModeS GridMode)
{
  if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "REDDRAGON_DATA::BuildSweptMeasureFrequencyPlan StartFreq: %0.1f MHz, StopFreq: %0.1f MHz, FreqStep: %0.1f MHz", startFreq/1e6, stopFreq/1e6, freqStep/1e6);
  // Build the list of measure frequencies
    
    //save the user's number of requested freqs so the read api can size arrays appropriately
    unsigned int userFreqs = 1 + (unsigned)((stopFreq - startFreq)/freqStep);
    REDDRAGONSweptNumRequestedFreqs->SetCache(userFreqs);
    
    //if paths don't come in void or unknown, we are in cal and want to skip calfactor check
    bool dcv = !(path1 == RF_RCV_PATH_UNKNOWN && path2 == RF_RCV_PATH_UNKNOWN);
    double maxFreq = REDDRAGONHW->GetMaxGenFrequency();
    maxFreq = maxFreq > 6e9 ? 8.5e9 : 6e9;
    
    if(dcv && stopFreq > maxFreq)
        stopFreq = maxFreq;
	
    double userStart = startFreq;
    double userStep = freqStep;
    
    if(GridMode == RF_SWEPT_DEFAULT_FREQ_GRID)
    {    
        //change the user's requested sweep params to match the default grid
        SnapToFrequencyGrid(startFreq, stopFreq, freqStep);
        if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Frequency grid snapped to: %f start, %f stop, %f step\n", startFreq, stopFreq, freqStep);
    }

    //REDDRAGON_SWEPT_MEASURE_COMMON_SETTING commonData(REDDRAGON_DATA::GetSweptMeasureCommonData());
    unsigned long DDCstep(SWEPT_FREQ_STEP_SIZE);

    double firstFreq = startFreq;
    double lastFreq = stopFreq;
    
    // if we're using DDC index with problematic ringing, we save number of ringing loops so we can calculate digitizer loops
    REDDRAGONSweptMeasureReadData->numRingingLoops = 0; 

  unsigned long frequencies = 1 + (unsigned)((lastFreq - firstFreq)/freqStep);
  if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "First Freq: %0.3f MHz, Last Freq: %0.3f MHz, Total frequencies: %d\n", firstFreq/1e6, lastFreq/1e6, frequencies);

  FloatS1D measureFreqs(frequencies, 0.0);

    #define MAX_CENTER_FREQS 44 // (8.5 - .5) / 190MHz = about 44.7
    #define HALF_BAND DEFAULT_FREQ_GRID/2
    int maxStepNum = (HALF_BAND/DDCstep);

  measureFreqSet.clear();

  REDDRAGONSweptMeasureReadData->m_numCenterFreqs = 0;

    for (int idx(0); idx < MAX_CENTER_FREQS; ++idx) 
    {
    REDDRAGONSweptMeasureReadData->m_bandStepCounts[idx] = 0;
    REDDRAGONSweptMeasureReadData->m_centerFreqs[idx] = 0.0;
  }

    if (freqStep < DDCstep)
    {  
        //if requested bandwidth is less than DDC step, we only loop the necessary offsets
        if (lastFreq - firstFreq < DDCstep)
        {
            REDDRAGONSweptMeasureReadData->numSweepsRequired = (lastFreq - firstFreq) / freqStep + 1;
        
        }
        else //otherwise we loop all center freq offsets necessary
            REDDRAGONSweptMeasureReadData->numSweepsRequired = DDCstep / freqStep;
        
        for (int idx(0); idx < REDDRAGONSweptMeasureReadData->numSweepsRequired; idx++)
            REDDRAGONSweptMeasureReadData->FreqOffsets[idx] = freqStep * idx;
    }
    else
    {
        // FloatS1D sweepFreqOffsets (1, 0.0); // no offset needed, only 1 sweep through    
        REDDRAGONSweptMeasureReadData->numSweepsRequired = 1;   
        REDDRAGONSweptMeasureReadData->FreqOffsets[0] = 0;   
    }
    
  //Build the freq plan
  FloatS freq = firstFreq;
    //map for fast retrieval of each freq's index in the measureFreqs
    std::map<double, int> indices;

    if(GridMode == RF_SWEPT_DEFAULT_FREQ_GRID)
    {
        double p_measuredFreqs[frequencies];
        
        for (int i = 0; i < (int)frequencies; ++i)
            p_measuredFreqs[i] = firstFreq + freqStep*i;
        
        int numGridFreqs = 0;
        
        if (REDDRAGONDebugActive) 
                    REDDRAGON_DEBUG(RF_DEBUG_INFO, "\nStripping default grid to freqs only needed for interpolation:\n");
        
        //do the actual interpolation for each user requested freq
        for(int i = 0; i < (int)userFreqs; ++i)
        {
            double x = userStart + userStep * i; //requested freq is known x
            
            //index of the first point to interpolate from
            int xIndex;
            
            //if requested and measured stopFreq are the same, just use the last two points
            if(x == *(p_measuredFreqs+frequencies-1))
                xIndex = frequencies - 2;
            else
                //find nearest default grid step to requested freq (x - fmod(x - measuredFreqs[0], DEFAULT_FREQ_STEP)),
                //then subtract first measuredFreq and divide by default step to convert from grid freq to grid freq's index 
                xIndex = ((x - fmod(x - *p_measuredFreqs, DEFAULT_FREQ_STEP)) - *p_measuredFreqs)/DEFAULT_FREQ_STEP; 
            
            double x0 = *(p_measuredFreqs + xIndex);   //x0 = freq of first measured point
            double x1 = *(p_measuredFreqs + xIndex + 1); //x1 = freq of second measured point
            
            //if the right side point is already in the set, we already have the interpolation points for this user freq, continue
            if(measureFreqSet.find(x1) != measureFreqSet.end())
                continue;
            
            //only add the left side point if it wasn't previously added and if it's not equal to the right side point
            if(x1 != x && measureFreqSet.find(x0) == measureFreqSet.end())
            {
                measureFreqs[numGridFreqs] = x0;
                measureFreqSet.insert(x0);
                indices[x0] = numGridFreqs;
                numGridFreqs++;
                if (REDDRAGONDebugActive) 
                    REDDRAGON_DEBUG(RF_DEBUG_INFO, "Adding left side interpolation freq: %f, x: %f\n", x0, x);
            }
            
            //if the left interpolation freq is the same as the user one, we may not need the right side one, skip for this user freq
            if(x0 != x)
            {
                measureFreqs[numGridFreqs] = x1;
                measureFreqSet.insert(x1);
                indices[x1] = numGridFreqs;
                numGridFreqs++;
                if (REDDRAGONDebugActive) 
                    REDDRAGON_DEBUG(RF_DEBUG_INFO, "Adding right side interpolation freq: %f, x: %f\n", x1, x);
            } 
            
            
         }
         
         measureFreqs.Resize(numGridFreqs);
         frequencies =  numGridFreqs;  
    
    }
    else
    {
  // create the freq measure list
    for (unsigned long idx(0); idx < frequencies; ++idx) 
    {
    //Store the frequency in the frequency set and in the FloatS1D
    measureFreqs[idx] = freq;
    measureFreqSet.insert((double)freq);
        indices[freq] = idx;
    freq += freqStep;
  }
    }
    
    
  
  

    //get pointer ref to S1D, much faster to index
    double* freqlist = RFS::MATH::S1DRef(measureFreqs);
    
    // Create the center frequency and step index lists, accounting for dual side band measures
  int stepNumber = 0;
  int bandIndex = 0;
    double centerFreq;
    
    double sweepOffset;
    REDDRAGONSweptMeasureReadData->numTriggerSkips = 0;
    
    //if user specifies starting freq that is not multiple of 250KHz SWG steps, use this to compensate
    unsigned int startFreqOffsetFromSWG = fmod(startFreq, DDCstep);
    
    //initialize first center freq
    //if over 190e6 required band, we need two CFs or more, set it to half the AWG band
    //if sweep is too small, don't try to use dual measurements, any CF that hits all the values will do, use half the AWG band
    //if sweep is < 190e6Mhz and >= 0.5MHz, pick the nearest 250KHz grid step to the right and add offset
    if (stopFreq - startFreq <= DEFAULT_FREQ_GRID && stopFreq - startFreq >= 0.5e6)
    {
        centerFreq = startFreq + (stopFreq - startFreq) / 2;
        
        //if (stop - start)/2 for center freq does not align with freq steps, set it to the freq step on the right
        double modCF = fmod(centerFreq, DDCstep);
        if (modCF != 0)
            centerFreq += (DDCstep - modCF);
        
        centerFreq += startFreqOffsetFromSWG;
    }
    //only for user grid, if half band goes over our generator limit, just set the first freq to center
    else if (freqlist[0] + HALF_BAND > maxFreq && GridMode == RF_SWEPT_USER_FREQ_GRID)   
        centerFreq = freqlist[0];
    else
        centerFreq = startFreq + HALF_BAND;
    
  REDDRAGONSweptMeasureReadData->m_centerFreqs[bandIndex] = centerFreq;  // add this center freq to the list
  //if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Added Center Freq %0.1f MHz\n", centerFreq/1e6);

  int stepIndex = 0;
  std::set<double>::iterator measure_freq_it;
    for (unsigned long idx(0); idx < frequencies; ++idx) 
    {
        freq = freqlist[idx];
        measure_freq_it = measureFreqSet.find(freq);
        
        if (measure_freq_it != measureFreqSet.end()) 
        {
            sweepOffset = ((unsigned long)freq - startFreqOffsetFromSWG) % DDCstep;
            //frequencies that require a center freq offset are not listed, they're part of the sweep loop in StartSwept1Port and ReadSwept1Port
            if (sweepOffset != 0)
            {
                measureFreqSet.erase(measure_freq_it);
                
                double closestFreq = freq - sweepOffset;
                
                //copy frequency info values from non offset case (same bandIndex and stepIndex), then update sweepNum to the right value
                REDDRAGONSweptMeasureReadData->frequencyInfo[freq] = REDDRAGONSweptMeasureReadData->frequencyInfo[closestFreq];
                
                //when sweeping all the offsets, what number is this freq?
                int sweepNumber = sweepOffset / freqStep;
                
                //change sweepNum to the right value (3rd item of the frequencyInfo tuple)
                std::get<2>(REDDRAGONSweptMeasureReadData->frequencyInfo[freq]) = sweepNumber;

                continue;
            }
            
            // go to the next center freq if freq beyond the available center frequency range
            if(freq > (centerFreq + HALF_BAND) && freq <= maxFreq)
            {
                double adjacentStep = freqStep <= DDCstep ? DDCstep : freqStep;
                //if this freq is greater than our max step freq for the previous center freq, the edge freq wont overlap on the next sweep,
                //just set it to the freq itself, otherwise set it to a half band plus a step from the last center freq. If we're in user grid,
                //and the step size is larger than a half band, just set the next freq as the center.
                double nextSweepStart = (freqStep > HALF_BAND)
                     && GridMode == RF_SWEPT_USER_FREQ_GRID ? (double)freq : centerFreq + HALF_BAND + adjacentStep;
                double lastSweepBandwidth = stopFreq - nextSweepStart;
                
                //if bandwidth left is < 190MHz after the last center freq, just find the middle point of remaining bandwidth
                if (lastSweepBandwidth < DEFAULT_FREQ_GRID && lastSweepBandwidth >= 0.5e6)
                {               
                    centerFreq = nextSweepStart + lastSweepBandwidth/2; 
                    
                    //if (stop - start)/2 for center freq does not align with freq steps, set it to the freq step on the right
                    double modCF = fmod(centerFreq, DDCstep);
                    if (modCF != 0)
                        centerFreq += (DDCstep - modCF);    
                    
                    centerFreq += startFreqOffsetFromSWG;
                    
                }              
                else while (freq > (centerFreq + HALF_BAND))
                { //loop until you find the next center freq (when steps are > 190MHz this will loop more than once) 
                    if((freqStep > HALF_BAND)
                         && GridMode == RF_SWEPT_USER_FREQ_GRID)
                    {
                        if(freq + HALF_BAND > maxFreq)
                            centerFreq = freq;
                        else 
                            centerFreq = (double)freq + HALF_BAND;
                        
                        break;
                    }
                    //corner case for the last default grid center freq (just incrementing the center freq
                    //by 190 + step multiple will select the wrong center freq in some cases)
                    else if(freq >= maxFreq-100e6 && GridMode == RF_SWEPT_DEFAULT_FREQ_GRID)
                    {
                        if(maxFreq == 8.5e9)
                            centerFreq = 8.45e9;
                        else if (maxFreq == 6e9)
                            centerFreq = 5.9325e9;
                    }
                    else 
                        centerFreq += (HALF_BAND * 2) + adjacentStep;
                 }
                
            ++bandIndex;
            stepIndex = 0;
            REDDRAGONSweptMeasureReadData->m_centerFreqs[bandIndex] = centerFreq;  // add this center freq to the list
            //if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Added Center Freq %0.1f MHz for measure freq %0.1f\n", centerFreq/1e6, (double)freq/1e6);
            
        }
        
        //if freq is outside the half band range from the enter freq, an invalid center freq was set, report internal error
        if(!dcv && (freq > centerFreq + HALF_BAND || freq < centerFreq - HALF_BAND))
        {
            UTL_ReportError(UTL_ERR_INTERNAL, "Measure freq outside max range of center frequency, center frequency not properly selected. Build freq plan needs to be fixed, report this issue to software engineering.",
            UTL_VOID, NO_SITES, "Measure Freq:", FloatS(freq), "Center Freq:", FloatS(centerFreq));
        }

      //calculate the index
      double freqOffset = fabs(centerFreq - freq);
            if (freq == centerFreq) 
            {
        stepNumber = 0;
        // eventually we might not need this, but save the freq Step number in this band for the center freq
        REDDRAGONSweptMeasureReadData->m_centerFreqStep[bandIndex] = stepIndex;
      }
            else 
                stepNumber = (freqOffset/DDCstep);
            

      //Store the stepNumber for this band
      REDDRAGONSweptMeasureReadData->m_bandStepData[bandIndex][REDDRAGONSweptMeasureReadData->m_bandStepCounts[bandIndex]] = stepNumber;

            //if we're looping multiple times with center freq offsets (freqStep < 250KHz), then mark triggers which would be useless since
            //they would measure beyond the user freqStop (each freq we avoid is 2 triggers skipped, 1 for incident and 1 for reflect)
            for (int cfSweep = 1; cfSweep < REDDRAGONSweptMeasureReadData->numSweepsRequired; cfSweep++)
            {
                if ((idx + cfSweep) * 2 >= frequencies * 2)
                {
                    REDDRAGONSweptMeasureReadData->numTriggerSkips += 2;
                }
            }
            
            //store freq being measured associated with that step
            REDDRAGONSweptMeasureReadData->m_freqIndex[bandIndex][REDDRAGONSweptMeasureReadData->m_bandStepCounts[bandIndex]].first = idx; 
            
      // Check for a dual side band freq in the measure list
      // we won't allow a dual band measurement for the lowest freq in a band (maxStepNum)
            double possibleDualFreq = centerFreq + freqOffset;
            
            measure_freq_it = measureFreqSet.find(possibleDualFreq);
            
            if ((stepNumber > 0) && (stepNumber <= maxStepNum) && (freq < centerFreq) && (measure_freq_it != measureFreqSet.end()))
            {
        //this freq has a dual side band freq in the list
                REDDRAGONSweptMeasureReadData->m_bandPosition[bandIndex][REDDRAGONSweptMeasureReadData->m_bandStepCounts[bandIndex]] = SWEPT_BAND_DUAL;

                //remove the dual sideband freq from the list of freqs to measure (since it will be the second tone of (centerFreq - freqOffset) measurement
        measureFreqSet.erase(measure_freq_it);
                
                //also get the index of the dual sideband freq to use when reading back data
                REDDRAGONSweptMeasureReadData->m_freqIndex[bandIndex][REDDRAGONSweptMeasureReadData->m_bandStepCounts[bandIndex]].second = indices[possibleDualFreq];
                
                //keep track of indeces to measure a specific RF frequency in this plan (used to quickly get calfactors for a specific frequency)
                REDDRAGONSweptMeasureReadData->frequencyInfo[possibleDualFreq] = std::tuple<int, int, int>{bandIndex, REDDRAGONSweptMeasureReadData->m_bandStepCounts[bandIndex], 0};
 
               if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO,"Freq %0.3f / %0.3f MHz: cf band %0.3f MHz: Step Number(%d:%d): %d (Dual)\n", (double)freq/1e6, (centerFreq + freqOffset)/1e6, centerFreq/1e6, bandIndex, stepIndex, stepNumber);
                
            }
            else 
            {   
                //zero out dual index in case the value persists from a previous sweep
                REDDRAGONSweptMeasureReadData->m_freqIndex[bandIndex][REDDRAGONSweptMeasureReadData->m_bandStepCounts[bandIndex]].second = 0;
                 
                if (freq <= centerFreq)
                    REDDRAGONSweptMeasureReadData->m_bandPosition[bandIndex][REDDRAGONSweptMeasureReadData->m_bandStepCounts[bandIndex]] = SWEPT_BAND_LEFT;
                else
                    REDDRAGONSweptMeasureReadData->m_bandPosition[bandIndex][REDDRAGONSweptMeasureReadData->m_bandStepCounts[bandIndex]] = SWEPT_BAND_RIGHT;
                
                if (REDDRAGONDebugActive) 
                {
                    std::string sideStr = stepNumber == 0? "Center" : REDDRAGONSweptMeasureReadData->m_bandPosition[bandIndex][REDDRAGONSweptMeasureReadData->m_bandStepCounts[bandIndex]] == SWEPT_BAND_LEFT? "Left" : "Right";
                    REDDRAGON_DEBUG(RF_DEBUG_INFO,"Freq %0.3f MHz: cf band %0.3f MHz: Step Number(%d:%d): %d (%s)\n", (double)freq/1e6, centerFreq/1e6, bandIndex, stepIndex, stepNumber, sideStr.c_str());
                }
            }
            //special band (68.25MHz) has ringing issues, need to force multiple reads and UTP average in software to get rid of it
            bool ringingIndex = (REDDRAGONSweptMeasureReadData->m_bandStepData[bandIndex][REDDRAGONSweptMeasureReadData->m_bandStepCounts[bandIndex]] == REDDRAGONSweptMeasureReadData->RINGING_INDEX);
            
            //keep track of indeces to measure a specific RF frequency in this plan (used to quickly get calfactors for a specific frequency)
            REDDRAGONSweptMeasureReadData->frequencyInfo[freq] = std::tuple<int, int, int>{bandIndex, REDDRAGONSweptMeasureReadData->m_bandStepCounts[bandIndex], 0};         
            
            ++REDDRAGONSweptMeasureReadData->m_bandStepCounts[bandIndex];
            ++stepIndex;
            
            if (ringingIndex)
            {
                REDDRAGONSweptMeasureReadData->numRingingLoops += (REDDRAGONSweptMeasureReadData->RINGING_LOOPS - 1);
                
                for (int l = 0; l < REDDRAGONSweptMeasureReadData->RINGING_LOOPS - 1; l++)
                {

                    //copy over all calculated values from first Ringing Index run, essentially telling the driver to measure LOOPS times that DDC index to average out ringing issue
                    REDDRAGONSweptMeasureReadData->m_bandStepData[bandIndex][REDDRAGONSweptMeasureReadData->m_bandStepCounts[bandIndex]] = REDDRAGONSweptMeasureReadData->RINGING_INDEX;

                    unsigned long freqIndexMeasured = REDDRAGONSweptMeasureReadData->m_freqIndex[bandIndex][REDDRAGONSweptMeasureReadData->m_bandStepCounts[bandIndex] - 1].first;
                    SWEPT_BAND_POSITION bandPosition = REDDRAGONSweptMeasureReadData->m_bandPosition[bandIndex][REDDRAGONSweptMeasureReadData->m_bandStepCounts[bandIndex] - 1];

                    REDDRAGONSweptMeasureReadData->m_bandPosition[bandIndex][REDDRAGONSweptMeasureReadData->m_bandStepCounts[bandIndex]] = bandPosition;                                            
                    REDDRAGONSweptMeasureReadData->m_freqIndex[bandIndex][REDDRAGONSweptMeasureReadData->m_bandStepCounts[bandIndex]].first = freqIndexMeasured;
                   
                    REDDRAGONSweptMeasureReadData->m_freqIndex[bandIndex][REDDRAGONSweptMeasureReadData->m_bandStepCounts[bandIndex]].second =
                        REDDRAGONSweptMeasureReadData->m_freqIndex[bandIndex][REDDRAGONSweptMeasureReadData->m_bandStepCounts[bandIndex] - 1].second;

                    //if we're looping multiple times with center freq offsets (freqStep < 250KHz), then mark triggers which would be useless since
                    //they would measure beyond the user freqStop (each freq we avoid is 2 triggers skipped, 1 for incident and 1 for reflect)
                    for (int cfSweep = 1; cfSweep < REDDRAGONSweptMeasureReadData->numSweepsRequired; cfSweep++)
                    {
                        if ((freqIndexMeasured + cfSweep) * 2 >= frequencies * 2)
                        {
                            REDDRAGONSweptMeasureReadData->numTriggerSkips += 2;
                        }
                    }
                    
                    if (REDDRAGONDebugActive) 
                    {
                        if (bandPosition == SWEPT_BAND_DUAL)
                        {
                            REDDRAGON_DEBUG(RF_DEBUG_INFO,"Freq %0.3f / %0.3f MHz: cf band %0.3f MHz: Step Number(%d:%d): %d (Dual) (Duplicate)\n", (double)freq/1e6, (centerFreq + freqOffset)/1e6, centerFreq/1e6, bandIndex, stepIndex, stepNumber);
                        }
                        else //LEFT or RIGHT
                        {
                            std::string sideStr = stepNumber == 0? "Center" : REDDRAGONSweptMeasureReadData->m_bandPosition[bandIndex][REDDRAGONSweptMeasureReadData->m_bandStepCounts[bandIndex]] == SWEPT_BAND_LEFT? "Left" : "Right";
                            REDDRAGON_DEBUG(RF_DEBUG_INFO,"Freq %0.3f MHz: cf band %0.3f MHz: Step Number(%d:%d): %d (%s) (Duplicate)\n", (double)freq/1e6, centerFreq/1e6, bandIndex, stepIndex, stepNumber, sideStr.c_str());
                        }
                    }


                    ++REDDRAGONSweptMeasureReadData->m_bandStepCounts[bandIndex];
                    ++stepIndex;
                   
                } //end ringing for loop
            } //end ringingIndex
  
        } //end freq_meas_it
    } //end freq loop
    

  REDDRAGONSweptMeasureReadData->m_numCenterFreqs = bandIndex+1;
    
    //always set the freq list to what is actually measured, not requested
  REDDRAGONSweptFrequencies->m_frequencies = measureFreqs;
    REDDRAGONSweptMeasureReadData->m_frequencies = measureFreqs;        
    REDDRAGONSweptMeasureReadData->m_grid_mode = GridMode;
    
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Number of measure frequencies: %d, freqlist size: %d\n", frequencies, measureFreqs.GetSize());
    
    if (REDDRAGONDebugActive) 
    {
        REDDRAGON_DEBUG(RF_DEBUG_INFO, "Sweeps allocated:\n");

        for(int band = 0; band < REDDRAGONSweptMeasureReadData->m_numCenterFreqs; ++band)   
        {
            for (int sweepNum=0; sweepNum < REDDRAGONSweptMeasureReadData->numSweepsRequired; sweepNum++)
            {
                double sweepOffset = REDDRAGONSweptMeasureReadData->FreqOffsets[sweepNum];
                //int step = REDDRAGONSweptMeasureReadData->m_bandStepCounts[band];
                double center = REDDRAGONSweptMeasureReadData->m_centerFreqs[band] + sweepOffset;
                int index1 = REDDRAGONSweptMeasureReadData->m_freqIndex[band][0].first + sweepNum;
                double st = REDDRAGONSweptMeasureReadData->m_frequencies[index1];
                    
                REDDRAGON_DEBUG(RF_DEBUG_INFO, "%f Start, %f Center, sweep #%d, offset#%d\n", st, center, band, sweepNum);
            }
        }
    }
    
    
    
    //If not in dcv and a user defined freq grid has been requested, check if calfactors exist
    //and error out immediately if not before setting up any measurement
    if(!using_sim && !dcv && GridMode == RF_SWEPT_USER_FREQ_GRID && !getenv("REDDRAGON_DEBUG_SWEPT_RAW"))
        HasSweptCalibration(pin1, pin2, level1, level2);
    
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Center Freq count %d\n", REDDRAGONSweptMeasureReadData->m_numCenterFreqs);
    
    //save read data to REDDRAGON_SUPPORT for use in Cal  
    if(dcv)
    {   
        REDDRAGON::SweptMeasureReadDataStruct myStruct;
        
        myStruct.m_frequencies = REDDRAGONSweptMeasureReadData->m_frequencies;
        myStruct.m_numCenterFreqs = REDDRAGONSweptMeasureReadData->m_numCenterFreqs;   
        
        for (int i = 0; i < REDDRAGONSweptMeasureReadData->m_numCenterFreqs; ++i)
        { 
            myStruct.m_centerFreqs[i] = REDDRAGONSweptMeasureReadData->m_centerFreqs[i];
            myStruct.m_centerFreqStep[i] = REDDRAGONSweptMeasureReadData->m_centerFreqStep[i];
            myStruct.m_bandStepCounts[i] = REDDRAGONSweptMeasureReadData->m_bandStepCounts[i];
            
            for(int j = 0; j < REDDRAGONSweptMeasureReadData->m_bandStepCounts[i]; j++)
            {
                myStruct.m_bandStepData[i][j] = REDDRAGONSweptMeasureReadData->m_bandStepData[i][j];
                myStruct.m_freqIndex[i][j] = REDDRAGONSweptMeasureReadData->m_freqIndex[i][j];
                myStruct.m_bandPosition[i][j] = (int)REDDRAGONSweptMeasureReadData->m_bandPosition[i][j];
            }
        }
        
        myStruct.numSweepsRequired = REDDRAGONSweptMeasureReadData->numSweepsRequired;
        
        for(int i = 0; i < REDDRAGONSweptMeasureReadData->numSweepsRequired; ++i)
            myStruct.FreqOffsets[i] = REDDRAGONSweptMeasureReadData->FreqOffsets[i];
        
        REDDRAGON_SUPPORT::SetSweptMeasureReadData(&myStruct);
    }

  return frequencies;
}

void REDDRAGON_DATA::InterpolateSweptMeasurement(FloatS1D measuredFreqs, FloatS1D measuredResults, const double startFreq, const double stopFreq, const double freqStep, FloatS1D& interpolatedResults)
{
    if(measuredFreqs.GetSize() == 0 || measuredResults.GetSize() == 0)
    {
        UTL_ReportError(UTL_ERR_INTERNAL, "Measured results are empty prior to interpolation.", UTL_VOID, NO_SITES, "Results size:", 
            UnsignedS(measuredResults.GetSize()), "Measured freq list size:", UnsignedS(measuredFreqs.GetSize()));
        return;
    }   
    
    if(startFreq < measuredFreqs[0] || stopFreq > measuredFreqs[measuredFreqs.GetSize()-1])
    {
        UTL_ReportError(UTL_ERR_INTERNAL, "Requested interpolation out of range.", UTL_VOID, NO_SITES, "startfreq:", FloatS(measuredFreqs[0]), "interpolated startfreq:", FloatS(startFreq),
            "stop freq:", FloatS(measuredFreqs[measuredFreqs.GetSize()-1]), "interpolated stopfreq:", FloatS(stopFreq));
        return;
    }
    
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Interpolating from: %f start, %f stop to: %f start, %f stop\n", 
        measuredFreqs[0], measuredFreqs[measuredFreqs.GetSize()-1], startFreq, stopFreq);
    
    int numFreqs = measuredFreqs.GetSize();
    int requestedNumFreqs = 1 + (unsigned)((stopFreq - startFreq)/freqStep);
    
    FloatS1D mag(numFreqs);
    FloatS1D phase(numFreqs);
    
    double* p_measuredResults = RFS::MATH::S1DRef(measuredResults);
    
    //convert measured results to mag and phase
    for(int n = 0; n < numFreqs; ++n)
    {
        double i = p_measuredResults[n * 2];
        double q = p_measuredResults[n * 2 + 1];
        mag[n] = sqrt(i*i + q*q);
        phase[n] = atan2(q, i);
    }
    
    //unwrap phase
    FloatS1D phaseUnwrap(numFreqs);    
    VP.PhaseUnwrapRad(M_PI, phase, 1, phaseUnwrap, 1, numFreqs);
    
    //get pointers to each data structure
    interpolatedResults.Resize(requestedNumFreqs * 2);    
    double* p_interpolatedResults = RFS::MATH::S1DRef(interpolatedResults);
    double* p_mag = RFS::MATH::S1DRef(mag);
    double* p_phase = RFS::MATH::S1DRef(phaseUnwrap);
    double* p_measuredFreqs = RFS::MATH::S1DRef(measuredFreqs);
    
    int xIndex = 0;
    
    //do the actual interpolation for each user requested freq
    for(int i = 0; i < requestedNumFreqs; ++i)
    {
        double x = startFreq + freqStep * i; //requested freq is known x
        /*
        //index of the first point to interpolate from
        int xIndex;
        
        //if requested and measured stopFreq are the same, just use the last two points
        if(x == *(p_measuredFreqs+numFreqs-1))
            xIndex = numFreqs - 2;
        else
            //find nearest default grid step to requested freq (x - fmod(x - measuredFreqs[0], DEFAULT_FREQ_STEP)),
            //then subtract first measuredFreq and divide by default step to convert from grid freq to grid freq's index 
            xIndex = ((x - fmod(x - *p_measuredFreqs, DEFAULT_FREQ_STEP)) - *p_measuredFreqs)/DEFAULT_FREQ_STEP; 
        */
        
        double x0 = *(p_measuredFreqs + xIndex);   //x0 = freq of first measured point
        double x1 = *(p_measuredFreqs + xIndex + 1); //x1 = freq of second measured point
        
        //minimal set of freqs for interpolation is already determined, 
        //just increment the index if the next user freq is outside the current measured points
        while(x0 > x || x1 < x)
        {
            ++xIndex;
            x0 = *(p_measuredFreqs + xIndex);
            x1 = *(p_measuredFreqs + xIndex + 1);
        } 
        
        if (REDDRAGONDebugActive) 
            REDDRAGON_DEBUG(RF_DEBUG_INFO, "\nxIndex: %d, yIndex: %d\n", xIndex, i);
        
        double y0Mag = *(p_mag + xIndex);          //y0 = mag of first measured point
        double y1Mag = *(p_mag + xIndex + 1);        //y1 = mag of second measured point
        double y0Phase = *(p_phase + xIndex);      //y0 = phase of first measured point
        double y1Phase = *(p_phase + xIndex + 1);    //y1 = phase of second measured point
        
        //y = y0 + (x - x0)*((y1 - y0)/(x1 - x0))
        // =  (y0 * (x1 - x) + y1 * (x - x0)) / (x1 - x0)    
        
        double iMag = (y0Mag * (x1 - x) + y1Mag * (x - x0)) / (x1 - x0);  //interpolated magnitude      
        double iPhase = (y0Phase * (x1 - x) + y1Phase * (x - x0)) / (x1 - x0); //interpolated phase
        
        if (REDDRAGONDebugActive) 
        {
            REDDRAGON_DEBUG(RF_DEBUG_INFO, "Mag interpolated point: (%f , %fHz) from measured points: (%f , %fHz) , (%f, %fHz)\n",
                iMag, x, y0Mag, x0, y1Mag, x1);
            REDDRAGON_DEBUG(RF_DEBUG_INFO, "Phase interpolated point: (%f , %fHz) from measured points: (%f , %fHz) , (%f, %fHz)\n",
                MATH.Deg(iPhase), x, MATH.Deg(y0Phase), x0, MATH.Deg(y1Phase), x1);
        }
        
        //convert back to cartesian and store in output
        *(p_interpolatedResults + i * 2) = iMag * cos(iPhase);
        *(p_interpolatedResults + i * 2 + 1) = iMag * sin(iPhase);
    }
         
}

void REDDRAGON_DATA::SnapToFrequencyGrid(double& startFreq, double& stopFreq, double& freqStep)
{
    double defaultMultiple = DEFAULT_FREQ_GRID + DEFAULT_FREQ_STEP;
    
    double userStartFreq = startFreq;
    double userStopFreq = stopFreq;
    
    //set the step to the default 1MHz
    freqStep = DEFAULT_FREQ_STEP;
    
    //shift start freq left to nearest multiple of 190MHz + 600MHz
    startFreq -= fmod(startFreq-600e6, defaultMultiple); 
    
    //If stop freq is higher than last multiple before our freq limit (8.395GHz or 5.86GHz on 6GHz gen systems), just make it the limit.
    double maxFreq = REDDRAGONHW->GetMaxGenFrequency();
    maxFreq = maxFreq > 6e9 ? 8.5e9 : 6e9;
    double lastMultiple = maxFreq > 6e9 ? 8.395e9 : 5.86e9;
    
    if(stopFreq > lastMultiple)
        stopFreq = maxFreq;         
    //else shift stop freq right to nearest multiple of 190MHz + defaultStep + 600MHz.
    else if(fmod(stopFreq-(600e6+DEFAULT_FREQ_GRID), defaultMultiple) != 0)
    {
        stopFreq += defaultMultiple;
        stopFreq -= fmod(stopFreq-(600e6+DEFAULT_FREQ_GRID), defaultMultiple); 
    }
    
    //If the resulting start/stop is only a single sweep, step the start and stop inward evenly on the default grid (if the start and stop
    //are spaced evenly apart, the same center freq will still be used, thus we can reduce the number of steps for the measurement).
    while(stopFreq-startFreq <= DEFAULT_FREQ_GRID && 
        (startFreq+freqStep <= userStartFreq && stopFreq-freqStep >= userStopFreq))
    {
        startFreq += freqStep;
        stopFreq -= freqStep;
    }
}

void REDDRAGON_DATA::HasSweptCalibration(const PinML pin1, const PinML pin2, const FloatM level1, const FloatM level2)
{
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "HasSweptCalibration: RF_SWEPT_USER_FREQ_GRID selected, checking if calfactors exist \n");
    
    static LTXC::RFSystem::OverlayInsertionLossLookup *insertionLookup(LTXC::RFSystem::OverlayInsertionLossLookup::getLookup(REDDRAGON_DRIVER::GetRDDriver()->HWTypeREDDRAGON));
    
    unsigned long sweepOffset;
    double centerFreq;
    double numFreqs = REDDRAGONSweptMeasureReadData->m_frequencies.GetSize();
    // Iterate over center offset sweeps - if freq step is <250KHz, we must run multiple passes with an offset to get the data
    for (int sweepNum=0; sweepNum < REDDRAGONSweptMeasureReadData->numSweepsRequired; sweepNum++)
    {
        sweepOffset = REDDRAGONSweptMeasureReadData->FreqOffsets[sweepNum];
        // loop center freq
        for( int bandIndex = 0; bandIndex < REDDRAGONSweptMeasureReadData->m_numCenterFreqs; ++bandIndex) 
        {
            centerFreq = REDDRAGONSweptMeasureReadData->m_centerFreqs[bandIndex] + sweepOffset;
            
            //loop number of measurements for that center freq
            for (int stepIndex = 0; stepIndex < REDDRAGONSweptMeasureReadData->m_bandStepCounts[bandIndex]; ++stepIndex) 
            {
                for(int dual = 0; dual < 2; ++dual)
                {
                    //index of the rfFreq 
                    int freqIndex; 
                    //index to map each rfFreq to its corresponding center freq. represents how many 250KHz steps each rfFreq is away from the center freq.
                    unsigned int ddcIndex; 

                    if(dual == 0)
                    {
                        freqIndex = REDDRAGONSweptMeasureReadData->m_freqIndex[bandIndex][stepIndex].first + sweepNum;
                    
                        //if right side band, use the right side index
                        if(REDDRAGONSweptMeasureReadData->m_bandPosition[bandIndex][stepIndex] == 1)
                            ddcIndex = REDDRAGONSweptMeasureReadData->m_bandStepData[bandIndex][stepIndex] + 380;
                        else
                            //can't use negative calfactors, so map low side bands from 0-380 (center at 380)
                            ddcIndex = 380 - REDDRAGONSweptMeasureReadData->m_bandStepData[bandIndex][stepIndex];    
                    }
                    else
                    {
                        freqIndex = REDDRAGONSweptMeasureReadData->m_freqIndex[bandIndex][stepIndex].second;
                        //if right side index is 0, this is center freq which is not dual band, skip it
                        if(freqIndex == 0) continue; 
                        freqIndex += sweepNum;
                        //can't use negative calfactors, so map high side bands from 381-760
                        ddcIndex = REDDRAGONSweptMeasureReadData->m_bandStepData[bandIndex][stepIndex] + 380;
                    }
                    
                    //if storeIndex + sweep Offset would try to populate beyond size of result array,
                    //skip it (this happens when freqStep < 250KHz, the sweep loop might set an offset that goes beyond stopFreq
                    if(freqIndex >= numFreqs) continue;
                    
                    //each key can only hold 8 bits, but since our ddcIndex goes up to decimal 760, we need 10 bits to
                    //store the entire key, so shift the most significant 2 bits into the first key, and the least
                    //significant 8 bits into the second key.
                    unsigned short MSBIndex = (ddcIndex >> 8) & 0x3;
                    unsigned short LSBIndex = ddcIndex & 0xFF;
                    
                    utl_IPinML ipins = UTL_GetInternalPinML(pin1);
                    ipins.SetFilter(utl_HWAttr(REDDRAGON_DRIVER::GetRDDriver()->HWTypeREDDRAGON));
                    
                    for(SiteIter site = ActiveSites.Begin(); !site.End(); ++site)
                    {
                        
                        utl_IPinMLIter i_pin = ipins.Begin();
                        double overlay_rf_gain_nominal1 = 0.0, overlay_rf_gain_nominal2 = 0.0;
                        if (insertionLookup)
                        {
                            overlay_rf_gain_nominal1 = insertionLookup->getInsertionLoss(i_pin->GetResource(), centerFreq) * -1;
                        }
                        
                        RF_RCV_PATH path1 = GetMeasurePath(RF_INCIDENT, centerFreq, true, level1[*site] + overlay_rf_gain_nominal1, false, RF_PERFORMANCE_HIGH_LINEARITY);
                        
                        //always need first port calfactors
                        for (; !i_pin.End(); ++i_pin) 
                        {
                            RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
                            
                            if(!REDDRAGONCAL->HasFactors((RFFactorTypeS)REDDRAGON_SWEPT_ONE_PORT_ERROR_TERM, port, (int)path1, MSBIndex, LSBIndex, 0, 0, 0, 0, centerFreq))
                            {
                                StringS msg = (std::to_string(port) + ":" + std::to_string(path1)).c_str();
                                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid use of user cal mode, swept 1 port calfactor missing. Sweep parameters must match cal config entries.", UTL_VOID, NO_SITES, "Port:Path", msg, 
                                    "Center Frequency", FloatS(centerFreq), "RF Frequency", FloatS(centerFreq + (((MSBIndex << 8) | LSBIndex)-380)*250000), __FILE__, __LINE__);  
                                return;
                            }
                        }
                        
                        if(pin2 != UTL_VOID)
                        {
                            utl_IPinML ipins2 = UTL_GetInternalPinML(pin2);
                            ipins2.SetFilter(utl_HWAttr(REDDRAGON_DRIVER::GetRDDriver()->HWTypeREDDRAGON));
                            
                            utl_IPinMLIter i_pin_2nd = ipins2.Begin();
                            if (insertionLookup)
                            {
                                overlay_rf_gain_nominal2 = insertionLookup->getInsertionLoss(i_pin_2nd->GetResource(), centerFreq) * -1;
                            }
                            
                            RF_RCV_PATH path2 = GetMeasurePath(RF_INCIDENT, centerFreq, true, level2[*site] + overlay_rf_gain_nominal2, false, RF_PERFORMANCE_HIGH_LINEARITY);
                            
                            // loop pins
                            for (utl_IPinMLIter i_pin = ipins.Begin() ; !i_pin.End(); i_pin++, i_pin_2nd++)
                            {                           
                                RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
                                RF_PORT paired_port = (RF_PORT)(*i_pin_2nd).GetBoardChannel();
                                
                                //check each set of calfactors individually to provide specific error messaging
                                if(!REDDRAGONCAL->HasFactors((RFFactorTypeS)REDDRAGON_SWEPT_ONE_PORT_ERROR_TERM, paired_port, (int)path2, MSBIndex, LSBIndex, 0, 0, 0, 0, centerFreq))
                                {
                                    StringS msg = (std::to_string(paired_port) + ":" + std::to_string(path2)).c_str();
                                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid use of user cal mode, swept 1 port calfactor missing. Sweep parameters must match cal config entries.", UTL_VOID, NO_SITES, "Port:Path", msg, 
                                        "Center Frequency", FloatS(centerFreq), "RF Frequency", FloatS(centerFreq + (((MSBIndex << 8) | LSBIndex)-380)*250000), __FILE__, __LINE__);  
                                    return;
                                }
                                 
                                if(!REDDRAGONCAL->HasFactors((RFFactorTypeS)REDDRAGON_SWEPT_TWO_PORT_ERROR_TERM, port, paired_port, (int)path1, (int)path2, MSBIndex, LSBIndex, 0, 0, centerFreq))
                                {
                                    StringS msg = (std::to_string(port) + ":" + std::to_string(paired_port) + ":" + std::to_string(path1) + ":" + std::to_string(path2)).c_str();
                                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid use of user cal mode, swept 2 port calfactor missing. Sweep parameters must match cal config entries.", UTL_VOID, NO_SITES, "Port1:Port2:Path1:Path2", msg, 
                                        "Center Frequency", FloatS(centerFreq), "RF Frequency", FloatS(centerFreq + (((MSBIndex << 8) | LSBIndex)-380)*250000), __FILE__, __LINE__);  
                                    return;
                                }
                                
                            }//for ipins
                            
                        }//if pin2 != UTL_VOID  
                          
                    }//for site
                       
                }//for dual band
                
            }//for step index
            
        }//for band index
        
    }//for sweepNum

}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_DATA::CalculateLOData()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
const REDDRAGON_LO_DATA REDDRAGON_DATA::CalculateLOData(RFS::GENERATOR *loGen, double offset, double frequency, bool update_lo_level)
{
    // adjust frequency if applicable and calculate the actual LO frequency offset
    double lo_offset(offset);  
    double gen_frequency(frequency + lo_offset);      
    if (   (gen_frequency < loGen->GetMinFrequency()) 
        || (gen_frequency > loGen->GetMaxFrequency()) 
        || (frequency > REDDRAGON::REDDRAGON_MAX_FREQUENCY_SPEC && lo_offset > 0) 
       )
        lo_offset *= -1.0;
    
    
    REDDRAGON_LO_DATA lo_data;
    lo_data.if_frequency = fabs(offset);
    lo_data.frequency = frequency + lo_offset;
    lo_data.offset = lo_offset;

    if (update_lo_level == true) {
        // Update the lo power level based on GetLOSetup() rules
        bool dummy_lo_mux_gain = false; double dummy_lo_mux_dsa_in = 0.0; double dummy_low_mux_dsa_out = 0.0;
        lo_data.level = REDDRAGON_DATA::GetLOSetup(lo_data.frequency, dummy_lo_mux_gain, dummy_lo_mux_dsa_in, dummy_low_mux_dsa_out);
    }
    else {
        // Do not update the level, use the last programmed cached LO level
        lo_data.level = loGen->Level();
    }
    return lo_data;
}
