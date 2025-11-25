/*************************************************************************\
* (c) Copyright 2002-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

#pragma once

namespace VIS72
{
    const char BOARD_NAME_PMVIx[]       = "PHX_PMVIx";
    const int MAX_SLOTS_PER_IMA_PHX     = 20;    // max # slots per IMA (crate)
                                                 // on a PHX tester Infrastructure
    const int MAX_CHANNELS_PER_BOARD    = 72;    // max # channels board (slot)
    const int MAX_CALSEGMENTS_PER_BOARD = 3;    // max # calsegments board (slot)
    const int MAX_CHANNELS_PER_IMA_PHX  = MAX_CHANNELS_PER_BOARD * MAX_SLOTS_PER_IMA_PHX;
    const int MAX_CHANNELS_PER_IMA      = MAX_CHANNELS_PER_IMA_PHX;

    // based on information send by BillF
    // this is the definition of the CPIN calibration register
    // use to control the relays connecting the instrument to the BP calbus
    const unsigned int CPIN_CALBUS_RELAYS       = 0x20;
    const unsigned int CPIN_CALBUS_RELAYS_HF    = 0x001; // bit 0, BHF_SHF, VIS_CALHF
    const unsigned int CPIN_CALBUS_RELAYS_HF_WE = 0x002;
    const unsigned int CPIN_CALBUS_RELAYS_LF    = 0x004; // bit 2, BLF_SLF, VIS_CALLF
    const unsigned int CPIN_CALBUS_RELAYS_LF_WE = 0x008;
    const unsigned int CPIN_CALBUS_RELAYS_HS    = 0x010; // bit 4, BHS_SHS, VIS_CALHS
    const unsigned int CPIN_CALBUS_RELAYS_HS_WE = 0x020;
    const unsigned int CPIN_CALBUS_RELAYS_LS    = 0x040; // bit 6, BLS_SLS, VIS_CALLS
    const unsigned int CPIN_CALBUS_RELAYS_LS_WE = 0x080;
    const unsigned int CPIN_CALBUS_RELAYS_GS    = 0x100; // bit 8, BHG_SHG, VIS_CALHG
    const unsigned int CPIN_CALBUS_RELAYS_GS_WE = 0x200;
    const unsigned int CPIN_CALBUS_RELAYS_MASK  = CPIN_CALBUS_RELAYS_HF |
                                                  CPIN_CALBUS_RELAYS_LF |
                                                  CPIN_CALBUS_RELAYS_HS |
                                                  CPIN_CALBUS_RELAYS_LS |
                                                  CPIN_CALBUS_RELAYS_GS;

    namespace VI
    {
        const char HARDWARE_TYPENAME_PMVIx[] = "PMVIx";
        const char PHYSICAL_DRIVERNAME_PMVIx[] = "pmvix_vi";
        const char GENERIC_DRIVERNAME[]  = "vi";
        const char IU_NAME[]             = "pmvix";

        //const int    MAX_CHANNELS = 1; // Maximum number of channels this instrument type can occupy within a test head

        enum VIS72_VI_MEASURE_CONF
        {
            VIS72_VI_MEASURE_CONF_DPS_MV_10V    = 0,
            VIS72_VI_MEASURE_CONF_DPS_MV_20V    = 1,
            VIS72_VI_MEASURE_CONF_PVM_MV_6V     = 2,
            VIS72_VI_MEASURE_CONF_PVM_MV_20V    = 3,
            VIS72_VI_MEASURE_CONF_DPS_MI        = 4,
            VIS72_VI_MEASURE_CONF_PCL_MI        = 5,
            VIS72_VI_MEASURE_CONF_INVALID       = 255
        };

        enum QUADRANT_TYPE {
            Q_UNKNOWN,
            Q1,
            Q2,
            Q3,
            Q4
        };
        enum OUTPUT_TYPE {
            OT_UNKNOWN,
            DPS_FORCE,
            DPS_EXTFORCE1,
            DPS_EXTFORCE2,
            PCL_Q2,
            PCL_Q4HI,
            PCL_Q4LO
        };

        //FV Mode
        const double MAX_V_FV2   = 20.0;    // Maximum voltage in FV2 -> 20Volt
        const double MAX_V_FV1   =  6.0;    // Maximum voltage in FV1 ->  6Volt
        const double MAX_V_FV0   =  2.5;    // Maximum voltage in FV0 ->  2.5Volt
        const double MIN_V_FV    = -2.5;    // Minimum voltage in all FV ranges ->  -2.5Volt
        const double MAX_I_FV2   =  0.025;  // Maximum current in FV2 -> 25 mA
        const double MAX_I_FV1   =  0.5;    // Maximum current in FV1 -> 0.5 mA
        const double MAX_I_FV0   =  1.0;    // Maximum current in FV0 -> 1 A
        const double MIN_I_FV2   = -0.025;  // Minimum current in FV2 -> -25 mA
        const double MIN_I_FV    = -0.1;    // Minimum current in all FV ranges -> -100 mA

        const double MAX_I_FV3   =  0.0025;   // Maximum current in FV3 -> 2.5 mA
        const double MAX_I_FV4   =  0.00025;  // Maximum current in FV4 -> 250 uA
        const double MAX_I_FV5   =  0.000025; // Maximum current in FV5 -> 25 uA
        const double MAX_I_FV6   =  0.000005; // Maximum current in FV6 -> 5 uA
        const double MIN_I_FV3   = -MAX_I_FV3;// Minimum current in FV3
        const double MIN_I_FV4   = -MAX_I_FV4;// Minimum current in FV4
        const double MIN_I_FV5   = -MAX_I_FV5;// Minimum current in FV5
        const double MIN_I_FV6   = -MAX_I_FV6;// Minimum current in FV6

        const double MAX_V_FV    = MAX_V_FV2; // Maximum voltage force value for the instrument
//        const double MIN_VFORCE   = MIN_V_FV; // Minimum voltage force value for the instrument
        const double MAX_I_FV     = MAX_I_FV0; // Maximum current value in FV mode for the instrument
//        const double MAX_ICLAMP   = MAX_I_FV0; // Maximum current clamp value for the instrument
//        const double MIN_ICLAMP   = MIN_I_FV; // Minimum current clamp value for the instrument

        //FI Mode
        const double MAX_V_FI1    =  8.0;    // Maximum voltage in FI1 ->  8.0Volt
        const double MIN_V_FI1    =  0.0;    // Maximum voltage in FI1 ->  0.0Volt
        const double MAX_V_FI0    =  2.5;    // Maximum voltage in FI0 ->  2.5Volt
        const double MIN_V_FI0    =  0.0;    // Maximum voltage in FI0 ->  0.0Volt
        const double MAX_V_FI2    =  0.0;    // Maximum voltage in FI2 ->  0.0Volt
        const double MIN_V_FI2    = -2.5;    // Maximum voltage in FI2 ->  -2.5Volt

        const double MAX_I_FI2     = 0.2; // Maximum current in FI2 (Q2)
        const double MIN_I_FI2     = 0.010; // Minimum current in FI2 (Q2)
        const double MAX_I_FI1    = -0.010; // Maximum current in FI1 (Q4lo)
        const double MIN_I_FI1    = -0.2; // Minimum current in FI1 (Q4lo)
        const double MAX_I_FI0    = -0.020; // Maximum current in FI1 (Q4hi)
        const double MIN_I_FI0    = -1.0; // Minimum current in FI1 (Q4hi)

        const double MAX_I_FI     = MAX_I_FI2;
        const double MIN_I_FI     = MIN_I_FI0;
        const double MAX_V_FI     = MAX_V_FI1;    // Maximum voltage in FI1
        const double MIN_V_FI     = MIN_V_FI2;    // Maximum voltage in FI2

        //Minimal clamp values
        const double MIN_ICLAMP_SCR     =  0.1 * MAX_I_FV6;    // Minimum current clamp source all FV ranges
        const double MIN_ICLAMP_SNK     =  0.1 * MIN_I_FV6;    // Minimum current clamp sink all FV ranges
        const double MIN_ICLAMP_DIFF    =  MIN_ICLAMP_SCR - MIN_ICLAMP_SNK; // Minimum difference between clamps

//        const double MAX_IFORCE   = MAX_I_FI; // Maximum current force value for the instrument
//        const double MIN_IFORCE   = MIN_I_FI0; // Minimum current force value for the instrument
//        const double MAX_VCLAMP   = MAX_VFORCE; // Maximum voltage clamp value for the instrument
//        const double MIN_VCLAMP   = MIN_VFORCE; // Minimum voltage clamp value for the instrument
//        const double MAX_IRANGE   = MAX_IFORCE; // Maximum current range value for the instrument
//        const double MIN_IRANGE   = MIN_IFORCE; // Minimum current range value for the instrument

        const double MAX_V_MV  = 20.0;
        const double MAX_V_MV0 = 10.0;
        const double MAX_V_MV1 = MAX_V_MV;
        const double MIN_V_MV = -2.5;

        const double MAX_V_PVMMV0 = 6.0;
        const double MAX_V_PVMMV1 = MAX_V_MV;
        const double MIN_V_PVMMV = -2.5;

        const double MAX_I_MI0 = 5E-6;
        const double MIN_I_MI0 = -5E-6;
        const double MAX_I_MI1 = 25E-6;
        const double MIN_I_MI1 = -25E-6;
        const double MAX_I_MI2 = 250E-6;
        const double MIN_I_MI2 = -250E-6;
        const double MAX_I_MI3 = 2.5E-3;
        const double MIN_I_MI3 = -2.5E-3;
        const double MAX_I_MI4 = 25E-3;
        const double MIN_I_MI4 = -25E-3;
        const double MAX_I_MI5 = 0.5;
        const double MIN_I_MI5 = -0.1;
        const double MAX_I_MI6 = 1.0;
        const double MIN_I_MI6 = -0.1;
        const double MAX_I_MI = MAX_I_MI6;
        const double MIN_I_MI = MIN_I_MI6;

        const double MAX_I_PCLMI0 = 1.0;
        const double MIN_I_PCLMI0 = -1.0;
        const double MAX_I_PCLMI1 = 0.2;
        const double MIN_I_PCLMI1 = -0.2;

        const int    MIN_SAMPLES  = 1;
        const int    MAX_SAMPLES  = 1024;
        
        // power overload calculation time
        const double PWR_OVLD_CALC_TIME = 3.1e-6;

        // event timer constants
        const double EVENT_TIMER_LSB = 20e-9;
        const unsigned int    EVENT_TIMER_MIN_HEX = 0x00000100;
        const unsigned int    EVENT_TIMER_MAX_HEX = 0xFFFFFFFF;
        const double EVENT_TIMER_MIN_VAL = EVENT_TIMER_LSB * EVENT_TIMER_MIN_HEX;   // ~5.12us
        const double EVENT_TIMER_MAX_VAL = EVENT_TIMER_LSB * EVENT_TIMER_MAX_HEX;   // ~85.9s

        // measure delay constants, depending on event timer constants
        const double MIN_MEAS_DELAY = EVENT_TIMER_MIN_VAL;
        const double MAX_MEAS_DELAY = EVENT_TIMER_MAX_VAL; // Maximum delay prior to making a measurement

        const double MEASURE_FILTER_FREQUENCY = 22e3;

        const double DPS_ICLAMP_MULTIPLIER = 1.1; // create some calibration room. increase all values by 10%
        const double DPS_ICLAMP_OVERCALIBRATE = 0.05; // overcalibrate with 5% as an offset

        const int    MEASURE_BUFFER_CLEAR = 0x0;

        /* The generic VI driver initialize this property to 1sec, using another value here
         * will lead to failures in the EUT
         */
        const double MAX_TIMEOUT = 1.00; // Maximum amount of time a measurement can take

        const double MIN_SAMPLE_RATE(1.0/EVENT_TIMER_MAX_VAL);
        const double MAX_SAMPLE_RATE(100000);
        

        const int    MIN_MEASURE_SAMPLES_AVERAGE_COUNT = 1;     //Minimum average count
        const int    MAX_MEASURE_SAMPLES_AVERAGE_COUNT = 32768; //Maximum average count
        const int    DEFAULT_MEASURE_SAMPLES_AVERAGE_COUNT = 1; //Default average count

        const double DEFAULT_CLOAD = 0.0e-9; //0nF

        const unsigned int MIN_WAVEFORM_SIZE = 1;
        const unsigned int MAX_WAVEFORM_SIZE = 65536;
        const unsigned int MIN_WAVEFORM_LOOP_COUNT = 0;
        const unsigned int MAX_WAVEFORM_LOOP_COUNT = 255;

        const unsigned int MAX_GANGED_CHANNELS_DPS = 16;
        const unsigned int MAX_GANGED_CHANNELS_PCL = 4;
//        const unsigned int MAX_NUM_PINS = 72 * 20;
//        const unsigned int MAX_CHANNELS_PER_BOARD = 72;

        const double RSENSE_FV0 =  0.5;
        const double RSENSE_FV1 =  1.0;
        const double RSENSE_FV2 = 20.0;
        const double RSENSE_FV3 = 200.0;
        const double RSENSE_FV4 = 2000.0;
        const double RSENSE_FV5 = 20000.0;
        const double RSENSE_FV6 = 100000.0;

        //Array with Index the bits AD5560_DPS_REG1_I shifted 11 bits
        const double RSENSE[]={RSENSE_FV6, RSENSE_FV5, RSENSE_FV4, RSENSE_FV3, RSENSE_FV2, RSENSE_FV1, RSENSE_FV0};

        enum DIAG_START_MEASUREMENT
        {
            MEASURE_DPS         = 0x1,
            MEASURE_PLC         = 0x2,
            MEASURE_PVM         = 0x4
        };

        static struct {
            int NChans;
            int Mask;
        } VIS72GangInfo[] = {
            { 1, 0x0 },     // 1 channel
            { 2, 0x1 },     // 2 channels
            { 4, 0x3 },     // 3 channels
            { 4, 0x3 },     // 4 channels
            { 8, 0x7 },     // 5 channels
            { 8, 0x7 },     // 6 channels
            { 8, 0x7 },     // 7 channels
            { 8, 0x7 },     // 8 channels
            {16, 0x1f },     // 9 channels
            {16, 0x1f },     // 10 channels
            {16, 0x1f },     // 11 channels
            {16, 0x1f },     // 12 channels
            {16, 0x1f },     // 13 channels
            {16, 0x1f },     // 14 channels
            {16, 0x1f },     // 15 channels
            {16, 0x1f },     // 16 channels
        };

        // constant for determining near NULL values
        //for example used when checking for a divide by 0
        const double NEAR_NULL_ERROR_VALUE              = 1e-12;

        // bit masks for calculations of corresponding values
        const unsigned int BITS_16                      = 0x0000FFFF;
        const unsigned int BITS_18                      = 0x0003FFFF;
        const unsigned int BITS_20                      = 0x000FFFFF;

        const double AD5560_VREF                        = 5.0;      // AD5560 voltage reference
        const double AD5560_VREF_MUL                    = 5.125;    // AD5560 voltage reference multiplier
        const unsigned int AD5560_OFFSET_DAC_CODE       = 0x2891;   // AD5560 fixed offset DAC code
        const double PVM_MV_VREF                        = 5.0;      // PVM voltage reference
        const double PCL_VPROT_VREF                     = 5.25;     // PCL VPROT voltage reference

        const unsigned int DPS_SETTLING_DELAY_DEFAULT   = 0x10A; // 0x104;
        const unsigned int PCL_SETTLING_DELAY_DEFAULT   = 0x0A; // 0x04;
        const unsigned int PVM_SETTLING_DELAY_DEFAULT   = 0x03; // 0x01;

        const unsigned int DPS_MEASURE_CONFIG_DEFAULT   = 0x00; // 0x04;
        const unsigned int PCL_MEASURE_CONFIG_DEFAULT   = 0x00; // 0x04;
        const unsigned int PVM_MEASURE_CONFIG_DEFAULT   = 0x00; // 0x09;
        
        const unsigned int DPS_OS = 0x00;
        const unsigned int PCL_OS = 0x00;

        const unsigned int MEASURE_EVENTS_CONFIG_DPS_INTERNAL_TIMER = 0x0008;
        const unsigned int MEASURE_EVENTS_CONFIG_PCL_INTERNAL_TIMER = 0x0100;
        const unsigned int MEASURE_EVENTS_CONFIG_PVM_INTERNAL_TIMER = 0x2000;
        const unsigned int FORCE_EVENTS_CONFIG_INTERNAL_TIMER       = 0x0008;

        const double AD5560_V_FSR                       = AD5560_VREF * AD5560_VREF_MUL;                    // 25.625V
        const double AD5560_V_VMIN                      =
                        AD5560_V_FSR * (AD5560_OFFSET_DAC_CODE / (1.0 + BITS_16));                          // ~4.061V

        const double AD5560_MI_OVERRANGE_CORR           = 0.64/0.50;
        const double AD5560_MI_MID                      = 2.56;
        const double AD5560_MI_X10_FSR                  = (AD5560_MI_MID/2.0);
        const double AD5560_MI_X20_FSR                  = AD5560_MI_MID;

        const double PVM_MV_RANGE_6_V_FSR               = (PVM_MV_VREF / (3.0/4.0)) * 2.0;                  // ~13.3333V
        const double PVM_MV_RANGE_20_V_FSR              = (PVM_MV_VREF / (1.0/5.0)) * 2.0;                  // 50V
        const double PCL_SI_RANGE_200_mA_FSR            = MAX_I_PCLMI0 * (5.0/9.0);                         // 555mA
        const double PCL_SI_RANGE_500_mA_FSR            = MAX_I_PCLMI0 * (5.0/9.0);                         // 555mA
        const double PCL_SI_RANGE_1000_mA_FSR           = MAX_I_PCLMI0 * (5.0/9.0) * 2.0;                   // 1.11A
        const double PCL_MI_RANGE_200_mA_FSR            = MAX_I_PCLMI0 * 2.0;                               // 2A
        const double PCL_MI_RANGE_500_mA_FSR            = MAX_I_PCLMI0 * 2.0;                               // 2A
        const double PCL_MI_RANGE_1000_mA_FSR           = MAX_I_PCLMI0 * 4.0;                               // 4A
        const double PCL_LEV_FSR                        = 9.8 * 2.0;                                        // 19.6V
        const double PCL_VPROT_POS_FSR                  = PCL_VPROT_VREF * 2.0;                             // 10.5V
        const double PCL_LEV_OFFSET_FSR                 = 9.8 * 2.0;                                        // 19.6V
        const double PCL_VPROT_POS_OFFSET_FSR           = 0.164 * 2.0;                                      // 328mV
        const double PCL_SET_LEVEL_LSB                  = PCL_LEV_FSR/BITS_16;                              // 299uV
        const double PCL_SET_LEVEL_MIN                  = -2.9;  //V
        const double PCL_SET_LEVEL_MAX                  = 16.7;  //V
        const double PCL_SET_LEVEL_DFLT                 = 0.125; //V
        const int PCL_SET_LEVEL_FIXED_Q2                = 0x29E2;
        const int PCL_SET_LEVEL_FIXED_Q4                = 0x269B;

        const double RESISTOR_500_KOHM_VAL              = 499000.0;
        const double RESISTOR_100_KOHM_VAL              = 100000.0;
        const double RESISTOR_10_KOHM_VAL               = 10000.0;
        const double RESISTOR_1_KOHM_VAL                = 1000.0;
        const double RESISTOR_100_OHM_VAL               = 100.0;
        const double RESISTOR_1_OHM_VAL                 = 1.0;
        const double RESISTOR_500_mOHM_VAL              = 0.5;

        const double DPS_MV_RANGE_10_V_LSB              = (2.0 * MAX_V_MV0) / (BITS_20 + 1);                // uV
        //const double DPS_MV_RANGE_20_V_LSB              = (2.0 * MAX_V_MV1) / (BITS_20 + 1);                // uV
        const double MAX_V_MV1_MAX                      = 25.0;
        const double DPS_MV_RANGE_20_V_LSB              = (2.0 * MAX_V_MV1_MAX) / (BITS_20 + 1);                // uV
        const double DPS_MI_RANGE_5_uA_LSB              = DPS_MV_RANGE_20_V_LSB / RSENSE_FV6;               // ~76.294pA
        const double DPS_MI_RANGE_25_uA_LSB             = DPS_MV_RANGE_20_V_LSB / RSENSE_FV5;               // ~381.470pA
        const double DPS_MI_RANGE_250_uA_LSB            = DPS_MV_RANGE_20_V_LSB / RSENSE_FV4;               // ~3.815nA
        const double DPS_MI_RANGE_2500_uA_LSB           = DPS_MV_RANGE_20_V_LSB / RSENSE_FV3;               // ~38.147nA
        const double DPS_MI_RANGE_25_mA_LSB             = DPS_MV_RANGE_20_V_LSB / RSENSE_FV2;               // ~381.470nA
        const double DPS_MI_RANGE_500_mA_LSB            = DPS_MV_RANGE_20_V_LSB / RSENSE_FV1;               // ~3.815uA
        const double DPS_MI_RANGE_1000_mA_LSB           = DPS_MV_RANGE_20_V_LSB / RSENSE_FV0;               // ~7.629uA
        const double PVM_MV_RANGE_6_V_LSB               = PVM_MV_RANGE_6_V_FSR  / BITS_20;                  // ~12.72uV
        const double PVM_MV_RANGE_20_V_LSB              = PVM_MV_RANGE_20_V_FSR / BITS_20;                  // ~47.68uV
        const double PCL_SI_RANGE_200_mA_LSB            = PCL_SI_RANGE_200_mA_FSR / BITS_16;                // ~8.47uA
        const double PCL_SI_RANGE_500_mA_LSB            = PCL_SI_RANGE_500_mA_FSR / BITS_16;                // ~8.47uA
        const double PCL_SI_RANGE_1000_mA_LSB           = PCL_SI_RANGE_1000_mA_FSR / BITS_16;               // ~30.51uA
        const double PCL_MI_RANGE_200_mA_LSB            = PCL_MI_RANGE_200_mA_FSR / BITS_20;                // ~1.9uA
        const double PCL_MI_RANGE_500_mA_LSB            = PCL_MI_RANGE_500_mA_FSR / BITS_20;                // ~1.9uA
        const double PCL_MI_RANGE_1000_mA_LSB           = PCL_MI_RANGE_1000_mA_FSR / BITS_20;               // ~3.8uA
        const double PCL_LEV_LSB                        = PCL_LEV_FSR / BITS_16;                            // ~0.3mV
        const double PCL_VPROT_POS_LSB                  = PCL_VPROT_POS_FSR / BITS_16;                      // ~160.23uV

        // DPS FV
        const double DPS_FV_RANGE_20_V_OFFSET_LSB       = (AD5560_V_FSR / BITS_16);                         // ~391uV
        const double DPS_FV_RANGE_20_V_OFFSET_MIN       = -5.0;
        const double DPS_FV_RANGE_20_V_OFFSET_MAX       = 5.0;
        const double DPS_FV_RANGE_20_V_GAIN_REF         = (unsigned) 0xFFFF;
        const double DPS_FV_RANGE_20_V_GAIN_MIN         = 0.0;
        const double DPS_FV_RANGE_20_V_GAIN_MAX         = 1.0;
        const double DPS_FV_RANGE_OFFSET_DFLT           =
                        ((AD5560_V_FSR * AD5560_OFFSET_DAC_CODE) / (1.0 + BITS_16)) + MIN_V_FV;             // ~1.5606V
        const double DPS_FV_RANGE_GAIN_DFLT             = (MAX_V_FV - MIN_V_FV) / AD5560_V_FSR;             // ~0.878

        // DPS IClamps
        const double DPS_CL_RANGE_LO_OFFSET_LSB         = (AD5560_V_FSR / BITS_16);                         // ~391uV
        const double DPS_CL_RANGE_LO_OFFSET_MIN         = -5.0;
        const double DPS_CL_RANGE_LO_OFFSET_MAX         = 5.0;
        const double DPS_CL_RANGE_LO_GAIN_REF           = (unsigned) 0xFFFF;
        const double DPS_CL_RANGE_LO_GAIN_MIN           = 0.0;
        const double DPS_CL_RANGE_LO_GAIN_MAX           = 1.0;
        const double DPS_CL_RANGE_HI_OFFSET_LSB         = (AD5560_V_FSR / BITS_16);                         // ~391uV
        const double DPS_CL_RANGE_HI_OFFSET_MIN         = -5.0;
        const double DPS_CL_RANGE_HI_OFFSET_MAX         = 5.0;
        const double DPS_CL_RANGE_HI_GAIN_REF           = (unsigned) 0xFFFF;
        const double DPS_CL_RANGE_HI_GAIN_MIN           = 0.0;
        const double DPS_CL_RANGE_HI_GAIN_MAX           = 1.0;
        const double DPS_CL_RANGE_OFFSET_DFLT           = 0.0;
        //                ((AD5560_V_FSR * AD5560_OFFSET_DAC_CODE) / (1.0 + BITS_16)) + MIN_V_FV;             // ~1.5606V
        const double DPS_CL_RANGE_GAIN_DFLT             = 0.91; //(MAX_V_FV - MIN_V_FV) / AD5560_V_FSR;             // ~0.878

        // DPS Comparators
        const double DPS_CP_RANGE_LO_OFFSET_LSB         = (AD5560_V_FSR / BITS_16);                         // ~391uV
        const double DPS_CP_RANGE_LO_OFFSET_MIN         = -5.0;
        const double DPS_CP_RANGE_LO_OFFSET_MAX         = 5.0;
        const double DPS_CP_RANGE_LO_GAIN_REF           = (unsigned) 0xFFFF;
        const double DPS_CP_RANGE_LO_GAIN_MIN           = 0.0;
        const double DPS_CP_RANGE_LO_GAIN_MAX           = 1.0;
        const double DPS_CP_RANGE_HI_OFFSET_LSB         = (AD5560_V_FSR / BITS_16);                         // ~391uV
        const double DPS_CP_RANGE_HI_OFFSET_MIN         = -5.0;
        const double DPS_CP_RANGE_HI_OFFSET_MAX         = 5.0;
        const double DPS_CP_RANGE_HI_GAIN_REF           = (unsigned) 0xFFFF;
        const double DPS_CP_RANGE_HI_GAIN_MIN           = 0.0;
        const double DPS_CP_RANGE_HI_GAIN_MAX           = 1.0;
        const double DPS_CP_RANGE_OFFSET_DFLT_V         =
                        ((AD5560_V_FSR * AD5560_OFFSET_DAC_CODE) / (1.0 + BITS_16)) + MIN_V_FV;             // ~1.5606V
        const double DPS_CP_RANGE_GAIN_DFLT_V           = (MAX_V_FV - MIN_V_FV) / AD5560_V_FSR;             // ~0.878
        const double DPS_CP_RANGE_OFFSET_DFLT_I         =
                        ((AD5560_V_FSR * AD5560_OFFSET_DAC_CODE) / (1.0 + BITS_16)) + MIN_V_FV;             // ~1.5606V
        const double DPS_CP_RANGE_GAIN_DFLT_I           = (MAX_V_FV - MIN_V_FV) / AD5560_V_FSR;             // ~0.878

        // DPS MV
        const double DPS_MV_RANGE_10_V_OFFSET_LSB       = DPS_MV_RANGE_10_V_LSB / 0x20;                     // ~1.19uV
        const double DPS_MV_RANGE_10_V_OFFSET_MIN       = -0.5;
        const double DPS_MV_RANGE_10_V_OFFSET_MAX       = 0.5;
        const double DPS_MV_RANGE_10_V_GAIN_REF         = (unsigned) 0x8000;
        const double DPS_MV_RANGE_10_V_GAIN_MIN         = 0.0;
        const double DPS_MV_RANGE_10_V_GAIN_MAX         = 2.0;
        const double DPS_MV_RANGE_20_V_OFFSET_LSB       = DPS_MV_RANGE_20_V_LSB / 0x20;                     // ~2.38uV
        const double DPS_MV_RANGE_20_V_OFFSET_MIN       = -0.5;
        const double DPS_MV_RANGE_20_V_OFFSET_MAX       = 0.5;
        const double DPS_MV_RANGE_20_V_GAIN_REF         = (unsigned) 0x8000;
        const double DPS_MV_RANGE_20_V_GAIN_MIN         = 0.0;
        const double DPS_MV_RANGE_20_V_GAIN_MAX         = 2.0;
        const double DPS_MV_RANGE_OFFSET_DFLT           = 0.0;
        const double DPS_MV_RANGE_GAIN_DFLT             = 1.0;

        // DPS MI
        const double DPS_MI_RANGE_5_uA_OFFSET_LSB       = DPS_MI_RANGE_5_uA_LSB / 0x20;                     // ~2.38pA
        const double DPS_MI_RANGE_5_uA_OFFSET_MIN       = -(DPS_MI_RANGE_5_uA_OFFSET_LSB * BITS_16) / 2.0;
        const double DPS_MI_RANGE_5_uA_OFFSET_MAX       = (DPS_MI_RANGE_5_uA_OFFSET_LSB * BITS_16) / 2.0;
        const double DPS_MI_RANGE_5_uA_GAIN_REF         = (unsigned) 0x8000;
        const double DPS_MI_RANGE_5_uA_GAIN_MIN         = 0.0;
        const double DPS_MI_RANGE_5_uA_GAIN_MAX         = 2.0;
        const double DPS_MI_RANGE_25_uA_OFFSET_LSB      = DPS_MI_RANGE_25_uA_LSB / 0x20;                    // ~19.07pA
        const double DPS_MI_RANGE_25_uA_OFFSET_MIN      = -(DPS_MI_RANGE_25_uA_OFFSET_LSB * BITS_16) / 2.0;
        const double DPS_MI_RANGE_25_uA_OFFSET_MAX      = (DPS_MI_RANGE_25_uA_OFFSET_LSB * BITS_16) / 2.0;
        const double DPS_MI_RANGE_25_uA_GAIN_REF        = (unsigned) 0x8000;
        const double DPS_MI_RANGE_25_uA_GAIN_MIN        = 0.0;
        const double DPS_MI_RANGE_25_uA_GAIN_MAX        = 2.0;
        const double DPS_MI_RANGE_250_uA_OFFSET_LSB     = DPS_MI_RANGE_250_uA_LSB / 0x20;                   // ~190.735pA
        const double DPS_MI_RANGE_250_uA_OFFSET_MIN     = -(DPS_MI_RANGE_250_uA_OFFSET_LSB * BITS_16) / 2.0;
        const double DPS_MI_RANGE_250_uA_OFFSET_MAX     = (DPS_MI_RANGE_250_uA_OFFSET_LSB * BITS_16) / 2.0;
        const double DPS_MI_RANGE_250_uA_GAIN_REF       = (unsigned) 0x8000;
        const double DPS_MI_RANGE_250_uA_GAIN_MIN       = 0.0;
        const double DPS_MI_RANGE_250_uA_GAIN_MAX       = 2.0;
        const double DPS_MI_RANGE_2500_uA_OFFSET_LSB    = DPS_MI_RANGE_2500_uA_LSB / 0x20;                  // ~1.907nA
        const double DPS_MI_RANGE_2500_uA_OFFSET_MIN    = -(DPS_MI_RANGE_2500_uA_OFFSET_LSB * BITS_16) / 2.0;
        const double DPS_MI_RANGE_2500_uA_OFFSET_MAX    = (DPS_MI_RANGE_2500_uA_OFFSET_LSB * BITS_16) / 2.0;
        const double DPS_MI_RANGE_2500_uA_GAIN_REF      = (unsigned) 0x8000;
        const double DPS_MI_RANGE_2500_uA_GAIN_MIN      = 0.0;
        const double DPS_MI_RANGE_2500_uA_GAIN_MAX      = 2.0;
        const double DPS_MI_RANGE_25_mA_OFFSET_LSB      = DPS_MI_RANGE_25_mA_LSB / 0x20;                    // ~19.07nA
        const double DPS_MI_RANGE_25_mA_OFFSET_MIN      = -(DPS_MI_RANGE_25_mA_OFFSET_LSB * BITS_16) / 2.0;
        const double DPS_MI_RANGE_25_mA_OFFSET_MAX      = (DPS_MI_RANGE_25_mA_OFFSET_LSB * BITS_16) / 2.0;
        const double DPS_MI_RANGE_25_mA_GAIN_REF        = (unsigned) 0x8000;
        const double DPS_MI_RANGE_25_mA_GAIN_MIN        = 0.0;
        const double DPS_MI_RANGE_25_mA_GAIN_MAX        = 2.0;
        const double DPS_MI_RANGE_500_mA_OFFSET_LSB     = DPS_MI_RANGE_500_mA_LSB / 0x20;                   // ~190.735nA
        const double DPS_MI_RANGE_500_mA_OFFSET_MIN     = -(DPS_MI_RANGE_500_mA_OFFSET_LSB * BITS_16) / 2.0;
        const double DPS_MI_RANGE_500_mA_OFFSET_MAX     = (DPS_MI_RANGE_500_mA_OFFSET_LSB * BITS_16) / 2.0;
        const double DPS_MI_RANGE_500_mA_GAIN_REF       = (unsigned) 0x8000;
        const double DPS_MI_RANGE_500_mA_GAIN_MIN       = 0.0;
        const double DPS_MI_RANGE_500_mA_GAIN_MAX       = 2.0;
        const double DPS_MI_RANGE_1000_mA_OFFSET_LSB    = DPS_MI_RANGE_1000_mA_LSB / 0x20;                  // ~238.4nA
        const double DPS_MI_RANGE_1000_mA_OFFSET_MIN    = -(DPS_MI_RANGE_1000_mA_OFFSET_LSB * BITS_16) / 2.0;
        const double DPS_MI_RANGE_1000_mA_OFFSET_MAX    = (DPS_MI_RANGE_1000_mA_OFFSET_LSB * BITS_16) / 2.0;
        const double DPS_MI_RANGE_1000_mA_GAIN_REF      = (unsigned) 0x8000;
        const double DPS_MI_RANGE_1000_mA_GAIN_MIN      = 0.0;
        const double DPS_MI_RANGE_1000_mA_GAIN_MAX      = 2.0;
        const double DPS_MI_RANGE_OFFSET_DFLT           = 0.0;
        const double DPS_MI_RANGE_GAIN_DFLT             = 1.0;
        const double DPS_MI_RANGE_X0_DFLT               = 0.0;
        const double DPS_MI_RANGE_X1_DFLT               = 1.0;
        const double DPS_MI_RANGE_X2_DFLT               = 0.0;
        const double DPS_MI_RANGE_X3_DFLT               = 0.0;
        const double DPS_MI_RANGE_XC_DFLT               = 0.0;
        const double DPS_MI_RANGE_XC_CAL                = 0x2FF000;

        // PVM MV
        const double PVM_MV_RANGE_6_V_OFFSET_LSB        = PVM_MV_RANGE_6_V_LSB / 0x4;                       // ~3.18uV
        const double PVM_MV_RANGE_6_V_OFFSET_MIN        = -(PVM_MV_RANGE_6_V_OFFSET_LSB * BITS_16) / 2.0;   // ~-104mV
        const double PVM_MV_RANGE_6_V_OFFSET_MAX        = (PVM_MV_RANGE_6_V_OFFSET_LSB * BITS_16) / 2.0;    // ~104mV
        const double PVM_MV_RANGE_6_V_GAIN_REF          = (unsigned) 0x8000;
        const double PVM_MV_RANGE_6_V_GAIN_MIN          = 0.0;
        const double PVM_MV_RANGE_6_V_GAIN_MAX          = 2.0;
        const double PVM_MV_RANGE_20_V_OFFSET_LSB       = PVM_MV_RANGE_20_V_LSB / 0x4;                      // ~11.92uV
        const double PVM_MV_RANGE_20_V_OFFSET_MIN       = -(PVM_MV_RANGE_20_V_OFFSET_LSB * BITS_16) / 2.0;  // ~-391mV
        const double PVM_MV_RANGE_20_V_OFFSET_MAX       = (PVM_MV_RANGE_20_V_OFFSET_LSB * BITS_16) / 2.0;   // ~391mV
        const double PVM_MV_RANGE_20_V_GAIN_REF         = (unsigned) 0x8000;
        const double PVM_MV_RANGE_20_V_GAIN_MIN         = 0.0;
        const double PVM_MV_RANGE_20_V_GAIN_MAX         = 2.0;
        const double PVM_MV_RANGE_OFFSET_DFLT           = 0.0;
        const double PVM_MV_RANGE_GAIN_DFLT             = 1.0;

        // PCL SI
        const double PCL_SI_RANGE_200_mA_OFFSET_LSB     = PCL_SI_RANGE_200_mA_LSB;                           // ~15.26uA
        const double PCL_SI_RANGE_200_mA_OFFSET_MIN     = MIN_I_PCLMI0;
        const double PCL_SI_RANGE_200_mA_OFFSET_MAX     = MAX_I_PCLMI0;
        const double PCL_SI_RANGE_200_mA_GAIN_REF       = (unsigned) 0x8000;
        const double PCL_SI_RANGE_200_mA_GAIN_MIN       = 0.0;
        const double PCL_SI_RANGE_200_mA_GAIN_MAX       = 2.0;
        const double PCL_SI_RANGE_500_mA_OFFSET_LSB     = PCL_SI_RANGE_500_mA_LSB;                           // ~15.26uA
        const double PCL_SI_RANGE_500_mA_OFFSET_MIN     = MIN_I_PCLMI0;
        const double PCL_SI_RANGE_500_mA_OFFSET_MAX     = MAX_I_PCLMI0;
        const double PCL_SI_RANGE_500_mA_GAIN_REF       = (unsigned) 0x8000;
        const double PCL_SI_RANGE_500_mA_GAIN_MIN       = 0.0;
        const double PCL_SI_RANGE_500_mA_GAIN_MAX       = 2.0;
        const double PCL_SI_RANGE_1000_mA_OFFSET_LSB    = PCL_SI_RANGE_500_mA_LSB;                           // ~15.26uA
        const double PCL_SI_RANGE_1000_mA_OFFSET_MIN    = MIN_I_PCLMI0;
        const double PCL_SI_RANGE_1000_mA_OFFSET_MAX    = MAX_I_PCLMI0;
        const double PCL_SI_RANGE_1000_mA_GAIN_REF      = (unsigned) 0x8000;
        const double PCL_SI_RANGE_1000_mA_GAIN_MIN      = 0.0;
        const double PCL_SI_RANGE_1000_mA_GAIN_MAX      = 2.0;
        const double PCL_SI_RANGE_OFFSET_DFLT           = 0.0;
        const double PCL_SI_RANGE_GAIN_DFLT             = 1.0; //0.55;

        // PCL MI
        const double PCL_MI_RANGE_200_mA_OFFSET_LSB     = PCL_MI_RANGE_200_mA_LSB / 0x20;                   // ~59.6nA
        const double PCL_MI_RANGE_200_mA_OFFSET_MIN     = -0.1;
        const double PCL_MI_RANGE_200_mA_OFFSET_MAX     = 0.1;
        const double PCL_MI_RANGE_200_mA_GAIN_REF       = (unsigned) 0x8000;
        const double PCL_MI_RANGE_200_mA_GAIN_MIN       = 0.75;
        const double PCL_MI_RANGE_200_mA_GAIN_MAX       = 1.25;
        const double PCL_MI_RANGE_500_mA_OFFSET_LSB     = PCL_MI_RANGE_500_mA_LSB / 0x20;                   // ~59.6nA
        const double PCL_MI_RANGE_500_mA_OFFSET_MIN     = -0.1;
        const double PCL_MI_RANGE_500_mA_OFFSET_MAX     = 0.1;
        const double PCL_MI_RANGE_500_mA_GAIN_REF       = (unsigned) 0x8000;
        const double PCL_MI_RANGE_500_mA_GAIN_MIN       = 0.75;
        const double PCL_MI_RANGE_500_mA_GAIN_MAX       = 1.25;
        const double PCL_MI_RANGE_1000_mA_OFFSET_LSB    = PCL_MI_RANGE_1000_mA_LSB / 0x20;                  // ~119.2nA
        const double PCL_MI_RANGE_1000_mA_OFFSET_MIN    = -0.1;
        const double PCL_MI_RANGE_1000_mA_OFFSET_MAX    = 0.1;
        const double PCL_MI_RANGE_1000_mA_GAIN_REF      = (unsigned) 0x8000;
        const double PCL_MI_RANGE_1000_mA_GAIN_MIN      = 0.75;
        const double PCL_MI_RANGE_1000_mA_GAIN_MAX      = 1.25;
        const double PCL_MI_RANGE_OFFSET_DFLT           = 0.0;
        const double PCL_MI_RANGE_GAIN_DFLT             = 1.0; //0.55;

        // PCL Voltage protection
        const double PCL_LEV_OFFSET_LSB                 = PCL_LEV_OFFSET_FSR / BITS_16;                     // ~0.3mV
        const double PCL_LEV_OFFSET_MIN                 = -9.8;
        const double PCL_LEV_OFFSET_MAX                 = 9.8;
        const double PCL_LEV_GAIN_REF                   = (unsigned) 0x8000;
        const double PCL_LEV_GAIN_MIN                   = 0.0;
        const double PCL_LEV_GAIN_MAX                   = 2.0;
        const double PCL_LEV_OFFSET_DFLT                = 0.0;
        const double PCL_LEV_GAIN_DFLT                  = 1.0;
        const double PCL_VPROT_POS_OFFSET_LSB           = PCL_VPROT_POS_OFFSET_FSR / BITS_16;               // ~5uV
        const double PCL_VPROT_POS_OFFSET_MIN           = -0.164;
        const double PCL_VPROT_POS_OFFSET_MAX           = 0.164;
        const double PCL_VPROT_POS_GAIN_REF             = (unsigned) 0x8000;
        const double PCL_VPROT_POS_GAIN_MIN             = 0.875;
        const double PCL_VPROT_POS_GAIN_MAX             = 1.125;
        const double PCL_VPROT_POS_OFFSET_DFLT          = 0.0;
        const double PCL_VPROT_POS_GAIN_DFLT            = 1.0;

        const double PWR_CONSUMPTION_BASE               = 65.2; //W
        const double PWR_CONSUMPTION_PER_CHANNEL_LOW    = 0.75; //W
        const double PWR_CONSUMPTION_PER_CHANNEL_HIGH   = 0.95; //W
        const double PWR_CONSUMPTION_INIT               = PWR_CONSUMPTION_BASE + (72 * PWR_CONSUMPTION_PER_CHANNEL_LOW);
        
        enum VIS72_CALIBRATION_RELAYS
        {
            // calibration relays (SPI) all but the BP_CAL relays
            REL_CON_CAL_FRC         = 0x10000001, /*< Schematic: CON_CAL_FRC */
            REL_CON_RES_500_mOHM    = 0x10000002, /*< Schematic: CON_RES_1A */
            REL_CON_RES_1_OHM       = 0x10000004, /*< Schematic: CON_RES_500MA */
            REL_CON_RES_100_OHM     = 0x10000008, /*< Schematic: CON_RES_25MA */
            REL_CON_RES_1_KOHM      = 0x10000010, /*< Schematic: CON_RES_2.5MA */
            REL_CON_RES_10_KOHM     = 0x10000020, /*< Schematic: CON_RES_250UA */
            REL_CON_RES_100_KOHM    = 0x10000040, /*< Schematic: CON_RES_25UA */
            REL_CON_RES_500_KOHM    = 0x10000080, /*< Schematic: CON_RES_5UA */
            REL_CON_CAP             = 0x10000100, /*< Schematic: CON_CAP */
            REL_CON_RES_0A_LO       = 0x10000200, /*< Schematic: CON_RES_0A_LO */
            REL_CON_RES_0A_HI       = 0x10000400, /*< Schematic: CON_RES_0A_HI */
            REL_CON_RES_HIZ         = REL_CON_RES_0A_LO | REL_CON_RES_0A_HI,
            REL_CON_GRP1_SNS        = 0x10000800, /*< Schematic: CON_GRP1_SNS */
            REL_CON_GRP2_SNS        = 0x10001000, /*< Schematic: CON_GRP2_SNS */
            REL_CON_GRP3_SNS        = 0x10002000, /*< Schematic: CON_GRP3_SNS */
            REL_CON_CAL_SNS         = 0x10004000, /*< Schematic: CON_CAL_SNS */
            REL_CON_GRD_GND         = 0x10008000, /*< Schematic: REL_CON_GRD_GND */
            // calibration relays (CPIn) BP_CAL relays
            REL_CON_BHF_SHF         = 0x10010000, /*< Schematic: BHF_SHF*/
            REL_CON_BHS_SHS         = 0x10020000, /*< Schematic: BHS_SHS*/
            REL_CON_BLF_SLF         = 0x10040000, /*< Schematic: BLF_SLF*/
            REL_CON_BLS_SLS         = 0x10080000, /*< Schematic: BLS_SLS*/
            REL_CON_BHG_SHG         = 0x10100000  /*< Schematic: BHG_SHG*/
        };

        enum VIS72_CALIBRATION_RELAYS_GROUP
        {
            CAL_GROUP_B0            = 1,        // calsegment 0 (B0)
            CAL_GROUP_B1            = 2,        // calsegment 1 (B1)
            CAL_GROUP_B2            = 4         // calsegment 2 (B2)
        };

        // FOR INTERNAL USE ONLY TO COMMUNICATE BETWEEN THE IDRIVER AND CONFIG DRIVER
        enum I_CALREL
        {
            // config spi virtual eeprom address
            I_CALREL_ADDR_RESET             = 0,
            I_CALREL_ADDR_SPI               = 1,
            I_CALREL_ADDR_CPIN              = 2,

            // open close index
            I_CALREL_OPEN                   = 0,
            I_CALREL_CLOSE                  = 1,

            // spi relay index
            // can only be set one at the time
            I_CALREL_SPI_CON_CAP            = 0,
            I_CALREL_SPI_CON_RES_5UA        = 1,
            I_CALREL_SPI_CON_RES_2p5MA      = 2,
            I_CALREL_SPI_CON_RES_500MA      = 3,
            I_CALREL_SPI_CON_RES_0A_LO      = 4,
            I_CALREL_SPI_CON_CAL_SNS_B0     = 5,
            I_CALREL_SPI_CON_GRP1_SNS_B0    = 6,
            I_CALREL_SPI_CON_GRP3_SNS_B0    = 7,
            I_CALREL_SPI_CON_GRD_GND_B0     = 8,
            I_CALREL_SPI_CON_GRP2_SNS_B0    = 9,
            I_CALREL_SPI_CON_CAL_FRC_B1     = 10,
            I_CALREL_SPI_CON_GRP3_SNS_B1    = 11,
            I_CALREL_SPI_CON_CAL_FRC_B0     = 12,
            I_CALREL_SPI_CON_GRP1_SNS_B1    = 13,
            I_CALREL_SPI_CON_CAL_SNS_B1     = 14,
            I_CALREL_SPI_CON_GRP2_SNS_B1    = 15,
            I_CALREL_SPI_CON_RES_0A_HI      = 16,
            I_CALREL_SPI_CON_GRD_GND_B1     = 17,
            I_CALREL_SPI_CON_CAL_FRC_B2     = 18,
            I_CALREL_SPI_CON_CAL_SNS_B2     = 19,
            I_CALREL_SPI_CON_GRP3_SNS_B2    = 20,
            I_CALREL_SPI_CON_GRD_GND_B2     = 21,
            I_CALREL_SPI_CON_GRP2_SNS_B2    = 22,
            I_CALREL_SPI_CON_GRP1_SNS_B2    = 23,
            I_CALREL_SPI_CON_RES_1A         = 24,
            I_CALREL_SPI_CON_RES_25MA       = 25,
            I_CALREL_SPI_CON_RES_250UA      = 26,
            I_CALREL_SPI_CON_RES_25UA       = 27,

            // CPIN cal relays
            // can be set in parallel
            I_CALREL_CPIN_CON_BHF_SHF       = 0x01,
            I_CALREL_CPIN_CON_BHS_SHS       = 0x02,
            I_CALREL_CPIN_CON_BLF_SLF       = 0x04,
            I_CALREL_CPIN_CON_BLS_SLS       = 0x08,
            I_CALREL_CPIN_CON_BHG_SHG       = 0x10
        };

        const char VIRTUAL_CALRELAY_EEPROM_NAME[] = "VIS72CALRELAY";

        enum VIS72_BOARD_RELAYS
        {
            // DGS TO GND Relays
            REL_CON_LS_GND          = 0x20000001, /*< Schematic: CON_LS_GND */
            // TO Cal Relays
            REL_CAL_PHOTO           = 0x20000004, /*< Schematic: CAL_PHOTO */
            REL_PVM_BYPASS          = 0x20000008, /*< Schematic: PVM_BYPASS */
            // INTERCONNECTS
            REL_VI_BYPASS           = 0x20000010, /*< Schematic: CON_BP */
            REL_CBIT                = 0x20000020, /*< Schematic: CBIT */
            // PCL
            REL_PCL_Q2              = 0x20000100, /*< Schematic: Multiple PCL relays/switches */
            REL_PCL_Q4_LO           = 0x20000200, /*< Schematic: Multiple PCL relays/switches */
            REL_PCL_Q4_HI           = 0x20000400, /*< Schematic: Multiple PCL relays/switches */
        };

        enum VIS72_GATE
        {
            GATE_DPS                = 0x40000001,
            GATE_PCL                = 0x40000002
        };

        enum VIS72_BUSY_FLAGS
        {
            FLAG_DPS_BSY        = 0x2,
            FLAG_TMU_BSY        = 0x4,
            FLAG_DDR2_HF        = 0x8,
            FLAG_DPS_MULTI_MEAS = 0x10,
            FLAG_DPS_WAVE       = 0x20,
        };
        
        const VIS72_BUSY_FLAGS FLAG_BUSY = static_cast<VIS72::VI::VIS72_BUSY_FLAGS>(VIS72::VI::FLAG_DPS_BSY | VIS72::VI::FLAG_DPS_MULTI_MEAS | VIS72::VI::FLAG_DPS_WAVE);

        enum VIS72_ALARM
        {
            ALARM_DPS   = 0x1,
            ALARM_PCL   = 0x2,
            ALARM_ANY   = 0x3
        };

        namespace PCL
        {
            // PCL stat definitions
            const unsigned int PCL_CONNECT_PCL_MODE_DISABLE = 0x00000000;
            const unsigned int PCL_CONNECT_PCL_MODE_Q2_ENABLE = 0x00000001;
            const unsigned int PCL_CONNECT_PCL_MODE_Q4_LC_ENABLE = 0x00000002;
            const unsigned int PCL_CONNECT_PCL_MODE_Q4_HC_ENABLE = 0x00000003;
        }

        namespace AD5560
        {
            // AD5560 register SYS_CTRL
            const unsigned int AD5560_SYS_CTRL_TMP             = 0x0000c000;
            const unsigned int AD5560_SYS_CTRL_GAIN_0          = 0x00000000;
            const unsigned int AD5560_SYS_CTRL_GAIN_1          = 0x00001000;
            const unsigned int AD5560_SYS_CTRL_GAIN_2          = 0x00002000;
            const unsigned int AD5560_SYS_CTRL_GAIN_3          = 0x00003000;
            const unsigned int AD5560_SYS_CTRL_CPO             = 0x00000400;
            const unsigned int AD5560_SYS_CTRL_LOAD            = 0x00000180;
            // AD5560 register DPS_REG1
            const unsigned int AD5560_DPS_REG1_CMP_I           = 0x00000400;
            const unsigned int AD5560_DPS_REG1_CMP_V           = 0x00000600;
            const unsigned int AD5560_DPS_REG1_CMP_HIZ         = 0x00000000;
            const unsigned int AD5560_DPS_REG1_ME              = 0x000001e0;
            const unsigned int AD5560_DPS_REG1_ME_HIZ          = 0x00000000;
            const unsigned int AD5560_DPS_REG1_ME_ENABLE       = 0x00000100;
            const unsigned int AD5560_DPS_REG1_ME_I_SENSE      = 0x00000020;
            const unsigned int AD5560_DPS_REG1_ME_V_SENSE      = 0x00000040;
            const unsigned int AD5560_DPS_REG1_ME_K_SENSE      = 0x00000060;
            const unsigned int AD5560_DPS_REG1_ME_T_SENSE      = 0x00000090;
            const unsigned int AD5560_DPS_REG1_ME_DUTGND_SENSE = 0x000000A0;
            const unsigned int AD5560_DPS_REG1_ME_DIAG_A_SENSE = 0x000000C0;
            const unsigned int AD5560_DPS_REG1_ME_DIAG_B_SENSE = 0x000000E0;
            const unsigned int AD5560_DPS_REG1_I_5UA           = 0x00000000;
            const unsigned int AD5560_DPS_REG1_I_25UA          = 0x00000800;
            const unsigned int AD5560_DPS_REG1_I_250UA         = 0x00001000;
            const unsigned int AD5560_DPS_REG1_I_2_5MA         = 0x00001800;
            const unsigned int AD5560_DPS_REG1_I_25MA          = 0x00002000;
            const unsigned int AD5560_DPS_REG1_I_500MA         = 0x00002800;
            const unsigned int AD5560_DPS_REG1_I_1A            = 0x00003000;
            const unsigned int AD5560_DPS_REG1_I_RES           = 0x00003800;
            // AD5560 register DPS_REG2
            const unsigned int AD5560_DPS_REG2_SLAVE_MASTER_EXT= 0x00000000;
            const unsigned int AD5560_DPS_REG2_SLAVE_MASTER_MI = 0x00000200;
            const unsigned int AD5560_DPS_REG2_SLAVE_SLAVE_FV  = 0x00000400;
            const unsigned int AD5560_DPS_REG2_SLAVE_SLAVE_FI  = 0x00000600;
            // AD5560 register DPS_REG2
            const unsigned int AD5560_COMP_REG2_CF_NONE        = 0x00000000;
            const unsigned int AD5560_COMP_REG2_CF_CF0         = 0x00000010;
            const unsigned int AD5560_COMP_REG2_CF_CF1         = 0x00000020;
            const unsigned int AD5560_COMP_REG2_CF_CF2         = 0x00000030;
            const unsigned int AD5560_COMP_REG2_CF_CF3         = 0x00000040;
            const unsigned int AD5560_COMP_REG2_CF_CF4         = 0x00000050;
            // AD5560 register DIAG_REG
            const unsigned int AD5560_DIAG_REG_DIAG         = 0x0000f000;
            const unsigned int AD5560_DIAG_REG_TSENSE       = 0x00000f80;
            const unsigned int AD5560_DIAG_REG_TESTFORCE    = 0x00000060;
            // AD5560 register FIN_DAC_X1
            const unsigned int AD5560_FIN_DAC_X1_VAL        = 0x0000ffff;
            // AD5560 register FIN_DAC_M
            const unsigned int AD5560_FIN_DAC_M_VAL         = 0x0000ffff;
            // AD5560 register FIN_DAC_C
            const unsigned int AD5560_FIN_DAC_C_VAL         = 0x0000ffff;
            // AD5560 register OFFSET_DAC_X
            const unsigned int AD5560_OFFSET_DAC_X_VAL      = 0x0000ffff;
            // AD5560 register OSD_DAC_X
            const unsigned int AD5560_OSD_DAC_X_VAL         = 0x0000ffff;
            // AD5560 register CLL_DAC_X1
            const unsigned int AD5560_CLL_DAC_X1_VAL        = 0x0000ffff;
            const unsigned int AD5560_CLL_DAC_X1_MIN        = 0x00000000;
            // AD5560 register CLL_DAC_M
            const unsigned int AD5560_CLL_DAC_M_VAL         = 0x0000ffff;
            // AD5560 register CLL_DAC_C
            const unsigned int AD5560_CLL_DAC_C_VAL         = 0x0000ffff;
            // AD5560 register CLH_DAC_X1
            const unsigned int AD5560_CLH_DAC_X1_VAL        = 0x0000ffff;
            const unsigned int AD5560_CLH_DAC_X1_MAX        = 0x0000ffff;
            // AD5560 register CLH_DAC_M
            const unsigned int AD5560_CLH_DAC_M_VAL         = 0x0000ffff;
            // AD5560 register CLH_DAC_C
            const unsigned int AD5560_CLH_DAC_C_VAL         = 0x0000ffff;
            // AD5560 register CPL_DAC_X1_5UA
            const unsigned int AD5560_CPL_DAC_X1_5UA_VAL    = 0x0000ffff;
            // AD5560 register CPL_DAC_M_5UA
            const unsigned int AD5560_CPL_DAC_M_5UA_VAL     = 0x0000ffff;
            // AD5560 register CPL_DAC_C_5UA
            const unsigned int AD5560_CPL_DAC_C_5UA_VAL     = 0x0000ffff;
            // AD5560 register CPL_DAC_X1_25UA
            const unsigned int AD5560_CPL_DAC_X1_25UA_VAL   = 0x0000ffff;
            // AD5560 register CPL_DAC_M_25UA
            const unsigned int AD5560_CPL_DAC_M_25UA_VAL    = 0x0000ffff;
            // AD5560 register CPL_DAC_C_25UA
            const unsigned int AD5560_CPL_DAC_C_25UA_VAL    = 0x0000ffff;
            // AD5560 register CPL_DAC_X1_250UA
            const unsigned int AD5560_CPL_DAC_X1_250UA_VAL  = 0x0000ffff;
            // AD5560 register CPL_DAC_M_250UA
            const unsigned int AD5560_CPL_DAC_M_250UA_VAL   = 0x0000ffff;
            // AD5560 register CPL_DAC_C_250UA
            const unsigned int AD5560_CPL_DAC_C_250UA_VAL   = 0x0000ffff;
            // AD5560 register CPL_DAC_X1_2_5MA
            const unsigned int AD5560_CPL_DAC_X1_2_5MA_VAL  = 0x0000ffff;
            // AD5560 register CPL_DAC_M_2_5MA
            const unsigned int AD5560_CPL_DAC_M_2_5MA_VAL   = 0x0000ffff;
            // AD5560 register CPL_DAC_C_2_5MA
            const unsigned int AD5560_CPL_DAC_C_2_5MA_VAL   = 0x0000ffff;
            // AD5560 register CPL_DAC_X1_25MA
            const unsigned int AD5560_CPL_DAC_X1_25MA_VAL   = 0x0000ffff;
            // AD5560 register CPL_DAC_M_25MA
            const unsigned int AD5560_CPL_DAC_M_25MA_VAL    = 0x0000ffff;
            // AD5560 register CPL_DAC_C_25MA
            const unsigned int AD5560_CPL_DAC_C_25MA_VAL    = 0x0000ffff;
            // AD5560 register CPL_DAC_X1_EXT_R2
            const unsigned int AD5560_CPL_DAC_X1_EXT_R2_VAL = 0x0000ffff;
            // AD5560 register CPL_DAC_M_EXT_R2
            const unsigned int AD5560_CPL_DAC_M_EXT_R2_VAL  = 0x0000ffff;
            // AD5560 register CPL_DAC_C_EXT_R2
            const unsigned int AD5560_CPL_DAC_C_EXT_R2_VAL  = 0x0000ffff;
            // AD5560 register CPL_DAC_X1_EXT_R1
            const unsigned int AD5560_CPL_DAC_X1_EXT_R1_VAL = 0x0000ffff;
            // AD5560 register CPL_DAC_M_EXT_R1
            const unsigned int AD5560_CPL_DAC_M_EXT_R1_VAL  = 0x0000ffff;
            // AD5560 register CPL_DAC_C_EXT_R1
            const unsigned int AD5560_CPL_DAC_C_EXT_R1_VAL  = 0x0000ffff;
            // AD5560 register CPH_DAC_X1_5UA
            const unsigned int AD5560_CPH_DAC_X1_5UA_VAL    = 0x0000ffff;
            // AD5560 register CPH_DAC_M_5UA
            const unsigned int AD5560_CPH_DAC_M_5UA_VAL     = 0x0000ffff;
            // AD5560 register CPH_DAC_C_5UA
            const unsigned int AD5560_CPH_DAC_C_5UA_VAL     = 0x0000ffff;
            // AD5560 register CPH_DAC_X1_25UA
            const unsigned int AD5560_CPH_DAC_X1_25UA_VAL   = 0x0000ffff;
            // AD5560 register CPH_DAC_M_25UA
            const unsigned int AD5560_CPH_DAC_M_25UA_VAL    = 0x0000ffff;
            // AD5560 register CPH_DAC_C_25UA
            const unsigned int AD5560_CPH_DAC_C_25UA_VAL    = 0x0000ffff;
            // AD5560 register CPH_DAC_X1_250UA
            const unsigned int AD5560_CPH_DAC_X1_250UA_VAL  = 0x0000ffff;
            // AD5560 register CPH_DAC_M_250UA
            const unsigned int AD5560_CPH_DAC_M_250UA_VAL   = 0x0000ffff;
            // AD5560 register CPH_DAC_C_250UA
            const unsigned int AD5560_CPH_DAC_C_250UA_VAL   = 0x0000ffff;
            // AD5560 register CPH_DAC_X1_2_5MA
            const unsigned int AD5560_CPH_DAC_X1_2_5MA_VAL  = 0x0000ffff;
            // AD5560 register CPH_DAC_M_2_5MA
            const unsigned int AD5560_CPH_DAC_M_2_5MA_VAL   = 0x0000ffff;
            // AD5560 register CPH_DAC_C_2_5MA
            const unsigned int AD5560_CPH_DAC_C_2_5MA_VAL   = 0x0000ffff;
            // AD5560 register CPH_DAC_X1_25MA
            const unsigned int AD5560_CPH_DAC_X1_25MA_VAL   = 0x0000ffff;
            // AD5560 register CPH_DAC_M_25MA
            const unsigned int AD5560_CPH_DAC_M_25MA_VAL    = 0x0000ffff;
            // AD5560 register CPH_DAC_C_25MA
            const unsigned int AD5560_CPH_DAC_C_25MA_VAL    = 0x0000ffff;
            // AD5560 register CPH_DAC_X1_EXT_R2
            const unsigned int AD5560_CPH_DAC_X1_EXT_R2_VAL = 0x0000ffff;
            // AD5560 register CPH_DAC_M_EXT_R2
            const unsigned int AD5560_CPH_DAC_M_EXT_R2_VAL  = 0x0000ffff;
            // AD5560 register CPH_DAC_C_EXT_R2
            const unsigned int AD5560_CPH_DAC_C_EXT_R2_VAL  = 0x0000ffff;
            // AD5560 register CPH_DAC_X1_EXT_R1
            const unsigned int AD5560_CPH_DAC_X1_EXT_R1_VAL = 0x0000ffff;
            // AD5560 register CPH_DAC_M_EXT_R1
            const unsigned int AD5560_CPH_DAC_M_EXT_R1_VAL  = 0x0000ffff;
            // AD5560 register CPH_DAC_C_EXT_R1
            const unsigned int AD5560_CPH_DAC_C_EXT_R1_VAL  = 0x0000ffff;
            // AD5560 register DGS_DAC
            const unsigned int AD5560_DGS_DAC_VAL           = 0x0000ffff;
            // AD5560 register RAMP_END_CODE
            const unsigned int AD5560_RAMP_END_CODE_VAL     = 0x0000ffff;
            // AD5560 register RAMP_STEP_SIZE
            const unsigned int AD5560_RAMP_STEP_SIZE_VAL    = 0x0000ffff;
            // AD5560 register RCLK_DIV
            const unsigned int AD5560_RCLK_DIV_VAL          = 0x0000ffff;
            // AD5560 register ENABLE_RAMP
            const unsigned int AD5560_ENABLE_RAMP_VAL       = 0x0000ffff;
            // AD5560 register INT_RAMP
            const unsigned int AD5560_INT_RAMP_VAL          = 0x0000ffff;
            // AD5560 register ALARM_STATUS
//            const unsigned int AD5560_ALARM_STATUS_LTMPALM    = 0x00008000;
//            const unsigned int AD5560_ALARM_STATUS_TMPALM = 0x00004000;
//            const unsigned int AD5560_ALARM_STATUS_LOSALM = 0x00002000;
//            const unsigned int AD5560_ALARM_STATUS_OSALM  = 0x00001000;
//            const unsigned int AD5560_ALARM_STATUS_LDUTALM    = 0x00000800;
//            const unsigned int AD5560_ALARM_STATUS_DUTALM = 0x00000400;
//            const unsigned int AD5560_ALARM_STATUS_LCLALM = 0x00000200;
//            const unsigned int AD5560_ALARM_STATUS_CLALM  = 0x00000100;
//            const unsigned int AD5560_ALARM_STATUS_LGRDALM    = 0x00000080;
//            const unsigned int AD5560_ALARM_STATUS_GRDALM = 0x00000040;
//            const unsigned int AD5560_ALARM_STATUS_CPOL       = 0x00000020;
//            const unsigned int AD5560_ALARM_STATUS_CPOH       = 0x00000010;
            // AD5560 register ALARM_STATUS_CLEAR
//            const unsigned int AD5560_ALARM_STATUS_CLEAR_LTMPALM= 0x00008000;
//            const unsigned int AD5560_ALARM_STATUS_CLEAR_TMPALM   = 0x00004000;
//            const unsigned int AD5560_ALARM_STATUS_CLEAR_LOSALM   = 0x00002000;
//            const unsigned int AD5560_ALARM_STATUS_CLEAR_OSALM    = 0x00001000;
//            const unsigned int AD5560_ALARM_STATUS_CLEAR_LDUTALM= 0x00000800;
//            const unsigned int AD5560_ALARM_STATUS_CLEAR_DUTALM   = 0x00000400;
//            const unsigned int AD5560_ALARM_STATUS_CLEAR_LCLALM   = 0x00000200;
//            const unsigned int AD5560_ALARM_STATUS_CLEAR_CLALM    = 0x00000100;
//            const unsigned int AD5560_ALARM_STATUS_CLEAR_LGRDALM= 0x00000080;
//            const unsigned int AD5560_ALARM_STATUS_CLEAR_GRDALM   = 0x00000040;
//            const unsigned int AD5560_ALARM_STATUS_CLEAR_CPOL = 0x00000020;
//            const unsigned int AD5560_ALARM_STATUS_CLEAR_CPOH = 0x00000010;
            // AD5560 register CPL_DAC_X1
            const unsigned int AD5560_CPL_DAC_X1_VAL        = 0x0000ffff;
            // AD5560 register CPL_DAC_M
            const unsigned int AD5560_CPL_DAC_M_VAL         = 0x0000ffff;
            // AD5560 register CPL_DAC_C
            const unsigned int AD5560_CPL_DAC_C_VAL         = 0x0000ffff;
            // AD5560 register CPH_DAC_X1
            const unsigned int AD5560_CPH_DAC_X1_VAL        = 0x0000ffff;
            // AD5560 register CPH_DAC_M
            const unsigned int AD5560_CPH_DAC_M_VAL         = 0x0000ffff;
            // AD5560 register CPH_DAC_C
            const unsigned int AD5560_CPH_DAC_C_VAL         = 0x0000ffff;

            // Default MI amplifier gain setting
            const int MI_AMP_GAIN = 20;
        }

        const unsigned int NUM_CLOAD = 5;
        const unsigned int NUM_COMP_TYPE = 3; //VI_COMP_MIN_OVERSHOOT + 1;
        const unsigned int NUM_FORCEV_MODES = 7; //VIS72_VI::VIS72_VI_FV6 + 1;
        const double settlingDelays[NUM_CLOAD][NUM_COMP_TYPE][NUM_FORCEV_MODES] =
        {
            { // 1A,        500mA,      25mA,       2.5mA,      250uA,      25uA        5uA
                {394e-6,    488e-6,     1.34e-3,    1.03e-3,    1.22e-3,    1.23e-3,    1.43e-3}, // <= 50nF, VI_COMP_MIN_OVERSHOOT
                {394e-6,    488e-6,     1.34e-3,    1.03e-3,    1.22e-3,    1.23e-3,    1.43e-3}, // <= 50nF, VI_COMP_MIN_SETTLING_TIME
                {394e-6,    488e-6,     1.34e-3,    1.03e-3,    1.22e-3,    1.23e-3,    1.43e-3}  // <= 50nF, VI_COMP_MIN_RISE_TIME
            },
            { // 1A,        500mA,      25mA,       2.5mA,      250uA,      25uA        5uA
                {394e-6,    488e-6,     1.34e-3,    1.03e-3,    1.22e-3,    1.23e-3,    1.43e-3}, // <= 138nF, VI_COMP_MIN_OVERSHOOT
                {394e-6,    488e-6,     1.34e-3,    1.03e-3,    1.22e-3,    1.23e-3,    1.43e-3}, // <= 138nF, VI_COMP_MIN_SETTLING_TIME
                {394e-6,    488e-6,     1.34e-3,    1.03e-3,    1.22e-3,    1.23e-3,    1.43e-3}  // <= 138nF, VI_COMP_MIN_RISE_TIME
            },
            { // 1A,        500mA,      25mA,       2.5mA,      250uA,      25uA        5uA
                {394e-6,    488e-6,     1.34e-3,    1.03e-3,    1.22e-3,    1.23e-3,    1.43e-3}, // <= 630nF, VI_COMP_MIN_OVERSHOOT
                {394e-6,    488e-6,     1.34e-3,    1.03e-3,    1.22e-3,    1.23e-3,    1.43e-3}, // <= 630nF, VI_COMP_MIN_SETTLING_TIME
                {394e-6,    488e-6,     1.34e-3,    1.03e-3,    1.22e-3,    1.23e-3,    1.43e-3}  // <= 630nF, VI_COMP_MIN_RISE_TIME
            },
            { // 1A,        500mA,      25mA,       2.5mA,      250uA,      25uA        5uA
                {394e-6,    488e-6,     1.37e-3,    1.05e-3,    1.24e-3,    1.45e-3,    1.45e-3}, // <= 2.9uF, VI_COMP_MIN_OVERSHOOT
                {394e-6,    488e-6,     1.37e-3,    1.05e-3,    1.24e-3,    1.45e-3,    1.45e-3}, // <= 2.9uF, VI_COMP_MIN_SETTLING_TIME
                {394e-6,    488e-6,     1.37e-3,    1.05e-3,    1.24e-3,    1.45e-3,    1.45e-3}  // <= 2.9uF, VI_COMP_MIN_RISE_TIME
            },
            { // 1A,        500mA,      25mA,       2.5mA,      250uA,      25uA        5uA
                {390e-6,    498e-6,     5.68e-3,    4.22e-3,    4.86e-3,    4.8e-3,     5.68e-3}, // > 2.9uF, VI_COMP_MIN_OVERSHOOT
                {390e-6,    498e-6,     5.68e-3,    4.22e-3,    4.86e-3,    4.8e-3,     5.68e-3}, // > 2.9uF, VI_COMP_MIN_SETTLING_TIME
                {390e-6,    498e-6,     5.68e-3,    4.22e-3,    4.86e-3,    4.8e-3,     5.68e-3}  // > 2.9uF, VI_COMP_MIN_RISE_TIME
            },
        };
        const double settlingDelayScale[NUM_FORCEV_MODES]=
        {2.0, 3.0, 10.0, 10.0, 10.0, 10.0, 10.0};
    }

    namespace CBIT
    {
        const char HARDWARE_TYPENAME_PMVIx[] = "PMVIxCBIT";
        const char PHYSICAL_DRIVERNAME_PMVIx[] = "pmvix_cbit";
        const char GENERIC_DRIVERNAME[]     = "cbit";
        const char IU_NAME[]                = "pmvix";
    }

    namespace TMU_LB
    {
        const char HARDWARE_TYPENAME_PMVIx[] = "PMVIx";
        const char PHYSICAL_DRIVERNAME_PMVIx[] = "pmvix_tmu_lb";
        const char GENERIC_DRIVERNAME[]     = "tmu";
        const char IU_NAME[]                = "pmvix";

        const double DFLT_LSB               = 20.0e-9;
        const double TMU_LB_GATE_DELAY_LSB  =  5.0e-9;

        /*
        const double VFORCE_RANGE_2V    =  2.0;
        const double VFORCE_RANGE_20V   = 20.0;
        const double IRANGE_3MA         =  0.003;
        const double IRANGE_300MA       =  0.300;
        const double IRANGE_100MA       =  0.100;
        const double VFORCE_MAX         = 0.0;
        const double VFORCE_MIN         = 0.0;
        */

        const double DATA_TOLERANCE     =  0.01;

        const double uA_5                   = 0.000005;
        const double uA_25                  = 0.000025;
        const double uA_250                 = 0.000250;

        const double mA_2_5                 = 0.0025;
        const double mA_25                  = 0.025;
        const double mA_250                 = 0.25;
        const double mA_500                 = 0.5;
        const double A_1                    = 1.0;

        const double RANGE_VMAX_MIN     = 0.0;
        const double RANGE_VMAX_MAX     = VI::MAX_V_FV;
        const double RANGE_VMAX_DFLT    = VI::MAX_V_FV2;

        const double RANGE_VMIN_MIN     = VI::MIN_V_FV;
        const double RANGE_VMIN_MAX     = 0.0;
        const double RANGE_VMIN_DFLT    = RANGE_VMIN_MIN;

        const double RANGE_IMAX_MIN     = 0.0;
        const double RANGE_IMAX_MAX     = VI::MAX_I_FV;
        const double RANGE_IMAX_DFLT    = VI::MAX_I_FV2;

        const double RANGE_IMIN_MIN     = VI::MIN_I_FV;
        const double RANGE_IMIN_MAX     = 0.0;
        const double RANGE_IMIN_DFLT    = VI::MIN_I_FV2;

        const int LEVEL_STATE_DFLT      = 0;

        const double VOH_MIN            = -2.5;
        const double VOH_MAX            = 20.0;
        const double VOH_DFLT           = 0.0;

        const double VOH_HYST_MIN       = 0.05;
        const double VOH_HYST_MAX       = 0.05;
        const double VOH_HYST_DFLT      = 0.05;

        const double VOL_MIN            = -2.5;
        const double VOL_MAX            = 20.0;
        const double VOL_DFLT           = 0.0;

        const double VOL_HYST_MIN       = 0.05;
        const double VOL_HYST_MAX       = 0.05;
        const double VOL_HYST_DFLT      = 0.05;

        const double IOH_MIN            = -1.0;
        const double IOH_MAX            = 1.0;
        const double IOH_DFLT           = 0.0;

        const double IOH_HYST_MIN       = 0.0;
        const double IOH_HYST_MAX       = 0.0;
        const double IOH_HYST_DFLT      = 0.0;

        const double IOL_MIN            = -1.0;
        const double IOL_MAX            = 1.0;
        const double IOL_DFLT           = 0.0;

        const double IOL_HYST_MIN       = 0.0;
        const double IOL_HYST_MAX       = 0.0;
        const double IOL_HYST_DFLT      = 0.0;

        const char TRIGGER_SYNC_DFLT[]  = "";

        const double TRIGGER_TIME_DELAY_MIN     = 0.0;
        const double TRIGGER_TIME_DELAY_MAX     = 1.275e-6;
        const double TRIGGER_TIME_DELAY_DFLT    = TRIGGER_TIME_DELAY_MIN;

        const unsigned TRIGGER_EVENT_DELAY_MIN  = 0;
        const unsigned TRIGGER_EVENT_DELAY_MAX  = 127;
        const unsigned TRIGGER_EVENT_DELAY_DFLT = TRIGGER_EVENT_DELAY_MIN;

        const unsigned DIGITAL_FREQ_COUNT_MIN   = 0;
        const unsigned DIGITAL_FREQ_COUNT_MAX   = 420000000;
        const unsigned DIGITAL_FREQ_COUNT_DFLT  = 1000;

        const double READ_GATE_TIME_MIN         = 20e-9;
        const double READ_GATE_TIME_MAX         = 85.899;
        const double READ_GATE_TIME_DFLT        = READ_GATE_TIME_MIN;

        const double READ_RESOLUTION_MIN        = 0.024;
        const double READ_RESOLUTION_MAX        = 5.0e+7;
        const double READ_RESOLUTION_DFLT       = READ_RESOLUTION_MIN;

        const double TIMEOUT_MIN                =   0.0;
        const double TIMEOUT_MAX                = 120.0;
        const double TIMEOUT_DFLT               =   1.0;

        const unsigned SAMPLES_DFLT             = 1;
        const unsigned SAMPLES_HARDWARE_DFLT    = 2;
        const unsigned TSUMODE_HARDWARE_DFLT    = 0x40 | 0x200; //TSU_LB_MODE_CLR | TSU_LB_MODE_CHR;
        const unsigned RECMODE_HARDWARE_DFLT    = 0x0; //No record arming, just store

        //const double READ_SAMPLES_DFLT    = 0.0;

        const double READ_AVERAGE_DFLT  = 0.0;

        const bool TIMEOUT_BOOL_DFLT            = false;
        
        const double MIN_EXPECTED_FREQ = 0.0238;
        const double MAX_EXPECTED_FREQ = 25e+6;

        const unsigned long MIN_SAMPLES_TSU = 1;
        const unsigned long MAX_SAMPLES_TSU = 511;

        const unsigned long MIN_SAMPLES_FREQ = MIN_SAMPLES_TSU;
        const unsigned long MAX_SAMPLES_FREQ = MAX_SAMPLES_TSU - 1;

        const unsigned long MIN_SAMPLES_DUTYCYCLE = MIN_SAMPLES_TSU;
        const unsigned long MAX_SAMPLES_DUTYCYCLE = (MAX_SAMPLES_TSU - 1) / 2;

        const unsigned long MIN_SAMPLES_DIGITIZE = MIN_SAMPLES_TSU;
        const unsigned long MAX_SAMPLES_DIGITIZE = (MAX_SAMPLES_TSU / 2);

        const unsigned long MIN_SAMPLES_RISEFALLTIME = MIN_SAMPLES_TSU;
        const unsigned long MAX_SAMPLES_RISEFALLTIME = (MAX_SAMPLES_TSU) / 2;

        const unsigned long MIN_SAMPLES_DELAY = MIN_SAMPLES_TSU;
        const unsigned long MAX_SAMPLES_DELAY = MAX_SAMPLES_TSU;

        const unsigned long MIN_SAMPLES_PULSEWIDTH = MIN_SAMPLES_TSU;
        const unsigned long MAX_SAMPLES_PULSEWIDTH = (MAX_SAMPLES_TSU) / 2;

        const unsigned long MIN_SAMPLES_FMU = 1;
        const unsigned long MAX_SAMPLES_FMU = 268435456; //28 bits event counter size
        
        const unsigned long VIS72_TMU_REC_ALL         = 0 << 2;
        const unsigned long VIS72_TMU_REC_RISE_CPOH   = 1 << 2;
        const unsigned long VIS72_TMU_REC_FALL_CPOH   = 2 << 2;
        const unsigned long VIS72_TMU_REC_FALL_CPOL   = 3 << 2;
        const unsigned long VIS72_TMU_REC_RISE_CPOL   = 4 << 2;
    }

    namespace CAL
    {
        enum CAL_TYPE
        {
            // gain/offset calculation identifiers
            GAIN             = 0,
            OFFSET           = 1,
            OFFSET_AD5560    = 2
        };

        enum CAL_STRUCTURE
        {
            // level index
            CAL_STRUCT_DMM_USED     = 0x00,
            CAL_STRUCT_RESISTORS    = 0x01,
            CAL_STRUCT_DPS_FV       = 0x10,
            CAL_STRUCT_DPS_CL       = 0x11,
            CAL_STRUCT_DPS_CPV      = 0x12,
            CAL_STRUCT_DPS_CPI      = 0x13,
            CAL_STRUCT_DPS_MV       = 0x14,
            CAL_STRUCT_DPS_MI       = 0x15,
            CAL_STRUCT_PCL_SI       = 0x20,
            CAL_STRUCT_PCL_OV       = 0x21,
            CAL_STRUCT_PCL_VP       = 0x22,
            CAL_STRUCT_PCL_MI       = 0x23,
            CAL_STRUCT_PVM_MV       = 0x30
        };

        enum CAL_RANGE_INDEX
        {
            // used for indexing the CALDEF structures from outside
            CAL_RANGE_PVM_MV_RANGE_6_V        = 0,
            CAL_RANGE_PVM_MV_RANGE_20_V       = 1,

            CAL_RANGE_DPS_FV_RANGE_20_V       = 0,

            CAL_RANGE_DPS_MV_RANGE_10_V       = 0,
            CAL_RANGE_DPS_MV_RANGE_20_V       = 1,

            CAL_RANGE_DPS_MI_RANGE_5_uA       = 0,
            CAL_RANGE_DPS_MI_RANGE_25_uA      = 1,
            CAL_RANGE_DPS_MI_RANGE_250_uA     = 2,
            CAL_RANGE_DPS_MI_RANGE_2500_uA    = 3,
            CAL_RANGE_DPS_MI_RANGE_25_mA      = 4,
            CAL_RANGE_DPS_MI_RANGE_500_mA     = 5,
            CAL_RANGE_DPS_MI_RANGE_1000_mA    = 6,

            CAL_RANGE_DPS_CL_RANGE_LO         = 0,
            CAL_RANGE_DPS_CL_RANGE_HI         = 1,

            CAL_RANGE_DPS_CPL_RANGE_V         = 0,
            CAL_RANGE_DPS_CPH_RANGE_V         = 1,

            CAL_RANGE_DPS_CPL_RANGE_5_uA      = 0,
            CAL_RANGE_DPS_CPH_RANGE_5_uA      = 1,
            CAL_RANGE_DPS_CPL_RANGE_25_uA     = 2,
            CAL_RANGE_DPS_CPH_RANGE_25_uA     = 3,
            CAL_RANGE_DPS_CPL_RANGE_250_uA    = 4,
            CAL_RANGE_DPS_CPH_RANGE_250_uA    = 5,
            CAL_RANGE_DPS_CPL_RANGE_2500_uA   = 6,
            CAL_RANGE_DPS_CPH_RANGE_2500_uA   = 7,
            CAL_RANGE_DPS_CPL_RANGE_25_mA     = 8,
            CAL_RANGE_DPS_CPH_RANGE_25_mA     = 9,
            CAL_RANGE_DPS_CPL_RANGE_500_mA    = 10,
            CAL_RANGE_DPS_CPH_RANGE_500_mA    = 11,
            CAL_RANGE_DPS_CPL_RANGE_1000_mA   = 12,
            CAL_RANGE_DPS_CPH_RANGE_1000_mA   = 13,

            CAL_RANGE_PCL_SI_RANGE_200_mA     = 0,
            CAL_RANGE_PCL_SI_RANGE_500_mA     = 1,
            CAL_RANGE_PCL_SI_RANGE_1000_mA    = 2,

            CAL_RANGE_PCL_MI_RANGE_200_mA     = 0,
            CAL_RANGE_PCL_MI_RANGE_500_mA     = 1,
            CAL_RANGE_PCL_MI_RANGE_1000_mA    = 2,

            CAL_RANGE_PCL_LEV                 = 0,
            CAL_RANGE_PCL_VPROT               = 0,

            CAL_RANGE_DMM_USED                = 0,

            CAL_RANGE_RESISTORS_SEG0          = 0,
            CAL_RANGE_RESISTORS_SEG1          = 1,
            CAL_RANGE_RESISTORS_SEG2          = 2
        };

        enum CAL_NUM_RANGES
        {
            // defines max nr of ranges
            CAL_NUM_RANGES_DPS_FV_RANGE        = 1,
            CAL_NUM_RANGES_DPS_CL_RANGE        = 2,
            CAL_NUM_RANGES_DPS_MV_RANGE        = 2,
            CAL_NUM_RANGES_PVM_MV_RANGE        = 2,
            CAL_NUM_RANGES_PCL_OV_RANGE        = 1,
            CAL_NUM_RANGES_PCL_VP_RANGE        = 1,
            CAL_NUM_RANGES_PCL_I_RANGE         = 3,
            CAL_NUM_RANGES_DPS_MI_RANGE        = 7,
            CAL_NUM_RANGES_RESISTORS           = 7,
            CAL_NUM_RANGES_DPS_CPV_RANGE       = 2,
            CAL_NUM_RANGES_DPS_CPI_RANGE       = 14
        };

        const double CAL_RESISTORS_Defaultl[CAL_NUM_RANGES_RESISTORS] =
        {
            VIS72::VI::RESISTOR_500_KOHM_VAL, VIS72::VI::RESISTOR_100_KOHM_VAL, VIS72::VI::RESISTOR_10_KOHM_VAL,
            VIS72::VI::RESISTOR_1_KOHM_VAL, VIS72::VI::RESISTOR_100_OHM_VAL, VIS72::VI::RESISTOR_1_OHM_VAL, VIS72::VI::RESISTOR_500_mOHM_VAL
        };
    }
}
